// vr_dazzle_test.cpp -- the Rig Studio's Dazzle Shield tests (vr_dazzletest.hpp; archive/ROUND26.md "dazzlerig2"): the
// Dazzle Studio's test and its sweep, moved here when the studio went (his words 2026-11-30: "perform the migration and
// completely get rid of the dazzle studio"), checking the Rig Studio's Dazzle Shield keys (agpose::Dazzle) instead of
// dazzle.txt. Headless: no window; a level loaded, flat screen or headset.
//
// Their subject: an armed humanoid of the kind asked put ahead of you (QC VR_DazzleStudio_Spawn, on the studios' shared
// VR_StudioSubject), holding the weapons asked (QC VR_DazzleStudio_WeaponName lists what each kind may hold), facing
// you, held at full dazzle by .vr_ag_dazzle_hold, every armed humanoid held still meanwhile (vr_agrunt_freeze, put back
// after). The keys the tests set (agpose::set, as the Rig Studio's rows set them) are put back after: the pose keys'
// setting (vr_agrunt_poses) as it was, whatever happened.

#include "vr_carve_observations.hpp"
#include "vr_dazzletest.hpp"
#include "vr_map_authority.h"
#include "vr_mem_reset.hpp"

#include "vr_agpose.hpp"
#include "cvars/vr_cvars_agrunt.hpp"
#include "vr_dazzledata.hpp"
#include <glm/vec3.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>
#include <glm/gtc/quaternion.hpp>
#include "strl_fn.h"
#include "common.h"
#include "cvar.h"
#include "cmd.h"
#include "pr_comp.h"
#include "progs.h"
#include "server.h"
#include "console.h"
#include "vr_geom_closest.hpp"
#include "vr_held.hpp"
#include "vr_hitreact.hpp"
#include "vr_progs.hpp"
#include "vr_testkit.hpp"
#include "vr_weapon_ids.h"

#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strstr.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Acos.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/String/String.hpp"


