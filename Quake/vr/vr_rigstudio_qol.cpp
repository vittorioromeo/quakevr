// vr_rigstudio_qol.cpp -- the Rig Studio's posing helpers (2026-11-30, rigqol; RIGSTUDIO.md "Posing helpers";
// ROUND26.md "rigqol"): the Problems window (every kind x class x key with an issue, a jump to each, refreshed live;
// Scan All), the Compare grid (every armed kind beside the subject holding the same class, live), the Ghost (a faint
// copy of the shipped key, the key before the last edit, the previous key or another kind's, over the subject; J swaps
// A/B), Undo History and named Snapshots, Auto-Fix (a key nudged until its hands reach and leave the body), the
// shortcuts (step the kind, class and key; nudge the picked part), Blender's modal G / R on a Pose Keys part (X Y Z
// axis locks, local on a second press, typed numbers, Ctrl snap, Esc or right click cancel, click or Enter confirm),
// the views (numpad 5 ortho, numpad . frame the picked part, numpad / isolate), the Class picker's weapon (the class's
// most common weapon equipped) and vr_rigstudio_test_qol. All of it the main thread's, only while the studio is open.

#include "cvar_type.h"
#include <stddef.h>
#include "vr_rigstudio_internal.hpp"
#include "vr_aggrip.hpp"
#include "vr_agpose.hpp"
#include "vr_box3d.hpp"
#include "cvars/vr_cvars_agarms.hpp" // (rigauto1's contact sheets: vr_agarms_natural)
#include "cvars/vr_cvars_agrunt.hpp"
#include "strl_fn.h"
#include "common.h"
#include "cvar.h"
#include "cmd.h"
#include "pr_comp.h"
#include "progs.h"
#include "server.h"
#include "console.h"
#include "vid.h"
#include "glquake.h"
#include "host.h"
#include "Zancle/Base/Memmove.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/String/StringView.hpp"
#include "vr_agarms.hpp"
#include "vr_posestudio.hpp"
#include "vr_rigpose.hpp"
#include "vr_files.hpp"
#include "vr_geom.hpp"
#include "vr_hitreact.hpp"
#include "vr_progs.hpp"
#include "vr_testkit.hpp"
#include "vr_toolgun.hpp"
#include "vr_twohand.hpp"
#include "vr_weapon_ids.h"
#include "vr_weapons.hpp"

#include "thirdparty/imgui/imgui.h"

#include "Zancle/Base/Memcmp.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strlen.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Floor.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/Math/Tan.hpp"
#include "Zancle/String/String.hpp"

#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/gtc/quaternion.hpp>

using namespace qvr;
using namespace qvr::rigstudio::detail;

