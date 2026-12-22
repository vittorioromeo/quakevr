// vr_agpose_shared.h -- the armed humanoids' weapon classes and pose numbers both the engine (vr_agpose.hpp's
// agpose::Class, Pose, OffMode; the toolgun's fits) and the QuakeC (QC/vr_armedgrunt.qc, vr_armedgrunt_pose.qc) use,
// defined here only. Included by both: only #defines and // comments (FTEQCC's preprocessor reads them as C's; the
// pattern of vr_melee_shared.h). The QC reads the values as floats, the engine as ints: the same numbers.

#ifndef VR_AGPOSE_SHARED_H
#define VR_AGPOSE_SHARED_H

// A held weapon's attack class (QC VR_AG_Class: how it attacks; the toolgun's fits, 4 x it).
#define VR_AG_CLASS_FISTS     0 // its fists
#define VR_AG_CLASS_MELEE     1 // a melee weapon
#define VR_AG_CLASS_GUN       2 // one shot an attack (the shotguns, the laser rifle)
#define VR_AG_CLASS_EXPLOSIVE 3 // one round an attack, kept away from its target (the launchers)
#define VR_AG_CLASS_AUTO      4 // one a frame (the nail guns, the thunderbolt, the laser cannon)
#define VR_AG_CLASS_BURST     5 // the grunts' burst rifle: three rounds

// The pose kinds (agpose::numKinds; the game's VR_AM_PoseKind, the engine's agPoseKind): rows 0..3 (the grunt, the
// enforcer, the knight, the death knight) their own; AD's death guard (row 4) and crossbow knight (row 5) theirs with AD's
// data mounted (unsharead: nothing shared between the two, each its own keys, grips and IK stretch), the knight's without.
#define VR_AGK_KIND_KNIGHT     2
#define VR_AGK_KIND_ADKNIGHT   4 // AD's death guard
#define VR_AGK_KIND_ADCROSSBOW 5 // AD's crossbow knight
#define VR_AGK_KIND_OGRE       6 // the ogre (row 6): his own
#define VR_AGK_NUM_KINDS       7

// The pose keys' weapon classes (agpose::Class). A single gun's class is its pose category (Gun the rifle, the others
// from 17); 7..16 never a class (7 the shared Pickup key's code).
#define VR_AGK_FISTS  0
#define VR_AGK_GUN    1 // a rifle: one long gun
#define VR_AGK_MELEE  2 // (one-handed melee before the split: the keys Sword, Axe and Hammer read where they have none)
#define VR_AGK_MELEE2 3 // a two-handed one (the left hand on its second grip)
#define VR_AGK_SAW    4 // a chainsaw
#define VR_AGK_TWOMELEE    5  // a melee weapon in each hand
#define VR_AGK_TWOGUNS     6  // a gun in each hand
#define VR_AGK_SHARED      7  // (no class: the Pickup and Cast keys every class shares, agpose::sharedCode)
#define VR_AGK_PISTOL      17 // a pistol
#define VR_AGK_LAUNCHER    18 // a shoulder launcher
#define VR_AGK_SPRAYER     19 // a sprayer
#define VR_AGK_LASERCANNON 20
#define VR_AGK_WIDOWMAKER  21 // (the last category)
#define VR_AGK_POLE        22 // a pole weapon (the spear: its slot's Other Hand Anywhere 3), both hands on its shaft
// One-handed melee by weapon (rigsplit: VR_AGK_SWORD + the readable swing's class, meleetell's)
#define VR_AGK_SWORD       23 // a light blade in one hand: the swords, the crowbar, the daggers
#define VR_AGK_AXE         24 // a heavy blade: the axes
#define VR_AGK_HAMMER      25 // a heavy head: Mjolnir, AD's hammer and mace
#define VR_AGK_NUM_CLASSES 26

// The poses (agpose::Pose); a strike's keys are its phases (0 the wind-up, 1 the blow, 2 the follow-through), a
// stance's phase 0 only.
#define VR_AGK_CARRY  0
#define VR_AGK_AIM    1
#define VR_AGK_RUN    2
#define VR_AGK_PICKUP 3
#define VR_AGK_CAST   4 // the death knight's volley: his off hand's palm at you (a stance key, shared as the Pickup)
#define VR_AGK_DAZZLE \
    5 // the flashlight dazzle's shield (dazzlerig: a stance key, its hold; read by the engine's dazzletweak, never by QC)
#define VR_AGK_JAB        10
#define VR_AGK_CROSS      11
#define VR_AGK_HOOK       12
#define VR_AGK_UPPERCUT   13
#define VR_AGK_OVERHEAD   14
#define VR_AGK_THRUST     14 // (a pole weapon's thrust: its class's one strike, on the Overhead's number)
#define VR_AGK_DIAGONAL   15
#define VR_AGK_HORIZONTAL 16
#define VR_AGK_BACKHAND   17
#define VR_AGK_SAWTHRUST  18
#define VR_AGK_DUAL       19
#define VR_AGK_SHOVE      20
#define VR_AGK_BAYONET \
    21 // a single gun's bayonet thrust (thrusttune: its draw back, extension, follow-through; QC VR_AGP_THRUST)
#define VR_AGK_NUM_POSES 22

// A key's off hand (agpose::OffMode).
#define VR_AGK_OFF_AUTO      0 // the Weapon Holds'
#define VR_AGK_OFF_GUN       1 // on the gun even when the hold is one-handed
#define VR_AGK_OFF_FREE      2 // off the gun, hanging free
#define VR_AGK_NUM_OFF_MODES 3

// A key's code: kind * VR_AGK_KIND + class * VR_AGK_CLASS + pose * VR_AGK_POSE + phase (agpose::code).
#define VR_AGK_KIND  100000
#define VR_AGK_CLASS 1000
#define VR_AGK_POSE  10

#endif
