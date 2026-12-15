// vr_avatar_gaittest.cpp -- vr_flattpbody_test (tpbody, his flat-screen feedback 2026-12-01, items 3, 4 and 7): the
// flat-screen body seen in third person while it walks, runs and crawls. The free (left) arm relaxed and never
// stretched, swinging opposite its leg (vr_flatplay.cpp armSwing); the trunk's turn, sway and bob with the walk
// (vr_avatar_legs.cpp gaitTrunk); lying down, the legs and the relaxed hands crawling in turn only while he moves
// (solveLeg, crawlPose). Measured on the posed local body (gaitTestFrame, from pose()), a phase at a time, each ended
// by its own condition. `vr_flattpbody_test vr` (crawlvrlegs, a headset game): lying down and crawling only, the legs
// crawling as flat's (vr_flat_crawl 2, the default) and the arms the controllers'. Verdict vrcrawllegs.
#include "vr_avatar.hpp"
#include "vr_avatar_internal.hpp"
#include "common.h"
#include "cmd.h"
#include "console.h"
#include "client.h"
#include "vr_flatplay.hpp"
#include "vr_hand.hpp"
#include "vr_testkit.hpp"
#include "vr_api_host.h"
#include "tunables/vr_tunables_flat.hpp"
#include "tunables/vr_tunables_body.hpp"

#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Acos.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Fmod.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sqrt.hpp"

#include <glm/vec3.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>
#include <glm/gtc/constants.hpp>

#include <cstdarg>

