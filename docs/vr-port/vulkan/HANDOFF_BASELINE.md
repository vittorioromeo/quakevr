> Historical snapshot. Read [the current handoff](HANDOFF.md) first. Migration state, permissions and next actions below reflect the earlier session.

# Vulkan port: handoff to the next agent

This is the original handoff at `c74ecbc0c0`. For changes and retests since the handoff see
[continuation notes](CONTINUATION.md) and [progress](PROGRESS.md). The shipping branch stays separate.

You take over this port. You need nothing from the session before you: what counts is in this folder and in the kit (`C:/OHWorkspace/qvr-kit`). Written on 2026-12-26, when the author
stopped the work to save usage and asked for everything so far to be joined, written down and pushed.

Contents: [Task](#task) - [Where it stands](#where-it-stands) - [Design in short](#design-in-short) - [The plan](#the-plan) - [The twelve joined pieces](#the-twelve-joined-pieces-what-each-still-needs) -
[What to do next](#what-to-do-next) - [How a piece goes](#how-a-piece-goes) - [What we learnt](#what-we-learnt) - [Tools](#tools) - [Known and open](#known-and-open) - [Quest Pro](#quest-pro) - [Rules](#rules-that-must-hold) - [Done means](#done-means)

## Task

The author's words, 2026-12-25: "Please migrate the entire codebase to use Vulkan instead of OpenGL, maintaining feature parity and aiming for better performance, supporting Windows, Linux, and
Quest standalone."

Decided by the author since then ([DECISIONS.md](DECISIONS.md); do not reopen):

- OpenGL goes away completely once Vulkan matches it; no fallback renderer. PC and Linux need Vulkan 1.3.
- Quest 3, 3S, Pro and 2 stay supported. Say that the Quest 2 is untested until a real one has run it.
- `gl_compress_textures` and the values 2 to 4 of `vid_vsync` go. The two validation layers (Linux, Android) were allowed as downloads and are there; nothing else is.
- 2026-12-26: stop the workers, join their partial work, hand over; push it to a branch so that it can't be lost.

## Where it stands

**50 pieces: 17 landed, 12 joined but unfinished, 21 not begun.** `next` is still the playable OpenGL game; nothing of the port is on it.

| Branch | What | On GitHub |
|---|---|---|
| `agent/vulkan` | **the port: start here.** The 17 landed pieces and, since the last evening, the twelve that were stopped in the middle | yes |
| `agent/vkref` | the OpenGL reference that every picture is compared with (`next` 7de6d55636 plus the file mask and dumps); tree `vkref` | yes |
| `agent/qpronext` | an unproven mend of the Quest Pro's black picture on OpenGL. **Not for `next`** before that headset has shown that it works | yes |
| `agent/vk<id>` | each piece by itself. All of it is in `agent/vulkan`, but for `agent/vkc5`, which must never be merged (C5 landed from `agent/vkc5-land`) | in `agent/vulkan` |

`agent/vulkan` before the joining was 3d6756eb0e: the last state in which every piece had been reviewed. If a joined piece turns out to be a dead weight, that is the place to compare with.

**What you see when you start it on a PC:** the whole game but for the sky (black), shadows from lights, water's and lava's looks, rain, grass, decals, wounds, the crosshair and visor, reflections and the
retro texture filter. World, models, hands, particles, fire, text, menus, console, HUD, glow, tone curve, bullet time, temporal AA, upscaling, portals and split screen draw, flat and in the
mock headset. A real headset can't be used yet (G1), nor does the Quest's app draw (G0, G1, G2).

**Checked on the joined branch, 2026-12-26** (Windows, one run each; the logs are in `F:/QVR-Work/vktrees/join_checks/`):

| Check | Result |
|---|---|
| Windows build with all source checks (`build.sh`), `pipelines.py`, `shader_move.py`, `ledger.py`, each `--check`, `clang_checks.py format` | pass; 151 files ported, no GL name in them |
| A short game in e1m1 (`check.py <tree> --no-build --only "^$"`) | OK |
| `selftest.py` objects, draws, copies, queries, checker, record, on windows and mobile | PASS, 0 validation errors |
| `allpasses.py --on plain` | OK: 84 views, 0 wrong, 0 validation errors |
| `eyes.py --on plain` | OK: one pass equals two to the pixel, 0 validation errors |
| `world_buffers.py clusters dlightmap --forms pc` | 31 passed, 0 failed |
| `profile_check.py` | all parts pass in both forms but one: with the mock headset on the PC only 36 % of the GPU's time has a name (see C6) |
| `temporal_check.py` | **FAILED, 83 lines:** the models' motion is wrong in the headset (see E4) |
| `imgui_check.py` | drawing, resizing and validation pass; **its 7 pictures fail** in both forms (9.5 to 11 % off, mean brightness about 1.2 apart). Not looked into; the game behind the windows still lacks its shadows |
| `golden.py`, 21 scenes, 82 pictures, unported effects off on both sides | **63 pass, 19 fail:** next table |

The golden run used `--pre "vr_retro 0;vr_detail 0;vr_shadow_dlights 0;vr_shadow_maplights 0;vr_rain 0;crosshair 0;r_clearcolor 0;gl_texture_anisotropy 1;vr_gl_sample_shading 0"`; without it 4 of 86 pictures
pass, which only says what isn't ported yet. Sets `join2_vk` and `ref_join2`, differences in `diff_ref_join2_join2_vk`. What fails, as seen in the pictures; no cause has been looked for but the first one's:

| Scene | Off | Where |
|---|---|---|
| `taa` (4) | 6 % | the edges of all models: most likely their wrong motion |
| `upscale` nearest, nis, fsr (6) | 4 to 10 % | nearest: thin lines along every edge in the whole picture |
| `flat_aa` taa, scaled, msaa (3) | 21.5 % | a wide band round the picture's border, and the hands: green and blue differ, red doesn't. The middle is equal, so it looks like an effect of the flat window's border |
| `flat_split` tiles, flashes (2) | 2.5 and 19 % | tiles: the held guns, as speckles. flashes: not looked at |
| `bullettime` fading (2) | 1.1 % | the thin trails at the left |
| `world_e1m1` slime (2) | 2 % | the slime's surface close to the eye (E8's) |

Not built or run since the joining: Linux, Android, any headset, the suite (`check.py` in full), speed.

## Design in short

The whole of it: [DESIGN.md](DESIGN.md), the contract that every piece is written against (section 2: the headers; 3: the frame; 9: "today's GL construct -> what to write now"; 11: the pieces; 12: open questions;
13: what was rejected). It was corrected at every landing. In short:

- **A native port, not a layer that looks like GL.** Each file is written once, into its last form. Two of three judges preferred this to "a GL look-alike first"; the cost is that no whole game runs until late.
- **Layers:** game and effects (`r_*.c`, `gl_*.c`, `vr/*.cpp`) -> the frame (`r_passes.c`: the order and the passes; `gl_rmain.c`: views; `vr/vr_stereo.cpp`: eyes) -> the core (`Quake/vk/`, the only place that
  includes Vulkan's header, with the OpenXR backend and NVIDIA's parts). `vk/qvk.h` is the core's whole interface.
- **The unit is a whole draw:** `qvk_draw (c, &desc)` names program, state, buffers, uniforms and textures. Nothing stays bound from one draw to the next.
- **One file opens the scene's passes.** An effect hooks functions into `r_passes.h`: *gather* (CPU, uploads, dispatches), *between* (copies, passes of its own), *draw* (into the open pass). On the Quest a pass broken
  once costs 1.0 ms of 2.6.
- **Four streams a frame**, recorded in any order, run in this one: BEFORE (culling, light clusters, bakes), VIEWS (scenes), EYES (what draws into the headset's images), WINDOW.
- **Views** (`r_view_t`): an eye, both eyes at once (multiview), a portal, a spectator, a still. A round of views is prepared together, then drawn (`R_RenderRound`, `R_DrawRound`).
- **Barriers come from home states:** outside a pass an image can always be read by shaders. Nobody writes a barrier.
- **Render pass objects with chains of steps** on every platform; a later step reads the tile. Both eyes in one pass on the Quest, two passes on the PC; `vr_stereo_single` picks.
- **Three descriptor sets:** 0 the view, 1 one table of all textures, 2 the draw's own, pushed on the PC only. Push constants up to 128 bytes.
- **Shaders are GLSL files** in `Quake/shaders/`, compiled at build time into one pack a platform (SPIR-V 1.3). Settings are specialisation constants.
- **Pipelines are made at start** from `Quake/shaders/pipelines.txt`. One that is missing in play is left out of the picture and says "PIPELINE MISSED".
- **GL's rows everywhere** (row 0 is the bottom); only a pass into an image that the runtime or the window shows is flipped, by the core. Depth stays reversed.
- **Three frames in flight**, own allocator, deletion always deferred, the main thread records everything.
- **Devices:** PC and Linux Vulkan 1.3; every Quest, and `-vkmobile` on a PC, a 1.1 device with 13 extensions asked for by name. `-vkmobile` lets a PC draw as the weakest Quest does.
- **While the port runs**, GL calls of unported files go to a null GL (`gl_null.c`) that draws nothing. `Quake/ported.txt` names the finished files: a GL name in one of them fails the build.
- **Parity is proven by pictures:** `golden.py` draws a scene with the port and with the reference, which is masked to the files in `ported.txt`. At most 0.2 % of the pixels may be off by over 8 of 255, PSNR at least 38.

## The plan

The order comes from who needs whom. The longest chains decide the date: **E2 -> G1 -> G2 -> H2 -> H3** and **D1 -> E6, F2 -> G2 -> H2 -> H3**.

| Wave | Pieces | State |
|---|---|---|
| 1 | A1 contract, null GL - A2 reference and test tools - A3 probes on devices - A4 shader packs - A5 shared signatures | landed |
| 2 | B1 device, memory, frame - B2 passes, pipelines, draws - B3 checker, copies, queries, recorder - B4, B5 shader texts - M1 merging `next` | landed |
| 3 | C1 views and passes - C2 window - C3 textures - C4 `gfx::` | landed |
| 4 | C5 2D - D0 the world's buffers | landed |
| 4 | **B6** core's CPU cost - **C6** profiler, memory report - **E2** eyes, mirror, mock headset | joined, unfinished |
| 5 | **D1** world - **D2** light clusters - **D3** models - **E1** particles - **E4** temporal AA, upscaling, SpaceWarp - **E5** bloom, tone, haze - **E10** portals, gates - **F7** ImGui, studios - **G5** Linux, CI | joined, unfinished |
| 6 | D4 sky, sprites, fog - E3 foveation, dynamic resolution - E6 lights and shadow maps - E7 reflections, retro look - E8 water, lava - E9 rain, weather, detail - F1 grass - F2 moss, motes, shafts, webs - F3 decals, dents, looks - F4 wounds, blood - F5 visor, crosshairs, panels - F6 gadget, world panels, carved text - G0 the Quest's build - G1 OpenXR - G3 HDR, Reflex - H1 tests that know GL | not begun; free as soon as the joined pieces they stand on are accepted |
| 7 | G4 DLSS (after G3, E4) - G2 the Quest's direct path (after A3 G0 G1 E3 E5 E6 E10 F2) - G6 the Quest Pro's and 2's names (after G2, H1) - H2 speed (after nearly all) - H3 OpenGL leaves, merge to `next` | not begun |

Every piece's files, needs and check: DESIGN.md, section 11. What its workers reported, word for word, with checks, refusals and design faults: [PIECES.md](PIECES.md). Notes written for a piece by the
others: `mail/<ID>.md`. What each landing brought: [PROGRESS.md](PROGRESS.md).

## The twelve joined pieces: what each still needs

All twelve are on `agent/vulkan`, build together and draw. **None has been through its whole path** (built, reviewed by someone who didn't write it, mended, checked once more, landed). To finish one:
`git merge agent/vulkan` in its tree (a fast-forward), do what stands below, let a second agent review it, then `vk_land.sh`, which writes its line in PROGRESS.md. "By reading" means nobody has run it.

### D1, the world and brush models (tree vkd1): built, review cut off half way

- Works: walls, fences, liquids' faces, brush models, show-tris; 17 of 19 World pictures equal OpenGL's with the unported effects off; the reviewer's four validation runs were clean.
- Missing by design: the sky (D4), the pool's light (E8), holes of carved walls (F3).
- Reviewer, seen: pipelines for windy fences with `-vkmobile` aren't in the list. A planted fault in the lit commands was noticed in two scenes, but in `lights` the counts went wrong and the picture stayed the same: why is open.
- Reviewer, by reading, `vr_water.cpp`: when a flood's build yields no vertices (every pool drained), `uploadMesh` leaves `mesh.vbo` empty; `syncFloods` asks for `mesh.vbo.id`, so waves and later floods don't come back until the
  map is loaded again. OpenGL kept an empty buffer's name. Test `mesh.built` instead.
- Never run since the last merges: OIT, show-tris and many boxes under validation; two eyes' counts. The CPU cost of a view's gather is above OpenGL's (0.11-0.29 against 0.03-0.05 ms, busy PC).

### D2, light clusters and the dynamic lightmap (vkd2): built, no report, not reviewed

- Works, byte for byte with the reference: each view's own light grid (32 checks), the dynamic lightmap and the runtime brushes (84 checks). Planted faults are caught.
- Its last change, `world_buffers.py` comparing brush groups' commands group by group, was committed unproven: run `world_buffers.py maps`. Its last run before that had two failures it was looking at.
- Was tested without a real view of two eyes and without a drawn world; the joining is the first time it has both, and its two main checks pass there. No Linux or Android build. The cost against the reference isn't known (`world_buffers.py lightcost`, quiet PC).

### D3, models (vkd3): built, review cut off at reading

- Works: alias and IQM models, armour, hands, body, the ring's transparency. 13 flat pictures pass with `r_clearcolor 0;vr_retro 0;vr_gl_sample_shading 0`. `hands_body` differs from itself on OpenGL too (3 of 6 pairs): not a fault.
- **Costs the CPU about three times OpenGL's** (0.42-0.48 against 0.14 ms); the cause isn't found. Try it on the fast cores first, as B6 does. Once a quit took 240 s while many pipelines were being made; not explained.
- Reviewer, by reading, the strongest first: (a) a mesh loaded into the pool after a draw of the same frame has read that pool stops a developer build ("WroteBuffer"); lazy loaders are `vr_kickcancel.cpp`, `vr_ao.cpp`, `vr_ragdoll.cpp`,
  `vr_rig2.cpp`, `vr_agarmor*.cpp`, `vr_shoulderjoin.cpp`: play `gore` and `wounds` under the checker. (b) Dents write rows in place in a buffer that a pass may already read. (c) `GLMesh_PoolSettle (true)` may give back blocks that this
  frame drew from. (d) The recorder keeps one settings word a frame, but models change it, so replayed frames with models are wrong. (e) The pipelines' list may lack x1, two-view, motion and shadow forms.

### E1, particles (vke1): built, no report, not reviewed

- Works: full, half size and reverse order; the counts of shaded pixels equal OpenGL's; particle scenes pass on the flat screen; validation clean on the PC and with `-vkmobile`.
- Once E2 left `r_refdef` as the right eye's between frames (it does on `agent/vulkan`), particles stood in the same place as OpenGL's in the headset as well. The worker was about to look at the torches of a map called `down`.
- About 0.15 ms more CPU at 30,000 particles: the copy of 2.7 MB into the GPU's memory. Soft sprites before a sun volume can only be shown after D4 and F2.

### E2, eyes, mirror, mock headset, seats (vke2): built, review cut off near its end

- Works: `eyes.py` finds one pass and two equal to the pixel, on the PC and with `-vkmobile`, 0 validation errors. With FSR, NIS or a gate in sight it is an eye a pass (`vr_stereo_single_info` says why).
- **Seen by the reviewer:** the direct path has no pipelines for the damage flash and tints: `viewblend ... ALPHA ... scene:RGBA8/D24S8/x1/v1/flipped`, the same with `v2` and `x4`, group `quest`. The first flash is left out.
- **`eyes.py` can't fail on the lens's hidden area:** never drawing it goes unnoticed, and so does swapping the eyes in `hidden_area.vert` for the pass of both, because the mock headset gives both eyes the same mesh. Compare with
  `vr_visibility_mask 0`, and give the mock a mesh an eye (or `vr_mock_fov quest3`).
- By reading: both eyes are set up before either is drawn, and `VR_ViewSetup` doesn't put `water::viewLiquid` back, so the left eye's post pass gets the right eye's liquid when the eyes straddle a surface (matters for E8). `uiPass`
  and `resampleIntoImage` with a part of the image use the whole image's size. `resample.warped` and `camera.warped` are kept until VR stops. Its `--keep` option isn't there.
- Not tried: VR stopped and started again, map changes with the eyes, `vid_fsaa` changed beside the spectator, a part of the image with two images in one pass. `vr_seat_render_test` had 49 failures without a world: run it again now.

### E4, temporal AA, upscaling, SpaceWarp's images (vke4): built, no report, not reviewed

- Worked on its trial branch `agent/vke4_try` (local), which had D1, D3, E2 and E5 in it: motion images equal to 1/1000 of a pixel (`temporal_check.py`), FSR, NIS, SpaceWarp's test (23 of 23); six validated runs clean.
- **On the joined branch the models' motion is wrong in the headset, from the second frame on.** In a view that stands still OpenGL writes at most 0.0004 of the picture's width, the port up to 0.45 (450 pixels); looking left, right, up and
  down moves the models by the wrong amounts too. Depth, stamps and the reactive mask are right. So it came with what that trial didn't have (D2, E1, E10, B6, C6, F7, G5, D3's and E2's last commits) or with my merge. Start at `prevViewProj` in
  `vr_temporal.cpp` (698, 752, 943) and the order of `beginEye` and `endEye`: both eyes are set up before either is drawn. `temporal_check.py` takes about a minute; bisect with `--first-parent`.
- Its last build on the real branch hadn't ended. Open: `split_fsr` had 9 of 108 failures, all "seat N: 60 of 60 upscales from the scene directly (want none)" with temporal AA on; whether it was mended isn't recorded. Run
  `split_upscale_test` and `taa_attach_test.sh`.
- To be proven on a headset: the sign of motion's y and the halved z in `spacewarp.frag`.

### E5, bloom, tone curve, post pass, haze, bullet time (vke5; its tested state was `scratch/vke5_try`): built, no report, not reviewed

- Works: `post_tone`, `post_dither`, `flat_e1m1` equal OpenGL's, also in one pass and with `-vkmobile`; the whole bloom chain has the same numbers; haze and bullet trails are right (the trails' clock was mended last).
- Was at `eyes.py` failing in its marks part, since the tone curve changed the marks' colours; mended with glow and dither off in that part, and `eyes.py` passes on the joined branch.
- `r_softemu` 2 and 3 are 0.22 to 0.26 % off (limit 0.2 %): the palette turns tiny differences into whole steps. With E7.

### E10, portals, gates, cameras (vke10): built, no report, not reviewed

- Works: both sides of a teleporter, gates within gates, one pass kept even where one eye alone sees a gate, the cover over a passage; marks right in every form, validation clean.
- Was comparing `portal_loop`: a thin grey line at a gate's foot where OpenGL's is black (the clear colour of a view through a gate in `r_passes.c`: check that it is black now), and a little more blur at middle distance inside the
  second gate. `hub_gate_front`, `portal_edge` are its lasting scenes. Linux had been built, Android hadn't ended.

### B6, the core's CPU cost (vkb6): built, review just begun

- Works: image and buffer writes are gathered into one copy and one barrier; all threads together a scene of 1000 small draws costs 0.16 ms against OpenGL's 0.75.
- Misses its own goal: the calling thread takes 0.125 against 0.085 ms. The puzzle of "1.5 times slower" was Windows, which puts a hidden flat window's process on the slow cores: pin to the fast ones, or use the mock headset.

### C6, profiler, memory report, start-up checks (vkc6): built, no report, not reviewed

- Works, on the joined branch too: every pass by its name in `gpu_phase_ms`; the memory report has the core's 1573 images and buffers to the byte; a planted lost device and a device that is too old give their reports.
- **On the joined branch `profile_check.py passes` fails for the mock headset on the PC:** 0.84 of the frame's 1.31 ms lie between the passes and have no name (its goal is at most 3 %; it had 98.8 to 99.2 % explained before the joining). The same in
  a run by itself. Either work outside passes that nobody labels, or a wait between the streams: find out which, since the second would be lost speed.
- Gone on purpose: `vr_profile_glcalls`, `vr_tracy_gpu_detail`, `vr_memstats_glscan`, `vr_gl_limits_audit`. `glchip_test.sh` still uses the last (H1). It branched before C2, C5 and D0 and met them only in the joining.
- Not run: a RenderDoc capture (captures only, never a replay), Tracy, `profile_check.py cost`.

### F7, ImGui and the studios (vkf7): reviewed, verdict "land"; mending cut off

- Works: windows, textures, resize; eleven of twelve planted faults were caught. Its three minor faults are mended, but `imgui_check.py` had not run on the mend before the joining.
- The lines for an HDR window have never run (G3).

### G5, Linux, lavapipe, CI (vkg5): built, review just begun

- Works: the Linux game builds in WSL, plays 5 flat scenes and a real X11 window on lavapipe under validation (`lavapipe.py check <tree>` ends with PASS).
- Only a push to `next` can show the CI's part: Ubuntu's own shader compiler, the artifact between the jobs. `flatpak.yml` runs on every push of
  any branch, so the last commit of each push of this branch says `[skip ci]`.
- Not tried: arm64 (needs docker), Wayland.

## What to do next

1. Read this file, then DESIGN.md sections 1, 2 and 11, then the kit's `HANDOFF.md` and `QUEUE.md` (the project's general rules).
2. Build and look at it: `SLOTS=6 bash C:/OHWorkspace/qvr-kit/build.sh vulkan`. Then the two faults of the joining: the models' motion (E4 above: it can be
   repeated, a minute a run) and the intermittent one ("Known and open", first line): everything else is compared by pictures.
