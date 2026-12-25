// vr_agarms.cpp -- armed humanoids' arms posed and skinned (vr_agarms.hpp; archive/ROUND22.md, "Armed humanoids' arms:
// posed and skinned").

#include "vr_client_metrics.hpp"
#include <stdio.h>
#include "q_types.h"
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/mat3x3.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/matrix.hpp>
#include <glm/trigonometric.hpp>
#include <glm/gtc/quaternion.hpp>
#include "sys.h"
#include "common.h"
#include "mathlib.h"
#include "cmd.h"
#include "console.h"
#include "render.h"
#include "client.h"
#include "modelgen.h"
#include "gl_model.h"
#include "glquake.h"
#include "host.h"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "vr_alloccount.h"
#include "vr_backend.hpp"
#include "vr_ragdoll.hpp"
#include "vr_rigpose.hpp"
#include "vr_mdldequant.hpp"
#include "vr_agarms.hpp"
#include "vr_arm_skin.hpp"
#include "vr_client.hpp"
#include "vr_agbody.hpp"
#include "vr_agglitch.hpp"
#include "vr_agpose.hpp"
#include "vr_poselive.hpp"
#include "cvars/vr_cvars_agrunt.hpp"
#include "cvars/vr_cvars_misc_a.hpp"
#include "tunables/vr_tunables_misc_a.hpp"
#include "vr_geom_closest.hpp"
#include "vr_main.hpp"
#include "vr_portals.hpp"
#include "vr_tracy.h"
#include "vr_mem.hpp"
#include "vr_client_scene.hpp"

#include "Zancle/Base/Memcpy.hpp"
#include "Zancle/Base/Strncmp.hpp"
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
#include "Zancle/Math/Tan.hpp"
#include "Zancle/Trait/IsTriviallyCopyable.hpp"

#include "vr_jobs.hpp"
#include "vr_seat_ctx.hpp" // (vr_agarms_lod: the other seats' views)

using namespace qvr;
using namespace qvr::armskin;

namespace qvr::agarms
{
namespace
{
void batchFlush(); // (the arms' jobs: the queued solves run now; below)
} // namespace
} // namespace qvr::agarms

