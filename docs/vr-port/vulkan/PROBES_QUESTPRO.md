# What the probes measured on the Quest Pro (2026-12-26)

The probes of [PROBES.md](PROBES.md) on the author's Quest Pro (Adreno 650, driver 274d25476a, Vulkan 1.1.295, always the 1.1 device), beside the Quest 3's numbers from there, which stand **in brackets**. What the driver offers: [CAPS.md](CAPS.md).

    export ANDROID_SERIAL=<adb's number> QUEST_LOCK_FILE=<a lock file of its own>
    python -B Misc/quakevr/vulkan/probe/run_probe.py passes --on quest --device11 --repeat 3 -- --repeats=20 --only=chain
    python -B Misc/quakevr/vulkan/probe/run_probe.py pro --on quest --device11 --repeat 3 -- --only=samples,uber,pushes

**One worker's runs.** A second one read them against the raw files; his own repeats failed, because the headset hung before them (section 8). Medians of 3 runs of 20 rounds unless noted, asleep on USB, battery 72 to 84 %, 19 to 22 C.
GPU at 587 MHz, its highest; single rounds at 305 in the cheap runs of `views` and in one run each of `rate` and `lrz`. The runs' ratios on the GPU differ by 0.7 % at most, **the cost of pushed descriptors by 12 %**. "x1.20" is time against the plain way.
Under the layer `hello`, `rules`, `mixed` and `passes` give no validation error; one check of `passes` fails (section 8).

## 1. What is different here

| | Quest Pro | Quest 3 |
|---|---|---|
| **Pushed descriptors are dear on the CPU**: a draw with push constants and three pushed textures | **3.4 to 3.8 us** | 0.57 us |
| **A big shader costs far more than its share**: the world with all features off, with all on (no data for them) | 3.5 ms, **31 ms: x8.8** | 1.1 ms, 3.5 ms: x3.2 |
| **Settings behind uniform branches**, none taken: world, models | **x9.3, x22** | x3.18, x8.44 |
| Medium precision gains nothing | x1.007 | x0.917, x0.910 |
| One pass of both eyes, in images of ours, up to 345,600 triangles an eye | never loses: an eye a pass x1.00 to x1.14 | loses from ~170,000 with the map |
| The texture's index from the vertex shader, no arithmetic beside it | x1.01, no trap | x1.91 |
| Shading rate image | not there | x0.59 |
| All 326 pipelines cold, 4 threads; from our file | 60 and 61 s; 0.20 and 0.25 s | 24 to 27 s; 0.08 s |

## 2. One pass of both eyes, or an eye a pass (`chain`)

An eye a pass against one pass of the same kind:

| Triangles an eye | One step | with the map | Three steps | with the map | One step, one pass, us |
|---|---|---|---|---|---|
| 9,600 | x1.085 (x1.17) | x1.144 (x1.31) | x1.069 (x1.26) | x1.138 (x1.41) | 5964 |
| 38,400 | x1.050 (x1.10) | x1.091 (x1.21) | x1.039 (x1.20) | x1.091 (x1.32) | 6724 (2753) |
| 86,400 | x1.028 (x1.05) | x1.051 (x1.12) | x1.020 (x1.16) | x1.054 (x1.24) | 7617 |
| 153,600 | x1.025 (x1.05) | x1.030 (x1.07) | x1.019 (x1.15) | x1.034 (x1.19) | 8540 |
| 345,600 | x1.014 (x1.01) | x1.004 (x0.95) | x1.011 (x1.12) | x1.008 (x1.06) | 11260 |

At 38,400: three steps x1.161 of one (x1.137), the map x0.874 (x0.864). The second eye keeps LRZ: 3.08 million fragments, the first 3.09 (4.63 against 3.09). In the runtime's images it is open: section 7.

## 3. Steps, breaks, loads, samples

- **Finish**, against none, in the tile and as a pass from memory: RGBA8 x1.149 and x1.117 (x1.099 and x1.194), R11G11B10F x1.152 and x1.148, **RGBA16F x1.202 and x1.257**. So the tile wins with RGBA16F alone. Smoke that reads the depth: x1.054 in the tile, x1.065 from memory.
- **Pass broken once x1.32** (x1.39), with the depth copied x1.41 (x1.52), three times x1.25 (x1.80). The second part shades again what the first had hidden: 7.58 instead of 6.18 million fragments. Opaque draws over two subpasses x1.23 to x1.65.
- Depth loaded x1.004 (x1.31), but the probe loads a depth that an empty pass had only cleared: LRZ is on behind such a load, and that is all it shows. What was drawn before a break rejects nothing, so **the rule against breaking the pass stands**. Depth stored x1.03, colour loaded x1.05.
- MSAA in the tile 2x x1.16 (x1.15), 4x x1.46 (x1.40); with the map x1.01 and x1.27; through memory x1.28 and x1.70.
- Density maps in images of ours: circles x0.88 (x0.86), a tight map x0.68 (x0.75); an eye a pass x0.95 and x0.74. A map of ones x1.008 (x1.056). Upside down x0.89.
- LRZ: PROBES.md's list 4.4 holds line for line; each killer costs x1.77 to x1.80 (x1.72). A depth pass before x1.05 to x1.15.

