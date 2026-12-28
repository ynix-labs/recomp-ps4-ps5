#include "runtime/gpu_backend.hpp"

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#endif

namespace ps4::runtime::gpu {

namespace {

#ifdef _WIN32
LRESULT CALLBACK video_out_wnd_proc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    if (msg == WM_CLOSE) {
        PostQuitMessage(0);
        DestroyWindow(hwnd);
        return 0;
    }
    if (msg == WM_DESTROY) {
        return 0;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}
#endif

} // namespace

VideoOutDevice& VideoOutDevice::instance() {
    static VideoOutDevice dev;
    return dev;
}

bool VideoOutDevice::vulkan_available() const {
#ifdef PS4_HAS_VULKAN
    return true;
#else
    return false;
#endif
}

int32_t VideoOutDevice::open(int32_t /*user_id*/) {
    if (!window_active_) enable_window_mode(1280, 720, "PS4 Recomp");
    return next_handle_++;
}

int32_t VideoOutDevice::register_buffers(int32_t handle, uint32_t /*start_idx*/, uint32_t count) {
    if (handle <= 0) return -1;
    registered_buffers_ += count;
    return 0;
}

int32_t VideoOutDevice::submit_flip(int32_t handle, uint32_t /*buffer_idx*/) {
    if (handle <= 0) return -1;
    if (window_active_) {
        pump_events();
    }
    stats_.flips++;
    return 0;
}

bool VideoOutDevice::enable_window_mode(uint32_t width, uint32_t height, const std::string& title) {
    close_window();
    should_close_ = false;
#ifdef _WIN32
    const wchar_t* cls_name = L"PS4RecompVideoOutWnd";
    HINSTANCE hinst = GetModuleHandleW(nullptr);
    WNDCLASSEXW wc{};
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = video_out_wnd_proc;
    wc.hInstance = hinst;
    wc.lpszClassName = cls_name;
    RegisterClassExW(&wc);

    std::wstring wtitle(title.begin(), title.end());
    HWND hwnd = CreateWindowExW(
        0, cls_name, wtitle.c_str(), WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT,
        static_cast<int>(width), static_cast<int>(height),
        nullptr, nullptr, hinst, nullptr);
    if (!hwnd) {
        return false;
    }
    native_hwnd_ = hwnd;
    window_active_ = true;
    ShowWindow(hwnd, SW_SHOW);
    UpdateWindow(hwnd);
    return true;
#else
    (void)width;
    (void)height;
    (void)title;
    return false;
#endif
}

void VideoOutDevice::close_window() {
#ifdef _WIN32
    if (native_hwnd_) {
        DestroyWindow(static_cast<HWND>(native_hwnd_));
        native_hwnd_ = nullptr;
    }
#endif
    window_active_ = false;
}

bool VideoOutDevice::pump_events() {
#ifdef _WIN32
    if (!window_active_) return !should_close_;
    MSG msg{};
    while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
        if (msg.message == WM_QUIT) {
            should_close_ = true;
        }
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
#endif
    return !should_close_;
}

void VideoOutDevice::set_graphics_api(GraphicsApiKind api) {
    bridge_.set_api(api);
}

void VideoOutDevice::submit_gnm_commands(const MemorySpace& mem,
                                         uint32_t count,
                                         uint64_t cmd_addrs_ptr,
                                         uint64_t cmd_sizes_ptr) {
    bridge_.set_api(GraphicsApiKind::OrbisGnm);
    bridge_.submit(mem, count, cmd_addrs_ptr, cmd_sizes_ptr, gpu_state_, stats_);
}

void VideoOutDevice::submit_agc_commands(const MemorySpace& mem,
                                         uint32_t count,
                                         uint64_t cmd_addrs_ptr,
                                         uint64_t cmd_sizes_ptr) {
    bridge_.set_api(GraphicsApiKind::ProsperoAgc);
    bridge_.submit(mem, count, cmd_addrs_ptr, cmd_sizes_ptr, gpu_state_, stats_);
}

void VideoOutDevice::reset_for_tests() {
    close_window();
    next_handle_ = 1;
    registered_buffers_ = 0;
    should_close_ = false;
    stats_ = GnmFrameStats{};
    gpu_state_ = GpuContextState{};
    bridge_.set_api(GraphicsApiKind::OrbisGnm);
}

} // namespace ps4::runtime::gpu
