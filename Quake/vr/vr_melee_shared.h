// vr_melee_shared.h -- the engine's copy of the melee constants (vr_builtins.cpp's melee builtins). The game code
// (Quake/game/vr_melee.cpp) has the same values as plain numbers: change both.

#ifndef VR_MELEE_SHARED_H
#define VR_MELEE_SHARED_H

// The poses a hand's blow looks back through (VR_Melee_Track): a ring of this many in QC's .mh_hfar[], .mh_hgrip[],
// .mh_hwrist[] and .mh_hdt[]. The engine checks the progs' arrays are this long when they load (vr_progs.cpp).
#define VR_MELEE_HISTORY 24

#define VR_MELEE_RUN_TIME    0.3 // s looked back at most for how far a blow came (meleerun; VR_MELEE_RUN)
#define VR_MELEE_WIGGLE_BACK 0.6 // a weapon whose grip went the other way at this share of its speed now or more,
#define VR_MELEE_WIGGLE_TIME \
    0.25 // within this long (s), is wiggled, not swung (the author's axe wiggled at the dummy 0.75
         // and more, within 0.08-0.2 s; his cuts, stabs, pommel and gun strikes 0.46 at most). Not
         // a fist's: a punch pulled back and thrown again is a blow (his punches 0.41 at most)
#define VR_MELEE_WRIST_TIME \
    0.12 // s over which vr_melee_wrist_speed averages the wrist's travel (a wiggle's half-period)

// The poses' time the client sends with each move (VrMove::poseClock -> .vr_posetime) wraps every this many seconds (a
// float keeps its tenth of a millisecond).
#define VR_POSE_CLOCK_WRAP 1024

#endif
