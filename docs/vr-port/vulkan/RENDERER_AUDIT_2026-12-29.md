# Quake VR UNLEASHED Vulkan renderer review

29 December 2026 · `next` at `0afb6d36b3` plus the working tree · Windows x64, development Release, RTX 4090, NVIDIA 621.47

**I would block sign-off on mixed headset/desktop co-op and real SpaceWarp until the first three defects below are fixed.** Three-player flat co-op also needs an allocation regression test before performance sign-off. The most useful next performance measurement is a cold and warm run of a multi-view fight with image creation, pipeline waits and index-buffer copies counted per frame.

I reviewed the integrated renderer, including outstanding local changes such as the pipeline list. I used the earlier OpenGL code for selected comparisons. “Inherited” identifies a problem also present in the earlier implementation. Other findings describe the current code without assigning a particular author or commit. The tests used isolated build and game directories. No engine, shader, game data or configuration edits are part of this review.

**Evidence levels** · Reproduced means an executed check showed the specific failure or cost. Traced means the branch and data flow establish the problem or a conditional risk. Experiments need measurements. Counts of calls, bytes and pixels describe work. Changes in frame time require a timed comparison.

### Coverage by play mode

| Mode | Checked in this review | Highest-priority follow-up |
|---|---|---|
| Headset | Mock stereo views and real GPU draws with the runtime flip and external depth binding reproduced separately | Fix 1.1–1.2, then compare both eyes and depth on physical hardware with SpaceWarp enabled. |
| Flatscreen | E1M1, swapchain recreation, DLAA pans, motion readback, shutdown | Correct camera vectors (1.5). Verify full teardown after NGX use (1.8). |
| Local split | Three active desktop seats with unequal extents and two bloom settings | Eliminate repeated image creation (1.4). Compare damage effects and lights in each tile (2.3, 2.5). |
| Headset plus desktop | Two players on mock XR. Final window and offscreen image compared with OIT off and on | Fix window ownership (1.3, 2.2), then exercise skipped headset frames. |
| Network multiplayer | Separate VR mock and flat clients on loopback with dedicated and listen servers | Verify temporal validity and shadows across replicated alpha changes (2.1, 2.6). Repeat with latency and loss. |

P1 findings affect core image correctness or create substantial recurring work. P2 findings concern narrower defects and performance work to prioritize by measurement. P3 covers portability hardening. Sections 1 and 2 separate observed failures from source analysis. Section 3 covers optimization, section 4 covers cleanup and section 5 lists the tests and reproduction steps.

## 1. Failures and costs reproduced here

### 1.1 P1 · The runtime SpaceWarp pass reads one source row for the whole eye

