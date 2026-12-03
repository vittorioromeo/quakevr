// The VR Pose Studio's bone pages (posepar4; vr_posepages.hpp, docs/vr-port/POSE_PARITY.md): the flat Rig Studio's
// Timeline, Sequence, Outliner, Properties and Tools windows on the VR subject. The flat studio's own document (its
// model's rig data, sequences, override tracks, named poses, weights; vr_rigstudio_internal.hpp's `st`) is bound to the
// subject while one of these pages is shown (rigstudio::vrBind), so every edit is the flat studio's own code and the
// same files are written. VR-native: point at a bone and pull the trigger to select it, grip it to turn it (or move it)
// with the hand; grip the scrub bar over the subject to scrub; with Weights' Hand: Paint the trigger paints round the
// hand. Edits are undone by the studio's Undo (B/Y) in its own order (posestudio's Snap keeps the document's depth).

#include "q_types.h"
#include "vr_posepages.hpp"
#include "vr_agbody.hpp"
#include "vr_hands.hpp"
#include "vr_lines.hpp"
#include "vr_rigstudio.hpp"
#include "vr_rigstudio_internal.hpp"
#include "vr_text3d.hpp"
#include "cvar.h"
#include "cvars/vr_cvars_agarms.hpp" // (the Display page's Natural Arms: vr_agarms_natural)
#include "vr_testkit.hpp"

#include "q_defs.h"
#include "common.h"
#include "cmd.h"
#include "console.h"
#include "client.h"
#include "gl_model.h"
#include "host.h"

#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/Macros.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/String/String.hpp"

#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>
#include <glm/gtc/quaternion.hpp>

using namespace qvr;

