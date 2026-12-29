/* pr_bicore.h -- QVR (qcidiom8): the value cores of the hottest builtins (pr_cmds.c's PFC_*): each PF_* reads its
   OFS_PARM* into its core and writes the result to OFS_RETURN; the game's bi:: wrappers (Quake/game/game_bicore.h)
   call the cores directly. Entities are the VM's edict offsets (EDICT_TO_PROG), strings string_t, vectors 3 floats
   (copied before use: the caller's may be the entity's own fields). */
#ifndef QVR_PR_BICORE_H
#define QVR_PR_BICORE_H

#ifdef __cplusplus
extern "C"
{
#endif

    void  PFC_makevectors(const float* angles); /* v_forward, v_right, v_up */
    void  PFC_setorigin(int ent, const float* org);
    void  PFC_setsize(int ent, const float* minvec, const float* maxvec);
    float PFC_vectoyaw(const float* v);
    void  PFC_vectoangles(const float* v, float* out);
    void  PFC_traceline(const float* v1, const float* v2, float nomonsters, int ent); /* the trace_* globals */
    int   PFC_checkclient(void);
    /* findradius (vr/vr_findradius.cpp): what a search found is a list of its own, on a stack of the lists being read,
       never linked through .chain. Only Quake/game/vr_radiuslist.h's RadiusList calls these. A search returns its
       list's start and ends at VR_FoundList_End; read from the end down it is findradius's order (the last edict
       first). */
    int  VR_FoundList_Near(const float* org, float rad);
    int  VR_FoundList_Moving(const float* org, float rad, float minSpeed); /* only what flies, at minSpeed or more */
    int  VR_FoundList_PortalCone(const float* org, float range, const float* aim, float minCos); /* the force grab's */
    int  VR_FoundList_End(void);
    int  VR_FoundList_At(int i);
    void VR_FoundList_Drop(int begin);
    void VR_FoundList_Share(int by); /* SharedChain: while over 0 every search links .chain too, as QuakeC's did */
    int  VR_FindRadius_AnyMoving(const float* org, float rad, float minSpeed); /* VR_FoundList_Moving finds something */
    int  PFC_spawn(void);
    void PFC_remove(int ent);
    int  PFC_find(int start, int field, int match);
    float PFC_pointcontents(const float* p);
    int   PFC_nextent(int start);
    /* qcidiom9: the movement builtins (self is the mover, as the builtin read it) */
    float PFC_walkmove(float yaw, float dist);
    /* 0 blocked, 1 continue, 2 stopped by touch or drop. */
    int   PFC_navstep(float yaw, float dist, float dropPush);
    float PFC_droptofloor(void);
    float PFC_checkbottom(int ent);
    void  PFC_changeyaw(void);
    void  PFC_movetogoal(float dist); /* (OFS_RETURN set to 0 off the ground, else left: the builtin's value) */
    /* qcidiom11: setmodel, cvar_set, ftos/vtos (a tempstring's string_t, as the builtin returned it) in pr_cmds.c;
       the VR builtins tracebox (the trace_* globals), makeforward (v_forward), isragdoll in vr/vr_builtins.cpp */
    void PFC_setmodel(int ent, int model);
    void PFC_cvar_set(int var, int val);
    void PFC_tune_set(int name, int val); /* a tuning constant (cvar_set never reaches one; a release: nothing) */
    int  PFC_ftos(float v);
    int  PFC_vtos(const float* v);
    void PFC_tracebox(const float* v1, const float* mins, const float* maxs, const float* v2, float nomonsters, int ent);
    void  PFC_makeforward(const float* angles);
    float PFC_isragdoll(int ent);
/* qcidiom13: the typed prints (game_bicore.h's game::dprint / bprint): n texts joined as PF_VarString joins a builtin's
   arguments (localized, placeholders), printed as the builtin did; ftos's / vtos's text into a PFC_TEXT_LENGTH buffer */
#define PFC_TEXT_LENGTH 1024
    void PFC_dprint(const char* const* texts, int n);
    void PFC_bprint(const char* const* texts, int n);
    void PFC_ftostext(float v, char* out);
    void PFC_vtostext(const float* v, char* out);

#ifdef __cplusplus
}
#endif

#endif