3. Finish the twelve, two to four at a time, **D1, E2, D3, D2 first**: nearly all others stand on them. Then E5, E10, E1, E4, C6, F7, G5, B6.
4. Then wave 6, the chains first: **G1** (OpenXR), **E6** (shadows) and **F2**, then D4, E8, E7 (these three make the largest part of the picture that is missing), G0, E3, and the rest.
5. Once `next` has moved: `python Misc/quakevr/vulkan/merge_next.py` on a piece's branch; settle what it lists as FIRST, `--continue`, then `--reference`. It stood at `next` 7de6d55636; `next` had three commits more on 2026-12-26.
6. At a quiet hour: OpenGL's speed on the PC, which nothing has measured yet. `bash C:/OHWorkspace/qvr-kit/build.sh vkref --lto`, then `python Misc/quakevr/vulkan/pc_ab.py run --label vk_pc_gl --tree gl=vkref --tree twin=vkref` and
   `... report --label vk_pc_gl`. It claims the whole PC.

## How a piece goes

1. Tree: `bash Misc/quakevr/vulkan/vk_agent.sh vk<id>` (about 3 minutes). It branches `agent/vk<id>` from `agent/vulkan`; the trees are junctions to `F:/QVR-Work/vktrees/`.
2. Read `mail/<ID>.md` and the piece's row. Port its files whole, take their lines out of `r_hooks_stub.c`, add them to `ported.txt`, new pipelines to `pipelines.txt`.
3. Run the row's check against the masked reference, and validation on the PC and with `-vkmobile`.
4. **Let someone who did not write it review it and plant faults.** It is worth its price: it found real faults in every piece, among them checks that could not fail.
5. Mend, answer every point of the mail (the last line starts with `DONE`), correct DESIGN.md where the piece showed it wrong, write what later pieces must know at the end of their mail.
6. Land: `SLOTS=6 bash Misc/quakevr/vulkan/vk_land.sh <tree> <ID> "<one line>"`. It merges, builds, plays a short game and takes the merge back if one of them fails.

