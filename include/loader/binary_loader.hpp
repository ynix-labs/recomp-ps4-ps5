#pragma once

#include "loader/models/ps4_binary.hpp"
#include <string>
#include <vector>

namespace ps4::loader {

class BinaryLoader {
public:
    static Ps4Binary load_from_file(const std::string& path);
    static Ps4Binary load_from_bytes(const std::vector<uint8_t>& bytes, const std::string& name = "<memory>");
};

} // namespace ps4::loader
