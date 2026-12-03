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
  ui2140Gui (stamina), ui2150Gui (weapon wheel), ui2160Gui (listed by the fix pack with the hacking target brackets),
  ui2100Gui/ui2201Gui (tutorials).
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
  D:\Projects\PragmataVR\HACKING_CIRCLE_LOCKED.txt. Built into Build 11 as the locked defaults.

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
  Steve chose to restart from scratch one subsystem at a time, menu first.

## Build 9 (commit da710e4, dinput8.dll sha256 0025fec5...1ff3): mod menu rebuilt
- Scope: the mod menu only. HUD code unchanged from Build 8.
- The menu is now its own OpenXR quad composition layer in stage space (XrCompositionLayerQuad), placed where it
  opens. Each submitted frame the menu rectangle is copied from REFramework's IMGUI render target into a dedicated
  R8G8B8A8_UNORM_SRGB swapchain (pragmata_update_menu_quad in D3D12Component.cpp, called right before end_frame), and
  OpenXR::end_frame adds the layer after the projection layer (runtimes::OpenXR::menu_quad). The headset compositor
  draws it per eye at display time, so it cannot bend, tilt or follow the head.
- Panel size comes from the menu's pixel size: body text 30 px is shown 0.7 deg tall times menu.scale, at any distance.
- Fallbacks: OpenVR, or a runtime that rejects the layer, uses the Build 8 paste-into-eye path.
- New look approved and locked by Steve: dark translucent panel, cyan accents, corner brackets, Barlow Semi Condensed
  (SIL OFL 1.1, embedded). Built first try (run 40192872906).

## Build 10 (commit 29dee3e, dinput8.dll sha256 522aa7c6...7188): menu operation finalized. MOD MENU FROZEN
- Click sounds as generated WAV tones with a Click volume setting. D-pad / left stick only navigate; A = edit mode;
  INV boxes; two bands (MOD MENU SETTINGS on top, GAME HUD SETTINGS below). Built first try (run 40222688308).
- Steve signed the mod menu off as complete (2026-10-25). Full spec and the recipe for adding entries:
  PragmataVR_MOD_MENU.md. Copy at D:\Projects\PragmataVR\builds\build10_29dee3e\dinput8.dll.

## Build 11 (commit aeb3c50, dinput8.dll sha256 5452e349...f7c9): per-element HUD, size grows around each element's center
- Steve's Build 10 HUD test (2026-10-25): per-element tuning got the hacking circle right, but health and tutorial
  could not be made to look good. The single game-screen HUD was no better and broke the good hacking circle. Core
  problem: health / stamina / weapon wheel / tutorial are far too small (need about 4-5x) and making them bigger moved
  them out of view.
- Cause found in the code: Size scaled the panel's first child around the panel origin. Pragmata lays these panels out
  like a full game screen with the element out toward a corner, so a 4x size also moved the element 4x further from
  center. Health and the weapon wheel also shared one Size and one "spread" value, so both could not be corrected.
- Changes:
  - layout_mode is always 0 (per-element). Game-screen code kept but unused; its menu rows are removed.
  - Elements tuned on their own: hack (ui3400Gui), health (ui2130Gui), stamina (ui2140Gui), weapons (ui2150Gui),
    tutorial (ui2100Gui, ui2201Gui, ui2002_00Gui). ui2160Gui is no longer touched (fix pack lists it with the hacking
    target brackets).
  - Size grows around the element's own center: the panel's GUI tree is walked (get_Child / get_Next / get_Position /
    get_Scale / get_Visible, no rotation), the box around visible leaf objects gives the center, and every top-level
    child is moved to center + size * (position - center) and scaled by size. Cached per panel, refreshed every 16
    frames. The first walk per panel logs the center and the tree to re2_framework_log.txt ("Element center for ...").
  - New toggle "Size grows from": ELEMENT CENTER (default) or PANEL ORIGIN (old behaviour). The hacking circle always
    uses the old behaviour so its tuned look is unchanged.
  - Hacking circle defaults to Steve's values and locked. An ini without ini_version=11 (Build 10 and older) has its
    hack.*, hud_fixed and hack_locked lines ignored and is rewritten in the new format.
  - hud_fixed defaults to off (follows head), as the hacking circle was tuned.
  - Size up to 8.00x, Left/right and Up/down up to +/-4000.
- Menu: GAME HUD SETTINGS left column = VIEW, HEALTH, STAMINA; right column = HACKING CIRCLE, WEAPON WHEEL,
  TUTORIAL BOX. Existing row kinds only. Title shows BUILD 11.
- Built first try on CI (run 40226010743). Deployed 2026-10-25, hash verified in the game folder and in
  D:\Projects\PragmataVR\builds\build11_aeb3c50\. Awaiting Steve's headset test.
- What to check after the test: the "Element center for ..." lines in re2_framework_log.txt (one per element, with its
  GUI tree). If an element still drifts when made bigger, the center is wrong and the tree dump shows why.

## Build 11 test feedback (2026-10-25)
- Mod menu cut off at the bottom: 1127 x 1498 px against the 1920 x 1080 ImGui target (log warning). Stamina rows
  and below could not be reached.
- HUD followed the head, which made it hard to judge whether size and position changes were working. Steve: HUD
  elements must be fixed in the room, in this and all future game mods.
- Log: "Element center" for ui2130Gui (755, 545) and ui2150Gui (965, 545), boxes spanning the whole canvas. Tree dumps
  show 1920x1080 canvases (origin top-left, y down, anchors at 960,540) with full-screen via.gui.Material edge layers
  at the canvas edges, via.gui.Effect / EffectTexture at the center, and many via.gui.ParamSetter helpers at (0,0).
  The real health bar group sits near (91, 922)-(91, 1006); the weapon wheel near (1448, 874)-(1661, 1000).
