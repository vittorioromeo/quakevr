// vr_rigstudio_qol.cpp -- the Rig Studio's posing helpers (2026-11-30, rigqol; RIGSTUDIO.md "Posing helpers";
// archive/ROUND26.md "rigqol"): the Problems window (every kind x class x key with an issue, a jump to each, refreshed
// live; Scan All), the Compare grid (every armed kind beside the subject holding the same class, live), the Ghost (a
// faint copy of the shipped key, the key before the last edit, the previous key or another kind's, over the subject; J
// swaps A/B), Undo History and named Snapshots, Auto-Fix (a key nudged until its hands reach and leave the body), the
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
#include "cvars/vr_cvars_agrunt.hpp"
#include "tunables/vr_tunables_misc_r.hpp" // (rigauto2: the Problems' tiers, Auto-Fix's most move: vr_rigqol_*)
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
#include "vr_agoffgrip.hpp"
#include "vr_posestudio.hpp"
#include "vr_view.hpp"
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
#include "Zancle/Base/Strncmp.hpp"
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
constexpr int   scanFeedAll    = 400;
constexpr int   scanSettleMost = 96; // ... and the scan's at most, waiting for every second grip to settle (rigauto1b)
constexpr int   captureFrames  = 20; // ... a ghost's key shown before its arms are kept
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
    // (rigsolve) the off hand's pose key offset far off its grip, and its hand off the gun or out of reach: the cause
    // named, in place of the reach and the let go it makes (Reset zeroes the offset; not Auto-Fix's: the hand let go)
    IssueFar = 128u,
};
constexpr int         numIssues = 8;
constexpr const char* issueNames[numIssues] =
    {"hand out of reach",
     "hand in the body",
     "wrist at its limit",
     "elbow at its limit",
     "off hand off its grip",
     "aim off target",
     "weapon through the head",
     "off-hand offset far off"};
constexpr const char* issueUnits[numIssues] = {"u", "u", "deg", "deg", "u", "deg", "u", "u"};
// The thresholds (units, degrees): below them nothing is said
// (the elbow's pole: off it by 45-140 degrees on every shipped key, its wrist's or shoulder's cost winning: a hint, not
// a fault; measured and shown in the readout, never listed)
constexpr float issueAt[numIssues] = {0.5f, 0.5f, 5.f, 1000.f, 2.f, 3.f, 3.5f, 0.f};
constexpr float issueHair          = 0.01f;
// The issues Auto-Fix moves a key for (the head's and the aim's are hand work)
constexpr unsigned fixable = IssueReach | IssuePushed | IssueWrist | IssueGrip;

// (rigsolve3) Why a hand is off its goal by its "reach" (agarms::Placed's shares of it), said in its row in place of
// "hand out of reach": on his keys 67 of those were the AD Crossbow Knight's weapon hand turned out of a torso proxy
// too wide, 26 a hand too NEAR its shoulder (the AD kinds' elbows fold no further), the rest an arm at its IK
// stretch's most. A row's `why`: the cause, + whyLeft for the left hand.
enum ReachWhy : int
{
    WhyNone = 0,
    WhyArm,      // past its arm, the IK stretch at its most
    WhyTorso,    // its wrist turned out of the torso (its upper arm's skin in it)
    WhyShoulder, // brought towards its shoulder's cone
    WhyNear,     // nearer its shoulder than its elbow folds: moved out
    WhyMoment,   // only at a moment of a moving pose (a run's bob), none as it stands
};
constexpr int whyLeft = 16;

// The Problems window's triage (rigauto2; archive/ROUND26.md "rigauto2"): each issue's tier by its size (vr_rigqol_*
// tunables), the small and cosmetic ones hidden unless shown
enum Tier : int
{
    TierCosmetic = 0,
    TierSmall    = 1,
    TierBig      = 2,
    NumTiers     = 3
};
constexpr const char* tierNames[NumTiers] = {"cosmetic", "small", "big"};
// ... the poses' groups, in its order: the everyday stances, the strikes, the rare poses (a bayonet's thrust, the
// shove, the pickup, the cast, the dazzle shield)
enum PoseGroup : int
{
    GroupStances = 0,
    GroupStrikes = 1,
    GroupRare    = 2,
    NumGroups    = 3
};
constexpr const char* groupNames[NumGroups] = {"stances", "strikes", "rare poses"};
constexpr int         deathKnight           = 3; // (the one kind that casts: QC VR_AM_HasSpell's row)
constexpr int         maxHits               = agpose::numClassOrder;
constexpr int         fixMostRounds         = 6;    // Auto-Fix's most rounds a key
constexpr float       fixMargin             = 0.3f; // units past a miss Auto-Fix moves a part (the reach band's edge)
constexpr float       fixTurnMargin         = 2.f;  // degrees past a wrist's turn back

// One class's measure of a key
struct Hit
{
    int      klass{0};
    unsigned flags{0};
    float    worst[numIssues]{};
    bool     letGo{false}; // the off hand let go of its second grip (out of its reach: by design, not a problem)
    bool     live{false};  // last measured live (else by a scan)
    int      why{0};       // (rigsolve3) its reach's cause (ReachWhy, + whyLeft)
    int useGrip{0}; // (rigsolve) another two-handed hotspot of its weapon in reach while its off hand is not (0 none)
};

// One row per key edited (agpose::sourceCode: a shared Pickup or Cast, a shared Dazzle Shield, a gun category on its
// rifle's key listed once), its classes' measures summed
struct Row
{
    int      owner{-1};
    int      kind{0}, klass{0}, pose{0}, phase{0}; // (klass: the class it is worst in, the one Go jumps to)
    unsigned flags{0};
    float    worst[numIssues]{};
    bool     live{false};
    bool     letGo{false};
    int      useGrip{0}; // (rigsolve: a class's offer of another hotspot; the button goes to that class)
    int      why{0};     // (rigsolve3: its worst reach's cause)
    int      tier{TierCosmetic};
    float    size{0.f}; // its worst issue over its big threshold (the order within a tier)
    Hit      hits[maxHits];
    int      numHits{0};
};

// Auto-Fix's keys (rigauto2): each held on the subject, moved by its measured misses round by round until its issues
// are gone, no better, or the move too big (put back: hand work)
enum FixStatus : int
{
    FixWaiting = 0,
    FixDone,
    FixBetter,
    FixHand,
    FixNoHold,
    FixNothing,
    NumFixStatus
};
constexpr const char* fixStatusNames[NumFixStatus] =
    {"waiting", "fixed", "better, not all", "needs hand work", "never held", "nothing to fix"};

struct FixJob
{
    int      owner{-1}, edit{-1}; // the row's key, and the key edited (This Class Only: the class's own)
    int      kind{0}, klass{0}, pose{0}, phase{0};
    unsigned before{0}, after{0};
    float    beforeW[numIssues]{}, afterW[numIssues]{};
    bool     beforeLetGo{false}; // (rigsolve3) its off hand had let go before the first round
    int      status{FixWaiting};
    float    moved{0.f}, turned{0.f};
    int      rounds{0};
};

struct Fixer
{
    za::Vector<FixJob> jobs;
    int                i{-1};   // the job under way (-1 none)
    int                step{0}; // 0 holding its key, 1 its rounds
    int                wait{0};
    agpose::Key        key0;           // the edited key before the job
    bool               preview{false}; // a batch: every key put back when done, Apply lays the result on (one undo)
    bool               ready{false};   // ... done, its results shown until Apply or Discard
    za::String         before, after;  // vr_agrunt_poses before the batch and after it
    char               report[220]{};
    float              testWay{1.f}; // (vr_rigstudio_test_autofix: -1, every move the wrong way: a worse key put back)
};

// (rigsolve3) A humanoid's arrival at a key (arrivals): the key, the frame it came to it, its take given.
struct Arrival
{
    long long key{-1};
    int       at{0};
    int       took{-1}; // the frame its second grip was first taken (-1: not)
    bool      done{true};
};

struct GridEnt
{
    int              ent{0};
    int              tkind{-1};           // its toolgun kind (the spawn list's row)
    int              kind{-1}, klass{-1}; // as QC tells them (its hold query)
    posestudio::Note note;
    int              noteFrame{-1};
    glm::vec3        offset{0.f}; // where it stands from the subject's place (its aim target moved as far: rigposes)
    Arrival          arrive;      // (rigsolve3: its arrival at the key held)
};

// A held key's verdict (rigposes: the scan's and the subject's the same): the measure once it stands still
// (judgeStable frames alike), else, a pose that never does (the run's bob), the worst over judgeWindow frames (one
// bob and more).
constexpr int   judgeStable        = 12;
constexpr int   dazzleSettleFrames = 96; // a scan's wait for the Dazzle Shield to stand (its rise)
constexpr int   judgeWindow        = 62;
constexpr float judgeAlike         = 0.02f;
// (rigsolve: ... and its hands where they were, within this a frame: a run's bob moves them 0.07 a frame at its
// fastest, and its reach is none for most of a bob: twelve quiet frames were "standing still, no problem" or not
// by where in the bob the verdict began, so a Run row came and went between a scan and Go)
constexpr float judgeHandStill = 0.01f;
struct Judge
{
    int       frames{0}, stable{0};
    unsigned  last{0}, acc{0};
    float     lastW[numIssues]{}, accW[numIssues]{};
    bool      lastLetGo{false}, accLetGo{false};
    bool      done{false};
    glm::vec3 lastHand[2]{glm::vec3{0.f}, glm::vec3{0.f}};
    float     lastStretch{0.f};
};

// `vr_rigstudio_qol gocheck`: every listed row opened as Go does, the subject's verdict against the scan's.
struct GoRow
{
    int      kind{0}, klass{0}, pose{0}, phase{0};
    unsigned flags{0};
};
struct GoCheck
{
    za::Vector<GoRow> rows;
    int               i{-1}, wait{0};
    int               same{0}, vanished{0}, changed{0}, unheld{0};
    Judge             judge;
    bool              judging{false};
};

// `vr_rigstudio_qol usegrip` (rigsolve3): each listed row's Use grip N pressed as its button does (one row a weapon
// class and kind), the subject's verdict with the pick against the scan's, the pick put back.
struct GripRow
{
    int      kind{0}, klass{0}, pose{0}, phase{0}, nth{0};
    unsigned flags{0};
    float    reach{0.f}, slid{0.f};
    bool     letGo{false};
};
struct GripCheck
{
    za::Vector<GripRow> rows;
    int                 i{-1}, wait{0};
    int                 offered{0}, solved{0}, better{0};
    Judge               judge;
    bool                judging{false};
    za::String          before; // vr_agrunt_offgrips before the check
};

// `vr_rigstudio_test_grid` (rigposes): every way out of the Compare grid and a scan leaves no humanoid behind.
struct GridTest
{
    int            phase{-1}, wait{0};
    int            base{0};
    int            swept{0}; // how many the sweeps removed (sweepStrays)
    testkit::Tally c;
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
    za::String offGrips; // (riggrip: vr_agrunt_offgrips; a fifth piece, written only when not empty)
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
    bool           autofix{false}; // vr_rigstudio_test_autofix (rigauto2), else vr_rigstudio_test_qol
    agpose::Key    key1;           // (autofix: a second key's start, the Carry's)
    float          reach0{0.f};    // (autofix: the wrong-way key's reach as listed)
    int            tries{0};       // (autofix: frames its first row was waited for)
};

struct Qol
{
    bool showProblems{false}, showCompare{false}, showGhost{false}, showSnaps{false}, showHistory{false};
    // The Compare grid
    bool      grid{false};
    int       gridClass{-1}; // the class it was spawned for (-1 none)
    int       gridFor{-1};   // ... and the subject's kind then
    GridEnt   g[gridMax];
    int       gridCount{0};
    int       holdPose{-1}, holdPhase{0}; // what the grid is held in now
    Arrival   arrive;                     // (rigsolve3: the subject's arrival at the window's key)
    int       settleUntil{0}; // (rigsolve: the subject's key changed to or from the Dazzle Shield: no verdict before)
    GripCheck gripCheck;      // (rigsolve3: `vr_rigstudio_qol usegrip`)
    int       holdSince{0};   // the frame that began
    // (rigcopy) The Copy Pose window's stand-ins: the grid made of these (kind, class) humanoids instead of the
    // Compare window's row (g[i] is list[i]'s; one its kind holds no weapon for has no entity), held in listHold's
    // key (else the window's); gridList: the grid standing now is the list's
    StandIn list[gridMax];
    int     listN{0};
    bool    listDirty{false}, listHold{false}, gridList{false};
    // Problems
    za::Vector<Row> rows;
    za::Vector<int> order; // the rows shown, sorted (rebuilt when a row changes)
    bool            ordered{false};
    int             fKind{-1}, fClass{-1}, fIssue{-1}, fGroup{-1}; // the filters (-1 all)
    bool            showSmall{false}, showCosmetic{false}, showLetGo{false};
    bool classOnly{false}; // Auto-Fix edits the class's own key (a shared key's override, a gun category's own)
    bool scanning{false};
    bool scanDump{false}; // (rigauto1: `vr_rigstudio_qol scandump`: every key's measures printed, rigqol key:)
    // (rigauto1's contact sheets: `shot <class> <pose> <phase>` queued, `shots` takes each settled grid's
    // screenshot in turn, then says "rigqol shots: done")
    int shotSpec[32][3]{};
    int shotN{0}, shotI{-1}, shotWait{0};
    int shotEnt{-1}, shotFrame{0}; // (rigauto1b: the grid humanoid being shot, the frame its camera was set)
    // (rigauto2's `vr_rigstudio_qol measure`: 1 the scan before, 2 Fix All Big kept, 3 the scan after; 0 none)
    int        measure{0};
    za::String afterScan,
        afterFix; // (`vr_rigstudio_qol afterscan <commands>`: run once the next scan ends: its screenshots)
    int scanClassI{0}, scanPoseI{0}, scanPhase{0}, scanWait{0}, scanOnly{-1}, scanCount{0};
    int scanPoses[agpose::NumPoses]{};
    int scanNp{0};
    // (rigposes) Scan This Humanoid: the one toolgun kind scanned (-1 every kind); the grid as it was before the scan
    // (put back when it ends, however it ends); the Compare window seen open (its closing takes the grid away)
    int      scanKind{-1};
    int      scanPrevPose{-1}; // the pose held before this key (the Dazzle Shield's fall waited for)
    bool     gridBefore{false};
    bool     compareOpen{false};
    bool     sweepDue{false}; // a save was loaded: its stand-ins swept on the next server frame
    Judge    judge[gridMax];
    Judge    liveJudge;
    Judge    fixJudge; // (rigsolve4: Auto-Fix's verdict of the key under way, a round's)
    int      liveJudgeSince{-1};
    GoCheck  go;
    GridTest gt;
    // Jump to: the pose wanted once the subject holds the kind and class
    int                  jumpKind{-1}, jumpClass{-1}, jumpPose{-1}, jumpPhase{0}, jumpWait{0};
    Modal                modal;
    Ghost                ghost;
    za::Vector<NamedSet> sets;
    bool                 setsRead{false};
    char                 setName[64]{"snapshot"};
    Fixer                fix; // Auto-Fix
    // The views
    bool             ortho{false}, isolate{false};
    bool             keptWorld{false};
    float            keepWorld{1.f};
    RigstudioQolTest t;
    // (rigsolve) a row's "Use grip N": picked once the subject holds the row's key (Go's jump done), or dropped
    int  pendGrip{0}, pendGripUntil{0};
    bool pendFar{false}; // (`vr_rigstudio_qol fargrip`, waiting for the subject's key)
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
    {agpose::Sword, {13, 17}, 2, false},       // (rigsplit: the sword, the crowbar)
    {agpose::Axe, {2, 101}, 2, false},         // (the axe, AD's shadow axe)
    {agpose::Hammer, {3, 115, 116}, 3, false}, // (Mjolnir, AD's hammer and mace: where its Weapon Hold is one hand)
    {agpose::Melee2, {18, 3, 115, 116, 117}, 5, false},
    {agpose::Saw, {WID_CHAINSAW}, 1, false},
    {agpose::TwoMelee, {2, 13, 17, 101}, 4, true},
    {agpose::Pole, {106}, 1, false}, // (the spear: QC VR_AG_CODE_SPEAR; rigspear)
};

// Melee weapon `code`'s one-handed class (rigsplit: QC VR_AGP_TellClass on the toolgun's codes: 101 AD's shadow axe,
// 110 + k AD's melee kinds, its hammer 5, its mace 6, the phantom's sword 7; else the weapon's id): Sword, Axe, Hammer.
[[nodiscard]] int oneHandedOfCode(int code)
{
    const int  wid   = code >= 110 ? WID_SWORD : code == 101 ? WID_AXE : code;
    const int  kind  = code >= 110 ? code - 110 : 0;
    const bool heavy = wid == WID_SWORD
                           ? (kind == 5 || kind == 6 || kind == 7)
                           : (wid == WID_AXE || wid == WID_MJOLNIR || wid == WID_CHAINSAW || wid == WID_SUPERAXE);
    return agpose::oneHandedClass(meleetell::weaponClass(heavy, static_cast<float>(wid), static_cast<float>(kind)));
}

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
        return agholds::poseClass(tk, code, nullptr); // (the knights: the grunt's, as the game's; riggrip)
    }
    if (code == WID_CHAINSAW)
    {
        return agpose::Saw;
    }
    if (twohand::poleWeapon(weapons::slotForName(toolgun::armed::weaponModel(code))))
    {
        return agpose::Pole;
    }
    // (riggrip: the knights hold as the grunt's Weapon Holds say, as in the game (agholds::hands); the enforcer's were
    // read for them before, so a hammer the grunt's hold made one-handed had no Hammer cell for a knight)
    return agholds::hands(tk, code, nullptr) == 2 ? static_cast<int>(agpose::Melee2) : oneHandedOfCode(code);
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
    q.gridList  = false;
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

// One of the grid's humanoids spawned beside the subject (place `slot`: 0 the nearest on its right, 1 on its left,
// 2 the next on its right ...) into `g`; false: not spawned.
bool gridSpawn(GridEnt& g, int tk, int c1, int c2, int slot)
{
    const float     y = st.stageYaw * deg;
    const glm::vec3 right{za::sin(y), -za::cos(y), 0.f};
    const float     side = (slot % 2) ? -1.f : 1.f;
    const glm::vec3 at = st.stage + right * (side * gridGap * static_cast<float>(slot / 2 + 1)) + glm::vec3{0.f, 0.f, 25.f};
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
    g          = GridEnt{};
    if (!e)
    {
        return false;
    }
    e->v.takedamage = 0.f;
    g.ent           = NUM_FOR_EDICT(e);
    g.tkind         = tk;
    g.offset        = at - (st.stage + glm::vec3{0.f, 0.f, 25.f});
    return true;
}

// (rigcopy) The Copy Pose window's stand-ins: each of the list's (kind, class) humanoids, in the list's order.
void spawnList()
{
    removeGrid();
    toolgun::armed::refresh();
    int slot = 0;
    for (int i = 0; i < q.listN; i++)
    {
        int       c1 = 0, c2 = 0;
        const int tk = q.list[i].kind;
        q.g[i]       = GridEnt{};
        if (tk >= 0 && tk < toolgun::armed::kindCount() && weaponsFor(tk, q.list[i].klass, c1, c2) &&
            gridSpawn(q.g[i], tk, c1, c2, slot))
        {
            slot++;
        }
        q.g[i].tkind = tk;
    }
    q.gridCount = q.listN;
    q.gridClass = -1;
    q.gridFor   = subjectTk();
    q.gridList  = true;
    q.listDirty = false;
    q.holdSince = host_framecount;
    Con_Printf("rigstudio qol: %d stand-ins for Copy Pose\n", slot);
}

