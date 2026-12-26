#pragma once

#include "vfs/decompression_manager.hpp"
#include "vfs/pak_archive.hpp"
#include "vfs/hashed_package.hpp"
#include <cstdint>
#include <memory>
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
    void set_data_folder(const std::string& folder) { data_folder_ = folder; }
    const std::string& data_folder() const { return data_folder_; }

    /// Monta o diretório persistente de SaveData (/savedata0).
    void mount_savedata(const std::string& save_dir);
    void umount_savedata();
    void delete_savedata();
    bool savedata_mounted() const { return savedata_mounted_; }
    const std::string& savedata_root() const { return savedata_root_; }

    bool is_mounted() const { return mounted_ || dir_mounted_ || savedata_mounted_; }

    int32_t open(const std::string& virtual_path);
    int32_t open_write(const std::string& virtual_path, bool append = false);
    int64_t read(int32_t fd, std::vector<uint8_t>& out_buf, size_t max_bytes);
    int64_t pread(int32_t fd, std::vector<uint8_t>& out_buf, size_t max_bytes, int64_t offset) const;
    int64_t write(int32_t fd, const std::vector<uint8_t>& data);
    int64_t lseek(int32_t fd, int64_t offset, int32_t whence);
    int32_t close(int32_t fd);
    bool stat(const std::string& virtual_path, uint64_t& out_size) const;
    bool fstat(int32_t fd, uint64_t& out_size) const;

    /// Lê um arquivo virtual e aplica o codec de descompressão plugável configurado.
    std::vector<uint8_t> read_decompressed(const std::string& virtual_path,
                                           vfs::CompressionCodec codec,
                                           size_t expected_size = 0);

    void reset_for_tests();

private:
    VfsDevice() = default;

    struct OpenHandle {
        std::vector<uint8_t> decrypted_ram_data;
        size_t cursor = 0;
        std::string backing_path;
        bool writable = false;
        bool append = false;
    };

    bool mounted_ = false;
    bool dir_mounted_ = false;
    bool savedata_mounted_ = false;
    std::string local_root_;
    std::string data_folder_;
    std::string resolve_data_path(const std::string& path) const;
    std::vector<uint8_t> read_internal_package_path(const std::string& path);
    std::string savedata_root_;
    vfs::PakArchive pak_;
    vfs::Key256 key_{};
    bool boot_package_loaded_ = false;
    bool runtime_package_loaded_ = false;
    std::unique_ptr<vfs::HashedPackage> boot_package_;
    std::unique_ptr<vfs::HashedPackage> runtime_package_;
    int32_t next_fd_ = 100;
    std::unordered_map<int32_t, OpenHandle> handles_;
};

} // namespace ps4::runtime
