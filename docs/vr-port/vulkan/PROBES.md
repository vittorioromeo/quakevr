# What the probes measured (2026-12-25 and 26)

Small Vulkan programs without the game, in [`Misc/quakevr/vulkan/probe/`](../../../Misc/quakevr/vulkan/probe/). They answer section 12 of [DESIGN.md](DESIGN.md). Commands run from the repository's root; `scratch/probe/tools/` isn't in the repository.
How to run them on another headset, the Quest Pro first: section 8.

**Devices.** Quest 3 (Adreno 740, driver 810c66ce, Vulkan 1.3.295); PC (RTX 4090, 621.47); lavapipe (Mesa 26.2.5 in WSL). Nothing here was measured on a Quest Pro, Quest 2, AMD or Intel.
**Quest times** are medians of 3 runs of 20 rounds, the variants shuffled in each round, compared inside a round. The runs' ratios differ by 0.4 % at most (a run's microseconds by up to 4 %, recording on the CPU by 4 %), a twin of
the first variant by 0.2 %. The headset lay asleep, the GPU at 690 MHz during the rounds: trust the ratios, not the microseconds. An eye is 1512x1584, RGBA8, D24_S8; the scene is synthetic: 300 opaque draws in 2.25 layers and 40 blended ones.
**The runtime's images** (section 7) were timed apart: frames that the compositor got, 1680x1760 an eye, the headset awake with nobody in it, the GPU at 492 to 545 MHz. Don't compare their microseconds with the others.

Marks: **[2]** measured by two workers, each with their own runs; **[1]** by one worker; **[b]** believed, not measured. "x1.20" is time against the plain way; above 1 is slower.

## 1. What the design may rely on

| It may | Numbers | Mark | Section |
|---|---|---|---|
| Draw both eyes in **one pass of two views, with the density map**, on the Quest: up to ~170,000 triangles an eye it wins in every form tried | an eye a pass costs x1.21 (one step) and x1.32 (three steps) at 38,400 triangles an eye | [1] since the fault of section 3 was mended | 4.1 |
| Chain **steps in the tile** in one render pass object: the depth, then the colour as input attachments | sun volume step x1.046, finish step x1.083, both x1.137, still one hardware pass | [2] | 4.2 |
| Put a **density map** on such a chain, with D24_S8, inputs, plain or subsampled images, a flipped viewport | both eyes at once x0.86, a tighter map x0.75 | [2] | 4.3 |
| Leave depth and samples **in the tile**: they take no memory | 0 bytes against 19.6 MB; 2x MSAA x1.15, 4x x1.40; with the map 2x costs x1.12 | [2] | 4.6 |
| Trust **specialisation constants** to remove code as `#if` does | world x1.021, world with lights x0.942, models x1.000 on the Quest; PC the same within 2 % | [2] world, [1] rest | 5.2 |
| Load all pipelines from **our own cache file** | 326 programs: 24 s cold on 4 threads, **0.08 s** from the file (15 MB) | [2] | 5.1 |
| Keep **GL's rows**, reversed depth, depth bias, flat varyings (last vertex) and clip planes as designed | rows, flat varyings, depth bias, cube lookups and edges drawn by the Quest's own GL ES too, equal; the rest against the specification's formulas; 0 wrong | [2] | 6 |
| Use **one table of 65,536 images** with three sets, 27 pushed descriptors, 128 bytes; write free places while the GPU reads others | 0 wrong reads on all three drivers | [2] | 6 |
| Push **input attachments** as descriptors | same time as in an allocated set (x1.001) | [2] | 4.2 |
| Record on one thread | a draw with push constants and 3 pushed descriptors: 0.57 us on the Quest, 0.15 us on the PC | [2] Quest | 4.8 |
| Draw both eyes in one pass into **one runtime image of two layers with the runtime's density map** | the map has two layers, each eye its own centre; with it an eye a pass costs x1.15 to x1.18 in one step, x1.03 to x1.47 in three | [2] | 7.2, 7.4 |
| **Read the runtime's image in the tile** (the finish of step 3) on the Quest | made an input attachment by `XR_META_vulkan_swapchain_create_info`; costs nothing when unused; against the way through an image of ours the whole chain takes x0.88 at foveation medium, x1.00 without, **x1.04 at level high** | [2] | 7.3, 7.4 |
| Ask every Quest for a **Vulkan 1.1 device** with extensions by name | every check of the 1.3 device that doesn't need dynamic rendering passes; times within 0.5 % | [1] | 8 |
| Compile shaders at **medium precision** for the Quest | x0.917, positions alone at full precision x0.910; no texel differs by more than 1/255 in the first form | [2] | 4.7 |

## 2. What it must not do

