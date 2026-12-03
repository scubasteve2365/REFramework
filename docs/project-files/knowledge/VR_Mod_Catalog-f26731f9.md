# VR Mod Catalog

Community VR mods cataloged as references for Steve's own VR mods. Source list: Steve's GitHub star list
https://github.com/stars/scubasteve2365/lists/vr-mods . Any repo on that list that is not in this file is new and needs
cataloging. Last updated 2026-10-22 (5 repos).

Stereo method key: NATIVE = both eyes rendered from the same game tick. AER = alternate eye per frame.

## Enshrouded (Keen Holistic engine, Vulkan)

### momotori01/ENSHROUDED-VR-MOD
- Stereo: NATIVE, engine-level render-twice. The right eye re-runs the scene pass with its own camera while sharing
  expensive per-frame state from the left eye: GI, shadow cascades, VFX culling, terrain/brick streaming.
- Perspective/input: first person, room-scale 6DoF motion controls modeled on Valheim VHVR. No third-person or gamepad mode.
- Notable: per-eye render size fitted to the lens visibility mask; DLSS/FSR3 per eye; enemy bars and lock-on in the
  world; built-in bug-report capture; self-updater; VR/desktop mode switch.
- Game updates: hooks found by address and byte pattern per exe build (config/profiles); python rematch tools.
- License: public domain (Unlicense). Very active (v0.9.11, 2026-10-22).

### ivannikoffm/EnshroudedVR
- Stereo: AER (alternate eye, pose-locked pairs).
- Perspective/input: third person, head-tracked orbit camera, keyboard and mouse. Optional 6DoF lean.
- Notable: FOV injected at the game's source; per-eye asymmetric lens FOV; square render frame via oversized windowed
  mode; head-locked HUD panel from a redirected UI pass; menus on a virtual screen; settings app.
- License: MIT. v1.1.0 (2026-10-18).

## FromSoftware

### junglejuz/Sekiro-VR
- Stereo: NATIVE via geo-11 plus the community Sekiro 3D fix. Same architecture as DS3 VR.
- Third person, head-tracked, gamepad. HUD fixed in room, enemy markers kept on enemies, FPS above 60.

## Other

### junglejuz/Batman-Arkham-Asylum-VR (also Arkham City VR and Origins VR)
- Stereo: NATIVE, the game draws both eyes every frame. Third person, gamepad, optional first person.
- Per-eye DLSS; OpenXR on Virtual Desktop and SteamVR; HUD panel at an agreed depth; prompts placed at real depth;
  in-headset VR menu (both sticks / F10). Closest match to Steve's target style.

### farmerarmor/KCD1VR (Kingdom Come: Deliverance 1, CryEngine, D3D11)
- Stereo: NATIVE dual render. Keyboard/mouse or gamepad; no motion controls.
- Head-locked HUD quad; dialogue on a mono screen; second-eye culling/occlusion presets; sRGB swapchain color fix;
  experimental DLSS. License: MIT.
