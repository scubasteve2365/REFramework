# Pragmata VR: Handoff (updated 2026-10-27, Build 29 installed. FLAT HUD solved; ANCHORED continues in a new session,
# see claude/PragmataVR_ANCHORED_HANDOFF.md first)

Read this first, then `PragmataVR_STATUS.md` (per-build detail), then `PragmataVR_MOD_MENU.md` (the frozen mod
menu and how to add entries to it). `VR_Mod_Catalog.md` and `PragmataVR_README.md` are reference.

## Goal

A shareable, native-stereo, third-person, gamepad VR mod for PRAGMATA (Capcom, RE Engine), built on REFramework, with
the community fix pack's work folded in and an in-headset mod menu so each player can tune the HUD.

**Current goal: fix the in-game HUD.** The mod menu is finished and frozen.

## Steve's working preferences (this project)

- Native stereo is the baseline (REFramework "Two Frame Sequential"). AFW stays an optional user choice.
- Gamepad, third person, OpenXR, simple install. Pimax Dream Air on SteamVR, RTX 5090.
- All tuning is done with the in-headset mod menu, not F-key hotkeys (rule for all future VR mods).
- HUD elements must be FIXED in the room, not following the head (Steve, 2026-10-25, rule for all future game mods).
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
- Always re-stage and hash every file after deploying to his PC (device_commit_files has written stale files before;
  stage each new file under a fresh folder, never one that held an older copy).
- Claude can add and replace files on his PC but cannot delete; give him exact delete lists or a .bat.
- Warn before anything that may trip Windows Defender (a new DLL in the game folder).
- Writing: no em dashes. Code and config as full files with real paths and values.

## Game and install

- Game: `E:\SteamLibrary\steamapps\common\PRAGMATA`. `PRAGMATA.exe` dated 2026-09-26 (patch_002).
- Ships DLSS (SR, RR, FG) via Streamline, FSR 3.1, XeSS, D3D12 Agility SDK.
- Mod settings file: `E:\SteamLibrary\steamapps\common\PRAGMATA\reframework\data\pragmatavr_hud.ini` (rewritten by the
  menu, re-read live within about a second). Snapshots: `reframework\data\snapshots`. Log:
  `E:\SteamLibrary\steamapps\common\PRAGMATA\re2_framework_log.txt` (game root, not the reframework folder).
- Folders to connect in a new session: the game root `E:\SteamLibrary\steamapps\common\PRAGMATA` (DLL and log) and
  `D:\Projects\PragmataVR`.

## Repo and builds

- Fork: https://github.com/scubasteve2365/REFramework (public), branch `pragmatavr`, based on PureDark RE9AFW 0811a8a.
- GitHub Actions "PragmataVR build" builds only PRAGMATA (VS 2026, about 15 minutes) and publishes dinput8.dll plus
  BUILD.txt (commit, run, sha256) to branch `pragmatavr-builds`. Deploy from there; keep a copy at
  `D:\Projects\PragmataVR\builds\build<N>_<commit>\dinput8.dll`.
