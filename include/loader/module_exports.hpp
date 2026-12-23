#pragma once

#include "loader/types/ps4_binary.hpp"
#include <unordered_map>
#include <vector>

namespace ps4::loader {

struct ModuleExportCandidate {
    std::string import_name;
    uint64_t export_address = 0;
    bool ambiguous = false;
};

// NIDs are local to libraries. This identifies candidates for a supplied module.
inline std::vector<ModuleExportCandidate> find_module_export_candidates(
    const Ps4Binary& consumer, const Ps4Binary& module) {
    struct Export { uint64_t address; bool ambiguous; };
    std::unordered_map<std::string, Export> exports;
    for (const auto& symbol : module.symbols) {
        if (symbol.is_imported || !symbol.address || symbol.name.empty()) continue;
        const auto nid = symbol.name.substr(0, symbol.name.find('#'));
        auto [it, inserted] = exports.emplace(nid, Export{symbol.address, false});
        if (!inserted && it->second.address != symbol.address) it->second.ambiguous = true;
    }
    std::vector<ModuleExportCandidate> matches;
    for (const auto& symbol : consumer.symbols) {
        if (!symbol.is_imported || !symbol.has_import_context) continue;
        const auto nid = symbol.name.substr(0, symbol.name.find('#'));
        const auto it = exports.find(nid);
        if (it != exports.end())
            matches.push_back({symbol.name, it->second.address, it->second.ambiguous});
    }
    return matches;
}

} // namespace ps4::loader