namespace
{

using geom::pi;
constexpr float clavicleFrom = 60.f; // ... lifted with the arm above this (degrees from hanging)
constexpr float clavicleFwd  = 30.f; // ... brought forward with a reach forward of the side by more than this (degrees)
constexpr glm::vec3 coneAxis{0.5f, 0.7f, -0.3f}; // the shoulder's range's middle (the left's; chest space)
constexpr float limitWeight = 30.f; // ... an elbow's cost of each radian past them squared (10 degrees: 0.9, a wrist's 55)
constexpr float armClearShare = 0.4f; // the upper arm kept this share of its skin's radius out of the torso
constexpr float armClearSlack = 0.5f; // ... still in by more than this (units) after its elbow's choice: its wrist turned out,
constexpr float armClearMost = 20.f; // ... at most this much (degrees)
constexpr float armClearHeldMost = 6.f; // ... a hand on a weapon or its grip at most this much (its grip kept: a tucked arm reads better)
constexpr float stretchEase = 0.12f; // seconds: the IK stretch's most eased to a new class's (Targets::stretch)
constexpr float reachMost = 0.97f; // a wrist within this share of the arm's length of its shoulder (straighter: snapping)
constexpr float elbowMost  = 155.f; // degrees: an elbow's most bend
constexpr float onIn       = 0.12f; // seconds: posed arms easing in from the animation's
constexpr float onOut      = 0.2f;  // ... and back out (a death, a stale pose)
constexpr int   numSamples = 36;    // the elbow's places tried round its circle
// All arms use the same initial circle. Only the subsequent refinement angles vary.
struct Circle
{
    glm::vec2 sample[numSamples];
    Circle()
    {
        for (int i = 0; i < numSamples; ++i)
        {
            const float phi = 2.f * pi * static_cast<float>(i) / static_cast<float>(numSamples);
            sample[i]       = {za::cos(phi), za::sin(phi)};
        }
    }
};
const Circle elbowCircle;

constexpr glm::vec3 hangDir{0.3f, 0.15f, -1.f}; // a free arm's wrist from its shoulder (chest space; the left's, y mirrored)
constexpr float hangOut = 0.35f;                // ... its y (the rest pose's upper arms' 18 degrees out)
constexpr glm::vec3 elbowPref{-0.3f, 0.45f, -1.f}; // an elbow's way from its shoulder: down, out, a little back (the left's)
// The natural arm solve (rigauto1, solveArmOnce): its
constexpr float natRefArm = 16.f; // the unit costs (shoulder, last place, body) made for this arm (upper + forearm); each scaled to its own
constexpr float natWrist = 0.5f; // the wrist's comfort weighed this much (1 before: the elbow swung to line the forearm up),
constexpr float natWristFree = 0.26f; // ... free within this (radians, 15 degrees: the wrist flexes first)
constexpr float natWristHard = 4.f; // ... and this much past natWristAt of its most or of a second grip's (vr_agarms_wrist,
constexpr float natWristAt = 0.75f; // ... the hand let go past it), the lesser: the elbow turns, not the gun or the grip
constexpr float natPole      = 1.f;  // the preferred elbow's weight (0.5 before)
constexpr float natOutHigh   = 0.8f; // the elbow's way out: more with the hand at the shoulder's height or above,
constexpr float natOutAcross = 0.6f; // ... more with it across the body,
constexpr float natTuck      = 0.6f; // ... this share less with the hand close in (a pistol's, a close hold's: tucked)
constexpr float natComfort = 0.82f; // a comfortable reach: this share of the arm; past it the clavicle helps (to reachMost wholly)
constexpr float natClavBack = 0.5f; // its retraction and depression at most this share of vr_agarms_clavicle_most
// (rigauto1b)
constexpr float natBendAt = 0.9f; // the hand's whole bend (its twist left too) hard past this share of a second grip's
                                  // let-go bend (vr_agarms_wrist + natWristFree) or its most, the lesser
constexpr float natSkinShare = 0.8f; // the upper arm's lower half kept this share of its skin's radius out of the torso,
constexpr float natSkinWeight = 3.f; // ... the body's cost this many times (the bone's line alone let the skin in)
// (solveArm's retry: its inner skin's depth weighed vr_agarms_skin_retry_weight times bodyWeight: skinretry2)
constexpr float bodyClear = 0.5f; // the arms kept this clear of the body's proxies (units),
constexpr float bodyWeight = 0.3f; // ... the elbow's cost of each unit in squared (a unit in: as much as 30 degrees of wrist)
constexpr float handClear = 1.0f; // ... a hand (its wrist and grip) pushed out to this clear of them
constexpr float secondSlack = 0.05f; // vr_agarms_second_hold: a second grip held is let go only this share of the arm further,
constexpr float secondBendSlack = 15.f; // ... or its wrist bent this much (degrees) past where it is taken
constexpr float authoredWristMore = 10.f; // the authored rig's wrist (its forearm to the wrist, the hand a bone) bends this
                                          // much more onto a second grip (its forearm takes half the twist: vr_rig2_forearm_twist)
constexpr float jumpEase = 2.f; // a goal's wrist jumping more than this (its second difference on the chest, units at 90 Hz)
constexpr float jumpEaseRate  = 100.f; // ... eased into over its size over this (seconds: units / this),
constexpr float jumpEaseLeast = 0.06f; // ... at least (a kick stays crisp)
constexpr float jumpEaseMost  = 0.25f; // ... at most
constexpr float strikeWrist = 1.f; // Targets::strike: the share of the wrist's turn back left out (1: its weapon's turn the goal's)
constexpr float secondDwell = 0.5f; // ... nor taken or let go again within this (seconds)
constexpr float secondEase = 0.25f; // ... taken and let go over this (seconds; the hand round the shoulder, not through the body)
constexpr float reachFar  = 1.6f;  // a weapon lying this many arm's lengths off: the hand hanging,
constexpr float reachNear = 1.15f; // ... this near: reaching for it wholly

constexpr int maxEnts  = rigpose::maxArmedPosed;
constexpr int maxBatch = 64;      // the jobs' solves queued at once (one more: solved in place)
constexpr float lodRadius = 40.f; // vr_agarms_lod: an armed humanoid's size round its origin (units: its weapon held out)
constexpr int   lodEveryMost = 30;   // ... solved at least every this many frames
constexpr float lodStill     = 0.3f; // ... reused only while its hands and elbows moved less than this a frame (units)
                                     // between its last solves (on its chest; a held one's hand on its weapon's target)
constexpr int errTags = 1024;
// (meleesmooth) The elbow's place round its circle: the best of numSamples, then this many steps of a golden-section
// search between its neighbours and the parabola through the last three: the samples' own parabola put it up to 6
// degrees elsewhere from one frame to the next where a cost has a corner (the body's, a limit's), 0.5-0.7 units of
// elbow, and the turn out of the torso and the wrist's limit made a unit or two of hand and weapon of it.
constexpr int elbowRefine = 5;
constexpr float armInBand = 0.5f; // the turn out of the torso: by its inner skin's vertices within this of the deepest (units)
#ifndef QVR_NO_TESTS
int oldWaysBits = 0; // seat-shared: agarms::setOldWays (the arms' motion test's before: every seat's humanoids alike)
#else
constexpr int oldWaysBits = 0;
#endif

// (meleesmooth) The wrist's turn out of the torso changes at most this fast (radians a second:
// a twelve-unit reach's wrist 6 units a second). Its upper arm's skin crossing into the torso between two frames
// took the hand, and its weapon, 0.7-1.1 units at once, and back as it left: the running knight's shaking hand.
constexpr float clearRate = 0.5f;


struct Err
{
    int       n{0};
    float     gap{0.f};     // the joints' gaps (units; 0 by construction)
    float     handRms{0.f}; // the hands' edges against rest (sum of squared ratio - 1, for the rms), most
    float     handMost{0.f};
    float     armLong{1.f}; // any arm edge's most stretch, most squash (ratios)
    float     armShort{1.f};
    float     grow{0.f};                                 // ... the most an edge grew (units: a flap)
    float     torso{0.f};                                // the elbows and forearms inside the torso (units)
    float     miss[2]{0.f, 0.f};                         // the hands' grips off their goals (reach)
    glm::vec3 missBy[2]{glm::vec3{0.f}, glm::vec3{0.f}}; // ... the most's way (model space; adposekind's retarget)
    float     second{0.f};                               // the off hand off its second grip
    float     slid{0.f}; // ... slid back along the weapon from its hotspot (out of its reach)
    float     bend{0.f}; // the wrists' bend (degrees; the right, the left: bendL)
    float     bendL{0.f};
    int       held2{0}; // frames the off hand held the second grip (of those wanting it)
    int       want2{0};
    int       worst[2]{-1, -1}; // the most stretched arm edge's vertices
};

struct Ent
{
    int             ent{0};
    const qmodel_t* model{nullptr};
    int             frame{-1};     // host_framecount solved on
    int             easeFrame{-1}; // ... eased on
    double          time{0.0};
    float           on{0.f};
    float           lastUs{0.f}; // its last solve's time (us; solveFinish): batchFlush runs the longest first
    rigpose::Rigid  bones[agarms::numBones];
    int             rigBone[agarms::numBones]{-1, -1, -1, -1, -1, -1}; // ... the rig's bone each is (drawnArmBone)
    // A ragdoll made from these arms (drawnArmBone): each hand's turn on its forearm then (a rig with no hand bone: the
    // ragdoll's hand is its forearm's, ragdollWrist), until it is posed again.
    bool           ragArms{false};
    rigpose::Rigid ragWrist[2];
    rigpose::Rigid chest;   // the chest as drawn (rest -> now): the shoulders' blend
    rigpose::Rigid clav[2]; // each clavicle as drawn (rest -> now; vr_agarms_clavicle: the chest's when none)
    glm::vec3      elbow[2]{glm::vec3{0.f}, glm::vec3{0.f}}; // the last elbows (chest space, from the shoulder)
    bool           haveElbow[2]{false, false};
    float          retryShare[2]{0.f, 0.f}; // (skinretry2: each arm's skin retry share last solve: eased in and out)
    // (meleesmooth: each wrist's turn out of the torso last solve, radians about this axis on the chest: its change a
    // frame at most clearRate's, solveArmTurnOut)
    float     clearTurn[2]{0.f, 0.f};
    glm::vec3 clearAxis[2]{glm::vec3{0.f}, glm::vec3{0.f}};
    // (... and where each hand's goal was from its shoulder then, a direction on the chest: the turn may change by the
    // goal's own turn about the shoulder on top of clearRate's, so a pose that changes is followed at its own speed)
    glm::vec3      clearDir[2]{glm::vec3{0.f}, glm::vec3{0.f}};
    rigpose::Rigid left; // the off hand's grip frame wanted, eased (its goal changing)
    bool           haveLeft{false};
    bool           held2{false}; // vr_agarms_second_hold: the second grip held (its hysteresis),
    float          grip2w{0.f};  // ... its share eased in and out
    double         held2At{0.0}; // ... when it last changed
    rigpose::Rigid grip2Rel;     // ... the off hand on it last (chest space): let go by QC, eased out from there
    bool           haveGrip2{false};
    // A jump eased: each hand's goal's wrist on the chest (the last two), its drawn hand on the chest, its ease
    rigpose::Rigid drawnRel[2];
    bool           haveDrawn[2]{false, false};
    // drawnHandFromHead: each drawn hand less its head's middle (model space), the frame it was drawn in (-1 none)
    glm::vec3      handHead[2]{glm::vec3{0.f}, glm::vec3{0.f}};
    glm::vec3      headAt{0.f}; // (its head's middle then: drawnHead)
    int            handHeadFrame{-1};
    glm::vec3      relW[2][2]{{glm::vec3{0.f}, glm::vec3{0.f}}, {glm::vec3{0.f}, glm::vec3{0.f}}};
    int            relN[2]{0, 0};
    rigpose::Rigid easeFrom[2];
    float          easeT[2]{0.f, 0.f}, easeDur[2]{0.f, 0.f};
    int            leftMode{-1}; // its goal's kind (Goal, 3 the second grip, 4 a cup) and since when
    double         leftModeAt{0.0};
    float          stretchMost{1.f};     // the IK stretch it may use (Targets::stretch eased: stretchEase)
    float          stretch[2]{1.f, 1.f}; // ... each arm's as drawn (the skin's: rows, skinned)
    // vr_agarms_warm: each free hand's or fist's forearm turn last solved (on the chest) and its goal then: the next
    // solve's refinement starts there (warm), not from the goal's turn
    glm::quat foreRel[2]{glm::quat{1.f, 0.f, 0.f, 0.f}, glm::quat{1.f, 0.f, 0.f, 0.f}};
    int       foreGoal[2]{-1, -1};
    // The off hand's slide along the gun to its reach last frame: the whole-unit step it stopped at,
    // the bisection's 7 choices (bits, the first highest; -1 none yet): tried first
    int slideK{0};
    int slideBits{-1};
};

// vr_agarms_lod: an Ent's last solve (State::lods, by its Ent's index; not in the Live tape's state: its subject is
// solved every frame), carried by its chest (its weapons by their targets) on the frames that reuse it (lodReuse):
// whose, what it placed, its clavicles, its targets' weapon frames and shape (a change solves at once), when.
struct Lod
{
    int             ent{0};
    const qmodel_t* model{nullptr};
    agarms::Placed  solved;
    rigpose::Rigid  solvedClav[2];
    rigpose::Rigid  solvedTarget[2];
    int             solvedShape{-1};
    int             solvedFrame{-1};
    bool settled{false}; // ... nothing easing in it (a jump's ease, a grip taken or let go, the off hand's goal, the
                         // stretch, the arms easing in), its hands and elbows still (lodStill): only then reused
    glm::vec3 still[4]{glm::vec3{0.f}, glm::vec3{0.f}, glm::vec3{0.f}, glm::vec3{0.f}}; // ... their places then (still's)
    bool haveStill{false};
    // ... the jump ease's samples (Ent::relW) taken at uneven times (frames reused between): the last one's spacing
    bool  reusedSince{false};
    bool  reusedBefore{false};
    float relDt{0.f};
    // vr_agarms_cost's jerk: its drawn right hand (model space) on the last frames it was drawn far off, how many
    glm::vec3 jerkHand[2]{glm::vec3{0.f}, glm::vec3{0.f}};
    int       jerkN{0};
    int       jerkFrame{-1};
};


struct LodView
{
    int       frame{-1};
    int       n{1};
    glm::vec3 org[seat::maxSeats]{};
    glm::vec3 fw[seat::maxSeats]{};
    float half{pi}; // in view within this angle of its forward (radians: the eyes' widest corner, their cant, the margin)
    bool all{true}; // every one counts as in view (views through teleporters drawn, or no view yet)
};
struct ArmPoses
{
    LodView lodView;
    Ent     ents[maxEnts];
    Lod     lods[maxEnts]; // (each ents[]'s)
};
mem::ClientScene<ArmPoses> armPoses{"agarms"};
struct ArmMeasurements
{
    Err    errs[errTags];
    Err    total;
    double costUs{0.0}; // vr_agarms_cost: the solves' time since it last printed, their count
    int    costN{0};
    int    reusedN{0}; // ... and the frames a solve was reused instead (vr_agarms_lod): in view, out of it;
    int    reusedUnseenN{0};
    int    nearN{0}; // ... solved near, far on its turn
    int    turnN{0};
    int    noRoom{0};    // solves given up: every place of ents[] taken (vr_agrunt_armpose_check)
    double jerkSum{0.0}; // ... the far ones' drawn right hands' change of step a frame (units; with the setting or not)
    float  jerkMost{0.f};
    int    jerkN{0};
    int    jerkOver{0}; // ... over a unit
    // the arms' jobs: the solves made on the job threads, in how many batches, the main thread's time in them (us)
    int    batchedN{0}, batchRuns{0};
    double batchUs{0.0};
    // vr_agarms_hash: every solve's and reuse's result (Placed's places and turns, bit for bit) since the last reset,
    // in the order they were made; the ARMPOSE messages' bytes as the client read them (hashMessage): two runs compared
    unsigned long long hash{0};
    int                hashN{0};
    unsigned long long msgHash{14695981039346656037ull};
    int                msgN{0};
};
mem::ClientMetrics<ArmMeasurements> state;


// vr_agarms_hash: `n` bytes at `p` into hash `h` (FNV-1a).
void hashBytes(unsigned long long& h, const void* p, int n)
{
    const auto* b = static_cast<const unsigned char*>(p);
    for (int i = 0; i < n; i++)
    {
        h = (h ^ b[i]) * 1099511628211ull;
    }
}

// vr_agarms_hash: a result's places and turns (the floats only: no padding read) and whose, hashed, added to the sum
// (the same sum in any order: the arms' jobs takes its results after the frame's reuses).
void hashPlaced(const agarms::Placed& o, int num)
{
    unsigned long long h = 14695981039346656037ull;
    hashBytes(h, &num, sizeof(num));
    hashBytes(h, &host_framecount, sizeof(host_framecount));
    const auto rigid = [&h](const rigpose::Rigid& r)
    {
        hashBytes(h, &r.rot, sizeof(r.rot));
        hashBytes(h, &r.pos, sizeof(r.pos));
    };
    for (int s = 0; s < 2; s++)
    {
        const unsigned char on = o.on[s] ? 1 : 0;
        hashBytes(h, &on, 1);
        rigid(o.weapon[s]);
        rigid(o.hand[s]);
        rigid(o.upperM[s]);
        rigid(o.foreM[s]);
        rigid(o.handM[s]);
        hashBytes(h, &o.elbow[s], sizeof(o.elbow[s]));
    }
    state.hash += h;
    state.hashN++;
}


// Between hand motions `a` and `b` (rest -> now) by `w`: their wrists (the rest wrist `W` under each) round the
// shoulder `S` (their ways from it turned, their distances blended: a path about the body, not straight through it),
// the hands' turns slerped.
[[nodiscard]] rigpose::Rigid blendAbout(const glm::vec3&      S,
                                        const glm::vec3&      W,
                                        const rigpose::Rigid& a,
                                        const rigpose::Rigid& b,
                                        float                 w)
{
    if (w <= 0.f)
    {
        return a;
    }
    if (w >= 1.f)
    {
        return b;
    }
    const glm::vec3 wa = rigpose::apply(a, W) - S, wb = rigpose::apply(b, W) - S;
    const float     la = glm::length(wa), lb = glm::length(wb);
    const glm::vec3 da = norm(wa, glm::vec3{1.f, 0.f, 0.f}), db = norm(wb, da);
    const float     th = za::acos(za::clamp(glm::dot(da, db), -1.f, 1.f));
    const glm::vec3 d  = th < 1e-3f ? norm(da + (db - da) * w, da)
                                    : (za::sin((1.f - w) * th) * da + za::sin(w * th) * db) / za::sin(th);
    rigpose::Rigid  r;
    r.rot = glm::normalize(glm::slerp(a.rot, b.rot, w));
    r.pos = S + d * (la + (lb - la) * w) - r.rot * W;
    return r;
}


// Hand motion `H` (rest -> now; `grip` its grip frame on the hand) with its grip frame moved by `by.pos` and turned by
// `by.rot` about its grip point, both in the axes `axes` (model space: the identity; a weapon's frame: its turn).
[[nodiscard]] rigpose::Rigid gripMoved(const rigpose::Rigid& H,
                                       const rigpose::Rigid& grip,
                                       const glm::quat&      axes,
                                       const rigpose::Rigid& by)
{
    const rigpose::Rigid G = compose(H, grip);
    rigpose::Rigid       G2;
    G2.pos = G.pos + axes * by.pos;
    G2.rot = glm::normalize(axes * by.rot * glm::inverse(axes) * G.rot);
    return compose(G2, inverse(grip));
}

// A frame (x forward, z up) as a turn.
[[nodiscard]] glm::quat frameRot(const glm::vec3& fw, const glm::vec3& upHint)
{
    const glm::vec3 x = norm(fw, glm::vec3{1.f, 0.f, 0.f});
    glm::vec3       z = upHint - x * glm::dot(upHint, x);
    z = glm::length(z) > 1e-4f ? glm::normalize(z)
                               : norm(glm::cross(x, glm::vec3{0.f, 1.f, 0.f}), glm::vec3{0.f, 0.f, 1.f});
    const glm::vec3 y = glm::cross(z, x);
    return glm::normalize(glm::quat_cast(glm::mat3{x, y, z}));
}

// The turn taking frame (a, b) to (c, d): a, c the main axes, b, d hints across them.
[[nodiscard]] glm::quat alignRot(const glm::vec3& a, const glm::vec3& b, const glm::vec3& c, const glm::vec3& d)
{
    return glm::normalize(frameRot(c, d) * glm::inverse(frameRot(a, b)));
}

[[nodiscard]] float angleDeg(const glm::quat& q)
{
    const glm::quat t = q.w < 0.f ? -q : q;
    return 2.f * za::atan2(za::sqrt(t.x * t.x + t.y * t.y + t.z * t.z), t.w) * (180.f / pi);
}

// q's twist about `axis` (radians, signed).
[[nodiscard]] float twistAbout(const glm::quat& q, const glm::vec3& axis)
{
    const glm::vec3 v{q.x, q.y, q.z};
    const float     p = glm::dot(v, axis);
    float           a = 2.f * za::atan2(p, q.w);
    if (a > pi)
    {
        a -= 2.f * pi;
    }
    if (a < -pi)
    {
        a += 2.f * pi;
    }
    return a;
}

// A row's body share and frame share (its y: 2 * round(frame share * 1000) + body share).
[[nodiscard]] float frameShare(const glm::vec4& row)
{
    return row.x < 0.5f ? 1.f : za::floor(row.y * 0.5f) * 0.001f;
}

[[nodiscard]] Ent* entOf(int ent, bool make)
{
    Ent* free = nullptr;
    for (Ent& s : armPoses.get().ents)
    {
        if (s.ent == ent)
        {
            return &s;
        }
        if (!free && (s.ent == 0 || s.time < cl.time - 1.0 || s.time > cl.time + 1.0))
        {
            free = &s;
        }
    }
    if (!make || !free)
    {
        state.noRoom += make ? 1 : 0;
        return nullptr;
    }
    *free     = Ent{};
    free->ent = ent;
    return free;
}

// vr_agarms_lod: `st`'s last solve's (none: ent 0, after its Ent was taken by another).
[[nodiscard]] Lod& lodOf(const Ent& st)
{
    return armPoses.get().lods[&st - armPoses.get().ents];
}

// The chest as drawn: rest (pose 0) -> model space now.
[[nodiscard]] rigpose::Rigid chestNow(const ragdoll::Rig& rig, int chest, const rigpose::Rigid* posed, const rigpose::Rigid* kick)
{
    rigpose::Rigid c = compose(posed[chest], inverse(rigpose::key(rig, 0, chest)));
    return kick ? compose(kick[chest], c) : c;
}

// vr_agarms_lod: the shape of `t` (each hand's goal, the off hand's grip or cup, the pose keys' off hand, a reach, the
// Rig Studio's hands): a solve reused only while it is the same.
[[nodiscard]] int shapeOf(const agarms::Targets& t)
{
    return static_cast<int>(t.goal[0]) | static_cast<int>(t.goal[1]) << 2 | (t.second ? 16 : 0) | (t.cup ? 32 : 0) |
           (t.offKeyed ? 64 : 0) | (t.keyGun ? 128 : 0) | (t.reaching ? 256 : 0) | (t.fk[0] ? 512 : 0) |
           (t.fk[1] ? 1024 : 0);
}

// vr_agarms_lod: the views the armed humanoids are seen from this frame (the current seat's: r_refdef, the last drawn;
// in splitscreen each other seat's as it left it: its arms are posed once for every seat (seat-shared), so the
// nearest seat's view decides how often, and any seat's view whether it is in view), made once a frame.
void lodViewNow()
{
    LodView& v = armPoses.get().lodView;
    if (v.frame == host_framecount)
    {
        return;
    }
    v.frame = host_framecount;
    v.n     = 0;
    // (each eye's widest corner off its own forward, the eyes' turn apart (a canted headset's), the flat views')
    const auto corner = [](float x, float y) { return za::atan2(za::sqrt(x * x + y * y), 1.f); };
    float      widest = 0.f;
    bool       none   = false;
    seat::forEachRenderView([&](int, const refdef_t& rd)
    {
        vec3_t f, r, u, angles{rd.viewangles[0], rd.viewangles[1], rd.viewangles[2]};
        AngleVectors(angles, f, r, u);
        v.org[v.n] = geom::vec(rd.vieworg);
        v.fw[v.n]  = geom::vec(f);
        none       = none || glm::length(v.org[v.n]) <= 0.f;
        widest     = za::max(widest, corner(za::tan(rd.fov_x * (pi / 360.f)), za::tan(rd.fov_y * (pi / 360.f))));
        v.n++;
    });
    const FrameState& fs = frameState();
    for (const EyeView& eye : fs.eyes)
    {
        const float x = za::max(za::abs(za::tan(eye.fov.left)), za::abs(za::tan(eye.fov.right)));
        const float y = za::max(za::abs(za::tan(eye.fov.up)), za::abs(za::tan(eye.fov.down)));
        widest        = za::max(widest, corner(x, y));
    }
    const float dq   = za::abs(glm::dot(fs.eyes[0].pose.orientation, fs.eyes[1].pose.orientation));
    const float cant = za::acos(
        za::min(1.f, dq)); // (half the eyes' angle apart: a quaternion's dot is its half angle's cosine)
    v.half = za::min(pi, widest + cant + za::max(vr_agarms_lod_margin.value, 0.f) * (pi / 180.f));
    v.all  = portals::viewCount(0) > 0 || none;
}

// vr_agarms_lod: one at `at` as the views see it: `dist` from the nearest, and whether it is in any of them (its middle
// within the eyes' views and the margin, lodRadius round it).
void lodSight(const glm::vec3& at, float& dist, bool& seen)
{
    lodViewNow();
    const auto& lodView = armPoses.get().lodView;
    dist                = 1e30f;
    seen                = lodView.all;
    for (int i = 0; i < lodView.n; i++)
    {
        const glm::vec3 to = at - lodView.org[i];
        const float     d  = glm::length(to);
        dist               = za::min(dist, d);
        if (!seen)
        {
            const float off   = za::acos(za::clamp(glm::dot(to / za::max(d, 1e-3f), lodView.fw[i]), -1.f, 1.f));
            const float round = za::atan2(lodRadius, za::max(d, 1e-3f));
            seen              = off - round <= lodView.half;
        }
    }
}

// vr_agarms_cost's jerk: `e`'s drawn right hand (`out`) noted when it is far off (past vr_agarms_lod_near): the change
// of its step from the last frame's (model space, units), with vr_agarms_lod on or off alike (a reused solve's pop shows).
void noteJerk(Lod& lod, const entity_t* e, const agarms::Placed& out)
{
    float dist = 0.f;
    bool  seen = false;
    lodSight(geom::vec(e->origin), dist, seen);
    if (dist <= za::max(vr_agarms_lod_near.value, 0.f) || !seen)
    {
        lod.jerkN = 0; // (near, or out of view: not measured)
        return;
    }
    if (lod.jerkFrame != host_framecount - 1)
    {
        lod.jerkN = 0;
    }
    lod.jerkFrame     = host_framecount;
    const glm::vec3 h = out.hand[0].pos;
    if (lod.jerkN >= 2)
    {
        const float j = glm::length(h - 2.f * lod.jerkHand[0] + lod.jerkHand[1]);
        state.jerkSum += j;
        state.jerkMost = za::max(state.jerkMost, j);
        state.jerkN++;
        state.jerkOver += j > 1.f ? 1 : 0;
    }
    lod.jerkHand[1] = lod.jerkHand[0];
    lod.jerkHand[0] = h;
    lod.jerkN       = za::min(lod.jerkN + 1, 2);
}

struct ArmOut
{
    rigpose::Rigid U, F, H;
    float          miss{0.f};   // the wrist's goal out of reach (units it was brought in)
    glm::vec3      missBy{0.f}; // ... the way it was brought (model space: where the wrist went less its goal)
    float          bend{0.f};   // the wrist's bend wanted (degrees)
    float          turned{0.f}; // ... past its most: the hand turned back by this (degrees)
    glm::vec3      elbow{0.f};
    float poleOff{0.f}; // its elbow off its pole (degrees), the cost that most held it (agarms::Limit), held by the rate
    int            poleWhy{0};
    bool           rated{false};
    rigpose::Rigid K;      // its clavicle (rest -> now; the chest's with vr_agarms_clavicle 0)
    glm::vec3      S{0.f}; // its shoulder joint now (on the clavicle)
    float swing{0.f}; // its upper arm's angle off its shoulder's cone's axis, its twist from its rest pose's (degrees,
    float twist{0.f}; // ... either way)
    float limited{0.f};     // its wrist brought towards its shoulder's cone (units: out of reach within its limits)
    float tooNear{0.f};     // (rigsolve3: of miss, its wrist moved out from nearer its shoulder than its elbow folds)
    float armIn{0.f};       // its upper arm still in the torso (units past its clearance), the way out,
    glm::vec3 armPush{0.f}; // ... how far from the shoulder that is (units)
    float     armAt{0.f};
    int       armPart{-1}; // (vr_agrunt_ik_debug 6: the proxy its deepest vertex is in, agbody::Part, and where)
    glm::vec3 armWhere{0.f};
    float     cleared{0.f}; // ... its wrist turned out of it (units)
    glm::vec3 W{0.f};       // its wrist as solved
    float     stretch{1.f}; // the IK stretch used (Limits::stretchMost: its upper arm and forearm lengthened by it)
    // (vr_agrunt_ik_debug 7: the elbow's costs where it went and on its pole (wrist, pole, shoulder, last place, body,
    // limit), the elbow's height over its shoulder on the chest's up at each (units))
    float dbgAt[6]{}, dbgPole[6]{};
    float dbgUpAt{0.f}, dbgUpPole{0.f};
    // (skinretry, solveArm: 0 its upper arm clear (no retry), 1 retried with its inner skin weighed but the first elbow
    // kept, 2 the retry's elbow taken)
    int       skinRetry{0};
    float     retryShare{0.f}; // (skinretry2: the skin retry's share used, eased in and out: solveArm)
    float     clearTurn{0.f};  // (meleesmooth: its wrist's turn out of the torso, radians, and its axis on the chest)
    glm::vec3 clearAxis{0.f};
    glm::vec3 clearDir{0.f}; // (... its hand's goal from the shoulder, a direction on the chest: solveArm)
};

// The robust solve's limits each frame (archive/ROUND22.md, "Armed humanoids in motion"): the body's proxies the elbow keeps out
// of (null: none), how far the elbow may swing round its reach line since its last place (radians; 0: anywhere).
struct Limits
{
    const agbody::Posed* body{nullptr};
    float                maxStep{0.f};
    float                twistShare{0.5f}; // the forearm's share of the hand's twist (Skin's)
    float                wristMore{0.f};   // degrees its wrist bends past vr_agarms_wrist_most (Skin's)
    float                clavShare{0.f};   // vr_agarms_clavicle, _most (degrees)
    float                clavMost{0.f};
    bool                 limits{false}; // the shoulder's cone and twist (radians) kept
    float                cone{0.f}, twistMost{0.f};
    const glm::vec3*     rest{nullptr};
    bool                 clearWrist{
        true}; // ... its wrist turned out of the torso, at most clearMost degrees (a hand on a weapon or a grip: less)
    float clearMost{armClearMost};
    float stretchMost{1.f}; // the IK stretch (agpose::stretch, eased): the arm lengthened up to this to reach its goal
    // (the settings the solve reads, taken when a Limits is made, on the main thread: a solve on a job thread reads no
    // cvar)
    float poleKey{vr_agarms_pole_key.value};
    float wristMost{vr_agarms_wrist_most.value};
    float second{vr_agarms_second.value};
    float wrist{vr_agarms_wrist.value};
    float debug{vr_agrunt_ik_debug.value};
    bool  skinCost{false}; // (rigauto1b, solveArm's retry: its upper arm's inner skin weighed, as arm_clear tests it)
    // (skinretry2: the retry's inner skin weighed this many times bodyWeight, its pole this much
    // more (times natPole), both eased in over this many units of the skin in past the slack; retryShare that ease now;
    // noPrevCost: the elbow's last place still rate-limits it but costs nothing to leave (one resting place, no jumps))
    float retryWeight{vr_agarms_skin_retry_weight.value};
    float retryPole{vr_agarms_skin_retry_pole.value};
    float retryEase{vr_agarms_skin_retry_ease.value};
    float retryShare{1.f};
    float retryStep{1.f}; // (... that share's change at most this frame, from each arm's last: solvePrepare)
    float retryLast[2]{0.f, 0.f};
    // (meleesmooth: the wrist's turn out of the torso: each arm's last and its axis on the chest, its change at most
    // this a frame: solvePrepare)
    float     clearStep{10.f};
    float     clearLast[2]{0.f, 0.f};
    glm::vec3 clearAxis[2]{glm::vec3{0.f}, glm::vec3{0.f}};
    glm::vec3 clearDir[2]{glm::vec3{0.f}, glm::vec3{0.f}}; // (each hand's goal from its shoulder last solve; zero: none)
    bool noPrevCost{false};
    // The global relaxation (his words 2026-11-30, dazzle item 4: "all the IK constraints and rigs should be relaxed a
    // little bit for every armed humanoid"; archive/ROUND26.md "dazzle6"): vr_agarms_relax widens every joint's range
    // (the shoulder's cone and twist and the clavicle's, solvePrepare; the wrist's most here), vr_agarms_soft the share
    // of a limit's pull off the goal left out (0 as before, 1 the hand on its goal whatever its limits: only the
    // elbow's choice keeps them).
    float relax{za::clamp(vr_agarms_relax.value, 1.f, 3.f)};
    float soft{za::clamp(vr_agarms_soft.value, 0.f, 1.f)};
    // The gun hand's (side 0) wrist softness while it holds its aim (Targets::aimHold: the dazzle shield; dazzle6): its
    // weapon stays on its target past the wrist's most by this share.
    float gunSoft{0.f};
};

// The shoulder's cone's axis now (model space): its range's middle on clavicle turn `kq`.
[[nodiscard]] glm::vec3 coneAxisNow(int s, const glm::quat& kq)
{
    return kq * glm::normalize(glm::vec3{coneAxis.x, coneAxis.y * (s == 0 ? -1.f : 1.f), coneAxis.z});
}

// How far upper arm turn `U` (rest -> now) is past the shoulder's cone and twist limit on clavicle turn `kq` (radians;
// with cone and twistMost 0 the raw angles).
void shoulderPast(const Side& sd, int s, const glm::quat& kq, const glm::quat& U, float cone, float twistMost, float& swing, float& twist)
{
    const glm::vec3 u0 = glm::normalize(sd.E - sd.S);
    const glm::vec3 u1 = U * u0;
    swing              = za::max(0.f, za::acos(za::clamp(glm::dot(u1, coneAxisNow(s, kq)), -1.f, 1.f)) - cone);
    twist              = za::max(0.f, za::abs(twistAbout(glm::inverse(kq) * U, u0)) - twistMost);
}

// One arm (rest side `sd`, its shoulder `S1` now, the chest's turn `cq`) to the hand motion `H` (rest -> now: its wrist
// goes where H takes the rest wrist), its elbow chosen round its circle; `prevElbow` the last (chest space), `pole` a
// strike's wanted pole (its length its share).
ArmOut solveArmOnce(const Side&      sd,
                    int              s,
                    const glm::vec3& S0,
                    const glm::quat& cq,
                    rigpose::Rigid   H,
                    const glm::vec3* prevElbow,
                    const glm::vec3& pole,
                    const Limits&    lim = Limits{})
{
    ArmOut      o;
    float       a = sd.Lu, b = sd.Lf; // (the IK stretch lengthens both below)
    const float sideSign = s == 0 ? -1.f : 1.f;
    // The clavicle (vr_agarms_clavicle): turned up and forward about its pivot by a share of the arm's lift above level
    // and of its reach ahead of its side (towards the wrist wanted), at most vr_agarms_clavicle_most; the shoulder
    // joint on it (`S0` its place on the chest).
    {
        glm::quat rl{1.f, 0.f, 0.f, 0.f};
        if (lim.clavShare > 0.f)
        {
            const glm::vec3 dc = glm::inverse(cq) * norm(rigpose::apply(H, sd.W) - S0, cq * glm::vec3{1.f, 0.f, 0.f});
            const float lift = za::atan2(dc.z, za::sqrt(dc.x * dc.x + dc.y * dc.y)) * (180.f / pi) + 90.f; // (from hanging)
            const float ahead = za::atan2(dc.x, dc.y * sideSign) * (180.f / pi); // (0 out to its side, 90 ahead, 180 across)
            float up = za::min(lim.clavMost, lim.clavShare * za::max(0.f, lift - clavicleFrom));
            float fwd = za::min(lim.clavMost, lim.clavShare * za::max(0.f, ahead - clavicleFwd) * (1.f - za::abs(dc.z)));
            {
                // The natural solve (rigauto1): past a comfortable reach (natComfort of the arm, wholly at reachMost)
                // the shoulder girdle brings the shoulder toward the wrist: up for a high one, forward for one ahead or
                // across, back for one behind, down for one far below (those two by at most natClavBack of the most)
                const float r   = glm::length(rigpose::apply(H, sd.W) - S0) / (a + b);
                const float ex  = za::clamp((r - natComfort) / (reachMost - natComfort), 0.f, 1.5f);
                const float out = dc.y * sideSign; // (+ out to its side, - across the body)
                up += lim.clavMost * ex * za::max(0.f, dc.z);
                up -= natClavBack * lim.clavMost * ex * za::max(0.f, -dc.z - 0.5f) * 2.f;
                fwd += lim.clavMost * ex * za::max(0.f, dc.x + 0.5f * za::max(0.f, -out));
                fwd -= natClavBack * lim.clavMost * ex * za::max(0.f, -dc.x);
                up  = za::clamp(up, -natClavBack * lim.clavMost, lim.clavMost);
                fwd = za::clamp(fwd, -natClavBack * lim.clavMost, lim.clavMost);
            }
            rl = glm::angleAxis(-sideSign * fwd * (pi / 180.f), glm::vec3{0.f, 0.f, 1.f}) *
                 glm::angleAxis(sideSign * up * (pi / 180.f), glm::vec3{1.f, 0.f, 0.f});
        }
        o.K.rot = glm::normalize(cq * rl);
        o.K.pos = S0 - cq * sd.S + cq * (sd.K - rl * sd.K);
    }
    const glm::vec3 S1 = rigpose::apply(o.K, sd.S);
    o.S                = S1;
    glm::vec3 W1       = rigpose::apply(H, sd.W);
    if (lim.stretchMost > 1.f)
    {
        // The IK stretch (agpose::stretch): a wrist past the arm's reach lengthens its upper arm and forearm alike, as far
        // as it needs and at most stretchMost (in reach: none); the elbow's circle and the bones below on those lengths.
        o.stretch = za::clamp(glm::length(W1 - S1) / (reachMost * (a + b)), 1.f, lim.stretchMost);
        a *= o.stretch;
        b *= o.stretch;
    }
    // Reach: the wrist brought within it (the hand and its weapon with it).
    const float most = reachMost * (a + b);
    const float least = za::sqrt(za::max(0.f, a * a + b * b - 2.f * a * b * za::cos((180.f - elbowMost) * (pi / 180.f)))) +
                        0.05f;
    glm::vec3       d    = W1 - S1;
    float           dl   = glm::length(d);
    const glm::vec3 dir0 = norm(d, cq * glm::vec3{1.f, 0.f, 0.f});
    const float     want = za::clamp(dl, least, most);
    if (want != dl)
    {
        const glm::vec3 shift = S1 + dir0 * want - W1;
        o.miss                = glm::length(shift);
        o.missBy              = shift;
        o.tooNear             = want > dl ? o.miss : 0.f;
        if (lim.debug >= 5.f && o.miss > (lim.debug >= 6.f ? 0.5f : 4.f)) // (6: the small ones too)
        {
            Con_Printf(
                "agarms reach: side %d shoulder %.1f %.1f %.1f (on the chest %.1f %.1f %.1f) wrist wanted %.1f %.1f %.1f: %.1f "
                "away, reach %.1f..%.1f (arm %.1f + %.1f)\n",
                s,
                S1.x,
                S1.y,
                S1.z,
                S0.x,
                S0.y,
                S0.z,
                W1.x,
                W1.y,
                W1.z,
                glm::length(d),
                least,
                most,
                a,
                b);
        }
        H.pos += shift;
        W1 += shift;
        dl = want;
    }
    glm::vec3       dir     = dir0;
    const float     cosA    = za::clamp((a * a + dl * dl - b * b) / (2.f * a * dl), -1.f, 1.f);
    const float     sinA    = za::sqrt(za::max(0.f, 1.f - cosA * cosA));
    const glm::vec3 axisNow = coneAxisNow(s, o.K.rot);
    if (lim.limits)
    {
        // A wrist so far off the shoulder's range that no elbow round its circle keeps the upper arm in
        // the cone (its reach line further off the cone's axis than the cone and the upper arm's angle off the reach line)
        // is brought round towards it at its distance: the hand eases off its goal (its weapon with it), the arm whole.
        const float     off    = za::acos(za::clamp(glm::dot(dir, axisNow), -1.f, 1.f));
        const float     most2  = lim.cone + za::acos(cosA) - 0.02f;
        const glm::vec3 across = glm::cross(dir, axisNow);
        if (off > most2 && glm::length(across) > 1e-4f && lim.soft < 1.f)
        {
            dir                   = glm::angleAxis((off - most2) * (1.f - lim.soft), glm::normalize(across)) * dir;
            const glm::vec3 shift = S1 + dir * dl - W1;
            o.limited             = glm::length(shift);
            o.miss += o.limited;
            if (lim.debug >= 6.f && o.limited > 0.5f)
            {
                Con_Printf("agarms limited: side %d by %.1f (%.0f deg off the shoulder's range)\n",
                           s,
                           o.limited,
                           (off - most2) * (180.f / pi));
            }
            H.pos += shift;
            W1 += shift;
        }
    }
    const bool      nearBody = lim.body != nullptr;
    const glm::vec3 C        = S1 + dir * (a * cosA);
    const float     rho      = a * sinA;
    // The circle's basis: e1 the preferred elbow's way across the reach.
    glm::vec3 pref = cq * glm::normalize(glm::vec3{elbowPref.x, elbowPref.y * sideSign, elbowPref.z});
    {
        // The natural solve (rigauto1): the elbow's way from where the hand is (chest space, the reach's way): down and
        // out, further out with the hand high or across the body, tucked in with it close (a pistol's, a close hold's)
        const glm::vec3 hl     = glm::inverse(cq) * dir;
        const float     high   = za::clamp(hl.z + 0.2f, 0.f, 1.f);
        const float     across = za::clamp(-hl.y * sideSign, 0.f, 1.f);
        const float     close  = za::clamp((0.7f - dl / (a + b)) / 0.3f, 0.f, 1.f);
        const float     out    = (elbowPref.y + natOutHigh * high + natOutAcross * across) * (1.f - natTuck * close);
        pref                   = cq * glm::normalize(glm::vec3{elbowPref.x, out * sideSign, elbowPref.z + 0.4f * high});
    }
    const float poleShare = za::min(glm::length(pole), 1.f);
    if (poleShare > 1e-3f)
    {
        pref = norm(pref * (1.f - poleShare) + pole, pref);
    }
    glm::vec3 e1 = pref - dir * glm::dot(pref, dir);
    if (glm::length(e1) < 1e-3f)
    {
        // (out to its side, the way the elbow goes with a hand straight down or ahead)
        e1 = cq * glm::vec3{0.f, sideSign, 0.f};
        e1 -= dir * glm::dot(e1, dir);
    }
    e1                 = norm(e1, glm::vec3{0.f, 0.f, -1.f});
    const glm::vec3 e2 = glm::cross(dir, e1);
    // The forearm the hand wants (the rest wrist's angle kept), the torso's line now.
    const glm::vec3 fWant   = H.rot * glm::normalize(sd.W - sd.E);
    const glm::vec3 chestUp = cq * glm::vec3{0.f, 0.f, 1.f};
    const glm::vec3 inward  = cq * glm::vec3{0.f, -sideSign, 0.f};
    // (a pole past a strike's own share, 0.8: the Pose Studio's keys, vr_agpose.hpp, set by hand: weighed up to 9 times
    // as much, its elbow where it was put as far as its wrist allows)
    // (vr_agarms_pole_key: a key's pole, its share 1, weighed that much more: it stays where the studio put it)
    // (skinretry2: the skin retry's pole weighed more, eased in with its skin's weight)
    const float poleWeight = natPole + za::max(0.f, lim.poleKey) * za::clamp((poleShare - 0.8f) / 0.2f, 0.f, 1.f) +
                             (lim.skinCost ? natPole * za::max(0.f, lim.retryPole) * lim.retryShare : 0.f);
    // (the natural solve: the unit costs scaled by the arm's length, so the kinds behave alike; the wrist's comfort
    // free a little, then weak, then hard near its most; the wrist's most as below)
    const float     unit2       = (natRefArm / (sd.Lu + sd.Lf)) * (natRefArm / (sd.Lu + sd.Lf));
    const float     bendMost    = za::min(za::max((lim.wristMost + lim.wristMore) * lim.relax, 10.f), 179.f);
    const float     wristHardAt = natWristAt * za::min(bendMost, za::max(lim.wrist, 10.f)) * (pi / 180.f);
    const float     bendLetGo   = natBendAt * za::min(bendMost, za::max(lim.wrist, 10.f) + natWristFree * (180.f / pi));
    const glm::vec3 f0r         = glm::normalize(sd.W - sd.E);
    // (agcost: alignRot's turn back from the rest forearm's frame, the same at every elbow: worked out once)
    const glm::quat restFore = glm::inverse(frameRot(f0r, sd.hinge));
    // The elbow's costs at `phi` round its circle: its wrist's comfort, its pole, its shoulder's (up past it, in across
    // the chest), its last place's, the body's proxies.
    struct Terms
    {
        float wrist, pole, shoulder, prev, body, limit;
    };
    // (The rest's upper arm and hinge on the clavicle now: an elbow's twist is its hinge's angle about
    // the upper arm from the rest's carried along the shortest arc onto it, as shoulderPast's swing-twist, cheaper)
    const glm::vec3 uK = o.K.rot * glm::normalize(sd.E - sd.S), hK = o.K.rot * sd.hinge;
    const float     coneCos = za::cos(lim.cone), twistCos = za::cos(lim.twistMost);
    const float     armR = sd.armR;
    // (agcost: the elbow's costs in two parts, the body's last: the circle's scan below works the body's out only for
    // the places that can still be the best; the upper arm's and forearm's ways worked out once a place, as `norm`)
    const auto elbowAt = [&](float cosine, float sine) { return C + rho * (cosine * e1 + sine * e2); };
    // (the hand's whole bend's share of the wrist's cost, from its forearm's way `f` and hinge `hb`: never below 0)
    const auto bendAt = [&](const glm::vec3& f, const glm::vec3& hb)
    {
        glm::quat rb     = glm::normalize(frameRot(f, hb) * restFore); // (alignRot(f0r, sd.hinge, f, hb))
        rb               = rb * glm::angleAxis(twistAbout(glm::inverse(rb) * H.rot, f0r) * lim.twistShare, f0r);
        const float over = za::max(0.f, angleDeg(glm::inverse(rb) * H.rot) - bendLetGo) * (pi / 180.f);
        return natWristHard * over * over;
    };
    // (`later`: the bend's share left out of the wrist's cost, its way and hinge kept there for bendAt)
    const auto termsBut = [&](const glm::vec3& E, glm::vec3* later = nullptr)
    {
        Terms           t{};
        const glm::vec3 eS  = E - S1;
        const float     eSl = glm::length(eS);
        const bool      eOk = eSl > 1e-5f;
        const glm::vec3 u   = eOk ? eS / eSl : dir; // (norm(E - S1, dir))
        const glm::vec3 wE  = W1 - E;
        const float     wEl = glm::length(wE);
        const bool      wOk = wEl > 1e-5f;
        glm::vec3       h1{0.f};
        if (lim.limits)
        {
            // (the upper arm past its shoulder's cone or twisted past its limit)
            const glm::vec3 u1 = u, f1 = wOk ? wE / wEl : dir;
            h1 = norm(glm::cross(u1, f1), norm(glm::cross(u1, e1), sd.hinge));
            // (the angles worked out only past their limits: their cosines against the limits' first)
            const float     cu = glm::dot(u1, axisNow);
            const float     sw = cu < coneCos ? za::acos(za::clamp(cu, -1.f, 1.f)) - lim.cone : 0.f;
            const glm::vec3 cr = glm::cross(uK, u1);
            const float     cd = glm::dot(uK, u1);
            float           tw = pi;
            if (cd > -0.999f)
            {
                const glm::vec3 hs = hK + glm::cross(cr, hK) + glm::cross(cr, glm::cross(cr, hK)) / (1.f + cd);
                const float     ct = glm::dot(hs, h1);
                tw                 = ct >= twistCos ? 0.f : za::abs(za::atan2(glm::dot(glm::cross(hs, h1), u1), ct));
            }
            tw      = za::max(0.f, tw - lim.twistMost);
            t.limit = limitWeight * (1.f - 0.9f * lim.soft) * (sw * sw + tw * tw);
        }
        const glm::vec3 f     = wOk ? wE / wEl : fWant; // (norm(W1 - E, fWant))
        const float     wrist = za::acos(za::clamp(glm::dot(f, fWant), -1.f, 1.f));
        {
            const float soft = za::max(0.f, wrist - natWristFree), hard = za::max(0.f, wrist - wristHardAt);
            t.wrist = natWrist * soft * soft + natWristHard * hard * hard;
            {
                // (rigauto1b: and the hand's whole bend on its forearm, its twist the forearm leaves too, as the bones
                // below and a second grip's let-go measure it: hard past natBendAt of the let-go's or its most)
                const glm::vec3 ub = u;
                // (the limits' hinge when its forearm's way was this one: W1 - E not degenerate)
                const glm::vec3 hb = lim.limits && wOk ? h1 : norm(glm::cross(ub, f), norm(glm::cross(ub, e1), sd.hinge));
                if (later)
                {
                    later[0] = f;
                    later[1] = hb;
                }
                else
                {
                    t.wrist += bendAt(f, hb);
                }
            }
        }
        const glm::vec3 eDir = eOk ? eS / eSl : pref; // (norm(E - S1, pref))
        t.pole               = poleWeight * (1.f - glm::dot(eDir, pref));
        // An elbow up past its shoulder, or in across the chest.
        const float up = glm::dot(E - S1, chestUp);
        t.shoulder     = up > 0.f ? 0.02f * unit2 * up * up : 0.f;
        const float in = glm::dot(E - S1, inward);
        t.shoulder += in > 0.f ? 0.03f * unit2 * in * in : 0.f;
        if (prevElbow && !lim.noPrevCost)
        {
            const glm::vec3 pe = S1 + cq * *prevElbow;
            const glm::vec3 dd = E - pe;
            t.prev             = 0.01f * unit2 * glm::dot(dd, dd);
        }
        return t;
    };
    // (the body's cost, Terms::body: never below 0)
    const auto bodyAt = [&](const glm::vec3& E)
    {
        float body = 0.f;
        {
            // (The elbow, the forearm's middle and the upper arm's lower half out of the torso, the
            // pelvis and the head, a little clear of them; the upper arm's skin, not only its
            // bone's line: its middle kept some of its radius out of the torso)
            float dep = agbody::depthIn(*lim.body, E, bodyClear);
            dep       = za::max(dep, agbody::depthIn(*lim.body, (E + W1) * 0.5f, bodyClear));
            dep       = za::max(dep, agbody::depthIn(*lim.body, S1 + (E - S1) * 0.6f, armClearShare * armR));
            float bw  = bodyWeight * unit2;
            {
                // (rigauto1b: the upper arm's skin, not only its bone's line, kept out: its lower half most of its
                // radius clear, weighed natSkinWeight times)
                dep = za::max(dep, agbody::depthIn(*lim.body, S1 + (E - S1) * 0.5f, natSkinShare * armR));
                dep = za::max(dep, agbody::depthIn(*lim.body, S1 + (E - S1) * 0.75f, natSkinShare * armR));
                bw *= natSkinWeight;
            }
            if (lim.skinCost && lim.rest)
            {
                // (solveArm's retry: the inner skin itself, as arm_clear tests it, its upper arm on this elbow)
                const glm::vec3 us = norm(E - S1, dir);
                const glm::vec3 hs = norm(glm::cross(us, norm(W1 - E, dir)), norm(glm::cross(us, e1), sd.hinge));
                rigpose::Rigid  Us;
                Us.rot     = alignRot(glm::normalize(sd.E - sd.S), sd.hinge, us, hs);
                Us.pos     = S1 - Us.rot * sd.S;
                float skin = 0.f;
                for (const int v : sd.upperIn)
                {
                    skin = za::max(skin,
                                   agbody::depthIn(*lim.body, rigpose::apply(Us, lim.rest[static_cast<za::SizeT>(v)]), 0.f));
                }
                // (skinretry: added after the body's cost below is set; it was added before, then overwritten)
                // (skinretry2: weighed vr_agarms_skin_retry_weight times, eased in: lim.retryShare)
                body = (dep > 0.f ? bw * dep * dep : 0.f) + lim.retryWeight * lim.retryShare * bodyWeight * skin * skin;
            }
            else
            {
                body = dep > 0.f ? bw * dep * dep : 0.f;
            }
        }
        return body;
    };
    const auto termsAt = [&](float cosine, float sine)
    {
        const glm::vec3 E = elbowAt(cosine, sine);
        Terms           t = termsBut(E);
        if (nearBody)
        {
            t.body = bodyAt(E);
        }
        return t;
    };
    const auto terms = [&](float phi) { return termsAt(za::cos(phi), za::sin(phi)); };
    const auto sum   = [](const Terms& t) { return t.wrist + t.pole + t.shoulder + t.prev + t.body + t.limit; };
    const auto cost  = [&](float phi) { return sum(terms(phi)); };
    int        best  = 0;
    float      bestC = 1e30f;
    float      cs[numSamples];
    // The circle's samples, the first cheapest the best (agcost): each place's costs but the hand's bend's and the
    // body's first (a floor under its whole cost: those two are never below 0 and a float sum never falls as one of
    // its terms grows), then in that floor's order, until it passes the best whole cost found, the bend's (a higher
    // floor: past the best, the place is skipped) and the body's; the first sample of the least cost wins, as it did
    // in order. (A NaN floor, or a body's cost that could be below 0: all, in order.)
    Terms     ts[numSamples];
    glm::vec3 es[numSamples];
    glm::vec3 later[numSamples][2];
    float     floorC[numSamples];
    bool      bent[numSamples]{}, whole[numSamples]{};
    bool      ordered = lim.retryWeight >= 0.f && lim.retryShare >= 0.f;
    for (int i = 0; i < numSamples; i++)
    {
        es[i]     = elbowAt(elbowCircle.sample[i].x, elbowCircle.sample[i].y);
        ts[i]     = termsBut(es[i], later[i]);
        floorC[i] = sum(ts[i]);
        ordered   = ordered && floorC[i] == floorC[i];
    }
    const auto bendOf = [&](int i)
    {
        if (!bent[i])
        {
            ts[i].wrist += bendAt(later[i][0], later[i][1]);
            bent[i] = true;
        }
    };
    const auto wholeAt = [&](int i)
    {
        if (!whole[i])
        {
            bendOf(i);
            if (nearBody)
            {
                ts[i].body = bodyAt(es[i]);
            }
            cs[i]    = sum(ts[i]);
            whole[i] = true;
        }
        return cs[i];
    };
    if (!ordered)
    {
        for (int i = 0; i < numSamples; i++)
        {
            if (wholeAt(i) < bestC)
            {
                bestC = cs[i];
                best  = i;
            }
        }
    }
    else
    {
        int order[numSamples];
        for (int i = 0; i < numSamples; i++)
        {
            int at = i;
            for (; at > 0 && floorC[order[at - 1]] > floorC[i]; at--)
            {
                order[at] = order[at - 1];
            }
            order[at] = i;
        }
        bool have = false;
        for (int k = 0; k < numSamples; k++)
        {
            const int i = order[k];
            if (have ? floorC[i] > bestC : !(floorC[i] < bestC))
            {
                break; // (this one and every one after it: their whole costs past the best's, or never below 1e30)
            }
            bendOf(i);
            const float bentC = sum(ts[i]); // (the body's still 0: the higher floor)
            if (have ? bentC > bestC || (bentC == bestC && i > best) : !(bentC < bestC))
            {
                continue; // (it cannot be the best: the next ones' floors may be lower than its own)
            }
            const float c = wholeAt(i);
            if (c < bestC || (have && c == bestC && i < best))
            {
                bestC = c;
                best  = i;
                have  = true;
            }
        }
    }
    const float c0 = wholeAt((best + numSamples - 1) % numSamples), c2 = wholeAt((best + 1) % numSamples);
    const float den = c0 - 2.f * bestC + c2;
    const float off = den > 1e-6f ? za::clamp(0.5f * (c0 - c2) / den, -0.5f, 0.5f) : 0.f;
    float       phi = 2.f * pi * (static_cast<float>(best) + off) / static_cast<float>(numSamples);
    if (!(oldWaysBits & 1))
    {
        // (meleesmooth: the minimum itself between the best sample's neighbours: elbowRefine)
        const float step = 2.f * pi / static_cast<float>(numSamples);
        float       xb   = step * static_cast<float>(best);
        float       xa = xb - step, xc = xb + step;
        float       fa = c0, fb = bestC, fc = c2;
        for (int k = 0; k < elbowRefine; k++)
        {
            const bool  right = xc - xb > xb - xa;
            const float x     = right ? xb + 0.381966f * (xc - xb) : xb - 0.381966f * (xb - xa);
            const float fx    = cost(x);
            if (fx < fb)
            {
                (right ? xa : xc) = xb;
                (right ? fa : fc) = fb;
                xb                = x;
                fb                = fx;
            }
            else
            {
                (right ? xc : xa) = x;
                (right ? fc : fa) = fx;
            }
        }
        const float d1 = xb - xa, d2 = xc - xb;
        const float pd = d1 * (fb - fc) + d2 * (fb - fa);
        phi = pd < -1e-9f ? za::clamp(xb - 0.5f * (d1 * d1 * (fb - fc) - d2 * d2 * (fb - fa)) / pd, xa, xc) : xb;
    }
    if (prevElbow && lim.maxStep > 0.f && rho > 0.05f * a)
    {
        // vr_agarms_elbow_rate: from its last place round the circle at most maxStep towards the best, the way round
        // whose worst place is the better (never through the chest to get there faster): no flips.
        const glm::vec3 pe    = cq * *prevElbow + S1 - C;
        const float     phi0  = za::atan2(glm::dot(pe, e2), glm::dot(pe, e1));
        float           delta = phi - phi0;
        delta -= 2.f * pi * za::floor((delta + pi) / (2.f * pi)); // (-pi..pi)
        float way = delta;
        if (za::abs(delta) > lim.maxStep)
        {
            const float other   = delta > 0.f ? delta - 2.f * pi : delta + 2.f * pi;
            const auto  barrier = [&](float span)
            {
                float worst = 0.f;
                for (int k = 1; k < 12; k++)
                {
                    worst = za::max(worst, cost(phi0 + span * static_cast<float>(k) / 12.f));
                }
                return worst;
            };
            way     = barrier(delta) <= barrier(other) ? delta : other;
            phi     = phi0 + (way > 0.f ? lim.maxStep : -lim.maxStep);
            o.rated = true;
        }
    }
    const glm::vec3 E1 = C + rho * (za::cos(phi) * e1 + za::sin(phi) * e2);
    o.elbow            = E1;
    {
        // (the Pose Studio's: how far off its pole the elbow is, and the cost that most held it there)
        o.poleOff     = za::acos(za::clamp(glm::dot(norm(E1 - S1, pref), pref), -1.f, 1.f)) * (180.f / pi);
        const Terms t = terms(phi);
        o.poleWhy = o.rated ? agarms::LimitRate
                    : t.limit >= t.wrist && t.limit >= t.body && t.limit >= t.shoulder && t.limit > 0.f ? agarms::LimitJoint
                    : t.body >= t.wrist && t.body >= t.shoulder && t.body > 0.f ? agarms::LimitBody
                    : t.shoulder >= t.wrist && t.shoulder > 0.f
                        ? agarms::LimitShoulder
                        : agarms::LimitWrist;
        if (lim.debug >= 7.f)
        {
            const Terms tp    = terms(0.f); // (phi 0: e1, the pole's own way across the reach)
            const float at[6] = {t.wrist, t.pole, t.shoulder, t.prev, t.body, t.limit};
            const float po[6] = {tp.wrist, tp.pole, tp.shoulder, tp.prev, tp.body, tp.limit};
            for (int i = 0; i < 6; i++)
            {
                o.dbgAt[i]   = at[i];
                o.dbgPole[i] = po[i];
            }
            o.dbgUpAt   = glm::dot(E1 - S1, chestUp);
            o.dbgUpPole = glm::dot(C + rho * e1 - S1, chestUp);
        }
    }
    // The bones: the upper arm and the forearm turned onto their lines about the elbow's hinge (its rest hinge to now's),
    // the forearm twisted towards the hand by its model's twist share (Spec::twistShare: the rest at the wrist).
    const glm::vec3 u0 = glm::normalize(sd.E - sd.S), f0 = glm::normalize(sd.W - sd.E);
    const glm::vec3 u1 = norm(E1 - S1, dir), f1 = norm(W1 - E1, dir);
    const glm::vec3 h1 = norm(glm::cross(u1, f1), norm(glm::cross(u1, e1), sd.hinge));
    o.U.rot            = alignRot(u0, sd.hinge, u1, h1);
    o.U.pos            = S1 - o.U.rot * sd.S;
    {
        // (the glitch finder's: the upper arm's angle off the cone's axis and its twist, kept or not)
        float sw = 0.f, tw = 0.f;
        shoulderPast(sd, s, o.K.rot, o.U.rot, 0.f, 0.f, sw, tw);
        o.swing = sw * (180.f / pi);
        o.twist = tw * (180.f / pi);
    }
    glm::quat   rf = alignRot(f0, sd.hinge, f1, h1);
    const float tw = twistAbout(glm::inverse(rf) * H.rot, f0);
    rf             = glm::normalize(rf * glm::angleAxis(tw * lim.twistShare, f0));
    o.F.rot        = rf;
    o.F.pos        = E1 - rf * sd.E;
    o.H            = H;
    o.bend         = angleDeg(glm::inverse(rf) * H.rot);
    // A wrist past its most (a swing's twist the elbow can't take): the hand, and its weapon with it, turned back
    // towards the forearm about the wrist (the wrist stays).
    // (vr_agarms_relax widens it, vr_agarms_soft leaves that share of the turn back out: bendMost above)
    if (o.bend > bendMost)
    {
        const float keep = bendMost / o.bend;
        const float soft = s == 0 ? za::max(lim.soft, lim.gunSoft) : lim.soft;
        o.H.rot          = glm::normalize(glm::slerp(rf, H.rot, keep + (1.f - keep) * soft));
        o.H.pos          = W1 - o.H.rot * sd.W;
        o.turned         = o.bend - bendMost;
    }
    if (lim.body && lim.clearWrist && lim.rest &&
        agbody::depthIn(*lim.body, S1 + (E1 - S1) * 0.6f, sd.armR + armClearSlack) > 0.f) // (its bone's middle near the body)
    {
        // (How far the chosen upper arm's skin is still in the torso, and the way out: solveArm;
        // its inner side's few vertices, those nearest the chest's line at rest)
        constexpr int inMost = 8; // (Side::upperIn's most)
        float         deps[inMost], ats[inMost];
        glm::vec3     pushes[inMost];
        int           n = 0;
        for (const int v : sd.upperIn)
        {
            glm::vec3       push{0.f};
            const glm::vec3 p   = rigpose::apply(o.U, lim.rest[static_cast<za::SizeT>(v)]);
            const float     dep = agbody::depthIn(*lim.body, p, 0.f, &push);
            const float     at  = za::max(glm::dot(p - S1, u1), 0.f);
            if (dep > o.armIn)
            {
                o.armIn   = dep;
                o.armPush = push;
                o.armAt   = at;
                if (lim.debug >= 6.f)
                {
                    o.armWhere = p;
                    (void)agbody::depth(*lim.body, p, 0.f, nullptr, &o.armPart);
                }
            }
            if (n < inMost)
            {
                deps[n]   = dep;
                ats[n]    = at;
                pushes[n] = push;
                n++;
            }
        }
        if (!(oldWaysBits & 2) && o.armIn > 0.f)
        {
            // (meleesmooth: the way out and its place along the arm those of every vertex nearly as deep as the
            // deepest, weighed by how near: the deepest alone changed from frame to frame, and the turn's axis with it)
            glm::vec3 pushSum{0.f};
            float     atSum = 0.f, wSum = 0.f;
            for (int i = 0; i < n; i++)
            {
                const float w = za::max(0.f, deps[i] - (o.armIn - armInBand));
                pushSum += pushes[i] * (w * w);
                atSum += ats[i] * (w * w);
                wSum += w * w;
            }
            if (wSum > 1e-9f && glm::length(pushSum) > 1e-5f * wSum)
            {
                o.armPush = pushSum / wSum;
                o.armAt   = atSum / wSum;
            }
        }
    }
    o.W = W1;
    return o;
}

ArmOut solveArmTurnOut(const Side&      sd,
                       int              s,
                       const glm::vec3& S0,
                       const glm::quat& cq,
                       rigpose::Rigid   H,
                       const glm::vec3* prevElbow,
                       const glm::vec3& pole,
                       const Limits&    lim,
                       const ArmOut&    o);
ArmOut solveArmTurnBack(
    const Side&      sd,
    int              s,
    const glm::vec3& S0,
    const glm::quat& cq,
    rigpose::Rigid   H,
    const glm::vec3* prevElbow,
    const glm::vec3& pole,
    const Limits&    lim,
    const ArmOut&    o);

// An arm solved (solveArmOnce); one whose upper arm is still in the torso however its elbow turns
// (a straight arm by its side, a hand across the chest) has its wrist turned about the shoulder out of it, the hand
// easing off its goal (its weapon with it), and is solved again.
ArmOut solveArmClear(const Side&      sd,
                     int              s,
                     const glm::vec3& S0,
                     const glm::quat& cq,
                     rigpose::Rigid   H,
                     const glm::vec3* prevElbow,
                     const glm::vec3& pole,
                     const Limits&    lim);

// (meleesmooth2) The turn out of the torso changes at most clearRate a second plus what the hand's goal itself turned
// about the shoulder since the last solve: only the flicker of a pose that holds still or moves slowly is taken out
// (the deepest skin point changing from frame to frame), a swing, a parry, a stagger or a start from standing takes its
// turn at the pose's own speed. (With clearRate alone a turn of 15 degrees came in over half a second.)
ArmOut solveArm(const Side&      sd,
                int              s,
                const glm::vec3& S0,
                const glm::quat& cq,
                rigpose::Rigid   H,
                const glm::vec3* prevElbow,
                const glm::vec3& pole,
                const Limits&    lim = Limits{})
{
    const glm::vec3 to   = glm::inverse(cq) * (H.pos - S0);
    const float     far  = glm::length(to);
    const glm::vec3 dir  = far > 1e-3f ? to / far : glm::vec3{0.f};
    const glm::vec3 last = lim.clearDir[s & 1];
    Limits          l    = lim;
    if (far > 1e-3f && glm::dot(last, last) > 0.25f)
    {
        l.clearStep += za::acos(za::clamp(glm::dot(dir, last), -1.f, 1.f));
    }
    else
    {
        l.clearStep = 10.f; // (no goal before: its turn at once)
    }
    ArmOut out   = solveArmClear(sd, s, S0, cq, H, prevElbow, pole, l);
    out.clearDir = dir;
    return out;
}

ArmOut solveArmClear(const Side&      sd,
                     int              s,
                     const glm::vec3& S0,
                     const glm::quat& cq,
                     rigpose::Rigid   H,
                     const glm::vec3* prevElbow,
                     const glm::vec3& pole,
                     const Limits&    lim)
{
    ArmOut     o    = solveArmOnce(sd, s, S0, cq, H, prevElbow, pole, lim);
    const bool in   = o.armIn > armClearSlack && o.armAt >= 0.5f;
    const int  side = s & 1;
    if (lim.body && lim.rest && (in || lim.retryLast[side] > 0.f))
    {
        // The natural solve's skin retry (skinretry2): before its hand is turned off its goal,
        // its elbow chosen again with its upper arm's inner skin weighed vr_agarms_skin_retry_weight times and its pole
        // vr_agarms_skin_retry_pole more, both eased in over vr_agarms_skin_retry_ease units of the first's skin in
        // past the slack (at the slack the retry's elbow is the first's) and over vr_agarms_skin_retry_time seconds in
        // and out (a pose that puts the skin in at once, or takes it out: still eased); its last place costs nothing to
        // leave (one resting place for a pose whatever the elbow came from: xbowelbow's Aim held its elbow up from
        // above) but still limits its swing (vr_agarms_elbow_rate); its elbow kept whatever its depth and the hand's
        // turn out solved with it too (no jump as it clears)
        const float want  = !in                   ? 0.f
                            : lim.retryEase > 0.f ? za::clamp((o.armIn - armClearSlack) / lim.retryEase, 0.f, 1.f)
                                                  : 1.f;
        const float last  = lim.retryLast[side];
        const float share = za::clamp(want, za::max(0.f, last - lim.retryStep), za::min(1.f, last + lim.retryStep));
        if (!in && share <= 0.f)
        {
            return solveArmTurnBack(sd, s, S0, cq, H, prevElbow, pole, lim, o);
        }
        Limits l2     = lim;
        l2.skinCost   = true;
        l2.noPrevCost = true;
        l2.retryShare = share;
        ArmOut o3     = solveArmOnce(sd, s, S0, cq, H, prevElbow, pole, l2);
        o3.skinRetry  = o3.armIn < o.armIn - 0.01f ? 2 : 1;
        o3.retryShare = share;
        if (o3.armIn <= armClearSlack || o3.armAt < 0.5f)
        {
            return solveArmTurnBack(sd, s, S0, cq, H, prevElbow, pole, l2, o3);
        }
        return solveArmTurnOut(sd, s, S0, cq, H, prevElbow, pole, l2, o3);
    }
    if (!in)
    {
        return solveArmTurnBack(sd, s, S0, cq, H, prevElbow, pole, lim, o);
    }
    return solveArmTurnOut(sd, s, S0, cq, H, prevElbow, pole, lim, o);
}

// solveArm's last step: an arm `o` whose upper arm is still in the torso has its wrist turned about the shoulder
// out of it and is solved again with `lim`.
ArmOut solveArmTurnOut(const Side&      sd,
                       int              s,
                       const glm::vec3& S0,
                       const glm::quat& cq,
                       rigpose::Rigid   H,
                       const glm::vec3* prevElbow,
                       const glm::vec3& pole,
                       const Limits&    lim,
                       const ArmOut&    o)
{
    const glm::vec3 d    = o.W - o.S;
    const glm::vec3 axis = glm::cross(d, o.armPush);
    if (glm::length(axis) < 1e-4f)
    {
        return o;
    }
    // (rigauto1b: turned out only by what is in past the slack, not all of it: no 2-unit jump of the
    // hand as the skin crosses the slack)
    const float inBy = o.armIn - armClearSlack;
    float       turn = za::min(za::atan2(inBy, o.armAt), lim.clearMost * (pi / 180.f));
    if (!(oldWaysBits & 8))
    {
        // (meleesmooth: from its last turn at most clearStep: clearRate)
        turn = za::clamp(turn, lim.clearLast[s & 1] - lim.clearStep, lim.clearLast[s & 1] + lim.clearStep);
    }
    const glm::vec3 W2 = o.S + glm::angleAxis(turn, glm::normalize(axis)) * d;
    rigpose::Rigid  H2 = o.H;
    H2.rot             = H.rot;
    H2.pos             = H.pos + (W2 - o.W);
    ArmOut o2          = solveArmOnce(sd, s, S0, cq, H2, prevElbow, pole, lim);
    o2.cleared         = glm::length(W2 - o.W);
    o2.miss += o2.cleared;
    o2.skinRetry  = o.skinRetry;
    o2.retryShare = o.retryShare;
    o2.clearTurn  = turn;
    o2.clearAxis  = glm::inverse(cq) * glm::normalize(axis);
    if (lim.debug >= 6.f && o2.cleared > 0.5f)
    {
        Con_Printf("agarms cleared: side %d by %.1f (its upper arm %.1f in proxy %d at %.1f %.1f %.1f, %.1f along it) S0 %.1f %.1f %.1f S %.1f %.1f %.1f W %.1f %.1f %.1f st %.3f\n",
                   s,
                   o2.cleared,
                   o.armIn,
                   o.armPart,
                   o.armWhere.x,
                   o.armWhere.y,
                   o.armWhere.z,
                   o.armAt,
                   S0.x,
                   S0.y,
                   S0.z,
                   o.S.x,
                   o.S.y,
                   o.S.z,
                   o.W.x,
                   o.W.y,
                   o.W.z,
                   o.stretch);
    }
    return o2;
}


// (meleesmooth) An arm `o` out of the torso now whose wrist was turned out of it last solve: the turn taken back at
// clearRate (about its last axis), not dropped at once.
ArmOut solveArmTurnBack(
    const Side&      sd,
    int              s,
    const glm::vec3& S0,
    const glm::quat& cq,
    rigpose::Rigid   H,
    const glm::vec3* prevElbow,
    const glm::vec3& pole,
    const Limits&    lim,
    const ArmOut&    o)
{
    const float     turn = lim.clearLast[s & 1] - lim.clearStep;
    const glm::vec3 ax   = cq * lim.clearAxis[s & 1];
    if ((oldWaysBits & 8) || turn <= 1e-4f || glm::dot(ax, ax) < 0.25f)
    {
        return o;
    }
    const glm::vec3 d  = o.W - o.S;
    const glm::vec3 W2 = o.S + glm::angleAxis(turn, glm::normalize(ax)) * d;
    rigpose::Rigid  H2 = o.H;
    H2.rot             = H.rot;
    H2.pos             = H.pos + (W2 - o.W);
    ArmOut o2          = solveArmOnce(sd, s, S0, cq, H2, prevElbow, pole, lim);
    o2.cleared         = glm::length(W2 - o.W);
    o2.miss += o2.cleared;
    o2.skinRetry  = o.skinRetry;
    o2.retryShare = o.retryShare;
    o2.clearTurn  = turn;
    o2.clearAxis  = lim.clearAxis[s & 1];
    return o2;
}

[[nodiscard]] glm::quat nlerpQ(const glm::quat& a, glm::quat b, float f)
{
    if (glm::dot(a, b) < 0.f)
    {
        b = -b;
    }
    return glm::normalize(
        glm::quat{a.w + (b.w - a.w) * f, a.x + (b.x - a.x) * f, a.y + (b.y - a.y) * f, a.z + (b.z - a.z) * f});
}

// The vertex `v` of side `s` as RigArm draws it (model units): the CPU's copy (the numbers).
// The IK stretch on the skin (RigArm's the same): vertex `v`'s rest place stretched along its arm (side `s`, `bone` and
// its blend `f` to the next) by `sg` (the stretch - 1), and its blend joint's (the elbow, the wrist) offset on its
// bone. The upper arm stretches about the shoulder, the forearm about the elbow; the joints' blends go from one to the
// other (no tear: each bone's transform takes the stretched joint where the next one's does), the hand rigid.
void stretchedRest(const Side& sd, int bone, float f, float sg, glm::vec3& rest, glm::vec3& jointOff)
{
    jointOff = glm::vec3{0.f};
    if (sg == 0.f || bone > 1)
    {
        return;
    }
    const glm::vec3 du = sd.E - sd.S, df = sd.W - sd.E;
    const float     lu = glm::length(du), lf = glm::length(df);
    if (lu < 1e-4f || lf < 1e-4f)
    {
        return;
    }
    const glm::vec3 u0 = du / lu, f0 = df / lf;
    const float     tf = za::clamp(glm::dot(rest - sd.E, f0), 0.f, lf);
    if (bone == 0)
    {
        const float tu = za::clamp(glm::dot(rest - sd.S, u0), 0.f, lu);
        rest += sg * ((tu + (lu - tu) * f) * u0 + (f * tf) * f0);
        jointOff = (sg * lu) * u0;
    }
    else
    {
        rest += (sg * (tf + (lf - tf) * f)) * f0;
        jointOff = (sg * lf) * f0;
    }
}

[[nodiscard]] glm::vec3 skinned(
    const Skin&           m,
    const rigpose::Rigid* bones,
    const rigpose::Rigid& chest0,
    const rigpose::Rigid* clav,
    const float*          stretch,
    int                   v,
    const glm::vec3&      body)
{
    const glm::vec4& r = m.row[static_cast<za::SizeT>(v)];
    if (r.x < 0.5f)
    {
        return body;
    }
    const float           code = r.x - 1.f;
    const int             s    = static_cast<int>(za::floor(code * 0.25f));
    const float           c    = code - static_cast<float>(s) * 4.f;
    const int             bone = za::min(static_cast<int>(za::floor(c)), 2);
    const float           f    = c - static_cast<float>(bone);
    const glm::vec3&      rest = m.rest[static_cast<za::SizeT>(v)];
    const rigpose::Rigid& A    = bones[3 * s + bone];
    const float           wB   = bodyShare(r);
    // (the shoulder's top on its clavicle by its share, as RigArm)
    const float    kc      = m.clav[static_cast<za::SizeT>(v)];
    rigpose::Rigid chest   = chest0;
    glm::vec3      chestAt = rigpose::apply(chest0, rest);
    if (kc > 0.001f)
    {
        chestAt   = glm::mix(chestAt, rigpose::apply(clav[s], rest), kc);
        chest.rot = nlerpQ(chest0.rot, clav[s].rot, kc);
    }
    const glm::vec3 bodyAt = chestAt + frameShare(r) * (body - chestAt); // (near the arms the chest's, further its frames')
    glm::vec3 p;
    if (wB >= 0.9995f)
    {
        return bodyAt;
    }
    glm::vec3 rs = rest, jOff{0.f}; // (the IK stretch's: stretchedRest)
    if (stretch && stretch[s] != 1.f)
    {
        stretchedRest(m.side[s], bone, f, stretch[s] - 1.f, rs, jOff);
    }
    if (bone == 0 && f < 0.0005f && wB > 0.0005f)
    {
        // (the shoulder: RigArm's turns blended about it, the body's move off the chest by its share)
        const glm::vec3 s0 = m.side[s].S;
        const glm::quat q  = nlerpQ(A.rot, chest.rot, wB);
        return q * (rs - s0) + rigpose::apply(A, s0) + wB * (bodyAt - chestAt);
    }
    if (f > 0.0005f && bone < 2)
    {
        const rigpose::Rigid& B  = bones[3 * s + bone + 1];
        glm::quat             qb = B.rot;
        if (glm::dot(A.rot, qb) < 0.f)
        {
            qb = -qb;
        }
        const glm::quat q = glm::normalize(
            glm::quat{A.rot.w + (qb.w - A.rot.w) * f,
                      A.rot.x + (qb.x - A.rot.x) * f,
                      A.rot.y + (qb.y - A.rot.y) * f,
                      A.rot.z + (qb.z - A.rot.z) * f});
        const glm::vec3 j0 = (bone == 0 ? m.side[s].E : m.side[s].W) + jOff;
        p                  = q * (rs - j0) + rigpose::apply(A, j0);
    }
    else
    {
        p = rigpose::apply(A, rs);
    }
    return glm::mix(p, bodyAt, wB);
}

void noteErr(const Skin&           m,
             const Ent&            st,
             const aliashdr_t*     hdr,
             int                   pose1,
             int                   pose2,
             float                 blend,
             const ArmOut*         arms,
             const rigpose::Rigid& chest,
             float                 second,
             float                 slid,
             bool                  want2,
             bool                  held2)
{
    const int tag = static_cast<int>(vr_agrunt_ik_tag.value);
    if (tag < 0 || tag >= errTags)
    {
        return;
    }
    Err& e = state.errs[tag];
    e.n++;
    const glm::vec3 c0 = rigpose::apply(chest, m.c0), c1 = rigpose::apply(chest, m.c1);
    for (int s = 0; s < 2; s++)
    {
        const Side&           sd = m.side[s];
        const rigpose::Rigid* b  = st.bones + 3 * s;
        // (the IK stretch: each bone takes its joint at the stretched length along it, the next its rest joint)
        const float     sg          = st.stretch[s];
        const glm::vec3 eOn0        = sg == 1.f ? sd.E : sd.S + sg * (sd.E - sd.S),
                        wOn1        = sg == 1.f ? sd.W : sd.E + sg * (sd.W - sd.E);
        const float     gap         = za::max(glm::length(rigpose::apply(b[0], eOn0) - rigpose::apply(b[1], sd.E)),
                                              glm::length(rigpose::apply(b[1], wOn1) - rigpose::apply(b[2], sd.W)));
        e.gap                       = za::max(e.gap, gap);
        e.missBy[s]                 = arms[s].miss > e.miss[s] ? arms[s].missBy : e.missBy[s];
        e.miss[s]                   = za::max(e.miss[s], arms[s].miss);
        (s == 0 ? e.bend : e.bendL) = za::max(s == 0 ? e.bend : e.bendL, arms[s].bend - arms[s].turned); // (as drawn)
        // In the torso: the elbow, the forearm's middle.
        const glm::vec3 E = rigpose::apply(b[1], sd.E), Wr = rigpose::apply(b[2], sd.W);
        for (const glm::vec3& p : {E, (E + Wr) * 0.5f})
        {
            e.torso = za::max(e.torso, m.torso - segmentDistance(p, c0, c1));
        }
        // The edges as drawn.
        for (za::SizeT i = 0; i + 1 < sd.edges.size(); i += 2)
        {
            const int u = sd.edges[i], w = sd.edges[i + 1];
            const glm::vec3
                pu = skinned(m, st.bones, chest, st.clav, st.stretch, u, mdldequant::modelVertex(hdr, pose1, pose2, blend, u));
            const glm::vec3
                pw = skinned(m, st.bones, chest, st.clav, st.stretch, w, mdldequant::modelVertex(hdr, pose1, pose2, blend, w));
            const float r0 = glm::length(m.rest[static_cast<za::SizeT>(u)] - m.rest[static_cast<za::SizeT>(w)]);
            if (r0 < 0.05f)
            {
                continue;
            }
            const float ratio = glm::length(pu - pw) / r0;
            e.grow            = za::max(e.grow, glm::length(pu - pw) - r0);
            const bool hand   = m.row[static_cast<za::SizeT>(u)].x - 1.f - 4.f * static_cast<float>(s) >= 2.f &&
                                m.row[static_cast<za::SizeT>(w)].x - 1.f - 4.f * static_cast<float>(s) >= 2.f;
            if (hand)
            {
                e.handRms += (ratio - 1.f) * (ratio - 1.f);
                e.handMost = za::max(e.handMost, za::abs(ratio - 1.f));
            }
            // (the shoulder's blend into the animated body is the animation's: not an arm edge's stretch)
            if (bodyShare(m.row[static_cast<za::SizeT>(u)]) < 0.99f || bodyShare(m.row[static_cast<za::SizeT>(w)]) < 0.99f)
            {
                if (ratio > e.armLong)
                {
                    e.worst[0] = u;
                    e.worst[1] = w;
                }
                e.armLong  = za::max(e.armLong, ratio);
                e.armShort = za::min(e.armShort, ratio);
            }
        }
    }
    e.second = za::max(e.second, second);
    e.slid   = za::max(e.slid, held2 ? slid : 0.f);
    e.want2 += want2 ? 1 : 0;
    e.held2 += held2 ? 1 : 0;
}

// The glitch finder's right way for an elbow (model space): the solve's own, elbowPref: down, out and a little back
// from its shoulder (its hemisphere: one past 135 degrees off it points up and in, the wrong way), or a strike's or a
// key's pole where one is sent. (It was outward and down, 45 degrees each, with no back: an arm let down, its hand
// under its shoulder, measured its elbow against outward alone, and a lowered arm's elbow points back: 90 degrees
// "wrong" for the natural carry. The authored enforcer's carry hangs straighter, its shoulders further out: p95 92 ->
// 116 by that alone; archive/ROUND22.md, "Rig fixes: the Rig Studio's weapons, the enforcer's elbows".)
[[nodiscard]] glm::vec3 preferredPole(int s, const glm::quat& cq, const glm::vec3& pole)
{
    const float     sideSign  = s == 0 ? -1.f : 1.f;
    const glm::vec3 pref      = cq * glm::normalize(glm::vec3{elbowPref.x, elbowPref.y * sideSign, elbowPref.z});
    const float     poleShare = za::min(glm::length(pole), 1.f);
    return poleShare > 1e-3f ? norm(pref * (1.f - poleShare) + pole, pref) : pref;
}

// The glitch finder's frame (vr_agglitch.hpp): the arms as drawn, how far they are in the body.
void noteGlitch(
    const Skin&            m,
    const Ent&             st,
    const ragdoll::Rig&    rig,
    const rigpose::Rigid*  posed,
    const rigpose::Rigid*  kick,
    const agarms::Targets& t,
    const agarms::Placed&  out,
    const ArmOut*          arms,
    const rigpose::Rigid&  C,
    int                    num,
    float                  second,
    bool                   held2,
    const aliashdr_t*      hdr,
    int                    pose1,
    int                    pose2,
    float                  blend)
{
    agglitch::Sample g;
    g.ent                       = num;
    const agbody::Proxies* px   = agbody::of(m.model, rig, m.chest, m.torsoSides, m.torsoWide);
    const agbody::Posed    body = px ? agbody::pose(*px, posed, kick) : agbody::Posed{};
    for (int s = 0; s < 2; s++)
    {
        const Side&           sd = m.side[s];
        const rigpose::Rigid* b  = st.bones + 3 * s;
        agglitch::Arm&        a  = g.arm[s];
        a.S                      = arms[s].S;
        a.E                      = rigpose::apply(b[1], sd.E);
        a.W                      = rigpose::apply(b[2], sd.W);
        a.grip                   = rigpose::apply(b[2], sd.grip.pos);
        a.pole                   = preferredPole(s, C.rot, t.pole[s]);
        a.miss                   = arms[s].miss;
        a.turned                 = arms[s].turned;
        a.pen                    = -1e9f;
        for (const glm::vec3& p : {a.E, (a.E + a.W) * 0.5f, a.W, a.grip})
        {
            int         part = -1;
            const float d    = agbody::depth(body, p, 0.f, nullptr, &part);
            if (d > a.pen)
            {
                a.pen     = d;
                a.penPart = part;
            }
        }
        // (the IK stretch: each bone takes its joint at the stretched length along it, the next its rest joint: noteErr)
        const float     sg   = st.stretch[s];
        const glm::vec3 eOn0 = sg == 1.f ? sd.E : sd.S + sg * (sd.E - sd.S),
                        wOn1 = sg == 1.f ? sd.W : sd.E + sg * (sd.W - sd.E);
        g.gap                = za::max(g.gap,
                                       za::max(glm::length(rigpose::apply(b[0], eOn0) - rigpose::apply(b[1], sd.E)),
                                               glm::length(rigpose::apply(b[1], wOn1) - rigpose::apply(b[2], sd.W))));
        // The shoulder (archive/ROUND22.md, "Armed humanoids' shoulders"): its upper arm's skin in the torso, its
        // limits, its skin's stretch, as drawn.
        a.swing = arms[s].swing;
        a.twist = arms[s].twist;
        for (const int v : sd.upper)
        {
            const glm::vec3
                p = skinned(m, st.bones, C, st.clav, st.stretch, v, mdldequant::modelVertex(hdr, pose1, pose2, blend, v));
            int         part = -1;
            const float d    = agbody::depth(body, p, 0.f, nullptr, &part);
            if (part == agbody::Torso && d > 0.f)
            {
                a.armPen = za::max(a.armPen, d);
                a.armPenN += d > 0.5f ? 1 : 0;
            }
        }
        for (za::SizeT i = 0; i + 1 < sd.shEdges.size(); i += 2)
        {
            const int   u = sd.shEdges[i], w = sd.shEdges[i + 1];
            const float r0 = glm::length(m.rest[static_cast<za::SizeT>(u)] - m.rest[static_cast<za::SizeT>(w)]);
            if (r0 < 0.3f)
            {
                continue;
            }
            const glm::vec3
                pu = skinned(m, st.bones, C, st.clav, st.stretch, u, mdldequant::modelVertex(hdr, pose1, pose2, blend, u));
            const glm::vec3
                pw = skinned(m, st.bones, C, st.clav, st.stretch, w, mdldequant::modelVertex(hdr, pose1, pose2, blend, w));
            const float ratio = za::max(glm::length(pu - pw), 1e-3f) / r0;
            a.stretch         = za::max(a.stretch, za::max(ratio, 1.f / ratio) - 1.f);
        }
    }
    g.chestUp = C.rot * glm::vec3{0.f, 0.f, 1.f};
    g.want2   = t.second;
    g.held2   = held2;
    g.second  = second;
    if (t.goal[0] == agarms::Goal::Frame && out.on[0] && !t.reaching) // (reaching for a weapon lying: none held)
    {
        g.aim = za::acos(za::clamp(glm::dot(t.weapon[0].rot * glm::vec3{1.f, 0.f, 0.f},
                                            out.weapon[0].rot * glm::vec3{1.f, 0.f, 0.f}),
                                   -1.f,
                                   1.f)) *
                (180.f / pi);
    }
    if (poselive::measuring(num))
    {
        poselive::sample(g);
    }
    if (agglitch::watching(num))
    {
        agglitch::note(g);
    }
}

} // namespace

