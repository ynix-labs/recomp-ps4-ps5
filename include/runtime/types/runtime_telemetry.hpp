#pragma once

#include <cstdint>
#include <string>
#include <unordered_map>
#include <vector>

namespace ps4::runtime {

/// Métricas e contadores de execução coletados durante o runtime.
struct RuntimeTelemetry {
    uint64_t hle_calls = 0;
    uint64_t unknown_syscalls = 0;
    uint64_t unresolved_targets = 0;
    uint64_t log_entries = 0;
    std::unordered_map<std::string, uint64_t> per_function_counts;
    std::vector<std::string> recent_issues;
};

} // namespace ps4::runtime