The three prompts that did this are in `Misc/quakevr/vulkan/piece_workflow.js`: a script for Claude Code's workflows; for any other agent take its texts by hand. Times measured: building a piece 1 to 4.5 hours, the
review about 25 minutes, mending and landing about an hour; no landed piece needed a second review. Every landing makes the others merge and check again, so twelve at once cost much more than four.

## What we learnt

What cost hours, so that it doesn't cost them again. More, piece by piece, in PIECES.md.

**Drawing**
- A draw names every storage buffer of its program; an empty one as `{slot, {0}}`.
- A later step of a chain can't clear. An image must be written once before it is read: a pass or draw that is left out leaves garbage behind it.
- A missing pipeline leaves a draw out; a dispatch waits for its own. A table that is made once must therefore be made by a dispatch, or patiently.
- Programs drawn in a view need lines for one view and for two (`v1`, `v2`) in `pipelines.txt`. Record what is missing with `-vkrecordpipelines <file>`; that also makes the game wait for each pipeline.
- All dispatches of a round run before its first pass: what two views share shows both of them the last one's. Hence a light grid a view.
- Everything drawn into an eye's or a runtime's image is `flipped`. Whoever reads the window's picture in the middle of a frame reads `R_WindowTarget ()`; pictures come from `VID_ReadPicture`.
- `SCR_UpdateScreen` doesn't nest: a print from inside the 2D once began a frame within a frame.
- A gate's view has its own `v->area`: don't use the view's size. In `R_SetupView`, `VR_PortalSetup` comes first, then the kept entities, then `VR_ViewSetup`. Between frames `r_refdef` is the right eye's.
- Many small writes are joined first (`R_LightPagesHold`, `R_LightPagesRelease`): the first upload of a frame costs about 15 us, each further one about 1.
- A layout can hold one pushed descriptor set alone. Pushing is cheap on the PC and dear on every Quest (4.2 us against 0.36 on the Pro).
- The PC form of a sky or portal clears black in play, not to `r_clearcolor`.

