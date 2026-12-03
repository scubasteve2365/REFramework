# Pragmata VR: Development Summary, Decisions, Preferences and Lessons Learned

Source: all Pragmata VR project docs (handoffs, status, mod menu spec, catalog, project instructions), project memory
notes, and the five session chats (Pop-Up Mod Menu, Follows Head Game HUD, Fixed In-Game HUD, HUD Tuning and
Pre-Release, Push to 1.0 Release). Written 2026-11-06 for merging into a unified VR Modding Preferences and Lessons
Learned document.

---

## 1. Project at a glance

| | |
|---|---|
| Game | PRAGMATA (Capcom, RE Engine), Steam, game version 1.3.0.0 |
| Mod style | Third person, gamepad only, head-tracked camera, no motion controls |
| Base | Fork of PureDark's REFramework (RE9AFW branch, PRAGMATA AFW beta.1), github.com/scubasteve2365/REFramework, branch `pragmatavr` |
| Release repo | github.com/scubasteve2365/Pragmata-VR (README, dist files, releases) |
| Stereo | Native (REFramework Two Frame Sequential) as correctness baseline, PureDark AFW as a selectable option |
| Runtime | OpenXR, headset agnostic. Tested on Pimax Dream Air (SteamVR) and Meta Quest 3 (Virtual Desktop / VDXR) |
| Dev PC | RTX 5090, Core Ultra 9 285K |
| Build | GitHub Actions, about 15 minutes per build, DLL published to branch `pragmatavr-builds` |
| Timeline | Started 2026-10-22, v0.9.0 pre-release about 2026-10-30, v0.9.1 and v0.9.2 pre-releases, v1.0 built 2026-11-02 (70 builds) |
| Community | Took over the abandoned community Pragmata VR fix pack (Lua scripts, HUD issues) to deliver a properly working version |

### Why Pragmata
Picked after weighing Enshrouded, Ratchet and Clank / Spider-Man and No Rest for the Wicked. Pragmata won because an
abandoned community effort existed and the community would benefit from a well-working version.

---

## 2. Development timeline (phases)

1. **Base selection (Builds 1 to 3).** Mainline REFramework nightly gave a black world and smeared menus. The fix pack
   DLL crashed on the current game. PureDark's PRAGMATA AFW beta.1 in Two Frame Sequential rendered correctly in native
   stereo, so it became the base. Build 1 found the root HUD bug: the game's `GUICamera.get_ProjectionMatrix` wrapper
   uses a different instruction pattern (`4C 89 C1`) than the stock scan expects, so the 3D HUD was never hooked.
2. **Hotkeys to in-headset menu (Builds 3 to 10).** F-key hotkeys were replaced by an in-headset ImGui menu, then by
   gamepad control, then rebuilt from scratch as an OpenXR quad layer (Build 9) after the pasted-sprite menu bent and
   tilted with head turns. Menu look locked at Build 9, operation locked and frozen at Build 10.
3. **Follows Head (glued) HUD (Builds 11 to 24).** Long trial and error: per-element 3D panel scaling, room-fixed
   projection math, pinning, companion layers, masks. Breakthrough was discovering the game's own hidden flat HUD path,
   then tuning each element in flat canvas space. Declared solved at Build 24.
4. **Fixed (room-anchored) HUD (Builds 25 to 34).** Capture the engine's UI buffer at its hand-off, cut each element
   out, erase it from the eyes, show it on a room-fixed OpenXR quad. Many failures choosing which hand-off pass held
   the HUD; solved at Build 31 by checking pixel content. Modes renamed Fixed and Follows Head.
5. **Performance, Quest 3 and stability (Builds 35 to 57).** Ported fix pack Lua to C++ (saved 5 to 9 ms per frame),
   added menu tabs, per-headset profiles, Quest 3 defaults, crash hunt (Build 36 regression), per-element OpenXR quads
   (Build 56), release packaging.
