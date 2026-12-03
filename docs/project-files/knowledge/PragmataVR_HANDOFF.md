# Pragmata VR: Handoff (updated 2026-10-25, for the in-game HUD session)

Read this first, then `PragmataVR_STATUS.md` (per-build detail), then `PragmataVR_MOD_MENU.md` (the frozen mod
menu and how to add entries to it). `VR_Mod_Catalog.md` and `PragmataVR_README.md` are reference.

## Goal

A shareable, native-stereo, third-person, gamepad VR mod for PRAGMATA (Capcom, RE Engine), built on REFramework, with
the community fix pack's work folded in and an in-headset mod menu so each player can tune the HUD.

**This session's goal: fix the in-game HUD.** The mod menu is finished and frozen.

## Steve's working preferences (this project)

- Native stereo is the baseline (REFramework "Two Frame Sequential"). AFW stays an optional user choice.
- Gamepad, third person, OpenXR, simple install. Pimax Dream Air on SteamVR, RTX 5090.
- All tuning is done with the in-headset mod menu, not F-key hotkeys (rule for all future VR mods).
- **Mod menu is frozen (2026-10-25, Build 10).** Do not change how it opens, closes, navigates, edits, sounds, renders
  or looks. Adding new entries for new features is expected; use the existing row kinds and style, following the
  recipe in `PragmataVR_MOD_MENU.md`. Ask Steve before anything that would need a new kind of control.
- Work one subsystem at a time; Steve tests each build in the headset before moving on.
- VR resolution is set only in SteamVR per-app. Keep REFramework `OpenXRResolutionScale` at 1.0.
- No desktop interaction once the headset is on.
- Do not package release zips until Steve says a build is tested and will be shared.
- File references: give the computer:// link plus the full Windows path in parentheses.
- Steve is new to git/GitHub; give plain step-by-step instructions. Publish under the handle scubasteve2365, never his
  real name.
- Always re-stage and hash every file after deploying to his PC (device_commit_files has written stale files before).
- Claude can add and replace files on his PC but cannot delete; give him exact delete lists or a .bat.
- Warn before anything that may trip Windows Defender (a new DLL in the game folder).
- Writing: no em dashes. Code and config as full files with real paths and values.

## Game and install

- Game: `E:\SteamLibrary\steamapps\common\PRAGMATA`. `PRAGMATA.exe` dated 2026-09-26 (patch_002).
- Ships DLSS (SR, RR, FG) via Streamline, FSR 3.1, XeSS, D3D12 Agility SDK.
- Mod settings file: `E:\SteamLibrary\steamapps\common\PRAGMATA\reframework\data\pragmatavr_hud.ini` (rewritten by the
  menu, re-read live within about a second). Snapshots: `reframework\data\snapshots`. Log: `re2_framework_log.txt`.

## Repo and builds

- Fork: https://github.com/scubasteve2365/REFramework (public), branch `pragmatavr`, based on PureDark RE9AFW 0811a8a.
- GitHub Actions "PragmataVR build" builds only PRAGMATA (VS 2026, about 15 minutes) and publishes dinput8.dll plus
  BUILD.txt (commit, run, sha256) to branch `pragmatavr-builds`. Deploy from there; keep a copy at
  `D:\Projects\PragmataVR\builds\build<N>_<commit>\dinput8.dll`.
- Commits on `pragmatavr` (newest first):
  - 29dee3e Build 10: menu edit mode, INV focus, mod menu settings first, quieter clicks. sha256 522aa7c6...7188.
    INSTALLED.
  - da710e4 Build 9: mod menu as a room-fixed OpenXR quad layer, HUD-style look. sha256 0025fec5...1ff3.
  - 4a071b2 Build 8: room-fixed HUD screen and mod menu (6DoF). sha256 51cac9bd...fb86.
  - 2b87e46 Build 7, da67119 Build 6, 501c352 Build 5, 8593cba Build 4, 44fd899 Build 3, 537ec30 Build 2,
    b8ef8c4 CI fixes, c59510d Build 1.

## Base decision (2026-10-23)

- Mainline nightly (d4611ae): black world and smeared menus on the current game. PureDark PRAGMATA AFW beta.1 in Two
  Frame Sequential renders correctly in native stereo: CHOSEN BASE. Fix pack v1.1.0 DLL crashes on the current game.
- PureDark's fork has sequential-mode fixes mainline lacks (per-eye DLSS instances, item inspection and prompt
  double-vision fixes, sharpening, fog toggle, TAA scan line fix).