## 4. Textures and precision (`table`, `precision`)

Against a set a draw, arithmetic 0 / 24 / 96:

| | Quest Pro | Quest 3 |
|---|---|---|
| Table, index in a push constant | x0.76 / 0.91 / 1.00 | x0.89 / 1.02 / 1.17 |
| Table, index from the vertex shader | x1.01 / 1.02 / 1.02 | x1.91 / 1.25 / 1.02 |
| Table, index read from a buffer | x0.79 / 0.96 / 1.01 | x1.42 / 1.52 / 1.17 |
| Layers of one array | x0.78 / 0.89 / 1.00 | x0.87 / 1.04 / 1.02 |

**No form is a trap here.** Medium precision: x1.008 and x1.007, with 4 lights x1.004 and x1.002.

## 5. Settings and big shaders (`shaderforms`)

- World, features off, one view of 1680x1760, `#if` 3532 us: **specialisation constants x1.009** (x1.021), set offline and folded x1.017, uniform branches x9.3. Models: constants x0.995, branches x22.
- **One setting as a branch, not taken:** bump x4.6, occlusion x3.3, retro light x2.2, parallax x2.1, detail x1.5; carving, plain light and caustics x1.00 to x1.03.
- The instructions go from 2882 with the features off to 7573 with all. That the program no longer fits a cache is a guess [b].
- All features with made-up data for them: world 126 ms, models 0.23 to 0.42 s by the form. That is far beyond any frame and a hint, not a forecast: the ported shaders have to be timed with the settings of level 2.
- **Not to be relied on** (two rounds, runs marked NOT OK for an argument that the section doesn't know): the models' data above, and the world with lights, 107 ms with its features off by `#if`, constants x0.47 of that.

## 6. Recording (`record`, `pro --only=pushes`)

us a draw on the fastest core, beyond a draw with push constants alone (0.15); up to 12 % off from run to run:

| What a draw gets | Pushed | A ready set | A set written on the spot |
|---|---|---|---|
| 1 texture | 1.2 to 1.3 | | |
| 3 textures | **3.0 to 3.3** | **0.07** | 0.49 |
| 8 textures | 8.0 to 8.8 | 0.08 | 0.82 |
| 3 storage buffers | 4.2 to 4.6 | 0.07 | 0.36 |
| 8 storage buffers | 11.4 to 12.3 | 0.08 | 0.69 |
| 3 uniform buffers | 0.9 | 0.07 | 0.21; one set with other offsets 0.67 |

- About 1.0 us a pushed texture and 1.4 a storage buffer; an update template changes nothing. 300 draws with three pushed textures take 1 ms, with 8 pushed buffers 3.5 ms. On the GPU a push costs what a set does.
- Push constants, sets, pipelines and dynamic states cost what they do on the Quest 3 (0.20, 0.27, 0.35, 0.31 a draw).
- **The same section on the Quest 3 and the PC** (2026-12-26, medians of 3 runs, us a draw beyond a draw with push constants alone):

| | PC (RTX 4090) | Quest 3 |
|---|---|---|
| 3 storage buffers pushed, layout of 3 | 0.04 | 0.65 |
| a set written on the spot, layout of 3 | 0.15 | 0.64 |
| 3 storage buffers pushed, **the game's layout of 27** | **0.04** | 1.25 |
| one of the three pushed, the others stay | 0.01 | 1.02 |
| a set written on the spot, layout of 27 | 0.13 | **0.70** |
| allocated from a pool and written | 0.17 | 0.88 |
| a ready set | 0.02 | 0.10 |

  On the Quest 3 a push pays for the size of the layout, not only for what is pushed. So decision 8: the PC pushes, every Quest has sets of its own. The layout of 27 hasn't run on the Quest Pro.

## 7. The runtime's images (`probe_xr`)

Runtime "Oculus 210.175.0". Three starts: one with mutable sRGB images and 20 rounds, two with `--unorm` and 40. **The first start is an outlier that nobody has explained**: one pass without foveation 11400 us, then 6934 and 6877. The clock (490 and 525 MHz) and the kind of image make up about 12 % of that. Below 10 % nothing here is settled.

- **One swapchain of two layers gets one density map of two layers**, 45x50 for the **1440x1584** that it recommends for an eye, one for each of the 3 images; one hardware pass. Right in a flipped viewport too.
- **Each eye has its own centre, but the tiles blur it.** Straight ahead is 0.621 and 0.379 of the width. With the tiles as they come (384x176) the fine parts' middles are 0.533 and 0.346, so the left eye's lies 0.09 of the width beside it; with small tiles of 96x64, made on purpose, 0.612 and 0.387. An eye a pass (480x288): 0.666 and 0.333.
- Extensions and formats that we use as on the Quest 3: R8G8B8A8 as sRGB and UNORM, no B8G8R8A8_SRGB; the input attachment usage by `XR_META_vulkan_swapchain_create_info` alone; no eye tracked foveation.
- **A UNORM swapchain is shown as sRGB here too**: 128 stored gives 128 on the screen's picture from both kinds, 188 gives 187. (Several pictures late in a run were black, for a reason unknown; these are from the others.)
- Mutable sRGB costs x1.04 to x1.06 (x1.12 to x1.16) and has no compression (17,829 instead of 18,325 KiB).

| Against one pass, one step, of the same level | Start 1 | 2 | 3 |
|---|---|---|---|
| Three steps, no foveation: reads the runtime's image / ours | x1.18 / 1.18 | x1.22 / 1.24 | x1.20 / 1.24 |
| Three steps, medium: the same | x1.19 / 1.16 | x1.13 / 1.14 | x1.14 / 1.14 |
| **An eye a pass**, one step: off | x1.03 | x1.05 | x1.06 |
| medium | **x0.97** | **x0.92** | **x0.94** |
| high | x1.04 | x1.07 | x1.07 |
| One pass against no foveation: medium, high | x0.89, x0.84 | x0.87, x0.74 | x0.85, x0.75 |

- The rounds of the steps at medium scatter from x0.95 to x1.34: the Quest 3's gain from reading the runtime's image (x1.04 against x1.18) doesn't show, which isn't proof that there is none.
- **One pass or an eye a pass in the runtime's images is open.** At medium an eye a pass won in all three starts. Whether its picture is coarser there wasn't measured; at high it has more fine area (36 % against 24 and 30).

## 8. Failures and odd things

- **A GPU that hangs takes the whole headset with it.** It hung while a game test with OpenGL ran (by the order of events, not proven). After that adb and plain files answered, `dumpsys` and `pm` did not, the GPU stood at 99 %, and a probe started then couldn't be killed.
  Only a restart by hand helps. `run_probe.py` now starts nothing when the system doesn't answer.
- **Today's OpenGL game hangs this GPU inside single draws of the world's shading programs** (with a `glFinish` between draws; one took 609 and 1207 ms, then the context was lost; the models' 4 s seen at first were the CPU making shaders, their draws end). Depth-only programs of the same vertex shaders, the culling compute's output and a tiny test program are fine. A constant fragment colour ran 9 s at 72 FPS and hung then. The cause isn't known; the suspects, by reading only, are the motion output that these programs write without a draw buffer for it (weaker now: the models write it too, unharmed), the clip distances, the vertex shader and the indirect draw. So until it is found: a Vulkan form that was drawn for a few seconds here proves nothing, give each 30 s and look at the picture; and a pipeline whose pass has no motion attachment takes a variant without that output.
- **In the one hang whose kernel log was read the GPU never ends**: page faults from the game's process for over an hour, the addresses marching up at 10 MB/s far outside all memory and round again after 2^35 bytes. That fits a program that ran off its end (not proven), not a slow draw. So after a hang read the kernel log: marching faults mean a runaway, a reset about 10 s after the first late fence with no faults a draw that was too long.
- **Never stop an app whose GPU may be stuck**: seven apps stopped after the driver's reset were survived, the one stopped 0.5 s after the first late fence, before any reset, took the system down (one case). Let it run on, at most 45 s.
- **All 18 forms of the model shader with data in one submission never finish**: no end after 20 s, twice of two, although each alone takes at most 0.42 s and all together 3.4 s. The cause isn't known. The 18 forms of the world end. So keep the submissions short on this chip.
- `density: a map for each eye, tight circles, plain images` fails in every run: the fine parts lie 0.036 of the width apart where 0.05 is asked. A tile of 384 has one density, too coarse for so tight a map; the wider circles pass. The threshold is for the Quest 3's tiles.
- 102 of 315 programs reached past the limit of varyings, as on the Quest 3; the driver took all 326, the layer named the fault. Since B5 none does (the most is location 17).
- The driver keeps no cache of its own (the same 326 again: 64 and 67 s). With a `VkPipelineCache` a state variant takes 1.0 to 1.2 ms, without one a full compile. 1 thread 218 s, 6 threads 48 s.
- **The faults that others reported were not seen in small cases** (table in CAPS.md). The unfinished submission above is a fault with big shaders on this very driver, so nothing is cleared for big programs.

## 9. Not measured

- **The design's own form in the runtime's images**: three steps, one pass against an eye a pass, at every level (`run_xr.py -- --only=frames --chain --unorm`, three starts). First thing to run when the headset is back.
- What the layout of 27 costs here (`pushes`; the Quest 3's numbers are in section 6). It decides nothing any more: a push was the dearer way in the small layouts already.
- A second worker's repeats of: pushes, `record`, world with single branches, the runtime's images.
- How coarse medium foveation is, one pass against an eye a pass. The headset worn. Nothing here ran on a Quest 2.
- The world with lights and the models with data, in runs that end ok (`--shader=world_lights --only=draws --alone`, without `--compiles`).

Raw data: `F:/QVR-Work/questpro/out/` (one file a run, with its command and the headset's state before and after), `F:/QVR-Work/questpro/probe/results/`.
