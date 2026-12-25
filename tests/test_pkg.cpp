#include "pkg/param_json_parser.hpp"
#include "pkg/pfs_crypto.hpp"
#include "pkg/pfs_image.hpp"
#include "pkg/pkg_archive.hpp"
#include "pkg/sfo_parser.hpp"

#include <algorithm>
#include <cassert>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <vector>

namespace fs = std::filesystem;

namespace {

void write_be16(uint8_t* p, uint16_t v) {
    p[0] = static_cast<uint8_t>((v >> 8) & 0xFF);
    p[1] = static_cast<uint8_t>(v & 0xFF);
}

void write_be32(uint8_t* p, uint32_t v) {
    p[0] = static_cast<uint8_t>((v >> 24) & 0xFF);
    p[1] = static_cast<uint8_t>((v >> 16) & 0xFF);
    p[2] = static_cast<uint8_t>((v >> 8) & 0xFF);
    p[3] = static_cast<uint8_t>(v & 0xFF);
}

void write_be64(uint8_t* p, uint64_t v) {
    write_be32(p, static_cast<uint32_t>(v >> 32));
    write_be32(p + 4, static_cast<uint32_t>(v & 0xFFFFFFFFu));
}

void write_le16(uint8_t* p, uint16_t v) {
    p[0] = static_cast<uint8_t>(v & 0xFF);
    p[1] = static_cast<uint8_t>((v >> 8) & 0xFF);
}

void write_le32(uint8_t* p, uint32_t v) {
    p[0] = static_cast<uint8_t>(v & 0xFF);
    p[1] = static_cast<uint8_t>((v >> 8) & 0xFF);
    p[2] = static_cast<uint8_t>((v >> 16) & 0xFF);
    p[3] = static_cast<uint8_t>((v >> 24) & 0xFF);
}

void write_le64(uint8_t* p, uint64_t v) {
    write_le32(p, static_cast<uint32_t>(v & 0xFFFFFFFFu));
    write_le32(p + 4, static_cast<uint32_t>(v >> 32));
}

void write_entry(uint8_t* p, uint32_t id, uint32_t fn_off, uint32_t flags1, uint32_t offset, uint32_t size) {
    write_be32(p + 0x00, id);
    write_be32(p + 0x04, fn_off);
    write_be32(p + 0x08, flags1);
    write_be32(p + 0x0C, 0);
    write_be32(p + 0x10, offset);
    write_be32(p + 0x14, size);
}

std::vector<uint8_t> build_synthetic_sfo() {
    // 2 entries: "TITLE" ("Ynix Test Game") and "TITLE_ID" ("CUSA99999")
    const std::string k1 = "TITLE";
    const std::string k2 = "TITLE_ID";
    const std::string v1 = "Ynix Test Game";
    const std::string v2 = "CUSA99999";

    const uint32_t key_table_off = 20 + 2 * 16; // 52
    const uint32_t data_table_off = key_table_off + 16; // aligned
    const uint32_t total = data_table_off + 32;

    std::vector<uint8_t> sfo(total, 0);
    write_le32(sfo.data() + 0x00, ps4::pkg::SFO_MAGIC);
    write_le32(sfo.data() + 0x04, 0x00000101);
    write_le32(sfo.data() + 0x08, key_table_off);
    write_le32(sfo.data() + 0x0C, data_table_off);
    write_le32(sfo.data() + 0x10, 2);

    // Index 0: TITLE
    write_le16(sfo.data() + 20 + 0, 0);
    write_le16(sfo.data() + 20 + 2, 0x0204);
    write_le32(sfo.data() + 20 + 4, static_cast<uint32_t>(v1.size() + 1));
    write_le32(sfo.data() + 20 + 8, 16);
    write_le32(sfo.data() + 20 + 12, 0);

    // Index 1: TITLE_ID
    write_le16(sfo.data() + 36 + 0, static_cast<uint16_t>(k1.size() + 1));
    write_le16(sfo.data() + 36 + 2, 0x0204);
    write_le32(sfo.data() + 36 + 4, static_cast<uint32_t>(v2.size() + 1));
    write_le32(sfo.data() + 36 + 8, 16);
    write_le32(sfo.data() + 36 + 12, 16);

    std::memcpy(sfo.data() + key_table_off, k1.c_str(), k1.size() + 1);
    std::memcpy(sfo.data() + key_table_off + k1.size() + 1, k2.c_str(), k2.size() + 1);
    std::memcpy(sfo.data() + data_table_off, v1.c_str(), v1.size() + 1);
    std::memcpy(sfo.data() + data_table_off + 16, v2.c_str(), v2.size() + 1);
    return sfo;
}

void create_synthetic_pkg(const fs::path& pkg_path) {
    const std::vector<uint8_t> name_table = {
        0x00,
        's','c','e','_','s','y','s','/','p','a','r','a','m','.','s','f','o', 0x00, // offset 1
        'e','b','o','o','t','.','b','i','n', 0x00                                  // offset 19
    };
    const std::vector<uint8_t> param_data = build_synthetic_sfo();
    const std::vector<uint8_t> eboot_data = { 0x7F, 'E', 'L', 'F', 0x02 };

    const uint32_t table_offset = 0x80;
    const uint32_t entry_count = 3;
    const uint32_t data_start = table_offset + entry_count * 32;

    const uint32_t name_off = data_start;
    const uint32_t param_off = name_off + static_cast<uint32_t>(name_table.size());
    const uint32_t eboot_off = param_off + static_cast<uint32_t>(param_data.size());
    const uint32_t total_size = eboot_off + static_cast<uint32_t>(eboot_data.size());

    std::vector<uint8_t> buf(total_size, 0);
    write_be32(buf.data() + 0x00, ps4::pkg::PKG_MAGIC);
    write_be32(buf.data() + 0x04, 0x00000001);
    write_be32(buf.data() + 0x0C, 2);
    write_be32(buf.data() + 0x10, entry_count);
    write_be16(buf.data() + 0x14, 0);
    write_be16(buf.data() + 0x16, 0);
    write_be32(buf.data() + 0x18, table_offset);
    write_be64(buf.data() + 0x20, data_start);
    write_be64(buf.data() + 0x28, total_size - data_start);

    const char* cid = "UP0001-CUSA99999_00-SYNTHETICTEST000";
    std::memcpy(buf.data() + 0x40, cid, std::strlen(cid));
    write_be32(buf.data() + 0x6C, static_cast<uint32_t>(ps4::pkg::ContentType::App));

    write_entry(buf.data() + table_offset + 0 * 32, 0x0200, 0,  0, name_off,  static_cast<uint32_t>(name_table.size()));
    write_entry(buf.data() + table_offset + 1 * 32, 0x1000, 1,  0, param_off, static_cast<uint32_t>(param_data.size()));
    write_entry(buf.data() + table_offset + 2 * 32, 0x2000, 19, 0, eboot_off, static_cast<uint32_t>(eboot_data.size()));

    std::memcpy(buf.data() + name_off,  name_table.data(), name_table.size());
    std::memcpy(buf.data() + param_off, param_data.data(), param_data.size());
    std::memcpy(buf.data() + eboot_off, eboot_data.data(), eboot_data.size());

    std::ofstream out(pkg_path, std::ios::binary);
    out.write(reinterpret_cast<const char*>(buf.data()), static_cast<std::streamsize>(buf.size()));
}

} // namespace