- Stereo is native: REFramework re-runs the render chain for the right eye without advancing the game update.

## What is solved

- GUI camera projection hook (Build 1): Pragmata's `via.gui.GUICamera.get_ProjectionMatrix` wrapper (`4C 89 C1`) is
  matched exactly and hooked. Upstream PR candidate.
- HUD types: HUD1 = flat Screen-mode GUI REFramework already moves to its VR panel (reticle, ammo, menus). HUD2 =
  World-mode 3D HUD through the GUI camera: ui3400Gui (hacking circle), ui2130Gui (health), ui2140Gui (stamina),
  ui2150Gui (weapon wheel), ui2160Gui (frame), ui2100Gui / ui2201Gui (tutorials).
- Hacking circle tuned in the per-panel layout (Dream Air): hack.size=0.9322, hack.x=-275, hack.y=-75, hack.gap=12
  (`D:\Projects\PragmataVR\HACKING_CIRCLE_LOCKED.txt`).
- Ghost layer on the tutorial box hidden by `zz_pragmatavr_hide_ghost.lua` (`hide_ghost=1`). Confirmed.
- Mod menu: DONE and frozen (Build 10). OpenXR quad layer fixed in the room, pad blocking, edit mode, click volume.
  Lesson for the HUD: anything drawn as a flat sprite pasted into each eye image bends with head turns; a compositor
  layer, or true per-eye projection, does not.

## What did not work (do not repeat)

- Per-panel projection tweaks (Build 2): the GUI camera projection is requested once per frame for all 3D panels.
- Per-panel scaling of health, weapon wheel and tutorial (Builds 3-6): too small, drifted off screen when scaled up.
- Rotation-only "fixed" HUD (Build 6): still tilted, panned and orbited with the head.
- Pasting UI into each eye image as a flat rotated sprite (menu Builds 4-8): bends with head turns.
- The fix pack's Screen-mode forcing scripts and HUD Controls layout (Quest 3 / AFW tuned).

## Current state of the in-game HUD (starting point for this session)

- Still Build 8's code: `layout_mode=1` "game screen" keeps the game's flat GUI projection and maps the whole 3D HUD
  onto one virtual plane in tracking space, applied through the hooked GUI camera projection
  (`VR::hijack_camera` area in VR.cpp, `screen_projection` / `hud_plane` in PragmataHud.hpp). Defaults 70 degrees wide,
  2.0 m, centered, 8 degrees down, FIXED in the room or FOLLOWS the head.
- Steve said Build 8 was problematic overall but the HUD-specific observations were not recorded. FIRST: ask Steve what
  the HUD does wrong in the headset now (Build 10 installed; HUD behaves as Build 8), and ask for snapshots (Take
  snapshot in the menu).
- Before designing: check how reference mods handle 3D HUD in RE Engine VR (mainline REFramework, PureDark's fork, the
  TokyoTKO fix pack, VR_Mod_Catalog.md). Treat them as input, not gospel.
- Menu rows for the HUD live under GAME HUD SETTINGS and may be removed, renamed or added as the HUD design changes.

## Still open (after the HUD)

- Hacking circle alignment between eyes in whatever HUD design wins.
- Fix pack items to port or re-check: hacking target brackets (ui3203, ui2160), cinematic side masks (ui0420), location
  label opacity (ui3010), door hack VFX (ui3500, ui3510), orange HUD effect (ui2130), subtitles (ui2010), menu screens
  (costume, Firmware Updater, Bot Database, Stamp Club). Known issues: Shelter reflections, reticle depth, loading
  screen and cinematic artifacts.
- DLSS sharpness A/B for 3D panels; heavy-combat performance; AFW as an option; upstream PRs; packaging (only when
  Steve says); credits to praydog, PureDark, TokyoTKO/WinterWolf, and the Barlow font (SIL OFL 1.1).

## Files on Steve's PC (`D:\Projects\PragmataVR`)

- builds\: build8_4a071b2, build9_da710e4, build10_29dee3e (each dinput8.dll)
- context\: these handoff files plus the approved menu previews (menu_b10_inv.png, menu_b10_edit_crop.png)
- HACKING_CIRCLE_LOCKED.txt, pragmatavr_hud_build6_backup.ini, README.md, BASELINE_TESTS.md, setup_repos.ps1
- HUD_MENU.txt and HUD_HOTKEYS.txt are outdated (menu controls are in PragmataVR_MOD_MENU.md)
- reference\ (fix pack patch and scripts), downloads\ (REFramework builds, AFW zips, fix pack, HUD Controls, etc.)
