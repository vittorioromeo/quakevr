// The VR Pose Studio's Motion page (posepar3; vr_posepages.hpp, docs/vr-port/POSE_PARITY.md): the flat Rig Studio's
// Range of Motion window on the VR subject. The subject is drawn on its model's authored rig (vr_rig2.hpp,
// quakevr/rigs/<model>.rig2.txt) posed by the page: a joint stepped, its pose and limits stepped as values, swept
// through its range, a random pose within every limit, its limits drawn as lines; Follow Hand aims the joint at the off
// hand (the window's limb drag). Save writes the rig, Reload reads it again (the edits dropped).

#include "q_types.h"
#include "vr_posepages.hpp"
#include "vr_hand.hpp"
#include "vr_hands.hpp"
#include "vr_lines.hpp"
#include "vr_rig2.hpp"
#include "vr_rigpose.hpp"
#include "vr_rigstudio.hpp"
#include "vr_testkit.hpp"

#include "cvars/vr_cvars_misc_r.hpp"
#include "q_defs.h"
#include "common.h"
#include "cvar.h"
#include "cmd.h"
#include "console.h"
#include "render.h"
#include "client.h"
#include "gl_model.h"
#include "host.h"

#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/Strstr.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/String/String.hpp"

#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>
#include <glm/gtc/quaternion.hpp>

using namespace qvr;

