#pragma once

#include <cstdint>
#include <optional>
#include <string>
#include <unordered_map>
#include <vector>

namespace ps4::pkg {

constexpr uint32_t SFO_MAGIC = 0x46535000; // "\x00PSF" (little-endian)

struct SfoEntry {
    std::string key;
    uint16_t format = 0; // 0x0004 = utf8-S, 0x0204 = utf8, 0x0404 = int32
    std::string str_value;
    uint32_t int_value = 0;
};

class SfoDocument {
public:
    static SfoDocument parse(const std::vector<uint8_t>& bytes);

    std::optional<std::string> get_string(const std::string& key) const;
    std::optional<uint32_t> get_int(const std::string& key) const;
    const std::unordered_map<std::string, SfoEntry>& entries() const { return entries_; }

private:
    std::unordered_map<std::string, SfoEntry> entries_;
};

} // namespace ps4::pkg
