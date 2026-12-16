#include "vr_deathstudio_scene.hpp"
#include "vr_progs.hpp"
#include "vr_toolgun_server.hpp"
#include "vr_box3d.hpp"
#include "vr_geom.hpp"
#include "vr_ragtest.hpp"
#include "vr_srvrandom.hpp"
#include "vr_cvars_util.hpp"
#include "console.h"
#include "world.h"
#include "cvars/vr_cvars_agrunt.hpp"
#include "cvars/vr_cvars_debug.hpp"
#include "cvars/vr_cvars_misc_k.hpp"
#include "cvars/vr_cvars_ragdoll.hpp"
#include "cvars/vr_cvars_test.hpp"

#include "tunables/vr_tunables_ragdoll.hpp"

#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Container/Array.hpp"
#include "Zancle/String/String.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"

#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>


namespace qvr::deathstudio
{
namespace
{
using geom::vec;
struct Run
{
    Scene&   st;
    edict_t* owner;
    edict_t* player() const
    {
        return owner;
    }
    [[nodiscard]] edict_t* subjectEnt()
    {
        if (st.subject <= 0 || st.subject >= sv.qcvm.num_edicts)
        {
            return nullptr;
        }
        edict_t* e = EDICT_NUM(st.subject);
        return e->free ? nullptr : e;
    }

    [[nodiscard]] int armedOf(int row)
    {
        return row >= 0 && row < st.modelCount ? st.armedKind[static_cast<za::SizeT>(row)] : -1;
    }

    // The Last Shots choice as the chance (vr_agrunt_deathgun_shots_chance's while it is "by chance").
    [[nodiscard]] float lastShotsChance()
    {
        return st.lastShots == 1 ? 1.f : st.lastShots == 2 ? 0.f : vr_agrunt_deathgun_shots_chance.value;
    }

    [[nodiscard]] const char* modelName(int row)
    {
        return row >= 0 && row < st.modelCount ? st.modelNames[static_cast<za::SizeT>(row)].data() : "?";
    }


    // ---- The progs' calls (the game's own damage) ----

    void runGame(func_t fn)
    {
        const int oldSelf = pr_global_struct->self, oldOther = pr_global_struct->other;
        pr_global_struct->time = sv.qcvm.time;
        pr_global_struct->self = EDICT_TO_PROG(player());
        PR_ExecuteProgram(fn);
        pr_global_struct->self  = oldSelf;
        pr_global_struct->other = oldOther;
    }

    [[nodiscard]] func_t gameFn(const char* name)
    {
        const func_t fn = progs::findFunction(name);
        if (!fn)
        {
            Con_Printf("deathstudio: no %s in the progs\n", name);
        }
        return fn;
    }

    // A global entity of the progs set to the world (hit_targ: as VR_TestKill_Frame leaves it).
    void clearGlobalEnt(const char* name)
    {
        const qcvm_t& vm = sv.qcvm;
        for (int i = 0; i < vm.progs->numglobaldefs; i++)
        {
            const ddef_t& def = vm.globaldefs[i];
            if ((def.type & ~DEF_SAVEGLOBAL) == ev_entity && def.s_name >= 0 && def.s_name < vm.stringssize &&
                !ZA_STRCMP(vm.strings + def.s_name, name))
            {
                reinterpret_cast<int*>(vm.globals)[def.ofs] = 0;
                return;
            }
        }
    }

    void hitEnd()
    {
        if (const func_t fn = gameFn("VR_Hit_End"))
        {
            runGame(fn);
        }
        clearGlobalEnt("hit_targ");
    }

    void hitBegin(float kind, const glm::vec3& at, const glm::vec3& dir, bool projectile)
    {
        if (projectile)
        {
            if (const func_t fn = gameFn("VR_Hit_BeginProjectile"))
            {
                progs::setVecParm(OFS_PARM0, at);
                progs::setVecParm(OFS_PARM1, dir);
                runGame(fn);
            }
            return;
        }
        if (const func_t fn = gameFn("VR_Hit_Begin"))
        {
            G_FLOAT(OFS_PARM0) = kind;
            G_FLOAT(OFS_PARM1) = -1.f;
            progs::setVecParm(OFS_PARM2, at);
            progs::setVecParm(OFS_PARM3, dir);
            runGame(fn);
        }
    }

