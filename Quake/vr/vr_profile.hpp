// vr_profile.hpp -- a small scope profiler (docs/vr-port/BENCHMARKS.md, "Profiling in the game").
//
// vr_profile 1 times the named scopes of every frame, on the CPU (steady_clock) and, for GPU
// scopes, on the GPU (OpenGL timestamp queries, read back a few frames later so the CPU never
// waits for them). Scopes nest: the report is a call tree (the eyes' scopes apart), with each
// scope's average and worst per-frame time over the interval, written every vr_profile_interval
// seconds (or on vr_profile_dump) to <gamedir>/profile/profile_<map>_<date>_<time>.csv, with a
// summary in the console. The time is also sorted into the game's systems (vr_profile_systems.hpp: vr_profile_report,
// the panel vr_profile_overlay, a CSV row a second with vr_profile_csv, the hitch log); vr_profile 2 shows the panel
// over the wrist gadget.
// With vr_profile 0 a scope costs a lookup of its name: a few of them (the phases below) are always
// timed, cheaply, for vr_memstats_log.

#pragma once

#include "vr_profile.h"
#include "vr_frame_history.hpp"

namespace qvr::profile
{

void initView();

void begin(const char* name, bool gpu);
void end();

// The main thread's scopes begun and not yet ended, whatever vr_profile is.
[[nodiscard]] int openScopes();
// VR_OnHostError (vr_hosterror.cpp): the main thread's scopes the error jumped out of ended now, their times to the
// error (the next frame's start would have ended them, timed to it); QuakeC's "quakec" scope too. Returns how many.
int onHostError();

void init(); // commands (VR_ServerInit)
struct PanelAnchor
{
    float    yaw{};
    bool     placed{};
    unsigned generation{};
};
void overlay(PanelAnchor& anchor); // the systems' panel (vr_profile_overlay, vr_profile 2), queued as text (after text3d::clear)

// ---- Always on, whatever vr_profile is (vr_memstats_log, vr_memstats) ----
// The scopes of these names add up their CPU time every frame (the same name summed, both eyes'
// scopes too), and those marked GPU in vr_profile.cpp their GPU time too, through one timestamp
// query at each end, read back a few frames later (never waited for: a frame not ready by then is
// dropped). About 30 queries and 150 clock reads a frame.
enum Phase
{
    XrWait,      // VR_BeginFrame's backend->beginFrame: xrWaitFrame, xrBeginFrame, the tracking
    XrWaitFrame, // xrWaitFrame alone (OpenXR)
    Commands,
    Server,       // Host_ServerFrame
    Physics,      // SV_Physics
    ClientRead,   // CL_ReadFromServer
    ViewEntities, // our view entities (hands, weapons, body)
    Screen,       // SCR_UpdateScreen: both eyes and the runtime's calls in between
    EyeL,
    EyeR,
    XrAcquire, // xrAcquire/WaitSwapchainImage
    XrRelease,
    XrSubmit,     // xrEndFrame
    Swap,         // the window's buffer swap
    RunParticles, // CL_RunParticles
    Sound,
    Rigid, // rigid bodies (gibs, thrown things)
    ShadowMaps,
    WorldBrush,
    Alias,
    Particles, // Ironwail's particle pass (Quake VR's particles are drawn in it)
    VrParticles,
    SceneEffects, // "vr scene effects": the scene's translucent effects drawn with Quake VR's particles (the sun volume)
    Decals,
    // GPU passes (the GPU benchmark's breakdown, BENCHMARKS.md; nested ones are inside others: translucent holds the
    // translucent water, alias and particles; spectator its own world, alias...; the eyes' scenes all the rest)
    Sky,
    Water,
    Translucent,
    Lights, // the light clustering (R_PushDlights)
    ViewModel,
    HeatHaze,
    BlobShadows,
    EnvCube,
    Bloom,
    PostProcess, // GL_PostProcess (tone curve, grade, gamma; resolve/warp)
    Upscale,     // the resample into the eye's image (vr_upscale)
    Ui,
    HiddenArea,
    Mirror,
    Spectator,  // the window's spectator camera (vr_window_view 2): its whole scene
    WindowView, // its image drawn to the window
    View3D,     // SCR_UpdateScreen's 3D refresh ("3D"): both eyes and the mirror in VR, the one view in flat mode
    // The particles' and the gore's CPU work a frame (particlecost: vr_bench's per-frame series of each, its p99)
    ParticleSim,   // "particle sim": the step, the drops' rises, the dead taken out
    ParticleLight, // "particle light": the lightmap's and the dynamic lights' light
    ParticleVerts, // "particle verts": the GPU's records
    ParticleLying, // "particle lying": the rings and foam on the waves (each view's)
    Drips,         // "drips": water off the wet, blood off the wounded (vr_drips.cpp)
    Bloodstreams,  // "bloodstreams": blood pouring from wounds (vr_bloodstream.cpp)
    PhaseCount
};

// On the Quest the submit step's GPU time counts from the last eye's end (vr_profile.cpp): with plain eye images (fixed
// foveation off) its tiled driver does the right eye's work after that eye's own scope, which reads 0: inside the
// submit step in a frame with every phase timed, before its first stamp in a frame with the eyes' alone (quest90).
#if defined(__ANDROID__)
inline constexpr bool submitFromEyes = true;
#else
inline constexpr bool submitFromEyes = false;
#endif

// The phases whose GPU time is the eyes' own work (dynamic resolution's measure, the GPU ms shown). On the Quest the
// submit step's too (submitFromEyes); with foveated images it reads about 0.01 ms. Either way the three add up to the
// GPU's whole span. On a PC the submit step may hold the runtime's work, not ours: left out.
[[nodiscard]] constexpr bool eyesPhase(int phase)
{
    return phase == EyeL || phase == EyeR || (submitFromEyes && phase == XrSubmit);
}

// A frame's (or a sum's) GPU ms a phase -> the eyes'.
[[nodiscard]] constexpr double eyesGpuMs(const double (&ms)[PhaseCount])
{
    double sum = 0.0;
    for (int i = 0; i < PhaseCount; i++)
    {
        sum += eyesPhase(i) ? ms[i] : 0.0;
    }
    return sum;
}

[[nodiscard]] const char* phaseName(Phase phase);
[[nodiscard]] bool        phaseGpu(Phase phase);

// The settings a capture's header records (the profile's CSV, vr_bench's JSON): what changes the frame's cost.
inline constexpr const char* settingCvars[] =
    {"vr_graphics_preset",
     "vid_fsaa",
     "vr_flat_render_scale",
     "vr_flat_upscale",
     "vr_render_scale",
     "vr_visibility_mask",
     "r_oit",
     "vr_mirror",
     "host_maxfps",
     "vid_vsync",
     "vr_shadow_dlights",
     "vr_shadow_dlight_size",
     "vr_shadow_precision",
     "vr_shadow_muzzleflash",
     "vr_shadow_maplights",
     "vr_shadow_maplight_size",
     "vr_shadow_self",
     "vr_pbr",
     "vr_pbr_strength",
     "vr_parallax",
     "vr_parallax_models",
     "vr_parallax_distance",
     "vr_parallax_grazing",
     "vr_parallax_depth_write",
     "vr_shadow_filter",
     "vr_shadow_atlas",
     "vr_shadow_distance",
     "vr_dlight_models",
     "vr_specular",
     "vr_normalmaps",
     "vr_bloom",
     "vr_bloom_radius",
     "vr_particles",
     "vr_particle_mult",
     "r_particles",
     "vr_decals",
     "vr_decal_max",
     "vr_blob_shadows",
     "vr_texture_smooth",
     "gl_texturemode",
     "gl_texture_anisotropy",
     "vr_body_mode",
     "vr_body_blood",
     "vr_gib_blood",
     "r_dynamic",
     "r_softemu",
     "r_waterwarp",
     "r_lerpmodels",
     "vr_flashlight",
     "vr_retro",
     "vr_retrolight",
     "vr_particle_retro_halfres",
     "vr_particle_halfres",
     "vr_particle_light",
     "vr_teleporters",
     "vr_portals",
     "vr_window_view",
     "vr_enabled",
     "vr_mock_eye_size",
     "vr_mock_eye_height",
     "vr_mock_refresh",
     "vr_mock_hidden_area",
     "vr_dynres",
     "vr_foveated",
     "vr_spectator_scale",
     "vr_spectator_rate",
     "vr_mock_fast",
     "vr_fixed_frames",
     "vr_fixed_frames_rate",
     "vr_fixed_frames_jitter",
     "host_fixedtick",
     "vr_box3d_threads",
     "vr_timescale"};

// Sums since the last take().
struct PhaseSums
{
    int    frames{0}; // summed (hitches, frames over 250 ms, left out)
    int    hitches{0};
    int    slowFrames{0}; // longer than 1.25 of the runtime's display periods: a refresh missed
    double periodMs{0.0}; // a frame's start to the next's
    double periodMaxMs{0.0};
    double hostMs{0.0}; // _Host_Frame's CPU time (to VR_ProfileFrameEnd)
    double cpuMs[PhaseCount]{};
    int    gpuFrames{0};  // frames whose GPU times were read back
    int    gpuDropped{0}; // and those not ready in time
    int gpuFramesAll{0}; // of the read ones, those with every phase timed (the others: the eyes' alone; vr_profile.cpp)
    double gpuMs[PhaseCount]{};
    double displayPeriodMs{0.0}; // the runtime's, last told (0: not known, the mock)
};

[[nodiscard]] PhaseSums takePhases();

class Scope
{
public:
    Scope(const char* name, bool gpu)
    {
        begin(name, gpu);
    }

    ~Scope()
    {
        end();
    }

    Scope(const Scope&)            = delete;
    Scope& operator=(const Scope&) = delete;
};

} // namespace qvr::profile

#define QVR_PROFILE_JOIN2(a, b) a##b
#define QVR_PROFILE_JOIN(a, b)  QVR_PROFILE_JOIN2(a, b)

// Times the rest of the enclosing block (name: a string literal): on the CPU, or on both.
#define QVR_PROFILE(name)                                                   \
    const ::qvr::profile::Scope QVR_PROFILE_JOIN(qvrProfileScope, __LINE__) \
    {                                                                       \
        name, false                                                         \
    }
#define QVR_GPU_PROFILE(name)                                               \
    const ::qvr::profile::Scope QVR_PROFILE_JOIN(qvrProfileScope, __LINE__) \
    {                                                                       \
        name, true                                                          \
    }
