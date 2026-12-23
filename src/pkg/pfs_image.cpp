#include "pkg/pfs_image.hpp"

#include <algorithm>
#include <cstring>
#include <fstream>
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

constexpr size_t kDinode32Size = 0xA8; // 168 bytes

struct DinodeInfo {
    uint16_t mode = 0;
    uint64_t size = 0;
    std::vector<uint32_t> blocks;
    bool is_dir() const { return (mode & 0x4000) != 0; }
};

DinodeInfo parse_dinode32(const uint8_t* p) {
    DinodeInfo d;
    d.mode = read_le16(p + 0x00);
    d.size = read_le64(p + 0x08);
    const uint32_t blk_count = read_le32(p + 0x40);
    for (uint32_t i = 0; i < 12 && i < blk_count; ++i) {
        const uint32_t b = read_le32(p + 0x44 + i * 4);
        if (b != 0) {
            d.blocks.push_back(b);
        }
    }
    return d;
}

std::vector<uint8_t> read_dinode_data(std::ifstream& ifs,
                                      uint64_t base_offset,
                                      uint32_t block_size,
                                      const DinodeInfo& d) {
    std::vector<uint8_t> out;
    out.reserve(static_cast<size_t>(d.size));
    uint64_t remaining = d.size;

    for (uint32_t blk : d.blocks) {
        if (remaining == 0) break;
        const size_t to_read = static_cast<size_t>(std::min<uint64_t>(remaining, block_size));
        std::vector<uint8_t> tmp(to_read);
        ifs.seekg(static_cast<std::streamoff>(base_offset + static_cast<uint64_t>(blk) * block_size),
                  std::ios::beg);
        if (!ifs.read(reinterpret_cast<char*>(tmp.data()), static_cast<std::streamsize>(to_read))) {
            throw std::runtime_error("Failed to read PFS block");
        }
        out.insert(out.end(), tmp.begin(), tmp.end());
        remaining -= to_read;
    }
    return out;
}

void traverse_dir(std::ifstream& ifs,
                  uint64_t base_offset,
                  uint32_t block_size,
                  const std::vector<DinodeInfo>& dinodes,
                  uint32_t dir_ino,
                  const std::string& prefix,
                  std::vector<PfsFileEntry>& out_entries) {
    if (dir_ino >= dinodes.size() || !dinodes[dir_ino].is_dir()) {
        return;
    }
    const auto dir_bytes = read_dinode_data(ifs, base_offset, block_size, dinodes[dir_ino]);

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
        entry.direct_blocks = child.blocks;
        out_entries.push_back(std::move(entry));

        if (child.is_dir()) {
            traverse_dir(ifs, base_offset, block_size, dinodes, ino, full_path, out_entries);
        }
    }
}

} // namespace

PfsImage PfsImage::open_from_file(const std::string& path, uint64_t base_offset) {
    std::ifstream ifs(path, std::ios::binary | std::ios::ate);
    if (!ifs) {
        throw std::runtime_error("Failed to open file for PFS: " + path);
    }
    const auto file_size = static_cast<uint64_t>(ifs.tellg());
    if (base_offset + 0x50 > file_size) {
        throw std::runtime_error("File too small for PFS superblock");
    }

    std::vector<uint8_t> sb(0x50);
    ifs.seekg(static_cast<std::streamoff>(base_offset), std::ios::beg);
    ifs.read(reinterpret_cast<char*>(sb.data()), static_cast<std::streamsize>(sb.size()));

    const uint64_t magic = read_le64(sb.data() + 0x08);
    if (magic != PFS_MAGIC) {
        throw std::runtime_error("Invalid PFS superblock magic (expected 0x20130315)");
    }

    PfsImage img;
    img.source_path_ = path;
    img.base_offset_ = base_offset;
    img.block_size_  = read_le32(sb.data() + 0x20);
    img.ndinode_     = read_le64(sb.data() + 0x30);
    const uint64_t superroot_ino = read_le64(sb.data() + 0x48);

    if (img.block_size_ == 0) {
        throw std::runtime_error("Invalid PFS block size (0)");
    }

    // Dinode table starts at block 1
    const uint64_t dinode_table_off = base_offset + img.block_size_;
    const size_t dinode_bytes_needed = static_cast<size_t>(img.ndinode_ * kDinode32Size);
    if (dinode_table_off + dinode_bytes_needed > file_size) {
        throw std::runtime_error("PFS dinode table exceeds file bounds");
    }

    std::vector<uint8_t> dinode_buf(dinode_bytes_needed);
    ifs.seekg(static_cast<std::streamoff>(dinode_table_off), std::ios::beg);
    ifs.read(reinterpret_cast<char*>(dinode_buf.data()), static_cast<std::streamsize>(dinode_bytes_needed));

    std::vector<DinodeInfo> dinodes;
    dinodes.reserve(static_cast<size_t>(img.ndinode_));
    for (uint64_t i = 0; i < img.ndinode_; ++i) {
        dinodes.push_back(parse_dinode32(dinode_buf.data() + i * kDinode32Size));
    }

    traverse_dir(ifs, base_offset, img.block_size_, dinodes,
                 static_cast<uint32_t>(superroot_ino), "/", img.entries_);

    return img;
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
    std::ifstream ifs(source_path_, std::ios::binary);
    if (!ifs) {
        throw std::runtime_error("Failed to reopen PFS source: " + source_path_);
    }
    DinodeInfo d;
    d.size = entry.size;
    d.blocks = entry.direct_blocks;
    return read_dinode_data(ifs, base_offset_, block_size_, d);
}

} // namespace ps4::pkg