6. **Pre-releases v0.9.0 to v0.9.2 (Builds 58 to 68).** Steve's own first playthrough drove fixes: hold-to-open
   menu, subtitles and reticle on their own layers, texture sharpness, marker nudging, world scale, Experimental tab.
7. **v1.0 (Builds 69 to 70).** Merged a community PR (hookmanuk, depth-based reticle), finalized docs, Discord posts,
   GitHub release.

---

## 3. Steve's preferences (cross-game, apply to every VR mod)

### Rendering and comfort
- **Native stereo first** (both eyes from the same game tick). Alternate-eye methods (Luke Ross style AER) cause
  depth swimming on camera rotation and are disliked.
- **Reprojection is a user choice, never the only path.** PureDark AFW is acceptable (judders far less than AER or
  runtime motion reprojection). Offer it as an option, keep Native available.
- Low-framerate runtime reprojection (60 to 72 Hz fill-in) is terrible; aim for native headset refresh.
- For third person games, a smaller world scale (more 3D pop) is often preferred. Offer world scale as an option
  where it makes sense; first person only when it fits the game (DS3 yes, Pragmata no).
- Game set to Windowed at a smaller-than-desktop resolution for VR mods (not fullscreen or borderless).
- VR resolution set in the runtime (SteamVR per-app), mod resolution scale left at 1.0.

### Input and perspective
- Third person, gamepad. Motion controls not needed unless Steve asks.
- Control directions that feel inverted get fixed in code; no INV toggles shipped to users.

### HUD
- **HUD elements fixed in the room, not following the head** (standing rule for all game mods). Offer a head-locked
  mode as an alternative option.
- Element-by-element HUD: each element on its own panel, independently sized and placed. A single whole-screen HUD
  panel was rejected.
- Getting a playable (even glued) HUD is a valid development step; full success is both modes as options.
- Keep the tuning knobs in the release so players can adjust to taste.
- Accepts extra VRAM for the Fixed HUD; lower-VRAM users can pick the head-locked mode.
- One shared element layout for both HUD modes is fine.

### Headset support
- **Headset agnostic via OpenXR.** Should just work on a Quest 3 or Index, not tuned only to Steve's Pimax.
- **Quest 3 / VDXR defaults out of the box** (most common headset). Other headsets can be tuned manually.
- Fixes for one headset must never break another (Quest fixes must not break Pimax / SteamVR).
- Settings saved per headset so tuning one never overwrites another.

### Reference mods
- Review existing approaches early for each subsystem (mainline REFramework, PureDark's fork, community fix packs,
  UEVR, Luke Ross R.E.A.L., Mutar, the VR Mod Catalog). Treat them as input, not gospel.
- Community fix packs are reference only when their authors didn't solve the problem properly. Look for better
  approaches rather than following them closely.

---

## 4. Mod menu requirements (template for every mod)

### Core requirements
- **In-headset menu is the only tuning interface.** No F-key hotkeys added (F1 open/close fallback is fine). No
  Insert key. Debounce key repeat.
- **Rendered as its own OpenXR quad composition layer in stage space**, fixed in the room where it opens, with true
  per-eye perspective. Never a flat sprite pasted into each eye (it bends and tilts with head turns). Fallback to the
  paste path only when the runtime rejects the layer.
- Opens about 2.5 m ahead (yaw only), slightly below eye level. Opening while facing well away from the HUD also
  recenters the HUD.
- **The game sees an idle pad while the menu is open** and for 400 ms after closing (XInputGetState hook).
- **Open/close by holding L3 + R3** for about 0.6 s when a quick L3 + R3 is a game action (Overdrive in Pragmata).
  Keyboard F1.
- **Navigation and editing are separate.** D-pad or left stick only navigates. A enters edit mode (value highlighted,
  arrows shown), Left/Right change, RB held = bigger steps, A or B ends editing. B closes when not editing.
