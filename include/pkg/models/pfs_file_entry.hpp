#pragma once

#include <cstdint>
#include <string>
#include <vector>

namespace ps4::pkg {

struct PfsFileEntry {
    uint32_t inode = 0;
    uint64_t size = 0;
    bool is_directory = false;
    std::string path; // e.g. "/eboot.bin", "/sce_module/libc.prx"
    std::vector<uint32_t> direct_blocks;
};

} // namespace ps4::pkg