| It must not | What happens | Mark | Section |
|---|---|---|---|
| Switch on `multiviewPerViewViewports` (`VK_QCOM_multiview_per_view_viewports`) without need | a pass of two views then wants a viewport a view, and its geometry costs more: x1.03 at 38,400 triangles an eye, x1.19 at 153,600, x1.37 at 345,600 | [1] | 3 |
| Give a varying a **location above 26** on the Quest | `maxFragmentInputComponents` is 112 there, 4 of them for built-ins. **102 of the 315 programs of today's Quest set break it** as converted: a location for each float. None has more than 52 components | [1] | 5.4 |
| Write **stencil in some opaque draws and not in the later ones** | early depth rejection (LRZ) ends for the rest of the pass: x1.72. Mask 0, KEEP or another stencil bit in the later draws doesn't help | [2], the last sentence [1] | 4.4 |
| **Blend with depth write**, or write depth with compare ALWAYS, before the last opaque draw | the same: x1.72, x1.69 | [2] | 4.4 |
| Write `gl_FragDepth`, or discard, in most opaque draws | x1.60, x1.72. A few discarding draws are cheap: every tenth x1.065 | [2] | 4.4 |
| Draw **an eye a pass with steps that read the depth**, without a remedy | the second eye loses LRZ: 4.63 instead of 3.09 million fragments, 3770 instead of 3380 us | [2] | 4.5 |
| **Break the scene's pass**, or load its depth again | broken once x1.39, with the depth copied x1.52, three times x1.80; depth loaded x1.31 | [2] | 4.6 |
| **Split the opaque draws** over two subpasses | without an input attachment in the second the driver makes two passes of it (x1.30 to x1.50, 19.6 MB for the depth); with one they stay together and still cost x1.25 to x1.33 | [2] | 4.6 |
| Take the **texture's index from the vertex shader** as free on the Quest | +1570 us with three taps and nothing else, +680 beside a little arithmetic, +200 beside a lot | [1] | 4.7 |
| Hide the preset's settings behind **uniform branches** | world x3.18, models x8.44 with none of them taken | [2] world, [1] models | 5.2 |
| Run **spirv-opt -O** on the PC's pack | its pass `ssa-rewrite` makes a module that crashes NVIDIA's compiler (0xc0000005), 15 of 15 again | [2] | 5.3 |
| Trust **synchronisation validation** for what is reached through the table or by address | it follows plain descriptors only: 0 of 3 such races reported | [2] | 6 |
| Take a **timestamp at ALL_COMMANDS** behind a dispatch on the Quest | it reads 6 us for 511 and for 4032 us of work; BOTTOM_OF_PIPE is right | [2] | 6 |
| Blit **into a depth format** on the Quest; resolve depth and stencil by different modes | not offered there; `vkCmdCopyImage` works, SAMPLE_ZERO for both works everywhere | [2] | 6 |
| Make the Quest's eye images **sRGB, mutable, drawn through a UNORM view** | the runtime can't be told the formats, so the image loses its compression: x1.12 to x1.16. **A UNORM swapchain looks the same on the screen and keeps it** | [2] | 7.1 |
| Rely on the driver's own cache | Quest: none, also minutes later. NVIDIA: there is one, written some seconds late | [2] | 5.1 |

### The questions of DESIGN.md, section 12

| | Answer |
|---|---|
| Q1 | Works, one hardware pass, no message of the layer. Steps cost 126, 227 and 378 us; with the map 110, 190 and 300 |
| Q2 | Constants are as good as `#if`. They take 1.2 to 4 times as long to compile: once, then the cache |
| Q3 | It depends on the shader, from x0.89 to x1.91, and no way of indexing the *table* wins everywhere. One indirect call over the layers of texture arrays was never slower than sets (x0.80, x0.96, x0.98). The ported world is measured in the replayed frames (G0) before the Quest's form is fixed; D1 doesn't wait for it |
| Q4 | Faster than two passes up to ~170,000 triangles an eye with the map, up to 345,600 and more without it. In the runtime's images, at 38,400, too: with one step and with three, in both forms of the finish (7.4) |
| Q5 | A negative viewport costs nothing (x1.003; with the map x1.006) and keeps LRZ. The runtime's map lies in the image's rows, whatever the viewport: the centre is right in a flipped eye, no layer flip needed (7.2) |
| Q6 | Yes: x0.90 to x0.98 |
| Q7 | Table 4.4. `blendEnable` with ONE and ZERO is harmless; alpha blending without depth write too |
| Q8 | 24 to 27 s cold on 4 threads for 326 programs, 20 s on 6; the 42 that a game drew with 4 s on one thread; 0.08 s warm |
| Q9 | Pushed inputs work; reading and drawing the same image in GENERAL layout costs no more than a second image; SAMPLE_ZERO resolves work; the Quest's limit is 32 pushed descriptors |
| Q10 | `XR_KHR_swapchain_usage_input_attachment_bit` isn't offered, nor MND's. **It works all the same**, by `XR_META_vulkan_swapchain_create_info`'s `additionalUsageFlags`; the image keeps its compression; one map of two layers serves one pass of both, each eye by its own layer (7.2, 7.3) |

