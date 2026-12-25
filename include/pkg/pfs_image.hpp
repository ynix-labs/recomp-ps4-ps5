#pragma once

#include "pkg/pfs_crypto.hpp"
#include "pkg/types/pfs_file_entry.hpp"
#include <array>
#include <cstdint>
#include <filesystem>
#include <optional>
#include <string>
#include <vector>

namespace ps4::pkg {

constexpr uint64_t PFS_MAGIC = 20130315ULL; // 0x01332A0B (data do formato PFS: 2013-03-15)

class PfsImage {
public:
    static PfsImage open_from_file(const std::string& path,
                                   uint64_t base_offset = 0,
                                   std::optional<std::array<uint8_t, 32>> ekpfs = std::nullopt);
    static PfsImage open_from_bytes(std::vector<uint8_t> bytes,
                                    std::optional<std::array<uint8_t, 32>> ekpfs = std::nullopt);

    uint32_t block_size() const { return block_size_; }
    uint64_t dinode_count() const { return ndinode_; }
    bool is_encrypted() const { return encrypted_; }
    bool keys_valid() const { return keys_valid_; }
    const std::string& key_diagnostic() const { return key_diagnostic_; }
    const std::vector<PfsFileEntry>& entries() const { return entries_; }

    const PfsFileEntry* find_file(const std::string& virtual_path) const;
    std::vector<uint8_t> read_file(const PfsFileEntry& entry) const;
    size_t extract_all(const std::filesystem::path& output_dir) const;

private:
    static PfsImage parse_impl(std::ifstream* ifs,
                               std::vector<uint8_t> mem_bytes,
                               const std::string& source_path,
                               uint64_t base_offset,
                               uint64_t total_size,
                               std::optional<std::array<uint8_t, 32>> ekpfs);

    std::string source_path_;
    uint64_t base_offset_ = 0;
    uint32_t block_size_ = 0;
    uint64_t ndinode_ = 0;
    bool encrypted_ = false;
    bool keys_valid_ = false;
    std::string key_diagnostic_;
    PfsXtsKeys xts_keys_{};
    std::vector<uint8_t> memory_image_;
    std::vector<PfsFileEntry> entries_;
};

} // namespace ps4::pkg
