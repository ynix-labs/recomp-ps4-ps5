#include "runtime/logger.hpp"
#include "runtime/cpu_context.hpp"

#include <algorithm>
#include <array>
#include <chrono>
#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <sstream>

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <io.h>
#include <windows.h>
#else
#include <unistd.h>
#endif

namespace ps4::runtime {

namespace {

#ifdef _WIN32
BOOL WINAPI console_ctrl_handler(DWORD event) {
    if (event == CTRL_C_EVENT || event == CTRL_BREAK_EVENT || event == CTRL_CLOSE_EVENT ||
        event == CTRL_SHUTDOWN_EVENT) {
        auto& logger = RuntimeLogger::instance();
        logger.print_summary();
        if (event == CTRL_C_EVENT || event == CTRL_BREAK_EVENT) logger.wait_for_enter_on_exit();
    }
    return FALSE;
}
#endif

const char* level_tag(LogLevel level) {
    switch (level) {
        case LogLevel::Trace: return "TRACE";
        case LogLevel::Info:  return "INFO";
        case LogLevel::Warn:  return "WARN";
        case LogLevel::Error: return "ERROR";
    }
    return "INFO";
}

std::string timestamp_now() {
    const auto now = std::chrono::system_clock::now();
    const auto millis = std::chrono::duration_cast<std::chrono::milliseconds>(
        now.time_since_epoch()) % 1000;
    const std::time_t time = std::chrono::system_clock::to_time_t(now);
    std::tm local{};
#ifdef _WIN32
    localtime_s(&local, &time);
#else
    localtime_r(&time, &local);
#endif
    std::ostringstream out;
    out << std::put_time(&local, "%H:%M:%S") << '.'
        << std::setw(3) << std::setfill('0') << millis.count();
    return out.str();
}

void write_line(LogLevel level, const std::string& category, const std::string& message) {
    std::cout << '[' << timestamp_now() << "][" << level_tag(level) << "]["
              << category << "] " << message << '\n' << std::flush;
}

LogLevel parse_level(const char* value, bool& valid) {
    if (!value || !*value) return LogLevel::Info;
    std::string normalized(value);
    std::transform(normalized.begin(), normalized.end(), normalized.begin(),
                   [](unsigned char c) { return static_cast<char>(std::toupper(c)); });
    valid = true;
    if (normalized == "TRACE") return LogLevel::Trace;
    if (normalized == "INFO") return LogLevel::Info;
    if (normalized == "WARN" || normalized == "WARNING") return LogLevel::Warn;
    if (normalized == "ERROR") return LogLevel::Error;
    valid = false;
    return LogLevel::Info;
}

} // namespace

RuntimeLogger& RuntimeLogger::instance() {
    static RuntimeLogger logger;
    return logger;
}

void RuntimeLogger::initialize_console() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    SetConsoleCtrlHandler(console_ctrl_handler, TRUE);
#endif
    const char* configured_level = std::getenv("YNIX_LOG_LEVEL");
    if (!configured_level || !*configured_level) {
        set_min_level(LogLevel::Info);
        return;
    }
    bool valid = false;
    const LogLevel requested = parse_level(configured_level, valid);
    set_min_level(requested);
    if (!valid) {
        log(LogLevel::Warn, "Console", "YNIX_LOG_LEVEL inválido; usando INFO");
    }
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
    write_line(level, category, message);
}

void RuntimeLogger::log_unresolved_target(const std::string& category, uint64_t guest_address, uint64_t source_address,
                                          uint64_t object_address, uint64_t vtable_address) {
    std::ostringstream message;
    message << "Alvo indireto não registrado:";
    if (source_address != 0) {
        message << " source=0x" << std::hex << std::uppercase << source_address;
    }
    if (object_address != 0 || vtable_address != 0) {
        message << " this=0x" << std::hex << std::uppercase << object_address
                << " vtable=0x" << vtable_address;
    }
    message << " guest=0x" << std::hex << std::uppercase << guest_address;
    {
        std::lock_guard<std::mutex> lk(mtx_);
        telemetry_.unresolved_targets++;
        telemetry_.recent_issues.push_back("[" + category + "] " + message.str());
        if (telemetry_.recent_issues.size() > 5) telemetry_.recent_issues.erase(telemetry_.recent_issues.begin());
    }
    log(LogLevel::Warn, category, message.str());
}

