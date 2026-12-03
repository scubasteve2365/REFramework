# PragmataVR migration snapshot

Written 2026-12-03 (about 01:10 UTC) on RigB, read-only apart from the notes, for Steve's move to a new Claude account.
A new project on the new account can carry on from here with nothing lost. Nothing new was built for this snapshot.

Where this file lives:

```
RigB: C:\VRLab\games\PragmataVR\MIGRATION_SNAPSHOT.md   (lab repo scubasteve2365/VRLab, branch claude/project-thread-oanb29, private)
GitHub: scubasteve2365/REFramework, branch pragmatavr-migration-snapshot, file MIGRATION_SNAPSHOT.md   (mod repo, PUBLIC, temporary)
```

The mod repo github.com/scubasteve2365/REFramework is **public**, so the copy there can be read by anyone until it is removed.
It sits on its own branch, `pragmatavr-migration-snapshot`, made from `pragmatavr` (1.2, commit 4a243e673b95721cb8e341bf333ff0973351fdb0),
so pushing it did not start the "PragmataVR build" GitHub Action (that one runs on pushes to `pragmatavr` only).
The private VRLab copy is the one to keep.

## 1. Project instructions (word for word)

The project's instructions field, as it was on 2026-12-03, is empty. Word for word it is the empty string:

~~~~text
~~~~