**Comparing**
- OpenGL doesn't repeat to the bit from one start to the next. Before a difference counts, compare the reference with itself.
- NVIDIA's OpenGL does two things its own way: compare with `gl_texture_anisotropy 1;vr_gl_sample_shading 0`.
- The masked reference shows lights and lamps by chance as long as the files that write their buffers are masked. An unported effect is switched off on both sides (`--pre`).
- Lightmaps are compared at rest; flickering lights change no texel. The scene `lightning` has two right outcomes.
- Two black pictures prove nothing. 14 of the 22 pictures of an early one-pass comparison were black on both sides.
- "0 validation errors" counts only with "validation on" in the log, and only when the game quits by itself: the count comes in the shutdown.
- Fixed clock and seeds don't fix everything: `hands_body`'s belt, ragdolls and fire differ from run to run.

**Working**
- Give each piece its files. The joining of twelve branches had conflicts almost only in lists (`ported.txt`, `pipelines.txt`, `r_hooks_stub.c`, the mail) and where two pieces had to touch `vr_stereo.cpp`, `gl_rmain.c` or `vk_draw.c`.
- `git rerere` settles an old conflict again without a word and once doubled five calls in `vk_device.c`: read what it settled. A union merge of the mail brings old copies of points back.
- `q_glapi.h` is generated: after a merge take either side and run `Misc/quakevr/includes/gen_q_glapi.py`.
- After merging pieces that never met, build the self-test program too (`selftest.py`): it stands in for the engine's functions by hand and broke in the joining, though the game built.
- Trial branches that hold several unlanded pieces were worth it: E5, E10, E4 and E1 found their real faults only with the world and the eyes in.
- To bisect `agent/vulkan`, use `--first-parent`: e45d5e82ef inside C2's branch does not build.