- Pushing from a cloud session: attach the repo with add_repo (push access), then push from a clone of `pragmatavr`.
- Commits on `pragmatavr` (newest first):
  - 92f2bbc Build 21: HUD mode 3D / FLAT / PANEL; FLAT = game's flat HUD (follows the head) with per-element size,
    position and eye gap on its own flat_* values. sha256 18f296aa...ce3f. Steve: best so far, all elements sharp.
  - abb95bc Build 22: FLAT fixed element centers (no bounce, shrink in place), frosted glass hidden, Up/down positive
    = down, menu Distance flipped, INV flags cleared. sha256 ed71fed0...b663. Fixed bounce and frosted glass; tutorial / weapon wheel still clip.
  - 584633f Build 23: Element masks test toggle and mask log. sha256 e4815379...4826. Masks were not the cause.
  - ba8b4da Build 24: FLAT 3D panels as Screen views (toggle), render target log. sha256 302430b0...bed5. Steve retuned FLAT, glued mode done.
  - 74b5275 Build 25: ANCHORED mode, collapsible menu sections, per-element locks, DEVELOPER group.
    sha256 d11255d6...62ef. Did not anchor: UI buffer rotates.
  - 86c3be4 Build 26: follow the rotating UI buffer, _cap.png snapshot. sha256 fbe86deb...5a8a. Crashed at startup in ANCHORED (stale RTV).
  - cfedd2b Build 27: fresh RTV per hand-off, in-game UI buffer only. sha256 17fe9901...059e. No crash; eyes erased but panel boxes empty.
  - 5752f01 Build 28: first-pass capture, drawn-only boxes, dev settings retired, 3D mode removed. sha256 90fb9f42...2464.
    First real anchoring, but the panel flashed (first pass often wiped).
  - 9a466b5 Build 29: panel copy only at hand-offs with draws. sha256 112500e4...8b00. INSTALLED. FLAT fine; ANCHORED panel empty (draw counting
    sees no UI draws). Best ANCHORED so far is Build 28 (anchored but flashing).
  - 3d8bd21 Build 20: HUD copied at the UI buffer hand-off, element areas cleared from the eye images.
    sha256 9e6ed565...f3df.
  - 6175b09 Build 19: Glued HUD removal test (did not work: the UI buffer is drawn alone), snapshot crash fix.
    sha256 35c28c03...99ac.
  - 88ee0d8 Build 18: GPU trace (render targets per draw around snapshots), HUD panel rejection fix.
    sha256 6bcdee74...5b09.
  - 1d652c5 Build 17: HUD panel from the engine UI buffer (one room-fixed quad, whole flat HUD), Engine UI blend
    test. sha256 35a4e5a0...457b.
  - 3de7442 Build 16: HUD capture test (UI buffer in snapshots, Flat HUD test toggle). sha256 5dfabe53...9cee.
  - 00a36cc Build 15: companion layers drawn with their elements, paired snapshots. sha256 92c8dea2...f61a. (13430d2 / daa0dd3 / 37be94f are the same code plus CI retriggers.)
  - b670281 Build 14: room-fixed HUD as a panel at the HUD distance (1.5 m). sha256 6b2d3a50...ba05.
  - 2b66c88 Build 13: HUD panels pinned in GUI camera space (no-op, removed in 14), snapshot series. sha256 5e08af99...75f6.
  - 5efa21a Build 12: scrolling mod menu, room-fixed HUD, better element centers. sha256 c0d472b6...b380.
  - aeb3c50 Build 11: per-element HUD, size grows around each element's center. sha256 5452e349...f7c9.
  - 29dee3e Build 10: menu edit mode, INV focus, mod menu settings first, quieter clicks. sha256 522aa7c6...7188.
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
  ui2150Gui (weapon wheel), ui2100Gui / ui2201Gui / ui2002_00Gui (tutorials). ui2160Gui is not tuned from Build 11
  (the fix pack lists it with the hacking target brackets).
- Hacking circle tuned in the per-element layout (Dream Air): size 0.9322, x -275, y -75, gap 12. Locked defaults in
  Build 11 (`HACK_LOCKED_*` in PragmataHud.hpp, also `D:\Projects\PragmataVR\HACKING_CIRCLE_LOCKED.txt`).
- Ghost layer on the tutorial box hidden by `zz_pragmatavr_hide_ghost.lua` (`hide_ghost=1`). Confirmed.
- Mod menu: DONE and frozen (Build 10). Lesson for the HUD: anything drawn as a flat sprite pasted into each eye
  image bends with head turns; a compositor layer, or true per-eye projection, does not.

## In-game HUD: where it stands (Build 11)

- Steve's Build 10 test (2026-10-25): stick with the element-by-element approach. The single game-screen HUD was no
  better and broke the hacking circle. Hacking circle must stay locked at the good values. Core problem: health,
  stamina, weapon wheel and tutorial are far too small, need about 4-5x, and enlarging them moved them out of view.
  Other problems with these elements exist but Steve wants size solved first.
- Cause: Size scaled each panel's first child around the panel origin while the element sits toward a corner of a
  full-screen canvas, so it moved outward by the same factor. Health and weapon wheel also shared one size and spread.
- Build 11 fix: per-element groups (hack, health, stamina, weapons, tutorial); Size grows every top-level child around
  the element's center found by walking the panel's GUI tree (leaf positions only, rotation ignored, cached 16
  frames). Toggle "Size grows from" ELEMENT CENTER / PANEL ORIGIN. Hack keeps the old behaviour. layout_mode forced 0.
  Older ini files get the locked hack values and are rewritten with ini_version=11.
