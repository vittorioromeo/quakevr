// vr_fatigue.cpp -- see vr_fatigue.hpp.

#include "vr_fatigue.hpp"
#include "cvar_type.h"
#include "cvars/vr_cvars_debug.hpp"
#include "cvars/vr_cvars_misc_f.hpp"
#include "cvars/vr_cvars_misc_s.hpp"
#include "tunables/vr_tunables_misc_f.hpp"
#include "tunables/vr_tunables_misc_s.hpp"
#include "tunables/vr_tunables_parry.hpp"
#include "tunables/vr_tunables_flat.hpp"
#include "tunables/vr_tunables_walljump.hpp"
#include "cvars/vr_cvars_climb.hpp"
#include "cvars/vr_cvars_misc_g.hpp"
#include "cvars/vr_cvars_misc_p.hpp"
#include <glm/vec3.hpp>
#include <glm/geometric.hpp>
#include <glm/gtc/constants.hpp>
#include "common.h"
#include "cmd.h"
#include "cvar.h"
#include "progs.h"
#include "server.h"
#include "console.h"
#include "vr_progs.hpp"
#include "vr_connection.hpp"
#include "vr_shared_world.hpp"
#include "vr_weight.hpp"
#include "vr_climb.hpp"
#include "vr_testkit.hpp"

#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Exp.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/Fmod.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Pow.hpp"
#include "Zancle/Math/Sin.hpp"
#include "vr_api_core.h"
#include "vr_api_host.h"
#include "vr_api_phys.h"
#include "vr_api_progs.h"


