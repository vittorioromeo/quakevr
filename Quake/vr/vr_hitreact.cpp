// vr_hitreact.cpp -- living hit reactions (vr_hitreact.hpp; archive/ROUND22.md, "Active ragdolls: living hit reactions").

#include "q_types.h"
#include <stdio.h>
#include <stdlib.h>
#include "vr_mdldequant.hpp"
#include "vr_testkit.hpp"
#include "vr_hitreact.hpp"
#include "vr_modelcollide.hpp"
#include "vr_headaim.hpp"
#include "vr_hitreact_internal.hpp"
#include "glm/fwd.hpp"
#include "vr_client.hpp"
#include "vr_agarms.hpp"
#include "vr_agrigbase.hpp"
#include "vr_agbody.hpp"
#include "vr_agfeet.hpp"
#include "vr_aglegs.hpp"
#include "vr_playersteps.hpp"
#include "vr_aggrip.hpp"
#include "vr_protocol.hpp"
#include "vr_agoffgrip.hpp"
#include "vr_animsmooth.hpp"
#include "cvars/vr_cvars_agrunt.hpp"
#include "cvars/vr_cvars_misc_a.hpp"
#include "cvars/vr_cvars_misc_h.hpp"
#include "tunables/vr_tunables_misc_h.hpp"
#include "vr_seat.hpp" // (seat-shared arm poses: the seat posing, the seats compared by its test)
#include "Zancle/Algorithm/Fill.hpp"
#include "Zancle/Math/Remainder.hpp"
#include "vr_netquat.hpp"
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/mat3x3.hpp>
#include <glm/mat4x4.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>
#include <glm/ext/matrix_transform.hpp>
#include <glm/gtc/quaternion.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "strl_fn.h"
#include "common.h"
#include "mathlib.h"
#include "cvar.h"
#include "protocol.h"
#include "cmd.h"
#include "console.h"
#include "render.h"
#include "client.h"
#include "gl_model.h"
#include "glquake.h"
#include "host.h"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/Strlen.hpp"
#include "Zancle/Base/Strrchr.hpp"
#include "vr_agpose.hpp"
#include "vr_modelmetadata.hpp"
#include "vr_ragdoll.hpp"
#include "vr_rigpose.hpp"
#include "vr_mem.hpp"
#include "vr_poselive.hpp"
#include "vr_posestudio.hpp"
#include "vr_rig2.hpp"
#include "vr_rigstudio.hpp"
#include "vr_grasp.hpp"
#include "vr_view.hpp"
#include "vr_render.hpp"
#include "vr_weapons.hpp"
#include "vr_twohand.hpp"
#include "vr_geom_closest.hpp"
#include "vr_region_shared.h"
#include "vr_tracy.h"


#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Chrono/Clock.hpp"
#include "Zancle/Container/AnkerlUnorderedDense.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Acos.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Exp.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/Math/Sqrt.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Trait/IsTriviallyCopyable.hpp"
#include "Zancle/Base/Memcpy.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strstr.hpp"
#include "vr_api_proto.h"


using namespace qvr;

namespace
{

constexpr int       maxKicks = 4;           // an entity's kicks at once (the oldest replaced)
constexpr float     life     = 0.6f;        // s (times vr_hit_react_time): a kick's answer is ~0 past it
constexpr float     zeta     = 0.6f;        // the spring's damping ratio: a swing back of about a tenth
constexpr float     omega    = 15.7f;       // its natural frequency (rad/s): the peak at about 74 ms
constexpr float     boneTurn = 0.45f;       // rad: the struck bone's turn at size 1 (its parents: half each further up)
constexpr float     kneeBend = 0.5f;        // rad: a leg hit's knee buckling at size 1
constexpr float     leanTurn = 0.2f;        // rad: ... the torso leaning over that leg
constexpr float     whiplash = 0.3f;        // the head's turn against the torso's (it lags)
constexpr float     tiltTurn = 0.12f;       // rad: the whole-model tilt at size 1 (models with no rig)
constexpr glm::vec3 forward{1.f, 0.f, 0.f}; // a model's facing (Quake's: +x)
constexpr glm::vec3 up{0.f, 0.f, 1.f};

// One blow (QVR_SVC_HITREACT), turned into bones' turns at its first draw (the pose then).
struct Kick
{
    double          start{0.0};           // cl.time it came
    glm::vec3       at{0.f}, dir{0.f};    // the point struck and the push (world, as it came)
    int             part{VR_REGION_NONE}; // PositionalDamage's: a VR_REGION_* (vr_region_shared.h; a Region), or none
    float           size{0.f}; // its turns' scale (by the share of health the blow took, vr_hit_react_strength)
    bool            resolved{false};
    const qmodel_t* model{nullptr}; // the model it was resolved for (another one since: ignored)
    bool            rigged{false};  // resolved for the bones (else the tilt)
    int             hitBone{-1};
    za::U32         bones{0};                  // the bones turned (bits)
    glm::vec3       turn[ragdoll::maxBones]{}; // each one's turn (axis times angle, rad) in its own frame (rest space)
    glm::vec3       tilt{0.f};                 // the whole-model tilt (entity space)
    float           hold{0.f}; // a guard's (part guardPart): s its arms stay up (then down over guardOut)
};

// A guard (QC VR_Guard_Raise; vr_ragdoll_active_guard): its arms up before its face from a blow coming from `at`, posed
// afresh each frame (guardTurns), eased in over guardIn, held, eased out over guardOut.
constexpr int   guardPart = 9;
constexpr float guardIn   = 0.12f;
constexpr float guardOut  = 0.25f;

struct Reaction
{
    Kick   kicks[maxKicks];
    int    count{0};
    double traced{-1.0}; // the cl.time of its last `hittrace` line (vr_hit_react_debug 2)
};

// The entities reacting, by number (the client's: parseEvent on the main thread, read as it draws them, also the
// main thread's).
struct HitReacts
{
    ankerl::unordered_dense::map<int, Reaction> entities;
};
mem::Cache<HitReacts> reacts{"hit reactions", mem::MapChange};

// The drawing's cost since the last vr_hit_react_info (boneKicks and tiltModel, every alias model drawn: the lookup
// alone for one not reacting). The main thread.
struct Cost
{
    long long ns{0};
    int       calls{0}, frames{0};
    double    lastTime{-1.0};
};
Cost cost;
bool costPaused = false; // seat-shared: pauseCost, the AO gather's workers under way (once a frame)

void countCost(long long ns)
{
    if (costPaused)
    {
        return;
    }
    cost.ns += ns;
    cost.calls++;
    if (cl.time != cost.lastTime)
    {
        cost.lastTime = cl.time;
        cost.frames++;
    }
}

[[nodiscard]] float timeScale()
{
    return za::clamp(vr_hit_react_time.value, 0.25f, 4.f);
}

// The spring's answer to a blow at age `t` (s): 0 at 0, a peak of 1, a small swing back, 0 past `life`.
[[nodiscard]] float envelope(float t)
{
    t /= timeScale();
    if (!(t > 0.f) || t >= life)
    {
        return 0.f;
    }
    const float root  = za::sqrt(1.f - zeta * zeta);
    const float wd    = omega * root;
    const float peakT = za::acos(zeta) / wd;
    const float peak  = za::exp(-zeta * omega * peakT) * root; // (sin at the peak: root)
    return za::exp(-zeta * omega * t) * za::sin(wd * t) / peak;
}

} // namespace

namespace hitreact_detail
{

// Where the renderer draws it (R_SetupEntityTransform's step lerp; called while it is drawn, after that has run): its
// origin and yaw. Not e->origin: a stepping monster's is where its next step ends, up to a step (15 units) ahead of
// the drawn body (the armed grunts' hands jumped by that at every step: ROUND22, "Armed grunts: presentation").
[[nodiscard]] glm::vec3 drawnOrigin(const entity_t* e, float* yawDeg)
{
    glm::vec3 o, a;
    render::drawnPlace(*e, o, a);
    if (yawDeg)
    {
        *yawDeg = a[1];
    }
    return o;
}

} // namespace hitreact_detail

namespace
{

// The entity's space as drawn (its yaw and scale; a monster has no pitch or roll): world -> model units.
[[nodiscard]] glm::vec3 toLocal(const entity_t* e, const glm::vec3& v, bool point)
{
    float           yawDeg = 0.f;
    const glm::vec3 o      = drawnOrigin(e, &yawDeg);
    glm::vec3       d      = point ? v - o : v;
    const float     yaw    = yawDeg * (3.14159265f / 180.f);
    const float     c = za::cos(yaw), s = za::sin(yaw);
    glm::vec3       out{c * d.x + s * d.y, -s * d.x + c * d.y, d.z};
    if (point)
    {
        out /= za::max(ENTSCALE_DECODE(e->scale), 0.01f);
    }
    return out;
}

using geom::segmentDistance;

// The bone nearest `h` (posed model space), of region `want` if any is (else of any); loose bones never.
[[nodiscard]] int nearestBone(const ragdoll::Rig& rig, const rigpose::Rigid* posed, const glm::vec3& h, int want)
{
    int   best  = -1;
    float bestD = 1e30f;
    for (int pass = 0; pass < 2 && best < 0; pass++)
    {
        for (int b = 0; b < rig.numBones; b++)
        {
            const ragdoll::Bone& bone = rig.bones[b];
            if (bone.joint == ragdoll::Joint::Loose || (pass == 0 && want >= 0 && static_cast<int>(regionOf(bone)) != want))
            {
                continue;
            }
            const float d = segmentDistance(h, rigpose::apply(posed[b], bone.pivot), rigpose::apply(posed[b], bone.end));
            if (d < bestD)
            {
                bestD = d;
                best  = b;
            }
        }
    }
    return best;
}


// The turn (axis times angle) the push `d` at `h` gives a bone jointed at `j`: about the push's torque, as much as the
// push is across the lever.
[[nodiscard]] glm::vec3 torqueTurn(const glm::vec3& h, const glm::vec3& j, const glm::vec3& d, float angle)
{
    const glm::vec3 r   = h - j;
    const float     len = za::sqrt(glm::dot(r, r));
    if (len < 0.5f)
    {
        return glm::vec3{0.f};
    }
    return glm::cross(r, d) * (angle / len);
}

// The turn the push `d` at `h` gives bone `b` (posed): bent the push's way about its joint, as much as the push is
// across the bone (a blow at the joint's own height bends it too: the bone's weight is along it, not at the joint), and
// twisted about its length by a blow off its middle (at most a third as much, 8 units off).
[[nodiscard]] glm::vec3 boneTurnOf(const ragdoll::Rig&   rig,
                                   const rigpose::Rigid* posed,
                                   int                   b,
                                   const glm::vec3&      h,
                                   const glm::vec3&      d,
                                   float                 angle)
{
    const glm::vec3 j     = rigpose::apply(posed[b], rig.bones[b].pivot);
    const glm::vec3 along = rigpose::apply(posed[b], rig.bones[b].end) - j;
    const float     len   = za::sqrt(glm::dot(along, along));
    if (len < 0.5f)
    {
        return torqueTurn(h, j, d, angle);
    }
    const glm::vec3 axis  = along / len;
    const float     twist = za::clamp(glm::dot(glm::cross(h - (j + 0.5f * along), d), axis) / 8.f, -1.f, 1.f);
    return (glm::cross(axis, d) + axis * (twist / 3.f)) * angle;
}

// The bones' turns of kick `k` on a rigged model in the pose `posed`.
void resolveRig(Kick& k, const entity_t* e, const ragdoll::Rig& rig, const rigpose::Rigid* posed)
{
    const glm::vec3 h  = toLocal(e, k.at, true);
    glm::vec3       d  = toLocal(e, k.dir, false);
    const float     dl = za::sqrt(glm::dot(d, d));
    d                  = dl > 1e-4f ? d / dl : -forward;
    const int want     = k.part >= 0 && k.part < VR_REGION_COUNT ? k.part : VR_REGION_NONE; // (a part is a Region)
    glm::vec3 turn[ragdoll::maxBones];
    for (glm::vec3& t : turn)
    {
        t = glm::vec3{0.f};
    }
    const auto joint = [&](int b) { return rigpose::apply(posed[b], rig.bones[b].pivot); };
    int        b     = nearestBone(rig, posed, h, want);
    k.hitBone        = b;
    const int chest  = chestOf(rig);
    float     f      = 1.f;
    if (b >= 0 && rig.bones[b].parent < 0)
    {
        // The root (the pelvis) struck: driven back under the torso, which folds over it (the push's other way)
        b = chest;
        f = -0.6f;
    }
    // The bone struck and its parents up to the root, each about its joint, half as much each further up
    while (b >= 0 && rig.bones[b].parent >= 0 && rig.bones[b].joint != ragdoll::Joint::Loose)
    {
        turn[b] += boneTurnOf(rig, posed, b, h, d, boneTurn * k.size * f);
        f *= 0.5f;
        b = rig.bones[b].parent;
    }
    // A leg: the knee buckles (the shin bends back), the torso leans over it
    if (k.hitBone >= 0 && regionOf(rig.bones[k.hitBone]) == Region::Leg)
    {
        int shin = rig.bones[k.hitBone].joint == ragdoll::Joint::Hinge ? k.hitBone : -1;
        for (int c = 0; c < rig.numBones && shin < 0; c++)
        {
            if (rig.bones[c].parent == k.hitBone && rig.bones[c].joint == ragdoll::Joint::Hinge)
            {
                shin = c;
            }
        }
        if (shin >= 0)
        {
            const int       thigh = rig.bones[shin].parent;
            glm::vec3       axis  = posed[shin].rot * rig.bones[shin].hinge;
            const glm::vec3 knee  = joint(shin);
            const glm::vec3 foot  = rigpose::apply(posed[shin], rig.bones[shin].end);
            if (glm::dot(glm::cross(axis, foot - knee), forward) > 0.f)
            {
                axis = -axis; // (the foot goes back)
            }
            turn[shin] += axis * (kneeBend * k.size);
            if (thigh >= 0 && rig.bones[thigh].parent >= 0 && regionOf(rig.bones[thigh]) == Region::Leg)
            {
                if (chest >= 0)
                {
                    glm::vec3 side = joint(thigh) - joint(rig.bones[thigh].parent);
                    side.z         = 0.f;
                    const float sl = za::sqrt(glm::dot(side, side));
                    side           = (sl > 1e-3f ? side / sl : glm::vec3{0.f}) + 0.5f * forward;
                    turn[chest] += glm::cross(up, side) * (leanTurn * k.size);
                }
            }
        }
    }
    // The head lags the torso's turn (when it wasn't struck itself)
    const int head = rig.head >= 0 ? rig.head : findBone(rig, Region::Head, -2);
    if (head >= 0 && chest >= 0 && k.hitBone >= 0 && regionOf(rig.bones[k.hitBone]) != Region::Head &&
        rig.bones[head].parent == chest)
    {
        turn[head] -= whiplash * turn[chest];
    }
    k.bones = 0;
    for (int i = 0; i < rig.numBones; i++)
    {
        if (glm::dot(turn[i], turn[i]) > 1e-10f)
        {
            k.bones |= 1u << i;
            k.turn[i] = glm::conjugate(posed[i].rot) * turn[i];
        }
        else
        {
            k.turn[i] = glm::vec3{0.f};
        }
    }
}

// The turn (axis times angle) taking direction `a` to `b` the shortest way.
[[nodiscard]] glm::vec3 arcTurn(const glm::vec3& a, const glm::vec3& b)
{
    const glm::vec3 x     = glm::cross(a, b);
    const float     s     = za::sqrt(glm::dot(x, x));
    const float     angle = za::atan2(s, glm::dot(a, b));
    return s > 1e-6f ? x * (angle / s) : glm::vec3{0.f};
}

// A guard's turns on a rigged model in the pose `posed` (added to `total` times `w`): each arm (an arm bone whose
// parent isn't one, and its arm child) bent by two-bone IK so its hand is before the face, towards the blow (`k.at`)
// and to its own side, its elbow down and out.
void guardTurns(const entity_t* e, const ragdoll::Rig& rig, const rigpose::Rigid* posed, const Kick& k, float w, glm::vec3* total)
{
    const int head = rig.head >= 0 ? rig.head : findBone(rig, Region::Head, -2);
    if (head < 0)
    {
        return;
    }
    const glm::vec3 face   = 0.5f * (rigpose::apply(posed[head], rig.bones[head].pivot) +
                                     rigpose::apply(posed[head], rig.bones[head].end));
    glm::vec3       toward = toLocal(e, k.at, true) - face;
    const float     tl     = za::sqrt(glm::dot(toward, toward));
    toward                 = tl > 1e-3f ? toward / tl : forward;
    glm::vec3   shield     = forward + toward;
    const float sl         = za::sqrt(glm::dot(shield, shield));
    shield                 = sl > 1e-3f ? shield / sl : forward;
    const int   chest      = chestOf(rig);
    const float mid        = chest >= 0 ? rigpose::apply(posed[chest], rig.bones[chest].pivot).y : 0.f;
    for (int u = 0; u < rig.numBones; u++)
    {
        const ragdoll::Bone& bu = rig.bones[u];
        if (regionOf(bu) != Region::Arm || bu.joint == ragdoll::Joint::Loose || bu.parent < 0 ||
            regionOf(rig.bones[bu.parent]) == Region::Arm)
        {
            continue;
        }
        int lo = -1;
        for (int c = 0; c < rig.numBones && lo < 0; c++)
        {
            if (rig.bones[c].parent == u && regionOf(rig.bones[c]) == Region::Arm &&
                rig.bones[c].joint != ragdoll::Joint::Loose)
            {
                lo = c;
            }
        }
        if (lo < 0)
        {
            continue;
        }
        const glm::vec3 S = rigpose::apply(posed[u], bu.pivot);
        const glm::vec3 E = rigpose::apply(posed[lo], rig.bones[lo].pivot);
        const glm::vec3 H = rigpose::apply(posed[lo], rig.bones[lo].end);
        const float     a = glm::length(E - S), b = glm::length(H - E);
        if (a < 0.5f || b < 0.5f)
        {
            continue;
        }
        const float     side = S.y >= mid ? 1.f : -1.f; // (a model's left: +y)
        const float     L    = a + b;
        const glm::vec3 G    = face + shield * (0.35f * L) + glm::vec3{0.f, side * 0.1f * L, 0.08f * L};
        const glm::vec3 d    = G - S;
        const float     dl   = za::max(glm::length(d), 1e-3f);
        const glm::vec3 dir  = d / dl;
        const float     dist = za::clamp(dl, za::abs(a - b) + 0.01f, 0.97f * (a + b));
        const float     cosA = za::clamp((a * a + dist * dist - b * b) / (2.f * a * dist), -1.f, 1.f);
        const float     sinA = za::sqrt(za::max(0.f, 1.f - cosA * cosA));
        glm::vec3   pole   = glm::vec3{0.f, side * 0.6f, -1.f} - dir * glm::dot(glm::vec3{0.f, side * 0.6f, -1.f}, dir);
        const float pl     = glm::length(pole);
        pole               = pl > 1e-3f ? pole / pl : glm::vec3{0.f, 0.f, -1.f};
        const glm::vec3 E2 = S + a * (cosA * dir + sinA * pole);
        const glm::vec3 H2 = S + dir * dist;
        const glm::vec3 tu = arcTurn(glm::normalize(E - S), glm::normalize(E2 - S));
        const glm::vec3 back = glm::inverse(rigpose::fromVector(tu)) * (H2 - E2);
        const glm::vec3 tf   = arcTurn(glm::normalize(H - E), glm::normalize(back));
        total[u] += w * tu;
        total[lo] += w * tf;
        if (vr_hit_react_debug.value >= 3.f)
        {
            Con_Printf("guardik %s S %.0f %.0f %.0f E %.0f %.0f %.0f H %.0f %.0f %.0f G %.0f %.0f %.0f face %.0f %.0f %.0f tu %.2f tf %.2f\n",
                       bu.name,
                       S.x,
                       S.y,
                       S.z,
                       E.x,
                       E.y,
                       E.z,
                       H.x,
                       H.y,
                       H.z,
                       G.x,
                       G.y,
                       G.z,
                       face.x,
                       face.y,
                       face.z,
                       glm::length(tu),
                       glm::length(tf));
        }
    }
}

// A guard's weight at age `t` (s), held `hold` s.
[[nodiscard]] float guardEnvelope(float t, float hold)
{
    const auto smooth = [](float x)
    {
        x = za::clamp(x, 0.f, 1.f);
        return x * x * (3.f - 2.f * x);
    };
    return smooth(t / guardIn) * (1.f - smooth((t - hold) / guardOut));
}

void resolveTilt(Kick& k, const entity_t* e)
{
    const glm::vec3 h  = toLocal(e, k.at, true);
    glm::vec3       d  = toLocal(e, k.dir, false);
    const float     dl = za::sqrt(glm::dot(d, d));
    d                  = dl > 1e-4f ? d / dl : -forward;
    const glm::vec3 feet{0.f, 0.f, e->model ? e->model->mins[2] : -24.f};
    k.tilt = torqueTurn(h, feet, d, tiltTurn * k.size * (k.part == 1 ? 1.3f : 1.f));
}

// The entity's reaction now, its kicks of a model other than its own dropped; null if none.
[[nodiscard]] Reaction* reactionOf(const entity_t* e)
{
    if (reacts.entities.empty() || vr_hit_react.value == 0.f || !e || !e->model)
    {
        return nullptr;
    }
    const int num = client::entityNumber(e);
    if (num < 0)
    {
        return nullptr;
    }
    const auto it = reacts.entities.find(num);
    if (it == reacts.entities.end() || it->second.count == 0)
    {
        return nullptr;
    }
    if (ragdoll::sourceModel(e))
    {
        // A ragdoll now (a knockdown, a stagger, its get-up's start: vr_ragactive.cpp's): its body is the physics', and
        // what kicks were under way are dropped, not taken up again when it stands (the server sends none meanwhile:
        // QC's vr_knockdown)
        it->second.count = 0;
        return nullptr;
    }
    return &it->second;
}

} // namespace

