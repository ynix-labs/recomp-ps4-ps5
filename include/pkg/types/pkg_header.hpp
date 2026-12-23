#pragma once

#include <cstdint>
#include <string>

namespace ps4::pkg {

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
    uint64_t pfs_image_offset = 0;
    uint64_t pfs_image_size = 0;
    std::string content_id;
    uint32_t drm_type = 0;
    uint32_t content_type = 0;
};

} // namespace ps4::pkg
