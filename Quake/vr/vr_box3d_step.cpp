#include "q_types.h"
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/mat3x3.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/matrix.hpp>
#include <glm/trigonometric.hpp>
#include <glm/gtc/constants.hpp>
#include <glm/gtc/quaternion.hpp>
#include "q_defs.h"
#include "q_limits.h"
#include "sys.h"
#include "common.h"
#include "bspfile.h"
#include "zone.h"
#include "pr_comp.h"
#include "progs.h"
#include "server.h"
#include "console.h"
#include "gl_model.h"
#include "world.h"
#include "host.h"
#include "Zancle/Algorithm/Find.hpp"
#include "Zancle/Base/GetArraySize.hpp"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/PtrDiffT.hpp"
#include "Zancle/Base/Swap.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Ceil.hpp"
#include "Zancle/Math/Exp.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/Vocabulary/Pair.hpp"
#include "vr_engine_server.hpp"
#include "vr_ad_monsters.hpp"
#include "vr_axestick.hpp"
#include "vr_hitmodel.hpp"
#include "vr_mem_reset.hpp"
#include "vr_svtickprof.h"
#include "vr_modelmetadata.hpp"
#include "vr_physsound.hpp"
#include "vr_profile.hpp"
#include "vr_props.hpp"
#include "vr_ragactive.hpp"
#include "vr_ragdoll.hpp"
#include "vr_ragtest.hpp"
#include "vr_server.hpp"
#include "vr_units.hpp"
#include "vr_weapons.hpp"
#include "vr_trace_server.hpp"
#include "vr_progs.hpp"
#include "vr_tracy.h"
// vr_box3d_step.cpp -- the step: before it (spin align, lifts, liquids, slides), after it (sounds, falls, impacts,
// touches) and VR_PhysicsFrameEnd.
// Split from vr_box3d.cpp (see its comment for the whole); the shared declarations are in
// vr_box3d_internal.hpp.

#include "vr_box3d_internal.hpp"
#include "vr_decals.hpp"
#include "vr_geomod_water.hpp"
#include "vr_material_shared.h"
#include "vr_move.hpp"
#include "vr_nav.hpp"
#include "vr_navfollow.hpp"
#include "vr_ragtool.hpp"
#include "vr_timescale.hpp"
#include "cvars/vr_cvars_box3d.hpp"
#include "cvars/vr_cvars_debug.hpp"
#include "cvars/vr_cvars_kdtrig.hpp"
#include "cvars/vr_cvars_knockdown.hpp"
#include "tunables/vr_tunables_kdtrig.hpp"
#include "tunables/vr_tunables_misc_b.hpp"
#include "tunables/vr_tunables_misc_i.hpp"
#include "tunables/vr_tunables_misc_l.hpp"
#include "tunables/vr_tunables_misc_p.hpp"
#include "tunables/vr_tunables_misc_r.hpp"
#include "tunables/vr_tunables_shootlights.hpp"
#include "vr_shootlights.hpp"
#include "tunables/vr_tunables_ragdoll.hpp"
#include "tunables/vr_tunables_ragimpact.hpp"
#include "tunables/vr_tunables_throw.hpp"
#include "Zancle/Algorithm/Sort.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strncmp.hpp"
#include "Zancle/Container/Array.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sqrt.hpp"
#include "vr_api_progs.h"

namespace box3d::detail
{
namespace
{
// Monsters and other damageable things a thrown prop's thin shape would slip past, within the larger hit box
// (vr_throw_hitbox) along its flight this frame (the old solver's touchNearby). While its throw lasts (QC's .throwhit
// QVR_THROWHIT_NEVER_HIT, 0), also loose gibs and heads that take damage (MOVE_HITGIBS, as missiles meet them; not
// held ones, which are SOLID_NOT): they are props, and Box3D reports two props meeting after the step, when the bounce
// has already spent the thrown thing's speed, so the throw's hit was too slow to hurt (forcegrabbable_touch).
void touchNearby(edict_t* ent, const glm::vec3& from, const glm::vec3& to)
{
    const float half = vr_throw_hitbox.value;
    if (half <= 0.f)
    {
        return;
    }
    const int      throwhit = fields().throwhit;
    const bool     thrown   = throwhit >= 0 && fieldFloat(ent, throwhit) == 0.f;
    edict_t* const worldEnt = qcvm->edicts;
    // Fast broadphase: touchNearby only impacts damageable non-world entities. When no damageable entity lies near
    // the prop's 1-tick swept AABB, skip SV_Move (which clips against the carved world and all static BSPs). As far
    // out as SV_Move itself looks: the tolerance, and a model reaching out of its box (an ogre's chainsaw).
    {
        const float pad = half + hitmodel::tolerance(hitmodel::Class::Thrown) + static_cast<float>(MOVE_HITMODEL_REACH) + 1.f;
        vec3_t   lo{za::min(from.x, to.x) - pad, za::min(from.y, to.y) - pad, za::min(from.z, to.z) - pad};
        vec3_t   hi{za::max(from.x, to.x) + pad, za::max(from.y, to.y) + pad, za::max(from.z, to.z) + pad};
        edict_t* nearEdicts[64];
        int      nNear = 0;
        // Only asking whether to trace. SV_Move still picks the first impact in link order.
        SV_AreaEdictsUnordered(lo, hi, nearEdicts, &nNear, 64);
        if (nNear < 64)
        {
            edict_t* const owner = PROG_TO_EDICT(ent->v.owner);
            // SV_ClipToLinks passes through non-solid gibs once the throw has hit. A tossed
            // prop is neither a flying missile (VR_ItemShotClip) nor a shot (VR_ShotTargetClip).
            const int  move     = static_cast<int>(ent->v.movetype);
            const bool passGibs = !thrown && (move == MOVETYPE_TOSS || move == MOVETYPE_BOUNCE);
            bool       anyHit   = false;
            for (int i = 0; i < nNear; ++i)
            {
                edict_t* const e = nearEdicts[i];
                if (e && !e->free && e != ent && e != worldEnt && e != owner && e->v.takedamage != 0.f)
                {
                    if (passGibs && e->v.solid == SOLID_NOT_BUT_TOUCHABLE && NUM_FOR_EDICT(e) > svs.maxclients)
                        continue;
                    anyHit = true;
                    break;
                }
            }
            if (!anyHit)
            {
                return;
            }
        }
    }
    vec3_t start, end, mins{-half, -half, -half}, maxs{half, half, half};
    store(from, start);
    store(to, end);
    world->pre.svMoves += stepTiming ? 1u : 0u;
    // Precise hits (vr_hitmodel.cpp): a monster is met at its model as drawn, grown by the hit box's
    // half-size and the thrown tolerance, not at its box.
    const int precise = MOVE_HITMODEL | (static_cast<int>(hitmodel::Class::Thrown) << MOVE_HITMODEL_CLASS_SHIFT);
    const trace_t tr = SV_Move(start, mins, maxs, end, (thrown ? (MOVE_NORMAL | MOVE_HITGIBS) : MOVE_NORMAL) | precise, ent);
    edict_t* hit = tr.ent;
    if (!hit || hit == worldEnt || hit->free || hit == PROG_TO_EDICT(ent->v.owner) || hit->v.takedamage == 0.f)
    {
        return;
    }
    SV_Impact(ent, hit);
}

// A symmetric 3x3's eigenvalues (ascending) and unit eigenvectors (the columns of `vectors`, in the same order):
// Jacobi's rotations.
void eigenSymmetric(const glm::mat3& m, glm::vec3& values, glm::mat3& vectors)
{
    float a[3][3];
    float v[3][3] = {{1.f, 0.f, 0.f}, {0.f, 1.f, 0.f}, {0.f, 0.f, 1.f}};
    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            a[i][j] = m[j][i];
        }
    }
    for (int sweep = 0; sweep < 16; sweep++)
    {
        const float off  = a[0][1] * a[0][1] + a[0][2] * a[0][2] + a[1][2] * a[1][2];
        const float diag = a[0][0] * a[0][0] + a[1][1] * a[1][1] + a[2][2] * a[2][2];
        if (off <= 1e-14f * diag)
        {
            break;
        }
        for (int p = 0; p < 2; p++)
        {
            for (int q = p + 1; q < 3; q++)
            {
                if (a[p][q] == 0.f)
                {
                    continue;
                }
                const float theta = (a[q][q] - a[p][p]) / (2.f * a[p][q]);
                const float t     = (theta >= 0.f ? 1.f : -1.f) / (za::abs(theta) + za::sqrt(theta * theta + 1.f));
                const float c = 1.f / za::sqrt(t * t + 1.f), sn = t * c;
                for (int k = 0; k < 3; k++) // a J: its columns p and q
                {
                    const float akp = a[k][p], akq = a[k][q];
                    a[k][p] = c * akp - sn * akq;
                    a[k][q] = sn * akp + c * akq;
                }
                for (int k = 0; k < 3; k++) // J^T a: its rows p and q
                {
                    const float apk = a[p][k], aqk = a[q][k];
                    a[p][k] = c * apk - sn * aqk;
                    a[q][k] = sn * apk + c * aqk;
                }
                for (int k = 0; k < 3; k++) // v J
                {
                    const float vkp = v[k][p], vkq = v[k][q];
                    v[k][p] = c * vkp - sn * vkq;
                    v[k][q] = sn * vkp + c * vkq;
                }
            }
        }
    }
    int order[3]{0, 1, 2};
    za::quickSort(order, order + za::getArraySize(order), [&](int x, int y) { return a[x][x] < a[y][y]; });
    for (int i = 0; i < 3; i++)
    {
        values[i]  = a[order[i]][order[i]];
        vectors[i] = glm::normalize(glm::vec3{v[0][order[i]], v[1][order[i]], v[2][order[i]]});
    }
}

// Times Spin Alignment for this thing thrown: its weapon's (Weapon Weights) or its own (Held Object Weights).
[[nodiscard]] float spinAlignOf(const qmodel_t* model)
{
    if (!model)
    {
        return 1.f;
    }
    if (const int slot = weapons::slotForModel(model); slot >= 0)
    {
        return za::max(weapons::value(slot, weapons::Key::SpinAlign), 0.f);
    }
    return za::max(props::valueFor(model, props::Key::SpinAlign), 0.f);
}

// A throw in the air (Slot::flight: from the hand until it first touches anything, so Box3D's contacts are left alone):
// its spin turned towards end over end about its steadiest axis, as a thrown axe, knife or rod settles in the air.
// Its body's inertia (its hull's) has three principal axes: a spin about the one it resists turning about the most (an
// axe's: square to its blade's plane, end over end) is stable; about the middle one, unstable (the tennis racket's
// flip, which Box3D's gyroscopic term reproduces); about the least (along the handle), stable only without losses. A
// real throw loses a little to the air and to flexing and so settles on the first; here the spin about the other two
// dies away at vr_throw_spin_align a second times how long it is ((1 - least / most inertia)^2: a box or a ball keeps
// its tumble), and ten times faster for a flat one, whose steadiest axis stands out (a blade: an axe, a sword; a rod
// or a gib, round, a tenth: any turn across its length will do, and the middle one's is kept).
void spinAlign(Slot& s, float dt)
{
    const float strength = za::max(vr_throw_spin_align.value, 0.f) * spinAlignOf(s.model);
    if (strength <= 0.f || dt <= 0.f)
    {
        return;
    }
    const b3Matrix3 li = b3Body_GetLocalRotationalInertia(s.body);
    const glm::mat3 inertia{glmv(li.cx), glmv(li.cy), glmv(li.cz)};
    glm::vec3       moments;
    glm::mat3       axes;
    eigenSymmetric(inertia, moments, axes);
    if (moments.z <= 0.f)
    {
        return;
    }
    const float     elong    = 1.f - za::max(moments.x, 0.f) / moments.z;
    const float     distinct = (moments.z - moments.y) / moments.z;
    const float     flat     = za::clamp((distinct - 0.02f) / 0.1f, 0.f, 1.f);
    const float     k        = strength * elong * elong * (0.1f + 0.9f * flat);
    const float     middle   = k * flat;
    const glm::mat3 r        = glm::mat3_cast(fromB3(b3Body_GetRotation(s.body)));
    const glm::vec3 w        = glmv(b3Body_GetAngularVelocity(s.body));
    const float     rate     = glm::length(w);
    const glm::vec3 local    = glm::transpose(r) * w;
    glm::vec3       c{glm::dot(local, axes[0]), glm::dot(local, axes[1]), glm::dot(local, axes[2])};
    if (k <= 0.f || rate < 1e-3f)
    {
        return;
    }
    // Its angular momentum's size is kept (what the air and flexing take is energy, not momentum): a spin moved onto
    // the steadiest axis is slower by the ratio of the inertias (an axe spun about its handle ends turning end over end
    // at a fifth of the rate).
    const float momentum = glm::length(moments * c);
    c.x *= za::exp(-k * dt);
    c.y *= za::exp(-middle * dt);
    const float left = glm::length(moments * c);
    if (left < 1e-9f)
    {
        return;
    }
    c *= za::min(momentum / left, 1.5f);
    b3Body_SetAngularVelocity(s.body, b3v(r * (axes[0] * c.x + axes[1] * c.y + axes[2] * c.z)));
}

