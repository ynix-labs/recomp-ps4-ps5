#pragma once

namespace ps4::runtime {

/// Níveis de severidade para o sistema de logs do runtime.
enum class LogLevel {
    Trace = 0,
    Info  = 1,
    Warn  = 2,
    Error = 3
};

} // namespace ps4::runtime
