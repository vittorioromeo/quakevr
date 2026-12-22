# TEMPORAL: the log (archived 2026-12-22)

The whole document as it stood: the research and design of 2026-09-26, then each stage as it was built (TAA 2026-10-16; Reflex, DLSS and Frame Generation 2026-12-01; pacing 2026-12-20), with every source link.
The live document is [TEMPORAL.md](../TEMPORAL.md).

# Temporal anti-aliasing and temporal upscaling (TAA, DLSS/DLAA, FSR): scope and design

Status: research and design only, nothing implemented. Written 2026-09-26 against branch `vr-cleanup`
(after round 20). Stage (1) of the agreed plan, FSR 1/NIS spatial upscaling and fixed foveated VRS, shipped in round 20
(`vr_upscale`, `vr_foveated`; `vr_upscale.cpp`, `vr_foveated.cpp`), and stages (2) and (3) are still not built; this document scopes stage (2), motion vectors and camera jitter with our own TAA, and stage (3), DLSS/DLAA
through OpenGL-to-Vulkan interop with FSR as the fallback. It also answers the licensing question as far as research
can. It is not legal advice.

Reference machine: Quest 3 over Virtual Desktop (VDXR or SteamVR), RTX 4090, eye images 3292x3524 (11.6 Mpx an eye,
23.2 Mpx a frame), 120 Hz (8.33 ms a frame).

Contents:

1. Summary and recommendation
2. Findings (with sources)
3. Licensing
4. How the eyes are rendered today (the parts that matter)
5. Design: motion vectors
6. Design: jitter
7. Design: our TAA (the validation step)
8. Design: the upscaler slot in the eye pipeline
9. Design: the DLSS path (interop module)
9a. Design: flat-screen DLSS and Reflex + Boost on PC (2026-11-30)
10. Staged plan and effort
11. Risks
12. Open questions for the author
13. Sources

## 1. Summary and recommendation

- **DLSS has no OpenGL API**: NGX supports D3D11, D3D12, Vulkan and CUDA only, and NVIDIA's guide leaves
  cross-API interop to the application. So we need an OpenGL→Vulkan (or →D3D12) interop layer. That is well-trodden
  ground: `GL_EXT_memory_object_win32` + `GL_EXT_semaphore_win32`, with Vulkan allocating and GL importing. It is
  about a round of work, and FSR 3.1's Vulkan backend can reuse it.
- **Licensing**: we **must not ship** `nvngx_dlss.dll`, NVIDIA's static NGX library or NVIDIA's headers as part of the
  GPL engine. NVIDIA's own GPL-2 Quake II RTX declined DLSS for this reason. There are two precedents for doing it
  anyway, both with the proprietary part kept outside the GPL distribution: Quake: Ray Traced (vkquake-rt) ships
  DLSS as a **separate optional renderer DLL** and has the **user download `nvngx_dlss.dll`**, and Blender 5.3
  **loads the driver's NGX at run time** with a user-supplied DLSS DLL and no official builds carrying it. Private use
  raises no issue at all, because the GPL's conditions apply to distribution. Details are in section 3.
- **Recommended plan**:
  1. (2a) Motion vectors, with a debug view and a reprojection test (1 round).
  2. (2b) Jitter plus our own TAA at native resolution, replacing MSAA as an option (1 round, then about half a
     round of tuning on the HMD).
  3. (2c) Split the eye into a render size and a display size, which is the temporal-upscaler slot (half a round).
  4. (3a) The interop helper `qvr_dlss.dll` with the DLSS backend. Build it from our own MIT-licensed source plus
     NVIDIA's header-only loader (DLSS SDK 310.9.1+), load it at run time, and publish it as a separate optional
     download with a user-supplied `nvngx_dlss.dll` (1–1.5 rounds).
  5. (3b, optional) FSR 3.1 through the same helper, built as a separate MIT `qvr_fsr.dll` that can ship with the
     engine (half a round to 1 round).
- **Reality check on speed**: DLSS's cost depends on the output size, and our output is two 11.6 Mpx eyes. From
  NVIDIA's own table (RTX 4090, 4K output), the transformer presets cost about 1.1–1.7 ms per 4K frame, so roughly
  **3–4.7 ms per VR frame** for both eyes, against an 8.33 ms budget. On a Quake scene this is a **quality feature**
  (DLAA instead of MSAA, or a higher internal resolution), not a speed-up. Our TAA should cost about 1 ms per frame.
  Measure both against 4x MSAA with `vr_profile`.

## 1a. Status (2026-10-16): stages 2a and 2b, first cut (`Quake/vr/vr_temporal.cpp`)

What landed, and where it departs from sections 5-7:

- **Motion vectors** (5): uv one frame ago minus uv now, unjittered. Not a separate motion pass with `GL_EQUAL`
  (section 5.2): the shading passes write a second colour output (`out_motion`, `QVR_TEMPORAL_FS_OUTPUT` in
  `vr_glsl.h`) into a **motion target** (RGBA32F, colour attachment 1 of the eye's scene framebuffers: xy the motion,
  z the fragment's depth, w the eye's stamp). The stamp means no clear; the depth check rejects a texel overdrawn later
  by something opaque, which was section 5.2's reason against an MRT. The attachment follows the eye targets when they
  are made anew (a dynres step, a Render Scale change, VR started again): `attach()` keys it by the targets' generation
  (`stereo::eyeTargetsGeneration`) as well as the GL names, which a remade set may be given back unchanged (2026-11-19:
  with Mesa it was, and TAA ran without motion after the first remake; `vr_temporal_attachcheck`,
  `Misc/quakevr/taa_attach_test.sh`). Writes are switched on (`glDrawBuffers`) for the
  opaque alias batches, the opaque world/brush shading and opaque liquids only. They stay on through all the alias
  batches: switching them per batch cost 2.3 ms a frame in combat_48.
  - **Alias models**: the vertex shader keeps each vertex's final world position in a slot of a buffer (bindings 13/14,
    two halves by frame, 1M vertices each; slots per entity in a side table). The previous position is therefore
    exactly what was drawn, whatever the vertex path: lerp, `r_lerpmodels 3` smoothing and rebuilt swings, hit
    reactions, dents, the recoil's zero blend, morphs, IQM bones. This is simpler and more exact than keeping last
    frame's instance data (5.3). An entity's first frame, a model change or a vertex count change has no previous
    slot, so it takes the camera's motion.
  - **Brush models**: the instance carries its previous matrix (`prevmat`). Only instances whose matrix changed write
    a vector; the rest take the camera's.
  - **Hands, weapons, body**: ordinary alias models, positions and view-projection both in world space, so head
    motion does not move them on screen.
  - **Camera motion**: in the resolve, from the depth and the eye's inverse view-projection.
  - **Sky**: like everything else, reprojected at its brush's depth; direction-only reprojection is not done.
- **Reactive mask** (5.4): OIT's stencil bit 2, plus bit 4 written around the heat haze and `VR_DrawSceneTranslucent`
  (the VR particles, beams, blood streams). It is read through `GL_DEPTH_STENCIL_TEXTURE_MODE` in a small mask pass.
  Liquids' motion texels carry a flag (weight 0.5 of the reactive weight); there is no previous-frame ripple state.
- **Jitter** (6): Halton(2,3), 8 phases, the same in both eyes, only while TAA resolves. It is applied to `r_matproj`
  in `R_SetFrustum` (`VR_TemporalProjection`), so the layers submitted to OpenXR keep the unjittered pose and FOV.
