#include "runtime/logger.hpp"

#include <iostream>

namespace ps4::runtime {

namespace {

const char* level_tag(LogLevel level) {
    switch (level) {
        case LogLevel::Trace: return "TRACE";
        case LogLevel::Info:  return "INFO";
        case LogLevel::Warn:  return "WARN";
        case LogLevel::Error: return "ERROR";
    }
    return "INFO";
}

} // namespace

RuntimeLogger& RuntimeLogger::instance() {
    static RuntimeLogger logger;
    return logger;
}

void RuntimeLogger::set_min_level(LogLevel level) {
    std::lock_guard<std::mutex> lk(mtx_);
    min_level_ = level;
}

LogLevel RuntimeLogger::min_level() const {
    std::lock_guard<std::mutex> lk(mtx_);
    return min_level_;
}

void RuntimeLogger::log(LogLevel level, const std::string& category, const std::string& message) {
    std::lock_guard<std::mutex> lk(mtx_);
    telemetry_.log_entries++;
    if (static_cast<int>(level) < static_cast<int>(min_level_)) {
        return;
    }
    std::cout << "[" << level_tag(level) << "][" << category << "] " << message << "\n";
}

void RuntimeLogger::record_hle_call(const std::string& fn_name) {
    std::lock_guard<std::mutex> lk(mtx_);
    telemetry_.hle_calls++;
    telemetry_.per_function_counts[fn_name]++;
}

void RuntimeLogger::record_unknown_syscall(uint64_t syscall_num) {
    std::lock_guard<std::mutex> lk(mtx_);
    telemetry_.unknown_syscalls++;
    if (static_cast<int>(LogLevel::Warn) >= static_cast<int>(min_level_)) {
        std::cout << "[WARN][OrbisHLE] Syscall não implementada: " << syscall_num << "\n";
    }
}

RuntimeTelemetry RuntimeLogger::telemetry_snapshot() const {
    std::lock_guard<std::mutex> lk(mtx_);
    return telemetry_;
}

void RuntimeLogger::reset_for_tests() {
    std::lock_guard<std::mutex> lk(mtx_);
    min_level_ = LogLevel::Info;
    telemetry_ = RuntimeTelemetry{};
}

} // namespace ps4::runtime
