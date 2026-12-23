#pragma once

#include "loader/enums/sdk_profile.hpp"
#include "loader/types/orbis_function_info.hpp"
#include <optional>
#include <string>
#include <unordered_map>

namespace ps4::loader {

/// Resolvedor de NIDs e símbolos separado por perfil de SDK (Comum, Orbis PS4 e Prospero PS5).
class NidResolver {
public:
    NidResolver();

    /// Resolve um NID buscando em todos os perfis (compatibilidade padrão).
    std::optional<OrbisFunctionInfo> resolve_nid(const std::string& nid) const;

    /// Resolve um NID restringindo ao perfil informado + símbolos comuns.
    std::optional<OrbisFunctionInfo> resolve_nid(const std::string& nid, SdkProfile profile) const;

    /// Resolve um símbolo (ou formato `NID#lib#mod`) buscando em todos os perfis.
    std::optional<OrbisFunctionInfo> resolve_symbol(const std::string& symbol_name) const;

    /// Resolve um símbolo restringindo ao perfil informado + símbolos comuns.
    std::optional<OrbisFunctionInfo> resolve_symbol(const std::string& symbol_name, SdkProfile profile) const;

    size_t known_count() const {
        return common_by_nid_.size() + orbis_by_nid_.size() + prospero_by_nid_.size();
    }

    size_t count_for_profile(SdkProfile profile) const;

private:
    using FnMap = std::unordered_map<std::string, OrbisFunctionInfo>;

    void register_fn(const std::string& nid,
                     const std::string& module_name,
                     const std::string& symbol_name,
                     const std::string& hle_stub_name,
                     SdkProfile profile = SdkProfile::Common);

    FnMap common_by_nid_;
    FnMap common_by_symbol_;
    FnMap orbis_by_nid_;
    FnMap orbis_by_symbol_;
    FnMap prospero_by_nid_;
    FnMap prospero_by_symbol_;
};

} // namespace ps4::loader