int main() {
    const fs::path tmp_dir = fs::temp_directory_path() / "ps4_pkg_test";
    fs::remove_all(tmp_dir);
    fs::create_directories(tmp_dir);

    const fs::path pkg_path = tmp_dir / "synthetic.pkg";
    create_synthetic_pkg(pkg_path);

    const auto pkg = ps4::pkg::PkgArchive::open(pkg_path.string());
    assert(pkg.header().magic == ps4::pkg::PKG_MAGIC);
    assert(pkg.header().content_id == "UP0001-CUSA99999_00-SYNTHETICTEST000");
    assert(pkg.entries().size() == 3);

    const auto* param = pkg.find_entry_by_id(0x1000);
    assert(param != nullptr);
    assert(param->resolved_name == "sce_sys/param.sfo");

    const auto sfo = ps4::pkg::SfoDocument::parse(pkg.read_entry(*param));
    assert(sfo.get_string("TITLE") == "Ynix Test Game");
    assert(sfo.get_string("TITLE_ID") == "CUSA99999");

    const auto* eboot = pkg.find_entry_by_name("eboot.bin");
    assert(eboot != nullptr);
    assert(eboot->size == 5);

    const fs::path extract_dir = tmp_dir / "extracted";
    const size_t extracted = pkg.extract_all(extract_dir.string());
    assert(extracted == 3);
    assert(fs::exists(extract_dir / "sce_sys" / "param.sfo"));
    assert(fs::exists(extract_dir / "eboot.bin"));

    fs::remove_all(tmp_dir);

    // Test synthetic PFS image parsing & file extraction
    const fs::path pfs_path = fs::temp_directory_path() / "ps4_pfs_test.img";
    {
        const uint32_t blk_sz = 4096;
        std::vector<uint8_t> pfs(4 * blk_sz, 0);
        // Superblock at block 0
        write_le64(pfs.data() + 0x00, 1);
        write_le64(pfs.data() + 0x08, ps4::pkg::PFS_MAGIC);
        write_le32(pfs.data() + 0x20, blk_sz);
        write_le64(pfs.data() + 0x30, 2); // 2 dinodes: 0=root, 1=eboot.bin
        write_le64(pfs.data() + 0x48, 0); // superroot = 0

        // Dinodes at block 1
        uint8_t* d0 = pfs.data() + blk_sz;
        write_le16(d0 + 0x00, 0x4000); // S_IFDIR
        write_le64(d0 + 0x08, 32);     // 1 dirent (32 bytes)
        write_le32(d0 + 0x60, 1);      // 1 block
        write_le32(d0 + 0x64, 2);      // block 2

        uint8_t* d1 = pfs.data() + blk_sz + 0xA8;
        write_le16(d1 + 0x00, 0x8000); // S_IFREG
        write_le64(d1 + 0x08, 4);      // 4 bytes
        write_le32(d1 + 0x60, 1);      // 1 block
        write_le32(d1 + 0x64, 3);      // block 3

        // Root dir dirent at block 2: inode=1, type=2, name="eboot.bin" (9 chars), entsize=32
        uint8_t* dir = pfs.data() + 2 * blk_sz;
        write_le32(dir + 0x00, 1);
        write_le32(dir + 0x04, 2);
        write_le32(dir + 0x08, 9);
        write_le32(dir + 0x0C, 32);
        std::memcpy(dir + 0x10, "eboot.bin", 9);

        // File data at block 3: "\x7FELF"
        uint8_t* fdata = pfs.data() + 3 * blk_sz;
        fdata[0] = 0x7F; fdata[1] = 'E'; fdata[2] = 'L'; fdata[3] = 'F';

        std::ofstream out(pfs_path, std::ios::binary);
        out.write(reinterpret_cast<const char*>(pfs.data()), static_cast<std::streamsize>(pfs.size()));
    }

    const auto pfs_img = ps4::pkg::PfsImage::open_from_file(pfs_path.string(), 0);
    assert(pfs_img.block_size() == 4096);
    assert(pfs_img.entries().size() == 1);
    const auto* pfs_eboot = pfs_img.find_file("/eboot.bin");
    assert(pfs_eboot != nullptr);
    const auto pfs_data = pfs_img.read_file(*pfs_eboot);
    assert(pfs_data.size() == 4 && pfs_data[0] == 0x7F && pfs_data[1] == 'E');
    fs::remove(pfs_path);

    // Meta 42: Testes de PfsCrypto (SHA-256, HMAC-SHA256, EKPFS e XTS)
    {
        const uint8_t abc[] = {'a', 'b', 'c'};
        const auto h = ps4::pkg::PfsCrypto::sha256(abc, 3);
        // SHA256("abc") = ba7816bf 8f01cfea 414140de 5dae2223 ...
        assert(h[0] == 0xba && h[1] == 0x78 && h[2] == 0x16 && h[3] == 0xbf);
        assert(h[4] == 0x8f && h[5] == 0x01 && h[6] == 0xcf && h[7] == 0xea);

        const auto ekpfs = ps4::pkg::PfsCrypto::derive_ekpfs("UP2054-CUSA01664_00-PLAYDEADD11LIMBO");
        const std::array<uint8_t, 16> seed = {0x11,0x22,0x33,0x44,0x55,0x66,0x77,0x88,0x99,0xaa,0xbb,0xcc,0xdd,0xee,0xff,0x00};
        const auto keys1 = ps4::pkg::PfsCrypto::derive_pfs_xts_keys(ekpfs, seed, false);
        const auto keys2 = ps4::pkg::PfsCrypto::derive_pfs_xts_keys(ekpfs, seed, true);
        assert(keys1.data_key != keys2.data_key);

        // Meta 261: vetor XTS conhecido, independente do round-trip local.
        ps4::pkg::PfsXtsKeys known_xts{};
        known_xts.data_key = {0x27,0x18,0x28,0x18,0x28,0x45,0x90,0x45,
                              0x23,0x53,0x60,0x28,0x74,0x71,0x35,0x26};
        known_xts.tweak_key = {0x31,0x41,0x59,0x26,0x53,0x58,0x97,0x93,
                               0x23,0x84,0x62,0x64,0x33,0x83,0x27,0x95};
        std::array<uint8_t, 32> expected_xts = {
            0x27,0xa7,0x47,0x9b,0xef,0xa1,0xd4,0x76,0x48,0x9f,0x30,0x8c,0xd4,0xcf,0xa6,0xe2,
            0xa9,0x6e,0x4b,0xbe,0x32,0x08,0xff,0x25,0x28,0x7d,0xd3,0x81,0x96,0x16,0xe8,0x9c};
        std::vector<uint8_t> xts_vector(0x1000, 0);
        for (size_t i = 0; i < 32; ++i) xts_vector[i] = static_cast<uint8_t>(i);
        ps4::pkg::PfsCrypto::xts_encrypt_sectors(known_xts, 0, xts_vector.data(), xts_vector.size());
        assert(std::equal(expected_xts.begin(), expected_xts.end(), xts_vector.begin()));
        ps4::pkg::PfsCrypto::xts_decrypt_sectors(known_xts, 0, xts_vector.data(), xts_vector.size());
        for (size_t i = 0; i < expected_xts.size(); ++i) assert(xts_vector[i] == i);

        // Meta 43: PFS externo criptografado com AES-128-XTS contendo pfs_image.dat interno com eboot.bin
        const uint32_t blk_sz = 4096;
        // Constrói PFS interno (4 blocos) com /eboot.bin = "\x7FELF"
        std::vector<uint8_t> inner_pfs(13 * blk_sz, 0);
        write_le64(inner_pfs.data() + 0x00, 1);
        write_le64(inner_pfs.data() + 0x08, ps4::pkg::PFS_MAGIC);
        write_le32(inner_pfs.data() + 0x20, blk_sz);
        write_le64(inner_pfs.data() + 0x30, 2);
        write_le64(inner_pfs.data() + 0x48, 0);
        write_le16(inner_pfs.data() + blk_sz + 0x00, 0x4000);
        write_le64(inner_pfs.data() + blk_sz + 0x08, 32);
        write_le32(inner_pfs.data() + blk_sz + 0x60, 1);
        write_le32(inner_pfs.data() + blk_sz + 0x64, 2);
        write_le16(inner_pfs.data() + blk_sz + 0xA8 + 0x00, 0x8000);
        write_le64(inner_pfs.data() + blk_sz + 0xA8 + 0x08, 4);
        write_le32(inner_pfs.data() + blk_sz + 0xA8 + 0x60, 1);
        write_le32(inner_pfs.data() + blk_sz + 0xA8 + 0x64, 3);
        write_le32(inner_pfs.data() + 2 * blk_sz + 0x00, 1);
        write_le32(inner_pfs.data() + 2 * blk_sz + 0x04, 2);
        write_le32(inner_pfs.data() + 2 * blk_sz + 0x08, 9);
        write_le32(inner_pfs.data() + 2 * blk_sz + 0x0C, 32);
        std::memcpy(inner_pfs.data() + 2 * blk_sz + 0x10, "eboot.bin", 9);
        inner_pfs[3 * blk_sz + 0] = 0x7F; inner_pfs[3 * blk_sz + 1] = 'E';
        inner_pfs[3 * blk_sz + 2] = 'L';  inner_pfs[3 * blk_sz + 3] = 'F';

        // Constrói PFS externo assinado e criptografado (mode=0x0D).
        std::vector<uint8_t> outer_pfs(18 * blk_sz, 0);
        write_le64(outer_pfs.data() + 0x00, 1);
        write_le64(outer_pfs.data() + 0x08, ps4::pkg::PFS_MAGIC);
        write_le32(outer_pfs.data() + 0x1C, 0x0D); // signed | encrypted | newCrypt
        write_le32(outer_pfs.data() + 0x20, blk_sz);
        write_le64(outer_pfs.data() + 0x30, 2);
        write_le64(outer_pfs.data() + 0x48, 0);
        std::memcpy(outer_pfs.data() + 0x370, seed.data(), seed.size());

        write_le16(outer_pfs.data() + blk_sz + 0x00, 0x4000);
        write_le64(outer_pfs.data() + blk_sz + 0x08, blk_sz);
        write_le32(outer_pfs.data() + blk_sz + 0x60, 1);
        write_le32(outer_pfs.data() + blk_sz + 0x64 + 32, 2);
        write_le16(outer_pfs.data() + blk_sz + 0x2C8 + 0x00, 0x8000);
        write_le64(outer_pfs.data() + blk_sz + 0x2C8 + 0x08, inner_pfs.size());
        write_le32(outer_pfs.data() + blk_sz + 0x2C8 + 0x60, 13);
        for (uint32_t b = 0; b < 12; ++b) {
            write_le32(outer_pfs.data() + blk_sz + 0x2C8 + 0x64 + b * 36 + 32, 3 + b);
        }
        write_le32(outer_pfs.data() + blk_sz + 0x2C8 + 0x64 + 12 * 36 + 32, 16);
        write_le32(outer_pfs.data() + 16 * blk_sz + 32, 15);
        write_le32(outer_pfs.data() + 2 * blk_sz + 0x00, 1);
        write_le32(outer_pfs.data() + 2 * blk_sz + 0x04, 2);
        write_le32(outer_pfs.data() + 2 * blk_sz + 0x08, 13);
        write_le32(outer_pfs.data() + 2 * blk_sz + 0x0C, 32);
        std::memcpy(outer_pfs.data() + 2 * blk_sz + 0x10, "pfs_image.dat", 13);
        std::memcpy(outer_pfs.data() + 3 * blk_sz, inner_pfs.data(), inner_pfs.size());

        // Criptografa blocos 1..6 com XTS (setores 1..6)
        ps4::pkg::PfsCrypto::xts_encrypt_sectors(keys2, 1, outer_pfs.data() + blk_sz, 17 * blk_sz);

        // Uma EKPFS incorreta deve falhar na validação das chaves, sem lançar erro
        // de superbloco: use o PFS válido acima, mas criptografado com outra EKPFS.
        std::array<uint8_t, 32> wrong_ekpfs{};
        wrong_ekpfs.fill(0xAA);
        const auto rejected = ps4::pkg::PfsImage::open_from_bytes(outer_pfs, wrong_ekpfs);
        assert(rejected.is_encrypted() && !rejected.keys_valid());
        assert(!rejected.key_diagnostic().empty());

        // Meta 260: PkgArchive usa EKPFS externa sem armazená-la no pacote.
        fs::create_directories(tmp_dir);
        const fs::path encrypted_pkg_path = tmp_dir / "encrypted_pfs.pkg";
        constexpr size_t pfs_offset = 0x420;
        std::vector<uint8_t> encrypted_pkg(pfs_offset + outer_pfs.size(), 0);
        write_be32(encrypted_pkg.data(), ps4::pkg::PKG_MAGIC);
        const char* content_id = "UP2054-CUSA01664_00-PLAYDEADD11LIMBO";
        std::memcpy(encrypted_pkg.data() + 0x40, content_id, std::strlen(content_id));
        write_be64(encrypted_pkg.data() + 0x410, pfs_offset);
        write_be64(encrypted_pkg.data() + 0x418, outer_pfs.size());
        std::memcpy(encrypted_pkg.data() + pfs_offset, outer_pfs.data(), outer_pfs.size());
        {
            std::ofstream out(encrypted_pkg_path, std::ios::binary);
            out.write(reinterpret_cast<const char*>(encrypted_pkg.data()),
                      static_cast<std::streamsize>(encrypted_pkg.size()));
        }
        const auto encrypted_pkg_archive = ps4::pkg::PkgArchive::open(encrypted_pkg_path.string());
        const auto rejected_pkg_key = encrypted_pkg_archive.open_pfs({}, wrong_ekpfs);
        assert(rejected_pkg_key.is_encrypted() && !rejected_pkg_key.keys_valid());
        const auto opened_with_external_key = encrypted_pkg_archive.open_pfs({}, ekpfs);
        assert(opened_with_external_key.keys_valid());
        assert(opened_with_external_key.find_file("/eboot.bin") != nullptr);

        const auto mounted = ps4::pkg::PfsImage::open_from_bytes(std::move(outer_pfs), ekpfs);
        assert(!mounted.is_encrypted() && mounted.keys_valid());
        const auto* inner_eboot = mounted.find_file("/eboot.bin");
        assert(inner_eboot != nullptr);
        const auto inner_data = mounted.read_file(*inner_eboot);
        assert(inner_data.size() == 4 && inner_data[0] == 0x7F && inner_data[1] == 'E');

        const fs::path nested_extract = tmp_dir / "nested_pfs_extract";
        assert(mounted.extract_all(nested_extract) == 1);
        std::ifstream extracted_eboot(nested_extract / "eboot.bin", std::ios::binary);
        std::vector<uint8_t> extracted_bytes((std::istreambuf_iterator<char>(extracted_eboot)),
                                             std::istreambuf_iterator<char>());
        assert(extracted_bytes == inner_data);

    }

    // 5. Teste da Meta 80: parser de param.json (PS5 Prospero OS)
    {
        const std::string json_sample = R"({
            "titleId": "PPSA21703",
            "contentId": "EP6900-PPSA21703_00-0000000000000001",
            "contentVersion": "01.016.107",
            "requiredSystemSoftwareVersion": "0x09000000",
            "localizedParameters": {
                "defaultLanguage": "en-US",
                "en-US": {
                    "titleName": "Vampire Survivors"
                },
                "pt-BR": {
                    "titleName": "Vampire Survivors PT"
                }
            }
        })";
        const auto doc = ps4::pkg::ParamJsonDocument::parse_string(json_sample);
        assert(doc.title_id().has_value() && *doc.title_id() == "PPSA21703");
        assert(doc.content_id().has_value() && *doc.content_id() == "EP6900-PPSA21703_00-0000000000000001");
        assert(doc.content_version().has_value() && *doc.content_version() == "01.016.107");
        assert(doc.title_name().has_value() && *doc.title_name() == "Vampire Survivors");
        assert(doc.get_string("localizedParameters.pt-BR.titleName").value_or("") == "Vampire Survivors PT");
    }

    std::cout << "All PKG, SFO, param.json & PFS tests passed!\n";
    return 0;
}
