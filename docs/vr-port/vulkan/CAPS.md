# What the targets' Vulkan drivers can do (measured 2026-12-25)

Sources: `adb shell cmd gpu vkjson` on the author's Quest 3; the SDK's `vulkaninfoSDK --json` on the PC. Not measured: Quest 2
(Adreno 650), Quest 3S (same SoC as the 3), AMD, Intel, Steam Frame, lavapipe (Mesa 26.2.5 on WSL Arch, no `vulkaninfo` there).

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
| Push descriptors, update templates | yes | yes |
| Multiview | 6 views, no geometry or tessellation shaders with it | yes |
| MSAA | 1, 2, 4 | 1..8 |
| Pipelines: creation cache control, creation feedback, `VK_KHR_pipeline_binary` | yes; **no** graphics_pipeline_library, **no** shader_object | all |
| Dynamic state: extended 1, 2, vertex input | yes; **no** extended 3 (blend, polygon mode, samples are baked into the pipeline) | all |
| `VK_EXT_host_image_copy` | yes | yes |
| `VK_EXT_memory_budget` | **no** | yes |
| `VK_EXT_calibrated_timestamps` | **no** (timestamps: 48 bits, 52.08 ns a tick) | yes |
| Ray query | yes | yes |

Tiler extensions of the Quest 3: `VK_EXT_fragment_density_map` + `2`, `VK_QCOM_fragment_density_map_offset`,
`VK_EXT_multisampled_render_to_single_sampled`, `VK_KHR_depth_stencil_resolve`, `VK_EXT_load_store_op_none`,
`VK_QCOM_render_pass_shader_resolve` (needs a render pass object, not dynamic rendering), `VK_QCOM_render_pass_store_ops`,
`VK_QCOM_multiview_per_view_viewports` / `_render_areas`, `VK_QCOM_tile_properties`, `VK_KHR_fragment_shading_rate`.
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
| D32_SFLOAT, D32_SFLOAT_S8, D24_S8, D16 | yes (D32_S8 without linear filtering) | |
| R8G8B8 (24 bit) | **no**: expand to RGBA at the upload | |

**What it means.** One baseline fits both: Vulkan 1.3 core with descriptor indexing and multi-draw indirect. The bindless,
GPU-driven world (off on GLES: no bindless, no `gl_DrawID`, a loop of single draws) can run on the Quest. Blend state, polygon
mode and sample count must be part of the pipeline key everywhere (no extended dynamic state 3 on the Quest). At most 7 sets.
