// vr_physics.cpp -- server-side Quake VR physics: hand and weapon touches, teleport,
// room-scale movement, head-relative movement, swimming, the second think timer and touch rules.
//
// The touches, the second think timer and the touch rules are inactive unless the server runs
// Quake VR progs; the movement works with any progs (and moves a mod's shots to the gun).

#include "q_types.h"
#include "vr_clientprefs.hpp"
#include "vr_hand.hpp"
#include "vr_box3d.hpp"
#include "vr_climb.hpp"
#include "vr_flatpress.hpp"
#include "vr_moveguard.hpp"
#include "vr_netmove_server.hpp"
#include "cvars/vr_cvars_agrunt.hpp"
#include "cvars/vr_cvars_body.hpp"
#include "cvars/vr_cvars_debug.hpp"
#include "cvars/vr_cvars_misc_c.hpp"
#include "cvars/vr_cvars_misc_g.hpp"
#include "cvars/vr_cvars_misc_i.hpp"
#include "cvars/vr_cvars_misc_s.hpp"
#include "cvars/vr_cvars_misc_t.hpp"
#include "cvars/vr_cvars_prop.hpp"
#include "cvars/vr_cvars_weapon.hpp"
#include "tunables/vr_tunables_agrunt.hpp"
#include "tunables/vr_tunables_misc_c.hpp"
#include "tunables/vr_tunables_misc_p.hpp"
#include "tunables/vr_tunables_reload.hpp"
#include "tunables/vr_tunables_weight.hpp"
#include "vr_disarmhull.hpp"
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/mat3x3.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/matrix.hpp>
#include <glm/trigonometric.hpp>
#include "q_limits.h"
#include "sys.h"
#include "common.h"
#include "zone.h"
#include "mathlib.h"
#include "cvar.h"
#include "cmd.h"
#include "pr_comp.h"
#include "progs.h"
#include "vr_entclass.hpp"
#include "vr_fallencam.hpp"
#include "server.h"
#include "console.h"
#include "gl_model.h"
#include "world.h"
#include "host.h"
#include "Zancle/Base/IntTypes.hpp"
#include "vr_engine_server.hpp"
#include "vr_profile.h"
#include "vr_grab.hpp"
#include "vr_physics.hpp"
#include "vr_physics_internal.hpp"
#include "vr_mem.hpp"
#include "vr_agarmor.hpp"
#include "vr_held.hpp"
#include "vr_hull.hpp"
#include "vr_brushes.hpp"
#include "vr_geomod.hpp"
#include "vr_geomod_net.hpp"
#include "vr_map_resources.hpp"
#include "vr_progs.hpp"
#include "vr_modelmetadata.hpp"
#include "vr_move.hpp"
#include "vr_server.hpp"
#include "vr_portals.hpp"
#include "vr_protocol.hpp"
#include "vr_teleport_aim.hpp"
#include "vr_units.hpp"
#include "vr_grip_geometry.hpp"
#include "vr_profile.hpp"
#include "vr_tracy.h"

#include "Zancle/Algorithm/Find.hpp"
#include "Zancle/Algorithm/Sort.hpp"
#include "Zancle/Algorithm/Unique.hpp"
#include "Zancle/Base/GetArraySize.hpp"
#include "Zancle/Base/IsFinite.hpp"
#include "Zancle/Base/Limits.hpp"
#include "Zancle/Base/Memcmp.hpp"
#include "Zancle/Base/Memcpy.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Container/Array.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Floor.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"
#include "vr_geom.hpp"
#include "vr_api_core.h"
#include "vr_api_host.h"
#include "vr_api_progs.h"
#include "vr_api_phys.h"
#include "vr_api_content.h"

#include <stdlib.h>

using namespace qvr;
using namespace qvr::progs;
using namespace qvr::physics::detail;

