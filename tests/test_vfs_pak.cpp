#include "runtime/cpu_context.hpp"
#include "runtime/orbis_hle.hpp"
#include "runtime/vfs_device.hpp"
#include "vfs/pak_archive.hpp"
#include "vfs/pak_crypto.hpp"
#include "vfs/pak_writer.hpp"
#include "vfs/hashed_package.hpp"

#include <cassert>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

namespace fs = std::filesystem;

namespace {

void append_u32(std::vector<uint8_t>& bytes, uint32_t value) {
    for (unsigned shift = 0; shift < 32; shift += 8) {
        bytes.push_back(static_cast<uint8_t>(value >> shift));
    }
}

std::vector<uint8_t> make_hashed_package(const std::string& path,
                                         const std::vector<uint8_t>& payload) {
    constexpr uint32_t count = 1;
    constexpr uint32_t payload_offset = 16 + count * 12;
    std::vector<uint8_t> bytes;
    bytes.reserve(payload_offset + payload.size());
    append_u32(bytes, count);
    append_u32(bytes, ps4::vfs::HashedPackage::MAGIC);
    append_u32(bytes, 0);
    append_u32(bytes, payload_offset);
    append_u32(bytes, ps4::vfs::HashedPackage::hash_path(path.c_str()));
    append_u32(bytes, payload_offset);
    append_u32(bytes, static_cast<uint32_t>(payload.size()));
    bytes.resize(4 + count * 12 + payload_offset);
    bytes.insert(bytes.end(), payload.begin(), payload.end());
    return bytes;
}

std::vector<uint8_t> make_runtime_hashed_package(const std::string& path,
                                                 const std::vector<uint8_t>& payload) {
    constexpr uint32_t count_with_data_slot = 2;
    constexpr uint32_t data_base = 4 + count_with_data_slot * 12;
    constexpr uint32_t data_offset = 12;
    constexpr uint32_t payload_offset = data_base + data_offset;
    std::vector<uint8_t> bytes;
    append_u32(bytes, count_with_data_slot);
    append_u32(bytes, ps4::vfs::HashedPackage::RUNTIME_MAGIC);
    append_u32(bytes, 0);
    append_u32(bytes, data_offset);
    append_u32(bytes, ps4::vfs::HashedPackage::hash_path(path.c_str()));
    append_u32(bytes, data_offset);
    append_u32(bytes, static_cast<uint32_t>(payload.size()));
    bytes.resize(payload_offset);
    bytes.insert(bytes.end(), payload.begin(), payload.end());
    return bytes;
}

} // namespace

