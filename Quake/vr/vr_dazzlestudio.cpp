// vr_dazzlestudio.cpp -- the Dazzle Studio (vr_dazzlestudio.hpp; his words 2026-11-28, item 14: "An imgui-based dazzle
// studio with gizmos would be the best option here"): the flashlight dazzle's shield pose tweaked per armed humanoid kind
// (vr_dazzledata.hpp) in an ImGui window over flat-screen play (vr_dazzlestudio [open|close|toggle|test]; Debug > Tools >
// Dazzle Studio; Tunables > Flashlight Dazzle).
//
// Its subject: an armed humanoid of the kind picked (vr_dazzlestudio_kind) put ahead of you (QC VR_DazzleStudio_Spawn, on
// the studios' shared VR_StudioSubject: the Armour Studio's), holding its own weapon (the single set) or two revolvers (the
// dual set, vr_dazzlestudio_dual), held in its shield pose by .vr_ag_dazzle_hold (frozen at full, or its hand rising and
// falling: vr_dazzlestudio_live), every armed humanoid held still meanwhile (vr_agrunt_freeze, put back on closing). The
// right-button drag turns it (vr_dazzlestudio_turn), as the Armour Studio's.
//
// The edits go straight into dazzledata's table, which QC's pose reads every frame (dazzletweak): the subject, and every
// dazzled humanoid of the kind, show them at once. The shared gizmo (vr_gizmo.hpp, as the Reload Studio's and the Armour
// Studio's) sits on the target picked (its dot clicked, or keys 1 2 3): the shielding hand (moves its offset; with two
// weapons, E turns the left weapon in it), the elbow (moves its way) or the gun hand (moves it away). Sliders for every
// value, the forearm's twist among them. Save writes quakevr/data/dazzle.txt; Revert reads it again.
//
// Input as the other ImGui tools': while it is open ImGui has the keys and the mouse (vr_imgui.cpp); flat screen only;
// never with another ImGui tool open (it closes when one opens).

#include "vr_dazzlestudio.hpp"

#include "vr_agpose.hpp"
#include "vr_armourstudio.hpp"
#include "vr_cvars.hpp"
#include "vr_dazzledata.hpp"
#include "vr_engine.hpp"
#include "vr_geom.hpp"
#include "vr_gizmo.hpp"
#include "vr_held.hpp"
#include "vr_hitreact.hpp"
#include "vr_imgui.hpp"
#include "vr_progs.hpp"
#include "vr_reloadstudio.hpp"
#include "vr_rigstudio.hpp"
#include "vr_testkit.hpp"
#include "vr_waveeditor.hpp"
#include "vr_weapon_ids.h"
#include "vr_weaponstudio.hpp"

#include "thirdparty/imgui/imgui.h"

#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Acos.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"
#include "vr_api.h"

#include <glm/gtc/quaternion.hpp>

#include <SDL.h>

#include <stdio.h>
#include <stdlib.h>

extern "C" int VR_IsActive(void);

