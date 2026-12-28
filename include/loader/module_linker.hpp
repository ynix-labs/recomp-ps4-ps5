#pragma once

#include "loader/module_exports.hpp"
#include "loader/nid_resolver.hpp"
#include "loader/types/elf64_constants.hpp"
#include <algorithm>
#include <cctype>
#include <limits>
#include <stdexcept>
#include <unordered_map>

namespace ps4::loader {

inline std::string module_key(std::string name) {
    const auto slash = name.find_last_of("/\\");
    if (slash != std::string::npos) name.erase(0, slash + 1);
    const auto dot = name.find_last_of('.');
    if (dot != std::string::npos) name.erase(dot);
    for (auto& c : name) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    return name;
}

// Place one explicitly supplied PRX above the executable and resolve its own
// relocations and the consumer's imports. Other modules remain HLE imports.
inline size_t link_static_module(Ps4Binary& consumer, Ps4Binary module,
                                 const NidResolver* resolver = nullptr) {
    uint64_t end = 0;
    for (const auto& seg : consumer.segments) {
        if (seg.memsz > UINT64_MAX - seg.vaddr) throw std::runtime_error("Segment overflow");
        end = std::max(end, seg.vaddr + seg.memsz);
    }
    if (end > UINT64_MAX - 0x7fff) throw std::runtime_error("Module base overflow");
    const uint64_t base = (end + 0x7fff) & ~uint64_t(0x3fff);
    auto rebase = [base](uint64_t value) {
        if (value > UINT64_MAX - base) throw std::runtime_error("Module address overflow");
        return base + value;
    };
    // DT_INIT executa antes do ponto de entrada do PRX.
    const auto* init = module.find_segment_for_vaddr(module.init_function);
    if (module.init_function != 0 && init && init->is_executable())
        consumer.startup_functions.push_back(rebase(module.init_function));
    // A PRX pode ter um ponto de entrada válido no endereço virtual zero.
    const auto* startup = module.find_segment_for_vaddr(module.entry_point);
    if (startup && startup->is_executable())
        if (module.entry_point != module.init_function)
            consumer.startup_functions.push_back(rebase(module.entry_point));
    const auto key = module_key(module.source_path);
    struct Export { uint64_t address; bool executable; bool ambiguous; };
    std::unordered_map<std::string, Export> exports;
    std::unordered_map<std::string, uint64_t> definitions;
    for (const auto& sym : module.symbols) {
        if (sym.is_imported || sym.name.empty()) continue;
        const auto address = rebase(sym.address);
        definitions.emplace(sym.name, address);
        const auto* seg = module.find_segment_for_vaddr(sym.address);
        const bool executable = seg && seg->is_executable();
        const auto nid = sym.name.substr(0, sym.name.find('#'));
        if (resolver) {
            const auto hle = resolver->resolve_nid(nid, SdkProfile::OrbisPS4);
            if (hle && module_key(hle->module_name) == key) {
                consumer.hle_overrides[address] = hle->hle_stub_name;
                continue;
            }
        }
        auto [it, inserted] = exports.emplace(nid, Export{address, executable, false});
        if (!inserted && it->second.address != address) it->second.ambiguous = true;
    }
    size_t linked = 0;
    size_t routed_to_hle = 0;
    for (auto& rel : consumer.relocations) {
        if (rel.type != R_X86_64_JUMP_SLOT && rel.type != R_X86_64_GLOB_DAT && rel.type != R_X86_64_64) continue;
        const auto sep = rel.symbol_name.rfind('#');
        if (sep == std::string::npos || sep + 2 != rel.symbol_name.size()) continue;
        const auto symbol = std::find_if(consumer.symbols.begin(), consumer.symbols.end(),
            [&](const auto& s) { return s.is_imported && s.name == rel.symbol_name; });
        if (symbol == consumer.symbols.end()) continue;
        // Some PS5 ELFs retain the import index but omit its library-name table.
        // Since this linker is only called for an explicitly supplied PRX, a
        // unique matching NID in that module can resolve the import.
        if (symbol->has_import_context) {
            const auto mod = consumer.dynamic_info.import_module_names.find(symbol->import_module_index);
            if (mod != consumer.dynamic_info.import_module_names.end() && module_key(mod->second) != key) continue;
        }
        const auto it = exports.find(rel.symbol_name.substr(0, rel.symbol_name.find('#')));
        if (it == exports.end() || it->second.ambiguous) {
            if (resolver) {
                const auto hle = resolver->resolve_symbol(rel.symbol_name, SdkProfile::OrbisPS4);
                if (hle && module_key(hle->module_name) == key) ++routed_to_hle;
            }
            continue;
        }
        if (rel.addend < 0 && uint64_t(-(rel.addend + 1)) + 1 > it->second.address)
            throw std::runtime_error("Module relocation underflow");
        rel.type = R_X86_64_RELATIVE;
        rel.addend = static_cast<int64_t>(it->second.address + static_cast<uint64_t>(rel.addend));
        if (it->second.executable) consumer.additional_entry_points.push_back(it->second.address);
        ++linked;
    }
    if (!linked && !routed_to_hle)
        throw std::runtime_error("No unambiguous imports match the supplied module");
    for (auto& rel : module.relocations) {
        rel.offset = rebase(rel.offset);
        if (rel.type == R_X86_64_RELATIVE) {
            rel.addend = static_cast<int64_t>(rebase(static_cast<uint64_t>(rel.addend)));
        } else if (rel.type == R_X86_64_64 || rel.type == R_X86_64_GLOB_DAT || rel.type == R_X86_64_JUMP_SLOT) {
            if (const auto it = definitions.find(rel.symbol_name); it != definitions.end()) {
                rel.type = R_X86_64_RELATIVE;
                rel.addend = static_cast<int64_t>(it->second + static_cast<uint64_t>(rel.addend));
            }
        }
        consumer.relocations.push_back(std::move(rel));
    }
    for (auto& sym : module.symbols) {
        if (!sym.is_imported) sym.address = rebase(sym.address);
        consumer.symbols.push_back(std::move(sym));
    }
    for (auto& seg : module.segments) {
        seg.vaddr = rebase(seg.vaddr);
        consumer.segments.push_back(std::move(seg));
    }
    return linked;
}

} // namespace ps4::loader