**Decisions 6 and 7 hold.** One pass of both eyes, with the map: 2676 us against 3531 for the full chain in images of our own, and faster in the runtime's image too, with the map in every run. The GL result against it was measured without foveation.
The switch exists (`vr_stereo_single`), so build both and let the hub, the gib fight and ad_magna decide: ad_magna is the kind of map that may lie beyond the crossover.

## 3. What the check found wrong

The probes were read for faults, the validation layer was brought to the Quest and to Linux, and the deciding runs were done again.

| Was | Is |
|---|---|
| "Above ~150,000 triangles an eye two passes win (x0.777 at 345,600)" | **Wrong.** The base switched on every feature it knew, `multiviewPerViewViewports` too, and gave one viewport. Off: x1.06, one pass still wins. On again: x0.777. The feature is now only on by `--with` |
| "NVIDIA keeps no programs between runs" | **Wrong.** The second run came too soon. 326 programs: 15.5 s, 16.1 s at once after, 0.03 s after that; 5 of 5 sets of bytes were found again |
| "The table costs x1.9; `subgroupBroadcastFirst` cures it" | **Only in a shader without arithmetic.** With 96 steps of it the cure costs x1.77 and the table x1.02 |
| "An eye a pass gains nothing from a density map" | It gains 4.6 % (2842 to 2712 us) where both eyes at once gain 13.8 %: bins are larger, and the map acts a bin at a time |
| "All opaque draws must write the same stencil value" | Any value will do; what kills is a later draw that doesn't write those bits |
| No layer had run on density maps, offsets, tile properties | It has: hello, passes, rules and mixed are clean on the Quest. It found the viewport fault, a misplaced structure in the hidden samples variant, and the varyings (5.4) |
| Passes had never run on Linux | They do: 74 checks, clean. Several of them in one command buffer crash lavapipe, so `run_probe.py` gives each its own there |

Every kind of check was shown a deliberate fault and noticed it: 11 in passes, 57 to 65 in rules, 16 or 17 in hello (races, wrong layouts, wrong arguments), under the layer on all three devices.

## 4. `probe_passes`: render passes on the tiler

    python Misc/quakevr/vulkan/probe/run_probe.py passes --on quest --repeat 3 -- --repeats=20 --only=<section>

`--grid=N` sets the triangles (600 N² an eye; 8 is usual), `--work=N` the arithmetic a fragment (24), `--on windows --no-validation` runs it on the PC, `--validate-all` puts the layer on the Quest (no times then).
On lavapipe: `--on linux --validate-all -- --repeats=1 --width=378 --height=396` (30 s, clean on both kinds of device). At full size it takes longer than the limit, and two of `table`'s pictures (the loop over the subgroup) differ in 1 texel by 2/255.

### 4.1 One pass of both eyes, or an eye a pass (`chain`, `views`) [1]

Two passes' time against one pass's, by triangles an eye (38,400 came out the same in three sets of runs, the other columns had one each):

| | 9,600 | 38,400 | 86,400 | 153,600 | 345,600 |
|---|---|---|---|---|---|
| One step | x1.17 | x1.10 | x1.05 | x1.05 | x1.01 |
| One step, density map | x1.31 | x1.21 | x1.12 | x1.07 | **x0.95** |
| Three steps | x1.26 | x1.20 | x1.16 | x1.15 | x1.12 |
| Three steps, density map | x1.41 | x1.32 | x1.24 | x1.19 | x1.06 |
| One step, cheap fragments (`--work=0`) | | x1.39 | | x1.20 | x1.05 |
| The same, density map | | x1.30 | | x1.02 | **x0.77** |

- The map makes geometry dearer in a pass of two views: bins of 576x320 instead of 768x256. With cheap fragments and 345,600 triangles the map itself costs x1.37.
- Leaving out the dependency between the two eyes' passes changes nothing (x0.997 to x1.003).
- PC: two passes x1.02 to x1.09 in `views`, x0.87 to x0.98 in the chain with its blended draws: noisy, and either way under 20 us.

### 4.2 Steps in the tile (`chain`, `finish`, `soft`) [2]

| Both eyes, 38,400 triangles an eye | us | |
|---|---|---|
| One step | 2753 | |
| The smoke in a second step that reads the depth | 2879 | x1.046; writing the stencil as well costs nothing |
| A finish that reads the colour | 2980 | x1.083; its input pushed 2983 |
| Both: three steps | 3131 | x1.137 |
| The finish as a pass that reads memory (`finish`: 2614 without one) | 3121 | against 2872 in the tile |
| Soft smoke from memory (`soft`: 2754 without reading) | 3404 | against 2883 in the tile |

