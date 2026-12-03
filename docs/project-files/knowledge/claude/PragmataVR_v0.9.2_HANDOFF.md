# Pragmata VR handoff: v0.9.2 released, v0.9.3 in progress (2026-11-02, Build 68)

Read this first in a new session, then `claude/PragmataVR_v0.9.1_HANDOFF.md` (release routine, architecture as of v0.9.1).

## Status

v0.9.2 release DLL: commit a742e3e (branch pragmatavr), CI run 41353936755,
sha256 4477abf5c0cf434704a35b937be420998928cdfe8115b5348dbc531d9283d8b6, menu label `v0.9.2`.
Zip, release notes and Discord text in `D:\Projects\PragmataVR\release\v0.9.2\`. README.md and
dist/PragmataVR_README.txt for v0.9.2 pushed to github.com/scubasteve2365/Pragmata-VR (commit e171f6b).
GitHub release page was pre-filled in Steve's Chrome (tag v0.9.2, pre-release); Steve attaches the zip and publishes.

Build 67 tested by Steve (2026-11-02): all changes were improvements. Subtitle band probe: keep (permanent).
World scale: works, reticle aiming unaffected; stays on EXPERIMENTAL. In-world prompts still sometimes inside capture areas.
Build 68 (commit 1fe2924, label `v0.9.3 B68`, sha256 dbfeb3ca4a4c399a8143d0575a769221319462c1efc1d1de15bf0ac15698c4f4)
installed, awaiting Steve's test (he toggles Max detail on in his next run).

## Session context

Steve is playing the game for the first time (Pimax Dream Air, SteamVR, Fixed HUD mode, AFW, Native in menus OFF).
Issues found while playing are fixed in test builds labelled `v0.9.3 B<n>` in the menu title. Talk through the plan
before every build; he says go. Folder access: ask with device_request_folder_access for
`E:\SteamLibrary\steamapps\common\PRAGMATA` and `D:\Projects\PragmataVR`. The Pragmata-VR repo must be added to the
session (add_repo, push) before pushing to it. Chrome (Claude in Chrome) is signed in to GitHub; the built-in browser is not.

## Builds (branch pragmatavr, DLLs in D:\Projects\PragmataVR\builds\build<N>_<commit>)

| Build | Commit | Content | Result |
|---|---|---|---|
| 58 | fb4a748 | Hold L3+R3 0.6 s opens the menu; health area (Overdrive); Replicator beta area; collapsed sections on fresh install | done |
| 59 | 3630f4c | Sharp textures toggle (MinimumStreamingTextureResolution 8192, load bias 0) | textures still low at times |
| 60 | 2d3541a | Steps of 5 (RB 50); stale quad fix; Reticle NEW / ORIGINAL | steps, stale quad done |
| 61 | fff3338 | Reticle view-space quad; subtitles from ui2010Gui (centred coords, wrong) | reticle misaligned |
| 62 | 8d4c764 | Subtitles bottom-anchored box + yield to objective / window / menu | subtitles work, ghosting while objective banner shows |
| 63 | 1843230 | Reticle on the game camera axis in stage space; EXPERIMENTAL tab; weapon wheel area widened; subtitle position for Quest 3 | reticle confirmed |
| 64 | dde51b4 | Subtitles row NEW / ORIGINAL works; Reload textures is an Action with RELOADING / DONE / FAILED | confirmed |
| 65 | a742e3e | 5 s reload cool-down (7e80e3a); NATIVE during start-up splash screens; label v0.9.2 | release build |
| 66 | 61391af | Objective banner and subtitles take turns in their shared capture spot | much better |
| 67 | 6e19f8b | Marker nudge out of capture areas; subtitle band probe for menus / windows; world scale | improvements; prompts still sometimes caught |
| 68 | 1fe2924 | Max detail toggle (experimental, off); subtitles NEW by default; per-kind marker nudge log | awaiting test |

## Build 68: Max detail (vr/PragmataMaxDetail.hpp)

Steve: low resolution textures never sharpen over time and Reload textures does not fix them, so streaming budget or
load speed is not the cause; the game chooses low detail. Toggle (EXPERIMENTAL > TEXTURES, ini `max_detail`, default
off) sets via.render.Renderer.DisableLod = true and IgnoreFixedMipNum = true (game values restored when off) and hooks
app.StreamingTextureControllerApp.calcStreamingPriority to raise every answer to the highest seen. Logs
`Max detail: game values at start:` with Renderer DisableLod / IgnoreFixedMipNum / DisableStreamingTexture /
UseLegacyCalculateLod / MipmapBiasReadjustRatio / StreamingResidentTextureTargetSize, MeshRenderer LodBias / LodRate2 /
StreamingLoadLodRate / ForceLodBiasInManualMode, StreamingManager flags, and the priority range; every 30 s while on.
If it does not help, next candidates from the type dump: Renderer.MipmapBiasReadjustRatio, MeshRenderer.LodBias /
LodRate2 (VR wide FOV may push LOD selection down), app.MeshLodController PC High vs Low LodParams,
StreamingResourceManager.TotalStreamingResourceCount sat at exactly 6000 in every reading (possible fixed limit).

## Build 67

- **Marker nudge** (PragmataMarkerFix post-hook + `nudge_marker`, PragmataHud): ui2020Gui prompts, ui3200 / 3201 /
  3203 / 3210 enemy markers are moved up (bottom areas) or down (top areas) out of the capture areas cut this frame
  (`g_view_zones`, canvas px, set by anchored_boxes_px). Assumed marker extent: 320 each side, 120 up, 40 down.
  Still misses some prompts (Steve, 2026-11-02): ask for snapshots of the remaining cases; Build 68 logs each kind with
  old and new position. Possibly other GUIs (ui2042, ui3010, ui4000) are in-world too, or prompt extents are larger.
- **Subtitle band probe**: windows / full-screen menus only make the subtitles give way while their backing reaches the
  subtitles' band (probe-only groups 14 / 15). ui5134Gui (seen at Diana conversations) does not reach the band, so the
  subtitles stay on their panel. ini `subtitle_menu_native=1` renders NATIVE while a line shows over such a menu.
- **World scale**: EXPERIMENTAL tab, GROUP_SCREEN field ScreenWorldScale (ini `screen.world_scale`, 0.25 to 10).
  `pragmata_scale_eye()` in VR.cpp scales the eye-to-head translation (camera view matrix, eye transforms, AFW camera
  data); apply_hmd_transform scales head movement.

## Build 66: shared capture spot (objective banner / subtitles)

The objective's capture spot (bottom middle of the UI buffer) is where ui2010Gui draws the subtitles. `share_turn()`
swaps the owner every 8 frames while both are on screen; the hand-off credits the spot only to the owner (neither for 6
hand-offs after a swap); the objective's picture is stored above its capture spot (`panel_store_dy`). ini
`subtitle_share=0` restores Build 62 behaviour.

## Start-up NATIVE (Build 65)

`g_boot_done` is false until the first draw of ui1231Gui (title screen) or ui1200Gui or any ui2xxxGui; until then
rendering is NATIVE whatever menu_native says (3 minutes at most).

## Known facts

- ui2010Gui = subtitles, bottom-anchored, main/layout pinned to (960, 930).
- ui0400Gui = Skip / Pause / Close bar. ui0501/ui0502 drawn always. ui2020Gui = world button prompts.
- Reticle GUIs: ui2001Gui (canvas centre = game camera aim), ui3300Gui (second gun bracket).
- Windows (ui2201) and most menus (ui51xx) are big panels whose backing reaches the bands above and below the view.
- AFW warps everything drawn into the eye images; only separate OpenXR layers stay solid.
- The panel is one image the size of the UI buffer; each element quad shows its own rect of it.
- About half of all UI buffer hand-offs are blank passes.
- Game Texture Quality = 4 on Steve's PC.

## For the next build (requested 2026-11-02, not started)

- **Screen Space Reflections and Ambient Occlusion off on install** (first launch only, so players can turn them back
  on). Prefer the game's own graphics options; fallback REFramework Graphics overrides (Graphics.hpp AO option,
  via.render.SSRControl). Talk the approach through with Steve before building.

## Open items

1. Build 68 test: Max detail on vs off; check the `Max detail:` log lines.
2. Prompts still sometimes inside capture areas: snapshots needed.
3. Hacking circle could get its own layer like the reticle.
4. Later game areas untested.
