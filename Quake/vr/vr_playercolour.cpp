// vr_playercolour.cpp -- a player's colour is his Player Effects Hue, Saturation and Lightness (vr_playercolour.hpp;
// splitmenu2, fxhsl).

#include "vr_seat_ctx.hpp"
#include "vr_playercolour.hpp"
#include "vr_colour_owner.hpp"
#include "cvar_type.h"
#include "client_seat.h"

#include "vr_client.hpp"
#include "vr_hue.hpp"
#include "cvars/vr_cvars_player.hpp"
#include "q_limits.h"
#include "common.h"
#include "cvar.h"
#include "protocol.h"
#include "cmd.h"
#include "console.h"
#include "client.h"
#include "vr_api_core.h"
#include "vr_humlook.hpp"
#include "tunables/vr_tunables_misc_c.hpp"
#include "vr_api_render.h"
#include "vr_tunables_api.hpp"
#include "vr_protocol.hpp"
#include "vr_sights.hpp"
#include "vr_view.hpp"

#include "Zancle/Base/Memcmp.hpp"
#include "Zancle/Base/Strcmp.hpp"

#include <glm/common.hpp>
#include <stdlib.h> // (atof: vr_playercolour_test.inc)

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

// A colour this grey (its saturation as shade makes it, of a full one) or this dark (its value) takes the grey row.
constexpr float greyBelowSaturation = 0.25f;
constexpr float greyBelowValue      = 0.2f;

constexpr float noHue = -1000.f;

[[nodiscard]] bool same(const Colour& a, const Colour& b)
{
    return a.hue == b.hue && a.saturation == b.saturation && a.lightness == b.lightness;
}

// Each seat's client's: the colour its shirt and trousers were last made from, the colour (and clothes flag) last sent
// its server, and the colour last drawn (its team's in a team game: the sights' skins made again when it changes).
struct SeatColour
{
    Colour coloured{noHue, 1.f, 0.5f};
    Colour drawn{noHue, 1.f, 0.5f};
};
seat::PerSeat<SeatColour, seat::Lifetime::Managed, seat::Replication::Local> colours;
struct Sent
{
    Colour sent{noHue, 1.f, 0.5f};
    int    sentClothes{-1};
};
seat::PerSeat<Sent, seat::Lifetime::Client, seat::Replication::Local> sentColours{"sent colours"};

// The team colours by the trousers' row (0-15): the rows with a hue at it, vivid (rowHues); the others' colour as near
// as the player colour's three numbers make it (row 0 white; 14 and 15, fullbright rows a mod may set: as 0).
constexpr Colour teamColours[16] = {
    {0.f, 0.f, 0.8f},     // 0 white
    {30.f, 0.6f, 0.35f},  // 1 brown
    {205.f, 0.7f, 0.65f}, // 2 light blue
    {68.f, 1.f, 0.5f},    // 3 green (olive)
    {0.f, 1.f, 0.5f},     // 4 red
    {34.f, 1.f, 0.5f},    // 5 orange
    {17.f, 1.f, 0.5f},    // 6 salmon
    {25.f, 0.7f, 0.7f},   // 7 peach
    {295.f, 1.f, 0.5f},   // 8 purple
    {335.f, 1.f, 0.5f},   // 9 magenta
    {40.f, 0.45f, 0.6f},  // 10 tan
    {140.f, 1.f, 0.5f},   // 11 green
    {50.f, 1.f, 0.5f},    // 12 yellow
    {235.f, 1.f, 0.5f},   // 13 blue
    {0.f, 0.f, 0.8f},     // 14
    {0.f, 0.f, 0.8f},     // 15
};

void test_f();     // vr_playercolour_test (vr_playercolour_test.inc)
void maskTest_f(); // vr_clothhue_mask_test (vr_playercolour_test.inc)

} // namespace