    void hitBloodless(const glm::vec3& at, const glm::vec3& dir)
    {
        if (const func_t fn = gameFn("VR_Hit_BeginBloodless"))
        {
            progs::setVecParm(OFS_PARM0, at);
            progs::setVecParm(OFS_PARM1, dir);
            runGame(fn);
        }
    }

    void hitZone(edict_t* t, int zone, const glm::vec3& at)
    {
        if (const func_t fn = gameFn("VR_Hit_SetZone"))
        {
            G_INT(OFS_PARM0)   = EDICT_TO_PROG(t);
            G_FLOAT(OFS_PARM1) = static_cast<float>(zone);
            progs::setVecParm(OFS_PARM2, at);
            runGame(fn);
        }
    }

    void damage(edict_t* t, edict_t* inflictor, edict_t* attacker, float amount)
    {
        if (const func_t fn = gameFn("T_Damage"))
        {
            G_INT(OFS_PARM0)   = EDICT_TO_PROG(t);
            G_INT(OFS_PARM1)   = EDICT_TO_PROG(inflictor);
            G_INT(OFS_PARM2)   = EDICT_TO_PROG(attacker);
            G_FLOAT(OFS_PARM3) = amount;
            runGame(fn);
        }
    }

    void radiusDamage(edict_t* inflictor, edict_t* attacker, float amount)
    {
        if (const func_t fn = gameFn("T_RadiusDamage"))
        {
            G_INT(OFS_PARM0)   = EDICT_TO_PROG(inflictor);
            G_INT(OFS_PARM1)   = EDICT_TO_PROG(attacker);
            G_FLOAT(OFS_PARM2) = amount;
            G_INT(OFS_PARM3)   = EDICT_TO_PROG(attacker); // (spared: the onlooker, in god mode anyway)
            runGame(fn);
        }
    }

    // A QC test aid on `t` alone (QC's vr_test_only), as vr_ragtest.cpp's qcTest.
    void qcTestOn(edict_t* t, cvar_t& cvar, const char* frame, float value)
    {
        const func_t only = gameFn("VR_TestOnly"), fn = gameFn(frame);
        if (!only || !fn)
        {
            return;
        }
        G_INT(OFS_PARM0) = EDICT_TO_PROG(t);
        runGame(only);
        Cvar_SetValueQuick(&cvar, value);
        runGame(fn);
        Cvar_SetValueQuick(&cvar, 0.f);
        G_INT(OFS_PARM0) = EDICT_TO_PROG(EDICT_NUM(0));
        runGame(only);
    }

    // A point inflictor of class `classname` at `at` (freed after the blow).
    [[nodiscard]] edict_t* makeInflictor(const char* classname, const glm::vec3& at)
    {
        edict_t* e     = ED_Alloc();
        e->v.classname = PR_SetEngineString(classname ? classname : "vr_deathstudio_blow");
        e->v.origin[0] = at.x;
        e->v.origin[1] = at.y;
        e->v.origin[2] = at.z;
        e->v.owner     = EDICT_TO_PROG(player());
        SV_LinkEdict(e, false);
        return e;
    }

    // ---- The blow ----

    // His facing turned by fromYaw: the way from him to where the blow comes from (level).
    [[nodiscard]] glm::vec3 sourceSide(const edict_t* e)
    {
        const float a = glm::radians(e->v.angles[1] + st.fromYaw);
        return glm::vec3{za::cos(a), za::sin(a), 0.f};
    }

