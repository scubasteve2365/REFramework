# Pragmata VR: build status (2026-10-25)

## Base decision
- Mainline nightly (d4611ae): VR starts but black world and smeared menus on the 2026-09-26 game. Not usable.
- PureDark PRAGMATA AFW beta.1 in Two Frame Sequential: renders correctly in native stereo. Chosen base.
- Fix pack v1.1.0 dinput8.dll crashes at startup on the current game (based on PureDark c619b76, before the PAK fix).

## Repo and builds
- Fork: github.com/scubasteve2365/REFramework, branch `pragmatavr`, based on PureDark RE9AFW 0811a8a.
- GitHub Actions workflow `PragmataVR build` builds only PRAGMATA (VS 2026 on windows-latest, about 15 minutes) and
  publishes dinput8.dll plus BUILD.txt to branch `pragmatavr-builds`. PureDark's Dev Release workflow is disabled.
- Built DLLs kept at D:\Projects\PragmataVR\builds\build<N>_<commit>\dinput8.dll.

## HUD findings
- HUD1: flat Screen-mode GUI that REFramework moves onto its VR panel (2D UI Scale). Reticle, ammo, menus.
- HUD2: Pragmata's World-mode 3D HUD drawn through the GUI camera: ui3400Gui (hacking circle), ui2130Gui (health),
  ui2140Gui (stamina), ui2150Gui (weapon wheel), ui2160Gui (frame), ui2100Gui/ui2201Gui (tutorials).
- Root cause: GUICamera.get_ProjectionMatrix wrapper uses 4C 89 C1 (mov rcx, r8), so the stock 49 8B C8 E8 scan
  missed it. Build 1 matches the exact wrapper (still valid on the 2026-09-26 exe) and hooks it.
- Build 1 result: hacking circle, health, weapon wheel, tutorial all in view. Hacking circle slightly misaligned
  between eyes; health/weapon/tutorial too small.
- Fix pack scripts that force companion views to Screen mode (capture_screen_test, priority_ui_probe) and its
  HUD Controls layout were tuned for Quest 3 in AFW and work against this; disabled for testing.

## Build 2
- reframework/data/pragmatavr_hud.ini, re-read live: enabled, eye_mode (current/swapped/left/right), zoom,
  depth_shift, per-panel <name>.zoom/.x/.y applied to the GUI camera projection.

## Build 2 tuning session findings (2026-10-22)
- The GUI camera projection is requested once per frame for all 3D panels ("outside a GUI element draw"), so
  per-panel projection tweaks cannot work; only whole-HUD zoom/depth_shift/eye_mode apply.
- Hacking circle: right eye image sits a little to the right of the left eye. eye_mode 0 and 1 looked about the
  same; eye_mode 3 (right eye for both) made the gap slightly larger, so the projection is applied per eye.
- Live ini reload works; device_commit_files gave a stale write once (caught by hash, re-sent).

## Build 3 (commit 44fd899)
- Per-group tuning applied to each World-mode panel's GUI view before draw (position, child scale, per-eye x
  shift), restored after draw. Groups: hack (ui3400Gui), vitals (ui2130/2140/2150/2160Gui), tutorial
  (ui2201/2100/2002_00Gui).
- Hotkeys F5-F12, Pause = both-eye PNG snapshot to reframework/data/snapshots. Later replaced by the menu.

## Hacking circle locked in (2026-10-23)
- Steve's tuned values (Dream Air, per-panel layout): hack.size=0.9322, hack.x=-275, hack.y=-75, hack.gap=12. Copy in
  D:\Projects\PragmataVR\HACKING_CIRCLE_LOCKED.txt.

## Build 4 (commit 8593cba): in-headset HUD menu
- REFramework's menu is invisible in the headset under OpenXR. VR::on_frame draws an ImGui window; D3D12Component
  copies its rectangle from the IMGUI render target into each eye image before the eye goes to OpenXR.
- Keys: F1 open/close, Up/Down, Left/Right (Shift = big), Enter = invert box / action, Backspace close, Pause snapshot.