Colour own()
{
    // (his own settings, never his team's: hue::playerSaturation and playerLightness give the team's in a team game)
    return Colour{vr_player_hue.value,
                  za::clamp(vr_player_saturation.value, 0.f, 2.f),
                  za::clamp(vr_player_lightness.value, 0.f, 1.f)};
}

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

int rowOf(const Colour& c)
{
    // (a full colour as shade turns it: its saturation and value, by the player's saturation and lightness)
    const float l = CLAMP(0.f, c.lightness, 1.f);
    const float s = CLAMP(0.f, c.saturation, 1.f) * (l > 0.5f ? 2.f - 2.f * l : 1.f);
    const float v = l < 0.5f ? 2.f * l : 1.f;
    return s < greyBelowSaturation || v < greyBelowValue ? 0 : rowOfHue(c.hue);
}

int coloursOf(const Colour& c)
{
    const int r = rowOf(c);
    return r * 16 + r;
}

glm::vec3 markerRgb(const Colour& c)
{
    // (splitmenu2's: his colour bright and a little pale to read on any wall; at the defaults mix(hsv(h, 1, 1), 1, 0.15))
    return glm::mix(hue::shade(c.hue, 1.f, 1.f, CLAMP(0.f, c.saturation, 2.f), c.lightness), glm::vec3{1.f}, 0.15f);
}

void send(const SeatCtx& ctx)
{
    auto&        s       = colours.get(ctx);
    auto&        history = sentColours.get(ctx);
    const Colour c       = own();
    if (cls.state != ca_connected || cls.signon != SIGNONS || cls.demoplayback)
    {
        return;
    }
    if (!same(c, s.coloured))
    {
        // (its colours made from its colour, sent as the "color" command sends them: the scoreboards, the body's
        // colour map, teamplay's team)
        s.coloured    = c;
        const int col = coloursOf(c);
        if (static_cast<int>(cl_color.value) != col && qvr::client::roomForCommand(16))
        {
            Cvar_SetValueQuick(&cl_color, static_cast<float>(col));
            MSG_WriteByte(&cls.message, clc_stringcmd);
            MSG_WriteString(&cls.message, va("color %d %d\n", col >> 4, col & 15));
        }
    }
    const int clothes = vr_player_clothes_colour.value != 0.f ? 1 : 0;
    if ((!same(c, history.sent) || clothes != history.sentClothes) && qvr::client::roomForCommand(44))
    {
        history.sent        = c;
        history.sentClothes = clothes;
        MSG_WriteByte(&cls.message, clc_stringcmd);
        MSG_WriteString(&cls.message,
                        va("vr_hue %g %g %g %d\n",
                           static_cast<double>(c.hue),
                           static_cast<double>(c.saturation),
                           static_cast<double>(c.lightness),
                           clothes));
    }
    // (clothhue: his colour as drawn changed by his team, not his settings: the sights' skins made again)
    if (const Colour d = ownDrawn(); !same(d, s.drawn))
    {
        const bool first = s.drawn.hue == noHue;
        s.drawn          = d;
        if (!first)
        {
            sights::colourChanged();
        }
    }
}

bool teamGame()
{
    return cl.qvr_teammode != 0;
}

Colour teamColourOfRow(const int row)
{
    return teamColours[row & 15];
}

bool ownTeamColour(Colour& out)
{
    const int slot = cl.viewentity - 1;
    if (!cl.qvr_teammode || slot < 0 || slot >= cl.maxclients || slot >= MAX_SCOREBOARD || !cl.scores)
    {
        return false;
    }
    out = teamColourOfRow(cl.scores[slot].colors & 15);
    return true;
}

bool ownTeamHsl(float& h, float& s, float& l)
{
    Colour c;
    if (!ownTeamColour(c))
    {
        return false;
    }
    h = c.hue;
    s = c.saturation;
    l = c.lightness;
    return true;
}

Colour ownDrawn()
{
    Colour c;
    return ownTeamColour(c) ? c : own();
}

