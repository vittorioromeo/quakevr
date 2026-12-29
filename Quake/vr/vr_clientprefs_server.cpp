#include "Zancle/Base/IntTypes.hpp"
#include "vr_clientprefs.hpp"
#include "vr_server.hpp"
#include "vr_progs.hpp"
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
#include "vr_local_pose.hpp"
#include "vr_mpavatar_cal.hpp"
#include "vr_player_dimensions.hpp"
#include "vr_grip.hpp"
#include "vr_gripfit.hpp"
#include "vr_held.hpp"
#include "vr_heldpose_wire.hpp"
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
    LegFit    legs[2]; // one revision of overlap for moves already in flight
    glm::vec4 fist[2][maxFistSpheres]{};
    float     values[prefCount]{};
    bool      has{};
};
seat::PerConnection<Received, seat::Replication::Authoritative> received{"client preferences"};

constexpr float prefMost = 1e9f; // a preference's magnitude at most (none is near it)

[[nodiscard]] int hexDigit(char c)
{
    return c >= '0' && c <= '9'   ? c - '0'
           : c >= 'a' && c <= 'f' ? c - 'a' + 10
           : c >= 'A' && c <= 'F' ? c - 'A' + 10
                                  : -1;
}

void storeLegs(int slot, const VrLegs& legs)
{
    received.get(slot).legs[legs.revision & 1].save(legs);
}

void legFit_f()
{
    if (cmd_source != src_client || !sv.active || !host_client || Cmd_Argc() != 3)
        return;
    const int   slot     = static_cast<int>(host_client - svs.clients);
    const int   revision = Q_atoi(Cmd_Argv(1));
    const char* hex      = Cmd_Argv(2);
    if (slot < 0 || slot >= MAX_SCOREBOARD || revision < 1 || revision > 65535 || ZA_STRLEN(hex) != legDigits)
        return;
    VrLegs legs;
    legs.revision = static_cast<za::U16>(revision);
    for (auto& part : legs.shape)
        for (auto& corner : part)
            for (int k = 0; k < 3; ++k)
            {
                int bits = 0;
                for (int d = 0; d < 4; ++d)
                {
                    const int digit = hexDigit(*hex++);
                    if (digit < 0)
                        return;
                    bits = bits * 16 + digit;
                }
                corner[k] = static_cast<float>(static_cast<short>(bits)) / rigStep;
            }
    storeLegs(slot, legs);
}

// Decode into scratch so an incomplete command cannot change half a player's settings.
void prefs_f()
{
    if (cmd_source != src_client || !sv.active || !host_client || Cmd_Argc() != 3 ||
        Q_atoi(Cmd_Argv(1)) != prefsCommandVersion)
        return;
    const int   slot = static_cast<int>(host_client - svs.clients);
    const char* hex  = Cmd_Argv(2);
    if (slot < 0 || slot >= MAX_SCOREBOARD || ZA_STRLEN(hex) != prefsDigits)
        return;
    float values[prefCount];
    for (float& value : values)
    {
        za::U32 bits = 0;
        for (int digit = 0; digit < 8; ++digit)
        {
            const int nibble = hexDigit(*hex++);
            if (nibble < 0)
                return;
            bits = (bits << 4) | static_cast<za::U32>(nibble);
        }
        ZA_MEMCPY(&value, &bits, sizeof(value));
        if (!ZA_ISFINITE(value) || value < -prefMost || value > prefMost)
            return;
    }
    auto& prefs = received.get(slot);
    ZA_MEMCPY(prefs.values, values, sizeof(values));
    prefs.has = true;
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

// "vr_mp_prefs_of <player> <cvar>": the preference as the server's code reads it for entity `player` ("mp_prefs_of:",
// the harness's mp_prefs): their own; the server's for a player without any (a bot, one just joined) and for no player.
void prefsOf_f()
{
    if (Cmd_Argc() != 3 || !sv.active)
    {
        Con_Printf("vr_mp_prefs_of <player> <cvar>: a per-player preference as the server reads it for that entity\n");
        return;
    }
    const cvar_t* var = Cvar_FindVar(Cmd_Argv(2));
    const int     num = Q_atoi(Cmd_Argv(1));
    if (indexOf(var) < 0 || num < 0 || num >= sv.qcvm.num_edicts)
    {
        Con_Printf("vr_mp_prefs_of: %s is no per-player preference, or no such entity\n", Cmd_Argv(2));
        return;
    }
    const progs::ServerVm vm;
    Con_Printf("mp_prefs_of: ent=%d name=%s value=%g server=%g\n", num, var->name, of(*var, EDICT_NUM(num)), var->value);
}

} // namespace


void restoreLegs(int slot, VrLegs& legs)
{
    const auto& fit = received.get(slot).legs[legs.revision & 1];
    if (!legs.revision || fit.revision != legs.revision)
    {
        legs = {}; // an unreliable move can precede its calibration
        return;
    }
    ZA_MEMCPY(legs.shape, fit.shape, sizeof(legs.shape));
}

void printReceived()
{
    const auto& prefs = catalogue();
    if (sv.active)
    {
        const progs::ServerVm vm;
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
            if (const auto* move = server::clientMove(player); move && move->legs.shown)
                Con_Printf(" legrev=%d legsum=%d legmask=%d", move->legs.revision, legSum(move->legs.shape), move->legs.shown);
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

// The preferences `player` sent, or null: then the server's own.
[[nodiscard]] static const float* sentBy(const edict_t* player)
{
    const int slot = player && sv.active && qcvm == &sv.qcvm ? progs::clientSlot(player) : -1;
    return slot >= 0 && received.get(slot).has ? received.get(slot).values : nullptr;
}

float value(int pref, const cvar_t* var, const edict_t* player)
{
    const float* sent = pref >= 0 && pref < prefCount ? sentBy(player) : nullptr;
    return sent ? sent[pref] : var ? var->value : 0.f;
}

float of(const cvar_t& var, const edict_t* player)
{
    return sentBy(player) ? value(indexOf(&var), &var, player) : var.value; // (no search when none were sent)
}

// Keep the full-precision local sample synchronous. The receiver writes directly
// to the same per-connection storage as the network command handlers.
static bool publish(int                          slot,
                    const heldpose::Placement&   pose,
                    const mpavatar::Calibration& calibration,
                    bool                         flat,
                    float                        interval,
                    mpavatar::Standing           stance)
{
    const bool ready = heldpose::acceptLocal(slot, pose);
    mpavatar::calibration::accept(slot, calibration, flat, interval, stance);
    return ready;
}
void serverCommands()
{
    static constexpr Receiver receiver{.publish          = publish,
                                       .fist             = held::setPlayerFist,
                                       .frame            = grip::setPlayerFrame,
                                       .rig              = gripfit::setPlayerRig,
                                       .legs             = storeLegs,
                                       .printDrawn       = heldpose::printServer,
                                       .printPreferences = printReceived,
                                       .printAvatars     = mpavatar::calibration::printHosted,
                                       .printCalibration = mpavatar::calibration::printSlots};
    attach(receiver);
    Cmd_AddCommand("vr_grip_fit_last", gripfit::last_f);
    Cmd_AddCommand("vr_mp_prefs_of", prefsOf_f);
    Cmd_AddCommand_ClientCommand("vr_prefs", prefs_f);
    Cmd_AddCommand_ClientCommand("vr_rig", rig_f);
    Cmd_AddCommand_ClientCommand("vr_legfit", legFit_f);
    Cmd_AddCommand_ClientCommand("vr_rigframe", rigFrame_f);
}
} // namespace qvr::clientprefs