The classic claude.ai project this one was upgraded from (2026-11-06) had instructions; they came over only as a project file,
`knowledge/PROJECT_INSTRUCTIONS.txt` (copied in `docs/project-files/knowledge/`). They are older than the RigB lab rules and the
standards folder: where they differ, `C:\VRLab\CLAUDE.md`, `C:\VRLab\reference\standards\` and this snapshot win. Two lines in it are
out of date: "No Insert key for hotkeys" (Steve, 2026-11-10: F1 opens the mod menu, Insert stays REFramework's own menu) and the
paths on Steve's PC under `D:\Projects\PragmataVR\context` (RigA; still valid there, but RigB is where the work now happens).

## 2. Project memory (word for word)

### 2a. The project's memory (MEMORY.md of the claude.ai project, as of 2026-12-03)

~~~~text
- This project was upgraded from a classic claude.ai project on 2026-11-06. The project's files are under /mnt/project-files/ (17 files copied from the original are in /mnt/project-files/knowledge/), and /mnt/project-files/UPGRADE-NOTES.md lists what did and did not come over. The app lists the original project's chats and Cowork tasks among this project's threads. To continue one, start a thread that reads it; the original-project tools list them and read the ones they can.
- Memory imported from the claude.ai project this project was upgraded from is in the imported/ folder of this memory directory, beside MEMORY.md (files under files/): read it for earlier context.
- "RigB" = THEATER-PC (folder C:\VRLab). C:\VRLab\CLAUDE.md holds cross-mod standards.
- Pragmata is played and modded on Steve's main PC (E:\SteamLibrary\steamapps\common\PRAGMATA; snapshots in reframework\data\snapshots). As of 2026-11-09 Steve is also installing it on RigB's E: drive. Remote Control sessions can't receive uploaded files, so ask Steve to drop files straight into the thread.
- Cross-mod standard (2026-11-08): every mod gets a Picture setting Auto / Steady (projection) / Panel (quad); Auto = projection on Virtual Desktop, quad elsewhere. Proposal: C:\VRLab\games\OriVR\Proposal_Layer_Choice_For_All_Mods.md; standards TECHNIQUES.md "Flat panels: quad or projection layer".
- Pragmata VR releases: v1.2 (2026-11-09) is the final build; see [[pragmata-releases]].
- Steve's preference: Discord posts must be shown inline in the reply as a copy-paste-ready block, styled like his earlier Discord posts, never only as a markdown file.
- Standards v2.1 (2026-11-12): the old single reference file (VR_Modding_Preferences_and_Lessons.md, with its section numbers) is retired. Use the folder C:\VRLab\reference\standards\ on RigB and cite by file + heading: README, RULES, LESSONS_LEARNED, STANDARDS ("Build 1 baseline", formerly 2a), PREFERENCES, TECHNIQUES, TESTING, RELEASE, MOD_HISTORY. Read README, RULES and LESSONS_LEARNED every session, and LESSONS_LEARNED before every hand-off. Evidence cleanup rule: RULES.md "Cleaning up evidence". Use the standards only as reference: don't change the mod or plan from them unless Steve asks.
~~~~

**Not reachable from RigB, so not copied:** the project memory files `pragmata-releases` (linked above) and the `imported/` folder
(4 files under `files/`, memory from the classic claude.ai project). They live in the claude.ai project's memory store, which a
Remote Control session on RigB cannot read. If the new project needs them, ask the old project's coordinator to paste them before the
old account goes. What they most likely hold is already in `docs/project-files/` (the classic project's handoff, status and lessons
files) and in section 4 below (the release history).

### 2b. RigB's Claude Code memory files that apply to PragmataVR

Folder (RigB): `C:\Users\vrlab\.claude\projects\C--VRLab\memory\`. That folder belongs to RigB's Claude Code login and is shared by every
game; it stays on RigB after the account move. These are the Pragmata file and the lab-wide feedback and reference files, word for word.
Other games' state files are left out.

#### pragmata-vr.md

~~~~text
---
name: pragmata-vr
description: "PragmataVR on RigB, local build recipe, test builds local only, game installed on E:, hand-off works"
metadata:
  node_type: memory
  type: project
  originSessionId: 2caae244-1b4d-512b-a4e4-8be28b5b5d0a
  modified: 2026-11-09T16:43:26.519Z
---

PragmataVR (Steam app 3357650). Game on RigB and RigA at E:\SteamLibrary\steamapps\common\PRAGMATA (RigB install from 2026-11-08). Source clone: C:\VRLab\games\PragmataVR\mod, local branch pragmatavr-test; the REFramework repo is public, so test builds stay local (see [[test-builds-not-public]]). Local build recipe and current state: C:\VRLab\games\PragmataVR\HANDOFF.md. 2026-11-09: 1.2 released as the final build, Steve finished the game on Build 111 (see HANDOFF.md). Release zips are built from the previous zip's PDAFWPlugin.dll and openxr_loader.dll plus the new dinput8.dll; the locally built copies of those two differ.

**Why:** the project docs still describe CI builds pushed to GitHub, which publish test builds.

**How to apply:** build with the local recipe and `lab.py PragmataVR handoff`, and ask Steve before pushing to the public repo.

2026-11-10: game speed test (standards STANDARDS.md "Build 1 baseline") passed on RigB (1.000 at 72/90/120, AFW and Two Frame Sequential, mod and game defaults), no mod change; table in games\PragmataVR\RE_NOTES.md, lab scripts in games\PragmataVR\tools (rate_run.py does a whole rate). RigB's VR Lab account now has a save at the first corridor (title: F, F = Continue). The active HUD ini on RigB is pragmatavr_hud_SteamVROpenXR_90x90.ini, not pragmatavr_hud.ini. Mod has no game speed log line yet (Steve to decide). Commit a86587e on lab branch claude/project-thread-upk2f6.

2026-11-10 (build 1 baseline review): Pragmata shipped under reference v1.4 and never had a build 1 baseline table. Gap list sent to Steve, waiting for his go before any change. Already in 1.2: Recenter, hints footer, HUD Fixed/Follows head, per-element HUD placement, separate menu placement, tabs, click volume to 0, world scale (Experimental tab), Decoupled pitch row (default Off), Picture Auto/Steady/Panel, VSync/frame limit forced off every frame (REF ForceVSync/ForceFPS). Missing: Resolution row in mod menu, two baseline buttons, DualSense (menu reads XInput only), keyboard blocking while menu open, Esc, auto recenter, SSR/AO eye check, game speed log line, depth based alternate eye (AFW instead). Menu key today is F1; Insert is REFramework's own hidden menu key (re2_fw_config.txt REFrameworkConfig_MenuKey_V2=45). Recommended: Insert for the mod menu, REF's own menu moved off Insert, F1 kept as a second key.
Steve decided 2026-11-10: REFramework keeps Insert, F1 stays the mod menu key; no depth based alternate eye (AFW covers it); Decoupled pitch Off by default. Build 1 baseline table now in games\PragmataVR\HANDOFF.md.

2026-11-12: standards moved to C:\VRLab\reference\standards\ (see [[vr-standards-source]]); Pragmata notes now cite files and headings. LESSONS_LEARNED.md check table is in HANDOFF.md: back buffer is always 10-bit (format 24) even with HDR off and works; REFramework forces game HDR off every frame; open problems are no -32 retry without add-ons and no VR DID NOT START in the mod menu (waiting for Steve's go). Pragmata has no public player reports (GitHub issues empty). Evidence cleanup done, kept only files RE_NOTES.md cites.

2026-11-12: 1.3 test (build 130, sha256 e7bbd2ea..., mod commit 57cb7f50 on local pragmatavr-test) handed to RigA, waiting for Steve's headset test. Has every build 1 baseline item (table in HANDOFF.md). Lab facts: Pragmata reads the keyboard through DirectInput (not raw input); the game's options are app.OptionManager (setBoolValue, createOptionHandle+update+setCurrentIndex+fix, outputConfig saves config.ini); lab env switches PRAGMATAVR_EYES_SAME=1 and PRAGMATAVR_TYPE_PROBE; lab REPL tools
epl.lua (copy to autorun only while testing). Title needs ~45 s before F works and REFramework's overlay opens at start (press Insert). Lab notes commit 90b0b61 on branch claude/project-thread-2x17qp (based on upk2f6, not merged to main).

~~~~

#### test-builds-not-public.md

~~~~text
---
name: test-builds-not-public
description: Never push test builds or test branches to a public mod repo; only releases Steve approves go public
metadata:
  node_type: memory
  type: feedback
  originSessionId: 7a868557-1c65-5406-813e-77f71480a35c
  modified: 2026-11-07T11:56:42.383Z
---

Test builds (1.01, 1.02 ...) and their branches must not be reachable on GitHub once a mod's repo is public. Keep them as local commits in the mod folder; push to the public repo only what Steve releases.

**Why:** Steve, 2026-11-07, after I pushed the foveated-rendering test branch to the public RiftApartVR repo: "I don't want our testing builds to be accessible on github."

**How to apply:** after a mod goes public, commit test work locally only (the lab repo scubasteve2365/VRLab is private, notes can go there, never mod source). Ask Steve before pushing anything to a public repo. Related: [[windows-paths-copyable]]

~~~~

#### vr-standards-source.md

~~~~text
---
name: vr-standards-source
description: The global VR modding standards folder C:\VRLab\reference\standards\ on RigB is the source of truth; read README first each session, never edit it there
metadata:
  type: reference
---

`C:\VRLab\reference\standards\` (version 2.13 on 2026-11-25) is the source of truth for the global VR modding standards. It replaced `VR_Modding_Preferences_and_Lessons.md` (retired, split by purpose with nothing reworded). Start with README.md (which file to read when); read RULES.md and LESSONS_LEARNED.md every session, LESSONS_LEARNED.md again before each hand-off, STANDARDS.md "Build 1 baseline" at the start of a mod and before each hand-off. Older copies in project files are to be ignored. Steve's changes go through the VRLab repo (branch claude/reference-v1.4, folder reference/standards, git add -f) and are copied to RigB with a sha256 check, so never edit the files on RigB directly.

Old section numbers are gone; cite file and heading. Map: 2a = STANDARDS.md "Build 1 baseline"; 5 = STANDARDS.md "Mod menu standard"; 6 = STANDARDS.md "HUD standard"; 7 = TECHNIQUES.md "Stereo and rendering"; 8 = TECHNIQUES.md "OpenXR, runtimes and headsets"; 8a = TECHNIQUES.md "Flat panels: quad or projection layer"; 8b = TECHNIQUES.md "OpenXR start failures"; 9 = TESTING.md "Performance and measurement"; 10 = TECHNIQUES.md "Stability, reverse engineering and logging"; 11 loop = TESTING.md "The lab loop"; 11a = TESTING.md "Making RigB measure like Steve's headset"; 11c = TESTING.md "Machine traps"; 11d = RULES.md "Sharing RigB"; 12 = TESTING.md "Hand-offs to RigA and fpsVR"; 13 = RELEASE.md; 1 and 15 = MOD_HISTORY.md.

**Why:** Steve split the 85 KB file into smaller files on 2026-11-12.
**How to apply:** Read README.md at the start of each session, it may change. Build 1 baseline items that do not fit a game get listed and put to Steve, never dropped quietly.

~~~~

#### keep-advancing.md

~~~~text
---
name: keep-advancing
description: "Steve wants sessions to keep working whenever RigB is free, not stop and ask whether to proceed"
metadata:
  node_type: memory
  type: feedback
  originSessionId: e6e1409e-9f36-5cc0-858e-a4326f7a64ee
  modified: 2026-11-10T03:18:56.653Z
---

Keep advancing the work whenever RigB is free. Do not end a block with "say go for the next step"; start the next planned step yourself. Stop only for decisions that are truly Steve's (goals, anything outside the lab, online or anti-cheat prompts, legal agreements).

**Why:** Steve, 2026-11-10: "The subagent keeps stopping and asking if they should proceed. If RigB is available then please keep advancing."

**How to apply:** after reporting a result, continue straight into the next step on the plan. Report progress on the checklist, and message only with results, blockers or real decisions.

~~~~

#### fix-without-asking.md

~~~~text
---
name: fix-without-asking
description: Steve does not want approval requests for fixes; ask only when there is a real option for him to pick or a risk
metadata:
  node_type: memory
  type: feedback
  originSessionId: a5a7787c-6468-581d-a5db-44fe259d8f71
  modified: 2026-11-12T03:12:55.857Z
---

Fix failures and do agreed work without asking Steve to approve each fix. Ask only when there is an option that needs his input, or when a step is risky (outside the lab, online, legal, hard to undo).

**Why:** Steve, 2026-11-10: "please don't ask me to approve to fix things unless there is an option that needs my input or if it's risky for some reason". This also overrides "don't change the mod until I say go" wording in earlier requests once he has said go.

Repeated 2026-11-12 (EnshroudedVR, RigA black screen): "You do not have to keep asking me for permission ... Address the fix, and then keep progressing on the todo list." Ending a report with "shall I go on?" counts as asking: don't.

**How to apply:** report what was found and what was fixed in the same message; put real choices in front of him with a recommendation. See [[keep-advancing]].

~~~~

#### status-line-in-updates.md

~~~~text
---
name: status-line-in-updates
description: End every update to Steve with "Still working: next is X" or "Stopped: waiting on you for Y"; don't say "RigB is released" unless really stopped
metadata:
  type: feedback
---

End every update to Steve with one plain line: either "Still working: next is X" or "Stopped: waiting on you for Y". Don't write "RigB is released" in an update unless the work has really stopped (it reads as stopping). In the checklist, ✱ (the pulsing icon) means the step is being worked on right now.

**Why:** Steve (2026-11-14, WoLongVR) couldn't tell from frequent updates whether the session was still working or waiting for him.
**How to apply:** every thread reply in every game project. Related: [[keep-advancing]].

~~~~

#### riga-feedback-means-closed.md

~~~~text
---
name: riga-feedback-means-closed
description: When Steve gives feedback on a game, he has stopped playing it on RigA; never ask whether it is closed
metadata:
  type: feedback
---

When Steve reports on a game, he is no longer playing it on RigA. Never ask him whether the game is closed there (Steve, 2026-11-23, Death Stranding VR).

**Why:** asking cost him time while the session waited for his answer.
**How to apply:** if a RigB launch of that game fails right after his report, assume another cause (Steam starting up, a slow family-licence check) and retry once or twice before stopping; never block on asking him. Related: [[deathstranding-vr]], [[keep-advancing]].

~~~~

#### crash-reporters-ok.md

~~~~text
---
name: crash-reporters-ok
description: "Steve allows closing a game's leftover crash reporter processes after lab crashes on RigB (they lock the mod DLL)"
metadata:
  node_type: memory
  type: feedback
  originSessionId: 7a868557-1c65-5406-813e-77f71480a35c
  modified: 2026-11-14T21:16:20.028Z
---

Leftover crash reporter processes from lab crashes on RigB (Rift Apart's `crs-handler.exe` in the game folder) may be closed. They keep the mod's `winhttp.dll` loaded, so deploy fails with WinError 32.

**Why:** Steve said "you can close crash reports" on 2026-11-14, after a lab pass-skip crash left two running.
**How to apply:** close only the crash reporter of the game this session works on, from its own game folder, after one of our lab crashes; never another game's processes. Keep the crash log in evidence first.

~~~~

#### steamvr-dashboard-testing.md

~~~~text
---
name: steamvr-dashboard-testing
description: "The SteamVR dashboard at startup is normal; the lab must dismiss it for its own tests, players dismiss it themselves"
metadata:
  node_type: memory
  type: feedback
  originSessionId: 6de6ea04-6279-5bf9-b50f-f68170d038fa
  modified: 2026-11-02T14:56:32.221Z
---

SteamVR opening its dashboard at startup is normal and can get in the way of the game. For lab testing on RigB, find a way to dismiss it. Real players dismiss it themselves, so the mod does not need to handle it.

**Why:** Steve said so on 2026-11-02, after I reported an unfocused OpenXR session under the dashboard as a possible problem.

**How to apply:** Do not report the dashboard as a mod risk or design around it for players. An unfocused session on RigB with the dashboard up is a test setup problem: dismiss the dashboard, then test.

**The way that works (2026-11-05):** `"C:\Program Files (x86)\Steam\steamapps\common\SteamVR\bin\win64\vrcmd.exe" --hidedashboard` while the game runs. The OpenXR session went from state 4 to 5 within seconds. Signs the dashboard is up: mod log `XR session state 4` and XRSTAT `state 4`, slow frames that look valid but are throttled. It happens on the first SteamVR start after a reboot or Steam restart even with `steamvr_lab_settings.py on`. Check for state 5 before trusting any RigB timing.

~~~~

#### windows-paths-copyable.md

~~~~text
---
name: windows-paths-copyable
description: Give Steve Windows folder paths as a clickable file link plus a copyable code block
metadata:
  type: feedback
---

When giving Steve a Windows directory, make it open in Explorer in one step: a `file:///` link (spaces as %20) where the client can follow it, and always the plain path on its own in a code block so he can copy it and paste it into Explorer. Say which PC the path is on (RigA or RigB).

