#pragma once
// vr_svtickprof.h -- the server tick's profiler (vr_svtickprof.cpp; Debug > Profiling and Memory, "Server Tick
// Profile"): while on, each instrumented part of the server frame (the engine's phases, its traces and links, the game
// code's entry functions and builtins) adds its calls, its own time and its inclusive time. Off (the default), each
// site is one load and a branch.

#ifdef __cplusplus
extern "C"
{
#endif

    enum
    {
        SVP_TICK, // Host_ServerFrame's own time (the root)
        SVP_FRAMEBEGIN,
        SVP_RUNCLIENTS,
        SVP_CLIENT,  // SV_Physics_Client (the player's physics and pre/post think)
        SVP_PHYSICS, // SV_Physics's loop (its own time)
        SVP_PHYS_VR, // VR_PhysicsEntityBegin/End
        SVP_PHYS_PUSH,
        SVP_PHYS_STEP,
        SVP_PHYS_TOSS,
        SVP_PHYS_OTHER, // none, noclip
        SVP_MONHEALTH,
        SVP_FOOTSTEPS,
        SVP_PHYSFRAMEEND, // VR_PhysicsFrameEnd (Box3D's step, ragdolls, props)
        SVP_FRAMEEND,     // VR_ServerFrameEnd
        SVP_SEND,
        SVP_TRACE,      // SV_Move (every hull trace, the portals' too)
        SVP_LINK,       // SV_LinkEdict (its own time)
        SVP_TOUCHLINKS, // SV_TouchLinks (the triggers' search; their touches are the game's)
        SVP_BI_TRACELINE,
        SVP_BI_TRACEBOX,
        SVP_BI_FINDRADIUS,
        SVP_BI_WALKMOVE,
        SVP_BI_MOVETOGOAL,
        SVP_BI_DROPTOFLOOR,
        SVP_BI_CHECKBOTTOM,
        SVP_BI_POINTCONTENTS,
        SVP_BI_SETORIGIN,
        SVP_BI_SETMODEL,
        SVP_BI_FIND,
        SVP_BI_SPAWN,
        SVP_BI_REMOVE,
        SVP_COUNT // then the server progs' functions and builtins by number
    };

    extern int vr_svprof_on;                     // the profiler runs (vr_svtickprof start)
    void       VR_SvProfPush(int slot);          // a part begins (nested parts' time is taken off its own)
    void       VR_SvProfPushFn(int fnum);        // a server progs function or builtin begins
    void       VR_SvProfPop(void);               // the innermost part ends
    int        VR_SvProfNamed(const char* name); // a named part's slot (a string literal; -1: none left)
    void       VR_SvProfRegister(void);          // vr_svtickprof

#ifdef __cplusplus
}

// a C++ scope's part (only when the profiler was on as it began)
struct SvProfScope
{
    bool on;
    explicit SvProfScope(int slot) : on(vr_svprof_on != 0)
    {
        if (on)
            VR_SvProfPush(slot);
    }
    ~SvProfScope()
    {
        if (on)
            VR_SvProfPop();
    }
    SvProfScope(const SvProfScope&)            = delete;
    SvProfScope& operator=(const SvProfScope&) = delete;
};

// a named C++ scope's part (a string literal; the game code's own pieces, while finding a cost)
struct SvProfNamedScope
{
    bool on;
    explicit SvProfNamedScope(const char* name) : on(vr_svprof_on != 0)
    {
        if (on)
            VR_SvProfPush(VR_SvProfNamed(name));
    }
    ~SvProfNamedScope()
    {
        if (on)
            VR_SvProfPop();
    }
    SvProfNamedScope(const SvProfNamedScope&)            = delete;
    SvProfNamedScope& operator=(const SvProfNamedScope&) = delete;
};
#endif

// C: the part around a statement (its value discarded)
#define SVPROF(slot, call)       \
    do                           \
    {                            \
        if (vr_svprof_on)        \
        {                        \
            VR_SvProfPush(slot); \
            call;                \
            VR_SvProfPop();      \
        }                        \
        else                     \
        {                        \
            call;                \
        }                        \
    } while (0)
