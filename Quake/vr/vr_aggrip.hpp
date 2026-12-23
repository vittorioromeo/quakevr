// vr_aggrip.hpp -- armed monsters' grip offsets (archive/ROUND22.md, "Armed humanoids' arms, hands and grips"): where
// each weapon sits in an armed monster's hand, per monster kind (vr_hitreact.cpp's armed rigs: 0 the grunt, 1 the
// enforcer), weapon (its Weapon Offsets slot) and hand, tuned live in Options > Armed Grunts > Grip Editor
// (vr_agrunt_grip_*), kept in vr_agrunt_grips (the changes from the defaults), printed as code by vr_agrunt_grip_dump.

#pragma once

#include "cvar_type.h"
#include "q_defs.h"
#include "cvar.h"
#include "vr_rigpose.hpp"

#include "Zancle/String/String.hpp"

#include <glm/vec3.hpp>

namespace qvr::aggrip
{

inline constexpr int numKinds = 7; // (agpose's: 0 the grunt, 1 the enforcer, 2 the knight, 3 the death knight, 4 AD's
                                   // death guard, 5 AD's crossbow knight: his own since unsharead, 6 the ogre)
enum Hand : int
{
    Main     = 0, // the weapon in its main (right) hand, relative to that hand
    Off      = 1, // the weapon in its off hand (dual wielding), relative to that hand
    Second   = 2, // the off hand on a two-handed weapon's second grip, relative to that grip (the weapon's turn)
    NumHands = 3,
};

struct Offset
{
    glm::vec3 pos{0.f};    // units: x forward, y left, z up (the hand's grip frame's: the rest pose's gun's)
    glm::vec3 angles{0.f}; // degrees: pitch (down), yaw (left), roll
};

// A weapon's own offset (its Weapon Offsets slot; vr_agarms: on top of its kind's global one).
[[nodiscard]] Offset offset(int kind, int slot, int hand);

// vr_agarms: a kind's hand's grip frame for every weapon (the Grip Editor's All Weapons entry; its slot allWeapons).
inline constexpr int allWeapons = -2;
[[nodiscard]] Offset global(int kind, int hand);
// (Every kind its own grips: AD's crossbow knight, agpose::adCrossbow, took the death guard's until unsharead,
// 2026-12-03; archived death guard entries were then copied to him once: vr_aggrip.cpp, adSplitMark.)
// The shipped default of an entry (slot allWeapons: the kind's global one), whatever vr_agrunt_grips changed (zero: none).
[[nodiscard]] Offset shipped(int kind, int slot, int hand);

// Update the single settings editor from its owning view's nearest subject.
void frame(int owner, int kind, int mainSlot, int offSlot);
// The subject's line for the menu (the Grip Editor's: its kind, its weapon, the hand).
[[nodiscard]] const char* subjectLine();

// The Pose Studio (vr_posestudio.cpp): an entry's offset while a hand drags it (offset() returns it; one at a time;
// none drawn from the archived text meanwhile), then kept (set: written to vr_agrunt_grips; a default's equal dropped).
void setPreview(int kind, int slot, int hand, const Offset& o);
void clearPreview();
void set(int kind, int slot, int hand, const Offset& o);
// The entry the Grip Editor shows back to its default (vr_agrunt_grip_reset; its page's Reset This Page).
void resetShown();
// Every hand's entry of (kind, slot) back to its default (slot allWeapons: the kind's global ones).
void resetEntries(int kind, int slot);
// Kind `from`'s changes laid on kind `to` (its own dropped): an Every Weapon entry as its change from `from`'s default
// on top of `to`'s, a weapon's own as it is. Returns how many entries.
int copyKind(int from, int to);
// vr_agrunt_grip_dump's lines (the changes from the defaults; none: a comment saying so).
void dumpText(za::String& out);
// configVersion 202 (the defaults became his): the entries equal to their defaults dropped from vr_agrunt_grips, as
// set() would; the text left as it is if any entry in it did not parse. Returns how many were dropped.
int dropDefaultEqual();
// configVersion 233: a kind's Every Weapon main grip saved as all zeros, where it ships another, dropped: what the Grip
// Editor's sliders reset wrote until then (see frame). The other entries' text is kept as it is. Returns how many.
int dropZeroed();
// An offset as a rigid motion (yaw about z, then pitch about y (down), then roll about x) and back.
[[nodiscard]] rigpose::Rigid toRigid(const Offset& o);
[[nodiscard]] Offset         fromRigid(const rigpose::Rigid& r);

// rigauto4: the grips carried from the weapon's hotspots into each kind's fist frame
// (agarms::restFist: its hand closed at rest, the forearm's rest twist in it). autoUsed: whether the carried grip
// stands for entry (kind, slot, hand): he has no row for it, neither its kind's All Weapons one nor the weapon's
// own. autoGrip: that grip, for a hand whose grip frame in its fist frame is `gripInFist` and
// whose hand is `handLen` long: Main/Off the hand's grip frame to its weapon's (as gripRigidOf's); Second the off
// hand's grip frame in the second grip's frame, turned as weapon `slot`'s first Grip hotspot (the player's helping
// hand's turn; the caller adds the point). autoOffset: the same as entry (kind, slot, hand)'s offset (a weapon's own:
// on top of its kind's All Weapons one), the Rig Studio's Seed from Hotspot; false: that kind not drawn yet.
[[nodiscard]] bool           autoUsed(int kind, int slot, int hand);
[[nodiscard]] rigpose::Rigid autoGrip(int kind, int hand, int slot, const rigpose::Rigid& gripInFist, float handLen);
[[nodiscard]] bool           autoOffset(int kind, int slot, int hand, Offset& out);

void registerCommands();

} // namespace qvr::aggrip