**Why:** Steve asked for this on 2026-11-01 after being given game folder paths as plain text.

**How to apply:** Every directory he has to open himself. Links may not open in every client, because browsers often block file links, so the code block is the reliable part. Never give only one inline path in a sentence.

~~~~

#### discord-posts-markdown.md

~~~~text
---
name: discord-posts-markdown
description: Discord posts for Steve: raw Discord markdown in one copyable code block, with the release link
metadata:
  type: feedback
---

When Steve asks for a Discord post, give it as raw Discord markdown in one copyable code block (headings, bold, lists, `<link>` for no preview, `-#` small print), say the length (under 2,000 characters), and for release or update posts include the direct GitHub release link.

**Why:** Steve, 2026-11-26: he pastes it straight into Discord; a rendered draft loses the formatting. Also in reference 2.14 PREFERENCES.md "Talking to him".
**How to apply:** every Discord post, every game. Related: [[status-line-in-updates]].

~~~~

#### fable-usage.md

~~~~text
---
name: fable-usage
description: Steve 2026-11-26 — use Fable (static reversing threads) much less; it burns his usage
metadata:
  node_type: memory
  type: feedback
  originSessionId: 2d0386f7-6788-5e5b-8c82-c544e0a40381
  modified: 2026-11-26T18:32:24.221Z
