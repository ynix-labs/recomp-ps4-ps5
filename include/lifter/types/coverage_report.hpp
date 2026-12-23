#pragma once

#include <cstdint>
#include <string>
#include <utility>
#include <vector>

namespace ps4::lifter {

struct NidContextCoverage {
    uint8_t module_index = 0;
    uint8_t library_index = 0;
    size_t imports = 0;
    size_t resolved = 0;
    size_t unresolved = 0;
    std::string module_name;
    std::string library_name;
};

/// Relatório de cobertura de instruções x86-64 e NIDs do Orbis OS.
struct CoverageReport {
    size_t function_count = 0;
    size_t total_insns = 0;
    size_t decoded_insns = 0;
    size_t unknown_insns = 0;
    size_t imported_symbols = 0;
    size_t resolved_nids = 0;
    size_t imports_with_context = 0;
    std::vector<std::string> missing_nids;
    std::vector<NidContextCoverage> nid_contexts;
    std::vector<std::pair<uint8_t, size_t>> unknown_opcode_counts;
    std::vector<std::pair<uint8_t, size_t>> unknown_ff_extensions;
    std::vector<std::pair<uint8_t, size_t>> unknown_66_next_bytes;
    std::vector<std::pair<uint8_t, size_t>> unknown_0f_next_bytes;
    std::vector<std::pair<uint8_t, size_t>> unknown_0f38_next_bytes;
    std::vector<std::pair<uint8_t, size_t>> unknown_48_next_bytes;
    std::vector<std::pair<uint8_t, size_t>> unknown_48_83_extensions;

    double insn_coverage_percent() const {
        if (total_insns == 0) return 0.0;
        return (static_cast<double>(decoded_insns) * 100.0) / static_cast<double>(total_insns);
    }
};

} // namespace ps4::lifter
