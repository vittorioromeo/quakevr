#include "vr_clientprefs.hpp"
#include "q_types.h"
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/geometric.hpp>
#include "q_limits.h"
#include "common.h"
#include "cvar.h"
#include "protocol.h"
#include "cmd.h"
#include "progs.h"
#include "server.h"
#include "console.h"
#include "host.h"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Lround.hpp"


#include "cvars/vr_cvars_net.hpp"
#include "vr_cvars_util.hpp"
#include "vr_grip.hpp"
#include "vr_gripfit.hpp"
#include "vr_held.hpp"
#include "vr_heldpose.hpp"
#include "vr_moveguard.hpp"
#include "vr_progs.hpp"
#include "vr_tunables_api.hpp"
#include "vr_mem.hpp"
#include "Zancle/Base/IsFinite.hpp"
#include "Zancle/Base/Memcpy.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strlen.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"


#include "vr_prefs_wire.hpp"
#include "vr_connection.hpp"
#include "vr_shared_world.hpp"
namespace qvr::clientprefs
{
using namespace wire;
namespace
{

struct Received
{
    glm::vec4 fist[2][maxFistSpheres]{};
    float     values[prefCount]{};
    bool      has{};
};
seat::PerConnection<Received, seat::Replication::Authoritative> received{"client preferences"};
seat::SharedWorld<Catalogue, seat::Replication::Replicated>     settings{"preference cvars"};
// The slot of player edict number `num` whose preferences the server has, or -1.
[[nodiscard]] int slotWithPrefs(int num)
{
    const int slot = progs::clientSlotOfNum(num);
    return slot >= 0 && received.get(slot).has ? slot : -1;
}

constexpr float prefMost = 1e9f; // a preference's magnitude at most (none is near it)

// "vr_prefs <version> <count> <value>...": a client's preferences (send), kept for his slot.
void prefs_f()
{
    if (cmd_source != src_client || !sv.active || !host_client)
    {
        return;
    }
    const int slot = static_cast<int>(host_client - svs.clients);
    if (slot < 0 || slot >= MAX_SCOREBOARD || Q_atoi(Cmd_Argv(1)) != prefsCommandVersion ||
        Q_atoi(Cmd_Argv(2)) != prefCount || Cmd_Argc() != 3 + prefCount)
    {
        return;
    }
    for (int i = 0; i < prefCount; i++)
    {
        const float v = Q_atof(Cmd_Argv(3 + i));
        // (not finite: 0 -- Q_atof gives infinity for a number of 40 digits; and within what an int holds: the rates
        // are cast to one, vr_netsnap.cpp, vr_voicerelay.cpp)
        received.get(slot).values[i] = ZA_ISFINITE(v) ? za::clamp(v, -prefMost, prefMost) : 0.f;
    }
    received.get(slot).has = true;
}

[[nodiscard]] int hexDigit(char c)
{
    return c >= '0' && c <= '9'   ? c - '0'
           : c >= 'a' && c <= 'f' ? c - 'a' + 10
           : c >= 'A' && c <= 'F' ? c - 'A' + 10
                                  : -1;
}

// "vr_rig <version> <hand> <total> <first> <hex>|-": spheres `first`... of a client's fist of that hand (sendRig); with
// the last, the whole fist kept for his slot (held::setPlayerFist).
void rig_f()
{
    if (cmd_source != src_client || !sv.active || !host_client || Cmd_Argc() != 6 || Q_atoi(Cmd_Argv(1)) != rigCommandVersion)
    {
        return;
    }
    const int slot = static_cast<int>(host_client - svs.clients);
    const int hand = Q_atoi(Cmd_Argv(2));
    if (slot < 0 || slot >= MAX_SCOREBOARD || (hand != 0 && hand != 1))
    {
        return;
    }
    const int   total = Q_atoi(Cmd_Argv(3));
    const int   first = Q_atoi(Cmd_Argv(4));
    const char* hex   = Cmd_Argv(5);
    const int   len   = !ZA_STRCMP(hex, "-") ? 0 : static_cast<int>(ZA_STRLEN(hex));
    if (total < 0 || total > maxFistSpheres || first < 0 || first > total || len % 16 != 0 || len / 16 > total - first)
    {
        return;
    }
    {
        // Each sphere a hand's size (vr_moveguard.hpp): its centre near the hand's point, its radius a finger's or a
        // palm's; a bigger one is held to it and counted (a fist of 500-unit spheres grabbed and shoved a room).
        const float upm     = moveguard::unitsPerMetre(moveguard::slotScale(slot));
        int         bounded = 0;
        for (int s = 0; s < len / 16; s++)
        {
            float c[4];
            for (int k = 0; k < 4; k++)
            {
                int u = 0;
                for (int d = 0; d < 4; d++)
                {
                    const int x = hexDigit(hex[s * 16 + k * 4 + d]);
                    if (x < 0)
                    {
                        return;
                    }
                    u = u * 16 + x;
                }
                c[k] = static_cast<float>(static_cast<short>(static_cast<unsigned short>(u))) / rigStep;
            }
            const glm::vec3 centre = moveguard::within(glm::vec3{c[0], c[1], c[2]}, moveguard::fistReachMetres * upm, bounded);
            const float radius = za::min(za::max(c[3], 0.f), moveguard::fistRadiusMetres * upm);
            bounded += radius < c[3] ? 1 : 0;
            received.get(slot).fist[hand][first + s] = glm::vec4{centre, radius};
        }
        moveguard::countFist(slot, bounded);
    }
    if (first + len / 16 == total)
    {
        za::Vector<glm::vec4> spheres;
        for (int s = 0; s < total; s++)
        {
            spheres.pushBack(received.get(slot).fist[hand][s]);
        }
        held::setPlayerFist(slot, hand, spheres);
    }
}

// "vr_rigframe <version> <hand> <40 values>": a client's measured frame of that hand and its rig (sendFrame), kept for
// his slot (grip::setPlayerFrame, gripfit::setPlayerRig). Values out of reach (not numbers, farther than a hand) leave
// them as they were.
void rigFrame_f()
{
    if (cmd_source != src_client || !sv.active || !host_client || Cmd_Argc() != 3 + rigFrameValueCount ||
        Q_atoi(Cmd_Argv(1)) != rigFrameCommandVersion)
    {
        return;
    }
    const int slot = static_cast<int>(host_client - svs.clients);
    const int hand = Q_atoi(Cmd_Argv(2));
    if (slot < 0 || slot >= MAX_SCOREBOARD || (hand != 0 && hand != 1))
    {
        return;
    }
    float v[rigFrameValueCount];
    for (int i = 0; i < rigFrameValueCount; i++)
    {
        v[i] = Q_atof(Cmd_Argv(3 + i));
        if (!(za::abs(v[i]) <= (i < frameValueCount ? 32.f : 64.f)))
        {
            return;
        }
    }
    gripfit::PlayerRig rig;
    const float*       r = v + frameValueCount;
    for (int c = 0; c < 4; c++)
    {
        rig.rigToHand[c] = glm::vec4{r[c * 3], r[c * 3 + 1], r[c * 3 + 2], c == 3 ? 1.f : 0.f};
    }
    for (int f = 0; f < gripfit::rigFingers; f++)
    {
        rig.shift[f] = {r[12 + f * 3], r[12 + f * 3 + 1], r[12 + f * 3 + 2]};
    }
    // (a matrix with no turn in it: none measured)
    rig.valid = glm::length(glm::vec3{rig.rigToHand[0]}) > 1e-4f && glm::length(glm::vec3{rig.rigToHand[1]}) > 1e-4f &&
                glm::length(glm::vec3{rig.rigToHand[2]}) > 1e-4f;
    gripfit::setPlayerRig(slot, hand, rig.valid ? rig : gripfit::PlayerRig{});
    grip::HandFrame f;
    f.measured      = true;
    f.palm          = {v[0], v[1], v[2]};
    f.palmNormal    = {v[3], v[4], v[5]};
    f.channelPoint  = {v[6], v[7], v[8]};
    f.channelDir    = {v[9], v[10], v[11]};
    f.channelRadius = za::max(v[12], 0.f);
    if (glm::length(f.palmNormal) < 0.5f || glm::length(f.channelDir) < 0.5f)
    {
        return;
    }
    f.palmNormal = glm::normalize(f.palmNormal);
    f.channelDir = glm::normalize(f.channelDir);
    grip::setPlayerFrame(slot, hand, f);
}

// "vr_mp_prefs_qc <self> <other> <cvar>": the server's QC read of a preference (cvar_hget: forQc) with self and other
// those entity numbers ("mp_prefs_qc:", the harness's mp_prefs: a player without preferences -- a bot, a slot whose
// have not come -- reads the server's, never other's).
void prefsQc_f()
{
    if (Cmd_Argc() != 4 || !sv.active)
    {
        Con_Printf(
            "vr_mp_prefs_qc <self> <other> <cvar>: cvar_hget's value of a per-player preference with those self, other\n");
        return;
    }
    const cvar_t* var  = Cvar_FindVar(Cmd_Argv(3));
    const int     pref = indexOf(var);
    const int     self = Q_atoi(Cmd_Argv(1)), other = Q_atoi(Cmd_Argv(2));
    if (pref < 0 || self < 0 || other < 0 || self >= sv.qcvm.num_edicts || other >= sv.qcvm.num_edicts)
    {
        Con_Printf("vr_mp_prefs_qc: %s is no per-player preference, or no such entity\n", Cmd_Argv(3));
        return;
    }
    const progs::ServerVm vm;
    const int             oldSelf = pr_global_struct->self, oldOther = pr_global_struct->other;
    pr_global_struct->self  = self * qcvm->edict_size;
    pr_global_struct->other = other * qcvm->edict_size;
    const float v           = forQc(pref, var);
    pr_global_struct->self  = oldSelf;
    pr_global_struct->other = oldOther;
    Con_Printf("mp_prefs_qc: self=%d other=%d name=%s value=%g server=%g\n", self, other, var->name, v, var->value);
}

} // namespace


const Catalogue& catalogue()
{
    auto& prefs = settings.get();
    if (prefs.resolved)
    {
        return prefs;
    }
    for (int i = 0; i < prefCount; i++)
    {
        const cvar_t* var = Cvar_FindVar(prefNames[i]);
        prefs.vars[i]     = var ? var : tunableFind(prefNames[i]);
    }
    prefs.resolved = true;
    // The list against the settings' kinds (vr_cvars.inc's QVR_PREF): each setting of it says QVR_PREF (a tuning
    // constant has no row to say it), and none says it that is not in it.
    for (int i = 0; i < prefCount; i++)
    {
        if (prefs.vars[i] && Cvar_FindVar(prefNames[i]) && cvars::kindOf(prefs.vars[i]) != cvars::Kind::Pref)
        {
            Con_Warning("vr_clientprefs: %s is a per-player preference, but its vr_cvars.inc row says %s\n",
                        prefNames[i],
                        cvars::kindName(cvars::kindOf(prefs.vars[i])));
        }
    }
    cvars::forEachWithKind([&](const cvar_t* var, cvars::Kind kind)
    {
        bool listed = false;
        for (int i = 0; i < prefCount && !listed; i++)
        {
            listed = prefs.vars[i] == var;
        }
        if (kind == cvars::Kind::Pref && !listed)
        {
            Con_Warning("vr_clientprefs: %s says QVR_PREF in vr_cvars.inc but is not in the preferences sent (prefNames)\n",
                        var->name);
        }
    });

    return prefs;
}
void printReceived()
{
    const auto& prefs = catalogue();
    if (sv.active)
    {
        for (int slot = 0; slot < svs.maxclients && slot < MAX_SCOREBOARD; slot++)
        {
            if (!svs.clients[slot].active)
            {
                continue;
            }
            const edict_t* player = svs.clients[slot].edict;
            Con_Printf("mp_prefs_sv: ent=%d has=%d fist0=%d fist1=%d fistsum0=%.3f fistsum1=%.3f fistgrabs=%d",
                       slot + 1,
                       received.get(slot).has ? 1 : 0,
                       static_cast<int>(held::fistOf(player, 0).size()),
                       static_cast<int>(held::fistOf(player, 1).size()),
                       fistSum(held::fistOf(player, 0)),
                       fistSum(held::fistOf(player, 1)),
                       held::playerFistGrabs(slot));
            for (int h = 0; h < 2; h++)
            {
                const grip::HandFrame    f = grip::handFrameOf(player, h, h == 0);
                const gripfit::PlayerRig r = gripfit::playerRig(slot, h);
                Con_Printf(" frame%d=%d framesum%d=%.3f rig%d=%d rigsum%d=%.3f",
                           h,
                           f.measured ? 1 : 0,
                           h,
                           frameSum(f),
                           h,
                           r.valid ? 1 : 0,
                           h,
                           handRigSum(r));
            }
            Con_Printf(" rigpts=%d", gripfit::rigPointCount());
            int same = 0;
            for (int i = 0; i < prefCount && received.get(slot).has; i++)
            {
                if (received.get(slot).values[i] != (prefs.vars[i] ? prefs.vars[i]->value : 0.f))
                {
                    Con_Printf(" %s=%g", prefNames[i], received.get(slot).values[i]);
                }
                else
                {
                    same++;
                }
            }
            Con_Printf(" same=%d\n", same);
        }
    }
}

int indexOf(const cvar_t* var)
{
    if (var == &vr_net_rate)
    {
        return netRatePref; // (the per-frame one: no search)
    }
    const auto& prefs = catalogue();
    for (int i = 0; i < prefCount; i++)
    {
        if (var && prefs.vars[i] == var)
        {
            return i;
        }
    }
    return -1;
}

float value(int pref, const cvar_t* var, const edict_t* player)
{
    if (pref >= 0 && pref < prefCount && player && sv.active && qcvm == &sv.qcvm) // (a slot without them: the own)
    {
        const int slot = progs::clientSlot(player);
        if (slot >= 0 && received.get(slot).has)
        {
            return received.get(slot).values[pref];
        }
    }
    return var ? var->value : 0.f;
}

float of(const cvar_t& var, const edict_t* player)
{
    return value(indexOf(&var), &var, player);
}

float forQc(int pref, const cvar_t* var)
{
    if (pref >= 0 && pref < prefCount && sv.active && qcvm == &sv.qcvm)
    {
        for (const int e : {pr_global_struct->self, pr_global_struct->other})
        {
            const int num  = e / qcvm->edict_size;
            const int slot = slotWithPrefs(num);
            if (slot >= 0)
            {
                return received.get(slot).values[pref];
            }
            if (progs::clientSlotOfNum(num) >= 0)
            {
                break; // (self a player -- a bot, one whose preferences have not come: the server's, never other's)
            }
        }
    }
    return var ? var->value : 0.f;
}

void serverReset(int slot)
{
    if (slot >= 0 && slot < MAX_SCOREBOARD)
    {
        held::setPlayerFist(slot, 0, {});
        held::setPlayerFist(slot, 1, {});
        grip::setPlayerFrame(slot, 0, {});
        grip::setPlayerFrame(slot, 1, {});
        gripfit::setPlayerRig(slot, 0, {});
        gripfit::setPlayerRig(slot, 1, {});
        if (slot == ownSlot())
        {
            heldpose::sendLocalOnJoin(slot);
            publishOwn(0);
            publishOwn(1);
        }
    }
}


void serverCommands()
{
    Cmd_AddCommand("vr_mp_prefs_qc", prefsQc_f);
    Cmd_AddCommand_ClientCommand("vr_prefs", prefs_f);
    Cmd_AddCommand_ClientCommand("vr_rig", rig_f);
    Cmd_AddCommand_ClientCommand("vr_rigframe", rigFrame_f);
}
} // namespace qvr::clientprefs