namespace
{

using geom::deg;
using geom::pi;

constexpr int   gridMax        = 8;
constexpr float gridGap        = 46.f; // units between the Compare grid's humanoids
constexpr int   settleFrames   = 24;   // frames a held pose is given before it is measured (the arms' eases)
constexpr float shotFocusUp    = 4.f;  // the contact sheets' camera: on a humanoid's chest (its origin + this up),
constexpr float shotDist       = 66.f; // ... this far (its body and gun filling the shot),
constexpr float shotYaw        = 25.f; // ... from its front this far round (a front three-quarter view),
constexpr float shotPitch      = 8.f;  // ... a little from above
constexpr int   scanSettleMost = 96; // ... and the scan's at most, waiting for every second grip to settle (rigauto1b)
constexpr int   captureFrames  = 20; // ... a ghost's key shown before its arms are kept
constexpr int   fixRounds      = 8;  // Auto-Fix's most rounds
constexpr float orthoFov       = 10.f; // the ortho view's fov (the engine's least): a telephoto from far off

// The issues a held pose is measured for (the arms as solved: agarms::Placed's own measures)
enum IssueBit : unsigned
{
    IssueReach  = 1u,  // a hand's goal out of reach (its wrist brought in)
    IssuePushed = 2u,  // a hand (its weapon) pushed out of the body
    IssueWrist  = 4u,  // a wrist turned back at its most (a joint at its limit)
    IssueElbow  = 8u,  // an elbow held off its pole (at its limit)
    IssueGrip   = 16u, // the off hand off its second grip
    IssueAim    = 32u, // the gun off the aim target (the subject, aimed)
    IssueHead   = 64u, // the weapon's barrel through the head
};
constexpr int         numIssues = 7;
constexpr const char* issueNames[numIssues] =
    {"hand out of reach",
     "hand in the body",
     "wrist at its limit",
     "elbow at its limit",
     "off hand off its grip",
     "aim off target",
     "weapon through the head"};
constexpr const char* issueUnits[numIssues] = {"u", "u", "deg", "deg", "u", "deg", "u"};
// The thresholds (units, degrees): below them nothing is said
// (the elbow's pole: off it by 45-140 degrees on every shipped key, its wrist's or shoulder's cost winning: a hint, not
// a fault; measured and shown in the readout, never listed)
constexpr float issueAt[numIssues] = {0.5f, 0.5f, 5.f, 1000.f, 2.f, 3.f, 3.5f};

struct Row
{
    int      kind{0}, klass{0}, pose{0}, phase{0};
    unsigned flags{0};
    float    worst[numIssues]{};
    bool     live{false}; // last measured live (else by a scan)
};

struct GridEnt
{
    int              ent{0};
    int              tkind{-1};           // its toolgun kind (the spawn list's row)
    int              kind{-1}, klass{-1}; // as QC tells them (its hold query)
    posestudio::Note note;
    int              noteFrame{-1};
};

struct Modal
{
    bool           on{false};
    bool           rot{false};
    int            axis{-1};     // 0..2 locked, -1 free
    bool           local{false}; // the axis the key's space's (else the world's)
    char           typed[24]{};
    glm::vec2      start{0.f}, last{0.f};
    float          sweep{0.f}; // the rotation's screen sweep (radians)
    rigpose::Rigid startPart;
    int            part{-1};
};

struct Ghost
{
    bool             on{true};
    int              source{0}; // 0 the shipped key, 1 before the last edit, 2 the previous key, 3 another kind's
    int              otherKind{1};
    bool             have{false};
    int              code{-1};
    agpose::Key      key;
    posestudio::Note note;
    int              capture{0}; // frames left showing its key (0 none)
    bool             ab{false};  // B: the ghost's key on the subject
    bool             previewing{false};
};

struct NamedSet
{
    za::String name, poses, grips, stretch;
};

struct RigstudioQolTest
{
    int            phase{-1};
    int            wait{0};
    int            total{0};
    testkit::Tally c;
    int            code{-1};
    agpose::Key    key0;
    int            undoSize{0};
    glm::vec3      pos0{0.f};
    float          fov0{90.f};
};

struct Qol
{
    bool showProblems{false}, showCompare{false}, showGhost{false}, showSnaps{false}, showHistory{false};
    // The Compare grid
    bool    grid{false};
    int     gridClass{-1}; // the class it was spawned for (-1 none)
    int     gridFor{-1};   // ... and the subject's kind then
    GridEnt g[gridMax];
    int     gridCount{0};
    int     holdPose{-1}, holdPhase{0}; // what the grid is held in now
    int     holdSince{0};               // the frame that began
    // Problems
    za::Vector<Row> rows;
    bool            scanning{false};
    bool scanDump{false}; // (rigauto1: `vr_rigstudio_qol scandump`: every key's measures printed, rigqol key:)
    // (rigauto1's contact sheets: `shot <class> <pose> <phase> <natural>` queued, `shots` takes each settled grid's
    // screenshot in turn, then says "rigqol shots: done")
    int shotSpec[32][4]{};
    int shotN{0}, shotI{-1}, shotWait{0};
    int shotEnt{-1}, shotFrame{0}; // (rigauto1b: the grid humanoid being shot, the frame its camera was set)
    int scanClassI{0}, scanPoseI{0}, scanPhase{0}, scanWait{0}, scanOnly{-1}, scanCount{0};
    int scanPoses[agpose::NumPoses]{};
    int scanNp{0};
    // Jump to: the pose wanted once the subject holds the kind and class
    int                  jumpKind{-1}, jumpClass{-1}, jumpPose{-1}, jumpPhase{0}, jumpWait{0};
    Modal                modal;
    Ghost                ghost;
    za::Vector<NamedSet> sets;
    bool                 setsRead{false};
    char                 setName[64]{"snapshot"};
    // Auto-Fix
    int  fixRound{-1}, fixWait{0};
    char fixReport[200]{};
    // The views
    bool             ortho{false}, isolate{false};
    bool             keptWorld{false};
    float            keepWorld{1.f};
    RigstudioQolTest t;
};
Qol q; // seat-shared: the Rig Studio is one flat-screen window (closed under a headset, never per seat)

[[nodiscard]] bool noteFresh()
{
    return st.noteFrame >= 0 && host_framecount - st.noteFrame <= 5 && st.note.ent == st.subject && st.subject > 0;
}

[[nodiscard]] ImU32 col(const glm::vec4& c)
{
    return ImGui::ColorConvertFloat4ToU32(ImVec4{c.x, c.y, c.z, c.w});
}

[[nodiscard]] int keyPhase()
{
    return agpose::isStrike(st.pdPose) ? st.pdPhase : 0;
}

[[nodiscard]] int curCode()
{
    return agpose::code(st.pdKind, st.pdClass, st.pdPose, keyPhase());
}

[[nodiscard]] bool subjectHoldsKey()
{
    return noteFresh() && st.tool == Tool::PoseKeys && st.pdKind == st.subjKind && st.pdClass == st.subjClass;
}

// A note's model-space point in the world.
[[nodiscard]] glm::vec3 worldOf(const posestudio::Note& n, const glm::vec3& p)
{
    return n.space.origin + glm::angleAxis(n.space.yawDeg * deg, glm::vec3{0.f, 0.f, 1.f}) * (p * n.space.scale);
}

[[nodiscard]] glm::quat partAxes(int p)
{
    return p == 12 ? glm::normalize(bodyTurn() * glm::normalize(st.note.placed.weapon[0].rot)) : bodyTurn();
}

[[nodiscard]] bool rotatable(int p)
{
    return p == 0 || p == 1 || p == 6 || p == 7 || p == 12 || p == 13;
}

// ---- Weapons for a class (the Class picker, the steps, the grid, Jump to) ----

// The weapons tried for a class, most common first (his words: rifle the shotgun, pistol the nail pistol, melee the axe).
struct ClassWeapons
{
    int  klass;
    int  codes[8];
    int  n;
    bool pair; // one in each hand
};
constexpr ClassWeapons classWeapons[] = {
    {agpose::Gun, {4, 5, 15, 16, 6, 7, 22, 28}, 8, false},
    {agpose::Pistol, {29, 31, 30}, 3, false},
    {agpose::Launcher, {10, 20}, 2, false},
    {agpose::Sprayer, {26, 27}, 2, false},
    {agpose::LaserCannon, {12}, 1, false},
    {agpose::Widowmaker, {102}, 1, false},
    {agpose::TwoGuns, {29, 31, 30, 4}, 4, true},
    {agpose::Melee, {2, 13, 17, 101}, 4, false},
    {agpose::Melee2, {18, 3, 115, 116, 117}, 5, false},
    {agpose::Saw, {WID_CHAINSAW}, 1, false},
    {agpose::TwoMelee, {2, 13, 17, 101}, 4, true},
    {agpose::Pole, {106}, 1, false}, // (the spear: QC VR_AG_CODE_SPEAR; rigspear)
};

// The class kind `tk` (the spawn list's) holds weapon `code` alone in, as QC's VR_AGK_Class finds it (-1: it does not
// hold it): a melee weapon a pole weapon by its model's slot (Other Hand Anywhere 3), the chainsaw, or held in one hand
// or two (the Weapon Holds'); a gun its Pose Category. (rigspear: the Pole class was not one the Class picker gave.)
[[nodiscard]] int classOfCode(int tk, int code)
{
    const int f = toolgun::armed::fits(tk, code);
    if (f == 0)
    {
        return -1;
    }
    if ((f >> 2) != VR_AG_CLASS_MELEE)
    {
        return agholds::poseClass(za::min(tk, 1), code, nullptr);
    }
    if (code == WID_CHAINSAW)
    {
        return agpose::Saw;
    }
    if (twohand::poleWeapon(weapons::slotForName(toolgun::armed::weaponModel(code))))
    {
        return agpose::Pole;
    }
    return agholds::hands(za::min(tk, 1), code, nullptr) == 2 ? agpose::Melee2 : agpose::Melee;
}

// Weapon `code` held in each hand by kind `tk` makes class `klass` (two guns, or two melee weapons).
[[nodiscard]] bool pairMakes(int tk, int klass, int code)
{
    const bool melee = (toolgun::armed::fits(tk, code) >> 2) == VR_AG_CLASS_MELEE;
    return toolgun::armed::pairs(tk, code, code) && melee == (klass == agpose::TwoMelee);
}

// Weapons kind `tk` (the spawn list's) holds in class `klass`: false when it has none (the fists: -1). The class's own
// list first (the weapon each class is posed on), then any weapon the kind holds in it (the catalogue's order).
bool weaponsFor(int tk, int klass, int& code, int& code2)
{
    code2 = 0;
    if (klass == agpose::Fists)
    {
        code = -1;
        return true;
    }
    const bool pair  = klass == agpose::TwoGuns || klass == agpose::TwoMelee;
    const auto gives = [&](int c) { return pair ? pairMakes(tk, klass, c) : classOfCode(tk, c) == klass; };
    for (const ClassWeapons& cw : classWeapons)
    {
        for (int i = 0; cw.klass == klass && i < cw.n; i++)
        {
            if (gives(cw.codes[i]))
            {
                code  = cw.codes[i];
                code2 = pair ? code : 0;
                return true;
            }
        }
    }
    for (int i = 0; i < toolgun::armed::weaponCount(); i++)
    {
        const int c = toolgun::armed::weaponCode(i);
        if (gives(c))
        {
            code  = c;
            code2 = pair ? c : 0;
            return true;
        }
    }
    return false;
}

// The spawn list's row of the subject's kind (-1 none: not an armed humanoid).
[[nodiscard]] int subjectTk()
{
    toolgun::armed::refresh();
    for (int k = 0; k < toolgun::armed::kindCount(); k++)
    {
        if (!ZA_STRCMP(st.choice.spawn, toolgun::armed::kindSpawn(k)))
        {
            return k;
        }
    }
    return -1;
}

[[nodiscard]] edict_t* edictOf(int ent)
{
    if (!sv.active || ent <= svs.maxclients || ent >= sv.qcvm.num_edicts)
    {
        return nullptr;
    }
    edict_t* e = EDICT_NUM(ent);
    return e->free ? nullptr : e;
}

// ---- The Compare grid (server side: spawned, held; client side: their notes) ----

void removeGrid()
{
    if (sv.active && q.gridCount > 0)
    {
        const progs::ServerVm vm;
        const func_t          fn = progs::findFunction("VR_RigStudio_Remove");
        for (int i = 0; i < q.gridCount; i++)
        {
            edict_t* e = edictOf(q.g[i].ent);
            if (e && fn)
            {
                pr_global_struct->time = qcvm->time;
                pr_global_struct->self = EDICT_TO_PROG(progs::playerEdict());
                G_INT(OFS_PARM0)       = EDICT_TO_PROG(e);
                PR_ExecuteProgram(fn);
            }
        }
    }
    for (GridEnt& g : q.g)
    {
        g = GridEnt{};
    }
    q.gridCount = 0;
    q.gridClass = -1;
}

// The class the grid holds: a scan's, else the Pose Studio Data's.
[[nodiscard]] int gridWant()
{
    if (q.scanning)
    {
        return agpose::classOrder[q.scanClassI];
    }
    return st.pdClass;
}

void spawnGrid(int klass)
{
    removeGrid();
    toolgun::armed::refresh();
    const int       own = subjectTk();
    const float     y   = st.stageYaw * deg;
    const glm::vec3 right{za::sin(y), -za::cos(y), 0.f};
    int             slot = 0;
    for (int tk = 0; tk < toolgun::armed::kindCount() && q.gridCount < gridMax; tk++)
    {
        int c1 = 0, c2 = 0;
        if ((tk == own && !q.scanning) || !weaponsFor(tk, klass, c1, c2))
        {
            continue;
        }
        const float     side = (slot % 2) ? -1.f : 1.f;
        const glm::vec3 at   = st.stage + right * (side * gridGap * static_cast<float>(slot / 2 + 1)) +
                               glm::vec3{0.f, 0.f, 25.f};
        slot++;
        edict_t* e = box3d::spawnClass(toolgun::armed::kindSpawn(tk),
                                       at,
                                       glm::vec3{0.f, st.stageYaw, 0.f},
                                       nullptr,
                                       "weapon",
                                       static_cast<float>(c1),
                                       false,
                                       0.f,
                                       "weapon2",
                                       static_cast<float>(c2));
        if (!e)
        {
            continue;
        }
        e->v.takedamage = 0.f;
        GridEnt& g      = q.g[q.gridCount++];
        g               = GridEnt{};
        g.ent           = NUM_FOR_EDICT(e);
        g.tkind         = tk;
    }
    q.gridClass = klass;
    q.gridFor   = own;
    q.holdSince = host_framecount;
    Con_Printf("rigstudio qol: compare grid of %d for %s\n", q.gridCount, agpose::classTitle(klass));
}

// The pose the grid (and a scan) holds its humanoids in, for class `klass` as QC tells it: -1 none (the aim, or carried).
[[nodiscard]] glm::vec3 gridHold(int klass)
{
    const glm::vec3 none{st.aim.on ? static_cast<float>(agpose::Aim) : -1.f, 0.f, 0.f};
    if (q.holdPose < 0 || q.holdPose == agpose::Dazzle)
    {
        return none;
    }
    int       poses[agpose::NumPoses];
    const int np = agpose::posesOf(klass, poses, agpose::NumPoses);
    for (int i = 0; i < np; i++)
    {
        if (poses[i] == q.holdPose)
        {
            return glm::vec3{static_cast<float>(q.holdPose), static_cast<float>(q.holdPhase), 0.f};
        }
    }
    return none;
}

// ---- Problems ----

[[nodiscard]] float segDist(const glm::vec3& p, const glm::vec3& a, const glm::vec3& b)
{
    const glm::vec3 ab = b - a;
    const float     t  = za::clamp(glm::dot(p - a, ab) / za::max(glm::dot(ab, ab), 1e-6f), 0.f, 1.f);
    return glm::length(p - (a + ab * t));
}

// What a note's arms say is wrong (each issue's measure in `worst`), the subject's aim too when `aimed`.
unsigned rigstudioQolMeasure(const posestudio::Note& n, float* worst, bool subject)
{
    for (int i = 0; i < numIssues; i++)
    {
        worst[i] = 0.f;
    }
    const agarms::Placed& P = n.placed;
    for (int h = 0; h < 2; h++)
    {
        worst[0] = za::max(worst[0], P.reach[h]);
        worst[1] = za::max(worst[1], P.pushed[h]);
        worst[2] = za::max(worst[2], P.wrist[h]);
        // (an elbow held off its pole by a joint's limit: its wrist's comfort, its shoulder's; not the body's or the ease's)
        worst[3] = P.poleWhy[h] == agarms::LimitWrist || P.poleWhy[h] == agarms::LimitShoulder
                       ? za::max(worst[3], P.poleOff[h])
                       : worst[3];
    }
    if (n.t.second)
    {
        worst[4] = P.held2 ? P.slid : za::max(P.slid, issueAt[4] + 1.f);
    }
    if (subject && st.aim.on && agpose::isGunClass(st.subjClass) && (st.pdPose == agpose::Aim || st.tool != Tool::PoseKeys))
    {
        AimLineReading r;
        if (readAimLine(0, r))
        {
            worst[5] = r.total;
        }
    }
    glm::vec3 head;
    if (P.on[0] && hitreact::drawnHead(n.ent, head))
    {
        // (the barrel ahead of the grip: a shouldered stock is at the cheek by design)
        const glm::vec3 a = worldOf(n, P.weapon[0].pos);
        const glm::vec3 b = worldOf(n, P.weapon[0].pos + glm::normalize(P.weapon[0].rot) * glm::vec3{18.f, 0.f, 0.f});
        const float     d = segDist(head, a, b);
        worst[6]          = d < 6.f ? 6.f - d : 0.f; // (how deep in a 6-unit head)
    }
    unsigned flags = 0;
    for (int i = 0; i < numIssues; i++)
    {
        const float at = i == 6 ? 6.f - issueAt[6] : issueAt[i];
        flags |= worst[i] > at ? 1u << i : 0u;
    }
    return flags;
}

void record(int kind, int klass, int pose, int phase, unsigned flags, const float* worst, bool live)
{
    for (za::SizeT i = 0; i < q.rows.size(); i++)
    {
        Row& r = q.rows[i];
        if (r.kind == kind && r.klass == klass && r.pose == pose && r.phase == phase)
        {
            if (flags == 0)
            {
                q.rows.erase(q.rows.data() + i);
                return;
            }
            r.flags = flags;
            r.live  = live;
            for (int k = 0; k < numIssues; k++)
            {
                r.worst[k] = worst[k];
            }
            return;
        }
    }
    if (flags == 0)
    {
        return;
    }
    Row r;
    r.kind  = kind;
    r.klass = klass;
    r.pose  = pose;
    r.phase = phase;
    r.flags = flags;
    r.live  = live;
    for (int k = 0; k < numIssues; k++)
    {
        r.worst[k] = worst[k];
    }
    q.rows.pushBack(r);
}

[[nodiscard]] const Row* rowOf(int kind, int klass, int pose, int phase)
{
    for (const Row& r : q.rows)
    {
        if (r.kind == kind && r.klass == klass && r.pose == pose && r.phase == phase)
        {
            return &r;
        }
    }
    return nullptr;
}

void describe(const Row& r, char* out, int size)
{
    int n  = 0;
    out[0] = 0;
    for (int i = 0; i < numIssues && n < size - 40; i++)
    {
        if (r.flags & (1u << i))
        {
            n += q_snprintf(out + n,
                            static_cast<size_t>(size - n),
                            "%s%s %.1f %s",
                            n ? ", " : "",
                            issueNames[i],
                            static_cast<double>(r.worst[i]),
                            issueUnits[i]);
        }
    }
}

// The live rows: the subject's key, and each grid humanoid's (settled), as they stand now.
void liveProblems()
{
    float worst[numIssues];
    if (subjectHoldsKey() && !st.dragging && host_framecount - q.holdSince > settleFrames && q.ghost.capture == 0 &&
        !q.ghost.ab)
    {
        record(st.subjKind, st.subjClass, st.pdPose, keyPhase(), rigstudioQolMeasure(st.note, worst, true), worst, true);
    }
    if (q.scanning || st.tool != Tool::PoseKeys || host_framecount - q.holdSince <= settleFrames)
    {
        return;
    }
    for (int i = 0; i < q.gridCount; i++)
    {
        const GridEnt& g = q.g[i];
        if (g.noteFrame < 0 || host_framecount - g.noteFrame > 5 || g.klass != st.pdClass || g.kind < 0)
        {
            continue;
        }
        record(g.kind, g.klass, q.holdPose, q.holdPhase, rigstudioQolMeasure(g.note, worst, false), worst, true);
    }
}

void scanStart(int onlyClass)
{
    q.grid       = true;
    q.scanning   = true;
    q.scanOnly   = onlyClass;
    q.scanClassI = 0;
    while (onlyClass >= 0 && q.scanClassI < agpose::numClassOrder && agpose::classOrder[q.scanClassI] != onlyClass)
    {
        q.scanClassI++;
    }
    q.scanClassI = q.scanClassI >= agpose::numClassOrder ? 0 : q.scanClassI;
    q.scanPoseI  = -1; // (the class's grid to be spawned first)
    q.scanWait   = 0;
    q.scanCount  = 0;
    q.rows.clear();
    say(onlyClass >= 0 ? va("scanning %s's keys for every kind", agpose::classTitle(onlyClass))
                       : "scanning every kind, class and key");
}

void scanEnd()
{
    q.scanning = false;
    q.holdPose = -1;
    say(va("scan: %d keys measured, %d with problems", q.scanCount, static_cast<int>(q.rows.size())));
    Con_Printf("rigqol scan: %d keys measured, %d with problems\n", q.scanCount, static_cast<int>(q.rows.size()));
    char text[256];
    for (const Row& r : q.rows)
    {
        describe(r, text, sizeof(text));
        Con_Printf("rigqol row: %s %s %s %d: %s\n",
                   agpose::kindName(r.kind),
                   agpose::classTitle(r.klass),
                   agpose::poseName(r.klass, r.pose),
                   r.phase,
                   text);
    }
}

// One step of a scan a frame: the class's grid spawned (server), each of its keys held, settled, measured.
void scanTick()
{
    if (!q.scanning)
    {
        return;
    }
    const int klass = agpose::classOrder[q.scanClassI];
    if (q.scanPoseI < 0)
    {
        // (waiting for the grid of this class: every humanoid's note)
        int fresh = 0;
        for (int i = 0; i < q.gridCount; i++)
        {
            fresh += q.g[i].noteFrame >= 0 && host_framecount - q.g[i].noteFrame <= 5 ? 1 : 0;
        }
        if (q.gridClass == klass && (fresh == q.gridCount || ++q.scanWait > 240))
        {
            q.scanNp    = agpose::posesOf(klass, q.scanPoses, agpose::NumPoses);
            q.scanPoseI = 0;
            q.scanPhase = 0;
            q.scanWait  = 0;
            q.holdPose  = q.scanNp > 0 ? q.scanPoses[0] : -1;
            q.holdPhase = 0;
            q.holdSince = host_framecount;
        }
        return;
    }
    if (q.scanPoseI < q.scanNp)
    {
        if (++q.scanWait < settleFrames)
        {
            return;
        }
        // (rigauto1b: and every off hand's second grip settled, out of its dwell and ease: a key measured as it holds,
        // not a grip still let go from the last key's change; at most scanSettleMost)
        bool easing = false;
        for (int i = 0; i < q.gridCount; i++)
        {
            const GridEnt& g = q.g[i];
            easing = easing || (g.noteFrame >= 0 && host_framecount - g.noteFrame <= 5 && g.note.placed.grip2Easing);
        }
        if (easing && q.scanWait < scanSettleMost)
        {
            return;
        }
        float worst[numIssues];
        for (int i = 0; i < q.gridCount; i++)
        {
            const GridEnt& g = q.g[i];
            if (g.noteFrame >= 0 && host_framecount - g.noteFrame <= 5 && g.klass == klass && g.kind >= 0)
            {
                record(g.kind, klass, q.holdPose, q.holdPhase, rigstudioQolMeasure(g.note, worst, false), worst, false);
                q.scanCount++;
                if (q.scanDump)
                {
                    // (old vs new solves compared offline: each hand's reach, push, wrist, elbow off its pole and why,
                    // the IK stretch; the off hand's slide on its second grip, -1 none; vr_agarms_natural)
                    const agarms::Placed& P = g.note.placed;
                    Con_Printf(
                        "rigqol key: %d %d %d %d: reach %.2f %.2f push %.2f %.2f wrist %.1f %.1f pole %.1f %.1f "
                        "why %d %d grip %.2f stretch %.3f %.3f limited %.2f %.2f cleared %.2f %.2f grip2 %.2f %.0f\n",
                        g.kind,
                        klass,
                        q.holdPose,
                        q.holdPhase,
                        static_cast<double>(P.reach[0]),
                        static_cast<double>(P.reach[1]),
                        static_cast<double>(P.pushed[0]),
                        static_cast<double>(P.pushed[1]),
                        static_cast<double>(P.wrist[0]),
                        static_cast<double>(P.wrist[1]),
                        static_cast<double>(P.poleOff[0]),
                        static_cast<double>(P.poleOff[1]),
                        P.poleWhy[0],
                        P.poleWhy[1],
                        static_cast<double>(g.note.t.second ? worst[4] : -1.f),
                        static_cast<double>(P.stretch[0]),
                        static_cast<double>(P.stretch[1]),
                        static_cast<double>(P.limited[0]),
                        static_cast<double>(P.limited[1]),
                        static_cast<double>(P.cleared[0]),
                        static_cast<double>(P.cleared[1]),
                        static_cast<double>(P.grip2Reach),
                        static_cast<double>(P.grip2Bend));
                }
            }
        }
        // (the next key: a strike's three named phases, a stance's one)
        q.scanWait     = 0;
        const int pose = q.scanPoses[q.scanPoseI];
        if (agpose::isStrike(pose) && q.scanPhase < agpose::numPhases - 1)
        {
            q.scanPhase++;
        }
        else
        {
            q.scanPoseI++;
            q.scanPhase = 0;
        }
        q.holdPose  = q.scanPoseI < q.scanNp ? q.scanPoses[q.scanPoseI] : -1;
        q.holdPhase = q.scanPhase;
        q.holdSince = host_framecount;
        return;
    }
    // (the class done: the next, or the end)
    if (q.scanOnly >= 0 || ++q.scanClassI >= agpose::numClassOrder)
    {
        scanEnd();
        return;
    }
    q.scanPoseI = -1;
    q.scanWait  = 0;
}

// ---- Stepping, the Class picker, Jump to ----

// The subject made kind `tk` holding class `klass`'s weapons (the Class picker, the steps, Jump to). False: said why.
bool equip(int tk, int klass)
{
    int c1 = 0, c2 = 0;
    toolgun::armed::refresh();
    if (tk < 0 || tk >= toolgun::armed::kindCount())
    {
        say("the subject is not an armed humanoid (Subject menu)");
        return false;
    }
    if (!weaponsFor(tk, klass, c1, c2))
    {
        say(va("%s holds no %s weapon", toolgun::armed::kindName(tk), agpose::classTitle(klass)));
        return false;
    }
    const bool same = !ZA_STRCMP(st.choice.spawn, toolgun::armed::kindSpawn(tk)) && st.choice.weapon == c1 &&
                      st.choice.weapon2 == c2;
    q_strlcpy(st.choice.spawn, toolgun::armed::kindSpawn(tk), sizeof(st.choice.spawn));
    st.choice.weapon  = c1;
    st.choice.weapon2 = c2;
    if (!same)
    {
        respawn();
        st.subjKind  = -1; // (until QC tells the new one's)
        st.subjClass = -1;
    }
    say(va("%s with %s%s", toolgun::armed::kindName(tk), toolgun::armed::codeName(c1), c2 ? " (two)" : ""));
    return true;
}

void stepClass(int dir)
{
    const int tk = subjectTk();
    int       at = 0;
    for (int i = 0; i < agpose::numClassOrder; i++)
    {
        at = agpose::classOrder[i] == st.pdClass ? i : at;
    }
    for (int n = 1; n < agpose::numClassOrder; n++)
    {
        const int c  = agpose::classOrder[(at + dir * n + agpose::numClassOrder * 2) % agpose::numClassOrder];
        int       c1 = 0, c2 = 0;
        if (tk >= 0 && weaponsFor(tk, c, c1, c2))
        {
            st.pdClass = c;
            (void)equip(tk, c);
            return;
        }
    }
}

void stepKind(int dir)
{
    toolgun::armed::refresh();
    const int n  = toolgun::armed::kindCount();
    const int tk = subjectTk();
    for (int i = 1; i < n && tk >= 0; i++)
    {
        const int k  = (tk + dir * i + n * 2) % n;
        int       c1 = 0, c2 = 0;
        if (weaponsFor(k, st.pdClass, c1, c2))
        {
            (void)equip(k, st.pdClass);
            return;
        }
    }
    say("no other kind holds this class");
}

// The next key (pose, a strike's phases) of the class, in the Pose list's order.
void stepKey(int dir)
{
    int       poses[agpose::NumPoses];
    const int np = agpose::posesOf(st.pdClass, poses, agpose::NumPoses);
    struct K
    {
        int pose, phase;
    };
    K   keys[agpose::NumPoses * agpose::numPhases];
    int nk = 0, at = 0;
    for (int i = 0; i < np; i++)
    {
        const int phases = agpose::isStrike(poses[i]) ? agpose::numPhases : 1;
        for (int p = 0; p < phases; p++)
        {
            at         = poses[i] == st.pdPose && p == keyPhase() ? nk : at;
            keys[nk++] = K{poses[i], p};
        }
    }
    if (nk == 0)
    {
        return;
    }
    const K k  = keys[(at + dir + nk) % nk];
    st.pdPose  = k.pose;
    st.pdPhase = k.phase;
    say(va("key: %s, %s",
           agpose::poseTitle(st.pdKind, st.pdClass, k.pose),
           agpose::isStrike(k.pose) ? agpose::phaseName(k.pose, k.phase) : "hold"));
}

void jumpTo(int kind, int klass, int pose, int phase)
{
    st.tool         = Tool::PoseKeys;
    st.pdFollow     = true;
    st.showPoseData = true;
    q.jumpKind      = kind;
    q.jumpClass     = klass;
    q.jumpPose      = pose;
    q.jumpPhase     = phase;
    q.jumpWait      = 0;
    if (st.subjKind != kind || st.subjClass != klass)
    {
        (void)equip(kind, klass); // (the spawn list's rows are the pose kinds: QC VR_AM_*)
    }
}

void jumpTick()
{
    if (q.jumpPose < 0)
    {
        return;
    }
    if (st.subjKind == q.jumpKind && st.subjClass == q.jumpClass && st.pdKind == q.jumpKind && st.pdClass == q.jumpClass)
    {
        st.pdPose  = q.jumpPose;
        st.pdPhase = q.jumpPhase;
        q.jumpPose = -1;
    }
    else if (++q.jumpWait > 600)
    {
        say("jump: the subject never held that kind and class");
        q.jumpPose = -1;
    }
}

// ---- Edits by the Pose Studio's own mapping (the nudges, the modal, Auto-Fix) ----

bool editBegin(int part)
{
    rigpose::Rigid f;
    if (!subjectHoldsKey() || part < 0 || !posePart(part, f) || !posestudio::deskBegin(st.note, part, curCode(), st.pdPose))
    {
        say("pick a part of the subject's key (the Pose Keys tool, the subject's own kind and class)");
        return false;
    }
    if (q.ghost.ab)
    {
        q.ghost.ab = false; // (an edit shows the key itself)
        agpose::clearPreview();
    }
    return true;
}

// The picked part moved `local` along its key space's axes (units), one undo step.
bool nudge(const glm::vec3& local)
{
    rigpose::Rigid f;
    if (!editBegin(st.pdPart) || !posePart(st.pdPart, f))
    {
        return false;
    }
    pushPoseUndo(posestudio::deskCode());
    f.pos += partAxes(st.pdPart) * local;
    posestudio::deskDrag(st.note, f, glm::quat{1.f, 0.f, 0.f, 0.f});
    posestudio::deskEnd(true);
    q.holdSince = host_framecount;
    return true;
}

// ---- Blender's modal G / R ----

bool modalBegin(bool rot)
{
    if (q.modal.on || st.dragging)
    {
        return false;
    }
    if (rot && !rotatable(st.pdPart))
    {
        say("that part does not turn (the weapons, the torso, the pelvis and the off hand's do)");
        return false;
    }
    rigpose::Rigid f;
    if (!editBegin(st.pdPart) || !posePart(st.pdPart, f))
    {
        return false;
    }
    pushPoseUndo(posestudio::deskCode());
    Modal& m        = q.modal;
    m               = Modal{};
    m.on            = true;
    m.rot           = rot;
    m.part          = st.pdPart;
    m.startPart     = f;
    const ImVec2 mp = ImGui::GetIO().MousePos;
    m.start = m.last = glm::vec2{mp.x, mp.y};
    return true;
}

[[nodiscard]] glm::vec3 modalAxis()
{
    glm::vec3 e{0.f};
    e[q.modal.axis] = 1.f;
    return q.modal.local ? partAxes(q.modal.part) * e : e;
}

// X, Y or Z: the world's axis, again the key space's (local), again free.
void modalSetAxis(int a)
{
    Modal& m = q.modal;
    if (m.axis != a)
    {
        m.axis  = a;
        m.local = false;
    }
    else if (!m.local)
    {
        m.local = true;
    }
    else
    {
        m.axis  = -1;
        m.local = false;
    }
}

[[nodiscard]] bool typedValue(float& out)
{
    if (!q.modal.typed[0] || (q.modal.typed[0] == '-' && !q.modal.typed[1]))
    {
        return false;
    }
    out = static_cast<float>(Q_atof(q.modal.typed));
    return true;
}

// The part where the modal puts it now (from the mouse, or the typed number along the axis), previewed.
void modalApply(const glm::vec2& mouse, bool snap)
{
    Modal&         m   = q.modal;
    rigpose::Rigid now = m.startPart;
    glm::quat      turn{1.f, 0.f, 0.f, 0.f};
    float          typed     = 0.f;
    const bool     haveTyped = typedValue(typed);
    if (!m.rot)
    {
        glm::vec3 d{0.f};
        if (haveTyped)
        {
            d = (m.axis >= 0 ? modalAxis() : st.view.right) * typed;
        }
        else
        {
            glm::vec3 h0, h1;
            if (st.view.rayPlane(m.start, m.startPart.pos, st.view.fwd, h0) &&
                st.view.rayPlane(mouse, m.startPart.pos, st.view.fwd, h1))
            {
                d = h1 - h0;
            }
            if (m.axis >= 0)
            {
                const glm::vec3 a = modalAxis();
                float           s = glm::dot(d, a);
                s                 = snap ? za::floor(s + 0.5f) : s;
                d                 = a * s;
            }
            else if (snap)
            {
                const glm::quat ax = partAxes(m.part);
                d                  = ax * glm::floor(glm::inverse(ax) * d + glm::vec3{0.5f});
            }
        }
        now.pos += d;
    }
    else
    {
        const glm::vec3 a = m.axis >= 0 ? modalAxis() : -st.view.fwd;
        glm::vec2       c;
        if (project(m.startPart.pos, c))
        {
            const glm::vec2 a0 = m.last - c, a1 = mouse - c;
            if (glm::length(a0) >= 2.f && glm::length(a1) >= 2.f)
            {
                float d = za::atan2(-a1.y, a1.x) - za::atan2(-a0.y, a0.x);
                d       = d > pi ? d - 2.f * pi : d < -pi ? d + 2.f * pi : d;
                m.sweep += d * (glm::dot(a, st.view.fwd) < 0.f ? 1.f : -1.f);
                m.last = mouse;
            }
        }
        const float step = 15.f * deg;
        const float ang  = haveTyped ? typed * deg : snap ? za::floor(m.sweep / step + 0.5f) * step : m.sweep;
        now.rot          = glm::normalize(glm::angleAxis(ang, a) * m.startPart.rot);
        turn             = glm::angleAxis(ang, glm::inverse(bodyTurn()) * a);
    }
    posestudio::deskDrag(st.note, now, turn);
}

void modalEnd(bool keep)
{
    if (!q.modal.on)
    {
        return;
    }
    q.modal.on = false;
    posestudio::deskEnd(keep);
    if (!keep && !st.undo.empty())
    {
        st.undo.popBack(); // (its entry: the key as it was)
    }
    q.holdSince = host_framecount;
    say(keep ? "kept" : "cancelled");
}

// The modal's keys (axes, the typed number, confirm, cancel). Its mouse is qolModalMouse's.
void modalKeys()
{
    Modal&         m       = q.modal;
    const ImGuiKey axes[3] = {ImGuiKey_X, ImGuiKey_Y, ImGuiKey_Z};
    for (int a = 0; a < 3; a++)
    {
        if (ImGui::IsKeyPressed(axes[a], false))
        {
            modalSetAxis(a);
        }
    }
    const auto add = [&](char ch)
    {
        const int n = static_cast<int>(ZA_STRLEN(m.typed));
        if (n < static_cast<int>(sizeof(m.typed)) - 1)
        {
            m.typed[n]     = ch;
            m.typed[n + 1] = 0;
        }
    };
    for (int d = 0; d < 10; d++)
    {
        if (ImGui::IsKeyPressed(static_cast<ImGuiKey>(ImGuiKey_0 + d), false) ||
            ImGui::IsKeyPressed(static_cast<ImGuiKey>(ImGuiKey_Keypad0 + d), false))
        {
            add(static_cast<char>('0' + d));
        }
    }
    if (ImGui::IsKeyPressed(ImGuiKey_Period, false) || ImGui::IsKeyPressed(ImGuiKey_KeypadDecimal, false))
    {
        add('.');
    }
    if (ImGui::IsKeyPressed(ImGuiKey_Minus, false) || ImGui::IsKeyPressed(ImGuiKey_KeypadSubtract, false))
    {
        // (Blender's: the sign toggled)
        if (m.typed[0] == '-')
        {
            ZA_MEMMOVE(m.typed, m.typed + 1, sizeof(m.typed) - 1);
        }
        else
        {
            ZA_MEMMOVE(m.typed + 1, m.typed, sizeof(m.typed) - 1);
            m.typed[0]                   = '-';
            m.typed[sizeof(m.typed) - 1] = 0;
        }
    }
    if (ImGui::IsKeyPressed(ImGuiKey_Backspace, false))
    {
        const int n                = static_cast<int>(ZA_STRLEN(m.typed));
        m.typed[n > 0 ? n - 1 : 0] = 0;
    }
    if (ImGui::IsKeyPressed(ImGuiKey_Enter, false) || ImGui::IsKeyPressed(ImGuiKey_KeypadEnter, false))
    {
        modalApply(m.last, ImGui::GetIO().KeyCtrl);
        modalEnd(true);
    }
    else if (ImGui::IsKeyPressed(ImGuiKey_Escape, false))
    {
        modalEnd(false);
    }
}

// ---- Auto-Fix ----

// One round: the key put where its parts were drawn (the arm solve already brought each hand into reach and out of the
// body), each such hand a margin further towards its shoulder or out from the chest (level); its part (the weapon held,
// else the hand; the off hand on a second grip the right weapon). False: nothing to move.
bool fixStepOn(const posestudio::Note& n, int code, int pose)
{
    const agarms::Placed& P = n.placed;
    glm::vec3             move[14]{};
    bool                  any = false;
    for (int h = 0; h < 2; h++)
    {
        const int part = h == 1 && (P.held2 || n.t.second) ? 0 : P.on[h] ? h : 2 + h;
        glm::vec3 d{0.f};
        if (P.reach[h] > issueAt[0] * 0.5f)
        {
            const glm::vec3 toS = P.shoulder[h] - P.hand[h].pos;
            if (glm::length(toS) > 1e-3f)
            {
                d += glm::normalize(toS) * 0.3f; // (the part as drawn: in reach; a margin)
            }
        }
        if (P.pushed[h] > issueAt[1] * 0.5f)
        {
            glm::vec3 out = P.hand[h].pos - P.chest.pos;
            out.z         = 0.f;
            if (glm::length(out) > 1e-3f)
            {
                d += glm::normalize(out) * 0.5f; // (the part as drawn: out of the body; a margin)
            }
        }
        if (d != glm::vec3{0.f})
        {
            move[part] += d;
            any = true;
        }
    }
    if (!any)
    {
        return false;
    }
    const glm::quat yaw = glm::angleAxis(n.space.yawDeg * deg, glm::vec3{0.f, 0.f, 1.f});
    for (int part = 0; part < 4; part++)
    {
        rigpose::Rigid f;
        if (move[part] == glm::vec3{0.f} || !posestudio::deskPart(n, part, pose, f) ||
            !posestudio::deskBegin(n, part, code, pose))
        {
            continue;
        }
        f.pos += yaw * (move[part] * n.space.scale);
        posestudio::deskDrag(n, f, glm::quat{1.f, 0.f, 0.f, 0.f});
        posestudio::deskEnd(true);
    }
    return true;
}

bool fixStep()
{
    return noteFresh() && fixStepOn(st.note, curCode(), st.pdPose);
}

void fixStart()
{
    if (!subjectHoldsKey() || q.fixRound >= 0)
    {
        say("Auto-Fix: the Pose Keys tool on the subject's own key");
        return;
    }
    if (q.ghost.ab)
    {
        q.ghost.ab = false;
        agpose::clearPreview();
    }
    pushPoseUndo(agpose::editTarget(curCode()));
    q.fixRound     = 0;
    q.fixWait      = 0;
    q.fixReport[0] = 0;
}

void fixTick()
{
    if (q.fixRound < 0)
    {
        return;
    }
    if (!subjectHoldsKey())
    {
        q.fixRound = -1;
        say("Auto-Fix stopped: the subject no longer holds the key");
        return;
    }
    if (++q.fixWait < settleFrames)
    {
        return;
    }
    q.fixWait = 0;
    float          worst[numIssues];
    const unsigned flags = rigstudioQolMeasure(st.note, worst, true);
    if (q.fixRound >= fixRounds || !(flags & (IssueReach | IssuePushed)) || !fixStep())
    {
        q_snprintf(q.fixReport,
                   sizeof(q.fixReport),
                   "Auto-Fix: %d round%s; reach short %.2f, in the body %.2f%s",
                   q.fixRound,
                   q.fixRound == 1 ? "" : "s",
                   static_cast<double>(worst[0]),
                   static_cast<double>(worst[1]),
                   flags & (IssueReach | IssuePushed) ? " (not all fixed: a starting point)" : "");
        say(q.fixReport);
        Con_Printf("rigqol: %s\n", q.fixReport);
        q.fixRound = -1;
        return;
    }
    q.fixRound++;
}

// ---- The ghost ----

[[nodiscard]] bool ghostKeyOf(int source, agpose::Key& out)
{
    const int code = curCode();
    switch (source)
    {
        case 0:
            out = agpose::shippedValue(code);
            return true;
        case 1:
            for (za::SizeT i = st.undo.size(); i-- > 0;)
            {
                if (st.undo[i].poseCode == agpose::editTarget(code))
                {
                    out = st.undo[i].poseKey;
                    return true;
                }
            }
            say("no edit of this key to go back to: the ghost is the key now");
            out = agpose::value(code);
            return true;
        case 2:
            if (agpose::isStrike(st.pdPose) && st.pdPhase > 0)
            {
                out = agpose::value(agpose::code(st.pdKind, st.pdClass, st.pdPose, st.pdPhase - 1));
            }
            else
            {
                out = agpose::value(
                    agpose::code(st.pdKind, st.pdClass, st.pdPose == agpose::Aim ? agpose::Carry : agpose::Aim, 0));
            }
            return true;
        default:
            out = agpose::value(agpose::code(q.ghost.otherKind, st.pdClass, st.pdPose, keyPhase()));
            return true;
    }
}

void ghostCapture()
{
    if (!subjectHoldsKey() || st.dragging || q.modal.on || alignBusy())
    {
        say("Ghost: the Pose Keys tool on the subject's own key, nothing being dragged");
        return;
    }
    Ghost& g = q.ghost;
    if (!ghostKeyOf(g.source, g.key))
    {
        return;
    }
    g.code    = agpose::editTarget(curCode());
    g.capture = captureFrames;
    g.have    = false;
    g.on      = true;
}

void ghostTick()
{
    Ghost&    g    = q.ghost;
    const int code = agpose::editTarget(curCode());
    if (g.capture > 0)
    {
        if (!subjectHoldsKey() || code != g.code)
        {
            g.capture = 0;
            agpose::clearPreview();
            return;
        }
        agpose::setPreview(g.code, g.key);
        if (--g.capture == 0)
        {
            g.note = st.note;
            g.have = true;
            agpose::clearPreview();
            q.holdSince = host_framecount;
        }
        return;
    }
    const bool show = g.ab && g.have && code == g.code && subjectHoldsKey() && !st.dragging && !q.modal.on && q.fixRound < 0;
    if (show)
    {
        agpose::setPreview(g.code, g.key);
        g.previewing = true;
    }
    else if (g.previewing)
    {
        g.previewing = false;
        g.ab         = false;
        agpose::clearPreview();
    }
}

void drawSkeleton(ImDrawList* dl, const posestudio::Note& n, const glm::vec4& c)
{
    const agarms::Placed& P    = n.placed;
    const auto            line = [&](const glm::vec3& a, const glm::vec3& b, float w)
    {
        glm::vec2 sa, sb;
        if (project(worldOf(n, a), sa) && project(worldOf(n, b), sb))
        {
            dl->AddLine(ImVec2{sa.x, sa.y}, ImVec2{sb.x, sb.y}, col(c), w);
        }
    };
    line(P.shoulder[0], P.shoulder[1], 2.f);
    line((P.shoulder[0] + P.shoulder[1]) * 0.5f, P.chest.pos, 2.f);
    for (int h = 0; h < 2; h++)
    {
        line(P.shoulder[h], P.elbow[h], 3.f);
        line(P.elbow[h], P.hand[h].pos, 3.f);
        if (P.on[h])
        {
            line(P.weapon[h].pos, P.weapon[h].pos + glm::normalize(P.weapon[h].rot) * glm::vec3{16.f, 0.f, 0.f}, 2.f);
        }
        glm::vec2 s;
        if (project(worldOf(n, P.hand[h].pos), s))
        {
            dl->AddCircleFilled(ImVec2{s.x, s.y}, 3.5f, col(c), 10);
        }
    }
}

// ---- Named snapshots (quakevr/rigstudio_snapshots.txt: a line each, name, poses, grips, stretch tab-separated) ----

[[nodiscard]] const char* setsPath()
{
    return va("%s/rigstudio_snapshots.txt", com_gamedir);
}

void readSets()
{
    q.setsRead = true;
    q.sets.clear();
    za::String text;
    if (!files::readText(setsPath(), text))
    {
        return;
    }
    files::forLines(za::StringView{text.cStr()},
                    [](za::StringView line)
    {
        NamedSet s;
        int      field = 0;
        files::forPieces(line,
                         '\t',
                         [&](za::StringView piece)
        {
            za::String v{piece};
            (field == 0 ? s.name : field == 1 ? s.poses : field == 2 ? s.grips : s.stretch) = v;
            field++;
        });
        if (field >= 1 && !s.name.empty())
        {
            q.sets.pushBack(s);
        }
    });
}

void writeSets()
{
    za::String text;
    for (const NamedSet& s : q.sets)
    {
        text += s.name;
        text += "\t";
        text += s.poses;
        text += "\t";
        text += s.grips;
        text += "\t";
        text += s.stretch;
        text += "\n";
    }
    if (!files::writeText(setsPath(), za::StringView{text.cStr()}))
    {
        say("snapshots: could not write the file");
    }
}

void saveSet(const char* name)
{
    if (!q.setsRead)
    {
        readSets();
    }
    NamedSet s;
    s.name    = za::String{name};
    s.poses   = za::String{vr_agrunt_poses.string ? vr_agrunt_poses.string : ""};
    s.grips   = za::String{vr_agrunt_grips.string ? vr_agrunt_grips.string : ""};
    s.stretch = za::String{vr_agrunt_ik_stretch.string ? vr_agrunt_ik_stretch.string : ""};
    for (NamedSet& o : q.sets)
    {
        if (!ZA_STRCMP(o.name.cStr(), name))
        {
            o = s;
            writeSets();
            say(va("snapshot \"%s\" overwritten", name));
            return;
        }
    }
    q.sets.pushBack(s);
    writeSets();
    say(va("snapshot \"%s\" saved", name));
}

bool restoreSet(const char* name)
{
    if (!q.setsRead)
    {
        readSets();
    }
    for (const NamedSet& s : q.sets)
    {
        if (!ZA_STRCMP(s.name.cStr(), name))
        {
            pushSetUndo(va("snapshot \"%s\" restored", name));
            Cvar_SetQuick(&vr_agrunt_poses, s.poses.cStr());
            Cvar_SetQuick(&vr_agrunt_grips, s.grips.cStr());
            Cvar_SetQuick(&vr_agrunt_ik_stretch, s.stretch.cStr());
            say(va("snapshot \"%s\" restored (Ctrl+Z: back)", name));
            return true;
        }
    }
    say(va("no snapshot \"%s\"", name));
    return false;
}

bool dropSet(const char* name)
{
    for (za::SizeT i = 0; i < q.sets.size(); i++)
    {
        if (!ZA_STRCMP(q.sets[i].name.cStr(), name))
        {
            q.sets.erase(q.sets.data() + i);
            writeSets();
            return true;
        }
    }
    return false;
}

// ---- The views ----

void applyWorld()
{
    cvar_t* w = Cvar_FindVar("r_drawworld");
    if (!w)
    {
        return;
    }
    const bool hide = st.open && (q.isolate || q.ortho);
    if (hide && !q.keptWorld)
    {
        q.keepWorld = w->value;
        q.keptWorld = true;
    }
    if (hide && w->value != 0.f)
    {
        Cvar_SetValueQuick(w, 0.f);
    }
    else if (!hide && q.keptWorld)
    {
        Cvar_SetValueQuick(w, q.keepWorld);
        q.keptWorld = false;
    }
}

void setOrtho(bool on)
{
    q.ortho           = on;
    vid.recalc_refdef = 1;
    applyWorld();
}

// Frame the picked Pose Keys part (zoomed to it), else the selection (frameSelection).
bool framePart()
{
    rigpose::Rigid f;
    if (st.tool != Tool::PoseKeys || !posePart(st.pdPart, f))
    {
        return false;
    }
    st.cam.focus = f.pos;
    st.cam.dist  = 40.f;
    return true;
}

// ---- The windows ----

void problemsWindow()
{
    if (!q.showProblems)
    {
        return;
    }
    ImGui::SetNextWindowSize(ImVec2{460.f, 380.f}, ImGuiCond_FirstUseEver);
    if (!ImGui::Begin("Problems", &q.showProblems))
    {
        ImGui::End();
        return;
    }
    ImGui::TextWrapped(
        "Every key (kind, class, pose) with an issue in the arms as solved: a hand out of reach, a hand in the body, "
        "a wrist or elbow at its limit, the off hand off its grip, the aim off target, the barrel through the head. "
        "The subject's key (and the Compare grid's) refresh live; Scan All holds every key on every kind.");
    if (q.scanning)
    {
        ImGui::Text("scanning %s... (%d keys measured)", agpose::classTitle(agpose::classOrder[q.scanClassI]), q.scanCount);
        if (ImGui::Button("Stop"))
        {
            scanEnd();
        }
    }
    else
    {
        if (ImGui::Button("Scan All"))
        {
            scanStart(-1);
        }
        ImGui::SameLine();
        if (ImGui::Button("Scan This Class"))
        {
            scanStart(st.pdClass);
        }
        ImGui::SameLine();
        if (ImGui::Button("Clear"))
        {
            q.rows.clear();
        }
    }
    if (ImGui::Button("Auto-Fix This Key"))
    {
        fixStart();
    }
    helpMarker(
        "Moves the key's hands (their weapons) the least it takes for each to reach its goal and to stay out of the body, "
        "a few rounds, each settled: a starting point, one undo step (Ctrl+Z).");
    if (q.fixReport[0])
    {
        ImGui::TextWrapped("%s", q.fixReport);
    }
    ImGui::Separator();
    if (ImGui::BeginTable("problems", 3, ImGuiTableFlags_RowBg | ImGuiTableFlags_ScrollY | ImGuiTableFlags_Resizable))
    {
        ImGui::TableSetupColumn("Key", ImGuiTableColumnFlags_WidthFixed, 190.f);
        ImGui::TableSetupColumn("Issues");
        ImGui::TableSetupColumn("", ImGuiTableColumnFlags_WidthFixed, 44.f);
        ImGui::TableHeadersRow();
        char text[256];
        for (za::SizeT i = 0; i < q.rows.size(); i++)
        {
            const Row r = q.rows[i];
            ImGui::TableNextRow();
            ImGui::TableNextColumn();
            ImGui::Text("%s %s %s%s%s",
                        agpose::kindTitle(r.kind),
                        agpose::classTitle(r.klass),
                        agpose::poseName(r.klass, r.pose),
                        agpose::isStrike(r.pose) ? " " : "",
                        agpose::isStrike(r.pose) ? agpose::phaseName(r.pose, r.phase) : "");
            ImGui::TableNextColumn();
            describe(r, text, sizeof(text));
            ImGui::TextWrapped("%s%s", text, r.live ? " (live)" : "");
            ImGui::TableNextColumn();
            ImGui::PushID(static_cast<int>(i));
            if (ImGui::SmallButton("Go"))
            {
                jumpTo(r.kind, r.klass, r.pose, r.phase);
            }
            ImGui::PopID();
        }
        ImGui::EndTable();
    }
    if (q.rows.empty())
    {
        ImGui::TextDisabled(q.scanning ? "(none yet)" : "(none found)");
    }
    ImGui::End();
}

void compareWindow()
{
    if (!q.showCompare)
    {
        return;
    }
    ImGui::SetNextWindowSize(ImVec2{320.f, 220.f}, ImGuiCond_FirstUseEver);
    if (!ImGui::Begin("Compare", &q.showCompare))
    {
        ImGui::End();
        return;
    }
    if (ImGui::Checkbox("Every Kind Beside the Subject", &q.grid) && !q.grid)
    {
        q.scanning = false;
    }
    helpMarker(
        "Every other armed kind stands in a row beside the subject, each holding the Pose Studio Data's class (its most "
        "common weapon), held in the same key while the Pose Keys tool is on: an edit of the key shows on all of them "
        "that share it at once. Each is labelled with its kind and its issues.");
    for (int i = 0; i < q.gridCount; i++)
    {
        const GridEnt& g = q.g[i];
        ImGui::BulletText("%s: %s", toolgun::armed::kindName(g.tkind), g.klass < 0 ? "(waiting)" : agpose::classTitle(g.klass));
    }
    ImGui::End();
}

void ghostWindow()
{
    if (!q.showGhost)
    {
        return;
    }
    ImGui::SetNextWindowSize(ImVec2{320.f, 200.f}, ImGuiCond_FirstUseEver);
    if (!ImGui::Begin("Ghost", &q.showGhost))
    {
        ImGui::End();
        return;
    }
    Ghost&      g         = q.ghost;
    const char* sources[] = {"Shipped Default", "Before Last Edit", "Previous Key", "Another Kind"};
    ImGui::Combo("Source", &g.source, sources, 4);
    if (g.source == 3)
    {
        if (ImGui::BeginCombo("Kind", agpose::kindTitle(g.otherKind)))
        {
            for (int k = 0; k < agpose::numKinds; k++)
            {
                if (ImGui::Selectable(agpose::kindTitle(k), g.otherKind == k))
                {
                    g.otherKind = k;
                }
            }
            ImGui::EndCombo();
        }
    }
    if (ImGui::Button("Capture"))
    {
        ghostCapture();
    }
    ImGui::SameLine();
    ImGui::Checkbox("Show", &g.on);
    ImGui::SameLine();
    if (ImGui::Checkbox("A/B (J)", &g.ab) && !g.have)
    {
        g.ab = false;
    }
    helpMarker(
        "Capture: the source's key shown on the subject for a moment, its arms kept as a faint skeleton drawn over the "
        "subject (the key now stays the key). A/B (J): the subject shows the ghost's key instead of its own while on.");
    ImGui::TextDisabled(
        g.have ? (g.code == agpose::editTarget(curCode()) ? "ghost of this key" : "ghost of another key (hidden)")
               : "no ghost");
    ImGui::End();
}

void historyWindow()
{
    if (!q.showHistory)
    {
        return;
    }
    ImGui::SetNextWindowSize(ImVec2{280.f, 300.f}, ImGuiCond_FirstUseEver);
    if (!ImGui::Begin("Undo History", &q.showHistory))
    {
        ImGui::End();
        return;
    }
    ImGui::TextDisabled("this session's edits, the newest first");
    int undoTo = -1, redoTo = -1;
    for (za::SizeT i = st.redo.size(); i-- > 0;)
    {
        ImGui::PushID(static_cast<int>(1000 + i));
        if (ImGui::Selectable(va("  (undone) %s", st.redo[i].what.cStr())))
        {
            redoTo = static_cast<int>(st.redo.size() - i);
        }
        ImGui::PopID();
    }
    ImGui::Selectable("> now", true);
    for (za::SizeT i = st.undo.size(); i-- > 0;)
    {
        ImGui::PushID(static_cast<int>(i));
        if (ImGui::Selectable(st.undo[i].what.cStr()))
        {
            undoTo = static_cast<int>(st.undo.size() - i);
        }
        ImGui::PopID();
    }
    for (int n = 0; n < undoTo; n++)
    {
        undo();
    }
    for (int n = 0; n < redoTo; n++)
    {
        redo();
    }
    ImGui::End();
}

void snapsWindow()
{
    if (!q.showSnaps)
    {
        return;
    }
    if (!q.setsRead)
    {
        readSets();
    }
    ImGui::SetNextWindowSize(ImVec2{320.f, 260.f}, ImGuiCond_FirstUseEver);
    if (!ImGui::Begin("Snapshots", &q.showSnaps))
    {
        ImGui::End();
        return;
    }
    ImGui::TextWrapped(
        "Every pose key, grip and IK stretch saved under a name (quakevr/rigstudio_snapshots.txt), put back at once "
        "(one undo step).");
    ImGui::InputText("Name", q.setName, sizeof(q.setName));
    ImGui::SameLine();
    if (ImGui::Button("Save") && q.setName[0])
    {
        saveSet(q.setName);
    }
    const char* restore = nullptr;
    const char* drop    = nullptr;
    for (za::SizeT i = 0; i < q.sets.size(); i++)
    {
        ImGui::PushID(static_cast<int>(i));
        ImGui::TextUnformatted(q.sets[i].name.cStr());
        ImGui::SameLine(200.f);
        if (ImGui::SmallButton("Restore"))
        {
            restore = q.sets[i].name.cStr();
        }
        ImGui::SameLine();
        if (ImGui::SmallButton("Forget"))
        {
            drop = q.sets[i].name.cStr();
        }
        ImGui::PopID();
    }
    if (restore)
    {
        const za::String n{restore};
        (void)restoreSet(n.cStr());
    }
    else if (drop)
    {
        const za::String n{drop};
        (void)dropSet(n.cStr());
    }
    ImGui::End();
}

// ---- vr_rigstudio_test_qol ----

void tcheck(const char* what, bool ok, const char* text)
{
    Con_Printf("rigstudio_qol: %s: %s: %s\n", what, text, ok ? "PASS" : "FAIL");
    q.t.c.check(ok);
}

void tend()
{
    q.t.phase = -1;
    q.t.c.verdict("rigstudio_qol");
}

[[nodiscard]] bool sameKey(const agpose::Key& a, int code)
{
    const agpose::Key b = agpose::value(code);
    return !ZA_MEMCMP(&a, &b, sizeof(agpose::Key));
}

[[nodiscard]] float keyDist(const agpose::Key& a, const agpose::Key& b, int part)
{
    return glm::length(a.v[part] - b.v[part]);
}

[[nodiscard]] glm::quat turnOf(const glm::vec3& v)
{
    const float l = glm::length(v);
    return l < 1e-5f ? glm::quat{1.f, 0.f, 0.f, 0.f} : glm::angleAxis(l * deg, v / l);
}

[[nodiscard]] float turnDegrees(const glm::quat& a, const glm::quat& b)
{
    const glm::quat d = glm::normalize(b * glm::inverse(a));
    return 2.f * za::atan2(glm::length(glm::vec3{d.x, d.y, d.z}), za::abs(d.w)) / deg;
}

// The overlay's arm joints against the drawn model's (Pose Keys: the bones from the game's own pose).
void checkOverlay(char* text, int size, bool& ok)
{
    ok                          = false;
    const agarms::Placed& P     = st.note.placed;
    float                 worst = 0.f;
    int                   n     = 0;
    for (int s = 0; s < 2; s++)
    {
        glm::vec3 sh, el, ha;
        if (!hitreact::drawnArm(st.subject, s, sh, el, ha))
        {
            continue;
        }
        // (the overlay's elbow: the bone nearest the solved elbow among the posed pivots)
        float best = 1e9f;
        for (int b = 0; b < st.numBones; b++)
        {
            best = za::min(best, glm::length(toWorld(rigpose::apply(st.F[b], st.pivots[b])) - el));
        }
        worst = za::max(worst, best);
        n++;
    }
    (void)P;
    rigpose::Rigid F[maxBones];
    const bool     drawnOk = drawnSkeleton(F);
    q_snprintf(text,
               static_cast<size_t>(size),
               "%d arms, the overlay's nearest joint to each drawn elbow %.2f units off (drawn skeleton %s)",
               n,
               static_cast<double>(worst),
               drawnOk ? "kept" : "none");
    ok = n == 2 && worst < 1.f;
}

void testTick()
{
    RigstudioQolTest& t = q.t;
    if (t.phase < 0)
    {
        return;
    }
    char text[300];
    if (++t.total > 72 * 240)
    {
        tcheck("the test", false, "timed out");
        tend();
        return;
    }
    if (t.wait > 0)
    {
        t.wait--;
        return;
    }
    switch (t.phase)
    {
        case 0: // the subject a shotgun grunt, the Pose Keys tool in Aim
            if (!noteFresh() || st.subjClass != agpose::Gun || st.subjKind != 0)
            {
                return;
            }
            st.tool         = Tool::PoseKeys;
            st.pdFollow     = true;
            st.aim.selected = false;
            st.pdPose       = agpose::Aim;
            st.pdPart       = 0;
            t.wait          = 40;
            t.phase         = 1;
            return;
        case 1: // the overlay follows the pose (his 11-30 words): its joints on the drawn arms
        {
            bool ok = false;
            checkOverlay(text, sizeof(text), ok);
            tcheck("Pose Keys overlay on the drawn arms", ok, text);
            t.code     = agpose::editTarget(curCode());
            t.key0     = agpose::value(t.code);
            t.undoSize = static_cast<int>(st.undo.size());
            // G, X twice (local: the key's forward), 2.5 typed, Enter
            const bool began = modalBegin(false);
            modalSetAxis(0);
            modalSetAxis(0);
            q_strlcpy(q.modal.typed, "2.5", sizeof(q.modal.typed));
            modalApply(q.modal.start, false);
            modalEnd(true);
            const agpose::Key k = agpose::value(t.code);
            const glm::vec3   d = k.v[agpose::RPos] - t.key0.v[agpose::RPos];
            q_snprintf(text,
                       sizeof(text),
                       "began %d, Right Place moved %.3f %.3f %.3f",
                       began ? 1 : 0,
                       static_cast<double>(d.x),
                       static_cast<double>(d.y),
                       static_cast<double>(d.z));
            tcheck("G X X 2.5: the key 2.5 forward", began && glm::length(d - glm::vec3{2.5f, 0.f, 0.f}) < 0.06f, text);
            tcheck("one undo step",
                   static_cast<int>(st.undo.size()) == t.undoSize + 1,
                   va("%d -> %d", t.undoSize, static_cast<int>(st.undo.size())));
            undo();
            tcheck("undone exactly", sameKey(t.key0, t.code), "Right Place as before");
            redo();
            tcheck("redone", keyDist(agpose::value(t.code), k, agpose::RPos) < 1e-4f, "Right Place moved again");
            undo();
            // G, Z, 3, Esc: nothing changed, no undo entry
            (void)modalBegin(false);
            modalSetAxis(2);
            q_strlcpy(q.modal.typed, "3", sizeof(q.modal.typed));
            modalApply(q.modal.start, false);
            modalEnd(false);
            tcheck("G Z 3 Esc: cancelled",
                   sameKey(t.key0, t.code) && static_cast<int>(st.undo.size()) == t.undoSize,
                   va("undo entries %d (were %d)", static_cast<int>(st.undo.size()), t.undoSize));
            t.wait  = settleFrames;
            t.phase = 2;
            return;
        }
        case 2: // R, Z local, 20 typed: the weapon's turn 20 degrees
        {
            const bool began = modalBegin(true);
            modalSetAxis(2);
            modalSetAxis(2);
            q_strlcpy(q.modal.typed, "20", sizeof(q.modal.typed));
            modalApply(q.modal.start, false);
            modalEnd(true);
            const float a = turnDegrees(turnOf(t.key0.v[agpose::RTurn]), turnOf(agpose::value(t.code).v[agpose::RTurn]));
            q_snprintf(text, sizeof(text), "began %d, Right Turn turned %.2f deg", began ? 1 : 0, static_cast<double>(a));
            tcheck("R Z Z 20: the weapon turned 20 degrees", began && za::abs(a - 20.f) < 0.3f, text);
            undo();
            // A nudge: Alt+Up's half unit up
            (void)nudge(glm::vec3{0.f, 0.f, 0.5f});
            const glm::vec3 d = agpose::value(t.code).v[agpose::RPos] - t.key0.v[agpose::RPos];
            q_snprintf(text,
                       sizeof(text),
                       "Right Place moved %.3f %.3f %.3f",
                       static_cast<double>(d.x),
                       static_cast<double>(d.y),
                       static_cast<double>(d.z));
            tcheck("nudge up 0.5", glm::length(d - glm::vec3{0.f, 0.f, 0.5f}) < 0.06f, text);
            undo();
            tcheck("nudge undone", sameKey(t.key0, t.code), "as before");
            // The key steps
            stepKey(1);
            const int p1 = st.pdPose, ph1 = st.pdPhase;
            stepKey(-1);
            tcheck("step key on and back",
                   (p1 != agpose::Aim || ph1 != 0) && st.pdPose == agpose::Aim && st.pdPhase == 0,
                   va("on: %s %d, back: %s", agpose::poseName(st.pdClass, p1), ph1, agpose::poseName(st.pdClass, st.pdPose)));
            // Snapshots: saved, the key changed, restored, undone
            saveSet("rigqol_test");
            agpose::Key k = t.key0;
            k.v[agpose::RPos].x += 3.f;
            agpose::set(t.code, k);
            (void)restoreSet("rigqol_test");
            tcheck("snapshot restored", sameKey(t.key0, t.code), "the key as saved");
            undo();
            tcheck("snapshot restore undone", keyDist(agpose::value(t.code), k, agpose::RPos) < 1e-4f, "the changed key back");
            agpose::set(t.code, t.key0);
            (void)dropSet("rigqol_test");
            // The ghost: the shipped key with the key 6 forward
            k = agpose::shippedValue(t.code);
            k.v[agpose::RPos].x += 6.f;
            agpose::set(t.code, k);
            q.ghost.source = 0;
            t.wait         = settleFrames;
            t.phase        = 3;
            return;
        }
        case 3:
            t.pos0 = st.note.placed.weapon[0].pos;
            ghostCapture();
            t.phase = 4;
            return;
        case 4:
            if (q.ghost.capture > 0)
            {
                return;
            }
            {
                const float d = glm::length(q.ghost.note.placed.weapon[0].pos - t.pos0);
                q_snprintf(text,
                           sizeof(text),
                           "have %d, its gun %.2f units from the subject's",
                           q.ghost.have ? 1 : 0,
                           static_cast<double>(d));
                tcheck("ghost of the shipped key captured", q.ghost.have && d > 3.f, text);
                q.ghost.ab = true;
                t.wait     = settleFrames;
                t.phase    = 5;
            }
            return;
        case 5:
        {
            const float d = glm::length(st.note.placed.weapon[0].pos - q.ghost.note.placed.weapon[0].pos);
            tcheck("A/B: the subject shows the ghost's key",
                   d < 0.5f,
                   va("its gun %.2f units from the ghost's", static_cast<double>(d)));
            q.ghost.ab = false;
            t.wait     = settleFrames;
            t.phase    = 6;
            return;
        }
        case 6:
        {
            const float d = glm::length(st.note.placed.weapon[0].pos - t.pos0);
            tcheck("A/B off: back to the key", d < 0.5f, va("its gun %.2f units from before", static_cast<double>(d)));
            // An unreachable key: the gun 30 forward
            agpose::Key k = t.key0;
            k.v[agpose::RPos].x += 30.f;
            agpose::set(t.code, k);
            q.holdSince = host_framecount;
            t.wait      = settleFrames * 2;
            t.phase     = 7;
            return;
        }
        case 7:
        {
            const Row* r      = rowOf(st.subjKind, st.subjClass, agpose::Aim, 0);
            char       d[200] = "none";
            if (r)
            {
                describe(*r, d, sizeof(d));
            }
            tcheck("Problems: the pushed-out key listed live", r && (r->flags & IssueReach) && r->live, d);
            t.undoSize = static_cast<int>(st.undo.size());
            fixStart();
            t.phase = 8;
            return;
        }
        case 8:
        {
            if (q.fixRound >= 0)
            {
                return;
            }
            const agpose::Key k     = agpose::value(t.code);
            const float       moved = k.v[agpose::RPos].x - t.key0.v[agpose::RPos].x;
            q_snprintf(text,
                       sizeof(text),
                       "%s; the key now %.2f forward of before (was 30)",
                       q.fixReport,
                       static_cast<double>(moved));
            const Row* fr = rowOf(st.subjKind, st.subjClass, agpose::Aim, 0); // (Auto-Fix's own issues gone; a grip's may stay)
            tcheck("Auto-Fix: in reach, the least move",
                   !(fr && (fr->flags & (IssueReach | IssuePushed))) && moved < 30.f && moved > 5.f &&
                       st.note.placed.reach[0] < issueAt[0] + 0.1f,
                   text);
            undo();
            tcheck("Auto-Fix one undo step",
                   za::abs(agpose::value(t.code).v[agpose::RPos].x - t.key0.v[agpose::RPos].x - 30.f) < 0.011f &&
                       static_cast<int>(st.undo.size()) == t.undoSize,
                   "the key 30 forward again");
            agpose::set(t.code, t.key0);
            // Views: ortho, isolate, the part framed
            t.fov0 = r_refdef.fov_x;
            setOrtho(true);
            q.isolate = false;
            t.wait    = 4;
            t.phase   = 9;
            return;
        }
        case 9:
        {
            cvar_t* w = Cvar_FindVar("r_drawworld");
            q_snprintf(text,
                       sizeof(text),
                       "fov %.1f (was %.1f), r_drawworld %.0f",
                       static_cast<double>(r_refdef.fov_x),
                       static_cast<double>(t.fov0),
                       static_cast<double>(w ? w->value : -1.f));
            tcheck("ortho on: narrow, the room hidden", r_refdef.fov_x < 15.f && w && w->value == 0.f, text);
            setOrtho(false);
            t.wait  = 4;
            t.phase = 10;
            return;
        }
        case 10:
        {
            cvar_t* w = Cvar_FindVar("r_drawworld");
            tcheck("ortho off: as before",
                   za::abs(r_refdef.fov_x - t.fov0) < 0.5f && w && w->value != 0.f,
                   va("fov %.1f, r_drawworld %.0f",
                      static_cast<double>(r_refdef.fov_x),
                      static_cast<double>(w ? w->value : -1.f)));
            rigpose::Rigid f;
            const bool     framed = posePart(0, f) && framePart();
            tcheck("frame the picked part",
                   framed && glm::length(st.cam.focus - f.pos) < 0.01f && st.cam.dist <= 40.f,
                   "the focus on the right weapon");
            // The class picker: a pistol
            st.pdClass = agpose::Pistol;
            (void)equip(0, agpose::Pistol);
            t.wait  = 0;
            t.phase = 11;
            return;
        }
        case 11:
            if (st.subjClass != agpose::Pistol || st.subjKind != 0 || !noteFresh())
            {
                if (++t.wait > 900)
                {
                    tcheck("Class: Pistol equips a pistol", false, va("the subject's class %d", st.subjClass));
                    tend();
                }
                return;
            }
            tcheck("Class: Pistol equips the nail pistol",
                   st.choice.weapon == 29,
                   va("weapon %d (%s)", st.choice.weapon, toolgun::armed::codeName(st.choice.weapon)));
            stepClass(-1); // (back to the rifle: the shotgun)
            t.wait  = 0;
            t.phase = 12;
            return;
        case 12:
            if (st.subjClass != agpose::Gun || !noteFresh())
            {
                if (++t.wait > 900)
                {
                    tcheck("step class back to Rifle", false, va("the subject's class %d", st.subjClass));
                    tend();
                }
                return;
            }
            tcheck("step class back: Rifle, the shotgun", st.choice.weapon == 4, va("weapon %d", st.choice.weapon));
            // The Compare grid and a scan of the rifle's keys
            q.grid = true;
            scanStart(agpose::Gun);
            t.phase = 13;
            return;
        case 13:
            if (q.scanning)
            {
                return;
            }
            {
                int kinds = 0, rifles = 0;
                for (int i = 0; i < q.gridCount; i++)
                {
                    kinds += q.g[i].kind >= 0 ? 1 : 0;
                    rifles += q.g[i].klass == agpose::Gun ? 1 : 0;
                }
                q_snprintf(text,
                           sizeof(text),
                           "%d humanoids, %d told their kind, %d holding a rifle; %d keys measured, %d rows",
                           q.gridCount,
                           kinds,
                           rifles,
                           q.scanCount,
                           static_cast<int>(q.rows.size()));
                tcheck("Compare grid and scan",
                       q.gridCount >= 4 && rifles == q.gridCount && q.scanCount >= q.gridCount * 4,
                       text);
                if (!q.rows.empty())
                {
                    const Row r = q.rows[0];
                    jumpTo(r.kind, r.klass, r.pose, r.phase);
                    q.t.code = r.kind * 1000 + r.pose * 10 + r.phase;
                }
                q.grid  = false;
                t.wait  = 0;
                t.phase = 14;
            }
            return;
        case 14:
            if (q.jumpPose >= 0)
            {
                return;
            }
            if (q.rows.empty())
            {
                tcheck("jump to a row", true, "(no rows: nothing to jump to)");
            }
            else
            {
                tcheck("jump to a row",
                       st.pdKind == t.code / 1000 && st.pdPose == (t.code / 10) % 100,
                       va("now %s %s", agpose::kindTitle(st.pdKind), agpose::poseName(st.pdClass, st.pdPose)));
            }
            tcheck("the grid gone", q.gridCount == 0, va("%d left", q.gridCount));
            tcheck("the key put back", sameKey(t.key0, agpose::code(0, agpose::Gun, agpose::Aim, 0)), "Aim as it was");
            tend();
            return;
        default:
            tend();
            return;
    }
}

void rigstudioQolTest_f()
{
    if (!st.open)
    {
        Con_Printf("rigstudio_qol: the studio is not open (vr_rigstudio monster_vr_grunt 4)\n");
        return;
    }
    q.t       = RigstudioQolTest{};
    q.t.phase = 0;
}

// ---- vr_rigstudio_test_classes (rigspear): every kind's every Class picker entry gives its weapon and the subject is
// posed in it, or says why not (the kind holds no weapon of the class). His words 2026-12-01: "Pole Weapon (Spear)"
// said the humanoid held none, yet the Subject menu's spear posed it so.

struct ClassTest
{
    int            phase{-1}; // -1 off; 0 the next entry; 1 waiting for the subject posed in it
    int            tk{0}, ci{0};
    int            wait{0}, total{0};
    testkit::Tally c;
};
ClassTest ct; // seat-shared: the Rig Studio is one flat-screen window

void classTestEnd()
{
    ct.phase = -1;
    ct.c.verdict("rigstudio_classes");
}

void classTestTick()
{
    if (ct.phase < 0)
    {
        return;
    }
    if (++ct.total > 72 * 600)
    {
        Con_Printf("rigstudio_classes: the test: timed out: FAIL\n");
        ct.c.check(false);
        classTestEnd();
        return;
    }
    const int   klass    = agpose::classOrder[ct.ci];
    const char* kindName = toolgun::armed::kindName(ct.tk);
    if (ct.phase == 0)
    {
        if (ct.tk >= toolgun::armed::kindCount())
        {
            classTestEnd();
            return;
        }
        int        c1 = 0, c2 = 0;
        const bool has = weaponsFor(ct.tk, klass, c1, c2);
        // (the spear: every kind holding it gives it to the Pole class; his report)
        const bool spear = toolgun::armed::fits(ct.tk, 106) != 0;
        if (klass == agpose::Pole && spear && !has)
        {
            Con_Printf("rigstudio_classes: %s %s: holds the spear, the picker gives none: FAIL\n",
                       kindName,
                       agpose::classTitle(klass));
            ct.c.check(false);
        }
        st.pdKind  = ct.tk;
        st.pdClass = klass;
        if (!equip(ct.tk, klass))
        {
            // (why: equip said it; a class the kind holds nothing of is no fault)
            Con_Printf("rigstudio_classes: %s %s: none to hold (%s): %s\n",
                       kindName,
                       agpose::classTitle(klass),
                       klass == agpose::Pole && spear ? "it holds the spear" : "no weapon of the class",
                       has ? "FAIL" : "PASS");
            ct.c.check(!has);
            ct.ci++;
            ct.tk += ct.ci >= agpose::numClassOrder ? 1 : 0;
            ct.ci %= agpose::numClassOrder;
            return;
        }
        ct.phase = 1;
        ct.wait  = 0;
        return;
    }
    // (posed: QC's class of the subject now standing, as its pose came)
    if (st.subjKind == ct.tk && st.subjClass == klass && noteFresh())
    {
        Con_Printf("rigstudio_classes: %s %s: holds %s, posed %s: PASS\n",
                   kindName,
                   agpose::classTitle(klass),
                   toolgun::armed::codeName(st.choice.weapon),
                   agpose::classTitle(st.subjClass));
        ct.c.check(true);
    }
    else if (++ct.wait > 240)
    {
        Con_Printf("rigstudio_classes: %s %s: holds %s, posed %s: FAIL\n",
                   kindName,
                   agpose::classTitle(klass),
                   toolgun::armed::codeName(st.choice.weapon),
                   st.subjClass < 0 ? "(none)" : agpose::classTitle(st.subjClass));
        ct.c.check(false);
    }
    else
    {
        return;
    }
    ct.phase = 0;
    ct.ci++;
    ct.tk += ct.ci >= agpose::numClassOrder ? 1 : 0;
    ct.ci %= agpose::numClassOrder;
}

void classTest_f()
{
    if (!st.open)
    {
        Con_Printf("rigstudio_classes: the studio is not open (vr_rigstudio monster_vr_grunt 4)\n");
        return;
    }
    toolgun::armed::refresh();
    ct       = ClassTest{};
    ct.phase = 0;
    ct.tk    = Cmd_Argc() > 1 ? za::clamp(Q_atoi(Cmd_Argv(1)), 0, za::max(0, toolgun::armed::kindCount() - 1)) : 0;
}

// vr_rigstudio_qol <scan [class]|autofix|ghost [source]|ab|grid 0|1|ortho 0|1|isolate 0|1|step kind|class|key
// <dir>|class <n>|nudge x y z|snapshot save|restore <name>|g|r>
void qol_f()
{
    const char* a   = Cmd_Argc() > 1 ? Cmd_Argv(1) : "";
    const auto  arg = [](int i) { return Cmd_Argc() > i ? Q_atoi(Cmd_Argv(i)) : 0; };
    if (!ZA_STRCMP(a, "scan") || !ZA_STRCMP(a, "scandump"))
    {
        scanStart(Cmd_Argc() > 2 ? arg(2) : -1);
        q.scanDump = !ZA_STRCMP(a, "scandump");
    }
    else if (!ZA_STRCMP(a, "autofix"))
    {
        fixStart();
    }
    else if (!ZA_STRCMP(a, "ghost"))
    {
        q.ghost.source = za::clamp(arg(2), 0, 3);
        ghostCapture();
    }
    else if (!ZA_STRCMP(a, "ab"))
    {
        q.ghost.ab = !q.ghost.ab && q.ghost.have;
    }
    else if (!ZA_STRCMP(a, "grid"))
    {
        q.grid = arg(2) != 0;
    }
    else if (!ZA_STRCMP(a, "ortho"))
    {
        setOrtho(arg(2) != 0);
    }
    else if (!ZA_STRCMP(a, "isolate"))
    {
        q.isolate = arg(2) != 0;
        applyWorld();
    }
    else if (!ZA_STRCMP(a, "step") && Cmd_Argc() > 3)
    {
        const int   dir = arg(3) < 0 ? -1 : 1;
        const char* w   = Cmd_Argv(2);
        !ZA_STRCMP(w, "kind") ? stepKind(dir) : !ZA_STRCMP(w, "class") ? stepClass(dir) : stepKey(dir);
    }
    else if (!ZA_STRCMP(a, "class"))
    {
        qolPickClass(arg(2));
    }
    else if (!ZA_STRCMP(a, "hold") && Cmd_Argc() > 3)
    {
        // (rigauto1's contact sheets: the Compare grid in class <c>'s pose <p> (a strike's phase <ph>), the Pose Keys tool)
        st.tool = Tool::PoseKeys;
        q.grid  = true;
        qolPickClass(arg(2));
        st.pdPose  = za::clamp(arg(3), 0, agpose::NumPoses - 1);
        st.pdPhase = za::max(0, arg(4));
    }
    else if (!ZA_STRCMP(a, "shot") && Cmd_Argc() > 5 && q.shotN < 32)
    {
        for (int i = 0; i < 4; i++)
        {
            q.shotSpec[q.shotN][i] = arg(2 + i);
        }
        q.shotN++;
    }
    else if (!ZA_STRCMP(a, "shots"))
    {
        q.shotI     = 0;
        q.shotWait  = 0;
        q.shotEnt   = -1;
        q.shotFrame = 0;
    }
    else if (!ZA_STRCMP(a, "nudge") && Cmd_Argc() > 4)
    {
        (void)nudge(glm::vec3{static_cast<float>(Q_atof(Cmd_Argv(2))),
                              static_cast<float>(Q_atof(Cmd_Argv(3))),
                              static_cast<float>(Q_atof(Cmd_Argv(4)))});
    }
    else if (!ZA_STRCMP(a, "snapshot") && Cmd_Argc() > 3)
    {
        !ZA_STRCMP(Cmd_Argv(2), "save") ? saveSet(Cmd_Argv(3)) : (void)restoreSet(Cmd_Argv(3));
    }
    else
    {
        Con_Printf(
            "vr_rigstudio_qol scan [class] | scandump [class] | hold <class> <pose> [phase] | autofix | ghost [0 shipped|1 before the edit|2 previous key|3 another kind] | ab | grid 0|1 | "
            "ortho 0|1 | isolate 0|1 | step kind|class|key <-1|1> | class <n> | nudge x y z | snapshot save|restore <name>\n");
    }
}

} // namespace