## Tools

In `Misc/quakevr/vulkan/`; each says at its top what it does and how to call it. Put `SLOTS=6` before each.

| Tool | For |
|---|---|
| `golden.py` (scenes: `golden_scenes.py`) | pictures against the reference: `record --tree vke5 --label a`, `record --tree vkref --label ref_a --files <tree>/Quake/ported.txt`, `compare ref_a a` |
| `selftest.py <objects, draws, copies, queries, checker, record, window>` | the core by itself, on windows, mobile, linux, quest |
| `allpasses.py`, `eyes.py` | the list of passes, one eye and two, the mock headset |
| `world_buffers.py`, `textures_check.py`, `temporal_check.py`, `profile_check.py`, `imgui_check.py`, `canvas_check.py`, `window_check.py` | one piece's subject each |
| `ledger.py` | which file still speaks GL and whose it is; `--check` for `ported.txt` |
| `pipelines.py`, `pack.py`, `pack_check.py`, `shader_move.py` (never without an option) | pipelines and shaders |
| `lavapipe.py`, `quest_ab.py`, `pc_ab.py`, `core_speed.py`, `replay/replay.py` | Linux, speed on Quest and PC, a recorded frame |
| `merge_next.py`, `vk_agent.sh`, `vk_land.sh`, `piece_workflow.js` | the work itself |

