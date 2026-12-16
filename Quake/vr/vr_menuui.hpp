// vr_menuui.hpp -- the VR menu style: Quake's menus made for a headset by the primitives that draw
// them (a bigger canvas with spaced-out rows, modern sliders, switches and boxes, a highlighted
// row), and a laser pointer that drives Ironwail's menu mouse support.

#pragma once

#include <glm/vec3.hpp>
#include "q_defs.h"
#include "q_sound.h"
#include "vr_hands.hpp"

namespace qvr::menuui
{

// The menu and tool UIs' sounds (one table of the paths; a click is a local, non-spatial sound).
enum class UiSound
{
    Move,   // a cursor or row change, a hover
    Select, // a press, a confirm
    Adjust, // a value stepped, a toggle, a step done
    Deny,   // refused
    Talk,   // a spoken-line cue
    Pickup, // a calibration point taken
};
[[nodiscard]] inline const char* uiSoundPath(const UiSound kind)
{
    switch (kind)
    {
        case UiSound::Move:
            return "misc/menu1.wav";
        case UiSound::Select:
            return "misc/menu2.wav";
        case UiSound::Adjust:
            return "misc/menu3.wav";
        case UiSound::Deny:
            return "doors/basetry.wav";
        case UiSound::Talk:
            return "misc/talk.wav";
        case UiSound::Pickup:
            return "weapons/pkup.wav";
    }
    return "misc/menu1.wav";
}
inline void uiSound(const UiSound kind)
{
    S_LocalSound(uiSoundPath(kind));
}
// (menupause) The world UI panels' own sounds (S_LocalSound's VR_MenuLocalSound: the menu's moves, presses, steps and
// refusals made while a world panel is the menu acted on play sound/vr/worldui_*.wav, a terminal's clicks and beeps,
// make_worldui_sounds.py): how many played so far, and the last one's path (vr_worldui_test).
[[nodiscard]] int         worldSoundsPlayed();
[[nodiscard]] const char* worldSoundLast();

// The banner's place at the right edge at its full size (the menu's content not narrowing it), menu x and y, for the
// filter panel (the same on every menu: listpanelpos); false: none there.
bool bannerColumnNominal(float& x0, float& x1, float& y0, float& y1);
// The VR menu style's banner (VR_MenuDrawBannerColumn): its rect, true at the panel's right edge (menulayout;
// false: under the corner's buttons); whether it was drawn in the last frames.
bool               bannerColumnRect(float& x0, float& x1, float& y0, float& y1);
[[nodiscard]] bool bannerColumnShown();
// menu_vr pos: the version label (vr_menubrand.cpp, VR_MenuDrawVersion) as last drawn: its text, its box (menu x and y)
// and what the menu draws right to under it, or why it was left out.
void printVersionLabel();
// Where the version label is on (vr_menu_version): the menus keep left of x or above y (menu x and y) to stay clear of
// it (a VR page whose rows or help reach under it ends above it: vr_menu.cpp, layout).
[[nodiscard]] bool versionLabelClearance(float& x, float& y);
// menulayout: where the corner's zoom buttons go (the VR menu style): their right end (menu x) and bottom edge (menu
// y), as far above the version box (and the update notice over it) as the box is from the canvas's corner; in that
// corner with the version box off.
void zoomCorner(float& right, float& bottom);
// The version box as last drawn (menu x and y): false when it is not over this menu now.
bool versionBoxRect(float& x0, float& y0, float& x1, float& y1);
// vr_menu_layout_test (Debug > Tools; archive/ROUND26.md, "menulayout"): the sidebar at the panel's left edge with OBS
// and Recording after Relighting, the zoom buttons over the version box, the bindings in their box in the bottom left
// corner, the banner at the right edge, nothing overlapping. Prints "menu_layout: N passed, M failed".
void layoutTest_f();
// vr_console_zone_test (vrconsole): the drop-down console, down in the headset, lies inside the menus' central zone and
// (con_height_vr 1) fills it; its text is of a readable size. Prints "console_zone: N passed, M failed".
void            consoleZoneTest_f();
constexpr float zoomButtonsHeight = 20.f; // their height and width (true pixels: vr_menuui.cpp's ToolbarLayout)
constexpr float zoomButtonsWidth  = 212.f;
// The zoom buttons' top edge (menu y; the canvas's bottom without the VR menu style): the right edge's banner keeps
// above them.
[[nodiscard]] float zoomButtonsTop();
// The version box's "Support on Ko-fi" link and the update notice above it (vr_menubrand.cpp): whether a spot of the
// menu (menu x, y) is on either (over this menu now); the Ko-fi link's middle and the notice's (false: not shown); and
// a press of the menus' mouse (K_MOUSE1: the laser's trigger, a click) on one: true if it took it (its page opened, at
// most once in a second and a half).
[[nodiscard]] bool versionLinkAt(float x, float y);
[[nodiscard]] bool versionLinkSpot(float& x, float& y);
[[nodiscard]] bool updateLinkSpot(float& x, float& y);
[[nodiscard]] bool versionLinkPress();
// The menus' one way to a web page (vr_menubrand.cpp): `url`, a fixed https address of the game's own (never one read
// from a file or a server's answer but the update feed's checked page), in the desktop's browser, on a Quest the
// headset's (SDL_OpenURL); `opened` counts the times asked. False: no browser opened (the caller says the address).
// vr_menu_link_dryrun, and the kit's test runs (QVR_TEST_HIDDEN), open nothing: the address is printed and kept
// (lastLink); vr_menu_link_dryrun 2 fails as well (tests).
bool                      openLink(const char* url, int& opened);
[[nodiscard]] const char* lastLink();
// What a link says for a while once pressed: where its page opened (the headset's player does not see the desktop).
[[nodiscard]] const char* linkOpenedText();
// menu_vr pos: the Recording button (the sidebar's, menulayout; a flat screen's small box in Quake's own menus) as last
// drawn, or why it was left out.
void printRecordingButton();
// The top of the bottom left corner's rows (menu y: the spectator camera's switch, RenderDoc's above it; far below the
// menu without them or without the VR menu style): the banner under the column ends above it (vr_menubrand.cpp).
[[nodiscard]] float cornerRowsTop();
// Whether the menus' mouse spot (m_mousex, m_mousey) is a pointer there: the laser on the panel in the headset (the VR
// menu style), the desktop mouse on a flat screen (ui_mouse; to light something up, `hover`: once it has moved over the
// menus).
[[nodiscard]] bool pointerOn(bool hover);
// Opens Ironwail's menu `state` (m_main, m_singleplayer, m_options...) as its own way in does; m_none closes the menu.
void openMenu(int state);
// A menu is open in the VR menu style's layout: in the headset, or on a flat screen (VR off) (a panel in the window,
// the desktop mouse as the laser: flatPanel(); always, since flatclassic).
[[nodiscard]] bool active();
// The first of those: the headset's (the laser, the hands, the panel in the world).
[[nodiscard]] bool inHeadset();
// The main menu's bindings panel as last drawn (wheelui; vr_bindpanel_report): its room, its letters, its button.
void bindPanelReport();
// The second: the flat screen's panel.
[[nodiscard]] bool flatPanel();

// vr_menu_zoom [in | out | reset] [vr | flat]: the menu's zoom (the corner's - and + buttons) stepped by 1.1 or back
// to the shipped size, in the layout shown (or the one named): the headset's vr_menu_scale, the flat screen's panel
// (vr_menu_flat_scale, and its place on reset). Alone: MENUZOOM, each.
void zoom_f();

// The menu panel's height in world units while the style is active (0 otherwise): one menu pixel
// (a character is 8) is vr_menu_scale units, as in the old engine, whatever the canvas's size.
[[nodiscard]] float panelHeight();

// That height whether or not a menu is open: what the canvas is sized for in the headset (vr_panel.cpp,
// vr_menu_resolution), so that opening a menu does not make it again.
[[nodiscard]] float styledPanelHeight();

// The menus' height in menu pixels: Quake's 200, or with the style active, 200 times
// vr_menu_height (whole rows), the 320 x 200 of Quake's layout in its middle. The VR pages lay
// out their list and help in it.
[[nodiscard]] int menuHeight();

// A world panel's own menu height (vr_worldui.cpp, its map's `menuheight`: a tall panel's page shows more rows), set
// while the menu draws or handles that panel (vr_menu_instances.inc WorldScope), 0 after: the menus' own. The rows'
// spacing shrinks to match (their height times spacing kept: the panel's letters as sharp), never below 1.
void setWorldHeight(int menuPixels);

// Once per frame, before the controller buttons become keys: where each hand points on the panel;
// the pointing hand's spot is the menu's mouse.
void update(const hands::State& s);

// A trigger press or release (`key` the key it would send): K_MOUSE1 instead while it points at the
// menu (and for the release of such a press). A press also makes that hand the pointing one.
[[nodiscard]] int triggerKey(int hand, bool down, int key);

// A grip pressed or let go (vr_menu_grab, MULTI_MENU.md stage 1): with the laser on the panel's frame it takes hold of
// the panel and true is returned (its key is not sent, nor its release's); on the panel's face it takes hold once the
// hand moves (the key still sent: the sliders' fine modifier until then).
[[nodiscard]] bool gripButton(int hand, bool down);

// A hand's laser: where it starts and its direction, at the pose the eyes are drawn with (the floating keyboard's).
[[nodiscard]] bool laserRay(const hands::State& s, int hand, glm::vec3& origin, glm::vec3& dir);

// A stick was pushed in the menus: a grip held on the panel's face is the fine modifier then, never a grab.
void sticksPushed();

// vr_menu_panel [reset]: prints where the menu panel is (MENUPANEL), or puts it back in front of the head.
void panelPlace_f();

// Draws the laser and its spot on the panel, in the eye being rendered (after the panel), and the spectator camera's
// preview (vr_spectator_preview) under it (not in the camera's own view).
void drawInEye(const hands::State& s);

// The laser from `start` to `end` (with its spot there when `onPanel`; brighter while `held`), in the eye being
// rendered: the menus' (`size` 1), and the toolgun's panel's (thinner: vr_toolgun_laser_size).
void drawLaser(const glm::vec3& start, const glm::vec3& end, bool onPanel, bool held, float size);

// The VR menu style's widgets drawn wherever the 2D pass draws (the toolgun's panel: vr_toolgun_panel.cpp), in its
// coordinates: a switch (19 wide, round the row y's middle, y + 4), a slider (Quake's: 10 cells from x, the value's
// text `desc` at x + 96), a button (x0..x1, `half` high each way of yc; lit: the selected one's colours).
void paintSwitch(float x, float y, bool on);
void paintSlider(int x, int y, float range, const char* desc);
void paintButton(float x0, float x1, float yc, float half, bool lit);

// Menu Look (archive/ROUND25.md, "Menu look"): the selected row's bar x0..x1 round yc, `half` (true pixels) each way
// (false: none drawn: the corner's buttons have the selection); a section's fold arrow at xc, yc,
// `size` from its middle to its tip, pointing right folded (open 0) and turning down as it opens (open 1).
bool rowHighlight(float x0, float x1, float yc, float half);
void paintFoldArrow(float xc, float yc, float size, float open);
// A Search result's row's flash (vr_menu.cpp drawFlash): a glowing bar x0..x1 round yc, `alpha` (0..1) its strength.
void paintFlash(float x0, float x1, float yc, float half, float alpha);

// Whether a menu in the headset shows the spectator camera's preview (vr_spectator_preview, while the camera is on;
// placed by the last 2D pass): vr_stereo.cpp then makes it from the camera's image.
[[nodiscard]] bool spectatorPreviewWanted();

// "Back to game": closes the menu from whatever page it is on, remembering that page for the next
// time it opens (vr_menu_remember), with a pulse in `hand`. The panel's top-left button, or the
// menu button held.
void backToGame(int hand);

// Whether the corner's buttons are over the menu: whenever a menu is open, in the headset and on a flat screen (VR
// off) (the desktop mouse clicks them there).
[[nodiscard]] bool toolbarShown();

// The corner's buttons under "Back to game" ("Advanced Settings", "Levels", "Checklist"; vr_menuui.cpp): the column's
// bottom (menu y; far above the menu when they are not shown), where the menus' rows start at the
// latest; whether the sticks' selection is on them (the menu's own cursor then hidden); and the
// selection moved onto them from a VR page's end (dir 1: down, onto the top one; -1: up, onto the
// bottom one).
[[nodiscard]] float toolbarBottom();
[[nodiscard]] float toolbarRight(); // the buttons' right edge (menu x; far left when they are not shown)
[[nodiscard]] float toolbarLeft();  // and their left edge (menu x; far left when they are not shown)
[[nodiscard]] float toolbarTop();   // and the first one's top edge (menu y; far up when they are not shown)
[[nodiscard]] bool  toolbarFocused();
// The mouse wheel on a list with a scroll bar: the rows a notch scrolls it (vr_menu_wheel_scroll's part of the
// `visible` rows, at least 1); 0 with that setting at 0 (the wheel moves the selection a row, as before).
[[nodiscard]] int wheelRows(int visible);
// In the headset: whether the column (its buttons, the banner under them, the spectator switch) stands clear left of
// what the menu draws, so that the menu's rows start at its top rather than below the buttons; and the nearest the
// column comes to the menu (menu x: the menu's leftmost text, less a gap).
[[nodiscard]] bool  toolbarBeside();
[[nodiscard]] float toolbarLimit();
// The status box's bottom (menu y) where it is over a menu reaching right to `contentRight` (menu x); far above the
// menu where it is not (or is off).
[[nodiscard]] float statusBottom(float contentRight);
// The VR menu style's content column (menulayout3, his item 20: "a very subtle panel background and border around the
// area of menu contents"): a vertical slice of the whole panel, vr_menu_column_width wide (menu pixels) round x 160,
// the same on every page; every page's contents within it, the corner's widgets (sidebar, bindings, status box, banner,
// version box, zoom buttons, filter panel) beside it, vr_menu_column_gap clear (menu::contentLeft, contentLeftBelow and
// contentRightBelow report its edges). Its edges (menu x and y); false where it is not shown (not the VR menu style).
[[nodiscard]] bool contentColumn(float& x0, float& x1, float& y0, float& y1);
// The breadcrumb trail along its top (menulayout3, his item 18): its bottom (menu y; -1e9 where there is none), the
// pages' titles and Ironwail's lists under it; and a crumb's middle (vr_mock_mouse / vr_mock_laser crumb<N>).
[[nodiscard]] float breadcrumbBottom();
[[nodiscard]] bool  crumbSpot(int i, float& x, float& y);
void                focusToolbar(int dir);
// The corner's button of that test name (vr_mock_laser's: "console", "advanced"...): its label, nullptr when it is not
// shown (Console and New Panel on a flat screen: vr_menu_quick_test).
[[nodiscard]] const char* toolShownLabel(const char* name);
// The last list scrollbar's thumb drawn in the menu style (VR_MenuDrawTextBox): its edges (menu x and y) and its look
// (0, 1 hovered, 2 dragged); drawn false before any.
struct ThumbDrawn
{
    bool  drawn{false};
    float x0{0.f}, x1{0.f}, top{0.f}, bottom{0.f};
    int   state{0};
};
[[nodiscard]] ThumbDrawn lastThumb();

// vr_mock_laser <x> <y> | back | search | console | advanced | levels | maps | obs | recording | checklist | zoomin |
// spectator | kofi | off (tests): the main hand's laser on a spot of the menu, on one of the sidebar's buttons, the
// zoom buttons, the spectator camera's switch (bottom left) or the version box's Ko-fi link (bottom right), whatever
// the hand's pose.
void mockLaser_f();
// vr_spectator_preview_report (specthird): the menus' spectator preview as last placed (its frame, menu x and y), the
// bindings reminder's box and the corner's rows beside it, and each quick button above it (its name, state, box).
// `vr_mock_laser spec<n>` points at quick button n (0 Third Person, 1 FOV, 2 HUD, 3 Clean).
void spectatorPreviewReport_f();
void laserFingerTest_f();
// vr_menu_bindpanel_vr_test (vrmenu3): the headset's main menu shows the VR controllers' bindings reminder, its rows
// the Controller Bindings screen's bound buttons; its Setup Bindings pressed with the laser opens that screen.
void bindPanelVrTest_f();

// vr_mock_mouse <x> <y> | <button> [click] (tests, flat screen): the desktop mouse moved to a spot of the menu (menu
// coordinates) or onto one of the corner's buttons (as vr_mock_laser names them), as the window's mouse motion moves
// it (M_Mousemove), and with `click` a left click there (K_MOUSE1 pressed and released). The window's own mouse (the
// flat screen's VR layout: its panel's corners): window <x> <y> | by <dx> <dy> (window pixels; by: from where it is) |
// corner <tl | tr | bl | br> (in that corner's grab zone) | press | release (the left button) | wheel <up | down>.
void mockMouse_f();

// vr_mock_key <key> (tests): that key pressed and released (as Key_Event; its name as bind takes it), then the menu and
// the corner button the keys selected (-1: none).
void mockKey_f();

// menu_vr pos: where the pointing hand's laser meets the menu (on which panel, its uv).
void printLaser();

// The main hand's stick (up and down, `y`) in a menu, once a frame: scrolls a page with a
// scrollbar, a row at a time at a rate growing with the push. False (nothing done) when the
// page does not scroll: the stick navigates there.
bool scrollStick(float y);

// A VR page's slider in the VR menu style (as VR_MenuDrawSlider): `range` its value's share of the
// bar, `past` -1 or 1 when the value lies beyond the bar's left or right end (the thumb stays at
// that end, a lighter colour, an arrow outside it pointing on). False (nothing drawn) without the
// style: Quake's slider is drawn instead.
void drawCrumbChip(float x0, float x1, float yc, float half, float size, float pad, const char* label, bool hot, bool here, bool arrow);
bool drawSlider(int x, int y, float range, int past, const char* desc);

// A progress bar on the row at y, from x0 to x1, filled to `fraction` (0..1): a track and its fill, as the sliders'.
// False (nothing drawn) without the style: the menu draws Quake's (vr_menu.cpp, progressBar).
bool drawProgress(int x0, int x1, int y, float fraction);

// An open drop-down list's highlighted choice (vr_menu.cpp): a bar from x0 to x1 on the row at y, in either menu style.
void drawListHighlight(float x0, float x1, int y);
// A gamepad's menu cursor (padflat; vr_pad_cursor): where it is (window pixels) and whether it shows; drawn over the
// flat screen's menus (VR_End2D); vr_menu_pad_report's line.
[[nodiscard]] bool padCursor(float& x, float& y);
void               drawPadCursor();
void               padCursorReport();
// splitmenu2 (vr_seat_menupad_test): the corner's shortcut button labelled `label`, its middle (menu x, y; in the menus'
// window: SCR_MenuWindowBegin), false: not shown; the label of the button under the menus' mouse (nullptr: none).
[[nodiscard]] bool        toolPlace(const char* label, float& cx, float& cy);
[[nodiscard]] const char* toolUnderMouse();

} // namespace qvr::menuui