namespace qvr::posestudio::motion
{
namespace
{

namespace D = posestudio::detail;
using rigpose::Rigid;

constexpr float degSteps[3]  = {1.f, 5.f, 15.f};
constexpr float unitSteps[3] = {0.05f, 0.25f, 1.f};
constexpr float dirSteps[3]  = {0.01f, 0.05f, 0.2f};
constexpr int   limitSamples = 16;

struct Value
{
    const char* name{""};
    int         kind{0}; // 0 a pose angle, 1 a limit (degrees), 2 a place (units), 3 a direction
    float*      v{nullptr};
};

struct State
{
    bool             on{false};
    const rig2::Rig* poseFor{nullptr};
    rig2::Pose       pose;
    Rigid            F[rig2::maxBones];
    int              joint{0};
    int              value{0};
    int              step{1};
    bool             showLimits{true};
    bool             follow{false};
    bool             dirty{false};
    int              sweepJoint{-1};
    float            sweepT{0.f};
    za::U32          seed{12345u};
    char             report[96]{"Faults: -"};
    int              reportFrame{-1000};
    bool             reportWanted{true};
};
State st; // seat-shared: the page's

[[nodiscard]] const qmodel_t* subjectModel()
{
    const Note* n = D::subject();
    return n && n->ent > 0 && n->ent < cl.num_entities ? cl_entities[n->ent].model : nullptr;
}

[[nodiscard]] rig2::Rig* rig()
{
    const qmodel_t* m = subjectModel();
    return m ? rig2::rigFor(m) : nullptr;
}

void ensurePose(const rig2::Rig& r)
{
    if (st.poseFor != &r)
    {
        st.pose         = rig2::restPose(r);
        st.poseFor      = &r;
        st.joint        = za::clamp(st.joint, 0, r.numBones - 1);
        st.sweepJoint   = -1;
        st.reportWanted = true;
    }
}

[[nodiscard]] bool movable(const rig2::Bone& b)
{
    return b.joint == rig2::Joint::Ball || b.joint == rig2::Joint::Hinge;
}

[[nodiscard]] const char* jointType(const rig2::Bone& b)
{
    return b.joint == rig2::Joint::Ball    ? "ball"
           : b.joint == rig2::Joint::Hinge ? "hinge"
           : b.joint == rig2::Joint::Fixed ? "fixed"
                                           : "root";
}

// The joint's values, the pose's first (as the window's sliders), then its rest place and limits.
int values(rig2::Rig& r, Value* out)
{
    rig2::Bone& b = r.bones[st.joint];
    glm::vec3&  a = st.pose.a[st.joint];
    int         n = 0;
    if (b.joint == rig2::Joint::Ball)
    {
        out[n++] = Value{"Swing X (fwd)", 0, &a.x};
        out[n++] = Value{"Swing Y (side)", 0, &a.y};
        out[n++] = Value{"Twist", 0, &a.z};
        out[n++] = Value{"Swing X min", 1, &b.swingX.x};
        out[n++] = Value{"Swing X max", 1, &b.swingX.y};
        out[n++] = Value{"Swing Y min", 1, &b.swingY.x};
        out[n++] = Value{"Swing Y max", 1, &b.swingY.y};
        out[n++] = Value{"Twist min", 1, &b.twist.x};
        out[n++] = Value{"Twist max", 1, &b.twist.y};
        out[n++] = Value{"Neutral X", 3, &b.neutral.x};
        out[n++] = Value{"Neutral Y", 3, &b.neutral.y};
        out[n++] = Value{"Neutral Z", 3, &b.neutral.z};
    }
    else if (b.joint == rig2::Joint::Hinge)
    {
        out[n++] = Value{"Bend", 0, &a.x};
        out[n++] = Value{"Bend min", 1, &b.range.x};
        out[n++] = Value{"Bend max", 1, &b.range.y};
        out[n++] = Value{"Axis X", 3, &b.axis.x};
        out[n++] = Value{"Axis Y", 3, &b.axis.y};
        out[n++] = Value{"Axis Z", 3, &b.axis.z};
    }
    out[n++] = Value{"Pivot X", 2, &b.pivot.x};
    out[n++] = Value{"Pivot Y", 2, &b.pivot.y};
    out[n++] = Value{"Pivot Z", 2, &b.pivot.z};
    out[n++] = Value{"End X", 2, &b.end.x};
    out[n++] = Value{"End Y", 2, &b.end.y};
    out[n++] = Value{"End Z", 2, &b.end.z};
    return n;
}

constexpr int maxValues = 24;

[[nodiscard]] float stepOf(int kind)
{
    return kind <= 1 ? degSteps[st.step] : kind == 2 ? unitSteps[st.step] : dirSteps[st.step];
}

[[nodiscard]] glm::vec3 worldOf(const Note& n, const glm::vec3& p)
{
    return n.space.origin + glm::angleAxis(glm::radians(n.space.yawDeg), glm::vec3{0.f, 0.f, 1.f}) * (p * n.space.scale);
}

[[nodiscard]] glm::vec3 modelOf(const Note& n, const glm::vec3& w)
{
    return glm::conjugate(glm::angleAxis(glm::radians(n.space.yawDeg), glm::vec3{0.f, 0.f, 1.f})) *
           (w - n.space.origin) / za::max(n.space.scale, 0.01f);
}

[[nodiscard]] glm::vec3 posed(const Rigid& f, const glm::vec3& p)
{
    return f.pos + f.rot * p;
}

void stepJoint(const rig2::Rig& r, int by)
{
    for (int i = 0; i < r.numBones; i++)
    {
        st.joint = ((st.joint + by) % r.numBones + r.numBones) % r.numBones;
        if (movable(r.bones[st.joint]))
        {
            break; // (the joints that move: a root or a fixed bone has nothing to pose)
        }
    }
    st.value = 0;
}

void nudge(rig2::Rig& r, float sign)
{
    Value     v[maxValues];
    const int n = values(r, v);
    if (n == 0)
    {
        return;
    }
    const Value& val = v[za::clamp(st.value, 0, n - 1)];
    *val.v += sign * stepOf(val.kind);
    if (val.kind == 0)
    {
        st.pose.a[st.joint] = rig2::clampAngles(r, st.joint, st.pose.a[st.joint]); // (a swing onto its ellipse)
    }
    else
    {
        st.dirty = true;
        r.generation += val.kind == 2 ? 1 : 0; // (a moved pivot or end: the drawn weights made again)
        st.pose.a[st.joint] = rig2::clampAngles(r, st.joint, st.pose.a[st.joint]);
    }
    st.sweepJoint   = -1;
    st.reportWanted = true;
}

void drawRig(const Note& n, const rig2::Rig& r)
{
    for (int b = 0; b < r.numBones; b++)
    {
        const rig2::Bone& bone = r.bones[b];
        const glm::vec4   c    = b == st.joint ? glm::vec4{1.f, 0.85f, 0.2f, 0.95f} : glm::vec4{0.6f, 0.9f, 1.f, 0.5f};
        lines::line(worldOf(n, posed(st.F[b], bone.pivot)), worldOf(n, posed(st.F[b], bone.end)), 0.2f, c, c);
    }
    if (!st.showLimits || st.joint < 0 || st.joint >= r.numBones || !movable(r.bones[st.joint]))
    {
        return;
    }
    // The joint's limits: its end at the edge of its range (a ball's swing ellipse, a hinge's arc)
    const rig2::Bone& bone = r.bones[st.joint];
    rig2::Pose        p    = st.pose;
    Rigid             F[rig2::maxBones];
    glm::vec3         prev{0.f}, first{0.f};
    const glm::vec4   c{1.f, 0.4f, 0.3f, 0.8f};
    const glm::vec3   pivot = worldOf(n, posed(st.F[st.joint], bone.pivot));
    const int         m     = bone.joint == rig2::Joint::Ball ? limitSamples : 8;
    for (int k = 0; k <= m; k++)
    {
        glm::vec3 a = st.pose.a[st.joint];
        if (bone.joint == rig2::Joint::Ball)
        {
            const float t  = 6.2831853f * static_cast<float>(k) / static_cast<float>(m);
            const float cx = za::cos(t), cy = za::sin(t);
            a.x = cx >= 0.f ? cx * bone.swingX.y : -cx * bone.swingX.x;
            a.y = cy >= 0.f ? cy * bone.swingY.y : -cy * bone.swingY.x;
        }
        else
        {
            a.x = glm::mix(bone.range.x, bone.range.y, static_cast<float>(k) / static_cast<float>(m));
        }
        p.a[st.joint] = rig2::clampAngles(r, st.joint, a);
        rig2::forward(r, p, F);
        const glm::vec3 e = worldOf(n, posed(F[st.joint], bone.end));
        lines::line(pivot, e, 0.06f, c, glm::vec4{glm::vec3{c}, 0.2f});
        if (k > 0)
        {
            lines::line(prev, e, 0.12f, c, c);
        }
        first = k == 0 ? e : first;
        prev  = e;
    }
    (void)first;
}

// --- the self-test -----------------------------------------------------------------------------------------------------

struct MotionTest
{
    int            step{-1};
    int            wait{0};
    float          was{0.f};
    glm::vec3      angWas{0.f};
    testkit::Tally tally;
};
MotionTest test; // seat-shared: the self-test's

void check(bool ok, const char* what)
{
    (void)test.tally.check(ok, "posestudio motion", what);
    if (ok)
    {
        Con_Printf("posestudio motion: PASS %s\n", what);
    }
}

void testEnd()
{
    test.step = -1;
    test.tally.verdict("posestudio motion");
}

} // namespace

const char* label(int slot)
{
    rig2::Rig* r = rig();
    if (r)
    {
        ensurePose(*r);
    }
    Value     v[maxValues];
    const int nv = r ? values(*r, v) : 0;
    switch (slot)
    {
        case 0:
            return st.on ? "Motion: On" : "Motion: Off";
        case 1:
            return r ? va("%s: %d joints", r->model.cStr(), r->numBones) : "no authored rig";
        case 2:
            return vr_rig2_dq.value != 0.f ? "Dual Quaternions: On" : "Dual Quaternions: Off";
        case 3:
            return "< Joint";
        case 4:
            return r ? va("%s (%s)", r->bones[st.joint].name, jointType(r->bones[st.joint])) : "-";
        case 5:
            return "Joint >";
        case 6:
            return "Random Pose";
        case 7:
            return "Reset All";
        case 8:
            return st.sweepJoint >= 0 ? "Sweeping..." : "Sweep";
        case 9:
            return "Reset Joint";
        case 10:
            return st.showLimits ? "Show Limits: On" : "Show Limits: Off";
        case 11:
            return st.report;
        case 12:
            return "< Value";
        case 13:
            if (nv == 0)
            {
                return "-";
            }
            else
            {
                const Value& val = v[za::clamp(st.value, 0, nv - 1)];
                return va("%s %.*f", val.name, val.kind == 3 ? 2 : val.kind == 2 ? 2 : 1, static_cast<double>(*val.v));
            }
        case 14:
            return "Value >";
        case 15:
        case 17:
            return va("%c %g",
                      slot == 15 ? '-' : '+',
                      static_cast<double>(stepOf(nv ? v[za::clamp(st.value, 0, nv - 1)].kind : 0)));
        case 16:
            return va("Step: %d of 3", st.step + 1);
        case 18:
            return st.dirty ? "Save *" : "Save";
        case 19:
            return "Reload";
        case 20:
            return st.follow ? "Follow Hand: On" : "Follow Hand: Off";
        default:
            return "";
    }
}

bool live(int slot)
{
    return slot == 0 || slot == 2 || (rig() != nullptr && (st.on || slot == 1));
}

void press(int slot)
{
    rig2::Rig* r = rig();
    if (slot == 0)
    {
        st.on = !st.on;
        D::say(st.on ? (r ? "the subject on its authored rig, posed here" : "Motion: this subject's model has no authored rig")
                     : "the subject as the game draws it");
        return;
    }
    if (slot == 2)
    {
        Cvar_SetValueQuick(&vr_rig2_dq, vr_rig2_dq.value != 0.f ? 0.f : 1.f);
        return;
    }
    if (!r)
    {
        return;
    }
    ensurePose(*r);
    Value     v[maxValues];
    const int nv = values(*r, v);
    switch (slot)
    {
        case 3:
        case 5:
            stepJoint(*r, slot == 3 ? -1 : 1);
            break;
        case 6:
            st.pose         = rig2::randomPose(*r, st.seed);
            st.sweepJoint   = -1;
            st.reportWanted = true;
            break;
        case 7:
            st.pose         = rig2::restPose(*r);
            st.sweepJoint   = -1;
            st.reportWanted = true;
            break;
        case 8:
            if (movable(r->bones[st.joint]))
            {
                st.sweepJoint = st.joint;
                st.sweepT     = 0.f;
            }
            break;
        case 9:
            st.pose.a[st.joint] = rig2::restAngles(*r, st.joint);
            st.reportWanted     = true;
            break;
        case 10:
            st.showLimits = !st.showLimits;
            break;
        case 11:
            st.reportWanted = true;
            break;
        case 12:
        case 14:
            st.value = nv > 0 ? ((st.value + (slot == 12 ? -1 : 1)) % nv + nv) % nv : 0;
            break;
        case 13:
        case 16:
            st.step = (st.step + 1) % 3;
            break;
        case 15:
        case 17:
            nudge(*r, slot == 15 ? -1.f : 1.f);
            break;
        case 18:
        {
            za::String path;
            D::say(rig2::save(*r, path) ? va("saved %s", path.cStr()) : va("could not write %s", path.cStr()));
            st.dirty = false;
            break;
        }
        case 19:
            rig2::reload();
            st.poseFor = nullptr;
            st.dirty   = false;
            D::say("the rig read again (the edits not saved dropped)");
            break;
        case 20:
            st.follow = !st.follow;
            D::say(st.follow ? "the joint aims at your off hand (within its limits)" : "the joint stays as posed");
            break;
        default:
            break;
    }
}

void frame()
{
    const Note* n = D::subject();
    rig2::Rig*  r = rig();
    if (!st.on || !n || !r)
    {
        return;
    }
    ensurePose(*r);
    if (st.sweepJoint >= 0 && st.sweepJoint < r->numBones)
    {
        st.sweepT += static_cast<float>(host_frametime);
        glm::vec3 a;
        if (rigstudio::romSweepAngles(*r, st.sweepJoint, st.sweepT, a))
        {
            st.pose.a[st.sweepJoint] = rig2::clampAngles(*r, st.sweepJoint, a);
        }
        else
        {
            st.pose.a[st.sweepJoint] = rig2::restAngles(*r, st.sweepJoint);
            Con_Printf("posestudio motion: sweep %s done\n", r->bones[st.sweepJoint].name);
            st.sweepJoint = -1;
        }
    }
    rig2::forward(*r, st.pose, st.F);
    const hands::State& s = hands::current();
    if (st.follow && s.valid && movable(r->bones[st.joint]))
    {
        // (the window's limb drag: the joint turned toward the off hand, its twist kept, within its limits)
        const rig2::Bone& bone   = r->bones[st.joint];
        const Rigid       parent = bone.parent >= 0 ? st.F[bone.parent] : Rigid{};
        const glm::vec3   from   = posed(st.F[st.joint], bone.pivot);
        const glm::vec3   dir    = modelOf(*n, s.unresolvedPos[HAND_OFF]) - from;
        if (glm::length(dir) > 0.5f)
        {
            st.pose.a[st.joint] = rig2::aimAngles(*r, st.joint, parent, glm::normalize(dir), st.pose.a[st.joint]);
            rig2::forward(*r, st.pose, st.F);
            st.reportWanted = true;
        }
    }
    rig2::drawPosed(n->ent, subjectModel(), st.F, r->numBones);
    drawRig(*n, *r);
    if (st.reportWanted && host_framecount - st.reportFrame > 18)
    {
        rig2::Faults f;
        if (rig2::measurePose(const_cast<qmodel_t*>(subjectModel()), st.pose, f))
        {
            const int k = f.seeThrough + f.flipped + f.collapsed + f.folds;
            q_snprintf(st.report,
                       sizeof(st.report),
                       k ? "Faults: %d (see %d, flip %d, fold %d)" : "Faults: none",
                       k,
                       f.seeThrough,
                       f.flipped,
                       f.folds);
        }
        st.reportFrame  = host_framecount;
        st.reportWanted = false;
    }
}

void stop()
{
    st.on         = false;
    st.follow     = false;
    st.sweepJoint = -1;
    st.poseFor    = nullptr;
}

// vr_posestudio_test_motion (the studio on, a shotgun grunt within reach: quakevr/scenarios/posestudio_pages.txt): the
// Motion page on the subject's authored rig: a random pose within every limit, Reset All, a ball joint swept to its end,
// a limit stepped and Reload dropping it, Follow Hand. Frame-driven; ends on "posestudio motion: N passed, M failed".
void testStart()
{
    test      = MotionTest{};
    test.step = 0;
    Con_Printf("posestudio motion: started\n");
}

void testFrame()
{
    if (test.step < 0)
    {
        return;
    }
    test.wait++;
    const Note* n    = D::subject();
    const auto  next = [](int s)
    {
        test.step = s;
        test.wait = 0;
    };
    constexpr int PageExtra = 5;
    rig2::Rig*    r         = rig();
    switch (test.step)
    {
        case 0:
            if (n && D::subjectClass() >= 0)
            {
                D::setPage(PageExtra + pages::Motion);
                motion::press(0);
                check(st.on && r != nullptr, va("Motion: On, the subject's rig (%s)", label(1)));
                if (!r)
                {
                    testEnd();
                    return;
                }
                motion::press(6);
                bool within = true, moved = false;
                for (int b = 0; b < r->numBones; b++)
                {
                    within = within && rig2::withinLimits(*r, b, st.pose.a[b], 0.05f);
                    moved  = moved || glm::length(st.pose.a[b] - rig2::restAngles(*r, b)) > 1.f;
                }
                check(within && moved, "Random Pose: moved, every joint within its limits");
                motion::press(7);
                bool rest = true;
                for (int b = 0; b < r->numBones; b++)
                {
                    rest = rest && glm::length(st.pose.a[b] - rig2::restAngles(*r, b)) < 0.01f;
                }
                check(rest, "Reset All: the rest pose");
                for (int i = 0; i < r->numBones && r->bones[st.joint].joint != rig2::Joint::Ball; i++)
                {
                    motion::press(5);
                }
                check(r->bones[st.joint].joint == rig2::Joint::Ball,
                      va("Joint >: a ball joint (%s)", r->bones[st.joint].name));
                motion::press(8);
                check(st.sweepJoint == st.joint, "Sweep: under way");
                next(1);
            }
            else if (test.wait > 600)
            {
                check(false, "timed out waiting for the subject");
                testEnd();
            }
            break;
        case 1:
            if (r && st.sweepJoint < 0)
            {
                check(glm::length(st.pose.a[st.joint] - rig2::restAngles(*r, st.joint)) < 0.01f,
                      va("Sweep: done in %.1f s, back at rest", static_cast<double>(st.sweepT)));
                check(ZA_STRSTR(st.report, "Faults") != nullptr && ZA_STRSTR(st.report, "-") == nullptr,
                      va("the pose measured (%s)", st.report));
                // a limit stepped (Swing X max +5), then Reload drops it
                for (int i = 0; i < maxValues && ZA_STRSTR(label(13), "Swing X max") == nullptr; i++)
                {
                    motion::press(14);
                }
                test.was = r->bones[st.joint].swingX.y;
                motion::press(17);
                check(za::fabs(r->bones[st.joint].swingX.y - (test.was + 5.f)) < 0.001f && st.dirty,
                      "+ 5: Swing X max on, Save *");
                const int joint = st.joint;
                motion::press(19);
                rig2::Rig* again = rig();
                check(again && za::fabs(again->bones[joint].swingX.y - test.was) < 0.001f && !st.dirty,
                      "Reload: the limit as in the file");
                st.joint    = joint;
                test.angWas = st.pose.a[st.joint];
                motion::press(20);
                next(2);
            }
            else if (test.wait > 72 * 60)
            {
                check(false, "timed out waiting for the sweep");
                testEnd();
            }
            break;
        case 2:
            if (r && test.wait > 10)
            {
                check(glm::length(st.pose.a[st.joint] - test.angWas) > 1.f &&
                          rig2::withinLimits(*r, st.joint, st.pose.a[st.joint], 0.05f),
                      "Follow Hand: the joint turned toward the off hand, within its limits");
                motion::press(20);
                motion::press(0);
                check(!st.on, "Motion: Off");
                testEnd();
            }
            break;
        default:
            break;
    }
}

} // namespace qvr::posestudio::motion