- Also drawn every frame: ui2131Gui, ui2141Gui, ui2151Gui, ui2101Gui (companion views of the HUD panels, not tuned).

## Build 12 (commit 5efa21a, dinput8.dll sha256 c0d472b6...b380): scrolling menu, fixed HUD, better centers
- Mod menu: when the rows are taller than the ImGui target (minus 32 px), the band area scrolls with a clip rect.
  The title and footer stay put; the scroll follows the highlighted row with a 1.5-row margin; small cyan arrows at
  the right edge show more above or below. Nothing else about the menu changed. Title BUILD 12.
- Fixed HUD: in the per-element projection hook, when hud_fixed: m = eye_proj (zoom / depth_shift as before) *
  eye_view(head, eye_to_head) * translate(anchor.pos) * anchor.rot. hud_fixed defaults on; ini files older than v12
  have hud_fixed and hack_locked ignored. Build 6's lock_rotation and the "Fixed HUD direction" row are gone.
- Element center: skips via.gui.ParamSetter, Material, Effect, EffectTexture, BlurFilter; a visible piece counts as a
  point when nothing below it counts; points within 5 px of the canvas edge or 2 px of its center are dropped. Canvas
  size from the view's get_ScreenSize (fallback 1920 x 1080). The log line now includes the canvas size.
- Built first try on CI (run 40228696914). Deployed 2026-10-25, hashes verified in the game folder and in
  D:\Projects\PragmataVR\builds\build12_5efa21a\. Awaiting Steve's test.

## Build 12 test feedback (2026-10-25)
- Menu scrolling: great, nothing to change.
- Elements can now be made larger and placed much better than before (Steve's values: health 4.99x x -650, stamina
  4.99x x -650, weapons 6.08x x -250 gap -10, tutorial 4.10x x -650 y -600). They still don't look clean: "a weird
  sort of partially rendered effect".
- Room-fixed is clearly different from follow-head, but the elements still move somewhat with head position and pop
  in and out of 3D. Steve suspects game logic moving them.
- Element centers from the log: ui2130Gui (98, 964), ui2150Gui (1641, 937), ui2100Gui (90, 250), ui2140Gui
  (959, 765). Good for health and weapons.
- His keyboard Pause snapshot caught Pragmata's Archive menu: the Pause key also opens the game's menu.

## Build 13 (commit 2b66c88, dinput8.dll sha256 5e08af99...75f6): HUD panels pinned in GUI camera space, snapshot series
- Pin (HUD motion = PINNED, ini pin_hud=1, default on): in on_pre_gui_draw_element each HUD panel's
  R = inverse(gui_camera_world) * panel worldTransform is captured while it settles (first 1 s on screen, and 1 s
  after each recenter; left-eye frames only), then the panel's worldTransform is set to gui_camera_world * R_rest for
  the draw and restored afterwards. The GUI camera comes from the projection hook's camera argument (a via.Component,
  game object transform). If the camera is missing the panel is pinned to its absolute rest matrix.
- Diagnostics: "[PragmataVR] Pin <panel>: cam ... | panel rel ... rest ... | hmd ..." twice a second, 40 lines per
  panel after each recenter. Use these to see whether the GUI camera follows the HMD and how the game moves panels.
- Snapshot series action under SOUND AND TOOLS: closes the menu, waits 3 s, then 5 snapshots 1 s apart.
- Title BUILD 13.
- Built first try on CI (run 40237777681). Deployed 2026-10-25, hashes verified in the game folder and in
  D:\Projects\PragmataVR\builds\build13_2b66c88\. Awaiting Steve's test (with a Snapshot series).

## Build 13 test feedback (2026-10-25)
- HUD movement cut down "some, but not nearly enough"; still pops in and out of existence. Snapshot series worked
  (4 series, 20 pairs, all saved; the game stalls about 0.7 s per eye while each 3756x3264 PNG is written).
- Pin log: the GUI camera sits at (0,0,0) facing +Z column (identity) and every HUD panel's world matrix is identity,
  unchanged while the head moves. The game does not sway the panels, so the pin was a no-op.