**Reproduced with the production shader on both Vulkan profiles.** In [vr_spacewarp.cpp](../../../Quake/vr/vr_spacewarp.cpp#L297) the pass flips for runtime images and then binds an empty view. [vk_descriptor.c](../../../Quake/vk/vk_descriptor.c#L198) supplies a zero buffer for absent blocks. [prelude.glsl](../../../Quake/shaders/prelude.glsl#L81) therefore computes Y as zero minus fragment Y. [spacewarp.frag](../../../Quake/shaders/temporal/spacewarp.frag#L23) clamps that to row 0 for both the depth lookup and the motion lookup at line 44. Horizontal variation survives. The normal mock explicitly turns this flip off.

I submitted an 8 × 8 motion field with a distinct horizontal vector in every row, valid stamps and matching depth, then read the output. The table shows X multiplied by 16 in image storage order.

| Pass | Output by row | Layer errors |
|---|---|---:|
| Unflipped, empty view as in the mock | 1 2 3 4 5 6 7 8 | 0 |
| Flipped, empty view as at runtime | **1 1 1 1 1 1 1 1** | 0 |
| Flipped, target height supplied | 8 7 6 5 4 3 2 1 | 0 |

Use [R_EyesBlockFlipped](../../../Quake/r_passes.c#L224) or a smaller common helper to populate the output extent before binding. Keep the shader’s separate vector sign conversion. Test asymmetric depth and horizontal and vertical motion with different input and output extents, both eyes, and an offset subimage. Make an empty target block a development error for flipped shaders that consume the extent. This was an isolated render of the real shader, without a physical compositor.

### 1.2 P1 · Wrapped depth images return to the runtime with color access masks

**Reproduced under synchronization validation.** [OpenXR](../../../Quake/vr/vr_backend_openxr_frame.cpp#L1074) wraps the depth chain created at lines 1135–1140 in depth/stencil attachment layout. [qvk_image_wrap](../../../Quake/vk/vk_image.c#L1075) assigns early and late fragment tests, while [HomeAccess](../../../Quake/vk/vk_image.c#L353) gives every external image color attachment read and write access. [Travel](../../../Quake/vk/vk_pass.c#L826) emits this invalid pair at pass end.

A 64 × 64 D32F image wrapped with that layout and cleared in a flipped depth pass produced **both** `VUID-VkImageMemoryBarrier2-dstAccessMask-03910` and `-03911` under Vulkan 1.3 and 1.1/KHR. See [Khronos stage and access requirements](https://docs.vulkan.org/refpages/latest/refpages/source/VkImageMemoryBarrier2.html). The mock’s owned depth image avoids this branch.

Store layout, stages and access as one external-use description. Depth uses depth/stencil attachment access with the corresponding tests. Preserve the color case and handle density maps separately. Test a real external-style pass followed by a second use. Adding a broader stage mask would leave the wrong resource semantics in place.

**Related diagnostic defect, traced.** [vr_spacewarp.cpp](../../../Quake/vr/vr_spacewarp.cpp#L311) with debug bit 16 requests [synchronous reads](../../../Quake/vr/vr_spacewarp.cpp#L193) of both runtime images. Only primary eyes get transfer-source usage at [vr_backend_openxr_frame.cpp](../../../Quake/vr/vr_backend_openxr_frame.cpp#L904). The SpaceWarp chains at lines 1129–1140 consequently lack `QVK_COPIED` and [qvk_read](../../../Quake/vk/vk_frame.c#L704) refuses them. Request transfer-source usage for a supported diagnostic configuration or capture to an owned target, and tell the user when runtime readback is unavailable.

### 1.3 P1 · The desktop player can see a frozen window beside a working headset

**Reproduced in E1M1 local co-op with a mock headset.** With default flat grading, gamma and contrast 1, software palette off and `r_oit 0`, the desk seat drew the flat look into `composite colors`. No window post pass followed. I compared the window image and the composite ten frames apart, then repeated with `r_oit 1`.

| OIT | Composite hashes | Window hashes | Window post |
|---|---|---|---|
| Off | `9450d16399d20f3c` → `ee0b57c1f2f0e09d` | `1ad39da22187fe0a` → **same** | Absent |
| On | `3e6b865b7c4e2620` → `34e8a7ae801898bc` | `3d23a504f8c76325` → `328e963bac839708` | Present |

[SCR_DrawDeskSeat](../../../Quake/vr/iw/gl_screen_drawsbar.c#L186) draws as the desk player, then restores the headset player and blend. [R_WindowTarget](../../../Quake/gl_rmain.c#L238) had chosen an offscreen image for flat play. At [VID_EndRendering](../../../Quake/gl_vidsdl.c#L941), [R_PostProcess](../../../Quake/gl_rmain.c#L275) asks [R_NeedsPostprocess](../../../Quake/gl_rmain.c#L796) again under the headset seat. Its flat effects are inactive, so the final copy can disappear. OIT happens to force the pass.

Decide the window destination, final pass and owner once per frame. Carry the owner’s blend, projection, warp and UI coverage through presentation. The same issue can affect the palette at [gl_rmain.c](../../../Quake/gl_rmain.c#L389) and underwater warp, since [gl_screen.c](../../../Quake/gl_screen.c#L2388) reports one tile and [vr_water.cpp](../../../Quake/vr/vr_water.cpp#L4342) uses current globals in that case. Those two secondary effects need image tests. Test the final `window` after post, with the two players on opposite sides of water, independent damage flashes, and join/leave.

### 1.4 P1 · Three-player flat split-screen creates 12 Vulkan images per frame

**Reproduced after warmup.** I counted actual calls to `qvk_image_create` by frame and name in a separate build. A 960 × 540 window with auto layout, view size 130 and three active players alternated between a 960 × 270 view and two 480 × 270 views. The flat-look counter advanced exactly 90 times in 30 frames.

| 30 consecutive frames | Flat copy | Bloom down | Bloom up | Total | Per frame |
|---|---:|---:|---:|---:|---:|
| Default flat look and bloom | 60 | 180 | 120 | **360** | **12** |
| Same scene, `vr_flat_bloom 0` | 60 | 0 | 0 | **60** | **2** |

[SCR_LayoutTile](../../../Quake/vr/iw/gl_screen_seattiles.c#L50) produces two different extents. [vr_flatlook.cpp](../../../Quake/vr/vr_flatlook.cpp#L48) has one exact-size copy for all views. [vr_bloom.cpp](../../../Quake/vr/vr_bloom.cpp#L160) and [makeFlat](../../../Quake/vr/vr_bloom.cpp#L277) reuse one exact-size chain. Each wide → narrow → wide cycle replaces the copy and five bloom targets twice. The 1 × 1 mean survives. [qvk_image_ensure](../../../Quake/vk/vk_image.c#L987) destroys and creates on a mismatch. Destruction also [allocates a deferred record](../../../Quake/vk/vk_image.c#L1053). This is driver object creation and CPU heap traffic. The memory suballocator may satisfy the GPU storage without a fresh device allocation.

Keep a bounded set of targets keyed by extent, format and layer count, or use one set per seat and release idle sets. Share equal extents only when their lifetimes are ordered. Move the look-copy request past the direct-source decision in [R_WarpScaleView](../../../Quake/gl_rmain.c#L1738) so the bypass at line 1759 actually avoids requesting scratch. Check the same pattern for [the shared DLSS mask](../../../Quake/vr/vr_temporal.cpp#L567). Require zero steady creates for 2, 3 and 4 seats, odd dimensions, one reduced view, and repeated join/leave. A count of live targets at frame end misses this bug.

### 1.5 P1 · DLSS gets object motion with missing camera motion

**Reproduced at the input, partly inherited.** With DLAA at 960 × 540, FSAA off and `+left` in E1M1, **506,259 of 518,400 pixels** had stamp −1 and exactly zero XY. A repeat had 506,261. Only the remaining pixels had a nonzero vector. The window changed during the pan. The ordinary DLSS test passed eight checks and reported 29 successful evaluations in 30 frames. It does not check the input vector field.

[world.vert](../../../Quake/shaders/world/world.vert#L171) leaves previous clip zero for static surfaces. [temporal_out.glsl](../../../Quake/shaders/common/temporal_out.glsl#L7) encodes this as the camera sentinel. [TAA MotionAt](../../../Quake/shaders/temporal/resolve.comp#L45) reconstructs camera motion using depth and matrices, then accepts object vectors only if their stamp and depth match. [vr_dlss.cpp](../../../Quake/vr/vr_dlss.cpp#L402) and [vk_ngx.cpp](../../../Quake/vk/vk_ngx.cpp#L88) instead pass the raw attachment, with only a scale. [Frame generation](../../../Quake/vr/vr_dlssfg.cpp#L692) reuses it and [declares camera motion included](../../../Quake/vr/dlss/qvr_dlss_module.cpp#L504). The old copy path also lacked camera reconstruction, but its [finite-value guard](../../../Quake/shaders/upscale/dlss_depth.comp) is gone from the active path.

Produce dense, finite, unjittered vectors for NGX. Reuse the validated depth/stamp rule, explicitly handle clear depth, cuts, invalid W and nonfinite values, and share the prepared image with frame generation. The existing [mask dispatch](../../../Quake/shaders/temporal/mask.comp) is a candidate for fusing this work. Compare a static wall under a known yaw with CPU reprojection, then repeat with a moving alias, disocclusion and two differently sized seats. These captures demonstrate missing input motion. I did not measure visible ghosting.

### 1.6 P2 · Successful DLSS views allocate a complete unused TAA history

In the same run the create trace shows two `taa history` and two `taa history depth` images before `DLSS output`. The test reported zero TAA resolves. [ensureHistory](../../../Quake/vr/vr_temporal.cpp#L315) creates and clears two RGBA16F and two R32F images on first use or resize. [The caller](../../../Quake/vr/vr_temporal.cpp#L815) marks them in use every frame before [the DLSS early return](../../../Quake/vr/vr_temporal.cpp#L874). That is 24 bytes per render pixel, about 11.9 MiB in this run or 190 MiB at 3840 × 2160 DLAA, before allocator overhead. The images stay resident between resizes.

Ensure and touch those images only when the built-in resolve or debug display actually uses them. Allow idle trimming after a switch. Make fallback on an NGX failure allocate a valid current extent and start with invalid history. Test the first fallback frame, return to DLSS, resize and seat removal.

### 1.7 P2 · First-use pipeline compilation still reaches gameplay

The mixed run logged two `PIPELINE MISSED` water draws with `OIT=0,DITHER=0`, alpha blend and WORLD_WIND at 4× MSAA, one R11G11B10F/D32FS8 with rate shading and one RGBA16F/D32FS8. The PC and mobile mock eye runs each logged an opaque LIQUID water miss. [Use](../../../Quake/vk/vk_pipeline.c#L842) calls `Make` synchronously on a fresh entry and waits on a condition variable for a queued one. The “patient” flag suppresses the diagnostic. It does not remove that work.

[The warm list](../../../Quake/shaders/pipelines.txt#L255) also has unflipped SpaceWarp test rows at 255 and 713, while [the key](../../../Quake/vk/vk_pipeline.c#L830) distinguishes the flip for this shader. Check the selected motion/depth formats. The HDR present rows at 196, 674 and 1407–1408 cover float formats, while [the HDR10 path](../../../Quake/vk/vk_window.c#L216) can draw to 10-bit output. Those last two are predicted gaps, separate from the observed water misses.

Record first-use CPU compile time and queued wait time even when logging is suppressed. Warm the reachable keys after actual output formats, sample counts and eye topology are known. Prioritize active settings before optional ones. Replay cold and warm cache runs through water, the first shot, portals and mode changes. Inspect p99, worst-frame time and XR interval misses. The longer mobile run also logged rain, rain splash and sun-volume composite misses at RGB10_A2/D24S8 4×. I did not time the individual stalls.

### 1.8 P2 · DLSS shutdown repeatedly hits the five-second process watchdog

**Reproduced with and without Vulkan validation.** Both the short DLSS run and a repeat with 400 extra frames completed the eight DLSS checks, then exited via the watchdog. Added timing marks around [client shutdown](../../../Quake/vr/vr_main.cpp#L3007) and [DLSS shutdown](../../../Quake/vr/vr_dlss.cpp#L600) in the scratch build. The idle wait returned within about 1 ms. The wrapper did not return. In a further run with markers inside [the wrapper](../../../Quake/vr/dlss/qvr_dlss_module.cpp#L538), feature release and both parameter destructions returned, then the call to `m.core.shutdown()` at line 557 did not return before the watchdog.

[Host_Shutdown](../../../Quake/host.c#L1779) starts the timer before client teardown. [The watchdog](../../../Quake/vr/vr_startup.cpp#L489) ends the process before normal Vulkan cleanup. An exit code of zero and a successful DLSS verdict both miss this. I localized the stall to the call boundary. The root cause inside the runtime, driver or interaction with other work is unresolved. The machine was also running other workloads.

Keep the bounded exit for players. Add per-stage shutdown telemetry and have tests require a normal teardown marker as well as a DLSS verdict. Compare a clean launch without DLSS, NGX initialization only, one feature, and frame generation with a warmed cache. Capture thread stacks during the stall and verify the vendor API lifetime contract before changing library unloading or synchronization. A similar early exit occurred once in the mobile profile while a pipeline was still compiling. The longer mobile run exited cleanly.

## 2. Correctness findings established by code inspection

### 2.1 P1 · Returning to opaque can use unwritten alias vertex positions

This can follow a local or network-driven [entity alpha update](../../../Quake/cl_parse.c#L679). [The translucent callback](../../../Quake/vr/iw/r_alias_hooks.c#L99) uses the standard model path. [r_alias.c](../../../Quake/r_alias.c#L1621) books a temporal slot for standard draws. [VR_TemporalAliasMotion](../../../Quake/vr/vr_temporal.cpp#L980) advances the frame and base as if the vertices will be stored. But [r_alias.c](../../../Quake/r_alias.c#L759) suppresses motion on translucent models, and [alias.vert](../../../Quake/shaders/alias/alias.vert#L298) skips the store. A following opaque frame accepts that slot and reads stale positions from the previous half. The Vulkan shader’s write is now gated by `QVR_NO_MOTION`, unlike the earlier store at revision `226b3eae47`.

Use the same eligibility decision to reserve and publish history as to bind the writer. Distinguish “allocated” from “valid previous positions”. Account for [blended-only surfaces](../../../Quake/r_alias.c#L915), culled instances, and the second eye reusing the first eye’s writes. Test a moving, unchanged model going opaque → translucent → opaque. The first returning draw needs an invalid previous base unless a writer actually ran. Check TAA, SpaceWarp and DLSS with two seats and a remote peer. Guard the shared position budget against nonwriters too.

### 2.2 P1 · A skipped headset frame can replace the desktop player’s view

[eyesDue](../../../Quake/vr/vr_stereo.cpp#L2119) and [VR_RenderView](../../../Quake/vr/vr_stereo.cpp#L2158) return false on `shouldRender == false`, missing tracking or an inactive XR frame. [SCR_UpdateScreen](../../../Quake/gl_screen.c#L2394) then takes the normal flat fallback using the current headset seat. Only the successful XR branch reaches `SCR_DrawDeskSeat`. A desktop player who remains joined can lose their camera and HUD at exactly the time the headset suppresses layers.

Route the desktop destination by seat ownership independently of XR layer submission. Distinguish no headset, headset with no layers due, and submitted eyes. Inject alternating `shouldRender` values and invalid tracking while the desk player moves. Compare the desk camera’s entity and final pixels throughout. The ordinary [mock](../../../Quake/vr/vr_backend_mock.cpp#L2303) always requests rendering.

### 2.3 P2 · The blood vignette uses window coordinates in local targets

Inherited. [R_WarpScaleView](../../../Quake/gl_rmain.c#L1741) either moves the flat look to origin zero or uses the lower-resolution source rectangle. [VR_BloodBlock](../../../Quake/vr/vr_blood.cpp#L371) still supplies window-relative origin and reciprocal full view dimensions. [blood.glsl](../../../Quake/shaders/common/blood.glsl#L10) subtracts them from local fragment coordinates. A 960-wide right tile starting at X 960 produces normalized X −2 at local X 480. The intended center is 0. Render scaling also shifts the effect.

Pass the actual raster rectangle from the warp pass, including the offset only when drawing directly into the window. Compare a centered low-health pulse and a directional hit at full and half scale in each tile. Test both flat look and direct output.

### 2.4 P2 · Software palette remapping can use the other eye’s tint

[vr_stereo.cpp](../../../Quake/vr/vr_stereo.cpp#L367) captures a blend per eye and [splits at a medium boundary](../../../Quake/vr/vr_stereo.cpp#L1468). [current](../../../Quake/vr/vr_stereo.cpp#L385) restores matrices and axes without the blend before [postToImages and postResampled](../../../Quake/vr/vr_stereo.cpp#L1205). [VR_PostDraw](../../../Quake/gl_rmain.c#L389) gives the palettes separate slots but reads the current seat’s blend for both. [tintOf](../../../Quake/vr/vr_stereo.cpp#L516) suppresses ordinary tints during software emulation.

Carry the captured per-eye blend into the palette update. Roll the mock headset across a liquid plane with the software palette on. Reverse eye order and compare each eye to a corresponding single-eye run.

### 2.5 P2 · Split players share dynamic light metadata by array index

[client.h](../../../Quake/client.h#L365) and line 401 give each seat its own `cl_dlights`. [The host](../../../Quake/host.c#L1347) processes multiple clients before drawing. [Muzzle flashes](../../../Quake/vr/vr_client.cpp#L2051) write to [one global dlightLooks array](../../../Quake/vr/vr_lighting.cpp#L3042) via [an index relative to the current seat](../../../Quake/vr/vr_lighting.cpp#L3174). Equal slot numbers collide. If keys or expiration differ, the earlier player loses the tuned fade and takes the fallback brightness. Matching keys and times can also associate the wrong attributes. Audit the parallel `spots`, `noShadows` and `rigLights` tables at lines 1512–1541 for the same ownership assumption.

Put presentation metadata on the actual light or in a seat-owned array with the same reset and reuse lifetime. Give two players different flashes in slot zero, vary key, direction and fade, then reverse update and draw order. The light records submitted by each seat should remain identical.

### 2.6 P2 · Explicitly opaque network entities can lose alias shadows

Inherited. [protocol.h](../../../Quake/protocol.h#L153) defines both 0 and 255 as opaque. An explicit alpha of 1 encodes to 255. [r_alias.c](../../../Quake/r_alias.c#L712) uses the correct predicate. Both normal and portal caster collectors in [vr_lighting.cpp](../../../Quake/vr/vr_lighting.cpp#L674) and line 729 instead exclude any value other than the default 0. Two visually identical opaque models can therefore disagree about casting shadows.

Use `ENTALPHA_OPAQUE` consistently at both collection sites. Test baseline and incremental network updates using 0, 255 and 254. Compare normal and portal caster counts with the same model and flags.

### 2.7 P2 · A point-light block can exceed the shadow atlas width

Inherited. [Requests](../../../Quake/vr/vr_lighting.cpp#L1601) use three columns and two rows for point lights. [pack](../../../Quake/vr/vr_lighting.cpp#L1958) wraps X to zero, then checks only Y. A 1024-pixel face needs 3072 × 2048. Given a 2048 × 2048 atlas and a single such request, the algorithm accepts scale 1. Column three starts at the right edge, so those faces cannot be rendered into valid texels. These are supported settings at [vr_cvars.inc](../../../Quake/vr/vr_cvars.inc#L2786). The [caller](../../../Quake/vr/vr_lighting.cpp#L2658) also packs moving casters for map lights here.

Reject an oversized block at each candidate scale before placing it, and share the rectangle walk with `packRows` at line 2000. Honor the existing rule that cached map faces need a matching size. Add a table test across 1024–8192 atlas widths and all supported sizes. Assert positive, nonoverlapping, fully contained tiles on every successful result.

### 2.8 P2 · Spectator shadows can disappear with headset motion

The [independent spectator view](../../../Quake/vr/vr_stereo.cpp#L1094) can have a wider or third-person frustum. [Stereo rendering](../../../Quake/vr/vr_stereo.cpp#L2231) draws it after the eyes. [VR_ShadowMaps_Frame](../../../Quake/vr/vr_lighting.cpp#L2542) skips another round for the same player and frame. The first round’s [layered](../../../Quake/vr/vr_lighting.cpp#L952) and [individual](../../../Quake/vr/vr_lighting.cpp#L1218) face tests only cover those cameras. A light face visible exclusively in the spectator camera may never have been drawn. The portal fallback that disables culling can hide this.

Include the spectator frustum and required visibility set in shadow planning on frames that need it. Start with a conservative reference run without per-face rejection. Compare a locked third-person camera while the headset turns away from an illuminated foreground object. Confirm the extra work is absent on mirror-only frames.

### 2.9 P2 · Frame generation can do all the work, discard the output and inflate FPS

[MakeChain](../../../Quake/vk/vk_window.c#L316) remembers requested extra images before applying the surface cap. Line 370 computes the actual batch limit. [Ready](../../../Quake/vk/vk_window.c#L389) checks the request, [qvk_pair_request](../../../Quake/vk/vk_window.c#L448) accepts it, then [Show](../../../Quake/vk/vk_window.c#L563) silently switches to the real frame if the batch does not fit. [vr_dlssfg.cpp](../../../Quake/vr/vr_dlssfg.cpp#L670) has already generated the extra frames, advances its history at lines 735–747, and [returns the requested FPS multiplier](../../../Quake/vr/vr_dlssfg.cpp#L1052).

For a minimum of two images, an actual count of three and a requested 4× mode, the limit is two simultaneous images. All three interpolated frames can be dropped. This is a conditional example. I did not observe the capacity limit on the 4090. Negotiate the actual supported batch before generation, invalidate it on resize, and count successfully presented images separately from requests. Test capped surfaces, resize between acquires and reacquisition failures.

[ensureTargets](../../../Quake/vr/vr_dlssfg.cpp#L301) also allocates two sets up to the driver maximum. On hardware supporting three generated frames, selecting one leaves four extra full-size images. At 4K RGBA16F that is about 253 MiB. Size for the effective count, retaining capacity only when the measured cost of switching warrants it.

### 2.10 P2 · Mip selection can be undefined on decal boundaries

[permdecals_bake.frag](../../../Quake/shaders/decals/permdecals_bake.frag#L16) discards outside the projected mark and then uses implicit `texture` derivatives at line 23 on a [mipmapped atlas](../../../Quake/vr/vr_decals.cpp#L932). A fragment quad can straddle the mark. [GLSL’s texture lookup rules](https://docs.vulkan.org/glsl/latest/chapters/builtinfunctions.html) leave implicit derivatives undefined in nonuniform control flow. This creates a portability risk. I did not observe a seam. Compute gradients for the scaled coordinates before divergent exits and use `textureGrad`, preserving the precise inset and mip bias. Compare minified and grazing marks at cell borders. Audit the [visor’s conditional glass tap](../../../Quake/shaders/post/visor.frag#L124) separately. A verified single-level input can use an explicit LOD.

### 2.11 P3 · Device admission disagrees with descriptor layout requirements

**Resolved on `next`.** The desktop path requests push descriptors, checks their count
and requires the entry point. The 1.1 path skips all three. Device selection now
derives the ordinary combined sampler count from the view layout and optional
per-program texture widths. It also checks the total including the 64 samplers in
the update-after-bind table, per stage and across the pipeline layout. The
[object tests](../../../Quake/vk/vk_selftest_objects.c) exercise the exact limits,
one fewer of each type and zero push descriptors on the 1.1 profile. See the
[pipeline layout rules](https://docs.vulkan.org/spec/latest/chapters/descriptorsets.html#VkPipelineLayoutCreateInfo).

The original finding follows for reference.

[vk_device.c](../../../Quake/vk/vk_device.c#L65) requires push descriptors on every profile and [checks their count](../../../Quake/vk/vk_device.c#L1115). [The Vulkan 1.1 draw path](../../../Quake/vk/vk_descriptor.c#L340) updates and binds normal sets, and its layout at line 496 lacks the push flag. Conversely, [the common view layout](../../../Quake/vk/vk_descriptor.c#L483) exposes [23 combined image samplers](../../../Quake/vk/qvk.h#L97) to every stage, plus the separate table and optional own-texture layout. The checks at lines 1098–1116 count sampled images without checking the corresponding sampler budgets.

Derive admission checks from the active layouts, including [ordinary and update-after-bind sampler limits](https://docs.vulkan.org/refpages/latest/refpages/source/VkPipelineLayoutCreateInfo.html). Gate the extension, feature query and [function loader](../../../Quake/vk/vk_functions.inc#L103) together. Test mocked limits just below and exactly at each layout’s requirement and an otherwise capable 1.1 profile without push descriptors. I did not identify a specific failing headset model.

## 3. Where to recover frame time

The existing [speed log](SPEED.md) is useful for prioritization. Its Quest 3 AD Tears sample reports CPU/GPU p99 of 15.35/9.41 ms at 90 Hz, and AD Sepulcher 14.66/9.64 ms. E3M6 reports 8.44/7.81 ms at 120 Hz. These are historical measurements under their stated settings. The budgets are 11.11 and 8.33 ms. The CPU tails deserve attention before increasing shader complexity. CPU and GPU intervals can overlap.

### 3.1 P2 · Reserve world indices once when view demand grows

[The initial brush buffer](../../../Quake/r_brush.c#L1367) starts with zero view regions. [R_DispatchPlan](../../../Quake/r_world.c#L1153) increments demand by one per gathered view. [R_WorldIndexRegions](../../../Quake/r_brush.c#L814) grows to exactly that many. Each [qvk_buffer_grow](../../../Quake/vk/vk_buffer.c#L199) creates another buffer, copies every previous byte, and schedules destruction through a heap allocation at line 242.

On the first frame reaching N regions from zero, the copies cost roughly N × static bytes + N(N−1)/2 × region bytes, ignoring alignment. This scales with *gathered views*, so a multiview pair usually counts once while sequential eyes, portal cameras, spectator and extra seats can add demand. It is a high-water event. Once capacity suffices it stops.

Reserve the known additional demand at [R_DrawRound](../../../Quake/r_passes.c#L866), including the frame’s previous rounds. Keep geometric headroom for late rounds. A stronger design separates immutable source indices from per-frame cull output using the existing GPU scratch allocator, if index binding and indirect offsets permit. Do not copy dead transient regions. Check indexed output and peak in-flight memory as players join and a portal becomes visible.

### 3.2 P2 · Restore the intended near-model occlusion ordering

Before the port, `97b21bc40b^:Quake/gl_rmain.c` lines 1360–1376 drew selected models before brush geometry. [The current opaque hook table](../../../Quake/r_passes.h#L34) orders world depth and world color before alias models. [The “first” partition](../../../Quake/vr/iw/r_alias_hooks.c#L65) now only changes ordering within the alias callback. It cannot reject world shading behind hands, weapons, armor or nearby enemies as [VR_AliasPlayerFirst](../../../Quake/vr/vr_render.cpp#L626) and [the menu](../../../Quake/vr/vr_menu_rows.inc#L9879) indicate.

Partition eligible opaque candidates once at gather time. Test a dedicated early draw after hidden-area and portal masks, before the world prepass, with the remaining models at the existing hook. Keep holey, translucent and ghost cases out. Validate stencil, side effects and depth equality on direct and chained paths. Compare world fragment counts, alias batch count, CPU cost and GPU timestamps at 1× and 4× MSAA. If batching loses more than rejection saves on a device, keep the faster order and correct the setting’s description.

### 3.3 P2 · Stop copying cached shadow geometry through the CPU every frame

On a [caster cache hit](../../../Quake/vr/vr_lighting.cpp#L1486), `indices = wc.indices` copies the world list to mutable scratch. [The light loop](../../../Quake/vr/vr_lighting.cpp#L2901) appends brush casters and [renderLight](../../../Quake/vr/vr_lighting.cpp#L1158) uploads the whole list again, before per-face rejection. Reusing vector capacity prevents many allocations but leaves both copies.

Compute the conservative face mask before expensive collection. Keep stable world index ranges on the GPU per cache generation, with dynamic brush indices in frame storage. Invalidate on world or geometry changes and retire previous ranges by timeline. Compare added bindings/draws with bytes uploaded per shadowed light and CPU p99 during explosions, moving doors and destructible geometry. Start with a direct mapped fill if extra draws cost more than the saved upload.

### 3.4 P2 · Eliminate repeated prefix work in the mobile array merger

[arrays_merge.comp](../../../Quake/shaders/world/arrays_merge.comp#L20) launches a 64-lane group per item and walks earlier culled commands to find the group-local destination. With C culled items followed by K kept items the source implements C(C−1)/2 + K×C earlier-count visits across items, before copying indices. Uniform work may be scalarized by the driver. The loop count alone cannot establish a timing multiplier. See [the planner](../../../Quake/vr/iw/r_world_arrays.c#L167).

Record a histogram of group lengths, culled counts and bytes copied. For common short groups, try a single group per material with a workgroup prefix scan and parallel copies. For large groups compare a segmented scan producing offsets followed by the existing scatter. Preserve kept-item offsets, draw order, index bounds and last-command count. Require exact indirect commands and index spans on empty, mixed and large groups. Retain the simple path if most groups are too short to amortize another pass.

### 3.5 P2 · Cull before enabling OIT, and skip empty lighting work

* [R_Alias_Gather](../../../Quake/vr/iw/r_alias_hooks.c#L13) requests order-independent transparency from the raw translucent count. [Entity sorting](../../../Quake/gl_rmain.c#L583) rejects brushes early, while alias visibility is refined at draw time. A translucent model outside the view can consequently trigger [OIT attachments and resolve](../../../Quake/r_passes.c#L565) with no surviving alias pixels. Compute a conservative, reusable visible list before deciding the pass. Keep other OIT producers and solid ghost depth requirements. Test a room with just one translucent entity behind the viewer.
* [R_Clusters_Gather](../../../Quake/gl_rlight.c#L321) allocates/selects a grid and dispatches even when the final light count is zero. [clusters.comp](../../../Quake/shaders/lighting/clusters.comp#L78) then writes zeros across 32 × 16 × 32 RG32UI cells per eye, 128 KiB and 256 workgroups. [World](../../../Quake/shaders/world/world.frag#L795) and [alias](../../../Quake/shaders/alias/functions.glsl#L11) already guard their cluster reads. Bind a valid zero integer 3D image and skip the dispatch after the last producer. Preserve the explicit grid test and verify zero → one → zero with each eye. For lit views, profile preparing spot bounds and view-space centers once per eye instead of once per workgroup at lines 83–100.

### 3.6 P2 · Recover the SpaceWarp-only precision option deliberately

The earlier `47708e5f27:Quake/vr/vr_temporal.cpp` used half floats for motion without TAA or debug history. [The current policy](../../../Quake/vr/vr_temporal.cpp#L517) still shortens the stamp range, but [R_ViewTargets](../../../Quake/r_passes.c#L202) and [the multisample side target](../../../Quake/r_passes.c#L799) always request RGBA32F. The actual format [controls tolerance](../../../Quake/vr/vr_temporal.cpp#L858), so the half path is dormant.

After fixing the row and barrier defects, compare RGBA16F for SpaceWarp alone. The raw difference is 8 bytes per pixel, 32 MiB for one 2048² single-sample target. Sequential eyes share some storage, so this is not automatically twice that. Test half-precision stamps, disocclusion, bright moving objects, depth tolerance near hands, rapid turns and pipeline warm coverage. Keep the depth and stamp channels. Drive allocation, tolerance, stamp range and variants from the same policy.

### 3.7 Parallel work and Vulkan opportunities worth testing

1. **Parallelize independent data preparation first.** [The existing recorder](../../../Quake/vk/vk_thread.c#L1) replays one ordered ring on a worker. [R_DrawRound](../../../Quake/r_passes.c#L882) still sets up and draws each view in sequence with global camera and scratch state. Capture immutable view inputs, assign worker-local output spans and prefix-sum their lengths, then merge in deterministic order. Start with shadow caster lists and independent visibility work. Preserve the spectator and eye culling union. Measure main-thread wait, worker idle time and ring drain before considering per-worker command pools and secondary command buffers.
2. **Measure dependencies before adding queues.** [SubmitAll](../../../Quake/vk/vk_frame.c#L498) orders uploads and streams. Timestamp independent cluster construction against shadow rendering and the first consumer. Try compute overlap only where queue support, ownership, and a real overlap window justify it. Check the existing presentation queue role and maintain the XR deadline. Cross-queue barriers and tile spills can outweigh a small dispatch.
3. **Reduce attachment traffic before changing render APIs.** Preserve direct multiview, transient attachments and local reads on tile GPUs. Count full-resolution stores, resolves and reloads for water, OIT, half particles and the final look. Prototype fusing only compatible per-pixel steps. Neighbor sampling and filtered scaling still need their input images. Compare bandwidth and tail latency per device. A blanket conversion to dynamic rendering has no demonstrated benefit here.
4. **Measure the shipping path.** Development builds [initialize images for diagnostics](../../../Quake/vk/vk_image.c#L982) and validation changes scheduling. Use the same release-compatible build, scene, seed, clocks, resolution and quality settings for each A/B. Alternate versions. Record cold and warm runs, CPU and GPU p50/p95/p99/max, missed XR intervals, uploaded bytes, heap events, target creates, pipeline waits, submission count and committed/peak memory. Include a sustained headset run with thermal state, a moving split view, and an AD fight. Compare identical image probes alongside time.

## 4. Simplification and obsolete code

### Make the failure cases harder to express

* **One frame output plan.** Replace repeated queries of the current player with a small immutable description of the output image, owning seat, eye or tile, extent, active rectangle, flip, blend and required post operations. Build it where the views are selected, use it for drawing and presentation, and capture only the state the pass consumes. This addresses 1.1, 1.3 and 2.2–2.4 without multiplying mode-specific branches.
* **One external image contract.** Describe an external image’s role, allowed copies and layout/stage/access tuple together. Make color, depth and density constructors choose valid pairs. Distinguish borrowed from owned handles at the C++ boundary. [qvk.h](../../../Quake/vk/qvk.h#L12) already separates image, buffer and query handles. The remaining `qvk_tex` and [gfx::Texture](../../../Quake/vr/vr_gfx.hpp#L32) are plain integers that encode a table slot and sampler. Keep the 32-bit wire representation but require explicit packing at shader upload boundaries. Add development checks for stale retained texture references.
* **Separate resource results from availability.** [qvk_image_ensure](../../../Quake/vk/qvk.h#L37) returns whether an image was recreated. [RenderTarget::ensure](../../../Quake/vr/vr_glutil.cpp#L105) returns whether it can be used. The lower-level creation path [can terminate](../../../Quake/vk/vk_image.c#L964) for unsupported images or allocation failure. Give the APIs distinct names or a result enum, and avoid promising recoverable allocation failure where only preflight dimensions are recoverable.
* **Match lifetime to representation.** Use a fixed-size deferred record for common buffer/image retirements instead of separate [buffer](../../../Quake/vk/vk_buffer.c#L235) and [image](../../../Quake/vk/vk_image.c#L1053) heap nodes. Retain the timeline and variable image-view payload ownership. Fix the source of image churn first, then measure whether pooling or inline records still help. Retained capacity in scratch vectors or the upload arena is different from repeated allocations.
* **Unify repeated decisions.** [vk_draw.c](../../../Quake/vk/vk_draw.c#L198) and [vk_pipeline.c](../../../Quake/vk/vk_pipeline.c#L896) repeat the last-state equality and updates around the small direct-mapped cache. Put that check and state publication in one inline helper, preserving step invalidation, sample shading, orientation, dynamic features and settings epochs. Avoid an unmeasured hash-table rewrite.

### Deletion candidates

| Candidate | Why it can go or be isolated | Verification |
|---|---|---|
| [RenderTarget::fbo](../../../Quake/vr/vr_glutil.hpp#L32) | Always zero, sole first-party field reference. The porting comment is obsolete. | Build C++ users and run the render target test. |
| [gl_bmodel_buildserial](../../../Quake/r_brush.c#L762) | Definition, [declaration](../../../Quake/vr/vr_brush_draw.h#L36) and increments at 855, 1393 and [runtime growth](../../../Quake/vr/iw/r_brush_runtime.c#L304). No remaining reader in the engine. | Remove together and test map change, brush growth and array merging. |
| [R_Uploads_Frame](../../../Quake/gl_rmain.c#L1138) | Empty first [round hook](../../../Quake/r_passes.h#L31). Actual uploads are view-specific. | Remove entry and implementation unless it is used for the region reservation in 3.1. |
| [Backend::eyeImagesSerial](../../../Quake/vr/vr_backend.hpp#L251) | No caller. [Mock](../../../Quake/vr/vr_backend_mock.cpp#L2398) and [OpenXR](../../../Quake/vr/vr_backend_openxr_internal.hpp#L242) still maintain counters for the old GL framebuffer-name reuse problem at [line 1457](../../../Quake/vr/vr_backend_openxr_frame.cpp#L1457). | Remove the virtual, both overrides, counters and increments. Keep layer-count handling. Test swapchain recreation and device restart. |
| [probe_world, probe_draw](../../../Quake/shaders/programs.txt#L381) and [dlss_depth](../../../Quake/shaders/programs.txt#L394) | Generated program identifiers with no matching first-party dispatch, draw or warm entry found. Decide the finite-value replacement in 1.5 first. | Remove unused registrations from shipping packs, preserve required conversion fixtures, regenerate both profiles and run pack/reflection tests. |
| [Base sun_volume](../../../Quake/shaders/programs.txt#L318) | The runtime uses cached, fetch and composite [variants](../../../Quake/vr/vr_amb_sunvol.cpp#L786). The base entry still gives its name to [a generated block used by the CPU](../../../Quake/vr/vr_amb_sunvol.cpp#L72). | Reassign the canonical block or retain it as schema-only before removing the unused program. Keep the shared shader sources. |

**Keep the live compatibility surface.** The `gl_*` filenames still implement significant rendering code. [GL texture-mode strings](../../../Quake/gl_texmgr.c#L150) remain configuration and gameplay inputs. [vr_glsl_flash.h](../../../Quake/vr/vr_glsl_flash.h#L4) and [vr_glsl_wet.h](../../../Quake/vr/vr_glsl_wet.h#L4) supply active constants. [depth_bits](../../../Misc/quakevr/vulkan/pack.py#L986) is already excluded by the packer. Deleting its source does not yield a runtime saving. Keep the OpenGL comparison corpus and [moved.txt](../../../Quake/shaders/moved.txt) separate from shipping code until migration comparison tests stop depending on them. Rename stale comments and user-facing references incrementally.

## 5. Test record and next gates

### Executed in this checkout

| Exercise | Result | What it establishes |
|---|---|---|
| CMake release preset, separate Ninja build, 14 jobs | Linked successfully | Development Release includes tests. First build added an image creation counter only in scratch. Later scratch builds added shutdown markers. |
| [Core self-tests](../../../Misc/quakevr/vulkan/selftest.py) on Windows and Windows `-vkmobile` | On each profile, objects 2,878, copies 14,163, queries 138, checker 148, recording 242, dump 6. Draws 4,523 PC and 4,505 mobile. All passed | Validation and synchronization checking enabled. The tests’ deliberate faults are handled separately. |
| [Hidden-window self-test](../../../Quake/vk/vk_selftest_window.c#L338), seed 12 | 476 checks per profile, 104 swapchains and 18 simulated surface losses each. Zero validation errors | Together with the preceding row, **45,130 successful stock checks** across both profiles. |
| [vr_allpasses](../../../Quake/r_passes_test.c#L772) and `vr_rendertarget_test` in mock E1M1 | 84 views per profile, 10,956 PC and 10,908 mobile points, 2,497 frustum checks each, zero wrong. 19 target checks each | Built-in tests only. PC and longer mobile runs reported zero validation errors. The layer also reported unused shader outputs. |
| Focused GPU probes | Both profiles reproduced 1.1 and 1.2 | Shader row test used owned outputs with the runtime flip. Barrier test used a wrapped D32F target. These failures are separate from the stock totals. |
| Flat split, mixed and DLSS game runs | Sections 1.3–1.8 | Measured window and composite readbacks, create counts, raw motion and shutdown stages. Successful DLSS evaluations did not guarantee clean shutdown. |
| [Multiplayer seat matrix](../../../Misc/quakevr/mp/mp_test.py#L1875) | Dedicated host 14/14 and listen host 13/13, one mock VR and one flat player, reversed slot order | Local UDP loopback. Entity visibility, view ownership, calibration and control isolation. These assertions do not compare rendered pixels. The initial isolated base lacked mission-pack directories. Both tests were rerun with the local test kit’s data. |

### How to repeat the highest-value checks

* **SpaceWarp.** Use the two focused probes with both Windows profiles. For the row test upload an R32F array at 0.5 and RGBA32F motion with X = −(row + 1)/32, Y = 0, depth = 0.5 and stamp = 4. Use identity matrices, matching stamps and `QVK_Z_ALWAYS_WRITE`. Compare the three cases in 1.1. For the barrier test create a drawn D32F backing image, finish its frame, wrap its native image as external depth/stencil attachment, clear the whole target in a flipped pass, unwrap, retire and check validation through shutdown.
* **Mixed co-op.** Use the mock backend and a 960 × 540 window. Set `gamma 1`, `contrast 1`, `r_softemu 0`, `coop 1`, `maxplayers 2` and load E1M1. After sign-on set `vr_coop_flatseat 1`. Wait for player 2. Compare `r_passlist 1`, `vr_dump image window 0 <file>` and `vr_dump image composite_colors 0 <file>` during movement at `r_oit 0` and 1. Verify both the expected camera and changing final pixel values.
* **Split.** Start flat with `viewsize 130`, `coop 1`, `maxplayers 4`, E1M1. Enable mock pads 0 and 1 with `seat_mockpad 0 1` and `seat_mockpad 1 1`. Join 0, let it settle, join 1 and wait 180 frames. Count creates by frame, extent and name for 30 frames. Repeat after changing bloom and settling. Track actual backend creates as well as engine wrapper counters.
* **DLSS.** Use flat play, `vid_fsaa 0`, `vr_flat_upscale 4`, `vr_flat_dlss_mode 0`, E1M1. After 100 frames turn left for 12 frames and dump `taa_motion#0` as four floats per texel. Compare against a camera-only reference. Run `vr_dlss_test 30`, then require both its verdict and a normal shutdown marker. Repeat with validation disabled.

### Recommended order

1. Correct both XR image contracts and desk presentation. Make the three failing GPU or image comparisons permanent tests. Include skipped XR frames.
2. Remove split target churn. Correct the motion producer and temporal slot lifetime, then cover damage, tint and shadow ownership. Keep a separate investigation for NGX shutdown.
3. Address reachable pipeline keys and world growth before experimenting with new parallelism. Benchmark the light and shadow work on representative maps and retain only changes that improve tail latency without changing valid images.
4. Repeat on physical PCVR and Quest including genuine SpaceWarp, a second desktop GPU vendor and a release build. Run online image comparisons with latency and loss. This review used Windows hardware, PC Vulkan 1.3, the desktop Vulkan 1.1 mobile profile, mock XR and local networking. It did not measure a headset compositor, mobile tiler, a live internet session or shipping-build frame times.
