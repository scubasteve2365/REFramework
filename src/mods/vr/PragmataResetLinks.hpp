#pragma once
// PragmataVR: logging and fix for back buffer links after a display rebuild (ResizeBuffers, for example when a controller
// connects or leaves). The frame warp module's view of a back buffer was refreshed only when the buffer's ADDRESS changed.
// A new buffer at an old address kept the old view, which then pointed at freed memory.
// Each back buffer gets a private tag the first time it is used, so the log can tell a new buffer from the old one.
// Costs a couple of atomic reads per frame; the rest runs for the first few frames after a rebuild or a mode switch.
#include <atomic>
#include <chrono>
#include <cstdint>

#include <Windows.h>
#include <d3d12.h>
#include <wrl/client.h>

#include <spdlog/spdlog.h>

namespace pragmata_reset {
// fix_reset_links in pragmatavr_hud.ini: 0 = off, 1 = finish the GPU work and refresh every link after a rebuild,
// 2 = 1, and a mode switch waits until the rebuild is done.
inline std::atomic<uint32_t> g_rebuild{0};
inline std::atomic<uint32_t> g_pending{0}; // one bit per back buffer not used since the last rebuild
inline std::atomic<int64_t> g_rebuild_ms{0};
inline std::atomic<int> g_trace{0};

// {6B0B5C0E-52C1-4C7B-9A57-3D1F2E8C7A41}
inline constexpr GUID TAG{0x6b0b5c0e, 0x52c1, 0x4c7b, {0x9a, 0x57, 0x3d, 0x1f, 0x2e, 0x8c, 0x7a, 0x41}};
inline constexpr DWORD WAIT_LIMIT_MS = 1000;
inline constexpr int64_t HOLD_LIMIT_MS = 2000;

inline int64_t now_ms() {
    return std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now().time_since_epoch()).count();
}

// Waits until everything submitted to the queue so far has finished. Never longer than WAIT_LIMIT_MS.
inline void drain(ID3D12Device* device, ID3D12CommandQueue* queue, uint32_t rebuild) {
    if (device == nullptr || queue == nullptr) {
        spdlog::info("[PragmataVR] RESET #{} GPU wait skipped (no device or queue yet)", rebuild);
        return;
    }
    Microsoft::WRL::ComPtr<ID3D12Fence> fence{};
    if (FAILED(device->CreateFence(0, D3D12_FENCE_FLAG_NONE, IID_PPV_ARGS(&fence))) || FAILED(queue->Signal(fence.Get(), 1))) {
        spdlog::warn("[PragmataVR] RESET #{} GPU wait skipped (no fence), device state {:x}", rebuild, (uint32_t)device->GetDeviceRemovedReason());
        return;
    }
    const auto t0 = std::chrono::steady_clock::now();
    bool done = fence->GetCompletedValue() >= 1;
    if (!done) {
        if (const auto ev = CreateEventW(nullptr, FALSE, FALSE, nullptr); ev != nullptr) {
            if (SUCCEEDED(fence->SetEventOnCompletion(1, ev))) {
                WaitForSingleObject(ev, WAIT_LIMIT_MS);
            }
            done = fence->GetCompletedValue() >= 1;
            if (done) {
                CloseHandle(ev);
            } // else: the fence may still signal it, so the handle is left open (only after a timeout)
        }
    }
    const auto ms = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count();
    if (done) {
        spdlog::info("[PragmataVR] RESET #{} GPU work finished in {:.2f} ms", rebuild, ms);
    } else {
        spdlog::warn("[PragmataVR] RESET #{} GPU wait gave up after {:.0f} ms, going on", rebuild, ms);
    }
}

inline void on_reset(ID3D12Device* device, ID3D12CommandQueue* queue, int fix) {
    const auto n = ++g_rebuild;
    spdlog::info("[PragmataVR] RESET #{} display rebuild, fix_reset_links={}", n, fix);
    if (fix >= 1) {
        drain(device, queue, n);
    }
    g_rebuild_ms = now_ms();
    g_trace = 8;
    g_pending = 0xF;
}

// First use of each back buffer after a rebuild. Returns true when the link must be refreshed whatever its address.
inline bool on_backbuffer(uint32_t index, ID3D12Resource* buffer, ID3D12Resource* linked, int fix) {
    const uint32_t bit = 1u << (index & 31);
    if (index > 3 || (g_pending.load(std::memory_order_relaxed) & bit) == 0) {
        return false;
    }
    g_pending &= ~bit;

    static uint32_t s_next_id = 0;
    uint32_t id = 0;
    UINT size = sizeof(id);
    const bool known = SUCCEEDED(buffer->GetPrivateData(TAG, &size, &id)) && size == sizeof(id);
    if (!known) {
        id = ++s_next_id;
        buffer->SetPrivateData(TAG, sizeof(id), &id);
    }
    const bool same_address = linked == buffer;
    const bool refresh = fix >= 1 || !same_address;
    const char* verdict = "";
    if (same_address && !known) {
        verdict = refresh ? ", would have been a STALE LINK" : " = STALE LINK";
    }
    spdlog::info("[PragmataVR] RESET #{} link {}: buffer {:x} id {} ({}), old link {:x}, {}{}", g_rebuild.load(), index, (uintptr_t)buffer, id,
        known ? "seen before" : "NEW", (uintptr_t)linked, refresh ? "REFRESHED" : "KEPT", verdict);
    return fix >= 1;
}

inline void on_switch(bool to_native) {
    g_trace = 8;
    spdlog::info("[PragmataVR] RESET mode switch to {}, {} ms after rebuild #{}, links not used yet {:x}", to_native ? "NATIVE" : "AFW",
        now_ms() - g_rebuild_ms.load(), g_rebuild.load(), g_pending.load());
}

inline void trace(uint32_t index, bool left, bool afw, uint32_t frame) {
    if (g_trace.load(std::memory_order_relaxed) > 0) {
        --g_trace;
        spdlog::info("[PragmataVR] RESET frame {}: {} eye, back buffer {}, {}", frame, left ? "left" : "right", index, afw ? "AFW" : "NATIVE");
    }
}

// fix_reset_links=2: true while a rebuild is not done (back buffers 0 to 2 not all used yet), 2 seconds at most.
inline bool hold_switch(int fix) {
    return fix >= 2 && (g_pending.load(std::memory_order_relaxed) & 0x7) != 0 && now_ms() - g_rebuild_ms.load() < HOLD_LIMIT_MS;
}

inline void on_present_failed(ID3D12Device* device) {
    static int s_logs = 0;
    if (device != nullptr && s_logs < 10) {
        ++s_logs;
        spdlog::error("[PragmataVR] RESET device state after failed Present: {:x}, {} ms after rebuild #{}",
            (uint32_t)device->GetDeviceRemovedReason(), now_ms() - g_rebuild_ms.load(), g_rebuild.load());
        spdlog::default_logger()->flush();
    }
}
} // namespace pragmata_reset
