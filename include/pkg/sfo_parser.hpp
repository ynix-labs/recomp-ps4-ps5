#pragma once

#include "pkg/models/sfo_entry.hpp"
#include <cstdint>
#include <optional>
#include <string>
#include <unordered_map>
#include <vector>

namespace ps4::pkg {

constexpr uint32_t SFO_MAGIC = 0x46535000; // "\x00PSF" (little-endian)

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