namespace
{

// The game code's constants (plain numbers in Quake/game).
constexpr int   FL_EASYHANDTOUCH    = 8192;
constexpr int   VRBITS0_TELEPORTING = 1 << 0;
constexpr float HAND_OFF            = 0.f;
constexpr float HAND_MAIN           = 1.f;
constexpr float HAND_FAKE           = 2.f; // body touch standing in for a hand

constexpr float handHalfSize       = 2.5f;
constexpr float easyHandTouchBonus = 4.5f;

// Whether `player`'s hands come from real tracking (see QVR_BUTTON_HANDSTRACKED).
[[nodiscard]] bool handsTracked(edict_t* player)
{
    const VrMove* move = server::clientMove(player);
    return move && (move->buttons & protocol::QVR_BUTTON_HANDSTRACKED);
}

[[nodiscard]] bool boxesOverlap(const glm::vec3& aMin, const glm::vec3& aMax, const glm::vec3& bMin, const glm::vec3& bMax)
{
    return aMin.x <= bMax.x && aMax.x >= bMin.x && aMin.y <= bMax.y && aMax.y >= bMin.y && aMin.z <= bMax.z &&
           aMax.z >= bMin.z;
}

[[nodiscard]] bool absBoxesOverlap(edict_t* a, edict_t* b)
{
    return boxesOverlap(vec(a->v.absmin), vec(a->v.absmax), vec(b->v.absmin), vec(b->v.absmax));
}

[[nodiscard]] float handTouchBonus(edict_t* target)
{
    return hasFlag(target, FL_EASYHANDTOUCH) ? easyHandTouchBonus : 0.f;
}

// Whether `player`'s hand `which` touches `target`: an object that can be carried or pulled by its fist against the
// thing's drawn surface (held::grabTouch: the palm and the curled fingers, not a point ahead of the hand); anything else
// by the hand's box against the entity's box (and the easy-touch bonus).
// A thing a hand carries (VR_Carry_Setup's hand touch) that can't be force-grabbed: the explosive boxes.
[[nodiscard]] bool carried(edict_t* target)
{
    return progs::handCarried(target);
}

// vr_debug_carry 2: a hand's box touching a carried thing (no fist push, another player's hand): how far its fist is
// from the thing's drawn surface.
void debugBoxTouch(edict_t* target, edict_t* player, int which)
{
    const int             hand = which == HAND_OFF ? 0 : 1;
    za::Vector<glm::vec4> spheres;
    held::fistInWorld(player,
                      hand,
                      fieldVec(player, hand == 0 ? f().offhandpos : f().handpos),
                      fieldVec(player, hand == 0 ? f().offhandrot : f().handrot),
                      spheres);
    held::FistContact c;
    const bool        found = held::fistContact(target, spheres, 64.f, c);
    Con_Printf("grab: %s hand, %s: the hand's box touches its box; the fist %.2f cm from its surface\n",
               hand == 0 ? "off" : "main",
               PR_GetString(target->v.classname),
               found ? c.gap / units::metresToUnits() * 100.f : 999.f);
}

// A weapon lying about or flying (QC's thrown_weapon: dropped, thrown, a monster's, one placed in a map).
[[nodiscard]] bool thrownWeapon(edict_t* target)
{
    return entclass::is(target, entclass::Kind::ThrownWeapon);
}

// Such a weapon is also taken where the fist meets its drawn shape: its box is a small cube round
// its handle (its origin), so a crowbar or a sword lying on the floor could be taken only by its handle, not by its bar
// or blade.
[[nodiscard]] bool weaponByFist(edict_t* target)
{
    return thrownWeapon(target);
}

// An armed monster's weapon in its hand (QC vr_armedgrunt.qc VR_AG_MakeProp): taken (a tug-of-war, or at once) only by
// the fist on its drawn shape (vr_agrunt_grab_slack), never by its box (a 20-unit cube round its grip: a hand on the
// monster's arm or chest, or swung past it, took it; the author's note vrtesthall_2026-10-24_01-10-14).
[[nodiscard]] bool armedWeapon(edict_t* target)
{
    return entclass::is(target, entclass::Kind::AgWeapon);
}

// The armed monster holding `weapon` when it is a living ragdoll (staggering, down, in the physical tug: every
// knockdown's active ragdoll); nullptr otherwise.
[[nodiscard]] edict_t* armedRagdollOwner(edict_t* weapon)
{
    if (!weapon->v.owner)
    {
        return nullptr;
    }
    edict_t* g = PROG_TO_EDICT(weapon->v.owner);
    return !g->free && g->v.health > 0.f && box3d::isRagdoll(NUM_FOR_EDICT(g)) ? g : nullptr;
}

// How far (units) a fist may be from an armed monster's weapon's drawn surface and still take it: vr_carry_grab_bias,
// vr_agrunt_grab_slack and vr_agrunt_grab_leniency; on a living ragdoll at least vr_agrunt_rag_grab_weapon (the weapon
// wins over the limb beside it: the grab query's arbitration, vr_grab.hpp; his note of 2026-10-30, "the grab does not
// register on the held weapon" of an active ragdoll: a fist 5-8 cm off it took the arm).
[[nodiscard]] float armedAllowance(edict_t* weapon)
{
    const float m2u     = units::metresToUnits();
    const float slack   = (vr_agrunt_grab_slack.value + za::max(vr_agrunt_grab_leniency.value, 0.f)) * 0.01f * m2u;
    const float allowed = vr_carry_grab_bias.value * 0.01f * m2u + slack;
    if (!armedRagdollOwner(weapon))
    {
        return allowed;
    }
    return za::max(allowed, za::max(vr_agrunt_rag_grab_weapon.value, 0.f) * 0.01f * m2u);
}

// How far up an armed humanoid's forearm from its hand still counts as the hand, units.
[[nodiscard]] float wristSlack()
{
    return za::max(vr_agrunt_wrist.value, 0.f) * 0.01f * units::metresToUnits();
}

// The hands' grabs' buffers (the server's frame: the main thread).
struct PhysicsScratch
{
    za::Vector<glm::vec4> armedFist; // handOn's: the fist's spheres in the world, on an armed monster's weapon
    auto                  members()
    {
        return mem::list(armedFist);
    }
};
mem::Scratch<PhysicsScratch> physicsScratch{"physics grabs"};

// An armed monster's weapon as drawn lags the server's by about a frame (the client draws the last place it was sent,
// the hand's place reaches the server a frame later), and a swung blade or a gun turned with its holder moves 5-20 cm a
// frame: the fist is also measured against the weapon's places the frames before (QC VR_AG_PropWas,
// vr_agrunt_grab_sweep of them) and midway to each, the least gap kept (the vrragtriggers_2026-10-27 notes: "I put my
// hand on it and grab: sometimes nothing happens"). Its own place is put back after. A place farther than sweepFarthest
// from the next is a jump (onto a ragdoll's limb, a teleport), not a move: the sweep stops there.
constexpr float sweepFarthest = 32.f; // units

[[nodiscard]] float angleStep(float d)
{
    return d - 360.f * za::floor((d + 180.f) / 360.f);
}

// The fist (physicsScratch.armedFist) against an armed monster's weapon: its volume, the hull of its drawn triangles
// where it is drawn (disarmhull::weapon; the same hull a shot, a strike and a body blow read), the gap of the nearest
// of the fist's spheres (inside it: under 0). A grab stops at the first contact. The debug reading needs the
// nearest gap even for a miss. No hull (nothing drawn): its
// triangles at the server's place (held::fistGap). `surface` false: nothing to measure.
[[nodiscard]] float armedFistGap(edict_t* weapon, float within, float allowed, bool reading, bool& surface)
{
    const float stopAt = reading ? -1e30f : allowed;
    surface            = true;
    disarmhull::Placed placed;
    if (disarmhull::weapon(weapon, placed))
    {
        return disarmhull::spheresGap(placed, physicsScratch.armedFist, stopAt, !reading);
    }
    return held::fistGap(weapon, physicsScratch.armedFist, within, surface, stopAt);
}

// Where the fist (physicsScratch.armedFist) is on armed weapon `w` and the arms of the humanoid holding it: how far its
// middle is from `w`, from the nearest of the hands on `w` and from the nearest forearm (none drawn: ZA_FLOAT_MAX), and
// its nearest sphere from that hand. By its middle: a fist is wide enough to touch a hand from halfway up the forearm.
struct FistOnArms
{
    float weapon{ZA_FLOAT_MAX};
    float hand{ZA_FLOAT_MAX};
    float forearm{ZA_FLOAT_MAX};
    float handTouch{ZA_FLOAT_MAX};
};
[[nodiscard]] FistOnArms fistOnArms(edict_t* w)
{
    constexpr float onGrip = 4.f; // units: a hand this near the weapon's grip holds it (as ragdollWeaponHold's)
    FistOnArms      out;
    edict_t* const  holder = PROG_TO_EDICT(w->v.owner);
    const int       side   = fieldFloatOr(w, f().vr_ag_left, 0.f) != 0.f ? 1 : 0;
    const glm::vec3 grip   = vec(w->v.origin);
    glm::vec3       middle{0.f};
    for (const glm::vec4& s : physicsScratch.armedFist)
    {
        middle += glm::vec3{s} / static_cast<float>(physicsScratch.armedFist.size());
    }
    if (disarmhull::Placed placed; disarmhull::weapon(w, placed))
    {
        out.weapon = disarmhull::gap(placed, middle, middle, 0.f);
    }
    for (int s = 0; s < 2; s++)
    {
        disarmhull::HandPlaced arm;
        if (!disarmhull::hand(holder, s, arm))
        {
            continue;
        }
        if (arm.part[1].hull)
        {
            out.forearm = za::min(out.forearm, disarmhull::gap(arm.part[1], middle, middle, 0.f));
        }
        if (arm.part[0].hull && (s == side || disarmhull::gap(arm.part[0], grip, grip, 0.f) <= onGrip))
        {
            out.hand      = za::min(out.hand, disarmhull::gap(arm.part[0], middle, middle, 0.f));
            out.handTouch = za::min(out.handTouch,
                                    disarmhull::spheresGap(arm.part[0], physicsScratch.armedFist, -ZA_FLOAT_MAX));
        }
    }
    return out;
}

[[nodiscard]] float sweptFistGap(edict_t* target, float allowed, bool reading)
{
    const FieldOffsets& fo = f();
    if (fo.vr_ag_was_o1 < 0 || fo.vr_ag_was_a1 < 0 || fo.vr_ag_was_o2 < 0 || fo.vr_ag_was_a2 < 0 || fo.vr_ag_was_n < 0)
    {
        return ZA_FLOAT_MAX;
    }
    const int       frames = za::min(za::min(static_cast<int>(vr_agrunt_grab_sweep.value), 2),
                                     static_cast<int>(fieldFloatOr(target, fo.vr_ag_was_n, 0.f)));
    const glm::vec3 keepO = vec(target->v.origin), keepA = vec(target->v.angles);
    // (the drawn hull carried back by the server's own moves since: drawn = now's server place * offset, then = its
    // place then * the same offset)
    disarmhull::Placed now;
    if (disarmhull::weapon(target, now))
    {
        const glm::mat3 nowAxes = held::axesFromAngles(target->v.angles, false);
        const glm::mat3 offAxes = glm::transpose(nowAxes) * now.axes;
        const glm::vec3 offAt   = glm::transpose(nowAxes) * (now.origin - keepO);
        glm::vec3       prevO = keepO, prevA = keepA;
        float           best = ZA_FLOAT_MAX;
        for (int k = 0; k < frames && best > allowed; k++)
        {
            const glm::vec3 o = fieldVec(target, k == 0 ? fo.vr_ag_was_o1 : fo.vr_ag_was_o2);
            const glm::vec3 a = fieldVec(target, k == 0 ? fo.vr_ag_was_a1 : fo.vr_ag_was_a2);
            if (glm::distance(o, prevO) > sweepFarthest)
            {
                break;
            }
            for (const float t : {0.5f, 1.f})
            {
                float at[3];
                for (int i = 0; i < 3; i++)
                {
                    at[i] = prevA[i] + angleStep(a[i] - prevA[i]) * t;
                }
                const glm::mat3    thenAxes = held::axesFromAngles(at, false);
                disarmhull::Placed then     = now;
                then.axes                   = thenAxes * offAxes;
                then.origin                 = glm::mix(prevO, o, t) + thenAxes * offAt;
                best = za::min(best, disarmhull::spheresGap(then, physicsScratch.armedFist, allowed, !reading));
                if (best <= allowed)
                {
                    break;
                }
            }
            prevO = o;
            prevA = a;
        }
        return best;
    }
    const auto place = [target](const glm::vec3& o, const glm::vec3& a)
    {
        for (int i = 0; i < 3; i++)
        {
            target->v.origin[i] = o[i];
            target->v.angles[i] = a[i];
        }
    };
    glm::vec3 prevO = keepO, prevA = keepA;
    float     best = ZA_FLOAT_MAX;
    for (int k = 0; k < frames && best > allowed; k++)
    {
        const glm::vec3 o = fieldVec(target, k == 0 ? fo.vr_ag_was_o1 : fo.vr_ag_was_o2);
        const glm::vec3 a = fieldVec(target, k == 0 ? fo.vr_ag_was_a1 : fo.vr_ag_was_a2);
        if (glm::distance(o, prevO) > sweepFarthest)
        {
            break;
        }
        for (const float t : {0.5f, 1.f})
        {
            glm::vec3 at{0.f};
            for (int i = 0; i < 3; i++)
            {
                at[i] = prevA[i] + angleStep(a[i] - prevA[i]) * t;
            }
            place(glm::mix(prevO, o, t), at);
            bool surface = true;
            best         = za::min(best,
                                   held::fistGap(target,
                                                 physicsScratch.armedFist,
                                                 za::max(allowed, 0.25f * units::metresToUnits()),
                                                 surface,
                                                 allowed));
            if (best <= allowed)
            {
                break;
            }
        }
        prevO = o;
        prevA = a;
    }
    place(keepO, keepA);
    return best;
}

// A fist close enough to armed weapon `w` to take it is on its holder's forearm instead (a hold on that limb): not
// touching the weapon (nor where it was the frames before), and nearer to the forearm than to it and to the hand on it,
// by more than the wrist (vr_agrunt_wrist).
[[nodiscard]] bool fistOnForearm(edict_t* w)
{
    if (physicsScratch.armedFist.empty())
    {
        return false;
    }
    const FistOnArms at = fistOnArms(w);
    if (at.forearm + wristSlack() >= za::min(at.weapon, at.hand))
    {
        return false;
    }
    bool surface = true;
    return armedFistGap(w, 0.25f * units::metresToUnits(), 0.f, false, surface) > 0.f && sweptFistGap(w, 0.f, false) > 0.f;
}

// Whether `player`'s hand `h` (0 off, 1 main) grips (QVR_VRBITS0_*HAND_GRABBING) or has just pressed its grip (QC
// VR_HandGrabUtil_StartedHandGrabbing's 0.125 s: the tests press it so): a grab's time.
[[nodiscard]] bool gripStarted(edict_t* player, int h)
{
    constexpr int grabBit[2] = {1 << 1, 1 << 3};
    if (f().vrbits0 >= 0 && (static_cast<int>(fieldFloat(player, f().vrbits0)) & grabBit[h]) != 0)
    {
        return true;
    }
    const float grab  = fieldFloatOr(player, h == 0 ? f().offhand_lastgrabtime : f().mainhand_lastgrabtime, -1.f);
    const float letGo = fieldFloatOr(player, h == 0 ? f().offhand_lastreleasetime : f().mainhand_lastreleasetime, -1.f);
    const double now  = qcvm->time;
    return grab > 0.f && now < grab + 0.125 && now > letGo && letGo + 0.125 <= grab;
}

// A weapon at rest on something (on the floor, a crate, stuck in a wall), not in the air: resting (FL_ONGROUND, or not
// moving at all) or barely moving (lyingSpeed: a gun lying as a Box3D prop is awake, not FL_ONGROUND, while the closing
// hand nudges it, and slid off the fist that would take it: the author's note of 2026-10-08, "very hard to grab guns by
// the main handle while they're in prop form"), with something solid under its handle within lyingFloorReach units (a
// test's weapon left floating with no gravity rests, in the air).
constexpr float lyingFloorReach = 8.f;
constexpr float lyingSpeed      = 100.f; // units/s (a thrown or dropped weapon in flight is far faster)
constexpr float wornPackPalm    = 3.5f;  // cm: the palm's sphere where no fist is known (vr_foegrab.cpp palmRadiusCm)

[[nodiscard]] bool lyingWeapon(edict_t* target)
{
    if (static_cast<int>(target->v.movetype) == MOVETYPE_NONE)
    {
        return true;
    }
    // loosegun: on a corpse's limbs, as on the floor (the trace below doesn't see the Box3D limbs, and they jostle it
    // past lyingSpeed: its slack flipped frame to frame between the lying one, the in-air catch's and none).
    if (box3d::restsOnRagdoll(NUM_FOR_EDICT(target)))
    {
        return true;
    }
    if (!hasFlag(target, FL_ONGROUND) && glm::length(vec(target->v.velocity)) > lyingSpeed)
    {
        return false;
    }
    vec3_t start, end, zero{0.f, 0.f, 0.f};
    VectorCopy(target->v.origin, start);
    VectorCopy(target->v.origin, end);
    end[2] -= lyingFloorReach;
    return SV_Move(start, zero, zero, end, MOVE_NORMAL, target).fraction < 1.f;
}

// How far past a hand's reach (units) a weapon's handle may be for its drawn shape to be under the hand: a sword's length.
constexpr float weaponDrawnReach = 48.f;

// The touch stage of the grab query (vr_grab.hpp): a provider per kind of thing a hand's .handtouch may take, tried in
// their order of precedence; the first that claims a thing decides whether the hand is on it (Pass: the next that
// claims it decides, a weapon a fist with no jointed model tests by its box).
enum class TouchAnswer : za::U8
{
    No,
    Yes,
    Pass,
};

struct TouchProvider
{
    grab::Kind kind;
    bool (*claims)(edict_t* target, edict_t* player);
    TouchAnswer (*on)(edict_t* target, edict_t* player, int which, grab::Candidate& out);
};

[[nodiscard]] int handPosField(int which)
{
    return which == HAND_OFF ? f().offhandpos : f().handpos;
}

[[nodiscard]] TouchAnswer answer(bool on)
{
    return on ? TouchAnswer::Yes : TouchAnswer::No;
}

// A ragdoll: a hand on one of its limbs (its box is round all of them).
[[nodiscard]] bool claimsRagdoll(edict_t* target, edict_t*)
{
    return box3d::isRagdoll(NUM_FOR_EDICT(target));
}

[[nodiscard]] grab::Candidate touchQuery(edict_t* target, edict_t* player, int which);
[[nodiscard]] bool            handsReach(edict_t* ent, edict_t* target);

// How many times a corpse's limb under a hand yielded to a gun (corpseYields: the tests' reading).
int corpseYieldCount = 0; // seat-shared: the server's grab, one count for all its players

// loosegun: whether hand `which` of `player`, its touch on the loose weapon (thrown_weapon) `gun` (touchQuery: the fist
// on its drawn shape with its usual slack, or it resting on the hand), takes it now: QC wpnthrow_hand_takes, the test
// its own take (wpnthrow_handtouch_ent_hand) makes after that touch (the run, a free hand, the grip just closed). The
// VM's self, other, parameters and return are kept (a builtin may be asking the touch).
[[nodiscard]] bool looseGunTakes(edict_t* gun, edict_t* player, int which)
{
    const func_t fn = progs::bindings().LooseGunTakes;
    if (!fn)
    {
        return false;
    }
    constexpr int kept = 4 * 3; // OFS_RETURN and OFS_PARM0..2: four vectors
    float         keep[kept];
    float* const  vm = &G_FLOAT(OFS_RETURN);
    for (int i = 0; i < kept; i++)
    {
        keep[i] = vm[i];
    }
    const int oldSelf      = pr_global_struct->self;
    const int oldOther     = pr_global_struct->other;
    pr_global_struct->self = EDICT_TO_PROG(qcvm->edicts);
    pr_global_struct->time = qcvm->time;
    G_INT(OFS_PARM0)       = EDICT_TO_PROG(gun);
    G_INT(OFS_PARM1)       = EDICT_TO_PROG(player);
    G_FLOAT(OFS_PARM2)     = static_cast<float>(which);
    PR_ExecuteProgram(fn);
    const bool takes        = G_FLOAT(OFS_RETURN) != 0.f;
    pr_global_struct->self  = oldSelf;
    pr_global_struct->other = oldOther;
    for (int i = 0; i < kept; i++)
    {
        vm[i] = keep[i];
    }
    return takes;
}

// corpsegrip (his answer 2026-12-07: "Prefer the gun when both are under the hand, but don't make it too lenient"): a
// gun under hand `which` whose own take takes it this frame, nullptr none: one a dead monster still holds (QC
// VR_AG_DeathGunGrab: its touch test, touchQuery) or a loose one (thrown_weapon) let go of on or against the corpse
// (loosegun: looseGunTakes, the very test its touch makes). Exactly the gun's own test, so no gun is taken from farther
// than without a corpse under it. (A living armed ragdoll's weapon is ragdollgrab's own arbitration: armedWeaponOver.)

[[nodiscard]] edict_t* gunUnderHand(edict_t* corpse, edict_t* player, int which)
{
    const glm::vec3 hand = fieldVec(player, handPosField(which));
    const glm::vec3 reach{handHalfSize + easyHandTouchBonus + weaponDrawnReach};
    const float     lo[3] = {hand.x - reach.x, hand.y - reach.y, hand.z - reach.z};
    const float     hi[3] = {hand.x + reach.x, hand.y + reach.y, hand.z + reach.z};
    // (gemrev4 low: room for every edict, as armedWeaponOver: a fixed 64 could leave out the gun in a pile of gibs,
    // shells and corpses)
    const int mark  = Temp_Mark(); // (the temporary stack: zone.h)
    const int space = qcvm->num_edicts;
    edict_t** list  = static_cast<edict_t**>(Temp_Alloc(space * sizeof(edict_t*)));
    int       found = 0;
    SV_AreaEdictsUnordered(lo, hi, list, &found, space);
    edict_t* best     = nullptr;
    float    bestDist = 0.f;
    for (int i = 0; i < found; i++)
    {
        edict_t* w = list[i];
        if (w == corpse || w->free || solidOf(w) == SOLID_NOT || !fieldFunc(w, f().handtouch))
        {
            continue;
        }
        const bool deadOwners = armedWeapon(w) && w->v.owner && PROG_TO_EDICT(w->v.owner)->v.health <= 0.f;
        const bool loose      = thrownWeapon(w);
        if (!deadOwners && !loose)
        {
            continue;
        }
        if (!handsReach(player, w) || w->v.absmin[2] > hull::heldReachTop(player))
        {
            continue; // (not in the hand's touches this frame: its touch would not run)
        }
        const grab::Candidate c = touchQuery(w, player, which);
        if (c && (!loose || looseGunTakes(w, player, which)) && (!best || c.distance < bestDist))
        {
            best     = w;
            bestDist = c.distance;
        }
    }
    Temp_FreeToMark(mark);
    if (best && vr_debug_ragdoll.value)
    {
        Con_Printf("ragdoll: %d hand %d on a gun (%d, %.1f units from its handle): the gun's grab, not a limb\n",
                   NUM_FOR_EDICT(corpse),
                   which == HAND_OFF ? 0 : 1,
                   NUM_FOR_EDICT(best),
                   glm::distance(hand, vec(best->v.origin)));
    }
    return best;
}

[[nodiscard]] TouchAnswer onRagdoll(edict_t* target, edict_t* player, int which, grab::Candidate&)
{
    // blades4: a grip on a blade stuck in it (or in anything near) is the blade's (QC VR_Embed_Grip: held stuck where
    // gripped, then pulled out), not the limb round it, as vr_foegrab.cpp tryTake leaves it for a standing monster. A
    // grip mid-way along a gun stuck in a grunt's chest took the grunt's ragdoll and dragged him (test 45 "grab mid").
    // Asked only while the grip is closing or held (the touch then decides a grab), not every frame a hand is near.
    const int h = which == HAND_OFF ? 0 : 1;
    if (gripStarted(player, h) && physics::fistOnStuckBlade(player, h))
    {
        return TouchAnswer::No;
    }
    const bool on = box3d::ragdollReach(NUM_FOR_EDICT(target), fieldVec(player, handPosField(which)));
    // corpsegrip: the gun in its dead hand under the hand too is the gun's: the touches go in edict order, the corpse's
    // first, and its limb filled the hand before the gun's own touch was asked.
    if (on && gripStarted(player, h) && gunUnderHand(target, player, which))
    {
        corpseYieldCount++;
        return TouchAnswer::No;
    }
    return answer(on);
}

// A prop (a force-grabbable thing), or a carried thing by the fist on its drawn surface (held::grabTouch: a player's
// own fist, which pushes in Box3D too: vr_box3d_hands.cpp; a player without one, the hand's point near the drawn
// surface), for every player alike (sysaudit: was the first player's only; the others took an explosive or health box
// by its entity box, the hand visibly off it).
[[nodiscard]] bool claimsProp(edict_t* target, edict_t*)
{
    return hasFlag(target, physics::FL_FORCEGRABBABLE) || carried(target);
}

[[nodiscard]] TouchAnswer onProp(edict_t* target, edict_t* player, int which, grab::Candidate& out)
{
    // A round lying about (a shell: QC vr_reload.qc) is small, and lies flat on the floor under the lowest the fist
    // gets: taken within vr_reload_grab_slack of its surface.
    const int       mi    = static_cast<int>(target->v.modelindex);
    const qmodel_t* model = mi > 0 && mi < MAX_MODELS ? sv.models[mi] : nullptr;
    const bool      round = model && modelmeta::isRound(model);
    float           slack = 0.f;
    if (round)
    {
        out.kind = grab::Kind::Round;
        slack    = za::max(vr_reload_grab_slack.value, 0.f) * 0.01f * units::metresToUnits();
    }
    else if (fieldFloatOr(target, f().vr_pickup_obj, 0.f) == 2.f && fieldFloatOr(target, f().fg_state, 0.f) != 1.f)
    {
        // Map weapons use the prop path until picked up. Allow a fingertip's width at the drawn surface.
        // Leave magnetic catches and the reach for other items alone.
        slack = 0.025f * units::metresToUnits();
    }
    return answer(held::grabTouch(target, player, which == HAND_OFF ? 0 : 1, slack));
}

// An armed monster's weapon (vr_agrunt_grab_leniency: a little way off its surface counts, the fist closing round a
// weapon that moves).
[[nodiscard]] bool claimsArmedWeapon(edict_t* target, edict_t*)
{
    return armedWeapon(target);
}

[[nodiscard]] TouchAnswer onArmedWeapon(edict_t* target, edict_t* player, int which, grab::Candidate& out)
{
    const int   h     = which == HAND_OFF ? 0 : 1;
    const float m2u   = units::metresToUnits();
    const float slack = (vr_agrunt_grab_slack.value + za::max(vr_agrunt_grab_leniency.value, 0.f)) * 0.01f * m2u;
    if (!held::fistOf(player, h).empty())
    {
        // The fist's spheres against the weapon's surface, by distance alone (not grabTouch's inside test: a held gun's
        // model is open, and a fist 20 cm over a shotgun read as sunk in it). A thin weapon has no inside a fist's
        // sphere middle sinks into without passing near its surface.
        // Measured only for a grab (its grip held, or just pressed: QC VR_AG_PropHandTouch takes it only then) or the
        // tests' reading (vr_agrunt_debug): an open hand by it, or a fist at rest on it, asks nothing.
        const bool reading = vr_agrunt_debug.value && which == HAND_MAIN;
        if (!reading && !gripStarted(player, h))
        {
            return TouchAnswer::No;
        }
        held::fistInWorld(player,
                          h,
                          fieldVec(player, handPosField(which)),
                          fieldVec(player, which == HAND_OFF ? f().offhandrot : f().handrot),
                          physicsScratch.armedFist);
        const float allowed = armedAllowance(target);
        bool        surface = true;
        // (within: the tests' reading wants the gap a little way out too; a grab alone is done at the first sphere on it)
        float gap = za::min(999.f * m2u, armedFistGap(target, za::max(allowed, 0.25f * m2u), allowed, reading, surface));
        if (!surface)
        {
            return TouchAnswer::No; // (no surface to measure)
        }
        if (gap > allowed)
        {
            gap = za::min(gap, sweptFistGap(target, allowed, reading));
        }
        if (vr_agrunt_debug.value && which == HAND_MAIN)
        {
            Cvar_SetValueQuick(&vr_agrunt_grab_gap, gap / m2u * 100.f); // (the tests' reading, cm)
        }
        out.distance = gap;
        return answer(gap <= allowed && !fistOnForearm(target));
    }
    // (No fist known: another player's hand, no jointed hand model) its point in the box the weapon is drawn in.
    return answer(held::nearDrawn(target, fieldVec(player, handPosField(which)), za::max(slack, 0.f)));
}

// A weapon lying about or in the air, taken by the fist on it.
[[nodiscard]] bool claimsWeapon(edict_t* target, edict_t*)
{
    return weaponByFist(target);
}

// How far the point of `player`'s hand `which` is from the handle of the weapon `target` lying about or in the air: its
// origin, or for a sword or dagger that may be held reversed the point of a hand holding it so (the flip grip, his note
// 2026-11-14: "with the opposite grip, it feels like it's not able to grab it, and most of the time I grab it in prop
// mode"; modelgrip::reversed), whichever is nearer.
[[nodiscard]] float weaponHandleDistance(edict_t* target, edict_t* player, int which)
{
    const glm::vec3 at    = fieldVec(player, handPosField(which));
    float           d     = glm::distance(at, vec(target->v.origin));
    const int       index = static_cast<int>(target->v.modelindex);
    const auto*     model = index > 0 && index < MAX_MODELS ? sv.models[index] : nullptr;
    if (glm::vec3 reversed; modelgrip::reversed(model, vec(target->v.origin), vec(target->v.angles), reversed))
    {
        d = za::min(d, glm::distance(at, reversed));
    }
    return d;
}

// How far off a weapon lying about or in the air the fist of `player`'s hand `which` takes it (see onWeapon).
// (`fromHandle`: weaponHandleDistance(target, player, which), which its caller may have measured already: < 0 measured here.)
[[nodiscard]] float weaponGrabSlack(edict_t* target, edict_t* player, int which, float fromHandle = -1.f)
{
    // (With vr_weapon_grab_slack more if it lies on the floor or is stuck: a gun lying flat is thinner than the lowest the
    // fist gets over the floor. Not one in the air: a catch is by the closed fist on it, as a prop's.)
    // A hand at its handle (its origin; nearer than vr_weapon_grab_anywhere_min, where it is held by the handle and not
    // anywhere) with vr_weapon_grab_handle_leniency more: a gun is taken by its grip from as far off it as the grip is
    // from the fist's lowest over the floor. Not in the air: a force grab's catch takes it by its own handtouch, and a
    // weapon flying at the hand is caught by the fist on it.
    // In the air (tossed up to re-grip it, flipped, spinning): vr_weapon_catch_handle_leniency at its handle, a trick
    // catch's (archive/ROUND22.md, "Mid-air catches": the closing fist missed a falling axe's handle by a few centimetres).
    // Not one a force grab pulls (QC fg_state 1): its catch is its own (vr_forcegrab_catch_radius).
    const float m2u     = units::metresToUnits();
    fromHandle          = fromHandle >= 0.f ? fromHandle : weaponHandleDistance(target, player, which);
    const bool atHandle = fromHandle <= za::max(vr_weapon_grab_anywhere_min.value, 0.f) * 0.01f * m2u;
    float      slack    = 0.f;
    if (lyingWeapon(target))
    {
        slack = za::max(vr_weapon_grab_slack.value, 0.f) * 0.01f * m2u;
        if (atHandle)
        {
            slack += za::max(vr_weapon_grab_handle_leniency.value, 0.f) * 0.01f * m2u;
        }
    }
    else if (atHandle && fieldFloatOr(target, f().fg_state, 0.f) != 1.f)
    {
        slack = za::max(vr_weapon_catch_handle_leniency.value, 0.f) * 0.01f * m2u;
    }
    return slack;
}

// Whether a weapon lying about or in the air rests on or leans against hand `which`'s Box3D body (a gun let go of onto
// an open palm lies there, over the fist that closes under it), for any player (vr_weapon_grab_anywhere): every
// player's hands are Box3D bodies on the server. Where it is carried is his own view's choice (heldpose::grabSpot: the
// local player's view records it anywhere on it, twohand::groundSpot; a remote client's view, which has no Box3D
// contact, its fist's spot or the handle). (MP B13d: this was entity 1's alone -- on a dedicated server the first
// client took a weapon his hand pushed along the floor, a later one's hand pushed it away untaken: mp_disarm's toss
// retake.) (Tests: vr_test_handcontact <hand 0 off|1 main> <0|1>: a weapon whose drawn box is within half a metre of
// the local player's hand counts as against it, the physics' contact stood in for: vr_pickup_test 17. A gun doesn't
// stay on the mock's palm.)
bool testHandContact[2]{false, false};

[[nodiscard]] bool weaponAgainstHand(edict_t* target, edict_t* player, int which)
{
    const int h = which == HAND_OFF ? 0 : 1;
    if (!vr_weapon_grab_anywhere.value)
    {
        return false;
    }
    if (testHandContact[h] && NUM_FOR_EDICT(player) == 1 &&
        held::nearDrawn(target, fieldVec(player, handPosField(which)), 0.5f * units::metresToUnits()))
    {
        return true;
    }
    return box3d::restsOnHand(NUM_FOR_EDICT(target), NUM_FOR_EDICT(player), h, -2.f);
}

[[nodiscard]] TouchAnswer onWeapon(edict_t* target, edict_t* player, int which, grab::Candidate& out)
{
    const int   h          = which == HAND_OFF ? 0 : 1;
    const float fromHandle = weaponHandleDistance(target, player, which);
    if (held::grabTouch(target, player, h, weaponGrabSlack(target, player, which, fromHandle))) // (its handle's distance once)
    {
        out.distance = fromHandle;
        return TouchAnswer::Yes;
    }
    // Out of the fist's reach (no farther than the above: grips away from the handle stay the player's choice), but on or
    // against this hand: taken where it touches the hand, as a prop is, anywhere on it (the view records it so:
    // vr_view_hands.cpp updateGroundSpots, physics::weaponOnHandOnly). With the handle in reach, by it, as above.
    if (weaponAgainstHand(target, player, which))
    {
        out.distance = fromHandle;
        return TouchAnswer::Yes;
    }
    // Not touching it: not taken (the author's notes hip1m1_2026-10-07_22-33-15, vrfiringrange_2026-10-07_22-49-20: the
    // hand's 5-unit box at its point against the box round the handle caught it with the fist ~20 cm off). Without a
    // fist (no jointed hand model): by its box, as before.
    return held::fistOf(player, h).empty() ? TouchAnswer::Pass : TouchAnswer::No;
}

// Anything else with a .handtouch: the hand's box against the thing's own box (and its touch bonus).
[[nodiscard]] bool claimsBox(edict_t*, edict_t*)
{
    return true;
}

[[nodiscard]] TouchAnswer onBox(edict_t* target, edict_t* player, int which, grab::Candidate&)
{
    const glm::vec3 hand = fieldVec(player, handPosField(which));
    const glm::vec3 extent{handHalfSize};
    const glm::vec3 bonus{handTouchBonus(target)};
    const glm::vec3 origin = vec(target->v.origin);
    const bool      on     = boxesOverlap(hand - extent,
                                          hand + extent,
                                          origin + vec(target->v.mins) - bonus,
                                          origin + vec(target->v.maxs) + bonus);
    if (on && vr_debug_carry.value >= 2.f && carried(target))
    {
        debugBoxTouch(target, player, which);
    }
    return answer(on);
}

// A worn backpack (QC vr_wornpack.qc: on its wearer's back, living or dead; only a dead one's has a .handtouch): the
// fist's spheres (else the palm's) on the pack model's box as drawn, no more (not its entity's level box round it, nor
// an item's pickup bonus: his note, the pack taken with the hand visibly off it).
[[nodiscard]] bool claimsWornPack(edict_t* target, edict_t*)
{
    const float physicsState = fieldFloatOr(target, f().vr_wp_state, 0.f);
    return physicsState == 1.f || physicsState == 2.f;
}

[[nodiscard]] TouchAnswer onWornPack(edict_t* target, edict_t* player, int which, grab::Candidate& out)
{
    const int       h    = which == HAND_OFF ? 0 : 1;
    const glm::vec3 hand = fieldVec(player, handPosField(which));
    physicsScratch.armedFist.clear();
    if (!held::fistOf(player, h).empty())
    {
        held::fistInWorld(player,
                          h,
                          hand,
                          fieldVec(player, which == HAND_OFF ? f().offhandrot : f().handrot),
                          physicsScratch.armedFist);
    }
    if (physicsScratch.armedFist.empty())
    {
        physicsScratch.armedFist.pushBack(glm::vec4{hand, wornPackPalm * 0.01f * units::metresToUnits()});
    }
    const glm::vec3 o    = vec(target->v.origin);
    const glm::mat3 axes = held::axesFromAngles(target->v.angles, false);
    glm::vec3       mid, half;
    agarmor::packEntityBox(target, fieldFloatOr(target, f().vr_wp_size, 0.6f), mid, half);
    float best = 1e30f;
    for (const glm::vec4& s : physicsScratch.armedFist)
    {
        const glm::vec3 local = glm::abs(glm::transpose(axes) * (glm::vec3{s} - o) - mid) - half;
        best                  = za::min(best, glm::length(glm::max(local, glm::vec3{0.f})) - s.w);
    }
    out.distance = za::max(best, 0.f);
    return answer(best <= 0.f);
}

constexpr TouchProvider touchProviders[] = {
    {grab::Kind::Prop, claimsWornPack, onWornPack},
    {grab::Kind::Ragdoll, claimsRagdoll, onRagdoll},
    {grab::Kind::Prop, claimsProp, onProp},
    {grab::Kind::ArmedWeapon, claimsArmedWeapon, onArmedWeapon},
    {grab::Kind::Weapon, claimsWeapon, onWeapon},
    {grab::Kind::Box, claimsBox, onBox},
};

[[nodiscard]] grab::Candidate touchQuery(edict_t* target, edict_t* player, int which)
{
    for (const TouchProvider& p : touchProviders)
    {
        if (!p.claims(target, player))
        {
            continue;
        }
        grab::Candidate c{p.kind, target, 0.f};
        switch (p.on(target, player, which, c))
        {
            case TouchAnswer::Yes:
                return c;
            case TouchAnswer::No:
                return {};
            case TouchAnswer::Pass:
                break;
        }
    }
    return {};
}

// Whether `player`'s hand `which` is on `target` for its .handtouch (the touch stage's query).
[[nodiscard]] bool handOn(edict_t* target, edict_t* player, int which)
{
    return static_cast<bool>(touchQuery(target, player, which));
}

[[nodiscard]] glm::vec3 forwardFromAngles(const glm::vec3& angles)
{
    vec3_t in{angles.x, angles.y, angles.z}, forward, right, up;
    AngleVectors(in, forward, right, up);
    return vec(forward);
}

void setHandtouchParams(float hand, edict_t* player, edict_t* target)
{
    fieldFloat(player, f().touchinghand)   = hand;
    fieldFloat(target, f().handtouch_hand) = hand;
    fieldInt(target, f().handtouch_ent)    = EDICT_TO_PROG(player);
}

// Runs a function field of `self` with `other`, preserving self/other.
void callField(edict_t* self, edict_t* other, func_t fn)
{
    const int oldSelf  = pr_global_struct->self;
    const int oldOther = pr_global_struct->other;

    pr_global_struct->self  = EDICT_TO_PROG(self);
    pr_global_struct->other = EDICT_TO_PROG(other);
    pr_global_struct->time  = qcvm->time;
    PR_ExecuteProgram(fn);

    pr_global_struct->self  = oldSelf;
    pr_global_struct->other = oldOther;
}

// SV_Impact for an arbitrary function field (handtouch, vr_wpntouch).
void impactField(edict_t* e1, edict_t* e2, int ofs)
{
    if (const func_t fn = fieldFunc(e1, ofs); fn && solidOf(e1) != SOLID_NOT)
    {
        callField(e1, e2, fn);
    }

    if (const func_t fn = fieldFunc(e2, ofs); fn && solidOf(e2) != SOLID_NOT)
    {
        callField(e2, e1, fn);
    }
}

[[nodiscard]] trace_t moveTrace(const glm::vec3& start,
                                const glm::vec3& mins,
                                const glm::vec3& maxs,
                                const glm::vec3& end,
                                int              type,
                                edict_t*         pass)
{
    vec3_t s{start.x, start.y, start.z}, mi{mins.x, mins.y, mins.z}, ma{maxs.x, maxs.y, maxs.z}, e{end.x, end.y, end.z};
    trace_t trace;
    if ((type & MOVE_PORTALS) && VR_PortalReachMove(pass, s, mi, ma, e, type & ~MOVE_PORTALS, &trace))
    {
        return trace;
    }
    return SV_Move(s, mi, ma, e, type & ~MOVE_PORTALS, pass);
}

// flathandpress: whether `target` is a button vr_flatpress.cpp watches, pressable before a touch; afterButton: that
// touch by `hand` (HAND_FAKE: the body's) fired it, told (flatpress::fired).
[[nodiscard]] bool watchButton(edict_t* target)
{
    return progs::handButton(target) && flatpress::watched(NUM_FOR_EDICT(target)) && progs::buttonPressable(target);
}

void afterButton(edict_t* target, bool watched, float hand)
{
    if (watched && !target->free && !progs::buttonPressable(target))
    {
        flatpress::fired(NUM_FOR_EDICT(target), static_cast<int>(hand));
    }
}

// Hands touching things along the player's reach: traces from the body (and from a box
// enclosing body and hands) towards each hand, and from each hand along its direction.
void handTouches(edict_t* ent)
{
    const glm::vec3 handExtent{handHalfSize};
    const glm::vec3 hands[2] = {fieldVec(ent, f().offhandpos), fieldVec(ent, f().handpos)};
    const glm::vec3 ends[2]  = {hands[0] + forwardFromAngles(fieldVec(ent, f().offhandrot)),
                                hands[1] + forwardFromAngles(fieldVec(ent, f().handrot))};

    const auto checkTrace = [&](const trace_t& trace)
    {
        edict_t* target = trace.ent;
        if (!target || !fieldFunc(target, f().handtouch))
        {
            return;
        }

        for (int h = 0; h < 2; h++)
        {
            // A hand drawn off its tracked place by what it holds (a ragdoll, an enemy, a ledge, a prop in both hands:
            // handHeldOff) touches nothing there: no press, no pickup, no nudge from its ghost (his note, 2026-11-01).
            if (handHeldOff(ent, h == 0 ? HAND_OFF : HAND_MAIN))
            {
                continue;
            }
            if (handOn(target, ent, h == 0 ? HAND_OFF : HAND_MAIN))
            {
                setHandtouchParams(h == 0 ? HAND_OFF : HAND_MAIN, ent, target);
                const bool watched = watchButton(target);
                impactField(ent, target, f().handtouch);
                afterButton(target, watched, h == 0 ? HAND_OFF : HAND_MAIN);
            }
        }
    };

    glm::vec3 lo = vec(ent->v.origin) + vec(ent->v.mins);
    glm::vec3 hi = vec(ent->v.origin) + vec(ent->v.maxs);
    for (const glm::vec3& hand : hands)
    {
        lo = glm::min(lo, hand - handExtent);
        hi = glm::max(hi, hand + handExtent);
    }
    const glm::vec3 unionCentre = (lo + hi) * 0.5f;
    const glm::vec3 unionHalf   = (hi - lo) * 0.5f;

    for (int h = 1; h >= 0; h--) // main hand first
    {
        const auto* tracked = server::clientMove(ent);
        if (tracked && portals::reach(vec(ent->v.origin), tracked->hands[h].pos).gate)
        {
            // A folded reach never sweeps a giant box between the two rooms.
            const glm::vec3 end = tracked->hands[h].pos + forwardFromAngles(tracked->hands[h].rot);
            checkTrace(moveTrace(vec(ent->v.origin), -handExtent, handExtent, end, MOVE_NORMAL | MOVE_PORTALS, ent));
            continue;
        }
        checkTrace(moveTrace(vec(ent->v.origin), vec(ent->v.mins), vec(ent->v.maxs), ends[h], MOVE_NORMAL, ent));
        checkTrace(moveTrace(unionCentre, -unionHalf, unionHalf, ends[h], MOVE_NORMAL, ent));
    }

    for (int h = 1; h >= 0; h--)
    {
        checkTrace(moveTrace(hands[h], -handExtent, handExtent, ends[h], MOVE_NORMAL, ent));
    }
}

// Weapons poking things: the gun from each hand to its muzzle, using the networked hand
// and muzzle positions (so it works for every client, not just a listen server's).
// A hand's muzzle is never farther from it than this (metres): no weapon is that long. A line longer is not a weapon's
// (a client's muzzle left where the hand was before a map load or a teleport: archive/ROUND21.md, "A far button pressed
// at a map load"; the client carries it with the hand now, vr_client.cpp handMuzzle), and touches nothing.
constexpr float weaponLineMaxMetres = 4.f;

void weaponTouches(edict_t* ent)
{
    const glm::vec3 gunExtent{1.f};
    const int       handPos[2]   = {f().handpos, f().offhandpos};
    const int       muzzlePos[2] = {f().muzzlepos, f().offmuzzlepos};
    const float     handIndex[2] = {HAND_MAIN, HAND_OFF};
    const float     longest      = weaponLineMaxMetres * units::metresToUnits();

    for (int i = 0; i < 2; i++)
    {
        const auto* tracked = server::clientMove(ent);
        const int   h       = i == 0 ? 1 : 0;
        if (handHeldOff(ent, h))
        {
            continue; // (drawn off its tracked place by what it holds: handTouches)
        }
        const glm::vec3 from = tracked ? tracked->hands[h].pos : fieldVec(ent, handPos[i]);
        const glm::vec3 to   = tracked ? tracked->muzzlePos[h] : fieldVec(ent, muzzlePos[i]);
        if (glm::distance(from, to) > longest)
        {
            Con_DPrintf("VR: hand %d's line to its muzzle is %.0f units long: no weapon touch\n", h, glm::distance(from, to));
            continue;
        }
        const trace_t trace = moveTrace(from, -gunExtent, gunExtent, to, tracked ? MOVE_NORMAL | MOVE_PORTALS : MOVE_NORMAL, ent);

        // (flathandpress2: not a wall button a flat hand reaches for: the reaching hand presses it, not the other
        // hand's weapon poking it first, as flatpress::claims holds the body's touch back.)
        if (trace.fraction < 1.f && trace.ent && fieldFunc(trace.ent, f().vr_wpntouch) &&
            !flatpress::claims(NUM_FOR_EDICT(ent), NUM_FOR_EDICT(trace.ent)))
        {
            const bool watched = watchButton(trace.ent);
            setHandtouchParams(handIndex[i], ent, trace.ent);
            impactField(ent, trace.ent, f().vr_wpntouch);
            afterButton(trace.ent, watched, 3.f); // (3: a weapon's poke)
        }
    }
}

// Flat-screen play (his own: .vr_flatscreen): a pickup box lying under his feet is walked over and taken (his words
// 2026-11-05: "walk over all"). An ammo box, a health box or a backpack (an item with VR_Carry_Setup's hand touch) rests by
// its drawn shape, and its small box sits below the floor's plane, under the bottom of his (measured on e1m1: its top 10
// units under his feet): Quake's overlap never met it. Under him, within flatFeetReach below his feet, it is touched as a
// pickup he overlaps would be: its own rules decide (full up of it: it stays). A headset player never: his hands take boxes.
constexpr float flatFeetReach = 18.f;

[[nodiscard]] bool flatPickupUnderFeet(edict_t* ent, edict_t* target)
{
    if (target->free || !isClient(ent) || fieldFloatOr(ent, f().vr_flatscreen, 0.f) == 0.f ||
        !(static_cast<int>(target->v.flags) & FL_ITEM) || !carried(target) || solidOf(target) == SOLID_NOT)
    {
        return false;
    }
    const float* a0 = ent->v.absmin;
    const float* a1 = ent->v.absmax;
    const float* b0 = target->v.absmin;
    const float* b1 = target->v.absmax;
    return a0[0] <= b1[0] && b0[0] <= a1[0] && a0[1] <= b1[1] && b0[1] <= a1[1] && b1[2] >= a0[2] - flatFeetReach &&
           b0[2] <= a1[2];
}

[[nodiscard]] bool canBeTouched(edict_t* target)
{
    return (target->v.touch || fieldFunc(target, f().handtouch)) && solidOf(target) != SOLID_NOT;
}

// Known prop callbacks have no work for a rigid prop outside an active throw when
// the toucher takes no damage, or when the contact cannot reach the damage speed.
// Box3D dispatches hard impacts separately. Hands, throws, gib grace bookkeeping
// and unknown callbacks keep their original calls and order.
[[nodiscard]] bool propTouchIsNothing(edict_t* ent, edict_t* target)
{
    const func_t      fn      = target->v.touch;
    const auto&       touches = progs::bindings().propTouches;
    const auto* const end     = touches + za::getArraySize(touches);
    if (!fn || isClient(ent) || za::find(touches, end, fn) == end || fieldFloatOr(target, f().vr_rigid, 0.f) == 0.f ||
        fieldFloatOr(target, f().throwhit, 0.f) == 0.f)
    {
        return false;
    }
    if (ent->v.takedamage == 0.f)
        return true;
    if (vr_prop_impact_damage.value == 0.f)
        return true;
    // Non-gibs have no state writes before VR_Prop_Flung's speed test. Its mass
    // leniency is bounded below by vr_weight_lenient_min, including throwScale's
    // weight cap. An approach can never exceed its input velocity's length.
    // Stay below that universal lower bound, with a margin for QC rounding:
    // no mass/model query and no QC call for resting contacts against crates.
    // Gib grace bookkeeping and every active throw retain their original calls.
    if (fieldFloatOr(target, f().vr_gib, 0.f) != 0.f)
    {
        return false;
    }
    const float     least = za::max(1.f, vr_prop_impact_min_speed.value * units::metresToUnits()) *
                            za::clamp(vr_weight_lenient_min.value, 0.01f, 1.f) * 0.99f;
    const glm::vec3 own{target->v.velocity[0], target->v.velocity[1], target->v.velocity[2]};
    const glm::vec3 other{ent->v.velocity[0], ent->v.velocity[1], ent->v.velocity[2]};
    return glm::dot(own, own) < least * least || glm::dot(own - other, own - other) < least * least;
}

// (B13b) A loose gib's or head's own touch (QC VR_Gib_Touch) when it has nothing to do: rigid, not in a throw, past
// its grace with what it was made in (VR_Prop_Flung's vr_gib_spawn_harmless and the born-in chain: those touches keep
// its bookkeeping), slower than any flung prop hurts and than its splat (220 u/s), and the toucher not a BSP mover (the
// level's: a splat). Then VR_Gib_Touch, forcegrabbable_touch and VR_Prop_Flung change nothing. Players walking over a
// pile and the props awake in it called it every frame (mp_soak, 16 players: 12% of the server's QuakeC). Only the
// touch is spared: a player's hand touch still goes (touch's handtouch).
[[nodiscard]] bool gibTouchIsNothing(edict_t* ent, edict_t* target)
{
    const func_t fn = target->v.touch;
    if (!fn || fn != progs::bindings().gibTouch || solidOf(ent) == SOLID_BSP ||
        fieldFloatOr(target, f().vr_gib, 0.f) == 0.f || fieldFloatOr(target, f().vr_rigid, 0.f) == 0.f ||
        fieldFloatOr(target, f().throwhit, 0.f) == 0.f || f().vr_gib_made < 0 || f().vr_gib_bornin < 0 ||
        f().vr_gib_bornin_t < 0 || f().carry_letgo < 0)
    {
        return false;
    }
    const float now  = static_cast<float>(qcvm->time);
    const float made = fieldFloat(target, f().vr_gib_made);
    if (now < made + za::max(0.f, vr_gib_spawn_harmless.value) + 0.05f)
    {
        return false;
    }
    constexpr float bornInFlight = 2.f; // (QC VR_GIB_BORNIN_FLIGHT)
    if (fieldInt(target, f().vr_gib_bornin) == EDICT_TO_PROG(ent) &&
        (now < fieldFloat(target, f().vr_gib_bornin_t) + 0.15f ||
         (now < made + bornInFlight + 0.05f && fieldInt(target, f().carry_letgo) == 0)))
    {
        return false;
    }
    const float     least = za::min(200.f,
                                    za::max(1.f, vr_prop_impact_min_speed.value * units::metresToUnits()) *
                                        za::clamp(vr_weight_lenient_min.value, 0.01f, 1.f) * 0.99f);
    const glm::vec3 own{target->v.velocity[0], target->v.velocity[1], target->v.velocity[2]};
    return glm::dot(own, own) < least * least;
}

za::U64 touchVerified = 0;
// The per-frame dedup for verifyPropTouch: file scope, not function-local statics.
int      touchVerifyFrame = -1;
unsigned touchSampled     = 0;
void     verifyPropTouch(edict_t* ent, edict_t* target)
{
    if (vr_prop_touch_verify.value == 0.f)
        return;
    if (touchVerifyFrame != host_framecount)
    {
        touchVerifyFrame = host_framecount;
        touchSampled     = 0;
    }
    const auto&    types = progs::bindings().propTouches;
    const auto*    which = za::find(types, types + za::getArraySize(types), target->v.touch);
    const unsigned bit   = 1u << static_cast<unsigned>(which - types);
    if (touchSampled & bit)
        return;
    touchSampled |= bit;
    const int         count = qcvm->num_edicts;
    const za::SizeT   bytes = static_cast<za::SizeT>(count) * qcvm->edict_size;
    za::Vector<byte>  edicts(bytes);
    za::Vector<float> globals(static_cast<za::SizeT>(qcvm->progs->numglobals));
    ZA_MEMCPY(edicts.data(), qcvm->edicts, bytes);
    ZA_MEMCPY(globals.data(), qcvm->globals, globals.size() * sizeof(float));
    const int        datagram = sv.datagram.cursize, reliable = sv.reliable_datagram.cursize;
    za::Vector<byte> messages(static_cast<za::SizeT>(datagram + reliable));
    if (datagram)
        ZA_MEMCPY(messages.data(), sv.datagram.data, datagram);
    if (reliable)
        ZA_MEMCPY(messages.data() + datagram, sv.reliable_datagram.data, reliable);
    callField(target, ent, target->v.touch);
    if (qcvm->num_edicts != count || ZA_MEMCMP(edicts.data(), qcvm->edicts, bytes) != 0 ||
        sv.datagram.cursize != datagram || sv.reliable_datagram.cursize != reliable ||
        (datagram && ZA_MEMCMP(messages.data(), sv.datagram.data, datagram) != 0) ||
        (reliable && ZA_MEMCMP(messages.data() + datagram, sv.reliable_datagram.data, reliable) != 0))
        Sys_Error("prop touch verify: supposedly inactive touch changed entity/network state");
    const za::SizeT time = reinterpret_cast<float*>(&pr_global_struct->time) - qcvm->globals;
    // FTE's shared unnamed temporaries are scratch, like the argument registers.
    // Compare declared globals (including game counters) rather than that workspace.
    for (int d = 0; d < qcvm->progs->numglobaldefs; d++)
    {
        const ddef_t&   def  = qcvm->globaldefs[d];
        const int       type = def.type & ~DEF_SAVEGLOBAL;
        const za::SizeT i    = def.ofs;
        const char*     name = PR_GetString(def.s_name);
        if (!name[0] || i < OFS_PARM7 + 3 || i == time || type == ev_void)
            continue;
        const za::SizeT size = type == ev_vector ? 3 : 1;
        if (i + size <= globals.size() && ZA_MEMCMP(&globals[i], &qcvm->globals[i], size * sizeof(float)) != 0)
            Sys_Error("prop touch verify: supposedly inactive touch changed QC global %s", name);
    }
    touchVerified++;
}

// Body touches: triggers and touchable non-solids always; other solids only with
// vr_gameplayfix_touchsolids. Bodies also "hand"-touch things when hands aren't tracked.
// A .handtouch call by hand `hand` (HAND_FAKE: the body's). flathandpress: on a button a flat hand reaches for (or its
// test's), whether this touch fired it is told (vr_flatpress.cpp fired: the hand's own touch, not the body's).
void callHandtouch(edict_t* target, edict_t* ent, func_t fn, float hand)
{
    const bool watched = watchButton(target);
    callField(target, ent, fn);
    afterButton(target, watched, hand);
}

void touch(edict_t* ent, edict_t* target)
{
    if (VR_AD_PelletsPass(ent, target))
        return; // AD support: overlapping pellets never consume one another
    if (!absBoxesOverlap(ent, target))
    {
        if (flatPickupUnderFeet(ent, target)) // (walked over, its box under the floor: only the pickup's own touch)
        {
            setHandtouchParams(HAND_FAKE, ent, target);
            callField(target, ent, fieldFunc(target, f().handtouch));
        }
        return;
    }
    // A nail and a backpack lying loose: met in the nail's own move at the backpack's drawn box (VR_ItemShotClip), not here,
    // where FL_ITEM's box (15 units wider each way, for pickups) overlapping the nail stopped it well wide of the bag.
    if (box3d::missileMeetsItem(ent, target) || box3d::missileMeetsItem(target, ent))
    {
        return;
    }

    // A gib (a head, a small gib) in another's box: nothing for its touch to do unless it is thrown (QC VR_Gib_Touch;
    // gibs meeting hard are Box3D's hits). A pile of them moving was n x n QC touches a frame.
    if (fieldFloatOr(ent, f().vr_gib, 0.f) != 0.f && fieldFloatOr(target, f().vr_gib, 0.f) != 0.f &&
        fieldFloatOr(target, f().throwhit, 1.f) != 0.f)
    {
        return;
    }
    if (propTouchIsNothing(ent, target))
    {
        verifyPropTouch(ent, target);
        return;
    }

    const int solid = solidOf(target);
    if (target->v.touch && (solid == SOLID_TRIGGER || solid == SOLID_NOT_BUT_TOUCHABLE || vr_gameplayfix_touchsolids.value))
    {
        if (gibTouchIsNothing(ent, target))
        {
            verifyPropTouch(ent, target); // (vr_prop_touch_verify: run anyway, nothing must change)
        }
        else if (!(isClient(ent) && flatpress::claims(NUM_FOR_EDICT(ent), NUM_FOR_EDICT(target))))
        {
            // (flathandpress2: nor the body's plain touch of a wall button a flat hand reaches for: the hand presses it.)
            const bool watched = isClient(ent) && watchButton(target);
            callField(target, ent, target->v.touch);
            afterButton(target, watched, HAND_FAKE);
        }
    }

    const func_t handtouch = fieldFunc(target, f().handtouch);
    // (Item Pickup Mode Vanilla, vr_carry 0: walking into a pickup takes it, as in Quake; QC's handtouch with the fake
    // hand. Only pickups: the rest of the body's touches stay vr_body_interactions'.)
    // Weapons and Keys on "Touch takes them" (vr_item_objects 0): walking over a hanging weapon too (kind 2, QC
    // QVR_PICKUPOBJ_WEAPON).
    const bool vanillaPickup = (vr_carry.value == 0.f && (static_cast<int>(target->v.flags) & FL_ITEM) != 0) ||
                               (vr_item_objects.value == 0.f && fieldFloatOr(target, f().vr_pickup_obj, 0.f) == 2.f);
    // (flathandpress: not a wall button a flat player's hand is reaching for: its hand's touch presses it, vr_flatpress.cpp.)
    if (handtouch && !target->free && isClient(ent) && !flatpress::claims(NUM_FOR_EDICT(ent), NUM_FOR_EDICT(target)) &&
        (!fieldFloatOr(ent, f().ishuman, 0.f) || vr_body_interactions.value || vanillaPickup ||
         fieldFloatOr(ent, f().vr_flatscreen, 0.f) != 0.f || !handsTracked(ent))) // (flatscreen: this player's own)
    {
        setHandtouchParams(HAND_FAKE, ent, target);
        callHandtouch(target, ent, handtouch, HAND_FAKE);
    }
}

void handTouch(edict_t* ent, edict_t* target)
{
    const func_t handtouch = fieldFunc(target, f().handtouch);
    if (!handtouch || solidOf(target) == SOLID_NOT)
    {
        return;
    }

    // The entity's own box, not its abs box: Quake widens items' abs boxes by 15 units for walking
    // over them, which made a 6-unit ammo box grabbable from a hand's width away.
    // Each hand on it touches it (round 21, "Hands: both work"): with both on it, only the off hand's touch ran, so the
    // main hand's grip on a thing the off hand rested on (or held a gun against) did nothing.
    // (Not a hand drawn off its tracked place by what it holds: handTouches.)
    const bool offHit  = !handHeldOff(ent, HAND_OFF) && handOn(target, ent, HAND_OFF);
    const bool mainHit = !handHeldOff(ent, HAND_MAIN) && handOn(target, ent, HAND_MAIN);

    if (offHit)
    {
        setHandtouchParams(HAND_OFF, ent, target);
        callHandtouch(target, ent, handtouch, HAND_OFF);
    }
    if (mainHit && !target->free && fieldFunc(target, f().handtouch) && solidOf(target) != SOLID_NOT)
    {
        setHandtouchParams(HAND_MAIN, ent, target);
        callHandtouch(target, ent, fieldFunc(target, f().handtouch), HAND_MAIN);
    }
}

[[nodiscard]] bool handsReach(edict_t* ent, edict_t* target)
{
    const glm::vec3 reach{handHalfSize + easyHandTouchBonus};
    const glm::vec3 tMin = vec(target->v.absmin);
    const glm::vec3 tMax = vec(target->v.absmax);

    const bool drawn = weaponByFist(target) || armedWeapon(target);
    for (const int ofs : {f().offhandpos, f().handpos})
    {
        const glm::vec3 hand = fieldVec(ent, ofs);
        if (boxesOverlap(hand - reach, hand + reach, tMin, tMax) || (drawn && held::nearDrawn(target, hand, reach.x)))
        {
            return true;
        }
    }

    return false;
}

} // namespace

