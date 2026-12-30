#pragma once

// vr_foegrab_internal.hpp -- what vr_foegrab.cpp (holding enemies: see vr_foegrab.hpp) shares with its
// diagnostics, vr_foegrab_diag.cpp, and the limbs torn off, vr_foegrab_rip.cpp. Internal: included by those alone. What
// was the file's anonymous namespace and both use is namespace foegrab::detail: its types and variables here (each
// variable one object: inline), its functions declared here and defined in the file that owns them.

#include <glm/vec3.hpp>
#include <glm/mat3x3.hpp>
#include <glm/geometric.hpp>
#include "q_defs.h"
#include "q_limits.h"
#include "edict.h"
#include "Zancle/Base/IntTypes.hpp"

#include "vr_mgroups.hpp"
#include "vr_move.hpp"
#include "vr_progs.hpp"
#include "vr_server.hpp"

#include "Zancle/Math/MinMax.hpp"
#include "vr_geom.hpp"


using namespace qvr;
using namespace qvr::progs;

namespace foegrab::detail
{
constexpr float headSurface = 3.5f; // units: a head's surface lies up to this beyond its sphere (QC VR_HEAD_MARGIN)
constexpr float headJaw = 0.35f; // the head zone's sphere counts down to this share of its radius under its middle (HeadZone)
constexpr float headWide = 0.9f; // and no further across its axis than this share of its radius (shoulder pads beside it)
constexpr float neckWide = 0.75f; // under it, its neck: no further across than this share of the head's radius
constexpr float palmSlack = 2.f; // units: a ragdoll's zone grown for the palm (its middle, off the skin; ragdollNeckCheck)

// A sample of the hands on a head (neckStep): when, the line between the palms (play space, metres), the head's
// reference frame then (world from its body: a standing one's yaw, a ragdoll's chest), the wrists' roll so far (rad).
struct NeckSample
{
    double    t{0.0};
    glm::vec3 line{0.f};
    glm::mat3 frame{1.f};
    float     roll{0.f};
};
constexpr int neckSamples = 128; // a second at neckSampleStep

// A pull on a held enemy's limb (vr_foegrab_rip.cpp, limbRipCheck), a frame of it: how fast each hand's own motion took
// it away from its limb's joint, and the two hands (on one body) from each other, real m/s.
struct RipSample
{
    float dt{0.f}; // s, real
    float own[2]{0.f, 0.f};
    float apart{0.f};
};
constexpr int ripSamples = 96; // (0.6 s, vr_foegrab_rip_time's most, at 144 frames a second)

// Per player: the ragdoll each hand holds a part of (0 none), the last samples (a ring, the newest at head - 1), the head's own turn at the last one.
struct RipState
{
    int       ent[2]{0, 0};
    RipSample ring[ripSamples];
    int       head{0};
    int       count{0};
    float     yaw{0.f};  // degrees, the turn by the stick or snap taken out
    float     wait{0.f}; // real s: no try before it is over
    int       punch{0};  // the hands striking last frame (flat-screen play: a bit each, 1 the off hand)
};

struct Holder
{
    bool   pressedLast[2]{false, false};
    double pressedAt[2]{-1.0, -1.0}; // the grip's press (-1: not pressed)
    // Flat screen's H (flatReach): the spot each hand reaches for (reachEnt 0: none), and till when it is let go of
    // (flatLetGo: a flat hand's grip is never open otherwise).
    int       reachEnt[2]{0, 0};
    int       pairEnt{0}; // both flat hands closing on this body, even in a crowd
    int       reachTri[2]{0, 0};
    float     reachU[2]{0.f, 0.f}, reachV[2]{0.f, 0.f};
    glm::vec3 reachOn[2]{}; // ... on an armed enemy's weapon (reachTri -1): in its drawn hull's frame
    double    openUntil[2]{-1.0, -1.0};
    glm::vec3 gripSpot[2]{}; // ... and the spot H's hand closed on (flatGrip), taken there though a gun or an arm held it off
    bool   gripKnown[2]{false, false};
    double lastTime{-1.0};
    // The neck snap (neckStep, neckCheck): the enemy both hands hold by the head (0: none), how far it has turned
    // within the window (rad: a third of Twist Angle or more, else 0: a turn under way), the hands' turns at the last
    // frame (play space: their wrists' roll), no snap before neckAgain.
    int       neckEnt{0};
    float     neckTurned{0.f};
    glm::mat3 neckRot[2]{glm::mat3{1.f}, glm::mat3{1.f}};
    double    neckAgain{0.0};
    double    neckLast{-1.0};
    // The hand line (neckStep): the last second's samples (a ring, the newest at neckHead - 1), the wrists' common roll
    // about the neck so far (rad), the largest turn within the window this hold (deg: the status's) and the last one.
    NeckSample neckRing[neckSamples];
    int        neckHead{0};
    int        neckCount{0};
    float      neckRoll{0.f};
    float      neckWinPeak{0.f};
    float      neckWinLast{0.f};
    int        neckRagWhere{0}; // and both palms on a ragdoll (ragdollNeckCheck's)
    RipState   rip;             // a limb torn off (limbRipCheck)
};

inline Holder holders[MAX_SCOREBOARD];

using geom::vec;
[[nodiscard]] const char* handName(int h);
[[nodiscard]] float       cm();
[[nodiscard]] bool        debug(int level = 1);
[[nodiscard]] glm::vec3   trackedPalmOf(edict_t* ent, const VrMove& move, int h);
// Whether action `p` takes `m` (its monster group's switch: vr_mgroups.hpp, Combat > Monster Groups); the training
// dummy always.
[[nodiscard]] bool groupTakes(edict_t* m, mgroups::Param p);
[[nodiscard]] int  carryingHands(int c, edict_t* m);

// The hands' gestures, on the player's own clock (vr_foegrab.cpp): real seconds in the game's time, this frame's real
// length, a hand's own velocity in real m/s.
[[nodiscard]] double    gameSeconds(double real);
[[nodiscard]] float     gestureQuick();
[[nodiscard]] float     realFrame(float dt);
[[nodiscard]] glm::vec3 realVel(const glm::vec3& v);
[[nodiscard]] glm::vec3 gestureVel(const VrMove& move, int h);
float foegrabCallQc(func_t fn, edict_t* player, edict_t* m, float hand, float extra, float fallback, const glm::vec3* way = nullptr);
// A held enemy's limb torn off by player `c`'s hands (vr_foegrab_rip.cpp), once a server frame of `dt` s.
void limbRipCheck(int c, float dt);

// A QC function of the monster taking a point (with the player as self): float f(entity m, vector at, float extra).
// Where a point is in a head zone (HeadZone::where).
enum class Zone : int
{
    Out      = 0, // nowhere near
    Shoulder = 1, // beside its neck, too far out (its shoulders, its shoulder pads)
    Low      = 2, // under its neck (its chest)
    Neck     = 3,
    Head     = 4,
};
[[nodiscard]] const char* zoneName(Zone z);

// The hands' head zone (neckCheck, ragdollNeckCheck, the diagnostic): positional damage's head sphere (QC
// VR_FoeGrab_HeadZone: the headshots'), then a column as narrow as its neck under it, in its head's frame: `centre` the
// sphere's middle, `axis` its up (standing: the vertical, on its model standing; a ragdoll's: from its neck's joint to
// its head). A point at its head: no lower than headJaw of the radius under the middle, within the sphere grown by its
// surface (headSurface) and vr_foegrab_necksnap_margin, no further across the axis than headWide of the radius and the
// margin (an enforcer's or a hell knight's shoulder pads rise beside its head); lower, at its neck: down to
// vr_foegrab_necksnap_neck under the sphere, within neckWide of the radius and the margin across (a grunt's neck is 5
// units across its axis, its shoulders 9-11: the sphere alone took them, the old zone).
struct HeadZone
{
    bool      valid{false};
    glm::vec3 centre{0.f};
    glm::vec3 axis{0.f, 0.f, 1.f};
    float     radius{0.f}; // the head sphere's
    float     margin{0.f}; // vr_foegrab_necksnap_margin
    float     neck{0.f};   // vr_foegrab_necksnap_neck

