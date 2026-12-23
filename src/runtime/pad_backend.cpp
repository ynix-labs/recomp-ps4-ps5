#include "runtime/pad_backend.hpp"

#include <chrono>

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#endif

namespace ps4::runtime::pad {

PadDevice& PadDevice::instance() {
    static PadDevice dev;
    return dev;
}

int32_t PadDevice::init() {
    std::lock_guard<std::mutex> lock(mutex_);
    initialized_ = true;
    return 0;
}

int32_t PadDevice::open(int32_t /*user_id*/, int32_t /*type*/, int32_t /*index*/) {
    std::lock_guard<std::mutex> lock(mutex_);
    if (!initialized_) initialized_ = true;
    const int32_t handle = next_handle_++;
    open_handles_.insert(handle);
    return handle;
}

int32_t PadDevice::close(int32_t handle) {
    std::lock_guard<std::mutex> lock(mutex_);
    return open_handles_.erase(handle) > 0 ? 0 : -1;
}

void PadDevice::set_virtual_state(uint32_t buttons, uint8_t lx, uint8_t ly, uint8_t rx, uint8_t ry) {
    std::lock_guard<std::mutex> lock(mutex_);
    virtual_state_.buttons = buttons;
    virtual_state_.left_stick_x = lx;
    virtual_state_.left_stick_y = ly;
    virtual_state_.right_stick_x = rx;
    virtual_state_.right_stick_y = ry;
    virtual_state_.connected = 1;
}

int32_t PadDevice::read_state(int32_t handle, MemorySpace& mem, uint64_t data_ptr) {
    if (handle <= 0 || data_ptr == 0) {
        return -1;
    }

    ScePadData pad{};
    {
        std::lock_guard<std::mutex> lock(mutex_);
        if (!open_handles_.empty() && open_handles_.find(handle) == open_handles_.end()) {
            return -1;
        }
        pad = virtual_state_;
    }

    pad.connected = 1;
    pad.timestamp = static_cast<uint64_t>(
        std::chrono::duration_cast<std::chrono::microseconds>(
            std::chrono::steady_clock::now().time_since_epoch())
            .count());

#ifdef _WIN32
    if (keyboard_enabled_) {
        auto key_down = [](int vk) { return (GetAsyncKeyState(vk) & 0x8000) != 0; };
        if (key_down('A') || key_down(VK_LEFT))  { pad.buttons |= 0x0080u; pad.left_stick_x = 0; }
        if (key_down('D') || key_down(VK_RIGHT)) { pad.buttons |= 0x0020u; pad.left_stick_x = 255; }
        if (key_down('W') || key_down(VK_UP))    { pad.buttons |= 0x0010u; pad.left_stick_y = 0; }
        if (key_down('S') || key_down(VK_DOWN))  { pad.buttons |= 0x0040u; pad.left_stick_y = 255; }
        if (key_down(VK_SPACE) || key_down('Z')) { pad.buttons |= 0x4000u; } // Cross
        if (key_down('X') || key_down(VK_ESCAPE)){ pad.buttons |= 0x2000u; } // Circle
        if (key_down(VK_RETURN))                 { pad.buttons |= 0x0008u; } // Options
    }
#endif

    mem.write_bytes(data_ptr, &pad, sizeof(pad));
    return 0;
}

void PadDevice::reset_for_tests() {
    std::lock_guard<std::mutex> lock(mutex_);
    initialized_ = false;
    keyboard_enabled_ = false;
    next_handle_ = 1;
    open_handles_.clear();
    virtual_state_ = ScePadData{};
}

} // namespace ps4::runtime::pad
