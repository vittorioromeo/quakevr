// vr_playercolour.cpp -- a player's colour is his Player Effects Hue (vr_playercolour.hpp; splitmenu2).

#include "vr_playercolour.hpp"
#include "cvar_type.h"
#include "client_seat.h"

#include "vr_client.hpp"
#include "cvars/vr_cvars_player.hpp"
#include "q_limits.h"
#include "common.h"
#include "cvar.h"
#include "protocol.h"
#include "cmd.h"
#include "server.h"
#include "client.h"
#include "vr_mem.hpp"

#include "Zancle/Base/IsFinite.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Fmod.hpp"
#include "Zancle/Math/Lround.hpp"

extern "C" cvar_t cl_color; // cl_main.c: _cl_color

namespace qvr::playercolour
{
namespace
{

// The Quake palette's player colour rows by the hue they read as (their middle shade, gfx/palette.lmp; the greys, 0,
// and the dull browns and blues left out, as the hues have a better row): red 4, salmon 6, orange 5, yellow 12, olive
// 3, green 11, blue 13, purple 8, magenta 9.
struct RowHue
{
    float hue;
    int   row;
};
constexpr RowHue rowHues[] =
    {{0.f, 4}, {17.f, 6}, {34.f, 5}, {50.f, 12}, {68.f, 3}, {140.f, 11}, {235.f, 13}, {295.f, 8}, {335.f, 9}};

constexpr float noHue = -1000.f;

// Each seat's client's: the hue its colours were last made from, and the hue last sent its server.
struct SeatHue
{
    float coloured{noHue};
    float sent{noHue};
};
SeatHue seatHues[MAX_SPLITSEATS]; // seat-shared: by seat (each seat's client writes its own entry)

float serverHues[MAX_SCOREBOARD]; // seat-shared: the server's, by slot (-1: none sent)
bool  serverHuesSet = false;      // seat-shared: (the array cleared to "none" once)

[[nodiscard]] SeatHue& seatHue()
{
    return seatHues[CLAMP(0, CL_SeatIndex(), MAX_SPLITSEATS - 1)];
}

[[nodiscard]] float wrapHue(float h)
{
    h = za::fmod(h, 360.f);
    return h < 0.f ? h + 360.f : h;
}

void clientClear()
{
    seatHue().sent = noHue; // (a new server: the hue goes up again)
}
// seat-shared: the reset hook (it clears the current seat's)
mem::Reset playercolourClientStateReset{"playercolour", mem::ResetEvent::ClientState, mem::ResetPhase::State, &clientClear};

void clearServerHues()
{
    for (float& h : serverHues)
    {
        h = -1.f;
    }
    serverHuesSet = true;
}

// "vr_hue <degrees>": a client's hue, kept for his slot (sent on with the places: QVR_SVC_PLAYERPOS)
void hue_f()
{
    if (cmd_source != src_client || !sv.active || !host_client || Cmd_Argc() < 2)
    {
        return;
    }
    if (!serverHuesSet)
    {
        clearServerHues();
    }
    const int   slot = static_cast<int>(host_client - svs.clients);
    const float h    = Q_atof(Cmd_Argv(1));
    if (slot >= 0 && slot < MAX_SCOREBOARD)
    {
        serverHues[slot] = ZA_ISFINITE(h) ? wrapHue(h) : -1.f;
    }
}

} // namespace

int rowOfHue(const float hue)
{
    const float h     = wrapHue(ZA_ISFINITE(hue) ? hue : 0.f);
    int         best  = rowHues[0].row;
    float       bestD = 1e9f;
    for (const RowHue& r : rowHues)
    {
        float d = za::abs(h - r.hue);
        d       = d > 180.f ? 360.f - d : d;
        if (d < bestD)
        {
            bestD = d;
            best  = r.row;
        }
    }
    return best;
}

int coloursOfHue(const float hue)
{
    const int r = rowOfHue(hue);
    return r * 16 + r;
}

void send()
{
    SeatHue&    s = seatHue();
    const float h = vr_player_hue.value;
    if (cls.state != ca_connected || cls.signon != SIGNONS || cls.demoplayback)
    {
        return;
    }
    if (h != s.coloured)
    {
        // (its colours made from its hue, sent as the "color" command sends them: the scoreboards, the body's colour
        // map, teamplay's team)
        s.coloured  = h;
        const int c = coloursOfHue(h);
        if (static_cast<int>(cl_color.value) != c && qvr::client::roomForCommand(16))
        {
            Cvar_SetValueQuick(&cl_color, static_cast<float>(c));
            MSG_WriteByte(&cls.message, clc_stringcmd);
            MSG_WriteString(&cls.message, va("color %d %d\n", c >> 4, c & 15));
        }
    }
    if (h != s.sent && qvr::client::roomForCommand(24))
    {
        s.sent = h;
        MSG_WriteByte(&cls.message, clc_stringcmd);
        MSG_WriteString(&cls.message, va("vr_hue %g\n", static_cast<double>(h)));
    }
}

int hueByte(const int slot)
{
    if (!serverHuesSet)
    {
        clearServerHues();
    }
    if (slot < 0 || slot >= MAX_SCOREBOARD || !svs.clients || slot >= svs.maxclients || !svs.clients[slot].active)
    {
        if (slot >= 0 && slot < MAX_SCOREBOARD)
        {
            serverHues[slot] = -1.f; // (a slot left: its next player's hue is his own)
        }
        return 255;
    }
    const float h = serverHues[slot];
    return h < 0.f ? 255 : static_cast<int>(za::lround(h * 0.5f)) % 180;
}

float hueOfByte(const int b)
{
    return b >= 0 && b < 180 ? static_cast<float>(b) * 2.f : -1.f;
}

void init()
{
    Cmd_AddCommand_ClientCommand("vr_hue", hue_f);
}

} // namespace qvr::playercolour

// cl_main.c's CL_SignonReply, before its "color": the seat's colours made from its hue (and noted, so a mod's own
// colours stay until the hue changes)
extern "C" void VR_PlayerColourSignon(void)
{
    using namespace qvr::playercolour;
    const float h = qvr::vr_player_hue.value;
    Cvar_SetValueQuick(&cl_color, static_cast<float>(coloursOfHue(h)));
    seatHue().coloured = h;
}

extern "C" int VR_PlayerColourOfHue(float hue)
{
    return qvr::playercolour::coloursOfHue(hue);
}
