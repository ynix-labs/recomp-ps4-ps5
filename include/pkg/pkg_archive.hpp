#pragma once

#include "pkg/pfs_image.hpp"
#include <cstdint>
#include <optional>
#include <string>
#include <vector>

namespace ps4::pkg {

constexpr uint32_t PKG_MAGIC = 0x7F434E54; // "\x7FCNT" (Big-Endian)

enum class ContentType : uint32_t {
    Unknown = 0,
    GameData = 0x1A,
    AddOn = 0x1B,
    Patch = 0x1C,
    App = 0x1D
};

struct PkgHeader {
    uint32_t magic = 0;
    uint32_t type = 0;
    uint32_t file_count = 0;
    uint32_t entry_count = 0;
    uint16_t sc_entry_count = 0;
    uint16_t entry_count_2 = 0;
    uint32_t table_offset = 0;
    uint32_t entry_data_size = 0;
    uint64_t body_offset = 0;
    uint64_t body_size = 0;
    uint64_t content_offset = 0;
    uint64_t content_size = 0;
    std::string content_id;
    uint32_t drm_type = 0;
    uint32_t content_type = 0;
};

struct PkgEntry {
    uint32_t id = 0;
    uint32_t filename_offset = 0;
    uint32_t flags1 = 0;
    uint32_t flags2 = 0;
    uint32_t offset = 0;
    uint32_t size = 0;
    std::string resolved_name;

    bool is_encrypted() const { return (flags1 & 0x80000000u) != 0; }
};

class PkgArchive {
public:
    static PkgArchive open(const std::string& path);

    const std::string& path() const { return path_; }
    const PkgHeader& header() const { return header_; }
    const std::vector<PkgEntry>& entries() const { return entries_; }

    /// Reads the raw bytes of a single entry from the PKG file on disk.
    std::vector<uint8_t> read_entry(const PkgEntry& entry) const;

    /// Finds an entry by its ID (e.g. 0x1000 for param.sfo) or resolved name.
    const PkgEntry* find_entry_by_id(uint32_t id) const;
    const PkgEntry* find_entry_by_name(const std::string& name) const;

    /// Extracts all entries into `output_dir`, returning the number of extracted files.
    size_t extract_all(const std::string& output_dir) const;

    /// Returns the offset of an embedded unencrypted PFS image if present.
    std::optional<uint64_t> find_pfs_offset() const;
    PfsImage open_pfs() const;

    static std::string well_known_name(uint32_t id);

private:
    std::string path_;
    PkgHeader header_{};
    std::vector<PkgEntry> entries_;
};

} // namespace ps4::pkg