    // Where the blow strikes him (on his box's face towards it) and its way (from the source through him).
    void aimOn(const edict_t* e, float height, glm::vec3& at, glm::vec3& dir)
    {
        const glm::vec3 s = sourceSide(e);
        const glm::vec3 across{s.y, -s.x, 0.f}; // (his left as you face him .. his right)
        const float     half = 0.5f * (e->v.maxs[0] - e->v.mins[0]);
        const float     lo = e->v.absmin[2], hi = e->v.absmax[2];
        at  = glm::vec3{e->v.origin[0], e->v.origin[1], lo + (hi - lo) * za::clamp(height, 0.f, 1.f)} +
              s * (half * 0.9f) + across * (st.side * half * 0.8f);
        dir = -s;
    }

    [[nodiscard]] int zoneOf(float height, float side)
    {
        return height >= 0.84f ? 1 : height <= 0.4f ? 3 : za::abs(side) >= 0.55f ? 2 : 0;
    }

    void moveSubject(edict_t* e, const glm::vec3& origin)
    {
        e->v.origin[0]   = origin.x;
        e->v.origin[1]   = origin.y;
        e->v.origin[2]   = origin.z;
        e->v.velocity[0] = e->v.velocity[1] = e->v.velocity[2] = 0.f;
        e->v.flags = static_cast<float>(static_cast<int>(e->v.flags) & ~FL_ONGROUND);
        SV_LinkEdict(e, false);
    }

    void strike()
    {
        edict_t* t = subjectEnt();
        if (!t || t->v.health <= 0.f)
        {
            Con_Printf("deathstudio: no subject to strike\n");
            st.phase = Phase::Idle;
            return;
        }
        const Cause&          c   = causeOf(st.causeUsed);
        const int             num = st.subject;
        const cvars::Override shots{vr_agrunt_deathgun_shots_chance, lastShotsChance()}; // (rolled as he dies)
        // Its death's rolls: the server's stream and its ragdoll's (Replay: the same again).
        srvrandom::seedNow(st.seed);
        ragtest::Force& f = ragtest::forceDeath(num);
        f.seeded          = true;
        f.seed            = st.seed;
        f.still           = st.motion == 0;
        f.walk            = glm::vec3{0.f};
        if (st.motion == 1)
        {
            const float yaw = glm::radians(t->v.angles[1]);
            f.walk = glm::vec3{za::cos(yaw), za::sin(yaw), 0.f} * za::max(1.5f * vr_ragdoll_active_stumble.value, 160.f);
        }
        if (st.placeUsed == PlaceHigh)
        {
            moveSubject(t, vec(t->v.origin) + glm::vec3{0.f, 0.f, highLift});
        }
        st.gunArmed        = progs::fields().vr_ag_prop >= 0 && progs::fieldInt(t, progs::fields().vr_ag_prop) != 0;
        const float height = c.height >= 0.f ? c.height : st.height;
        glm::vec3   at{0.f}, dir{0.f};
        aimOn(t, height, at, dir);
        st.shotAt       = at;
        st.shotFrom     = at - dir * 48.f;
        st.struckAt     = sv.qcvm.time;
        st.phase        = Phase::Watching;
        const int fType = progs::fields().vr_ar_type, fMask = progs::fields().vr_ar_mask;
        if (fType >= 0 && fMask >= 0)
        {
            progs::setFieldFloat(t, fType, 0.f); // (no armour to soak the blow: as VR_TestKill_Frame)
            progs::setFieldFloat(t, fMask, 0.f);
        }
        edict_t* const pl = player();
        switch (c.how)
        {
            case How::Cut:
                qcTestOn(t, vr_test_cut, "VR_TestCut_Frame", static_cast<float>(st.cut + 1));
                return;
            case How::Burn:
                if (const func_t fn = gameFn("VR_Burn_Ignite"))
                {
                    t->v.health      = 3.f; // (its flames' first ticks kill)
                    G_INT(OFS_PARM0) = EDICT_TO_PROG(t);
                    G_INT(OFS_PARM1) = EDICT_TO_PROG(pl);
                    progs::setVecParm(OFS_PARM2, at);
                    progs::setVecParm(OFS_PARM3, dir);
                    G_FLOAT(OFS_PARM4) = 0.f;
                    runGame(fn);
                }
                return;
            case How::Poison:
                t->v.health = 6.f;
                st.ticks    = 0;
                st.phaseAt  = sv.qcvm.time;
                st.phase    = Phase::Ticking;
                return;
            default:
                break;
        }
        t->v.health        = 1.f;
        const float amount = st.gibs ? c.damage : za::min(c.damage, safeDamage);
        // Without Gibs a hard blow's damage is held under a gib's, its throw kept as the real blow's (vr_kill_push
        // scaled by the throw's share: min(700, damage * 14), QC T_Damage).
        const float           ratio = za::min(700.f, c.damage * 14.f) / za::max(za::min(700.f, amount * 14.f), 1.f);
        const cvars::Override push{vr_kill_push, vr_kill_push.value * ratio};
        hitEnd();
        if (c.how == How::World)
        {
            hitBloodless(at, dir);
            damage(t, EDICT_NUM(0), EDICT_NUM(0), amount);
            hitEnd();
            return;
        }
        const int zone = c.zone >= 0 ? c.zone : zoneOf(height, st.side);
        if (c.how == How::Splash)
        {
            edict_t* const inf = makeInflictor(c.inflictor, at - dir * 4.f);
            hitBegin(6.f, at, dir, false);       // (QVR_HITKIND_SPLASH)
            radiusDamage(inf, pl, amount + 8.f); // (its share lost to the 16 units to his middle: 0.5 a unit)
            hitEnd();
            ED_Free(inf);
            return;
        }
        edict_t* const inf = makeInflictor(c.inflictor, at - dir * 24.f);
        hitBegin(c.how == How::Melee ? 1.f : 5.f, at, dir, c.how == How::Nail);
        hitZone(t, zone, at);
        damage(t, inf, pl, amount);
        hitEnd();
        ED_Free(inf);
    }

