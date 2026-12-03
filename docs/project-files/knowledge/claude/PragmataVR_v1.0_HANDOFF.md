# Pragmata VR handoff: 1.0 (2026-11-02)

Read this first in a new session, then `claude/PragmataVR_v0.9.2_HANDOFF.md` (Builds 58-68 detail) and
`claude/PragmataVR_v0.9.1_HANDOFF.md` (release routine, architecture).

## Status

1.0 release DLL: commit 57ac21b (branch pragmatavr), CI run 41564717594, menu label `v1.0`,
sha256 f0e76918f3bbd9e63731aa9692bb2171c483bc00091ec165317ee2a52deae4e8. Installed in Steve's game folder and saved in
`D:\Projects\PragmataVR\builds\build70_57ac21b_v1.0\`. Zip `PragmataVR_v1.0.zip` (DLL, openxr_loader, PDAFWPlugin, three
.bat files, PragmataVR_README.txt, licenses) in `D:\Projects\PragmataVR\release\v1.0\` with README.md, release notes,
`discord_post_1_overview.txt` (edit of the top post) and `discord_post_2_update.txt` (new post, changes since v0.9.2).
README for 1.0 is on main of github.com/scubasteve2365/Pragmata-VR (commit e3a95f8).
GitHub release v1.0 (full release, not pre-release): Steve creates it from the pre-filled new-release link (Chrome was not
connected), attaches the zip, publishes.

## Builds since the v0.9.2 handoff

| Build | Commit | Content | Result |
|---|---|---|---|
| 69 | eff2b0d + 9f6d495 | Merged PR #1 by hookmanuk (depth-based reticle from the game's depth buffer, PragmataDepthProbe / PragmataReticleDepth); Reticle row cycles ORIGINAL / NEW / DEPTH-BASED (Depth-based only with render_afw; saved Depth-based acts as ORIGINAL in NATIVE); Depth scale = screen field 6; measured depth divided by World scale; Max detail also raises Renderer.StreamingResidentTextureTargetSize 4096 -> 16384 | Steve: everything works; textures better but still sometimes low |
| 1.0 | 57ac21b | Label v1.0; clearer Sharp textures / Max detail hints | release |

## Reticle modes (Build 69)

`reticle_mode()` in PragmataHud.hpp: !reticle_new = ORIGINAL; reticle_new && !reticle_auto_depth = NEW;
reticle_new && reticle_auto_depth = DEPTH-BASED if render_afw else ORIGINAL. All behaviour checks use
`reticle_layer_on()` / `reticle_depth_on()`. The depth probe reads a 3 x 3 patch of VR::depthTex[0] (assumed
PIXEL_SHADER_RESOURCE, as the AFW path does) with a tiny compute shader on the game queue; readback ring of 4, no waits.

## Textures (still open)

Max detail log (Build 68 run): DisableLod / IgnoreFixedMipNum applied and held; app.StreamingTextureControllerApp.
calcStreamingPriority is never called (0 answers). Steve's config.ini: DLSSQuality=Balanced, TextureQuality=HIGHEST_3
(RenderConfig TextureQuality=4; there may be higher options), MeshQuality=HIGH, TextureFilteringQuality=Anisotropic16.
Advised: DLSS Quality (texture detail is chosen for the pre-upscale resolution), top Texture Quality, Mesh Quality
higher if offered. README previously recommended Low textures / mesh quality; fixed for 1.0.
Next candidates if still soft: Renderer.MipmapBiasReadjustRatio (0.0), MeshRenderer.LodBias / LodRate2,
app.MeshLodController PC High vs Low LodParams.

## For a later build (requested 2026-11-02, not started)

- Screen Space Reflections and Ambient Occlusion off on first launch (prefer the game's own options).

## Notes

- Cover image: Claude does not edit or draw the game's characters or key art (Steve asked several times with official
  art and title-screen captures; declined). Steve can make the cover himself.
