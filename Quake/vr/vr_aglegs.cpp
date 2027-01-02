// vr_aglegs.cpp -- armed humanoids' legs posed for a crouch (vr_aglegs.hpp; archive/ROUND22.md, "Armed humanoids' legs:
// the pickup's kneel").

#include "vr_client_metrics.hpp"
#include "q_types.h"
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/mat3x3.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/gtc/quaternion.hpp>
#include "common.h"
#include "cmd.h"
#include "console.h"
#include "render.h"
#include "client.h"
#include "modelgen.h"
#include "gl_model.h"
#include "glquake.h"
#include "host.h"
#include "Zancle/Base/SizeT.hpp"
#include "vr_ragdoll.hpp"
#include "vr_rigpose.hpp"
#include "vr_mdldequant.hpp"
#include "vr_aglegs.hpp"
#include "vr_client.hpp"
#include "vr_agpose.hpp"
#include "cvars/vr_cvars_agrunt.hpp"
#include "vr_tunables_api.hpp"
#include "tunables/vr_tunables_foeai.hpp"
#include "cvars/vr_cvars_misc_a.hpp"
#include "vr_geom.hpp"
#include "vr_client_scene.hpp"
#include "vr_leg_skin.hpp"
#include "vr_limb_math.hpp"

#include "Zancle/Base/Memcpy.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Acos.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Exp.hpp"
#include "Zancle/Math/Floor.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/Math/Sqrt.hpp"
#include "Zancle/Trait/IsTriviallyCopyable.hpp"


using namespace qvr;