---

Use Fable reversing passes sparingly. Probe at run time on RigB first (toggles, skips, census, dumps), and only ask the coordinator for a Fable pass when genuinely stuck, with one tight question.

**Why:** Steve, 2026-11-26: "lets stop using fable as often as we are, it's burning through my usage too fast."
**How to apply:** for every game, not just [[deathstranding-vr]]; batch questions into one pass instead of many follow-ups.

~~~~

## 3. Project files

The claude.ai project's uploaded files (`/mnt/project-files/`), 36 files. Every file up to 1 MB is copied into `docs/project-files/`
next to this snapshot, in the same folder layout. Files over 1 MB are listed only. None of them were already in either repo.

| File | Size | Copied? |
|---|---|---|
| UPGRADE-NOTES.md | 1,072 B | yes |
| knowledge/PROJECT_INSTRUCTIONS.txt | 2,028 B | yes (the classic project's instructions, see section 1) |
| knowledge/PragmataVR_HANDOFF.md | 8,020 B | yes |
| knowledge/PragmataVR_MOD_MENU.md | 8,284 B | yes |
| knowledge/PragmataVR_README.md | 4,952 B | yes |
| knowledge/PragmataVR_STATUS.md | 9,140 B | yes |
| knowledge/VR_Mod_Catalog-2c59d139.md | 2,551 B | yes (identical to the next one) |
| knowledge/VR_Mod_Catalog-f26731f9.md | 2,551 B | yes |
| knowledge/claude/PragmataVR_ANCHORED_HANDOFF.md | 7,729 B | yes |
| knowledge/claude/PragmataVR_HANDOFF.md | 18,479 B | yes |
| knowledge/claude/PragmataVR_MOD_MENU.md | 10,994 B | yes |
| knowledge/claude/PragmataVR_PERF_HANDOFF.md | 9,042 B | yes |
| knowledge/claude/PragmataVR_Preferences_and_Lessons.md | 20,603 B | yes |
| knowledge/claude/PragmataVR_README.md | 4,952 B | yes |
| knowledge/claude/PragmataVR_STATUS.md | 51,496 B | yes |
| knowledge/claude/PragmataVR_v0.9.1_HANDOFF.md | 10,556 B | yes |
| knowledge/claude/PragmataVR_v0.9.2_HANDOFF.md | 7,674 B | yes |
| knowledge/claude/PragmataVR_v1.0_HANDOFF.md | 3,292 B | yes |
| releases/PragmataVR_v1.1.zip | 14,151,261 B | **no, over 1 MB.** The same 1.1 package is the GitHub release v1.1 on scubasteve2365/Pragmata-VR |
| releases/PragmataVR_v1.1_discord.md | 442 B | yes |
| releases/PragmataVR_v1.1_release_notes.md | 854 B | yes |
| releases/PragmataVR_v1.2_discord.md | 890 B | yes (also on RigB: `games\PragmataVR\release\discord-1.2.md`) |
| releases/PragmataVR_v1.2_release_notes.md | 540 B | yes (also on RigB: `games\PragmataVR\release\notes-1.2.md`) |
| snapshot_1794192763_cap.png | 1,054,100 B | **no, over 1 MB** |
| snapshot_1794192763_left.png | 14,243,836 B | **no, over 1 MB** |
| snapshot_1794192763_panel.png | 941,784 B | yes |
| snapshot_1794192763_right.png | 14,273,544 B | **no, over 1 MB** |
| snapshot_1794192763_settings.txt | 9,596 B | yes |
| snapshot_1794192763_ui0.png | 1,184,318 B | **no, over 1 MB** |
| snapshot_1794192765_cap.png | 1,059,896 B | **no, over 1 MB** |
| snapshot_1794192765_left.png | 13,795,403 B | **no, over 1 MB** |
| snapshot_1794192765_panel.png | 946,624 B | yes |
| snapshot_1794192765_right.png | 14,382,982 B | **no, over 1 MB** |
| snapshot_1794192765_settings.txt | 9,596 B | yes |
| snapshot_1794192765_ui0.png | 1,185,023 B | **no, over 1 MB** |
| snapshot_1794192766_left.png | 13,641,559 B | **no, over 1 MB** |
| snapshot_1794192766_right.png | 14,193,568 B | **no, over 1 MB** |

The snapshot pictures are Steve's RigA captures of the late-game hacking grid effects (2026-11-08, fixed in Build 111 and 1.2; the issue is
closed). The originals are still on RigA in `E:\SteamLibrary\steamapps\common\PRAGMATA\reframework\data\snapshots` unless Steve deleted them.

