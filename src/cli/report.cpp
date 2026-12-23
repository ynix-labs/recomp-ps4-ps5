#include "report.hpp"
#include "loader/nid_resolver.hpp"
#include "lifter/x86_lifter.hpp"
#include <algorithm>
#include <iomanip>
#include <iostream>
#include <map>
#include <sstream>
#include <vector>

namespace {
std::string json_string(const std::string& s) {
    std::ostringstream out;
    out << '"';
    for (unsigned char c : s) {
        if (c == '"' || c == '\\') out << '\\' << static_cast<char>(c);
        else if (c < 32) out << "\\u" << std::hex << std::setw(4) << std::setfill('0') << unsigned(c);
        else out << static_cast<char>(c);
    }
    return out.str() + '"';
}
std::string hex_byte(unsigned b) {
    std::ostringstream out;
    out << std::hex << std::uppercase << std::setw(2) << std::setfill('0') << b;
    return out.str();
}
// Normalize register bits out of VEX prefixes. This is an opcode group, not a mnemonic.
std::string opcode_group(const uint8_t* p, size_t n) {
    if (!n) return "end";
    size_t i = 0;
    while (i < n && (p[i] == 0x66 || p[i] == 0xF2 || p[i] == 0xF3 ||
           p[i] == 0xF0 || (p[i] >= 0x40 && p[i] <= 0x4F))) ++i;
    if (i >= n) return "prefix";
    if (p[i] == 0xC5 && i + 2 < n)
        return "vex.01." + hex_byte(p[i+1] & 7) + "." + hex_byte(p[i+2]);
    if (p[i] == 0xC4 && i + 3 < n)
        return "vex." + hex_byte(p[i+1] & 31) + "." + hex_byte(p[i+2] & 7) + "." + hex_byte(p[i+3]);
    std::string key;
    if (i && p[i-1] == 0x66) key = "66.";
    else if (i && p[i-1] == 0xF2) key = "F2.";
    else if (i && p[i-1] == 0xF3) key = "F3.";
    key += hex_byte(p[i++]);
    if (key == "0F" && i < n) {
        key += "." + hex_byte(p[i++]);
        if ((key == "0F.38" || key == "0F.3A") && i < n) key += "." + hex_byte(p[i]);
    }
    return key;
}
struct Group { size_t count = 0; uint64_t address = 0; };
}

void print_function_location(const ps4::loader::Ps4Binary& bin, uint64_t address) {
    const auto functions = ps4::lifter::X86Lifter::lift_program(bin);
    const ps4::lifter::LiftedFunction* found = nullptr;
    for (const auto& fn : functions) {
        for (const auto& insn : fn.insns) {
            if (address >= insn.address && address - insn.address < insn.length &&
                (!found || fn.start_addr > found->start_addr)) found = &fn;
        }
    }
    if (found) std::cout << "{\"name\":" << json_string(found->name) << ",\"start\":" << found->start_addr << "}\n";
    else std::cout << "null\n";
}

void print_report_json(const ps4::loader::Ps4Binary& bin) {
    const auto functions = ps4::lifter::X86Lifter::lift_program(bin);
    ps4::loader::NidResolver resolver;
    size_t total = 0, unknown = 0;
    std::map<std::string, Group> groups;
    for (const auto& fn : functions) for (const auto& insn : fn.insns) {
        ++total;
        if (insn.kind != ps4::lifter::OpKind::Unknown) continue;
        ++unknown;
        const auto* seg = bin.find_segment_for_vaddr(insn.address);
        if (!seg || insn.address - seg->vaddr >= seg->data.size()) continue;
        const size_t offset = static_cast<size_t>(insn.address - seg->vaddr);
        const auto key = opcode_group(seg->data.data() + offset, std::min<size_t>(8, seg->data.size() - offset));
        auto& group = groups[key];
        if (!group.count || insn.address < group.address) group.address = insn.address;
        ++group.count;
    }
    std::vector<std::pair<std::string, Group>> ranked(groups.begin(), groups.end());
    std::sort(ranked.begin(), ranked.end(), [](const auto& a, const auto& b) {
        return a.second.count != b.second.count ? a.second.count > b.second.count : a.first < b.first;
    });
    std::cout << "{\"schema\":1,\"scope\":\"discovered_lifted_functions\",\"functions\":" << functions.size()
              << ",\"instructions\":" << total << ",\"unknown\":" << unknown << ",\"unknown_groups\":[";
    bool comma = false;
    for (const auto& [key, group] : ranked) {
        if (comma) std::cout << ',';
        comma = true;
        std::cout << "{\"prefix\":" << json_string(key) << ",\"count\":" << group.count
                  << ",\"address\":" << group.address << '}';
    }
    std::cout << "],\"imports\":[";
    comma = false;
    for (const auto& sym : bin.symbols) {
        if (!sym.is_imported || sym.name.empty()) continue;
        const auto mapped = resolver.resolve_symbol(sym.name);
        if (comma) std::cout << ',';
        comma = true;
        const char* status = !mapped ? "missing" :
            mapped->hle_stub_name == "ps4::runtime::orbis::orbis_syscall" ? "placeholder" : "mapped";
        std::cout << "{\"symbol\":" << json_string(sym.name) << ",\"status\":" << json_string(status)
                  << ",\"name\":" << json_string(mapped ? mapped->symbol_name : "")
                  << ",\"module\":" << json_string(mapped ? mapped->module_name : "")
                  << ",\"handler\":" << json_string(mapped ? mapped->hle_stub_name : "") << '}';
    }
    std::cout << "]}\n";
}