namespace hitreact_detail
{

// Apply b first, then a.
rigpose::Rigid composeRigid(const rigpose::Rigid& a, const rigpose::Rigid& b)
{
    rigpose::Rigid r;
    r.rot = a.rot * b.rot;
    r.pos = a.rot * b.pos + a.pos;
    return r;
}

} // namespace hitreact_detail

namespace
{

void traceLine(const entity_t* e, Reaction& r, const ragdoll::Rig* rig, const glm::vec3* total, float tiltDeg)
{
    if (vr_hit_react_debug.value < 2.f || r.traced == cl.time)
    {
        return;
    }
    r.traced = cl.time;
    char line[512];
    int  n = snprintf(line, sizeof(line), "hittrace %d t %.3f kicks %d", client::entityNumber(e), cl.time, r.count);
    if (rig)
    {
        float most     = 0.f;
        int   mostBone = -1;
        for (int b = 0; b < rig->numBones; b++)
        {
            const float a = za::sqrt(glm::dot(total[b], total[b])) * (180.f / 3.14159265f);
            if (a > most)
            {
                most     = a;
                mostBone = b;
            }
        }
        n += snprintf(line + n,
                      sizeof(line) - static_cast<za::SizeT>(n),
                      " most %.2f deg %s",
                      most,
                      mostBone >= 0 ? rig->bones[mostBone].name : "-");
        for (int b = 0; b < rig->numBones && n < static_cast<int>(sizeof(line)) - 24; b++)
        {
            const float a = za::sqrt(glm::dot(total[b], total[b])) * (180.f / 3.14159265f);
            if (a > 0.05f)
            {
                n += snprintf(line + n, sizeof(line) - static_cast<za::SizeT>(n), " %s=%.2f", rig->bones[b].name, a);
            }
        }
    }
    else
    {
        n += snprintf(line + n, sizeof(line) - static_cast<za::SizeT>(n), " tilt %.2f deg", tiltDeg);
    }
    Con_Printf("%s\n", line);
}

} // namespace

namespace hitreact_detail
{

RagErr ragErr;

} // namespace hitreact_detail

namespace
{

// A grip offset as a rigid motion (yaw about z, then pitch about y (down), then roll about x).
[[nodiscard]] rigpose::Rigid offsetRigid(const aggrip::Offset& o)
{
    constexpr float d2r = 3.14159265f / 180.f;
    rigpose::Rigid  r;
    r.rot = glm::normalize(glm::angleAxis(o.angles.y * d2r, glm::vec3{0.f, 0.f, 1.f}) *
                           glm::angleAxis(o.angles.x * d2r, glm::vec3{0.f, 1.f, 0.f}) *
                           glm::angleAxis(o.angles.z * d2r, glm::vec3{1.f, 0.f, 0.f}));
    r.pos = o.pos;
    return r;
}

} // namespace

namespace hitreact_detail
{

// A hand's grip offset for a weapon (vr_agarms: its kind's global one, the weapon's own on top).
[[nodiscard]] rigpose::Rigid gripRigid(int kind, int slot, int hand)
{
    const rigpose::Rigid w = offsetRigid(aggrip::offset(kind, slot, hand));
    return composeRigid(offsetRigid(aggrip::global(kind, hand)), w);
}

rigpose::Rigid gripRigidOf(const ArmedRig* a, int slot, int hand)
{
    // (AD's knights: their own kind's (agpose::adKnight, adposekind), shipping none: held as their own rest weapon is,
    // the Grips tab's edits of their kind laid on; before, the knight's edits on their zero default: adrigfix)
    const int kind = armedPoseKind(a);
    if (aggrip::autoUsed(kind, slot, hand))
    {
        // (rigauto4, no grip row: the weapon's hotspots carried into this row's fist frame)
        rigpose::Rigid gripInFist;
        float          handLen = 1.f;
        if (agarms::restFist(static_cast<int>(a - armedRigs), hand == aggrip::Main ? 0 : 1, gripInFist, handLen))
        {
            return aggrip::autoGrip(kind, hand, slot, gripInFist, handLen);
        }
    }
    return gripRigid(kind, slot, hand);
}

// A pistol carried low (its barrel down past 27 degrees) in one hand: no cup (the other cupping it
// there reached across the body, its upper arm through the torso).
[[nodiscard]] bool lowCarry(const agarms::Targets& t)
{
    return (t.weapon[0].rot * glm::vec3{1.f, 0.f, 0.f}).z < -0.45f;
}

} // namespace hitreact_detail

namespace
{

// The held weapons as drawn lately (hitreact::drawnWeaponTurn): each one's turn and shift off the server's.
struct DrawnTurn
{
    int       num{0};
    double    time{0.0};
    glm::vec3 turn{0.f}, off{0.f};
    glm::vec3 at{0.f}, fw{1.f, 0.f, 0.f}, up{0.f, 0.f, 1.f}; // where it was drawn (world): hitreact::drawnWeapon
    double    wasTime{-1.0}; // ... and the drawing before that (hitreact::drawnWeaponVel)
    glm::vec3 wasAt{0.f}, wasFw{1.f, 0.f, 0.f}, wasUp{0.f, 0.f, 1.f};
};
za::Vector<DrawnTurn> drawnTurns;

void noteDrawnTurn(int num, const entity_t& p, const glm::vec3& at, const glm::vec3& fw, const glm::vec3& up);

} // namespace

namespace hitreact_detail
{

void forgetDrawnTurns()
{
    drawnTurns.clear();
}

// A weapon drawn at `w` (model space of `e`; `kick`: its forearm's hit reaction on it, if any).
void placeProp(entity_t& p, const entity_t* e, const rigpose::Rigid& w, const rigpose::Rigid* kick)
{
    const rigpose::Rigid r   = kick ? composeRigid(*kick, w) : w;
    float                yaw = 0.f;
    (void)drawnOrigin(e, &yaw);
    const glm::vec3 at  = toWorld(e, r.pos);
    const glm::vec3 fw  = turnYaw(yaw, r.rot * glm::vec3{1.f, 0.f, 0.f});
    const glm::vec3 up  = turnYaw(yaw, r.rot * glm::vec3{0.f, 0.f, 1.f});
    const glm::vec3 a   = weaponAngles(fw, up);
    const int       num = static_cast<int>(&p - cl_entities);
    if (num > 0 && num < cl.num_entities)
    {
        noteDrawnTurn(num, p, at, fw, up);
    }
    for (int i = 0; i < 3; i++)
    {
        p.origin[i] = at[i];
        p.angles[i] = a[i];
    }
}

} // namespace hitreact_detail

namespace
{

constexpr za::SizeT maxDrawnTurns = 2 * rigpose::maxArmedPosed; // (a weapon in each hand)
constexpr double    drawnFresh    = 0.05; // s: a weapon placed by the arms this lately is drawn there (drawnWeapon)

[[nodiscard]] glm::vec3 forwardOfAngles(const float* angles)
{
    vec3_t a{-angles[0], angles[1], angles[2]}, f, r, u;
    AngleVectors(a, f, r, u);
    return {f[0], f[1], f[2]};
}

// placeProp's: the prop `p` (still at the server's place) is about to be drawn at `at`, its forward `fw`.
void noteDrawnTurn(int num, const entity_t& p, const glm::vec3& at, const glm::vec3& fw, const glm::vec3& up)
{
    const glm::vec3 f0  = glm::normalize(forwardOfAngles(p.angles));
    const glm::vec3 f1  = glm::normalize(fw);
    const glm::vec3 k   = glm::cross(f0, f1);
    const float     s   = glm::length(k);
    const float     deg = za::atan2(s, glm::dot(f0, f1)) * (180.f / 3.14159265f);
    DrawnTurn       d;
    d.num  = num;
    d.time = cl.time;
    d.turn = s > 1e-5f ? k * (deg / s) : glm::vec3{0.f};
    d.off  = at - geom::vec(p.origin);
    d.at   = at;
    d.fw   = f1;
    d.up   = glm::normalize(up);
    for (DrawnTurn& o : drawnTurns)
    {
        if (o.num == num)
        {
            const bool again = d.time == o.time; // (placed twice for one drawing: the one before stays)
            d.wasTime        = again ? o.wasTime : o.time;
            d.wasAt          = again ? o.wasAt : o.at;
            d.wasFw          = again ? o.wasFw : o.fw;
            d.wasUp          = again ? o.wasUp : o.up;
            o                = d;
            return;
        }
    }
    if (drawnTurns.size() >= maxDrawnTurns)
    {
        // (the stalest given up)
        za::SizeT old = 0;
        for (za::SizeT i = 1; i < drawnTurns.size(); i++)
        {
            old = drawnTurns[i].time < drawnTurns[old].time ? i : old;
        }
        drawnTurns[old] = d;
        return;
    }
    drawnTurns.pushBack(d);
}

} // namespace

namespace hitreact_detail
{

[[nodiscard]] bool heldProp(int num)
{
    return num > 0 && num < cl.num_entities && cl_entities[num].model && (cl_entities[num].effects & heldEffect) &&
           cl_entities[num].msgtime == cl.mtime[0];
}

[[nodiscard]] float viewDistance(const entity_t* e)
{
    const glm::vec3 o = drawnOrigin(e, nullptr);
    return glm::length(o - geom::vec(r_refdef.vieworg));
}

} // namespace hitreact_detail