- A scene in R11G11B10F costs the finish step nothing more (2876), RGBA16F 64 us, from memory 330.
- After `vkCmdNextSubpass2` in a pass of two views everything bound is undefined: bind again (VUIDs 04007, 08600, 07312). [1]
- A pass that reads its depth attachment must store it with STORE_OP_NONE, or synchronisation validation reports a write. Writing the stencil while the depth is an input makes the layer report
  READ_AFTER_WRITE (10 a run): taken for its mistake, since the layout allows it and the pictures are right. [b]

### 4.3 Density map and shading rate (`density`, `rate`) [2]

- Both eyes: circles x0.852 subsampled, x0.862 plain; 2x2 and 4x4 circles x0.795; tight x0.752; a map of ones x1.056 (its smaller bins). An eye a pass: x0.954, tight x0.854.
- A value gives fragments of: 1 and 0.75 1x1, 0.5 2x1, 0.39 2x2, 0.25 4x2, 0.125 and less 4x4, for a whole bin. The offset extension moves the fine part (asked 160 pixels, moved 97 to 107); zero costs nothing, a moved one ~370 us [1].
- **A shading rate attachment saves more**: circles of 2x2 and 4x4 x0.588 where the density map gives x0.795; full chain 1933 us against 2676. It acts on 8x8 texels, not bins. A device can have only one of the two switched on.
  It must be ours: the runtime gives a density map. Look not judged, not tried with MSAA. Command: `--only=rate,chain --with=VK_KHR_fragment_shading_rate`.

### 4.4 What ends the early depth rejection (`lrz`) [2], the stencil's rows [1]

Reference 2686 us, 1.34 fragments a pixel; without LRZ 2.76. `--eyes=1`, a pass of one view, gives the same list (x1.67 instead of x1.72).

| Harmless (x0.99 to x1.005) | Ends it for the rest of the pass |
|---|---|
| `blendEnable` with ONE and ZERO; alpha not written | a blended draw with depth write: first x1.716, every tenth x1.723 |
| a blended draw without depth write; compare ALWAYS without depth write | compare ALWAYS with depth write x1.691; the other direction x1.688 |
| stencil written by all, of any values; by all but the first; tested and not written | stencil written by the first (x1.716) or every tenth (x1.723) and not by the rest: stencil off, mask 0, KEEP or other bits |
| one discarding draw, or one that writes `gl_FragDepth` | discard in all x1.718; `gl_FragDepth` in all x1.600, with `depth_less` too |
| any of these as the last draw; viewport upside down | |

- Near surfaces first: x0.926. A depth pass before: x1.145, so the world's prepass needs its own proof on the Quest.
- The hidden area and the portal mask write depth with GEQUAL and no stencil: keep them so. The sky marks the stencil: what is depth tested after it (opaque liquids, effects) has no LRZ.
- PC: nothing of this matters (x0.99 to x1.02), but `gl_FragDepth` in all draws x1.21 and every tenth blended draw with depth write x1.28.

### 4.5 The second eye's loss (`follow`) [2]

In the runtime's images the loss comes and goes from one start of the app to the next (7.4). An eye a pass, three steps: 3770 us. The second pass shades 4.63 million fragments, the first 3.09. A barrier, a depth image each or a small pass without depth between them don't help; **a 64x64 pass with depth does: 3378 us**
(with the map 3522 to 3225). One pass of both eyes: 3130 (2679). The cause isn't known. Not on the PC.

### 4.6 Breaks, loads, samples (`breaks`, `steps`, `loads`, `msaa`) [2]

- One pass 2619; broken once 3629; a dispatch between the same; depth copied 3979; colour copied 3881; three times 4708. The second part shades again what the first had hidden: 8.36 against 6.18 million fragments.
- Half of the opaque draws in a second subpass (2615 us in one): no input attachment there, then two hardware passes, 3395 to 3914 us, 19.6 MB if both use the depth. An input keeps them in one, no memory, but not the time:
  3258 (colour read, depth written in both), 3471 (depth read). A depth prepass as a subpass of its own is a second hardware pass, x1.133; in the same subpass x1.147. So a chain's later steps are for blended draws and full screens.
- Loaded colour x1.037; stored depth x1.038; **loaded depth x1.31: LRZ is lost** (1.93 fragments a pixel instead of 1.29). `vkCmdClearAttachments` instead of a clear x1.012. An empty pass of both eyes: 181 us.
- MSAA in the tile 2x x1.146, 4x x1.404, with the depth resolved x1.449; the extension that hides the samples x1.188 and x1.449; through memory x1.33 and x1.75. PC: x1.32 and x1.51 [1].
- D32F_S8 instead of D24_S8: x1.01 in one step, x1.10 where the pass is broken, smaller tiles (384x416) [1].

### 4.7 Textures and precision (`table`, `precision`) [2]

A fragment takes three textures. `--table-work` is arithmetic beside them; us on the Quest (that the ranking turns with it: [1]):