// A pointed blade thrown (a sword, the dagger: axestick::pointLine) steadies towards its point in the air (his notes
// 2026-11-15 00:03: "if the throw is good enough there should be some force that stabilizes it toward the point"; 03:21: "it
// always seems to immediately start spinning a lot ... give me tweakable values that can go to extreme levels"): a damped
// spring turning its blade's line towards its flight, as a well thrown knife flies, for vr_throw_point_time s after the
// throw (fading out over it). A hand lets a blade go turning over: replayed, his overhand throw left 136 degrees off its
// flight (its point up and back) tumbling at 12.5 rad/s across the blade, so the gates are the release's and wide: any
// angle (vr_throw_point_angle, 180), the whole help up to half of vr_throw_point_spin turns a second across the blade and
// none from it (3: a spin given on purpose, near the hand's most, stays a spin). The spring (400/s^2 per radian at
// Point-First Settling 1: about 0.15 s to come round) is damped critically (vr_throw_point_damp 1: the release's tumble
// across the blade taken out as it comes round, no overshoot; less: it swings past and back; more: slower, the spin
// killed first). Its turn about its own length (a spiral) is left; the Box3D spin alignment waits while it acts.
constexpr float pointStiff     = 400.f; // 1/s^2: the spring, per radian off, at Point-First Settling 1 (times it)
constexpr float pointMaxAccel  = 600.f; // rad/s^2: the most it turns the blade at 1 (times it)
constexpr float pointSpeedFrom = 3.f;   // m/s: no help slower ...
constexpr float pointSpeedFull = 8.f;   // ... full help from here
constexpr int   revGripFlag    = 8192;  // QC's QVR_WPNFLAG_REVGRIP: thrown from the reverse grip (revthrow)
constexpr float revStiff       = 2.f;   // the spring (1 + this * L) times as stiff at reverse grip leniency L ...
constexpr float revTumble      = 3.f;   // ... steadying tumbles up to (1 + this * L) times Point-First Settling: Tumble
// Returns its share of help this step (0: none; spinAlign then).
float pointAlign(Slot& s, edict_t* ent, float dt)
{
    const float age = s.flightAge;
    s.flightAge += dt;
    // (the longest either set may act: past it, nothing to look up)
    if (dt <= 0.f || age >= vr_throw_point_time.value * za::max(1.f, vr_throw_point_dagger_time.value))
    {
        return 0.f;
    }
    glm::vec3 hand, tip;
    if (!axestick::pointLine(ent, hand, tip))
    {
        return 0.f;
    }
    // This blade's leniency (weapons.txt throw_point: the dagger's, a short light blade leaving the hand tumbling faster,
    // more; his note 2026-11-15): its tumble limit and its spring's strength times it. A blade more lenient than the
    // swords (the dagger) takes its own set too, times the swords' (Dagger Settling; his note 2026-11-16; 1: the same).
    const float lenient = axestick::pointLeniency(ent);
    const bool  dagger  = lenient > 1.f;
    const float settle  = za::max(vr_throw_point_align.value * (dagger ? vr_throw_point_dagger_align.value : 1.f), 0.f);
    const float window  = vr_throw_point_time.value * (dagger ? vr_throw_point_dagger_time.value : 1.f);
    if (settle <= 0.f || window <= 0.f || age >= window)
    {
        return 0.f;
    }
    const glm::vec3 d      = glm::normalize(tip - hand);
    const glm::vec3 v      = glmv(b3Body_GetLinearVelocity(s.body)); // (m/s)
    const float     speed  = glm::length(v);
    const glm::vec3 way    = speed > 1e-4f ? v / speed : d;
    const float     off    = za::atan2(glm::length(glm::cross(d, way)), glm::dot(d, way));
    glm::vec3       w      = glmv(b3Body_GetAngularVelocity(s.body));
    glm::vec3       across = w - d * glm::dot(w, d);
    if (age <= 0.f)
    {
        // Thrown from the reverse grip (revthrow: QVR_WPNFLAG_REVGRIP kept on the thrown weapon, DropWeaponInHandScaled): its
        // leniency, a pole weapon's or a blade's; the wrist snap's tumble across it cut by as much as it leaves the hand.
        const bool rev = (static_cast<int>(fieldFloatOr(ent, fields().weaponflags, 0.f)) & revGripFlag) != 0;
        s.flightRev = rev ? za::max(axestick::pointPole(ent) ? vr_throw_point_rev_pole.value : vr_throw_point_rev_blade.value,
                                    0.f)
                          : 0.f;
        if (s.flightRev > 0.f)
        {
            const glm::vec3 cut = across * za::min(s.flightRev, 1.f);
            w -= cut;
            across -= cut;
            b3Body_SetAngularVelocity(s.body, b3v(w));
        }
        s.flightOff    = off; // (the release's: the gates)
        s.flightTumble = glm::length(across);
        s.flightSpeed  = speed;
    }
    // A drop, not a throw (bayostick, his answer 2026-12-03: a bayonet gun "Same behavior as any other pointy blade
    // such as a dagger or sword"): let go of slower than pointSpeedFrom, no help at all. Falling, it passed that speed
    // in a fraction of a second, and the spring turned a blade dropped lying flat point down into the floor: the dagger
    // and the bayonet shotgun stuck, the longer sword turned too slowly to (vr_systems_test 42).
    if (s.flightSpeed < pointSpeedFrom)
    {
        return 0.f;
    }
    const float rev      = s.flightRev;
    const float strength = settle * (1.f + revStiff * rev);
    float       fast     = za::clamp((speed - pointSpeedFrom) / (pointSpeedFull - pointSpeedFrom), 0.f, 1.f);
    if (speed >= pointSpeedFrom)
    {
        fast += (1.f - fast) * za::min(rev, 1.f); // (reversed: full help from the slowest throw it helps)
    }
    const float spinTurns  = vr_throw_point_spin.value * (dagger ? vr_throw_point_dagger_spin.value : 1.f) *
                             (1.f + revTumble * rev);
    const float tumbleMost = za::max(spinTurns, 0.f) * glm::two_pi<float>() * lenient;
    const float calm = tumbleMost > 0.f ? za::clamp((tumbleMost - s.flightTumble) / (0.5f * tumbleMost), 0.f, 1.f) : 0.f;
    const float gate  = vr_throw_point_angle.value * (dagger ? vr_throw_point_dagger_angle.value : 1.f);
    const bool  aimed = glm::degrees(s.flightOff) <= za::max(gate, 0.f);
    const float fade  = 1.f - (age / window) * (age / window);
    const float share = aimed ? calm * fast * fade : 0.f;
    if (vr_debug_box3d.value != 0.f && (age <= 0.f || static_cast<int>(age * 20.f) != static_cast<int>((age + dt) * 20.f)))
    {
        Con_Printf("pointalign: %d age %.2f off %.0f deg across %.1f along %.1f rad/s speed %.1f m/s share %.2f (x%.2f, reversed %.2f)\n",
                   NUM_FOR_EDICT(ent),
                   age,
                   glm::degrees(off),
                   glm::length(across),
                   glm::dot(w, d),
                   speed,
                   share,
                   lenient,
                   rev);
    }
    if (share <= 0.f)
    {
        return 0.f;
    }
    // The way to turn: square to the line and its flight; flying (nearly) handle first, on with the tumble it has.
    glm::vec3 axis    = glm::cross(d, way);
    float     axisLen = glm::length(axis);
    if (axisLen < 1e-3f)
    {
        axis    = across;
        axisLen = glm::length(axis);
    }
    axis              = axisLen > 1e-6f ? axis / axisLen : glm::vec3{0.f};
    const float k     = pointStiff * strength * lenient;
    const float damp  = vr_throw_point_damp.value * (dagger ? vr_throw_point_dagger_damp.value : 1.f);
    const float c     = za::max(damp, 0.f) * 2.f * za::sqrt(k);
    glm::vec3   accel = (axis * (k * off) - across * c) * share;
    const float a     = glm::length(accel);
    const float most  = pointMaxAccel * strength * lenient;
    if (a > most)
    {
        accel *= most / a;
    }
    b3Body_SetAngularVelocity(s.body, b3v(w + accel * dt));
    return share;
}

// questspikes3 (his "the framerate dips when gore/particles are created"): past vr_box3d_gibs_awake_max gore and
// debris props awake (Standalone), the slowest of them (under vr_box3d_gibs_awake_speed: lying, sliding, rolling, not
// flying) settle: damped hard and asleep under that speed (Box3D's sleep after half a second under it, its island
// with it: a gib against a moving ragdoll stays awake with it). A burst's tail of 100-200 bodies awake was 1-1.4 ms of
// the Quest's step a frame for ~3 s (questspikes2's crowd blast).
namespace
{
struct GibSpeed
{
    float speed;
    int   num;
};
} // namespace

void capAwakeGibs()
{
    const int most = static_cast<int>(vr_box3d_gibs_awake_max.value);
    if (most <= 0 && !stepTiming) // (counted for vr_physics_steptime either way)
    {
        return;
    }
    constexpr int                 listMost = 512;
    za::Array<GibSpeed, listMost> list{};
    int                           n = 0;
    for (int num = nextActiveSlot(0);
         num > 0 && num < static_cast<int>(world->slots.size()) && num < qcvm->num_edicts && n < listMost;
         num = nextActiveSlot(num))
    {
        const Slot& s = world->slots[num];
        if (s.kind != Kind::Prop || !s.gib || B3_IS_NULL(s.body) || !b3Body_IsAwake(s.body))
        {
            continue;
        }
        list[static_cast<za::SizeT>(n++)] = GibSpeed{b3Length(b3Body_GetLinearVelocity(s.body)), num};
    }
    world->gibsAwake     = n;
    world->gibsAwakeMost = za::max(world->gibsAwakeMost, n);
    if (most <= 0 || n <= most)
    {
        return;
    }
    za::quickSort(list.begin(), list.begin() + n, [](const GibSpeed& a, const GibSpeed& b) { return a.speed < b.speed; });
    const float limit = za::max(vr_box3d_gibs_awake_speed.value, 0.f);
    for (int i = 0; i < n - most && list[static_cast<za::SizeT>(i)].speed < limit; i++)
    {
        const b3BodyId body = world->slots[list[static_cast<za::SizeT>(i)].num].body;
        b3Body_SetSleepThreshold(body, limit);
        b3Body_SetLinearDamping(body, 2.f);
        b3Body_SetAngularDamping(body, 4.f);
        world->gibsSettled++;
    }
}

// Before the step, for each awake prop: the hit box along its flight, then the water (the old solver's waterStep,
// once a frame: the lift by how deep it is, the drag, floating flat, the bob).
void beforeStep(float dt)
{
    const float      g      = sv_gravity.value;
    const bool       timing = stepTiming; // (vr_physics_steptime: World::PreStats)
    World::PreStats& pre    = world->pre;
    const double     t0     = timing ? Sys_DoubleTime() : 0.0;
    {
        // (box3dpre) the floods and the carved world as they are: the kept columns' (submergedKept), the resting floaters'
        const geomodwater::Stats ws = geomodwater::stats();
        world->floodEpoch           = (static_cast<za::U32>(ws.builds) * 2654435761u) ^ ws.hash ^
                                      (geomodwater::injectionSerial() * 40503u) ^
                                      (ws.rising > 0 ? static_cast<za::U32>(world->steps) : 0u);
        world->waterEpoch           = ws.rising == 0 ? (world->floodEpoch | 0x80000000u) : 0u;
    }
    const float touchSpeed = za::max(vr_box3d_touch_speed.value, 1.f);
    const float restFar    = vr_box3d_float_rest.value;
    // Whether a player is within vr_box3d_float_rest units of `p` (the floaters near one bob; the others may rest).
    const auto playerNear = [&](const glm::vec3& p)
    {
        for (int i = 1; i <= svs.maxclients; i++) // (the players' edicts: always there)
        {
            if (!svs.clients[i - 1].active)
            {
                continue;
            }
            const glm::vec3 d = vec(EDICT_NUM(i)->v.origin) - p;
            if (glm::dot(d, d) < restFar * restFar)
            {
                return true;
            }
        }
        return false;
    };
    // (the slots with a body only: World::slotsActive; every other's arrival and lift are 0 already)
    for (int num = nextActiveSlot(0); num > 0 && num < static_cast<int>(world->slots.size()) && num < qcvm->num_edicts;
         num     = nextActiveSlot(num))
    {
        Slot& s   = world->slots[num];
        s.arrival = glm::vec3{0.f};
        s.lift    = 0.f;
        if (s.kind == Kind::None && s.ragdoll < 0)
        {
            world->slotsActive[static_cast<za::SizeT>(num) >> 6] &= ~(za::U64{1} << (num & 63)); // (no body now)
            continue;
        }
        if (s.kind != Kind::Prop || !b3Body_IsAwake(s.body))
        {
            // (box3dpre) A floater at rest asleep (vr_box3d_float_rest) floats and bobs again when the water changes
            // or a player comes near (looked at twice a second, each in its own tick).
            if (s.kind == Kind::Prop && s.resting &&
                (s.restEpoch != world->floodEpoch || restFar <= 0.f ||
                 (((world->steps + num) & 31) == 0 && playerNear(world->toU(b3Body_GetWorldCenter(s.body))))))
            {
                s.resting = false;
                s.calm    = 0.f;
                b3Body_SetAwake(s.body, true);
            }
            continue;
        }
        edict_t*        ent = EDICT_NUM(num);
        const glm::vec3 com = world->toU(b3Body_GetWorldCenter(s.body));
        glm::vec3       vel = world->toU(b3Body_GetLinearVelocity(s.body));
        pre.awakeProps += timing ? 1u : 0u;

        const float speed = glm::length(vel);
        if (speed > 1.f)
        {
            pre.moving += timing ? 1u : 0u;
            const double ta = timing ? Sys_DoubleTime() : 0.0;
            // A thrown axe whose blade goes into something this step, blade first, sticks in it (vr_axestick.cpp): it
            // is no longer a prop.
            if (axestick::beforeStep(ent, com, vel, glmv(b3Body_GetAngularVelocity(s.body)), dt))
            {
                destroyBody(s);
                continue;
            }
            const double tt = timing ? Sys_DoubleTime() : 0.0;
            pre.axeS += tt - ta;
            // (a chunk touches nothing: its box along its flight is only a cost; box3dpre: nor a thing under
            // vr_box3d_touch_speed, a floater's bob or a slide's end, which cannot slip past anything in a tick)
            if (!s.chunk && speed >= touchSpeed)
            {
                touchNearby(ent, com, com + vel * dt);
                if (timing)
                {
                    pre.touchCalls++;
                    pre.touchS += Sys_DoubleTime() - tt;
                }
            }
            if (ent->free || kindOf(ent, num, {}) != Kind::Prop)
            {
                destroyBody(s); // gone, or no longer a prop (the next frame sees what it is)
                continue;
            }
            if (vec(ent->v.velocity) != s.velocity || fieldVec(ent, fields().vr_spin) != s.spin)
            {
                feedProp(ent, s); // the touch changed its flight
                vel = world->toU(b3Body_GetLinearVelocity(s.body));
            }
        }
        s.arrival = vel;

        // Fast (a throw: more than a third of its thickness a step), its continuous collision takes in the other props
        // and the kinematic bodies (monsters, moving doors) too: Box3D's is only against static bodies otherwise (the
        // world, the brush entities at rest: follow), and a box thrown at 15 m/s crosses a stacked box in a step. (A
        // fifth before: most of a toppling pile's boxes were bullets, a third of its step.)
        // (Gore and debris never with Standalone's vr_box3d_gib_bullets 0: one through another is not seen, and a
        // burst's dozens of fast gibs were the step's bullets; the static bodies still stop them. A moving door stops
        // only bullets so: a fast gib, or a ragdoll's part, can cross a thin one while it opens or shuts.)
        const bool fast = (!s.gib || vr_box3d_gib_bullets.value != 0.f) &&
                          glm::length(vel) / world->m2u * dt > 0.35f * b3Body_GetMinExtent(s.body);
        if (fast != s.bullet)
        {
            b3Body_SetBullet(s.body, fast);
            s.bullet = fast;
        }

        // Rolling resistance (the old solver's): touching something, the spin dies away, fast once it is slow, so a
        // thing comes to rest instead of rocking or rolling on (Box3D's own is for spheres and capsules only).
        bool touching = false;
        if (b3Body_GetContactCapacity(s.body) > 0)
        {
            b3ContactData contact{};
            if (b3Body_GetContactData(s.body, &contact, 1) > 0)
            {
                touching          = true;
                const bool   slow = glm::dot(vel, vel) < (0.5f * world->m2u) * (0.5f * world->m2u);
                const b3Vec3 w    = b3Body_GetAngularVelocity(s.body);
                const float  k    = za::exp((slow || s.soft ? -6.f : -1.f) * (s.soft ? 2.f : 1.f) * dt);
                b3Body_SetAngularVelocity(s.body, b3Vec3{w.x * k, w.y * k, w.z * k});
            }
        }

        // A throw's flight, until it first touches something (or the water): its spin turned towards end over end
        // about its steadiest axis (spinAlign). Box3D's contacts stay as they are.
        if (s.flight)
        {
            s.flight = !touching && !s.wet;
            if (s.flight)
            {
                if (pointAlign(s, ent, dt) <= 0.f) // (a pointed blade steadying: its spin is its)
                {
                    spinAlign(s, dt);
                }
            }
        }

        const double tw  = timing ? Sys_DoubleTime() : 0.0;
        const b3AABB box = b3Body_ComputeAABB(s.body);
        const float  lo = box.lowerBound.z * world->m2u, hi = box.upperBound.z * world->m2u;
        bool         kept   = false;
        const float  part   = g > 0.f ? submergedKept(s.water, com, lo, hi, nullptr, &kept) : 0.f;
        const bool   wet    = part > 0.f;
        s.wet               = wet;
        const float density = wet ? waterDensity(ent) : 0.f;
        const bool  floats  = density > 1.f;
        // (box3dpre) Floating calm for 3 s far from every player (vr_box3d_float_rest): it rests -- no bob, and Box3D
        // may put it to sleep where it floats (a pool of gore and dropped guns left behind was stepped for ever).
        if (floats && restFar > 0.f && glm::dot(vel, vel) < 8.f * 8.f && !s.flight && !playerNear(com))
        {
            s.calm += dt;
        }
        else
        {
            s.calm = 0.f;
        }
        const bool rests = s.calm > 3.f;
        s.resting        = rests;
        s.restEpoch      = world->floodEpoch;
        if (timing)
        {
            const double took = Sys_DoubleTime() - tw;
            pre.waterS += took;
            pre.waterCalls++;
            pre.waterKept += kept ? 1u : 0u;
            pre.calmed += rests ? 1u : 0u;
            pre.waterSlow += took > 5e-6 ? 1u : 0u;
            if (took > pre.waterWorstS)
            {
                pre.waterWorstS  = took;
                pre.waterWorstAt = com;
            }
            pre.wet += wet ? 1u : 0u;
            pre.floating += floats ? 1u : 0u;
            pre.floatingGibs += floats && s.gib ? 1u : 0u;
        }
        // Floating, it bobs: never asleep. Sunk, it may sleep once it rests on something (the pool's floor, another
        // prop): there its lift and drag only hold it still, as on land (a pool full of rocks no longer stepped every
        // frame); not while it sinks (a slow one would fall asleep half way down). A cut-off limb may lie on another
        // part than this, its root.
        const bool sleepless = wet && (floats ? !rests : !touching && !limbTouches(num));
        if (sleepless != s.sleepless)
        {
            b3Body_EnableSleep(s.body, !sleepless);
            s.sleepless = sleepless;
        }
        pre.sleepless += timing && sleepless ? 1u : 0u;
        if (!wet)
        {
            continue;
        }
        const float halfHeight = za::max((hi - lo) * 0.5f, 0.5f);
        const float bob = floats && !rests
                              ? 1.f + 0.04f * za::sin(static_cast<float>(qcvm->time) * 2.1f + static_cast<float>(num))
                              : 1.f;
        // The lift is a force through the step, against the gravity (Box3D's, in the same sub-steps: at rest, where
        // they balance, nothing moves and the velocity stays nought). The drag is on the velocity before the step, so
        // that after the step's lift and gravity it is the old solver's: the drag on (velocity + lift - gravity),
        // which gives the same terminal speed up or down (a box that dived deep rises as fast as before).
        const float gs   = g * s.gravityScale;
        const float lift = gs * density * part * bob / world->m2u; // m/s^2
        s.lift           = b3Body_GetMass(s.body) * lift;
        b3Body_ApplyForceToCenter(s.body, b3Vec3{0.f, 0.f, s.lift}, true);
        const float stiffness   = gs * density / (2.f * halfHeight);
        const float restingPart = za::min(1.f, 1.f / density);
        const float drag        = 2.4f * za::sqrt(za::max(stiffness, 0.f)) * za::min(1.f, part / restingPart);
        const float e           = za::exp(-drag * dt);
        vel.z                   = vel.z * e + (e - 1.f) * (gs * density * part * bob - gs) * dt;
        const float drift       = za::exp(-1.5f * part * dt);
        vel.x *= drift;
        vel.y *= drift;
        glm::vec3 spin = glmv(b3Body_GetAngularVelocity(s.body)) * za::exp(-8.f * part * dt);
        if (floats) // the side nearest the surface turns up to it
        {
            const glm::mat3 axes = glm::mat3_cast(fromB3(b3Body_GetRotation(s.body)));
            int             axis = 0;
            for (int i = 1; i < 3; i++)
            {
                if (za::abs(axes[i].z) > za::abs(axes[axis].z))
                {
                    axis = i;
                }
            }
            const glm::vec3 up = axes[axis].z < 0.f ? -axes[axis] : axes[axis];
            spin += glm::cross(up, glm::vec3{0.f, 0.f, 1.f}) * (20.f * part * dt);
        }
        b3Body_SetLinearVelocity(s.body, world->toM(vel));
        b3Body_SetAngularVelocity(s.body, b3v(spin));
    }
    if (timing)
    {
        pre.beforeS += Sys_DoubleTime() - t0;
        pre.ticks++;
    }
}