namespace qvr::dazzlestudio
{

namespace
{

using dazzledata::Tweak;

constexpr const char* testName = "dazzlestudio";
constexpr const char* testFile = "data/dazzle_studiotest.txt";
constexpr int testStepFrames = 900; // frames a test step may wait for its condition (a safety net: FAIL "timed out")
constexpr float poleUnits = 8.f;    // the elbow's handle: units dragged for 1 of its way's offset
constexpr float livePeriod = 3.f;   // seconds of the live pose's rise and fall
constexpr float degPerPixel = 0.5f; // the right-button drag's turn

enum Target : int
{
    TargetHand,
    TargetElbow,
    TargetGun,
    TargetCount
};
constexpr const char* targetLabels[TargetCount] = {"Hand", "Elbow", "Gun Arm"};

// What the subject shows now (world).
struct Pose
{
    bool ok{false};
    float yaw{0.f};
    float shieldw{0.f};
    bool dual{false};
    glm::vec3 at[TargetCount]{glm::vec3{0.f}, glm::vec3{0.f}, glm::vec3{0.f}}; // the hand sent, its elbow drawn, the gun hand drawn
    bool shown[TargetCount]{false, false, false};
    glm::quat rot[2]{glm::quat{1.f, 0.f, 0.f, 0.f}, glm::quat{1.f, 0.f, 0.f, 0.f}}; // each hand's drawn turn (model space: 0 right, 1 left)
};

// A weapon the subject may hold (QC VR_DazzleStudio_WeaponName): its "weapon" code and name.
struct WeaponRow
{
    int code{0};
    char name[48]{};
};
constexpr int weaponRowsMost = 64;
constexpr int weaponCodeFirstExtra = 101; // QC's VR_AG_CODE_SHADOWAXE .. VR_AG_CODE_ADMELEE + 10: AD's upgrades, melee kinds
constexpr int weaponCodeLastExtra = 120;

// The weapons one hand may hold (0 the right hand, 1 the left: two weapons), for a kind and what it pairs `with`.
struct WeaponList
{
    WeaponRow rows[weaponRowsMost];
    int count{0};
    int kind{-1};
    int with{-2};
};

struct Window
{
    bool open{false};
    bool askClose{false};
    int target{TargetHand};
    bool rotate{false};
    // The subject.
    int subject{0};
    int subjectKind{-1};
    int subjectDual{-1};
    char subjectMap[64]{};
    int subjectWid{0}, subjectWid2{0}, subjectBayonet{-1}; // (the weapons it was put there with: changed, put there again)
    bool bayonetOn{false};                                 // (a bayonet fitted on its gun: QC VR_DazzleStudio_Bayonet's)
    WeaponList weapons[2];                                 // (the right hand's choices, the left's: two weapons)
    bool froze{false};
    float freezeWas{0.f};
    // The gizmo's drag, the turn's.
    gizmo::Handle h, h0;
    gizmo::Projection view;
    bool dragging{false};
    bool turning{false};
    int part{-1}, hover{-1};
    glm::vec2 start{0.f}, last{0.f};
    glm::vec3 planeStart{0.f};
    glm::vec3 axes0[3]{glm::vec3{1.f, 0.f, 0.f}, glm::vec3{0.f, 1.f, 0.f}, glm::vec3{0.f, 0.f, 1.f}};
    Tweak t0;
    dazzledata::GunTweak g0; // (the gun hand's as the drag began)
    float aimWas{1.f};       // (the test's: vr_dazzlestudio_aim put back)
    float sweep{0.f};
    // The test.
    int step{0};
    int stepFrames{0};
    int still{0};
    bool shots{false}; // (test shots: screenshots on the way)
    int shotAt{0};
    char fileWas[64]{};
    glm::vec3 prev[TargetCount]{glm::vec3{0.f}, glm::vec3{0.f}, glm::vec3{0.f}}; // last frame's (settled)
    glm::vec3 base[TargetCount]{glm::vec3{0.f}, glm::vec3{0.f}, glm::vec3{0.f}}; // with no tweaks
    glm::vec3 dualBase{0.f};
    glm::quat baseRot[2]{glm::quat{1.f, 0.f, 0.f, 0.f}, glm::quat{1.f, 0.f, 0.f, 0.f}}; // the hands' turns with no tweaks
    glm::quat prevRot[2]{glm::quat{1.f, 0.f, 0.f, 0.f}, glm::quat{1.f, 0.f, 0.f, 0.f}}; // last frame's
    float stretchWas{1.f};
    bool melee{false}; // (the subject holds a melee weapon: its melee set edited; each frame, keepSubject)
    int stretchClass{-1}; // (the test's IK stretch change, put back by testVerdict; -1 none)
    int revAt{0};         // (the data's revision before the weapon changes)
    testkit::Tally tally;
};
Window win; // seat-shared: one debug tool's window (as the Armour Studio)

[[nodiscard]] int kindNow()
{
    return za::clamp(static_cast<int>(vr_dazzlestudio_kind.value), 0, dazzledata::kindCount - 1);
}

[[nodiscard]] int setNow()
{
    return vr_dazzlestudio_dual.value != 0.f ? 1 : 0;
}

// The set edited: the subject holding a melee weapon its melee set (win.melee; his words 2026-11-30 route 3), else the
// ranged one.
[[nodiscard]] Tweak& cur()
{
    return win.melee ? dazzledata::meleeAt(kindNow(), setNow()) : dazzledata::at(kindNow(), setNow());
}

// Its own weapon (the single set's), as the dazzle test's kinds hold.
[[nodiscard]] int weaponOf(int kind)
{
    return kind == 0 ? WID_SHOTGUN : kind == 1 ? WID_NAILGUN : kind == 5 ? WID_ADCROSSBOW : WID_SWORD;
}

// Its body's axes (forward, left, up) by its yaw.
void bodyAxes(float yawDeg, glm::vec3 out[3])
{
    const float y = yawDeg * (3.14159265f / 180.f);
    out[0] = glm::vec3{za::cos(y), za::sin(y), 0.f};
    out[1] = glm::vec3{-za::sin(y), za::cos(y), 0.f};
    out[2] = glm::vec3{0.f, 0.f, 1.f};
}

[[nodiscard]] glm::vec3 toWorld(float yawDeg, const glm::vec3& l)
{
    glm::vec3 a[3];
    bodyAxes(yawDeg, a);
    return a[0] * l.x + a[1] * l.y + a[2] * l.z;
}

// The turn `v` (pitch, yaw, roll as QC's makevectors reads them) after a turn of `a` radians about its frame's axis `axis`.
[[nodiscard]] glm::vec3 turnAfter(const glm::vec3& v, int axis, float a)
{
    glm::vec3 e{0.f};
    e[axis] = 1.f;
    const glm::mat3 r = glm::mat3_cast(glm::angleAxis(a, e));
    glm::vec3 out;
    held::anglesFromAxes(r * held::axesFromAngles(&v[0], true), &out[0], true);
    return out;
}

// A QC call with the player as self (the studios' spawners).
void spawnCall(int kind, int wid, int wid2)
{
    if(!sv.active)
    {
        return;
    }
    const progs::ServerVm vm;
    const func_t fn = progs::findFunction("VR_DazzleStudio_Spawn");
    edict_t* player = progs::playerEdict();
    if(!fn || !player)
    {
        win.subject = 0;
        return;
    }
    pr_global_struct->time = qcvm->time;
    pr_global_struct->self = EDICT_TO_PROG(player);
    G_FLOAT(OFS_PARM0) = static_cast<float>(kind);
    G_FLOAT(OFS_PARM1) = za::clamp(vr_dazzlestudio_ahead.value, 24.f, 256.f);
    G_FLOAT(OFS_PARM2) = static_cast<float>(wid);
    G_FLOAT(OFS_PARM3) = static_cast<float>(wid2);
    PR_ExecuteProgram(fn);
    edict_t* made = PROG_TO_EDICT(G_INT(OFS_RETURN));
    win.subject = made && made != sv.qcvm.edicts ? NUM_FOR_EDICT(made) : 0;
}

void removeSubject()
{
    if(win.subject || win.subjectKind >= 0)
    {
        spawnCall(-1, 0, 0);
    }
    win.subject = 0;
    win.subjectKind = -1;
    win.subjectDual = -1;
}

// ---- The subject's weapons (his words 2026-11-29: "the ability to change the wielded weapon by the current subject"):
// vr_dazzlestudio_weapon (the right hand's "weapon" code; 0 its own, two weapons a revolver; -1 its fists), _weapon2 (two
// weapons: the left's; 0 the same as the right), _bayonet. Changed, it is put there again holding them; the set edited
// stays the one picked (one weapon or two), the saved poses untouched. ------------------------------------------------

[[nodiscard]] int rightCode()
{
    const int c = static_cast<int>(vr_dazzlestudio_weapon.value);
    if(setNow())
    {
        return c > 0 ? c : WID_REVOLVER;
    }
    return c > 0 ? c : c < 0 ? -1 : weaponOf(kindNow());
}

[[nodiscard]] int leftCode()
{
    if(!setNow())
    {
        return 0;
    }
    const int c = static_cast<int>(vr_dazzlestudio_weapon2.value);
    return c > 0 ? c : rightCode();
}

[[nodiscard]] int bayonetWanted()
{
    return !setNow() && vr_dazzlestudio_bayonet.value != 0.f ? 1 : 0;
}

// The weapons a hand of `kind` may hold, `with` as QC VR_DazzleStudio_WeaponName's (-1 any, 0 one that pairs, a code: one
// that pairs with it); kept until those change or the subject is put there again.
void buildWeapons(WeaponList& l, int kind, int with)
{
    if(l.kind == kind && l.with == with)
    {
        return;
    }
    l.kind = kind;
    l.with = with;
    l.count = 0;
    if(!sv.active)
    {
        return;
    }
    const progs::ServerVm vm;
    const func_t fn = progs::findFunction("VR_DazzleStudio_WeaponName");
    if(!fn)
    {
        return;
    }
    const auto add = [&](int code) {
        if(l.count >= weaponRowsMost)
        {
            return;
        }
        G_FLOAT(OFS_PARM0) = static_cast<float>(kind);
        G_FLOAT(OFS_PARM1) = static_cast<float>(code);
        G_FLOAT(OFS_PARM2) = static_cast<float>(with);
        PR_ExecuteProgram(fn);
        const char* name = PR_GetString(G_INT(OFS_RETURN));
        if(name && name[0])
        {
            l.rows[l.count].code = code;
            q_strlcpy(l.rows[l.count].name, name, sizeof(l.rows[l.count].name));
            l.count++;
        }
    };
    for(int c = 1; c <= WID_LAST; c++)
    {
        add(c);
    }
    for(int c = weaponCodeFirstExtra; c <= weaponCodeLastExtra; c++)
    {
        add(c);
    }
}

[[nodiscard]] const char* weaponName(const WeaponList& l, int code)
{
    if(code < 0)
    {
        return "Fists";
    }
    for(int i = 0; i < l.count; i++)
    {
        if(l.rows[i].code == code)
        {
            return l.rows[i].name;
        }
    }
    return va("weapon %d", code);
}

[[nodiscard]] bool listed(const WeaponList& l, int code)
{
    for(int i = 0; i < l.count; i++)
    {
        if(l.rows[i].code == code)
        {
            return true;
        }
    }
    return false;
}

// The lists for the kind and set now; a pick neither hand may hold now (another kind, the other set) back to its default.
void checkWeapons()
{
    const int kind = kindNow();
    const int set = setNow();
    buildWeapons(win.weapons[0], kind, set ? 0 : -1);
    const int w = static_cast<int>(vr_dazzlestudio_weapon.value);
    if((w > 0 && !listed(win.weapons[0], w)) || (w < 0 && set))
    {
        Cvar_SetValueQuick(&vr_dazzlestudio_weapon, 0.f);
    }
    if(set)
    {
        buildWeapons(win.weapons[1], kind, rightCode());
        const int w2 = static_cast<int>(vr_dazzlestudio_weapon2.value);
        if(w2 > 0 && !listed(win.weapons[1], w2))
        {
            Cvar_SetValueQuick(&vr_dazzlestudio_weapon2, 0.f);
        }
    }
}

// QC VR_DazzleStudio_Bayonet / _Held on the subject.
[[nodiscard]] glm::vec3 qcSubjectCall(const char* name, float arg)
{
    if(!sv.active)
    {
        return glm::vec3{-2.f, 0.f, 0.f};
    }
    const progs::ServerVm vm;
    const func_t fn = progs::findFunction(name);
    if(!fn)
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
    const int kind = kindNow();
    const int dual = setNow();
    win.weapons[0].kind = win.weapons[1].kind = -1; // (what it may hold read again: another level, AD's data)
    checkWeapons();
    const int wid = rightCode(), wid2 = leftCode();
    spawnCall(kind, wid, wid2);
    win.subjectKind = kind;
    win.subjectDual = dual;
    win.subjectWid = wid;
    win.subjectWid2 = wid2;
    win.subjectBayonet = bayonetWanted();
    win.bayonetOn = win.subject && qcSubjectCall("VR_DazzleStudio_Bayonet", static_cast<float>(win.subjectBayonet)).x != 0.f;
    q_strlcpy(win.subjectMap, sv.name, sizeof(win.subjectMap));
    Con_Printf("dazzlestudio: %s (%s%s%s%s) %s\n", dazzledata::kindLabel(kind), weaponName(win.weapons[0], wid),
        dual ? " and " : "", dual ? weaponName(win.weapons[1], wid2) : "", win.bayonetOn ? ", a bayonet on it" : "",
        win.subject ? "put ahead of you" : "could not be put there (AD's kinds need AD's data)");
}

[[nodiscard]] Pose readPose()
{
    Pose p;
    if(!win.subject || !sv.active)
    {
        return p;
    }
    {
        const progs::ServerVm vm;
        edict_t* e = progs::edictAt(win.subject);
        if(!e)
        {
            return p;
        }
        p.ok = true;
        p.yaw = e->v.angles[1];
        const progs::FieldOffsets& f = progs::fields();
        p.shieldw = progs::fieldFloatOr(e, f.vr_ag_shieldw, 0.f);
        p.dual = f.vr_ag_prop2 >= 0 && progs::fieldInt(e, f.vr_ag_prop2) != 0;
        p.at[TargetHand] = progs::fieldVec(e, f.vr_ag_shield_at);
        p.shown[TargetHand] = p.shieldw > 0.01f;
    }
    glm::vec3 sh, el, hd;
    if(hitreact::drawnArm(win.subject, 1, sh, el, hd))
    {
        p.at[TargetElbow] = el;
        p.shown[TargetElbow] = true;
    }
    if(hitreact::drawnArm(win.subject, 0, sh, el, hd))
    {
        p.at[TargetGun] = hd;
        p.shown[TargetGun] = true;
    }
    for(int side = 0; side < 2; side++)
    {
        (void)hitreact::drawnHandTurn(win.subject, side, p.rot[side]);
    }
    return p;
}

// Each frame while open: the subject there (a new one for a new kind or set, or a new map), facing you as turned, held in
// its shield pose.
[[nodiscard]] int classNow(); // (below)

void keepSubject()
{
    const bool ready = sv.active && cls.signon == SIGNONS && progs::localPlayer() != nullptr;
    if(!ready)
    {
        win.subject = 0;
        win.subjectKind = -1;
        return;
    }
    if(!win.froze)
    {
        win.froze = true;
        win.freezeWas = vr_agrunt_freeze.value;
        Cvar_SetValueQuick(&vr_agrunt_freeze, 1.f);
    }
    const bool gone = win.subject && [] {
        const progs::ServerVm vm;
        return progs::edictAt(win.subject) == nullptr;
    }();
    checkWeapons();
    if(win.subjectKind != kindNow() || win.subjectDual != setNow() || gone || ZA_STRCMP(win.subjectMap, sv.name) != 0 ||
       win.subjectWid != rightCode() || win.subjectWid2 != leftCode() || win.subjectBayonet != bayonetWanted())
    {
        spawnSubject();
    }
    if(!win.subject)
    {
        return;
    }
    const progs::ServerVm vm;
    edict_t* e = progs::edictAt(win.subject);
    const edict_t* player = progs::playerEdict();
    if(!e || !player)
    {
        return;
    }
    const float dx = player->v.origin[0] - e->v.origin[0], dy = player->v.origin[1] - e->v.origin[1];
    e->v.angles[1] = za::atan2(dy, dx) * (180.f / 3.14159265f) + vr_dazzlestudio_turn.value;
    e->v.takedamage = DAMAGE_NO;
    float hold = 1.f;
    if(vr_dazzlestudio_live.value != 0.f)
    {
        const double t = qcvm->time / static_cast<double>(livePeriod);
        const float ph = static_cast<float>(t - static_cast<double>(static_cast<long long>(t)));
        hold = za::max(0.001f, 1.f - za::abs(2.f * ph - 1.f));
    }
    progs::setFieldFloat(e, progs::fields().vr_ag_dazzle_hold, hold);
    // (vr_dazzlestudio_aim: its gun aimed at your eyes, as a dazzled enemy firing holds it; dazzle6. QC's VR_AGP_ArmsGun
    // aims along it from its gun; a melee weapon or its fists: none)
    glm::vec3 aim{0.f};
    edict_t* prop = progs::fields().vr_ag_prop >= 0 ? PROG_TO_EDICT(progs::fieldInt(e, progs::fields().vr_ag_prop)) : nullptr;
    if(vr_dazzlestudio_aim.value != 0.f && prop && prop != qcvm->edicts && agpose::isGunClass(classNow()))
    {
        const glm::vec3 eye{player->v.origin[0], player->v.origin[1], player->v.origin[2] + player->v.view_ofs[2]};
        const glm::vec3 from{prop->v.origin[0], prop->v.origin[1], prop->v.origin[2]};
        aim = glm::length(eye - from) > 1.f ? glm::normalize(eye - from) : glm::vec3{0.f};
    }
    progs::setFieldVec(e, progs::fields().vr_ag_aim, aim);
}

void edited()
{
    if(win.melee && !dazzledata::meleeOwn(kindNow(), setNow()))
    {
        dazzledata::setMeleeOwn(kindNow(), setNow(), true); // (its first edit: from now on its own, seeded from the ranged one)
    }
    dazzledata::touched();
}

// ---- The gizmo on the target picked -----------------------------------------------------------------------------------

[[nodiscard]] bool rotateOk()
{
    return win.target == TargetHand || win.target == TargetGun;
}

// ---- The IK stretch of the subject's kind and pose class (agpose::stretch, vr_agrunt_ik_stretch) ----------------------

// Its pose kind (agpose's: AD's two knights share "AD Knight").
[[nodiscard]] int poseKindOf(int kind)
{
    return za::min(kind, agpose::numKinds - 1);
}

// The subject's pose class now (QC VR_AGK_Class on it and its weapon: its pose category; two revolvers Two Guns).
[[nodiscard]] int classNow()
{
    const int fallback = setNow() ? agpose::TwoGuns : agpose::Gun;
    if(!win.subject || !sv.active)
    {
        return fallback;
    }
    const progs::ServerVm vm;
    edict_t* e = progs::edictAt(win.subject);
    const func_t fn = progs::findFunction("VR_AGK_Class");
    const int propOfs = progs::fields().vr_ag_prop;
    if(!e || !fn || propOfs < 0)
    {
        return fallback;
    }
    pr_global_struct->time = qcvm->time;
    G_INT(OFS_PARM0) = EDICT_TO_PROG(e);
    G_INT(OFS_PARM1) = progs::fieldInt(e, propOfs);
    PR_ExecuteProgram(fn);
    const int klass = static_cast<int>(G_FLOAT(OFS_RETURN));
    return agpose::isClass(klass) ? klass : fallback;
}

// A melee pose class: its kind's melee dazzle set (the native pose's test, vr_builtins_agpose.inc, the same).
[[nodiscard]] bool isMeleeClass(int klass)
{
    return klass == agpose::Melee || klass == agpose::Melee2 || klass == agpose::TwoMelee || klass == agpose::Pole ||
           klass == agpose::Saw;
}

// The gun hand's tweak edited: its kind's, the subject's weapon class's (dazzle6: each class held its own way).
[[nodiscard]] dazzledata::GunTweak& gunNow()
{
    return dazzledata::gunAt(kindNow(), dazzledata::gunClassOf(classNow()));
}

void placeGizmo(const Pose& p)
{
    win.h.shown = false;
    if(!p.ok || !p.shown[win.target])
    {
        return;
    }
    win.h.centre = p.at[win.target];
    bodyAxes(p.yaw, win.h.axis);
    const bool rot = win.rotate && rotateOk();
    win.h.move = !rot;
    win.h.rot = rot;
    win.h.scale = false;
    gizmo::place(win.h, win.view, 60.f);
}

// The table's change for the drag to `m` (from its start: the tweak as it began plus the move or turn since).
void dragTo(const glm::vec2& m)
{
    Tweak& t = cur();
    const gizmo::Handle& h = win.h0;
    if(h.move)
    {
        glm::vec3 world{0.f};
        if(win.part <= 2)
        {
            world = gizmo::axisMoveExact(h, win.view, win.part, win.start, m);
        }
        else
        {
            const glm::vec3 n = win.part >= 4 ? h.axis[win.part - 4] : win.view.fwd;
            glm::vec3 hit;
            if(!win.view.rayPlane(m, h.centre, n, hit))
            {
                return;
            }
            world = hit - win.planeStart;
        }
        const glm::vec3 l{glm::dot(world, win.axes0[0]), glm::dot(world, win.axes0[1]), glm::dot(world, win.axes0[2])};
        if(win.target == TargetHand)
        {
            t.hand = win.t0.hand + l;
        }
        else if(win.target == TargetElbow)
        {
            t.elbow = win.t0.elbow + l / poleUnits;
        }
        else
        {
            gunNow().off = win.g0.off + l;
        }
    }
    else if(win.part <= 2)
    {
        win.sweep += gizmo::ringSweepExact(h, win.view, h.axis[win.part], win.last, m);
        if(win.target == TargetGun)
        {
            gunNow().turn = turnAfter(win.g0.turn, win.part, win.sweep);
        }
        else
        {
            t.handTurn = turnAfter(win.t0.handTurn, win.part, win.sweep);
        }
    }
    win.last = m;
    edited();
}

// The right-button drag: the subject turned (not over the window, nor while the handle drags).
void turnFrame(const ImGuiIO& io)
{
    if(win.turning && !ImGui::IsMouseDown(ImGuiMouseButton_Right))
    {
        win.turning = false;
    }
    else if(!win.turning && !win.dragging && !io.WantCaptureMouse && ImGui::IsMouseClicked(ImGuiMouseButton_Right))
    {
        win.turning = true;
        return;
    }
    if(win.turning && io.MouseDelta.x != 0.f)
    {
        float turn = vr_dazzlestudio_turn.value - io.MouseDelta.x * degPerPixel;
        turn = turn > 180.f ? turn - 360.f : turn < -180.f ? turn + 360.f : turn;
        Cvar_SetValueQuick(&vr_dazzlestudio_turn, turn);
    }
}

void gizmoFrame()
{
    ImGuiIO& io = ImGui::GetIO();
    turnFrame(io);
    win.view = gizmo::refdefProjection(io.DisplaySize.x, io.DisplaySize.y);
    if(!io.WantTextInput && !io.KeyCtrl && !io.KeyAlt)
    {
        constexpr ImGuiKey targetKeys[TargetCount] = {ImGuiKey_1, ImGuiKey_2, ImGuiKey_3};
        for(int i = 0; i < TargetCount; i++)
        {
            win.target = ImGui::IsKeyPressed(targetKeys[i], false) && !win.dragging ? i : win.target;
        }
        win.rotate = ImGui::IsKeyPressed(ImGuiKey_W, false) ? false : ImGui::IsKeyPressed(ImGuiKey_E, false) ? true : win.rotate;
    }
    const Pose p = readPose();
    placeGizmo(p);
    const glm::vec2 m{io.MousePos.x, io.MousePos.y};
    if(win.dragging)
    {
        if(!ImGui::IsMouseDown(ImGuiMouseButton_Left) || !p.ok)
        {
            win.dragging = false;
        }
        else if(m != win.last)
        {
            dragTo(m);
        }
    }
    const bool overUi = io.WantCaptureMouse && !win.dragging;
    win.hover = win.dragging ? win.part : (overUi || !win.h.shown) ? -1 : gizmo::hit(win.h, win.view, m);
    ImDrawList* dl = ImGui::GetBackgroundDrawList();
    // The targets' dots: the one picked white, a click on another picks it.
    int dotHover = -1;
    for(int i = 0; i < TargetCount; i++)
    {
        glm::vec2 s;
        if(!p.ok || !p.shown[i] || !win.view.project(p.at[i], s))
        {
            continue;
        }
        const bool near = !overUi && win.hover < 0 && glm::distance(s, m) < 9.f;
        dotHover = near ? i : dotHover;
        const ImU32 col = i == win.target ? IM_COL32(255, 255, 255, 255) : near ? IM_COL32(255, 230, 120, 255) : IM_COL32(255, 170, 60, 220);
        dl->AddCircleFilled(ImVec2(s.x, s.y), i == win.target ? 4.f : 5.5f, col);
        dl->AddText(ImVec2(s.x + 8.f, s.y - 7.f), col, targetLabels[i]);
    }
    if(!win.dragging && dotHover >= 0 && ImGui::IsMouseClicked(ImGuiMouseButton_Left))
    {
        win.target = dotHover;
        return;
    }
    if(!win.dragging && win.hover >= 0 && ImGui::IsMouseClicked(ImGuiMouseButton_Left))
    {
        win.dragging = true;
        win.part = win.hover;
        win.start = win.last = m;
        win.h0 = win.h;
        win.sweep = 0.f;
        win.t0 = cur();
        win.g0 = gunNow();
        for(int i = 0; i < 3; i++)
        {
            win.axes0[i] = win.h.axis[i];
        }
        const glm::vec3 n = win.part >= 4 && win.part <= 6 ? win.h.axis[win.part - 4] : win.view.fwd;
        if(!win.view.rayPlane(m, win.h.centre, n, win.planeStart))
        {
            win.planeStart = win.h.centre;
        }
    }
    if(win.h.shown)
    {
        gizmo::draw(win.h, win.view, dl, win.hover);
    }
}

// ---- The window --------------------------------------------------------------------------------------------------

bool editVec(const char* label, glm::vec3& v, float speed, const char* tip)
{
    const bool c = ImGui::DragFloat3(label, &v[0], speed, -360.f, 360.f, "%.2f");
    if(ImGui::IsItemHovered())
    {
        ImGui::SetTooltip("%s", tip);
    }
    if(c)
    {
        edited();
    }
    return c;
}

// A hand's weapon picker (0 the right hand, 1 the left: two weapons): a list with its default first (its own weapon / a
// revolver / the same as the right), the fists (one weapon), then every weapon that kind may hold there; < > step through.
void weaponPicker(int hand)
{
    const WeaponList& l = win.weapons[hand];
    cvar_t& cv = hand ? vr_dazzlestudio_weapon2 : vr_dazzlestudio_weapon;
    const int now = static_cast<int>(cv.value);
    int choices[weaponRowsMost + 2];
    int n = 0;
    choices[n++] = 0;
    if(hand == 0 && !setNow())
    {
        choices[n++] = -1;
    }
    for(int i = 0; i < l.count; i++)
    {
        choices[n++] = l.rows[i].code;
    }
    int at = 0;
    for(int i = 0; i < n; i++)
    {
        at = choices[i] == now ? i : at;
    }
    const auto label = [&](int code) -> const char* {
        if(code != 0)
        {
            return weaponName(l, code);
        }
        return hand ? va("Same as the right (%s)", weaponName(l, rightCode()))
                    : va("Default (%s)", weaponName(l, setNow() ? WID_REVOLVER : weaponOf(kindNow())));
    };
    int pick = at;
    ImGui::PushID(hand);
    if(ImGui::ArrowButton("##prev", ImGuiDir_Left))
    {
        pick = (at + n - 1) % n;
    }
    ImGui::SameLine();
    if(ImGui::ArrowButton("##next", ImGuiDir_Right))
    {
        pick = (at + 1) % n;
    }
    ImGui::SameLine();
    ImGui::SetNextItemWidth(220.f);
    if(ImGui::BeginCombo(hand ? "Left Weapon" : setNow() ? "Right Weapon" : "Weapon", label(choices[at])))
    {
        for(int i = 0; i < n; i++)
        {
            if(ImGui::Selectable(label(choices[i]), i == at))
            {
                pick = i;
            }
        }
        ImGui::EndCombo();
    }
    if(ImGui::IsItemHovered())
    {
        ImGui::SetTooltip("The subject's %s weapon (put there again holding it). Only the look changes: the set edited stays "
                          "the one picked above, and nothing saved changes.", hand ? "left hand's" : "wielded");
    }
    ImGui::PopID();
    if(pick != at)
    {
        Cvar_SetValueQuick(&cv, static_cast<float>(choices[pick]));
    }
}

void drawWindow(const Pose& p)
{
    // (narrow, at the right: the subject stands in the middle of the view)
    const ImVec2 display = ImGui::GetIO().DisplaySize;
    ImGui::SetNextWindowSize(ImVec2(380.f, za::min(680.f, display.y - 30.f)), ImGuiCond_FirstUseEver);
    ImGui::SetNextWindowPos(ImVec2(display.x - 390.f, 15.f), ImGuiCond_FirstUseEver);
    bool keep = true;
    const bool shown = ImGui::Begin("Dazzle Studio", &keep, ImGuiWindowFlags_NoSavedSettings);
    if(!keep)
    {
        win.askClose = true;
    }
    if(shown)
    {
        const char* kinds[dazzledata::kindCount];
        for(int i = 0; i < dazzledata::kindCount; i++)
        {
            kinds[i] = dazzledata::kindLabel(i);
        }
        int kind = kindNow();
        ImGui::SetNextItemWidth(200.f);
        if(ImGui::Combo("Kind", &kind, kinds, dazzledata::kindCount))
        {
            Cvar_SetValueQuick(&vr_dazzlestudio_kind, static_cast<float>(kind));
        }
        int set = setNow();
        if(ImGui::RadioButton("One Weapon", set == 0))
        {
            Cvar_SetValueQuick(&vr_dazzlestudio_dual, 0.f);
        }
        ImGui::SameLine();
        if(ImGui::RadioButton("Two Weapons (Dual Wielding)", set == 1))
        {
            Cvar_SetValueQuick(&vr_dazzlestudio_dual, 1.f);
        }
        weaponPicker(0);
        if(set)
        {
            weaponPicker(1);
        }
        else
        {
            bool bay = vr_dazzlestudio_bayonet.value != 0.f;
            if(ImGui::Checkbox("Bayonet", &bay))
            {
                Cvar_SetValueQuick(&vr_dazzlestudio_bayonet, bay ? 1.f : 0.f);
            }
            if(bay && !win.bayonetOn && win.subject)
            {
                ImGui::SameLine();
                ImGui::TextDisabled("(none fits this weapon)");
            }
        }
        // (the set edited follows the weapon picked: a melee weapon its kind's melee set, his words 2026-11-30 route 3)
        if(win.melee)
        {
            const bool own = dazzledata::meleeOwn(kindNow(), setNow());
            ImGui::TextColored(ImVec4(1.f, 0.8f, 0.4f, 1.f), own ? "Editing the MELEE set (its own)" :
                                                                   "Editing the MELEE set (the ranged one's until edited)");
            if(own)
            {
                ImGui::SameLine();
                if(ImGui::SmallButton("Follow Ranged"))
                {
                    dazzledata::setMeleeOwn(kindNow(), setNow(), false);
                }
                if(ImGui::IsItemHovered())
                {
                    ImGui::SetTooltip("Drop this melee set: melee weapons use the ranged set again (Save to keep it so)");
                }
            }
        }
        else
        {
            ImGui::TextDisabled("Editing the ranged set (pick a melee weapon to edit the melee set)");
        }
        const bool live = vr_dazzlestudio_live.value != 0.f;
        if(ImGui::RadioButton("Frozen", !live))
        {
            Cvar_SetValueQuick(&vr_dazzlestudio_live, 0.f);
        }
        ImGui::SameLine();
        if(ImGui::RadioButton("Live (Rise and Fall)", live))
        {
            Cvar_SetValueQuick(&vr_dazzlestudio_live, 1.f);
        }
        float turn = vr_dazzlestudio_turn.value;
        ImGui::SetNextItemWidth(200.f);
        if(ImGui::SliderFloat("Subject Turn", &turn, -180.f, 180.f, "%.0f deg"))
        {
            Cvar_SetValueQuick(&vr_dazzlestudio_turn, turn);
        }
        if(ImGui::IsItemHovered())
        {
            ImGui::SetTooltip("Or drag with the right mouse button over the view");
        }
        if(p.ok)
        {
            ImGui::Text("Subject: %s, shield %.0f%%%s", dazzledata::kindLabel(kindNow()), p.shieldw * 100.f,
                setNow() == 1 && !p.dual ? " (its second revolver not in hand yet)" : "");
        }
        else
        {
            ImGui::TextColored(ImVec4(1.f, 0.6f, 0.4f, 1.f), "No subject (a level needed; AD's kinds need AD's data)");
        }
        const bool unsaved = dazzledata::revision() != dazzledata::savedRevision();
        if(ImGui::Button("Save"))
        {
            Con_Printf("dazzlestudio: %s %s\n", dazzledata::filePath(), dazzledata::save() ? "written" : "COULD NOT BE WRITTEN");
        }
        ImGui::SameLine();
        if(ImGui::Button("Revert"))
        {
            (void)dazzledata::load();
        }
        ImGui::SameLine();
        if(ImGui::Button("Reset This Set"))
        {
            cur() = Tweak{};
            edited();
        }
        ImGui::SameLine();
        if(ImGui::Button("Copy to Other Set"))
        {
            (win.melee ? dazzledata::meleeAt(kindNow(), 1 - setNow()) : dazzledata::at(kindNow(), 1 - setNow())) = cur();
            if(win.melee)
            {
                dazzledata::setMeleeOwn(kindNow(), 1 - setNow(), true);
            }
            edited();
        }
        ImGui::SameLine();
        ImGui::TextColored(unsaved ? ImVec4(1.f, 0.8f, 0.3f, 1.f) : ImVec4(0.6f, 0.9f, 0.6f, 1.f), unsaved ? "unsaved" : "saved");
        ImGui::SeparatorText("Gizmo (click a dot, or 1 2 3; W move, E turn)");
        for(int i = 0; i < TargetCount; i++)
        {
            if(i)
            {
                ImGui::SameLine();
            }
            if(ImGui::RadioButton(targetLabels[i], win.target == i))
            {
                win.target = i;
            }
        }
        if(ImGui::RadioButton("Move", !win.rotate || !rotateOk()))
        {
            win.rotate = false;
        }
        ImGui::SameLine();
        ImGui::BeginDisabled(!rotateOk());
        if(ImGui::RadioButton("Turn (Hand or Gun Arm)", win.rotate && rotateOk()))
        {
            win.rotate = true;
        }
        ImGui::EndDisabled();
        Tweak& t = cur();
        ImGui::SeparatorText("Shielding Hand (Off Hand)");
        editVec("Offset", t.hand, 0.05f, "Its grip moved from the base pose: forward, left, up in its body (units)");
        editVec("Hand Turn", t.handTurn, 0.25f,
            "The shielding hand turned about its grip (pitch, yaw, roll in its body's frame; degrees). One weapon: the bare "
            "hand turned at the wrist (sent to every client with the pose). Two weapons: the left weapon turned in that hand");
        ImGui::SeparatorText("Elbow and Forearm");
        editVec("Elbow Way", t.elbow, 0.01f, "Added to its elbow's way ('0.3 1 -0.45': out to its side, down a little; forward, left, up)");
        if(ImGui::DragFloat("Forearm Twist", &t.twist, 0.25f, -180.f, 180.f, "%.1f deg"))
        {
            edited();
        }
        if(ImGui::IsItemHovered())
        {
            ImGui::SetTooltip("The elbow turned about the line from its shoulder to its hand: the forearm rolled across its face");
        }
        {
            // (the gun hand's tweak is its weapon class's: dazzle6)
            dazzledata::GunTweak& g = gunNow();
            ImGui::SeparatorText(va("Gun Arm (%s: this weapon class only)", dazzledata::gunClassLabel(dazzledata::gunClassOf(classNow()))));
            editVec("Moved Away", g.off, 0.05f,
                "The gun hand moved while it shields: forward, left, up in its body (units; times the shield's share). Each "
                "weapon class (pistol, rifle, heavy, melee, fists, two guns, two melee) has its own");
            ImGui::Text("Amount %.1f units", glm::length(g.off));
            editVec("Gun Turn", g.turn, 0.25f,
                "The gun hand (its weapon) turned about its grip while it shields (pitch, yaw, roll in its body's frame; degrees; "
                "times the shield's share). Two weapons: the right one. Aiming (vr_agrunt_dazzle_gunaim) its weapon is turned "
                "back onto its target after: only the roll about the aim line shows");
            if(ImGui::Button("Reset This Class's Gun Arm"))
            {
                g = dazzledata::GunTweak{};
                edited();
            }
            ImGui::SameLine();
            bool aims = vr_dazzlestudio_aim.value != 0.f;
            if(ImGui::Checkbox("Subject Aims", &aims))
            {
                Cvar_SetValueQuick(&vr_dazzlestudio_aim, aims ? 1.f : 0.f);
            }
            if(ImGui::IsItemHovered())
            {
                ImGui::SetTooltip("The subject aims its gun at you, as a dazzled enemy firing does (its gun hand turned to "
                                  "you, vr_agrunt_dazzle_gunaim); off: its gun held at rest");
            }
        }
        // The arm IK's stretch of this kind and its weapon's pose class: every pose of it, not only the shield's.
        ImGui::SeparatorText("IK Stretch (this kind, every pose)");
        const int pk = poseKindOf(kindNow());
        const int klass = classNow();
        float by = agpose::stretch(pk, klass);
        ImGui::SetNextItemWidth(160.f);
        if(ImGui::SliderFloat(va("%s##stretch", agpose::classTitle(klass)), &by, 1.f, agpose::stretchMost, "x%.2f"))
        {
            agpose::setStretch(pk, klass, by);
        }
        if(ImGui::IsItemHovered())
        {
            ImGui::SetTooltip("How far its arms may lengthen to put a hand on its goal (1: none), for this kind holding this "
                              "class of weapon, in every pose (aiming, swinging, reloading, shielding). Kept in "
                              "vr_agrunt_ik_stretch (your config), the same value as the Pose Studio's and Combat > Armed "
                              "Grunts > IK Stretch. Shipped x%.2f.", static_cast<double>(agpose::shippedStretch(pk, klass)));
        }
        ImGui::SameLine();
        if(ImGui::Button("Every Class"))
        {
            for(const int c : agpose::classOrder)
            {
                agpose::setStretch(pk, c, by);
            }
        }
        if(ImGui::IsItemHovered())
        {
            ImGui::SetTooltip("This value for every weapon class of this kind (fists, guns, melee weapons)");
        }
        ImGui::SameLine();
        if(ImGui::Button("Shipped"))
        {
            agpose::setStretch(pk, klass, agpose::shippedStretch(pk, klass));
        }
        if(pk != kindNow())
        {
            ImGui::TextDisabled("(AD's Death Guard and Crossbow Knight share one: AD Knight)");
        }
        // The dazzle's own IK stretch (his words 2026-11-29: "add IK stretch specifically for the dazzle pose, on top of the
        // existing IK stretch"): this set's, in dazzle.txt, added only while it shields.
        ImGui::SeparatorText("Dazzle IK Stretch (this set, the shield only)");
        ImGui::SetNextItemWidth(160.f);
        if(ImGui::SliderFloat("Extra##dzstretch", &t.stretch, 0.f, Tweak::stretchMost, "+%.2f"))
        {
            t.stretch = za::clamp(t.stretch, 0.f, Tweak::stretchMost);
            edited();
        }
        if(ImGui::IsItemHovered())
        {
            ImGui::SetTooltip("Added to the IK stretch above while it shields (times the shield's share), for this kind and "
                              "set only: hands placed past its reach get there. The sum is at most x%.2f. Saved in dazzle.txt.",
                static_cast<double>(agpose::stretchMost));
        }
        ImGui::SameLine();
        ImGui::Text("shielding x%.2f", static_cast<double>(za::min(za::max(1.f, by) + t.stretch, za::max(by, agpose::stretchMost))));
        ImGui::SeparatorText("");
        ImGui::TextWrapped("Every armed humanoid of this kind dazzled by a flashlight takes these at once (the server's pose: "
                           "every client sees it). Dual wielders shield only with Tunables > Flashlight Dazzle > Dual "
                           "Wielders Shield on; the studio's subject always does.");
    }
    ImGui::End();
}

void openWindow()
{
    if(win.open)
    {
        return;
    }
    if(VR_IsActive())
    {
        Con_Printf("dazzlestudio: the Dazzle Studio is flat-screen only (start the game with -flatscreenmode)\n");
        return;
    }
    if(rigstudio::active() || waveeditor::shown() || waveeditor::holds() || weaponstudio::active() || armourstudio::windowOpen() ||
       reloadstudio::open())
    {
        Con_Printf("dazzlestudio: close the other ImGui tool first\n");
        return;
    }
    if(!imgui::ensure())
    {
        Con_Printf("dazzlestudio: ImGui could not be started\n");
        return;
    }
    win.open = true;
    win.askClose = false;
    Key_ClearStates();
    key_dest = key_game;
    m_state = m_none;
    Con_Printf("dazzlestudio: window open -- vr_dazzlestudio toggles it, its X closes it\n");
}

void closeWindow()
{
    if(!win.open)
    {
        return;
    }
    win.open = false;
    win.askClose = false;
    win.dragging = false;
    win.turning = false;
    removeSubject();
    if(win.froze && vr_agrunt_freeze.value != 0.f)
    {
        Cvar_SetValueQuick(&vr_agrunt_freeze, win.freezeWas); // (only while still frozen, as the Armour Studio's)
    }
    win.froze = false;
    imgui::want(false);
    IN_Activate();
    Con_Printf("dazzlestudio: window closed (the armed humanoids free again: vr_agrunt_freeze %g)\n", vr_agrunt_freeze.value);
}

// ---- The test (vr_dazzlestudio test; a level loaded, flat screen): the window opens on a frozen shotgun grunt shielding;
// zero tweaks; a hand tweak moves the hand sent by exactly its offset; the gun hand and the elbow follow theirs; the gizmo's
// math; saved to a test file, cleared, read back; cleared again: the pose as with no tweaks, exactly; the dual set on two
// revolvers apart from the single set; closed: the subject gone, the humanoids free. ------------------------------------

void testVerdict()
{
    if(win.stretchClass >= 0)
    {
        agpose::setStretch(0, win.stretchClass, win.stretchWas); // (the grunt's IK stretch as it was, even on a failure)
        win.stretchClass = -1;
    }
    Cvar_SetValueQuick(&vr_dazzlestudio_dual, 0.f);
    Cvar_SetValueQuick(&vr_dazzlestudio_weapon, 0.f);
    Cvar_SetValueQuick(&vr_dazzlestudio_weapon2, 0.f);
    Cvar_SetValueQuick(&vr_dazzlestudio_bayonet, 0.f);
    Cvar_SetValueQuick(&vr_dazzlestudio_aim, win.aimWas);
    Cvar_Set("vr_dazzle_file", win.fileWas);
    (void)dazzledata::load();
    win.step = 0;
    closeWindow();
    win.tally.verdict(testName);
}

// The subject shielding fully and drawn (with two weapons: both in hand), the same for `frames` frames in a row (the drawn
// arms settled).
[[nodiscard]] bool settled(const Pose& p, int frames, int set)
{
    const bool ok = p.ok && p.shieldw > 0.999f && p.shown[TargetElbow] && p.shown[TargetGun] && (set == 0 || p.dual);
    bool same = ok;
    for(int i = 0; i < TargetCount; i++)
    {
        same = same && glm::distance(p.at[i], win.prev[i]) < 0.005f;
        win.prev[i] = p.at[i];
    }
    for(int side = 0; side < 2; side++)
    {
        same = same && za::abs(glm::dot(p.rot[side], win.prevRot[side])) > 0.99999f; // (the hands' turns eased in too)
        win.prevRot[side] = p.rot[side];
    }
    win.still = same ? win.still + 1 : 0;
    return ok && win.still >= frames;
}

// `vr_dazzlestudio test shots`: a screenshot of the window and the gizmo on target `target` (his review), then on once it
// is taken (a few frames).
[[nodiscard]] bool shot(int target, bool rotate)
{
    if(!win.shots)
    {
        return true;
    }
    if(win.shotAt == 0)
    {
        win.target = target;
        win.rotate = rotate;
        win.shotAt = win.stepFrames;
        return false;
    }
    if(win.stepFrames == win.shotAt + 3)
    {
        Cbuf_AddText("screenshot\n"); // (the gizmo moved there and drawn first)
    }
    if(win.stepFrames < win.shotAt + 8)
    {
        return false;
    }
    win.shotAt = 0;
    return true;
}

[[nodiscard]] bool near3(const glm::vec3& a, const glm::vec3& b, float within)
{
    return glm::distance(a, b) < within;
}

// Degrees between a hand's turn since `base` (model space, on the left: its body's frame) and the tweak's turn `pyr`.
[[nodiscard]] float turnOff(const glm::quat& now, const glm::quat& base, const glm::vec3& pyr)
{
    const glm::quat d = glm::normalize(now * glm::inverse(base));
    const float c = za::min(1.f, za::abs(glm::dot(d, dazzledata::turnQuat(pyr))));
    return 2.f * za::acos(c) * (180.f / 3.14159265f);
}

// Degrees a hand turned since `base`.
[[nodiscard]] float turnedBy(const glm::quat& now, const glm::quat& base)
{
    return turnOff(now, base, glm::vec3{0.f});
}

// A weapon's turn (the gun hand's, two weapons' left one) is laid on its frame before the aim's torso turn (QC turns the
// targets with the chest), so it turns in the chest's frame: its axis carried by that turn, its size not. Its size off
// (degrees), and whether it is within `axisMost` of the tweak's whole.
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

void testFrame()
{
    if(win.step == 0)
    {
        return;
    }
    testkit::Tally& t = win.tally;
    win.stepFrames++;
    const Pose p = readPose();
    const auto next = [&]() {
        win.step++;
        win.stepFrames = 0;
        win.still = 0;
    };
    if(win.stepFrames > testStepFrames)
    {
        t.check(false, testName, va("timed out at step %d (subject %d, shield %.2f, drawn %d %d, dual %d)", win.step, win.subject,
            p.shieldw, p.shown[TargetElbow], p.shown[TargetGun], p.dual));
        testVerdict();
        return;
    }
    constexpr glm::vec3 handTweak{3.f, -2.f, 1.f};
    constexpr glm::vec3 handTurnTweak{10.f, 25.f, 0.f}; // (pitch, yaw, roll)
    constexpr glm::vec3 gunTurnTweak{0.f, -15.f, 20.f};
    constexpr float stretchTest = 1.37f;
    constexpr float dazzleStretchTest = 0.08f;
    switch(win.step)
    {
        case 1: // a frozen shotgun grunt, zero tweaks: shielding, settled
            if(settled(p, 20, 0) && shot(TargetHand, false))
            {
                t.check(win.open && imgui::wanted(), testName, "the window open, ImGui wanted");
                t.check(vr_agrunt_freeze.value != 0.f, testName, "the armed humanoids held still");
                for(int i = 0; i < TargetCount; i++)
                {
                    win.base[i] = p.at[i];
                }
                win.baseRot[0] = p.rot[0];
                win.baseRot[1] = p.rot[1];
                Con_Printf("dazzlestudio: base hand %.2f %.2f %.2f, elbow %.2f %.2f %.2f, gun hand %.2f %.2f %.2f\n", p.at[0].x,
                    p.at[0].y, p.at[0].z, p.at[1].x, p.at[1].y, p.at[1].z, p.at[2].x, p.at[2].y, p.at[2].z);
                cur().hand = handTweak;
                edited();
                next();
            }
            break;
        case 2: // the hand sent moved by exactly its offset (its body's frame)
            if(settled(p, 10, 0))
            {
                const glm::vec3 want = win.base[TargetHand] + toWorld(p.yaw, handTweak);
                const glm::vec3 d = p.at[TargetHand] - win.base[TargetHand];
                t.check(near3(p.at[TargetHand], want, 0.02f), testName,
                    va("the hand moved by its offset (moved %.3f %.3f %.3f, %.3f off)", d.x, d.y, d.z, glm::distance(p.at[TargetHand], want)));
                Con_Printf("dazzlestudio: hand tweak 3 -2 1: moved %.3f (wanted %.3f), %.4f off\n", glm::length(d),
                    glm::length(handTweak), glm::distance(p.at[TargetHand], want));
                cur().hand = glm::vec3{0.f};
                gunNow().off = glm::vec3{0.f, -4.f, 0.f};
                edited();
                next();
            }
            break;
        case 3: // the gun hand moved away (to its right), the shield's hand back
            if(settled(p, 10, 0) && shot(TargetGun, false))
            {
                const glm::vec3 d = p.at[TargetGun] - win.base[TargetGun];
                const float right = -glm::dot(d, toWorld(p.yaw, glm::vec3{0.f, 1.f, 0.f}));
                t.check(right > 2.f, testName, va("the gun hand moved away to its right (%.2f units of 4)", right));
                t.check(near3(p.at[TargetHand], win.base[TargetHand], 0.01f), testName, "the shield's hand back with its offset zero");
                Con_Printf("dazzlestudio: gun tweak 0 -4 0: the gun hand %.2f to its right\n", right);
                gunNow().off = glm::vec3{0.f};
                cur().elbow = glm::vec3{0.f, 0.f, -1.f};
                edited();
                next();
            }
            break;
        case 4: // the elbow lower
            if(settled(p, 10, 0) && shot(TargetElbow, false))
            {
                const float down = win.base[TargetElbow].z - p.at[TargetElbow].z;
                t.check(down > 1.f, testName, va("the elbow lower by its way's tweak (%.2f units)", down));
                Con_Printf("dazzlestudio: elbow tweak 0 0 -1: the elbow %.2f lower\n", down);
                cur().elbow = glm::vec3{0.f};
                cur().twist = 40.f;
                edited();
                next();
            }
            break;
        case 5: // the forearm twisted: the elbow elsewhere, the hand where it was
            if(settled(p, 10, 0))
            {
                const float moved = glm::distance(p.at[TargetElbow], win.base[TargetElbow]);
                t.check(moved > 1.f, testName, va("the forearm's twist moves the elbow (%.2f units)", moved));
                t.check(near3(p.at[TargetHand], win.base[TargetHand], 0.01f), testName, "the twist keeps the hand where it was");
                Con_Printf("dazzlestudio: twist 40: the elbow %.2f away\n", moved);
                // The gizmo's math: a world move along its body's axes is its offset's; a turn there and back.
                const glm::vec3 r0{10.f, 20.f, 30.f};
                const glm::vec3 r1 = turnAfter(turnAfter(r0, 2, 0.5f), 2, -0.5f);
                t.check(glm::distance(r0, r1) < 0.05f, testName, "the gizmo's turn there and back");
                const glm::vec3 r2 = turnAfter(glm::vec3{0.f}, 2, 0.5f);
                t.check(za::abs(r2.y - 28.6479f) < 0.05f && za::abs(r2.x) < 0.01f && za::abs(r2.z) < 0.01f, testName,
                    va("a turn about up is a yaw (%.2f %.2f %.2f)", r2.x, r2.y, r2.z));
                // Saved, cleared, read back.
                cur().hand = handTweak;
                cur().handTurn = glm::vec3{5.f, -6.f, 7.f};
                dazzledata::gunAt(3, dazzledata::GunTwo).off = glm::vec3{1.f, 2.f, 3.f};
                dazzledata::gunAt(3, dazzledata::GunTwo).turn = glm::vec3{-8.f, 9.f, 10.f};
                dazzledata::gunAt(3, dazzledata::GunPistol).off = glm::vec3{4.f, 0.f, 0.f}; // (dazzle6: per class)
                edited();
                t.check(dazzledata::save(), testName, "saved (the test's file)");
                dazzledata::clear();
                t.check(cur().zero(), testName, "cleared");
                const bool read = dazzledata::load();
                t.check(read && near3(cur().hand, handTweak, 1e-4f) && za::abs(cur().twist - 40.f) < 1e-4f &&
                            near3(cur().handTurn, glm::vec3{5.f, -6.f, 7.f}, 1e-4f) &&
                            near3(dazzledata::gunAt(3, dazzledata::GunTwo).off, glm::vec3{1.f, 2.f, 3.f}, 1e-4f) &&
                            near3(dazzledata::gunAt(3, dazzledata::GunTwo).turn, glm::vec3{-8.f, 9.f, 10.f}, 1e-4f) && dazzledata::at(3, 0).zero(),
                    testName, "read back from the file (the hand and gun turns too)");
                // (dazzle6: each weapon class's gun hand its own: the pistol's read back, the rifle's and the fists' untouched)
                t.check(near3(dazzledata::gunAt(3, dazzledata::GunPistol).off, glm::vec3{4.f, 0.f, 0.f}, 1e-4f) &&
                            dazzledata::gunAt(3, dazzledata::GunRifle).zero() && dazzledata::gunAt(3, dazzledata::GunFists).zero() &&
                            dazzledata::gunClassOf(agpose::Pistol) == dazzledata::GunPistol &&
                            dazzledata::gunClassOf(agpose::Gun) == dazzledata::GunRifle &&
                            dazzledata::gunClassOf(agpose::Launcher) == dazzledata::GunHeavy &&
                            dazzledata::gunClassOf(agpose::Fists) == dazzledata::GunFists,
                    testName, "the gun hand's tweak per weapon class (the pistol's alone)");
                dazzledata::clear();
                next();
            }
            break;
        case 6: // no tweaks again: the pose as with none, exactly
            if(settled(p, 20, 0))
            {
                t.check(near3(p.at[TargetHand], win.base[TargetHand], 0.001f), testName,
                    va("no tweaks: the hand as before (%.4f off)", glm::distance(p.at[TargetHand], win.base[TargetHand])));
                t.check(near3(p.at[TargetElbow], win.base[TargetElbow], 0.01f) && near3(p.at[TargetGun], win.base[TargetGun], 0.01f),
                    testName, va("no tweaks: the arms as before (elbow %.4f, gun hand %.4f off)", glm::distance(p.at[TargetElbow],
                        win.base[TargetElbow]), glm::distance(p.at[TargetGun], win.base[TargetGun])));
                const float r0 = turnedBy(p.rot[0], win.baseRot[0]), r1 = turnedBy(p.rot[1], win.baseRot[1]);
                t.check(r0 < 0.05f && r1 < 0.05f, testName, va("no tweaks: both hands turned as before (%.3f, %.3f deg)", r0, r1));
                // One weapon: the bare shielding hand turned at the wrist, the gun hand's weapon turned; its kind's IK
                // stretch for its class changed.
                cur().handTurn = handTurnTweak;
                gunNow().turn = gunTurnTweak;
                edited();
                win.stretchClass = classNow();
                win.stretchWas = agpose::stretch(0, win.stretchClass);
                agpose::setStretch(0, win.stretchClass, stretchTest);
                next();
            }
            break;
        case 7: // both hands turned by their tweaks (the pose message's turn, as a remote client draws it); the stretch sent
            if(settled(p, 10, 0) && shot(TargetGun, true))
            {
                const float offL = turnOff(p.rot[1], win.baseRot[1], handTurnTweak);
                const float offR = turnOff(p.rot[0], win.baseRot[0], gunTurnTweak);
                float sizeR = 0.f;
                t.check(offL < 1.f, testName, va("one weapon: the bare hand turned at the wrist by its hand turn (%.1f deg, %.2f off)",
                                                 turnedBy(p.rot[1], win.baseRot[1]), offL));
                t.check(weaponTurnOk(p.rot[0], win.baseRot[0], gunTurnTweak, 8.f, sizeR), testName,
                    va("one weapon: the gun hand turned by its gun turn (%.1f deg, size %.2f off, %.2f off in its body's frame)",
                        turnedBy(p.rot[0], win.baseRot[0]), sizeR, offR));
                t.check(near3(p.at[TargetHand], win.base[TargetHand], 0.01f), testName, "the turns keep the hand sent where it was");
                float sent = 0.f;
                const bool got = hitreact::poseStretch(win.subject, sent);
                t.check(got && za::abs(sent - stretchTest) < 0.005f, testName,
                    va("its kind and class's IK stretch sent with its pose (%s: x%.3f, set x%.2f)", agpose::classTitle(win.stretchClass),
                        static_cast<double>(sent), static_cast<double>(stretchTest)));
                Con_Printf("dazzlestudio: one weapon: hand turn off %.2f, gun turn off %.2f deg; stretch sent x%.3f\n", offL, offR, sent);
                cur().stretch = dazzleStretchTest; // (the dazzle's own stretch on top of its kind's)
                edited();
                next();
            }
            break;
        case 8: // the dazzle's own IK stretch added to its kind's while it shields
            if(settled(p, 5, 0))
            {
                float sent = 0.f;
                const bool got = hitreact::poseStretch(win.subject, sent);
                const float want = stretchTest + dazzleStretchTest;
                t.check(got && za::abs(sent - want) < 0.005f, testName,
                    va("the dazzle stretch +%.2f on its kind's x%.2f: x%.3f sent (want x%.2f)", static_cast<double>(dazzleStretchTest),
                        static_cast<double>(stretchTest), static_cast<double>(sent), static_cast<double>(want)));
                cur().stretch = 0.45f; // (past the most: the sum clamped to agpose::stretchMost)
                edited();
                next();
            }
            break;
        case 9:
            if(settled(p, 5, 0))
            {
                float sent = 0.f;
                const bool got = hitreact::poseStretch(win.subject, sent);
                t.check(got && za::abs(sent - agpose::stretchMost) < 0.005f, testName,
                    va("the dazzle stretch +0.45 on x%.2f: the sum clamped to x%.2f (x%.3f sent)", static_cast<double>(stretchTest),
                        static_cast<double>(agpose::stretchMost), static_cast<double>(sent)));
                const bool saved = dazzledata::save();
                dazzledata::clear();
                const bool loaded = dazzledata::load();
                t.check(saved && loaded && za::abs(cur().stretch - 0.45f) < 0.0001f, testName,
                    va("the dazzle stretch saved and read back (%.3f)", static_cast<double>(cur().stretch)));
                Con_Printf("dazzlestudio: dazzle stretch sent x%.3f (its kind's x%.2f + 0.45, clamped)\n", sent, static_cast<double>(stretchTest));
                agpose::setStretch(0, win.stretchClass, win.stretchWas);
                win.stretchClass = -1;
                dazzledata::clear();
                Cvar_SetValueQuick(&vr_dazzlestudio_dual, 1.f); // (two revolvers: the dual set)
                next();
            }
            break;
        case 10: // two revolvers, shielding with the left one's hand
            if(settled(p, 20, 1))
            {
                win.dualBase = p.at[TargetHand];
                win.baseRot[0] = p.rot[0];
                win.baseRot[1] = p.rot[1];
                cur().hand = glm::vec3{0.f, 0.f, 2.f};
                cur().handTurn = handTurnTweak;
                gunNow().turn = gunTurnTweak;
                dazzledata::at(0, 0).hand = glm::vec3{5.f, 5.f, 5.f}; // (the single set: not this one's)
                edited();
                next();
            }
            break;
        case 11:
            if(settled(p, 10, 1) && shot(TargetHand, true))
            {
                const glm::vec3 want = win.dualBase + glm::vec3{0.f, 0.f, 2.f};
                t.check(near3(p.at[TargetHand], want, 0.02f), testName,
                    va("two weapons: the dual set's offset alone moves it (%.3f off)", glm::distance(p.at[TargetHand], want)));
                const float offL = turnOff(p.rot[1], win.baseRot[1], handTurnTweak);
                const float offR = turnOff(p.rot[0], win.baseRot[0], gunTurnTweak);
                float sizeL = 0.f, sizeR = 0.f;
                t.check(weaponTurnOk(p.rot[1], win.baseRot[1], handTurnTweak, 10.f, sizeL), testName,
                    va("two weapons: the left hand turned by its hand turn (%.1f deg, size %.2f off, %.2f off in its body's frame)",
                        turnedBy(p.rot[1], win.baseRot[1]), sizeL, offL));
                t.check(weaponTurnOk(p.rot[0], win.baseRot[0], gunTurnTweak, 10.f, sizeR), testName,
                    va("two weapons: the right hand turned by its gun turn (%.1f deg, size %.2f off, %.2f off in its body's frame)",
                        turnedBy(p.rot[0], win.baseRot[0]), sizeR, offR));
                Con_Printf("dazzlestudio: two weapons: hand turn off %.2f, gun turn off %.2f deg\n", offL, offR);
                // The subject's weapon changed (two nail pistols: the left the same as the right); the poses kept.
                win.revAt = dazzledata::revision();
                Cvar_SetValueQuick(&vr_dazzlestudio_weapon, static_cast<float>(WID_NAILPISTOL));
                next();
            }
            break;
        case 12:
            if(heldIs(WID_NAILPISTOL, WID_NAILPISTOL, 0, p))
            {
                t.check(p.dual && setNow() == 1, testName, "weapon: two nail pistols, shielding with the dual set");
                t.check(listed(win.weapons[0], WID_REVOLVER) && !listed(win.weapons[0], WID_ROCKET_LAUNCHER), testName,
                    va("weapon: two weapons' list holds the guns that pair, not big ones (%d)", win.weapons[0].count));
                Cvar_SetValueQuick(&vr_dazzlestudio_weapon2, static_cast<float>(WID_REVOLVER));
                next();
            }
            break;
        case 13:
            if(heldIs(WID_NAILPISTOL, WID_REVOLVER, 0, p))
            {
                t.check(true, testName, "weapon: a nail pistol and a revolver in its left hand");
                // One weapon: a two-handed gun with a bayonet asked for.
                Cvar_SetValueQuick(&vr_dazzlestudio_dual, 0.f);
                Cvar_SetValueQuick(&vr_dazzlestudio_weapon, static_cast<float>(WID_SUPER_SHOTGUN));
                Cvar_SetValueQuick(&vr_dazzlestudio_bayonet, 1.f);
                next();
            }
            break;
        case 14:
            if(heldIs(WID_SUPER_SHOTGUN, 0, -1, p))
            {
                const glm::vec3 h = qcSubjectCall("VR_DazzleStudio_Held", 0.f);
                t.check(!p.dual && listed(win.weapons[0], WID_ROCKET_LAUNCHER), testName,
                    va("weapon: one weapon, a super shotgun; its list holds the big guns too (%d)", win.weapons[0].count));
                t.check((h.z != 0.f) == win.bayonetOn, testName, va("weapon: its bayonet as the studio says (%s)", win.bayonetOn ? "on" : "none fits"));
                Cvar_SetValueQuick(&vr_dazzlestudio_weapon, -1.f);
                next();
            }
            break;
        case 15:
            if(heldIs(-1, 0, 0, p))
            {
                t.check(true, testName, "weapon: its fists");
                Cvar_SetValueQuick(&vr_dazzlestudio_weapon, 0.f); // (its own shotgun, the bayonet still asked for)
                next();
            }
            break;
        case 16:
            if(heldIs(WID_SHOTGUN, 0, 1, p))
            {
                t.check(true, testName, "weapon: its own shotgun with a bayonet fitted");
                t.check(dazzledata::revision() == win.revAt, testName, "weapon: the changes left the poses as they were");
                const int subject = win.subject;
                closeWindow();
                const progs::ServerVm vm;
                t.check(progs::edictAt(subject) == nullptr, testName, "closed: the subject gone");
                t.check(vr_agrunt_freeze.value == 0.f, testName, "closed: the armed humanoids free again");
                testVerdict(); // (now: the window's frame no longer runs)
            }
            break;
        default: testVerdict(); break;
    }
}

void startTest()
{
    win.tally.reset();
    win.shots = Cmd_Argc() > 2 && !ZA_STRCMP(Cmd_Argv(2), "shots");
    win.shotAt = 0;
    win.stretchClass = -1;
    q_strlcpy(win.fileWas, vr_dazzle_file.string, sizeof(win.fileWas));
    Cvar_Set("vr_dazzle_file", testFile);
    dazzledata::clear();
    Cvar_SetValueQuick(&vr_dazzlestudio_kind, 0.f);
    Cvar_SetValueQuick(&vr_dazzlestudio_dual, 0.f);
    Cvar_SetValueQuick(&vr_dazzlestudio_weapon, 0.f);
    Cvar_SetValueQuick(&vr_dazzlestudio_weapon2, 0.f);
    Cvar_SetValueQuick(&vr_dazzlestudio_bayonet, 0.f);
    Cvar_SetValueQuick(&vr_dazzlestudio_live, 0.f);
    Cvar_SetValueQuick(&vr_dazzlestudio_turn, 0.f);
    // (its gun at rest: the gun turn's checks measure the tweak's whole turn, not undone by the aim; dazzle6)
    win.aimWas = vr_dazzlestudio_aim.value;
    Cvar_SetValueQuick(&vr_dazzlestudio_aim, 0.f);
    openWindow();
    if(!win.open)
    {
        win.tally.check(false, testName, "the window did not open");
        testVerdict();
        return;
    }
    win.step = 1;
    win.stepFrames = 0;
    win.still = 0;
}

#include "vr_dazzlestudio_sweep.inc"

void window_f()
{
    const char* sub = Cmd_Argc() > 1 ? Cmd_Argv(1) : "toggle";
    if(!ZA_STRCMP(sub, "open"))
    {
        openWindow();
    }
    else if(!ZA_STRCMP(sub, "close"))
    {
        closeWindow();
    }
    else if(!ZA_STRCMP(sub, "test"))
    {
        if(Cmd_Argc() > 2 && !ZA_STRCMP(Cmd_Argv(2), "sweep"))
        {
            startSweep();
        }
        else
        {
            startTest();
        }
    }
    else if(!ZA_STRCMP(sub, "toggle"))
    {
        if(win.open)
        {
            closeWindow();
        }
        else
        {
            openWindow();
        }
    }
    else
    {
        Con_Printf("vr_dazzlestudio [open|close|toggle|test]: the Dazzle Studio's flat-screen ImGui window\n");
    }
}

} // namespace

void init()
{
    Cmd_AddCommand("vr_dazzlestudio", window_f);
}

void frame()
{
    if(!win.open)
    {
        return;
    }
    if(VR_IsActive() || rigstudio::active() || waveeditor::shown() || weaponstudio::active() || armourstudio::windowOpen() ||
       reloadstudio::open())
    {
        closeWindow();
        return;
    }
    keepSubject();
    win.melee = win.subject && isMeleeClass(classNow());
    imgui::setPanel(0, 0, 0, 1.f);
    imgui::want(true);
    if(!imgui::beginFrame())
    {
        return;
    }
    if(SDL_GetRelativeMouseMode())
    {
        SDL_SetRelativeMouseMode(SDL_FALSE);
    }
    if(SDL_ShowCursor(SDL_QUERY) != SDL_ENABLE)
    {
        SDL_ShowCursor(SDL_ENABLE);
    }
    testFrame();
    sweepFrame();
    if(!win.open)
    {
        return;
    }
    drawWindow(readPose());
    gizmoFrame();
    if(win.askClose)
    {
        closeWindow();
    }
}

void shutdown()
{
    closeWindow();
}

bool open()
{
    return win.open;
}

} // namespace qvr::dazzlestudio
