#pragma once

#include "vfs/pak_archive.hpp"
#include <cstdint>
#include <string>
#include <unordered_map>
#include <vector>

namespace ps4::runtime {

/// Dispositivo de Sistema de Arquivos Virtual (VFS) do runtime Orbis OS.
class VfsDevice {
public:
    static VfsDevice& instance();

    /// Monta um container .pak criptografado (leitura exclusiva em RAM).
    void mount_pak(const std::string& pak_path, const vfs::Key256& key);

    /// Monta um diretório local sem criptografia para testes rápidos (/app0).
    void mount_directory(const std::string& local_dir);

    bool is_mounted() const { return mounted_ || dir_mounted_; }

    int32_t open(const std::string& virtual_path);
    int64_t read(int32_t fd, std::vector<uint8_t>& out_buf, size_t max_bytes);
    int64_t lseek(int32_t fd, int64_t offset, int32_t whence);
    int32_t close(int32_t fd);
    bool stat(const std::string& virtual_path, uint64_t& out_size) const;
    bool fstat(int32_t fd, uint64_t& out_size) const;

    void reset_for_tests();

private:
    VfsDevice() = default;

    struct OpenHandle {
        std::vector<uint8_t> decrypted_ram_data;
        size_t cursor = 0;
    };

    bool mounted_ = false;
    bool dir_mounted_ = false;
    std::string local_root_;
    vfs::PakArchive pak_;
    vfs::Key256 key_{};
    int32_t next_fd_ = 100;
    std::unordered_map<int32_t, OpenHandle> handles_;
};

} // namespace ps4::runtime
