#pragma once

#include "vfs/models/crypto_types.hpp"
#include <cstdint>
#include <string>

namespace ps4::vfs {

struct PakEntryMeta {
    std::string virtual_path;
    uint64_t offset = 0;
    uint64_t compressed_size = 0;
    uint64_t uncompressed_size = 0;
    Nonce96  nonce{};
    Tag128   tag{};
};

} // namespace ps4::vfs
