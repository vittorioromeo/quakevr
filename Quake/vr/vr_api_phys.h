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

// vr_api_phys.h -- vr_api.h's phys hooks (includes12: vr_api.h by area; a file includes the areas it
// calls): server physics, hulls, body contacts, hit models.

#ifndef QVR_VR_API_PHYS_H
#define QVR_VR_API_PHYS_H

#include "vr_api_types.h"

#ifdef __cplusplus
extern "C"
{
#endif

    // Server physics (sv_phys.c, sv_user.c, world.c).
    int VR_RunThink2(struct edict_s* ent); // start of SV_RunThink: 0 if the entity was freed
    int VR_ThinkSpreadDefer(struct edict_s* ent); // SV_RunThink, its think due: 1 to leave it for the next frame (vr_think_spread)
    void VR_ThinkSpreadRan(struct edict_s* ent); // SV_RunThink, after the think (vr_think_spread_stats)
    void VR_ThinkSpreadStats(void);              // vr_think_spread_stats [reset]
    void VR_ClientPreMove(struct edict_s* ent);  // SV_Physics_Client: hand and weapon touches
    void VR_FoeGrabPreThink(
        struct edict_s* ent); // SV_Physics_Client, after VR_ClimbPreThink: holds on enemies taken and let go (vr_foegrab.cpp)
    void VR_ClimbPreThink(
        struct edict_s* ent); // SV_Physics_Client, before PlayerPreThink: ledge holds taken and let go (vr_climb.cpp)
    int VR_PortalLerpFrom(const float older[3],
                          const float newer[3],
                          float       from[3],
                          float*      yaw); // CL_RelinkEntities: 1 when
                                       // the older place carried through a teleporter (from; the gate's yaw) lands by the newer
    int VR_ClientSpecialMove(
        struct edict_s* ent); // SV_Physics_Client, before the move: 1 teleported, hung or mantled instead (to the post-think), -1 freed
    int VR_ClimbHangsFrom(struct edict_s* check, struct edict_s* pusher); // SV_PushMove: nonzero for a player hanging
                                                                          // from (or mantling onto) the pusher: it rides it
    int VR_ClimbCarryBlocked(struct edict_s* check,
                             struct edict_s* pusher,
                             const float*    from,
                             const float*    move); // SV_PushMove: its ride stopped short: nonzero blocks the pusher
                                                    // (vr_climb_mover_crush), else it lets go
    void VR_ClimbCarried(struct edict_s* pusher, const float* move); // SV_PushMove, moved: the holds on it moved with it
    void VR_ClientRoomscaleMove(struct edict_s* ent);                // SV_Physics_Client, after the move
    void VR_MonsterOffHead(struct edict_s* ent); // SV_Physics_Step: a falling monster held up by somebody's head slides off
    void VR_UnstickMonster(struct edict_s* ent); // SV_Physics_Step: a monster inside the map, not moving, for a while:
                                                 // to the nearest free spot (vr_unstick_monsters; vr_unstick.cpp)
    int VR_Unstick(struct edict_s* ent); // SV_CheckStuck, found in solid: nonzero if moved to the nearest free spot (vr_unstick; vr_unstick.cpp)
    // Separate a walking player's velocity from a repeated (or nearly parallel) contact in either slide solver.
    void VR_NudgeWalkPlane(float* velocity, const float* normal, const float* previous);
    void VR_WalkMoveDebug(
        struct edict_s* ent,
        const char*     what,
        const trace_t* trace); // SV_WalkMove, SV_FlyMove: the first player's move printed (vr_debug_walkmove; vr_unstick.cpp)
    void   VR_BeforePlayerPostThink(struct edict_s* ent);       // SV_Physics_Client, before PlayerPostThink
    float* VR_MoveAngles(struct edict_s* ent, float* fallback); // angles steering walk/swim moves
    int VR_NoclipAngles(struct edict_s* ent,
                        float* out); // SV_NoclipMove: a headset's: the head's yaw, level (vr_cheats.cpp); 0: Quake's .v_angle
    float VR_WaterStickScale(struct edict_s* ent,
                             int swimming); // SV_ClientThink, before SV_WaterMove / SV_AirMove: the stick's speed in water
    float VR_CarryMoveScale(struct edict_s* ent); // solid held props: mass/bulk stick locomotion fraction
    float VR_CrouchSpeedMax(struct edict_s* ent, float maxspeed); // SV_AirMove: crouched, slower (vr_crouch_speed; vr_hull.cpp)
    float VR_CrouchStickScale(struct edict_s* ent); // SV_AirMove, after it: a headset's real crouch, the stick's multiplier
    int VR_SlideStepUp(struct edict_s* ent); // SV_WalkMove: nonzero while a slide is on the ground (flatscreen or
                                             // vr_slide; vr_slide.cpp): a step it meets is climbed on every move
                                             // (Quake's "don't stair up while jumping" took FL_ONGROUND, off every
                                             // other move at a slide's speed, and the step's face stopped the slide)
    int VR_SlideMove(struct edict_s* ent,
                     int             onground,
                     const float*    wishdir,
                     float           wishspeed,
                     float* velocity); // SV_AirMove: a slide (vr_flat_slide flatscreen, vr_slide a headset; vr_slide.cpp):
                                       // nonzero when it moved him on the ground this frame (no friction, no walk)
    int VR_LeanHitBoxes(
        struct edict_s* touch,
        float (*boxes)[6]); // SV_MoveRun: a flat-screen player's leant upper body (vr_flat_lean_hit; vr_flatmove.cpp),
                            // world boxes (mins, maxs) out of his own box; their count (0: none)
    float VR_FlatCrouchSwim(
        void); // CL_BaseMove: flat play's crouch keys held in water swim down too (vr_flat_crouch_swim; vr_flatplay.cpp): 1, else 0
    int VR_FlatKeyOwned(int key); // Key_Event: a key flatscreen play reads itself (vr_flatmove.cpp): its bind does not run while the mode runs
// The flat keys (vr_flat_key_*; vr_flatmove.cpp), Key Setup's "Quake VR (flat screen)" group (menu.c): index i
// in the menu's order, each with VR_FLATKEY_SLOTS keys (slot 0, 1). Get: a slot's key (-1 none); Set: a slot's key, -1
// clears it (the slots stay packed); For: the flat key on `key` other than `skip` (-1 none).
#define VR_FLATKEY_SLOTS \
    2 // (the keyboard's: flatplay::keySlots less the gamepad's button, which these leave as it is; padflat)
    int         VR_FlatKeyCount(void);
    const char* VR_FlatKeyLabel(int i);
    const char* VR_FlatKeyCvarName(int i);
    int         VR_FlatKeyGet(int i, int slot);
    void        VR_FlatKeySet(int i, int slot, int key);
    int         VR_FlatKeyFor(int key, int skip);
    void        VR_FlatKeysReset(void);                 // every flat key back to its default
    int VR_FlatStickCursor(float x, float y, float dt); // IN_JoyMove: 1 the right stick is flatscreen play's open holster
                                                        // menu's or weapon wheel's cursor (padflat): the view does not turn
    int VR_MenuPadStick(float x, float y, float dt); // IN_Commands in a menu: 1 the left stick moved the menu's gamepad
                                                     // cursor (vr_pad_cursor; vr_menuui.cpp): no emulated arrow keys
    int VR_MenuPadKey(int key,
                      int down); // IN_JoyKeyEvent: the key a gamepad button sends (in a menu A: the left mouse button
                                 // while the cursor shows, its release too; -1 none); the d-pad hides the cursor
    void VR_MenuPadHide(void);   // the mouse moved or a key was pressed in a menu: the gamepad cursor hidden
    void M_Menu_Keys_At(const char* row);    // menu.c: Key Setup with the cursor on a row (a command, a name, a
                                             // vr_flat_key_* cvar): the VR menu's Flat Keys button
    int VR_FlatToolgunMouse(int dx, int dy); // IN_MouseMotion: 1 the mouse is flatscreen play's toolgun's (its panel's
                                             // cursor, its adjust key held; vr_flatplay.cpp): the view does not turn
    int VR_FlatToolgunEscape(void); // Key_Event's Esc in the game: 1 it closed flatscreen play's toolgun panel (no menu)
    void VR_FlatMoveScale(float* forwardmove,
                          float* sidemove); // CL_BaseMove: leaning, the move keys slower (vr_flat_lean_speed; vr_flatmove.cpp)
    float VR_FlatBobScale(void); // V_CalcRefdef: Quake's view bob times this (sliding: vr_flat_slide_bob of it; vr_flatplay.cpp)
    void VR_FlatViewLean(float* vieworg, float* viewangles); // V_CalcRefdef, after VR_FlatViewDrop: the lean's eye
                                                             // moved sideways and the view rolled (vr_flatmove.cpp)
    void VR_FlatThirdPersonView(float* vieworg,
                                float* viewangles,
                                float bob); // V_CalcRefdef, after VR_FlatViewLean: the over-the-shoulder camera (vr_flat_tp;
                                            // vr_flattp.cpp); the view untouched with it off and outside flatscreen play
    int VR_FlatLookTurn(float* right, float* down); // IN_MouseMove, IN_JoyMove, IN_GyroMove: the look's turn (degrees:
                                                    // right, down) along the screen as last seen rolled (vr_flat_lean_mouse;
                                                    // vr_flatmove.cpp); 0 left as it was (no roll, not the mode)
    float VR_StaminaSpeedScale(struct edict_s* ent); // SV_AirMove: tired, times the most walking speed (sv_maxspeed; vr_stamina_speed)
    float VR_HeavyMoveScale(struct edict_s* ent); // SV_AirMove: holding the hammer or the mace, times it (vr_admelee_heavy_speed)
    void VR_CloseQuartersMove(struct edict_s* ent, float* wishvel); // SV_AirMove, walking: near a live enemy, the move
                                                                    // straight at it slowed (vr_closequarters.cpp)
    void VR_AfterWaterMove(struct edict_s* ent,
                           float           forwardmove,
                           float           sidemove,
                           float           upmove); // after SV_WaterMove: swimming strokes (the stick steering them)
    void VR_AfterCrawlMove(
        struct edict_s* ent,
        float           forwardmove,
        float sidemove); // after SV_AirMove: lying down, the arms' crawl (vr_prone_crawl) and the stick's share of it
    // SV_FlyMove, SV_WalkMove (slopegrip): what a player's move met that Quake's walkable limit (normal 0.7) refuses,
    // if a carve made it (a blast's crater): VR_GRIP_STAND walkable all the same (vr_geomod_grip), VR_GRIP_STEP too
    // steep but climbed as a step is; VR_GRIP_NONE anything else (the map's own slopes, monsters, no hole on the map).
    enum
    {
        VR_GRIP_NONE  = 0,
        VR_GRIP_STEP  = 1,
        VR_GRIP_STAND = 2
    };
    int VR_CarvedGround(struct edict_s* ent, const trace_t* trace);
    // SV_WalkMove: a step up from `from` that came down on a hole's face too steep to stand on is kept (the ground he
    // can stand on is just ahead): he is on the ground there; and a move blocked by `met` that got nowhere in the air,
    // held between a hole's faces, may step up.
    int  VR_CarvedStepKept(struct edict_s* ent, const float* from, const trace_t* down);
    int  VR_CarvedWedged(struct edict_s* ent, const float* from, const float* vel, const trace_t* met);
    void VR_GroundPlaneMet(struct edict_s* ent,
                           const float* normal); // SV_FlyMove, SV_WalkMove: a player met walkable floor (vr_slope_walk)
    void VR_GroundGravity(struct edict_s* ent, const float* before); // SV_Physics_Client, gravity added: on a walkable
                                                                     // slope, only its part into the slope (vr_slope_walk)
    float VR_StepSize(float fallback);                                     // SV_WalkMove step height
    void  VR_OnWaterLevelChange(struct edict_s* ent, float oldwaterlevel); // end of SV_CheckWater
    int   VR_EntityContents(struct edict_s* ent);                          // ... SV_PointContents at its origin
    int   VR_AllowWaterSplash(struct edict_s* ent);                        // SV_CheckWaterTransition splash sounds
    int   VR_TouchLinks(struct edict_s* ent);                              // start of SV_TouchLinks: nonzero if handled
    int   VR_ExpandAbsBox(struct edict_s* ent); // SV_LinkEdict: nonzero if it set the abs box
    float VR_MissileExtent(float fallback);     // SV_Move MOVE_MISSILE box extent
    // Portal body traces clip the actual box to one halfspace; they do not skip entire brushes.
    int VR_PortalBodyMove(struct edict_s* ent,
                          const float*    start,
                          const float*    mins,
                          const float*    maxs,
                          const float*    end,
                          int             type,
                          trace_t*        trace);
    int VR_HullClipPortal(
        struct edict_s* ent,
        const float*    start,
        const float*    mins,
        const float*    maxs,
        const float*    end,
        const float*    plane,
        const float*    turned,
        const float*    touchmins, // the entity's box as met (NULL: its own), from its origin
        const float*    touchmaxs,
        trace_t*        trace);
    // A player narrower than hull 1 against BSP models (vr_hull_width; vr_hull.cpp, docs/vr-port/HULLS.md).
    int VR_HullMoveBox(struct edict_s* passedict, const float* mins, const float* maxs, float* boxmins, float* boxmaxs); // SV_Move: nonzero if its BSP clips use this box
    int VR_HullOverDropoff(
        struct edict_s* ent,
        const float*    origin,
        const float*    vel,
        float speed); // SV_UserFriction's ledge test: nonzero if the floor drops away ahead (vr_hull_edge_probe:
                      // from the narrow box's leading edge; a point in solid has floor)
    int VR_RocketMoveBox(struct edict_s* ent, const float* mins, const float* maxs, float* boxmins, float* boxmaxs);
    int VR_HullClipBSP(struct edict_s* ent,
                       const float*    start,
                       const float*    boxmins,
                       const float*    boxmaxs,
                       const float*    end,
                       trace_t*        trace,
                       int rocket); // SV_ClipMoveToEntity for SOLID_BSP: nonzero if it traced (else the hull)
    // geomoddraw: SV_ClipMoveToEntity for a crater group's entity (its pieces' boxes, not its merged hull): nonzero if
    // it traced
    int VR_HullClipGroup(struct edict_s* ent,
                         const float*    start,
                         const float*    mins,
                         const float*    maxs,
                         const float*    end,
                         trace_t*        trace);
    // The carved world (Path 3, vr_geomod.cpp): a world trace whose box reaches a promoted box meets the world's
    // brushes less the promoted ones (the promoted runtime brushes meet it as entities): nonzero if it traced
    // (SV_Move's world clip, its zero-length moves too); 0: the compiled hull, as ever. Main thread.
    int VR_GeomodClipWorld(const float* start, const float* mins, const float* maxs, const float* end, trace_t* trace, int rocket);
    // SV_PointContents inside a promoted box: nonzero with *contents set (solid within a promoted piece or what is left
    // of the world's own brushes there, else the leaf's own contents; empty in the crater). Main thread.
    int VR_GeomodPointContents(const float* p, int* contents);
    // geomodtraces: the client's line through the world (hull 0) where it reaches a carve: the carved world and its
    // pieces, as worldtrace::worldOnly (vr_trace.cpp; the host's own, a remote client's replica): nonzero if it traced,
    // 0 (trace untouched) off the main thread or reaching no carve: the compiled hull is right. chase.c's TraceLine.
    int VR_ClientCarvedLine(const float* start, const float* end, trace_t* trace);
    // geomodents: a static brush entity (func_wall, vr_geomod.hpp "Static brush entities") whose move reaches a
    // promoted box meets its brushes less the promoted ones: nonzero if it traced; 0 as compiled. Main thread.
    int VR_GeomodClipEntity(struct edict_s* ent,
                            const float*    start,
                            const float*    mins,
                            const float*    maxs,
                            const float*    end,
                            trace_t*        trace);
    int VR_HullEntBox(
        struct edict_s* passedict,
        const float*    mins,
        const float*    maxs,
        float*          boxmins,
        float* boxmaxs); // SV_Move: nonzero if the player's box meets other entities' boxes narrowed (vr_hull_ent_width)
    int VR_MonsterAvoidsField(struct edict_s* ent,
                              const float*    from,
                              const float*    to); // SV_movestep: a monster's step nearer a hurting field (QC
                                                   // .vr_monster_avoid; vr_hull.cpp): nonzero refuses it
    int VR_TurnsOnce(struct edict_s* ent); // ChangeYaw: an armed humanoid or an ogre turns once a think (vr_mgroups.cpp)
    int VR_MonsterShaftStep(struct edict_s* ent,
                            const float*    from,
                            const float* to); // SV_movestep: a monster's step into (or deeper into) a raised lift's shaft
                                              // with no reason there (vr_navshaft.cpp, vr_shaft): nonzero refuses it
    float VR_MonsterShaftOut(
        struct edict_s* ent); // SV_MoveToGoal: the yaw a monster on the ground walks out of a raised lift's shaft by
                              // (no reason there, or it blocked the lift), -1 none (vr_navshaft.cpp)
    int VR_HullFootprint(
        struct edict_s* ent,
        float*          absmins,
        float* absmaxs); // SV_CheckBottom: a monster's corners narrowed to its width (vr_mhull_ledges): nonzero if narrowed
    int VR_HullTouchBox(struct edict_s* touch,
                        struct edict_s* mover,
                        float*          boxmins,
                        float* boxmaxs); // a player's box, narrowed, as a body moving into it meets it: nonzero if narrowed
    float VR_HullTouchTop(struct edict_s* ent); // SV_TouchLinks: the top triggers meet (lying down: the lying box's; else absmax)
    float VR_HullWaistZ(struct edict_s* ent); // SV_CheckWater's middle point's height (lying down: the lying box's middle)
    int VR_HullHitBox(struct edict_s* touch,
                      float*          boxmins,
                      float*          boxmaxs,
                      int projectile); // ... and as a shot or missile meets it (vr_hull_hit_width; a bullet or missile,
                                       // `projectile`: to his head, vr_hull_hit_head): nonzero if changed
    // A player's body against monsters' (vr_bodycontact.cpp; archive/ROUND22.md, "Closer to enemies").
    int VR_BodyContactHull(
        struct edict_s* mover,
        struct edict_s* touch,
        const float*    mins,
        const float*    maxs,
        float*          hullmins,
        float* hullmaxs); // SV_ClipMoveToBoxEntityQVR, a body's move (its own box): nonzero if a player's and a monster's,
                          // the hull they meet with filled in (each box's level sides in by vr_body_monster_inset)
    int VR_BodyContactLetsOut(
        struct edict_s* mover,
        struct edict_s* touch,
        const float*    hullmins,
        const float*    hullmaxs,
        const float*    start,
        const float* end); // ... a move starting in that hull (start, end: from touch's origin): nonzero if it passes
                           // (the mover is in it already and the move never goes deeper)
    int VR_BodyContactPasses(struct edict_s* mover,
                             struct edict_s* touch,
                             const float*    mins,
                             const float* maxs); // SV_ClipToLinks, a body's move (its own box): nonzero if a player and
                                                 // an enemy his hand holds (vr_foegrab_step_in): they don't meet
    int VR_PlayersLetOut(struct edict_s* mover,
                         struct edict_s* touch,
                         int beyond); // SV_ClipToLinks, a body's move starting inside touch: nonzero if both are living
                                      // players in each other (beyond: the mover's half out of a gate it stands in)
                                      // (vr_spawnspread.cpp)
    // Precise hit detection (vr_hitmodel.cpp): monsters' models, not their boxes, for moves with MOVE_HITMODEL (world.h).
    float VR_HitModelTolerance(int type); // SV_Move: the tolerance of the move's class; -1: not precise (the option off)
    int VR_HitModelTarget(struct edict_s* ent); // SV_ClipToLinks: nonzero if its model is what is hit
    int VR_HitModelClip(struct edict_s* ent,
                        const float*    start,
                        const float*    mins,
                        const float*    maxs,
                        const float*    end,
                        int             type,
                        float           tolerance,
                        float           maxfraction,
                        trace_t*        trace);    // nonzero: hit (trace filled); zero: the move goes through its box
    int VR_HitModelMoveFlags(struct edict_s* ent); // SV_PushEntity: the flags a projectile's move adds
#define VR_SHOT_TARGET_REACH \
    16 // units: the most a shot target's cube reaches from its middle (.vr_shot_radius; SV_Move grows a shot's box by it)
    int VR_ShotTargetClip(
        struct edict_s* mover,
        struct edict_s* touch,
        const float*    start,
        const float*    mins,
        const float*    maxs,
        const float*    end,
        int             type,
        trace_t* trace); // SV_ClipToLinks: a shot or missile (type: SV_Move's, with its flags) against a grenade shots
                         // set off (.vr_shot_radius): -1 not one (Quake's rules), 0 passes it, 1 met (trace filled)
    int VR_PlayerShotClip(
        struct edict_s* touch,
        const float*    start,
        const float*    mins,
        const float*    maxs,
        const float*    end,
        int             hittype,
        float           hitmodel,
        int             hitgibs,
        trace_t* trace); // SV_ClipToLinks: a shot, missile or thrown thing against another player's body as drawn
                         // (vr_playerhit.cpp): -1 his box decides, 0 missed, 1 met (trace filled)
    int VR_ChainShotClip(
        const float*    start,
        const float*    mins,
        const float*    maxs,
        const float*    end,
        struct edict_s* pass,
        trace_t*        trace); // SV_Move (ropes8c): a gun's shot, a melee blow or a missile against the chains' links
                         // (vr_climbrope.cpp): 1 met before trace's fraction (trace filled, its ent the chain), 0 not
    int VR_PoleSolidLedge(
        struct edict_s* touch,
        struct edict_s* mover,
        const trace_t*  trace); // SV_ClipToLinks (ropes11): nonzero if player mover's move met pole box `touch` on a
                                // ledge of a steep pole's box staircase: passed (vr_climbrope.cpp solidLedge)
    int VR_PoleSolidPasses(struct edict_s* touch,
                           struct edict_s* mover); // SV_ClipToLinks (ropes8d): nonzero if player `mover` is let through
                                                   // pole box `touch` (a climber on it: vr_climbrope.cpp passSolids)

#ifdef __cplusplus
}
#endif

#endif // QVR_VR_API_PHYS_H