grab::Candidate grab::touch(edict_t* target, edict_t* player, int which)
{
    return touchQuery(target, player, which);
}

extern "C" int VR_RunThink2(edict_t* ent)
{
    if (!active() || f().nextthink2 < 0)
    {
        return 1;
    }

    const func_t think2    = fieldFunc(ent, f().think2);
    float        thinktime = fieldFloat(ent, f().nextthink2);
    if (!think2 || thinktime <= 0.f || thinktime > qcvm->time + host_frametime)
    {
        return 1;
    }

    if (thinktime < qcvm->time)
    {
        thinktime = static_cast<float>(qcvm->time);
    }

    fieldFloat(ent, f().nextthink2) = 0.f;
    pr_global_struct->time          = thinktime;
    pr_global_struct->self          = EDICT_TO_PROG(ent);
    pr_global_struct->other         = EDICT_TO_PROG(qcvm->edicts);
    PR_ExecuteProgram(think2);

    return !ent->free;
}

// ---- vr_think_spread: a crowd's thinks spread over frames (questframe) ----
// Quake runs a think with `time` at its nextthink (SV_RunThink), so monsters woken on the same frame (a shot's noise, a
// trigger, vr_test_monsters) think on the same frame every 0.1 s for good: hip1m1's 69 woken took QuakeC from ~2 ms to
// 11-14 ms on every 7th frame on the Quest (the perf recorder's ev_qc; autocorrelation at lag 7), each a missed
// refresh. Past vr_think_spread monster thinks in a server frame, the rest wait (their nextthink stays due); the next
// frame runs them at its own time, as a think that fell due between frames always ran, so their next thinks fall on
// later frames: the burst is spread once and stays spread. A think waits at most vr_think_spread_frames frames. Only
// FL_MONSTER entities wait (no missile, trigger, door or player); the count is deterministic (no clock).
namespace
{
namespace thinkspread
{
constexpr int ringSize = 1024;
struct FrameRow
{
    int monsterThinks{0};
    int deferred{0};
    int otherThinks{0};
};
struct PhysicsState
{
    double    frameTime{-1.0}; // the server frame being counted (qcvm->time)
    FrameRow  cur;
    FrameRow  ring[ringSize];
    int       ringCount{0};
    int       ringNext{0};
    long long deferredTotal{0};
    long long forcedTotal{0};
    int       longestWait{0};
};
// seat-shared: the server's think spread (one server, its monsters' thinks), not a player's
PhysicsState physicsState;

void closeFrame()
{
    PhysicsState& s = physicsState;
    if (s.frameTime >= 0.0)
    {
        s.ring[s.ringNext] = s.cur;
        s.ringNext         = (s.ringNext + 1) % ringSize;
        s.ringCount        = za::min(s.ringCount + 1, ringSize);
    }
    s.cur = FrameRow{};
}

void touchFrame()
{
    PhysicsState& s = physicsState;
    if (qcvm->time != s.frameTime)
    {
        closeFrame();
        s.frameTime = qcvm->time;
    }
}

[[nodiscard]] bool isMonster(edict_t* ent)
{
    return (static_cast<int>(ent->v.flags) & FL_MONSTER) != 0 && NUM_FOR_EDICT(ent) > svs.maxclients;
}
} // namespace thinkspread
} // namespace