namespace qvr::agarms
{


namespace
{
// One armed humanoid's arms' solve (the arms' jobs): what solvePrepare gathered on the main thread, what solveCore made
// (on a job thread or not), for solveFinish. Its posed bones and kicks are its caller's (kept until it is finished).
struct SolveJob
{
    const entity_t*       e{nullptr};
    const aliashdr_t*     hdr{nullptr};
    const ragdoll::Rig*   rig{nullptr};
    agarms::Spec          spec;
    const rigpose::Rigid* posed{nullptr};
    const rigpose::Rigid* kick{nullptr};
    agarms::Targets       t;
    const Skin*           m{nullptr};
    Ent*                  st{nullptr};
    Lod*                  lod{nullptr};
    int                   num{0};
    bool                  haveBody{false};
    agbody::Posed         bodyNow;
    Limits                lim;
    float                 dt{0.f};
    int                   lastFrame{-1};
    bool                  warm{false};
    double                clTime{0.0};
    int                   frame{0};
    double                us{0.0};      // (vr_agarms_cost: its prepare's and core's time)
    bool                  ready{false}; // (prepared: its core to run)
    agarms::Placed        out;
    bool                  ok{false};
    ArmOut                arms[2];
    rigpose::Rigid        C;
    float                 second{0.f}, slid{0.f};
    bool                  held2{false};
};
mem::ClientScene<SolveJob> soloJob{"solo arm solve"}; // (solveImpl's: one solved in place)

// The arms' solve in three parts (the arms' jobs): solvePrepare on the main thread (its Ent and Lod found or made, its
// clocks, the body's proxies posed, the settings read), solveCore anywhere (its own Ent and Lod and the job only),
// solveFinish on the main thread (the notes, the counts), in the order they were made.
bool solvePrepare(SolveJob& j)
{
    const double          solveStart = Sys_DoubleTime();
    const entity_t*       e          = j.e;
    const aliashdr_t*     hdr        = j.hdr;
    const ragdoll::Rig&   rig        = *j.rig;
    const Spec&           spec       = j.spec;
    const rigpose::Rigid* posed      = j.posed;
    const rigpose::Rigid* kick       = j.kick;
    const Targets&        t          = j.t;
    j.out                            = Placed{};
    j.ok                             = false;
    const Skin* m                    = skinOf(e->model, hdr, rig, spec);
    const int   num                  = client::entityNumber(e);
    Ent*        st                   = (m && num > 0) ? entOf(num, true) : nullptr;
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
    st->ragArms = false;
    Lod& lod    = lodOf(*st);
    if (lod.ent != num || lod.model != e->model)
    {
        lod       = Lod{};
        lod.ent   = num;
        lod.model = e->model;
    }
    for (int s = 0; s < 2; s++)
    {
        st->rigBone[3 * s]     = spec.upper[s];
        st->rigBone[3 * s + 1] = spec.fore[s];
        st->rigBone[3 * s + 2] = m->side[s].handBone;
    }
    const float dt        = static_cast<float>(za::clamp(cl.time - st->time, 0.0, 0.25));
    const int   lastFrame = st->frame; // (vr_agarms_warm: the warm start only from a recent solve)
    const bool  warm      = vr_agarms_warm.value != 0.f;
    st->time              = cl.time;
    st->frame             = host_framecount;
    st->easeFrame         = host_framecount;
    st->on                = za::min(1.f, st->on + (st->on <= 0.f && dt <= 0.f ? 0.f : dt / onIn));
    if (st->on <= 0.f)
    {
        st->on = 0.01f;
    }
    // The robust solve's limits (archive/ROUND22.md, "Armed humanoids in motion"): the body's proxies,
    // the elbow's swing a frame (vr_agarms_elbow_rate).
    const agbody::Proxies* px = agbody::of(e->model, rig, m->chest, m->torsoSides, m->torsoWide);
    j.haveBody                = px != nullptr;
    j.bodyNow                 = px ? agbody::pose(*px, posed, kick) : agbody::Posed{};
    Limits& lim               = j.lim;
    lim                       = Limits{};
    lim.twistShare            = za::clamp(m->twistShare, 0.f, 1.f);
    lim.wristMore             = m->wristMore;
    lim.maxStep = vr_agarms_elbow_rate.value > 0.f && dt > 0.f ? vr_agarms_elbow_rate.value * (pi / 180.f) * dt : 0.f;
    // (skinretry2: each arm's skin retry share last solve, and how far it may change this frame: vr_agarms_skin_retry_time)
    lim.retryStep = vr_agarms_skin_retry_time.value > 0.f ? za::max(dt, 0.f) / vr_agarms_skin_retry_time.value : 1.f;
    lim.clearStep = clearRate * za::max(dt, 0.f);
    for (int s = 0; s < 2; s++)
    {
        lim.clearLast[s] = st->clearTurn[s];
        lim.clearAxis[s] = st->clearAxis[s];
        // (its last solve a quarter of a second ago or more, or none: no goal to compare with, the turn at once)
        lim.clearDir[s] = dt < 0.25f ? st->clearDir[s] : glm::vec3{0.f};
    }
    lim.retryLast[0] = st->retryShare[0];
    lim.retryLast[1] = st->retryShare[1];
    // (the authored rig's shoulders at the arms' own joints, further out than the derived rig's: its clavicle
    // takes vr_agarms_clavicle's share, a reach across the body or up brought by the shoulder girdle as well)
    lim.clavShare = za::clamp(vr_agarms_clavicle.value, 0.f, 1.f);
    lim.gunSoft   = t.aimHold ? 1.f : 0.f;
    if (t.strike && !(oldWaysBits & (32 | 64)))
    {
        // (a strike's weapon is the one the hit reads: its turn kept past the wrist's most, the hand bent that far
        // for the frames it takes; turned back it was drawn up to 50 degrees off the blow, ROUND28 "swings4")
        lim.gunSoft = za::max(lim.gunSoft, strikeWrist);
    }
    // (vr_agarms_relax: every joint's range widened by it; dazzle6)
    lim.clavMost  = za::clamp(vr_agarms_clavicle_most.value * lim.relax, 0.f, 60.f);
    lim.limits    = vr_agarms_shoulder_cone.value > 0.f;
    lim.cone      = za::clamp(vr_agarms_shoulder_cone.value * lim.relax, 10.f, 180.f) * (pi / 180.f);
    lim.twistMost = za::clamp(vr_agarms_shoulder_twist.value * lim.relax, 0.f, 180.f) * (pi / 180.f);
    lim.rest      = m->rest.data();
    {
        // The IK stretch it may use: its kind and class's (QC sends it), eased (stretchEase: a class changing never pops)
        const float want = za::clamp(t.stretch, 1.f, agpose::stretchMost);
        st->stretchMost  = dt > 0.f ? want + (st->stretchMost - want) * za::exp(-dt / stretchEase) : st->stretchMost;
        st->stretchMost  = za::abs(st->stretchMost - want) < 1e-4f ? want : st->stretchMost;
        // (and the base stretch every solve may use, vr_agarms_stretch_base: dazzle6; on each client, nothing sent)
        lim.stretchMost = st->stretchMost + za::clamp(vr_agarms_stretch_base.value, 0.f, 0.5f);
    }
    j.m         = m;
    j.st        = st;
    j.lod       = &lod;
    j.num       = num;
    j.dt        = dt;
    j.lastFrame = lastFrame;
    j.warm      = warm;
    j.clTime    = cl.time;
    j.frame     = host_framecount;
    j.us        = (Sys_DoubleTime() - solveStart) * 1e6;
    j.ready     = true;
    return true;
}

// retarget2: how far a retargeted hold may move (units; Spec::refLu: past it, moved this far towards its place), the
// rounds of its solve, its probe (units: each round's slopes by finite differences), a hand's grip the move may leave
// off its goal more than without it (units: past it the move is halved until it isn't), the slopes' damping (deg^2)
constexpr float retargetMost     = 10.f;
constexpr int   retargetRounds   = 4;
constexpr float retargetProbe    = 0.5f;
constexpr float retargetMissMore = 0.5f;
constexpr int   retargetBackOffs = 4;
constexpr float retargetDamp     = 1.f;

// The interior angle at E of S-E-G (degrees): vr_adrigs_test's elbow, the shoulder to the grip point.
[[nodiscard]] float retargetAngle(const glm::vec3& S, const glm::vec3& E, const glm::vec3& G)
{
    const glm::vec3 a = S - E, b = G - E;
    const float     l = za::max(glm::length(a) * glm::length(b), 1e-4f);
    return glm::degrees(za::acos(za::clamp(glm::dot(a, b) / l, -1.f, 1.f)));
}

// Spec::refLu (adrigs2, retarget2: AD's crossbow knight to the death guard's arms, one pose kind for both): the weapon
// hold moved (the off hand on its second grip with it) so each arm's elbow, measured on its grip point (shoulder,
// elbow, grip: as vr_adrigs_test measures it), bends as the reference arm's would for the same goal. The reference: its
// shoulder refS (moved with the chest, and by the clavicle as this arm's own is for that goal), its upper arm refLu and
// forearm refLf reaching this hand's wrist, its elbow in the plane this arm's solve bends in (its pole), its angle
// taken on the same grip point. This arm's angle is its real solve's (`solve(s, hand)`, ArmOut: clavicle, limits,
// stretch and all): a damped least-squares solve of the move (both arms' angles at once for a two-handed hold: two
// equations, three unknowns, the least move), its slopes by finite differences. Then the hands stay on their grips: a
// move that leaves a hand's grip further off its goal than without it (retargetMissMore) is halved until it doesn't. An
// off hand's own weapon hold alone. Points (punches, guards) and a weapon lying reached for: as they are (the world's).
struct Retargeted
{
    float want[2]{0.f, 0.f}, from[2]{0.f, 0.f}; // (Placed::retargetWant, retargetFrom)
    float moved{0.f};
};

template <typename Solve>
Retargeted retargetGoals(const Spec& spec, const Skin& m, const rigpose::Rigid& C, Targets& t, const Solve& solve)
{
    Retargeted note;
    if (spec.refLu[0] <= 0.f || spec.refLu[1] <= 0.f || vr_agarms_retarget.value == 0.f)
    {
        return note;
    }
    const auto handOf = [&](int s, const rigpose::Rigid& weapon, const rigpose::Rigid& gripInWeapon)
    { return compose(compose(weapon, gripInWeapon), inverse(m.side[s].grip)); };
    const auto moved = [](rigpose::Rigid H, const glm::vec3& T)
    {
        H.pos += T;
        return H;
    };
    // The reference arm's angle for hand goal H (its elbow in this arm's solved bend plane)
    const auto want = [&](int s, const rigpose::Rigid& H)
    {
        const ArmOut    a  = solve(s, H);
        const glm::vec3 Sr = rigpose::apply(C, spec.refS[s]) + (a.S - rigpose::apply(C, m.side[s].S));
        const glm::vec3 W = rigpose::apply(H, m.side[s].W), G = rigpose::apply(H, m.side[s].grip.pos);
        const float     Lu = spec.refLu[s], Lf = spec.refLf[s];
        const glm::vec3 d  = W - Sr;
        const float     dl = glm::length(d);
        const glm::vec3 n  = dl > 1e-4f ? d / dl : glm::vec3{1.f, 0.f, 0.f};
        const float     D  = za::clamp(dl, za::abs(Lu - Lf) + 1e-3f, Lu + Lf - 1e-3f);
        const glm::vec3 e  = a.elbow - a.S;
        glm::vec3       b  = e - n * glm::dot(e, n);
        b = glm::length(b) > 1e-4f ? glm::normalize(b) : glm::normalize(glm::cross(n, C.rot * glm::vec3{0.f, 1.f, 0.f}));
        const float     x  = (Lu * Lu - Lf * Lf + D * D) / (2.f * D);
        const glm::vec3 Er = Sr + n * x + b * za::sqrt(za::max(0.f, Lu * Lu - x * x));
        return retargetAngle(Sr, Er, G);
    };
    // This arm's angle for hand goal H, and its grip's miss (units off the goal's grip point)
    const auto have = [&](int s, const rigpose::Rigid& H, float& miss)
    {
        const ArmOut    a = solve(s, H);
        const glm::vec3 G = compose(a.H, m.side[s].grip).pos;
        miss              = glm::distance(G, rigpose::apply(H, m.side[s].grip.pos));
        return retargetAngle(a.S, a.elbow, G);
    };
    // The move for n hands (sides[i], goals H[i]) on one weapon
    const auto solveFor = [&](int n, const int* sides, const rigpose::Rigid* H)
    {
        float th[2]{0.f, 0.f}, miss0[2]{0.f, 0.f};
        for (int i = 0; i < n; i++)
        {
            th[i]               = want(sides[i], H[i]);
            note.want[sides[i]] = th[i];
            note.from[sides[i]] = have(sides[i], H[i], miss0[i]);
        }
        glm::vec3 T{0.f};
        for (int round = 0; round < retargetRounds; round++)
        {
            float     r[2]{0.f, 0.f};
            glm::vec3 J[2]{glm::vec3{0.f}, glm::vec3{0.f}};
            for (int i = 0; i < n; i++)
            {
                float       miss = 0.f;
                const float now  = have(sides[i], moved(H[i], T), miss);
                r[i]             = now - th[i];
                for (int k = 0; k < 3; k++)
                {
                    glm::vec3 p{0.f};
                    p[k]    = retargetProbe;
                    J[i][k] = (have(sides[i], moved(H[i], T + p), miss) - now) / retargetProbe;
                }
            }
            glm::vec3 dT{0.f};
            if (n == 1)
            {
                dT = -J[0] * (r[0] / (glm::dot(J[0], J[0]) + retargetDamp));
            }
            else
            {
                // (the least move: dT = -J^T (J J^T + damp)^-1 r)
                const float a = glm::dot(J[0], J[0]) + retargetDamp, b = glm::dot(J[0], J[1]),
                            c   = glm::dot(J[1], J[1]) + retargetDamp;
                const float det = a * c - b * b;
                if (za::abs(det) < 1e-6f)
                {
                    break;
                }
                const float y0 = (c * r[0] - b * r[1]) / det, y1 = (a * r[1] - b * r[0]) / det;
                dT = -(J[0] * y0 + J[1] * y1);
            }
            T += dT;
            const float l = glm::length(T);
            T             = l > retargetMost ? T * (retargetMost / l) : T;
        }
        for (int back = 0; back < retargetBackOffs; back++)
        {
            bool on = true;
            for (int i = 0; i < n; i++)
            {
                float miss = 0.f;
                (void)have(sides[i], moved(H[i], T), miss);
                on = on && miss <= miss0[i] + retargetMissMore;
            }
            if (on)
            {
                return T;
            }
            T *= 0.5f;
        }
        return glm::vec3{0.f};
    };
    if (t.goal[0] == Goal::Frame && !t.reaching && !t.fk[0])
    {
        const bool     both = t.second && !t.fk[1];
        int            sides[2]{0, 1};
        rigpose::Rigid H[2];
        H[0] = handOf(0, t.weapon[0], inverse(t.offset[0]));
        if (both)
        {
            rigpose::Rigid at = t.secondAt;
            if (t.offKeyed)
            {
                at.pos += t.gripOff.pos;
                at.rot = glm::normalize(t.gripOff.rot * at.rot);
            }
            H[1] = handOf(1, t.weapon[0], at);
        }
        const glm::vec3 T = solveFor(both ? 2 : 1, sides, H);
        t.weapon[0].pos += T;
        note.moved = glm::length(T);
    }
    if (t.goal[1] == Goal::Frame && !t.second && !t.fk[1])
    {
        const int            sides[1]{1};
        const rigpose::Rigid H[1]{handOf(1, t.weapon[1], inverse(t.offset[1]))};
        const glm::vec3      T = solveFor(1, sides, H);
        t.weapon[1].pos += T;
        note.moved = za::max(note.moved, glm::length(T));
    }
    return note;
}

void solveCore(SolveJob& j)
{
    if (!j.ready)
    {
        return;
    }
    QVR_TRACY_SCOPE(tracyCore, "armed pose: arms solve");
    const double          solveStart = Sys_DoubleTime();
    const entity_t*       e          = j.e;
    const ragdoll::Rig&   rig        = *j.rig;
    const rigpose::Rigid* posed      = j.posed;
    const rigpose::Rigid* kick       = j.kick;
    const Targets&        t          = j.t;
    const Skin*           m          = j.m;
    Ent*                  st         = j.st;
    Lod&                  lod        = *j.lod;
    Placed&               out        = j.out;
    const float           dt         = j.dt;
    const int             lastFrame  = j.lastFrame;
    const bool            warm       = j.warm;
    const double          clTime     = j.clTime;
    const int             frameNow   = j.frame;
    const rigpose::Rigid  C          = chestNow(rig, m->chest, posed, kick);
    ArmOut(&arms)[2]                 = j.arms;
    float& second                    = j.second;
    float& slid                      = j.slid;
    bool&  held2                     = j.held2;
    second                           = 0.f;
    slid                             = 0.f;
    held2                            = false;
    Limits lim                       = j.lim;
    lim.body                         = j.haveBody ? &j.bodyNow : nullptr;
    const agbody::Posed& bodyNow     = j.bodyNow;
    Limits limHeld    = lim; // (a hand on a weapon or its grip, a fist: turned out of the torso a little at most)
    limHeld.clearMost = armClearHeldMost;
    // (the weapons' targets as asked, before retargetGoals moves them: what lodReuse is given on the frames between)
    const rigpose::Rigid asked[2] = {t.weapon[0], t.weapon[1]};
    // (adrigs2, retarget2: `t` is j.t's; the arm's solve for a hand goal, as below: its clavicle, limits and stretch)
    const Retargeted retargeted = retargetGoals(j.spec,
                                                *m,
                                                C,
                                                j.t,
                                                [&](int s, const rigpose::Rigid& H)
    {
        const glm::vec3 S1 = rigpose::apply(C, m->side[s].S);
        return solveArm(m->side[s], s, S1, C.rot, H, st->haveElbow[s] ? &st->elbow[s] : nullptr, t.pole[s], limHeld);
    });
    // A hand's wrist and grip pushed out of the body (its weapon with it).
    float      pushedBy[2]{0.f, 0.f}; // (the Pose Studio's: Placed::pushed)
    const auto pushOut = [&](int s, rigpose::Rigid& H)
    {
        float by = 0.f;
        for (int round = 0; round < 2 && lim.body; round++)
        {
            glm::vec3   pw, pg;
            const float dw = agbody::depthIn(bodyNow, rigpose::apply(H, m->side[s].W), handClear, &pw);
            const float dg = agbody::depthIn(bodyNow, rigpose::apply(H, m->side[s].grip.pos), handClear, &pg);
            if (dw <= 0.f && dg <= 0.f)
            {
                break;
            }
            H.pos += dw > dg ? pw : pg;
            by += glm::length(dw > dg ? pw : pg);
        }
        pushedBy[s] = za::max(pushedBy[s], by);
    };
    // The goals' hand motions (rest -> now).
    rigpose::Rigid Hm[2], free[2];
    float          easing[2]{0.f, 0.f}; // (Placed::easing)
    for (int s = 0; s < 2; s++)
    {
        const Side&     sd       = m->side[s];
        const glm::vec3 S1       = rigpose::apply(C, sd.S);
        const float     sideSign = s == 0 ? -1.f : 1.f;
        rigpose::Rigid  want;
        bool            haveWant = true;
        Goal            g        = t.goal[s];
        if (s == 1 && t.second)
        {
            g = Goal::None; // (worked out after the right hand's weapon, below)
        }
        if (g == Goal::Frame)
        {
            want = compose(t.weapon[s], inverse(t.offset[s]));
        }
        else if (g == Goal::Point)
        {
            want.pos           = t.weapon[s].pos;
            const glm::vec3 fw = norm(want.pos - S1, C.rot * glm::vec3{1.f, 0.f, 0.f});
            want.rot           = frameRot(fw, C.rot * glm::vec3{0.f, 0.f, 1.f});
        }
        else
        {
            haveWant = false;
        }
        // Hanging free: its wrist low by its side, the fist forward.
        rigpose::Rigid hang;
        {
            // (out from the body as the rest pose's upper arm, not along the torso's side)
            const glm::vec3 wrist = S1 + C.rot * glm::normalize(glm::vec3{hangDir.x, hangOut * sideSign, hangDir.z}) *
                                             (0.8f * (sd.Lu + sd.Lf)); // (its elbow bent as at rest: no web stretched)
            const glm::quat hr    = frameRot(C.rot * glm::vec3{0.6f, 0.f, -0.8f},
                                             C.rot * glm::vec3{0.f, -sideSign * 0.3f, 1.f});
            hang.rot              = glm::normalize(hr * glm::inverse(sd.grip.rot));
            hang.pos              = wrist - hang.rot * sd.W;
        }
        if (s == 1 && !haveWant && t.offKeyed)
        {
            // (the pose keys' free off hand: its hanging place moved, model space, its blends onto and off a grip from
            // here too; its turn laid on after the solve, below)
            hang.pos += t.freeOff.pos;
        }
        Hm[s] = haveWant ? compose(want, inverse(sd.grip)) : hang;
        if (t.fk[s])
        {
            Hm[s] = t.fkHand[s]; // (the Rig Studio's animation: the hand where its arm bones have it, vr_rigseq.cpp)
        }
        else if (s == 0 && t.reaching)
        {
            // (a weapon lying out of its reach: the hand comes from hanging towards it as it nears, not stretched at
            // it from afar)
            const float away = glm::length(rigpose::apply(Hm[s], sd.W) - S1) / (sd.Lu + sd.Lf);
            Hm[s] = blendAbout(S1, sd.W, hang, Hm[s], 1.f - geom::smoothstep(reachNear, reachFar, away, 1e-4f));
        }
        pushOut(s, Hm[s]);
        // A goal that jumps (on its chest: a weapon taken up into the carry, a kick, a key's
        // change) eased into from where the hand was drawn, round the shoulder, over a time as long as the jump.
        const rigpose::Rigid rel  = compose(inverse(C), Hm[s]);
        const glm::vec3      relW = rigpose::apply(rel, sd.W);
        if (st->relN[s] >= 2 && dt > 0.f && st->haveDrawn[s])
        {
            const float k    = (1.f / 90.f) / dt;
            float       jump = glm::length(relW - 2.f * st->relW[s][0] + st->relW[s][1]) * k * k;
            if ((lod.reusedSince || lod.reusedBefore) && lod.relDt > 0.f)
            {
                // (vr_agarms_lod: the samples apart by unequal times, frames reused between: the change of its speed
                // over both, at 90 Hz, as the even samples' measure gives it)
                const glm::vec3 a = ((relW - st->relW[s][0]) / dt - (st->relW[s][0] - st->relW[s][1]) / lod.relDt) *
                                    (2.f / (dt + lod.relDt));
                jump              = glm::length(a) * (1.f / 90.f) * (1.f / 90.f);
            }
            if (jump > jumpEase &&
                !(t.strike && !(oldWaysBits & 32))) // (a strike's goal is the blow itself: Targets::strike)
            {
                st->easeFrom[s] = st->drawnRel[s];
                st->easeT[s]    = 0.f;
                st->easeDur[s]  = za::clamp(jump / jumpEaseRate, jumpEaseLeast, jumpEaseMost);
            }
        }
        st->relW[s][1] = st->relW[s][0];
        st->relW[s][0] = relW;
        st->relN[s]    = za::min(st->relN[s] + 1, 2);
        if (st->easeT[s] < st->easeDur[s])
        {
            st->easeT[s] += dt;
            const float     w    = geom::smoothstep(0.f, 1.f, st->easeT[s] / za::max(st->easeDur[s], 1e-3f), 1e-4f);
            const glm::quat turn = Hm[s].rot;
            easing[s]            = 1.f - w;
            Hm[s]                = blendAbout(S1, sd.W, compose(C, st->easeFrom[s]), Hm[s], w);
            if (g == Goal::Frame && !(s == 0 && t.reaching))
            {
                // (a weapon's turn never eased (its drawn line the server's, where its shots go): the
                // hand's place eased, turned as its weapon wants about its grip
                const glm::vec3 gp = rigpose::apply(Hm[s], sd.grip.pos);
                Hm[s].rot          = turn;
                Hm[s].pos          = gp - turn * sd.grip.pos;
            }
            pushOut(s, Hm[s]);
        }
        free[s] = Hm[s];
    }
    // An arm solved: a weapon's hand turned as its weapon wants; a fist (a point) or a free hand with its wrist
    // straight (the hand as the rest pose has it on its forearm: turned with the forearm, a few rounds).
    const auto prevOf    = [&](int s) { return st->haveElbow[s] ? &st->elbow[s] : nullptr; };
    const auto solveSide = [&](int s, rigpose::Rigid H, Goal g)
    {
        const Side&     sd = m->side[s];
        const glm::vec3 S1 = rigpose::apply(C, sd.S);
        if (g == Goal::Frame)
        {
            st->foreGoal[s] = -1;
            return solveArm(sd, s, S1, C.rot, H, prevOf(s), t.pole[s], limHeld);
        }
        const glm::vec3 grip = rigpose::apply(H, sd.grip.pos), wrist = rigpose::apply(H, sd.W);
        const auto      placeHand = [&](rigpose::Rigid& h)
        { h.pos = g == Goal::Point ? grip - h.rot * sd.grip.pos : wrist - h.rot * sd.W; };
        if (warm && st->foreGoal[s] == static_cast<int>(g) && lastFrame >= 0 && frameNow - lastFrame <= lodEveryMost)
        {
            // vr_agarms_warm: started from the forearm's last turn (on the chest), mostly settled at once (one or two
            // solves, not up to four); not settled in as many rounds: solved from the goal's turn as before
            rigpose::Rigid h = H;
            h.rot            = glm::normalize(C.rot * st->foreRel[s]);
            placeHand(h);
            ArmOut w = solveArm(sd, s, S1, C.rot, h, prevOf(s), t.pole[s], g == Goal::None ? lim : limHeld);
            for (int round = 0; round < 3; round++)
            {
                if (za::abs(glm::dot(h.rot, w.F.rot)) > 0.99996f)
                {
                    st->foreRel[s] = glm::normalize(glm::inverse(C.rot) * w.F.rot);
                    return w;
                }
                h.rot = w.F.rot;
                placeHand(h);
                w = solveArm(sd, s, S1, C.rot, h, prevOf(s), t.pole[s], g == Goal::None ? lim : limHeld);
            }
        }
        ArmOut a = solveArm(sd, s, S1, C.rot, H, prevOf(s), t.pole[s], g == Goal::None ? lim : limHeld);
        for (int round = 0; round < 3; round++)
        {
            if (round > 0 && za::abs(glm::dot(H.rot, a.F.rot)) > 0.99996f) // (its forearm's turn settled: within a degree)
            {
                break;
            }
            H.rot = a.F.rot;
            placeHand(H);
            a = solveArm(sd, s, S1, C.rot, H, prevOf(s), t.pole[s], g == Goal::None ? lim : limHeld);
        }
        st->foreGoal[s] = static_cast<int>(g);
        st->foreRel[s]  = glm::normalize(glm::inverse(C.rot) * a.F.rot);
        return a;
    };
    // The right arm, then its weapon where its hand is.
    arms[0] = solveSide(0, Hm[0], t.goal[0]);
    out     = Placed{};
    if (t.goal[0] == Goal::Frame)
    {
        out.on[0]     = true;
        out.weapon[0] = compose(compose(arms[0].H, m->side[0].grip), t.offset[0]);
    }
    // The off hand on the right weapon's second grip (within reach, its wrist turning within reason), or under and
    // round the right hand (a Cup), else as its own goal says.
    const auto cupHand = [&]()
    {
        const glm::vec3 at = rigpose::apply(arms[0].H, m->side[0].grip.pos) + C.rot * glm::vec3{0.f, 1.2f, -2.5f};
        rigpose::Rigid  want;
        want.pos         = at;
        want.rot         = frameRot(C.rot * glm::vec3{1.f, 0.f, 0.f}, C.rot * glm::vec3{0.f, 0.f, 1.f});
        rigpose::Rigid h = compose(want, inverse(m->side[1].grip));
        if (t.offKeyed && out.on[0])
        {
            // (the pose keys' grip offset: the cup moved in the weapon's frame; its turn laid on after the solve, below)
            h.pos += out.weapon[0].rot * t.gripOff.pos;
        }
        return h;
    };
    bool cupping = t.cup && !t.second;
    if (cupping)
    {
        Hm[1] = cupHand();
    }
    bool leftDone  = false;
    bool releasing = false;
    if (!t.second || !out.on[0])
    {
        // (QC letting the second grip go, a one-handed swing, eased out round the shoulder
        // from where the hand held it, as the hold's own letting go)
        const bool release = st->haveGrip2 && st->grip2w > 0.f && dt > 0.f && t.goal[1] != Goal::Frame && !t.cup;
        st->grip2w         = release ? za::max(0.f, st->grip2w - dt / secondEase) : 0.f;
        st->held2          = false;
        const float w      = geom::smoothstep(0.f, 1.f, st->grip2w, 1e-4f);
        if (release && w > 0.001f)
        {
            const glm::vec3 S1 = rigpose::apply(C, m->side[1].S);
            Hm[1]              = blendAbout(S1, m->side[1].W, free[1], compose(C, st->grip2Rel), w);
            pushOut(1, Hm[1]);
            arms[1]   = solveArm(m->side[1], 1, S1, C.rot, Hm[1], prevOf(1), t.pole[1], lim);
            leftDone  = true;
            releasing = true;
        }
        else
        {
            st->grip2w    = 0.f;
            st->haveGrip2 = false;
        }
    }
    if (t.second && out.on[0])
    {
        // (beyond its reach the hand slides back along the weapon towards the right hand, as a short arm's does: at
        // most to 3 units before the grip)
        const glm::vec3 S1 = rigpose::apply(C, m->side[1].S);
        const float armLen = (m->side[1].Lu + m->side[1].Lf) * lim.stretchMost; // (as far as its IK stretch takes it)
        rigpose::Rigid at  = t.secondAt;
        if (t.offKeyed)
        {
            // (the pose keys' grip offset: the grip frame moved and turned about its point, the weapon's frame)
            at.pos += t.gripOff.pos;
            at.rot = glm::normalize(t.gripOff.rot * at.rot);
        }
        const float atX = at.pos.x;
        out.grip2GoalOn = true; // (rigsolve: for the studios' drags, vr_posestudio.cpp gripAsDrawn)
        out.grip2Goal   = compose(out.weapon[0], at); // (the hand's grip frame, as `hand[1]` is)
        rigpose::Rigid hl;
        float          reach   = 0.f;
        const auto     reachAt = [&](const rigpose::Rigid& a)
        {
            hl = compose(compose(out.weapon[0], a), inverse(m->side[1].grip));
            // (the authored rig: its shoulders at the arms' own joints, further out than the derived rig's: the
            // reach from where its clavicle brings the shoulder for this grip, as the arm's solve will have it)
            const glm::vec3 from = rig.authored ? solveArm(m->side[1], 1, S1, C.rot, hl, prevOf(1), t.pole[1], limHeld).S
                                                : S1;
            return glm::length(rigpose::apply(hl, m->side[1].W) - from);
        };
        const float okMost = lim.second * armLen;
        {
            // The same answer as the whole-unit steps and the bisection below (slideToReach; while the reach only grows
            // with the slide out), found by bisection and checked first at last frame's answer: a couple of solves, not
            // up to 19. The steps' places: x_k (k from 0, a unit each, at most 11, at 3 at least: where the steps stop).
            float xs[12];
            int   kmax = 0;
            for (int k = 0; k < 12; k++)
            {
                xs[k] = k == 0 ? atX : za::max(3.f, xs[k - 1] - 1.f);
                kmax  = k;
                if (xs[k] <= 3.f)
                {
                    break;
                }
            }
            rigpose::Rigid hls[12];
            float          rs[12];
            signed char    known[12]{};
            const auto     test = [&](int k)
            {
                if (!known[k])
                {
                    rigpose::Rigid a = at;
                    a.pos.x          = xs[k];
                    rs[k]            = reachAt(a);
                    hls[k]           = hl;
                    known[k]         = rs[k] <= okMost ? 1 : -1;
                }
                return known[k] > 0;
            };
            // (the first step that reaches: lo the last known not to, hi the first known to)
            int       lo = -1, hi = kmax + 1;
            const int g = za::clamp(st->slideK, 0, kmax);
            if (test(g))
            {
                hi = g;
                if (g > 0)
                {
                    (test(g - 1) ? hi : lo) = g - 1;
                }
            }
            else
            {
                lo = g;
            }
            while (hi - lo > 1)
            {
                const int mid         = (lo + hi) / 2;
                (test(mid) ? hi : lo) = mid;
            }
            const int k = hi <= kmax ? hi : kmax; // (none reaches: the last step's, as the steps leave it)
            test(k);
            reach      = rs[k];
            hl         = hls[k];
            at.pos.x   = hi > kmax && kmax == 11 && xs[11] > 3.f ? za::max(3.f, xs[11] - 1.f) : xs[k];
            st->slideK = k;
            if (lim.stretchMost > 1.f && at.pos.x < atX && at.pos.x > 3.f && reach <= okMost)
            {
                // The bisection's 7 halvings (each a choice: reaches or not), last frame's choices tried first: their
                // bracket's ends checked (reaches at its low end, not at its high end) give the same 7 choices.
                const float    lo0 = at.pos.x, hi0 = za::min(atX, at.pos.x + 1.f);
                rigpose::Rigid hlLo    = hl;
                float          reachLo = reach;
                const auto     tryX    = [&](float x, rigpose::Rigid& h, float& r)
                {
                    rigpose::Rigid a = at;
                    a.pos.x          = x;
                    r                = reachAt(a);
                    h                = hl;
                    return r <= okMost;
                };
                bool done = false;
                if (st->slideBits >= 0)
                {
                    float l = lo0, h = hi0;
                    for (int i = 0; i < 7; i++)
                    {
                        const float mid                          = (l + h) * 0.5f;
                        ((st->slideBits >> (6 - i)) & 1 ? l : h) = mid;
                    }
                    rigpose::Rigid hlL = hlLo, hlH;
                    float          rL = reachLo, rH = 0.f;
                    if ((l == lo0 || tryX(l, hlL, rL)) && (h == hi0 || !tryX(h, hlH, rH)))
                    {
                        at.pos.x = l;
                        hl       = hlL;
                        reach    = rL;
                        done     = true;
                    }
                }
                if (!done)
                {
                    float l = lo0, h = hi0;
                    int   bits = 0;
                    for (int i = 0; i < 7; i++)
                    {
                        const float    mid = (l + h) * 0.5f;
                        rigpose::Rigid hm;
                        float          rm = 0.f;
                        const bool     ok = tryX(mid, hm, rm);
                        bits              = bits << 1 | (ok ? 1 : 0);
                        if (ok)
                        {
                            l       = mid;
                            hlLo    = hm;
                            reachLo = rm;
                        }
                        else
                        {
                            h = mid;
                        }
                    }
                    st->slideBits = bits;
                    at.pos.x      = l;
                    hl            = hlLo;
                    reach         = reachLo;
                }
            }
        }
        // The studios' trials: the whole-unit steps, nothing kept between frames.
        const auto slideToReach = [&](rigpose::Rigid& grip)
        {
            const float startX   = grip.pos.x;
            float       distance = 0.f;
            for (int step = 0; step < 12; step++)
            {
                distance = reachAt(grip);
                if (distance <= lim.second * armLen || grip.pos.x <= 3.f)
                {
                    break;
                }
                grip.pos.x = za::max(3.f, grip.pos.x - 1.f);
            }
            if (lim.stretchMost > 1.f && grip.pos.x < startX && grip.pos.x > 3.f && distance <= lim.second * armLen)
            {
                // (with the IK stretch: the slide found to a hundredth of a unit, not in whole units: as its stretch
                // eases in or out the hand glides along the gun, never a unit's jump)
                float lo = grip.pos.x, hi = za::min(startX, grip.pos.x + 1.f); // (lo reaches, hi doesn't)
                for (int i = 0; i < 7; i++)
                {
                    rigpose::Rigid mid                              = grip;
                    mid.pos.x                                       = (lo + hi) * 0.5f;
                    (reachAt(mid) <= lim.second * armLen ? lo : hi) = mid.pos.x;
                }
                grip.pos.x = lo;
                distance   = reachAt(grip);
            }
            return distance;
        };
        slid              = atX - at.pos.x;
        const ArmOut tryL = solveArm(m->side[1], 1, S1, C.rot, hl, prevOf(1), t.pole[1], limHeld);
        // (a grip held is let go a little further than it is taken, no toggling at its edge)
        const bool keep = st->held2;
        // (the natural solve: its wrist flexes natWristFree before its elbow turns: so much more bend kept)
        bool can = reach <= (lim.second + (keep ? secondSlack : 0.f)) * armLen &&
                   tryL.bend <= lim.wrist + (keep ? secondBendSlack : 0.f) + (rig.authored ? authoredWristMore : 0.f) +
                                    natWristFree * (180.f / pi);
        out.grip2Reach = reach / za::max(armLen, 1e-3f);
        out.grip2Bend  = tryL.bend;
        out.grip2Keep  = reach <= (lim.second + secondSlack) * armLen &&
                         tryL.bend <= lim.wrist + secondBendSlack + (rig.authored ? authoredWristMore : 0.f) +
                                          natWristFree * (180.f / pi);
        out.grip2Fresh = reach <= lim.second * armLen &&
                         tryL.bend <= lim.wrist + (rig.authored ? authoredWristMore : 0.f) + natWristFree * (180.f / pi);
        if (t.trials > 0)
        {
            // (rigsolve4) The Rig Studio's Use grip N: each other hotspot tried as the one above (the slide in whole
            // units), nothing kept: no state touched, `hl` as it was.
            const rigpose::Rigid hlKept = hl;
            out.trials                  = za::min(t.trials, maxTrials);
            for (int i = 0; i < out.trials; i++)
            {
                rigpose::Rigid a = t.trialAt[i];
                if (t.offKeyed)
                {
                    a.pos += t.trialOff[i].pos;
                    a.rot = glm::normalize(t.trialOff[i].rot * a.rot);
                }
                const float  aX   = a.pos.x;
                const float  r    = slideToReach(a);
                const ArmOut tr   = solveArm(m->side[1], 1, S1, C.rot, hl, prevOf(1), t.pole[1], limHeld);
                out.trialNth[i]   = t.trialNth[i];
                out.trialSlid[i]  = za::max(0.f, aX - a.pos.x);
                out.trialTake[i]  = r <= okMost && tr.bend <= lim.wrist + (rig.authored ? authoredWristMore : 0.f) +
                                                                  natWristFree * (180.f / pi);
                out.trialReach[i] = tr.miss;
                out.trialWrist[i] = tr.turned;
            }
            hl = hlKept;
        }
        if (lim.debug >= 4.f)
        {
            Con_Printf("agarms second: reach %.1f of arm %.1f (%.2f), wrist bend %.0f, slid %.1f: %s; key offset %s %.2f %.2f %.2f\n",
                       reach,
                       armLen,
                       reach / za::max(armLen, 1e-3f),
                       tryL.bend,
                       atX - at.pos.x,
                       can ? "held" : "not",
                       t.offKeyed ? "on" : "off",
                       t.gripOff.pos.x,
                       t.gripOff.pos.y,
                       t.gripOff.pos.z);
        }
        const bool canNow = can;
        if (can != st->held2)
        {
            // (... and kept taken or let go a moment before it changes again)
            if (clTime - st->held2At < secondDwell)
            {
                can = st->held2;
            }
            else
            {
                st->held2At = clTime;
            }
        }
        st->held2 = can;
        {
            // ... and taken and let go over secondEase, the hand going round its shoulder between its free place and
            // the grip (pushed out of the body), not along the straight line through it.
            st->grip2w      = dt > 0.f ? za::clamp(st->grip2w + (can ? dt : -dt) / secondEase, 0.f, 1.f)
                                       : (can ? 1.f : st->grip2w);
            const float w   = geom::smoothstep(0.f, 1.f, st->grip2w, 1e-4f);
            st->grip2Rel    = compose(inverse(C), hl);
            st->haveGrip2   = true;
            out.grip2Easing = can != canNow || (st->grip2w > 0.f && st->grip2w < 1.f);
            held2           = w >= 0.5f;
            if (w >= 0.999f)
            {
                Hm[1]    = hl;
                arms[1]  = tryL;
                second   = tryL.miss;
                leftDone = true;
            }
            else if (w > 0.001f)
            {
                Hm[1] = blendAbout(S1, m->side[1].W, free[1], hl, w);
                pushOut(1, Hm[1]);
                arms[1]  = solveArm(m->side[1], 1, S1, C.rot, Hm[1], prevOf(1), t.pole[1], held2 ? limHeld : lim);
                second   = held2 ? glm::length(rigpose::apply(arms[1].H, m->side[1].grip.pos) -
                                               rigpose::apply(hl, m->side[1].grip.pos))
                                 : 0.f;
                leftDone = true;
            }
        }
    }
    if (!leftDone && !held2 && t.keyGun && t.second && out.on[0])
    {
        // (the pose key's On the Gun, the second grip out of reach and let go: cupping the right hand instead, as a gun
        // with no second grip is held; the change eased below as any change of the off hand's goal)
        cupping = true;
        Hm[1]   = cupHand();
    }
    if (!leftDone)
    {
        const Goal gl = cupping ? Goal::Point : t.second ? Goal::None : t.goal[1];
        arms[1]       = solveSide(1, Hm[1], gl);
        // (the pose keys' off-hand turn on a cup (the weapon's frame) or on the free hand (model space): laid on the
        // hand as solved, about its grip point, and held so: no change at none)
        const bool cupTurn = t.offKeyed && gl == Goal::Point && cupping && out.on[0] && za::abs(t.gripOff.rot.w) < 0.9999999f;
        const bool freeTurn  = t.offKeyed && gl == Goal::None && za::abs(t.freeOff.rot.w) < 0.9999999f;
        const bool pointTurn = !cupping && gl == Goal::Point &&
                               za::abs(t.pointTurn.w) < 0.9999999f; // (the dazzle shield's hand)
        if (cupTurn || freeTurn || pointTurn)
        {
            const glm::quat      axes = cupTurn ? out.weapon[0].rot : glm::quat{1.f, 0.f, 0.f, 0.f};
            const rigpose::Rigid by{cupTurn ? t.gripOff.rot : pointTurn ? t.pointTurn : t.freeOff.rot, glm::vec3{0.f}};
            arms[1] = solveSide(1, gripMoved(arms[1].H, m->side[1].grip, axes, by), Goal::Frame);
        }
    }
    out.held2  = held2;
    out.slid   = slid;
    out.cupped = cupping && !leftDone;
    // The off hand's goal changing (a grip let go, taken): eased a moment.
    {
        const int mode = held2 || releasing ? 3 : cupping ? 4 : static_cast<int>(t.goal[1]);
        if (mode != st->leftMode)
        {
            st->leftMode   = mode;
            st->leftModeAt = clTime;
        }
        const rigpose::Rigid now = arms[1].H;
        if (st->haveLeft && dt > 0.f && clTime - st->leftModeAt < 0.3)
        {
            const float    k = 1.f - za::exp(-dt / 0.06f);
            rigpose::Rigid eased;
            eased.rot = glm::slerp(st->left.rot, now.rot, k);
            eased.pos = glm::mix(st->left.pos, now.pos, k);
            if (glm::length(eased.pos - now.pos) > 0.3f || angleDeg(glm::inverse(eased.rot) * now.rot) > 4.f)
            {
                arms[1] = solveArm(m->side[1],
                                   1,
                                   rigpose::apply(C, m->side[1].S),
                                   C.rot,
                                   eased,
                                   prevOf(1),
                                   t.pole[1],
                                   held2 ? limHeld : lim);
            }
        }
        st->left     = arms[1].H;
        st->haveLeft = true;
    }
    if (t.goal[1] == Goal::Frame && !t.second && !t.cup)
    {
        out.on[1]     = true;
        out.weapon[1] = compose(compose(arms[1].H, m->side[1].grip), t.offset[1]);
    }
    // (a degenerate solve: the last kept, nothing placed)
    for (int s = 0; s < 2; s++)
    {
        for (const rigpose::Rigid* r : {&arms[s].U, &arms[s].F, &arms[s].H})
        {
            const float sum  = r->pos.x + r->pos.y + r->pos.z + r->rot.x + r->rot.y + r->rot.z + r->rot.w;
            za::U32     bits = 0;
            ZA_MEMCPY(&bits, &sum, sizeof(bits));
            if ((bits & 0x7f800000u) == 0x7f800000u || za::abs(sum) > 1e5f) // (NaN or infinite: exponent all ones)
            {
                out  = Placed{};
                j.ok = false;
                return;
            }
        }
    }
    for (int s = 0; s < 2; s++)
    {
        out.hand[s]          = compose(arms[s].H, m->side[s].grip);
        out.elbow[s]         = arms[s].elbow;
        out.shoulder[s]      = arms[s].S;
        out.clavicle[s]      = rigpose::apply(C, m->side[s].K);
        out.upperM[s]        = arms[s].U;
        out.foreM[s]         = arms[s].F;
        out.handM[s]         = arms[s].H;
        out.wristAt[s]       = rigpose::apply(arms[s].H, m->side[s].W);
        out.chest            = C;
        out.reach[s]         = arms[s].miss;
        out.limited[s]       = arms[s].limited;
        out.cleared[s]       = arms[s].cleared;
        out.tooNear[s]       = arms[s].tooNear;
        out.pushed[s]        = pushedBy[s];
        out.easing[s]        = easing[s];
        out.wrist[s]         = arms[s].turned;
        out.poleOff[s]       = arms[s].poleOff;
        out.poleWhy[s]       = arms[s].poleWhy;
        out.skinRetry[s]     = arms[s].skinRetry;
        out.stretch[s]       = arms[s].stretch;
        out.stretchMost      = st->stretchMost;
        out.retargetWant[s]  = retargeted.want[s];
        out.retargetFrom[s]  = retargeted.from[s];
        out.retargetMoved    = retargeted.moved;
        st->stretch[s]       = arms[s].stretch;
        st->bones[3 * s]     = arms[s].U;
        st->bones[3 * s + 1] = arms[s].F;
        st->bones[3 * s + 2] = arms[s].H;
        st->chest            = C;
        st->clav[s]          = arms[s].K;
        const glm::vec3 eNow = glm::inverse(C.rot) * (arms[s].elbow - arms[s].S);
        st->retryShare[s]    = arms[s].retryShare;
        st->clearTurn[s]     = arms[s].clearTurn;
        st->clearAxis[s]     = arms[s].clearAxis;
        st->clearDir[s]      = arms[s].clearDir;
        st->elbow[s]         = eNow;
        st->haveElbow[s]     = true;
        st->drawnRel[s]      = compose(inverse(C), arms[s].H);
        st->haveDrawn[s]     = true;
        lod.solvedClav[s]    = arms[s].K;
        lod.solvedTarget[s]  = asked[s];
    }
    // (vr_agarms_lod: this solve kept for the frames that reuse it)
    lod.solved      = out;
    lod.solvedShape = shapeOf(t);
    {
        // (its hands where a reuse carries them: a held weapon's hand on the weapon's target, the off hand on the right
        // weapon's when it holds or cups it, else on its chest; its elbows on its chest)
        glm::vec3 still[4];
        for (int s = 0; s < 2; s++)
        {
            const bool            held    = out.on[s] && t.goal[s] == Goal::Frame;
            const bool            onRight = s == 1 && !out.on[1] && (out.held2 || out.cupped) && out.on[0];
            const rigpose::Rigid& by      = held ? asked[s] : onRight ? asked[0] : C;
            still[s]                      = rigpose::apply(inverse(by), out.hand[s].pos);
            still[2 + s]                  = rigpose::apply(inverse(C), out.elbow[s]);
        }
        float moved = 0.f;
        for (int i = 0; i < 4 && lod.haveStill; i++)
        {
            moved = za::max(moved, glm::length(still[i] - lod.still[i]));
        }
        const int frames = za::max(1, frameNow - lod.solvedFrame);
        lod.settled      = lod.haveStill && moved <= lodStill * static_cast<float>(frames) && st->on >= 1.f &&
                           clTime - st->leftModeAt >= 0.3 && (st->grip2w <= 0.f || st->grip2w >= 1.f) &&
                           st->easeT[0] >= st->easeDur[0] && st->easeT[1] >= st->easeDur[1] &&
                           st->stretchMost == za::clamp(t.stretch, 1.f, agpose::stretchMost);
        for (int i = 0; i < 4; i++)
        {
            lod.still[i] = still[i];
        }
        lod.haveStill = true;
    }
    lod.solvedFrame  = frameNow;
    lod.relDt        = dt;
    lod.reusedBefore = lod.reusedSince;
    lod.reusedSince  = false;
    if (posed && rig.head >= 0)
    {
        const ragdoll::Bone& hb   = rig.bones[rig.head];
        const glm::vec3      head = rigpose::apply(posed[rig.head], (hb.pivot + hb.end) * 0.5f);
        for (int s = 0; s < 2; s++)
        {
            st->handHead[s] = rigpose::apply(arms[s].H, m->side[s].grip.pos) - head; // (the hand's middle, pose 0 -> now)
        }
        st->headAt        = head;
        st->handHeadFrame = frameNow;
    }
    j.C  = C;
    j.ok = true;
    j.us += (Sys_DoubleTime() - solveStart) * 1e6;
    (void)e;
}

bool solveFinish(SolveJob& j, Placed& result)
{
    result = j.out;
    if (!j.ok)
    {
        return false;
    }
    const entity_t*       e      = j.e;
    const aliashdr_t*     hdr    = j.hdr;
    const ragdoll::Rig&   rig    = *j.rig;
    const rigpose::Rigid* posed  = j.posed;
    const rigpose::Rigid* kick   = j.kick;
    const Targets&        t      = j.t;
    const Skin*           m      = j.m;
    Ent*                  st     = j.st;
    const Placed&         out    = j.out;
    const ArmOut(&arms)[2]       = j.arms;
    const rigpose::Rigid& C      = j.C;
    const int             num    = j.num;
    const float           second = j.second, slid = j.slid;
    const bool            held2 = j.held2;
    noteJerk(*j.lod, e, out);
    st->lastUs = static_cast<float>(j.us); // (batchFlush's order next frame)
    // vr_agarms_cost: the solves' time (each armed humanoid's arms a frame; not the measures below)
    state.costUs += j.us;
    state.costN++;
    const bool glitch = agglitch::watching(num) ||
                        poselive::measuring(num); // (the Pose Studio's Live tape measures its subject too)
    if (glitch || vr_agrunt_ik_tag.value >= 0.f)
    {
        // (the frames as drawn, near enough: the lerp's poses)
        const int frame = (e->frame >= 0 && e->frame < hdr->numframes) ? e->frame : 0;
        const int pose1 = e->previouspose >= 0 && e->previouspose < hdr->numposes
                              ? e->previouspose
                              : hdr->frames[frame].firstpose;
        const int pose2 = e->currentpose >= 0 && e->currentpose < hdr->numposes ? e->currentpose : pose1;
        const float blend = za::clamp(static_cast<float>(cl.time - e->lerpstart) / za::max(e->lerptime, 1e-3f), 0.f, 1.f);
        if (glitch)
        {
            noteGlitch(*m, *st, rig, posed, kick, t, out, arms, C, num, second, held2, hdr, pose1, pose2, blend);
        }
        if (vr_agrunt_ik_tag.value >= 0.f)
        {
            noteErr(*m, *st, hdr, pose1, pose2, blend, arms, C, second, slid, t.second, held2);
        }
    }
    hashPlaced(out, j.num);
    if (j.lim.debug >= 7.f && host_framecount % 36 == 0)
    {
        // vr_agrunt_ik_debug 7 (xbowelbow): each arm's elbow, where it went against its pole's own way: why it is held
        for (int s = 0; s < 2; s++)
        {
            const ArmOut&   a  = arms[s];
            const glm::vec3 pc = glm::inverse(C.rot) * t.pole[s];
            Con_Printf(
                "agarms elbow: %d %s side %d up %.2f (on its pole %.2f) off %.0f why %d pole %.2f %.2f %.2f | at w %.2f "
                "p %.2f sh %.2f pr %.2f b %.2f l %.2f | pole w %.2f p %.2f sh %.2f pr %.2f b %.2f l %.2f | retarget %.2f\n",
                num,
                e->model ? e->model->name : "?",
                s,
                a.dbgUpAt,
                a.dbgUpPole,
                a.poleOff,
                a.poleWhy,
                pc.x,
                pc.y,
                pc.z,
                a.dbgAt[0],
                a.dbgAt[1],
                a.dbgAt[2],
                a.dbgAt[3],
                a.dbgAt[4],
                a.dbgAt[5],
                a.dbgPole[0],
                a.dbgPole[1],
                a.dbgPole[2],
                a.dbgPole[3],
                a.dbgPole[4],
                a.dbgPole[5],
                out.retargetMoved);
        }
    }
    return true;
}

bool solveImpl(const entity_t*       e,
               const aliashdr_t*     hdr,
               const ragdoll::Rig&   rig,
               const Spec&           spec,
               const rigpose::Rigid* posed,
               const rigpose::Rigid* kick,
               const Targets&        t,
               Placed&               out)
{
    SolveJob& j = soloJob.get();
    j           = SolveJob{};
    j.e         = e;
    j.hdr       = hdr;
    j.rig       = &rig;
    j.spec      = spec;
    j.posed     = posed;
    j.kick      = kick;
    j.t         = t;
    if (!solvePrepare(j))
    {
        out = Placed{};
        return false;
    }
    solveCore(j);
    return solveFinish(j, out);
}

// the arms' jobs: the frame's queued solves (batchQueue's tickets index them), the first not run yet, whether batching.
struct Batch
{
    SolveJob jobs[maxBatch];
    int      n{0};
    int      ran{0};
    bool     on{false};
};
mem::ClientScene<Batch> batch{"batched arm solves"};
jobs::Site              solveSite{"armed humanoids' arms solves"}; // (its parallelFor: vr_jobs_sites)

using AfterSolve = za::FunctionRef<void(int ticket, const Placed* solved)>;

void batchFlushWith(int others, const AfterSolve* then)
{
    if (batch.get().ran >= batch.get().n && others <= 0)
    {
        return;
    }
    QVR_TRACY_SCOPE(tracyBatch, "armed arms: solve batch");
    const int from  = batch.get().ran;
    const int count = batch.get().n - from;
    batch.get().ran = batch.get().n;
    const double t0 = Sys_DoubleTime();
    // The longest first (by each one's last solve, Ent::lastUs): the caller and the helpers
    // then end together, not the caller waiting out one long solve a helper took last (threadpool1: the caller's wait
    // was a third of its share in combat_48). Ties keep the queue's order.
    int order[maxBatch];
    for (int i = 0; i < count; i++)
    {
        order[i] = from + i;
    }
    {
        const auto cost = [](int k) { return batch.get().jobs[k].st ? batch.get().jobs[k].st->lastUs : 0.f; };
        for (int i = 1; i < count; i++)
        {
            const int k  = order[i];
            int       at = i;
            for (; at > 0 && cost(order[at - 1]) < cost(k); at--)
            {
                order[at] = order[at - 1];
            }
            order[at] = k;
        }
    }
    // (each job writes only its own humanoid's Ent, Lod and job: the same results on any thread, in any order)
    jobs::parallelFor(solveSite,
                      static_cast<za::SizeT>(count + others),
                      1,
                      [&order, count, then](za::SizeT b, za::SizeT e)
    {
        for (za::SizeT i = b; i < e; i++)
        {
            const int at = static_cast<int>(i);
            if (at >= count)
            {
                (*then)(count - 1 - at, nullptr);
                continue;
            }
            SolveJob& j = batch.get().jobs[order[at]];
            solveCore(j);
            if (then)
            {
                (*then)(order[at], j.ready&& j.ok ? &j.out : nullptr);
            }
        }
    },
                      count + others > 1);
    if (count > 0)
    {
        state.batchedN += count;
        state.batchRuns++;
        state.batchUs += (Sys_DoubleTime() - t0) * 1e6;
    }
}

void batchFlush()
{
    batchFlushWith(0, nullptr);
}
} // namespace

bool solve(const entity_t*       e,
           const aliashdr_t*     hdr,
           const ragdoll::Rig&   rig,
           const Spec&           spec,
           const rigpose::Rigid* posed,
           const rigpose::Rigid* kick,
           const Targets&        t,
           Placed&               out)
{
    return solveImpl(e, hdr, rig, spec, posed, kick, t, out);
}

void batchBegin()
{
    batch.get().n = batch.get().ran = 0;
    // (in place: a single thread, or a debug mode that prints or notes from inside the solve)
    batch.get().on = jobs::workers() > 0 && vr_agrunt_ik_debug.value < 4.f && vr_agrunt_ik_tag.value < 0.f;
}

int batchQueue(const entity_t*       e,
               const aliashdr_t*     hdr,
               const ragdoll::Rig&   rig,
               const Spec&           spec,
               const rigpose::Rigid* posed,
               const rigpose::Rigid* kick,
               const Targets&        t)
{
    const int num = client::entityNumber(e);
    if (!batch.get().on || batch.get().n >= maxBatch || num <= 0 || agglitch::watching(num) || poselive::measuring(num))
    {
        batchFlush(); // (its state as the ones queued before it leave it: solved in place after them)
        return -1;
    }
    for (int i = 0; i < batch.get().n; i++)
    {
        if (batch.get().jobs[i].num == num && batch.get().jobs[i].ready)
        {
            batchFlush(); // (twice in a frame: the second after the first)
            return -1;
        }
    }
    SolveJob& j = batch.get().jobs[batch.get().n];
    j           = SolveJob{};
    j.e         = e;
    j.hdr       = hdr;
    j.rig       = &rig;
    j.spec      = spec;
    j.posed     = posed;
    j.kick      = kick;
    j.t         = t;
    j.num       = num;
    (void)solvePrepare(j); // (not ready: taken as none)
    return batch.get().n++;
}

bool batching()
{
    return batch.get().on;
}

void batchRun(int others, AfterSolve then)
{
    batchFlushWith(others, &then);
}

int takeNoRoom()
{
    const int n  = state.noRoom;
    state.noRoom = 0;
    return n;
}

bool batchPeek(int ticket, Placed& out)
{
    if (ticket < 0 || ticket >= batch.get().ran || !batch.get().jobs[ticket].ready || !batch.get().jobs[ticket].ok)
    {
        return false;
    }
    out = batch.get().jobs[ticket].out;
    return true;
}

bool batchTake(int ticket, Placed& out)
{
    if (ticket < 0 || ticket >= batch.get().n)
    {
        out = Placed{};
        return false;
    }
    batchFlush(); // (taken before batchRun: its solve now)
    SolveJob& j = batch.get().jobs[ticket];
    if (!j.ready)
    {
        out = Placed{};
        return false;
    }
    return solveFinish(j, out);
}

void batchEnd()
{
    batchFlush();
    batch.get().n = batch.get().ran = 0;
    batch.get().on                  = false;
}

bool lodReuse(const entity_t*       e,
              const aliashdr_t*     hdr,
              const ragdoll::Rig&   rig,
              const Spec&           spec,
              const rigpose::Rigid* posed,
              const rigpose::Rigid* kick,
              const Targets&        t,
              bool                  exact,
              Placed&               out)
{
    if (exact || vr_agarms_lod.value == 0.f)
    {
        return false;
    }
    const int num = client::entityNumber(e);
    Ent*      st  = num > 0 ? entOf(num, false) : nullptr;
    Lod*      lod = st ? &lodOf(*st) : nullptr;
    if (!st || st->model != e->model || lod->ent != num || lod->model != e->model || lod->solvedFrame < 0 ||
        lod->solvedShape != shapeOf(t) || !lod->settled || agglitch::watching(num) || poselive::measuring(num) ||
        vr_agrunt_ik_tag.value >= 0.f)
    {
        return false; // (never solved, its targets' shape changed, or measured: solved every frame)
    }
    // (the nearest view's distance; in view: its middle within any view's eyes and the margin, its size, lodRadius, round it)
    float dist = 0.f;
    bool  seen = false;
    lodSight(geom::vec(e->origin), dist, seen);
    if (dist <= za::max(vr_agarms_lod_near.value, 0.f))
    {
        state.nearN++;
        return false; // (near: every frame; within reach of the hands and weapons, a parry, a tug, a grab)
    }
    int every = za::clamp(static_cast<int>(seen ? vr_agarms_lod_far.value : vr_agarms_lod_unseen.value), 1, lodEveryMost);
    if (seen && vr_agarms_lod_distant_at.value > 0.f && dist > vr_agarms_lod_distant_at.value)
    {
        // (the distant tier: further still in view, solved less often again; never more often than Far in View)
        every = za::max(every, za::clamp(static_cast<int>(vr_agarms_lod_distant.value), 1, lodEveryMost));
    }
    const int gap = host_framecount - lod->solvedFrame;
    if (every <= 1 || gap >= every || (host_framecount + num) % every == 0)
    {
        state.turnN++;
        return false; // (its turn: solved; spread over the frames by its number)
    }
    const Skin* m = skinOf(e->model, hdr, rig, spec);
    if (!m)
    {
        return false;
    }
    QVR_TRACY_SCOPE(tracyReuse, "armed pose: arms reused (lod)");
    // Its arms carried by its chest since the solve; a weapon held by its target (its turn as the server aims it: the
    // shots go along the drawn line, vr_agrunt_shot_drawn), the hand holding it with it, the off hand on its second
    // grip or cupping it with the right weapon's.
    const rigpose::Rigid C           = chestNow(rig, m->chest, posed, kick);
    const Placed&        p           = lod->solved;
    const rigpose::Rigid byChest     = compose(C, inverse(p.chest));
    rigpose::Rigid       byWeapon[2] = {byChest, byChest};
    for (int s = 0; s < 2; s++)
    {
        if (p.on[s] && t.goal[s] == Goal::Frame)
        {
            byWeapon[s] = compose(t.weapon[s], inverse(lod->solvedTarget[s]));
        }
    }
    const rigpose::Rigid byHand[2] = {byWeapon[0],
                                      p.on[1]                 ? byWeapon[1]
                                      : (p.held2 || p.cupped) ? byWeapon[0]
                                                              : byChest};
    out                            = p;
    for (int s = 0; s < 2; s++)
    {
        if (p.on[s])
        {
            out.weapon[s] = compose(byWeapon[s], p.weapon[s]);
        }
        out.hand[s]          = compose(byHand[s], p.hand[s]);
        out.handM[s]         = compose(byHand[s], p.handM[s]);
        out.wristAt[s]       = rigpose::apply(byHand[s], p.wristAt[s]);
        out.upperM[s]        = compose(byChest, p.upperM[s]);
        out.foreM[s]         = compose(byChest, p.foreM[s]);
        out.elbow[s]         = rigpose::apply(byChest, p.elbow[s]);
        out.shoulder[s]      = rigpose::apply(byChest, p.shoulder[s]);
        out.clavicle[s]      = rigpose::apply(byChest, p.clavicle[s]);
        st->bones[3 * s]     = out.upperM[s];
        st->bones[3 * s + 1] = out.foreM[s];
        st->bones[3 * s + 2] = out.handM[s];
        st->clav[s]          = compose(byChest, lod->solvedClav[s]);
    }
    out.chest = C;
    st->chest = C;
    // (drawn this frame: not eased out; its clock left at the solve's, the next solve's step over the frames between)
    st->frame        = host_framecount;
    st->easeFrame    = host_framecount;
    lod->reusedSince = true;
    noteJerk(*lod, e, out);
    if (posed && rig.head >= 0)
    {
        const ragdoll::Bone& hb   = rig.bones[rig.head];
        const glm::vec3      head = rigpose::apply(posed[rig.head], (hb.pivot + hb.end) * 0.5f);
        for (int s = 0; s < 2; s++)
        {
            st->handHead[s] = rigpose::apply(out.handM[s], m->side[s].grip.pos) - head;
        }
        st->headAt        = head;
        st->handHeadFrame = host_framecount;
    }
    state.reusedN++;
    state.reusedUnseenN += seen ? 0 : 1;
    hashPlaced(out, num);
    return true;
}

bool drawnHandFromHeadImpl(int num, int side, glm::vec3& out, int& frame)
{
    const Ent* st = num > 0 ? entOf(num, false) : nullptr;
    if (!st || st->handHeadFrame < 0 || side < 0 || side > 1)
    {
        return false;
    }
    out   = st->handHead[side];
    frame = st->handHeadFrame;
    return true;
}

bool drawnHead(int num, glm::vec3& out)
{
    const Ent* st = num > 0 ? entOf(num, false) : nullptr;
    if (!st || st->handHeadFrame < 0)
    {
        return false;
    }
    out = st->headAt;
    return true;
}

bool active(const entity_t* e)
{
    const int num = client::entityNumber(e);
    Ent*      st  = num > 0 ? entOf(num, false) : nullptr;
    if (!st || st->model != e->model)
    {
        return false;
    }
    if (st->easeFrame != host_framecount)
    {
        const float dt = static_cast<float>(za::clamp(cl.time - st->time, 0.0, 0.25));
        st->time       = cl.time;
        st->easeFrame  = host_framecount;
        if (st->frame != host_framecount)
        {
            st->on = za::max(0.f, st->on - dt / onOut);
        }
    }
    return st->on > 0.f;
}

bool drawnArmBoneImpl(int num, const qmodel_t* model, const ragdoll::Rig& rig, int bone, glm::quat& rot, glm::vec3& pos)
{
    Ent* st = num > 0 && bone >= 0 ? entOf(num, false) : nullptr;
    // (posed last frame or the one before: a ragdoll made on the server's frame after the client's drawing)
    if (!st || st->model != model || st->on <= 0.f || st->frame < 0 || host_framecount - st->frame > 2)
    {
        return false;
    }
    for (int k = 0; k < numBones; k++) // (a hand on its forearm's bone: the forearm's, found first)
    {
        if (st->rigBone[k] != bone)
        {
            continue;
        }
        const rigpose::Rigid drawn = compose(st->bones[k], rigpose::key(rig, 0, bone));
        const float          w     = st->on * st->on * (3.f - 2.f * st->on); // (as drawn: rows' ease)
        rot                        = glm::normalize(glm::slerp(rot, drawn.rot, w));
        pos                        = glm::mix(pos, drawn.pos, w);
        if (k % 3 == 1 && st->rigBone[k + 1] == bone)
        {
            // (its hand on this forearm's bone: the hand's turn on it kept for its weapon, eased as drawn)
            const int            side  = k / 3;
            const rigpose::Rigid wrist = compose(inverse(st->bones[k]), st->bones[k + 1]);
            st->ragWrist[side].rot     = glm::normalize(glm::slerp(glm::quat{1.f, 0.f, 0.f, 0.f}, wrist.rot, w));
            st->ragWrist[side].pos     = wrist.pos * w;
            st->ragArms                = true;
        }
        return true;
    }
    return false;
}

bool ragdollWrist(int num, const qmodel_t* model, int side, rigpose::Rigid& out)
{
    const Ent* st = num > 0 && side >= 0 && side < 2 ? entOf(num, false) : nullptr;
    if (!st || st->model != model || !st->ragArms)
    {
        return false;
    }
    out = st->ragWrist[side];
    return true;
}

bool rows(const entity_t* e, const aliashdr_t* hdr, glm::vec4* out)
{
    for (int i = 0; i < blockRows; i++)
    {
        out[i] = glm::vec4{0.f};
    }
    out[1]        = glm::vec4{1.f / hdr->scale[0], 1.f / hdr->scale[1], 1.f / hdr->scale[2], 0.f};
    out[0]        = glm::vec4{hdr->scale_origin[0], hdr->scale_origin[1], hdr->scale_origin[2], 0.f};
    const Skin* m = nullptr;
    for (const auto& ptr : skins())
    {
        const Skin& s = *ptr;
        m             = (s.model == e->model && s.ok) ? &s : m;
    }
    if (!m)
    {
        return false;
    }
    const int  num = client::entityNumber(e);
    const Ent* st  = (num > 0 && active(e)) ? entOf(num, false) : nullptr;
    if (st)
    {
        out[0].w = st->on * st->on * (3.f - 2.f * st->on);
        for (int k = 0; k < numBones; k++)
        {
            const rigpose::Rigid& b = st->bones[k];
            out[2 + 2 * k]          = glm::vec4{b.rot.x, b.rot.y, b.rot.z, b.rot.w};
            out[3 + 2 * k]          = glm::vec4{b.pos, 0.f};
        }
        for (int s = 0; s < 2; s++)
        {
            out[3 + 6 * s].w = st->stretch[s] - 1.f; // (the IK stretch - 1: the upper arm's move row's w; RigArm)
        }
        out[18] = glm::vec4{st->chest.rot.x, st->chest.rot.y, st->chest.rot.z, st->chest.rot.w};
        out[19] = glm::vec4{st->chest.pos, 0.f};
        for (int s = 0; s < 2; s++)
        {
            const rigpose::Rigid& k = st->clav[s];
            out[22 + 2 * s]         = glm::vec4{k.rot.x, k.rot.y, k.rot.z, k.rot.w};
            out[23 + 2 * s]         = glm::vec4{k.pos, 0.f};
        }
    }
    for (int s = 0; s < 2; s++)
    {
        out[14 + 2 * s] = glm::vec4{m->side[s].E, 0.f};
        out[15 + 2 * s] = glm::vec4{m->side[s].W, 0.f};
        out[20 + s]     = glm::vec4{m->side[s].S, 0.f};
    }
    return true;
}

bool restHand(int kind, int side, glm::quat& hand, glm::quat& grip)
{
    for (const auto& ptr : skins())
    {
        const Skin& s = *ptr;
        if (s.kind != kind || !s.ok || side < 0 || side > 1)
        {
            continue;
        }
        const Side&     sd = s.side[side];
        const glm::vec3 x  = norm(sd.grip.pos - sd.W, glm::normalize(sd.W - sd.E));
        const glm::vec3 y  = norm(sd.hinge - x * glm::dot(sd.hinge, x), glm::vec3{0.f, 1.f, 0.f});
        hand               = glm::normalize(glm::quat_cast(glm::mat3{x, y, glm::cross(x, y)}));
        grip               = sd.grip.rot;
        return true;
    }
    return false;
}

namespace
{
// A hand this near its rest weapon's line holds it (units: restFist).
constexpr float fistHeldApart = 3.f;
// Per armed rig row (vr_hitreact_internal.hpp armedRigs): its fists' thumbs on the hinge frame's z side (restFist), one
// bit per model read off his grips (rigauto4: the one sign per kind that brings his Main and Off rows together, the
// same for both hands on every model: the grunt, the enforcer and the death knight; not the knight, nor AD's two, one
// body; the crossbow knight's left the other way from the death guard's: his arms' bones retargeted, adrigs2, so its
// hinge leans the other way). A new model: false, then Rig Studio's Seed from Hotspot shows which way its fist closes.
constexpr bool fistThumbFlipped[][2] =
    {{true, true}, {true, true}, {false, false}, {true, true}, {false, false}, {false, true}, {false, false}};

// Hand `side`'s rest frame from its elbow's hinge (restHand's: x from the wrist to the hand's middle, y the hinge
// square to it), as columns.
[[nodiscard]] glm::mat3 hingeFrame(const Side& sd)
{
    const glm::vec3 x = norm(sd.grip.pos - sd.W, glm::normalize(sd.W - sd.E));
    const glm::vec3 y = norm(sd.hinge - x * glm::dot(sd.hinge, x), glm::vec3{0.f, 1.f, 0.f});
    return glm::mat3{x, y, glm::cross(x, y)};
}

// The fist's hole (toward the thumb, square to the hand's x) of hand `side` of `s` when it holds the rest weapon (or a
// weapon's frame carried onto it, AD's): a blade or a fore-end across the hand runs through it, the thumb toward its
// tip or muzzle; a gun's handle runs down through it, the thumb toward its top. False: a free hand.
[[nodiscard]] bool heldHole(const Skin& s, int side, glm::vec3& hole)
{
    const Side&     sd      = s.side[side];
    const glm::vec3 c       = sd.grip.pos;
    const glm::vec3 x       = hingeFrame(sd)[0];
    const glm::vec3 ab      = s.gunMuzzle - s.gunRear;
    const float     t       = za::clamp(glm::dot(c - s.gunRear, ab) / za::max(glm::dot(ab, ab), 1e-4f), 0.f, 1.f);
    const bool      carried = za::abs(glm::dot(sd.grip.rot, s.gunRot)) < 0.9999f;
    if (!carried && glm::distance(c, s.gunRear + ab * t) > fistHeldApart)
    {
        return false;
    }
    const glm::vec3 gx = sd.grip.rot * glm::vec3{1.f, 0.f, 0.f}, gz = sd.grip.rot * glm::vec3{0.f, 0.f, 1.f};
    const glm::vec3 a = za::abs(glm::dot(gx, x)) < 0.6f ? gx : gz;
    hole              = norm(a - x * glm::dot(a, x), glm::vec3{0.f, 0.f, 1.f});
    return true;
}
} // namespace

bool restFist(int kind, int side, rigpose::Rigid& gripInFist, float& handLen)
{
    for (const auto& ptr : skins())
    {
        const Skin& s = *ptr;
        if (s.kind != kind || !s.ok || side < 0 || side > 1)
        {
            continue;
        }
        const Side&     sd = s.side[side];
        const glm::mat3 h  = hingeFrame(sd);
        glm::vec3       hole;
        if (!heldHole(s, side, hole))
        {
            // A free hand: closed as the other is on its weapon, mirrored (its hole in that hand's hinge frame, the
            // hinge's part turned: both hinges are cross(upper arm, forearm)); neither held: the hinge frame's z.
            const Side&     o  = s.side[1 - side];
            const glm::mat3 ho = hingeFrame(o);
            glm::vec3       other;
            hole = heldHole(s, 1 - side, other)
                       ? norm(h[0] * glm::dot(other, ho[0]) - h[1] * glm::dot(other, ho[1]) + h[2] * glm::dot(other, ho[2]),
                              h[2])
                       : h[2];
            hole = norm(hole - h[0] * glm::dot(hole, h[0]), h[2]);
        }
        // Its thumb's side of that line: away from the hinge frame's z (the thumb up on a forearm held out ahead from an
        // elbow below), or toward it on a model whose fist closes the other way round (fistThumbFlipped). (Neither the
        // weapon's way, toward a blade's tip or a gun's top, nor the hand's vertices' spread told it on every model.)
        const bool flipped = kind >= 0 && kind < static_cast<int>(sizeof(fistThumbFlipped) / sizeof(fistThumbFlipped[0])) &&
                             fistThumbFlipped[kind][side];
        hole              = (glm::dot(hole, h[2]) > 0.f) != flipped ? -hole : hole;
        const glm::quat f = glm::normalize(glm::quat_cast(glm::mat3{h[0], glm::cross(hole, h[0]), hole}));
        gripInFist        = rigpose::Rigid{glm::normalize(glm::inverse(f) * sd.grip.rot), glm::vec3{0.f}};
        handLen           = za::max(1.f, glm::distance(sd.W, sd.end));
        return true;
    }
    return false;
}

void clearErr()
{
    for (Err& e : state.errs)
    {
        e = Err{};
    }
}

bool reachErrImpl(int tag, float& missR, float& missL, float& second, glm::vec3* by)
{
    if (tag < 0 || tag >= errTags || state.errs[tag].n == 0)
    {
        return false;
    }
    const Err& e = state.errs[tag];
    missR        = e.miss[0];
    missL        = e.miss[1];
    second       = e.second;
    if (by)
    {
        by[0] = e.missBy[0];
        by[1] = e.missBy[1];
    }
    return true;
}

void printErr()
{
    Err t;
    int tags = 0;
    for (int i = 0; i < errTags; i++)
    {
        const Err& e = state.errs[i];
        if (e.n == 0)
        {
            continue;
        }
        tags++;
        t.n += e.n;
        t.gap = za::max(t.gap, e.gap);
        t.handRms += e.handRms;
        t.handMost = za::max(t.handMost, e.handMost);
        t.armLong  = za::max(t.armLong, e.armLong);
        t.armShort = za::min(t.armShort, e.armShort);
        t.torso    = za::max(t.torso, e.torso);
        t.miss[0]  = za::max(t.miss[0], e.miss[0]);
        t.miss[1]  = za::max(t.miss[1], e.miss[1]);
        t.second   = za::max(t.second, e.second);
        t.slid     = za::max(t.slid, e.slid);
        t.bend     = za::max(t.bend, za::max(e.bend, e.bendL));
        t.want2 += e.want2;
        t.held2 += e.held2;
        if (vr_agrunt_ik_debug.value >= 1.f || e.miss[0] > 0.5f || e.miss[1] > 0.5f || e.torso > 1.f)
        {
            // (short: the console wraps its lines. Tag; edges' squash and stretch; in the torso; reach short right,
            // left; the off hand slid back; wrist bends right, left; second grip held of wanted; the worst edge)
            Con_Printf("agt %d e %.2f %.2f g %.1f t %.1f s %.1f %.1f sl %.0f b %.0f %.0f h %d/%d w %d %d\n",
                       i,
                       e.armShort,
                       e.armLong,
                       e.grow,
                       e.torso,
                       e.miss[0],
                       e.miss[1],
                       e.slid,
                       e.bend,
                       e.bendL,
                       e.held2,
                       e.want2,
                       e.worst[0],
                       e.worst[1]);
        }
    }
    Con_Printf(
        "agarms: %d tags, %d frames: joint gap %.3f units (most), hand shape %.4f off (most edge, ratio), arm edges "
        "%.2f..%.2f of rest, in the torso %.2f units, reach short right %.2f / left %.2f units, off hand on its "
        "second grip %.2f units, wrist bend %.0f deg (most), second grip held %d of %d frames\n",
        tags,
        t.n,
        t.gap,
        t.handMost,
        t.armShort,
        t.armLong,
        t.torso,
        t.miss[0],
        t.miss[1],
        t.second,
        t.bend,
        t.held2,
        t.want2);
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

void secondTake(int ent)
{
    if (Ent* st = entOf(ent, false))
    {
        st->held2   = true;
        st->held2At = cl.time;
    }
}

} // namespace qvr::agarms

namespace
{


// vr_agarms_info: each armed model's skin (its rest joints in its body's space: QC's rows read them).
void info_f()
{
    for (const auto& ptr : skins())
    {
        const Skin& m = *ptr;
        if (!m.model)
        {
            continue;
        }
        if (!m.ok)
        {
            Con_Printf("agarms %s: no skin\n", m.model->name);
            continue;
        }
        const glm::vec3 an = m.anchor >= 0 ? m.rest[static_cast<za::SizeT>(m.anchor)] : glm::vec3{0.f};
        Con_Printf("agarms %s: torso %.1f, anchor vertex %d at %.1f %.1f %.1f\n",
                   m.model->name,
                   m.torso,
                   m.anchor,
                   an.x,
                   an.y,
                   an.z);
        const glm::vec3 gf = m.side[0].grip.rot * glm::vec3{1.f, 0.f, 0.f},
                        gu = m.side[0].grip.rot * glm::vec3{0.f, 0.f, 1.f};
        Con_Printf("  its rest gun: forward %.3f %.3f %.3f, up %.3f %.3f %.3f\n", gf.x, gf.y, gf.z, gu.x, gu.y, gu.z);
        for (int s = 0; s < 2; s++)
        {
            const Side& sd = m.side[s];
            Con_Printf(
                "  %s: shoulder %.1f %.1f %.1f, elbow %.1f %.1f %.1f, wrist %.1f %.1f %.1f, grip %.1f %.1f %.1f; upper "
                "%.1f fore %.1f; %d vertices, hand %d (bone %d), %d edges\n",
                s == 0 ? "right" : "left",
                sd.S.x,
                sd.S.y,
                sd.S.z,
                sd.E.x,
                sd.E.y,
                sd.E.z,
                sd.W.x,
                sd.W.y,
                sd.W.z,
                sd.grip.pos.x,
                sd.grip.pos.y,
                sd.grip.pos.z,
                sd.Lu,
                sd.Lf,
                static_cast<int>(sd.verts.size()),
                static_cast<int>(sd.hand.size()),
                sd.handBone,
                static_cast<int>(sd.edges.size() / 2));
        }
        const ragdoll::Rig*    rig = ragdoll::rigFor(const_cast<qmodel_t*>(m.model));
        const agbody::Proxies* px  = rig ? agbody::of(m.model, *rig, m.chest, m.torsoSides, m.torsoWide) : nullptr;
        if (px)
        {
            // (the rest pose's arms against its body: how far in each joint is as made)
            rigpose::Rigid rest[ragdoll::maxBones];
            for (int b = 0; b < rig->numBones; b++)
            {
                rest[b] = rigpose::key(*rig, 0, b);
            }
            const agbody::Posed q = agbody::pose(*px, rest, nullptr);
            for (int s = 0; s < 2; s++)
            {
                const Side& sd = m.side[s];
                float upperIn = 0.f; // (its upper arm's skin's deepest in the torso as made: the glitch finder's armpen at rest)
                for (const int v : sd.upper)
                {
                    upperIn = za::max(upperIn, agbody::depth(q, m.rest[static_cast<za::SizeT>(v)], 0.f));
                }
                Con_Printf(
                    "  %s at rest in the body: elbow %.1f, forearm %.1f, wrist %.1f, grip %.1f, upper arm's skin %.1f units; "
                    "clavicle %.1f %.1f %.1f, upper arm radius %.1f, %d cap edges\n",
                    s == 0 ? "right" : "left",
                    agbody::depth(q, sd.E, 0.f),
                    agbody::depth(q, (sd.E + sd.W) * 0.5f, 0.f),
                    agbody::depth(q, sd.W, 0.f),
                    agbody::depth(q, sd.grip.pos, 0.f),
                    upperIn,
                    sd.K.x,
                    sd.K.y,
                    sd.K.z,
                    sd.armR,
                    static_cast<int>(sd.shEdges.size() / 2));
                // (rigsolve3: the inner skin the torso clearing watches: how far off the bone, in its skin's radii,
                // and how far along it each vertex lies)
                for (const int v : sd.upperIn)
                {
                    float       t = 0.f;
                    const float d = segmentDistance(m.rest[static_cast<za::SizeT>(v)], sd.S, sd.E, &t);
                    Con_Printf("    inner skin vertex %d: %.2f radii off its bone, %.2f along it, %.1f from the chest's line\n",
                               v,
                               d / za::max(sd.armR, 1e-3f),
                               t,
                               segmentDistance(m.rest[static_cast<za::SizeT>(v)], m.c0, m.c1));
                }
            }
        }
    }
    agbody::print();
}

// vr_agarms_dump: each armed model's vertices (its rest place, its arm row) to the console (agv lines: the skin's
// check, scratch tools plot them).
void dump_f()
{
    for (const auto& ptr : skins())
    {
        const Skin& m = *ptr;
        if (!m.ok)
        {
            continue;
        }
        Con_Printf("agvmodel %s\n", m.model->name);
        for (za::SizeT v = 0; v < m.rest.size(); v++)
        {
            Con_Printf("agv %d %.2f %.2f %.2f %.3f %.3f %.0f %.2f %.2f %.2f %.3f\n",
                       static_cast<int>(v),
                       m.rest[v].x,
                       m.rest[v].y,
                       m.rest[v].z,
                       m.row[v].x,
                       m.row[v].y,
                       m.why[v].x,
                       m.why[v].y,
                       m.why[v].z,
                       m.why[v].w,
                       m.row[v].w);
        }
    }
}

// vr_agarms_cost: the arms' solves' time since the last (us each: one armed humanoid's arms a frame), then reset.
void cost_f()
{
    Con_Printf(
        "agarms cost: %d solves, %.2f us each; vr_agarms_lod: %d reused (%d out of view), %d solved near, %d far "
        "on their turn\n",
        state.costN,
        state.costN > 0 ? state.costUs / state.costN : 0.0,
        state.reusedN,
        state.reusedUnseenN,
        state.nearN,
        state.turnN);
    Con_Printf(
        "agarms jerk: far ones' in view, their drawn right hands' change of step a frame: %.4f units mean, %.3f "
        "most, %d over a unit (of %d)\n",
        state.jerkN > 0 ? state.jerkSum / state.jerkN : 0.0,
        state.jerkMost,
        state.jerkOver,
        state.jerkN);
    Con_Printf("agarms jobs: %d solves on the job threads in %d batches, the main thread %.1f us a batch (%d workers)\n",
               state.batchedN,
               state.batchRuns,
               state.batchRuns > 0 ? state.batchUs / state.batchRuns : 0.0,
               jobs::workers());
    state.batchedN = state.batchRuns = 0;
    state.batchUs                    = 0.0;
    state.costUs                     = 0.0;
    state.costN                      = 0;
    state.reusedN = state.reusedUnseenN = state.nearN = state.turnN = state.jerkN = state.jerkOver = 0;
    state.jerkSum                                                                                  = 0.0;
    state.jerkMost                                                                                 = 0.f;
}

} // namespace

bool qvr::agarms::shoulderLimits(const qmodel_t* model, int bone, ShoulderInfo& out)
{
    for (const auto& ptr : skins())
    {
        const Skin& m = *ptr;
        if (m.model != model || !m.ok)
        {
            continue;
        }
        const ragdoll::Rig* rig = ragdoll::rigFor(const_cast<qmodel_t*>(model));
        for (int s = 0; s < 2 && rig; s++)
        {
            const Side& sd = m.side[s];
            // (its upper arm: the rig's bone whose pivot is its shoulder)
            if (bone < 0 || bone >= rig->numBones || glm::length(rig->bones[bone].pivot - sd.S) > 0.5f)
            {
                continue;
            }
            out.side     = s;
            out.chest    = m.chest;
            out.clavicle = sd.K;
            out.shoulder = sd.S;
            out.axis     = glm::normalize(glm::vec3{coneAxis.x, coneAxis.y * (s == 0 ? -1.f : 1.f), coneAxis.z});
            out.cone     = vr_agarms_shoulder_cone.value;
            out.twist    = vr_agarms_shoulder_twist.value;
            out.on       = vr_agarms_shoulder_cone.value > 0.f;
            return true;
        }
    }
    return false;
}

void qvr::agarms::hashMessage(const void* bytes, int n)
{
    hashBytes(state.msgHash, bytes, n);
    state.msgN++;
}

#ifndef QVR_NO_TESTS
void qvr::agarms::setOldWays(int bits)
{
    oldWaysBits = bits;
}

namespace qvr::agarms
{
int oldWaysImpl();
}
int qvr::agarms::oldWaysImpl()
{
    return oldWaysBits;
}
#endif

void qvr::agarms::resetModels()
{
    armPoses.clear();
    state.clear();
}

extern "C" byte* VR_AdArmedModelFile(const char* name, unsigned int* path_id); // (vr_monstermods.cpp)

void qvr::agarms::registerCommands()
{
    // vr_adarmed_dump <progs/vrdguard.mdl|progs/vrdcrossbow.mdl> <file>: the armed death guard's or crossbow knight's model as
    // made from AD's (vr_monstermods.cpp) written to a file, for make_rig2.py --mesh (never shipped: AD's mesh)
    Cmd_AddCommand("vr_adarmed_dump",
                   []
    {
        if (Cmd_Argc() < 3)
        {
            Con_Printf("usage: vr_adarmed_dump <model> <file>\n");
            return;
        }
        byte* data = VR_AdArmedModelFile(Cmd_Argv(1), nullptr);
        if (!data)
        {
            Con_Printf("adarmed dump: %s: not made (AD's data missing?)\n", Cmd_Argv(1));
            return;
        }
        const int  n  = com_filesize;
        FILE*      f  = fopen(Cmd_Argv(2), "wb");
        const bool ok = f && fwrite(data, 1, static_cast<size_t>(n), f) == static_cast<size_t>(n);
        if (f)
        {
            fclose(f);
        }
        VR_HeapFree(data);
        Con_Printf("adarmed dump: %s: %d bytes to %s: %s\n", Cmd_Argv(1), n, Cmd_Argv(2), ok ? "ok" : "FAIL");
    });
    Cmd_AddCommand("vr_agarms_cost", cost_f);
    Cmd_AddCommand("vr_agarms_info", info_f);
    Cmd_AddCommand("vr_agarms_dump", dump_f);
    // vr_agarms_hash: the arms' results and the ARMPOSE messages since vr_agarms_hash_reset, as hashes (two runs alike
    // when their poses are bit for bit the same)
    Cmd_AddCommand("vr_agarms_hash",
                   []
    {
        Con_Printf("agarms hash: %d results %016llx; %d armpose messages %016llx\n",
                   state.hashN,
                   state.hash,
                   state.msgN,
                   state.msgHash);
    });
    Cmd_AddCommand("vr_agarms_hash_reset",
                   []
    {
        state.hash    = 0;
        state.msgHash = 14695981039346656037ull;
        state.hashN = state.msgN = 0;
    });
    agglitch::registerCommands();
}
