#pragma once

#include "pkg/types/pfs_file_entry.hpp"
#include <cstdint>
#include <string>
#include <vector>

namespace ps4::pkg {

constexpr uint64_t PFS_MAGIC = 20130315ULL; // 0x01332A0B (data do formato PFS: 2013-03-15)

class PfsImage {
public:
    static PfsImage open_from_file(const std::string& path, uint64_t base_offset = 0);

    uint32_t block_size() const { return block_size_; }
    uint64_t dinode_count() const { return ndinode_; }
    const std::vector<PfsFileEntry>& entries() const { return entries_; }

    const PfsFileEntry* find_file(const std::string& virtual_path) const;
    std::vector<uint8_t> read_file(const PfsFileEntry& entry) const;

private:
    std::string source_path_;
    uint64_t base_offset_ = 0;
    uint32_t block_size_ = 0;
    uint64_t ndinode_ = 0;
    std::vector<PfsFileEntry> entries_;
};

} // namespace ps4::pkg
