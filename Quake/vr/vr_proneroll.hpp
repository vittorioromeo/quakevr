// vr_proneroll.hpp -- lying down in a headset (vr_prone): which way the body lies about its length, on the belly, on a
// side or on the back (archive/ROUND26.md, "proneroll"; his words 2026-12-01: "detect going belly up or on a side, so that the
// pouch becomes accessible ... the player model/IK ... roll in-game to show the player's body orientation").
//
// From what a headset gives: the head's axes, the hands' places, their history. The body's length (the way from the
// feet to the head, flat on the floor) is the horizontal line square to the head's right (a nod turns the head about
// its right, so the face and the top of the head stay in the plane of that line), signed so the neck bends within its
// range; a head on its side (its right straight up) leaves the top of the head's way. The roll about that line is read
// from the head's right (square to the body's length: the body's right, rolled), the face (out of the belly's side, by
// a nod) and the hands (the arms reach out of the belly's side: their offset from the head, by vr_prone_roll_hands).
// Their sum's length is the confidence; the roll eases towards their angle as fast as it is sure (vr_prone_roll_time),
// the side and the pouch switch with a margin (vr_prone_roll_hyst). The drawn body rolls by it about its trunk (the
// avatar's solveTorso; the legs stack on the side), the ammo pouch rides the belt with it and can be taken from on a
// side or on the back, not belly down (vr_prone_roll_pouch; body::updateHotspots). Roll: degrees, + with the left side
// up (lying on the right side), 180 on the back: as the flat-screen lean's (vr_avatar_pitch.cpp bodyLeanRollTurn).

#pragma once

#include <glm/vec3.hpp>

namespace qvr::hands
{
struct State;
}

namespace qvr::proneroll
{

enum class Side : int
{
    Belly, // on the belly (the ammo pouch under it)
    Right, // on the right side (roll about +90)
    Back,  // on the back (about 180)
    Left,  // on the left side (about -90)
};

[[nodiscard]] const char* sideName(Side s);

// One frame's reading (pure): the head's axes (world, Quake's: forward, right, up), the hands' mean offset from the
// head (world units) and how much they count (0: not at all), `armUnits` the arm's reach (beyond it the hands say
// nothing); `knownYaw` the body's line known so far (the filter's), the roll read about it as much as the head's own is
// unsure. `keepWay` (lieback: lying on the back, onBack): the line's way (which end is the head) taken from `knownYaw`,
// not from the neck's bend -- the head and shoulders raised off the floor to look down at the legs bend the neck past
// its range for a flat body, which read the body as lying on its belly the other way (the hips behind the head).
struct Cue
{
    float roll{0.f};     // degrees, the reading (+ left side up)
    float strength{0.f}; // 0 .. 1: the cues' sum's length over their most
    float axisYaw{0.f};  // degrees, the body's length (from the feet to the head) on the floor
    float axisSure{0.f}; // 0 .. 1: how well the head gives that line
    float headRoll{0.f}; // the head's own reading (its right and face), degrees
    float handRoll{0.f}; // the hands' (degrees; handWeight 0: none)
    float handWeight{0.f};
};
[[nodiscard]] Cue read(const glm::vec3& headFwd,
                       const glm::vec3& headRight,
                       const glm::vec3& headUp,
                       const glm::vec3& handOffset,
                       float            handsCount,
                       float            armUnits,
                       const float*     knownYaw = nullptr,
                       bool             keepWay  = false);
// lieback: lying down in a headset, on the back as the head has said (it looked up past vr_prone_back_pitch while
// lying; it lets go looking down past vr_prone_back_clear_pitch, or getting up), as the server's own (vr_hull.cpp).
[[nodiscard]] bool onBack();

// The eased state (pure: step() moves it a frame).
struct Filter
{
    float    share{0.f};      // lying down's share (0 .. 1, eased)
    float    roll{0.f};       // degrees, the eased roll (+ left side up)
    float    target{0.f};     // degrees, the last reading's
    float    confidence{0.f}; // 0 .. 1, eased
    float    axisYaw{0.f};    // degrees, the body's length, eased
    bool     axisKnown{false};
    Side     side{Side::Belly};
    bool     pouch{true}; // the ammo pouch within reach (lying down: off the belly by vr_prone_roll_pouch)
    unsigned sideChanges{0};
};
struct Tuning
{
    float time{0.35f};   // seconds: the roll's ease at full confidence (vr_prone_roll_time)
    float hyst{12.f};    // degrees: the side's and the pouch's margin (vr_prone_roll_hyst)
    float pouch{55.f};   // degrees off belly down where the pouch can be reached (vr_prone_roll_pouch)
    float minSure{0.2f}; // under this confidence the roll holds (vr_prone_roll_min_sure)
};
void                 step(Filter& f, const Cue& c, bool lying, float dt, const Tuning& t);
[[nodiscard]] Tuning tuning();

// The local player's, a headset's frame (hands::update): reads the state's head and hands, steps the filter, and gives
// the body's yaw to use (`headBodyYaw`, the torso's estimate from the head, turned to the body's length while lying).
[[nodiscard]] float update(const hands::State& s, float headBodyYaw, float dt);
// Lying down, the drawn body's roll (degrees, + left side up; 0 with vr_prone_roll 0 or out of a headset).
[[nodiscard]] float drawnRoll();
// Lying belly down (vr_prone_roll on): the ammo pouch is under the belly, out of reach (no reloading from it).
[[nodiscard]] bool          pouchBlocked();
[[nodiscard]] const Filter& now();
[[nodiscard]] const Cue&    lastCue();
// The test's: forget the state (the next lying down starts belly down).
void reset();
void init();

} // namespace qvr::proneroll
