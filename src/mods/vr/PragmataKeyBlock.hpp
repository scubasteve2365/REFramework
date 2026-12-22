#pragma once

// PragmataVR 1.3: keep key presses from the game while the mod menu is open (and after it closes until every key is
// up). Window messages are handled in HudTuning::filter_window_message; the first test (2026-11-12) showed the game
// still saw Esc, so it reads the keyboard another way. This hooks the other ways a Windows game can read keys and, while
// blocking, hides key presses there too:
//   GetRawInputBuffer / GetRawInputData: keyboard "make" entries are turned into "break" (key up) entries in place;
//   GetKeyboardState: every key reported up (mouse buttons kept);
//   IDirectInputDevice8::GetDeviceState (REFramework's DInputHook covers the keyboard device): see VR.cpp.
// Each hook counts the game's calls so the log says which path Pragmata really uses (KEYPATH line, 20 s after start).
// GetAsyncKeyState is not hooked: the mod's own menu reads keys with it.

#include <Windows.h>
#include <MinHook.h>

#include <atomic>
#include <cstdint>

#include <spdlog/spdlog.h>

namespace pragmatavr::keyblock {

inline std::atomic<uint64_t> g_rib_calls{0}, g_rid_calls{0}, g_kbs_calls{0};
inline std::atomic<uint32_t> g_rib_hidden{0}, g_rid_hidden{0}, g_kbs_hidden{0};

using GetRawInputBufferFn = UINT(WINAPI*)(PRAWINPUT, PUINT, UINT);
using GetRawInputDataFn = UINT(WINAPI*)(HRAWINPUT, UINT, LPVOID, PUINT, UINT);
using GetKeyboardStateFn = BOOL(WINAPI*)(PBYTE);
inline GetRawInputBufferFn g_orig_rib{nullptr};
inline GetRawInputDataFn g_orig_rid{nullptr};
inline GetKeyboardStateFn g_orig_kbs{nullptr};

inline bool blocking() {
    return HudTuning::get().should_block_keys();
}

inline bool hide_make(RAWINPUT* r) {
    if (r->header.dwType == RIM_TYPEKEYBOARD && (r->data.keyboard.Flags & RI_KEY_BREAK) == 0) {
        r->data.keyboard.Flags |= RI_KEY_BREAK;
        r->data.keyboard.Message = r->data.keyboard.Message == WM_SYSKEYDOWN ? WM_SYSKEYUP : WM_KEYUP;
        return true;
    }
    return false;
}

inline UINT WINAPI hook_rib(PRAWINPUT data, PUINT size, UINT header_size) {
    const UINT n = g_orig_rib(data, size, header_size);
    g_rib_calls.fetch_add(1, std::memory_order_relaxed);
    if (data != nullptr && n != 0 && n != (UINT)-1 && blocking()) {
        RAWINPUT* r = data;
        for (UINT i = 0; i < n; ++i) {
            if (hide_make(r)) {
                g_rib_hidden.fetch_add(1, std::memory_order_relaxed);
            }
            r = (RAWINPUT*)(((ULONG_PTR)((PBYTE)r + r->header.dwSize) + 7) & ~(ULONG_PTR)7); // NEXTRAWINPUTBLOCK
        }
    }
    return n;
}

inline UINT WINAPI hook_rid(HRAWINPUT h, UINT cmd, LPVOID data, PUINT size, UINT header_size) {
    const UINT n = g_orig_rid(h, cmd, data, size, header_size);
    g_rid_calls.fetch_add(1, std::memory_order_relaxed);
    if (cmd == RID_INPUT && data != nullptr && n != 0 && n != (UINT)-1 && n >= sizeof(RAWINPUTHEADER) + sizeof(RAWKEYBOARD) && blocking()) {
        if (hide_make((RAWINPUT*)data)) {
            g_rid_hidden.fetch_add(1, std::memory_order_relaxed);
        }
    }
    return n;
}

inline BOOL WINAPI hook_kbs(PBYTE keys) {
    const BOOL ok = g_orig_kbs(keys);
    g_kbs_calls.fetch_add(1, std::memory_order_relaxed);
    if (ok && keys != nullptr && blocking()) {
        for (int vk = 0x08; vk < 256; ++vk) {
            if (vk == VK_LBUTTON || vk == VK_RBUTTON || vk == VK_MBUTTON || vk == VK_XBUTTON1 || vk == VK_XBUTTON2) {
                continue;
            }
            keys[vk] &= 0x01; // keep toggle state (Caps Lock), drop "down"
        }
        g_kbs_hidden.fetch_add(1, std::memory_order_relaxed);
    }
    return ok;
}

inline void install() {
    static bool done = false;
    if (done) {
        return;
    }
    done = true;
    HMODULE u = GetModuleHandleW(L"user32.dll");
    if (u == nullptr) {
        u = LoadLibraryW(L"user32.dll");
    }
    void* a = (void*)GetProcAddress(u, "GetRawInputBuffer");
    void* b = (void*)GetProcAddress(u, "GetRawInputData");
    void* c = (void*)GetProcAddress(u, "GetKeyboardState");
    const MH_STATUS sa = a != nullptr ? MH_CreateHook(a, (void*)&hook_rib, (void**)&g_orig_rib) : MH_ERROR_FUNCTION_NOT_FOUND;
    const MH_STATUS sb = b != nullptr ? MH_CreateHook(b, (void*)&hook_rid, (void**)&g_orig_rid) : MH_ERROR_FUNCTION_NOT_FOUND;
    const MH_STATUS sc = c != nullptr ? MH_CreateHook(c, (void*)&hook_kbs, (void**)&g_orig_kbs) : MH_ERROR_FUNCTION_NOT_FOUND;
    if (sa == MH_OK) MH_EnableHook(a);
    if (sb == MH_OK) MH_EnableHook(b);
    if (sc == MH_OK) MH_EnableHook(c);
    spdlog::info("[PragmataVR] KEYS hooks GetRawInputBuffer {} GetRawInputData {} GetKeyboardState {}", MH_StatusToString(sa), MH_StatusToString(sb),
        MH_StatusToString(sc));
}

} // namespace pragmatavr::keyblock
