# Pragmata VR: Mod Menu (FROZEN as of Build 10, 2026-10-25)

Steve tested Build 10 (commit 29dee3e, dinput8.dll sha256 522aa7c6...7188) and signed the mod menu off as complete.

## The rule

- **How the menu works and how it looks are frozen.** No changes to opening and closing, navigation, edit mode, the INV
  boxes, sounds, placement, rendering, colors, fonts, spacing, layout style or footer.
- **New entries are expected** as the rest of the mod is built (new settings for the HUD, cutscenes, comfort, and so on).
  Add them as new rows or new sections using the existing row kinds and the existing drawing code only. Column
  widths, panel size and the help line all adjust automatically.
- If a new feature seems to need a new kind of control (a slider, text entry, a sub-page), stop and ask Steve first.

## How it works (do not change)

**Opening and placement**
- Click both thumbsticks, or press F1, to open or close.
- It opens about 2.5 m in front of where you face (yaw only), 5 degrees down, and stays fixed in the room.
- Opening while facing more than about 45 degrees away from the HUD also recenters the HUD.
- While the menu is open, and for 400 ms after it closes, the game sees an idle pad (XInputGetState hook).

**Navigation (D-pad or left stick)**
- Up/Down moves through the rows of one column, through both bands, and wraps around.
- Left/Right moves from a value row onto its INV box, then to the other column (the nearest row in the same band).
  Coming in from the right lands on the INV box.
- D-pad never changes values while navigating.

**A, B and edit mode**
- **A** on a value row enters edit mode: arrows appear around the value, the value turns cyan, the footer says
  EDITING and shows the edit chips. Left/Right change the value, RB held gives bigger steps, and A or B ends editing.
  Up/Down buzz while editing.
- **A** on a highlighted INV box flips which way Left/Right moves that value. This is the only way to flip it.
- **A** on a toggle flips it; **A** on an action row runs it.
- **B** ends editing; when not editing, it closes the menu.
- Keyboard equivalents: arrows, Shift (big steps), Enter (A), Backspace (B), F1. Pause takes a snapshot of both eyes.

**Sounds**
- 1400 Hz for 30 ms on a normal press; 220 Hz for 160 ms at a limit or when blocked.
- The tones are generated as WAV data and played with PlaySound (not Beep).
- Volume is set by the Click volume setting (`menu.click_volume`, default 0.5). Reset menu placement does not
  change the volume.

**Scrolling (Build 12)**
- When the rows are taller than the ImGui target, the band area scrolls; the title and footer stay put. The scroll
  follows the highlighted row as you navigate (D-pad as usual), and small cyan arrows on the right edge show more
  above or below. Added at Steve's request when Build 11's rows no longer fit.

**Rendering**
- The menu is drawn on ImGui's foreground draw list into REFramework's IMGUI render target (VR::on_frame).
- Under OpenXR, `pragmata_update_menu_quad` (D3D12Component.cpp, called right before end_frame) copies the menu
  rectangle into its own R8G8B8A8_UNORM_SRGB swapchain. `OpenXR::end_frame` then submits it as an
  XrCompositionLayerQuad in stage space, so the headset draws it fixed in the room with true perspective.
- Size: body text is 30 px, shown 0.7 degrees tall times the Text size setting (`menu.scale`), at any distance.
- Fallback: OpenVR, or a runtime that rejects the layer, uses the old paste-into-each-eye path.

**Look**
- Dark translucent panel with a vertical gradient, a thin cyan border and corner brackets.
- Title "PRAGMATA VR" (white) plus "MOD MENU" (cyan), letter-spaced, with BUILD n on the right.
- Two bands with white letter-spaced titles: MOD MENU SETTINGS (tag THIS MENU) on top, GAME HUD SETTINGS
  (tag IN-GAME HUD) below.
- Each band has two columns of sections. Section headers have a cyan square and letter-spaced cyan capitals, an
  optional grey tag on the right, and a faint underline.
