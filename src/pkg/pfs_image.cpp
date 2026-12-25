#include "pkg/pfs_image.hpp"

#include <algorithm>
#include <cstring>
#include <fstream>
#include <sstream>
#include <stdexcept>

namespace ps4::pkg {

namespace {

uint16_t read_le16(const uint8_t* p) {
    return static_cast<uint16_t>(p[0] | (static_cast<uint16_t>(p[1]) << 8));
}

uint32_t read_le32(const uint8_t* p) {
    return static_cast<uint32_t>(p[0]) |
           (static_cast<uint32_t>(p[1]) << 8) |
           (static_cast<uint32_t>(p[2]) << 16) |
           (static_cast<uint32_t>(p[3]) << 24);
}

uint64_t read_le64(const uint8_t* p) {
    return static_cast<uint64_t>(read_le32(p)) |
           (static_cast<uint64_t>(read_le32(p + 4)) << 32);
}

std::string normalize_pfs_path(const std::string& p) {
    std::string s = p;
    std::replace(s.begin(), s.end(), '\\', '/');
    if (s.empty() || s.front() != '/') {
        s = "/" + s;
    }
    return s;
}

constexpr size_t kDinode32Size = 0xA8;  // 168 bytes (não assinado)
constexpr size_t kDinodeS32Size = 0x2C8; // 712 bytes (assinado, mode & 0x01)

struct DinodeInfo {
    uint16_t mode = 0;
    uint64_t size = 0;
    uint32_t block_count = 0;
    bool signed_inode = false;
    bool contiguous = false;
    std::vector<uint32_t> blocks;
    std::vector<uint32_t> indirect_blocks;
    bool is_dir() const { return (mode & 0x4000) != 0; }
};

DinodeInfo parse_dinode32(const uint8_t* p) {
    DinodeInfo d;
    d.mode = read_le16(p + 0x00);
    d.size = read_le64(p + 0x08);
    const uint32_t blk_count = read_le32(p + 0x60);
    d.block_count = blk_count;
    d.contiguous = blk_count > 1 && read_le32(p + 0x68) == 0xFFFFFFFFU;
    for (uint32_t i = 0; i < 12 && i < blk_count; ++i) {
        const uint32_t b = read_le32(p + 0x64 + i * 4);
        if (b != 0 && b != 0xFFFFFFFFU) {
            d.blocks.push_back(b);
        }
    }
    for (uint32_t i = 0; i < 5; ++i) {
        const uint32_t b = read_le32(p + 0x94 + i * 4);
        if (b != 0 && b != 0xFFFFFFFFU) d.indirect_blocks.push_back(b);
    }
    return d;
}

DinodeInfo parse_dinodeS32(const uint8_t* p) {
    DinodeInfo d;
    d.signed_inode = true;
    d.mode = read_le16(p + 0x00);
    d.size = read_le64(p + 0x08);
    const uint32_t blk_count = read_le32(p + 0x60);
    d.block_count = blk_count;
    d.contiguous = blk_count > 1 && read_le32(p + 0x64 + 36 + 32) == 0xFFFFFFFFU;
    // Em dinodeS32, os ponteiros iniciam em 0x64 e cada um ocupa 32 bytes de assinatura e 4 de bloco.
    for (uint32_t i = 0; i < 12 && i < blk_count; ++i) {
        const uint32_t b = read_le32(p + 0x64 + i * 36 + 32);
        if (b != 0 && b != 0xFFFFFFFFU) {
            d.blocks.push_back(b);
        }
    }
    for (uint32_t i = 0; i < 5; ++i) {
        const uint32_t b = read_le32(p + 0x64 + 12 * 36 + i * 36 + 32);
        if (b != 0 && b != 0xFFFFFFFFU) d.indirect_blocks.push_back(b);
    }
    return d;
}

std::vector<uint8_t> read_pfs_block_src(std::ifstream* ifs,
                                        const std::vector<uint8_t>* mem,
                                        uint64_t base_offset,
                                        uint32_t block_size,
                                        uint32_t blk,
                                        bool encrypted,
                                        const PfsXtsKeys& xts_keys) {
    std::vector<uint8_t> buf(block_size, 0);
    const uint64_t off = base_offset + static_cast<uint64_t>(blk) * block_size;
    if (mem && !mem->empty()) {
        if (off + block_size > mem->size()) {
            throw std::runtime_error("PFS memory block out of bounds");
        }
        std::memcpy(buf.data(), mem->data() + off, block_size);
    } else if (ifs) {
        ifs->seekg(static_cast<std::streamoff>(off), std::ios::beg);
        if (!ifs->read(reinterpret_cast<char*>(buf.data()), static_cast<std::streamsize>(block_size))) {
            throw std::runtime_error("Failed to read PFS block");
        }
    }
    if (encrypted && (block_size % 0x1000 == 0)) {
        const uint64_t start_sector = (static_cast<uint64_t>(blk) * block_size) / 0x1000ULL;
        PfsCrypto::xts_decrypt_sectors(xts_keys, start_sector, buf.data(), buf.size());
    }
    return buf;
}

std::vector<uint32_t> resolve_dinode_blocks(std::ifstream* ifs,
                                            const std::vector<uint8_t>* mem,
                                            uint64_t base_offset,
                                            uint32_t block_size,
                                            const DinodeInfo& d,
                                            bool encrypted,
                                            const PfsXtsKeys& xts_keys) {
    std::vector<uint32_t> blocks = d.blocks;
    if (d.contiguous && !blocks.empty()) {
        blocks.resize(d.block_count);
        for (uint32_t i = 0; i < d.block_count; ++i) blocks[i] = d.blocks[0] + i;
        return blocks;
    }
    if (blocks.size() >= d.block_count) {
        blocks.resize(d.block_count);
        return blocks;
    }
    const uint32_t stride = d.signed_inode ? 36 : 4;
    const uint32_t pointers_per_block = block_size / stride;
    if (pointers_per_block == 0 || d.indirect_blocks.empty()) {
        throw std::runtime_error("PFS inode has incomplete indirect block map");
    }
    const auto read_indirect_pointer = [&](const std::vector<uint8_t>& buf, uint32_t index) {
        const size_t offset = static_cast<size_t>(index) * stride + (stride == 36 ? 32 : 0);
        return read_le32(buf.data() + offset);
    };
    uint32_t remaining = d.block_count - static_cast<uint32_t>(blocks.size());
    const auto first_indirect = read_pfs_block_src(ifs, mem, base_offset, block_size,
                                                   d.indirect_blocks[0], encrypted, xts_keys);
    for (uint32_t i = 0; i < pointers_per_block && remaining > 0; ++i) {
        const uint32_t block = read_indirect_pointer(first_indirect, i);
        if (block == 0 || block == 0xFFFFFFFFU) break;
        blocks.push_back(block);
        --remaining;
    }
    if (remaining == 0) return blocks;
    if (d.indirect_blocks.size() < 2) {
        throw std::runtime_error("PFS inode needs a double-indirect block map");
    }

    const auto second_indirect = read_pfs_block_src(ifs, mem, base_offset, block_size,
                                                    d.indirect_blocks[1], encrypted, xts_keys);
    for (uint32_t i = 0; i < pointers_per_block && remaining > 0; ++i) {
        const uint32_t pointer_block = read_indirect_pointer(second_indirect, i);
        if (pointer_block == 0 || pointer_block == 0xFFFFFFFFU) break;
        const auto pointer_data = read_pfs_block_src(ifs, mem, base_offset, block_size,
                                                     pointer_block, encrypted, xts_keys);
        for (uint32_t j = 0; j < pointers_per_block && remaining > 0; ++j) {
            const uint32_t block = read_indirect_pointer(pointer_data, j);
            if (block == 0 || block == 0xFFFFFFFFU) break;
            blocks.push_back(block);
            --remaining;
        }
    }
    if (remaining != 0) {
        throw std::runtime_error("PFS inode block map is incomplete");
    }
    return blocks;
}

std::vector<uint8_t> read_dinode_data(std::ifstream* ifs,
                                      const std::vector<uint8_t>* mem,
                                      uint64_t base_offset,
                                      uint32_t block_size,
                                      const DinodeInfo& d,
                                      bool encrypted,
                                      const PfsXtsKeys& xts_keys) {
    std::vector<uint8_t> out;
    out.reserve(static_cast<size_t>(d.size));
    uint64_t remaining = d.size;

    const auto blocks = resolve_dinode_blocks(ifs, mem, base_offset, block_size, d,
                                               encrypted, xts_keys);
    for (uint32_t blk : blocks) {
        if (remaining == 0) break;
        const auto blk_buf = read_pfs_block_src(ifs, mem, base_offset, block_size, blk, encrypted, xts_keys);
        const size_t to_copy = static_cast<size_t>(std::min<uint64_t>(remaining, block_size));
        out.insert(out.end(), blk_buf.begin(), blk_buf.begin() + static_cast<std::ptrdiff_t>(to_copy));
        remaining -= to_copy;
    }
    if (remaining != 0) {
        throw std::runtime_error("PFS inode data is shorter than its declared size");
    }
    return out;
}

bool has_valid_directory_entries(const std::vector<uint8_t>& bytes, uint64_t dinode_count) {
    size_t pos = 0;
    size_t valid_entries = 0;
    while (pos + 16 <= bytes.size()) {
        const uint32_t ino = read_le32(bytes.data() + pos);
        const uint32_t type = read_le32(bytes.data() + pos + 4);
        const uint32_t name_len = read_le32(bytes.data() + pos + 8);
        const uint32_t entry_size = read_le32(bytes.data() + pos + 12);
        if (ino == 0 && type == 0 && name_len == 0 && entry_size == 0) {
            return valid_entries != 0;
        }
        if (entry_size < 16 || entry_size > bytes.size() - pos ||
            name_len > entry_size - 16 || name_len > 255 ||
            (ino != 0 && ino >= dinode_count)) {
            return false;
        }

        if (ino != 0 && name_len != 0) {
            const auto* name = bytes.data() + pos + 16;
            bool printable = true;
            for (uint32_t i = 0; i < name_len; ++i) {
                if (name[i] < 0x20 || name[i] == '/' || name[i] == '\\') {
                    printable = false;
                    break;
                }
            }
            if (printable) {
                ++valid_entries;
            }
        }
        pos += entry_size;
    }
    return valid_entries != 0 && (pos == bytes.size() || bytes.size() - pos < 16);
}

void traverse_dir(std::ifstream* ifs,
                  const std::vector<uint8_t>* mem,
                  uint64_t base_offset,
                  uint32_t block_size,
                  const std::vector<DinodeInfo>& dinodes,
                  uint32_t dir_ino,
                  const std::string& prefix,
                  bool encrypted,
                  const PfsXtsKeys& xts_keys,
                  std::vector<PfsFileEntry>& out_entries) {
    if (dir_ino >= dinodes.size() || !dinodes[dir_ino].is_dir()) {
        return;
    }
    const auto dir_bytes = read_dinode_data(ifs, mem, base_offset, block_size, dinodes[dir_ino], encrypted, xts_keys);

    size_t pos = 0;
    while (pos + 16 <= dir_bytes.size()) {
        const uint32_t ino     = read_le32(dir_bytes.data() + pos + 0x00);
        const uint32_t type    = read_le32(dir_bytes.data() + pos + 0x04);
        const uint32_t namelen = read_le32(dir_bytes.data() + pos + 0x08);
        const uint32_t entsize = read_le32(dir_bytes.data() + pos + 0x0C);

        if (entsize < 16 || pos + entsize > dir_bytes.size() || pos + 16 + namelen > dir_bytes.size()) {
            break;
        }

        const std::string name(reinterpret_cast<const char*>(dir_bytes.data() + pos + 16), namelen);
        pos += entsize;

        if (ino == 0 || name == "." || name == ".." || type == 4 || type == 5) {
            continue;
        }
        if (ino >= dinodes.size()) {
            continue;
        }

        const std::string full_path = (prefix == "/" ? "" : prefix) + "/" + name;
        const auto& child = dinodes[ino];

        PfsFileEntry entry;
        entry.inode = ino;
        entry.size = child.size;
        entry.is_directory = child.is_dir();
        entry.path = full_path;
        entry.direct_blocks = resolve_dinode_blocks(ifs, mem, base_offset, block_size,
                                                    child, encrypted, xts_keys);
        out_entries.push_back(std::move(entry));

        if (child.is_dir()) {
            traverse_dir(ifs, mem, base_offset, block_size, dinodes, ino, full_path, encrypted, xts_keys, out_entries);
        }
    }
}

} // namespace

PfsImage PfsImage::parse_impl(std::ifstream* ifs,
                              std::vector<uint8_t> mem_bytes,
                              const std::string& source_path,
                              uint64_t base_offset,
                              uint64_t total_size,
                              std::optional<std::array<uint8_t, 32>> ekpfs) {
    if (base_offset + 0x50 > total_size) {
        throw std::runtime_error("File too small for PFS superblock: " + std::to_string(total_size) + " bytes");
    }

    const size_t sb_read_sz = static_cast<size_t>(std::min<uint64_t>(0x380, total_size - base_offset));
    std::vector<uint8_t> sb(sb_read_sz);
    if (!mem_bytes.empty()) {
        std::memcpy(sb.data(), mem_bytes.data() + base_offset, sb.size());
    } else if (ifs) {
        ifs->seekg(static_cast<std::streamoff>(base_offset), std::ios::beg);
        ifs->read(reinterpret_cast<char*>(sb.data()), static_cast<std::streamsize>(sb.size()));
    }

    const uint64_t magic = read_le64(sb.data() + 0x08);
    if (magic != PFS_MAGIC) {
        throw std::runtime_error("Invalid PFS superblock magic");
    }

    const uint32_t sb_mode = read_le32(sb.data() + 0x1C);
    const bool is_signed = (sb_mode & 0x01) != 0;
    const bool is_encrypted = (sb_mode & 0x04) != 0;

    PfsImage img;
    img.source_path_ = source_path;
    img.base_offset_ = base_offset;
    img.block_size_  = read_le32(sb.data() + 0x20);
    img.ndinode_     = read_le64(sb.data() + 0x30);
    img.encrypted_   = is_encrypted;
    img.memory_image_ = std::move(mem_bytes);
    const std::vector<uint8_t>* mem_ptr = img.memory_image_.empty() ? nullptr : &img.memory_image_;
    const uint64_t superroot_ino = read_le64(sb.data() + 0x48);

    if (img.block_size_ == 0) {
        throw std::runtime_error("Invalid PFS block size (0)");
    }

    const size_t dinode_sz = is_signed ? kDinodeS32Size : kDinode32Size;
    if (is_encrypted) {
        if (!ekpfs.has_value() || sb.size() < 0x380) {
            img.key_diagnostic_ = "EKPFS indisponível ou superbloco sem crypt seed";
            return img;
        }
        std::array<uint8_t, 16> seed{};
        std::memcpy(seed.data(), sb.data() + 0x370, 16);

        std::ostringstream diagnostics;
        for (bool try_new_crypt : {false, true}) {
            const auto candidate_keys = PfsCrypto::derive_pfs_xts_keys(*ekpfs, seed, try_new_crypt);
            auto test_buf = read_pfs_block_src(ifs, mem_ptr, base_offset, img.block_size_, 1, true, candidate_keys);
            diagnostics << (try_new_crypt ? "newCrypt" : "standard") << ": ";
            if (superroot_ino * dinode_sz + dinode_sz <= test_buf.size()) {
                const uint8_t* sptr = test_buf.data() + superroot_ino * dinode_sz;
                const DinodeInfo snode = is_signed ? parse_dinodeS32(sptr) : parse_dinode32(sptr);
                diagnostics << "superroot=" << superroot_ino
                            << " mode=0x" << std::hex << snode.mode << std::dec
                            << " size=" << snode.size << " blocks=" << snode.block_count;
                if (snode.is_dir() && snode.size > 0 && snode.size < 0x1000000ULL &&
                    !snode.blocks.empty()) {
                    const auto root_data = read_dinode_data(ifs, mem_ptr, base_offset,
                                                            img.block_size_, snode, true,
                                                            candidate_keys);
                    if (!has_valid_directory_entries(root_data, img.ndinode_)) {
                        diagnostics << " dirents=invalid; ";
                        continue;
                    }
                    img.xts_keys_ = candidate_keys;
                    img.keys_valid_ = true;
                    diagnostics << " dirents=valid";
                    break;
                }
                diagnostics << " root=invalid; ";
            } else {
                diagnostics << "superroot inode out of block; ";
            }
        }
        if (!img.keys_valid_) {
            img.key_diagnostic_ = diagnostics.str();
            return img;
        }
    } else {
        img.keys_valid_ = true;
    }

    const uint64_t dinode_table_off = base_offset + img.block_size_;
    const size_t dinode_bytes_needed = static_cast<size_t>(img.ndinode_ * dinode_sz);
    if (dinode_table_off + dinode_bytes_needed > total_size) {
        throw std::runtime_error("PFS dinode table exceeds file bounds");
    }

    auto dinode_buf = read_pfs_block_src(ifs, mem_ptr, base_offset, img.block_size_, 1, is_encrypted, img.xts_keys_);
    std::vector<DinodeInfo> dinodes;
    dinodes.reserve(static_cast<size_t>(img.ndinode_));
    for (uint64_t i = 0; i < img.ndinode_; ++i) {
        const uint8_t* ptr = dinode_buf.data() + i * dinode_sz;
        dinodes.push_back(is_signed ? parse_dinodeS32(ptr) : parse_dinode32(ptr));
    }

    traverse_dir(ifs, mem_ptr, base_offset, img.block_size_, dinodes,
                 static_cast<uint32_t>(superroot_ino), "/", img.encrypted_, img.xts_keys_, img.entries_);

    // Se for PFS externo contendo pfs_image.dat, monta o PFS interno automaticamente.
    if (const auto* inner_entry = img.find_file("/pfs_image.dat")) {
        auto inner_bytes = img.read_file(*inner_entry);
        return PfsImage::open_from_bytes(std::move(inner_bytes), ekpfs);
    }

    return img;
}

PfsImage PfsImage::open_from_file(const std::string& path,
                                  uint64_t base_offset,
                                  std::optional<std::array<uint8_t, 32>> ekpfs) {
    std::ifstream ifs(path, std::ios::binary | std::ios::ate);
    if (!ifs) {
        throw std::runtime_error("Failed to open file for PFS: " + path);
    }
    const auto file_size = static_cast<uint64_t>(ifs.tellg());
    return PfsImage::parse_impl(&ifs, {}, path, base_offset, file_size, ekpfs);
}

PfsImage PfsImage::open_from_bytes(std::vector<uint8_t> bytes,
                                   std::optional<std::array<uint8_t, 32>> ekpfs) {
    const uint64_t total_size = bytes.size();
    return PfsImage::parse_impl(nullptr, std::move(bytes), "<memory>", 0, total_size, ekpfs);
}

const PfsFileEntry* PfsImage::find_file(const std::string& virtual_path) const {
    const std::string target = normalize_pfs_path(virtual_path);
    for (const auto& e : entries_) {
        if (!e.is_directory && e.path == target) {
            return &e;
        }
    }
    return nullptr;
}

std::vector<uint8_t> PfsImage::read_file(const PfsFileEntry& entry) const {
    DinodeInfo d;
    d.size = entry.size;
    d.blocks = entry.direct_blocks;
    d.block_count = static_cast<uint32_t>(entry.direct_blocks.size());
    if (!memory_image_.empty()) {
        return read_dinode_data(nullptr, &memory_image_, base_offset_, block_size_, d, encrypted_, xts_keys_);
    }
    std::ifstream ifs(source_path_, std::ios::binary);
    if (!ifs) {
        throw std::runtime_error("Failed to reopen PFS source: " + source_path_);
    }
    return read_dinode_data(&ifs, nullptr, base_offset_, block_size_, d, encrypted_, xts_keys_);
}

size_t PfsImage::extract_all(const std::filesystem::path& output_dir) const {
    size_t extracted = 0;
    for (const auto& entry : entries_) {
        auto relative = std::filesystem::path(entry.path).lexically_normal();
        while (relative.has_root_path()) relative = relative.relative_path();
        if (relative.empty() || relative == ".") continue;
        for (const auto& component : relative) {
            if (component == "..") {
                throw std::runtime_error("PFS path escapes extraction directory: " + entry.path);
            }
        }

        const auto destination = output_dir / relative;
        if (entry.is_directory) {
            std::filesystem::create_directories(destination);
            continue;
        }
        if (destination.has_parent_path()) {
            std::filesystem::create_directories(destination.parent_path());
        }
        const auto bytes = read_file(entry);
        std::ofstream output(destination, std::ios::binary);
        if (!output) {
            throw std::runtime_error("Failed to write PFS file: " + destination.string());
        }
        if (!bytes.empty()) {
            output.write(reinterpret_cast<const char*>(bytes.data()),
                         static_cast<std::streamsize>(bytes.size()));
        }
        if (!output) {
            throw std::runtime_error("Failed while writing PFS file: " + destination.string());
        }
        ++extracted;
    }
    return extracted;
}

} // namespace ps4::pkg
