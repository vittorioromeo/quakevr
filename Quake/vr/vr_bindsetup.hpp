// vr_bindsetup.hpp -- the Controller Bindings screen (archive/ROUND26.md "ctrlbind"): the controller in use (the headset's
// controllers by their OpenXR interaction profile and the headset's name, a flat screen's gamepad by SDL's controller
// type) drawn with each button labelled by what it is bound to; a label dragged onto another swaps the two bindings, a
// click picks the button's action from a list of every action. One screen for VR (the laser) and flat (the mouse, the
// pad), drawn by the menus' 2D pass (m_bindsetup, menu.c). It edits Quake's binds (the gamepad keys the controllers send:
// vr_input.cpp, in_sdl.c), so configs keep working. Pictures and anchors: Misc/quakevr/make_controller_art.py.
// Splitscreen (split20, docs/vr-port/SPLITSCREEN.md): each seat's screen is its own and edits its own bindings (Key_Seat:
// a seat 2-4's pad has its own bind table, saved per seat by vr_seat.cpp's seat_bind lines); seat 1 opens it from the
// menu, a seat 2-4 from the menu it opened (splitopts: the same screen in its tile, its pad's picture, "Player N").

#pragma once

namespace qvr::bindsetup
{

// The controllers the screen knows (each has a picture: several share one).
enum class Model : unsigned char
{
    Quest3,
    Quest3S,
    Quest2,
    Quest1, // Quest 1 and Rift S: Touch's second generation (Quest 2's picture)
    QuestPro,
    RiftCV1,
    Touch, // Touch controllers on an unknown headset (Quest 3's picture)
    Index,
    Vive,
    Wmr,
    ReverbG2,
    Pico,
    ViveCosmos, // Cosmos and Focus 3 (Touch-shaped)
    Frame,
    SimpleVr,
    Xbox360,
    XboxOne,
    PlayStation,
    SwitchPro,
    GenericPad,
    Keyboard, // no gamepad: the keyboard's bindings are Options > Controls
    Count
};

[[nodiscard]] const char* modelId(Model m);   // "quest3", the menu_bindsetup argument
[[nodiscard]] const char* modelName(Model m); // "Meta Quest 3"
[[nodiscard]] bool        modelFromId(const char* id, Model& out);

// Detection: the headset's controllers from an interaction profile ("/interaction_profiles/oculus/touch_controller" or
// "" if none yet) and the headset's name (OpenXR's systemName); a gamepad from SDL's controller type
// (SDL_GameControllerType; -1: no gamepad).
[[nodiscard]] Model modelForProfile(const char* profile, const char* systemName);
[[nodiscard]] Model modelForPad(int sdlType);
// The controller in use now: the headset's while VR runs, else the gamepad's, else Keyboard.
[[nodiscard]] Model detect();

// Opens the screen (from Options > Controller Bindings, the VR menu, the main menu's bindings panel's Setup Bindings:
// vr_bindpanel.cpp): `model` shown instead of the detected one when not Count. False when it did not open (keyboard and
// mouse: no controller in use): the caller opens the keyboard's page instead (VR_BindSetup_Open: Options > Controls).
[[nodiscard]] bool open(Model model = Model::Count);
// vrkick2 (vr_kick_test): whether `key`'s shipped binding (vr_bindings.cfg's) is `command`.
[[nodiscard]] bool shippedBindingIs(int key, const char* command);
// tutbinds (the tutorial's keys panels' Reset): the `count` `commands`' keyboard and mouse keys back to default.cfg's
// (their other keyboard and mouse keys unbound; a gamepad's buttons kept). default.cfg read once (gemrev3 4).
void resetKeyboardBinds(const char* const* commands, int count);

// tutbinds: this screen on a map's panel (vrtutorial's keys wall with a controller in use; vr_worldui.cpp's "Controller
// Bindings" panel): its own state (the menu's untouched), the controller in use's picture (detect()), Reset and no
// Back. worldDraw draws it into the canvas being drawn with the pointer at (x, y) (menu coordinates; `pointing`: on
// the panel), the left button `held`: `transform` the menu canvas's (as menu::worldDraw's), `box` the part it drew
// (menu x0 y0 x1 y1). worldClick: the pointer's press or release at (x, y) (a label's pick or drag, Reset, the action
// list's pick); worldScroll: the open action list's rows; worldLook: changes when what it shows does.
void                   worldDraw(float x, float y, bool pointing, bool held, float (&transform)[4], float (&box)[4]);
void                   worldClick(float x, float y, bool down);
bool                   worldScroll(int rows); // (0: whether its list is open to scroll)
void                   worldReset(); // a new map's panels: the screen built afresh (no list left open, nothing forced)
[[nodiscard]] unsigned worldLook();
// (vr_worldui_keys_test) The world screen as last drawn: label `i`'s box (menu coordinates) and its button's key (-1:
// fixed), false past the last; what `key` does there (the screen's binding: a bind's command or a flat key's cvar); the
// open action list's row `row` (its middle, its action's command), false when closed; the Reset button's middle.
[[nodiscard]] bool        worldLabel(int i, float (&box)[4], int& key);
[[nodiscard]] const char* worldBinding(int key);
[[nodiscard]] bool        worldListRow(int row, float& x, float& y, const char*& command);
[[nodiscard]] bool        worldResetButton(float& x, float& y);

[[nodiscard]] int cursorKey(); // the current seat's screen: the selected button's key (-1: none; vr_seat_bind_test)

// split21 labels: what gamepad button `key` does for the current seat, named as this screen names it with a gamepad
// shown (flat play's flat key on it if one has it, the seat's own buttons included, else its bind; `bind` non-null:
// that bind in place of the seat's, a joining seat's): the action's name, "" nothing. seat::padRows (the join screen's
// layout, the seat menu's Controls page).
[[nodiscard]] const char* padButtonAction(int key, const char* bind = nullptr);
void bindButton(int key, const char* command); // the current seat's screen's pick of `command` for `key` (a flat key's
                                               // name: its button moved; vr_seat_padlabels_test)

// The reminder panels' data (vr_bindpanel.cpp; ROUND26 "bindpanel2"): a controller's small pictures (a VR pair, the
// left hand first, or a gamepad) and each of its buttons as this screen labels it, from the same tables and binds, so
// the panels show what the screen edits. Keyboard: none (0).
struct PanelButton
{
    int         picture{0};     // 0 the left hand or the pad, 1 the right hand
    float       u{0.f}, v{0.f}; // its anchor on that picture (0..1)
    const char* name{""};       // "Trigger", "A"
    const char* glyphName{""};  // its glyph's file (gfx/vr/glyphs/<glyphName>)
    const void* glyph{nullptr}; // that glyph loaded (a qpic_t, for Draw_SubPic; nullptr: none)
    const char* action{""};     // its binding's name ("Attack"; "" unbound)
    bool        fixed{false};   // the menu button (never rebound)
};
struct PanelPictures
{
    const void* pic[2]{nullptr, nullptr}; // qpic_t (nullptr: not found)
    float       aspect[2]{1.f, 1.f};      // height / width
    int         count{0};
};
// Its buttons into `out` (up to max): how many.
[[nodiscard]] int panelButtons(Model m, PanelPictures& pictures, PanelButton* out, int max);

// ctrlicons (vr_ctrlicons.hpp): the glyph (a qpic_t, as PanelButton's) of a text's control name `id` ("trigger_l",
// "grip", "a", "click_r", "stick_l", "menu": vr_ctrlicons.hpp lists them) on VR controller `m`, the same file the
// panels and this screen show for that button; nullptr for a gamepad, the keyboard, an unknown name or a button the
// controller lacks. `glyphName` (optional): its file's name ("" none). The mouse's ids (mouseGlyphId's) are its
// drawn glyphs whatever `m` is (keycaps).
[[nodiscard]] const void* buttonGlyph(Model m, const char* id, const char** glyphName = nullptr);

// keycaps: mouse button `key`'s icon id ("mouse1".."mouse5", "mousewheelup", "mousewheeldown"), else nullptr.
[[nodiscard]] const char* mouseGlyphId(int key);

// What opens the menu for the current seat (its pad's Start, which nothing rebinds: Key_EventSeat), named as this
// screen names it on that pad: "Start", "Menu", "Options", "+"; the keyboard's player: "Esc".
[[nodiscard]] const char* menuButtonName();

void registerCommands();

} // namespace qvr::bindsetup