namespace qvr::fatigue
{
namespace
{

using namespace progs;

// An explicit test command selects the connection to hold. Reset on disconnect, including slot reuse.
struct StaminaHold
{
    float share = -1.f;
};
seat::PerConnection<StaminaHold, seat::Replication::Authoritative> holds{"stamina test"};

// The infinite stamina cheat (infstamina): per connection, cleared as he joins and leaves.
struct StaminaCheat
{
    bool on = false;
};
seat::PerConnection<StaminaCheat, seat::Replication::Authoritative> cheats{"infinite stamina"};

[[nodiscard]] bool hasStamina()
{
    const FieldOffsets& f = fields();
    return bindings().isVrProgs && f.vr_stamina_used >= 0 && f.vr_stamina_time >= 0;
}

// The game's stamina to `share` (0..1), none coming back for vr_parry_stamina_delay. On the server's VM.
void setStamina(edict_t* ent, float share)
{
    const FieldOffsets& f              = fields();
    fieldFloat(ent, f.vr_stamina_used) = progs::staminaMax() * (1.f - za::clamp(share, 0.f, 1.f));
    fieldFloat(ent, f.vr_stamina_time) = static_cast<float>(qcvm->time);
}

// vr_stamina_set <0..1>: the game's stamina at that share (0: none, 1: rested); with vr_debug_stamina_hold, kept there.
void set_f()
{
    if (!sv.active)
    {
        Con_Printf("vr_stamina_set: no local game\n");
        return;
    }
    const ServerVm vm;
    if (edict_t* ent = placementPlayer(Cmd_LocalSeat()); ent && hasStamina())
    {
        const float before = progs::staminaLeft(ent) / progs::staminaMax();
        if (Cmd_Argc() < 2)
        {
            Con_Printf("vr_stamina_set <0..1>: the stamina now %.2f\n", before);
        }
        else
        {
            const float share = za::clamp(Q_atof(Cmd_Argv(1)), 0.f, 1.f);
            setStamina(ent, share);
            if (vr_debug_stamina_hold.value)
                holds.get(clientSlot(ent)).share = share;
            Con_Printf("stamina: %.2f (was %.2f)%s\n", share, before, vr_debug_stamina_hold.value ? ", held" : "");
        }
    }
    else
    {
        Con_Printf("vr_stamina_set: no Quake VR progs\n");
    }
}

} // namespace

bool infinite(const edict_t* ent)
{
    const int slot = clientSlot(ent);
    return slot >= 0 && cheats.get(slot).on;
}

void setInfinite(const edict_t* ent, bool on)
{
    const int slot = clientSlot(ent);
    if (slot < 0)
        return;
    cheats.get(slot).on = on;
    if (on && hasStamina())
        fieldFloat(const_cast<edict_t*>(ent), fields().vr_stamina_used) = 0.f; // full at once (the gadget, the weight)
}

namespace
{

// vr_stamcheat_test <on|off|refused> (stamcheat): the infinite stamina cheat, on a local game's first player, after
// the script typed `infstamina` (on: in single player or co-op; refused: in deathmatch, where god is refused too; off:
// not typed). With the pool turned on (every stamina cvar 1, put back at the end):
//   1  the cheat's state: on as typed (waited for: the command goes to the server), off, or refused (a second's wait);
//   2  each spend at its own cost through the game's own entry points: a one- and a two-handed parry (QC
//      VR_Stamina_Parry), a shove, a blow, a punch, a kick, a slide, a wall jump and the grapple's reel (VR_Stamina_Effort,
//      which they all pay through): on, the stamina stays full and each is paid in full; off or refused, it drops;
//   3  the run with none left (vr_stamina_set 0, a frame for the progs): on, the full walking speed and the gadget's
//      row full (VR_Melee_Hud's share); off, slower and empty;
//   4  climbing (the script starts vr_rope_flat_test: the rope walked into and hung from): two seconds hanging, the
//      least stamina and the gadget's row then: on, full and not draining; off, drained (not run when refused).
// Ends on "stamcheat_test: N passed, M failed"; 30 s at most (FAIL timed out).
constexpr const char* cheatTestName = "stamcheat_test";
cvar_t* const cheatTestCvars[]{&vr_parry_stamina, &vr_shove_stamina, &vr_strike_stamina, &vr_climb_stamina, &vr_stamina_speed};
constexpr int cheatTestCvarCount = static_cast<int>(sizeof(cheatTestCvars) / sizeof(cheatTestCvars[0]));

enum class CheatStep
{
    Idle,
    Wait,  // for the cheat's state
    Tired, // a frame after vr_stamina_set 0: the run and the gadget
    Climb, // hanging from the rope
};

struct CheatTest
{
    CheatStep      step{CheatStep::Idle};
    int            mode{0};  // 0 off, 1 on, 2 refused
    int            slot{-1}; // the client slot of the player who typed it (vr_stamina_set's: placementPlayer)
    int            frames{0}, hung{0};
    float          least{0.f};
    int            hudLeast{100};
    bool           hudDrain{false};
    testkit::Tally tally;
    char           was[cheatTestCvarCount][32]{};
};
seat::SharedWorld<CheatTest, seat::Replication::Authoritative> cheatTests{"stamina cheat test"};
[[nodiscard]] CheatTest&                                       cheatTest()
{
    return cheatTests.get();
}

[[nodiscard]] edict_t* cheatTestPlayer()
{
    const int s = cheatTest().slot;
    return s >= 0 && s < svs.maxclients && svs.clients[s].active ? svs.clients[s].edict : nullptr;
}

// The gadget's stamina row as the progs last set it (VR_Melee_Hud: 128 + the percent left; 65536: hanging drains it).
[[nodiscard]] int hudPercent(edict_t* ent, bool& drain)
{
    const int hud = static_cast<int>(fieldFloatOr(ent, fields().vr_melee_hud, 0.f));
    drain         = (hud & 65536) != 0;
    return (hud & 128) ? (hud & 127) : -1;
}

// QC VR_Stamina_Parry(p, hand, twoHanded) as a weapon's parry pays it (the caller's self, parameters and return kept).
void parry(edict_t* p, bool twoHanded)
{
    const func_t fn = findFunction("VR_Stamina_Parry");
    if (!fn)
        return;
    const int   self = pr_global_struct->self;
    const int   p0   = G_INT(OFS_PARM0);
    const float p1 = G_FLOAT(OFS_PARM1), p2 = G_FLOAT(OFS_PARM2);
    syncGameTime();
    pr_global_struct->self = EDICT_TO_PROG(p);
    G_INT(OFS_PARM0)       = EDICT_TO_PROG(p);
    G_FLOAT(OFS_PARM1)     = 1.f;
    G_FLOAT(OFS_PARM2)     = twoHanded ? 1.f : 0.f;
    PR_ExecuteProgram(fn);
    pr_global_struct->self = self;
    G_INT(OFS_PARM0)       = p0;
    G_FLOAT(OFS_PARM1) = p1, G_FLOAT(OFS_PARM2) = p2;
}

void cheatTestEnd()
{
    for (int i = 0; i < cheatTestCvarCount; ++i)
        Cvar_SetQuick(cheatTestCvars[i], cheatTest().was[i]);
    cheatTest().tally.verdict(cheatTestName);
    cheatTest().step = CheatStep::Idle;
}

// 2: each spend, at full stamina.
void cheatTestSpends(edict_t* ent)
{
    auto&       t    = cheatTest().tally;
    const bool  on   = cheatTest().mode == 1;
    const float most = staminaMax();
    const auto  cost = [](float c)
    {
        return c > 0.f ? c : 10.f; // (a cost at 0: the same path at a cost of its own)
    };
    const struct
    {
        const char* what;
        float       cost;
        int         parry; // 0: an effort; 1: a one-handed parry; 2: a two-handed one
    } spends[]{{"a parry, one hand", cost(vr_parry_stamina_cost.value), 1},
               {"a parry, two hands", cost(vr_parry_stamina_cost_2h.value), 2},
               {"a shove", cost(vr_shove_stamina_cost.value), 0},
               {"a blow, one hand", cost(vr_strike_stamina_cost.value), 0},
               {"a punch", cost(vr_strike_stamina_punch.value), 0},
               {"a kick", cost(2.f * vr_shove_stamina_cost_2h.value * vr_flat_kick_stamina.value), 0},
               {"a slide", cost(vr_flat_slide_stamina.value), 0},
               {"a wall jump", cost(vr_walljump_stamina.value), 0},
               {"grapple reel", cost(0.25f * vr_grapple_stamina.value), 0}};
    for (const auto& s : spends)
    {
        setStamina(ent, 1.f);
        const float before = progs::staminaLeft(ent);
        float       share  = 1.f;
        if (s.parry)
            parry(ent, s.parry == 2);
        else
            share = staminaEffort(ent, s.cost, s.what);
        const float after = progs::staminaLeft(ent);
        Con_Printf("%s: %s (cost %.1f): %.1f -> %.1f of %.0f, paid %.2f\n", cheatTestName, s.what, s.cost, before, after, most, share);
        if (on)
            t.check(after >= most - 0.001f && share >= 0.999f,
                    cheatTestName,
                    va("%s spent stamina with the cheat on (%.1f -> %.1f)", s.what, before, after));
        else
            t.check(after <= before - 0.9f * za::min(s.cost, before),
                    cheatTestName,
                    va("%s spent no stamina with the cheat off (%.1f -> %.1f, cost %.1f)", s.what, before, after, s.cost));
    }
    setStamina(ent, 0.f); // (3: tired, a frame for the progs' gadget row)
}

void cheatTestFrame()
{
    auto& c = cheatTest();
    if (c.step == CheatStep::Idle)
        return;
    edict_t* ent = cheatTestPlayer();
    if (!ent || !hasStamina())
    {
        c.tally.check(false, cheatTestName, "the game ended");
        cheatTestEnd();
        return;
    }
    auto&      t  = c.tally;
    const bool on = c.mode == 1;
    c.frames++;
    if (c.frames > 72 * 30)
    {
        t.check(false, cheatTestName, va("timed out (step %d, %d frames hanging)", static_cast<int>(c.step), c.hung));
        cheatTestEnd();
        return;
    }
    switch (c.step)
    {
        case CheatStep::Wait:
            // (on: the typed command reaches the server in a frame or two; refused or off: a second to be sure)
            if (on ? !infinite(ent) && c.frames < 72 : c.frames < 72)
                return;
            t.check(infinite(ent) == on,
                    cheatTestName,
                    va("the cheat is %s, expected %s", infinite(ent) ? "on" : "off", on ? "on" : "off"));
            Con_Printf("%s: the cheat %s after %d frames\n", cheatTestName, infinite(ent) ? "on" : "off", c.frames);
            cheatTestSpends(ent);
            c.step = CheatStep::Tired;
            return;
        case CheatStep::Tired:
        {
            bool        drain = false;
            const int   pct   = hudPercent(ent, drain);
            const float speed = VR_StaminaSpeedScale(ent);
            Con_Printf("%s: none left: the run x%.2f, the gadget's row %d%%\n", cheatTestName, speed, pct);
            if (on)
            {
                t.check(speed >= 0.999f, cheatTestName, va("the run slowed with the cheat on (x%.2f)", speed));
                t.check(pct == 100, cheatTestName, va("the gadget's row is %d%% with the cheat on", pct));
            }
            else
            {
                t.check(speed < 0.999f, cheatTestName, va("the run did not slow with none left (x%.2f)", speed));
                t.check(pct >= 0 && pct <= 1, cheatTestName, va("the gadget's row is %d%% with none left", pct));
            }
            setStamina(ent, 1.f);
            if (c.mode == 2)
            {
                cheatTestEnd();
                return;
            }
            c.least = staminaMax();
            c.step  = CheatStep::Climb;
            return;
        }
        case CheatStep::Climb:
        {
            if (!climb::climbing(ent))
                return;
            bool      drain = false;
            const int pct   = hudPercent(ent, drain);
            c.least         = za::min(c.least, progs::staminaLeft(ent));
            c.hudLeast      = c.hung > 2 ? za::min(c.hudLeast, pct) : c.hudLeast; // (the progs' row a frame behind)
            c.hudDrain      = c.hudDrain || (c.hung > 2 && drain);
            if (++c.hung < 144)
                return;
            const float most = staminaMax();
            Con_Printf("%s: hung %d frames: the least stamina %.1f of %.0f, the gadget's row %d%%%s\n",
                       cheatTestName,
                       c.hung,
                       c.least,
                       most,
                       c.hudLeast,
                       c.hudDrain ? ", draining" : "");
            if (on)
                t.check(c.least >= most - 0.001f && c.hudLeast == 100 && !c.hudDrain,
                        cheatTestName,
                        "climbing spent stamina with the cheat on");
            else
                t.check(c.least < most - 1.f && c.hudDrain, cheatTestName, "climbing spent no stamina with the cheat off");
            cheatTestEnd();
            return;
        }
        case CheatStep::Idle:
            return;
    }
}

QVR_DEBUG_CMD void cheatTest_f()
{
    const char*    mode = Cmd_Argc() > 1 ? Cmd_Argv(1) : "";
    const int      m    = !q_strcasecmp(mode, "on")        ? 1
                          : !q_strcasecmp(mode, "refused") ? 2
                          : !q_strcasecmp(mode, "off")     ? 0
                                                           : -1;
    const ServerVm vm;
    edict_t*       who = placementPlayer(Cmd_LocalSeat());
    if (m < 0 || !who || !hasStamina())
    {
        Con_Printf(
            "%s: FAIL usage: vr_stamcheat_test on|off|refused in a local game of the Quake VR progs (after "
            "`infstamina` for on and refused; then vr_rope_flat_test on vrropes, flat-screen, for the climb)\n",
            cheatTestName);
        testkit::verdict(cheatTestName, 0, 1);
        return;
    }
    cheatTest()      = CheatTest{};
    cheatTest().mode = m;
    cheatTest().slot = clientSlot(who);
    for (int i = 0; i < cheatTestCvarCount; ++i)
    {
        q_strlcpy(cheatTest().was[i], cheatTestCvars[i]->string, sizeof(cheatTest().was[i]));
        Cvar_SetQuick(cheatTestCvars[i], "1");
    }
    cheatTest().step = CheatStep::Wait;
}

} // namespace

void serverFrame()
{
    if (!sv.active || !hasStamina())
        return;
    const progs::ServerVm vm;
    cheatTestFrame();
    // The infinite stamina's players: full (a spend nothing guards, a test's vr_stamina_set; the gadget shows it full).
    for (int slot = 0; slot < svs.maxclients && slot < MAX_SCOREBOARD; ++slot)
    {
        const auto& client = svs.clients[slot];
        if (client.active && client.edict && cheats.get(slot).on)
            fieldFloat(client.edict, fields().vr_stamina_used) = 0.f;
    }
    if (!vr_debug_stamina_hold.value)
        return;
    for (int slot = 0; slot < svs.maxclients; ++slot)
    {
        float& share  = holds.get(slot).share;
        auto&  client = svs.clients[slot];
        if (!client.active || !client.edict)
            continue;
        if (share < 0.f)
        {
            // With no explicit target the debug toggle tracks the primary local player only.
            if (progs::loopbackSeat(client.edict) != 0)
                continue;
            share = progs::staminaLeft(client.edict) / progs::staminaMax();
        }
        setStamina(client.edict, share);
    }
}

void registerCommands()
{
    Cvar_SetCallback(&vr_debug_stamina_hold,
                     [](cvar_t* var)
    {
        if (!var->value)
            for (int i = 0; i < MAX_SCOREBOARD; ++i)
                holds.get(i) = {};
    });
    Cmd_AddCommand("vr_stamina_set", set_f);
    Cmd_AddCommand("vr_stamcheat_test", cheatTest_f);
}

} // namespace qvr::fatigue