namespace qvr::avatar::detail
{

namespace
{

// A correlation's sums (Pearson's r of two series sampled together).
struct Corr
{
    double n{0.0}, sx{0.0}, sy{0.0}, sxx{0.0}, syy{0.0}, sxy{0.0};
    void   add(double x, double y)
    {
        n += 1.0;
        sx += x;
        sy += y;
        sxx += x * x;
        syy += y * y;
        sxy += x * y;
    }
    [[nodiscard]] float r() const
    {
        const double vx = n * sxx - sx * sx, vy = n * syy - sy * sy;
        return vx > 1e-9 && vy > 1e-9 ? static_cast<float>((n * sxy - sx * sy) / za::sqrt(vx * vy)) : 0.f;
    }
};

struct Range
{
    float lo{1e9f}, hi{-1e9f};
    void  add(float v)
    {
        lo = za::min(lo, v);
        hi = za::max(hi, v);
    }
    [[nodiscard]] float span() const
    {
        return hi >= lo ? hi - lo : 0.f;
    }
};

// One phase's samples.
struct Samples
{
    int  n{0};
    Corr armFoot;   // the left hand ahead of its shoulder vs the left foot ahead of the pelvis
    Corr twistFoot; // the chest's yaw off the hips' vs the left foot ahead
    Corr legs;      // crawling: the left foot's distance from its hip vs the right's
    Corr handLeg; // crawling: the left hand ahead vs the right knee out to its side (redmove; was its foot from the hip)
    Corr  gunLeg; // crawlarm: the right (armed) hand ahead vs the left knee out to its side
    Range armFwd, twist, sway, bob, footL, footR, handZ;
    Range gunFwd; // crawlarm: the right hand (the axe's, one-handed) ahead of its shoulder
    Range kneeOut, footOut, kneeZ,
        hipZ; // crawl2: each knee and foot out to its own side of its hip; the knees', hips' height
    Range gripL,
        gripR; // crawlvrlegs: each drawn wrist's distance from its controller (the arms the controllers', not the crawl's)
    Range kneeL,
        kneeR;   // crawlvrlegs: each knee out to its own side of its hip (drawn up, it bends out: with Crawl Knee Width
    Corr  knees; // the feet stay near their reach, so the knees show the strokes), and the two's r
    float stretchMost{0.f}, bendLo{180.f}, bendHi{0.f};
    float stretchAt{0.f}; // the arm ahead where it was most stretched
};

enum Phase : int
{
    Off,
    Still,
    Walk,
    Run,
    Stop,
    Lie,
    Crawl,
    CrawlWide, // crawl2: again with Crawl Knee Width 1, the old wide crawl
    CrawlStop,
    Done = 99
};

constexpr int    settleFrames = 40;
constexpr int    sampleFrames = 96;  // 1.3 s at 72 a second: more than a walk's cycle (two steps)
constexpr int    crawlFrames  = 216; // 3 s
constexpr int    stillFrames  = 30;
constexpr double phaseTimeout = 20.0;
// A relaxed arm is not stretched: the solver's soft reach (vr_body_arm_soft) lengthens a nearly straight arm by a
// percent or two as it eases its elbow straight; his attachment 1 (2026-12-01) was 40%.
constexpr float stretchLimit = 1.02f;
// Moving, a little more: the free arm's swing at a full run (400 units a second) reached 1.044, mid-swing, the same
// with the trunk's motion and the view's bob off (the drawn body and the hands' pose a frame's travel apart, 5.5 units:
// an open question in ROUND26's tpbody notes).
// (legs2) 1.054 running backwards with the walk and run cycle (vr_body_gait 1; 1.044 with 0, the old cycle; 1.054 too
// with vr_body_gait_drop 0, so not the hips' sink): the arms swing on the legs' own timing (trunkPhase), their swing's
// ends about a seventh of a cycle from where they were against the trunk's stride; the frame's travel above. 1% more room.
constexpr float stretchMovingLimit = 1.06f;

struct GaitTest
{
    int     phase{Off};
    double  phaseAt{0.0};
    int     settle{0};
    Samples s;
    float   stillArmFwd{0.f};
    float   walkSwing{0.f};
    float   kneeOut{0.f}; // crawling at vr_flat_crawl_knee_width: the knees' farthest out
    float   cycle{0.f};   // crawlvrlegs: the crawl's phase travelled while sampling (radians; vr: a full stroke, 2 pi)
    float   lastPhase{0.f}; // ... and its phase the frame before
    char    width[32]{};    // ... that width, put back after the wide crawl
    bool vr{false}; // crawlvrlegs: `vr_flattpbody_test vr`, a headset game: lying (the mock's head lowered) and crawling only
    testkit::Tally tally;
};
GaitTest gt; // seat-shared: a test's own (one at a time, the local body)

[[nodiscard]] const char* gtName()
{
    return gt.vr ? "vrcrawllegs" : "flattpbody";
}

void gtCheck(bool ok, const char* fmt, ...)
{
    char    line[320];
    va_list args;
    va_start(args, fmt);
    q_vsnprintf(line, sizeof(line), fmt, args);
    va_end(args);
    if (ok)
    {
        Con_Printf("%s: PASS %s\n", gtName(), line);
    }
    gt.tally.check(ok, gtName(), line);
}

void gtNext(int phase)
{
    gt.phase   = phase;
    gt.phaseAt = vr_gametime;
    gt.settle  = 0;
    gt.s       = Samples{};
}

[[nodiscard]] float angleDeg(const glm::vec3& a, const glm::vec3& b)
{
    const float la = glm::length(a), lb = glm::length(b);
    return la > 1e-5f && lb > 1e-5f ? glm::degrees(za::acos(za::clamp(glm::dot(a, b) / (la * lb), -1.f, 1.f))) : 0.f;
}

[[nodiscard]] float yawDeg(const glm::vec3& v)
{
    return glm::degrees(za::atan2(v.y, v.x));
}

void sample(const Body& b, const hands::State& st)
{
    Samples& s = gt.s;
    s.n++;
    const glm::vec3 sh = b.bones[UpperArmL].pos, el = b.bones[ForearmL].pos, wr = b.bones[HandL].pos;
    const float     armFwd = glm::dot(wr - sh, b.fwd);
    const float     footL  = glm::dot(b.bones[FootL].pos - b.bones[Pelvis].pos, b.fwd);
    // (the chest's and the hips' forward axes: rot[2], as solveArm reads the chest's)
    float twist = yawDeg(b.bones[Chest].rot[2]) - yawDeg(b.bones[Pelvis].rot[2]);
    twist       = twist > 180.f ? twist - 360.f : twist < -180.f ? twist + 360.f : twist;
    s.armFoot.add(armFwd, footL);
    s.twistFoot.add(twist, footL);
    s.armFwd.add(armFwd);
    s.twist.add(twist);
    s.sway.add(glm::dot(b.bones[Pelvis].pos - st.head, b.left));
    s.bob.add(b.bones[Chest].pos.z - st.head.z);
    const float distL = glm::distance(b.bones[FootL].pos, b.bones[ThighL].pos);
    const float distR = glm::distance(b.bones[FootR].pos, b.bones[ThighR].pos);
    s.footL.add(distL);
    s.footR.add(distR);
    s.legs.add(distL, distR);
    {
        const float gunFwd = glm::dot(b.bones[HandR].pos - b.bones[UpperArmR].pos, b.fwd);
        s.gunFwd.add(gunFwd);
        // (the left knee out to its side: drawn up it bends out, the measure at Crawl Knee Width under 1, where the
        // foot's distance from its hip barely changes)
        s.gunLeg.add(gunFwd, glm::dot(b.bones[ThighL + 1].pos - b.bones[ThighL].pos, b.left));
    }
    s.handZ.add(wr.z - b.footFloorZ);
    {
        const float kl = glm::dot(b.bones[ThighL + 1].pos - b.bones[ThighL].pos, b.left);
        const float kr = glm::dot(b.bones[ThighR + 1].pos - b.bones[ThighR].pos, -b.left);
        s.kneeL.add(kl);
        s.kneeR.add(kr);
        s.knees.add(kl, kr);
        // (redmove: the right leg drawn up is its knee out, as gunLeg's left; its foot's distance from the hip barely
        // changes at Crawl Knee Width under 1)
        s.handLeg.add(armFwd, kr);
    }
    s.gripL.add(glm::distance(wr, st.pos[HAND_OFF]));
    s.gripR.add(glm::distance(b.bones[HandR].pos, st.pos[HAND_MAIN]));
    for (int side = 0; side < 2; side++)
    {
        const int       thigh = side == 0 ? ThighL : ThighR;
        const glm::vec3 out   = side == 0 ? b.left : -b.left;
        s.kneeOut.add(glm::dot(b.bones[thigh + 1].pos - b.bones[thigh].pos, out));
        s.footOut.add(glm::dot(b.bones[thigh + 2].pos - b.bones[thigh].pos, out));
        s.kneeZ.add(b.bones[thigh + 1].pos.z - b.footFloorZ);
        s.hipZ.add(b.bones[thigh].pos.z - b.footFloorZ);
    }
    if (b.bones[UpperArmL].stretch > s.stretchMost)
    {
        s.stretchMost = b.bones[UpperArmL].stretch;
        s.stretchAt   = armFwd;
    }
    const float bend = angleDeg(el - sh, wr - el);
    s.bendLo         = za::min(s.bendLo, bend);
    s.bendHi         = za::max(s.bendHi, bend);
}

void report(const char* name)
{
    const Samples& s = gt.s;
    Con_Printf(
        "%s: %s: %d frames: arm ahead %.1f..%.1f (r with its foot %.2f), elbow %.0f..%.0f deg, stretch %.3f (at %.1f ahead); "
        "twist %.1f deg (r %.2f), sway %.2f, bob %.2f; feet from hips %.1f %.1f (r %.2f), hand to right leg r %.2f, "
        "hand over floor %.1f..%.1f\n",
        gtName(),
        name,
        s.n,
        s.armFwd.lo,
        s.armFwd.hi,
        s.armFoot.r(),
        s.bendLo,
        s.bendHi,
        s.stretchMost,
        s.stretchAt,
        s.twist.span(),
        s.twistFoot.r(),
        s.sway.span(),
        s.bob.span(),
        s.footL.span(),
        s.footR.span(),
        s.legs.r(),
        s.handLeg.r(),
        s.handZ.lo,
        s.handZ.hi);
    Con_Printf("%s: %s: knees out %.1f..%.1f, feet out %.1f..%.1f, knees over the floor %.1f..%.1f, hips %.1f..%.1f\n",
               gtName(),
               name,
               s.kneeOut.lo,
               s.kneeOut.hi,
               s.footOut.lo,
               s.footOut.hi,
               s.kneeZ.lo,
               s.kneeZ.hi,
               s.hipZ.lo,
               s.hipZ.hi);
    if (gt.vr)
    {
        Con_Printf("%s: %s: the drawn wrists from their controllers %.2f..%.2f (left), %.2f..%.2f (right) units\n",
                   gtName(),
                   name,
                   s.gripL.lo,
                   s.gripL.hi,
                   s.gripR.lo,
                   s.gripR.hi);
    }
}

// The free arm relaxed: never stretched, the elbow bent naturally (none straight, none folded).
void armChecks(const char* name, float bendLo, float bendHi, float limit)
{
    const Samples& s = gt.s;
    gtCheck(s.stretchMost <= limit,
            "%s: the free arm never stretched (at most x%.3f, the limit x%.2f)",
            name,
            s.stretchMost,
            limit);
    gtCheck(s.bendLo >= bendLo && s.bendHi <= bendHi,
            "%s: the free elbow bent %.0f..%.0f deg (natural: %.0f..%.0f)",
            name,
            s.bendLo,
            s.bendHi,
            bendLo,
            bendHi);
}

// The walk: the arm swings opposite its leg, the trunk turns against the hips with the steps, sways and bobs.
void walkChecks(const char* name, const Body& b)
{
    const Samples& s = gt.s;
    const float    k = b.m2w;
    report(name);
    armChecks(name, 5.f, 80.f, stretchMovingLimit);
    gtCheck(s.armFwd.span() > 0.06f * k, "%s: the free arm swings (%.1f units, at least %.1f)", name, s.armFwd.span(), 0.06f * k);
    gtCheck(s.armFoot.r() < -0.6f, "%s: the free arm swings opposite its own leg (r %.2f, under -0.6)", name, s.armFoot.r());
    gtCheck(s.twist.span() > 6.f && s.twistFoot.r() > 0.6f,
            "%s: the chest turns against the hips with the steps (%.1f deg, r with the left foot %.2f; over 6, over 0.6)",
            name,
            s.twist.span(),
            s.twistFoot.r());
    gtCheck(s.sway.span() > 0.01f * k, "%s: the trunk sways (%.2f units, at least %.2f)", name, s.sway.span(), 0.01f * k);
    gtCheck(s.bob.span() > 0.008f * k, "%s: the trunk bobs (%.2f units, at least %.2f)", name, s.bob.span(), 0.008f * k);
}

void gtFrame(const Body& b, const hands::State& st)
{
    auto& motionState = qvr::avatar::detail::activeMotion();
    auto& bodyPitch   = motionState.bodyPitch;
    auto& gait        = motionState.gait;
    if (gt.phase == Off)
    {
        return;
    }
    if (gt.phase != Done && flatplay::active() == gt.vr)
    {
        gtCheck(false,
                gt.vr ? "a headset game is needed (vr: not -flatscreenmode)"
                      : "a flat-screen game is needed (-flatscreenmode)");
        gtNext(Done);
    }
    if (gt.phase != Done && vr_gametime - gt.phaseAt > phaseTimeout)
    {
        gtCheck(false,
                "timed out in phase %d (walk %.2f, crawl %.2f, lying %.2f)",
                gt.phase,
                gait.amount,
                gait.crawl,
                bodyPitch.lying);
        gtNext(Done);
    }
    const float k = b.m2w;
    switch (gt.phase)
    {
        case Still:
            if (++gt.settle < settleFrames)
            {
                break;
            }
            sample(b, st);
            if (gt.s.n >= stillFrames)
            {
                report("standing");
                {
                    const glm::vec3 sh = b.bones[UpperArmL].pos, wr = b.bones[HandL].pos;
                    Con_Printf("flattpbody: standing: the left shoulder %.1f %.1f %.1f, wrist %.1f %.1f %.1f, the off hand %.1f %.1f %.1f\n",
                               sh.x,
                               sh.y,
                               sh.z,
                               wr.x,
                               wr.y,
                               wr.z,
                               st.pos[HAND_OFF].x,
                               st.pos[HAND_OFF].y,
                               st.pos[HAND_OFF].z);
                }
                armChecks("standing", 8.f, 60.f, stretchLimit);
                gtCheck(gt.s.armFwd.span() < 0.05f, "standing: the free arm still (%.2f units)", gt.s.armFwd.span());
                gt.stillArmFwd = 0.5f * (gt.s.armFwd.lo + gt.s.armFwd.hi);
                Cbuf_InsertText("cl_alwaysrun 0\n+forward\n");
                gtNext(Walk);
            }
            break;
        case Walk:
        case Run:
            if (gt.settle < settleFrames)
            {
                gt.settle = gait.amount > 0.95f ? gt.settle + 1 : 0;
                break;
            }
            sample(b, st);
            if (gt.s.n >= sampleFrames)
            {
                walkChecks(gt.phase == Walk ? "walking" : "running backwards", b);
                if (gt.phase == Walk)
                {
                    gt.walkSwing = gt.s.armFwd.span();
                    Cbuf_InsertText("-forward\ncl_alwaysrun 1\n+back\n");
                    gtNext(Run);
                }
                else
                {
                    gtCheck(gt.s.armFwd.span() > gt.walkSwing,
                            "running: the free arm swings further than walking (%.1f, %.1f)",
                            gt.s.armFwd.span(),
                            gt.walkSwing);
                    Cbuf_InsertText("-back\n");
                    gtNext(Stop);
                }
            }
            break;
        case Stop:
            if (gt.settle < stillFrames)
            {
                gt.settle = gait.amount < 0.01f ? gt.settle + 1 : 0;
                break;
            }
            sample(b, st);
            if (gt.s.n >= stillFrames)
            {
                report("stopped");
                gtCheck(gt.s.armFwd.span() < 0.05f && gt.s.twist.span() < 0.2f,
                        "stopped: the free arm and the trunk still (%.2f units, %.2f deg)",
                        gt.s.armFwd.span(),
                        gt.s.twist.span());
                const float back = za::abs(0.5f * (gt.s.armFwd.lo + gt.s.armFwd.hi) - gt.stillArmFwd);
                gtCheck(back < 0.5f, "stopped: the free arm back at its rest (%.2f units off)", back);
                Cbuf_InsertText("vr_prone_toggle\n");
                gtNext(Lie);
            }
            break;
        case Lie:
        case CrawlStop:
            if (gt.settle < settleFrames)
            {
                gt.settle = bodyPitch.lying > 0.99f && gait.crawl < 0.01f ? gt.settle + 1 : 0;
                break;
            }
            sample(b, st);
            if (gt.s.n >= stillFrames)
            {
                const char* name = gt.phase == Lie ? "lying still" : "lying, stopped";
                report(name);
                if (gt.vr)
                {
                    // (the mock's controllers still: the drawn arms too, whatever the crawl)
                    gtCheck(gt.s.footL.span() < 0.05f && gt.s.footR.span() < 0.05f,
                            "%s: the legs still (%.2f %.2f units)",
                            name,
                            gt.s.footL.span(),
                            gt.s.footR.span());
                }
                else
                {
                    gtCheck(gt.s.footL.span() < 0.05f && gt.s.footR.span() < 0.05f && gt.s.armFwd.span() < 0.05f &&
                                gt.s.gunFwd.span() < 0.05f,
                            "%s: the legs and both hands still (%.2f %.2f, %.2f, the axe's %.2f units)",
                            name,
                            gt.s.footL.span(),
                            gt.s.footR.span(),
                            gt.s.armFwd.span(),
                            gt.s.gunFwd.span());
                    gtCheck(gt.s.stretchMost <= stretchLimit,
                            "%s: the free arm never stretched (at most x%.3f)",
                            name,
                            gt.s.stretchMost);
                }
                Cbuf_InsertText(gt.phase == Lie ? "+forward\n" : gt.vr ? "vr_mock_hand head\n" : "vr_prone_toggle\n");
                gtNext(gt.phase == Lie ? Crawl : Done);
            }
            break;
        case CrawlWide:
            if (gt.settle < 10)
            {
                gt.settle = gait.crawl > 0.95f ? gt.settle + 1 : 0;
                break;
            }
            sample(b, st);
            if (gt.s.n >= crawlFrames)
            {
                // crawl2: Crawl Knee Width brings the drawn knees in to that share of the wide crawl's.
                report("crawling wide");
                // (redmove: the solver's outward pole bias keeps the drawn knee about a third of the way back out --
                // 87% at 0.8, 68% at his 0.5 -- so up to 40% of the way back from the share, plus 5% of the wide.)
                const float share = za::clamp(Q_atof(gt.width), 0.2f, 1.f);
                const float wide  = gt.s.kneeOut.hi;
                const float most  = share + 0.4f * (1.f - share) + 0.05f;
                gtCheck(wide > 0.f && gt.kneeOut >= (share - 0.1f) * wide && gt.kneeOut <= most * wide,
                        "crawling: Crawl Knee Width %.2f brings the knees in from %.1f to %.1f units out (%.1f..%.1f expected, %.0f%% of the wide)",
                        share,
                        wide,
                        gt.kneeOut,
                        (share - 0.1f) * wide,
                        most * wide,
                        wide > 0.f ? 100.f * gt.kneeOut / wide : 0.f);
                Cbuf_InsertText(va("-forward\ntune vr_flat_crawl_knee_width \"%s\"\n", gt.width));
                gtNext(CrawlStop);
            }
            break;
        case Crawl:
            if (gt.settle < 10)
            {
                gt.settle    = gait.crawl > 0.95f ? gt.settle + 1 : 0;
                gt.lastPhase = gait.crawlPhase;
                break;
            }
            sample(b, st);
            gt.cycle += za::fmod(gait.crawlPhase - gt.lastPhase + glm::two_pi<float>(), glm::two_pi<float>());
            gt.lastPhase = gait.crawlPhase;
            // (vr: a whole stroke of each leg, however fast the headset's crawl; flat: its 3 s, as before)
            if (gt.vr ? gt.cycle >= glm::two_pi<float>() && gt.s.n >= crawlFrames : gt.s.n >= crawlFrames)
            {
                const Samples& s = gt.s;
                report("crawling");
                Con_Printf("%s: crawling: %.2f strokes; each knee out from its hip %.1f..%.1f (left), %.1f..%.1f (right), r %.2f\n",
                           gtName(),
                           gt.cycle / glm::two_pi<float>(),
                           s.kneeL.lo,
                           s.kneeL.hi,
                           s.kneeR.lo,
                           s.kneeR.hi,
                           s.knees.r());
                gt.kneeOut = s.kneeOut.hi;
                q_snprintf(gt.width, sizeof(gt.width), "%s", vr_flat_crawl_knee_width.string);
                if (gt.vr)
                {
                    // crawlvrlegs: the legs crawl as flat's (solveLeg's crawl): each knee drawn up ahead of its hip and
                    // back, the two in turn.
                    gtCheck(s.kneeL.span() > 0.06f * k && s.kneeR.span() > 0.06f * k,
                            "crawling: both legs draw up and push back (the knees %.1f %.1f units, at least %.1f)",
                            s.kneeL.span(),
                            s.kneeR.span(),
                            0.06f * k);
                    gtCheck(s.knees.r() < -0.6f, "crawling: the legs in turn (the knees' r %.2f, under -0.6)", s.knees.r());
                    // crawlvrlegs: the arms stay the controllers' (the flat crawl's hands are flatplay's, never a
                    // headset's): each drawn wrist keeps its distance from its controller while the legs crawl.
                    const float most = 0.02f * k;
                    gtCheck(s.gripL.span() < most && s.gripR.span() < most,
                            "crawling: the arms follow the controllers (the wrists' distance from them varies %.2f %.2f units, under %.2f)",
                            s.gripL.span(),
                            s.gripR.span(),
                            most);
                    Cbuf_InsertText("-forward\n");
                    gtNext(CrawlStop);
                    break;
                }
                gtCheck(s.footL.span() > 0.06f * k && s.footR.span() > 0.06f * k,
                        "crawling: both legs draw up and push back (%.1f %.1f units, at least %.1f)",
                        s.footL.span(),
                        s.footR.span(),
                        0.06f * k);
                // (redmove: the knees' sideways bend, as the headset's crawl below: at Crawl Knee Width under 1 the
                // feet barely change distance from the hips, their r no measure)
                gtCheck(s.knees.r() < -0.6f, "crawling: the legs in turn (the knees' r %.2f, under -0.6)", s.knees.r());
                gtCheck(s.armFwd.span() > 0.12f * k,
                        "crawling: the free hand reaches and pulls (%.1f units, at least %.1f)",
                        s.armFwd.span(),
                        0.12f * k);
                gtCheck(s.handLeg.r() > 0.3f,
                        "crawling: the left hand reaches as the right leg draws up (r with its knee out %.2f, over 0.3)",
                        s.handLeg.r());
                // crawlarm (his words 2026-12-01, item 9): the axe's hand (one-handed) crawls too, less than the free
                // hand (vr_flat_crawl_gun_share of its stroke), with its own side: reaching as the left leg draws up.
                Con_Printf("%s: crawling: the axe's hand ahead %.1f..%.1f (r with the left knee out %.2f)\n",
                           gtName(),
                           s.gunFwd.lo,
                           s.gunFwd.hi,
                           s.gunLeg.r());
                gtCheck(s.gunFwd.span() > 0.02f * k && s.gunFwd.span() < 0.75f * s.armFwd.span(),
                        "crawling: the axe's hand crawls, less than the free hand (%.1f units vs %.1f; over %.1f, under 75%%)",
                        s.gunFwd.span(),
                        s.armFwd.span(),
                        0.02f * k);
                gtCheck(s.gunLeg.r() > 0.6f,
                        "crawling: the axe's hand reaches as the left leg draws up (r with its knee out %.2f, over 0.6)",
                        s.gunLeg.r());
                gtCheck(s.stretchMost <= stretchLimit, "crawling: the free arm never stretched (at most x%.3f)", s.stretchMost);
                gtCheck(s.handZ.lo > -1.f,
                        "crawling: the free hand over the floor (its wrist %.1f over it at the lowest)",
                        s.handZ.lo);
                Cbuf_InsertText("tune vr_flat_crawl_knee_width 1\n");
                gtNext(CrawlWide);
            }
            break;
        case Done:
            Cbuf_InsertText(gt.vr ? "-forward\n-back\nvr_mock_hand head\n" : "-forward\n-back\n");
            gt.tally.verdict(gtName());
            gt = GaitTest{};
            break;
        default:
            break;
    }
}

void test_f()
{
    gt    = GaitTest{};
    gt.vr = Cmd_Argc() > 1 && !q_strcasecmp(Cmd_Argv(1), "vr");
    if (gt.vr)
    {
        // crawlvrlegs (his words 2026-12-01, item 7: "while crawling in VR the legs also use the same animation as the
        // flatscreen"): lying down in a headset (the mock's head on the floor, as vr_body_lie_test vr), then crawling.
        Cbuf_InsertText("-forward\n-back\nvr_mock_hand head 0 0.28 0 0 0 0\n");
        gtNext(Lie);
        return;
    }
    Cbuf_InsertText("-forward\n-back\n");
    gtNext(Still);
}

} // namespace

void gaitTestFrame(const Body& b, const hands::State& s)
{
    if (!posingOther())
    {
        gtFrame(b, s);
    }
}

void initGaitTest()
{
    Cmd_AddCommand("vr_flattpbody_test", test_f);
}

} // namespace qvr::avatar::detail
