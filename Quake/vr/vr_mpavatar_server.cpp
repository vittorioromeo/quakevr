#include "vr_api_core.h"
#include "vr_mpavatar.hpp"
#include "q_types.h"
#include "cvar_type.h"
#include "vr_hand.hpp"
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/mat3x3.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/matrix.hpp>
#include <glm/trigonometric.hpp>
#include <glm/gtc/constants.hpp>
#include <glm/gtc/quaternion.hpp>
#include "q_limits.h"
#include "q_items.h"
#include "strl_fn.h"
#include "common.h"
#include "mathlib.h"
#include "cvar.h"
#include "protocol.h"
#include "cmd.h"
#include "progs.h"
#include "server.h"
#include "host.h"
#include "console.h"
#include "gl_model.h"
#include "Zancle/Base/IntTypes.hpp"
#include "vr_units.hpp"
#include "vr_units_bot.hpp"

#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Lround.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Round.hpp"
#include "vr_climb.hpp"
#include "vr_mpavatar_cal.hpp"
#include "vr_player_dimensions.hpp"
#include "vr_arm_dimensions.hpp"
#include "vr_connection.hpp"
#include "vr_progs.hpp"
#include "vr_server.hpp"
#include "vr_hull.hpp"
#include "vr_slide.hpp"
#include "vr_ragdoll.hpp"
#include "vr_protocol.hpp"
#include "cvars/vr_cvars_mp.hpp"
namespace qvr::mpavatar
{
namespace calibration
{
struct Slot
{
    Calibration value;
    bool        has{};
    Standing    stance{};
    bool        localFlat{};
    bool        dirty{};
    double      nextRelay{};
};
seat::PerConnection<Slot, seat::Replication::Replicated> received{"mpavatar.calibration"};
void                                                     printHosted()
{
    if (sv.active)
    {
        const progs::ServerVm vm; // (server::clientMove: the edicts' numbers)
        for (int i = 0; i < svs.maxclients; i++)
        {
            const client_t& c = svs.clients[i];
            const VrMove*   m = c.active && c.spawned && c.edict ? server::clientMove(c.edict) : nullptr;
            if (!m)
            {
                continue;
            }
            // (as the avatar places them: the drawn hands from the origin his client drew them at, on his entity now)
            const glm::vec3 origin{c.edict->v.origin[0], c.edict->v.origin[1], c.edict->v.origin[2]};
            Con_Printf("mp_avatar_sv: ent=%d", i + 1);
            printVec("head", m->headPos);
            printVec("hand0", origin + m->drawn[0].handOrigin - m->origin);
            printVec("hand1", origin + m->drawn[1].handOrigin - m->origin);
            printVec("rot1", m->drawn[1].handAngles);
            VrDrawnHand q[2] = {m->drawn[0], m->drawn[1]};
            for (VrDrawnHand& h : q)
            {
                for (auto& finger : h.curl)
                {
                    for (float& cv : finger)
                    {
                        cv = quantizedCurl(cv); // (as sent)
                    }
                }
            }
            printCurls("curl0", q[0]);
            printCurls("curl1", q[1]);
            Con_Printf(" flags=%d %d wmdl=%d %d wpn=%d %d\n",
                       m->drawn[0].flags,
                       m->drawn[1].flags,
                       m->drawn[0].weaponModel,
                       m->drawn[1].weaponModel,
                       static_cast<int>(c.edict->v.weapon),
                       static_cast<int>(progs::fieldFloatOr(c.edict, progs::fields().weapon2, 0.f)));
            // (QC's holsterpos for him: B6b)
            for (int slot = 0; slot < VrDrawnHolsters::count; slot++)
            {
                if (glm::vec3 at; server::holsterPoint(c.edict, slot, at))
                {
                    Con_Printf("mp_holster_sv: ent=%d slot=%d at=%.2f %.2f %.2f\n", i + 1, slot, at.x, at.y, at.z);
                }
            }
        }
        int       sent = 0, skipped = 0;
        long long bytes = 0;
        server::avatarCounts(sent, skipped, bytes);
        Con_Printf("mp_avatar_sent: sent=%d skipped=%d bytes=%lld\n", sent, skipped, bytes);
    }
}
[[nodiscard]] bool serverSendsCal()
{
    return sv.active && svs.maxclients > 1 && (sv.protocolflags & PRFL_QUAKEVR) != 0; // (vr_api.h)
}

bool writeCal(sizebuf_t* msg, int slot)
{
    if (msg->cursize + 4 + numCalFields * 2 > msg->maxsize)
    {
        return false; // A local publisher retries next tick.
    }
    MSG_WriteByte(msg, protocol::svc_quakevr);
    MSG_WriteByte(msg, protocol::QVR_SVC_AVATARCAL);
    MSG_WriteByte(msg, slot);
    MSG_WriteByte(msg, received.get(slot).has ? 1 : 0);
    if (received.get(slot).has)
    {
        for (const int v : received.get(slot).value.v)
        {
            MSG_WriteShort(msg, v);
        }
    }
    return true;
}
void printSlots()
{
    if (sv.active)
    {
        const progs::ServerVm vm; // Resolve the flat-mode flag against server edicts even at a console prompt.
        for (int slot = 0; slot < svs.maxclients && slot < MAX_SCOREBOARD; slot++)
        {
            if (received.get(slot).has)
            {
                print("mp_avatar_cal_sv", slot + 1, received.get(slot).value);
                auto*      player = EDICT_NUM(slot + 1);
                const auto d      = serverDimensions(slot, hull::isFlat(player));
                Con_Printf("mp_stance: ent=%d stick=%d tracked=%d\n",
                           slot + 1,
                           static_cast<int>(za::lround(1000.f * hull::crouchStickScale(player))),
                           static_cast<int>(za::lround(1000.f * server::remoteHeadHeight(slot))));
                Con_Printf("mp_avatar_dimensions: ent=%d arm=%d back=%d up=%d out=%d\n",
                           slot + 1,
                           static_cast<int>(za::lround(1000.f * d.armMetres)),
                           static_cast<int>(za::lround(1000.f * d.shoulderShift.x)),
                           static_cast<int>(za::lround(1000.f * d.shoulderShift.y)),
                           static_cast<int>(za::lround(1000.f * d.shoulderShift.z)));
            }
        }
    }
}

// Both transports supply the same bounded calibration. Flat mode is known locally
// before the first move. Remote players supply that bit through their move.
void accept(int slot, const Calibration& c, bool localFlat, float relayInterval, Standing stance)
{
    auto& player     = received.get(slot);
    player.localFlat = localFlat;
    player.stance    = stance;
    if (!player.has || !(player.value == c))
    {
        player.value = c;
        player.has   = true;
        player.dirty = serverSendsCal();
    }
    // Local simulation sees this tick's values. Only the reliable broadcast is paced.
    // Remote senders already apply their interval before sending a command.
    if (player.dirty && realtime >= player.nextRelay && writeCal(&sv.reliable_datagram, slot))
    {
        player.dirty     = false;
        player.nextRelay = realtime + static_cast<double>(za::max(relayInterval, 0.f));
    }
}

// "vr_avatarcal <version> <field>...": a client's calibration (sendCalibration), kept for his slot and, changed, passed
// on to every client.
void avatarcal_f()
{
    if (cmd_source != src_client || !sv.active || !host_client)
    {
        return;
    }
    const int slot = static_cast<int>(host_client - svs.clients);
    if (slot < 0 || slot >= MAX_SCOREBOARD || Cmd_Argc() != 2 + numCalFields || Q_atoi(Cmd_Argv(1)) != calCommandVersion)
    {
        return;
    }
    Calibration c;
    for (int i = 0; i < numCalFields; i++)
    {
        c.v[i] = clampValue(i, Q_atoi(Cmd_Argv(2 + i)));
    }
    // The map's default floor until a tracked move supplies the height above this player's own floor.
    const float upm = units::perMetre * (static_cast<float>(c.v[calScale]) / 1000.f);
    accept(slot, c, false, 0.f, {upm, upm * (static_cast<float>(c.v[calHeight]) / 1000.f), -22.f});
}

} // namespace calibration

using namespace calibration;
bool serverWorldScale(int slot, float& scale)
{
    constexpr int scaleField = calScale; // (calFields' "scale": thousandths)
    static_assert(scaleField < numCalFields);
    if (slot < 0 || slot >= MAX_SCOREBOARD || !received.get(slot).has)
    {
        return false;
    }
    scale = static_cast<float>(received.get(slot).value.v[scaleField]) / 1000.f;
    return true;
}

Standing standing(int slot)
{
    if (slot >= 0 && slot < MAX_SCOREBOARD && received.get(slot).has)
        return received.get(slot).stance;
    const float upm = units::perMetre * units::defaultWorldScale();
    return {upm, units::modelEyeHeight * upm, -22.f};
}

float serverMetresToUnits(int slot)
{
    float scale;
    return units::perMetre * (serverWorldScale(slot, scale) ? scale : units::defaultWorldScale());
}

PlayerDimensions serverDimensions(int slot, bool flat)
{
    if (slot < 0 || slot >= MAX_SCOREBOARD || !received.get(slot).has)
        return {units::perMetre * units::defaultWorldScale(), 1.f, avatar::upperArmM + avatar::forearmM, glm::vec3{0.f}};

    const auto& player = received.get(slot);
    const int*  v      = player.value.v;
    const float height = static_cast<float>(v[flat || player.localFlat ? calFlatHeight : calHeight]) / 1000.f;
    const float body   = height / units::modelEyeHeight;
    const float length = static_cast<float>(v[calArm]) / 1000.f;
    const auto  bone   = [&](int i, float model)
    {
        return avatar::armBoneLength(model * body,
                                     length,
                                     static_cast<float>(v[calUpper + i]) / 10.f,
                                     static_cast<float>(v[calTweakUpper + i]) / 10.f,
                                     0.01f);
    };
    const glm::vec3 offset{v[calShoulders], v[calShoulders + 1], v[calShoulders + 2]};
    return {units::perMetre * (static_cast<float>(v[calScale]) / 1000.f),
            body,
            bone(0, avatar::upperArmM) + bone(1, avatar::forearmM),
            offset / 1000.f - bodycal::defaultShoulders};
}

bool serverSeated(int slot)
{
    if (slot < 0 || slot >= MAX_SCOREBOARD)
        return false;
    const auto& player = received.get(slot);
    return player.has && player.value.v[calSitting] != 0;
}

bool serverBody(int slot, int& build, float& scale)
{
    if (slot < 0 || slot >= MAX_SCOREBOARD || vr_mp_body.value == 0.f)
    {
        return false;
    }
    const auto& player = received.get(slot);
    const auto& c      = player.value;
    if (!player.has)
    {
        // (none came: a bot, or a client that sends none -- the default build at the default player's height and world
        // scale, as setupBody draws one: units::botEyeUnits)
        build = defaultBodyBuild;
        scale = units::defaultWorldScale();
        return true;
    }
    if (c.v[calBody] == 0)
    {
        return false; // (his body off: id's ranger, as his living copy is his player model)
    }
    build = za::clamp(c.v[calBuild], 0, 3);
    // (the body's size as setupBody draws it: his world scale's units a metre, his eyes' height over the model's; a
    // flat-screen player's his flat body height, as his living avatar is drawn: the server knows him flat from his moves)
    const bool flat   = player.localFlat || (sv.active && slot < svs.maxclients && hull::isFlat(EDICT_NUM(slot + 1)));
    const int  height = c.v[flat ? calFlatHeight : calHeight];
    scale = (static_cast<float>(c.v[calScale]) / 1000.f) * (static_cast<float>(height) / 1000.f) / units::modelEyeHeight;
    scale = za::clamp(scale, 0.5f, 2.f);
    return true;
}

const ragdoll::Rig* serverDollRig(const ragdoll::Rig* rig, int owner, float scale)
{
    if (!rig || owner < 1 || owner > MAX_SCOREBOARD)
        return rig;
    const int   slot = owner - 1;
    const auto& data = received.get(slot);
    return fitRig(rig, data.has ? &data.value : nullptr, scale, owner);
}
void serverReset(int slot)
{
    if (slot < 0 || slot >= MAX_SCOREBOARD || !received.get(slot).has)
    {
        return;
    }
    received.get(slot).has = false;
    if (serverSendsCal())
    {
        writeCal(&sv.reliable_datagram, slot); // (none now: the clients forget his)
    }
}

void serverWriteAll(sizebuf_t* msg)
{
    if (!serverSendsCal())
    {
        return;
    }
    for (int slot = 0; slot < svs.maxclients && slot < MAX_SCOREBOARD; slot++)
    {
        if (received.get(slot).has)
        {
            writeCal(msg, slot);
        }
    }
}

int movesByte(const edict_t* ent, bool flat)
{
    // (the server's VM: the hull's per-client boxes are numbered by its edicts -- a console command's report runs outside it)
    const progs::ServerVm vm;
    const int             water = CLAMP(0, static_cast<int>(ent->v.waterlevel), 3);
    int      bits = (flat ? avatarFlat : 0) | (hull::isCrouched(ent) ? avatarCrouched : 0) |
                    (hull::isProne(ent) ? avatarLying : 0) |
                    ((static_cast<int>(ent->v.flags) & FL_ONGROUND) ? avatarOnGround : 0) | (water << avatarWaterShift);
    edict_t* e    = const_cast<edict_t*>(ent); // (climb's server calls take the edict as the VM's)
    for (int h = 0; h < 2; h++)
    {
        glm::vec3 at, out;
        if (climb::serverHold(e, h, at, out))
        {
            bits |= h ? avatarHoldMain : avatarHoldOff;
        }
    }
    return bits;
}

void writeHolds(sizebuf_t* msg, const edict_t* ent, const glm::vec3& origin)
{
    const progs::ServerVm vm;
    edict_t*              e = const_cast<edict_t*>(ent);
    for (int h = 0; h < 2; h++)
    {
        glm::vec3 at, out;
        if (climb::serverHold(e, h, at, out))
        {
            const glm::vec3 v = at - origin;
            for (int i = 0; i < 3; i++)
            {
                MSG_WriteShort(msg, static_cast<int>(za::clamp(za::round(v[i] * 8.f), -32767.f, 32767.f)));
            }
            const float yaw = za::atan2(out.y, out.x) / glm::two_pi<float>() * 256.f;
            MSG_WriteByte(msg, static_cast<int>(za::lround(yaw)) & 255);
        }
    }
}

int gearByte(const edict_t* ent)
{
    const int             items  = static_cast<int>(ent->v.items);
    const int             armour = ent->v.armorvalue <= 0.f ? 0
                                   : (items & IT_ARMOR3)    ? 3
                                   : (items & IT_ARMOR2)    ? 2
                                   : (items & IT_ARMOR1)    ? 1
                                                            : 0;
    const progs::ServerVm vm; // (slide's slot is by the server's edicts)
    const int powerups = ((items & IT_QUAD) ? avatarGearQuad : 0) | ((items & IT_INVULNERABILITY) ? avatarGearPent : 0) |
                         ((items & IT_INVISIBILITY) ? avatarGearRing : 0) | ((items & IT_SUIT) ? avatarGearSuit : 0);
    // (mpsync: his force grab follows the record when either hand has one: writeForceGrab)
    edict_t* const e         = const_cast<edict_t*>(ent);
    const bool     forceGrab = server::forceGrabState(e, 0) != 0 || server::forceGrabState(e, 1) != 0;
    return armour | powerups | (slide::onServer(ent) ? avatarGearSliding : 0) | (forceGrab ? avatarGearForceGrab : 0);
}

void writeForceGrab(sizebuf_t* msg, const edict_t* ent, int gear)
{
    if (gear & avatarGearForceGrab)
    {
        edict_t* const e = const_cast<edict_t*>(ent);
        MSG_WriteLong(msg, server::forceGrabState(e, 0));
        MSG_WriteLong(msg, server::forceGrabState(e, 1));
    }
}
} // namespace qvr::mpavatar