- Reference pictures: `C:/OHWorkspace/qvr-kit/bases/vulkan_golden/`. Validation layer in a game: `C:/OHWorkspace/qvr-agents/vkw4/scratch/game_val.py`. The Vulkan SDK: `F:/QVR-Work/gpulight/VulkanSDK`.
- `F:/QVR-Work/vktrees/vkb4_out/dump3` and `vkb5_out/same` are needed by `shader_same.py`: never delete them.
- On this PC only, not in git: `C:/OHWorkspace/qvr-agents/vulkan/scratch/design/` (the joining's scripts `join_auto.py`, `both.py`, `take.py`; `push_check.py`: what a push would show to the world), and the trial branches `agent/vke1_try`, `agent/vke4_try`, `agent/vke2_look`; and in each tree's `scratch/` its
  worker's own test scripts and, as `rev_*`, its reviewer's.

## Known and open

- **An intermittent fault, seen once on the joined branch, unexplained.** In the first golden run, while the self-tests, `allpasses.py` and `eyes.py` ran beside it, three scenes were wrong: the world missing in `alias_items` and
  in all four tiles of `flat_split`, and `stereo_single` in one pass washed over in magenta. No "PIPELINE MISSED" and no error in their logs. Seven more runs of these scenes were right, two of them with an empty pipeline cache
  (`-vkcache <new file>`), so an empty cache alone isn't it. Kept: the sets `join_vk` and `ref_join`, `diff_ref_join_join_vk/` among the reference pictures, `join_checks/odd.png`. Try: many games at once, the validation layer
  (`game_val.py`), and D2's light grid, which met the drawn world and a real view of two eyes here for the first time.
- **CPU cost.** D0: carving walls 0.009 to 0.016 ms a frame over the reference (`world_buffers.py cpu` fails 4 of 8). C5: console and menu about twice OpenGL's (0.16-0.18 against 0.08, 0.41-0.43 against 0.24-0.26 ms). D3 and D1: above. For H2.
- `r_softemu 3` differs by 0.248 % in two menus (limit 0.2 %): E7. `vr_retro.cpp:57` still declares `gl_palette_lut` as a GL number: E7.
- Test `agrunt_234` fails since C3: `vr_humlook.cpp` reads the skin through the null GL (F3).
- `vr_seat_render_test` had 14 failures before the world was drawn (4 sound, 4 ammo screens, 6 for the world). Run it again now.
- "gfx: triangles drawn with no pass open" comes once a run, from an unported file; not traced. The layer's warning ShaderOutputNotConsumed comes ten times. Once a quit took 65 s.
- C1's pipelines of the under-water wobble (`warpscale`) aren't all in the list.
- Not proven anywhere: a lost and returned surface on Android and the loading panel in a real headset (G1), HDR output (G3), carved walls' holes (F3).

## Quest Pro

The author's private headset, lent for this port. It hung on 2026-12-26 at 04:00 (the GPU at 99 %; only a restart by the author's hand helps), and **the author unplugged it that day: it isn't there. Wait until they offer
it again;** no piece needs it to land. What is known: [PROBES_QUESTPRO.md](PROBES_QUESTPRO.md), section 8. Not switched back on it, as far as known: the proximity sensor's override, our script file, the app
`com.quakevr.vkprobe`, and a test build of the game.