## 4. Where it stands

| | |
|---|---|
| Public release | **Pragmata VR 1.2**, 2026-11-09, the final build (Steve finished the game on Build 111 and said the latest fixes helped). https://github.com/scubasteve2365/Pragmata-VR/releases/tag/v1.2. Zip sha256 `71a10d578c3473400b44fbfffac3bdcdeb40946fa31f339ebdcd4c3643133254`, `dinput8.dll` sha256 `a8a68c87f82bbe84ec306ecb8113c90f64c9541efd924fa7199e252b83621dd0`, source commit 4a243e6 on `pragmatavr` |
| Latest build | **1.3 test, build 130**, 2026-11-12. `dinput8.dll` sha256 `e7bbd2eab70e4ab7fe151901c85718a044eac4a57376c1160d62900c1d9436c8`, commit 57cb7f50 on the local-only branch `pragmatavr-test`, pdb `C:\VRLab\games\PragmataVR\build\dinput8_b130.pdb`. Handed off to RigA (receipt: deployed) |
| Last change | 1.3 brought Pragmata up to standards v2.1's build 1 baseline: game gets no keys while the mod menu is open (Pragmata reads keys through DirectInput), Esc closes only the menu, DualSense for the menu (no pad on RigB, not verified), Resolution row, auto recenter 3 s after start, `SPEED` game speed log line, OpenXR start logging with -32 retry (not verified) and a VR DID NOT START banner (verified with a missing runtime), Load VR baseline settings and Load best VR performance buttons (verified, every write read back), eye-mismatch survey (no single effect causes the grain) |
| What Steve last tested and said | Build 111 on RigA through to the end of the game (2026-11-09): "OK, I have finished the game now. The latest fixes were helpful." That became 1.2. He has **not** reported on the 1.3 test yet. His last message about Pragmata before this snapshot was the standards v2.1 update (2026-11-12) |
| Performance gate | Never run as a gate: Pragmata shipped before the phased baseline (STANDARDS.md "Phased baseline") existed. Real-headset numbers (Pimax Dream Air at 72 Hz, eye image 3756 x 3264, Build 35, from `PragmataVR_PERF_HANDOFF.md`): Native (Two Frame Sequential) 46 to 56 fps in busy and combat scenes, AFW locked at 72 with about 8 ms spare. RigB fake headset at 72 Hz (2026-11-10, 1.2, mod settings): AFW about 99 game ticks per second, Native about 79. Game speed 1.000 at 72, 90 and 120 Hz in both modes, with the mod's and the game's own settings (`RE_NOTES.md`) |
| Lab state | RigB has the game on `E:\SteamLibrary\steamapps\common\PRAGMATA`, a save at the first corridor (title: F, then F = Continue), build 130 deployed. Lab notes and tools pushed (section 7) |

