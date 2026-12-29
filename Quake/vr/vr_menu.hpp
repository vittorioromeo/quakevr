#if defined(QVR_SERVER_TU) || defined(QVR_SHARED_TU)
    #error "Client-only header"
#endif
// vr_menu.hpp -- the Options and Advanced Settings pages; the engine's menu calls
// VR_Menu_Open/Draw/Key (vr_api.h).

#pragma once

#include "cvar_type.h"
#include "vr_menu_paths.hpp"
#include "q_defs.h"
#include "cvar.h"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/String/String.hpp"
#include "Zancle/String/StringView.hpp"
#include "Zancle/Vocabulary/FunctionRef.hpp"

namespace qvr::menu
{

// The VR menus that can be open at once, each with its own page, Back stack, selection and what is under way
// (vr_menu.cpp MenuInstance; MULTI_MENU.md). The first is the menu as ever (Quake's menus and the VR pages); the others
// (New Panel, the corner's button) show VR pages only, each on a panel of its own in the headset. The menu code works
// on the current one: the menu's entry points (draw, keys, mouse) act on it, and selectInstance switches (before
// drawing or feeding another), swapping Quake's menu state (m_state) and the menus' mouse with it: the current one is
// the focused panel (the last pointed at), which the keys and the sticks drive.
inline constexpr int instanceCount = 3;
// More instances after those, the world's menu panels' (vr_worldui.cpp: a VR page on a quad in the map, used in the
// game), one a panel (worldSlot: its own page, cursor, scroll and grab): never a headset panel, never open
// (instanceOpen, openInstances and the panels' loops leave them out). The arrays indexed by the current instance hold
// instanceSlots. The Spillway uses all 32 (one per station); a map
// with more panels has the rest left out, said (vr_worldui.cpp readMap; vrtutorial_gen.py check_worldui_panels).
inline constexpr int         worldInstance  = instanceCount; // the first of them
inline constexpr int         worldInstances = 32;
inline constexpr int         instanceSlots  = instanceCount + worldInstances;
[[nodiscard]] constexpr bool isWorldInstance(int instance)
{
    return instance >= worldInstance && instance < instanceSlots;
}
[[nodiscard]] constexpr int worldSlot(int panel)
{
    return worldInstance + (panel < 0 ? 0 : panel % worldInstances);
}
// The world instance, current for a moment with the menu's keys (key_dest) and the left mouse button as `held` says
// (a slider's drag), the game's put back after: shows `page` (a fresh view of it when it showed another; a link left
// it for another page: back on `page`). Draws it into the canvas being drawn (as drawInstance), moves its mouse to
// (x, y) (menu coordinates: VR_Menu_Mousemove), and presses (click) or lets go of the left button there.
// worldDraw's `transform`: the menu canvas's as drawn (scale x, y, offset x, y: menu coordinates to the canvas's -1..1).
// `held`: the click is held on it (a slider's drag: the drawing lets a grab go when the button is up).
// `panel`: the panel's number (its own instance: worldSlot).
void worldDraw(int panel, int page, float (&transform)[4], bool held = false);
// What worldDraw's page drew (its rows: label to value, menu coordinates x0 y0 x1 y1), of the rows between `top` and
// `bottom` (top >= bottom: all of them). False: no rows.
[[nodiscard]] bool worldContent(float top, float bottom, float (&box)[4]);
// Whether a world panel shows `page` in this mode: a row of this mode's on it (tutfix3: vrtutorial's Swimming Style has
// none on a flat screen, so its panel is not there at all, rather than greyed rows).
[[nodiscard]] bool worldPageShown(int page);
// (Tests) How many such rows it has.
[[nodiscard]] int worldPageRows(int page);
// (Tests) Each value `page`'s rows can show, one setting and value a pair: a cycle's choices, a slider's ends, an
// Ironwail row's steps (taken by stepping it, put back). The panel's layout must hold through them all (tutfix3).
void worldPageValues(int page, za::Vector<cvar_t*>& settings, za::Vector<za::String>& values);
void worldMouse(int panel, int page, float x, float y, bool held);
void worldClick(int panel, int page, bool down);
// tutbinds: a world panel's key row (the tutorial's keys panels, a flat key's row) clicked waits for a key in the game:
// the panel waiting (-1: none). Its key (Key_Event's, none of them the game's while it waits: VR_WorldUiCapture):
// Escape or the console's key cancel, another keyboard or mouse key becomes the row's one key (taken off every other
// action), a gamepad's button is ignored (still waiting). worldCaptureCancel: it stops waiting (the menu opened...).
[[nodiscard]] int worldCapture();
void              worldCaptureKey(int key);
void              worldCaptureCancel();
// The part of its page panel `panel` shows (menu coordinates x0 y0 x1 y1): a drop-down opened on it stays inside.
void worldView(int panel, const float (&box)[4]);
// Panel `panel`'s own menu height (its map's `menuheight`: a tall panel's page laid out with more rows; 0: the menu's),
// in effect while it is drawn or handled (menuui::setWorldHeight).
void worldHeight(int panel, int menuPixels);
// Where its page's name was drawn last (menu coordinates): x, y, its letters' size, and the rows' top under it; false: none.
[[nodiscard]] bool worldNameBox(int panel, float (&box)[4]);
// Scrolls its page's list by `rows` (the menu's own scroll: a page taller than the menu); 0: whether it can.
bool worldScroll(int panel, int page, int rows);
// Its selection: the selected row (or, a drop-down open, 1000 + its highlighted choice), -1 none: a pointer's tick
// when it changes.
[[nodiscard]] int worldSelection(int panel);
// A summary of how its page looks apart from its settings' values (the selection, scroll, a drop-down, a grab, the
// smooth scroll's lag): a panel is drawn again when it changes (vr_worldui.cpp).
[[nodiscard]] unsigned worldLook(int panel);
// The page whose title is `title` (any case; the {menu:...} specs' first part), -1 when none.
[[nodiscard]] int pageByTitle(za::StringView title);
// How many of the menu's "Advanced" footer rows (its header, Reset This Page, Menu Detail) page `page` shows in menu
// instance `instance` (a world panel's: none, wuicrisp; vr_worldui_test). -1: no such page.
[[nodiscard]] int footerRowsShown(int instance, int page);
// The title of page `page` ("" when none).
[[nodiscard]] const char* pageTitle(int page);
// The world instance's selected row on its page: its label ("" none) and its setting (nullptr: none), for tests.
[[nodiscard]] const char* worldRow(int panel, cvar_t*& setting);
// Where the row labelled `label` (case ignored) of world panel `panel`'s `page` is laid out now: its top and bottom
// (menu y), false when the page has no such row in view (vr_worldui_point's row form, for tests: swimpanel).
[[nodiscard]] bool worldRowSpan(int panel, int page, const char* label, float& y0, float& y1);
// Whether that row is a slider (a held click drags it), for tests.
[[nodiscard]] bool worldRowSlider(int panel);
[[nodiscard]] int  currentInstance();
void               selectInstance(int instance);
[[nodiscard]] bool instanceOpen(int instance); // (the first: while the menu is open)
[[nodiscard]] int  openInstances();            // the panels open (0: the menu closed)
// Quake's menu shown on the first panel (m_state's value there; m_none: the menu closed).
[[nodiscard]] int mainState();
// Another panel opened (New Panel), on the page the current one shows (Options when that is not a VR page or a
// page for one panel at a time); false with a console line when it cannot (the most open, not in the headset).
bool openInstance();
// A panel other than the first closed (its Close Panel button, Back from its first page); the first focused if it was.
void closeInstance(int instance);
// Once a frame and before drawing: the panels put right after the menu closed, or a panel other than the first left the
// VR pages for one of Quake's menus (that opens on the first panel).
void tidyInstances();
// Draws panel `instance`'s menu into the canvas being drawn (vr_panel.cpp, its own canvas), the current one kept.
void drawInstance(int instance);
// vr_menu_panels [open | close <n> | focus <n>]: the panels open (MENUPANELS lines), or one opened, closed or focused.
void panels_f();

// The path to a VR menu page from Quake's main menu, the fewest links from Options or Advanced Settings
// by the labels the player reads on the way ("Options > Options > ...", "Advanced Settings > Movement > Locomotion"; the
// main menu's Advanced Settings row and the corner's button open those); `spec` is the page's title,
// or "<title> > <row label>" for a row on it. False when no page has that title, no link reaches it, or it has no row of
// that label (the menus changed: the calibration room's boards, vr_setup.hpp).
bool pathTo(za::StringView spec, za::String& out);
// `text` with each {menu:<spec>} replaced by pathTo's path, broken into lines of about `width` characters at its " > "s
// (the maps' text boards: vr_worldtext.cpp). A spec not found is shown as "[menu? <spec>]", warned about in the console
// (MENU PATH MISSING) and counted in `missing`.

// vr_menu_path_check [file or text]: every {menu:...} in the loaded map's entities, a file or the text given; "menu
// paths: N found, M missing".
void pathCheck_f();
// Every setting's row on the pages under Options and Advanced Settings, whatever Menu Detail shows
// (Search's index, built afresh): its cvar, the pages above it ("Advanced Settings > Combat") and its label, nearest
// the roots first (a setting on two pages: twice). vr_propose_defaults (vr_propose_defaults.cpp).
void forEachSettingPath(za::FunctionRef<void(const struct cvar_s& var, const char* page, const char* label)> f);
// The pages forEachSettingPath walks built ahead, for about `seconds` (the pages built so far stay built): true once
// every one is (Save Default armed: its second press then walks built pages, savelag).
bool warmSettingPaths(double seconds);
// Each frame: Search's index read ahead while a menu is open.
void searchFrame();
// VR_NewMap's prewarm: the favorites' file read, every page's rows made once for Search's index (once a session), so
// that the menu's first opening does neither in play (its frames went over by a page's rows: up to 8 ms, perfopt_a).
void prepareSearch();
// Every slider's and cycle's row on those pages (Search's index, built afresh): its cvar and the values it can set,
// lo..hi (a slider's extent and negative step included; a cycle's choices). A setting on two pages: twice. The server
// rules' check of a remote server's values (vr_serverrules.cpp).
void forEachSettingRange(za::FunctionRef<void(const struct cvar_s& var, float lo, float hi)> f);
// vr_menu_dump [level] [full]: the pages' texts as MD| console lines (the copy review); full: each row's every field
// too (cvar, range, step, format, extent, level; the settings schema's before/after check).
void dump_f();
// vr_menu_row <cvar>...: each row of each cvar, a short line a row: "vr_menu_row: <cvar> on "<page>" \"<label>\" unav
// <0|1>" (or "... on no page"): the tests' check that a row is where it should be and greyed when it should be.
void row_f();
// vr_menu_dump_paths: Search's index (every page and row under the menu roots, whatever Menu Detail shows) as MP|
// console lines: "MP|<cvar, @page, or empty>|<level>|<page title>|<row label>|<path>". Misc/quakevr/menu_paths.py turns
// them into Misc/quakevr/menu_paths.txt, which the board maps' scripts read ({menu:...} from a cvar's name).
void dumpPaths_f();
// vr_menu_dump_settings <cvar>...: each setting's metadata for Setup's settings page as MS| console lines
// ("MS|<cvar>|<key>|<JSON value>": exists, archive, default, kind, label, path, help, range, choices; kind "none": no
// menu row shows it). Misc/installer/settings_page.py turns them into quakevr/settings_page.json and checks them.
void dumpSettings_f();
#ifndef QVR_RELEASE
void tunablesTree_f(); // vr_tunables_tree [list]: Debug > Tunables' submenus checked (each constant on one, reached)
#endif
// vr_menu_press <page title> > <row label>: that button pressed (its command run, its function called), whatever Menu
// Detail shows; the tests' (Misc/quakevr/ragdoll/ragtest_test.sh: each Ragdoll Behaviours button).
void press_f();
// The Body Calibration page's number (menu::reopen).
[[nodiscard]] int bodyCalibrationPage();
[[nodiscard]] int appearancePage(); // Player Appearance's number (menu_vr <page>: vr_seat_opts_test)
[[nodiscard]] int coloursPage();    // Colours' (the Player Effects Hue)
[[nodiscard]] int hudPage();        // splitmenu2: Options > HUD, Haptics and Sound's (its hue row too)
[[nodiscard]] int settingsPage();   // ... Options' own (the corner's Options button opens it)
[[nodiscard]] int doomPage();       // ... Doom on the Wrist Gadget's (a link of the HUD page)
// splitmenu2 (vr_seat_menupad_test): the current page's row of `var` (or labelled `label`) as shown: its index and its
// middle (menu y; in the menus' window: SCR_MenuWindowBegin); false: not shown. The selected row; a slider's track at
// `frac` of the way (menu x).
[[nodiscard]] bool  rowPlace(const struct cvar_s* var, const char* label, int& row, float& cy);
[[nodiscard]] int   cursorRow();
[[nodiscard]] float sliderX(float frac);
// The colour pop-up shown in this menu (vr_menu_colourpop.inc): the setting of the row it opened from; null: none.
[[nodiscard]] const struct cvar_s* colourPopOpener();
[[nodiscard]] int                  retroOverridePage(); // Graphics > Retro Textures > Override (vr_retro.cpp's picks)

// menu_vr [page [row]]: Options, or one of its pages (1: Advanced Settings); menu_vr list: the
// pages; menu_vr pos: the menu shown, and on a VR page its selected row and scroll (tests).
void command_f();

// vr_handcal_match: Hand/Gun Calibration > Match Controller Preview.
void handCalMatch_f();

// The page shown (while m_state is m_vr), and the menu reopened at one (its selection,
// scroll and way back as they were left).
[[nodiscard]] int currentPage();
// The toolgun panel's cheats (vr_menu_toolgun.inc; vr_toolgun_panel.cpp's More): Debug > Cheats and Recording's rows
// worth having at hand, by their labels: how many, each one's short name, whether it is on (a switch's, god mode's...),
// and one used (its command, its action, or its switch flipped), as the row's click would.
[[nodiscard]] int         toolgunCheatCount();
[[nodiscard]] const char* toolgunCheatName(int i);
[[nodiscard]] bool        toolgunCheatOn(int i);
void                      toolgunCheatUse(int i);
void                      reopen(int page);

// "Advanced Settings" (the corner's button, the main menu's row): the Advanced Settings from any menu, their selection
// and scroll as they were left; Back from them goes to the main menu.
void jumpToAdvanced();

// "Checklist" (the corner's button): the Checklist page (vr_checklist.hpp) from any menu, the list read again; Back
// from it goes up the tree (Debug).
void jumpToChecklist();

// "Options" (the corner's button): the Options page from any menu (a tick on it already).
void jumpToSettings();

// "Relighting" (the corner's button): Graphics > Relighting from any menu (Menu Detail raised to Advanced if lower);
// Back from it goes up the tree: Graphics, Advanced Settings.
void jumpToRelighting();

// The ragdoll tool's page (Debug > Ragdoll Tool; Tab in the tool: vr_ragtool.cpp), the menu opened on it if closed.
void jumpToRagtool();

// The presets' callbacks (Locomotion's Comfort, Body and Display's Handedness) and Options' own rows (Turning Mode,
// Move Towards, the hands), once the cvars are registered.
void init();

// The leftmost x (menu pixels) the menu shown draws text at: a VR page's longest label (right-aligned to the values'
// column, reaching left of Quake's 320 columns) or its help; Ironwail's lists laid out from the canvas's width; else 0.
// The corner's buttons stand left of it (vr_menuui.cpp).
[[nodiscard]] float contentLeft();

// The rightmost x (menu pixels) the menu shown draws at from menu y `y` down (-1e9: nothing there): a VR page's rows
// and their scrollbar, its help box at its widest, Search's, the Map Library's and the console's keyboards; Quake's and
// Ironwail's menus as menu.c's M_ContentRightBelow says (the main menu's rows as drawn, the others M_ContentExtent's).
// The corner's version label and update notice keep right of it (vr_menubrand.cpp).
[[nodiscard]] float contentRightBelow(float y);
// And the leftmost (1e9: nothing there): a flat screen's Recording button keeps left of it (vr_menuui.cpp).
[[nodiscard]] float contentLeftBelow(float y);
// As contentLeftBelow, only what the page itself draws (its rows, help, lists), not the content column's empty frame
// round it: the spectator camera's preview may stand in the column's empty bottom left (specthird).
[[nodiscard]] float pageLeftBelow(float y);

// The breadcrumb trail (menulayout3, his item 18): where the menu shown is in the menus' tree, from the main menu; a
// crumb a VR page (`page`, its title) or another menu (`state`: the main menu, Single Player, Multiplayer...). The
// count (0: none for this menu: a dialog, the credits); openCrumb goes there (a VR page as from its place in the tree,
// Back going up it; another menu as its own Back would open it).
struct Crumb
{
    const char* label;
    int         page;  // a VR page's number, or -1
    int         state; // else the menu's m_state
};
[[nodiscard]] int breadcrumbs(Crumb* out, int max);
void              openCrumb(const Crumb& c);

// "Recording" (the corner's button, bottom left): Graphics > Recording (the desktop window's view, the spectator camera,
// OBS) from any menu, at any Menu Detail (Options links to it at Standard too); Back returns where it was pressed.
void jumpToRecording();

// Menu Detail at Developer (vr_menu_level 2): the tuning and testing pages, the corner's Checklist button.
[[nodiscard]] bool developerLevel();

// Search (the corner's button): the Search page, from any menu (vr_menu_search.inc).
void openSearch();
void openFavorites();
int  favoriteCount();
void openDeskAudio();
void editedSetting(const char* name);
void search_f();           // vr_menu_search <text>
void randomAppearance_f(); // vr_appearance_random: a random skin tone, gloves and nails (Player Appearance > Randomize)
// Splitscreen (splitopts): the player's own pages' settings (Player Appearance, Ranger Head, Colours, Visor) flagged
// CVAR_SEATPREF, each splitscreen player's own (vr_seatlook.cpp). Not the voice, the ghost hands or the menu's aids.
void markSeatPrefPages();
void sliderStep_f(); // vr_menu_slider_step <cvar> <steps> [fine]: steps a slider as the menu's keys do (tests)

// Console (the corner's button): Quake's console in the menus, typed into with the floating keyboard, from any menu
// (vr_menu_console.inc).
void openConsole();

// The VR pages' text fields the floating keyboard types into (vr_vkeyboard.cpp): the current page's (None: not a VR
// page, or a page without one), a field's text, and its text set (the keyboard's history row: the results again).
// Console: the console's own line (key_lines[edit_line], shared with the drop-down console).
enum class TextField
{
    None,
    Search,
    Console,
    Maps,
    Filter,          // a settings page's filter panel's box (vr_menu_filter.inc), the page's own text
    MultiplayerName, // Hostname or Your Name on Player Appearance
};
[[nodiscard]] TextField  textField();
[[nodiscard]] za::String fieldText(TextField field);
void                     setFieldText(TextField field, const char* text);
// The field's caret and its selection's other end (-1: none), as positions in fieldText's text (textedit).
void fieldCaret(TextField field, int& caret, int& anchor);
// A letter typed on the floating keyboard where no field takes it: the Search page, the letter typed into its box.
void typeIntoSearch(char ch);
// The flat gamepad's floating keyboard wanted for the filter panel's box (X, or the box clicked, shows it).
[[nodiscard]] bool filterKeyboardWanted();

// The Next Run panel stands in seat 1's map now (vrstart; a headset or a flat screen).
[[nodiscard]] bool nextRunPanelShown();

// The start's question, VR or flat screen (failure: VR Didn't Start), opened, shown, and closed for the game
// (vr_startmode.cpp).
void               openStartPage(bool failure);
[[nodiscard]] bool startPageShown(bool failure);
void               closeStartPage();
// Either shown: drawn alone, centred (no corner buttons, breadcrumb trail, filter panel, footer, help box, status).
[[nodiscard]] bool barePage();
// The label of the row selected on it ("": none; its explanation lines follow it).
[[nodiscard]] const char* startPageRowLabel();

// Map Library (the corner's Maps button, and Single Player > Map Library): the map browser page (vr_menu_maps.inc).
void openMaps();
void mapsPage_f(); // maps_page [text]: the Map Library page, with the text typed in
void mapsPageStats_f();
void runSetup_f();           // vr_runsetup [hub|newgame]: the Run Setup screen (vr_menu_runsetup.inc)
void runSetupScreenTest_f(); // vr_runsetup_screen_test: the Run Setup screen's ways in (Debug > Tests)
void iconsGameDirChanged();  // VR_OnGameDirChanged: the icon pickers' thumbnails toned again (vr_menu_icons.inc)
void prepareIcons();         // VR_NewMap's prewarm: the icon pickers' emblems painted (once a session)
void runLaunchTest_f(); // vr_runlaunch_test: every way a run starts, the map spawned with its choices (Debug > Tests)
void runLaunchTestFrame(); // ... its steps, a frame at a time (VR_HostFrameEnd)
void continueRowsTest_f(); // vr_continue_rows_test: Continue on Select Campaign's and the Map Library's rows
void flashTest_f();        // vr_menu_flash_test: a Search result's row flashed and centred
void presetCycleTest_f(); // vr_menu_preset_cycle_test: the preset rows (Comfort, Handedness, Gore) step both ways, never stuck on Custom
void filterTest_f(); // vr_menu_filter_test: the settings pages' filter panel (vr_menu_filter.inc)
void listFilterTest_f(); // vr_menu_listfilter_test: the list menus' filter panels, Select Campaign's (vr_menu_listfilter.inc)
void listFilter_f();    // menu_listfilter <autosaves|levels> [text]: a list menu's filter text (tests)
void colourTest_f();    // vr_menu_colour_test: the colour picker rows (vr_menu_colour.inc)
void colourPopTest_f(); // vr_menu_colourpop_test: the colour pop-up (vr_menu_colourpop.inc)
void menuNoteTest_f();  // vr_menu_note_test: a row's note icon at developer level, and the menu note it records
void ironwailTest_f();  // vr_menu_ironwail_test: Ironwail's options as our rows (changed mark, Reset This Page, Search)
void filter_f();        // vr_menu_filter [text]: the page shown filtered (none: cleared), FILTER| line
void searchFilterTest_f(); // vr_menu_search_filter_test: Search's filter row (Both, Cvars, Tunables)
void quickMenuTest_f();    // vr_menu_quick_test: the main menu's rows, the corner's names, the scrollbar (menuquick)
void stopTest_f();         // vr_menu_stop_test: a menu opened while walking stops the player
void mapsPagePick_f(); // maps_page_pick <row> [source]: a row of the Map Library picked (test aid) // maps_page_stats:
                       // what the page's list costs, and its layout (Debug > Tools)

// The sticks' selection back on the page shown from the corner's buttons: onto its first setting
// (dir 1, going down) or its last (dir -1, going up).
void selectEnd(int dir);

// Scrolls the page shown by `rows` (the selection kept in view, moved only if it would leave it);
// false, doing nothing, when the page fits (or a slider or the scrollbar is held). 0: only asks.
bool scroll(int rows);
// Whether Escape belongs to the VR page itself now: a drop-down list open, a slider or the scrollbar held (it closes or
// lets go of that, not the menu: the flat screen's Escape as Back to game, vr_menuui.cpp VR_MenuKey, leaves it alone).
[[nodiscard]] bool escapeLocal();

// The setting selected on the page shown (null when no VR page is shown, or the selected
// row is not a setting): effects preview themselves while their settings are chosen.
[[nodiscard]] const struct cvar_s* selectedSetting();
// Weapon Offsets > Holstered: while one of its settings is chosen (Preview in Holster on), the hand whose weapon the page
// edits and the kind of holster (weapons::HolsterKind: 0 hips, 1 chest, 2 back) it is to be drawn in; false otherwise.
[[nodiscard]] bool holsterPreview(int& hand, int& kind);
// Weapon Offsets > Flashlight: while it is shown (Show the Torch's Place on), the hand whose weapon the page edits (still
// holding it): the flashlight draws the torch's place on it (vr_flashlight.cpp drawMountPreview); false otherwise.
[[nodiscard]] bool flashlightMountPreview(int& hand);
// Weapon Offsets > Attachments: the attachment kind drawn on the edited weapon in `hand` while the page is open
// (whether or not it has one: its mount is being placed); 0 (none) otherwise.
[[nodiscard]] int attachPreview(int hand);

// The body's mirror image (vr_bodyclone.cpp): a VR page that tweaks something worn on the body is shown (Flashlight -
// On a Gun or Head, Weapon Offsets - Holstered), or a row of such a setting has been chosen on the page shown (the
// holsters', the pouches', the flashlight's place on the body and its head zones, the wrist gadget's mount, the virtual
// stock's, the pauldrons'): kept while that page stays. vr_menu_body_clone 2: any VR page.
[[nodiscard]] bool bodyClonePage();
// The VR menu open on Debug > Tools > Armour Studio (vr_armourstudio.cpp: the player's kind worn while it is shown).
[[nodiscard]] bool armourStudioPage();
// The menu open on Voice Chat (vr_voicechat.cpp: Test Microphone runs only while it is shown).
[[nodiscard]] bool voiceChatPage();
// That page from anywhere (vr_armourstudio_clone_test in the headset).
void jumpToArmourStudio();

} // namespace qvr::menu