    // A poison's next tick (bloodless, no throw: the attacker the world).
    void poisonTick()
    {
        edict_t* t = subjectEnt();
        if (!t || t->v.health <= 0.f)
        {
            st.phase = Phase::Watching;
            return;
        }
        if (sv.qcvm.time < st.phaseAt)
        {
            return;
        }
        const Cause&          c = causeOf(st.causeUsed);
        const cvars::Override shots{vr_agrunt_deathgun_shots_chance, lastShotsChance()};
        glm::vec3             at{0.f}, dir{0.f};
        aimOn(t, 0.6f, at, dir);
        edict_t* const inf = makeInflictor(c.inflictor, vec(t->v.origin));
        // Its poison for the tick (rvrag M6): the killing blow is known as a poison's by the subject's .vr_adpoison
        // being the inflictor (VR_Ragdoll_NoteDeathBlow, as AD's poison ticks); put back after it.
        const int fPoison = progs::fields().vr_adpoison;
        const int was     = fPoison >= 0 ? progs::fieldInt(t, fPoison) : 0;
        if (fPoison >= 0)
        {
            progs::fieldInt(t, fPoison) = EDICT_TO_PROG(inf);
        }
        hitEnd();
        hitBloodless(at, dir);
        damage(t, inf, EDICT_NUM(0), c.damage);
        hitEnd();
        if (fPoison >= 0 && !t->free)
        {
            progs::fieldInt(t, fPoison) = was;
        }
        ED_Free(inf);
        st.ticks++;
        st.phaseAt = sv.qcvm.time + 0.4;
    }

    // ---- The run ----

