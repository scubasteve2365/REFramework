# Pragmata VR: Fixed (anchored) HUD handoff (updated 2026-10-27, Build 34 installed)

Start here for the Fixed (room-fixed, formerly "ANCHORED") HUD work. Read this whole file first, then
`claude/PragmataVR_HANDOFF.md` (general project, rules, build and deploy). On Steve's PC all docs are in
`D:\Projects\PragmataVR\context`.

## Status: the Fixed HUD is DONE as far as Steve is concerned (2026-10-27)

- Fixed mode works (since Build 31). Switching modes works. Door hacking HUD works (Build 33).
- Steve will not do a formal sign-off test; he is ready to move on. Placement tuning (HUD distance, Panel size, Panel
  left / right, up / down) will happen naturally during his playthrough; the tuning knobs stay in the final release so
  every player can adjust to taste.
- **Mode names (Build 34, Steve's choice):** the menu shows **FIXED** ("the HUD stays put in one place in front of you",
  internally HudModeAnchored = 2, `hud_panel`) and **FOLLOWS HEAD** ("the HUD moves with your headset", internally
  HudModeFlat = 1, `flat_test`). Code, ini keys (`flat_*`, `hud_mode`) and internal names are unchanged.

## Build 34 (commit ba3b49d, run 40607578728, dinput8.dll sha256 32df0864...cde5) INSTALLED, awaiting Steve's play

Saved at `D:\Projects\PragmataVR\builds\build34_ba3b49d`. Both deployed copies hashed and confirmed.

1. **Element boxes from measurements** (FLAT_BOXES, game-layout canvas px, PragmataHud.hpp):
   - weapons {1180,500,1920,1080} -> {1160,500,1575,890}. Measured in the Build 31 captures (UI buffer px): the wheel
     with its glow spans about (2320,2240)-(2740,2650); the old box (2290,2100)-(3433,2996) was about 3x the wheel and
     in Build 32 took in a large piece of the door hack HUD. Top kept for headroom (Build 28 note: the wheel reaches
     above its companion). NOT measured: the wheel while switching weapons. If it clips, Steve turns on Show element
     boxes (DEVELOPER) and takes a snapshot.
   - tutorial bottom 400 -> 450 (a 4-line "Hacking Objects" tutorial reached the 400 edge; room for about 2 more lines).
   - stamina bottom 1050 -> 1020. Health unchanged (its box overlaps stamina's, harmless).
   - The Build 32 `HUD content extents` log turned out useless (overlapping boxes and passing HUD made every extent the
     full box); measure from `_cap.png` snapshots instead.
2. **Follows Head frees the Fixed HUD VRAM:** `pragmata_release_fixed_hud` (D3D12Component.cpp) releases slots,
   readback buffers, good, comp and src after 60 left-eye frames in Follows Head (so no recorded command list can still
   copy into them); `pragmata_update_hud_quad` drops the OpenXR quad swapchain. Recreated on the next switch to Fixed.
3. **Diagnostics removed:** `pragmata_trace::install` hooks only ResourceBarrier (the other 9 hooks are no longer
   installed; code paths fall back to plain calls). One log line a minute: `Fixed HUD, last 60 s: ...`.
4. **Renaming:** `hud_mode_name` returns "FIXED" / "FOLLOWS HEAD"; menu hints (HUD mode, HUD distance, Panel size, Eye
   gap, Show element boxes) and ini comments use the new names.

## How the Fixed HUD works (Build 31 design, code map)

- **Cause it solves:** the engine hands its UI buffer off about twice per eye frame and exactly half of the passes are
  blank (often a new pool texture per frame). The engine's UI draws are invisible to D3D12 hooks.
- **The engine's UI buffer** (3756 x 3264, format 29, premultiplied alpha). `VR::on_pre_overlay_layer_draw` reports it
  through `pragmatavr::g_note_ui_buffer` -> `pragmata_trace::note_ui_buffer`.
- **Hand-off** (`pragmata_trace::barrier`, ResourceBarrier hook, RT -> other): copy the element boxes into one of 8
  capture slots plus up to 24 probe rows per box into the slot's readback buffer, then erase the boxes from the buffer
  so they do not reach the eyes.
- `pragmata_trace::on_present` (every present): probe fence on the game's queue, assigned to slots recorded 2+ presents
  ago. `pragmata_trace::panel_copies` (panel): reads finished probes (alpha > 8 = element there), for each drawn element
  takes the newest slot that holds it into the persistent `good` texture; the panel image is built from `good`.
- **Element boxes:** `pragmatavr::anchored_boxes_px`: FLAT_BOXES moved by the element's size around FLAT_PIVOTS and its
  position, 16:9 fitted to buffer width (scale 1.95625, y offset 575.6); only elements drawn in the last 10 frames.
- **Panel:** `pragmata_update_hud_quad` before `xrEndFrame`: `good` -> `comp` (boxes only, cyan outlines if Show element
  boxes) -> `hud_quad` swapchain, room-fixed via `hud_panel_placement`.
- **Element groups** (`group_for`): hack = ui3400Gui (enemy), ui3510Gui (door), ui3500Gui (listed by the fix pack, not
  seen yet); health = ui2130Gui; stamina = ui2140Gui; weapons = ui2150Gui; tutorial = ui2100Gui, ui2002_00Gui.
  Companions: ui2131, ui2141, ui2151, ui2101. ui2201Gui (large tutorial window) is NOT in a group since Build 32.
  The hacking HUDs stay in the eyes in Fixed mode (they must line up with enemies and doors).
- **Snapshots:** `_left/_right.png`, `_ui0.png` (engine buffer), `_cap.png` (good texture), `_panel.png` (panel image).
- Known limit: anything else the game draws inside an element's box (an enemy health bar passing behind the health bar,
  say) is moved to the panel with it. Tight boxes keep this rare; full separation would need each element drawn on its
  own (big change, only if it becomes a real problem).