bool clothesOf(const int slot)
{
    return slot >= 0 && slot < MAX_SCOREBOARD && cl.qvr_playerflags[slot] - 1 > 0 &&
           ((cl.qvr_playerflags[slot] - 1) & 1) != 0;
}

bool clothesRows(const entity_t* e, float rows[4][4])
{
    if (!e || !e->model)
    {
        return false;
    }
    // (clothhue2: the Texture Studio's lineup of player bodies: each in its colour, the first yours, live)
    if (float fig[3]; humlook::studioBodyColour(e, fig))
    {
        const glm::vec3 rgb = hue::shade(fig[0], 1.f, 1.f, za::clamp(fig[1], 0.f, 2.f), fig[2]);
        const float     col[3]{rgb.r, rgb.g, rgb.b};
        return humlook::playerRows(e, col, fig, rows);
    }
    // (whose body: his own (and its mirror copy, the calibration figure), another player's or a dead one's (his look's
    // slot), id's player.mdl in a player's colours)
    view::SkinLook look;
    int            slot = -2;
    if (view::lookOf(e, look) == 2)
    {
        slot = look.slot;
    }
    else if (!ZA_STRCMP(e->model->name, "progs/player.mdl"))
    {
        if (const int entity = ownerEntity(cl, *e))
            slot = entity - 1;
    }
    if (slot == -2)
    {
        return false;
    }
    Colour c;
    bool   on = false;
    if (slot < 0 || slot == cl.viewentity - 1)
    {
        c  = ownDrawn();
        on = vr_player_clothes_colour.value != 0.f || teamGame();
    }
    else
    {
        on = slotColour(slot, c) && (clothesOf(slot) || teamGame());
    }
    if (!on)
    {
        return false; // (his clothes as before: the colour map's row on id's player, the ranger's on ours)
    }
    // (clothhue2: a hue shift of each texel to his hue, its saturation times his, its lightness moved by his around its
    // own: humlook::humHue; row 0 keeps his colour as his effects have it, shade at its fullest, for the readers)
    const glm::vec3 rgb = hue::shade(c.hue, 1.f, 1.f, za::clamp(c.saturation, 0.f, 2.f), c.lightness);
    const float     col[3]{rgb.r, rgb.g, rgb.b};
    const float     hsl[3]{c.hue, c.saturation, c.lightness};
    return humlook::playerRows(e, col, hsl, rows);
}

void parseColours(client_state_s& recipient)
{
    const int flags = MSG_ReadByte();
    const int count = MSG_ReadByte();
    bool      listed[MAX_SCOREBOARD]{};
    for (int i = 0; i < count; i++)
    {
        const int slot  = MSG_ReadByte();
        const int hue   = MSG_ReadByte();
        const int sat   = MSG_ReadByte();
        const int light = MSG_ReadByte();
        const int f     = MSG_ReadByte();
        if (slot >= 0 && slot < MAX_SCOREBOARD)
        {
            listed[slot]                    = true;
            recipient.qvr_playerhue[slot]   = hue == 255 ? 0 : hue + 1;
            recipient.qvr_playersat[slot]   = sat == 255 ? 0 : sat + 1;
            recipient.qvr_playerlight[slot] = light == 255 ? 0 : light + 1;
            recipient.qvr_playerflags[slot] = (f & 1) + 1;
            if (flags & 2)
                recipient.qvr_playerscheme[slot] = (f >> 1) & 3;
        }
    }
    for (int slot = 0; slot < MAX_SCOREBOARD; slot++)
    {
        if (!listed[slot])
        {
            recipient.qvr_playerflags[slot] = 0;
            recipient.qvr_playerhue[slot] = recipient.qvr_playersat[slot] = recipient.qvr_playerlight[slot] = 0;
            recipient.qvr_playerscheme[slot]                                                                = 0;
        }
    }
    recipient.qvr_teammode = flags & 1;
}

