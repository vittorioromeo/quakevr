// vr_rigstudio_copy.cpp -- the Rig Studio's Copy Pose window (2026-12-13, rigcopy; RIGSTUDIO.md "Copy Pose"; ROUND28.md
// "rigcopy"): an armed humanoid's pose keys (vr_agpose.hpp) copied From one kind, class and pose To any others, picked
// in a kinds x classes grid. What: the key on screen, the pose (a strike's every key, with its times), or every pose
// of the class; only the parts ticked (the right arm, the left arm and off hand, the torso, a strike's times, the IK
// stretch); mirrored left to right. On the same humanoid a copy is the numbers as they are. Between humanoids it is
// "by eye": the source and each target stand beside the subject (qolStandIns), each key is held on them, and the
// target's key is set so that what is drawn matches: the weapon turned as the source's, the hand at the source's place
// from its shoulders by the target's own shoulder width and arm length, the elbows' poles and the torso's turn as they
// are. Keys he tuned himself (agpose::tuned) are marked and kept unless Replace is ticked. Preview leaves the result
// laid on, the targets standing beside the subject; Apply keeps it as one undo step, Discard puts everything back.
// Ctrl+C / Ctrl+V (the Pose Keys tool) copy and paste the key on screen. Console: vr_rigstudio_copy; test:
// vr_rigstudio_test_copy.

#include "cvar_type.h"
#include <stddef.h>
#include "vr_rigstudio_internal.hpp"
#include "vr_agarms.hpp"
#include "vr_agpose.hpp"
#include "vr_agoffgrip.hpp"
#include "cvars/vr_cvars_agrunt.hpp"
#include "strl_fn.h"
#include "common.h"
#include "cvar.h"
#include "cmd.h"
#include "console.h"
#include "host.h"
#include "vr_posestudio.hpp"
#include "vr_rigpose.hpp"
#include "vr_testkit.hpp"
#include "vr_toolgun.hpp"

#include "thirdparty/imgui/imgui.h"

#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/String/String.hpp"

#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/geometric.hpp>
#include <glm/gtc/quaternion.hpp>

using namespace qvr;
using namespace qvr::rigstudio::detail;

