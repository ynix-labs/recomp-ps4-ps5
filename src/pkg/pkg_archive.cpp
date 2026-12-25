#include "pkg/pkg_archive.hpp"

#include <algorithm>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>

namespace fs = std::filesystem;

namespace ps4::pkg {

namespace {

uint16_t read_be16(const uint8_t* p) {
    return static_cast<uint16_t>((static_cast<uint16_t>(p[0]) << 8) | p[1]);
}

uint32_t read_be32(const uint8_t* p) {
    return (static_cast<uint32_t>(p[0]) << 24) |
           (static_cast<uint32_t>(p[1]) << 16) |
           (static_cast<uint32_t>(p[2]) << 8) |
           static_cast<uint32_t>(p[3]);
}

uint64_t read_be64(const uint8_t* p) {
    return (static_cast<uint64_t>(read_be32(p)) << 32) | read_be32(p + 4);
}

std::string sanitize_relative_path(const std::string& raw) {
    std::string clean = raw;
    std::replace(clean.begin(), clean.end(), '\\', '/');
    while (!clean.empty() && clean.front() == '/') {
        clean.erase(clean.begin());
    }
    if (clean.empty() || clean.find("..") != std::string::npos) {
        return "";
    }
    return clean;
}

} // namespace

std::string PkgArchive::well_known_name(uint32_t id) {
    switch (id) {
        case 0x0001: return "digests.bin";
        case 0x0010: return "entry_keys.bin";
        case 0x0020: return "image_key.bin";
        case 0x0080: return "general_digests.bin";
        case 0x0100: return "metas.bin";
        case 0x0200: return "entry_names.dat";
        case 0x0400: return "license.dat";
        case 0x0401: return "license.info";
        case 0x0402: return "nptitle.dat";
        case 0x0403: return "npbind.dat";
        case 0x0404: return "selfinfo.dat";
        case 0x0406: return "imageinfo.dat";
        case 0x0407: return "target-deltainfo.dat";
        case 0x0408: return "origin-deltainfo.dat";
        case 0x1000: return "sce_sys/param.sfo";
        case 0x1001: return "sce_sys/playgo-chunk.dat";
        case 0x1002: return "sce_sys/playgo-chunk.sha";
        case 0x1003: return "sce_sys/playgo-manifest.xml";
        case 0x1004: return "sce_sys/pronunciation.xml";
        case 0x1005: return "sce_sys/pronunciation.sig";
        case 0x1006: return "sce_sys/pic1.png";
        case 0x1007: return "sce_sys/pubtoolinfo.dat";
        case 0x1008: return "sce_sys/app/playgo-chunk.dat";
        case 0x1200: return "sce_sys/icon0.png";
        case 0x1220: return "sce_sys/pic0.png";
        case 0x1240: return "sce_sys/snd0.at9";
        default: {
            std::ostringstream ss;
            ss << "entry_0x" << std::hex << std::uppercase << std::setw(4) << std::setfill('0') << id << ".bin";
            return ss.str();
        }
    }
}

PkgArchive PkgArchive::open(const std::string& path) {
    std::ifstream file(path, std::ios::binary | std::ios::ate);
    if (!file) {
        throw std::runtime_error("Failed to open PKG file: " + path);
    }

    const auto file_size = static_cast<uint64_t>(file.tellg());
    if (file_size < 0x80) {
        throw std::runtime_error("File too small to be a valid PS4 PKG");
    }

    file.seekg(0, std::ios::beg);
    std::vector<uint8_t> hdr_buf(0x80);
    if (!file.read(reinterpret_cast<char*>(hdr_buf.data()), static_cast<std::streamsize>(hdr_buf.size()))) {
        throw std::runtime_error("Failed to read PKG header");
    }

    PkgArchive archive;
    archive.path_ = path;

    auto& h = archive.header_;
    h.magic           = read_be32(hdr_buf.data() + 0x00);
    if (h.magic != PKG_MAGIC) {
        throw std::runtime_error("Invalid PKG magic (expected 0x7F434E54 / \\x7FCNT)");
    }

    h.type            = read_be32(hdr_buf.data() + 0x04);
    h.file_count      = read_be32(hdr_buf.data() + 0x0C);
    h.entry_count     = read_be32(hdr_buf.data() + 0x10);
    h.sc_entry_count  = read_be16(hdr_buf.data() + 0x14);
    h.entry_count_2   = read_be16(hdr_buf.data() + 0x16);
    h.table_offset    = read_be32(hdr_buf.data() + 0x18);
    h.entry_data_size = read_be32(hdr_buf.data() + 0x1C);
    h.body_offset     = read_be64(hdr_buf.data() + 0x20);
    h.body_size       = read_be64(hdr_buf.data() + 0x28);
    h.content_offset  = read_be64(hdr_buf.data() + 0x30);
    h.content_size    = read_be64(hdr_buf.data() + 0x38);

    const char* cid_ptr = reinterpret_cast<const char*>(hdr_buf.data() + 0x40);
    h.content_id.assign(cid_ptr, strnlen(cid_ptr, 36));
    h.drm_type        = read_be32(hdr_buf.data() + 0x68);
    h.content_type    = read_be32(hdr_buf.data() + 0x6C);

    if (file_size >= 0x420) {
        uint8_t pfs_hdr[16] = {0};
        file.seekg(0x410, std::ios::beg);
        if (file.read(reinterpret_cast<char*>(pfs_hdr), sizeof(pfs_hdr))) {
            h.pfs_image_offset = read_be64(pfs_hdr);
            h.pfs_image_size   = read_be64(pfs_hdr + 8);
        }
    }

    constexpr uint64_t kEntrySize = 32;
    if (h.entry_count > 0) {
        const uint64_t table_bytes = static_cast<uint64_t>(h.entry_count) * kEntrySize;
        if (static_cast<uint64_t>(h.table_offset) + table_bytes > file_size) {
            throw std::runtime_error("PKG entry table exceeds file size");
        }

        std::vector<uint8_t> table_buf(static_cast<size_t>(table_bytes));
        file.seekg(static_cast<std::streamoff>(h.table_offset), std::ios::beg);
        if (!file.read(reinterpret_cast<char*>(table_buf.data()), static_cast<std::streamsize>(table_bytes))) {
            throw std::runtime_error("Failed to read PKG entry table");
        }

        archive.entries_.reserve(h.entry_count);
        for (uint32_t i = 0; i < h.entry_count; ++i) {
            const uint8_t* ep = table_buf.data() + static_cast<size_t>(i) * kEntrySize;
            PkgEntry e;
            e.id              = read_be32(ep + 0x00);
            e.filename_offset = read_be32(ep + 0x04);
            e.flags1          = read_be32(ep + 0x08);
            e.flags2          = read_be32(ep + 0x0C);
            e.offset          = read_be32(ep + 0x10);
            e.size            = read_be32(ep + 0x14);
            e.resolved_name   = well_known_name(e.id);
            archive.entries_.push_back(std::move(e));
        }

        // Resolve filenames from the name table entry (0x0200) if present and unencrypted
        if (const PkgEntry* name_table_entry = archive.find_entry_by_id(0x0200)) {
            if (!name_table_entry->is_encrypted() &&
                static_cast<uint64_t>(name_table_entry->offset) + name_table_entry->size <= file_size) {
                const auto names = archive.read_entry(*name_table_entry);
                for (auto& e : archive.entries_) {
                    if (e.filename_offset > 0 && e.filename_offset < names.size()) {
                        const char* raw = reinterpret_cast<const char*>(names.data() + e.filename_offset);
                        const size_t max_len = names.size() - e.filename_offset;
                        const std::string candidate(raw, strnlen(raw, max_len));
                        const std::string clean = sanitize_relative_path(candidate);
                        if (!clean.empty()) {
                            e.resolved_name = clean;
                        }
                    }
                }
            }
        }
    }

    return archive;
}

std::vector<uint8_t> PkgArchive::read_entry(const PkgEntry& entry) const {
    std::ifstream file(path_, std::ios::binary | std::ios::ate);
    if (!file) {
        throw std::runtime_error("Failed to reopen PKG file: " + path_);
    }
    const auto file_size = static_cast<uint64_t>(file.tellg());
    if (static_cast<uint64_t>(entry.offset) + entry.size > file_size) {
        throw std::runtime_error("PKG entry exceeds file bounds: " + entry.resolved_name);
    }

    std::vector<uint8_t> out(entry.size);
    if (entry.size > 0) {
        file.seekg(static_cast<std::streamoff>(entry.offset), std::ios::beg);
        if (!file.read(reinterpret_cast<char*>(out.data()), static_cast<std::streamsize>(entry.size))) {
            throw std::runtime_error("Failed to read PKG entry: " + entry.resolved_name);
        }
    }
    return out;
}

const PkgEntry* PkgArchive::find_entry_by_id(uint32_t id) const {
    for (const auto& e : entries_) {
        if (e.id == id) {
            return &e;
        }
    }
    return nullptr;
}

const PkgEntry* PkgArchive::find_entry_by_name(const std::string& name) const {
    for (const auto& e : entries_) {
        if (e.resolved_name == name) {
            return &e;
        }
    }
    return nullptr;
}

size_t PkgArchive::extract_all(const std::string& output_dir) const {
    const fs::path base_dir(output_dir);
    fs::create_directories(base_dir);

    size_t count = 0;
    for (const auto& e : entries_) {
        const std::string rel = sanitize_relative_path(e.resolved_name);
        if (rel.empty()) {
            continue;
        }
        const fs::path out_path = base_dir / rel;
        fs::create_directories(out_path.parent_path());

        const auto data = read_entry(e);
        std::ofstream out(out_path, std::ios::binary);
        if (!out) {
            throw std::runtime_error("Failed to write extracted PKG entry: " + out_path.string());
        }
        if (!data.empty()) {
            out.write(reinterpret_cast<const char*>(data.data()), static_cast<std::streamsize>(data.size()));
        }
        count++;
    }
    return count;
}

std::optional<uint64_t> PkgArchive::find_pfs_offset() const {
    std::ifstream ifs(path_, std::ios::binary | std::ios::ate);
    if (!ifs) return std::nullopt;
    const auto file_size = static_cast<uint64_t>(ifs.tellg());

    const uint64_t candidates[3] = { header_.pfs_image_offset, header_.content_offset, header_.body_offset };
    for (uint64_t off : candidates) {
        if (off == 0 || off + 16 > file_size) continue;
        uint8_t buf[8] = {0};
        ifs.seekg(static_cast<std::streamoff>(off + 8), std::ios::beg);
        ifs.read(reinterpret_cast<char*>(buf), 8);
        uint64_t magic = 0;
        for (int i = 0; i < 8; ++i) magic |= static_cast<uint64_t>(buf[i]) << (i * 8);
        if (magic == PFS_MAGIC) {
            return off;
        }
    }
    return std::nullopt;
}

PfsImage PkgArchive::open_pfs(const std::string& passcode,
                              std::optional<std::array<uint8_t, 32>> provided_ekpfs) const {
    const auto off = find_pfs_offset();
    if (!off) {
        throw std::runtime_error("No unencrypted PFS image found inside PKG (may be encrypted)");
    }
    auto ekpfs = provided_ekpfs;
    if (!ekpfs && header_.content_id.size() >= 36 && passcode.size() == 32) {
        ekpfs = PfsCrypto::derive_ekpfs(header_.content_id, passcode);
    }
    return PfsImage::open_from_file(path_, *off, ekpfs);
}

} // namespace ps4::pkg
