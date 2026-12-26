# The diff with Ironwail

What Quake VR changes in Ironwail's own files, where the rest of its code lives, and why some of it stays inline. A
current guide for whoever edits an engine file or merges a newer Ironwail. The marking rules are in
[IRONWAIL_ISOLATION.md](IRONWAIL_ISOLATION.md).

Quake VR forks Ironwail at `1eabd0df` ("Change version to 0.8.2", tag `v0.8.2`; `git merge-base HEAD ironwail/master`).
Its own code is in `Quake/vr/` (the module), `Quake/game/` (the game code) and the folders Ironwail doesn't have
(`quakevr/`, `Misc/`, `docs/`, `Android/`, `Installer/`, `Tools/`, `Windows/OpenXR/`); what remains in Ironwail's own
files is hooks into the module and the engine changes the module needs. To list it:

    python Misc/quakevr/iw_diff.py              # the totals (--files: per file; --md N: the N most changed as a table)
    git diff --stat v0.8.2 HEAD --diff-filter=M -- . ':!Quake/vr' ':!external'
    git grep -n QVR -- Quake ':!Quake/vr'

On 2026-12-22 that was 156 of Ironwail's 179 files, +25161 / -14458 lines in 4694 hunks, every one marked. Quake VR
deleted some of Ironwail's files (`--diff-filter=D` lists them): the 32-bit Windows platform, SDL 1.2, Watcom,
Code::Blocks, the Visual Studio projects (the build is CMake: [BUILD_SPEED.md](BUILD_SPEED.md)) and Ironwail's own
workflows.

The per-file tables of October and November 2026 (what each file's changes were for) are in
[archive/IRONWAIL_DIFF_LOG.md](archive/IRONWAIL_DIFF_LOG.md).

## Where the code went

| Now in | Was in | What |
|---|---|---|
| `Quake/shaders/` (`Quake/vr/vr_glsl.h` until the Vulkan renderer) | `gl_shaders.h` (1600 lines) | Quake VR's GLSL, first as macros (`SHADOW_FUNCTIONS`, `LIQUID_FUNCTIONS`, `QVR_WORLD_FS_LIGHT`...), each spliced into its shader by one `// QVR` line; the shaders' text checked identical when it moved |
| `Quake/vr/vr_normalmaps.cpp` | `gl_texmgr.c`, `gl_model.c` | normal maps made from shading and skins, heights, islands, the skin cache key, coverage-kept alpha mips, `VR_LoadNormalMap` |
| `Quake/vr/vr_modelload.cpp` | `gl_model.c`, `r_brush.c` | `.lux` deluxemaps (load and texels), item boxes' texture ranges, external skins, skins' and MD5 skins' normal maps |
| `Quake/vr/vr_render.cpp` (`VR_AliasInstance`) | `r_alias.c` | the alias instance's VR data in one call (`vraliasinstance_t`) |
| `Quake/vr/vr_gfx_gl.cpp` | `gl_rmain.c` | `VR_OpaqueSceneTexture`, `VR_BindOpaqueScene`, `VR_SceneTarget` |
| `Quake/vr/vr_progs.cpp` | `pr_edict.c` | `VR_CheckLoadedReferences` (saved games) |
| `Quake/vr/vr_physics.cpp`, `vr_climb.cpp` | `sv_phys.c` | `VR_ClientSpecialMove` (teleport, climbing), their profiling |
| `Quake/vr/vr_cmdtoken.cpp` | `cmd.c` | the console's tokenizer for arguments of any length |
| `Quake/vr/vr_crash.cpp` | `pl_win.c`, `platform.h` | test runs' crash report and error file |
| `Quake/vr/vr_sleep.cpp` | `main_sdl.c` | the frame cap's high-resolution sleep |
| `Quake/vr/vr_api.h`, `vr_api_render.h` | per-file includes, `glquake.h`, `cmd.h`, `vr_ao.hpp`, `vr_sights.hpp`, `vr_tonemap.h` | each engine file that calls a hook includes them after `quakedef.h` (`#include "vr/vr_api.h"`; no longer in quakedef.h, so an edit recompiles those files alone); `VR_TIMED` (load timing) |
| `Quake/vr/vr_engine.hpp` | engine headers | declarations of engine functions only the module calls |
| `Quake/vr/vr.mk` | the Makefiles | the module's objects, flags and rules |
| `quakevr/.gitignore`, `Quake/vr/.gitignore` | `.gitignore` | the game folder's and the module's ignores |
| `Quake/vr/iw/*.c` (about 150 files) | most of Ironwail's files | whole blocks of Quake VR functions moved as they were; each file includes its block back at the same place (`#include "vr/iw/<file>_<what>.c" // QVR: ...`), so it stays in that translation unit (its statics, C, the same flags); `Quake/vr/iw/README.md` |

## What stays inline, and why

- Hot paths: the world traces (`world.c`: narrower hulls, precise hits), the brush and alias draw paths (`r_world.c`,
  `r_alias.c`), the light loops in the shaders: moving them out to the module would add calls per entity or per
  surface. (A whole block of them can still go to `Quake/vr/iw/`: included, it compiles where it was.)
- Code that needs a file's statics (`framesetup`, `glcanvas`, the console's text, the menus, the zone, the command
  buffer, the texture list): moving it to the module would mean exposing more of the engine than the move saves; whole
  functions of it go to `Quake/vr/iw/` instead (they keep the statics).
- Our lines inside Ironwail's functions (a hook, a changed condition, a block in the middle of a function): an included
  block must be whole top-level definitions, so these stay as hunks.
- Engine fixes the module needs (a growing command buffer, lines of any length, no fixed cvar count, a bigger zone,
  atomic config writes): they change Ironwail's own logic.

## Marking

Every hunk in Ironwail's files has a `// QVR` comment that says why, and there are no formatting-only changes. The build
fails on an unmarked one (`qvr_checks iw_markers`). The forms are in
[IRONWAIL_ISOLATION.md](IRONWAIL_ISOLATION.md), "The marker convention (one)".
