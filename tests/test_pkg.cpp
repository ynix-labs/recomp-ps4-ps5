#include "pkg/pkg_archive.hpp"
#include "pkg/sfo_parser.hpp"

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
    std::cout << "All PKG & SFO tests passed!\n";
    return 0;
}
