#pragma once

#include "runtime/enums/log_level.hpp"
#include "runtime/types/runtime_telemetry.hpp"
#include <atomic>
#include <mutex>
#include <string>

namespace ps4::runtime {

class MemorySpace;

/// Sistema centralizado de logs e telemetria de execução do runtime Orbis OS.
class RuntimeLogger {
public:
    static RuntimeLogger& instance();

    /// Configura UTF-8 no console e lê YNIX_LOG_LEVEL (TRACE, INFO, WARN ou ERROR).
    void initialize_console();

    /// Define o nível mínimo de log exibido na saída padrão.
    void set_min_level(LogLevel level);
    LogLevel min_level() const;

    /// Registra uma mensagem formatada caso atinja o nível mínimo configurado.
    void log(LogLevel level, const std::string& category, const std::string& message);
    void log_unresolved_target(const std::string& category, uint64_t guest_address, uint64_t source_address = 0,
                               uint64_t object_address = 0, uint64_t vtable_address = 0);
    void log_vtable_slots(const MemorySpace& memory, uint64_t vtable_address, int64_t requested_offset,
                          uint64_t unresolved_target);

    /// Contabiliza uma chamada a stub HLE pelo nome simbólico.
    void record_hle_call(const std::string& fn_name);

    /// Contabiliza uma syscall ainda não implementada.
    void record_unknown_syscall(uint64_t syscall_num);

    /// Mantém a janela de console aberta até ENTER quando stdin é interativo.
    void wait_for_enter_on_exit();
    /// Exibe contadores e os problemas mais recentes ao encerrar a execução.
    void print_summary();

    /// Retorna um retrato seguro das métricas acumuladas.
    RuntimeTelemetry telemetry_snapshot() const;

    /// Reinicia contadores e nível padrão para testes unitários.
    void reset_for_tests();

private:
    RuntimeLogger() = default;

    mutable std::mutex mtx_;
    LogLevel min_level_ = LogLevel::Info;
    std::atomic<bool> summary_printed_{false};
    RuntimeTelemetry telemetry_{};
};

} // namespace ps4::runtime