namespace qvr::rigstudio::detail
{

// The VR Pose Studio's Snapshots page wrote the file: read it again when the window shows it.
void snapshotsChanged()
{
    q.setsRead = false;
}

bool weaponsForClass(int kind, int klass, int& code, int& code2)
{
    return weaponsFor(kind, klass, code, code2);
}

void qolPickClass(int klass)
{
    if (!agpose::isClass(klass))
    {
        return;
    }
    st.pdClass   = klass;
    const int tk = subjectTk();
    if (tk >= 0)
    {
        (void)equip(tk, klass);
    }
}

void qolPickKind(int kind)
{
    st.pdKind = kind;
    if (subjectTk() >= 0 && kind < toolgun::armed::kindCount())
    {
        int c1 = 0, c2 = 0;
        (void)equip(kind, weaponsFor(kind, st.pdClass, c1, c2) ? st.pdClass : agpose::Gun);
    }
}

bool qolModal()
{
    return q.modal.on;
}

bool qolKeys()
{
    ImGuiIO& io = ImGui::GetIO();
    if (q.modal.on)
    {
        modalKeys();
        return true; // (every key the modal's while it runs)
    }
    bool       took = false;
    const bool c = io.KeyCtrl, s = io.KeyShift, a = io.KeyAlt;
    if (st.tool == Tool::PoseKeys && st.pdPart >= 0 && !c && !a)
    {
        if (ImGui::IsKeyPressed(ImGuiKey_G, false))
        {
            (void)modalBegin(false);
            took = true;
        }
        else if (ImGui::IsKeyPressed(ImGuiKey_R, false))
        {
            (void)modalBegin(true);
            took = true;
        }
    }
    if (a && st.tool == Tool::PoseKeys)
    {
        // Nudges: Alt + arrows (left/right, up/down), Alt + Page Up/Down (forward/back); Shift coarse, Ctrl fine
        const float step = s ? 2.5f : c ? 0.1f : 0.5f;
        const struct
        {
            ImGuiKey  key;
            glm::vec3 d;
        } nudges[] = {{ImGuiKey_LeftArrow, {0.f, 1.f, 0.f}},
                      {ImGuiKey_RightArrow, {0.f, -1.f, 0.f}},
                      {ImGuiKey_UpArrow, {0.f, 0.f, 1.f}},
                      {ImGuiKey_DownArrow, {0.f, 0.f, -1.f}},
                      {ImGuiKey_PageUp, {1.f, 0.f, 0.f}},
                      {ImGuiKey_PageDown, {-1.f, 0.f, 0.f}}};
        for (const auto& n : nudges)
        {
            if (ImGui::IsKeyPressed(n.key, true))
            {
                (void)nudge(n.d * step);
                took = true;
            }
        }
    }
    if (!c && !a)
    {
        if (ImGui::IsKeyPressed(ImGuiKey_LeftBracket, false) || ImGui::IsKeyPressed(ImGuiKey_RightBracket, false))
        {
            const int dir = ImGui::IsKeyPressed(ImGuiKey_RightBracket, false) ? 1 : -1;
            s ? stepKind(dir) : stepClass(dir);
            took = true;
        }
        if (ImGui::IsKeyPressed(ImGuiKey_Comma, false) || ImGui::IsKeyPressed(ImGuiKey_Period, false))
        {
            stepKey(ImGui::IsKeyPressed(ImGuiKey_Period, false) ? 1 : -1);
            took = true;
        }
        if (ImGui::IsKeyPressed(ImGuiKey_J, false))
        {
            if (q.ghost.have)
            {
                q.ghost.ab = !q.ghost.ab;
                say(q.ghost.ab ? "B: the ghost's key (J: back)" : "A: the key");
            }
            else
            {
                say("no ghost yet (Window > Ghost: Capture)");
            }
            took = true;
        }
        if (ImGui::IsKeyPressed(ImGuiKey_Keypad5, false))
        {
            setOrtho(!q.ortho);
            took = true;
        }
        if (ImGui::IsKeyPressed(ImGuiKey_KeypadDivide, false))
        {
            q.isolate = !q.isolate;
            applyWorld();
            took = true;
        }
        if (ImGui::IsKeyPressed(ImGuiKey_KeypadDecimal, false))
        {
            if (!framePart())
            {
                frameSelection();
            }
            took = true;
        }
    }
    return took;
}

bool qolFrameKey()
{
    return framePart();
}

bool qolModalMouse(const glm::vec2& m)
{
    if (!q.modal.on)
    {
        return false;
    }
    if (!subjectHoldsKey())
    {
        modalEnd(false);
        return true;
    }
    if (ImGui::IsMouseClicked(ImGuiMouseButton_Right))
    {
        st.cam.look = false;
        modalEnd(false);
        return true;
    }
    modalApply(m, ImGui::GetIO().KeyCtrl);
    if (ImGui::IsMouseClicked(ImGuiMouseButton_Left))
    {
        modalEnd(true);
    }
    return true;
}

void qolDraw(ImDrawList* dl)
{
    if (q.ghost.on && q.ghost.have && q.ghost.code == agpose::editTarget(curCode()) && !q.ghost.ab)
    {
        drawSkeleton(dl, q.ghost.note, glm::vec4{0.6f, 0.85f, 1.f, 0.45f});
    }
    else if (q.ghost.ab && q.ghost.have)
    {
        ImGui::GetForegroundDrawList()->AddText(ImVec2{st.view.x + 12.f, st.view.y + 60.f},
                                                col(glm::vec4{0.6f, 0.85f, 1.f, 1.f}),
                                                "B: the ghost's key shown (J: back to the key)");
    }
    // The Compare grid's labels: each humanoid's kind and its issues now
    for (int i = 0; i < q.gridCount; i++)
    {
        const GridEnt& g = q.g[i];
        if (g.noteFrame < 0 || host_framecount - g.noteFrame > 5)
        {
            continue;
        }
        glm::vec2 s;
        if (project(g.note.space.origin + glm::vec3{0.f, 0.f, 40.f}, s))
        {
            float worst[numIssues];
            Row   r;
            r.flags = rigstudioQolMeasure(g.note, worst, false);
            for (int k = 0; k < numIssues; k++)
            {
                r.worst[k] = worst[k];
            }
            char text[200];
            describe(r, text, sizeof(text));
            dl->AddText(ImVec2{s.x - 30.f, s.y}, col(glm::vec4{1.f, 1.f, 1.f, 0.9f}), toolgun::armed::kindName(g.tkind));
            if (r.flags)
            {
                dl->AddText(ImVec2{s.x - 30.f, s.y + 14.f}, col(glm::vec4{1.f, 0.5f, 0.3f, 1.f}), text);
            }
        }
    }
    // The subject's problems now, over its hands
    if (subjectHoldsKey())
    {
        const Row* r = rowOf(st.subjKind, st.subjClass, st.pdPose, keyPhase());
        if (r)
        {
            char text[200];
            describe(*r, text, sizeof(text));
            dl->AddText(ImVec2{st.view.x + 12.f, st.view.y + st.view.h - 58.f}, col(glm::vec4{1.f, 0.5f, 0.3f, 1.f}), text);
            glm::vec2 s;
            for (int h = 0; h < 2; h++)
            {
                const bool bad = st.note.placed.reach[h] > issueAt[0] || st.note.placed.pushed[h] > issueAt[1];
                if (bad && project(worldOf(st.note, st.note.placed.hand[h].pos), s))
                {
                    dl->AddCircle(ImVec2{s.x, s.y}, 11.f, col(glm::vec4{1.f, 0.35f, 0.2f, 1.f}), 16, 2.f);
                }
            }
        }
    }
    // The modal's readout and its axis
    if (q.modal.on)
    {
        const Modal& m = q.modal;
        if (m.axis >= 0)
        {
            const glm::vec3 a = modalAxis();
            const glm::vec4 c{m.axis == 0 ? 1.f : 0.2f, m.axis == 1 ? 1.f : 0.2f, m.axis == 2 ? 1.f : 0.2f, 0.8f};
            glm::vec2       s0, s1;
            if (project(m.startPart.pos - a * 60.f, s0) && project(m.startPart.pos + a * 60.f, s1))
            {
                dl->AddLine(ImVec2{s0.x, s0.y}, ImVec2{s1.x, s1.y}, col(c), 1.5f);
            }
        }
        const char*  axisName[3] = {"X", "Y", "Z"};
        const ImVec2 mp          = ImGui::GetIO().MousePos;
        dl->AddText(ImVec2{mp.x + 16.f, mp.y + 16.f},
                    col(glm::vec4{1.f, 1.f, 0.6f, 1.f}),
                    va("%s %s%s %s  (X Y Z axis, again local; type a number; click/Enter keep, Esc/right click cancel; Ctrl snap)",
                       m.rot ? "Rotate" : "Grab",
                       m.axis >= 0 ? axisName[m.axis] : "free",
                       m.axis >= 0 ? (m.local ? " local" : " global") : "",
                       m.typed));
    }
    if (q.ortho || q.isolate)
    {
        dl->AddText(ImVec2{st.view.x + 12.f, st.view.y + 42.f},
                    col(glm::vec4{0.8f, 0.8f, 0.8f, 0.9f}),
                    q.ortho ? "Ortho (numpad 5), the room hidden" : "Isolated: the room hidden (numpad /)");
    }
}

void qolMenuItems()
{
    ImGui::MenuItem("Problems", nullptr, &q.showProblems);
    ImGui::MenuItem("Compare", nullptr, &q.showCompare);
    ImGui::MenuItem("Ghost", nullptr, &q.showGhost);
    ImGui::MenuItem("Undo History", nullptr, &q.showHistory);
    ImGui::MenuItem("Snapshots", nullptr, &q.showSnaps);
}

void qolViewMenuItems()
{
    if (ImGui::MenuItem("Ortho", "Numpad 5", q.ortho))
    {
        setOrtho(!q.ortho);
    }
    if (ImGui::MenuItem("Isolate the Subject", "Numpad /", q.isolate))
    {
        q.isolate = !q.isolate;
        applyWorld();
    }
    if (ImGui::MenuItem("Frame the Picked Part", "Numpad ."))
    {
        if (!framePart())
        {
            frameSelection();
        }
    }
}

void qolWindows()
{
    problemsWindow();
    compareWindow();
    ghostWindow();
    historyWindow();
    snapsWindow();
}

// rigauto1's contact sheets: each queued shot's grid held (its class, pose, phase; vr_agarms_natural as given), settled
// (every grid humanoid's note fresh, settleFrames and as many again after its hold), its screenshot taken; then the next.
void shotTick()
{
    if (q.shotI < 0 || q.scanning)
    {
        return;
    }
    if (q.shotI >= q.shotN)
    {
        Con_Printf("rigqol shots: done (%d)\n", q.shotN);
        q.shotI = -1;
        q.shotN = 0;
        return;
    }
    const int* s = q.shotSpec[q.shotI];
    if (q.shotWait++ == 0)
    {
        Cvar_SetValueQuick(&vr_agarms_natural, static_cast<float>(s[3]));
        st.tool = Tool::PoseKeys;
        q.grid  = true;
        qolPickClass(s[0]);
        st.pdPose  = za::clamp(s[1], 0, agpose::NumPoses - 1);
        st.pdPhase = za::max(0, s[2]);
        return;
    }
    int       fresh = 0;
    glm::vec3 lo = st.note.space.origin, hi = st.note.space.origin;
    for (int i = 0; i < q.gridCount; i++)
    {
        fresh += q.g[i].noteFrame >= 0 && host_framecount - q.g[i].noteFrame <= 5 ? 1 : 0;
        lo = glm::min(lo, q.g[i].note.space.origin);
        hi = glm::max(hi, q.g[i].note.space.origin);
    }
    // (the whole grid in view, from the front, the windows out of the way)
    st.cam.focus = (lo + hi) * 0.5f + glm::vec3{0.f, 0.f, 26.f};
    st.cam.dist  = za::max(60.f, glm::length(hi - lo) * 0.6f + 30.f);
    st.cam.pitch = 6.f;
    st.cam.yaw   = 150.f; // (the row across the view, from its front-left)
    if (!q.isolate)
    {
        q.isolate = true; // (the world's signs out of the way)
        applyWorld();
    }
    st.showTools = st.showOutliner = st.showProps = st.showTimeline = st.showSequence = false;
    if (q.gridClass != s[0] || q.gridCount == 0 || fresh < q.gridCount || host_framecount - q.holdSince <= 2 * settleFrames)
    {
        if (q.shotWait > 2000)
        {
            Con_Printf("rigqol shot %d: timed out\n", q.shotI);
            q.shotI++;
            q.shotWait = 0;
        }
        return;
    }
    // (rigauto1b: one screenshot per grid humanoid, framed on it from its front-left three-quarter, its body and gun
    // filling the shot; the camera set, then the shot a couple of frames later)
    if (q.shotFrame == 0)
    {
        q.shotFrame = host_framecount;
    }
    // (shotEnt -1 the subject, then each grid humanoid)
    const bool              subj = q.shotEnt < 0;
    const GridEnt&          g    = q.g[za::max(q.shotEnt, 0)];
    const int               num  = subj ? st.subject : g.ent;
    const posestudio::Note& n    = subj ? st.note : g.note;
    const entity_t*         e    = num > 0 && cl_entities ? &cl_entities[num] : nullptr;
    st.cam.focus                 = n.space.origin + glm::vec3{0.f, 0.f, shotFocusUp};
    st.cam.dist                  = shotDist;
    st.cam.yaw                   = (e ? e->angles[1] : 0.f) + 180.f + shotYaw;
    st.cam.pitch                 = shotPitch;
    if (host_framecount - q.shotFrame < 3)
    {
        return;
    }
    Con_Printf("rigqol shot %d ent %d kind %d: class %d pose %d phase %d natural %d\n",
               q.shotI,
               q.shotEnt,
               subj ? st.subjKind : g.kind,
               s[0],
               s[1],
               s[2],
               s[3]);
    Cbuf_AddText("screenshot\n");
    q.shotFrame = 0;
    if (++q.shotEnt < q.gridCount)
    {
        return;
    }
    q.shotEnt = -1;
    q.shotI++;
    q.shotWait = 0;
}

void qolFrame()
{
    if (!st.open)
    {
        return;
    }
    shotTick();
    // (the grid's hold follows the window's key while not scanning)
    if (!q.scanning)
    {
        const int pose  = st.tool == Tool::PoseKeys ? st.pdPose : -1;
        const int phase = st.tool == Tool::PoseKeys ? keyPhase() : 0;
        if (pose != q.holdPose || phase != q.holdPhase)
        {
            q.holdPose  = pose;
            q.holdPhase = phase;
            q.holdSince = host_framecount;
        }
    }
    jumpTick();
    ghostTick();
    fixTick();
    scanTick();
    liveProblems();
    applyWorld();
    testTick();
    classTestTick();
}

void qolServerFrame()
{
    if (!q.grid)
    {
        if (q.gridCount > 0)
        {
            removeGrid();
        }
        return;
    }
    const int want = gridWant();
    if (want != q.gridClass || subjectTk() != q.gridFor)
    {
        spawnGrid(want);
    }
    const progs::FieldOffsets& f = progs::fields();
    for (int i = 0; i < q.gridCount; i++)
    {
        edict_t* e = edictOf(q.g[i].ent);
        if (!e)
        {
            continue;
        }
        e->v.velocity[0] = e->v.velocity[1] = e->v.velocity[2] = 0.f;
        e->v.angles[1]                                         = st.stageYaw;
        e->v.takedamage                                        = 0.f;
        progs::setFieldVec(e, f.vr_rs_aim, st.aim.at);
        progs::setFieldFloat(e, f.vr_rs_aimon, st.aim.on ? 1.f : 0.f);
        if (f.vr_ag_dazzle_hold >= 0)
        {
            progs::setFieldFloat(e, f.vr_ag_dazzle_hold, !q.scanning && q.holdPose == agpose::Dazzle ? 1.f : 0.f);
        }
    }
}

bool qolHold(int ent, int kind, int klass, glm::vec3& out)
{
    for (int i = 0; i < q.gridCount; i++)
    {
        if (q.g[i].ent == ent)
        {
            q.g[i].kind  = kind;
            q.g[i].klass = klass;
            out          = gridHold(klass);
            return true;
        }
    }
    return false;
}

void qolNote(const posestudio::Note& n)
{
    for (int i = 0; i < q.gridCount; i++)
    {
        if (q.g[i].ent == n.ent)
        {
            q.g[i].note      = n;
            q.g[i].noteFrame = host_framecount;
        }
    }
}

float qolCamDist()
{
    if (!q.ortho)
    {
        return st.cam.dist;
    }
    cvar_t*     fov  = Cvar_FindVar("fov");
    const float base = fov ? za::clamp(fov->value, 10.f, 170.f) : 90.f;
    return st.cam.dist * za::tan(base * 0.5f * deg) / za::tan(orthoFov * 0.5f * deg);
}

float qolFov(float basefov)
{
    return st.open && q.ortho ? orthoFov : basefov;
}

void qolClose()
{
    if (q.modal.on)
    {
        modalEnd(false);
    }
    if (q.ghost.capture > 0 || q.ghost.previewing)
    {
        agpose::clearPreview();
    }
    q.ghost.capture    = 0;
    q.ghost.ab         = false;
    q.ghost.previewing = false;
    q.scanning         = false;
    q.fixRound         = -1;
    q.grid             = false;
    removeGrid();
    q.ortho           = false;
    q.isolate         = false;
    vid.recalc_refdef = 1;
    applyWorld();
}

void qolBeforeLoad()
{
    for (GridEnt& g : q.g)
    {
        g = GridEnt{};
    }
    q.gridCount = 0;
    q.gridClass = -1;
}

void qolInit()
{
    Cmd_AddCommand("vr_rigstudio_qol", qol_f);
    Cmd_AddCommand("vr_rigstudio_test_qol", rigstudioQolTest_f);
    Cmd_AddCommand("vr_rigstudio_test_classes", classTest_f);
}

} // namespace qvr::rigstudio::detail

// The VR Pose Studio's Helpers page (posepar2): the Problems window's measure of one note's key, as its row says it.
unsigned qvr::rigstudio::keyProblems(const posestudio::Note& n, char* out, int size)
{
    Row   r;
    float worst[numIssues];
    r.flags = rigstudioQolMeasure(n, worst, false);
    for (int k = 0; k < numIssues; k++)
    {
        r.worst[k] = worst[k];
    }
    describe(r, out, size);
    return r.flags;
}

bool qvr::rigstudio::vrWeaponsFor(int tk, int klass, int& code, int& code2)
{
    return weaponsFor(tk, klass, code, code2);
}

bool qvr::rigstudio::vrAutoFixStep(const posestudio::Note& n, int code, int pose)
{
    return fixStepOn(n, code, pose);
}
