#pragma once

// PragmataVR 1.3: PS5 DualSense for the mod menu (reference 2.1 STANDARDS.md "Controllers and keyboard", and
// LESSONS_LEARNED.md "DualSense without Steam Input: the mod menu won't open").
//
// Ported from RiftApartVR's dualsense.inc (Copyright (c) 2026 scubasteve2365, MIT licence, the same author as this mod).
//
// Pragmata reads a DualSense itself over HID when Steam Input is off, so the menu's XInput reader never sees it.
// Reading: the mod opens the pad's HID device itself (shared, read only) on its own thread; Windows gives every open
// handle a copy of each input report, so this takes nothing from the game. Report layouts (public, as in Linux
// hid-playstation):
//   USB report 0x01, 64 bytes: [1] LX [2] LY [3] RX [4] RY [5] L2 [6] R2 [8] hat (low 4 bits) and Square 0x10 Cross 0x20
//     Circle 0x40 Triangle 0x80, [9] L1 0x01 R1 0x02 L2 0x04 R2 0x08 Create 0x10 Options 0x20 L3 0x40 R3 0x80, [10] PS 0x01
//     Touchpad 0x02 Mute 0x04.
//   Bluetooth report 0x31: the same fields one byte later. Bluetooth report 0x01 before the full mode is switched on (10
//     bytes): [1] LX [2] LY [3] RX [4] RY [5] hat and face buttons [6] shoulders and sticks [7] PS [8] L2 [9] R2.
// The game's own reads (CreateFileW on a DualSense path, then ReadFile, and GetOverlappedResult for overlapped reads):
//   - menu open (or just closed): a neutral report, sticks centred, triggers and buttons released;
//   - menu closed: the same L3 + R3 handling as the Xbox pad (the pair is hidden while held, a short press is replayed),
//     so holding both sticks to open the menu does not also fire Overdrive.
//
// Included from VR.cpp only (after PragmataHud.hpp). Logs: "DUALSENSE ..." and "PADDS ..." lines.

#include <Windows.h>
#include <setupapi.h>
#include <hidsdi.h>
#include <MinHook.h>

#include <atomic>
#include <cstdint>
#include <map>
#include <mutex>
#include <set>
#include <string>
#include <vector>

#include <spdlog/spdlog.h>

#pragma comment(lib, "setupapi.lib")
#pragma comment(lib, "hid.lib")