- Rows: label on the left, bold value right-aligned, then an INV box for value rows. Action rows have a cyan chevron.
- Footer: help line for the highlighted item, controller chips, keyboard line.
- Fonts: Barlow Semi Condensed Medium and SemiBold (SIL OFL 1.1), embedded in the DLL.
- Palette (`pragmata_menu_style` in VR.cpp): accent 88,226,232; text 222,234,238; bright 255,255,255;
  dim 128,150,160; off 76,90,98; amber 242,184,82; panel 12,24,32 down to 4,9,14 at alpha 238.
- Approved previews: `menu_b10_inv.png` and `menu_b10_edit_crop.png` in `D:\Projects\PragmataVR\context`.

## Current layout (Build 17)

**MOD MENU SETTINGS** (unchanged)
- Left, PLACEMENT (tag FIXED WHERE IT OPENS): Distance, Text size, Up / down, Reset menu placement.
- Right, SOUND AND TOOLS: Click volume, Take snapshot, Snapshot series (Build 13: closes the menu, 3 s, then 5
  snapshots 1 s apart), Close menu.

**GAME HUD SETTINGS** (reworked in Build 11; the HUD SCREEN section is gone; Fixed HUD direction removed in Build 12)
- Left, VIEW: HUD position (FIXED IN ROOM by default), Recenter HUD and menu, Companion layers (WITH ELEMENT / REFRAMEWORK /
  HIDDEN, Build 15), HUD mode (PANEL / 3D, Build 17), Panel size (degrees), HUD distance (meters, default 1.5;
  Build 14, dimmed when the HUD follows the head), Ghost layer, Size grows from (ELEMENT CENTER or PANEL ORIGIN,
  toggle). The Build 13 HUD motion row was removed in Build 14. Build 17 also adds Panel left / right, Panel up / down
  and Engine UI blend (DEFAULT / OFF / ON, a test).
- Left, HEALTH and STAMINA; right, HACKING CIRCLE (tag YOUR TUNED VALUES), WEAPON WHEEL and TUTORIAL BOX. Each has
  Size, Left / right, Up / down, Eye gap, Reset to defaults. The hacking circle also has Lock (on by default).
- Ranges: Size 0.20x to 8.00x, Left / right and Up / down -4000 to +4000.
- Build 21: HUD mode cycles 3D / FLAT / PANEL (default FLAT). The element rows show and edit the values of the current
  mode (FLAT has its own set; INV flags are shared). In FLAT the hacking circle Lock is dimmed and does not apply, and
  HUD position, the panel rows, Glued HUD, Companion layers and Size grows from are dimmed. In PANEL the health,
  stamina, weapon wheel and tutorial rows are dimmed (drawn untuned). The hidden flat test row is gone for good.
- Build 22: Frosted glass toggle in VIEW (HIDDEN / SHOWN, FLAT only). FLAT Up / down: Right moves the element down.
  Menu Distance: Right brings the menu closer. Steve wants the INV boxes removed eventually; fix directions in code
  when he marks one, and clear the flag.
- Build 23: Element masks test toggle (removed in Build 24).
- Build 24: FLAT 3D panels toggle in VIEW (SCREEN / WORLD, FLAT only).
- Build 25 (Steve asked for it, new control approved): GAME HUD sections collapse. A on a section header shows or
  hides its rows (header tag SHOW + / HIDE -, saved in the ini as "collapsed"). Collapsible headers are selectable and
  use the normal row highlight; the footer reads "A = show or hide this section". MenuRow::section marks the rows of a
  section; HudTuning::rebuild_nav skips hidden rows (called at startup, on menu open and on collapse); VR::on_frame
  skips hidden rows in measuring and drawing. Layout: left VIEW, HEALTH, STAMINA, DEVELOPER (collapsed by default);
  right HACKING CIRCLE, WEAPON WHEEL, TUTORIAL BOX. Every element has a Lock row.