extern "C" int VR_ThinkSpreadDefer(edict_t* ent)
{
    using namespace thinkspread;
    const int cap = static_cast<int>(vr_think_spread.value);
    if (cap <= 0 || qcvm != &sv.qcvm || !isMonster(ent))
    {
        ent->thinkdefer = 0;
        return 0;
    }
    touchFrame();
    PhysicsState& s    = physicsState;
    const int     most = za::clamp(static_cast<int>(vr_think_spread_frames.value), 0, 60);
    if (s.cur.monsterThinks >= cap && ent->thinkdefer < most)
    {
        ent->thinkdefer++;
        s.cur.deferred++;
        s.deferredTotal++;
        s.longestWait = za::max(s.longestWait, static_cast<int>(ent->thinkdefer));
        return 1;
    }
    if (s.cur.monsterThinks >= cap)
    {
        s.forcedTotal++;
    }
    ent->thinkdefer = 0;
    return 0;
}

extern "C" void VR_ThinkSpreadRan(edict_t* ent)
{
    using namespace thinkspread;
    if (qcvm != &sv.qcvm)
    {
        return;
    }
    touchFrame();
    if (isMonster(ent))
    {
        physicsState.cur.monsterThinks++;
    }
    else
    {
        physicsState.cur.otherThinks++;
    }
}

