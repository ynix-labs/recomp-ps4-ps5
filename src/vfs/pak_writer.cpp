#include "vfs/pak_writer.hpp"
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
        throw std::runtime_error("Falha ao criar arquivo .pak: " + output_pak);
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

    // Serializa e criptografa a tabela de índices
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
        throw std::runtime_error("Diretório de entrada não existe: " + input_dir);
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

} // namespace ps4::vfs
