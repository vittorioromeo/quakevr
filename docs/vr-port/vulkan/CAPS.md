# What the targets' Vulkan drivers can do (measured 2026-12-25 and 26)

Sources: `adb shell cmd gpu vkjson` on the author's Quest 3 and Quest Pro; the SDK's `vulkaninfoSDK --json` on the PC. Not measured: Quest 2
(Adreno 650, as the Quest Pro), Quest 3S (same SoC as the 3), AMD, Intel, Steam Frame. Lavapipe (Mesa 26.2.5 on WSL Arch) runs the probes: samples 1, 4, 8, no blit into B10G11R11 ([PROBES.md](PROBES.md), 6).

| | Quest 3 (Adreno 740) | PC (RTX 4090, 621.47) |
|---|---|---|
| API | **1.3.295**, driver 512.837 (0x80345009), Android 14 | 1.4.357 |
| dynamicRendering, synchronization2, maintenance4 | yes (core 1.3) | yes |
| timelineSemaphore, hostQueryReset, bufferDeviceAddress | yes | yes |
| Descriptor indexing: runtime arrays, partially bound, update after bind (images, SSBO, UBO, storage images), non-uniform indexing | **all yes** | yes |
| multiDrawIndirect, drawIndirectFirstInstance, drawIndirectCount, shaderDrawParameters | **all yes** | yes |
| shaderOutputLayer / ViewportIndex, multiViewport (16) | yes | yes |
| fragmentStoresAndAtomics, vertexPipelineStoresAndAtomics | yes | yes |
| shaderClipDistance (8), depthClamp, dualSrcBlend, independentBlend, fillModeNonSolid, sampleRateShading | yes | yes |
| VK_EXT_depth_clip_control (GL's -1..1) | yes | yes |
| Push constants | **256 bytes** | 256 bytes |
| Bound descriptor sets | **7** | 32 |
| UBO range / alignment; SSBO range | 64 KB / 64; 128 MB | 64 KB / 64; 4 GB |
| Push descriptors, update templates | yes, 32 at most | yes, 32 at most |
| Multiview | 6 views, no geometry or tessellation shaders with it | yes |
| MSAA | 1, 2, 4 | 1..8 |
| Inputs of a fragment shader | **112 components**, 4 of them for built-ins: locations 0 to 26 (PROBES.md, 5.4) | 128 |
| Pipelines: creation cache control, creation feedback, `VK_KHR_pipeline_binary` | yes; **no** graphics_pipeline_library, **no** shader_object | all |
| Dynamic state: extended 1, 2, vertex input | yes; **no** extended 3 (blend, polygon mode, samples are baked into the pipeline) | all |
| `VK_EXT_host_image_copy` | yes | yes |
| `VK_EXT_memory_budget` | **no** | yes |
| `VK_EXT_calibrated_timestamps` | **no** (timestamps: 48 bits, 52.08 ns a tick) | yes |
| Ray query | yes | yes |

Tiler extensions of the Quest 3: `VK_EXT_fragment_density_map` + `2`, `VK_QCOM_fragment_density_map_offset`,
`VK_EXT_multisampled_render_to_single_sampled`, `VK_KHR_depth_stencil_resolve`, `VK_EXT_load_store_op_none`,
`VK_QCOM_render_pass_shader_resolve` (needs a render pass object, not dynamic rendering), `VK_QCOM_render_pass_store_ops`,
`VK_QCOM_multiview_per_view_viewports` / `_render_areas` (leave the features off unless used: they change what one viewport means and cost up to x1.37), `VK_QCOM_tile_properties`, `VK_KHR_fragment_shading_rate` (not together with the density map in one device; PROBES.md, 3 and 4.3).
**Not there:** `VK_KHR_dynamic_rendering_local_read` (reading the tile inside a dynamic rendering scope needs input
attachments of a real render pass), `VK_EXT_rasterization_order_attachment_access`.

Memory of the Quest 3: one 7.57 GB heap, device local; host visible + coherent + device local types exist (flags 7, 15), so a
staging copy is never needed for buffers. A lazily allocated type (flags 17): transient attachments cost no memory.
Queues: family 0 has 4 queues (graphics, compute, transfer), family 1 one queue of sparse binding alone.

Formats of the Quest 3 (optimal tiling), against today's ES work-arounds:

| Format | Quest 3 | ES had to |
|---|---|---|
| R32G32_UINT storage | yes | use rgba32ui for the light clusters |
| R8_UINT, R8_UNORM storage | yes | r32ui for the palette, rgba8 for the TAA mask |
| B10G11R11 storage, colour, blend | yes | |
| BC7 sampled, ASTC 4x4 sampled | both | |
| D32_SFLOAT, D32_SFLOAT_S8, D24_S8, D16 | yes (D32_S8 without linear filtering; no blit into any of them, `vkCmdCopyImage` works) | |
| R8G8B8 (24 bit) | **no**: expand to RGBA at the upload | |

## Adreno 650: the Quest Pro (and the Quest 2)

**Measured 2026-12-26 on the author's Quest Pro**: `adb shell cmd gpu vkjson` and the probes ([PROBES_QUESTPRO.md](PROBES_QUESTPRO.md)). Rows marked [web] are others' reports. The Quest 2 has the same chip and by all reports the same driver; we haven't measured one.

| | |
|---|---|
| API, driver | **1.1.295**, build 274d25476a of 2025-04-19 (compiler E031.50.02.00), Android 14. `vkGetDeviceProcAddr` gives pointers for functions whose extension isn't there (`vkCmdBeginRendering`): ask the list of extensions, never the pointer |
| **Not there** (36 that the Quest 3 has) | `VK_KHR_dynamic_rendering`, `maintenance4`, `8bit_storage`, `format_feature_flags2`, `pipeline_binary`, `shader_integer_dot_product`, `shader_clock`, ray query; `VK_EXT_shader_viewport_index_layer`, `inline_uniform_block`, `depth_clip_control`, `multisampled_render_to_single_sampled`, `load_store_op_none`, `host_image_copy`, `shader_stencil_export`, `color_write_enable`, `multi_draw`, `tooling_info`. Nor what neither has: extended dynamic state 3, graphics pipeline library. It has none that the Quest 3 lacks |
| There, as extensions | **all 13 that section 8 of DESIGN.md requires**; draw_indirect_count, shader_draw_parameters, spirv_1_4, buffer_device_address, imageless_framebuffer, separate_depth_stencil_layouts, vertex_input_dynamic_state, pipeline_creation_cache_control and _feedback, shader_float16_int8, shader_float_controls, 16bit_storage, demote_to_helper_invocation, subgroup_size_control, device_fault |
| Tiler | fragment_density_map 1 and 2, QCOM density_map_offset, render_pass_store_ops, render_pass_shader_resolve, tile_properties, multiview_per_view_viewports |
| Density map | texels 16x16 to 256x256, offsets in steps of 8; deferred, plain (not subsampled) images and offsets yes, dynamic no |
| Shading rate | `VK_KHR_fragment_shading_rate` gives a rate a pipeline alone: **no shading rate image**, none from the vertex shader |
| Core features that the Quest 3 has | missing: logicOp, shaderInt64, wideLines, variableMultisampleRate, sparse binding. All that section 8 requires are there |
| Limits | **4 descriptor sets, 128 bytes of push constants, 32 pushed descriptors**: the least that is allowed, no room above; `maxFragmentInputComponents` **112**, as on the Quest 3; 524,288 sampled images and storage buffers a stage; 4000 samplers and 4096 allocations; samples 1 2 4; compute groups 1024x1024x64 |
| Descriptor indexing | non-uniform indexing native for images, storage and uniform buffers |
| Subgroups | 64 (128 can be asked for), in compute alone |
| Memory | one heap of 11.5 GiB (12.4 GB), 256 MB more for protected content; device local and host visible together, one lazily allocated type (transient images commit 0 bytes), as on the Quest 3 |
| Queues | one family, 4 queues. Timestamps 48 bits, 52.08 ns a tick |
| Formats of the table above | all as on the Quest 3 |
| Bins | three eighths of the Quest 3's area: 384x192 for both eyes of 1512x1584 (768x256), 384x384 for one |
| Upkeep [web] | Horizon OS v2.13 (by March 2027) is the last, security patches to December 2027 (Meta, 2026-11-02): don't expect a 1.3 driver |

**Faults that others reported [web], each tried with small cases of ours.** That doesn't clear the driver for bigger programs, and one fault with big shaders is ours: the 18 forms of the model shader in one submission never finish (PROBES_QUESTPRO.md, 8).
So sample shading stays off on Quests and a switch without a density map stays, until the ported game has run there.

| Reported | What we tried | Result |
|---|---|---|
| Sample shading with MSAA draws white speckles (PPSSPP pull 23373) | 2x and 4x, eight ways: discard, blended, alpha to coverage, `sample` input, `gl_SampleID`, medium precision | not seen in 16 pictures of a million pixels each |
| A crash with density maps in early 2025, worked round in Godot (issue 102780) | plain and subsampled images, chains, offsets, MSAA, one eye and both; the runtime's maps too | not seen |
| A wrong texture with a big shader (Godot 126410) | a branching shader of eight textures, sets switched six ways, one eye and both | not seen in 36 pictures |

Sources of the reports: github.com/system-vr/PyrolinkVR releases v0.100 and v0.101; github.com/NI-yy/openxr-vulkan-lab docs/quest2-runtime-2026-09-29.md (a Quest 2's list of 101 extensions: the Quest Pro's has as many, and all that we had copied from it) and docs/foveation-benchmark.md;
github.com/neguse/lub pull 373 (a renderer that asked for dynamic rendering found no device on a Quest 2; with render passes it ran at 72 Hz); developers.meta.com/vr/resources/quest-2-quest-pro-legacy-support.

The viewport index is only used by the layered shadow casters (`gl_viewport_layer_able`, vr_lighting.cpp): without it a caster is drawn once for each face, as GLES does today.

**What it means (the three measured devices).** One baseline fits all: Vulkan 1.3's functions (on every Quest by the extensions' names, for the Adreno 650's sake: DESIGN.md section 8) with descriptor indexing and multi-draw indirect. The bindless,
GPU-driven world (off on GLES: no bindless, no `gl_DrawID`, a loop of single draws) can run on the Quest. Blend state, polygon
mode and sample count must be part of the pipeline key everywhere (no extended dynamic state 3 on the Quest). At most 4 sets (the Adreno 650's limit).