namespace
{

// A ragdoll's drawn vertices and a hand's (rest, drawn) for their fit: drawnHandFit, ragWeaponMeasure.
struct RagWeaponScratch
{
    za::Vector<glm::vec3> drawn;
    za::Vector<glm::vec3> from, to;
};
RagWeaponScratch ragWeaponScratch;

// Ragdoll `num`'s hand `side` as drawn now: its vertices (agarms::handSkin's, the ones the posed arms hold a weapon by)
// fitted rest (times `scale`) -> drawn (world). Only skin the vertices used by the fit.
// `asDrawn` false: its latest physics step's vertices instead (the gun shape's, ragdollWeaponStep).
bool drawnHandFit(int num, const qmodel_t* src, int side, float scale, rigpose::Rigid& out, bool asDrawn = true)
{
    const za::Vector<int>*       verts = nullptr;
    const za::Vector<glm::vec3>* rest  = nullptr;
    rigpose::Rigid               grip;
    za::Vector<glm::vec3>&       drawn = ragWeaponScratch.drawn;
    if (!agarms::handSkin(src, side, verts, rest, grip) || !ragdoll::skinnedVertices(num, drawn, nullptr, asDrawn, verts))
    {
        return false;
    }
    za::Vector<glm::vec3>& from = ragWeaponScratch.from;
    za::Vector<glm::vec3>& to   = ragWeaponScratch.to;
    from.clear();
    to.clear();
    for (const int v : *verts)
    {
        if (v >= 0 && v < static_cast<int>(drawn.size()) && v < static_cast<int>(rest->size()))
        {
            from.pushBack((*rest)[static_cast<za::SizeT>(v)] * scale);
            to.pushBack(drawn[static_cast<za::SizeT>(v)]);
        }
    }
    if (from.size() < 3)
    {
        return false;
    }
    out = fitRigid(from.data(), to.data(), static_cast<int>(from.size()));
    return glm::dot(out.rot, out.rot) > 0.5f;
}

// Weapon model `weapon` held in ragdoll model `src`'s hand `side` (0 its main weapon's): `w` its frame in the hand's
// rest frame (the hand's grip frame, the weapon's grip offsets on it) and `handBone` the ragdoll's part that hand is
// drawn on (agarms::ragdollGrip). False: no armed rig.
[[nodiscard]] bool holdOnHand(const qmodel_t* src, const qmodel_t* weapon, int side, rigpose::Rigid& w, int& handBone)
{
    const ArmedRig* a = armedRigOf(src);
    rigpose::Rigid  gripFrame;
    handBone = -1;
    if (!a || !ragdoll::rigFor(const_cast<qmodel_t*>(src)) || !agarms::ragdollGrip(src, side, gripFrame, handBone))
    {
        return false;
    }
    w = composeRigid(gripFrame, gripRigidOf(a, weapons::slotForModel(weapon), side == 0 ? aggrip::Main : aggrip::Off));
    return true;
}

// A ragdoll's weapons (an active ragdoll's: a stagger, a shove's fall, a tug) on its hands as drawn now, by their grip
// offsets: never left floating while the server's catch up.
void ragdollProps(const ArmPose& s, const entity_t* e)
{
    const qmodel_t*     src = ragdoll::sourceModel(e);
    const ArmedRig*     a   = armedRigOf(src);
    const ragdoll::Rig* rig = a ? ragdoll::rigFor(const_cast<qmodel_t*>(src)) : nullptr;
    if (!rig)
    {
        return;
    }
    // (the hands' grip frames its posed arms held its weapons by, so the weapon stays as it was held: without this its
    // weapons were left to the server's placing, riding the limb nearest them as the ragdoll began, off the hand)
    for (int side = 0; side < 2; side++)
    {
        const int num = side == 0 ? s.prop : ((s.flags & apLeftWeapon) ? s.propL : 0);
        if (!heldProp(num))
        {
            continue;
        }
        entity_t&      p = cl_entities[num];
        rigpose::Rigid w;
        int            handBone = -1;
        if (!holdOnHand(src, p.model, side, w, handBone))
        {
            continue;
        }
        glm::quat rot;
        glm::vec3 pos;
        float     scale = 1.f;
        if (!ragdoll::drawnPart(client::entityNumber(e), handBone, rot, pos, scale))
        {
            continue;
        }
        // vr_agarms: the hand as drawn (its vertices' fit, rest -> now), as the posed arms moved those vertices when it
        // held the weapon alive. Its bone alone is not that: the authored rig blends the hand's vertices over the hand
        // and its forearm and fingers (the grunt's weapon was drawn 0.6 units and 20 degrees off its hand by it).
        if (rigpose::Rigid H; drawnHandFit(client::entityNumber(e), src, side, scale, H))
        {
            rot = H.rot;
            pos = H.pos;
        }
        // (Made from its posed arms, its hand on its forearm's bone: the hand's turn on it then, the weapon where it was.)
        else if (rigpose::Rigid wrist; agarms::ragdollWrist(client::entityNumber(e), src, side, wrist))
        {
            w = composeRigid(wrist, w);
        }
        const glm::vec3 at = rot * (scale * w.pos) + pos;
        const glm::quat wr = rot * w.rot;
        if (!placeable(rigpose::Rigid{wr, at - drawnOrigin(e, nullptr)}))
        {
            continue; // (no place for it on the ragdoll's hand now: the server's)
        }
        const glm::vec3 an = weaponAngles(wr * glm::vec3{1.f, 0.f, 0.f}, wr * glm::vec3{0.f, 0.f, 1.f});
        {
            // (vr_agrunt_ik_err: how far the server's own placing, drawn before this, was off the drawn hand)
            vec3_t sa{-p.angles[0], p.angles[1], p.angles[2]}, f, r, u;
            AngleVectors(sa, f, r, u);
            const glm::vec3 fw   = wr * glm::vec3{1.f, 0.f, 0.f};
            const float     off  = glm::length(geom::vec(p.origin) - at);
            const float     turn = za::acos(za::clamp(glm::dot(fw, geom::vec(f)), -1.f, 1.f)) * (180.f / 3.14159265f);
            ragErr.n++;
            ragErr.offMax = za::max(ragErr.offMax, off);
            ragErr.offSum += off;
            ragErr.turnMax = za::max(ragErr.turnMax, turn);
            ragErr.propFar = za::max(ragErr.propFar, glm::length(at - drawnOrigin(e, nullptr)));
        }
        noteDrawnTurn(num, p, at, wr * glm::vec3{1.f, 0.f, 0.f}, wr * glm::vec3{0.f, 0.f, 1.f}); // (hitreact::drawnWeapon)
        for (int i = 0; i < 3; i++)
        {
            p.origin[i] = at[i];
            p.angles[i] = an[i];
        }
    }
}

// vr_agrunt_ragweapon_check (vr_agrunt_test 88): an armed humanoid's held weapons against its hands as drawn now, per
// state (QC's tests name it: vr_agrunt_ragweapon_err <label>). The hand's grip frame fitted to its drawn vertices (the
// vertices the posed arms hold a weapon by: agarms::handSkin) against the weapon's own grip frame (its entity's frame
// less its grip offset); the hand's vertices and the weapon mesh inside the torso's
// proxies (vr_agbody) as drawn.
struct RagWeaponErr
{
    int   unmeasured{0};
    int   n{0};
    float gripMax{0.f}, gripSum{0.f}, turnMax{0.f};
    float handIn{0.f}, weaponIn{0.f};
};
RagWeaponErr ragWeaponErr;

[[nodiscard]] glm::quat rotOfAngles(const float* angles)
{
    vec3_t a{-angles[0], angles[1], angles[2]}, f, r, u;
    AngleVectors(a, f, r, u);
    const glm::mat3 m{geom::vec(f), -geom::vec(r), geom::vec(u)};
    return glm::normalize(glm::quat_cast(m));
}

void ragWeaponMeasure(const ArmPose& s, const entity_t* e)
{
    const qmodel_t*        src   = ragdoll::sourceModel(e);
    const ArmedRig*        a     = armedRigOf(src);
    const ragdoll::Rig*    rig   = a ? ragdoll::rigFor(const_cast<qmodel_t*>(src)) : nullptr;
    const int              num   = client::entityNumber(e);
    za::Vector<glm::vec3>& drawn = ragWeaponScratch.drawn;
    if (!rig || !ragdoll::skinnedVertices(num, drawn, nullptr, true))
    {
        if (vr_agrunt_ragweapon_check.value >= 2.f)
        {
            Con_Printf("ragweapon %d: not measured (%s)\n", num, rig ? "no skinned vertices" : "no rig");
        }
        return;
    }
    const int chest = boneNamed(*rig, "chest");
    // The torso as drawn: each part's rest -> now (world units; a ragdoll's scale 1 here).
    rigpose::Rigid posed[ragdoll::maxBones];
    float          scale = 1.f;
    for (int b = 0; b < rig->numBones; b++)
    {
        glm::quat r{1.f, 0.f, 0.f, 0.f};
        glm::vec3 t{0.f};
        if (ragdoll::drawnPart(num, b, r, t, scale))
        {
            posed[b] = rigpose::Rigid{r, t};
        }
    }
    const agbody::Proxies* px = chest >= 0 ? agbody::of(src, *rig, chest, a->torsoSides, a->torsoWide) : nullptr;
    const agbody::Posed    q = px && za::abs(scale - 1.f) < 1e-3f ? agbody::pose(*px, posed, nullptr) : agbody::Posed{};
    for (int side = 0; side < 2; side++)
    {
        const int                    pn    = side == 0 ? s.prop : ((s.flags & apLeftWeapon) ? s.propL : 0);
        const za::Vector<int>*       verts = nullptr;
        const za::Vector<glm::vec3>* rest  = nullptr;
        rigpose::Rigid               grip;
        if (!heldProp(pn) || !agarms::handSkin(src, side, verts, rest, grip) || verts->size() < 3)
        {
            if (vr_agrunt_ragweapon_check.value >= 2.f && pn > 0)
            {
                Con_Printf("ragweapon %d side %d: not measured (prop %d held %d)\n", num, side, pn, heldProp(pn) ? 1 : 0);
            }
            continue;
        }
        za::Vector<glm::vec3>& from = ragWeaponScratch.from;
        za::Vector<glm::vec3>& to   = ragWeaponScratch.to;
        from.clear();
        to.clear();
        float handIn = 0.f;
        for (const int v : *verts)
        {
            if (v < 0 || v >= static_cast<int>(drawn.size()) || v >= static_cast<int>(rest->size()))
            {
                continue;
            }
            from.pushBack((*rest)[static_cast<za::SizeT>(v)] * scale);
            to.pushBack(drawn[static_cast<za::SizeT>(v)]);
            if (q.n > 0)
            {
                handIn = za::max(handIn, agbody::depth(q, drawn[static_cast<za::SizeT>(v)], 0.f));
            }
        }
        if (from.size() < 3)
        {
            continue;
        }
        const rigpose::Rigid H       = fitRigid(from.data(), to.data(), static_cast<int>(from.size()));
        const glm::quat      wantRot = glm::normalize(H.rot * grip.rot);
        const glm::vec3      wantPos = H.rot * (grip.pos * scale) + H.pos;
        const entity_t&      p       = cl_entities[pn];
        const rigpose::Rigid off = gripRigidOf(a, weapons::slotForModel(p.model), side == 0 ? aggrip::Main : aggrip::Off);
        const glm::quat wr   = rotOfAngles(p.angles);
        const glm::quat gr   = glm::normalize(wr * glm::inverse(off.rot));
        const glm::vec3 gp   = geom::vec(p.origin) - scale * (gr * off.pos);
        const float     d    = glm::length(gp - wantPos);
        const float     turn = glm::degrees(2.f * za::acos(za::clamp(za::abs(glm::dot(gr, wantRot)), 0.f, 1.f)));
        // Compare the actual posed faces. The weapon's all-frame bounds include its
        // reload, and the grip line misses an upright sword almost entirely.
        float weaponIn = 0.f;
        if (q.n == 0 || !modelcollide::drawnTriangles(p, pn, from) || from.empty())
        {
            ragWeaponErr.unmeasured++;
            continue;
        }
        // Sample each triangle on a grid with at most one unit between neighbours,
        // including long edges and the interior (barrels with no verts in the middle).
        for (za::SizeT t = 0; t + 2 < from.size(); t += 3)
        {
            const glm::vec3& origin = from[t];
            const glm::vec3  u = from[t + 1] - origin, v = from[t + 2] - origin;
            const float      edge = za::max(glm::length(u), za::max(glm::length(v), glm::length(u - v)));
            const int        n    = 1 + static_cast<int>(edge);
            const float      step = 1.f / static_cast<float>(n);
            for (int i = 0; i <= n; i++)
            {
                const glm::vec3 row = origin + u * (step * static_cast<float>(i));
                for (int j = 0; j <= n - i; j++)
                {
                    weaponIn = za::max(weaponIn, agbody::depthIn(q, row + v * (step * static_cast<float>(j)), 0.f));
                }
            }
        }
        RagWeaponErr& r = ragWeaponErr;
        r.n++;
        r.gripMax = za::max(r.gripMax, d);
        r.gripSum += d;
        r.turnMax  = za::max(r.turnMax, turn);
        r.handIn   = za::max(r.handIn, handIn);
        r.weaponIn = za::max(r.weaponIn, weaponIn);
        if (vr_agrunt_ragweapon_check.value >= 2.f)
        {
            Con_Printf("ragweapon %d side %d: grip %.2f units %.1f deg off its hand; hand %.2f, weapon %.2f in its torso\n",
                       num,
                       side,
                       d,
                       turn,
                       handIn,
                       weaponIn);
        }
    }
}

} // namespace

namespace hitreact_detail
{

// A weapon's frame on a body (model space): finite, within reach of it.
[[nodiscard]] bool placeable(const rigpose::Rigid& w)
{
    const auto finite = [](float x)
    {
        za::U32 bits = 0;
        ZA_MEMCPY(&bits, &x, sizeof(bits));
        return (bits & 0x7f800000u) != 0x7f800000u && x > -1e6f && x < 1e6f; // (NaN, infinite: exponent all ones)
    };
    for (int i = 0; i < 3; i++)
    {
        if (!finite(w.pos[i]))
        {
            return false;
        }
    }
    if (!finite(w.rot.x) || !finite(w.rot.y) || !finite(w.rot.z) || !finite(w.rot.w) || glm::dot(w.rot, w.rot) < 0.5f)
    {
        return false;
    }
    return glm::length(w.pos) < 96.f;
}

} // namespace hitreact_detail

namespace
{

// --- The Pose Studio's Live mode (vr_poselive.hpp): its subject's frames recorded, or drawn from its tape -----------

static_assert(sizeof(ArmPose) <= poselive::poseBytes, "the Live tape's room for an arm pose");
static_assert(sizeof(entity_t) <= poselive::entBytes, "the Live tape's room for an entity");
static_assert(ZA_IS_TRIVIALLY_COPYABLE(ArmPose), "copied as bytes");

// The subject as the game had it when paused (put back on Play): its arm pose, its solve's state, its entity.
struct LiveHeld
{
    bool          on{false};
    int           ent{0};
    ArmPose       pose;
    int           armsLen{0}, legsLen{0}, bodyLen{0};
    unsigned char arms[agarms::stateBytes]{};
    unsigned char legs[aglegs::stateBytes]{};
    unsigned char body[agbody::stateBytes]{};
    entity_t      place{};
};
LiveHeld liveHeld;

// `to`'s place, frames and their lerps from `from`, its times moved by `shift` seconds (drawn at another clock as at
// its own).
void livePlace(entity_t& to, const entity_t& from, float shift)
{
    for (int i = 0; i < 3; i++)
    {
        to.origin[i]         = from.origin[i];
        to.angles[i]         = from.angles[i];
        to.previousorigin[i] = from.previousorigin[i];
        to.currentorigin[i]  = from.currentorigin[i];
        to.previousangles[i] = from.previousangles[i];
        to.currentangles[i]  = from.currentangles[i];
    }
    const auto moved  = [shift](float t) { return t != 0.f ? t + shift : t; };
    to.frame          = from.frame;
    to.lerpflags      = from.lerpflags;
    to.lerpstart      = moved(from.lerpstart);
    to.lerptime       = from.lerptime;
    to.lerpfinish     = moved(from.lerpfinish);
    to.animlerpfinish = moved(from.animlerpfinish);
    to.previouspose   = from.previouspose;
    to.currentpose    = from.currentpose;
    to.animfrom       = from.animfrom;
    to.animpose0      = from.animpose0;
    to.animspan0      = from.animspan0;
    to.movelerpstart  = moved(from.movelerpstart);
    to.movelerpfinish = moved(from.movelerpfinish);
}

// Playing: the subject's frame on the tape before its solve (its inputs, the solve's state, its entity as drawn).
void liveRecord(const ArmPose& s, const entity_t* e, int pose1, int pose2, float blend)
{
    poselive::Frame* f = poselive::record();
    f->pose1           = pose1;
    f->pose2           = pose2;
    f->blend           = blend;
    f->frame           = e->frame;
    ZA_MEMCPY(f->ent, e, sizeof(entity_t));
    ZA_MEMCPY(f->pose, &s, sizeof(ArmPose));
    f->armsLen = agarms::saveState(s.ent, f->arms);
    f->legsLen = aglegs::saveState(s.ent, f->legs);
    f->bodyLen = agbody::saveState(s.ent, f->body);
}

// The keys' edits since a frame was recorded laid on its arm pose as QC lays its keys on (vr_armedgrunt_pose.qc
// VR_AGP_Pose: the targets' places and turns in its body's space after the torso's turn, the elbows' poles, the torso
// turning the targets about its waist).
void liveEdit(ArmPose& s, const agpose::Key& d, float scale)
{
    const auto turn = [](const glm::vec3& r)
    {
        const float a = glm::length(r);
        return a < 1e-4f ? glm::quat{1.f, 0.f, 0.f, 0.f} : glm::angleAxis(a * (3.14159265f / 180.f), r / a);
    };
    if (s.flags & apBody)
    {
        if (glm::length(d.v[agpose::Torso]) > 1e-4f)
        {
            const glm::vec3 t1 = s.torso + d.v[agpose::Torso];
            if (!(s.flags & apFixed))
            {
                const glm::quat R = glm::normalize(
                    posestudio::torsoRotation(t1) * glm::inverse(posestudio::torsoRotation(s.torso)));
                s.right = s.waist + R * (s.right - s.waist);
                s.left  = s.waist + R * (s.left - s.waist);
                s.fw    = R * s.fw;
                s.up    = R * s.up;
                s.fwL   = R * s.fwL;
                s.upL   = R * s.upL;
            }
            s.torso = t1;
        }
        s.elbowR += d.v[agpose::ElbowR];
        s.elbowL += d.v[agpose::ElbowL];
        for (glm::vec3* p : {&s.elbowR, &s.elbowL})
        {
            *p = glm::length(*p) > 1.f ? glm::normalize(*p) : *p;
        }
    }
    s.right += d.v[agpose::RPos] / scale;
    const glm::quat qr = turn(d.v[agpose::RTurn]);
    s.fw               = qr * s.fw;
    s.up               = qr * s.up;
    if (s.flags & apLeft)
    {
        s.left += d.v[agpose::LPos] / scale;
    }
    if (s.flags & apLeftWeapon)
    {
        const glm::quat ql = turn(d.v[agpose::LTurn]);
        s.fwL              = ql * s.fwL;
        s.upL              = ql * s.upL;
    }
}

// Paused: the subject drawn from the tape. The window's frames solved in turn at their own clocks (the first from its
// recorded state, each from its recorded inputs with the edits laid on), the last drawn at the live clock as it was.
void liveReplay(ArmPose& s, entity_t* e, const aliashdr_t* hdr)
{
    int first = 0, count = 0;
    if (!poselive::window(first, count) || count <= 0)
    {
        return;
    }
    if (!liveHeld.on)
    {
        liveHeld.on      = true;
        liveHeld.ent     = s.ent;
        liveHeld.pose    = s;
        liveHeld.armsLen = agarms::saveState(s.ent, liveHeld.arms);
        liveHeld.legsLen = aglegs::saveState(s.ent, liveHeld.legs);
        liveHeld.bodyLen = agbody::saveState(s.ent, liveHeld.body);
        liveHeld.place   = *e;
    }
    const double timeWas  = cl.time;
    const int    frameWas = host_framecount;
    const int    ent      = s.ent;
    const float  scale    = za::max(ENTSCALE_DECODE(e->scale), 0.01f);
    entity_t     rec;
    for (int k = 0; k < count; k++)
    {
        const poselive::Frame& f = poselive::at(first, k);
        if (k == 0)
        {
            agarms::loadState(ent, f.arms, f.armsLen);
            aglegs::loadState(ent, f.legs, f.legsLen);
            agbody::loadState(ent, f.body, f.bodyLen);
        }
        ZA_MEMCPY(&s, f.pose, sizeof(ArmPose));
        s.ent = ent;
        agpose::Key d;
        if (poselive::delta(f, d))
        {
            liveEdit(s, d, scale);
        }
        ZA_MEMCPY(&rec, f.ent, sizeof(entity_t));
        cl.time         = f.time;
        host_framecount = frameWas - (count - 1 - k); // (each frame of the window a frame of its own to the solve)
        livePlace(*e, rec, 0.f);
        poselive::setWarming(k < count - 1);
        relinkSkinned(s, e, hdr, f.pose1, f.pose2, f.blend, nullptr);
    }
    poselive::setWarming(false);
    cl.time         = timeWas;
    host_framecount = frameWas;
    livePlace(*e, rec, static_cast<float>(timeWas - poselive::at(first, count - 1).time));
}

// Play again: the subject as the game had it when paused.
void liveRelease(ArmPose& s, entity_t* e)
{
    liveHeld.on = false;
    s           = liveHeld.pose;
    agarms::loadState(s.ent, liveHeld.arms, liveHeld.armsLen);
    aglegs::loadState(s.ent, liveHeld.legs, liveHeld.legsLen);
    agbody::loadState(s.ent, liveHeld.body, liveHeld.bodyLen);
    livePlace(*e, liveHeld.place, 0.f);
}

} // namespace

