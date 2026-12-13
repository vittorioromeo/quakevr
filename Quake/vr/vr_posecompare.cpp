// The VR Pose Studio's Compare and Problems pages and its Pages index (posepar3; vr_posepages.hpp,
// docs/vr-port/POSE_PARITY.md): the flat Rig Studio's rigqol windows Compare (every other kind beside the subject in
// the same key, live), Ghost (another key's arms kept as a skeleton; A/B shows it on the subject), Problems (Scan All,
// Scan This Class, Stop, Clear, its rows with Go, Auto-Fix This Key), and the strike tools' IK ghosts and onion skin,
// as panel buttons and lines drawn in the world.

#include "q_types.h"
#include "vr_posepages.hpp"
#include "vr_agpose.hpp"
#include "vr_box3d.hpp"
#include "vr_lines.hpp"
#include "vr_progs.hpp"
#include "vr_rigpose.hpp"
#include "vr_rigstudio.hpp"
#include "vr_testkit.hpp"
#include "vr_toolgun.hpp"

#include "cvars/vr_cvars_agrunt.hpp"
#include "q_defs.h"
#include "common.h"
#include "cvar.h"
#include "cmd.h"
#include "pr_comp.h"
#include "progs.h"
#include "server.h"
#include "console.h"
#include "client.h"
#include "host.h"

#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strstr.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Container/Vector.hpp"

#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>
#include <glm/gtc/quaternion.hpp>

using namespace qvr;