namespace
{

using geom::pi;
constexpr float d2r         = pi / 180.f;
constexpr int   maxEnts     = rigpose::maxArmedPosed;
constexpr int   numLegBones = 6; // thigh, shin, foot; the right's then the left's

// The kneel at its lowest (the take's weight 1), for a right hand's reach (the left knee down; mirrored for a left's).
// Places are shares of its hips' height over its soles (rest): the same on any kind.
constexpr float pelvisDrop = 0.38f; // the pelvis lowered so far (not sitting on its heel); a short thigh's further, its knee on the floor
constexpr float pelvisForward = 0.1f;  // ... and moved forward
constexpr float pelvisPitch   = 12.f;  // degrees forward
constexpr float pelvisYaw     = 12.f;  // degrees: the kneeling hip back
constexpr float pelvisRoll    = -4.f;  // degrees: ... and lower
constexpr float plantReach    = 0.9f;  // the planted foot ahead: this share of where its shin stands upright
constexpr float plantShin     = 0.97f; // ... its knee this share of its shin over its ankle
constexpr float plantOut      = 0.15f; // its knee's pole out (of the thigh's length)
constexpr float kneelBack     = 0.1f;  // the kneeling knee this share of the thigh behind its hip
constexpr float kneelGround   = 0.1f;  // ... this high over the floor (of the hips' height: the knee's round)
constexpr float kneelToes     = 0.55f; // its ankle this share of its foot's length over its ankle's own height
constexpr float stepLift      = 0.1f;  // a foot lifted this much (of the hips' height) as it steps
constexpr float toeOver       = 0.3f;  // units: the kneeling foot's toes over the floor
constexpr float onUp          = 0.12f; // the legs fully on by this take weight
constexpr float onUpMoving    = 0.45f; // ... by this much of a lunge or a leap: out of its run's own legs, no snap
constexpr float onOut         = 0.2f;  // seconds: back to the frame's legs when no take comes (a death, a stale pose)
constexpr float onOutStance   = 0.05f; // ... out of a stance, which eases out by itself: its run, not its rest pose
constexpr float reachMost     = 60.f;  // degrees: the pelvis bent at most this much further for the hand's reach
constexpr float reachShare    = 0.95f; // ... until its shoulder is within this share of its arm of the handle
constexpr float reachRate     = 120.f; // ... changing at most so fast (degrees a second)
constexpr float rollReach     = 20.f;  // ... and for a roll, over steps
constexpr int   rollParts     = 20;    // (its numbers by the share of it)
constexpr float floorReach    = 8.f;   // units (the model's): a floor traced this far above or below its soles at rest

using namespace qvr::legskin;
struct Ent
{
    int             ent{0};
    const qmodel_t* model{nullptr};
    int             frame{-1}; // host_framecount solved on
    double          time{0.0};
    float           on{0.f};
    float           w{0.f};
    int             side{0}; // the reaching hand
    int             kind{0};
    rigpose::Rigid  pelvis;      // rest -> now: the pose's
    rigpose::Rigid  drawnPelvis; // ... as drawn (its on-share's)
    rigpose::Rigid  bones[numLegBones];
    glm::vec3       hip[2]{}, knee[2]{}, ankle[2]{}, toe[2]{}, pole[2]{};
    float           floorZ[2]{0.f, 0.f}; // the floor under each foot at its lowest (model z)
    float           reachBend{0.f};      // the pelvis's further bend for the hand's reach now (degrees)
    rigpose::Rigid  tumble;              // its roll's turn on its legs (agstance)
    bool            stance{false};       // a stance's legs, not a take's
    bool            planted{false}; // the planted foot down where it stays (its drift measured from plantAt, world)
    glm::vec3       plantAt{0.f};
    float           air{0.f};      // seconds its legs are drawn up in a leap
    bool            rolled{false}; // ... drawn up for a roll
};

struct Stats
{
    int   frames{0};
    float drift{0.f};     // the planted foot's most drift once down (world units)
    float under{0.f};     // the most a leg vertex went under its floor (units)
    float drop{0.f};      // the pelvis's most drop (units)
    float kneeOver{1e9f}; // the kneeling knee's least height over its floor (units)
    float wild{0.f};      // the most a leg vertex is off its leg's joints' line (units), which
    int   wildVert{-1};
    float rollUnder{0.f}; // the most a rolling body went under the floor, and its head's least height over it (units)
    float rollHead{1e9f};
    float rollMiddle[rollParts]{}; // its middle over the floor through a roll (of the hips' height): RollShape::middle
    agstance::Body body{};         // its sizes, once a stance was drawn (agstance::bodies has them for the server)
};

// The strafe lean (vr_agrunt_strafe_lean) of one armed humanoid: its sideways speed (eased) and its lean.
constexpr float leanSpeed  = 80.f;  // u/s: the full lean at this sideways speed (a strafe round you: 60-70)
constexpr float leanEase   = 0.15f; // seconds the sideways speed is eased over (a monster's 0.1 s steps)
constexpr float leanSettle = 0.12f; // seconds the lean follows its target over (in and out: a take, a stop)
constexpr float turnSettle = 0.18f; // seconds the strafe turn (vr_agrunt_strafe_turn) follows its target over
constexpr float leanJump   = 64.f;  // units a frame: more is a teleport (no speed from it)
constexpr int   leanBins   = 5;     // the measure's bins: |sideways speed| by 20 u/s (the last 80 and more)

struct Lean
{
    int            ent{0};
    int            frame{-1}; // host_framecount laid on
    double         time{0.0};
    glm::vec3      last{0.f}; // its drawn place then (world)
    bool           have{false};
    float          lat{0.f};   // its sideways speed (u/s, + to its left), eased
    float          deg{0.f};   // its lean now (degrees, + to its left)
    float          twist{0.f}; // its strafe turn now (vr_agrunt_strafe_turn: degrees of yaw, + to its left)
    rigpose::Rigid turn;       // the turn laid on its bones (model space: the lean, then the strafe turn)
};

struct LeanStats
{
    int   n[leanBins]{};
    float lean[leanBins]{};     // the sums of |lean| (degrees),
    float pelvis[leanBins]{};   // ... of |its pelvis's roll by it| (as solved),
    float chest[leanBins]{};    // ... of |its chest's roll| (as solved: the upper body's hold)
    float twist[leanBins]{};    // ... of its pelvis's yaw by the strafe turn, toward the way it goes (+: toward),
    float chestYaw[leanBins]{}; // ... of its chest's yaw as solved (signed the same way: the upper body kept aimed)
};

struct LegPoses
{
    Ent  ents[maxEnts];
    Lean leans[maxEnts];
};
mem::ClientScene<LegPoses> legPoses{"aglegs"};
struct LegMeasurements
{
    Stats     stats[agpose::numKinds];
    LeanStats leanStats;
    bool      measures{false}; // the rolls' too (rollOver), since a vr_aglegs_info
};
mem::ClientMetrics<LegMeasurements> aglegsState;


using limbmath::compose;
using limbmath::inverse;
using limbmath::kneeWay;
using limbmath::norm;
// A frame (x along `fw`, z towards `upHint`) as a turn.
[[nodiscard]] glm::quat frameRot(const glm::vec3& fw, const glm::vec3& upHint)
{
    const glm::vec3 x = norm(fw, glm::vec3{1.f, 0.f, 0.f});
    glm::vec3       z = upHint - x * glm::dot(upHint, x);
    z = glm::length(z) > 1e-4f ? glm::normalize(z)
                               : norm(glm::cross(x, glm::vec3{0.f, 1.f, 0.f}), glm::vec3{0.f, 0.f, 1.f});
    const glm::vec3 y = glm::cross(z, x);
    return glm::normalize(glm::quat_cast(glm::mat3{x, y, z}));
}

[[nodiscard]] glm::quat alignRot(const glm::vec3& a, const glm::vec3& b, const glm::vec3& c, const glm::vec3& d)
{
    return glm::normalize(frameRot(c, d) * glm::inverse(frameRot(a, b)));
}

Ent* entOf(int ent, bool make)
{
    Ent* free = nullptr;
    for (Ent& s : legPoses.get().ents)
    {
        if (s.ent == ent)
        {
            return &s;
        }
        if (!free && (s.ent == 0 || s.frame < host_framecount - 600))
        {
            free = &s;
        }
    }
    if (!make || !free)
    {
        return nullptr;
    }
    *free     = Ent{};
    free->ent = ent;
    return free;
}

// The floor under model point `p` (model z; `fallback` none within reach).
[[nodiscard]] float floorAt(const glm::vec3& p, float fallback, const glm::vec3& origin, float yawDeg, float scale, float far = floorReach)
{
    const float     c = za::cos(yawDeg * d2r), s = za::sin(yawDeg * d2r);
    const glm::vec3 w = origin + glm::vec3{c * p.x - s * p.y, s * p.x + c * p.y, p.z} * scale;
    vec3_t          from{w.x, w.y, origin.z + (fallback + far) * scale};
    vec3_t          to{w.x, w.y, origin.z + (fallback - far) * scale};
    vec3_t          hit;
    TraceLine(from, to, hit);
    if (hit[2] <= to[2] + 0.01f || !cl.worldmodel)
    {
        return fallback;
    }
    return (hit[2] - origin.z) / scale;
}

// Two-bone IK: hip `H`, ankle wanted `A` (brought within the leg's reach), lengths, the knee's pole: the knee.
[[nodiscard]] glm::vec3 kneeOf(const glm::vec3& H, glm::vec3& A, float L1, float L2, const glm::vec3& pole, glm::vec3& u, glm::vec3& v)
{
    glm::vec3 d      = A - H;
    float     len    = glm::length(d);
    u                = norm(d, glm::vec3{0.f, 0.f, -1.f});
    const float most = (L1 + L2) * 0.999f, least = za::abs(L1 - L2) + 0.01f;
    len           = za::clamp(len, least, most);
    A             = H + u * len;
    const float a = (L1 * L1 - L2 * L2 + len * len) / (2.f * len);
    const float h = za::sqrt(za::max(0.f, L1 * L1 - a * a));
    v             = kneeWay(u, pole - H);
    return H + u * a + v * h;
}

// The pose's key (agpose: its legs'), mirrored for a left hand's reach.
[[nodiscard]] agpose::Key legKey(int kind, bool mirror)
{
    agpose::Key k = agpose::value(agpose::legCode(za::clamp(kind, 0, agpose::numKinds - 1), agpose::Pickup));
    if (mirror)
    {
        for (int p = 0; p < agpose::NumParts; p++)
        {
            if (p == agpose::LegPelvisTurn)
            {
                k.v[p] = glm::vec3{-k.v[p].x, k.v[p].y, -k.v[p].z};
            }
            else
            {
                k.v[p].y = -k.v[p].y;
            }
        }
    }
    return k;
}

[[nodiscard]] glm::quat turnQuat(const glm::vec3& t)
{
    return glm::normalize(
        glm::angleAxis(t.x * d2r, glm::vec3{0.f, 0.f, 1.f}) * glm::angleAxis(t.y * d2r, glm::vec3{0.f, 1.f, 0.f}) *
        glm::angleAxis(t.z * d2r, glm::vec3{1.f, 0.f, 0.f}));
}

// The skinned place of leg vertex `v` (its row) for `st` (the CPU's copy of RigLeg, wholly on).
[[nodiscard]] glm::vec3 skinned(const Model& m, const Ent& st, int v)
{
    const glm::vec4&      row  = m.row[static_cast<za::SizeT>(v)];
    const float           code = row.x - 9.f;
    const int             side = za::clamp(static_cast<int>(za::floor(code * 0.25f)), 0, 1);
    const float           c    = code - static_cast<float>(side) * 4.f;
    const int             bone = za::min(static_cast<int>(za::floor(c)), 2);
    const float           f    = c - static_cast<float>(bone);
    const rigpose::Rigid& a    = st.bones[side * 3 + bone];
    const glm::vec3       r    = m.rest[static_cast<za::SizeT>(v)];
    glm::quat             q    = a.rot;
    glm::vec3             j{0.f};
    if (f > 0.0005f && bone < 2)
    {
        glm::quat qb = st.bones[side * 3 + bone + 1].rot;
        qb           = glm::dot(q, qb) < 0.f ? -qb : qb;
        q            = glm::normalize(glm::mix(q, qb, f));
        j            = bone == 0 ? m.side[side].K : m.side[side].A;
    }
    else if (bone == 0 && row.y > 0.0005f)
    {
        glm::quat qp = st.drawnPelvis.rot;
        qp           = glm::dot(q, qp) < 0.f ? -qp : qp;
        q            = glm::normalize(glm::mix(q, qp, row.y));
        j            = m.side[side].H;
    }
    return q * (r - j) + a.rot * j + a.pos;
}

// The body above the legs carried by the pelvis: each bone as the rest pose has it on the pose's pelvis (the take
// frames' own crouch and hunch dropped: the chest's bend is QC's), by the on-share; the legs' own: none.
void carries(const Model& m, const Ent& st, const ragdoll::Rig& rig, const rigpose::Rigid* posed, rigpose::Rigid* out)
{
    for (int b = 0; b < rig.numBones; b++)
    {
        const bool leg = b == m.side[0].thigh || b == m.side[0].shin || b == m.side[1].thigh || b == m.side[1].shin;
        if (leg)
        {
            out[b] = rigpose::Rigid{};
            continue;
        }
        const rigpose::Rigid D = compose(st.pelvis, inverse(posed[b]));
        out[b].rot             = glm::slerp(glm::quat{1.f, 0.f, 0.f, 0.f}, D.rot, st.on);
        out[b].pos             = D.pos * st.on;
    }
}

// Where a foot goes: its ankle, its knee's pole, the floor under it.
struct FootAt
{
    glm::vec3 ankle{0.f}, pole{0.f};
    float     floor{0.f};
};

// Planted ahead of hip `H1`: its knee over its ankle (the shin near upright), the thigh near level.
[[nodiscard]] FootAt plantedAt(const LegRest& L, int s, const glm::vec3& H1, const glm::vec3& origin, float yawDeg, float scale)
{
    FootAt      f;
    const float ankleH = L.A.z - L.sole;
    const float out    = s == 0 ? -1.f : 1.f;
    f.floor            = floorAt(glm::vec3{H1.x + L.L1 * plantReach, L.A.y, L.sole}, L.sole, origin, yawDeg, scale);
    const float kz     = f.floor + ankleH + L.L2 * plantShin;
    const float dz     = H1.z - kz;
    f.ankle = glm::vec3{H1.x + za::sqrt(za::max(0.f, L.L1 * L.L1 - dz * dz)) * plantReach, L.A.y, f.floor + ankleH};
    f.pole  = glm::vec3{f.ankle.x + 0.3f * L.L2, f.ankle.y + out * plantOut * L.L1, kz};
    return f;
}

// Kneeling under hip `H1`: its knee down (behind it as far as the hip is too low for its thigh upright; over the floor
// as far as it is too high), its shin back to its foot on its toes.
[[nodiscard]] FootAt kneelingAt(const LegRest& L, float hh, const glm::vec3& H1, const glm::vec3& origin, float yawDeg, float scale)
{
    FootAt      f;
    const float ankleH    = L.A.z - L.sole;
    const float footLen   = glm::length(glm::vec2{L.T.x - L.A.x, L.T.y - L.A.y});
    f.floor               = floorAt(glm::vec3{H1.x - kneelBack * L.L1, H1.y, L.sole}, L.sole, origin, yawDeg, scale);
    const float     dz    = za::clamp(f.floor + kneelGround * hh - H1.z, -L.L1, L.L1 * 0.5f);
    const float     back0 = za::sqrt(za::max(0.f, L.L1 * L.L1 - dz * dz));
    const glm::vec3 kk{H1.x - za::max(back0, kneelBack * L.L1), H1.y, H1.z + dz};
    const float     az   = f.floor + ankleH + kneelToes * footLen;
    const float     back = za::sqrt(za::max(0.f, L.L2 * L.L2 - (az - kk.z) * (az - kk.z)));
    f.ankle              = glm::vec3{kk.x - back, kk.y, az};
    f.pole               = kk + glm::vec3{0.2f * L.L1, 0.f, 0.f};
    return f;
}

// How far a foot whose ankle is at `A` tips down for its toes to rest on the floor (radians).
[[nodiscard]] float toesDown(const LegRest& L, const glm::vec3& A, float floor)
{
    const glm::vec3 d  = L.T - L.A;
    const float     dx = glm::dot(d, L.fwd), dz = d.z;
    const float     R = za::max(glm::length(glm::vec2{dx, dz}), 1e-3f);
    return za::clamp(za::acos(za::clamp((floor + toeOver - A.z) / R, -1.f, 1.f)) - za::atan2(dx, dz), 0.f, 80.f * d2r);
}

// Leg `s` from hip `H` to ankle `A` (brought within its reach), its foot tipped down by `phi`.
void layLeg(const LegRest& L, Ent& st, int s, const glm::vec3& H, glm::vec3 A, const glm::vec3& pole, float phi)
{
    glm::vec3       u, v;
    const glm::vec3 K        = kneeOf(H, A, L.L1, L.L2, pole, u, v);
    const glm::vec3 hingeNow = norm(glm::cross(u, v), L.hinge);
    rigpose::Rigid& thigh    = st.bones[s * 3];
    rigpose::Rigid& shin     = st.bones[s * 3 + 1];
    rigpose::Rigid& foot     = st.bones[s * 3 + 2];
    thigh.rot                = alignRot(L.K - L.H, L.hinge, K - H, hingeNow);
    thigh.pos                = H - thigh.rot * L.H;
    shin.rot                 = alignRot(L.A - L.K, L.hinge, A - K, hingeNow);
    shin.pos                 = K - shin.rot * L.K;
    foot.rot    = glm::angleAxis(phi, norm(glm::cross(glm::vec3{0.f, 0.f, 1.f}, L.fwd), glm::vec3{0.f, 1.f, 0.f}));
    foot.pos    = A - foot.rot * L.A;
    st.hip[s]   = H;
    st.knee[s]  = K;
    st.ankle[s] = A;
    st.toe[s]   = rigpose::apply(foot, L.T);
    st.pole[s]  = pole;
}

// A stance's legs (agstance::Stance): its right knee down (the gun's side) and its left foot ahead in a crouch; its
// left foot far ahead and its right leg stretched behind in a lunge; both drawn up in a roll; in a leap too, the left
// one leading, the right one behind, with a small kick.
constexpr glm::vec3 crouchTurn{16.f, 6.f, -3.f}; // the pelvis in a crouch: yaw, pitch, roll (degrees)
constexpr glm::vec3 lungeTurn{14.f, 14.f, 0.f};
constexpr float     lungeFront  = 0.82f; // the front foot ahead of its hip (of the hips' height)
constexpr float     lungeBack   = 0.72f; // the rear foot behind its hip
constexpr float     lungeHeel   = 42.f;  // degrees the rear foot stands on its toes
constexpr float     tuckForward = 0.2f;  // a drawn-up ankle ahead of its hip
constexpr float     tuckUnder   = 0.34f; // ... and under it
constexpr float     tuckToes    = 25.f;  // degrees its foot hangs
constexpr float     lungeLift   = 0.22f; // the front foot over the floor half way into a lunge
struct LeapLeg
{
    float forward; // the ankle ahead of its hip (of the hips' height)
    float under;
    float toes;  // degrees
    float kicks; // forward and back by this much
    float knee;  // the knee's pole ahead of the hip
};
constexpr LeapLeg leapLegs[2]{{-0.34f, 0.6f, 62.f, -0.2f, 0.55f}, {0.34f, 0.52f, 8.f, 0.2f, 1.f}};
constexpr float   leapKick = 0.34f; // seconds a kick there and back takes

void poseStance(const Model&            m,
                Ent&                    st,
                const agstance::Stance& s,
                const agstance::Body&   b,
                const glm::vec3&        origin,
                float                   yawDeg,
                float                   scale)
{
    const float hh      = m.hipH;
    const float total   = s.crouch + s.lunge + s.tuck;
    const float fit     = total > 1.f ? 1.f / total : 1.f;
    const float share[] = {s.crouch * fit, s.lunge * fit, s.tuck * fit};
    // (an ogre's thighs are short: down till its knee is on the ground)
    const float     toKnee = hh * (1.f - kneelGround) - m.side[0].L1;
    const float     deep   = za::max(vr_foeai_crouch_depth.value, 0.f) * hh;
    const float     drop   = st.kind == agpose::ogre ? za::max(deep, toKnee) : deep;
    const glm::vec3 crouchOff{pelvisForward * hh, 0.f, -drop};
    const glm::vec3 lungeOff{agstance::lungeForward * hh, 0.f, -agstance::lungeDrop * hh};
    const glm::vec3 spring{0.f, 0.f, (agstance::lungeDrop * share[1] - agstance::lungeDown(share[1])) * hh};
    const auto      pelvisAt = [&](const glm::vec3& o, const glm::vec3& t)
    {
        const glm::quat q = turnQuat(t);
        return rigpose::Rigid{q, m.P0 + o - q * m.P0};
    };
    st.pelvis = pelvisAt(crouchOff * share[0] + lungeOff * share[1] + spring, crouchTurn * share[0] + lungeTurn * share[1]);
    st.reachBend                 = 0.f;
    const rigpose::Rigid hipsNow = compose(agstance::swayOf(s, b), st.pelvis);
    for (int i = 0; i < 2; i++)
    {
        const LegRest&  L      = m.side[i];
        const float     ankleH = L.A.z - L.sole;
        const glm::vec3 H      = rigpose::apply(hipsNow, L.H);
        const glm::vec3 pole0  = rigpose::apply(hipsNow, L.K);
        glm::vec3       A = L.A, pole = pole0;
        float           phi = 0.f, lift = 0.f, floor = L.sole;
        if (share[0] > 0.f)
        {
            const glm::vec3 H1 = rigpose::apply(pelvisAt(crouchOff, crouchTurn), L.H);
            const FootAt    to = i == 0 ? kneelingAt(L, hh, H1, origin, yawDeg, scale)
                                        : plantedAt(L, i, H1, origin, yawDeg, scale);
            const float     sp = i == 0 ? geom::smoothstep(0.05f, 0.7f, share[0], 1e-4f)
                                        : geom::smoothstep(0.f, 0.55f, share[0], 1e-4f);
            A += (to.ankle - L.A) * sp;
            pole += (to.pole - pole0) * sp;
            lift += za::sin(pi * sp);
            phi += i == 0 ? toesDown(L, to.ankle, to.floor) * sp : 0.f;
            floor = to.floor;
        }
        if (share[1] > 0.f)
        {
            const glm::vec3 H1    = rigpose::apply(pelvisAt(lungeOff, lungeTurn), L.H);
            const float     ahead = i == 1 ? lungeFront * hh : -lungeBack * hh;
            const float     heel  = i == 0 ? lungeHeel * d2r : 0.f;
            const float     foot  = glm::length(glm::vec2{L.T.x - L.A.x, L.T.y - L.A.y});
            floor                 = floorAt(glm::vec3{H1.x + ahead, L.A.y, L.sole}, L.sole, origin, yawDeg, scale);
            const glm::vec3 to{H1.x + ahead, L.A.y, floor + ankleH + za::sin(heel) * foot};
            const float     sp = geom::smoothstep(0.f, 0.8f, share[1], 1e-4f);
            A += (to - L.A) * sp;
            pole += (glm::vec3{H1.x + ahead * 0.5f + hh, H1.y, H1.z - 0.4f * hh} - pole0) * sp;
            A.z += i == 1 ? lungeLift * hh * za::sin(pi * sp) : 0.f;
            phi += heel * sp;
        }
        if (share[2] > 0.f)
        {
            const LeapLeg&  leap    = leapLegs[i];
            const float     kick    = st.rolled ? 0.f : za::sin(2.f * pi * st.air / leapKick) * leap.kicks;
            const float     forward = st.rolled ? tuckForward : leap.forward + kick;
            const float     under   = st.rolled ? tuckUnder : leap.under - za::abs(kick) * 0.3f;
            const glm::vec3 to      = H + glm::vec3{forward * hh, 0.f, -under * hh};
            A += (to - L.A) * share[2];
            pole += (H + glm::vec3{(st.rolled ? 1.f : leap.knee) * hh, (i == 0 ? -0.15f : 0.15f) * hh, 0.1f * hh} - pole0) *
                    share[2];
            phi += (st.rolled ? tuckToes : leap.toes) * d2r * share[2];
        }
        A.z += stepLift * hh * za::min(lift, 1.f);
        layLeg(L, st, i, H, A, pole, phi);
        st.floorZ[i] = floor;
    }
}

void pose(const Model& m, Ent& st, const aglegs::Take& take, float dt, const glm::vec3& origin, float yawDeg, float scale)
{
    const float       w      = st.w;
    const int         kneel  = st.side == 0 ? 1 : 0; // (the side opposite the reaching hand)
    const int         plant  = 1 - kneel;
    const bool        mirror = kneel == 0;
    const float       my     = mirror ? -1.f : 1.f; // (the kneel's y on the left: the key's and the defaults')
    const agpose::Key k      = legKey(st.kind, mirror);
    const float       hh     = m.hipH;
    // The pelvis: down, forward and turned about its pivot (rest -> now), at its lowest; eased by the weight.
    // (the ogre's thighs are short: down till its knee is on the ground)
    const float     toKnee   = hh * (1.f - kneelGround) - m.side[kneel].L1;
    const float     drop     = st.kind == agpose::ogre ? za::max(pelvisDrop * hh, toKnee) : pelvisDrop * hh;
    const glm::vec3 off1     = glm::vec3{pelvisForward * hh, 0.f, -drop} + k.v[agpose::LegPelvis];
    const glm::vec3 turn1    = glm::vec3{pelvisYaw * my, pelvisPitch, pelvisRoll * my} + k.v[agpose::LegPelvisTurn];
    const glm::quat q1       = turnQuat(turn1);
    const auto      pelvisAt = [&](float x)
    {
        const glm::quat q = glm::slerp(glm::quat{1.f, 0.f, 0.f, 0.f}, q1, x);
        return rigpose::Rigid{q, m.P0 + off1 * x - q * m.P0};
    };
    st.pelvis                = pelvisAt(w);
    const rigpose::Rigid low = pelvisAt(1.f);
    // The hand's reach: the pelvis bent further forward about its pivot (from the hips: the body above with it) as far
    // as the reaching shoulder needs to bring the handle within its arm (QC's torso turn on top, about the chest's
    // joint); held through the grab, eased out over the lift.
    const auto bent = [&m](const rigpose::Rigid& p, float deg)
    {
        const glm::vec3 pivot = rigpose::apply(p, m.P0);
        const glm::quat q     = glm::angleAxis(deg * d2r, glm::vec3{0.f, 1.f, 0.f});
        return rigpose::Rigid{glm::normalize(q * p.rot), pivot + q * (p.pos - pivot)};
    };
    float want = 0.f;
    if (take.reach && take.armLen > 1.f)
    {
        float best         = 1e9f;
        want               = 0.f;
        const glm::quat tq = turnQuat(take.torso);
        // NOLINTNEXTLINE(bugprone-float-loop-counter,clang-analyzer-security.FloatLoopCounter): exact: k/16 start and step, no drift
        for (float e = 0.f; e <= reachMost + 0.01f; e += 2.f)
        {
            const rigpose::Rigid p  = bent(st.pelvis, e);
            const glm::vec3      c  = rigpose::apply(p, take.chest);
            const glm::vec3      sh = c + tq * (rigpose::apply(p, take.shoulder) - c);
            const float          d  = glm::length(sh - take.target) - take.armLen * reachShare;
            if (d < best)
            {
                best = d;
                want = e;
            }
            if (d <= 0.f)
            {
                break;
            }
        }
    }
    const float step = reachRate * dt;
    st.reachBend     = st.reachBend + za::clamp(want - st.reachBend, -step, step);
    st.pelvis        = bent(st.pelvis, st.reachBend);
    for (int s = 0; s < 2; s++)
    {
        const LegRest&  L  = m.side[s];
        const glm::vec3 H  = rigpose::apply(st.pelvis, L.H);
        const glm::vec3 H1 = rigpose::apply(low, L.H);
        glm::vec3       A1, pole1;
        float           stepAt = 0.f, stepEnd = 0.45f;
        float           floor1 = L.sole;
        if (s == plant)
        {
            const FootAt    to   = plantedAt(L, s, H1, origin, yawDeg, scale);
            const glm::vec3 foot = k.v[agpose::LegPlantFoot];
            floor1               = to.floor;
            A1                   = to.ankle + foot;
            pole1                = to.pole + glm::vec3{foot.x, foot.y, 0.f} + k.v[agpose::LegPlantKnee];
        }
        else
        {
            const FootAt to = kneelingAt(L, hh, H1, origin, yawDeg, scale);
            floor1          = to.floor;
            A1              = to.ankle + k.v[agpose::LegKneelFoot];
            pole1           = to.pole + k.v[agpose::LegKneelKnee];
            stepAt          = 0.05f;
            stepEnd         = 0.6f;
        }
        // (stepping there from its rest place: lifted on the way)
        const float sp = geom::smoothstep(stepAt, stepEnd, w, 1e-4f);
        glm::vec3   A  = glm::mix(L.A, A1, sp);
        A.z += stepLift * hh * za::sin(pi * sp);
        const glm::vec3 restPole = rigpose::apply(st.pelvis, L.K);
        const glm::vec3 pole     = glm::mix(restPole, pole1, sp);
        // The foot: flat as at rest (planted, stepping), or pitched down onto its toes (kneeling), its ankle within reach.
        glm::vec3 u, v;
        (void)kneeOf(H, A, L.L1, L.L2, pole, u, v);
        layLeg(L, st, s, H, A, pole, s == kneel ? toesDown(L, A, floor1) * sp : 0.f);
        const glm::vec3& K = st.knee[s];
        st.floorZ[s]       = floor1;
        if (s == plant)
        {
            // (its drift once down: world)
            const float     c = za::cos(yawDeg * d2r), sn = za::sin(yawDeg * d2r);
            const glm::vec3 wa = origin + glm::vec3{c * A.x - sn * A.y, sn * A.x + c * A.y, A.z} * scale;
            Stats&          t  = aglegsState.stats[za::clamp(st.kind, 0, agpose::numKinds - 1)];
            if (sp >= 0.999f)
            {
                if (!st.planted)
                {
                    st.planted = true;
                    st.plantAt = wa;
                }
                t.drift = za::max(t.drift, glm::length(wa - st.plantAt));
            }
            else
            {
                st.planted = false;
            }
        }
        else if (sp >= 0.999f)
        {
            Stats& t   = aglegsState.stats[za::clamp(st.kind, 0, agpose::numKinds - 1)];
            t.kneeOver = za::min(t.kneeOver, K.z - floor1);
        }
    }
}

} // namespace