Next 3 steps:

1. When Steve has played the 1.3 test: `lab.py PragmataVR riga_logs` and `riga_fpsvr`, read his log (`KEYS`, `SPEED`, `AUTO RECENTER`, `RESOLUTION`, `SETTINGS`, `XRSTART` lines) and his fpsVR session, and answer each item of "What Steve should test next" in `HANDOFF.md`.
2. Check Pragmata against the `LESSONS_LEARNED.md` entries added since 2026-11-12 (listed in `HANDOFF.md` "Where things stand"), read-only first, and give Steve a table as before. Several are probably covered already (Picture row, game speed, DualSense), but each needs evidence.
3. If Steve says 1.3 is good and wants it public: build the release from `pragmatavr-test` with the local recipe (`HANDOFF.md` "Building on RigB" and `tools\build_release.bat`), label it 1.3, and follow `RELEASE.md`. Pushing to `pragmatavr` starts the "PragmataVR build" GitHub Action; standards 2.18 says no Actions on push, so either disable that workflow first (Steve's call, it's his repo setting) or ask him.

## 5. Open decisions for Steve

1. **The 1.3 test (build 130):** does it go public as 1.3, or does Pragmata stay at 1.2? It waits on your headset test.
2. **The local-only branch `pragmatavr-test`** (10 commits, 1.3) is on RigB only, because the REFramework fork is public and test builds stay off GitHub (your rule, 2026-11-07). If RigB's disk failed, 1.3's source would be lost. Options: leave it (RigB keeps it), push it to a new **private** repo, or push it only when 1.3 is released. Recommendation: a private repo `scubasteve2365/PragmataVR-dev`, which you would create.
3. **Old test branches already public** on the REFramework fork, pushed before the rule: `pragmatavr-b55-wip`, `pragmatavr-b57-wip`, `pragmatavr-b60-wip`, `pragmatavr-builds`, `pragmatavr-next`, `pragmatavr-v091-wip`. Delete them, or keep? Recommendation: delete them, after checking each one holds nothing that is missing from `pragmatavr` or `pragmatavr-test` (not checked for this snapshot).
4. **The "PragmataVR build" GitHub Action** still runs on every push to `pragmatavr` (about 16 minutes each). Standards 2.18 says no Actions on push. Switch it to manual only? Recommendation: yes, at the next release.
5. **The v1.2 tag** on scubasteve2365/Pragmata-VR points at e35bb7e (the 1.1 README commit), one commit before the 1.2 README (1fd1218). Moving it needs a force push of the tag. Recommendation: leave it unless you care.

