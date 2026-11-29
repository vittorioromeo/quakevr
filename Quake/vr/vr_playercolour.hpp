// vr_playercolour.hpp -- splitmenu2: a player's colour is his Player Effects Hue (vr_player_hue).
//
// His words (2026-11-30, item 5): "The old "shirt color" and "pants color" settings from the legacy Quake multiplayer
// settings should be completely removed. The color of the player position markers/etc should come from the chosen player
// effects hue." So:
//   - the shirt and pants colours are no setting any more (gone from Multiplayer > Setup, which has the hue instead): each
//     player's are made from his hue (rowOfHue: the Quake colour row nearest it, shirt and pants alike), set as his
//     _cl_color whenever his hue changes and sent at sign-on as ever. So the scoreboards' colours, the bodies' colour
//     map and deathmatch teams (teamplay: the team is the pants' colour) follow the hue: a team is a band of hues. A mod
//     that sets colours itself (its own "color" stuffcmd) keeps them until the player picks another hue.
//   - the hue itself goes to the server ("vr_hue <degrees>", each seat's client) and on to every client with the other
//     players' places (QVR_SVC_PLAYERPOS's records: QVR_NET_VERSION 52): the player markers take it exactly
//     (vr_coopmarkers.cpp; cl.qvr_playerhue).
#pragma once

namespace qvr::playercolour
{

[[nodiscard]] int rowOfHue(float hue);           // the Quake player colour row (0-13) nearest a hue (degrees)
[[nodiscard]] int coloursOfHue(float hue);       // ... as _cl_color holds it (shirt * 16 + pants)
void send();                                     // the current seat's client, each move: its hue's colours and the hue sent when changed
[[nodiscard]] int hueByte(int slot);             // the server: slot's hue as QVR_SVC_PLAYERPOS sends it (255: none)
[[nodiscard]] float hueOfByte(int b);            // ... read back (-1: none)
void init();                                     // the "vr_hue" client command

} // namespace qvr::playercolour
