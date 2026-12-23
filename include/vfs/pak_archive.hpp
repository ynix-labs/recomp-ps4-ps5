#pragma once

#include "vfs/models/pak_entry_meta.hpp"
#include "vfs/pak_crypto.hpp"
#include <cstdint>
#include <string>
#include <vector>

namespace ps4::vfs {

constexpr uint32_t PAK_MAGIC   = 0x4B415034; // "4PAK"
constexpr uint32_t PAK_VERSION = 1;

class PakWriter {
public:
    static void pack_directory(const std::string& input_dir,
                               const std::string& output_pak,
                               const Key256& key,
                               const std::string& virtual_prefix = "/app0");

    static void pack_entries(const std::vector<std::pair<std::string, std::vector<uint8_t>>>& files,
                             const std::string& output_pak,
                             const Key256& key);
};

class PakArchive {
public:
    static PakArchive open(const std::string& path, const Key256& key);

    const std::string& path() const { return path_; }
    const std::vector<PakEntryMeta>& entries() const { return entries_; }

    const PakEntryMeta* find_entry(const std::string& virtual_path) const;

    /// Decrypts and decompresses a single entry exclusively in RAM (never touches disk).
    std::vector<uint8_t> read_entry_ram(const PakEntryMeta& entry, const Key256& key) const;

    /// Extracts all entries to disk (authorized CLI use with valid key).
    size_t unpack_all(const std::string& output_dir, const Key256& key) const;

private:
    std::string path_;
    std::vector<PakEntryMeta> entries_;
};

} // namespace ps4::vfs
