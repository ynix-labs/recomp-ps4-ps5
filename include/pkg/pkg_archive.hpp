#pragma once

#include "pkg/enums/content_type.hpp"
#include "pkg/types/pkg_entry.hpp"
#include "pkg/types/pkg_header.hpp"
#include "pkg/pfs_image.hpp"
#include <array>
#include <cstdint>
#include <optional>
#include <string>
#include <vector>

namespace ps4::pkg {

constexpr uint32_t PKG_MAGIC = 0x7F434E54; // "\x7FCNT" (Big-Endian)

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
    PfsImage open_pfs(const std::string& passcode = std::string(32, '0'),
                      std::optional<std::array<uint8_t, 32>> provided_ekpfs = std::nullopt) const;

    static std::string well_known_name(uint32_t id);

private:
    std::string path_;
    PkgHeader header_{};
    std::vector<PkgEntry> entries_;
};

} // namespace ps4::pkg