    [[nodiscard]] float sphere() const
    {
        return radius + headSurface + margin;
    }
    [[nodiscard]] float headAcross() const
    {
        return radius * headWide + margin;
    }
    [[nodiscard]] float jaw() const
    {
        return -radius * headJaw;
    } // (along the axis from the middle)
    [[nodiscard]] float neckAcross() const
    {
        return za::max(radius * neckWide + margin, 0.5f);
    }
    [[nodiscard]] float bottom() const
    {
        return -(radius + neck);
    }

    // Where `p` is, the zone grown by `slack` units every way.
    [[nodiscard]] Zone where(const glm::vec3& p, float slack = 0.f) const
    {
        if (!valid)
        {
            return Zone::Out;
        }
        const glm::vec3 d      = p - centre;
        const float     along  = glm::dot(d, axis);
        const float     across = glm::length(d - axis * along);
        if (along >= jaw())
        {
            if (glm::length(d) > sphere() + slack)
            {
                return Zone::Out;
            }
            return across <= headAcross() + slack ? Zone::Head : Zone::Shoulder;
        }
        if (along < bottom() - slack)
        {
            return across <= sphere() + slack ? Zone::Low : Zone::Out;
        }
        if (across <= neckAcross() + slack)
        {
            return Zone::Neck;
        }
        return across <= 2.f * sphere() + slack ? Zone::Shoulder : Zone::Out;
    }
};
[[nodiscard]] bool      atHead(Zone z);
[[nodiscard]] HeadZone  headZoneOf(edict_t* m);
[[nodiscard]] HeadZone  ragdollZoneOf(edict_t* m, glm::vec3& joint);
[[nodiscard]] glm::vec3 restOf(edict_t* m, const glm::vec3& p);

/// The neck snap (vr_foegrab_necksnap; QC VR_FoeGrab_NeckSnap): both hands of a player holding a humanoid by the head
// (neckCheck: the holds' spots in its head zone, standing; ragdollNeckCheck: its ragdoll's head, knocked down, staggering,
// lifted, thrown and held on) twist it round: its neck snaps, it dies on the spot, its body limp in the hands.
struct NeckTwist
{
    float turned{0.f}; // how far the hands have turned it one way within the window, degrees (the larger of the two)
    // Its two measures (the diagnostic's): the line between the palms' turn and the wrists' within the window (degrees).
    float line{0.f};
    float wrist{0.f};
};

// The neck snap's diagnostic (vr_foegrab_necksnap_debug; Neck Snap > Show Diagnostic): the first player's, each server
// frame (neckDiagFrame; drawn by neckDebugDraw on the listen server's client). Its enemy: the one both hands hold by
// the head (neckCheck, ragdollNeckCheck: `measured`), else the one a hand holds, else the humanoid nearest the hands.
struct NeckDiag
{
    int       ent{0}; // 0: none
    bool      ragdoll{false};
    bool      measured{false};  // both hands at its head this frame: the twist measured (`twist`)
    double    measuredAt{-1.0}; // the server's time of the last frame measured
    double    since{-1.0};      // both hands at its head since (-1: not)
    HeadZone  zone;
    glm::vec3 point[2]{glm::vec3{0.f}, glm::vec3{0.f}}; // each hand's place as judged (a hold's spot on its model
                                                        // standing; a ragdoll's: the palm), world
    glm::vec3 palm[2]{glm::vec3{0.f}, glm::vec3{0.f}};  // the tracked palms (world)
    Zone      where[2]{Zone::Out, Zone::Out};
    bool      holds[2]{false, false}; // each hand holds it
    NeckTwist twist;
    float     best{0.f}; // the largest turn since both hands took its head, degrees
    // The last hold's outcome, shown a while after (the panel; printed: neckDiagEnd): snapped, or its largest turn.
    double outcomeAt{-1.0};
    bool   snapped{false};
    float  outcomeTurned{0.f};
};
inline NeckDiag     neckDiag;
[[nodiscard]] float neckWindow();
void neckDiagMeasured(int c, edict_t* m, bool ragdoll, const HeadZone& z, const glm::vec3* point, const Zone* where, const NeckTwist& t);
void neckDiagEnd(bool snapped);
void neckSnap(int c, edict_t* m, const NeckTwist& t, bool ragdoll);

void neckDiagFrame();
} // namespace foegrab::detail

using namespace ::foegrab::detail;