void RuntimeLogger::log_vtable_slots(const MemorySpace& memory, uint64_t vtable_address,
                                     int64_t requested_offset, uint64_t unresolved_target) {
    std::ostringstream message;
    message << "Slots vtable: base=0x" << std::hex << std::uppercase << vtable_address
            << " solicitado=+0x" << static_cast<uint64_t>(requested_offset)
            << " alvo=0x" << unresolved_target;
    size_t emitted = 0;
    for (uint64_t offset = 0; offset <= 0x200 && emitted < 65; offset += sizeof(uint64_t)) {
        try {
            const uint64_t target = memory.read64(vtable_address + offset);
            if (target == 0) continue;
            message << (emitted++ == 0 ? " entries=" : ",");
            message << "+0x" << offset << "=0x" << target;
        } catch (const std::exception&) {
            break;
        }
    }
    if (emitted == 0) message << " entries=nenhum slot legível";
    else if (emitted == 65) message << ",...";
    log(LogLevel::Warn, "Vtable", message.str());
}

void RuntimeLogger::record_hle_call(const std::string& fn_name) {
    std::lock_guard<std::mutex> lk(mtx_);
    telemetry_.hle_calls++;
    const uint64_t function_calls = ++telemetry_.per_function_counts[fn_name];
    if (function_calls == 1 && static_cast<int>(LogLevel::Trace) >= static_cast<int>(min_level_)) {
        write_line(LogLevel::Trace, "HLE", fn_name + " (primeira chamada)");
    }
}

void RuntimeLogger::record_unknown_syscall(uint64_t syscall_num) {
    std::lock_guard<std::mutex> lk(mtx_);
    telemetry_.unknown_syscalls++;
    telemetry_.recent_issues.push_back("[OrbisHLE] Syscall não implementada: " + std::to_string(syscall_num));
    if (telemetry_.recent_issues.size() > 5) telemetry_.recent_issues.erase(telemetry_.recent_issues.begin());
    if (static_cast<int>(LogLevel::Warn) >= static_cast<int>(min_level_)) {
        write_line(LogLevel::Warn, "OrbisHLE",
                   "Syscall não implementada: " + std::to_string(syscall_num));
    }
}

void RuntimeLogger::wait_for_enter_on_exit() {
    print_summary();
    const char* pause_setting = std::getenv("YNIX_PAUSE_ON_EXIT");
    if (pause_setting && (pause_setting[0] == '0' || pause_setting[0] == 'n' || pause_setting[0] == 'N')) return;
#ifdef _WIN32
    if (!_isatty(_fileno(stdin))) return;
#else
    if (!isatty(STDIN_FILENO)) return;
#endif
    log(LogLevel::Info, "Console", "Execução encerrada. Pressione ENTER para fechar esta janela.");
    std::string line;
    std::getline(std::cin, line);
}

void RuntimeLogger::print_summary() {
    RuntimeTelemetry snapshot;
    {
        std::lock_guard<std::mutex> lk(mtx_);
        if (summary_printed_.exchange(true)) return;
        snapshot = telemetry_;
    }
    std::ostringstream summary;
    summary << "Resumo: HLE=" << snapshot.hle_calls
            << ", syscalls desconhecidas=" << snapshot.unknown_syscalls
            << ", alvos indiretos sem registro=" << snapshot.unresolved_targets
            << ", logs=" << snapshot.log_entries;
    log(LogLevel::Info, "Resumo", summary.str());
    if (!snapshot.recent_issues.empty()) {
        log(LogLevel::Info, "Resumo", "Problemas recentes (até 5):");
        for (const auto& issue : snapshot.recent_issues) log(LogLevel::Info, "Resumo", "- " + issue);
    } else {
        log(LogLevel::Info, "Resumo", "Nenhum problema registrado.");
    }
    std::vector<std::pair<std::string, uint64_t>> frequent_hle(snapshot.per_function_counts.begin(),
                                                               snapshot.per_function_counts.end());
    std::sort(frequent_hle.begin(), frequent_hle.end(), [](const auto& a, const auto& b) {
        return a.second > b.second;
    });
    const size_t count = std::min<size_t>(5, frequent_hle.size());
    for (size_t i = 0; i < count; ++i) {
        log(LogLevel::Info, "Resumo", "HLE mais chamada: " + frequent_hle[i].first + " x" +
            std::to_string(frequent_hle[i].second));
    }
}

RuntimeTelemetry RuntimeLogger::telemetry_snapshot() const {
    std::lock_guard<std::mutex> lk(mtx_);
    return telemetry_;
}

void RuntimeLogger::reset_for_tests() {
    std::lock_guard<std::mutex> lk(mtx_);
    min_level_ = LogLevel::Info;
    summary_printed_.store(false);
    telemetry_ = RuntimeTelemetry{};
}

} // namespace ps4::runtime