- When it is back and restarted: `python F:/QVR-Work/questpro/black/morning.py --tidy` alone puts that right. With time for the test of the mend, first without `--tidy` (25 to 35 minutes, nothing to press; the headset lies unworn
  on its cable, battery at least 40 %). It may hang once more. Whether the mend is right is open.
- Allowed on it, by the author's word: two installs, the Quake VR test build and `com.quakevr.vkprobe` (removed after each run). Nothing else: no other app's data, messages or notifications,
  no answers to system dialogs, no restart by us, everything switched is switched back. Name its serial in every adb call (ask `adb devices`) and lock it with
  `QUEST_LOCK_FILE=C:/OHWorkspace/qvr-kit/quest_pro.lock`. Its serial never goes into a file of the repository.
- An app whose GPU may be stuck is never stopped from outside: that is what hung it.

## Rules that must hold

- **Only on the author's explicit word:** releases, public posts, downloads and installs, force-pushes, moving `master`, a heavier night load than `nightly.sh`.
- **The repository is public.** The author asked on 2026-12-26 for everything done so far to be pushed to a branch, so that it can't be lost: the port went to `agent/vulkan`, and what isn't in it to `agent/vkref` and `agent/qpronext`. Ask whether later work on them is to be pushed as
  it comes. Before any push look through what it adds: no serials, no e-mail address, no home folders, no keys, no files of id's.