    void makeSubject()
    {
        const int        row = za::clamp(st.model, 0, st.modelCount - 1);
        const PlaceSpot& at  = places[st.placeUsed];
        srvrandom::seedNow(st.seed ^ 0x5eedu);
        const progs::ToolSpawn plain; // (the plain monster, never its armed replacement)
        const int              kind = armedOf(row);
        if (kind >= 0 && st.weaponFor != row)
        {
            st.weapon    = defaultWeapon(kind);
            st.weaponFor = row;
        }
        edict_t* e = kind >= 0 ? toolgun::armed::spawnAt(player(), kind, st.weapon, 0, at.feet, at.yaw)
                               : toolgun::spawnEntryAt(player(), st.models[static_cast<za::SizeT>(row)], at.feet, at.yaw);
        if (!e)
        {
            Con_Printf("deathstudio: %s could not be spawned\n", modelName(row));
            st.phase = Phase::Idle;
            return;
        }
        st.subject = NUM_FOR_EDICT(e);
        st.phase   = Phase::Settling;
        st.phaseAt = sv.qcvm.time + settleWait;
    }
    // The armed subject's gun as deathgun keeps it (QC .vr_ag_prop, .vr_ag_dg_until, _shots, _fired, _since).
    void sampleGun(edict_t* t)
    {
        const int prop = progs::fields().vr_ag_prop;
        if (!t || t->free || prop < 0)
        {
            return;
        }
        const int until = progs::fields().vr_ag_dg_until, since = progs::fields().vr_ag_dg_since;
        const int shots = progs::fields().vr_ag_dg_shots, fired = progs::fields().vr_ag_dg_fired;
        if (!st.died)
        {
            st.gunArmed = st.gunArmed || progs::fieldInt(t, prop) != 0; // (armed until he dies: also seen as struck)
            return;
        }
        if (!st.gunArmed || until < 0 || st.gunHeld || st.gunAtOnce)
        {
            if (st.gunHeld && fired >= 0)
            {
                st.gunFired = za::max(st.gunFired, static_cast<int>(progs::fieldFloat(t, fired)));
            }
            return;
        }
        const float u = progs::fieldFloat(t, until);
        if (u > 0.f)
        {
            st.gunHeld  = true;
            st.gunHold  = u - progs::fieldFloatOr(t, since, u);
            st.gunShots = shots >= 0 ? static_cast<int>(progs::fieldFloat(t, shots)) : 0;
        }
        else
        {
            st.gunAtOnce = true; // (a sudden death's: an explosion, a headshot, gibbed, its gun arm cut)
        }
    }

    void sample()
    {
        edict_t* const t = subjectEnt();
        if (st.struckAt < 0.0)
        {
            return;
        }
        if (t && t->v.health <= 0.f)
        {
            st.died = true;
        }
        st.deadFrames += st.died ? 1 : 0;
        sampleGun(t);
        const ragactive::State* s = st.subject > 0 ? box3d::activeState(st.subject) : nullptr;
        if (st.subject > 0 && box3d::isRagdoll(st.subject))
        {
            st.ragdolled = true;
        }
        st.ragFrames += st.ragdolled ? 1 : 0;
        st.gibbed = st.died && !st.ragdolled && (st.deadFrames > 60 || !t); // (thrown into gibs: no ragdoll made)
        if (!s || st.historyN >= historyMost)
        {
            return;
        }
        const float t0 = static_cast<float>(sv.qcvm.time - st.struckAt);
        for (int i = 0; i < chipCount; i++)
        {
            float& seen = st.seenAt[static_cast<za::SizeT>(i)];
            if (seen < 0.f && chips[i].on(*s))
            {
                seen = t0;
            }
        }
        if (!s->death.on && !s->on)
        {
            return;
        }
        Sample& h = st.history[static_cast<za::SizeT>(st.historyN++)];
        h.t       = t0;
        for (int ch = 0; ch < ragactive::channelCount; ch++)
        {
            h.ch[static_cast<za::SizeT>(ch)] = ragactive::deathChannel(*s, static_cast<ragactive::Channel>(ch), sv.qcvm.time);
        }
        h.pin  = s->pin.force > 0.f
                     ? ragactive::fadeAt(s->pin.fade, static_cast<float>(sv.qcvm.time - s->begun)) * s->pin.force
                     : 0.f;
        h.mean = ragtool::physics::sample(st.subject).strength;
    }