namespace pragmatavr::ds {

struct DsState {
    WORD buttons; // XInput bits: up 1 down 2 left 4 right 8, Options 0x10 (Start), Create 0x20 (Back), L3 0x40, R3 0x80,
                  // L1 0x100, R1 0x200, Cross 0x1000 (A), Circle 0x2000 (B), Square 0x4000 (X), Triangle 0x8000 (Y)
    uint8_t lt, rt;
    float lx, ly; // -1..1, up positive
};

inline std::atomic<uint64_t> g_packed{0}; // buttons, triggers and sticks packed so one load is consistent
inline std::atomic<ULONGLONG> g_at{0};
inline std::atomic<bool> g_connected{false};
inline std::atomic<int> g_bus{0}; // 1 USB, 2 Bluetooth
inline std::atomic<uint32_t> g_game_reads{0}, g_game_pending{0}, g_game_blanked{0}, g_game_handles{0};

inline uint64_t pack(WORD b, uint8_t lt, uint8_t rt, int8_t lx, int8_t ly) {
    return (uint64_t)b | (uint64_t)lt << 16 | (uint64_t)rt << 24 | (uint64_t)(uint8_t)lx << 32 | (uint64_t)(uint8_t)ly << 40;
}

// The DualSense's state for the menu. False when no pad, or no report for half a second.
inline bool read_state(DsState* out) {
    const ULONGLONG at = g_at.load();
    if (!g_connected.load() || at == 0 || GetTickCount64() - at > 500) {
        return false;
    }
    const uint64_t p = g_packed.load();
    out->buttons = (WORD)(p & 0xffff);
    out->lt = (uint8_t)(p >> 16);
    out->rt = (uint8_t)(p >> 24);
    out->lx = (int8_t)(p >> 32) / 127.0f;
    out->ly = (int8_t)(p >> 40) / 127.0f;
    return true;
}

// Where LX sits (1 or 2), and whether it is the short Bluetooth report. False for reports it does not know.
inline bool layout(const uint8_t* r, DWORD n, int* off, bool* simple) {
    *simple = false;
    if (r[0] == 0x01 && n >= 64) *off = 1;
    else if (r[0] == 0x31 && n >= 64) *off = 2;
    else if (r[0] == 0x01 && n >= 10) {
        *off = 1;
        *simple = true;
    } else {
        return false;
    }
    return true;
}

inline bool decode(const uint8_t* r, DWORD n, WORD* buttons, uint8_t* lt, uint8_t* rt, int8_t* lx, int8_t* ly) {
    int off = 0;
    bool simple = false;
    if (!layout(r, n, &off, &simple)) {
        return false;
    }
    const uint8_t b0 = simple ? r[5] : r[off + 7];
    const uint8_t b1 = simple ? r[6] : r[off + 8];
    *lt = simple ? r[8] : r[off + 4];
    *rt = simple ? r[9] : r[off + 5];
    *lx = (int8_t)(r[off] - 128);
    *ly = (int8_t)(127 - r[off + 1]); // up is positive, as XInput
    WORD b = 0;
    switch (b0 & 0x0f) {
    case 0: b |= 1; break;
    case 1: b |= 1 | 8; break;
    case 2: b |= 8; break;
    case 3: b |= 2 | 8; break;
    case 4: b |= 2; break;
    case 5: b |= 2 | 4; break;
    case 6: b |= 4; break;
    case 7: b |= 1 | 4; break;
    default: break;
    }
    if (b0 & 0x10) b |= 0x4000;
    if (b0 & 0x20) b |= 0x1000;
    if (b0 & 0x40) b |= 0x2000;
    if (b0 & 0x80) b |= 0x8000;
    if (b1 & 0x01) b |= 0x100;
    if (b1 & 0x02) b |= 0x200;
    if (b1 & 0x10) b |= 0x20;
    if (b1 & 0x20) b |= 0x10;
    if (b1 & 0x40) b |= 0x40;
    if (b1 & 0x80) b |= 0x80;
    *buttons = b;
    return true;
}

// A neutral report in place: sticks centred, hat released, buttons and triggers zero. Motion, touch and battery left alone.
inline void blank(uint8_t* r, DWORD n) {
    int off = 0;
    bool simple = false;
    if (!layout(r, n, &off, &simple)) {
        return;
    }
    r[off] = r[off + 1] = r[off + 2] = r[off + 3] = 0x80;
    if (simple) {
        r[5] = 0x08;
        r[6] = 0;
        r[7] &= 0xfc;
        r[8] = r[9] = 0;
    } else {
        r[off + 4] = r[off + 5] = 0;
        r[off + 7] = 0x08;
        r[off + 8] = 0;
        r[off + 9] &= 0xf8;
    }
    ++g_game_blanked;
}

// L3 + R3 for the game, as HudTuning::filter_game_buttons does for the Xbox pad.
inline void filter_sticks(uint8_t* r, DWORD n) {
    int off = 0;
    bool simple = false;
    if (!layout(r, n, &off, &simple)) {
        return;
    }
    uint8_t& b1 = simple ? r[6] : r[off + 8];
    WORD sticks = (WORD)(((b1 & 0x40) ? XINPUT_GAMEPAD_LEFT_THUMB : 0) | ((b1 & 0x80) ? XINPUT_GAMEPAD_RIGHT_THUMB : 0));
    HudTuning::get().filter_game_buttons(sticks);
    b1 = (uint8_t)((b1 & 0x3f) | ((sticks & XINPUT_GAMEPAD_LEFT_THUMB) ? 0x40 : 0) | ((sticks & XINPUT_GAMEPAD_RIGHT_THUMB) ? 0x80 : 0));
}

inline void game_report(uint8_t* r, DWORD n) {
    if (n == 0) {
        return;
    }
    if (HudTuning::get().should_block_pad()) {
        blank(r, n);
    } else {
        filter_sticks(r, n);
    }
}

inline bool is_ds_path(const wchar_t* p) {
    if (p == nullptr) {
        return false;
    }
    std::wstring s(p);
    for (auto& c : s) {
        c = (wchar_t)towlower(c);
    }
    return s.find(L"vid_054c") != std::wstring::npos && (s.find(L"pid_0ce6") != std::wstring::npos || s.find(L"pid_0df2") != std::wstring::npos);
}

// ---- the game's reads ----
using CreateFileWFn = HANDLE(WINAPI*)(LPCWSTR, DWORD, DWORD, LPSECURITY_ATTRIBUTES, DWORD, DWORD, HANDLE);
using ReadFileFn = BOOL(WINAPI*)(HANDLE, LPVOID, DWORD, LPDWORD, LPOVERLAPPED);
using GetOverlappedResultFn = BOOL(WINAPI*)(HANDLE, LPOVERLAPPED, LPDWORD, BOOL);
inline CreateFileWFn g_orig_create{nullptr};
inline ReadFileFn g_orig_read{nullptr};
inline GetOverlappedResultFn g_orig_overlapped{nullptr};
inline std::mutex g_lock;
inline std::set<HANDLE> g_handles;
inline std::map<LPOVERLAPPED, uint8_t*> g_pending;
inline thread_local bool t_mod_thread = false;

inline HANDLE WINAPI hook_create(LPCWSTR path, DWORD access, DWORD share, LPSECURITY_ATTRIBUTES sa, DWORD disp, DWORD flags, HANDLE tmpl) {
    const HANDLE h = g_orig_create(path, access, share, sa, disp, flags, tmpl);
    if (h != INVALID_HANDLE_VALUE && !t_mod_thread && is_ds_path(path)) {
        {
            std::lock_guard<std::mutex> l(g_lock);
            g_handles.insert(h);
        }
        ++g_game_handles;
        const std::wstring w(path);
        spdlog::info("[PragmataVR] DUALSENSE game opened {}, access {:#x} share {:#x} flags {:#x}", std::string(w.begin(), w.end()), access, share, flags);
    }
    return h;
}

inline bool is_game_handle(HANDLE h) {
    if (g_game_handles.load() == 0) {
        return false;
    }
    std::lock_guard<std::mutex> l(g_lock);
    return g_handles.count(h) != 0;
}

inline BOOL WINAPI hook_read(HANDLE h, LPVOID buf, DWORD n, LPDWORD got, LPOVERLAPPED ov) {
    const BOOL ok = g_orig_read(h, buf, n, got, ov);
    if (buf == nullptr || !is_game_handle(h)) {
        return ok;
    }
    const DWORD err = GetLastError();
    ++g_game_reads;
    if (ok) {
        game_report((uint8_t*)buf, got != nullptr ? *got : n);
    } else if (ov != nullptr && err == ERROR_IO_PENDING) {
        ++g_game_pending;
        std::lock_guard<std::mutex> l(g_lock);
        g_pending[ov] = (uint8_t*)buf;
    }
    SetLastError(err);
    return ok;
}

inline BOOL WINAPI hook_overlapped(HANDLE h, LPOVERLAPPED ov, LPDWORD got, BOOL wait) {
    const BOOL ok = g_orig_overlapped(h, ov, got, wait);
    if (ok && ov != nullptr && g_game_handles.load() != 0) {
        uint8_t* buf = nullptr;
        {
            std::lock_guard<std::mutex> l(g_lock);
            auto it = g_pending.find(ov);
            if (it != g_pending.end()) {
                buf = it->second;
                g_pending.erase(it);
            }
        }
        if (buf != nullptr && got != nullptr) {
            const DWORD err = GetLastError();
            game_report(buf, *got);
            SetLastError(err);
        }
    }
    return ok;
}

// ---- the mod's own read ----
inline std::wstring find_pad() {
    GUID hid;
    HidD_GetHidGuid(&hid);
    HDEVINFO set = SetupDiGetClassDevsW(&hid, nullptr, nullptr, DIGCF_PRESENT | DIGCF_DEVICEINTERFACE);
    if (set == INVALID_HANDLE_VALUE) {
        return L"";
    }
    std::wstring found;
    SP_DEVICE_INTERFACE_DATA d{sizeof(d)};
    for (DWORD i = 0; found.empty() && SetupDiEnumDeviceInterfaces(set, nullptr, &hid, i, &d); ++i) {
        DWORD need = 0;
        SetupDiGetDeviceInterfaceDetailW(set, &d, nullptr, 0, &need, nullptr);
        std::vector<uint8_t> mem(need + 8);
        auto* det = (SP_DEVICE_INTERFACE_DETAIL_DATA_W*)mem.data();
        det->cbSize = sizeof(SP_DEVICE_INTERFACE_DETAIL_DATA_W);
        if (SetupDiGetDeviceInterfaceDetailW(set, &d, det, need, nullptr, nullptr) && is_ds_path(det->DevicePath)) {
            found = det->DevicePath;
        }
    }
    SetupDiDestroyDeviceInfoList(set);
    return found;
}

inline DWORD WINAPI reader_thread(void*) {
    t_mod_thread = true;
    bool told_none = false;
    for (;;) {
        const std::wstring path = find_pad();
        if (path.empty()) {
            if (!told_none) {
                spdlog::info("[PragmataVR] DUALSENSE none connected (checked every 2 s)");
                told_none = true;
            }
            g_connected = false;
            Sleep(2000);
            continue;
        }
        const std::string path8(path.begin(), path.end());
        const CreateFileWFn create = g_orig_create != nullptr ? g_orig_create : &CreateFileW;
        const ReadFileFn read = g_orig_read != nullptr ? g_orig_read : &ReadFile;
        HANDLE h = create(path.c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, OPEN_EXISTING, 0, nullptr);
        if (h == INVALID_HANDLE_VALUE) {
            static int told = 0;
            if (told++ < 3) {
                spdlog::info("[PragmataVR] DUALSENSE found {} but could not open it: {}", path8, GetLastError());
            }
            Sleep(3000);
            continue;
        }
        HIDP_CAPS caps{};
        PHIDP_PREPARSED_DATA pp = nullptr;
        if (HidD_GetPreparsedData(h, &pp)) {
            HidP_GetCaps(pp, &caps);
            HidD_FreePreparsedData(pp);
        }
        g_bus = caps.InputReportByteLength >= 78 ? 2 : 1;
        spdlog::info("[PragmataVR] DUALSENSE mod reads {}, input report {} bytes ({})", path8, caps.InputReportByteLength, g_bus.load() == 2 ? "Bluetooth" : "USB");
        g_connected = true;
        told_none = false;
        std::vector<uint8_t> r((std::max<USHORT>)(caps.InputReportByteLength, 128));
        WORD last_buttons = 0xffff;
        int changes = 0;
        int unknown = 0;
        uint8_t last_id = 0;
        DWORD last_len = 0;
        for (;;) {
            DWORD n = 0;
            if (!read(h, r.data(), (DWORD)r.size(), &n, nullptr)) {
                spdlog::info("[PragmataVR] DUALSENSE read ended: {}", GetLastError());
                break;
            }
            if (r[0] != last_id || n != last_len) {
                last_id = r[0];
                last_len = n;
                spdlog::info("[PragmataVR] DUALSENSE report id {:#x}, {} bytes", r[0], n);
            }
            WORD b = 0;
            uint8_t lt = 0, rt = 0;
            int8_t lx = 0, ly = 0;
            if (!decode(r.data(), n, &b, &lt, &rt, &lx, &ly)) {
                if (unknown++ < 5) {
                    spdlog::info("[PragmataVR] DUALSENSE unknown report id {:#x}, {} bytes", r[0], n);
                }
                continue;
            }
            g_packed = pack(b, lt, rt, lx, ly);
            g_at = GetTickCount64();
            if (b != last_buttons && changes < 400) {
                ++changes;
                spdlog::info("[PragmataVR] PADDS buttons {:#06x} L2 {} R2 {} left stick {} {}", b, lt, rt, lx, ly);
                last_buttons = b;
            }
        }
        g_connected = false;
        CloseHandle(h);
        Sleep(1000);
    }
}

inline void install() {
    static bool done = false;
    if (done) {
        return;
    }
    done = true;
    HMODULE k = GetModuleHandleW(L"kernelbase.dll");
    if (k == nullptr) {
        k = GetModuleHandleW(L"kernel32.dll");
    }
    void* c = (void*)GetProcAddress(k, "CreateFileW");
    void* r = (void*)GetProcAddress(k, "ReadFile");
    void* g = (void*)GetProcAddress(k, "GetOverlappedResult");
    const MH_STATUS a = c != nullptr ? MH_CreateHook(c, (void*)&hook_create, (void**)&g_orig_create) : MH_ERROR_FUNCTION_NOT_FOUND;
    const MH_STATUS b = r != nullptr ? MH_CreateHook(r, (void*)&hook_read, (void**)&g_orig_read) : MH_ERROR_FUNCTION_NOT_FOUND;
    const MH_STATUS d = g != nullptr ? MH_CreateHook(g, (void*)&hook_overlapped, (void**)&g_orig_overlapped) : MH_ERROR_FUNCTION_NOT_FOUND;
    if (a == MH_OK) MH_EnableHook(c);
    if (b == MH_OK) MH_EnableHook(r);
    if (d == MH_OK) MH_EnableHook(g);
    spdlog::info("[PragmataVR] DUALSENSE hooks CreateFileW {} ReadFile {} GetOverlappedResult {}", MH_StatusToString(a), MH_StatusToString(b), MH_StatusToString(d));
    CreateThread(nullptr, 0, reader_thread, nullptr, 0, nullptr);
}

} // namespace pragmatavr::ds
