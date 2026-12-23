#include "vfs/pak_archive.hpp"

#include <algorithm>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <stdexcept>

namespace fs = std::filesystem;

namespace ps4::vfs {

namespace {

#pragma pack(push, 1)
struct PakFileHeader {
    uint32_t magic;
    uint32_t version;
    uint32_t entry_count;
    uint64_t index_offset;
    uint64_t index_size;
    uint8_t  index_nonce[12];
    uint8_t  index_tag[16];
};
#pragma pack(pop)

void append_u32(std::vector<uint8_t>& buf, uint32_t v) {
    for (int i = 0; i < 4; ++i) buf.push_back(static_cast<uint8_t>((v >> (i * 8)) & 0xFF));
}

void append_u64(std::vector<uint8_t>& buf, uint64_t v) {
    for (int i = 0; i < 8; ++i) buf.push_back(static_cast<uint8_t>((v >> (i * 8)) & 0xFF));
}

uint32_t read_u32(const uint8_t* p) {
    uint32_t v = 0;
    for (int i = 0; i < 4; ++i) v |= static_cast<uint32_t>(p[i]) << (i * 8);
    return v;
}

uint64_t read_u64(const uint8_t* p) {
    uint64_t v = 0;
    for (int i = 0; i < 8; ++i) v |= static_cast<uint64_t>(p[i]) << (i * 8);
    return v;
}

std::string normalize_vpath(const std::string& p) {
    std::string s = p;
    std::replace(s.begin(), s.end(), '\\', '/');
    if (s.empty() || s.front() != '/') s = "/" + s;
    return s;
}

} // namespace

void PakWriter::pack_entries(const std::vector<std::pair<std::string, std::vector<uint8_t>>>& files,
                             const std::string& output_pak,
                             const Key256& key) {
    std::ofstream out(output_pak, std::ios::binary);
    if (!out) {
        throw std::runtime_error("Failed to create .pak file: " + output_pak);
    }

    PakFileHeader hdr{};
    hdr.magic = PAK_MAGIC;
    hdr.version = PAK_VERSION;
    hdr.entry_count = static_cast<uint32_t>(files.size());
    out.write(reinterpret_cast<const char*>(&hdr), sizeof(hdr));

    std::vector<PakEntryMeta> metas;
    metas.reserve(files.size());

    for (const auto& [vpath, raw_bytes] : files) {
        PakEntryMeta m;
        m.virtual_path = normalize_vpath(vpath);
        m.uncompressed_size = raw_bytes.size();
        m.nonce = random_nonce();

        const auto compressed = compress_block(raw_bytes);
        const auto encrypted = aead_encrypt(key, m.nonce, compressed, m.tag);
        m.compressed_size = encrypted.size();
        m.offset = static_cast<uint64_t>(out.tellp());

        if (!encrypted.empty()) {
            out.write(reinterpret_cast<const char*>(encrypted.data()),
                      static_cast<std::streamsize>(encrypted.size()));
        }
        metas.push_back(std::move(m));
    }

    // Serialize and encrypt the index table
    std::vector<uint8_t> index_plain;
    for (const auto& m : metas) {
        append_u32(index_plain, static_cast<uint32_t>(m.virtual_path.size()));
        index_plain.insert(index_plain.end(), m.virtual_path.begin(), m.virtual_path.end());
        append_u64(index_plain, m.offset);
        append_u64(index_plain, m.compressed_size);
        append_u64(index_plain, m.uncompressed_size);
        index_plain.insert(index_plain.end(), m.nonce.begin(), m.nonce.end());
        index_plain.insert(index_plain.end(), m.tag.begin(), m.tag.end());
    }

    const Nonce96 idx_nonce = random_nonce();
    Tag128 idx_tag{};
    const auto index_ct = aead_encrypt(key, idx_nonce, index_plain, idx_tag);

    hdr.index_offset = static_cast<uint64_t>(out.tellp());
    hdr.index_size = index_ct.size();
    std::memcpy(hdr.index_nonce, idx_nonce.data(), 12);
    std::memcpy(hdr.index_tag, idx_tag.data(), 16);

    if (!index_ct.empty()) {
        out.write(reinterpret_cast<const char*>(index_ct.data()),
                  static_cast<std::streamsize>(index_ct.size()));
    }

    out.seekp(0, std::ios::beg);
    out.write(reinterpret_cast<const char*>(&hdr), sizeof(hdr));
}

void PakWriter::pack_directory(const std::string& input_dir,
                               const std::string& output_pak,
                               const Key256& key,
                               const std::string& virtual_prefix) {
    const fs::path base(input_dir);
    if (!fs::exists(base) || !fs::is_directory(base)) {
        throw std::runtime_error("Input directory does not exist: " + input_dir);
    }

    std::vector<std::pair<std::string, std::vector<uint8_t>>> files;
    for (const auto& entry : fs::recursive_directory_iterator(base)) {
        if (!entry.is_regular_file()) continue;
        const std::string rel = fs::relative(entry.path(), base).generic_string();
        std::ifstream ifs(entry.path(), std::ios::binary | std::ios::ate);
        const auto sz = static_cast<size_t>(ifs.tellg());
        ifs.seekg(0, std::ios::beg);
        std::vector<uint8_t> data(sz);
        if (sz > 0) {
            ifs.read(reinterpret_cast<char*>(data.data()), static_cast<std::streamsize>(sz));
        }
        files.emplace_back(normalize_vpath(virtual_prefix + "/" + rel), std::move(data));
    }

    pack_entries(files, output_pak, key);
}

PakArchive PakArchive::open(const std::string& path, const Key256& key) {
    std::ifstream ifs(path, std::ios::binary | std::ios::ate);
    if (!ifs) {
        throw std::runtime_error("Failed to open .pak file: " + path);
    }
    const auto file_size = static_cast<uint64_t>(ifs.tellg());
    if (file_size < sizeof(PakFileHeader)) {
        throw std::runtime_error("Truncated .pak header");
    }

    ifs.seekg(0, std::ios::beg);
    PakFileHeader hdr{};
    ifs.read(reinterpret_cast<char*>(&hdr), sizeof(hdr));
    if (hdr.magic != PAK_MAGIC || hdr.version != PAK_VERSION) {
        throw std::runtime_error("Invalid .pak magic or version");
    }
    if (hdr.index_offset + hdr.index_size > file_size) {
        throw std::runtime_error("Corrupt .pak index bounds");
    }

    std::vector<uint8_t> idx_ct(static_cast<size_t>(hdr.index_size));
    ifs.seekg(static_cast<std::streamoff>(hdr.index_offset), std::ios::beg);
    if (hdr.index_size > 0) {
        ifs.read(reinterpret_cast<char*>(idx_ct.data()), static_cast<std::streamsize>(hdr.index_size));
    }

    Nonce96 idx_nonce{};
    Tag128 idx_tag{};
    std::memcpy(idx_nonce.data(), hdr.index_nonce, 12);
    std::memcpy(idx_tag.data(), hdr.index_tag, 16);

    const auto idx_plain = aead_decrypt(key, idx_nonce, idx_ct, idx_tag);

    PakArchive archive;
    archive.path_ = path;

    size_t pos = 0;
    for (uint32_t i = 0; i < hdr.entry_count; ++i) {
        if (pos + 4 > idx_plain.size()) throw std::runtime_error("Corrupt .pak index entry");
        const uint32_t name_len = read_u32(idx_plain.data() + pos);
        pos += 4;
        if (pos + name_len + 24 + 12 + 16 > idx_plain.size()) {
            throw std::runtime_error("Corrupt .pak index entry bounds");
        }
        PakEntryMeta m;
        m.virtual_path.assign(reinterpret_cast<const char*>(idx_plain.data() + pos), name_len);
        pos += name_len;
        m.offset = read_u64(idx_plain.data() + pos); pos += 8;
        m.compressed_size = read_u64(idx_plain.data() + pos); pos += 8;
        m.uncompressed_size = read_u64(idx_plain.data() + pos); pos += 8;
        std::memcpy(m.nonce.data(), idx_plain.data() + pos, 12); pos += 12;
        std::memcpy(m.tag.data(), idx_plain.data() + pos, 16); pos += 16;
        archive.entries_.push_back(std::move(m));
    }

    return archive;
}

const PakEntryMeta* PakArchive::find_entry(const std::string& virtual_path) const {
    const std::string target = normalize_vpath(virtual_path);
    for (const auto& e : entries_) {
        if (e.virtual_path == target) {
            return &e;
        }
    }
    return nullptr;
}

std::vector<uint8_t> PakArchive::read_entry_ram(const PakEntryMeta& entry, const Key256& key) const {
    std::ifstream ifs(path_, std::ios::binary | std::ios::ate);
    if (!ifs) {
        throw std::runtime_error("Failed to reopen .pak file: " + path_);
    }
    const auto file_size = static_cast<uint64_t>(ifs.tellg());
    if (entry.offset + entry.compressed_size > file_size) {
        throw std::runtime_error("Corrupt .pak entry bounds");
    }

    std::vector<uint8_t> ct(static_cast<size_t>(entry.compressed_size));
    if (entry.compressed_size > 0) {
        ifs.seekg(static_cast<std::streamoff>(entry.offset), std::ios::beg);
        ifs.read(reinterpret_cast<char*>(ct.data()), static_cast<std::streamsize>(entry.compressed_size));
    }

    const auto compressed = aead_decrypt(key, entry.nonce, ct, entry.tag);
    return decompress_block(compressed, static_cast<size_t>(entry.uncompressed_size));
}

size_t PakArchive::unpack_all(const std::string& output_dir, const Key256& key) const {
    const fs::path base(output_dir);
    fs::create_directories(base);
    size_t count = 0;

    for (const auto& e : entries_) {
        std::string rel = e.virtual_path;
        while (!rel.empty() && rel.front() == '/') rel.erase(rel.begin());
        if (rel.empty() || rel.find("..") != std::string::npos) continue;

        const fs::path out_path = base / rel;
        fs::create_directories(out_path.parent_path());

        const auto plain = read_entry_ram(e, key);
        std::ofstream out(out_path, std::ios::binary);
        if (!out) {
            throw std::runtime_error("Failed to write unpacked file: " + out_path.string());
        }
        if (!plain.empty()) {
            out.write(reinterpret_cast<const char*>(plain.data()), static_cast<std::streamsize>(plain.size()));
        }
        count++;
    }
    return count;
}

} // namespace ps4::vfs
