#pragma once

// vr_bindpanel.hpp -- flatscreen play's bindings reminder (wheelui; his words 2026-11-28: "a reminder of all the most
// important flatscreen bindings displayed above the weapon wheel and MMB menu ... Also add the same panel in the menu"):
// the most used flat actions (fire, aim, reload, the wheel, the holster menu, swap, grab, force grab, throw, shove, punch,
// grenade, crouch, flashlight) with their keys as they are bound now (vr_flat_key_*, both keys where two are set; fire
// and aim by their binds), as key caps. One list for both places: over the holster menu and the weapon wheel it is the
// gadget's image (gadget::renderBindPanel, drawn on the window as the holster menu is); in the main menu vr_menuui.cpp
// draws the same rows in the menu's look, with Setup Bindings under them (setupBindings). vr_flat_bind_panel 0: none.
// panelfix (his words 2026-11-28): also the hands' number keys (cycle, holster, drop: left / right), next ammo, attach /
// detach, lie down; the main actions large, the rest smaller in two groups under small titles (Hands, More); in every
// menu page where it fits, its bottom left corner at the menu's (keyboard and pad alike).

#include "vr_bindsetup.hpp"
#include "vr_gadget.hpp"

#include <glm/vec2.hpp>

namespace qvr::bindpanel
{

constexpr int maxRows = 24;

// The rows now (their texts valid until the next call): how many.
int rows(gadget::BindPanelRow* out, int max);

// Over the holster menu and the weapon wheel in flatscreen play (vr_flat_bind_panel): shown, and its size in the menus'
// virtual pixels.
[[nodiscard]] bool      shown();
[[nodiscard]] glm::vec2 size();
// Drawn on the window with its top left at (x, y) (pixels, y down), `scale` window pixels a virtual pixel; its image
// made at most once a frame.
void drawOnWindow(float x, float y, float scale, float alpha);

// bindpanel2 (his words 2026-11-28: "the weapon wheel to have the same reminder panel, but with the current controllers
// image + labeled buttons" ... "the correct icons for the controller buttons ... that match the connected controller
// type"): with a gamepad the device last used, the rows above are its buttons (each bound one's action and Kenney's
// glyph for that pad: vr_bindsetup.cpp's tables and binds, what the Controller Bindings screen edits); and the
// headset's weapon wheel shows the detected controllers' pictures with each bound button's glyph and action beside it
// (vr_wheel_bind_panel): its image this frame (made at most once a frame; not shown: off, or no controller).
[[nodiscard]] gadget::VisorImage headsetImage();

// The main menu's panel (flat screen): shown there (vr_flat_bind_panel, not in a headset).
[[nodiscard]] bool inMainMenu();
// Its Setup Bindings button: the controller binding screen (bindsetup::open) for a controller in use, else Options >
// Controls at the flat keys (keyboard and mouse).
void setupBindings();

// vrmenu3 (his note vrtesthall_2026-12-02_17-33-11: "a bindings reminder panel in the VR menu with the controller
// bindings ... similar to the flat screen one, only for the VR controllers", with its Setup Bindings): the headset's
// menus' panel (vr_menu_bindpanel_headset). Its rows: the detected VR controllers' bound buttons (each its action and
// glyph, as the Controller Bindings screen binds them; a model forced by vr_bindpanel_device), how many.
[[nodiscard]] bool inHeadsetMenus();
// The headset panels' controller (vr_bindpanel_device's model, else bindsetup::detect()): the texts' control icons'
// too (vr_ctrlicons.cpp), so they always match the reminder.
[[nodiscard]] bindsetup::Model headsetModel();
int                            headsetRows(gadget::BindPanelRow* out, int max);
// Its Setup Bindings: the VR controllers' binding screen (bindsetup::open, as VR Settings > Controls > Controller
// Bindings), else Options > Controls.
void setupHeadsetBindings();

// vr_bindpanel_report, vr_bindpanel_setup (the tests').
void init();

} // namespace qvr::bindpanel
