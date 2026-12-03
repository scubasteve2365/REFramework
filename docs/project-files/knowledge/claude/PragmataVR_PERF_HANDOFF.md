# Pragmata VR: performance and headset handoff (started 2026-10-28, Build 46 installed)

The HUD work is done (see claude/PragmataVR_ANCHORED_HANDOFF.md). Current work: Quest 3 / VDXR out-of-the-box
experience (Steve: the most common headset; other headsets may be tuned by hand), stability, performance, v1.0 prep.

## Headsets (reframework/data/pragmatavr_headsets.txt)

- Pimax Dream Air / SteamVR: per eye fov about -47.7 / 43.7 horizontal, +-41.7 vertical, parallel. Eye image 3756 x 3264.
  72 Hz. Its reported FOV varies by a degree between sessions, so the profile key changes (91x83, 92x84, 93x85, 90x82
  seen on 2026-10-30); Steve's tuned profile is 91x83 and was copied to the others. TODO: key profiles by runtime +
  system name (or nearest FOV) instead of exact FOV.
- Quest 3 / VirtualDesktopXR: left eye fov left -54 right 40 up 44 down -55 (right eye mirrored), parallel. Profile
  pragmatavr_hud_VirtualDesktopXR_94x99.ini. Eye image 3072 x 3264.

## Performance (Build 35)

- Busy / combat NATIVE 46 to 56 fps, AFW locked 72 with about 8 ms spare. The five fix pack Lua scripts are in
  autorun\disabled (their fixes are in PragmataFixes.hpp).

## Builds since 35 (branch pragmatavr; DLLs in D:\Projects\PragmataVR\builds\build<N>_<commit>)

- 36 (944b353): PragmataFixes.hpp (fix pack Lua in C++), menu tabs. THIS INTRODUCED THE CRASH (see below).
- 37 (e2ad213): headset logging. 38 (4dd9a4f): World HUD projection HEADSET, per-headset profiles, headset log.
- 39 (276af05): Fixed HUD capture CORNERS, Quest 3 defaults. 40 (4237e6e): enemy bar shift (child writes), click volume
  rescale, Recenter view.
- 41 to 45: damage numbers shift attempts, door hack backdrop, enemy lock, single Recenter, PDB artifact in CI.
  45 (9709002) shifts enemy bars / damage only through the projection (does not work: the GUI camera projection hook
  is not called per element).
- 46 (ea4d7da, run 41050220176, sha256 5ec6b9d0...a832) INSTALLED: PragmataFixes rewritten, crash fixed (see below).

## Crash hunt 2026-10-29 / 30 (resolved in Build 46)

- Symptom: random access violations in game code on worker threads (animation, collision, navigation, hacking scan,
  lighting, event queues), corrupted / non-canonical pointers, once executing heap memory. Every VR run from Thursday
  13:31 on crashed within 1 to 3 minutes, mostly around enemy hacks; no mod frame on the crashing thread.
- Ruled out step by step: OFXR Bridge layer, Virtual Desktop OpenXR layer, DisplayFusion hook, headset / runtime, AFW vs
  NATIVE, REFramework config (ultrawide options, camera), saved settings folder, game install (full reinstall), Windows
  updates / NVIDIA / DLSS files (nothing changed), Windows BSOD history (Steve's earlier Pimax automation issue, fixed
  about Oct 24, unrelated), VR itself (Build 40 crashed flat with the OpenXR loader renamed).
- Decisive: flat, VR off: PureDark's original PRAGMATA AFW beta.1 DLL = 2 clean loops; Build 40 with HUD code off
  (enabled=0) = crash; Build 35 = clean loop. So the Build 36 port of the Lua fixes was the cause. It hid / restored HUD
  pieces around every draw on the render threads (set_Visible twice a frame, incl. the hacking gauge and door hack
  EffectTextures that game workers animate during a hack), created a managed string per getObject lookup and edited
  ColorScale mid draw. Earlier clean sessions on Builds 36 to 40 were short.
- Build 46: all fixes run once per frame on the main thread in on_pre_application_entry("PrerenderGUI"); elements found
  with via.Scene.findGameObject (only those drawn in the last 2 s); lookup strings created once and add_ref'd; hide once
  and leave hidden (show again only when a fix is turned off); the draw callback only records drawn elements and skips
  the brackets (return false). ini switches fix_brackets, fix_label, fix_door_vfx, fix_gauge_vfx, hide_ghost,
  hide_hack_backdrop.
- Result (Steve 2026-10-30 08:15): one flat loop and one VR loop (Pimax, NATIVE) clean; door hack shadow box gone.
  Fixed HUD did not show in that run because the reinstall left REFramework's config at defaults (Ultrawide fix OFF; the
  Fixed HUD needs it on). Original re2_fw_config.txt restored from the backup.

## Rules learned

- Never write to game GUI objects from the GUI draw callbacks / render threads, not even hide-and-restore. Do it on the
  main thread (application entry callbacks), once, and leave it.
