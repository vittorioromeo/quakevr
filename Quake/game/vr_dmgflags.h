// vr_dmgflags.h -- what a hit is, as flags (sysdmg, systems audit A Damage 4/5/13, A Armed 11): every damage hook reads
// these (VR_Hit_Flags / VR_Hit_InflictorFlags, combat.cpp) instead of re-deriving the damage class from classnames and
// model strings. An inflictor carries its own in .vr_dmgflags (set where it is made: a burn, AD's flame); the rest of a
// hit's flags come from its class (VR_Hit_Class), its kind (hit_kind) and whether it bleeds (VR_Hit_Bloodless).
#pragma once

namespace dmgf
{
inline constexpr int fire = 1; // burns: a burn wound, a fire's credit
inline constexpr int shock = 2; // lightning, a discharge, the shambler's bolt
inline constexpr int dot = 4; // damage over time (a burn's ticks): no wound per tick
inline constexpr int noImpulse = 8; // no flinch, no knockdown, no shove (fire ticks, a stuck blade's bleeding)
inline constexpr int bloodless = 16; // no blood spray (a burn, a laser's sear)
inline constexpr int blunt = 32; // a punch, a club, a gun butt, a thrown prop: teeth and the face-blow choke
inline constexpr int blade = 64; // a cut
inline constexpr int pierce = 128; // shots and nails
inline constexpr int blast = 256; // an explosion's splash
inline constexpr int env = 512; // the world's: a fall, drowning, lava, slime (inflictor world)

// VR_Hit_Class's values (combat.cpp: QVR_HITCLASS_*)
inline constexpr float classNone = 0.0f, classBlunt = 1.0f, classBlade = 2.0f, classPierce = 3.0f, classBlast = 4.0f,
                       classBurn = 5.0f, classSlam = 6.0f, classShock = 7.0f;
// hit_kind's values (QVR_HITKIND_*)
inline constexpr float kindMelee = 1.0f, kindShot = 5.0f, kindSplash = 6.0f, kindBleed = 7.0f;
} // namespace dmgf