// The props' lift in water (beforeStep's) given again, for the step's pieces after the first: Box3D clears a body's
// forces after each step, so a slow frame's later pieces had the gravity without the lift (at a 20 Hz server's three
// pieces a frame, floating crates sank to the bottom).
void liftAgain()
{
    for (int num = nextActiveSlot(0); num > 0 && num < static_cast<int>(world->slots.size()) && num < qcvm->num_edicts;
         num     = nextActiveSlot(num))
    {
        const Slot& s = world->slots[num];
        if (s.lift != 0.f && (s.kind == Kind::Prop || s.kind == Kind::Corpse) && B3_IS_NON_NULL(s.body) &&
            b3Body_IsValid(s.body))
        {
            b3Body_ApplyForceToCenter(s.body, b3Vec3{0.f, 0.f, s.lift}, false);
        }
    }
    for (const RagdollBodies& r : world->ragdolls) // (ragdollsInLiquids')
    {
        repeatRagdollForces(r, qcvm->time);
    }
}
} // namespace

int stepPieces(float dt)
{
    // At most three pieces of up to 1/30 s after a hitch. Quake caps a frame at 0.1 s.
    return CLAMP(1, static_cast<int>(za::ceil(dt * 45.f - 0.01f)), 3);
}

void repeatRagdollForces(const RagdollBodies& r, double now)
{
    const bool driven = r.driveForceAt == now; // (driveActive's, this frame)
    for (int b = 0; r.num > 0 && b < r.count; b++)
    {
        const auto     i    = static_cast<za::SizeT>(b);
        const b3BodyId body = r.body[i];
        if (partCut(r, b) || !b3Body_IsValid(body))
        {
            continue;
        }
        if (r.lift[i] != 0.f)
        {
            b3Body_ApplyForceToCenter(body, b3Vec3{0.f, 0.f, r.lift[i]}, false);
        }
        if (driven && r.driveForce[i] != glm::vec3{0.f})
        {
            b3Body_ApplyForceToCenter(body, b3v(r.driveForce[i]), false); // (awake: drive() woke it)
        }
        if (driven && r.driveTorque[i] != glm::vec3{0.f})
        {
            b3Body_ApplyTorque(body, b3v(r.driveTorque[i]), false);
        }
    }
}

// Ragdolls and corpses in water, slime and lava (NOTES.md start_2026-10-09_15-27-59; before, they fell through a pool at
// full gravity and landed on its floor at full speed): each part lifted by how deep it is in it, its weight times the
// liquid's Float (vr_ragdoll_float_water, _slime, _lava) at full depth (above 1 it floats, below it sinks; the torso
// floats more than the head and limbs, so a body floats face down, and an armoured knight less: it sinks), and dragged:
// its motion and spin damped at the liquid's Drag (vr_ragdoll_drag_*, 1/s) by how deep it is, more the faster it goes
// (twice at 60 units/s), so a fall into it is braked as it goes in (the splash) and a sink is slow. A knocked-down
// monster's landing under it is cushioned too (liquidFallShare). The liquid at a point: worldtrace::serverLiquidContents(p)
// (CONTENTS_WATER, _SLIME, _LAVA; else what is there; SV_PointContents: a current is water).
namespace
{
// The liquid's Float and Drag (false: not a liquid).
[[nodiscard]] bool liquidFeel(int contents, float& lift, float& drag)
{
    switch (contents)
    {
        case CONTENTS_WATER:
            lift = vr_ragdoll_float_water.value, drag = vr_ragdoll_drag_water.value;
            return true;
        case CONTENTS_SLIME:
            lift = vr_ragdoll_float_slime.value, drag = vr_ragdoll_drag_slime.value;
            return true;
        case CONTENTS_LAVA:
            lift = vr_ragdoll_float_lava.value, drag = vr_ragdoll_drag_lava.value;
            return true;
        default:
            return false;
    }
}

// A body's own Float, times the liquid's: armour sinks. The kinds drawn in armour (the knights, the death knights, the
// enforcers) by their kind; anyone wearing plates (QC .vr_ar_mask: an armoured grunt too) by the plates worn, the
// material table's rate (vr_material_shared.h VR_MAT_PLATE_SINK); the lower of the two.
[[nodiscard]] float ownFloat(const edict_t* ent)
{
    const char* name = ad::vrClass(PR_GetString(ent->v.classname)); // AD support: AD's knights in plate sink as knights
    float       own  = 1.f;
    if (!ZA_STRCMP(name, "monster_knight") || !ZA_STRCMP(name, "monster_hell_knight") ||
        !ZA_STRCMP(name, "monster_ranged_knight"))
    {
        own = 0.85f;
    }
    else if (!ZA_STRCMP(name, "monster_enforcer"))
    {
        own = 0.92f;
    }
    const int maskField = fields().vr_ar_mask;
    int       plates    = 0;
    for (unsigned bits = maskField >= 0 ? static_cast<unsigned>(fieldFloat(const_cast<edict_t*>(ent), maskField)) : 0u;
         bits != 0u;
         bits &= bits - 1u)
    {
        plates++;
    }
    return za::min(own,
                   1.f - za::min(static_cast<float>(VR_MAT_PLATE_SINK) * static_cast<float>(plates),
                                 static_cast<float>(VR_MAT_PLATES_SINK_MOST)));
}

// A ragdoll's torso (its pelvis, its chest or spine): it floats more (the lungs) than its head and limbs.
[[nodiscard]] bool torsoPart(const ragdoll::Rig& rig, int b)
{
    const char* name = rig.bones[b].name;
    return b == 0 || !ZA_STRNCMP(name, "chest", 5) || !ZA_STRNCMP(name, "spine", 5) || !ZA_STRNCMP(name, "torso", 5) ||
           !ZA_STRNCMP(name, "belly", 5);
}

// One awake body in a liquid: its lift for this step (applied; returned for liftAgain: N up) and its drag. 0 out of any.
// `getOwn` is only invoked when the body is actually wet (avoids string/field lookups for dry ragdolls and corpses).
template <typename GetOwn>
[[nodiscard]] float bodyInLiquid(b3BodyId body, WaterColumn& column, GetOwn&& getOwn, float g, float dt)
{
    const b3AABB    box = b3Body_ComputeAABB(body);
    const float     lo = box.lowerBound.z * world->m2u, hi = box.upperBound.z * world->m2u;
    const glm::vec3 com      = world->toU(b3Body_GetWorldCenter(body));
    int             contents = CONTENTS_EMPTY;
    const float     part     = submergedKept(column, com, lo, hi, &contents); // (box3dpre: kept while it stays there)
    if (part <= 0.f)
    {
        return 0.f;
    }
    float lift = 0.f, drag = 0.f;
    if (!liquidFeel(contents, lift, drag) &&
        !liquidFeel(worldtrace::serverLiquidContents(glm::vec3{com.x, com.y, lo + 1.f}), lift, drag) &&
        !liquidFeel(worldtrace::serverLiquidContents(com), lift, drag))
    {
        return 0.f;
    }
    const float own   = getOwn();
    const float force = b3Body_GetMass(body) * g * za::max(lift, 0.f) * own * part / world->m2u;
    if (force > 0.f)
    {
        b3Body_ApplyForceToCenter(body, b3Vec3{0.f, 0.f, force}, false);
    }
    if (drag > 0.f)
    {
        const glm::vec3 vel = world->toU(b3Body_GetLinearVelocity(body));
        const float     k   = drag * part * (1.f + glm::length(vel) / 60.f);
        b3Body_SetLinearVelocity(body, world->toM(vel * za::exp(-k * dt)));
        b3Body_SetAngularVelocity(body, b3v(glmv(b3Body_GetAngularVelocity(body)) * za::exp(-2.f * k * dt)));
    }
    return force;
}

void ragdollsInLiquids(float dt)
{
    const float g = sv_gravity.value;
    if (vr_ragdoll_float_water.value <= 0.f && vr_ragdoll_float_slime.value <= 0.f && vr_ragdoll_float_lava.value <= 0.f &&
        vr_ragdoll_drag_water.value <= 0.f && vr_ragdoll_drag_slime.value <= 0.f && vr_ragdoll_drag_lava.value <= 0.f)
    {
        for (RagdollBodies& r : world->ragdolls)
        {
            r.lift = {};
        }
        return; // (all off: as before)
    }
    const bool       timing = stepTiming; // (vr_physics_steptime: World::PreStats)
    World::PreStats& pre    = world->pre;
    const double     t0     = timing ? Sys_DoubleTime() : 0.0;
    for (RagdollBodies& r : world->ragdolls)
    {
        r.lift = {};
        if (r.num <= 0 || r.num >= qcvm->num_edicts || !r.rig || g <= 0.f)
        {
            continue;
        }
        // (box3dpre) One check for the whole ragdoll before its parts: the box round its awake parts holds no liquid
        // leaf and is clear of the floods -- none of them is tested (a dry ragdoll's fifteen columns a tick).
        if (world->waterEpoch != 0u)
        {
            glm::vec3 lo{0.f}, hi{0.f};
            bool      any = false;
            for (int b = 0; b < r.count; b++)
            {
                const b3BodyId body = r.body[static_cast<za::SizeT>(b)];
                if (!partCut(r, b) && b3Body_IsValid(body) && b3Body_IsAwake(body))
                {
                    const b3AABB    box = b3Body_ComputeAABB(body);
                    const glm::vec3 a = world->toU(box.lowerBound), c = world->toU(box.upperBound);
                    lo  = any ? glm::min(lo, a) : a;
                    hi  = any ? glm::max(hi, c) : c;
                    any = true;
                }
            }
            if (!any)
            {
                continue;
            }
            if (!boxMayBeWet(lo - 1.f, hi + 1.f))
            {
                if (timing)
                {
                    pre.ragdolls++;
                    pre.ragdollsDry++;
                }
                continue;
            }
        }
        float own   = -1.f;
        bool  first = true;
        for (int b = 0; b < r.count; b++)
        {
            const b3BodyId body = r.body[static_cast<za::SizeT>(b)];
            if (!partCut(r, b) && b3Body_IsValid(body) && b3Body_IsAwake(body))
            {
                if (timing)
                {
                    pre.ragdolls += first ? 1u : 0u;
                    pre.bones++;
                }
                first                             = false;
                r.lift[static_cast<za::SizeT>(b)] = bodyInLiquid(body,
                                                                 r.water[static_cast<za::SizeT>(b)],
                                                                 [&]()
                {
                    if (own < 0.f)
                    {
                        own = ownFloat(EDICT_NUM(r.num));
                    }
                    return own * (torsoPart(*r.rig, b) ? 1.15f : 0.9f);
                },
                                                                 g,
                                                                 dt);
                pre.bonesWet += timing && r.lift[static_cast<za::SizeT>(b)] != 0.f ? 1u : 0u;
            }
        }
        if (vr_debug_ragdoll.value >= 2.f && r.lift[0] != 0.f) // (its pelvis in a liquid: the sink speed tests')
        {
            const glm::vec3 p = world->toU(b3Body_GetWorldCenter(r.body[0])),
                            v = world->toU(b3Body_GetLinearVelocity(r.body[0]));
            Con_Printf("ragdoll %d in liquid %d: pelvis z %.1f, %.1f u/s up, %.1f across\n",
                       r.num,
                       worldtrace::serverLiquidContents(p),
                       p.z,
                       v.z,
                       glm::length(glm::vec2{v.x, v.y}));
        }
    }
    // (A corpse's one body: Corpse Collision's pushable corpses, ragdolls off.)
    for (int num = nextActiveSlot(0);
         num > 0 && num < static_cast<int>(world->slots.size()) && num < qcvm->num_edicts && g > 0.f;
         num = nextActiveSlot(num))
    {
        Slot& s = world->slots[num];
        if (s.kind == Kind::Corpse && s.corpseDynamic && s.ragdoll < 0 && b3Body_IsValid(s.body) && b3Body_IsAwake(s.body))
        {
            s.lift = bodyInLiquid(s.body, s.water, [&]() { return ownFloat(EDICT_NUM(num)); }, g, dt);
            pre.corpses += timing ? 1u : 0u;
        }
    }
    if (timing)
    {
        pre.liquidsS += Sys_DoubleTime() - t0;
    }
}

// The share of a monster's landing speed at `p` (on what it lands) its fall damage is measured at: liquid over it
// cushions it, none under vr_liquid_fall_cushion units of it, all with none (NOTES.md start_2026-10-09_15-27-59: thrown
// into a pool, a knocked-down grunt took the whole fall, or gibbed).
[[nodiscard]] float liquidFallShare(const glm::vec3& p)
{
    const float cushion = vr_liquid_fall_cushion.value;
    if (cushion <= 0.f || !sv.worldmodel)
    {
        return 1.f;
    }
    return 1.f - submerged(p, p.z, p.z + cushion);
}
} // namespace