// vr_think_spread_stats [reset]: the server frames' thinks since the last reset (the last 1024 frames that ran any):
// monster thinks a frame and their QC statements (median, 90th percentile, most), the other thinks' statements, the
// thinks that waited and the longest wait.
extern "C" void VR_ThinkSpreadStats(void)
{
    using namespace thinkspread;
    PhysicsState& s = physicsState;
    if (Cmd_Argc() > 1 && !q_strcasecmp(Cmd_Argv(1), "reset"))
    {
        s = PhysicsState{};
        Con_Printf("vr_think_spread_stats: reset\n");
        return;
    }
    const int n = s.ringCount;
    if (n == 0)
    {
        Con_Printf("vr_think_spread_stats: no frames yet\n");
        return;
    }
    za::Vector<double> thinks, ost;
    thinks.reserve(static_cast<za::SizeT>(n));
    ost.reserve(static_cast<za::SizeT>(n));
    int deferredFrames = 0;
    for (int i = 0; i < n; i++)
    {
        const FrameRow& r = s.ring[i];
        thinks.pushBack(r.monsterThinks);
        ost.pushBack(r.otherThinks);
        deferredFrames += r.deferred > 0;
    }
    const auto q = [](za::Vector<double>& v, double p)
    {
        za::quickSort(v.begin(), v.end(), [](double a, double b) { return a < b; });
        return v[za::min(static_cast<za::SizeT>(p * static_cast<double>(v.size())), v.size() - 1)];
    };
    Con_Printf(
        "vr_think_spread_stats: %d frames (vr_think_spread %g, frames %g): monster thinks a frame med %.0f p90 %.0f "
        "max %.0f; other thinks a frame med %.0f p90 %.0f max %.0f; "
        "%lld waited (%d frames with any, %lld ran at the wait's end), longest wait %d frames\n",
        n,
        vr_think_spread.value,
        vr_think_spread_frames.value,
        q(thinks, 0.5),
        q(thinks, 0.9),
        q(thinks, 1.0),
        q(ost, 0.5),
        q(ost, 0.9),
        q(ost, 1.0),
        s.deferredTotal,
        deferredFrames,
        s.forcedTotal,
        s.longestWait);
}