- Snapshot 1792970007: the health bar is about 22% of the image width apart between eyes (the character about 8%),
  so the HUD read as very close; the weapon wheel was in the right eye only (pushed off the left eye's image); the
  health bar was cut off in the left eye. Cause: Build 12's eye_proj * eye_view * anchor applies each eye's offset from
  the head (meters) to GUI space, which is not in meters (HUD content a fraction of a unit from the camera).

## Build 14 (commit b670281, dinput8.dll sha256 6b2d3a50...ba05): room-fixed HUD as a panel at the HUD distance
- When hud_fixed: the HUD is first projected with a centered head projection (the two eyes' [0][0] and [1][1]
  averaged, no off-center terms, zoom applied), and that image is mapped onto a plane screen.distance meters in front
  of the anchor (half sizes dist / [0][0] and dist / [1][1], so angular sizes match the follow-head view), then seen
  from each eye's real pose with screen_projection (eye_proj * eye_view * B * center). Independent of GUI units.
- New VIEW row "HUD distance" (GROUP_SCREEN ScreenDistance, ini screen.distance, default 1.5 m, 0.5 to 10 m); dimmed
  when the HUD follows the head.
- Build 13 pin, its HUD motion row and pin_hud removed. Snapshot series kept.
- Logs once per eye: "[PragmataVR] Fixed HUD panel: <eye> eye proj ... | eye_to_head pos/right/fwd ... | panel ...".
- Title BUILD 14.
- Built first try on CI (run 40245188575). Deployed 2026-10-25, hashes verified in the game folder and in
  D:\Projects\PragmataVR\builds\build14_b670281\. Awaiting Steve's test.

## Build 14 test feedback (2026-10-25)
- No visible difference from Build 13: health and weapons still pop in and out and move with head position; the
  hacking circle stays fairly put; the tutorial pops in and out of 3D; "layers turning off and on".
- Log: eye_to_head (-0.032, 0, 0) / (0.032, 0, 0), no rotation; eye proj [0][0]=0.967 [1][1]=1.115 [2][0]=-/+0.0698.
- Snapshot pairs were NOT simultaneous (left saved, 0.7 s, then right captured), so the Build 13 "22%" figure was
  partly head motion. In the two still pairs (1792978650 and ...653) the hacking circle's left/right offset matched
  the world (about 90 px at quarter size) but the health bar's was about double (about 190 px): the visible health bar
  was not on the room-fixed panel.
- Cause found in REFramework's code: ui2131Gui, ui2141Gui, ui2151Gui and ui2101Gui are Screen-mode companions of the
  World-mode panels (probe: viewType=1 overlay=true detonemap=true, REFramework's conversion signature). REFramework's
  generic on_pre_gui_draw_element turns Screen views into a World sheet in front of the game camera at its UI
  distance, so each element's two halves were placed by different systems. The hacking circle has no companion.
- Autorun scripts checked: none moves these panels (transform_probe hides ui3203 and ui2160; others disabled or
  unrelated). Steve: the fix pack is reference only, do not follow it closely.

## Build 15 (commit 00a36cc, dinput8.dll sha256 92c8dea2...f61a): companion layers drawn with their elements, paired snapshots
- Companion mode WITH ELEMENT (default, ini companion_mode=0): in pre-draw, the companion's view gets its partner's
  ViewType (World), Overlay, Detonemap, Position (plus the element's x / y / gap), Scale and the partner GUI object's
  world matrix; its top-level children grow around the partner's element center by the element's Size; REFramework's
  generic Screen-to-World code is skipped for it; everything is restored after the draw. Partner settings are captured
  from the partner's own pre-draw (before tuning), valid for 0.5 s.
- REFRAMEWORK (1) = old behaviour; HIDDEN (2) = companion not drawn. VIEW toggle "Companion layers" cycles them.
- Logs "[PragmataVR] 3D panel ..." and "Companion (...)" once per mode: view type, overlay, detonemap, position,
  scale, rotation, screen size, world position and axis lengths.
- Snapshots: each eye is copied to its own texture on consecutive frames (about 11 ms apart) and both are saved after.
- Title BUILD 15.
- CI: GitHub had disabled the workflow (Steve re-enabled it, 2026-10-25); first run failed (companion_mode default
  used an enum declared later), fixed in 00a36cc, run 40260315998. Deployed; the first game-folder write was stale
  (still Build 14), the second matched. Hashes verified in the game folder and D:\Projects\PragmataVR\builds\build15_00a36cc\.

## Build 15 test feedback (2026-10-25)
- Not passable: elements very small, still moving, jumping in and out of visibility. Hacking circle fine and not
  affected by the companion setting.
- Paired snapshots (now simultaneous): WITH ELEMENT made the health bar and numbers disappear and the weapon wheel a
  tiny diamond; REFRAMEWORK showed the numbers at about double the world's eye-to-eye offset. Even the 3D panels'
  offsets did not match the HUD distance. Log: every HUD view and companion reports position 0, scale 1, identity world
  matrix, so their real placement is decided inside the game's GUI drawing where it cannot be read. The hacking circle
  follows its target in the world, which is why it behaves.
- Conclusion: stop re-placing the game's 3D HUD per eye. New direction (Steve approved): let the game draw the HUD flat
  as on a monitor, capture it, and show each element as its own room-fixed OpenXR quad layer (the mod menu's proven
  path), with per-element Size and position. Hacking circle stays as is.

## Build 16 (commit 3de7442, dinput8.dll sha256 5dfabe53...9cee): HUD capture test
- Snapshots also copy vr->uiBufferTex[0/1] (the overlay layer's UI buffer, which PureDark's fork uses for frame warp;
  read in PIXEL_SHADER_RESOURCE state on the left-eye frame) and save _ui0/_ui1 as PNG (32bpp BGRA) and DDS; the log
  records each buffer's size, format and flags, or that it is not available.
- VIEW toggle "Flat HUD test" (ini flat_test): the GUI camera projection hook returns the game's own projection, the
  four elements' companions stay Screen mode (REFramework's sheet skipped), and per-element tuning is off.
- Built first try (run 40264227912). Deployed, hashes verified. Awaiting Steve's two Snapshot series (normal, flat).
- Next: if a UI buffer holds the HUD with transparency (especially in flat mode), Build 17 copies it each frame into
  quad-layer swapchains, one per element crop, placed and sized from the menu. Otherwise find another capture route.

## Build 16 test results (2026-10-26)
- Normal HUD: health, stamina, weapons and tutorial not visible at all. Flat HUD test: all elements properly located,
  just far too large. Steve is optimistic about the flat approach.
- UI buffer: only uiBufferTex[0] exists (one buffer, reused for both eyes), 3756 x 3264, DXGI format 29
  (R8G8B8A8_UNORM_SRGB). It holds only the UI with clean transparency, premultiplied alpha (plus a few additive glow
  pixels with alpha 0). Normal mode: hacking circle, enemy bar, reticle only. Flat mode: tutorial box (left), health
  bar (bottom), weapon wheel (bottom right), hacking circle, laid out like the monitor version. Captured on the
  left-eye frame in on_frame, before PureDark's clear.
- Open question: in flat mode the engine still blends these elements into each eye image. Where that blend happens
  (the Overlay layer draw or elsewhere) decides how Build 18 removes it.

## Build 17 (commit 1d652c5, dinput8.dll sha256 35a4e5a0...457b): HUD panel, first version
- hud_panel=1 (default, VIEW "HUD mode" PANEL / 3D): the four elements (3D panels and companions) are forced to
  Screen mode for their draw (restored after) and skip REFramework's sheet and the 3D tuning. The hacking circle keeps
  its VR placement.
- Each left-eye frame pragmata_capture_ui_buffer copies uiBufferTex[0] to a capture texture; before end_frame
  pragmata_update_hud_quad copies it to its own OpenXR swapchain (UI buffer format first) and OpenXR submits
  hud_quad (premultiplied, under the menu). Placement hud_panel_placement: screen.width degrees wide at
  screen.distance, screen.yaw / screen.pitch from the HUD anchor, UI buffer aspect. A runtime layer rejection turns the
  HUD panel off.
- Menu (VIEW): HUD mode, Panel size, HUD distance, Panel left / right, Panel up / down, Engine UI blend
  (engine_overlay: DEFAULT / OFF / ON forces on_pre_overlay_layer_draw; logs the mode and allow_engine_overlays).
  Flat HUD test row removed (flat_test still read from the ini). Title BUILD 17.
- Built first try (run 40318534918). Deployed, hashes verified. Expected: the big flat copy still shows in the eye
  images. Test asked: Snapshot series in PANEL with Engine UI blend DEFAULT and OFF, and what disappears with OFF.
- Plan for Build 18: remove the four elements from the eye images (take over the UI blend or clear their regions),
  then one cropped quad per element with its own Size and position.

## Build 17 test results (2026-10-26)
- The HUD panel never showed: the runtime rejects some frames while VR starts (XR_ERROR_LAYER_INVALID, "Frame not
  begun"), and Build 17 blamed the HUD panel and turned it off for the session. The capture and quad setup worked
  (quad 3756 x 3264, format 29, 1.40 x 1.22 m at 1 m).
- Snapshots (series: panel + overlay ON; panel + ON; 3D + default; 3D + OFF): the UI buffer in PANEL mode holds the
  flat health bar with numbers, tutorial box, weapon wheel and hacking circle, identical to what each eye shows.
- REFramework's allow_engine_overlays is false, so the overlay layer draw is already skipped by default; forcing it
  on or off changed nothing. The engine writes its UI into the eye image and the UI buffer at the same time (PureDark's
  code clears the UI buffer each frame and never blends it). Element opacity in the UI buffer: tutorial 92% of
  pixels at alpha >= 250, health 57%, stamina 66%, weapon wheel mostly 160-200; too opaque to subtract back out of the
  eye image. The flat copy must be stopped at draw time.
- Steve chose option A: redirect the four elements' draws so they reach only the UI buffer.

## Build 18 (commit 88ee0d8, dinput8.dll sha256 6bcdee74...5b09): GPU trace, HUD panel rejection fix
- PragmataGpuTrace.hpp hooks ID3D12Device::CreateRenderTargetView (vtable 20) and the command list's
  OMSetRenderTargets (46), DrawInstanced (12), DrawIndexedInstanced (13), CopyTextureRegion (16) and CopyResource (17).
  Each snapshot traces the next two eye frames: every render target set with its resources (UIBUF / BACKBUF named,
  others as pointer and size / format; RTVs created before the hooks show as ?handle), draw counts per set, and copies
  into or out of the UI buffer. Log line "[PragmataVR] GPU trace: ...".
- With each snapshot the overlay layer's target fields are logged ("[PragmataVR] Overlay layer ...": main, UITarget,
  the render context's current target, and every TargetState field with its RTV resources, UI buffer marked).
- LAYER_INVALID: the HUD panel is dropped for the retry only; turned off after 120 rejections.
- Built first try (run 40328675449). Deployed, hashes verified. Test asked: look at the HUD panel in PANEL mode, take
  one Snapshot series with health, weapons and tutorial showing.

## Build 18 test results (2026-10-26)
- Most promising so far: with PANEL mode Steve saw two HUDs, one glued to his head (the flat copy the engine draws
  into each eye) and one "proper", much closer to the static HUD he wants (the room-fixed HUD panel). HUD mode 3D
  replaced both with the older behaviour.
- Snapshots crashed the game (access violation inside dinput8 about 1 s after the snapshot was saved, during the GPU
  trace, before the trace was dumped). One snapshot (1793021778) saved; it shows the glued flat copy in the eye image.
  Most likely cause: the Build 18 overlay-layer target dump reading engine fields; removed in Build 19.

## Build 19 (commit 6175b09, dinput8.dll sha256 35c28c03...99ac): Glued HUD removal test
- VIEW toggle "Glued HUD" (ini glued_hud_removed): REMOVED makes the OMSetRenderTargets hook swap every non-UI-buffer
  target in a set that also binds the engine UI buffer for a throwaway texture (same size and format, own RTV heap,
  created lazily), so that UI reaches only the UI buffer and the HUD panel. Every 10 s the log reports UI-buffer
  target sets: with other targets, redirected, alone, or with unknown targets (RTV created before the hooks).
- The overlay-layer dump is removed. Title BUILD 19.
- CI: first push failed (get_original given a pointer type), fixed in 6175b09, run 40334615038. Deploy: the first
  write of both copies was stale (Build 18 bytes). Cause found: the build19 staging folder had briefly held the Build
  18 DLL, and the transfer reused it. Always stage each build under a new folder, re-stage and hash. The second write,
  from a fresh folder, matched.

## Build 19 test results (2026-10-26)
- Glued HUD REMOVED did not remove the glued copy. Log: the UI buffer is bound as a render target on its own
  (hundreds to thousands of sets per 10 s); the few sets with another target pair it with a 3756 x 3264 format 61
  (R8_UNORM) target, a frame-generation UI mask, not the eye image. So the engine draws the UI into the UI buffer alone
  and blends the finished buffer onto the eye image in a later pass. The engine creates RTVs every frame (about 9500
  UI buffer RTVs seen), so the descriptor map works. The Build 19 trace windows saw no UI-buffer sets (trace timing),
  and snapshots no longer crashed.

## Build 20 (commit 3d8bd21, dinput8.dll sha256 9e6ed565...f3df): HUD taken at the UI buffer hand-off
- ID3D12GraphicsCommandList::ResourceBarrier (vtable 26) is hooked. When the UI buffer transitions from RENDER_TARGET
  to another state (the hand-off before the engine reads it), on the engine's own command list: UI buffer
  RENDER_TARGET -> COPY_SOURCE and capture COMMON -> COPY_DEST, CopyResource(capture, UI buffer), both back, then
  (Glued HUD REMOVED, the new default) ClearRenderTargetView on our own RTV of the UI buffer for four rectangles
  (fractions of the buffer: tutorial 0.00-0.30 x 0.27-0.46, health 0.00-0.17 x 0.68-0.79, stamina 0.36-0.64 x
  0.71-0.81, weapon wheel 0.74-1.00 x 0.60-0.86). Then the engine's own barrier.
- The capture texture is the HUD panel source (p.src); the present-time copy runs only when no hand-off was seen.
- Build 19's render target redirect is retired. The 10 s log line reports hand-offs and the erase state.
- CI: two failed pushes (a function type, then declaration order), fixed in 3d8bd21, run 40344983747. Deployed from a
  fresh folder, both hashes matched first time.

## Build 20 test results (2026-10-26)
- Steve's "most workable" series (snapshot_1793028594 to 601) was taken with HUD mode 3D, Companion layers
  REFRAMEWORK, hud_panel 0. But the ini also had flat_test=1, left on since the Build 16 test. Its menu row was removed
  later, so it could not be seen or turned off, and it overrides everything: the GUI projection hook returns the
  game's own flat projection, companions stay flat (Screen mode) and all per-element tuning is skipped.
- So the look Steve liked is the plain flat HUD, as on a monitor, drawn into each eye. The snapshots confirm it is
  head-locked: across the series the camera moves but every HUD element sits on the same pixels. It is clean (the
  UI buffer _ui0 matches the eye image), but full-screen sized, so the edges (tutorial left, weapon wheel and health
  bottom, hacking grid right) fall outside the headset view. The size and position rows did nothing in that mode.
- Next (Build 21, plan pending Steve's OK): make flat a visible HUD mode, give it working per-element size, position
  and eye gap (depth) on its own stored values, then feed the tuned flat HUD to the room-fixed panel.

## Build 21 (commit 92f2bbc, run 40352549414, dinput8.dll sha256 18f296aa...ce3f): FLAT HUD mode, INSTALLED
- hud_mode replaces flat_test and hud_panel in the ini (v13): 0 = 3D, 1 = FLAT (default), 2 = PANEL. Old flat_test /
  hud_panel lines are ignored. The HUD mode menu row cycles 3D -> FLAT -> PANEL.
- FLAT: the game's own flat projection (follows the head). For health, stamina, weapon wheel, tutorial and the hacking
  circle, each 3D panel and its Screen-mode companion get their top-level children grown around the element center
  (the 3D panel's center, shared with its companion) and moved: x right, y up (canvas pixels), gap = per-eye shift
  (left eye +gap, right eye -gap; higher = closer). Values are <element>.flat_size / flat_x / flat_y / flat_gap.
- FLAT starting values: hack 0.75 (-200, 0); health 0.60 (+320, +100); stamina 0.60 (0, +140); weapons 0.60 (-280,
  +100); tutorial 0.60 (+270, -60); gap 0. The 3D values (hack locked, health 4.99 etc.) are kept.
- Variable audit: flat_test was the only stuck switch with real effect. lock_invert was 1 but is unused (set to 0).
  The test ini written for Build 21: hud_mode 1, companion_mode 0, engine_overlay 0, glued_hud_removed 1 (PANEL only),
  hud_fixed 1 (not used by FLAT), hide_ghost 1, menu values as Steve had them.
- In the Build 20 snapshots the flat HUD sits on identical pixels in both eyes (zero pixel disparity).
- Deployed to the game folder and builds\build21_92f2bbc; DLL and ini hashes verified after the write.

## Build 21 test results (2026-10-26)
- Best so far: every element sharp, no scaling fidelity issues. Steve tuned all five in FLAT.
- Shrinking an element made it crop or vanish: Build 21 grew elements around a center found from visible pieces,
  which for health (3 pieces, x 91-104) and the tutorial (1 piece at 90, 250) sat at the left screen edge, so shrinking
  pulled the element off the view. The flat canvas spans the full eye height but is wider than the eye image (only
  about canvas x 325-1595 is in the image), so the left and right canvas edges are outside the view.
- Health (and a little the weapon wheel) bounced between a few spots when not aiming: the center was recomputed every
  16 frames from the visible pieces, which change as health segments show and hide.
- Stray panels near health and the tutorial: the frosted glass (via.gui.BlurFilter) keeps the element's original size
  and place when it is resized and moved.
- Steve marked INV on Up / down for hack, stamina, weapons, tutorial (not health) and on menu Distance.

## Build 22 (commit abb95bc, run 40360512967, dinput8.dll sha256 ed71fed0...b663): INSTALLED
- FLAT grows each element around a fixed point (FLAT_PIVOTS, canvas px): hack 1560,445; health 178,964; stamina
  960,1001; weapons 1612,877; tutorial 305,300. Both halves share it. Pivot no longer from the GUI tree in FLAT.
- Frosted glass toggle (VIEW section, default HIDDEN): BlurFilter pieces of FLAT elements are hidden for each draw.
  Found by a tree walk every 120 frames, objects held with add_ref.
- FLAT Up / down is now positive = down for all five elements (one code path, so health flipped too). v13 flat_y
  values are negated on load (ini v14). Menu Distance: Right = closer. All INV flags cleared in Steve's ini.
- Steve's tuning moved to the new centers and became the FLAT defaults: hack 0.385 (-420, 80); health 0.60 (570,
  -200); stamina 1.00 (0, -100); weapons 0.82 (-250, 60); tutorial 0.73 (390, 160); gap 50 for all.
- Test ini: hack_locked set back to 1 (3D values untouched; the lock does not apply in FLAT).

## Build 22 test results (2026-10-26)
- Frosted glass gone. Health no longer jumps. Glued (FLAT) mode works well.
- Still open: the tutorial box and weapon wheel get cut off when shrunk (worse the smaller they are). Snapshot
  1793037858: a hard vertical cut on the left side of both, at the same place in the content in both eyes, so the clip
  moves with the element (GUI side, not the eye image edge). The weapon wheel also shows a soft radial fade on the
  right. Leading suspect: GUI masks (via.gui.MaskType Mask / MaskTop / MaskTopMost, MaskMode Keep / Default / Reverse /
  Disable / ApplyToParent in Enums_Internal.hpp) whose mask area does not follow the resize.
- Corrected eye mapping (left eye thumbnail 1400 px wide, Build 22 values): thumbnail x ~= canvas x - 509, y ~= canvas y.
  The flat canvas is not centered in each eye (asymmetric eye projection); the left eye shows about canvas x 509-1909.
- NOTE FOR LATER (Steve, 2026-10-26): the large tutorial window ("Hacking Enemies" with video, A = Close) is ui2201Gui,
  which sits in the tutorial group, so FLAT shrinks and moves it with the tutorial box values (now too small). Fix later
  by taking ui2201Gui out of the FLAT tutorial group (or giving it its own element). Steve asked to leave it for now.

## Build 23 (commit 584633f, run 40376234261, dinput8.dll sha256 e4815379...4826): mask test, INSTALLED
- New VIEW row "Element masks" (NORMAL / OFF, ini masks_off, FLAT only). OFF sets MaskMode 3 (Disable) on every piece
  of the five HUD elements (both halves) that has set_MaskMode, for each draw, restored after.
- Log: "Masks in <view>: ..." once per view, listing pieces whose MaskType or MaskMode is not 0 (type, visibility,
  canvas position, local position, scale). Pieces held with add_ref, refreshed every 120 frames.
- Steve's ini unchanged (masks_off missing = NORMAL).
- NEXT: Steve compares NORMAL and OFF on the shrunk tutorial box and weapon wheel. If OFF fixes it, make the fix
  narrow using the mask log; then anchoring.

## Build 23 test results (2026-10-26)
- Element masks OFF did not fix the tutorial box / weapon wheel cutoff and added noise around the stamina bar.
- Mask log: only via.gui.Panel pieces have MaskMode, all 0 (Keep); none has get_MaskType. So GUI masks are not the
  cause. The mask test is a dead end (remove the row in the next build).
- Snapshot 1793040114 (masks NORMAL): the tutorial box is drawn whole but its title reads "tacking": the clip cuts box
  and text along the same vertical line, which moves with the element.
- Next suspect: the two halves of these elements are drawn by different view types. The 3D panel (World view, flat
  projection) and the companion (Screen view) do not use exactly the same coordinate space (the World trees carry a
  0.95 x scale, and a World view may clip to its own region or draw through a render target), so the same resize
  lands differently or gets clipped. PANEL mode drew both halves as Screen views and looked right.

## Build 24 (commit ba8b4da, run 40380980840, dinput8.dll sha256 302430b0...bed5): INSTALLED
- FLAT 3D panels row (VIEW, ini flat_screen, default SCREEN): in FLAT the 3D panels of health, stamina, weapon wheel
  and tutorial are switched to Screen views for each draw (same restore as PANEL mode) and skip REFramework's sheet, so
  both halves of each element share the Screen coordinate space. WORLD = Builds 21-23 behaviour. Hacking circle unchanged.
- Log line "FLAT HUD: <view> ... view type X (was Y), drawn as Screen/World view, render target <ptr|none|(no method)>"
  once per view (again after toggling), to see whether an element draws into its own render target.
- Element masks row removed (masks_off ignored).

## Build 24 test results (2026-10-26)
- FLAT 3D panels SCREEN did not fix the cutoff itself, but Screen views map the canvas onto a smaller area of the eye
  (16:9 canvas fitted to the eye image width, so roughly buffer x = 1.956 * canvas x, y = 575 + 1.956 * canvas y on the
  3756 x 3264 UI buffer; to be confirmed), so Steve scaled the elements up and they no longer hit the cutoff.
- No HUD GUI draws into its own render target (log: render target none for all).
- Steve is happy with the glued (FLAT) HUD and wants to move on to anchored. His values (ini at 16:06): hack 0.3423
  (-480, 140), health 0.7592 (450, 100), stamina 0.999 (0, 100), weapons 0.7896 (-100, 200), tutorial 0.8539 (400,
  160), gap 80 for all, flat_screen 1, hack_locked 0.
- Steve's requests: developer settings in a collapsible developer group; each HUD element in its own collapsible
  group with a Lock like the hacking circle. Plan for Build 25 sent to Steve, waiting for his OK.

## Build 25 (commit 74b5275, run 40394911865, dinput8.dll sha256 d11255d6...62ef): ANCHORED + menu rework, INSTALLED
- HUD mode is 3D / FLAT / ANCHORED (ANCHORED replaces PANEL, hud_mode 2). ANCHORED = FLAT drawing (flat_test on,
  3D panels as Screen views, FLAT values) plus hud_panel: the UI buffer is copied at the hand-off and the element
  areas are cleared from it (g_erase, Glued HUD REMOVED). Only health, stamina, weapon wheel and tutorial are anchored;
  the hacking circle and enemy markers stay in the eyes. No eye gap for the anchored elements.
- Areas: FLAT_BOXES (canvas, game layout, with margin) moved by each element's FLAT size around FLAT_PIVOTS and FLAT
  position, mapped to the UI buffer by fitting the 16:9 canvas to the buffer width, centered vertically
  (anchored_boxes_px). Recomputed every frame; logged as "ANCHORED areas in the W x H UI buffer: ..." when they change.
- The quad image (comp, own RTV) is cleared to transparent and gets only the areas copied in (CopyTextureRegion), then
  cyan 6 px outlines when Show element boxes is on, then CopyResource to the swapchain image.
- Panel placement unchanged (hud_panel_placement: screen.width degrees across the whole buffer at screen.distance,
  screen.yaw / pitch). Test ini: width 92 (about the eye image's full width, so elements start where they sit in FLAT),
  yaw 0, pitch 0, distance 1.5.
- Menu: GAME HUD sections collapse (A on a header; tag SHOW + / HIDE -; HudTune::collapsed bits, ini "collapsed",
  DEVELOPER collapsed by default). Collapsible headers are selectable and get the row highlight; footer "A = show or
  hide this section". VIEW: HUD mode, Recenter, HUD distance, Panel size, Panel left / right, Panel up / down. Each
  element section: Lock, Size, Left / right, Up / down, Eye gap, Reset. DEVELOPER: Show element boxes, Glued HUD, FLAT
  3D panels, Frosted glass, Ghost layer, HUD position, Companion layers, Size grows from, Engine UI blend.
- Locks per element (<element>.locked, default 1); a locked element's values cannot change in any mode.
- Test ini: hud_mode 2, all locked, collapsed 2, show_boxes 1, Steve's FLAT values unchanged.

## Build 25 test results (2026-10-26)
- ANCHORED did not anchor: the four elements stayed glued in the eyes. Steve saw the cyan boxes on the room-fixed
  panel (so the quad works), but no HUD in them.
- Cause (from the log): the engine's UI buffer is not one fixed texture any more. The GPU trace prints a different UI
  buffer address at every snapshot (19e5230fb0, 19e5606d90, 19e522d950, ...; only the first, before gameplay, was the
  old 3effb3ec0). The mod picks the address up once per frame at present time (uiBufferTex[0]), so the capture and the
  erase watch a texture the HUD was not drawn into this frame: the panel gets an empty image and nothing is removed
  from the eyes. The snapshot UI buffer images (_ui0.png) have been completely empty since Build 23 for the same reason.
- Also found: Steve's ini had engine_overlay=1 (forced off) and glued_hud_removed was off at load; both are DEVELOPER
  settings he changed while testing. engine_overlay 0 and 1 behave the same with allow_engine_overlays false.
- One xrEndFrame XR_ERROR_LAYER_INVALID right at startup (before the quad existed); the quad then showed.
- Plan for Build 26 (waiting for Steve's OK): follow the UI buffer address as the engine hands it out (update it in
  the overlay layer hook, keep a short list of recent UI buffers, an RTV per buffer for the erase), log how many
  different buffers are used and whether the hook runs before the hand-off, and save the panel's capture image with
  each snapshot (_cap.png) so the next test shows exactly what the panel received.

## Build 26 (commit 86c3be4, run 40400211092, dinput8.dll sha256 fbe86deb...5a8a): rotating UI buffer, INSTALLED
- VR::on_pre_overlay_layer_draw reports every UI buffer the engine hands out (pragmatavr::g_note_ui_buffer, a function
  pointer set by D3D12Component, calls pragmata_trace::note_ui_buffer). The last 8 are remembered, each with its own RTV
  slot (heap of 8, made on first hand-off). The ResourceBarrier hook treats a RENDER_TARGET -> other transition of any
  remembered buffer as the hand-off; capture only when the buffer matches the capture texture's size and format.
- The present-time g_ui_buffer = uiBufferTex[0] and update_ui_rtv calls are gone.
- 10 s log line now also gives hand-offs of the last-reported buffer vs an older one, hand-offs not captured, and how
  often the overlay hook reported a buffer (and how many were new).
- Snapshots: _ui0.png = the buffer reported last, _cap.png = what the ANCHORED panel received. DDS files dropped.
- Test ini: Steve's current file with engine_overlay 0, glued_hud_removed 1, hud_mode 2, show_boxes 1.

## Build 26 test (2026-10-27): crash at startup
- Crash to desktop at the Capcom logo (c0000005). Stack: dinput8.dll (our hand-off code) -> D3D12Core -> NVIDIA driver,
  on a game render thread. Booted in ANCHORED, so the hand-off hook was active from the first frame.
- Likely cause: Build 26 remembers UI buffer addresses and keeps one RTV per address. While the game starts up, the
  engine creates and frees textures; an address can be reused by a new texture, and the cached RTV then still points
  at the freed one (or an RTV is made for a texture of another kind). The clear through that RTV crashes in the driver.
- Workaround applied: hud_mode set to 1 (FLAT) in Steve's ini (verified). The hand-off code is inactive outside ANCHORED.
- Fix proposed for Build 27 (waiting for Steve's OK): make a fresh RTV at every hand-off instead of caching, and only
  capture or erase when the texture at the hand-off really is an in-game UI buffer (2D, format 29, render target,
  same size as the capture).

## Build 27 (commit cfedd2b, run 40497752832, dinput8.dll sha256 17fe9901...059e): startup crash fix, INSTALLED
- Hand-off: a remembered UI buffer address only marks a candidate. Capture and erase happen only when the texture being
  transitioned is a 2D render target with one mip and the capture's exact size and format; a fresh typed RTV is written
  for it each time into a 16-slot ring (no per-address RTV cache).
- The overlay hook records the in-game UI buffer size and format (largest 2D render target reported) while the
  texture is alive; the capture texture and the ANCHORED areas use that. Nothing reads vr->uiBufferTex[0] at present
  time any more in the ANCHORED path (the present-time fallback copy is gone). A replaced capture texture is kept alive.
- Steve's ini stays on hud_mode 1 (FLAT); he switches to ANCHORED in the menu after the game is running.

## Build 27 test results (2026-10-27)
- No crash. Hand-offs are now caught every frame (about 1500 per 10 s, captured, a new UI buffer almost every frame:
  about 750 new per 10 s). The panel capture (_cap.png) holds the clean HUD: tutorial, health, stamina, weapon wheel.
- The eye images no longer show tutorial, health or stamina in ANCHORED (left and right, all snapshots). The weapon
  wheel's top is left behind in the eyes: its box is too small (the wheel sits at about buffer x 2361-2710, y 2160-2590;
  the box was 2475-3433 x 2393-2980).
- Steve still reports the HUD "did not anchor". The log shows the panel quad created and shown (3.11 x 2.70 m at 1.5 m).
  Open question to Steve: what exactly did he see on the panel (elements fixed in the room, empty boxes, or nothing)?
- The boxes are cleared whatever is in them: snapshot 1793102111 shows the pause menu (System) with holes punched out
  where the boxes are (that is the "mask clipping other HUD" Steve saw). Fix: only use an element's box while that
  element is actually being drawn.
- Steve wants the leftover developer settings removed so nothing conflicts with ANCHORED.

## Build 28 (commit 5752f01, run 40503445137, dinput8.dll sha256 90fb9f42...2464): INSTALLED
- Steve (Build 27): the panel showed empty cyan boxes, and the glued weapon wheel he saw was the part outside its box,
  drawn without eye gap (ANCHORED uses none), so it looked double.
- Capture only on the first hand-off after the overlay hook hands the buffer out (note_ui_buffer arms it, the first
  RENDER_TARGET -> other transition disarms it); later passes may see the buffer wiped, which is the likely reason the
  panel was empty. Erase still runs on every pass. Log adds "copied to the panel" per 10 s.
- ANCHORED boxes only for elements drawn in the last 4 frames (g_group_drawn_frame, set in the FLAT block), so the
  pause menu and other windows are not cut (snapshot 1793102111 showed holes in the System menu).
- Weapon wheel box (canvas) 1180,500 - 1920,1080.
- Snapshot adds _panel.png (the panel image, comp). _ui1 no longer saved.
- Developer cleanup: 3D HUD mode retired (hud_mode 0 loads as FLAT; HUD mode toggles FLAT / ANCHORED). Rows removed:
  Glued HUD, FLAT 3D panels, Frosted glass, Ghost layer, HUD position, Companion layers, Size grows from, Engine UI
  blend. apply_hud_mode fixes hud_fixed 1, glued_hud_removed 1, flat_screen 1, hide_blur 1, hide_ghost 1,
  engine_overlay 0. DEVELOPER holds only Show element boxes.
- CI: first push failed on declaration order (g_captures_window), fixed in 5752f01.
- Steve's ini set to hud_mode 1 (FLAT) and show_boxes 1 for the test (he had left it in ANCHORED).

## Build 28 test results (2026-10-27)
- First real ANCHORED result: Steve saw the HUD anchored in the room, but flashing on and off. Eye images are clean
  (all four elements removed in every snapshot, the hacking circle and enemy marker stay in the eyes; the weapon wheel
  leftover is gone).
- Flashing cause: the panel's capture is sometimes a wiped buffer. All five Build 28 snapshots have an empty _cap.png
  and _panel.png, while all five Build 27 snapshots (copy on every pass) had a full _cap.png. So which hand-off of the
  frame holds the HUD is not fixed (first pass, last pass and the frame parity all vary); "first pass after hand-out"
  picks a wiped one part of the time. Log: about 780 buffers handed out per 10 s, 400 to 830 copies per 10 s.
- Plan for Build 29 (waiting for Steve's OK): decide by content instead of order. Count the draws made into each UI
  buffer (OMSetRenderTargets binding a remembered UI buffer, then DrawInstanced / DrawIndexedInstanced on that
  command list) and copy to the panel only at a hand-off that had draws since the previous one; a wiped pass has none.
  The panel keeps the last good copy. Element boxes stay active for 10 frames after the element last drew (was 4).

## Build 29 (commit 9a466b5, run 40513485724, dinput8.dll sha256 112500e4...8b00): INSTALLED
- Panel copy by content: OMSetRenderTargets binding a remembered UI buffer (in-game size, via the RTV map) marks the
  command list (thread_local); DrawInstanced / DrawIndexedInstanced on it add to that buffer's draw count. At a
  hand-off the count is taken and reset; the panel copy happens only if it was above 0. If no hand-off with draws has
  been seen for 1 s, every pass is copied (Build 27 behaviour) and logged as fallback. The Build 28 arming is unused.
- 10 s log adds "with draws" and "by the every-pass fallback".
- ANCHORED boxes stay active 10 frames after the element last drew (was 4).
- Steve's ini set back to hud_mode 1 (FLAT) for startup (he had left it in ANCHORED); show_boxes 0 as he left it.

## Build 29 test results (2026-10-27) and session close
- ANCHORED worse than Build 28: elements removed from the eyes, panel showed nothing; a small un-anchored sliver in
  the lower left of each eye. FLAT still fine.
- Log: 0 hand-offs with draws while 600-2300 UI-buffer render target sets per 10 s were seen, so the draw hooks do not
  see the UI draws; the every-pass fallback copied every hand-off (Build 27 behaviour, empty panel). This run the
  overlay hook reported the same UI buffer address all the time (0 new), unlike the pool seen in Builds 25-28.
- Box log alternates between all four boxes and none (elements not drawn for a while, e.g. menus).
- Steve closed this session with FLAT considered solved. ANCHORED continues in a fresh session from
  claude/PragmataVR_ANCHORED_HANDOFF.md.
