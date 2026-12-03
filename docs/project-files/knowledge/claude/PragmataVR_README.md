# Pragmata VR: survey notes (2026-10-19)

Original survey of the code bases and the fix pack. Some plans here were later changed by baseline testing (see
PragmataVR_HANDOFF.md: PureDark's fork was chosen as the base, not mainline).

## Install and game version

- Game: `E:\SteamLibrary\steamapps\common\PRAGMATA`
- `PRAGMATA.exe` modified 2026-09-26 (patch_002 paks have the same date). This patch is newer than
  everything we plan to build on:
  - Fix pack v1.1.0-experimental: 2026-09-22
  - Mainline nightly 01424: 2026-09-16
  - PureDark PRAGMATA AFW beta.1: 2026-05-19; RE9 AFW beta.6: 2026-07-09
  Every build has to be re-verified against the current exe before we trust old test results.
- Install was clean at survey time: no `dinput8.dll`, no `reframework\` folder, no `openxr_loader.dll`.
- Game ships DLSS (SR, RR, FG) through Streamline, FSR 3.1 FG/upscaler, XeSS, and the D3D12 Agility SDK in `D3D12\`.

## Reference mods

- Luke Ross R.E.A.L.: no PRAGMATA tag in v2608.2.2. No Capcom RE Engine titles at all.
- Mutar: no RE Engine mods (Alan Wake 2, AC x4, GoW x2, Starfield).
- UEVR: Unreal only; useful only for general plumbing.
- So for this game the references are mainline REFramework and PureDark's fork.

## What the three code bases are

| | Commit | Notes |
|---|---|---|
| praydog/REFramework master | d052e8f (2026-10-10) | "REFramework v2": one DLL for every RE Engine game, game detected at runtime via `sdk::GameIdentity` (`GameID::PRAGMATA`). Compile-time `#if defined(PRAGMATA)` no longer exists. Latest nightly is 01424 (d146137, 2026-09-17). |
| PureDark/REFramework RE9AFW | 0811a8a (2026-07-09) | Forked from mainline at 6216ec3 (2026-04-23), i.e. before v2. Still per-game compile defines. Adds about 3,500 lines of VR code. |
| TokyoTKO/Pragmata-VR-Fix-Pack | 6c8c3b5 (main) | V18 patch is on commit 4564cf2, off the main branch. Base is PureDark c619b76 (2026-04-23), which is 9 commits behind PureDark's own head and predates PureDark's PRAGMATA compatibility fix (d8144b1). |

## Stereo method: confirmed native

Mainline (and PureDark's "Two Frame Sequential") does native stereo. In `VR::on_end_rendering`, after the
left eye finishes, REFramework re-runs the engine's render chain (`WaitRendering`..`EndRendering`, with
physics/telemetry entries removed) for the right eye, without advancing the game update. Both eyes come
from the same tick. `AlternateFrameRendering` (off by default) is the alternate-eye fallback.

## PureDark features that mainline lacks

| PureDark feature | Config key | Applies in sequential mode? |
|---|---|---|
| Two DLSS / DLSS RR instances, one per eye, with per-eye previous view matrices (the "wobble fix") | `VR_UpscalersWobblingFix` | Yes. Without it, one DLSS instance is fed alternating eyes. |
| Item inspection double vision fix | `VR_FixItemInspection` | Yes |
| Button / interact prompt double vision fix | (UI code) | Yes |
| Sharpening pass | `VR_EnableSharpening` | Yes |
| Volumetric fog toggle | `VR_DisableVolumetricFog` | Yes |
| TAA periphery scan line fix | `VR_EdgeScanLineFixRange` | Yes |
| AFW, combined warping, AFW motion vector fixes | `VR_RenderingTechnique_V2`, `VR_FramewarpMode` | AFW only |
| Foveated rendering | | Disabled for PRAGMATA by PureDark (4f4260b) |

## Fix pack contents, sorted

**Mode-independent C++ (V18 patch, VR.cpp, about 200 lines):**
- GUI camera projection hook: Pragmata's `via.gui.GUICamera.get_ProjectionMatrix` is a wrapper
  (`56 48 83 EC 20 48 89 CE 4C 89 C1 48 89 F2 E8 ? ? ? ? 48 89 F0 48 83 C4 20 5E C3`) so the stock
  `49 8B C8 E8` scan misses it. Clean upstream PR candidate.
- Hacking panels converge: use `m_original_camera_matrix * get_current_eye_transform(true)` instead of the
  mono camera position.
- ui2010 subtitles head-anchored; per-panel menu detection hooks (costume, firmware, list, main menu).
- `VR_EdgeScanLineFixRange` OpenVR/OpenXR projection tweak (TAA periphery).

**AFW-only C++ (D3D12Component.cpp, about 710 lines, `PragmataHistoryV10`):** history/mask correction
inside AFW calls, gated on `is_using_any_afw()` and on the exact beta.6 `PDAFWPlugin.dll` SHA256. Not
needed in sequential mode.

**Lua (7 scripts; they only use `re.on_pre_gui_draw_element`):**

| Script | Does |
|---|---|
| zz_pragmata_transform_probe | Hides hacking target brackets ui3203, ui2160 |
| zzzz_pragmata_capture_screen_test | Hand-tuned HUD layout offsets for ui2120, 2130, 2140, 2150, 3400, 3500, 3510 |
| zzzzz_pragmata_cinematic_probe | Skips cinematic side masks ui0420 |
| zzzzz_pragmata_label_probe | Location label (ui3010) opacity fix |
| zzzzz_pragmata_priority_ui_probe | Companion views ui2101, ui2111 forced to Screen mode |
| zzzzzz_pragmata_door_hack_inspect | Hides VFX textures on ui3500, ui3510 |
| zzzzzzzz_pragmata_hud_orange_test | Hides `hackingGauge_VFX/effecttexture_` on ui2130 (may be an AFW artifact) |

Copies of the patch and scripts are in `D:\Projects\PragmataVR\reference\`.
