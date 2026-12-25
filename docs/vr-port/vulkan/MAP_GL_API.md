# Map: the GL API surface

Tree: branch agent/vulkan, 2026-12-25. Paths are relative to `Quake/`; a bare `vr_*` name is in `vr/` (`vr_wounds.cpp` is `vr/`'s, not
`game/`'s), other bare names are where the inventory lists them (`Quake/` or `vr/iw/`). "VK:" is what Vulkan needs there. Device facts
come from `CAPS.md`. What was not read is in section 17.

**Counts are reproducible**: `python Misc/quakevr/vulkan/gl_inventory.py` (Python 3, standard library, about 10 s; comments and
strings are stripped, `external/`, `thirdparty/` and the declarations left out).

| Command | Gives |
|---|---|
| `--summary` | the totals below |
| `--out FILE` | the whole report (Markdown, about 1200 lines): each entry point, wrapper, helper, `GLS_*` bit, `GL_SetState` mask, constant and format pair, with files and counts |
| `--section entry,table,fetched,wrappers,helpers,gls,states,enums,files,pairs` | parts of it |
| `--args NAME[,NAME]` | every call of a function with its arguments, `file:line: NAME(args)` |
| `--sites REGEX`, `--json` | places of anything; everything for another script |

| Total | Number |
|---|---|
| Files read / naming anything of GL's / with a GL call | 4382 / 262 / 114 |
| `gl*` called directly: entry points / calls | 43 / 1090 |
| `GL_*Func` table (glquake.h `QGL_*_FUNCTIONS`): entries / used / uses | 113 / 104 / 1462 |
| Entry points fetched by name: names / places (one false hit: `glQuake`, menu.c:2941, 2956) | 71 / 95 |
| Engine functions named `GL_*`, `GLLight_*`, `GLPalette_*`, `GLMesh_*` | 174 |
| `GL_SetState` calls / different masks | 88 / 43 |
| `GL_*` constants used | 357 |

Cross-check: `glReadPixels` 44 calls in 22 files, by the script and by hand from a plain search.

## 1. Entry points (calls/files)

**Direct (43):** glTexParameteri 178/31, glGetIntegerv 92/31, glViewport 63/26, glDisable 62/31, glPixelStorei 61/26,
glGenTextures 57/33, glEnable 54/28, glDrawArrays 51/29, glReadPixels 44/22, glBlendFunc 42/13, glGetTexLevelParameteriv 37/11,
glGetError 34/10, glColorMask 26/9, glClear 21/12, glTexSubImage2D 21/14, glIsEnabled 19/10, glScissor 18/11, glTexParameterf
18/5, glClearColor 17/11, glGetTexParameteriv 17/3, glReadBuffer 14/6, glStencilOp 14/5, glStencilFunc 13/5, glStencilMask 13/5,
glTexImage2D 13/9, glGetString 11/3, glFinish 10/5, glBindTexture 9/4, glGetFloatv 9/6, glDepthFunc 8/3, glDrawElements 8/7,
glGetTexImage 6/6, glGetTexParameterfv 6/3, glDeleteTextures 4/4, glDepthMask 4/3, glGetBooleanv 4/2, glPolygonOffset 4/2,
glClearStencil 2/2, glCullFace 2/1, glFlush, glFrontFace, glPolygonMode, glTexParameterfv 1/1.

**Table (104 used):** BindFramebuffer 279/42, Uniform4f 152/26, VertexAttribPointer 68/22, ObjectLabel 63/33, FramebufferTexture2D
45/19, GenFramebuffers 39/21, DeleteFramebuffers 38/17, Uniform1i 36/14, Uniform3f 34/7, Uniform1f 31/14, Uniform2f 25/11,
Uniform4fv 24/14, BlitFramebuffer 22/13, TexStorage2D 20/14, DeleteShader 20/8, BindImageTexture 19/5, CheckFramebufferStatus 19/10,
SamplerParameteri 19/5, GenQueries 18/13, UniformMatrix4fv 17/10, BindBuffer 16/4, BufferData 16/8, FramebufferTextureLayer 16/4,
BeginQuery, EndQuery 15/7, GetQueryObjectui64v 15/7, BufferSubData 14/9, DispatchCompute 14/7, MemoryBarrier 14/9, QueryCounter 14/6,
GenBuffers 12/7, GetProgramiv 12/7, TexStorage3D 12/8, DeleteQueries 12/8, DrawArraysInstanced 11/5, GenerateMipmap 11/7,
ClearBufferfv 10/7, BlendEquation 9/2, CompileShader 9/8, GetQueryObjectuiv 9/6, TexImage3D 9/7, BindSampler 8/5, CreateShader 8/7,
DrawBuffers 8/4, DrawElementsIndirect 7/4, GetProgramInfoLog, GetShaderiv 7/5, GetStringi 7/4, AttachShader 6/4, ClearDepthf 6/2,
DeleteProgram 6/5, GetQueryObjectiv 6/4, MultiDrawElementsIndirect 6/4, UnmapBuffer 6/4, VertexAttribIPointer 6/6, CreateProgram 5/5,
DeleteBuffers 5/4, DepthRangef 5/1, GenSamplers 5/5, GetShaderInfoLog 5/5, LinkProgram 5/4, MapBufferRange 5/4, InvalidateFramebuffer
4/2, MakeTextureHandleResident 4/2, PushDebugGroup 4/1, SamplerParameterf 4/1, UseProgram 4/2, DeleteSync 3/2, DrawElementsInstanced
3/2, GetTextureHandle 3/2, MakeTextureHandleNonResident 3/2, TexSubImage3D 3/2, VertexAttribDivisor 3/1, BindTextures, BlendFunci,
ClientWaitSync, CopyBufferSubData, DisableVertexAttribArray, DrawElementsInstancedBaseVertex, EnableVertexAttribArray, FenceSync,
PopDebugGroup, ProgramParameteri, ShaderSource 2, and once each: ActiveTexture, BindBufferRange, BindBuffersRange, BindSamplers,
BindVertexArray, BufferStorage, ClipControl, DebugMessageCallback, DebugMessageInsert, DeleteSamplers, DetachShader, GenVertexArrays,
GetProgramBinary, GetTextureSamplerHandle, MinSampleShading, ProgramBinary, TexStorage2DMultisample, Uniform3fv, ViewportIndexedf,
WaitSync. **Never used:** BindAttribLocation, BindImageTextures, DeleteVertexArrays, FlushMappedBufferRange, GetActiveUniform,
GetQueryObjecti64v, GetQueryiv, GetUniformLocation, MapBuffer.

**Fetched on their own (SDL_GL_GetProcAddress, wglGetProcAddress, eglGetProcAddress):**

| For | Entry points | Where |
|---|---|---|
| Image copies | glCopyImageSubData | gl_texmgr.c:1867, vr/vr_dlss.cpp:510, vr/vr_foveated.cpp:439, vr/vr_worldarrays.cpp:300 |
| Views | glTextureView (EXT, OES names too) | vr/vr_envmap.cpp:666, vr/vr_stereo_single.cpp:178-180 |
| Clears, reads | glClearTexImage, glGetBufferSubData; glGetBufferParameteriv, glCopyBufferSubData | vr/vr_glutil.cpp:176-177; 229-230 |
| Blend | glBlendFuncSeparate | vr/vr_gfx_gl.cpp:3114 |
| Foveation | glBindShadingRateImageNV, glShadingRateImagePaletteNV; glTextureFoveationParametersQCOM | vr/vr_foveated.cpp:369-371; vr/vr_stereo.cpp:514 |
| Multiview | glFramebufferTextureMultiviewOVR; glTexStorage3DMultisample | vr/vr_stereo.cpp:388, vr/vr_stereo_single.cpp:174; :169 |
| Renderbuffers | glGen/Bind/Delete/FramebufferRenderbuffer, glRenderbufferStorage | vr/vr_stereo.cpp:222, 360-364, 383 (the direct eye's depth) |
| Texel buffers | glTexBufferRange | vr/vr_gltexels.cpp:256 |
| D3D12 and Vulkan interop | EXT memory objects, semaphores (13 names); wglDX*NV probes | vr/vr_d3dbridge.cpp:332-339, 1068; vr/vr_backend_openxr.cpp:1081, 1138-1143 |
| Compile threads | glMaxShaderCompilerThreadsKHR/ARB | gl_vidsdl.c:1670, vr/vr_stereo_single.cpp:159 |
| EGL (Linux VR) | 8 egl* | vr/vr_xr_linuxgl.cpp:73-80 |
| Diagnostics | glGetGraphicsResetStatus; attachment query; program interface; object names and sizes; Tracy's queries; glGetInteger64v | vr/vr_eyecheck.cpp:295; vr_temporal.cpp:1069; vr_gllimits.cpp:363-367, vr_tonemap.cpp:746-751; vr_vram.cpp:72-78, vr_main.cpp:1132-1135; vr_tracy.cpp:293-298; vr_d3dbridge.cpp:2218 |

On Android `GL_InitFunctions` retries each table name with EXT, OES, KHR (gl_vidsdl.c:1225, 1238-1250).

**The biggest users** (direct + table + wrapper uses): vr/vr_gfx_gl.cpp 294, gl_rmain.c 182, vr/vr_stereo.cpp 152, vr/vr_glutil.cpp 147,
r_world.c 136, vr/vr_tonemap.cpp 128, vr/vr_envmap.cpp 118, vr/vr_water.cpp 109, gl_vidsdl.c 106, gl_texmgr.c 102, vr/vr_visor.cpp 99,
vr/vr_temporal.cpp 97, vr/vr_lighting.cpp 90, vr/vr_wounds.cpp 84, vr/vr_upscale.cpp 81, gl_rmisc.c 74, r_alias.c 72,
vr/vr_permdecals.cpp 64, vr/vr_stereo_single.cpp 57, vr/vr_dlss.cpp 57, vr/vr_haze.cpp 58, then 90 more files under 55.

## 2. The engine's wrappers: where a Vulkan back end can be put in

| Wrapper | Uses/files | Defined | Does |
|---|---|---|---|
| GL_BindNative | 225/48 | gl_texmgr.c:2421 | binds a texture name to a unit; caches units 0-3 only (`currenttexture[4]`, :2349) |
| GL_BindBuffer | 108/34 | gl_rmisc.c:764 | cached ARRAY, ELEMENT_ARRAY, SSBO, DRAW_INDIRECT (:703-706) |
| GL_UseProgram | 95/49 | gl_shaders.c:454 | cached |
| GL_SetState | 88/43 masks | gl_vidsdl.c:1497 | section 3 |
| GL_BindBufferRange / BuffersRange | 73/26, 4/4 | gl_rmisc.c:815 / 864 | cached SSBO ranges, 32 slots (:802-806) |
| GL_DeleteNativeTexture | 65/32 | gl_texmgr.c:2456 | drops the name from the caches; `VR_NativeTextureDeleted` |
| GL_Upload | 65/33 | gl_rmisc.c:1177 | streaming ring: out a buffer name and an offset |
| GL_ReserveDeviceMemory | 5/4 | gl_rmisc.c:1212 | per-frame memory the GPU writes |
| GL_CreateBuffer / DeleteBuffer | 31/17, 36/17 | gl_rmisc.c:713 | glBufferData + label |
| GL_WriteBufferRange | 9/4 | gl_rmisc.c:743 | a part of a static buffer rewritten in place |
| GL_AddGarbageBuffer | 4/2 | gl_rmisc.c:977 | deleted with its frame's fence |
| GL_GetShaderStorageRange | 6/4 | gl_rmisc.c:845 | reads back the cache, to save and restore binding 0 |
| GL_Bind | 48/18 | gl_texmgr.c:2371 | a `gltexture_t` |
| GL_BindTextures | 10/5 | gl_texmgr.c:2389 | glBindTextures, at most 8 |
| GL_ClearBindings / ClearBufferBindings | 9/6, 6/5 | gl_texmgr.c:2489, gl_rmisc.c:921 | after raw binds |
| GL_ResetState / SampleShading | 8/4, 8/4 | gl_vidsdl.c / :1521 | state re-applied; glMinSampleShading on or off |
| GL_PolygonOffset / DepthRange | 6/3, 9/3 | gl_rmain.c:582 / 613 | section 3.5 |
| GL_BoundDrawFramebuffer / Read | 23/18, 4/4 | vr/iw/gl_vidsdl_fbshadow.c:83, 88 | the bound framebuffer without a glGet |
| GL_CreateFBO / CreateFBOAttachment | 4/1, 8/1 | gl_rmain.c:221 / 188 | the scene's targets |
| GL_BeginGroup / EndGroup | 36, 42 | gl_vidsdl.c:1099 / 1110 | debug groups. VK: vkCmdBeginDebugUtilsLabelEXT |
| GL_SetCanvas, GL_Set2D | 62/21, 8/5 | gl_draw.c:1484, 1516 | 2D transform + viewport |
| gfx::RenderTarget::ensure | about 40 | vr/vr_glutil.cpp:1000-1045 | colour or depth target with its FBO, format, mips, compare mode |
| gfx::readBuffer, clearTexture, readTexImage | | vr/vr_glutil.cpp:221, 258, 478 | synchronous reads, clears |

Installed over the table: a shadow of BindFramebuffer, DispatchCompute, BlitFramebuffer, BufferSubData, TexSubImage3D, GenerateMipmap
(vr/iw/gl_vidsdl_fbshadow.c:64-81); BindFramebuffer wrapped again for foveation (vr/vr_foveated.cpp:298-305); counting macros round
all draws, binds and syncs (glquake.h:900-1016).

Already there to measure parity: `vr_gl_sync_report` (7 kinds of CPU wait: vr/vr_glsafe.cpp:1498), `vr_gl_get_report` (state reads a
frame, per place), `vr_gl_passes` (what broke a render pass: gl_vidsdl_fbshadow.c:21-62), `vr_tex_upload_check` (a hash of every
texture level), `vr_gl_limits_audit` (blocks and samplers of every program), `vr_debug_glstate`, `vr_vram_report`, `vr_gles_report`
(every ES substitute: vr_glsafe.cpp:1858-1883).

## 3. State

### 3.1 GLS_* (glquake.h:310-334; applied in gl_vidsdl.c:1387-1510, only the bits that changed)

| Bits | Value | Sets | Line |
|---|---|---|---|
| GLS_NO_ZTEST | 1<<0 | glDisable(DEPTH_TEST). In GL this also stops depth writes | 1440 |
| GLS_NO_ZWRITE | 1<<1 | glDepthMask | 1444 |
| GLS_BLEND_OPAQUE | 0<<2 (mask 3<<2) | glBlendFunc(ONE, ZERO); **GL_BLEND stays enabled always** (:1554) | 1397 |
| GLS_BLEND_ALPHA | 1<<2 | (SRC_ALPHA, ONE_MINUS_SRC_ALPHA), or VR_CanvasBlend's separate one | 1408-1409 |
| GLS_BLEND_ALPHA_OIT | 2<<2 | attachment 0 (ONE, ONE), 1 (ZERO, ONE_MINUS_SRC_COLOR) when the alpha mode is OIT, else as ALPHA | 1402-1403 |
| GLS_BLEND_MULTIPLY | 3<<2 | (ZERO, SRC_COLOR) | 1412 |
| GLS_CULL_BACK / NONE / FRONT | 0, 1, 2 <<4 (mask 3<<4) | glCullFace | 1427-1431 |
| GLS_ATTRIBS(n) | 3 bits at 6, max 7 | attribute arrays 0..n-1 enabled | 1460-1485 |
| GLS_INSTANCED_ATTRIBS(n) | 3 bits at 9 | divisor 1 on the first n | 1478-1485 |
| GLS_DEFAULT_STATE | | OPAQUE, CULL_BACK, ATTRIBS(1) | |

Fixed at start-up (GL_SetupState, gl_vidsdl.c:1537-1560): front face **CW** (:1551), clip control LOWER_LEFT + ZERO_TO_ONE, clear depth
0, depth test **GEQUAL** (:1543-1544); without clip control 1 and LEQUAL (:1548-1549); seamless cube maps (:1556; Vulkan's are always).
VK: opaque = blendEnable off (cheaper on a tiler than ONE, ZERO). `GLS_NO_ZTEST` without `NO_ZWRITE` must become depth write off.

The most frequent masks: 17 fullscreen opaque passes (ATTRIBS(0), OPAQUE, CULL_NONE, NO_ZTEST, NO_ZWRITE), 11 the same with ALPHA; all
43 masks with their places: `--section states`.

### 3.2 Blend states in use: 14

| # | Colour factors, equation | Where |
|---|---|---|
| 1-4 | GLS's: none; alpha; OIT (two different attachments: `independentBlend`); multiply | |
| 5 | separate: colour (SRC_ALPHA, 1-SRC_ALPHA), alpha (ONE, 1-SRC_ALPHA) | canvases, the UI mask: vr/vr_gfx_gl.cpp:3120 |
| 6 | (ONE, 1-SRC_ALPHA), premultiplied | r_sprite.c:201; vr_gfx_gl.cpp:1814, 2305, 2335, 2672; vr_amb_motes.cpp:426; vr_amb_shafts.cpp:1245; vr_amb_sunvol.cpp:811, 818; vr_gatetransition.cpp:609; vr_rain.cpp:360; vr_visor.cpp:1778, 1910 |
| 7 | (ONE, ONE) | the x-ray: r_alias.c:950 |
| 8 | (DST_COLOR, 1-SRC_ALPHA) | vr_gfx_gl.cpp:1818, vr_carvedtext.cpp:523 |
| 9 | (SRC_ALPHA, ONE) | vr_gfx_gl.cpp:1822 |
| 10 | (1-DST_ALPHA, ONE), "under" | reverse-order particles: vr_gfx_gl.cpp:2261 |
| 11 | (DST_COLOR, SRC_COLOR) | permanent decals: vr_permdecals.cpp:1480 |
| 12 | (ONE, ONE) REVERSE_SUBTRACT | wounds: vr_wounds.cpp:703-704, 2584-2585 |
| 13 | MAX | wounds: vr_wounds.cpp:827 |
| 14 | MIN | decals' blood: vr_permdecals.cpp:1490 |

Each site sets back what the cache believes by hand (42 `glBlendFunc` calls, 9 `GL_BlendEquation`).

### 3.3 State set outside GL_SetState

| State | Values | Where |
|---|---|---|
| Depth function | LESS (reversed Z: only behind) | x-ray r_alias.c:952, back :1064 |
| | GREATER | debug r_alias.c:1052-1054 |
| | ALWAYS | vr_spacewarp.cpp:472, back :487 |
| Colour mask | RGB only | x-ray r_alias.c:951 |
| | none (depth or stencil only) | alias prepass r_alias.c:962, 984; world prepass r_world.c:1255; sky gl_sky.c:811; `once` clean-up vr_gfx_gl.cpp:1896 |
| | R, G, B one at a time (chromatic split) | vr_visor.cpp:1105, 1117, 1125 |
| | alpha only, **with a clear** | vr_water.cpp:4480-4482 |
| Draw buffers (motion target, attachment 1) | {0}, {0, 1}, {none, 1} | vr_temporal.cpp:1264, 1288, 1295 |
| Alpha to coverage + **alpha to one** | alpha-tested models and world with MSAA | r_alias.c:1003-1004, r_world.c:1210-1211 |
| Depth clamp | the held item near the near plane | r_alias.c:803-1126 (left on through its batches) |
| Clip distances | 0: a virtual light's exit plane | vr_lighting.cpp:1127-1261 |
| | 1: a teleporter's two halves | r_alias.c:783, r_world.c:1196-1287, vr_tonemap.cpp:506 (probe) |
| | 2: relief near and far | vr/iw/r_world_solidsplit.c:100-108 |
| Polygon offset | (±1, offset): DECAL -1, FOG -2, SHOWTRIS -3, BMODEL 1 (glquake.h:354-358), fill and line; sign turned with reversed Z | gl_rmain.c:582-604; r_sprite.c:190, 234; gl_rmain.c:1937, 1960 |
| | (toward, 4 x toward) | own motion vectors: vr_gfx_gl.cpp:1696-1699 |
| Polygon mode LINE | showtris; the wound painter covers a triangle's edge texels with it | gl_rmain.c:1936; **vr/iw/r_alias_wounds.c:143** (not on ES: filled only, vr_glsafe.cpp:1402-1415) |
| Depth range | FULL 0..1; VIEWMODEL 0.7..1 (reversed Z), 0..0.3; NEAR 1..1, 0..0 | gl_rmain.c:613-640; used :1444-1446, 1935, 1950-1962 |
| Shading rate image (NV) | per bound framebuffer | vr_foveated.cpp:289 |
| Sample shading | vid_fsaamode; off for particles | gl_vidsdl.c:1521-1524, vr_gfx_gl.cpp:2336 |
| Scissor | 18 glScissor in 11 files, 22 files switch it | `--args glScissor` |
| Viewport | 63 glViewport in 26 files; 6 indexed viewports | vr_lighting.cpp:922 |
| sRGB writes | read and set off for ImGui only; nothing turns it on | vr_imgui.cpp:429-435 |

VK: the alias depth clamp needs `depthClamp`; `alphaToOne` is a feature of its own (corrected by the critic: both devices have it; with an opaque
target whose alpha nobody reads it can be dropped all the same). Colour masks, blend, polygon mode, sample count, alpha to coverage and the
number of colour attachments are **baked into the pipeline on the Quest 3** (no extended dynamic state 3); cull mode, front face,
depth test, write, compare, stencil test and ops, depth bias enable and topology are dynamic (Vulkan 1.3 core).

### 3.4 Stencil: five users of one 8-bit stencil

| Bits | User | Ops | Where |
|---|---|---|---|
| 0x01 | sky: marked, then drawn where marked | ALWAYS 1 REPLACE; EQUAL 1 | gl_sky.c:807-817 |
| 0x02 | OIT: what translucency touched, then the resolve only there | ALWAYS 2 REPLACE; EQUAL 2 | gl_rmain.c:2028-2059 |
| 0x04 | temporal: reactive pixels, **read as a texture** by the TAA and DLSS masks | ALWAYS 4 REPLACE | vr_temporal.cpp:1310-1318; read :1446-1449, vr_dlss.cpp:528-531 |
| 0x7c | reverse-order particles: a value a draw (1-31 << 2), so **bit 4 is shared with the temporal mark** | NOTEQUAL mark; REPLACE in a second FBO with no colour | vr_gfx_gl.cpp:2249-2299 |
| 0x80 | `State::once`: each pixel blended once | NOTEQUAL REPLACE; then the same triangles with ZERO | vr_gfx_gl.cpp:1876-1903 |
| 0xFF | wounds: own 24/8 target, each texel washed once | EQUAL 0 INCR | vr_wounds.cpp:2562-2580 |

`glStencilMask(~0)` before the clears (gl_rmain.c:1067). One **masked stencil clear** (vr_gfx_gl.cpp:2249-2251, bits 0x7c) and one
**masked colour clear** (vr_water.cpp:4480-4482). VK: neither exists (vkCmdClearAttachments writes all bits and channels): draws.

### 3.5 Clears

21 glClear, 10 ClearBufferfv, all scissored by GL when the test is on. Scene: gl_rmain.c:1059-1081 (depth and stencil always, colour
only with gl_clear; a scissored tile in splitscreen). OIT: made only at the first translucent draw, accum 0, revealage 1 (:1988-2001).
Shadow atlases: scissored tiles, depth 0 (vr_lighting.cpp:2130, 2525, 2835, 2879). VK: loadOp CLEAR with a render area where the clear
is first in its pass; vkCmdClearAttachments with rectangles otherwise.

## 4. Depth, projection, and the y direction

- **Depth is already Vulkan's**: 0..1, reversed, near 1, far 0, finite far (gl_farclip): `GL_FrustumMatrix` gl_rmain.c:839-864,
  m[0][2] = -n/(f-n), m[3][2] = f*n/(f-n). The -1..1 branch (`-noclipcontrol`, safe mode) can go.
- After it: `VR_OverrideProjection` (:922), `VR_PortalClip`'s oblique near plane (:960), `VR_TemporalProjection`'s jitter (:961;
  vr_temporal.cpp:1162-1168). The frustum's planes are taken from the same matrix (:968-971), the light clusters' and the eye
  reprojections' inputs too. Environment maps have their own infinite one (vr_envmap.cpp:709-715).
- **+y is up in clip space, windows start at the bottom left.** Everything the engine draws and reads agrees on it.

| What depends on y | Where |
|---|---|
| Canvas viewport and scissor from the bottom | gl_draw.c:1295-1317, 1499; gl_rmain.c:2212; vr_gfx_gl.cpp:1730, 3394 |
| 2D transforms: y scale negative | gl_draw.c:1348, 1350; vr_gfx_gl.cpp:2940 |
| `gl_FragCoord` as an address of a same-size texture | about 75 lines in 25 files (`--sites` on a grep); gl_shaders.h:356-365, 1011, 1499; vr_glsl_surface.h:160-163, 535, 655-685, 738; vr_glsl.h:61, 95-118, 492; vr_haze.cpp:121-186; vr_upscale.cpp:142-174; vr_visor.cpp:695, 762; vr_water.cpp:720 |
| `gl_FragCoord` against clip space (`ndc * 0.5 + 0.5`): **motion vectors** | vr_glsl.h:537, vr_gfx_gl.cpp:1666-1667 |
| Tiles and seats, bottom left | vr_water.cpp:3286-3328, 4476-4635; vr_seatview.cpp:157; vr/iw/gl_screen_seattiles.c:252-288; vr_visor.cpp:702, 1368, 1572, 1775-1913 |
| XR sub-images "from the lower left" | vr/vr_backend.hpp:226-228, vr_backend_openxr_internal.hpp:339, vr_backend_openxr_frame.cpp:484; vr_stereo.cpp:2128, 2255, 2288 |
| DLSS and frame generation: rows bottom-up in shared memory | dlss/qvr_dlss_abi.h:55; vr_dlss.cpp:378-395; vr_dlssfg.cpp:84, 486 |
| The flip at the window, today only for D3D | vr_d3dbridge.cpp:1789 (blit 0..h to h..0), vr_flathdr.cpp:66-79, 384-392 |
| Readbacks bottom-up (screenshots, tests) | section 11 |

VK, two ways (derived from both specs' area formulas):

| | A: GL's rows kept | B: top-down |
|---|---|---|
| Viewport | positive height, clip space as it is | negative height (core since 1.1) |
| Memory of every target | the same texel addresses as GL | mirrored |
| Front face for GL's CW | **VK_FRONT_FACE_COUNTER_CLOCKWISE** | **VK_FRONT_FACE_CLOCKWISE** |
| gl_FragCoord, dFdy, uv maths, viewports, scissors, motion vectors, jitter, DLSS | unchanged | every row of the table above to be changed |
| Flip needed | once: at the swapchain, the XR image, a screenshot | none |
| Weak point | the Quest's **direct eye** (the scene drawn straight into the XR image: vr_stereo.cpp:309-438) has no last pass to flip in | about 75 shader lines and 20 C++ places, silent errors |

A with one exception is the smaller change: the direct eye's pass uses the negative viewport (front face switched, dynamic) and a
`QvrFragCoord()` helper that turns y there. Whichever is chosen: one flag in the pass description, never per draw.

## 5. Textures

### 5.1 Formats

| GL | Used for | Where | VK |
|---|---|---|---|
| GL_RGB, GL_RGBA (made RGB8, RGBA8) | all of gl_texmgr | gl_texmgr.c:74-79, gl_texmgr_upload.c:29-40 | no 24-bit format: RGBA8, alpha 1 by swizzle or in the bytes |
| 0x8E8C (BPTC) | the same with `gl_compress_textures 1` (default 0): **the driver compresses RGBA bytes** | gl_texmgr.c:74-79 | an encoder of ours, or the cvar goes |
| RG8, RGBA8 | normal maps (heights in alpha) | gl_texmgr.c:1609-1613 | same |
| RGBA8 | lightmaps (`gl_lightmap_format` is always GL_RGBA: r_brush.c:530), canvases, wounds, grass burn, rain | | same |
| RGB10_A2 | scene and composite colour (default), dynamic lightmap, permanent decals, flat look, visor | vr_tonemap.cpp:153-157; vr_dlightmap.cpp:254; vr_permdecals.cpp:1134 | A2B10G10R10_UNORM (its 2-bit alpha is the UI mask: vr_water.cpp:4468) |
| RGBA16F | float scene, OIT accum, histories, gate pictures, HDR window, reverse particles | gl_rmain.c:326 | same |
| R11F_G11F_B10F | bloom, environment cube, tone curve choice | vr_bloom.cpp:208, vr_envmap.cpp:652 | B10G11R11 |
| RGBA32F | motion target with TAA (RGBA16F without), NIS tables, tests | vr_temporal.cpp:670, vr_upscale.cpp:411 | same; blending on it is optional: keep attachment 1's blend off |
| R32F, RG16F, R8 | scene distances; DLSS inputs; OIT revealage, volumes, wound blood, detail, masks | vr_water.cpp:849; vr_dlss.cpp:547-549; gl_rmain.c:327 | same |
| R8UI, RG32UI, R32UI | palette LUT 128 cubed and shading rates; light clusters 32x16x32; read helper | gl_texmgr.c:2568, vr_foveated.cpp:215; gl_rlight.c:140 | same; ES's stand-ins (`VR_GLESImageFormat`, vr_glsafe.cpp:1383) are not needed on the Quest 3 |
| RGBA16I, RGBA32UI | rain height map; grass bend map | vr_rainmap.cpp:1481; vr_grassbend.cpp:245 | same |
| SRGB8_ALPHA8 | XR swapchains only | vr_backend_openxr_frame.cpp | UNORM view of an sRGB image (mutable format), as the engine writes display values itself |
| DEPTH24_STENCIL8 | window's scene, wounds, direct eye | gl_rmain.c:273, vr_wounds.cpp:2525, vr_stereo.cpp:354, 363 | not guaranteed (AMD: none): D32_SFLOAT_S8_UINT |
| DEPTH32F_STENCIL8 | the eyes with vr_depth_float | vr_stereo.cpp:2764 | same |
| DEPTH_COMPONENT32F | shadow atlases, environment map | vr_lighting.cpp:258, vr_envmap.cpp:678, 835 | D32_SFLOAT |

Targets: 2D, 2D_ARRAY, 3D, CUBE_MAP, 2D_MULTISAMPLE, 2D_MULTISAMPLE_ARRAY, TEXTURE_BUFFER, RENDERBUFFER. **No swizzle anywhere.**

Upload pairs (all from `--section pairs`): RGBA/UNSIGNED_BYTE (nearly all), RGBA/UNSIGNED_INT_2_10_10_10_REV (vr_dlightmap.cpp:254, 266),
RGBA/FLOAT (vr_upscale.cpp:412, vr_flathdr.cpp:432), RGBA/HALF_FLOAT from a PBO (vr_gatepicture.cpp:841), RGBA_INTEGER/SHORT (rain map),
RGBA_INTEGER/UNSIGNED_INT (grass bend), RG_INTEGER/UNSIGNED_INT, RED/UNSIGNED_BYTE (3D volumes, detail array),
RED_INTEGER/UNSIGNED_BYTE (shading rates). `glPixelStorei` 61 calls: alignment, row length, skips.

### 5.2 How textures live

- gl_texmgr: up to 16384 (`MAX_GLTEXTURES`, :101). A reload in place keeps the name when size and format fit, else a new one.
  2D mips are made on the CPU (1655-1697: row bands on jobs, alpha coverage kept); cube maps and arrays by glGenerateMipmap (:1651).
- `glGenerateMipmap` 11 calls: gl_texmgr.c:1651; amb_webs 1117; detail 385 (array); envmap 980, 1077 (cube), 1071 (one face, through a
  view); gatepicture 846; gfx_gl 2964, 3105 (every canvas), 3197; stereo 1545. VK: a chain of blits with a barrier a level (or a
  compute pass); canvases are regenerated each time they are drawn.
- Views: 6 face views of the environment cube so that one face's mips are remade (vr_envmap.cpp:654-674), one 2D view a layer of the
  stereo arrays (vr_stereo_single.cpp:230-245). VK: views are ordinary.
- Growth: the lightmap (gl_texmgr.c:1860-1892) is a new texture with the old rows copied by the GPU.
- **Partial updates of textures in use**: lightmap runtime rows (vr/iw/r_brush_runtime.c:190, 196, 446, 526), dynamic lightmap (vr_dlightmap.cpp:266),
  rain map rows (vr_rainmap.cpp:1142, 1492-1493), grass bend (vr_grassbend.cpp:279) and burn (vr_grassburn.cpp:271), pictures
  (vr_gfx_gl.cpp:3170), boughs (:983), water volume boxes (vr_water.cpp:515, 594). GL orders them against the draws before and after;
  VK: staging + copy outside a render pass + barriers, collected before the frame's first pass.
- **GL is asked for what we know**: 37 glGetTexLevelParameteriv in 11 files, 17 glGetTexParameteriv (sizes, internal format, levels, filter):
  gl_texmgr_upload.c:64-87, 186-219; vr_worldarrays.cpp:156-250; vr_envmap.cpp:317-327; vr_dlss.cpp:490; vr_flathdr.cpp:490;
  vr_haze.cpp:250; vr_humlook.cpp:922; vr_water.cpp:827; gl_texmgr_reloadalpha.c:42; gl_texmgr_variants.c:184; vr_glutil.cpp:480, 566-622;
  vr_vram.cpp. VK: an image record (format, size, levels, layers, samples, layout, label) behind the 32-bit handle.
- Handles are plain `GLuint`, compared, cached and reused all over (a freed name coming back: `gl_framebufs_serial`, vr_haze.cpp:235,
  vr_water.cpp:820, vr_gfx_gl.cpp:3410). A handle with a generation ends that class of bug.

### 5.3 Samplers

- gl_texmgr: 6 filter modes (gl_texmgr.c:149-157: NEAREST; NEAREST_MIPMAP_NEAREST; NEAREST_MIPMAP_LINEAR, the default; LINEAR;
  LINEAR_MIPMAP_NEAREST; LINEAR_MIPMAP_LINEAR) x (with mips or not) = 12 sampler objects, wrap REPEAT, anisotropy, LOD bias
  (:206-226). They exist only for bindless handles (texture + sampler, :259-264); otherwise the filter is **in the texture** (:269-300), with
  CLAMP_TO_EDGE for TEXPREF_CLAMP, and a cvar change re-applies it to every texture (:444-477).
- LOD bias auto = -log2(fsaa x fsaamode)/2 (:397); a canvas's own (vr_gfx_gl.cpp:3081). ES has none. VK: `mipLodBias` in the sampler.
- Sampler objects of their own: linear + clamp in vr_bloom.cpp:313, vr_stereo.cpp:999, vr_water.cpp:691; nearest vr_glutil.cpp:372.
- Compare: only the shadow atlases: COMPARE_REF_TO_TEXTURE, **GEQUAL**, linear (vr_glutil.cpp:1022-1023; `sampler2DShadow` vr_glsl_lighting.h:61-62).
- Border: only the water's 3D volume, (0,0,0,0) (vr_water.cpp:419-423). REPEAT: noise, detail, grass bend and burn.
- **Changed on a live target**: the scene's colour NEAREST or LINEAR per use (gl_rmain.c:2322-2323); DEPTH_STENCIL_TEXTURE_MODE between
  stencil and depth (vr_temporal.cpp:1446-1449, vr_dlss.cpp:528-531, vr_spacewarp.cpp:474). VK: another sampler; an aspect of its own view.
- Everything together is under 40 different samplers: a cache keyed by the create info, bound with the image or from a table.

### 5.4 Units and image units

Texture units 0-20, and 32 up for texel buffers. World: 0 diffuse, 1 fullbright, 2 lightmap or sky, 3 normal, 4-5 shadow atlases, 6 opaque scene, 7 water
volume, 8 distances, 9 light directions, 11 specular, 12 detail, 13 wounds, 14 decal atlas, 15 dynamic lightmap, 16 liquid cube, 17 portal scene, 18 permanent decals'
atlas (2D array; in liquids the gate's picture, 2D), 19 rain, 20 boughs. Models: 10, 13, 15 wounds, 14 cube. Corrected by the critic: this list had "18 decal atlas"; the moving decals'
atlas is unit 14 (vr_decals.cpp:4104, vr_glsl_world.h:158), 18 is `PermDecalAtlas` (vr_glsl_world.h:514) and `GatePictureTex` (vr_glsl_surface.h:544).
Image units: 0 palette LUT, clusters, histories; 1-3 temporal and DLSS outputs; 7 the upscaler (`--args GL_BindImageTextureFunc`).

VK: **samplers, UBOs, SSBOs and images are four numbering spaces in GL and one per descriptor set in Vulkan**: `binding=0` is at once a
sampler, FrameDataUBO, LightBuffer and an image. One set per class (4 of the Quest 3's 7) keeps the shaders' numbers.

## 6. Buffers and uniforms

| Kind | How | Where |
|---|---|---|
| Streaming ring | 3 frames in flight (gl_rmisc.c:945), 8 MB a frame at first (:968), persistent, coherent, write-only (997-1016), else BufferSubData | GL_Upload, 63 callers: vertices, indices, UBO, SSBO, indirect, one PIXEL_UNPACK |
| | **grows in mid-frame** x 1.5, all three remade, the old ones to the frame's garbage (:1185-1190) | |
| | an upload is good for its own frame only; the check: vr_gfx_gl.cpp:2045 | |
| GPU-written ring | 1 MB a frame (:969) | r_world.c:621 (culled commands), vr/iw/r_world_arrays.c:159-160 (merged indices, commands) |
| Static | 31 GL_CreateBuffer: world vertices, indices, commands, surfaces (r_brush.c:974-1322), models (gl_mesh.c:334-338, pools vr/iw/gl_mesh_pools.c:165), haze, envmap, water, anim | |
| Static, **rewritten in place** | GL_WriteBufferRange: gl_mesh.c:322-323, r_brush_runtime.c:338-411 (on Android a staging copy: gl_rmisc.c:743-752); BufferSubData: barrel, recolour masks (vr_barrelmask.cpp:869, vr_humlook.cpp:772), dents (vr_dents.cpp:608, 900), moss (:621), palettes (gl_texmgr.c:2629), r_brush_runtime.c:229 | |
| Orphaned (BufferData NULL, then fill) | vr_gfx_gl.cpp:1965-1968, 2000-2014; also re-specified whole: grass 2219, 2502, moss 613, shafts 1322, water 2378-2380 | |
| Written by the GPU and kept | marked indices and commands (r_world.c:213-246), models' vertex positions of two frames (vr_temporal.cpp:691, two halves, 957-965), statistics | |
| Pixel pack and unpack | vr_gatepicture.cpp:596, 834-841; vr_envmap.cpp:373-385 | |

Alignments: `ssbo_align`, `ubo_align` (gl_vidsdl.c:1631-1642). Bound at whole-pool ranges with a base index for models (r_alias.c:910-921).
VK: persistent mapping is the normal case, the Quest's memory is all host visible and device local. In-place writes need a copy in the
command buffer with barriers, or versioned buffers; orphaning becomes a new ring slice.

**Uniforms: 320 glUniform calls at fixed locations** (4f 152, 1i 36, 3f 34, 1f 31, 2f 25, 4fv 24, matrices 17, 3fv 1), no names looked up. They are
state **of the program**, kept between draws and frames: places rely on it (vr_wounds.cpp:706-709 sets two back to 0 because V_PolyBlend
left them). Big ones: wound splats 80 vec4 (r_alias_wounds.c:136, r_world_bmodelwounds.c:58-61), particles 40 vec4 + a matrix + 15 more
(vr_gfx_gl.cpp:2340-2430), rain 3 vec4 each (vr_rain.cpp:194), shafts 16 vec4. The non-bindless world sets one int a draw (`DrawID`,
r_world.c:697). VK: the Quest 3 has 256 bytes of push constants (128 is all the spec promises): small ones there, the rest a block in the ring.

UBO bindings (8 in all): 0 frame data (gl_rmain.c:1119; layout glquake.h:453-511); 1 cull frame (r_world.c:242) **or** cluster input
(gl_rlight.c:250); 2 AO **or** grass **or** moss **or** carved text (vr_ao.cpp:2441, vr_grass.cpp:7758, vr_amb_moss.cpp:2850,
vr_carvedtext.cpp:481); 3 retro; 4 boughs (32 KB: vr_glsl.h:390); 5 stereo views; 6 wet; 7 temporal.

SSBO bindings (16, vr/vr_gllimits.cpp keeps them under 16):

| # | Bound as |
|---|---|
| 0 | lights, light styles (gl_rmain.c:1106); borrowed by palettes (:462), particles, tubes, wires (vr_gfx_gl.cpp:2446, 2768, 2861), rope shadows (vr_ropeshadow.cpp:423) and **put back by hand** |
| 1 | call parameters; model instances; indirect commands (compute) |
| 2 | brush instances; bone or vertex poses; index buffer (compute) |
| 3 | decals; visibility (compute) |
| 4 | decal grid; recolour masks (models); marked surfaces (compute) |
| 5, 6 | vertex to command, command to call; surfaces, source and destination commands (compute) |
| 7 | shadow faces; command remap; merge items |
| 8, 9 | smooth animation's rest and swing; merge index in and out |
| 10, 11, 12 | permanent decals' table; pose fractions or carved boxes; dents or decal reach |
| 13, 14 | vertex positions, this frame (**written by the vertex shader**: gl_shaders.h:2057, 2102) and last; 13 also particle waste (written by a fragment shader, debug) |
| 15 | hot barrels' masks (models); TAA statistics (compute) |

Up to 9 blocks in one vertex and 5 in one fragment shader (vr_gllimits.cpp:68). The Quest 2 has 4 and 4: vr/vr_gltexels.cpp rewrites ten read-only
arrays into texel buffers (table :46-61). VK: query maxPerStageDescriptorStorageBuffers there; with buffer device address or one set of
unsized arrays this file goes away.

## 7. Order and synchronisation

| Kind | Where | VK |
|---|---|---|
| Frame fences | glFenceSync gl_rmisc.c:1156; at the next frame glWaitSync on the last one's (:1114), ClientWaitSync 1 s on its own (:1123), glFinish if it times out (:1127) | timeline semaphore |
| Second fence | vr_gatepicture.cpp:601, polled 623 | the same timeline |
| glMemoryBarrier, **only 14** | gl_rlight.c:275; gl_texmgr.c:2637, 2685; r_world.c:225, 246, 632; r_world_arrays.c:245; vr_dlss.cpp:551; vr_gfx_gl.cpp:2075; vr_temporal.cpp:957, 1450, 1483; vr_tonemap.cpp:856; vr_upscale.cpp:704 | the only places that tell what depends on what |
| glFinish | gl_rmain.c:2361 (r_speeds), 2369 (gl_finish); gl_rmisc.c:697, 1064; gl_mesh_pools.c:122 (pool settled); vr_lighting.cpp:2116, 2133, 2407 (tests); vr_d3dbridge.cpp:2222 | device or queue wait |
| glFlush + shared fence | vr_d3dbridge.cpp:1746-1756 | the same semaphore imported by both |

Everything else is GL's implicit order: draw then sample the target, copy then draw, BufferSubData between draws, two passes writing one
target. VK: every one is a layout change and a barrier: derived by a tracker at pass level (what each pass reads and writes), not by hand at the
279 framebuffer binds. The compute steps: cull and mark (r_world.c:217, 222, 245), gather commands (:631), merge indices (r_world_arrays.c:47),
clusters 4x2x32 groups, twice in VR with a shared copy (gl_rlight.c:252, 264), palette LUT **128 dispatches with a uniform each**
(gl_texmgr.c:2631-2637), palette post-process (:2684), temporal (vr_temporal.cpp:1448, 1482), DLSS inputs (vr_dlss.cpp:530, 550), upscaler (vr_upscale.cpp:703).

## 8. Queries

| Kind | Where | Read |
|---|---|---|
| ANY_SAMPLES_PASSED | vr_amb_moss.cpp:2843, vr_amb_shafts.cpp:1342, vr_ropeshadow.cpp:435, vr_grass.cpp:7799, vr_tonemap.cpp:575 | GL_QUERY_RESULT (may wait): :2894, 1403, 643, 7856, 582: tests and reports |
| SAMPLES_PASSED | vr_amb_shafts.cpp:1344, gl_rmain_zoned.c:60, r_world_fragments.c:47 | reports |
| Pipeline statistics (vertex, fragment invocations, clipping primitives) | gl_rmain_zoned.c:57-59, r_world_fragments.c:45 | reports. VK: `pipelineStatisticsQuery` |
| PRIMITIVES_GENERATED | vr_tonemap.cpp:574 | probe. VK: another statistic |
| TIME_ELAPSED | vr_amb_moss.cpp:2833, vr_grass.cpp:7626 | VK: two timestamps |
| TIMESTAMP | vr_lighting.cpp:2409-2420, 2772, 3004; gl_rmain_zoned.c:56, 72; vr_flathdr.cpp:153, 161; vr_rain.cpp:278, 398; vr_dlssfg.cpp:602; vr_profile_client.cpp:427; Tracy | polled, or after some frames |

No draw depends on a query's result (no conditional rendering). VK: a query must begin and end in one render pass or wholly outside:
gl_rmain_zoned.c's zones span framebuffer changes. One pool a frame, reset by the host, read after the frame's fence.

## 9. Vertex layouts (attribute: format; 68 + 6 pointer calls; one VAO: gl_vidsdl.c:1627)

| Layout | Stride | Attributes | Where |
|---|---|---|---|
| World | glvert_t | 0 3f, 1 4f, 2 1f, 3 **4 ubyte integer**, 4 1f, 5 3f, 6 4f (4, 6 or 7 enabled: r_world.c:1198) | r_world.c:641-647 |
| Environment map | glvert_t + a second buffer of stride 8 | 0-3 as the world, 4, 5 4 unorm8 | vr_envmap.cpp:766-772 |
| Liquid mesh | MeshVert | 3f, 4f, 1f, 4 ubyte integer, 1f | vr_water.cpp:4683-4687 |
| Shadows, world | | 0 3f of glvert_t; layered: 0 1 uint **per instance, tight**, 1 3f | vr_lighting.cpp:1202; 991-993 |
| Models IQM | iqmvert_t | 3f, 4 snorm8, 2f, 4 unorm8, 4 ubyte integer | r_alias_meshpool.c:53-57, r_alias_wounds.c:124-128 |
| Models MDL, MD3 | meshst_t | 0 2f; **positions pulled from an SSBO by gl_VertexID** | :60; 132 |
| 2D | guivertex_t | 2f, 2f, 4 unorm8 | gl_draw.c:654-656, gl_draw_group.c:122-124 |
| Sky box; sprites | | 3f, 2f | gl_sky.c:779, r_sprite.c:223 |
| Classic particles (instanced); debug lines | | 3f, 4 unorm8 | r_part.c:740; gl_rmain.c:1484 |
| gfx::Vertex | | 3f, 2f, 4f, 1f | vr_gfx_gl.cpp:1869-1873 |
| Webs; bullet trails; carved text | | 3f 2f 4 unorm8 1f; 4f x3; 3f 2f 3f 3f 3f | vr_amb_webs.cpp:3341; vr_bttrails.cpp:625; vr_carvedtext.cpp:484 |
| Shafts; decal bake; haze; probe | | 4f x n; 4f 4f; 4f; 3f | vr_amb_shafts.cpp:1218; vr_permdecals.cpp:1299; vr_haze.cpp:755; vr_tonemap.cpp:502 |
| Moss, grass (instanced) | MossInstance, GrassInstance | 4f x n, then **4 ushort read as float, not normalised** | vr_amb_moss.cpp:1440-1442; vr_grass.cpp:7573-7575 |
| Fullscreen triangle, particles, rain, tubes, wires, motes | none | gl_VertexID | vr_glutil.hpp:16 |

**A disabled array is still read.** With an attribute's array off, GL gives the shader the current generic value, (0, 0, 0, 1), and nobody sets one
(no `glVertexAttrib4f` in the tree). The world's vertex shader declares attributes 4 and 5 always (gl_shaders.h:690-691: "0 elsewhere (unset)") while
r_world.c:1198 enables only 4 arrays unless the decals (7) or the wind (6) are on. With the wind off the alpha-tested world still tests
`in_swellpin < 0.0` (:759) and must get 0: the buffer holds the boughs' negative values there. VK: every input a shader reads needs a binding, so either
a variant without it, or that attribute from a zero-stride buffer of zeros; giving it the real data is a visible change.

VK: R16G16B16A16_USCALED is optional as a vertex format: UINT and a conversion in the shader (grass, moss). An attribute's signedness must match:
`ivec4 in_styles` (gl_shaders.h:608) and `ivec4 in_indices` (:1966) are fed ubytes: make them `uvec4`. Vertex input is dynamic on the Quest 3
(VK_EXT_vertex_input_dynamic_state) but 17 layouts are few enough for the pipeline key.

## 10. Draws

Topologies: TRIANGLES (nearly all), TRIANGLE_STRIP instanced (r_part.c:743, vr_grass.cpp 4 calls, vr_amb_moss.cpp 2), **TRIANGLE_FAN** (gl_sky.c:783: 4
corners, 6 times: make it a strip or 6 indices; Vulkan has fans but not on portability drivers), LINES (debug: gl_rmain.c:1489). No primitive restart, no
quads, no adjacency, no tessellation, no geometry shader. Index types: UNSIGNED_SHORT (2D, sprites, models) and UNSIGNED_INT (world, liquids, shadows,
environment). No 8-bit ones.

| Path | Call | Where |
|---|---|---|
| World, bindless (PC) | MultiDrawElementsIndirect over GPU-culled commands, twice when two program halves (parameters uploaded again since gl_DrawID starts anew) | r_world.c:655, 664 |
| World, bound textures (Quest, safe mode) | a loop: Uniform1i(DrawID), textures, DrawElementsIndirect; texture-array twins merge them | r_world.c:697, 701; r_world_arrays.c:324-340 |
| Liquids | MultiDraw or a loop | r_world_liquidmesh.c:34, 49 |
| Shadows, layered | MultiDrawElementsIndirect, gl_ViewportIndex | vr_lighting.cpp:1001, 1006 |
| Models | DrawElementsInstanced(BaseVertex) | r_alias_meshpool.c:23, 25 |

VK: `multiDrawIndirect`, `drawIndirectFirstInstance`, `shaderDrawParameters` are on both devices, so the Quest can take the bindless path and
the loop, the arrays and their compute merge can go after a measurement.

### Shader built-ins whose meaning changes

| GL | Vulkan | Where it matters |
|---|---|---|
| gl_VertexID (includes base vertex) | gl_VertexIndex, the same | `gl_VertexID - BatchBaseVertex` gl_shaders.h:1949 stays right |
| gl_InstanceID (**without** base instance) | gl_InstanceIndex (**with** firstInstance) | `gl_BaseInstanceARB + gl_InstanceID` gl_shaders.h:556 becomes gl_InstanceIndex; `call.baseinstance + gl_InstanceID` (:558) would count it twice; also :1945-1947, 2092, 3857, 4042, 4056 |
| gl_DrawIDARB | gl_DrawID | :616 |
| gl_PrimitiveID **in a fragment shader** | needs the `geometryShader` feature (SPIR-V Geometry capability) | hot barrels' and recolour masks: vr_glsl_alias.h:1847 |
| gl_ViewportIndex in a vertex shader | `shaderOutputViewportIndex`, `multiViewport` | gl_shaders.h:2094, vr_lighting.cpp:218 |
| gl_SampleID | `sampleRateShading` | OIT resolve gl_shaders.h:4192 |
| gl_ClipDistance[0..2]; must all be written if declared (no per-plane enable) | `shaderClipDistance` | GL_CLIP_DISTANCEi off today means the value is ignored: set it to 1 in the constants, or a variant |
| flat varyings: GL takes the **last** vertex, Vulkan the **first** | nothing if equal over the triangle; else VK_EXT_provoking_vertex | from vertex data: `out_woundside` vr_glsl_alias.h:420 (equal by design: comment at :410-412), `out_bough` gl_shaders.h:779 (from `in_swellpin`'s whole part: equal if a bough's faces are; not checked); the other assignments looked at are per call, surface or instance |
| `invariant gl_Position` | kept in SPIR-V | depth prepasses pass GEQUAL on equal depth: gl_shaders.h:705, 1951 |
| noperspective | native; ES's w-multiplied stand-in goes | gl_shaders.h:725, 2046 |
| bindless `uvec2` handle to sampler | index into a descriptor array, nonuniformEXT | gl_shaders.h:733, 1525, 1670; vr_glsl_world.h:22 |

## 11. Framebuffers, copies, reads

- 279 framebuffer binds in 42 files; 39 GenFramebuffers sites. Framebuffer 0 is "the window" and also "nothing bound": tests and the loading picture read it back.
- Scene set (gl_rmain.c:188-416): composite colour + depth/stencil; scene (MSAA by TexStorage2DMultisample, sample places not fixed); OIT accum RGBA16F +
  revealage R8 **sharing the scene's depth/stencil**; resolved scene; 16x16 tokens without a window.
- Passes broken in the middle of a view (the scene is left and bound again): OIT and back (gl_rmain.c:1988-2070); refraction resolve (vr_gfx_gl.cpp:3361-3370); scene
  distances from the depth just drawn, half size (vr_water.cpp:861-873), made twice when read after the opaque liquids; haze's copy of the scene (vr_haze.cpp:309-354);
  half-size particles and the reverse-order ones, which swap a colour and a mark FBO **per batch** (vr_gfx_gl.cpp:2242-2301); the culled commands' dispatch between
  brush model draws (r_world.c:621-632); GL_Upload has no such cost. VK: each is a render pass end, a store and a load on the Quest; collect dispatches before the
  scene pass; the mark step can be one pipeline inside one pass (stencil write, no colour output), reading the colour needs an input attachment or feedback.
- Attachments by level and layer: vr_permdecals.cpp:1355, 1463 (level x layer x bake), vr_wounds.cpp (a layer a mask, 664-701), stereo views, light atlases. VK: cached image views.
- Load and store: the driver decides today; only 4 invalidates (vr_stereo.cpp:752, 755 depth/stencil; 2474 colour; vr_spacewarp.cpp:448). VK: must be stated for every pass.
- Multiview: 2-layer colour and depth arrays, MSAA through EXT_multiview_texture_multisample, then **each eye goes on alone in its own layer** with the same depth
  (vr_stereo_single.cpp:225-339); direct eye: a framebuffer per XR image, up to 8 (vr_stereo.cpp:309-438). VK: viewMask 3, then passes on one layer's views.

**Blits (22):**

| Kind | Where | VK |
|---|---|---|
| MSAA resolve, same size | gl_rmain.c:2236; vr_gfx_gl.cpp:3369 | resolve attachment or vkCmdResolveImage (same format only) |
| MSAA resolve to an offset, into another target (perhaps the window, another format) | gl_rmain.c:2241; vr_haze.cpp:342 (a part) | resolve, then copy; or a shader |
| 1:1 | vr_dlss.cpp:394, 639; vr_dlssfg.cpp:365; vr_flathdr.cpp:970; vr_flatlook.cpp:232; vr_gfx_gl.cpp:3135; vr_permdecals.cpp:1161; vr_stereo.cpp:1400 | vkCmdCopyImage |
| Flipped | vr_d3dbridge.cpp:1789 | with the present |
| Scaled, LINEAR | vr_haze.cpp:329 (exactly half); vr_visor.cpp:1458, 1600; vr_stereo.cpp:973 (mirror window); vr_upscale.cpp:536; vr_shaderload.cpp:331, 353 | vkCmdBlitImage, or a draw |
| Edge row and column repeated, 1 texel stretched to 4 | vr_upscale.cpp:460, 464 (**source and destination are the same image**, regions apart; the second reads what the first wrote) | allowed with the image in GENERAL and a barrier between the two; or clamp the uv in the filters |

GL blits obey the scissor test (vr_dlss.cpp:637-643 works round it), Vulkan's do not. glCopyImageSubData: lightmap growth, world arrays (compressed too: vr_worldarrays.cpp:283-291),
DLSS, shading rates (layers).

**Pixel reads.** 44 glReadPixels in 22 files, 18 GetTexImage in all, buffer reads by gfx::readBuffer (vr_glutil.cpp:221-256). All wait for the GPU but three: gate pictures
(vr_gatepicture.cpp:599, PBO + polled fence), envmap's PBO (vr_envmap.cpp:373-385, then mapped at once), polled timers.

| Needed in play or for a feature | Where |
|---|---|
| Loading screen's background from the window (RGB) | vr/iw/gl_vidsdl_loading.c:63-70 |
| Gate pictures (RGBA16F half floats, async) | vr_gatepicture.cpp:596-632 |
| Alpha of a texture read back to reload it | vr/iw/gl_texmgr_reloadalpha.c:49; variants gl_texmgr_variants.c:190 |
| Bump maps from textures | vr_pbr.cpp:427, 467 |
| Dynamic lightmap read | vr_dlightmap.cpp:1465, 1509 (check whether test only) |
| World UI, tree boughs | vr_worldui.cpp:1238, vr_treeboughs.cpp:1566 |
| Screenshots | gl_texmgr.c:599-606 for textures; the window's own reads belong to another map |

The rest are tests and debug commands (`--args glReadPixels`): seat tiles, eye check, HDR, tone map, wounds, portals (colour **and depth**), spacewarp (depth), mock back end. Formats read:
RGBA8, RGB8, RGBA32F, RGBA16F, RG(BA) integer, 2_10_10_10_REV, RED, DEPTH_COMPONENT float. VK: one `readImage(image, level, layer, rect, format)` that copies to a host buffer, submits and
waits, converts, and returns GL's row order: keeps the test suite alive.

## 12. State read back from GL (Vulkan has none: each needs our own record)

| Reads | Where |
|---|---|
| Framebuffer bindings (shadowed already: `GL_Bound*Framebuffer`), read raw in | vr_glutil.cpp:263, 595-598; vr_permdecals.cpp:1347; vr_shaderload.cpp:319-323; vr_eyecheck.cpp:225, 264; vr_gadget.cpp:1981, 2260; vr_gadget_panel.inc:199; vr_tonemap.cpp:601; vr_water.cpp:3326; vr_wounds.cpp:4079, 5084; vr_wounds_diag.cpp:83, 124, 668, 902; gl_vidsdl_loading.c:63 |
| Viewport, scissor | vr_glutil.cpp:273-274, 388-391; vr_permdecals.cpp:1348-1349; vr_shotframe_test.cpp:70-73; vr_stereo.cpp:1691-1692; vr_dlss.cpp:637; gl_screen.c:2525 |
| Colour mask, depth mask, clear colour | vr_glutil.cpp:273-274; vr_imgui.cpp:422-446; vr_stereo.cpp:1691 |
| Pixel store | vr_glutil.cpp:421, 498, 575; vr_imgui.cpp:422-425 |
| Texture, sampler, buffer bindings | vr_glutil.cpp:196, 414, 478; vr_dlssfg.cpp:436 |
| Storage range 0 (our cache) | vr_gfx_gl.cpp:2445, 2767, 2860; vr_ropeshadow.cpp:422 |
| Checks of the shadows themselves | gl_vidsdl_fbshadow.c:96-97; gl_texmgr skipped-bind check :35, 66 |
| Limits and memory | gl_rmain.c:292-293; gl_texmgr.c:1058; gl_vidsdl.c:1310-1325, 1572, 1631; gl_mesh_pools.c:209; gl_shaders_cache.c:215-219; vr_gllimits.cpp:139-174; vr_gltexels.cpp:292; vr_foveated.cpp:360-374; vr_main.cpp:1082-1096 |

VK: passes that name all their state make every row but the last unnecessary. ImGui: use its Vulkan back end in a pass of its own. Corrected by the critic: that back end is
**not** in `Quake/thirdparty/imgui` (only opengl3 and sdl2 are); the matching version is in the local clone (`git -C C:/OHWorkspace/imgui show v1.92.8:backends/imgui_impl_vulkan.cpp`, 110,509 bytes): no download.

## 13. Extension and capability switches to retire or map

| Today | VK |
|---|---|
| gl_buffer_storage_able, gl_multi_bind_able, gl_clipcontrol_able, `-nobufferstorage -nomultibind -noclipcontrol` (gl_vidsdl.c:1342-1366) | always |
| gl_bindless_able (needs shader_draw_parameters, :1357-1359), `-nobindless` | descriptor indexing |
| gl_viewport_layer_able 1 ARB, 2 AMD, 3 NV (:1372-1377), `-noviewportlayer` | core 1.2 feature |
| gl_max_anisotropy probe (:1300-1338) | limits |
| GL safe mode and vendor workarounds (vr_glsafe.cpp), `-glescompat`, `VR_GLESForm` | gone with ES; a Vulkan set of its own |
| KHR_parallel_shader_compile (:1665-1670) | pipelines made on our threads |
| Program binaries (GetProgramBinary, ProgramBinary) | VkPipelineCache |
| NV shading rate image, palette 1x1, 2x2, 4x4 (vr_foveated.cpp:215-464) | KHR_fragment_shading_rate attachment (its texel size differs from NV's 16x16: query) |
| QCOM texture foveation on swapchain images (0x8BFB, 0x8BFC, 0x8BFE: vr_stereo.cpp:514) | EXT_fragment_density_map from the XR runtime |
| KHR_debug labels, groups, messages | EXT_debug_utils |
| glGetError, 34 calls | validation layer; asserts |

## 14. Features the renderer needs of a device

multiDrawIndirect, drawIndirectFirstInstance, shaderDrawParameters, descriptor indexing (runtime arrays, non-uniform sampled images, partially bound, update after
bind), independentBlend, dynamicRendering, synchronization2, timelineSemaphore, samplerAnisotropy, shaderClipDistance (3), depthClamp, sampleRateShading, fillModeNonSolid
(wound painting), vertexPipelineStoresAndAtomics (motion vectors), fragmentStoresAndAtomics (debug only), shaderStorageImageExtendedFormats (r8, r8ui, rg16f, rg32ui), multiViewport +
shaderOutputViewportIndex (layered shadows, else a pass a face), geometryShader **only** for gl_PrimitiveID, multiview (VR), pipelineStatisticsQuery and occlusionQueryPrecise (reports),
textureCompressionBC (PC). CAPS.md confirms most on both devices; it does not list geometryShader, alphaToOne, samplerAnisotropy or occlusionQueryPrecise.
Corrected by the critic, from the two dumps: geometryShader, alphaToOne and occlusionQueryPrecise are there on both; samplerAnisotropy (16x), pipelineStatisticsQuery and BC textures on the Quest 3
too (samplerAnisotropy of the PC was not printed). `multiviewGeometryShader` is 0 on the Quest 3: no geometry stage in a multiview pass (none is planned).

## 15. What the design must answer

1. **State as pipelines.** 43 `GL_SetState` masks x 14 blend states x colour masks x attachment sets x sample counts, set in pieces and restored by hand (section 3). On the Quest, blend, mask,
   polygon mode and samples are in the pipeline. Suggest: a `PipelineState` value named at each draw's site (no global state), a table of all pairs used, recorded by a run
   and made before play; cull, depth, stencil, bias dynamic.
2. **y direction** (section 4): decide A or B before any shader is ported.
3. **Descriptors** (5.4, 6): four GL number spaces to one, bindings reused with several meanings, binding 0 saved and restored. Suggest: set 0 frame (UBO ring, dynamic offsets), set 1 all textures
   (bindless), set 2 per pass, buffers by device address or one storage set; no "current binding" at all.
4. **Uniforms** (6): 320 calls, persistent per program. Suggest a struct a program, pushed (<= 256 bytes on both, 128 promised) or from the ring; every site must write all of it, or yesterday's values
   the code relies on are lost.
5. **Barriers and layouts** (7): 14 explicit, the rest implicit. A pass graph or tracker that knows each image's last use.
6. **In-place updates** (5.2, 6) of buffers and textures the GPU may still read, with 3 frames in flight: an upload queue run before the first pass, versioning for whole rewrites.
7. **The ring grows in mid-frame** (gl_rmisc.c:1185): descriptors already written hold the old buffer. Chain blocks instead of remaking.
8. **Mid-scene pass breaks** (11) on the Quest: haze, distances, particles, refraction, dispatches between draws.
9. **OIT**: two attachments with different blends, the scene's depth/stencil shared, the resolve by stencil, sampled per sample with MSAA (gl_rmain.c:1988-2070).
10. **Stencil** (3.4): one 8-bit plane shared by five users, read as a texture, with a masked clear; D24S8 is not everywhere.
11. **Texture metadata** (5.2) asked of GL: image records behind the handles.
12. **Driver services that end**: BPTC compression, 24-bit formats, glGenerateMipmap, format conversion in blits and reads.
13. **Reads** (11): one blocking reader with GL's conversions and row order, so the tests stay.
14. **Layered shadows** by gl_ViewportIndex from the vertex shader, up to 6 viewports, atlas tiles cleared by scissor (vr_lighting.cpp:892-1106, 2830-2880).
15. **Multiview, then one eye at a time** in the same images (11); MSAA arrays; the direct eye without a last pass.
16. **Foveation**: two different mechanisms, tied today to which framebuffer is bound (vr_foveated.cpp:298-305).
17. **Shader meaning changes** (9, 10): instance index, provoking vertex, clip distances always on, fragment gl_PrimitiveID, attribute signedness, USCALED, attributes read with their array off.
18. **MSAA resolve with an offset or another format** (gl_rmain.c:2241).
19. **Queries across passes** (gl_rmain_zoned.c).
20. **DLSS, frame generation, Reflex, HDR** go through shared D3D12 textures and one shared fence (vr_d3dbridge.cpp:1690-1761): with Vulkan either the same with Vulkan's external memory, or the vendors' Vulkan paths.

## 16. A porting order this map suggests

Wrappers first (section 2): image, buffer, sampler records and the ring behind the present names; then `gfx::RenderTarget` and the fullscreen passes (28 of 88 state calls are two masks); then 2D, `vr_gfx_gl.cpp`, world, models, shadows;
OIT, particles and haze after the pass tracker exists; tests' readers with the first pass, so that every later one can be compared with GL by picture.

## 17. Not read, and open

- **Not read line by line**: the shader texts beyond what is cited (gl_shaders.h, vr_glsl*.h), vr_visor.cpp, vr_water.cpp but for the parts cited, vr_grass.cpp, vr_amb_*.cpp, vr_tonemap.cpp's probes, vr_wounds_diag.cpp, vr_xr_linuxgl.cpp, vr_backend_openxr*.cpp,
  vr_dlssfg.cpp, vr_flathdr.cpp, the shader compile and cache files (gl_shaders*.c): their GL calls are in the inventory, their logic is not here. ImGui's own GL back end (thirdparty) is not counted.
- The number of (program, state, attachment formats) combinations really drawn: no run was made. A recorder in `GL_UseProgram` + draw would give the pipeline list.
- Whether every blended draw leaves the motion attachment off (VR_TemporalMotionWrites, vr_temporal.cpp:1250) was not checked: RGBA32F blending is optional in Vulkan.
- `flat` varyings other than those cited were judged from their assignments, not all of them.
- The Quest 2 and 3S, AMD and Intel are not measured (CAPS.md).
- Whether the OpenXR runtimes accept a vertically flipped projection layer (which would spare way A its exception on the Quest) was not looked up.
  Corrected by the critic: an extension for it exists, `XR_FB_composition_layer_image_layout` with `XR_COMPOSITION_LAYER_IMAGE_LAYOUT_VERTICAL_FLIP_BIT_FB`
  (Windows/OpenXR/include/openxr/openxr.h:2801-2808); whether the Quest's runtime offers it, and with foveation, is still open.