extern "C" void VR_ClientPreMove(edict_t* ent)
{
    QVR_PROFILE("vr hand touches");
    hull::walkTestFrame(ent); // vr_hull_walktest: the random walk drives the player
    server::rebaseHands(ent);
    if (!active() || fallencam::isCamera(ent)) // (a co-op arena's fallen player: their hands touch nothing)
    {
        return;
    }

    waterFeedback(ent); // hands and guns slapping the water, wading
    handTouches(ent);
    weaponTouches(ent);
}

// SV_Physics_Client, before the move: a teleport, or a hand hanging from a ledge or mantling (vr_climb.cpp) instead of
// the move: 1 to the post-think, -1 the entity freed, 0 the move as usual.
extern "C" void VR_PortalClientCross(edict_t* ent);    // vr_portals.cpp
extern "C" void VR_PortalWalkTestTick(edict_t* ent);   // vr_portals_gates.cpp (vr_portals_walktest)
extern "C" void VR_PortalTeleportArrive(edict_t* ent); // vr_portals_gates.cpp (a teleport landing past a gate's plane)

extern "C" int VR_ClientSpecialMove(edict_t* ent)
{
    if (fallencam::isCamera(ent)) // (flies as noclip does: no portal, teleport or ledge)
    {
        return 0;
    }
    VR_PortalWalkTestTick(ent);
    VR_PortalClientCross(ent); // through a teleporter as the head reaches it (vr_portals_walk), then the move as usual
    const int teleport = VR_ClientTeleport(ent);
    if (teleport == 1 || teleport == -1)
    {
        return teleport;
    }
    VR_ProfileBegin("climb");
    const int climb = VR_ClientClimb(ent);
    VR_ProfileEnd();
    return climb;
}

extern "C" int VR_ClientTeleport(edict_t* ent)
{
    const VrMove* move = server::clientMove(ent);
    if (!move || !(move->vrBits0 & VRBITS0_TELEPORTING))
    {
        return 0;
    }
    if (hull::heightHold(ent) != 0)
    {
        Con_DPrintf("teleport refused: standing up under a low ceiling (vr_lowceil)\n");
        return 0;
    }

    if (!SV_RunThink(ent))
    {
        return -1;
    }
    Con_DPrintf("teleport: asked to %.0f %.0f %.0f from %.0f %.0f %.0f\n",
                move->teleportTarget.x,
                move->teleportTarget.y,
                move->teleportTarget.z,
                ent->v.origin[0],
                ent->v.origin[1],
                ent->v.origin[2]);

    // The client picks the target: accept it only within the teleport range (with some slack for
    // the arc) and where the player fits. (Written to turn a NaN away too.)
    const glm::vec3 target = move->teleportTarget;
    if (!(glm::distance(vec(ent->v.origin), target) <= za::max(vr_teleport_range.value, 100.f) * 1.5f + 64.f))
    {
        Con_DPrintf("teleport refused: %.0f units away\n", glm::distance(vec(ent->v.origin), target));
        return 0;
    }
    // Through seamless teleporters: the client says only where the aim ends. The server follows it from where it has him.
    teleport::Aim aim;
    const bool    through = (move->vrBits0 & protocol::moveTeleportThroughBit) != 0;
    if (through)
    {
        aim = teleport::serverResolve(ent, target);
        if (aim.landing == teleport::Landing::None)
        {
            Con_DPrintf("teleport refused: the aim lands nowhere (%d teleporters on the way)\n", aim.through);
            return 0;
        }
    }
    const glm::vec3 spot = through ? aim.spot : target;
    vec3_t          t{spot.x, spot.y, spot.z};
    if (SV_Move(t, ent->v.mins, ent->v.maxs, t, MOVE_NOMONSTERS, ent).startsolid)
    {
        Con_DPrintf("teleport refused: no room at %.0f %.0f %.0f\n", spot.x, spot.y, spot.z);
        return 0;
    }
    // Smooth + Teleport (his own vr_teleport_enabled 2, vr_teleport.cpp): from the ground only (not in the air,
    // swimming or hanging from a ledge, which is in the air too), arriving standing still: a walk's, a shove's or a
    // fall's momentum never carried through. (Teleport 1 as it always was.)
    const bool combined = static_cast<int>(clientprefs::of(vr_teleport_enabled, ent)) == 2;
    if (combined && (!(static_cast<int>(ent->v.flags) & FL_ONGROUND) || ent->v.waterlevel >= 2.f))
    {
        Con_DPrintf("teleport refused: not on the ground (Smooth + Teleport)\n");
        return 0;
    }
    const float before = VectorLength(ent->v.velocity);
    if (combined)
    {
        VectorCopy(vec3_origin, ent->v.velocity);
        if (f().vr_eshove_speed >= 0)
        {
            fieldFloat(ent, f().vr_eshove_speed) = 0.f; // (an enemy's shove sets the slide's velocity each frame: ended)
        }
    }

    Con_DPrintf("teleport: arrived at %.0f units a second (%.0f before)\n", VectorLength(ent->v.velocity), before);

    ent->v.teleport_time = static_cast<float>(qcvm->time) + 0.3f;
    if (f().carry_teleported >= 0)
    {
        // What the hands carry follows them from the player for a moment (vr_carry.qc VR_Carry_FollowTeleported), not
        // along a line from where it was, which a wall would cut (it was dropped as stuck).
        fieldFloat(ent, f().carry_teleported) = static_cast<float>(qcvm->time) + 0.3f;
    }
    if (aim.through > 0 && !teleport::serverPassages(ent, aim))
    {
        return ent->free ? -1 : 1; // (something on the way took him elsewhere)
    }
    for (int i = 0; i < 3; i++)
    {
        ent->v.origin[i] = ent->v.oldorigin[i] = spot[i];
    }
    VR_FindRadius_Dirty(ent); // (moved in C: findradius tests it by itself until it is linked)
    // Landed in a teleporter (teleport2: the aim goes through triggers; the start map's skill gates aimed into):
    // Quake's trigger_teleport fires as the post-think links him (touching it); a see-through gate (vr_portals_walk,
    // which QuakeC's teleport_touch leaves players to) carries him through as walking in would, once past its plane.
    SV_LinkEdict(ent, false);
    if (!through)
    {
        VR_PortalTeleportArrive(ent);
    }

    return 1;
}