| | 0 | 24 | 96 |
|---|---|---|---|
| A set a draw; pushed descriptors the same | 1728 | 2669 | 10900 |
| Table, index in a push constant | 1538 | 2716 | 12730 |
| Table, index from the vertex shader (`nonuniformEXT` or not) | 3296 | 3349 | 11100 |
| Table, index read from a buffer in the fragment shader | 2453 | 4051 | 12720 |
| The same as line 3, through `subgroupBroadcastFirst` | 1643 | 2723 | 19250 |
| Layers of one array | 1504 | 2785 | 11170 |
| One indirect call, table | 3083 | 3107 | 10610 |
| One indirect call, array | 1386 | 2566 | 10700 |

The jumps are the compiler's (the same pattern in all runs), so a ported shader has to be measured itself. PC: all within 5 %.
Precision with 4 lights: x0.977 and x0.896. PC: medium is x1.02 to x1.07 there, so its pack keeps full precision.

### 4.8 Recording (`record`) [2]

Nanoseconds a draw on the Quest: nothing changes 173, push constants 202, with a set 258, with 3 pushed descriptors 567, with a pipeline 428, with four dynamic states 353; one indirect call for 1000 draws 13 us in all.
On its GPU a pipeline a draw costs x1.22, push constants x1.12, a set or pushed descriptors x1.03. PC [1]: 37, 65, 81, 153 (pushed), 455 (pipeline).
Dynamic rendering draws as fast as render pass objects on both, and costs 23 instead of 11 us of CPU for an empty pass on the Quest.

## 5. `probe_pipelines`, `probe_shaderforms`: programs and pipelines

