#pragma once

// PragmataVR 1.3: OpenXR start failures (reference 2.1 TECHNIQUES.md "OpenXR start failures" and STANDARDS.md "Build 1
// baseline"). Pragmata is 64-bit, so items 1 to 3 there (32-bit runtime setting and layer bitness) do not apply; item 4
// does: on -32 (XR_ERROR_FILE_ACCESS_ERROR, an add-on refused to load) retry once with every implicit add-on that has an
// off switch switched off for this process.
//
// At every VR start it logs: the active runtime manifest (registry or XR_RUNTIME_JSON), whether it exists, the DLL it
// names and that DLL's bitness; every implicit API layer from HKLM and HKCU with its name, DLL, bitness, off switch and
// what the mod did with it. When VR does not start, a red VR DID NOT START banner on the flat window says why and what to
// do (on_frame in VR.cpp), and the same text is logged.
//
// Same approach as OriVR 1.1 to 1.2.2 (scubasteve2365, MIT), rewritten here for a 64-bit game.

#include <Windows.h>

#include <cstdint>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

#include <spdlog/spdlog.h>

namespace pragmatavr::xrstart {

struct Layer {
    std::string manifest;
    std::string root; // HKLM or HKCU
    std::string name;
    std::string dll;
    std::string bits; // "64-bit", "32-bit", "missing", "unknown"
    std::string off_switch; // disable_environment
    bool registry_disabled{false}; // registry value non-zero = the loader skips it
};

inline std::string g_runtime_manifest;
inline std::string g_runtime_dll;
inline std::string g_runtime_bits;
inline std::vector<Layer> g_layers;
inline std::string g_message; // VR DID NOT START text, empty when VR started
inline std::string g_step;

inline std::string read_file(const std::filesystem::path& p) {
    std::ifstream f(p, std::ios::binary);
    if (!f) {
        return {};
    }
    std::stringstream ss;
    ss << f.rdbuf();
    return ss.str();
}

// The string value of "key" in a small JSON file (manifests are simple: no escaping beyond \\ in paths).
inline std::string json_string(const std::string& j, const std::string& key) {
    const auto k = j.find("\"" + key + "\"");
    if (k == std::string::npos) {
        return {};
    }
    const auto colon = j.find(':', k);
    const auto q1 = colon == std::string::npos ? std::string::npos : j.find('"', colon);
    if (q1 == std::string::npos) {
        return {};
    }
    std::string out;
    for (size_t i = q1 + 1; i < j.size() && j[i] != '"'; ++i) {
        if (j[i] == '\\' && i + 1 < j.size()) {
            ++i;
        }
        out += j[i];
    }
    return out;
}

inline std::string pe_bits(const std::filesystem::path& p) {
    std::ifstream f(p, std::ios::binary);
    if (!f) {
        return "missing";
    }
    char mz[0x40]{};
    f.read(mz, sizeof(mz));
    if (!f || mz[0] != 'M' || mz[1] != 'Z') {
        return "unknown";
    }
    const uint32_t pe = *(uint32_t*)(mz + 0x3c);
    f.seekg(pe + 4);
    uint16_t machine = 0;
    f.read((char*)&machine, 2);
    if (machine == 0x8664) return "64-bit";
    if (machine == 0x14c) return "32-bit";
    if (machine == 0xaa64) return "ARM64";
    return "unknown";
}

inline std::filesystem::path dll_from_manifest(const std::filesystem::path& manifest, const std::string& lib) {
    if (lib.empty()) {
        return {};
    }
    std::filesystem::path d(lib);
    if (d.is_relative() && (lib.find('/') != std::string::npos || lib.find('\\') != std::string::npos || std::filesystem::exists(manifest.parent_path() / d))) {
        d = manifest.parent_path() / d;
    }
    return d;
}

inline std::string reg_string(HKEY root, const char* key, const char* value) {
    char buf[1024]{};
    DWORD size = sizeof(buf);
    if (RegGetValueA(root, key, value, RRF_RT_REG_SZ | RRF_SUBKEY_WOW6464KEY, nullptr, buf, &size) != ERROR_SUCCESS) {
        return {};
    }
    return buf;
}

inline void read_layers(HKEY root, const char* root_name) {
    HKEY k{};
    if (RegOpenKeyExA(root, "SOFTWARE\\Khronos\\OpenXR\\1\\ApiLayers\\Implicit", 0, KEY_READ | KEY_WOW64_64KEY, &k) != ERROR_SUCCESS) {
        return;
    }
    for (DWORD i = 0;; ++i) {
        char name[1024]{};
        DWORD name_len = sizeof(name);
        DWORD type = 0;
        DWORD data = 0;
        DWORD data_len = sizeof(data);
        const auto r = RegEnumValueA(k, i, name, &name_len, nullptr, &type, (BYTE*)&data, &data_len);
        if (r == ERROR_NO_MORE_ITEMS) {
            break;
        }
        if (r != ERROR_SUCCESS) {
            continue;
        }
        Layer l{};
        l.manifest = name;
        l.root = root_name;
        l.registry_disabled = type == REG_DWORD && data != 0;
        const auto j = read_file(l.manifest);
        if (j.empty()) {
            l.bits = "manifest missing";
        } else {
            l.name = json_string(j, "name");
            l.off_switch = json_string(j, "disable_environment");
            const auto dll = dll_from_manifest(l.manifest, json_string(j, "library_path"));
            l.dll = dll.string();
            l.bits = dll.empty() ? "no library_path" : pe_bits(dll);
        }
        g_layers.push_back(l);
    }
    RegCloseKey(k);
}

// Logs the runtime and every implicit add-on. Called before xrCreateInstance.
inline void log_runtime_and_layers() {
    g_layers.clear();
    char env[1024]{};
    const bool from_env = GetEnvironmentVariableA("XR_RUNTIME_JSON", env, sizeof(env)) > 0;
    g_runtime_manifest = from_env ? env : reg_string(HKEY_LOCAL_MACHINE, "SOFTWARE\\Khronos\\OpenXR\\1", "ActiveRuntime");
    const auto j = g_runtime_manifest.empty() ? std::string{} : read_file(g_runtime_manifest);
    const auto dll = j.empty() ? std::filesystem::path{} : dll_from_manifest(g_runtime_manifest, json_string(j, "library_path"));
    g_runtime_dll = dll.string();
    g_runtime_bits = dll.empty() ? (g_runtime_manifest.empty() ? "no runtime set" : j.empty() ? "manifest missing" : "no library_path") : pe_bits(dll);
    spdlog::info("[PragmataVR] XRSTART runtime manifest {} (from {}): DLL {} ({}){}", g_runtime_manifest.empty() ? "(none)" : g_runtime_manifest,
        from_env ? "XR_RUNTIME_JSON" : "HKLM ActiveRuntime", g_runtime_dll.empty() ? "(none)" : g_runtime_dll, g_runtime_bits,
        g_runtime_bits == "64-bit" ? ", looks loadable" : ", will not load in this 64-bit game");

    read_layers(HKEY_LOCAL_MACHINE, "HKLM");
    read_layers(HKEY_CURRENT_USER, "HKCU");
    if (g_layers.empty()) {
        spdlog::info("[PragmataVR] XRSTART no implicit OpenXR add-ons (API layers)");
    }
    for (const auto& l : g_layers) {
        spdlog::info("[PragmataVR] XRSTART add-on {} [{}] {}: DLL {} ({}), off switch {}{}", l.name.empty() ? "(no name)" : l.name, l.root, l.manifest,
            l.dll.empty() ? "(none)" : l.dll, l.bits, l.off_switch.empty() ? "(none)" : l.off_switch,
            l.registry_disabled ? ", disabled in the registry" : ", loads");
    }
}

// Retry for -32: every add-on with an off switch is switched off for this process only. Returns how many.
inline int switch_off_layers() {
    int n = 0;
    for (const auto& l : g_layers) {
        if (!l.registry_disabled && !l.off_switch.empty()) {
            SetEnvironmentVariableA(l.off_switch.c_str(), "1");
            spdlog::info("[PragmataVR] XRSTART add-on {} switched off for this game ({}=1)", l.name, l.off_switch);
            ++n;
        }
    }
    return n;
}

inline std::string layer_names() {
    std::string s;
    for (const auto& l : g_layers) {
        if (!l.registry_disabled) {
            s += (s.empty() ? "" : ", ") + (l.name.empty() ? l.manifest : l.name);
        }
    }
    return s;
}

// Sets the banner text for a failed start and logs it.
inline void failed(const std::string& error, int code) {
    switch (code) {
    case -51: // XR_ERROR_RUNTIME_UNAVAILABLE
        g_step = "Start SteamVR or Virtual Desktop and your headset first, and make it the OpenXR runtime, then restart the game";
        break;
    case -32: // XR_ERROR_FILE_ACCESS_ERROR
        g_step = "An OpenXR add-on would not load (" + (layer_names().empty() ? std::string{"none found"} : layer_names()) +
                 "). Update or remove it, then restart the game";
        break;
    case -36: // XR_ERROR_API_LAYER_NOT_PRESENT
        g_step = "An OpenXR add-on is listed but its files are missing. Reinstall or remove it, then restart the game";
        break;
    case 1: // our own code: loader missing
        g_step = "openxr_loader.dll is missing from the game folder. Run the mod's installer again";
        break;
    default:
        g_step = "Start your headset's VR software (SteamVR or Virtual Desktop) before the game, then restart the game";
        break;
    }
    g_message = "VR DID NOT START: " + error;
    spdlog::error("[PragmataVR] {}. What to do: {}", g_message, g_step);
}

} // namespace pragmatavr::xrstart