// What a prop that falls asleep rests on (its groundentity): the body under it (a contact whose normal points up
// from the other to it), else the world.
[[nodiscard]] edict_t* supportOf(const Slot& s)
{
    za::Array<b3ContactData, 16> contacts{};
    const int count  = b3Body_GetContactData(s.body, contacts.data(), static_cast<int>(contacts.size()));
    edict_t*  best   = qcvm->edicts;
    float     bestUp = 0.7f;
    for (int i = 0; i < count; i++)
    {
        const b3ContactData& c     = contacts[i];
        const bool           isA   = B3_ID_EQUALS(b3Shape_GetBody(c.shapeIdA), s.body);
        const b3ShapeId      other = isA ? c.shapeIdB : c.shapeIdA;
        for (int m = 0; m < c.manifoldCount; m++)
        {
            if (c.manifolds[m].pointCount <= 0)
            {
                continue;
            }
            const float up = isA ? -c.manifolds[m].normal.z : c.manifolds[m].normal.z; // from the other to it
            if (up > bestUp)
            {
                bestUp      = up;
                const int n = numOf(other);
                best        = n > 0 && n < qcvm->num_edicts ? EDICT_NUM(n) : qcvm->edicts;
            }
        }
    }
    return best;
}

namespace
{
// A prop sliding after the step (the physics sounds' scrapes, vr_physsound.cpp): of its touching contacts with the level,
// a door, a fixture or another prop (not a body or a hand), the manifold it slides on hardest: its touching points'
// speed along the contact relative to the other body (rolling gives none: each point's own velocity, spin and all), and
// how hard it is pressed there (the step's normal impulse over its weight's: 1 lying on it, less grazing a wall).
// `dt`: the step's (the frame's last piece).
// `ignore`: the categories not slid on as well (a body's: other bodies and its own parts). False: no slide.
[[nodiscard]] bool bodySlide(b3BodyId body, float dt, za::U64 ignore, float& bestSlip, float& bestPress)
{
    za::Array<b3ContactData, 16> contacts{};
    const int count = b3Body_GetContactData(body, contacts.data(), static_cast<int>(contacts.size()));
    if (count <= 0)
    {
        return false;
    }
    const glm::vec3 v = glmv(b3Body_GetLinearVelocity(body)), w = glmv(b3Body_GetAngularVelocity(body));
    const float     mass          = b3Body_GetMass(body);
    const float     weightImpulse = mass * (world->gravity / world->m2u) * dt;
    bestSlip = bestPress = 0.f;
    for (int i = 0; i < count; i++)
    {
        const b3ContactData& c     = contacts[i];
        const bool           isA   = B3_ID_EQUALS(b3Shape_GetBody(c.shapeIdA), body);
        const b3ShapeId      other = isA ? c.shapeIdB : c.shapeIdA;
        if (b3Shape_GetFilter(other).categoryBits & (catPlayer | catActor | catHand | catReach | ignore))
        {
            continue;
        }
        const b3BodyId  ob    = b3Shape_GetBody(other);
        const bool      moves = b3Body_GetType(ob) != b3_staticBody;
        const glm::vec3 ov    = moves ? glmv(b3Body_GetLinearVelocity(ob)) : glm::vec3{0.f};
        const glm::vec3 ow    = moves ? glmv(b3Body_GetAngularVelocity(ob)) : glm::vec3{0.f};
        for (int m = 0; m < c.manifoldCount; m++)
        {
            const b3Manifold& mf   = c.manifolds[m];
            const glm::vec3   n    = glmv(mf.normal);
            float             slip = 0.f, impulse = 0.f;
            int               points = 0;
            for (int k = 0; k < mf.pointCount; k++)
            {
                const b3ManifoldPoint& p = mf.points[k];
                if (p.separation > 0.005f || p.totalNormalImpulse <= 0.f)
                {
                    continue; // (speculative: not touching, or not pressed)
                }
                const glm::vec3 ra = glmv(isA ? p.anchorA : p.anchorB), rb = glmv(isA ? p.anchorB : p.anchorA);
                const glm::vec3 rel = v + glm::cross(w, ra) - (ov + glm::cross(ow, rb));
                slip += glm::length(rel - n * glm::dot(rel, n));
                impulse += p.totalNormalImpulse;
                points++;
            }
            if (points == 0)
            {
                continue;
            }
            slip /= static_cast<float>(points);
            const float press = weightImpulse > 0.f ? impulse / weightImpulse : 0.f;
            if (slip * za::min(press, 1.f) > bestSlip * za::min(bestPress, 1.f))
            {
                bestSlip  = slip;
                bestPress = press;
            }
        }
    }
    return bestSlip > 0.f;
}

void noteSlide(int num, const Slot& s, float dt)
{
    float slip = 0.f, press = 0.f;
    if (bodySlide(s.body, dt, 0, slip, press))
    {
        physsound::slide(num, s.sound, b3Body_GetMass(s.body), slip, press, s.origin);
    }
}

// A body's slide (AUDIO_REVIEW.md row 2, the drag): the ragdoll's part sliding hardest on the level, a door, a fixture
// or a prop (not on another body nor its own parts, a hand or a player), or a pushable corpse's, as flesh
// (physsound::slide's `body`: Flesh's soft scrapes, vr_physsound_bodies loud; its weight the sliding part's), so a body
// dragged by a limb, shoved along or sliding down a slope shuffles. Only its awake parts, and only while the body as a
// whole goes along the floor (its parts' mass-weighted level speed at least bodyDragSpeed): a ragdoll crumpling as it
// dies or settling, its limbs flopping, is silent (its knocks are heard: soundHits).
constexpr float bodyDragSpeed = 0.4f; // m/s

void noteBodySlide(int num, const Slot& s, float dt)
{
    const auto eachAwake = [&](const auto& visit)
    {
        const auto part = [&](b3BodyId body)
        {
            if (B3_IS_NON_NULL(body) && b3Body_IsValid(body) && b3Body_IsAwake(body))
            {
                visit(body);
            }
        };
        if (s.ragdoll < 0)
        {
            part(s.body);
            return;
        }
        const RagdollBodies& r = world->ragdolls[static_cast<za::SizeT>(s.ragdoll)];
        for (int b = 0; b < r.count; b++)
        {
            if (!partCut(r, b))
            {
                part(r.body[static_cast<za::SizeT>(b)]);
            }
        }
    };
    // The whole body's speed first: reading every part's contacts is the dear half, and a body that lies has them all.
    float     massSum = 0.f;
    glm::vec3 momentum{0.f};
    eachAwake([&](b3BodyId body)
    {
        const float     m = b3Body_GetMass(body);
        const glm::vec3 v = glmv(b3Body_GetLinearVelocity(body));
        momentum += glm::vec3{v.x, v.y, 0.f} * m;
        massSum += m;
    });
    if (!(massSum > 0.f && glm::length(momentum) >= bodyDragSpeed * massSum))
    {
        return;
    }
    float     bestSlip = 0.f, bestPress = 0.f, bestMass = 0.f;
    glm::vec3 at = s.origin;
    eachAwake([&](b3BodyId body)
    {
        float slip = 0.f, press = 0.f;
        if (!bodySlide(body, dt, catCorpse, slip, press))
        {
            return;
        }
        if (slip * za::min(press, 1.f) > bestSlip * za::min(bestPress, 1.f))
        {
            bestSlip  = slip;
            bestPress = press;
            bestMass  = b3Body_GetMass(body);
            at        = world->toU(b3Body_GetPosition(body));
        }
    });
    if (bestSlip > 0.f)
    {
        physsound::slide(num, physsound::Material::Flesh, bestMass, bestSlip, bestPress, at, true);
    }
}

// The step's hits for the physics sounds (vr_physsound.cpp): a prop's against the level, a door, a fixture, another prop,
// a hand's or a held weapon's body (each prop of a pair its own); a ragdoll's parts' (a living one's down as a ragdoll
// too: its slot is a corpse's; vr_physsound_living) and a pushable corpse's, as flesh (each body one knock at a time:
// physsound::hit's `body`); not a standing monster's or a player's body (their touches have
// QC's sounds). Cheap: Box3D reports only the contacts that met faster than its hit threshold (1 m/s).
void soundHits(const b3ContactEvents& events)
{
    const float least = za::max(vr_physsound_min_speed.value, 1.f);
    for (int i = 0; i < events.hitCount; i++)
    {
        const b3ContactHitEvent& e = events.hitEvents[i];
        if (e.approachSpeed < least || !b3Shape_IsValid(e.shapeIdA) || !b3Shape_IsValid(e.shapeIdB) ||
            chunkPair(e.shapeIdA, e.shapeIdB))
        {
            continue;
        }
        for (int side = 0; side < 2; side++)
        {
            const b3ShapeId self = side ? e.shapeIdB : e.shapeIdA, other = side ? e.shapeIdA : e.shapeIdB;
            const int       a = numOf(self), b = numOf(other);
            if (a <= 0 || a >= static_cast<int>(world->slots.size()) || a == b)
            {
                continue;
            }
            const Slot& s = world->slots[a];
            // A body: a ragdoll's part (its own mass: a torso's thud, a hand's squish) or a pushable corpse, as flesh.
            const bool body = s.kind == Kind::Corpse && (s.ragdoll >= 0 || s.corpseDynamic);
            if (s.kind != Kind::Prop && !body)
            {
                continue;
            }
            const Kind ok = b > 0 && b < static_cast<int>(world->slots.size()) ? world->slots[b].kind : Kind::None;
            if (ok == Kind::Actor || (b3Shape_GetFilter(other).categoryBits & catPlayer))
            {
                continue;
            }
            if (body && ok == Kind::Corpse && b < a && (world->slots[b].ragdoll >= 0 || world->slots[b].corpseDynamic))
            {
                continue; // (two bodies meeting: one knock, the lower-numbered one's, not one each)
            }
            const glm::vec3 at{static_cast<float>(e.point.x) * world->m2u,
                               static_cast<float>(e.point.y) * world->m2u,
                               static_cast<float>(e.point.z) * world->m2u};
            if (body)
            {
                physsound::hit(a, physsound::Material::Flesh, b3Body_GetMass(b3Shape_GetBody(self)), e.approachSpeed, at, true);
                continue;
            }
            physsound::hit(a, s.sound, b3Body_GetMass(s.body), e.approachSpeed, at);
            // A hard prop's hard hit on the static world dents it (vr_decal_melee_prop_speed: a throw's; the normal out
            // of the world, from A to B the event's).
            if (b == 0 && (s.sound == physsound::Material::Wood || s.sound == physsound::Material::Metal ||
                           s.sound == physsound::Material::Stone || s.sound == physsound::Material::Brick))
            {
                const glm::vec3 n{static_cast<float>(e.normal.x),
                                  static_cast<float>(e.normal.y),
                                  static_cast<float>(e.normal.z)};
                decals::propHit(at, side ? n : -n, e.approachSpeed, b3Body_GetMass(s.body));
            }
        }
    }
}

// u/s: a ragdoll part this fast is shaking itself apart, not thrown (a judo throw's fastest part about 900, a rocket's
// blast's a couple of thousand; the mummy's tucked flesh shook its parts to 4000-12000).
constexpr float unstableSpeed = 5000.f;

// Before a piece of the step: each ragdoll's middle's speed down (RagdollBodies::fallDown; its parts' velocities by
// their masses, a loose weapon not counted) and what the piece's `dt` of gravity adds, what its landings in that piece
// are measured against (touches).
void noteFallSpeeds(float dt)
{
    const float gravity = za::max(-b3World_GetGravity(world->id).z, 0.f) * dt;
    for (RagdollBodies& r : world->ragdolls)
    {
        r.fallDown = r.bodySpeed = r.bodyMass = 0.f;
        if (r.num == 0 || !r.rig)
        {
            continue;
        }
        float  mass     = 0.f;
        b3Vec3 momentum = b3Vec3_zero;
        for (int b = 0; b < r.count; b++)
        {
            const b3BodyId body = r.body[static_cast<za::SizeT>(b)];
            if (partCut(r, b) || B3_IS_NULL(body) || !b3Body_IsValid(body))
            {
                continue;
            }
            const b3Vec3 v = b3Body_GetLinearVelocity(body);
            const float  m = b3Body_GetMass(body);
            // A part far faster than anything throws one (unstableSpeed): the ragdoll shaking itself apart (a
            // judo-thrown mummy's tucked flesh, welded in its chest, whirling: ragdoll::derive's looseSpeck). Said once
            // a ragdoll, nothing changed (its landings still count; the cause is to be found). A loose weapon's too.
            if (const float speed = b3Length(v) * world->m2u; !(speed < unstableSpeed) && !r.warnedUnstable)
            {
                r.warnedUnstable  = true;
                const char* say   = "ragdoll: %d %s's %s at %.0f u/s (spin %.0f rad/s, %.2f kg): unstable?\n";
                const float spin  = b3Length(b3Body_GetAngularVelocity(body));
                const char* klass = PR_GetString(EDICT_NUM(r.num)->v.classname);
                if (vr_knockdown_debug.value || vr_debug_ragdoll.value)
                {
                    Con_Printf(say, r.num, klass, r.rig->bones[b].name, speed, spin, m);
                }
                else
                {
                    Con_DPrintf(say, r.num, klass, r.rig->bones[b].name, speed, spin, m);
                }
            }
            if (r.rig->bones[b].joint == ragdoll::Joint::Loose)
            {
                continue;
            }
            mass += m;
            momentum = b3MulAdd(momentum, m, v);
        }
        r.bodyMass  = mass;
        r.bodySpeed = mass > 0.f ? b3Length(momentum) / mass : 0.f;
        r.fallDown  = mass > 0.f ? za::max(-momentum.z / mass + gravity, 0.f) : 0.f;
    }
}

// Impacts (vr_ragimpact; QC vr_ragimpact.qc): a ragdoll's part striking the level (the world, a door, a fixture) at
// vr_ragimpact_min_speed or more (vr_ragimpact_held_speed for a part a hand holds), each part's hardest this frame by its
// speed times the mass behind it. Its speed: the part's approach, no faster than vr_ragimpact_whip times its body's before
// the step (noteFallSpeeds: a limb or a welded sword whipping into the floor on a throw is no blow), unless a hand holds
// the part (it drives it: a head held and slammed, the body dragged after it). The mass behind it: the part's, plus
// vr_ragimpact_body of the rest of its body, plus vr_ragimpact_held_mass for a hand's (your arm's) driving it. Not a
// loose weapon, nor a body staggering or getting up (its steps). The QC judges which bodies count and deals the damage
// (callRagImpacts).
// Dragged, not struck (vr_ragimpact_drag_speed; the author, 2026-10-19: "dragging an enemy by legs or arms while moving
// with the thumbstick sometimes damages or kills it: dragging alone must not deal damage; only real blows, throws to
// the ground, smashes against walls"): a body a hand holds strikes nothing while no hand holding it has swung (its own
// move in the play space, VrHandMove::vel: not the walk, not the turn) at vr_ragimpact_drag_speed or faster within
// dragWindow. Its parts bumping the floor, a step or a wall as you walk it along are no blows; a slam swung into a wall is.
constexpr double dragWindow = 0.4; // s of the player's (in slow motion as long): a slam's swing counts this long after

void noteDragSwings()
{
    const float fast = za::max(vr_ragimpact_drag_speed.value, 0.f);
    for (const World::RagdollGrab& g : world->ragdollGrabs)
    {
        if (g.player < 1 || g.player > za::min(svs.maxclients, static_cast<int>(MAX_SCOREBOARD)) || g.hand < 0 || g.hand > 1)
        {
            continue;
        }
        const qvr::VrMove* move = qvr::server::clientMove(EDICT_NUM(g.player));
        if (move && glm::length(move->hands[g.hand].vel) >= fast)
        {
            world->dragSwungAt[g.player - 1][g.hand] = qcvm->time;
        }
    }
}

// A direct swing of the struck limb wins, then the most recent swing of another grip.
// Negative means dragged only. Zero leaves released throws to the game rules.
[[nodiscard]] int impactSwinger(int num, int part)
{
    int          best   = 0;
    bool         direct = false;
    bool         held   = false;
    double       latest = -1.0;
    const double window = dragWindow * static_cast<double>(qvr::timescale::current());
    for (const World::RagdollGrab& g : world->ragdollGrabs)
    {
        if (g.num != num || g.player < 1 || g.player > static_cast<int>(MAX_SCOREBOARD) || g.hand < 0 || g.hand > 1)
        {
            continue;
        }
        held            = true;
        const double at = world->dragSwungAt[g.player - 1][g.hand];
        if (vr_ragimpact_drag_speed.value > 0.f && !(at > 0.0 && qcvm->time - at <= window && qcvm->time >= at))
            continue;
        const bool same = g.part == part;
        if (!best || (same != direct ? same : at > latest || (at == latest && g.player < best)))
        {
            best   = g.player;
            direct = same;
            latest = at;
        }
    }
    return held && !best ? -1 : best;
}

void noteRagImpacts(const b3ContactEvents& events)
{
    const float least     = za::max(vr_ragimpact_min_speed.value, 0.5f);
    const float leastHeld = za::max(vr_ragimpact_held_speed.value, 0.25f);
    noteDragSwings(); // (vr_ragimpact off too: the QC's own check; armed humanoids' impact rule still reads the contact)
    const auto kindAt = [](int n)
    { return n > 0 && n < static_cast<int>(world->slots.size()) ? world->slots[n].kind : Kind::None; };
    for (int i = 0; i < events.hitCount; i++)
    {
        const b3ContactHitEvent& e = events.hitEvents[i];
        if (e.approachSpeed < za::min(least, leastHeld) || !b3Shape_IsValid(e.shapeIdA) || !b3Shape_IsValid(e.shapeIdB))
        {
            continue;
        }
        for (int side = 0; side < 2; side++)
        {
            const b3ShapeId shape = side ? e.shapeIdB : e.shapeIdA;
            const int       a = numOf(shape), b = numOf(side ? e.shapeIdA : e.shapeIdB);
            const Kind      level = kindAt(b);
            if (kindAt(a) != Kind::Corpse || world->slots[a].ragdoll < 0 ||
                (b != 0 && level != Kind::Mover && level != Kind::Fixture))
            {
                continue;
            }
            const RagdollBodies& r = world->ragdolls[static_cast<za::SizeT>(world->slots[a].ragdoll)];
            if (!r.rig || (r.active.on && (r.active.rise.on || r.active.stagger.on)))
            {
                continue;
            }
            const b3BodyId body = b3Shape_GetBody(shape);
            int            part = -1;
            for (int k = 0; k < r.count && part < 0; k++)
            {
                if (B3_ID_EQUALS(r.body[static_cast<za::SizeT>(k)], body))
                {
                    part = k;
                }
            }
            if (part < 0 || r.rig->bones[part].joint == ragdoll::Joint::Loose)
            {
                continue;
            }
            // (A part a hand holds is driven by the hand, not whipped: a head held and slammed into a wall, the body
            // dragged after it slowly.)
            const bool  held     = za::findIf(world->ragdollGrabs.begin(),
                                              world->ragdollGrabs.end(),
                                              [a, part](const World::RagdollGrab& g)
            { return g.num == a && g.part == part; }) != world->ragdollGrabs.end();
            const float partMass = b3Body_GetMass(body);
            const float speed    = held ? e.approachSpeed
                                        : za::min(e.approachSpeed, r.bodySpeed * za::max(vr_ragimpact_whip.value, 1.f));
            const float mass     = partMass +
                                   za::clamp(vr_ragimpact_body.value, 0.f, 1.f) * za::max(r.bodyMass - partMass, 0.f) +
                                   (held ? za::clamp(vr_ragimpact_held_mass.value, 0.f, 200.f) : 0.f);
            if (speed < (held ? leastHeld : least))
            {
                continue;
            }
            const int swinger = impactSwinger(a, part);
            if (swinger < 0)
            {
                if (vr_knockdown_debug.value >= 2.f)
                {
                    Con_Printf("ragdoll impact: %d %s at %.1f m/s%s: dragged, no blow (no hand swung at %.1f m/s)\n",
                               a,
                               PR_GetString(EDICT_NUM(a)->v.classname),
                               speed,
                               held ? ", held" : "",
                               vr_ragimpact_drag_speed.value);
                }
                continue;
            }
            // (The normal points from shape A to shape B: from the part into the level when the part is A.)
            const glm::vec3 n{static_cast<float>(e.normal.x),
                              static_cast<float>(e.normal.y),
                              static_cast<float>(e.normal.z)};
            const Impact
                hit{a, world->toU(e.point), speed, e.approachSpeed, mass, partMass, r.bodyMass, held, part, side ? n : -n, swinger};
            auto it = za::findIf(world->ragImpacts.begin(), world->ragImpacts.end(), [a, part](const Impact& s) {
                return s.num == a && s.part == part;
            });
            if (it == world->ragImpacts.end())
            {
                world->ragImpacts.pushBack(hit);
            }
            else if (speed * mass > it->speed * it->mass)
            {
                *it = hit;
            }
        }
    }
}

// shootlights2: a thrown or knocked prop (a crate, a gun, a barrel) striking the level (the world, a door, a lift)
// at vr_shootlights_prop_speed or faster: a hit on the lamp there (vr_shootlights.cpp), vr_shootlights_prop a m/s.
void noteLampHits(const b3ContactEvents& events)
{
    const float least  = za::max(static_cast<float>(vr_shootlights_prop_speed.value), 0.5f);
    const auto  kindAt = [](int n)
    { return n > 0 && n < static_cast<int>(world->slots.size()) ? world->slots[n].kind : Kind::None; };
    for (int i = 0; i < events.hitCount; i++)
    {
        const b3ContactHitEvent& e = events.hitEvents[i];
        if (e.approachSpeed < least || !b3Shape_IsValid(e.shapeIdA) || !b3Shape_IsValid(e.shapeIdB))
        {
            continue;
        }
        for (int side = 0; side < 2; side++)
        {
            const int a = numOf(side ? e.shapeIdB : e.shapeIdA), b = numOf(side ? e.shapeIdA : e.shapeIdB);
            if (kindAt(a) != Kind::Prop || b < 0 || (b != 0 && kindAt(b) != Kind::Mover))
            {
                continue;
            }
            const glm::vec3 n{static_cast<float>(e.normal.x),
                              static_cast<float>(e.normal.y),
                              static_cast<float>(e.normal.z)};
            // (the lamps under the prop's face: half its middle size, the struck face's; shootlights4)
            const edict_t* prop = EDICT_NUM(a);
            const float    sx = prop->v.size[0], sy = prop->v.size[1], sz = prop->v.size[2];
            const float    middle = sx + sy + sz - za::max(sx, za::max(sy, sz)) - za::min(sx, za::min(sy, sz));
            qvr::shootlights::strike(world->toU(e.point),
                                     side ? -n : n,
                                     e.approachSpeed * static_cast<float>(vr_shootlights_prop.value),
                                     EDICT_NUM(b),
                                     za::clamp(middle * 0.5f, 2.f, 32.f));
        }
    }
}

// The step's touches, as the old solver's: a prop meeting another entity's body (a monster, a door) touches it
// (QC's damage, sounds); props hitting each other hard touch each other (a thrown box into a pile: its knock, the
// throw over). Landing on the world touches nothing (as before).
void touches(za::Vector<za::Pair<int, int>>& out)
{
    const b3ContactEvents events = b3World_GetContactEvents(world->id);
    const auto            kindAt = [](int n)
    { return n > 0 && n < static_cast<int>(world->slots.size()) ? world->slots[n].kind : Kind::None; };
    noteLampHits(events);
    for (int i = 0; i < events.beginCount; i++)
    {
        const b3ContactBeginTouchEvent& e = events.beginEvents[i];
        if (!b3Shape_IsValid(e.shapeIdA) || !b3Shape_IsValid(e.shapeIdB) || chunkPair(e.shapeIdA, e.shapeIdB))
        {
            continue;
        }
        int a = numOf(e.shapeIdA), b = numOf(e.shapeIdB);
        if (kindAt(a) != Kind::Prop)
        {
            za::genericSwap(a, b);
        }
        const Kind other = kindAt(b);
        if (kindAt(a) == Kind::Prop && (other == Kind::Mover || other == Kind::Actor))
        {
            const za::Vector<za::Pair<int, int>>& before = world->stillTouching;
            if (za::find(before.begin(), before.end(), za::Pair<int, int>{a, b}) == before.end())
            {
                out.emplaceBack(a, b);
            }
        }
        // A projectile prop (QC VR_Proj_Mark: a live grenade) meeting a ragdoll touches its body: a living monster
        // knocked down (an active ragdoll) is struck as standing (a grenade goes off on it), a corpse is bounced off.
        else if (kindAt(a) == Kind::Prop && other == Kind::Corpse && fields().vr_projectile >= 0 &&
                 fieldFloat(EDICT_NUM(a), fields().vr_projectile) != 0.f)
        {
            out.emplaceBack(a, b);
        }
    }
    for (int i = 0; i < events.hitCount; i++)
    {
        const b3ContactHitEvent& e = events.hitEvents[i];
        if (!b3Shape_IsValid(e.shapeIdA) || !b3Shape_IsValid(e.shapeIdB) || e.approachSpeed * world->m2u < 60.f ||
            chunkPair(e.shapeIdA, e.shapeIdB))
        {
            continue;
        }
        const int a = numOf(e.shapeIdA), b = numOf(e.shapeIdB);
        if (kindAt(a) == Kind::Prop && kindAt(b) == Kind::Prop)
        {
            out.emplaceBack(a, b);
        }
    }
    soundHits(events);
    // A ragdoll landing on the level (the world, a door, a fixture): its hardest hit this frame, along the vertical
    // (QC's VR_Monster_Fall judges it: a knocked-down monster alive takes fall damage; a dead one's ignored).
    for (int i = 0; i < events.hitCount; i++)
    {
        const b3ContactHitEvent& e = events.hitEvents[i];
        if (!b3Shape_IsValid(e.shapeIdA) || !b3Shape_IsValid(e.shapeIdB))
        {
            continue;
        }
        for (int side = 0; side < 2; side++)
        {
            const int  a = numOf(side ? e.shapeIdB : e.shapeIdA), b = numOf(side ? e.shapeIdA : e.shapeIdB);
            const Kind level = kindAt(b);
            if (kindAt(a) != Kind::Corpse || world->slots[a].ragdoll < 0 ||
                (b != 0 && level != Kind::Mover && level != Kind::Fixture))
            {
                continue;
            }
            // (Its body getting up or staggering, rolling over and stepping: no fall.)
            if (const ragactive::State& act = world->ragdolls[static_cast<za::SizeT>(world->slots[a].ragdoll)].active;
                act.on && (act.rise.on || act.stagger.on))
            {
                continue;
            }
            // The part's own hit, no harder than the whole body came down (noteFallSpeeds): a light part at the end of
            // a turning body (a knight's sword welded in his hand, a fiend's tail, a hand) whips into the floor several
            // times faster than the body falls (a two-hand throw on flat ground: a knight's sword at 860-900 u/s, its
            // body under 130; "a 500 unit drop", 140 damage of its 75 health). A real drop brings all of it down that
            // fast. (Landing under water, slime or lava: cushioned by it, liquidFallShare.)
            const float hit   = e.approachSpeed * za::fabs(e.normal.z);
            const float body  = world->ragdolls[static_cast<za::SizeT>(world->slots[a].ragdoll)].fallDown;
            const float speed = za::min(hit, body) * world->m2u *
                                liquidFallShare(world->toU(e.point) + glm::vec3{0.f, 0.f, 1.f});
            if (vr_knockdown_debug.value >= 2.f && hit * world->m2u >= 150.f)
            {
                Con_Printf("ragdoll fall: %d %s hit the level at %.0f u/s, its body coming down at %.0f: lands at %.0f\n",
                           a,
                           PR_GetString(EDICT_NUM(a)->v.classname),
                           hit * world->m2u,
                           body * world->m2u,
                           speed);
            }
            auto it = za::findIf(world->falls.begin(), world->falls.end(), [a](const Shock& s) { return s.num == a; });
            if (it == world->falls.end())
            {
                world->falls.pushBack({a, b, speed});
            }
            else if (speed > it->speed)
            {
                *it = {a, b, speed};
            }
        }
    }
    noteRagImpacts(events);
    noteFlailHits(events); // AD support: the death sergeant's flail's head (vr_box3d_flail.cpp)
    // A prop that wants to know how hard it hits (.vr_impact): its hardest hit on anything (the level too).
    const int impactField = fields().vr_impact;
    if (impactField < 0)
    {
        return;
    }
    for (int i = 0; i < events.hitCount; i++)
    {
        const b3ContactHitEvent& e = events.hitEvents[i];
        if (!b3Shape_IsValid(e.shapeIdA) || !b3Shape_IsValid(e.shapeIdB) || e.approachSpeed < 2.f ||
            chunkPair(e.shapeIdA, e.shapeIdB))
        {
            continue;
        }
        for (int side = 0; side < 2; side++)
        {
            const int a = numOf(side ? e.shapeIdB : e.shapeIdA), b = numOf(side ? e.shapeIdA : e.shapeIdB);
            // (Not against a player's body or hands: a shove or a bump doesn't break it.)
            if (kindAt(a) != Kind::Prop || !fieldFunc(EDICT_NUM(a), impactField) || (b >= 1 && b <= svs.maxclients))
            {
                continue;
            }
            // Against a monster (a kinematic body following its steps: a walk's or a run's 8-20 units in one frame, a
            // body several metres a second fast at the step's start), only the prop's own share of the approach: a
            // monster walking into a crate pushes it, neither breaking it nor hurt by it (NOTES.md e1m1_2026-10-01
            // 02-45-57, 02-50-44); a crate thrown into a monster standing still hits it as hard as before.
            float speed = e.approachSpeed;
            if (kindAt(b) == Kind::Actor && b3Body_IsValid(world->slots[b].body))
            {
                // (The normal points from shape A to shape B; the monster's speed towards the prop.)
                const float along = b3Dot(b3Body_GetWorldPointVelocity(world->slots[b].body, e.point), e.normal);
                speed -= za::max(side ? along : -along, 0.f);
                if (speed < 2.f)
                {
                    continue;
                }
            }
            // Struck by a lighter loose thing (a thrown magazine, cell or shell into a crate: archive/ROUND22.md, "Prop pushback,
            // heavy throws, light ammo"), only what its momentum can do: the approach times twice its share of the two
            // masses (at most 1: alike or heavier, a crate into a crate, as before; the level and held things, kinematic,
            // as before). A 0.45 kg magazine at 14 m/s broke a 20 kg crate in two throws, its whole approach counted.
            {
                const b3BodyId own     = b3Shape_GetBody(side ? e.shapeIdB : e.shapeIdA);
                const b3BodyId by      = b3Shape_GetBody(side ? e.shapeIdA : e.shapeIdB);
                const float    ownMass = b3Body_GetMass(own), byMass = b3Body_GetMass(by);
                if (b3Body_GetType(by) == b3_dynamicBody && ownMass > 0.f && byMass > 0.f)
                {
                    speed *= za::min(1.f, 2.f * byMass / (ownMass + byMass));
                    if (speed < 2.f)
                    {
                        continue;
                    }
                }
            }
            auto it = za::findIf(world->shocks.begin(), world->shocks.end(), [a](const Shock& s) { return s.num == a; });
            if (it == world->shocks.end())
            {
                world->shocks.pushBack({a, b, speed});
            }
            else if (speed > it->speed)
            {
                *it = {a, b, speed};
            }
        }
    }
}

// A live monster's fall (QC's VR_Monster_Fall: its fall damage) at `speed` units/s down.
void monsterFell(edict_t* ent, float speed)
{
    const func_t fn = qvr::progs::bindings().Monster_Fall;
    if (!fn || ent->free || ent->v.health <= 0.f || !(static_cast<int>(ent->v.flags) & FL_MONSTER))
    {
        return;
    }
    QcCallGuard guard;
    pr_global_struct->time = qcvm->time;
    G_INT(OFS_PARM0)       = EDICT_TO_PROG(ent);
    G_FLOAT(OFS_PARM1)     = speed;
    PR_ExecuteProgram(fn);
}

// The knocked-down monsters' ragdolls' landings this frame (touches), after the physics' loops.
void callFalls()
{
    for (const Shock& fall : world->falls)
    {
        if (fall.num < qcvm->num_edicts)
        {
            monsterFell(EDICT_NUM(fall.num), fall.speed);
        }
    }
    world->falls.clear();
}

// The ragdolls' parts' hardest strikes on the level this frame (noteRagImpacts, a part's each), to QC's
// VR_RagImpact_Hit(entity m, vector at, float speed, float mass, float raw, float held): it judges and deals them.
void callRagImpacts()
{
    const func_t fn = qvr::progs::bindings().RagImpact_Hit;
    for (const Impact& hit : world->ragImpacts)
    {
        if (!fn || hit.num >= qcvm->num_edicts)
        {
            continue;
        }
        edict_t* ent = EDICT_NUM(hit.num);
        if (ent->free)
        {
            continue;
        }
        if (vr_knockdown_debug.value >= 2.f)
        {
            Con_Printf("ragdoll impact: %d %s at %.1f m/s (%.1f raw), %.1f kg behind it (its part %.1f of %.1f%s)\n",
                       hit.num,
                       PR_GetString(ent->v.classname),
                       hit.speed,
                       hit.raw,
                       hit.mass,
                       hit.partMass,
                       hit.bodyMass,
                       hit.held ? ", held" : "");
        }
        QcCallGuard guard;
        pr_global_struct->time = qcvm->time;
        G_INT(OFS_PARM0)       = EDICT_TO_PROG(ent);
        G_FLOAT(OFS_PARM1 + 0) = hit.at.x;
        G_FLOAT(OFS_PARM1 + 1) = hit.at.y;
        G_FLOAT(OFS_PARM1 + 2) = hit.at.z;
        G_FLOAT(OFS_PARM2)     = hit.speed;
        G_FLOAT(OFS_PARM3)     = hit.mass;
        G_FLOAT(OFS_PARM4)     = hit.raw;
        G_FLOAT(OFS_PARM5)     = hit.held ? 1.f : 0.f;
        G_FLOAT(OFS_PARM6 + 0) = hit.into.x;
        G_FLOAT(OFS_PARM6 + 1) = hit.into.y;
        G_FLOAT(OFS_PARM6 + 2) = hit.into.z;
        G_INT(OFS_PARM7)       = hit.swinger > 0 && hit.swinger <= svs.maxclients && !EDICT_NUM(hit.swinger)->free
                                     ? EDICT_TO_PROG(EDICT_NUM(hit.swinger))
                                     : 0;
        PR_ExecuteProgram(fn);
    }
    world->ragImpacts.clear();
}

// The ragdoll triggers' Thrown Body (QC vr_kdtrig.qc VR_KdTrig_BodyHit(entity m, entity body, float mass, vector vel)):
// a ragdoll thrown in the last vr_kdtrig_thrown_window s (a hand let go of it, a two-hand throw) or held and swung (a
// holding hand swung lately: not only dragged), its whole body going at a quarter of vr_kdtrig_thrown_speed or more,
// its parts' boxes meeting a living monster's box. (Ragdolls pass through living monsters' bodies in the physics: the
// boxes are the contact.) Each pair once a frame, after the step; the QC judges it (the weights, the momentum, its
// cooldown). vr_kdtrig_flung: a body no hand holds, flung by anything (a blast, a fall, a kick), strikes by the same
// rule: its momentum, not who threw it. A wall-mounted thing (QC .vr_mount: a wall torch) is met too: its mount's
// detach rule judges the strike (QC vr_mount.qc VR_Mount_BodyHit). What it may meet: Quake's area grid over its parts'
// box (SV_AreaEdictsUnordered: every solid and trigger linked; a living monster is a linked solid, a mounted torch is
// SOLID_NOT_BUT_TOUCHABLE, linked as it is put on its wall), in edict order as the old walk of every edict, the box grown
// by bodyHitMargin and by its middle's move in the frame (a fast body meets a monster it would pass between two frames).
//
// Ragdoll knocks (vr_ragknock; archive/ROUND26.md, "ragknock"; the author, 2026-11-28: bodies with smaller forces knocked
// enemies down too easily). The old rule met the monster with the whole body's box and struck with the whole body's
// momentum, however it came: an arm of a body falling over beside it, a corpse sliding past its side, struck as the
// whole body thrown into it. Now only the parts whose boxes meet its box strike, by their momentum into it: their mass
// at their speed along the way from them to its middle (relative to its own velocity), with vr_ragknock_body of the
// rest of the body's mass behind them when the pelvis or the chest is among them (the body's weight comes through its
// trunk), vr_ragknock_limb of it when only limbs meet it (loose joints carry little), at the body's middle's speed into
// it; a meeting slower than vr_ragknock_min_speed is a brush (none). The QC still gets the whole body's mass (its weight
// class) and a velocity whose length is that momentum over it (the strike's speed), along the parts' way. Wall-mounted
// things keep the old numbers (their detach rule).
struct BodyHit
{
    int       body{0};
    int       mon{0};
    float     mass{0.f}; // kg: the thrown body's
    glm::vec3 vel{0.f};  // units/s: its middle's (vr_ragknock: its strike's speed along its parts' way)
};
constexpr int   bodyHitsMost  = 16;
constexpr float thrownKeep    = 0.85f; // a thrown body's strike: this share of its fastest since the throw at least
constexpr float bodyHitMargin = 4.f;   // units round its parts' box, at least (and its middle's move in the frame)

// One ragdoll part's share of a body hit (vr_ragknock): its mass, velocity and box (units), whether it is the trunk's.
struct BodyHitPart
{
    float     mass{0.f};
    glm::vec3 vel{0.f};
    glm::vec3 lo{0.f}, hi{0.f};
    bool      trunk{false};
};

// A body meeting a monster this frame (vr_ragknock): whether a part meets its box, the strike (its length the momentum
// over the body's mass; zero a brush), whether nearly all of the body is in it (the meeting at its fullest).
struct RagKnock
{
    bool      met{false};
    glm::vec3 strike{0.f};
    bool      whole{false};
};

// The strike of a body's `parts` (its middle at `mid` units/s, `boost` its thrown-keep factor; `driven`: a stagger's
// drive carrying it, vr_ragknock_driven) meeting the box lo..hi of a monster moving at `monVel`, by vr_ragknock. `dt`
// grows each part's box by its own move in the frame. `meet`: the meeting's closing speed (a fresh one, `fresh`, sets
// it; its speeds go no higher while they stay met).
RagKnock ragKnockStrike(
    const BodyHitPart* parts,
    int                count,
    float              bodyMass,
    const glm::vec3&   mid,
    float              boost,
    bool               driven,
    const glm::vec3&   monLo,
    const glm::vec3&   monHi,
    const glm::vec3&   monVel,
    float              dt,
    float&             meet,
    bool               fresh)
{
    RagKnock  k{};
    float     touchMass = 0.f;
    bool      trunk     = false;
    glm::vec3 momentum{0.f}, at{0.f};
    for (int i = 0; i < count; i++)
    {
        const BodyHitPart& p    = parts[i];
        const float        grow = za::max(bodyHitMargin, glm::length(p.vel) * boost * dt);
        if (p.hi.x + grow < monLo.x || p.lo.x - grow > monHi.x || p.hi.y + grow < monLo.y || p.lo.y - grow > monHi.y ||
            p.hi.z + grow < monLo.z || p.lo.z - grow > monHi.z)
        {
            continue;
        }
        touchMass += p.mass;
        momentum += p.mass * p.vel;
        at += p.mass * 0.5f * (p.lo + p.hi);
        trunk = trunk || p.trunk;
    }
    if (touchMass <= 0.f || bodyMass <= 0.f)
    {
        return k;
    }
    k.met   = true;
    k.whole = touchMass >= 0.9f * bodyMass;
    at /= touchMass;
    const glm::vec3 partsVel = momentum / touchMass * boost - monVel;
    glm::vec3       into     = 0.5f * (monLo + monHi) - at;
    const float     far      = glm::length(into);
    into = far > 0.01f ? into / far : (glm::length(partsVel) > 0.01f ? glm::normalize(partsVel) : glm::vec3{0.f});
    float partsIn = za::max(glm::dot(partsVel, into), 0.f);
    float bodyIn  = za::max(glm::dot(mid * boost - monVel, into), 0.f);
    if (fresh)
    {
        meet = za::max(partsIn, bodyIn);
    }
    constexpr float meetGive = 1.1f; // (its speeds measured afresh each frame: a little over the meeting's)
    partsIn                  = za::min(partsIn, meetGive * meet);
    bodyIn                   = za::min(bodyIn, meetGive * meet);
    if (partsIn < za::max(vr_ragknock_min_speed.value, 0.f))
    {
        return k; // (a brush: a limb laid on it, a body sliding by its side, one falling through it)
    }
    // (A stagger's drive holds the body together and pushes on through it: all of it, harder.)
    const float share = driven ? 1.f : za::clamp(trunk ? vr_ragknock_body.value : vr_ragknock_limb.value, 0.f, 1.f);
    float       push  = touchMass * partsIn + share * za::max(bodyMass - touchMass, 0.f) * za::min(bodyIn, partsIn);
    if (driven)
    {
        push *= za::max(vr_ragknock_driven.value, 0.f);
    }
    const glm::vec3 way = glm::length(partsVel) > 0.01f ? glm::normalize(partsVel) : into;
    if (vr_kdtrig_debug.value >= 2.f)
    {
        Con_Printf("ragknock: %.0f of %.0f kg meet it (%s%s) at %.0f u/s into it, the body %.0f: %.0f kg u/s, as %.0f u/s\n",
                   touchMass,
                   bodyMass,
                   trunk ? "trunk" : "limbs",
                   driven ? ", driven" : "",
                   partsIn,
                   bodyIn,
                   push,
                   push / bodyMass);
    }
    k.strike = way * (push / bodyMass);
    return k;
}

void callBodyHits(float dt)
{
    if (vr_kdtrig.value == 0.f || vr_kdtrig_thrown_on.value == 0.f || world->ragdolls.empty())
    {
        return;
    }
    const func_t fn = qvr::progs::bindings().KdTrig_BodyHit;
    if (!fn)
    {
        return;
    }
    const double                     window     = static_cast<double>(za::max(vr_kdtrig_thrown_window.value, 0.f));
    const float                      least      = 0.25f * za::max(vr_kdtrig_thrown_speed.value, 1.f);
    const int                        mountField = fields().vr_mount;
    za::Array<BodyHit, bodyHitsMost> hits{};
    int                              count = 0;
    const int mark  = Temp_Mark(); // (the temporary stack: zone.h; one query's finds, each edict once)
    const int space = qcvm->num_edicts;
    edict_t** list  = nullptr; // (made for the first body fast enough)
    for (RagdollBodies& r : world->ragdolls)
    {
        // Its meetings (vr_ragknock): those it did not meet last frame are over; the rest wait to be met again.
        int kept = 0;
        for (int m = 0; m < r.meetCount; m++)
        {
            if (r.meets[static_cast<za::SizeT>(m)].seen)
            {
                r.meets[static_cast<za::SizeT>(kept)]        = r.meets[static_cast<za::SizeT>(m)];
                r.meets[static_cast<za::SizeT>(kept++)].seen = false;
            }
        }
        r.meetCount = kept;
        if (r.num <= 0 || !r.rig || r.num >= qcvm->num_edicts || count >= bodyHitsMost)
        {
            continue;
        }
        const double sinceThrown = qcvm->time - r.thrownAt;
        const bool   thrown      = r.thrownAt >= 0.0 && sinceThrown >= 0.0 && sinceThrown <= window;
        const int    num         = r.num;
        const bool   held        = za::findIf(world->ragdollGrabs.begin(),
                                              world->ragdollGrabs.end(),
                                              [num](const World::RagdollGrab& g)
        { return g.num == num && g.player >= 1; }) != world->ragdollGrabs.end();
        const bool   flung       = vr_kdtrig_flung.value != 0.f && !held;
        if (!thrown && !flung && !(held && impactSwinger(num, -1) >= 0))
        {
            continue;
        }
        // Its middle's speed first: most bodies go too slowly to strike, and their parts' boxes are the dear half.
        float                             mass     = 0.f;
        b3Vec3                            momentum = b3Vec3_zero;
        za::Array<int, ragdoll::maxBones> bones;
        int                               partCount = 0;
        for (int b = 0; b < r.count; b++)
        {
            const b3BodyId body = r.body[static_cast<za::SizeT>(b)];
            if (partCut(r, b) || r.rig->bones[b].joint == ragdoll::Joint::Loose || B3_IS_NULL(body) || !b3Body_IsValid(body))
            {
                continue;
            }
            const float  m = b3Body_GetMass(body);
            const b3Vec3 v = b3Body_GetLinearVelocity(body);
            mass += m;
            momentum                                   = b3MulAdd(momentum, m, v);
            bones[static_cast<za::SizeT>(partCount++)] = b;
        }
        if (mass <= 0.f)
        {
            continue;
        }
        glm::vec3   vel   = world->toU(b3MulSV(1.f / mass, momentum));
        const float speed = glm::length(vel);
        if (thrown)
        {
            r.thrownPeak = za::max(r.thrownPeak, speed);
        }
        if (speed < least)
        {
            continue;
        }
        za::Array<BodyHitPart, ragdoll::maxBones> parts;
        glm::vec3                                 lo{1e9f}, hi{-1e9f};
        for (int i = 0; i < partCount; i++)
        {
            const int      b    = bones[static_cast<za::SizeT>(i)];
            const b3BodyId body = r.body[static_cast<za::SizeT>(b)];
            const b3AABB   box  = b3Body_ComputeAABB(body);
            BodyHitPart&   part = parts[static_cast<za::SizeT>(i)];
            part.mass           = b3Body_GetMass(body);
            part.vel            = world->toU(b3Body_GetLinearVelocity(body));
            part.lo             = world->toU(box.lowerBound);
            part.hi             = world->toU(box.upperBound);
            part.trunk = r.rig->bones[b].joint == ragdoll::Joint::Root || r.rig->bones[b].role == modelmeta::BoneRole::Chest;
            lo = glm::min(lo, part.lo);
            hi = glm::max(hi, part.hi);
        }
        if (!list)
        {
            list = static_cast<edict_t**>(Temp_Alloc(static_cast<za::SizeT>(space) * sizeof(edict_t*)));
        }
        // A thrown one strikes at thrownKeep of its fastest since the throw at least: its limbs dragging on the floor or
        // catching on the way slow its middle before it meets the monster (the throw's speed is what the thrower gave it).
        const glm::vec3 mid = vel;
        const bool driven = r.active.on && r.active.stagger.on; // (a stagger's backpedal carrying it: vr_ragknock_driven)
        float boost = 1.f;
        if (thrown && speed > 0.f && speed < thrownKeep * r.thrownPeak)
        {
            boost = thrownKeep * r.thrownPeak / speed;
            vel *= boost;
        }
        const float margin = za::max(bodyHitMargin, speed * dt);
        const float qlo[3] = {lo.x - margin, lo.y - margin, lo.z - margin};
        const float qhi[3] = {hi.x + margin, hi.y + margin, hi.z + margin};
        int         found  = 0;
        SV_AreaEdictsUnordered(qlo, qhi, list, &found, space); // (their boxes against the grown one, edges included)
        za::quickSort(list, list + found);                     // edict order (the edicts are one array)
        for (int i = 0; i < found && count < bodyHitsMost; i++)
        {
            edict_t*  e = list[i];
            const int n = NUM_FOR_EDICT(e);
            if (n == num || n < 1 || e->free)
            {
                continue;
            }
            const bool mounted = mountField >= 0 && fieldFloat(e, mountField) != 0.f;
            if (!mounted && (e->v.health <= 0.f || !(static_cast<int>(e->v.flags) & FL_MONSTER) ||
                             static_cast<int>(e->v.solid) == SOLID_NOT))
            {
                continue;
            }
            glm::vec3 strike = vel;
            if (!mounted)
            {
                int m = 0;
                while (m < r.meetCount && r.meets[static_cast<za::SizeT>(m)].mon != n)
                {
                    m++;
                }
                const bool known = m < r.meetCount;
                if (known && r.thrownAt > r.meets[static_cast<za::SizeT>(m)].since)
                {
                    r.meets[static_cast<za::SizeT>(m)] = {n, 0.f, false, qcvm->time}; // (thrown since they met: anew)
                }
                if (!known && r.meetCount >= static_cast<int>(r.meets.size()))
                {
                    continue; // (meeting more monsters at once than it keeps: the rest wait)
                }
                RagdollBodies::Meet meet = known ? r.meets[static_cast<za::SizeT>(m)]
                                                 : RagdollBodies::Meet{n, 0.f, false, qcvm->time};
                // (Its closing speed taken at the first frame it closes on it at all.)
                const RagKnock k = ragKnockStrike(parts.data(),
                                                  partCount,
                                                  mass,
                                                  mid,
                                                  boost,
                                                  driven,
                                                  glm::vec3{e->v.absmin[0], e->v.absmin[1], e->v.absmin[2]},
                                                  glm::vec3{e->v.absmax[0], e->v.absmax[1], e->v.absmax[2]},
                                                  glm::vec3{e->v.velocity[0], e->v.velocity[1], e->v.velocity[2]},
                                                  dt,
                                                  meet.speed,
                                                  meet.speed <= 0.f);
                if (!k.met)
                {
                    continue;
                }
                // One strike a meeting: its hardest within vr_ragknock_wait s of their meeting (a hand or a foot first,
                // the trunk a frame or two behind; a body driven on, harder as it goes), struck then, or sooner when
                // all of it is in it or it strikes no longer (moving off, or only brushing now).
                meet.seen = true;
                if (glm::length(k.strike) > glm::length(meet.best))
                {
                    meet.best = k.strike;
                }
                const bool ripe = qcvm->time - meet.since >= static_cast<double>(za::max(vr_ragknock_wait.value, 0.f)) ||
                                  k.whole || k.strike == glm::vec3{0.f};
                const bool fire = !meet.fired && ripe && meet.best != glm::vec3{0.f};
                meet.fired      = meet.fired || fire;
                if (!known)
                {
                    m = r.meetCount++;
                }
                r.meets[static_cast<za::SizeT>(m)] = meet;
                if (!fire)
                {
                    continue;
                }
                strike = meet.best;
            }
            hits[static_cast<za::SizeT>(count++)] = {num, n, mass, strike};
        }
    }
    Temp_FreeToMark(mark);
    for (int i = 0; i < count; i++)
    {
        const BodyHit& h = hits[static_cast<za::SizeT>(i)];
        if (h.body >= qcvm->num_edicts || h.mon >= qcvm->num_edicts || EDICT_NUM(h.body)->free || EDICT_NUM(h.mon)->free)
        {
            continue;
        }
        QcCallGuard guard;
        pr_global_struct->time = qcvm->time;
        G_INT(OFS_PARM0)       = EDICT_TO_PROG(EDICT_NUM(h.mon));
        G_INT(OFS_PARM1)       = EDICT_TO_PROG(EDICT_NUM(h.body));
        G_FLOAT(OFS_PARM2)     = h.mass;
        G_FLOAT(OFS_PARM3 + 0) = h.vel.x;
        G_FLOAT(OFS_PARM3 + 1) = h.vel.y;
        G_FLOAT(OFS_PARM3 + 2) = h.vel.z;
        PR_ExecuteProgram(fn);
    }
}

// The props' hardest hits this frame, to their .vr_impact (QC: an explosive box hit hard enough takes damage).
void callShocks()
{
    const int impactField = fields().vr_impact;
    for (const Shock& shock : world->shocks)
    {
        if (shock.num >= qcvm->num_edicts || shock.other >= qcvm->num_edicts)
        {
            continue;
        }
        edict_t*     ent   = EDICT_NUM(shock.num);
        edict_t*     other = EDICT_NUM(shock.other);
        const func_t fn    = ent->free || other->free ? 0 : fieldFunc(ent, impactField);
        if (!fn || world->slots[shock.num].kind != Kind::Prop)
        {
            continue;
        }
        if (vr_debug_box3d.value)
        {
            Con_Printf("box3d: %d %s hit %d %s at %.1f m/s\n",
                       shock.num,
                       PR_GetString(ent->v.classname),
                       shock.other,
                       PR_GetString(other->v.classname),
                       shock.speed);
        }
        const int oldSelf = pr_global_struct->self, oldOther = pr_global_struct->other;
        pr_global_struct->self  = EDICT_TO_PROG(ent);
        pr_global_struct->other = EDICT_TO_PROG(other);
        pr_global_struct->time  = qcvm->time;
        G_FLOAT(OFS_PARM0)      = shock.speed;
        PR_ExecuteProgram(fn);
        pr_global_struct->self  = oldSelf;
        pr_global_struct->other = oldOther;
    }
    world->shocks.clear();
}
} // namespace

