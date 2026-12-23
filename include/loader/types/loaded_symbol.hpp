#pragma once

#include <cstdint>
#include <string>

namespace ps4::loader {

struct LoadedSymbol {
    std::string name;
    uint64_t address = 0;
    uint64_t size = 0;
    uint8_t  type = 0;
    bool     is_imported = false;
    bool     has_import_context = false;
    uint8_t  import_library_index = 0;
    uint8_t  import_module_index = 0;

    void parse_import_context() {
        static constexpr char kNidAlphabet[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+-";
        if (!is_imported) return;
        const size_t module_sep = name.rfind('#');
        if (module_sep == std::string::npos || module_sep + 2 != name.size() || module_sep == 0) return;
        const size_t library_sep = name.rfind('#', module_sep - 1);
        if (library_sep == std::string::npos || library_sep + 2 != module_sep) return;
        const auto decode = [](char id) -> int {
            for (int i = 0; kNidAlphabet[i] != '\0'; ++i) if (kNidAlphabet[i] == id) return i;
            return -1;
        };
        const int library = decode(name[library_sep + 1]);
        const int module = decode(name[module_sep + 1]);
        if (library < 0 || module < 0) return;
        import_library_index = static_cast<uint8_t>(library);
        import_module_index = static_cast<uint8_t>(module);
        has_import_context = true;
    }
};

} // namespace ps4::loader