### 5.1 Making them

    python -B Misc/quakevr/vulkan/probe/run_pipelines.py --on quest --set quest3 --threads 4 --cache cold,warm     (--salt 7,7: the driver's own cache)

| All programs of a set | Cold | From our file |
|---|---|---|
| Quest, 326 of the Quest's set, 4 threads [2] | 24.0 to 26.8 s, median 184 to 221 ms each | 0.08 s, 326 of 326 hits, read in 6 ms |
| Quest, 1 and 6 threads [1] | 79 s; 20.4 s | 0.29 s; |
| PC, the same, 8 threads [2] | 14.2 to 16.7 s | 0.15 s |
| PC, 296 of the PC's set, 8 threads [1] | 11.2 to 19.8 s; the slowest program 2.7 s | |

- All of them become pipelines on all three drivers [1]; the Quest's set was made again on Quest and PC [2].
- Quest: with a `VkPipelineCache` object a state variant of a known program costs 0.7 to 0.9 ms; without one a full compile [1]. PC: blending and depth write cost 0.62 to 0.80 of a compile unless dynamic; samples, cull and compare nothing [1].
- `VK_KHR_pipeline_binary` works and gains nothing [1]. lavapipe ignores the cache [1]. Compiling GLSL on the headset: 370 shaders in 1.7 s on 4 threads [1].

### 5.2 Settings: constants, `#if`, branches

    python -B Misc/quakevr/vulkan/probe/shaderforms_pack.py
    python -B Misc/quakevr/vulkan/probe/run_probe.py shaderforms --on quest --timeout 170 -- --shader=world --only=draws,programs,pictures

| World with the preset's features off (Quest, one view of 1680x1760) | Instructions | Compile | GPU |
|---|---|---|---|
| `#if` | 2877 | 177 ms | 1081 us |
| Specialisation constants | 2871 | 316 ms | 1104 us, x1.021 |
| Constants set offline and folded (spirv-opt) | 2929 | 115 ms | 1107 us |
| Uniform branches, none taken | 7649 | 449 ms | 3435 us, x3.18 |

- A single setting as a branch costs x1.00 (caustics, carving) to x2.4 (skin detail) [1]: read from a block only what changes at run time and stands near x1.
- With features on, the Quest's compiler moves tens of percent by spelling (15 to 22 ms for the same model shader) [1]. PC: constants and `#if` within 1 %, branches x1.9 to x2.1 [2].

### 5.3 spirv-opt

`python -B scratch/probe/tools/pipe_crash_bisect.py` runs prefixes of `-O`'s passes over 'alias depth', vertex stage: from pass 16 on, `ssa-rewrite`, NVIDIA's compiler crashes; spirv-val finds nothing. On the Quest `-O` saves 11 to 14 % of
the compile time and no GPU time [1].

### 5.4 Varyings

`python -B scratch/probe/tools/check_varyings.py`; the layer's words: VUID-RuntimeSpirv-Location-06272, on the Quest only. Location * 4 + component must stay below 108. 102 worlds, models and waters of the Quest's set reach past that, up to 120, and none has more than 52:
floats must share locations (`component =`), and the pack tool should refuse what reaches further. The driver takes them all the same, so without the layer nobody hears of it. Until it is fixed `pipelines` and `shaderforms` report NOT OK there under the layer.

## 6. `probe_rules`, `probe_hello`, `probe_mixed`: right or wrong

    python Misc/quakevr/vulkan/probe/run_probe.py rules --on windows,quest,linux --repeat 3          (--validate-all: under the layer everywhere)

PC 183 checks, Quest 192, none failed; lavapipe 173, two known failures (no blit into B10G11R11; its timestamps take two queries even outside a pass of two views). All [2]. A section's name is in brackets: `-- --only=rows`.

- **Rows** (rows, gl): a positive viewport keeps GL's row 0 at the bottom; GL's CW is `COUNTER_CLOCKWISE`. A flipped pass is the exact mirror: negative height, mirrored viewport and scissor, `CLOCKWISE`, `gl_FragCoord.y` and `dFdy` turned.
  An edge through pixel centres lands one row over.
- **Depth** (depth, bias): reversed depth, depth ranges and clamping work in D16, D24_S8, D32F, D32F_S8. The bias has GL's formula and sign; on the Quest 96 of 96 cases equal GL ES bit for bit. Decals with offset (1, 1) lie wholly before.
- **Clip planes** (clip): every distance that a shader writes cuts; writing 1 switches a plane off. The Quest's GL ES cuts by written distances too, enabled or not.
- **Shaders** (flat, builtins, attributes, prepass): `VK_EXT_provoking_vertex` last = GL's flat; `gl_InstanceIndex` includes the first instance; a missing attribute is (0, 0, 0, 1) from a 16 byte buffer of stride 0.
  Equal depth in a prepass needs `invariant gl_Position` (136 pixels lost on the PC without; none on the Quest and lavapipe).
- **Table** (table, unbound): an index that is the same in a draw needs no `nonuniformEXT`, also in multi-draw. Empty places are harmless if nothing reads them; a null descriptor (`nullDescriptor`) reads 0, alpha too. `texelFetch` without a sampler needs `GL_EXT_samplerless_texture_functions`.
- **Stencil** (masks): `vkCmdClearAttachments` ignores the write mask and the scissor: a masked clear is a draw. (depthread): sampling the depth while testing it read-only works, with STORE_OP_NONE.
- **Copies** (blits, resolves, srgb): colour resolves are the mean; a UNORM view of an sRGB image stores values as they are; the Quest needs one resolve mode for depth and stencil.
- **Viewports** (viewports): `gl_ViewportIndex` from the vertex shader works on all three (no Quest may rely on it: DECISIONS.md, 4).
- **Queries** (timestamps): a timestamp in a pass of two views takes two queries, the second is 0. A statistics query there must not be waited for on the Quest: its second place never comes. A tick is 52.08 ns there.
- **Limits** (device, formats): 32 pushed descriptors on all three; push constants 256; sets 7 on the Quest; no 24-bit format; samples 1 2 4 on the Quest, 1 2 4 8 on the PC, 1 4 8 on lavapipe; the Quest filters no D32F_S8.
- **Rates** (rates): the texel is log2(width) * 4 + log2(height); the image counts only with the second combiner on REPLACE; its texels are 8x8 on the Quest, 16x16 on the PC.
- `hello` tests the base itself: timestamps, races on purpose, transient memory (0 bytes committed on the Quest). The layer reports races between shader accesses only with `VK_LAYER_SYNCVAL_SHADER_ACCESSES_HEURISTIC=1` (0 of 3 without, 10 of 10 with),
  and a race between two submissions only until the program asks for the timeline's value (50 of 50, then 0 of 50). `mixed` puts dispatches, passes and timestamps in one command buffer in 43 orders: right on all three.

**The layer on a device without an app:** `--validate-all` loads Khronos' Android layer from `/data/local/tmp/qvrprobe/layer` by hand (`HeadsetLayer` in probe_base.cpp); no property or setting of the headset is touched. The core's own Quest build can do the same.

## 7. `probe_xr`: the runtime's images [2]

    python -B Misc/quakevr/vulkan/probe/run_xr.py --serial <adb's number>                          (--validation: under the layer; no times then)
    python -B Misc/quakevr/vulkan/probe/run_xr.py --serial <...> -- --only=map,steps,frames --unorm --repeats=30
    python -B Misc/quakevr/vulkan/probe/run_xr.py --serial <...> -- --only=frames --chain --unorm      (several starts: 7.4)

A small app (`com.quakevr.vkprobe`, debug key) that the script builds, installs, wakes the headset for, reads and uninstalls. Quest 3, Horizon's runtime "Oculus 210.222.0", an instance and a device of Vulkan 1.1 made by the runtime.
30 checks, 16 deliberate faults (75 s), 0 errors of the layer, which sees the runtime's own calls here. `runtime.txt` beside the results has the runtime's 75 extensions with versions, its 71 formats, and the Vulkan extensions it adds to ours.
Each table of times has the first kind twice (x0.998 to x1.003 with `--unorm`) and once with a quarter more arithmetic, which must come out dearer in nine rounds of ten (x1.13 to x1.18).
A swapchain that a runtime refuses is named and what needs it left out; `-- --refuse=<part of its name>` or `=all` tries that.

**Extensions.** There: `XR_KHR_vulkan_enable2`, `XR_FB_foveation` with `_configuration` and `_vulkan`, `XR_FB_swapchain_update_state` with `_vulkan`, `XR_FB_composition_layer_image_layout`, `XR_META_vulkan_swapchain_create_info`.
Not there: `XR_KHR_swapchain_usage_input_attachment_bit`, `XR_MND_...` the same, `XR_KHR_vulkan_swapchain_format_list`, `XR_META_foveation_eye_tracked`. It names Vulkan 1.0 to 1.2 as what it takes; a 1.3 instance works too. No B8G8R8A8_SRGB, but R8G8B8A8 as SRGB and UNORM.

### 7.1 Formats (`srgb`, `shown`)

| Swapchain, one step | No foveation | Medium | Memory of an image |
|---|---|---|---|
| UNORM | 3926 us | 3440 us | 23,877 KiB |
| sRGB, sRGB view | x0.996 | x0.998 | 23,877 |
| **sRGB, mutable**, UNORM view | **x1.12 to x1.15** | **x1.13 to x1.16** | 23,109 |
| sRGB, mutable, sRGB view | x1.12 to x1.15 | x1.14 to x1.15 | 23,109 |
| sRGB, sRGB view, written by a finish from an image of ours in the tile | x1.11 | x1.08 | 23,877 |
| An image of ours, mutable, its two formats named / not named | x1.00 / x1.12 to x1.15 | x1.00 / x1.14 to x1.15 | 23,872 / 23,104 |

- It is the flag, not the view: a mutable image whose formats aren't named has no compression (the 768 KiB less), and this runtime has no extension to name them by.
- **The runtime makes its UNORM images mutable itself, with exactly UNORM and sRGB named, and shows them as sRGB**: 128 stored gives 160.2 on the screen's picture (`screencap`) from a UNORM and from an sRGB swapchain alike; 188 stored, the deliberate fault, gives 204.9.
  So the game's values can go into a plain UNORM swapchain. That is this runtime's habit, not OpenXR's rule: other runtimes take UNORM for linear.
- 0.5 through a UNORM view of an sRGB image is stored as 128, through an sRGB view as 188.
- Copying from the images (`XR_SWAPCHAIN_USAGE_TRANSFER_SRC_BIT`) costs nothing (x1.001): every image has that usage and the sampled one, asked for or not.

### 7.2 The density map (`map`, `centre`)

- R8G8_UNORM, 53x55 for 1680x1760 (a texel is 32x32), **two layers**, usage density map alone, one for each of the 3 images. A render pass of both layers takes it: one hardware pass, tiles of 864x224 of both layers.
- **Each layer has its own centre**, where that eye looks straight ahead: left 0.628 of the width (straight ahead 0.621), right 0.371 (0.379); 0.445 of the height from the top (0.403; a row of tiles is 0.13).
  An eye a pass the same (right 0.343, larger tiles). The deliberate fault, the left eye's layer for both, puts the right one's at 0.628.
- **A tile has one density, and tiles are large**: with one step there are two columns of them, so both eyes get the same rows and 38 % of the picture stays fine at level high; with tiles of 96x224 it is 15 %. Making the tiles smaller on purpose gains nothing (UNORM x1.014 and x1.19, mutable sRGB x1.00 and x1.14).
  Steps make them smaller anyway: at level medium a second step costs less than nothing (7.3).
- **Upside down is right**: the same rows are fine with a negative and a positive viewport height, and a pattern moved 15 degrees up lies in earlier rows with both (0.318, 0.445, 0.572 for up, none, down).
- Subsampled images work, by `additionalCreateFlags`. Level high, against plain ones: **UNORM x0.962**, an eye a pass x1.14 where plain ones take x1.17; mutable sRGB, which isn't compressed, x0.90, and x1.07 where plain ones take x1.15. What the compositor pays for reading them wasn't measured.

### 7.3 Steps in the runtime's image (`steps`)

UNORM swapchains, both eyes in one pass, 3 starts of 30 rounds. Each column against its own first line, which takes x1, x0.88 and x0.75 of the time without foveation:

| | No foveation | Medium | High |
|---|---|---|---|
| One step (3845 us at 545 MHz) | 1 | 1 | 1 |
| The same, the image has the input attachment usage | x1.000 | x1.000 | x1.000 |
| Two steps: the smoke reads the depth | x1.119 | x0.968 | x1.133 |
| A finish that reads the runtime's image | x1.105 | x0.951 | x1.117 |
| A finish that reads an image of ours in the tile | x1.107 | x1.076 | x1.072 |
| Three steps, reading the runtime's image | x1.215 | **x1.037** | x1.217 |
| Three steps, reading an image of ours | x1.217 | x1.181 | **x1.174** |

- **Which form is faster depends on the level**: the runtime's image at medium, an image of ours at high, no difference without foveation. In the runtime's image a chain gains nothing from high over medium (7.4).
  Likely because of the tiles, each of which has one density: 864x224 with one step, 576x320 with more in the runtime's image, 288x448 with an image of ours beside it. [b]
- Both forms give the same picture, one pass or an eye a pass (compared without foveation). The usage bit costs nothing and the image keeps its compression (the same memory).

### 7.4 One pass of both layers, or an eye a pass (`frames`, `--chain`)

UNORM swapchains, 20 to 30 rounds a start; twins x0.995 to x1.003. One pass, against one pass without foveation (which takes the same with both forms of the finish):

| One pass | Medium | High |
|---|---|---|
| One step | x0.88 | x0.75 |
| Three steps, the finish reads the runtime's image | **x0.75** | x0.75 |
| Three steps, the scene in an image of ours | x0.85 | **x0.72** |

An eye a pass, against one pass of the same form and level:

| An eye a pass | Foveation off | Medium | High |
|---|---|---|---|
| One step (8 starts) | x1.05 to x1.06 | x1.14 to x1.16 | x1.17 to x1.18 |
| Three steps, the runtime's image: in 4 of 8 starts of the app | x1.00 | x1.31 to x1.32 | x1.14 |
| the same, in the other 4 | x1.14 | x1.46 to x1.47 | x1.25 |
| Three steps, an image of ours: in the first 4 | x1.00 | x1.03 | x1.09 |
| the same, in the other 4 | x1.14 | x1.13 | x1.19 |

- With three steps a whole start of the app is of the one kind or the other, for both forms alike, whatever the clock: compare over several starts, never by one. The difference is about the second eye's loss of 4.5; why it is sometimes spared isn't known. One pass doesn't jump and is never slower.
- In mutable sRGB images, which aren't compressed, with one step: x0.95 to x0.97, x1.12 to x1.14, x1.13 to x1.16.

## 8. The 1.1 device, and other headsets [1]

    python -B Misc/quakevr/vulkan/probe/run_probe.py hello --on quest --serial <adb's number> --device11       (then rules, mixed, passes, shaderforms)
    python -B Misc/quakevr/vulkan/probe/run_pipelines.py --on quest --serial <...> --set quest3 --threads 4 --device11 --cache cold,warm
    python -B Misc/quakevr/vulkan/probe/run_xr.py --serial <...>                       (is a 1.1 device already)
    python -B Misc/quakevr/vulkan/probe/compare_runs.py passes quest quest11 --missing 11           (what does the second run lack?)

- `--device11` asks for Vulkan 1.1, takes 13 extensions by name and one of the three that bring store operation NONE, their features by their own structures, their functions by name with KHR, EXT or none, and shaders as SPIR-V 1.3. On an Adreno 650 it is chosen by itself. What a device lacks ends as `skipped: ... lacks <name>`;
  `--lacking=<extension>,...` tries that on a device that has it.
- With two headsets connected nothing runs without `--serial` (or `ANDROID_SERIAL`).
- Quest 3, 1.1 against 1.3: hello 44 of 44 checks and faults, mixed 86 of 86, rules 255 of 257 (these three under the layer), passes 159 of 170. What is missing needs dynamic rendering, the viewport's index from the vertex shader, or the extension that hides samples. `passes`' GPU times agree within 0.5 %.
  Pipelines: 326 of 326 made, 25.9 s cold, 0.08 s from our file. Under the layer: no errors but the known one of 5.4. PC and lavapipe the same.
- The Quest 3 updated its system during the work; its Vulkan driver stayed the same (810c66ce, 1.3.295).
- The Quest Pro's `maxFragmentInputComponents` is 112 as well (read from its driver, note 4 in mail/B5.md). What to run there first: section 7, since its runtime may offer other extensions, then the lines above.

## 9. Unknown

- Everything on the Quest Pro and the Quest 2: the probes are ready for them and have never run there.
- The real scene: how many triangles an eye the Quest draws in the hub and in ad_magna, and so which side of 4.1's crossover they are on; what the table costs in the ported world.
- What the compositor pays for: its own time with subsampled or uncompressed images. Whether another runtime than Horizon's shows a UNORM swapchain as sRGB.
- The headset worn: clocks between 285 and 690 MHz were seen, also in runs under the layer. CPU clocks weren't controlled, so compile times are for a sleeping headset.
- Whether shading rates look good enough, and how they behave with MSAA and heavy blending.
- Why a chain in the runtime's image gains nothing from level high (7.3), and whether the Quest Pro's tiles turn the choice of form again.
- Why the second eye loses LRZ, and why in some starts of the app it doesn't; why `-O`'s module crashes NVIDIA; why lavapipe crashes with several of `passes`' variants in one command buffer (not found by `mixed`: run one a submission).
- The game's own pipeline states: the sets have plausible ones. Hitches from pipelines made in play.
- AMD, Intel and Mesa on real hardware; a desktop GL reference on the PC for section 6 (the reference is GL ES, on the Quest and on lavapipe's Mesa).