// Box3D's custom filter, for the shapes that ask for it (a live grenade's, addPropShapes): a grenade doesn't meet
// its thrower's body (its .owner: the ogre it leaves, or the player who threw it back), as Quake's missiles don't.
// Asked when two shapes' boxes first overlap: a grenade thrown back at the ogre that threw it meets it.
// Whether a reach body's shape meets prop `other`'s (asked by shouldCollide, once as their boxes begin to overlap): an
// empty hand no grenade (an open palm catches it, a fist knocks it away: vr_grenade.qc).
[[nodiscard]] bool reachMeets(b3ShapeId reach, b3ShapeId other)
{
    const int num = numOf(other);
    if (num <= svs.maxclients || num >= static_cast<int>(world->slots.size()))
    {
        return true;
    }
    const Slot& s = world->slots[num];
    return !(s.kind == Kind::Prop && (b3Shape_GetFilter(reach).categoryBits & catReachHand) && isGrenade(s.model));
}

// Whether `round` passes through the gun lying about as `gun` to its load point (QC .vr_ammo_passgun: vr_reload.qc
// VR_Reload_PropsFrame), as a loose round passes through a held gun (reachSkips).
[[nodiscard]] bool passesGun(int round, int gun)
{
    const FieldOffsets& f = fields();
    if (f.vr_ammo_passgun < 0 || round <= svs.maxclients || gun <= svs.maxclients || round >= qcvm->num_edicts ||
        gun >= qcvm->num_edicts)
    {
        return false;
    }
    return fieldInt(EDICT_NUM(round), f.vr_ammo_passgun) == EDICT_TO_PROG(EDICT_NUM(gun));
}
} // namespace box3d::detail

