#pragma once

#include "vfs/pak_archive.hpp"
#include <cstdint>
#include <string>
#include <unordered_map>
#include <vector>

namespace ps4::runtime {

class VfsDevice {
public:
    static VfsDevice& instance();

    void mount_pak(const std::string& pak_path, const vfs::Key256& key);
    bool is_mounted() const { return mounted_; }

    int32_t open(const std::string& virtual_path);
    int64_t read(int32_t fd, std::vector<uint8_t>& out_buf, size_t max_bytes);
    int64_t lseek(int32_t fd, int64_t offset, int32_t whence);
    int32_t close(int32_t fd);

    void reset_for_tests();

private:
    VfsDevice() = default;

    struct OpenHandle {
        std::vector<uint8_t> decrypted_ram_data;
        size_t cursor = 0;
    };

    bool mounted_ = false;
    vfs::PakArchive pak_;
    vfs::Key256 key_{};
    int32_t next_fd_ = 100;
    std::unordered_map<int32_t, OpenHandle> handles_;
};

} // namespace ps4::runtime
