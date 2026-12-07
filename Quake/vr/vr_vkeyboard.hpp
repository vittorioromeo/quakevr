#pragma once

// vr_vkeyboard.hpp -- the floating keyboard (vrkeyboard, archive/ROUND26.md; his words 2026-11-30): one QWERTY keyboard for
// every text field, in place of the Search, Console and Map Library pages' own.
//
//   in the headset   while a menu or the drop-down console is open: a panel below the menu's, centred, tilted back
//                    (vr_keyboard_tilt), clicked with either hand's laser; its top bar (or a grip anywhere on it) drags
//                    it, its bottom right corner resizes it (vr_keyboard_x, _y, _z, _size: remembered);
//   flat screen      only with a gamepad as the last input (vr_keyboard_flat), on the Search, Console and Map Library
//                    pages: the same keyboard over the window's foot, clicked with the pad's menu cursor (A) or the
//                    mouse, its bar dragged with either (vr_keyboard_flat_x, _y: remembered);
//   minimized        the toggle at the bar's right end (vr_keyboard_min, remembered): only the bar shows (the field's
//                    text; the desk keyboard still types), dragged as before; the toggle again brings the keys back;
//   its keys         letters, digits and symbols (Shift for one key, Caps Lock until pressed again), Backspace, Tab,
//                    Enter, Space, Clear and the arrows, sent as a desktop keyboard's (Char_Event, Key_Event): each
//                    page and the console take them as they take typing; a letter where nothing takes text opens Search;
//   history          under the keys, the inputs given before for the field's kind (Search's, the Map Library's: kept in
//                    vrkeyboard_history.txt; the console's own command history), a click puts one back.

#include <glm/vec3.hpp>
#include "vr_hands.hpp"

namespace qvr::vkeyboard
{

// Each frame in the headset, before the menus' laser (menuui::update): where the keyboard is, the lasers on it, a drag
// or resize under way, a held key's repeat.
void update(const hands::State& s);

// Its image drawn (VR_End2D, after the 2D pass), and shown: in the eyes (panel::drawInEye, after the menus' panels) or
// over the window (flat, with a gamepad).
void render();
void drawInEye(const hands::State& s);
void drawFlat();

// Shown this frame (in the eyes, or on the flat screen).
[[nodiscard]] bool shown();

// A hand's laser is on the keyboard (the menus' panel then gets nothing from it); where it meets it.
[[nodiscard]] bool laserOn(int hand, glm::vec3* point = nullptr);

// A hand's trigger or grip on the keyboard taken by it (a key pressed, a drag or resize begun or ended); false: the
// menus' as before.
[[nodiscard]] bool trigger(int hand, bool down);
[[nodiscard]] bool grip(int hand, bool down);

// The flat screen's gamepad cursor clicked at window pixels (x, y): true when the keyboard took it (a key, the minimize
// toggle, its bar taken: dragged with the cursor until flatRelease).
[[nodiscard]] bool flatClick(float x, float y);
// The pad's A let go: true when it ended a drag of the bar (its release then goes nowhere).
[[nodiscard]] bool flatRelease();
// The mouse's left button pressed in a menu (VR_MenuKey, first): true when the flat keyboard took it (as flatClick; a
// drag of the bar follows the mouse while the button is held).
[[nodiscard]] bool mouseClick();

// Each client frame (flat and headset): the field typed into followed (its text kept in the history when left), the
// test's step.
void frame();

void registerCommands(); // vr_keyboard_test, vr_keyboard_reset, vr_keyboard_info

// A key pressed as a hand would (vr_textedit_test): its label ("Shift", "Bksp", "<-", "->", "Clear") or its letter.
bool               pressNamed(const char* name);
[[nodiscard]] bool shiftLatched();
// menufix1205 (tests): the flat keyboard's key for letter or digit `lower`, its rect in window pixels (as the pad's
// cursor would be over it); false when the flat keyboard is not shown or has no such key.
[[nodiscard]] bool flatKeyRect(char lower, float& x0, float& y0, float& x1, float& y1);
// Whether the flat screen's keyboard was shown when last drawn.
[[nodiscard]] bool flatShown();

} // namespace qvr::vkeyboard