extern "C" int VR_PushSkips(edict_t* ent)
{
    if (!world)
    {
        return 0;
    }
    const int num = NUM_FOR_EDICT(ent);
    return num < static_cast<int>(world->slots.size()) &&
           (world->slots[num].kind == Kind::Prop ||
            (world->slots[num].kind == Kind::Corpse && world->slots[num].corpseDynamic));
}

extern "C" float VR_PushFloatReach(void)
{
    // (Item Float Height is its box's middle over the floor: half a big pickup's box above it, a margin)
    return za::clamp(vr_item_float_height.value, 0.f, 260.f) + 40.f;
}

extern "C" void VR_PhysicsFrameEnd(void)
{
    printVersion();
    if (host_frametime > 0.0)
    {
        const SvProfNamedScope prof("navfollow serverFrame");
        nav::countFrame(); // (the navmesh's pool jobs land on a fixed server frame: counted here, rigid bodies or not)
        navfollow::serverFrame(); // (vr_nav_follow: each following player's path, sent him when it changes)
    }
    if (!wanted())
    {
        destroyWorld();
        return;
    }
    const float dt = static_cast<float>(host_frametime);
    if (dt <= 0.f)
    {
        if (world)
        {
            world->climbPulls.clear();
        }
        return;
    }
    ragtool::serverFrame(); // (the ragdoll tool's run, vr_ragtool: its next steps, the virtual hand, the log)
    ragtest::frame();       // (the ragdoll tests under way, vr_ragdoll_act: their next steps, whether each began)
    {
        const progs::ServerVm vm;
        pressTestFrame();    // (vr_prop_press_test under way: the hand's next target)
        gunDropsTestFrame(); // (vr_gun_drops_test under way: its next gun)
        waterTestFrame();    // (vr_box3d_water_test under way: its floaters, its throws)
        floatTestFrame();    // (vr_box3d_float_test under way: its stacks, its crate in the air)
#ifndef QVR_NO_TESTS
        doorTestFrame();   // (vr_box3d_door_test under way: its platform, its throws)
        bodiesTestFrame(); // (vr_physbugs_bodies_test under way: its case)
#endif
        const SvProfNamedScope prof("nav serverFrame");
        nav::serverFrame(); // (the props' marks on the navmesh: their rests looked at, their tiles' rebuilds joined)
    }
    QVR_PROFILE("box3d");
    const SvProfNamedScope prof("box3d (frame scope)");
    if (!world || world->map != sv.worldmodel || world->generation != mem::serverWorldGeneration() ||
        world->m2u != units::metresToUnits() || !meshCurrent(sv.worldmodel, world->m2u, world->mesh) ||
        world->levelCell != levelCell()) // (geomodbox3d: vr_box3d_level_chunk changed)
    {
        const double b0 = Sys_DoubleTime();
        destroyWorld();
        buildWorld();
        if (vr_debug_box3d.value || developer.value)
        {
            Con_Printf("box3d: world built in %.2f ms\n", (Sys_DoubleTime() - b0) * 1000.0);
        }
    }
    carveFrame(); // (geomodphys: the carved world's boxes taken out of the level's mesh, vr_box3d_carve.cpp)
    const double       t0 = Sys_DoubleTime();
    World::FrameSample sample;
    const double       now = qcvm->time; // (the server's: its clock moves on after the physics)
    updateSettings();
    {
        QVR_PROFILE("box3d sync");
        {
            QVR_PROFILE("box3d sync entities"); // (questspikes: the new bodies' share, for the hitch log)
            QVR_TRACY_CALL("box3d sync entities", syncEntities(dt));
        }
        QVR_TRACY_CALL("box3d sync limbs", syncLimbs(dt, now));
        QVR_TRACY_CALL("box3d sync hands", syncHands(dt));
        QVR_TRACY_CALL("box3d sync ragdoll grabs", syncRagdollGrabs(dt));
        if (!world->ragdollsInside.empty())
        {
            pruneRagdollsInside();
        }
        QVR_TRACY_CALL("box3d note throws", noteThrows());
        QVR_TRACY_CALL("box3d sync reach", syncReach(dt));
        QVR_TRACY_CALL("box3d sync portal copies", syncPortalCopies(dt));
        QVR_TRACY_CALL("box3d sync tool joints", syncToolJoints());
        QVR_TRACY_CALL("box3d sync prop ropes", syncPropRopes());
        QVR_TRACY_CALL("box3d sync flails", syncFlails(dt)); // AD support: the death sergeant's flail's heads
    }
    const double tSync = Sys_DoubleTime();
    {
        QVR_PROFILE("box3d water and hits");
        QVR_TRACY_CALL("box3d before step", beforeStep(dt));
        QVR_TRACY_CALL("box3d cap awake gibs", capAwakeGibs());
        QVR_TRACY_CALL("box3d ragdolls in liquids", ragdollsInLiquids(dt));
        QVR_TRACY_CALL("box3d limbs in liquids",
                       limbsInLiquids(dt / static_cast<float>(
                                               za::max(1, CLAMP(1, static_cast<int>(za::ceil(dt * 45.f - 0.01f)), 3)))));
        QVR_TRACY_CALL("box3d before standing", beforeStanding());
        QVR_TRACY_CALL("box3d walk into ragdolls", walkIntoRagdolls(dt)); // (before shoveBumped clears the bumps)
        QVR_TRACY_CALL("box3d shove bumped", shoveBumped(dt));
        QVR_TRACY_CALL("box3d nudge walked ragdolls", nudgeWalkedRagdolls(dt));
        QVR_TRACY_CALL("box3d ledge stomps", ledgeStompFrame()); // (feet on a hand holding a ledge: ledgebreak)
        QVR_TRACY_CALL("box3d ledge break test", ledgeBreakTestFrame());
        QVR_TRACY_CALL("box3d ragdoll body test", ragBodyTestFrame(dt));
        ragBodySoakFrame(dt);
        ragBodyNearFrame(dt);
        QVR_TRACY_CALL("box3d unstick props", unstickProps());
    }
    const double t1          = Sys_DoubleTime();
    const int    awakeBefore = b3World_GetAwakeBodyCount(world->id);

    // Box3D's step, in pieces of at most 1/45 s (a slow server frame).
    za::Vector<za::Pair<int, int>>& impacts = world->impacts;
    impacts.clear();
    world->shocks.clear();
    const int pieces   = stepPieces(dt);
    const int substeps = CLAMP(1, static_cast<int>(vr_box3d_substeps.value), 8);
    {
        QVR_PROFILE("box3d step");
        for (int i = 0; i < pieces; i++)
        {
            if (i > 0)
            {
                liftAgain(); // (Box3D clears the forces after each step)
                limbsInLiquids(dt / static_cast<float>(pieces));
            }
            feedPortalCopies();
            notePushed(dt / static_cast<float>(pieces));
            noteBraces(dt / static_cast<float>(pieces));
            pressStanding(dt / static_cast<float>(pieces));
            pressClimbing();
            noteFallSpeeds(dt / static_cast<float>(pieces));
            world->tasks.next.storeRelaxed(0);
            applySimdWidth(world->id);
            const double s0 = Sys_DoubleTime();
            b3World_Step(world->id, dt / static_cast<float>(pieces), substeps);
            sample.ms[PhaseSolver] += static_cast<float>((Sys_DoubleTime() - s0) * 1000.0);
            addProfile(world->stepProfile, b3World_GetProfile(world->id));
            finishPortalCopies();
            limitPushes(dt / static_cast<float>(pieces));
            world->steps++;
            touches(impacts);
            traceGibContacts();
        }
        notePress(dt / static_cast<float>(pieces)); // (the hands held back by the props they press: the next frame's)
    }
    world->stillTouching.clear();
    world->climbPulls.clear(); // (this frame's: climbPull)
    carryRagdolls();           // (through teleporters)
    carryCorpses();
    QVR_TRACY_CALL("box3d note crushes", noteCrushes(dt)); // (doors closing on ragdolls: vr_box3d_crush.cpp)
    const double t2 = Sys_DoubleTime();
    world->stepTime += t2 - t1;
    world->stepTimeMax = za::max(world->stepTimeMax, t2 - t1);
    world->stepFrames++;
    world->stepAwake += static_cast<za::U64>(b3World_GetAwakeBodyCount(world->id));
    if (stepTiming && world->stepSamples.size() < stepSamplesMax)
    {
        world->stepSamples.pushBack(World::StepSample{static_cast<float>((t2 - t1) * 1000.0), awakeBefore});
    }
    // Slow frames (over a millisecond; vr_debug_box3d 3: over 0.2) with Box3D's own profile and counts.
    if ((vr_debug_box3d.value || developer.value) && (t2 - t0) * 1000.0 > (vr_debug_box3d.value >= 3.f ? 0.2 : 1.0))
    {
        const b3Counters c = b3World_GetCounters(world->id);
        const b3Profile  p = b3World_GetProfile(world->id);
        Con_Printf(
            "box3d: slow frame %.2f ms (sync and water %.2f, step %.2f: pairs %.2f collide %.2f solve %.2f [setup %.2f "
            "constraints %.2f split %.2f sleep %.2f transforms %.2f refit %.2f] continuous %.2f), %d bodies (%d awake), %d "
            "contacts, %d pieces\n",
            (t2 - t0) * 1000.0,
            (t1 - t0) * 1000.0,
            (t2 - t1) * 1000.0,
            p.pairs,
            p.collide,
            p.solve,
            p.solverSetup,
            p.constraints,
            p.splitIslands,
            p.sleepIslands,
            p.transforms,
            p.refit,
            p.bullets,
            c.bodyCount,
            b3World_GetAwakeBodyCount(world->id),
            c.contactCount,
            pieces);
        if (vr_debug_box3d.value >= 2.f) // (geomodperf4: which bodies are awake, and their contacts)
        {
            int awake[9]{}, contacts[9]{}, gibs = 0, gibContacts = 0, gibsStill = 0;
            for (const Slot& s : world->slots)
            {
                if (s.kind == Kind::None || B3_IS_NULL(s.body) || !b3Body_IsAwake(s.body))
                {
                    continue;
                }
                const int k = za::min(static_cast<int>(s.kind), 8);
                ++awake[k];
                contacts[k] += b3Body_GetContactCapacity(s.body);
                gibs += s.gib ? 1 : 0;
                gibContacts += s.gib ? b3Body_GetContactCapacity(s.body) : 0;
                gibsStill += s.gib && b3Length(b3Body_GetLinearVelocity(s.body)) < 0.05f ? 1 : 0; // (resting, yet awake)
            }
            Con_Printf(
                "box3d: awake (contacts): prop %d (%d; gibs %d (%d), %d of them still), mover %d (%d), actor %d (%d), corpse %d (%d), "
                "fixture %d (%d), held %d, player %d; %d ragdolls\n",
                awake[static_cast<int>(Kind::Prop)],
                contacts[static_cast<int>(Kind::Prop)],
                gibs,
                gibContacts,
                gibsStill,
                awake[static_cast<int>(Kind::Mover)],
                contacts[static_cast<int>(Kind::Mover)],
                awake[static_cast<int>(Kind::Actor)],
                contacts[static_cast<int>(Kind::Actor)],
                awake[static_cast<int>(Kind::Corpse)],
                contacts[static_cast<int>(Kind::Corpse)],
                awake[static_cast<int>(Kind::Fixture)],
                contacts[static_cast<int>(Kind::Fixture)],
                awake[static_cast<int>(Kind::Held)],
                awake[static_cast<int>(Kind::Player)],
                static_cast<int>(world->ragdolls.size()));
            int colored = 0;
            for (int i = 0; i + 1 < B3_GRAPH_COLOR_COUNT; ++i)
            {
                colored += c.colorCounts[i];
            }
            Con_Printf(
                "box3d: constraints: %d colored, %d overflow (one thread); manifolds a contact 1..8: %d %d %d %d %d "
                "%d %d %d; %d awake contacts\n",
                colored,
                c.colorCounts[B3_GRAPH_COLOR_COUNT - 1],
                c.manifoldCounts[0],
                c.manifoldCounts[1],
                c.manifoldCounts[2],
                c.manifoldCounts[3],
                c.manifoldCounts[4],
                c.manifoldCounts[5],
                c.manifoldCounts[6],
                c.manifoldCounts[7],
                c.awakeContactCount);
        }
    }

    // The props into their entities (the awake ones, and those that just fell asleep), and the awake ones' slides (the
    // physics sounds' scrapes).
    const double tWrite = Sys_DoubleTime();
    {
        QVR_PROFILE("box3d write");
        QVR_TRACY_SCOPE(tracyScope, "box3d publish bodies");
        QVR_TRACY_CALL("box3d recoveries", updateRecoveries()); // (knocked-down monsters getting up: Knockdowns)
        const bool scrapes     = physsound::scrapesWanted();
        const bool bodyScrapes = scrapes && vr_physsound_bodies.value > 0.f;
        // (the slots with a body only: World::slotsActive)
        for (int num = nextActiveSlot(0); num > 0 && num < static_cast<int>(world->slots.size()) && num < qcvm->num_edicts;
             num = nextActiveSlot(num))
        {
            Slot& s = world->slots[num];
            if (s.ragdoll >= 0)
            {
                // (every tick while a part is awake, a part may be awake in an island of its own, his shotgun; none
                // while all of it sleeps unchanged: writeRagdoll)
                writeRagdoll(EDICT_NUM(num), s);
                if (bodyScrapes && s.ragdoll >= 0 && !s.asleep && !EDICT_NUM(num)->free)
                {
                    QVR_TRACY_CALL("box3d body slide", noteBodySlide(num, s, dt / static_cast<float>(pieces)));
                }
                continue;
            }
            if (s.kind == Kind::Corpse && s.corpseDynamic && (!s.asleep || b3Body_IsAwake(s.body)))
            {
                QVR_TRACY_CALL("box3d corpse write", writeCorpse(EDICT_NUM(num), s));
                if (bodyScrapes && !s.asleep && !EDICT_NUM(num)->free)
                {
                    QVR_TRACY_CALL("box3d body slide", noteBodySlide(num, s, dt / static_cast<float>(pieces)));
                }
                continue;
            }
            if (s.kind == Kind::Prop && (!s.asleep || b3Body_IsAwake(s.body)))
            {
                edict_t* ent = EDICT_NUM(num);
                QVR_TRACY_CALL("box3d prop write", writeProp(ent, s));
                if (ent->free)
                {
                    destroyBody(s);
                }
                else if (scrapes && !s.asleep && s.sound != physsound::Material::None)
                {
                    QVR_TRACY_CALL("box3d prop slide", noteSlide(num, s, dt / static_cast<float>(pieces)));
                }
            }
        }
        QVR_TRACY_CALL("box3d limb write", writeLimbs(now + host_frametime));
        QVR_TRACY_CALL("box3d ride standing", rideStanding());
    }
    const double tAfter = Sys_DoubleTime();
    QVR_PROFILE("box3d callbacks"); // (the rest: what it calls of the game's, and the knocks' sounds)
    // A live monster knocked down meets the trigger_hurt brushes its ragdoll lies in (fixes1206: one shoved into a
    // deadly pit died only when it got up); no other trigger (a teleporter or a push would move it from under its
    // ragdoll). After the writes: the QC it runs may kill it, gib it and free its ragdoll (nothing of it held here).
    for (int num = nextActiveSlot(0); num > 0 && num < static_cast<int>(world->slots.size()) && num < qcvm->num_edicts;
         num     = nextActiveSlot(num))
    {
        const int rag = world->slots[num].ragdoll;
        if (rag < 0 || !world->ragdolls[static_cast<za::SizeT>(rag)].knocked)
        {
            continue;
        }
        edict_t* ent = EDICT_NUM(num);
        if (!ent->free && ent->v.health > 0.f && ent->v.takedamage != 0.f && (static_cast<int>(ent->v.flags) & FL_MONSTER))
        {
            SV_TouchHurtLinks(ent);
        }
    }

    {
        QVR_TRACY_SCOPE(tracyScope, "box3d after callbacks");
        // Then what they touched, in the step's order, each pair once.
        for (za::SizeT i = 0; i < impacts.size(); i++)
        {
            const auto [a, b] = impacts[i];
            if (za::find(impacts.begin(), impacts.begin() + static_cast<za::PtrDiffT>(i), impacts[i]) !=
                impacts.begin() + static_cast<za::PtrDiffT>(i))
            {
                continue;
            }
            edict_t* ea = EDICT_NUM(a);
            edict_t* eb = EDICT_NUM(b);
            if (ea->free || eb->free)
            {
                continue;
            }
            if (world->slots[a].kind == Kind::Prop && world->slots[b].kind == Kind::Mover)
            {
                // A prop meeting a door, a lift or a button: as two props below, its touch sees the speed it came at, not
                // what the bounce left (a rock thrown at a wall button presses it from vr_button_throw_speed: QC buttons.qc).
                const glm::vec3 after = vec(ea->v.velocity), before = world->slots[a].arrival;
                const bool      faster = glm::length(before) > glm::length(after);
                if (faster)
                {
                    store(before, ea->v.velocity);
                    VR_FindRadius_MayMove(ea); // (findradiusmoving's movers)
                }
                SV_Impact(ea, eb);
                if (faster && !ea->free && vec(ea->v.velocity) == before)
                {
                    store(after, ea->v.velocity);
                    VR_FindRadius_MayMove(ea); // (findradiusmoving's movers)
                }
                continue;
            }
            if (world->slots[a].kind != Kind::Prop || world->slots[b].kind != Kind::Prop)
            {
                SV_Impact(ea, eb);
                continue;
            }
            // Two props (a thrown weapon, box or gib meeting a gib or a head lying about, what takes damage): they touch
            // after the step, whose bounce has spent the thrown one's speed, so its hit was too slow to hurt
            // (forcegrabbable_touch: vr_throw_hit_min_speed, the damage by speed). The touch sees the velocities they came
            // with (the step's start), as a monster's (touchNearby, before the step) does; what the touch sets stays, else
            // the step's are put back.
            const glm::vec3 afterA = vec(ea->v.velocity), afterB = vec(eb->v.velocity);
            const glm::vec3 beforeA = world->slots[a].arrival, beforeB = world->slots[b].arrival;
            if (vr_debug_box3d.value)
            {
                Con_Printf("box3d: %d %s and %d %s touch, at %.0f and %.0f u/s (%.0f and %.0f after the step)\n",
                           a,
                           PR_GetString(ea->v.classname),
                           b,
                           PR_GetString(eb->v.classname),
                           glm::length(beforeA),
                           glm::length(beforeB),
                           glm::length(afterA),
                           glm::length(afterB));
            }
            store(beforeA, ea->v.velocity);
            store(beforeB, eb->v.velocity);
            VR_FindRadius_MayMove(ea);
            VR_FindRadius_MayMove(eb); // (findradiusmoving's movers)
            SV_Impact(ea, eb);
            if (!ea->free && vec(ea->v.velocity) == beforeA)
            {
                store(afterA, ea->v.velocity);
                VR_FindRadius_MayMove(ea); // (findradiusmoving's movers)
            }
            if (!eb->free && vec(eb->v.velocity) == beforeB)
            {
                store(afterB, eb->v.velocity);
                VR_FindRadius_MayMove(eb); // (findradiusmoving's movers)
            }
        }
        callShocks();
        callFalls();
        callRagImpacts();
        callFlailHits(); // AD support (vr_box3d_flail.cpp)
        callBodyHits(dt);
        callCrushes();
        watchInside();
        physsound::frameEnd(); // the frame's knocks and scrapes
    }

    const double t3 = Sys_DoubleTime();
    if (frameTiming && world->frameSamples.size() < stepSamplesMax)
    {
        const auto ms = [](double a, double b) { return static_cast<float>((b - a) * 1000.0); };
        sample.ms[PhaseServerPhysics] = serverPhysicsStart > 0.0 && serverPhysicsStart <= t0 ? ms(serverPhysicsStart, t3) : 0.f;
        sample.ms[PhaseBox3D]     = ms(t0, t3);
        sample.ms[PhaseSync]      = ms(t0, tSync);
        sample.ms[PhaseBefore]    = ms(tSync, t1);
        sample.ms[PhaseStep]      = ms(t1, t2);
        sample.ms[PhaseWrite]     = ms(tWrite, tAfter);
        sample.ms[PhaseAfter]     = ms(tAfter, t3);
        sample.awake              = b3World_GetAwakeBodyCount(world->id);
        const b3Counters counters = b3World_GetCounters(world->id);
        sample.contacts           = counters.awakeContactCount;
        sample.islands            = counters.islandCount;
        sample.reachTouches       = reachTouchCount();
        ragdollContactSplit(sample.split);
        world->frameSamples.pushBack(sample);
    }
    serverPhysicsStart = 0.0;
}

extern "C" void VR_MonsterFell(edict_t* ent, float speed)
{
    if (ent)
    {
        // A standing monster landing (SV_Physics_Step): its feet's liquid cushions it (liquidFallShare).
        monsterFell(ent,
                    speed * liquidFallShare(
                                glm::vec3{ent->v.origin[0], ent->v.origin[1], ent->v.origin[2] + ent->v.mins[2] + 1.f}));
    }
}