- The PC had three blue screens in December and its memory test has not been run: `SLOTS=6` before every game, check and golden run (all sessions together). RenderDoc: captures only, never a replay.
- Games run silent, hidden and with `-game quakevr`. Never distribute id's files. Never write to the Steam folder.
- The author's checkout `C:/OHWorkspace/quakevr-iw` has two uncommitted files of theirs (`quakevr/humlook_masks.txt`, `quakevr/permanent/quakevr/vrtesthall.ent`): leave them. `git status` first; no
  build or merge there while their game or build runs. Another tool of theirs commits to `next` too.
- Trees `perf1` to `perf4`, `cbposes`, `rigidtoss`, `dlsscpu`, `fluidprop`, `beta12`, `mpbit` and `integ` belong to another session: hands off.
- Quest 3: one job at a time under `scratch/quest_lock.sh` of the kit, `ANDROID_SERIAL` set (the serial is in the kit's `QUEUE.md`). It keeps the newest build.
- A permission check refused something: say so, never do it another way. Stop only processes you started.
- Drive C: should keep 60 GB free. Once a piece has landed, look at what `scratch/design/vk_space.py` (C:) and `vk_far.py` (F:) list for its tree, then run them with `--go`.
- A performance change stays only if it measures faster; speed figures count only from a quiet PC. No setting for something that is simply better.
- Questions to the author go on the questions page (kit `HANDOFF.md`), not into the chat. The author wants usage saved: few agents at once.

## Done means

- [ ] All 50 pieces in `PROGRESS.md`, each with its check passed.
- [ ] No GL left: `ledger.py --check`, and the game builds and runs on Windows, Linux and Quest without it.
- [ ] Section 10's table filled in: no scenario slower by over 5 % and 0.05 ms, at p50 or p99.
- [ ] No validation errors on the PC and with `-vkmobile`; the suites show no new failure against `next`.
- [ ] The author has played an evening in the headset and one on the flat screen.
- [ ] H3 merges `agent/vulkan` into `next`.