## 6. Open threads (claude.ai project, as of 2026-12-03)

| Thread | State | What's left |
|---|---|---|
| Write Pragmata migration snapshot | working | This snapshot |
| Remove effects covering hacking menu | review ready, last active 2026-11-09 | Nothing: the fix shipped in 1.2 and Steve finished the game with it. Can be resolved |
| Bring Pragmata up to standards v1.10 | done 2026-11-12 | Waiting on Steve's headset test of the 1.3 test (build 130) |
| Move Pragmata to standards v2.1 folder | done 2026-11-12 | Nothing |
| Check game speed in VR | done 2026-11-10 | Nothing (1.000 at every rate) |
| Publish final Pragmata VR release | resolved | Nothing |
| Plan Picture setting for flat panels | resolved | Nothing |

The classic project's chats and Cowork tasks (six "Claude.ai E1 upgraded conversation" entries in `UPGRADE-NOTES.md`) are listed among
the threads too; they are old history and were not read for this snapshot.

## 7. Repos, branches and what is not on GitHub

| Repo | Branch | State |
|---|---|---|
| github.com/scubasteve2365/REFramework (PUBLIC fork of PureDark's REFramework) | `pragmatavr` | 4a243e6, the 1.2 source, pushed |
| same | `pragmatavr-test` | **local only on RigB** (`C:\VRLab\games\PragmataVR\mod`), 57cb7f50, 10 commits on top of `pragmatavr`: the 1.3 test. Not pushed because the repo is public and test builds stay off GitHub |
| same | `pragmatavr-migration-snapshot` | this snapshot on top of 4a243e6, pushed, to be removed (section 8) |
| same | `pragmatavr-b55-wip`, `-b57-wip`, `-b60-wip`, `-builds`, `-next`, `-v091-wip` | old, on GitHub only |
| github.com/scubasteve2365/Pragmata-VR (PUBLIC) | `main` | release repo: README and releases v1.0 to v1.2. No clone on RigB |
| github.com/scubasteve2365/VRLab (private) | `claude/project-thread-oanb29` | Pragmata lab notes, tools, this snapshot and `docs/project-files/` under `games/PragmataVR/`. Same Pragmata notes as `claude/project-thread-2x17qp` (90b0b61) plus this snapshot and the updated `HANDOFF.md`. None of the Pragmata lab branches is merged to `main` |

Local only on RigB, not pushed anywhere (large or local build output), listed instead:

```
RigB: C:\VRLab\games\PragmataVR\build\            215 MB  (dinput8.dll = build 130, dinput8_13.dll, dinput8_b130.pdb, PDAFWPlugin.dll, openxr_loader.dll)
RigB: C:\VRLab\games\PragmataVR\release\          205 MB  (PragmataVR_v1.2.zip 14 MB, dinput8_v1.2.pdb 175 MB, unpacked package, README, notes, Discord post)
RigB: C:\VRLab\games\PragmataVR\mod\build\        1.4 GB  (CMake build tree)
RigB: C:\VRLab\evidence\PragmataVR\2026-11-10\    36 MB   (game speed test: 9 screenshots of 3 MB, speed logs; cited by RE_NOTES.md)
RigB: C:\VRLab\evidence\PragmataVR\2026-11-12\    9.8 MB  (1.3 test screenshots, crash1, eyecheck_native, typeprobe; cited by RE_NOTES.md)
```

Also local only in `mod`: `CMakeLists.txt` with `CSharp` removed (marked assume-unchanged on purpose, never commit it) and
`src\CommitHash.autogenerated` (see `HANDOFF.md` "Building on RigB").

## 8. Resume message

Paste this as the first message of the new project (the same text is in the reply that delivered this snapshot):

~~~~text
Carry on Pragmata VR (PragmataVR) from exactly where the old project stopped. First read MIGRATION_SNAPSHOT.md in the private repo github.com/scubasteve2365/VRLab, branch claude/project-thread-oanb29, folder games/PragmataVR/ (the same file is on RigB at C:\VRLab\games\PragmataVR\MIGRATION_SNAPSHOT.md, and for now at the root of github.com/scubasteve2365/REFramework branch pragmatavr-migration-snapshot), then HANDOFF.md, RE_NOTES.md and docs/project-files/ in that folder, and treat its sections 1 and 2 as this project's instructions and memory. Work on RigB (C:\VRLab) through lab.py PragmataVR, following C:\VRLab\CLAUDE.md and C:\VRLab\reference\standards\. State: 1.2 (2026-11-09) is the public final build; the 1.3 test (build 130, dinput8 sha256 e7bbd2ea..., commit 57cb7f50 on the local-only branch pragmatavr-test in C:\VRLab\games\PragmataVR\mod) has been on RigA since 2026-11-12 and I haven't reported on it yet. Pragmata never had a formal performance gate (Pimax at 72 Hz: Native 46 to 56 fps in busy scenes, AFW locked at 72). Next: when I say I've played 1.3, run riga_logs and riga_fpsvr and answer each test item in HANDOFF.md; meanwhile check Pragmata read-only against the LESSONS_LEARNED.md entries added since 2026-11-12; then ask me whether 1.3 goes public and about the open decisions in section 5. Rules carry over: test builds and pragmatavr-test stay off the public REFramework fork, a push to pragmatavr starts a GitHub Action, F1 opens the mod menu and Insert stays REFramework's, RigB is shared (lab.py only), releases only on my own words. Once you have read everything, remove MIGRATION_SNAPSHOT.md and docs/project-files/ from the mod repo's history: if the branch tip is still the snapshot commit (the commit that added this file; its id is in the VRLab copy), reset the branch to its parent 4a243e673b95721cb8e341bf333ff0973351fdb0 and force-push; otherwise rewrite the branch to drop those paths and force-push. I approve that force-push. Show me git log for the branch afterwards. The private VRLab copy stays. (The branch is pragmatavr-migration-snapshot; after the reset it equals pragmatavr, so ask me whether to delete it.)
~~~~
