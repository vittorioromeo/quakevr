// vr_engine_server.hpp -- engine symbols of the server: physics, the world, the progs (sv_phys.c, sv_user.c, world.c,
// pr_edict.c) that no engine header declares (vr_engine.hpp's list, split so that a VR file includes only the part it uses; docs/vr-port/PORTING.md).

#pragma once

#if defined(QVR_CLIENT_TU) || defined(QVR_SHARED_TU)
    #error "Server engine functions are unavailable in client code"
#endif

#include "q_types.h"
#include "cvar_type.h"
#include "q_defs.h"
#include "cvar.h"
#include "pr_comp.h"
#include "progs.h"
#include "world.h"
#include "gl_model.h"

extern "C"
{
    extern cvar_t sv_gravity;                                  // sv_phys.c
    extern cvar_t sv_maxvelocity;                              // sv_phys.c
    extern cvar_t sv_friction, sv_stopspeed, sv_nostep;        // sv_phys.c (vr_predict.cpp: the walk's rules)
    extern cvar_t sv_edgefriction, sv_accelerate, sv_maxspeed; // sv_user.c
    int           ED_FindFieldOffset(const char* name);        // pr_edict.c
    dfunction_t*  VR_ED_FindFunction(const char* fn_name);     // pr_edict.c (vr_ad.cpp)
    trace_t       SV_ClipMoveToEntity(edict_t* ent, vec3_t start, vec3_t mins, vec3_t maxs, vec3_t end); // world.c
    qboolean      SV_RunThink(edict_t* ent);                                                             // sv_phys.c
    int           SV_FlyMove(edict_t* ent, float time, trace_t* steptrace);
    void          SV_CheckStuck(edict_t* ent);
    qboolean      SV_CheckWater(edict_t* ent);
    void          SV_WalkMove(edict_t* ent);
    void          SV_CheckVelocity(edict_t* ent);
    void          SV_CheckWaterTransition(edict_t* ent);
    void          SV_Impact(edict_t* e1, edict_t* e2);
    int           NUM_FOR_EDICT_CHECKED(const edict_t* e); // pr_edict.c: -1 instead of a Host_Error
    void          SV_AreaEdicts(const float* mins,
                                const float* maxs,
                                edict_t**    list,
                                int*         listcount,
                                int          listspace); // world.c: the linked edicts whose boxes touch mins..maxs
    void SV_AreaEdictsUnordered(const float* mins, const float* maxs, edict_t** list, int* listcount, int listspace); // world.c: the same, in no order
    void SV_AreaRadiusCandidates(const float* mins, const float* maxs, edict_t** list, int* listcount, int listspace); // world.c: the same by the boxes as linked (findradius)
}