namespace
{

// What a copy takes of a key
enum CopyPart : unsigned
{
    PartRight = 1, // the right arm: Right Place and Turn, the right elbow's pole
    PartLeft = 2, // the left arm and the off hand: Left Place and Turn, the left elbow's pole, the grip offset, Off Hand
    PartTorso   = 4,  // the torso's turn
    PartTimes   = 8,  // a strike's times: each key's place in its act, its in-between keys
    PartStretch = 16, // the class's IK stretch (every pose of the class only)
    PartAll     = 31,
};
enum CopyWhat : int
{
    WhatKey = 0, // the key on screen (a strike's one phase)
    WhatPose,    // the pose: a strike's every key
    WhatClass,   // every pose of the class
};
// Between humanoids
enum CopyHow : int
{
    HowEye = 0, // by eye: measured on stand-ins
    HowNumbers, // the numbers as they are
    HowFitted,  // the numbers by the old fit (Copy to the other kind's): the measure's baseline
};
enum CopyItemStatus : int
{
    ItemWaiting = 0,
    ItemCopied,
    ItemKept,    // tuned by him: kept (Replace not ticked)
    ItemNumbers, // by eye asked, never held (no stand-in, another pose): its numbers fitted instead
};

constexpr int   copySettleFrames = 24;  // frames a held key is given before it is measured (the arms' eases)
constexpr int   copySettleMost   = 96;  // ... at most, an off hand's second grip still easing
constexpr int   copyStandMost    = 400; // frames a stand-in is waited for
constexpr int   copyRoundsMost   = 4;   // corrections of one key
constexpr float copyNearUnits    = 0.05f;
constexpr float copyNearDegrees  = 0.5f;
constexpr int   copyCellsShown   = standInMost - 1; // targets beside the source
constexpr int   copyCastKind     = 3;               // (the one kind that casts)

struct CopyItem
{
    int   src{-1}, dst{-1}; // key codes (dst the code edited: agpose::editTarget's)
    int   cell{-1};
    bool  eye{false};     // held on stand-ins and measured
    bool  correct{false}; // ... and set by what is measured (else measured only)
    bool  tuned{false};
    bool  shipped{false}; // (a shipped pose of its own, not in his config: replaced)
    int   status{ItemWaiting};
    int   rounds{0};
    bool  final{false}, measured{false};
    float angle{0.f},
        reach{0.f}; // as drawn when done: the weapon off the source's (degrees), the hand off its place (units)
    float       bestErr{0.f};
    agpose::Key bestKey;
    bool        settled{false}, unsettled{false}, restored{false};
    agpose::Key keyBefore; // (before its limits' move was laid on)
    float       reachBefore{0.f};
};

struct CopyCell
{
    int   kind{0}, klass{0};
    int   keys{0}, kept{0}, numbers{0}, shipped{0};
    float angle{0.f}, reach{0.f};
    bool  measured{false};
};

struct CopyCellInfo
{
    bool holds{false}; // the kind holds a weapon of the class
    int  keys{0}, tuned{0}, shipped{0};
};

struct CopyStats
{
    int   n{0};
    float angleSum{0.f}, angleMost{0.f}, reachSum{0.f}, reachMost{0.f};
};

struct CopyTest
{
    int            phase{-1}, wait{0};
    testkit::Tally c;
    za::String     poses0, stretch0;
    int            base{0}, undoWas{0};
    float          eyeAngle{0.f}, eyeReach{0.f};
    Camera         cam{}; // his view before the copy by eye
    za::String     before;
};

// The window's choices: From, What, To
struct CopyChoice
{
    bool     follow{true}; // From is what is on screen
    int      kind{0}, klass{agpose::Gun}, pose{agpose::Carry}, phase{0};
    int      what{WhatPose};
    unsigned parts{PartAll};
    bool     mirror{false}, replace{false}, grip{false};
    int      how{HowEye};
    bool     to[agpose::numKinds][agpose::NumClasses]{};
};

struct CopyState : CopyChoice
{
    [[nodiscard]] const CopyChoice& ch() const
    {
        return *this;
    }
    void choose(const CopyChoice& c)
    {
        static_cast<CopyChoice&>(*this) = c;
    }
    bool show{false}, wasShown{false};
    bool debug{false}; // (`vr_rigstudio_copy debug 1`: each key's measure on the console)
    // The grid's cells as they would be copied (refreshed when a choice or the keys change)
    CopyCellInfo info[agpose::numKinds][agpose::NumClasses]{};
    unsigned     infoSig{0};
    int          infoFrame{-1000};
    // The copy under way: 0 none, 1 running, 2 done and shown (a preview)
    int                  state{0};
    bool                 applyWhenDone{false}, measureAll{false}, jobGrip{false};
    int                  fromKind{0}, fromClass{0}; // (the job's source)
    unsigned             jobParts{0};
    za::Vector<CopyItem> items;
    za::Vector<CopyCell> cells;
    za::Vector<int>      eyeCells; // the cells measured on stand-ins, in batches of cellsShown
    int                  batch{0}, step{0}, wait{0}, keyI{0};
    za::Vector<int>      keys; // the batch's keys (pose * 10 + phase)
    za::String           before, beforeStretch;
    int                  shownFirst{0}, shownKey{0}; // the preview: the first cell standing, the key held
    // The view while stand-ins are up: the whole row framed beside the window (copyFrameRow); his camera kept to put
    // back when they go.
    Camera camWas{}, camSet{};
    bool   camSaved{false};
    int    camN{-1};
    float  camLo{0.f}, camHi{1.f}; // the free part of the screen's width it was framed for
    float  winX{0.f}, winW{0.f};   // the window's place on the display (0 wide: not drawn)
    char   report[256]{};
    // Ctrl+C
    bool        haveClip{false};
    int         clipCode{-1};
    agpose::Key clipKey;
    // `vr_rigstudio_copy measure`
    int             measure{-1}; // the job's number (-1 none)
    za::Vector<int> measureClasses;
    CopyStats       stats[2][agpose::NumClasses];
    CopyTest        t;
};
CopyState cpy; // seat-shared: the Rig Studio is one flat-screen window

[[nodiscard]] int copyKindCount()
{
    toolgun::armed::refresh();
    return za::min(static_cast<int>(agpose::numKinds), toolgun::armed::kindCount());
}

[[nodiscard]] const char* copyPosesText()
{
    return vr_agrunt_poses.string ? vr_agrunt_poses.string : "";
}

[[nodiscard]] const char* copyStretchText()
{
    return vr_agrunt_ik_stretch.string ? vr_agrunt_ik_stretch.string : "";
}

[[nodiscard]] float copyAngleBetween(const glm::quat& a, const glm::quat& b)
{
    return glm::length(agpose::turnOf(glm::normalize(a) * glm::inverse(glm::normalize(b))));
}

[[nodiscard]] bool copyClassHasPose(int klass, int pose)
{
    int       poses[agpose::NumPoses];
    const int n = agpose::posesOf(klass, poses, agpose::NumPoses);
    for (int i = 0; i < n; i++)
    {
        if (poses[i] == pose)
        {
            return true;
        }
    }
    return false;
}

// The parts of `from` laid on `to`.
[[nodiscard]] agpose::Key copyMerged(const agpose::Key& to, const agpose::Key& from, unsigned parts, bool time)
{
    agpose::Key r = to;
    if (parts & PartRight)
    {
        r.v[agpose::RPos]   = from.v[agpose::RPos];
        r.v[agpose::RTurn]  = from.v[agpose::RTurn];
        r.v[agpose::ElbowR] = from.v[agpose::ElbowR];
    }
    if (parts & PartLeft)
    {
        r.v[agpose::LPos]     = from.v[agpose::LPos];
        r.v[agpose::LTurn]    = from.v[agpose::LTurn];
        r.v[agpose::ElbowL]   = from.v[agpose::ElbowL];
        r.v[agpose::GripPos]  = from.v[agpose::GripPos];
        r.v[agpose::GripTurn] = from.v[agpose::GripTurn];
        r.v[agpose::OffHand]  = from.v[agpose::OffHand];
    }
    if (parts & PartTorso)
    {
        r.v[agpose::Torso] = from.v[agpose::Torso];
    }
    if ((parts & PartTimes) || time)
    {
        r.v[agpose::Time] = from.v[agpose::Time];
    }
    return r;
}

[[nodiscard]] bool copySameKey(const agpose::Key& a, const agpose::Key& b, float within = 0.011f)
{
    for (int p = 0; p < agpose::NumParts; p++)
    {
        for (int i = 0; i < 3; i++)
        {
            if (za::abs(a.v[p][i] - b.v[p][i]) > within)
            {
                return false;
            }
        }
    }
    return true;
}

// The source's keys a copy takes: `what` of (kind, klass, pose, phase).
void copySourceKeys(int kind, int klass, int pose, int phase, int what, unsigned parts, za::Vector<int>& out)
{
    const auto poseKeys = [&](int p)
    {
        if (!agpose::isStrike(p))
        {
            out.pushBack(agpose::code(kind, klass, p, 0));
            return;
        }
        for (int ph = 0; ph < agpose::maxStrikeKeys; ph++)
        {
            const int c = agpose::code(kind, klass, p, ph);
            if (ph < agpose::numPhases || ((parts & PartTimes) && agpose::hasKey(c)))
            {
                out.pushBack(c);
            }
        }
    };
    if (what == WhatKey)
    {
        out.pushBack(agpose::code(kind, klass, pose, agpose::isStrike(pose) ? phase : 0));
    }
    else if (what == WhatPose)
    {
        poseKeys(pose);
    }
    else
    {
        int       poses[agpose::NumPoses];
        const int n = agpose::posesOf(klass, poses, agpose::NumPoses);
        for (int i = 0; i < n; i++)
        {
            poseKeys(poses[i]);
        }
    }
}

// The key of cell (kind, klass) that source key `src` is copied onto (-1: none there: the class has no such pose,
// the key is the source's own, a key shared by more than the class when a whole class is copied).
[[nodiscard]] int copyTargetOf(int src, int kind, int klass, int what, bool mirror)
{
    const int pose = agpose::poseOf(src);
    if (!copyClassHasPose(klass, pose) ||
        (pose == agpose::Cast && (kind != copyCastKind || agpose::kindOf(src) != copyCastKind)))
    {
        return -1;
    }
    const int raw = agpose::code(kind, klass, pose, agpose::phaseOf(src));
    const int dst = agpose::editTarget(raw);
    if (what == WhatClass && dst != raw)
    {
        return -1; // (the shared Pickup, a Dazzle Shield shared by classes held alike: not a class's own)
    }
    return dst == agpose::editTarget(src) && !mirror ? -1 : dst;
}

// Whether a copy between humanoids of source key `src` is measured on stand-ins.
[[nodiscard]] bool copyByEye(int src, int dst, unsigned parts, int how, bool measureAll)
{
    const int pose = agpose::poseOf(src);
    return agpose::kindOf(src) != agpose::kindOf(dst) && (how == HowEye || measureAll) &&
           (parts & (PartRight | PartLeft)) && pose != agpose::Pickup && pose != agpose::Dazzle &&
           pose == agpose::poseOf(dst) && agpose::phaseOf(src) == agpose::phaseOf(dst);
}

void copyRefreshInfo()
{
    unsigned sig = static_cast<unsigned>(
        agpose::code(cpy.kind, cpy.klass, cpy.pose, cpy.phase) * 64 + cpy.what * 2 + (cpy.mirror ? 1 : 0));
    sig = (sig * 32u + cpy.parts) * 4u + static_cast<unsigned>(cpy.state);
    for (const char* s = copyPosesText(); *s; s++)
    {
        sig = sig * 31u + static_cast<unsigned char>(*s);
    }
    if (sig == cpy.infoSig && host_framecount - cpy.infoFrame < 240 && cpy.infoFrame >= 0)
    {
        return;
    }
    cpy.infoSig   = sig;
    cpy.infoFrame = host_framecount;
    za::Vector<int> src;
    copySourceKeys(cpy.kind, cpy.klass, cpy.pose, cpy.phase, cpy.what, cpy.parts, src);
    const int nk = copyKindCount();
    for (int k = 0; k < agpose::numKinds; k++)
    {
        for (const int c : agpose::classOrder)
        {
            CopyCellInfo& ci = cpy.info[k][c];
            ci               = CopyCellInfo{};
            int c1 = 0, c2 = 0;
            ci.holds = k < nk && weaponsForClass(k, c, c1, c2);
            for (za::SizeT i = 0; ci.holds && i < src.size(); i++)
            {
                const int dst = copyTargetOf(src[i], k, c, cpy.what, cpy.mirror);
                ci.keys += dst >= 0 ? 1 : 0;
                if (dst < 0)
                {
                    continue;
                }
                // (a preview up or a copy running has laid its keys: what the key was when the copy started counts)
                bool mine = agpose::tuned(dst), row = !mine && agpose::shippedOwn(dst);
                for (za::SizeT j = 0; cpy.state != 0 && j < cpy.items.size(); j++)
                {
                    if (cpy.items[j].dst == dst)
                    {
                        mine = cpy.items[j].tuned;
                        row  = cpy.items[j].shipped;
                        break;
                    }
                }
                ci.tuned += mine ? 1 : 0;
                ci.shipped += row ? 1 : 0;
            }
        }
    }
}

// What Apply would do with the cells ticked now: the keys it changes, the keys of his it keeps (Replace not ticked),
// the shipped poses of their own among the changed ones.
struct CopyCount
{
    int ticked{0}, keys{0}, tuned{0}, changes{0}, keeps{0}, shipped{0};
};

[[nodiscard]] CopyCount copyCount()
{
    copyRefreshInfo();
    CopyCount n;
    for (int k = 0; k < agpose::numKinds; k++)
    {
        for (const int c : agpose::classOrder)
        {
            const CopyCellInfo& ci = cpy.info[k][c];
            if (!cpy.to[k][c] || !ci.holds || ci.keys == 0)
            {
                continue;
            }
            n.ticked++;
            n.keys += ci.keys;
            n.tuned += ci.tuned;
            n.shipped += ci.shipped;
        }
    }
    n.keeps   = cpy.replace ? 0 : n.tuned;
    n.changes = n.keys - n.keeps;
    return n;
}

// ---- By eye: what is drawn on the source carried to the target's body ----

struct CopyBody
{
    glm::vec3 mid{0.f};                                                  // between the shoulders
    glm::vec3 fwd{1.f, 0.f, 0.f}, lat{0.f, 1.f, 0.f}, up{0.f, 0.f, 1.f}; // its frame: the shoulders' line, level
    float     half{9.f};                                                 // half the shoulders' width
    float     arm{15.f}; // an arm's length (shoulder, elbow, wrist; unstretched)
};

[[nodiscard]] CopyBody copyBodyOf(const posestudio::Note& n)
{
    const agarms::Placed& P = n.placed;
    CopyBody              b;
    b.mid             = (P.shoulder[0] + P.shoulder[1]) * 0.5f;
    const glm::vec3 d = P.shoulder[1] - P.shoulder[0];
    b.half            = za::max(glm::length(d) * 0.5f, 1.f);
    glm::vec3 lat{d.x, d.y, 0.f};
    b.lat   = glm::length(lat) > 1e-3f ? glm::normalize(lat) : glm::vec3{0.f, 1.f, 0.f};
    b.fwd   = glm::cross(b.lat, glm::vec3{0.f, 0.f, 1.f});
    b.up    = glm::vec3{0.f, 0.f, 1.f};
    float a = 0.f;
    for (int h = 0; h < 2; h++)
    {
        a += (glm::length(P.elbow[h] - P.shoulder[h]) + glm::length(P.wristAt[h] - P.elbow[h])) /
             za::max(P.stretch[h], 1.f);
    }
    b.arm = za::max(a * 0.5f, 1.f);
    return b;
}

// Point `p` of body `s` (model space) on body `d`: between the shoulders by the shoulders' width, past them and
// forward, back, up and down by the arm's length.
[[nodiscard]] glm::vec3 copyCarried(const CopyBody& s, const CopyBody& d, const glm::vec3& p)
{
    const glm::vec3 r   = p - s.mid;
    const float     k   = d.arm / s.arm;
    const float     lat = glm::dot(r, s.lat), a = za::abs(lat);
    const float     l2 = (a <= s.half ? a * d.half / s.half : d.half + (a - s.half) * k) * (lat < 0.f ? -1.f : 1.f);
    return d.mid + d.lat * l2 + d.fwd * (glm::dot(r, s.fwd) * k) + d.up * (glm::dot(r, s.up) * k);
}

struct CopyEye
{
    float       angle{0.f}, reach{0.f}; // as drawn: the weapon off the source's, the hand off its carried place
    float       err{0.f};               // what the key is off by (units; a degree counts 0.1)
    bool        limited{false};         // a hand held off its goal (out of reach, in the body)
    agpose::Key key;                    // the target's key set right
    agpose::Key settled;                // ... `key` as it is, each held-off hand's goal moved to where it is drawn
};

// Target `D` (its key `key` now) against source `S`, both held in the same key: what is off, and the key that puts
// the target's hands and weapons where the source's are drawn. The correction is fed by what is drawn (the engine
// lays more on a goal than the key: an AD knight's arm retarget moves the hold), less what the limits did: a hand
// brought into reach or pushed out of the body is taken back to where its goal put it (Auto-Fix's vectors), so a
// place the target's body cannot take never winds the key up; `settled` then lays the limits' move on the key, so the
// key says what is drawn.
[[nodiscard]] CopyEye copyEyeMeasure(const posestudio::Note& S, const posestudio::Note& D, const agpose::Key& key, unsigned parts)
{
    CopyEye r;
    r.key             = key;
    r.settled         = key;
    const CopyBody bs = copyBodyOf(S), bd = copyBodyOf(D);
    for (int h = 0; h < 2; h++)
    {
        if (!(parts & (h == 0 ? PartRight : PartLeft)))
        {
            continue;
        }
        const agarms::Targets &ts = S.t, &td = D.t;
        const agarms::Placed & ps = S.placed, &pd = D.placed;
        if (h == 1 && (ts.second || ts.cup || td.second || td.cup))
        {
            continue; // (on the gun: it follows the gun; its grip offset is the key's numbers)
        }
        if (ts.goal[h] != td.goal[h] || ts.goal[h] == agarms::Goal::None)
        {
            continue;
        }
        const bool frame = ts.goal[h] == agarms::Goal::Frame;
        if (frame && !(ps.on[h] && pd.on[h]))
        {
            continue;
        }
        const int       pp   = h == 0 ? agpose::RPos : agpose::LPos;
        const glm::vec3 want = copyCarried(bs, bd, ps.hand[h].pos);
        // (what the limits moved the hand by: towards its shoulder into reach, out of the body level from the chest)
        const glm::vec3 toS = pd.shoulder[h] - pd.wristAt[h];
        glm::vec3       out = pd.wristAt[h] - pd.chest.pos;
        out.z               = 0.f;
        const glm::vec3 lim = (pd.reach[h] > copyNearUnits && glm::length(toS) > 1e-3f ? glm::normalize(toS) * pd.reach[h]
                                                                                       : glm::vec3{0.f}) +
                              (pd.pushed[h] > copyNearUnits && glm::length(out) > 1e-3f
                                   ? glm::normalize(out) * pd.pushed[h]
                                   : glm::vec3{0.f});
        const glm::vec3 d = want - (pd.hand[h].pos - lim);
        r.reach           = za::max(r.reach, glm::length(pd.hand[h].pos - want));
        r.err             = za::max(r.err, glm::length(d));
        r.limited         = r.limited || glm::length(lim) > 0.3f;
        if (cpy.debug)
        {
            Con_Printf(
                "rigcopy debug: kind %d hand %d goal %d: hand off %.2f, key off %.2f, reach %.2f pushed %.2f, moved %.2f "
                "(shoulders %.1f > %.1f, arm %.1f > %.1f)\n",
                D.kind,
                h,
                static_cast<int>(td.goal[h]),
                static_cast<double>(glm::length(pd.hand[h].pos - want)),
                static_cast<double>(glm::length(d)),
                static_cast<double>(pd.reach[h]),
                static_cast<double>(pd.pushed[h]),
                static_cast<double>(pd.retargetMoved),
                static_cast<double>(bs.half * 2.f),
                static_cast<double>(bd.half * 2.f),
                static_cast<double>(bs.arm),
                static_cast<double>(bd.arm));
        }
        r.key.v[pp]     = key.v[pp] + d;
        r.settled.v[pp] = key.v[pp] + lim;
        if (frame)
        {
            // (a held weapon: its goal turned as the source's weapon is drawn, about the hand; from the goal's own
            // turn, not the drawn one: a wrist at its limit never winds the turn up)
            const glm::quat wantRot = glm::normalize(ps.weapon[h].rot);
            const glm::quat dR      = glm::normalize(wantRot * glm::inverse(glm::normalize(td.weapon[h].rot)));
            const glm::vec3 lever   = pd.weapon[h].pos - pd.hand[h].pos;
            const float     ang     = copyAngleBetween(pd.weapon[h].rot, wantRot);
            r.angle                 = za::max(r.angle, ang);
            r.err                   = za::max(r.err, copyAngleBetween(td.weapon[h].rot, wantRot) * 0.1f);
            r.key.v[pp]             = r.key.v[pp] + (dR * lever - lever);
            r.key.v[pp + 1]         = agpose::turnOf(dR * agpose::turnRotation(key.v[pp + 1]));
        }
    }
    return r;
}

// ---- The copy ----

void copyStandInsOff()
{
    qolStandIns(nullptr, 0, false);
    if (cpy.camSaved)
    {
        st.cam = cpy.camWas; // (his view back as it was before the stand-ins)
    }
    cpy.camSaved = false;
    cpy.camN     = -1;
}

// The view on the row of the subject and its `n` stand-ins, all of them in sight from the front, in the part of the
// screen the windows leave free (this window, the panels at the sides where they are by default). Once per row: he
// can look about after. His camera is put back when the stand-ins go (copyStandInsOff).
void copyFrameRow(int n)
{
    constexpr float sidePanel = 290.f, body = 60.f, tall = 110.f;
    const View&     v  = st.view;
    float           lo = 0.f, hi = 1.f;
    if (v.w > 1000.f)
    {
        float left = sidePanel, right = v.w - sidePanel;
        if (cpy.winW > 0.f)
        {
            const float a = cpy.winX - v.x, b = cpy.winX + cpy.winW - v.x;
            if (a + b < v.w)
            {
                left = za::max(left, b);
            }
            else
            {
                right = za::min(right, a);
            }
        }
        if (right - left > v.w * 0.3f)
        {
            lo = left / v.w;
            hi = right / v.w;
        }
    }
    // (framed once per row; again when the window moved, if the view is still the one set here: he has not looked
    // about since)
    const bool mine  = cpy.camSaved && glm::length(st.cam.focus - cpy.camSet.focus) < 0.01f &&
                       za::abs(st.cam.dist - cpy.camSet.dist) < 0.01f && za::abs(st.cam.yaw - cpy.camSet.yaw) < 0.01f &&
                       za::abs(st.cam.pitch - cpy.camSet.pitch) < 0.01f;
    const bool moved = za::abs(lo - cpy.camLo) > 0.01f || za::abs(hi - cpy.camHi) > 0.01f;
    if (n == cpy.camN && !(mine && moved))
    {
        return;
    }
    if (!cpy.camSaved)
    {
        cpy.camWas   = st.cam;
        cpy.camSaved = true;
    }
    cpy.camN           = n;
    cpy.camLo          = lo;
    cpy.camHi          = hi;
    const float     tx = v.tanX > 0.05f ? v.tanX : 1.f, ty = v.tanY > 0.05f ? v.tanY : 0.75f;
    const float     sy = st.stageYaw * 0.0174532925f;
    const glm::vec3 stageRight{za::sin(sy), -za::cos(sy), 0.f};
    // (the stand-ins alternate: the first on the subject's right, the next on its left ...)
    const float gap = qolStandInGap();
    const int   nr = (n + 1) / 2, nl = n / 2;
    const float span = gap * static_cast<float>(n) + body;
    const float dist = za::max(za::max(span / (2.f * tx * (hi - lo) * 0.92f), tall / (2.f * ty * 0.62f)), 60.f);
    const glm::vec3 centre = st.stage + stageRight * (gap * static_cast<float>(nr - nl) * 0.5f) + glm::vec3{0.f, 0.f, 30.f};
    // (from the front the subject's right is the screen's left; the row's middle at the free part's middle)
    st.cam.yaw   = st.stageYaw + 180.f;
    st.cam.pitch = 6.f;
    st.cam.dist  = dist;
    st.cam.look  = false;
    st.cam.focus = centre + stageRight * (((lo + hi) * 0.5f - 0.5f) * 2.f * dist * tx);
    cpy.camSet   = st.cam;
}

// The stand-ins: the source, then the cells from `first` on (`eyeOnly`: of the measured ones).
void copyStandInsFor(int first, bool eyeOnly)
{
    StandIn list[standInMost];
    int     n     = 0;
    list[n++]     = StandIn{cpy.fromKind, cpy.fromClass};
    const int all = static_cast<int>(eyeOnly ? cpy.eyeCells.size() : cpy.cells.size());
    for (int i = first; i < all && n < standInMost; i++)
    {
        const CopyCell& c = cpy.cells[static_cast<za::SizeT>(eyeOnly ? cpy.eyeCells[static_cast<za::SizeT>(i)] : i)];
        list[n++]         = StandIn{c.kind, c.klass};
    }
    qolStandIns(list, n, true);
    copyFrameRow(n);
}

// The stand-in of cell `cell` in the batch standing (-1 none).
[[nodiscard]] int copyStandInOf(int cell)
{
    for (int i = 0; i < copyCellsShown; i++)
    {
        const za::SizeT at = static_cast<za::SizeT>(cpy.batch * copyCellsShown + i);
        if (at < cpy.eyeCells.size() && cpy.eyeCells[at] == cell)
        {
            return 1 + i;
        }
    }
    return -1;
}

void copySumUp()
{
    int   copied = 0, kept = 0, numbers = 0, shipped = 0;
    float angle = 0.f, reach = 0.f;
    bool  measured = false;
    for (CopyCell& c : cpy.cells)
    {
        c.keys = c.kept = c.numbers = c.shipped = 0;
        c.angle = c.reach = 0.f;
        c.measured        = false;
    }
    for (const CopyItem& it : cpy.items)
    {
        CopyCell& c = cpy.cells[static_cast<za::SizeT>(it.cell)];
        if (it.status == ItemKept)
        {
            c.kept++;
            kept++;
            continue;
        }
        c.keys++;
        copied++;
        c.shipped += it.shipped ? 1 : 0;
        shipped += it.shipped ? 1 : 0;
        c.numbers += it.status == ItemNumbers ? 1 : 0;
        numbers += it.status == ItemNumbers ? 1 : 0;
        if (it.measured)
        {
            c.measured = measured = true;
            c.angle               = za::max(c.angle, it.angle);
            c.reach               = za::max(c.reach, it.reach);
            angle                 = za::max(angle, it.angle);
            reach                 = za::max(reach, it.reach);
        }
    }
    char tail[160]{};
    if (measured)
    {
        q_snprintf(tail,
                   sizeof(tail),
                   "; as drawn the weapon within %.1f degrees, the hand within %.1f units of the source's",
                   static_cast<double>(angle),
                   static_cast<double>(reach));
    }
    // (only what happened is said: the shipped poses replaced, the keys of his kept, the keys not held)
    char overShipped[64]{}, keptText[96]{}, byNumbers[48]{};
    if (shipped > 0)
    {
        q_snprintf(overShipped, sizeof(overShipped), ", %d over a shipped pose of its own", shipped);
    }
    if (kept > 0)
    {
        q_snprintf(keptText,
                   sizeof(keptText),
                   ", %d you tuned kept%s",
                   kept,
                   copied == 0 ? " (tick Replace the keys I tuned to overwrite them)" : "");
    }
    if (numbers > 0)
    {
        q_snprintf(byNumbers, sizeof(byNumbers), ", %d by numbers (not held)", numbers);
    }
    const int cells = static_cast<int>(cpy.cells.size());
    q_snprintf(cpy.report,
               sizeof(cpy.report),
               "%d %s changed on %d humanoid and class %s%s%s%s%s",
               copied,
               copied == 1 ? "key" : "keys",
               cells,
               cells == 1 ? "cell" : "cells",
               overShipped,
               keptText,
               byNumbers,
               tail);
}

void copyJobApply(bool keep)
{
    if (cpy.state != 2)
    {
        return;
    }
    cpy.state = 0;
    copyStandInsOff();
    const za::String poses{copyPosesText()}, stretch{copyStretchText()};
    Cvar_SetQuick(&vr_agrunt_poses, cpy.before.cStr());
    Cvar_SetQuick(&vr_agrunt_ik_stretch, cpy.beforeStretch.cStr());
    if (keep)
    {
        int n = 0;
        for (const CopyItem& it : cpy.items)
        {
            n += it.status != ItemKept ? 1 : 0;
        }
        pushSetUndo(va("Copy Pose: %d keys", n));
        Cvar_SetQuick(&vr_agrunt_poses, poses.cStr());
        Cvar_SetQuick(&vr_agrunt_ik_stretch, stretch.cStr());
        if (cpy.jobGrip)
        {
            // (riggrip: the From humanoid's off-hand grip pick for the weapon on screen, to each To humanoid's)
            const GripSpots g = gripSpots();
            for (const CopyCell& c : cpy.cells)
            {
                if (g.slot >= 0 && cpy.fromKind == st.subjKind && c.kind != cpy.fromKind)
                {
                    agoffgrip::setPick(c.kind, g.slot, g.pick);
                }
            }
        }
    }
    say(keep ? "Copy Pose applied (Ctrl+Z undoes it)" : "Copy Pose discarded: nothing changed");
    Con_Printf("rigcopy: %s\n", keep ? "applied" : "discarded");
}

void copyJobDone()
{
    copySumUp();
    cpy.state      = 2;
    cpy.shownFirst = 0;
    cpy.shownKey   = cpy.items.empty() ? 0 : agpose::poseOf(cpy.items[0].src) * 10 + agpose::phaseOf(cpy.items[0].src);
    for (const CopyCell& c : cpy.cells)
    {
        Con_Printf("rigcopy cell: %s %s: %d keys, %d kept, %d by numbers, weapon %.2f deg, hand %.2f units%s\n",
                   agpose::kindTitle(c.kind),
                   agpose::classTitle(c.klass),
                   c.keys,
                   c.kept,
                   c.numbers,
                   static_cast<double>(c.angle),
                   static_cast<double>(c.reach),
                   c.measured ? "" : " (not measured)");
    }
    Con_Printf("rigcopy done: %s\n", cpy.report);
    if (cpy.applyWhenDone)
    {
        copyJobApply(true);
    }
    else
    {
        copyStandInsFor(0, false); // (the preview: the source and the targets side by side, in the key copied)
        qolStandInHold(cpy.shownKey / 10, cpy.shownKey % 10);
        say(cpy.report);
    }
}

// The batch's keys, its stand-ins asked for.
void copyBatchBegin()
{
    cpy.keys.clear();
    for (const CopyItem& it : cpy.items)
    {
        if (!it.eye || it.final || copyStandInOf(it.cell) < 0)
        {
            continue;
        }
        const int k    = agpose::poseOf(it.src) * 10 + agpose::phaseOf(it.src);
        bool      have = false;
        for (const int o : cpy.keys)
        {
            have = have || o == k;
        }
        if (!have)
        {
            cpy.keys.pushBack(k);
        }
    }
    copyStandInsFor(cpy.batch * copyCellsShown, true);
    cpy.step = 0;
    cpy.wait = 0;
    cpy.keyI = 0;
}

// A source key's every part asked laid on its target at once (the numbers; between humanoids `fit`ted, the start of
// a copy by eye).
void copyLayNumbers(CopyItem& it, bool fit)
{
    agpose::Key src = agpose::value(it.src);
    if (cpy.mirror)
    {
        src = agpose::mirrored(src);
    }
    if (fit)
    {
        src = agpose::fitted(src, it.src, agpose::kindOf(it.src), agpose::kindOf(it.dst));
    }
    agpose::set(it.dst, copyMerged(agpose::value(it.dst), src, cpy.jobParts, agpose::phaseOf(it.dst) >= agpose::numPhases));
}

// A copy begun: From (kind, klass, pose, phase) to the cells ticked. False: nothing to copy (said why).
bool copyJobStart(bool applyWhenDone, bool measureAll)
{
    if (cpy.state == 2)
    {
        copyJobApply(false); // (a preview still up: put back first)
    }
    if (cpy.state != 0 || qolBusy())
    {
        say("Copy Pose: a scan, Auto-Fix or another copy is running");
        return false;
    }
    cpy.items.clear();
    cpy.cells.clear();
    cpy.eyeCells.clear();
    cpy.fromKind      = cpy.kind;
    cpy.fromClass     = cpy.klass;
    cpy.jobParts      = cpy.parts;
    cpy.applyWhenDone = applyWhenDone;
    cpy.measureAll    = measureAll;
    cpy.jobGrip       = (cpy.what == WhatClass) && cpy.grip;
    za::Vector<int> src;
    copySourceKeys(cpy.kind, cpy.klass, cpy.pose, cpy.phase, cpy.what, cpy.parts, src);
    const int nk = copyKindCount();
    for (int k = 0; k < nk; k++)
    {
        for (const int c : agpose::classOrder)
        {
            int c1 = 0, c2 = 0;
            if (!cpy.to[k][c] || !weaponsForClass(k, c, c1, c2))
            {
                continue;
            }
            const int cell = static_cast<int>(cpy.cells.size());
            bool      any = false, eye = false;
            for (const int s : src)
            {
                const int dst = copyTargetOf(s, k, c, cpy.what, cpy.mirror);
                bool      dup = dst < 0;
                for (const CopyItem& o : cpy.items)
                {
                    dup = dup || o.dst == dst;
                }
                if (dup)
                {
                    continue;
                }
                CopyItem it;
                it.src     = s;
                it.dst     = dst;
                it.cell    = cell;
                it.tuned   = agpose::tuned(dst);
                it.shipped = !it.tuned && agpose::shippedOwn(dst);
                it.eye     = copyByEye(s, dst, cpy.parts, cpy.how, measureAll);
                it.correct = it.eye && cpy.how == HowEye;
                if (it.tuned && !cpy.replace)
                {
                    it.status = ItemKept;
                    it.eye    = false;
                }
                any = true;
                eye = eye || it.eye;
                cpy.items.pushBack(it);
            }
            if (any)
            {
                cpy.cells.pushBack(CopyCell{k, c});
                if (eye)
                {
                    cpy.eyeCells.pushBack(cell);
                }
            }
        }
    }
    if (cpy.items.empty())
    {
        say("Copy Pose: nothing to copy (tick the cells to copy to; a class without this pose takes none)");
        return false;
    }
    cpy.before        = za::String{copyPosesText()};
    cpy.beforeStretch = za::String{copyStretchText()};
    cpy.state         = 1;
    // (the IK stretch with a whole class; a strike's in-between keys the source has none of, with its times)
    for (const CopyCell& c : cpy.cells)
    {
        if (cpy.what == WhatClass && (cpy.parts & PartStretch))
        {
            agpose::setStretch(c.kind, c.klass, agpose::stretch(cpy.fromKind, cpy.fromClass));
        }
    }
    for (const CopyItem& it : cpy.items)
    {
        if (!(cpy.parts & PartTimes) || cpy.what == WhatKey || it.status == ItemKept || agpose::phaseOf(it.src) != 0 ||
            !agpose::isStrike(agpose::poseOf(it.src)))
        {
            continue;
        }
        for (int ph = agpose::numPhases; ph < agpose::maxStrikeKeys; ph++)
        {
            const int d = it.dst + ph, s = it.src + ph;
            if (agpose::hasKey(d) && !agpose::hasKey(s) && (cpy.replace || !agpose::tuned(d)))
            {
                (void)agpose::removeKey(d);
            }
        }
    }
    for (CopyItem& it : cpy.items)
    {
        if (it.status == ItemKept)
        {
            continue;
        }
        const bool across = agpose::kindOf(it.src) != agpose::kindOf(it.dst);
        const bool pickup = agpose::poseOf(it.src) == agpose::Pickup || agpose::poseOf(it.src) == agpose::Dazzle;
        copyLayNumbers(it, across && !pickup && cpy.how != HowNumbers);
        if (!it.eye)
        {
            // (by eye asked, another pose or phase than its source's: never held side by side)
            const bool asked = across && cpy.how == HowEye && !pickup && (cpy.jobParts & (PartRight | PartLeft));
            it.status        = asked ? ItemNumbers : ItemCopied;
            it.final         = true;
        }
    }
    cpy.batch = 0;
    if (cpy.eyeCells.empty())
    {
        copyJobDone();
        return true;
    }
    copyBatchBegin();
    say(va("Copy Pose: fitting %d poses by eye...", static_cast<int>(cpy.eyeCells.size())));
    return true;
}

void copyJobCancel()
{
    if (cpy.state == 1)
    {
        cpy.state = 2;
        copyJobApply(false);
    }
}

[[nodiscard]] float copyJobProgress()
{
    const float batches = static_cast<float>((cpy.eyeCells.size() + copyCellsShown - 1) / copyCellsShown);
    const float inBatch = cpy.keys.empty() ? 0.f : static_cast<float>(cpy.keyI) / static_cast<float>(cpy.keys.size());
    return batches > 0.f ? za::clamp((static_cast<float>(cpy.batch) + inBatch) / batches, 0.f, 1.f) : 1.f;
}

// The items of the key held that are not done yet, by the stand-ins standing: `fn(item, stand-in)`.
template <typename F>
void copyEachHeld(F&& fn)
{
    const int k = cpy.keys[static_cast<za::SizeT>(cpy.keyI)];
    for (CopyItem& it : cpy.items)
    {
        const int si = it.eye && !it.final ? copyStandInOf(it.cell) : -1;
        if (si >= 0 && agpose::poseOf(it.src) * 10 + agpose::phaseOf(it.src) == k)
        {
            fn(it, si);
        }
    }
}

void copyJobTick()
{
    if (cpy.state != 1)
    {
        return;
    }
    if (qolBusy() || !st.open)
    {
        copyJobCancel(); // (a scan took the row: the copy put back)
        return;
    }
    const posestudio::Note* S = qolStandInNote(0);
    if (cpy.step == 0)
    {
        // (the batch's stand-ins: every one that could be spawned standing, told its kind and class)
        bool up = S != nullptr;
        for (int i = 1; i < standInMost && up; i++)
        {
            up = !qolStandInSpawned(i) || qolStandInNote(i);
        }
        if (!up && ++cpy.wait < copyStandMost)
        {
            return;
        }
        cpy.step = cpy.keys.empty() ? 3 : 1;
        if (!S)
        {
            // (the source never stood: the batch's keys stay their numbers, fitted, as laid on)
            for (CopyItem& it : cpy.items)
            {
                if (it.eye && !it.final && copyStandInOf(it.cell) >= 0)
                {
                    it.final  = true;
                    it.status = it.correct ? ItemNumbers : ItemCopied;
                }
            }
            cpy.step = 3;
        }
    }
    if (cpy.step == 1)
    {
        const int k = cpy.keys[static_cast<za::SizeT>(cpy.keyI)];
        qolStandInHold(k / 10, k % 10);
        cpy.step = 2;
        cpy.wait = 0;
        return;
    }
    if (cpy.step == 2)
    {
        if (++cpy.wait < copySettleFrames)
        {
            return;
        }
        S           = qolStandInNote(0);
        bool easing = S && S->placed.grip2Easing, missing = !S;
        copyEachHeld([&](CopyItem&, int si)
        {
            const posestudio::Note* D = qolStandInNote(si);
            missing                   = missing || !D;
            easing                    = easing || (D && D->placed.grip2Easing);
        });
        if ((easing || missing) && cpy.wait < copySettleMost)
        {
            return;
        }
        bool again = false;
        copyEachHeld([&](CopyItem& it, int si)
        {
            const posestudio::Note* D = qolStandInNote(si);
            if (!S || !D)
            {
                it.final  = true; // (never stood: its numbers, fitted, as laid on)
                it.status = it.correct ? ItemNumbers : ItemCopied;
                return;
            }
            const agpose::Key key = agpose::value(it.dst);
            const CopyEye     r   = copyEyeMeasure(*S, *D, key, cpy.jobParts);
            it.angle              = r.angle;
            it.reach              = r.reach;
            it.measured           = true;
            if (it.correct && it.settled && !it.unsettled && r.reach > it.reachBefore + 0.5f)
            {
                // (the goal moved onto the drawn hand drew it elsewhere, the limits' move only near: as it was before)
                it.unsettled = true;
                agpose::set(it.dst, it.keyBefore);
                again = true;
                return;
            }
            if (!it.correct || it.settled)
            {
                it.final  = true;
                it.status = ItemCopied;
                return;
            }
            if (it.rounds == 0 || r.err < it.bestErr)
            {
                it.bestErr = r.err;
                it.bestKey = key;
            }
            if (r.err > copyNearUnits && it.rounds < copyRoundsMost)
            {
                it.rounds++;
                agpose::set(it.dst, r.key);
                again = true;
                return;
            }
            // (corrected as far as it goes: the best key seen kept; a hand its body holds off its goal: the goal
            // moved to where the hand is drawn; measured once more as kept)
            if (!it.restored && r.err > it.bestErr * 1.05f + copyNearUnits)
            {
                it.rounds = copyRoundsMost;
                it.restored = true; // (once: a pose that never stands still, the run's bob, measures a little off each time)
                agpose::set(it.dst, it.bestKey);
                again = true;
                return;
            }
            if (r.limited)
            {
                it.settled     = true;
                it.keyBefore   = key;
                it.reachBefore = r.reach;
                agpose::set(it.dst, r.settled);
                again = true;
                return;
            }
            it.final  = true;
            it.status = ItemCopied;
        });
        cpy.wait = 0;
        if (again)
        {
            return; // (settled and measured again)
        }
        cpy.keyI++;
        cpy.step = cpy.keyI < static_cast<int>(cpy.keys.size()) ? 1 : 3;
        return;
    }
    // (the batch done: the next one's stand-ins, or all done)
    cpy.batch++;
    if (static_cast<za::SizeT>(cpy.batch * copyCellsShown) < cpy.eyeCells.size())
    {
        copyBatchBegin();
        return;
    }
    copyJobDone();
}

// ---- The choices ----

void copyFromScreen()
{
    cpy.kind  = za::clamp(st.pdKind, 0, agpose::numKinds - 1);
    cpy.klass = agpose::isHeldClass(st.pdClass) ? st.pdClass : agpose::heldClass(st.pdClass);
    cpy.pose  = st.pdPose;
    cpy.phase = agpose::isStrike(st.pdPose) ? st.pdPhase : 0;
}

void copyClearTo()
{
    for (auto& row : cpy.to)
    {
        for (bool& b : row)
        {
            b = false;
        }
    }
}

void copyPickOneHanded()
{
    for (const int c : agpose::classOrder)
    {
        cpy.to[cpy.kind][c] = cpy.to[cpy.kind][c] || (agpose::isOneHanded(c) && c != cpy.klass);
    }
}

void copyPickEveryKind()
{
    for (int k = 0; k < agpose::numKinds; k++)
    {
        cpy.to[k][cpy.klass] = cpy.to[k][cpy.klass] || k != cpy.kind;
    }
}

[[nodiscard]] bool copyMirrorable(int klass)
{
    return klass == agpose::Fists || klass == agpose::TwoGuns || klass == agpose::TwoMelee;
}

// ---- Ctrl+C / Ctrl+V: the key on screen ----

[[nodiscard]] int copyScreenCode()
{
    return agpose::code(st.pdKind, st.pdClass, st.pdPose, agpose::isStrike(st.pdPose) ? st.pdPhase : 0);
}

void copyClipCopy()
{
    cpy.clipCode = copyScreenCode();
    cpy.clipKey  = agpose::value(cpy.clipCode);
    cpy.haveClip = true;
    say(va("copied: %s, %s, %s (Ctrl+V pastes it on the key on screen)",
           agpose::kindTitle(st.pdKind),
           agpose::classTitle(st.pdClass),
           agpose::poseTitle(st.pdKind, st.pdClass, st.pdPose)));
}

// The copied key on the key on screen: the same humanoid its numbers as copied; another humanoid's the same pose
// by eye (the source as it is now), else its numbers fitted. One undo step.
bool copyClipPaste()
{
    if (!cpy.haveClip)
    {
        say("nothing copied (Ctrl+C copies the key on screen)");
        return false;
    }
    const int dst = copyScreenCode();
    if (agpose::kindOf(dst) == agpose::kindOf(cpy.clipCode))
    {
        pushPoseUndo(dst);
        agpose::set(dst, copyMerged(agpose::value(dst), cpy.clipKey, PartRight | PartLeft | PartTorso, false));
        say("pasted (Ctrl+Z undoes it)");
        Con_Printf("rigcopy: pasted %d on %d\n", cpy.clipCode, dst);
        return true;
    }
    const CopyChoice keep = cpy.ch();
    cpy.follow            = false;
    cpy.kind              = agpose::kindOf(cpy.clipCode);
    cpy.klass             = agpose::classOf(cpy.clipCode);
    cpy.pose              = agpose::poseOf(cpy.clipCode);
    cpy.phase             = agpose::phaseOf(cpy.clipCode);
    cpy.what              = WhatKey;
    cpy.parts             = PartRight | PartLeft | PartTorso;
    cpy.mirror            = false;
    cpy.replace           = true;
    cpy.grip              = false;
    cpy.how               = HowEye;
    copyClearTo();
    bool ok = false;
    if (agpose::poseOf(dst) == cpy.pose && agpose::phaseOf(dst) == cpy.phase)
    {
        cpy.to[st.pdKind][st.pdClass] = true;
        ok                            = copyJobStart(true, false);
    }
    else
    {
        // (another pose of another humanoid: never side by side in one key: its numbers, fitted)
        pushPoseUndo(dst);
        agpose::set(dst,
                    copyMerged(agpose::value(dst),
                               agpose::fitted(cpy.clipKey, cpy.clipCode, cpy.kind, agpose::kindOf(dst)),
                               cpy.parts,
                               false));
        say("pasted by its numbers (another pose of another humanoid)");
        ok = true;
    }
    cpy.choose(keep); // (the window's own choices as they were: the copy under way has its own)
    return ok;
}

// ---- `vr_rigstudio_copy measure`: by eye against the old fit, every kind to every other ----

void copyMeasureNext()
{
    const int nk      = copyKindCount();
    const int classes = static_cast<int>(cpy.measureClasses.size());
    while (cpy.measure >= 0 && cpy.measure < nk * classes * 2)
    {
        const int how = cpy.measure % 2, klass = cpy.measureClasses[static_cast<za::SizeT>((cpy.measure / 2) % classes)];
        const int kind = cpy.measure / 2 / classes;
        cpy.follow     = false;
        cpy.kind       = kind;
        cpy.klass      = klass;
        cpy.pose       = agpose::Carry;
        cpy.phase      = 0;
        cpy.what       = WhatClass;
        cpy.parts      = PartRight | PartLeft | PartTorso | PartTimes;
        cpy.mirror     = false;
        cpy.replace    = true;
        cpy.how        = how == 0 ? HowEye : HowFitted;
        copyClearTo();
        copyPickEveryKind();
        int c1 = 0, c2 = 0;
        if (weaponsForClass(kind, klass, c1, c2) && copyJobStart(false, true))
        {
            return;
        }
        cpy.measure++;
    }
    for (int how = 0; how < 2 && cpy.measure >= 0; how++)
    {
        CopyStats all;
        for (const int c : cpy.measureClasses)
        {
            const CopyStats& s = cpy.stats[how][c];
            Con_Printf("rigcopy measure: %s, %s: %d keys, weapon angle mean %.2f most %.2f deg, hand mean %.2f most %.2f units\n",
                       how == 0 ? "by eye" : "old fit",
                       agpose::classTitle(c),
                       s.n,
                       static_cast<double>(s.n ? s.angleSum / static_cast<float>(s.n) : 0.f),
                       static_cast<double>(s.angleMost),
                       static_cast<double>(s.n ? s.reachSum / static_cast<float>(s.n) : 0.f),
                       static_cast<double>(s.reachMost));
            all.n += s.n;
            all.angleSum += s.angleSum;
            all.reachSum += s.reachSum;
            all.angleMost = za::max(all.angleMost, s.angleMost);
            all.reachMost = za::max(all.reachMost, s.reachMost);
        }
        Con_Printf("rigcopy measure: %s, all: %d keys, weapon angle mean %.2f most %.2f deg, hand mean %.2f most %.2f units\n",
                   how == 0 ? "by eye" : "old fit",
                   all.n,
                   static_cast<double>(all.n ? all.angleSum / static_cast<float>(all.n) : 0.f),
                   static_cast<double>(all.angleMost),
                   static_cast<double>(all.n ? all.reachSum / static_cast<float>(all.n) : 0.f),
                   static_cast<double>(all.reachMost));
    }
    cpy.measure = -1;
    cpy.follow  = true;
    Con_Printf("rigcopy measure: done\n");
}

void copyMeasureTick()
{
    if (cpy.measure < 0 || cpy.state == 1)
    {
        return;
    }
    if (cpy.state == 2)
    {
        CopyStats& s = cpy.stats[cpy.measure % 2][cpy.klass];
        for (const CopyItem& it : cpy.items)
        {
            if (it.measured)
            {
                s.n++;
                s.angleSum += it.angle;
                s.reachSum += it.reach;
                s.angleMost = za::max(s.angleMost, it.angle);
                s.reachMost = za::max(s.reachMost, it.reach);
            }
        }
        // (each copy's own line: a long measure stopped half way still tells what it held)
        CopyStats job;
        for (const CopyItem& it : cpy.items)
        {
            if (it.measured)
            {
                job.n++;
                job.angleSum += it.angle;
                job.reachSum += it.reach;
                job.angleMost = za::max(job.angleMost, it.angle);
                job.reachMost = za::max(job.reachMost, it.reach);
            }
        }
        Con_Printf("rigcopy measure job: %s, from %s, %s: %d keys, weapon angle mean %.2f most %.2f deg, hand mean %.2f most %.2f units\n",
                   cpy.measure % 2 == 0 ? "by eye" : "old fit",
                   agpose::kindTitle(cpy.fromKind),
                   agpose::classTitle(cpy.fromClass),
                   job.n,
                   static_cast<double>(job.n ? job.angleSum / static_cast<float>(job.n) : 0.f),
                   static_cast<double>(job.angleMost),
                   static_cast<double>(job.n ? job.reachSum / static_cast<float>(job.n) : 0.f),
                   static_cast<double>(job.reachMost));
        copyJobApply(false);
        cpy.measure++;
    }
    copyMeasureNext();
}

// ---- The window ----

void copyWindowBody()
{
    const bool busy = cpy.state == 1;
    if (ImGui::Checkbox("From what is on screen", &cpy.follow) && cpy.follow)
    {
        copyFromScreen();
    }
    helpMarker(
        "Copies an armed humanoid's pose to other weapon classes and other humanoids. From: the pose copied (what the "
        "Pose Studio Data window shows, or pick it here). To: tick the humanoid and class cells that get it. On the "
        "same humanoid the numbers are copied as they are. Between humanoids the copy is fitted by eye: both stand "
        "beside the subject, and the target's key is set so its weapon points as the source's and its hand sits at "
        "the same place from its own shoulders, by its own shoulder width and arm length; a first draft to adjust. "
        "Pickup and the Dazzle Shield are always copied as numbers. Preview shows the result on the targets standing "
        "side by side; Apply keeps it (one undo step), Discard puts everything back. A key you changed in your config "
        "and that has not shipped yet (an amber cell) is kept unless Replace the keys I tuned is ticked; a shipped "
        "pose (a dot in the cell) is replaced. With the Pose Keys tool, Ctrl+C "
        "copies the key on screen and Ctrl+V pastes it on the key on screen.");
    ImGui::BeginDisabled(cpy.follow || busy);
    const int nk = copyKindCount();
    ImGui::SetNextItemWidth(130.f);
    if (ImGui::BeginCombo("##fromkind", agpose::kindTitle(cpy.kind)))
    {
        for (int k = 0; k < nk; k++)
        {
            if (ImGui::Selectable(agpose::kindTitle(k), k == cpy.kind))
            {
                cpy.kind = k;
            }
        }
        ImGui::EndCombo();
    }
    ImGui::SameLine();
    ImGui::SetNextItemWidth(130.f);
    if (ImGui::BeginCombo("##fromclass", agpose::classTitle(cpy.klass)))
    {
        for (const int c : agpose::classOrder)
        {
            if (cpy.info[cpy.kind][c].holds && ImGui::Selectable(agpose::classTitle(c), c == cpy.klass))
            {
                cpy.klass = c;
            }
        }
        ImGui::EndCombo();
    }
    ImGui::SameLine();
    ImGui::SetNextItemWidth(130.f);
    if (!copyClassHasPose(cpy.klass, cpy.pose))
    {
        cpy.pose  = agpose::Carry;
        cpy.phase = 0;
    }
    if (ImGui::BeginCombo("##frompose", agpose::poseTitle(cpy.kind, cpy.klass, cpy.pose)))
    {
        int       poses[agpose::NumPoses];
        const int n = agpose::posesOf(cpy.klass, poses, agpose::NumPoses);
        for (int i = 0; i < n; i++)
        {
            if (ImGui::Selectable(agpose::poseTitle(cpy.kind, cpy.klass, poses[i]), poses[i] == cpy.pose))
            {
                cpy.pose  = poses[i];
                cpy.phase = 0;
            }
        }
        ImGui::EndCombo();
    }
    if (cpy.what == WhatKey && agpose::isStrike(cpy.pose))
    {
        ImGui::SameLine();
        ImGui::SetNextItemWidth(100.f);
        if (ImGui::BeginCombo("##fromphase", agpose::phaseName(cpy.pose, cpy.phase)))
        {
            for (int ph = 0; ph < agpose::maxStrikeKeys; ph++)
            {
                if (agpose::hasKey(agpose::code(cpy.kind, cpy.klass, cpy.pose, ph)) &&
                    ImGui::Selectable(va("%s##%d", agpose::phaseName(cpy.pose, ph), ph), ph == cpy.phase))
                {
                    cpy.phase = ph;
                }
            }
            ImGui::EndCombo();
        }
    }
    ImGui::EndDisabled();
    ImGui::BeginDisabled(busy);
    ImGui::RadioButton("This pose", &cpy.what, WhatPose);
    ImGui::SameLine();
    ImGui::RadioButton("This key only", &cpy.what, WhatKey);
    ImGui::SameLine();
    ImGui::RadioButton("Every pose of the class", &cpy.what, WhatClass);
    ImGui::CheckboxFlags("Right arm", &cpy.parts, PartRight);
    ImGui::SameLine();
    ImGui::CheckboxFlags("Left arm, off hand", &cpy.parts, PartLeft);
    ImGui::SameLine();
    ImGui::CheckboxFlags("Torso", &cpy.parts, PartTorso);
    ImGui::SameLine();
    ImGui::CheckboxFlags("Strike times", &cpy.parts, PartTimes);
    if (cpy.what == WhatClass)
    {
        ImGui::SameLine();
        ImGui::CheckboxFlags("IK stretch", &cpy.parts, PartStretch);
        ImGui::SameLine();
        ImGui::Checkbox("Off-hand grip", &cpy.grip);
        ImGui::SetItemTooltip("The From humanoid's Off-Hand Grip pick for the weapon it holds, to the other To humanoids");
    }
    if (copyMirrorable(cpy.klass))
    {
        ImGui::Checkbox("Mirrored (left and right swapped)", &cpy.mirror);
    }
    else
    {
        cpy.mirror = false;
    }
    ImGui::SeparatorText("To");
    if (ImGui::SmallButton("All one-handed melee"))
    {
        copyPickOneHanded();
    }
    ImGui::SetItemTooltip("Sword, Axe and Hammer of the From humanoid");
    ImGui::SameLine();
    if (ImGui::SmallButton("This class on every humanoid"))
    {
        copyPickEveryKind();
    }
    ImGui::SameLine();
    if (ImGui::SmallButton("Clear"))
    {
        copyClearTo();
    }
    if (ImGui::BeginTable("##to",
                          1 + agpose::numClassOrder,
                          ImGuiTableFlags_SizingFixedFit | ImGuiTableFlags_BordersInnerH |
                              ImGuiTableFlags_HighlightHoveredColumn))
    {
        ImGui::TableSetupColumn("##kind", ImGuiTableColumnFlags_NoHide);
        for (const int c : agpose::classOrder)
        {
            ImGui::TableSetupColumn(agpose::classTitle(c),
                                    ImGuiTableColumnFlags_AngledHeader | ImGuiTableColumnFlags_WidthFixed);
        }
        ImGui::TableAngledHeadersRow();
        for (int k = 0; k < nk; k++)
        {
            ImGui::TableNextRow();
            ImGui::TableSetColumnIndex(0);
            ImGui::TextUnformatted(agpose::kindTitle(k));
            int col = 0;
            for (const int c : agpose::classOrder)
            {
                ImGui::TableSetColumnIndex(++col);
                const CopyCellInfo& ci   = cpy.info[k][c];
                const bool          from = k == cpy.kind && c == cpy.klass;
                if (!ci.holds || ci.keys == 0)
                {
                    cpy.to[k][c] = false;
                    ImGui::TextDisabled(from ? "from" : !ci.holds ? " " : "-");
                    if (ci.holds && !from)
                    {
                        ImGui::SetItemTooltip("%s has no such pose", agpose::classTitle(c));
                    }
                    continue;
                }
                ImGui::PushID(k * 100 + c);
                if (ci.tuned > 0)
                {
                    ImGui::PushStyleColor(ImGuiCol_FrameBg, ImVec4{0.55f, 0.38f, 0.08f, 1.f});
                }
                ImGui::Checkbox("##c", &cpy.to[k][c]);
                if (ci.tuned > 0)
                {
                    ImGui::PopStyleColor();
                }
                else if (ci.shipped > 0)
                {
                    // (the quiet mark: a small dot in the box's corner)
                    const ImVec2 at = ImGui::GetItemRectMax();
                    ImGui::GetWindowDrawList()->AddCircleFilled(ImVec2{at.x - 3.f, at.y - 3.f},
                                                                2.f,
                                                                ImGui::GetColorU32(ImGuiCol_TextDisabled));
                }
                ImGui::SetItemTooltip("%s, %s: %d keys%s%s",
                                      agpose::kindTitle(k),
                                      agpose::classTitle(c),
                                      ci.keys,
                                      ci.tuned > 0
                                          ? va(", %d you tuned in your config (kept unless Replace is ticked)", ci.tuned)
                                          : "",
                                      ci.shipped > 0 ? va(", %d with a shipped pose of their own (replaced; Undo brings "
                                                          "them back)",
                                                          ci.shipped)
                                                     : "");
                ImGui::PopID();
            }
        }
        ImGui::EndTable();
    }
    const CopyCount count  = copyCount();
    const int       ticked = count.ticked;
    ImGui::TextDisabled("Amber: tuned in your config, kept. Dot: a shipped pose of its own, replaced.");
    ImGui::Checkbox(va("Replace the keys I tuned (%d of %d)###replace", count.tuned, count.keys), &cpy.replace);
    ImGui::SetItemTooltip(
        "Off: a key you changed in your config (not shipped yet) is kept as it is. Shipped poses are "
        "replaced either way; one Undo step brings everything back.");
    ImGui::TextUnformatted("Between humanoids:");
    ImGui::SameLine();
    ImGui::RadioButton("Fitted by eye", &cpy.how, HowEye);
    ImGui::SameLine();
    ImGui::RadioButton("Same numbers", &cpy.how, HowNumbers);
    ImGui::EndDisabled();
    ImGui::Separator();
    if (busy)
    {
        ImGui::ProgressBar(copyJobProgress(), ImVec2{200.f, 0.f});
        ImGui::SameLine();
        if (ImGui::Button("Stop"))
        {
            copyJobCancel();
        }
    }
    else
    {
        ImGui::BeginDisabled(ticked == 0);
        if (ImGui::Button(cpy.state == 2 ? "Preview Again" : "Preview"))
        {
            (void)copyJobStart(false, false);
        }
        ImGui::SameLine();
        if (ImGui::Button("Apply"))
        {
            if (cpy.state == 2)
            {
                copyJobApply(true);
            }
            else
            {
                (void)copyJobStart(true, false);
            }
        }
        ImGui::EndDisabled();
        if (cpy.state == 2)
        {
            ImGui::SameLine();
            if (ImGui::Button("Discard"))
            {
                copyJobApply(false);
            }
        }
        ImGui::SameLine();
        if (ticked == 0)
        {
            ImGui::TextDisabled("Tick where to copy to.");
        }
        else if (count.keeps > 0)
        {
            ImGui::Text("Changes %d %s, keeps %d you tuned", count.changes, count.changes == 1 ? "key" : "keys", count.keeps);
        }
        else
        {
            ImGui::Text("Changes %d %s", count.changes, count.changes == 1 ? "key" : "keys");
        }
    }
    if (cpy.state == 2)
    {
        ImGui::TextWrapped("Preview: %s. Apply keeps it, Discard puts everything back.", cpy.report);
        // (the key the targets are held in; more targets than stand beside the subject: the next ones)
        int shown[agpose::NumPoses * agpose::maxStrikeKeys];
        int n = 0, at = 0;
        for (const CopyItem& it : cpy.items)
        {
            const int k    = agpose::poseOf(it.src) * 10 + agpose::phaseOf(it.src);
            bool      have = false;
            for (int i = 0; i < n; i++)
            {
                have = have || shown[i] == k;
            }
            if (!have && n < agpose::NumPoses * agpose::maxStrikeKeys)
            {
                at         = k == cpy.shownKey ? n : at;
                shown[n++] = k;
            }
        }
        if (n > 1)
        {
            if (ImGui::ArrowButton("##keyl", ImGuiDir_Left))
            {
                at = (at + n - 1) % n;
            }
            ImGui::SameLine();
            if (ImGui::ArrowButton("##keyr", ImGuiDir_Right))
            {
                at = (at + 1) % n;
            }
            ImGui::SameLine();
            cpy.shownKey = shown[at];
            ImGui::Text("Shown: %s%s%s",
                        agpose::poseName(cpy.fromClass, cpy.shownKey / 10),
                        agpose::isStrike(cpy.shownKey / 10) ? ", " : "",
                        agpose::isStrike(cpy.shownKey / 10) ? agpose::phaseName(cpy.shownKey / 10, cpy.shownKey % 10) : "");
        }
        const int cells = static_cast<int>(cpy.cells.size());
        if (cells > copyCellsShown)
        {
            if (ImGui::SmallButton("Next humanoids"))
            {
                cpy.shownFirst = cpy.shownFirst + copyCellsShown < cells ? cpy.shownFirst + copyCellsShown : 0;
            }
            ImGui::SameLine();
            ImGui::Text("%d-%d of %d standing", cpy.shownFirst + 1, za::min(cpy.shownFirst + copyCellsShown, cells), cells);
        }
        copyStandInsFor(cpy.shownFirst, false);
        qolStandInHold(cpy.shownKey / 10, cpy.shownKey % 10);
        if (ImGui::BeginTable("##result", 4, ImGuiTableFlags_SizingFixedFit | ImGuiTableFlags_RowBg))
        {
            ImGui::TableSetupColumn("To");
            ImGui::TableSetupColumn("Keys");
            ImGui::TableSetupColumn("Kept");
            ImGui::TableSetupColumn("As drawn, off the source");
            ImGui::TableHeadersRow();
            for (const CopyCell& c : cpy.cells)
            {
                ImGui::TableNextRow();
                ImGui::TableSetColumnIndex(0);
                ImGui::Text("%s, %s", agpose::kindTitle(c.kind), agpose::classTitle(c.klass));
                ImGui::TableSetColumnIndex(1);
                ImGui::Text("%d", c.keys);
                ImGui::TableSetColumnIndex(2);
                ImGui::Text("%d", c.kept);
                ImGui::TableSetColumnIndex(3);
                if (c.measured)
                {
                    ImGui::Text("weapon %.1f deg, hand %.1f units%s",
                                static_cast<double>(c.angle),
                                static_cast<double>(c.reach),
                                c.numbers ? " (some by numbers)" : "");
                }
                else
                {
                    ImGui::TextUnformatted(c.kind == cpy.fromKind ? "the same numbers" : "numbers (not held)");
                }
            }
            ImGui::EndTable();
        }
    }
}

// ---- vr_rigstudio_test_copy ----

void copyCheck(const char* what, bool ok, const char* text)
{
    Con_Printf("rigstudio_copy: %s: %s: %s\n", what, text, ok ? "PASS" : "FAIL");
    cpy.t.c.check(ok);
}

void copyTestEnd()
{
    CopyTest& t = cpy.t;
    if (cpy.state == 1)
    {
        copyJobCancel();
    }
    if (cpy.state == 2)
    {
        copyJobApply(false);
    }
    Cvar_SetQuick(&vr_agrunt_poses, t.poses0.cStr());
    Cvar_SetQuick(&vr_agrunt_ik_stretch, t.stretch0.cStr());
    cpy.follow = true;
    copyClearTo();
    t.phase = -1;
    t.c.verdict("rigstudio_copy");
}

// The window's choices for a test's copy: From (kind, klass, pose), one target ticked.
void copyTestSetup(int kind, int klass, int pose, int what, unsigned parts, bool replace)
{
    cpy.follow  = false;
    cpy.kind    = kind;
    cpy.klass   = klass;
    cpy.pose    = pose;
    cpy.phase   = 0;
    cpy.what    = what;
    cpy.parts   = parts;
    cpy.mirror  = false;
    cpy.replace = replace;
    cpy.how     = HowEye;
    copyClearTo();
}

void copyTestTick()
{
    CopyTest& t = cpy.t;
    if (t.phase < 0)
    {
        return;
    }
    if (++t.wait > 6000)
    {
        copyCheck("the test's step", false, va("step %d never ended", t.phase));
        copyTestEnd();
        return;
    }
    using namespace agpose;
    constexpr unsigned arms = PartRight | PartLeft | PartTorso | PartTimes;
    const int          axe = code(0, Axe, Aim, 0), sword = code(0, Sword, Aim, 0), two = code(0, Melee2, Aim, 0);
    const auto         moved = [](int c, const glm::vec3& by, const glm::vec3& torso)
    {
        Key k = value(c);
        k.v[RPos] += by;
        k.v[Torso] += torso;
        set(c, k);
    };
    switch (t.phase)
    {
        case 0:
        {
            if (!st.open || st.subjKind < 0)
            {
                return;
            }
            t.poses0   = za::String{copyPosesText()};
            t.stretch0 = za::String{copyStretchText()};
            t.base     = qolStandInCount();
            // 1. his first example: the Ready pose from the axe to the sword, the same humanoid
            const Key twoWas = value(two), swordWas = value(sword);
            moved(axe, glm::vec3{1.f, 2.f, 3.f}, glm::vec3{0.f});
            const int undoWas = static_cast<int>(st.undo.size());
            copyTestSetup(0, Axe, Aim, WhatPose, arms, true);
            cpy.to[0][Sword] = true;
            const bool ran   = copyJobStart(true, false);
            copyCheck("Ready from Axe to Sword",
                      ran && cpy.state == 0 && copySameKey(value(sword), value(axe)) && !copySameKey(value(sword), swordWas),
                      va("the Sword's Ready is the Axe's (right hand %.2f %.2f %.2f)",
                         static_cast<double>(value(sword).v[RPos].x),
                         static_cast<double>(value(sword).v[RPos].y),
                         static_cast<double>(value(sword).v[RPos].z)));
            copyCheck("Two-Handed Melee untouched", copySameKey(value(two), twoWas, 0.0001f), "its Ready as it was");
            copyCheck("one undo step",
                      static_cast<int>(st.undo.size()) == undoWas + 1,
                      va("%d more", static_cast<int>(st.undo.size()) - undoWas));
            undo();
            copyCheck("undone", copySameKey(value(sword), swordWas, 0.0001f), "the Sword's Ready back");
            // 2. his second: one Ready pose to every one-handed melee class of the humanoid
            copyTestSetup(0, Axe, Aim, WhatPose, arms, true);
            copyPickOneHanded();
            (void)copyJobStart(true, false);
            copyCheck("Ready to all one-handed melee",
                      copySameKey(value(sword), value(axe)),
                      "every one-handed class the grunt holds is the Axe's");
            // 3. a key in his config (the Sword's, just written) is kept unless Replace is ticked; a target with only
            // a shipped pose of its own is replaced; the line beside Apply says so before; one undo restores both
            moved(axe, glm::vec3{-2.f, 0.f, 1.f}, glm::vec3{0.f});
            const Key swordMine = value(sword);
            copyTestSetup(0, Axe, Aim, WhatPose, arms, false);
            cpy.how = HowNumbers;
            copyRefreshInfo();
            int rowKind = -1, rowClass = -1, row = -1;
            for (int k = 0; k < copyKindCount() && row < 0; k++)
            {
                for (const int c : classOrder)
                {
                    const int d = copyTargetOf(axe, k, c, WhatPose, false);
                    if (d >= 0 && d != editTarget(sword) && cpy.info[k][c].holds && shippedOwn(d) && !tuned(d) &&
                        !copySameKey(value(d), value(axe)))
                    {
                        rowKind  = k;
                        rowClass = c;
                        row      = d;
                        break;
                    }
                }
            }
            const Key rowWas = row >= 0 ? value(row) : Key{};
            cpy.to[0][Sword] = true;
            if (row >= 0)
            {
                cpy.to[rowKind][rowClass] = true;
            }
            const CopyCount n3    = copyCount();
            const int       undo3 = static_cast<int>(st.undo.size());
            copyCheck("the count before Apply",
                      row >= 0 && n3.changes == 1 && n3.keeps == 1 && n3.shipped == 1,
                      va("changes %d keys, keeps %d he tuned (%d over a shipped pose: %s, %s)",
                         n3.changes,
                         n3.keeps,
                         n3.shipped,
                         row >= 0 ? kindTitle(rowKind) : "none",
                         row >= 0 ? classTitle(rowClass) : "none"));
            (void)copyJobStart(true, false);
            int kept3 = 0, changed3 = 0, shipped3 = 0;
            for (const CopyCell& c : cpy.cells)
            {
                kept3 += c.kept;
                changed3 += c.keys;
                shipped3 += c.shipped;
            }
            copyCheck("a config key kept",
                      tuned(sword) && copySameKey(value(sword), swordMine, 0.0001f) && kept3 == 1,
                      "the Sword's own Ready as it was, counted kept");
            copyCheck("a shipped pose replaced",
                      row >= 0 && !copySameKey(value(row), rowWas, 0.0001f) && changed3 == 1 && shipped3 == 1 &&
                          (rowKind != 0 || copySameKey(value(row), value(axe))) &&
                          static_cast<int>(st.undo.size()) == undo3 + 1,
                      "the target with only a shipped pose has the copy, Replace not ticked, one undo step");
            undo();
            copyCheck("undo restores both",
                      row >= 0 && copySameKey(value(row), rowWas, 0.0001f) && !tuned(row) && shippedOwn(row) &&
                          copySameKey(value(sword), swordMine, 0.0001f) && tuned(sword),
                      "the shipped pose back and not in his config, the Sword's key his");
            copyTestSetup(0, Axe, Aim, WhatPose, arms, false);
            cpy.to[0][Sword] = true;
            cpy.replace      = true;
            (void)copyJobStart(true, false);
            copyCheck("Replace overwrites it", copySameKey(value(sword), value(axe)), "the Sword's Ready is the Axe's");
            // 4. only the torso
            moved(axe, glm::vec3{4.f, 0.f, 0.f}, glm::vec3{7.f, 0.f, 0.f});
            const Key swordWas4 = value(sword);
            copyTestSetup(0, Axe, Aim, WhatPose, PartTorso, true);
            cpy.to[0][Sword] = true;
            (void)copyJobStart(true, false);
            copyCheck("only the torso",
                      za::abs(value(sword).v[Torso].x - value(axe).v[Torso].x) < 0.011f &&
                          glm::length(value(sword).v[RPos] - swordWas4.v[RPos]) < 0.001f,
                      va("the torso's yaw %.1f, the right hand where it was", static_cast<double>(value(sword).v[Torso].x)));
            // 5. a strike with its times: an in-between key goes along
            Key between          = value(code(0, Axe, Overhead, 0));
            between.v[Time]      = glm::vec3{1.5f, 1.f, 0.f};
            between.v[RPos]      = between.v[RPos] + glm::vec3{0.f, 0.f, 2.f};
            const int axeBetween = code(0, Axe, Overhead, 3), swordBetween = code(0, Sword, Overhead, 3);
            set(axeBetween, between);
            copyTestSetup(0, Axe, Overhead, WhatPose, arms, true);
            cpy.to[0][Sword] = true;
            (void)copyJobStart(true, false);
            copyCheck("a strike with its times",
                      hasKey(axeBetween) && hasKey(swordBetween) && copySameKey(value(swordBetween), value(axeBetween)) &&
                          copySameKey(value(code(0, Sword, Overhead, 1)), value(code(0, Axe, Overhead, 1))),
                      va("the Sword's Overhead has the Axe's in-between key at %.2f",
                         static_cast<double>(value(swordBetween).v[Time].x)));
            // 6. mirrored: the fists' guard, left and right swapped
            const int guard = code(0, Fists, Aim, 0);
            Key       g     = value(guard);
            g.v[RPos]       = glm::vec3{1.f, -2.f, 3.f};
            g.v[LPos]       = glm::vec3{4.f, 5.f, 6.f};
            g.v[RTurn]      = glm::vec3{10.f, 20.f, 30.f};
            set(guard, g);
            const Key guardWas = value(guard);
            copyTestSetup(0, Fists, Aim, WhatPose, arms, true);
            cpy.mirror       = true;
            cpy.to[0][Fists] = true;
            (void)copyJobStart(true, false);
            const Key gm = value(guard);
            copyCheck("mirrored",
                      glm::length(gm.v[RPos] - glm::vec3{4.f, -5.f, 6.f}) < 0.02f &&
                          glm::length(gm.v[LPos] - glm::vec3{1.f, 2.f, 3.f}) < 0.02f &&
                          glm::length(gm.v[LTurn] - glm::vec3{-10.f, 20.f, -30.f}) < 0.02f &&
                          copySameKey(mirrored(mirrored(guardWas)), guardWas, 0.0001f),
                      va("the right fist at the left's place mirrored (%.1f %.1f %.1f)",
                         static_cast<double>(gm.v[RPos].x),
                         static_cast<double>(gm.v[RPos].y),
                         static_cast<double>(gm.v[RPos].z)));
            // 7. Ctrl+C, an edit, Ctrl+V: the key back
            const int screen[4] = {st.pdKind, st.pdClass, st.pdPose, st.pdPhase};
            st.pdKind           = 0;
            st.pdClass          = Axe;
            st.pdPose           = Aim;
            st.pdPhase          = 0;
            copyClipCopy();
            const Key copied = value(axe);
            moved(axe, glm::vec3{0.f, 6.f, 0.f}, glm::vec3{0.f});
            const bool pasted = copyClipPaste();
            st.pdKind         = screen[0];
            st.pdClass        = screen[1];
            st.pdPose         = screen[2];
            st.pdPhase        = screen[3];
            copyCheck("Ctrl+C, Ctrl+V", pasted && copySameKey(value(axe), copied), "the key on screen is the one copied");
            // 8. between humanoids, by eye: the grunt's rifle aimed, to the enforcer, the knight and the death knight
            t.before = za::String{copyPosesText()};
            t.cam    = st.cam;
            copyTestSetup(0, Gun, Aim, WhatPose, arms, true);
            copyPickEveryKind();
            const bool began = copyJobStart(false, false);
            copyCheck("a copy between humanoids runs on stand-ins",
                      began && cpy.state == 1,
                      va("%d poses to fit", static_cast<int>(cpy.eyeCells.size())));
            t.phase = began ? 1 : 99;
            t.wait  = 0;
            return;
        }
        case 1: // the preview ready
        {
            if (cpy.state == 1)
            {
                return;
            }
            int   measured = 0;
            float angle = 0.f, reach = 0.f;
            for (const CopyCell& c : cpy.cells)
            {
                measured += c.measured ? 1 : 0;
                angle = za::max(angle, c.angle);
                reach = za::max(reach, c.reach);
            }
            t.eyeAngle = angle;
            t.eyeReach = reach;
            copyCheck("by eye: every target measured",
                      cpy.state == 2 && measured == static_cast<int>(cpy.cells.size()) && measured >= 1,
                      va("%d of %d humanoids, the weapon within %.2f degrees, the hand within %.2f units",
                         measured,
                         static_cast<int>(cpy.cells.size()),
                         static_cast<double>(angle),
                         static_cast<double>(reach)));
            copyCheck("the preview's humanoids stand beside the subject",
                      qolStandInCount() > t.base,
                      va("%d stand-ins (%d before)", qolStandInCount(), t.base));
            // (the row framed: every stand-in on the screen, clear of its edges)
            int   seen = 0, standing = 0;
            float leftmost = 1.f, rightmost = 0.f;
            for (int i = 0; i < standInMost; i++)
            {
                const posestudio::Note* sn = qolStandInNote(i);
                if (!sn)
                {
                    continue;
                }
                standing++;
                glm::vec2 at{0.f};
                if (st.view.project(sn->space.origin, at) && st.view.w > 1.f)
                {
                    const float x = (at.x - st.view.x) / st.view.w;
                    leftmost      = za::min(leftmost, x);
                    rightmost     = za::max(rightmost, x);
                    seen += x > 0.03f && x < 0.97f ? 1 : 0;
                }
            }
            copyCheck("the whole row in view",
                      cpy.camSaved && standing >= 2 && seen == standing,
                      va("%d of %d stand-ins on screen, from %.2f to %.2f of its width",
                         seen,
                         standing,
                         static_cast<double>(leftmost),
                         static_cast<double>(rightmost)));
            copyJobApply(false);
            copyCheck("his view back after Discard",
                      !cpy.camSaved && glm::length(st.cam.focus - t.cam.focus) < 0.01f &&
                          za::abs(st.cam.dist - t.cam.dist) < 0.01f && za::abs(st.cam.yaw - t.cam.yaw) < 0.01f &&
                          za::abs(st.cam.pitch - t.cam.pitch) < 0.01f,
                      va("the camera %.0f units off its focus, as before", static_cast<double>(st.cam.dist)));
            copyCheck("Discard puts every key back",
                      !ZA_STRCMP(copyPosesText(), t.before.cStr()),
                      "vr_agrunt_poses as before the preview");
            // (the old fit, measured the same way)
            cpy.how = HowFitted;
            (void)copyJobStart(false, true);
            t.phase = 2;
            t.wait  = 0;
            return;
        }
        case 2: // the old fit measured
        {
            if (cpy.state == 1)
            {
                return;
            }
            float angle = 0.f, reach = 0.f;
            for (const CopyCell& c : cpy.cells)
            {
                angle = za::max(angle, c.angle);
                reach = za::max(reach, c.reach);
            }
            copyCheck("by eye is no worse than the old fit",
                      t.eyeAngle <= angle + 0.5f && t.eyeReach <= reach + 0.25f,
                      va("the old fit: the weapon within %.2f degrees, the hand within %.2f units (by eye %.2f, %.2f)",
                         static_cast<double>(angle),
                         static_cast<double>(reach),
                         static_cast<double>(t.eyeAngle),
                         static_cast<double>(t.eyeReach)));
            copyJobApply(false);
            // 9. applied: one undo step
            const int undoWas = static_cast<int>(st.undo.size());
            cpy.how           = HowEye;
            cpy.measureAll    = false;
            (void)copyJobStart(true, false);
            t.undoWas = undoWas;
            t.phase   = 3;
            t.wait    = 0;
            return;
        }
        case 3: // applied
        {
            if (cpy.state == 1)
            {
                return;
            }
            const bool changed = ZA_STRCMP(copyPosesText(), t.before.cStr()) != 0;
            copyCheck("Apply keeps the copy as one undo step",
                      cpy.state == 0 && changed && static_cast<int>(st.undo.size()) == t.undoWas + 1,
                      va("%d more undo steps", static_cast<int>(st.undo.size()) - t.undoWas));
            undo();
            copyCheck("undone", !ZA_STRCMP(copyPosesText(), t.before.cStr()), "vr_agrunt_poses as before the copy");
            t.phase = 4;
            t.wait  = 0;
            return;
        }
        case 4: // the stand-ins gone
            if (t.wait < 8)
            {
                return;
            }
            copyCheck("no humanoid left behind",
                      qolStandInCount() == t.base,
                      va("%d stand-ins (%d before)", qolStandInCount(), t.base));
            copyTestEnd();
            return;
        default:
            copyTestEnd();
            return;
    }
}

void copyTest_f()
{
    if (!st.open)
    {
        Con_Printf("rigstudio_copy: the studio is not open (vr_rigstudio monster_vr_grunt 4)\n");
        return;
    }
    cpy.t       = CopyTest{};
    cpy.t.phase = 0;
}

// ---- vr_rigstudio_copy ----

void copy_f()
{
    const int   argc = Cmd_Argc();
    const char* a    = argc > 1 ? Cmd_Argv(1) : "";
    const auto  num  = [&](int i, int def) { return argc > i ? Q_atoi(Cmd_Argv(i)) : def; };
    if (!st.open)
    {
        Con_Printf("vr_rigstudio_copy: the studio is not open\n");
        return;
    }
    if (!ZA_STRCMP(a, "show"))
    {
        cpy.show = num(2, 1) != 0;
        if (cpy.show)
        {
            copyOpen();
        }
    }
    else if (!ZA_STRCMP(a, "from") && argc >= 5)
    {
        cpy.follow = false;
        cpy.kind   = za::clamp(num(2, 0), 0, agpose::numKinds - 1);
        cpy.klass  = agpose::isClass(num(3, 1)) ? agpose::heldClass(num(3, 1)) : static_cast<int>(agpose::Gun);
        cpy.pose   = za::clamp(num(4, 0), 0, agpose::NumPoses - 1);
        cpy.phase  = za::clamp(num(5, 0), 0, agpose::maxStrikeKeys - 1);
    }
    else if (!ZA_STRCMP(a, "screen"))
    {
        cpy.follow = true;
        copyFromScreen();
    }
    else if (!ZA_STRCMP(a, "what"))
    {
        cpy.what = za::clamp(num(2, WhatPose), 0, static_cast<int>(WhatClass));
    }
    else if (!ZA_STRCMP(a, "parts"))
    {
        cpy.parts = static_cast<unsigned>(num(2, PartAll)) & PartAll;
    }
    else if (!ZA_STRCMP(a, "mirror"))
    {
        cpy.mirror = num(2, 1) != 0 && copyMirrorable(cpy.klass);
    }
    else if (!ZA_STRCMP(a, "replace"))
    {
        cpy.replace = num(2, 1) != 0;
    }
    else if (!ZA_STRCMP(a, "how"))
    {
        cpy.how = za::clamp(num(2, HowEye), 0, static_cast<int>(HowFitted));
    }
    else if (!ZA_STRCMP(a, "to") && argc >= 3)
    {
        const char* b = Cmd_Argv(2);
        if (!ZA_STRCMP(b, "none"))
        {
            copyClearTo();
        }
        else if (!ZA_STRCMP(b, "onehanded"))
        {
            copyPickOneHanded();
        }
        else if (!ZA_STRCMP(b, "everykind"))
        {
            copyPickEveryKind();
        }
        else if (argc >= 4 && num(2, -1) >= 0 && num(2, -1) < agpose::numKinds && agpose::isHeldClass(num(3, -1)))
        {
            cpy.to[num(2, 0)][num(3, 0)] = num(4, 1) != 0;
        }
    }
    else if (!ZA_STRCMP(a, "preview"))
    {
        (void)copyJobStart(false, false);
    }
    else if (!ZA_STRCMP(a, "apply"))
    {
        if (cpy.state == 2)
        {
            copyJobApply(true);
        }
        else
        {
            (void)copyJobStart(true, false);
        }
    }
    else if (!ZA_STRCMP(a, "discard"))
    {
        copyJobCancel();
        copyJobApply(false);
    }
    else if (!ZA_STRCMP(a, "copy"))
    {
        copyClipCopy();
    }
    else if (!ZA_STRCMP(a, "paste"))
    {
        (void)copyClipPaste();
    }
    else if (!ZA_STRCMP(a, "debug"))
    {
        cpy.debug = num(2, 1) != 0;
    }
    else if (!ZA_STRCMP(a, "measure"))
    {
        // (classes by number; none given: the rifle, the pistol, the sword, two-handed melee, the fists)
        cpy.measureClasses.clear();
        for (int i = 2; i < argc; i++)
        {
            if (agpose::isHeldClass(num(i, -1)))
            {
                cpy.measureClasses.pushBack(num(i, 0));
            }
        }
        if (cpy.measureClasses.empty())
        {
            constexpr int usual[] = {agpose::Gun, agpose::Pistol, agpose::Sword, agpose::Melee2, agpose::Fists};
            for (const int c : usual)
            {
                cpy.measureClasses.pushBack(c);
            }
        }
        for (auto& how : cpy.stats)
        {
            for (CopyStats& s : how)
            {
                s = CopyStats{};
            }
        }
        cpy.measure = 0;
        copyMeasureNext();
    }
    else
    {
        Con_Printf(
            "vr_rigstudio_copy show [0|1] | from <kind> <class> <pose> [phase] | screen | what <0 key|1 pose|2 class> | "
            "parts <1 right + 2 left + 4 torso + 8 times + 16 stretch> | mirror 0|1 | replace 0|1 | "
            "how <0 eye|1 numbers|2 old fit> | to <kind> <class> [0|1] | to none|onehanded|everykind | "
            "preview | apply | discard | copy | paste | measure [classes]\n");
        Con_Printf("rigcopy: state %d, from %d %d %d %d, what %d, parts %u, %d items: %s\n",
                   cpy.state,
                   cpy.kind,
                   cpy.klass,
                   cpy.pose,
                   cpy.phase,
                   cpy.what,
                   cpy.parts,
                   static_cast<int>(cpy.items.size()),
                   cpy.report);
    }
}

} // namespace

