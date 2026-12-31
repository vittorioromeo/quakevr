#include "Zancle/Base/IntTypes.hpp"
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
#include "Zancle/Base/Memcmp.hpp"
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
seat::PerSeat<LegFit, seat::Lifetime::Client, seat::Replication::Local>           outgoingLegs{"outgoing leg hulls"};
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
        client::forwardCommand(text);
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
        client::forwardCommand(text);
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
    if (ctx.hasWorld() && ctx.client().viewentity > 0)
    {
        Con_Printf("mp_prefs_own: ent=%d sent=%d fist0=%d fist1=%d fistsum0=%.3f fistsum1=%.3f",
                   ctx.client().viewentity,
                   state.sent ? 1 : 0,
                   static_cast<int>(held::fist(0).size()),
                   static_cast<int>(held::fist(1).size()),
                   fistSum(held::fist(0)),
                   fistSum(held::fist(1)));
        if (const auto& legs = outgoingLegs.get(ctx); legs.revision)
            Con_Printf(" legrev=%d legsum=%d", legs.revision, legSum(legs.shape));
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
static bool readyToSend()
{
    return cls.state == ca_connected && cls.signon == SIGNONS && !cls.demoplayback;
}

void sendLegs(const SeatCtx& ctx, VrLegs& legs)
{
    auto& sent = outgoingLegs.get(ctx);
    if (sent.revision && !ZA_MEMCMP(sent.shape.data(), legs.shape.data(), sizeof(sent.shape)))
    {
        legs.revision = sent.revision;
        return;
    }
    legs.revision = sent.revision == 65535 ? 1 : static_cast<za::U16>(sent.revision + 1);
    if (const int slot = ownSlot(); slot >= 0)
        localReceiver().legs(slot, legs);
    else
    {
        if (!readyToSend() || !client::roomForCommand(legDigits + 32))
        {
            legs.shown    = 0;
            legs.revision = 0;
            return; // the new pose cannot use the old shape, retry on the next tracked frame
        }
        char text[legDigits + 32];
        int  n = q_snprintf(text, sizeof(text), "vr_legfit %d ", legs.revision);
        for (const auto& part : legs.shape)
            for (const auto& corner : part)
                for (int k = 0; k < 3; ++k)
                {
                    const auto bits = static_cast<za::U16>(za::clamp(ZA_MATH_LROUNDF(corner[k] * rigStep), -32767L, 32767L));
                    for (int shift = 12; shift >= 0; shift -= 4)
                        text[n++] = "0123456789abcdef"[(bits >> shift) & 15];
                }
        text[n] = 0;
        client::forwardCommand(text);
    }
    sent.save(legs);
}

void send(const SeatCtx& ctx)
{
    if (!readyToSend() || (ctx.client().maxclients <= 1 && ownSlot() >= 0))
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
    char text[prefsDigits + 32];
    int  n = q_snprintf(text, sizeof(text), "vr_prefs %d ", prefsCommandVersion);
    for (float value : now)
    {
        za::U32 bits;
        static_assert(sizeof(bits) == sizeof(value));
        ZA_MEMCPY(&bits, &value, sizeof(bits));
        for (int shift = 28; shift >= 0; shift -= 4)
            text[n++] = "0123456789abcdef"[(bits >> shift) & 15u];
    }
    text[n] = 0;
    if (!client::roomForCommand(n + 2))
        return;
    client::forwardCommand(text);
    ZA_MEMCPY(state.lastSent, now, sizeof(now));
    state.sent     = true;
    state.nextSend = realtime + static_cast<double>(za::max(vr_net_avatarcal_interval.value, 0.f));
}

void joined(int local, int slot)
{
    if (slot < 0 || slot >= MAX_SCOREBOARD || local < 0 || local >= seat::maxSeats)
        return;
    const seat::Scope scope{seat::at(local)};
    outgoingLegs.get(sendingSeat()).revision = 0;
    [[maybe_unused]] const bool measured     = heldpose::sendLocalOnJoin(slot);
    const Receiver&             host         = localReceiver();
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