- VRAM in Fixed: about 640 MB (8 slots, good, panel image, 3 quad images), freed in Follows Head (Build 34).

## Build history

| Build | Change | Result |
|---|---|---|
| 25-30 | various ways of choosing which hand-off pass to copy | glued / crash / empty / flashing |
| 31 | content picking (probe rows, newest capture that holds the element) | WORKS |
| 32 | large tutorial window out of the tutorial group, tighter tutorial box | tutorial window fixed, no duplicate enemy bars noticed |
| 33 | door hacking HUD (ui3510Gui, ui3500Gui) uses the hacking circle values | works |
| 34 | measured boxes, VRAM freed in Follows Head, diagnostics removed, modes renamed Fixed / Follows Head | (in play) |

## Things not to break

- Follows Head: the projection hook, the FLAT block in `on_pre_gui_draw_element`, Steve's values.
- The mod menu look and controls (frozen; label and hint text changes at Steve's request are fine).
- Developer settings fixed in `HudTune::apply_hud_mode` since Build 28.

## Open items (not started)

- Weapon wheel box while switching weapons: unmeasured (see Build 34).
- Eventually remove the INV boxes from the menu (fix directions in code when Steve marks one).
- Optional later: one quad per element (each its own room position).

## Working rules (from Steve)

- Talk through the plan with Steve and get his OK before every build (about 15 minutes).
- Deploy: fetch dinput8.dll from branch `pragmatavr-builds` (shallow clone needs
  `git fetch --depth 1 origin +pragmatavr-builds:refs/remotes/origin/pragmatavr-builds`; the `+` is required because the
  branch is force-pushed each build, and without it the old DLL stays. Always check BUILD.txt shows the new commit),
  write to the game folder and to `D:\Projects\PragmataVR\builds\build<N>_<commit>`, then re-stage and sha256 every
  written file. Committing by stagedPath wrote 0-byte files in Build 30; send the file with SendUserFile and commit by
  fileUuid.
- Commits from cloud sessions are authored `Claude <noreply@anthropic.com>` (the session's stop hook requires it).
- Warn Steve about a possible Defender alert. Before overwriting `pragmatavr_hud.ini`, stage it fresh and keep his values.
- No em dashes. Code as full files with real values. Separate code blocks per command.
