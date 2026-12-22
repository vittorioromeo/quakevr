// vr_propthink.cpp -- a force-grabbable thing's think in the engine (docs/vr-port/archive/QC_VM.md, "Native prop think").
//
// QC forcegrabbable_think_impl (weapons.qc) runs for every thrown or dropped weapon, every pickup made an object and
// every bag, fifty times a second each: 5-18% of all the QuakeC's statements in a fight when it was QuakeC. The
// propthink builtin does its work here, step for step as that QuakeC did (forcegrabbable_think_qc, removed 2026-10-16
// with its switch vr_prop_think_native and the vr_propthink_check that compared the two: identical over 200 made-up
// states a thing): the same float steps (QuakeC's constants are floats: 0.85f, 0.15f, 0.3f), the same random() draw
// (the server's stream), the same particle2 message, and the edict index told of .flags as QuakeC's store told it.

#include "vr_propthink.hpp"

#include "cmd.h"
#include "vr_diskcache.hpp"
#include "vr_edictindex.hpp"
#include "vr_srvrandom.hpp"
#include "pr_comp.h"
#include "progdefs.h"
#include "progs.h"
#include "server.h"
#include "console.h"
#include "vr_progs.hpp"
#include "vr_trace_server.hpp"
#include "vr_api_core.h"
#include "vr_api_progs.h"

#include <stddef.h>

#include "Zancle/Base/BitCast.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/Fmod.hpp"