## Build 5 (commit 501c352): gamepad menu control
- Both thumbsticks clicked = open/close, D-pad or left stick = move/change, RB = big steps, A = invert/action,
  B = close (same scheme as DS3 VR). Keyboard controls kept. (Superseded by Build 10's edit mode.)
- XInputGetState hooked: the game gets an idle pad while the menu is open and 400 ms after closing. Confirmed the
  game reads the pad through XInputGetState, so blocking works.

## Build 6 (commit da67119): rotation-locked HUD, ghost layer
- Tutorial box is ui2100Gui; its grey double is Pragmata's offset "aberration" layer at main/layout/offset/under,
  hidden by zz_pragmatavr_hide_ghost.lua (hide_ghost in the ini). Confirmed working.
- 3D panels are drawn with overlay=true and look sharp under DLSS Ultra Performance; not yet confirmed with a DLSS A/B.

## Build 6 test feedback (2026-10-23)
- Per-panel scaling unworkable: health/weapon wheel/tutorial too small, and when scaled up they drift off screen.
  The weapon wheel sat far left. Hacking circle tuning was fine.
- "Fixed" mode still tilted, panned and orbited with the head, menu included (rotation-only lock, no position, and
  the result stayed axis-aligned in each eye image). Menu felt too close and too tall.

## Build 7 (commit 2b87e46): game-screen layout
- layout_mode=1: keep the game's own flat GUI projection and map the whole 3D HUD onto one virtual screen per eye
  (screen.width deg, screen.distance m, screen.yaw / screen.pitch deg). Built, never installed (superseded).

## Build 8 (commit 4a071b2, dinput8.dll sha256 51cac9bd...fb86): room-fixed HUD and menu, 6DoF
- HUD screen is a real plane in tracking space: out = eye_proj * eye_view * B * flat, with B = [right*half_w,
  up*half_h, 0, center] and eye_view = inverse(translate(head_pos) * head_rot * eye_to_head). Head pose from
  get_rotation(0) / get_position(0) each present. Anchor = head yaw + position at recenter.
- Follow mode (HUD position = FOLLOWS) uses the current head pose as the anchor.
- Mod menu was a room-fixed panel drawn with SpriteBatch as a projected rectangle (replaced in Build 9).
- Per-panel group settings still exist for layout_mode=0 only; left neutral.
- Deployed with a fresh ini (layout_mode=1, groups neutral). Build 6 values saved to
  D:\Projects\PragmataVR\pragmatavr_hud_build6_backup.ini.
- Steve tested it (2026-10-25): problematic overall. The menu still tilted and bent with head turns (Build 7 and 8).
  Cause: a flat rotated sprite pasted into each eye image cannot show perspective, so it skewed as the head turned.
  Steve chose to restart from scratch one subsystem at a time, menu first. The HUD-specific Build 8 feedback has not
  been collected yet. Build 8 DLL kept at D:\Projects\PragmataVR\builds\build8_4a071b2\.

## Build 9 (commit da710e4, dinput8.dll sha256 0025fec5...1ff3): mod menu rebuilt
- Scope: the mod menu only. HUD code unchanged from Build 8.
- The menu is now its own OpenXR quad composition layer in stage space (XrCompositionLayerQuad), placed where it
  opens. Each submitted frame the menu rectangle is copied from REFramework's IMGUI render target into a dedicated
  R8G8B8A8_UNORM_SRGB swapchain (pragmata_update_menu_quad in D3D12Component.cpp, called right before end_frame), and
  OpenXR::end_frame adds the layer after the projection layer (runtimes::OpenXR::menu_quad). The headset compositor
  draws it per eye at display time, so it cannot bend, tilt or follow the head.
- Panel size comes from the menu's pixel size: body text 30 px is shown 0.7 deg tall times menu.scale, at any distance,
  so it always fits every row without stretching. menu.width (meters) is replaced by menu.scale ("Text size", 100%).
- Fallbacks: OpenVR, or a runtime that rejects the layer, uses the Build 8 paste-into-eye path.
- New look approved and locked by Steve: dark translucent panel, cyan accents, corner brackets, Barlow Semi Condensed
  (SIL OFL 1.1, embedded). Built first try (run 40192872906).
- Steve's test (2026-10-25): menu stays fixed in the room and fits; he was pleased. Asked for four changes (Build 10).

## Build 10 (commit 29dee3e, dinput8.dll sha256 522aa7c6...7188): menu operation finalized. MOD MENU FROZEN
- Click sounds: Beep() replaced by generated WAV tones played with PlaySound (same 1400 Hz / 220 Hz tones), new
  Click volume setting (menu.click_volume, default 0.5 = half). Reset menu placement keeps the volume.
- D-pad / left stick only navigate: Up/Down rows (per column, through both bands, wrapping), Left/Right to a value's
  INV box and to the other column. A on a value = edit mode (Left/Right change, RB big steps, A or B done; Up/Down
  buzz). A on a highlighted INV box flips invert (A on the row no longer does). B = end editing, else close.
- Menu split into two bands: MOD MENU SETTINGS on top (Placement; Sound and tools), GAME HUD SETTINGS below
  (HUD screen, View; per-panel groups).
- Built first try on CI (run 40222688308). Deployed 2026-10-25, hashes verified. Copy at
  D:\Projects\PragmataVR\builds\build10_29dee3e\dinput8.dll.
- Steve tested it and signed the mod menu off as complete (2026-10-25). From now on the menu's operation and look are
  frozen; only new entries may be added, using the existing row kinds and style. Full spec and the recipe for adding
  entries: PragmataVR_MOD_MENU.md.

## Next: the in-game HUD
- Steve's next goal is fixing the in-game HUD in a new session. The HUD code is still Build 8's game-screen layout
  (layout_mode=1, 70 deg, 2.0 m, 8 deg down, room-fixed plane via the GUI camera projection). Steve found Build 8
  problematic overall; get his specific HUD observations before designing anything.