- Never create managed objects (strings) per frame from render threads.
- The FLAT / ANCHORED HUD code in VR.cpp still sets view type, positions and child positions around each draw on the
  render threads (since about Build 16). It has run for days without crashes, but it is the same pattern: move it to
  the main thread when touching that code.
- Bisect crashes by builds AND flat with VR off; compare against PureDark's original DLL.
- The main log is replaced each launch; anything needed across sessions goes in reframework/data.

## Backups (2026-10-30)

- D:\Projects\PragmataVR\game_backup_20261030: reframework folder, re2_fw_config.txt (original, Ultrawide fix on),
  config.ini (game graphics), PDAFWPlugin.dll (beta.6), openxr_loader.dll.
- Virtual Desktop OpenXR layer is DISABLED in HKLM\SOFTWARE\Khronos\OpenXR\1\ApiLayers\Implicit (value 1). Turn back on
  (value 0) before Quest use.

## AFW plugin (PDAFWPlugin.dll) for release

- Required even in NATIVE (InitDevice at startup). Closed source; version info "MIT License", no redistribution terms.
  Steve runs RE9 AFW beta.6 (sha256 643281327028d156c83d7ed701a6c7176a8fdf46544b513da960fa12e5dfe259). Plan: ask
  PureDark; default link plus hash check; startup check for a missing or wrong plugin.

## Next

- Confirm Build 46 over longer VR sessions, AFW too, then on the Quest.
- Enemy bars / damage numbers shift: redo on the main thread (Build 40's child-position approach looked right).
- Profile key robust to small FOV changes.
- v1.0 items: startup plugin check, install package (DLLs only, no Lua), default render mode decision, log cleanup
  (per-frame FLAT HUD ui3400Gui log lines), teaser post and stereo images.

## Planned: Picture setting (cross-mod standard, 2026-11-08)

- Setting: Picture = Auto (default) / Steady (projection) / Panel (quad). Auto = projection on the Virtual Desktop
  runtime, quad everywhere else (SteamVR, Pimax). See C:\VRLab\games\OriVR\Proposal_Layer_Choice_For_All_Mods.md
  and unified reference v1.3 section 8a. Log runtime, headset and the layer picked.
- Virtual Desktop runtime name: `VirtualDesktopXR` (RigA CupheadVR log 2026-11-08: "XR: runtime VirtualDesktopXR
  1.1.0"; OFXR has also seen "VirtualDesktopXR (Bundled)"). Match loosely: lowercase, strip spaces / hyphens /
  underscores, then contains `virtualdesktop` or `vdxr`. SteamVR reports `SteamVR/OpenXR`.
- Quads today (fb32083, all in OpenXR::end_frame, src/mods/vr/runtimes/OpenXR.cpp):
  - HUD elements, lines 1658-1678: one quad per element (hacking circle, health, stamina, weapon wheel, tutorial,
    pickups, objective, New-mode subtitles, reticle), one shared swapchain. Fixed = stage space, Follows Head = view
    space, reticle always view space. List built at D3D12Component.cpp:991-1093, image by pragmata_update_hud_quad (754).
  - Mod menu, lines 1680-1693: one room-fixed quad, pragmata_update_menu_quad (D3D12Component.cpp:330).
  - `hud_layer` (line 1634) is declared but unused.
- Already projection: title, splash, full-screen menus (ui51xx), cutscenes, loading, Original-mode subtitles, world
  markers. No theater / virtual-screen mode.
- Size: medium, 1 to 2 sessions plus a headset round.
  - Small: setting + Auto + logging. Runtime name is read at OpenXR.cpp:470 into a local; store it where the setting
    can reach it. Headset already logged at VR.cpp:1896 and to pragmatavr_headsets.txt.
  - Small: menu. Start from the existing paste path pragmata_composite_menu (D3D12Component.cpp:1404-1406); it draws a
    rotated rectangle, not true perspective, so tidy it.
  - Real work: HUD. New per-eye pass drawing each element from the same list with the submitted pose / FOV.
  - Trap: the existing paste runs before AFW warp, so anything drawn there doubles in AFW. The HUD pass must run after
    warp; test Native and AFW.
- BUILT 2026-11-08 as 1.0.2 (commit a2650b3, run 42486788354, artifact PRAGMATA-dinput8), NOT YET TESTED in a headset.
  GENERAL tab row "Picture" (AUTO / STEADY / PANEL), ini picture=0/1/2. STEADY = pragmata_update_steady in
  D3D12Component.cpp: the HUD element quads and menu quad are drawn (SpriteBatch with a full world-view-projection matrix)
  into a second transparent projection layer, eye-size SRGB swapchains, after AFW warp; quads not submitted. Falls back to
  PANEL on setup failure or 120 layer rejections. Log lines start "[PragmataVR] Picture".
  To test: Quest 3 / VD in AUTO (expect AUTO: STEADY), Pimax in AUTO (expect PANEL), force STEADY on Pimax; check menu and
  HUD sharpness, colors, Native and AFW, Fixed and Follows Head, reticle. Extra VRAM in STEADY: 2 eye-size swapchains.