int main() {
    const fs::path tmp_dir = fs::temp_directory_path() / "ps4_vfs_pak_test";
    fs::remove_all(tmp_dir);
    fs::create_directories(tmp_dir);

    const fs::path pak_path = tmp_dir / "data.pak";
    const auto master_key = ps4::vfs::derive_key("secret-author-passphrase");
    const auto wrong_key  = ps4::vfs::derive_key("wrong-passphrase");

    const std::string payload_str =
        "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
        "PS4_ENCRYPTED_ASSET_STREAM_OK";
    const std::vector<uint8_t> payload(payload_str.begin(), payload_str.end());
    const std::string white_path = "Textures/White.gnf";
    const std::vector<uint8_t> white_payload{'G', 'N', 'F', ' ', 0x01, 0x02, 0x03};
    const auto boot_package = make_hashed_package(white_path, white_payload);
    assert(ps4::vfs::HashedPackage::hash_path("textures/white.gnf") == 0xC59FEB6Au);
    const auto parsed_boot_package = ps4::vfs::HashedPackage::open(boot_package);
    const auto* white_entry = parsed_boot_package.find_entry("/app0/textures/white.GNF");
    assert(white_entry != nullptr);
    assert(parsed_boot_package.read_entry(*white_entry) == white_payload);
    assert(parsed_boot_package.find_entry("/app0/textures/missing.gnf") == nullptr);
    const std::string runtime_asset_path = "data/runtime/runtime_asset.bin";
    const std::vector<uint8_t> runtime_asset_payload{'R', 'U', 'N', 'T', 'I', 'M', 'E'};
    const auto runtime_package = make_runtime_hashed_package(runtime_asset_path, runtime_asset_payload);
    const auto parsed_runtime_package = ps4::vfs::HashedPackage::open(runtime_package);
    const auto* runtime_entry = parsed_runtime_package.find_entry("/app0/data/runtime/runtime_asset.bin");
    assert(runtime_entry != nullptr);
    assert(parsed_runtime_package.read_entry(*runtime_entry) == runtime_asset_payload);
    auto invalid_package = boot_package;
    invalid_package[20] = 0xFF;
    invalid_package[21] = 0xFF;
    invalid_package[22] = 0xFF;
    invalid_package[23] = 0xFF;
    bool rejected_invalid_package = false;
    try {
        (void)ps4::vfs::HashedPackage::open(std::move(invalid_package));
    } catch (const std::exception&) {
        rejected_invalid_package = true;
    }
    assert(rejected_invalid_package);

    // 1. Pack & encrypt entries into data.pak
    ps4::vfs::PakWriter::pack_entries(
        {{"/app0/data/level01.bin", payload}, {"/app0/limbo_boot.pkgps4", boot_package},
         {"/app0/limbo_runtime.pkgps4", runtime_package}},
        pak_path.string(),
        master_key);
    assert(fs::exists(pak_path));

    // 2. Wrong key must be rejected by Poly1305 AEAD
    bool rejected_wrong_key = false;
    try {
        (void)ps4::vfs::PakArchive::open(pak_path.string(), wrong_key);
    } catch (const std::exception&) {
        rejected_wrong_key = true;
    }
    assert(rejected_wrong_key);

    // 3. Mount in VfsDevice and read exclusively in RAM via sceKernelOpen/Lseek/Read/Close
    ps4::runtime::VfsDevice::instance().reset_for_tests();
    ps4::runtime::VfsDevice::instance().mount_pak(pak_path.string(), master_key);
    assert(ps4::runtime::VfsDevice::instance().is_mounted());

    ps4::runtime::CpuContext ctx{};
    ps4::runtime::MemorySpace mem(2 * 1024 * 1024, 0x00400000);

    const std::string vpath = "/app0/data/level01.bin";
    mem.write_bytes(0x00410000, vpath.c_str(), vpath.size() + 1);
    ctx.rdi() = 0x00410000;
    ps4::runtime::orbis::sceKernelOpen(ctx, mem);
    const int64_t fd = static_cast<int64_t>(ctx.rax());
    assert(fd >= 100);

    // Pread lê pelo offset sem deslocar o cursor usado por read/lseek.
    ctx.rdi() = static_cast<uint64_t>(fd);
    ctx.rsi() = 0x00421000;
    ctx.rdx() = 29;
    ctx.rcx() = 52;
    ps4::runtime::orbis::sceKernelPread(ctx, mem);
    assert(ctx.rax() == 29);
    char pread_buf[30] = {0};
    mem.read_bytes(0x00421000, pread_buf, 29);
    assert(std::string(pread_buf) == "PS4_ENCRYPTED_ASSET_STREAM_OK");
    ctx.rdi() = static_cast<uint64_t>(fd);
    ctx.rsi() = 0x00422000;
    ctx.rdx() = 6;
    ctx.rcx() = 0;
    ps4::runtime::orbis::sceKernelPread(ctx, mem);
    assert(ctx.rax() == 6);
    char cursor_buf[7] = {0};
    mem.read_bytes(0x00422000, cursor_buf, 6);
    assert(std::string(cursor_buf) == "AAAAAA");
    ctx.rcx() = -1;
    ps4::runtime::orbis::sceKernelPread(ctx, mem);
    assert(static_cast<int64_t>(ctx.rax()) == -1);
    ctx.rcx() = static_cast<uint64_t>(payload.size() + 10);
    ps4::runtime::orbis::sceKernelPread(ctx, mem);
    assert(ctx.rax() == 0);

    // Seek to offset 52 ("PS4_ENCRYPTED_ASSET_STREAM_OK")
    ctx.rdi() = static_cast<uint64_t>(fd);
    ctx.rsi() = 52;
    ctx.rdx() = 0; // SEEK_SET
    ps4::runtime::orbis::sceKernelLseek(ctx, mem);
    assert(ctx.rax() == 52);

    ctx.rdi() = static_cast<uint64_t>(fd);
    ctx.rsi() = 0x00420000;
    ctx.rdx() = 29;
    ps4::runtime::orbis::sceKernelRead(ctx, mem);
    assert(ctx.rax() == 29);

    char out_buf[30] = {0};
    mem.read_bytes(0x00420000, out_buf, 29);
    assert(std::string(out_buf) == "PS4_ENCRYPTED_ASSET_STREAM_OK");

    ctx.rdi() = static_cast<uint64_t>(fd);
    ps4::runtime::orbis::sceKernelClose(ctx, mem);
    assert(ctx.rax() == 0);

    // An asset missing from the direct PAK index resolves through Limbo's hashed package.
    const fs::path empty_overlay = tmp_dir / "empty_overlay";
    fs::create_directories(empty_overlay);
    ps4::runtime::VfsDevice::instance().mount_directory(empty_overlay.string());
    const std::string white_vpath = "/app0/textures/white.GNF";
    mem.write_bytes(0x00410000, white_vpath.c_str(), white_vpath.size() + 1);
    ctx.rdi() = 0x00410000;
    ps4::runtime::orbis::sceKernelOpen(ctx, mem);
    const int64_t white_fd = static_cast<int64_t>(ctx.rax());
    assert(white_fd >= 100);
    ctx.rdi() = static_cast<uint64_t>(white_fd);
    ctx.rsi() = 0x00423000;
    ctx.rdx() = white_payload.size();
    ps4::runtime::orbis::sceKernelRead(ctx, mem);
    assert(ctx.rax() == white_payload.size());
    std::vector<uint8_t> white_out(white_payload.size());
    mem.read_bytes(0x00423000, white_out.data(), white_out.size());
    assert(white_out == white_payload);
    ctx.rdi() = static_cast<uint64_t>(white_fd);
    ps4::runtime::orbis::sceKernelClose(ctx, mem);
    assert(ctx.rax() == 0);

    const std::string runtime_vpath = "/app0/data/runtime/runtime_asset.bin";
    mem.write_bytes(0x00410000, runtime_vpath.c_str(), runtime_vpath.size() + 1);
    ctx.rdi() = 0x00410000;
    ps4::runtime::orbis::sceKernelOpen(ctx, mem);
    const int64_t runtime_fd = static_cast<int64_t>(ctx.rax());
    assert(runtime_fd >= 100);
    ctx.rdi() = static_cast<uint64_t>(runtime_fd);
    ctx.rsi() = 0x00424000;
    ctx.rdx() = runtime_asset_payload.size();
    ps4::runtime::orbis::sceKernelRead(ctx, mem);
    assert(ctx.rax() == runtime_asset_payload.size());
    std::vector<uint8_t> runtime_out(runtime_asset_payload.size());
    mem.read_bytes(0x00424000, runtime_out.data(), runtime_out.size());
    assert(runtime_out == runtime_asset_payload);
    ctx.rdi() = static_cast<uint64_t>(runtime_fd);
    ps4::runtime::orbis::sceKernelClose(ctx, mem);
    assert(ctx.rax() == 0);

    // 4. Tamper with 1 byte in data.pak and verify AEAD catches it
    {
        std::fstream fs_tamper(pak_path, std::ios::binary | std::ios::in | std::ios::out);
        fs_tamper.seekp(-10, std::ios::end);
        char b = 0;
        fs_tamper.read(&b, 1);
        b ^= 0xFF;
        fs_tamper.seekp(-10, std::ios::end);
        fs_tamper.write(&b, 1);
    }
    bool rejected_tamper = false;
    try {
        (void)ps4::vfs::PakArchive::open(pak_path.string(), master_key);
    } catch (const std::exception&) {
        rejected_tamper = true;
    }
    assert(rejected_tamper);

    ps4::runtime::VfsDevice::instance().reset_for_tests();

    // 5. Teste do modo dev sem criptografia (VfsDevice::mount_directory)
    {
        const fs::path dev_dir = tmp_dir / "dev_app0";
        fs::create_directories(dev_dir);
        {
            std::ofstream dev_file(dev_dir / "dev_asset.txt", std::ios::binary);
            dev_file << "DEV_MODE_LOOSE_OK";
        }
        ps4::runtime::VfsDevice::instance().mount_directory(dev_dir.string());
        assert(ps4::runtime::VfsDevice::instance().is_mounted());

        const std::string dev_vpath = "/app0/dev_asset.txt";
        mem.write_bytes(0x00410000, dev_vpath.c_str(), dev_vpath.size() + 1);
        ctx.rdi() = 0x00410000;
        ps4::runtime::orbis::sceKernelOpen(ctx, mem);
        const int64_t dev_fd = static_cast<int64_t>(ctx.rax());
        assert(dev_fd >= 100);

        ctx.rdi() = static_cast<uint64_t>(dev_fd);
        ctx.rsi() = 0x00421000;
        ctx.rdx() = 17;
        ps4::runtime::orbis::sceKernelRead(ctx, mem);
        assert(ctx.rax() == 17);

        char dev_buf[18] = {0};
        mem.read_bytes(0x00421000, dev_buf, 17);
        assert(std::string(dev_buf) == "DEV_MODE_LOOSE_OK");

        ctx.rdi() = static_cast<uint64_t>(dev_fd);
        ps4::runtime::orbis::sceKernelClose(ctx, mem);
        assert(ctx.rax() == 0);
        ps4::runtime::VfsDevice::instance().reset_for_tests();
    }

    // 6. Teste da Meta 84: Camada de Descompressão/I/O Plugável (Kraken/Oodle + VfsDevice)
    {
        auto& dm = ps4::vfs::DecompressionManager::instance();
        dm.reset_for_tests();

        const uint8_t kraken_hdr[4] = {0x8C, 0x06, 0x01, 0x02};
        const uint8_t zlib_hdr[4]   = {0x78, 0x9C, 0x03, 0x00};
        assert(ps4::vfs::DecompressionManager::detect_codec(kraken_hdr, 4) == ps4::vfs::CompressionCodec::OodleKraken);
        assert(ps4::vfs::DecompressionManager::detect_codec(zlib_hdr, 4)   == ps4::vfs::CompressionCodec::Zlib);
        assert(!dm.has_codec(ps4::vfs::CompressionCodec::OodleKraken));

        class MockKrakenCodec final : public ps4::vfs::ICodecDecompressor {
        public:
            ps4::vfs::CompressionCodec codec() const override {
                return ps4::vfs::CompressionCodec::OodleKraken;
            }
            std::vector<uint8_t> decompress(const uint8_t* data, size_t size, size_t /*expected*/) const override {
                if (size < 2) return {};
                return std::vector<uint8_t>(data + 2, data + size);
            }
        };
        dm.register_codec(std::make_shared<MockKrakenCodec>());
        assert(dm.has_codec(ps4::vfs::CompressionCodec::OodleKraken));

        const fs::path dec_dir = tmp_dir / "dec_app0";
        fs::create_directories(dec_dir);
        {
            std::ofstream f(dec_dir / "stream.bin", std::ios::binary);
            const uint8_t payload[] = {0x8C, 0x06, 'O', 'K', '5'};
            f.write(reinterpret_cast<const char*>(payload), sizeof(payload));
        }
        ps4::runtime::VfsDevice::instance().mount_directory(dec_dir.string());
        const auto out = ps4::runtime::VfsDevice::instance().read_decompressed(
            "/app0/stream.bin", ps4::vfs::CompressionCodec::OodleKraken, 3);
        assert(out.size() == 3 && out[0] == 'O' && out[1] == 'K' && out[2] == '5');

        ps4::runtime::VfsDevice::instance().reset_for_tests();
        dm.reset_for_tests();
    }

    fs::remove_all(tmp_dir);
    std::cout << "All Meta 05, 15 & 84 VFS (Encrypted PAK + Dev Directory + Pluggable Decompression) tests passed!\n";
    return 0;
}
