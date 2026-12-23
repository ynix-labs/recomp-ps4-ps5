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

PakArchive PakArchive::open(const std::string& path, const Key256& key) {
    std::ifstream ifs(path, std::ios::binary | std::ios::ate);
    if (!ifs) {
        throw std::runtime_error("Falha ao abrir arquivo .pak: " + path);
    }
    const auto file_size = static_cast<uint64_t>(ifs.tellg());
    if (file_size < sizeof(PakFileHeader)) {
        throw std::runtime_error("Cabeçalho .pak truncado");
    }

    ifs.seekg(0, std::ios::beg);
    PakFileHeader hdr{};
    ifs.read(reinterpret_cast<char*>(&hdr), sizeof(hdr));
    if (hdr.magic != PAK_MAGIC || hdr.version != PAK_VERSION) {
        throw std::runtime_error("Magic ou versão inválida de .pak");
    }
    if (hdr.index_offset + hdr.index_size > file_size) {
        throw std::runtime_error("Limites do índice .pak corrompidos");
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
        if (pos + 4 > idx_plain.size()) throw std::runtime_error("Entrada de índice .pak corrompida");
        const uint32_t name_len = read_u32(idx_plain.data() + pos);
        pos += 4;
        if (pos + name_len + 24 + 12 + 16 > idx_plain.size()) {
            throw std::runtime_error("Limites da entrada de índice .pak corrompidos");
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
        throw std::runtime_error("Falha ao reabrir arquivo .pak: " + path_);
    }
    const auto file_size = static_cast<uint64_t>(ifs.tellg());
    if (entry.offset + entry.compressed_size > file_size) {
        throw std::runtime_error("Limites da entrada .pak corrompidos");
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
            throw std::runtime_error("Falha ao gravar arquivo extraído: " + out_path.string());
        }
        if (!plain.empty()) {
            out.write(reinterpret_cast<const char*>(plain.data()), static_cast<std::streamsize>(plain.size()));
        }
        count++;
    }
    return count;
}

} // namespace ps4::vfs