extern "C" int VR_InfiniteStamina(edict_t* ent)
{
    return qvr::fatigue::infinite(ent) ? 1 : 0;
}

extern "C" void VR_SetInfiniteStamina(edict_t* ent, int on)
{
    const qvr::progs::ServerVm vm;
    qvr::fatigue::setInfinite(ent, on != 0);
}

extern "C" cvar_t sv_maxspeed; // sv_user.c

// SV_AirMove (walking, and in the air): tired, the most speed the stick moves you at (sv_maxspeed) times this. This
// player's own stamina, as the progs sent it last frame (.vr_melee_hud: the pool on; .vr_stamina_used: what is spent).
// 1 without the VR progs, with the pool off, or rested above vr_weight_stamina_from.
extern "C" float VR_StaminaSpeedScale(edict_t* ent)
{
    using namespace qvr;
    using namespace qvr::progs;
    if (!ent || !bindings().isVrProgs)
    {
        return 1.f;
    }
    const FieldOffsets& f     = fields();
    const bool          on    = (static_cast<int>(fieldFloatOr(ent, f.vr_melee_hud, 0.f)) & 128) != 0;
    const float         left  = on ? progs::staminaLeft(ent) / staminaMax() : 1.f; // (the QC's pool: progs::staminaMax)
    const float         scale = fatigue::speedScaleFor(left);
    return scale;
}

// SV_AirMove: holding the hammer or the mace (QC .vr_heavy_move, vr_admelee_heavy_speed), times the most walking speed.
// 1 without the VR progs or when it is unset.
extern "C" float VR_HeavyMoveScale(edict_t* ent)
{
    using namespace qvr::progs;
    if (!ent || !bindings().isVrProgs)
    {
        return 1.f;
    }
    const float share = fieldFloatOr(ent, fields().vr_heavy_move, 1.f);
    return share > 0.f && share < 1.f ? share : 1.f;
}