- Build 11 test (2026-10-25): the menu was cut off (1498 px tall vs a 1080 px ImGui target), so Stamina and lower
  rows could not be reached; the HUD followed the head, which made adjustments hard to judge; and the log showed the
  element centers landed at the canvas middle (full-screen Material / Effect layers and ParamSetter helpers stretched
  the box). Build 12 fixes all three: the band area scrolls and follows the highlight, the HUD is fixed in the room
  (eye_proj * eye_view * anchor in the GUI projection hook; older ini files cannot turn it off), and the center skips
  those types and points on the canvas edge or center (expected: health about (91, 964), weapon wheel about
  (1554, 937) on the 1920x1080 canvas).
- Build 12 test: menu scrolling approved. Elements can be made large and placed well, but look "partially rendered",
  still move somewhat with head position, and pop in and out of 3D. Build 13 pins each panel at its resting pose
  relative to the GUI camera (removes the game's own HUD sway and the per-eye mismatch), toggle HUD motion PINNED /
  GAME, plus a Snapshot series action. The keyboard Pause key also opens the game's Archive menu, so use the series.
- Build 13 test: movement only slightly better, still popping. The pin log proved the GUI camera and panels never
  move (identity), so the game does not sway the HUD. Snapshots showed the real cause: Build 12's fixed-HUD math
  applied each eye's head offset (meters) to GUI space (not meters), so the HUD was about 22% of the image apart
  between eyes (read as very close, swung with head moves, weapon wheel off the left eye). Build 14 maps the
  follow-head HUD image onto a panel at the HUD distance (default 1.5 m) seen from each eye, independent of GUI units.
- Steve asked to talk through the plan before each build (builds take about 15 minutes).
- Build 14 test: no change. Root cause found: health / stamina / weapons / tutorial each have a Screen-mode companion
  (ui2131 / ui2141 / ui2151 / ui2101) that REFramework's generic code turned into its own head-following sheet, so each
  element's two halves were placed by different systems. Build 15 draws each companion exactly like its 3D partner.
- If GitHub Actions does not start a run after a push, check that the workflow is enabled (GitHub disabled it once);
  Steve can re-enable it, then push an empty commit to trigger.
- Steve: the community fix pack is reference only; do not follow it closely. He welcomes better approaches.
- Build 15 test failed (see STATUS). NEW DIRECTION approved by Steve: capture the HUD as the game draws it flat and show
  each element as its own room-fixed OpenXR quad layer like the mod menu. Build 16 tests whether the engine's UI buffer
  holds a clean HUD image. NEXT: read the _ui0 / _ui1 snapshot images and log lines, then plan Build 17.
- Build 16 result: the UI buffer holds a clean, premultiplied HUD-only image; flat mode lays the elements out like the
  monitor. Build 17 shows it on a room-fixed quad. NEXT: Build 17 test results (what Engine UI blend OFF removes),
  then Build 18 removes the flat elements from the eye images and splits the panel into one quad per element.
- Build 17 result: the panel never showed (start-up frame rejections wrongly turned it off; fixed in 18). The engine
  writes UI into the eye image and the UI buffer at the same time; no blend step to intercept, elements too opaque to
  subtract. Option A chosen: redirect the four elements' GPU draws to the UI buffer only. Build 18 traces how the two
  writes happen. NEXT: read "GPU trace" and "Overlay layer" log lines, then plan Build 19 (the redirect, and one quad
  per element with Size and position).
- Build 18 result: the HUD panel works and is close to Steve's vision; the remaining problem is the glued flat copy
  in each eye. NEXT: Build 19 log ("Glued HUD ..." lines: are UI-buffer target sets shared with other targets?) and
  Steve's REMOVED test. If removal works, Build 20 puts the hacking circle and reticle back into the eyes and splits
  the panel into per-element panels with Size and position.
- Build 19 result: the engine draws the UI into the UI buffer alone and blends it onto the eyes later. Build 20 copies
  the buffer at that hand-off (ResourceBarrier hook) and clears the four element areas before the blend. NEXT: does
  the glued copy disappear while the panel keeps the elements? Then Build 21: one quad per element with Size and
  position.
- Build 20 result: Steve's favourite look so far turned out to be the Build 16 flat test, stuck on in the ini since
  its menu row was removed (it overrides all tuning). Clean, but head-locked and full-screen sized, so the edges clip.
  Steve's direction (2026-10-26): a glued (head-locked) HUD is fine as a development step, and being able to play at
  all is a success; the real goal is both modes as options, glued and anchored, each tunable.
- Build 21: HUD mode row cycles 3D / FLAT / PANEL. FLAT tunes each element and its companion in canvas pixels around
  the element center (shared center for both halves); hacking circle has separate FLAT values (lock = 3D only).
  Build 21 test: best so far. Build 22 fixed the bounce, shrink cropping and frosted glass panels.
  Steve's goal: remove the INV boxes eventually (directions fixed in code instead).
  NEXT: Steve tunes FLAT in the headset. Then the anchored version: feed the tuned flat HUD to the room-fixed panel
  (PANEL), which needs the glued copy gone from the eyes (Build 20 erase rectangles assume the untuned layout; erase
  the whole UI buffer or the tuned boxes instead).
- Older NEXT (Build 15 test): with Companion layers = WITH ELEMENT, do all elements stay put at one depth? Compare with
  REFRAMEWORK. Read the "3D panel" / "Companion" log lines and a paired Snapshot series.
- NEXT (Build 14 test): does the HUD now stay put, keep one steady depth, and show in both eyes? Settle the HUD
  distance by feel. Check whether the "partially rendered" look remains (the left-eye health bar was cut off in the
  Build 13 snapshot). Hacking circle gap 12 may no longer be needed (the panel gives true stereo).
- Older NEXT notes: get Steve's headset results and his Snapshot series. Read the "Pin <panel>" log lines (camera, panel and HMD
  positions over time) to see whether the GUI camera follows the HMD and what still moves. Look at the snapshots for
  the "partially rendered" look (suspects: the holo scanline / Material layers scaled up, low render resolution under
  DLSS, the companion views ui2131 / ui2141 / ui2151 / ui2101 drawn unscaled on top). Read re2_framework_log.txt for "Element center for ..." lines (center, box and a
  dump of each panel's GUI tree) and "Loaded pragmatavr_hud.ini v11". If elements still drift when enlarged, the
  center is wrong: use the tree dump to pick better points (for example skip full-screen backgrounds or include
  sizes of textures).
- Fallback if per-element scaling cannot look good: render the flat HUD into a texture and show each element as its
  own OpenXR quad layer (the menu's proven path), with independent size and placement. Not started.

## Still open (after the HUD size)

- Other HUD element issues Steve has not listed yet (ask after the size test).
- Hacking circle alignment between eyes.
- Fix pack items to port or re-check: hacking target brackets (ui3203, ui2160), cinematic side masks (ui0420), location
  label opacity (ui3010), door hack VFX (ui3500, ui3510), orange HUD effect (ui2130), subtitles (ui2010), menu screens
  (costume, Firmware Updater, Bot Database, Stamp Club). Known issues: Shelter reflections, reticle depth, loading
  screen and cinematic artifacts.
- DLSS sharpness A/B for 3D panels; heavy-combat performance; AFW as an option; upstream PRs; packaging (only when
  Steve says); credits to praydog, PureDark, TokyoTKO/WinterWolf, and the Barlow font (SIL OFL 1.1).

## Files on Steve's PC (`D:\Projects\PragmataVR`)

- builds\: build8_4a071b2, build9_da710e4, build10_29dee3e, build11_aeb3c50, build12_5efa21a, build13_2b66c88, build14_b670281, build15_00a36cc, build16_3de7442, build17_1d652c5, build18_88ee0d8, build19_6175b09, build20_3d8bd21 (each dinput8.dll)
- context\: handoff files plus the approved menu previews (menu_b10_inv.png, menu_b10_edit_crop.png)
- HACKING_CIRCLE_LOCKED.txt, pragmatavr_hud_build6_backup.ini, README.md, BASELINE_TESTS.md, setup_repos.ps1
- HUD_MENU.txt and HUD_HOTKEYS.txt are outdated (menu controls are in PragmataVR_MOD_MENU.md)
- reference\ (fix pack patch and scripts), downloads\ (REFramework builds, AFW zips, fix pack, HUD Controls, etc.)