namespace qvr::posestudio::compare
{
namespace
{

namespace D = posestudio::detail;
namespace A = toolgun::armed;
using rigpose::Rigid;

constexpr int   gridMax       = 8;
constexpr float gridGap       = 46.f; // units between the grid's humanoids (the Rig Studio's)
constexpr int   settle        = rigstudio::problemSettleFrames;
constexpr int   captureFrames = 20; // frames a ghost's key is shown before its arms are kept (the Rig Studio's)
constexpr int   fixRounds     = 8;  // Auto-Fix's most rounds (the Rig Studio's)
constexpr int   maxEachWay    = 3;  // the onion's keys each way
constexpr int   rowsShown     = 4;  // the Problems page's rows

constexpr const char* sourceNames[4] = {"Shipped", "Before Last Edit", "Previous Key", "Another Kind"};

struct GridEnt
{
    int  ent{0};
    int  tk{-1};    // its toolgun kind
    int  klass{-1}; // as its hold query tells it
    Note note;
    int  noteFrame{-1};
};

struct Row
{
    int      tk{-1}, kind{0}, klass{0}, pose{0}, phase{0};
    unsigned flags{0};
    char     text[160]{};
};

// The Compare grid (and a scan's) and the Problems rows
struct Grid
{
    bool      on{false};
    GridEnt   g[gridMax];
    int       count{0};
    int       klass{-1}; // the class it was spawned for (-1: none)
    int       forEnt{0}; // ... beside this subject
    glm::vec3 stage{0.f};
    float     stageYaw{0.f};
    int       holdPose{-1}, holdPhase{0}, holdSince{0};
    // a scan: every kind's keys in a class (or every class) held in turn, settled, measured
    bool            scanning{false};
    bool            scanOwn{false}; // (rigsolve) Scan This Humanoid: the subject's kind alone (spawnGrid knows it)
    int             scanOnly{-1}, scanClassI{0}, scanPoseI{-1}, scanPhase{0}, scanWait{0}, scanCount{0}, scanNp{0};
    int             scanPoses[agpose::NumPoses]{};
    za::Vector<Row> rows;
    int             first{0};
    // Go: the row's key wanted once the subject (made again as its kind) holds it
    int jumpKind{-1}, jumpClass{-1}, jumpPose{-1}, jumpPhase{0}, jumpWait{0};
    // Auto-Fix
    int  fixRound{-1}, fixWait{0}, fixCode{-1};
    char fixReport[160]{};
};
Grid grid; // seat-shared: the studio is one headset's

struct GhostState
{
    int         source{0};
    int         otherKind{1};
    bool        show{true};
    bool        have{false};
    int         code{-1}; // (its edit target)
    agpose::Key key;
    Note        note;
    int         capture{0}; // frames left showing its key (0: none)
    bool        ab{false};
    bool        previewing{false};
    bool        ik[2]{false, false};
    float       ikGap[2]{-1.f, -1.f}; // units: the set place off the solved hand (-1: none)
};
GhostState ghost; // seat-shared

struct Onion
{
    bool       on{false};
    int        eachWay{1};
    int        n{0};
    int        phases[agpose::maxStrikeKeys]{};
    Note       notes[agpose::maxStrikeKeys];
    bool       have[agpose::maxStrikeKeys]{};
    int        capturing{-1}, wait{0}, restorePhase{0};
    int        forCode{-1}; // the act's (its phase 0's code) the ghosts are of
    za::String posesAt;     // the pose keys when they were taken (changed since: Refresh *)
};
Onion onion; // seat-shared

[[nodiscard]] glm::vec3 worldOf(const Note& n, const glm::vec3& p)
{
    return n.space.origin + glm::angleAxis(glm::radians(n.space.yawDeg), glm::vec3{0.f, 0.f, 1.f}) * (p * n.space.scale);
}

[[nodiscard]] edict_t* edictOf(int ent)
{
    if (!sv.active || ent <= svs.maxclients || ent >= qcvm->num_edicts)
    {
        return nullptr;
    }
    edict_t* e = EDICT_NUM(ent);
    return e->free ? nullptr : e;
}

[[nodiscard]] int shownPhase()
{
    return agpose::isStrike(D::pose()) ? D::phase() : 0;
}

[[nodiscard]] int shownCode()
{
    const Note* n     = D::subject();
    const int   klass = D::subjectClass();
    return n && klass >= 0 ? agpose::code(n->kind, klass, D::pose(), shownPhase()) : -1;
}

[[nodiscard]] agpose::ActTimes nominalTimes()
{
    agpose::ActTimes a;
    for (float& t : a.t)
    {
        t = 1.f;
    }
    return a;
}

// The subject's toolgun kind (its model among the armed kinds'; -1: none). The server's VM.
[[nodiscard]] int subjectTk()
{
    const Note* n = D::subject();
    edict_t*    e = n ? edictOf(n->ent) : nullptr;
    if (!e)
    {
        return -1;
    }
    A::refresh();
    const char* model = PR_GetString(e->v.model);
    int         tk    = -1;
    for (int k = 0; k < A::kindCount(); k++)
    {
        tk = !ZA_STRCMP(model, A::kindModel(k)) ? k : tk;
    }
    return tk;
}

// --- the grid --------------------------------------------------------------------------------------------------------

void removeGrid()
{
    if (sv.active && grid.count > 0)
    {
        const progs::ServerVm vm;
        const func_t          fn = progs::findFunction("VR_RigStudio_Remove");
        for (int i = 0; i < grid.count; i++)
        {
            edict_t* e = edictOf(grid.g[i].ent);
            if (e && fn && progs::playerEdict())
            {
                pr_global_struct->time = qcvm->time;
                pr_global_struct->self = EDICT_TO_PROG(progs::playerEdict());
                G_INT(OFS_PARM0)       = EDICT_TO_PROG(e);
                PR_ExecuteProgram(fn);
            }
        }
    }
    for (GridEnt& g : grid.g)
    {
        g = GridEnt{};
    }
    grid.count = 0;
    grid.klass = -1;
}

// Every armed kind that holds class `klass` (the subject's own too in a scan) beside the subject, to its right and
// left in turn, facing as it does.
void spawnGrid(int klass)
{
    removeGrid();
    const Note* n = D::subject();
    if (!n || !sv.active)
    {
        return;
    }
    const progs::ServerVm vm;
    const int             own = subjectTk();
    grid.stage                = n->space.origin;
    grid.stageYaw             = n->space.yawDeg;
    const float     y         = glm::radians(grid.stageYaw);
    const glm::vec3 right{za::sin(y), -za::cos(y), 0.f};
    int             slot = 0;
    for (int tk = 0; tk < A::kindCount() && grid.count < gridMax; tk++)
    {
        int c1 = 0, c2 = 0;
        if ((tk == own && !grid.scanning) || (grid.scanning && grid.scanOwn && tk != own) ||
            !rigstudio::vrWeaponsFor(tk, klass, c1, c2))
        {
            continue;
        }
        const float     side = (slot % 2) ? -1.f : 1.f;
        const glm::vec3 at   = grid.stage + right * (side * gridGap * static_cast<float>(slot / 2 + 1)) +
                               glm::vec3{0.f, 0.f, 25.f};
        slot++;
        edict_t* e = box3d::spawnClass(A::kindSpawn(tk),
                                       at,
                                       glm::vec3{0.f, grid.stageYaw, 0.f},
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
        GridEnt& g      = grid.g[grid.count++];
        g               = GridEnt{};
        g.ent           = NUM_FOR_EDICT(e);
        g.tk            = tk;
    }
    grid.klass     = klass;
    grid.forEnt    = n->ent;
    grid.holdSince = host_framecount;
    Con_Printf("posestudio compare: a grid of %d for %s\n", grid.count, agpose::classTitle(klass));
}

[[nodiscard]] bool fresh(const GridEnt& g)
{
    return g.noteFrame >= 0 && host_framecount - g.noteFrame <= 5;
}

void record(const Row& in)
{
    for (za::SizeT i = 0; i < grid.rows.size(); i++)
    {
        Row& r = grid.rows[i];
        if (r.kind == in.kind && r.klass == in.klass && r.pose == in.pose && r.phase == in.phase)
        {
            if (in.flags == 0)
            {
                grid.rows.erase(grid.rows.data() + i);
                return;
            }
            r = in;
            return;
        }
    }
    if (in.flags != 0)
    {
        grid.rows.pushBack(in);
    }
}

void measure(const Note& n, int tk, int klass, int pose, int phase)
{
    Row r;
    r.tk    = tk;
    r.kind  = n.kind;
    r.klass = klass;
    r.pose  = pose;
    r.phase = phase;
    r.flags = rigstudio::keyProblems(n, r.text, sizeof(r.text));
    record(r);
}

void scanStart(int onlyClass, bool subjectOnly = false)
{
    if (!D::subject())
    {
        D::say("Scan: walk up to an armed humanoid first (the grid stands beside it)");
        return;
    }
    grid.scanning   = true;
    grid.scanOwn    = subjectOnly; // (its kind: the server's side, spawnGrid)
    grid.scanOnly   = onlyClass;
    grid.scanClassI = 0;
    while (onlyClass >= 0 && grid.scanClassI < agpose::numClassOrder && agpose::classOrder[grid.scanClassI] != onlyClass)
    {
        grid.scanClassI++;
    }
    grid.scanClassI = grid.scanClassI >= agpose::numClassOrder ? 0 : grid.scanClassI;
    grid.scanPoseI  = -1;
    grid.scanWait   = 0;
    grid.scanCount  = 0;
    grid.klass      = -1; // (the class's grid spawned first)
    grid.rows.clear();
    grid.first = 0;
    D::say(onlyClass >= 0 ? va("scanning %s's keys for every kind", agpose::classTitle(onlyClass))
           : subjectOnly  ? "scanning this humanoid: every class and key"
                          : "scanning every kind, class and key");
}

void scanEnd()
{
    grid.scanning = false;
    grid.holdPose = -1;
    grid.klass    = -1; // (the Compare grid, if on, spawned again for the subject)
    D::say(va("scan: %d keys measured, %d with problems", grid.scanCount, static_cast<int>(grid.rows.size())));
    Con_Printf("posestudio scan: %d keys measured, %d with problems\n", grid.scanCount, static_cast<int>(grid.rows.size()));
    for (const Row& r : grid.rows)
    {
        Con_Printf("posestudio scan row: %s %s %s %d: %s\n",
                   agpose::kindName(r.kind),
                   agpose::classTitle(r.klass),
                   agpose::poseName(r.klass, r.pose),
                   r.phase,
                   r.text);
    }
}

// One step of a scan a frame: the class's grid spawned, each of its keys held, settled, measured (the Rig Studio's).
void scanTick()
{
    const int klass = agpose::classOrder[grid.scanClassI];
    if (grid.scanPoseI < 0)
    {
        int nFresh = 0;
        for (int i = 0; i < grid.count; i++)
        {
            nFresh += fresh(grid.g[i]) ? 1 : 0;
        }
        if (grid.klass == klass && (nFresh == grid.count || ++grid.scanWait > 240))
        {
            grid.scanNp    = agpose::posesOf(klass, grid.scanPoses, agpose::NumPoses);
            grid.scanPoseI = 0;
            grid.scanPhase = 0;
            grid.scanWait  = 0;
            grid.holdPose  = grid.scanNp > 0 ? grid.scanPoses[0] : -1;
            grid.holdPhase = 0;
            grid.holdSince = host_framecount;
        }
        return;
    }
    if (grid.scanPoseI < grid.scanNp)
    {
        if (++grid.scanWait < settle)
        {
            return;
        }
        for (int i = 0; i < grid.count; i++)
        {
            const GridEnt& g = grid.g[i];
            if (fresh(g) && g.klass == klass)
            {
                measure(g.note, g.tk, klass, grid.holdPose, grid.holdPhase);
                grid.scanCount++;
            }
        }
        grid.scanWait  = 0;
        const int pose = grid.scanPoses[grid.scanPoseI];
        if (agpose::isStrike(pose) && grid.scanPhase < agpose::numPhases - 1)
        {
            grid.scanPhase++;
        }
        else
        {
            grid.scanPoseI++;
            grid.scanPhase = 0;
        }
        grid.holdPose  = grid.scanPoseI < grid.scanNp ? grid.scanPoses[grid.scanPoseI] : -1;
        grid.holdPhase = grid.scanPhase;
        grid.holdSince = host_framecount;
        return;
    }
    if (grid.scanOnly >= 0 || ++grid.scanClassI >= agpose::numClassOrder)
    {
        scanEnd();
        return;
    }
    grid.scanPoseI = -1;
    grid.scanWait  = 0;
}

// The grid wanted now (a scan's class, else Compare's: the subject's), spawned or removed (the server's side).
void gridFrame()
{
    const Note* n    = D::subject();
    const int   want = grid.scanning ? agpose::classOrder[grid.scanClassI] : grid.on && n ? D::subjectClass() : -1;
    if (want < 0)
    {
        if (grid.count > 0 && !(grid.on && !n))
        {
            removeGrid(); // (kept while the subject is out of reach a moment)
        }
        return;
    }
    if (want != grid.klass || (!grid.scanning && n && n->ent != grid.forEnt))
    {
        spawnGrid(want);
    }
    if (!grid.scanning)
    {
        if (D::pose() != grid.holdPose || shownPhase() != grid.holdPhase)
        {
            grid.holdPose  = D::pose();
            grid.holdPhase = shownPhase();
            grid.holdSince = host_framecount;
        }
        // (the grid's problems, live once settled: Compare's)
        if (host_framecount - grid.holdSince > settle)
        {
            for (int i = 0; i < grid.count; i++)
            {
                const GridEnt& g = grid.g[i];
                if (fresh(g) && g.klass == want)
                {
                    measure(g.note, g.tk, want, grid.holdPose, grid.holdPhase);
                }
            }
        }
    }
}

[[nodiscard]] int gridProblems()
{
    int c = 0;
    for (int i = 0; i < grid.count; i++)
    {
        const GridEnt& g = grid.g[i];
        if (fresh(g))
        {
            char text[8];
            c += rigstudio::keyProblems(g.note, text, sizeof(text)) != 0 ? 1 : 0;
        }
    }
    return c;
}

// Go: the row's key on the subject (made again as the row's kind holding its class when it is another).
void go(const Row& r)
{
    const Note* n = D::subject();
    if (!n)
    {
        return;
    }
    if (n->kind != r.kind || D::subjectClass() != r.klass)
    {
        int c1 = 0, c2 = 0;
        if (r.tk < 0 || !rigstudio::vrWeaponsFor(r.tk, r.klass, c1, c2) || !pages::respawnAs(r.tk, c1, c2))
        {
            D::say("Go: that kind and class can't be made here");
            return;
        }
    }
    grid.jumpKind  = r.kind;
    grid.jumpClass = r.klass;
    grid.jumpPose  = r.pose;
    grid.jumpPhase = r.phase;
    grid.jumpWait  = 0;
}

void jumpTick()
{
    if (grid.jumpPose < 0)
    {
        return;
    }
    const Note* n = D::subject();
    if (n && n->kind == grid.jumpKind && D::subjectClass() == grid.jumpClass)
    {
        D::setPose(grid.jumpPose);
        D::setPhase(grid.jumpPhase);
        D::say(va("Go: %s %s %s",
                  agpose::kindName(grid.jumpKind),
                  agpose::classTitle(grid.jumpClass),
                  agpose::poseName(grid.jumpClass, grid.jumpPose)));
        grid.jumpPose = -1;
    }
    else if (++grid.jumpWait > 600)
    {
        D::say("Go: the subject did not become that kind");
        grid.jumpPose = -1;
    }
}

// --- Auto-Fix ----------------------------------------------------------------------------------------------------------

void fixStart()
{
    const int code = shownCode();
    if (code < 0 || grid.fixRound >= 0 || D::grabbing())
    {
        D::say("Auto-Fix: walk up to the subject, nothing held");
        return;
    }
    if (ghost.ab)
    {
        ghost.ab = false;
    }
    D::pushUndo(); // (one undo step: every round)
    grid.fixRound     = 0;
    grid.fixWait      = 0;
    grid.fixCode      = code;
    grid.fixReport[0] = 0;
}

void fixTick()
{
    if (grid.fixRound < 0)
    {
        return;
    }
    const Note* n = D::subject();
    if (!n || shownCode() != grid.fixCode || D::grabbing())
    {
        grid.fixRound = -1;
        D::dropUnchangedUndo();
        D::say("Auto-Fix stopped: the subject no longer shows the key");
        return;
    }
    if (++grid.fixWait < settle)
    {
        return;
    }
    grid.fixWait = 0;
    char           text[160];
    const unsigned flags = rigstudio::keyProblems(*n, text, sizeof(text));
    if (grid.fixRound >= fixRounds || !(flags & rigstudio::autoFixIssues) ||
        !rigstudio::vrAutoFixStep(*n, grid.fixCode, D::pose()))
    {
        q_snprintf(grid.fixReport,
                   sizeof(grid.fixReport),
                   "Auto-Fix: %d round%s%s%s",
                   grid.fixRound,
                   grid.fixRound == 1 ? "" : "s",
                   flags & rigstudio::autoFixIssues ? "; not all fixed (a starting point): " : "; in reach, out of the body",
                   flags & rigstudio::autoFixIssues ? text : "");
        D::say(grid.fixReport);
        Con_Printf("posestudio %s\n", grid.fixReport);
        grid.fixRound = -1;
        D::dropUnchangedUndo();
        return;
    }
    grid.fixRound++;
}

// --- the Ghost, the IK ghosts, the onion skin --------------------------------------------------------------------------

[[nodiscard]] bool ghostKeyOf(int source, agpose::Key& out)
{
    const int   code  = shownCode();
    const Note* n     = D::subject();
    const int   klass = D::subjectClass();
    if (code < 0 || !n)
    {
        return false;
    }
    switch (source)
    {
        case 0:
            out = agpose::shippedValue(code);
            return true;
        case 1:
            if (!D::keyBeforeEdit(code, out))
            {
                D::say("no edit of this key to go back to: the ghost is the key now");
                out = agpose::value(code);
            }
            return true;
        case 2:
            if (agpose::isStrike(D::pose()))
            {
                agpose::ActKey keys[agpose::maxStrikeKeys];
                const int      nk   = agpose::actKeys(n->kind, klass, D::pose(), nominalTimes(), keys);
                int            prev = -1;
                for (int i = 1; i < nk; i++)
                {
                    prev = keys[i].phase == D::phase() ? keys[i - 1].phase : prev;
                }
                out = agpose::value(agpose::code(n->kind, klass, D::pose(), prev < 0 ? 0 : prev));
            }
            else
            {
                out = agpose::value(agpose::code(n->kind, klass, D::pose() == agpose::Aim ? agpose::Carry : agpose::Aim, 0));
            }
            return true;
        default:
            out = agpose::value(agpose::code(ghost.otherKind, klass, D::pose(), shownPhase()));
            return true;
    }
}

void ghostCapture()
{
    if (D::grabbing() || rigstudio::vrAlignBusy() || onion.capturing >= 0 || !ghostKeyOf(ghost.source, ghost.key))
    {
        D::say("Ghost: walk up to the subject, nothing held");
        return;
    }
    ghost.code    = agpose::editTarget(shownCode());
    ghost.capture = captureFrames;
    ghost.have    = false;
    ghost.show    = true;
}

void ghostTick()
{
    const int code = shownCode() >= 0 ? agpose::editTarget(shownCode()) : -1;
    if (ghost.capture > 0)
    {
        if (code != ghost.code || D::grabbing())
        {
            ghost.capture = 0;
            agpose::clearPreview();
            return;
        }
        agpose::setPreview(ghost.code, ghost.key);
        if (--ghost.capture == 0)
        {
            ghost.note = *D::subject();
            ghost.have = true;
            agpose::clearPreview();
            D::say(va("Ghost: %s kept (A/B shows it on the subject)", sourceNames[ghost.source]));
        }
        return;
    }
    const bool show = ghost.ab && ghost.have && code == ghost.code && !D::grabbing() && grid.fixRound < 0;
    if (show)
    {
        agpose::setPreview(ghost.code, ghost.key);
        ghost.previewing = true;
    }
    else if (ghost.previewing)
    {
        ghost.previewing = false;
        ghost.ab         = false;
        agpose::clearPreview();
    }
}

void skeleton(const Note& n, const glm::vec4& c)
{
    const agarms::Placed& P    = n.placed;
    const auto            line = [&](const glm::vec3& a, const glm::vec3& b, float w)
    { lines::line(worldOf(n, a), worldOf(n, b), w, c, c); };
    line(P.shoulder[0], P.shoulder[1], 0.2f);
    line((P.shoulder[0] + P.shoulder[1]) * 0.5f, P.chest.pos, 0.2f);
    for (int h = 0; h < 2; h++)
    {
        line(P.shoulder[h], P.elbow[h], 0.3f);
        line(P.elbow[h], P.hand[h].pos, 0.3f);
        if (P.on[h])
        {
            line(P.weapon[h].pos, P.weapon[h].pos + glm::normalize(P.weapon[h].rot) * glm::vec3{16.f, 0.f, 0.f}, 0.2f);
        }
        D::marker(worldOf(n, P.hand[h].pos), 0.6f, c);
    }
}

// The IK ghost (the Rig Studio's): each hand's set place (its goal before the IK and its limits) beside it as solved.
void ikGhosts()
{
    const Note* n  = D::subject();
    ghost.ikGap[0] = ghost.ikGap[1] = -1.f;
    if (!n)
    {
        return;
    }
    const agarms::Placed& P        = n->placed;
    const bool            offOnGun = P.held2 || P.cupped;
    for (int s = 0; s < 2; s++)
    {
        if (!ghost.ik[s])
        {
            continue;
        }
        const glm::vec4 c    = s == 0 ? glm::vec4{0.35f, 0.85f, 1.f, 0.9f} : glm::vec4{1.f, 0.5f, 0.95f, 0.9f};
        Rigid           want = P.hand[s];
        bool            have = false;
        const int       w    = s == 1 && offOnGun ? 0 : s; // (on the right gun: carried with its wanted frame)
        if (n->t.goal[w] == agarms::Goal::Frame && P.on[w])
        {
            const glm::quat inv = glm::conjugate(P.weapon[w].rot);
            const Rigid     rel{inv * P.hand[s].rot, inv * (P.hand[s].pos - P.weapon[w].pos)};
            want = Rigid{n->t.weapon[w].rot * rel.rot, n->t.weapon[w].pos + n->t.weapon[w].rot * rel.pos};
            have = true;
        }
        else if (n->t.goal[s] == agarms::Goal::Point)
        {
            want.pos = n->t.weapon[s].pos;
            have     = true;
        }
        if (!have)
        {
            continue;
        }
        ghost.ikGap[s] = glm::length(want.pos - P.hand[s].pos) * n->space.scale;
        D::marker(worldOf(*n, want.pos), 0.9f, c);
        lines::line(worldOf(*n, P.hand[s].pos), worldOf(*n, want.pos), 0.12f, c, c);
        const glm::vec4 dim{glm::vec3{c}, 0.35f};
        lines::line(worldOf(*n, P.shoulder[s]), worldOf(*n, want.pos), 0.25f, dim, dim); // (the arm as set)
    }
}

void onionStart()
{
    const Note* n     = D::subject();
    const int   klass = D::subjectClass();
    if (!n || klass < 0 || !agpose::isStrike(D::pose()) || ghost.capture > 0)
    {
        return;
    }
    agpose::ActKey keys[agpose::maxStrikeKeys];
    onion.n = agpose::actKeys(n->kind, klass, D::pose(), nominalTimes(), keys);
    for (int i = 0; i < onion.n; i++)
    {
        onion.phases[i] = keys[i].phase;
        onion.have[i]   = false;
    }
    onion.forCode      = agpose::code(n->kind, klass, D::pose(), 0);
    onion.restorePhase = D::phase();
    onion.capturing    = onion.n > 0 ? 0 : -1;
    onion.wait         = 0;
    if (onion.n > 0)
    {
        D::setPhase(onion.phases[0]);
    }
}

void onionTick()
{
    const Note* n     = D::subject();
    const int   klass = D::subjectClass();
    if (onion.capturing >= 0)
    {
        if (!n || D::grabbing())
        {
            onion.capturing = -1; // (stopped: Refresh takes them again)
            D::setPhase(onion.restorePhase);
            return;
        }
        if (++onion.wait < settle)
        {
            return;
        }
        onion.notes[onion.capturing] = *n;
        onion.have[onion.capturing]  = true;
        onion.wait                   = 0;
        if (++onion.capturing >= onion.n)
        {
            onion.capturing = -1;
            D::setPhase(onion.restorePhase);
            onion.posesAt = za::String{vr_agrunt_poses.string};
            Con_Printf("posestudio onion: %d keys taken\n", onion.n);
            return;
        }
        D::setPhase(onion.phases[onion.capturing]);
        return;
    }
    if (!onion.on || !n || klass < 0 || !agpose::isStrike(D::pose()))
    {
        return;
    }
    if (onion.forCode != agpose::code(n->kind, klass, D::pose(), 0))
    {
        onionStart(); // (another act shown: its keys taken)
        return;
    }
    int at = -1;
    for (int i = 0; i < onion.n; i++)
    {
        at = onion.phases[i] == D::phase() ? i : at;
    }
    for (int d = -onion.eachWay; at >= 0 && d <= onion.eachWay; d++)
    {
        const int i = at + d;
        if (d == 0 || i < 0 || i >= onion.n || !onion.have[i])
        {
            continue;
        }
        const float a = 0.8f - 0.2f * static_cast<float>(d < 0 ? -d : d);
        skeleton(onion.notes[i], d < 0 ? glm::vec4{1.f, 0.55f, 0.2f, a} : glm::vec4{0.3f, 0.65f, 1.f, a});
    }
}

// --- the pages ---------------------------------------------------------------------------------------------------------

const char* compareLabel(int slot)
{
    switch (slot)
    {
        case 0:
            return grid.on ? "Compare: On" : "Compare: Off";
        case 1:
            return grid.count > 0 ? va("Beside: %d kinds", grid.count) : "Beside: none";
        case 2:
            return grid.count > 0 ? va("Their Problems: %d", gridProblems()) : "Their Problems: -";
        case 3:
            return "< Source";
        case 4:
            return va("Ghost: %s", sourceNames[ghost.source]);
        case 5:
            return "Source >";
        case 6:
            return "< Kind";
        case 7:
            return va("Ghost Kind: %s", agpose::kindTitle(ghost.otherKind));
        case 8:
            return "Kind >";
        case 9:
            return ghost.capture > 0 ? "Capturing..." : "Capture";
        case 10:
            return ghost.show ? "Show: On" : "Show: Off";
        case 11:
            return ghost.ab ? "A/B: Ghost" : "A/B: Key";
        case 12:
            return ghost.ik[0] ? "IK Ghost: Right On" : "IK Ghost: Right Off";
        case 13:
            return ghost.ik[1] ? "IK Ghost: Left On" : "IK Ghost: Left Off";
        case 14:
            return va("IK off: R %s L %s",
                      ghost.ikGap[0] >= 0.f ? va("%.1f", static_cast<double>(ghost.ikGap[0])) : "-",
                      ghost.ikGap[1] >= 0.f ? va("%.1f", static_cast<double>(ghost.ikGap[1])) : "-");
        case 15:
            return onion.capturing >= 0 ? "Onion: taking..." : onion.on ? "Onion Skin: On" : "Onion Skin: Off";
        case 16:
            return va("Each Way: %d", onion.eachWay);
        case 17:
            return onion.on && onion.posesAt != za::String{vr_agrunt_poses.string} ? "Refresh *" : "Refresh";
        default:
            return "";
    }
}

void comparePress(int slot)
{
    switch (slot)
    {
        case 0:
            grid.on = !grid.on;
            D::say(grid.on ? "every other kind that holds this class beside the subject, in its key" : "the grid removed");
            break;
        case 1:
        case 2:
            for (int i = 0; i < grid.count; i++)
            {
                char text[160];
                if (fresh(grid.g[i]) && rigstudio::keyProblems(grid.g[i].note, text, sizeof(text)) != 0)
                {
                    D::say(va("%s: %s", agpose::kindName(grid.g[i].note.kind), text));
                    return;
                }
            }
            D::say(grid.count > 0 ? "no problems beside the subject" : "Compare: On spawns them");
            break;
        case 3:
        case 5:
            ghost.source = (ghost.source + (slot == 3 ? 3 : 1)) % 4;
            break;
        case 6:
        case 8:
            ghost.otherKind = (ghost.otherKind + (slot == 6 ? agpose::numKinds - 1 : 1)) % agpose::numKinds;
            ghost.source    = 3;
            break;
        case 9:
            ghostCapture();
            break;
        case 10:
            ghost.show = !ghost.show;
            break;
        case 11:
            ghost.ab = ghost.have ? !ghost.ab : false;
            if (!ghost.have)
            {
                D::say("A/B: Capture a ghost first");
            }
            break;
        case 12:
        case 13:
            ghost.ik[slot - 12] = !ghost.ik[slot - 12];
            break;
        case 15:
            onion.on = !onion.on;
            if (onion.on)
            {
                onion.forCode = -1; // (taken now)
                D::say(agpose::isStrike(D::pose()) ? "the strike's keys taken for the onion skin"
                                                   : "Onion Skin: pick a strike (the Strike page)");
            }
            break;
        case 16:
            onion.eachWay = onion.eachWay % maxEachWay + 1;
            break;
        case 17:
            if (onion.capturing < 0)
            {
                onionStart();
            }
            break;
        default:
            break;
    }
}

[[nodiscard]] const Row* rowAt(int r)
{
    const int i = grid.first + r;
    return i >= 0 && i < static_cast<int>(grid.rows.size()) ? &grid.rows[static_cast<za::SizeT>(i)] : nullptr;
}

const char* problemsLabel(int slot)
{
    if (slot >= 9 && slot < 9 + rowsShown * 3)
    {
        const Row* r = rowAt((slot - 9) / 3);
        if (!r)
        {
            return slot == 9 && grid.rows.empty() ? "(no rows)" : "";
        }
        switch ((slot - 9) % 3)
        {
            case 0:
                return va("%s %s %s%s",
                          agpose::kindName(r->kind),
                          agpose::classTitle(r->klass),
                          agpose::poseName(r->klass, r->pose),
                          agpose::isStrike(r->pose) ? va(" %d", r->phase) : "");
            case 1:
                return r->text;
            default:
                return "Go";
        }
    }
    switch (slot)
    {
        case 0:
            return "Scan All";
        case 1:
            return "Scan This Class";
        case 2:
            return "Scan This Humanoid";
        case 3:
            return grid.fixRound >= 0 ? "Fixing..." : "Auto-Fix This Key";
        case 4:
            return "Stop";
        case 5:
            return "Clear";
        case 6:
            return "< Newer";
        case 7:
            // (rigsolve: the scan's progress and the rows' count here: slot 2 is Scan This Humanoid, slot 4 Stop)
            return grid.scanning
                       ? va("scanning %s (%d)", agpose::classTitle(agpose::classOrder[grid.scanClassI]), grid.scanCount)
                   : grid.rows.empty()
                       ? "Rows: 0"
                       : va("%d-%d of %d",
                            grid.first + 1,
                            za::min(grid.first + rowsShown, static_cast<int>(grid.rows.size())),
                            static_cast<int>(grid.rows.size()));
        case 8:
            return "Older >";
        default:
            return "";
    }
}

void problemsPress(int slot)
{
    if (slot >= 9 && slot < 9 + rowsShown * 3)
    {
        const Row* r = rowAt((slot - 9) / 3);
        if (r && (slot - 9) % 3 == 2)
        {
            go(*r);
        }
        else if (r)
        {
            D::say(r->text);
        }
        return;
    }
    switch (slot)
    {
        case 0:
            scanStart(-1);
            break;
        case 1:
            if (D::subjectClass() >= 0)
            {
                scanStart(D::subjectClass());
            }
            break;
        case 2:
            scanStart(-1, true);
            break;
        case 4:
            if (grid.scanning)
            {
                scanEnd();
            }
            grid.fixRound = -1;
            break;
        case 3:
            fixStart();
            break;
        case 5:
            grid.rows.clear();
            grid.first = 0;
            break;
        case 6:
        case 8:
            grid.first = za::clamp(grid.first + (slot == 8 ? rowsShown : -rowsShown),
                                   0,
                                   za::max(0, static_cast<int>(grid.rows.size()) - rowsShown));
            break;
        default:
            break;
    }
}

// --- the self-test -----------------------------------------------------------------------------------------------------

struct Pages3Test
{
    int            step{-1};
    int            wait{0};
    bool           shots{false};
    int            subject{0};
    int            code{-1};
    glm::vec3      handWas{0.f};
    int            keys{0};
    Row            row;
    za::String     posesWas;
    testkit::Tally tally;
};
Pages3Test test; // seat-shared: the self-test's

void check(bool ok, const char* what)
{
    (void)test.tally.check(ok, "posestudio pages3", what);
    if (ok)
    {
        Con_Printf("posestudio pages3: PASS %s\n", what);
    }
}

void testEnd()
{
    test.step = -1;
    test.tally.verdict("posestudio pages3");
}

[[nodiscard]] float handGap(const Note& a, const Note& b)
{
    return glm::length(a.placed.hand[0].pos - b.placed.hand[0].pos) * a.space.scale;
}

} // namespace

const char* label(int page, int slot)
{
    switch (page)
    {
        case pages::Compare:
            return compareLabel(slot);
        case pages::Problems:
            return problemsLabel(slot);
        case pages::Pages:
            return slot < D::pageCount() && slot != D::pageCount() - 1 ? D::pageTitle(slot) : "";
        default:
            return "";
    }
}

bool live(int page, int slot)
{
    switch (page)
    {
        case pages::Compare:
            return slot == 11 ? ghost.have : slot == 17 ? onion.on : true;
        case pages::Problems:
            return slot >= 9   ? rowAt((slot - 9) / 3) != nullptr
                   : slot == 4 ? grid.scanning || grid.fixRound >= 0
                   : slot == 6 ? grid.first > 0
                   : slot == 8 ? grid.first + rowsShown < static_cast<int>(grid.rows.size())
                               : true;
        case pages::Pages:
            return slot < D::pageCount() - 1;
        default:
            return false;
    }
}

void press(int page, int slot)
{
    switch (page)
    {
        case pages::Compare:
            comparePress(slot);
            break;
        case pages::Problems:
            problemsPress(slot);
            break;
        case pages::Pages:
            if (slot < D::pageCount() - 1)
            {
                D::setPage(slot);
            }
            break;
        default:
            break;
    }
}

void entered(int page)
{
    if (page == pages::Problems)
    {
        grid.first = 0;
    }
}

void frame()
{
    gridFrame();
    if (grid.scanning)
    {
        scanTick();
    }
    jumpTick();
    fixTick();
    ghostTick();
    onionTick();
    ikGhosts();
    if (ghost.have && ghost.show && ghost.capture == 0 && !ghost.ab)
    {
        skeleton(ghost.note, glm::vec4{0.75f, 1.f, 0.55f, 0.55f});
    }
}

void stop()
{
    if (ghost.capture > 0 || ghost.previewing)
    {
        agpose::clearPreview();
    }
    ghost.capture    = 0;
    ghost.ab         = false;
    ghost.previewing = false;
    ghost.have       = false;
    if (onion.capturing >= 0)
    {
        D::setPhase(onion.restorePhase);
    }
    onion.capturing = -1;
    onion.forCode   = -1;
    grid.scanning   = false;
    grid.fixRound   = -1;
    grid.jumpPose   = -1;
    grid.on         = false;
    removeGrid();
}

bool isGrid(int ent)
{
    for (int i = 0; i < grid.count && ent > 0; i++)
    {
        if (grid.g[i].ent == ent)
        {
            return true;
        }
    }
    return false;
}

void note(const Note& n)
{
    for (int i = 0; i < grid.count; i++)
    {
        if (grid.g[i].ent == n.ent)
        {
            grid.g[i].note      = n;
            grid.g[i].noteFrame = host_framecount;
        }
    }
}

bool hold(int ent, int kind, int klass, glm::vec3& out)
{
    (void)kind;
    for (int i = 0; i < grid.count; i++)
    {
        if (grid.g[i].ent != ent)
        {
            continue;
        }
        grid.g[i].klass = klass;
        if (edict_t* e = edictOf(ent))
        {
            e->v.velocity[0] = e->v.velocity[1] = e->v.velocity[2] = 0.f;
            e->v.angles[1]                                         = grid.stageYaw;
            e->v.takedamage                                        = 0.f;
            const progs::FieldOffsets& f                           = progs::fields();
            glm::vec3                  at{0.f};
            const bool                 aimed = pages::aimTarget(at);
            if (f.vr_rs_aim >= 0 && f.vr_rs_aimon >= 0)
            {
                progs::setFieldVec(e, f.vr_rs_aim, at); // (aimed as the subject is, at the same target)
                progs::setFieldFloat(e, f.vr_rs_aimon, aimed ? 1.f : 0.f);
            }
        }
        int       poses[agpose::NumPoses];
        const int np = agpose::posesOf(klass, poses, agpose::NumPoses);
        bool      ok = false;
        for (int p = 0; p < np; p++)
        {
            ok = ok || poses[p] == grid.holdPose;
        }
        out = ok ? glm::vec3{static_cast<float>(grid.holdPose), static_cast<float>(grid.holdPhase), 0.f}
                 : glm::vec3{static_cast<float>(agpose::Carry), 0.f, 0.f};
        return true;
    }
    return false;
}

// vr_posestudio_test_pages3 (the studio on, a shotgun grunt within reach: quakevr/scenarios/posestudio_pages.txt;
// `shots`: screenshots of the Compare and Problems pages too): Compare's grid, a Ghost of the key before an edit and
// A/B, the IK ghost, the onion skin of a strike, Auto-Fix of a key pushed out of reach, Scan This Class and Go, then
// Cancel. Frame-driven; ends on "posestudio pages3: N passed, M failed".
void testStart()
{
    if (Cmd_Argc() > 1 && !q_strcasecmp(Cmd_Argv(1), "verdict"))
    {
        check(ZA_STRCMP(vr_agrunt_poses.string, test.posesWas.cStr()) == 0, "Cancel: the pose keys as on entering");
        check(grid.count == 0 && !grid.on && !ghost.previewing, "Cancel: the grid removed, no preview");
        testEnd();
        return;
    }
    test       = Pages3Test{};
    test.step  = 0;
    test.shots = Cmd_Argc() > 1 && !q_strcasecmp(Cmd_Argv(1), "shots");
    Con_Printf("posestudio pages3: started\n");
}

void testFrame()
{
    if (test.step < 0)
    {
        return;
    }
    const Note* n     = D::subject();
    const int   klass = D::subjectClass();
    test.wait++;
    const auto next = [](int step)
    {
        test.step = step;
        test.wait = 0;
    };
    constexpr int PageExtra = 5; // (the studio's own pages before the pages': Pose, Grips, Keys, View, Snapshots)
    const auto    timeout   = [](int frames, const char* what)
    {
        if (test.wait > frames)
        {
            check(false, va("timed out waiting for %s", what));
            testEnd();
        }
    };
    switch (test.step)
    {
        case 0: // the subject; Compare on
            if (n && klass >= 0 && n->slot >= 0)
            {
                test.posesWas = za::String{vr_agrunt_poses.string};
                test.subject  = n->ent;
                D::setPage(PageExtra + pages::Compare);
                check(D::extraPage() == pages::Compare, "the Compare page shown");
                compare::press(pages::Compare, 0);
                if (test.shots)
                {
                    Cbuf_AddText("vr_mock_look 20 40\n");
                }
                next(1);
            }
            timeout(600, "the subject");
            break;
        case 1: // the grid spawned, noted, held in the subject's key and settled
        {
            int nFresh = 0;
            for (int i = 0; i < grid.count; i++)
            {
                nFresh += fresh(grid.g[i]) && grid.g[i].klass == klass ? 1 : 0;
            }
            if (n && grid.count > 0 && nFresh == grid.count && host_framecount - grid.holdSince > settle)
            {
                check(true, va("Compare: %d other kinds beside the subject, noted, in its class", grid.count));
                check(n->ent == test.subject, "Compare: the subject stays the subject");
                check(!isGrid(n->ent) && ZA_STRSTR(compare::label(pages::Compare, 2), "Their Problems") != nullptr,
                      "Compare: their problems counted");
                // an edit: the right hand's place 6 units on (one undo step); the Ghost of the key before it
                test.code = agpose::editTarget(shownCode());
                D::pushUndo();
                agpose::Key k = agpose::value(test.code);
                k.v[agpose::RPos].x += 6.f;
                agpose::set(test.code, k);
                compare::press(pages::Compare, 5); // (Source >: Before Last Edit)
                check(ghost.source == 1, "Source >: Before Last Edit");
                next(2);
            }
            timeout(600, "the Compare grid");
            break;
        }
        case 2:
            if (test.wait == settle)
            {
                compare::press(pages::Compare, 9);
                check(ghost.capture > 0, "Capture: under way");
            }
            if (test.wait > settle && ghost.have && test.keys == 0)
            {
                test.keys = test.wait; // (kept: the subject shows its own key again once settled)
            }
            if (test.keys > 0 && test.wait > test.keys + settle && n)
            {
                test.handWas = n->placed.hand[0].pos;
                check(handGap(ghost.note, *n) > 2.f,
                      va("Ghost: the key before the edit kept (its hand %.1f units off the key now)",
                         static_cast<double>(handGap(ghost.note, *n))));
                compare::press(pages::Compare, 11);
                check(ghost.ab, "A/B: on");
                next(3);
            }
            timeout(600, "the ghost");
            break;
        case 3:
            if (n && test.wait > settle)
            {
                check(handGap(ghost.note, *n) < 1.f,
                      va("A/B: the subject shows the ghost's key (%.2f units)",
                         static_cast<double>(handGap(ghost.note, *n))));
                compare::press(pages::Compare, 11);
                next(4);
            }
            break;
        case 4:
            if (n && test.wait > settle)
            {
                check(!ghost.ab && handGap(ghost.note, *n) > 2.f, "A/B off: the key again");
                compare::press(pages::Compare, 12);
                next(5);
            }
            break;
        case 5:
            if (test.wait > 2)
            {
                check(ghost.ik[0] && ghost.ikGap[0] >= 0.f,
                      va("IK Ghost: Right: the set place measured (%.2f units off)", static_cast<double>(ghost.ikGap[0])));
                // the onion skin of the first strike
                pages::press(pages::Strike, 2);
                check(agpose::isStrike(D::pose()), "a strike shown (the Strike page's Strike >)");
                compare::press(pages::Compare, 15);
                next(6);
            }
            break;
        case 6:
            if (test.wait > 2 && onion.capturing < 0 && onion.n > 0)
            {
                bool all = true;
                for (int i = 0; i < onion.n; i++)
                {
                    all = all && onion.have[i];
                }
                check(all, va("Onion Skin: the strike's %d keys taken", onion.n));
                check(D::phase() == onion.restorePhase, "Onion Skin: the key shown again");
                check(onion.n >= 2 && handGap(onion.notes[0], onion.notes[1]) > 0.5f, "Onion Skin: its keys' arms differ");
                if (test.shots)
                {
                    Cbuf_AddText("screenshot\n");
                }
                // Auto-Fix: the Aim key's right hand pushed 40 units on, out of reach
                D::setPose(agpose::Aim);
                D::setPage(PageExtra + pages::Problems);
                test.code = agpose::editTarget(shownCode());
                D::pushUndo();
                agpose::Key k = agpose::value(test.code);
                k.v[agpose::RPos].x += 40.f;
                agpose::set(test.code, k);
                next(7);
            }
            timeout(72 * 30, "the onion skin");
            break;
        case 7:
            if (n && test.wait > settle + 4)
            {
                char           text[160];
                const unsigned flags = rigstudio::keyProblems(*n, text, sizeof(text));
                check((flags & 1u) != 0, va("a key out of reach: %s", text));
                compare::press(pages::Problems, 3);
                check(grid.fixRound >= 0, "Auto-Fix: under way");
                next(8);
            }
            break;
        case 8:
            if (n && grid.fixRound < 0)
            {
                char           text[160];
                const unsigned flags = rigstudio::keyProblems(*n, text, sizeof(text));
                check((flags & rigstudio::autoFixIssues) == 0, va("Auto-Fix: in reach (%s)", grid.fixReport));
                // (rigsolve: Scan This Humanoid, the third button: this kind alone; Stop, the fifth)
                compare::press(pages::Problems, 2);
                const bool one = grid.scanning && grid.scanOwn && grid.scanOnly < 0;
                compare::press(pages::Problems, 4);
                check(one && !grid.scanning && !ZA_STRCMP(compare::label(pages::Problems, 2), "Scan This Humanoid") &&
                          !ZA_STRCMP(compare::label(pages::Problems, 4), "Stop"),
                      "Scan This Humanoid: this kind alone, every class; stopped by Stop");
                compare::press(pages::Problems, 1);
                check(grid.scanning, "Scan This Class: under way");
                next(9);
            }
            timeout(72 * 30, "Auto-Fix");
            break;
        case 9:
            if (!grid.scanning)
            {
                check(grid.scanCount > 0, va("Scan This Class: %d keys measured", grid.scanCount));
                if (test.shots)
                {
                    Cbuf_AddText("screenshot\n");
                }
                if (const Row* r = rowAt(0))
                {
                    test.row = *r;
                    compare::press(pages::Problems, 11);
                    next(10);
                }
                else
                {
                    Con_Printf("posestudio pages3: no rows with problems: Go not tried\n");
                    next(11);
                }
            }
            timeout(72 * 300, "the scan");
            break;
        case 10:
            if (n && grid.jumpPose < 0 && n->kind == test.row.kind && D::subjectClass() == test.row.klass)
            {
                check(D::pose() == test.row.pose && D::phase() == test.row.phase,
                      va("Go: %s %s %s shown",
                         agpose::kindName(test.row.kind),
                         agpose::classTitle(test.row.klass),
                         agpose::poseName(test.row.klass, test.row.pose)));
                next(11);
            }
            timeout(900, "Go");
            break;
        case 11:
            compare::press(pages::Problems, 5);
            check(grid.rows.empty(), "Clear: no rows");
            D::setPage(PageExtra + pages::Compare);
            compare::press(pages::Compare, 0);
            next(12);
            break;
        case 12:
            if (test.wait > 2)
            {
                check(grid.count == 0 && !grid.on, "Compare: Off: the grid removed");
                Cbuf_AddText("vr_posestudio_cancel\nvr_posestudio_test_pages3 verdict\n");
                next(13);
            }
            break;
        default:
            break; // (13: the verdict is the cancel's)
    }
}

} // namespace qvr::posestudio::compare