namespace qvr::aglegs
{

bool enabled()
{
    return vr_aglegs.value != 0.f;
}

bool solve(const entity_t*         e,
           const aliashdr_t*       hdr,
           const ragdoll::Rig&     rig,
           int                     kind,
           const rigpose::Rigid*   posed,
           const Take&             take,
           const agstance::Stance& stance,
           const glm::vec3&        origin,
           float                   yawDeg,
           float                   scale,
           rigpose::Rigid*         carryOut)
{
    for (int b = 0; b < rig.numBones; b++)
    {
        carryOut[b] = rigpose::Rigid{};
    }
    const int    num = client::entityNumber(e);
    const Model* m   = num > 0 ? modelFor(e->model) : nullptr;
    if (!m && num > 0 && rig.authored)
    {
        m = modelOf(e->model, hdr, rig); // (drawn skinned, its rest rows never asked for: found here)
    }
    if (!m || !hdr || hdr->numverts != rig.numVerts)
    {
        return false;
    }
    const bool taking = take.w > 0.002f;
    const bool want   = enabled() && (taking || stance.legs());
    Ent*       st     = entOf(num, want);
    if (!st)
    {
        return false;
    }
    if (st->model != e->model)
    {
        *st       = Ent{};
        st->ent   = num;
        st->model = e->model;
    }
    const float dt = static_cast<float>(za::clamp(cl.time - st->time, 0.0, 0.25));
    st->time       = cl.time;
    if (want)
    {
        st->w    = za::clamp(taking ? take.w : za::max(stance.crouch, za::max(stance.lunge, stance.tuck)), 0.f, 1.f);
        st->side = taking ? take.side : 1;
        st->kind = kind;
    }
    st->tumble         = rigpose::Rigid{};
    st->rolled         = stance.roll > 0.f || (st->rolled && stance.tuck > 0.002f);
    st->air            = stance.tuck > 0.002f ? st->air + dt : 0.f;
    const bool  moving = !taking && !st->rolled && za::max(stance.lunge, stance.tuck) > stance.crouch;
    const float target = want ? geom::smoothstep(0.f, moving ? onUpMoving : onUp, st->w, 1e-4f) : 0.f;
    // (a stance's share has come down to nothing already: held on, its legs would stand at rest in the middle of a run)
    const bool stanced = !taking && (stance.legs() || st->stance);
    st->on             = za::max(target, st->on - dt / (stanced ? onOutStance : onOut));
    if (st->on <= 0.f)
    {
        st->frame     = -1;
        st->planted   = false;
        st->reachBend = 0.f;
        st->stance    = false;
        return false;
    }
    agstance::Body sizes;
    st->stance = !taking && body(e, hdr, rig, kind, sizes);
    if (st->stance)
    {
        poseStance(*m, *st, stance, sizes, origin, yawDeg, za::max(scale, 0.01f));
    }
    else
    {
        pose(*m, *st, take, dt, origin, yawDeg, za::max(scale, 0.01f));
    }
    carries(*m, *st, rig, posed, carryOut);
    st->drawnPelvis = compose(carryOut[m->pelvis], posed[m->pelvis]);
    st->frame       = host_framecount;
    // (the numbers: vr_aglegs_info)
    Stats& t = aglegsState.stats[za::clamp(kind, 0, agpose::numKinds - 1)];
    t.frames++;
    t.drop = za::max(t.drop, m->P0.z - rigpose::apply(st->pelvis, m->P0).z);
    if (taking && st->on >= 0.999f)
    {
        for (const int v : m->verts)
        {
            const glm::vec4& row  = m->row[static_cast<za::SizeT>(v)];
            const int        side = row.x >= 13.f ? 1 : 0;
            const glm::vec3  p    = skinned(*m, *st, v);
            t.under               = za::max(t.under, st->floorZ[side] - p.z);
            // (a vertex flung off its leg: its distance from the leg's joints' line now)
            const auto seg = [&](const glm::vec3& a, const glm::vec3& b)
            {
                const glm::vec3 ab = b - a;
                const float     u  = za::clamp(glm::dot(p - a, ab) / za::max(glm::dot(ab, ab), 1e-6f), 0.f, 1.f);
                return glm::length(p - (a + ab * u));
            };
            const float off = za::min(za::min(seg(st->hip[side], st->knee[side]), seg(st->knee[side], st->ankle[side])),
                                      seg(st->ankle[side], st->toe[side]));
            if (off > t.wild)
            {
                t.wild     = off;
                t.wildVert = v;
            }
        }
    }
    return true;
}

bool body(const entity_t* e, const aliashdr_t* hdr, const ragdoll::Rig& rig, int kind, agstance::Body& out)
{
    const Model* m = modelFor(e->model);
    m              = m || !rig.authored ? m : modelOf(e->model, hdr, rig);
    if (!m || !m->ok)
    {
        return false;
    }
    out.pelvis = m->P0;
    out.waist  = m->waist >= 0 ? rig.bones[m->waist].pivot : m->P0;
    out.sole   = za::min(m->side[0].sole, m->side[1].sole);
    out.hips   = m->hipH;
    aglegsState.stats[za::clamp(kind, 0, agpose::numKinds - 1)].body = out;
    return true;
}

rigpose::Rigid rollOver(
    const entity_t*     e,
    const ragdoll::Rig& rig,
    int                 kind,
    const int (&upper)[2],
    const rigpose::Rigid*   posed,
    const agstance::Stance& stance,
    const agstance::Body&   sizes,
    const glm::vec3&        origin,
    float                   yawDeg,
    float                   scale)
{
    const agstance::RollShape shape = agstance::rollShape(stance.roll);
    const glm::quat           turn  = agstance::rollTurn(stance, shape);
    Ent*                      st    = entOf(client::entityNumber(e), false);
    const Model*              m     = modelFor(e->model);
    const bool                legs  = st && m && st->on > 0.f; // (its legs as solved: no bone has those)
    // Its body without its arms: each bone's points.
    za::U32 skip = 0;
    for (int b = 0; b < rig.numBones; b++)
    {
        const int up = rig.bones[b].parent; // (parents come first)
        const bool leg = legs &&
                         (b == m->side[0].thigh || b == m->side[0].shin || b == m->side[1].thigh || b == m->side[1].shin);
        if (b == upper[0] || b == upper[1] || leg || rig.bones[b].joint == ragdoll::Joint::Loose ||
            (up >= 0 && ((skip >> up) & 1u)))
        {
            skip |= 1u << b;
        }
    }
    const auto each = [&](auto&& take)
    {
        for (int b = 0; b < rig.numBones; b++)
        {
            if ((skip >> b) & 1u)
            {
                continue;
            }
            for (const glm::vec3& p : rig.bones[b].points)
            {
                take(b, rigpose::apply(posed[b], p));
            }
        }
        if (legs)
        {
            for (const int v : m->verts)
            {
                const int       b   = rig.vertBone[static_cast<za::SizeT>(v)];
                const glm::vec3 was = rigpose::apply(posed[b], m->rest[static_cast<za::SizeT>(v)]);
                take(b, glm::mix(was, skinned(*m, *st, v), st->on));
            }
        }
    };
    glm::vec3 middle{0.f};
    int       count = 0;
    each([&](int, const glm::vec3& p) { middle += p, count++; });
    middle = count > 0 ? middle / static_cast<float>(count) : sizes.pelvis;
    // The floor along its way, from three places of it: a slope's, a stair's.
    const float     way = stance.rollYaw * d2r, reach = sizes.hips;
    const glm::vec3 ahead{za::cos(way), za::sin(way), 0.f};
    float           floors[3];
    for (int i = 0; i < 3; i++)
    {
        const glm::vec3 p = ahead * (static_cast<float>(i - 1) * reach);
        floors[i]         = floorAt(glm::vec3{p.x, p.y, sizes.sole}, sizes.sole, origin, yawDeg, scale, rollReach);
    }
    const auto floorUnder = [&](const glm::vec3& p)
    {
        const float t = za::clamp(glm::dot(p, ahead) / reach, -1.f, 1.f);
        return t < 0.f ? floors[1] + (floors[0] - floors[1]) * -t : floors[1] + (floors[2] - floors[1]) * t;
    };
    float up = -1e9f; // its middle this high: nothing of it under the floor
    each([&](int, const glm::vec3& p)
    {
        const glm::vec3 off = turn * (p - middle);
        up                  = za::max(up, floorUnder(off) - off.z);
    });
    const float          height = up > -1e8f ? up + shape.hop * sizes.hips : middle.z;
    const rigpose::Rigid over   = agstance::tumbleOf(stance, turn, middle, height);
    if (st)
    {
        st->tumble = over; // (solve, just now, took the last one off)
    }
    // (the numbers: vr_aglegs_info; its points turned a third time, so only once asked for)
    if (!aglegsState.measures)
    {
        return over;
    }
    Stats& t = aglegsState.stats[za::clamp(kind, 0, agpose::numKinds - 1)];
    each([&](int b, const glm::vec3& p)
    {
        const glm::vec3 now   = rigpose::apply(over, p);
        const float     clear = now.z - floorUnder(now);
        t.rollUnder           = za::max(t.rollUnder, -clear);
        t.rollHead            = b == rig.head ? za::min(t.rollHead, clear) : t.rollHead;
    });
    const int part     = za::clamp(static_cast<int>(stance.roll * static_cast<float>(rollParts)), 0, rollParts - 1);
    t.rollMiddle[part] = (height - sizes.sole) / sizes.hips;
    return over;
}

// Its legs as solved this frame (null: none).
static const Ent* solvedNow(const entity_t* e)
{
    const Ent* st = entOf(client::entityNumber(e), false);
    return st && st->frame == host_framecount && st->model == e->model ? st : nullptr;
}

bool tumbleNow(const entity_t* e, rigpose::Rigid& out)
{
    const Ent* st = solvedNow(e);
    if (st)
    {
        out = st->tumble;
    }
    return st != nullptr;
}

bool carry(const entity_t* e, const ragdoll::Rig& rig, const rigpose::Rigid* posed, rigpose::Rigid* out)
{
    const int    num = client::entityNumber(e);
    const Model* m   = num > 0 ? modelFor(e->model) : nullptr;
    const Ent*   st  = m ? solvedNow(e) : nullptr;
    if (!st || st->on <= 0.f)
    {
        return false;
    }
    carries(*m, *st, rig, posed, out);
    return true;
}

void rows(const entity_t* e, const aliashdr_t* hdr, glm::vec4* out)
{
    for (int i = 0; i < blockRows; i++)
    {
        out[i] = glm::vec4{0.f};
    }
    out[0]          = glm::vec4{hdr->scale_origin[0], hdr->scale_origin[1], hdr->scale_origin[2], 0.f};
    out[1]          = glm::vec4{1.f / hdr->scale[0], 1.f / hdr->scale[1], 1.f / hdr->scale[2], 0.f};
    const Model* m  = client::entityNumber(e) > 0 ? modelFor(e->model) : nullptr;
    const Ent*   st = m ? solvedNow(e) : nullptr;
    if (!st)
    {
        return;
    }
    out[0].w = st->on * st->on * (3.f - 2.f * st->on);
    for (int k = 0; k < numLegBones; k++)
    {
        const rigpose::Rigid& b = st->bones[k];
        out[2 + 2 * k]          = glm::vec4{b.rot.x, b.rot.y, b.rot.z, b.rot.w};
        out[3 + 2 * k]          = glm::vec4{b.pos, 0.f};
    }
    for (int s = 0; s < 2; s++)
    {
        out[14 + 2 * s] = glm::vec4{m->side[s].K, 0.f};
        out[15 + 2 * s] = glm::vec4{m->side[s].A, 0.f};
        out[20 + s]     = glm::vec4{m->side[s].H, 0.f};
    }
    out[18] = glm::vec4{st->drawnPelvis.rot.x, st->drawnPelvis.rot.y, st->drawnPelvis.rot.z, st->drawnPelvis.rot.w};
    out[19] = glm::vec4{st->drawnPelvis.pos, 0.f};
}

bool placed(int ent, Placed& out)
{
    const Ent*   st = entOf(ent, false);
    const Model* m  = st ? modelFor(st->model) : nullptr;
    if (!m || st->frame < host_framecount - 2 || st->on <= 0.f)
    {
        return false;
    }
    out.on     = st->on;
    out.w      = st->w;
    out.kneel  = st->side == 0 ? 1 : 0;
    out.pelvis = rigpose::Rigid{st->pelvis.rot, rigpose::apply(st->pelvis, m->P0)};
    out.stance = st->stance;
    for (int s = 0; s < 2; s++)
    {
        out.hip[s]   = rigpose::apply(st->tumble, st->hip[s]);
        out.knee[s]  = rigpose::apply(st->tumble, st->knee[s]);
        out.ankle[s] = rigpose::apply(st->tumble, st->ankle[s]);
        out.toe[s]   = rigpose::apply(st->tumble, st->toe[s]);
        out.pole[s]  = rigpose::apply(st->tumble, st->pole[s]);
        out.foot[s]  = compose(st->tumble, st->bones[s * 3 + 2]);
    }
    return true;
}

int saveState(int ent, unsigned char* out)
{
    static_assert(sizeof(Ent) <= stateBytes, "the Live tape's room for its state");
    static_assert(ZA_IS_TRIVIALLY_COPYABLE(Ent), "copied as bytes");
    const Ent* st = entOf(ent, false);
    if (!st)
    {
        return 0;
    }
    ZA_MEMCPY(out, st, sizeof(Ent));
    return static_cast<int>(sizeof(Ent));
}

void loadState(int ent, const unsigned char* in, int len)
{
    Ent* st = entOf(ent, len > 0);
    if (!st)
    {
        return;
    }
    if (len != static_cast<int>(sizeof(Ent)))
    {
        *st = Ent{}; // (none then: dropped)
        return;
    }
    ZA_MEMCPY(st, in, sizeof(Ent));
}

void resetModels()
{
    legPoses.clear();
    aglegsState.clear();
}

bool lean(const entity_t* e, const ragdoll::Rig& rig, const glm::vec3& origin, float yawDeg, bool hold, rigpose::Rigid& out)
{
    out           = rigpose::Rigid{};
    const int num = client::entityNumber(e);
    if (num <= 0)
    {
        return false;
    }
    Lean* free = nullptr;
    Lean* st   = nullptr;
    for (Lean& l : legPoses.get().leans)
    {
        if (l.ent == num)
        {
            st = &l;
            break;
        }
        if (!free && (l.ent == 0 || l.frame < host_framecount - 600))
        {
            free = &l;
        }
    }
    const float most     = za::max(vr_agrunt_strafe_lean.value, 0.f);
    const float mostTurn = za::clamp(vr_agrunt_strafe_turn.value, 0.f, 60.f);
    if (!st)
    {
        if ((most <= 0.f && mostTurn <= 0.f) || !free)
        {
            return false;
        }
        *free     = Lean{};
        free->ent = num;
        st        = free;
    }
    if (st->frame == host_framecount)
    {
        out = st->turn;
        return st->deg != 0.f || st->twist != 0.f;
    }
    const float dt = st->have ? static_cast<float>(za::clamp(cl.time - st->time, 0.0, 0.25)) : 0.f;
    if (dt > 0.f)
    {
        const glm::vec3 d = origin - st->last;
        if (glm::length(d) < leanJump)
        {
            // (its motion across its facing: + to its left)
            const float yaw  = yawDeg * d2r;
            const float side = (-za::sin(yaw) * d.x + za::cos(yaw) * d.y) / dt;
            st->lat += (side - st->lat) * (1.f - za::exp(-dt / leanEase));
        }
    }
    st->have          = true;
    st->last          = origin;
    st->time          = cl.time;
    st->frame         = host_framecount;
    const bool  still = hold || vr_agrunt_freeze.value != 0.f;
    const float share = za::clamp(st->lat / leanSpeed, -1.f, 1.f);
    const float want  = still ? 0.f : most * share;
    st->deg           = dt > 0.f ? st->deg + (want - st->deg) * (1.f - za::exp(-dt / leanSettle)) : st->deg;
    if (za::abs(st->deg) < 0.01f && want == 0.f)
    {
        st->deg = 0.f;
    }
    // The strafe turn (vr_agrunt_strafe_turn): its pelvis and legs turned toward the way it goes by its sideways speed
    // alone (backing off to a side: the same turn, never flipped round); eased like the lean, a little slower.
    const float wantTurn = still ? 0.f : mostTurn * share;
    st->twist = dt > 0.f ? st->twist + (wantTurn - st->twist) * (1.f - za::exp(-dt / turnSettle)) : st->twist;
    if (za::abs(st->twist) < 0.01f && wantTurn == 0.f)
    {
        st->twist = 0.f;
    }
    // About the floor under its middle (its rest's lowest point): the top toward its left for a lean to its left.
    float floorZ = 1e9f;
    for (int b = 0; b < rig.numBones; b++)
    {
        floorZ = za::min(floorZ, za::min(rig.bones[b].pivot.z, rig.bones[b].end.z));
    }
    const glm::vec3 pivot{0.f, 0.f, floorZ < 1e8f ? floorZ : 0.f};
    // (the strafe turn about the upright through its middle, over the lean)
    st->turn.rot = glm::angleAxis(st->twist * d2r, glm::vec3{0.f, 0.f, 1.f}) *
                   glm::angleAxis(-st->deg * d2r, glm::vec3{1.f, 0.f, 0.f});
    st->turn.pos = pivot - st->turn.rot * pivot;
    out          = st->turn;
    return st->deg != 0.f || st->twist != 0.f;
}

glm::quat twistNow(const entity_t* e)
{
    const int num = client::entityNumber(e);
    for (const Lean& l : legPoses.get().leans)
    {
        if (num > 0 && l.ent == num && l.frame == host_framecount)
        {
            return glm::angleAxis(l.twist * d2r, glm::vec3{0.f, 0.f, 1.f});
        }
    }
    return glm::quat{1.f, 0.f, 0.f, 0.f};
}

bool leanNow(const entity_t* e, rigpose::Rigid& out)
{
    const int num = client::entityNumber(e);
    for (const Lean& l : legPoses.get().leans)
    {
        if (num > 0 && l.ent == num && l.frame == host_framecount && (l.deg != 0.f || l.twist != 0.f))
        {
            out = l.turn;
            return true;
        }
    }
    out = rigpose::Rigid{};
    return false;
}

void leanMeasured(const entity_t* e, float pelvisRoll, float chestRoll, float pelvisYaw, float chestYaw)
{
    const int num = client::entityNumber(e);
    for (const Lean& l : legPoses.get().leans)
    {
        if (num > 0 && l.ent == num && l.frame == host_framecount)
        {
            const int   bin    = za::clamp(static_cast<int>(za::abs(l.lat) / 20.f), 0, leanBins - 1);
            const float toward = l.lat < 0.f ? -1.f : 1.f;
            LeanStats&  s      = aglegsState.leanStats;
            s.n[bin]++;
            s.lean[bin] += za::abs(l.deg);
            s.pelvis[bin] += za::abs(pelvisRoll);
            s.chest[bin] += za::abs(chestRoll);
            s.twist[bin] += pelvisYaw * toward;
            s.chestYaw[bin] += chestYaw * toward;
            return;
        }
    }
}

} // namespace qvr::aglegs

