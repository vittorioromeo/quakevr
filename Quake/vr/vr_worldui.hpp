// vr_worldui.hpp -- the maps' menu panels (Doom 3's world-space UIs; his note 2026-12-01, item 10): a clipped part of
// one of the VR pages (the menu's own page and widgets, the world menu instance: menu::worldInstance) on a CRT board in
// the map (a map board's look, in its phosphor hue: vr_worldtext_hue), used in the game without pausing it. Pointed at
// from near enough (vr_worldui_reach) while facing it: on a flat screen the ray through the view's middle (an arrow
// cursor where it meets the panel), in a headset either hand's laser (the menu's). While pointed at, the attack button
// (flat) or that hand's trigger (headset) is the menu's left button there instead: a click picks, a held press drags a
// slider. Its settings are the menu's cvars.
//
// A panel is a map entity, func_vr_worldui (point; read by the client from the map's entities, no game code: the
// server frees it, pr_edict.c QVR_WORLDUI_CLASS): `page` the page's title (as {menu:...}), `clip` "x0 y0 x1 y1" the
// part shown (menu coordinates: 320 across the page's column, its rows 8 apart; default "0 0 320 200"), `width` its
// width in units (its height from the clip's shape), `angle` the way it faces, its origin its middle, `reach` (optional)
// how near in units it is used from (a big panel's: the larger of it and vr_worldui_reach), `menuheight` (optional) its
// page's height in menu pixels (a tall panel's: more rows; its rows less spaced, its letters as sharp: menuui::
// setWorldHeight). A page whose rows are all
// one mode's (vrOnly) has no panel in the other. Tests: vr_worldui_dump,
// vr_worldui_point (a mock pointer), vr_worldui_add (one in front of you), vr_worldui_test, vr_runpanel_test.

#pragma once

#include "vr_hands.hpp"
#include "vr_posing.hpp"

namespace qvr::worldui
{

// The host frame, with this frame's hands (vr_main.cpp): the map's panels read (once a map), each pointer tested, the
// panel pointed at given its mouse, the near ones queued for the scene (text3d::queueImageBoard).
void frame(const hands::State& s);

// After carried props follow the drawn hands, so the laser and glass use the same pose.
void tablets(const hands::State& s);

// The 2D pass's end (VR_End2D, flat and headset): the near panels' images (their pages drawn, the clip copied).
void render();

// In the eye being drawn (panel::drawInEye, in the game): the laser of the hand pointing at a panel.
void drawInEye(const hands::State& s);

// A controller's button (vr_input.cpp): the trigger of a hand whose laser is on a panel is its click (and its release
// the click's end). True when taken.
[[nodiscard]] bool button(int hand, posing::Button b, bool down);

// +attack / -attack (cl_input.c, VR_WorldUiAttack): with the view's middle on a panel (flat), the menu's click
// instead. Player 1's only: another splitscreen player's fire is his shot (and, at a panel, tells him how to open his
// own settings: seatHint). True when taken.
[[nodiscard]] bool attack(bool down);

// The mouse wheel in the game (Key_Event, VR_WorldUiKey): with the view's middle on a panel (flat), it scrolls the
// panel (a clip shorter than its page: down its page; else its menu's list). True when taken (both its edges).
[[nodiscard]] bool wheel(int key, bool down);

// A hand's stick, up and down (vr_input.cpp, in the game): with its laser on a panel that scrolls, it scrolls it (not
// the walking hand's: hands::moveHand). True when taken (the stick's up and down then do nothing else).
[[nodiscard]] bool stick(int hand, float y);

// A panel is pointed at now (either hand) by the current seat: player 1's alone ever is.
[[nodiscard]] bool pointing();

// A panel of this map shows menu page `page` now (the panels on, its page with a row of this mode's): vrstart's Next
// Run panel, the hub's teleporter then starting the run as it says (vr_menu_runsetup.inc runSetupHubStart).
[[nodiscard]] bool showsPage(int page);

// Flat-screen play (his words 2026-12-01): pointing at a panel with both hands empty, the main hand points its index
// finger at the cursor and the other rests at his side (vr_flat_wuipoint_*), eased in and out. After flatplay's other
// poses (flatplay::poseHands); `aim` the view's angles. Player 1's hands alone, as the pointer.
void flatPose(hands::State& s, const glm::vec3& aim);
// How far `hand`'s fingers are in the pointing pose, 0..1 (the index out, the others closed: vr_view.cpp's finger curls).
[[nodiscard]] float flatPointShare(int hand);

void registerCommands();

} // namespace qvr::worldui