bool slotColour(const int slot, Colour& out)
{
    if (slot < 0 || slot >= MAX_SCOREBOARD)
    {
        return false;
    }
    if (cl.qvr_teammode && cl.scores && slot < cl.maxclients && cl.scores[slot].name[0])
    {
        out = teamColourOfRow(cl.scores[slot].colors & 15); // (clothhue: a team game: his team's)
        return true;
    }
    const float h = hueOfByte(cl.qvr_playerhue[slot] - 1);
    if (h < 0.f)
    {
        return false;
    }
    out = Colour{h, satOfByte(cl.qvr_playersat[slot] - 1), lightOfByte(cl.qvr_playerlight[slot] - 1)};
    return true;
}

void report()
{
    const Colour c = own();
    const Colour d = ownDrawn();
    Con_Printf(
        "mp_pcolour_own: slot=%d hue=%d sat=%d light=%d colors=%d clothes=%d teamgame=%d drawnhue=%d drawnsat=%d "
        "drawnlight=%d\n",
        cl.viewentity - 1,
        static_cast<int>(za::lround(wrapHue(c.hue) * 0.5f)) % 180,
        satByteOf(c.saturation),
        lightByteOf(c.lightness),
        coloursOf(c),
        vr_player_clothes_colour.value != 0.f ? 1 : 0,
        teamGame() ? 1 : 0,
        static_cast<int>(za::lround(wrapHue(d.hue) * 0.5f)) % 180,
        satByteOf(d.saturation),
        lightByteOf(d.lightness));
    for (int slot = 0; cl.scores && slot < cl.maxclients && slot < MAX_SCOREBOARD; slot++)
    {
        Colour s;
        if (slotColour(slot, s))
        {
            const glm::vec3 m = markerRgb(s);
            // (hue: as sent; drawnhue, sat, light: as drawn, his team's in a team game; clothes: his flag as sent)
            Con_Printf(
                "mp_pcolour: slot=%d hue=%d sat=%d light=%d colors=%d clothes=%d drawnhue=%d marker=%.3f %.3f "
                "%.3f\n",
                slot,
                cl.qvr_playerhue[slot] - 1,
                satByteOf(s.saturation),
                lightByteOf(s.lightness),
                cl.scores[slot].colors,
                clothesOf(slot) ? 1 : 0,
                static_cast<int>(za::lround(wrapHue(s.hue) * 0.5f)) % 180,
                m.r,
                m.g,
                m.b);
        }
    }
}

void init()
{
    Cmd_AddCommand("vr_playercolour_test", test_f);
    Cmd_AddCommand("vr_clothhue_mask_test", maskTest_f);
}

} // namespace qvr::playercolour

#include "vr_playercolour_test.inc"

// cl_main.c's CL_SignonReply, before its "color": the seat's colours made from its colour (and noted, so a mod's own
// colours stay until the colour changes)
void qvr::playercolour::signon(const SeatCtx& ctx)
{
    using namespace qvr::playercolour;
    const Colour c = own();
    Cvar_SetValueQuick(&cl_color, static_cast<float>(coloursOf(c)));
    colours.get(ctx).coloured = c;
}

extern "C" int VR_PlayerColourOf(float hue, float saturation, float lightness)
{
    return qvr::playercolour::coloursOf(qvr::playercolour::Colour{hue, saturation, lightness});
}

extern "C" int VR_PlayerTeamRow(void)
{
    const int slot = cl.viewentity - 1;
    if (!qvr::playercolour::teamGame() || slot < 0 || slot >= cl.maxclients || slot >= MAX_SCOREBOARD || !cl.scores)
    {
        return -1;
    }
    return cl.scores[slot].colors & 15;
}

int qvr::playercolour::ownerEntity(const client_state_t& client, const entity_t& body)
{
    const int player = body.qvr_colour_player;
    if (!client.scores || player <= 0 || player > client.maxclients || player > MAX_SCOREBOARD)
        return 0;
    return body.colormap == client.scores[player - 1].translations ? player : 0;
}