void spawnGrid(int klass)
{
    removeGrid();
    toolgun::armed::refresh();
    const int own  = subjectTk();
    int       slot = 0;
    for (int tk = 0; tk < toolgun::armed::kindCount() && q.gridCount < gridMax; tk++)
    {
        int c1 = 0, c2 = 0;
        if ((tk == own && !q.scanning) || (q.scanning && q.scanKind >= 0 && tk != q.scanKind) ||
            !weaponsFor(tk, klass, c1, c2))
        {
            continue;
        }
        if (gridSpawn(q.g[q.gridCount], tk, c1, c2, slot))
        {
            q.gridCount++;
        }
        slot++;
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

// What a note's arms say is wrong (each issue's measure in `worst`), the subject's aim too when `aimed`; `letGo`: the
// off hand let go of its second grip (out of reach: the hold's own letting go, by design; rigauto2: told apart, not a
// problem).
unsigned rigstudioQolMeasure(const posestudio::Note& n, float* worst, bool subject, bool* letGo = nullptr)
{
    if (letGo)
    {
        *letGo = n.t.second && !n.placed.held2;
    }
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
        worst[4] = P.held2 ? P.slid : 0.f; // (let go: `letGo`)
    }
    if (n.t.second && n.t.offKeyed && (!P.held2 || P.reach[1] > issueAt[0]))
    {
        // (rigsolve: the keys' grip offset far off and the off hand not on its grip, or out of reach: that offset is
        // the cause, not the arm; the row says so, in place of the left hand's reach and of "lets go by design".
        // By its place alone: a large turn (his keys have 115 to 160 degrees on hands that hold) is no proof of a
        // cause; the Data window marks it all the same)
        const float place = glm::length(n.t.gripOff.pos);
        if (place > vr_rigqol_far_grip.value)
        {
            worst[7] = za::max(place, 0.1f);
            worst[0] = P.reach[0];
            if (letGo)
            {
                *letGo = false;
            }
        }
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
        // (rigposes: a hair past it is none: a reach brought in to its band's edge sits on the threshold, and
        // was listed or not by its last digit)
        flags |= worst[i] > at + issueHair ? 1u << i : 0u;
    }
    return flags;
}

// (rigsolve3) The studio's humanoids arrive at a key as the game's do from their Carry or Aim: holding. A second grip
// the off hand would keep once held is taken once as a key is arrived at (Go, a step, a scan's next key; not an edit of
// its values, never under a drag). agarms lets a held grip go a little further than it takes one (its slack), and
// whether a try passes its wrist's limit can turn on the arm's last solve (two stable states: Enforcer Chainsaw Shove
// wind-up, bend 98 held and 107 free, the limit between): which pose a key was shown after decided whether the hand
// held, and a scan's row could be none on Go. Arrived holding, what stands is what the game shows, the same whatever
// came before. (rigsolve s1 let go of every grip held by the slack alone instead: a hand off the gun in the studio
// where the game keeps it on.) No verdict is given while an arrival is due.
constexpr int arriveMost = 60; // frames from a key's arrival its take may still begin (a Go's new humanoid blending in)
constexpr int arriveTake = 12; // ... frames the take is given again (until the hand is on the grip)
constexpr int arriveSettle = 60; // ... and frames from there to the verdict: agarms' dwell (0.5 s) and ease (0.25 s),
                                 // so a hold that fails (Enforcer Chainsaw Shove wind-up: held, its wrist bends 127
                                 // degrees, past what a held grip keeps) has let go again, as it does in the game

// One humanoid's arrival fed the key it is on now (`key` < 0: on none, nothing due).
void arriveFeed(Arrival& a, long long key, const posestudio::Note& n, int ent, bool drag)
{
    if (key != a.key)
    {
        a.key  = key;
        a.at   = host_framecount;
        a.took = -1;
        a.done = key < 0;
    }
    if (a.done || drag)
    {
        return;
    }
    const int  since = host_framecount - a.at;
    const bool take  = n.t.second && !n.placed.held2 && n.placed.grip2Keep;
    if (since < settleFrames)
    {
        return; // (still on its way to the key: its targets the last pose's)
    }
    if (a.took < 0)
    {
        if (take)
        {
            a.took = host_framecount;
            agarms::secondTake(ent);
        }
        else if (!n.t.second || n.placed.held2 || since >= arriveMost)
        {
            a.done = true; // (no second grip, held already, or none it would keep)
        }
        return;
    }
    if (host_framecount - a.took < arriveTake)
    {
        if (take)
        {
            agarms::secondTake(ent); // (until the hand is on the grip: its dwell begun anew)
        }
        return;
    }
    a.done = host_framecount - a.took >= arriveTake + arriveSettle;
}

[[nodiscard]] long long arriveKeyOf(int ent, int kind, int klass, int pose, int phase)
{
    return ((((static_cast<long long>(ent) * 8 + kind) * 64 + klass) * 64 + (pose + 1)) * 16) + phase;
}

void arrivals()
{
    const bool drag = st.dragging || q.modal.on;
    // (the subject: once it holds the window's key, a Go's new humanoid spawned and equipped)
    arriveFeed(q.arrive,
               subjectHoldsKey() ? arriveKeyOf(st.note.ent, st.subjKind, st.subjClass, st.pdPose, keyPhase()) : -1,
               st.note,
               st.note.ent,
               drag);
    for (int i = 0; i < q.gridCount; i++)
    {
        GridEnt& g = q.g[i];
        if (g.noteFrame >= 0 && host_framecount - g.noteFrame <= 5)
        {
            arriveFeed(g.arrive,
                       arriveKeyOf(g.ent, za::max(g.kind, 0), za::max(g.klass, 0), q.holdPose, q.holdPhase),
                       g.note,
                       g.ent,
                       drag);
        }
    }
}

// ---- rigsolve: a far-off grip offset, its Reset; another hotspot in reach ----

// Whether key `code`'s own grip offset is far off (the row's Reset is its: a Run's row may show its stance's).
[[nodiscard]] bool keyFar(int code)
{
    agpose::Key k;
    return code >= 0 && agpose::isGunCategory(agpose::classOf(code)) && agpose::poseOf(code) != agpose::Dazzle &&
           agpose::get(code, k) && glm::length(k.v[agpose::GripPos]) > vr_rigqol_far_grip.value;
}

// Key `code`'s grip offset zeroed (its place and turn; the rest of the key kept), one undo step.
void resetFarGrip(int code)
{
    agpose::Key k = agpose::value(code);
    if (agpose::previewing(code))
    {
        agpose::clearPreview(); // (the scene's far offset is only shown: `vr_rigstudio_qol fargrip`)
    }
    pushPoseUndo(code);
    k.v[agpose::GripPos]  = glm::vec3{0.f};
    k.v[agpose::GripTurn] = glm::vec3{0.f};
    agpose::set(code, k);
    say("the off hand's grip offset reset: the hand on its hotspot");
}

// Another two-handed hotspot of the held gun that would solve the off hand (1..; 0 none) while it is slid back, off
// its grip or out of reach on the one in use. (rigsolve4) By a trial solve, not by distance: agarms tries each other
// hotspot as it tries the one in use, from the arm as it stands (agarms::Targets::trials); offered is one the hand
// would take anew and hold with nothing to list: no slide, no reach, no wrist turned back. (By distance 2 of 7 picks
// left the hand off the gun: a button that does not help is not offered.)
[[nodiscard]] bool useGripTrialSolves(const agarms::Placed& P, int i)
{
    return P.trialTake[i] && P.trialSlid[i] <= issueAt[4] && P.trialReach[i] <= issueAt[0] &&
           P.trialWrist[i] <= issueAt[2];
}

[[nodiscard]] int useGripFor(const posestudio::Note& n, int kind, int klass, int pose)
{
    const agarms::Placed& P = n.placed;
    if (!n.t.second || !P.on[0] || (P.held2 && P.slid <= issueAt[4] && P.reach[1] <= issueAt[0]) || n.prop <= 0 ||
        n.prop >= cl.num_entities || !cl_entities[n.prop].model)
    {
        return 0;
    }
    qmodel_t* gun   = cl_entities[n.prop].model;
    const int count = za::min(4, view::secondGripCount(gun));
    if (count < 2)
    {
        return 0;
    }
    bool      missing = false;
    const int inUse   = agoffgrip::inEffect(kind, n.slot, agpose::code(kind, klass, pose, 0), count, &missing);
    int       best    = 0;
    float     bestBy  = 1e9f;
    for (int i = 0; i < P.trials; i++)
    {
        const float by = P.trialSlid[i] + P.trialReach[i];
        if (P.trialNth[i] != inUse && P.trialNth[i] <= count && useGripTrialSolves(P, i) && by < bestBy)
        {
            best   = P.trialNth[i];
            bestBy = by;
        }
    }
    return best;
}

// (rigsolve3) The cause of a note's reach (ReachWhy + whyLeft; `listed`: the reach its verdict gave).
[[nodiscard]] int reachWhyOf(const posestudio::Note& n, float listed)
{
    const agarms::Placed& P = n.placed;
    const int             h = P.reach[1] > P.reach[0] ? 1 : 0;
    const float           r = P.reach[h];
    if (r <= issueAt[0])
    {
        return listed > issueAt[0] ? WhyMoment : WhyNone;
    }
    const int why = P.tooNear[h] > 0.5f * r   ? WhyNear
                    : P.cleared[h] > 0.5f * r ? WhyTorso
                    : P.limited[h] > 0.5f * r ? WhyShoulder
                                              : WhyArm;
    return why + (h == 1 ? whyLeft : 0);
}

// An issue's measure at which it is big (its units: vr_rigqol_big_*).
[[nodiscard]] float bigAt(int issue)
{
    return issue == 2 || issue == 5 ? vr_rigqol_big_deg.value
           : issue == 4             ? vr_rigqol_big_grip.value
                                    : vr_rigqol_big_u.value;
}

[[nodiscard]] int tierOf(int issue, float v)
{
    if (issue == 6 || issue == 7 || v >= bigAt(issue))
    {
        return TierBig; // (the barrel through the head: always)
    }
    const float smallAt = issue == 2 || issue == 5 ? vr_rigqol_small_deg.value
                          : issue == 4             ? 0.f
                                                   : vr_rigqol_small_u.value;
    return v >= smallAt ? TierSmall : TierCosmetic;
}

// The worst tier of the issues `flags` says (`size`: the worst measure over its big threshold).
[[nodiscard]] int tierOfFlags(unsigned flags, const float* worst, float* size)
{
    int   t = TierCosmetic;
    float s = 0.f;
    for (int i = 0; i < numIssues; i++)
    {
        if (flags & (1u << i))
        {
            t = za::max(t, tierOf(i, worst[i]));
            s = za::max(s, worst[i] / za::max(bigAt(i), 1e-3f));
        }
    }
    if (size)
    {
        *size = s;
    }
    return t;
}

[[nodiscard]] int poseGroup(int pose)
{
    if (pose == agpose::Carry || pose == agpose::Aim || pose == agpose::Run)
    {
        return GroupStances;
    }
    return pose == agpose::Pickup || pose == agpose::Cast || pose == agpose::Dazzle || pose == agpose::Shove ||
                   pose == agpose::Bayonet
               ? GroupRare
               : GroupStrikes;
}

// Whether kind `kind` ever takes pose `pose` (the Cast: only the death knight casts; posesOf gives every class's poses).
[[nodiscard]] bool kindTakes(int kind, int pose)
{
    return pose != agpose::Cast || kind == deathKnight;
}

// A row's sums from its classes' measures.
void rowSum(Row& r)
{
    r.flags     = 0;
    r.letGo     = false;
    r.useGrip   = 0;
    r.why       = 0;
    float reach = 0.f;
    for (int k = 0; k < numIssues; k++)
    {
        r.worst[k] = 0.f;
    }
    int   best = 0, bestTier = -1;
    float bestSize = -1.f;
    for (int i = 0; i < r.numHits; i++)
    {
        const Hit& h = r.hits[i];
        r.flags |= h.flags;
        r.letGo   = r.letGo || h.letGo;
        r.useGrip = h.useGrip > 0 ? h.useGrip : r.useGrip;
        if ((h.flags & IssueReach) && h.worst[0] > reach)
        {
            reach = h.worst[0];
            r.why = h.why;
        }
        for (int k = 0; k < numIssues; k++)
        {
            r.worst[k] = h.flags & (1u << k) ? za::max(r.worst[k], h.worst[k]) : r.worst[k];
        }
        float     s = 0.f;
        const int t = h.flags ? tierOfFlags(h.flags, h.worst, &s) : -1;
        if (t > bestTier || (t == bestTier && s > bestSize))
        {
            best     = i;
            bestTier = t;
            bestSize = s;
        }
    }
    r.klass   = r.hits[best].klass;
    r.live    = r.hits[best].live;
    r.tier    = tierOfFlags(r.flags, r.worst, &r.size);
    q.ordered = false;
}

void dropHit(za::SizeT ri, int hi)
{
    Row& r     = q.rows[ri];
    r.hits[hi] = r.hits[--r.numHits];
    if (r.numHits == 0)
    {
        q.rows.erase(q.rows.data() + ri);
        q.ordered = false;
        return;
    }
    rowSum(r);
}

// Class `klass`'s measure of kind `kind`'s key (pose, phase) laid on its key's row (made, changed, or dropped when it
// has none left).
void record(int          kind,
            int          klass,
            int          pose,
            int          phase,
            unsigned     flags,
            const float* worst,
            bool         live,
            bool         letGo   = false,
            int          useGrip = 0,
            int          why     = 0)
{
    if (!kindTakes(kind, pose))
    {
        return;
    }
    const int  owner = agpose::sourceCode(agpose::code(kind, klass, pose, phase));
    const bool any   = flags != 0 || letGo;
    // (the class's measure under another key before: its key since made its own, or put back on the shared one)
    for (za::SizeT i = q.rows.size(); i-- > 0;)
    {
        const Row& r = q.rows[i];
        if (r.owner != owner && r.kind == kind && r.pose == pose && r.phase == phase)
        {
            for (int h = 0; h < r.numHits; h++)
            {
                if (r.hits[h].klass == klass)
                {
                    dropHit(i, h);
                    break;
                }
            }
        }
    }
    za::SizeT ri = q.rows.size();
    for (za::SizeT i = 0; i < q.rows.size(); i++)
    {
        ri = q.rows[i].owner == owner ? i : ri;
    }
    if (ri == q.rows.size())
    {
        if (!any)
        {
            return;
        }
        Row r;
        r.owner = owner;
        r.kind  = kind;
        r.pose  = pose;
        r.phase = phase;
        q.rows.pushBack(r);
    }
    Row& r  = q.rows[ri];
    int  hi = -1;
    for (int h = 0; h < r.numHits; h++)
    {
        hi = r.hits[h].klass == klass ? h : hi;
    }
    if (!any)
    {
        if (hi >= 0)
        {
            dropHit(ri, hi);
        }
        return;
    }
    if (hi < 0)
    {
        if (r.numHits >= maxHits)
        {
            return;
        }
        hi = r.numHits++;
    }
    Hit& h    = r.hits[hi];
    h.klass   = klass;
    h.flags   = flags;
    h.letGo   = letGo;
    h.live    = live;
    h.useGrip = useGrip;
    h.why     = why;
    for (int k = 0; k < numIssues; k++)
    {
        h.worst[k] = worst[k];
    }
    rowSum(r);
}

// The row of kind `kind`'s key (class, pose, phase): its key's row.
[[nodiscard]] const Row* rowOf(int kind, int klass, int pose, int phase)
{
    const int owner = agpose::sourceCode(agpose::code(kind, klass, pose, phase));
    for (const Row& r : q.rows)
    {
        if (r.owner == owner)
        {
            return &r;
        }
    }
    return nullptr;
}

// ... that class's own measure in it (null: none).
[[nodiscard]] const Hit* hitOf(int kind, int klass, int pose, int phase)
{
    const Row* r = rowOf(kind, klass, pose, phase);
    for (int h = 0; r && h < r->numHits; h++)
    {
        if (r->hits[h].klass == klass)
        {
            return &r->hits[h];
        }
    }
    return nullptr;
}

// Whether row `r` is shown: a problem (not only a let go) of a tier shown, through the filters.
[[nodiscard]] bool filtered(const Row& r)
{
    bool inClass = q.fClass < 0;
    for (int h = 0; h < r.numHits && !inClass; h++)
    {
        inClass = r.hits[h].klass == q.fClass;
    }
    return inClass && (q.fKind < 0 || r.kind == q.fKind) && (q.fIssue < 0 || (r.flags & (1u << q.fIssue))) &&
           (q.fGroup < 0 || poseGroup(r.pose) == q.fGroup);
}

[[nodiscard]] bool shown(const Row& r)
{
    return r.flags && filtered(r) &&
           (r.tier == TierBig || (r.tier == TierSmall && q.showSmall) || (r.tier == TierCosmetic && q.showCosmetic));
}

// Row a before row b: stances, strikes, rare poses; the bigger tier; the bigger issue; the kind; the key.
[[nodiscard]] bool rowBefore(const Row& a, const Row& b)
{
    const int ga = poseGroup(a.pose), gb = poseGroup(b.pose);
    if (ga != gb)
    {
        return ga < gb;
    }
    if (a.tier != b.tier)
    {
        return a.tier > b.tier;
    }
    if (a.size != b.size)
    {
        return a.size > b.size;
    }
    return a.kind != b.kind ? a.kind < b.kind : a.owner < b.owner;
}

void orderRows()
{
    if (q.ordered)
    {
        return;
    }
    q.order.clear();
    for (za::SizeT i = 0; i < q.rows.size(); i++)
    {
        if (!shown(q.rows[i]))
        {
            continue;
        }
        // (insertion: a scan's rows come mostly in order)
        q.order.pushBack(static_cast<int>(i));
        for (za::SizeT j = q.order.size() - 1; j > 0 && rowBefore(q.rows[q.order[j]], q.rows[q.order[j - 1]]); j--)
        {
            const int s    = q.order[j];
            q.order[j]     = q.order[j - 1];
            q.order[j - 1] = s;
        }
    }
    q.ordered = true;
}

struct Summary
{
    int big[NumGroups]{};
    int bigAll{0}, small{0}, cosmetic{0}, letGo{0}, keys{0};
    int below{0};           // (rigsolve3) the keys whose problems are all too small to see, not listed: not in `keys`
    int cause[numIssues]{}; // (rigsolve) the keys with each issue (a key with two counts in both)
    int useGrip{0};         // ... the keys offered another hotspot
};

// The rows through the filters (every tier), counted.
[[nodiscard]] Summary summarize()
{
    Summary s;
    for (const Row& r : q.rows)
    {
        if (!filtered(r))
        {
            continue;
        }
        s.letGo += r.letGo ? 1 : 0;
        if (!r.flags)
        {
            continue;
        }
        if (r.tier == TierCosmetic && !q.showCosmetic)
        {
            s.below++; // (rigsolve3: below what shows, no row unless asked for: not counted)
            continue;
        }
        s.keys++;
        s.useGrip += r.useGrip > 0 ? 1 : 0;
        for (int k = 0; k < numIssues; k++)
        {
            s.cause[k] += r.flags & (1u << k) ? 1 : 0;
        }
        if (r.tier == TierBig)
        {
            s.big[poseGroup(r.pose)]++;
            s.bigAll++;
        }
        s.small += r.tier == TierSmall ? 1 : 0;
        s.cosmetic += r.tier == TierCosmetic ? 1 : 0;
    }
    return s;
}

void summaryText(const Summary& s, char* out, int size)
{
    q_snprintf(out,
               static_cast<size_t>(size),
               "%d big problem%s: %d in stances, %d in strikes, %d in rare poses; %d small; %d too small to see (%s); %d "
               "key%s let go of the second grip (by design, not a problem)",
               s.bigAll,
               s.bigAll == 1 ? "" : "s",
               s.big[GroupStances],
               s.big[GroupStrikes],
               s.big[GroupRare],
               s.small,
               q.showCosmetic ? s.cosmetic : s.below,
               q.showCosmetic ? "listed" : "not listed",
               s.letGo,
               s.letGo == 1 ? "" : "s");
}

void printSummary(const char* what)
{
    const Summary s = summarize();
    Con_Printf("rigqol summary %s: %d keys, big %d (stances %d, strikes %d, rare %d), small %d, cosmetic %d, let go %d, below what shows %d\n",
               what,
               s.keys,
               s.bigAll,
               s.big[GroupStances],
               s.big[GroupStrikes],
               s.big[GroupRare],
               s.small,
               s.cosmetic,
               s.letGo,
               s.below);
    // (rigsolve: by cause)
    Con_Printf(
        "rigqol causes %s: reach %d, in the body %d, wrist %d, off its grip %d, aim %d, through the head %d, "
        "off-hand offset far off %d; another hotspot offered %d\n",
        what,
        s.cause[0],
        s.cause[1],
        s.cause[2],
        s.cause[4],
        s.cause[5],
        s.cause[6],
        s.cause[7],
        s.useGrip);
}

// A row's key as the window names it ("Grunt Rifle Aim", "Enforcer Pickup (shared)", "Knight Two-Handed Melee
// Overhead blow") and the classes it is measured on when not only its own ("; Rifle, Pistol, Sprayer").
void keyLabel(const Row& r, char* out, int size)
{
    const int  oc = agpose::classOf(r.owner);
    int        n  = 0;
    const bool ph = agpose::isStrike(r.pose);
    const bool dz = r.pose == agpose::Dazzle && (oc == agpose::Launcher || oc == agpose::Melee); // (dazzleClass's)
    if (oc == agpose::sharedClass)
    {
        n = q_snprintf(out, static_cast<size_t>(size), "%s %s", agpose::kindTitle(r.kind), agpose::poseTitle(r.kind, oc, r.pose));
    }
    else
    {
        n = q_snprintf(out,
                       static_cast<size_t>(size),
                       "%s %s %s%s%s%s",
                       agpose::kindTitle(r.kind),
                       agpose::classTitle(oc),
                       agpose::poseName(oc, r.pose),
                       dz ? " (shared)" : "",
                       ph ? " " : "",
                       ph ? agpose::phaseName(r.pose, r.phase) : "");
    }
    const bool others = r.numHits > 1 || (r.numHits == 1 && r.hits[0].klass != oc);
    for (int h = 0; others && h < r.numHits && n < size - 24; h++)
    {
        n += q_snprintf(out + n, static_cast<size_t>(size - n), "%s%s", h ? ", " : "; on ", agpose::classTitle(r.hits[h].klass));
    }
}
void describe(const Row& r, char* out, int size)
{
    int n  = 0;
    out[0] = 0;
    for (int i = 0; i < numIssues && n < size - 40; i++)
    {
        if (i == 0 && (r.flags & IssueReach) && (r.why & 15) != WhyNone)
        {
            // (rigsolve3: the reach by its cause)
            const char*  hand = r.why & whyLeft ? "left hand" : "right hand";
            const double v    = static_cast<double>(r.worst[0]);
            const int    why  = r.why & 15;
            n += why == WhyArm
                     ? q_snprintf(out, static_cast<size_t>(size), "%s %.1f u past its arm at full IK stretch", hand, v)
                 : why == WhyTorso ? q_snprintf(out, static_cast<size_t>(size), "%s kept %.1f u out of the torso", hand, v)
                 : why == WhyShoulder
                     ? q_snprintf(out, static_cast<size_t>(size), "%s held %.1f u back by its shoulder's limit", hand, v)
                 : why == WhyNear
                     ? q_snprintf(out, static_cast<size_t>(size), "%s %.1f u too near its shoulder", hand, v)
                     : q_snprintf(out, static_cast<size_t>(size), "hand out of reach %.1f u at a moment of its motion", v);
        }
        else if (r.flags & (1u << i))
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

// (rigsolve3) Which of a row's buttons solves its reach, said after its issues ("": nothing to say).
void solveHint(const Row& r, char* out, int size)
{
    out[0] = 0;
    if (!(r.flags & IssueReach) || (r.flags & IssueFar))
    {
        return;
    }
    const int  why  = r.why & 15;
    const bool left = (r.why & whyLeft) != 0;
    if (why == WhyMoment || why == WhyNone)
    {
        return;
    }
    if (why == WhyNear)
    {
        q_snprintf(out, static_cast<size_t>(size), ": Fix moves it out");
    }
    else if (left && r.useGrip > 0)
    {
        q_snprintf(out, static_cast<size_t>(size), ": Use grip %d, or Fix moves its grip nearer", r.useGrip);
    }
    else if (why == WhyArm)
    {
        q_snprintf(out,
                   static_cast<size_t>(size),
                   ": Fix moves %s nearer (or raise IK Stretch in Data)",
                   left ? "it" : "the weapon");
    }
    else
    {
        q_snprintf(out, static_cast<size_t>(size), ": Fix moves %s to where it goes", left ? "it" : "the weapon");
    }
}

// The live rows: the subject's key, and each grid humanoid's (settled), as they stand now.
// One frame's measure given to a verdict under way; true once it is in (`j`'s last or acc: judgeFlags, judgeWorst).
bool judgeFeed(Judge& j, unsigned f, const float* w, bool letGo, const posestudio::Note& n, bool gripUnderWay)
{
    if (j.done)
    {
        return true;
    }
    if (gripUnderWay)
    {
        // (rigsolve: the second grip being taken or let go, or its arrival's take due: the frame is no part of
        // the verdict, for a scan's humanoid and the subject alike. A run's bob that takes and lets go a grip had
        // the scan judge those frames and the subject begin again at each: Knight, Chainsaw, Run)
        return false;
    }
    const agarms::Placed& P = n.placed;
    // (rigsolve: the IK stretch still on its way, the one asked for or the arm's own ease towards it: the verdict
    // begins once it stands. The Dazzle Shield's extra stretch fell with the shield over a second: a key shown
    // after it was judged with arms longer than its own, its reach "gone" on Go: Death Knight, Two Melee Weapons,
    // Diagonal wind-up, 0.6 u in the scan, none on the subject)
    const float stretchAsked = za::clamp(n.t.stretch, 1.f, agpose::stretchMost);
    if (za::abs(stretchAsked - j.lastStretch) > 1e-4f || za::abs(P.stretchMost - stretchAsked) > 1e-3f)
    {
        j             = Judge{};
        j.lastStretch = stretchAsked;
        return false;
    }
    bool alike = j.frames > 0 && f == j.last && letGo == j.lastLetGo;
    for (int k = 0; k < numIssues; k++)
    {
        alike      = alike && za::abs(w[k] - j.lastW[k]) < judgeAlike;
        j.lastW[k] = w[k];
        j.accW[k]  = za::max(j.accW[k], w[k]);
    }
    for (int h = 0; h < 2; h++)
    {
        alike         = alike && glm::length(P.hand[h].pos - j.lastHand[h]) < judgeHandStill;
        j.lastHand[h] = P.hand[h].pos;
    }
    j.stable    = alike ? j.stable + 1 : 0;
    j.last      = f;
    j.lastLetGo = letGo;
    j.acc |= f;
    j.accLetGo = j.accLetGo || letGo;
    j.frames++;
    if (j.stable >= judgeStable)
    {
        j.done = true; // (standing still: as it stands)
    }
    else if (j.frames >= judgeWindow)
    {
        // (never still: the worst of the window; a hand let go only if it never held)
        j.done = true;
        j.last = j.acc;
        for (int k = 0; k < numIssues; k++)
        {
            j.lastW[k] = j.accW[k];
        }
        j.lastLetGo = j.accLetGo && j.acc == 0;
    }
    return j.done;
}

// The subject on the window's key and still on it for a verdict: not dragged, no ghost or fix under way, a strike's
// timeline paused on the picked key (played or scrubbed, the subject is elsewhere in the act: never that key's row).
[[nodiscard]] bool gripUnderWay(const posestudio::Note& n, const Arrival& a)
{
    return n.placed.grip2Easing || !a.done;
}

[[nodiscard]] bool subjectOnKey()
{
    const bool onKey = !timedPose(st.pdPose) || (!st.swing.playing && st.swing.parked);
    return subjectHoldsKey() && !st.dragging && host_framecount - q.holdSince > settleFrames &&
           host_framecount >= q.settleUntil && q.ghost.capture == 0 && !q.ghost.ab && onKey;
}

[[nodiscard]] bool subjectJudged()
{
    return subjectOnKey() && q.fix.i < 0; // (Auto-Fix gives its key's verdicts itself: fixTick)
}

void liveProblems()
{
    float worst[numIssues];
    bool  letGo = false;
    if (subjectJudged())
    {
        // (rigposes: the scan's verdict, by the same rule; begun again when the key, its hold or its values change)
        if (q.liveJudgeSince != q.holdSince)
        {
            q.liveJudge      = Judge{};
            q.liveJudgeSince = q.holdSince;
        }
        const unsigned f = rigstudioQolMeasure(st.note, worst, true, &letGo);
        if (judgeFeed(q.liveJudge, f, worst, letGo, st.note, gripUnderWay(st.note, q.arrive)))
        {
            record(st.subjKind,
                   st.subjClass,
                   st.pdPose,
                   keyPhase(),
                   q.liveJudge.last,
                   q.liveJudge.lastW,
                   true,
                   q.liveJudge.lastLetGo,
                   useGripFor(st.note, st.subjKind, st.subjClass, st.pdPose),
                   reachWhyOf(st.note, q.liveJudge.lastW[0]));
            q.liveJudge = Judge{}; // (the next verdict: an edit shows within a few frames)
        }
    }
    else
    {
        q.liveJudge = Judge{};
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
        const unsigned f = rigstudioQolMeasure(g.note, worst, false, &letGo);
        record(g.kind,
               g.klass,
               q.holdPose,
               q.holdPhase,
               f,
               worst,
               true,
               letGo,
               useGripFor(g.note, g.kind, g.klass, q.holdPose),
               reachWhyOf(g.note, worst[0]));
    }
}

// `vr_rigstudio_qol afterscan|afterfix <a,b,c>`'s commands run (once: the next scan's or Auto-Fix's end; the
// screenshots of review/rigauto2). Split by commas: a run's script line has no semicolons inside a command.
void runAfter(za::String& after)
{
    if (!after.cStr()[0])
    {
        return;
    }
    char cmds[256];
    q_strlcpy(cmds, after.cStr(), sizeof(cmds));
    for (char* c = cmds; *c; c++)
    {
        *c = *c == ',' ? ';' : *c;
    }
    Cbuf_AddText(cmds);
    Cbuf_AddText("\n");
    after = za::String{};
}

// A scan: every kind's keys (of class `onlyClass`, -1 every class), or with `subjectOnly` the subject's kind alone,
// every class (Scan This Humanoid: the rows of the other kinds stay).
void scanStart(int onlyClass, bool subjectOnly = false)
{
    const int tk = subjectOnly ? subjectTk() : -1;
    if (subjectOnly && (tk < 0 || st.subjKind < 0))
    {
        say("Scan This Humanoid: the subject is not an armed humanoid (Subject menu)");
        return;
    }
    if (!q.scanning)
    {
        q.gridBefore = q.grid;
    }
    q.grid       = true;
    q.gridClass  = -1; // (the scan's own grid: the subject's kind in it too, or alone)
    q.scanning   = true;
    q.scanKind   = tk;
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
    if (subjectOnly)
    {
        for (za::SizeT i = q.rows.size(); i-- > 0;)
        {
            if (q.rows[i].kind == st.subjKind)
            {
                q.rows.erase(q.rows.data() + i);
            }
        }
    }
    else
    {
        q.rows.clear();
    }
    q.ordered = false;
    say(subjectOnly      ? va("scanning every class and key of %s", agpose::kindTitle(st.subjKind))
        : onlyClass >= 0 ? va("scanning %s's keys for every kind", agpose::classTitle(onlyClass))
                         : "scanning every kind, class and key");
}

// The scan over, however it ended (done, cancelled, the map gone): its humanoids gone, the Compare grid as it was.
void scanStop()
{
    q.scanning   = false;
    q.holdPose   = -1;
    q.scanKind   = -1;
    q.grid       = q.gridBefore;
    q.gridBefore = false;
    q.gridClass  = -1; // (the scan's grid never the Compare window's: spawned again if that is on)
}

// How far a scan is (0..1): its classes done and the share of this one's poses.
[[nodiscard]] float scanProgress()
{
    const float inClass = q.scanPoseI < 0 || q.scanNp <= 0
                              ? 0.f
                              : static_cast<float>(q.scanPoseI) / static_cast<float>(q.scanNp);
    if (q.scanOnly >= 0)
    {
        return za::clamp(inClass, 0.f, 1.f);
    }
    return za::clamp((static_cast<float>(q.scanClassI) + inClass) / static_cast<float>(agpose::numClassOrder), 0.f, 1.f);
}

void scanEnd(bool cancelled = false)
{
    scanStop();
    char text[256], key[200];
    for (const Row& r : q.rows)
    {
        describe(r, text, sizeof(text));
        keyLabel(r, key, sizeof(key));
        char hint[96];
        solveHint(r, hint, sizeof(hint));
        Con_Printf("rigqol row: %s %s: %s%s%s%s\n",
                   r.flags ? tierNames[r.tier] : "letgo",
                   key,
                   text,
                   hint,
                   r.useGrip > 0 ? va(" [Use grip %d]", r.useGrip) : "",
                   r.letGo ? " (let go)" : "");
    }
    printSummary("scan");
    const Summary s = summarize();
    say(va("scan%s: %d keys measured, %d keys with problems, %d big (%d more too small to see)",
           cancelled ? " cancelled" : "",
           q.scanCount,
           s.keys,
           s.bigAll,
           s.below));
    Con_Printf("rigqol scan%s: %d keys measured, %d with problems, %d below what shows\n",
               cancelled ? " cancelled" : "",
               q.scanCount,
               s.keys,
               s.below);
    runAfter(q.afterScan);
}

// One step of a scan a frame: the class's grid spawned (server), each of its keys held, settled, measured.
// One held key's measures printed (`tag` key: a scan's, `vr_rigstudio_qol scandump`; gokey: the subject's where Go's
// verdict is not the scan's, `gocheck`), compared offline:
//  <tag>: each hand's reach, push, wrist, elbow off its pole and why; the off hand's slide on its second grip (-1
//         none); the IK stretch used; each hand's goal (agarms::Goal, its place in model space) and the key's places
//         (rigauto3; one line as it was: Misc/quakevr/rigbase_migrate.py reads it)
//  <tag>+: (a short line: the console wraps the long one) the reaches again, the IK stretch used, its most now and as
//          asked; the second grip's try (its reach as a share of the arm, its wrist's bend), held, taken anew; the
//          verdict's frames and its reach
void dumpKey(const char* tag, const posestudio::Note& n, int kind, int klass, int pose, int phase, float grip, const Judge& j)
{
    const agarms::Placed&  P = n.placed;
    const agarms::Targets& T = n.t;
    agpose::Key            key;
    (void)agpose::get(agpose::code(kind, klass, pose, phase), key);
    const auto d = [](float v) { return static_cast<double>(v); };
    Con_Printf(
        "rigqol %s: %d %d %d %d: reach %.2f %.2f push %.2f %.2f wrist %.1f %.1f pole %.1f %.1f "
        "why %d %d grip %.2f stretch %.3f %.3f limited %.2f %.2f cleared %.2f %.2f grip2 %.2f %.0f "
        "goal %d %.2f %.2f %.2f %d %d %.2f %.2f %.2f rpos %.2f %.2f %.2f lpos %.2f %.2f %.2f\n",
        tag,
        kind,
        klass,
        pose,
        phase,
        d(P.reach[0]),
        d(P.reach[1]),
        d(P.pushed[0]),
        d(P.pushed[1]),
        d(P.wrist[0]),
        d(P.wrist[1]),
        d(P.poleOff[0]),
        d(P.poleOff[1]),
        P.poleWhy[0],
        P.poleWhy[1],
        d(T.second ? grip : -1.f),
        d(P.stretch[0]),
        d(P.stretch[1]),
        d(P.limited[0]),
        d(P.limited[1]),
        d(P.cleared[0]),
        d(P.cleared[1]),
        d(P.grip2Reach),
        d(P.grip2Bend),
        static_cast<int>(T.goal[0]),
        d(T.weapon[0].pos.x),
        d(T.weapon[0].pos.y),
        d(T.weapon[0].pos.z),
        static_cast<int>(T.goal[1]),
        T.second || T.cup ? 1 : 0,
        d(T.weapon[1].pos.x),
        d(T.weapon[1].pos.y),
        d(T.weapon[1].pos.z),
        d(key.v[agpose::RPos].x),
        d(key.v[agpose::RPos].y),
        d(key.v[agpose::RPos].z),
        d(key.v[agpose::LPos].x),
        d(key.v[agpose::LPos].y),
        d(key.v[agpose::LPos].z));
    Con_Printf("rigqol %s+: %d %d %d %d: reach %.2f %.2f stretch %.3f %.3f most %.3f want %.3f limited %.2f %.2f\n",
               tag,
               kind,
               klass,
               pose,
               phase,
               d(P.reach[0]),
               d(P.reach[1]),
               d(P.stretch[0]),
               d(P.stretch[1]),
               d(P.stretchMost),
               d(T.stretch),
               d(P.limited[0]),
               d(P.limited[1]));
    Con_Printf("rigqol %s-: %d %d %d %d: cleared %.2f %.2f grip2 %.2f %.0f held %d %d judged %d %.2f goals %d %d near %.2f %.2f keep %d\n",
               tag,
               kind,
               klass,
               pose,
               phase,
               d(P.cleared[0]),
               d(P.cleared[1]),
               d(P.grip2Reach),
               d(P.grip2Bend),
               P.held2 ? 1 : 0,
               P.grip2Fresh ? 1 : 0,
               j.frames,
               d(j.lastW[0]),
               static_cast<int>(T.goal[0]),
               static_cast<int>(T.goal[1]),
               d(P.tooNear[0]),
               d(P.tooNear[1]),
               P.grip2Keep ? 1 : 0);
}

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
            for (Judge& j : q.judge)
            {
                j = Judge{};
            }
        }
        return;
    }
    if (q.scanPoseI < q.scanNp)
    {
        // (the Dazzle Shield: its rise and the last key's fall given their time)
        if (++q.scanWait <
            (q.holdPose == agpose::Dazzle || q.scanPrevPose == agpose::Dazzle ? dazzleSettleFrames : settleFrames))
        {
            return;
        }
        // (rigauto1b: and every off hand's second grip settled, out of its dwell and ease: a key measured as it holds,
        // not a grip still let go from the last key's change; at most scanSettleMost)
        bool easing = false;
        for (int i = 0; i < q.gridCount; i++)
        {
            const GridEnt& g = q.g[i];
            easing           = easing || (g.noteFrame >= 0 && host_framecount - g.noteFrame <= 5 &&
                                          (g.note.placed.grip2Easing || !g.arrive.done));
        }
        if (easing && q.scanWait < scanSettleMost)
        {
            return;
        }
        // (rigposes: each humanoid's verdict by the rule the subject's own is given by, liveProblems: Go on a row
        // shows what the scan listed)
        float worst[numIssues];
        bool  judged = true;
        for (int i = 0; i < q.gridCount; i++)
        {
            const GridEnt& g = q.g[i];
            if (g.noteFrame >= 0 && host_framecount - g.noteFrame <= 5 && g.klass == klass && g.kind >= 0)
            {
                bool           letGo = false;
                const unsigned f     = rigstudioQolMeasure(g.note, worst, false, &letGo);
                // (a grip never at rest: judged as it is after scanFeedAll frames, the scan never stuck on it)
                const bool skip = q.scanWait < scanFeedAll && gripUnderWay(g.note, g.arrive);
                judged          = judgeFeed(q.judge[i], f, worst, letGo, g.note, skip) && judged;
            }
        }
        if (!judged)
        {
            return;
        }
        for (int i = 0; i < q.gridCount; i++)
        {
            const GridEnt& g = q.g[i];
            if (g.noteFrame >= 0 && host_framecount - g.noteFrame <= 5 && g.klass == klass && g.kind >= 0)
            {
                const Judge&   j     = q.judge[i];
                const bool     letGo = j.lastLetGo;
                const unsigned f     = j.last;
                for (int k = 0; k < numIssues; k++)
                {
                    worst[k] = j.lastW[k];
                }
                record(g.kind,
                       klass,
                       q.holdPose,
                       q.holdPhase,
                       f,
                       worst,
                       false,
                       letGo,
                       useGripFor(g.note, g.kind, klass, q.holdPose),
                       reachWhyOf(g.note, worst[0]));
                q.scanCount += kindTakes(g.kind, q.holdPose) ? 1 : 0;
                if (q.scanDump)
                {
                    dumpKey("key", g.note, g.kind, klass, q.holdPose, q.holdPhase, worst[4], j);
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
        q.scanPrevPose = q.holdPose;
        q.holdPose     = q.scanPoseI < q.scanNp ? q.scanPoses[q.scanPoseI] : -1;
        q.holdPhase    = q.scanPhase;
        q.holdSince    = host_framecount;
        for (Judge& j : q.judge)
        {
            j = Judge{};
        }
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
        // (rigposes: a strike's timeline paused on that key, as the scan held it: left playing or scrubbed
        // elsewhere, the subject showed another moment of the act and the row's problem was "gone")
        strikePark();
        q.holdSince = host_framecount;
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
    if (const za::String held = posestudio::deskSaid(); !held.empty())
    {
        say(held.cStr()); // (rigsolve: the off hand's key taken back to where its arm reaches)
    }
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

/// ---- Auto-Fix ----

// One Auto-Fix round's move (rigauto2): each hand with an issue moved by its own miss as solved. A weapon held on its
// goal's frame to where the solve drew it (its reach, the body's push and its wrist's turn back are all in that: its
// Place, and its Turn when the wrist is at its limit), a margin further; the off hand on a second grip by its Grip
// Place (back along the gun by its slide, towards its shoulder by its reach; never the main gun), else its Left Place;
// a fist or a bare hand by its reach (towards its shoulder) and push (out from the chest). Returns the most a part
// moves (units; `turned` its most turn, degrees); `apply`: each part moved on key `code` (one desk edit each), else
// only measured. 0 and 0: nothing it can move (no issue it fixes, a let go, a wrist on a second grip). `by`: each
// hand's move (model space; two).
float fixMove(const posestudio::Note& n, int code, int pose, float& turned, bool apply, glm::vec3* by = nullptr)
{
    const agarms::Placed&  P = n.placed;
    const agarms::Targets& T = n.t;
    struct Move
    {
        int       part{-1}, alt{-1};
        glm::vec3 d{0.f};
        glm::quat r{1.f, 0.f, 0.f, 0.f};
    };
    Move  mv[2];
    float most = 0.f;
    turned     = 0.f;
    for (int h = 0; h < 2; h++)
    {
        const bool reach = P.reach[h] > issueAt[0], push = P.pushed[h] > issueAt[1], wrist = P.wrist[h] > issueAt[2];
        const bool second = h == 1 && T.second;
        if (second && !P.held2)
        {
            continue; // (let go of its second grip: by design)
        }
        const bool slid = second && P.slid > issueAt[4];
        if (!reach && !push && !wrist && !slid)
        {
            continue;
        }
        Move&           m   = mv[h];
        const glm::vec3 toS = P.shoulder[h] - P.wristAt[h];
        glm::vec3       out = P.wristAt[h] - P.chest.pos;
        out.z               = 0.f;
        // (rigsolve3: a hand too near its shoulder goes out from it: towards it made it worse, "needs hand work")
        const float way = P.tooNear[h] > 0.5f * P.reach[h] ? -1.f : 1.f;
        const glm::vec3 rv = reach && glm::length(toS) > 1e-3f ? glm::normalize(toS) * (way * P.reach[h]) : glm::vec3{0.f};
        const glm::vec3 pv = push && glm::length(out) > 1e-3f ? glm::normalize(out) * P.pushed[h] : glm::vec3{0.f};
        if (second)
        {
            m.part = 12; // (Grip Place; else Left Place)
            m.alt  = 3;
            m.d    = rv + pv - (slid ? glm::normalize(P.weapon[0].rot) * glm::vec3{P.slid, 0.f, 0.f} : glm::vec3{0.f});
        }
        else if (P.on[h] && T.goal[h] == agarms::Goal::Frame)
        {
            m.part = h; // (Right / Left Place and Turn)
            m.d    = P.weapon[h].pos - T.weapon[h].pos;
            m.r = wrist ? glm::normalize(glm::normalize(P.weapon[h].rot) * glm::inverse(glm::normalize(T.weapon[h].rot)))
                        : m.r;
        }
        else
        {
            m.part = 2 + h; // (a fist's, a bare hand's place)
            m.d    = rv + pv;
        }
        const float len = glm::length(m.d);
        m.d             = len > 1e-3f ? m.d * (q.fix.testWay * (len + fixMargin) / len) : glm::vec3{0.f};
        const float ang = 2.f * za::atan2(glm::length(glm::vec3{m.r.x, m.r.y, m.r.z}), za::abs(m.r.w));
        if (ang > 1e-3f)
        {
            const glm::vec3 axis = glm::normalize(glm::vec3{m.r.x, m.r.y, m.r.z}) * (m.r.w < 0.f ? -1.f : 1.f);
            m.r                  = glm::angleAxis(ang + fixTurnMargin * deg, axis);
            turned               = za::max(turned, ang / deg + fixTurnMargin);
        }
        else
        {
            m.r = glm::quat{1.f, 0.f, 0.f, 0.f};
        }
        most = za::max(most, glm::length(m.d));
    }
    if (by)
    {
        by[0] = mv[0].d;
        by[1] = mv[1].d;
    }
    if (!apply)
    {
        return most;
    }
    const glm::quat yaw = glm::angleAxis(n.space.yawDeg * deg, glm::vec3{0.f, 0.f, 1.f});
    for (const Move& m : mv)
    {
        if (m.part < 0 || (m.d == glm::vec3{0.f} && m.r == glm::quat{1.f, 0.f, 0.f, 0.f}))
        {
            continue;
        }
        rigpose::Rigid f;
        int            part = m.part;
        // (asDrawn false: the move is the measured miss itself, from the key as it is)
        if (!posestudio::deskPart(n, part, pose, f) || !posestudio::deskBegin(n, part, code, pose, false))
        {
            part = m.alt;
            if (part < 0 || !posestudio::deskPart(n, part, pose, f) || !posestudio::deskBegin(n, part, code, pose, false))
            {
                continue;
            }
        }
        f.pos += yaw * (m.d * n.space.scale);
        f.rot = glm::normalize(yaw * m.r * glm::inverse(yaw) * f.rot);
        posestudio::deskDrag(n, f, glm::quat{1.f, 0.f, 0.f, 0.f});
        posestudio::deskEnd(true);
    }
    return most;
}

// (the VR Pose Studio's Helpers page: one round)
bool fixStepOn(const posestudio::Note& n, int code, int pose)
{
    float      turned = 0.f;
    const bool any    = fixMove(n, code, pose, turned, false) > 0.f || turned > 0.f;
    if (any)
    {
        (void)fixMove(n, code, pose, turned, true);
    }
    return any;
}

// How bad the issues Auto-Fix moves for are (each over its big threshold, summed).
[[nodiscard]] float fixScore(unsigned flags, const float* worst)
{
    float s = 0.f;
    for (int i = 0; i < numIssues; i++)
    {
        s += (fixable & flags & (1u << i)) ? worst[i] / za::max(bigAt(i), 1e-3f) : 0.f;
    }
    return s;
}

// (rigsolve4) Auto-Fix never leaves a key worse than it found it, by the measures its row shows: an issue it lists
// after that it did not before, one it lists larger than before (past fixWorseU units, fixWorseDeg degrees: the
// verdict's own noise), or the off hand let go. Whatever the sum of the others gained: the key is put back, hand work.
constexpr float fixWorseU    = 0.25f;
constexpr float fixWorseDeg  = 2.f;
constexpr int   fixJudgeMost = 600; // frames a round's verdict is waited for (then: the key as it stands that frame)
[[nodiscard]] bool fixWorse(unsigned before, const float* beforeW, bool beforeLetGo, unsigned after, const float* afterW, bool afterLetGo)
{
    const unsigned compared = ~static_cast<unsigned>(IssueAim);
    if ((afterLetGo && !beforeLetGo) || (after & ~before & compared) != 0)
    {
        return true;
    }
    for (int i = 0; i < numIssues; i++)
    {
        const float by = issueUnits[i][0] == 'd' ? fixWorseDeg : fixWorseU;
        if ((after & compared & (1u << i)) && afterW[i] > beforeW[i] + by)
        {
            return true;
        }
    }
    return false;
}

[[nodiscard]] FixJob jobOf(const Row& r)
{
    FixJob j;
    j.owner = r.owner;
    j.kind  = r.kind;
    j.klass = r.klass;
    j.pose  = r.pose;
    j.phase = r.phase;
    return j;
}

[[nodiscard]] FixJob jobOf(int kind, int klass, int pose, int phase)
{
    FixJob j;
    j.owner = agpose::sourceCode(agpose::code(kind, klass, pose, phase));
    j.kind  = kind;
    j.klass = klass;
    j.pose  = pose;
    j.phase = phase;
    return j;
}

// Auto-Fix begun on q.fix.jobs (set): `preview`, a batch whose keys are put back when done (Apply lays the result on,
// one undo step); else each key kept as fixed (one undo step for them all).
void fixBegin(bool preview)
{
    Fixer& f = q.fix;
    if (f.i >= 0 || f.jobs.empty())
    {
        say(f.i >= 0 ? "Auto-Fix: already under way" : "Auto-Fix: nothing to fix");
        f.jobs.clear();
        return;
    }
    if (q.ghost.ab)
    {
        q.ghost.ab = false;
        agpose::clearPreview();
    }
    q.fix.ready = false;
    f.preview   = preview;
    f.before    = za::String{vr_agrunt_poses.string ? vr_agrunt_poses.string : ""};
    f.i         = 0;
    f.step      = 0;
    f.wait      = 0;
    f.report[0] = 0;
    if (!preview)
    {
        pushPosesUndo(f.jobs.size() == 1 ? "Auto-Fix" : va("Auto-Fix: %d keys", static_cast<int>(f.jobs.size())));
    }
}

// Auto-Fix This Key: the subject's key now.
void fixStart()
{
    if (!subjectHoldsKey() || q.fix.i >= 0)
    {
        say("Auto-Fix: the Pose Keys tool on the subject's own key");
        return;
    }
    q.fix.jobs.clear();
    q.fix.jobs.pushBack(jobOf(st.subjKind, st.subjClass, st.pdPose, keyPhase()));
    fixBegin(false);
}

// Fix All Big in View: every big row shown with an issue Auto-Fix moves for, kind by kind and class by class.
void fixBig(bool preview)
{
    if (q.fix.i >= 0)
    {
        say("Auto-Fix: already under way");
        return;
    }
    orderRows();
    q.fix.jobs.clear();
    for (int i : q.order)
    {
        const Row& r = q.rows[i];
        if (r.tier != TierBig || !(r.flags & fixable))
        {
            continue;
        }
        const FixJob j = jobOf(r);
        za::SizeT    k = q.fix.jobs.size();
        q.fix.jobs.pushBack(j);
        // (in order of kind, class, pose, phase: the fewest changes of the subject)
        for (; k > 0; k--)
        {
            const FixJob& a = q.fix.jobs[k - 1];
            if (a.kind < j.kind || (a.kind == j.kind && (a.klass < j.klass || (a.klass == j.klass && a.owner <= j.owner))))
            {
                break;
            }
            q.fix.jobs[k] = a;
        }
        q.fix.jobs[k] = j;
    }
    fixBegin(preview);
}

void fixNext()
{
    q.fix.i++;
    q.fix.step = 0;
    q.fix.wait = 0;
}

void fixLabel(const FixJob& j, char* out, int size)
{
    q_snprintf(out,
               static_cast<size_t>(size),
               "%s %s %s%s%s",
               agpose::kindTitle(j.kind),
               agpose::classTitle(j.klass),
               agpose::poseName(j.klass, j.pose),
               agpose::isStrike(j.pose) ? " " : "",
               agpose::isStrike(j.pose) ? agpose::phaseName(j.pose, j.phase) : "");
}

void fixFinish()
{
    Fixer& f = q.fix;
    int    count[NumFixStatus]{};
    char   key[160], b[200], a[200];
    for (const FixJob& j : f.jobs)
    {
        count[j.status]++;
        fixLabel(j, key, sizeof(key));
        Row rb, ra;
        rb.flags = j.before;
        ra.flags = j.after;
        for (int k = 0; k < numIssues; k++)
        {
            rb.worst[k] = j.beforeW[k];
            ra.worst[k] = j.afterW[k];
        }
        describe(rb, b, sizeof(b));
        describe(ra, a, sizeof(a));
        Con_Printf("rigqol fix: %s: %s; moved %.1f u, turned %.0f deg, %d round%s; before: %s; after: %s\n",
                   key,
                   fixStatusNames[j.status],
                   static_cast<double>(j.moved),
                   static_cast<double>(j.turned),
                   j.rounds,
                   j.rounds == 1 ? "" : "s",
                   b[0] ? b : "none",
                   a[0] ? a : "none");
    }
    q_snprintf(f.report,
               sizeof(f.report),
               "Auto-Fix: %d key%s: %d fixed, %d better (not all), %d need hand work, %d never held, %d had nothing to fix%s",
               static_cast<int>(f.jobs.size()),
               f.jobs.size() == 1 ? "" : "s",
               count[FixDone],
               count[FixBetter],
               count[FixHand],
               count[FixNoHold],
               count[FixNothing],
               f.preview ? " (a preview: Apply keeps it)" : "");
    say(f.report);
    Con_Printf("rigqol autofix: %d keys, %d fixed, %d better, %d hand work, %d never held, %d nothing\n",
               static_cast<int>(f.jobs.size()),
               count[FixDone],
               count[FixBetter],
               count[FixHand],
               count[FixNoHold],
               count[FixNothing]);
    if (f.preview)
    {
        // (every key put back; the rows say how they were)
        f.after = za::String{vr_agrunt_poses.string ? vr_agrunt_poses.string : ""};
        Cvar_SetQuick(&vr_agrunt_poses, f.before.cStr());
        for (const FixJob& j : f.jobs)
        {
            if (j.status != FixNoHold)
            {
                record(j.kind, j.klass, j.pose, j.phase, j.before, j.beforeW, false);
            }
        }
        f.ready = true;
    }
    f.i         = -1;
    q.holdSince = host_framecount;
    runAfter(q.afterFix);
}

// The preview's result laid on (one undo step), or dropped.
void fixApply(bool keep)
{
    Fixer& f = q.fix;
    if (!f.ready)
    {
        return;
    }
    f.ready = false;
    if (keep)
    {
        pushPosesUndo(va("Auto-Fix: %d keys", static_cast<int>(f.jobs.size())));
        Cvar_SetQuick(&vr_agrunt_poses, f.after.cStr());
        for (const FixJob& j : f.jobs)
        {
            if (j.status != FixNoHold)
            {
                record(j.kind, j.klass, j.pose, j.phase, j.after, j.afterW, false);
            }
        }
    }
    say(keep ? "Auto-Fix applied (Ctrl+Z undoes it)" : "Auto-Fix discarded");
    Con_Printf("rigqol autofix: %s\n", keep ? "applied" : "discarded");
}

void fixStop(const char* why)
{
    if (q.fix.i < 0)
    {
        return;
    }
    while (q.fix.i < static_cast<int>(q.fix.jobs.size()))
    {
        q.fix.jobs[q.fix.i].status = q.fix.jobs[q.fix.i].status == FixWaiting ? FixNoHold : q.fix.jobs[q.fix.i].status;
        q.fix.i++;
    }
    say(why);
    fixFinish();
}

// `vr_rigstudio_qol measure` (rigauto2): Scan All, its summary; Fix All Big in View kept; Scan All again, its summary;
// "rigqol measure: done".
void measureTick()
{
    if (q.measure == 1 && !q.scanning)
    {
        printSummary("before");
        q.measure = 2;
        fixBig(false);
    }
    else if (q.measure == 2 && q.fix.i < 0)
    {
        q.measure = 3;
        scanStart(-1);
    }
    else if (q.measure == 3 && !q.scanning)
    {
        printSummary("after");
        Con_Printf("rigqol measure: done\n");
        q.measure = 0;
    }
}

void fixTick()
{
    Fixer& f = q.fix;
    if (f.i < 0)
    {
        return;
    }
    if (f.i >= static_cast<int>(f.jobs.size()))
    {
        fixFinish();
        return;
    }
    FixJob& j = f.jobs[f.i];
    if (f.step == 0)
    {
        // (the subject made to hold the key: Jump to's way)
        if (f.wait++ == 0)
        {
            jumpTo(j.kind, j.klass, j.pose, j.phase);
        }
        const bool held = q.jumpPose < 0 && subjectHoldsKey() && st.subjKind == j.kind && st.subjClass == j.klass &&
                          st.pdPose == j.pose && keyPhase() == j.phase;
        if (!held)
        {
            if (f.wait > 900)
            {
                j.status = FixNoHold;
                fixNext();
            }
            return;
        }
        j.edit = j.owner;
        if (q.classOnly)
        {
            // (This Class Only: the class's own key, a shared pose's override made)
            if (agpose::isSharedPose(j.pose) && !agpose::hasOverride(j.kind, j.klass, j.pose))
            {
                agpose::makeOverride(j.kind, j.klass, j.pose);
            }
            j.edit = agpose::code(j.kind, j.klass, j.pose, j.phase);
        }
        f.key0     = agpose::value(j.edit);
        f.step     = 1;
        f.wait     = 0;
        q.fixJudge = Judge{};
        return;
    }
    if (!subjectHoldsKey())
    {
        fixStop("Auto-Fix stopped: the subject no longer holds the key");
        return;
    }
    // (rigsolve4) The key's verdict as its row's is given (judgeFeed: the scan's rule and the subject's own; its second
    // grip settled, its IK stretch standing, a strike's timeline parked on the key), not one frame's measure. Death
    // Knight Sword Overhead wind-up was measured while the arms still had the last key's stretch: its 2.8 u of reach
    // unseen, "in the body" seen instead, and a move that left the row at 4.0 u called fixed.
    f.wait++;
    float    w[numIssues];
    bool     letGo = false;
    unsigned flags = rigstudioQolMeasure(st.note, w, true, &letGo);
    if (f.wait < fixJudgeMost)
    {
        if (!subjectOnKey())
        {
            q.fixJudge = Judge{};
            return;
        }
        if (!judgeFeed(q.fixJudge, flags, w, letGo, st.note, f.wait < scanFeedAll && gripUnderWay(st.note, q.arrive)))
        {
            return;
        }
        flags = q.fixJudge.last;
        letGo = q.fixJudge.lastLetGo;
        for (int k = 0; k < numIssues; k++)
        {
            w[k] = q.fixJudge.lastW[k];
        }
    }
    q.fixJudge = Judge{};
    f.wait     = 0;
    record(j.kind, j.klass, j.pose, j.phase, flags, w, true, letGo, 0, reachWhyOf(st.note, w[0]));
    if (j.rounds == 0)
    {
        j.before      = flags;
        j.beforeLetGo = letGo;
        for (int k = 0; k < numIssues; k++)
        {
            j.beforeW[k] = w[k];
        }
    }
    const float prev = j.rounds == 0 ? 1e9f : fixScore(j.after, j.afterW);
    j.after          = flags;
    for (int k = 0; k < numIssues; k++)
    {
        j.afterW[k] = w[k];
    }
    const float s0 = fixScore(j.before, j.beforeW), s = fixScore(flags, w);
    // (done: nothing left to move for; no better than the round before; the rounds spent)
    const auto end = [&](bool hand)
    {
        // (rigsolve3: a move that brought an issue the key did not have, or made the off hand let go, is no fix: on
        // his keys the Enforcer's Rifle and Widowmaker Shove push ended "fixed" with an off-hand offset 17.5 u far
        // off, its reach gone because the hand had left the gun. Put back: hand work)
        // (rigsolve4: ... nor is one that left a listed measure larger than it was: fixWorse)
        const bool brought = j.rounds > 0 && fixWorse(j.before, j.beforeW, j.beforeLetGo, flags, w, letGo);
        j.status           = brought                  ? FixHand
                             : !(flags & fixable)     ? (j.rounds == 0 ? FixNothing : FixDone)
                             : hand || s >= s0 * 0.9f ? FixHand
                                                      : FixBetter;
        if (j.status == FixHand && j.rounds > 0)
        {
            agpose::set(j.edit, f.key0); // (put back: hand work)
            j.after = j.before;
            for (int k = 0; k < numIssues; k++)
            {
                j.afterW[k] = j.beforeW[k];
            }
        }
        fixNext();
    };
    if (!(flags & fixable) || s > prev * 0.95f || j.rounds >= fixMostRounds)
    {
        end(false);
        return;
    }
    float       turned = 0.f;
    const float moved  = fixMove(st.note, j.edit, j.pose, turned, false);
    if (moved <= 0.f && turned <= 0.f)
    {
        end(j.rounds == 0);
        return;
    }
    if (j.moved + moved > vr_rigqol_fix_most_u.value || j.turned + turned > vr_rigqol_fix_most_deg.value)
    {
        end(true); // (the move too big: hand work)
        return;
    }
    (void)fixMove(st.note, j.edit, j.pose, turned, true);
    j.moved += moved;
    j.turned += turned;
    j.rounds++;
    q.holdSince = host_framecount;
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
    const bool show = g.ab && g.have && code == g.code && subjectHoldsKey() && !st.dragging && !q.modal.on && q.fix.i < 0;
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
            (field == 0   ? s.name
             : field == 1 ? s.poses
             : field == 2 ? s.grips
             : field == 3 ? s.stretch
                          : s.offGrips) = v;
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
        if (!s.offGrips.empty())
        {
            text += "\t";
            text += s.offGrips;
        }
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
    s.name     = za::String{name};
    s.poses    = za::String{vr_agrunt_poses.string ? vr_agrunt_poses.string : ""};
    s.grips    = za::String{vr_agrunt_grips.string ? vr_agrunt_grips.string : ""};
    s.stretch  = za::String{vr_agrunt_ik_stretch.string ? vr_agrunt_ik_stretch.string : ""};
    s.offGrips = za::String{vr_agrunt_offgrips.string ? vr_agrunt_offgrips.string : ""};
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
            Cvar_SetQuick(&vr_agrunt_offgrips, s.offGrips.cStr());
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
    ImGui::SetNextWindowSize(ImVec2{620.f, 460.f}, ImGuiCond_FirstUseEver);
    if (!ImGui::Begin("Problems", &q.showProblems))
    {
        ImGui::End();
        return;
    }
    ImGui::TextWrapped(
        "One row per key you would edit (a shared or fallback key once, with the classes it is measured on): a hand past "
        "its arm, too near its shoulder, kept out of the torso or in the body, a wrist at its limit, the off hand slid "
        "off its grip, the aim off, the barrel through the head; each says by how much and which button solves it. Big "
        "ones shown, the stances first, then the strikes, then the rare poses. The subject's key refreshes live; Scan "
        "All holds every key on every kind.");
    if (q.scanning)
    {
        char bar[96];
        q_snprintf(bar,
                   sizeof(bar),
                   "%s%s (%d keys)",
                   q.scanKind >= 0 ? va("%s: ", toolgun::armed::kindName(q.scanKind)) : "",
                   agpose::classTitle(agpose::classOrder[q.scanClassI]),
                   q.scanCount);
        ImGui::ProgressBar(scanProgress(), ImVec2{360.f, 0.f}, bar);
        ImGui::SameLine();
        if (ImGui::Button("Stop"))
        {
            scanEnd(true); // (what it measured so far stays listed; its humanoids go)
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
        if (ImGui::Button("Scan This Humanoid"))
        {
            scanStart(-1, true);
        }
        if (ImGui::IsItemHovered())
        {
            ImGui::SetTooltip(
                "The subject's kind alone: every weapon class it holds, every pose and phase.\n"
                "The rows of the other kinds stay as they are.");
        }
        ImGui::SameLine();
        if (ImGui::Button("Clear"))
        {
            q.rows.clear();
            q.ordered = false;
        }
    }
    // The filters
    const bool was[3] = {q.showSmall, q.showCosmetic, q.showLetGo};
    const int  had[4] = {q.fKind, q.fClass, q.fIssue, q.fGroup};
    ImGui::SetNextItemWidth(120.f);
    if (ImGui::BeginCombo("##kind", q.fKind < 0 ? "Every kind" : agpose::kindTitle(q.fKind)))
    {
        for (int k = -1; k < agpose::numKinds; k++)
        {
            if (ImGui::Selectable(k < 0 ? "Every kind" : agpose::kindTitle(k), q.fKind == k))
            {
                q.fKind = k;
            }
        }
        ImGui::EndCombo();
    }
    ImGui::SameLine();
    ImGui::SetNextItemWidth(130.f);
    if (ImGui::BeginCombo("##class", q.fClass < 0 ? "Every class" : agpose::classTitle(q.fClass)))
    {
        for (int i = -1; i < agpose::numClassOrder; i++)
        {
            const int c = i < 0 ? -1 : agpose::classOrder[i];
            if (ImGui::Selectable(c < 0 ? "Every class" : agpose::classTitle(c), q.fClass == c))
            {
                q.fClass = c;
            }
        }
        ImGui::EndCombo();
    }
    ImGui::SameLine();
    ImGui::SetNextItemWidth(140.f);
    if (ImGui::BeginCombo("##issue", q.fIssue < 0 ? "Every issue" : issueNames[q.fIssue]))
    {
        for (int i = -1; i < numIssues; i++)
        {
            if (i != 3 && ImGui::Selectable(i < 0 ? "Every issue" : issueNames[i], q.fIssue == i))
            {
                q.fIssue = i; // (the elbow's never listed)
            }
        }
        ImGui::EndCombo();
    }
    ImGui::SameLine();
    ImGui::SetNextItemWidth(110.f);
    if (ImGui::BeginCombo("##group", q.fGroup < 0 ? "Every pose" : groupNames[q.fGroup]))
    {
        for (int g = -1; g < NumGroups; g++)
        {
            if (ImGui::Selectable(g < 0 ? "Every pose" : groupNames[g], q.fGroup == g))
            {
                q.fGroup = g;
            }
        }
        ImGui::EndCombo();
    }
    ImGui::Checkbox("Small", &q.showSmall);
    helpMarker(
        "Show the small problems too (a hand off by 1 to 2 units, a wrist 8 to 15 degrees past: Debug > Tunables, "
        "vr_rigqol_*).");
    ImGui::SameLine();
    ImGui::Checkbox("Cosmetic", &q.showCosmetic);
    helpMarker(
        "The ones too small to see (a hand off by under 1 unit, a wrist under 8 degrees past): no rows, and not "
        "counted, unless ticked.");
    ImGui::SameLine();
    ImGui::Checkbox("Let Go", &q.showLetGo);
    helpMarker(
        "The keys whose off hand lets go of the second grip (out of its reach: the hold's own way, not a "
        "problem), listed apart.");
    ImGui::SameLine();
    ImGui::Checkbox("This Class Only", &q.classOnly);
    helpMarker(
        "Auto-Fix edits the class's own key (a shared Pickup or Cast gets an override, a gun category its own "
        "key) instead of the shared or fallback key every class uses.");
    if (was[0] != q.showSmall || was[1] != q.showCosmetic || was[2] != q.showLetGo || had[0] != q.fKind ||
        had[1] != q.fClass || had[2] != q.fIssue || had[3] != q.fGroup)
    {
        q.ordered = false;
    }
    char text[320];
    summaryText(summarize(), text, sizeof(text));
    ImGui::TextWrapped("%s", text);
    // Auto-Fix
    if (q.fix.i >= 0)
    {
        ImGui::Text("Auto-Fix: key %d of %d...",
                    za::min(q.fix.i + 1, static_cast<int>(q.fix.jobs.size())),
                    static_cast<int>(q.fix.jobs.size()));
        ImGui::SameLine();
        if (ImGui::Button("Stop##fix"))
        {
            fixStop("Auto-Fix stopped");
        }
    }
    else
    {
        if (ImGui::Button("Fix All Big in View"))
        {
            fixBig(true);
        }
        helpMarker(
            "Every big problem shown, each key held and moved by its own miss (the hand's weapon to where it "
            "reaches, the off hand's grip place, the wrist's turn), round by round. A preview: each key put back "
            "when done, its numbers before and after shown; Apply keeps them (one undo step). A key that would move "
            "too far is left as it was: needs hand work.");
        ImGui::SameLine();
        if (ImGui::Button("Auto-Fix This Key"))
        {
            fixStart();
        }
    }
    if (q.fix.report[0])
    {
        ImGui::TextWrapped("%s", q.fix.report);
    }
    if (q.fix.ready)
    {
        if (ImGui::Button("Apply"))
        {
            fixApply(true);
        }
        ImGui::SameLine();
        if (ImGui::Button("Discard"))
        {
            fixApply(false);
        }
    }
    if ((q.fix.ready || q.fix.i >= 0) && !q.fix.jobs.empty() &&
        ImGui::BeginTable("fixes",
                          4,
                          ImGuiTableFlags_RowBg | ImGuiTableFlags_ScrollY | ImGuiTableFlags_Resizable,
                          ImVec2{0.f, 140.f}))
    {
        ImGui::TableSetupColumn("Key", ImGuiTableColumnFlags_WidthFixed, 200.f);
        ImGui::TableSetupColumn("Before");
        ImGui::TableSetupColumn("After");
        ImGui::TableSetupColumn("", ImGuiTableColumnFlags_WidthFixed, 110.f);
        ImGui::TableHeadersRow();
        for (const FixJob& j : q.fix.jobs)
        {
            Row rb, ra;
            rb.flags = j.before;
            ra.flags = j.after;
            for (int k = 0; k < numIssues; k++)
            {
                rb.worst[k] = j.beforeW[k];
                ra.worst[k] = j.afterW[k];
            }
            ImGui::TableNextRow();
            ImGui::TableNextColumn();
            fixLabel(j, text, sizeof(text));
            ImGui::TextUnformatted(text);
            ImGui::TableNextColumn();
            describe(rb, text, sizeof(text));
            ImGui::TextWrapped("%s", j.status == FixWaiting ? "" : text[0] ? text : "none");
            ImGui::TableNextColumn();
            describe(ra, text, sizeof(text));
            ImGui::TextWrapped("%s", j.status == FixWaiting ? "" : text[0] ? text : "none");
            ImGui::TableNextColumn();
            ImGui::TextUnformatted(fixStatusNames[j.status]);
        }
        ImGui::EndTable();
    }
    ImGui::Separator();
    orderRows();
    if (ImGui::BeginTable("problems", 4, ImGuiTableFlags_RowBg | ImGuiTableFlags_ScrollY | ImGuiTableFlags_Resizable))
    {
        ImGui::TableSetupColumn("Key", ImGuiTableColumnFlags_WidthFixed, 230.f);
        ImGui::TableSetupColumn("Tier", ImGuiTableColumnFlags_WidthFixed, 60.f);
        ImGui::TableSetupColumn("Issues");
        ImGui::TableSetupColumn("", ImGuiTableColumnFlags_WidthFixed, 150.f);
        ImGui::TableHeadersRow();
        const auto line = [&](int i, bool letGoRow)
        {
            const Row& r = q.rows[i];
            ImGui::TableNextRow();
            ImGui::TableNextColumn();
            keyLabel(r, text, sizeof(text));
            ImGui::TextWrapped("%s", text);
            ImGui::TableNextColumn();
            const ImVec4 c = letGoRow || r.tier == TierCosmetic ? ImVec4{0.6f, 0.6f, 0.6f, 1.f}
                             : r.tier == TierBig                ? ImVec4{1.f, 0.45f, 0.3f, 1.f}
                                                                : ImVec4{1.f, 0.85f, 0.4f, 1.f};
            ImGui::TextColored(c, "%s", letGoRow ? "let go" : tierNames[r.tier]);
            ImGui::TableNextColumn();
            describe(r, text, sizeof(text));
            const bool far = !letGoRow && (r.flags & IssueFar);
            char       hint[96];
            solveHint(r, hint, sizeof(hint));
            ImGui::TextWrapped("%s%s%s%s%s",
                               letGoRow ? "the off hand lets go of the second grip" : text,
                               letGoRow ? "" : hint,
                               r.live ? " (live)" : "",
                               !letGoRow && r.letGo ? " (lets go on some)" : "",
                               !far              ? ""
                               : keyFar(r.owner) ? ": Reset"
                                                 : " (its stance's key: Carry's or Aim's)");
            ImGui::TableNextColumn();
            ImGui::PushID(i);
            const FixJob go = jobOf(r);
            if (ImGui::SmallButton("Go"))
            {
                jumpTo(go.kind, go.klass, go.pose, go.phase);
            }
            if (far && keyFar(r.owner))
            {
                // (rigsolve: the cause is the key's own grip offset: zeroed, the hand goes back on its hotspot)
                ImGui::SameLine();
                if (ImGui::SmallButton("Reset"))
                {
                    resetFarGrip(r.owner);
                    q.holdSince = host_framecount;
                }
                if (ImGui::IsItemHovered())
                {
                    ImGui::SetTooltip(
                        "Zero this key's Left Grip Place and Turn (one undo step): the off hand goes back on "
                        "its hotspot. Values this large usually came from dragging the hand against its arm's "
                        "reach.");
                }
            }
            if (!letGoRow && r.useGrip > 0)
            {
                ImGui::SameLine();
                if (ImGui::SmallButton(va("Use grip %d", r.useGrip)))
                {
                    q.pendGrip      = r.useGrip;
                    q.pendGripUntil = host_framecount + 400;
                    jumpTo(go.kind, go.klass, go.pose, go.phase);
                }
                if (ImGui::IsItemHovered())
                {
                    ImGui::SetTooltip(
                        "This weapon's hotspot %d is within the off hand's reach where the one held is not: "
                        "goes to the key and picks it for this humanoid and weapon (Off-Hand Grip; one undo "
                        "step).",
                        r.useGrip);
                }
            }
            if (!letGoRow && (r.flags & fixable) && q.fix.i < 0)
            {
                ImGui::SameLine();
                if (ImGui::SmallButton("Fix"))
                {
                    q.fix.jobs.clear();
                    q.fix.jobs.pushBack(go);
                    fixBegin(false);
                }
            }
            ImGui::PopID();
        };
        for (int i : q.order)
        {
            line(i, false);
        }
        for (za::SizeT i = 0; q.showLetGo && i < q.rows.size(); i++)
        {
            if (q.rows[i].letGo && filtered(q.rows[i]))
            {
                line(static_cast<int>(i), true);
            }
        }
        ImGui::EndTable();
    }
    if (q.order.empty())
    {
        ImGui::TextDisabled(q.scanning       ? "(none yet)"
                            : q.rows.empty() ? "(none found)"
                                             : "(none shown: see the filters)");
    }
    ImGui::End();
}

void compareWindow()
{
    if (!q.showCompare)
    {
        // (rigposes: the window closed: its humanoids go with it; a scan under way keeps its own until it ends)
        if (q.compareOpen)
        {
            q.compareOpen = false;
            if (q.scanning)
            {
                q.gridBefore = false;
            }
            else
            {
                q.grid = false;
            }
        }
        return;
    }
    q.compareOpen = true;
    ImGui::SetNextWindowSize(ImVec2{320.f, 220.f}, ImGuiCond_FirstUseEver);
    if (!ImGui::Begin("Compare", &q.showCompare))
    {
        ImGui::End();
        return;
    }
    if (ImGui::Checkbox("Every Kind Beside the Subject", &q.grid) && !q.grid && q.scanning)
    {
        scanEnd(true);
        q.grid = false;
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
    Con_Printf("%s: %s: %s: %s\n", q.t.autofix ? "rigstudio_autofix" : "rigstudio_qol", what, text, ok ? "PASS" : "FAIL");
    q.t.c.check(ok);
}

void tend()
{
    q.t.phase     = -1;
    q.fix.testWay = 1.f;
    q.t.c.verdict(q.t.autofix ? "rigstudio_autofix" : "rigstudio_qol");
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

void autofixTestTick();
void solveTestTick();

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
    if (t.autofix)
    {
        autofixTestTick();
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
            // (rigsolve: the verdict waits for the hands to stand, the arm's ease to the new key over: longer)
            t.wait  = settleFrames * 6;
            t.phase = 7;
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
            if (q.fix.i >= 0)
            {
                return;
            }
            const agpose::Key k     = agpose::value(t.code);
            const float       moved = k.v[agpose::RPos].x - t.key0.v[agpose::RPos].x;
            q_snprintf(text,
                       sizeof(text),
                       "%s; the key now %.2f forward of before (was 30)",
                       q.fix.report,
                       static_cast<double>(moved));
            const Row* fr = rowOf(st.subjKind, st.subjClass, agpose::Aim, 0); // (Auto-Fix's own issues gone; a grip's may stay)
            tcheck("Auto-Fix: in reach, the least move",
                   !(fr && (fr->flags & (IssueReach | IssuePushed))) && moved < 25.f &&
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

/// ---- vr_rigstudio_test_autofix (rigauto2): the Problems window's triage, Auto-Fix's reach and off-hand fixes, its
// undo, a batch's preview and Apply ----

[[nodiscard]] bool listed(const Row* r)
{
    q.ordered = false;
    orderRows();
    for (int i : q.order)
    {
        if (&q.rows[i] == r)
        {
            return true;
        }
    }
    return false;
}

void fixOne(int kind, int klass, int pose, int phase)
{
    q.fix.jobs.clear();
    q.fix.jobs.pushBack(jobOf(kind, klass, pose, phase));
    fixBegin(false);
}

void autofixTestTick()
{
    RigstudioQolTest& t = q.t;
    char              text[300];
    const int         aim   = agpose::code(0, agpose::Gun, agpose::Aim, 0);
    const int         carry = agpose::code(0, agpose::Gun, agpose::Carry, 0);
    switch (t.phase)
    {
        case 0: // the subject a shotgun grunt, the Pose Keys tool in Aim; the triage on measures made by hand
        {
            if (!noteFresh() || st.subjClass != agpose::Gun || st.subjKind != 0)
            {
                return;
            }
            st.tool         = Tool::PoseKeys;
            st.pdFollow     = true;
            st.aim.selected = false;
            st.pdPose       = agpose::Aim;
            st.pdPart       = 0;
            q.fKind = q.fClass = q.fIssue = q.fGroup = -1;
            q.showSmall = q.showCosmetic = q.classOnly = false;
            q.rows.clear();
            float w[numIssues]{};
            w[0] = 3.f;
            record(0, agpose::Gun, agpose::Cast, 0, IssueReach, w, false);
            record(deathKnight, agpose::Gun, agpose::Cast, 0, IssueReach, w, false);
            tcheck("Cast listed only on the death knight",
                   !rowOf(0, agpose::Gun, agpose::Cast, 0) && rowOf(deathKnight, agpose::Gun, agpose::Cast, 0),
                   va("%d rows", static_cast<int>(q.rows.size())));
            record(0, agpose::Gun, agpose::Pickup, 0, IssueReach, w, false);
            record(0, agpose::Pistol, agpose::Pickup, 0, IssueReach, w, false);
            const Row* p = rowOf(0, agpose::Gun, agpose::Pickup, 0);
            tcheck("the shared Pickup: one row, its classes listed",
                   p && p == rowOf(0, agpose::Pistol, agpose::Pickup, 0) && p->numHits == 2 &&
                       agpose::classOf(p->owner) == agpose::sharedClass,
                   va("%d classes in it", p ? p->numHits : 0));
            int same = 0, own = 0;
            for (int c : agpose::gunCategories)
            {
                if (c != agpose::Gun)
                {
                    record(0, c, agpose::Aim, 0, IssueReach, w, false);
                    (agpose::sourceCode(agpose::code(0, c, agpose::Aim, 0)) == aim ? same : own)++;
                }
            }
            const Row* a = rowOf(0, agpose::Gun, agpose::Aim, 0);
            tcheck("the gun categories on the rifle's key listed once, in its row",
                   same == 0 || (a && a->numHits == same),
                   va("%d on the rifle's Aim, %d their own; the rifle's row %d classes", same, own, a ? a->numHits : 0));
            float s[numIssues]{};
            s[0] = 1.5f;
            record(1, agpose::Gun, agpose::Carry, 0, IssueReach, s, false);
            const Row* sm     = rowOf(1, agpose::Gun, agpose::Carry, 0);
            const bool hidden = !listed(sm);
            q.showSmall       = true;
            const bool shownS = listed(sm);
            q.showSmall       = false;
            tcheck("1.5 u short: small, hidden until Small is ticked",
                   sm && sm->tier == TierSmall && hidden && shownS,
                   va("tier %s", sm ? tierNames[sm->tier] : "none"));
            float z[numIssues]{};
            record(2, agpose::Gun, agpose::Carry, 0, 0u, z, false, true);
            const Row*    lg = rowOf(2, agpose::Gun, agpose::Carry, 0);
            const Summary su = summarize();
            tcheck("a let go listed apart, not a problem",
                   lg && lg->letGo && lg->flags == 0 && su.letGo == 1 && !listed(lg),
                   va("let go %d, keys with problems %d", su.letGo, su.keys));
            bool sorted = true;
            for (za::SizeT k = 1; k < q.order.size(); k++)
            {
                sorted = sorted && poseGroup(q.rows[q.order[k - 1]].pose) <= poseGroup(q.rows[q.order[k]].pose);
            }
            summaryText(su, text, sizeof(text));
            tcheck("sorted: the stances, the strikes, the rare poses", sorted && q.order.size() >= 3, text);
            {
                // (rigsolve4) Auto-Fix's "worse", by a row's own measures (reach, in the body, wrist)
                const auto worse = [](unsigned b, glm::vec3 bv, bool bLet, unsigned a, glm::vec3 av, bool aLet)
                {
                    float bw[numIssues]{}, aw[numIssues]{};
                    for (int k = 0; k < 3; k++)
                    {
                        bw[k] = bv[k];
                        aw[k] = av[k];
                    }
                    return fixWorse(b, bw, bLet, a, aw, aLet);
                };
                const glm::vec3 none{0.f};
                // (his Death Knight Sword Overhead wind-up: 2.8 u past its arm, 4.0 after)
                const bool grew = worse(IssueReach, {2.8f, 0.f, 0.f}, false, IssueReach, {4.f, 0.f, 0.f}, false);
                const bool gone = worse(IssuePushed | IssueWrist, {0.f, 0.8f, 6.3f}, false, 0u, none, false);
                // (the sum better, one listed measure larger)
                const bool one = worse(IssueReach | IssuePushed, {4.f, 0.6f, 0.f}, false, IssuePushed, {0.f, 1.2f, 0.f}, false);
                const bool less  = worse(IssueReach, {4.f, 0.f, 0.f}, false, IssueReach, {1.1f, 0.f, 0.f}, false);
                const bool let   = worse(0u, none, false, 0u, none, true);
                const bool fresh = worse(IssueReach, {3.f, 0.f, 0.f}, false, IssueWrist, {0.f, 0.f, 9.f}, false);
                tcheck("Auto-Fix's worse: a listed measure larger than before, a new issue, a hand let go; never a smaller one",
                       grew && !gone && one && !less && let && fresh,
                       va("2.8 -> 4.0 u %d, issues gone %d, one of two larger %d, 4.0 -> 1.1 u %d, let go %d, a new issue %d",
                          grew,
                          gone,
                          one,
                          less,
                          let,
                          fresh));
                // (rigsolve3's move for a hand too near its shoulder: out from it; one past its arm: towards it)
                posestudio::Note n;
                n.t.goal[1]          = agarms::Goal::Point;
                n.placed.shoulder[1] = glm::vec3{0.f, 8.f, 20.f};
                n.placed.wristAt[1]  = glm::vec3{4.f, 8.f, 20.f};
                n.placed.chest.pos   = glm::vec3{0.f, 0.f, 20.f};
                n.placed.reach[1]    = 0.8f;
                n.placed.tooNear[1]  = 0.8f;
                glm::vec3   by[2]{none, none};
                float       turned  = 0.f;
                const float m1      = fixMove(n, aim, agpose::Aim, turned, false, by);
                const float out1    = glm::dot(by[1], glm::normalize(n.placed.wristAt[1] - n.placed.shoulder[1]));
                n.placed.tooNear[1] = 0.f;
                const float m2      = fixMove(n, aim, agpose::Aim, turned, false, by);
                const float out2    = glm::dot(by[1], glm::normalize(n.placed.wristAt[1] - n.placed.shoulder[1]));
                tcheck("Auto-Fix's move: a hand 0.8 u too near its shoulder goes out from it, one past its arm towards it",
                       m1 > 0.8f && out1 > 0.8f && m2 > 0.8f && out2 < -0.8f,
                       va("too near: %.2f u out from the shoulder; past its arm: %.2f u",
                          static_cast<double>(out1),
                          static_cast<double>(out2)));
            }
            q.rows.clear();
            q.ordered = false;
            // A key out of reach: the gun 30 forward
            t.code        = aim;
            t.key0        = agpose::value(aim);
            t.key1        = agpose::value(carry);
            agpose::Key k = t.key0;
            k.v[agpose::RPos].x += 30.f;
            agpose::set(aim, k);
            q.holdSince = host_framecount;
            t.wait      = settleFrames * 2;
            t.phase     = 1;
            return;
        }
        case 1:
        {
            const Hit* h = hitOf(0, agpose::Gun, agpose::Aim, 0);
            // (rigsolve4: waited for, not counted on after a fixed 48 frames: the key's verdict comes once the hands
            // stand still, later since a moved goal is eased (swings4); at most 300 frames more)
            if (!(h && h->live && (h->flags & IssueReach)) && t.tries++ < 300)
            {
                return;
            }
            tcheck("the key out of reach listed live, big",
                   h && (h->flags & IssueReach) && h->live && tierOfFlags(h->flags, h->worst, nullptr) == TierBig,
                   va("reach %.2f", static_cast<double>(h ? h->worst[0] : 0.f)));
            t.undoSize = static_cast<int>(st.undo.size());
            fixOne(0, agpose::Gun, agpose::Aim, 0);
            t.phase = 2;
            return;
        }
        case 2:
        {
            if (q.fix.i >= 0 || q.fix.jobs.empty())
            {
                return;
            }
            const FixJob j     = q.fix.jobs[0];
            const float  moved = agpose::value(aim).v[agpose::RPos].x - t.key0.v[agpose::RPos].x;
            q_snprintf(text,
                       sizeof(text),
                       "%s, %d rounds, the key now %.2f forward of before (was 30), reach %.2f",
                       fixStatusNames[j.status],
                       j.rounds,
                       static_cast<double>(moved),
                       static_cast<double>(st.note.placed.reach[0]));
            tcheck("Auto-Fix: in reach by the miss itself, in few rounds",
                   j.status == FixDone && j.rounds <= 3 && moved < 25.f && st.note.placed.reach[0] < issueAt[0],
                   text);
            undo();
            tcheck("one undo step puts it back",
                   za::abs(agpose::value(aim).v[agpose::RPos].x - t.key0.v[agpose::RPos].x - 30.f) < 0.011f &&
                       static_cast<int>(st.undo.size()) == t.undoSize,
                   "the key 30 forward again");
            // The off hand off its grip: the second grip 14 forward along the gun (the hand slid back)
            agpose::Key g = t.key0;
            g.v[agpose::GripPos].x += 14.f;
            agpose::set(aim, g);
            q.holdSince = host_framecount;
            t.wait      = settleFrames * 2;
            t.phase     = 3;
            return;
        }
        case 3:
        {
            const Hit* h = hitOf(0, agpose::Gun, agpose::Aim, 0);
            tcheck("the off hand slid off its grip, listed",
                   h && (h->flags & IssueGrip),
                   va("slid %.2f, held %d", static_cast<double>(st.note.placed.slid), st.note.placed.held2 ? 1 : 0));
            t.undoSize = static_cast<int>(st.undo.size());
            fixOne(0, agpose::Gun, agpose::Aim, 0);
            t.phase = 4;
            return;
        }
        case 4:
        {
            if (q.fix.i >= 0 || q.fix.jobs.empty())
            {
                return;
            }
            const FixJob      j  = q.fix.jobs[0];
            const agpose::Key k  = agpose::value(aim);
            const float       gx = k.v[agpose::GripPos].x - t.key0.v[agpose::GripPos].x - 14.f;
            const float       rp = keyDist(k, t.key0, agpose::RPos);
            q_snprintf(text,
                       sizeof(text),
                       "%s, %d rounds; Grip Place moved %.2f along the gun, Right Place %.2f; slid %.2f",
                       fixStatusNames[j.status],
                       j.rounds,
                       static_cast<double>(gx),
                       static_cast<double>(rp),
                       static_cast<double>(j.afterW[4]));
            tcheck("Auto-Fix: the off hand by its Grip Place, the gun left where it was",
                   (j.status == FixDone || j.status == FixBetter) && gx < -1.f && rp < 0.02f && !(j.after & IssueGrip),
                   text);
            undo();
            tcheck("one undo step puts it back",
                   za::abs(agpose::value(aim).v[agpose::GripPos].x - t.key0.v[agpose::GripPos].x - 14.f) < 0.011f &&
                       static_cast<int>(st.undo.size()) == t.undoSize,
                   "the grip 14 forward again");
            // A batch: Carry and Aim both out of reach, each held (live rows), then Fix All Big in View's preview
            agpose::set(aim, t.key0);
            agpose::Key c = t.key1;
            c.v[agpose::RPos].x += 30.f;
            agpose::set(carry, c);
            q.rows.clear();
            st.pdPose   = agpose::Carry;
            q.holdSince = host_framecount;
            t.wait      = settleFrames * 2;
            t.phase     = 5;
            return;
        }
        case 5:
        {
            agpose::Key a = t.key0;
            a.v[agpose::RPos].x += 30.f;
            agpose::set(aim, a);
            st.pdPose   = agpose::Aim;
            q.holdSince = host_framecount;
            // (rigsolve3: the subject arrives at its Aim key: its second grip taken and settled before its row)
            t.wait  = arriveMost + arriveTake + arriveSettle + settleFrames * 2;
            t.phase = 6;
            return;
        }
        case 6:
        {
            const Summary su = summarize();
            tcheck("both keys listed big", su.bigAll == 2, va("%d big", su.bigAll));
            t.undoSize = static_cast<int>(st.undo.size());
            fixBig(true);
            t.phase = 7;
            return;
        }
        case 7:
        {
            if (q.fix.i >= 0)
            {
                return;
            }
            int done = 0;
            for (const FixJob& j : q.fix.jobs)
            {
                done += j.status == FixDone ? 1 : 0;
            }
            const float ax = agpose::value(aim).v[agpose::RPos].x - t.key0.v[agpose::RPos].x;
            const float cx = agpose::value(carry).v[agpose::RPos].x - t.key1.v[agpose::RPos].x;
            q_snprintf(text,
                       sizeof(text),
                       "%d keys, %d fixed; after the preview Aim %.2f and Carry %.2f forward (30 each), undo entries %d (were %d)",
                       static_cast<int>(q.fix.jobs.size()),
                       done,
                       static_cast<double>(ax),
                       static_cast<double>(cx),
                       static_cast<int>(st.undo.size()),
                       t.undoSize);
            tcheck("Fix All Big in View: both fixed, a preview (each key put back until Apply)",
                   q.fix.ready && q.fix.jobs.size() == 2 && done == 2 && za::abs(ax - 30.f) < 0.011f &&
                       za::abs(cx - 30.f) < 0.011f && static_cast<int>(st.undo.size()) == t.undoSize,
                   text);
            fixApply(true);
            const float ax2 = agpose::value(aim).v[agpose::RPos].x - t.key0.v[agpose::RPos].x;
            const float cx2 = agpose::value(carry).v[agpose::RPos].x - t.key1.v[agpose::RPos].x;
            tcheck("Apply: both keys fixed, one undo step",
                   ax2 < 25.f && cx2 < 25.f && static_cast<int>(st.undo.size()) == t.undoSize + 1,
                   va("Aim %.2f, Carry %.2f forward", static_cast<double>(ax2), static_cast<double>(cx2)));
            undo();
            const float ax3 = agpose::value(aim).v[agpose::RPos].x - t.key0.v[agpose::RPos].x;
            const float cx3 = agpose::value(carry).v[agpose::RPos].x - t.key1.v[agpose::RPos].x;
            tcheck("one undo puts both back",
                   za::abs(ax3 - 30.f) < 0.011f && za::abs(cx3 - 30.f) < 0.011f,
                   va("Aim %.2f, Carry %.2f forward", static_cast<double>(ax3), static_cast<double>(cx3)));
            agpose::set(aim, t.key0);
            agpose::set(carry, t.key1);
            tcheck("the keys put back", sameKey(t.key0, aim) && sameKey(t.key1, carry), "Aim and Carry as they were");
            // (rigsolve4) A fix that makes it worse: the gun 30 forward, every move the wrong way
            agpose::Key k = t.key0;
            k.v[agpose::RPos].x += 30.f;
            agpose::set(aim, k);
            t.key1 = k;
            q.rows.clear();
            q.fix.testWay = -1.f;
            q.holdSince   = host_framecount;
            t.wait        = arriveMost + arriveTake + arriveSettle + settleFrames * 2;
            t.phase       = 8;
            return;
        }
        case 8:
        {
            const Hit* h = hitOf(0, agpose::Gun, agpose::Aim, 0);
            t.reach0     = h ? h->worst[0] : 0.f;
            t.undoSize   = static_cast<int>(st.undo.size());
            fixOne(0, agpose::Gun, agpose::Aim, 0);
            t.phase = 9;
            return;
        }
        case 9:
        {
            if (q.fix.i >= 0 || q.fix.jobs.empty())
            {
                return;
            }
            const FixJob j = q.fix.jobs[0];
            q_snprintf(text,
                       sizeof(text),
                       "%s, %d round%s, moved %.2f u the wrong way; the row's reach %.2f u before, %.2f after; the key %s",
                       fixStatusNames[j.status],
                       j.rounds,
                       j.rounds == 1 ? "" : "s",
                       static_cast<double>(j.moved),
                       static_cast<double>(t.reach0),
                       static_cast<double>(j.afterW[0]),
                       sameKey(t.key1, aim) ? "as it was" : "CHANGED");
            tcheck("Auto-Fix: a move that leaves the row's measure worse is put back, the key as it was (hand work)",
                   j.status == FixHand && j.rounds >= 1 && j.moved > 0.5f && t.reach0 > issueAt[0] &&
                       sameKey(t.key1, aim) && za::abs(j.afterW[0] - j.beforeW[0]) < 0.001f,
                   text);
            q.fix.testWay = 1.f;
            agpose::set(aim, t.key0);
            tend();
            return;
        }
        default:
            tend();
            return;
    }
}

void rigstudioAutofixTest_f()
{
    if (!st.open)
    {
        Con_Printf("rigstudio_autofix: the studio is not open (vr_rigstudio monster_vr_grunt 4)\n");
        return;
    }
    q.t         = RigstudioQolTest{};
    q.t.autofix = true;
    q.t.phase   = 0;
}

/// ---- vr_rigstudio_test_solve (rigsolve): the off hand's key never ahead of the hand; a far-off grip offset named
// as the cause, with its Reset; another hotspot in reach offered ----
// The subject a shotgun grunt (vr_rigstudio monster_vr_grunt 4), its Aim key. Ends `rigstudio_solve: N passed, M failed`.
struct SolveTest
{
    int            phase{-1}, wait{0}, total{0}, drags{0}, frames{0};
    bool           asDrawn{false};
    agpose::Key    key0;
    float          slid0{0.f}, x0{0.f}, oldWay{0.f}, dist{2.f};
    int            undo0{0};
    testkit::Tally c;
    float          trial{0.f};    // (rigsolve4: the other hotspot's slide as tried)
    bool           picked{false}; // ... picks0 taken
    za::String     picks0;        // ... vr_agrunt_offgrips before the test's picks
};
SolveTest       solveTest;        // seat-shared: the Rig Studio is one flat-screen window
rigpose::Rigid  solveDragFrom;    // seat-shared: ... a test drag's handle at its grab (world)
constexpr float offSlack = 0.25f; // (vr_posestudio.cpp offDrawnUnits: a hand this near its goal is on it)

void solveCheck(const char* what, bool ok, const char* text)
{
    Con_Printf("rigstudio_solve: %s: %s: %s\n", what, text, ok ? "PASS" : "FAIL");
    solveTest.c.check(ok);
}

void solveEnd()
{
    SolveTest& t = solveTest;
    agpose::clearPreview();
    agpose::set(agpose::code(0, agpose::Gun, agpose::Aim, 0), t.key0);
    if (t.picked)
    {
        Cvar_SetQuick(&vr_agrunt_offgrips, t.picks0.cStr());
    }
    t.phase = -1;
    t.c.verdict("rigstudio_solve");
}

// One frame of a handle drag of the off hand's grip, `dist` units forward along the gun, held four frames, then let go.
// True once let go.
bool solveDrag(bool asDrawn)
{
    SolveTest&     t   = solveTest;
    const int      aim = agpose::code(0, agpose::Gun, agpose::Aim, 0);
    rigpose::Rigid f;
    if (t.frames == 0)
    {
        if (!posePart(12, f) || !posestudio::deskBegin(st.note, 12, aim, agpose::Aim, asDrawn))
        {
            return true;
        }
        t.frames = 1;
        return false;
    }
    if (t.frames <= 5)
    {
        // (the mouse: `dist` units along the gun from the grab's place, reached over four frames and held)
        rigpose::Rigid at = solveDragFrom;
        at.pos += partAxes(12) * glm::vec3{t.dist * za::min(1.f, static_cast<float>(t.frames) / 4.f), 0.f, 0.f};
        posestudio::deskDrag(st.note, at, glm::quat{1.f, 0.f, 0.f, 0.f});
        t.frames++;
        return false;
    }
    posestudio::deskEnd(true);
    (void)posestudio::deskSaid();
    t.frames    = 0;
    q.holdSince = host_framecount;
    return true;
}

void solveTestTick()
{
    SolveTest& t = solveTest;
    if (t.phase < 0)
    {
        return;
    }
    if (++t.total > 72 * 240)
    {
        solveCheck("the test", false, "timed out");
        solveEnd();
        return;
    }
    if (t.wait > 0)
    {
        t.wait--;
        return;
    }
    const int             aim = agpose::code(0, agpose::Gun, agpose::Aim, 0);
    const agarms::Placed& P   = st.note.placed;
    char                  text[400];
    switch (t.phase)
    {
        case 0: // the subject a shotgun grunt in Aim; his enforcer's values of 119020 on its grip offset
        {
            if (!noteFresh() || st.subjClass != agpose::Gun || st.subjKind != 0)
            {
                return;
            }
            st.tool         = Tool::PoseKeys;
            st.pdFollow     = true;
            st.aim.selected = false;
            st.pdPose       = agpose::Aim;
            st.pdPart       = 12;
            q.fKind = q.fClass = q.fIssue = q.fGroup = -1;
            q.showSmall = q.showCosmetic = q.classOnly = false;
            q.rows.clear();
            t.key0                = agpose::value(aim);
            agpose::Key k         = t.key0;
            k.v[agpose::GripPos]  = glm::vec3{25.87f, -1.55f, -4.f};
            k.v[agpose::GripTurn] = glm::vec3{-20.4f, 65.f, -30.8f};
            agpose::set(aim, k);
            q.holdSince = host_framecount;
            t.wait      = 200; // (the grip's dwell and ease, then the verdict's window)
            t.phase     = 1;
            return;
        }
        case 1: // listed by its cause, not as a reach or a let go; the Reset
        {
            const Row* r = rowOf(0, agpose::Gun, agpose::Aim, 0);
            describe(r ? *r : Row{}, text, sizeof(text));
            solveCheck("a grip offset 26 forward: the row names the offset, not the reach",
                       r && (r->flags & IssueFar) && !(r->flags & IssueGrip) && listed(r) && r->tier == TierBig &&
                           keyFar(r->owner) && strstr(text, "off-hand offset far off") && !P.held2,
                       text);
            t.undo0 = static_cast<int>(st.undo.size());
            resetFarGrip(aim);
            q.holdSince = host_framecount;
            t.wait      = 200;
            t.phase     = 2;
            return;
        }
        case 2:
        {
            const agpose::Key k = agpose::value(aim);
            const Row*        r = rowOf(0, agpose::Gun, agpose::Aim, 0);
            q_snprintf(text,
                       sizeof(text),
                       "grip offset now %.2f u, %.1f deg; the hand %s, slid %.2f; undo steps +%d",
                       static_cast<double>(glm::length(k.v[agpose::GripPos])),
                       static_cast<double>(glm::length(k.v[agpose::GripTurn])),
                       P.held2 ? "on its grip" : "off the gun",
                       static_cast<double>(P.slid),
                       static_cast<int>(st.undo.size()) - t.undo0);
            solveCheck("Reset: the offset zero, the hand back on its grip, the row gone, one undo step",
                       glm::length(k.v[agpose::GripPos]) < 0.001f && glm::length(k.v[agpose::GripTurn]) < 0.001f &&
                           P.held2 && (!r || !(r->flags & IssueFar)) && static_cast<int>(st.undo.size()) == t.undo0 + 1 &&
                           glm::length(k.v[agpose::RPos] - t.key0.v[agpose::RPos]) < 0.001f,
                       text);
            // The drags: the grip 14 forward (the hand slides back along the gun, still holding)
            agpose::Key s = t.key0;
            s.v[agpose::GripPos].x += 14.f;
            agpose::set(aim, s);
            q.holdSince = host_framecount;
            t.wait      = 120;
            t.phase     = 3;
            return;
        }
        case 3: // another hotspot in reach is offered (rigsolve4: by its trial), and its pick solves it
        {
            t.slid0       = P.slid;
            t.trial       = P.trials > 0 ? P.trialSlid[0] : -1.f;
            const int use = useGripFor(st.note, 0, agpose::Gun, agpose::Aim);
            q_snprintf(text,
                       sizeof(text),
                       "slid %.2f back, held %d; offered grip %d (hotspot %d tried: would take it %d, slid %.2f, reach %.2f)",
                       static_cast<double>(P.slid),
                       P.held2 ? 1 : 0,
                       use,
                       P.trials > 0 ? P.trialNth[0] : 0,
                       P.trials > 0 && P.trialTake[0] ? 1 : 0,
                       static_cast<double>(t.trial),
                       static_cast<double>(P.trials > 0 ? P.trialReach[0] : -1.f));
            solveCheck("14 forward: the hand slides back, and the shotgun's other hotspot (in reach) is offered",
                       P.held2 && P.slid > 2.f && use == 2,
                       text);
            t.picks0 = za::String{vr_agrunt_offgrips.string ? vr_agrunt_offgrips.string : ""};
            t.picked = true;
            gripPick(2, false);
            q.holdSince = host_framecount;
            t.wait      = 200;
            t.phase     = 20;
            return;
        }
        case 20: // ... the offered pick made: solved, as its trial told
        {
            const GripSpots g = gripSpots();
            q_snprintf(text,
                       sizeof(text),
                       "hotspot %d picked: the hand held %d, slid %.2f, reach %.2f (tried: slid %.2f)",
                       g.inEffect,
                       P.held2 ? 1 : 0,
                       static_cast<double>(P.slid),
                       static_cast<double>(P.reach[1]),
                       static_cast<double>(t.trial));
            solveCheck("the offered pick solves it, as its trial told: the hand on hotspot 2, no slide, in reach",
                       g.inEffect == 2 && P.held2 && P.slid <= issueAt[4] && P.reach[1] <= issueAt[0] &&
                           za::abs(P.slid - t.trial) < 0.5f,
                       text);
            // (the pick undone; hotspot 2 given a grip offset of its own, 14 forward too: there it would slide as well)
            undo();
            agoffgrip::setKeyGrip(aim, g.slot, 2, glm::vec3{14.f, 0.f, 0.f}, glm::vec3{0.f});
            q.holdSince = host_framecount;
            t.wait      = 200;
            t.phase     = 21;
            return;
        }
        case 21: // a hotspot that would not help is not offered
        {
            t.trial       = P.trials > 0 ? P.trialSlid[0] : -1.f;
            const int use = useGripFor(st.note, 0, agpose::Gun, agpose::Aim);
            q_snprintf(text,
                       sizeof(text),
                       "on hotspot %d slid %.2f back, held %d; hotspot %d tried: slid %.2f, would take it %d; offered grip %d",
                       gripSpots().inEffect,
                       static_cast<double>(P.slid),
                       P.held2 ? 1 : 0,
                       P.trials > 0 ? P.trialNth[0] : 0,
                       static_cast<double>(t.trial),
                       P.trials > 0 && P.trialTake[0] ? 1 : 0,
                       use);
            solveCheck("the other hotspot 14 forward too: tried, the hand would slide there as well: not offered",
                       gripSpots().inEffect == 1 && P.held2 && P.slid > 2.f && P.trials == 1 && P.trialNth[0] == 2 &&
                           t.trial > issueAt[4] && use == 0,
                       text);
            gripPick(2, false);
            q.holdSince = host_framecount;
            t.wait      = 200;
            t.phase     = 22;
            return;
        }
        case 22: // ... the pick made all the same: what the trial told
        {
            q_snprintf(text,
                       sizeof(text),
                       "hotspot %d picked: the hand held %d, slid %.2f back (tried: %.2f; on hotspot 1: %.2f)",
                       gripSpots().inEffect,
                       P.held2 ? 1 : 0,
                       static_cast<double>(P.slid),
                       static_cast<double>(t.trial),
                       static_cast<double>(t.slid0));
            solveCheck("that pick made all the same does what its trial told: the hand slid back there too",
                       gripSpots().inEffect == 2 && za::abs(P.slid - t.trial) < 0.5f && (!P.held2 || P.slid > issueAt[4]),
                       text);
            undo();
            Cvar_SetQuick(&vr_agrunt_offgrips, t.picks0.cStr()); // (hotspot 2's offset dropped: as before the test)
            q.holdSince = host_framecount;
            t.wait      = 200;
            t.phase     = 23;
            return;
        }
        case 23: // then three drags the old way (as Auto-Fix's own moves still are)
        {
            t.slid0   = P.slid;
            t.drags   = 0;
            t.frames  = 0;
            t.asDrawn = false;
            t.phase   = 4;
            return;
        }
        case 4:
        case 6:
        {
            if (t.frames == 0)
            {
                if (!posePart(12, solveDragFrom))
                {
                    solveCheck("the drag", false, "no grip offset handle on the subject");
                    solveEnd();
                    return;
                }
            }
            if (!solveDrag(t.asDrawn))
            {
                return;
            }
            t.wait = 40;
            if (++t.drags < 3)
            {
                return;
            }
            t.wait  = 120;
            t.phase = t.phase + 1;
            return;
        }
        case 5:
        {
            t.oldWay = agpose::value(aim).v[agpose::GripPos].x - t.key0.v[agpose::GripPos].x;
            q_snprintf(text,
                       sizeof(text),
                       "the key %.2f forward of his after three drags of 2 (began at 14, the hand slid %.2f), the hand "
                       "now slid %.2f",
                       static_cast<double>(t.oldWay),
                       static_cast<double>(t.slid0),
                       static_cast<double>(P.slid));
            solveCheck("the old way: every drag against the arm's reach adds to the key, the hand where it was",
                       t.oldWay > 14.f + 5.5f && P.slid > t.slid0 + 5.f,
                       text);
            agpose::Key s = t.key0;
            s.v[agpose::GripPos].x += 14.f;
            agpose::set(aim, s);
            q.holdSince = host_framecount;
            t.drags     = 0;
            t.frames    = 0;
            t.asDrawn   = true;
            t.wait      = 120;
            t.phase     = 6;
            return;
        }
        case 7:
        {
            const float now = agpose::value(aim).v[agpose::GripPos].x - t.key0.v[agpose::GripPos].x;
            q_snprintf(text,
                       sizeof(text),
                       "the key %.2f forward of his after three drags of 2 (began at 14, the hand then slid %.2f: its reach "
                       "%.2f), the hand now slid %.2f, held %d",
                       static_cast<double>(now),
                       static_cast<double>(t.slid0),
                       static_cast<double>(14.f - t.slid0),
                       static_cast<double>(P.slid),
                       P.held2 ? 1 : 0);
            solveCheck("a drag starts and ends where the hand is drawn: the key stays at the arm's reach",
                       now < 14.f - t.slid0 + 1.f && now > 14.f - t.slid0 - 1.5f && P.held2 && P.slid < 0.5f,
                       text);
            // (one long drag, 14 past the reach: where the old way left the hand off the gun and its handle gone)
            t.dist   = 14.f;
            t.frames = 0;
            t.phase  = 8;
            return;
        }
        case 8:
        {
            if (t.frames == 0 && !posePart(12, solveDragFrom))
            {
                solveCheck("the long drag", false, "no grip offset handle on the subject");
                solveEnd();
                return;
            }
            if (!solveDrag(true))
            {
                return;
            }
            t.wait  = 200;
            t.phase = 9;
            return;
        }
        case 9:
        {
            const float    now = agpose::value(aim).v[agpose::GripPos].x - t.key0.v[agpose::GripPos].x;
            rigpose::Rigid f;
            q_snprintf(text,
                       sizeof(text),
                       "the key %.2f forward of his (its reach %.2f), the hand slid %.2f, held %d, its handle %s",
                       static_cast<double>(now),
                       static_cast<double>(14.f - t.slid0),
                       static_cast<double>(P.slid),
                       P.held2 ? 1 : 0,
                       posePart(12, f) ? "there" : "GONE");
            solveCheck("one drag 14 past the reach: the hand still on the gun, its handle there, the key at its reach",
                       now < 14.f - t.slid0 + 1.f && P.held2 && P.slid < 0.5f && posePart(12, f),
                       text);
            // (in reach nothing is taken off: a drag of 2 back is 2 back)
            agpose::set(aim, t.key0);
            q.holdSince = host_framecount;
            t.wait      = 120;
            t.phase     = 10;
            return;
        }
        case 10:
        {
            rigpose::Rigid f;
            const bool     can = posePart(12, f) && posestudio::deskBegin(st.note, 12, aim, agpose::Aim);
            if (can)
            {
                f.pos += partAxes(12) * glm::vec3{-2.f, 0.f, 0.f};
                posestudio::deskDrag(st.note, f, glm::quat{1.f, 0.f, 0.f, 0.f});
                posestudio::deskEnd(true);
            }
            const glm::vec3 d = agpose::value(aim).v[agpose::GripPos] - t.key0.v[agpose::GripPos];
            q_snprintf(text,
                       sizeof(text),
                       "the key moved %.2f %.2f %.2f (the hand was slid %.2f at the grab)",
                       static_cast<double>(d.x),
                       static_cast<double>(d.y),
                       static_cast<double>(d.z),
                       static_cast<double>(P.slid));
            solveCheck("a hand in reach: a drag of 2 back moves the key 2 back, nothing else",
                       can && P.slid < offSlack && glm::length(d - glm::vec3{-2.f, 0.f, 0.f}) < 0.02f,
                       text);
            solveEnd();
            return;
        }
        default:
            solveEnd();
            return;
    }
}

void solveTest_f()
{
    if (!st.open)
    {
        Con_Printf("rigstudio_solve: the studio is not open (vr_rigstudio monster_vr_grunt 4)\n");
        return;
    }
    solveTest       = SolveTest{};
    solveTest.phase = 0;
}

// ---- vr_rigstudio_test_causes (rigsolve3): a reach named by its cause with the button that solves it; the rows too
// small to see not counted.

void causesTest_f()
{
    testkit::Tally c;
    const auto     check = [&](const char* what, bool ok, const char* text)
    {
        Con_Printf("rigstudio_causes: %s: %s: %s\n", what, text, ok ? "PASS" : "FAIL");
        c.check(ok);
    };
    // (a row's text as the window writes it: its issues, then its hint)
    const auto text = [](const posestudio::Note& n, float listed, int useGrip, char* out, int size)
    {
        Row r;
        r.flags    = IssueReach;
        r.worst[0] = listed;
        r.why      = reachWhyOf(n, listed);
        r.useGrip  = useGrip;
        char hint[96];
        describe(r, out, size);
        solveHint(r, hint, sizeof(hint));
        q_strlcat(out, hint, static_cast<size_t>(size));
    };
    const auto has = [](const char* t, const char* part) { return strstr(t, part) != nullptr; };
    char       t[256];
    {
        posestudio::Note n;
        n.placed.reach[0] = 2.3f;
        text(n, 2.3f, 0, t, sizeof(t));
        check("the weapon hand past its arm",
              has(t, "right hand 2.3 u past its arm at full IK stretch") && has(t, "Fix moves the weapon nearer"),
              t);
        n.placed.reach[0] = 0.f;
        n.placed.reach[1] = 1.4f;
        text(n, 1.4f, 2, t, sizeof(t));
        check("the off hand past its arm, another hotspot offered",
              has(t, "left hand 1.4 u past its arm") && has(t, "Use grip 2"),
              t);
    }
    {
        posestudio::Note n;
        n.placed.reach[0]   = 0.9f;
        n.placed.cleared[0] = 0.9f;
        text(n, 0.9f, 0, t, sizeof(t));
        check("a hand turned out of the torso",
              has(t, "right hand kept 0.9 u out of the torso") && !has(t, "out of reach"),
              t);
    }
    {
        posestudio::Note n;
        n.placed.reach[1]   = 0.8f;
        n.placed.tooNear[1] = 0.8f;
        text(n, 0.8f, 0, t, sizeof(t));
        check("a hand too near its shoulder",
              has(t, "left hand 0.8 u too near its shoulder") && has(t, "Fix moves it out"),
              t);
    }
    {
        posestudio::Note n;
        n.placed.reach[0]   = 1.1f;
        n.placed.limited[0] = 1.1f;
        text(n, 1.1f, 0, t, sizeof(t));
        check("a hand held by its shoulder's limit", has(t, "right hand held 1.1 u back by its shoulder's limit"), t);
        n.placed.reach[0] = 0.f;
        text(n, 0.7f, 0, t, sizeof(t));
        check("a reach only at a moment of a moving pose", has(t, "at a moment of its motion"), t);
    }
    {
        // (the rows too small to see: not counted, not listed, unless Cosmetic is ticked)
        // (two rows laid on the list, counted, taken off again: the list as it was)
        const bool show0 = q.showCosmetic;
        const int  f0[4] = {q.fKind, q.fClass, q.fIssue, q.fGroup};
        q.fKind = q.fClass = q.fIssue = q.fGroup = -1;
        q.showCosmetic                           = false;
        const Summary a0                         = summarize();
        q.showCosmetic                           = true;
        const Summary b0                         = summarize();
        float         w[numIssues]{};
        w[0] = 0.7f;
        record(0, agpose::Gun, agpose::Aim, 0, IssueReach, w, false);
        w[0] = 3.f;
        record(0, agpose::Gun, agpose::Carry, 0, IssueReach, w, false);
        const Summary b = summarize();
        q.showCosmetic  = false;
        const Summary a = summarize();
        q_snprintf(t,
                   sizeof(t),
                   "unticked %d more keys (%d more below what shows), ticked %d more keys",
                   a.keys - a0.keys,
                   a.below - a0.below,
                   b.keys - b0.keys);
        check("a row too small to see is not counted",
              a.keys - a0.keys == 1 && a.below - a0.below == 1 && a.bigAll - a0.bigAll == 1 && b.keys - b0.keys == 2 &&
                  b.cosmetic - b0.cosmetic == 1,
              t);
        w[0] = 0.f;
        record(0, agpose::Gun, agpose::Aim, 0, 0u, w, false);
        record(0, agpose::Gun, agpose::Carry, 0, 0u, w, false);
        q.showCosmetic = show0;
        q.fKind        = f0[0];
        q.fClass       = f0[1];
        q.fIssue       = f0[2];
        q.fGroup       = f0[3];
        q.ordered      = false;
    }
    c.verdict("rigstudio_causes");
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
// ---- The studio's stand-ins left behind (rigposes) ----

// A studio's stand-in: a monster the studio holds (its aim target's fields set, never hurt). The subject and the grid's
// are held by number; any other is a stray: one saved with a game, or left by a studio that lost track of it.
[[nodiscard]] bool standIn(edict_t* e)
{
    const progs::FieldOffsets& f = progs::fields();
    if (e->free || e->v.takedamage != 0.f || e->v.health <= 0.f ||
        ZA_STRNCMP(PR_GetString(e->v.classname), "monster_", 8) != 0)
    {
        return false;
    }
    return glm::length(progs::fieldVec(e, f.vr_rs_aim)) > 0.f || progs::fieldFloatOr(e, f.vr_rs_aimon, 0.f) != 0.f;
}

[[nodiscard]] bool ownStandIn(int ent)
{
    if (ent == st.subject && st.subject > 0)
    {
        return true;
    }
    for (int i = 0; i < q.gridCount; i++)
    {
        if (q.g[i].ent == ent)
        {
            return true;
        }
    }
    return false;
}

// How many stand-ins the map holds (`strays`: those that are neither the subject nor the grid's).
[[nodiscard]] int countStandIns(int* strays)
{
    int n = 0, s = 0;
    if (sv.active)
    {
        const progs::ServerVm vm;
        for (int i = svs.maxclients + 1; i < qcvm->num_edicts; i++)
        {
            if (standIn(EDICT_NUM(i)))
            {
                n++;
                s += ownStandIn(i) ? 0 : 1;
            }
        }
    }
    if (strays)
    {
        *strays = s;
    }
    return n;
}

// Every stray stand-in removed with what it owns; returns how many.
int sweepStrays()
{
    if (!sv.active)
    {
        return 0;
    }
    const progs::ServerVm vm;
    const func_t          fn = progs::findFunction("VR_RigStudio_Remove");
    int                   n  = 0;
    for (int i = svs.maxclients + 1; fn && i < qcvm->num_edicts; i++)
    {
        edict_t* e = EDICT_NUM(i);
        if (standIn(e) && !ownStandIn(i))
        {
            pr_global_struct->time = qcvm->time;
            pr_global_struct->self = EDICT_TO_PROG(progs::playerEdict());
            G_INT(OFS_PARM0)       = EDICT_TO_PROG(e);
            PR_ExecuteProgram(fn);
            n++;
        }
    }
    if (n > 0)
    {
        Con_Printf("rigstudio: %d humanoid%s left by an earlier studio removed\n", n, n == 1 ? "" : "s");
    }
    q.gt.swept += n;
    return n;
}

// ---- `vr_rigstudio_qol gocheck` (rigposes): every listed row through Go, the subject's verdict against the scan's ----

// (the aim off target is measured on the subject alone: never part of a scan's row)
constexpr unsigned goCompared = ~static_cast<unsigned>(IssueAim);

void goCheckStart()
{
    GoCheck& g = q.go;
    g          = GoCheck{};
    for (const Row& r : q.rows)
    {
        for (int h = 0; h < r.numHits; h++)
        {
            if (r.hits[h].klass == r.klass && !r.hits[h].live && (r.hits[h].flags & goCompared) != 0)
            {
                g.rows.pushBack(GoRow{r.kind, r.klass, r.pose, r.phase, r.hits[h].flags & goCompared});
            }
        }
    }
    g.i = g.rows.empty() ? -1 : 0;
    if (g.i < 0)
    {
        Con_Printf("rigqol gocheck: 0 rows, 0 same, 0 vanished, 0 changed, 0 never held\n");
        return;
    }
    jumpTo(g.rows[0].kind, g.rows[0].klass, g.rows[0].pose, g.rows[0].phase);
}

void goCheckTick()
{
    GoCheck& g = q.go;
    if (g.i < 0)
    {
        return;
    }
    const GoRow& r    = g.rows[static_cast<za::SizeT>(g.i)];
    bool         next = false;
    const bool   on   = q.jumpPose < 0 && st.pdKind == r.kind && st.pdClass == r.klass && st.pdPose == r.pose &&
                        keyPhase() == r.phase && subjectJudged();
    if (!on)
    {
        g.judging = false;
        if (++g.wait > 1200)
        {
            g.unheld++;
            next = true;
        }
    }
    else
    {
        if (!g.judging)
        {
            g.judge   = Judge{};
            g.judging = true;
        }
        float          worst[numIssues];
        bool           letGo = false;
        const unsigned f     = rigstudioQolMeasure(st.note, worst, true, &letGo);
        const bool     skip  = gripUnderWay(st.note, q.arrive);
        if (skip && ++g.wait > 1200)
        {
            g.unheld++;
            next = true;
        }
        else if (judgeFeed(g.judge, f, worst, letGo, st.note, skip))
        {
            const unsigned now = g.judge.last & goCompared;
            g.same += now == r.flags ? 1 : 0;
            g.vanished += now == 0 ? 1 : 0;
            g.changed += now != 0 && now != r.flags ? 1 : 0;
            if (now != r.flags)
            {
                Con_Printf("rigqol gocheck row: %s %s %s %d: scan %x go %x (reach now %.2f, pushed %.2f)\n",
                           agpose::kindTitle(r.kind),
                           agpose::classTitle(r.klass),
                           agpose::poseName(r.klass, r.pose),
                           r.phase,
                           r.flags,
                           now,
                           static_cast<double>(g.judge.lastW[0]),
                           static_cast<double>(g.judge.lastW[1]));
                dumpKey("gokey", st.note, r.kind, r.klass, r.pose, r.phase, g.judge.lastW[4], g.judge);
            }
            next = true;
        }
    }
    if (!next)
    {
        return;
    }
    g.wait    = 0;
    g.judging = false;
    if (++g.i >= static_cast<int>(g.rows.size()))
    {
        Con_Printf("rigqol gocheck: %d rows, %d same, %d vanished, %d changed, %d never held\n",
                   static_cast<int>(g.rows.size()),
                   g.same,
                   g.vanished,
                   g.changed,
                   g.unheld);
        g.i = -1;
        return;
    }
    const GoRow& n = g.rows[static_cast<za::SizeT>(g.i)];
    jumpTo(n.kind, n.klass, n.pose, n.phase);
}

// ---- vr_rigstudio_qol usegrip (rigsolve3) ----

void gripCheckPress()
{
    const GripRow& r = q.gripCheck.rows[static_cast<za::SizeT>(q.gripCheck.i)];
    // (the button's own steps: Go, then the pick once the subject holds the key)
    q.pendGrip      = r.nth;
    q.pendGripUntil = host_framecount + 400;
    jumpTo(r.kind, r.klass, r.pose, r.phase);
}

void gripCheckStart()
{
    GripCheck& g = q.gripCheck;
    g            = GripCheck{};
    g.before     = za::String{vr_agrunt_offgrips.string ? vr_agrunt_offgrips.string : ""};
    orderRows();
    for (const Row& r : q.rows)
    {
        if (r.useGrip <= 0 || !r.flags)
        {
            continue;
        }
        g.offered++;
        for (int h = 0; h < r.numHits; h++)
        {
            const Hit& hit  = r.hits[h];
            bool       have = hit.useGrip <= 0;
            for (const GripRow& o : g.rows)
            {
                // (rigsolve4: every offering row and class, each pick put back before the next)
                have = have || (o.kind == r.kind && o.klass == hit.klass && o.pose == r.pose && o.phase == r.phase);
            }
            if (!have)
            {
                g.rows.pushBack(
                    GripRow{r.kind, hit.klass, r.pose, r.phase, hit.useGrip, hit.flags, hit.worst[0], hit.worst[4], hit.letGo});
            }
        }
    }
    g.i = g.rows.empty() ? -1 : 0;
    if (g.i < 0)
    {
        Con_Printf("rigqol usegrip: %d rows offer another hotspot, 0 tried, 0 solved, 0 better\n", g.offered);
        return;
    }
    gripCheckPress();
}

void gripCheckTick()
{
    GripCheck& g = q.gripCheck;
    if (g.i < 0)
    {
        return;
    }
    const GripRow& r    = g.rows[static_cast<za::SizeT>(g.i)];
    bool           next = false;
    const bool     on   = q.jumpPose < 0 && q.pendGrip == 0 && st.pdKind == r.kind && st.pdClass == r.klass &&
                          st.pdPose == r.pose && keyPhase() == r.phase && subjectJudged();
    const bool     skip = on && gripUnderWay(st.note, q.arrive);
    if (!on || skip)
    {
        g.judging = g.judging && on;
        if (++g.wait > 1200)
        {
            Con_Printf("rigqol usegrip row: %s %s %s %d: grip %d: never judged\n",
                       agpose::kindTitle(r.kind),
                       agpose::classTitle(r.klass),
                       agpose::poseName(r.klass, r.pose),
                       r.phase,
                       r.nth);
            next = true;
        }
    }
    if (on && !next)
    {
        if (!g.judging)
        {
            g.judge   = Judge{};
            g.judging = true;
        }
        float          worst[numIssues];
        bool           letGo = false;
        const unsigned f     = rigstudioQolMeasure(st.note, worst, true, &letGo);
        if (judgeFeed(g.judge, f, worst, letGo, st.note, skip))
        {
            // (solved: the off hand on its grip, no reach, no slide; better: less of them than the scan's)
            const unsigned off   = IssueReach | IssueGrip | IssueFar;
            const unsigned now   = g.judge.last & goCompared;
            const bool     held  = !g.judge.lastLetGo && st.note.placed.held2;
            const bool     clean = held && (now & off) == 0;
            const bool     less  = held && g.judge.lastW[0] + g.judge.lastW[4] < r.reach + r.slid - 0.1f;
            g.solved += clean ? 1 : 0;
            g.better += !clean && less ? 1 : 0;
            Con_Printf("rigqol usegrip row: %s %s %s %d: grip %d: scan %x reach %.2f slid %.2f%s -> %x reach %.2f slid %.2f%s: %s\n",
                       agpose::kindTitle(r.kind),
                       agpose::classTitle(r.klass),
                       agpose::poseName(r.klass, r.pose),
                       r.phase,
                       r.nth,
                       r.flags,
                       static_cast<double>(r.reach),
                       static_cast<double>(r.slid),
                       r.letGo ? " let go" : "",
                       now,
                       static_cast<double>(g.judge.lastW[0]),
                       static_cast<double>(g.judge.lastW[4]),
                       held ? "" : " let go",
                       clean  ? "solved"
                       : less ? "better"
                              : "no better");
            next = true;
        }
    }
    if (!next)
    {
        return;
    }
    g.wait    = 0;
    g.judging = false;
    Cvar_SetQuick(&vr_agrunt_offgrips, g.before.cStr()); // (the pick put back: each row tried from the keys as they were)
    if (++g.i >= static_cast<int>(g.rows.size()))
    {
        Con_Printf("rigqol usegrip: %d rows offer another hotspot, %d tried, %d solved, %d better\n",
                   g.offered,
                   static_cast<int>(g.rows.size()),
                   g.solved,
                   g.better);
        g.i = -1;
        return;
    }
    gripCheckPress();
}

// ---- vr_rigstudio_test_grid (rigposes): the Compare grid's and a scan's humanoids gone by every way out ----

void gtCheck(const char* what, bool ok, const char* text)
{
    Con_Printf("rigstudio_grid: %s: %s: %s\n", what, text, ok ? "PASS" : "FAIL");
    q.gt.c.check(ok);
}

void gtEnd()
{
    q.gt.phase = -1;
    q.gt.c.verdict("rigstudio_grid");
}

// The grid standing: its humanoids spawned and told (each its note).
[[nodiscard]] bool gridUp()
{
    int fresh = 0;
    for (int i = 0; i < q.gridCount; i++)
    {
        fresh += q.g[i].kind >= 0 && q.g[i].noteFrame >= 0 && host_framecount - q.g[i].noteFrame <= 5 ? 1 : 0;
    }
    return q.gridCount > 0 && fresh == q.gridCount;
}

void gridTestTick()
{
    GridTest& t = q.gt;
    if (t.phase < 0)
    {
        return;
    }
    const auto timedOut = [&](const char* what)
    {
        if (++t.wait > 1500)
        {
            gtCheck(what, false, "never happened");
            gtEnd();
        }
    };
    const auto next = [&]
    {
        t.wait = 0;
        t.phase++;
    };
    const auto gone = [&](const char* what)
    {
        int       strays = 0;
        const int n      = countStandIns(&strays);
        gtCheck(what,
                n == t.base && strays == 0 && q.gridCount == 0,
                va("%d stand-ins (%d before), %d strays, grid %d", n, t.base, strays, q.gridCount));
    };
    int strays = 0;
    switch (t.phase)
    {
        case 0: // the subject alone
            if (!st.open || !noteFresh() || st.subjKind < 0)
            {
                timedOut("the subject staged");
                return;
            }
            q.grid = false;
            next();
            return;
        case 1:
            if (q.gridCount > 0)
            {
                timedOut("no grid at first");
                return;
            }
            t.base = countStandIns(&strays);
            gtCheck("the subject alone", t.base == 1 && strays == 0, va("%d stand-ins, %d strays", t.base, strays));
            scanStart(st.subjClass); // (Scan This Class, run to its end)
            next();
            return;
        case 2:
            if (q.scanning && !gridUp())
            {
                timedOut("the scan's grid");
                return;
            }
            gtCheck("a scan's humanoids stand",
                    countStandIns(nullptr) > t.base || !q.scanning,
                    va("%d stand-ins", countStandIns(nullptr)));
            next();
            return;
        case 3:
            if (q.scanning || q.gridCount > 0)
            {
                timedOut("the scan's end");
                return;
            }
            gone("a scan ended: none left");
            scanStart(-1, true); // (Scan This Humanoid, cancelled)
            next();
            return;
        case 4:
            if (!gridUp())
            {
                timedOut("the humanoid scan's grid");
                return;
            }
            gtCheck("Scan This Humanoid: one of its kind",
                    q.gridCount == 1 && q.g[0].kind == st.subjKind,
                    va("%d in the grid, kind %d (the subject's %d)", q.gridCount, q.g[0].kind, st.subjKind));
            scanEnd(true);
            next();
            return;
        case 5:
            if (q.gridCount > 0)
            {
                timedOut("the cancelled scan's grid gone");
                return;
            }
            gone("a scan cancelled: none left");
            q.showCompare = true; // (the Compare window's grid, then the window closed)
            q.compareOpen = true;
            q.grid        = true;
            next();
            return;
        case 6:
            if (!gridUp())
            {
                timedOut("the Compare grid");
                return;
            }
            gtCheck("the Compare grid stands",
                    countStandIns(nullptr) == t.base + q.gridCount,
                    va("%d stand-ins", countStandIns(nullptr)));
            Cbuf_AddText("save rigstudio_gridtest\n"); // (a save with the grid up: none of it in the save)
            next();
            return;
        case 7:
            if (++t.wait < 30 || !gridUp())
            {
                timedOut("the grid back after the save");
                return;
            }
            gtCheck("the grid stands again after a save",
                    countStandIns(&strays) == t.base + q.gridCount && strays == 0,
                    va("%d stand-ins, %d strays", countStandIns(nullptr), strays));
            q.showCompare = false;
            compareWindow();
            next();
            return;
        case 8:
            if (q.gridCount > 0)
            {
                timedOut("the closed Compare window's grid gone");
                return;
            }
            gone("the Compare window closed: none left");
            q.grid = true;
            next();
            return;
        case 9:
            if (!gridUp())
            {
                timedOut("the grid before the load");
                return;
            }
            Cbuf_AddText("load rigstudio_gridtest\n"); // (the save loaded, the studio open: its saved subject a stray)
            t.swept = 0;
            next();
            return;
        case 10:
            if (++t.wait < 60 || !noteFresh())
            {
                timedOut("the subject staged again after the load");
                return;
            }
            gone("a save loaded: the new subject alone");
            gtCheck("the save held the old subject only (none of the grid)",
                    t.swept == 1,
                    va("%d swept after the load", t.swept));
            gtCheck("a save loaded: the grid off", !q.grid && !q.scanning, q.grid ? "still on" : "off");
            q.grid = true;
            next();
            return;
        case 11:
            if (!gridUp())
            {
                timedOut("the grid before the map change");
                return;
            }
            Cbuf_AddText(va("map %s\n", sv.name));
            next();
            return;
        case 12:
            if (++t.wait < 60 || !noteFresh())
            {
                timedOut("the subject staged again after the map change");
                return;
            }
            gone("the map changed: the new subject alone");
            q.grid = true;
            next();
            return;
        case 13:
            if (!gridUp())
            {
                timedOut("the grid before the studio closes");
                return;
            }
            Cbuf_AddText("vr_rigstudio_close\n");
            next();
            return;
        case 14:
            if (st.open)
            {
                timedOut("the studio closed");
                return;
            }
            t.base = 0;
            gone("the studio closed: none left");
            gtEnd();
            return;
        default:
            gtEnd();
            return;
    }
}

void gridTest_f()
{
    if (!st.open)
    {
        Con_Printf("rigstudio_grid: the studio is not open (vr_rigstudio monster_vr_grunt 4)\n");
        return;
    }
    q.gt       = GridTest{};
    q.gt.phase = 0;
}

void qol_f()
{
    const char* a   = Cmd_Argc() > 1 ? Cmd_Argv(1) : "";
    const auto  arg = [](int i) { return Cmd_Argc() > i ? Q_atoi(Cmd_Argv(i)) : 0; };
    if (!ZA_STRCMP(a, "scankind"))
    {
        scanStart(-1, true); // (Scan This Humanoid)
        return;
    }
    if (!ZA_STRCMP(a, "scancancel"))
    {
        if (q.scanning)
        {
            scanEnd(true);
        }
        return;
    }
    if (!ZA_STRCMP(a, "gocheck"))
    {
        goCheckStart();
        return;
    }
    if (!ZA_STRCMP(a, "usegrip"))
    {
        gripCheckStart(); // (rigsolve3: the rows' Use grip N, each pressed and judged)
        return;
    }
    if (!ZA_STRCMP(a, "fargrip"))
    {
        // (rigsolve's checklist scene: the subject's key shown with the grip offset his enforcer's Sprayer Run had,
        // once the subject holds its key; previewed only: nothing of his is archived)
        q.pendFar = true;
        return;
    }
    if (!ZA_STRCMP(a, "standins"))
    {
        int       strays = 0;
        const int n      = countStandIns(&strays);
        Con_Printf("rigqol standins: %d (%d strays), grid %d\n", n, strays, q.gridCount);
        return;
    }
    if (!ZA_STRCMP(a, "scan") || !ZA_STRCMP(a, "scandump"))
    {
        scanStart(Cmd_Argc() > 2 ? arg(2) : -1);
        q.scanDump = !ZA_STRCMP(a, "scandump");
    }
    else if (!ZA_STRCMP(a, "autofix"))
    {
        fixStart();
    }
    else if (!ZA_STRCMP(a, "fixbig"))
    {
        // (rigauto2: Fix All Big in View; "apply": kept as it goes, one undo step, no preview)
        fixBig(Cmd_Argc() < 3 || ZA_STRCMP(Cmd_Argv(2), "apply") != 0);
    }
    else if (!ZA_STRCMP(a, "apply") || !ZA_STRCMP(a, "discard"))
    {
        fixApply(!ZA_STRCMP(a, "apply"));
    }
    else if (!ZA_STRCMP(a, "problems"))
    {
        q.showProblems = arg(2) != 0;
    }
    else if ((!ZA_STRCMP(a, "afterscan") || !ZA_STRCMP(a, "afterfix")) && Cmd_Argc() > 2)
    {
        // (every word after it, spaces kept: "a b,c" is the commands "a b" and "c")
        char cmds[256] = "";
        for (int i = 2; i < Cmd_Argc(); i++)
        {
            q_strlcat(cmds, i > 2 ? " " : "", sizeof(cmds));
            q_strlcat(cmds, Cmd_Argv(i), sizeof(cmds));
        }
        (!ZA_STRCMP(a, "afterscan") ? q.afterScan : q.afterFix) = za::String{cmds};
    }
    else if (!ZA_STRCMP(a, "measure"))
    {
        q.measure = 1;
        scanStart(-1);
    }
    else if (!ZA_STRCMP(a, "summary"))
    {
        printSummary("now");
    }
    else if (!ZA_STRCMP(a, "filter") && Cmd_Argc() > 3)
    {
        // (kind|class|issue|group <n>, -1 every; small|cosmetic 0|1)
        const char* w = Cmd_Argv(2);
        int&        f = !ZA_STRCMP(w, "kind")    ? q.fKind
                        : !ZA_STRCMP(w, "class") ? q.fClass
                        : !ZA_STRCMP(w, "issue") ? q.fIssue
                                                 : q.fGroup;
        if (!ZA_STRCMP(w, "small") || !ZA_STRCMP(w, "cosmetic"))
        {
            (!ZA_STRCMP(w, "small") ? q.showSmall : q.showCosmetic) = arg(3) != 0;
        }
        else
        {
            f = arg(3);
        }
        q.ordered = false;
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
    else if (!ZA_STRCMP(a, "shot") && Cmd_Argc() > 4 && q.shotN < 32)
    {
        for (int i = 0; i < 3; i++)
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
            "vr_rigstudio_qol scan [class] | scandump [class] | scankind | gocheck | usegrip | hold <class> <pose> [phase] | autofix | fixbig [apply] | apply | discard | summary | measure | problems 0|1 | afterscan|afterfix <a,b,c> | filter kind|class|issue|group|small|cosmetic <n> | ghost [0 shipped|1 before the edit|2 previous key|3 another kind] | ab | grid 0|1 | "
            "ortho 0|1 | isolate 0|1 | step kind|class|key <-1|1> | class <n> | nudge x y z | snapshot save|restore <name>\n");
    }
}

} // namespace

namespace qvr::rigstudio::detail
{

float farPartAt(int part)
{
    return part == agpose::GripPos    ? vr_rigqol_far_grip.value
           : part == agpose::GripTurn ? vr_rigqol_far_turn.value
           : part == agpose::RPos || part == agpose::LPos
               ? vr_rigqol_far_place.value
               : 0.f;
}

// The VR Pose Studio's Snapshots page wrote the file: read it again when the window shows it.
void snapshotsChanged()
{
    q.setsRead = false;
}

bool weaponsForClass(int kind, int klass, int& code, int& code2)
{
    return weaponsFor(kind, klass, code, code2);
}

void qolStandIns(const StandIn* list, int n, bool hold)
{
    n         = list ? za::clamp(n, 0, standInMost) : 0;
    bool same = n == q.listN;
    for (int i = 0; i < n && same; i++)
    {
        same = list[i].kind == q.list[i].kind && list[i].klass == q.list[i].klass;
    }
    for (int i = 0; i < n; i++)
    {
        q.list[i] = list[i];
    }
    q.listDirty = q.listDirty || !same;
    q.listN     = n;
    q.listHold  = hold && n > 0;
}

void qolStandInHold(int pose, int phase)
{
    if (pose != q.holdPose || phase != q.holdPhase)
    {
        q.holdPose  = pose;
        q.holdPhase = phase;
        q.holdSince = host_framecount;
    }
}

const posestudio::Note* qolStandInNote(int i)
{
    if (!q.gridList || q.listDirty || i < 0 || i >= q.gridCount || i >= q.listN)
    {
        return nullptr;
    }
    const GridEnt& g     = q.g[i];
    const bool     fresh = g.ent > 0 && g.noteFrame >= 0 && host_framecount - g.noteFrame <= 5;
    return fresh && g.kind == q.list[i].kind && g.klass == q.list[i].klass ? &g.note : nullptr;
}

bool qolStandInSpawned(int i)
{
    return q.gridList && !q.listDirty && i >= 0 && i < q.gridCount && q.g[i].ent > 0;
}

bool qolBusy()
{
    return q.scanning || q.fix.i >= 0 || q.fix.ready || q.go.i >= 0;
}

float qolStandInGap()
{
    return gridGap;
}

int qolStandInCount()
{
    int strays = 0;
    return countStandIns(&strays);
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
    if (copyKeys())
    {
        return true; // (rigcopy: Ctrl+C / Ctrl+V on the pose on screen)
    }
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
            // (rigcopy: the Copy Pose row seen whole, from afar: each label kept to its humanoid's place in the row)
            glm::vec2 next;
            const bool room = q.gridList &&
                              project(g.note.space.origin + glm::vec3{0.f, 0.f, 40.f} +
                                          glm::vec3{za::sin(st.stageYaw * deg), -za::cos(st.stageYaw * deg), 0.f} * gridGap,
                                      next);
            if (room)
            {
                dl->PushClipRect(ImVec2{s.x - 34.f, s.y - 1.f},
                                 ImVec2{s.x - 30.f + za::max(za::abs(next.x - s.x) - 8.f, 40.f), s.y + 30.f},
                                 true);
                // (a dark backing: the row stands before the map's walls and signs)
                dl->AddRectFilled(ImVec2{s.x - 34.f, s.y - 1.f},
                                  ImVec2{s.x + 2000.f, s.y + (r.flags ? 29.f : 15.f)},
                                  col(glm::vec4{0.f, 0.f, 0.f, 0.6f}));
            }
            // (the row's labels short: what differs along the row; the humanoid when every class is the same, the
            // class when it is one humanoid's row)
            bool oneKind = true, oneClass = true;
            for (int j = 1; q.gridList && j < q.listN; j++)
            {
                oneKind  = oneKind && q.list[j].kind == q.list[0].kind;
                oneClass = oneClass && q.list[j].klass == q.list[0].klass;
            }
            const char* const from = i == 0 && q.listHold ? "from: " : "";
            dl->AddText(ImVec2{s.x - 30.f, s.y},
                        col(glm::vec4{1.f, 1.f, 1.f, 0.9f}),
                        !q.gridList ? toolgun::armed::kindName(g.tkind)
                        : oneClass  ? va("%s%s", from, toolgun::armed::kindName(g.tkind))
                        : oneKind
                            ? va("%s%s", from, agpose::classTitle(q.list[i].klass))
                            : va("%s%s, %s", from, toolgun::armed::kindName(g.tkind), agpose::classTitle(q.list[i].klass)));
            if (r.flags)
            {
                dl->AddText(ImVec2{s.x - 30.f, s.y + 14.f}, col(glm::vec4{1.f, 0.5f, 0.3f, 1.f}), text);
            }
            if (room)
            {
                dl->PopClipRect();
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
    copyMenuItem(); // (rigcopy)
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
    copyWindow(); // (rigcopy)
}

// rigauto1's contact sheets: each queued shot's grid held (its class, pose, phase), settled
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
    Con_Printf("rigqol shot %d ent %d kind %d: class %d pose %d phase %d\n",
               q.shotI,
               q.shotEnt,
               subj ? st.subjKind : g.kind,
               s[0],
               s[1],
               s[2]);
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
    gridTestTick(); // (its last step: the studio closed)
    if (!st.open)
    {
        return;
    }
    goCheckTick();
    gripCheckTick();
    shotTick();
    solveTestTick();
    if (q.pendFar && q.jumpPose < 0 && subjectHoldsKey() && noteFresh())
    {
        agpose::Key k         = agpose::value(curCode());
        k.v[agpose::GripPos]  = glm::vec3{25.87f, -1.55f, -4.f};
        k.v[agpose::GripTurn] = glm::vec3{-20.4f, 65.f, -30.8f};
        agpose::setPreview(curCode(), k);
        q.pendFar   = false;
        q.holdSince = host_framecount;
    }
    if (q.pendGrip > 0)
    {
        // (rigsolve: the row's Use grip N, once Go has the subject on the row's key)
        if (host_framecount > q.pendGripUntil)
        {
            q.pendGrip = 0;
        }
        else if (q.jumpPose < 0 && subjectHoldsKey() && noteFresh() && gripSpots().count >= q.pendGrip)
        {
            gripPick(q.pendGrip, false);
            q.pendGrip  = 0;
            q.holdSince = host_framecount;
        }
    }
    copyFrame(); // (rigcopy: the Copy Pose window's copy under way)
    // (the grid's hold follows the window's key while not scanning; the Copy Pose window's stand-ins held in its own)
    if (!q.scanning && !(q.listN > 0 && q.listHold))
    {
        const int pose  = st.tool == Tool::PoseKeys ? st.pdPose : -1;
        const int phase = st.tool == Tool::PoseKeys ? keyPhase() : 0;
        if (pose != q.holdPose || phase != q.holdPhase)
        {
            // (rigsolve: the shield's rise and fall given their time on the subject too, as a scan gives them)
            q.settleUntil = host_framecount +
                            (pose == agpose::Dazzle || q.holdPose == agpose::Dazzle ? dazzleSettleFrames : 0);
            q.holdPose    = pose;
            q.holdPhase   = phase;
            q.holdSince   = host_framecount;
        }
    }
    jumpTick();
    ghostTick();
    fixTick();
    arrivals();
    scanTick();
    measureTick();
    liveProblems();
    applyWorld();
    testTick();
    classTestTick();
}

void qolServerFrame()
{
    const bool list = q.listN > 0 && !q.scanning; // (rigcopy: the Copy Pose window's stand-ins; a scan's grid first)
    if (!q.grid && !list)
    {
        if (q.gridCount > 0)
        {
            removeGrid();
        }
        return;
    }
    if (list)
    {
        if (q.listDirty || !q.gridList)
        {
            spawnList();
        }
    }
    else if (const int want = gridWant(); want != q.gridClass || subjectTk() != q.gridFor || q.gridList)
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
        // (rigposes: its own aim target, as far from it as the subject's is from the subject: the same pose judged,
        // not one turned towards the subject's target from the side)
        progs::setFieldVec(e, f.vr_rs_aim, st.aim.at + q.g[i].offset);
        progs::setFieldFloat(e, f.vr_rs_aimon, st.aim.on ? 1.f : 0.f);
        if (f.vr_ag_dazzle_hold >= 0)
        {
            // (rigposes: a scan's too: its Dazzle Shield rows were the stance's measure under the shield's name)
            progs::setFieldFloat(e, f.vr_ag_dazzle_hold, q.holdPose == agpose::Dazzle ? 1.f : 0.f);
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
    scanStop();
    q.go.i        = -1;
    q.compareOpen = false;
    if (q.fix.i >= 0 && q.fix.preview)
    {
        Cvar_SetQuick(&vr_agrunt_poses, q.fix.before.cStr()); // (a preview under way: its keys put back)
    }
    q.fix  = Fixer{};
    q.grid = false;
    copyClose(); // (rigcopy: a preview put back, its stand-ins' list dropped)
    q.listN = 0;
    removeGrid();
    q.ortho           = false;
    q.isolate         = false;
    q.pendGrip        = 0;
    q.pendFar         = false;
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
    // (rigposes: a map change or a loaded save ends a scan and takes the Compare grid off: never spawned again in
    // the next map by a flag left on)
    scanStop();
    q.grid = false;
    q.go.i = -1;
    copyClose(); // (rigcopy)
    q.listN    = 0;
    q.gridList = false;
    q.pendGrip = 0;
    q.pendFar  = false;
}

void qolBeforeSave()
{
    // (rigposes: the grid's humanoids never in a save: gone before it is written, spawned again next frame while the
    // grid is on; a scan begins its class again)
    if (q.gridCount > 0)
    {
        removeGrid();
        if (q.scanning)
        {
            q.scanPoseI = -1;
            q.scanWait  = 0;
        }
    }
}

int qolSweep()
{
    return sweepStrays();
}

void qolAfterLoad()
{
    q.sweepDue = true;
}

void qolSweepTick()
{
    if (q.gt.phase == 14 && !st.open)
    {
        gridTestTick(); // (its last step: the studio closed, whose own frames have stopped)
    }
    if (q.sweepDue && sv.active)
    {
        q.sweepDue = false;
        (void)sweepStrays();
    }
}

void qolInit()
{
    Cmd_AddCommand("vr_rigstudio_test_grid", gridTest_f);
    copyInit(); // (rigcopy)
    Cmd_AddCommand("vr_rigstudio_qol", qol_f);
    Cmd_AddCommand("vr_rigstudio_test_qol", rigstudioQolTest_f);
    Cmd_AddCommand("vr_rigstudio_test_autofix", rigstudioAutofixTest_f);
    Cmd_AddCommand("vr_rigstudio_test_solve", solveTest_f);
    Cmd_AddCommand("vr_rigstudio_test_causes", causesTest_f);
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
    r.why = reachWhyOf(n, worst[0]); // (rigsolve3: the reach by its cause, as the flat window's row)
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

namespace qvr::rigstudio
{

bool trialGrip(int ent, int slot, int nth, glm::vec3& pos, glm::vec3& turn)
{
    int code = -1;
    if (st.open && ent > 0 && ent == st.subject && st.tool == Tool::PoseKeys && st.pdKind == st.subjKind &&
        st.pdClass == st.subjClass)
    {
        code = curCode();
    }
    for (int i = 0; i < q.gridCount && code < 0 && st.open; i++)
    {
        const GridEnt& g = q.g[i];
        code             = g.ent == ent && ent > 0 && g.kind >= 0 && g.klass >= 0 && q.holdPose >= 0
                               ? agpose::code(g.kind, g.klass, q.holdPose, q.holdPhase)
                               : code;
    }
    if (code < 0)
    {
        return false;
    }
    if (nth >= 2)
    {
        (void)agoffgrip::keyGrip(code, slot, nth, pos, turn);
        return true;
    }
    agpose::Key k;
    if (!agpose::engineKey(code, k))
    {
        return false;
    }
    pos  = k.v[agpose::GripPos];
    turn = k.v[agpose::GripTurn];
    return true;
}

} // namespace qvr::rigstudio
