#pragma once

#include "runtime/enums/log_level.hpp"
#include "runtime/types/runtime_telemetry.hpp"
#include <mutex>
#include <string>

namespace ps4::runtime {

/// Sistema centralizado de logs e telemetria de execução do runtime Orbis OS.
class RuntimeLogger {
public:
    static RuntimeLogger& instance();

    /// Define o nível mínimo de log exibido na saída padrão.
    void set_min_level(LogLevel level);
    LogLevel min_level() const;

    /// Registra uma mensagem formatada caso atinja o nível mínimo configurado.
    void log(LogLevel level, const std::string& category, const std::string& message);

    /// Contabiliza uma chamada a stub HLE pelo nome simbólico.
    void record_hle_call(const std::string& fn_name);

    /// Contabiliza uma syscall ainda não implementada.
    void record_unknown_syscall(uint64_t syscall_num);

    /// Retorna um retrato seguro das métricas acumuladas.
    RuntimeTelemetry telemetry_snapshot() const;

    /// Reinicia contadores e nível padrão para testes unitários.
    void reset_for_tests();

private:
    RuntimeLogger() = default;

    mutable std::mutex mtx_;
    LogLevel min_level_ = LogLevel::Info;
    RuntimeTelemetry telemetry_{};
};

} // namespace ps4::runtime
