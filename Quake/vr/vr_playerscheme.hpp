// vr_playerscheme.hpp -- nameicons: each player's control scheme (a headset, keyboard and mouse, a gamepad), for the
// small icon by his name on the player markers (vr_coopmarkers.cpp).
//
// His words (2026-12-01, item 4): "It would be nice if each player's floating name also had a small icon showing their
// control scheme (e.g. little VR headset for the VR player, little KB+M for the flatscreen player, little joystick for
// joystick players -- this should also be applied to splitscreen and multiplayer)." So:
//   - each seat's client works out its own scheme each move (current(): a headset while its VR session runs; else a
//     gamepad when its seat is a pad's, or the desk seat's own pad was the device it last used, in_sdl.c's
//     IN_SeatUsesGamepad; else keyboard and mouse) and sends it to its server when it changes ("vr_scheme <n>": live as
//     the player picks up the pad or touches the keyboard);
//   - the server keeps it by slot and sends it on with the other players' places (a byte in QVR_SVC_PLAYERPOS's records,
//     beside the hue: QVR_NET_VERSION 55); each client keeps them in cl.qvr_playerscheme. Splitscreen seats, the mixed
//     desk seat and online players all take that one path.
//   - the icons are a few flat four-cornered shapes in a 24 x 16 box (icon()): crisp at any size, drawn in the marker's
//     colour with dark cut-outs, on the flat screen (Draw_FillQuad) and in a headset (text3d::queueOverlayShape).
//     vr_coop_markers_icons 0 hides them; vr_coop_markers_scheme (Debug) makes this game's players say a scheme.
#pragma once

#include "Zancle/Vocabulary/Span.hpp"

namespace qvr
{
class SeatCtx;
}
namespace qvr::playerscheme
{

enum Scheme : int
{
    None          = 0, // not known (none sent yet)
    Headset       = 1,
    KeyboardMouse = 2,
    Gamepad       = 3
};
constexpr int schemeCount = 4;

[[nodiscard]] const char* name(int scheme); // "none", "headset", "kbm", "gamepad"

[[nodiscard]] int current(const SeatCtx& ctx); // the current seat's scheme now
void send(const SeatCtx& ctx); // the current seat's client, each move: its scheme to its server when it changed

#ifdef QVR_SERVER_TU
[[nodiscard]] int schemeByte(int slot); // the server: slot's scheme as QVR_SVC_PLAYERPOS sends it (0: none)
void              init();               // the "vr_scheme" client command
#endif

// One shape of an icon: four corners (in order round it; a triangle repeats one) in the icon's 24 x 16 box (x right,
// y down); `cut` a dark cut-out drawn over the filled shapes.
struct IconQuad
{
    float x[4];
    float y[4];
    bool  cut;
};
constexpr float iconWidth  = 24.f;
constexpr float iconHeight = 16.f;

[[nodiscard]] za::Span<const IconQuad> icon(int scheme); // the scheme's shapes, fills first (empty: none)

} // namespace qvr::playerscheme