- **Tabs switched with LT / RT only** (LB / RB dropped because RB is the big-step modifier). Tab layout used in both
  DS3VR and Pragmata: General, HUD, Advanced, Mod Menu, plus Experimental.
  - General: render mode (Native / AFW), HUD mode (Fixed / Follows Head), Recenter, Fixed HUD panel size, distance,
    position.
  - HUD: one collapsible section per HUD element, each with Lock, Size, Left / right, Up / down, Eye gap (where
    relevant), Reset to defaults.
  - Advanced: sharpening, desktop mirror, performance log, developer tools (Show element boxes, snapshots).
  - Mod Menu: placement (distance, text size, up / down, reset), click volume, close.
  - Experimental: work-in-progress features, each with a NEW / ORIGINAL toggle **defaulting to ORIGINAL** until proven.
- **Collapsible sections**, and on a fresh install the HUD element sections start collapsed (less overwhelming).
- **Per-element Lock** so tuned values can't be bumped by accident.
- **Scrolls instead of clipping** when rows exceed the panel; title and footer stay put, scroll follows the highlight.
- **Changes save instantly** to an ini that is re-read live.
- **Click sounds** generated as WAV tones with a volume setting (not Beep()). Distinct tone for limits / blocked.
- Footer shows a one-line hint for the highlighted row plus controller chips.
- Value steps: a sensible base step with a 10x big step (Pragmata: steps of 5, RB 50).
- Snapshot tools: single snapshot of both eyes, and a snapshot series (close menu, 3 s delay, 5 snapshots 1 s apart)
  so testing can happen without touching the desktop.

### Look (Pragmata, locked)
- Dark translucent panel with vertical gradient, thin cyan border, corner brackets, Barlow Semi Condensed font (SIL OFL,
  embedded), two columns, letter-spaced cyan section headers, version label in the title.
- Styled to echo the game's own HUD. For a new game, match that game's UI language, then lock it.

### Freeze rule
- Once Steve signs the menu off, **how it works and how it looks are frozen.** New rows and sections for new features
  are expected, using existing row kinds only. Anything needing a new kind of control (slider, text entry, sub-page)
  requires asking Steve first.
- Keep a written spec plus an "how to add an entry" recipe so future sessions don't drift.

---

## 5. Key decisions log (Pragmata)

