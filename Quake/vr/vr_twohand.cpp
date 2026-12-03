// vr_twohand.cpp -- see vr_twohand.hpp. Ported from the old engine's VR_Do2HAiming.
//
// A weapon is aimed two-handed when the other hand is empty, gripping, between the holding
// hand and the muzzle (plus a margin), roughly along the weapon (vr_2h_angle_threshold, a
// cosine), and either at the weapon's foregrip ("fixed" display mode, most guns: within 5.5
// units to take hold, 20 to keep it) or 5 to 25 units from the holding hand. The aim then points from the holding hand to the helping
// hand (offset by the weapon's 2H offsets), blended in over 0.2 s. With vr_2h_mode 2 ("virtual
// stock"), a holding hand close to the shoulder (vr_virtual_stock_thresh) aims from the
// shoulder instead, mixed by vr_2h_virtual_stock_factor.
//
// Swords (weapon TwoHMode 3) are held the other way round: the helping hand closes below the
// holding hand, on the grip towards the pommel (the "fixed" display mode's grip point), and the
// blade then lies along the line from the helping hand through the holding hand, the holding hand
// leading. The weapon's TwoHPitch/TwoHYaw say which way its blade points in the model (degrees up
// from the model's forward, and to its left); the holding hand is turned (the least turn) until
// the blade, drawn as the view draws it, lies along that line. No virtual stock.
//
// Weapons may have more than one two-handed grip (round 18). A sword has two: the grip below the
// holding hand (above), and its blade towards the tip (its Blade hotspot, a share of the way
// from the hand to the tip): the "half-sword" grip, the blade held across the body with the helping
// hand on it, like a staff. The helping hand takes the nearest grip in reach (the blade: within 6
// units of its outer part); with the blade grip the blade lies along the line from the holding hand
// (at the hilt, leading) through the helping hand, and the helping hand is drawn on the blade
// (bladeGripHand). The server sees two-handed aiming as with the other grip: a level blade held so
// parries and bashes (QC VR_Parry_Blocks) and swings as a two-handed sword.
//
// Hand-off (vr_2h_handoff; the server's side is QC VRTryHandOff): when the holding hand lets go of a
// weapon held two-handed, the helping hand keeps it. A sword simply changes hands. A gun hangs from
// its foregrip (QVR_WPNFLAG_FOREGRIP_CARRIED in the carrying hand's weapon flags): drawn as the hand
// that let go held it, at that moment, moving rigidly with the carrying hand, which stays drawn on the
// foregrip. For this the view records, every frame a hand helps, where the holding hand and the drawn
// helping hand are relative to the helping hand's tracked pose. The empty hand closing on the carried
// gun's handle (HS_CARRIED_GRIP) takes it back.

#include "vr_twohand.hpp"
#include "q_types.h"
#include "vr_hand.hpp"
#include <glm/vec3.hpp>
#include <glm/mat3x3.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/matrix.hpp>
#include <glm/trigonometric.hpp>
#include <glm/ext/scalar_constants.hpp>
#include <glm/gtc/quaternion.hpp>
#include "protocol.h"
#include "console.h"
#include "q_sound.h"
#include "client.h"
#include "glquake.h"
#include "Zancle/Base/IntTypes.hpp"
#include "vr_hands.hpp"
#include "vr_backend.hpp"
#include "vr_body.hpp"
#include "vr_carry2h.hpp"
#include "vr_client.hpp"
#include "cvars/vr_cvars_attach.hpp"
#include "cvars/vr_cvars_debug.hpp"
#include "cvars/vr_cvars_misc_2.hpp"
#include "cvars/vr_cvars_misc_d.hpp"
#include "cvars/vr_cvars_misc_p.hpp"
#include "cvars/vr_cvars_snd.hpp"
#include "cvars/vr_cvars_weapon.hpp"
#include "vr_mem.hpp"
#include "tunables/vr_tunables_flat.hpp"
#include "tunables/vr_tunables_misc_2.hpp"
#include "tunables/vr_tunables_misc_c.hpp"
#include "tunables/vr_tunables_misc_p.hpp"
#include "tunables/vr_tunables_misc_s.hpp"
#include "tunables/vr_tunables_misc_v.hpp"
#include "vr_flatplay.hpp"
#include "vr_flatfgrab.hpp"
#include "vr_flatgrenade.hpp"
#include "vr_flatattach.hpp"
#include "vr_flatprocreload.hpp"
#include "vr_flatreload.hpp"
#include "vr_flatswap.hpp"
#include "vr_flatswim.hpp"
#include "vr_flatsight.hpp"
#include "vr_handpose.hpp"
#include "vr_held.hpp"
#include "vr_main.hpp"
#include "vr_protocol.hpp"
#include "vr_units.hpp"
#include "vr_view.hpp"
#include "vr_axestick.hpp"
#include "vr_weapons.hpp"
#include "vr_seat.hpp"
#include "vr_geom_closest.hpp"
#include "vr_weapon_ids.h"

#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Acos.hpp"
#include "Zancle/Math/Sqrt.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/Chrono/Clock.hpp"
#include "Zancle/Random/FastNonCryptoRng.hpp"
#include "vr_api_host.h"


namespace qvr::twohand
{
// (sysauditB2: the "anywhere" index sits just past the last hotspot; raising weapons::maxHotspots must move it)
static_assert(anywhereSpot == weapons::maxHotspots, "twohand::anywhereSpot must be the index after the last hotspot");

namespace
{

using weapons::Key;

// Whether `h` may take the other hand's weapon as its helping hand: empty (held::handEmpty: no weapon, nothing carried, no
// ledge), and not holding a blade stuck in a body (axestick::handOnBlade: its weapon left in the body, the hand still on it;
// his words 2026-11-21: "The hand should instead keep holding onto the embedded blade until it comes back or it is detached").
[[nodiscard]] bool helperFree(int h)
{
    return held::handEmpty(h) && !axestick::handOnBlade(h);
}

enum Wpn2HMode : int
{
    WPN_2H_DEFAULT          = 0,
    WPN_2H_NO_VIRTUAL_STOCK = 1,
    WPN_2H_FORBIDDEN        = 2,
    WPN_2H_SWORD            = 3, // the helping hand below the holding hand, the blade along the hands' line
};

enum Vr2HMode : int
{
    VR_2H_DISABLED      = 0,
    VR_2H_BASIC         = 1,
    VR_2H_VIRTUAL_STOCK = 2,
};

constexpr int widFist                = WID_FIST;
constexpr int wpnFlagForegripCarried = 2; // QC QVR_WPNFLAG_FOREGRIP_CARRIED

// A weapon's two-handed grips (round 18): where on it the helping hand may take hold. The nearest
// within reach takes it; once held, that grip holds on until the hand lets go or moves off it.
enum GripKind : int
{
    GRIP_FOREGRIP = 0, // the "fixed" display mode's grip point: a gun's foregrip, a sword's grip below the hand
    GRIP_BLADE    = 1, // a sword's blade towards its tip (its Blade hotspot): the half-sword grip
};

constexpr float foregripTake = gripTakeUnits; // units from the grip point to take hold
constexpr float foregripKeep = 20.f;          // and to keep it
constexpr float bladeTake    = 6.f;           // units from the blade's outer part (its Blade hotspot's range)
constexpr float poleMinApart = 4.f; // a pole grip nearer the holding hand than this (units) keeps its last turn
// The holding hand's own slide along a pole (poleShift): as far back as the butt less half a fist (units), as far
// forward as this share of the handle-to-tip line (the Crystal Lance's head starts at about 0.52 of it, less a fist).
constexpr float poleFist      = 1.5f;
constexpr float poleHeadShare = 0.45f;
constexpr float bladeFlatFist = 4.f; // flatscreen's guard: the free hand on the blade at least this far up from the holding hand (units)
constexpr float bladeKeepMin = 0.25f; // the hands kept this share of the blade's length apart,
constexpr float bladeKeepMax = 1.35f; // at most this

// A pose relative to a hand's tracked pose: a position in its frame, and axes (forward and up).
struct RelPose
{
    glm::vec3 pos{0.f};
    glm::vec3 fwd{1.f, 0.f, 0.f};
    glm::vec3 up{0.f, 0.f, 1.f};
};

// Per helping hand: the last frame it helped, the holding hand's pose (what the weapon is drawn at)
// and the drawn helping hand's, relative to it.
struct HelpRecord
{
    bool    valid = false;
    double  time  = -1.0;
    RelPose holder;
    bool    holderMirrored = false;
    RelPose drawnHand;
    bool free = false; // held anywhere (a free grip, or anywhere off the floor): a retake keeps it there (startRetake)
};

// Per empty hand: the weapon lying about it is near a hotspot of (vr_weapon_grab_hotspots), and how it would carry it
// by that hotspot (a help record, as if the other hand had held it and let go).
struct GroundSpot
{
    int        entity = 0; // 0: none
    int        index  = -1;
    HelpRecord record;
    int        recordIndex = -1; // the hotspot the record is for (kept after the hand takes it)
};

// Weapons held anywhere (vr_weapon_grab_anywhere): per holding (or carrying) hand, the other hand holding its weapon
// anywhere on it (a free grip).
struct FreeGrip
{
    bool          on   = false;
    int           mode = FREE_FOREGRIP;
    int           slot = -1;  // the weapon's (held by its handle; -1 carried)
    float         t    = 0.f; // blended in (the aim's turn)
    glm::vec3     point{0.f}; // where the other hand took it, in the holding hand's aim frame then (its tracked point)
    bool          handPending = true; // the drawn hand's place on it: taken from the first frame drawn
    RelPose       hand;               // the other hand as tracked then, in the frame the weapon is drawn from
    carry2h::Hold hold;    // rigid, or carried: both hands' grips (the object: the pose the weapon is drawn from)
    RelPose       carrier; // carried: the carrying hand as drawn then, in that frame
    glm::quat turn{1.f, 0.f, 0.f, 0.f}; // the aim's turn it gave last (in the holding hand's frame): eased out once let go
    double lastOn = -1.0;               // the last frame it held (helpKind: a moment ago)
    bool   counts = true; // two hands on it for the server (aiming): not a weapon with Two-Handed: Not Allowed
    // A pole grip (FREE_POLE): the pole's line in the holding hand's frame (through `base`, where it took hold, along
    // `axis`), the hand's place on it now (`point` = base + axis * u, u between uMin and uMax: the butt and the tip),
    // and where it was when the drawn hand's place was taken (handPoint: the drawn hand slides along with it).
    glm::vec3 base{0.f};
    glm::vec3 axis{1.f, 0.f, 0.f};
    float     u = 0.f, uMin = -1e9f, uMax = 1e9f;
    float uFree = 0.f; // (vr_pole_grip_fixed: where the hand would be along it, sliding: the holding hand's slide goes by its change)
    glm::vec3 handPoint{0.f};
    float     handAlong = 0.f; // (the holding hand's own slide then: freeHand)
    // The holding hand's own slide (PoleSlide) when the grip began (uMin/uMax were measured on the weapon drawn so),
    // and the holding hand's limits along the pole from the handle (the butt, the head's start; units).
    float alongAtStart = 0.f;
    float alongMin = 0.f, alongMax = 0.f;
};

// Per holding hand: its own slide along its pole weapon (the main hand slides too: poleShift). Kept while it holds the
// same weapon (resetHolding clears it), the other hand on the pole or not.
struct PoleSlide
{
    float     along = 0.f;         // units from the handle towards the tip
    glm::vec3 axis{1.f, 0.f, 0.f}; // the pole's way in the hand's frame
    bool      sliding = false;     // this frame (vr_debug_2h_grip prints)
};

// seat-shared: the grip clicks' random pitch (no player's state)
za::FastNonCryptoRng gripRng{static_cast<za::U64>(za::Clock::nowNanoseconds())};

[[nodiscard]] RelPose relativeTo(const glm::vec3& basePos, const glm::vec3& baseRot, const glm::vec3& pos, const glm::vec3& rot)
{
    glm::vec3 bf, br, bu, f, r, u;
    hands::angleVectors(baseRot, bf, br, bu);
    hands::angleVectors(rot, f, r, u);
    const auto local = [&](const glm::vec3& v) { return glm::vec3{glm::dot(v, bf), glm::dot(v, br), glm::dot(v, bu)}; };
    return RelPose{local(pos - basePos), local(f), local(u)};
}

void fromRelative(const glm::vec3& basePos, const glm::vec3& baseRot, const RelPose& rel, glm::vec3& pos, glm::vec3& rot)
{
    pos = basePos + hands::redirect(rel.pos, baseRot);
    rot = hands::anglesFromVectors(hands::redirect(rel.fwd, baseRot), hands::redirect(rel.up, baseRot));
}

// A seat's two-handed holds: each hand's aim and stock, its grip, the help and carry records, the free grips (phase 4b)
struct TwoHand
{
    float aimTransition[2]{0.f, 0.f};   // per holding hand, 0..1
    float stockTransition[2]{0.f, 0.f}; // per holding hand, 0..1
    bool  shouldAim[2]{false, false};   // per holding hand
    bool  helpingHand[2]{false, false};
    bool  cupHeld[2]{false, false}; // per holding hand: the other hand holds it by a cup hotspot (flickAllowed)
    // Per holding hand: a cup that aims (Two-Handed Aim): the line from the holding hand to the helping hand's palm as
    // it took hold, in the holding hand's frame (forward, right, up: hands::redirect's), and whether it is kept.
    glm::vec3 cupLine[2]{glm::vec3{1.f, 0.f, 0.f}, glm::vec3{1.f, 0.f, 0.f}};
    bool      cupLineSet[2]{false, false};
    int       grip[2]{GRIP_FOREGRIP, GRIP_FOREGRIP}; // per holding hand: the grip held (or last held, while letting go)
    float     gripLength[2]{0.f, 0.f}; // per holding hand: the hand-to-tip length when the blade was taken
    double    lastTime = -1.0;
    // Sticky grips (vr_2h_sticky*): this frame's multiplier of a held grip's let-go distance and angle, and the swing's
    // share of vr_2h_sticky_fast (0..1: the faster hand's speed; eased down over vr_2h_sticky_fast_hold once it slows).
    float      stickiness   = 1.f;
    float      fastShare    = 0.f;
    double     debugPrintAt = -1.0; // vr_debug_2h_grip 2: the next line
    HelpRecord help[2];
    // Per carrying hand: the record it carries by (taken when the carry began), and the handle.
    bool       carryWasOn[2]{false, false};
    bool       carryPoseValid[2]{false, false};
    HelpRecord carryPose[2];
    bool       handleValid[2]{false, false};
    glm::vec3  handle[2]{glm::vec3{0.f}, glm::vec3{0.f}};
    glm::vec3  handleReversed[2]{glm::vec3{0.f},
                                 glm::vec3{0.f}}; // (the flip grip: a hand taking it back reversed; `handle` when none)
    GroundSpot groundSpots[2];
    FreeGrip   freeGrips[2];
    PoleSlide  poleSlides[2];
    bool       freeCandidate[2]{false, false}; // the view's (setFreeCandidate), at candidateTime
    double     candidateTime[2]{-1.0, -1.0};
    bool       grabWas[2]{false, false};
    bool       gripArmed[2]{false, false};       // each hand's grip closed on a two-handed hotspot (applyHotspots)
    bool       gripRefusedSaid[2]{false, false}; // vr_debug_2h_grip: a closed fist on a hotspot reported
    double     grabStart[2]{-1.0, -1.0};         // when each hand last started gripping
    double     carryLast[2]{-1.0, -1.0};         // the last frame each hand carried a weapon
    double     retakeFrom[2]{-1.0, -1.0}; // the carry (its carryLast) a retake was last tried for (startRetake: once)
    // Per holding hand: what it held last frame (its weapon id, -1 none yet; carried off its handle or not). Another weapon
    // (taken, drawn, picked up, handed over or off, dropped, thrown, holstered) or another way of holding it starts the
    // hand's two-handed state afresh (NOTES.md vrfiringrange_2026-10-01_22-40-50: a sword's blade grip, kept, made the
    // next gun's foregrip a blade grip: the helping hand slid along the whole gun, turned as on a blade).
    int  heldWas[2]{-1, -1};
    bool carriedWas[2]{false, false};

