#pragma once

#include <optional>
#include <string>
#include <unordered_map>

namespace ps4::loader {

struct OrbisFunctionInfo {
    std::string nid;
    std::string module_name;
    std::string symbol_name;
    std::string hle_stub_name;
};

class NidResolver {
public:
    NidResolver();

    std::optional<OrbisFunctionInfo> resolve_nid(const std::string& nid) const;
    std::optional<OrbisFunctionInfo> resolve_symbol(const std::string& symbol_name) const;
    size_t known_count() const { return by_nid_.size(); }

private:
    void register_fn(const std::string& nid,
                     const std::string& module_name,
                     const std::string& symbol_name,
                     const std::string& hle_stub_name);

    std::unordered_map<std::string, OrbisFunctionInfo> by_nid_;
    std::unordered_map<std::string, OrbisFunctionInfo> by_symbol_;
};

} // namespace ps4::loader