namespace qvr::hitreact
{

bool ragdollWeaponStepImpl(int num, const qmodel_t* src, const qmodel_t* weapon, int side, float scale, rigpose::Rigid& out)
{
    rigpose::Rigid w, hand;
    int            handBone = -1;
    if (!src || !weapon || !holdOnHand(src, weapon, side, w, handBone) || !drawnHandFit(num, src, side, scale, hand, false))
    {
        return false;
    }
    out = rigpose::Rigid{hand.rot * w.rot, hand.rot * (scale * w.pos) + hand.pos};
    return true;
}

namespace
{
// Weapon `prop`'s drawn place, placed within the last `fresh` seconds; null if not.
[[nodiscard]] const DrawnTurn* drawnTurnOf(int prop, double fresh)
{
    const double now = cl.time;
    for (const DrawnTurn& d : drawnTurns)
    {
        if (d.num == prop && now - d.time <= fresh && now >= d.time)
        {
            return &d;
        }
    }
    return nullptr;
}
} // namespace

bool drawnWeaponTurnImpl(int prop, glm::vec3& turn, glm::vec3& off)
{
    const DrawnTurn* const d = drawnTurnOf(prop, 0.15);
    if (d)
    {
        turn = d->turn;
        off  = d->off;
    }
    return d != nullptr;
}

bool drawnWeaponImpl(int prop, glm::vec3& at, glm::vec3& fw, glm::vec3& up)
{
    for (const DrawnTurn& d : drawnTurns)
    {
        // (Placed by the arms or a ragdoll's hand in the last frames: the weapon as it is finally drawn, its client
        // entity after every step that moved it, read here (the server's frame, after the client's relink). Not placed
        // so lately: the server's own place is drawn, and none is given: a ragdoll's weapon placed from what it drew
        // would stay where it was.)
        if (d.num == prop && cl.time - d.time <= drawnFresh && cl.time >= d.time && prop > 0 &&
            prop < cl.num_entities && cl_entities[prop].model)
        {
            const entity_t& p = cl_entities[prop];
            vec3_t          a{-p.angles[0], p.angles[1], p.angles[2]}, f, r, u;
            AngleVectors(a, f, r, u);
            at = geom::vec(p.origin);
            fw = geom::vec(f);
            up = geom::vec(u);
            return true;
        }
    }
    return false;
}

bool drawnWeaponVelImpl(int prop, const glm::vec3& point, glm::vec3& vel)
{
    const DrawnTurn* const d  = drawnTurnOf(prop, drawnFresh);
    const double           dt = d && d->wasTime >= 0.0 ? d->time - d->wasTime : 0.0;
    if (dt <= 0.0 || dt > drawnFresh)
    {
        return false;
    }
    const glm::vec3 off = point - d->at;
    const glm::vec3 was = d->wasAt + d->wasFw * glm::dot(off, d->fw) + d->wasUp * glm::dot(off, d->up) +
                          glm::cross(d->wasUp, d->wasFw) * glm::dot(off, glm::cross(d->up, d->fw));
    vel                 = (point - was) / static_cast<float>(dt);
    return true;
}

bool drawnArmImpl(int ent, int side, glm::vec3& shoulder, glm::vec3& elbow, glm::vec3& hand)
{
    const ArmPose* s = armPoseOf(ent, false);
    if (!s || side < 0 || side > 1 || ent <= 0 || ent >= cl.num_entities || s->seenFrame < 0 ||
        host_framecount - s->seenFrame > 36)
    {
        return false;
    }
    const ArmSeen&  as = armSeen[s - armPoses.slots];
    const entity_t* e  = &cl_entities[ent];
    shoulder           = toWorld(e, as.shoulder[side]);
    elbow              = toWorld(e, as.elbow[side]);
    hand               = toWorld(e, as.hand[side]);
    return true;
}

bool drawnHandTurn(int ent, int side, glm::quat& rot)
{
    const ArmPose* s = armPoseOf(ent, false);
    if (!s || side < 0 || side > 1 || ent <= 0 || ent >= cl.num_entities || s->seenFrame < 0 ||
        host_framecount - s->seenFrame > 36)
    {
        return false;
    }
    rot = armSeen[s - armPoses.slots].handRot[side];
    return true;
}

bool armedWith(int ent, const qmodel_t*& main, const qmodel_t*& off)
{
    const ArmPose* s = armPoseOf(ent, false);
    if (!s || s->cur.t < cl.mtime[0] - armPoseStale || s->cur.t > cl.mtime[0])
    {
        return false;
    }
    const auto model = [](int prop) { return prop > 0 && prop < cl.num_entities ? cl_entities[prop].model : nullptr; };
    main             = model(s->cur.prop);
    off              = (s->cur.flags & apLeftWeapon) ? model(s->cur.propL) : nullptr;
    return main || off;
}

bool poseStretch(int ent, float& by)
{
    const ArmPose* s = armPoseOf(ent, false);
    if (!s || ent <= 0 || ent >= cl.num_entities)
    {
        return false;
    }
    by = s->cur.stretch;
    return true;
}

bool drawnHeadImpl(int ent, glm::vec3& head)
{
    const ArmPose* s = armPoseOf(ent, false);
    glm::vec3      m{0.f};
    if (!s || ent <= 0 || ent >= cl.num_entities || s->seenFrame < 0 || host_framecount - s->seenFrame > 36 ||
        !agarms::drawnHead(ent, m))
    {
        return false;
    }
    head = toWorld(&cl_entities[ent], m);
    return true;
}

void parseArmPose()
{
    ArmPoseMsg m;
    const int  wire      = MSG_ReadShort();
    const int  ent       = wire < 0 ? -wire : wire;
    m.prop               = MSG_ReadShort();
    const bool more      = m.prop < 0; // (a byte of what ends the message, then that)
    m.prop               = more ? ~m.prop : m.prop;
    m.flags              = MSG_ReadByte();
    m.wr                 = static_cast<float>(MSG_ReadByte()) / 255.f;
    const auto readFrame = [wire](glm::vec3& fw, glm::vec3& up)
    {
        if (wire < 0)
        {
            const glm::mat3 axes = glm::mat3_cast(netquat::unpack(static_cast<za::U32>(MSG_ReadLong())));
            fw                   = axes[0];
            up                   = axes[2];
            return;
        }
        // Single player.
        for (glm::vec3* v : {&fw, &up})
        {
            for (int i = 0; i < 3; ++i)
            {
                (*v)[i] = static_cast<float>(MSG_ReadShort()) / 32000.f;
            }
            *v = glm::length(*v) > 1e-4f ? glm::normalize(*v) : glm::vec3{1.f, 0.f, 0.f};
        }
    };
    // (meleesmooth: the hands' places in sixty-fourths of a unit: a coordinate's eighths were a step the hand took
    // every frame, 0.09 units of change of step at 72 Hz)
    const auto readFine = [](glm::vec3& v)
    {
        for (int i = 0; i < 3; i++)
        {
            v[i] = static_cast<float>(MSG_ReadShort()) / 64.f;
        }
    };
    readFine(m.v);
    readFrame(m.fwB, m.upB);
    readFrame(m.fwG, m.upG);
    m.wo = static_cast<float>(MSG_ReadByte()) / 255.f;
    m.wl = static_cast<float>(MSG_ReadByte()) / 255.f;
    readFine(m.vl);
    if (m.flags & apLeftWeapon)
    {
        m.propL = MSG_ReadShort();
        readFrame(m.fwL, m.upL);
    }
    if (m.flags & apBody)
    {
        for (int i = 0; i < 3; i++)
        {
            m.torso[i] = static_cast<float>(MSG_ReadShort()) / 100.f;
        }
        for (glm::vec3* v : {&m.elbowR, &m.elbowL})
        {
            for (int i = 0; i < 3; i++)
            {
                (*v)[i] = static_cast<float>(MSG_ReadShort()) / 32000.f;
            }
        }
        for (int i = 0; i < 3; i++)
        {
            m.waist[i] = MSG_ReadCoord(cl.protocolflags);
        }
        if (m.flags & apFixed)
        {
            const int k = MSG_ReadByte(); // (a take's weight x 127, its left hand's reach 128)
            m.take      = static_cast<float>(k & 127) / 127.f;
            m.takeSide  = (k & 128) ? 1 : 0;
        }
    }
    if ((m.flags & (apLeftFree | apTwo)) == (apLeftFree | apTwo))
    {
        // The pose keys' off hand (QC VR_AGP_Pose's off-hand block: never both flags otherwise): its own flags, then
        // the grip's change on the weapon and the free hand's (places x 100, turns x 10)
        const int b           = MSG_ReadByte();
        m.flags               = (m.flags & ~(apLeftFree | apTwo)) | ((b & 1) ? apLeftFree : 0) | ((b & 2) ? apTwo : 0);
        m.offKeyed            = (b & (4 | 8)) != 0; // (16 alone: the IK stretch only)
        m.keyGun              = (b & 32) != 0;      // (its key's On the Gun: no flag of its own follows)
        m.shield              = (b & 64) != 0; // (the dazzle shield up: nothing follows; archive/ROUND26.md "dazzle5")
        const auto readShorts = [](glm::vec3& v, float per)
        {
            for (int i = 0; i < 3; i++)
            {
                v[i] = static_cast<float>(MSG_ReadShort()) / per;
            }
        };
        if (b & 4)
        {
            readShorts(m.gripPos, 100.f);
            readShorts(m.gripTurn, 10.f);
        }
        if (b & 8)
        {
            readShorts(m.freePos, 100.f);
            readShorts(m.freeTurn, 10.f);
        }
        if (b & 16)
        {
            m.stretch = 1.f + static_cast<float>(MSG_ReadByte()) / 500.f; // (its kind and class's IK stretch)
        }
        if (b & 128)
        {
            m.gripNth = static_cast<unsigned char>(
                MSG_ReadByte()); // (riggrip: its off hand's two-handed hotspot, not the first)
        }
    }
    const int ends = more ? MSG_ReadByte() : 0;
    m.look         = (ends & protocol::armPoseLook) != 0;
    if (m.look)
    {
        m.lookYaw   = static_cast<float>(MSG_ReadChar());
        m.lookPitch = static_cast<float>(MSG_ReadChar());
    }
    if (ends & protocol::armPoseStance)
    {
        agstance::Stance& q = m.stance;
        q.crouch            = static_cast<float>(MSG_ReadByte()) / 255.f;
        q.lunge             = static_cast<float>(MSG_ReadByte()) / 255.f;
        q.tuck              = static_cast<float>(MSG_ReadByte()) / 255.f;
        q.lean              = static_cast<float>(MSG_ReadChar()) / 127.f;
        q.pitch             = static_cast<float>(MSG_ReadChar()) * 0.75f;
    }
    if (ends & protocol::armPoseRoll)
    {
        m.stance.roll    = static_cast<float>(MSG_ReadByte()) / 255.f;
        m.stance.rollYaw = static_cast<float>(MSG_ReadChar()) * (180.f / 127.f);
    }
    // Unscoped poses (vr_net_cullposes 0 or the QC fallback) share the event span. Consume
    // their bytes on a late datagram but never let them replace a newer pose.
    if (msg_badread || cl_stalemessage || ent <= 0 || ent >= cl_max_edicts)
    {
        return;
    }
    m.t        = cl.mtime[0];
    ArmPose* s = armPoseOf(ent, true);
    if (!s)
    {
        return;
    }
    if (m.t > s->cur.t)
    {
        s->prev = s->cur;
    }
    s->cur = m;
}

// The Rig Studio's subject drawn on the authored rig (Range of Motion; rig2::sourceModel its .mdl, `src`): no
// arms to solve (the rig's pose is the studio's), its held weapons on that rig's hands (rigstudio::authoredWeapon),
// each at its grip offset as relinkSkinned holds it (its kind's global one, the weapon's own on top).
void relinkAuthored(const ArmPose& s, const entity_t* e, const qmodel_t* src)
{
    const ArmedRig* a = armedRigOf(src);
    if (!a)
    {
        return;
    }
    for (int side = 0; side < 2; side++)
    {
        const int num = side == 0 ? s.prop : ((s.flags & apLeftWeapon) ? s.propL : 0);
        if (!heldProp(num))
        {
            continue;
        }
        const rigpose::Rigid offset = gripRigidOf(a,
                                                  weapons::slotForModel(cl_entities[num].model),
                                                  side == 0 ? aggrip::Main : aggrip::Off);
        rigpose::Rigid       w;
        if (rigstudio::authoredWeapon(s.ent, side, num, offset, w) && placeable(w))
        {
            placeProp(cl_entities[num], e, w, nullptr);
        }
    }
}

// the arms' jobs: each armed humanoid's skinning held over its arms' solve (relinkArms), how many this frame.
constexpr int maxSkinWorks = 64;
SkinWork      skinWorks[maxSkinWorks];
int           skinWorkN = 0;

// vr_agarms_seat_test [frames] [shot] [solo] (armedarms; splitscreen, flat; Misc/quakevr/agarms_seat_test.sh): the
// armed humanoids' arms posed once a frame for both seats (seat-shared arm poses). Once in a local coop game it joins
// seat 2 (seat_join 1), waits for it and some armed humanoids drawn in both seats with their weapons (a give-up: FAIL
// timed out), lets them settle, then for `frames` frames (default 120), after the last seat's relink, compares each
// one's weapons as the two seats place them (place and turn), counts the poses shared and those posed again; prints the
// drawn arms' and weapons' hash, the relinks' time a frame, and "agarms_seat_test: N passed, M failed". `shot`: a
// screenshot at the end (a pixdiff); `solo`: seat 1 alone (no join: its time, nothing shared).
struct SeatApart
{
    int   n{0};
    float place{0.f}, turn{0.f};
};
struct SeatTest
{
    bool               on{false}, joined{false}, shot{false};
    int                waited{0}, settled{0}, measured{0}, frames{120};
    int                both{0};  // weapons seen drawn in both seats (summed over the frames)
    SeatApart          apart[2]; // ... those shared, those posed by each seat
    ArmShareCount      start;    // (the counts when the measure began)
    unsigned long long hash{14695981039346656037ull};
    bool               solo{false};  // (`solo`: seat 1 alone, its time only)
    double             seconds{0.0}; // the relinks' time over the measure (every seat's)
};
SeatTest      seatTest;                // seat-shared: a test's state
constexpr int seatTestGiveUp   = 3000; // frames: seat 2 and the armed humanoids never seen
constexpr int seatTestSettle   = 30;   // frames drawn in both before the measure
constexpr int seatTestMinArmed = 4;    // armed humanoids drawn in both seats with a weapon

void seatTestHash(unsigned long long& h, const void* p, int n)
{
    const auto* b = static_cast<const unsigned char*>(p);
    for (int i = 0; i < n; i++)
    {
        h = (h ^ b[i]) * 1099511628211ull;
    }
}

// The armed humanoids' weapons drawn in seat 0 (`a`) and in the current seat (`b`) now: how many; in `apart` (shared
// this frame, posed by each seat) how many and the most they differ (units, degrees); `hash` (non-null) takes their
// drawn arms and seat 0's weapons.
int seatTestCompare(const clientseat_t& a, const clientseat_t& b, SeatApart* apart, unsigned long long* hash)
{
    int n = 0;
    for (const ArmPose& s : armPoses.slots)
    {
        const int num = s.ent;
        if (num <= 0 || num >= a.cstate.num_entities || num >= b.cstate.num_entities || !heldProp(s.prop) ||
            s.prop >= b.cstate.num_entities)
        {
            continue;
        }
        const entity_t& ea = a.entities[num];
        const entity_t& eb = b.entities[num];
        // (seat 0's drawn on the authored rig by now, VR_Rig2Swap: its model "#rig2" until drawn; the current seat's
        // not yet)
        if (!ea.model || !eb.model || ea.msgtime != a.cstate.mtime[0] || eb.msgtime != b.cstate.mtime[0] ||
            !armedRigOf(eb.model) || ragdoll::sourceModel(&eb))
        {
            continue;
        }
        const entity_t& pa = a.entities[s.prop];
        const entity_t& pb = b.entities[s.prop];
        // (shared this frame, or posed by each seat: the seats' inputs not alike, or the setting off)
        SeatApart& ap = apart[armShared[&s - armPoses.slots].sharedFrame == host_framecount ? 0 : 1];
        for (int i = 0; i < 3; i++)
        {
            ap.place = za::max(ap.place, za::abs(pa.origin[i] - pb.origin[i]));
            ap.turn  = za::max(ap.turn, za::abs(za::remainder(pa.angles[i] - pb.angles[i], 360.f)));
        }
        ap.n++;
        if (hash && eb.model->type == mod_alias)
        {
            // (its drawn arms are kept by its number, the seats' alike: read through `b`, the current seat's table)
            glm::vec4 rows[agarms::blockRows];
            if (agarms::rows(&eb, static_cast<const aliashdr_t*>(Mod_Extradata(eb.model)), rows))
            {
                seatTestHash(*hash, rows, static_cast<int>(sizeof(rows)));
            }
            seatTestHash(*hash, &num, static_cast<int>(sizeof(num)));
            seatTestHash(*hash, pa.origin, static_cast<int>(sizeof(vec3_t)));
            seatTestHash(*hash, pa.angles, static_cast<int>(sizeof(vec3_t)));
        }
        n++;
    }
    return n;
}

void seatTestTick(int seatIndex)
{
    SeatTest& st   = seatTest;
    int       last = 0; // (the last seat in play: its relink ends the frame's)
    for (int i = 1; i < seat::maxSeats; i++)
    {
        last = seat::plays(i) ? i : last;
    }
    if (!st.on || seatIndex != last)
    {
        return;
    }
    SeatApart seen[2];
    if (last == 0 && !st.joined && !st.solo && seat::netIfMade(0) &&
        seatTestCompare(*seat::netIfMade(0), *seat::netIfMade(0), seen, nullptr) >= seatTestMinArmed)
    {
        // (seat 2 in, by pad 1, once seat 1 draws the scene's armed humanoids: a local coop game is needed; not during
        // the scene's load, its map's signon)
        Cbuf_AddText("seat_join 1\n");
        st.joined = true;
    }
    testkit::Tally t;
    clientseat_t*  other = last > 0 || st.solo ? seat::netIfMade(last) : nullptr;
    SeatApart      apart[2];
    const int      n = other ? seatTestCompare(*seat::netIfMade(0), *other, apart, nullptr) : 0;
    if (st.settled < seatTestSettle)
    {
        st.settled = n >= seatTestMinArmed ? st.settled + 1 : 0;
        if (++st.waited > seatTestGiveUp)
        {
            int slots = 0;
            for (const ArmPose& s : armPoses.slots)
            {
                slots += s.ent > 0 ? 1 : 0;
            }
            t.check(false,
                    "agarms_seat_test",
                    va("timed out: %d armed humanoids drawn in both seats (want %d; seat %d last, %d arm poses, noted "
                       "%d, shared %d, posed again %d)",
                       n,
                       seatTestMinArmed,
                       last + 1,
                       slots,
                       armShareCount.noted,
                       armShareCount.shared,
                       armShareCount.unlike));
            t.verdict("agarms_seat_test");
            st.on = false;
        }
        if (st.settled == seatTestSettle)
        {
            st.start = armShareCount;
            Con_Printf("agarms_seat_test: %d armed humanoids drawn in both seats; measuring %d frames\n", n, st.frames);
        }
        return;
    }
    st.both += seatTestCompare(*seat::netIfMade(0), *other, st.apart, &st.hash);
    if (++st.measured < st.frames)
    {
        return;
    }
    const int        noted  = armShareCount.noted - st.start.noted;
    const int        shared = armShareCount.shared - st.start.shared;
    const int        unlike = armShareCount.unlike - st.start.unlike;
    const SeatApart& sa     = st.apart[0];
    const SeatApart& so     = st.apart[1];
    Con_Printf(
        "agarms_seat_test: %d frames: weapons drawn in both seats %d; poses noted %d, shared %d, posed again %d; "
        "the seats' weapons apart at most: shared (%d) %.4f units, %.4f degrees; posed by each seat (%d) %.4f "
        "units, %.4f degrees; drawn hash %016llx\n",
        st.measured,
        st.both,
        noted,
        shared,
        unlike,
        sa.n,
        sa.place,
        sa.turn,
        so.n,
        so.place,
        so.turn,
        st.hash);
    Con_Printf("agarms_seat_test: the armed arms' relink %.4f ms a frame (%s)\n",
               st.seconds * 1000.0 / st.measured,
               st.solo ? "one seat" : "both seats");
    t.check(st.both >= seatTestMinArmed * st.frames, "agarms_seat_test", va("weapons drawn in both seats %d", st.both));
    if (st.solo)
    {
        // (one seat: nothing to share)
        t.check(shared == 0 && unlike == 0, "agarms_seat_test", va("one seat: shared %d, posed again %d", shared, unlike));
    }
    else
    {
        // (the seats see nearly all alike: shared; some posed again where their drawn places differ, each seat's own
        // move lerp in a fight: 0.3-2.3% measured; the shared drawn exactly alike in both)
        t.check(sa.n > 0 && sa.n * 10 >= st.both * 9,
                "agarms_seat_test",
                va("shared %d of %d drawn in both seats (want 90%%)", sa.n, st.both));
        t.check(unlike * 10 <= shared + unlike,
                "agarms_seat_test",
                va("%d posed again of %d (the seats' inputs not alike; want 10%% at most)", unlike, shared + unlike));
        t.check(sa.place == 0.f && sa.turn == 0.f,
                "agarms_seat_test",
                va("the shared weapons apart %.4f units, %.4f degrees (want the same)", sa.place, sa.turn));
    }
    if (st.shot)
    {
        Cbuf_AddText("screenshot\n"); // (both tiles, for a pixdiff: run.sh -Out with -QuitOn on its "Wrote")
    }
    t.verdict("agarms_seat_test");
    st.on = false;
}

void seatTest_f()
{
    seatTest        = SeatTest{};
    seatTest.on     = true;
    seatTest.frames = Cmd_Argc() > 1 ? za::max(1, Q_atoi(Cmd_Argv(1))) : 120;
    for (int i = 2; i < Cmd_Argc(); i++)
    {
        seatTest.shot = seatTest.shot || !ZA_STRCMP(Cmd_Argv(i), "shot");
        seatTest.solo = seatTest.solo || !ZA_STRCMP(Cmd_Argv(i), "solo");
    }
    Con_Printf("agarms_seat_test: waiting for seat 2 and %d armed humanoids drawn in both seats\n", seatTestMinArmed);
}

#ifndef QVR_NO_TESTS
// vr_agarms_pool_check [frames]: for so many frames each armed humanoid's bones as the pool laid them made again here,
// alone, from the same state in the same instant, and compared byte for byte (its feet's record too).
struct PoolCheck
{
    int           frames{0};
    int           poses{0}, differ{0};
    bool          have[maxSkinWorks]{};
    unsigned char before[maxSkinWorks][agfeet::stateBytes]{};
};
PoolCheck poolCheck; // seat-shared: a debug check

void poolCheck_f()
{
    poolCheck.frames = Cmd_Argc() > 1 ? za::max(1, Q_atoi(Cmd_Argv(1))) : 72;
    poolCheck.poses = poolCheck.differ = 0;
}

void poolCheckBefore()
{
    for (int i = 0; i < skinWorkN; i++)
    {
        poolCheck.have[i] = skinWorks[i].drawn.a && agfeet::saveState(skinWorks[i].drawn.num, poolCheck.before[i]);
    }
}

void poolCheckAfter()
{
    for (int i = 0; i < skinWorkN; i++)
    {
        SkinWork&       w = skinWorks[i];
        agarms::Placed  placed;
        unsigned char   now[agfeet::stateBytes]{}, again[agfeet::stateBytes]{};
        rig2::ArmedPose p = w.drawn;
        if (!p.done || !poolCheck.have[i] || (w.ticket >= 0 && !agarms::batchPeek(w.ticket, placed)))
        {
            continue;
        }
        (void)agfeet::saveState(p.num, now);
        agfeet::loadState(p.num, poolCheck.before[i]);
        rig2::armedPose(p, *w.rig, w.posed, w.kicked ? w.kick : nullptr, w.ticket >= 0 ? placed : w.placed);
        (void)agfeet::saveState(p.num, again);
        const auto same = [](const auto& a, const auto& b) { return ZA_MEMCMP(&a, &b, sizeof(a)) == 0; };
        poolCheck.poses++;
        poolCheck.differ += same(p.F, w.drawn.F) && same(p.corr, w.drawn.corr) && same(p.own, w.drawn.own) &&
                                    p.stretches.n == w.drawn.stretches.n && ZA_MEMCMP(now, again, sizeof(now)) == 0
                                ? 0
                                : 1;
    }
    if (--poolCheck.frames == 0)
    {
        Con_Printf("vr_agarms_pool_check: %d poses laid on the pool made again alone, %d differ\n",
                   poolCheck.poses,
                   poolCheck.differ);
    }
}

#endif

// The queued arms' solves on the pool, each humanoid's bones laid on its authored rig right after its own.
void solveAndPose()
{
    int byTicket[maxSkinWorks];
    int others[maxSkinWorks];
    int otherN = 0;
    za::fill(byTicket, byTicket + maxSkinWorks, -1);
    for (int i = 0; i < skinWorkN; i++)
    {
        SkinWork& w = skinWorks[i];
        if (!relinkSkinnedDrawBegin(w))
        {
            continue;
        }
        if (w.ticket < 0)
        {
            others[otherN++] = i;
        }
        else if (w.ticket < maxSkinWorks)
        {
            byTicket[w.ticket] = i;
        }
    }
#ifndef QVR_NO_TESTS
    if (poolCheck.frames > 0)
    {
        poolCheckBefore();
    }
#endif
    agarms::batchRun(otherN,
                     [&](int ticket, const agarms::Placed* solved)
    {
        const int i = ticket < 0 ? others[-1 - ticket] : ticket < maxSkinWorks && solved ? byTicket[ticket] : -1;
        if (i >= 0)
        {
            SkinWork& w = skinWorks[i];
            rig2::armedPose(w.drawn, *w.rig, w.posed, w.kicked ? w.kick : nullptr, solved ? *solved : w.placed);
        }
    });
#ifndef QVR_NO_TESTS
    if (poolCheck.frames > 0)
    {
        poolCheckAfter();
    }
#endif
}

void relinkArms()
{
    if (!vr_agrunt_ik.value)
    {
        return;
    }
    const int  seatIndex = seat::current().index;
    GripTarget preferred;
    // In a mixed VR/desktop session the other seat can own the menu while this seat is still playing.
    GripTarget* target = seatIndex == VR_MenuSeat() && VR_MenuSeatMay() ? &preferred : nullptr;
    skinWorkN          = 0;
    const double t0    = seatTest.on ? Sys_DoubleTime() : 0.0; // (vr_agarms_seat_test's time)
    agarms::batchBegin();
    for (ArmPose& s : armPoses.slots)
    {
        if (s.ent <= 0 || s.ent >= cl.num_entities)
        {
            continue;
        }
        const entity_t* e = &cl_entities[s.ent];
        if (poselive::replaying(s.ent))
        {
            // (the Pose Studio's Live mode paused: its subject drawn from its tape)
            if (e->model && e->model->type == mod_alias && armedRigOf(e->model))
            {
                liveReplay(s, &cl_entities[s.ent], static_cast<const aliashdr_t*>(Mod_Extradata(e->model)));
            }
            continue;
        }
        if (liveHeld.on && liveHeld.ent == s.ent)
        {
            liveRelease(s, &cl_entities[s.ent]);
        }
        if (e->model && e->msgtime == cl.mtime[0] && ragdoll::sourceModel(e))
        {
            ragdollProps(s, e); // (its weapons on its ragdoll's hands; the server's own placing is for the game: QC VR_AG_RagProp)
            if (vr_agrunt_ragweapon_check.value >= 3.f)
            {
                Con_Printf("ragweapon %d: ragdoll branch\n", s.ent);
            }
            if (vr_agrunt_ragweapon_check.value != 0.f)
            {
                ragWeaponMeasure(s, e);
            }
            continue;
        }
        if (s.cur.t < cl.mtime[0] - armPoseStale)
        {
            continue;
        }
        // (the Rig Studio's subject posed on the authored rig: its "#rig2" swap is undone after each frame's drawing,
        // so here it has its .mdl again: studioPosedModel finds it by the studio's pose, not by the swap)
        if (const qmodel_t* src = e->model && e->msgtime == cl.mtime[0] ? rig2::studioPosedModel(e) : nullptr)
        {
            relinkAuthored(s, e, src); // (the Rig Studio's subject drawn on the authored rig)
            continue;
        }
        if (!e->model || e->model->type != mod_alias || e->msgtime != cl.mtime[0] || !armedRigOf(e->model) ||
            ragdoll::sourceModel(e))
        {
            continue; // (a ragdoll now, a stagger's, a tug's: the server keeps its weapon on its hand's limb, QC VR_AG_RagProp)
        }
        const auto* hdr   = static_cast<const aliashdr_t*>(Mod_Extradata(e->model));
        int         pose1 = 0, pose2 = 0;
        float       blend = 0.f;
        drawnPoses(e, hdr, pose1, pose2, blend);
        // (splitscreen: posed once a frame, by the first seat drawing it; its drawn arms are
        // kept by its number, the seats' alike: a later seat seeing it alike places its weapons from that pose)
        const unsigned long long sig = poseSig(s, e, pose1, pose2, blend);
        if (relinkShared(seatIndex, s, e, sig, target))
        {
            continue;
        }
        {
            QVR_TRACY_SCOPE(tracyPlace, "armed arms: place pose");
            if (!placeArmPose(e, hdr, pose1, pose2, blend, s))
            {
                continue;
            }
        }
        const bool rec = poselive::recording(s.ent); // (the Pose Studio's Live tape)
        if (rec)
        {
            liveRecord(s, e, pose1, pose2, blend);
        }
        QVR_TRACY_SCOPE(tracySkinned, "armed arms: skinned props");
        if (skinWorkN < maxSkinWorks)
        {
            // (the arms' jobs: the rest after the frame's solves, below, in this order; one whose arms are its last
            // solve's too, its bones laid on the pool with the others')
            SkinWork& w = skinWorks[skinWorkN];
            w.sig       = sig;
            w.share     = true;
            w.seat      = seatIndex;
            if (relinkSkinnedBegin(s, e, hdr, pose1, pose2, blend, w, true))
            {
                if (w.ticket >= 0 || (agarms::batching() && !rec))
                {
                    w.rec = rec;
                    skinWorkN++;
                    continue;
                }
                relinkSkinnedEnd(w, target); // (no jobs, or measured: finished now)
            }
        }
        else
        {
            relinkSkinned(s, e, hdr, pose1, pose2, blend, target);
        }
        if (rec)
        {
            poselive::recorded();
        }
    }
    solveAndPose();
    for (int i = 0; i < skinWorkN; i++)
    {
        QVR_TRACY_SCOPE(tracyCommit, "armed arms: skinned props (after the solves)");
        relinkSkinnedEnd(skinWorks[i], target);
        if (skinWorks[i].rec)
        {
            poselive::recorded();
        }
    }
    agarms::batchEnd();
    if (target)
        aggrip::frame(seatIndex, target->kind, target->slot, target->slotL);
    if (seatTest.on && seatTest.settled >= seatTestSettle)
    {
        seatTest.seconds += Sys_DoubleTime() - t0;
    }
    seatTestTick(seatIndex); // (vr_agarms_seat_test)
}
} // namespace qvr::hitreact

