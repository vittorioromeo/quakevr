# Stereo rendering in Vulkan

How this was built, with dates and measurements, is in [archive/STEREO_LOG.md](archive/STEREO_LOG.md).
A section or phase that is named here and is not on this page is there.

Set `vr_multiview 1` to submit both eyes in the same scene passes. The Standalone presets enable it. Desktop VR starts with a pass per eye and accepts either setting. The console also accepts the old name `vr_stereo_single`. On an Android upgrade the previous opt-in setting is migrated once. A later choice of two passes is saved.

## How the eyes are drawn

`vr_stereo.cpp` collects both poses and projections. With multiview the combined frustum and the union of the two visible leaf sets are conservative. The two eyes keep separate projection matrices, origins and light clusters. The view indexes a layer using `gl_ViewIndex`. Its value is zero for a one-view pass. All graphics programs are compiled to SPIR-V at build time.

The render pass selects a view mask of 3 for both layers. The OpenXR backend requests an array swapchain on a tiler or when multiview is selected. A runtime without multiview gets one scene pass per eye. A separate pair of swapchains can still receive each layer during compositing. The frame can fall back to two passes if the two eyes require different work. Both eyes' results must be ready before releasing their images to the runtime.

## Rendering directly into a headset image

A standalone device can keep its depth attachment in tile memory and apply the compositor's density map while shading. The final target is the subimage requested for that frame. `VR: eyes` in the console reports the path when it changes.

| Form | Conditions and attachments |
| --- | --- |
| 2 | The scene writes the headset image. With MSAA the image is its resolve target. |
| 3 | The runtime allows input attachments. A second subpass reads the scene in place for grading and dithering. |
| 4 | A private floating-point attachment stores the scene on chip. The next subpass grades it into the headset image. |
| Composite | Temporal history, upscaling, a scene larger than the image, MSAA with a finish, or another effect needs intermediate targets. The log gives the reason. |

`vr_tile_grade` is a comparison setting. The default 0 selects a supported form automatically. Use -1 to force compositing, 1 to request the in-place path when supported and 2 to exercise the private tile.

## Checks

* `vr_stereo_single_info` reports how many frames used multiview since the previous call and why the last fallback happened. `vr_stereo_single_ran` is read-only and describes the last frame.
* `vr_multiview_check` reports device support. Shader compilation and interface checks run in the shader pack builder.
* `vr_eyeshot 3` writes both eyes including their UI. Keep the same pose, sample count, render scale, subimage and frame when comparing.
* `python Misc/quakevr/vulkan/eyes.py` checks pass ordering, eye layer selection, menus and visibility masks on desktop and the mobile profile.
* `python Misc/quakevr/vulkan/tile_check.py` compares the two tile finishes against compositing in both stereo modes on the mobile profile. Run real OpenXR captures on the headset too. A mock does not expose the runtime's density maps or the Adreno tile implementation.
