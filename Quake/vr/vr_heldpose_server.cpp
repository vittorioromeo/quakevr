// Held poses on the server. Remote messages and local measurements populate the same connection slots.

#include "vr_heldpose_wire.hpp"
#include "q_types.h"
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/mat3x3.hpp>
#include <glm/mat4x4.hpp>
#include <glm/geometric.hpp>
#include <glm/matrix.hpp>
#include "q_limits.h"
#include "common.h"
#include "mathlib.h"
#include "protocol.h"
#include "cmd.h"
#include "progs.h"
#include "vr_entclass.hpp"
#include "server.h"
#include "console.h"
#include "host.h"
#include "vr_tunables_api.hpp"
#include "vr_connection.hpp"
#include "vr_moveguard.hpp"


#include "vr_server.hpp"
#include "vr_clientprefs.hpp"
#include "cvars/vr_cvars_debug.hpp"
#include "vr_held.hpp"
#include "vr_progs.hpp"
#include "vr_twohand.hpp"
#include "vr_held_place.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Math/Abs.hpp"


namespace qvr::heldpose
{

namespace
{
struct Received : Placement
{
    float wire[2][valueCount]{};
    bool  bot{};
    void  setHand(int hand, const Hand& sample, bool present)
    {
        hands[hand] = sample;
        has[hand]   = present;
        bot         = false;
    }
    void addPresses(int bits)
    {
        presses |= bits & 7;
    }
};
seat::PerMapConnection<Received, seat::Replication::Authoritative> poses{"received poses"};
[[nodiscard]] int                                                  numOf(const edict_t* e)
{
    if (!e || !sv.qcvm.edicts)
    {
        return -1;
    }
    return static_cast<int>(((const byte*)e - (const byte*)sv.qcvm.edicts) / sv.qcvm.edict_size);
}

[[nodiscard]] edict_t* edictOf(int num)
{
    return num > 0 && num < sv.qcvm.num_edicts ? (edict_t*)((byte*)sv.qcvm.edicts + num * sv.qcvm.edict_size) : nullptr;
}

// The weapon lying about nearest `at` (vr_mp_drawn's): on the server the thrown_weapon edict, else 0.
[[nodiscard]] int nearestServerWeapon(const glm::vec3& at)
{
    int   best     = 0;
    float bestDist = 0.f;
    for (int i = svs.maxclients + 1; i < sv.qcvm.num_edicts; i++)
    {
        edict_t* e = edictOf(i);
        if (!e || e->free || !e->v.modelindex || !entclass::is(e, entclass::Kind::ThrownWeapon))
        {
            continue;
        }
        const float d = glm::distance(at, glm::vec3{e->v.origin[0], e->v.origin[1], e->v.origin[2]});
        if (!best || d < bestDist)
        {
            best     = i;
            bestDist = d;
        }
    }
    return best;
}

// The client command's sender's slot, or -1 (not a client's, no server).
[[nodiscard]] int senderSlot()
{
    if (cmd_source != src_client || !sv.active || !host_client)
    {
        return -1;
    }
    const int slot = static_cast<int>(host_client - svs.clients);
    return slot >= 0 && slot < MAX_SCOREBOARD ? slot : -1;
}

// "vr_heldpose <version> <hand> <groups> <values>": a client's drawn pose of that hand (send), kept for his slot.
void heldPose_f()
{
    const int slot = senderSlot();
    if (slot < 0 || Cmd_Argc() < 5 || Cmd_Argc() > 4 + valueCount || Q_atoi(Cmd_Argv(1)) != commandVersion)
        return;
    const int hand = Q_atoi(Cmd_Argv(2));
    if (hand != 0 && hand != 1)
        return;
    const int groups   = Q_atoi(Cmd_Argv(3));
    auto&     received = poses.get(slot);
    if (groups <= 0 || groups > allGroups || (!received.has[hand] && groups != allGroups))
        return;
    float v[valueCount];
    int   arg = 4;
    for (int i = 0; i < valueCount; i++)
    {
        if ((groups & groupBit(i)) && arg >= Cmd_Argc())
            return;
        v[i] = (groups & groupBit(i)) ? Q_atof(Cmd_Argv(arg++)) : received.wire[hand][i];
        if (!validField(i, v[i], sv.qcvm.max_edicts))
        {
            return;
        }
    }
    if (arg != Cmd_Argc())
        return;
    for (int i = 0; i < valueCount; ++i)
        received.wire[hand][i] = v[i];
    received.setHand(hand, decode(v), true);
}

// "vr_grabspot <hand> <entity> <index>": the weapon a client's empty hand is near a hotspot of (0 -1: none), kept for
// his slot until the next.
void grabSpot_f()
{
    const int slot   = senderSlot();
    const int hand   = Q_atoi(Cmd_Argv(1));
    const int entity = Q_atoi(Cmd_Argv(2));
    const int index  = Q_atoi(Cmd_Argv(3));
    if (slot < 0 || Cmd_Argc() != 4 || (hand != 0 && hand != 1) || entity < 0 || entity >= sv.qcvm.max_edicts ||
        index < -1 || index > twohand::anywhereSpot)
    {
        return;
    }
    poses.get(slot).ground[hand] = Spot{entity, entity > 0 ? index : -1};
}

// "vr_magpoll <bits>": a client's magnetic holster presses (magholster::poll's), kept until his QC asks.
void magPoll_f()
{
    const int slot = senderSlot();
    if (slot >= 0 && Cmd_Argc() == 2)
    {
        poses.get(slot).addPresses(Q_atoi(Cmd_Argv(1)));
    }
}


} // namespace
bool acceptLocal(int slot, const Placement& pose)
{
    auto& dst = poses.get(slot);
    for (int hand = 0; hand < 2; ++hand)
    {
        dst.setHand(hand, pose.hands[hand], pose.has[hand]);
        dst.ground[hand] = pose.ground[hand];
    }
    dst.addPresses(pose.presses);
    dst.holsters = pose.holsters;
    return dst.has[0] && dst.has[1];
}
void printServer()
{
    if (!sv.active)
    {
        return;
    }
    const progs::ServerVm vm;
    for (int slot = 0; slot < svs.maxclients && slot < MAX_SCOREBOARD; slot++)
    {
        if (!svs.clients[slot].active)
        {
            continue;
        }
        edict_t* player = edictOf(slot + 1);
        for (int hand = 0; hand < 2 && player; hand++)
        {
            const Hand* r = slotHand(player, hand);
            const Hand  h = r ? *r : Hand{};
            glm::vec3   spots[maxSpots];
            for (int i = 0; i < maxSpots; i++)
            {
                spots[i] = h.placed ? h.spotWorld[i] : toWorld(player, hand, h.spotPos[i]);
            }
            printHand("mp_drawn_sv", slot + 1, hand, h, spots);
            glm::vec3 at;
            glm::mat3 axes;
            handPose(player, hand, at, axes);
            const int                nearest = nearestServerWeapon(at);
            float                    cosine  = 1.f;
            const int                choice  = nearest > 0 ? reverseGrip(player, hand, edictOf(nearest), cosine) : -1;
            const progs::HandFields& f       = progs::handFields(hand);
            printGround(poses.get(slot).ground[hand],
                        nearest,
                        choice,
                        cosine,
                        at,
                        f.rot >= 0 ? progs::fieldVec(player, f.rot) : glm::vec3{0.f});
            // (the nearest weapon's speed: the harness waits for one let go to come to rest before reaching for it)
            const edict_t* n = nearest > 0 ? edictOf(nearest) : nullptr;
            // (and where it lies: B5's harness puts the other player beside a weapon one let go of)
            Con_Printf(" nspeed=%.1f norg=%.1f,%.1f,%.1f\n",
                       n ? static_cast<double>(glm::length(glm::vec3{n->v.velocity[0], n->v.velocity[1], n->v.velocity[2]}))
                         : -1.0,
                       n ? static_cast<double>(n->v.origin[0]) : 0.0,
                       n ? static_cast<double>(n->v.origin[1]) : 0.0,
                       n ? static_cast<double>(n->v.origin[2]) : 0.0);
        }
    }
}
// `player`'s slot (a client's: under svs.maxclients), else -1.
[[nodiscard]] int playerSlot(const edict_t* player)
{
    return progs::clientSlot(player);
}

int grabSpot(edict_t* player, int hand, const edict_t* weapon)
{
    const int num  = numOf(weapon);
    const int slot = playerSlot(player);
    if ((hand != 0 && hand != 1) || slot < 0)
    {
        return 0;
    }
    const Spot& s = poses.get(slot).ground[hand];
    if (vr_debug_carry.value >= 2.f)
    {
        Con_Printf("grabspot: player %d's %s hand, weapon %d: his client's spot %d %d\n",
                   slot + 1,
                   hand == 0 ? "off" : "main",
                   num,
                   s.entity,
                   s.index);
    }
    if (num <= 0 || s.entity != num || s.index < 0)
    {
        return 0;
    }
    // His claim only for a weapon his hand is in reach of on the server (vr_moveguard.hpp: an arm's reach and a
    // weapon's length): another player's claim of a hotspot of something across the level, refused and counted.
    if (!poses.get(slot).hands[hand].placed && progs::handFields(hand).pos >= 0)
    {
        const glm::vec3 at = progs::fieldVec(player, progs::handFields(hand).pos);
        const glm::vec3 w{weapon->v.origin[0], weapon->v.origin[1], weapon->v.origin[2]};
        if (glm::length(w - at) > moveguard::reachMetres * moveguard::unitsPerMetre(moveguard::slotScale(slot)))
        {
            moveguard::countSpot(slot);
            return 0;
        }
    }
    return s.index + 1;
}

int reverseGrip(edict_t* player, int hand, const edict_t* weapon, float& cosine)
{
    cosine         = 1.f;
    const int slot = player ? playerSlot(player) : -1;
    if (!weapon || (hand != 0 && hand != 1) || slot < 0 || slot >= MAX_SCOREBOARD)
    {
        return -1;
    }
    const int   index = static_cast<int>(weapon->v.modelindex);
    auto*       model = index > 0 && index < MAX_MODELS ? sv.models[index] : nullptr;
    const auto& v     = weapon->v;
    if (poses.get(slot).has[hand] && poses.get(slot).hands[hand].placed)
    {
        // The hand's own turn and vr_revgrip as the view measuring it had them this frame (this game's own player).
        const Hand& h = poses.get(slot).hands[hand];
        return view::reverseGripChoiceAt(model, v.origin, v.angles, hand, h.gripRot, h.gripMayReverse, cosine);
    }
    // His move's hand (the angles his client drew it at), his own vr_revgrip, his flat-screen play.
    const progs::HandFields& f       = progs::handFields(hand);
    const glm::vec3          rot     = f.rot >= 0 ? progs::fieldVec(player, f.rot)
                                                  : glm::vec3{player->v.angles[0], player->v.angles[1], 0.f};
    const bool               flat    = progs::fieldFloatOr(player, progs::fields().vr_flatscreen, 0.f) != 0.f;
    const cvar_t*            var     = tunableFind("vr_revgrip");
    const float              revgrip = clientprefs::value(clientprefs::indexOf(var), var, player);
    return view::reverseGripChoiceAt(model, v.origin, v.angles, hand, rot, revgrip != 0.f && !flat, cosine);
}

int magPoll(const edict_t* player)
{
    const int slot = playerSlot(player);
    if (slot < 0)
    {
        return 0;
    }
    const int bits          = poses.get(slot).presses;
    poses.get(slot).presses = 0;
    if (bits && developer.value)
    {
        Con_Printf("magholster: player %d asked %d\n", slot + 1, bits);
    }
    return bits;
}

const Hand* slotHand(const edict_t* player, int hand)
{
    const int slot = playerSlot(player);
    return slot >= 0 && (hand == 0 || hand == 1) && poses.get(slot).has[hand] ? &poses.get(slot).hands[hand] : nullptr;
}

void placeBots()
{
    if (!sv.active)
    {
        return;
    }
    for (int slot = 0; slot < svs.maxclients && slot < MAX_SCOREBOARD; slot++)
    {
        edict_t* const bot = server::isBot(slot) ? edictOf(slot + 1) : nullptr;
        if (!bot)
        {
            if (poses.get(slot).bot)
            {
                // (the bot gone: its slot's hands forgotten, a client coming into it sends his own)
                poses.get(slot).bot    = false;
                poses.get(slot).has[0] = poses.get(slot).has[1] = false;
                poses.get(slot).hands[0] = poses.get(slot).hands[1] = Hand{};
            }
            continue;
        }
        poses.get(slot).bot = true;
        for (int hand = 0; hand < 2; hand++)
        {
            // Its weapon as every client draws it (server::botHeld: view::placeHeld at its controller), in the hand's
            // frame (the readers place it on the hand now: toWorld, the lag compensation's hand too).
            Hand            h;
            view::HeldPlace p;
            glm::vec3       pos;
            glm::mat3       axes;
            handPose(bot, hand, pos, axes);
            if (server::botHeld(bot, hand, p))
            {
                const glm::mat3 toHand = glm::transpose(axes);
                h.drawn                = true;
                h.mirrored             = p.mirrored;
                h.slot                 = p.slot;
                glm::mat4 entity{held::axesFromAngles(&p.angles[0], false)};
                entity[3] = glm::vec4{p.origin, 1.f};
                glm::mat4 handMat{axes};
                handMat[3] = glm::vec4{pos, 1.f};
                h.inHand   = glm::inverse(handMat) * entity;
                for (int i = 0; i < maxSpots; i++)
                {
                    h.spotType[i]  = p.spotType[i];
                    h.spotPos[i]   = toHand * (p.spot[i] - pos);
                    h.spotBias[i]  = p.spotBias[i];
                    h.spotShare[i] = p.spotShare[i];
                }
            }
            poses.get(slot).hands[hand] = h;
            poses.get(slot).has[hand]   = true;
        }
    }
}

bool holsterPoint(edict_t* player, int slot, glm::vec3& out)
{
    const int s = playerSlot(player);
    if (s >= 0 && s < MAX_SCOREBOARD && poses.get(s).holsters.placed)
    {
        const Holsters& hs = poses.get(s).holsters;
        if (!hs.valid || slot < 0 || slot >= static_cast<int>(sizeof(hs.at) / sizeof(hs.at[0])))
        {
            return false;
        }
        out = hs.at[slot];
        return true;
    }
    return server::holsterPoint(player, slot, out);
}

void handPose(edict_t* player, int hand, glm::vec3& pos, glm::mat3& axes)
{
    const progs::HandFields& f = progs::handFields(hand);
    pos                        = f.pos >= 0 ? progs::fieldVec(player, f.pos)
                                            : glm::vec3{player->v.origin[0], player->v.origin[1], player->v.origin[2]};
    const glm::vec3 angles     = f.rot >= 0 ? progs::fieldVec(player, f.rot)
                                            : glm::vec3{player->v.angles[0], player->v.angles[1], 0.f};
    axes                       = held::axesFromAngles(&angles[0], true);
}

glm::vec3 toWorld(edict_t* player, int hand, const glm::vec3& local)
{
    glm::vec3 pos;
    glm::mat3 axes;
    handPose(player, hand, pos, axes);
    return pos + axes * local;
}


void serverCommands()
{
    Cmd_AddCommand_ClientCommand("vr_heldpose", heldPose_f);
    Cmd_AddCommand_ClientCommand("vr_grabspot", grabSpot_f);
    Cmd_AddCommand_ClientCommand("vr_magpoll", magPoll_f);
}

} // namespace qvr::heldpose
