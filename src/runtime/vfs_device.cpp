#include "runtime/vfs_device.hpp"

#include <algorithm>
#include <filesystem>
#include <fstream>
#include <limits>

namespace fs = std::filesystem;

namespace ps4::runtime {

namespace {

std::string strip_prefix_rel(const std::string& virtual_path, const char* prefix_slash, const char* prefix_plain) {
    std::string p = virtual_path;
    std::replace(p.begin(), p.end(), '\\', '/');
    if (p.rfind(prefix_slash, 0) == 0) {
        p = p.substr(std::char_traits<char>::length(prefix_slash));
    } else if (p.rfind(prefix_plain, 0) == 0) {
        p = p.substr(std::char_traits<char>::length(prefix_plain));
    }
    while (!p.empty() && p.front() == '/') {
        p.erase(p.begin());
    }
    if (p.find("..") != std::string::npos) {
        return "";
    }
    return p;
}

std::string strip_app0_prefix(const std::string& virtual_path) {
    return strip_prefix_rel(virtual_path, "/app0/", "app0/");
}

bool is_savedata_path(const std::string& virtual_path) {
    return virtual_path.rfind("/savedata0/", 0) == 0 || virtual_path.rfind("savedata0/", 0) == 0;
}

} // namespace

std::string VfsDevice::resolve_data_path(const std::string& path) const {
    if (path.empty() || path.front() == '/' || path.rfind("app0/", 0) == 0 || data_folder_.empty()) return path;
    return data_folder_ + (data_folder_.back() == '/' ? "" : "/") + path;
}

VfsDevice& VfsDevice::instance() {
    static VfsDevice dev;
    return dev;
}

void VfsDevice::mount_pak(const std::string& pak_path, const vfs::Key256& key) {
    pak_ = vfs::PakArchive::open(pak_path, key);
    key_ = key;
    mounted_ = true;
    boot_package_loaded_ = false;
    runtime_package_loaded_ = false;
    boot_package_.reset();
    runtime_package_.reset();
}

void VfsDevice::mount_directory(const std::string& local_dir) {
    local_root_ = local_dir;
    dir_mounted_ = fs::exists(local_dir) && fs::is_directory(local_dir);
}

void VfsDevice::mount_savedata(const std::string& save_dir) {
    savedata_root_ = save_dir;
    if (!savedata_root_.empty()) {
        fs::create_directories(savedata_root_);
        savedata_mounted_ = fs::exists(savedata_root_) && fs::is_directory(savedata_root_);
    } else {
        savedata_mounted_ = false;
    }
}

void VfsDevice::umount_savedata() {
    savedata_mounted_ = false;
}

void VfsDevice::delete_savedata() {
    if (!savedata_root_.empty() && fs::exists(savedata_root_)) {
        fs::remove_all(savedata_root_);
    }
    savedata_mounted_ = false;
}

int32_t VfsDevice::open(const std::string& virtual_path) {
    const std::string resolved = resolve_data_path(virtual_path);
    if (!is_mounted()) return -1;

    OpenHandle h;
    if (savedata_mounted_ && is_savedata_path(virtual_path)) {
        const std::string rel = strip_prefix_rel(virtual_path, "/savedata0/", "savedata0/");
        if (rel.empty()) return -1;
        const fs::path full_path = fs::path(savedata_root_) / rel;
        if (fs::exists(full_path) && fs::is_regular_file(full_path)) {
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
    if (mounted_) {
        if (const auto* entry = pak_.find_entry(resolved)) {
            h.decrypted_ram_data = pak_.read_entry_ram(*entry, key_);
            const int32_t fd = next_fd_++;
            handles_[fd] = std::move(h);
            return fd;
        }
    }

    if (dir_mounted_) {
        const std::string rel = strip_app0_prefix(resolved);
        if (rel.empty()) return -1;
        const fs::path full_path = fs::path(local_root_) / rel;
        if (fs::exists(full_path) && fs::is_regular_file(full_path)) {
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
    }

    auto package_data = read_internal_package_path(resolved);
    if (!package_data.empty()) {
        h.decrypted_ram_data = std::move(package_data);
        const int32_t fd = next_fd_++;
        handles_[fd] = std::move(h);
        return fd;
    }

    return -1;
}

std::vector<uint8_t> VfsDevice::read_internal_package_path(const std::string& path) {
    if (!mounted_) return {};

    const auto load_package = [this](const char* package_path, bool& loaded,
                                     std::unique_ptr<vfs::HashedPackage>& package) {
        if (loaded) return;
        loaded = true;
        const auto* pak_entry = pak_.find_entry(package_path);
        if (!pak_entry) return;
        try {
            package = std::make_unique<vfs::HashedPackage>(
                vfs::HashedPackage::open(pak_.read_entry_ram(*pak_entry, key_)));
        } catch (const std::exception&) {
            package.reset();
        }
    };

    load_package("/app0/limbo_boot.pkgps4", boot_package_loaded_, boot_package_);
    if (boot_package_) {
        if (const auto* entry = boot_package_->find_entry(path)) {
            return boot_package_->read_entry(*entry);
        }
    }
    load_package("/app0/limbo_runtime.pkgps4", runtime_package_loaded_, runtime_package_);
    if (runtime_package_) {
        if (const auto* entry = runtime_package_->find_entry(path)) {
            return runtime_package_->read_entry(*entry);
        }
    }
    return {};
}

int32_t VfsDevice::open_write(const std::string& virtual_path, bool append) {
    const std::string resolved = resolve_data_path(virtual_path);
    std::string backing_path;
    if (savedata_mounted_ && is_savedata_path(virtual_path)) {
        const std::string rel = strip_prefix_rel(virtual_path, "/savedata0/", "savedata0/");
        if (rel.empty()) return -1;
        backing_path = (fs::path(savedata_root_) / rel).string();
    } else if (dir_mounted_) {
        const std::string rel = strip_app0_prefix(resolved);
        if (rel.empty()) return -1;
        backing_path = (fs::path(local_root_) / rel).string();
    } else {
        return -1;
    }
    const fs::path path(backing_path);
    std::error_code ec;
    fs::create_directories(path.parent_path(), ec);
    std::ofstream file(path, std::ios::binary | (append ? std::ios::app : std::ios::trunc));
    if (!file) return -1;
    OpenHandle handle;
    handle.backing_path = backing_path;
    handle.writable = true;
    handle.append = append;
    if (append && fs::exists(path)) {
        std::ifstream input(path, std::ios::binary | std::ios::ate);
        const auto size = static_cast<size_t>(input.tellg());
        handle.decrypted_ram_data.resize(size);
        input.seekg(0, std::ios::beg);
        if (size > 0) input.read(reinterpret_cast<char*>(handle.decrypted_ram_data.data()), static_cast<std::streamsize>(size));
        handle.cursor = size;
    }
    const int32_t fd = next_fd_++;
    handles_[fd] = std::move(handle);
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

int64_t VfsDevice::pread(int32_t fd, std::vector<uint8_t>& out_buf, size_t max_bytes, int64_t offset) const {
    if (offset < 0) return -1;
    const auto it = handles_.find(fd);
    if (it == handles_.end()) return -1;
    const auto& data = it->second.decrypted_ram_data;
    const size_t pos = static_cast<uint64_t>(offset) > data.size()
        ? data.size() : static_cast<size_t>(offset);
    const size_t count = std::min(max_bytes, data.size() - pos);
    out_buf.assign(data.begin() + static_cast<std::ptrdiff_t>(pos),
                   data.begin() + static_cast<std::ptrdiff_t>(pos + count));
    return static_cast<int64_t>(count);
}

int64_t VfsDevice::write(int32_t fd, const std::vector<uint8_t>& data) {
    auto it = handles_.find(fd);
    if (it == handles_.end() || !it->second.writable) return -1;
    auto& handle = it->second;
    if (handle.append) handle.cursor = handle.decrypted_ram_data.size();
    if (data.size() > std::numeric_limits<size_t>::max() - handle.cursor) return -1;
    const size_t end = handle.cursor + data.size();
    if (end > handle.decrypted_ram_data.size()) handle.decrypted_ram_data.resize(end, 0);
    if (!data.empty()) std::copy(data.begin(), data.end(), handle.decrypted_ram_data.begin() + static_cast<std::ptrdiff_t>(handle.cursor));
    handle.cursor = end;
    std::ofstream output(handle.backing_path, std::ios::binary | std::ios::trunc);
    if (!output) return -1;
    if (!handle.decrypted_ram_data.empty()) output.write(reinterpret_cast<const char*>(handle.decrypted_ram_data.data()), static_cast<std::streamsize>(handle.decrypted_ram_data.size()));
    return output ? static_cast<int64_t>(data.size()) : -1;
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
    const std::string resolved = resolve_data_path(virtual_path);
    if (!is_mounted()) return false;
    if (savedata_mounted_ && is_savedata_path(virtual_path)) {
        const std::string rel = strip_prefix_rel(virtual_path, "/savedata0/", "savedata0/");
        if (rel.empty()) return false;
        const fs::path full_path = fs::path(savedata_root_) / rel;
        if (fs::exists(full_path) && fs::is_regular_file(full_path)) {
            out_size = static_cast<uint64_t>(fs::file_size(full_path));
            return true;
        }
        return false;
    }
    if (mounted_) {
        if (const auto* entry = pak_.find_entry(resolved)) {
            out_size = entry->uncompressed_size;
            return true;
        }
    }
    if (dir_mounted_) {
        const std::string rel = strip_app0_prefix(resolved);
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

std::vector<uint8_t> VfsDevice::read_decompressed(const std::string& virtual_path,
                                                  vfs::CompressionCodec codec,
                                                  size_t expected_size) {
    const int32_t fd = open(virtual_path);
    if (fd < 0) {
        return {};
    }
    uint64_t sz = 0;
    (void)fstat(fd, sz);
    std::vector<uint8_t> raw;
    if (sz > 0) {
        read(fd, raw, static_cast<size_t>(sz));
    }
    close(fd);
    return vfs::DecompressionManager::instance().decompress(codec, raw.data(), raw.size(), expected_size);
}

void VfsDevice::reset_for_tests() {
    handles_.clear();
    data_folder_.clear();
    mounted_ = false;
    dir_mounted_ = false;
    savedata_mounted_ = false;
    local_root_.clear();
    savedata_root_.clear();
    key_.fill(0);
    boot_package_loaded_ = false;
    runtime_package_loaded_ = false;
    boot_package_.reset();
    runtime_package_.reset();
    next_fd_ = 100;
}

} // namespace ps4::runtime
