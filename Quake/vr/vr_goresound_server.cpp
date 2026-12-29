#include "vr_goresound.hpp"
#include "vr_progs.hpp"
#include "vr_shared_world.hpp"
#include "cvars/vr_cvars_gore.hpp"
#include "tunables/vr_tunables_gore.hpp"
#include "console.h"
#include "vr_protocol.hpp"
#include "vr_api_proto.h"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Container/Vector.hpp"
namespace qvr::goresound
{
namespace
{

// Server: a monster's choke at most every chokeEvery s, any choke at most every chokeAnyGap s (otherwise its cry
// plays), its voice muted chokeMute s; a ragdoll's squelch at most every squelchEvery s per body.
constexpr double chokeEvery   = 3.0;
constexpr double chokeAnyGap  = 0.2;
constexpr double chokeMute    = 0.3;
constexpr double squelchEvery = 1.0;
// The server's: per edict, a choke's mute (from, until) and the last choke and squelch.
struct ServerEnt
{
    double muteFrom = 0.0, muteUntil = 0.0;
    double choke = -1.0, squelch = -1.0;
};

struct VoiceState
{
    za::Vector<ServerEnt> entries;
    double                lastChoke{-1.0};
};
seat::SharedWorld<VoiceState, seat::Replication::Authoritative> voices{"gore sound limits"};
[[nodiscard]] bool                                              serverOn()
{
    return vr_gore.value > 0.f && vr_gore_sound.value > 0.f;
}


} // namespace
bool send(Kind kind, int ent, const float* at, float strength)
{
    const int k = static_cast<int>(kind);
    if (k < 0 || k >= kindCount || !serverOn() || sv.state != ss_active || !sv.active ||
        sv.datagram.cursize > MAX_DATAGRAM - 24)
    {
        return false;
    }
    auto& serverEnts   = voices.get().entries;
    auto& lastChokeAny = voices.get().lastChoke;
    if (ent >= 0 && ent < 65536 && ent >= static_cast<int>(serverEnts.size()))
    {
        serverEnts.resize(static_cast<za::SizeT>(ent) + 1);
    }
    ServerEnt* e = ent >= 0 && ent < static_cast<int>(serverEnts.size()) ? &serverEnts[static_cast<za::SizeT>(ent)] : nullptr;
    const auto recent = [](double then, double every)
    { return then >= 0.0 && then <= sv.qcvm.time && sv.qcvm.time - then < every; };
    if (kind == Kind::Choke)
    {
        if (!vr_gore_sound_choke.value || vr_gore_sound_vol_choke.value <= 0.f)
        {
            if (vr_gore_sound_debug.value)
            {
                Con_Printf("goresound: choke not sent for ent %d (vr_gore_sound_choke 0: its cry plays)\n", ent);
            }
            return false; // (no mute: its cry plays)
        }
        if (!e || ent <= 0 || recent(e->choke, chokeEvery) || recent(lastChokeAny, chokeAnyGap))
        {
            if (vr_gore_sound_debug.value)
            {
                const bool own = e && ent > 0 && recent(e->choke, chokeEvery);
                Con_Printf("goresound: choke not sent for ent %d (%s)\n",
                           ent,
                           own ? "it choked already" : "another just choked: its cry plays");
            }
            return false;
        }
        e->choke     = sv.qcvm.time;
        lastChokeAny = sv.qcvm.time;
        e->muteFrom  = sv.qcvm.time;
        e->muteUntil = sv.qcvm.time + chokeMute;
    }
    else if (kind == Kind::Squelch && e)
    {
        if (recent(e->squelch, squelchEvery))
        {
            return false;
        }
        e->squelch = sv.qcvm.time;
    }
    MSG_WriteByte(&sv.datagram, protocol::svc_quakevr);
    MSG_WriteByte(&sv.datagram, protocol::QVR_SVC_GORESOUND);
    MSG_WriteByte(&sv.datagram, k);
    MSG_WriteShort(&sv.datagram, za::clamp(ent, 0, 32767));
    for (int i = 0; i < 3; i++)
    {
        MSG_WriteCoord(&sv.datagram, at[i], sv.protocolflags);
    }
    MSG_WriteByte(&sv.datagram, za::clamp(static_cast<int>(strength * 255.f + 0.5f), 0, 255));
    VR_BroadcastMessageEnd(); // a boundary (vr_server.cpp)
    return true;
}

bool voiceMuted(int ent, int channel)
{
    const auto& serverEnts = voices.get().entries;
    if (channel != chanVoice || ent <= 0 || ent >= static_cast<int>(serverEnts.size()))
    {
        return false;
    }
    const ServerEnt& e     = serverEnts[static_cast<za::SizeT>(ent)];
    const bool       muted = sv.qcvm.time >= e.muteFrom && sv.qcvm.time < e.muteUntil;
    if (muted && vr_gore_sound_debug.value)
    {
        Con_Printf("goresound: ent %d's cry dropped (it chokes)\n", ent);
    }
    return muted;
}

void onEdictFreed(int num)
{
    auto& serverEnts = voices.get().entries;
    if (num > 0 && num < static_cast<int>(serverEnts.size()))
    {
        serverEnts[static_cast<za::SizeT>(num)] = ServerEnt{};
    }
}

} // namespace qvr::goresound
extern "C" int VR_GoreSoundMutes(int ent, int channel)
{
    return qvr::goresound::voiceMuted(ent, channel) ? 1 : 0;
}
