#include "runtime/vfs_device.hpp"

#include <algorithm>

namespace ps4::runtime {

VfsDevice& VfsDevice::instance() {
    static VfsDevice dev;
    return dev;
}

void VfsDevice::mount_pak(const std::string& pak_path, const vfs::Key256& key) {
    pak_ = vfs::PakArchive::open(pak_path, key);
    key_ = key;
    mounted_ = true;
}

int32_t VfsDevice::open(const std::string& virtual_path) {
    if (!mounted_) return -1;
    const auto* entry = pak_.find_entry(virtual_path);
    if (!entry) return -1;

    OpenHandle h;
    h.decrypted_ram_data = pak_.read_entry_ram(*entry, key_);
    h.cursor = 0;

    const int32_t fd = next_fd_++;
    handles_[fd] = std::move(h);
    return fd;
}

int64_t VfsDevice::read(int32_t fd, std::vector<uint8_t>& out_buf, size_t max_bytes) {
    auto it = handles_.find(fd);
    if (it == handles_.end()) return -1;

    auto& h = it->second;
    if (h.cursor >= h.decrypted_ram_data.size()) {
        out_buf.clear();
        return 0;
    }

    const size_t to_read = std::min(max_bytes, h.decrypted_ram_data.size() - h.cursor);
    out_buf.assign(h.decrypted_ram_data.begin() + static_cast<std::ptrdiff_t>(h.cursor),
                   h.decrypted_ram_data.begin() + static_cast<std::ptrdiff_t>(h.cursor + to_read));
    h.cursor += to_read;
    return static_cast<int64_t>(to_read);
}

int64_t VfsDevice::lseek(int32_t fd, int64_t offset, int32_t whence) {
    auto it = handles_.find(fd);
    if (it == handles_.end()) return -1;

    auto& h = it->second;
    int64_t next = 0;
    if (whence == 0) next = offset;                                              // SEEK_SET
    else if (whence == 1) next = static_cast<int64_t>(h.cursor) + offset;        // SEEK_CUR
    else if (whence == 2) next = static_cast<int64_t>(h.decrypted_ram_data.size()) + offset; // SEEK_END
    else return -1;

    if (next < 0 || static_cast<size_t>(next) > h.decrypted_ram_data.size()) {
        return -1;
    }
    h.cursor = static_cast<size_t>(next);
    return next;
}

int32_t VfsDevice::close(int32_t fd) {
    return handles_.erase(fd) > 0 ? 0 : -1;
}

void VfsDevice::reset_for_tests() {
    handles_.clear();
    mounted_ = false;
    key_.fill(0);
    next_fd_ = 100;
}

} // namespace ps4::runtime