namespace qvr::rigstudio::detail
{

void copyOpen()
{
    cpy.show = true;
    if (cpy.follow && cpy.state == 0)
    {
        copyFromScreen();
    }
}

void copyMenuItem()
{
    if (ImGui::MenuItem("Copy Pose", nullptr, &cpy.show) && cpy.show)
    {
        copyOpen();
    }
}

void copyWindow()
{
    if (!cpy.show)
    {
        if (cpy.wasShown && cpy.t.phase < 0 && cpy.measure < 0)
        {
            if (cpy.state == 1)
            {
                copyJobCancel();
            }
            else if (cpy.state == 2)
            {
                copyJobApply(false); // (the window closed on a preview: put back, its humanoids gone)
            }
        }
        cpy.wasShown = false;
        return;
    }
    cpy.wasShown = true;
    if (cpy.follow && cpy.state == 0)
    {
        copyFromScreen();
    }
    copyRefreshInfo();
    // (at the left, over the Tools: clear of the subject and of the stand-ins beside it; every class column and the
    // preview's rows in sight on a 1080 lines screen)
    ImGui::SetNextWindowPos(ImVec2{6.f, 26.f}, ImGuiCond_FirstUseEver);
    ImGui::SetNextWindowSize(ImVec2{640.f, za::min(ImGui::GetIO().DisplaySize.y - 60.f, 800.f)}, ImGuiCond_FirstUseEver);
    ImGui::SetNextWindowBgAlpha(1.f); // (over the other panels: its rows read without theirs showing through)
    cpy.winW = 0.f;
    if (ImGui::Begin("Copy Pose", &cpy.show))
    {
        cpy.winX = ImGui::GetWindowPos().x;
        cpy.winW = ImGui::GetWindowSize().x;
        copyWindowBody();
    }
    ImGui::End();
    if (cpy.camSaved)
    {
        copyFrameRow(cpy.camN); // (the window moved, or drawn for the first time since: the row beside it)
    }
}

bool copyKeys()
{
    const ImGuiIO& io = ImGui::GetIO();
    if (st.tool != Tool::PoseKeys || !io.KeyCtrl || io.KeyShift || io.KeyAlt)
    {
        return false;
    }
    if (ImGui::IsKeyPressed(ImGuiKey_C, false))
    {
        copyClipCopy();
        return true;
    }
    if (ImGui::IsKeyPressed(ImGuiKey_V, false))
    {
        (void)copyClipPaste();
        return true;
    }
    return false;
}

void copyFrame()
{
    copyJobTick();
    copyMeasureTick();
    copyTestTick();
}

void copyClose()
{
    if (cpy.t.phase >= 0)
    {
        copyTestEnd();
    }
    cpy.measure = -1;
    copyJobCancel();
    if (cpy.state == 2)
    {
        copyJobApply(false);
    }
    cpy.state = 0;
}

void copyInit()
{
    Cmd_AddCommand("vr_rigstudio_copy", copy_f);
    Cmd_AddCommand("vr_rigstudio_test_copy", copyTest_f);
}

} // namespace qvr::rigstudio::detail
