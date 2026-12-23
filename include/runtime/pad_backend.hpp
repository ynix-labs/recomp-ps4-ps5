#pragma once

#include "runtime/cpu_context.hpp"
#include "runtime/types/pad_state.hpp"
#include <cstdint>
#include <mutex>
#include <unordered_set>

namespace ps4::runtime::pad {

/// Dispositivo de entrada de controle DualShock 4 / teclado do runtime Orbis OS.
class PadDevice {
public:
    static PadDevice& instance();

    int32_t init();
    int32_t open(int32_t user_id, int32_t type, int32_t index);
    int32_t close(int32_t handle);
    int32_t read_state(int32_t handle, MemorySpace& mem, uint64_t data_ptr);

    void enable_keyboard_input(bool enabled) { keyboard_enabled_ = enabled; }
    bool keyboard_input_enabled() const { return keyboard_enabled_; }

    /// Injeta estado virtual (botões e analógicos) para testes ou automação.
    void set_virtual_state(uint32_t buttons,
                           uint8_t lx = 128,
                           uint8_t ly = 128,
                           uint8_t rx = 128,
                           uint8_t ry = 128);

    bool is_initialized() const { return initialized_; }
    void reset_for_tests();

private:
    PadDevice() = default;

    mutable std::mutex mutex_;
    bool initialized_ = false;
    bool keyboard_enabled_ = false;
    int32_t next_handle_ = 1;
    std::unordered_set<int32_t> open_handles_;
    ScePadData virtual_state_{};
};

} // namespace ps4::runtime::pad