extern "C" void VR_RelinkArmedGrunts(void)
{
    qvr::hitreact::relinkArms();
}

namespace qvr::hitreact
{

void parseEvent()
{
    const int num = MSG_ReadShort();
    glm::vec3 at, dir;
    for (int i = 0; i < 3; i++)
    {
        at[i] = MSG_ReadCoord(cl.protocolflags);
    }
    for (int i = 0; i < 3; i++)
    {
        dir[i] = static_cast<float>(MSG_ReadChar()) / 127.f;
    }
    const int   part   = MSG_ReadByte() - 1;
    const int   amount = MSG_ReadByte();
    const float share  = static_cast<float>(MSG_ReadByte()) / 255.f;
    if (vr_hit_react.value == 0.f || num <= 0 || num >= cl.num_entities)
    {
        return;
    }
    // The share of its health the blow took: a grunt's shotgun blast near 1, a nail a third, a shambler's rocket a sixth
    const float size = za::clamp(1.4f * za::sqrt(share), 0.15f, 1.2f) * za::clamp(vr_hit_react_strength.value, 0.f, 3.f);
    // (the entities whose kicks are all over forgotten)
    const float over = life * timeScale();
    for (auto& [n, r] : reacts.entities)
    {
        int kept = 0;
        for (int i = 0; i < r.count; i++)
        {
            const Kick& old = r.kicks[i];
            if (cl.time - old.start < (old.part == guardPart ? old.hold + guardOut : over))
            {
                r.kicks[kept++] = r.kicks[i];
            }
        }
        r.count = kept;
    }
    erase_if(reacts.entities, [](const auto& kv) { return kv.second.count == 0; });
    Reaction& r = reacts.entities[num];
    // A guard (its hold in hundredths of a second): one guarding already holds on longer, towards the new blow.
    if (part == guardPart)
    {
        for (int i = 0; i < r.count; i++)
        {
            if (r.kicks[i].part == guardPart)
            {
                Kick& g = r.kicks[i];
                g.hold  = za::max(g.hold, static_cast<float>(cl.time - g.start) + static_cast<float>(amount) / 100.f);
                g.at    = at;
                return;
            }
        }
    }
    int slot = r.count < maxKicks ? r.count++ : 0;
    if (slot == 0 && r.count == maxKicks)
    {
        for (int i = 1; i < maxKicks; i++)
        {
            slot = r.kicks[i].start < r.kicks[slot].start ? i : slot;
        }
    }
    // NOLINTNEXTLINE(clang-analyzer-security.ArrayBound): count is 0..maxKicks
    Kick& k = r.kicks[slot];
    k       = Kick{};
    k.start = cl.time;
    k.at    = at;
    k.dir   = dir;
    k.part  = part;
    k.size  = size;
    k.hold  = part == guardPart ? static_cast<float>(amount) / 100.f : 0.f;
    if (vr_hit_react_debug.value >= 1.f)
    {
        Con_Printf("hitreact: ent %d part %d damage %d share %.2f size %.2f at (%.0f %.0f %.0f) dir (%.2f %.2f %.2f)\n",
                   num,
                   part,
                   amount,
                   share,
                   size,
                   at.x,
                   at.y,
                   at.z,
                   dir.x,
                   dir.y,
                   dir.z);
    }
}

bool boneKicksNow(const entity_t* e, const ragdoll::Rig& rig, const rigpose::Rigid* posed, rigpose::Rigid* out)
{
    if (vr_hit_react.value != 1.f)
    {
        return false;
    }
    Reaction* r = reactionOf(e);
    if (!r)
    {
        return false;
    }
    glm::vec3 total[ragdoll::maxBones];
    for (glm::vec3& t : total)
    {
        t = glm::vec3{0.f};
    }
    bool any = false;
    for (int i = 0; i < r->count; i++)
    {
        Kick& k = r->kicks[i];
        if (k.part == guardPart)
        {
            // (A guard: posed afresh each frame, its arms to its face as it is drawn now.)
            const float w = guardEnvelope(static_cast<float>(cl.time - k.start), k.hold);
            if (w > 0.f)
            {
                guardTurns(e, rig, posed, k, w, total);
                any = true;
            }
            continue;
        }
        if (!k.resolved)
        {
            k.resolved = true;
            k.model    = e->model;
            k.rigged   = true;
            resolveRig(k, e, rig, posed);
            if (vr_hit_react_debug.value >= 1.f)
            {
                Con_Printf("hitreact: ent %d struck on %s (part %d), %d bones turned\n",
                           client::entityNumber(e),
                           k.hitBone >= 0 ? rig.bones[k.hitBone].name : "-",
                           k.part,
                           __builtin_popcount(k.bones));
            }
        }
        if (k.model != e->model || !k.rigged)
        {
            continue;
        }
        const float env = envelope(static_cast<float>(cl.time - k.start));
        if (env == 0.f)
        {
            continue;
        }
        for (int b = 0; b < rig.numBones; b++)
        {
            if (k.bones & (1u << b))
            {
                total[b] += env * (posed[b].rot * k.turn[b]);
                any = true;
            }
        }
    }
    if (!any)
    {
        return false;
    }
    traceLine(e, *r, &rig, total, 0.f);
    // Each bone's turn about its joint as posed, carried by its parent's; a loose piece (the grunt's shotgun) goes with
    // the bone nearest it
    for (int b = 0; b < rig.numBones; b++)
    {
        const ragdoll::Bone& bone = rig.bones[b];
        out[b]                    = rigpose::Rigid{};
        if (bone.joint == ragdoll::Joint::Loose)
        {
            continue;
        }
        if (bone.parent >= 0 && bone.parent < b && rig.bones[bone.parent].joint != ragdoll::Joint::Loose)
        {
            out[b] = out[bone.parent];
        }
        if (glm::dot(total[b], total[b]) > 1e-12f)
        {
            const glm::vec3 j = rigpose::apply(posed[b], bone.pivot);
            rigpose::Rigid  turn;
            turn.rot = rigpose::fromVector(total[b]);
            turn.pos = j - turn.rot * j;
            out[b]   = composeRigid(out[b], turn);
        }
    }
    for (int b = 0; b < rig.numBones; b++)
    {
        if (rig.bones[b].joint != ragdoll::Joint::Loose)
        {
            continue;
        }
        const glm::vec3 p      = rigpose::apply(posed[b], rig.bones[b].pivot);
        const int       follow = nearestBone(rig, posed, p, -1);
        out[b]                 = follow >= 0 ? out[follow] : rigpose::Rigid{};
    }
    return true;
}

void tiltModelNow(const entity_t* e, float matrix[16])
{
    Reaction* r = reactionOf(e);
    if (!r || (vr_hit_react.value == 1.f && animsmooth::rigged(e)))
    {
        return;
    }
    glm::vec3 total{0.f};
    for (int i = 0; i < r->count; i++)
    {
        Kick& k = r->kicks[i];
        if (k.part == guardPart)
        {
            continue; // (a guard needs arms: rigged models only)
        }
        if (!k.resolved)
        {
            k.resolved = true;
            k.model    = e->model;
            k.rigged   = false;
            resolveTilt(k, e);
        }
        if (k.model != e->model || k.rigged)
        {
            continue;
        }
        total += envelope(static_cast<float>(cl.time - k.start)) * k.tilt;
    }
    const float angle = za::sqrt(glm::dot(total, total));
    if (angle < 1e-6f)
    {
        return;
    }
    traceLine(e, *r, nullptr, nullptr, angle * (180.f / 3.14159265f));
    const glm::vec3 feet{0.f, 0.f, e->model->mins[2]};
    const glm::mat4 turn = glm::mat4_cast(rigpose::fromVector(total));
    glm::mat4       m    = glm::make_mat4(matrix);
    m                    = m * glm::translate(glm::mat4{1.f}, feet) * turn * glm::translate(glm::mat4{1.f}, -feet);
    ZA_MEMCPY(matrix, glm::value_ptr(m), sizeof(float) * 16);
}

bool boneKicks(const entity_t* e, const ragdoll::Rig& rig, const rigpose::Rigid* posed, rigpose::Rigid* out)
{
    const long long t0 = za::Clock::nowNanoseconds();
    const bool      on = boneKicksNow(e, rig, posed, out);
    countCost(za::Clock::nowNanoseconds() - t0);
    return on;
}

bool reacting(const entity_t* e)
{
    return reactionOf(e) != nullptr;
}

bool armsWanted(const entity_t* e)
{
    const bool want = vr_agrunt_ik.value != 0.f && e && e->model && e->model->type == mod_alias &&
                      client::entityNumber(e) > 0 && armedRigOf(e->model) != nullptr;
    if (!want && vr_agrunt_ik_debug.value >= 2.f && e && e->model && ZA_STRSTR(e->model->name, "vrgrunt"))
    {
        Con_Printf("agik ent %d: not wanted (%s)\n", client::entityNumber(e), e->model->name);
    }
    return want;
}

bool armsWantedAs(const entity_t* e, const qmodel_t* model)
{
    return vr_agrunt_ik.value != 0.f && e && model && model->type == mod_alias && client::entityNumber(e) > 0 &&
           armedRigOf(model) != nullptr;
}

bool bonesWanted(const entity_t* e)
{
    return (vr_hit_react.value == 1.f && reacting(e)) || armsWanted(e) || headaim::wanted(e);
}

bool boneTurns(const entity_t* e, const ragdoll::Rig& rig, const rigpose::Rigid* posed, rigpose::Rigid* out)
{
    if (!armedRigOf(e->model))
    {
        if (!headaim::wanted(e))
        {
            return reacting(e) && boneKicks(e, rig, posed, out);
        }
        // (its head turned to its target as it fires (vr_headaim.cpp), under any kick)
        const bool kicked = vr_hit_react.value == 1.f && reacting(e) && boneKicks(e, rig, posed, out);
        for (int b = 0; b < rig.numBones && !kicked; b++)
        {
            out[b] = rigpose::Rigid{};
        }
        const bool aimed = headaim::turn(e, rig, posed, out);
        return kicked || aimed;
    }
    // vr_agarms: the arms are the skin's (its rows after these: kickInstance); the bones only kicked.
    const bool kicked = reacting(e) && boneKicks(e, rig, posed, out);
    if (!kicked)
    {
        for (int b = 0; b < rig.numBones; b++)
        {
            out[b] = rigpose::Rigid{};
        }
    }
    // (a take's kneel: the body carried by its pelvis, vr_aglegs; the upper body on it; a strike's body: bodyTurn; as
    // relinkSkinned solved the arms on them)
    rigpose::Rigid legs[ragdoll::maxBones], posedL[ragdoll::maxBones];
    const bool     legged = aglegs::carry(e, rig, posed, legs);
    for (int b = 0; b < rig.numBones; b++)
    {
        posedL[b] = legged ? composeRigid(legs[b], posed[b]) : posed[b];
    }
    rigpose::Rigid leanTurn; // (the strafe lean on the legs': aglegs::lean, as relinkSkinned laid it)
    bool           leaned = aglegs::leanNow(e, leanTurn);
    leanTurn              = leaned ? leanTurn : rigpose::Rigid{};
    // (its stance's sway on both, its chest's share on the hold below, its roll over all: as relinkSkinned laid them)
    const ArmPose* ap = armPoseNow(e);
    agstance::Body sizes;
    const bool     stanced = ap && agarms::active(e) && ap->stance.any() &&
                             aglegs::body(e, static_cast<const aliashdr_t*>(Mod_Extradata(e->model)), rig, 0, sizes);
    if (stanced)
    {
        leanTurn = composeRigid(agstance::swayOf(ap->stance, sizes), leanTurn);
        leaned   = true;
    }
    for (int b = 0; b < rig.numBones && leaned; b++)
    {
        posedL[b] = composeRigid(leanTurn, posedL[b]);
    }
    rigpose::Rigid upperCorr;
    bool           uppered = agarms::active(e) && agbody::upperNow(client::entityNumber(e), upperCorr);
    rigpose::Rigid lay[ragdoll::maxBones];
    for (int b = 0; b < rig.numBones; b++)
    {
        lay[b] = rigpose::Rigid{};
    }
    if (uppered)
    {
        layOnChest(rig, chestOf(rig), upperCorr, lay);
        layOnChest(rig, chestOf(rig), upperCorr, posedL);
    }
    if (const int chest = stanced ? chestOf(rig) : -1; chest >= 0)
    {
        const rigpose::Rigid bent = agstance::about(agstance::chestTurn(ap->stance),
                                                    rigpose::apply(posedL[chest], rig.bones[chest].pivot));
        layOnChest(rig, chest, bent, lay);
        layOnChest(rig, chest, bent, posedL);
        uppered = true;
    }
    rigpose::Rigid body[ragdoll::maxBones];
    bool           bodied = ap && agarms::active(e) && bodyTurn(rig, posedL, *ap, body);
    if (ap && agarms::active(e))
    {
        // (its head on its enemy, on the body as turned: headLook, as relinkSkinned)
        rigpose::Rigid look[ragdoll::maxBones];
        for (int b = 0; b < rig.numBones; b++)
        {
            posedL[b] = bodied ? composeRigid(body[b], posedL[b]) : posedL[b];
            body[b]   = bodied ? body[b] : rigpose::Rigid{};
        }
        if (headLook(rig, posedL, *ap, look))
        {
            for (int b = 0; b < rig.numBones; b++)
            {
                body[b] = composeRigid(look[b], body[b]);
            }
            bodied = true;
        }
    }
    for (int b = 0; b < rig.numBones && bodied; b++)
    {
        out[b] = composeRigid(out[b], body[b]);
    }
    // (each bone's drawn turn: the kick's, the strike's, the upper body's, the legs' on the frames)
    for (int b = 0; b < rig.numBones && uppered; b++)
    {
        out[b] = composeRigid(out[b], lay[b]);
    }
    for (int b = 0; b < rig.numBones && leaned; b++)
    {
        out[b] = composeRigid(out[b], leanTurn);
    }
    for (int b = 0; b < rig.numBones && legged; b++)
    {
        out[b] = composeRigid(out[b], legs[b]);
    }
    if (rigpose::Rigid over; stanced && ap->stance.roll > 0.f && aglegs::tumbleNow(e, over))
    {
        if (rig.head >= 0)
        {
            const float          nod  = agstance::rollShape(ap->stance.roll).nod;
            const rigpose::Rigid head = composeRigid(out[rig.head], posed[rig.head]);
            layOnChest(rig,
                       rig.head,
                       agstance::about(agstance::tip(nod, 0.f), rigpose::apply(head, rig.bones[rig.head].pivot)),
                       out);
        }
        for (int b = 0; b < rig.numBones; b++)
        {
            out[b] = composeRigid(over, out[b]);
        }
    }
    return kicked || bodied || legged || leaned || uppered || agarms::active(e);
}

void pauseCost(bool paused)
{
    costPaused = paused;
}

void tiltModel(const entity_t* e, float matrix[16])
{
    const long long t0 = za::Clock::nowNanoseconds();
    tiltModelNow(e, matrix);
    countCost(za::Clock::nowNanoseconds() - t0);
}

namespace
{

// vr_hit_react_info: the entities reacting now and their kicks; the drawing's cost since the last time.
void info_f()
{
    Con_Printf("hit reactions: cost %.4f ms a frame over %d frames (%d calls, %.2f us each)\n",
               cost.frames ? static_cast<double>(cost.ns) * 1e-6 / cost.frames : 0.0,
               cost.frames,
               cost.calls,
               cost.calls ? static_cast<double>(cost.ns) * 1e-3 / cost.calls : 0.0);
    cost = Cost{};
    Con_Printf("hit reactions: %d entities (vr_hit_react %g, strength %g, time %g)\n",
               static_cast<int>(reacts.entities.size()),
               vr_hit_react.value,
               vr_hit_react_strength.value,
               vr_hit_react_time.value);
    for (const auto& [num, r] : reacts.entities)
    {
        for (int i = 0; i < r.count; i++)
        {
            const Kick& k = r.kicks[i];
            Con_Printf("  ent %d: age %.2f s, part %d, size %.2f, %s, bones %x\n",
                       num,
                       cl.time - k.start,
                       k.part,
                       k.size,
                       !k.resolved ? "not drawn yet"
                       : k.rigged  ? "bones"
                                   : "tilt",
                       k.bones);
        }
    }
}

// vr_adgrip_test [check | next] (adrigfix; unsharead 2026-12-03; needs AD's knights armed and drawn, scene
// ad_knights_armed): the Rig Studio's Poses and Grips tabs drive AD's death guard and crossbow knight each alone. Two
// rounds, the death guard's kind (agpose::adKnight) then the crossbow knight's (agpose::adCrossbow): the first call
// (`next` for the second round) notes each armed knight's right hand in its weapon's frame and its right hand's target
// (the pose keys'), and moves that kind's global main grip adGripShift forward and its Carry, Aim and Run keys (every
// class) adGripKeyShift forward; `check`, a few drawn frames later, wants that kind's knights' hands moved along their
// weapons by about the grip's shift and their targets by the keys', the other AD knight's and the regular knight's not
// at all, and each solved with its own pose kind (death guard 4, crossbow knight 5, knight 2: their own rows), and
// puts the cvars back; the second round's `check` ends on "adgrip: N passed, M failed".
struct AdGripTest
{
    static constexpr int maxSeen = 8;
    int                  ent[maxSeen]{};
    int                  row[maxSeen]{};
    glm::vec3            rel[maxSeen]{};
    glm::vec3            target[maxSeen]{};
    int                  count{0};
    int                  kind{-1}; // the round's kind (-1: none started)
    za::String           grips, poses;
    testkit::Tally       t;
};
AdGripTest      adGrip; // seat-shared: a test's state
constexpr float adGripShift    = 3.f;
constexpr float adGripKeyShift = 4.f;

[[nodiscard]] glm::vec3 handInWeapon(const ArmSeen& as)
{
    return glm::inverse(as.weapon.rot) * (as.hand[0] - as.weapon.pos);
}

// A round of vr_adgrip_test: the armed knights in view noted, kind `kind`'s grip and keys moved.
void adGripStart(int kind)
{
    constexpr int knightRow = 2; // (the regular knight: his hand must not move)
    adGrip.count            = 0;
    adGrip.kind             = kind;
    for (const ArmPose& s : armPoses.slots)
    {
        const entity_t* b = s.ent > 0 && s.ent < cl.num_entities ? &cl_entities[s.ent] : nullptr;
        const ArmedRig* a = b ? armedRigOf(b->model) : nullptr;
        if (!a || s.seenFrame < 0 || host_framecount - s.seenFrame > 36 || s.prop <= 0 || adGrip.count >= AdGripTest::maxSeen)
        {
            continue;
        }
        const int row = static_cast<int>(a - armedRigs);
        if (row < agpose::numRowKinds && row != knightRow)
        {
            continue;
        }
        adGrip.ent[adGrip.count]    = s.ent;
        adGrip.row[adGrip.count]    = row;
        adGrip.rel[adGrip.count]    = handInWeapon(armSeen[&s - armPoses.slots]);
        adGrip.target[adGrip.count] = s.right;
        adGrip.count++;
    }
    adGrip.grips     = za::String{vr_agrunt_grips.string};
    adGrip.poses     = za::String{vr_agrunt_poses.string};
    aggrip::Offset o = aggrip::global(kind, aggrip::Main);
    o.pos.x += adGripShift;
    aggrip::set(kind, aggrip::allWeapons, aggrip::Main, o);
    for (const int klass : agpose::classOrder)
    {
        for (const int pose : {agpose::Carry, agpose::Aim, agpose::Run})
        {
            const int   c = agpose::code(kind, klass, pose, 0);
            agpose::Key k = agpose::value(c);
            k.v[agpose::RPos].x += adGripKeyShift;
            agpose::set(c, k);
        }
    }
    Con_Printf(
        "adgrip: %d armed knights noted (AD's and the knight); the %s kind's main grip moved %.0f forward, its "
        "keys %.0f\n",
        adGrip.count,
        agpose::kindTitle(kind),
        adGripShift,
        adGripKeyShift);
}

void adGripTest_f()
{
    const bool check = Cmd_Argc() > 1 && !ZA_STRCMP(Cmd_Argv(1), "check");
    if (Cmd_Argc() > 1 && !ZA_STRCMP(Cmd_Argv(1), "next") && adGrip.kind == -2)
    {
        adGripStart(agpose::adCrossbow);
        return;
    }
    if (!check)
    {
        adGrip = AdGripTest{};
        adGripStart(agpose::adKnight);
        return;
    }
    testkit::Tally& t         = adGrip.t;
    const auto      checkGrip = t.named("adgrip");
    if (!checkGrip(adGrip.kind >= 0, "started (vr_adgrip_test first)"))
    {
        t.verdict("adgrip");
        return;
    }
    int rows[3]{0, 0, 0};
    for (int i = 0; i < adGrip.count; i++)
    {
        const ArmPose* found = nullptr;
        for (const ArmPose& s : armPoses.slots)
        {
            found = s.ent == adGrip.ent[i] && host_framecount - s.seenFrame <= 36 ? &s : found;
        }
        const int   row   = adGrip.row[i];
        const float moved = found ? glm::length(handInWeapon(armSeen[found - armPoses.slots]) - adGrip.rel[i]) : -1.f;
        const float keyed = found ? glm::length(found->right - adGrip.target[i]) : -1.f;
        const bool  mine  = row == adGrip.kind; // (AD's rows 4 and 5 are their pose kinds' numbers)
        Con_Printf("adgrip: %s round, ent %d (row %d, kind %d): its hand moved %.2f along its weapon, its target %.2f\n",
                   agpose::kindTitle(adGrip.kind),
                   adGrip.ent[i],
                   row,
                   found ? found->seenKind : -1,
                   moved,
                   keyed);
        checkGrip(found && found->seenKind == row,
                  va("ent %d row %d: solved with pose kind %d (want its own, %d)",
                     adGrip.ent[i],
                     row,
                     found ? found->seenKind : -1,
                     row));
        if (mine)
        {
            checkGrip(moved > adGripShift * 0.5f && moved < adGripShift * 1.5f,
                      va("ent %d row %d: the hand moved %.2f in its weapon's frame (its grip %.0f)",
                         adGrip.ent[i],
                         row,
                         moved,
                         adGripShift));
            checkGrip(keyed > adGripKeyShift * 0.4f,
                      va("ent %d row %d: its hand's target moved %.2f (its keys %.0f)", adGrip.ent[i], row, keyed, adGripKeyShift));
        }
        else
        {
            // (the other AD knight and the regular knight: their own kinds, untouched)
            checkGrip(moved >= 0.f && moved < 0.25f,
                      va("ent %d row %d: the hand moved %.2f in its weapon's frame (want none)", adGrip.ent[i], row, moved));
            checkGrip(keyed >= 0.f && keyed < 0.25f,
                      va("ent %d row %d: its hand's target moved %.2f (want none)", adGrip.ent[i], row, keyed));
        }
        rows[row == 4 ? 0 : row == 5 ? 1 : 2]++;
    }
    checkGrip(rows[0] > 0 && rows[1] > 0 && rows[2] > 0,
              va("death guards %d, crossbow knights %d, knights %d seen", rows[0], rows[1], rows[2]));
    Cvar_Set("vr_agrunt_grips", adGrip.grips.cStr());
    Cvar_Set("vr_agrunt_poses", adGrip.poses.cStr());
    checkGrip(!ZA_STRCMP(vr_agrunt_grips.string, adGrip.grips.cStr()) &&
                  !ZA_STRCMP(vr_agrunt_poses.string, adGrip.poses.cStr()),
              "the grips and keys put back");
    if (adGrip.kind == agpose::adKnight)
    {
        adGrip.kind = -2; // (the second round: `next` once the put-back is drawn, then `check` again)
        Con_Printf("adgrip: the death guard's round checked; vr_adgrip_test next starts the crossbow knight's\n");
        return;
    }
    t.verdict("adgrip");
    adGrip = AdGripTest{};
}

// vr_adrigs_test [check] (adrigs, 2026-11-29; needs AD and scene adrigs_twohand: every armed kind with each two-handed
// gun; Misc/quakevr/adrigs_test.sh). The first call: (1) AD's death guard and crossbow knight holding the same gun hold
// it the same way (each hand's turn in the weapon's frame within adRigsTurnTol, the off hand's less its kind's own
// Second Grip global turn: one frame per hand,
// ArmedRig::handFrom); their elbows printed (open: adrigs2); (2) every off hand asked for a gun's second grip holds it
// (seenHeld2, its grip at the grip's point); the knight's are printed, not counted (open: his wrist past the limit);
// (3) both AD knight kinds' Second Grip globals moved adRigsShift forward. `check`, a few drawn frames later: each AD
// knight's off hand moved that much along its gun; the grips put back; "adrigs: N passed, M failed".
struct AdRigsTest
{
    static constexpr int maxSeen = 16;
    int                  ent[maxSeen]{};
    glm::vec3            rel[maxSeen]{};
    int                  count{0};
    char                 saved[1024]{};
    bool                 started{false};
    testkit::Tally       t;
};
AdRigsTest      adRigs; // seat-shared: a test's state
constexpr float adRigsShift   = 2.f;
constexpr float adRigsTurnTol = 6.f; // degrees
constexpr float adRigsBendTol = 8.f; // degrees: the elbows apart on one key (adrigs2)
constexpr float adRigsGripTol = 5.f; // units: the off hand's grip point from the second grip's (it may slide along the gun)

[[nodiscard]] bool adRigsSeen(const ArmPose& s)
{
    return s.ent > 0 && s.ent < cl.num_entities && s.seenFrame >= 0 && host_framecount - s.seenFrame <= 36 &&
           s.prop > 0 && s.prop < cl.num_entities && cl_entities[s.prop].model && armedRigOf(cl_entities[s.ent].model);
}

[[nodiscard]] float adRigsElbow(const ArmSeen& as, int h)
{
    const glm::vec3 a = as.shoulder[h] - as.elbow[h], b = as.hand[h] - as.elbow[h];
    return glm::degrees(za::acos(za::clamp(glm::dot(a, b) / za::max(glm::length(a) * glm::length(b), 1e-4f), -1.f, 1.f)));
}

[[nodiscard]] float adRigsTurnGap(const glm::quat& a, const glm::quat& b)
{
    return glm::degrees(2.f * za::acos(za::min(1.f, za::abs(glm::dot(glm::normalize(a), glm::normalize(b))))));
}

void adRigsTest_f()
{
    const bool check = Cmd_Argc() > 1 && !ZA_STRCMP(Cmd_Argv(1), "check");
    if (!check)
    {
        adRigs                = AdRigsTest{};
        testkit::Tally& t     = adRigs.t;
        int             asked = 0, pairs = 0;
        bool            checkedLegs[sizeof(armedRigs) / sizeof(*armedRigs)]{};
        for (const ArmPose& s : armPoses.slots)
        {
            if (!adRigsSeen(s))
            {
                continue;
            }
            const auto* actor = cl_entities[s.ent].model;
            const int   row   = static_cast<int>(armedRigOf(actor) - armedRigs);
            if (!checkedLegs[row])
            {
                checkedLegs[row] = true;
                t.check(aglegs::hasSkin(actor), "adrigs", va("%s has a leg skin", actor->name));
            }
            const ArmSeen& as  = armSeen[&s - armPoses.slots];
            qmodel_t*      gun = cl_entities[s.prop].model;
            glm::vec3      second{0.f};
            int            type = 0;
            if (s.seenLeft == 1 && view::secondGrip(gun, second, type) && type == 1)
            {
                // (2) the off hand on the second grip
                const glm::vec3 at   = rigpose::apply(as.weapon, second);
                const float     off  = glm::distance(as.hand[1], at);
                const bool      on   = s.seenHeld2 && off <= adRigsGripTol;
                const char*     line = va("ent %d (row %d) %s: off hand %s, %.1f from the second grip",
                                          s.ent,
                                          row,
                                          gun->name,
                                          s.seenHeld2 ? "on the grip" : "off the grip",
                                          off);
                if (row == 2)
                {
                    Con_Printf("adrigs: (open, not counted) %s\n", line);
                }
                else
                {
                    t.check(on, "adrigs", line);
                    asked++;
                }
                if (on && row >= 4 && adRigs.count < AdRigsTest::maxSeen)
                {
                    adRigs.ent[adRigs.count] = s.ent;
                    adRigs.rel[adRigs.count] = glm::inverse(as.weapon.rot) * (as.hand[1] - as.weapon.pos);
                    adRigs.count++;
                }
            }
            if (row != 4)
            {
                continue;
            }
            // (1) the crossbow knight holding the same gun as this death guard
            for (const ArmPose& o : armPoses.slots)
            {
                if (!adRigsSeen(o) || armedRigOf(cl_entities[o.ent].model) != &armedRigs[5] ||
                    cl_entities[o.prop].model != gun)
                {
                    continue;
                }
                const ArmSeen& bs = armSeen[&o - armPoses.slots];
                pairs++;
                for (int h = 0; h < 2; h++)
                {
                    if (h == 1 && !(s.seenHeld2 && o.seenHeld2))
                    {
                        continue;
                    }
                    // (the off hand's turn on its second grip less each kind's own Second Grip global: his crossbow
                    // knight's ships its own turn, -40.2 roll, xbowneutral 2026-12-03 "Yes, keep it")
                    const glm::quat offA = h ? aggrip::toRigid(aggrip::global(agpose::adKnight, aggrip::Second)).rot
                                             : glm::quat{1.f, 0.f, 0.f, 0.f};
                    const glm::quat offB = h ? aggrip::toRigid(aggrip::global(agpose::adCrossbow, aggrip::Second)).rot
                                             : glm::quat{1.f, 0.f, 0.f, 0.f};
                    const float turn = adRigsTurnGap(glm::inverse(as.weapon.rot) * as.handRot[h] * glm::inverse(offA),
                                                     glm::inverse(bs.weapon.rot) * bs.handRot[h] * glm::inverse(offB));
                    t.check(turn <= adRigsTurnTol,
                            "adrigs",
                            va("%s: the %s hand's turn on the gun, death guard vs crossbow knight %.1f deg",
                               gun->name,
                               h ? "off" : "main",
                               turn));
                    const float da = adRigsElbow(as, h), db = adRigsElbow(bs, h);
                    Con_Printf(
                        "adrigs: %s %s hand: turn on the gun apart %.1f deg; elbow death guard %.0f, crossbow knight %.0f "
                        "(retarget: wanted %.0f, from %.0f, moved %.1f)\n",
                        gun->name,
                        h ? "off" : "main",
                        turn,
                        da,
                        db,
                        bs.retargetWant[h],
                        bs.retargetFrom[h],
                        bs.retargetMoved);
                    // (the elbows: the crossbow knight's arms at its mesh's joints and its holds retargeted to the death
                    // guard's arms, adrigs2: one key bends both knights' elbows alike)
                    // (open, not counted: one key's elbows apart, death guard vs crossbow knight; adrigs2's retarget
                    // (vr_agarms_retarget, off) brings the right within 6-16 but the left to 22-43, ROUND26 adrigs2)
                    if (za::abs(da - db) > adRigsBendTol)
                    {
                        Con_Printf("adrigs: (open, not counted) %s: the %s elbows %.1f deg apart\n",
                                   gun->name,
                                   h ? "left" : "right",
                                   za::abs(da - db));
                    }
                }
            }
        }
        t.check(asked > 0, "adrigs", va("%d off hands asked for a second grip", asked));
        t.check(pairs > 0, "adrigs", va("%d death guard / crossbow knight pairs on one gun", pairs));
        q_strlcpy(adRigs.saved, vr_agrunt_grips.string, sizeof(adRigs.saved));
        for (const int adKind : {agpose::adKnight, agpose::adCrossbow}) // (each its own grips since unsharead)
        {
            aggrip::Offset o = aggrip::global(adKind, aggrip::Second);
            o.pos.x += adRigsShift;
            aggrip::set(adKind, aggrip::allWeapons, aggrip::Second, o);
        }
        adRigs.started = true;
        Con_Printf("adrigs: %d AD off hands on second grips noted; both AD knights' Second Grips moved %.0f forward\n",
                   adRigs.count,
                   adRigsShift);
        return;
    }
    testkit::Tally& t = adRigs.t;
    t.check(adRigs.started, "adrigs", "started (vr_adrigs_test first)");
    t.check(adRigs.count > 0, "adrigs", "an AD knight's off hand was on a second grip");
    for (int i = 0; i < adRigs.count; i++)
    {
        const ArmPose* found = nullptr;
        for (const ArmPose& s : armPoses.slots)
        {
            found = s.ent == adRigs.ent[i] && adRigsSeen(s) ? &s : found;
        }
        const ArmSeen*  as    = found ? &armSeen[found - armPoses.slots] : nullptr;
        const glm::vec3 now   = as ? glm::inverse(as->weapon.rot) * (as->hand[1] - as->weapon.pos) : glm::vec3{0.f};
        const float     moved = as ? glm::length(now - adRigs.rel[i]) : -1.f;
        t.check(found && found->seenHeld2 && moved > adRigsShift * 0.5f && moved < adRigsShift * 1.5f,
                "adrigs",
                va("ent %d: the Grips tab's Second Grip global moved its off hand %.2f on the gun (want %.0f)",
                   adRigs.ent[i],
                   moved,
                   adRigsShift));
    }
    Cvar_Set("vr_agrunt_grips", adRigs.saved);
    t.check(!ZA_STRCMP(vr_agrunt_grips.string, adRigs.saved), "adrigs", "the grips put back");
    t.verdict("adrigs");
    adRigs = AdRigsTest{};
}

constexpr float poleHandOff  = 3.5f; // units a hand's grip may be off a pole weapon's shaft (agpole: on it)
constexpr float holdGapReach = 12.f; // units: how far from its weapon's surface the report measures a hand

// vr_agholds_report (Debug > Armed Humanoids: Weapon Holds Report; archive/ROUND22.md, "Armed humanoids' weapon
// holds"): each armed humanoid whose arms were solved in the last half second: `aghold <ent> <gru|enf> <weapon model>
// s<slot>: <hands: 1, 2; 0 dual> off <grip (held) | grip-unreached | cup | point | weapon | free> [ask1 | ask2: the
// Weapon Holds asked] at <its second grip's point, the weapon's frame>`, then `agholds: <n> armed humanoids, <one>
// one-handed, <two> two-handed, <dual> dual`. A pole weapon's holder also `agpole <ent>: right hand <units> off its
// shaft (<share> along), left ...: both on the shaft | off the shaft` (spearfix). vr_agrunt_ik_debug 1: each arm as
// solved too, and how far each hand's grip point is from the weapon's surface.
void holdsReport_f()
{
    int n = 0, counts[3] = {0, 0, 0};
    for (const ArmPose& s : armPoses.slots)
    {
        if (s.ent <= 0 || s.ent >= cl.num_entities || s.seenFrame < 0 || host_framecount - s.seenFrame > 36)
        {
            continue;
        }
        const entity_t* p   = s.prop > 0 && s.prop < cl.num_entities ? &cl_entities[s.prop] : nullptr;
        const bool      two = (s.seenLeft == 1 && s.seenHeld2) || s.seenLeft == 2 ||
                              (s.seenLeft == 3 && (s.flags & apTwo) && twohand::poleWeapon(s.seenSlot));
        const int       c   = s.seenLeft == 4 ? 2 : two ? 1 : 0;
        counts[c]++;
        n++;
        // (short: the console wraps its lines)
        const char* left = s.seenLeft == 1   ? (s.seenHeld2 ? "grip" : "grip-unreached")
                           : s.seenLeft == 2 ? "cup"
                           // clang-format off
                           : s.seenLeft == 3                       ? "point"
                           : s.seenLeft == 4                       ? "weapon"
                                         // clang-format on
                                         : "free";
        const char* name = p && p->model ? p->model->name : "fists";
        const char* base = ZA_STRRCHR(name, '/');
        Con_Printf("aghold %d %s %s s%d: %d off %s%s at %.1f %.1f %.1f\n",
                   s.ent,
                   s.seenKind == 1 ? "enf" : "gru",
                   base ? base + 1 : name,
                   s.seenSlot,
                   c == 2 ? 0
                   : two  ? 2
                          : 1,
                   left,
                   (s.flags & apLeftFree) ? " ask1"
                   : (s.flags & apTwo)    ? " ask2"
                                          : "",
                   s.seenSecond.x,
                   s.seenSecond.y,
                   s.seenSecond.z);
        if (vr_agrunt_ik_debug.value >= 1.f)
        {
            // Each arm as solved, off its shoulder (model space): its hand and elbow; the body's model, frame, scale.
            const ArmSeen&  as = armSeen[&s - armPoses.slots];
            const entity_t* b  = &cl_entities[s.ent];
            for (int h = 0; h < 2; h++)
            {
                const glm::vec3 hd = as.hand[h] - as.shoulder[h], el = as.elbow[h] - as.shoulder[h];
                Con_Printf("agarm %d %s: hand %.1f %.1f %.1f elbow %.1f %.1f %.1f (%s f%d sc%d)\n",
                           s.ent,
                           h ? "left" : "right",
                           hd.x,
                           hd.y,
                           hd.z,
                           el.x,
                           el.y,
                           el.z,
                           b->model ? b->model->name : "-",
                           b->frame,
                           static_cast<int>(b->scale));
            }
        }
        glm::vec3 muzzle, butt, second;
        int       type = 0;
        if (p && twohand::poleWeapon(s.seenSlot) && view::weaponLocalGeometry(p->model, muzzle, butt, second, type))
        {
            // A pole weapon (the spear): each hand's grip off its shaft (the butt-to-tip line, model space) and where along it.
            const ArmSeen&  as = armSeen[&s - armPoses.slots];
            const glm::vec3 a = rigpose::apply(as.weapon, butt), b = rigpose::apply(as.weapon, muzzle);
            const glm::vec3 ab   = b - a;
            const float     len2 = za::max(glm::dot(ab, ab), 1e-4f);
            float           off[2], along[2];
            for (int h = 0; h < 2; h++)
            {
                along[h] = glm::dot(as.hand[h] - a, ab) / len2;
                off[h]   = glm::distance(as.hand[h], a + ab * za::clamp(along[h], 0.f, 1.f));
            }
            const bool on = off[0] <= poleHandOff && off[1] <= poleHandOff && za::abs(along[0] - along[1]) > 0.05f;
            Con_Printf("agpole %d: right hand %.1f off its shaft (%.2f along), left %.1f (%.2f along): %s\n",
                       s.ent,
                       off[0],
                       along[0],
                       off[1],
                       along[1],
                       on ? "both on the shaft" : "off the shaft");
        }
        if (vr_agrunt_ik_debug.value >= 1.f && p && view::weaponLocalGeometry(p->model, muzzle, butt, second, type))
        {
            entity_t at{};
            at.model            = p->model;
            at.scale            = ENTSCALE_DEFAULT;
            const glm::vec3 two = view::anchorPosition(at,
                                                       false,
                                                       1.f,
                                                       weapons::anchor(s.seenSlot, weapons::Key::TwoHHandAnchor),
                                                       glm::vec3{0.f});
            Con_Printf("aghold %d: muzzle %.1f %.1f %.1f butt %.1f %.1f %.1f second %.1f %.1f %.1f (%d) 2h %.1f %.1f %.1f\n",
                       s.ent,
                       muzzle.x,
                       muzzle.y,
                       muzzle.z,
                       butt.x,
                       butt.y,
                       butt.z,
                       second.x,
                       second.y,
                       second.z,
                       type,
                       two.x,
                       two.y,
                       two.z);
            // How far each hand's grip point is from the weapon's own surface (the weapon's frame; 0: on or in it).
            const ArmSeen&      as     = armSeen[&s - armPoses.slots];
            const glm::quat     back   = glm::inverse(as.weapon.rot);
            const grasp::Shape* shape  = grasp::shapeOf(at, -1);
            float               gap[2] = {holdGapReach, holdGapReach};
            for (int h = 0; h < 2 && shape; h++)
            {
                const glm::vec3 p = back * (as.hand[h] - as.weapon.pos);
                float           d = 0.f;
                glm::vec3       on, normal;
                if (grasp::signedDistance(*shape, grasp::shapeToWorld(at, false), p, holdGapReach, d, on, normal))
                {
                    gap[h] = za::max(d, 0.f);
                }
            }
            Con_Printf("aghold %d: off its surface: right hand %.2f units, left %.2f (%.0f: that or more)\n",
                       s.ent,
                       gap[0],
                       gap[1],
                       holdGapReach);
        }
    }
    Con_Printf("agholds: %d armed humanoids, %d one-handed, %d two-handed, %d dual\n", n, counts[0], counts[1], counts[2]);
}

// vr_agholds_pose (quothpose_test.sh): the arms of the armed humanoids holding one weapon model, as solved (each hand
// and elbow off its shoulder, model space: left hand, left elbow, right hand, right elbow), against a reference.
//   save <model>: the first one seen holding it is the reference
//   pin <model> <tol> <label> <12 numbers>: the reference within `tol` units of those (a case)
//   check <model> <tol> <label>: every one seen holding it within `tol` of the reference (a case; none seen fails)
//   done: the cases' verdict (agholdpose: P passed, F failed)
struct HoldPoseRef
{
    bool      set{false};
    glm::vec3 p[4]{};
};
HoldPoseRef    holdPoseRef;   // seat-shared: a test's probe
testkit::Tally holdPoseTally; // seat-shared: a test's tally

// The arm points of the armed humanoid in slot `s` (left hand, left elbow, right hand, right elbow) if it was seen
// lately holding a weapon whose model's name ends in `model`.
bool holdPosePoints(const ArmPose& s, const char* model, glm::vec3 out[4])
{
    if (s.ent <= 0 || s.ent >= cl.num_entities || s.seenFrame < 0 || host_framecount - s.seenFrame > 36 ||
        s.prop <= 0 || s.prop >= cl.num_entities)
    {
        return false;
    }
    const entity_t* p    = &cl_entities[s.prop];
    const char*     name = p->model ? p->model->name : "";
    const za::SizeT n = ZA_STRLEN(name), m = ZA_STRLEN(model);
    if (m == 0 || n < m || ZA_STRCMP(name + n - m, model) != 0)
    {
        return false;
    }
    const ArmSeen& as = armSeen[&s - armPoses.slots];
    out[0]            = as.hand[1] - as.shoulder[1];
    out[1]            = as.elbow[1] - as.shoulder[1];
    out[2]            = as.hand[0] - as.shoulder[0];
    out[3]            = as.elbow[0] - as.shoulder[0];
    return true;
}

[[nodiscard]] float holdPoseOff(const glm::vec3 a[4], const glm::vec3 b[4])
{
    float most = 0.f;
    for (int k = 0; k < 4; k++)
    {
        most = za::max(most, glm::distance(a[k], b[k]));
    }
    return most;
}

void holdPose_f()
{
    const char* what  = Cmd_Argc() > 1 ? Cmd_Argv(1) : "";
    const char* model = Cmd_Argc() > 2 ? Cmd_Argv(2) : "";
    const float tol   = Cmd_Argc() > 3 ? static_cast<float>(Q_atof(Cmd_Argv(3))) : 1.f;
    const char* label = Cmd_Argc() > 4 ? Cmd_Argv(4) : model;
    if (!q_strcasecmp(what, "done"))
    {
        holdPoseTally.verdict("agholdpose");
        holdPoseTally.reset();
        holdPoseRef = HoldPoseRef{};
        return;
    }
    if (!q_strcasecmp(what, "save"))
    {
        holdPoseRef = HoldPoseRef{};
        for (const ArmPose& s : armPoses.slots)
        {
            if (holdPosePoints(s, model, holdPoseRef.p))
            {
                holdPoseRef.set    = true;
                const glm::vec3* r = holdPoseRef.p;
                Con_Printf(
                    "agholdpose ref %s (entity %d): left hand %.1f %.1f %.1f elbow %.1f %.1f %.1f, right hand %.1f %.1f "
                    "%.1f elbow %.1f %.1f %.1f\n",
                    model,
                    s.ent,
                    r[0].x,
                    r[0].y,
                    r[0].z,
                    r[1].x,
                    r[1].y,
                    r[1].z,
                    r[2].x,
                    r[2].y,
                    r[2].z,
                    r[3].x,
                    r[3].y,
                    r[3].z);
                return;
            }
        }
        Con_Printf("agholdpose ref %s: none seen holding it\n", model);
        return;
    }
    if (!q_strcasecmp(what, "pin"))
    {
        glm::vec3 pin[4];
        for (int k = 0; k < 12; k++)
        {
            pin[k / 3][k % 3] = Cmd_Argc() > 5 + k ? static_cast<float>(Q_atof(Cmd_Argv(5 + k))) : 0.f;
        }
        const float off = holdPoseRef.set ? holdPoseOff(holdPoseRef.p, pin) : 1e9f;
        const bool  ok  = holdPoseTally.check(holdPoseRef.set && off <= tol);
        Con_Printf("agholdpose %s: the reference %.2f units off its pinned pose (most %.2f): %s\n",
                   label,
                   off,
                   tol,
                   ok ? "PASS" : "FAIL");
        return;
    }
    if (!q_strcasecmp(what, "check"))
    {
        int   seen = 0;
        float most = 0.f;
        for (const ArmPose& s : armPoses.slots)
        {
            glm::vec3 q[4];
            if (holdPosePoints(s, model, q))
            {
                const float off = holdPoseRef.set ? holdPoseOff(holdPoseRef.p, q) : 1e9f;
                Con_Printf(
                    "agholdpose %s: entity %d %.2f units off the reference (left hand %.1f %.1f %.1f elbow %.1f %.1f "
                    "%.1f)\n",
                    label,
                    s.ent,
                    off,
                    q[0].x,
                    q[0].y,
                    q[0].z,
                    q[1].x,
                    q[1].y,
                    q[1].z);
                most = za::max(most, off);
                seen++;
            }
        }
        const bool ok = holdPoseTally.check(holdPoseRef.set && seen > 0 && most <= tol);
        Con_Printf("agholdpose %s: %d holding %s, %.2f units off the reference at most (most %.2f): %s\n",
                   label,
                   seen,
                   model,
                   most,
                   tol,
                   ok ? "PASS" : "FAIL");
        return;
    }
    Con_Printf(
        "vr_agholds_pose save <model> | pin <model> <tol> <label> <12 numbers> | check <model> <tol> <label> | done\n");
}

// vr_agrunt_armpose_check (and vr_agrunt_ik_err's agslots line): the armed humanoids drawn now (sent this frame, not a
// ragdoll) and those posed (their arm pose placed this frame or the last), the slots live, the drawn ones' messages
// that found no slot since the last check (their arms left as the frames have them, the weapons placed without them:
// his notes of 2026-11-23) and the slots taken from undrawn ones. `label`: a test's case, passed with none found and
// some posed; "done": the cases' verdict.
testkit::Tally armPoseCheck;

void armPoseSlots(const char* label)
{
    int used = 0, drawn = 0, posed = 0;
    for (const ArmPose& s : armPoses.slots)
    {
        used += (s.ent > 0 && s.cur.t >= cl.mtime[0] - armPoseStale) ? 1 : 0;
    }
    for (int n = 1; n < cl.num_entities; n++)
    {
        const entity_t* e = &cl_entities[n];
        if (!e->model || e->model->type != mod_alias || e->msgtime != cl.mtime[0] || !armedRigOf(e->model) ||
            ragdoll::sourceModel(e))
        {
            continue;
        }
        drawn++;
        const ArmPose* s = armPoseOf(n, false);
        posed += (s && s->frame >= host_framecount - 1) ? 1 : 0;
    }
    const int noRoom = agarms::takeNoRoom();
    Con_Printf(
        "agslots: %d armed humanoids drawn, %d posed; %d of %d arm pose slots live, %d drawn ones' messages found "
        "none, %d slots taken from undrawn ones, %d arm solves without a place\n",
        drawn,
        posed,
        used,
        maxArmPoses,
        armPoses.dropped,
        armPoses.evicted,
        noRoom);
    if (label[0])
    {
        const bool ok = armPoseCheck.check(armPoses.dropped == 0 && noRoom == 0 && posed > 0, "armposecheck", label);
        Con_Printf("armposecheck %s: %s\n", label, ok ? "ok" : "failed");
    }
    armPoses.dropped = armPoses.evicted = 0;
}

void armPoseCheck_f()
{
    const char* a = Cmd_Argc() > 1 ? Cmd_Argv(1) : "";
    if (!q_strcasecmp(a, "done"))
    {
        armPoseCheck.verdict("armposecheck");
        armPoseCheck.reset();
        return;
    }
    armPoseSlots(a);
}

// vr_agrunt_ik_err: the arms' numbers since the last time (vr_agarms.cpp printErr: counted afresh after), how far the
// held weapons were drawn from their holders, and the ragdolls' weapons against their drawn hands.
void armErr_f()
{
    agarms::printErr();
    agarms::clearErr();
    Con_Printf("agprop: held weapons drawn at most %.1f units from their holders\n", ragErr.propFar);
    ragErr.propFar = 0.f;
    armPoseSlots("");
    if (ragErr.n > 0)
    {
        Con_Printf(
            "agrag: %d ragdoll frames: the server's weapon off its drawn hand's grip max %.2f mean %.2f units, turned "
            "%.0f deg (drawn on the hand instead)\n",
            ragErr.n,
            ragErr.offMax,
            ragErr.offSum / static_cast<float>(ragErr.n),
            ragErr.turnMax);
        ragErr = RagErr{};
    }
}

} // namespace
// vr_agrunt_ragweapon_err (vr_agrunt_ragweapon_check's numbers): `clear` forgets them; `<label>` prints them since the
// last (a case of vr_agrunt_test 88) and counts it passed (grip within `most` units and 12 degrees,
// hand and weapon within it of the torso's surface, some frames measured) or failed; `done` prints the cases' verdict.
namespace
{
struct RagWeaponTally
{
    int passed{0}, failed{0};
};
RagWeaponTally ragWeaponTally;

void ragWeaponErr_f()
{
    const char* what = Cmd_Argc() > 1 ? Cmd_Argv(1) : "";
    if (!ZA_STRCMP(what, "clear"))
    {
        ragWeaponErr = RagWeaponErr{};
        return;
    }
    if (!ZA_STRCMP(what, "done"))
    {
        qvr::testkit::verdict("ragweapon", ragWeaponTally.passed, ragWeaponTally.failed);
        ragWeaponTally = RagWeaponTally{};
        return;
    }
    reportRagWeapon(what, Cmd_Argc() > 2 ? static_cast<float>(atof(Cmd_Argv(2))) : 1.5f);
}
} // namespace

bool reportRagWeapon(const char* what, float most)
{
    const RagWeaponErr& r  = ragWeaponErr;
    const bool          ok = r.n > 0 && !r.unmeasured && r.gripMax <= most && r.turnMax <= 12.f && r.handIn <= most &&
                             r.weaponIn <= most;
    if (r.unmeasured)
    {
        Con_Printf("ragweapon %s: missing mesh or torso in %d frames\n", what, r.unmeasured);
    }
    Con_Printf(
        "ragweapon %s: %d frames, weapon grip off its hand max %.2f mean %.2f units, turned %.1f deg; in the torso: "
        "hand %.2f, weapon %.2f units: %s\n",
        what,
        r.n,
        r.gripMax,
        r.n ? r.gripSum / static_cast<float>(r.n) : 0.f,
        r.turnMax,
        r.handIn,
        r.weaponIn,
        ok ? "PASS" : "FAIL");
    (ok ? ragWeaponTally.passed : ragWeaponTally.failed)++;
    ragWeaponErr = RagWeaponErr{};
    return ok;
}

void registerCommands()
{
    Cmd_AddCommand("vr_agrunt_ragweapon_err", ragWeaponErr_f);
    Cmd_AddCommand("vr_hit_react_info", info_f);
    Cmd_AddCommand("vr_agrunt_ik_err", armErr_f);
    Cmd_AddCommand("vr_agrunt_armpose_check", armPoseCheck_f);
    Cmd_AddCommand("vr_agholds_report", holdsReport_f);
    Cmd_AddCommand("vr_agarms_handframes", handFrames_f);
    Cmd_AddCommand("vr_adrigs_test", adRigsTest_f);
    Cmd_AddCommand("vr_agholds_pose", holdPose_f);
    Cmd_AddCommand("vr_adgrip_test", adGripTest_f);
    Cmd_AddCommand("vr_agarms_seat_test", seatTest_f);
#ifndef QVR_NO_TESTS
    Cmd_AddCommand("vr_agarms_pool_check", poolCheck_f);
#endif
    aggrip::registerCommands();
    agoffgrip::registerCommands();
    agarms::registerCommands();
    agrigbase::registerCommands();
    aglegs::registerCommands();
    agfeet::registerCommands();
    playersteps::registerCommands();
}

} // namespace qvr::hitreact
