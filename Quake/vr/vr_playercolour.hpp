// vr_playercolour.hpp -- splitmenu2, fxhsl: a player's colour is his Player Effects Hue, Saturation and Lightness
// (vr_player_hue, vr_player_saturation, vr_player_lightness).
//
// His words (2026-11-30, item 5): "The old "shirt color" and "pants color" settings from the legacy Quake multiplayer
// settings should be completely removed. The color of the player position markers/etc should come from the chosen player
// effects hue." And (2026-12-05, fxhsl): "add customizable saturation and lightness to the player effect ... and ensure
// that they're applied consistently and also synchronized in splitscreen and multiplayer". So:
//   - the shirt and pants colours are no setting any more (gone from Multiplayer > Setup, which has the colour instead):
//     each player's are made from his colour (rowOf: the Quake colour row nearest its hue, shirt and pants alike; the
//     grey row for a colour that is nearly grey or black), set as his _cl_color whenever his colour changes and sent at
//     sign-on as ever. So the scoreboards' colours, the bodies' colour map and deathmatch teams (teamplay: the team is
//     the pants' colour) follow it. A mod that sets colours itself keeps them until the player picks another colour.
//   - the colour itself goes to the server ("vr_hue <degrees> <saturation> <lightness>", each seat's client; a client
//     that sends the hue alone has the defaults) and on to every client with the other players' places
//     (QVR_SVC_PLAYERPOS2's records, QVR_NET_VERSION 56; an older QVR_SVC_PLAYERPOS, a demo's, reads the defaults):
//     the player markers take it exactly (vr_coopmarkers.cpp; cl.qvr_playerhue, _playersat, _playerlight).
//   - every colour of it is made by hue::shade (vr_hue.hpp): the effects, the markers, the menus' swatches.
#pragma once

#include <glm/vec3.hpp>

namespace qvr
{
class SeatCtx;
}
namespace qvr::playercolour
{

// A player's colour: hue (degrees), saturation (0..2, 1 as made), lightness (0..1, 0.5 as made).
struct Colour
{
    float hue{0.f};
    float saturation{1.f};
    float lightness{0.5f};
};

[[nodiscard]] Colour own(); // the current seat's (its cvars)

[[nodiscard]] int       rowOfHue(float hue);        // the Quake player colour row (0-13) nearest a hue (degrees)
[[nodiscard]] int       rowOf(const Colour& c);     // ... of a colour (the grey row 0 when nearly grey or black)
[[nodiscard]] int       coloursOf(const Colour& c); // ... as _cl_color holds it (shirt * 16 + pants)
[[nodiscard]] glm::vec3 markerRgb(const Colour& c); // his player marker's colour (bright and a little pale)
void send(const SeatCtx& ctx); // the current seat's client, each move: its colours and the colour sent when changed

// The wire (QVR_SVC_PLAYERPOS2): hue / 2 (255 none), saturation * 100 (0..200), lightness * 200 (0..200); 255 none.
[[nodiscard]] int   hueByte(int slot);   // the server: slot's hue byte (255: none)
[[nodiscard]] int   satByte(int slot);   // ... saturation byte
[[nodiscard]] int   lightByte(int slot); // ... lightness byte
[[nodiscard]] float hueOfByte(int b);    // ... read back (-1: none)
[[nodiscard]] int   satByteOf(float s);
[[nodiscard]] int   lightByteOf(float l);
[[nodiscard]] float satOfByte(int b);                 // (none: 1)
[[nodiscard]] float lightOfByte(int b);               // (none: 0.5)
[[nodiscard]] bool slotColour(int slot, Colour& out); // the client: a player's colour as drawn (his team's in a team game)
void                 report();                        // vr_mp_avatars: "mp_pcolour:" lines (mp_test.py)
[[nodiscard]] float  wrapHue(float h);
[[nodiscard]] Colour colourFromArgs();
void                 registerHue();
void                 signon(const SeatCtx& ctx);
void                 init(); // the "vr_hue" client command, the test

// clothhue (his words 2026-12-05: "an option, on by default, that changes the hue of the player model's clothes to
// match the player color ... especially important in multiplayer to easily recognize players"; and "in team-based modes
// (e.g. team deathmatch) the player colors (including hud and clothes) are forced to the respective team's colors"):
//   - vr_player_clothes_colour (per player, default 1): his body's clothes -- the texels of the colour map's shirt and
//     trousers rows, 1 and 6, on Quake VR's body (its skins' palette colours) and on id's player.mdl -- dyed his colour
//     (the humanoids' recolour, vr_humlook.cpp's player key; their own shading kept), as every player sees him: his own
//     body (and its mirror copy), the other players' bodies (seats too), their dead bodies. Off: the colour map's row.
//   - the server sends every player's colour and flag in every game, deathmatch too (QVR_SVC_PLAYERCOLOURS, when one
//     changes and to a joining client; "vr_hue <h> <s> <l> <clothes>"; QVR_NET_VERSION 57); a demo without it: none.
//   - a team game (deathmatch with teamplay, the server's): each player's colour is his team's, the team being his
//     trousers' row as the server has it (Quake's own: teamplay's team is the pants colour; the rogue team modes set it
//     too): his effects, his marker, his clothes (dyed whatever his flag), on every client and seat alike. His own
//     colour is kept and comes back outside one.
[[nodiscard]] bool   teamGame();                 // the client: its server's game a team game
[[nodiscard]] Colour teamColourOfRow(int row);   // a team's colour (its trousers' row 0-15)
[[nodiscard]] bool   ownTeamColour(Colour& out); // the current seat's team's colour (a team game), else false
[[nodiscard]] Colour ownDrawn();                 // the current seat's colour as drawn (its team's, or own())
[[nodiscard]] bool   clothesOf(int slot);        // a player's clothes flag as sent (none: false)
// The alias instance's recolour rows of a player's body (vraliasinstance_t's recolor; the humlook dye): true when `e`
// is a player's body (his, another player's, a dead one; id's player.mdl in a player's colours) whose clothes are dyed.
[[nodiscard]] bool clothesRows(const struct entity_s* e, float rows[4][4]);
void               serverFrame();                         // the server: every colour, sent when one changed
void               serverWriteAll(struct sizebuf_s* msg); // ... to a joining client
void               parseColours();                        // the client: QVR_SVC_PLAYERCOLOURS

} // namespace qvr::playercolour
