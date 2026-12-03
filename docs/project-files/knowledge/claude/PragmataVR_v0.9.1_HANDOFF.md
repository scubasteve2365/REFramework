# Pragmata VR handoff: v0.9.1 released (2026-10-30)

Read this first in a new session. It replaces the older handoff docs for current state (they are history).

## Where things stand

- **v0.9.1 is the public pre-release** on github.com/scubasteve2365/Pragmata-VR (Releases). v0.9.0 is superseded:
  it showed only slivers of the HUD on fresh installs (see "v0.9.1 fix" below).
- Steve tested a true fresh install of v0.9.1 (game folder cleared, Steam verify, zip from the release page): all good.
- Tested on Meta Quest 3 (Virtual Desktop, VDXR) and Pimax Dream Air (SteamVR), RTX 5090, game 1.3.0.0, through the
  opening, tutorial and hub (Cradle, tram to the Solar Power Plant).
- Steve now plays his own playthrough on the Pimax. Bug reports from users may come in as GitHub issues.

## Repositories

| Repo | Branch | Holds |
|---|---|---|
| github.com/scubasteve2365/REFramework | `pragmatavr` | Mod source (fork of PureDark's REFramework). CI "PragmataVR build" builds `dinput8.dll` on every push to `pragmatavr` and publishes it to branch `pragmatavr-builds` (`dinput8.dll`, `BUILD.txt`). |
| github.com/scubasteve2365/Pragmata-VR | `main` | README, docs/images, dist files (.bat, README.txt, licenses), releases. |

- v0.9.1 source commit: `287ede8` (REFramework, pragmatavr). v0.9.0 was `831dbf4`.
- Leftover branch `pragmatavr-b55-wip` on the fork can be deleted by Steve (the session could not delete it).
- **Commit author from now on: `scubasteve2365 <78222572+scubasteve2365@users.noreply.github.com>`** (Steve's GitHub
  noreply address, never his Gmail), with the `Co-Authored-By: Claude ...` trailer. Set `git config user.name/email`
  in both clones at session start. Earlier commits are authored "Claude"; do not rewrite history (tags and release
  notes reference commit IDs).
- Builds only start from `pragmatavr`. To park unreviewed work (stop hook wants it pushed), push a `*-wip` branch and
  fast-forward `pragmatavr` once Steve says go.

## Session limits found

- Cloud sessions cannot create GitHub releases or push tags (HTTP 403 "not permitted for this session type"). Do
  releases through Claude in Chrome: open `/releases/new`, set tag (Select tag, type it, Create new tag, Create),
  title, notes (form_input), tick Pre-release. The Chrome bridge cannot upload files over 10 MB, so Steve drags the
  zip in and clicks Publish. A Claude Code session on Steve's PC with `gh` logged in would avoid this.
- Repo settings (description, topics) cannot be changed from the cloud session either.
- No shell on Steve's PC in this session type: use stage / commit / list tools; Steve runs .bat files himself.

## Build, deploy, release routine

1. Talk through the plan with Steve before each build; he says "go".
2. Push to `pragmatavr`, watch the run (`gh run watch <id> -R scubasteve2365/REFramework`), about 15 minutes.
3. `git fetch --depth 1 origin +pragmatavr-builds:refs/remotes/origin/pragmatavr-builds`, `git show
   origin/pragmatavr-builds:dinput8.dll > ...`, check the menu label string in the DLL.
4. SendUserFile the DLL, commit it by fileUuid to `E:\SteamLibrary\steamapps\common\PRAGMATA\dinput8.dll` and
   `D:\Projects\PragmataVR\builds\<name>\dinput8.dll`, re-stage both and compare SHA-256. Warn about Defender.
5. Release zip root (extract into the game folder): `dinput8.dll`, `openxr_loader.dll` (sha `6059add4...0259ffc`, the
   loader from PureDark's pack), `PDAFWPlugin.dll` (beta.6, sha `643281...e259`), `PragmataVR_install.bat`,
   `PragmataVR_uninstall.bat`, `PragmataVR_collect_logs.bat`, `PragmataVR_README.txt`, folder `PragmataVR_licenses`
   (dist/licenses plus THIRD-PARTY-NOTICES.txt with `licenses/` stripped from paths, and PragmataVR_LICENSE.txt). Save
   to `D:\Projects\PragmataVR\release\<version>\` with release notes. v0.9.1 zip sha `2a2b796b...ea1c`.
6. Menu label lives in two places in `VR.cpp` (search for the current `"v0.9.1"`).

## Architecture as of v0.9.1 (what changed today)

- **Per-element HUD quads (Build 56).** Panel elements (health, stamina, weapon wheel, tutorial, item pickups,
  objective) are drawn by the game at full size (`k = 1` for anchored elements in the FLAT path of
  `VR::on_pre_gui_draw_element`), moved to a capture spot in the UI buffer (`fixed_capture_shift`), cut out and
  erased from the eyes, and each shown on its own OpenXR quad (`OpenXR::hud_elements`, submitted in
  `OpenXR::end_frame`). Size, Left / right, Up / down place and size the quad on the panel plane
  (`AnchoredBox::dcx/dcy/dw/dh` from `anchored_boxes_px`). This removed all clipping from the game's own fixed-size
  windows (objective, item pickups, tutorial show their content through via.gui.Material windows that are measured
  from the drawn result, so shrinking inside the game always cut them).
- **Both HUD modes use the quads.** Fixed: stage space at the HUD anchor. Follows Head: view space
  (`HudTune::head_locked`, `hud_panel` is always 1). Both modes share the same element values (`flat_groups`). Eye gap
  only applies to the hacking circle.
- **Capture spots in the UI buffer** (corners are outside the lens view): tutorial top left, weapon wheel top right,
  health bottom left, stamina bottom right, item pickups top edge right of the tutorial, objective bottom edge right of
  health. Areas (`FLAT_BOXES`, canvas px, 1920 x 1080): weapon wheel 1400,640-1850,1080 (around pivot 1612,877),
  item pickups 1100,0-1940,600, objective 480,0-1440,360, health 0,900-400,1080.
- **Native in menus** (Build 55, Advanced, on): `is_fullscreen_menu()` = ui51xx menus plus start-up splash
  `ui1210Gui` and RE Engine logo `ui0430_01Gui`; rendering switches to NATIVE while one drew in the last second.
- **Low health edges** (Build 57, Advanced, hidden): `ui2030Gui` not drawn (PragmataFixes draw callback).
- **INV boxes removed** (v0.9.0): not drawn or navigable; stored `.invert` flags read as off.
- **v0.9.1 fix:** `Graphics::on_config_load` forces `Graphics_UltrawideFix`, `UltrawideConstrainUI`,
  `UltrawideConstrainChildUI` and `UltrawideFixVerticalFOV_V2` on under PRAGMATA. A fresh `re2_fw_config.txt` has the
  last three off, and the capture areas assume the 16:9 canvas fitted into the eye image.
- **Diagnostics kept:** snapshots log every GUI drawn during the snapshot ("Snapshot GUIs drawn:"); one-time layout
  dumps of ui2110 / ui2120 / ui2100 ("Layout dump"); screen probe is off by default (ini only).

## v0.9.1 defaults (Steve's Quest 3 tuning; all elements locked)

| Element | Size | Left / right | Up / down |
|---|---|---|---|
| Health | 0.6749 | 450 | -70 |
| Stamina | 0.9236 | 0 | -90 |
| Weapon wheel | 0.6490 | -330 | 20 |
| Tutorial box | 0.5769 | 320 | 40 |
| Item pickups | 0.5066 | -330 | 190 |
| Objective | 0.5480 | 0 | 120 |
| Hacking circle (headset projection) | 0.7903 | -270 | 150 |

HUD panel 100 deg at 2.5 m; enemy health bars 0 / -85, damage numbers 25 / -100; menu click volume 10%.
Steve's own profiles are in `E:\...\PRAGMATA\reframework\data\pragmatavr_hud_<runtime>_<WxH>.ini`; he backed them
up before the fresh install.

## Next tasks (in rough order)

1. **Subtitles as a panel element (not critical, Steve asked for it next).** `ui2010Gui` subtitles are still drawn on
   REFramework's world sheet in the eye images, so AFW warps them and they wobble when the camera moves. Plan: add
   `GroupSubtitles` exactly like Build 53's objective (group_for ui2010Gui, companion if any, own HUD section with
   Lock / Size / Left / right / Up / down / Reset, FLAT_PIVOTS / FLAT_BOXES, section bit, defaults). Then they are cut
   out and shown on their own quad like the rest, steady in both modes. First get one snapshot with a subtitle on
   screen (two lines if possible) and measure its native area. Capture spot: probably just above the objective at
   the bottom middle of the UI buffer (everything else on the edges is taken); that strip is about 30 degrees or more
   below the view centre, so world markers rarely land there. Check REFramework's existing ui2010 handling in
   `VR.cpp` (the RE9 AFW eye-position fix for `Gui_ui2010`) does not fight it.
2. **Item pickups hub detection.** Build 56 tried to use a smaller capture area away from the hub, keyed on the
   replicator panel (`main/layout/offset/blur/ui2093` visible and alpha); it reports shown everywhere, so the full
   area is always used. Find a real signal (layout dump of ui2120 in the field vs. the hub) or drop the code.
3. **Splash screen flicker.** Splash screens no longer double (Native), but they flicker for a few seconds, as if not
   presented at the headset refresh rate. Known issue in the README; low priority.
4. **Later game areas.** New HUD screens will show up as Steve plays; snapshots plus the "Snapshot GUIs drawn" line
   name them. Watch for AFW trails in other full-screen menus (extend `is_fullscreen_menu`).
5. **Other headsets.** Defaults are Quest 3; user reports may show elements needing different defaults per FOV.
6. Optional: a Claude Code session on Steve's PC to do releases with `gh` directly.

## Standing rules (from Steve)

- No em dashes in anything written for Steve or users.
- Full files and real values, no placeholders; separate code blocks for separate commands; PowerShell syntax.
- Warn before anything that may trigger Windows Defender.
- Talk through the plan before each build; Steve says go.
- NATIVE stays available. Menu look is frozen apart from new entries Steve asks for (he asked for the INV removal).
- No F-key hotkeys added.
- Re-stage and hash after every deploy; commit files by fileUuid.
- Claude cannot delete files on Steve's PC.
- Publish only under the handle scubasteve2365. Buy me a coffee: https://buymeacoffee.com/scubasteve2365 (in the README
  top and Support section, the release notes and the zip readme).

## Docs and images

- README sections: Install (windowed), In game, HUD customization, Recommended game settings (Windowed, DLSS
  Balanced or Quality, most settings Low, table of settings to turn off), Known issues, Troubleshooting, Support.
- Images in `docs/images`: hud-elements.jpg, hud-customization.jpg (no INV), one-hud-does-not-fit-all.jpg,
  full-size-then-scaled.jpg. Generators were scratchpad scripts (teaser/make_v090.py, make3.py, make4.py, make5.py,
  menu/render_menu_v090b.py) and are gone with the session; regenerate from scratch if needed.
- A Discord announcement post was drafted (1980 characters) crediting praydog and PureDark, explaining per-element
  tuning for every headset, Fixed vs Follows Head, and linking the repo and coffee page.
