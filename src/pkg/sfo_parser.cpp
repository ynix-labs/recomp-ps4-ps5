#include "pkg/sfo_parser.hpp"

#include <cstring>
#include <stdexcept>

namespace ps4::pkg {

namespace {

uint16_t read_le16(const uint8_t* p) {
    return static_cast<uint16_t>(p[0] | (static_cast<uint16_t>(p[1]) << 8));
}

uint32_t read_le32(const uint8_t* p) {
    return static_cast<uint32_t>(p[0]) |
           (static_cast<uint32_t>(p[1]) << 8) |
           (static_cast<uint32_t>(p[2]) << 16) |
           (static_cast<uint32_t>(p[3]) << 24);
}

} // namespace

SfoDocument SfoDocument::parse(const std::vector<uint8_t>& bytes) {
    if (bytes.size() < 20) {
        throw std::runtime_error("SFO data too small");
    }
    if (read_le32(bytes.data()) != SFO_MAGIC) {
        throw std::runtime_error("Invalid SFO magic (expected \\0PSF)");
    }

    const uint32_t key_table_offset  = read_le32(bytes.data() + 0x08);
    const uint32_t data_table_offset = read_le32(bytes.data() + 0x0C);
    const uint32_t entry_count       = read_le32(bytes.data() + 0x10);

    if (20ULL + static_cast<uint64_t>(entry_count) * 16ULL > bytes.size()) {
        throw std::runtime_error("SFO index table exceeds buffer size");
    }

    SfoDocument doc;
    for (uint32_t i = 0; i < entry_count; ++i) {
        const uint8_t* idx = bytes.data() + 20 + i * 16;
        const uint16_t key_off  = read_le16(idx + 0x00);
        const uint16_t fmt      = read_le16(idx + 0x02);
        const uint32_t len      = read_le32(idx + 0x04);
        const uint32_t max_len  = read_le32(idx + 0x08);
        const uint32_t data_off = read_le32(idx + 0x0C);
        (void)max_len;

        const size_t abs_key = static_cast<size_t>(key_table_offset) + key_off;
        const size_t abs_val = static_cast<size_t>(data_table_offset) + data_off;
        if (abs_key >= bytes.size() || abs_val + len > bytes.size()) {
            continue;
        }

        const char* raw_key = reinterpret_cast<const char*>(bytes.data() + abs_key);
        const size_t key_len = strnlen(raw_key, bytes.size() - abs_key);

        SfoEntry entry;
        entry.key.assign(raw_key, key_len);
        entry.format = fmt;

        if (fmt == 0x0404 && len >= 4) {
            entry.int_value = read_le32(bytes.data() + abs_val);
        } else if (len > 0) {
            const char* raw_val = reinterpret_cast<const char*>(bytes.data() + abs_val);
            entry.str_value.assign(raw_val, strnlen(raw_val, len));
        }

        doc.entries_[entry.key] = std::move(entry);
    }

    return doc;
}

std::optional<std::string> SfoDocument::get_string(const std::string& key) const {
    auto it = entries_.find(key);
    if (it != entries_.end() && it->second.format != 0x0404) {
        return it->second.str_value;
    }
    return std::nullopt;
}

std::optional<uint32_t> SfoDocument::get_int(const std::string& key) const {
    auto it = entries_.find(key);
    if (it != entries_.end() && it->second.format == 0x0404) {
        return it->second.int_value;
    }
    return std::nullopt;
}

} // namespace ps4::pkg