// Physical walking in the play space: a second, horizontal move with collision.
extern "C" void VR_ClientRoomscaleMove(edict_t* ent)
{
    // With no room-scale move, through a teleporter the move just made took the torso into, now (with one, after it,
    // below): the tick's message then sends him carried, never past the gate's plane and not yet carried (the client's
    // eye already through it while the server's PVS was the source room's: the room seen lost its doors and floors for
    // a frame; archive/ROUND21.md, "A frame seen through after a teleporter").
    const VrMove* vrMove = server::clientMove(ent);
    if (!vrMove)
    {
        VR_PortalClientCross(ent);
        return;
    }

    // (Units per second of the world's time; the player's frame in its own time is longer: VR_PlayerMoveSpeedup.)
    glm::vec3 move = vrMove->roomscaleMove / static_cast<float>(VR_PlayerMoveSpeedup());
    // A remote player's walk within his budget (vr_moveguard.hpp: a walking head's; vr_net_permove's moves take it in
    // predict::serverQueue)
    if (const int slot = NUM_FOR_EDICT(ent) - 1; slot >= 0 && slot < svs.maxclients && netmove::serverSends(slot))
    {
        float v[3]{move.x, move.y, 0.f};
        moveguard::roomscale(slot, v, host_frametime, moveguard::unitsPerMetre(moveguard::slotScale(slot)));
        move = glm::vec3{v[0], v[1], move.z};
    }
    // (Standing up under a low ceiling, vr_lowceil: the body stays where it is, the head stopping past the lean's
    // radius as at a wall.)
    if ((move.x == 0.f && move.y == 0.f) || !ZA_ISFINITE(move.x) || !ZA_ISFINITE(move.y) || hull::heightHold(ent) != 0)
    {
        VR_PortalClientCross(ent);
        return;
    }

    vec3_t oldVelocity;
    VectorCopy(ent->v.velocity, oldVelocity);
    const float oldYaw = ent->v.v_angle[YAW]; // (the crossing turns v_angle by exactly the gate's yaw; angles[YAW] becomes the head's)
    ent->v.velocity[0] = move.x;
    ent->v.velocity[1] = move.y;
    VR_FindRadius_MayMove(ent); // (findradiusmoving's movers)
    ent->v.velocity[2] = 0.f;

    switch (static_cast<int>(ent->v.movetype))
    {
        case MOVETYPE_WALK:
        {
            // Walking in the room must not make the player airborne.
            const int onGround = static_cast<int>(ent->v.flags) & FL_ONGROUND;
            SV_CheckStuck(ent);
            SV_WalkMove(ent);
            ent->v.flags = static_cast<float>(static_cast<int>(ent->v.flags) | onGround);
            break;
        }
        case MOVETYPE_FLY:
            SV_FlyMove(ent, static_cast<float>(host_frametime), nullptr);
            break;
        case MOVETYPE_NOCLIP:
            VectorMA(ent->v.origin, static_cast<float>(host_frametime), ent->v.velocity, ent->v.origin);
            break;
        default:
            break;
    }

    // Test the completed room-scale move while its direction is still available.
    // A crossing also rotates the original stick/falling velocity into the new room.
    VR_PortalClientCross(ent);
    const float turn = glm::radians(ent->v.v_angle[YAW] - oldYaw);
    const float c = za::cos(turn), s = za::sin(turn);
    const glm::vec3 restored{oldVelocity[0] * c - oldVelocity[1] * s, oldVelocity[0] * s + oldVelocity[1] * c, oldVelocity[2]};
    ent->v.velocity[0] = restored.x;
    ent->v.velocity[1] = restored.y;
    ent->v.velocity[2] = restored.z;
    VR_FindRadius_MayMove(ent); // (findradiusmoving's movers)
}


// Locomotion follows the head, not the aiming hand.
extern "C" float* VR_MoveAngles(edict_t* ent, float* fallback)
{
    float* head = server::clientHeadAngles(ent);
    return head ? head : fallback;
}

extern "C" void VR_BeforePlayerPostThink(edict_t* ent)
{
    server::rebaseHands(ent);
}

extern "C" float VR_StepSize(float fallback)
{
    return active() ? vr_player_stepsize.value : fallback;
}

namespace
{

// The walkable floor each player last stood on (SV_FlyMove, SV_WalkMove's step down): its normal, and when.
struct GroundPlane
{
    glm::vec3 normal{0.f, 0.f, 1.f};
    double    time = -1.0;
};

za::Array<GroundPlane, MAX_SCOREBOARD + 1> groundPlanes{};

} // namespace

extern "C" int VR_CarvedGround(edict_t* ent, const trace_t* trace)
{
    const float up = trace->plane.normal[2];
    if (up <= 0.f || up > 0.7f || geomod::boxCount() == 0)
    {
        return VR_GRIP_NONE;
    }
    const int num = NUM_FOR_EDICT(ent);
    const int met = trace->ent ? NUM_FOR_EDICT(trace->ent) : 0;
    if (num < 1 || num > svs.maxclients || met <= 0 || static_cast<int>(trace->ent->v.solid) != SOLID_BSP)
    {
        return VR_GRIP_NONE; // (monsters walk as they did; a hole's faces are its pieces', not the world's)
    }
    float lo[3], hi[3];
    if (!hull::moveBox(ent, ent->v.mins, ent->v.maxs, lo, hi))
    {
        VectorCopy(ent->v.mins, lo);
        VectorCopy(ent->v.maxs, hi);
    }
    const int grip = geomodnet::carvedGround(mapresources::brushWorld(), trace->endpos, lo, hi, trace->plane.normal);
    return grip != VR_GRIP_NONE && brushes::ofEntityAt(met, geom::vec(trace->endpos)) != 0 ? grip : VR_GRIP_NONE;
}

extern "C" int VR_CarvedStepKept(edict_t* ent, const float* from, const trace_t* down)
{
    if (VR_CarvedGround(ent, down) != VR_GRIP_STEP)
    {
        return 0;
    }
    const auto box = [&](const float* a, const float* b)
    { return moveTrace(geom::vec(a), geom::vec(ent->v.mins), geom::vec(ent->v.maxs), geom::vec(b), MOVE_NORMAL, ent); };
    const auto stands = [&](const trace_t& t)
    { return t.plane.normal[2] > 0.7f || VR_CarvedGround(ent, &t) == VR_GRIP_STAND; };
    return geomodnet::carvedStepKept(from, ent->v.origin, ent->v.velocity, VR_StepSize(18.f), box, stands);
}

extern "C" int VR_CarvedWedged(edict_t* ent, const float* from, const float* vel, const trace_t* met)
{
    return geomodnet::carvedWedged(from, ent->v.origin, vel) && VR_CarvedGround(ent, met) == VR_GRIP_STEP;
}

extern "C" void VR_GroundPlaneMet(edict_t* ent, const float* normal)
{
    const int num = NUM_FOR_EDICT(ent);
    if (num >= 1 && num <= svs.maxclients && num < static_cast<int>(groundPlanes.size()))
    {
        groundPlanes[num] = {{normal[0], normal[1], normal[2]}, qcvm->time};
    }
}

// SV_Physics_Client, gravity just added (before: the velocity without it). On a walkable slope (vr_slope_walk) only the
// part of it into the slope is kept: the floor takes it all, and none of it is left along the slope, downhill. Quake
// keeps that part: about 5 units a second downhill every frame, which its friction takes away at once (that is why you
// don't slide where you stand); walking uphill from a standstill, it took most of what a slow stick adds a frame
// (10 x the wish speed a second): under about 75 units a second (a quarter stick) you never got going up a slope or a
// stairs' ramp, and once stopped there (a jump landing on it, the edge friction of MG1's start stairs) you crawled.
// Flat floors are Quake's exactly.
extern "C" void VR_GroundGravity(edict_t* ent, const float* before)
{
    const int num = NUM_FOR_EDICT(ent);
    if (num < 1 || num > svs.maxclients || num >= static_cast<int>(groundPlanes.size()) ||
        !(static_cast<int>(ent->v.flags) & FL_ONGROUND))
    {
        return;
    }
    const GroundPlane& g   = groundPlanes[num];
    const double       age = qcvm->time - g.time;
    // (steeper than 0.7: a hole's slope he stands on, vr_geomod_grip -- always: Quake's friction alone can't hold him)
    if (g.time < 0.0 || age < 0.0 || age > 0.1 || (!vr_slope_walk.value && g.normal.z > 0.7f) || g.normal.z >= 0.9999f)
    {
        return;
    }
    const glm::vec3 was{before[0], before[1], before[2]};
    const glm::vec3 added = geom::vec(ent->v.velocity) - was;
    const glm::vec3 now   = was + g.normal * glm::dot(added, g.normal);
    for (int i = 0; i < 3; ++i)
    {
        ent->v.velocity[i] = now[i];
        VR_FindRadius_MayMove(ent); // (findradiusmoving's movers)
    }
}

extern "C" void VR_OnWaterLevelChange(edict_t* ent, float oldWaterLevel)
{
    if (active() && f().lastwatertime >= 0 && ent->v.waterlevel != oldWaterLevel)
    {
        fieldFloat(ent, f().lastwatertime) = static_cast<float>(qcvm->time);
    }
}

#ifdef QVR_TRACY
namespace
{
constexpr vr_tracy_loc touchLinksZone{"VR touch links", "QVR", __FILE__, __LINE__, 0}; // a player's only
} // namespace
#endif