namespace
{

// vr_aglegs_info [clear]: each armed model's legs (rest), the takes' numbers since the last clear; the rolls' since the first.
void info_f()
{
    aglegsState.measures = true;
    if (Cmd_Argc() > 1 && ZA_STRCMP(Cmd_Argv(1), "clear") == 0)
    {
        for (Stats& s : aglegsState.stats)
        {
            s = Stats{};
        }
        Con_Printf("vr_aglegs_info: cleared\n");
        return;
    }
    for (const Model& m : legskin::models())
    {
        if (!m.model)
        {
            continue;
        }
        Con_Printf("aglegs model %s: %s, %d leg vertices, hips %.1f over the soles\n",
                   m.model->name,
                   m.ok ? "ok" : "none",
                   static_cast<int>(m.verts.size()),
                   static_cast<double>(m.hipH));
        for (int s = 0; s < 2 && m.ok; s++)
        {
            const LegRest& L = m.side[s];
            Con_Printf("  %s: hip %.1f %.1f %.1f knee %.1f %.1f %.1f ankle %.1f %.1f %.1f toe %.1f %.1f %.1f thigh %.1f shin %.1f\n",
                       s == 0 ? "right" : "left",
                       static_cast<double>(L.H.x),
                       static_cast<double>(L.H.y),
                       static_cast<double>(L.H.z),
                       static_cast<double>(L.K.x),
                       static_cast<double>(L.K.y),
                       static_cast<double>(L.K.z),
                       static_cast<double>(L.A.x),
                       static_cast<double>(L.A.y),
                       static_cast<double>(L.A.z),
                       static_cast<double>(L.T.x),
                       static_cast<double>(L.T.y),
                       static_cast<double>(L.T.z),
                       static_cast<double>(L.L1),
                       static_cast<double>(L.L2));
        }
        for (const int v : m.verts)
        {
            // (a leg vertex far off its leg's line: the rig's misfit)
            const glm::vec4& row = m.row[static_cast<za::SizeT>(v)];
            const LegRest&   L   = m.side[row.x >= 13.f ? 1 : 0];
            const glm::vec3  r   = m.rest[static_cast<za::SizeT>(v)];
            const auto       seg = [&](const glm::vec3& a, const glm::vec3& b)
            {
                const glm::vec3 ab = b - a;
                const float     t  = za::clamp(glm::dot(r - a, ab) / za::max(glm::dot(ab, ab), 1e-6f), 0.f, 1.f);
                return glm::length(r - (a + ab * t));
            };
            const float d = za::min(za::min(seg(L.H, L.K), seg(L.K, L.A)), seg(L.A, L.T));
            if (Cmd_Argc() > 1 && ZA_STRCMP(Cmd_Argv(1), "feet") == 0 && r.z < L.A.z + 3.f)
            {
                Con_Printf("  foot vertex %d (%s): %.1f %.1f %.1f, row %.3f\n",
                           v,
                           row.x >= 13.f ? "left" : "right",
                           static_cast<double>(r.x),
                           static_cast<double>(r.y),
                           static_cast<double>(r.z),
                           static_cast<double>(row.x));
            }
            if (d > 5.f)
            {
                Con_Printf("  vertex %d off its leg by %.1f: rest %.1f %.1f %.1f, row %.3f %.2f\n",
                           v,
                           static_cast<double>(d),
                           static_cast<double>(r.x),
                           static_cast<double>(r.y),
                           static_cast<double>(r.z),
                           static_cast<double>(row.x),
                           static_cast<double>(row.y));
            }
        }
    }
    for (const Ent& st : legPoses.get().ents)
    {
        const Model* m = st.ent > 0 ? modelFor(st.model) : nullptr;
        if (m)
        {
            Con_Printf(
                "aglegs ent %d: weight %.2f on %.2f reach %d bend %.0f, solved %d frames ago, pelvis drop %.1f, knees %.1f "
                "%.1f, ankles %.1f %.1f over the floor\n",
                st.ent,
                static_cast<double>(st.w),
                static_cast<double>(st.on),
                st.side,
                static_cast<double>(st.reachBend),
                host_framecount - st.frame,
                static_cast<double>(m->P0.z - rigpose::apply(st.pelvis, m->P0).z),
                static_cast<double>(st.knee[0].z - st.floorZ[0]),
                static_cast<double>(st.knee[1].z - st.floorZ[1]),
                static_cast<double>(st.ankle[0].z - st.floorZ[0]),
                static_cast<double>(st.ankle[1].z - st.floorZ[1]));
        }
    }
    for (int k = 0; k < agpose::numKinds; k++)
    {
        const Stats& s = aglegsState.stats[k];
        if (s.body.hips > 0.f)
        {
            const agstance::Body& b = s.body;
            Con_Printf("aglegs body %d: {{%.2ff, %.2ff, %.2ff}, {%.2ff, %.2ff, %.2ff}, %.2ff, %.2ff}\n",
                       k,
                       static_cast<double>(b.pelvis.x),
                       static_cast<double>(b.pelvis.y),
                       static_cast<double>(b.pelvis.z),
                       static_cast<double>(b.waist.x),
                       static_cast<double>(b.waist.y),
                       static_cast<double>(b.waist.z),
                       static_cast<double>(b.sole),
                       static_cast<double>(b.hips));
        }
        if (s.rollHead < 1e8f)
        {
            Con_Printf("aglegs %s rolls: %.2f under the floor, its head at least %.2f over it, its middle:",
                       agpose::kindName(k),
                       static_cast<double>(s.rollUnder),
                       static_cast<double>(s.rollHead));
            for (const float m : s.rollMiddle)
            {
                Con_Printf(" %.2f", static_cast<double>(m));
            }
            Con_Printf("\n");
        }
        Con_Printf(
            "aglegs %s: %d frames posed, planted foot drift %.3f, legs under the floor %.2f, pelvis drop %.1f, "
            "kneeling knee over the floor %.1f, a vertex off its leg %.1f (%d)\n",
            agpose::kindName(k),
            s.frames,
            static_cast<double>(s.drift),
            static_cast<double>(s.under),
            static_cast<double>(s.drop),
            static_cast<double>(s.kneeOver > 1e8f ? -1.f : s.kneeOver),
            static_cast<double>(s.wild),
            s.wildVert);
    }
}

// vr_agrunt_lean_info [clear]: the strafe lean (vr_agrunt_strafe_lean) by sideways speed since the last clear: its
// frames, their mean lean, its pelvis's roll by it and its chest's roll as solved (the upper body held aimed); then
// each armed humanoid's now.
void leanInfo_f()
{
    if (Cmd_Argc() > 1 && ZA_STRCMP(Cmd_Argv(1), "clear") == 0)
    {
        aglegsState.leanStats = LeanStats{};
        Con_Printf("vr_agrunt_lean_info: cleared\n");
        return;
    }
    const LeanStats& s = aglegsState.leanStats;
    for (int b = 0; b < leanBins; b++)
    {
        const float n = static_cast<float>(za::max(s.n[b], 1));
        Con_Printf(
            "aglean: sideways %d-%s u/s: %d frames, lean %.2f deg, pelvis roll %.2f deg, chest roll %.2f deg, "
            "pelvis yaw toward %.2f deg, chest yaw %.2f deg\n",
            b * 20,
            b == leanBins - 1 ? "up" : va("%d", b * 20 + 20),
            s.n[b],
            static_cast<double>(s.lean[b] / n),
            static_cast<double>(s.pelvis[b] / n),
            static_cast<double>(s.chest[b] / n),
            static_cast<double>(s.twist[b] / n),
            static_cast<double>(s.chestYaw[b] / n));
    }
    {
        // The strafe turn's verdict (vr_agrunt_test 87): at a strafe's speed (80 and up) the pelvis turned toward the
        // way it goes most of vr_agrunt_strafe_turn (its ease's lag aside), at every speed the chest's yaw within 2 deg.
        const int   top       = leanBins - 1;
        const float want      = za::clamp(vr_agrunt_strafe_turn.value, 0.f, 60.f);
        const float got       = s.twist[top] / static_cast<float>(za::max(s.n[top], 1));
        float       chestMost = 0.f;
        for (int b = 0; b < leanBins; b++)
        {
            chestMost = za::max(chestMost, za::abs(s.chestYaw[b] / static_cast<float>(za::max(s.n[b], 1))));
        }
        const bool ok = s.n[top] > 0 && got >= want * 0.7f && got <= want * 1.05f + 0.5f && chestMost <= 2.f;
        Con_Printf("aglean twist: vr_agrunt_strafe_turn %.1f, pelvis yaw toward at 80+ u/s %.2f, chest yaw at most %.2f: %s\n",
                   static_cast<double>(want),
                   static_cast<double>(got),
                   static_cast<double>(chestMost),
                   ok ? "PASS" : "FAIL");
    }
    for (const Lean& l : legPoses.get().leans)
    {
        if (l.ent > 0 && l.frame >= host_framecount - 2)
        {
            Con_Printf("aglean: ent %d: sideways %.1f u/s, lean %.2f deg, turn %.2f deg\n",
                       l.ent,
                       static_cast<double>(l.lat),
                       static_cast<double>(l.deg),
                       static_cast<double>(l.twist));
        }
    }
}

} // namespace

void qvr::aglegs::registerCommands()
{
    Cmd_AddCommand("vr_aglegs_info", info_f);
    Cmd_AddCommand("vr_agrunt_lean_info", leanInfo_f);
}