| Date | Decision |
|---|---|
| 10-23 | Base = PureDark PRAGMATA AFW beta.1 in Two Frame Sequential (mainline and fix pack DLL both broken on current game) |
| 10-25 | Restart from scratch, one subsystem at a time, menu first (after Build 8 was problematic overall) |
| 10-25 | Menu aesthetic final (Build 9); menu operation frozen (Build 10) |
| 10-25 | HUD fixed in room for all future game mods; element-by-element HUD; hacking circle locked at tuned values |
| 10-25 | Talk through the plan before every build (builds cost about 15 minutes) |
| 10-26 | Glued HUD acceptable as a step; goal is both glued and anchored as options |
| 10-26 | Inverted directions fixed in code; INV boxes to be removed (done v0.9.0) |
| 10-27 | Follows Head solved; Fixed HUD solved (Build 31); names "Fixed" and "Follows Head"; no formal sign-off test |
| 10-27 | Roadmap after HUD: performance and a good community VR baseline; no first person |
| 10-28 | Menu tabs General / HUD / Advanced / Mod Menu with LT / RT (mirrors DS3VR) |
| 10-28 | Before v1.0: play the game, post a community teaser, test on Quest 3 via VDXR |
| 10-29 | Quest 3 defaults for new installs; Quest fixes must not break Pimax |
| 10-30 | Default render mode AFW (better first impression on Quest 3), Native one toggle away |
| 10-30 | Public release called a "pre-release" (v0.9.x) to gather feedback without quality guarantees |
| 10-30 | Install = unzip into game folder plus a .bat only if needed; bundle PDAFWPlugin.dll with licence notices |
| 10-30 | Separate release repo (Pragmata-VR) with buy-me-a-coffee section copied from DS3VR |
| 10-30 | Commits authored as scubasteve2365 (GitHub noreply address) with Claude as co-author |
| 10-31 | WIP features go in an Experimental tab defaulting to ORIGINAL |
| 11-02 | Mod proven enough for 1.0, released only after Steve confirmed testing of the last build |
| 11-02 | Discord thread: top post edited as a full mod overview; each update a new post at the end |
| 11-02 | Pending idea: Screen Space Reflections and AO off on first launch only (prefer game's own options) |

---

## 6. Technical lessons learned

### Stereo and rendering
- On RE Engine, check every base candidate on the **current game build** before committing. Forks with game-specific
  fixes (PureDark: per-eye DLSS, prompt double-vision fixes, TAA fixes) can be far ahead of mainline for one game.
- Know which render mode is actually active. At one point it was assumed AFW was running when the config said Native.
- **AFW warps everything drawn into the eye images.** Only separate OpenXR layers stay solid. Anything that must not
  wobble (HUD, subtitles, reticle, menus) belongs on its own compositor layer.
- Splash screens and full-screen menus look better forced to Native during AFW (trails and doubling otherwise).
- Screen-space effects (AO, SSR, contact shadows, SSS, bloom, volumetrics) can shade each eye differently in a
  render-twice setup. Recommend turning them off.
- DLSS chooses texture detail for the pre-upscale resolution: recommend DLSS Quality and top texture quality for
  sharpness in VR. Wide VR FOV may push LOD selection down.

### HUD
- **A flat image pasted into each eye cannot show perspective** and will bend with head turns. Use a compositor quad
  layer or true per-eye projection.
- Game HUDs may be split across systems (a World-mode 3D panel plus a Screen-mode companion). Moving one half without
  the other produces elements at two depths. Find all halves before tuning.
- Scaling a full-screen canvas element around the panel origin moves it outward by the same factor. Scale around a
  fixed pivot per element, not a pivot recomputed from visible pieces (it bounces as pieces show and hide).
- Look for the game's own **hidden flat / monitor HUD path**. It was cleaner than any re-projection of the 3D HUD.
- The winning anchored pipeline: game draws its flat HUD at full size into its UI buffer, each element is moved to a
  capture spot (screen corners outside the lens view), copied out at the buffer hand-off, erased from the eyes, and
  shown on its own OpenXR quad. This avoids clipping by the game's own fixed-size windows.
- **Pick captured frames by content, not by order.** About half of the engine's UI buffer hand-offs were blank, and
  which pass held the HUD varied. Probing pixel alpha and keeping the newest full capture solved flashing.
- Only cut out an element's box while that element is actually drawing, or pause menus and other windows get holes.
- World-anchored HUD (hacking circle, enemy bars, prompts) must stay in the eyes and use each eye's real projection.
  On very off-center headsets (Quest 3), using the flat monitor projection squeezes and misplaces them.
- In-world prompts and markers can drift into HUD capture areas; nudge them out.
- Default capture areas assume a specific canvas fit; force the REFramework ultrawide / constrain-UI options the mod
  depends on, because a fresh config has them off (cause of the v0.9.0 fresh-install bug).

### Stability
- **Never write to game GUI objects from GUI draw callbacks or render threads**, not even hide-and-restore. Do it once
  per frame on the main thread and leave it. The Build 36 Lua-to-C++ port did this and caused random worker-thread
  crashes for two days.
- Never create managed objects (strings) per frame from render threads.
- Bisect crashes by build **and** with VR off flat, and compare against the upstream original DLL.
- The main log is replaced each launch; anything needed across sessions goes in `reframework/data`.
- Lua GUI callbacks were costing 5 to 9 ms per frame; porting to C++ was a big performance win (done correctly).
- Cached GPU resource handles (RTVs) by address crash when the engine reuses addresses. Validate the resource and make
  fresh descriptors.

### Headsets
- Log each headset's FOV, eye image size and projection at startup to a persistent file.
- Key per-headset profiles by runtime plus FOV; a headset's reported FOV can vary by a degree between sessions, so
  match the nearest profile rather than exact values.
- Third-party OpenXR API layers (Virtual Desktop layer, OFXR Bridge) are worth ruling out early when debugging.

### Release
- Closed-source dependency plugins (PDAFWPlugin.dll) may be required even in modes that don't use them. Ship them with
  licence notices, and consider a startup check for a missing or wrong plugin.
- Fresh-install test from the actual release zip catches bugs your own tuned setup hides.
- Ship a log collection .bat so users can attach logs to GitHub issues.

---

## 7. Workflow and tooling lessons (Claude collaboration)

### How Steve wants to work
- **Talk through the plan before every build; Steve says "go".**
- One subsystem at a time; Steve tests each build in the headset before moving on.
- Steve can't touch the desktop with the headset on, so testing relies on in-headset menu, snapshot series and logs
  Claude reads afterwards.
- Plain step-by-step git and GitHub instructions (new to git).
- Publish only as scubasteve2365, never his real name. Commits authored with his GitHub noreply address, Claude as
  co-author.
- Question the approach and look for existing solutions before going down a long rabbit hole.
- Ask Steve before overwriting his tuned ini values; stage it fresh and keep his values.
- Don't package release zips until Steve says a build is tested and will be shared.

### Writing and code output
- No em dashes in anything written for Steve or users.
- Full files with real paths and values, never snippets or placeholders.
- Separate code blocks for separate commands; PowerShell syntax.
- Warn before anything that may trigger Windows Defender (new DLLs in a game folder).
- File references with full Windows paths.

### Deploy routine (proven)
- Push to the build branch, watch CI, fetch the DLL from the builds branch (`git fetch` with `+` refspec because the
  branch is force-pushed), check BUILD.txt shows the new commit and the DLL contains the new version label.
- Deploy to the game folder and to a per-build archive folder (`builds\build<N>_<commit>`).
- **Always re-stage and hash every file after writing it to Steve's PC.** Tool-reported success has been wrong
  several times (stale writes, 0-byte files). Stage each build under a brand-new folder, send with SendUserFile and
  commit by fileUuid.
- Claude can add and replace files on Steve's PC but not delete; give exact delete lists or a .bat.
- Prompt for folder access with a permission request rather than asking Steve to add folders manually.

### Session hygiene
- Keep layered handoff docs in the project (one per phase) and a project instructions file with the reading order.
  Write a new handoff at the end of each phase so a fresh session can pick up cleanly.
- Mirror docs to the PC (`D:\Projects\PragmataVR\context`) in case project docs go missing (happened once after a chat
  was deleted).
- Watch for stale "developer" ini settings left on from earlier tests silently overriding new work. Audit them and
  retire developer rows into fixed values once settled.
- Cloud sessions can't create GitHub releases or tags; pre-fill the release page through Claude in Chrome and Steve
  attaches the zip (10 MB upload limit through the bridge) and publishes.
- Claude does not draw or edit the game's characters or key art for cover images; Steve makes those himself.

---

## 8. Release and community pattern

- Versioning: v0.9.0 pre-release, iterate 0.9.x from player feedback, then 1.0 when proven.
- Before release: play the game yourself, post a teaser, test on the most common headset.
- Release repo separate from the source fork, with README sections: what you need, install (Windowed), in game
  controls, HUD customization, recommended game settings, performance, known issues, troubleshooting, support.
- Buy me a coffee link (https://buymeacoffee.com/scubasteve2365) in README top and Support section, release notes and
  the zip readme.
- Credits: praydog (REFramework), PureDark (AFW, RE Engine VR work), community fix pack authors, community PR
  contributors (hookmanuk), font licence.
- Discord: one thread per mod, top post edited as the full overview, each update as a new post at the end.
- Accept community PRs (hookmanuk's depth-based reticle went into 1.0).

---

## 9. Open items at 1.0

- Textures still soft in places (candidates: mipmap bias, mesh LOD bias, LOD controller params).
- In-world prompts occasionally caught in a HUD capture spot.
- Hacking circle could get its own layer like the reticle.
- SSR and AO off on first launch (planned, not started).
- Later game areas less tested; new HUD screens may need capture handling.
- Per-headset profile matching by nearest FOV.