    void select(const glm::vec3& d, const glm::vec3& camOrg)
    {
        edict_t* const t = subjectEnt();
        if (!t || t->v.health <= 0.f)
        {
            return;
        }

        // The ray against his box (slabs).
        const glm::vec3 lo = vec(t->v.absmin), hi = vec(t->v.absmax);
        float           t0 = 0.f, t1 = 1e9f;
        for (int i = 0; i < 3; i++)
        {
            if (za::abs(d[i]) < 1e-6f)
            {
                if (camOrg[i] < lo[i] || camOrg[i] > hi[i])
                {
                    return;
                }
                continue;
            }
            float a = (lo[i] - camOrg[i]) / d[i], b = (hi[i] - camOrg[i]) / d[i];
            if (a > b)
            {
                const float s = a;
                a             = b;
                b             = s;
            }
            t0 = za::max(t0, a);
            t1 = za::min(t1, b);
        }
        if (t0 > t1)
        {
            return;
        }
        const glm::vec3 p = camOrg + d * t0;
        // From the camera's side: the way back along the ray, in his own frame.
        const float facing = t->v.angles[1];
        float       from   = glm::degrees(za::atan2(-d.y, -d.x)) - facing;
        from               = from > 180.f ? from - 360.f : from < -180.f ? from + 360.f : from;
        st.fromYaw         = from;
        st.height          = za::clamp((p.z - lo.z) / za::max(hi.z - lo.z, 1.f), 0.f, 1.f);
        const glm::vec3 s  = sourceSide(t);
        const glm::vec3 across{s.y, -s.x, 0.f};
        const float     half = za::max(0.5f * (t->v.maxs[0] - t->v.mins[0]), 1.f);
        st.side = za::clamp(glm::dot(p - glm::vec3{t->v.origin[0], t->v.origin[1], p.z}, across) / (half * 0.8f), -1.f, 1.f);
    }
};
} // namespace
void selectPoint(Scene& scene, const glm::vec3& direction, const glm::vec3& camera)
{
    const progs::ServerVm vm;
    Run{scene, nullptr}.select(direction, camera);
}
void endWatch(int seat)
{
    const progs::ServerVm vm;
    if (auto* p = progs::loopbackPlayer(seat))
    {
        p->v.flags = static_cast<float>(static_cast<int>(p->v.flags) & ~(FL_GODMODE | FL_NOTARGET));
    }
}
float deathKind(int subject)
{
    const progs::ServerVm vm;
    auto*                 e = progs::edictAt(subject);
    return e ? progs::fieldFloatOr(e, progs::fields().vr_death_kind, -1.f) : -1.f;
}
bool focus(int subject, glm::vec3& at)
{
    const progs::ServerVm vm;
    return ragtool::physics::focus(subject, at);
}
void drawPhysics(int subject, const ragtool::physics::Show& settings)
{
    const progs::ServerVm vm;
    ragtool::physics::draw(subject, settings);
}
void tick(Scene& st, int seat)
{
    const progs::ServerVm vm;
    auto*                 p = progs::loopbackPlayer(seat);
    if (!p)
        return;
    Run run{st, p};
    if (!st.flagsSet || !(static_cast<int>(p->v.flags) & FL_NOTARGET))
    {
        p->v.flags  = static_cast<float>(static_cast<int>(p->v.flags) | FL_GODMODE | FL_NOTARGET);
        st.flagsSet = true;
    }
    const bool newFrame = sv.qcvm.time != st.lastTime;
    st.lastTime         = sv.qcvm.time;
    if (!newFrame)
    {
        return;
    }
    switch (st.phase)
    {
        case Phase::Cleaning:
            if (sv.qcvm.time >= st.phaseAt)
            {
                run.makeSubject();
            }
            break;
        case Phase::Settling:
            if (sv.qcvm.time >= st.phaseAt)
            {
                run.strike();
            }
            break;
        case Phase::Ticking:
            run.poisonTick();
            break;
        default:
            break;
    }
    run.sample();
}

} // namespace qvr::deathstudio