    // The grip's feedback (gripFeedback): each hand's helping last frame, and when it last clicked (cl.time; -1 never).
    bool   helpingWas[2]{false, false};
    double gripClickLast[2]{-1.0, -1.0};
    float  frameDt = 0.f; // advances once per client frame, however often the hands are recomputed

    // (Flatscreen play's guard: whether the free hand on the blade is turned end for end, its fingers away from him;
    // decided while the guard asks for the grip, kept while it lets go: the way away from him turns as the blade swings
    // back, and deciding each frame flipped the easing hand a half turn in a frame.)
    bool bladeFingersTurned[2]{false, false};
    // (The same for its palm's down, flatfb1124: the holding hand's side, followed while the guard asks for the grip and
    // kept while it lets go -- followed as the holding hand left the guard, the easing hand turned 35 degrees in a frame.)
    glm::vec3 bladeDown[2]{{0.f, 0.f, -1.f}, {0.f, 0.f, -1.f}};
};

// splitscreen (SPLITSCREEN.md, phase 4b): the current seat's (seat::Part::TwoHand)
[[nodiscard]] TwoHand& th()
{
    return seat::part<TwoHand>(seat::current(), seat::Part::TwoHand);
}

// A turn as the hands' angles (hands::angleVectors: the columns forward, left, up), and back; as carry2h's frames.
[[nodiscard]] glm::vec3 anglesOfQuat(const glm::quat& q)
{
    const glm::mat3 b = glm::mat3_cast(q);
    return hands::anglesFromVectors(glm::normalize(b[0]), glm::normalize(b[2]));
}
[[nodiscard]] carry2h::Frame frameOf(const glm::vec3& pos, const glm::vec3& rot)
{
    return {pos, glm::normalize(glm::quat_cast(hands::basisOf(rot)))};
}

[[nodiscard]] int weaponId(int hand)
{
    return cl.stats[hand == HAND_MAIN ? protocol::STAT_QVR_WEAPON : protocol::STAT_QVR_WEAPON2];
}

void transition(float& var, bool on, float speed)
{
    var = za::clamp(var + th().frameDt * (on ? speed : -speed), 0.f, 1.f);
}

// A held grip's stickiness: the global one (vr_2h_sticky*, this frame's) times its hotspot's own (Weapon Offsets:
// Stickiness; 0 in an old config: 1).
[[nodiscard]] float stickinessOf(float own)
{
    return th().stickiness * (own > 0.f ? own : 1.f);
}

// The two-handed aim's angle threshold (vr_2h_angle_threshold, a cosine) for a grip already held with stickiness
// `stick`: its angle times it (at 180 degrees or more: any).
[[nodiscard]] float heldDot(float threshold, float stick)
{
    if (threshold <= -1.f)
    {
        return -2.f;
    }
    const float angle = za::acos(za::min(threshold, 1.f)) * stick;
    return angle >= glm::pi<float>() ? -2.f : za::cos(angle);
}

// vr_debug_2h_grip: why the helping hand let go of the weapon in `holding` (the check that failed, and its numbers).
void reportLetGo(int holding, const char* why, float value, float limit, float stick)
{
    if (vr_debug_2h_grip.value)
    {
        Con_Printf("2h grip: %s hand let go (%s: %.2f, limit %.2f; stickiness %.2f, swing %.2f)\n",
                   holding == HAND_MAIN ? "off" : "main",
                   why,
                   value,
                   limit,
                   stick,
                   th().fastShare);
    }
}

[[nodiscard]] glm::vec3 safeNormalize(const glm::vec3& v)
{
    const float len = glm::length(v);
    return len > 0.f ? v / len : v;
}

// A pole grip's drawn other hand `on` (its pose as it took hold, slid along the pole: freeHand) turned about the pole
// by the tracked hand's own turn about it since (`now`: the tracked hand in the same frame, the holding hand's), times
// vr_pole_grip_turn (lance3; his note vrtesthall_2026-11-23_23-24-17: it slid along the shaft but kept its turn round
// it, locking the wrist): the twist part of the turn from the pose it took to the tracked one, about the pole's axis
// (g.axis, through the holding hand), its place turned round the pole's line with it. Any FREE_POLE grip (VR; flat
// play's spear pose is flatsight's).
void poleTurn(const FreeGrip& g, const RelPose& now, RelPose& on)
{
    const float     share = za::clamp(vr_pole_grip_turn.value, 0.f, 1.f);
    const glm::vec3 a     = safeNormalize(g.axis);
    if (share <= 0.f || glm::length(a) < 0.5f)
    {
        return;
    }
    const auto basis = [](const RelPose& p)
    {
        const glm::vec3 f = safeNormalize(p.fwd);
        const glm::vec3 l = safeNormalize(glm::cross(p.up, f));
        return glm::mat3{f, l, glm::cross(f, l)};
    };
    const glm::quat d     = glm::quat_cast(basis(now) * glm::transpose(basis(g.hand)));
    const float     along = glm::dot(glm::vec3{d.x, d.y, d.z}, a);
    glm::quat       twist{d.w, a * along}; // (swing-twist: the turn's part about the axis)
    const float     n = glm::length(twist);
    if (n < 1e-5f)
    {
        return;
    }
    twist             = twist.w < 0.f ? -twist / n : twist / n;
    twist             = glm::slerp(glm::quat{1.f, 0.f, 0.f, 0.f}, twist, share);
    const glm::vec3 c = a * glm::dot(on.pos, a); // (its nearest point on the pole's line)
    on.pos            = c + twist * (on.pos - c);
    on.fwd            = twist * on.fwd;
    on.up             = twist * on.up;
}

// The world direction of a sword's blade held at `rot` in `hand`, as the view draws the weapon
// (vr_view.cpp setupWeapon: the hand's turn composed with the weapon's angles, the pitch negated for alias
// models, mirrored in the off hand).
// `foregrip`: for the hold by the grip below the hand (held reversed and mirrored, its line turned by view::twoHandTurn).
[[nodiscard]] glm::vec3 bladeDirection(int slot, int hand, const glm::vec3& rot, bool foregrip = false)
{
    const bool mirrored = hand == HAND_OFF;
    glm::vec3  o        = weapons::vec(slot, Key::Pitch, Key::Yaw, Key::Roll);
    o.x += weapons::gunModelPitchBase; // (as weaponAngleOffsets: past it, `rot` is turned with the hand)
    if (mirrored)
    {
        o.y = -o.y;
        o.z = -o.z;
    }

    const float pitch = glm::radians(weapons::value(slot, Key::TwoHPitch));
    const float yaw   = glm::radians(weapons::value(slot, Key::TwoHYaw));
    glm::vec3   d{za::cos(pitch) * za::cos(yaw), za::cos(pitch) * za::sin(yaw), za::sin(pitch)};
    if (mirrored)
    {
        d.y = -d.y;
    }

    // (The weapon's angle offsets composed with the hand's turn, as view::weaponTurn: rigid with the hand when rolled. Held reversed,
    // the reverse grip's turn between them: the blade line the hands hold it by is the drawn blade's, the flip grip's.)
    const glm::mat3 turn = foregrip ? view::twoHandTurn(slot, hand) : view::heldReverseTurn(slot, hand);
    const glm::mat3 b    = hands::basisOf(rot) * turn * hands::basisOf(glm::vec3{-o.x, o.y, o.z});
    const glm::vec3 wt   = hands::anglesFromVectors(glm::normalize(b[0]), glm::normalize(b[2]));
    float           m[16];
    vec3_t          origin{0.f, 0.f, 0.f};
    vec3_t          angles{-wt.x, wt.y, wt.z};
    R_EntityMatrix(m, origin, angles, ENTSCALE_DEFAULT);
    return safeNormalize(glm::vec3{m[0] * d.x + m[4] * d.y + m[8] * d.z,
                                   m[1] * d.x + m[5] * d.y + m[9] * d.z,
                                   m[2] * d.x + m[6] * d.y + m[10] * d.z});
}

// `rot` turned by the least rotation taking `from` to `to` (unit vectors).
[[nodiscard]] glm::vec3 turnAngles(const glm::vec3& rot, const glm::vec3& from, const glm::vec3& to)
{
    const glm::vec3 axis = glm::cross(from, to);
    const float     s    = glm::length(axis);
    const float     c    = glm::dot(from, to);
    if (s < 1e-6f)
    {
        return rot; // aligned (or exactly opposite: never asked for)
    }
    const glm::vec3 k    = axis / s;
    const auto      turn = [&](const glm::vec3& v)
    {
        return v * c + glm::cross(k, v) * s + k * glm::dot(k, v) * (1.f - c); // Rodrigues
    };

    glm::vec3 fwd, right, up;
    hands::angleVectors(rot, fwd, right, up);
    return hands::anglesFromVectors(turn(fwd), turn(up));
}

// Flatscreen play: what takes the free hand `helping` off a two-handed grip of the weapon `holding` holds, whatever the
// weapon's Two-Handed mode (a gun's hotspots, a sword's grip: the knights' swords, the crowbar, AD's swords, hammer,
// mace and flail): its punch, the shove, the gun's reload trip to the hip (vr_flatreload.cpp), the quick grenade, the
// hands' swap, E's force grab (vr_flatfgrab.cpp: the hand off the grip, palm out, the grab sent only after the detach).
// A flatscreen hand is always gripping, so these stand in for opening the hand. Never true in a headset (each is the
// flat mode's own clock). Before 2026-11-11 only applyHotspots asked: a sword-mode grip (applySword) stayed held
// through E's force grab, the hand pinned on the crowbar's tape while the brick flew to it.
[[nodiscard]] bool flatLetsGo(int holding, int helping)
{
    return flatplay::punching(helping) || flatplay::shoving(helping) || flatreload::busy(holding) ||
           flatgrenade::letsGo(holding, helping) || flatswap::gripBlocked() || flatfgrab::busy(helping) ||
           flatattach::busy(helping) || flatprocreload::busy(helping) ||
           flatswim::freesHand() || // (swimming: vr_flatswim.cpp)
           (flatplay::active() &&
            flatplay::oneHandOnly(holding)) || // (flatgrip3: a dagger, an axe, by their options: never two-handed)
           flatreload::dualPlan(); // (rsdual: a dual reload's plan, its first trip to its last draw: each gun one-handed)
}

// The Blade hotspot of the weapon of `slot` held as a sword (Two-Handed: Sword) into `out`; false for none.
[[nodiscard]] bool bladeHotspot(int slot, weapons::Hotspot& out)
{
    if (slot < 0 || static_cast<int>(weapons::value(slot, Key::TwoHMode)) != WPN_2H_SWORD)
    {
        return false;
    }
    for (int i = 0; i < weapons::maxHotspots; i++)
    {
        if (const weapons::Hotspot h = weapons::hotspot(slot, i); h.type == weapons::HotspotType::Blade)
        {
            out = h;
            return true;
        }
    }
    return false;
}

void applySword(hands::State& s, const glm::vec3 (&originalRots)[2], int holding, int helping, int slot)
{
    const glm::vec3 holdingPos = s.pos[holding];
    glm::vec3       helpingPos = s.pos[helping];
    glm::vec3       off        = weapons::vec(slot, Key::TwoHOffsetX, Key::TwoHOffsetY, Key::TwoHOffsetZ);
    if (holding == HAND_OFF)
    {
        off.y = -off.y;
    }
    helpingPos += hands::redirect(off, originalRots[holding]);

    // (An empty hand: no weapon, and not carrying a box either: held::handEmpty; nor on a blade stuck in a body: helperFree.)
    const bool wasHeld = th().shouldAim[holding];
    // (Flatscreen: let go as a gun's grip is, flatLetsGo; not at a wall, below.)
    const bool canGrab = client::grabbing(helping) && helperFree(helping) &&
                         (wasHeld || !carry2h::reachesSkewered(helping)) && !flatLetsGo(holding, helping);

    // The grips (round 18). The grip point below the holding hand (GRIP_FOREGRIP): the blade along the
    // line from the helping hand through the holding hand. Unlike a gun's, it holds when the blade
    // touches a wall or the floor (a swing's end): the hands are kept out of walls anyway, and
    // letting go would turn the sword back mid-swing. The blade towards the tip (GRIP_BLADE, the
    // half-sword grip): the blade along the line from the holding hand (at the hilt) through the
    // helping hand, wherever the holding hand's wrist points it.
    const float foreDist = s.grip2HValid[holding]
                               ? glm::distance(s.grip2HPalm[holding] ? hands::palmPoint(s, helping) : s.pos[helping],
                                               s.grip2H[holding]) -
                                     s.grip2HBias[holding]
                               : 1e9f;
    // The blade's hotspot (round 21: its grip's middle, a share of the way from the hand to the tip; its bias).
    float bladeAt = 0.f, bladeFrom = 0.f, bladeTo = 0.f, bladeBias = 0.f, bladeSticky = 0.f;
    if (weapons::Hotspot h; bladeHotspot(slot, h))
    {
        bladeAt     = h.pos.x;
        bladeFrom   = weapons::bladeFrom(h);
        bladeTo     = weapons::bladeTo(h);
        bladeBias   = h.bias;
        bladeSticky = h.sticky;
    }
    const float length    = s.muzzleValid[holding] ? glm::distance(holdingPos, s.muzzle[holding]) : 0.f;
    float       bladeDist = 1e9f;
    // (Flatscreen's guard on a weapon with no Blade hotspot of its own: the shaft's share, swordBlade's fallback,
    // vr_flat_parry_shaft_at; the default hotspot's span about it.)
    const bool flatGuard = flatplay::active() && flatplay::bladeAsked(holding);
    if (float shaftAt = 0.f; flatGuard && bladeAt <= 0.f && swordBlade(slot, shaftAt))
    {
        weapons::Hotspot h;
        h.type    = weapons::HotspotType::Blade;
        h.pos.x   = shaftAt;
        bladeAt   = shaftAt;
        bladeFrom = weapons::bladeFrom(h);
        bladeTo   = weapons::bladeTo(h);
    }
    // (Flatscreen play: the blade only in the parry's guard, where the pose puts the free hand on it
    // (flatplay::bladeAsked, vr_flat_parry_blade; his notes 2026-11-23), and it lets go as the guard ends. Else never:
    // a melee weapon's two-handed hold is on its grip there (vr_flat_melee_grip; his notes 2026-11-10: it took the
    // blade, the "sword" spot); the view chooses that grip, vr_view_weapon.cpp's chooseGrip.)
    const bool flat      = flatplay::active();
    const bool flatBlade = flat && flatplay::bladeAsked(holding);
    if (bladeAt > 0.f && length > 8.f && !(flat && !flatBlade))
    {
        const glm::vec3 toTip = s.muzzle[holding] - holdingPos;
        // (Flatscreen's guard: the blade from as near the hand as the pose brings a long blade's hotspot in,
        // flatplay::bladeReach.)
        const float flatReach = flat ? flatplay::bladeReach(holding) : 0.f;
        const float takeFrom  = flatReach > 0.f ? za::min(bladeFrom, flatReach / length - 0.05f) : bladeFrom;
        bladeDist = geom::segmentDistance(s.pos[helping], holdingPos + toTip * takeFrom, holdingPos + toTip * bladeTo, nullptr, 0.f) -
                    bladeBias;
    }

    bool held = false;
    if (canGrab && th().shouldAim[holding])
    {
        // Held: the grip holds on (as far as its Stickiness and vr_2h_sticky* let it).
        if (th().grip[holding] == GRIP_BLADE && flat && !flatBlade)
        {
            reportLetGo(holding, "the flat guard ended", 0.f, 0.f, th().stickiness); // (the blade is the guard's alone)
        }
        else if (th().grip[holding] == GRIP_BLADE)
        {
            const float apart = glm::distance(holdingPos, s.pos[helping]);
            const float stick = stickinessOf(bladeSticky);
            const float most  = th().gripLength[holding] * bladeKeepMax * stick;
            // (Flatscreen's guard: its pose keeps them a fist apart at least, bladeGripOn.)
            const float least = flat ? za::min(th().gripLength[holding] * bladeKeepMin, bladeFlatFist)
                                     : th().gripLength[holding] * bladeKeepMin;
            held              = apart > least / stick && apart < most;
            if (!held)
            {
                reportLetGo(holding, "the blade's hands apart", apart, most, stick);
            }
        }
        else if (flatBlade && bladeDist < bladeTake)
        {
            // (The flat guard takes the free hand off the two-handed stance's grip onto the blade: vr_flat_melee_2h.)
            th().grip[holding]       = GRIP_BLADE;
            th().gripLength[holding] = length;
            held                     = true;
            if (vr_debug_2h_grip.value)
            {
                // (Held throughout, so not the take's line below: the guard's switch, vr_view_hands.cpp's easeGripSwitch.)
                Con_Printf("2h grip: %s hand took the blade from the grip below the hand (%.1f units off it)\n",
                           holding == HAND_MAIN ? "off" : "main",
                           bladeDist);
            }
        }
        else
        {
            const float keep = foregripKeep * stickinessOf(s.grip2HSticky[holding]);
            held             = foreDist < keep;
            if (!held)
            {
                reportLetGo(holding, "distance", foreDist, keep, stickinessOf(s.grip2HSticky[holding]));
            }
        }
    }
    else if (wasHeld)
    {
        reportLetGo(holding, "the grip let go", 0.f, 0.f, th().stickiness);
    }
    else if (canGrab)
    {
        // Taking hold: the nearest grip within reach.
        if (bladeDist < bladeTake && bladeDist < foreDist)
        {
            th().grip[holding]       = GRIP_BLADE;
            th().gripLength[holding] = length;
            held                     = true;
        }
        else if (foreDist < foregripTake)
        {
            th().grip[holding] = GRIP_FOREGRIP;
            held               = true;
        }
    }

    const bool foregrip = th().grip[holding] != GRIP_BLADE; // (held reversed and mirrored: the grip's line, twoHandTurn)
    const glm::vec3 blade = bladeDirection(slot, holding, originalRots[holding], foregrip);
    const glm::vec3 line = th().grip[holding] == GRIP_BLADE ? safeNormalize(s.pos[helping] - holdingPos) // hilt to tip
                                                            : safeNormalize(holdingPos - helpingPos); // pommel to blade
    // The blade grip is on the blade already: the wrist may point it anywhere.
    const float stick   = stickinessOf(th().grip[holding] == GRIP_BLADE ? bladeSticky : s.grip2HSticky[holding]);
    const float dotNeed = wasHeld ? heldDot(vr_2h_angle_threshold.value, stick) : vr_2h_angle_threshold.value;
    // (Flatscreen play's two-handed melee stance, flatplay::melee2HShare: its pose decides where the hands stand, and the
    // free hand is put on the grip by it, so any line between them holds.)
    // (judicator, his flat note 2026-11-26: flipping the judicator's sword held in two hands, the free hand let go of its
    // handle by this limit, cosine 0.34 against 0.40: its grip lies a few units below the holding hand, so the line between
    // the hands turns with the flat poses. Flatscreen play, a sword-kind weapon's grip held as its grip flips or flipped
    // (the drawn flip > 0) keeps hold whatever the line: the flipped hold's pose puts both hands on the handle, as the
    // stance's does. A headset's hands still answer to it.)
    glm::vec3  flipF, flipU;
    float      flip        = 0.f;
    const bool flatFlipped = flat && wasHeld && view::heldWeaponAxes(holding, flipF, flipU, flip) && flip > 0.f;
    const bool goodDot     = th().grip[holding] == GRIP_BLADE || dotNeed <= -1.f || glm::dot(line, blade) > dotNeed ||
                             flatplay::melee2HShare(holding) > 0.f || flatFlipped;
    if (wasHeld && held && !goodDot)
    {
        reportLetGo(holding, "angle (cosine)", glm::dot(line, blade), dotNeed, stick);
    }

    th().shouldAim[holding]   = held && goodDot;
    th().helpingHand[helping] = th().shouldAim[holding];
    transition(th().aimTransition[holding], th().shouldAim[holding], 5.f);
    th().stockTransition[holding] = 0.f;
    if (vr_debug_2h_grip.value && !wasHeld && th().shouldAim[holding])
    {
        Con_Printf("2h grip: %s hand took the %s (%.1f units off it)\n",
                   holding == HAND_MAIN ? "off" : "main",
                   th().grip[holding] == GRIP_BLADE ? "blade" : "grip below the hand",
                   th().grip[holding] == GRIP_BLADE ? bladeDist : foreDist);
    }
    if (vr_debug_2h_grip.value >= 2 && th().shouldAim[holding] && th().grip[holding] == GRIP_BLADE && length > 0.f &&
        vr_gametime >= th().debugPrintAt)
    {
        // Where along the blade the helping hand holds it: a share of the way from the holding hand to the tip.
        const glm::vec3 toTip = s.muzzle[holding] - holdingPos;
        Con_Printf("2h grip: on the blade at %.2f of the way to the tip\n",
                   glm::dot(s.pos[helping] - holdingPos, toTip) / glm::dot(toTip, toTip));
        th().debugPrintAt = vr_gametime + 0.25;
    }

    const float t = th().aimTransition[holding];
    if (t <= 0.f)
    {
        return;
    }

    // The weapon's angles add to the hand's as Euler angles, so the blade's turn with the hand is
    // not quite rigid: a few passes settle it.
    const glm::vec3 target = safeNormalize(glm::mix(blade, line, t));
    glm::vec3       rot    = originalRots[holding];
    for (int pass = 0; pass < 3; pass++)
    {
        rot = turnAngles(rot, bladeDirection(slot, holding, rot, foregrip), target);
    }
    s.rot[holding] = rot;
}

// ---------------------------------------------------------------------------------------------------------------------
// Weapons held anywhere (vr_weapon_grab_anywhere; archive/ROUND21.md, "Weapons held anywhere").

// The free grip's mode for the weapon of `slot`: its own Other Hand Anywhere, else vr_weapon_anygrip_mode. A weapon the
// other hand may not aim (Two-Handed: Not Allowed) is only supported.
[[nodiscard]] bool twoHandsForbidden(int slot)
{
    // (syshands: weapons.txt's hands key, One Hand Only; Two-Handed: Not Allowed counts as it.)
    return slot >= 0 && weapons::hands(slot).hands == weapons::Hands::OneOnly;
}

[[nodiscard]] int freeModeFor(int slot)
{
    if (slot < 0 || twoHandsForbidden(slot))
    {
        return FREE_SUPPORT;
    }
    const float own  = weapons::value(slot, Key::AnyGripMode);
    const int   mode = static_cast<int>(own >= 0.f ? own : vr_weapon_anygrip_mode.value);
    if (mode == FREE_POLE && own >= 0.f)
    {
        return FREE_POLE; // (a weapon's own only: the global setting has no pole)
    }
    return mode < FREE_FOREGRIP || mode > FREE_RIGID ? FREE_FOREGRIP : mode;
}

[[nodiscard]] const char* freeModeName(int mode)
{
    return mode == FREE_SUPPORT ? "support" : mode == FREE_RIGID ? "rigid" : mode == FREE_POLE ? "pole" : "foregrip";
}

// A pole grip's place along its pole for the hand at `h` (the holding hand's frame): the u whose point is as far from
// the holding hand as the hand is (so a turn about the holding hand puts it there), the root nearest the last; `gap`
// how far the hand is off that (0 on the pole; past its butt or tip, or nearer the holding hand than the line passes).
[[nodiscard]] float poleSlide(const FreeGrip& g, const glm::vec3& h, float& gap, float shift)
{
    const float pa   = glm::dot(g.base, g.axis);
    const float disc = pa * pa - glm::dot(g.base, g.base) + glm::dot(h, h);
    float       u    = -pa; // (the line's nearest point to the holding hand: no root)
    if (disc >= 0.f)
    {
        const float r = za::sqrt(disc);
        const float a = -pa + r, b = -pa - r;
        u = za::abs(a - g.u) <= za::abs(b - g.u) ? a : b;
    }
    u   = za::clamp(u, g.uMin - shift, g.uMax - shift); // (`shift`: the holding hand slid on since the grip began)
    gap = za::abs(glm::length(h) - glm::length(g.base + g.axis * u));
    return u;
}

// The holding hand slides along the pole itself (poleShift) rather than the other hand: its grip loose (the analog grip
// under vr_pole_slide_grip) while the other hand's is closed on the pole (at or over it). A controller whose grip is
// only a button (no value while pressed) never slides this way.
[[nodiscard]] bool holderSlides(int holding, int helping)
{
    if (vr_pole_slide.value == 0.f)
    {
        return false;
    }
    const InputState& in     = tracking().input;
    const HandInput&  m      = in.hands[holding];
    const HandInput&  o      = in.hands[helping];
    const bool        analog = m.gripValue > 0.01f || !m.grip;
    return analog && m.gripValue < vr_pole_slide_grip.value && o.gripValue >= vr_pole_slide_grip.value;
}

// How far (units) a free grip's hand may be off its place on the weapon before it lets go, as a prop held in both hands
// (vr_carry_two_hands_drift + _detach), times the grips' stickiness.
[[nodiscard]] float freeKeep()
{
    return (za::max(vr_carry_two_hands_drift.value, 0.f) + za::max(vr_carry_two_hands_detach.value, 0.f)) * 0.01f *
           units::metresToUnits() * stickinessOf(1.f);
}

// The view says the hand is on the other hand's weapon, this frame or the last few.
[[nodiscard]] bool candidate(int hand)
{
    return th().freeCandidate[hand] && vr_gametime - th().candidateTime[hand] < 0.25;
}

// A grip that may take hold anywhere: just started (not slid onto the weapon gripping), or the hand carried the weapon
// a moment ago (the other hand took its handle: this one goes on holding it where it is).
[[nodiscard]] bool freshGrab(int hand)
{
    return vr_gametime - th().grabStart[hand] < 0.3 || (!carrying(hand) && vr_gametime - th().carryLast[hand] < 0.5);
}

[[nodiscard]] carry2h::Frame handsFrame(const hands::State& s, const glm::vec3 (&rots)[2], int h)
{
    return frameOf(s.pos[h], rots[h]);
}

// Both hands' frames (handsFrame), the off hand's first: carry2h's `hands`.
struct BothFrames
{
    carry2h::Frame f[2];
};
[[nodiscard]] BothFrames bothFrames(const hands::State& s, const glm::vec3 (&rots)[2])
{
    return {{handsFrame(s, rots, HAND_OFF), handsFrame(s, rots, HAND_MAIN)}};
}

void endFree(int holding, const char* why, float value, float limit)
{
    FreeGrip& g = th().freeGrips[holding];
    if (g.on && vr_debug_2h_grip.value)
    {
        Con_Printf("2h grip: %s hand let go of the weapon held anywhere (%s: %.1f, limit %.1f)\n",
                   holding == HAND_MAIN ? "off" : "main",
                   why,
                   value,
                   limit);
    }
    g.on = false;
}

// The hand `holding` holds another weapon, or holds it another way (heldWas): nothing of the last one's grips carries
// over (the grip kind, the blade's length, the aim's and the stock's transitions, a free grip and its eased-out turn).
// Not the helping hand's own history (help, carryPose, carryLast: a retake and a hand-off read it as the weapon moves).
void resetHolding(int holding, int was, int now)
{
    if (vr_debug_2h_grip.value && (th().aimTransition[holding] > 0.f || th().grip[holding] != GRIP_FOREGRIP ||
                                   th().freeGrips[holding].on || th().freeGrips[holding].t > 0.f))
    {
        Con_Printf("2h grip: %s hand's grips reset (weapon %d -> %d)\n", holding == HAND_MAIN ? "main" : "off", was, now);
    }
    endFree(holding, "another weapon", 0.f, 0.f);
    th().freeGrips[holding]     = FreeGrip{};
    th().poleSlides[holding]    = PoleSlide{};
    th().aimTransition[holding] = th().stockTransition[holding] = 0.f;
    th().shouldAim[holding]                                     = false;
    th().grip[holding]                                          = GRIP_FOREGRIP;
    th().gripLength[holding]                                    = 0.f;
}

// The other hand (`helping`) holding the weapon in `holding` (by its handle) anywhere: held on (false once it lets go),
// the aim turned as its mode says.
bool updateFree(hands::State& s, const glm::vec3 (&originalRots)[2], int holding, int helping, int slot)
{
    FreeGrip& g = th().freeGrips[holding];
    if (slot != g.slot)
    {
        endFree(holding, "another weapon", 0.f, 0.f);
        return false;
    }
    const glm::vec3  holdingPos = s.pos[holding];
    const glm::vec3& rot0       = originalRots[holding];

    // The aim it gives, and how far the hand is off its place on the weapon so aimed.
    glm::vec3 aimRot = rot0;
    float     off = 0.f, limit = freeKeep();
    if (g.mode == FREE_RIGID)
    {
        const BothFrames     both   = bothFrames(s, originalRots);
        const carry2h::Frame object = carry2h::solve(g.hold, both.f);
        aimRot                      = anglesOfQuat(object.rot);
        off                         = glm::distance(s.pos[helping], carry2h::onGrip(g.hold, object, helping).pos);
    }
    else if (g.mode == FREE_FOREGRIP)
    {
        // The least turn putting where it took hold on the line from the holding hand through it: a foregrip there.
        const glm::vec3 have = hands::redirect(g.point, rot0);
        const glm::vec3 want = s.pos[helping] - holdingPos;
        if (glm::length(want) > 2.f)
        {
            aimRot = turnAngles(rot0, safeNormalize(have), safeNormalize(want));
        }
        off   = glm::distance(s.pos[helping], holdingPos + hands::redirect(g.point, aimRot));
        limit = foregripKeep * stickinessOf(1.f);
    }
    else if (g.mode == FREE_POLE)
    {
        // Slid along the pole to where the hand is (as far from the holding hand), then the least turn putting that
        // place on the line from the holding hand through the hand; within a few units of the holding hand, the last
        // turn kept. The holding hand loose and this one closed: this hand keeps its place on the pole and the holding
        // hand slides instead (the weapon drawn moved back along the pole by its slide: poleShift; its place on the
        // pole from the handle, along, changes by as much as this hand's place from the holding hand would have).
        const glm::vec3 h     = relativeTo(holdingPos, rot0, s.pos[helping], rot0).pos;
        PoleSlide&      ps    = th().poleSlides[holding];
        const bool      fixed = vr_pole_grip_fixed.value != 0.f;
        if (fixed)
        {
            g.u = g.uFree; // (vr_pole_grip_fixed: the hand's own place, as it would slide, for the holding hand's slide)
        }
        const float uWas = g.u;
        g.u              = poleSlide(g, h, off, ps.along - g.alongAtStart);
        g.uFree          = g.u;
        ps.sliding       = false;
        if (holderSlides(holding, helping))
        {
            const float along = za::clamp(ps.along - (g.u - uWas), g.alongMin, g.alongMax);
            ps.sliding        = za::abs(along - ps.along) > 1e-4f;
            ps.along          = along;
        }
        if (fixed)
        {
            // vrspear (his VR note 2026-11-26 20:09: "prevents the offhand from sliding up and down the shaft"): its
            // place on the pole stays where it took hold. The pole moves under it only as the holding hand slides (its
            // place from the holding hand, u, plus the holding hand's from the handle, along, kept); how far the hand
            // is from that place (as far from the holding hand) is what lets go of it.
            g.u = za::clamp(g.alongAtStart - ps.along,
                            g.uMin - (ps.along - g.alongAtStart),
                            g.uMax - (ps.along - g.alongAtStart));
            off = za::abs(glm::length(h) - glm::length(g.base + g.axis * g.u));
        }
        g.point = g.base + g.axis * g.u;
        if (vr_debug_2h_grip.value >= 2 && vr_gametime >= th().debugPrintAt)
        {
            Con_Printf(
                "2h grip: on the pole %.1f units along it from where it took hold (%.1f .. %.1f), %.1f from the "
                "holding hand along it, %.1f off; the holding hand %.1f along it from the handle (%.1f .. %.1f)%s, "
                "the tip drawn %.1f ahead of it\n",
                g.u,
                g.uMin,
                g.uMax,
                glm::dot(g.point, g.axis),
                off,
                ps.along,
                g.alongMin,
                g.alongMax,
                ps.sliding ? ", sliding" : "",
                s.muzzleValid[holding] ? glm::dot(relativeTo(holdingPos, rot0, s.muzzle[holding], rot0).pos, g.axis) : 0.f);
            th().debugPrintAt = vr_gametime + 0.25;
        }
        if (glm::length(h) > poleMinApart && glm::length(g.point) > poleMinApart)
        {
            aimRot = turnAngles(rot0,
                                safeNormalize(hands::redirect(g.point, rot0)),
                                safeNormalize(s.pos[helping] - holdingPos));
        }
        else
        {
            aimRot = anglesOfQuat(glm::quat_cast(hands::basisOf(rot0)) * g.turn);
        }
        limit = foregripKeep * stickinessOf(1.f);
    }
    else
    {
        off = glm::distance(s.pos[helping], holdingPos + hands::redirect(g.point, rot0));
    }

    if (!client::grabbing(helping) || !helperFree(helping))
    {
        endFree(holding, "the grip let go", 0.f, 0.f);
        return false;
    }
    if (off > limit)
    {
        endFree(holding, "distance", off, limit);
        return false;
    }

    g.lastOn                  = vr_gametime;
    th().helpingHand[helping] = true;
    th().shouldAim[holding]   = false;
    transition(th().aimTransition[holding], false, 5.f);
    th().stockTransition[holding] = 0.f;
    transition(g.t, true, 5.f);
    if (g.mode != FREE_SUPPORT && g.t > 0.f)
    {
        const glm::quat from = glm::quat_cast(hands::basisOf(rot0)), to = glm::quat_cast(hands::basisOf(aimRot));
        g.turn         = glm::normalize(glm::inverse(from) * to);
        s.rot[holding] = anglesOfQuat(glm::slerp(from, to, g.t));
    }
    return true;
}

// A free grip (startFree, startRetake): the other hand on the weapon in `holding` (`slot`) at `point` (from the holding
// hand), held as `mode` (a foregrip at the handle, with nothing to aim by, supports it), its hold recorded from the
// hands' frames now.
FreeGrip& beginFree(const hands::State& s, const glm::vec3 (&originalRots)[2], int holding, int slot, int mode, const glm::vec3& point)
{
    FreeGrip& g = th().freeGrips[holding];
    g           = FreeGrip{};
    g.on        = true;
    g.slot      = slot;
    g.mode      = mode;
    g.counts    = !twoHandsForbidden(slot);
    g.point     = point;
    if (g.mode == FREE_FOREGRIP && glm::length(g.point) < 3.f)
    {
        g.mode = FREE_SUPPORT; // (at the handle: nothing to aim by)
    }
    if (g.mode == FREE_POLE)
    {
        // The pole: the weapon's long axis in the holding hand's frame, through where the hand took hold; from its butt
        // (Blade Near: that share of the hand-to-tip length behind the hand) to its tip (the muzzle), along the axis.
        // The axis is the line from the hand to the drawn tip (the pole goes through the fist; dwellweap2:
        // bladeDirection, the two-handed aim's way, lay some 70 degrees off the Lance's pole, so the other hand's place
        // slid off it), else bladeDirection.
        const glm::vec3& rot0   = originalRots[holding];
        const glm::vec3  tipRel = s.muzzleValid[holding] ? relativeTo(s.pos[holding], rot0, s.muzzle[holding], rot0).pos
                                                         : glm::vec3{0.f};
        g.axis = glm::length(tipRel) > 4.f
                     ? glm::normalize(tipRel)
                     : safeNormalize(relativeTo(glm::vec3{0.f}, rot0, bladeDirection(slot, holding, rot0), rot0).pos);
        g.base = point;
        g.u    = 0.f;
        const float pa = glm::dot(point, g.axis);
        if (s.muzzleValid[holding])
        {
            const float tip       = glm::dot(relativeTo(s.pos[holding], rot0, s.muzzle[holding], rot0).pos, g.axis);
            const float nearShare = weapons::value(slot, Key::BladeNear);
            // (The weapon drawn moved back by the holding hand's own slide: its handle that far behind the hand.)
            const float along             = th().poleSlides[holding].along;
            const float tip0              = tip + along; // the handle's to the tip
            const float butt0             = (nearShare >= 0.f ? nearShare : 0.5f) * tip0;
            g.uMax                        = tip - pa;
            g.uMin                        = -butt0 - along - pa;
            g.alongAtStart                = along;
            g.alongMin                    = za::min(-butt0 + poleFist, 0.f);
            g.alongMax                    = za::max(poleHeadShare * tip0, 0.f);
            th().poleSlides[holding].axis = g.axis;
        }
        else
        {
            g.uMin = -1e9f;
            g.uMax = 1e9f;
        }
        g.handPoint = point;
        g.handAlong = th().poleSlides[holding].along;
    }
    g.hold   = carry2h::record(frameOf(s.pos[holding], originalRots[holding]), bothFrames(s, originalRots).f);
    g.lastOn = vr_gametime;
    return g;
}

// The other hand (`helping`) taking hold of the weapon in `holding` (by its handle) anywhere: an empty hand starting to
// grip on it (the view's candidate: away from its handle and hotspots), not taking a hotspot.
bool startFree(const hands::State& s, const glm::vec3 (&originalRots)[2], int holding, int helping, int slot)
{
    if (!vr_weapon_grab_anywhere.value || slot < 0 || th().shouldAim[holding] || th().aimTransition[holding] > 0.f ||
        !client::grabbing(helping) || !helperFree(helping) || carrying(helping) || !candidate(helping) ||
        !freshGrab(helping) || carry2h::reachesSkewered(helping))
    {
        return false;
    }
    const FreeGrip&
        g = beginFree(s,
                      originalRots,
                      holding,
                      slot,
                      freeModeFor(slot),
                      relativeTo(s.pos[holding], originalRots[holding], s.pos[helping], originalRots[helping]).pos);
    if (vr_debug_2h_grip.value)
    {
        Con_Printf("2h grip: %s hand took the weapon anywhere (%s), %.1f units from its handle (%.1f %.1f %.1f)\n",
                   holding == HAND_MAIN ? "off" : "main",
                   freeModeName(g.mode),
                   glm::length(g.point),
                   g.point.x,
                   g.point.y,
                   g.point.z);
    }
    return true;
}

// The other hand (`helping`) carried this weapon anywhere a moment ago and `holding` has just taken its handle (QC
// VRTakeCarriedWeapon): it goes on holding it where it held it (NOTES.md vrfiringrange_2026-10-01_17-13-41), even
// though the weapon jumps to the taking hand's pose (taken up to 6 units off the handle, turned as that hand is), as
// long as its place on the weapon is still within the hotspots' keep (20 units, times the stickiness) of the hand: as a
// foregrip, after the aim's turn (updateFree's own check: only the hands' distance apart counts); supported or rigid,
// as the weapon is drawn now. Tried once a carry. Drawn on its place on the weapon as it carried it.
bool startRetake(const hands::State& s, const glm::vec3 (&originalRots)[2], int holding, int helping, int slot)
{
    if (!vr_weapon_grab_anywhere.value || slot < 0 || th().shouldAim[holding] || th().aimTransition[holding] > 0.f ||
        !client::grabbing(helping) || !helperFree(helping) || carrying(helping) || !th().carryPoseValid[helping] ||
        !th().carryPose[helping].free || vr_gametime - th().carryLast[helping] >= 0.5 ||
        th().retakeFrom[helping] == th().carryLast[helping])
    {
        return false;
    }
    th().retakeFrom[helping] = th().carryLast[helping];
    const HelpRecord& r      = th().carryPose[helping];

    // Its tracked place in the frame the weapon was drawn from as it carried it (the hand's pose then and now are the
    // same: the record is relative to it), and its drawn pose there.
    glm::vec3 holderPos, holderRot, drawnPos, drawnRot;
    fromRelative(s.pos[helping], s.rot[helping], r.holder, holderPos, holderRot);
    fromRelative(s.pos[helping], s.rot[helping], r.drawnHand, drawnPos, drawnRot);
    glm::vec3 place = relativeTo(holderPos, holderRot, s.pos[helping], s.rot[helping]).pos;
    RelPose   hand  = relativeTo(holderPos, holderRot, drawnPos, drawnRot);
    // Drawn now from the holding hand's pose (held as that hand holds weapons): mirrored the other way, its place too.
    const bool mirrorChange = r.holderMirrored != (holding == HAND_OFF);
    if (mirrorChange)
    {
        place.y = -place.y;
    }

    const int       mode     = freeModeFor(slot);
    const glm::vec3 placeNow = s.pos[holding] + hands::redirect(place, originalRots[holding]);
    const float     keep     = foregripKeep * stickinessOf(1.f);
    if (mode != FREE_FOREGRIP && glm::distance(s.pos[helping], placeNow) > keep)
    {
        if (vr_debug_2h_grip.value)
        {
            Con_Printf("2h grip: %s hand let go as the other hand took the handle (%.1f units off its place, limit %.1f)\n",
                       helping == HAND_MAIN ? "main" : "off",
                       glm::distance(s.pos[helping], placeNow),
                       keep);
        }
        return false;
    }

    // As a foregrip, its place on the weapon (the aim turns it onto the hand); otherwise where the hand is now (what
    // lets go of it is how far it then moves).
    FreeGrip&
        g = beginFree(s,
                      originalRots,
                      holding,
                      slot,
                      mode,
                      mode == FREE_FOREGRIP
                          ? place
                          : relativeTo(s.pos[holding], originalRots[holding], s.pos[helping], originalRots[helping]).pos);
    g.handPending = mirrorChange; // (mirrored the other way: drawn where it is)
    g.hand        = hand;
    if (vr_debug_2h_grip.value)
    {
        Con_Printf(
            "2h grip: %s hand goes on holding the weapon anywhere (%s) as the other hand took its handle, %.1f units "
            "from it, %.1f units off its place\n",
            holding == HAND_MAIN ? "off" : "main",
            freeModeName(g.mode),
            glm::length(place),
            glm::distance(s.pos[helping], placeNow));
    }
    return true;
}

// applyHotspots's phases. The two-handed hold's checks, as decided this frame.
struct GripCheck
{
    const hands::State& s;
    int                 holding;
    int                 helping;
    bool                wasHeld;
    bool                fixedMode;
    float               gripDist;
    float               keep;
    float               stick;
    float               handDist;
    float               muzzleDist;
    bool                beforeMuzzle;
    bool                goodDistance;
    float               dotNeed;
    bool                goodDot;
    glm::vec3           handDir;
    glm::vec3           lineAxis;
};

// vr_debug_2h_grip's lines: taken, and where the grip is.
void printGripState(const GripCheck& gc)
{
    const hands::State& s         = gc.s;
    const int           holding   = gc.holding;
    const int           helping   = gc.helping;
    const bool          wasHeld   = gc.wasHeld;
    const bool          fixedMode = gc.fixedMode;
    const float         gripDist  = gc.gripDist;
    const float         keep      = gc.keep;
    if (vr_debug_2h_grip.value && fixedMode && !wasHeld && th().shouldAim[holding])
    {
        Con_Printf("2h grip: %s hand took it (%.1f units off its grip)\n", holding == HAND_MAIN ? "off" : "main", gripDist);
    }
    if (vr_debug_2h_grip.value >= 2 && fixedMode && vr_gametime >= th().debugPrintAt)
    {
        // Where its grip is from the helping hand (units, world), to place a test's hand on it.
        const glm::vec3 d = s.grip2H[holding] - (s.grip2HPalm[holding] ? hands::palmPoint(s, helping) : s.pos[helping]);
        Con_Printf("2h grip: %s hand %.1f units off the grip (%.1f %.1f %.1f), held %d, keep %.1f\n",
                   holding == HAND_MAIN ? "off" : "main",
                   gripDist,
                   d.x,
                   d.y,
                   d.z,
                   th().shouldAim[holding] ? 1 : 0,
                   keep);
        th().debugPrintAt = vr_gametime + 0.25;
    }
}

// Let go: why.
void reportWhyLetGo(const GripCheck& gc)
{
    const int        holding      = gc.holding;
    const int        helping      = gc.helping;
    const bool       wasHeld      = gc.wasHeld;
    const bool       fixedMode    = gc.fixedMode;
    const float      gripDist     = gc.gripDist;
    const float      keep         = gc.keep;
    const float      stick        = gc.stick;
    const float      handDist     = gc.handDist;
    const float      muzzleDist   = gc.muzzleDist;
    const bool       beforeMuzzle = gc.beforeMuzzle;
    const bool       goodDistance = gc.goodDistance;
    const float      dotNeed      = gc.dotNeed;
    const bool       goodDot      = gc.goodDot;
    const glm::vec3& handDir      = gc.handDir;
    const glm::vec3& lineAxis     = gc.lineAxis;
    if (wasHeld && !th().shouldAim[holding])
    {
        if (!client::grabbing(helping) || !helperFree(helping))
        {
            reportLetGo(holding, "the grip let go", 0.f, 0.f, stick);
        }
        else if (handpose::gunColliding(holding))
        {
            reportLetGo(holding, "the weapon against a wall", 0.f, 0.f, stick);
        }
        else if (!beforeMuzzle)
        {
            reportLetGo(holding, "past the muzzle", handDist, muzzleDist, stick);
        }
        else if (!goodDistance)
        {
            reportLetGo(holding, "distance", fixedMode ? gripDist : handDist, fixedMode ? keep : 25.f, stick);
        }
        else if (!goodDot)
        {
            reportLetGo(holding, "angle (cosine)", glm::dot(handDir, lineAxis), dotNeed, stick);
        }
        else
        {
            reportLetGo(holding, "no two-handed use", 0.f, 0.f, stick);
        }
    }
}

// A cup with the virtual stock: aimed by the shoulder as far as the stock is engaged.
void aimCup(hands::State&    s,
            int              holding,
            int              slot,
            float            t,
            const glm::vec3& holdingPos,
            const glm::vec3& helpingPos,
            const glm::vec3& shoulder,
            const glm::vec3& origDir,
            const glm::vec3& up)
{
    // A cup with the virtual stock (his notes 2026-10-19: the Widowmaker's): the hands don't aim it, the shoulder
    // does as far as the stock is engaged: the holding hand's aim turned towards the line from the shoulder through
    // the hands (vr_2h_virtual_stock_factor of the way), the slot's stock turn on top.
    const float k = t * th().stockTransition[holding];
    if (k <= 0.f)
    {
        return;
    }
    const glm::vec3 shoulderLine = safeNormalize((holdingPos + helpingPos) * 0.5f - shoulder);
    const glm::vec3 cupDir       = safeNormalize(glm::mix(origDir, shoulderLine, k * vr_2h_virtual_stock_factor.value));
    glm::vec3 turn = glm::vec3{-1.f, 1.f, 1.f} * weapons::vec(slot, Key::StockPitch, Key::StockYaw, Key::StockRoll) * k;
    if (holding == HAND_OFF) // mirrored
    {
        turn.y = -turn.y;
        turn.z = -turn.z;
    }
    s.rot[holding] = hands::anglesFromVectors(cupDir, up) + turn;
}

// The other hand on a weapon `holding` carries off its handle (defined after carriedPose).
void applyCarried(hands::State& s, int holding, int helping);
void applyFixed(hands::State& s, const glm::vec3 (&originalRots)[2], int holding, int helping, int mode, int slot, bool holdingWeapon);

void applyHotspots(hands::State& s, const glm::vec3 (&originalRots)[2], int holding, int helping, int mode)
{
    const int  slot          = weapons::heldSlot(holding);
    const bool holdingWeapon = slot >= 0 && weaponId(holding) != widFist;

    if (holdingWeapon && static_cast<int>(weapons::value(slot, Key::TwoHMode)) == WPN_2H_SWORD)
    {
        applySword(s, originalRots, holding, helping, slot); // (held reversed: its blade line turned with it, bladeDirection)
        return;
    }
    // Held reversed (the flip grip, his note 2026-11-14: "I want to be able to still hold it two-handed even if the dagger is
    // flipped"): the hold worked out for the hand that would hold it upright as it is drawn (rot Rev: its grip hotspot where the
    // upright hold has it, the same aim and the same reach), then turned back into the holding hand's (Rev undone).
    // (Mirrored, flipgrip2: the turn that takes the upright hold's line to the mirrored grip's, view::twoHandTurn.)
    const glm::mat3 rev = holdingWeapon ? view::twoHandTurn(slot, holding) : glm::mat3{1.f};
    if (rev == glm::mat3{1.f})
    {
        applyFixed(s, originalRots, holding, helping, mode, slot, holdingWeapon);
        return;
    }
    const auto turned = [](const glm::vec3& rot, const glm::mat3& by)
    {
        const glm::mat3 b = hands::basisOf(rot) * by;
        return hands::anglesFromVectors(glm::normalize(b[0]), glm::normalize(b[2]));
    };
    glm::vec3 rots[2] = {originalRots[0], originalRots[1]};
    rots[holding]     = turned(rots[holding], rev);
    s.rot[holding]    = turned(s.rot[holding], rev);
    applyFixed(s, rots, holding, helping, mode, slot, holdingWeapon);
    s.rot[holding] = turned(s.rot[holding], glm::transpose(rev));
}

void applyFixed(hands::State& s, const glm::vec3 (&originalRots)[2], int holding, int helping, int mode, int slot, bool holdingWeapon)
{

    // Not a sword: no blade grip (bladeGrip would draw the helping hand along the whole weapon).
    th().grip[holding]         = GRIP_FOREGRIP;
    const glm::vec3 holdingPos = s.pos[holding];

    // The helping hand's grip point, in the holding hand's frame (mirrored for the off hand). A cup that aims
    // (Two-Handed Aim: the Widowmaker's front handle) is held by the palm: the line goes to it.
    const bool palmAims   = holdingWeapon && s.grip2HValid[holding] && s.grip2HPalm[holding] && !s.grip2HCup[holding];
    glm::vec3  helpingPos = palmAims ? hands::palmPoint(s, helping) : s.pos[helping];
    if (holdingWeapon)
    {
        glm::vec3 off = weapons::vec(slot, Key::TwoHOffsetX, Key::TwoHOffsetY, Key::TwoHOffsetZ);
        if (holding == HAND_OFF)
        {
            off.y = -off.y;
        }
        helpingPos += hands::redirect(off, originalRots[holding]);
    }

    const glm::vec3 handDiff = helpingPos - holdingPos;
    const glm::vec3 handDir  = safeNormalize(handDiff);

    glm::vec3 shoulderOffsets{vr_shoulder_offset_x.value, vr_shoulder_offset_y.value, vr_shoulder_offset_z.value};
    if (holding == HAND_OFF)
    {
        shoulderOffsets.y = -shoulderOffsets.y;
    }
    const glm::vec3 shoulder = body::chestAnchor(s, shoulderOffsets);
    const glm::vec3 averageDir = safeNormalize(glm::mix(handDiff, helpingPos - shoulder, vr_2h_virtual_stock_factor.value));

    glm::vec3 origDir, right, up;
    hands::angleVectors(originalRots[holding], origDir, right, up);

    // A cup that aims (palmAims): the line between the hands as it took hold, kept in the holding hand's frame (cupLine).
    // Its aim is the least turn keeping that line on the hands' line, as a free grip held as a foregrip: taking it never
    // jumps, and a handle below the barrel (the Widowmaker's front handle) aims along the barrel, not along the line.
    // Before it holds, its line is the hands' (it is taken anywhere a cup is). Any other grip's line is the aim's.
    const bool      lineKept = palmAims && th().cupLineSet[holding];
    const glm::vec3 lineAxis = lineKept   ? safeNormalize(hands::redirect(th().cupLine[holding], originalRots[holding]))
                               : palmAims ? handDir
                                          : origDir;
    // The aim that puts lineAxis on `line` (a grip's: `line` itself).
    const auto aimFor = [&](const glm::vec3& line) -> glm::vec3
    {
        if (!palmAims)
        {
            return line;
        }
        const float c = glm::dot(lineAxis, line);
        if (c < -0.9999f)
        {
            return origDir;
        }
        const glm::vec3 axis = glm::cross(lineAxis, line);
        return safeNormalize(glm::normalize(glm::quat{1.f + c, axis.x, axis.y, axis.z}) * origDir);
    };

    const int wpnMode = holdingWeapon ? static_cast<int>(weapons::value(slot, Key::TwoHMode)) : WPN_2H_FORBIDDEN;

    const bool useStock = glm::distance(shoulder, holdingPos) < vr_virtual_stock_thresh.value &&
                          mode == VR_2H_VIRTUAL_STOCK && wpnMode != WPN_2H_NO_VIRTUAL_STOCK;
    transition(th().stockTransition[holding], useStock, 5.f);

    const float handDist = glm::distance(holdingPos, helpingPos);

    // "Fixed" display mode (most guns): the hand must come to the weapon's foregrip, and may
    // then move a little further before letting go. Otherwise anywhere 5-25 units away.
    // Held, it may go further (its hotspot's Stickiness, and vr_2h_sticky*: more while swinging).
    const bool wasHeld   = th().shouldAim[holding];
    const bool fixedMode = holdingWeapon && s.grip2HValid[holding];
    const float gripDist = fixedMode ? glm::distance(s.grip2HPalm[holding] ? hands::palmPoint(s, helping) : s.pos[helping],
                                                     s.grip2H[holding]) -
                                           s.grip2HBias[holding]
                                     : 0.f;
    const float stick        = wasHeld ? stickinessOf(fixedMode ? s.grip2HSticky[holding] : 1.f) : 1.f;
    const float keep         = wasHeld ? foregripKeep * stick : foregripTake;
    const bool  goodDistance = fixedMode ? gripDist < keep : handDist > 5.f && handDist < 25.f;

    // Muzzles move with the firing animation, hence the margin.
    const float muzzleDist = s.muzzleValid[holding] ? glm::distance(holdingPos, s.muzzle[holding]) + 7.5f * stick : 0.f;
    const bool  beforeMuzzle = !s.muzzleValid[holding] || handDist <= muzzleDist;

    // (flatplay::punching: a flatscreen hand is always gripping, so a free hand on a grip lets go of it by its punch; the
    // mode's own clock, never running in a headset. And at a wall, halfway into the wall state: flatsight::wallLetGo.)
    const bool canGrab = client::grabbing(helping) && holdingWeapon && !twoHandsForbidden(slot) &&
                         helperFree(helping) && beforeMuzzle && !handpose::gunColliding(holding) &&
                         flatsight::wallLetGo(holding) < 0.5f && !flatLetsGo(holding, helping);
    // A cup (a two-handed pistol grip) is held wherever the hands point: it doesn't aim.
    const bool  cup     = fixedMode && s.grip2HCup[holding];
    const float dotNeed = wasHeld ? heldDot(vr_2h_angle_threshold.value, stick) : vr_2h_angle_threshold.value;
    // (Flatscreen play's two-handed melee stance, flatplay::melee2HShare: as a cup, the stance's pose puts the free hand on
    // the grip, the axe's up its handle, whatever the line from the holding hand's forward; applySword says the same.)
    const bool goodDot = cup || dotNeed <= -1.f || glm::dot(handDir, lineAxis) > dotNeed ||
                         flatplay::melee2HShare(holding) > 0.f ||
                         (flatplay::active() && poleWeapon(weapons::heldSlot(holding)));

    // A grip takes hold only closed on the weapon (the author: a fist moving onto a two-handed hotspot must not attach;
    // round 23 dropped the old way, vr_2h_grip_edge 0): its rising edge with the hand there then arms it, until it opens. Held, it keeps hold as before.
    if (!client::grabbing(helping))
    {
        th().gripArmed[helping] = false;
    }
    else if (th().grabStart[helping] == vr_gametime)
    {
        // (vr_attach_pull_button 0: a grip closed on the gun's attachment pulls it off (QC vr_attach.qc VR_Attach_Frame),
        // never the gun's grip too. 1, the default: the pull is the grip and B/Y, so a grip there is the gun's as ever.)
        glm::vec3  mount, tip;
        const bool onAttachment = !vr_attach_pull_button.value && view::drawnAttachment(holding, mount, tip) &&
                                  glm::distance(s.pos[helping], mount) <= vr_attach_pull_radius.value;
        th().gripArmed[helping] = goodDistance && goodDot && !onAttachment;
    }
    const bool edgeOk = wasHeld || th().gripArmed[helping];
    if (vr_debug_2h_grip.value && !wasHeld && canGrab && goodDistance && goodDot && !edgeOk &&
        !th().gripRefusedSaid[helping])
    {
        Con_Printf("2h grip: %s hand on the grip already closed: no hold\n", helping == HAND_MAIN ? "main" : "off");
    }
    th().gripRefusedSaid[helping] = !wasHeld && canGrab && goodDistance && goodDot && !edgeOk;
    th().shouldAim[holding]       = canGrab && goodDistance && goodDot && edgeOk;
    th().cupHeld[holding]         = th().shouldAim[holding] && fixedMode &&
                                    s.grip2HPalm[holding]; // (a cup hotspot itself: grip2HPalm)
    // A cup that aims, taken now: its line kept (the next frames aim by it, and it eases out by it once let go).
    if (!palmAims || (!th().shouldAim[holding] && th().aimTransition[holding] <= 0.f))
    {
        th().cupLineSet[holding] = false;
    }
    else if (th().shouldAim[holding] && !th().cupLineSet[holding])
    {
        th().cupLine[holding] = glm::vec3{glm::dot(handDiff, origDir), glm::dot(handDiff, right), glm::dot(handDiff, up)};
        th().cupLineSet[holding] = true;
    }
    const GripCheck gc{s,
                       holding,
                       helping,
                       wasHeld,
                       fixedMode,
                       gripDist,
                       keep,
                       stick,
                       handDist,
                       muzzleDist,
                       beforeMuzzle,
                       goodDistance,
                       dotNeed,
                       goodDot,
                       handDir,
                       lineAxis};
    printGripState(gc);
    reportWhyLetGo(gc);
    th().helpingHand[helping] = th().shouldAim[holding];
    transition(th().aimTransition[holding], th().shouldAim[holding], 5.f);

    const float t        = th().aimTransition[holding];
    const bool  cupStock = cup && vr_2h_cup_stock.value != 0.f;
    if (t <= 0.f || (cup && !cupStock))
    {
        th().stockTransition[holding] = 0.f;
        return;
    }
    if (cup)
    {
        aimCup(s, holding, slot, t, holdingPos, helpingPos, shoulder, origDir, up);
        return;
    }

    const glm::vec3 stockDir = glm::mix(aimFor(handDir), aimFor(averageDir), th().stockTransition[holding]);
    const glm::vec3 dir      = safeNormalize(glm::mix(origDir, stockDir, t));

    glm::vec3 angles = hands::anglesFromVectors(dir, up);

    // The weapon's two-handed turn, and its virtual stock's (Weapon Offsets > Virtual Stock: pitch up, yaw left, roll
    // right) as far as the stock is engaged; Quake's pitch is down.
    glm::vec3 offsets = weapons::vec(slot, Key::TwoHPitch, Key::TwoHYaw, Key::TwoHRoll) * t +
                        glm::vec3{-1.f, 1.f, 1.f} * weapons::vec(slot, Key::StockPitch, Key::StockYaw, Key::StockRoll) *
                            (t * th().stockTransition[holding]);
    if (holding == HAND_OFF) // mirrored
    {
        offsets.y = -offsets.y;
        offsets.z = -offsets.z;
    }
    s.rot[holding] = angles + offsets;
}

void applyHand(hands::State& s, const glm::vec3 (&originalRots)[2], int holding, int helping, int mode)
{
    th().cupHeld[holding] = false;
    // A weapon carried off its handle is not aimed, with one hand or two (the other hand may hold it too: applyCarried).
    if (carrying(holding))
    {
        th().shouldAim[holding]     = false;
        th().aimTransition[holding] = th().stockTransition[holding] = 0.f;
        applyCarried(s, holding, helping);
        return;
    }

    const int  slot          = weapons::heldSlot(holding);
    const bool holdingWeapon = slot >= 0 && weaponId(holding) != widFist;
    FreeGrip&  g             = th().freeGrips[holding];
    if (g.on && (!holdingWeapon || g.slot < 0))
    {
        endFree(holding, g.slot < 0 ? "it changed hands" : "the weapon left the hand", 0.f, 0.f);
    }
    // Held anywhere by the other hand: that grip alone (it never takes a hotspot while it holds).
    if (g.on && updateFree(s, originalRots, holding, helping, slot))
    {
        return;
    }
    // (A pole grip's weapon in VR: no hotspot takes the other hand, any place on it is the pole.)
    if (!(holdingWeapon && poleGrip(slot)))
    {
        applyHotspots(s, originalRots, holding, helping, mode);
    }
    else
    {
        th().shouldAim[holding] = false;
        transition(th().aimTransition[holding], false, 5.f);
        th().stockTransition[holding] = 0.f;
    }
    // Let go of: its turn of the aim eased out (as a hotspot's), unless a hotspot aims it now.
    if (!g.on && g.t > 0.f)
    {
        transition(g.t, false, 5.f);
        if (holdingWeapon && g.slot == slot && g.mode != FREE_SUPPORT && th().aimTransition[holding] <= 0.f)
        {
            const glm::quat from = glm::quat_cast(hands::basisOf(originalRots[holding]));
            s.rot[holding]       = anglesOfQuat(from * glm::slerp(glm::quat{1.f, 0.f, 0.f, 0.f}, g.turn, g.t));
        }
    }
    // The hotspots first; else, anywhere on it (where the other hand carried it, if this hand just took its handle).
    if (holdingWeapon &&
        (startRetake(s, originalRots, holding, helping, slot) || startFree(s, originalRots, holding, helping, slot)))
    {
        updateFree(s, originalRots, holding, helping, slot);
    }
}

// The other hand closing on a weapon's foregrip (a gun's, a sword's grip or blade, a weapon carried off its handle, a
// free grip): a short metal click from that hand (vr/phys/grab_metal1..3, the climbing hand's and the explosive
// box's grabs; on the hand's own channel, SND_CHAN_HAND: from the hand) at vr_2h_grip_sound, a little higher or lower
// each time (vr_snd_pitch_jitter), and a short pulse in it; letting go, the click at half that and no pulse. At most
// one every 0.25 s per hand (a grip held at the edge of its reach, taken and lost). `developer` prints each.
void gripFeedback(const hands::State& s)
{
    for (int h = 0; h < 2; h++)
    {
        const bool now = th().helpingHand[h];
        if (now == th().helpingWas[h])
        {
            continue;
        }
        th().helpingWas[h] = now;
        const float vol    = za::clamp(vr_2h_grip_sound.value, 0.f, 1.f) * (now ? 1.f : 0.5f);
        if (cl.time - th().gripClickLast[h] < 0.25 && th().gripClickLast[h] >= 0.0)
        {
            continue;
        }
        th().gripClickLast[h] = cl.time;
        Con_DPrintf("2h click: %s hand %s\n", h == HAND_MAIN ? "main" : "off", now ? "takes hold" : "lets go");
        if (now)
        {
            // (sysauditB2: the canonical buzz, whose mixed-seat guard keeps a desk seat's grip off the headset's controllers)
            haptics::pulse(h, 0.03f, 0.45f, 160.f);
        }
        if (vol <= 0.f || cl.viewentity <= 0)
        {
            continue;
        }
        static constexpr const char* clicks[3]{"vr/phys/grab_metal1.wav", "vr/phys/grab_metal2.wav", "vr/phys/grab_metal3.wav"};
        if (sfx_t* sfx = S_PrecacheSound(clicks[gripRng.getI(0, 2)]))
        {
            vec3_t      org{s.pos[h].x, s.pos[h].y, s.pos[h].z};
            const float pct = za::clamp(vr_snd_pitch_jitter.value, 0.f, 25.f) * 0.01f;
            S_StartSoundPitch(cl.viewentity,
                              h == HAND_MAIN ? SND_CHAN_HAND : SND_CHAN_HAND2,
                              sfx,
                              org,
                              vol,
                              1.f,
                              1.f + gripRng.getF(-pct, pct));
        }
    }
}

} // namespace

void apply(hands::State& s)
{
    // Two-Handed is the headset's (optfix, OPTIONS_AUDIT.md): flat play's two-handed holds follow its own stances and
    // keys whatever it says, Off included.
    const int mode = static_cast<int>(vr_2h_mode.value);
    if (mode == VR_2H_DISABLED && !flatplay::active())
    {
        reset();
        return;
    }

    th().frameDt  = th().lastTime >= 0.0 ? static_cast<float>(za::clamp(cl.time - th().lastTime, 0.0, 0.1)) : 0.f;
    th().lastTime = cl.time;

    // Sticky grips: the faster hand's speed (last frame's, m/s) makes a held grip stickier while it swings.
    const float speed = za::max(glm::length(s.vel[HAND_OFF]), glm::length(s.vel[HAND_MAIN]));
    const float from  = za::max(vr_2h_sticky_fast_from.value, 0.f);
    const float full  = za::max(vr_2h_sticky_fast_full.value, from + 0.01f);
    const float now   = za::clamp((speed - from) / (full - from), 0.f, 1.f);
    th().fastShare    = za::max(now, th().fastShare - th().frameDt / za::max(vr_2h_sticky_fast_hold.value, 0.01f));
    th().stickiness = za::max(vr_2h_sticky.value, 0.1f) * (1.f + za::max(vr_2h_sticky_fast.value, 0.f) * th().fastShare);

    const glm::vec3 originalRots[2]{s.rot[HAND_OFF], s.rot[HAND_MAIN]};
    th().helpingHand[HAND_OFF] = th().helpingHand[HAND_MAIN] = false;
    for (int h = 0; h < 2; h++)
    {
        const bool grab = client::grabbing(h);
        if (grab && !th().grabWas[h])
        {
            th().grabStart[h] = vr_gametime;
        }
        th().grabWas[h]    = grab;
        const int  id      = weaponId(h);
        const bool carried = carrying(h);
        if (id != th().heldWas[h] || carried != th().carriedWas[h])
        {
            if (th().heldWas[h] >= 0)
            {
                resetHolding(h, th().heldWas[h], id);
            }
            th().heldWas[h]    = id;
            th().carriedWas[h] = carried;
        }
        if (carried)
        {
            th().carryLast[h] = vr_gametime;
        }
    }
    applyHand(s, originalRots, HAND_MAIN, HAND_OFF, mode);
    applyHand(s, originalRots, HAND_OFF, HAND_MAIN, mode);
    gripFeedback(s);
}

bool aiming()
{
    // (Every free grip, whatever its mode, a carried weapon's too: two hands on it, for the spread, melee and the
    // parry; not a weapon with Two-Handed: Not Allowed. Only the hotspots aim by their Two-Handed Aim offsets.)
    const auto freeAims = [](int h)
    {
        const FreeGrip& g = th().freeGrips[h];
        return g.on && g.counts && g.t >= 0.5f;
    };
    // (Flatscreen: the free hand's punch lets go of the grip at once for the game, while its drawn hand eases off it.
    // The easing kept the two-handed bit on into the punch's throw, and QC took the punching hand for the one steadying
    // the gun (VR_Melee_Thing: no striking thing): the fist never landed, 2026-11-09.)
    const auto hotspotAims = [](int holding)
    {
        const int other = holding == HAND_MAIN ? HAND_OFF : HAND_MAIN;
        // (Nor a free hand that holds something, a prop, an item: the gun is one-handed, flatplay::holdsThing;
        // canGrab's held::handEmpty already says so for the hold itself.)
        return th().aimTransition[holding] >= 0.5f && !flatplay::punching(other) && !flatplay::shoving(other) &&
               !flatfgrab::busy(other) && !(flatplay::active() && flatplay::holdsThing(other));
    };
    return hotspotAims(HAND_OFF) || hotspotAims(HAND_MAIN) || freeAims(HAND_OFF) || freeAims(HAND_MAIN);
}

float transition(int hand)
{
    return th().aimTransition[hand];
}

float drawnTransition(int hand)
{
    return za::max(th().aimTransition[hand], flatsight::lookShare(1 - hand));
}

bool drawnHelping(int hand)
{
    return th().helpingHand[hand] || flatsight::lookShare(hand) > 0.f;
}

float stock(int hand)
{
    return th().aimTransition[hand] * th().stockTransition[hand];
}

bool helping(int hand)
{
    return th().helpingHand[hand];
}

bool forbidden(int hand)
{
    return twoHandsForbidden(weapons::heldSlot(hand));
}

bool swordHeld(int hand)
{
    const int slot = weapons::heldSlot(hand);
    return slot >= 0 && weaponId(hand) != widFist && static_cast<int>(weapons::value(slot, Key::TwoHMode)) == WPN_2H_SWORD;
}

bool onOtherWeapon(int hand)
{
    return vr_weapon_grab_anywhere.value != 0.f && hand >= 0 && hand < 2 && th().freeCandidate[hand];
}

bool flickAllowed(int holding)
{
    // One-handed always; with the other hand on it, only by a cup (a two-handed pistol grip, round the holding hand's
    // grip): not on its barrel, a foregrip or anywhere on it (NOTES.md vrfiringrange_2026-10-02_01-08-19), nor carried
    // off its handle.
    if (carrying(holding) || th().freeGrips[holding].on)
    {
        return false;
    }
    return !th().helpingHand[1 - holding] || th().cupHeld[holding];
}

bool bladeGrip(int hand)
{
    return th().aimTransition[hand] > 0.f && th().grip[hand] == GRIP_BLADE;
}

bool swordBlade(int slot, float& at, bool* shaft)
{
    if (shaft)
    {
        *shaft = false;
    }
    if (weapons::Hotspot h; bladeHotspot(slot, h) && h.pos.x > 0.f)
    {
        at = h.pos.x;
        return true;
    }
    // (flatparry2, his flat notes 2026-11-26: the ogres' hammer and mace, the fury's sword, the judicator's sword (its
    // Blade hotspot at share 0) had both hands on the handle in the guard: the free hand on the shaft near the head
    // instead, at vr_flat_parry_shaft_at, until a Blade hotspot of its own is set up.)
    const float fallback = za::clamp(vr_flat_parry_shaft_at.value, 0.f, 1.f);
    if (fallback <= 0.f || slot < 0 || static_cast<int>(weapons::value(slot, Key::TwoHMode)) != WPN_2H_SWORD)
    {
        return false;
    }
    at = fallback;
    if (shaft)
    {
        *shaft = true;
    }
    return true;
}

bool heldOffHandle(int holding)
{
    return holding >= 0 && holding < 2 && (th().freeGrips[holding].on || bladeGrip(holding));
}


bool bladeGripHand(const hands::State& s,
                   int                 hand,
                   const glm::vec3&    holderPos,
                   const glm::vec3&    holderRot,
                   glm::vec3&          pos,
                   glm::vec3&          rot)
{
    const int holding = 1 - hand;
    const int slot    = weapons::heldSlot(holding);
    if (!bladeGrip(holding) || !s.muzzleValid[holding] || slot < 0)
    {
        return false;
    }
    bladeGripOn(slot, holding, s.muzzle[holding], s.visualRot[holding], holderPos, holderRot, pos, rot);
    // Flatscreen play's guard (vr_flat_parry_blade_palm; his note 2026-11-23: the palm was up, under the blade): rolled
    // about the blade, its grip staying along it, to the palm down, the hand over it, its fingers pointing away from him
    // (his second note that day: they pointed back at him). A headset's hand keeps the tracked
    // hand's roll (the least turn above).
    if (flatplay::active() && vr_flat_parry_blade_palm.value != 0.f)
    {
        const glm::vec3 d = bladeDirection(slot, holding, s.visualRot[holding]);
        glm::vec3       f, r, u;
        hands::angleVectors(rot, f, r, u);
        const glm::vec3 palm = hand == HAND_OFF ? r : -r;
        // (flatfb1124, his note 2026-11-24: the free hand turned against the sword as he looked up or down: the holding
        // hand's pose rolls the blade with the look's pitch, while "down" was the world's.) Down is the holding hand's
        // own side nearest the look's down (its right, either way; the world's down looking level), so the free hand
        // keeps its turn on the blade whatever the pitch.
        if (flatplay::bladeAsked(holding))
        {
            glm::vec3 hf, hr, hu, vf, vr, vu;
            hands::angleVectors(holderRot, hf, hr, hu);
            hands::angleVectors({cl.viewangles[0], cl.viewangles[1], 0.f}, vf, vr, vu);
            // NOLINTNEXTLINE(clang-analyzer-security.ArrayBound): hand is 0..1
            th().bladeDown[hand] = glm::dot(hr, vu) > 0.f ? -hr : hr;
        }
        // NOLINTNEXTLINE(clang-analyzer-security.ArrayBound): hand is 0..1
        const glm::vec3 down = th().bladeDown[hand];
        const glm::vec3 p = palm - d * glm::dot(palm, d), want = down - d * glm::dot(down, d);
        if (glm::length(p) > 1e-3f && glm::length(want) > 1e-3f)
        {
            const glm::vec3 pn = glm::normalize(p), wn = glm::normalize(want);
            const float     c = za::clamp(glm::dot(pn, wn), -1.f, 1.f), sn = glm::dot(glm::cross(pn, wn), d);
            const auto      roll = [&](const glm::vec3& v)
            { return v * c + glm::cross(d, v) * sn + d * glm::dot(d, v) * (1.f - c); };
            const glm::vec3 onAxis = s.muzzle[holding] + d * glm::dot(pos - s.muzzle[holding], d);
            glm::vec3       at = roll(pos - onAxis), fingers = roll(f), up = roll(u);
            // The fingers away from him, over the blade (his note 2026-11-23: they pointed back at him): else the hand
            // turned a half turn about its palm's normal, end for end along the blade, the palm still down.
            glm::vec3 away = onAxis - s.head;
            away.z         = 0.f;
            if (flatplay::bladeAsked(holding))
            {
                th().bladeFingersTurned[hand] = glm::dot(fingers, away) < 0.f;
            }
            if (th().bladeFingersTurned[hand])
            {
                const auto half = [&](const glm::vec3& v) { return wn * (2.f * glm::dot(wn, v)) - v; };
                at              = half(at);
                fingers         = half(fingers);
                up              = half(up);
            }
            pos = onAxis + at;
            rot = hands::anglesFromVectors(fingers, up);
        }
    }
    return true;
}

void bladeGripOn(int              slot,
                 int              holding,
                 const glm::vec3& tip,
                 const glm::vec3& holderVisualRot,
                 const glm::vec3& holderPos,
                 const glm::vec3& holderRot,
                 glm::vec3&       pos,
                 glm::vec3&       rot)
{
    // The blade's axis, as drawn: through its tip, along its direction.
    const glm::vec3 d      = bladeDirection(slot, holding, holderVisualRot);
    const auto      onAxis = [&](const glm::vec3& p) { return tip + d * glm::dot(p - tip, d); };
    const auto      local  = [](const glm::vec3& v, const glm::vec3& angles)
    {
        glm::vec3 f, r, u;
        hands::angleVectors(angles, f, r, u);
        return glm::vec3{glm::dot(v, f), glm::dot(v, r), glm::dot(v, u)};
    };

    // How the holding hand holds it, in its own frame: the hand's origin off the blade's axis, and the
    // blade's direction. The helping hand is the other hand, drawn mirrored: the same grip, mirrored.
    glm::vec3 o = local(holderPos - onAxis(holderPos), holderRot);
    glm::vec3 g = local(d, holderRot);
    o.y         = -o.y;
    g.y         = -g.y;

    // The helping hand as tracked, turned (the least turn) until its grip lies along the blade, either
    // way round (the thumb towards the tip or towards the hilt).
    const glm::vec3 gw = safeNormalize(hands::redirect(g, rot));
    rot                = turnAngles(rot, gw, glm::dot(gw, d) >= 0.f ? d : -d);

    // Slid onto the blade where it holds it, between the hilt and the tip (or where its Blade hotspot ends: the
    // crowbar's short of its hook).
    float end = 0.95f;
    for (int i = 0; i < weapons::maxHotspots; i++)
    {
        if (const weapons::Hotspot h = weapons::hotspot(slot, i); h.type == weapons::HotspotType::Blade)
        {
            end = za::min(end, weapons::bladeTo(h));
            break;
        }
    }
    const float hilt = glm::dot(holderPos - tip, d); // negative
    // (Flatscreen play's guard: as near the holding hand as its pose puts it, a fist off it; the pose holds a long
    // blade's hotspot within vr_flat_parry_blade_reach, flatplay::bladePin. A quarter of the way up, the phantom
    // swordsman's sword still took the free hand off its wrist.)
    const float nearest = flatplay::bladeShare(holding) > 0.f ? za::min(hilt * 0.75f, hilt + bladeFlatFist) : hilt * 0.75f;
    const float along = za::clamp(glm::dot(pos - hands::redirect(o, rot) - tip, d),
                                  nearest,
                                  hilt * (1.f - za::max(0.26f, end)));
    pos               = tip + d * along + hands::redirect(o, rot);
}

void reset()
{
    for (int h = 0; h < 2; h++)
    {
        th().aimTransition[h] = th().stockTransition[h] = 0.f;
        th().shouldAim[h] = th().helpingHand[h] = false;
        th().grip[h]                            = GRIP_FOREGRIP;
        th().help[h]                            = HelpRecord{};
        th().carryWasOn[h] = th().carryPoseValid[h] = th().handleValid[h] = false;
        th().groundSpots[h]                                               = GroundSpot{};
        th().freeGrips[h]                                                 = FreeGrip{};
        th().freeCandidate[h] = th().grabWas[h] = false;
        th().candidateTime[h] = th().grabStart[h] = th().carryLast[h] = th().retakeFrom[h] = -1.0;
        th().gripLength[h]                                                                 = 0.f;
        th().heldWas[h]                                                                    = -1;
        th().carriedWas[h]                                                                 = false;
        th().helpingWas[h]                                                                 = false;
        th().poleSlides[h]                                                                 = PoleSlide{};
    }
    th().lastTime   = -1.0;
    th().fastShare  = 0.f;
    th().stickiness = 1.f;
}

namespace
{
// Forgotten when the client's state is cleared (vr_mem.hpp's resets): the two-handed grips.
// seat-shared: the reset hook (it resets the current seat's)
mem::Reset twohandClientStateReset{"twohand", mem::ResetEvent::ClientState, mem::ResetPhase::State, &reset};
} // namespace

bool carrying(int hand)
{
    const int flags = cl.stats[hand == HAND_MAIN ? protocol::STAT_QVR_WEAPONFLAGS : protocol::STAT_QVR_WEAPONFLAGS2];
    return weaponId(hand) != widFist && (flags & wpnFlagForegripCarried) != 0;
}

void recordHelp(const hands::State& s,
                int                 hand,
                const glm::vec3&    drawnPos,
                const glm::vec3&    drawnRot,
                const glm::vec3&    holderPos,
                const glm::vec3&    holderRot,
                bool                holderMirrored)
{
    const int   holder = 1 - hand;
    HelpRecord& r      = th().help[hand];
    const bool  going  = r.valid && vr_gametime - r.time < 0.1; // helping since the last frames
    r.time             = vr_gametime;
    if (going && !client::grabbing(holder))
    {
        return; // the holding hand let go: the pose at the release (it moves away before the server hands off)
    }
    r.valid          = true;
    r.holder         = relativeTo(s.pos[hand], s.rot[hand], holderPos, holderRot);
    r.holderMirrored = holderMirrored;
    r.drawnHand      = relativeTo(s.pos[hand], s.rot[hand], drawnPos, drawnRot);
    r.free           = freeHelping(hand);
}

namespace
{

// The pose a carrying hand carries by: taken when its carry begins, from its last help (if that was
// just now: the server hands off on the release, a few frames at most after the last help), or from the hotspot it was
// near on a weapon lying about (taken by it: vr_weapon_grab_hotspots), whichever is the later.
[[nodiscard]] const HelpRecord* carriedPose(int hand)
{
    const bool on = carrying(hand);
    if (on && !th().carryWasOn[hand])
    {
        const HelpRecord& ground  = th().groundSpots[hand].record;
        const HelpRecord& from    = ground.valid && (!th().help[hand].valid || ground.time > th().help[hand].time)
                                        ? ground
                                        : th().help[hand];
        th().carryPoseValid[hand] = from.valid && vr_gametime - from.time < 0.5;
        th().carryPose[hand]      = from;
        if (vr_debug_2h_grip.value && &from == &ground)
        {
            Con_Printf(th().groundSpots[hand].recordIndex == anywhereSpot
                           ? "2h grip: %s hand carries a weapon anywhere on it (%d), taken off the floor (%s)\n"
                           : "2h grip: %s hand carries a weapon by its hotspot %d, taken off the floor (%s)\n",
                       hand == HAND_MAIN ? "main" : "off",
                       th().groundSpots[hand].recordIndex,
                       th().carryPoseValid[hand] ? "posed" : "too late");
        }
    }
    th().carryWasOn[hand] = on;
    if (!on)
    {
        th().handleValid[hand] = false;
    }
    return on && th().carryPoseValid[hand] ? &th().carryPose[hand] : nullptr;
}

// The pose a weapon carried by `hand` is drawn from while the other hand holds it too: where both hands hold it.
[[nodiscard]] carry2h::Frame carriedInBoth(const hands::State& s, int hand)
{
    const BothFrames both = bothFrames(s, s.rot);
    return carry2h::solve(th().freeGrips[hand].hold, both.f);
}

void applyCarried(hands::State& s, int holding, int helping)
{
    FreeGrip&         g = th().freeGrips[holding];
    const HelpRecord* r = carriedPose(holding);
    if (!r)
    {
        endFree(holding, "nothing carried", 0.f, 0.f);
        return;
    }
    if (g.on && g.slot < 0)
    {
        const carry2h::Frame object   = carriedInBoth(s, holding);
        const float          off      = glm::distance(s.pos[helping], carry2h::onGrip(g.hold, object, helping).pos);
        const bool           gripping = client::grabbing(helping) && helperFree(helping);
        if (gripping && off <= freeKeep())
        {
            g.lastOn                  = vr_gametime;
            th().helpingHand[helping] = true;
            transition(g.t, true, 5.f);
            return;
        }
        // Let go: the carrying hand goes on carrying it where it is now, as it is drawn on it.
        const glm::vec3 objectRot = anglesOfQuat(object.rot);
        glm::vec3       drawnPos, drawnRot;
        fromRelative(object.pos, objectRot, g.carrier, drawnPos, drawnRot);
        th().carryPose[holding].holder    = relativeTo(s.pos[holding], s.rot[holding], object.pos, objectRot);
        th().carryPose[holding].drawnHand = relativeTo(s.pos[holding], s.rot[holding], drawnPos, drawnRot);
        th().carryPose[holding].free      = true;
        endFree(holding, gripping ? "distance" : "the grip let go", off, freeKeep());
        return;
    }
    g.on = false;
    transition(g.t, false, 5.f); // (let go of: its share in support eased out, as a hotspot's)
    // The other hand taking hold of it anywhere but its handle (which takes it back: HS_CARRIED_GRIP).
    if (!vr_weapon_grab_anywhere.value || !client::grabbing(helping) || !helperFree(helping) || carrying(helping) ||
        !candidate(helping) || !freshGrab(helping))
    {
        return;
    }
    glm::vec3 holderPos, holderRot, drawnPos, drawnRot;
    fromRelative(s.pos[holding], s.rot[holding], r->holder, holderPos, holderRot);
    fromRelative(s.pos[holding], s.rot[holding], r->drawnHand, drawnPos, drawnRot);
    g                         = FreeGrip{};
    g.on                      = true;
    g.mode                    = FREE_RIGID;
    g.slot                    = -1;
    g.counts                  = !twoHandsForbidden(weapons::heldSlot(holding));
    const BothFrames both     = bothFrames(s, s.rot);
    g.hold                    = carry2h::record(frameOf(holderPos, holderRot), both.f);
    g.carrier                 = relativeTo(holderPos, holderRot, drawnPos, drawnRot);
    g.lastOn                  = vr_gametime;
    th().helpingHand[helping] = true;
    if (vr_debug_2h_grip.value)
    {
        Con_Printf("2h grip: %s hand took the weapon the other hand carries (both hands hold it)\n",
                   helping == HAND_MAIN ? "main" : "off");
    }
}

} // namespace

bool carriedWeapon(const hands::State& s, int hand, HeldAs& out)
{
    const HelpRecord* r = carriedPose(hand);
    if (!r)
    {
        return false;
    }
    if (th().freeGrips[hand].on && th().freeGrips[hand].slot < 0)
    {
        const carry2h::Frame object = carriedInBoth(s, hand);
        out.pos                     = object.pos;
        out.rot                     = anglesOfQuat(object.rot);
    }
    else
    {
        fromRelative(s.pos[hand], s.rot[hand], r->holder, out.pos, out.rot);
    }
    out.mirrored = r->holderMirrored;
    return true;
}

bool carryingHand(const hands::State& s, int hand, glm::vec3& pos, glm::vec3& rot)
{
    const HelpRecord* r = carriedPose(hand);
    if (!r)
    {
        return false;
    }
    if (th().freeGrips[hand].on && th().freeGrips[hand].slot < 0)
    {
        const carry2h::Frame object = carriedInBoth(s, hand);
        fromRelative(object.pos, anglesOfQuat(object.rot), th().freeGrips[hand].carrier, pos, rot);
    }
    else
    {
        fromRelative(s.pos[hand], s.rot[hand], r->drawnHand, pos, rot);
    }
    return true;
}

void setFreeCandidate(int hand, bool on)
{
    th().freeCandidate[hand] = on;
    if (on)
    {
        th().candidateTime[hand] = vr_gametime;
    }
}

void armFlatGrip(int helping, bool armed)
{
    // Flatscreen play only (vr_flatsight.cpp): his hands are always gripping (vr_client.cpp's gripping), so the empty
    // hand the flat pose brings onto a grip has no press's rising edge to be taken on. This stands in for that press:
    // the frame it is armed is the frame the hand arrives on the grip, and nothing else here reads it differently --
    // applyHotspots' goodDistance, goodDot, the stickiness and the weapon's own setting decide the hold as they do for
    // a controller. A headset's gripArmed is its press's own, and is not touched.
    if (!flatplay::active() || helping < 0 || helping >= HAND_COUNT)
    {
        return;
    }
    th().gripArmed[helping] = armed;
}

bool poleGrip(int slot)
{
    return !flatplay::active() && poleWeapon(slot);
}

bool poleWeapon(int slot)
{
    return slot >= 0 && freeModeFor(slot) == FREE_POLE;
}

bool poleShift(int holding, float& along, glm::vec3& axis)
{
    if (holding < 0 || holding > 1 || za::abs(th().poleSlides[holding].along) < 0.01f)
    {
        return false;
    }
    along = th().poleSlides[holding].along;
    axis  = th().poleSlides[holding].axis;
    return true;
}

bool freeHelping(int hand)
{
    return th().helpingHand[hand] && th().freeGrips[1 - hand].on;
}

int freeMode(int holding)
{
    return th().freeGrips[holding].on ? th().freeGrips[holding].mode : -1;
}

float poleHelpShare(int hand)
{
    const FreeGrip& g = th().freeGrips[1 - hand];
    return freeHelping(hand) && g.mode == FREE_POLE ? za::clamp(g.t, 0.f, 1.f) : 0.f;
}

bool freeHand(int              hand,
              const glm::vec3& trackedPos,
              const glm::vec3& trackedRot,
              const glm::vec3& holderPos,
              const glm::vec3& holderRot,
              glm::vec3&       pos,
              glm::vec3&       rot)
{
    FreeGrip& g = th().freeGrips[1 - hand];
    if (!freeHelping(hand))
    {
        return false;
    }
    if (g.handPending)
    {
        g.hand        = relativeTo(holderPos, holderRot, trackedPos, trackedRot);
        g.handPoint   = g.point;
        g.handAlong   = th().poleSlides[1 - hand].along;
        g.handPending = false;
    }
    RelPose on = g.hand;
    if (g.mode == FREE_POLE)
    {
        // (Slid along the pole with the hand. vrspear: less the holding hand's own slide since -- the weapon, and the holding
        // hand's drawn place this is from (the view's drawnAs), are drawn moved back along the pole by it: poleShift --, so a
        // hand that keeps its place on the pole while the holding hand slides is drawn there, not slid along the pole twice.)
        on.pos += g.point - g.handPoint + g.axis * (th().poleSlides[1 - hand].along - g.handAlong);
        poleTurn(g, relativeTo(holderPos, holderRot, trackedPos, trackedRot), on);
    }
    fromRelative(holderPos, holderRot, on, pos, rot);
    return true;
}

int helpKind(int hand)
{
    const FreeGrip& g = th().freeGrips[1 - hand];
    if (th().helpingHand[hand])
    {
        return g.on ? 2 : 1;
    }
    return vr_gametime - g.lastOn < 0.2 ? 2 : 0;
}

bool freeGripPoint(const hands::State& s, int hand, glm::vec3& out, float& t)
{
    const FreeGrip& g = th().freeGrips[hand];
    if (!g.on)
    {
        return false;
    }
    t = g.t;
    if (g.slot >= 0)
    {
        out = s.pos[hand] + hands::redirect(g.point, s.rot[hand]); // (its place, as the weapon is aimed)
    }
    else
    {
        out = carry2h::onGrip(g.hold, carriedInBoth(s, hand), 1 - hand).pos;
    }
    return true;
}

float support(int hand)
{
    // The other hand on the weapon: a hotspot's grip (its aim transition) or anywhere on it (a free grip's, the carried
    // one's too), each blended in and, let go of, out the same way (5 a second); a hand holding something (a shell, a
    // magazine, a weapon of its own) never grips it (held::handEmpty). Both ease out once let go (applyHand,
    // applyCarried), so a release is as smooth as a hotspot's.
    return za::max(th().aimTransition[hand], th().freeGrips[hand].t);
}

void setCarriedHandle(int hand, const glm::vec3& pos, const glm::vec3* reversed)
{
    th().handleValid[hand]    = true;
    th().handle[hand]         = pos;
    th().handleReversed[hand] = reversed ? *reversed : pos;
}

void recordGroundSpot(
    int              hand,
    int              entity,
    int              index,
    const glm::vec3& trackedPos,
    const glm::vec3& trackedRot,
    const glm::vec3& holderPos,
    const glm::vec3& holderRot,
    bool             holderMirrored,
    const glm::vec3& drawnPos,
    const glm::vec3& drawnRot)
{
    GroundSpot& g           = th().groundSpots[hand];
    g.entity                = entity;
    g.index                 = index;
    g.recordIndex           = index;
    g.record.valid          = true;
    g.record.time           = vr_gametime;
    g.record.holder         = relativeTo(trackedPos, trackedRot, holderPos, holderRot);
    g.record.holderMirrored = holderMirrored;
    g.record.drawnHand      = relativeTo(trackedPos, trackedRot, drawnPos, drawnRot);
    g.record.free           = index == anywhereSpot;
}

bool carriedHandle(int hand, glm::vec3& out)
{
    if (!carrying(hand) || !th().handleValid[hand])
    {
        return false;
    }
    out = th().handle[hand];
    return true;
}

void clearGroundSpot(int hand)
{
    // (The record stays: the carry that begins as the server takes the weapon, a frame or two on, still takes it.)
    th().groundSpots[hand].entity = 0;
    th().groundSpots[hand].index  = -1;
}

int groundSpot(int hand, int entity)
{
    const GroundSpot& g = th().groundSpots[hand];
    // (Seen this frame or the last few: the server runs before the view in a frame.)
    return entity > 0 && g.entity == entity && g.index >= 0 && vr_gametime - g.record.time < 0.25 ? g.index + 1 : 0;
}

void groundSpotNow(int hand, int& entity, int& index)
{
    entity = 0;
    index  = -1;
    if ((hand == 0 || hand == 1) && groundSpot(hand, th().groundSpots[hand].entity) > 0)
    {
        entity = th().groundSpots[hand].entity;
        index  = th().groundSpots[hand].index;
    }
}

void updateHotspots(hands::State& s)
{
    for (int hand = 0; hand < 2; hand++)
    {
        const int other = 1 - hand;
        if (held::handEmpty(hand) && carrying(other) && th().handleValid[other] &&
            za::min(glm::distance(s.pos[hand], th().handle[other]),
                    glm::distance(s.pos[hand], th().handleReversed[other])) < carriedGripRadius)
        {
            s.hotspot[hand] = body::HS_CARRIED_GRIP;
        }
        // On the other gun's magazine (immersive reloading; the view's last frame: nearer it than the carried gun's
        // handle, the held gun's other grips): gripping there holds it (QC vr_reload.qc).
        if (s.onMagazine[hand] && held::handEmpty(hand))
        {
            s.hotspot[hand] = body::HS_MAGAZINE;
        }
    }
}

} // namespace qvr::twohand