namespace qvr::propthink
{
namespace
{

// QuakeC's constants (QC defs.qc, vr_defs.qc).
constexpr float throwhitHit     = 1.f; // QVR_THROWHIT_HIT
constexpr int   presetGunPickup = 8;   // QVR_PARTICLE_PRESET_GUNPICKUP
constexpr int   flagsField      = static_cast<int>(offsetof(entvars_t, flags) / 4);
// An angle further out than this to settle: brought into a turn first (fmodf) rather than ~180 or more turns of the
// settling's loop (an infinite one: NaN, set straight as a NaN is).
constexpr float farAngle = 65536.f;

// The VR fields the think uses, all found (a progs without one: nothing done).
[[nodiscard]] bool haveFields(const progs::FieldOffsets& f)
{
    return f.ammocounter >= 0 && f.vr_rigid >= 0 && f.throwhit >= 0 && f.vr_spin >= 0 && f.lastwatertime >= 0 &&
           f.throwstabilize >= 0 && f.throwstabilizedim >= 0;
}

// (As QC wpnthrow_impl_stabilize did:) the angle (`xAngle`, its field `out`) brought round by .throwstabilize towards
// the nearest of offset - 90 and offset - 270, and .throwstabilize less 0.3 (not below 0).
void stabilizeAngle(edict_t* self, float* stabilize, float xOffset, float xAngle, float* out)
{
    float angle = xAngle - xOffset;

    // Brought into [-360, 0].
    while (angle > 0.f)
    {
        *out  = (xOffset + angle) - 360.f;
        angle = angle - 360.f;
    }
    while (angle < -360.f)
    {
        *out  = (xOffset + angle) + 360.f;
        angle = angle + 360.f;
    }

    const float s = *stabilize;
    if (angle >= -360.f && angle <= -270.f)
    {
        *out = (xOffset + angle) + s;
        if ((xAngle - xOffset) + s > -270.f)
        {
            *out = xOffset + -270.f;
        }
    }
    else if (angle > -270.f && angle <= -180.f)
    {
        *out = (xOffset + angle) - s;
        if ((xAngle - xOffset) - s < -270.f)
        {
            *out = xOffset + -270.f;
        }
    }
    else if (angle > -180.f && angle <= -90.f)
    {
        *out = (xOffset + angle) + s;
        if ((xAngle - xOffset) + s > -90.f)
        {
            *out = xOffset + -90.f;
        }
    }
    else if (angle > -90.f && angle <= 0.f)
    {
        *out = (xOffset + angle) - s;
        if ((xAngle - xOffset) - s < -90.f)
        {
            *out = xOffset + -90.f;
        }
    }
    else
    {
        // (a NaN angle: set straight, and the spin with it)
        Con_DPrintf("wpnthrow_impl_stabilize: angle %g set to %g\n", static_cast<double>(angle), static_cast<double>(xOffset));
        *out                 = xOffset;
        self->v.avelocity[0] = self->v.avelocity[1] = self->v.avelocity[2] = 0.f;
    }

    if (*stabilize > 0.f)
    {
        *stabilize = *stabilize - 0.3f;
        if (*stabilize < 0.f)
        {
            *stabilize = 0.f;
        }
    }
}

// (As QC wpnthrow_stabilize did:) the angle .throwstabilizedim names (0 pitch round 90, 1 yaw, 2 roll round 0), unless
// it is settled already (no push left and in range).
void stabilize(edict_t* self, const progs::FieldOffsets& f)
{
    float*      stab = &progs::fieldFloat(self, f.throwstabilize);
    const float dim  = progs::fieldFloat(self, f.throwstabilizedim);
    float*      ang  = self->v.angles;
    if (dim == 0.f)
    {
        if (*stab == 0.f && ang[0] <= 90.f && ang[0] >= -270.f)
        {
            return;
        }
        stabilizeAngle(self, stab, 90.f, ang[0], &ang[0]);
    }
    else if (dim == 1.f)
    {
        if (*stab == 0.f && ang[1] <= 0.f && ang[1] >= -360.f)
        {
            return;
        }
        stabilizeAngle(self, stab, 0.f, ang[1], &ang[1]);
    }
    else if (dim == 2.f)
    {
        if (*stab == 0.f && ang[2] <= 0.f && ang[2] >= -360.f)
        {
            return;
        }
        stabilizeAngle(self, stab, 0.f, ang[2], &ang[2]);
    }
}

[[nodiscard]] float withFlag(float flags, int flag)
{
    return static_cast<float>(static_cast<int>(flags) | flag); // (QuakeC's OP_BITOR)
}

// The think on `self` (vr_weapondrop_particles_on: `particles`); false: nothing done (a progs without the fields).
[[nodiscard]] bool think(edict_t* self, float particles)
{
    const progs::FieldOffsets& f = progs::fields();
    if (!haveFields(f))
    {
        return false;
    }
    entvars_t&  v     = self->v;
    const float rigid = progs::fieldFloat(self, f.vr_rigid);
    if (rigid == 0.f)
    {
        // (neither is written before the settling reads them)
        const float dim  = progs::fieldFloat(self, f.throwstabilizedim);
        const int   axis = dim == 0.f ? 0 : dim == 1.f ? 1 : dim == 2.f ? 2 : -1;
        if (axis >= 0 && ZA_MATH_FABSF(v.angles[axis]) > farAngle)
        {
            v.angles[axis] = ZA_MATH_FMODF(v.angles[axis], 360.f);
        }
    }

    float&      ammo     = progs::fieldFloat(self, f.ammocounter);
    float&      throwhit = progs::fieldFloat(self, f.throwhit);
    const float time     = pr_global_struct->time;
    const float oldFlags = v.flags;
    const float oldSolid = v.solid;

    // In water (not the "just spawned" waterlevel 1 of an entity never checked since).
    if (v.waterlevel >= 1.f && worldtrace::isLiquid(static_cast<int>(v.watertype)))
    {
        if (ammo < 2.f)
        {
            ammo = ammo + 1.f;
        }
        else if (ammo > 0.f)
        {
            ammo = ammo - 1.f;
        }

        if (ammo > 1.f && rigid != 0.f)
        {
            // (rigid bodies float in the engine: vr_rigid.cpp)
            v.flags  = withFlag(v.flags, FL_INWATER);
            throwhit = throwhitHit;
            v.solid  = static_cast<float>(SOLID_NOT_BUT_TOUCHABLE);
        }
        else if (ammo > 1.f)
        {
            for (int i = 0; i < 2; i++)
            {
                if (ZA_MATH_FABSF(v.velocity[i]) > 10.f)
                {
                    v.velocity[i] = v.velocity[i] * 0.85f;
                }
                else
                {
                    v.velocity[i] = 0.f;
                }
            }
            v.velocity[2] = 45.f;
            VR_FindRadius_MayMove(self); // (findradiusmoving's movers)
            v.flags        = withFlag(v.flags, FL_INWATER);
            throwhit       = throwhitHit;
            v.solid        = static_cast<float>(SOLID_NOT_BUT_TOUCHABLE);
            v.avelocity[0] = v.avelocity[1] = v.avelocity[2] = 0.f;
            float* spin                                      = progs::fieldPtr(self, f.vr_spin);
            spin[0] = spin[1] = spin[2] = 0.f;
        }
    }
    else if ((time - progs::fieldFloat(self, f.lastwatertime)) > 0.15f)
    {
        v.flags      = static_cast<float>(static_cast<int>(v.flags) & ~FL_INWATER); // (QuakeC's OP_BITAND)
        ammo         = 0.f;
        v.waterlevel = 0.f;
    }
    else if (ammo > 0.f)
    {
        ammo         = ammo - 1.f;
        v.waterlevel = 0.f;
    }

    if (v.flags != oldFlags)
    {
        edictindex::fieldStored(self, flagsField); // (FL_INWATER: QuakeC's store would have told it)
    }
    if (v.solid != oldSolid)
    {
        VR_FindRadius_Dirty(self); // (findradius: QuakeC's store of .solid would have told it)
    }

    if (particles != 0.f && (static_cast<int>(v.flags) & (FL_ONGROUND | FL_INWATER)))
    {
        // (random() drawn first, as the QuakeC; its model checked as `!= string_null`: not empty)
        if (PR_RandomNumber() < 0.2f && PR_GetString(v.model)[0] != '\0')
        {
            float org[3]; // QC realorigin(self)
            for (int i = 0; i < 3; i++)
            {
                org[i] = (v.absmin[i] + v.absmax[i]) * 0.5f;
            }
            constexpr float still[3] = {0.f, 0.f, 0.f};
            progs::sendParticle2(org, still, presetGunPickup, 1);
        }
    }

    if (throwhit == throwhitHit && rigid == 0.f) // rigid ones settle in the engine
    {
        stabilize(self, f);
    }
    return true;
}

// (aditemthink) The pickups' idle think skipped (items.cpp): this session's counts since vr_itemthink_stats, the
// verify mode and its stop (the main thread: the server's frame).
struct ItemGate
{
    long long skipped    = 0;
    long long thought    = 0;
    long long verified   = 0;
    long long mismatches = 0;
    bool      verify     = false;
    bool      stopped    = false; // (a difference found: no more skipping until vr_itemthink_verify again)
};
ItemGate itemGate; // seat-shared: the server's (one server)

[[nodiscard]] bool plusZero(float x)
{
    return ZA_BIT_CAST(unsigned, x) == 0u; // (the bits a store of 0.f leaves: not -0)
}

// stabilize() would return at once: nothing to settle on .throwstabilizedim's angle (none named: nothing done).
[[nodiscard]] bool settled(edict_t* self, const progs::FieldOffsets& f, int axis)
{
    if (axis < 0)
    {
        return true;
    }
    if (progs::fieldFloat(self, f.throwstabilize) != 0.f)
    {
        return false;
    }
    const float a = self->v.angles[axis];
    return axis == 0 ? (a <= 90.f && a >= -270.f) : (a <= 0.f && a >= -360.f);
}

} // namespace

bool idle(edict_t* self, float particles)
{
    const progs::FieldOffsets& f = progs::fields();
    if (!haveFields(f))
    {
        return true; // (think: nothing done)
    }
    const entvars_t& v     = self->v;
    const float      rigid = progs::fieldFloat(self, f.vr_rigid);
    const float      dim   = progs::fieldFloat(self, f.throwstabilizedim);
    const int        axis  = dim == 0.f ? 0 : dim == 1.f ? 1 : dim == 2.f ? 2 : -1;
    if (rigid == 0.f && axis >= 0 && ZA_MATH_FABSF(v.angles[axis]) > farAngle)
    {
        return false; // (brought into a turn)
    }
    if (v.waterlevel >= 1.f)
    {
        return false; // in water (or a level never checked): it thinks, the liquid test not made here
    }
    const float ammo = progs::fieldFloat(self, f.ammocounter);
    if ((pr_global_struct->time - progs::fieldFloat(self, f.lastwatertime)) > 0.15f)
    {
        // (out of water a while: FL_INWATER, .ammocounter and .waterlevel cleared each think; already, bit for bit)
        if ((static_cast<int>(v.flags) & FL_INWATER) || !plusZero(ammo) || !plusZero(v.waterlevel))
        {
            return false;
        }
    }
    else if (ammo > 0.f)
    {
        return false; // (just out of water: counting down)
    }
    if (particles != 0.f && (static_cast<int>(v.flags) & (FL_ONGROUND | FL_INWATER)))
    {
        return false; // its dust: a random() drawn from the server's stream each think, a puff sent 1 in 5
    }
    return !(progs::fieldFloat(self, f.throwhit) == throwhitHit && rigid == 0.f && !settled(self, f, axis));
}

bool itemGateOn()
{
    return !(static_cast<int>(sv_perf_off.value) & 262144) && !itemGate.stopped;
}

bool itemVerifying()
{
    return itemGate.verify;
}

void itemSkipped()
{
    itemGate.skipped++;
}

void itemThought()
{
    itemGate.thought++;
}

ItemMark itemMark(edict_t* self, float nextthinkAs)
{
    ItemMark    m;
    const float was   = self->v.nextthink;
    self->v.nextthink = nextthinkAs;
    m.fields = diskcache::fnv(diskcache::fnvStart, &self->v, static_cast<za::SizeT>(qcvm->progs->entityfields) * 4u);
    self->v.nextthink = was;
    m.draws           = srvrandom::serverDraws();
    m.datagram        = sv.datagram.cursize;
    m.reliable        = sv.reliable_datagram.cursize;
    return m;
}

void itemVerified(edict_t* self, const ItemMark& before)
{
    itemGate.verified++;
    const ItemMark now    = itemMark(self, self->v.nextthink);
    const bool     fields = now.fields != before.fields;
    const bool     draws  = now.draws != before.draws;
    const bool     msgs   = now.datagram != before.datagram || now.reliable != before.reliable;
    if (!fields && !draws && !msgs)
    {
        return;
    }
    itemGate.mismatches++;
    itemGate.stopped = true;
    Con_Printf(
        "vr_itemthink_verify: STOP: edict %d (%s) at time %.3f changed%s%s%s in a think skipped as idle; skipping "
        "off until vr_itemthink_verify\n",
        NUM_FOR_EDICT(self),
        PR_GetString(self->v.classname),
        static_cast<double>(pr_global_struct->time),
        fields ? " its fields" : "",
        draws ? " the random stream" : "",
        msgs ? " the messages" : "");
}

void registerCommands()
{
    // vr_itemthink_verify 0|1: the pickups' idle thinks made in full anyway and checked to change nothing (a
    // difference prints STOP and stops the skipping); either way the stop is lifted.
    Cmd_AddCommand("vr_itemthink_verify",
                   []
    {
        if (Cmd_Argc() > 1)
        {
            itemGate.verify  = Q_atoi(Cmd_Argv(1)) != 0;
            itemGate.stopped = false;
        }
        Con_Printf("vr_itemthink_verify %d\n", itemGate.verify ? 1 : 0);
    });
    // vr_itemthink_stats: the pickups' thinks since the last time: skipped as idle, made in full, verified, differing.
    Cmd_AddCommand("vr_itemthink_stats",
                   []
    {
        ItemGate& g = itemGate;
        Con_Printf("vr_itemthink_stats: %lld skipped, %lld made, %lld idle verified, %lld differed%s%s\n",
                   g.skipped,
                   g.thought,
                   g.verified,
                   g.mismatches,
                   g.stopped ? " (stopped)" : "",
                   (static_cast<int>(sv_perf_off.value) & 262144) ? " (sv_perf_off 262144: off)" : "");
        g.skipped = g.thought = g.verified = g.mismatches = 0;
    });
}

void PF_propthink()
{
    edict_t*   self     = PROG_TO_EDICT(pr_global_struct->self);
    const bool done     = qcvm == &sv.qcvm && self != sv.qcvm.edicts && think(self, G_FLOAT(OFS_PARM0)); // (world: not)
    G_FLOAT(OFS_RETURN) = done ? 1.f : 0.f;
}

} // namespace qvr::propthink
