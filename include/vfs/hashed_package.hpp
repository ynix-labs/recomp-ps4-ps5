#pragma once

#include <cstdint>
#include <string>
#include <vector>

namespace ps4::vfs {

struct HashedPackageEntry {
    // Offset from the package's indexed data base (not from file byte zero).
    uint32_t offset = 0;
    uint32_t size = 0;
    uint32_t path_hash = 0;
};

/// Read-only index for the hashed 12-byte records used by Limbo's pkgps4 files.
class HashedPackage {
public:
    static constexpr uint32_t MAGIC = 0xDE6E77CB;
    static constexpr uint32_t RUNTIME_MAGIC = 0x171C28EA;

    static HashedPackage open(std::vector<uint8_t> data);
    static uint32_t hash_path(const char* path);

    const HashedPackageEntry* find_entry(const std::string& virtual_path) const;
    std::vector<uint8_t> read_entry(const HashedPackageEntry& entry) const;

private:
    std::vector<uint8_t> data_;
    size_t data_base_ = 0;
    std::vector<HashedPackageEntry> entries_;
};

} // namespace ps4::vfs
