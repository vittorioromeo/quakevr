// The VR Pose Studio's pages after Snapshots (posepar2; vr_posepages.hpp, docs/vr-port/POSE_PARITY.md): the flat Rig
// Studio's Subject menu, its aim target with Align to Target and the Dazzle Shield's Live, a strike's key times and
// in-between keys, and the posing helpers' Problems and Undo History, as panel buttons.

#include "q_types.h"
#include "vr_posepages.hpp"
#include "vr_agarmor.hpp"
#include "vr_agpose.hpp"
#include "vr_box3d.hpp"
#include "vr_hand.hpp"
#include "vr_hands.hpp"
#include "vr_lines.hpp"
#include "vr_progs.hpp"
#include "vr_rigstudio.hpp"
#include "vr_testkit.hpp"
#include "vr_toolgun.hpp"

#include "cvars/vr_cvars_agrunt.hpp"
#include "q_defs.h"
#include "strl_fn.h"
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
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"

#include <glm/geometric.hpp>

using namespace qvr;

namespace qvr::posestudio::pages
{
namespace
{

namespace D = detail;
namespace A = toolgun::armed;

constexpr const char* names[NumPages] =
    {"Subject",
     "Aim",
     "Strike",
     "Helpers",
     "Compare",
     "Problems",
     "Motion",
     "Timeline",
     "Sequence",
     "Bones",
     "Bone",
     "Display",
     "Weights",
     "Pages"};
constexpr const char* hints[NumPages] =
    {"Subject: pick its kind, weapons, bayonet and armour (each pick makes it again where it stands, as the flat studio)",
     "Aim: where the subject aims (put it at your off hand, or follow it); Align to Target turns the Aim key onto it",
     "Strike: the strike's keys in their act's order: step them, move a key's place, add and remove in-between keys",
     "Helpers: the key's problems as it stands; the undo steps (Back to Here: undone to before that step)",
     "Compare: every other kind beside the subject in this key; a Ghost of another key (A/B swaps); IK ghosts; onion skin",
     "Problems: scan every kind's keys (or this class's); Go shows a row's key; Auto-Fix nudges this key into reach",
     "Motion: the subject on its authored rig: step a joint, pose it, sweep it, edit its limits (Save writes the rig)",
     "Timeline: the rest pose, the model's animations or the new sequences; play, step, key; grip the bar over it to scrub",
     "Sequence: make a sequence (bones keyed over time), its length, FPS, Loop / Arms / Hold, base frame, events",
     "Bones (Outliner): touch a bone, or point at one and pull the trigger; grip a bone to turn it with your hand",
     "Bone (Properties): its pose (Turn, Offset) and rest values with - and +, Key (I), Clear, Copy / Paste / Mirror Pose",
     "Display (Tools): the mesh, colours, bones, joints, names, proxies, IK; Auto Key; named poses (Save, Apply, Sel)",
     "Weights: select a bone's vertices, assign, normalize, set; the trigger paints round your hand (a derived rig's)",
     "Pages:touch a page to open it (Back: the page you came from)"};

// --- Subject (the flat Rig Studio's Subject menu) -------------------------------------------------------------------

constexpr const char* bayonetNames[3] = {"As Spawned", "On", "Off"};
constexpr const char* armourNames[4]  = {"None", "Green", "Yellow", "Red"};
constexpr const char* pieceNames[agarmor::NumPieces] =
    {"Cuirass", "Helmet", "Pauldron L", "Pauldron R", "Bracer L", "Bracer R", "Thigh L", "Thigh R", "Shin L", "Shin R"};

struct Choice
{
    int  from{0};       // the entity it was read from (0: none yet)
    bool edited{false}; // kind or weapons changed since (Respawn makes them)
    int  kind{-1};      // toolgun::armed's
    int  weapon{-1}, weapon2{0};
    int  bayonet{0}; // 0 as spawned, 1 on (where one fits), 2 off: kept on the subject each frame
    int  armour{0}, pieces{agarmor::allPieces};
    int  piece{0}; // the piece < Piece > picks
    int  respawns{0};
};
Choice choice; // seat-shared: the Subject page's

// --- Aim (Tools > Aim Target, Align to Target, the Dazzle Shield's Live and Subject Aims) ---------------------------

constexpr float       aimAhead    = 200.f; // units: the default target ahead of the subject (the Rig Studio's aimAhead)
constexpr float       aimHeight   = 12.f;  // ... above its origin (its chest: the guns' height)
constexpr float       aimSteps[3] = {1.f, 5.f, 25.f};
constexpr float       dazzlePeriod   = 3.f; // s: the Dazzle Shield's Live rise and fall (the Rig Studio's)
constexpr const char* followNames[3] = {"Follow: Nothing", "Follow: Off Hand", "Follow: Head"};

struct AimState
{
    bool      on{true};   // the subject aims at it (off: as the game holds it; on by default, as the flat studio's)
    bool      show{true}; // drawn
    bool      placed{false};
    int       follow{0}; // 0 it stays, 1 it follows the off hand, 2 the head
    glm::vec3 at{0.f};   // world
    int       step{1};
    bool      alsoMove{false};
    bool      dazzleLive{false};
    bool      aligning{false};
    int       aimedEnt{0}, dazzleEnt{0}; // the entities whose fields were set (put back when no longer)
    int       placedFor{0};              // the subject the target was put ahead of (another: put ahead of it)
};
AimState aim; // seat-shared: the Aim page's

// --- Strike (the Pose Studio Data window's strike keys) --------------------------------------------------------------

constexpr float       placeStepsPct[3] = {0.01f, 0.05f, 0.25f}; // a key's place step (a quarter of a phase: 0.25)
constexpr const char* segNames[4]      = {"wind-up", "strike", "hold", "recovery"};

struct StrikeState
{
    int step{1};
};
StrikeState strike; // seat-shared

// --- Helpers (Problems, Undo History) ----------------------------------------------------------------------------------

struct HelperState
{
    char     text[256]{};
    unsigned flags{0};
    int      first{0}; // the Undo History's first row (0: the newest)
};
HelperState helper; // seat-shared

[[nodiscard]] int bitCount(unsigned v)
{
    int c = 0;
    for (; v; v &= v - 1)
    {
        c++;
    }
    return c;
}

// --- the subject ---------------------------------------------------------------------------------------------------

[[nodiscard]] edict_t* subjectEdict(int ent)
{
    if (!sv.active || ent <= svs.maxclients || ent >= qcvm->num_edicts)
    {
        return nullptr;
    }
    edict_t* e = EDICT_NUM(ent);
    return e->free ? nullptr : e;
}

// The weapons kind `kind` holds in its right hand (Fists first) or, beside `right`, its left (None first).
int weaponList(int kind, int hand, int right, int* out, int most)
{
    int n    = 0;
    out[n++] = hand == 0 ? -1 : 0;
    for (int i = 0; i < A::weaponCount() && n < most; i++)
    {
        const int c = A::weaponCode(i);
        if (A::fits(kind, c) && (hand == 0 || A::pairs(kind, right, c)))
        {
            out[n++] = c;
        }
    }
    return n;
}

[[nodiscard]] const char* weaponName(int code)
{
    return code == -1 ? "Fists" : code == 0 ? "None" : A::codeName(code);
}

// The choice read from the subject (its kind, weapons, armour).
void seedChoice(int ent)
{
    A::refresh();
    const progs::ServerVm vm;
    edict_t*              e = subjectEdict(ent);
    if (!e)
    {
        return;
    }
    choice = Choice{ent, false, -1, -1, 0, choice.bayonet, 0, agarmor::allPieces, choice.piece, choice.respawns};
    const char* model = PR_GetString(e->v.model);
    for (int k = 0; k < A::kindCount(); k++)
    {
        choice.kind = !ZA_STRCMP(model, A::kindModel(k)) ? k : choice.kind; // (its model: QC renames the class)
    }
    // (its weapons: the right's code as QC kept it; the left's found by its model among the codes that pair with it)
    const progs::FieldOffsets& f = progs::fields();
    choice.weapon                = static_cast<int>(progs::fieldFloatOr(e, f.vr_ag_code, e->v.weapon));
    choice.weapon                = choice.weapon == 0 ? -1 : choice.weapon;
    choice.weapon2               = 0;
    const int prop2              = f.vr_ag_prop2 >= 0 ? progs::fieldInt(e, f.vr_ag_prop2) : 0;
    if (prop2 && choice.kind >= 0)
    {
        const char* m2 = PR_GetString(PROG_TO_EDICT(prop2)->v.model);
        for (int i = 0; i < A::weaponCount() && choice.weapon2 == 0; i++)
        {
            const int c = A::weaponCode(i);
            if (A::fits(choice.kind, c) && A::pairs(choice.kind, choice.weapon, c) && !ZA_STRCMP(m2, A::weaponModel(c)))
            {
                choice.weapon2 = c;
            }
        }
    }
    choice.armour    = za::clamp(static_cast<int>(progs::fieldFloatOr(e, progs::fields().vr_ar_type, 0.f)), 0, 3);
    const int pieces = agarmor::entityPieces(ent) & agarmor::allPieces;
    choice.pieces    = choice.armour > 0 ? pieces : agarmor::allPieces;
    Con_Printf("posestudio: subject %d: %s (%s, %s; kinds %d), weapons %d %d\n",
               ent,
               choice.kind >= 0 ? A::kindName(choice.kind) : "no armed kind",
               PR_GetString(e->v.classname),
               model,
               A::kindCount(),
               choice.weapon,
               choice.weapon2);
}

void respawn();

void stepKind(int by)
{
    A::refresh();
    const int n = A::kindCount();
    if (n <= 0)
    {
        return;
    }
    choice.kind   = ((za::max(choice.kind, 0) + by) % n + n) % n;
    choice.edited = true;
    int list[64];
    if (!A::fits(choice.kind, choice.weapon) && choice.weapon != -1)
    {
        const int c   = weaponList(choice.kind, 0, 0, list, 64);
        choice.weapon = c > 1 ? list[1] : -1;
    }
    if (choice.weapon2 != 0 && !A::pairs(choice.kind, choice.weapon, choice.weapon2))
    {
        choice.weapon2 = 0;
    }
    respawn(); // (made at once, as the flat studio's Subject menu)
}

void stepWeapon(int hand, int by)
{
    if (choice.kind < 0)
    {
        return;
    }
    int       list[64];
    const int n    = weaponList(choice.kind, hand, choice.weapon, list, 64);
    int&      code = hand == 0 ? choice.weapon : choice.weapon2;
    int       i    = 0;
    for (int k = 0; k < n; k++)
    {
        i = list[k] == code ? k : i;
    }
    code          = list[((i + by) % n + n) % n];
    choice.edited = true;
    if (hand == 0 && choice.weapon2 != 0 && !A::pairs(choice.kind, choice.weapon, choice.weapon2))
    {
        choice.weapon2 = 0;
    }
    respawn(); // (made at once, as the flat studio's Subject menu)
}

// The armour on the subject now (live, as the Rig Studio's Armour menu).
void applyArmour()
{
    const Note* n = D::subject();
    if (!n || !sv.active)
    {
        return;
    }
    const progs::ServerVm vm;
    (void)agarmor::give(n->ent, choice.armour, choice.armour > 0 ? choice.pieces : 0);
}

// The subject made again where it stands, as the page's choice (the old one gone with what it owns).
void respawn()
{
    const Note* n = D::subject();
    if (!n || !sv.active || choice.kind < 0)
    {
        D::say("Respawn: walk up to an armed humanoid first");
        return;
    }
    const progs::ServerVm vm;
    edict_t*              e  = subjectEdict(n->ent);
    const func_t          fn = progs::findFunction("VR_RigStudio_Remove");
    if (!e || !fn || !progs::playerEdict())
    {
        D::say("Respawn: not here");
        return;
    }
    const glm::vec3 at{e->v.origin[0], e->v.origin[1], e->v.origin[2]};
    const glm::vec3 angles{0.f, e->v.angles[1], 0.f};
    pr_global_struct->time = qcvm->time;
    pr_global_struct->self = EDICT_TO_PROG(progs::playerEdict());
    G_INT(OFS_PARM0)       = EDICT_TO_PROG(e);
    PR_ExecuteProgram(fn); // (it and everything it owns: its weapons, their records, a worn tank)
    edict_t* made = box3d::spawnClass(A::kindSpawn(choice.kind),
                                      at,
                                      angles,
                                      nullptr,
                                      "weapon",
                                      static_cast<float>(choice.weapon),
                                      false,
                                      0.f,
                                      "weapon2",
                                      static_cast<float>(choice.weapon2));
    if (!made)
    {
        D::say(va("%s could not be spawned here", A::kindSpawn(choice.kind)));
        return;
    }
    const int num = NUM_FOR_EDICT(made);
    (void)agarmor::give(num, choice.armour, choice.armour > 0 ? choice.pieces : 0);
    choice.from   = num;
    choice.edited = false;
    choice.respawns++;
    aim.placedFor = aim.placed ? num : aim.placedFor; // (the target stays where it was put)
    Con_Printf("posestudio: respawned %s (%s, %s) as entity %d\n",
               A::kindSpawn(choice.kind),
               weaponName(choice.weapon),
               weaponName(choice.weapon2),
               num);
    D::say(va("respawned: %s, %s", A::kindName(choice.kind), weaponName(choice.weapon)));
}

const char* subjectLabel(int slot)
{
    switch (slot)
    {
        case 0:
            return "< Kind";
        case 1:
            return choice.kind >= 0 ? A::kindName(choice.kind) : "(walk up)";
        case 2:
            return "Kind >";
        case 3:
            return "< Right";
        case 4:
            return va("Right: %s", weaponName(choice.weapon));
        case 5:
            return "Right >";
        case 6:
            return "< Left";
        case 7:
            return va("Left: %s", weaponName(choice.weapon2));
        case 8:
            return "Left >";
        case 9:
            return va("Bayonet: %s", bayonetNames[choice.bayonet]);
        case 10:
            return va("Armour: %s", armourNames[choice.armour]);
        case 11:
            return choice.edited ? "Respawn *" : "Respawn";
        case 12:
            return "< Piece";
        case 13:
            return va("%s: %s", pieceNames[choice.piece], (choice.pieces >> choice.piece) & 1 ? "On" : "Off");
        case 14:
            return "Piece >";
        case 15:
            return "All Pieces";
        case 16:
            return "No Pieces";
        case 17:
            return "From Subject";
        default:
            return "";
    }
}

void subjectPress(int slot)
{
    switch (slot)
    {
        case 0:
        case 2:
            stepKind(slot == 0 ? -1 : 1);
            break;
        case 1:
            D::say(choice.kind >= 0 ? va("%s (%s)", A::kindName(choice.kind), A::kindSpawn(choice.kind)) : "walk up");
            break;
        case 3:
        case 5:
            stepWeapon(0, slot == 3 ? -1 : 1);
            break;
        case 6:
        case 8:
            stepWeapon(1, slot == 6 ? -1 : 1);
            break;
        case 9:
            choice.bayonet = (choice.bayonet + 1) % 3;
            D::say(va("bayonet: %s (kept on its one gun where one fits)", bayonetNames[choice.bayonet]));
            break;
        case 10:
            choice.armour = (choice.armour + 1) % 4;
            applyArmour();
            break;
        case 11:
            respawn();
            break;
        case 12:
        case 14:
            choice.piece = ((choice.piece + (slot == 12 ? -1 : 1)) % agarmor::NumPieces + agarmor::NumPieces) %
                           agarmor::NumPieces;
            break;
        case 13:
            choice.pieces ^= 1 << choice.piece;
            applyArmour();
            break;
        case 15:
        case 16:
            choice.pieces = slot == 15 ? agarmor::allPieces : 0;
            applyArmour();
            break;
        case 17:
            if (const Note* n = D::subject())
            {
                seedChoice(n->ent);
                D::say("the choice read from the subject");
            }
            break;
        default:
            break;
    }
}

// --- Aim -----------------------------------------------------------------------------------------------------------

void resetAim()
{
    const Note* n = D::subject();
    if (!n)
    {
        return;
    }
    const float yaw = n->space.yawDeg * (3.14159265f / 180.f);
    aim.at = n->space.origin + glm::vec3{za::cos(yaw), za::sin(yaw), 0.f} * aimAhead + glm::vec3{0.f, 0.f, aimHeight};
    aim.placed    = true;
    aim.follow    = 0;
    aim.placedFor = n->ent;
}

[[nodiscard]] int alignCode()
{
    const Note* n     = D::subject();
    const int   klass = D::subjectClass();
    return n && klass >= 0 && agpose::isGunClass(klass) ? agpose::code(n->kind, klass, agpose::Aim, 0) : -1;
}

void alignStart()
{
    if (!aim.on)
    {
        D::say("Align: turn Aim on first (the subject aims at the target)");
        return;
    }
    const int code = alignCode();
    if (code < 0)
    {
        D::say("Align: the subject holds no gun");
        return;
    }
    if (D::pose() != agpose::Aim)
    {
        D::setPose(agpose::Aim);
        D::say("Align: the Aim pose shown; press Align to Target again once it stands");
        return;
    }
    D::pushUndo(); // (one undo step: the key as it was)
    if (!rigstudio::vrAlignStart(code, aim.alsoMove))
    {
        D::dropUnchangedUndo();
        D::say(rigstudio::vrAlignStatus());
        return;
    }
    aim.aligning = true;
    D::say("aligning the Aim key to the target...");
}

[[nodiscard]] const char* aimError(int hand)
{
    float yaw = 0.f, pitch = 0.f;
    if (!aim.on || !rigstudio::vrAimError(hand, yaw, pitch))
    {
        return hand == 0 ? "Right: -" : "Left: -";
    }
    return va("%s %+.1f %+.1f", hand == 0 ? "Right" : "Left", static_cast<double>(yaw), static_cast<double>(pitch));
}

const char* aimLabel(int slot)
{
    if (slot >= 12 && slot < 21)
    {
        const int axis = (slot - 12) / 3, col = (slot - 12) % 3;
        return col == 1 ? va("%c %.1f", 'X' + axis, static_cast<double>(aim.at[axis]))
                        : va("%c %g", col == 0 ? '-' : '+', static_cast<double>(aimSteps[aim.step]));
    }
    switch (slot)
    {
        case 0:
            return aim.on ? "Aim: On" : "Aim: Off";
        case 1:
            return aim.show ? "Show: On" : "Show: Off";
        case 2:
            return "Aim Pose";
        case 3:
            return "Put at Off Hand";
        case 4:
            return followNames[aim.follow];
        case 5:
            return "Reset (ahead)";
        case 6:
            return rigstudio::vrAlignBusy() ? "Aligning..." : "Align to Target";
        case 7:
            return aim.alsoMove ? "Also Move: On" : "Also Move: Off";
        case 8:
            return aim.dazzleLive ? "Dazzle Live: On" : "Dazzle Live: Off";
        case 9:
            return aimError(0);
        case 10:
            return aimError(1);
        case 11:
            return va("Step: %g", static_cast<double>(aimSteps[aim.step]));
        default:
            return "";
    }
}

void aimPress(int slot)
{
    if (slot >= 12 && slot < 21)
    {
        const int axis = (slot - 12) / 3, col = (slot - 12) % 3;
        if (col == 1)
        {
            aim.step = (aim.step + 1) % 3;
            return;
        }
        aim.at[axis] += (col == 0 ? -1.f : 1.f) * aimSteps[aim.step];
        aim.follow = 0;
        aim.placed = true;
        return;
    }
    const hands::State& s = hands::current();
    switch (slot)
    {
        case 0:
            aim.on = !aim.on;
            if (aim.on && !aim.placed)
            {
                resetAim();
            }
            D::say(aim.on ? "the subject aims at the target (in the Aim pose and every aimed one)"
                          : "aim: as the game holds it");
            break;
        case 1:
            aim.show = !aim.show;
            break;
        case 2:
            D::setPose(agpose::Aim);
            break;
        case 3:
            if (s.valid)
            {
                aim.at     = s.unresolvedPos[HAND_OFF];
                aim.placed = true;
                aim.follow = 0;
            }
            break;
        case 4:
            aim.follow = (aim.follow + 1) % 3;
            aim.placed = true;
            break;
        case 5:
            resetAim();
            break;
        case 6:
            if (!rigstudio::vrAlignBusy())
            {
                alignStart();
            }
            break;
        case 7:
            aim.alsoMove = !aim.alsoMove;
            break;
        case 8:
            aim.dazzleLive = !aim.dazzleLive;
            if (aim.dazzleLive && D::pose() != agpose::Dazzle)
            {
                D::setPose(agpose::Dazzle);
            }
            D::say(aim.dazzleLive ? "the Dazzle Shield rising and falling (3 s)" : "the Dazzle Shield as the pose holds it");
            break;
        case 9:
        case 10:
            D::say("the barrel off the target: yaw (+ left), pitch (+ up), degrees");
            break;
        case 11:
            aim.step = (aim.step + 1) % 3;
            break;
        default:
            break;
    }
}

// --- Strike --------------------------------------------------------------------------------------------------------

// The act's phases' lengths the page reads places by (1 s each: places, not seconds, are what a key keeps).
[[nodiscard]] agpose::ActTimes nominalTimes()
{
    agpose::ActTimes a;
    for (float& t : a.t)
    {
        t = 1.f;
    }
    return a;
}

struct KeyList
{
    agpose::ActKey keys[agpose::maxStrikeKeys];
    int            n{0};
    int            at{-1}; // the shown key's
};

[[nodiscard]] bool strikeKeys(KeyList& out)
{
    const Note* n     = D::subject();
    const int   klass = D::subjectClass();
    if (!n || klass < 0 || !agpose::isStrike(D::pose()))
    {
        return false;
    }
    out.n  = agpose::actKeys(n->kind, klass, D::pose(), nominalTimes(), out.keys);
    out.at = -1;
    for (int i = 0; i < out.n; i++)
    {
        out.at = out.keys[i].phase == D::phase() ? i : out.at;
    }
    return out.n > 0;
}

[[nodiscard]] int shownCode()
{
    const Note* n     = D::subject();
    const int   klass = D::subjectClass();
    return n && klass >= 0 ? agpose::code(n->kind, klass, D::pose(), D::phase()) : -1;
}

void stepStrike(int by)
{
    const Note* n     = D::subject();
    const int   klass = D::subjectClass();
    if (!n || klass < 0)
    {
        return;
    }
    int       all[agpose::NumPoses], strikes[agpose::NumPoses];
    const int count = agpose::posesOf(klass, all, agpose::NumPoses);
    int       ns = 0, at = -1;
    for (int i = 0; i < count; i++)
    {
        if (agpose::isStrike(all[i]))
        {
            at            = all[i] == D::pose() ? ns : at;
            strikes[ns++] = all[i];
        }
    }
    if (ns == 0)
    {
        D::say("this weapon class has no strike");
        return;
    }
    D::setPose(strikes[((at < 0 ? (by > 0 ? -1 : 0) : at) + by + ns) % ns]);
    D::say(va("strike: %s", agpose::poseTitle(n->kind, klass, D::pose())));
}

void stepStrikeKey(int by)
{
    KeyList k;
    if (!strikeKeys(k))
    {
        D::say("pick a strike first (< Strike >)");
        return;
    }
    const int i = ((k.at < 0 ? 0 : k.at + by) % k.n + k.n) % k.n;
    D::setPhase(k.keys[i].phase);
}

void moveKey(float by)
{
    const int code = shownCode();
    KeyList   k;
    if (code < 0 || !strikeKeys(k))
    {
        return;
    }
    D::pushUndo();
    (void)agpose::setKeyPlace(code, agpose::keyPlace(code) + by);
    D::dropUnchangedUndo();
}

void addKeyAfter()
{
    const Note* n     = D::subject();
    const int   klass = D::subjectClass();
    KeyList     k;
    if (!n || !strikeKeys(k) || k.at < 0)
    {
        return;
    }
    const float a     = k.keys[k.at].place;
    const float b     = k.at + 1 < k.n ? k.keys[k.at + 1].place : 4.f; // (the act's end)
    const float place = (a + b) * 0.5f;
    D::pushUndo();
    const agpose::ActTimes t     = nominalTimes();
    const int              phase = agpose::addKey(n->kind, klass, D::pose(), t, agpose::placeTime(t, place));
    if (phase < 0)
    {
        D::dropUnchangedUndo();
        D::say("Add Key: no room (seven in-betweens at most, or a key there)");
        return;
    }
    D::setPhase(phase);
    D::say(va("an in-between key added at %s %.0f%%",
              segNames[za::clamp(static_cast<int>(place), 0, 3)],
              static_cast<double>((place - static_cast<float>(static_cast<int>(place))) * 100.f)));
}

void removeShownKey()
{
    KeyList k;
    if (!strikeKeys(k) || D::phase() < agpose::numPhases)
    {
        D::say("Remove Key: pick an in-between key (the named ones stay)");
        return;
    }
    const int prev = k.at > 0 ? k.keys[k.at - 1].phase : 0;
    D::pushUndo();
    if (agpose::removeKey(shownCode()))
    {
        D::setPhase(prev);
    }
    D::dropUnchangedUndo();
}

const char* strikeLabel(int slot)
{
    const Note* n     = D::subject();
    const int   klass = D::subjectClass();
    KeyList     k;
    const bool  have = strikeKeys(k);
    switch (slot)
    {
        case 0:
            return "< Strike";
        case 1:
            return n && klass >= 0 && agpose::isStrike(D::pose()) ? agpose::poseTitle(n->kind, klass, D::pose()) : "(a strike)";
        case 2:
            return "Strike >";
        case 3:
            return "< Key";
        case 4:
            return have && k.at >= 0 ? va("%s (%d/%d)", agpose::phaseName(D::pose(), D::phase()), k.at + 1, k.n) : "Key";
        case 5:
            return "Key >";
        case 6:
        case 8:
            return va("%c %g%%", slot == 6 ? '-' : '+', static_cast<double>(placeStepsPct[strike.step] * 100.f));
        case 7:
        {
            if (!have)
            {
                return "Place";
            }
            const float place = agpose::keyPlace(shownCode());
            const int   seg   = za::clamp(static_cast<int>(place), 0, 3);
            return va("%s %.0f%%", segNames[seg], static_cast<double>((place - static_cast<float>(seg)) * 100.f));
        }
        case 9:
            return "Default Time";
        case 10:
            return "Add Key After";
        case 11:
            return "Remove Key";
        case 12:
            return "|< First Key";
        case 13:
            return D::letGoNow() ? "Let Go (held: pick a pose)" : "Let Go";
        case 14:
            return "Last Key >|";
        default:
            return "";
    }
}

bool strikeLive(int slot)
{
    KeyList    k;
    const bool have = strikeKeys(k);
    switch (slot)
    {
        case 0:
        case 1:
        case 2:
            return D::subject() != nullptr;
        case 9:
            return have && D::phase() < agpose::numPhases && agpose::value(shownCode()).v[agpose::Time].y != 0.f;
        case 11:
            return have && D::phase() >= agpose::numPhases;
        case 13:
            return D::subject() != nullptr && agpose::isStrike(D::pose()) && !D::letGoNow();
        default:
            return have;
    }
}

void strikePress(int slot)
{
    switch (slot)
    {
        case 0:
        case 2:
            stepStrike(slot == 0 ? -1 : 1);
            break;
        case 3:
        case 5:
            stepStrikeKey(slot == 3 ? -1 : 1);
            break;
        case 6:
        case 8:
            moveKey((slot == 6 ? -1.f : 1.f) * placeStepsPct[strike.step]);
            break;
        case 7:
            strike.step = (strike.step + 1) % 3;
            break;
        case 9:
            if (strikeLive(9))
            {
                D::pushUndo();
                agpose::clearKeyTime(shownCode());
                D::dropUnchangedUndo();
            }
            break;
        case 10:
            addKeyAfter();
            break;
        case 11:
            removeShownKey();
            break;
        case 12:
        case 14:
            if (KeyList k; strikeKeys(k))
            {
                D::setPhase(k.keys[slot == 12 ? 0 : k.n - 1].phase); // (the act's start, its end: the flat |< and >|)
            }
            break;
        case 13:
            D::letGo();
            D::say("let go: the subject plays as the game has it (pick a pose or a key to hold it again)");
            break;
        default:
            break;
    }
}

// --- Helpers -------------------------------------------------------------------------------------------------------

constexpr int HISTORY_ROWS = 5;

// Undo History row `r`'s step (newest first), else -1.
[[nodiscard]] int historyAt(int r)
{
    const int i = D::undoDepth() - 1 - (helper.first + r);
    return i >= 0 ? i : -1;
}

const char* helpersLabel(int slot)
{
    if (slot >= 6 && slot < 6 + HISTORY_ROWS * 3)
    {
        const int i = historyAt((slot - 6) / 3);
        switch ((slot - 6) % 3)
        {
            case 0:
                return i >= 0 ? D::undoLabel(i) : (slot == 6 ? "(no undo steps)" : "");
            case 1:
                return i >= 0 ? "Back to Here" : "";
            default:
                return "";
        }
    }
    switch (slot)
    {
        case 0:
            return helper.flags ? va("Problems: %d", bitCount(helper.flags)) : "Problems: none";
        case 1:
            return "Print Problems";
        case 3:
            return "< Newer";
        case 4:
            return va("Undo %d / Redo %d", D::undoDepth(), D::redoDepth());
        case 5:
            return "Older >";
        default:
            return "";
    }
}

void helpersPress(int slot)
{
    if (slot >= 6 && slot < 6 + HISTORY_ROWS * 3)
    {
        const int i = historyAt((slot - 6) / 3);
        if (i >= 0 && (slot - 6) % 3 == 1)
        {
            for (int k = D::undoDepth(); k > i; k--)
            {
                D::undo(); // (undone back to before step i: Redo brings them again)
            }
            helper.first = 0;
        }
        else if (i >= 0)
        {
            D::say(D::undoLabel(i));
        }
        return;
    }
    switch (slot)
    {
        case 0:
            D::say(helper.flags ? helper.text : "no problems on this key as it stands");
            break;
        case 1:
            Con_Printf("posestudio problems: %s\n", helper.flags ? helper.text : "none");
            break;
        case 3:
        case 5:
            helper.first = za::clamp(helper.first + (slot == 5 ? HISTORY_ROWS : -HISTORY_ROWS),
                                     0,
                                     za::max(0, D::undoDepth() - HISTORY_ROWS));
            break;
        default:
            break;
    }
}

// --- the self-test --------------------------------------------------------------------------------------------------

struct PagesTest
{
    int            step{-1};
    int            wait{0};
    int            oldEnt{0};
    glm::vec3      oldAt{0.f};
    int            wantWeapon{0};
    agpose::Key    keyWas;
    int            undoWas{0};
    za::String     posesWas; // (the pose keys on entering: Cancel puts them back)
    testkit::Tally tally;
};

[[nodiscard]] bool sameKey(const agpose::Key& a, const agpose::Key& b)
{
    for (int i = 0; i < agpose::NumParts; i++)
    {
        if (glm::distance(a.v[i], b.v[i]) > 0.001f)
        {
            return false;
        }
    }
    return true;
}
PagesTest test; // seat-shared: the self-test's

void check(bool ok, const char* what)
{
    (void)test.tally.check(ok, "posestudio pages2", what);
    if (ok)
    {
        Con_Printf("posestudio pages2: PASS %s\n", what);
    }
}

void testEnd()
{
    test.step = -1;
    test.tally.verdict("posestudio pages2");
}

} // namespace

const char* name(int page)
{
    return page >= 0 && page < NumPages ? names[page] : "";
}

const char* hint(int page)
{
    return page >= 0 && page < NumPages ? hints[page] : "";
}

const char* label(int page, int slot)
{
    switch (page)
    {
        case Subject:
            return subjectLabel(slot);
        case Aim:
            return aimLabel(slot);
        case Strike:
            return strikeLabel(slot);
        case Helpers:
            return helpersLabel(slot);
        case Compare:
        case Problems:
        case Pages:
            return compare::label(page, slot);
        case Motion:
            return motion::label(slot);
        case Timeline:
        case Sequence:
        case Bones:
        case Bone:
        case Display:
        case Weights:
            return bones::label(page, slot);
        default:
            return "";
    }
}

bool live(int page, int slot)
{
    switch (page)
    {
        case Subject:
            return slot == 17 || (slot >= 12 && slot <= 16)
                       ? D::subject() != nullptr && choice.armour > 0
                       : D::subject() != nullptr;
        case Aim:
            return slot == 6                 ? aim.on && alignCode() >= 0 && !rigstudio::vrAlignBusy()
                   : slot == 9 || slot == 10 ? aim.on
                                             : true;
        case Strike:
            return strikeLive(slot);
        case Helpers:
            return slot == 0 || slot == 1 || slot == 4 || historyAt((slot - 6) / 3) >= 0 ||
                   (slot == 3 ? helper.first > 0 : slot == 5 && historyAt(HISTORY_ROWS) >= 0);
        case Compare:
        case Problems:
        case Pages:
            return compare::live(page, slot);
        case Motion:
            return motion::live(slot);
        case Timeline:
        case Sequence:
        case Bones:
        case Bone:
        case Display:
        case Weights:
            return bones::live(page, slot);
        default:
            return false;
    }
}

void press(int page, int slot)
{
    switch (page)
    {
        case Subject:
            subjectPress(slot);
            break;
        case Aim:
            aimPress(slot);
            break;
        case Strike:
            strikePress(slot);
            break;
        case Helpers:
            helpersPress(slot);
            break;
        case Compare:
        case Problems:
        case Pages:
            compare::press(page, slot);
            break;
        case Motion:
            motion::press(slot);
            break;
        case Timeline:
        case Sequence:
        case Bones:
        case Bone:
        case Display:
        case Weights:
            bones::press(page, slot);
            break;
        default:
            break;
    }
}

void entered(int page)
{
    const Note* n = D::subject();
    if (page == Subject && n && (choice.from != n->ent || !choice.edited))
    {
        seedChoice(n->ent);
    }
    if (page == Aim && !aim.placed)
    {
        resetAim();
    }
    if (page == Helpers)
    {
        helper.first = 0;
    }
    compare::entered(page);
    bones::entered(page);
}

bool aimTarget(glm::vec3& at)
{
    at = aim.at;
    return aim.on && aim.placed;
}

bool respawnAs(int tk, int code, int code2)
{
    if (!D::subject() || tk < 0 || tk >= A::kindCount())
    {
        D::say("walk up to an armed humanoid first");
        return false;
    }
    const int was  = choice.respawns;
    choice.kind    = tk;
    choice.weapon  = code;
    choice.weapon2 = code2;
    respawn();
    return choice.respawns != was;
}

void frame()
{
    const Note*         n = D::subject();
    const hands::State& s = hands::current();
    // The Subject page follows the subject walked up to (unless its choice was changed and not made yet)
    if (D::extraPage() == Subject && n && n->ent != choice.from && !choice.edited)
    {
        seedChoice(n->ent);
    }
    if (n && aim.follow == 0 && (!aim.placed || aim.placedFor != n->ent))
    {
        resetAim(); // (aimed by default: the target ahead of each subject walked up to)
    }
    if (s.valid && aim.follow != 0)
    {
        aim.at = aim.follow == 1 ? s.unresolvedPos[HAND_OFF] : s.head;
    }
    if (aim.on && n)
    {
        rigstudio::vrAimSubject(*n, aim.at);
        if (aim.show)
        {
            D::marker(aim.at, 2.f, glm::vec4{1.f, 0.25f, 0.25f, 0.9f});
            D::marker(aim.at, 0.6f, glm::vec4{1.f, 1.f, 1.f, 0.9f});
        }
    }
    rigstudio::vrAlignFrame();
    if (aim.aligning && !rigstudio::vrAlignBusy())
    {
        aim.aligning = false;
        D::say(rigstudio::vrAlignStatus());
    }
    if (D::extraPage() == Helpers && n)
    {
        helper.flags = rigstudio::keyProblems(*n, helper.text, sizeof(helper.text));
    }
    compare::frame();
    motion::frame();
    bones::frame();
    testFrame();
    compare::testFrame();
    motion::testFrame();
    bones::testFrame();
}

void stop()
{
    compare::stop();
    motion::stop();
    bones::stop();
    rigstudio::vrAlignCancel();
    aim.aligning = false;
    if (sv.active && (aim.aimedEnt || aim.dazzleEnt))
    {
        const progs::ServerVm      vm;
        const progs::FieldOffsets& f = progs::fields();
        if (edict_t* e = subjectEdict(aim.aimedEnt); e && f.vr_rs_aimon >= 0)
        {
            progs::setFieldFloat(e, f.vr_rs_aimon, 0.f);
        }
        if (edict_t* e = subjectEdict(aim.dazzleEnt); e && f.vr_ag_dazzle_hold >= 0)
        {
            progs::setFieldFloat(e, f.vr_ag_dazzle_hold, 0.f);
        }
    }
    aim.aimedEnt  = 0;
    aim.dazzleEnt = 0;
    choice.edited = false;
}

void qcHold(int ent, bool subject)
{
    const progs::FieldOffsets& f = progs::fields();
    edict_t*                   e = subjectEdict(ent);
    if (!e)
    {
        return;
    }
    // Where it aims (QC .vr_rs_aim, .vr_rs_aimon: as the Rig Studio's subject): the subject while Aim is on
    const bool aimed = subject && aim.on;
    if (f.vr_rs_aim >= 0 && f.vr_rs_aimon >= 0 && (aimed || ent == aim.aimedEnt))
    {
        if (aimed && aim.aimedEnt != 0 && aim.aimedEnt != ent)
        {
            if (edict_t* old = subjectEdict(aim.aimedEnt))
            {
                progs::setFieldFloat(old, f.vr_rs_aimon, 0.f);
            }
        }
        progs::setFieldVec(e, f.vr_rs_aim, aim.at);
        progs::setFieldFloat(e, f.vr_rs_aimon, aimed ? 1.f : 0.f);
        aim.aimedEnt = aimed ? ent : 0;
    }
    // The Dazzle Shield's Live: the subject in the Dazzle pose shielding, rising and falling (QC .vr_ag_dazzle_hold)
    const bool dazzle = subject && aim.dazzleLive && D::pose() == agpose::Dazzle;
    if (f.vr_ag_dazzle_hold >= 0 && (dazzle || ent == aim.dazzleEnt))
    {
        float hold = 0.f;
        if (dazzle)
        {
            const double t  = sv.qcvm.time / static_cast<double>(dazzlePeriod);
            const float  ph = static_cast<float>(t - static_cast<double>(static_cast<long long>(t)));
            hold            = za::max(0.001f, 1.f - za::fabs(2.f * ph - 1.f));
        }
        progs::setFieldFloat(e, f.vr_ag_dazzle_hold, hold);
        aim.dazzleEnt = dazzle ? ent : 0;
    }
    // The bayonet (Subject > Bayonet) kept on the subject's one gun
    if (subject && choice.bayonet != 0)
    {
        rigstudio::keepBayonet(e, choice.bayonet);
    }
}

// vr_posestudio_test_pages2 (the studio on, a shotgun grunt within reach: quakevr/scenarios/posestudio_pages.txt): the
// Subject, Aim, Strike and Helpers pages pressed as a hand's trigger would, a step a frame where the game must answer
// (the respawn, the aim, the align); everything put back by Cancel. Ends on "posestudio pages2: N passed, M failed".
void testStart()
{
    if (Cmd_Argc() > 1 && !q_strcasecmp(Cmd_Argv(1), "verdict"))
    {
        check(ZA_STRCMP(vr_agrunt_poses.string, test.posesWas.cStr()) == 0, "Cancel: the pose keys as on entering");
        check(aim.aimedEnt == 0 && !rigstudio::vrAlignBusy(), "Cancel: the aim fields put back");
        testEnd();
        return;
    }
    test      = PagesTest{};
    test.step = 0;
    if (Cmd_Argc() > 1 && !q_strcasecmp(Cmd_Argv(1), "shots"))
    {
        // (the review's pictures: each page in turn, looked at, a screenshot each; ends on "... shots: done")
        test.step = 10;
    }
    Con_Printf("posestudio pages2: started\n");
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
    const auto    press     = [](int page, int slot) { pages::press(page, slot); };
    constexpr int PageExtra = 5; // (the studio's own pages before the pages': Pose, Grips, Keys, View, Snapshots)
    if (test.step >= 10)
    {
        // shots: the subject noted, then each page shown and a screenshot taken a few frames on
        const int page = test.step - 10;
        if (page == 0 && !(n && klass >= 0) && test.wait < 600)
        {
            return;
        }
        if (page == 0 && test.wait < 600 && test.wait > 0 && D::extraPage() < 0)
        {
            aim.on = true;                                                         // (the target drawn)
            Cbuf_AddText("vr_mock_look 30 45\nvr_mock_hand off 0.15 0.45 -0.7\n"); // (the panel placed by now)
            resetAim();
            D::setPage(PageExtra + Subject);
            test.wait = 0;
            return;
        }
        if (test.wait == 4)
        {
            Cbuf_AddText("screenshot\n");
        }
        if (test.wait >= 8)
        {
            if (page + 1 >= NumPages)
            {
                test.step = -1;
                Con_Printf("posestudio pages2 shots: done\n");
                return;
            }
            D::setPage(PageExtra + page + 1);
            next(test.step + 1);
        }
        return;
    }
    switch (test.step)
    {
        case 0: // the subject, its class noted
            if (n && klass >= 0 && n->slot >= 0)
            {
                D::setPage(PageExtra + Subject);
                check(D::extraPage() == Subject && choice.from == n->ent && choice.kind >= 0,
                      "Subject: the page reads the subject's kind");
                check(choice.weapon == 4 && choice.weapon2 == 0, "Subject: its weapons (Shotgun, None)");
                test.posesWas = za::String{vr_agrunt_poses.string};
                choice.armour = 0;
                press(Subject, 10);
                check(choice.armour == 1 && (agarmor::entityPieces(n->ent) & agarmor::allPieces) == choice.pieces,
                      "Armour: Green on its pieces, live");
                press(Subject, 16);
                press(Subject, 13);
                check(agarmor::entityPieces(n->ent) == 1, "No Pieces, then Cuirass: On: the cuirass alone");
                press(Subject, 9);
                check(choice.bayonet == 1, "Bayonet: On");
                {
                    const progs::ServerVm vm;
                    edict_t*              e = subjectEdict(n->ent);
                    test.oldEnt             = n->ent;
                    test.oldAt = e ? glm::vec3{e->v.origin[0], e->v.origin[1], e->v.origin[2]} : glm::vec3{0.f};
                }
                const int respawns = choice.respawns;
                press(Subject, 5); // (Right >: made at once, as the flat studio's Subject menu)
                test.wantWeapon = choice.weapon;
                check(choice.weapon != 4 && choice.respawns == respawns + 1 && !choice.edited,
                      "Right >: another weapon, the subject made again at once");
                next(1);
            }
            else if (test.wait > 600)
            {
                check(false, "timed out waiting for the subject");
                testEnd();
            }
            break;
        case 1: // the respawn: a new subject where the old one stood, with the weapon chosen
            if (n && n->ent != test.oldEnt && klass >= 0 && test.wait > 10)
            {
                const progs::ServerVm vm;
                edict_t*              e = subjectEdict(n->ent);
                const bool at = e &&
                                glm::distance(glm::vec3{e->v.origin[0], e->v.origin[1], e->v.origin[2]}, test.oldAt) < 2.f;
                check(subjectEdict(test.oldEnt) == nullptr || subjectEdict(test.oldEnt) != e, "Respawn: the old one gone");
                check(at, "Respawn: the new one where it stood");
                check(e && static_cast<int>(progs::fieldFloatOr(e, progs::fields().vr_ag_code, 0.f)) == test.wantWeapon,
                      "Respawn: holding the weapon chosen");
                check(agarmor::entityPieces(n->ent) == 1, "Respawn: wearing the armour chosen");
                check(!choice.edited && choice.from == n->ent, "Respawn: the page on the new subject");
                // < Right: the shotgun again (a gun: Align below), made at once
                test.oldEnt = n->ent;
                press(Subject, 3);
                test.wantWeapon = choice.weapon;
                check(choice.weapon == 4, "< Right: the shotgun again");
                next(6);
            }
            else if (test.wait > 600)
            {
                check(false, "timed out waiting for the respawned subject");
                testEnd();
            }
            break;
        case 6: // the shotgun grunt made again; Aim (on by default, as the flat studio's), the Aim pose, then Align
            if (n && n->ent != test.oldEnt && klass >= 0 && test.wait > 10)
            {
                const progs::ServerVm vm;
                edict_t*              e = subjectEdict(n->ent);
                check(e && static_cast<int>(progs::fieldFloatOr(e, progs::fields().vr_ag_code, 0.f)) == 4,
                      "< Right: the new subject holds the shotgun");
                D::setPage(PageExtra + Aim);
                check(aim.on && aim.placed && aim.placedFor == n->ent, "Aim: On by default (the target ahead)");
                press(Aim, 2);
                check(D::pose() == agpose::Aim, "Aim Pose: shown");
                next(2);
            }
            else if (test.wait > 600)
            {
                check(false, "timed out waiting for the respawned subject");
                testEnd();
            }
            break;
        case 2: // the subject aims (its fields), its gun drawn: Align
        {
            float     yaw = 0.f, pitch = 0.f;
            const int code = alignCode();
            if (n && test.wait > 72 && rigstudio::vrAimError(0, yaw, pitch))
            {
                const progs::ServerVm vm;
                edict_t*              e = subjectEdict(n->ent);
                check(e && progs::fields().vr_rs_aimon >= 0 && progs::fieldFloat(e, progs::fields().vr_rs_aimon) != 0.f,
                      "Aim: the subject's aim fields set");
                test.keyWas  = agpose::value(code);
                test.undoWas = D::undoDepth();
                aim.at += glm::vec3{0.f, 0.f, 20.f}; // (the target raised: the key must turn up)
                press(Aim, 6);
                check(rigstudio::vrAlignBusy() && D::undoDepth() == test.undoWas + 1,
                      "Align to Target: under way, one undo step");
                next(3);
            }
            else if (test.wait > 600)
            {
                check(false, "timed out waiting for the subject's gun to be drawn aiming");
                testEnd();
            }
            break;
        }
        case 3:
            if (!rigstudio::vrAlignBusy())
            {
                float      errR = 0.f, errL = 0.f;
                const bool ok = rigstudio::vrAlignResult(errR, errL);
                Con_Printf("posestudio pages2: align: right %.3f deg\n", static_cast<double>(errR));
                check(ok, "Align to Target: the barrel on the target (under 0.1 degrees)");
                check(!sameKey(agpose::value(alignCode()), test.keyWas), "Align: the Aim key turned");
                // Put at Off Hand, the place's step
                press(Aim, 3);
                check(glm::distance(aim.at, hands::current().unresolvedPos[HAND_OFF]) < 0.01f, "Put at Off Hand");
                const float x = aim.at.x;
                press(Aim, 14);
                check(za::fabs(aim.at.x - (x + 5.f)) < 0.01f, "+ X: the target 5 units on");
                // Strike: the first strike, its keys
                D::setPage(PageExtra + Strike);
                press(Strike, 2);
                KeyList k;
                check(agpose::isStrike(D::pose()) && strikeKeys(k) && k.n >= agpose::numPhases,
                      "Strike >: a strike, its keys");
                press(Strike, 5);
                check(D::phase() == k.keys[za::min(1, k.n - 1)].phase, "Key >: the next key");
                const int   code = shownCode();
                const float p0   = agpose::keyPlace(code);
                press(Strike, 8);
                check(za::fabs(agpose::keyPlace(code) - (p0 + 0.05f)) < 0.002f, "+ 5%: the key's place on");
                press(Strike, 9);
                check(za::fabs(agpose::keyPlace(code) - p0) < 0.002f, "Default Time: its own place again");
                press(Strike, 10);
                check(D::phase() >= agpose::numPhases && agpose::hasKey(shownCode()), "Add Key After: an in-between");
                (void)strikeKeys(k);
                const int nWith = k.n;
                press(Strike, 11);
                (void)strikeKeys(k);
                check(k.n == nWith - 1 && D::phase() < agpose::numPhases, "Remove Key: the in-between gone");
                // Helpers: Problems shown, the Undo History, Back to Here
                D::setPage(PageExtra + Helpers);
                next(4);
            }
            else if (test.wait > 72 * 40)
            {
                check(false, "timed out waiting for the align");
                testEnd();
            }
            break;
        case 4:
            if (test.wait > 2)
            {
                check(ZA_STRSTR(label(Helpers, 0), "Problems") != nullptr, "Problems: the key's count shown");
                const int depth = D::undoDepth();
                check(depth >= 3 && ZA_STRSTR(label(Helpers, 6), "pose keys") != nullptr,
                      "Undo History: the newest step (pose keys)");
                press(Helpers, 6 + 3 * 2 + 1); // (the third newest: Back to Here)
                check(D::undoDepth() == depth - 3 && D::redoDepth() >= 3, "Back to Here: three steps undone");
                D::redo();
                check(D::undoDepth() == depth - 2, "Redo: one again");
                // Cancel (the studio's): every edit back; the fields put back (the verdict: after it)
                Cbuf_AddText("vr_posestudio_cancel\nvr_posestudio_test_pages2 verdict\n");
                next(5);
            }
            break;
        case 5:
            break; // (testFrame runs only while the studio is on: the verdict is the cancel's, below)
        default:
            break;
    }
}

} // namespace qvr::posestudio::pages