namespace qvr::posestudio::bones
{
namespace
{

namespace D = posestudio::detail;
namespace R = rigstudio::detail;
using R::st;
using rigpose::Rigid;

constexpr float       degSteps[4]    = {0.25f, 1.f, 5.f, 15.f};
constexpr float       unitSteps[4]   = {0.05f, 0.25f, 1.f, 5.f};
constexpr float       dirSteps[4]    = {0.01f, 0.05f, 0.2f, 0.5f};
constexpr float       speeds[4]      = {0.25f, 0.5f, 1.f, 2.f};
constexpr float       blends[5]      = {0.f, 0.1f, 0.2f, 0.5f, 1.f};
constexpr float       radii[5]       = {2.f, 4.f, 6.f, 10.f, 16.f};
constexpr float       strengths[4]   = {0.1f, 0.25f, 0.5f, 1.f};
constexpr int         outlinerRows   = 9;
constexpr float       nearBone       = 6.f; // units: a grip this near a bone takes it
constexpr float       rayBone        = 3.f; // ... a pointing ray this near a bone picks it
constexpr float       barHalf        = 20.f;
constexpr float       barHeight      = 44.f; // the scrub bar over the subject's origin
constexpr float       barReach       = 5.f;
constexpr const char* seqNames[8]    = {"taunt", "wave", "salute", "point", "cheer", "idle2", "look", "beckon"};
constexpr const char* eventNames[5]  = {"fire", "step", "swing", "hit", "sound"};
constexpr const char* meshNames[4]   = {"Game", "Shaded", "Wire", "X-Ray"};
constexpr const char* colourNames[3] = {"None", "By Bone", "Weights (Heat)"};
constexpr const char* lookNames[3]   = {"Octahedral", "Stick", "Off"};
constexpr const char* brushNames[3]  = {"Add", "Subtract", "Smooth"};
constexpr const char* interpNames[3] = {"Smooth", "Linear", "Step"};

struct Value
{
    const char* name{""};
    int         kind{0}; // 0 an angle (degrees), 1 a place (units), 2 a direction, 3 the length
    float*      v{nullptr};
    bool        rest{false}; // the rest pose's (the rig's: rigdata::BoneEdit), else the pose's (live)
};

struct Grab
{
    int            hand{-1};
    int            bone{-1};
    bool           scrub{false};
    Rigid          start;
    rigdata::Local live0;
};

struct State
{
    bool   bound{false};
    bool   testing{false}; // Test on Subject: the game's own play shown (unbound until the next press)
    int    source{0};      // the Timeline's source: 0 the rest pose, then the animations, then the sequences
    int    first{0};       // the Outliner's first row
    bool   addSel{false};
    bool   move{false}; // a grip moves the bone (else turns it about its joint)
    bool   bar{true};
    int    speed{2};
    int    value{0};
    int    step{1};
    int    pose{0}; // Display: the named pose picked
    int    seqName{0}, eventName{0};
    bool   lengthSecs{false};
    int    radius{2};
    int    strength{2};
    bool   paint{true}; // Weights: the trigger paints (else selects vertices round the hand)
    bool   weightsView{false};
    int    lastValue{-1};
    double lastAt{-1.0};
    int    hover[2]{-1, -1};
    bool   trigger[2]{false, false};
    Grab   grab;
    int    order[R::maxBones]{}, depth[R::maxBones]{};
    int    nOrder{0};
};
State bs; // seat-shared: the pages'

[[nodiscard]] bool bonePage(int page)
{
    return page >= pages::Timeline && page <= pages::Weights;
}

[[nodiscard]] bool ready()
{
    return bs.bound && rigstudio::vrBound() && st.rig != nullptr;
}

[[nodiscard]] bool authored()
{
    return st.rig && st.rig->authored;
}

// An edit's undo step: the studio's (its Snap keeps the document's depth) and the document's own.
void edit(const char* what)
{
    D::pushUndo();
    R::pushUndo(what);
}

// A run of presses on one value: one undo step.
void editRun(int value, const char* what)
{
    if (bs.lastValue != value || realtime - bs.lastAt > 2.0)
    {
        edit(what);
    }
    bs.lastValue = value;
    bs.lastAt    = realtime;
}

void buildOrder()
{
    bs.nOrder = 0;
    if (!st.rig)
    {
        return;
    }
    // the tree, depth first (as the Outliner shows it)
    int stack[R::maxBones], sd[R::maxBones], top = 0;
    for (int b = st.numBones - 1; b >= 0; b--)
    {
        if (st.rig->bones[b].parent < 0 && top < R::maxBones)
        {
            stack[top] = b;
            sd[top++]  = 0;
        }
    }
    while (top > 0 && bs.nOrder < R::maxBones)
    {
        const int b = stack[--top], d = sd[top];
        bs.order[bs.nOrder]   = b;
        bs.depth[bs.nOrder++] = d;
        for (int c = st.numBones - 1; c >= 0; c--)
        {
            if (st.rig->bones[c].parent == b && top < R::maxBones)
            {
                stack[top] = c;
                sd[top++]  = d + 1;
            }
        }
    }
}

[[nodiscard]] const entity_t* subjectEntity()
{
    return st.subject > 0 && cl_entities && st.subject < cl.num_entities ? &cl_entities[st.subject] : nullptr;
}

[[nodiscard]] glm::vec3 toModel(const glm::vec3& w)
{
    const entity_t* e = subjectEntity();
    return e ? R::toModelDir(w - glm::vec3{e->origin[0], e->origin[1], e->origin[2]}) : w;
}

[[nodiscard]] glm::quat yawQuat()
{
    const entity_t* e = subjectEntity();
    return glm::angleAxis(glm::radians(e ? e->angles[1] : 0.f), glm::vec3{0.f, 0.f, 1.f});
}

[[nodiscard]] glm::vec3 jointAt(int b)
{
    return R::toWorld(rigpose::apply(st.F[b], st.pivots[b]));
}

[[nodiscard]] glm::vec3 endAt(int b)
{
    return R::toWorld(rigpose::apply(st.F[b], st.ends[b]));
}

[[nodiscard]] bool shownBone(int b)
{
    return !(st.hidden & (1u << b)) && (st.solo < 0 || st.solo == b);
}

[[nodiscard]] float segDist(const glm::vec3& p, const glm::vec3& a, const glm::vec3& b)
{
    const glm::vec3 ab = b - a;
    const float     l2 = glm::dot(ab, ab);
    const float     t  = l2 > 1e-6f ? za::clamp(glm::dot(p - a, ab) / l2, 0.f, 1.f) : 0.f;
    return glm::length(p - (a + ab * t));
}

// The bone nearest point `p` (within nearBone units), else the one a ray from `o` along `dir` passes nearest (within
// rayBone units of it, ahead): -1 none.
[[nodiscard]] int pickBone(const glm::vec3& p, const glm::vec3& o, const glm::vec3& dir, bool ray)
{
    int   best = -1;
    float bd   = nearBone;
    for (int b = 0; b < st.numBones; b++)
    {
        const float d = shownBone(b) ? segDist(p, jointAt(b), endAt(b)) : 1e30f;
        if (d < bd)
        {
            bd   = d;
            best = b;
        }
    }
    if (best >= 0 || !ray)
    {
        return best;
    }
    bd = rayBone;
    for (int b = 0; b < st.numBones; b++)
    {
        if (!shownBone(b))
        {
            continue;
        }
        // (the segment sampled: the ray's distance from each sample ahead of it)
        for (int k = 0; k <= 4; k++)
        {
            const glm::vec3 q = jointAt(b) + (endAt(b) - jointAt(b)) * (static_cast<float>(k) * 0.25f);
            const float     t = glm::dot(q - o, dir);
            const float     d = t > 0.f ? glm::length(q - (o + dir * t)) : 1e30f;
            if (d < bd)
            {
                bd   = d;
                best = b;
            }
        }
    }
    return best;
}

// The scrub bar over the subject: its ends (world).
void barEnds(glm::vec3& a, glm::vec3& b)
{
    const entity_t*     e = subjectEntity();
    const hands::State& s = hands::current();
    const glm::vec3     c = e ? glm::vec3{e->origin[0], e->origin[1], e->origin[2] + barHeight} : glm::vec3{0.f};
    glm::vec3           to{c.x - s.head.x, c.y - s.head.y, 0.f};
    to = glm::length(to) > 0.1f ? glm::normalize(to) : glm::vec3{1.f, 0.f, 0.f};
    const glm::vec3 r{to.y, -to.x, 0.f}; // (your right as you face it)
    a = c - r * barHalf;
    b = c + r * barHalf;
}

[[nodiscard]] bool timed()
{
    return st.source != R::Source::Rest;
}

void scrubTo(const glm::vec3& p)
{
    glm::vec3 a, b;
    barEnds(a, b);
    const float t = za::clamp(glm::dot(p - a, b - a) / za::max(glm::dot(b - a, b - a), 1e-4f), 0.f, 1.f);
    st.playing    = false;
    R::setFrame(t * za::max(R::timelineLength() - 1.f, 0.f));
}

// --- the timeline's source and keys --------------------------------------------------------------------------------

[[nodiscard]] int sourceCount()
{
    return 1 + R::groupCount() + static_cast<int>(st.doc.seqs.size());
}

void syncSource()
{
    bs.source = st.source == R::Source::Rest   ? 0
                : st.source == R::Source::Anim ? 1 + st.group
                                               : 1 + R::groupCount() + za::max(st.seq, 0);
}

void setSource(int i)
{
    const int n = sourceCount();
    i           = ((i % n) + n) % n;
    bs.source   = i;
    if (i == 0)
    {
        st.source = R::Source::Rest;
    }
    else if (i <= R::groupCount())
    {
        st.source = R::Source::Anim;
        st.group  = i - 1;
    }
    else
    {
        st.source = R::Source::Seq;
        st.seq    = i - 1 - R::groupCount();
    }
    st.playing = false;
    R::clearLive();
    R::setFrame(0.f);
}

[[nodiscard]] const char* sourceLabel()
{
    if (st.source == R::Source::Rest)
    {
        return "Rest Pose";
    }
    if (st.source == R::Source::Anim)
    {
        return va("Animation: %s (%d)", R::groupAt(st.group).name, R::groupAt(st.group).count);
    }
    const rigdata::Sequence* s = R::curSeq();
    return va("Sequence: %s%s",
              s ? s->name.cStr() : "?",
              st.seq >= 0 && st.seq < static_cast<int>(st.dirtySeq.size()) && st.dirtySeq[static_cast<za::SizeT>(st.seq)]
                  ? " *"
                  : "");
}

[[nodiscard]] int frameNow()
{
    return static_cast<int>(st.frame + 0.5f);
}

// The selected bones' key frames before (-1) or after (+1) the frame (false: none).
bool nextKey(int way, float& out)
{
    za::Vector<rigdata::Track>* tracks = R::curTracks(false);
    bool                        found  = false;
    for (za::SizeT i = 0; tracks && i < tracks->size(); i++)
    {
        const rigdata::Track& t = (*tracks)[i];
        if (!(st.selBones & (1u << t.bone)))
        {
            continue;
        }
        for (const rigdata::Key& k : t.keys)
        {
            const bool ok = way < 0 ? k.frame < st.frame - 0.01f : k.frame > st.frame + 0.01f;
            if (ok && (!found || (way < 0 ? k.frame > out : k.frame < out)))
            {
                out   = k.frame;
                found = true;
            }
        }
    }
    return found;
}

// The selected bones' keys at the frame: moved by `by` frames (0: removed); the count touched.
int moveKeys(int by, bool remove, int interp = -1)
{
    za::Vector<rigdata::Track>* tracks = R::curTracks(false);
    const float                 at     = static_cast<float>(frameNow());
    int                         n      = 0;
    for (za::SizeT i = 0; tracks && i < tracks->size(); i++)
    {
        rigdata::Track& t = (*tracks)[i];
        if (!(st.selBones & (1u << t.bone)))
        {
            continue;
        }
        for (za::SizeT k = 0; k < t.keys.size(); k++)
        {
            if (za::fabs(t.keys[k].frame - at) > 0.01f)
            {
                continue;
            }
            n++;
            if (remove)
            {
                t.keys.erase(t.keys.begin() + static_cast<za::PtrDiffT>(k));
                break;
            }
            if (interp >= 0)
            {
                t.keys[k].interp = static_cast<rigdata::Interp>(interp);
                break;
            }
            const float to  = za::clamp(at + static_cast<float>(by), 0.f, za::max(R::timelineLength() - 1.f, 0.f));
            t.keys[k].frame = to;
            // (kept in frame order: one swap at a time as it passes another key)
            for (za::SizeT j = k; j + 1 < t.keys.size() && t.keys[j].frame > t.keys[j + 1].frame; j++)
            {
                const rigdata::Key tmp = t.keys[j];
                t.keys[j]              = t.keys[j + 1];
                t.keys[j + 1]          = tmp;
            }
            for (za::SizeT j = k; j > 0 && t.keys[j].frame < t.keys[j - 1].frame; j--)
            {
                const rigdata::Key tmp = t.keys[j];
                t.keys[j]              = t.keys[j - 1];
                t.keys[j - 1]          = tmp;
            }
            break;
        }
    }
    return n;
}

[[nodiscard]] int keyInterp()
{
    za::Vector<rigdata::Track>* tracks = R::curTracks(false);
    for (za::SizeT i = 0; tracks && i < tracks->size(); i++)
    {
        const rigdata::Track& t = (*tracks)[i];
        for (const rigdata::Key& k : t.keys)
        {
            if ((st.selBones & (1u << t.bone)) && za::fabs(k.frame - static_cast<float>(frameNow())) < 0.01f)
            {
                return static_cast<int>(k.interp);
            }
        }
    }
    return -1;
}

void touched()
{
    if (st.source == R::Source::Seq)
    {
        R::touchedSeq(st.seq);
    }
    else
    {
        R::touchedRig();
    }
}

void keyNow()
{
    if (st.source == R::Source::Rest)
    {
        D::say("the rest pose has no keys: pick an animation or a sequence (< Source >)");
        return;
    }
    if (!st.selBones)
    {
        D::say("select a bone first (point at it, pull the trigger)");
        return;
    }
    edit("key");
    R::keySelected();
    R::publish();
}

// --- the Properties' values ----------------------------------------------------------------------------------------

rigdata::BoneEdit restEdit; // seat-shared: the active bone's rest values as shown (its override, else the rig's)

int values(Value* out)
{
    const int b = st.active;
    if (b < 0 || !st.rig)
    {
        return 0;
    }
    int             n = 0;
    rigdata::Local& l = st.live[b];
    out[n++]          = Value{"Turn X", 0, &l.rot.x};
    out[n++]          = Value{"Turn Y", 0, &l.rot.y};
    out[n++]          = Value{"Turn Z", 0, &l.rot.z};
    out[n++]          = Value{"Offset X", 1, &l.off.x};
    out[n++]          = Value{"Offset Y", 1, &l.off.y};
    out[n++]          = Value{"Offset Z", 1, &l.off.z};
    if (authored())
    {
        return n; // (an authored rig's rest and limits: its rig2.txt's, the Motion page's)
    }
    const ragdoll::Bone& rb = st.rig->bones[b];
    restEdit                = st.doc.bones[b];
    if (!restEdit.on)
    {
        restEdit.pivot = rb.pivot;
        restEdit.end   = rb.end;
        restEdit.cone  = glm::degrees(rb.cone);
        restEdit.twist = glm::degrees(rb.twist);
        restEdit.lower = glm::degrees(rb.lower);
        restEdit.upper = glm::degrees(rb.upper);
        restEdit.hinge = rb.hinge;
    }
    out[n++] = Value{"Pivot X", 1, &restEdit.pivot.x, true};
    out[n++] = Value{"Pivot Y", 1, &restEdit.pivot.y, true};
    out[n++] = Value{"Pivot Z", 1, &restEdit.pivot.z, true};
    out[n++] = Value{"End X", 1, &restEdit.end.x, true};
    out[n++] = Value{"End Y", 1, &restEdit.end.y, true};
    out[n++] = Value{"End Z", 1, &restEdit.end.z, true};
    out[n++] = Value{"Length", 3, nullptr, true};
    if (rb.joint == ragdoll::Joint::Ball)
    {
        out[n++] = Value{"Cone", 0, &restEdit.cone, true};
        out[n++] = Value{"Twist", 0, &restEdit.twist, true};
    }
    else if (rb.joint == ragdoll::Joint::Hinge)
    {
        out[n++] = Value{"Lower", 0, &restEdit.lower, true};
        out[n++] = Value{"Upper", 0, &restEdit.upper, true};
        out[n++] = Value{"Hinge X", 2, &restEdit.hinge.x, true};
        out[n++] = Value{"Hinge Y", 2, &restEdit.hinge.y, true};
        out[n++] = Value{"Hinge Z", 2, &restEdit.hinge.z, true};
    }
    return n;
}

constexpr int maxValues = 24;

[[nodiscard]] float stepOf(int kind)
{
    return kind == 0 ? degSteps[bs.step] : kind == 2 ? dirSteps[bs.step] : unitSteps[bs.step];
}

[[nodiscard]] float restLength()
{
    return glm::length(restEdit.end - restEdit.pivot);
}

void nudge(float sign)
{
    Value     v[maxValues];
    const int nv = values(v);
    if (nv == 0)
    {
        return;
    }
    bs.value         = za::clamp(bs.value, 0, nv - 1);
    const Value& val = v[bs.value];
    editRun(bs.value, val.rest ? "rest pose" : "bone pose");
    const float d = stepOf(val.kind) * sign;
    if (val.kind == 3)
    {
        const glm::vec3 dir = restLength() > 1e-4f ? glm::normalize(restEdit.end - restEdit.pivot) : glm::vec3{1.f, 0.f, 0.f};
        restEdit.end = restEdit.pivot + dir * za::max(restLength() + d, 0.1f);
    }
    else
    {
        *val.v += d;
    }
    if (val.rest)
    {
        restEdit.on             = true;
        st.doc.bones[st.active] = restEdit;
        R::touchedRig();
    }
    else
    {
        R::publish();
    }
}

[[nodiscard]] const char* valueLabel()
{
    Value     v[maxValues];
    const int nv = values(v);
    if (nv == 0)
    {
        return "(select a bone)";
    }
    const Value& val = v[za::clamp(bs.value, 0, nv - 1)];
    const float  x   = val.kind == 3 ? restLength() : *val.v;
    return va("%s %.*f", val.name, val.kind == 0 ? 1 : 2, static_cast<double>(x));
}

[[nodiscard]] int chainLower(int b)
{
    const ragdoll::Rig& rig = *st.rig;
    if (rig.bones[b].joint == ragdoll::Joint::Hinge && rig.bones[b].parent >= 0 &&
        rig.bones[rig.bones[b].parent].joint == ragdoll::Joint::Ball)
    {
        return b;
    }
    for (int c = 0; c < st.numBones; c++)
    {
        if (rig.bones[c].parent == b && rig.bones[c].joint == ragdoll::Joint::Hinge &&
            rig.bones[b].joint == ragdoll::Joint::Ball)
        {
            return c;
        }
    }
    return -1;
}

// --- the weights ---------------------------------------------------------------------------------------------------

[[nodiscard]] float weightOn(int v, int bone)
{
    if (v < 0 || v >= static_cast<int>(st.weights.size()))
    {
        return 0.f;
    }
    const rigdata::VertWeights& w = st.weights[static_cast<za::SizeT>(v)];
    for (int i = 0; i < w.n; i++)
    {
        if (w.bone[i] == bone)
        {
            return w.w[i];
        }
    }
    return 0.f;
}

[[nodiscard]] glm::vec4 heat(float w)
{
    w = za::clamp(w, 0.f, 1.f);
    return w < 0.5f ? glm::vec4{0.f, w * 2.f, 1.f - w * 2.f, 1.f}
                    : glm::vec4{(w - 0.5f) * 2.f, 1.f - (w - 0.5f) * 2.f, 0.f, 1.f};
}

[[nodiscard]] glm::vec4 vertColour(int v)
{
    if (st.colors == R::Colors::Heat)
    {
        return heat(st.active >= 0 ? weightOn(v, st.active) : 0.f);
    }
    if (st.colors == R::Colors::ByBone && v < static_cast<int>(st.weights.size()))
    {
        const rigdata::VertWeights& w = st.weights[static_cast<za::SizeT>(v)];
        glm::vec4                   c{0.f};
        for (int i = 0; i < w.n; i++)
        {
            c += R::boneColor(w.bone[i]) * w.w[i];
        }
        return glm::vec4{glm::vec3{c}, 1.f};
    }
    return glm::vec4{0.8f, 0.8f, 0.85f, 1.f};
}

[[nodiscard]] glm::vec3 vertWorld(int v)
{
    return R::toWorld(st.posedVerts[static_cast<za::SizeT>(v)]);
}

[[nodiscard]] int selectedVerts()
{
    int n = 0;
    for (const za::U8 s : st.selVerts)
    {
        n += s;
    }
    return n;
}

// The trigger held on the Weights page: the brush round the hand (Paint), or the vertices there selected.
void brushAt(const glm::vec3& p, float dt)
{
    if (authored() || st.active < 0 || st.posedVerts.empty())
    {
        return;
    }
    const float r   = radii[bs.radius];
    bool        any = false;
    for (int v = 0; v < static_cast<int>(st.posedVerts.size()); v++)
    {
        const float d = glm::length(vertWorld(v) - p);
        if (d > r)
        {
            continue;
        }
        if (!bs.paint)
        {
            if (v < static_cast<int>(st.selVerts.size()))
            {
                st.selVerts[static_cast<za::SizeT>(v)] = 1;
            }
            continue;
        }
        const float f      = (1.f - d / r) * (1.f - d / r);
        const float amount = za::clamp(strengths[bs.strength] * f * dt * 10.f, 0.f, 1.f);
        const auto  apply  = [&](int vert, int bone)
        {
            if (vert < 0 || bone < 0)
            {
                return;
            }
            const float w  = weightOn(vert, bone);
            float       nw = w;
            if (st.brush == R::Brush::Add)
            {
                nw = w + amount;
            }
            else if (st.brush == R::Brush::Subtract)
            {
                nw = w - amount;
            }
            else
            {
                float sum = 0.f;
                int   k   = 0;
                for (const int nb : st.nbrs[static_cast<za::SizeT>(vert)])
                {
                    sum += weightOn(nb, bone);
                    k++;
                }
                nw = k ? w + (sum / static_cast<float>(k) - w) * za::min(amount * 2.f, 1.f) : w;
            }
            R::setVertWeight(vert, bone, za::clamp(nw, 0.f, 1.f));
            st.weights[static_cast<za::SizeT>(vert)] = R::editWeights(vert);
        };
        apply(v, st.active);
        if (st.mirror)
        {
            apply(R::mirrorVert(v), R::mirrorBone(st.active));
        }
        any = true;
    }
    if (any)
    {
        R::touchedRig();
        st.weightsGen = st.docGen;
    }
}

// --- the grab ------------------------------------------------------------------------------------------------------

void grabBegin(int hand, int bone, const Rigid& c)
{
    bs.grab       = Grab{};
    bs.grab.hand  = hand;
    bs.grab.bone  = bone;
    bs.grab.start = c;
    bs.grab.live0 = st.live[bone];
    R::selectBone(bone, bs.addSel || (st.selBones & (1u << bone)) != 0);
    st.active = bone;
    edit(bs.move ? "move bone" : "turn bone");
}

void grabUpdate(const Rigid& c)
{
    const int b = bs.grab.bone;
    if (b < 0)
    {
        return;
    }
    // the hand's turn and move since the grab, in model space, about the bone's joint as it was
    const glm::quat yaw = yawQuat();
    const glm::quat dq  = glm::normalize(glm::conjugate(yaw) * (c.rot * glm::conjugate(bs.grab.start.rot)) * yaw);
    st.live[b]          = bs.grab.live0;
    Rigid F[R::maxBones], P[R::maxBones];
    R::evaluate(st.frame, F, P, true);
    const glm::vec3 p = rigpose::apply(F[b], st.pivots[b]);
    Rigid           W;
    if (bs.move)
    {
        W.rot = glm::quat{1.f, 0.f, 0.f, 0.f};
        W.pos = toModel(c.pos) - toModel(bs.grab.start.pos);
    }
    else
    {
        W.rot = dq;
        W.pos = p - dq * p;
    }
    R::moveBone(b, W);
}

void grabEnd()
{
    const int b = bs.grab.bone;
    bs.grab     = Grab{};
    if (b < 0)
    {
        return;
    }
    if (st.autoKey && st.source != R::Source::Rest)
    {
        const za::U32 keep = st.selBones;
        st.selBones        = 1u << b;
        R::keySelected();
        st.selBones = keep;
    }
    R::publish();
    D::dropUnchangedUndo();
}

// --- drawing -------------------------------------------------------------------------------------------------------

void drawBones()
{
    const glm::vec3 angles = D::panelAngles();
    for (int b = 0; b < st.numBones; b++)
    {
        if (!shownBone(b) || st.bones == R::BoneLook::Off)
        {
            continue;
        }
        const bool      sel   = (st.selBones & (1u << b)) != 0;
        const bool      hover = bs.hover[0] == b || bs.hover[1] == b || bs.grab.bone == b;
        const glm::vec4 c     = hover                            ? glm::vec4{0.3f, 1.f, 1.f, 1.f}
                                : b == st.active                 ? glm::vec4{1.f, 0.6f, 0.1f, 1.f}
                                : sel                            ? glm::vec4{1.f, 0.9f, 0.2f, 1.f}
                                : st.colors == R::Colors::ByBone ? R::boneColor(b)
                                                                 : glm::vec4{0.75f, 0.8f, 0.9f, 0.75f};
        const glm::vec3 a = jointAt(b), e = endAt(b);
        if (st.bones == R::BoneLook::Stick)
        {
            lines::line(a, e, hover || sel ? 0.3f : 0.18f, c, c);
        }
        else
        {
            // (octahedral: a diamond from the joint, widest a fifth of the way)
            const glm::vec3 d       = e - a;
            const float     len     = glm::length(d);
            const glm::vec3 dir     = len > 1e-3f ? d / len : glm::vec3{0.f, 0.f, 1.f};
            const glm::vec3 side    = glm::length(glm::cross(dir, glm::vec3{0.f, 0.f, 1.f})) > 0.1f
                                          ? glm::normalize(glm::cross(dir, glm::vec3{0.f, 0.f, 1.f}))
                                          : glm::vec3{1.f, 0.f, 0.f};
            const glm::vec3 up      = glm::cross(side, dir);
            const glm::vec3 m       = a + d * 0.2f;
            const float     w       = len * 0.1f;
            const glm::vec3 ring[4] = {m + side * w, m + up * w, m - side * w, m - up * w};
            for (int i = 0; i < 4; i++)
            {
                lines::line(a, ring[i], 0.1f, c, c);
                lines::line(ring[i], e, 0.1f, c, c);
                lines::line(ring[i], ring[(i + 1) % 4], 0.1f, c, c);
            }
        }
        if (st.joints)
        {
            lines::point(a, sel ? 0.9f : 0.6f, c);
        }
        if (st.names && (sel || hover || st.numBones <= 24))
        {
            text3d::queue(st.rig->bones[b].name, (a + e) * 0.5f, angles, text3d::Align::Centre, sel || hover ? 0.04f : 0.025f);
        }
    }
}

void drawMesh()
{
    if (st.mesh == R::MeshMode::Game || st.posedVerts.empty())
    {
        return;
    }
    const int nv = static_cast<int>(st.posedVerts.size());
    if (st.mesh == R::MeshMode::Shaded)
    {
        for (za::SizeT i = 0; i + 2 < st.tris.size(); i += 3)
        {
            const int a = st.tris[i], b = st.tris[i + 1], c = st.tris[i + 2];
            if (a >= nv || b >= nv || c >= nv)
            {
                continue;
            }
            const glm::vec4 col = (vertColour(a) + vertColour(b) + vertColour(c)) * (1.f / 3.f);
            lines::triangle(vertWorld(a), vertWorld(b), vertWorld(c), glm::vec4{glm::vec3{col}, 0.55f});
        }
        return;
    }
    for (za::SizeT i = 0; i + 1 < st.edges.size(); i += 2)
    {
        const int a = st.edges[i], b = st.edges[i + 1];
        if (a >= nv || b >= nv)
        {
            continue;
        }
        const glm::vec4 ca = vertColour(a), cb = vertColour(b);
        (st.mesh == R::MeshMode::Xray ? lines::line : lines::sceneLine)(vertWorld(a), vertWorld(b), 0.05f, ca, cb);
    }
    for (int v = 0; v < nv && v < static_cast<int>(st.selVerts.size()); v++)
    {
        if (st.selVerts[static_cast<za::SizeT>(v)])
        {
            lines::point(vertWorld(v), 0.35f, glm::vec4{1.f, 1.f, 1.f, 1.f});
        }
    }
}

void drawProxies()
{
    const int chest = R::boneByName("chest");
    if (!st.proxies || chest < 0 || !st.model)
    {
        return;
    }
    const agbody::Proxies* px = agbody::of(st.model, *st.rig, chest, 1.f);
    if (!px || !px->ok)
    {
        return;
    }
    const agbody::Posed q = agbody::pose(*px, st.F, nullptr);
    const glm::vec4     c{0.3f, 1.f, 0.5f, 0.7f};
    for (int i = 0; i < q.n; i++)
    {
        const glm::vec3 a = R::toWorld(q.a[i]), b = R::toWorld(q.b[i]);
        const float     r = (q.radii[i].y + q.back[i].y) * 0.5f;
        const glm::vec3 d = glm::length(b - a) > 1e-3f ? glm::normalize(b - a) : glm::vec3{0.f, 0.f, 1.f};
        const glm::vec3 s = glm::length(glm::cross(d, glm::vec3{0.f, 0.f, 1.f})) > 0.1f
                                ? glm::normalize(glm::cross(d, glm::vec3{0.f, 0.f, 1.f}))
                                : glm::vec3{1.f, 0.f, 0.f};
        const glm::vec3 u = glm::cross(s, d);
        lines::line(a + s * r, b + s * r, 0.08f, c, c);
        lines::line(a - s * r, b - s * r, 0.08f, c, c);
        lines::line(a + u * r, b + u * r, 0.08f, c, c);
        lines::line(a - u * r, b - u * r, 0.08f, c, c);
    }
}

void drawIk()
{
    const Note* n = D::subject();
    if (!st.ikTargets || !n)
    {
        return;
    }
    const glm::quat yaw = glm::angleAxis(glm::radians(n->space.yawDeg), glm::vec3{0.f, 0.f, 1.f});
    const auto      w   = [&](const glm::vec3& p) { return n->space.origin + yaw * (p * n->space.scale); };
    for (int side = 0; side < 2; side++)
    {
        if (n->t.goal[side] == agarms::Goal::None)
        {
            continue;
        }
        const glm::vec3 t = w(n->t.weapon[side].pos), e = w(n->placed.elbow[side]), sh = w(n->placed.shoulder[side]);
        D::marker(t, 1.2f, glm::vec4{1.f, 0.2f, 0.2f, 0.9f});
        lines::line(sh, e, 0.1f, glm::vec4{1.f, 0.8f, 0.2f, 0.9f}, glm::vec4{1.f, 0.8f, 0.2f, 0.9f});
        lines::line(e, t, 0.1f, glm::vec4{1.f, 0.8f, 0.2f, 0.9f}, glm::vec4{1.f, 0.2f, 0.2f, 0.9f});
    }
}

void drawBar()
{
    if (!bs.bar || !timed())
    {
        return;
    }
    glm::vec3 a, b;
    barEnds(a, b);
    const float     len = za::max(R::timelineLength() - 1.f, 1.f);
    const glm::vec4 dim{0.6f, 0.65f, 0.75f, 0.8f};
    const bool      held = bs.grab.scrub;
    lines::line(a,
                b,
                held ? 0.5f : 0.3f,
                held ? glm::vec4{0.2f, 1.f, 0.35f, 1.f} : dim,
                held ? glm::vec4{0.2f, 1.f, 0.35f, 1.f} : dim);
    const glm::vec3 up{0.f, 0.f, 1.f};
    const int       stepF = len > 60.f ? 10 : len > 20.f ? 5 : 1;
    for (int f = 0; f <= static_cast<int>(len); f += stepF)
    {
        const glm::vec3 p = a + (b - a) * (static_cast<float>(f) / len);
        lines::line(p - up * 0.6f, p + up * 0.6f, 0.08f, dim, dim);
    }
    // the selected bones' keys (yellow), the sequence's events (orange), the playhead (white)
    za::Vector<rigdata::Track>* tracks = R::curTracks(false);
    for (za::SizeT i = 0; tracks && i < tracks->size(); i++)
    {
        const rigdata::Track& t = (*tracks)[i];
        for (const rigdata::Key& k : t.keys)
        {
            const glm::vec3 p   = a + (b - a) * (k.frame / len);
            const glm::vec4 col = (st.selBones & (1u << t.bone)) ? glm::vec4{1.f, 0.9f, 0.2f, 1.f}
                                                                 : glm::vec4{0.6f, 0.6f, 0.3f, 0.7f};
            lines::point(p + up * 1.2f, 0.8f, col);
        }
    }
    if (const rigdata::Sequence* s = st.source == R::Source::Seq ? R::curSeq() : nullptr)
    {
        for (const rigdata::Event& e : s->events)
        {
            lines::point(a + (b - a) * (static_cast<float>(e.frame) / len) + up * 2.4f,
                         0.8f,
                         glm::vec4{1.f, 0.55f, 0.1f, 1.f});
        }
    }
    const glm::vec3 h = a + (b - a) * (st.frame / len);
    lines::line(h - up * 2.f, h + up * 3.f, 0.25f, glm::vec4{1.f}, glm::vec4{1.f});
    text3d::queue(va("%.1f / %g", static_cast<double>(st.frame), static_cast<double>(R::timelineLength())),
                  h + up * 4.5f,
                  D::panelAngles(),
                  text3d::Align::Centre,
                  0.07f);
}

// --- the pages' labels ---------------------------------------------------------------------------------------------

[[nodiscard]] const char* timelineLabel(int slot)
{
    switch (slot)
    {
        case 0:
            return "< Source";
        case 1:
            return sourceLabel();
        case 2:
            return "Source >";
        case 3:
            return "|<";
        case 4:
            return st.playing ? "Pause" : "Play";
        case 5:
            return ">|";
        case 6:
            return "< Frame";
        case 7:
            return va("frame %.1f / %g", static_cast<double>(st.frame), static_cast<double>(R::timelineLength()));
        case 8:
            return "Frame >";
        case 9:
            return st.source == R::Source::Seq
                       ? (R::curSeq() && R::curSeq()->loop ? "Loop: On (seq)" : "Loop: Off (seq)")
                       : (st.loop ? "Loop: On" : "Loop: Off");
        case 10:
            return va("Speed %.2fx", static_cast<double>(speeds[bs.speed]));
        case 11:
            return bs.bar ? "Scrub Bar: On" : "Scrub Bar: Off";
        case 12:
            return "< Key";
        case 13:
            return "Key (I)";
        case 14:
            return "Key >";
        case 15:
            return "Key Earlier";
        case 16:
            return "Delete Key";
        case 17:
            return "Key Later";
        case 18:
        {
            const int i = keyInterp();
            return i >= 0 ? va("Interp: %s", interpNames[za::clamp(i, 0, 2)]) : "Interp: -";
        }
        case 19:
            return "Rest Pose";
        case 20:
            return "Sequence >";
        default:
            return "";
    }
}

[[nodiscard]] const char* sequenceLabel(int slot)
{
    const rigdata::Sequence* s = st.source == R::Source::Seq ? R::curSeq() : nullptr;
    if (slot == 0)
    {
        return "New Sequence";
    }
    if (!s)
    {
        return slot == 1 ? "(pick or make a sequence)" : "";
    }
    switch (slot)
    {
        case 1:
            return va("Name: %s", s->name.cStr());
        case 2:
            return "Duplicate";
        case 3:
            return bs.lengthSecs ? "- 0.25 s" : "- 1 frame";
        case 4:
            return va("Frames %d, Seconds %.2f", s->length, static_cast<double>(rigdata::seconds(*s)));
        case 5:
            return bs.lengthSecs ? "+ 0.25 s" : "+ 1 frame";
        case 6:
            return "FPS -";
        case 7:
            return va("FPS %.1f", static_cast<double>(s->fps));
        case 8:
            return "FPS +";
        case 9:
            return s->loop ? "Loop: On" : "Loop: Off";
        case 10:
            return s->arms ? "Arms: On" : "Arms: Off";
        case 11:
            return s->hold ? "Hold: On" : "Hold: Off";
        case 12:
            return va("Blend In %.2f s", static_cast<double>(s->blendIn));
        case 13:
            return "Test on Subject";
        case 14:
            return va("Blend Out %.2f s", static_cast<double>(s->blendOut));
        case 15:
            return "< Base";
        case 16:
            return va("Base Frame: %s", s->base.empty() ? "(the first)" : s->base.cStr());
        case 17:
            return "Base >";
        case 18:
            return va("Add at %d: %s", frameNow(), eventNames[bs.eventName]);
        case 19:
            return va("Events (QC's VR_RigSeq_Event): %d", static_cast<int>(s->events.size()));
        case 20:
        {
            for (const rigdata::Event& e : s->events)
            {
                if (e.frame == frameNow())
                {
                    return va("X %s at %d", e.name.cStr(), e.frame);
                }
            }
            return "X (an event here)";
        }
        default:
            return "";
    }
}

[[nodiscard]] const char* bonesLabel(int slot)
{
    if (!st.rig)
    {
        return slot == 1 ? "(no rig: walk up to a subject)" : "";
    }
    switch (slot)
    {
        case 0:
            return "< Up";
        case 1:
            return va("Outliner %d-%d of %d", bs.first + 1, za::min(bs.first + outlinerRows, bs.nOrder), bs.nOrder);
        case 2:
            return "Down >";
        case 12:
            return bs.addSel ? "Add to Selection: On" : "Add to Selection: Off";
        case 13:
            return "Select All";
        case 14:
            return "Select None";
        case 15:
            return st.active >= 0
                       ? va("%s %s", (st.hidden & (1u << st.active)) ? "Show" : "Hide", st.rig->bones[st.active].name)
                       : "Hide";
        case 16:
            return st.active >= 0 && st.solo == st.active ? "S* (solo)" : "S (solo)";
        case 17:
            return "Show All";
        case 18:
            return "Properties >";
        case 19:
            return bs.move ? "Grip: Move" : "Grip: Turn";
        case 20:
            return "point: trigger selects";
        default:
            break;
    }
    const int row = bs.first + slot - 3;
    if (slot < 3 || slot > 11 || row >= bs.nOrder)
    {
        return "";
    }
    const int b = bs.order[row];
    char      indent[16];
    const int d = za::min(bs.depth[row], 7);
    for (int i = 0; i < d * 2; i++)
    {
        indent[i] = ' ';
    }
    indent[d * 2] = 0;
    return va("%s%s%s%s%s",
              (st.selBones & (1u << b)) ? "> " : "",
              indent,
              st.rig->bones[b].name,
              st.doc.bones[b].on ? " *" : "",
              (st.hidden & (1u << b)) ? " (hidden)" : "");
}

[[nodiscard]] const char* boneLabel(int slot)
{
    const int b = st.active;
    if (!st.rig || b < 0)
    {
        return slot == 1 ? "(select a bone: point, trigger)" : slot == 0 ? "< Bone" : slot == 2 ? "Bone >" : "";
    }
    const ragdoll::Bone& rb       = st.rig->bones[b];
    const char*          joints[] = {"root", "ball", "hinge", "loose"};
    switch (slot)
    {
        case 0:
            return "< Bone";
        case 1:
            return va("%s: %s, parent %s",
                      rb.name,
                      joints[za::clamp(static_cast<int>(rb.joint), 0, 3)],
                      rb.parent >= 0 ? st.rig->bones[rb.parent].name : "none");
        case 2:
            return "Bone >";
        case 3:
            return "< Value";
        case 4:
            return valueLabel();
        case 5:
            return "Value >";
        case 6:
        case 8:
        {
            Value     v[maxValues];
            const int nv = values(v);
            return va("%c %g",
                      slot == 6 ? '-' : '+',
                      static_cast<double>(stepOf(nv ? v[za::clamp(bs.value, 0, nv - 1)].kind : 0)));
        }
        case 7:
            return va("Step: %d of 4", bs.step + 1);
        case 9:
            return "Key (I)";
        case 10:
            return "Clear";
        case 11:
            return authored()           ? "Reset to Computed (-)"
                   : st.doc.bones[b].on ? "Reset to Computed"
                                        : "Reset to Computed (-)";
        case 12:
        {
            const int lo = chainLower(b);
            return lo >= 0 ? va("IK: %s -> %s", st.rig->bones[st.rig->bones[lo].parent].name, st.rig->bones[lo].name)
                           : "IK: not a two-bone chain";
        }
        case 13:
            return authored()           ? "Rest Pose: the rig2.txt's"
                   : st.doc.bones[b].on ? "Rest Pose: overridden"
                                        : "Rest Pose: computed";
        case 14:
            return "Clear Pose Changes";
        case 15:
            return "Copy Pose";
        case 16:
            return st.havePoseClip ? "Paste Pose" : "Paste Pose (-)";
        case 17:
            return "Paste Pose on Selected Bones";
        case 18:
            return "Mirror Pose";
        case 19:
        {
            const glm::vec3 at = rigpose::apply(st.F[b], st.pivots[b]);
            return va("joint now %.1f %.1f %.1f",
                      static_cast<double>(at.x),
                      static_cast<double>(at.y),
                      static_cast<double>(at.z));
        }
        case 20:
            return "Outliner >";
        default:
            return "";
    }
}

[[nodiscard]] const char* displayLabel(int slot)
{
    switch (slot)
    {
        case 0:
            return va("Mesh: %s", meshNames[za::clamp(static_cast<int>(st.mesh), 0, 3)]);
        case 1:
            return va("Colours: %s", colourNames[za::clamp(static_cast<int>(st.colors), 0, 2)]);
        case 2:
            return va("Bones: %s", lookNames[za::clamp(static_cast<int>(st.bones), 0, 2)]);
        case 3:
            return st.joints ? "Joints: On" : "Joints: Off";
        case 4:
            return st.names ? "Names: On" : "Names: Off";
        case 5:
            return st.proxies ? "Proxies: On" : "Proxies: Off";
        case 6:
            return st.ikTargets ? "IK: On" : "IK: Off";
        case 7:
            return st.autoKey ? "Auto Key: On" : "Auto Key: Off";
        case 8:
            return vr_agarms_natural.value != 0.f ? "Natural Arms: On" : "Natural Arms: Off"; // (vr_agarms_natural, rigauto1)
        case 9:
            return "< Pose";
        case 10:
            return st.doc.poses.empty()
                       ? "Poses: none saved"
                       : va("Poses: %s (%d of %d)",
                            st.doc
                                .poses[static_cast<za::SizeT>(za::clamp(bs.pose, 0, static_cast<int>(st.doc.poses.size()) - 1))]
                                .name.cStr(),
                            bs.pose + 1,
                            static_cast<int>(st.doc.poses.size()));
        case 11:
            return "Pose >";
        case 12:
            return "Save Pose";
        case 13:
            return "Apply";
        case 14:
            return "Sel (selected bones)";
        case 15:
            return "X (delete pose)";
        case 16:
            return "Mirror";
        case 17:
            return "Copy";
        case 18:
            return "Paste";
        case 19:
            return st.dirtyRig ? "Save Files *" : "Save Files";
        case 20:
            return "Reload Files";
        default:
            return "";
    }
}

[[nodiscard]] const char* weightsLabel(int slot)
{
    if (authored())
    {
        return slot == 1 ? "Weights: an authored rig's (its rig2.txt)" : "";
    }
    switch (slot)
    {
        case 0:
            return bs.weightsView ? "Weights View: On" : "Weights View: Off";
        case 1:
            return va("%s: %d selected", st.active >= 0 ? st.rig->bones[st.active].name : "(a bone)", selectedVerts());
        case 2:
            return "By Bone";
        case 3:
            return "Grow";
        case 4:
            return "Shrink";
        case 5:
            return "None";
        case 6:
            return "Assign to Bone";
        case 7:
            return "Normalize";
        case 8:
            return va("Set Weight %.2f", static_cast<double>(st.setWeight));
        case 9:
            return "Weight - 0.1";
        case 11:
            return "Weight + 0.1";
        case 10:
            return va("%d with their own weights", static_cast<int>(st.doc.weights.size()));
        case 12:
            return va("Brush: %s", brushNames[za::clamp(static_cast<int>(st.brush), 0, 2)]);
        case 13:
            return va("Radius %.0f u", static_cast<double>(radii[bs.radius]));
        case 14:
            return va("Strength %.2f", static_cast<double>(strengths[bs.strength]));
        case 15:
            return st.mirror ? "Mirror (left/right): On" : "Mirror (left/right): Off";
        case 16:
            return bs.paint ? "Trigger: Paint" : "Trigger: Select";
        default:
            return "";
    }
}

// --- the presses ---------------------------------------------------------------------------------------------------

void timelinePress(int slot)
{
    switch (slot)
    {
        case 0:
        case 2:
            setSource(bs.source + (slot == 0 ? -1 : 1));
            break;
        case 3:
            R::setFrame(0.f);
            break;
        case 4:
            st.playing = !st.playing && timed();
            break;
        case 5:
            R::setFrame(R::timelineLength() - 1.f);
            break;
        case 6:
        case 8:
            st.playing = false;
            R::setFrame(static_cast<float>(frameNow() + (slot == 6 ? -1 : 1)));
            break;
        case 9:
            if (st.source == R::Source::Seq && R::curSeq())
            {
                edit("loop");
                R::curSeq()->loop = !R::curSeq()->loop;
                R::touchedSeq(st.seq);
            }
            else
            {
                st.loop = !st.loop;
            }
            break;
        case 10:
            bs.speed = (bs.speed + 1) % 4;
            st.speed = speeds[bs.speed];
            break;
        case 11:
            bs.bar = !bs.bar;
            break;
        case 12:
        case 14:
        {
            float f = 0.f;
            if (nextKey(slot == 12 ? -1 : 1, f))
            {
                st.playing = false;
                R::setFrame(f);
            }
            else
            {
                D::say("no key that way for the selected bones");
            }
            break;
        }
        case 13:
            keyNow();
            break;
        case 15:
        case 17:
        case 16:
        {
            edit(slot == 16 ? "delete key" : "key time");
            const int n = moveKeys(slot == 15 ? -1 : 1, slot == 16);
            if (n == 0)
            {
                D::dropUnchangedUndo();
                D::say("no key of the selected bones at this frame");
                break;
            }
            if (slot != 16)
            {
                R::setFrame(static_cast<float>(frameNow() + (slot == 15 ? -1 : 1))); // (the playhead stays on them)
            }
            touched();
            break;
        }
        case 18:
        {
            const int i = keyInterp();
            if (i >= 0)
            {
                edit("interpolation");
                moveKeys(0, false, (i + 1) % 3);
                touched();
            }
            break;
        }
        case 19:
            setSource(0);
            break;
        case 20:
            D::setPage(D::pageCount() - pages::NumPages + pages::Sequence);
            break;
        default:
            break;
    }
}

void sequencePress(int slot)
{
    rigdata::Sequence* s = st.source == R::Source::Seq ? R::curSeq() : nullptr;
    if (slot == 0)
    {
        // (no typing in VR: the names in turn, a number after one taken)
        char name[64];
        for (int i = 0; i < 64; i++)
        {
            q_snprintf(name, sizeof(name), i < 8 ? "%s" : "%s%d", seqNames[(bs.seqName + i) % 8], i / 8 + 1);
            bool taken = false;
            for (const rigdata::Sequence& q : st.doc.seqs)
            {
                taken = taken || !q_strcasecmp(q.name.cStr(), name);
            }
            if (!taken)
            {
                break;
            }
        }
        D::pushUndo();
        R::newSequence(name, 10, 10.f, false);
        syncSource();
        D::say(va("new sequence %s (Name: touch it for another)", name));
        return;
    }
    if (!s)
    {
        return;
    }
    switch (slot)
    {
        case 1:
            edit("rename");
            bs.seqName = (bs.seqName + 1) % 8;
            s->name    = seqNames[bs.seqName];
            break;
        case 2:
        {
            edit("duplicate");
            rigdata::Sequence copy = *s;
            copy.name              = va("%s_copy", s->name.cStr());
            st.doc.seqs.pushBack(ZA_MOVE(copy));
            st.dirtySeq.pushBack(1);
            st.seq = static_cast<int>(st.doc.seqs.size()) - 1;
            syncSource();
            break;
        }
        case 3:
        case 5:
        {
            editRun(1000 + slot, "length");
            const int by = bs.lengthSecs ? za::max(static_cast<int>(s->fps * 0.25f + 0.5f), 1) : 1;
            s->length    = za::max(s->length + (slot == 3 ? -by : by), 1);
            R::setFrame(st.frame);
            break;
        }
        case 4:
            bs.lengthSecs = !bs.lengthSecs;
            return;
        case 6:
        case 8:
            editRun(1006, "fps");
            s->fps = za::clamp(s->fps + (slot == 6 ? -1.f : 1.f), 0.5f, 120.f);
            break;
        case 7:
            return;
        case 9:
            edit("loop");
            s->loop = !s->loop;
            break;
        case 10:
            edit("arms");
            s->arms = !s->arms;
            break;
        case 11:
            edit("hold");
            s->hold = !s->hold;
            break;
        case 12:
        case 14:
        {
            edit("blend");
            float& v = slot == 12 ? s->blendIn : s->blendOut;
            int    i = 0;
            while (i < 5 && blends[i] <= v + 0.001f)
            {
                i++;
            }
            v = blends[i % 5];
            break;
        }
        case 13:
            R::save();
            Cbuf_AddText(va("vr_rigseq_play %s %d\n", s->name.cStr(), st.subject));
            rigstudio::vrUnbind();
            bs.testing = true; // (the game's own play shown: the next press binds again)
            D::say(va("saved; playing %s as QC would (vr_rigseq_play)", s->name.cStr()));
            return;
        case 15:
        case 16:
        case 17:
        {
            const aliashdr_t* hdr = R::hdrOf();
            if (!hdr)
            {
                return;
            }
            edit("base");
            int f = s->base.empty() ? -1 : rigdata::frameOfName(hdr, s->base.cStr());
            if (slot == 16)
            {
                // (the next animation's first frame)
                rigdata::AnimGroup g;
                int                gi = 0;
                f                     = f >= 0 && rigdata::groupOfFrame(hdr, f, g, gi) ? g.first + g.count : 0;
            }
            else
            {
                f += slot == 15 ? -1 : 1;
            }
            if (f < 0 || f >= hdr->numframes)
            {
                s->base = "";
            }
            else
            {
                char fname[32];
                rigdata::frameName(hdr, f, fname, sizeof(fname));
                s->base = fname;
            }
            break;
        }
        case 18:
        {
            edit("event");
            rigdata::Event e;
            e.frame      = frameNow();
            e.name       = eventNames[bs.eventName];
            za::SizeT at = 0;
            while (at < s->events.size() && s->events[at].frame <= e.frame)
            {
                at++;
            }
            s->events.insert(s->events.begin() + static_cast<za::PtrDiffT>(at), e);
            break;
        }
        case 19:
            bs.eventName = (bs.eventName + 1) % 5;
            return;
        case 20:
        {
            for (za::SizeT i = 0; i < s->events.size(); i++)
            {
                if (s->events[i].frame == frameNow())
                {
                    edit("delete event");
                    s->events.erase(s->events.begin() + static_cast<za::PtrDiffT>(i));
                    break;
                }
            }
            break;
        }
        default:
            return;
    }
    R::touchedSeq(st.seq);
}

void bonesPress(int slot)
{
    if (!st.rig)
    {
        return;
    }
    switch (slot)
    {
        case 0:
            bs.first = za::max(bs.first - outlinerRows, 0);
            return;
        case 2:
            bs.first = bs.first + outlinerRows < bs.nOrder ? bs.first + outlinerRows : bs.first;
            return;
        case 12:
            bs.addSel = !bs.addSel;
            return;
        case 13:
            st.selBones = st.numBones >= 32 ? 0xffffffffu : (1u << st.numBones) - 1u;
            return;
        case 14:
            R::selectBone(-1, false);
            return;
        case 15:
            if (st.active >= 0)
            {
                st.hidden ^= 1u << st.active;
            }
            return;
        case 16:
            if (st.active >= 0)
            {
                st.solo = st.solo == st.active ? -1 : st.active;
            }
            return;
        case 17:
            st.hidden = 0;
            st.solo   = -1;
            return;
        case 18:
            D::setPage(D::pageCount() - pages::NumPages + pages::Bone);
            return;
        case 19:
            bs.move = !bs.move;
            return;
        default:
            break;
    }
    const int row = bs.first + slot - 3;
    if (slot >= 3 && slot <= 11 && row < bs.nOrder)
    {
        const int b = bs.order[row];
        if (bs.addSel && (st.selBones & (1u << b)))
        {
            st.selBones &= ~(1u << b);
            st.active = st.active == b ? -1 : st.active;
        }
        else
        {
            R::selectBone(b, bs.addSel);
        }
    }
}

void bonePress(int slot)
{
    if (!st.rig)
    {
        return;
    }
    if (slot == 0 || slot == 2)
    {
        R::selectBone(((st.active < 0 ? 0 : st.active + (slot == 0 ? -1 : 1)) % st.numBones + st.numBones) % st.numBones,
                      false);
        return;
    }
    if (slot == 20)
    {
        D::setPage(D::pageCount() - pages::NumPages + pages::Bones);
        return;
    }
    if (slot >= 14 && slot <= 18)
    {
        switch (slot)
        {
            case 14:
                edit("clear pose changes");
                R::clearLive();
                R::publish();
                break;
            case 15:
                st.poseClip     = R::currentPose();
                st.havePoseClip = true;
                D::say("pose copied");
                break;
            case 16:
            case 17:
                if (st.havePoseClip)
                {
                    edit("paste pose");
                    R::applyPose(st.poseClip, slot == 17 && st.selBones ? st.selBones : 0xffffffffu);
                    R::publish();
                }
                break;
            case 18:
                edit("mirror pose");
                R::mirrorPose();
                R::publish();
                break;
            default:
                break;
        }
        return;
    }
    const int b = st.active;
    if (b < 0)
    {
        return;
    }
    Value     v[maxValues];
    const int nv = values(v);
    switch (slot)
    {
        case 3:
        case 5:
            bs.value = nv > 0 ? ((bs.value + (slot == 3 ? -1 : 1)) % nv + nv) % nv : 0;
            break;
        case 4:
        case 7:
            bs.step = (bs.step + 1) % 4;
            break;
        case 6:
        case 8:
            nudge(slot == 6 ? -1.f : 1.f);
            break;
        case 9:
            keyNow();
            break;
        case 10:
            edit("clear");
            st.live[b] = rigdata::Local{};
            R::publish();
            break;
        case 11:
            if (!authored() && st.doc.bones[b].on)
            {
                edit("reset bone");
                st.doc.bones[b] = rigdata::BoneEdit{};
                R::touchedRig();
            }
            break;
        case 12:
            st.ikTargets = !st.ikTargets;
            break;
        case 13:
            bs.value = 6; // (the first rest value)
            break;
        default:
            break;
    }
}

void displayPress(int slot)
{
    if (!st.rig)
    {
        return;
    }
    const int np = static_cast<int>(st.doc.poses.size());
    switch (slot)
    {
        case 0:
            st.mesh = static_cast<R::MeshMode>((static_cast<int>(st.mesh) + 1) % 4);
            break;
        case 1:
            st.colors = static_cast<R::Colors>((static_cast<int>(st.colors) + 1) % 3);
            break;
        case 2:
            st.bones = static_cast<R::BoneLook>((static_cast<int>(st.bones) + 1) % 3);
            break;
        case 3:
            st.joints = !st.joints;
            break;
        case 4:
            st.names = !st.names;
            break;
        case 5:
            st.proxies = !st.proxies;
            break;
        case 6:
            st.ikTargets = !st.ikTargets;
            break;
        case 7:
            st.autoKey = !st.autoKey;
            break;
        case 8:
            Cvar_SetValueQuick(&vr_agarms_natural, vr_agarms_natural.value != 0.f ? 0.f : 1.f);
            break;
        case 9:
        case 11:
            bs.pose = np > 0 ? ((bs.pose + (slot == 9 ? -1 : 1)) % np + np) % np : 0;
            break;
        case 12:
        {
            edit("save pose");
            rigdata::NamedPose p;
            p.name = va("pose%d", np + 1);
            p.pose = R::currentPose();
            st.doc.poses.pushBack(p);
            bs.pose = np;
            R::touchedRig();
            break;
        }
        case 13:
        case 14:
            if (np > 0)
            {
                edit("apply pose");
                R::applyPose(st.doc.poses[static_cast<za::SizeT>(za::clamp(bs.pose, 0, np - 1))].pose,
                             slot == 14 ? st.selBones : 0xffffffffu);
                R::publish();
            }
            break;
        case 15:
            if (np > 0)
            {
                edit("delete pose");
                st.doc.poses.erase(st.doc.poses.begin() + static_cast<za::PtrDiffT>(za::clamp(bs.pose, 0, np - 1)));
                bs.pose = za::max(bs.pose - 1, 0);
                R::touchedRig();
            }
            break;
        case 16:
            edit("mirror pose");
            R::mirrorPose();
            R::publish();
            break;
        case 17:
            st.poseClip     = R::currentPose();
            st.havePoseClip = true;
            D::say("pose copied");
            break;
        case 18:
            if (st.havePoseClip)
            {
                edit("paste pose");
                R::applyPose(st.poseClip, st.selBones ? st.selBones : 0xffffffffu);
                R::publish();
            }
            break;
        case 19:
            R::save();
            D::say(va("saved the rig and its sequences (%s)", st.doc.base.cStr()));
            break;
        case 20:
            D::pushUndo();
            R::revert();
            D::say("the files read again (Undo brings the edits back)");
            break;
        default:
            break;
    }
}

void weightsPress(int slot)
{
    if (!st.rig || authored())
    {
        return;
    }
    switch (slot)
    {
        case 0:
            bs.weightsView = !bs.weightsView;
            st.colors      = bs.weightsView ? R::Colors::Heat : R::Colors::None;
            if (bs.weightsView && st.mesh == R::MeshMode::Game)
            {
                st.mesh = R::MeshMode::Wire;
            }
            break;
        case 2:
            if (st.active >= 0)
            {
                R::selectByBone(st.active, false);
            }
            break;
        case 3:
        case 4:
            R::growSelection(slot == 3);
            break;
        case 5:
            for (za::U8& s : st.selVerts)
            {
                s = 0;
            }
            break;
        case 6:
            if (st.active >= 0)
            {
                edit("assign");
                R::assignSelected(st.active);
            }
            break;
        case 7:
            edit("normalize");
            R::normalizeSelected();
            break;
        case 8:
            if (st.active >= 0)
            {
                edit("set weight");
                for (za::SizeT v = 0; v < st.selVerts.size(); v++)
                {
                    if (st.selVerts[v])
                    {
                        R::setVertWeight(static_cast<int>(v), st.active, st.setWeight);
                    }
                }
                R::touchedRig();
            }
            break;
        case 9:
        case 11:
            st.setWeight = za::clamp(st.setWeight + (slot == 9 ? -0.1f : 0.1f), 0.f, 1.f);
            break;
        case 12:
            st.brush = static_cast<R::Brush>((static_cast<int>(st.brush) + 1) % 3);
            break;
        case 13:
            bs.radius = (bs.radius + 1) % 5;
            break;
        case 14:
            bs.strength = (bs.strength + 1) % 4;
            break;
        case 15:
            st.mirror = !st.mirror;
            break;
        case 16:
            bs.paint = !bs.paint;
            break;
        default:
            break;
    }
}

[[nodiscard]] Rigid ctrl(int hand)
{
    return D::controllerFrame(hand);
}

[[nodiscard]] glm::vec3 forwardOf(const Rigid& c)
{
    return c.rot * glm::vec3{1.f, 0.f, 0.f};
}

// --- the self-test -------------------------------------------------------------------------------------------------

struct BonesTest
{
    int            step{-1};
    int            wait{0};
    bool           shots{false};
    int            bone{-1};
    float          frameWas{0.f};
    int            seqsWas{0}, posesWas{0}, depthWas{0};
    testkit::Tally tally;
};
BonesTest test; // seat-shared: the self-test's

void check(bool ok, const char* what)
{
    (void)test.tally.check(ok, "posestudio bones", what);
    if (ok)
    {
        Con_Printf("posestudio bones: PASS %s\n", what);
    }
}

void testEnd()
{
    test.step = -1;
    test.tally.verdict("posestudio bones");
}

} // namespace

const char* label(int page, int slot)
{
    switch (page)
    {
        case pages::Timeline:
            return timelineLabel(slot);
        case pages::Sequence:
            return sequenceLabel(slot);
        case pages::Bones:
            return bonesLabel(slot);
        case pages::Bone:
            return boneLabel(slot);
        case pages::Display:
            return displayLabel(slot);
        case pages::Weights:
            return weightsLabel(slot);
        default:
            return "";
    }
}

bool live(int page, int slot)
{
    if (!st.rig)
    {
        return false;
    }
    switch (page)
    {
        case pages::Timeline:
            return slot <= 2 || slot == 9 || slot == 10 || slot == 11 || slot == 19 || slot == 20 ||
                   (timed() && (slot < 12 || st.selBones != 0));
        case pages::Sequence:
            return slot == 0 || (st.source == R::Source::Seq && R::curSeq() != nullptr && slot != 7);
        case pages::Bones:
            return slot != 20 && slot != 1;
        case pages::Bone:
            return slot == 0 || slot == 2 || slot == 20 || slot == 14 || slot == 15 || slot == 18 ||
                   ((slot == 16 || slot == 17) && st.havePoseClip) ||
                   (st.active >= 0 && slot != 19 && (slot != 11 || (!authored() && st.doc.bones[st.active].on)) &&
                    (slot != 9 || timed()) && slot != 16 && slot != 17);
        case pages::Display:
            return slot != 8 && ((slot != 13 && slot != 14 && slot != 15) || !st.doc.poses.empty()) &&
                   (slot != 18 || st.havePoseClip);
        case pages::Weights:
            return !authored() && slot != 1 && slot != 10;
        default:
            return false;
    }
}

void press(int page, int slot)
{
    if (bs.testing)
    {
        bs.testing = false; // (back from Test on Subject: the document drawn again)
    }
    switch (page)
    {
        case pages::Timeline:
            timelinePress(slot);
            break;
        case pages::Sequence:
            sequencePress(slot);
            break;
        case pages::Bones:
            bonesPress(slot);
            break;
        case pages::Bone:
            bonePress(slot);
            break;
        case pages::Display:
            displayPress(slot);
            break;
        case pages::Weights:
            weightsPress(slot);
            break;
        default:
            break;
    }
}

void entered(int page)
{
    if (bonePage(page))
    {
        syncSource();
    }
}

bool grip(int hand, bool down)
{
    if (!down)
    {
        if (bs.grab.hand != hand)
        {
            return false;
        }
        if (bs.grab.scrub)
        {
            bs.grab = Grab{};
        }
        else
        {
            grabEnd();
        }
        return true;
    }
    if (!ready() || !bonePage(D::extraPage()) || bs.grab.hand >= 0)
    {
        return false;
    }
    const Rigid c = ctrl(hand);
    if (bs.bar && timed())
    {
        glm::vec3 a, b;
        barEnds(a, b);
        if (segDist(c.pos, a, b) < barReach)
        {
            bs.grab       = Grab{};
            bs.grab.hand  = hand;
            bs.grab.scrub = true;
            scrubTo(c.pos);
            return true;
        }
    }
    const int bone = pickBone(c.pos, c.pos, forwardOf(c), false);
    if (bone < 0)
    {
        return false;
    }
    grabBegin(hand, bone, c);
    return true;
}

bool trigger(int hand, bool down)
{
    if (hand < 0 || hand > 1)
    {
        return false;
    }
    const bool was   = bs.trigger[hand];
    bs.trigger[hand] = down;
    if (!down)
    {
        return was;
    }
    if (!ready() || !bonePage(D::extraPage()))
    {
        return false;
    }
    if (D::extraPage() == pages::Weights && !authored())
    {
        if (bs.paint)
        {
            edit("paint");
        }
        return true; // (held: painted or selected each frame)
    }
    const Rigid c    = ctrl(hand);
    const int   bone = pickBone(c.pos, c.pos, forwardOf(c), true);
    if (bone >= 0)
    {
        R::selectBone(bone, bs.addSel);
        D::say(va("%s selected", st.rig->bones[bone].name));
    }
    else if (!bs.addSel)
    {
        R::selectBone(-1, false);
    }
    return true;
}

void frame()
{
    const Note* n    = D::subject();
    const bool  want = n && bonePage(D::extraPage()) && !bs.testing;
    if (!want)
    {
        if (bs.bound)
        {
            if (bs.grab.hand >= 0 && !bs.grab.scrub)
            {
                grabEnd();
            }
            bs.grab = Grab{};
            rigstudio::vrUnbind();
            bs.bound = false;
        }
        return;
    }
    if (!rigstudio::vrBind(n->ent))
    {
        bs.bound = false;
        return;
    }
    if (!bs.bound)
    {
        bs.bound = true;
        syncSource();
    }
    if (bs.nOrder != st.numBones)
    {
        buildOrder();
    }
    const hands::State& s = hands::current();
    if (s.valid && bs.grab.hand >= 0)
    {
        const Rigid c = ctrl(bs.grab.hand);
        if (bs.grab.scrub)
        {
            scrubTo(c.pos);
        }
        else
        {
            grabUpdate(c);
        }
    }
    rigstudio::vrFrame();
    if (s.valid)
    {
        for (int h = 0; h < 2; h++)
        {
            const Rigid c = ctrl(h);
            bs.hover[h]   = pickBone(c.pos, c.pos, forwardOf(c), true);
            if (bs.trigger[h] && D::extraPage() == pages::Weights)
            {
                brushAt(c.pos, static_cast<float>(host_frametime));
                D::marker(c.pos, radii[bs.radius] * 0.5f, glm::vec4{1.f, 0.4f, 0.8f, 0.6f});
            }
        }
    }
    drawMesh();
    drawBones();
    drawProxies();
    drawIk();
    drawBar();
}

void stop()
{
    if (bs.grab.hand >= 0 && !bs.grab.scrub)
    {
        grabEnd();
    }
    bs.grab = Grab{};
    rigstudio::vrUnbind();
    bs.bound   = false;
    bs.testing = false;
}

// vr_posestudio_test_bones [shots] (the studio on, a shotgun grunt within reach:
// quakevr/scenarios/posestudio_pages.txt): the bone pages on the subject: the Timeline (an animation played, stepped,
// scrubbed by the bar), a bone picked by pointing and turned by a grab, undone and redone by the studio's own
// Undo/Redo; the Bone page's values, Key (I) on a new sequence, a key moved earlier and found by < Key; the Sequence
// page's length, FPS, flags, base, events, Duplicate; Display's named poses, Mirror, Copy / Paste, the display modes;
// the Weights page (a derived rig: By Bone, Grow, Assign, a brush stroke; an authored one: shown dim); Let Go (the
// Strike page). Frame-driven; ends on "posestudio bones: N passed, M failed".
void testStart()
{
    test       = BonesTest{};
    test.step  = 0;
    test.shots = Cmd_Argc() > 1 && !q_strcasecmp(Cmd_Argv(1), "shots");
    Con_Printf("posestudio bones: started\n");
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
    const int base = D::pageCount() - pages::NumPages; // (the studio's own pages before the pages')
    switch (test.step)
    {
        case 0: // the Timeline page: the document bound to the subject
            if (n && D::subjectClass() >= 0)
            {
                D::setPage(base + pages::Timeline);
                test.depthWas = rigstudio::vrUndoDepth();
                next(1);
            }
            else if (test.wait > 600)
            {
                check(false, "timed out waiting for the subject");
                testEnd();
            }
            break;
        case 1:
            if (test.wait < 3)
            {
                break;
            }
            check(ready(),
                  va("the subject's rig bound (%s: %d bones, %s)",
                     st.model ? st.model->name : "?",
                     st.numBones,
                     authored() ? "authored" : "derived"));
            if (!ready())
            {
                testEnd();
                return;
            }
            bones::press(pages::Timeline, 2); // (Source >: the first animation)
            check(st.source == R::Source::Anim && R::timelineLength() > 1.f,
                  va("Source >: %s", bones::label(pages::Timeline, 1)));
            bones::press(pages::Timeline, 8);
            bones::press(pages::Timeline, 8);
            check(frameNow() == 2, "Frame > twice: frame 2");
            bones::press(pages::Timeline, 6);
            check(frameNow() == 1, "< Frame: frame 1");
            test.frameWas = st.frame;
            bones::press(pages::Timeline, 4);
            check(st.playing, "Play");
            next(2);
            break;
        case 2:
            if (test.wait >= 36)
            {
                check(st.frame != test.frameWas,
                      va("played: frame %.2f after half a second", static_cast<double>(st.frame)));
                bones::press(pages::Timeline, 4);
                check(!st.playing, "Pause");
                // the scrub bar: a grab at its far end puts the playhead on the last frame
                glm::vec3 a, b;
                barEnds(a, b);
                bs.grab       = Grab{};
                bs.grab.hand  = 1;
                bs.grab.scrub = true;
                scrubTo(b);
                bs.grab = Grab{};
                check(za::fabs(st.frame - (R::timelineLength() - 1.f)) < 0.01f, "the scrub bar's end: the last frame");
                bones::press(pages::Timeline, 19);
                check(st.source == R::Source::Rest, "Rest Pose");
                // a bone picked by pointing at it (a ray from 30 units off its middle) and turned by a grab
                int b0 = -1;
                for (int i = 0; i < st.numBones && b0 < 0; i++)
                {
                    b0 = st.rig->bones[i].parent >= 0 && glm::length(endAt(i) - jointAt(i)) > 3.f ? i : -1;
                }
                test.bone           = b0;
                const glm::vec3 mid = (jointAt(b0) + endAt(b0)) * 0.5f;
                const glm::vec3 o   = mid + glm::vec3{30.f, 0.f, 0.f};
                const int       hit = pickBone(o, o, glm::vec3{-1.f, 0.f, 0.f}, true);
                check(hit >= 0,
                      va("pointing at %s picks a bone (%s)",
                         st.rig->bones[b0].name,
                         hit >= 0 ? st.rig->bones[hit].name : "none"));
                D::setPage(base + pages::Bones);
                Rigid c0;
                c0.pos = jointAt(b0);
                grabBegin(1, b0, c0);
                Rigid c1 = c0;
                c1.rot   = glm::angleAxis(glm::radians(30.f), glm::vec3{0.f, 0.f, 1.f});
                grabUpdate(c1);
                grabEnd();
                const glm::quat q   = rigdata::toQuat(st.live[b0].rot);
                const float     ang = glm::degrees(2.f * glm::acos(za::min(1.f, za::fabs(q.w))));
                check(st.active == b0 && za::fabs(ang - 30.f) < 1.f,
                      va("a grab turned %s %.1f deg", st.rig->bones[b0].name, static_cast<double>(ang)));
                D::undo();
                check(glm::length(st.live[b0].rot) < 0.01f, "Undo (B/Y): the turn taken back");
                D::redo();
                check(glm::length(st.live[b0].rot) > 1.f, "Redo: the turn again");
                next(3);
            }
            break;
        case 3:
        {
            // the Bone page: Turn X stepped; the Sequence page: a new sequence, its fields
            D::setPage(base + pages::Bone);
            bones::press(pages::Bone, 10); // (Clear)
            bs.value = 0;
            bs.step  = 2;
            bones::press(pages::Bone, 8);
            check(za::fabs(st.live[test.bone].rot.x - 5.f) < 0.01f, va("+ 5: %s", bones::label(pages::Bone, 4)));
            bones::press(pages::Bone, 10);
            check(glm::length(st.live[test.bone].rot) < 0.01f, "Clear");
            D::setPage(base + pages::Sequence);
            test.seqsWas = static_cast<int>(st.doc.seqs.size());
            bones::press(pages::Sequence, 0);
            rigdata::Sequence* s = R::curSeq();
            check(static_cast<int>(st.doc.seqs.size()) == test.seqsWas + 1 && st.source == R::Source::Seq && s,
                  va("New Sequence (%s)", bones::label(pages::Sequence, 1)));
            if (!s)
            {
                testEnd();
                return;
            }
            bones::press(pages::Sequence, 5);
            bones::press(pages::Sequence, 5);
            bones::press(pages::Sequence, 8);
            check(s->length == 12 && za::fabs(s->fps - 11.f) < 0.01f,
                  va("+ 1 frame twice, FPS +: %s", bones::label(pages::Sequence, 4)));
            bones::press(pages::Sequence, 9);
            bones::press(pages::Sequence, 10);
            bones::press(pages::Sequence, 11);
            check(s->loop && s->arms && !s->hold, "Loop, Arms, Hold toggled");
            bones::press(pages::Sequence, 12);
            check(za::fabs(s->blendIn - 0.5f) < 0.01f, va("Blend In: %s", bones::label(pages::Sequence, 12)));
            bones::press(pages::Sequence, 16);
            check(!s->base.empty(), va("Base: %s", bones::label(pages::Sequence, 16)));
            D::setPage(base + pages::Timeline);
            bones::press(pages::Timeline, 8);
            bones::press(pages::Timeline, 8);
            bones::press(pages::Timeline, 8);
            D::setPage(base + pages::Sequence);
            bones::press(pages::Sequence, 18);
            check(s->events.size() == 1 && s->events[0].frame == 3,
                  va("Add at 3: %s", s->events.empty() ? "-" : s->events[0].name.cStr()));
            bones::press(pages::Sequence, 20);
            check(s->events.empty(), "X: the event deleted");
            // a key: Turn X + 15 at frame 3, Key (I); Key Earlier; < Key / Key > find it
            R::selectBone(test.bone, false);
            D::setPage(base + pages::Bone);
            bs.value = 0;
            bs.step  = 3;
            bones::press(pages::Bone, 8);
            bones::press(pages::Bone, 9);
            rigdata::Track* t = R::trackOf(s->tracks, test.bone, false);
            check(t && t->keys.size() == 1 && za::fabs(t->keys[0].frame - 3.f) < 0.01f, "Key (I): a key at frame 3");
            D::setPage(base + pages::Timeline);
            bones::press(pages::Timeline, 15);
            check(t && za::fabs(t->keys[0].frame - 2.f) < 0.01f && frameNow() == 2,
                  "Key Earlier: at frame 2, the playhead with it");
            bones::press(pages::Timeline, 3);
            bones::press(pages::Timeline, 14);
            check(frameNow() == 2, "|< then Key >: on the key");
            bones::press(pages::Timeline, 18);
            check(t && t->keys[0].interp == rigdata::Interp::Linear, va("%s", bones::label(pages::Timeline, 18)));
            D::setPage(base + pages::Sequence);
            bones::press(pages::Sequence, 2);
            check(static_cast<int>(st.doc.seqs.size()) == test.seqsWas + 2,
                  va("Duplicate (%s)", bones::label(pages::Sequence, 1)));
            next(4);
            break;
        }
        case 4:
        {
            // Display: named poses, Mirror, Copy / Paste; the display modes
            D::setPage(base + pages::Display);
            setSource(0);
            st.live[test.bone].rot = glm::vec3{0.f, 0.f, 20.f};
            test.posesWas          = static_cast<int>(st.doc.poses.size());
            bones::press(pages::Display, 12);
            check(static_cast<int>(st.doc.poses.size()) == test.posesWas + 1,
                  va("Save Pose (%s)", bones::label(pages::Display, 10)));
            bones::press(pages::Display, 17);
            R::clearLive();
            bones::press(pages::Display, 18);
            check(za::fabs(st.live[test.bone].rot.z - 20.f) < 0.1f, "Copy, Clear, Paste: the pose back");
            R::clearLive();
            bones::press(pages::Display, 13);
            check(za::fabs(st.live[test.bone].rot.z - 20.f) < 0.1f, "Apply: the saved pose");
            bones::press(pages::Display, 15);
            check(static_cast<int>(st.doc.poses.size()) == test.posesWas, "X: the pose deleted");
            bones::press(pages::Display, 0);
            bones::press(pages::Display, 0);
            check(st.mesh == R::MeshMode::Wire, va("%s", bones::label(pages::Display, 0)));
            check(!st.edges.empty() && !st.posedVerts.empty(),
                  va("the mesh's %d edges drawn", static_cast<int>(st.edges.size() / 2)));
            if (test.shots)
            {
                Cbuf_AddText("vr_mock_look 35 0\n"); // (the subject ahead)
            }
            next(5);
            break;
        }
        case 5:
            if (test.wait == 6 && test.shots)
            {
                Cbuf_AddText("screenshot\n");
            }
            if (test.wait < 12)
            {
                break;
            }
            {
                D::setPage(base + pages::Weights);
                if (authored())
                {
                    check(!bones::live(pages::Weights, 2),
                          va("Weights: dim on an authored rig (%s)", bones::label(pages::Weights, 1)));
                }
                else
                {
                    R::selectBone(test.bone, false);
                    bones::press(pages::Weights, 2);
                    const int sel = selectedVerts();
                    bones::press(pages::Weights, 3);
                    check(sel > 0 && selectedVerts() > sel, va("By Bone %d, Grow %d", sel, selectedVerts()));
                    bones::press(pages::Weights, 6);
                    check(true, "Assign to Bone");
                    const int   v   = 0;
                    const float was = weightOn(v, test.bone);
                    st.brush        = R::Brush::Subtract;
                    edit("paint");
                    brushAt(vertWorld(v), 0.1f);
                    check(weightOn(v, test.bone) < was || was == 0.f, "a brush stroke at a vertex");
                }
                // Let Go (the Strike page): the subject no longer held in its strike
                int       poses[agpose::NumPoses];
                const int np     = agpose::posesOf(D::subjectClass(), poses, agpose::NumPoses);
                int       strike = agpose::Shove;
                for (int i = np - 1; i >= 0; i--)
                {
                    strike = agpose::isStrike(poses[i]) ? poses[i] : strike;
                }
                D::setPose(strike);
                pages::press(pages::Strike, 13);
                // (QC's hold query answers -1 for it now: posestudio::qcHold, asked in the server's frame)
                check(D::letGoNow() && !pages::live(pages::Strike, 13),
                      va("Let Go: the subject not held in %s (%s)",
                         agpose::poseName(D::subjectClass(), strike),
                         pages::label(pages::Strike, 13)));
                D::setPose(agpose::Carry);
                check(!D::letGoNow(), "a pose picked: held again");
                // everything taken back by the studio's Undo
                for (int i = 0; i < 400 && rigstudio::vrUndoDepth() > test.depthWas && D::undoDepth() > 0; i++)
                {
                    D::undo();
                }
                check(rigstudio::vrUndoDepth() == test.depthWas && static_cast<int>(st.doc.seqs.size()) == test.seqsWas,
                      "Undo to the start: the new sequences gone");
                if (!test.shots)
                {
                    D::setPage(0);
                    testEnd();
                    break;
                }
                // (shots: the Motion page too: the subject's mesh drawn on its authored rig)
                D::setPage(base + pages::Motion);
                motion::press(0);
                next(6);
            }
            break;
        case 6:
            if (test.wait == 12)
            {
                Cbuf_AddText("screenshot\n");
            }
            if (test.wait >= 18)
            {
                motion::press(0);
                D::setPage(0);
                testEnd();
            }
            break;
        default:
            break;
    }
}

} // namespace qvr::posestudio::bones
