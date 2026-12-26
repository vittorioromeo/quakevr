#include "vr_local_pose.hpp"
#include "vr_local_motion.hpp"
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
#include "edict.h"
#include "console.h"
#include "client.h"
#include "host.h"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Lround.hpp"

#include "vr_client.hpp"

#include "cvars/vr_cvars_net.hpp"
#include "vr_grip.hpp"
#include "vr_gripfit.hpp"
#include "vr_held.hpp"
#include "vr_heldpose.hpp"
#include "Zancle/Base/IsFinite.hpp"
#include "Zancle/Base/Memcpy.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strlen.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"


#include "vr_prefs_wire.hpp"
#include "vr_seat_dispatch.hpp"
namespace qvr::clientprefs
{
using namespace wire;
namespace
{
struct ClientprefsState
{
    static constexpr int seatInlineBytes = 4800; // previous wire frames and partial rig updates
    // Client: what went up last.
    float  lastSent[prefCount]{};
    bool   sent{false};
    double nextSend{0.0};
    Fist   fistSent[2];
    bool   fistWasSent[2]{};
    double nextRigSend{0.0};
    Fist   fistGoing[2];         // (being sent, a chunk a frame)
    int    nextChunk[2]{-1, -1}; // (its next sphere; -1 none going)
    float  frameSent[2][rigFrameValueCount]{};
    bool   frameWasSent[2]{};
    double nextFrameSend{0.0};
};
seat::PerSeat<ClientprefsState, seat::Lifetime::Client, seat::Replication::Local> outgoing{"outgoing preferences"};
SeatCtx                                                                           sendingSeat()
{
    return seat::currentCtx({});
}
// One hand's measured frame up a frame at most, when it moved, at most every vr_net_avatarcal_interval; only with room
// in the reliable buffer (else the next frame).
void sendFrame(ClientprefsState& state)
{
    if (realtime < state.nextFrameSend)
    {
        return;
    }
    for (int hand = 0; hand < 2; hand++)
    {
        const grip::HandFrame f = grip::handFrame(hand, hand == 0, true);
        if (!f.measured)
        {
            continue;
        }
        float v[rigFrameValueCount];
        frameValues(f, v);
        handRigValues(gripfit::ownRig(hand), v + frameValueCount);
        bool moved = !state.frameWasSent[hand];
        for (int i = 0; i < rigFrameValueCount && !moved; i++)
        {
            moved = za::abs(v[i] - state.frameSent[hand][i]) > frameStep;
        }
        if (!moved)
        {
            continue;
        }
        char text[640];
        int  n = q_snprintf(text, sizeof(text), "vr_rigframe %d %d", rigFrameCommandVersion, hand);
        for (int i = 0; i < rigFrameValueCount && n > 0 && n < static_cast<int>(sizeof(text)); i++)
        {
            n += q_snprintf(text + n, sizeof(text) - static_cast<za::SizeT>(n), za::abs(v[i]) < 5e-4f ? " 0" : " %.3f", v[i]);
        }
        if (n <= 0 || n >= static_cast<int>(sizeof(text)) || !qvr::client::roomForCommand(n))
        {
            return; // (no room: the next frame)
        }
        MSG_WriteByte(&cls.message, clc_stringcmd);
        MSG_WriteString(&cls.message, text);
        ZA_MEMCPY(state.frameSent[hand], v, sizeof(v));
        state.frameWasSent[hand] = true;
        state.nextFrameSend      = realtime + static_cast<double>(za::max(vr_net_avatarcal_interval.value, 0.f));
        return;
    }
}

[[nodiscard]] Fist quantized(const za::Vector<glm::vec4>& spheres)
{
    Fist q;
    for (const glm::vec4& s : spheres)
    {
        if (q.n >= maxFistSpheres)
        {
            break;
        }
        for (int k = 0; k < 4; k++)
        {
            q.v[q.n * 4 + k] = static_cast<short>(za::clamp(ZA_MATH_LROUNDF(s[k] * rigStep), -32767L, 32767L));
        }
        q.n++;
    }
    return q;
}

// Off by more than a step anywhere (a hand's settings changed), or another number of spheres.
[[nodiscard]] bool moved(const Fist& a, const Fist& b)
{
    if (a.n != b.n)
    {
        return true;
    }
    for (int i = 0; i < a.n * 4; i++)
    {
        if (za::abs(static_cast<int>(a.v[i]) - static_cast<int>(b.v[i])) > 1)
        {
            return true;
        }
    }
    return false;
}

// One hand's fist up a frame at most, when it moved, at most every vr_net_avatarcal_interval; only with room in the
// reliable buffer (else the next frame).
void sendRig(ClientprefsState& state)
{
    if (realtime < state.nextRigSend)
    {
        return;
    }
    for (int hand = 0; hand < 2; hand++)
    {
        if (state.nextChunk[hand] <= 0)
        {
            const Fist now = quantized(held::fist(hand));
            if (state.fistWasSent[hand] && !moved(now, state.fistSent[hand]))
            {
                continue;
            }
            state.fistGoing[hand] = now;
            state.nextChunk[hand] = 0;
        }
        const Fist& now   = state.fistGoing[hand];
        const int   first = za::max(state.nextChunk[hand], 0);
        const int   last  = za::min(first + rigChunk, now.n);
        char        text[64 + rigChunk * 16];
        int         n = q_snprintf(text, sizeof(text), "vr_rig %d %d %d %d ", rigCommandVersion, hand, now.n, first);
        if (last <= first)
        {
            text[n++] = '-';
        }
        for (int i = first * 4; i < last * 4; i++)
        {
            n += q_snprintf(text + n, sizeof(text) - static_cast<za::SizeT>(n), "%04x", static_cast<unsigned short>(now.v[i]));
        }
        text[n] = 0;
        if (!qvr::client::roomForCommand(n))
        {
            return; // (no room: the next frame)
        }
        MSG_WriteByte(&cls.message, clc_stringcmd);
        MSG_WriteString(&cls.message, text);
        state.nextChunk[hand] = last;
        if (last >= now.n)
        {
            state.fistSent[hand]    = now;
            state.fistWasSent[hand] = true;
            state.nextChunk[hand]   = -1;
            state.nextRigSend       = realtime + static_cast<double>(za::max(vr_net_avatarcal_interval.value, 0.f));
        }
        return;
    }
}

// vr_mp_prefs: this client's preferences (the ones off the defaults: "mp_prefs_own:") and, hosting, each client's as
// the server has them (those that differ from the server's own: "mp_prefs_sv:").
void mpPrefs_f()
{
    const auto& prefs = catalogue();
    const auto  ctx   = sendingSeat();
    auto&       state = outgoing.get(ctx);
    if (cls.state == ca_connected && cl.viewentity > 0)
    {
        Con_Printf("mp_prefs_own: ent=%d sent=%d fist0=%d fist1=%d fistsum0=%.3f fistsum1=%.3f",
                   cl.viewentity,
                   state.sent ? 1 : 0,
                   static_cast<int>(held::fist(0).size()),
                   static_cast<int>(held::fist(1).size()),
                   fistSum(held::fist(0)),
                   fistSum(held::fist(1)));
        for (int h = 0; h < 2; h++)
        {
            const grip::HandFrame    f = grip::handFrame(h, h == 0, true);
            const gripfit::PlayerRig r = gripfit::ownRig(h);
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
        for (int i = 0; i < prefCount; i++)
        {
            const cvar_t* var = prefs.vars[i];
            if (var && var->default_string && ZA_STRCMP(var->string, var->default_string) != 0)
            {
                Con_Printf(" %s=%g", prefNames[i], var->value);
            }
        }
        Con_Printf("\n");
    }
    localReceiver().printPreferences();
}
} // namespace
void send(const SeatCtx& ctx)
{
    if (cls.state != ca_connected || cls.signon != SIGNONS || cls.demoplayback || (cl.maxclients <= 1 && ownSlot() >= 0))
    {
        return;
    }
    const auto& prefs = catalogue();
    auto&       state = outgoing.get(ctx);
    float       now[prefCount];
    bool        changed = !state.sent;
    for (int i = 0; i < prefCount; i++)
    {
        now[i]  = prefs.vars[i] ? prefs.vars[i]->value : 0.f;
        changed = changed || now[i] != state.lastSent[i];
    }
    if (ownSlot() < 0) // (hosting: its own hands are in its slot already, publishOwn)
    {
        sendRig(state);
        sendFrame(state);
    }
    heldpose::send(ctx); // (the held weapon's drawn pose: vr_heldpose.cpp)
    if (!changed || (state.sent && realtime < state.nextSend))
    {
        return;
    }
    // The first list, then the whole one if a later preference is not at its default (prefCountFirst).
    bool later = false;
    for (int i = prefCountFirst; i < prefCount; i++)
    {
        const cvar_t* var = prefs.vars[i];
        later             = later || now[i] != (var && var->default_string ? Q_atof(var->default_string) : 0.f);
    }
    char      text[2][1024];
    const int lists = later ? 2 : 1;
    int       room  = 0;
    for (int k = 0; k < lists; k++)
    {
        const int count = k == 0 ? prefCountFirst : prefCount;
        int       n     = q_snprintf(text[k], sizeof(text[k]), "vr_prefs %d %d", prefsCommandVersion, count);
        for (int i = 0; i < count && n > 0 && n < static_cast<int>(sizeof(text[k])); i++)
        {
            n += q_snprintf(text[k] + n, sizeof(text[k]) - static_cast<za::SizeT>(n), " %g", now[i]);
        }
        room += n + 2; // (its byte and its end)
    }
    if (!qvr::client::roomForCommand(room))
    {
        return; // (no room: the next frame)
    }
    for (int k = 0; k < lists; k++)
    {
        MSG_WriteByte(&cls.message, clc_stringcmd);
        MSG_WriteString(&cls.message, text[k]);
    }
    // A previous server simply ignores the request. Never send new service bytes
    // to clients that do not opt in, even on a mixed-version server.
    if (!state.sent && ownSlot() < 0)
        client::forwardCommand("vr_skewer_load");
    ZA_MEMCPY(state.lastSent, now, sizeof(now));
    state.sent     = true;
    state.nextSend = realtime + static_cast<double>(za::max(vr_net_avatarcal_interval.value, 0.f));
}

void joined(int local, int slot)
{
    if (slot < 0 || slot >= MAX_SCOREBOARD || local < 0 || local >= seat::maxSeats)
        return;
    const seat::Scope           scope{seat::at(local)};
    [[maybe_unused]] const bool measured = heldpose::sendLocalOnJoin(slot);
    const Receiver&             host     = localReceiver();
    for (int hand = 0; hand < 2; ++hand)
    {
        host.fist(slot, hand, held::fist(hand));
        host.frame(slot, hand, grip::ownFrame(hand));
        host.rig(slot, hand, gripfit::ownRig(hand));
    }
#ifndef QVR_NO_TESTS
    Con_DPrintf("seat_join_publish: seat=%d slot=%d measured=%d selected=%d\n", local, slot, measured, ownSlot());
#endif
}

int ownSlot()
{
    return qvr::localmotion::host().serverSlot(
        CL_SeatIndex()); // (the loopback client's slot: 0, VR_CoopPickSlot; -1 on a dedicated server)
}

void init()
{
    Cmd_AddCommand("vr_mp_prefs", mpPrefs_f);
    heldpose::init(); // (vr_mp_drawn, the "vr_heldpose" client command)
}

} // namespace qvr::clientprefs
