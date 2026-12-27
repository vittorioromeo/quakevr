/*
Copyright (C) 2020-2026 Vittorio Romeo and Quake VR contributors

This program is free software; you can redistribute it and/or
modify it under the terms of the GNU General Public License
as published by the Free Software Foundation; either version 2
of the License, or (at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.

See the GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with this program; if not, write to the Free Software
Foundation, Inc., 59 Temple Place - Suite 330, Boston, MA  02111-1307, USA.
*/

// vr_profile.h -- the engine's (C) side of the Quake VR profiler (vr/vr_profile.cpp): named scopes
// timed on the CPU and, for the GPU variant, on the GPU (vr_profile.cpp says how). With vr_profile 0 each
// call only looks its name up. Scopes nest (a call tree); names must be string literals. The C++ side
// is vr_profile.hpp (QVR_PROFILE / QVR_GPU_PROFILE).

#ifndef QVR_VR_PROFILE_H
#define QVR_VR_PROFILE_H

#ifdef __cplusplus
extern "C"
{
#endif

    void VR_ProfileFrame(void);                // start of _Host_Frame: ends the last frame, begins this one
    void VR_ProfileFrameEnd(void);             // end of _Host_Frame: what follows (the frame rate cap's sleep) is idle
    void VR_ProfileBegin(const char* name);    // a CPU scope
    void VR_ProfileBeginGPU(const char* name); // a CPU and GPU scope (the main thread)
    void VR_ProfileEnd(void);                  // ends the innermost scope

    // r_openpass.c: a pass of the GPU's begins and ends, `eyes`: whose view it draws (bit 0 the left, 1 the right one;
    // 0: no eye's). VR_ProfileEyes: the same for the passes that follow and don't say (r_passes.c: a view's effects
    // open passes of their own); returns what it was.
    struct qvk_cmd;
    void VR_ProfilePassBegin(struct qvk_cmd* c, const char* name, int stream, int eyes);
    void VR_ProfilePassEnd(struct qvk_cmd* c);
    void VR_ProfilePassesAbort(void);
    int  VR_ProfileEyes(int eyes);
    // GPU work outside passes (dispatches, copies, mips) recorded into `c` between the two, with a name of its own
    // beside the passes'. On a tiler nothing is timed there.
    void VR_ProfileWorkBegin(struct qvk_cmd* c, const char* name);
    void VR_ProfileWorkEnd(struct qvk_cmd* c);

    extern int vr_glpass_trace; // vr_gl_passes: this frame's passes and alias batches are being noted
    void       VR_GPUPassNote(struct qvk_cmd* c, const char* name, int stream); // r_openpass.c, while vr_glpass_trace
    void       VR_GPUPassNoteEnd(struct qvk_cmd* c);
    void       VR_AliasBatch(
        const char* model,
        int         instances,
        int         draws0,
        int         depth,
        int         ent,
        int         skin,
        int         form,
        int         needs,
        int         tris,
        int         lrz,
        int brk); // R_FlushAliasInstances, while vr_glpass_trace (brk: why it was drawn, r_alias.c ALIASBREAK_*; form:
                  // 0 depth only, 1 full, 2 opaque, 3 plain; needs: VR_AliasPlainNeeds; tris: an instance's; lrz:
                  // VR_LRZ_* states that bear on a tiler's LRZ)
    enum
    {
        VR_LRZ_BLENDZ   = 1,
        VR_LRZ_CLAMP    = 2,
        VR_LRZ_PREPASS  = 4,
        VR_LRZ_DISCARD  = 8,
        VR_LRZ_TWOSIDED = 16
    }; // (qlrz2: blended depth writes, depth clamp, the depth pre-pass, a program that may discard, no culling)

    // Debug labels (vr_gl_markers, latched at each frame's start into vr_gl_markers_on): the core labels every pass
    // with its name; a GPU scope begun inside a pass is a label in it, named as its profile scope. These open one alone
    // (the main thread; balanced as scopes). VR_GPUZoneBegin/End: Tracy's zone (vr_tracy.h) and the label, one name.
    extern int vr_gl_markers_on;
    void       VR_GPUMarkerBegin(const char* name);
    void       VR_GPUMarkerEnd(void);
#define VR_GPUZoneBegin(name) (VR_TracyBegin(name, 1), VR_GPUMarkerBegin(name))
#define VR_GPUZoneEnd()       (VR_GPUMarkerEnd(), VR_TracyEnd())

    // Latched at each frame's start: whether the profiler collects this frame (vr_profile, the panel or the CSV
    // capture), and whether it also times every trace and builtin call (vr_profile_detail 2). The hot paths (each
    // QuakeC call, each trace) test these before calling in: with profiling off they cost a load and a branch.
    extern int vr_profile_on;
    extern int vr_profile_fine;
    extern int vr_profile_render; // vr_profile_detail 3: each model's render steps timed apart too (r_alias.c; dearer);
                                  // 4 (2 here): and each batch's flush steps
    extern int vr_profile_inqc;   // inside a timed PR_ExecuteProgram (only the outermost call is a "quakec" scope)

    // Counts, added to always (a plain increment), taken and cleared at each frame's start (vr_profile_report).
    typedef struct
    {
        int traces;     // SV_Move calls
        int hullchecks; // hull traces (SV_ClipMoveToEntity, the VR code's own traces against the world)
        int drawcalls;  // draw calls (qvk_draw, one per multi-draw)
        int aliasdrawn; // alias models drawn: instances, in every view (the shadow maps draw theirs apart, uncounted)
        int aliastris; // their triangles, every view and pass (rs_aliaspolys counts only under r_speeds, never cleared else)
        int worldleaves; // world leaves in each view's PVS, summed (the GPU culls the world's surfaces: no CPU polygon count)
    } vr_profcounts_t;
    extern vr_profcounts_t vr_profcounts;

    // The perf recorder (vr/vr_perfrec.hpp, vr_perf_record): the events of a frame that may make it a hitch, each with
    // its time (ms) and a name (copied; may be NULL). VR_PerfRecording(): latched at each frame's end; the call sites
    // test it before timing anything, so with the recorder off an event costs a load and a branch.
    enum
    {
        VR_PERF_SHADER,    // a program compiled and linked (no binary in the program cache)
        VR_PERF_SHADERBIN, // a program made from its binary (the program cache)
        VR_PERF_TEXTURE,   // a texture processed and uploaded
        VR_PERF_MODEL,     // a model loaded
        VR_PERF_LIGHTMAP,  // a runtime brush's lightmap uploaded
        VR_PERF_SOUND,     // a sound loaded
        VR_PERF_MAP,       // a map's load (its command)
        VR_PERF_SAVE,      // a save written
        VR_PERF_DECAL,     // decal bakes (the permanent layer's, its atlas grown)
        VR_PERF_NAV,       // a navmesh job landing (and the wait for it)
        VR_PERF_QC,        // the QuakeC (the outermost calls, summed)
        VR_PERF_PHYS,      // the Box3D steps
        VR_PERF_WORK,      // other timed work (VR_TimeAdd's kinds)
        VR_PERF_MARK,      // vr_perf_mark <label>: a script's or a tester's mark (an A/B's parts)
        VR_PERF_KINDS
    };
    int  VR_PerfRecording(void);
    void VR_PerfEvent(int kind, double ms, const char* name);

#ifdef __cplusplus
}
#endif

#endif // QVR_VR_PROFILE_H
