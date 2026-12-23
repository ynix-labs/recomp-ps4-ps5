#pragma once

#include "runtime/types/loaded_module.hpp"
#include <cstdint>
#include <mutex>
#include <string>
#include <unordered_map>

namespace ps4::runtime {

/// Gerenciador de módulos dinâmicos PRX/SPRX carregados no runtime Orbis OS.
class ModuleManager {
public:
    static ModuleManager& instance();

    /// Carrega e registra um módulo PRX/SPRX, retornando seu handle (>= 1).
    int32_t load_module(const std::string& path);

    /// Descarrega um módulo pelo handle, retornando 0 em sucesso ou -1 se inválido.
    int32_t unload_module(int32_t handle);

    /// Registra um símbolo exportado associado ao handle de módulo informado.
    void register_symbol(int32_t handle, const std::string& symbol_name, uint64_t addr);

    /// Resolve o endereço virtual de um símbolo exportado pelo módulo (ou global se handle <= 0).
    bool resolve_symbol(int32_t handle, const std::string& symbol_name, uint64_t& out_addr) const;

    /// Verifica se o handle corresponde a um módulo ativo.
    bool is_loaded(int32_t handle) const;

    /// Limpa o estado do gerenciador entre execuções de teste.
    void reset_for_tests();

private:
    ModuleManager() = default;

    mutable std::mutex mutex_;
    int32_t next_handle_ = 1;
    std::unordered_map<int32_t, LoadedModule> modules_;
};

} // namespace ps4::runtime
