// vr_updatepanel.hpp -- the main menu's "Update highlights" panel (his mockup of 2026-12-12): what the version added, a
// card each with a TRY IT OUT button that starts a test scene (vr_scenario.hpp: quakevr/scenarios/<id>.txt). It stands
// on the main menu's own page only, over the content column's right edge and the room right of it, between the status
// box and the zoom buttons, never over the menu's rows nor Continue's card: where it does not fit it is drawn smaller,
// then left out. Its X closes it until the game starts again (kept in memory, never saved).
//
// The next version's highlights: the table at the top of vr_updatepanel.cpp, a line a card. The version is the build's.

#pragma once

namespace qvr::updatepanel
{

// The panel over the main menu (vr_menuui.cpp's VR_MenuDrawOverlay, after the corner's buttons).
void draw();

// Whether a spot of the menu (menu x, y) is on the panel (the menu's rows left alone), or on one of its buttons.
[[nodiscard]] bool at(float x, float y);
[[nodiscard]] bool buttonAt(float x, float y);

// The menus' mouse pressed (K_MOUSE1: a click, the laser's trigger): true when the panel took it (anywhere on it).
bool press();

// The keys' selection (arrows, d-pad, the off hand's stick): Right from a row of the menu gives it to the panel
// (VR_UpdatePanelFocus, menu_main.c); up and down go through its buttons, Enter or A presses, Left, B or Escape gives
// it back. key: true when the panel took it.
[[nodiscard]] bool focused();
void               unfocus();
bool               key(int key, bool repeat);

// vr_mock_mouse / vr_mock_laser highlight<N> (card N's button, from 0) | highlightx | highlighttext (tests): that
// spot's middle (menu x, y); false: not a spot of the panel as drawn.
[[nodiscard]] bool spot(const char* name, float& x, float& y);

// vr_update_highlights [show | close] (Debug > Tests): the panel shown again or closed; prints how it was last drawn.
void command_f();
// vr_menu_highlights_test [quick] (Misc/quakevr/highlights_test.sh): "highlights: N passed, M failed".
void test_f();

} // namespace qvr::updatepanel