- Build 28: HUD mode is FLAT / ANCHORED (3D retired). DEVELOPER holds only Show element boxes; the other developer rows
  were removed and their values fixed in HudTune::apply_hud_mode.

The GAME HUD SETTINGS rows are expected to change as the in-game HUD is reworked. Rows may be removed, renamed or
added freely; the way the menu works and looks may not change.

## How to add an entry

Code lives in `src/mods/vr/PragmataHud.hpp` (data, rows, input) and `src/mods/VR.cpp` (`pragmata_row_view` and
`VR::on_frame`, drawing).

1. **Store it.** Add the field to `HudTune` with its default value.
   - Write it in `to_text`, with a `#` comment line for the ini.
   - Read it in `maybe_reload`, clamped to its range.
   - For a block of related values, follow the `screen` / `menu` pattern: a pseudo-group id (like GROUP_SCREEN 100,
     GROUP_MENU 101), a field enum, and KEYS / MIN / MAX / STEP / STEP_BIG arrays, plus an `*_invert` array.
   - HUD elements are groups (`Group` enum, GROUP_KEYS / GROUP_TITLES); the menu block for one is `add_element(g)`.
2. **Add the row.** Call `add(...)` in `HudTuning::build_rows`.
   - Pick the band: 0 = mod menu settings, 1 = game HUD settings.
   - Pick the column: 0 = left, 1 = right.
   - Put it under an existing header, or start a new section with a `MenuRow::Kind::Header` row (label in
     capitals, optional tag).
   - Write a one-line hint: "A = edit this value" for values, or "A = ..." describing what a toggle or action does.
   - Navigation positions are worked out from the row list automatically.
3. **Values (Kind::Value).**
   - Format the text in a `format_*` helper.
   - Make it adjustable in the edit branch of `handle_key` (the code after `if ((vk != VK_LEFT && vk != VK_RIGHT) ...`),
     honoring its invert flag, clamping, calling `commit(t)` when it changes, and `play_click(changed)`.
   - Handle its INV flip in the `VK_RETURN` / `Kind::Value` branch.
   - Show the value in `pragmata_row_view`.
   - If the value text can be wider than "FIXED IN ROOM", add a sample to the `value_w` list in `VR::on_frame`.
4. **Toggles and actions.**
   - Add a `MenuAction` enum value and handle it in the `VK_RETURN` Toggle or Action switch in `handle_key` (commit,
     log, `play_click(true)`).
   - For a toggle, add its value text (capitals, for example ON / OFF or a short state name) to `pragmata_row_view`,
     using ACCENT for a normal state and AMBER for a caution state.
5. **Dimming.** Set `v.dim` in `pragmata_row_view` when a row does not apply in the current mode, and use a header
   tag to say when it applies.
6. **Do not touch** `pragmata_menu_style`, the metrics block at the top of `VR::on_frame`, the chips and footer, the
   navigation and edit code, `play_click`, or the quad layer code.
7. Bump the "BUILD n" label in `VR::on_frame` (three places: the title draw, its width measurement and the right-aligned
   tag) when you ship a new build.

## Files

- `src/mods/vr/PragmataHud.hpp`: HudTune, rows, navigation, input, sounds, ini, quad placement.
- `src/mods/VR.cpp`: `pragmata_menu_style`, `pragmata_row_view`, and `VR::on_frame` (the drawing).
- `src/mods/vr/D3D12Component.cpp`: `pragmata_update_menu_quad` and its swapchain; the OpenVR fallback
  `pragmata_composite_menu`.
- `src/mods/vr/runtimes/OpenXR.hpp/.cpp`: `menu_quad` state and its quad layer in `end_frame`.
- `src/mods/vr/PragmataMenuFont.hpp` and `PragmataMenuFont_OFL.txt`: embedded fonts and license.
- `src/REFramework.cpp`: loads the menu fonts in `init_fonts` (PRAGMATA builds only).
- Settings: `E:\SteamLibrary\steamapps\common\PRAGMATA\reframework\data\pragmatavr_hud.ini`.
