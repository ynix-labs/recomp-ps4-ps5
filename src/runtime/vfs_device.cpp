#include "runtime/vfs_device.hpp"

#include <algorithm>
#include <filesystem>
#include <fstream>

namespace fs = std::filesystem;

namespace ps4::runtime {

namespace {

std::string strip_app0_prefix(const std::string& virtual_path) {
    std::string p = virtual_path;
    std::replace(p.begin(), p.end(), '\\', '/');
    if (p.rfind("/app0/", 0) == 0) {
        p = p.substr(6);
    } else if (p.rfind("app0/", 0) == 0) {
        p = p.substr(5);
    }
    while (!p.empty() && p.front() == '/') {
        p.erase(p.begin());
    }
    if (p.find("..") != std::string::npos) {
        return "";
    }
    return p;
}

} // namespace

VfsDevice& VfsDevice::instance() {
    static VfsDevice dev;
    return dev;
}

void VfsDevice::mount_pak(const std::string& pak_path, const vfs::Key256& key) {
    pak_ = vfs::PakArchive::open(pak_path, key);
    key_ = key;
    mounted_ = true;
}

void VfsDevice::mount_directory(const std::string& local_dir) {
    local_root_ = local_dir;
    dir_mounted_ = fs::exists(local_dir) && fs::is_directory(local_dir);
}

int32_t VfsDevice::open(const std::string& virtual_path) {
    if (!is_mounted()) return -1;

    OpenHandle h;
    if (mounted_) {
        if (const auto* entry = pak_.find_entry(virtual_path)) {
            h.decrypted_ram_data = pak_.read_entry_ram(*entry, key_);
            const int32_t fd = next_fd_++;
            handles_[fd] = std::move(h);
            return fd;
        }
    }

    if (dir_mounted_) {
        const std::string rel = strip_app0_prefix(virtual_path);
        if (rel.empty()) return -1;
        const fs::path full_path = fs::path(local_root_) / rel;
        if (!fs::exists(full_path) || !fs::is_regular_file(full_path)) {
            return -1;
        }
        std::ifstream ifs(full_path, std::ios::binary | std::ios::ate);
        if (!ifs) return -1;
        const auto sz = static_cast<size_t>(ifs.tellg());
        ifs.seekg(0, std::ios::beg);
        h.decrypted_ram_data.resize(sz);
        if (sz > 0) {
            ifs.read(reinterpret_cast<char*>(h.decrypted_ram_data.data()), static_cast<std::streamsize>(sz));
        }
        const int32_t fd = next_fd_++;
        handles_[fd] = std::move(h);
        return fd;
    }

    return -1;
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

bool VfsDevice::stat(const std::string& virtual_path, uint64_t& out_size) const {
    if (!is_mounted()) return false;
    if (mounted_) {
        if (const auto* entry = pak_.find_entry(virtual_path)) {
            out_size = entry->uncompressed_size;
            return true;
        }
    }
    if (dir_mounted_) {
        const std::string rel = strip_app0_prefix(virtual_path);
        if (rel.empty()) return false;
        const fs::path full_path = fs::path(local_root_) / rel;
        if (fs::exists(full_path) && fs::is_regular_file(full_path)) {
            out_size = static_cast<uint64_t>(fs::file_size(full_path));
            return true;
        }
    }
    return false;
}

bool VfsDevice::fstat(int32_t fd, uint64_t& out_size) const {
    auto it = handles_.find(fd);
    if (it == handles_.end()) return false;
    out_size = static_cast<uint64_t>(it->second.decrypted_ram_data.size());
    return true;
}

void VfsDevice::reset_for_tests() {
    handles_.clear();
    mounted_ = false;
    dir_mounted_ = false;
    local_root_.clear();
    key_.fill(0);
    next_fd_ = 100;
}

} // namespace ps4::runtime
