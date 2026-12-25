# What the targets' Vulkan drivers can do (measured 2026-12-25)

Sources: `adb shell cmd gpu vkjson` on the author's Quest 3; the SDK's `vulkaninfoSDK --json` on the PC. Not measured: Quest 2
(Adreno 650), Quest 3S (same SoC as the 3), AMD, Intel, Steam Frame. Lavapipe (Mesa 26.2.5 on WSL Arch) runs the probes: samples 1, 4, 8, no blit into B10G11R11 ([PROBES.md](PROBES.md), 6).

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

**From the web, 2026-12-25, not measured by us.** To be replaced by `adb shell cmd gpu vkjson` on the author's Quest Pro. [P]: a Quest Pro, [2]: a Quest 2 (same chip, same driver by all reports).

| | |
|---|---|
| API | **1.1.295**; the loader's instance says 1.3.0 [P, 2] |
| Driver | 512.819.0, build 274d25476a of 2025-04-19, Android 14 [P: one report of 2026-05-17; 2: 2026-09-29 and 2026-12-12] |
| **Not there** | `VK_KHR_dynamic_rendering`, `VK_KHR_maintenance4`, `VK_EXT_shader_viewport_index_layer`, `VK_KHR_8bit_storage`, `VK_KHR_format_feature_flags2`, `VK_EXT_inline_uniform_block`, `VK_EXT_depth_clip_control`, `VK_EXT_multisampled_render_to_single_sampled`, `VK_EXT_load_store_op_none`, `VK_EXT_host_image_copy`, extended dynamic state 3, graphics pipeline library [2] |
| There, as extensions | synchronization2, timeline_semaphore, create_renderpass2, depth_stencil_resolve, copy_commands2, spirv_1_4, descriptor_indexing, push_descriptor (32 [P]), draw_indirect_count, shader_draw_parameters, buffer_device_address, scalar_block_layout, uniform_buffer_standard_layout, provoking_vertex, imageless_framebuffer, separate_depth_stencil_layouts, host_query_reset, extended dynamic state 1 and 2, vertex_input_dynamic_state, pipeline_creation_cache_control, shader_float16_int8, shader_float_controls, image_format_list, driver_properties, 16bit_storage, demote_to_helper_invocation, subgroup_size_control, fragment_shading_rate, device_fault [2] |
| Tiler | fragment_density_map 1 and 2, QCOM density_map_offset, render_pass_store_ops, render_pass_shader_resolve, tile_properties, multiview_per_view_viewports [2] |
| Limits | 4 descriptor sets, 128 bytes of push constants, 32 push descriptors: exactly the least the standard allows, no room above [P]. `maxFragmentInputComponents` (112 on the Quest 3, 64 the least allowed) isn't known: first thing to read from `vkjson` |
| Core features of DESIGN.md section 8 | all true, a stage's storage buffers, storage images and sampled images 524288 [P: one report, vulkan.gpuinfo.org 48786] |
| Known faults | sample shading with MSAA draws white speckles (PPSSPP pull 23373); a crash with density maps in early 2025, worked round in Godot (issue 102780); a wrong texture with an ubershader (Godot 126410) [2] |
| Upkeep | Horizon OS v2.13 (by March 2027) is the last, security patches to December 2027 (Meta, 2026-11-02): don't expect a 1.3 driver |

Sources: github.com/system-vr/PyrolinkVR releases v0.100 and v0.101; github.com/NI-yy/openxr-vulkan-lab docs/quest2-runtime-2026-09-29.md (its whole list of 101 extensions) and docs/foveation-benchmark.md;
github.com/neguse/lub pull 373 (a renderer that asked for dynamic rendering found no device on a Quest 2; with render passes it ran at 72 Hz); developers.meta.com/vr/resources/quest-2-quest-pro-legacy-support.

The viewport index is only used by the layered shadow casters (`gl_viewport_layer_able`, vr_lighting.cpp): without it a caster is drawn once for each face, as GLES does today.

**What it means (the two measured devices).** One baseline fits both: Vulkan 1.3's functions (on every Quest by the extensions' names, for the Adreno 650's sake: DESIGN.md section 8) with descriptor indexing and multi-draw indirect. The bindless,
GPU-driven world (off on GLES: no bindless, no `gl_DrawID`, a loop of single draws) can run on the Quest. Blend state, polygon
mode and sample count must be part of the pipeline key everywhere (no extended dynamic state 3 on the Quest). At most 4 sets (the Adreno 650's limit).