extern "C" int VR_TouchLinks(edict_t* ent)
{
    if (!active())
    {
        return 0;
    }

    // Unlike Ironwail's trigger-only area walk, hands can reach outside the body's box and touch
    // non-triggers: the edicts linked near the body's box and each hand's, triggers and solids (every
    // touchable one is linked: only SOLID_NOT isn't), found down the area nodes rather than by a scan
    // of every edict for every mover, and taken in edict order as that scan did (touch functions may
    // relink, hence the copy).
    const bool client = isClient(ent);
#ifdef QVR_TRACY
    // A player's (a few a tick): the touches round his body and hands, zoned (the C6 hitches: archive/ROUND22.md).
    const vr_tracy_loc* const zone = client ? &touchLinksZone : nullptr;
    if (zone)
        VR_TracyBeginLoc(zone);
#endif
    const int mark  = Temp_Mark();                         // (the temporary stack: zone.h)
    const int space = qcvm->num_edicts * (client ? 4 : 1); // Body, plus a player's feet and two hands.
    edict_t** list  = static_cast<edict_t**>(Temp_Alloc(space * sizeof(edict_t*)));
    int       found = 0;

    SV_AreaEdictsUnordered(ent->v.absmin, ent->v.absmax, list, &found, space);
    if (client && fieldFloatOr(ent, f().vr_flatscreen, 0.f) != 0.f)
    {
        // (and what lies under his feet: flatPickupUnderFeet)
        const float lo[3] = {ent->v.absmin[0], ent->v.absmin[1], ent->v.absmin[2] - flatFeetReach};
        SV_AreaEdictsUnordered(lo, ent->v.absmax, list, &found, space);
    }
    if (client)
    {
        // handsReach's, and a weapon's length more: a weapon's drawn shape reaches that far from its box.
        const glm::vec3 reach{handHalfSize + easyHandTouchBonus + weaponDrawnReach};
        for (const int ofs : {f().offhandpos, f().handpos})
        {
            const glm::vec3 hand  = fieldVec(ent, ofs);
            const float     lo[3] = {hand.x - reach.x, hand.y - reach.y, hand.z - reach.z};
            const float     hi[3] = {hand.x + reach.x, hand.y + reach.y, hand.z + reach.z};
            SV_AreaEdictsUnordered(lo, hi, list, &found, space);
        }
    }
    // Each edict is linked once. Only players have overlapping queries.
    if (found > 1)
    {
        za::quickSort(list, list + found);
        if (client)
            found = static_cast<int>(za::unique(list, list + found) - list);
    }

    int count = 0;
    for (int i = 0; i < found; i++)
    {
        edict_t* target = list[i];
        if (target == ent || target->free || !canBeTouched(target))
        {
            continue;
        }

        // (The body: lying down, only up to the lying box's top, VR_HullTouchTop: no trigger over a vent he crawls in.)
        const bool body = absBoxesOverlap(ent, target) && VR_HullTouchTop(ent) >= target->v.absmin[2];
        // (The hands: standing up under a low ceiling, vr_lowceil, nothing over his box -- a teleporter in the wall
        // over the vent his hands rise into as he gets up.)
        const bool hands = client && !body && handsReach(ent, target) && target->v.absmin[2] <= hull::heldReachTop(ent);
        if (body || hands || (client && flatPickupUnderFeet(ent, target)))
        {
            list[count++] = target;
        }
    }

    for (int i = 0; i < count; i++)
    {
        edict_t* target = list[i];
        if (target->free || ent->free)
        {
            continue;
        }

        touch(ent, target);
        if (client && !target->free)
        {
            QVR_TRACY_SCOPE(handZone, "VR hand touch");
            handTouch(ent, target);
        }
    }

    Temp_FreeToMark(mark);
#ifdef QVR_TRACY
    if (zone)
        VR_TracyEnd();
#endif
    return 1;
}

extern "C" int VR_ExpandAbsBox(edict_t* ent)
{
    if (!active() || !hasFlag(ent, FL_EASYHANDTOUCH))
    {
        return 0;
    }

    ent->v.absmin[0] -= easyHandTouchBonus;
    ent->v.absmin[1] -= easyHandTouchBonus;
    ent->v.absmax[0] += easyHandTouchBonus;
    ent->v.absmax[1] += easyHandTouchBonus;
    return 1;
}

extern "C" float VR_MissileExtent(float fallback)
{
    return vr_gameplayfix_missilesize.value > 0.f ? vr_gameplayfix_missilesize.value : fallback;
}

namespace qvr::physics
{
void propTouchStats_f()
{
    Con_Printf("prop touch verification: %llu callbacks checked\n", static_cast<unsigned long long>(touchVerified));
}

void testHandContact_f()
{
    if (Cmd_Argc() < 3)
    {
        Con_Printf("usage: vr_test_handcontact <hand: 0 off, 1 main> <0|1>\n");
        return;
    }
    testHandContact[atoi(Cmd_Argv(1)) == 0 ? 0 : 1] = atoi(Cmd_Argv(2)) != 0;
}

void grabBench(); // (below: in the server's progs)

void grabBench_f()
{
    if (!sv.active)
    {
        Con_Printf("vr_agrunt_grab_bench: no game\n");
        return;
    }
    qcvm_t* const old = qcvm;
    if (old != &sv.qcvm)
    {
        if (old)
        {
            PR_SwitchQCVM(nullptr);
        }
        PR_SwitchQCVM(&sv.qcvm);
    }
    grabBench();
    if (old != &sv.qcvm)
    {
        PR_SwitchQCVM(nullptr);
        if (old)
        {
            PR_SwitchQCVM(old);
        }
    }
}

void grabBench()
{
    // The armed monsters' weapon nearest your main hand, your main fist against it (held::benchFistGap).
    edict_t* player = progs::playerBySlot(0);
    if (!player || held::fist(1).empty())
    {
        Con_Printf("vr_agrunt_grab_bench: no player or no fist\n");
        return;
    }
    const glm::vec3 hand  = fieldVec(player, f().handpos);
    edict_t*        best  = nullptr;
    float           bestD = 1e30f;
    progs::forEachEdict(1,
                        [&](edict_t* e)
    {
        if (armedWeapon(e))
        {
            const float d = glm::distance(hand, vec(e->v.origin));
            if (d < bestD)
            {
                bestD = d;
                best  = e;
            }
        }
    });
    if (!best)
    {
        Con_Printf("vr_agrunt_grab_bench: no armed monster's weapon\n");
        return;
    }
    held::fistInWorld(1, hand, fieldVec(player, f().handrot), physicsScratch.armedFist);
    const float m2u = units::metresToUnits();
    held::benchFistGap(best,
                       physicsScratch.armedFist,
                       vr_carry_grab_bias.value * 0.01f * m2u + vr_agrunt_grab_slack.value * 0.01f * m2u,
                       Cmd_Argc() > 1 ? atoi(Cmd_Argv(1)) : 200);
}

bool weaponOnHandOnly(edict_t* weapon, edict_t* player, int hand)
{
    if (!weapon || !player || hand < 0 || hand > 1 || !weaponByFist(weapon))
    {
        return false;
    }
    // (`which`, the touch stage's hand, is the same 0 or 1.)
    return weaponAgainstHand(weapon, player, hand) &&
           !held::grabTouch(weapon, player, hand, weaponGrabSlack(weapon, player, hand));
}

bool handAtWeaponHandle(edict_t* weapon, edict_t* player, int hand)
{
    if (!weapon || !player || hand < 0 || hand > 1)
    {
        return true; // (nothing to measure: by its handle, as before)
    }
    return weaponHandleDistance(weapon, player, hand) <=
           za::max(vr_weapon_grab_anywhere_min.value, 0.f) * 0.01f * units::metresToUnits();
}

namespace
{
// Whether `player`'s hand (0 off, 1 main) is on (handOn) a thing near it that `which` picks.
[[nodiscard]] bool fistOnNear(edict_t* player, int hand, bool (*which)(edict_t*))
{
    if (!player || hand < 0 || hand > 1)
    {
        return false;
    }
    const glm::vec3 at    = fieldVec(player, hand == 0 ? f().offhandpos : f().handpos);
    const float     reach = handHalfSize + weaponDrawnReach;
    const float     lo[3] = {at.x - reach, at.y - reach, at.z - reach};
    const float     hi[3] = {at.x + reach, at.y + reach, at.z + reach};
    const int       mark  = Temp_Mark(); // (the temporary stack: zone.h)
    const int       space = qcvm->num_edicts;
    edict_t**       list  = static_cast<edict_t**>(Temp_Alloc(space * sizeof(edict_t*)));
    int             found = 0;
    SV_AreaEdictsUnordered(lo, hi, list, &found, space);
    bool on = false;
    for (int i = 0; i < found && !on; i++)
    {
        on = !list[i]->free && which(list[i]) && handOn(list[i], player, hand == 0 ? HAND_OFF : HAND_MAIN);
    }
    Temp_FreeToMark(mark);
    return on;
}

// A blade stuck in something (.vr_stick_kind: the level, a prop, a body; vr_axestick.cpp) a hand takes by its
// .handtouch: a thrown weapon, a loose bayonet.
[[nodiscard]] bool stuckBlade(edict_t* ent)
{
    return fieldFloatOr(ent, f().vr_stick_kind, 0.f) > 0.f && fieldFunc(ent, f().handtouch);
}
} // namespace

bool fistOnArmedWeapon(edict_t* player, int hand)
{
    return fistOnNear(player, hand, armedWeapon);
}

bool fistOnStuckBlade(edict_t* player, int hand)
{
    return fistOnNear(player, hand, stuckBlade);
}

float armedGrabGap(edict_t* weapon, edict_t* player, int hand, float& allowed, bool& swept)
{
    // (handOn's armed weapon branch, keep in step: its allowance, the fist against the drawn surface, then its sweep.)
    allowed = 0.f;
    swept   = false;
    if (!weapon || !player || weapon->free || hand < 0 || hand > 1 || held::fistOf(player, hand).empty() ||
        !armedWeapon(weapon))
    {
        return ZA_FLOAT_MAX;
    }
    const float m2u = units::metresToUnits();
    allowed         = armedAllowance(weapon);
    held::fistInWorld(player,
                      hand,
                      fieldVec(player, hand == 0 ? f().offhandpos : f().handpos),
                      fieldVec(player, hand == 0 ? f().offhandrot : f().handrot),
                      physicsScratch.armedFist);
    bool  surface = true;
    float gap     = armedFistGap(weapon, za::max(allowed, 0.25f * m2u), allowed, true, surface);
    if (!surface)
    {
        return ZA_FLOAT_MAX;
    }
    if (gap > allowed)
    {
        const float s = sweptFistGap(weapon, allowed, true);
        swept         = s <= allowed;
        gap           = za::min(gap, s);
    }
    return gap;
}

edict_t* armedWeaponOver(edict_t* body, edict_t* player, int hand, int part)
{
    if (!body || !player || hand < 0 || hand > 1 || body->v.health <= 0.f)
    {
        return nullptr;
    }
    const glm::vec3 at    = fieldVec(player, hand == 0 ? f().offhandpos : f().handpos);
    const float     reach = handHalfSize + weaponDrawnReach;
    const float     lo[3] = {at.x - reach, at.y - reach, at.z - reach};
    const float     hi[3] = {at.x + reach, at.y + reach, at.z + reach};
    const int       mark  = Temp_Mark(); // (the temporary stack: zone.h)
    const int       space = qcvm->num_edicts;
    edict_t**       list  = static_cast<edict_t**>(Temp_Alloc(space * sizeof(edict_t*)));
    int             found = 0;
    SV_AreaEdictsUnordered(lo, hi, list, &found, space);
    const bool byLimb   = vr_agrunt_rag_limb_grab.value != 0.f && part >= 0;
    edict_t*   onWeapon = nullptr;
    edict_t*   onLimb   = nullptr;
    float      least    = ZA_FLOAT_MAX;
    for (int i = 0; i < found; i++)
    {
        edict_t* w = list[i];
        if (w->free || !armedWeapon(w) || PROG_TO_EDICT(w->v.owner) != body || armedRagdollOwner(w) != body)
        {
            continue;
        }
        // The fist on its drawn shape (Show Disarm Volumes' measure); no fist known: the hand's point in its drawn box.
        float       allowed = held::fistOf(player, hand).empty() ? armedAllowance(w) : 0.f;
        bool        swept   = false;
        const float gap     = held::fistOf(player, hand).empty()
                                  ? (held::nearDrawn(w, at, armedAllowance(w)) ? 0.f : ZA_FLOAT_MAX)
                                  : armedGrabGap(w, player, hand, allowed, swept);
        const bool  fist    = !held::fistOf(player, hand).empty();
        if (gap <= za::max(allowed, 0.f) && gap < least && !(fist && fistOnForearm(w)))
        {
            least    = gap;
            onWeapon = w;
        }
        // The part its weapon rides (QC VR_AG_RagProp: .vr_ag_rb, the bone + 1: the model's own hidden gun, a loose
        // piece welded in the hand holding it, or a hand), or the arm of that hand; and the fist on the hand itself,
        // not its forearm (a hold on the limb: his note 2026-12-24 20:45).
        const int rides = static_cast<int>(fieldFloatOr(w, f().vr_ag_rb, 0.f)) - 1;
        bool      onArm = byLimb && box3d::ragdollWeaponHold(NUM_FOR_EDICT(body), rides, part, vec(w->v.origin));
        if (onArm)
        {
            const FistOnArms arms = fist ? fistOnArms(w) : FistOnArms{};
            onArm = arms.hand < ZA_FLOAT_MAX
                        ? arms.handTouch <= armedAllowance(w) && arms.hand <= arms.forearm + wristSlack()
                        : glm::distance(at, vec(w->v.origin)) <= handHalfSize + armedAllowance(w); // (no hand drawn)
        }
        if (vr_debug_ragdoll.value >= 2.f)
        {
            Con_Printf("ragdoll: %d hand %d: its weapon %d %.1f units off (allowed %.1f), rides part %d; the hand on part %d%s\n",
                       NUM_FOR_EDICT(body),
                       hand,
                       NUM_FOR_EDICT(w),
                       gap,
                       allowed,
                       rides,
                       part,
                       onArm ? ", the hand holding it" : "");
        }
        if (onArm)
        {
            onLimb = onLimb ? onLimb : w;
        }
    }
    Temp_FreeToMark(mark);
    return onWeapon ? onWeapon : onLimb;
}

int corpseYields()
{
    return corpseYieldCount;
}
} // namespace qvr::physics