#ifdef QVR_INTERACTIVE_TEST_TU
namespace qvr::dazzletest
{

namespace
{

constexpr const char* testName       = "rigstudio_dazzle";
constexpr const char* sweepName      = "dazzlesweep";
constexpr int         stepFramesMost = 900; // frames a step may wait for its condition (a safety net: FAIL "timed out")
constexpr float       subjectAhead   = 56.f; // units the subject stands ahead of you (the Dazzle Studio's)
constexpr int kindCount = 7; // QC's VR_AM_* rows: grunt, enforcer, knight, death knight, AD's death guard, crossbow knight, ogre
constexpr const char* kindLabels[kindCount] =
    {"Grunt", "Enforcer", "Knight", "Death Knight", "AD Death Guard", "AD Crossbow Knight", "Ogre"};
// The Dazzle Shield key classes (agpose::dazzleClass's own): one key each per kind.
constexpr int dazzleKeyClasses[] =
    {agpose::Gun, agpose::Pistol, agpose::Launcher, agpose::Melee, agpose::Fists, agpose::TwoGuns, agpose::TwoMelee};

enum Target : int
{
    TargetHand,  // the shielding hand sent (QC's .vr_ag_shield_at)
    TargetElbow, // its elbow drawn
    TargetGun,   // the gun hand drawn
    TargetCount
};

// What the subject shows now (world).
struct Pose
{
    bool      ok{false};
    float     yaw{0.f};
    float     shieldw{0.f};
    bool      dual{false};
    glm::vec3 at[TargetCount]{glm::vec3{0.f}, glm::vec3{0.f}, glm::vec3{0.f}};
    bool      shown[TargetCount]{false, false, false};
    glm::quat rot[2]{glm::quat{1.f, 0.f, 0.f, 0.f},
                     glm::quat{1.f, 0.f, 0.f, 0.f}}; // each hand's drawn turn (model space: 0 right, 1 left)
};

// A weapon the subject may hold (QC VR_DazzleStudio_WeaponName): its "weapon" code and name.
struct WeaponRow
{
    int  code{0};
    char name[48]{};
};
constexpr int weaponRowsMost = 64;
constexpr int weaponCodeFirstExtra = 101; // QC's VR_AG_CODE_SHADOWAXE .. VR_AG_CODE_ADMELEE + 10: AD's upgrades, melee kinds
constexpr int weaponCodeLastExtra = 120;

// The weapons one hand may hold, for a kind and what it pairs `with` (-1 any, 0 one that pairs, a code: one that pairs with it).
struct WeaponList
{
    WeaponRow rows[weaponRowsMost];
    int       count{0};
    int       kind{-1};
    int       with{-2};
};

// The subject asked for, and the one there.
struct Subject
{
    int kind{0}, set{0}, right{0}, left{0},
        bayonet{0};       // asked: right/left "weapon" codes (right 0 its own, -1 its fists; left 0 the same)
    bool       aim{true}; // its gun aimed at your eyes (as a dazzled enemy firing holds it)
    int        num{0};    // there: its entity (0 none)
    int        haveKind{-1}, haveSet{-1}, haveWid{0}, haveWid2{0}, haveBayonet{-1};
    bool       bayonetOn{false};
    int        seat{-1};
    int        generation{-1};
    WeaponList weapons[2];
    bool       froze{false};
    float      freezeWas{0.f};
    // (settled: last frame's, frames still)
    glm::vec3 prev[TargetCount]{glm::vec3{0.f}, glm::vec3{0.f}, glm::vec3{0.f}};
    glm::quat prevRot[2]{glm::quat{1.f, 0.f, 0.f, 0.f}, glm::quat{1.f, 0.f, 0.f, 0.f}};
    int       still{0};
    // (the pose keys and the IK stretch as they were before the test)
    za::String posesWas;
    bool       posesSaved{false};
    int        stretchClass{-1};
    float      stretchWas{1.f};
};
Subject sub; // seat-shared: one debug test at a time (the server's subject)

// Its own weapon (one weapon), as the dazzle test's kinds hold.
[[nodiscard]] int weaponOf(int kind)
{
    return kind == 0 ? WID_SHOTGUN : kind == 1 ? WID_NAILGUN : kind == 5 ? WID_ADCROSSBOW : WID_SWORD;
}

void bodyAxes(float yawDeg, glm::vec3 out[3])
{
    const float y = yawDeg * (3.14159265f / 180.f);
    out[0]        = glm::vec3{za::cos(y), za::sin(y), 0.f};
    out[1]        = glm::vec3{-za::sin(y), za::cos(y), 0.f};
    out[2]        = glm::vec3{0.f, 0.f, 1.f};
}

[[nodiscard]] glm::vec3 toWorld(float yawDeg, const glm::vec3& l)
{
    glm::vec3 a[3];
    bodyAxes(yawDeg, a);
    return a[0] * l.x + a[1] * l.y + a[2] * l.z;
}

// `v` (world) in the subject's body's space (its origin, its yaw).
[[nodiscard]] glm::vec3 toBody(const glm::vec3& v, const glm::vec3& org, float yaw)
{
    glm::vec3 ax[3];
    bodyAxes(yaw, ax);
    const glm::vec3 d = v - org;
    return glm::vec3{glm::dot(d, ax[0]), glm::dot(d, ax[1]), glm::dot(d, ax[2])};
}

// ---- The pose keys ----------------------------------------------------------------------------------------------------

void saveKeys()
{
    if (!sub.posesSaved)
    {
        sub.posesWas   = za::String{vr_agrunt_poses.string ? vr_agrunt_poses.string : ""};
        sub.posesSaved = true;
    }
}

void restoreKeys()
{
    if (sub.stretchClass >= 0)
    {
        agpose::setStretch(0, sub.stretchClass, sub.stretchWas);
        sub.stretchClass = -1;
    }
    if (sub.posesSaved)
    {
        Cvar_SetQuick(&vr_agrunt_poses, sub.posesWas.cStr()); // (agpose reads it again: its keys as they were)
        sub.posesSaved = false;
    }
}

// Every Dazzle Shield key of `kind` (-1 every kind) zero: the procedural shield exactly.
void zeroKeys(int kind)
{
    for (int k = 0; k < agpose::numKinds; k++)
    {
        if (kind >= 0 && k != kind)
        {
            continue;
        }
        for (const int c : dazzleKeyClasses)
        {
            agpose::set(agpose::code(k, c, agpose::Dazzle, 0), agpose::Key{});
        }
    }
}

[[nodiscard]] int dazzleCode(int kind, int klass)
{
    return agpose::code(za::min(kind, agpose::numKinds - 1), klass, agpose::Dazzle, 0);
}

void setPart(int code, int part, const glm::vec3& v)
{
    agpose::Key k = agpose::value(code);
    k.v[part]     = v;
    agpose::set(code, k);
}

// ---- The subject ------------------------------------------------------------------------------------------------------

// A QC call with the player as self: VR_DazzleStudio_Spawn (kind below 0: the subject removed).
void spawnCall(int kind, int wid, int wid2)
{
    if (!VR_HostsWorld())
    {
        return;
    }
    const progs::ServerVm vm;
    const func_t          fn     = progs::findFunction("VR_DazzleStudio_Spawn");
    edict_t*              player = progs::loopbackPlayer(sub.seat);
    if (!fn || !player)
    {
        sub.num = 0;
        return;
    }
    progs::syncGameTime();
    pr_global_struct->self = EDICT_TO_PROG(player);
    G_FLOAT(OFS_PARM0)     = static_cast<float>(kind);
    G_FLOAT(OFS_PARM1)     = subjectAhead;
    G_FLOAT(OFS_PARM2)     = static_cast<float>(wid);
    G_FLOAT(OFS_PARM3)     = static_cast<float>(wid2);
    PR_ExecuteProgram(fn);
    edict_t* made = PROG_TO_EDICT(G_INT(OFS_RETURN));
    sub.num       = made ? NUM_FOR_EDICT(made) : 0;
}

void buildWeapons(WeaponList& l, int kind, int with)
{
    if (l.kind == kind && l.with == with)
    {
        return;
    }
    l.kind  = kind;
    l.with  = with;
    l.count = 0;
    if (!VR_HostsWorld())
    {
        return;
    }
    const progs::ServerVm vm;
    const func_t          fn = progs::findFunction("VR_DazzleStudio_WeaponName");
    if (!fn)
    {
        return;
    }
    const auto add = [&](int code)
    {
        if (l.count >= weaponRowsMost)
        {
            return;
        }
        G_FLOAT(OFS_PARM0) = static_cast<float>(kind);
        G_FLOAT(OFS_PARM1) = static_cast<float>(code);
        G_FLOAT(OFS_PARM2) = static_cast<float>(with);
        PR_ExecuteProgram(fn);
        const char* name = PR_GetString(G_INT(OFS_RETURN));
        if (name && name[0])
        {
            l.rows[l.count].code = code;
            q_strlcpy(l.rows[l.count].name, name, sizeof(l.rows[l.count].name));
            l.count++;
        }
    };
    for (int c = 1; c <= WID_LAST; c++)
    {
        add(c);
    }
    for (int c = weaponCodeFirstExtra; c <= weaponCodeLastExtra; c++)
    {
        add(c);
    }
}

[[nodiscard]] const char* weaponName(const WeaponList& l, int code)
{
    if (code < 0)
    {
        return "Fists";
    }
    for (int i = 0; i < l.count; i++)
    {
        if (l.rows[i].code == code)
        {
            return l.rows[i].name;
        }
    }
    return va("weapon %d", code);
}

[[nodiscard]] bool listed(const WeaponList& l, int code)
{
    for (int i = 0; i < l.count; i++)
    {
        if (l.rows[i].code == code)
        {
            return true;
        }
    }
    return false;
}

[[nodiscard]] int rightCode()
{
    if (sub.set)
    {
        return sub.right > 0 ? sub.right : WID_REVOLVER;
    }
    return sub.right > 0 ? sub.right : sub.right < 0 ? -1 : weaponOf(sub.kind);
}

[[nodiscard]] int leftCode()
{
    return !sub.set ? 0 : sub.left > 0 ? sub.left : rightCode();
}

[[nodiscard]] int bayonetWanted()
{
    return !sub.set && sub.bayonet != 0 ? 1 : 0;
}

// QC VR_DazzleStudio_Bayonet / _Held on the subject.
[[nodiscard]] glm::vec3 qcSubjectCall(const char* name, float arg)
{
    if (!VR_HostsWorld())
    {
        return glm::vec3{-2.f, 0.f, 0.f};
    }
    const progs::ServerVm vm;
    const func_t          fn = progs::findFunction(name);
    if (!fn)
    {
        return glm::vec3{-2.f, 0.f, 0.f};
    }
    G_FLOAT(OFS_PARM0) = arg;
    PR_ExecuteProgram(fn);
    const float* r = G_VECTOR(OFS_RETURN);
    return glm::vec3{r[0], r[1], r[2]};
}

void spawnSubject()
{
    sub.weapons[0].kind = sub.weapons[1].kind = -1; // (what it may hold read again: another level, AD's data)
    buildWeapons(sub.weapons[0], sub.kind, sub.set ? 0 : -1);
    const int wid = rightCode(), wid2 = leftCode();
    if (sub.set)
    {
        buildWeapons(sub.weapons[1], sub.kind, wid);
    }
    spawnCall(sub.kind, wid, wid2);
    sub.haveKind    = sub.kind;
    sub.haveSet     = sub.set;
    sub.haveWid     = wid;
    sub.haveWid2    = wid2;
    sub.haveBayonet = bayonetWanted();
    sub.bayonetOn   = sub.num && qcSubjectCall("VR_DazzleStudio_Bayonet", static_cast<float>(sub.haveBayonet)).x != 0.f;
    sub.generation  = mem::serverWorldGeneration();
}

void removeSubject()
{
    if (sub.num || sub.haveKind >= 0)
    {
        spawnCall(-1, 0, 0);
    }
    sub.num      = 0;
    sub.haveKind = -1;
    sub.haveSet  = -1;
    if (sub.froze)
    {
        Cvar_SetValueQuick(&vr_agrunt_freeze, sub.freezeWas);
        sub.froze = false;
    }
}

// The subject's pose class now (QC VR_AGK_Class on it and its weapon; two revolvers Two Guns).
[[nodiscard]] int classNow()
{
    const int fallback = sub.set ? agpose::TwoGuns : agpose::Gun;
    if (!sub.num || !VR_HostsWorld())
    {
        return fallback;
    }
    const progs::ServerVm vm;
    edict_t*              e       = progs::edictAt(sub.num);
    const func_t          fn      = progs::findFunction("VR_AGK_Class");
    const int             propOfs = progs::fields().vr_ag_prop;
    if (!e || !fn || propOfs < 0)
    {
        return fallback;
    }
    progs::syncGameTime();
    G_INT(OFS_PARM0) = EDICT_TO_PROG(e);
    G_INT(OFS_PARM1) = progs::fieldInt(e, propOfs);
    PR_ExecuteProgram(fn);
    const int klass = static_cast<int>(G_FLOAT(OFS_RETURN));
    return agpose::isClass(klass) ? klass : fallback;
}

// A melee pose class (the native pose's melee flag, vr_builtins_agpose.inc, alike).
[[nodiscard]] bool isMeleeClass(int klass)
{
    return klass == agpose::Melee || agpose::isOneHanded(klass) || klass == agpose::Melee2 ||
           klass == agpose::TwoMelee || klass == agpose::Pole || klass == agpose::Saw;
}

// The Dazzle Shield key that moves the subject's shielding arm now (`gun` false) or its gun hand (true), as the runtime
// picks it (dazzledata::shieldClass / gunClass).
[[nodiscard]] int keyNow(bool gun)
{
    const int  klass = classNow();
    const bool melee = isMeleeClass(klass);
    return dazzleCode(sub.kind,
                      gun ? dazzledata::gunClass(sub.set, melee, klass) : dazzledata::shieldClass(sub.set, melee, klass));
}

[[nodiscard]] Pose readPose()
{
    Pose p;
    if (!sub.num || !VR_HostsWorld())
    {
        return p;
    }
    {
        const progs::ServerVm vm;
        edict_t*              e = progs::edictAt(sub.num);
        if (!e)
        {
            return p;
        }
        p.ok                         = true;
        p.yaw                        = e->v.angles[1];
        const progs::FieldOffsets& f = progs::fields();
        p.shieldw                    = progs::fieldFloatOr(e, f.vr_ag_shieldw, 0.f);
        p.dual                       = f.vr_ag_prop2 >= 0 && progs::fieldInt(e, f.vr_ag_prop2) != 0;
        p.at[TargetHand]             = progs::fieldVec(e, f.vr_ag_shield_at);
        p.shown[TargetHand]          = p.shieldw > 0.01f;
    }
    glm::vec3 sh, el, hd;
    if (hitreact::drawnArm(sub.num, 1, sh, el, hd))
    {
        p.at[TargetElbow]    = el;
        p.shown[TargetElbow] = true;
    }
    if (hitreact::drawnArm(sub.num, 0, sh, el, hd))
    {
        p.at[TargetGun]    = hd;
        p.shown[TargetGun] = true;
    }
    for (int side = 0; side < 2; side++)
    {
        (void)carveobs::view().actors.drawnHandTurn(sub.num, side, p.rot[side]);
    }
    return p;
}

// Each frame while a test runs: the subject asked for there (a new one when it changes, or a new map), facing you, held
// at full dazzle, its gun aimed at your eyes when asked.
void keepSubject(bool signedOn)
{
    const bool ready = VR_HostsWorld() && signedOn && progs::loopbackPlayer(sub.seat) != nullptr;
    if (!ready)
    {
        sub.num      = 0;
        sub.haveKind = -1;
        return;
    }
    if (!sub.froze)
    {
        sub.froze     = true;
        sub.freezeWas = vr_agrunt_freeze.value;
        Cvar_SetValueQuick(&vr_agrunt_freeze, 1.f);
    }
    const bool gone = sub.num && []
    {
        const progs::ServerVm vm;
        return progs::edictAt(sub.num) == nullptr;
    }();
    if (sub.haveKind != sub.kind || sub.haveSet != sub.set || gone || sub.generation != mem::serverWorldGeneration() ||
        sub.haveWid != rightCode() || sub.haveWid2 != leftCode() || sub.haveBayonet != bayonetWanted())
    {
        spawnSubject();
    }
    if (!sub.num)
    {
        return;
    }
    const int             klass = classNow();
    const progs::ServerVm vm;
    edict_t*              e      = progs::edictAt(sub.num);
    const edict_t*        player = progs::loopbackPlayer(sub.seat);
    if (!e || !player)
    {
        return;
    }
    const float dx = player->v.origin[0] - e->v.origin[0], dy = player->v.origin[1] - e->v.origin[1];
    e->v.angles[1]  = za::atan2(dy, dx) * (180.f / 3.14159265f);
    e->v.takedamage = DAMAGE_NO;
    progs::setFieldFloat(e, progs::fields().vr_ag_dazzle_hold, 1.f);
    glm::vec3 aim{0.f};
    edict_t* prop = progs::fields().vr_ag_prop >= 0 ? PROG_TO_EDICT(progs::fieldInt(e, progs::fields().vr_ag_prop)) : nullptr;
    if (sub.aim && prop && NUM_FOR_EDICT(prop) != 0 && agpose::isGunClass(klass))
    {
        const glm::vec3 eye{player->v.origin[0], player->v.origin[1], player->v.origin[2] + player->v.view_ofs[2]};
        const glm::vec3 from{prop->v.origin[0], prop->v.origin[1], prop->v.origin[2]};
        aim = glm::length(eye - from) > 1.f ? glm::normalize(eye - from) : glm::vec3{0.f};
    }
    progs::setFieldVec(e, progs::fields().vr_ag_aim, aim);
}

// The subject shielding fully and drawn (with two weapons: both in hand), the same for `frames` frames in a row.
[[nodiscard]] bool settled(const Pose& p, int frames, int set)
{
    const bool ok   = p.ok && p.shieldw > 0.999f && p.shown[TargetElbow] && p.shown[TargetGun] && (set == 0 || p.dual);
    bool       same = ok;
    for (int i = 0; i < TargetCount; i++)
    {
        same        = same && glm::distance(p.at[i], sub.prev[i]) < 0.005f;
        sub.prev[i] = p.at[i];
    }
    for (int side = 0; side < 2; side++)
    {
        same = same && za::abs(glm::dot(p.rot[side], sub.prevRot[side])) > 0.99999f; // (the hands' turns eased in too)
        sub.prevRot[side] = p.rot[side];
    }
    sub.still = same ? sub.still + 1 : 0;
    return ok && sub.still >= frames;
}

void askSubject(int kind, int set, int right, int left, int bayonet)
{
    sub.kind    = kind;
    sub.set     = set;
    sub.right   = right;
    sub.left    = left;
    sub.bayonet = bayonet;
}

[[nodiscard]] bool near3(const glm::vec3& a, const glm::vec3& b, float within)
{
    return glm::distance(a, b) < within;
}

// Degrees between a hand's turn since `base` (model space, on the left: its body's frame) and the turn `pyr`.
[[nodiscard]] float turnOff(const glm::quat& now, const glm::quat& base, const glm::vec3& pyr)
{
    const glm::quat d = glm::normalize(now * glm::inverse(base));
    const float     c = za::min(1.f, za::abs(glm::dot(d, dazzledata::turnQuat(pyr))));
    return 2.f * za::acos(c) * (180.f / 3.14159265f);
}

[[nodiscard]] float turnedBy(const glm::quat& now, const glm::quat& base)
{
    return turnOff(now, base, glm::vec3{0.f});
}

// Degrees between two turns (pitch, yaw, roll). A key's turn is kept to 0.1 degree a component (agpose::set's rounding).
constexpr float     keyTurnMost = 0.2f;
[[nodiscard]] float turnApart(const glm::vec3& a, const glm::vec3& b)
{
    return turnedBy(dazzledata::turnQuat(a), dazzledata::turnQuat(b));
}

// A weapon's turn is laid on its frame before the aim's torso turn (QC turns the targets with the chest), so it turns
// in the chest's frame: its axis carried by that turn, its size not. Its size off (degrees), and whether it is within
// `axisMost` of the key's whole.
[[nodiscard]] bool weaponTurnOk(const glm::quat& now, const glm::quat& base, const glm::vec3& pyr, float axisMost, float& sizeOff)
{
    sizeOff = za::abs(turnedBy(now, base) - turnedBy(dazzledata::turnQuat(pyr), glm::quat{1.f, 0.f, 0.f, 0.f}));
    return sizeOff < 1.f && turnOff(now, base, pyr) < axisMost;
}

// The subject holds `wid` (-1 its fists) and `wid2` (0 none) and is shielding fully; `bayonet` 1 or 0 one on it (-1 either).
[[nodiscard]] bool heldIs(int wid, int wid2, int bayonet, const Pose& p)
{
    const glm::vec3 h = qcSubjectCall("VR_DazzleStudio_Held", 0.f);
    return p.ok && p.shieldw > 0.99f && static_cast<int>(h.x) == wid && static_cast<int>(h.y) == wid2 &&
           (bayonet < 0 || static_cast<int>(h.z) == bayonet);
}

// ---- vr_rigstudio_test_dazzle: the keys on a frozen shotgun grunt (the Dazzle Studio's test, on agpose::set) ------------
// Its Dazzle Shield keys zero; a hand place moves the hand sent by exactly it; the gun place moves the gun hand, the elbow
// its elbow, the twist the elbow alone; the keys as the runtime reads them (each class its own, the classes held alike
// sharing one); zero again: the pose as before, exactly; the turns turn the hands by theirs; its kind's IK stretch and the
// shield's extra sent (clamped); two revolvers: their own key, not the single weapon's; the weapons changed (two pistols,
// a pair, a super shotgun with a bayonet, fists, its own) leave the keys as they were; the subject removed after.

struct DazzletestTest
{
    int            step{0};
    int            stepFrames{0};
    glm::vec3      base[TargetCount]{glm::vec3{0.f}, glm::vec3{0.f}, glm::vec3{0.f}};
    glm::vec3      dualBase{0.f};
    glm::quat      baseRot[2]{glm::quat{1.f, 0.f, 0.f, 0.f}, glm::quat{1.f, 0.f, 0.f, 0.f}};
    za::String     posesAt; // (the keys before the weapon changes)
    testkit::Tally tally;
};
DazzletestTest test; // seat-shared (as sub)

void testVerdict()
{
    test.step = 0;
    removeSubject();
    restoreKeys();
    sub.aim = true;
    test.tally.verdict(testName);
}

void testFrame()
{
    if (test.step == 0)
    {
        return;
    }
    testkit::Tally& t = test.tally;
    test.stepFrames++;
    const Pose p    = readPose();
    const auto next = [&]()
    {
        test.step++;
        test.stepFrames = 0;
        sub.still       = 0;
    };
    if (test.stepFrames > stepFramesMost)
    {
        t.check(false,
                testName,
                va("timed out at step %d (subject %d, shield %.2f, drawn %d %d, dual %d)",
                   test.step,
                   sub.num,
                   static_cast<double>(p.shieldw),
                   p.shown[TargetElbow],
                   p.shown[TargetGun],
                   p.dual));
        testVerdict();
        return;
    }
    constexpr glm::vec3 handTweak{3.f, -2.f, 1.f};
    constexpr glm::vec3 handTurnTweak{10.f, 25.f, 0.f}; // (pitch, yaw, roll)
    constexpr glm::vec3 gunTurnTweak{0.f, -15.f, 20.f};
    constexpr float     stretchTest       = 1.37f;
    constexpr float     dazzleStretchTest = 0.08f;
    switch (test.step)
    {
        case 1: // a frozen shotgun grunt, its keys zero: shielding, settled
            if (settled(p, 20, 0))
            {
                t.check(vr_agrunt_freeze.value != 0.f, testName, "the armed humanoids held still");
                t.check(keyNow(false) == dazzleCode(0, agpose::Gun) && keyNow(true) == dazzleCode(0, agpose::Gun),
                        testName,
                        va("its shotgun shields with the grunt's Rifle key (%d %d)", keyNow(false), keyNow(true)));
                for (int i = 0; i < TargetCount; i++)
                {
                    test.base[i] = p.at[i];
                }
                test.baseRot[0] = p.rot[0];
                test.baseRot[1] = p.rot[1];
                Con_Printf("rigstudio_dazzle: base hand %.2f %.2f %.2f, elbow %.2f %.2f %.2f, gun hand %.2f %.2f %.2f\n",
                           static_cast<double>(p.at[0].x),
                           static_cast<double>(p.at[0].y),
                           static_cast<double>(p.at[0].z),
                           static_cast<double>(p.at[1].x),
                           static_cast<double>(p.at[1].y),
                           static_cast<double>(p.at[1].z),
                           static_cast<double>(p.at[2].x),
                           static_cast<double>(p.at[2].y),
                           static_cast<double>(p.at[2].z));
                setPart(keyNow(false), agpose::LPos, handTweak);
                next();
            }
            break;
        case 2: // the hand sent moved by exactly its place (its body's frame)
            if (settled(p, 10, 0))
            {
                const glm::vec3 want = test.base[TargetHand] + toWorld(p.yaw, handTweak);
                const glm::vec3 d    = p.at[TargetHand] - test.base[TargetHand];
                t.check(near3(p.at[TargetHand], want, 0.02f),
                        testName,
                        va("Hand Place moves the hand by itself (moved %.3f %.3f %.3f, %.3f off)",
                           static_cast<double>(d.x),
                           static_cast<double>(d.y),
                           static_cast<double>(d.z),
                           static_cast<double>(glm::distance(p.at[TargetHand], want))));
                setPart(keyNow(false), agpose::LPos, glm::vec3{0.f});
                setPart(keyNow(true), agpose::RPos, glm::vec3{0.f, -4.f, 0.f});
                next();
            }
            break;
        case 3: // the gun hand moved away (to its right), the shield's hand back
            if (settled(p, 10, 0))
            {
                const glm::vec3 d     = p.at[TargetGun] - test.base[TargetGun];
                const float     right = -glm::dot(d, toWorld(p.yaw, glm::vec3{0.f, 1.f, 0.f}));
                t.check(right > 2.f,
                        testName,
                        va("Gun Place moves the gun hand to its right (%.2f units of 4)", static_cast<double>(right)));
                t.check(near3(p.at[TargetHand], test.base[TargetHand], 0.01f),
                        testName,
                        "the shield's hand back with its place zero");
                setPart(keyNow(true), agpose::RPos, glm::vec3{0.f});
                setPart(keyNow(false), agpose::ElbowL, glm::vec3{0.f, 0.f, -1.f});
                next();
            }
            break;
        case 4: // the elbow lower
            if (settled(p, 10, 0))
            {
                const float down = test.base[TargetElbow].z - p.at[TargetElbow].z;
                t.check(down > 1.f, testName, va("Elbow lowers the elbow (%.2f units)", static_cast<double>(down)));
                setPart(keyNow(false), agpose::ElbowL, glm::vec3{0.f});
                setPart(keyNow(false), agpose::DazzleExtra, glm::vec3{40.f, 0.f, 0.f});
                next();
            }
            break;
        case 5: // the forearm twisted: the elbow elsewhere, the hand where it was
            if (settled(p, 10, 0))
            {
                const float moved = glm::distance(p.at[TargetElbow], test.base[TargetElbow]);
                t.check(moved > 1.f, testName, va("Forearm Twist moves the elbow (%.2f units)", static_cast<double>(moved)));
                t.check(near3(p.at[TargetHand], test.base[TargetHand], 0.01f),
                        testName,
                        "the twist keeps the hand where it was");
                // The keys as the runtime reads them (dazzledata::shieldOf, QC's dazzletweak): each class its own key,
                // the classes held alike one. (The Death Knight's keys zero first: his shipped ones aside.)
                zeroKeys(3);
                setPart(dazzleCode(0, agpose::Gun), agpose::LPos, handTweak);
                setPart(dazzleCode(0, agpose::Gun), agpose::LTurn, dazzledata::turnVector(glm::vec3{5.f, -6.f, 7.f}));
                setPart(dazzleCode(3, agpose::TwoGuns), agpose::RPos, glm::vec3{1.f, 2.f, 3.f});
                setPart(dazzleCode(3, agpose::TwoGuns), agpose::RTurn, dazzledata::turnVector(glm::vec3{-8.f, 9.f, 10.f}));
                setPart(dazzleCode(3, agpose::Pistol), agpose::RPos, glm::vec3{4.f, 0.f, 0.f});
                setPart(dazzleCode(3, agpose::Launcher), agpose::RPos, glm::vec3{0.f, 0.f, 2.f});
                const dazzledata::Shield g = dazzledata::shieldOf(0, 0, false, agpose::Gun);
                t.check(near3(g.hand, handTweak, 1e-3f) && turnApart(g.handTurn, glm::vec3{5.f, -6.f, 7.f}) < keyTurnMost &&
                            za::abs(g.twist - 40.f) < 1e-3f,
                        testName,
                        va("the grunt's Rifle key read back (hand %.3f %.3f %.3f, turn %.2f %.2f %.2f, twist %.2f)",
                           static_cast<double>(g.hand.x),
                           static_cast<double>(g.hand.y),
                           static_cast<double>(g.hand.z),
                           static_cast<double>(g.handTurn.x),
                           static_cast<double>(g.handTurn.y),
                           static_cast<double>(g.handTurn.z),
                           static_cast<double>(g.twist)));
                const dazzledata::Shield two = dazzledata::shieldOf(3, 1, false, agpose::TwoGuns);
                t.check(near3(two.gunOff, glm::vec3{1.f, 2.f, 3.f}, 1e-3f) &&
                            turnApart(two.gunTurn, glm::vec3{-8.f, 9.f, 10.f}) < keyTurnMost,
                        testName,
                        "the Death Knight's Two Guns key read back (gun place and turn)");
                t.check(near3(dazzledata::shieldOf(3, 0, false, agpose::Pistol).gunOff, glm::vec3{4.f, 0.f, 0.f}, 1e-3f) &&
                            dazzledata::shieldOf(3, 0, false, agpose::Gun).gunOff == glm::vec3{0.f} &&
                            dazzledata::shieldOf(3, 0, false, agpose::Fists).gunOff == glm::vec3{0.f},
                        testName,
                        "each class its own key (the pistol's alone moved its gun hand)");
                t.check(near3(dazzledata::shieldOf(3, 0, false, agpose::Sprayer).gunOff, glm::vec3{0.f, 0.f, 2.f}, 1e-3f) &&
                            agpose::editTarget(dazzleCode(3, agpose::Sprayer)) == dazzleCode(3, agpose::Launcher) &&
                            agpose::editTarget(dazzleCode(3, agpose::Saw)) == dazzleCode(3, agpose::Melee),
                        testName,
                        "the classes held alike share one key (the sprayer the launcher's, the saw the melee weapon's)");
                t.check(dazzledata::shieldClass(1, false, agpose::Gun) == agpose::TwoGuns &&
                            dazzledata::shieldClass(0, true, agpose::Gun) == agpose::Melee &&
                            dazzledata::shieldClass(0, false, agpose::Fists) == agpose::Fists,
                        testName,
                        "a class its set can't be held with falls back to the set's own key");
                const char* text = vr_agrunt_poses.string ? vr_agrunt_poses.string : "";
                t.check(ZA_STRSTR(text, va("%d ", dazzleCode(3, agpose::TwoGuns))) != nullptr,
                        testName,
                        "the keys kept in the pose keys' setting (vr_agrunt_poses)");
                zeroKeys(0);
                zeroKeys(3);
                next();
            }
            break;
        case 6: // zero again: the pose as with none, exactly
            if (settled(p, 20, 0))
            {
                t.check(near3(p.at[TargetHand], test.base[TargetHand], 0.001f),
                        testName,
                        va("keys zero: the hand as before (%.4f off)",
                           static_cast<double>(glm::distance(p.at[TargetHand], test.base[TargetHand]))));
                t.check(near3(p.at[TargetElbow], test.base[TargetElbow], 0.01f) &&
                            near3(p.at[TargetGun], test.base[TargetGun], 0.01f),
                        testName,
                        va("keys zero: the arms as before (elbow %.4f, gun hand %.4f off)",
                           static_cast<double>(glm::distance(p.at[TargetElbow], test.base[TargetElbow])),
                           static_cast<double>(glm::distance(p.at[TargetGun], test.base[TargetGun]))));
                const float r0 = turnedBy(p.rot[0], test.baseRot[0]), r1 = turnedBy(p.rot[1], test.baseRot[1]);
                t.check(r0 < 0.05f && r1 < 0.05f,
                        testName,
                        va("keys zero: both hands turned as before (%.3f, %.3f deg)",
                           static_cast<double>(r0),
                           static_cast<double>(r1)));
                // One weapon: the bare shielding hand turned at the wrist, the gun hand's weapon turned; its kind's IK
                // stretch for its class changed.
                setPart(keyNow(false), agpose::LTurn, dazzledata::turnVector(handTurnTweak));
                setPart(keyNow(true), agpose::RTurn, dazzledata::turnVector(gunTurnTweak));
                sub.stretchClass = classNow();
                sub.stretchWas   = agpose::stretch(0, sub.stretchClass);
                agpose::setStretch(0, sub.stretchClass, stretchTest);
                next();
            }
            break;
        case 7: // both hands turned by their keys (the pose message's turn, as a remote client draws it); the stretch sent
            if (settled(p, 10, 0))
            {
                const float offL  = turnOff(p.rot[1], test.baseRot[1], handTurnTweak);
                const float offR  = turnOff(p.rot[0], test.baseRot[0], gunTurnTweak);
                float       sizeR = 0.f;
                t.check(offL < 1.f,
                        testName,
                        va("one weapon: Hand Turn turns the bare hand at the wrist (%.1f deg, %.2f off)",
                           static_cast<double>(turnedBy(p.rot[1], test.baseRot[1])),
                           static_cast<double>(offL)));
                t.check(weaponTurnOk(p.rot[0], test.baseRot[0], gunTurnTweak, 8.f, sizeR),
                        testName,
                        va("one weapon: Gun Turn turns the gun hand (%.1f deg, size %.2f off, %.2f off in its body's frame)",
                           static_cast<double>(turnedBy(p.rot[0], test.baseRot[0])),
                           static_cast<double>(sizeR),
                           static_cast<double>(offR)));
                t.check(near3(p.at[TargetHand], test.base[TargetHand], 0.01f),
                        testName,
                        "the turns keep the hand sent where it was");
                float      sent = 0.f;
                const bool got  = carveobs::view().actors.poseStretch(sub.num, sent);
                t.check(got && za::abs(sent - stretchTest) < 0.005f,
                        testName,
                        va("its kind and class's IK stretch sent with its pose (%s: x%.3f, set x%.2f)",
                           agpose::classTitle(sub.stretchClass),
                           static_cast<double>(sent),
                           static_cast<double>(stretchTest)));
                setPart(keyNow(false), agpose::DazzleExtra, glm::vec3{0.f, dazzleStretchTest, 0.f});
                next();
            }
            break;
        case 8: // the shield's extra IK stretch added to its kind's while it shields
            if (settled(p, 5, 0))
            {
                float       sent = 0.f;
                const bool  got  = carveobs::view().actors.poseStretch(sub.num, sent);
                const float want = stretchTest + dazzleStretchTest;
                t.check(got && za::abs(sent - want) < 0.005f,
                        testName,
                        va("Extra IK Stretch +%.2f on its kind's x%.2f: x%.3f sent (want x%.2f)",
                           static_cast<double>(dazzleStretchTest),
                           static_cast<double>(stretchTest),
                           static_cast<double>(sent),
                           static_cast<double>(want)));
                setPart(keyNow(false), agpose::DazzleExtra, glm::vec3{0.f, 0.45f, 0.f}); // (past the most: the sum clamped)
                next();
            }
            break;
        case 9:
            if (settled(p, 5, 0))
            {
                float      sent = 0.f;
                const bool got  = carveobs::view().actors.poseStretch(sub.num, sent);
                t.check(got && za::abs(sent - agpose::stretchMost) < 0.005f,
                        testName,
                        va("Extra IK Stretch +0.45 on x%.2f: the sum clamped to x%.2f (x%.3f sent)",
                           static_cast<double>(stretchTest),
                           static_cast<double>(agpose::stretchMost),
                           static_cast<double>(sent)));
                agpose::setStretch(0, sub.stretchClass, sub.stretchWas);
                sub.stretchClass = -1;
                zeroKeys(0);
                askSubject(0, 1, 0, 0, 0); // (two revolvers: their own key)
                next();
            }
            break;
        case 10: // two revolvers, shielding with the left one's hand
            if (settled(p, 20, 1))
            {
                test.dualBase   = p.at[TargetHand];
                test.baseRot[0] = p.rot[0];
                test.baseRot[1] = p.rot[1];
                t.check(keyNow(false) == dazzleCode(0, agpose::TwoGuns),
                        testName,
                        "two revolvers shield with the Two Guns key");
                setPart(keyNow(false), agpose::LPos, glm::vec3{0.f, 0.f, 2.f});
                setPart(keyNow(false), agpose::LTurn, dazzledata::turnVector(handTurnTweak));
                setPart(keyNow(true), agpose::RTurn, dazzledata::turnVector(gunTurnTweak));
                setPart(dazzleCode(0, agpose::Gun), agpose::LPos, glm::vec3{5.f, 5.f, 5.f}); // (one weapon's: not this one's)
                next();
            }
            break;
        case 11:
            if (settled(p, 10, 1))
            {
                const glm::vec3 want = test.dualBase + glm::vec3{0.f, 0.f, 2.f};
                t.check(near3(p.at[TargetHand], want, 0.02f),
                        testName,
                        va("two weapons: their own key alone moves the hand (%.3f off)",
                           static_cast<double>(glm::distance(p.at[TargetHand], want))));
                const float offL  = turnOff(p.rot[1], test.baseRot[1], handTurnTweak);
                const float offR  = turnOff(p.rot[0], test.baseRot[0], gunTurnTweak);
                float       sizeL = 0.f, sizeR = 0.f;
                t.check(weaponTurnOk(p.rot[1], test.baseRot[1], handTurnTweak, 10.f, sizeL),
                        testName,
                        va("two weapons: the left hand turned by its Hand Turn (%.1f deg, size %.2f off, %.2f off in its body's frame)",
                           static_cast<double>(turnedBy(p.rot[1], test.baseRot[1])),
                           static_cast<double>(sizeL),
                           static_cast<double>(offL)));
                t.check(weaponTurnOk(p.rot[0], test.baseRot[0], gunTurnTweak, 10.f, sizeR),
                        testName,
                        va("two weapons: the right hand turned by its Gun Turn (%.1f deg, size %.2f off, %.2f off in its body's frame)",
                           static_cast<double>(turnedBy(p.rot[0], test.baseRot[0])),
                           static_cast<double>(sizeR),
                           static_cast<double>(offR)));
                test.posesAt = za::String{vr_agrunt_poses.string ? vr_agrunt_poses.string : ""};
                askSubject(0, 1, WID_NAILPISTOL, 0, 0); // (two nail pistols: the left the same as the right)
                next();
            }
            break;
        case 12:
            if (heldIs(WID_NAILPISTOL, WID_NAILPISTOL, 0, p))
            {
                t.check(p.dual, testName, "weapon: two nail pistols, shielding");
                t.check(listed(sub.weapons[0], WID_REVOLVER) && !listed(sub.weapons[0], WID_ROCKET_LAUNCHER),
                        testName,
                        va("weapon: two weapons' list holds the guns that pair, not big ones (%d)", sub.weapons[0].count));
                askSubject(0, 1, WID_NAILPISTOL, WID_REVOLVER, 0);
                next();
            }
            break;
        case 13:
            if (heldIs(WID_NAILPISTOL, WID_REVOLVER, 0, p))
            {
                t.check(true, testName, "weapon: a nail pistol and a revolver in its left hand");
                askSubject(0, 0, WID_SUPER_SHOTGUN, 0, 1); // (one weapon: a two-handed gun with a bayonet asked for)
                next();
            }
            break;
        case 14:
            if (heldIs(WID_SUPER_SHOTGUN, 0, -1, p))
            {
                const glm::vec3 h = qcSubjectCall("VR_DazzleStudio_Held", 0.f);
                t.check(!p.dual && listed(sub.weapons[0], WID_ROCKET_LAUNCHER),
                        testName,
                        va("weapon: one weapon, a super shotgun; its list holds the big guns too (%d)",
                           sub.weapons[0].count));
                t.check((h.z != 0.f) == sub.bayonetOn,
                        testName,
                        va("weapon: its bayonet as asked (%s)", sub.bayonetOn ? "on" : "none fits"));
                askSubject(0, 0, -1, 0, 1);
                next();
            }
            break;
        case 15:
            if (heldIs(-1, 0, 0, p))
            {
                t.check(true, testName, "weapon: its fists");
                askSubject(0, 0, 0, 0, 1); // (its own shotgun, the bayonet still asked for)
                next();
            }
            break;
        case 16:
            if (heldIs(WID_SHOTGUN, 0, 1, p))
            {
                t.check(true, testName, "weapon: its own shotgun with a bayonet fitted");
                t.check(ZA_STRCMP(test.posesAt.cStr(), vr_agrunt_poses.string ? vr_agrunt_poses.string : "") == 0,
                        testName,
                        "weapon: the changes left the keys as they were");
                const int subject = sub.num;
                removeSubject();
                {
                    const progs::ServerVm vm;
                    t.check(progs::edictAt(subject) == nullptr, testName, "after: the subject gone");
                }
                t.check(vr_agrunt_freeze.value == sub.freezeWas, testName, "after: the armed humanoids as they were");
                const za::String mine{vr_agrunt_poses.string ? vr_agrunt_poses.string : ""};
                restoreKeys();
                t.check(ZA_STRCMP(vr_agrunt_poses.string ? vr_agrunt_poses.string : "", sub.posesWas.cStr()) == 0 &&
                            ZA_STRCMP(mine.cStr(), sub.posesWas.cStr()) != 0,
                        testName,
                        "after: the pose keys put back as they were");
                testVerdict();
            }
            break;
        default:
            testVerdict();
            break;
    }
}

void startTest()
{
    test.tally.reset();
    sub.seat = Cmd_LocalSeat();
    if (!VR_HostsWorld() || !progs::loopbackPlayer(sub.seat))
    {
        test.tally.check(false, testName, "no level loaded");
        test.tally.verdict(testName);
        return;
    }
    saveKeys();
    zeroKeys(0);
    askSubject(0, 0, 0, 0, 0);
    sub.aim   = false; // (its gun at rest: the gun turn's checks measure the key's whole turn, not undone by the aim)
    sub.still = 0;
    test.step = 1;
    test.stepFrames = 0;
}

// ---- vr_rigstudio_test_dazzlesweep [zero] [shots] [clips] [kind N] [set S] [most N] [stretch X] [nudge <class>]
// [noaim]: the shield with every weapon its kind may hold (QC VR_DazzleStudio_WeaponName's lists: one weapon, its
// fists, and every right weapon of a pair, the left the same), each kind and set (the Dazzle Studio's sweep:
// archive/ROUND26.md "dazzle4" .. "dazzle6").
//
// For each: the subject settled shielding fully, then its drawn shielding forearm (the middle of its elbow and its
// hand's grip, and its hand) in its body's space, the hand's miss (sent less drawn), and each held weapon's clearance
// from its drawn head. Checked: the forearm and the hand within sweepSpotMost of where the first weapon of the same
// Dazzle Shield key put them (the weapons that share a key land alike: dazzlerig2; the old sweep's one reference per
// set compared the classes' own keys against each other), every weapon clear of the head, every aiming gun within
// sweepAimMost of its target. Then the class isolation (the grunt, one weapon): a melee key's hand place moves a
// sword's hand alone, a pistol key's gun place a revolver's gun alone, the shotgun after as before them. Lines
// "dazzle4: ..." per weapon, "dzr ..." (4 decimals: Misc/quakevr/dazzlerig_compare.py), "dazzle4 spread: ..." per kind
// and set; verdict "dazzlesweep: N passed, M failed". `zero`: every Dazzle Shield key zero for the run; `stretch X`:
// every key's extra IK stretch X; `nudge <class>`: that agpose class's key (a number) moves its gun hand up
// sweepNudgeUp in every kind (an isolation run to compare lines with); `shots`: a screenshot of each pose class's first
// weapon (Misc/quakevr/dazzle4_strips.py); `clips`: of each weapon in its head; `kind N` / `set S`: that kind / set
// only; `most N`: each kind and set's first N weapons; `noaim`: guns at rest. The keys put back after.

constexpr int sweepItemsMost = 512;
constexpr float sweepSpotMost = 1.5f; // units the forearm's middle and the hand may land off the same key's first weapon's
constexpr float sweepHeadShare  = 0.18f; // a head's radius: its arm's drawn length (shoulder, elbow, grip) times this
constexpr float sweepGirthShare = 0.15f; // a weapon's girth counted at most this share (the engine's agShieldClear)
constexpr float sweepHandShare  = 0.12f; // the weapon's length its hand holds either side of its grip, as share
constexpr int sweepStaleFrames = 40; // frames after a new subject before its drawn arms count (the last one's age out: 36)
constexpr int   sweepRestlessFrames = 360;   // frames after which a pose that never stands still is measured as it is
constexpr float sweepAimMost        = 5.f;   // degrees a gun's drawn line may point off its target while it shields
constexpr float sweepNudgeUp        = 3.f;   // `nudge <class>`: that class's gun hand moved up this much
constexpr float sweepProbeUp        = 3.f;   // the isolation probes' key moves (up)
constexpr float sweepProbeMost      = 0.6f;  // ... units the drawn move may be off it
constexpr float sweepProbeSame      = 0.05f; // ... units the shotgun after may be off its pose before

enum Probe : int
{
    ProbeNone = 0,
    ProbeRef,      // its own shotgun: the reference (shielding hand, gun)
    ProbeMelee,    // a sword, its key as it is
    ProbeMeleeUp,  // its key's hand place up sweepProbeUp: the hand up by it
    ProbePistol,   // a revolver, its key as it is
    ProbePistolUp, // its key's gun place up sweepProbeUp: the gun up by it
    ProbeAfter     // the shotgun again: hand and gun as ProbeRef's (its own key untouched)
};

struct SweepItem
{
    int kind{0};
    int set{0};
    int code{0}; // the right hand's "weapon" code (-1 fists); two weapons: the left the same
    int probe{ProbeNone};
};

struct SweepGroup
{
    bool      haveRef[agpose::NumClasses]{};
    glm::vec3 refF[agpose::NumClasses]{};
    glm::vec3 refH[agpose::NumClasses]{};
    float     worstF{0.f}, worstH{0.f}, leastClear{1e9f};
    char      worstFName[48]{}, leastClearName[48]{};
    int       n{0};
    bool      shotClass[agpose::NumClasses]{}; // (the pose classes shot in this kind and set)
};

struct Sweep
{
    bool           on{false};
    bool           zero{false};
    float          stretch{-1.f};
    bool           shots{false};
    bool           clipShots{false};
    bool           clipped{false};
    int            onlyKind{-1};
    int            onlySet{-1};
    int            nudge{-1};
    float          worstAim{0.f};
    char           worstAimName[96]{};
    int            most{sweepItemsMost};
    SweepItem      items[sweepItemsMost];
    int            count{0};
    int            at{0};
    int            frames{0};
    int            spawnedAt{-1};
    int            shotFrame{-1};
    int            shotsTaken{0};
    int            skipKind{-1};
    SweepGroup     group;
    glm::vec3      refH{0.f}, refG{0.f}, probeH{0.f}, probeG{0.f}; // (the probes': the shotgun's, the probed weapon's)
    bool           haveRef{false}, haveProbe{false};
    glm::vec3      gunAt{0.f}, gunFw{0.f}; // (this weapon's drawn gun, body space)
    bool           haveGun{false};
    testkit::Tally tally;
};
Sweep sweep; // seat-shared (as sub)

void sweepAdd(int kind, int set, int code)
{
    int inGroup = 0;
    for (int i = 0; i < sweep.count; i++)
    {
        inGroup += sweep.items[i].kind == kind && sweep.items[i].set == set ? 1 : 0;
    }
    if ((sweep.onlySet >= 0 && set != sweep.onlySet) || inGroup >= sweep.most)
    {
        return;
    }
    if (sweep.count < sweepItemsMost)
    {
        sweep.items[sweep.count++] = SweepItem{kind, set, code, ProbeNone};
    }
}

void sweepBuild()
{
    sweep.count = 0;
    for (int kind = 0; kind < kindCount; kind++)
    {
        if (sweep.onlyKind >= 0 && kind != sweep.onlyKind)
        {
            continue;
        }
        WeaponList one;
        buildWeapons(one, kind, -1);
        if (one.count == 0)
        {
            continue; // (AD's kinds without AD's data)
        }
        const int own = listed(one, weaponOf(kind)) ? weaponOf(kind) : one.rows[0].code;
        sweepAdd(kind, 0, own);
        for (int i = 0; i < one.count; i++)
        {
            if (one.rows[i].code != own)
            {
                sweepAdd(kind, 0, one.rows[i].code);
            }
        }
        sweepAdd(kind, 0, -1);
        WeaponList pairs;
        buildWeapons(pairs, kind, 0);
        if (pairs.count == 0)
        {
            continue;
        }
        sweepAdd(kind, 1, WID_REVOLVER);
        for (int i = 0; i < pairs.count; i++)
        {
            if (pairs.rows[i].code != WID_REVOLVER)
            {
                sweepAdd(kind, 1, pairs.rows[i].code);
            }
        }
    }
    // (the class isolation: the grunt with its shotgun, a sword, a revolver, its shotgun again)
    WeaponList grunt;
    buildWeapons(grunt, 0, -1);
    constexpr int probes[]     = {ProbeRef, ProbeMelee, ProbeMeleeUp, ProbePistol, ProbePistolUp, ProbeAfter};
    constexpr int probeCodes[] = {WID_SHOTGUN, WID_SWORD, WID_SWORD, WID_REVOLVER, WID_REVOLVER, WID_SHOTGUN};
    if ((sweep.onlyKind < 0 || sweep.onlyKind == 0) && sweep.onlySet <= 0 && sweep.nudge < 0 && listed(grunt, WID_SWORD) &&
        listed(grunt, WID_SHOTGUN) && listed(grunt, WID_REVOLVER) && sweep.count + 6 <= sweepItemsMost)
    {
        for (int i = 0; i < 6; i++)
        {
            sweep.items[sweep.count++] = SweepItem{0, 0, probeCodes[i], probes[i]};
        }
    }
}

// The weapon `propOfs` of the subject names (a field: vr_ag_prop, vr_ag_prop2) as drawn: its clearance from `head` (its
// drawn line's distance less its radius); false: none held or not drawn.
[[nodiscard]] bool weaponClear(edict_t* e, int propOfs, const glm::vec3& head, float hand, float girthMost, float& clear)
{
    if (propOfs < 0)
    {
        return false;
    }
    const int prog = progs::fieldInt(e, propOfs);
    if (prog == 0)
    {
        return false;
    }
    edict_t*  w = PROG_TO_EDICT(prog);
    glm::vec3 at, fw, up, back, front;
    float     radius = 0.f;
    if (!w || !hitreact::drawnWeapon(NUM_FOR_EDICT(w), at, fw, up) || !held::drawnExtent(w, back, front, radius))
    {
        return false;
    }
    const glm::vec3 left = glm::cross(up, fw);
    const glm::vec3 a    = at + fw * back.x + left * back.y + up * back.z;
    const glm::vec3 b    = at + fw * front.x + left * front.y + up * front.z;
    glm::vec3       c{0.f};
    if (!geom::closestOnSegmentOutside(head, a, b, at, hand, c)) // (less what its hand holds: the shielding one is before its eyes)
    {
        return false;
    }
    clear = glm::distance(head, c) - za::min(radius, girthMost);
    return true;
}

void sweepGroupEnd()
{
    SweepGroup& g = sweep.group;
    if (g.n == 0)
    {
        g = SweepGroup{};
        return;
    }
    const SweepItem& it = sweep.items[sweep.at];
    Con_Printf("dazzle4 spread: %s %s: forearm %.2f hand %.2f clear %.2f (%d)\n",
               kindLabels[it.kind],
               it.set ? "dual" : "single",
               static_cast<double>(g.worstF),
               static_cast<double>(g.worstH),
               static_cast<double>(g.leastClear),
               g.n);
    Con_Printf("dazzle4 spread worst: %s; least clear: %s\n", g.worstFName, g.leastClearName);
    g = SweepGroup{};
}

void sweepVerdict()
{
    if (sweep.at < sweep.count)
    {
        sweepGroupEnd();
    }
    sweep.on = false;
    removeSubject();
    restoreKeys();
    sub.aim = true;
    Con_Printf("dazzle6 aim worst: %.2f deg (%s)\n",
               static_cast<double>(sweep.worstAim),
               sweep.worstAimName[0] ? sweep.worstAimName : "none");
    sweep.tally.verdict(sweepName);
}

void sweepNext()
{
    const SweepItem was = sweep.items[sweep.at];
    sweep.at++;
    sweep.frames    = 0;
    sweep.spawnedAt = -1;
    sweep.shotFrame = -1;
    sub.still       = 0;
    if (sweep.at >= sweep.count || sweep.items[sweep.at].kind != was.kind || sweep.items[sweep.at].set != was.set ||
        sweep.items[sweep.at].probe != ProbeNone)
    {
        sweep.at--;
        sweepGroupEnd();
        sweep.at++;
    }
}

// The probes (the class isolation): measured `H` (the shielding hand, body space) and `G` (the gun, body space; haveG).
void sweepProbe(const SweepItem& it, const char* label, const glm::vec3& H, const glm::vec3& G, bool haveG)
{
    testkit::Tally& t     = sweep.tally;
    const auto      moved = [](const glm::vec3& d)
    {
        return za::abs(d.z - sweepProbeUp) < sweepProbeMost && za::abs(d.x) < sweepProbeMost &&
               za::abs(d.y) < sweepProbeMost;
    };
    switch (it.probe)
    {
        case ProbeRef:
            sweep.refH    = H;
            sweep.refG    = G;
            sweep.haveRef = haveG;
            t.check(haveG, sweepName, va("isolation: %s measured (its gun drawn)", label));
            break;
        case ProbeMelee:
        case ProbePistol:
            sweep.probeH    = H;
            sweep.probeG    = G;
            sweep.haveProbe = haveG || it.probe == ProbeMelee;
            t.check(sweep.haveProbe, sweepName, va("isolation: %s measured", label));
            break;
        case ProbeMeleeUp:
        {
            const glm::vec3 d = H - sweep.probeH;
            t.check(sweep.haveProbe && moved(d),
                    sweepName,
                    va("isolation: %s's key (%s) Hand Place up %.1f: its hand moved %.2f %.2f %.2f",
                       label,
                       agpose::classTitle(agpose::classOf(keyNow(false))),
                       static_cast<double>(sweepProbeUp),
                       static_cast<double>(d.x),
                       static_cast<double>(d.y),
                       static_cast<double>(d.z)));
            break;
        }
        case ProbePistolUp:
        {
            // (its gun aimed after, and its arm's reach: the drawn gun follows by part, at least half, straight up)
            const glm::vec3 d  = G - sweep.probeG;
            const bool      up = d.z > 0.5f * sweepProbeUp && za::abs(d.x) < 1.f && za::abs(d.y) < 1.f;
            t.check(sweep.haveProbe && haveG && up,
                    sweepName,
                    va("isolation: %s's key (%s) Gun Place up %.1f: its gun moved %.2f %.2f %.2f",
                       label,
                       agpose::classTitle(agpose::classOf(keyNow(true))),
                       static_cast<double>(sweepProbeUp),
                       static_cast<double>(d.x),
                       static_cast<double>(d.y),
                       static_cast<double>(d.z)));
            break;
        }
        case ProbeAfter:
            t.check(sweep.haveRef && haveG && glm::distance(H, sweep.refH) < sweepProbeSame &&
                        glm::distance(G, sweep.refG) < sweepProbeSame,
                    sweepName,
                    va("isolation: %s after them as before (hand %.3f, gun %.3f off)",
                       label,
                       static_cast<double>(glm::distance(H, sweep.refH)),
                       static_cast<double>(glm::distance(G, sweep.refG))));
            break;
        default:
            break;
    }
}

void sweepMeasure(const Pose& p)
{
    const SweepItem& it   = sweep.items[sweep.at];
    testkit::Tally&  t    = sweep.tally;
    const char*      name = weaponName(sub.weapons[0], it.code);
    sweep.haveGun         = false;
    char label[96];
    q_snprintf(label, sizeof(label), "%s %s %s", kindLabels[it.kind], it.set ? "dual" : "single", name);
    const int             klass = classNow();
    const progs::ServerVm vm;
    edict_t*              e = progs::edictAt(sub.num);
    glm::vec3             sh, el, hd, head;
    if (!e || !hitreact::drawnArm(sub.num, 1, sh, el, hd) || !hitreact::drawnHead(sub.num, head))
    {
        t.check(false, sweepName, va("%s: not drawn", label));
        return;
    }
    const glm::vec3 org{e->v.origin[0], e->v.origin[1], e->v.origin[2]};
    // (the shield's pose: its grip point less the client's head clearance, which turns that hand about its wrist)
    glm::vec3 hp = hd;
    (void)carveobs::view().actors.clearedGrip(sub.num, 1, hp);
    const glm::vec3 F         = toBody((el + hp) * 0.5f, org, p.yaw);
    const glm::vec3 H         = toBody(hp, org, p.yaw);
    const float     miss      = glm::distance(p.at[TargetHand], hd);
    const float     armDrawn  = glm::distance(sh, el) + glm::distance(el, hd);
    const float     headR     = sweepHeadShare * armDrawn;
    const float     handLen   = sweepHandShare * armDrawn;
    float           clear     = 1e9f;
    float           c         = 0.f;
    const float     girthMost = sweepGirthShare * armDrawn;
    if (weaponClear(e, progs::fields().vr_ag_prop, head, handLen, girthMost, c))
    {
        clear = za::min(clear, c - headR);
    }
    if (weaponClear(e, progs::fields().vr_ag_prop2, head, handLen, girthMost, c))
    {
        clear = za::min(clear, c - headR);
    }
    // (the weapons' drawn surfaces, the client's own measure of its head clearance, checked when it has one)
    const float lineClear = clear;
    float       meshClear = 0.f, meshRaw = 0.f;
    const bool  mesh = carveobs::view().actors.shieldHeadClear(sub.num, meshClear, meshRaw);
    if (mesh)
    {
        clear = meshClear;
    }
    sweep.clipped = (mesh && meshRaw < 0.f) || lineClear < 0.f;
    float by      = 1.f;
    (void)carveobs::view().actors.poseStretch(sub.num, by);
    {
        // (the gun hand's weapon aimed at its target while it shields: the angle between its drawn line and its muzzle's
        // line to the point the server aims it at, VR_AGP_ArmsGun's: from its gun along its aim, 200 units (no enemy))
        edict_t*        prop = PROG_TO_EDICT(progs::fieldInt(e, progs::fields().vr_ag_prop));
        glm::vec3       gAt{0.f}, gFw{0.f}, gUp{0.f};
        const glm::vec3 aim = progs::fieldVec(e, progs::fields().vr_ag_aim);
        if (prop && NUM_FOR_EDICT(prop) != 0 && hitreact::drawnWeapon(NUM_FOR_EDICT(prop), gAt, gFw, gUp))
        {
            const glm::vec3 G  = toBody(gAt, org, p.yaw);
            const glm::vec3 Gf = toBody(org + glm::normalize(gFw), org, p.yaw);
            sweep.gunAt        = G;
            sweep.gunFw        = Gf;
            sweep.haveGun      = true;
            float err          = -1.f;
            if (agpose::isGunClass(klass) && glm::length(aim) > 0.5f && it.probe == ProbeNone)
            {
                const glm::vec3 po{prop->v.origin[0], prop->v.origin[1], prop->v.origin[2]};
                const glm::vec3 T   = po + glm::normalize(aim) * 200.25f;
                const glm::vec3 muz = progs::fieldVec(prop, progs::fields().vr_agp_muz);
                const glm::vec3 f = glm::normalize(gFw), u = glm::normalize(gUp - f * glm::dot(gUp, f));
                const glm::vec3 m = gAt + f * muz.x + glm::cross(u, f) * muz.y + u * muz.z;
                err               = glm::degrees(za::acos(za::clamp(glm::dot(f, glm::normalize(T - m)), -1.f, 1.f)));
                if (err > sweep.worstAim)
                {
                    sweep.worstAim = err;
                    q_strlcpy(sweep.worstAimName, label, sizeof(sweep.worstAimName));
                }
                t.check(err <= sweepAimMost,
                        sweepName,
                        va("%s: its gun aimed at its target, %.2f deg off (at most %.0f)",
                           label,
                           static_cast<double>(err),
                           static_cast<double>(sweepAimMost)));
            }
            Con_Printf("dazzle6 gun: %s [%s] at %.2f %.2f %.2f fw %.3f %.3f %.3f aim %.2f\n",
                       label,
                       agpose::classTitle(agpose::classOf(keyNow(true))),
                       static_cast<double>(G.x),
                       static_cast<double>(G.y),
                       static_cast<double>(G.z),
                       static_cast<double>(Gf.x),
                       static_cast<double>(Gf.y),
                       static_cast<double>(Gf.z),
                       static_cast<double>(err));
        }
    }
    if (it.probe != ProbeNone)
    {
        sweepProbe(it, label, H, sweep.gunAt, sweep.haveGun);
        return;
    }
    // (the spread: against the first weapon measured with the same Dazzle Shield key in this kind and set)
    SweepGroup& g        = sweep.group;
    const int   keyClass = za::clamp(agpose::classOf(keyNow(false)), 0, agpose::NumClasses - 1);
    if (!g.haveRef[keyClass])
    {
        g.haveRef[keyClass] = true;
        g.refF[keyClass]    = F;
        g.refH[keyClass]    = H;
    }
    const float offF = glm::distance(F, g.refF[keyClass]), offH = glm::distance(H, g.refH[keyClass]);
    if (offF > g.worstF)
    {
        g.worstF = offF;
        q_strlcpy(g.worstFName, name, sizeof(g.worstFName));
    }
    g.worstH = za::max(g.worstH, offH);
    if (clear < g.leastClear)
    {
        g.leastClear = clear;
        q_strlcpy(g.leastClearName, name, sizeof(g.leastClearName));
    }
    g.n++;
    // (short lines: the console wraps long ones)
    const glm::vec3 T = toBody(p.at[TargetHand], org, p.yaw);
    const glm::vec3 E = toBody(head, org, p.yaw), S = toBody(sh, org, p.yaw);
    Con_Printf("dazzle4 head %.1f %.1f %.1f F-head %.1f %.1f %.1f sh %.1f %.1f %.1f\n",
               static_cast<double>(E.x),
               static_cast<double>(E.y),
               static_cast<double>(E.z),
               static_cast<double>(F.x - E.x),
               static_cast<double>(F.y - E.y),
               static_cast<double>(F.z - E.z),
               static_cast<double>(S.x),
               static_cast<double>(S.y),
               static_cast<double>(S.z));
    Con_Printf("dazzle4: %s\n", label);
    Con_Printf("dazzle4 key: %s\n", agpose::classTitle(keyClass));
    Con_Printf("dazzle4 F %.1f %.1f %.1f (%.2f) H %.1f %.1f %.1f (%.2f)\n",
               static_cast<double>(F.x),
               static_cast<double>(F.y),
               static_cast<double>(F.z),
               static_cast<double>(offF),
               static_cast<double>(H.x),
               static_cast<double>(H.y),
               static_cast<double>(H.z),
               static_cast<double>(offH));
    Con_Printf("dazzle4 T %.1f %.1f %.1f miss %.2f reach %.1f arm %.1f st x%.2f clr %.2f\n",
               static_cast<double>(T.x),
               static_cast<double>(T.y),
               static_cast<double>(T.z),
               static_cast<double>(miss),
               static_cast<double>(glm::distance(sh, p.at[TargetHand])),
               static_cast<double>(armDrawn),
               static_cast<double>(by),
               clear > 1e8f ? 99.0 : static_cast<double>(clear));
    {
        // (the drawn pose to 4 decimals, short lines: two runs compared by dazzlerig_compare.py)
        const glm::vec3 Hd = toBody(hd, org, p.yaw), El = toBody(el, org, p.yaw);
        Con_Printf("dzr E %.4f %.4f %.4f\n", static_cast<double>(El.x), static_cast<double>(El.y), static_cast<double>(El.z));
        Con_Printf("dzr H %.4f %.4f %.4f\n", static_cast<double>(Hd.x), static_cast<double>(Hd.y), static_cast<double>(Hd.z));
        if (sweep.haveGun)
        {
            Con_Printf("dzr G %.4f %.4f %.4f\n",
                       static_cast<double>(sweep.gunAt.x),
                       static_cast<double>(sweep.gunAt.y),
                       static_cast<double>(sweep.gunAt.z));
            Con_Printf("dzr Gf %.5f %.5f %.5f\n",
                       static_cast<double>(sweep.gunFw.x),
                       static_cast<double>(sweep.gunFw.y),
                       static_cast<double>(sweep.gunFw.z));
        }
        if (glm::quat hq; carveobs::view().actors.drawnHandTurn(sub.num, 1, hq))
        {
            Con_Printf("dzr Hq %.5f %.5f %.5f %.5f\n",
                       static_cast<double>(hq.w),
                       static_cast<double>(hq.x),
                       static_cast<double>(hq.y),
                       static_cast<double>(hq.z));
        }
        edict_t* prop2 = progs::fields().vr_ag_prop2 >= 0 ? PROG_TO_EDICT(progs::fieldInt(e, progs::fields().vr_ag_prop2))
                                                          : nullptr;
        glm::vec3 lAt{0.f}, lFw{0.f}, lUp{0.f};
        if (prop2 && NUM_FOR_EDICT(prop2) != 0 && hitreact::drawnWeapon(NUM_FOR_EDICT(prop2), lAt, lFw, lUp))
        {
            const glm::vec3 L = toBody(lAt, org, p.yaw), Lf = toBody(org + glm::normalize(lFw), org, p.yaw);
            const glm::vec3 Lu = toBody(org + glm::normalize(lUp), org, p.yaw);
            Con_Printf("dzr L %.4f %.4f %.4f\n", static_cast<double>(L.x), static_cast<double>(L.y), static_cast<double>(L.z));
            Con_Printf("dzr Lf %.5f %.5f %.5f\n",
                       static_cast<double>(Lf.x),
                       static_cast<double>(Lf.y),
                       static_cast<double>(Lf.z));
            Con_Printf("dzr Lu %.5f %.5f %.5f\n",
                       static_cast<double>(Lu.x),
                       static_cast<double>(Lu.y),
                       static_cast<double>(Lu.z));
        }
    }
    if (glm::vec3 wr; carveobs::view().actors.drawnWrist(sub.num, 1, wr))
    {
        const glm::vec3 El = toBody(el, org, p.yaw), W = toBody(wr, org, p.yaw);
        Con_Printf("dzr W %.4f %.4f %.4f\n", static_cast<double>(W.x), static_cast<double>(W.y), static_cast<double>(W.z));
        Con_Printf("dazzle5 arm: E %.2f %.2f %.2f W %.2f %.2f %.2f\n",
                   static_cast<double>(El.x),
                   static_cast<double>(El.y),
                   static_cast<double>(El.z),
                   static_cast<double>(W.x),
                   static_cast<double>(W.y),
                   static_cast<double>(W.z));
    }
    Con_Printf("dazzle5 clear: mesh %.2f uncorrected %.2f line %.2f\n",
               mesh ? static_cast<double>(meshClear) : 99.0,
               mesh ? static_cast<double>(meshRaw) : 99.0,
               lineClear > 1e8f ? 99.0 : static_cast<double>(lineClear));
    t.check(offF <= sweepSpotMost && offH <= sweepSpotMost,
            sweepName,
            va("%s: the forearm %.2f and the hand %.2f off its key's first weapon's (at most %.1f)",
               label,
               static_cast<double>(offF),
               static_cast<double>(offH),
               static_cast<double>(sweepSpotMost)));
    t.check(clear >= 0.f,
            sweepName,
            va("%s: its weapons clear of its head (%.2f)", label, clear > 1e8f ? 0.0 : static_cast<double>(clear)));
}

void sweepFrame()
{
    if (!sweep.on)
    {
        return;
    }
    if (sweep.at >= sweep.count)
    {
        sweepVerdict();
        return;
    }
    const SweepItem& it = sweep.items[sweep.at];
    if (it.kind == sweep.skipKind)
    {
        sweepNext();
        return;
    }
    if (sweep.frames == 0)
    {
        askSubject(it.kind, it.set, it.code, 0, 0);
        if (it.probe == ProbeMeleeUp || it.probe == ProbePistolUp)
        {
            const bool  gun  = it.probe == ProbePistolUp;
            const int   code = keyNow(gun); // (the same weapon as the item before: the subject there already)
            agpose::Key k    = agpose::value(code);
            k.v[gun ? agpose::RPos : agpose::LPos].z += sweepProbeUp;
            agpose::set(code, k);
        }
    }
    sweep.frames++;
    const Pose p = readPose();
    if (sweep.spawnedAt < 0 && sub.haveKind == it.kind && sub.haveSet == it.set && sub.haveWid == rightCode() &&
        sweep.frames > 1)
    {
        sweep.spawnedAt = sweep.frames;
        if (!sub.num)
        {
            Con_Printf("dazzle4: %s could not be put there: its kind skipped\n", kindLabels[it.kind]);
            sweep.skipKind = it.kind;
            sweepNext();
            return;
        }
    }
    if (sweep.frames > stepFramesMost)
    {
        sweep.tally.check(false,
                          sweepName,
                          va("%s %s weapon %d: timed out (put %d, holds %d, still %d)",
                             kindLabels[it.kind],
                             it.set ? "dual" : "single",
                             it.code,
                             sweep.spawnedAt,
                             sub.haveWid,
                             sub.still));
        sweepNext();
        return;
    }
    if (sweep.shotFrame >= 0)
    {
        if (sweep.frames == sweep.shotFrame + 3)
        {
            Cbuf_AddText("screenshot\n");
            sweep.shotsTaken++;
        }
        if (sweep.frames >= sweep.shotFrame + 6)
        {
            sweepNext();
        }
        return;
    }
    const bool still = settled(p, 20, it.set);
    // (a pose that never stands quite still, the grunt's axe held ready: measured after sweepRestlessFrames, shielding fully)
    const bool restless = sweep.spawnedAt >= 0 && sweep.frames - sweep.spawnedAt > sweepRestlessFrames && p.ok &&
                          p.shieldw > 0.999f && p.shown[TargetElbow] && p.shown[TargetGun];
    if (sweep.spawnedAt < 0 || sweep.frames - sweep.spawnedAt < sweepStaleFrames || !(still || restless))
    {
        return;
    }
    if (!still)
    {
        Con_Printf("dazzle4: (not quite still: measured after %d frames)\n", sweepRestlessFrames);
    }
    sweepMeasure(p);
    const int  klass        = classNow();
    const bool firstOfClass = klass >= 0 && klass < agpose::NumClasses && !sweep.group.shotClass[klass];
    if (firstOfClass)
    {
        sweep.group.shotClass[klass] = true;
    }
    if (((sweep.shots && firstOfClass) || (sweep.clipShots && sweep.clipped)) && it.probe == ProbeNone)
    {
        Con_Printf("dazzle4 shot %d: %s %s %s (%s)\n",
                   sweep.shotsTaken,
                   kindLabels[it.kind],
                   it.set ? "dual" : "single",
                   weaponName(sub.weapons[0], it.code),
                   agpose::classTitle(klass));
        sweep.shotFrame = sweep.frames;
        return;
    }
    sweepNext();
}

void startSweep()
{
    sweep.tally.reset();
    sweep.zero      = false;
    sweep.haveRef   = false;
    sweep.haveProbe = false;
    sweep.stretch   = -1.f;
    sweep.shots     = false;
    sweep.clipShots = false;
    sweep.clipped   = false;
    sweep.onlyKind  = -1;
    sweep.onlySet   = -1;
    sweep.nudge     = -1;
    sweep.most      = sweepItemsMost;
    sub.aim         = true; // (the subject's gun aimed at you, as a dazzled enemy firing; `noaim`: held at rest)
    for (int i = 1; i < Cmd_Argc(); i++)
    {
        const char* w    = Cmd_Argv(i);
        const bool  more = i + 1 < Cmd_Argc();
        sub.aim          = sub.aim && ZA_STRCMP(w, "noaim") != 0;
        sweep.zero       = sweep.zero || !ZA_STRCMP(w, "zero");
        sweep.shots      = sweep.shots || !ZA_STRCMP(w, "shots");
        sweep.clipShots  = sweep.clipShots || !ZA_STRCMP(w, "clips");
        if (more && !ZA_STRCMP(w, "set"))
        {
            sweep.onlySet = Q_atoi(Cmd_Argv(i + 1));
        }
        if (more && !ZA_STRCMP(w, "most"))
        {
            sweep.most = za::max(1, Q_atoi(Cmd_Argv(i + 1)));
        }
        if (more && !ZA_STRCMP(w, "kind"))
        {
            sweep.onlyKind = Q_atoi(Cmd_Argv(i + 1));
        }
        if (more && !ZA_STRCMP(w, "stretch"))
        {
            sweep.stretch = za::clamp(static_cast<float>(Q_atof(Cmd_Argv(i + 1))), 0.f, agpose::dazzleStretchMost);
        }
        if (more && !ZA_STRCMP(w, "nudge"))
        {
            const int c = Q_atoi(Cmd_Argv(i + 1));
            sweep.nudge = agpose::isClass(c) ? agpose::dazzleClass(c) : -1;
        }
    }
    sweep.worstAim        = 0.f;
    sweep.worstAimName[0] = 0;
    sub.seat              = Cmd_LocalSeat();
    if (!VR_HostsWorld() || !progs::loopbackPlayer(sub.seat))
    {
        sweep.tally.check(false, sweepName, "no level loaded");
        sweep.tally.verdict(sweepName);
        return;
    }
    saveKeys();
    if (sweep.zero)
    {
        zeroKeys(-1);
    }
    if (sweep.stretch >= 0.f || sweep.nudge >= 0)
    {
        for (int k = 0; k < agpose::numKinds; k++)
        {
            for (const int c : dazzleKeyClasses)
            {
                agpose::Key key = agpose::value(dazzleCode(k, c));
                if (sweep.stretch >= 0.f)
                {
                    key.v[agpose::DazzleExtra].y = sweep.stretch;
                }
                if (c == sweep.nudge)
                {
                    key.v[agpose::RPos].z += sweepNudgeUp;
                }
                agpose::set(dazzleCode(k, c), key);
            }
        }
        if (sweep.nudge >= 0)
        {
            Con_Printf("dazzle6: the %s key's gun hand nudged up %.1f\n",
                       agpose::classTitle(sweep.nudge),
                       static_cast<double>(sweepNudgeUp));
        }
    }
    sweepBuild();
    if (sweep.count == 0)
    {
        sweep.tally.check(false, sweepName, "no weapons listed (no level loaded?)");
        sweep.on = true;
        sweep.at = sweep.count;
        sweepVerdict();
        return;
    }
    sweep.on         = true;
    sweep.at         = 0;
    sweep.frames     = 0;
    sweep.spawnedAt  = -1;
    sweep.shotFrame  = -1;
    sweep.shotsTaken = 0;
    sweep.skipKind   = -1;
    sweep.group      = SweepGroup{};
    sub.still        = 0;
    Con_Printf("dazzle4: %d weapons to sweep%s\n", sweep.count, sweep.zero ? " (no keys)" : "");
}

void dazzletestTest_f()
{
    if (test.step != 0 || sweep.on)
    {
        Con_Printf("rigstudio_dazzle: a Dazzle Shield test is running already\n");
        return;
    }
    startTest();
}

void sweep_f()
{
    if (test.step != 0 || sweep.on)
    {
        Con_Printf("dazzlesweep: a Dazzle Shield test is running already\n");
        return;
    }
    startSweep();
}

} // namespace

void init()
{
    Cmd_AddCommand("vr_rigstudio_test_dazzle", dazzletestTest_f);
    Cmd_AddCommand("vr_rigstudio_test_dazzlesweep", sweep_f);
}

void frame(bool signedOn)
{
    if (test.step == 0 && !sweep.on)
    {
        return;
    }
    keepSubject(signedOn);
    testFrame();
    sweepFrame();
}

void shutdown()
{
    test.step = 0;
    sweep.on  = false;
    removeSubject();
    restoreKeys();
}

} // namespace qvr::dazzletest
#endif