- **TAA** (7): one compute pass per eye (no shared-memory tile yet). It uses the nearest-depth velocity of the 3x3,
  Catmull-Rom history, rejection off screen or where the previous frame's depth (farthest of the 2x2) is nearer than
  expected (3%; 10% for a model's own vector), variance clipping in YCoCg, and a blend in a reversible tone curve's
  space. After it, a fullscreen pass copies the result into the scene with a limited unsharp mask (`vr_taa_sharpen`).
  It runs before the water warp, view blend, bloom and tone curve. The UI is never in it.
- **Resets** (7.4): a new map, a frame gap, a jump over 40 units, a turn over 25 degrees (teleport, respawn, snap
  turn), or a change of `vr_taa`/`vr_temporal_debug`.
- **Cvars**: `vr_taa` 0, `vr_taa_blend` 0.1, `vr_taa_clip` 1, `vr_taa_reactive` 0.6, `vr_taa_sharpen` 0.3 (all
  archived), and `vr_temporal_debug` 1 vectors, 2 mask/rejected, 3 reprojection test. The command
  `vr_temporal_error` prints the mean reprojection error. Menu: Graphics, "Temporal Antialiasing (TAA)" and "TAA
  Sharpening"; Debug, "Show Motion Vectors" and "Print Reprojection Error".
- **Not in this cut**: single-pass stereo (TAA is off while `vr_stereo_single` is on), MSAA together with TAA (the eyes'
  MSAA is off under TAA), mip bias, the 2c render/display split, and the eyeshot of the MV/mask textures (the debug
  views show them in the eyes instead).

Measurements (RTX 4090, mock eyes 2048², his cfg with MSAA off, `bench.sh` 2 x 600 frames paced 90 Hz; archive/ROUND22.md has
the details):

| | e1m1_fight GPU 3D | combat_48 GPU 3D |
|---|---|---|
| off | 2.88 ms | 3.90 ms |
| `vr_taa 1` | 3.39 (+0.51; +0.25 an eye) | 4.50 (+0.60; +0.30 an eye) |
| 4x MSAA (AA review) | 3.91 (+1.2) | 4.58 (+0.8) |

Reprojection test, static scene under head motion (computer room, `vr_temporal_debug 3`): the error of the previous
frame moved by the vectors against the current one is 1.13 (0-255 luma). Without moving it, the error is 2.56.

Images (frozen view, against a 32-sample reference): the error at geometry edges is 30.9 off, 13.5 with 4x MSAA and
14.4 with TAA without sharpening. Texture interiors are slightly better than off (0.58 vs 0.63). TAA without sharpening
is slightly softer than the reference (Laplacian 2.55 vs 2.68, off 3.60); sharpening 0.3 gives 2.86. Retro textures
keep their blocks. A swinging hand left no visible trail in the frame after it passed.

Section 12, the conservative answers taken for TAA:
- **4**: TAA stays an option, off by default; MSAA stays the default AA.
- **6**: reset on teleports and large snap turns (a one-frame aliased flash rather than a ghost).
- **7**: no previous ripple state; liquids lean on the reactive weight.
- **8**: the same jitter in both eyes; no decorrelated experiment.

Next: HMD tuning of 2b (ghosting on fast melee swings, the blend, clip and sharpening), then 2c (render/display split,
mip bias), then 3a (DLAA/DLSS through the interop helper) on the same inputs.

## 2. Findings (with sources)

### 2.1 DLSS SDK today

- **Releases**: the latest release of `NVIDIA/DLSS` is **310.9.1 (8 Sep 2026)**. Earlier: 310.7.0 (June 2026) and
  310.6.0 (April 2026, frame generation 5x/6x). 310.5.0 (Jan 2026) added presets L and M. The transformer model left
  beta in 310.3.0. [DLSS releases]
- **Presets and models**: "DLSS 4.5" is the second-generation transformer (presets **L, M**). DLSS 4's transformer
  is presets **J, K**. The guide (v310.6.0) defaults K for DLAA/Quality/Balanced, M for Performance and L for Ultra
  Performance, and says L and M are "peak performant on RTX 40 series and above". The old CNN presets are
  deprecated. [DLSS PG §2.4, §3.x; NVIDIA DLSS 4.5 news]
- **"DLSS 5"** is a different product: generative "neural rendering" of lighting and materials, not an upscaler. It
  launched in September 2026 on RTX 50 only, through Streamline/Unreal. It is not relevant here, and its runtime DLL
  in circulation is a leak (see 2.3). [NVIDIA DLSS 5 news; TechPowerUp]
- **APIs**: NGX supports D3D11/D3D12/Vulkan (1.1+)/CUDA. Streamline 2.x supports DX11/DX12/Vulkan 1.2+. **No
  OpenGL**. The guide says interop between APIs "must be handled by the game or application outside of the NGX SDK"
  (§5.2). [DLSS PG §2.2, §5.2; Streamline]
- **Inputs**:
  - Colour, depth (any single-channel format, e.g. R32F, or D24S8), and 16/32-bit motion vectors (low-res, with a
    scale).
  - Jitter offsets in render pixels in [-0.5, 0.5], with at least 16 phases (32+ preferred) and Halton recommended.
    The mode table gives 8 for DLAA, 18 Quality, 24 Balanced, 32 Performance and 72 Ultra Performance, which is
    `8·(display/render)²`.
  - Exposure: a 1x1 texture for J/K; L always auto-exposes. Optionally a pre-exposure and a "bias current colour"
    mask.
  - A project ID, and flags for inverted depth, HDR, and jittered or low-res MVs.
  - DLAA is simply input size = output size.
  - [DLSS PG §2.2, §3.3–3.7]
- **Mip bias**: `NativeBias + log2(renderX/displayX) − 1.0 + ε` (e.g. −2 at Performance). If textures flicker, back
  it off, but not beyond `log2(render/display)`. [DLSS PG §3.5]
- **VR**: create **one DLSS feature per view (eye)**. If both eyes share one texture, use input sub-rectangles, and
  set `InEnableOutputSubrects` at creation to use output sub-rectangles. The guide says nothing about using the same
  or different jitter per eye. [DLSS PG §3.17]
- **Requirements**: any RTX GPU, a Windows driver from March 2022 or newer (512.15+), Windows 10 1709+. [DLSS PG §2.1]
- **Packaging**:
  - The application ships the signed `nvngx_dlss.dll`. It normally links `nvsdk_ngx_s.lib`.
  - Since **310.9.1** there is a header-only **`nvsdk_ngx_loader.h`** that finds and loads the driver's NGX core
    (`_nvngx.dll`) at run time, from the app directory, the registry or the driver store. Its SPDX tag is
    `LicenseRef-NvidiaProprietary`.
  - The DLSS DLL's third-party notices (curl, pugixml, …) must go in the product's documentation.
  - [DLSS PG §4.2, §9.6; nvsdk_ngx_loader.h]
- **Cost** (DLSS PG §2.4, "rough estimate", RTX 4090, 3840x2160 output from 1080p): CNN (E/F) 0.53 ms; transformer
  J/K 1.06 ms; M 1.39 ms; L 1.67 ms. VRAM at 4K is 198 / 307 / 448–456 MB. One eye here is 11.6 Mpx, 1.4x a 4K
  frame. Scaling linearly, both eyes cost about **1.5 ms (CNN), 3.0 ms (K), 3.9 ms (M), 4.7 ms (L)** per VR frame.
  This is our estimate, not NVIDIA's; the DLAA cost is not tabulated.
- **Users in VR**:
  - MSFS forum: DLSS 4 (v310.1) "is amazing in VR", with blur and ghosting mostly gone even at Balanced.
  - DCS users report the transformer much better than the CNN's ghosting.
  - MSFS 2024 smeared cockpit displays with preset F until users forced K/M.
  - UE 5.6 had a DLSS-in-VR ghosting regression (TSR/deferred).
  - A UE instanced-stereo bug had wrong velocities in the secondary eye only. That is a reminder to **validate the
    right eye's vectors separately**.
  - [MSFS forum; ED forums; MSFS Addons; NVIDIA dev forum; DisplayXR issue]

### 2.2 OpenGL↔Vulkan interop

- **Pattern**: Vulkan allocates, with export flags (`VkExternalMemoryImageCreateInfo`, `VkExportMemoryAllocateInfo`,
  a dedicated allocation), and GL imports:
  - memory with `glCreateMemoryObjectsEXT`, `glImportMemoryWin32HandleEXT` and `glTextureStorageMem2DEXT`;
  - semaphores with `glImportSemaphoreWin32HandleEXT`, then `glSignalSemaphoreEXT` and `glWaitSemaphoreEXT` with
    per-texture layouts (`GL_LAYOUT_SHADER_READ_ONLY_EXT`, `…COLOR_ATTACHMENT…`, `…TRANSFER_SRC/DST…`). Signalling
    flushes.
  - GL memory objects are import-only.
  - NVIDIA's reference is `nvpro-samples/gl_vk_simple_interop` (Apache-2.0). `gl_vk_raytrace_interop` is the closest
    to "a Vulkan pass on a GL frame".
  - [EXT_external_objects; gl_vk_simple_interop; DLSS5-Feeder notes]
- **Rules**:
  - Match GL's `GL_DEVICE_UUID_EXT`/`GL_DRIVER_UUID_EXT` to `VkPhysicalDeviceIDProperties`. Handles may only be
    imported on the same device.
  - `GL_TEXTURE_TILING_EXT` must match the Vulkan image's tiling and be set before storage.
  - `GL_DEDICATED_MEMORY_OBJECT_EXT` must be set if Vulkan used a dedicated allocation.
  - [EXT_external_objects]
- **Pitfalls**:
  - Reported corruption came from missing export/dedicated structures. Some images needed
    `VK_IMAGE_CREATE_MUTABLE_FORMAT_BIT`.
  - Driver bugs have been reported on AMD/Intel, where the extension is advertised but entry points are missing. No
    NVIDIA-specific bugs were found.
  - Sharing depth/stencil formats is legal in the spec, but we found no confirmation for NVIDIA. **Copy depth to an
    R32F colour image** instead.
  - [vulkano PR #1734; AMD forum; EXT_external_objects]
- **Existing GL→DLSS bridges**:
  - **DLSS5-Feeder** (ReShade add-on) added OpenGL in v0.7.0, via a private **D3D12** device and GL imports of shared
    textures and fences. It reports 0.13 ms of CPU overhead a frame and was tested in one game. [DLSS5-Feeder]
  - **`NoelGamer/dlss5-opengl-bridge`** (MIT, 10 stars, 5 commits all on 30 Aug 2026) is a ReShade add-on that feeds
    GL frames to a D3D12 "DLSS 5 neural rendering" add-on. It is "DLAA only", with camera-only vectors and no
    jitter. It depends on a DLSS 5 runtime DLL obtained from a modding Discord, which TechPowerUp reports **leaked
    from an NBA 2K27 early-access build**.
  - The bridge is not DLSS Super Resolution and not a design to copy, and **we should not use or reference its DLL**.
    [dlss5-opengl-bridge; TechPowerUp; heldgames]
  - Minecraft Java's DLSS mods (Radiance, Vulkanfish, VulkanMod-DLSS; GPL-3) replace the GL renderer with Vulkan
    rather than bridge. Vulkanite (LGPL-3) uses GL↔Vulkan interop, but for ray tracing. [repos]

### 2.3 FSR and XeSS

- **AMD FidelityFX SDK** (2.x "Redstone"): **MIT**. FSR 2 and FSR 3.1 upscaling have **DX12 and Vulkan** backends.
  FSR 4 (ML) ships as signed DLLs, DX12 only, RDNA 4 only. [FidelityFX SDK; VideoCardz]
- **FSR 2 on OpenGL**: `JuanDiegoMontoya/FidelityFX-FSR2-OpenGL` (MIT, FSR 2.2.1). It needs `GL_ARB_gl_spirv` and
  subgroup extensions. Its author measured it at about 3x slower than expected on an RTX 3070 and notes a remaining
  depth-convention error. It works in-process with no interop, but it is not the fast path. [FSR2-OpenGL; the
  author's porting write-up]
- FSR 2's recommendations: jitter phases `ceil(8·(display/render)²)`, Halton(2,3); mip bias
  `log2(render/display) − 1`. It has a reactive mask and a transparency-and-composition mask. Cost: 0.7 ms at 4K
  Quality on an RX 7900 XTX. [FSR2 README]
- **XeSS 3**: Intel Simplified Software License. Binary only; redistribution is allowed but "modification or
  alteration" is forbidden. No explicit anti-copyleft clause. DX11/DX12/Vulkan, no GL. It is not worth a third
  backend for us. [XeSS repo, LICENSE]

### 2.4 Temporal AA practice, and VR

- **References**:
  - Karis 2014, "High Quality Temporal Supersampling": 3x3 closest-depth velocity, neighbourhood clamp, `1/(1+L)`
    weights.
  - Playdead INSIDE 2016 (MIT code): YCoCg clipping, velocity dilation.
  - Salvi: variance clipping, μ ± γσ, γ ≈ 1.
  - Yang, Liu and Salvi 2020 survey: YCoCg variance clipping.
  - Tardif's "TAA starter pack": 5-tap Catmull-Rom history, blend 0.05–0.1.
  - [links in section 13]
- **VR practice**:
  - Meta says to "almost always" use MSAA on Quest (standalone).
  - Vlachos (Valve, GDC 2015) called 4x MSAA the minimum and 8x preferred.
  - Half-Life: Alyx uses 4x MSAA at every setting.
  - Unity URP's TAA excludes MSAA and dynamic resolution, and had stereo TAA bugs.
  - PC VR titles with DLSS: No Man's Sky, Into the Radius, Wrench, F1 22, MSFS, DCS.
  - The historical advice against TAA in VR predates good per-eye motion vectors and transformer DLSS. The recent
    user reports above are the change the author read about.
  - [Meta; Vlachos 2015; Alyx analysis; Unity; Road to VR]
- **Runtime reprojection**:
  - **Virtual Desktop's SSW synthesises frames from the video encoder's motion vectors**, not the app's.
  - SteamVR Motion Smoothing likewise works from the last two frames' colour.
  - ASW 2.0 uses submitted depth; `XR_FB_space_warp` (app MVs + depth) is a Quest-native path that VD does not
    consume.
  - So the runtime never sees our jitter as long as we submit the resolved, unjittered image. Raw jitter would look
    like frame-to-frame noise to the encoder's motion search.
  - [UploadVR; Road to VR; Meta]

## 3. Licensing

### 3.1 The terms

**NVIDIA RTX SDKs License** (v. 14 March 2024, `LICENSE.txt` in `NVIDIA/DLSS`):

- It lets you distribute the SDK "as incorporated in object code format into a software application" with "material
  additional functionality", under terms at least as protective (§1.c, §2).
- **§4.e**: you "may not use the SDK in any manner that would cause it to become subject to an open source software
  license". The licence gives examples: terms requiring that it be disclosed in source form, licensed for making
  derivative works, or redistributable at no charge.
- Other obligations:
  - Attribution: the NVIDIA marks on the splash screen, in the about box and in the credits (supplement §7.1).
  - Notice to NVIDIA **before a commercial release** (supplement §4).
  - Use only on NVIDIA GPUs, no reverse engineering, automatic termination on breach.
- NVIDIA's headers, including the new loader, are proprietary (SPDX `LicenseRef-NvidiaProprietary`).
- Streamline's own code is MIT (with NVIDIA-licensed exceptions), but it still loads the same DLSS plug-in.

GPL-2 requires that the whole of a combined work be distributable under the GPL (source available, no extra
restrictions), and its system-library exception excludes any component that "itself accompanies the executable".
NVIDIA's §4.e forbids exactly that combination from NVIDIA's side. The FSF's FAQ treats a dynamically loaded plug-in
that "make[s] function calls to each other and share[s] data structures" as one program with its host, and says an
exception can only come from the copyright holders. For Quake that means id/ZeniMax plus every QuakeSpasm, QSS and
Ironwail contributor, so it is not realistic.

### 3.2 What GPL projects actually did

| project (licence) | what they did |
|---|---|
| **Quake II RTX** (GPL-2, NVIDIA's own) | Added FSR 1 in v1.6. An NVIDIA developer said DLSS can't be added because of Quake's GPL (January 2022). |
| **Quake: Ray Traced / vkquake-rt** (GPL-2, vkQuake/QuakeSpasm based) | Renders through RayTracedGL1 (MIT). DLSS is a **separate `RayTracedGL1-DLSS.zip`** that replaces the renderer DLL, and the **user downloads `nvngx_dlss.dll` from NVIDIA's GitHub** into the game folder. FSR 2 is built in. PrBoom+ RT (GPL) does the same. This is the closest precedent. |
| **Blender** (GPL) | DLSS Ray Reconstruction for the Cycles viewport (PR #153077, for 5.3). It uses the headers and the run-time NGX loader only and loads the driver's `_nvngx.dll`. DLSS stays unsupported unless the **user places `nvngx_dlssd.dll`** next to Blender. Reviewers said Blender cannot ship the full package, and there are to be no official builds with it until licence compatibility is "sufficiently verified". |
| **OBS Studio** (GPL-2) | The NVIDIA audio/video effects activate only if the user installs NVIDIA's redistributable separately. |
| **OptiScaler** (GPL-3) | Never bundles DLSS; the game or the user provides `nvngx_dlss.dll`. |
| **dxvk-nvapi** (MIT) | Doesn't implement DLSS; it forwards to the driver's NGX. |
| **Godot** (MIT) | DLSS is not in core; the proposal discussion points at opt-in run-time loading with a user-installed library. |
| **RBDOOM-3-BFG** (GPL-3) | Uses its own TAA (from NVIDIA's MIT-licensed TAA); no DLSS. |
| **Ironwail itself** (GPL-2) | Loads Steam's proprietary `steam_api` at run time from the user's Steam install (`Quake/steam.c`), and we load `nvml.dll` from the driver (`vr_gpustats.cpp`). This is the same "don't ship it, load it if the system has it" pattern, for a much smaller surface. |

### 3.3 Plain-language risk summary (not legal advice)

- **No risk: private use.** The GPL's conditions attach to distribution. The author can build and use a DLSS
  helper on their own machine today, whatever its licence.
- **Low risk: FSR 3.1 or FSR 2 (MIT).** MIT is GPL-compatible, so it can ship in the main build.
- **Low to moderate risk, with precedent: DLSS as a separate optional helper.**
  - The helper is our own source under a permissive licence, built against NVIDIA's headers fetched at build time,
    not committed to our repository.
  - It links nothing of NVIDIA's statically: it uses `nvsdk_ngx_loader.h` to load the driver's NGX core.
  - It is published as a **separate download**, with NVIDIA's attribution and notices.
  - **Users supply `nvngx_dlss.dll`** from NVIDIA's GitHub. The GPL engine release contains no NVIDIA code or
    binaries, and the engine never requires the helper.
  - This is what vkquake-rt and Blender do. The weak point is the FSF's view that host and plug-in form one combined
    program. In practice this shape has not drawn complaints, and the likely claimants are the Quake source ports'
    contributors, who have tolerated vkquake-rt's DLSS zip for years. **Putting the helper in a separate process**
    strengthens the separation. The FSF's own line is that separate programs communicating over IPC are not one
    work, and every OpenXR runtime already consumes our GL textures across a process boundary. The GPU cost is the
    same; the CPU cost is a per-eye IPC signal of tens of microseconds, plus a process to manage.
- **High risk (don't):**
  - bundling `nvngx_dlss.dll` or the helper in the GPL release zip;
  - linking `nvsdk_ngx_s.lib` into `ironwail.exe`;
  - committing NVIDIA's headers to the GPL tree;
  - anything using the leaked "DLSS 5" DLL.
- Obligations that stay with whoever distributes the helper: NVIDIA marks in the credits/about screen, the DLSS
  DLL's third-party notices, and notification before any *commercial* release (not our case).

### 3.3b No NVIDIA code in qvr_dlss.dll (dlssgpl, 2026-12-01; his "Try 2 if possible")

- **What `nvsdk_ngx_d.lib` was.** A loader and thin forwarder (NVIDIA's object code, proprietary, statically linked):
  it reads the NGX core's folder from `HKLM\SOFTWARE\NVIDIA Corporation\Global\NGXCore` (`FullPath`, written by the
  driver; Proton sets the same key), loads the driver's `_nvngx.dll`, checks its signature, and forwards each
  `NVSDK_NGX_D3D12_*` call to the core's export of the same name. The core (part of the driver, which the player has)
  exports the whole D3D12 API by name (`dumpbin -exports _nvngx.dll`: `NVSDK_NGX_D3D12_Init_ProjectID`,
  `GetCapabilityParameters`, `CreateFeature`, `EvaluateFeature`, `ReleaseFeature`, `DestroyParameters`, `Shutdown1`).
  The SDK's helpers (`NGX_D3D12_CREATE_DLSS_EXT`, `..._DLSSG`) are only named-parameter `Set` calls on the core's
  parameter object, a C++ interface.
- **So the module now does it itself** (`Quake/vr/dlss/qvr_dlss_module.cpp` + `qvr_ngx_abi.h`, our MIT declarations:
  the parameter interface, the export signatures, the parameter names and enum values, written for interoperability as
  we did for Reflex). No NVIDIA header, library or object at build time; the module builds on every x64 build;
  `dumpbin -imports qvr_dlss.dll`: ADVAPI32, KERNEL32, VCRUNTIME140 and the CRT only (`Misc/quakevr/dlss_module_check.py`,
  in package_dlss_test, fails on an NVIDIA import or the NGX library's strings; `package-quakevr.ps1` refuses such a
  build). DLSS-SR, DLAA and FG pass dlss_test / dlssfg_test on the RTX 4090 (driver 32.0.16.2101).
- **The licence reasoning.** The zip now holds only GPL engine code and our MIT module; NVIDIA's code is only ever the
  player's driver (a system component) and the `nvngx_dlss*.dll` Setup fetches from NVIDIA on request, all loaded at run
  time. That is the "separate optional helper" row above without its weak point (no NVIDIA object code inside anything
  we ship), and the SDK licence's terms bind only users of the SDK, which the build no longer is.
- **Differences from NVIDIA's loader:** no signature check of `_nvngx.dll` (it is catalog-signed in the driver store,
  so a plain WinVerifyTrust can't check it); instead the registered folder must be inside Windows' folder (driver
  store, or System32 under Wine/Proton), both writable only by administrators. No fallback to an `nvngx.dll` beside
  the exe. Risk: a future driver could change `Init_ProjectID`'s signature (NVIDIA keeps the exports stable for old
  games, which link old copies of the same library), and dlss_test would show it.
- **Streamline** (MIT, github.com/NVIDIAGameWorks/Streamline) was not needed: its DLSS plugins are NVIDIA-signed
  binaries we would ship or download, and its source builds them against the same NGX library.

## 4. How the eyes are rendered today (the parts that matter)

Read from `Quake/vr/vr_stereo.cpp`, `Quake/gl_rmain.c`, `Quake/r_world.c`, `Quake/r_alias.c`,
`Quake/gl_shaders.h`:

- `VR_RenderView` loops over the two eyes. Each eye swaps in **one shared set** of eye framebuffers
  (`stereo::eyeFramebufs`: scene colour, depth/stencil `GL_DEPTH24_STENCIL8`, OIT accum/revealage, composite), sets
  the eye's asymmetric projection (`VR_OverrideProjection`, reversed Z with `glClipControl`), runs `V_RenderView`
  (`R_SetupView` then `R_RenderScene` then `R_WarpScaleView`), then `bloom::apply`, then `GL_PostProcess` (tone curve,
  grade, gamma, underwater wobble, dither) into the swapchain image, or into a render-scale texture that is
  linear-blitted into the image (`vr_render_scale`). The UI (lasers, HUD panel, menu, wrist log) is drawn **after**
  post-processing, at the image's size. The left eye's scene is then mirrored to the window.
- Both eyes reuse the same scene/depth/composite textures, so nothing of the left eye survives the right eye. A
  temporal technique needs per-eye history (and, for DLSS/FSR batching, per-eye inputs).
- `R_SetupView` runs **per eye** (`r_framecount` increments twice per VR frame). A per-frame counter for "previous
  frame" bookkeeping must be `host_framecount` (or a VR frame counter), not `r_framecount`.
- Opaque order inside `R_RenderScene`: clear, hidden-area mesh (black at the near plane, identity matrix: clip space
  directly), world and brush models (depth pre-pass of `BP_SOLID` with `glprogs.world_depth`, whose vertex shader has
  `invariant gl_Position`; then the shading pass), fences (`BP_ALPHATEST`), alias models, sprites, opaque particles,
  world text, sky, opaque liquids; then translucency (OIT into accum/revealage, **setting stencil bit 2 on every
  translucent pixel**, resolved with a full-screen pass), heat haze (screen-space distortion from a copy of the scene),
  the VR particle system (`gfx::draw`, premultiplied, no depth writes), then the view model (hidden in VR).
- Stencil bits in use: 1 (sky stencil mode, `gl_sky.c`), 2 (OIT coverage). Bits 4..128 are free.
- `R_WarpScaleView` (after the scene): MSAA resolve, the window's render scale (`vr_flat_render_scale`: nearest here, or warped at its size and
  resampled by `vr_flat_upscale`'s upscaler, vr_upscale.cpp), water warp and
  the view blend (`v_blend`, damage/pickup flashes) into the composite.
- Brush entities: per-instance 3x4 matrix in `InstanceBuffer` (`Instance.mat`). Alias models: per-instance
  `WorldMatrix`, `Pose1`, `Pose2`, `Blend` (+ the VR zero-blend in `Padding` and the morph in `Ambient[2].w`); the
  vertex shader blends two poses. IQM models blend bone matrices from a pose buffer.
- Liquids: the swell and splash ripples displace the vertices from `Time`, `Water2.w`, `Ripple*`, `RippleAt[32]`,
  `RippleAmp[8]` (`LIQUID_SWELL`); the texture warp itself is animated in the fragment shader.
- The VR hands, weapons, body, held objects and gadget are ordinary alias entities (`view::ViewEntity::ent`,
  persistent objects added to `cl_visedicts` once per `host_framecount`), placed from the controller poses predicted
  for the frame's display time.
- MSAA (`vid_fsaa`, the "Anti-aliasing" menu entry: Off/2x/4x/8x) is today's anti-aliasing. `gl_lodbias auto` derives a
  mip bias from MSAA (`TexMgr_LodBias_f`), set on Ironwail's samplers.
- Precedents in the tree for loading optional native libraries at run time: `Quake/steam.c` (`steam_api`, Ironwail
  upstream) and `Quake/vr/vr_gpustats.cpp` (`nvml.dll`, installed with NVIDIA's driver). Neither is shipped by us.

## 5. Design: motion vectors

### 5.1 Convention

One `RG16F` texture per eye at the **render** size: `mv = uv_previous - uv_current` (screen UV, 0..1 over the eye),
computed from **unjittered** current and previous view-projections, so the jitter is not in the vectors. DLSS takes
this with `MVScale = (renderWidth, renderHeight)` and "not jittered"; FSR 2/3 takes it with the same scale (its
convention is also previous minus current, in pixels after scaling); our TAA reads it directly. Depth goes with it
as is (reversed Z, `glClipControl` 0..1: DLSS's "depth inverted" flag, FSR's `INVERTED_DEPTH`).

### 5.2 Two sources: camera motion from depth, object motion from a motion pass

Most pixels only move because the eye moves: the world, static brush models, fences, decals, world text, opaque
liquids without waves, gibs at rest. Their motion is fully determined by the depth buffer and the two
view-projections, so it is reconstructed in a full-screen pass; nothing in the heavy shading shaders changes. Only
things that move by themselves write their own vectors, in a separate **motion pass** after the opaque scene.

1. **Clear** the eye's MV texture to a sentinel (e.g. `+65504`, "not written") with the scene's clear.
2. **Motion pass** (after the opaque scene, before translucency; its own FBO: MV texture + the scene's
   depth/stencil, depth test `GL_EQUAL`, no depth writes): redraws only what moves on its own, with small vertex
   shaders that compute both the current and the previous clip position and a fragment shader that writes their
   difference. Because the depth is already final and the test is `EQUAL`, only the visible surface of each moving
   object writes: nothing drawn later in front of it can leave a stale vector (the problem an MRT output in the main
   shaders has: opaque liquids and sky are drawn after alias models). `EQUAL` needs the motion pass's current clip
   position to be bit-identical to the shading pass's: `invariant gl_Position` and the same code path (already done
   for the world pre-pass in round 19; the alias vertex shader needs it too). What it draws:
   - **Alias models** (monsters, items, the VR hands, weapons, body, held objects, shells, gibs): current
     `WorldMatrix`/`Pose1`/`Pose2`/`Blend`/zero-blend, and the **previous frame's drawn values** of the same.
     IQM (skeletal) models: the previous frame's bone palette (keep last frame's pose buffer range per entity), or,
     first cut, the previous model matrix with the current pose.
   - **Brush entities whose matrix changed** since the previous frame (doors, plats, trains, rotators; Quake VR's
     rigid bodies). Static ones are left to the camera pass.
   - **Opaque liquids with geometric waves** (`vr_water_geo_waves`, ripples): `LiquidDisplace` at `Time` and at the
     previous frame's `Time` with the previous ripple set (add `PrevTime` and the previous `Ripple*` block to the frame
     UBO, or accept "ripple ages minus dt" as the previous state). Translucent liquids go to the reactive mask instead.
   - **Sky**: drawn with a direction-only reprojection (w = 0): the sky is rendered as infinitely far, so the depth
     of the sky brushes would give it translational parallax it does not have.
3. **Camera pass** (compute, full screen, per eye): every sentinel pixel gets
   `uv_prev = project(PrevViewProj_unjittered, unproject(InvViewProj_unjittered, uv, depth))`. Pixels at the far clear
   (depth 0 in reversed Z) reproject as directions. Hidden-area pixels (depth at the near plane) get 0. The same pass
   builds the **reactive mask** (5.4) and, for our TAA, the dilated vectors (7).

### 5.3 Previous-frame state

- **Per eye**: `prevViewProj[eye]` and `viewProj[eye]` (both unjittered), saved when the eye's matrices are built
  (`R_SetupView` via `VR_OverrideProjection`/`R_SetFrustum`). OpenXR gives each eye a new pose every frame; the
  previous one is simply the matrix used for that eye one VR frame ago. Locomotion, snap turns, teleports and head
  motion are all in it (the matrices are in Quake world space).
- **Per entity**: a C++ side table in a new `qvr::temporal` module keyed by `entity_t*` with `{model, frame stamp,
  current and previous: matrix 3x4, pose1, pose2, blend, zero-blend word, morph}`. On the first draw of an entity in
  VR frame N the current values shift into previous; both eyes then use the same pair (entity transforms do not
  differ between the eyes). If the stamp is not N-1, the model changed, or Quake's `LERP_RESETMOVE`/`LERP_RESETANIM`
  says the entity jumped, previous = current (no motion rather than a wrong streak). Hooks: one call where
  `r_alias.c` fills an instance (next to `VR_AliasZeroBlend`) and one in `R_InitBModelInstance`.
- **Per frame**: `PrevTime` and the ripple block for liquids; a "history reset" flag (7.4).
- The hands and weapons need nothing special: their previous transform is what was drawn last frame, which is what
  a temporal reprojection wants. (Their poses are predicted for display time, so their frame-to-frame motion is smooth;
  melee swings of 5+ m/s at 120 Hz are 4+ cm a frame, which is where DLSS's quality on fast thin objects will show.)

### 5.4 What gets no vectors: the reactive/transparency mask

An `R8` mask per eye at render size, 1 where the colour is not explained by the motion vectors, which tells the
temporal filter to trust the current frame there (DLSS: `BiasCurrentColor` mask; FSR 2/3: reactive mask, plus the
optional transparency-and-composition mask; our TAA: a higher blend weight):

| source | how it is marked |
|---|---|
| OIT translucency (translucent liquids, `r_wateralpha`, translucent entities and particles) | already: stencil bit 2, set by `R_BeginTranslucency` |
| VR particles, explosions, beams, sprites, decals-in-the-air (`gfx::draw` with blending) | new stencil bit 4 set where a blended `gfx` draw passes the depth test (`gfx::State` gets a `reactive` flag, on by default for blended states) |
| heat haze (screen-space distortion) | stencil bit 4 in its draw |
| liquid surfaces' animated texture warp, lava glow, animated sky layers | a small constant (e.g. 0.25–0.5) from the motion pass or a stencil bit 8 |
| alias skins with fullbright flicker, muzzle flashes | nothing at first; the flash is an alias model and has vectors |

The camera pass reads the stencil through a stencil texture view of the depth/stencil texture
(`GL_DEPTH_STENCIL_TEXTURE_MODE = GL_STENCIL_INDEX`, GL 4.3) and writes the mask. A binary mask is enough to start;
a graded one (max alpha of the particles into an `R8` MRT with `GL_MAX` blending) is a refinement.

### 5.5 Cost and memory

MV `RG16F` 4 bytes a pixel: 46 MB an eye at 3292x3524, written once by the camera pass (plus the few dynamic pixels):
about 0.05–0.1 ms an eye on a 4090 (bandwidth bound). The motion pass redraws a few dozen alias models and moving
brush models: well under 0.05 ms. Mask `R8`: 12 MB an eye.

### 5.6 Debugging aids (part of the stage)

- `vr_temporal_debug 1`: show the vectors as colours in the mirror; `2`: the reactive mask; `3`: "reprojection test":
  the previous frame's final colour fetched through the vectors and shown instead of the current frame (a correct
  vector field makes this almost indistinguishable from the real frame while walking and turning; wrong vectors show
  as tearing on the object that is wrong).
- `vr_eyeshot` already saves the eyes; add the MV and mask textures to it.

## 6. Design: jitter

- **Where**: in `VR_OverrideProjection`, after the asymmetric terms: a sub-pixel offset `(jx, jy)` in render pixels,
  added as `2*jx/renderWidth` and `2*jy/renderHeight` to the clip x/y terms multiplied by the view's depth axis (Quake
  view space is x forward: the `matrix[0*4+0]`/`matrix[0*4+1]` entries already hold the off-axis shift). The
  unjittered matrix is kept for the motion vectors and for the frame's "current" view-projection. Sign conventions
  must be checked against DLSS's jitter overlay (the DLSS SDK's debug overlay draws the jitter it receives) and
  FSR's `ffxFsr3GetJitterOffset` convention.
- **Sequence**: Halton(2,3), centred to (-0.5, 0.5). Phase count: `max(16, ceil(8 * (display/render)^2))` for DLSS
  (its guide asks for 16 or more, 32+ preferred, and tabulates 18/24/32/72 by mode), the same rule without the
  minimum for FSR, 8 for our native TAA. Advance it once per VR frame (`host_framecount`), not per eye.
- **Both eyes: same offset**. Different per-eye patterns would make each eye's residual shimmer differ, which in
  stereo reads as binocular rivalry (the same argument as in LIGHTING.md: "both eyes must see the same thing"). A
  debug cvar can decorrelate them to test.
- **Only while a temporal resolve runs.** Jitter without a resolve is visible as 1-pixel wobble; the submitted
  `XrCompositionLayerProjectionView` keeps the unjittered pose and FOV (the resolved image is unjittered).
- **Not jittered**: shadow maps (their own light matrices; world-space, the same for both eyes); the hidden-area mesh
  (drawn in clip space with an identity matrix; black, never seen); the UI (drawn after post-processing at the image
  size); the mirror; the envmap faces (`envmap::update`, its own cube camera).
- **Consistent with jitter automatically**: everything that works in the eye's screen space from `gl_Position`
  (light clusters' `out_coord`, water refraction reading the opaque scene, the haze copy, soft particles) since it
  is all the same jittered frame.
- **Screen-space noise**: the scene shaders' `SCREEN_SPACE_NOISE`/`SUPPRESS_BANDING` dither (the eyes dither in
  post-processing; `VR_SceneDither` keeps the scene's small) should be off in the scene with a temporal mode, or
  keyed by frame so the filter averages it rather than smearing it. Parallax's per-pixel ray offsets likewise.
- **Mip bias**: with upscaling, textures must be sampled as at the display resolution. Both DLSS and FSR give
  `log2(render/display) - 1` (DLSS: plus the native bias; back off towards `log2(render/display)` if textures
  flicker). Hook it into `gl_lodbias auto` (`TexMgr_LodBias_f`) next to the MSAA term. Native TAA/DLAA: 0, or a
  slight negative bias to taste. Our parallax and detail textures sample with explicit LODs in places
  (`textureLod`), and those need the same bias added by hand.
- **MSAA off**: temporal modes use one sample (DLSS and FSR take single-sample inputs; MSAA resolve before a temporal
  filter only costs time). `vid_fsaa` is ignored in the eyes while a temporal mode is on, and alpha-to-coverage
  fences fall back to alpha test (the temporal filter smooths their edges).

## 7. Design: our TAA (the validation step)

Purpose: prove the vectors, jitter, mask, history and reset logic on our own code, where every intermediate can be
inspected, before a black-box upscaler is fed the same inputs. It is also a real option on its own: DLAA-like
anti-aliasing at native resolution on any GPU.

### 7.1 Algorithm (one compute dispatch per eye, 16x16 tiles with a 1-pixel apron in shared memory)

1. **Inputs**: scene colour (HDR float with `vr_tonemap`, linear), depth, MV (5.2), mask (5.4), history (per eye,
   `RGBA16F`, display size).
2. **MV dilation**: use the vector of the nearest-depth pixel in the 3x3 neighbourhood (Karis 2014), so silhouettes
   of moving objects carry their motion.
3. **History fetch**: at `uv + mv` (previous minus current). Use Catmull-Rom in 5 bilinear taps. Out of bounds
   or across the hidden-area edge, treat it as a disocclusion.
4. **Neighbourhood clamp**: 3x3 in YCoCg, variance clipping (mean ± γ·σ, γ ≈ 1; Salvi 2016), clipping towards the
   mean rather than clamping per channel.
5. **Blend**: `α = 1/8..1/10` by default; raised with the mask (reactive → α up to 1), with disocclusion (1), and a
   little with the pixel's velocity; luminance-weighted blend (`1/(1+luma)`, Karis) against HDR fireflies from
   explosions and specular.
6. **Output**: new history, and the resolved colour into the composite for `R_WarpScaleView`/post-processing.
   Sharpening: an RCAS-style pass in post-processing (the FSR 1 work already brings RCAS).

### 7.2 Where it runs

Between `R_RenderScene` and `R_WarpScaleView` in `R_RenderView`, only for VR eyes (a `VR_TemporalResolve()` hook):
before the water warp, the view blend, bloom, the tone curve and the underwater wobble, so none of those are
reprojected, and after all scene drawing (the view model is hidden in VR).

### 7.3 Cost at 3292x3524

Per eye and frame the pass touches roughly colour 3x3 (shared memory), history 5 bilinear taps, depth 3x3, MV 1,
mask 1, writes history + output: on the order of 40–60 bytes a pixel of real memory traffic, 0.5–0.7 GB per eye.
On a 4090 (about 1 TB/s) that is about **0.3–0.5 ms an eye, 0.6–1.0 ms a frame**, plus the camera/mask pass
(0.1–0.2 ms a frame) and the motion pass (<0.05 ms): roughly **1 ms of the 8.33 ms budget**. Compare with 4x MSAA at
that size (to be measured with `vr_profile`; MSAA's cost is in every scene pass and in the resolve). Memory: history
92 MB an eye (`RGBA16F`), two per eye if ping-ponged (370 MB), MV + mask 58 MB an eye: about 0.5 GB of the 24 GB.

### 7.4 History resets

Reset (α = 1 for the frame) on: map load, teleport (`vr_teleport`), a snap turn larger than a threshold (optional:
rotation-only reprojection is exact, but disocclusion at 45° turns is large), respawn, the menu's live preview
starting or stopping, render size or temporal mode change, `vr_render_scale` change, any frame where an eye was not
rendered (the runtime skipped it) or the previous frame is older than N ms (the headset was taken off). The same
flag drives DLSS's `Reset` and FSR's `reset`.

### 7.5 VR-specific notes

- Reprojection by the runtime runs on the final, unjittered images after submission, so it does not interact with
  the jitter. Virtual Desktop's SSW and SteamVR's motion smoothing estimate motion from the encoded/final colour,
  not from our vectors. It does amplify any ghosting the temporal filter leaves: a ghost trail becomes a warped ghost
  trail. At a steady 120 Hz without SSW this is moot.
- Temporal filters soften: expect to want sharpening (RCAS) and a slight negative mip bias.
- The known complaint about TAA in VR is smear on head motion; with correct per-eye vectors and a clean jitter this
  mostly comes from disocclusion and the clamp. That is precisely what this stage is meant to measure on the HMD.

## 8. Design: the upscaler slot in the eye pipeline

Today, with `vr_render_scale < 1`, the whole eye (scene and post-processing) runs at the render size and the result
is blitted (FSR 1 in stage 1) into the image. Temporal upscalers have to sit **before** post-processing, on the
linear HDR scene, and output at the display size; bloom, the tone curve, the underwater wobble and the grade then
run at the display size. So the eye framebuffers split into two sizes:

- **render size**: scene colour, depth/stencil, OIT accum/revealage, MV, mask (what `R_RenderScene` draws);
- **display size**: the temporal output (= DLSS/FSR output or TAA history), composite, bloom chain, post-processing.

`R_WarpScaleView` then reads the temporal output (display size, no render scale). Stage 1's FSR 1 stays the path for
"no temporal mode" (post-tonemap spatial upscale, where FSR 1 belongs), so the two do not conflict, but both touch
`ensureEyeFramebuffers`/`VR_RenderView` in `vr_stereo.cpp`: whoever lands second rebases. `vr_render_scale` keeps its
meaning (render size = scale × image size); a temporal mode adds presets (DLAA 1.0, Quality 0.667, Balanced 0.58,
Performance 0.5 per axis).

Per-eye inputs: DLSS and FSR keep their own history per feature/context, one per eye. The scene textures can stay
shared between the eyes if the upscaler runs right after each eye's scene (simplest, and what the first cut should
do). Batching both eyes into one upscaler submission (one interop round trip per frame instead of two) needs
per-eye copies of the inputs (or per-eye scene framebuffers, +~200 MB at native size): an optimisation for later.

## 9. Design: the DLSS path (interop module)

### 9.1 Shape

```
ironwail.exe (GPL-2, OpenGL)                       qvr_dlss.dll / qvr_fsr.dll (optional, loaded at run time,
                                                   our own MIT source; one ABI, one backend each)
------------------------------------------         ----------------------------------------------------------
vr_upscale.cpp: LoadLibrary("qvr_dlss.dll"),       C ABI, versioned (qvr_upscale_api.h, a header of ours,
  else "qvr_fsr.dll"                                MIT so both sides may include it):
  queries GL_DEVICE_UUID_EXT/LUID                   create(device uuid/luid, per-eye sizes, mode) -> handle
  imports shared images (GL_EXT_memory_object)      shared images: Win32 NT handles + sizes/formats per eye:
  imports semaphores (GL_EXT_semaphore)              colour RGBA16F, depth R32F, MV RG16F, mask R8 (render),
  per eye: copy/render inputs, signal               output RGBA16F (display)
    -> evaluate(eye, jitter, mv scale, reset, dt)   evaluate(): vkQueueSubmit waiting "gl done", run the
    -> wait, post-process from the output            upscaler, signal "vk done"
                                                    backend: NGX DLSS (Vulkan) | FSR 3.1 (FidelityFX, Vulkan)
```

The shared part (Vulkan device by UUID, exportable images and semaphores, per-eye command buffers) is common MIT
source compiled into both DLLs. Only the backend file differs, so `qvr_fsr.dll` contains nothing of NVIDIA's and can
ship with the engine. `qvr_dlss.dll` is a separate download (section 3.3).

Out-of-process variant (if the author wants the stronger separation): the same module becomes `qvr_dlss_host.exe`.
It creates the images and semaphores as NT handles and duplicates them into the game process. Per eye, the engine
writes a small command (eye, jitter, reset, dt) into shared memory and sets an event, and the host submits and
signals the shared semaphore. The GL side is unchanged apart from where the handles come from. Extra work: process
start and stop with the VR session, crash handling (fall back to TAA), and handle duplication.

- The Vulkan side **creates** the images and semaphores (exportable, dedicated allocations, `VK_IMAGE_TILING_OPTIMAL`)
  and the GL side imports them (`glCreateMemoryObjectsEXT`, `glImportMemoryWin32HandleEXT`,
  `glTextureStorageMem2DEXT`; `glImportSemaphoreWin32HandleEXT`). This is the direction NVIDIA's interop samples use.
- The VkDevice must be on the same GPU as the GL context: match `GL_DEVICE_UUID_EXT`/`GL_DRIVER_UUID_EXT` with
  `VkPhysicalDeviceIDProperties`.
- Depth is copied into an `R32F` colour image rather than sharing `D24S8` (shared depth/stencil formats are the least
  tested corner of interop; a copy is ~0.03 ms). Colour/MV/mask can be the render targets themselves later.
- Per eye: GL renders the scene, writes the inputs, `glSignalSemaphoreEXT` (with the images' layouts),
  `evaluate()` (CPU: records/submits a Vulkan command buffer; GPU: the Vulkan queue waits for GL), then
  `glWaitSemaphoreEXT` and GL continues with post-processing. No CPU waits; the GPU serialises GL → Vulkan → GL,
  which is what we want anyway.
- NGX:
  - Load the driver's NGX core with **`nvsdk_ngx_loader.h`** (header-only, DLSS SDK 310.9.1+) instead of linking
    `nvsdk_ngx_s.lib`, then call `NVSDK_NGX_VULKAN_Init_with_ProjectID`. The Vulkan instance and device must be
    created with the extensions NGX asks for (its feature-requirement query), so the helper owns its own
    VkInstance/VkDevice.
  - Create **one DLSS feature per eye** (DLSS PG §3.17) with the render and display sizes and the flags
    `DepthInverted`, `MVLowRes` (render-size vectors), `IsHDR` (our scene is linear float with `vr_tonemap`), and
    `AutoExposure`. Preset L forces auto exposure; J/K can take a 1x1 exposure texture, and 1.0 is fine for
    `vr_tonemap`'s pre-exposed scene.
  - Evaluate with the jitter offsets, the MV scale, `Reset`, and the bias-current-colour mask.
  - Choose the preset (K for DLAA/Quality, M for Performance, L for Ultra Performance, as the guide defaults) through
    the NGX parameters, with a cvar override.
  - Report the loaded `nvngx_dlss.dll` version and preset to the console and to `vr_profile`.
  - Look for `nvngx_dlss.dll` next to the executable. NGX also searches its own paths.
- FSR 3.1 backend in the same module (FidelityFX SDK, Vulkan backend, MIT): upscaler only (no frame generation: the
  OpenXR runtime owns frame pacing).
- Fallbacks: no module, no NVIDIA GPU, no `nvngx_dlss.dll`, no `GL_EXT_memory_object_win32`: the menu entry is
  disabled with the reason; the engine falls back to our TAA (native) or FSR 1.

### 9.2 Work items

1. `qvr_upscale_api.h`: the C ABI (tiny: create/destroy/resize, get shared handles, evaluate, query caps and
   versions, a log callback).
2. `vr_upscale.cpp` in the engine: loading, GL imports, per-eye input preparation, semaphores, cvars/menu, profile
   scopes ("upscale L/R": GL timer queries around the waits measure the Vulkan work as well).
3. The module: Vulkan instance/device selection by UUID, exportable image/semaphore creation, command buffers per
   eye, the NGX backend, the FSR 3.1 backend, a test harness (the module can be exercised by a small GL test program).
4. Build: separate CMake targets, off by default (`QVR_BUILD_DLSS=ON` with `DLSS_SDK_DIR`, `QVR_BUILD_FSR=ON` with
   `FIDELITYFX_SDK_DIR`), not part of the engine's default build. NVIDIA's headers are never copied into our tree.
   Distribution follows section 3.3.

## 9a. Design: flat-screen DLSS and Reflex + Boost on PC (2026-11-30)

His ask (2026-12-01, item 4): "Also please add NVIDIA DLSS and NVIDIA Reflex + Boost support to our PC flatscreen
pipeline." Flat-screen play only; the PCVR eyes are untouched (in VR the OpenXR runtime owns pacing, so Reflex does
not apply there; the eyes' DLSS stays sections 8-9). Status (2026-12-01): **Reflex + Boost done** (9a.6, dlssreflex2);
**DLSS done** (9a.7, branch agent/dlss; its packaging is question 9); the antialiasing rows with DLSS (9a.8); Frame
Generation's feasibility: section 9b; DLSS 5 (neural rendering) and the injectors: section 9c.

### 9a.1 What the APIs allow (checked 2026-11-30)

- **DLSS (NGX)**: D3D11, D3D12, Vulkan, CUDA; no OpenGL (2.1). The SDK's D3D11 helpers are current
  (`NGX_D3D11_CREATE_DLSS_EXT`, `NGX_D3D11_EVALUATE_DLSS_EXT` in `nvsdk_ngx_helpers_d3d.h`, DLSS SDK 310.9.16, 16 Oct
  2026). Streamline (MIT, 2.14.16) supports D3D11/D3D12/Vulkan only.
- **Reflex**: the low-latency mode is NVAPI's `NvAPI_D3D_SetSleepMode` (low latency on/off, `bLowLatencyBoost`, a
  minimum frame interval), `NvAPI_D3D_Sleep`, `NvAPI_D3D_SetLatencyMarker` and `NvAPI_D3D_GetLatency`, each taking the
  **D3D11/D3D12 device that presents**. Vulkan's equivalent is `VK_NV_low_latency2`, whose sleep mode and markers take
  a `VkSwapchainKHR`. There is **no OpenGL Reflex**: NVIDIA's pages name none, and nvapi.h has no `NvAPI_OGL_` sleep or
  marker call. So Reflex on our renderer means presenting the window through a D3D or Vulkan swapchain.
- **Conclusion**: both features need a second API next to GL, and Reflex additionally needs that API to present. One
  **D3D11 device on the GL context's GPU** serves both: DLSS through NGX's D3D11 path, Reflex through NVAPI on the
  device that presents the window.

### 9a.2 Route: a D3D11 bridge over `WGL_NV_DX_interop2`

- **Interop**: `WGL_NV_DX_interop2` (NVIDIA since 2012; what OBS, Chromium, mpv and Special K's GL-on-DXGI use)
  registers D3D11 textures as GL textures (`wglDXOpenDeviceNV`, `wglDXRegisterObjectNV`, `wglDXLockObjectsNV` /
  `wglDXUnlockObjectsNV` around each hand-over; the lock pair orders GL and D3D on the GPU, no CPU wait). Its headers
  (`d3d11.h`, `dxgi1_5.h`) are in the Windows SDK we build with; no Vulkan SDK. It is simpler than section 9's Vulkan
  external memory (no UUID/tiling/dedicated-allocation rules, no semaphores) and sufficient for one window. The D3D11
  device is made on the adapter whose LUID matches GL's (`GL_DEVICE_LUID_EXT` when `GL_EXT_memory_object_win32` is
  there; otherwise the first DXGI adapter with vendor 0x10DE whose name matches `GL_RENDERER`).
  - Why not section 9's Vulkan helper for the flat window: Reflex would still need a Vulkan swapchain (the same "present
    through another API" step), with more interop code and a Vulkan SDK; the D3D11 bridge needs neither. Section 9's
    VR path can later take the D3D11 backend too (the eyes' textures go to the runtime from GL either way).
- **Presenting (Reflex only)**: with Reflex on, the window presents through a **DXGI flip-model swapchain**
  (`DXGI_SWAP_EFFECT_FLIP_DISCARD`, 2 buffers, `DXGI_SWAP_CHAIN_FLAG_ALLOW_TEARING` when the OS has it) made on the SDL
  window's HWND. GL draws the frame as today into an FBO whose colour is a registered D3D11 texture (window-sized,
  remade on resize: `ResizeBuffers` + re-register); at the end of the frame `CopyResource` into the back buffer and
  `Present(vid_vsync ? 1 : 0, vsync off ? ALLOW_TEARING : 0)` replace `SDL_GL_SwapWindow` (gl_vidsdl.c's two calls).
  Screenshots, the demo/recording capture and `glReadPixels` read that FBO, unchanged. With Reflex off the window
  presents as today (no change to every flat frame unless the player opts in). Side benefit: flip model and VRR
  tearing in windowed mode.
- **Reflex in the frame loop** (`_Host_Frame`, host.c; frame ID = `host_framecount`):
  - `NvAPI_D3D_SetSleepMode(dev, {low latency, boost, minimumIntervalUs})` when the setting or `host_maxfps` changes
    (`minimumIntervalUs` = 1e6/host_maxfps: Reflex's own limiter replaces our sleep while on, which is what keeps the
    render queue empty).
  - `NvAPI_D3D_Sleep(dev)` at the top of the frame, before `IN_Commands` (the input sample);
    `SIMULATION_START` there, `INPUT_SAMPLE` after `IN_Commands`, `SIMULATION_END` after the server/client frame,
    `RENDERSUBMIT_START/END` around `SCR_UpdateScreen`, `PRESENT_START/END` around `Present`.
  - `NvAPI_D3D_GetLatency` (64 frames of marker times) feeds a Debug menu readout and `vr_profile`: sim-to-present and
    the GPU render time (PC latency without an LDAT is sim start to present end).
  - "On + Boost" is `bLowLatencyBoost`: the GPU clocks stay up when the CPU is the bottleneck (more power).
  - Not in VR (the runtime paces; the rows are hidden while VR is on); splitscreen is one window and one swapchain, so
    it works unchanged; off in tests (the mock and `vr_fixed_frames`) unless a test turns it on.
- **DLSS in the flat view** (`VR_FlatRenderView`, vr_temporal.cpp): flat TAA already gives every input:
  - **colour**: the scene target at the render size (`vr_flat_render_scale`'s corner), linear, before the warp, bloom
    and tone curve: DLSS takes TAA's place in the flat view (the two are exclusive);
  - **depth**: copied to an `R32F` registered texture (as section 9: no shared depth/stencil);
  - **motion vectors**: our RGBA32F motion target (uv one frame ago minus uv now, unjittered) converted in a tiny pass to
    an `RG16F` registered texture; NGX gets `InMVScaleX/Y` = the render size (uv to pixels). Both APIs see the same
    memory rows, so GL's bottom-up v and D3D's top-down y agree in memory and no sign flip is needed; the output is
    flipped the same way as the inputs and read back by GL the right way up. The reprojection test
    (`vr_temporal_debug 3`, `vr_temporal_error`) validates the vectors before DLSS gets them;
  - **jitter**: the flat TAA's Halton(2,3) in `R_SetFrustum`, with the phase count raised to `8·(display/render)²` (8 at
    DLAA, 18 Quality, 24 Balanced, 32 Performance, 72 Ultra Performance), offsets passed in render pixels;
  - **mask**: our reactive mask as NGX's bias-current-colour mask; **exposure**: auto exposure (preset L forces it);
    flags: HDR (linear float scene), depth not inverted (GL), low-res MVs; `Reset` on the TAA's resets (7.4);
  - **output**: an `RGBA16F` registered texture at the window's 3D view size that the warp reads in place of the scene
    (the flat path's render/display split: the scene at the render size, the warp, bloom and tone curve at the display
    size, no `vr_flat_upscale` resample after it); **mip bias** `log2(render/display) − 1` while DLSS is on.
  - One NGX feature for the window, remade on a mode or size change; created lazily on the first DLSS frame.
- **Settings and menu** (flat Graphics page, next to the existing rows):
  - Upscaling gains **DLSS** (`vr_flat_upscale 4`), with a **DLSS Mode** row (`vr_flat_dlss_mode`: DLAA, Quality,
    Balanced, Performance, Ultra Performance) that sets the render size (1.0, 0.667, 0.58, 0.5, 0.333 per axis) while
    DLSS is on, and an optional preset override (`vr_flat_dlss_preset`: default, J, K, L, M).
  - **NVIDIA Reflex** (`vid_reflex`: Off, On, On + Boost).
  - Unavailable cases show the row with the reason and fall back (DLSS to TAA/the chosen upscaler, Reflex to Off):
    not an NVIDIA GPU, no `WGL_NV_DX_interop2`, `nvapi64.dll` missing or `NvAPI_Initialize` failing, the DLSS module or
    `nvngx_dlss.dll` missing, NGX reporting DLSS unsupported (pre-RTX GPU or old driver). A debug cvar
    (`vr_nvidia_force_unavailable`) forces each reason for the tests on any machine.

### 9a.3 Licences and packaging

- **NVAPI** (Reflex): the SDK on GitHub (`NVIDIA/nvapi`) is **MIT** (`License.txt`, SPDX MIT on nvapi.h). The
  implementation is the driver's `nvapi64.dll` (System32); **nothing to ship**. MIT is GPL-compatible, so Reflex can be
  compiled into `ironwail.exe` in the public release: vendor only the declarations used (the `nvapi_QueryInterface`
  IDs and the sleep/marker/latency structs, with NVIDIA's MIT notice) under `Quake/vr/external/nvapi/`.
- **DLSS**: the SDK is under the **NVIDIA RTX SDKs License** (14 March 2024): §4.e "You may not use the SDK in any
  manner that would cause it to become subject to an open source software license", §4.b no stand-alone distribution.
  The engine is GPL-2. So the brief's "runtime DLLs in the zip" is **not safe for `nvngx_dlss.dll`** (section 3.3's
  high-risk list). The conservative shape, as section 3.3: the DLSS code lives in an optional module `qvr_dlss.dll`
  (our MIT source, built against the SDK fetched at build time, NGX loaded through `nvsdk_ngx_loader.h`) loaded at run
  time; the engine runs without it. Packaging options for him (question 9 below):
  1. **Separate optional download** (vkquake-rt/Blender precedent): a `QuakeVR-DLSS.zip` with `qvr_dlss.dll`,
     `nvngx_dlss.dll` and NVIDIA's notices; the installer offers it as an optional component.
  2. **The installer fetches `nvngx_dlss.dll` from NVIDIA's own GitHub release** at install time (the user obtains it
     from NVIDIA), and only `qvr_dlss.dll` is ours to distribute (still an NVIDIA-SDK-built binary next to a GPL exe).
  3. Bundled in the main zip: what the brief asked; not recommended (3.3).
  Whichever: the NVIDIA marks in the credits/about, the DLSS DLL's third-party notices, no NVIDIA headers in the repo.
- Build: `qvr_dlss.dll` is its own project, off unless `DLSS_SDK_DIR` points at the SDK (C:/OHWorkspace/tools); the
  engine's build never needs it.

### 9a.4 Work items and tests (about 1.5 rounds)

1. The D3D11 bridge (`vr_d3dbridge.cpp`): device on the GL GPU, `WGL_NV_DX_interop2` open/register/lock, the DXGI
   swapchain present path and its resize/fullscreen/alt-tab handling. Test: flat runs with the bridge forced on in the
   mock (hidden window) end to end, screenshots identical to the GL present (pixel hash).
2. Reflex (`vr_reflex.cpp`): NVAPI loading, sleep mode, sleep, markers, latency readout; the rows and fallback.
   Test: a self-ending run that turns Reflex on, renders 120 frames and prints `reflex: N frames reported, sim-to-present
   X ms` from `NvAPI_D3D_GetLatency` (real clock: it measures latency, `-RealTime`), plus the forced-unavailable cases.
3. DLSS (`vr_dlss.cpp` + `qvr_dlss.dll`): input preparation, the module ABI, NGX feature per window, the menu.
   Tests: the flat reprojection error (`vr_temporal_error`) under a scripted turn; DLSS frame hashes stable; the
   fallbacks; DLAA/Quality/Performance vs native screenshots on e1m1 for his review (the dev machine has an RTX 4090,
   driver 621.01).
4. Packaging per his answer to question 9; the credits lines.

### 9a.5 Blockers (2026-11-30)

- **SDKs not on the machine**: the DLSS SDK (`github.com/NVIDIA/DLSS`, 310.9.16) is needed for DLSS (NGX's headers
  and its loader library). NVAPI turned out not to be needed for Reflex: `Quake/vr/external/nvapi/nvapi_reflex.h`
  declares the five calls' interface IDs and structs (MIT notice), checked on the 4090 at run time (NVAPI_OK, the sleep
  mode reads back, the latency reports carry our frame IDs). (2026-12-01) His "Download both" reached the worker only
  relayed through the coordinator's brief; the worker's own rules accept a download approval only from him directly, so
  nothing was downloaded. To unblock DLSS: he clones it himself (`git clone https://github.com/NVIDIA/DLSS
  C:/OHWorkspace/tools/DLSS`, the 310.9.16 tag), or gives the go-ahead in the worker's own session.
- **Packaging**: question 9.

### 9a.6 Reflex as built (2026-12-01, dlssreflex2)

- `vr_flat_reflex` (Options > Display and Graphics > Desktop Screen > **NVIDIA Reflex**: Off, On, On + Boost; default
  Off; flat-screen play only, `flatplay::active()`). The row is dimmed with the reason when it can't run.
- `vr_d3dbridge.cpp`: the first frame Reflex is wanted starts the bridge (a D3D11 device on the first NVIDIA DXGI
  adapter, `wglDXOpenDeviceNV`, a window-sized RGBA8 texture registered with GL, a 2-buffer `FLIP_DISCARD` swapchain on
  the SDL window's HWND, tearing allowed when DXGI has it). **Change from 9a.2**: GL keeps drawing into the window's own
  back buffer (never swapped), and the present blits it (flipped) into the registered texture, `CopyResource`s that into
  the swapchain's back buffer and presents (`Present(vid_vsync, tearing when 0)`): no engine path changes its
  framebuffer, screenshots and the loading backdrop read GL's back buffer as before (`vid_lastpresented` stays false).
  A window resize remakes the buffers and the texture at the next present. Once started the bridge presents to the
  session's end (Reflex Off then only turns the sleep mode off): a window that had a flip swapchain isn't handed back to
  GL's present.
- `vr_reflex.cpp`: `nvapi64.dll`'s `nvapi_QueryInterface`; `NvAPI_D3D_SetSleepMode` (low latency, boost, the minimum
  interval from `Host_GetFrameInterval`: our own frame wait is off while Reflex runs) when the setting or the cap
  changes; `NvAPI_D3D_Sleep` + SIMULATION_START at `_Host_Frame`'s top (`VR_ReflexFrameBegin`), INPUT_SAMPLE after
  `IN_Commands`, SIMULATION_END + RENDERSUBMIT_START before `SCR_UpdateScreen`, RENDERSUBMIT_END + PRESENT_START/END
  around the bridge's present (`VR_ReflexPresent`, from `GL_EndRendering` and `VID_LoadingSwap`).
- Readout: Debug > Profiling's first line (`reflex::statusLine`: latency = simulation start to the GPU's end, to the
  present, GPU time) and `vr_reflex_stats`. Note: NVAPI's GPU figures see only the D3D device's work (the copy), not
  GL's rendering: "GPU" reads ~0.01 ms; the end-to-end latencies include GL's work (the interop lock orders it).
- Fallbacks with the reason: not NVIDIA (`GL_VENDOR`), no `WGL_NV_DX_interop2`, no `nvapi64.dll`, NVAPI failing, the
  bridge failing (the D3D call and HRESULT), the driver refusing the sleep mode; `vr_nvidia_force_unavailable 1..4`
  forces the first four. The window then presents through GL as before.
- Tests: `Misc/quakevr/reflex_test.sh` (forced reasons; On with a resize and On + Boost, real clock: markers, sleep
  status, latency reports, presented image = GL's to the pixel). Measured headless on the 4090 (960x540 e1m1, hidden
  window): sim-to-present 1.8-3.6 ms, 64 frames reported, 0 marker failures.

### 9a.7 DLSS as built (2026-12-01, branch agent/dlss)

- Settings: Options > Display and Graphics > Scaling > **Upscaling** gains **DLSS** (`vr_flat_upscale 4`), and
  **DLSS Mode** (`vr_flat_dlss_mode`: DLAA, Quality (default), Balanced, Performance, Ultra Performance: 1, 0.667, 0.58,
  0.5, 0.333 a side, in Render Scale's place while DLSS runs). Flat-screen play, one view. Unavailable: the DLSS Mode
  row dimmed with the reason, and Upscaling DLSS acts as FSR (`modeOf`). The preset override (`vr_flat_dlss_preset`)
  and the textures' mip bias were left out (follow-ups).
- Code: the NVIDIA side is the optional module **`qvr_dlss.dll`** (`Quake/vr/dlss/qvr_dlss_module.cpp`, MIT, behind
  the C table `qvr_dlss_abi.h`), built by `Windows/VisualStudio/qvr_dlss.vcxproj` against the SDK's headers and
  `nvsdk_ngx_d.lib`, only when the SDK is there (ironwail.vcxproj's `QvrDlssModule` target: `DLSS_SDK_DIR`, else
  C:\OHWorkspace\tools\DLSS\), into the exe's folder. The engine (`vr_dlss.cpp`) links no NVIDIA code: it loads the
  module, checks `nvngx_dlss.dll` beside the exe, starts the D3D11 bridge's device alone (no swapchain: the window
  keeps GL's present unless Reflex is on), and NGX (`NVSDK_NGX_D3D11_Init_with_ProjectID`, custom engine) the first
  time DLSS is chosen. `Windows/package-quakevr.ps1` ships `qvr_dlss.dll` (since question 9's answer) and never
  `nvngx_dlss*.dll`, which Setup's optional component downloads from NVIDIA.
- Each frame (`VR_TemporalResolve`, flat view, in the TAA's place, after its reactive-mask pass): the scene colour,
  the motion target (RGBA32F to RG16F) and the mask are blitted, and the depth copied by a compute pass (R32F), into
  textures shared over `WGL_NV_DX_interop2` at the render size; `NGX_D3D11_EVALUATE_DLSS_EXT` (flags MVLowRes,
  AutoExposure, IsHDR for a float scene, DepthInverted under reversed Z; MV scale = the render size; jitter = flat
  TAA's Halton offset in render pixels, `8·(display/render)²` phases, its sign as is: `vr_flat_dlss_jitter_sign -1`
  measured worse, 47.6 vs 48.3 dB against a 2x2 supersampled reference at DLAA); the output (an RGBA16F UAV texture
  copied into a shared one) is blitted into the scene's colour at the view's size (through its own framebuffer: the
  scene's also holds the render-sized motion target, which clips a draw to that size), and `R_SceneDrawnSize` then
  reports the full size (`VR_DlssDrawn`), so the warp, bloom and tone curve take it as native and nothing resamples
  it. Reset on the TAA's cuts (a jump or snap turn); the feature remade on a size, mode or flag change.
- Measured headless on the 4090 (960x540 e1m1 start, still, against 2x2 supersampling): native 47.5 dB, TAA 48.0,
  DLAA 48.3, DLSS Quality 46.2 vs FSR at the same 0.667 scale 45.4, DLSS Performance 43.8. Review shots:
  qvr-agents/qtune/scratch/dlss_review/ (1 native ... 7 Ultra Performance).
- Tests: `Misc/quakevr/dlss_test.sh` (the forced reasons 1, 2, 5, 6 and the FSR fallback; DLAA, Quality, Ultra
  Performance: every view through DLSS, the output at the view's size, the mode's render size, no failure);
  `vr_dlss_stats`, `vr_dlss_probe` (a few texels of the output and the scene). nvngx_dlss.dll must be next to the exe
  for the on cases (a test base copies the SDK's; nothing in the repo).

### 9a.8 DLSS, TAA and Antialiasing together (2026-12-01, dlssopts)

His words (2026-12-01, item 1): "Can DLSS, TAA, and Antialiasing correctly work together? If so, leave as is.
Otherwise grey out / disable incompatible options."

- **They don't stack; the code already picks one**: DLSS takes TAA's inputs and resolves in its place
  (`VR_TemporalResolve` returns before the TAA resolve and its sharpening when `dlss::evaluate` succeeds), and the
  window's scene is made with 1 sample whenever TAA or DLSS is chosen (`temporal::windowSamples`: `begin()` needs
  `samples <= 1`, so MSAA under them would switch both off). So with DLSS: no MSAA (Antialiasing and its Shading do
  nothing), no TAA resolve (the TAA row and TAA Sharpening do nothing), DLSS Mode sets the resolution (Render Scale does
  nothing) and nothing resamples after it (the upscaler's Sharpening does nothing). Flat TAA likewise replaces MSAA.
- **One fix**: Upscaling DLSS used to drop MSAA even when DLSS couldn't run (no `nvngx_dlss.dll`, not NVIDIA...), where
  it acts as FSR: no antialiasing at all. Now MSAA goes only when DLSS can run (`dlss::chosen(false)`: the cheap checks,
  as the targets are made before NGX starts).
- **Menu**: the rows that do nothing are dimmed with why (`unavailableBecause`; `msaaRowsOff`, `flatDlssOn` in
  vr_menu_settings.inc): Antialiasing, Anti-aliasing Shading and AA Mode ("Off while Upscaling is DLSS / while TAA is
  on: ... smooths the edges in its place"; in the headset while `vr_taa` runs, two-pass stereo); under flat DLSS also
  TAA (both its rows), TAA Sharpening, Render Scale and the upscaler's Sharpening. A page is built again when that
  state changes (`menuPages.aa`), so the rows follow at once. The settings keep their values (turn DLSS off and MSAA or
  TAA come back as set).
- Test: `dlss_test.sh` checks it (forced unavailable with 4x: the window keeps 4 samples; Quality with 4x, Full shading
  and flat TAA on: 1 sample, 0 TAA resolves, every view through DLSS).

### 9a.9 DLSS, flat TAA and the upscalers in splitscreen (2026-12-01, splitdlss)

His words (2026-12-01, item 20): "DLSS and upscaling do not seem to be correctly applied in splitscreen mode."

- **Why**: flat TAA and DLSS ran only with one view drawn (`flatWanted`, `dlss::active`: `SCR_ViewsDrawn() <= 1`, one
  history), yet their choice still took MSAA away (`windowSamples`). So in splitscreen with DLSS (or flat TAA) chosen
  the tiles had no antialiasing at all and DLSS's render size was never used: plain Render Scale.
- **Now each seat's tile is its own view**: `VR_FlatRenderView` begins the seat's view (`temporal::begin(..., seat)`):
  EyeState `flatView + seat` (its history at its tile's render size, its drawn size, its jump checks), the shared
  motion/mask targets at the window scene's size (every tile drawn in its corner, none remade tile by tile). The
  frame counter moves once a screen frame (a view begun again: `viewsBegun`), so the tiles share the jitter and the
  models' position buffer half, their slots keyed by (entity, seat); each view's motion stamp is its own
  (`frameIndex * 8 + view`).
- **DLSS**: a feature per view in the module (ABI 3: `QvrDlssEval.view`, `QVR_DLSS_MAX_VIEWS` 4), and per view on
  the engine side the shared D3D12 textures (`Dlss::View`): each tile its own history at its own sizes, nothing
  remade tile by tile (3 seats' tiles differ). Mixedseats' desk view beside the eyes still collects nothing
  (`flatViewsCollect`). Frame Generation is off in splitscreen with the reason on its row (one view's HUD-less copy,
  motion and camera).
- **FSR/NIS/Bilinear** already resampled per tile (`R_WarpScaleView` into the tile's `r_refdef.vrect`); it is now
  counted per seat (`upscale::flatResolveStats`) for the test.
- Test: `Misc/quakevr/split_upscale_test.sh` (`vr_split_upscale_test <seats> dlss|fsr`): 2 and 4 seats, DLSS Quality
  and FSR 0.75 with flat TAA: each tile through its own history/feature every frame, never restarted (the seats look 90
  degrees apart), DLSS's output its tile's view and render size the mode's, FSR from the tile's render size into its
  view.

## 9b. Design: DLSS Frame Generation in flat-screen play (2026-12-01, feasibility only)

His words (2026-12-01, item 2): "Can we also add DLSS Frame Generation?"

**Answer: possible, but not on the D3D11 bridge; it needs a D3D12 (or Vulkan) bridge and a paced present. About 2.5-3
rounds. Built 2026-12-01: 9b.4.**

### 9b.1 What the API needs (checked 2026-12-01 against the SDK on the machine)

- The DLSS SDK at C:/OHWorkspace/tools/DLSS (310.9.16) already has everything for NGX-direct frame generation: the
  headers (`nvsdk_ngx_defs_dlssg.h`, `nvsdk_ngx_params_dlssg.h`, `nvsdk_ngx_helpers_dlssg_d3d.h`,
  `nvsdk_ngx_helpers_dlssg_vk.h`), `nvngx_dlssg.dll` and the "DLSS-FG Programming Guide" (SDK 310.7.0). **No download
  needed**; Streamline (NVIDIA's recommended route) is optional, not required.
- **D3D12 or Vulkan only**: the helpers are `NGX_D3D12_CREATE_DLSSG` / `NGX_D3D12_EVALUATE_DLSSG` and the VK pair; there
  is no D3D11 frame generation (nor in Streamline's DLSS-G). So our D3D11 bridge (9a.2, 9a.6) can't host it.
- **Hardware**: RTX 40-series or newer (multi-frame: RTX 50); Windows 10 20H1+, driver 520+. The dev machine's 4090
  qualifies (2x only).
- **Inputs per real frame**: the final back buffer (after the tone curve, at the window size), depth and motion vectors
  (the same as DLSS's: ours already, render size allowed), camera matrices (view-to-clip, clip-to-prev-clip, position,
  axes, near/far, FOV), a reset flag; recommended: a **HUD-less** copy (the frame before the 2D pass) and/or a
  premultiplied UI layer, else the HUD, crosshair, console and menus get interpolated and smear.
- **Presenting is ours**: EvaluateFeature writes the generated frame (and optionally a copy of the real one); the app
  presents the generated frame at once and the real one half a frame later, at even spacing, "typically" from a present
  thread. **Reflex is required in practice** (frame generation adds a frame of latency; Reflex's sleep and markers keep
  the queue empty), which we have, but on D3D11.

### 9b.2 Route: a D3D12 bridge (the D3D11 one's successor)

1. **D3D12 device on GL's adapter** (the LUID from `GL_EXT_memory_object_win32`'s `GL_DEVICE_LUID_EXT`), one direct
   queue, a flip-model swapchain on the SDL window (as 9a.6).
2. **Sharing**: `WGL_NV_DX_interop2` is D3D9/10/11 only, so D3D12 textures go to GL through
   `GL_EXT_memory_object_win32` (`glImportMemoryWin32HandleEXT`, `GL_HANDLE_TYPE_D3D12_RESOURCE_EXT`, a committed
   resource made with `D3D12_HEAP_FLAG_SHARED` and its NT handle) and the hand-overs through
   `GL_EXT_semaphore_win32` (`GL_HANDLE_TYPE_D3D12_FENCE_EXT`: GL signals, the D3D12 queue waits, and back). This is the
   same shape as section 9's Vulkan interop, with D3D12 objects. The 4090's GL (driver 621.01) exposes
   `GL_EXT_memory_object(_win32)` and `GL_EXT_semaphore(_win32)` (`gl_info`, 2026-12-01).
3. **Reflex on D3D12**: the same NVAPI calls take the D3D12 device (`NvAPI_D3D_SetSleepMode` etc.), plus the
   `PRESENT_START/END` markers per real frame; frame generation also wants `NvAPI_D3D12_SetAsyncFrameMarker` for the
   generated presents (to check in nvapi.h; our vendored `nvapi_reflex.h` would gain its ID).
4. **DLSS super resolution moves to D3D12** too (`NGX_D3D12_CREATE_DLSS_EXT`: one device, one NGX init, one set of
   shared inputs reused by frame generation); the D3D11 bridge stays for nothing else and can go.
5. **Frame generation**: after the final 2D pass (or the HUD-less copy before it), GL hands the window image, the
   HUD-less copy, depth and motion to the D3D12 side; `NGX_D3D12_EVALUATE_DLSSG` writes the generated frame; a
   **present thread** presents it, waits half the measured real-frame interval (Reflex's latency reports or our own
   timer), then presents the real frame. GL never presents while it runs (as Reflex's bridge today).
6. **Settings**: Options > Display and Graphics > Desktop Screen > **DLSS Frame Generation** (Off/2x; 3x/4x on RTX 50),
   needs Reflex (forced On while it runs) and the D3D12 bridge; dimmed with the reason otherwise (not RTX 40+,
   `nvngx_dlssg.dll` missing, the extensions missing, VR on). Off in tests unless asked (it needs the real clock:
   pacing is real time, a `-RealTime` test).

### 9b.3 Blockers and risks

- **Licence/packaging**: `nvngx_dlssg.dll` is under the same NVIDIA RTX SDK licence as `nvngx_dlss.dll` (9a.3): not
  shipped with the GPL exe; it joins question 9's optional-download answer. The code stays in `qvr_dlss.dll`.
- **Work**: the D3D12 bridge with GL memory/semaphore interop (new code, ~1 round, plus porting Reflex and DLSS SR,
  ~0.5), frame generation with the present thread, HUD-less capture and pacing (~1-1.5 rounds). Total **about 2.5-3
  rounds**, of which pacing is the risky part (judder shows only on a real display; headless tests can check the
  presents' count and spacing from the present thread's timestamps, not the look).
- **Our frame loop**: Quake's single thread draws, the present thread only presents D3D12 images, so no engine
  threading change; the menu, console and loading screens would need the UI layer (or frame generation paused while
  they show: simpler first step).
- **VR**: not applicable (the runtime has its own reprojection/motion smoothing).
- Vulkan instead of D3D12 (section 9's helper, `VK_NV_low_latency2` for Reflex, the VK helpers): the same work plus a
  Vulkan SDK in the build; D3D12 is closer to the existing D3D11 code and needs only the Windows SDK.

### 9b.4 As built (2026-12-01, branch agent/dlssfg)

His words (2026-12-01): "Yes, build it". Status: **built and tested headless on the 4090** (2x; 3x/4x are offered and
run as 2x on cards whose NGX reports no multi-frame).

- **The D3D12 bridge replaced the D3D11 one for everything** (Reflex, DLSS and frame generation: one device, one NGX,
  one interop path; reflex_test.sh 3/0 and dlss_test.sh 4/0 unchanged on it). `vr_d3dbridge.cpp`: a D3D12 device on
  GL's adapter (`GL_DEVICE_LUID_EXT`, else the first NVIDIA one), one direct queue, a 3-buffer `FLIP_DISCARD` swapchain.
  Textures are committed resources made shared (`D3D12_HEAP_FLAG_SHARED`, `ALLOW_SIMULTANEOUS_ACCESS`), imported by GL
  with `glImportMemoryWin32HandleEXT` (dedicated) + `glTexStorageMem2DEXT`; one shared fence imported as a GL semaphore
  orders the hand-overs (`lockForGL`: the queue signals, GL waits; `unlockForD3D`: GL signals and flushes, the queue
  waits; no CPU wait). **Pitfall found**: the NT handles must stay open while GL uses the memory (NVIDIA's GL imports on
  its driver thread, later than the call): closing them at once crashed the process (0xC0000409) at the next GL sync.
  The rows' reason "no WGL_NV_DX_interop2" became "no GL_EXT_memory_object_win32 / GL_EXT_semaphore_win32" (forced 2).
- **Module** (`qvr_dlss.dll`, ABI 2): NGX on D3D12 (`NVSDK_NGX_D3D12_*`, `NGX_D3D12_CREATE/EVALUATE_DLSS_EXT` on the
  bridge's command list, barriers COMMON <-> NON_PIXEL_SHADER_RESOURCE / UNORDERED_ACCESS around NGX), plus
  `fgAvailable` (`FrameGeneration.Available`, `DLSSG.MultiFrameCountMax`) and `fgEvaluate` (`NGX_D3D12_CREATE_DLSSG` /
  `NGX_D3D12_EVALUATE_DLSSG`; the feature remade on a size change). An old ABI-1 module reads as "not installed".
- **Frame generation** (`vr_dlssfg.cpp`, `vr_flat_dlss_fg`: Off, 2x, 3x, 4x, default Off; Options > Display and Graphics
  > Scaling > **Frame Generation**, under DLSS Mode): needs Upscaling DLSS (any mode; DLAA keeps the full resolution),
  `nvngx_dlssg.dll` beside the exe and NGX's yes; dimmed with the reason otherwise (`vr_nvidia_force_unavailable` 7: no
  DLL, 8: not RTX 40+). Not in VR (flat-screen rows). Each frame of play:
  - `VR_FrameGenHudless` (gl_screen.c, after the 3D view, before the 2D pass) copies the window into the HUD-less texture;
  - at the present (`VR_ReflexPresent` -> `dlssfg::present`): GL copies the finished frame (GL's rows: depth and motion
    are DLSS's own shared textures in the same rows) and its upright copy; `NGX_D3D12_EVALUATE_DLSSG` makes the
    generated frame(s); the camera is passed in D3D clip terms (y negated for GL's rows, z to 0..1 without clip
    control), GL's column-major matrices as NGX's row-major row-vector ones; jitter and MV scale as DLSS's;
  - a GL compute pass turns each generated frame upright and **puts the real frame's HUD over it** (every pixel where
    the frame differs from the HUD-less copy): NGX's interpolation smeared the status bar and crosshair (43% of the HUD
    pixels moved while turning); with it, 0;
  - the bridge's **present thread** presents the generated frame(s) then the real one on an even beat (`spacing` = the
    real frames' smoothed interval / the multiplier; each present at the previous one + spacing, or on arrival when the
    frame came late). Two sets of images alternate; a set is written again only once its job is presented.
  - Paused (the real frame alone, through the same thread) while a menu, the console or a loading screen shows, or DLSS
    didn't draw; the next generated frame resets NGX's history.
- **Reflex** is forced on while frame generation runs (its row says why), and its frame cap becomes the presents' one:
  the sleep mode's minimum interval is the cap x the multiplier. Debug > Profiling shows the Reflex line ("..., Frame
  Generation 2x") and `dlssfg::statusLine` (frames, paused, present gap and spread); `vr_dlssfg_stats`.
- **Packaging**: Setup's optional NVIDIA DLSS component now also fetches `nvngx_dlssg.dll` from the same tag on NVIDIA's
  GitHub (pinned 7,506,544 bytes, SHA-256 8d59d49b...50c7, NVIDIA's signature; `NvidiaDlss.FrameGeneration`, recorded in
  install.json under component `dlss`); `package-quakevr.ps1` already never zips it. Self-test: the pin against the
  SDK's copy and its signature.
- **Tests**: `Misc/quakevr/dlssfg_test.sh` (4 runs, each ending on `dlssfg_test: N passed, M failed`; the on cases start
  counting at the first generated frame): forced 7 (and 8, 5 read back), Upscaling not DLSS, 2x while turning (every
  frame of play generated, 1 generated : 1 real present, Reflex on with latency reports, HUD smeared 0 of ~38,600 HUD
  pixels), and 2x on the real clock with `host_maxfps 120` (`-RealTime`: gaps generated->real 12.34 ms vs real->generated
  12.38, spread 0.34 ms, in a low-impact run). Review shots: `vr_dlssfg_shot` writes dlssfg_real/hudless/generated
  (raw)/shown.png; a set from e1m1 while turning is in qvr-agents/qtune/scratch/dlssfg_review/.
- Open: `NvAPI_D3D12_SetAsyncFrameMarker` for the generated presents is not used (its interface ID unchecked; markers
  stay the real frame's); judder can only be judged on a real display; 3x/4x untested (no RTX 50 here); the HUD
  overlay takes the real frame's HUD (a change appears half a frame early); frame generation needs DLSS's inputs, so
  Upscaling must be DLSS.
### 9b.5 Frame rates: why 2x made the FPS worse, and the fix (2026-12-01, fgperf)

His words (2026-12-01): "Frame generation seems to make the FPS worse, please look into it." Measured with
`vr_dlssfg_bench <frames>` (new: real and presented FPS on the clock, the main thread's time in the present call and
in Reflex's sleep, the D3D side's GPU time from Reflex's reports, and the present thread's gaps and Present time) in
a visible 1920x1080 window (`-RealTime -Visible`), flat, e1m1 turning, Upscaling DLSS Quality, vsync off, Reflex on in
both columns; RTX 4090, a 3440x1440 359 Hz monitor (a windowed swapchain is composed: presents top out at ~360/s).

| cap | FG Off real = shown | 2x before: real / shown | 2x after: real / shown | present gaps after (gen->real / real->gen) |
|---|---|---|---|---|
| none | 288-360 | 9.3 / 18.6 | 180 / 360 | 2.84 / 2.71 ms |
| 120 | 108-120 | 9.5 / 19.0 | 119.9 / 239.8 | 4.21 / 4.13 ms |
| 200 | 140-199 | 9.3 / 18.6 | 178.7 / 357 | 2.85 / 2.71 ms |

Causes and fixes (`vr_d3dbridge.cpp`, `vr_dlssfg.cpp`, `vr_reflex.cpp`):
1. **A ratchet in the present thread's beat** (the big one): each job's first image waited for the last present +
   spacing, so a job lasted the smoothed real-frame interval; the main thread (2 image sets) then waited on the thread,
   its interval became the jobs' length and fed the spacing back: any slow frame or late wake raised it for good, to
   ~10 real frames a second (the smoothing's 0.1 s ceiling). Now the first (generated) image goes on arrival (not
   sooner than half a spacing after the last present) and the real one a spacing later: a job takes count / (count + 1)
   of the interval and the thread waits out the rest for the next; it never holds the main thread back.
2. **Reflex's limit counted the generated presents**: the driver's minimum interval was the cap x the multiplier
   (real = cap / multiplier, and the driver held the present thread unevenly: 25 real at 120 with only fix 1; the cap /
   the multiplier gave 180 at 120 and 99 at 200). With frame generation Reflex sets no limit; the main loop's own wait
   caps the real frames (`VR_ReflexPaces` 0), so **the FPS limit is the real frames'** and 2x shows twice it.
3. **Two queues**: the swapchain's copies and presents are on their own D3D12 queue (waiting on a `ready` fence the
   work queue signals after GL's hand-over), so a present no longer queues behind the work queue's wait for GL's whole
   next frame; GL waits for the present queue's submitted copies before it rewrites their sources.
4. **The present thread's waits** are on its own high-resolution waitable timer (Sleep woke on 15.6 ms ticks while
   Windows 11 ignores the 1 ms timer resolution of a covered window: longer than a 2-4 ms beat).
5. The HUD-less copy has no hand-over of its own (GL is already after the last NGX pass; present()'s covers it).
6. **The FPS counter** (`scr_showfps`) counts the frames on the screen (x the multiplier while it generates): it
   counted the drawn frames, half of the screen's at 2x, which read as frame generation lowering the FPS.

What it can't do: where FG Off already reaches the display's refresh (uncapped e1m1 on the 4090: 360), 2x halves the
drawn frames for the same shown ones; it pays off when the drawn frames are under half the refresh (heavy maps, high
resolutions, a cap). Not measured here: a GPU-bound scene (e1m1 at 2560x1440 DLAA still reached 360; one run under
another worker's GPU load gave Off 195, 2x 124 / 248, ~2.9 ms a frame for FG's GL<->D3D passes; the HUD pass on
D3D12 would let GL go on during NGX), exclusive fullscreen (independent flip, presents above the refresh with
tearing), vsync on (2x then halves the drawn frames at the refresh, as NVIDIA's own).
Test: `dlssfg_test.sh` case 4 now checks presented >= 1.8 x real and real >= 80% of the cap (118 / 236 at 120).

### 9b.6 Timers, one hand-over fewer, and a beat that lets go (2026-12-20, perf3)

What 9b.4 says about GL's part after NGX (the upright compute pass, the real frame's upright copy) no longer holds.

- **Timers**: every Direct3D 12 command list is timed on the GPU (`d3dbridge::Work`, two timestamps a list, only while a
  bench or Tracy looks). `vr_dlssfg_bench` ends with `dlssfg_gpu:` lines: GL's copies and the lists on one clock, as ms
  from the moment GL had drawn the frame, and the gaps between the images reaching the swapchain. In a Tracy build each
  queue is a lane of its own ("Quake VR Direct3D 12 work" and "present") beside OpenGL's.
- **What they showed** (3440x1440 DLAA, RTX 4090): the full-window passes are cheap (0.02 to 0.05 ms each). Frame
  generation itself and the GL <-> D3D hand-overs round it are the cost.
- **The images are drawn into the swapchain by Direct3D** (`dlss/qvr_present.hlsl`, `drawInto`): the right way up, the
  real frame's HUD over the generated one, HDR output's scale undone. GL makes one copy of the finished frame, signals,
  and the main thread goes on with the next frame. (On the GPU the two don't overlap: a GL pass that NGX's list lands in
  stands still for all of it. A pass of 0.05 ms took 3.3 ms in a Tracy capture.) A frame has two hand-overs fewer (GL's wait after NGX and its signal),
  and present()'s first wait is skipped when GL's wait before DLSS's inputs already covers the set (`lockForGLAfter`).
  The shaders are committed compiled (`dlss/qvr_present_shaders.h`): after a change to the .hlsl run
  `Misc/quakevr/make_present_shaders.py` (the Windows SDK's fxc).
- **What it gains**: alone on the machine, 3 runs each, medians: vrstart at 3440x1440 DLAA 2x 170.5 real fps before, 175.1 with the images drawn by Direct3D
  (+2.7%); e1m1 at its 180 (360 presented) with both.
- **Not solved**: with the GPU the limit, a frame or more behind the main thread, both images of a frame are still waiting
  for it at their turns and reach the swapchain 0.02 to 0.04 ms apart: the generated one is covered at once. Starting the
  beat when the GPU has made the frame spaces them evenly but cost 6% of the real frames (164.1): branch agent/pacing.
- **The beat doesn't hold the game back after a slow stretch.** Its interval was a running mean (a fifth of each new
  frame). After a stretch of 25 ms frames a job still lasted most of that, the main thread waited on it for its image
  sets, and the mean learnt from the frames it had held: in the author's traces of 2026-12-20 each such stretch was
  followed by about 25 frames sliding from 15 ms to 7, the wait in "swap". The interval is now the median of the last
  five, and a beat's wait ends as soon as the GPU has made the next frame's images (`nextMade`). `dlssfg_test.sh` case 9
  (`vr_dlssfg_bench <frames> <slow ms>`: 40 slow frames before the ones timed): 5.3 ms a frame against 9.3 with the
  released beat, 5.5 usual (e1m1, alone on the machine).
- **At the display's rate (agent/fgceiling)**: `Present` must never find the swapchain's queue full. It then blocks inside
  the driver until the next refresh, and the main thread's own calls into the driver (GL's semaphore wait, the work queue's
  submissions) wait with it: frames last whole refreshes (2.8, 5.6 or 8.3 ms at 360 Hz). In a trace of e1m1 at that rate
  nearly all of 800 Presents blocked, and 9 in 10 of the main thread's long waits ended within 0.3 ms after one did. The
  swapchain is now a waitable one, and `waitSlot` waits for room before an image is drawn. 2 images queued with frame
  generation, 3 (DXGI's own) without: 2 there made the longest frames longer (p99 5.5 ms against 4.7, shared machine).
  DXGI takes no slot back when the number is lowered: `waitSlot` waits those out, or each switch of frame generation off
  and on adds an image of lag.
- **The lag there**: the main thread waits for the job before last at the end of `present()`, so a full queue can't grow
  back to it. Below the display's rate that job is long done.
- **A bench's GPU ms with frame generation on** goes from GL's first timestamp in a frame to its last. When the GPU is busy
  all the time, NGX's 1.5 to 1.8 ms falls in that span; when the frame starts after it, it doesn't (e1m1: beta 13 4.93 ms, with
  the fix 2.66). Compare GPU ms with frame generation off.
- **`vr_dlssfg_bench`** also prints the ms from a frame's start to its images reaching the swapchain. Reflex's own present
  mark doesn't see the present thread, so its latency is right only without frame generation.
- **Tests**: `vr_dlssfg_test` compares every presented pixel with the window's image and
  NGX's (HDR output too, in floats).

## 9c. DLSS 5 (3D-Guided Neural Rendering) in flat-screen play: which route (2026-12-01, research only)

His words (2026-12-01): "I have used many third-party DLSS5 injectors like Reshade, Optiscaler, ShortFuse, Streamline,
etc. [...] Please do proper research and figure out the best one to use in our scenario. I would also like to add
in-game options to control the DLSS5 settings."

**Answer: no injector's DLSS 5 code should go into our build (route b); the target is NVIDIA's own Streamline
`sl.dlss_nr` inside `qvr_dlss.dll` once NVIDIA publishes it (route c). Until then, "bring your own injector" (route a)
with OptiScaler_DLSSNR is the one that can take our current D3D11 DLSS call; RenoDX's add-on can after 9b moves DLSS
to D3D12. Our part now is small: keep the NGX calls conventional, detect an injector and say so in the menu, an On/Off
row (about 0.3 round). The full options (9c.5) land with the official SDK (about 0.5 round, after 9b's D3D12 bridge).
Nothing downloaded.**

**Superseded (2026-12-01, fgperf): players use RenoDX + ReShade (DX12 install), tested by him 2026-12-01; no in-game
options.** His words: "I've tested it with RenoDX + Reshade and it works perfectly, no need for in-game options." The
DLSS 5 row, its status line, the Debug command, `vr_dlssnr.cpp/.hpp`, `vr_flat_dlss_nr(_dir)` and `dlss_nr_test.sh` were
removed; 9c stays as documentation (9c.8 describes what was built and then removed).

### 9c.1 What DLSS 5 is (checked 2026-12-01)

- **Not an upscaler**: a generative stage after super resolution: "frame color and motion vectors" in, one frame out,
  re-lighting materials towards a photoreal look (NVIDIA developer blog, 22 Sep 2026). First shipped in NBA 2K27 (Sep
  2026), then Hogwarts Legacy and War Thunder; integration "using the same NVIDIA Streamline framework", plus a UE5
  plugin for partners.
- **Controls NVIDIA gives developers** (SIGGRAPH 2026 coverage, developer blog): **Structure Intensity** (0-1: high-
  frequency detail: ambient occlusion, surface detail, reflections, subsurface scattering; "not changing the geometry"),
  **Tone Intensity** (0-1: lighting and the colour response), **three real-time models** chosen per scene, cutscene or
  gameplay, and **masking**: automatic semantic masks (e.g. the main character, own intensity) and engine masks (props
  or asset groups with their own structure/tone, or the effect off). Better input lighting gives better results.
- **Hardware**: officially **RTX 50** (desktop and laptop), RTX Spark, GeForce NOW Ultimate. RTX 40 is promised "after
  RTX 50 optimisation", **no date** (latest reports Oct 2026; nothing official found for November). Nothing for RTX
  20/30. Cost: reports of about half the frame rate on a 5090; a community fork running it before SR (lower resolution)
  cut the hit from ~56% to 25-30% (wccftech, 9 Sep 2026).
- **SDK: not public.** NVIDIA staff on the developer forum (9 and 20 Nov 2026): "not available for public access yet",
  no evaluation licence or preview, partners only; "I doubt it will be another year of wait". Streamline 2.14.1 already
  declares `kFeatureDLSS_NR = 1004` (`sl.dlss_nr`) but ships no plugin, header or guide. NVIDIA names no graphics API;
  a forum question about native D3D11 is unanswered; every community route runs the model on **D3D12** (or Vulkan).
- **The runtime**: `nvngx_dlssnr.dll` ("NVIDIA DLSSNR" 310.8.0.0, ~158 MB), first found in NBA 2K27's early-access
  build (26 Aug 2026), now shipped by the official titles. **Not in the driver**: on the dev machine (driver 621.01) the
  DriverStore has `nvngx.dll` and `nvngx_dlssg.dll` only, and `ProgramData\NVIDIA\NGX\models` only `dlss_override`'s
  `sl.dlss*.dll` (checked 2026-12-01, read only). The model refuses callers whose module path lacks `nvngx.dll`
  (OptiScaler_DLSSNR ships a renamed forwarder for that), and runs on Blackwell; older GPUs (our 4090) need a
  **patched** copy, which third parties upload ("Ada patched"): a modified NVIDIA binary.

### 9c.2 The candidates

| Project | How it gets DLSS 5 | APIs | Needs the game's DLSS/FSR/XeSS? | RTX 40 | Licence | Fit for us |
|---|---|---|---|---|---|---|
| **OptiScaler** (optiscaler org) mainline | no NR; swaps upscalers | DX11 (DLSS native, others via a background D3D12 device), DX12, Vulkan | yes | n/a | GPL-3.0 | base of the fork below |
| **OptiScaler_DLSSNR** (Dagherbou fork, branch `dlss-neural-rendering`, v0.2.0-dlssnr) | drives `nvngx_dlssnr.dll` directly (no NVIDIA integration) over the upscaler's output; user supplies the DLL per game folder; driver 616.56+ | DX12 and Vulkan native, **DX11 through its D3D12 bridge "which now supports DLSS directly"** | yes (DLSS, FSR or XeSS) | patched DLL | GPL-3.0 (colour code from RenoDX, MIT) | **the only one that claims a D3D11 DLSS input today** |
| OptiScaler-DLSSNR-PreSR-Multipass (wilsjo2) | as above, NR before SR | DX12 shown | yes | patched DLL | GPL-3.0 (fork) | experimental |
| **RenoDX DLSS 5 add-on** (clshortfuse, "ShortFuse"; `renodx-dlss5.addon64`, a ReShade add-on) | hooks the game's own **D3D12 NGX** DLSS calls ("only hooks D3D12 NGX entry points", Feeder notes) and adds the NR pass | D3D12 | yes (DLSS) | patched DLL | add-on binary closed, not redistributable (RenoDX repo itself MIT) | after 9b's D3D12 move |
| **ReShade** (crosire) 6.8+ add-on build | host only | DX9-12, Vulkan, OpenGL | - | - | BSD-3 | loader for the add-ons |
| **DLSS5-Feeder** (jlrouzies-fr, now v2.x) | ReShade add-on for games **without** DLSS: builds a DLSS request from ReShade's frame and depth guess, motion from **optical flow** (LumeniteFX Kernel the only provider compiled on GL), evaluates on a private D3D12 device via RenoDX's add-on | D3D11/12, Vulkan, OpenGL (v0.7.0: one 32-bit GL game tested, 64-bit GL untested) | no | patched DLL | not seen | worst inputs; would also filter HUD/menus |
| Installers: **DLSS5-Swapper** (rakanki911, MIT, 2.2.x), **DLSS5oneclick** (faisalkindi; can install kibblerz's **DLSS5 ReShade AIO**, the "dlss5-aio": NR+SR+FG in one add-on for games without DLSS), **DLSS Unlocked** (DLSS Enabler + OptiScaler_DLSSNR, RTX 20-40) | package the above; some bundle NVIDIA's DLL | as above | as above | patched DLL | mixed | for players, not for us |
| **Streamline** (NVIDIA) | official; `sl.dlss_nr` declared, not shipped | D3D11/12, Vulkan (NR's API unknown) | - | when NVIDIA enables it | MIT (plugins under the RTX SDK licence) | **the target** |

Maintenance: all community projects are 3 months old and move weekly against a leaked, undocumented runtime; each
new DLSSNR build can break them.

### 9c.3 How each meets our renderer

- **Our call today**: `qvr_dlss.dll` → NGX D3D11 (`NVSDK_NGX_D3D11_*`, the SDK's static loader) on the bridge's
  D3D11 device; GL draws and presents (DXGI swapchain only with Reflex on). After 9b: NGX D3D12 on a D3D12 device.
- **OptiScaler_DLSSNR**: OptiScaler loads as a proxy DLL beside the exe (`dxgi.dll`/`winmm.dll`/...) and takes over the
  NGX calls; with our D3D11 DLSS it would run NR through its DX11→D3D12 bridge. Unknowns to test: an OpenGL process with
  a D3D11 device and no swapchain (its overlay, Insert, needs a present to draw on: Reflex On gives one), and colour:
  our DLSS runs on the **linear HDR scene before the tone curve** (`IsHDR`), while the model wants a tone-mapped proxy
  (the fork's paper-white / exposure scan handles HDR inputs; the look may be off until tuned).
- **RenoDX add-on**: sees nothing on D3D11; after 9b it would hook our D3D12 evaluate, with ReShade loaded as a proxy
  beside the exe in a GL + D3D12 process (unusual; untested).
- **DLSS5-Feeder** through ReShade's `opengl32.dll`: works without our DLSS but with guessed depth and optical-flow
  motion, on the final frame (HUD, console, menus filtered too), next to our own GL↔D3D interop: the least fit.
- **Placement in our frame**: at DLSS's place, before the warp, bloom, tone curve and the 2D pass, so the HUD and menus
  are untouched (good); the view model (gun, hands) is in the 3D scene and gets filtered unless masked.
- **VR**: out of scope: two independent generative passes would disagree between the eyes, and the cost is ~2x.

### 9c.4 Recommendation and why

1. **Not (b), integrating an injector's DLSS 5 path into `qvr_dlss.dll`**: the interface is reverse-engineered (no
   SDK, no licence; parameters change per DLSSNR build); the runtime's caller-path check is a protection we would have
   to defeat; players have no legitimate source for the DLL except a copy from an official title (under that game's
   EULA) or a leaked/patched one; it runs officially on RTX 50 only (the 4090 needs a modified NVIDIA binary); the
   community code is GPL-3.0 (would turn the MIT module GPL-3.0, against the RTX SDK licence's §4.e that the module
   already lives under, 9a.3). A GPL release can't bundle or fetch the DLL either way.
2. **(c) the official route when it exists**: Streamline `sl.dlss_nr` (MIT Streamline, NVIDIA's plugin and model
   fetched by Setup like `nvngx_dlss.dll`), driven from `qvr_dlss.dll` with the real controls (9c.5). Likely D3D12, so
   it builds on 9b's D3D12 bridge (DLSS SR and frame generation move there anyway). NVIDIA hints at less than a year.
3. **(a) meanwhile, bring-your-own**: no injector code of ours. OptiScaler_DLSSNR is the best candidate for our
   current D3D11 DLSS (the only one with a DX11 path); RenoDX's add-on (+ ReShade) becomes an option after the D3D12
   move; DLSS5-Feeder only as a last resort. We make it friendly: (i) keep our NGX calls standard (feature creation,
   evaluate, jitter, MVs, depth, exposure as the SDK describes; done); (ii) detect an injector (`OptiScaler.ini` or
   `nvngx_dlssnr.dll` beside the exe, `renodx-dlss5.addon64` with `ReShade.ini`) and show it on the DLSS 5 row; (iii)
   one On/Off row that writes OptiScaler's `[DlssNr] Enabled=` (applies at the next start; its other settings live in
   its overlay); (iv) a short "Unsupported: third-party injectors" note in the docs. About **0.3 round**; it needs his
   own injector setup to test the on case (headless tests cover detection and the rows).
4. **Art**: a generative "photoreal" filter on Quake's textures changes the game's look a lot; default Off everywhere.

### 9c.5 In-game options (design)

Options > Display and Graphics > **Scaling**, under DLSS Mode (it is part of the DLSS stage; Frame Generation stays on
Desktop Screen). All flat-screen only, hidden in VR.

- **DLSS 5 Neural Rendering** (`vr_flat_dlss_nr`: Off, On; default Off). Needs Upscaling DLSS (DLAA for native
  resolution); NR runs on DLSS's output, before frame generation (9b), so generated frames carry it.
- **Structure Intensity** (`vr_flat_dlss_nr_structure`, 0-1 in 0.05 steps, default 0.5) and **Tone Intensity**
  (`vr_flat_dlss_nr_tone`, 0-1, default 0.5): NVIDIA's two sliders; defaults to revisit with the SDK's.
- **Model** (`vr_flat_dlss_nr_model`: Default, then the SDK's three models by their names).
- **Keep Natural** (`vr_flat_dlss_nr_mask`, bits, default all on): the engine mask NVIDIA describes, from a small
  per-pixel class target written in the scene pass (beside the motion target): 1 **weapon and hands** (view model), 2
  **sky**, 4 **effects** (particles, sprites, transparent water: our reactive mask already marks these), 8 **monsters**
  (an alternative to NVIDIA's automatic character mask). Each bit sends 0 intensity (or "off") for those pixels.
- **Placement** (`vr_flat_dlss_nr_before_sr`: After DLSS (default), Before DLSS: cheaper, lower resolution): only if
  the SDK allows it (the community's pre-SR trick).
- **Status line** on the row's help and Debug > Profiling: "DLSS 5: NVIDIA Streamline, 4.6 ms" / "DLSS 5: run by
  OptiScaler (its overlay: Insert)" / the reason it can't run; the cost in `vr_profile`.
- **Injector mode** (route a, before the SDK): only the On/Off row is live (written to the injector's ini, "takes
  effect at the next start"); the sliders are dimmed with "set in OptiScaler's overlay (Insert)": its colour and detail
  strengths correspond to tone and structure, but no ini key names for them are documented.
- **Fallbacks** (dimmed with the reason, the setting kept): Upscaling isn't DLSS; DLSS itself unavailable (9a.7's
  reasons); the GPU unsupported (Streamline's feature query: RTX 50 now, RTX 40 when NVIDIA enables it); no NR runtime /
  `sl.dlss_nr` plugin; `qvr_dlss.dll` built without NR; VR on. `vr_nvidia_force_unavailable` gains 7 (no NR runtime)
  and 8 (GPU unsupported) for the tests.
- **Tests**: `dlss_test.sh` gains the forced reasons and the rows' dim states, injector detection with dummy files in
  a test base; the on case only on a supported GPU (skipped with the reason otherwise).

### 9c.6 Downloads (for his OK; none made)

- **To try route (a) on his machine** (never in the repo or Setup): the latest release of
  `github.com/Dagherbou/OptiScaler_DLSSNR` (v0.2.0-dlssnr or newer; a zip, size not listed; GPL-3.0). Only after 9b's
  D3D12 move, for RenoDX's add-on: ReShade 6.8+ with add-on support (reshade.me, a ~5 MB installer, BSD-3) and
  `renodx-dlss5.addon64` (RenoDX Discord, closed, not redistributable). `nvngx_dlssnr.dll` is his own copy (from a game
  he owns; on the 4090 only a patched copy runs: his call).
- **Route (c)**: nothing until NVIDIA publishes the DLSS 5 SDK / Streamline's `sl.dlss_nr` (Streamline on
  `github.com/NVIDIA-RTX/Streamline`, MIT; the plugin and model under the RTX SDK licence, fetched by Setup).

### 9c.7 Sources (2026-12-01)

- NVIDIA developer blog (22 Sep 2026): https://developer.nvidia.com/blog/whats-new-for-game-developers-dlss-5-with-3d-guided-neural-rendering-nvidia-ace-updates-and-new-rtx-kit-capabilities
- NVIDIA staff on SDK access (Nov 2026): https://forums.developer.nvidia.com/t/official-dlss-5-neural-rendering-plugin-access-for-unreal-engine-5-8-2/382731 ;
  Streamline 2.14.1's `kFeatureDLSS_NR`: https://forums.developer.nvidia.com/t/dlss-5-neural-rendering-sdk-access-for-a-custom-windows-engine/384226
- Hardware: https://www.tomshardware.com/pc-components/gpus/dlss-5-officially-launches-inside-nba-2k27-limited-to-rtx-50-series-gpus-for-now-nvidia-promises-to-bring-neutral-rendering-tech-to-rtx-40-series-soon ,
  https://www.pcguide.com/news/dlss-5-will-be-coming-to-rtx-40-series-gpus-says-nvidia-after-more-rtx-50-optimization-expected-later-this-fall/
- Controls: https://www.pcgamer.com/hardware/nvidia-finally-reveals-what-controls-devs-actually-have-for-dlss-5-and-dont-worry-folks-there-are-two-main-sliders-to-control-the-ai-filter/ ,
  https://www.pcguide.com/news/nvidia-just-showed-off-more-dlss-5-to-explain-how-it-preserves-artistic-intent-with-controls-for-developers/
- The runtime leak: https://guru3d.com/story/first-dlss-5-runtime-discovered-in-nba-2k27-pc-build/ ; how the community routes
  work: https://heldgames.com/guides/dlss-5-feeder-explained
- OptiScaler: https://github.com/optiscaler/OptiScaler ; the NR fork: https://github.com/Dagherbou/OptiScaler_DLSSNR ,
  https://newreleases.io/project/github/Dagherbou/OptiScaler_DLSSNR/release/v0.2.0-dlssnr ; pre-SR fork:
  https://wccftech.com/dlss-5-performance-cost-cut-in-half-with-experimental-optiscaler-mod/
- DLSS5-Feeder (OpenGL, D3D12-only add-on hooks): https://newreleases.io/project/github/jlrouzies-fr/DLSS5-Feeder/release/v0.7.0
- Installers: https://sourceforge.net/projects/dlss5-swapper/files/ , https://newreleases.io/project/github/faisalkindi/DLSS5oneclick/release/v0.13.15 ,
  https://www.tomshardware.com/pc-components/gpus/all-in-one-dlss-unlocked-mod-brings-dlss-5-and-multi-frame-gen-to-rtx-20-30-and-40-series-hybrid-tool-taps-amd-fsr-3-1-to-boost-frame-rates-up-to-6x
- RenoDX's add-on (RenoDX Discord, #dlss5): https://www.nexusmods.com/site/mods/2228 , https://github.com/clshortfuse/renodx

### 9c.8 As built: the DLSS 5 row (2026-12-01, dlss5opt) and the player's instructions (unsupported)

**Removed the same day (fgperf): players use RenoDX + ReShade (DX12 install), tested by him 2026-12-01; no in-game
options.** What follows is the record of what was built.

Route (a) of 9c.4, nothing else: no injector code, no NVIDIA DLL, nothing downloaded; Quake VR never loads or calls them.

- **Detection** (`Quake/vr/vr_dlssnr.cpp`): next to the exe, OptiScaler's DLL (`OptiScaler.dll`, or the proxy names
  its README uses: `dxgi.dll`, `winmm.dll`, `version.dll`, `dbghelp.dll`, `d3d12.dll`, `wininet.dll`, `winhttp.dll`,
  `OptiScaler.asi`) **and** `OptiScaler.ini` with a `[DlssNr]` section (mainline OptiScaler has none: the row says
  so); `nvngx_dlssnr.dll`; `renodx-dlss5.addon64` and `ReShade.ini` (status only: RenoDX's add-on hooks D3D12 DLSS,
  not ours yet). Whether the proxy is loaded in the process (the module list, by name and folder); its version read
  from its file's `VS_FIXEDFILEINFO` bytes (never loaded). The card: NVIDIA's rule from `GL_RENDERER` (GeForce RTX
  50xx desktop/laptop, Blackwell RTX PRO, RTX Spark/GB10).
- **Row**: Options > Display and Graphics > Scaling, under DLSS Mode: **DLSS 5 Neural Rendering** (`vr_flat_dlss_nr`,
  Off/On, default Off; flat-screen only, hidden in VR under Hide). Not archived: it mirrors the ini's `[DlssNr]
  Enabled=` (read at the first look, after the engine's start, so the default stays Off); a change writes only that
  value (`true`/`false`; spacing, comments, line endings and every other byte kept; the key added under the header
  when missing), through a temporary file, with `OptiScaler.ini.qvr-backup` made the first time (never overwritten).
  It applies at the next start. No injector: dimmed with the reason (pointing here). A status line under it (40
  characters): no injector / no `nvngx_dlssnr.dll` / not an RTX 50 / needs Upscaling DLSS / applies at the next start /
  "OptiScaler <version>". Debug > Profiling: **DLSS 5 Injector in the Console** (`vr_dlss_nr_status`: everything found).
- **9c.5's other rows not built**: OptiScaler_DLSSNR documents no ini keys for intensity, tone, model or masks (its
  overlay sets them), so they wait for NVIDIA's SDK (`sl.dlss_nr`, route c).
- **Test**: `Misc/quakevr/dlss_nr_test.sh <tree>` (`vr_dlss_nr_test <folder>`: fake injectors in a fresh scratch
  folder, never the game's; the row's mode on the flat screen and in the mock headset). The On case on a real
  injector is his to try (it needs his own DLLs; officially an RTX 50).

**Player's instructions (unsupported; nothing from us to download).** DLSS 5 isn't part of Quake VR. A player who
already uses the third-party **OptiScaler_DLSSNR** fork (GPL-3.0) can try it at their own risk: (1) put its files
next to `quakevr.exe`, its DLL renamed as its README says for D3D11 games (`dxgi.dll` is the likely one: our DLSS
creates a D3D11 device; untested), with its `OptiScaler.ini`; (2) put their own copy of `nvngx_dlssnr.dll` there (from
a game they own; officially it runs on RTX 50 cards only); (3) in Quake VR: Upscaling **DLSS**, then **DLSS 5 Neural
Rendering On**, and restart; NVIDIA Reflex On gives OptiScaler's overlay (Insert) a swapchain to draw on, where its
strengths are set. To undo: the row Off (or restore `OptiScaler.ini.qvr-backup`) and remove the injector's files.
Expect breakage with each new DLSSNR build; report issues to the injector's authors, not to Quake VR.

## 10. Staged plan and effort

Effort is given in agent rounds (a round is one of our feedback rounds, like ROUND19/20). Each stage ends with
something the author can see on the HMD.

| stage | content | effort | done when |
|---|---|---|---|
| **2a Motion vectors** | new `vr_temporal.cpp/.hpp`; per-eye current and previous unjittered view-projections; the per-entity side table and its hooks in `r_alias.c`/`r_world.c`; the MV and mask textures in the eye framebuffers; the motion pass (alias, moved brush entities, opaque swelling liquids, sky); the camera/mask compute pass; stencil bit 4 for blended `gfx` draws and haze; `invariant gl_Position` in the alias vertex shader; `vr_temporal_debug` views 1–3; MV/mask in `vr_eyeshot` | 1 round | the reprojection test (debug 3) holds still while walking, turning, riding a lift, swinging a weapon, watching a monster and standing in waves, **in each eye separately** |
| **2b Jitter + TAA** | Halton jitter in `VR_OverrideProjection` (only with a temporal mode); the TAA compute pass and per-eye history; resets; MSAA off and alpha-to-coverage fallback in temporal modes; scene-dither off; `vr_aa_mode` (MSAA / TAA) in the Graphics menu; profile scopes; RCAS sharpening strength | 1 round, plus 0.5 round of HMD tuning | TAA at native looks at least as clean as 4x MSAA on e1m1's railings and fences at comparable cost, with no ghosting on the hands |
| **2c Upscaler slot** | the render-size/display-size split of the eye framebuffers (section 8); `R_WarpScaleView` from the temporal output; mip bias from the upscale ratio; presets; rebase on stage 1's FSR 1 | 0.5 round | TAA runs with render scale 1.0 and the post-processing at display size; FSR 1 still works without a temporal mode |
| **3a Interop + DLSS** | `qvr_upscale_api.h`; `vr_upscale.cpp` (load, import, semaphores, per-eye evaluate); the helper's Vulkan core and NGX backend; `DLAA`/`Quality`/`Balanced`/`Performance` modes and a preset cvar; failure reasons in the menu; a CMake target off by default; documentation of how to get `nvngx_dlss.dll` | 1–1.5 rounds | DLAA and DLSS Quality in the HMD; per-eye GPU time of the DLSS work in `vr_profile` |
| **3b FSR 3.1 (optional)** | the FidelityFX Vulkan backend in `qvr_fsr.dll`, shipped with the engine | 0.5–1 round | FSR 3.1 Quality in the HMD on the same inputs |
| 3c Out-of-process helper (optional) | section 9.1's variant | 1 round | same as 3a, with the helper in its own process |

The total for the recommended path (2a, 2b, 2c, 3a) is about **4–4.5 rounds**, plus about 1 round for FSR 3.1 and
another for out-of-process, if wanted.

Why this order:

- The vectors are the part everyone gets wrong, and every upscaler needs them. Our own TAA shows mistakes plainly
  and is useful on its own on any GPU.
- The render/display split is needed by every temporal upscaler, so it comes before the helper.
- DLSS before FSR because it is the author's target and developing it privately raises no licence issue. FSR 3.1 is
  cheap once the interop exists.
- The FSR 2 OpenGL port is not recommended: it is slow, has a known depth bug, and is an older FSR.

## 11. Risks

- **DLSS cost at our resolution.** 3–4.7 ms for both eyes with the transformer presets (scaled from NVIDIA's 4K
  table) is a large part of 8.33 ms. At 120 Hz, DLAA may not fit next to the scene. Mitigations: DLSS Quality or
  Balanced (the cost follows the output size, so it barely drops), the CNN preset if still offered (about 1.5 ms),
  90 Hz, or DLSS only where the scene is heavy. Measure it early in 3a with a stub scene.
- **Interop and synchronisation.** Semaphore signal/wait per eye serialises GL and Vulkan. It stays GPU-side, but a
  mistake stalls the CPU (e.g. `glFinish` or waiting on a fence the wrong way) and shows up as a missed frame at
  120 Hz. Depth/stencil sharing is untested territory (we copy depth instead). Two GL memory-object imports per eye
  per size change, and VRAM for two sets of images (inputs, outputs, DLSS's own ~300–450 MB per 4K-equivalent
  feature, times two eyes): about 1.5 GB in all, fine on 24 GB.
- **Quality on Quake content.** Quake's textures are low-frequency, but its lighting flickers (light styles),
  liquids warp and many effects are additive. Where the mask is wrong, expect ghosting on particles, lava and
  teleporters, and smearing on the wrist gadget's CRT screens and ammo counters (animated textures, no vectors). The
  mask needs care: those screens may want the reactive bit too.
- **Hands and weapons.** They move fastest across the view and are closest to the eye. Wrong or missing previous
  transforms (a weapon switch, a morph, two-handed grip hand-offs, the recoil zero-blend) show as streaks exactly
  where the player looks. Every VR-specific vertex modifier in the alias shader (`ZeroBlend`, morph) must be
  evaluated for the previous frame too, or the entity reset.
- **Stereo consistency.** Different reconstruction per eye is visible as rivalry, sparkle in one eye only. Use the
  same jitter in both eyes and validate each eye's vectors on its own (cf. the UE instanced-stereo bug).
- **Interaction with the other agent's stage 1.** Both touch `vr_stereo.cpp`'s eye framebuffers and the
  render-scale path. Land stage 1 first; 2c rebases on it.
- **Licence drift.** NVIDIA can change the licence; Blender's official position is still pending. Keep the helper
  separable so a takedown or change affects only the optional download.
- **Driver/runtime variety.** VDXR vs SteamVR (both GL), non-NVIDIA GPUs (DLSS unavailable; FSR/TAA only), GPUs
  without `GL_EXT_memory_object_win32` (TAA only).

## 12. Open questions for the author

1. **Distribution**: is DLSS for your own use for now (then no licence constraint applies until release), or do you
   want it in public releases? If public: in-process `qvr_dlss.dll` as a separate download (the vkquake-rt/Blender
   precedent), or the stronger out-of-process helper (+1 round)?
2. **Helper licence**: MIT for the helper's own source (and `qvr_upscale_api.h`)? You would be its only author, so
   you can choose it.
3. **Is FSR 3.1 worth a round?** It matters for AMD/Intel users, and our TAA plus FSR 1 may be enough for them.
4. **Default anti-aliasing**: should TAA replace 4x MSAA as the default once it passes, or stay an option? (Meta's
   and Valve's MSAA advice was for sharper, lower-resolution panels and older TAA.)
5. **Performance target**: must DLAA hold 120 Hz on e1m1-class scenes, or is 90 Hz acceptable with DLSS? This
   decides whether DLAA or Quality is the headline mode.
6. **Snap turn and teleport**: reset the history (a one-frame aliased flash) or keep it (brief disocclusion
   ghosting)? This is a comfort and taste call to try on the HMD.
7. **Scope of motion vectors for liquids**: are opaque waving lava and slime common enough in the maps you play to
   justify the previous-frame ripple state? Otherwise liquids go in the reactive mask.
8. **Same jitter in both eyes** (recommended), or also try decorrelated jitter as an experiment?
9. **Flat DLSS packaging (9a.3)**: a separate optional DLSS download (recommended), the installer fetching
   `nvngx_dlss.dll` from NVIDIA's GitHub, or bundled in the main zip (the RTX SDK licence's §4.e against the GPL)?
   Reflex needs no DLL and ships in the main build either way. (2026-12-01, the open distribution question for DLSS:)
   the engine never bundles `nvngx_dlss.dll` (nor `qvr_dlss.dll`, built against the SDK: the packager leaves both
   out); it uses them when they're next to the exe, and the DLSS Mode row says which is missing otherwise (9a.7).
   Still his call, for both files: (a) an optional `QuakeVR-DLSS.zip` beside the release that
   the player unpacks next to the exe (or the installer's optional component installing it), or (b) the installer
   fetching `nvngx_dlss.dll` from NVIDIA's own GitHub release at install time. Both keep the main zip GPL-clean.
   **Answered 2026-12-01: "Fetched by the installer, optionally"** (done in agent/dlssfetch): `qvr_dlss.dll` ships
   beside the exe with `licenses/nvidia-dlss.txt`; Setup's optional, unticked "NVIDIA DLSS" component downloads
   `nvngx_dlss.dll` 310.9.16 from NVIDIA's GitHub (size, SHA-256 and NVIDIA's signature checked; Installer/README.md).
   Caveat for him: section 3.3 lists "the helper in the GPL release zip" as high risk, and the module links
   `nvsdk_ngx_d.lib` (not the header-only loader 3.3 assumed); `package-quakevr.ps1 -NoDlssModule` leaves it out.
10. **SDK fetch (9a.5)**: may a worker fetch the DLSS SDK and NVAPI from NVIDIA's GitHub into C:/OHWorkspace/tools?
   (2026-12-01) His relayed "Download both" wasn't usable by the worker (approvals for downloads must reach it from him
   directly); NVAPI is no longer needed (Reflex is done without it). DLSS needs only the DLSS SDK: clone it yourself
   into C:/OHWorkspace/tools/DLSS, or approve it in the worker's own session.

## 13. Sources

DLSS and NVIDIA:

- DLSS SDK releases: https://github.com/NVIDIA/DLSS/releases
- DLSS Programming Guide (v310.6.0 in the repo): https://github.com/NVIDIA/DLSS/blob/main/doc/DLSS_Programming_Guide_Release.pdf
- NVIDIA RTX SDKs License (14 Mar 2024): https://raw.githubusercontent.com/NVIDIA/DLSS/main/LICENSE.txt
- NGX run-time loader header: https://raw.githubusercontent.com/NVIDIA/DLSS/main/include/nvsdk_ngx_loader.h
- Streamline (licence MIT with exceptions): https://github.com/NVIDIA-RTX/Streamline , https://raw.githubusercontent.com/NVIDIA-RTX/Streamline/main/license.txt
- DLSS 4.5 announcement: https://www.nvidia.com/en-us/geforce/news/dlss-4-5-dynamic-multi-frame-gen-6x-2nd-gen-transformer-super-res/
- DLSS 5: https://nvidianews.nvidia.com/news/nvidia-dlss-5-delivers-ai-powered-breakthrough-in-visual-fidelity-for-games , https://www.nvidia.com/en-us/geforce/news/dlss-5-3d-guided-neural-rendering/
- DLSS 5 DLL leak: https://www.techpowerup.com/352033/nvidia-dlss-5-dll-leaked-by-nba-2k27-early-access-build-heres-our-analysis , https://heldgames.com/guides/dlss-5-swapper-emulators

Licensing precedents:

- Quake II RTX and DLSS/GPL: https://wccftech.com/quake-ii-rtx-patch-adds-amd-fsr-hdr-support-dlss-cant-be-added/ , https://www.techspot.com/news/93124-quake-ii-rtx-receives-support-hdr-amd-fsr.html
- vkquake-rt releases (DLSS zip, user-downloaded `nvngx_dlss.dll`): https://github.com/sultim-t/vkquake-rt/releases , https://github.com/sultim-t/RayTracedGL1 , https://github.com/sultim-t/prboom-plus-rt/releases
- Blender DLSS PR and discussion: https://projects.blender.org/blender/blender/pulls/153077 , https://www.phoronix.com/news/NVIDIA-DLSS-Blender , https://www.creativebloq.com/3d/nvidias-game-changing-dlss-is-finally-coming-to-blender
- OBS NVIDIA effects: https://github.com/obsproject/obs-studio/pull/7466
- OptiScaler: https://github.com/optiscaler/OptiScaler ; dxvk-nvapi: https://github.com/jp7677/dxvk-nvapi
- Godot DLSS proposal: https://github.com/godotengine/godot-proposals/issues/2239
- RBDOOM-3-BFG 1.6.0: https://github.com/RobertBeckebans/RBDOOM-3-BFG/releases/tag/v1.6.0
- GPL-2 text (system library exception): https://www.gnu.org/licenses/old-licenses/gpl-2.0.html
- FSF GPL FAQ (plug-ins, incompatible libraries, system library exception, aggregation): https://www.gnu.org/licenses/gpl-faq.html#GPLPlugins , https://www.gnu.org/licenses/gpl-faq.html#GPLIncompatibleLibs , https://www.gnu.org/licenses/gpl-faq.html#SystemLibraryException , https://www.gnu.org/licenses/gpl-faq.html#MereAggregation

Interop and bridges:

- EXT_external_objects (+ _win32): https://registry.khronos.org/OpenGL/extensions/EXT/EXT_external_objects.txt
- nvpro-samples: https://github.com/nvpro-samples/gl_vk_simple_interop , https://github.com/nvpro-samples/gl_vk_raytrace_interop , https://github.com/nvpro-samples/gl_vk_threaded_cadscene
- Interop pitfalls: https://github.com/vulkano-rs/vulkano/pull/1734 , https://community.amd.com/t5/opengl-vulkan/vulkan-opengl-interoperability-problems/td-p/153904
- DLSS5-Feeder (GL via D3D12): https://github.com/jlrouzies-fr/DLSS5-Feeder/releases/tag/v0.7.0
- dlss5-opengl-bridge: https://github.com/NoelGamer/dlss5-opengl-bridge
- Minecraft: https://github.com/Minecraft-Radiance/Radiance , https://github.com/SimonVitzethum/Vulkanfish , https://github.com/Quiet-Wolfe/VulkanMod-DLSS , https://github.com/MCRcortex/vulkanite

FSR and XeSS:

- FidelityFX SDK: https://github.com/GPUOpen-LibrariesAndSDKs/FidelityFX-SDK ; FSR 4 status: https://videocardz.com/newz/amd-releases-fidelityfx-sdk-2-0
- FSR 2 README (jitter, mip bias, masks, cost): https://github.com/GPUOpen-Effects/FidelityFX-FSR2/blob/master/README.md
- FSR 2 OpenGL port: https://github.com/JuanDiegoMontoya/FidelityFX-FSR2-OpenGL , https://juandiegomontoya.github.io/porting_fsr2.html
- XeSS: https://github.com/intel/xess , https://raw.githubusercontent.com/intel/xess/main/LICENSE.txt

TAA and VR:

- Karis 2014, High Quality Temporal Supersampling: https://advances.realtimerendering.com/s2014/
- Playdead INSIDE TAA (code and GDC 2016 slides): https://github.com/playdeadgames/temporal
- Tardif, TAA starter pack: https://alextardif.com/TAA.html
- Yang, Liu, Salvi 2020 survey: https://onlinelibrary.wiley.com/doi/abs/10.1111/cgf.14018 ; notes: https://interplayoflight.wordpress.com/2020/05/30/a-survey-of-temporal-antialiasing-techniques-presentation-notes/
- Vlachos, Advanced VR Rendering (GDC 2015): https://media.steampowered.com/apps/valve/2015/Alex_Vlachos_Advanced_VR_Rendering_GDC2015.pdf
- Meta MSAA guidance: https://developers.meta.com/horizon/documentation/native/android/mobile-msaa-analysis/
- Half-Life: Alyx analysis: https://petrakeas.medium.com/half-life-alyx-performance-analysis-or-why-low-graphic-settings-produce-a-sharper-image-4d17fb8c19bb
- Unity URP anti-aliasing: https://docs.unity3d.com/6000.1/Documentation/Manual/urp/anti-aliasing.html
- UE DLSS VR ghosting: https://forums.developer.nvidia.com/t/dlss-plugin-in-unreal-engine-5-6-causing-smearing-and-ghosting-in-vr/337856 ; secondary-eye velocity bug: https://github.com/DisplayXR/displayxr-unreal/issues/55
- VR DLSS titles and reports: https://roadtovr.com/into-the-radius-vr-nvidia-dlss/ , https://www.nvidia.com/en-us/geforce/news/computex-2022-rtx-dlss-game-updates/ , https://forums.flightsimulator.com/t/new-dlss-4-v310-1-is-amazing-in-vr/700364 , https://forum.dcs.world/topic/368163-dlss-4/ , https://msfsaddons.com/2026/01/17/how-to-finally-fix-msfs-2024-cockpit-smearing-with-dlss-4-5/
- Runtime reprojection: https://www.uploadvr.com/virtual-desktop-synchronous-spacewarp/ , https://roadtovr.com/steamvr-motion-smoothing-asw-alex-vlachos/ , https://developers.meta.com/horizon/documentation/unity/unity-asw/
