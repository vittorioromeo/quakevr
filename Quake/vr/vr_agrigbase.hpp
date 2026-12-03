// vr_agrigbase.hpp -- the armed humanoids' base pose derived from their rigs (rigauto3; vr_agpose_rigbase 1, off by
// default; docs/vr-port/ROUND26.md "rigauto3").
//
// The procedural base pose (Quake/game/vr_armedgrunt_pose.cpp, its native mirror vr_builtins_agpose.inc) places each
// weapon from a kind's row constants (Quake/game/vr_armedmon.cpp VR_AM_Row): its shoulders, its arm's length, its rest
// grips (the long gun's, arced about the shoulder to the aim) and its fit (VR_AM_Fit: the grunt's stance places, scaled
// and shifted per axis). Those were typed by hand per kind. With vr_agpose_rigbase 1 they come from the kind's rig
// (rig2: its upper arms' pivots, each arm's length shoulder to wrist; its mesh: the chest's front ahead of the
// shoulders) and the grunt's row:
// - shoulders: the rig's; arms: the rig's, each side its own (in QC's units: the grunt's row's arm over its rig's);
// - a rest grip: the grunt's, shoulder-anchored, as a share of that arm's reach: shoulder + (grunt's grip - grunt's
//   shoulder) x (this arm / the grunt's same arm), moved forward by the chest's clearance: (this chest's front - the
//   grunt's) x vr_agpose_rigbase_clear;
// - the fit: x and z scaled by the arms' reach (both arms' mean over the grunt's), y by the shoulders' width, the grunt's
//   shoulders' middle onto this one's, forward by the clearance.
// The pose keys stay deltas on the base: their places unchanged in what they store.
//
// vr_agpose_carry 1 (a measure; the Debug menu): every kind's keys are the grunt's of the same code, their places scaled
// by each arm's reach over the grunt's when rigbase is on (as they are when off): "the grunt's keys carried over".

#pragma once

#include <glm/vec3.hpp>

namespace qvr::agrigbase
{

inline constexpr int numKinds = 6; // (agpose::numKinds)

// A kind's rest arms as the base pose takes them (its row's: model space, x forward, y left, z up).
struct Arms
{
    glm::vec3 shR{0.f}, shL{0.f};
    float     arm{0.f}; // the right arm's reach (QC's vr_am_arm)
    glm::vec3 gripR{0.f}, gripL{0.f};
};

// What its rig gives.
struct Base
{
    Arms      arms;
    float     armL{0.f};                  // the left arm's reach (QC's units)
    float     rigR{0.f}, rigL{0.f};       // the rig's arms, shoulder to wrist
    float     refRigR{0.f}, refRigL{0.f}; // ... the grunt's
    float     front{0.f}, refFront{0.f};  // the chest's front ahead of its shoulders (the mesh; 0: none), the grunt's
    float     clear{0.f};                 // the forward clearance given (units)
    glm::vec3 fitScale{1.f}, fitShift{0.f};
};

[[nodiscard]] bool on();         // vr_agpose_rigbase
[[nodiscard]] bool carryOn();    // vr_agpose_carry
[[nodiscard]] int  generation(); // bumped by a change of either, or a rig perturbed

// Kind `kind`'s base from its rig (`model`'s) and the grunt's row `ref` on its rig (`refModel`'s). False: no rig.
bool derive(int kind, const char* model, const char* refModel, const Arms& ref, Base& out);

// Arm `side`'s reach (0 right) for the base pose: the derived one with rigbase on (its kind derived), else `qc`.
[[nodiscard]] float armOf(int kind, int side, float qc);

// vr_agpose_carry: a grunt's key's places carried to `kind`'s arm `side` scale by this (its arm over the grunt's with
// rigbase on and the kind derived; else 1).
[[nodiscard]] float carryScale(int kind, int side);

void registerCommands();

} // namespace qvr::agrigbase

// The game's (Quake/game/game_rt.h: VR_AM_Row's): on, the generation, a kind's row derived.
float VR_QC_AgRigBaseOn();
float VR_QC_AgRigBaseGen();
bool  VR_QC_AgRigBase(float kind, const char* model, const char* refModel, float* io);
