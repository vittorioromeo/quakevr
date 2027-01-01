// vr_menu.cpp -- the VR menu pages: Options (the merged Options, his words 2026-11-30: VR Settings and Ironwail's
// Options in one; docs/vr-port/MENUS.md) and Advanced Settings, drawn like Ironwail's options pages: scrolling lists of
// labelled settings, changed with left/right (the sticks in VR), with actions on enter (A). "Advanced Settings" (the
// main menu's Advanced Settings, the corner's) lists further pages: the old Quake VR settings pages (vr_menu_pages.inc)
// and the new body, throwing and force grab tweaks, grouped by topic, the long ones split into pages of a screenful or
// so. In a headset the pages are taller (vr_menu_height, vr_menuui.cpp): more rows at once. Escape (B) goes back a
// page. With the mouse (and the VR laser pointer, vr_menuui.cpp): the row under it is selected, a click picks it, and a
// slider is set where it is clicked and dragged. Sliders of placements, angles, scales and distances (extend()) go on
// past their bar's ends with left and right (the bar showing its end, the value the real one); values set further off
// in the console stay. Each page is shown again where it was left (its selected row, found by its label when the page
// is built anew, on the same line of the view), across restarts too (vr_menu_positions). The page groups are in
// vr_menu_pages_debug.cpp, vr_menu_pages_gameplay.cpp and vr_menu_pages_settings.cpp; what they share with this file is
// in vr_menu_internal.hpp.

#include "vr_map_resources.hpp"
#include "vr_menu_server.hpp"
#include "vr_cheats.hpp"
#include "vr_local_motion.hpp"
#include "vr_svstatus.hpp"
#include <stddef.h>
#include <stdlib.h>
#include "q_types.h"
#include "cvar_type.h"
#include "keys_seat.h"
#include "Zancle/Base/Strchr.hpp"
#include "Zancle/Base/Strcspn.hpp"
#include "Zancle/Base/Strspn.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Exp.hpp"
#include "Zancle/Math/Floor.hpp" // (vr_menu_voicechat.inc)
#include "Zancle/Math/Fmod.hpp"  // (vr_menu_help.inc)
#include "Zancle/Math/Fmod.hpp"
#include "vr_hand.hpp"
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/common.hpp> // (vr_menu_colour.inc)
#include <glm/mat3x3.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>
#include "q_stdinc.h"        /* (the C library its included pieces call) */
#include "gl_texmgr.h"       // (its .inc files)
#include "edict.h"           // (its .inc files)
#include "q_items.h"         // (its .inc files)
#include "q_limits.h"        // (its .inc files)
#include "q_sound.h"         // (its .inc files)
#include "vid.h"             // (its .inc files)
#include "vr_ad.hpp"         // (its .inc files)
#include "vr_alloccount.h"   // (its .inc files)
#include "vr_gfx.hpp"        // (its .inc files)
#include "vr_gfxpresets.hpp" // (its .inc files)
#include "vr_mapindex.hpp"   // (its .inc files)
#include "vr_mapinstall.hpp" // (its .inc files)
#include "vr_meleeroom.hpp"
#include "vr_menupaint.hpp" // (its .inc files)
#include "vr_startmode.hpp"
#include "vr_color.hpp"                 // (vr_menu_colour.inc)
#include "vr_hue.hpp"                   // (vr_menu_colour.inc's test)
#include "cvars/vr_cvars_humstudio.hpp" // (vr_menu_colour.inc)
#include "vr_panel.hpp"                 // (its .inc files)
#include "vr_quoth.hpp"                 // (its .inc files)
#include "vr_ragtool.hpp"               // (its .inc files)
#include "vr_slipseer.hpp"              // (its .inc files)
#include "vr_textedit.h"                // (its .inc files)
#include "vr_vkeyboard.hpp"             // (vr_menu_filter.inc: B hides the box's keyboard)
#include "sys.h"
#include "strl_fn.h"
#include "common.h"
#include "cvar.h"
#include "cmd.h"
#include "console.h"
#include "screen.h"
#include "draw.h"
#include "client.h"
#include "keys.h"
#include "input.h"
#include "menu.h"
#include "glquake.h"
#include "host.h"
#include "Zancle/Algorithm/AnyOf.hpp"
#include "Zancle/Algorithm/Sort.hpp"
#include "Zancle/Algorithm/StableSort.hpp"
#include "Zancle/Base/Macros.hpp"
#include "Zancle/Base/ReverseIterator.hpp"
#include "Zancle/Base/Swap.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Ceil.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/Floor.hpp"
#include "Zancle/Math/Fmax.hpp"
#include "Zancle/Math/Fmin.hpp"
#include "Zancle/String/StringView.hpp"
#include "Zancle/String/ToString.hpp"
#include "vr_engine_console.hpp"
#include "vr_engine_draw.hpp"
#include "vr_backend.hpp"
#include "vr_bodycal.hpp"
#include "vr_checklist.hpp"
#include "vr_doom.hpp"
#include "vr_gadget.hpp"
#include "vr_hands.hpp"
#include "vr_holstersetup.hpp"
#include "vr_hubmark.hpp"
#include "vr_main.hpp"
#include "vr_mem.hpp"
#include "vr_menu.hpp"
#include "vr_mgroups.hpp"
#include "vr_motion.hpp"
#include "vr_motion_review.hpp"
#include "vr_motion_take.hpp"
#include "vr_props.hpp"
#include "vr_protocol.hpp"
#include "vr_ragdoll.hpp"
#include "vr_relight.hpp"
#include "vr_serverrules.hpp"
#include "vr_coop_settings.hpp"
#include "vr_setup.hpp"
#include "vr_sightalign.hpp"
#include "vr_tunables_api.hpp"
#include "vr_view.hpp"
#include "vr_weapons.hpp"
#include "vr_alloccount.hpp"
#include "vr_menuui.hpp"
#include "vr_api_render.h"
#include "vr_msgtokens.hpp"
#include "vr_ctrlicons.hpp"
#include "vr_textedit.hpp"  // (textedit: the text fields' one editor)
#include "vr_bindpanel.hpp" // (menu_vr backlooptest: Setup Bindings)
#include "vr_bindsetup.hpp"
#include "vr_testkit.hpp"
#include "vr_body.hpp"   // (menu_vr pouchtest: the ammo pouch's reach point)
#include "vr_attach.hpp" // (menu_vr attachtest: the mount the system reads)
#include "vr_random.hpp"
#include "vr_run_choices.hpp"
#include "vr_worldui.hpp" // (vrstart's Next Run panel: worldui::showsPage)
#include "vr_files.hpp"
#include "vr_menu_internal.hpp"
#include "vr_hash.hpp"
#include "vr_seat_observations.hpp"
#include "vr_toolgun_catalog.hpp"
#include "Zancle/Container/AnkerlUnorderedDense.hpp"
#include "vr_dlss.hpp"   // (graphicsRowsTest)
#include "vr_dlssfg.hpp" // (graphicsRowsTest)
#include "vr_reflex.hpp" // (graphicsRowsTest)
#include "glm/ext/matrix_float3x3.hpp"
#include "glm/ext/vector_float2.hpp"
#include "vr_armourdata.hpp"
#include "vr_flataimsens.hpp"
#include "vr_flatplay.hpp"
#include "vr_flatsight.hpp"
#include "vr_gorepresets.hpp"
#include "vr_gameplaypresets.hpp"
#include "vr_presets.hpp"
#include "vr_scenario.hpp"
#include "vr_seat_ctx.hpp"
#include "vr_config.hpp"
#include "vr_cvars.hpp"
#include "vr_monstervalues.hpp"
#include "tunables/vr_tunables_flashlight.hpp"
#include "cvars/vr_cvars_lighter.hpp"
#include "tunables/vr_tunables_misc_m.hpp"
#include "tunables/vr_tunables_flat.hpp"
#include "vr_weaponvalues.hpp"
#include "vr_voicechat.hpp"
#include "vr_voicenotes.hpp"
#include "vr_deskaudio.hpp"
#include "Zancle/Algorithm/Count.hpp"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Chrono/Clock.hpp"
#include "Zancle/Container/SmallVector.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/String/String.hpp"
#include "Zancle/Math/Acos.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sqrt.hpp"
#include "vr_geom_closest.hpp" // (the .inc files use the closest-point helpers)
#include "Zancle/Container/InPlaceVector.hpp"
#include "Zancle/Math/Round.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strlen.hpp"
#include "Zancle/Base/Strncmp.hpp"
#include "Zancle/Base/Strstr.hpp"
#include "vr_toolgun_icons.hpp"
#include "vr_poselineup.hpp"
#include "vr_api_host.h"
#include "vr_api_runtime.h"
#include "vr_api_fs.h"
#include "vr_api_client.h"
#include "vr_api_content.h"

extern "C" cvar_t      scr_fov;                             // gl_screen.c (Aim Sensitivity's help)
extern "C" int         Key_StringToKeynum(const char* str); // keys.c: a key's number from its bind name
extern "C" const char* Key_KeynumToString(int keynum);      // keys.c: and its name
extern "C" void        M_VRKeyCapture(qboolean on);         // menu.c: a key row waits for a key
extern "C" qboolean M_BindCommandKey(const char* command, int key, int devicemask); // menu.c: the Keys menu's bind (tutbinds)
extern "C" int  key_bindgeneration;                                                 // keys.c: Key_SetBinding's count
extern "C" void VR_DrawMarkedIcon2D(float x, float y, char code, float alpha); // and a mouse button's icon

namespace
{
// vr_menu_colourpop.inc: the colour pop-up opened on a colour's row (Search's result picked: colorrow).
void openColourPop(const Item& opener, const za::Vector<Item>* list, int page);
} // namespace

namespace menu_detail
{

void calibrateHeight()
{
    const TrackingState& t = tracking();
    if (vrActive() && t.head.valid)
    {
        Cvar_SetValueQuick(&vr_height_calibration, t.head.position.y);
        Con_Printf("VR: height calibrated to %.2f m\n", t.head.position.y);
    }
}

void restartVr()
{
    Cbuf_AddText("vr_restart\n");
}

[[nodiscard]] Item header(const char* label)
{
    return {Item::Header, label};
}

[[nodiscard]] Item slider(const char* label, cvar_t* cvar, float min, float max, float step, const char* format)
{
    Item i{Item::Slider, label, cvar};
    i.min    = min;
    i.max    = max;
    i.step   = step;
    i.format = format;
    return i;
}

[[nodiscard]] Item slider(const char* label, cvar_t& cvar, float min, float max, float step, const char* format)
{
    return slider(label, &cvar, min, max, step, format);
}

// By name, for settings of Ironwail's too: left out when there is no such cvar.
[[nodiscard]] Item slider(const char* label, const char* cvar, float min, float max, float step, const char* format)
{
    return slider(label, settingByName(cvar), min, max, step, format); // (or a tuning constant: Ragdoll Tool)
}

// A monster class's own setting (Ragdoll Settings > Mass): its leftmost step -1, the global one ("Global");
// then from `from` to `max`.
[[nodiscard]] Item classSlider(const char* label, cvar_t& cvar, float from, float max, float step, const char* format)
{
    Item i          = slider(label, cvar, from - step, max, step, format);
    i.negativeLabel = "Global";
    i.negativeStart = from;
    return i;
}

// The enemies the training dummy can stand as (vr_dummy_type; QC vr_dummy_types.qc numbers them): a mission pack's only
// when it is installed (else the QC makes it a grunt).
[[nodiscard]] za::Vector<Choice> dummyEnemies()
{
    za::Vector<Choice> out{{0.f, "Grunt"},
                           {1.f, "Enforcer"},
                           {2.f, "Knight"},
                           {3.f, "Death Knight"},
                           {4.f, "Ogre"},
                           {5.f, "Fiend"},
                           {6.f, "Shambler"},
                           {7.f, "Zombie"},
                           {8.f, "Vore"},
                           {9.f, "Scrag"},
                           {10.f, "Rottweiler"},
                           {11.f, "Spawn"},
                           {12.f, "Rotfish"}};
    if (vr_hipnotic_status.value == 1.f) // (installed and valid)
    {
        out.pushBack({13.f, "Gremlin"});
        out.pushBack({14.f, "Centroid"});
    }
    if (vr_rogue_status.value == 1.f)
    {
        out.pushBack({15.f, "Mummy"});
        out.pushBack({16.f, "Wrath"});
        out.pushBack({17.f, "Overlord"});
        out.pushBack({18.f, "Electric Eel"});
    }
    if (VR_CampaignDataAvailable("mg3")) // (Dawn of the Machine's own: its data read in place, in any campaign)
    {
        out.pushBack({19.f, "Rocket Ogre"});
        out.pushBack({20.f, "Demo Dog"});
        out.pushBack({21.f, "Ranged Knight"});
        out.pushBack({30.f, "Orb"});
        out.pushBack({32.f, "Lava Man (Dawn of the Machine)"});
        out.pushBack({33.f, "Super Shambler"});
        out.pushBack({50.f, "Shub-Niggurath"});
        out.pushBack({51.f, "Shub's Eye"});
        out.pushBack({40.f, "Chthon (Dawn of the Machine)"});
    }
    out.pushBack({31.f, "Slime"}); // (Dawn of the Machine's splitting spawn: Quake's model)
    return out;
}

// The training dummy's full health (vr_dummy_health), its leftmost step -1: its enemy's own ("Its Own": a grunt's 30).
[[nodiscard]] Item dummyHealthSlider()
{
    Item i          = row(opt::vr_dummy_health);
    i.negativeLabel = "Its Own";
    i.negativeStart = 5.f;
    return i;
}

// Dynamic resolution's ceiling (vr_dynres_max), its leftmost step below 0: Render Scale's (the default).
[[nodiscard]] Item dynresMaxSlider()
{
    Item i          = row(opt::vr_dynres_max);
    i.negativeLabel = "Render Scale";
    i.negativeStart = 0.5f;
    return i;
}

// Rocks and bricks in a multiplayer map (vr_debris_mp_max), its leftmost step -1: as many as in single player (Most in
// a Map, the default: the author's, 2026-10-06).
[[nodiscard]] Item debrisMultiplayerSlider()
{
    Item i          = row(opt::vr_debris_mp_max);
    i.negativeLabel = "Single Player's";
    i.negativeStart = 0.f;
    return i;
}

// An effect's hue (degrees), its leftmost step -1: the player's (vr_player_hue, vr_hue.hpp).
[[nodiscard]] Item hueSlider(const char* label, cvar_t& cvar)
{
    Item i          = slider(label, cvar, -5.f, 355.f, 5.f, "%.0f");
    i.negativeLabel = "Player's";
    return i;
}

// The player's colour's row (colorrow; Colours, HUD, Haptics and Sound by the markers, Player Appearance): his
// Player Effects Hue, Saturation and Lightness in the colour pop-up.
[[nodiscard]] Item playerColourRow()
{
    return row(opt::vr_player_hue)
        .named("Player Effects Colour")
        .help(
            "One colour for all your effects: the wrist gadget's screen, your weapons' screens and sights, the force "
            "grab, the teleport arc, the crosshair, the menu laser; and your colour to the other players: your marker, "
            "your name on the scoreboard and your team (your shirt and trousers are made from it). Its hue (128 green, "
            "40 amber, 200 blue, 0 red), saturation (1 as made, 0 white) and lightness (0.5 as made). Each splitscreen "
            "player has his own.");
}

[[nodiscard]] Item cycle(const char* label, cvar_t* cvar, za::Vector<Choice> choices)
{
    Item i{Item::Cycle, label, cvar};
    i.choices = ZA_MOVE(choices);
    return i;
}

// A key row (Voice Chat's Push-to-Talk; the other flat keys are in Key Setup, menu.c): `cvar` holds a key's
// bind name; enter or a click waits for a key (the Keys menu's "press a key"), Backspace or Delete clears it.
[[nodiscard]] Item keyRow(const char* label, cvar_t& cvar)
{
    return Item{Item::Key, label, &cvar};
}

// tutbinds: a key row of a Quake bind (the tutorial's keys panels): `command`'s keyboard and mouse keys shown; a click
// waits for a key, bound as the Keys menu binds it (M_BindCommandKey).
[[nodiscard]] Item bindRow(const char* label, const char* command)
{
    Item i{Item::Key, label, nullptr};
    i.minHeight = keyRowTall; // (its keycaps' room: ctrlicons::capRects)
    i.command   = command;
    return i;
}

// One of Ironwail's options in the merged Options (menumerge; menu.c M_Options_Value, M_Options_Adjust): `id` its
// enum's name ("OPT_GAMMA"), `label` ours (null: Ironwail's), drawn as Ironwail draws its value (text, a bar or a
// switch), left/right as its row's, enter opening its screen where it has one (Key Setup, Display...). Desktop-screen
// settings mostly: tagged flatOnly() by the page.
[[nodiscard]] Item classic(const char* id, const char* label)
{
    const int n = M_Options_IdOf(id);
    Item      i{n >= 0 ? Item::Classic : Item::Info, label ? label : (n >= 0 ? M_Options_Name(n) : id)};
    i.arg = n;
    if (n < 0)
    {
        i.info = []() -> const char* { return "(missing Ironwail option)"; };
    }
    // Its own setting (ironwailrows; menu.c M_Options_Cvars): the row's cvar as on our rows (its changed mark, Reset This
    // Page, Changed Settings, Search by the cvar's name, its mode by the cvar), the others its row sets with it: rowCvars.
    // None: a screen's link or an action (Display, Key Setup, Reset Controls...), its help saying what it opens or does.
    cvar_t* vars[rowCvarsMax];
    i.cvar = n >= 0 && M_Options_Cvars(n, vars, rowCvarsMax) > 0 ? vars[0] : nullptr;
    return i;
}

// One row for a setting each mode keeps for itself (optfix, OPTIONS_AUDIT.md "Merge"): the headset's row in a headset
// session, the flat screen's otherwise, under one label (`label`; null: the headset row's), for both modes. The page is
// built again when the mode changes (items(): menuPages.vr).
[[nodiscard]] Item byMode(Item vr, Item flat, const char* label)
{
    Item it = vrActive() ? ZA_MOVE(vr) : ZA_MOVE(flat);
    if (label)
    {
        it.label = label;
    }
    it.mode = Item::BothModes;
    return it;
}

void                     stampMode(Item& item, int page); // (below rowMode: a built row's mode tag)
[[nodiscard]] Item::Mode contentMode(int page);           // (below stampMode: a submenu's mode from its rows)
void applyFilter(int page, za::Vector<Item>& list);       // (vr_menu_filter.inc: the filter panel's rows left out)
bool filterKeepCursor(const za::Vector<Item>& list, int cursor); // (vr_menu_filter.inc: a path's row kept shown)
void navSyncTop();

[[nodiscard]] Item cycle(const char* label, cvar_t& cvar, za::Vector<Choice> choices)
{
    return cycle(label, &cvar, ZA_MOVE(choices));
}

[[nodiscard]] Item cycle(const char* label, const char* cvar, za::Vector<Choice> choices)
{
    return cycle(label, settingByName(cvar), ZA_MOVE(choices));
}

[[nodiscard]] Item toggle(const char* label, cvar_t& cvar)
{
    return cycle(label, cvar, {{0.f, "Off"}, {1.f, "On"}});
}

[[nodiscard]] Item toggle(const char* label, const char* cvar)
{
    return cycle(label, cvar, {{0.f, "Off"}, {1.f, "On"}});
}

[[nodiscard]] Item action(const char* label, void (*fn)())
{
    Item i{Item::Action, label};
    i.action = fn;
    return i;
}

// A console command run as typed (the Debug pages' buttons: reports, reloads, tests). A command registered only once
// its system first runs (the wrist gadget's) says so instead of "unknown command".
void runCommand(const char* text)
{
    char      name[64];
    za::SizeT n = 0;
    while (text[n] && text[n] != ' ' && n + 1 < sizeof(name))
    {
        name[n] = text[n];
        n++;
    }
    name[n] = '\0';
    if (!Cmd_Exists(name) && !Cvar_FindVar(name))
    {
        Con_Printf("%s: not available yet (its part of the game hasn't run in this session)\n", name);
        return;
    }
    Cbuf_InsertText(va("%s\n", text)); // (next, ahead of what waits in the buffer: a test script's waits)
}

[[nodiscard]] Item command(const char* label, const char* text)
{
    Item i{Item::Action, label};
    i.command = text;
    return i;
}

[[nodiscard]] Item info(const char* (*text)())
{
    Item i{Item::Info, ""};
    i.info = text;
    return i;
}

// Whether this build has the game code's tests (game_rt.h QVR_TESTS).
[[nodiscard]] bool qcTestsBuilt()
{
    return qvr::menuserver::local().qcTestsPresent();
}

[[nodiscard]] const char* qcTestsNotice()
{
    return "Tests are not in this build's progs (QVR_NO_TESTS): the rows below do nothing.";
}

// A progress bar across the row, filled to fraction() (an empty row while it is below 0), text() right of it (the
// percentage, the time left): Graphics > Relighting's.
[[nodiscard]] Item progressBar(float (*fraction)(), const char* (*text)())
{
    Item i{Item::Info, ""};
    i.progress = fraction;
    i.info     = text;
    return i;
}

// A line of text, text(arg) (as info()).
[[nodiscard]] Item infoLine(const char* (*text)(int), int arg)
{
    Item i{Item::Info, ""};
    i.infoArg = text;
    i.arg     = arg;
    return i;
}

// A row of a list across the whole width, its text text(arg), its help help(arg): enter calls pick(arg), then opens
// `page` (if >= 0).
[[nodiscard]] Item row(const char* (*text)(int), const char* (*help)(int), void (*pick)(int), int arg, int page)
{
    Item i{Item::Action, ""};
    i.infoArg   = text;
    i.helpArg   = help;
    i.actionArg = pick;
    i.arg       = arg;
    i.page      = page;
    i.wide      = true;
    return i;
}

// Whether the cursor can rest on it.
[[nodiscard]] bool selectable(const Item& item)
{
    return item.kind != Item::Header && item.kind != Item::Info && item.partOf == 0;
}

[[nodiscard]] Item open(const char* label, int page)
{
    Item i{Item::Action, label};
    i.page = page;
    return i;
}

mem::Scratch<MenuReadouts> readouts{"menu readouts"};

mem::Cache<PageTexts> pageTexts{"menu texts", mem::Never};

// The player's grunts (vr_climb.cpp mantleGrunts, climb::grunt: the same order): the mantle's and the judo throw's
// Grunt Sound.
[[nodiscard]] za::Vector<Choice> gruntChoices()
{
    return {{0.f, "Jump grunt"}, {1.f, "Hard landing"}, {2.f, "Jump, deeper"}, {3.f, "Landing, deeper"}, {4.f, "Pain grunt"}};
}

// vr_menu_button's choices (Options > Locomotion and Controls, HUD and Menus > Menu): what opens the menu besides the menu button.
[[nodiscard]] za::Vector<Choice> menuButtonChoices()
{
    return {{0.f, "Menu Button Only"},
            {1.f, "Or Both Sticks"},
            {2.f, "Or Both Sticks, Hold Y"},
            {3.f, "Or Both Sticks, Hold B"},
            {4.f, "Or Both Sticks, Y"}};
}

const char* const menuButtonHelp =
    "What opens the menu (and closes it from any page) besides the controller's menu button, which some controllers and "
    "runtimes keep for themselves (Pico under SteamVR). Both Sticks: click both sticks together. Hold Y or B: hold it "
    "for a moment in the game (its own action happens first). Y: Y is the menu button, no longer previous weapon. "
    "Escape on the keyboard always works.";

#include "vr_menu_toolgun.inc"
#include "vr_menu_ragtool.inc" // Debug > Ragdoll Tool (vr_ragtool.cpp)

// ----------------------------------------------------------------------------
// Pages of the port's own tweaks
// ----------------------------------------------------------------------------

// The motion recorder (vr_motion.cpp, docs/vr-port/MOTIONS.md): takes of the player's motions, each
// labelled with what it should be, for tuning the melee.
[[nodiscard]] const char* motionNote()
{
    za::String& text = readouts.motionNote;
    text = vr_motion_note.string[0] ? za::String{"note: "} + vr_motion_note.string : "no note (vr_motion_note)";
    return text.cStr();
}

[[nodiscard]] const char* motionLastSaved()
{
    za::String& text = readouts.motionLastSaved;
    text             = za::String{"last: "} + motion::lastSaved();
    return text.cStr();
}

// The category's details, for the Detail choice: the menu rebuilds the page when the category changes.
int motionPageCategory = -1;

[[nodiscard]] za::Vector<Item> pageMotionRecorder()
{
    za::Vector<Choice> categories;
    const auto&        list = motion::categories();
    for (const int i : motion::categoryOrder())
    {
        categories.pushBack({static_cast<float>(i), list[i].choice.display});
    }
    za::Vector<Choice> details;
    const auto&        chosen = motion::chosenCategory().details;
    for (za::SizeT i = 0; i < chosen.size(); i++)
    {
        details.pushBack({static_cast<float>(i), chosen[i].display});
    }
    motionPageCategory = static_cast<int>(vr_motion_category.value);
    return {
        header("Record Melee and Foot Tracking"),
        action("Select Tracked Feet", [] { motion::chooseCategory("foot"); })
            .help("Movements that should count: choose the kick, sweep or stomp under Detail."),
        action("Select Tracked Feet: No Strike", [] { motion::chooseCategory("foot_no"); })
            .help("Movements that must do nothing. Choose under Detail what yours could be mistaken for (Not a Stomp, "
                  "Not a Front Kick)."),
        command("Melee Recording Room", "map vrmelee-recording")
            .help("All melee weapons and one central training dummy, with clear room to record your motions."),
        row(opt::vr_motion_armed),
        cycle("Category", vr_motion_category, ZA_MOVE(categories))
            .help("What the motion should do. It stays chosen: record many takes of it in a row. No Hit: motions that "
                  "must do nothing (wiggles, weak moves, reloading)."),
        cycle("Detail", vr_motion_detail, ZA_MOVE(details))
            .help("Optional: which kind (the swing's direction, the weapon). Its takes count apart, and with the "
                  "category's."),
        info(motion::labelStatus),
        row(opt::vr_motion_button),
        info(motionNote),
        info(motionLastSaved),
        action("Delete Last Take", motion::discardLast)
            .help("Moves the last take saved into motions/discarded (a take that went wrong). Again: the one before."),
        row(opt::vr_motion_preroll),
        row(opt::vr_motion_tail),
    };
}

// Review Takes (vr_motion_review.cpp, MOTIONS.md "Reviewing failing takes"): the takes that fail vr_motion_eval or are
// suspect, listed; one picked opens the Take page (its details, the ghost replay, keep, discard, relabel).
int  reviewListGeneration  = -1; // the review's generation the pages were built for
int  reviewTakeGeneration  = -1;
int  reviewRelabelCategory = -1;
char reviewListHeader[64];

[[nodiscard]] za::Vector<Item> pageReviewTakes()
{
    reviewListGeneration = motion::review::generation();
    za::Vector<Choice> categories{{-1.f, "All"}};
    const auto&        list = motion::categories();
    for (const int i : motion::categoryOrder())
    {
        categories.pushBack({static_cast<float>(i), list[i].choice.display});
    }
    za::Vector<Item> items = {
        info(motion::review::summary),
        info(motion::review::reviewedLine),
        info(motion::review::evalLine),
        row(opt::vr_motion_review_show),
        cycle("Category", vr_motion_review_category, ZA_MOVE(categories)),
        action("Re-evaluate Shown", motion::review::reevaluateShown)
            .help("Evaluates the takes listed again, in a second copy of the game in the background (the mock "
                  "headset: yours is untouched), with your settings. About 1.7 s a take."),
        action("Stop Re-evaluation", motion::review::stopReevaluation),
        action("Undo Last", motion::review::undo)
            .help("Takes back the last keep, discard, restore or relabel (again: the "
                  "one before)."),
        info(motion::review::lastAction),
    };
    q_strlcpy(reviewListHeader, motion::review::listTitle(), sizeof(reviewListHeader));
    items.pushBack(header(reviewListHeader));
    const int take = pageIndex(pageReviewTake);
    for (int r = 0; r < motion::review::rowCount(); r++)
    {
        items.pushBack(row(motion::review::rowText, motion::review::rowHelp, motion::review::pick, r, take));
    }
    return items;
}

[[nodiscard]] za::Vector<Item> pageReviewTake()
{
    reviewTakeGeneration  = motion::review::generation();
    reviewRelabelCategory = static_cast<int>(vr_motion_relabel_category.value);
    za::Vector<Choice> categories;
    const auto&        list = motion::categories();
    for (const int i : motion::categoryOrder())
    {
        categories.pushBack({static_cast<float>(i), list[i].choice.display});
    }
    za::Vector<Choice> details;
    const auto& chosen = list[CLAMP(0, static_cast<int>(vr_motion_relabel_category.value), static_cast<int>(list.size()) - 1)]
                             .details;
    for (za::SizeT i = 0; i < chosen.size(); i++)
    {
        details.pushBack({static_cast<float>(i), chosen[i].display});
    }
    za::Vector<Item> items;
    for (int l = 0; l < motion::review::detailLines && motion::review::detailLine(l)[0]; l++)
    {
        items.pushBack(infoLine(motion::review::detailLine, l));
    }
    const za::Vector<Item> rest = {
        header("Look"),
        action("Play Ghost", motion::review::playGhost)
            .help("Replays it in front of the training dummy as a ghost, looping: its weapons where they were, their "
                  "lines and striking points, the tip's trail, the head, and the events. You are not moved."),
        action("Stop Ghost", motion::review::stopGhost),
        row(opt::vr_motion_review_speed),
        action("Replay (Mock Headset)", motion::review::replayMock)
            .help("vr_motion_play watch: the take drives the tracking, the melee plays it again. The mock headset only."),
        header("Decide"),
        action("Keep (Reviewed)", motion::review::keep).help("Marks it reviewed: it leaves To Review. Again: unmarks it."),
        action("Discard", motion::review::discard)
            .help("Moves it into motions/discarded/ (no longer played or counted). Restore or Undo Last bring it back."),
        action("Restore", motion::review::restore).help("A discarded take back into motions/."),
        cycle("Relabel Category", vr_motion_relabel_category, ZA_MOVE(categories)),
        cycle("Relabel Detail", vr_motion_relabel_detail, ZA_MOVE(details)),
        action("Relabel", motion::review::relabel)
            .help("Recorded under the wrong category: renamed to the one above, its header's label changed. The "
                  "original is kept in motions/review/relabelled/ (Undo Last)."),
        action("Undo Last", motion::review::undo),
        info(motion::review::lastAction),
        header("More"),
        action("Next Take", motion::review::nextTake),
        action("Previous Take", motion::review::previousTake),
        action("Re-evaluate This Take", motion::review::reevaluateTake)
            .help("Evaluates it again in a second copy of the game in the background (the mock headset), with your "
                  "settings: a few seconds."),
        info(motion::review::evalLine),
    };
    items.emplaceBackRange(rest.data(), rest.size());
    return items;
}

// The old Single Player and Bot Control menus' extras.
void playCalibration()
{
    Cbuf_AddText("vr_setup\n");
}
// The hub is no run: the last run's mutators end there (its teleporter asks the next run's: the Run Setup screen).
void playHub()
{
    qvr::runsetup::session().end();
    Cbuf_AddText("vr_campaign_hub\n");
}
// The tutorial (vrtutorial: Misc/quakevr/maps/vrtutorial_gen.py) on Easy.
void playTutorial()
{
    Cbuf_AddText("skill 0; map vrtutorial\n");
}
void playFiringRange()
{
    Cbuf_AddText("map vrfiringrange\n");
}
void addBotTeam0()
{
    Cbuf_AddText("impulse 100\n");
}
void addBotTeam1()
{
    Cbuf_AddText("impulse 101\n");
}
void kickBot()
{
    Cbuf_AddText("impulse 102\n");
}

// Arcane Dimensions: experimental. Chosen in the menu it asks first (M_Confirm), then opens the Run Setup screen as the
// other campaigns do; its Start launches as the developer launch does (vr_campaign_native ad: the same game folder,
// start map and settings; vr_menu_runsetup.inc runSetupStart).
// (Dwell the same way: VR_CampaignExperimental's campaigns.)
int  experimentalCampaign = -1; // (the campaign whose notice is asked: M_Confirm's answer takes no argument)
void startExperimentalCampaign()
{
    Con_Printf("VR: %s confirmed in the menu.\n", VR_CampaignTitle(experimentalCampaign));
    openRunSetupExperimental(experimentalCampaign);
}
void selectCampaignRow(int index)
{
    if (!VR_CampaignExperimental(index))
    {
        openRunSetupCampaign(index);
        return;
    } // (the Run Setup screen first)
    experimentalCampaign = index;
    M_Confirm(va("%s mode is still\nexperimental and might have bugs.", VR_CampaignTitle(index)),
              0.f,
              startExperimentalCampaign);
}

// Arena Mode (archive/ROUND25.md, "arenacamp"): the Survival Arena as a run of its own, Select Campaign's row under
// Arcane Dimensions with the same "experimental" tag. Its notice (as AD's) first, then its own Run Setup screen (five
// rows: vr_menu_runsetup.inc), whose Start brings the player into the arena. Never a Continue row: the arena never
// autosaves (VR_AutosaveAllowed: Quake VR's own maps), and an old autosave of it is never offered.
const char* arenaModeTitle(int)
{
    return "Arena Mode";
}
const char* arenaModeHelp(int)
{
    return "The Survival Arena as a run of its own: waves of armed humanoids, harder and more frequent. You start "
           "unarmed on the dais and take their weapons from them. Experimental; it never autosaves.";
}
const char* arenaModeTag(int)
{
    return "experimental";
}
void startArenaMode()
{
    Con_Printf("VR: Arena Mode confirmed in the menu.\n");
    openRunSetupArena();
}
void selectArenaRow(int)
{
    M_Confirm("Arena Mode is still\nexperimental and might have bugs.\nIt never autosaves.", 0.f, startArenaMode);
}

// A campaign row's Continue (under it, when the campaign has an autosave; vr_continue.cpp, "Continue on the launch
// rows"): "Continue", its age dim after it ("12 min ago": campaignContinueAge), its run ("Hard / Classic") on a small
// line under it (part of it: cut at a word; the help has it whole), its newest autosave loaded directly with its run's
// choices.
void        runSetupCloseMenu(); // (vr_menu_runsetup.inc)
const char* campaignContinueLabel(int)
{
    return "Continue";
}
const char* campaignContinueRun(int index)
{
    const char* run = VR_LaunchContinueLabel(index, "", 2);
    return run && run[0] ? run : "(no run choices saved)";
}
const char* campaignContinueHelp(int index)
{
    const char* help = VR_LaunchContinueHelp(index, "");
    return help ? help : "";
}
void continueCampaignRow(int index)
{
    if (VR_LaunchContinueLoad(index, ""))
    {
        runSetupCloseMenu();
    }
}

// Its status tag: the exceptions only (missing, incomplete, ...; nothing when just ready).
const char* campaignTag(int index)
{
    const char* tag = VR_CampaignTag(index);
    if (VR_CampaignExperimental(index) && !ZA_STRCMP(tag, "experimental"))
    {
        return tag; // (always shown, at the right of its title: his call 2026-11-15)
    }
    return tag;
}
const char* campaignContinueAge(int index)
{
    const char* age = VR_LaunchContinueLabel(index, "", 3);
    return age ? age : "";
}
// Select Campaign (archive/ROUND25.md, "campvis"): each campaign a group: its title (Item::Lead: pressed, a new run), its
// Continue under it (Item::Sub) with the run on a line under that (Item::Note); Arcane Dimensions with them, its
// "experimental" tag at the right of its title (flat1115a); the page's other rows in a small footer.
[[nodiscard]] za::Vector<Item> pageCampaigns()
{
    za::Vector<Item> items{header("Official Campaigns")};
    if (!pathsOnly) // (the saves' rows are no way to a page, nor Search's)
    {
        VR_LaunchContinueRefresh(); // (the page is built again each time it is shown)
    }
    // (No Bloody Nightmare row: his call 2026-11-15, runsetup3. Dawn of the Machine's own way in is its hub's relay.)
    for (int i = 0; i < VR_CampaignCount(); ++i) // (Arcane Dimensions too: its row dim until it is ready)
    {
        Item choice   = row(VR_CampaignTitle, VR_CampaignHelp, selectCampaignRow, i, -1).lead();
        choice.tagArg = campaignTag; // (Arcane Dimensions: "experimental", at the right like before)
        choice.dimArg = [](int index) -> bool
        { return VR_CampaignExperimental(index) ? !VR_CampaignInstalled(index) : VR_CampaignUnavailable(index) != 0; };
        items.pushBack(choice);
        // (Arcane Dimensions and Dwell play in their own game folders: their saves are not this one's)
        if (!VR_CampaignExperimental(i) && VR_LaunchContinueSave(i, ""))
        {
            Item resume   = row(campaignContinueLabel, campaignContinueHelp, continueCampaignRow, i, -1).sub();
            resume.tagArg = campaignContinueAge;
            resume.dimArg = [](int index) -> bool { return VR_CampaignUnavailable(index) != 0; };
            items.pushBack(resume);
            Item run   = row(campaignContinueRun, campaignContinueHelp, nullptr, i, -1).note();
            run.dimArg = resume.dimArg;
            run.partOf = 1;
            items.pushBack(run);
        }
        if (i == VR_CampaignCount() - 1)
        {
            // Arena Mode after the last campaign (Arcane Dimensions, Dwell), its look, its tag; no Continue ever (arenacamp).
            Item arena   = row(arenaModeTitle, arenaModeHelp, selectArenaRow, 0, -1).lead();
            arena.tagArg = arenaModeTag;
            arena.dimArg = [](int) -> bool { return VR_CampaignUnavailable(0) != 0; };
            items.pushBack(arena);
        }
    }
    items.pushBack(header("Advanced").minor());
    items.pushBack(command("Campaign Data Status", "vr_campaign_status").minor());
    items.pushBack(action("Return to VR Hub", playHub).minor());
    return items;
}

[[nodiscard]] za::Vector<Item> pagePlay()
{
    return {
        header("Maps"),
        open("Official Campaigns", pageIndex(pageCampaigns)),
        action("VR Calibration", playCalibration)
            .help("The calibration room: height, body and main hand calibrated as you arrive; buttons for the main options."),
        action("VR Hub", playHub),
        action("Tutorial", playTutorial),
        action("Firing Range", playFiringRange),
        command("Melee Recording Room", "map vrmelee-recording"),
        // (no Survival Arena here: Official Campaigns > Arena Mode, through its own Run Setup; his call 2026-11-15)
        header("Bots (Multiplayer)"),
        action("Add Co-op Bot", addBotTeam0)
            .help("In a co-op game (coop 1): a bot that fights the monsters beside you, never the players, follows you "
                  "loosely and comes along to the next level with what it has (impulse 100)."),
        action("Add Bot (Team 0)", addBotTeam0),
        action("Add Bot (Team 1)", addBotTeam1),
        action("Kick Bot", kickBot),
    };
}


#include "vr_menu_mgroups.inc" // Combat > Monster Groups
// (The groups' pages linked from vr_menu_pages_gameplay.cpp.)
template za::Vector<Item> pageMonsterParam<static_cast<int>(mgroups::Param::Push)>();
template za::Vector<Item> pageMonsterParam<static_cast<int>(mgroups::Param::Resist)>();
template za::Vector<Item> pageMonsterParam<static_cast<int>(mgroups::Param::Shove)>();
template za::Vector<Item> pageMonsterParam<static_cast<int>(mgroups::Param::Stagger)>();
template za::Vector<Item> pageMonsterParam<static_cast<int>(mgroups::Param::Struggle)>();
template za::Vector<Item> pageMonsterParam<static_cast<int>(mgroups::Param::Tackle)>();
template za::Vector<Item> pageMonsterParam<static_cast<int>(mgroups::Param::Thrown)>();


[[nodiscard]] za::Vector<Item> pageGadget()
{
    return {
        open("Doom", pageIndex(pageDoom)).help("Play Doom on the gadget's screen: a touchscreen under your fingertip."),
        open("HUD and Gadget Arm: Options, Body and Display", pageIndex(pageVrsHudHapticsSound))
            .help("The HUD's kind is on Options > HUD, Haptics and Sound; the gadget's arm on Body and Display."),
        row(opt::vr_gadget_scale),
        header("Placement"),
        row(opt::vr_gadget_x),
        row(opt::vr_gadget_y),
        row(opt::vr_gadget_z),
        row(opt::vr_gadget_pitch),
        row(opt::vr_gadget_yaw),
        row(opt::vr_gadget_roll),
    };
}

// QVR round 21: a game message in the hologram, to see the settings' effect (vr_gadget.cpp).
void hologramTestMessage()
{
    qvr::gadget::testMessage();
}

// Doom on the wrist gadget (vr_doom.cpp, docs/vr-port/DOOM.md): open it, the WAD it plays, its controls.
[[nodiscard]] const char* doomStatusLine()
{
    return doom::menuStatus();
}

[[nodiscard]] const char* doomWadHint()
{
    return "Own DOOM? Drop DOOM.WAD into quakevr/doom/wads";
}

int doomPageGeneration = -1; // the WAD search the Doom page's rows were built for (items(): Search Again)

[[nodiscard]] za::Vector<Item> pageDoom()
{
    za::Vector<Item> items = {
        header("Doom on the Wrist Gadget"),
        command("Open or Close Doom", "vr_doom")
            .help("Doom on the gadget's screen instead of the HUD, running beside Quake in real time (Quake's pause "
                  "pauses it; closed, it waits where it was). Touch the screen with your other hand's fingertip to "
                  "play; raise the gadget and look at it to give its stick and buttons to Doom (bindable: vr_doom)."),
        info(doomStatusLine),
        header("WAD"),
        info(doomWadHint),
        row(doom::wadRow, doom::wadHelp, doom::pickWad, -1, -1),
    };
    const int count    = doom::wadCount();
    doomPageGeneration = doom::wadGeneration();
    for (int i = 0; i < count; i++)
    {
        items.pushBack(row(doom::wadRow, doom::wadHelp, doom::pickWad, i, -1));
    }
    const Item rest[] = {
        command("Open the WAD Folder", "vr_doom_open_folder")
            .help("Opens quakevr/doom/wads on the desktop: put DOOM.WAD, DOOM1.WAD, DOOM2.WAD, TNT.WAD or PLUTONIA.WAD "
                  "there, then Search Again."),
        command("Search Again", "vr_doom_wads").help("Looks for WADs again (the console lists them: vr_doom_wads)."),
        header("Controls"),
        row(opt::vr_doom_controls),
        row(opt::vr_doom_overlay),
        row(opt::vr_doom_hard_fire),
        row(opt::vr_doom_always_run),
        row(opt::vr_doom_focus_look).advanced(),
        row(opt::vr_doom_focus_grace).advanced(),
        row(opt::vr_doom_light_presses).advanced(),
        row(opt::vr_doom_light_gap).advanced(),
        row(opt::vr_doom_pause_unfocused),
        header("Picture and Sound"),
        row(opt::vr_doom_aspect),
        row(opt::vr_doom_crt),
        row(opt::vr_doom_volume).advanced(),
        row(opt::vr_doom_panel),
        row(opt::vr_doom_panel_size).advanced(),
        command("Place the Panel in Front", "vr_doom_panel_place").help("Moves Doom's floating panel to where you are looking."),
        header("Touchscreen"),
        row(opt::vr_touch_press).advanced(),
        row(opt::vr_touch_release).advanced(),
        row(opt::vr_touch_hard).advanced(),
        row(opt::vr_touch_haptic).advanced(),
    };
    for (const Item& i : rest)
    {
        items.pushBack(i);
    }
    return items;
}

// Split from Wrist Gadget (and Immersion): the wrist gadget's screen, the weapons' ammo screens and
// the maps' text boards.
// Tips (vr_tips.cpp): for new players, each shown once near what it is about.
[[nodiscard]] za::Vector<Item> pageTips()
{
    return {
        row(opt::vr_tips),
        row(opt::vr_tips_distance),
        row(opt::vr_tips_line_of_sight),
        row(opt::vr_tips_view_angle),
        row(opt::vr_tips_delay),
        row(opt::vr_tips_time),
        row(opt::vr_tips_facing),
        row(opt::vr_tips_size),
        command("Show Tips Again", "vr_tips_reset").help("Every tip as never shown: each shows again the next time."),
        command("Show the Torch Tip Now", "vr_tips_test walltorch")
            .help("The wall torch tip on the nearest wall torch in view, as soon as you close the menu (however far; it is "
                  "not counted as shown): to try the two ways and these settings."),
        command("List This Map's Tips", "vr_tips_test list")
            .help("Names every tip available here: the built-in ones and this map's func_vr_tip placed by hand. "
                  "vr_tips_test <name> shows one of them now, however far, to try it."),
        open("Wrist Gadget Messages", pageIndex(pageScreens)).help("The hologram's size, height and look (HUD and Menus > Screens)."),
    };
}

[[nodiscard]] za::Vector<Item> pageScreens()
{
    return {
        header("Wrist Gadget"),
        row(opt::vr_gadget_show_level),
        row(opt::vr_dead_hide_gear),
        row(opt::vr_gadget_stamina),
        row(opt::vr_gadget_light).developer(),
        row(opt::vr_gadget_lock_grace).developer(),
        header("Gear Lights: the Gadget's Side Button"),
        row(opt::vr_gear_lights),
        row(opt::vr_gear_lights_dim).developer(),
        row(opt::vr_gear_lights_screen_dim).developer(),
        row(opt::vr_gadget_button),
        row(opt::vr_gadget_button_size).developer(),
        row(opt::vr_gadget_button_x),
        row(opt::vr_gadget_button_y).developer(),
        row(opt::vr_gadget_button_z),
        row(opt::vr_gadget_button_pitch),
        row(opt::vr_gadget_button_yaw),
        row(opt::vr_gadget_fingertip_drawn),
        row(opt::vr_gadget_button_reach).developer(),
        row(opt::vr_gadget_fingertip_x),
        row(opt::vr_gadget_fingertip_y),
        row(opt::vr_gadget_fingertip_z),
        row(opt::vr_gadget_fingertip_pitch),
        row(opt::vr_gadget_fingertip_yaw),
        row(opt::vr_gadget_fingertip_roll),
        row(opt::vr_gadget_button_cooldown).developer(),
        row(opt::vr_debug_gadget_button),
        row(opt::vr_gadget_crt).developer(),
        row(opt::vr_screen_glow),
        row(opt::vr_screen_text_glow).developer(),
        header("Messages"),
        row(opt::vr_messages_hologram),
        row(opt::vr_messages_hologram_time).developer(),
        row(opt::vr_messages_hologram_size),
        row(opt::vr_messages_hologram_height).developer(),
        row(opt::vr_messages_hologram_effect),
        action("Show a Test Message", hologramTestMessage)
            .help("One of the game's messages in the hologram, as they come: raise the gadget to see it while you change these settings. Press again for another: they stack."),
        row(opt::vr_messages_hologram_only),
        row(opt::vr_center_panel_scale), // (his note e1m1_2026-11-23_23-15-34: a tunable for it)
        // (The author's note vrstart_2026-10-23_01-23-46: VR Calibration's texts jumped to each turn of the head.)
        row(opt::vr_view_text_smooth).developer(),
        row(opt::vr_hud_console_log),
        row(opt::vr_notify_wrist),
        row(opt::vr_notify_wrist_time).developer(),
        row(opt::vr_notify_wrist_height).developer(),
        row(opt::vr_notify_wrist_alpha).developer(),
        open("Wrist Gadget Font", pageIndex(pageFontSurface<1>))
            .help("The gadget's text: its screen, hologram and log (upscaling, outline, shadow)."),
        header("Weapons' Ammo Screens"),
        row(opt::vr_show_weapon_text),
        row(opt::vr_weapon_screen),
        row(opt::vr_weapon_screen_padding),
        row(opt::vr_weapon_screen_crt),
        toggle("Rounded Glass Ammo Screens", "vr_weapon_screen_style")
            .help("The ammo screens as rounded dark glass set in the gun (a vignette, an inner bevel, softer digits; the shotgun's in its own bezel). Off: the old square screens."),
        toggle("White Ammo Screen Text", "vr_ammo_screen_text_white")
            .help("The numbers on the ammo screens (and the ammo pouch's counter) near-white, as the wrist gadget's, for readability; their frame and glow keep the screen's colour. Off: in the screen's colour."),
        row(opt::vr_ammo_mag_scale),
        row(opt::vr_ammo_total_scale),
        row(opt::vr_ammo_total_bright),
        row(opt::vr_ammo_color_warn),
        row(opt::vr_ammo_color_low)
            .named("Low Ammo Colour")
            .help("The numbers' colour when ammo is low: its hue, 30 orange, 55 yellow, 0 red, 200 blue (console: \"r g b\" too).")
            .developer(),
        row(opt::vr_ammo_color_empty)
            .named("Empty Ammo Colour")
            .help("The numbers' colour when the gun is empty: its hue, 0 red, 30 orange, 280 purple (console: \"r g b\" too)."),
        row(opt::vr_ammo_low_frac).developer(),
        row(opt::vr_weapon_screen_idle),
        row(opt::vr_weapon_world_attach_range),
        row(opt::vr_weapon_world_attach_max),
        open("Ammo Screen Font", pageIndex(pageFontSurface<2>))
            .help("The ammo screens' numbers and text (upscaling, outline, shadow)."),
        header("Map Boards"),
        row(opt::vr_worldtext_crt),
        row(opt::vr_worldtext_hue)
            .named("Map Board Colour")
            .help("Their colour's hue: 40 amber, 128 green, 200 blue, 0 red.")
            .developer(),
        open("World Text Font", pageIndex(pageFontSurface<3>))
            .help("The world's texts: map boards, floating texts, tips and the tools' hints (upscaling, outline, shadow)."),
    };
}

// Split from Wrist Gadget: the colours of the player's effects.
[[nodiscard]] za::Vector<Item> pageColours()
{
    return {
        playerColourRow(),
        row(opt::vr_player_clothes_colour), // (clothhue)
        header("Wrist Gadget"),
        hueSlider("Screen Colour", vr_gadget_screen_hue)
            .help("The screen's colour (and your weapons' screens'): its hue. Player's: the Player Effects Colour."),
        row(opt::vr_gadget_screen_brightness),
        row(opt::vr_gadget_screen_background),
        row(opt::vr_gadget_screen_text_white),
        row(opt::vr_gadget_tint)
            .named("Casing Colour")
            .help("The casing's tint over its own olive drab (Tint 0: none) and the tint's hue."),
        header("Effects"),
        slider("Elite Eye Colour", vr_elite_eye_hue, 0.f, 355.f, 5.f, "%.0f")
            .help("Choose the hue of elite eyes and embers. Try 0 for red or 220 for blue."),
        hueSlider("Weapon Sight Colour", vr_sight_hue)
            .help("The glowing iron sights of the shotgun and double shotgun: their hue (30 their own orange, 0 red, 120 green, 240 blue; Player's: the Player Effects Colour), saturation (1 their own, 0 white) and the front post's hue shift from the rear notches'."),
        hueSlider("Force Grab Colour", vr_forcegrab_hue)
            .help("The force grab's beam, energy tendril, glow and sparkles: their hue (215 its old blue; Player's: the Player Effects Colour) and saturation."),
        hueSlider("Teleport Arc Colour", vr_teleport_hue)
            .help("Where the teleport arc can land (red where it can't): its hue, 220 its old blue. Player's: the Player Effects Colour."),
        hueSlider("Crosshair Colour", vr_crosshair_hue)
            .help("The laser crosshair's hue: 0 its old red. Player's: the Player Effects Colour."),
        hueSlider("Menu Laser Colour", vr_menu_laser_hue)
            .help("The menu's pointer's hue: 35 its old amber. Player's: the Player Effects Colour."),
    };
}


// Debug: playtesting and debugging aids, every debug flag and one-shot debug command reachable without the console
// (archive/ROUND21.md, "Menus reorganized" gathered the first ones; "Debug menu; quad sound; grenade catch default; no
// empty-hand deflection" the rest). A new debug setting goes on the part it belongs to, one line each:
// - Views: drawn in the world (show_*, vr_debug_* that draw);
// - Logging: printed to the console (and the wrist log), or written to a trace file every frame;
// - Profiling and Memory: timings and memory;
// - Reports: a command printing something once (command("Label", "vr_something")), what it prints in its help;
// - Tools: a command rebuilding, reloading, writing a file or showing a test effect;
// - Tests: what tests are done with in the headset (a monster ahead, a projectile at you, cheats).
// Mock-headset commands (vr_mock_*) and the automated tests' settings (vr_fixed_frames, vr_particle_seed,
// sv_random_seed...) stay in the console: they mean nothing in the headset.

#include "vr_menu_checklist.inc"
#include "vr_menu_voicechat.inc" // Options > Voice Chat


[[nodiscard]] za::Vector<Item> pageForceGrab()
{
    return {
        row(opt::vr_forcegrab_mode),
        row(opt::vr_forcegrab_button),
        row(opt::vr_forcegrab_aim),
        row(opt::vr_forcegrab_leniency),
        row(opt::vr_forcegrab_bodies_block),
        row(opt::vr_forcegrab_catch_late),
        row(opt::vr_forcegrab_eligible_particles),
        row(opt::vr_forcegrab_eligible_haptics),
        row(opt::vr_forcegrab_fx),
        row(opt::vr_forcegrabbable_box_scale),
    };
}

// The grappling gun's own Weapon Offsets setting (its button's place), for its page; none without its slot.
[[nodiscard]] cvar_t* grappleButton(weapons::Key key)
{
    const int slot = weapons::slotForName("progs/v_grpple.mdl");
    return slot >= 0 ? weapons::cvar(slot, key) : nullptr;
}

[[nodiscard]] za::Vector<Item> pageGrapple()
{
    return {
        row(opt::vr_grapple_rope),
        row(opt::vr_grapple_trigger_release),
        row(opt::vr_grapple_drop_grace),
        row(opt::vr_grapple_shootable),
        row(opt::vr_grapple_quick_time),

        header("Buttons on the Gun"),
        slider("Back Button Along", grappleButton(weapons::Key::WpnButtonX), -20.f, 20.f, 0.1f, "%.1f")
            .extend(-60.f, 60.f)
            .help("Where the back button (the detach) is on the gun: towards the muzzle (model units; the grappling gun's "
                  "Weapon Offsets button place). The front button moves with it."),
        slider("Back Button Side", grappleButton(weapons::Key::WpnButtonY), -10.f, 10.f, 0.1f, "%.1f")
            .extend(-40.f, 40.f)
            .help("Towards the gun's left (model units)."),
        slider("Back Button Up", grappleButton(weapons::Key::WpnButtonZ), -10.f, 10.f, 0.1f, "%.1f")
            .extend(-40.f, 40.f)
            .help("Up (model units)."),
        row(opt::vr_grapple_front_button),

        header("Reel"),
        row(opt::vr_grapple_unreel_airborne),

        header("Monsters"),
        row(opt::vr_grapple_stagger),
        row(opt::vr_grapple_stamina),

        header("Feel"),
        row(opt::vr_grapple_haptics),
    };
}

// Movement > Player Hitbox: how wide the player is against the map and against other boxes (vr_hull.cpp,
// docs/vr-port/HULLS.md).
za::Vector<Item> pageHitbox()
{
    const za::Vector<Choice> widths{{8.f, "8 units"},
                                    {12.f, "12 units"},
                                    {16.f, "16 units"},
                                    {20.f, "20 units"},
                                    {24.f, "24 units"},
                                    {28.f, "28 units"},
                                    {32.f, "32 (new collision)"}};
    za::Vector<Choice>       world{{0.f, "Quake's (32)"}};
    world.emplaceBackRange(widths.data(), widths.size());
    za::Vector<Choice> ents{{-1.f, "Same as Walls"}, {0.f, "Quake's (32)"}};
    ents.emplaceBackRange(widths.data(), widths.size());
    za::Vector<Choice> hits{world.begin(), world.end() - 1}; // Quake's 32 .. 28 (32 is Quake's box already)
    return {
        header("Walls and Brush Models"),
        cycle("Width Against Walls", vr_hull_width, world)
            .help("How wide you are against walls, floors, ledges, doors, lifts and other brush models. Quake's box is "
                  "32 units (you stop 16 from each wall: 0.6 m); 16 stops you 8 away (0.3 m)."),
        row(opt::vr_hull_edge_probe),
        row(opt::vr_hull_brushmodels),
        row(opt::vr_hull_holes),
        row(opt::vr_hull_holes_max),
        row(opt::vr_hull_holes_min),
        row(opt::vr_hull_holes_wide),
        row(opt::vr_hull_holes_diag),
        row(opt::vr_hull_holes_models),
        row(opt::vr_hull_holes_vert),
        command("Rebuild Gap Blockers Now", "vr_hull_holes_rebuild")
            .help("Finds the gap blockers again with the settings above without leaving the map: saves the game "
                  "(holes_rebuild) and loads it. One player only (vr_hull_holes_rebuild)."),
        header("Monsters, Players and Boxes"),
        cycle("Width Against Them", vr_hull_ent_width, ents)
            .help("How wide you are against monsters, other players and solid boxes, both ways (you walking into them, "
                  "them walking into you). Shots and missiles hit the width below; items are picked up with Quake's 32 box."),
        cycle("Width Shots Hit", vr_hull_hit_width, hits)
            .help("How wide you are to monsters' shots and missiles (bullets, nails, lasers, grenades, rockets, spit, "
                  "vore balls). Quake's box is 32; 24 still leaves them a bit of leniency. Melee blows and splash "
                  "damage go by distance, not by this box; monsters see and chase you as before."),
        row(opt::vr_hull_hit_head),
        header("Crouching"),
        row(opt::vr_crouch_height),
        row(opt::vr_crouch_sight),
        row(opt::vr_crouch_step),
        command("Crouch Status", "vr_crouch_status")
            .help("Prints your eyes' height over your feet, your box's height (0 standing) and whether you could stand."),
        header("Lying Down"),
        row(opt::vr_prone),
        row(opt::vr_prone_eye),
        row(opt::vr_prone_rise_margin),
        row(opt::vr_prone_height),
        row(opt::vr_prone_speed_scale),
        row(opt::vr_prone_crawl),
        row(opt::vr_prone_crawl_hand),
        row(opt::vr_prone_stick_scale),
        row(opt::vr_prone_crawl_gain),
        row(opt::vr_prone_crawl_min_speed),
        row(opt::vr_prone_crawl_plant_height),
        row(opt::vr_prone_crawl_friction),
        row(opt::vr_prone_crawl_max_speed),
        row(opt::vr_prone_crawl_haptic),
        command("Lying Down Status", "vr_prone_status")
            .help("Prints whether you lie down, your box's height, your eyes' height over your feet against the limit, "
                  "your speed, and whether a crouch would fit (you could get up)."),
        header("Low Ceilings"),
        row(opt::vr_lowceil),
        row(opt::vr_lowceil_margin),
        row(opt::vr_lowceil_hysteresis),
        row(opt::vr_lowceil_fade),
        row(opt::vr_lowceil_dark),
        row(opt::vr_lowceil_blur),
        row(opt::vr_lowceil_message),
        command("Low Ceiling Status", "vr_lowceil_status")
            .help("Prints whether a low ceiling holds you (1 lying, 2 crouched), whether your eyes are past it, the "
                  "view's darkness and blur, your eyes' height over your feet, the ceiling's and your box's."),
        row(opt::vr_box3d_player_radius),
        header("Standing on Props"),
        row(opt::vr_box3d_player_stand),
        row(opt::vr_box3d_player_slope),
        row(opt::vr_box3d_player_mass),
        row(opt::vr_box3d_player_jump_push),
        row(opt::vr_box3d_player_shove),
        row(opt::vr_box3d_monster_push_speed),
        row(opt::vr_box3d_player_unstick),
        row(opt::vr_box3d_player_hold),
        row(opt::vr_box3d_player_shape),
        row(opt::vr_box3d_shot_shape),
        header("Tests"),
        command("Stand on a Box", "vr_physics_player onto misc_explobox")
            .help("Puts you on top of the level's first explosive box (vr_physics_player onto <number | classname>)."),
        command("Rocket at the Nearest Box", "vr_debug_missiles 1; developer 1; vr_physics_fire 0")
            .help("Fires a rocket of yours from your eyes at the middle of the nearest solid prop and prints where it hits "
                  "(vr_physics_fire <kind> [<x> <y> <z>]: 0 a rocket, 1 a nail, 2 a grenade, 3 a super nail, 4 an "
                  "enforcer's laser, 10 a shotgun pellet; Missile Hits)."),
        command("Nail at the Nearest Box", "vr_debug_missiles 1; vr_physics_fire 1")
            .help("A nail of yours at the middle of the nearest solid prop (vr_physics_fire 1)."),
        command("Grenade at the Nearest Box", "vr_debug_missiles 1; vr_physics_fire 2")
            .help("A grenade of yours, thrown straight at the middle of the nearest solid prop (vr_physics_fire 2)."),
        command("Shot Clip Cost", "vr_physics_shotbench")
            .help("Prints how long a shot's or a missile's clip against the first solid prop's shape takes, and a "
                  "missile's whole trace with Shots Meet Their Shape on and off (vr_physics_shotbench [<count>])."),
        command("Box Approach", "vr_physics_approach")
            .help("Prints how close your box gets to the first explosive box's face from 16 directions round it: the same "
                  "from every side and as close as to a wall (Hitbox Approach) with Their Real Shape on."),
        command("Where You Stand", "vr_physics_player")
            .help("Prints where you are, whether you are on the ground and on what (a prop's number), and what is under "
                  "your feet."),
        command("Watch Falling Into Props", "vr_physics_inside 1")
            .help("Counts from now the frames you spend inside a solid prop's drawn shape (where none of your moves may go) "
                  "and prints when you pass into one; vr_physics_inside prints the count, vr_physics_inside 0 stops."),
        command("Hitbox Stats", "vr_hull_stats")
            .help("Prints the map's rebuilt brushes and compiled hull: counts, memory, build times."),
        command("Hitbox Approach", "vr_hull_approach")
            .help("Prints how close your box gets to what is round you, in 8 directions (from your centre to the surface it stops at; Quake's box: 16 units). vr_hull_approach <classname> [n] does it round an entity."),
        command("Random Walk (60 s)", "god; notarget; vr_hull_walktest 60")
            .help("Walks you around the map at random for 60 seconds (hopping somewhere new every few), then prints how "
                  "often you got stuck, in a wall or in a monster."),
    };
}

// Movement > Monster Hitbox: monsters' widths against walls, by class (vr_hull.cpp, docs/vr-port/HULLS.md, "Monsters").
za::Vector<Item> pageMonsterHitbox()
{
    auto widths = [](float quake)
    {
        static constexpr const char* labels[] = {"16 units", "24 units", "32 units", "40 units", "48 units", "56 units"};
        za::Vector<Choice> c{{-1.f, "Its Box"}, {0.f, quake == 32.f ? "Quake's Hull (32)" : "Quake's Hull (64)"}};
        for (int i = 0; 16.f + 8.f * static_cast<float>(i) < quake; ++i)
        {
            c.pushBack({16.f + 8.f * static_cast<float>(i), labels[i]});
        }
        return c;
    };
    const za::Vector<Choice> small = widths(32.f), big = widths(64.f);
    auto                     klass = [&](const char* label, cvar_t& cvar, bool hull2)
    {
        return cycle(label, &cvar, hull2 ? big : small)
            .help(hull2 ? "This class's width against walls (Its Box: its own box's, in brackets). Quake moves it with a "
                          "64-wide box, 88 tall (the height is kept whatever the width)."
                        : "This class's width against walls (Its Box: its own box's, in brackets). Quake moves it with a "
                          "32-wide box, 56 tall (the height is kept whatever the width).");
    };
    return {
        header("Monsters' Widths (Prototype)"),
        row(opt::vr_mhull),
        row(opt::vr_mhull_ents),
        row(opt::vr_mhull_ledges),
        command("All Match Their Boxes", "vr_mhull_reset").help("Every class back to its own box's width (the defaults)."),
        header("By Class (Its Box)"),
        klass("Grunt (24)", vr_mhull_army, false),
        klass("Enforcer (28)", vr_mhull_enforcer, false),
        klass("Knight (24)", vr_mhull_knight, false),
        klass("Death Knight (24)", vr_mhull_hknight, false),
        klass("Rottweiler (24)", vr_mhull_dog, false),
        klass("Scrag (24)", vr_mhull_wizard, false),
        klass("Spawn (24)", vr_mhull_tarbaby, false),
        klass("Zombie (32)", vr_mhull_zombie, false),
        klass("Fiend (32)", vr_mhull_demon, false),
        klass("Rotfish (32)", vr_mhull_fish, false),
        klass("Ogre (40)", vr_mhull_ogre, true),
        klass("Vore (64)", vr_mhull_shalrath, true),
        klass("Shambler (64)", vr_mhull_shambler, true),
        header("Tests"),
        command("Hitbox Stats", "vr_hull_stats").help("Prints the compiled hulls, the monsters' too: sizes, memory, build times."),
        command("Monster Walk (60 s)", "god; notarget; vr_mhull_walktest 60")
            .help("Walks the level's monsters at random for 60 seconds (their AI stopped meanwhile), then prints by "
                  "class how far they walked, how often they got stuck, dropped off a ledge or ended up in a wall."),
        command("Monster Patrol (60 s)", "notarget; vr_mhull_walktest 60 1 1")
            .help("Leaves the monsters' own AI running for 60 seconds (you unseen) and counts the patrol corners they "
                  "reach, and the same stuck, drop and wall counts."),
    };
}

// ----------------------------------------------------------------------------
// Pages
// ----------------------------------------------------------------------------

// (The pages: pages[] and their builders, vr_menu_table.inc.)
static_assert(mgroups::paramCount == 37, "a Monster Groups page for each trigger and action (the rows above)");
// Options' sections' pages, in its order: with it, the rows Reset All resets besides the vr_* settings, and the
// pages the wrappers (Turning Mode, Move Towards, the hands, the holsters) are synced on as they are built.
const PageRef vrSettingsParts[] =
    {pageVrsHeightHands,
     pageVrsBodyEquipment,
     pageVrsAmmoPouch,
     pageVrsHolsters,
     pageVrsLocoControls,
     pageVrsComfortTurning,
     pageVrsWeaponsBulletTime,
     pageVrsItemCollection,
     pageVrsBodyFlashlight,
     pageVrsAppearance,
     pageVrsHudHapticsSound,
     pageVrsDisplayGraphics};

[[nodiscard]] bool vrSettingsPage(int p)
{
    if (p == PageMain)
    {
        return true;
    }
    for (const PageRef b : vrSettingsParts)
    {
        if (PageRef::at(p) == b)
        {
            return true;
        }
    }
    return false;
}

// The roots of the pages' tree as Search and the boards' menu paths walk it (breadth first, in this order): Options
// and Advanced Settings, each opened on its own (Options: the main menu's row; the
// Advanced Settings: the main menu's Advanced Settings row and the corner's button), neither linking the other.
constexpr int                menuRoots[] = {PageMain, PageAdvanced};
[[nodiscard]] constexpr bool isMenuRoot(int p)
{
    return p == PageMain || p == PageAdvanced;
}

const WeaponOffsetsPartPage weaponOffsetsPartPages[] = {
    {pageWofsHand,
     "Hand and Grip",
     "Where the weapon sits in the hand and how it is turned; the hand and the weapon moved together, or the hand alone; "
     "the controller preview to tune them by."},
    {pageWofsFingers,
     "Fingers",
     "How the fingers wrap the weapon (on their own or set by hand), each finger's bias, the thumb's place."},
    {pageWofsSights,
     "Muzzle and Sights",
     "Align Sights to My Aim, where the shots start (Muzzle) and where they go (Shot Pitch and Yaw)."},
    {pageWofsTwoHanded,
     "Two-Handed and Hotspots",
     "Whether the other hand may hold it, where (its hotspots: grips, the blade, a cup) and how that hand is drawn "
     "there; the two-handed aim."},
    {pageWofsStock,
     "Virtual Stock",
     "How the aim turns while the weapon is steadied at your shoulder (2H Aiming: Virtual Stock)."},
    {pageWofsScreen, "Ammo Screen", "The ammunition screen on the weapon: where, how big, shown or hidden."},
    {pageWofsHolstered, "Holstered", "How it lies in each kind of holster (hips, chest, back), with a preview."},
    {pageWofsEffects, "Effects", "Recoil, a muzzle flash and tracers, for a model without its own; a test."},
    {pageWofsFlashlight,
     "Flashlight",
     "Where the flashlight sits clipped on this weapon and how it is turned, on top of "
     "every weapon's place (Flashlight > On a Gun or Head), with a preview."},
    {pageWofsAttachments,
     "Attachments",
     "Which attachments fit this weapon (the bayonet, the dagger) and where each sits on it: its "
     "mount, shown on the weapon while you tune it."},
};
static_assert(sizeof(weaponOffsetsPartPages) / sizeof(weaponOffsetsPartPages[0]) == WofsParts - 1);

// Whether `build` is a Weapon Offsets page (the main one or a part): the weapon in hand, its state.
[[nodiscard]] bool weaponOffsetsPage(PageRef build)
{
    if (build == pageWeaponOffsets)
    {
        return true;
    }
    for (const WeaponOffsetsPartPage& part : weaponOffsetsPartPages)
    {
        if (part.build == build)
        {
            return true;
        }
    }
    return false;
}

// ----------------------------------------------------------------------------
// Presets (Locomotion's Comfort, Body and Display's Handedness): a choice sets several settings at once; the choice shown is the one
// they match now (syncPresets, as the menu is drawn), Custom when none. Their cvars aren't saved: the settings are.
// ----------------------------------------------------------------------------

struct PresetSetting
{
    const char* cvar;
    float       value;
};

struct PresetChoice
{
    float         value;
    PresetSetting settings[4]; // (a choice with fewer: the rest {nullptr}, skipped)
};

struct Preset
{
    cvar_t*             choice;
    const PresetChoice* choices;
    int                 count;
};

constexpr PresetChoice comfortChoices[] = {
    {1.f, {{"vr_snap_turn", 45.f}, {"vr_teleport_enabled", 1.f}, {"cl_alwaysrun", 0.f}}}, // Comfortable
    {2.f, {{"vr_snap_turn", 30.f}, {"vr_teleport_enabled", 1.f}, {"cl_alwaysrun", 1.f}}}, // Moderate
    {3.f, {{"vr_snap_turn", 0.f}, {"vr_teleport_enabled", 0.f}, {"cl_alwaysrun", 1.f}}},  // Full Freedom
};

constexpr PresetChoice handednessChoices[] = {
    {1.f, {{"vr_stick_swap", 0.f}, {"vr_gadget_arm", 0.f}, {"vr_flashlight_side", 0.f}, {"vr_button_swap", 0.f}}}, // right-handed
    {2.f, {{"vr_stick_swap", 1.f}, {"vr_gadget_arm", 1.f}, {"vr_flashlight_side", 1.f}, {"vr_button_swap", 1.f}}}, // left-handed
};

constexpr Preset presets[] = {
    {&vr_comfort_preset, comfortChoices, static_cast<int>(sizeof(comfortChoices) / sizeof(comfortChoices[0]))},
    {&vr_handedness, handednessChoices, static_cast<int>(sizeof(handednessChoices) / sizeof(handednessChoices[0]))},
};

bool presetBusy = false; // a preset's own changes (its settings set, its choice shown): not a choice made

[[nodiscard]] bool presetMatches(const PresetChoice& c)
{
    for (const PresetSetting& s : c.settings)
    {
        const cvar_t* var = s.cvar ? Cvar_FindVar(s.cvar) : nullptr;
        if (s.cvar && (!var || var->value != s.value))
        {
            return false;
        }
    }
    return true;
}

void syncPresets()
{
    presetBusy = true;
    for (const Preset& p : presets)
    {
        float shown = 0.f;
        for (int i = 0; i < p.count; i++)
        {
            if (presetMatches(p.choices[i]))
            {
                shown = p.choices[i].value;
                break;
            }
        }
        if (p.choice->value != shown)
        {
            Cvar_SetValueQuick(p.choice, shown);
        }
    }
    presetBusy = false;
}

void onPresetChosen(cvar_t* var)
{
    if (presetBusy)
    {
        return;
    }
    for (const Preset& p : presets)
    {
        for (int i = 0; p.choice == var && i < p.count; i++)
        {
            if (p.choices[i].value == var->value)
            {
                presetBusy = true;
                for (const PresetSetting& s : p.choices[i].settings)
                {
                    if (s.cvar)
                    {
                        Cvar_SetValue(s.cvar, s.value);
                    }
                }
                presetBusy = false;
            }
        }
    }
}

// (vrmisc, his VR note 2026-11-26 20:06) A preset row's Custom (Comfort, Handedness, Gore Preset: value 0) is only
// shown, when the settings match no choice: never a choice to make. Stepped to, it set nothing, and the next frame's
// sync showed the choice the settings still matched (Left-handed clicked on stayed Left-handed): a step passes over it,
// and the drop-down list's pick of it changes nothing.
[[nodiscard]] bool shownOnlyChoice(const cvar_t* var, float value)
{
    return value == 0.f && (var == &vr_comfort_preset || var == &vr_handedness || var == &vr_gore_preset);
}

// ----------------------------------------------------------------------------
// One VR menu's own state (MULTI_MENU.md, stage 2): the page it shows, its Back stack, each page's selected row and
// scroll, what is under way (a slider or the scrollbar dragged, a slider held at its end, a drop-down list open, the help
// box and its paging, an armed Reset), as a MenuInstance; the code works on the current one (ui()); the panel's
// placement and canvas are in vr_panel.cpp (by menu::currentInstance()). Shared on purpose: the pages' built rows and
// their "built for" latches (a page shown twice shows the same rows), the settings themselves, Quake's own menus, and the
// keyboard pages (Search, Console, Map Library: their text input is one at a time, the console's line is Quake's own,
// and their state holds shared data: Search's index and recent list, the Map Library's caches). No setting's value is
// kept here: every row reads its setting as it draws.
// ----------------------------------------------------------------------------

constexpr int midPos          = 204; // as Ironwail's OPTIONS_MIDPOS
constexpr int menuToggleWidth = 14;  // a row's small toggles left of its label (Item::toggles)
// A page's name and its rows from the menu's top (menulayout3, his item 22: the vanilla "OPTIONS" plaque above them, 24
// tall, no longer drawn: they were 28 and 36).
constexpr int pageTitleY  = 4;
constexpr int pageListOfs = 12;

// A page's name's top (menu y): pageTitleY under the menu's top, and under the breadcrumb trail along it
// (menulayout3, his item 18); its rows 8 under that at least.
// On a world panel (his words 2026-12-01: "Turning and Looking" bigger, centred): the page's name at its own size
// (vr_flat_wuitext_head) with its own space above and below (_above, _below), centred on the panel's rows.
[[nodiscard]] bool worldPanelShown(); // (below: the menu instance shown is a world panel's)

[[nodiscard]] int pageNameDim()
{
    return worldPanelShown() ? static_cast<int>(za::round(8.f * CLAMP(1.f, vr_flat_wuitext_head.value, 3.f))) : 8;
}

[[nodiscard]] int pageTitleTop(int top)
{
    const float crumbs = menuui::breadcrumbBottom();
    const int   y = worldPanelShown() ? static_cast<int>(za::round(CLAMP(0.f, vr_flat_wuitext_head_above.value, 32.f)))
                                      : pageTitleY;
    return crumbs > -1e8f ? q_max(top + y, static_cast<int>(za::ceil(crumbs)) + 3) : top + y;
}

// Whether a page's name is drawn over its rows: not under the breadcrumb trail, whose last crumb names it already
// (menunav4, his item 2: no duplicate title); a refused page's note (a page one panel at a time) still is, a moment.
[[nodiscard]] bool pageTitleDrawn()
{
    return menuui::breadcrumbBottom() <= -1e8f && !menu::barePage(); // (the start's pages: their own title row)
}

// The rows' top at least (menu y): 8 under the page's name, or 3 under the trail where there is no name.
[[nodiscard]] int pageTitleBottom(int top)
{
    if (worldPanelShown())
    {
        const int below = static_cast<int>(za::round(CLAMP(0.f, vr_flat_wuitext_head_below.value, 32.f)));
        return pageTitleDrawn() ? pageTitleTop(top) + pageNameDim() + below : pageTitleTop(top);
    }
    return pageTitleDrawn() ? pageTitleTop(top) + 8 : pageTitleTop(top);
}

// The settings pages' scrollbar's left (menu x; its thumb 8 across from there, its box 12): at the VR menu style's
// content column's right edge, just inside its border (menulayout4, his item 3: it was over long values), else right of
// the values (Ironwail's midPos + 188), on the canvas.
[[nodiscard]] int scrollbarSpot()
{
    if (float x0, x1, y0, y1; menuui::contentColumn(x0, x1, y0, y1))
    {
        return static_cast<int>(za::floor(x1)) - 12;
    }
    return q_min(midPos + 188, static_cast<int>(glcanvas.right) - 16);
}

constexpr int helpMinLines = 4; // the help's box: four lines at least (Search's and the Map Library's)
constexpr int helpMaxLines = 7; // and at most; a longer help turns pages in it (drawHelp)

// Back (archive/ROUND21.md, "Back where you came from"): the way the player came to the page shown, as a stack of
// places, the page shown on top: VR pages (their numbers) and, below them, the menus outside the VR pages that they
// were entered from (outsidePlace: the main menu's Options, Advanced Settings or Select Campaign rows, a
// corner button over any menu), and Ironwail's Levels entered from a VR page (the corner's Levels). Back
// pops the page shown and goes to the place under it, the cursor where it was left (each page's and menu's own). A
// place already on the stack is gone back to rather than added again (no loops). Nothing under the page: up the menus'
// tree (homeOf). A Search result's page goes back up the tree, not to Search (openEntry).
struct NavStack
{
    static constexpr int capacity = 48;
    int                  places[capacity]{};
    int                  count{0};
};

// Where a page was left: its selected row, found again by its label when the page is built anew (its
// rows changed: another weapon's offsets, a choice showing more settings or fewer) and at the next
// start (vr_menu_positions), and the line of the view it was on (the scroll).
struct RowAnchor
{
    bool       valid{false};
    za::String section; // the header above it ("": none)
    za::String label;
    int        index{0}; // where it was: of the rows alike, the nearest is taken
    int        line{0};  // its line in the view (the cursor less the scroll)
};

// The help box's lines on the page shown: its rows' longest help, wrapped (helpMinLines to helpMaxLines). Worked out
// again when the page, its rows or the line's width change, not every frame.
struct HelpBox
{
    int page{-1};
    int build{-1};
    int columns{0};
    int lines{helpMinLines};
};

// A VR page's rows' leftmost text (menu x), for the corner's buttons (menu::contentLeft). Kept per page and build.
struct RowsLeft
{
    int page{-1};
    int build{-1};
    int left{0};
};

// A slider stepped by the keys held (stepSlider).
struct SliderHold
{
    const cvar_t* endCvar      = nullptr; // stopped at a bar's end: which, which way, since when
    int           endDir       = 0;
    double        endSince     = 0.0;
    double        outsideSince = 0.0; // held past the ends since
};

// A drop-down list open (a choice row's choices next to it: "Drop-down lists" below).
struct DropDown
{
    bool          open{false};
    int           page{-1};
    int           row{-1};       // the row's index in the page's list
    const cvar_t* cvar{nullptr}; // its setting and how many choices it had (a rebuilt page checked against them)
    int           count{0};
    int           hover{0};  // the choice highlighted
    int           scroll{0}; // the first choice shown
    bool          scrollGrab{false};
    // Laid out as it opened: the inside's left, width and top (menu coordinates), its rows, its width in
    // characters (M_DrawTextBox), the longest label's.
    int x{0}, width{0}, top{0}, rows{0}, chars{0}, labelChars{0};
};

// The colour pop-up open (a colour row's picker, larger, with OK and Cancel: vr_menu_colourpop.inc).
struct ColourPop
{
    static constexpr int most = 3;
    bool                 open{false};
    int                  page{-1};
    const cvar_t*        opener{nullptr}; // the row's setting it opened from
    const char*          title{nullptr};  // the colour's row's label (its title: "Glove Colour")
    int                  count{0};
    Item                 channels[most]; // the colour's settings, a strip each (the row's and the others of its colour)
    za::String           before[most];   // their values as it opened (Cancel puts them back)
    glm::vec3            beforeColour{0.f};
    int                  focus{0};                // a strip (0..count - 1), OK (count) or Cancel (count + 1)
    int                  grab{-1};                // the strip the mouse or the laser drags
    int                  x{0}, top{0}, height{0}; // laid out as it opened (menu coordinates; its width: popWidth)
};

// The help shown, and since when (its pages turn from the first; a new text starts over).
struct HelpPaging
{
    za::U32 hash{0};
    double  since{0.0};
    int     shown{-1}; // the page of it shown (for the developer line when it turns)
};

// Where VR_Menu_Draw last noted the page to be (vr_menu_positions is written on a change only).
struct NotedPlace
{
    int page = -1, cursor = -1, scroll = -1, build = -1;
};

struct NameEdit
{
    static constexpr int  limit = 15; // Host_Name_f and the original Setup fields
    const char*           var{nullptr};
    za::String            text;
    textedit::StringField edit;
};

struct MenuInstance
{
    NameEdit nameEdit;
    int      page{PageMain}; // the page shown
    NavStack nav;
    bool     navReturning{false}; // leaving the VR pages by Back for an outside menu (VR_NavEntered: not a new way in)
    int      navJumpPending{-1};  // the outside menu a jump (VR_NavJump) is opening

    int cursors[pageCount]{}; // each page's selected row
    int scrolls[pageCount]{}; // and its first row shown
    // The row a Search result landed on (openEntry; archive/ROUND25.md, "campvis"): flashed for vr_menu_flash_time from
    // `flashStart` (realtime), the page scrolled to centre it until the row is fully open (its section unfolded).
    int       flashPage{-1};
    int       flashRow{-1};
    double    flashStart{0.0};
    bool      flashCentre{false};
    RowAnchor leftAnchors[pageCount]; // each page's position as last shown (invalid: at the top)
    int       visits[pageCount]{};    // when each page was last shown (a count; 0: not since the start)
    int       visitCount{0};

    bool  sliderGrab{false}; // a slider follows the mouse while its button is held
    float sliderGrabHold{
        -1.f}; // grabbed on a thumb pinned at an end (a value past it): where, kept until the mouse moves off
    // The row grabbed (grabbedSlider: the drag lets go when the cursor, the page or the row is no longer that slider).
    int           sliderGrabPage{-1};
    int           sliderGrabRow{-1};
    const cvar_t* sliderGrabCvar{nullptr};
    int           sliderGrabArg{-1};
    bool          scrollGrab{false}; // the scrollbar likewise
    SliderHold    sliderHold;        // (stepSlider: the menu's keys)
    DropDown      dropDown;
    ColourPop     colourPop;
    HelpBox       helpBox;
    HelpPaging    helpPaging;
    RowsLeft      rowsLeft;
    int           scrollbarX{midPos + 188}; // where the scrollbar was drawn
    // Smooth scrolling (vr_menu_smooth_scroll; scrollLag): the rows drawn this far (menu pixels) from where the scroll
    // puts them, closing on 0; the page, its build and its scroll when last drawn, and when.
    float  scrollLag{0.f};
    int    lagPage{-1}, lagBuild{-1}, lagScroll{0};
    double lagStepped{0.0};

    int    resetArmedPage{-1}; // Reset This Page pressed once (the footer), on that page, then
    double resetArmedTime{0.0};
    bool   resetAllArmed{false}; // Reset All to Defaults pressed once: Press Again to Reset All
    double resetAllArmedTime{0.0};

    int bodyCloneLatch{-1}; // the page a row tweaking the body was chosen on (bodyClonePage), while it stays shown
    NotedPlace notedPlace;

    // Several panels (MULTI_MENU.md, stage 3). Quake's menu state and the menus' mouse are Quake's globals (m_state,
    // m_mousex/y), the current instance's: the others keep theirs here (selectInstance swaps them).
    bool   open{false};        // (the first: unused, open while the menu is)
    int    quakeState{m_none}; // m_state while not current (the others: m_vr, or m_confirm over a VR page)
    float  mouseX{-1000.f}, mouseY{-1000.f};
    int    barsHovered{0};  // a map's panel: the scrollbars under its pointer (scrollbarsHovered), for worldLook
    int    refusedPage{-1}; // a page for one panel at a time refused here (another panel shows it), and when: its title
    double refusedTime{0.0}; // says so for a moment
    int    refusedBy{-1};
    float drawnValue{0.f}; // the selected row's value as last drawn, and when (vr_menu_panels: the panels kept in step)
    int   drawnFrame{-1};
    int   button{0}; // a button row's button picked (Item::buttons; kept from item to item: Pass, Pass, Pass...)
};

MenuInstance menuInstances[menu::instanceSlots];
int          currentMenu = 0;
int instanceDrawDepth = 0; // M_Draw's nesting (a dialog draws the menu under it again): only the outermost picks the panel
int drawnInstance = -1;    // drawing a panel's own canvas (menu::drawInstance): M_Draw draws that one

// The world panels' page as drawn last (menu::worldDraw): each row's extent in menu coordinates (its label's start to
// its value's end, the selection bar's margins included; its top and bottom), so a panel centres what its page shows
// (menu::worldContent; his words 2026-12-01: "ensure the contents of the menus are properly centered").
struct WorldRows
{
    static constexpr int most = 96;
    int                  count{0};
    float                box[most][4]{}; // x0 y0 x1 y1
    // The boxes centred on the others (the page name's, the sections' headers': panelstudio): not part of their middle
    // (menu::worldDraw), but part of the panel's view (a header left out of it was cut off the panel).
    bool centred[most]{};
};
float worldCentreX = 160.f; // seat-shared: the world panel drawn within one render. The middle of the world panel's
                            // rows as last drawn (a section title centres on it)
// Each world panel's rows' middle, as last drawn:
float worldCentres[menu::worldInstances]{160.f, 160.f, 160.f, 160.f, 160.f, 160.f, 160.f, 160.f, 160.f, 160.f, 160.f,
                                         160.f, 160.f, 160.f, 160.f, 160.f, 160.f, 160.f, 160.f, 160.f, 160.f, 160.f,
                                         160.f, 160.f, 160.f, 160.f, 160.f, 160.f, 160.f, 160.f, 160.f, 160.f}; // seat-shared: rows
struct WorldName
{
    bool  set{false};
    float box[4]{}; // x, y, letters' size, the rows' top (menu::worldNameBox)
};
WorldName worldNames[menu::worldInstances]; // seat-shared: each world panel's page name as last drawn
WorldRows worldRows; // seat-shared: the world menu instance's drawing, done and read within one panel's render

// Each world panel's part shown (menu::worldView; menu coordinates x0 y0 x1 y1): a drop-down opened there is kept inside it.
struct WorldView
{
    bool  set{false};
    float box[4]{};
};
WorldView worldViews[menu::worldInstances]; // seat-shared: the map's panels (vr_worldui.cpp)
int worldHeights[menu::worldInstances]{}; // seat-shared: each world panel's own menu height (menu::worldHeight), 0: the menu's

[[nodiscard]] bool worldPanelShown()
{
    return menu::isWorldInstance(currentMenu);
}

void noteWorldRow(float x0, float x1, float y0, float y1, bool centred = false)
{
    if (!menu::isWorldInstance(drawnInstance) || worldRows.count >= WorldRows::most)
    {
        return;
    }
    worldRows.centred[worldRows.count] = centred;
    float* b                           = worldRows.box[worldRows.count++];
    b[0]                               = x0;
    b[1]                               = y0;
    b[2]                               = x1;
    b[3]                               = y1;
}

[[nodiscard]] MenuInstance& ui()
{
    return menuInstances[currentMenu];
}

const char* nameVar(int host)
{
    return host ? "hostname" : "_cl_name";
}

void beginNameEdit(int host)
{
    NameEdit& field = ui().nameEdit;
    field           = {};
    field.var       = nameVar(host);
    field.text      = za::String{Cvar_VariableString(field.var)};
}

Item multiplayerName(bool host)
{
    Item item{Item::Action, host ? "Hostname" : "Your Name"};
    item.actionArg = beginNameEdit;
    item.arg       = host;
    return item.bothModes().help(host ? "The name of the game you host. Enter saves the edit, Escape cancels it."
                                      : "Your name in multiplayer. Enter saves the edit, Escape cancels it.");
}

// While editing, letters and the editor's shortcuts go to this field before the page filter.
bool nameEditKey(int key)
{
    NameEdit& field = ui().nameEdit;
    if (!field.var)
        return false;
    if (key == K_ESCAPE || key == K_BBUTTON || key == K_MOUSE2 || key == K_MOUSE4)
    {
        field = {};
        return true;
    }
    if (key == K_MOUSE1 && textedit::mouseDown(field.text, field.edit, NameEdit::limit, m_mousex, m_mousey))
        return true;
    const bool enter = key == K_ENTER || key == K_KP_ENTER || key == K_ABUTTON;
    if (!enter && key != K_MOUSE1 && key != K_UPARROW && key != K_DOWNARROW && key != K_MWHEELUP && key != K_MWHEELDOWN)
    {
        textedit::key(field.text, field.edit, NameEdit::limit, key, true);
        return true;
    }
    if (field.text != Cvar_VariableString(field.var))
    {
        if (!strcmp(field.var, "hostname"))
            Cvar_Set(field.var, field.text.cStr());
        else
            Cbuf_AddText(va("name %s\n", Cmd_Quote(field.text.cStr()))); // also forward to the connected server
    }
    field = {};
    return enter;
}

// Whether a page refused here (another panel shows it: showPage) is being said, a moment, under the breadcrumb trail.
[[nodiscard]] bool refusedNoteShown()
{
    return ui().refusedPage >= 0 && realtime - ui().refusedTime < 2.5;
}

// Whether Reset All to Defaults was pressed once (the row reads Press Again to Reset All).
[[nodiscard]] bool resetAllIsArmed()
{
    return ui().resetAllArmed;
}

// ----------------------------------------------------------------------------
// Wrappers (Options' own rows over other settings, vr_cvars.inc vr_menu_*): Turning Mode, Move Towards, Item Pickup
// Mode and the one mirrored hand calibration. Their cvars aren't saved: each is shown as the settings it stands for are
// now (syncWrappers, as the pages are built and drawn) and, set, sets them (onWrapperSet). Their defaults are those
// settings' defaults, so Reset This Page and Reset All reset them too.
// ----------------------------------------------------------------------------

bool  wrapperBusy     = false; // a wrapper shown (syncWrappers): not a choice made
float lastSnapAngle   = 45.f;  // Turning Mode: Snap goes back to the angle last used (45 at first)
float lastAutocollect = 1.f;   // Item Pickup Mode: Auto-Collect goes back to its kind last used (2: backpacks too)
int   mainPageSnap    = -1;    // Options built with snap turning (Snap Angle shown) or smooth (Turn Speed shown)

// One hand-calibration row: the main hand's setting, the off hand's (nullptr: vr_handcal_off_mirror mirrors it) and
// how the off hand's goes (-1: the other way, mirrored).
struct HandWrapper
{
    cvar_t* wrapper;
    cvar_t* main;
    cvar_t* off;
    float   offSign;
};

constexpr HandWrapper handWrappers[] = {
    {&vr_menu_hands_x, &vr_handcal_x, nullptr, 1.f},
    {&vr_menu_hands_y, &vr_handcal_y, nullptr, 1.f},
    {&vr_menu_hands_z, &vr_handcal_z, nullptr, 1.f},
    {&vr_menu_hands_pitch, &vr_gunangle, &vr_offhandpitch, 1.f},
    {&vr_menu_hands_yaw, &vr_gunyaw, &vr_offhandyaw, -1.f},
    {&vr_menu_hands_roll, &vr_handcal_roll, nullptr, 1.f},
};

[[nodiscard]] float defaultOf(const cvar_t& var)
{
    return var.default_string ? static_cast<float>(Q_atof(var.default_string)) : 0.f;
}

// One Holster Calibration row (Options): a pair of holsters' offset (one setting for both, the left one mirrored)
// from its default, `sign` -1 for Inward (the offsets' Y is outward).
struct HolsterWrapper
{
    cvar_t* wrapper;
    cvar_t* offset;
    float   sign;
};

constexpr HolsterWrapper holsterWrappers[] = {
    {&vr_menu_holster_hip_x, &vr_hip_offset_x, 1.f},
    {&vr_menu_holster_hip_y, &vr_hip_offset_y, -1.f},
    {&vr_menu_holster_hip_z, &vr_hip_offset_z, 1.f},
    {&vr_menu_holster_chest_x, &vr_upper_holster_offset_x, 1.f},
    {&vr_menu_holster_chest_y, &vr_upper_holster_offset_y, -1.f},
    {&vr_menu_holster_chest_z, &vr_upper_holster_offset_z, 1.f},
    {&vr_menu_holster_back_x, &vr_shoulder_holster_offset_x, 1.f},
    {&vr_menu_holster_back_y, &vr_shoulder_holster_offset_y, -1.f},
    {&vr_menu_holster_back_z, &vr_shoulder_holster_offset_z, 1.f},
    {&vr_menu_holster_pouch_x, &vr_ammo_pouch_x, 1.f},
    {&vr_menu_holster_pouch_y, &vr_ammo_pouch_y, 1.f},
    {&vr_menu_holster_pouch_z, &vr_ammo_pouch_z, 1.f},
};

[[nodiscard]] bool wrapperCvar(const cvar_t& var)
{
    if (&var == &vr_menu_turning || &var == &vr_menu_move_towards || &var == &vr_menu_pickup_mode ||
        &var == &vr_menu_flat_crosshair || &var == &vr_menu_mic_device || &var == &vr_menu_desk_audio)
    {
        return true;
    }
    for (const HandWrapper& w : handWrappers)
    {
        if (&var == w.wrapper)
        {
            return true;
        }
    }
    for (const HolsterWrapper& w : holsterWrappers)
    {
        if (&var == w.wrapper)
        {
            return true;
        }
    }
    return &var == &vr_menu_bullettime;
}

void showWrapper(cvar_t& var, float value)
{
    if (za::fabs(var.value - value) > 1e-4f)
    {
        Cvar_SetValueQuick(&var, value);
    }
}

// Bullet Time's Activation (vr_menu_bullettime) as the settings it stands for are now.
[[nodiscard]] float bulletTimeActivation()
{
    if (vr_bullettime_enabled.value == 0.f)
    {
        return 3.f;
    }
    const int trigger = static_cast<int>(vr_bullettime_trigger.value);
    if (trigger == 1 || trigger == 2)
    {
        return static_cast<float>(trigger);
    }
    return vr_bullettime_tap.value != 0.f ? 0.f : 6.f;
}

// Its choices: the three, and the settings' own combination where it is none of them (shown, not offered otherwise).
[[nodiscard]] za::Vector<Choice> bulletTimeChoices()
{
    za::Vector<Choice> out{{0.f, "Wrist Gadget"}, {1.f, "Left Thumbstick Press"}, {2.f, "Right Thumbstick Press"}};
    switch (static_cast<int>(bulletTimeActivation()))
    {
        case 3:
            out.pushBack({3.f, "Off"});
            break;
        case 6:
            out.pushBack({6.f, "Wrist Gadget (screen tap off)"});
            break;
        default:
            break;
    }
    return out;
}

void syncWrappers()
{
    wrapperBusy = true;
    if (vr_snap_turn.value > 0.f)
    {
        lastSnapAngle = vr_snap_turn.value;
    }
    // Turning Mode: Smooth, Snap, Off (vr_enable_joystick_turn 0: the stick never turns you).
    showWrapper(vr_menu_turning, vr_enable_joystick_turn.value == 0.f ? 2.f : vr_snap_turn.value > 0.f ? 1.f : 0.f);
    const int mode = static_cast<int>(vr_movement_mode.value);
    showWrapper(vr_menu_move_towards,
                mode >= 1 && mode <= 4          ? static_cast<float>(mode)
                : hands::moveHand() == HAND_OFF ? 2.f
                                                : 3.f);
    for (const HandWrapper& w : handWrappers)
    {
        showWrapper(*w.wrapper, za::round((w.main->value - defaultOf(*w.main)) * 100.f) / 100.f);
    }
    for (const HolsterWrapper& w : holsterWrappers)
    {
        showWrapper(*w.wrapper, za::round(w.sign * (w.offset->value - defaultOf(*w.offset)) * 100.f) / 100.f);
    }
    showWrapper(vr_menu_bullettime, bulletTimeActivation());
    if (vr_carry_autocollect.value != 0.f)
    {
        lastAutocollect = vr_carry_autocollect.value >= 2.f ? 2.f : 1.f;
    }
    showWrapper(vr_menu_pickup_mode, vr_carry.value == 0.f ? 2.f : vr_carry_autocollect.value != 0.f ? 1.f : 0.f);
    wrapperBusy = false;
}

// Grass (grassmenu, his words 2026-12-04: "turn 'Grass Quality' into a combobox between Off, Low, Medium, High"): Off
// while vr_grass is 0, else Low, Medium or High by vr_grass_quality. Shown on Display and Graphics and on Advanced
// Settings > Graphics (items(): every page, as it is built and drawn; a preset or the console may have set either).
void syncSharedWrappers()
{
    const bool wasBusy = wrapperBusy;
    wrapperBusy        = true;
    bool classic = true, enhanced = true;
    for (const CoopRule& rule : coopRules)
    {
        classic &= rule.var->value == rule.classic;
        enhanced &= rule.var->value == rule.enhanced;
    }
    showWrapper(vr_menu_coop_preset, classic ? 0.f : enhanced ? 1.f : 2.f);
    // Keep Options, the tutorial and the advanced Crosshair page in sync.
    showWrapper(vr_menu_flat_crosshair,
                vr_flat_xhair.value != 0.f ? (vr_flat_xhair_static.value ? 3.f : 0.f)
                : crosshair.value > 0.f    ? 1.f
                                           : 2.f);
    const float level = CLAMP(0.f, za::round(vr_grass_quality.value), 2.f);
    showWrapper(vr_menu_grass, vr_grass.value == 0.f ? 0.f : 1.f + level);
    // Player Markers (menuopts, his words 2026-12-05: "Merge "player markers" and "players behind walls" into a single
    // combobox (off/dimmed markers/edge arrow)"): Off while vr_coop_markers is 0, else by vr_coop_markers_hidden. Read
    // in the current seat's scope: the cvars are each player's own (QVR_OWN).
    showWrapper(vr_menu_coop_markers,
                vr_coop_markers.value == 0.f          ? 0.f
                : vr_coop_markers_hidden.value != 0.f ? 1.f
                                                      : 2.f);
    wrapperBusy = wasBusy;
}

// Voice Chat's Microphone (vr_menu_mic_device) as vr_note_device is now: the device it names in voicechat's list (voicemic).
void showVoiceDevice()
{
    wrapperBusy = true;
    showWrapper(vr_menu_mic_device, static_cast<float>(voicechat::deviceChosen()));
    wrapperBusy = false;
}

void onWrapperSet(cvar_t* var)
{
    if (wrapperBusy)
    {
        return;
    }
    wrapperBusy = true;
    if (var == &vr_menu_turning)
    {
        Cvar_SetValueQuick(&vr_enable_joystick_turn, var->value == 2.f ? 0.f : 1.f);
        if (var->value != 2.f) // (Off leaves the snap angle as it is: back to Smooth or Snap, it is as it was)
        {
            Cvar_SetValueQuick(&vr_snap_turn, var->value != 0.f ? lastSnapAngle : 0.f);
        }
    }
    else if (var == &vr_menu_move_towards)
    {
        Cvar_SetValueQuick(&vr_movement_mode, CLAMP(1.f, var->value, 4.f));
    }
    else if (var == &vr_menu_flat_crosshair)
    {
        const int  v     = static_cast<int>(var->value);
        const bool visor = v == 0 || v == 3;
        Cvar_SetValueQuick(&vr_flat_xhair, visor ? 1.f : 0.f);
        if (visor)
            Cvar_SetValueQuick(&vr_flat_xhair_static, v == 3 ? 1.f : 0.f);
        if (!visor) // (Visor leaves Quake's crosshair as it is: drawn only with the visor's off)
        {
            Cvar_SetValueQuick(&crosshair, v == 1 ? 1.f : 0.f);
        }
    }
    for (const HandWrapper& w : handWrappers)
    {
        if (var != w.wrapper)
        {
            continue;
        }
        Cvar_SetValueQuick(w.main, defaultOf(*w.main) + var->value);
        if (w.off)
        {
            Cvar_SetValueQuick(w.off, defaultOf(*w.off) + w.offSign * var->value);
        }
        else if (vr_handcal_off_mirror.ofThisSeat() == 0.f)
        {
            Cvar_SetValueQuick(&vr_handcal_off_mirror, 1.f); // one set for both hands: the off hand mirrors the main one
        }
    }
    for (const HolsterWrapper& w : holsterWrappers)
    {
        if (var == w.wrapper)
        {
            Cvar_SetValueQuick(w.offset, defaultOf(*w.offset) + w.sign * var->value);
        }
    }
    if (var == &vr_menu_bullettime)
    {
        // A stick: its press alone (the gadget's screen tap does nothing then, as Combat > Bullet Time's Trigger).
        // The gadget: its screen tap. A config's own combination (the tap off): as it was.
        const int choice = static_cast<int>(var->value);
        Cvar_SetValueQuick(&vr_bullettime_enabled, choice == 3 ? 0.f : 1.f);
        if (choice != 3)
        {
            Cvar_SetValueQuick(&vr_bullettime_trigger, choice == 1 || choice == 2 ? static_cast<float>(choice) : 0.f);
        }
        if (choice == 0)
        {
            Cvar_SetValueQuick(&vr_bullettime_tap, 1.f);
        }
    }
    if (var == &vr_menu_desk_audio && static_cast<int>(var->value) != deskaudio::deviceChosen())
    {
        deskaudio::chooseDevice(
            static_cast<int>(var->value)); // (kept by its name: vr_coop_flatseat_audio; one not plugged in kept)
    }
    if (var == &vr_menu_mic_device)
    {
        voicechat::chooseDevice(static_cast<int>(var->value)); // (kept by its name: vr_note_device)
    }
    if (var == &vr_menu_grass)
    {
        // Off leaves the quality as it is (back on, the grass is as it was); Low, Medium, High: on, at that quality.
        const int choice = static_cast<int>(CLAMP(0.f, var->value, 3.f));
        Cvar_SetValueQuick(&vr_grass, choice == 0 ? 0.f : 1.f);
        if (choice != 0)
        {
            Cvar_SetValueQuick(&vr_grass_quality, static_cast<float>(choice - 1));
        }
    }
    if (var == &vr_menu_coop_preset && !serverrules::lockedBecause() && var->value < 2.f)
    {
        const bool classic = var->value == 0.f;
        for (const CoopRule& rule : coopRules)
            Cvar_SetValueQuick(rule.var, classic ? rule.classic : rule.enhanced);
    }
    if (var == &vr_menu_coop_markers)
    {
        // Off leaves Behind Walls as it is (back on, as it was); Dimmed Markers, Edge Arrow: on, that way.
        const int choice = static_cast<int>(CLAMP(0.f, var->value, 2.f));
        Cvar_SetValueQuick(&vr_coop_markers, choice == 0 ? 0.f : 1.f);
        if (choice != 0)
        {
            Cvar_SetValueQuick(&vr_coop_markers_hidden, choice == 1 ? 1.f : 0.f);
        }
    }
    if (var == &vr_menu_pickup_mode)
    {
        // Immersive and Auto-Collect carry boxes (Auto-Collect's kind: ammo and health, or backpacks too, as Backpacks
        // Too last had it); Vanilla leaves Auto-Collect as it is (no effect without carrying).
        const int mode = static_cast<int>(var->value);
        Cvar_SetValueQuick(&vr_carry, mode == 2 ? 0.f : 1.f);
        if (mode != 2)
        {
            Cvar_SetValueQuick(&vr_carry_autocollect, mode == 1 ? lastAutocollect : 0.f);
        }
    }
    wrapperBusy = false;
}

// Reset Hand Offsets: both hands' calibration (moves, turns, the off hand mirrored or its own) back to the shipped one.
void resetHandOffsets()
{
    for (cvar_t* var :
         za::InitializerList<cvar_t*>{&vr_handcal_x,
                                      &vr_handcal_y,
                                      &vr_handcal_z,
                                      &vr_handcal_roll,
                                      &vr_handcal_off_mirror,
                                      &vr_handcal_off_x,
                                      &vr_handcal_off_y,
                                      &vr_handcal_off_z,
                                      &vr_handcal_off_roll,
                                      &vr_gunangle,
                                      &vr_gunyaw,
                                      &vr_offhandpitch,
                                      &vr_offhandyaw})
    {
        Cvar_SetQuick(var, var->default_string);
    }
}

// Randomize (Player Appearance; vr_appearance_random [seed], bindable): every look on the page (trailerflat): skin
// tone, gloves (kind, colour, thickness, worn paint, Quake-style texels, relief), nails, the body shape (all four), the
// hands' shape, the voice (its pitch and formants with the feminine one), bracers, armour plates, pauldrons (style,
// size), clothes in your colour and the colour (kept in deathmatch: the team). Not the head (Detailed Head needs a
// restart), the vest's shoulders, Motion or the ghost hands (VR's aids, not looks).
// Weights: skin deep / brown / tan / light 25 each; gloves none 50 / fingerless 25 / full 25; nails on 50; feminine 50,
// masculine 50 (lean 10, athletic 27, brawny 13), the hands and the voice always the body's (his words 2026-12-21); the
// colours below are picked by percent. What the other players see of you (the calibration's fields, mpavatar) is sent
// by itself on the change. (The engine's rand() is never seeded, so the first press of every session would repeat: this
// has its own xorshift state, seeded once from the real clock; in the tests a fixed seed: vr_appearance_random <seed>.)
za::U32 randomState{0};

[[nodiscard]] za::U32 randomNext()
{
    if (randomState == 0)
    {
        randomState = static_cast<za::U32>(Sys_DoubleTime() * 1000000.0) | 1u;
    }
    return vrand::xorshift32(randomState);
}

[[nodiscard]] float randomRange(float lo, float hi)
{
    return lo + (hi - lo) * (static_cast<float>(randomNext() % 10001) / 10000.f);
}

[[nodiscard]] int randomPercent()
{
    return static_cast<int>(randomNext() % 100);
}

void randomAppearance()
{
    // Skin tone: deep, brown, tan or light, a quarter each (the painted skin, 0, is itself light: rolls centred on it
    // were nearly always light).
    const int   k    = randomPercent();
    const float tone = k < 25   ? randomRange(-0.95f, -0.8f)
                       : k < 50 ? randomRange(-0.8f, -0.55f)
                       : k < 75 ? randomRange(-0.55f, -0.25f)
                                : randomRange(-0.25f, 0.5f);
    Cvar_SetValueQuick(&vr_skin_tone, ZA_MATH_ROUNDF(tone * 100.f) / 100.f);

    const int g      = randomPercent();
    const int gloves = g < 50 ? 0 : (g < 75 ? 1 : 2);
    Cvar_SetValueQuick(&vr_gloves, static_cast<float>(gloves));
    const int c = randomPercent(); // leather: 55 brown/tan, 15 black/grey, 22 muted any hue, 8 bright
    float     h = randomRange(0.f, 360.f);
    float     s;
    float     l;
    if (c < 55)
    {
        h = randomRange(15.f, 40.f);
        s = randomRange(0.25f, 0.6f);
        l = randomRange(0.12f, 0.42f);
    }
    else if (c < 70)
    {
        s = randomRange(0.f, 0.12f);
        l = randomRange(0.05f, 0.2f);
    }
    else if (c < 92)
    {
        s = randomRange(0.15f, 0.45f);
        l = randomRange(0.15f, 0.35f);
    }
    else
    {
        s = randomRange(0.6f, 0.9f);
        l = randomRange(0.3f, 0.5f);
    }
    Cvar_SetValueQuick(&vr_glove_hue, ZA_MATH_ROUNDF(h));
    Cvar_SetValueQuick(&vr_glove_saturation, ZA_MATH_ROUNDF(s * 100.f) / 100.f);
    Cvar_SetValueQuick(&vr_glove_lightness, ZA_MATH_ROUNDF(l * 100.f) / 100.f);

    const bool nails = randomPercent() < 50;
    Cvar_SetValueQuick(&vr_nails, nails ? 1.f : 0.f);
    if (nails)
    {
        const int n = randomPercent(); // polish: 35 reds, 20 pinks, 20 nudes, 13 black, 12 vivid any hue
        h           = randomRange(0.f, 360.f);
        if (n < 35)
        {
            h = ZA_MATH_FMODF(randomRange(347.f, 370.f), 360.f);
            s = randomRange(0.7f, 0.95f);
            l = randomRange(0.28f, 0.42f);
        }
        else if (n < 55)
        {
            h = randomRange(320.f, 345.f);
            s = randomRange(0.5f, 0.9f);
            l = randomRange(0.5f, 0.72f);
        }
        else if (n < 75)
        {
            h = randomRange(10.f, 30.f);
            s = randomRange(0.25f, 0.5f);
            l = randomRange(0.6f, 0.8f);
        }
        else if (n < 88)
        {
            s = randomRange(0.f, 0.15f);
            l = randomRange(0.04f, 0.14f);
        }
        else
        {
            s = randomRange(0.7f, 1.f);
            l = randomRange(0.35f, 0.55f);
        }
        Cvar_SetValueQuick(&vr_nail_hue, ZA_MATH_ROUNDF(h));
        Cvar_SetValueQuick(&vr_nail_saturation, ZA_MATH_ROUNDF(s * 100.f) / 100.f);
        Cvar_SetValueQuick(&vr_nail_lightness, ZA_MATH_ROUNDF(l * 100.f) / 100.f);
        Cvar_SetValueQuick(&vr_nail_gloss, ZA_MATH_ROUNDF(randomRange(0.3f, 1.f) * 100.f) / 100.f);
    }

    // The body shape (vr_body_build): feminine half the time, else lean, athletic or brawny (athletic the likeliest).
    // The hands (vr_hand_shape) and the voice (vr_voice) always match it (his words 2026-12-21).
    const int  b        = randomPercent();
    const bool feminine = b < 50;
    const int  newShape = feminine ? 3 : (b < 60 ? 0 : (b < 87 ? 1 : 2));
    Cvar_SetValueQuick(&vr_body_build, static_cast<float>(newShape));
    Cvar_SetValueQuick(&vr_hand_shape, feminine ? 1.f : 0.f);
    Cvar_SetValueQuick(&vr_voice, feminine ? 1.f : 0.f);
    Con_Printf("Randomized: body shape %d, %s hands\n", newShape, feminine ? "feminine" : "masculine");
    if (feminine) // (its pitch and formants: round the shipped 4.5 and 17, on the sliders' steps)
    {
        Cvar_SetValueQuick(&vr_voice_pitch, ZA_MATH_ROUNDF(randomRange(3.5f, 6.f) * 2.f) / 2.f);
        Cvar_SetValueQuick(&vr_voice_formant, ZA_MATH_ROUNDF(randomRange(12.f, 22.f)));
    }
    Con_Printf("Randomized: %s voice (pitch +%.1f, formants +%.0f%%)\n",
               feminine ? "feminine" : "masculine",
               vr_voice_pitch.value,
               vr_voice_formant.value);

    // trailerflat: the rest of Player Appearance. The gloves' leather (when worn): thickness, worn paint, Quake-style
    // texels, relief; the forearms (bracers or bare); the armour's look (plates, pauldrons: on, style, size); the
    // clothes in your colour, and the colour itself (not in deathmatch: it is your team there).
    if (gloves != 0)
    {
        Cvar_SetValueQuick(&vr_glove_thickness, ZA_MATH_ROUNDF(randomRange(1.f, 3.25f) * 4.f) / 4.f);
        const bool worn = randomPercent() < 80;
        Cvar_SetValueQuick(&vr_glove_paint, worn ? 1.f : 0.f);
        Cvar_SetValueQuick(&vr_glove_retro, randomPercent() < 70 ? 1.f : 0.f);
        Cvar_SetValueQuick(&vr_glove_relief, worn ? ZA_MATH_ROUNDF(randomRange(0.8f, 1.6f) * 10.f) / 10.f : 1.25f);
    }
    Cvar_SetValueQuick(&vr_body_bracers, randomPercent() < 50 ? 1.f : 0.f);
    Cvar_SetValueQuick(&vr_player_plates, randomPercent() < 75 ? 1.f : 0.f);
    const bool pauldrons = randomPercent() < 70;
    Cvar_SetValueQuick(&vr_body_pauldrons, pauldrons ? 1.f : 0.f);
    if (pauldrons)
    {
        const int p = randomPercent(); // 40 leather, 40 the armour's colour, 20 steel
        Cvar_SetValueQuick(&vr_body_pauldron_style, p < 40 ? 0.f : (p < 80 ? 1.f : 2.f));
        Cvar_SetValueQuick(&vr_body_pauldron_size, ZA_MATH_ROUNDF(randomRange(0.85f, 1.2f) * 20.f) / 20.f);
    }
    Cvar_SetValueQuick(&vr_player_clothes_colour, randomPercent() < 70 ? 1.f : 0.f);
    const bool deathmatch = menuserver::deathmatchGame();
    if (!deathmatch)
    {
        // Any hue, rich and mid-light (a marker, a name and clothes that read at a glance).
        Cvar_SetValueQuick(&vr_player_hue, ZA_MATH_ROUNDF(randomRange(0.f, 359.f)));
        Cvar_SetValueQuick(&vr_player_saturation, ZA_MATH_ROUNDF(randomRange(0.7f, 1.1f) * 100.f) / 100.f);
        Cvar_SetValueQuick(&vr_player_lightness, ZA_MATH_ROUNDF(randomRange(0.4f, 0.6f) * 100.f) / 100.f);
    }
    Con_Printf(
        "Randomized: bracers %s, plates %s, pauldrons %s (style %.0f size %.2f), clothes in colour %s, colour %s "
        "(hue %.0f sat %.2f light %.2f), glove thickness %.2f paint %.0f retro %.0f relief %.1f\n",
        vr_body_bracers.value != 0.f ? "on" : "off",
        vr_player_plates.ofThisSeat() != 0.f ? "on" : "off",
        pauldrons ? "on" : "off",
        vr_body_pauldron_style.value,
        vr_body_pauldron_size.value,
        vr_player_clothes_colour.value != 0.f ? "on" : "off",
        deathmatch ? "kept (deathmatch)" : "new",
        vr_player_hue.value,
        vr_player_saturation.value,
        vr_player_lightness.value,
        vr_glove_thickness.value,
        vr_glove_paint.value,
        vr_glove_retro.value,
        vr_glove_relief.value);
    static constexpr const char* glovesName[] = {"no gloves", "fingerless gloves", "full gloves"};
    Con_Printf(
        "Randomized: skin tone %.2f, %s (hue %.0f sat %.2f light %.2f), nails %s (hue %.0f sat %.2f light %.2f "
        "gloss %.2f), %s hands\n",
        vr_skin_tone.value,
        glovesName[gloves],
        vr_glove_hue.value,
        vr_glove_saturation.value,
        vr_glove_lightness.value,
        nails ? "on" : "off",
        vr_nail_hue.value,
        vr_nail_saturation.value,
        vr_nail_lightness.value,
        vr_nail_gloss.value,
        feminine ? "feminine" : "standard");
}

// Holster Setup (drag and drop): the holsters placed by hand (vr_holstersetup.cpp), this page reopened on leaving.
void holsterSetupStart()
{
    holstersetup::start(qvr::menu::currentPage());
}

// Reset Holsters: every pair of holsters back to its shipped place (Holster Calibration).
void resetHolsters()
{
    for (const HolsterWrapper& w : holsterWrappers)
    {
        Cvar_SetQuick(w.offset, w.offset->default_string);
    }
}

// Reset All to Defaults keeps the config's bookkeeping (its versions, the tips seen, VR Calibration pending, where the
// pages were left, Menu Detail), VR on or off and its runtime, and what was measured or fitted to the player rather than
// chosen (Vittorio, 2026-10-07): the height and the floor (Height Calibration), Body Calibration's measurements, its
// seated flag and Undo (vr_bodycal_*, its preview excepted) and the tweaks on them (vr_body_tweak_*), the body's
// proportions (arm length, eyes over the neck, torso back), and both hands' calibration (vr_handcal_*, the hands'
// pitch and yaw: Reset Hand Offsets resets those). The world's scale is a choice: reset.
[[nodiscard]] bool keptOnResetAll(const cvar_t& var)
{
    const za::SizeT n = ZA_STRLEN(var.name);
    if (n > 8 && !ZA_STRCMP(var.name + n - 8, "_version"))
    {
        return true;
    }
    if ((!q_strncasecmp(var.name, "vr_bodycal_", 11) && &var != &vr_bodycal_preview) ||
        !q_strncasecmp(var.name, "vr_body_tweak_", 14) || !q_strncasecmp(var.name, "vr_handcal_", 11))
    {
        return true;
    }
    for (const cvar_t* kept :
         za::InitializerList<const cvar_t*>{&vr_menu_level,
                                            &vr_menu_positions,
                                            &vr_setup_pending,
                                            &vr_enabled,
                                            &vr_xr_runtime,
                                            &vr_height_calibration,
                                            &vr_floor_offset,
                                            &vr_body_arm_length,
                                            &vr_body_eye_forward,
                                            &vr_body_eye_up,
                                            &vr_body_torso_back,
                                            &vr_gunangle,
                                            &vr_gunyaw,
                                            &vr_offhandpitch,
                                            &vr_offhandyaw})
    {
        if (&var == kept)
        {
            return true;
        }
    }
    return false;
}

void              resetAll(); // (below: after the pages' building)
[[nodiscard]] int menuLevel();

// The Advanced Settings page's last line: this build (VR_BuildVersion), to name in a bug report.
[[nodiscard]] const char* buildVersionLine()
{
    auto& text = readouts.buildVersion.elements;
    q_snprintf(text, sizeof(text), "Quake VR build %s", VR_BuildVersion());
    return text;
}

// Options' Reloading Mode (vr_reload_mode): Immersive (3), Simple (2, the hip holsters), Disabled (0); a config's
// All Holsters (1) shown as such while it is set (not offered otherwise).
[[nodiscard]] za::Vector<Choice> reloadChoices()
{
    za::Vector<Choice> out{{3.f, "Immersive"}, {2.f, "Simple"}};
    if (static_cast<int>(vr_reload_mode.value) == 1)
    {
        out.pushBack({1.f, "Simple (all holsters)"});
    }
    out.pushBack({0.f, "Disabled"});
    return out;
}

// Reloading (vr_reload_mode), the one setting of both modes (onereload): a headset's row with its modes, the flat
// screen's Off / On, where guns reload at the hips in every mode but Off. On: the mode set, or the last one but Off.
[[nodiscard]] Item flatReloadingRow()
{
    const float mode = vr_reload_mode.value;
    return cycle("Reloading", vr_reload_mode, {{0.f, "Off"}, {mode != 0.f ? mode : vr_reload_mode_last.value, "On"}})
        .help(
            "Shared host rule. On restores the last enabled VR reload mode. On desktop, press Reload or use "
            "Auto Reload to refill at the hip. Off draws directly from reserve. Per-weapon overrides are in "
            "Advanced Settings > Weapons > Reloading.");
}

[[nodiscard]] Item reloadingRow(Item vr)
{
    return byMode(ZA_MOVE(vr).help("Shared host rule. Immersive loads shells, magazines and launcher rounds from the "
                                   "ammo pouch. Insert launcher rounds butt first into the muzzle. Simple reloads at "
                                   "the hip. Off draws from reserve. See Advanced Settings > Weapons > Reloading for "
                                   "per-weapon overrides."),
                  flatReloadingRow(),
                  "Reloading");
}

bool modernStatusBar()
{
    return !vr_flat_visor.value && hudstyle == HUD_MODERN_CENTERAMMO;
}

// vr_reload_mode set: the last mode but Off, for the flat screen's On.
void onReloadModeSet(cvar_t* var)
{
    if (var->value != 0.f && var->value != vr_reload_mode_last.value)
    {
        Cvar_SetQuick(&vr_reload_mode_last, var->string);
    }
}

[[nodiscard]] constexpr int outsidePlace(int state)
{
    return -1 - state;
}

[[nodiscard]] int navTop()
{
    return ui().nav.count > 0 ? ui().nav.places[ui().nav.count - 1] : -1000;
}

void navReset()
{
    ui().nav.count = 0;
}

// `place` on top: back to it where it already is on the stack (what was above it dropped), else added.
void navPush(int place)
{
    for (int i = ui().nav.count - 1; i >= 0; i--)
    {
        // NOLINTNEXTLINE(clang-analyzer-security.ArrayBound): nav.count is 0..capacity
        if (ui().nav.places[i] == place)
        {
            ui().nav.count = i + 1;
            return;
        }
    }
    if (ui().nav.count == NavStack::capacity)
    {
        for (int i = 1; i < ui().nav.count; i++)
        {
            ui().nav.places[i - 1] = ui().nav.places[i];
        }
        ui().nav.count--;
    }
    ui().nav.places[ui().nav.count++] = place;
}

// The menu outside the VR pages the player is in now (m_none: none, or one not to come back to).
[[nodiscard]] int outsideMenu()
{
    if (key_dest != key_menu)
    {
        return m_none;
    }
    switch (m_state)
    {
        case m_none:
        case m_vr:
        case m_credits:
        case m_quit:
        case m_confirm:
        case m_help:
            return m_none;
        default:
            return m_state;
    }
}

// Coming to the VR pages from `outside` (outsideMenu): it at the stack's bottom (kept with what is under it when it is
// on top already: the player came back to it by Back), or nothing when there is no menu to go back to.
void navEnterFrom(int outside)
{
    if (outside == m_none)
    {
        navReset();
        return;
    }
    if (navTop() != outsidePlace(outside))
    {
        navReset();
        navPush(outsidePlace(outside));
    }
}

// The page last shown, on top of the stack (made so when something else changed the page).
void navSyncTop()
{
    if (navTop() != ui().page)
    {
        navPush(ui().page);
    }
}

[[nodiscard]] const char* rowLabel(const Item& item)
{
    return item.label ? item.label : "";
}

[[nodiscard]] const char* rowSection(const za::Vector<Item>& list, int i)
{
    for (; i >= 0; i--)
    {
        if (list[i].kind == Item::Header)
        {
            return rowLabel(list[i]);
        }
    }
    return "";
}

[[nodiscard]] RowAnchor anchorOf(const za::Vector<Item>& list, int cursor, int scroll)
{
    if (cursor < 0 || cursor >= static_cast<int>(list.size()) ||
        !(selectable(list[cursor]) || list[cursor].kind == Item::Header))
    {
        return {}; // (a header: the cursor is on it while sections fold)
    }
    return {true, rowSection(list, cursor), rowLabel(list[cursor]), cursor, cursor - scroll};
}

// The row `a` was on in `list` (-1: gone): of the settings with its label, one under the same header
// before others, then the nearest to where it was.
[[nodiscard]] int findRow(const za::Vector<Item>& list, const RowAnchor& a)
{
    int best     = -1;
    int bestCost = 0;
    for (int i = 0; i < static_cast<int>(list.size()); i++)
    {
        if (!(selectable(list[i]) || list[i].kind == Item::Header) || a.label != rowLabel(list[i]))
        {
            continue;
        }
        const int cost = za::abs(i - a.index) + (a.section == rowSection(list, i) ? 0 : 1 << 20);
        if (best < 0 || cost < bestCost)
        {
            best     = i;
            bestCost = cost;
        }
    }
    return best;
}

// vr_menu_positions: the pages' anchors as the last start left them ("title|section|label|index|line",
// separated by ';', the most recently shown first), read at the menu's first use, each used as its
// page is first built; and written with the config (VR_MenuSavePositions): the pages shown since,
// then those left from before.
RowAnchor savedAnchors[pageCount];
int       savedRank[pageCount]{}; // its place in the cvar

int builds[pageCount]{}; // how many times each page's list was built (its rows may have changed)
// While resolvePath looks for a page (a board's {menu:...}, as the map spawns): the pages built without their rows'
// modes (stampMode's contentMode builds every page under each link: 0.6-1 s of vrstart's spawn, startupfast2), each
// built again, stamped, when next used.
// seat-shared: a path resolved inside one call (the pages are every seat's)
bool       pathsOnly = false; // (extern: vr_menu_internal.hpp)
za::String positionsParsed;   // vr_menu_positions as last read (loadPositions)
bool       positionsLoaded = false;

// The pages' items, built on first use and again when a page's rows change (items()). Never released: the menu's
// cursors and anchors are kept by row (and PageTexts with them).
struct MenuPages
{
    // One profile per game directory, like search_recent.txt. Persist names rather than build-dependent page indices.
    za::Vector<za::String> favorites, edits, visits;
    za::String             profile;

    za::Array<za::Vector<Item>, pageCount> built;
    int                                    resolvedFavorites{-1};
    za::Array<int, pageCount>              level{}; // the menu detail level each was built for
    za::Array<int, pageCount> cvars{}; // how many cvars there were (Cvar_Count): a row whose cvar came later, left out till then
    za::Array<int, pageCount>  dependencies{}; // selections that change which rows can be edited
    za::Array<int, pageCount>  aa{};           // the antialiasing rows' state (aaRowsState: which are dimmed)
    za::Array<bool, pageCount> done{};         // (the bools last: no padding between the arrays, whatever pageCount is)
    za::Array<bool, pageCount> qcTests{}; // whether the progs had the QC tests then (qcTestsPresent: the Tests pages' notice)
    za::Array<bool, pageCount> vr{}; // whether a headset session ran then (byMode: a merged row shows the mode's setting)
    za::Array<bool, pageCount> stamping{}; // its rows' modes being stamped now (a link back to it: taken as both; linkMode)
    za::Array<bool, pageCount> unstamped{}; // built for resolvePath alone (pathsOnly): its rows' modes not stamped yet
};
mem::Cache<MenuPages> menuPages{"menu pages", mem::Never};

#include "vr_menu_shortcuts.inc"

void loadPositions()
{
    // Read again while no page has been shown, should the cvar change (the config executed after a
    // write, the console).
    if (positionsLoaded && (ui().visitCount > 0 || positionsParsed == vr_menu_positions.string))
    {
        return;
    }
    positionsLoaded = true;
    positionsParsed = vr_menu_positions.string;
    for (int p = 0; p < pageCount; p++)
    {
        savedAnchors[p] = {};
    }

    int               rank = 0;
    const za::String& text = positionsParsed;
    for (za::SizeT start = 0; start < text.size();)
    {
        za::SizeT end = text.find(';', start);
        end           = end == za::StringView::nPos ? text.size() : end;
        za::Vector<za::String> fields;
        for (za::SizeT f = start; f <= end;)
        {
            const za::SizeT bar = za::min(text.find('|', f), end);
            fields.pushBack(text.substrByPosLen(f, bar - f));
            f = bar + 1;
        }
        start = end + 1;
        if (fields.size() != 5)
        {
            continue;
        }
        for (int p = 0; p < pageCount; p++)
        {
            if (!savedAnchors[p].valid &&
                (fields[0] == pages[p].title || (p == pageIndex(pageChanged) && fields[0] == "Changed Settings")))
            {
                savedAnchors[p] = {true, fields[1], fields[2], Q_atoi(fields[3].cStr()), Q_atoi(fields[4].cStr())};
                savedRank[p]    = rank++;
                break;
            }
        }
    }
}

// Built on first use (cvars looked up by name exist by then); items without their cvar dropped.
// A setting changed from its default (a * by its label; Changed Settings), as the config writer counts it (its value
// within 1e-6, or for text its string: sameSettingValue; archive/REVIEW_NEXT_2026-11-18.md, finding 13). The
// menus' own state (the weapon pages' hotspot and holster picked) and the presets (whose settings show it themselves)
// aren't. A weapon's or prop's value (slotValue): its default is that slot's own (weapons.txt's, props.txt's).
bool changedSetting(const cvar_t& var)
{
    if (&var == &vr_menu_level || &var == &vr_comfort_preset || &var == &vr_handedness || &var == &vr_graphics_preset ||
        &var == &vr_gore_preset || &var == &vr_gameplay_preset || &var == &vr_classic_quake ||
        &var == &vr_weapon_hotspot || &var == &vr_weapon_holster || &var == &vr_voicechat_mic_test || !var.default_string)
    {
        return false;
    }
    return !sameSettingValue(var.string, var.default_string); // (the config's test: changed here is a line there)
}

// The settings a row changes (ironwailrows): its cvar; one of Ironwail's options (Item::Classic) every cvar its row
// sets (menu.c M_Options_Cvars: Always Run's three, Menu and HUD Scale's four...), its own first (its item.cvar); none
// for an action, a screen's link or a key's row; a colour's row (colorrow) every setting of the colour, its own first.
namespace
{
[[nodiscard]] int colourSettings(const cvar_t* cvar, cvar_t** out, int most); // (vr_menu_colour.inc; 0: not a colour's)
} // namespace

[[nodiscard]] int rowCvars(const Item& item, cvar_t* (&out)[rowCvarsMax])
{
    if (item.kind == Item::Classic)
    {
        return item.arg >= 0 ? M_Options_Cvars(item.arg, out, rowCvarsMax) : 0;
    }
    if (!item.cvar || item.kind == Item::Action)
    {
        return 0;
    }
    if (item.kind == Item::Slider)
    {
        if (const int n = colourSettings(item.cvar, out, rowCvarsMax); n > 0)
        {
            return n;
        }
    }
    if (item.cvar == &vr_menu_grass) // (Grass: the two settings it stands for, their changed mark and reset)
    {
        out[0] = &vr_grass;
        out[1] = &vr_grass_quality;
        return 2;
    }
    if (item.cvar == &vr_menu_flat_crosshair)
    {
        out[0] = &vr_flat_xhair;
        out[1] = &crosshair;
        out[2] = &vr_flat_xhair_static;
        return 3;
    }
    if (item.cvar == &vr_menu_coop_markers) // (Player Markers: likewise, menuopts)
    {
        out[0] = &vr_coop_markers;
        out[1] = &vr_coop_markers_hidden;
        return 2;
    }
    out[0] = item.cvar == &vr_menu_mic_device   ? &vr_note_device         // (Microphone: the name it keeps, voicemic)
             : item.cvar == &vr_menu_desk_audio ? &vr_coop_flatseat_audio // (Desk Player Audio Output: likewise)
                                                : item.cvar;
    return 1;
}

// A row's "changed" mark (a * by its label), Changed Settings' and Reset This Page's test: one of its settings changed.
bool rowChanged(const Item& item)
{
    if (item.othersValue)
    {
        return false;
    }
    cvar_t*   vars[rowCvarsMax];
    const int n = rowCvars(item, vars);
    return za::anyOf(vars, vars + n, [](const cvar_t* v) { return changedSetting(*v); });
}

// Reset This Page on one row: its changed settings back to their defaults (not a remote server's rule); the count reset.
int resetRow(const Item& item)
{
    if (item.othersValue)
    {
        return 0; // (a guest's Next Run panel: his own picks kept)
    }
    cvar_t*   vars[rowCvarsMax];
    const int n     = rowCvars(item, vars);
    int       reset = 0;
    for (int k = 0; k < n; k++)
    {
        if (changedSetting(*vars[k]) && !serverrules::locked(vars[k]))
        {
            Cvar_SetQuick(vars[k], vars[k]->default_string);
            reset++;
        }
    }
    return reset;
}

// Reset This Page (the footer): armed by a first press, done by a second within 3 seconds (MenuInstance::resetArmed*).

// The pages of one weapon's or prop's settings (the held one's values; their own resets too, Reset This Weapon...):
// Reset This Page resets the rows shown (that slot's values back to its weapons.txt or props.txt defaults: the hotspot
// and the holster edited), and Changed Settings lists every slot's changed values under the slot's name
// (listSlotChanges), the pages' other settings under the page's title.
[[nodiscard]] bool slotPage(PageRef build);

// The menu detail level the pages are built for (vr_menu_level; resolvePath: every page, LevelDeveloper).
int levelOverride = -1;

[[nodiscard]] int menuLevel()
{
    return levelOverride >= 0 ? levelOverride : CLAMP(0, static_cast<int>(vr_menu_level.value), LevelCount - 1);
}

[[nodiscard]] const char* levelName(int level)
{
    return level <= LevelStandard ? "Standard" : level == LevelAdvanced ? "Advanced" : "Developer";
}

// Whether `item` shows at `level`: its own level, and a link's page's.
[[nodiscard]] bool shownAt(const Item& item, int level)
{
    if (item.level > level || (item.standalone && !VR_Android())) // (a Quest standalone row: the Quest only, menurows)
    {
        return false;
    }
    const bool link = item.kind == Item::Action && item.page >= 0 && item.page < pageCount && !item.actionArg;
    return !link || pages[item.page].level <= level;
}

// The page's rows as shown: a header with nothing left under it (its rows all above the level) goes too.
void dropEmptyHeaders(za::Vector<Item>& list)
{
    za::Vector<Item> kept;
    for (za::SizeT i = 0; i < list.size(); i++)
    {
        if (list[i].kind == Item::Header && (i + 1 == list.size() || list[i + 1].kind == Item::Header))
        {
            continue;
        }
        kept.pushBack(ZA_MOVE(list[i]));
    }
    list = ZA_MOVE(kept);
}

void              resetThisPage();
[[nodiscard]] int letterSize(const Item& item); // (Menu Look's sizes: below)

// Under every page: Reset This Page (a page with settings), and Menu Detail, the level the pages are shown at.
void addMenuDetail(za::Vector<Item>& list, int page)
{
    if (worldPanelPage(page) || page == pageIndex(pageShortcuts) || shortcutList(page))
    {
        return; // (a world panel's own page: its rows alone)
    }
    const bool settings = za::anyOf(list.begin(), list.end(), [](const Item& item) {
        return item.cvar && item.kind != Item::Action && item.cvar != &vr_menu_level;
    });
    if (page == pageIndex(pageSearch) || page == pageIndex(pageConsole) || page == pageIndex(pageMaps) ||
        page == pageIndex(pageStartQuestion) || page == pageIndex(pageStartFailure))
    {
        return; // (drawn their own way: vr_menu_search.inc, vr_menu_console.inc, vr_menu_maps.inc)
    }
    // One footer section, "Advanced": Reset This Page (a page with settings) and Menu Detail (smaller and fainter than
    // the page's own sections: Item::Minor, vr_menu_minor_scale and _alpha). A page that made its own "Advanced" header
    // (Campaign: its extra rows) shares it.
    const bool ownHeader = za::anyOf(list.begin(), list.end(), [](const Item& item) {
        return item.kind == Item::Header && item.look == Item::Minor && item.label && !ZA_STRCMP(item.label, "Advanced");
    });
    if (!ownHeader)
    {
        const bool related = !list.empty() && list.back().relatedSetting;
        list.pushBack(header(related ? "Page Options" : "Advanced").minor());
    }
    if (settings)
    {
        list.pushBack(
            action(ui().resetArmedPage == page ? "Press Again to Reset" : "Reset This Page", resetThisPage)
                .help(slotPage(PageRef::at(page))
                          ? "Every setting on this page (as Menu Detail shows it) back to its default: this weapon's or "
                            "prop's values as it ships (the hotspot or holster shown: the others stay). Press it twice: "
                            "the second time within 3 seconds."
                          : "Every setting on this page (as Menu Detail shows it) back to its default. Press it twice: the "
                            "second time within 3 seconds.")
                .minor());
    }
    list.pushBack(row(opt::vr_menu_level).minor());
}

// One of the rows addMenuDetail puts under every page (not the page's own: a submenu's mode, contentMode).
[[nodiscard]] bool footerRow(const Item& item)
{
    return item.cvar == &vr_menu_level || (item.kind == Item::Action && item.action == resetThisPage);
}

// Folding sections (archive/ROUND25.md, "Menu look"): a header pressed (Enter, a click, the laser's trigger;
// left folds, right unfolds) hides its section's rows, which slide and fade (vr_menu_fold_time); the folds are kept in
// vr_menu_folded ("page title|header" separated by ';'). The rows stay in the page's list (menu paths, Search and
// menu_vr find them): folded, they have no height and the cursor's steps pass them; a row selected anyway (a path,
// Search, menu_vr <page> <row>) unfolds its section (unfoldAtCursor). Not on the Checklist (its own folds).
struct Folds
{
    za::String        parsed;                    // vr_menu_folded as last read
    int               version{1};                // bumped on a change: each page's rows marked again
    int               applied[pageCount]{};      // the version each page's rows were marked for
    int               appliedBuild[pageCount]{}; // and its build
    za::Vector<float> open[pageCount]; // each row's openness as drawn (0 folded, 1 open; a header's: its arrow's)
    int               openBuild[pageCount]{}; // the build `open` is for
    double            stepped[pageCount]{};   // realtime of its last step
};
Folds folds;

// Whether page's sections fold where it is shown: not on the Checklist (its own folds), nor on a world panel
// (panelstudio, his words 2026-12-05: "make those sections non-collapsible ... a world UI panel [is] already designed
// to contain everything": its headers plain titles, no arrow, no fold input; vr_menu_folded's entries for it ignored
// there, so a fold saved before hides nothing; the same page in the menu keeps them).
[[nodiscard]] bool foldsOn(int page)
{
    return page != pageIndex(pageChecklist) && !worldPanelShown();
}

constexpr const char* advancedLinksHeader = "Advanced Settings";

[[nodiscard]] za::String foldKey(int page, const char* header, bool startsFolded)
{
    // Preserve the serialized page identifier across the display title change.
    za::String key{startsFolded ? "+" : ""};
    key += page == pageIndex(pageChanged) ? "Changed Settings" : pages[page].title;
    key += "|";
    key += header ? header : "";
    return key;
}

// Whether vr_menu_folded names `key` (one of its ';'-separated entries).
[[nodiscard]] bool foldListed(za::StringView list, za::StringView key)
{
    for (za::SizeT start = 0; start <= list.size();)
    {
        za::SizeT end = list.find(';', start);
        end           = end == za::StringView::nPos ? list.size() : end;
        if (end - start == key.size() && !ZA_STRNCMP(list.data() + start, key.data(), key.size()))
        {
            return true;
        }
        start = end + 1;
    }
    return false;
}

// Store exceptions to the default. A leading '+' records an expanded shortcut section, leaving
// existing saved folds intact. Unfold Every Section sets '+*' to start all sections open.
[[nodiscard]] bool startsFolded(const char* header, za::StringView list)
{
    return header && !ZA_STRCMP(header, advancedLinksHeader) && !foldListed(list, "+*");
}

// Section `header` of `page` folded or not (vr_menu_folded written; the rows marked again at the next items()).
void setFolded(int page, const char* header, bool fold)
{
    const za::StringView list{vr_menu_folded.string};
    const bool           initial = startsFolded(header, list);
    const za::String     key     = foldKey(page, header, initial);
    za::String           next;
    for (za::SizeT start = 0; start <= list.size();)
    {
        za::SizeT end              = list.find(';', start);
        end                        = end == za::StringView::nPos ? list.size() : end;
        const za::StringView entry = list.substrByPosLen(start, end - start);
        if (!entry.empty() && !(entry.size() == key.size() && !ZA_STRNCMP(entry.data(), key.cStr(), key.size())))
        {
            next += next.empty() ? "" : ";";
            next += entry;
        }
        start = end + 1;
    }
    if (fold != initial)
    {
        next += next.empty() ? "" : ";";
        next += key;
    }
    Cvar_Set("vr_menu_folded", next.cStr());
}

// The page's rows marked (Item::folded) as vr_menu_folded has them: a header, whether its section is folded (its
// arrow); a row, whether it is in a folded section.
void applyFolds(int page, za::Vector<Item>& list)
{
    if (folds.parsed != vr_menu_folded.string)
    {
        folds.parsed = vr_menu_folded.string;
        folds.version++;
    }
    if (folds.applied[page] == folds.version && folds.appliedBuild[page] == builds[page])
    {
        return;
    }
    folds.applied[page]      = folds.version;
    folds.appliedBuild[page] = builds[page];
    const bool on            = foldsOn(page);
    bool       folded        = false;
    for (Item& item : list)
    {
        if (item.kind == Item::Header)
        {
            const za::StringView saved{vr_menu_folded.string};
            const bool           initial = startsFolded(item.label, saved);
            folded                       = on && (initial != foldListed(saved, foldKey(page, item.label, initial)));
        }
        item.folded = folded && item.look != Item::Button; // (a button stands apart from the section above it)
    }
}

// Where the cursor can rest as it steps (up, down, the mouse over a row): a setting outside a folded section, or a
// section's header while sections fold.
[[nodiscard]] bool navigable(const Item& item)
{
    return !item.hidden && (item.kind == Item::Header ? foldsOn(ui().page) : selectable(item) && !item.folded);
}

// The header above row `i` (-1: none).
[[nodiscard]] int headerOf(const za::Vector<Item>& list, int i)
{
    for (; i >= 0; i--)
    {
        if (list[i].kind == Item::Header)
        {
            return i;
        }
    }
    return -1;
}

// Cross-links keep a setting's normal home in Search and the path inventory. They are available
// at Standard detail even when the destination normally requires opening Advanced Settings.
struct RelatedPage
{
    PageRef     from, to;
    const char* label;
    const char* setting{""};
    Item::Mode  mode{Item::AnyMode};
};

constexpr RelatedPage relatedPages[] = {
    {pageVrsHeightHands, pageHandGunCalibration, "Hand and Gun Calibration"},
    {pageVrsHeightHands, pageBody, "Body Fit and Offsets", "vr_body_tweak_shoulders_back"},
    {pageVrsBodyEquipment, pageVrsHeightHands, "Height and Hand Calibration"},
    {pageVrsBodyEquipment, pageBody, "Shoulder and Torso Offsets", "vr_body_tweak_shoulders_back"},
    {pageVrsBodyEquipment, pageFlashlight, "Flashlight Position and Rotation", "vr_flashlight_forward"},
    {pageVrsBodyEquipment, pageHolsterOffsets, "Holster and Pouch Offsets"},
    {pageVrsBodyEquipment, pageHolsterOffsets, "Holster Rotation", "vr_hip_holster_pitch"},
    {pageVrsBodyEquipment, pageReloading, "Ammo Pouch and Rotation", "vr_ammo_pouch_pitch"},
    {pageVrsBodyEquipment, pageBodyCrouch, "Crouched Pose Offsets"},
    {pageVrsAmmoPouch, pageHolsterOffsets, "Ammo Pouch Position", "vr_menu_holster_pouch_x"},
    {pageVrsAmmoPouch, pageReloading, "Ammo Pouch and Rotation", "vr_ammo_pouch_pitch"},
    {pageVrsHolsters, pageHolsterOffsets, "Holster and Pouch Offsets"},
    {pageVrsHolsters, pageHolsterOffsets, "Holster Rotation", "vr_hip_holster_pitch"},
    {pageVrsHolsters, pageSeatedHolsters, "Seated Holsters"},
    {pageVrsHolsters, pageBodyCrouch, "Crouched Holsters", "vr_hip_holster_crouch_x"},
    {pageVrsHolsters, pageReloading, "Ammo Pouch and Rotation", "vr_ammo_pouch_pitch"},
    {pageVrsHolsters, pageHolsterZones, "Holster Zones"},
    {pageSeated, pageSeatedHolsters, "Seated Holsters"},
    {pageSeated, pageHolsterOffsets, "Holster and Pouch Offsets"},
    {pageBodyCalibration, pageBody, "Shoulder and Torso Offsets", "vr_body_tweak_shoulders_back"},
    {pageVrsLocoControls, pageLocomotionSettings, "Locomotion and Sprint"},
    {pageVrsLocoControls, pageSwimSettings, "Swimming"},
    {pageControlsDesktop, pageDesktopCamera, "Camera and Look Limits", "vr_flat_pitch_up"},
    {pageControlsDesktop, pageLocomotionSettings, "Movement and Mouse Look"},
    {pageVrsComfortTurning, pageBloodFeedback, "Blood Feedback"},
    {pageVrsComfortTurning, pageLocomotionSettings, "Turning and Teleportation", "vr_menu_turning"},
    {pageVrsWeaponsBulletTime, pageAimingSettings, "Aiming and Grip", "vr_weapon_load_grace", Item::VrOnly},
    {pageVrsWeaponsBulletTime, pageDamage, "Damage and Knockback", "vr_selfshot", Item::VrOnly},
    {pageVrsWeaponsBulletTime, pageDesktopWeapons, "Desktop Weapons"},
    {pageVrsWeaponsBulletTime, pageDesktopHandling, "Desktop Handling"},
    {pageVrsWeaponsBulletTime, pageReloading, "Reloading"},
    {pageVrsWeaponsBulletTime, pageBulletTime, "Bullet Time"},
    {pageVrsItemCollection, pageCarrying, "Carrying"},
    {pageVrsItemCollection, pageForceGrab, "Force Grab"},
    {pageVrsGameplay, pageVrsWeaponsBulletTime, "Weapons and Bullet Time", "vr_bullettime_enabled"},
    {pageVrsGameplay, pageGameplay, "World and Destruction", "vr_geomod"},
    {pageVrsGameplay, pageEnemyWeapons, "Enemy Weapons", "vr_enemy_held_drops"},
    {pageVrsGameplay, pageEnemyMelee, "Enemy Melee", "vr_enemy_melee_arc"},
    {pageVrsGameplay, pageHoldingEnemies, "Holding Enemies", "vr_foegrab_ragdoll"},
    {pageVrsGameplay, pageEmbeddedBlades, "Embedded Blades"},
    {pageVrsGameplay, pageStamina, "Stamina", "vr_stamina_speed"},
    {pageVrsGameplay, pageMeleeSettings, "Melee", "vr_melee_bloodlust"},
    {pageVrsGameplay, pageGore, "Gore"},
    {pageGameplayPresets, pageCombat, "Combat"},
    {pageGameplayPresets, pageGameplay, "World"},
    {pageVrsBodyFlashlight, pageBody, "Body Fit and Offsets", "vr_body_tweak_shoulders_back", Item::VrOnly},
    {pageVrsBodyFlashlight, pageFlashlight, "Flashlight Position and Rotation", "vr_flashlight_forward"},
    {pageVrsBodyFlashlight, pageLighter, "Lighter Settings"},
    {pageCoopSettings, pageCoopResources, "Co-op Resources"},
    {pageVrsAppearance, pageGhostHands, "Ghost Hands"},
    {pageVrsAppearance, pageAppearanceDetails, "Appearance Details"},
    {pageVrsHudHapticsSound, pageVrsAppearance, "Player Appearance", "vr_player_clothes_colour"},
    {pageVrsHudHapticsSound, pageHudDetails, "HUD Details"},
    {pageVrsHudHapticsSound, pageCrosshairSettings, "Crosshair Settings"},
    {pageVrsHudHapticsSound, pageVisorSettings, "Visor HUD Look"},
    {pageVrsHudHapticsSound, pageBloodFeedback, "Blood Feedback"},
    {pageVrsHudHapticsSound, pageDoom, "Doom on the Wrist Gadget"},
    {pageVrsHudHapticsSound, pageSoundDetails, "Audio and Voice Settings"},
    {pageVrsHudHapticsSound, pageSound, "Spatial Sound"},
    {pageVoiceChat, pageSoundDetails, "Audio and Voice Settings", "vr_voicechat_agc"},
    {pageSaves, pageSaveDetails, "Autosave Rules"},
    {pageVrsDisplayGraphics, pageDisplayDetails, "Display and Scaling"},
    {pageVrsDisplayGraphics, pageGraphics, "Graphics and Filtering"},
    {pageVrsDisplayGraphics, pageGraphicsPost, "Post-processing"},
    {pageVrsDisplayGraphics, pageGraphicsSurfaces, "Surfaces"},
    {pageVrsDisplayGraphics, pageAmbientDetails, "Ambient Effects"},
    {pageGraphicsPresets, pageGraphics, "Graphics"},
};

void addRelatedPages(int page, za::Vector<Item>& list)
{
    int group = -1;
    for (const RelatedPage& link : relatedPages)
    {
        if (pageIndex(link.from) != page)
            continue;
        const int to    = pageIndex(link.to);
        const int level = pages[to].level;
        if (level != group)
        {
            list.pushBack(header(level == LevelStandard ? "Related Options" : advancedLinksHeader));
            group = level;
        }
        Item item           = open(link.label, to);
        item.relatedSetting = link.setting;
        if (link.mode != Item::AnyMode)
            item.mode = link.mode;
        if (link.to == pageCoopResources)
            item.helpText = "Set pickup timers, choose which power-ups return and set ammunition and health on respawn.";
        else if (link.to == pageHolsterOffsets)
            item.helpText = *link.setting && !ZA_STRCMP(link.setting, "vr_hip_holster_pitch")
                                ? "Adjust pitch, yaw and roll for the hip, chest and back holsters."
                                : "Position each pair of holsters and the ammo pouch. Seated play has its own offsets.";
        else if (link.to == pageAppearanceDetails)
            item.helpText = "Adjust voice pitch, armour transitions, body motion and gear sway.";
        else if (link.to == pageBody)
            item.helpText = "Adjust shoulder position and torso depth on top of your body calibration.";
        else if (link.to == pageFlashlight)
            item.helpText = "Adjust the position and angle of the flashlight on your belt.";
        else if (link.to == pageReloading && *link.setting)
            item.helpText = "Adjust pouch rotation, shell and magazine counts, and the ammo counter.";
        list.pushBack(ZA_MOVE(item));
    }
}

// `page`'s rows made (into `list`) as they are now for Menu Detail `level`, menuLevel() (items() keeps them; Search's
// index reads them). `first`: a row left out for want of its cvar is said.
void makePageRows(int page, int level, bool first, za::Vector<Item>& list)
{
    list.clear();
    if (page == pageIndex(pageDebugTests) || page == pageIndex(pageDebugAutomation))
    {
        // Progs built without the QC tests (QVR_NO_TESTS, the release flavour): the rows below set cvars nothing reads.
        if (!qcTestsBuilt())
        {
            list.pushBack(info(qcTestsNotice));
        }
    }
    for (Item& item : pages[page].build())
    {
        if (item.kind != Item::Header && item.kind != Item::Action && item.kind != Item::Info &&
            item.kind != Item::Classic && !item.cvar && !(item.kind == Item::Key && item.command))
        { // (tutbinds: a bind row has its command, no cvar)
            // A setting named by a cvar that doesn't exist (renamed, removed): left out, but said (once a page).
            if (first)
            {
                Con_DWarning("menu: \"%s\" on %s names no cvar: left out\n", item.label ? item.label : "?", pages[page].title);
            }
            continue;
        }
        if (shownAt(item, level))
        {
            list.pushBack(ZA_MOVE(item));
        }
    }
    addRelatedPages(page, list);
    dropEmptyHeaders(list);
    addMenuDetail(list, page);
}

// NOLINTBEGIN(clang-analyzer-security.ArrayBound): items(page): page is a page index (callers')
[[nodiscard]] const za::Vector<Item>& items(int page)
{
    auto&      built         = menuPages.built;
    auto&      done          = menuPages.done;
    const bool weaponOffsets = weaponOffsetsPage(PageRef::at(page));
    if (vrSettingsPage(page) || page == pageIndex(pageLocomotionSettings) || page == pageIndex(pageHolsterOffsets))
    {
        syncWrappers(); // Turning Mode, Move Towards, the hands: as their settings are now
    }
    syncSharedWrappers(); // (Grass: on Advanced Settings > Graphics too)
    if (page == pageIndex(pageVrsComfortTurning) && mainPageSnap >= 0 &&
        mainPageSnap != (vr_enable_joystick_turn.value == 0.f ? 2
                         : vr_snap_turn.value > 0.f           ? 1
                                                              : 0))
    {
        done[page] = false; // Snap Angle shown, or Turn Speed
    }
    if (page == PageMain)
    {
        if (ui().resetAllArmed && realtime - ui().resetAllArmedTime > 3.0)
        {
            ui().resetAllArmed = false; // Reset All to Defaults not pressed again in time
            done[page]         = false;
        }
    }
    if (weaponOffsets && weaponOffsetsSlot >= 0 && editedHotspot() == weaponOffsetsHotspot &&
        weaponOffsetsHotspotType == static_cast<int>(weapons::HotspotType::None) &&
        weapons::hotspot(weaponOffsetsSlot, editedHotspot()).type != weapons::HotspotType::None)
    {
        allowTwoHands(weaponOffsetsSlot); // a hotspot's Type set from None
    }
    if (weaponOffsets && weaponOffsetsSlot >= 0 &&
        ((weaponOffsetsHotspot >= 0 && editedHotspot() != weaponOffsetsHotspot) ||
         (weaponOffsetsHotspotType >= 0 &&
          static_cast<int>(weapons::hotspot(weaponOffsetsSlot, editedHotspot()).type) != weaponOffsetsHotspotType) ||
         weapons::inheritsFrom(weaponOffsetsHeldSlot) != weaponOffsetsInherit ||
         weapons::ownership(weaponOffsetsHeldSlot) !=
             weaponOffsetsOwnership || // (a row's value went to or from the shared ones)
         (weaponOffsetsHolster >= 0 && static_cast<int>(editedHolster()) != weaponOffsetsHolster) ||
         (weaponOffsetsManual >= 0 &&
          (weapons::value(weaponOffsetsSlot, weapons::Key::FingerManual) >= 0.5f ? 1 : 0) != weaponOffsetsManual) ||
         (weaponOffsetsPreviewOwn >= 0 && (vr_show_controller_off_own.value != 0.f ? 1 : 0) != weaponOffsetsPreviewOwn) ||
         (weaponOffsetsHotspotManual >= 0 &&
          (weapons::hotspot(weaponOffsetsSlot, editedHotspot()).manual ? 1 : 0) != weaponOffsetsHotspotManual)))
    {
        weaponOffsetsStale = true; // another hotspot picked, its type changed, what the weapon inherits, or a Fingers choice
    }
    if (page == pageIndex(pageWofsSights) && weaponOffsetsSightVersion != sightalign::version())
    {
        weaponOffsetsStale      = true; // Align Sights to My Aim: its phase or its result changed
        weaponOffsetsSightFocus = true;
    }
    if (page == pageIndex(pageGraphicsRelighting) && relightToolState >= 0 && relightToolState != relightPageState())
    {
        done[page] = false; // light.exe found or not, a download started or ended (Download ericw-tools shown or not); the pictures' button
    }
    if (page == pageIndex(pageRunSetupHub) && runSetupHubStale())
    {
        done[page] = false; // vrstart's Next Run panel: a row held or let go, or shown or hidden
    }
    if (page == pageIndex(pageMeleePractice) && meleeroom::pageStale())
    {
        done[page] = false; // the melee practice room's panel: the enemies' list came or changed, or another enemy picked
    }
    if (page == pageIndex(pageRunSetup) && runSetupStale())
    {
        done[page] = false; // Run Setup: a row held by another's choice (or let go), or shown, or what starts changed
    }
    if (page == pageIndex(pageBodyArms) && armsPageCalibrated >= 0 && armsPageCalibrated != (bodycal::calibrated() ? 1 : 0))
    {
        done[page] = false; // calibrated (Apply) or not (Undo): Arm Length shown or not
    }
    if (page == pageIndex(pageBodyCalibration) &&
        (bodycalVersion != bodycal::version() || bodycalSeated != (vr_bodycal_seated.value != 0.f ? 1 : 0)))
    {
        done[page] = false; // Body Calibration: its phase, its result or its poses changed
    }
#ifndef QVR_RELEASE
    if (page == pageIndex(pageTunables) && tunablesPageKey != tunablesPageKeyNow())
    {
        done[page] = false; // Show or Page changed, or Search's index (every row)
    }
#endif
    if (page == pageIndex(pageChecklist))
    {
        checklist::refresh(); // (the file looked at once a second)
        if (checklistGeneration != checklist::generation() ||
            checklistHidden != (vr_checklist_hide_ticked.value != 0.f ? 1 : 0) ||
            checklistTagsBuilt != (checklistTagsOpen ? 1 : 0))
        {
            done[page] = false; // an item ticked, Hide Ticked, the tag filter or its rows, or the file edited
        }
    }
    if (page == pageIndex(pageVoiceChat) && voicePlayersBuilt != voicechat::players())
    {
        done[page] = false; // a player joined or left: his row
    }
    if (page == pageIndex(pageVoiceChat))
    {
        voicechat::refreshDevices(false); // (at most once a second: a microphone plugged in or out)
        if (voiceDevicesBuilt != voicechat::deviceGeneration())
        {
            done[page] = false; // Microphone's choices
        }
        showVoiceDevice(); // (vr_note_device set elsewhere: the console, Reset)
    }
    if (weightPageStale(PageRef::at(page)))
    {
        done[page] = false;
    }
    if (weaponOffsets && weaponOffsetsStale)
    {
        weaponOffsetsStale = false;
        done[page]         = false;
    }
    if ((page == pageIndex(pageLighter) && lighterManual >= 0 && (vr_lighter_fingers.value >= 0.5f ? 1 : 0) != lighterManual) ||
        (page == pageIndex(pageFlashlightLowGrip) && flashlightPageManual[0] >= 0 &&
         (vr_flashlight_low_fingers.value >= 0.5f ? 1 : 0) != flashlightPageManual[0]) ||
        (page == pageIndex(pageFlashlightOverheadGrip) && flashlightPageManual[1] >= 0 &&
         (vr_flashlight_high_fingers.value >= 0.5f ? 1 : 0) != flashlightPageManual[1]))
    {
        done[page] = false; // a grip's Fingers choice: its curls or its overlap shown
    }
    if (page == pageIndex(pageHandGunCalibration) && handCalPageOwn >= 0 &&
        (vr_handcal_off_mirror.ofThisSeat() == 0.f ? 1 : 0) != handCalPageOwn)
    {
        done[page] = false; // the off hand's own sliders shown or not
    }
    if (page == pageIndex(pageDebugTests) && testsPageSpawn != static_cast<int>(vr_test_spawn.value))
    {
        done[page] = false; // another Thing chosen (or set by a spawn row): Put It There locked or not
    }
    if (page == pageIndex(pageVrsItemCollection) && itemCollectionPageMode != static_cast<int>(vr_menu_pickup_mode.value))
    {
        done[page] = false; // another pickup mode: Backpacks Too dimmed or not
    }
    {
        const int visorWhich = page == pageIndex(pageVrsHudHapticsSound) ? 0
                               : page == pageIndex(pageVisorSettings)    ? 1
                                                                         : -1;
        if (visorWhich >= 0 && visorRowsBuilt[visorWhich] != (vr_flat_visor.value != 0.f ? 1 : 0))
        {
            done[page] = false; // the HUD set to Visor or Status Bar: Visor Panel Size dimmed or not (menuopts)
        }
    }
    if (page == pageIndex(pageMotionRecorder) && motionPageCategory != static_cast<int>(vr_motion_category.value))
    {
        done[page] = false; // the Detail choice is the category's
    }
    if ((page == pageIndex(pageReviewTakes) && reviewListGeneration != motion::review::generation()) ||
        (page == pageIndex(pageReviewTake) &&
         (reviewTakeGeneration != motion::review::generation() ||
          reviewRelabelCategory != static_cast<int>(vr_motion_relabel_category.value))))
    {
        done[page] = false; // the list, or the take picked, changed
    }
    if (page == pageIndex(pageRagtool) && ragtoolPageListing != ragtool::modelsListed())
    {
        done[page] = false; // the ragdoll tool listed its models (started): the Model choices
    }
    if (page == pageIndex(pageDoom) && doomPageGeneration != doom::wadGeneration())
    {
        done[page] = false; // the WADs searched again (Search Again, vr_doom_wads): a row each
    }
    if (menuPages.level[page] != menuLevel())
    {
        done[page] = false; // Menu Detail changed: rows and links shown or left out
    }
    if (menuPages.cvars[page] != Cvar_Count())
    {
        done[page] = false; // cvars registered since (a row naming one was left out)
    }
    if (menuPages.vr[page] != vrActive())
    {
        done[page] = false; // a headset session started or ended: the merged rows (byMode) show the other mode's setting
    }
    // Only invalidate the pages whose controls depend on these choices.
    int dependencies = 0;
    if (page == pageIndex(pageHudDetails))
        dependencies = modernStatusBar();
    else if (page == pageIndex(pageCrosshairSettings) || page == pageIndex(pageTutorialWeapons))
        dependencies = vr_flat_xhair.value != 0.f;
    else if (page == pageIndex(pageImmersionSettings) || page == pageIndex(pageVrsHudHapticsSound))
        dependencies = vr_disablehaptics.value != 0.f;
    else if (page == pageIndex(pageCoopSettings))
        dependencies = vr_mp_death_mode.value == 1.f;
    if (menuPages.dependencies[page] != dependencies)
        done[page] = false;
    const int aaState = aaRowsState();
    if (menuPages.aa[page] != aaState)
    {
        done[page] = false; // TAA or Upscaling DLSS turned on or off: the antialiasing rows they replace dimmed or not
    }
    if (menuPages.qcTests[page] != qcTestsBuilt())
    {
        done[page] = false; // other progs loaded since (with or without the QC tests): the Tests pages' notice
    }
    if (menuPages.unstamped[page] && !pathsOnly)
    {
        done[page] = false; // built for a menu path alone (resolvePath): its rows' modes now
    }
    if (ui().resetArmedPage == page && realtime - ui().resetArmedTime > 3.0)
    {
        ui().resetArmedPage = -1; // Reset This Page not pressed again in time
        done[page]          = false;
    }
    // (A check above: done[page] = false, and the page is built anew here, its selected row kept.)
    if (!done[page])
    {
        // The row selected: in the list about to be replaced; on the first build, where the last start
        // left the page (vr_menu_positions). Every panel's (MenuInstance): another open on this page keeps its row too,
        // rather than its index (rows added or removed above it would put it on another setting).
        loadPositions();
        RowAnchor anchors[menu::instanceSlots];
        for (int i = 0; i < menu::instanceSlots; i++)
        {
            const MenuInstance& m = menuInstances[i];
            anchors[i] = i == currentMenu || m.open ? anchorOf(built[page], m.cursors[page], m.scrolls[page]) : RowAnchor{};
        }
        if (built[page].empty())
        {
            anchors[currentMenu] = savedAnchors[page];
            savedAnchors[page]   = {};
        }
        built[page].clear();
        done[page] = true;
        builds[page]++;
        const int level              = menuLevel();
        menuPages.level[page]        = level;
        menuPages.cvars[page]        = Cvar_Count();
        menuPages.qcTests[page]      = qcTestsBuilt();
        menuPages.vr[page]           = vrActive();
        menuPages.dependencies[page] = dependencies;
        menuPages.aa[page]           = aaState;
        makePageRows(page, level, builds[page] == 1, built[page]);
        menuPages.unstamped[page] = pathsOnly; // (resolvePath's: its rows unstamped, built again when next used)
        if (!pathsOnly)
        {
            menuPages.stamping[page] = true;
            for (Item& item : built[page])
            {
                stampMode(item, page); // (menumerge: every row's mode tag, from its own, its cvar's or its page's)
            }
            menuPages.stamping[page] = false;
        }
        // The same row again, on the same line of the view; gone, the cursor kept where it was (on a
        // setting). Each panel's.
        const int n = static_cast<int>(built[page].size());
        for (int m = 0; m < menu::instanceSlots; m++)
        {
            if (m != currentMenu && !menuInstances[m].open)
            {
                continue;
            }
            const RowAnchor& anchor = anchors[m];
            int&             cursor = menuInstances[m].cursors[page];
            if (const int row = anchor.valid ? findRow(built[page], anchor) : -1; row >= 0)
            {
                cursor                         = row;
                menuInstances[m].scrolls[page] = q_max(row - anchor.line, 0);
            }
            cursor = CLAMP(0, cursor, q_max(n - 1, 0));
            // (A section's header is a place too while sections fold, but not where a page first opens: its first setting.)
            const auto rests = [&](const Item& item)
            { return item.kind == Item::Header ? foldsOn(page) && anchor.valid : selectable(item); };
            for (int i = cursor; n > 0 && !rests(built[page][cursor]) && i >= 0; i--)
            {
                cursor = rests(built[page][i]) ? i : cursor;
            }
            for (int i = cursor; n > 0 && !rests(built[page][cursor]) && i < n; i++)
            {
                cursor = rests(built[page][i]) ? i : cursor;
            }
        }
    }
    applyFolds(page, built[page]);
    applyFilter(page, built[page]);
    // Once the page is shown again (the menu reopened on it, its cursor restored): the cursor on Apply or Undo.
    if (page == pageIndex(pageWofsSights) && weaponOffsetsSightFocus && key_dest == key_menu && m_state == m_vr &&
        page == qvr::menu::currentPage())
    {
        // (Its row as the page recorded it, not found by its action's address: identical functions share one.)
        weaponOffsetsSightFocus = false;
        if (weaponOffsetsSightFocusRow >= 0 && weaponOffsetsSightFocusRow < static_cast<int>(built[page].size()))
        {
            ui().cursors[page] = weaponOffsetsSightFocusRow;
        }
    }
    // Never past the list's end: the rebuild above keeps the rows of the panels open, and a panel opened since (New
    // Panel copies the cursors) may find the list shorter than where its cursor was left.
    if (int& cursor = ui().cursors[page]; cursor >= static_cast<int>(built[page].size()))
    {
        cursor = q_max(static_cast<int>(built[page].size()) - 1, 0);
    }
    return built[page];
}
// NOLINTEND(clang-analyzer-security.ArrayBound)


// Where things go, in the menu's height (menuui::menuHeight: Quake's 200 on the desktop, more in
// a headset, Quake's 320 x 200 in its middle): the title at the top, the list under it, and the
// help under the list on pages with any: four lines, more (helpMaxLines) on a page whose rows'
// help is longer (helpBoxLines), the list a row shorter for each.
struct Layout
{
    int top;
    int listTop;
    int helpTop;
    int bottom;
};

constexpr int helpMaxWrapped = 64; // lines wrapped at most (the longest help is far shorter)

// The help's line, in characters: the canvas's width (the flat menu's is 420, a headset's 320 or more), 50 at most.
[[nodiscard]] int helpColumns()
{
    drawtransform_t t;
    Draw_GetCanvasTransform(CANVAS_MENU, &t);
    float cLeft, ct, cr, cb;
    Draw_GetTransformBounds(&t, &cLeft, &ct, &cr, &cb);
    return CLAMP(38, static_cast<int>((cr - cLeft - 16.f) / 8.f), 50);
}

// `text` word-wrapped to `columns`: the lines' count, and each line's start and length in `starts` and `lengths`
// (when given; helpMaxWrapped lines at most).
int wrapHelp(const char* text, int columns, int* starts = nullptr, int* lengths = nullptr)
{
    int         line = 0;
    const char* p    = text;
    // NOLINTNEXTLINE(clang-analyzer-security.ArrayBound): columns is 38..50 (helpColumns)
    while (*p && line < helpMaxWrapped)
    {
        while (*p == ' ')
        {
            p++;
        }
        if (!*p)
        {
            break;
        }
        int n = static_cast<int>(ZA_STRLEN(p));
        if (n > columns)
        {
            n = columns;
            while (n > 0 && p[n] != ' ')
            {
                n--;
            }
            if (n == 0)
            {
                n = columns;
            }
        }
        if (starts)
        {
            starts[line]  = static_cast<int>(p - text);
            lengths[line] = n;
        }
        p += n;
        line++;
    }
    return line;
}

[[nodiscard]] const char* itemHelp(const Item& item);

// The help box's lines on the page shown: its rows' longest help, wrapped (helpMinLines to helpMaxLines). Worked out
// again when the page, its rows or the line's width change, not every frame (MenuInstance::helpBox).
[[nodiscard]] int helpBoxLines()
{
    const int columns = helpColumns();
    if (ui().helpBox.page != ui().page || ui().helpBox.build != builds[ui().page] || ui().helpBox.columns != columns)
    {
        ui().helpBox.page    = ui().page;
        ui().helpBox.build   = builds[ui().page];
        ui().helpBox.columns = columns;
        int longest          = 0;
        for (const Item& item : menuPages.built[ui().page])
        {
            const char* help = itemHelp(item);
            longest          = help ? q_max(longest, wrapHelp(help, columns)) : longest;
        }
        ui().helpBox.lines = CLAMP(helpMinLines, longest, helpMaxLines);
    }
    return ui().helpBox.lines;
}

// The console page's left and right edges (menu x; vr_menu_console.inc).
void consoleEdges(float& left, float& right);

// How far right a page draws anywhere (menu x): its rows' scrollbar's box, its help box at its widest (drawHelp: centred,
// its paging bar right of it); Search's, the Map Library's and the console's keyboards and buttons.
// The Map Library's left and right edges (menu x): within the VR menu style's content column (menunav4, his item 7: it
// went past the column's right), else from x 12 (right of the corner's buttons) 490 across at most, in the canvas.
// The keyboard pages' left and right edges (menu x) in the VR menu style's content column: 4 inside its lines, its full
// width (the Map Library's, Search's). False without the column.
[[nodiscard]] bool columnEdges(float& left, float& right)
{
    if (float x0, x1, y0, y1; menuui::contentColumn(x0, x1, y0, y1))
    {
        left  = x0 + 4.f;
        right = za::fmax(left + 160.f, x1 - 4.f);
        return true;
    }
    return false;
}

void mapsEdges(float& left, float& right)
{
    if (columnEdges(left, right))
    {
        return;
    }
    drawtransform_t t;
    Draw_GetCanvasTransform(CANVAS_MENU, &t);
    float cLeft, ct, cr, cb;
    Draw_GetTransformBounds(&t, &cLeft, &ct, &cr, &cb);
    left  = za::fmax(cLeft + 4.f, 12.f);
    right = za::fmin(cr - 4.f, left + 490.f);
}

[[nodiscard]] float pageRight(PageRef build)
{
    if (build == pageMaps)
    {
        float left, right;
        mapsEdges(left, right);
        return right;
    }
    if (build == pageConsole)
    {
        float left, right;
        consoleEdges(left, right);
        return right;
    }
    if (build == pageSearch)
    {
        float left, right;
        return columnEdges(left, right) ? right : 12.f + 440.f; // (Search's: the column's width, menulayout4)
    }
    return za::fmax(static_cast<float>(scrollbarSpot() + 12), static_cast<float>((320 + 8 * helpColumns()) / 2 + 5));
}

[[nodiscard]] int rowTop(const za::Vector<Item>& list, int first, int i);
[[nodiscard]] int rowHeight(const za::Vector<Item>& list, int i);

[[nodiscard]] Layout layout()
{
    const int height = menuui::menuHeight();
    const int top    = (200 - height) / 2;
    if (menu::barePage())
    {
        // The start's own pages (menu::barePage): their rows in the middle, no help box (their lines say it).
        const auto& list = menuPages.built[ui().page];
        const int   n    = static_cast<int>(list.size());
        const int   rows = n > 0 ? rowTop(list, 0, n - 1) + rowHeight(list, n - 1) : 0;
        const int   at   = q_max(top + 4, 100 - rows / 2);
        return {top, at, top + height, top + height};
    }
    // The version label in the bottom right corner (vr_menubrand.cpp): where the page reaches under it (a flat screen's
    // narrower canvas), the page ends above it.
    int bottom = top + height;
    if (float labelLeft, labelTop;
        menuui::versionLabelClearance(labelLeft, labelTop) && pageRight(PageRef::at(ui().page)) > labelLeft)
    {
        bottom = q_min(bottom, static_cast<int>(za::floor(labelTop)));
    }
    // Under the title, or below the corner's buttons where they are over the rows (not left of them: a narrow panel),
    // and below the status box in the top right corner where the page reaches under it (Search and the Map Library,
    // from x 12 440 and 460 across; the other pages to their scrollbar).
    // (Under the page's name, at the top: menulayout3, his item 22, no vanilla "OPTIONS" plaque over it.)
    int         listTop = menuui::toolbarBeside()
                              ? top + pageListOfs
                              : q_max(top + pageListOfs, static_cast<int>(za::ceil(menuui::toolbarBottom())) + 2);
    const auto  build   = PageRef::at(ui().page);
    const float right   = build == pageMaps || build == pageSearch ? pageRight(build)
                                                                   : static_cast<float>(scrollbarSpot() + 12);
    listTop             = q_max(listTop, static_cast<int>(za::ceil(menuui::statusBottom(right))) + 2);
    // (A refused page's note in the name's place under the trail: the rows under it, not under it over the first,
    // menulayout4.)
    listTop = q_max(listTop, pageTitleBottom(top) + (refusedNoteShown() && !pageTitleDrawn() ? 8 : 0));
    return {top, listTop, bottom - 4 - 8 * helpBoxLines(), bottom};
}

[[nodiscard]] bool hasHelp(const za::Vector<Item>& list)
{
    for (const Item& item : list)
    {
        if (item.helpText || item.extendable || item.kind == Item::Slider) // (a slider's help: its fine steps at least)
        {
            return true;
        }
    }
    return false;
}

// A VR page's rows' leftmost text (menu x), for the corner's buttons (menu::contentLeft): each label right-aligned
// to the values' column (drawItem: midPos - 28 - its width), headers and lines of information centred (these 40
// characters at most). Kept per page and build (MenuInstance::rowsLeft).
[[nodiscard]] bool iconRowOn(const Item& item); // (vr_menu_icons.inc: an icon picker's row, its leftmost picture)
[[nodiscard]] int  iconRowLeft(const Item& item);

// A section header's letters and characters as drawn (menupause, his note 2026-12-03: on the Checklist page "the
// shortcut sidebar to the left becomes icon only [...] but there is more than enough space"): the checklist's long
// sub-headings ("## ..." lines, 130 characters) ran far past the content column, and the corner's buttons kept left of
// them. One wider than the column (vr_menu_column_width, menuui::contentColumn; less its fold arrow each side) shrinks
// to fit, Quake's 8 pixels at the least, and past that is cut short with "..". (A world panel's: as before.)
struct HeaderFit
{
    int  dim{8};
    int  len{0};
    bool cut{false};
};

[[nodiscard]] HeaderFit headerFit(const Item& item, bool world)
{
    HeaderFit f{letterSize(item), item.label ? static_cast<int>(ZA_STRLEN(item.label)) : 0, false};
    float     x0, x1, y0, y1;
    if (world || f.len <= 0 || !menuui::contentColumn(x0, x1, y0, y1))
    {
        return f;
    }
    const int room = static_cast<int>(x1 - x0) - 2 * (f.dim + 10);
    if (f.dim * f.len <= room)
    {
        return f;
    }
    f.dim = za::max(8, room / f.len);
    if (f.dim * f.len > room)
    {
        f.len = za::max(4, room / f.dim);
        f.cut = true;
    }
    return f;
}

[[nodiscard]] int pageRowsLeft()
{
    if (ui().rowsLeft.page != ui().page || ui().rowsLeft.build != builds[ui().page])
    {
        ui().rowsLeft.page  = ui().page;
        ui().rowsLeft.build = builds[ui().page];
        int left            = 0;
        for (const Item& item : menuPages.built[ui().page])
        {
            const HeaderFit head = item.kind == Item::Header ? headerFit(item, false) : HeaderFit{};
            const int       len  = item.kind == Item::Header ? head.len
                                   : item.label              ? static_cast<int>(ZA_STRLEN(item.label))
                                                             : 0;
            const int dim = item.kind == Item::Header ? head.dim : item.look != Item::Normal ? letterSize(item) : 8;
            const int x   = item.kind == Item::Header
                                ? (320 - dim * len) / 2 - dim - 10 // (its fold arrow and bar left of it)
                            : iconRowOn(item) ? iconRowLeft(item)
                            : item.kind == Item::Info || item.look == Item::Button
                                ? 0
                                : midPos - 28 - dim * len;
            // (a setting's room for its "changed" mark left of its label: drawItem)
            const bool marked = item.cvar && item.kind != Item::Action && item.kind != Item::Header &&
                                item.kind != Item::Info;
            left              = q_min(left, marked ? x - 10 : x);
        }
        ui().rowsLeft.left = left;
    }
    return ui().rowsLeft.left;
}

// The rows' heights: 8 pixels each, a section's header (and the first, under the title) with a gap above it
// (vr_menu_section_gap, in rows: 0 to 2). The list scrolls a row at a time, so how many rows show depends on where it
// is scrolled to (the headers among them); each function below takes the gaps into account.
[[nodiscard]] int sectionGap()
{
    return static_cast<int>(za::round(CLAMP(0.f, vr_menu_section_gap.value, 2.f) * 8.f));
}

// Menu Look's sizes (archive/ROUND25.md, "Menu look"): a row's letters over Quake's 8 pixels. A section's header bigger
// (vr_menu_header_scale), the footer's sections smaller (Item::Minor: vr_menu_minor_scale), Run Setup's Difficulty
// and Start bigger (Item::Big, Item::Button: vr_runsetup_big).
[[nodiscard]] float lookScale(const Item& item)
{
    switch (item.look)
    {
        case Item::Minor:
        case Item::Note:
            return CLAMP(0.5f, vr_menu_minor_scale.value, 1.f);
        case Item::Lead:
            return CLAMP(1.f, vr_menu_group_scale.value, 2.f);
        case Item::Big:
        case Item::Button:
            return CLAMP(1.f, vr_runsetup_big.value, 2.f);
        default:
            return item.kind == Item::Header
                       ? (worldPanelShown() ? CLAMP(1.f, vr_flat_wuitext_title.value, 3.f)
                                            : CLAMP(1.f, vr_menu_header_scale.value, 2.f))
                       : 1.f;
    }
}

// Its letters' size, pixels.
[[nodiscard]] int letterSize(const Item& item)
{
    return static_cast<int>(za::round(8.f * lookScale(item)));
}

// A row's height unfolded: 8, its letters' for a footer's or a big row, a button's with room round its label. A header
// stays 8 high: its bigger letters reach up into the gap above it (rowGap).
[[nodiscard]] int iconRowHeight(const Item& item); // (vr_menu_icons.inc)

[[nodiscard]] int rowOwnHeight(const Item& item);

[[nodiscard]] int fullHeight(const Item& item)
{
    return za::max(rowOwnHeight(item), item.minHeight);
}

[[nodiscard]] int rowOwnHeight(const Item& item)
{
    if (iconRowOn(item))
    {
        return iconRowHeight(item);
    }
    if (item.look == Item::Button)
    {
        return letterSize(item) + 8;
    }
    if (item.kind == Item::Header)
    {
        return item.look == Item::Minor ? letterSize(item) : 8;
    }
    return item.look == Item::Normal ? 8 : letterSize(item);
}

// How far open row `i` is as drawn (0 folded .. 1; animated: stepFolds). A header's: its arrow's turn (its own height
// never changes).
[[nodiscard]] float rowOpen(const za::Vector<Item>& list, int i)
{
    const int page = ui().page;
    // (A world panel: no folds, nor the menu's animation of the same page's folds.)
    if (!worldPanelShown() && &list == &menuPages.built[page] && folds.openBuild[page] == builds[page] &&
        folds.open[page].size() == list.size())
    {
        return folds.open[page][static_cast<za::SizeT>(i)];
    }
    return list[i].folded ? 0.f : 1.f;
}

[[nodiscard]] int rowHeight(const za::Vector<Item>& list, int i)
{
    if (list[i].hidden)
    {
        return 0; // (left out by the filter panel)
    }
    const float open = list[i].kind == Item::Header ? 1.f : rowOpen(list, i);
    return open >= 1.f ? fullHeight(list[i]) : static_cast<int>(za::round(static_cast<float>(fullHeight(list[i])) * open));
}

// The space above row `i`: a section's header's (vr_menu_section_gap, and its bigger letters' room; a footer's
// smaller), a button's (Run Setup's Start: a gap of its own, apart from the section above it).
[[nodiscard]] int rowGap(const za::Vector<Item>& list, int i)
{
    const Item& item = list[i];
    if (item.hidden)
    {
        return 0;
    }
    if (item.kind == Item::Header)
    {
        return item.look == Item::Minor ? static_cast<int>(za::round(static_cast<float>(sectionGap()) * lookScale(item)))
                                        : sectionGap() + letterSize(item) - 8;
    }
    if (item.look == Item::Lead && i > 0 && list[i - 1].kind != Item::Header)
    {
        // A group's (Select Campaign's campaign) space above it, closing as it folds.
        return static_cast<int>(za::round(CLAMP(0.f, vr_menu_group_gap.value, 16.f) * rowOpen(list, i)));
    }
    return item.look == Item::Button && rowOpen(list, i) > 0.f ? sectionGap() + 6 : 0;
}

// The fold animation: each row of the page shown moved towards open or folded (vr_menu_fold_time), at most once a
// frame; a page built anew starts as it is.
void stepFolds(int page, const za::Vector<Item>& list)
{
    za::Vector<float>& open  = folds.open[page];
    const double       now   = realtime;
    const bool         fresh = folds.openBuild[page] != builds[page] || open.size() != list.size();
    const float        dt    = static_cast<float>(now - folds.stepped[page]);
    folds.stepped[page]      = now;
    folds.openBuild[page]    = builds[page];
    if (fresh)
    {
        open.clear();
    }
    for (za::SizeT i = 0; i < list.size(); i++)
    {
        const float target = list[i].folded ? 0.f : 1.f;
        if (fresh)
        {
            open.pushBack(target);
            continue;
        }
        open[i] = VR_MenuFoldStep(open[i], target, dt);
    }
}

// The list's height (pixels from listTop): down to the help's box, or the menu's bottom.
[[nodiscard]] int listSpace(const za::Vector<Item>& list)
{
    const Layout l = layout();
    return (hasHelp(list) ? l.helpTop - 4 : l.bottom - 8) - l.listTop;
}

// How many rows show from row `first` on (as many as fit, at least one; 0 past the list's end).
[[nodiscard]] int rowsFrom(const za::Vector<Item>& list, int first)
{
    const int space = listSpace(list);
    const int n     = static_cast<int>(list.size());
    int       y     = 0;
    int       rows  = 0;
    for (int i = q_max(first, 0); i < n; i++)
    {
        y += rowGap(list, i) + rowHeight(list, i);
        if (y > space)
        {
            break;
        }
        rows++;
    }
    return first < n ? q_max(rows, 1) : 0;
}

// Row i's top (pixels below listTop) with the list scrolled to `first` (i >= first): its gap included.
[[nodiscard]] int rowTop(const za::Vector<Item>& list, int first, int i)
{
    int y = 0;
    for (int k = first; k < i; k++)
    {
        y += rowGap(list, k) + rowHeight(list, k);
    }
    return y + rowGap(list, i);
}

// The scroll that shows row `last` at the list's bottom: the first row of as many as fit up to it.
[[nodiscard]] int scrollShowing(const za::Vector<Item>& list, int last)
{
    const int space = listSpace(list);
    int       y     = rowGap(list, last) + rowHeight(list, last);
    int       first = last;
    while (first > 0 && y + rowGap(list, first - 1) + rowHeight(list, first - 1) <= space)
    {
        first--;
        y += rowGap(list, first) + rowHeight(list, first);
    }
    return first;
}

[[nodiscard]] int maxScroll(const za::Vector<Item>& list);

// The scroll that puts row `i` in the middle of the list (as near as the rows above it allow; a Search result's row).
[[nodiscard]] int scrollCentring(const za::Vector<Item>& list, int i)
{
    const int half  = (listSpace(list) - rowGap(list, i) - rowHeight(list, i)) / 2;
    int       y     = 0;
    int       first = i;
    while (first > 0 && y + rowGap(list, first) + rowHeight(list, first - 1) <= half)
    {
        y += rowGap(list, first) + rowHeight(list, first - 1);
        first--;
    }
    return q_min(first, maxScroll(list));
}

// The furthest the list scrolls (0: it fits).
[[nodiscard]] int maxScroll(const za::Vector<Item>& list)
{
    return list.empty() ? 0 : scrollShowing(list, static_cast<int>(list.size()) - 1);
}

// The rows shown on the page as it is scrolled now.
[[nodiscard]] int visibleRows(const za::Vector<Item>& list)
{
    return rowsFrom(list, ui().scrolls[ui().page]);
}

// Row i's top (pixels below listTop) with the list scrolled to `first`, a row above it too (negative: above the list).
[[nodiscard]] int rowTopFrom(const za::Vector<Item>& list, int first, int i)
{
    if (i >= first)
    {
        return rowTop(list, first, i);
    }
    int y = rowGap(list, i);
    for (int k = i; k < first; k++)
    {
        y -= rowGap(list, k) + rowHeight(list, k);
    }
    return y;
}

// Smooth scrolling (vr_menu_smooth_scroll; menulayout4, his item 12: "smooth (but fast) scrolling in the menus", on by
// default): how far (menu pixels) the page's rows are drawn from where `scroll` puts them. A change of the scroll (the
// wheel, the stick, the keys, the bar dragged, a row selected off the page) adds its distance (a page's height at
// most), which closes on 0 at vr_menu_smooth_scroll_speed a second; another page, the page rebuilt or the setting off:
// 0. Only the drawing lags: the scroll, the cursor and what a click takes are where the scroll puts them.
template <class Distance>
[[nodiscard]] int scrollLag(int n, int scroll, int space, Distance distance)
{
    MenuInstance& u  = ui();
    const float   dt = CLAMP(0.f, static_cast<float>(realtime - u.lagStepped), 0.1f);
    u.lagStepped     = realtime;
    if (vr_menu_smooth_scroll.value == 0.f || u.page != u.lagPage || builds[u.page] != u.lagBuild || u.lagScroll > n ||
        scroll > n)
    {
        u.scrollLag = 0.f;
    }
    else if (scroll != u.lagScroll)
    {
        const int   d    = distance(q_min(scroll, u.lagScroll), q_max(scroll, u.lagScroll));
        const float most = static_cast<float>(q_max(space, 8));
        u.scrollLag      = CLAMP(-most, u.scrollLag + static_cast<float>(scroll > u.lagScroll ? d : -d), most);
    }
    u.lagPage   = u.page;
    u.lagBuild  = builds[u.page];
    u.lagScroll = scroll;
    u.scrollLag *= za::exp(-CLAMP(1.f, vr_menu_smooth_scroll_speed.value, 200.f) * dt);
    if (za::fabs(u.scrollLag) < 0.5f)
    {
        u.scrollLag = 0.f;
    }
    return static_cast<int>(za::round(u.scrollLag));
}

// The rows the list's height holds (the scrollbar's track).
[[nodiscard]] int trackRows(const za::Vector<Item>& list)
{
    return q_max(listSpace(list) / 8, 1);
}

// The first and last places the cursor steps to (a header among them while sections fold).
[[nodiscard]] int firstSelectable(const za::Vector<Item>& list)
{
    for (int i = 0; i < static_cast<int>(list.size()); i++)
    {
        if (navigable(list[i]))
        {
            return i;
        }
    }
    return 0;
}

// The first setting outside a folded section (where a page opens), else the first place.
[[nodiscard]] int firstSetting(const za::Vector<Item>& list)
{
    for (int i = 0; i < static_cast<int>(list.size()); i++)
    {
        if (selectable(list[i]) && !list[i].folded && !list[i].hidden)
        {
            return i;
        }
    }
    return firstSelectable(list);
}

void moveCursor(const za::Vector<Item>& list, int dir)
{
    const int n      = static_cast<int>(list.size());
    int&      cursor = ui().cursors[ui().page];
    int       i      = cursor;
    do
    {
        i = (i + dir + n) % n;
    } while (!navigable(list[i]) && i != cursor);
    cursor = i;
}

[[nodiscard]] int lastSelectable(const za::Vector<Item>& list)
{
    for (int i = static_cast<int>(list.size()) - 1; i >= 0; i--)
    {
        if (navigable(list[i]))
        {
            return i;
        }
    }
    return 0;
}

// The mouse wheel on a page with a scroll bar (his note 2026-11-13: "the wheel scrolls the bar ... instead of moving
// item by item"): the page scrolled by vr_menu_wheel_scroll's part of its rows shown (folded rows not counted), the
// cursor kept on the page (onto its first place scrolling down, its last scrolling up, where it went off). False when
// the page fits or the setting is 0 (the wheel moves the cursor a row, as before).
bool wheelScroll(const za::Vector<Item>& list, int dir)
{
    const int most = maxScroll(list);
    const int step = menuui::wheelRows(visibleRows(list));
    if (most <= 0 || step <= 0)
    {
        return false;
    }
    int&      scroll = ui().scrolls[ui().page];
    int&      cursor = ui().cursors[ui().page];
    const int n      = static_cast<int>(list.size());
    int       s      = scroll;
    for (int moved = 0; moved < step;)
    {
        const int t = s + dir;
        if (t < 0 || t > most)
        {
            break;
        }
        s = t;
        if ((list[s].kind == Item::Header && !list[s].hidden) || rowHeight(list, s) > 0)
        {
            moved++;
        }
    }
    scroll        = s;
    const int end = q_min(n, s + rowsFrom(list, s));
    if (cursor < s || cursor >= end)
    {
        for (int k = 0; k < end - s; k++)
        {
            const int i = dir > 0 ? s + k : end - 1 - k;
            if (navigable(list[i]))
            {
                cursor = i;
                break;
            }
        }
    }
    return true;
}

// The page's position to keep (vr_menu_positions): none while it is at its top (as it opens anyway).
void noteLeft(int p, const za::Vector<Item>& list)
{
    ui().leftAnchors[p] = ui().cursors[p] == firstSelectable(list) && ui().scrolls[p] == 0
                              ? RowAnchor{}
                              : anchorOf(list, ui().cursors[p], ui().scrolls[p]);
}

// Shows `target`, with its cursor on a setting: where it was left (pages built anew as they are
// shown, for what the hand holds now, keep the same row by its label).
void closeDropDown(); // (the drop-down lists, below: a page shown closes the one open)

// The page a Search result opened (vr_menu_search.inc): Back from it returns to the results (Options' Back too);
// -1 once elsewhere.
// Pages for one panel at a time (MULTI_MENU.md, stage 3): what they edit or stage is one, not a setting each row reads
// as it draws (the weapon and hotspot edited and Align Sights' pending result, Body Calibration's, the checklist's
// notes, the retro textures applied to the checked categories, a take reviewed, the keyboard pages' text input).
// Another panel is refused them while one shows them. 0: any page; else its group (the Weapon Offsets pages are one).
[[nodiscard]] int oneViewerGroup(int page)
{
    if (page < 0 || page >= pageCount)
    {
        return 0;
    }
    const PageRef b = PageRef::at(page);
    return weaponOffsetsPage(b)       ? 1
           : b == pageBodyCalibration ? 2
           : b == pageChecklist       ? 3
           : b == pageRetroAll        ? 4
           : b == pageSearch          ? 5
           : b == pageConsole         ? 6
           : b == pageMaps            ? 7
           : b == pageReviewTakes || b == pageReviewTake
               ? 8
               : 0;
}

// The page a panel shows (its VR page; -1: another menu, or closed).
[[nodiscard]] int instancePage(int i)
{
    const MenuInstance& m     = menuInstances[i];
    const int           state = i == currentMenu ? static_cast<int>(m_state) : m.quakeState;
    const bool          open  = i == 0 ? key_dest == key_menu && state != m_none : m.open;
    return open && (state == m_vr || state == m_confirm) ? m.page : -1;
}

// The other panel showing a page of `page`'s group for one panel at a time (-1: none, or any page).
[[nodiscard]] int pageTakenBy(int page)
{
    const int group = oneViewerGroup(page);
    for (int i = 0; group && i < menu::instanceCount; i++)
    {
        if (i != currentMenu && oneViewerGroup(instancePage(i)) == group)
        {
            return i;
        }
    }
    return -1;
}

void showPage(int target)
{
    closeDropDown();
    if (const int by = pageTakenBy(target); by >= 0)
    {
        // (Its title says so a moment: VR_Menu_Draw.)
        ui().refusedPage = target;
        ui().refusedTime = realtime;
        ui().refusedBy   = by;
        // NOLINTNEXTLINE(clang-analyzer-security.ArrayBound): pageTakenBy >= 0: target is a page
        Con_Printf("%s: open in panel %d (one panel at a time)\n", pages[target].title, by + 1);
        qvr::menuui::uiSound(qvr::menuui::UiSound::Move);
        return;
    }
    ui().nameEdit = {};
    ui().page     = target;
    notePage(target);
    weightPageShown(PageRef::at(ui().page)); // a weight page: what is in the hand now
    if (weaponOffsetsPage(PageRef::at(ui().page)))
    {
        weaponOffsetsStale = true; // the weapon in hand now
    }
    if (ui().page == pageIndex(pageReviewTakes))
    {
        motion::review::invalidate(); // takes recorded, evaluated or moved since
    }
    // Built again each time it is shown (its row kept): rows that depend on anything not checked in items() (what is
    // changed now: Changed Settings; a state a builder reads) are as they are now, not as when the page was last built
    // (by Search, a menu path or Changed Settings, which build every page).
    menuPages.done[ui().page] = false;
    const auto& list          = items(ui().page);
    // (Its row left out by the filter panel, the other mode's under Hide among them: the first row shown, not that row
    // kept shown as a path's or Search's is (filterKeepCursor), menuvis3: Weapon Grip's, the Weapons page's first row,
    // was shown greyed under Hide.)
    if (const Item& at = list[ui().cursors[ui().page]]; at.hidden || (!selectable(at) && !navigable(at)))
    {
        ui().cursors[ui().page] = firstSetting(list); // (a setting in a folded section stays: unfoldAtCursor)
    }
    noteLeft(ui().page, list);
    ui().visits[ui().page] = ++ui().visitCount;
}

bool slotPage(PageRef build)
{
    return weaponOffsetsPage(build) || build == pageWeaponWeights || build == pageHeldObjectOffsets ||
           build == pageHeldObjectWeights;
}

// Reset All to Defaults: armed by a first press, done by a second within 3 seconds. Every saved Quake VR setting (vr_*)
// back to its default (the shipped one, vr_defaults.cfg's), and the others on this page (volume, music, default speed,
// anti-aliasing).
void resetAll()
{
    if (!ui().resetAllArmed || realtime - ui().resetAllArmedTime > 3.0)
    {
        ui().resetAllArmed       = true;
        ui().resetAllArmedTime   = realtime;
        menuPages.done[PageMain] = false; // its label: Press Again to Reset All
        return;
    }
    ui().resetAllArmed       = false;
    menuPages.done[PageMain] = false;
    za::Vector<cvar_t*> reset;
    for (int p = 0; p < pageCount; p++)
    {
        if (!vrSettingsPage(p))
        {
            continue;
        }
        for (const Item& item : items(p))
        {
            cvar_t* vars[rowCvarsMax];
            const int nv = rowCvars(item, vars); // (one of Ironwail's options on these pages: every setting its row sets)
            for (int k = 0; k < nv; k++)
            {
                if (!wrapperCvar(*vars[k]))
                {
                    reset.pushBack(vars[k]);
                }
            }
        }
    }
    for (cvar_t* var = Cvar_FindVarAfter("", CVAR_ARCHIVE); var; var = Cvar_FindVarAfter(var->name, CVAR_ARCHIVE))
    {
        if (!q_strncasecmp(var->name, "vr_", 3))
        {
            reset.pushBack(var);
        }
    }
    int n = 0;
    for (cvar_t* var : reset)
    {
        if (var->default_string && !keptOnResetAll(*var) && !serverrules::locked(var) &&
            !sameSettingValue(var->string, var->default_string)) // ("0.50" is its "0.5": not counted, as not saved)
        {
            Con_DPrintf("Reset All to Defaults: %s \"%s\" (was \"%s\")\n", var->name, var->default_string, var->string);
            Cvar_SetQuick(var, var->default_string);
            n++;
        }
    }
    Con_Printf("Reset All to Defaults: %d settings back to their defaults\n", n);
    qvr::menuui::uiSound(qvr::menuui::UiSound::Select);
}

void resetThisPage()
{
    if (ui().resetArmedPage != ui().page || realtime - ui().resetArmedTime > 3.0)
    {
        ui().resetArmedPage       = ui().page;
        ui().resetArmedTime       = realtime;
        menuPages.done[ui().page] = false; // its label: Press Again to Reset
        return;
    }
    ui().resetArmedPage = -1;
    int n               = 0;
    for (const Item& item : items(ui().page))
    {
        if (item.vrHidden && vrActive())
        {
            continue; // (vrfps: a row VR never shows keeps the flat screen's value)
        }
        n += resetRow(item); // (one of Ironwail's options: every setting its row changes)
    }
    Con_Printf("VR: %s: %d setting%s back to %s default\n", pages[ui().page].title, n, n == 1 ? "" : "s", n == 1 ? "its" : "their");
    if (slotPage(PageRef::at(ui().page)))
    {
        slotPageReset(PageRef::at(ui().page));
    }
    if (PageRef::at(ui().page) == pageArmedGrips)
    {
        aggrip::resetShown(); // (its sliders show a grip: that grip's shipped default, not the sliders' own zeros)
    }
    menuPages.done[ui().page] = false;
}

const char* changedNone()
{
    return "Nothing changed from the defaults.";
}

// Changed Settings: every setting changed from its default, under its home page's title, as its home shows it (its
// range, its choices, its help): from every page, whatever Menu Detail shows.
za::Vector<Item> pageChanged()
{
    za::Vector<Item>          list;
    za::Vector<const cvar_t*> seen;
    const int                 was = levelOverride;
    levelOverride                 = LevelDeveloper;
    for (int p = 0; p < pageCount; p++)
    {
        if (p == pageIndex(pageChanged) || shortcutList(p) || p == pageIndex(pageShortcuts))
        {
            continue;
        }
        bool headed = false;
        for (const Item& item : items(p))
        {
            // (A weapon's or prop's value: under its name, below.)
            if (!item.cvar || item.kind == Item::Action || !rowChanged(item) || wrapperCvar(*item.cvar) ||
                slotValue(*item.cvar) ||
                za::anyOf(seen.begin(), seen.end(), [&](const cvar_t* v) { return v == item.cvar; }))
            {
                continue;
            }
            if (!headed)
            {
                list.pushBack(header(pages[p].title));
                headed = true;
            }
            Item copy  = item;
            copy.level = LevelStandard;
            list.pushBack(ZA_MOVE(copy));
            seen.pushBack(item.cvar);
        }
    }
    levelOverride = was;
    // Every weapon's and prop's changed values (not just the held one's), each under its name; the slot pages, built
    // for them, built for the hands again when next shown.
    listSlotChanges(list, seen);
    for (int p = 0; p < pageCount; p++)
    {
        if (slotPage(PageRef::at(p)))
        {
            menuPages.done[p] = false;
        }
    }
    if (list.empty())
    {
        list.pushBack(info(changedNone));
    }
    return list;
}

za::Vector<Item> pageShortcuts()
{
    return {header("My settings"),
            open("Favorites", pageIndex(pageFavorites))
                .help("Select the star beside a setting, press Insert or hold LB and press X to pin or unpin it. Edit pinned settings here."),
            open("Recently Changed", pageIndex(pageRecentSettings)).help("The last 30 distinct menu settings you adjusted."),
            open("Modified Settings", pageIndex(pageChanged))
                .help("Select the * to reset one setting. Reset This Page asks twice before restoring all listed settings."),
            open("Recently Visited", pageIndex(pageRecentPages)).help("Return to one of the last eight pages."),
            header("Visibility"),
            row(opt::vr_menu_level)
                .help("Standard shows common settings. Advanced adds fine control. Developer adds diagnostics and tuning. Search finds hidden settings too."),
            info([]() -> const char*
    {
        return menuLevel() == LevelStandard   ? "Advanced and Developer settings hidden"
               : menuLevel() == LevelAdvanced ? "Developer settings hidden"
                                              : "All detail levels visible";
    })};
}

za::Vector<Item> pageRecentPages()
{
    za::Vector<Item> out;
    if (ui().page == pageIndex(pageRecentPages))
        for (const auto& title : menuPages.visits)
            for (int p = 0; p < pageCount; p++)
                if (title == pages[p].title && !shortcutList(p) && p != pageIndex(pageShortcuts) &&
                    pages[p].level <= menuLevel())
                {
                    out.pushBack(open(pages[p].title, p));
                    break;
                }
    if (out.empty())
        out.pushBack(open("Open Options", PageMain).help("No recent pages at this Menu Detail level."));
    return out;
}

// Pins and recent edits store cvar|page title. Keep the saved page if possible. For moved rows,
// check only that page's destinations, never the entire menu tree or a debug copy of the setting.
const Item* shortcutItem(int source, za::StringView name)
{
    const auto find = [name](int page) -> const Item*
    {
        for (const Item& item : items(page))
            if (canFavorite(item, page) && name == item.cvar->name && !(item.vrHidden && vrActive()))
                return &item;
        return nullptr;
    };
    if (const Item* item = find(source))
        return item;
    struct Move
    {
        int from, to;
    };
    static constexpr Move moves[] = {
        {pageIndex(pageVrsBodyEquipment), pageIndex(pageVrsHeightHands)},
        {pageIndex(pageVrsBodyEquipment), pageIndex(pageBody)},
        {pageIndex(pageVrsBodyEquipment), pageIndex(pageFlashlight)},
        {pageIndex(pageVrsBodyEquipment), pageIndex(pageReloading)},
        {pageIndex(pageVrsHolsters), pageIndex(pageHolsterOffsets)},
        {pageIndex(pageVrsLocoControls), pageIndex(pageLocomotionSettings)},
        {pageIndex(pageVrsLocoControls), pageIndex(pageSwimSettings)},
        {pageIndex(pageControlsDesktop), pageIndex(pageDesktopCamera)},
        {pageIndex(pageVrsWeaponsBulletTime), pageIndex(pageAimingSettings)},
        {pageIndex(pageVrsWeaponsBulletTime), pageIndex(pageDamage)},
        {pageIndex(pageVrsWeaponsBulletTime), pageIndex(pageBulletTime)},
        {pageIndex(pageVrsGameplay), pageIndex(pageVrsWeaponsBulletTime)},
        {pageIndex(pageVrsGameplay), pageIndex(pageGameplay)},
        {pageIndex(pageVrsGameplay), pageIndex(pageEnemyWeapons)},
        {pageIndex(pageVrsGameplay), pageIndex(pageEnemyMelee)},
        {pageIndex(pageVrsGameplay), pageIndex(pageHoldingEnemies)},
        {pageIndex(pageVrsGameplay), pageIndex(pageEmbeddedBlades)},
        {pageIndex(pageVrsGameplay), pageIndex(pageStamina)},
        {pageIndex(pageVrsGameplay), pageIndex(pageMeleeSettings)},
        {pageIndex(pageCoopSettings), pageIndex(pageCoopResources)},
        {pageIndex(pageVrsAppearance), pageIndex(pageAppearanceDetails)},
        {pageIndex(pageVrsAppearance), pageIndex(pageGhostHands)},
        {pageIndex(pageAppearanceDetails), pageIndex(pageGhostHands)},
        {pageIndex(pageAppearanceDetails), pageIndex(pageVrsAppearance)},
        {pageIndex(pageVrsHudHapticsSound), pageIndex(pageHudDetails)},
        {pageIndex(pageVrsHudHapticsSound), pageIndex(pageVrsAppearance)},
        {pageIndex(pageVrsHudHapticsSound), pageIndex(pageSoundDetails)},
        {pageIndex(pageVoiceChat), pageIndex(pageSoundDetails)},
        {pageIndex(pageSaves), pageIndex(pageSaveDetails)},
        {pageIndex(pageVrsDisplayGraphics), pageIndex(pageDisplayDetails)},
        {pageIndex(pageVrsDisplayGraphics), pageIndex(pageAmbientDetails)},
        {pageIndex(pageVrsDisplayGraphics), pageIndex(pageGraphics)},
        {pageIndex(pageVrsDisplayGraphics), pageIndex(pageGraphicsSurfaces)},
        {pageIndex(pageVrsDisplayGraphics), pageIndex(pageGraphicsPost)},
        {pageIndex(pageLocomotionSettings), pageIndex(pageDesktopWeapons)},
        {pageIndex(pageLocomotionSettings), pageIndex(pageDesktopHandling)},
        {pageIndex(pageLocomotionSettings), pageIndex(pageDesktopCamera)},
        {pageIndex(pageLocomotionSettings), pageIndex(pageLighter)},
        {pageIndex(pageLocomotionSettings), pageIndex(pageHudDetails)},
        {pageIndex(pageLocomotionSettings), pageIndex(pageCrosshairSettings)},
    };
    for (const Move& move : moves)
    {
        if (move.from == source)
            if (const Item* item = find(move.to))
                return item;
    }
    return nullptr;
}

// Resolve saved pages for the list and the cached sidebar count. Missing settings are skipped.
za::Vector<Item> shortcutRows(int page, const ShortcutNames& names)
{
    za::Vector<Item> out;
    if ((ui().page == page || page == pageIndex(pageFavorites)) && !names.empty())
    {
        const int was = levelOverride;
        levelOverride = LevelDeveloper;
#ifndef QVR_RELEASE
        const bool oldUnfiltered = tunablesPageUnfiltered;
        tunablesPageUnfiltered   = true;
#endif
        for (const auto& key : names)
        {
            const za::StringView name = shortcutName(key);
            if (name.empty() ||
                za::anyOf(out.begin(), out.end(), [&](const Item& item) { return name == item.cvar->name; }))
                continue;
            const auto title = za::StringView{key}.substrByPosLen(name.size() < key.size() ? name.size() + 1 : key.size());
            for (int p = 0; p < pageCount; p++)
            {
                if (title != pages[p].title || shortcutList(p) || p == pageIndex(pageChanged) ||
                    p == pageIndex(pageShortcuts))
                    continue;
                if (const Item* item = shortcutItem(p, name))
                {
                    Item copy   = *item;
                    copy.level  = LevelStandard;
                    copy.hidden = false;
                    out.pushBack(ZA_MOVE(copy));
                }
                break;
            }
        }
#ifndef QVR_RELEASE
        tunablesPageUnfiltered = oldUnfiltered;
#endif
        levelOverride = was;
    }
    if (page == pageIndex(pageFavorites))
        menuPages.resolvedFavorites = static_cast<int>(out.size());
    if (out.empty())
        out.pushBack(open("Open Options", PageMain)
                         .help(page == pageIndex(pageFavorites)
                                   ? "Select the star beside a setting to pin it. Use Insert or hold LB and press X."
                                   : "No settings changed yet. Adjust a setting in Options to see it here."));
    return out;
}

za::Vector<Item> pageFavorites()
{
    return shortcutRows(pageIndex(pageFavorites), menuPages.favorites);
}
za::Vector<Item> pageRecentSettings()
{
    return shortcutRows(pageIndex(pageRecentSettings), menuPages.edits);
}

void openPage(int target)
{
    navSyncTop();
    navPush(target);
    showPage(target);
    qvr::menuui::uiSound(qvr::menuui::UiSound::Select);
}

// The page listing `p` in the menus' tree (Options: itself).
[[nodiscard]] int homeOf(int p)
{
    return pageHomes.of[p];
}

// A root of the tree, the main menu's child (Options, Advanced Settings, the Map Library: menunav4).
[[nodiscard]] bool treeRoot(int p)
{
    return homeOf(p) == p;
}

// A page's name as the breadcrumb trail shows it (menunav4, his item 2): its title without a page above it's name
// before " - " ("Options - Player Appearance" under Options: "Player Appearance"; "Ragdoll Tool - Motors": "Motors").
// The titles themselves stay as they are: Search, the menu paths and vr_menu_positions find a page by its title.
[[nodiscard]] const char* pageShownTitle(int p)
{
#ifndef QVR_RELEASE
    if (const char* submenu = tunablesTitle(p))
    {
        return submenu; // (a Tunables submenu: the one shown)
    }
#endif
    const char* title = pages[p].title;
    for (int a = p, steps = 0; !treeRoot(a) && steps < pageCount; steps++)
    {
        a              = homeOf(a);
        const size_t n = ZA_STRLEN(pages[a].title);
        if (!q_strncasecmp(title, pages[a].title, n) && !ZA_STRNCMP(title + n, " - ", 3) && title[n + 3])
        {
            return title + n + 3;
        }
    }
    return title;
}

using TreeChain = za::SmallVector<int, 8>;

// `target` and the pages above it in the tree, from the top (its root first; `withOptions`: Options too where it is
// that root, else it is left out: the VR pages' usual bottom).
[[nodiscard]] TreeChain treeChain(int target, bool withOptions)
{
    TreeChain chain;
    for (int p = target; static_cast<int>(chain.size()) < pageCount; p = homeOf(p))
    {
        if (p == PageMain && !withOptions && p != target)
        {
            break;
        }
        chain.pushBack(p);
        if (treeRoot(p))
        {
            break;
        }
    }
    for (za::SizeT i = 0; i < chain.size() / 2; ++i)
    {
        za::genericSwap(chain[i], chain[chain.size() - 1 - i]);
    }
    return chain;
}

// Opens `target` as from its place in the tree (menu_vr <n>), from Options: each page above it shown in
// turn (its cursor off the headers), so that Back goes up the tree.
void openInTree(int target)
{
    if (pageTakenBy(target) >= 0)
    {
        showPage(target); // (refused: the page shown stays, its title saying so)
        return;
    }
    const TreeChain chain = treeChain(target, false);
    navSyncTop();
    for (const int p : chain)
    {
        navPush(p);
        showPage(p);
    }
    if (!chain.empty())
    {
        qvr::menuui::uiSound(qvr::menuui::UiSound::Select);
    }
}

// The VR pages shown (as from a key: the menu's sound as it is drawn).
void enterVrMenu()
{
    IN_DeactivateForMenu();
    key_dest     = key_menu;
    m_state      = m_vr;
    m_entersound = true;
}

// A breadcrumb's page (menunav4, his items 1 and 6): back to it where it is on the Back stack (what was above it
// dropped), else the stack made its place in the tree (Back then goes up the tree, as the trail shows); one sound.
void openCrumbPage(int target)
{
    const bool shown = m_state == m_vr && key_dest == key_menu;
    if (shown && target == ui().page)
    {
        return;
    }
    if (pageTakenBy(target) >= 0)
    {
        showPage(target); // (refused: said in the page's place a moment)
        return;
    }
    bool onStack = false;
    if (shown)
    {
        navSyncTop();
        for (int i = 0; i < ui().nav.count; i++)
        {
            onStack |= ui().nav.places[i] == target;
        }
    }
    else
    {
        enterVrMenu(); // (the menu's own sound as it is drawn: the only one)
    }
    if (onStack)
    {
        navPush(target);
    }
    else
    {
        navReset();
        for (const int p : treeChain(target, true))
        {
            navPush(p);
        }
    }
    showPage(target);
    if (shown)
    {
        qvr::menuui::uiSound(qvr::menuui::UiSound::Select);
    }
}

// `target` from whatever is shown: a VR page (its place on the stack), another menu (Back returns to it) or none.
void openFromAnywhere(int target)
{
    if (m_state == m_vr && key_dest == key_menu)
    {
        navSyncTop();
        navPush(target);
        showPage(target);
        qvr::menuui::uiSound(qvr::menuui::UiSound::Select);
        return;
    }
    navEnterFrom(outsideMenu());
    enterVrMenu();
    navPush(target);
    showPage(target);
}

// Leaving the VR pages by Back for `state` (an outside menu: vr_menuui.cpp opens it as its own Back would).
void leaveTo(int state)
{
    ui().navReturning = true;
    menuui::openMenu(state);
    ui().navReturning = false;
}

// Back from the page shown (a key, a button): where the player came from (NavStack), else up the tree.
void goBack()
{
    if ((menu::startPageShown(false) || menu::startPageShown(true)) && startmode::back())
    {
        return; // (the question has no way back; VR Didn't Start: the flat screen it is)
    }
    navSyncTop();
    if (ui().nav.count >= 2)
    {
        ui().nav.count--;
        const int dest = navTop();
        if (dest >= 0)
        {
            showPage(dest);
            qvr::menuui::uiSound(qvr::menuui::UiSound::Select);
        }
        else if (currentMenu != 0)
        {
            menu::closeInstance(
                currentMenu); // (a panel other than the first shows VR pages only: Back out of them closes it)
        }
        else
        {
            leaveTo(-1 - dest);
        }
        return;
    }
    navReset();
    if (treeRoot(ui().page))
    {
        if (currentMenu != 0)
        {
            navPush(ui().page);
            menu::closeInstance(currentMenu);
            return;
        }
        // (menumerge: the merged Options' parent is the main menu, as Advanced Settings' and the Map Library's are:
        // menunav4; its sound as it is drawn)
        M_Menu_Main_f();
        return;
    }
    if (ui().page == pageIndex(pageBodyCalibration) && qvr::setup::waitsOnMenu())
    {
        // VR Calibration waits on this page (paused, or the body's result not trusted): Back closes the menu, as the
        // menu button does, and the calibration goes on (not up the tree, the menu still open and it still waiting)
        navPush(ui().page);
        menuui::backToGame(HAND_MAIN);
        qvr::menuui::uiSound(qvr::menuui::UiSound::Select);
        return;
    }
    const int dest = homeOf(ui().page);
    navPush(dest);
    showPage(dest);
    qvr::menuui::uiSound(qvr::menuui::UiSound::Select);
}

// Where Back goes from the page shown (menu_vr pos): a page's number, or -1 with `outside` the menu (m_none: the main menu).
[[nodiscard]] int backTarget(int& outside)
{
    outside = m_none;
    if (ui().nav.count >= 2 && navTop() == ui().page)
    {
        const int dest = ui().nav.places[ui().nav.count - 2];
        if (dest < 0)
        {
            outside = -1 - dest;
            return -1;
        }
        return dest;
    }
    return treeRoot(ui().page) ? -1 : homeOf(ui().page);
}

// A setting's value as shown: its cvar's (a server rule's holds the remote server's while joined: vr_serverrules.cpp).
[[nodiscard]] float valueOf(const Item& item)
{
    return item.othersValue ? item.shownValue : item.cvar->value;
}

// A server rule while connected to a remote server: shown, dimmed, not changed from here.
[[nodiscard]] bool lockedItem(const Item& item)
{
    return item.unavailable ||
           ((item.kind == Item::Slider || item.kind == Item::Cycle) &&
            serverrules::locked(item.cvar)) || // AD support: unavailable spawn actions are locked too
           (item.kind == Item::Classic &&
            !M_Options_Enabled(item.arg)) ||                 // (Ironwail's: a seat 2-4's machine row, no gamepad...)
           (item.setsRules && serverrules::lockedBecause()); // (a gameplay preset's button)
}

// The settings one mode only uses (the graphics audit, 2026-11-09: they do nothing in the other), by their cvar's name
// wherever a row shows them; a trailing '*' takes the names starting so. The headset's eyes only: their scaling, TAA,
// gamma and contrast, bloom strength, tone curve and grade, underwater look. Flatscreen play only: its look and visor.
constexpr const char* vrOnlyCvars[] =
    {"vr_render_scale",
     "vr_dynres*",
     "vr_upscale*",
     "vr_foveated*",
     "vr_taa*",
     "vr_gamma",
     "vr_contrast",
     "vr_bloom",
     "vr_tonemap",
     "vr_exposure",
     "vr_grade*",
     "vr_water_underwater",
     "vr_water_wobble",
     // (menumerge: the headset's and the controllers' own, wherever a row shows them)
     "vr_haptic*",
     "vr_armrun*",
     "vr_slide_*",
     "vr_crouch_button",
     "vr_stick_up",
     "vr_height_calibration",
     "vr_world_scale",
     "vr_floor_offset",
     "vr_menu_hands_*",
     "vr_lean_detect",
     "vr_recenter",
     "vr_stick_swap",
     "vr_button_swap",
     "vr_xr_*",
     "vr_visibility_mask",
     "vr_nearclip*",
     "vr_mirror",
     "vr_crosshair*",
     "vr_crosshairy",
     "vr_snap*",
     "vr_turn*",
     "vr_teleport*",
     "vr_vignette*",
     "vr_seated*",
     "vr_handcal_*",
     "vr_gunangle",
     "vr_gunyaw"};
constexpr const char* flatOnlyCvars[] = {"vr_flat_*"}; // flatscreen play's own (FLATPLAY.md)

[[nodiscard]] bool cvarNamed(const cvar_t* cvar, const char* pattern)
{
    const za::SizeT n = ZA_STRLEN(pattern);
    return n > 0 && pattern[n - 1] == '*' ? ZA_STRNCMP(cvar->name, pattern, n - 1) == 0 : ZA_STRCMP(cvar->name, pattern) == 0;
}

// The mode a row's setting is for: its own tag (vrOnly(), flatOnly(), bothModes(); stamped on every built row:
// stampMode), else its cvar's (the lists above), else both.
[[nodiscard]] Item::Mode rowMode(const Item& item)
{
    if (item.mode != Item::AnyMode)
    {
        return item.mode;
    }
    if (!item.cvar || item.kind == Item::Action)
    {
        return Item::BothModes;
    }
    for (const char* name : vrOnlyCvars)
    {
        if (cvarNamed(item.cvar, name))
        {
            return Item::VrOnly;
        }
    }
    // Both modes use the server's slide physics. Keep old config names.
    if (cvarNamed(item.cvar, "vr_flat_slide_*"))
    {
        constexpr const char* shared[] =
            {"vr_flat_slide_min",
             "vr_flat_slide_boost",
             "vr_flat_slide_friction",
             "vr_flat_slide_slope",
             "vr_flat_slide_max",
             "vr_flat_slide_end",
             "vr_flat_slide_cooldown",
             "vr_flat_slide_steer",
             "vr_flat_slide_stamina*",
             "vr_flat_slide_charge*",
             "vr_flat_slide_prop_*",
             "vr_flat_slide_foot_roll"};
        for (const char* name : shared)
            if (cvarNamed(item.cvar, name))
                return Item::BothModes;
    }
    for (const char* name : flatOnlyCvars)
    {
        if (cvarNamed(item.cvar, name))
        {
            return Item::FlatOnly;
        }
    }
    return Item::BothModes;
}

// A built row's mode (menumerge): its own tag; else its cvar's (the lists above); else a link's page's (a page one mode
// alone uses: Height and Hand Calibration's link dimmed on the flat screen), else the page's it is on (pageModes).
[[nodiscard]] Item::Mode builtMode(const Item& item, int page)
{
    if (item.mode != Item::AnyMode)
    {
        return item.mode;
    }
    if (item.kind == Item::Header || item.kind == Item::Info)
    {
        return Item::BothModes; // (a header or a line of text: for both, never dimmed)
    }
    if (item.cvar && item.kind != Item::Action)
    {
        if (const Item::Mode m = rowMode(item); m != Item::BothModes)
        {
            return m;
        }
    }
    if (item.kind == Item::Action && item.page >= 0 && item.page < pageCount)
    {
        return pageModes.of[item.page] != Item::BothModes || item.actionArg
                   ? pageModes.of[item.page]
                   : contentMode(item.page);
    }
    return page >= 0 && page < pageCount ? pageModes.of[page] : Item::BothModes;
}

void stampMode(Item& item, int page)
{
    item.mode = builtMode(item, page);
}

// A submenu's mode from what is in it (menuvis3, his item 7, 2026-11-30: "All items inside the "item collections"
// submenu are VR-only, so the submenu entry itself should also be greyed out or hidden in the parent menu. Apply this
// logic to every submenu, recursively."): the page built, then VR only when every row of it is (its links too: their
// own pages'), flat only likewise, else both. A page being looked through up the way here (a link back to it), Search,
// Changed Settings, the Console and the Map Library: both. (Its rows looked at till one is for both, which most pages
// have near their top: each stamped, and so every page under it built, opening Options took 50 ms, flatmenu.)
[[nodiscard]] Item::Mode contentMode(int page)
{
    if (page < 0 || page >= pageCount || shortcutList(page) || menuPages.stamping[page] || page == pageIndex(pageSearch) ||
        page == pageIndex(pageChanged) || page == pageIndex(pageConsole) || page == pageIndex(pageMaps))
    {
        return Item::BothModes;
    }
    const bool was   = pathsOnly;
    pathsOnly        = true;
    const auto& rows = items(page);
    pathsOnly        = was;

    menuPages.stamping[page] = true;
    Item::Mode found         = Item::AnyMode;
    for (const Item& item : rows)
    {
        if (item.kind == Item::Header || item.kind == Item::Info || footerRow(item) || item.relatedSetting)
        {
            continue; // (and every page's footer: addMenuDetail)
        }
        const Item::Mode m = builtMode(item, page);
        if (m == Item::BothModes || (found != Item::AnyMode && m != found))
        {
            found = Item::BothModes;
            break;
        }
        found = m;
    }
    menuPages.stamping[page] = false;
    return found == Item::AnyMode ? Item::BothModes : found;
}

// A row for the other mode than the game runs in (rowMode): dimmed, its help saying so; still changed from here.
// The headset's: no headset session (the flat screen). The flat screen's: a headset session.
[[nodiscard]] bool otherModeItem(const Item& item)
{
    switch (rowMode(item))
    {
        case Item::VrOnly:
            return !vrActive();
        case Item::FlatOnly:
            return vrActive();
        case Item::AnyMode:
        case Item::BothModes:
            break;
    }
    return false;
}

[[nodiscard]] int currentChoice(const Item& item)
{
    const float cur  = valueOf(item);
    int         best = 0;
    for (int i = 0; i < static_cast<int>(item.choices.size()); i++)
    {
        if (za::fabs(item.choices[i].value - cur) < za::fabs(item.choices[best].value - cur))
        {
            best = i;
        }
    }
    return best;
}

// Where a slider's value lies against its bar: -1 before the left end, 1 past the right one, else 0
// (a hair's tolerance: a value on an end is on the bar).
[[nodiscard]] int pastEnd(const Item& item, float value)
{
    const float eps = item.step * 0.01f;
    return value > item.max + eps ? 1 : value < item.min - eps ? -1 : 0;
}

// A slider's step left or right (`dir`), the key held (`repeat`: its auto-repeat). Never beyond
// the bar's ends, or for an extendable slider its hard limits; and never back the other way, so a
// value set further off in the console or a config stays as it is until stepped towards the bar
// (then it comes onto the limit at once). An extendable slider stops at the bar's end first: a new
// press goes past, or holding on there for a moment; past the ends, holding steps faster the longer
// it is held (2x after a second, then 5x, then 10x), on multiples of those steps (MenuInstance::sliderHold).

// The sliders' fine adjustment: while either grip is held in the headset (on the panel's frame, or moved, a grip moves
// the panel instead: vr_menu_grab), or
// Shift on a flat screen, a slider steps by vr_menu_fine_step of its step (0.1: a tenth), and shows the decimals that
// takes (sliderText).
bool fineForced = false; // (vr_menu_slider_step's "fine": the modifier as if held)

[[nodiscard]] bool fineHeld()
{
    return fineForced || Key_Seat()->down[K_SHIFT] || Key_Seat()->down[K_LSHOULDER] || Key_Seat()->down[K_RSHOULDER];
}

[[nodiscard]] float sliderStep(const Item& item)
{
    return fineHeld() ? item.step * CLAMP(0.01f, vr_menu_fine_step.value, 1.f) : item.step;
}

// The decimals that show `x` (to 4 at most).
[[nodiscard]] int decimalsOf(float x)
{
    int   n      = 0;
    float scaled = za::fabs(x);
    while (n < 4 && za::fabs(scaled - za::round(scaled)) > 0.001f * q_max(1.f, scaled))
    {
        scaled *= 10.f;
        n++;
    }
    return n;
}

// A slider's value as its format shows it, with more decimals where the value has them (a fine step) or while the fine
// steps are on (their size's).
void sliderText(const Item& item, float value, char* buf, za::SizeT size)
{
    const char* dot = ZA_STRSTR(item.format, "%");
    while (dot && *dot && *dot != '.' && *dot != 'f')
    {
        dot++;
    }
    if (!dot || *dot != '.' || dot[1] < '0' || dot[1] > '9' || dot[2] != 'f')
    {
        q_snprintf(buf, size, item.format, value);
        return;
    }
    const int own = dot[1] - '0';
    int       n   = q_max(own, decimalsOf(value));
    if (fineHeld())
    {
        n = q_max(n, decimalsOf(sliderStep(item)));
    }
    char            format[32];
    const za::SizeT at = static_cast<za::SizeT>(dot - item.format) + 1;
    if (n == own || at + 2 >= sizeof(format) || ZA_STRLEN(item.format) + 1 >= sizeof(format))
    {
        q_snprintf(buf, size, item.format, value);
        return;
    }
    q_strlcpy(format, item.format, sizeof(format));
    format[at] = static_cast<char>('0' + n);
    q_snprintf(buf, size, format, value);
}

float stepSlider(const Item& item, int dir, bool repeat)
{
    constexpr double endHold      = 0.6;
    const cvar_t*&   endCvar      = ui().sliderHold.endCvar;
    int&             endDir       = ui().sliderHold.endDir;
    double&          endSince     = ui().sliderHold.endSince;
    double&          outsideSince = ui().sliderHold.outsideSince;

    // (A negative value under a negativeLabel, stored -1, is the bar's leftmost step: stepping right goes to
    // negativeStart, stepping left from there back to it.)
    const float eps = item.step * 0.01f;
    if (item.negativeLabel && (item.cvar->value < 0.f || (dir < 0 && item.cvar->value <= item.negativeStart + eps)))
    {
        return item.cvar->value < 0.f && dir > 0 ? item.negativeStart : -1.f;
    }
    const float cur   = item.cvar->value;
    const float end   = dir > 0 ? item.max : item.min;
    const int   past  = pastEnd(item, cur);
    const bool  atEnd = za::fabs(cur - end) <= eps;

    float step = sliderStep(item);
    if (!repeat || !past)
    {
        outsideSince = realtime;
    }
    else if (item.extendable)
    {
        const double held = realtime - outsideSince;
        step *= held < 1.0 ? 1.f : held < 2.0 ? 2.f : held < 3.0 ? 5.f : 10.f;
    }
    // On the steps' grid: a plain step lands on a whole step (a round value, as before the fine steps: on the fine grid
    // it landed off it with a fine step that isn't a whole fraction, 0.6998, 0.7997 with vr_menu_fine_step 0.0999: the
    // author's note vrfiringrange_2026-10-07_22-23-40); a fine one on the fine steps' grid.
    const double grid = fineHeld() ? static_cast<double>(item.step) * CLAMP(0.01f, vr_menu_fine_step.value, 1.f)
                                   : static_cast<double>(item.step);
    float v = static_cast<float>(za::round((static_cast<double>(cur) + dir * static_cast<double>(step)) / grid) * grid);

    float lo = item.min;
    float hi = item.max;
    if (item.extendable)
    {
        lo = item.hardMin;
        hi = item.hardMax;
        const bool pass = atEnd && (!repeat || (endCvar == item.cvar && endDir == dir && realtime - endSince >= endHold));
        if (!past && !pass)
        {
            lo = za::fmax(lo, item.min); // on the bar: its end stops the step
            hi = za::fmin(hi, item.max);
        }
        else if (past * dir < 0)
        {
            lo = past > 0 ? za::fmax(lo, item.max) : lo; // coming back: onto the end
            hi = past < 0 ? za::fmin(hi, item.min) : hi;
        }
    }
    v = CLAMP(lo, v, hi);
    v = dir > 0 ? za::fmax(v, cur) : za::fmin(v, cur);

    if (item.extendable && za::fabs(v - end) <= eps && (v != cur || endCvar != item.cvar || endDir != dir))
    {
        endCvar  = item.cvar; // (a new arrival, or a first press held there)
        endDir   = dir;
        endSince = realtime;
    }
    return v;
}

// A key row (one of the keys flat play reads itself, vr_flatplay.hpp keyCvars; tutbinds: or a Quake bind's, bindRow).
// A key row waits for a key while keyCapture is its cvar or command (the Keys menu's "press a key": M_VRKeyCapture
// holds the engine's side of it). tutbinds: a map's panel's row (a world instance's) waits in the game instead: its
// keys come from Key_Event (VR_WorldUiCapture, vr_worldui.cpp: none of them reaches the game) to menu::worldCaptureKey.
struct KeyCapture
{
    cvar_t*            cvar{nullptr};
    const char*        command{nullptr};
    int                world{-1}; // the world instance whose row waits (-1: the menu's)
    [[nodiscard]] bool on() const
    {
        return cvar || command;
    }
    [[nodiscard]] bool is(const Item& item) const
    {
        return on() && cvar == item.cvar && (cvar || command == item.command);
    }
};
KeyCapture keyCapture; // seat-shared: seat 1's menus and panels (one key row waits at a time)

// A row's key where another row has it (a flat key) or a Quake binding does: its name, written to out; false: free.
[[nodiscard]] bool keyConflict(const cvar_t& var, char* out, za::SizeT size)
{
    const int key = flatplay::keyNum(var, 0);
    if (key <= 0 || key >= MAX_KEYS)
    {
        return false;
    }
    constexpr za::SizeT prefix = sizeof("vr_flat_key_") - 1;
    for (const cvar_t* c : flatplay::keyCvars())
    {
        if (c != &var && flatplay::keyIs(*c, key))
        {
            q_snprintf(out, size, "also %s", c->name + prefix);
            return true;
        }
    }
    if (Key_Seat()->bindings[key] && Key_Seat()->bindings[key][0])
    {
        q_snprintf(out, size, "Quake: %s", Key_Seat()->bindings[key]);
        return true;
    }
    return false;
}

// A key row set to `key` ("" none), the name as the default spells it where it is the default's key (a sparse config).
void setKeyRow(cvar_t* var, int key)
{
    flatplay::setKey(*var, 0, key); // (its first key; Key Setup sets the second)
}

// tutbinds: a key row's keyboard and mouse keys (a bind's up to three, as the Keys menu lists them; a flat key's two): how many.
int rowKeys(const Item& item, int (&keys)[3])
{
    keys[0] = keys[1] = keys[2] = -1;
    if (!item.cvar)
    {
        return item.command ? Key_GetKeysForCommand(item.command, keys, 3, KDM_KEYBOARD_AND_MOUSE) : 0;
    }
    int n = 0;
    for (int s = 0; s < 2; s++)
    {
        const int k = flatplay::keyNumKeyboard(*item.cvar, s);
        if (k > 0 && k < MAX_KEYS)
        {
            keys[n++] = k;
        }
    }
    return n;
}

// tutbinds: a marked text (ctrlicons::marked: keycaps and mouse icons) printed from (x, y) as a centre print draws it
// (SCR_DrawCenterString): each keycap round its label, each mouse button's icon in its 2 characters' room.
void printMarked(int x, int y, const char* s)
{
    za::String plain{s};
    for (za::SizeT i = 0; i < plain.size(); i++)
    {
        const char c = plain[i];
        if (c == ctrlicons::iconMark && i + 1 < plain.size())
        {
            plain[i] = plain[i + 1] = ' ';
            i++;
        }
        else if (c == ctrlicons::capStart || c == ctrlicons::capEnd)
        {
            plain[i] = ' ';
        }
    }
    M_PrintWhite(x, y, plain.cStr());
    int capx = -1;
    for (int i = 0; s[i]; i++)
    {
        const float cx = static_cast<float>(x + 8 * i);
        if (s[i] == ctrlicons::capStart)
        {
            capx = x + 8 * i;
        }
        else if (s[i] == ctrlicons::capEnd && capx >= 0)
        {
            // (the centre print's keycap, its height brought to 11 round the letters: the menu's rows are spaced less)
            ctrlicons::CapRect r[ctrlicons::capRectCount];
            ctrlicons::capRects(static_cast<float>(capx), static_cast<float>(y), (x + 8 * i + 8 - capx) / 8, r);
            constexpr float squash = 11.f / 13.5f, rgb[3] = {0.78f, 0.76f, 0.7f};
            const float     mid = static_cast<float>(y) + 4.f;
            for (const ctrlicons::CapRect& c : r)
            {
                Draw_FillEx(c.x, mid + (c.y - mid) * squash, c.w, za::max(c.h * squash, 1.f), rgb, za::min(1.f, c.shade * 1.6f));
            }
            capx = -1;
        }
        else if (s[i] == ctrlicons::iconMark && s[i + 1])
        {
            VR_DrawMarkedIcon2D(cx, static_cast<float>(y), s[i + 1], 1.f);
            i++;
        }
    }
}

// A key row's value: its key, or "Press a key" while it waits. tutbinds: a bind row's, and any key row on a map's
// panel, its keys as the texts name them (keycaps, a mouse button's icon and words). Its width (menu pixels).
int drawKeyRow(const Item& item, int y, bool selected)
{
    const bool inWorld = menu::isWorldInstance(currentMenu);
    if (keyCapture.is(item) && (inWorld ? keyCapture.world == currentMenu : selected && keyCapture.world < 0))
    {
        if (inWorld)
        {
            M_PrintWhite(midPos, y, "Press a key (Esc: cancel)");
            return 8 * 25;
        }
        M_PrintWhite(midPos, y, (realtime * 4.f - za::floor(realtime * 4.f)) < 0.5f ? "Press a key..." : "Press a key   ");
        return 8 * 14;
    }
    if (inWorld || !item.cvar)
    {
        int        keys[3];
        const int  n = rowKeys(item, keys);
        za::String text;
        for (int i = 0; i < n; i++)
        {
            text += i ? " " : "";
            msgtokens::keyText(text, keys[i]);
        }
        za::String marked;
        ctrlicons::marked(n ? text : za::String{"---"}, marked);
        printMarked(midPos, y, marked.cStr());
        return 8 * static_cast<int>(marked.size());
    }
    const char* name = item.cvar->string[0] ? item.cvar->string : "---";
    M_Print(midPos, y, name);
    char other[48];
    if (keyConflict(*item.cvar, other, sizeof(other)))
    {
        M_PrintWhite(midPos + 8 * (static_cast<int>(ZA_STRLEN(name)) + 2), y, va("! %s", other));
        return 8 * (static_cast<int>(ZA_STRLEN(name)) + 4 + static_cast<int>(ZA_STRLEN(other)));
    }
    return 8 * static_cast<int>(ZA_STRLEN(name));
}

// tutbinds: a map's panel's key row's key (menu::worldCaptureKey): `key` bound as the Keys menu binds it (a flat key:
// its first key replaced; a bind: added, its three cleared first when full), taken off every other action first (the
// flat keys', a Quake bind's: in flat play a flat key wins, so a key two actions shared would work for one only).
void bindKeyRow(cvar_t* var, const char* command, int key)
{
    for (cvar_t* c : flatplay::keyCvars())
    {
        if (c != var && flatplay::keyIs(*c, key))
        {
            for (int s = flatplay::keySlots - 1; s >= 0; s--)
            {
                if (flatplay::keyNum(*c, s) == key)
                {
                    flatplay::setKey(*c, s, -1);
                }
            }
        }
    }
    if (var)
    {
        if (Key_Seat()->bindings[key] && Key_Seat()->bindings[key][0])
        {
            Key_SetBinding(key, nullptr); // (the key now this flat key's: flat play reads it)
        }
        setKeyRow(var, key); // (its first key, as Key Setup's flat key row and this menu's key rows set it)
        return;
    }
    (void)M_BindCommandKey(command, key, KDM_KEYBOARD_AND_MOUSE); // (the Keys menu's own bind: one rule for both)
}

void resetKeyRows(const za::Vector<Item>& rows)
{
    za::Vector<const char*> commands; // (the bound rows': default.cfg read once for them all, gemrev3 4)
    for (const Item& item : rows)
    {
        if (item.kind != Item::Key)
        {
            continue;
        }
        if (!item.cvar)
        {
            commands.pushBack(item.command);
            continue;
        }
        const int pad = flatplay::keyNumPad(*item.cvar);
        Cvar_SetQuick(item.cvar, item.cvar->default_string);
        flatplay::setPadKey(*item.cvar, pad);
    }
    bindsetup::resetKeyboardBinds(commands.data(), static_cast<int>(commands.size()));
    keyCapture = KeyCapture{};
    qvr::menuui::uiSound(qvr::menuui::UiSound::Adjust);
}

// (`item` lives in the page's list, which an action -- or a cvar's callback -- may build again: what is needed of it is
// read before.)
void change(const Item& item, int dir, bool repeat = false)
{
    if (lockedItem(item))
    {
        qvr::menuui::uiSound(qvr::menuui::UiSound::Adjust); // the server's rule: not changed from here
        return;
    }
    const auto* edited   = item.cvar;
    const float previous = edited ? edited->value : 0.f;
    switch (item.kind)
    {
        case Item::Slider:
        {
            const float v = stepSlider(item, dir, repeat);
            if (v != item.cvar->value)
            {
                Cvar_SetValueQuick(item.cvar, item.negativeLabel && v < 0.f ? -1.f : v);
                noteEdit(edited);
            }
            break;
        }
        case Item::Cycle:
        {
            const int n    = static_cast<int>(item.choices.size());
            int       next = currentChoice(item);
            for (int tries = 0; tries < n; tries++)
            {
                next = (next + dir + n) % n;
                if (!shownOnlyChoice(item.cvar, item.choices[next].value))
                {
                    break; // (a preset's Custom passed over: shownOnlyChoice)
                }
            }
            Cvar_SetValueQuick(item.cvar, item.choices[next].value);
            if (edited && edited->value != previous)
                noteEdit(edited);
            break;
        }
        case Item::Classic: // (Ironwail's option: its own adjust; enter opens its screen where it has one)
            if (M_Options_Opens(item.arg))
            {
                if (dir > 0)
                {
                    M_Options_Enter(item.arg); // (`item` may be gone after this: the menu left for Ironwail's screen;
                                               // its Back returns here: VR_ScreenOpened)
                }
                return;
            }
            M_Options_Adjust(item.arg, dir);
            if (edited && edited->value != previous)
                noteEdit(edited); // (its own sound, as on Ironwail's row)
            return;
        case Item::Key:
            if (dir > 0)
            {
                keyCapture = KeyCapture{item.cvar, item.cvar ? nullptr : item.command, -1};
                if (menu::isWorldInstance(currentMenu))
                {
                    keyCapture.world = currentMenu; // (the game's next key is the row's: menu::worldCaptureKey)
                }
                else
                {
                    M_VRKeyCapture(true); // (the next key is the row's: VR_Menu_Key)
                }
                qvr::menuui::uiSound(qvr::menuui::UiSound::Select);
            }
            return;
        case Item::Action:
            if (dir > 0 && item.buttonPress)
            {
                const int b = CLAMP(0, ui().button, item.buttons - 1);
                if (item.buttonDim && item.buttonDim(item.arg, b))
                {
                    qvr::menuui::uiSound(qvr::menuui::UiSound::Move); // (a dimmed button: Test without a scenario)
                    return;
                }
                qvr::menuui::uiSound(qvr::menuui::UiSound::Adjust);
                item.buttonPress(item.arg, b); // (`item` may be gone after this)
                return;
            }
            if (dir > 0)
            {
                const int page               = item.page;
                void (*const action)()       = item.action;
                void (*const actionArg)(int) = item.actionArg;
                const char* const command    = item.command;
                const int         arg        = item.arg;
                if (command)
                {
                    runCommand(command);
                }
                if (actionArg)
                {
                    actionArg(arg); // (`item` may be gone after this)
                }
                if (page >= 0)
                {
                    const char* focus = item.relatedSetting;
                    if (focus && menuLevel() < pages[page].level)
                        Cvar_SetValueQuick(&vr_menu_level, static_cast<float>(pages[page].level));
                    openPage(page);
                    if (focus && *focus)
                    {
                        const auto& rows = items(page);
                        for (int i = 0; i < static_cast<int>(rows.size()); ++i)
                        {
                            if (rows[i].cvar && !ZA_STRCMP(rows[i].cvar->name, focus) && !rows[i].hidden)
                            {
                                if (rows[i].folded)
                                    setFolded(page, rowSection(rows, i), false);
                                ui().cursors[page] = i;
                                ui().scrolls[page] = q_max(0, i - 3);
                                break;
                            }
                        }
                    }
                    return;
                }
                if (action)
                {
                    action(); // (`item` may be gone after this)
                }
            }
            break;
        default:
            break;
    }
    qvr::menuui::uiSound(qvr::menuui::UiSound::Adjust);
}

// An Off/On choice.
[[nodiscard]] bool isToggle(const Item& item)
{
    return item.choices.size() == 2 && item.choices[0].value == 0.f && item.choices[1].value == 1.f &&
           !ZA_STRCMP(item.choices[0].label, "Off") && !ZA_STRCMP(item.choices[1].label, "On");
}

// The list row under the mouse as drawn (a long text's next line itself, a button row), or -1.
[[nodiscard]] int rowAtRaw(float cy)
{
    const auto& list  = items(ui().page);
    const float yrel  = cy - static_cast<float>(layout().listTop);
    const int   first = ui().scrolls[ui().page];
    const int   last  = first + visibleRows(list);
    float       y     = 0.f;
    for (int k = first; k < last && yrel >= y; k++)
    {
        y += static_cast<float>(rowGap(list, k));
        const float h = static_cast<float>(rowHeight(list, k));
        if (yrel >= y && yrel < y + h)
        {
            return k;
        }
        y += h;
    }
    return -1;
}

// A button row's button under the mouse at `cx` (Item::buttons: side by side across the row's 320 columns).
[[nodiscard]] int buttonAt(const Item& row, float cx)
{
    return CLAMP(0, static_cast<int>(cx * static_cast<float>(row.buttons) / 320.f), row.buttons - 1);
}

// The list row under the mouse, or -1.
[[nodiscard]] int rowAt(float cy)
{
    const auto& list  = items(ui().page);
    const float yrel  = cy - static_cast<float>(layout().listTop);
    const int   first = ui().scrolls[ui().page];
    const int   last  = first + visibleRows(list);
    int         i     = -1;
    float       y     = 0.f;
    for (int k = first; k < last && yrel >= y; k++)
    {
        y += static_cast<float>(rowGap(list, k));
        const float h = static_cast<float>(rowHeight(list, k));
        if (yrel >= y && yrel < y + h)
        {
            i = k;
            break;
        }
        y += h;
    }
    if (i < 0)
    {
        return -1; // above the list, below it, or in a section's gap
    }
    // A long text's next line: its first, while shown.
    return i - list[i].partOf >= first ? i - list[i].partOf : -1;
}

// A long list's scrollbar, right of the values (as far as the screen goes), as Ironwail's lists
// have: its thumb's top (pixels below listTop) and height (rows). False when the list fits. (Where it was drawn:
// MenuInstance::scrollbarX.)

[[nodiscard]] bool scrollbar(const za::Vector<Item>& list, int& y, int& height)
{
    const int most = maxScroll(list);
    if (most <= 0)
    {
        return false;
    }
    const int track = trackRows(list);
    const int n     = static_cast<int>(list.size());
    height          = CLAMP(2, static_cast<int>(track * visibleRows(list) / static_cast<float>(n) + 0.5f), track);
    y = static_cast<int>(CLAMP(0, ui().scrolls[ui().page], most) * 8 / static_cast<float>(most) * (track - height) + 0.5f);
    return true;
}

// The cursor moved onto the nearest visible setting if the list scrolled it out of view.
void keepCursorVisible()
{
    const auto& list   = items(ui().page);
    const int   rows   = visibleRows(list);
    const int   scroll = ui().scrolls[ui().page];
    int&        cursor = ui().cursors[ui().page];
    const int   dir    = cursor < scroll ? 1 : cursor >= scroll + rows ? -1 : 0;
    if (dir != 0)
    {
        cursor = dir > 0 ? scroll : scroll + rows - 1;
        while (!navigable(list[cursor]) && cursor + dir >= scroll && cursor + dir < scroll + rows)
        {
            cursor += dir;
        }
    }
}

// menu_vr rows (tests, Debug > Tools): the VR page shown, its rows as drawn: MROW|row|top y|label (menu coordinates), then
// MROWS with the rows shown, the scroll and its most, the section gap, and whether the mouse finds each row where it is
// drawn (rowAt, the laser's and the desktop mouse's) and nothing in the gaps.
// menu_vr modes [page] (tests, Debug > Tools): every row's mode tag (menumerge; stampMode) on that
// page (none: every page, at the Menu Detail shown): MMODE|page|label|vr or flat|dimmed now for the one-mode rows, then
// "menu modes: <n> rows, <n> VR only, <n> flat only, <n> both, <n> untagged, <n> dimmed (headset <0|1>, flatscreen play
// <0|1>)": untagged (a row left AnyMode after its page was built) must be 0.
// menuvis3 (his items 5 and 7, 2026-11-30), for menu_vr modes: under Hide (vr_menu_other_mode 1) every page opened as
// from its parent, its cursor left on its first row of the other mode (as Grey or an earlier visit leaves it: where the
// Weapons page kept Weapon Grip shown greyed), then drawn's way (filterKeepCursor): no row of the other mode shown on
// any page (MHIDE|page|title|label for each found). A submenu whose rows are all one mode is that mode (contentMode):
// Item Collection's link VR only (MSUB|page|label|vr or flat for each such link). The mode and the page put back.
void hideWalk(testkit::Tally& tally)
{
    const float otherWas = vr_menu_other_mode.value;
    const int   pageWas  = ui().page;
    Cvar_SetValueQuick(&vr_menu_other_mode, 1.f);
    int walked = 0, whole = 0, shown = 0, links = 0;
    for (int p = 0; p < pageCount; p++)
    {
        if (p == pageIndex(pageSearch) || p == pageIndex(pageConsole) || p == pageIndex(pageMaps))
        {
            continue; // (their own pages: no rows of settings)
        }
        const za::Vector<Item>& before = items(p);
        for (int i = 0; i < static_cast<int>(before.size()); i++)
        {
            if (before[i].kind != Item::Header && selectable(before[i]) && otherModeItem(before[i]))
            {
                ui().cursors[p] = i;
                break;
            }
        }
        showPage(p);
        if (ui().page != p)
        {
            continue;
        }
        walked++;
        if (filterKeepCursor(items(p), ui().cursors[p]))
        {
            (void)items(p);
        }
        const za::Vector<Item>& list = items(p);
        if (!za::anyOf(list.begin(), list.end(), [](const Item& item) {
            return item.kind != Item::Header && item.kind != Item::Info && !footerRow(item) && !otherModeItem(item);
        }))
        {
            whole++; // (a page all of the other mode, its link hidden: its rows shown greyed if it is opened anyway)
            continue;
        }
        for (const Item& item : list)
        {
            if (item.kind == Item::Action && item.page >= 0 && item.page < pageCount && !item.actionArg &&
                pageModes.of[item.page] == Item::BothModes && rowMode(item) != Item::BothModes)
            {
                links++;
                Con_Printf("MSUB|%d|%s|%s\n", p, item.label ? item.label : "", rowMode(item) == Item::VrOnly ? "vr" : "flat");
            }
            if (!item.hidden && item.kind != Item::Header && item.kind != Item::Info && otherModeItem(item))
            {
                shown++;
                Con_Printf("MHIDE|%d|%s|%s\n", p, pages[p].title, item.label ? item.label : "");
            }
        }
    }
    bool collection = false;
    for (const Item& item : items(PageMain))
    {
        collection = collection || (item.kind == Item::Action && item.page == pageIndex(pageVrsItemCollection) &&
                                    rowMode(item) == Item::VrOnly && otherModeItem(item) == !vrActive());
    }
    showPage(pageWas);
    Cvar_SetValueQuick(&vr_menu_other_mode, otherWas);
    Con_Printf(
        "menu_hide_check: %d pages opened (%d all of the other mode), %d rows of the other mode shown under Hide, "
        "%d submenu links of one mode\n",
        walked,
        whole,
        shown,
        links);
    tally.check(walked > 100 && shown == 0, "menu_mode_check", "Hide: no row of the other mode shown on any page");
    tally.check(collection, "menu_mode_check", "Item Collection's link VR only (its rows all are)");
}

void printModes(const int only)
{
    if (only >= pageCount)
    {
        Con_Printf("menu_vr modes: no page %d\n", only);
        return;
    }
    int rows = 0, vr = 0, flat = 0, both = 0, untagged = 0, dimmed = 0;
    for (int page = only < 0 ? 0 : only; page < (only < 0 ? pageCount : only + 1); page++)
    {
        for (const Item& item : items(page))
        {
            if (item.kind == Item::Header || item.kind == Item::Info)
            {
                continue;
            }
            rows++;
            if (item.mode == Item::AnyMode)
            {
                untagged++;
                Con_Printf("MMODE|%d|%s|untagged\n", page, item.label ? item.label : "");
            }
            const Item::Mode mode = rowMode(item);
            if (mode == Item::BothModes)
            {
                both++;
                continue;
            }
            const bool dim = otherModeItem(item);
            vr += mode == Item::VrOnly;
            flat += mode == Item::FlatOnly;
            dimmed += dim;
            Con_Printf("MMODE|%d|%s|%s|%d\n",
                       page,
                       item.label ? item.label : "",
                       mode == Item::VrOnly ? "vr" : "flat",
                       dim ? 1 : 0);
        }
    }
    Con_Printf("menu modes: %d rows, %d VR only, %d flat only, %d both, %d untagged, %d dimmed (headset %d, flatscreen play %d)\n",
               rows,
               vr,
               flat,
               both,
               untagged,
               dimmed,
               vrActive() ? 1 : 0,
               flatplay::active() ? 1 : 0);
    if (only < 0)
    {
        // (Misc/quakevr/menu_mode_check.sh: every row tagged, and both kinds of one-mode rows present)
        testkit::Tally tally;
        tally.check(untagged == 0 && rows > 0, "menu_mode_check", "every row has a mode tag");
        tally.check(vr > 0 && flat > 0, "menu_mode_check", "VR-only and flat-only rows tagged");
        hideWalk(tally);
        tally.verdict("menu_mode_check");
    }
}

// menu_vr wheeltest (Misc/quakevr/menu_wheel_test.sh): the mouse wheel on the VR page shown, which must scroll: a notch
// down scrolls the page by vr_menu_wheel_scroll's part of its rows (the cursor kept on it), notches to its end stop at
// the furthest scroll, a notch up scrolls back; with the setting at 0 a notch moves the cursor a row, the page as it
// was. Puts the page and the setting back. Ends "menu_wheel_test: N passed, M failed".
void wheelTest()
{
    testkit::Tally tally;
    const auto     check = tally.reporter("menu_wheel_test");
    if (m_state != m_vr)
    {
        check(false, "on a VR page");
        tally.verdict("menu_wheel_test");
        return;
    }
    const auto& list      = items(ui().page);
    int&        scroll    = ui().scrolls[ui().page];
    int&        cursor    = ui().cursors[ui().page];
    const int   scrollWas = scroll, cursorWas = cursor;
    const float settingWas = vr_menu_wheel_scroll.value;
    const int   most       = maxScroll(list);
    char        line[160];
    q_snprintf(line,
               sizeof(line),
               "the page scrolls (%s: %d rows, furthest scroll %d)",
               pages[ui().page].title,
               static_cast<int>(list.size()),
               most);
    check(most > 0, line);
    const auto onPage = [&]()
    { return cursor >= scroll && cursor < scroll + rowsFrom(list, scroll) && navigable(list[cursor]); };
    if (most > 0)
    {
        scroll         = 0;
        cursor         = firstSetting(list);
        const int step = menuui::wheelRows(visibleRows(list));
        VR_Menu_Key(K_MWHEELDOWN, 0);
        q_snprintf(line,
                   sizeof(line),
                   "a notch down: scroll 0 -> %d (%d rows a notch, %.2f of %d shown), the cursor on the page (%d)",
                   scroll,
                   step,
                   vr_menu_wheel_scroll.value,
                   rowsFrom(list, 0),
                   cursor);
        check(scroll >= q_min(step, most) && scroll <= most && step > 1 && onPage(), line);
        for (int i = 0; i < 200 && scroll < most; i++)
        {
            VR_Menu_Key(K_MWHEELDOWN, 0);
        }
        VR_Menu_Key(K_MWHEELDOWN, 0); // (one more at the end)
        q_snprintf(line, sizeof(line), "notches down stop at the furthest scroll (%d of %d), the cursor on the page", scroll, most);
        check(scroll == most && onPage(), line);
        const int bottom = scroll;
        VR_Menu_Key(K_MWHEELUP, 0);
        q_snprintf(line, sizeof(line), "a notch up: scroll %d -> %d, the cursor on the page", bottom, scroll);
        check(scroll < bottom && onPage(), line);
        Cvar_SetValueQuick(&vr_menu_wheel_scroll, 0.f);
        const int s0 = scroll, c0 = cursor;
        VR_Menu_Key(K_MWHEELDOWN, 0);
        q_snprintf(line,
                   sizeof(line),
                   "vr_menu_wheel_scroll 0: a notch moves the cursor (%d -> %d), the scroll kept (%d)",
                   c0,
                   cursor,
                   scroll);
        check(scroll == s0 && cursor != c0, line);
        Cvar_SetValueQuick(&vr_menu_wheel_scroll, settingWas);
    }
    scroll = scrollWas;
    cursor = cursorWas;
    tally.verdict("menu_wheel_test");
}

void printRows()
{
    if (m_state != m_vr)
    {
        Con_Printf("menu_vr rows: not on a VR page\n");
        return;
    }
    const auto&  list  = items(ui().page);
    const Layout l     = layout();
    const int    first = ui().scrolls[ui().page];
    const int    shown = visibleRows(list);
    int          bad   = 0;
    for (int i = first; i < first + shown; i++)
    {
        const int top = l.listTop + rowTop(list, first, i);
        Con_Printf("MROW|%d|%d|%s\n", i, top, list[i].label ? list[i].label : "");
        const int h = rowHeight(list, i);
        if (h <= 0)
        {
            continue; // (folded: no height, nothing to find)
        }
        const int hit      = rowAt(static_cast<float>(top) + static_cast<float>(h) * 0.5f);
        const int expected = i - list[i].partOf >= first ? i - list[i].partOf : -1;
        bad += hit != expected;
        if (rowGap(list, i) > 1 && rowAt(static_cast<float>(top - rowGap(list, i)) + 0.5f) != -1)
        {
            bad++;
        }
    }
    Con_Printf("MROWS|%d shown from %d of %d|scroll most %d|gap %d px|bottom %d of %d|rowAt %s\n",
               shown,
               first,
               static_cast<int>(list.size()),
               maxScroll(list),
               sectionGap(),
               shown > 0 ? l.listTop + rowTop(list, first, first + shown - 1) + rowHeight(list, first + shown - 1) : l.listTop,
               l.listTop + listSpace(list),
               bad ? "MISMATCH" : "agrees");
}

// The list scrolled to where the mouse holds the scrollbar, the cursor kept on a visible setting.
void scrollTo(float cy)
{
    const auto& list = items(ui().page);
    int         y, height;
    if (!scrollbar(list, y, height))
    {
        return;
    }
    const int   most        = maxScroll(list);
    const float yrel        = cy - layout().listTop - height * 4.f;
    const int   range       = q_max((trackRows(list) - height) * 8, 1);
    ui().scrolls[ui().page] = CLAMP(0, static_cast<int>(yrel * most / range + 0.5f), most);
    keepCursorVisible();
}

// A slider set where the mouse is along it (as Ironwail's: the thumb's middle from midPos + 4 to
// midPos + 76), on its steps.
// One of Ironwail's options drawn as a bar (M_Options_Value: 1): a click on it sets it and a drag follows (optfix, his
// item 11).
[[nodiscard]] bool classicBar(const Item& item)
{
    if (item.kind != Item::Classic || M_Options_Opens(item.arg))
    {
        return false;
    }
    char  buf[64];
    float frac = 0.f;
    return M_Options_Value(item.arg, buf, sizeof(buf), &frac) == 1;
}

// The mouse grabs row `row` of the page shown (a slider or Ironwail's bar): it follows the mouse while the button is held.
void grabSlider(const Item& item, int row)
{
    ui().sliderGrab     = true;
    ui().sliderGrabHold = -1.f;
    ui().sliderGrabPage = ui().page;
    ui().sliderGrabRow  = row;
    ui().sliderGrabCvar = item.cvar;
    ui().sliderGrabArg  = item.arg;
}

// The slider the mouse holds: the row it grabbed, while it is still that slider, shown and selected; else null and the
// grab let go (menufilter, his item 11: the filter box's typing moved the cursor to a command row, and the drag then
// set the "slider" there: a row without a setting, a crash).
[[nodiscard]] const Item* grabbedSlider(const za::Vector<Item>& list, int cursor)
{
    const int  row  = ui().sliderGrabRow;
    const bool same = ui().sliderGrab && ui().page == ui().sliderGrabPage && cursor == row && row >= 0 &&
                      row < static_cast<int>(list.size()) && !list[row].hidden &&
                      list[row].cvar == ui().sliderGrabCvar && list[row].arg == ui().sliderGrabArg &&
                      ((list[row].kind == Item::Slider && list[row].cvar) || classicBar(list[row]));
    if (!same)
    {
        ui().sliderGrab = false;
        return nullptr;
    }
    return &list[row];
}

void setSliderAt(const Item& item, float cx)
{
    if (lockedItem(item))
    {
        return; // the server's rule
    }
    if (item.kind != Item::Classic && (item.kind != Item::Slider || !item.cvar))
    {
        return; // (not a slider: nothing to set)
    }
    if (item.kind == Item::Classic)
    {
        // (Ironwail's bar: its own mapping from the bar's place to the value, menu.c M_SetSliderValue)
        const auto* var = item.cvar;
        const float was = var ? var->value : 0.f;
        (void)M_SetSliderValue(item.arg, CLAMP(0.f, (cx - midPos - 4.f) / 72.f, 1.f));
        if (var && var->value != was)
            noteEdit(var);
        return;
    }
    const float frac = CLAMP(0.f, (cx - midPos - 4.f) / 72.f, 1.f);
    float       v    = item.min + frac * (item.max - item.min);
    v                = za::round(v / sliderStep(item)) * sliderStep(item);
    v                = CLAMP(item.min, v, item.max);
    if (item.negativeLabel && v < item.negativeStart - item.step * 0.01f)
    {
        v = -1.f;
    }
    if (v != item.cvar->value)
    {
        noteEdit(item.cvar);
        Cvar_SetValueQuick(item.cvar, v);
        if (ui_mouse_sound.value)
        {
            qvr::menuui::uiSound(qvr::menuui::UiSound::Move);
        }
    }
}

// ----------------------------------------------------------------------------
// Drop-down lists: a choice row with many choices (vr_menu_dropdown or more) opens a list of them
// next to it on a click (or Enter / A) instead of stepping to the next one; the mouse or the laser
// picks one (up and down, the stick, Enter / A likewise), a click outside or Back closes it. Left
// and right still step through the choices without it.
// ----------------------------------------------------------------------------

// (Its state: MenuInstance::dropDown.)

constexpr int dropDownBar = 16; // the scrollbar's column, inside the box's right edge

[[nodiscard]] bool opensDropDown(const Item& item)
{
    // (On a map's menu panel too, vr_worldui.cpp: the list kept inside the part the panel shows, openDropDown.)
    return item.kind == Item::Cycle && vr_menu_dropdown.value >= 2.f && item.cvar && !iconRowOn(item) &&
           static_cast<int>(item.choices.size()) >= static_cast<int>(vr_menu_dropdown.value) && !isToggle(item);
}

void closeDropDown()
{
    ui().dropDown.open       = false;
    ui().dropDown.scrollGrab = false;
}

// The open list's row, or null (closed now if its page or row is gone, or the corner's buttons took the selection).
const Item* searchControl(int r);

[[nodiscard]] const Item* dropDownItem()
{
    if (!ui().dropDown.open)
    {
        return nullptr;
    }
    if (m_state != m_vr || ui().page != ui().dropDown.page || menuui::toolbarFocused())
    {
        closeDropDown();
        return nullptr;
    }
    const int   row    = ui().dropDown.row;
    const Item* choice = nullptr;
    if (ui().page == pageIndex(pageSearch))
        choice = searchControl(row);
    else
    {
        const auto& list = items(ui().page);
        if (row >= 0 && row < static_cast<int>(list.size()))
            choice = &list[row];
    }
    if (!choice || choice->kind != Item::Cycle || choice->cvar != ui().dropDown.cvar ||
        static_cast<int>(choice->choices.size()) != ui().dropDown.count || lockedItem(*choice))
    {
        closeDropDown();
        return nullptr;
    }
    return choice;
}

void dropDownShowHover()
{
    if (ui().dropDown.hover < ui().dropDown.scroll)
    {
        ui().dropDown.scroll = ui().dropDown.hover;
    }
    else if (ui().dropDown.hover >= ui().dropDown.scroll + ui().dropDown.rows)
    {
        ui().dropDown.scroll = ui().dropDown.hover - ui().dropDown.rows + 1;
    }
    ui().dropDown.scroll = CLAMP(0, ui().dropDown.scroll, q_max(ui().dropDown.count - ui().dropDown.rows, 0));
}

// The list of `item`'s choices (the page's row `row`), opened by its row: as wide as its longest
// label, as many rows as fit (12 at most; it scrolls past that), the current choice over the row
// where the screen allows, kept inside the menu.
void openDropDown(const Item& item, int row, int valueX = midPos, int cardY = 0, int cardRight = 0)
{
    const Layout l       = layout();
    const int    n       = static_cast<int>(item.choices.size());
    int          longest = 1;
    for (const Choice& c : item.choices)
    {
        longest = q_max(longest, static_cast<int>(ZA_STRLEN(c.label)));
    }
    longest = q_min(longest, 30);

    DropDown& d  = ui().dropDown;
    d.open       = true;
    d.scrollGrab = false;
    d.page       = ui().page;
    d.row        = row;
    d.cvar       = item.cvar;
    d.count      = n;
    d.labelChars = longest;
    // (A map's menu panel: inside the part it shows, menu::worldView; as many rows as fit there, 2 at least.)
    const bool   inWorld   = menu::isWorldInstance(currentMenu) && worldViews[currentMenu - menu::worldInstance].set;
    const float* view      = inWorld ? worldViews[currentMenu - menu::worldInstance].box : nullptr;
    const int    boxTop    = inWorld ? static_cast<int>(view[1]) + 6 : l.top + 12;
    const int    boxBottom = inWorld ? static_cast<int>(view[3]) - 6 : l.bottom - 12;
    d.rows = q_min(n, inWorld ? CLAMP(2, (boxBottom - boxTop) / 8, 12) : CLAMP(4, (l.bottom - l.top - 32) / 8, 12));
    const int cur = currentChoice(item);
    d.hover       = cur;
    d.scroll      = CLAMP(0, cur - d.rows / 2, q_max(n - d.rows, 0));

    // Across: a marker's column, then the labels where the row shows its value, the scrollbar's column if it scrolls.
    const int inner = 12 + longest * 8 + 4 + (n > d.rows ? dropDownBar : 0);
    d.chars         = (inner + 7) / 8;
    d.width         = ((d.chars + 1) / 2) * 16; // as M_DrawTextBox draws it
    const int right = inWorld ? static_cast<int>(view[2]) - 6 : static_cast<int>(glcanvas.right) - 12;
    const int left  = inWorld ? static_cast<int>(view[0]) + 6 : static_cast<int>(glcanvas.left) + 12;
    d.x             = valueX - 12;
    if (cardRight)
        d.x = q_min(d.x, cardRight - d.width - 4);
    if (d.x + d.width > right)
    {
        d.x = q_max(right - d.width, left);
    }

    // Up and down: the current choice level with the row, the box inside the menu.
    const int rowY = cardRight ? cardY : l.listTop + rowTop(items(ui().page), ui().scrolls[ui().page], row);
    d.top          = rowY - (cur - d.scroll) * 8;
    d.top          = CLAMP(boxTop, d.top, q_max(boxTop, boxBottom - d.rows * 8));
    qvr::menuui::uiSound(qvr::menuui::UiSound::Adjust);
}

// Sets the hovered choice and closes the list.
void pickDropDown(const Item& item)
{
    const float   v    = item.choices[CLAMP(0, ui().dropDown.hover, ui().dropDown.count - 1)].value;
    cvar_t* const cvar = item.cvar;
    closeDropDown();
    if (shownOnlyChoice(cvar, v))
    {
        return; // (a preset's Custom: nothing to set)
    }
    if (cvar->value != v)
        noteEdit(cvar);
    Cvar_SetValueQuick(cvar, v); // (`item` may be gone after this: a page rebuilt by the setting's change)
    qvr::menuui::uiSound(qvr::menuui::UiSound::Adjust);
}

[[nodiscard]] bool insideDropDown(float cx, float cy)
{
    const DropDown& d = ui().dropDown;
    return cx >= d.x - 6 && cx < d.x + d.width + 6 && cy >= d.top - 6 && cy < d.top + d.rows * 8 + 6;
}

[[nodiscard]] bool onDropDownBar(float cx, float cy)
{
    const DropDown& d = ui().dropDown;
    return d.count > d.rows && insideDropDown(cx, cy) && cx >= d.x + d.width - dropDownBar;
}

// The choice under the mouse, or -1.
[[nodiscard]] int dropDownChoiceAt(float cx, float cy)
{
    const DropDown& d = ui().dropDown;
    if (!insideDropDown(cx, cy) || onDropDownBar(cx, cy) || cy < d.top || cy >= d.top + d.rows * 8)
    {
        return -1;
    }
    const int i = d.scroll + static_cast<int>(za::floor((cy - d.top) / 8.f));
    return i < d.count ? i : -1;
}

// The scrollbar's thumb: its top (pixels below the list's top) and height (rows).
void dropDownThumb(int& y, int& height)
{
    const DropDown& d = ui().dropDown;
    height            = q_max(static_cast<int>(d.rows * d.rows / static_cast<float>(d.count) + 0.5f), 2);
    y = static_cast<int>(d.scroll * 8 / static_cast<float>(d.count - d.rows) * (d.rows - height) + 0.5f);
}

void dropDownScrollTo(float cy)
{
    DropDown& d = ui().dropDown;
    if (d.count <= d.rows)
    {
        return;
    }
    int y, height;
    dropDownThumb(y, height);
    const float yrel = cy - d.top - height * 4.f;
    d.scroll = CLAMP(0, static_cast<int>(yrel * (d.count - d.rows) / ((d.rows - height) * 8) + 0.5f), d.count - d.rows);
}

void drawDropDown()
{
    const Item* item = dropDownItem();
    if (!item)
    {
        return;
    }
    const DropDown& d = ui().dropDown;
    M_DrawTextBox(d.x - 8, d.top - 8, d.chars, d.rows);
    const int cur       = currentChoice(*item);
    const int textRight = d.x + d.width - (d.count > d.rows ? dropDownBar : 0);
    char      text[32];
    for (int i = d.scroll; i < d.count && i < d.scroll + d.rows; i++)
    {
        const int y = d.top + (i - d.scroll) * 8;
        if (i == d.hover)
        {
            menuui::drawListHighlight(d.x - 3.f, static_cast<float>(textRight) + 1.f, y);
        }
        q_strlcpy(text, item->choices[i].label, q_min(static_cast<int>(sizeof(text)), d.labelChars + 1));
        if (i == cur)
        {
            M_DrawCharacter(d.x, y, 13); // the choice set now
            M_PrintWhite(d.x + 12, y, text);
        }
        else
        {
            M_Print(d.x + 12, y, text);
        }
    }
    if (d.count > d.rows)
    {
        int y, height;
        dropDownThumb(y, height);
        VR_MenuScrollbarState(d.scrollGrab ? 2 : onDropDownBar(m_mousex, m_mousey) ? 1 : 0, d.top, d.top + 8 * d.rows);
        M_DrawTextBox(d.x + d.width - dropDownBar - 2, d.top + y - 4, 0, height - 1);
    }
}

// A key while the list is open: all of them are its (true), but a corner button's.
bool dropDownKey(int key)
{
    const Item* item = dropDownItem();
    if (!item)
    {
        return false;
    }
    DropDown& d = ui().dropDown;
    switch (key)
    {
        case K_ESCAPE:
        case K_BBUTTON:
        case K_MOUSE2:
        case K_MOUSE4:
            closeDropDown();
            qvr::menuui::uiSound(qvr::menuui::UiSound::Select);
            break;
        case K_UPARROW:
        case K_DOWNARROW:
            d.hover = CLAMP(0, d.hover + (key == K_DOWNARROW ? 1 : -1), d.count - 1);
            dropDownShowHover();
            qvr::menuui::uiSound(qvr::menuui::UiSound::Move);
            break;
        case K_MWHEELUP:
        case K_MWHEELDOWN:
        {
            d.scroll    = CLAMP(0,
                                d.scroll + (key == K_MWHEELDOWN ? 1 : -1) * q_max(1, menuui::wheelRows(d.rows)),
                                q_max(d.count - d.rows, 0));
            const int i = dropDownChoiceAt(m_mousex, m_mousey);
            if (i >= 0)
            {
                d.hover = i;
            }
            break;
        }
        case K_ENTER:
        case K_KP_ENTER:
        case K_ABUTTON:
            pickDropDown(*item);
            break;
        case K_MOUSE1:
        {
            if (onDropDownBar(m_mousex, m_mousey))
            {
                d.scrollGrab = true;
                dropDownScrollTo(m_mousey);
                break;
            }
            const int i = dropDownChoiceAt(m_mousex, m_mousey);
            if (i >= 0)
            {
                d.hover = i;
                pickDropDown(*item);
            }
            else if (!insideDropDown(m_mousex, m_mousey))
            {
                closeDropDown(); // a click outside: closed, nothing else done
                qvr::menuui::uiSound(qvr::menuui::UiSound::Select);
            }
            break;
        }
        default:
            break; // (left and right too: the list's choice is picked, not stepped)
    }
    return true;
}

// The mouse while the list is open: the choice under it highlighted, or its scrollbar dragged.
bool dropDownMousemove(float cx, float cy)
{
    if (!dropDownItem())
    {
        return false;
    }
    DropDown& d = ui().dropDown;
    if (d.scrollGrab)
    {
        if (Key_Seat()->down[K_MOUSE1])
        {
            dropDownScrollTo(cy);
            return true;
        }
        d.scrollGrab = false;
    }
    const int i = dropDownChoiceAt(cx, cy);
    if (i >= 0 && i != d.hover)
    {
        d.hover = i;
        if (ui_mouse_sound.value)
        {
            qvr::menuui::uiSound(qvr::menuui::UiSound::Move);
        }
    }
    return true;
}

// The row being drawn's fade (drawItem): its own tints (dimmed, ticked) multiplied by it.
float rowFade = 1.f;

void pushRowColor(float r, float g, float b, float a)
{
    Draw_PushCanvasColor(r, g, b, a * rowFade);
}

// The selected row's bar (the VR menu style), x0..x1 round letters `dim` tall from y: false where there is none (the
// classic style: Quake's arrow instead; the corner's buttons have the selection).
[[nodiscard]] bool drawRowBar(float x0, float x1, int y, int dim)
{
    return menuui::rowHighlight(x0,
                                x1,
                                static_cast<float>(y) + static_cast<float>(dim) * 0.5f,
                                static_cast<float>(dim) * 0.5f + 1.5f);
}

// The arrow cursor's blinking character (M_DrawArrowCursor's, without its bar).
void drawArrowChar(int x, int y)
{
    M_DrawCharacter(x, y, 12 + (static_cast<int>(realtime * 4) & 1));
}

#include "vr_menu_icons.inc"
#include "vr_menu_colour.inc" // (the colour picker rows)

void drawItemLooked(const Item& item, int y, float open, bool selected);

// A row's widest value (drawItemLooked's `widest`, a world panel's fixed layout: tutfix3). Ironwail's rows' values are
// not listed: room for this many letters (a bar's number, a text's word).
constexpr int classicBarChars  = 6;
constexpr int classicTextChars = 10;

// A slider's widest text: its ends and a step in from each (more decimals there), its Global-style label.
[[nodiscard]] int widestSliderText(const Item& item)
{
    char        buf[64];
    int         most = item.negativeLabel ? static_cast<int>(ZA_STRLEN(item.negativeLabel)) : 0;
    const float values[]{item.min, item.max, item.min + item.step, item.max - item.step};
    for (const float v : values)
    {
        sliderText(item, v, buf, sizeof(buf));
        most = za::max(most, static_cast<int>(ZA_STRLEN(buf)));
    }
    return most;
}

// `text` in `out` at most `chars` characters, cut at a word (a run's " / " parts, else a space) with " ..." after it
// (Select Campaign's run line: never cut mid-word; the row's help has it whole).
void fitAtWord(const char* text, int chars, char* out, za::SizeT size)
{
    const int len = static_cast<int>(ZA_STRLEN(text));
    if (len <= chars)
    {
        q_strlcpy(out, text, size);
        return;
    }
    int cut = 0, cutPart = 0; // (the longest cut at a space; at a " / " part's end)
    for (int p = 1; p < len; ++p)
    {
        if (text[p] != ' ')
        {
            continue;
        }
        int  end  = p; // (the word before the space, a separator's slash and spaces dropped)
        bool part = false;
        while (end > 0 && (text[end - 1] == ' ' || text[end - 1] == '/'))
        {
            part = part || text[end - 1] == '/';
            --end;
        }
        part = part || text[p + 1] == '/';
        if (end > 0 && end + 4 <= chars)
        {
            cut     = end;
            cutPart = part ? end : cutPart;
        }
    }
    cut = cutPart > 0 ? cutPart : cut;
    if (cut == 0)
    {
        q_strlcpy(out, "...", size);
        return;
    }
    q_snprintf(out, size, "%.*s ...", cut, text);
}

// The x of a group's rows (Item::Lead; Sub and Note indented by vr_menu_group_indent): room left of it for the classic
// style's arrow cursor.
constexpr int groupLeft = 14;

// Select Campaign's rows (Item::Lead, Sub, Note; archive/ROUND25.md, "campvis"): a campaign's title big and white, its
// status a small dim tag at the right; its Continue indented under it, a play mark before it, its age dim after it; the
// run on a small dim line under that (part of the Continue row), cut at a word. The selected row's bar (or the classic
// style's arrow) round its text; a note line selected with its row is drawn as bright as the row.
void drawGroupRow(const Item& item, int y, bool selected)
{
    const int   dim    = letterSize(item);
    const bool  dimmed = item.dimArg && item.dimArg(item.arg);
    const char* text   = item.infoArg ? item.infoArg(item.arg) : item.label;
    const char* tag    = item.tagArg ? item.tagArg(item.arg) : "";
    const int   indent = groupLeft +
                         (item.look == Item::Lead ? 0 : static_cast<int>(CLAMP(0.f, vr_menu_group_indent.value, 40.f)));
    const int   markRoom = 10; // (Sub's play mark; Note's line under its text)
    const int   minorDim = static_cast<int>(za::round(8.f * CLAMP(0.5f, vr_menu_minor_scale.value, 1.f)));
    const float tagAlpha = CLAMP(0.2f, vr_menu_minor_alpha.value, 1.f);
    if (item.look == Item::Note)
    {
        char line[64];
        fitAtWord(text, (316 - indent - markRoom) / q_max(dim, 1), line, sizeof(line));
        pushRowColor(1.f, 1.f, 1.f, dimmed ? 0.4f : 1.f);
        M_PrintEx(indent + markRoom, y, dim, line);
        Draw_PopCanvasColor();
        return;
    }
    const char* tagLeft    = item.look == Item::Lead && item.tagLeftArg ? item.tagLeftArg(item.arg) : "";
    const int   tagLeftLen = static_cast<int>(ZA_STRLEN(tagLeft));
    const int textX = item.look == Item::Sub ? indent + markRoom : indent + (tagLeftLen > 0 ? minorDim * tagLeftLen + 6 : 0);
    const int textEnd = textX + dim * static_cast<int>(ZA_STRLEN(text));
    int       barEnd  = textEnd;
    int       tagX    = 0;
    const int tagLen  = static_cast<int>(ZA_STRLEN(tag));
    if (tagLen > 0)
    {
        if (item.look == Item::Lead)
        {
            tagX = q_max(318 - minorDim * tagLen, textEnd + 6); // (right-aligned, never over the title)
        }
        else
        {
            tagX   = textEnd + dim;
            barEnd = tagX + minorDim * tagLen;
        }
    }
    if (selected)
    {
        if (!drawRowBar(static_cast<float>(indent - 4), static_cast<float>(barEnd + 4), y, dim))
        {
            drawArrowChar(indent - 12, y + (dim - 8) / 2);
        }
    }
    pushRowColor(1.f, 1.f, 1.f, dimmed ? 0.4f : 1.f);
    if (item.look == Item::Sub)
    {
        menuui::paintFoldArrow(static_cast<float>(indent) + 3.f,
                               static_cast<float>(y) + static_cast<float>(dim) * 0.5f,
                               static_cast<float>(dim) * 0.38f,
                               0.f); // (the play mark: the fold arrow's folded, pointing right)
    }
    if (item.look == Item::Lead || selected)
    {
        M_PrintWhiteEx(textX, y, dim, text);
    }
    else
    {
        M_PrintEx(textX, y, dim, text);
    }
    Draw_PopCanvasColor();
    if (tagLen > 0 || tagLeftLen > 0)
    {
        pushRowColor(1.f, 1.f, 1.f, (dimmed ? 0.6f : 1.f) * tagAlpha);
        if (tagLen > 0)
        {
            M_PrintEx(tagX, y + dim - minorDim, minorDim, tag); // (small, on its text's baseline)
        }
        if (tagLeftLen > 0)
        {
            M_PrintEx(indent, y + dim - minorDim, minorDim, tagLeft);
        }
        Draw_PopCanvasColor();
    }
}

// A Search result's row's flash now (archive/ROUND25.md, "campvis"): vr_menu_flash_strength, pulsing, fading out over
// vr_menu_flash_time from the landing; 0: none (over, or off).
[[nodiscard]] float flashAlpha()
{
    const float time = CLAMP(0.f, vr_menu_flash_time.value, 5.f);
    const float t    = static_cast<float>(realtime - ui().flashStart);
    if (ui().flashPage < 0 || time <= 0.f || t < 0.f || t >= time)
    {
        return 0.f;
    }
    const float fade  = CLAMP(0.f, (1.f - t / time) * 2.f, 1.f); // (whole for the first half, then fading out)
    const float pulse = 0.7f + 0.3f * ZA_MATH_COSF(t * 2.f * 3.14159265f * 2.5f);
    return CLAMP(0.f, vr_menu_flash_strength.value, 1.f) * fade * pulse;
}

// The flash behind row `i` at y: a glowing bar across the rows' width, stronger than the selection's.
void drawFlash(const za::Vector<Item>& list, int i, int y)
{
    const float a = flashAlpha();
    if (a <= 0.f)
    {
        return;
    }
    const float half = static_cast<float>(fullHeight(list[i])) * 0.5f;
    menuui::paintFlash(8.f, 312.f, static_cast<float>(y) + half, half + 2.f, a);
}

// The note icon (developer level): a small record dot beside a row. Clicking it records a voice note tagged with the
// menu screen and the entry it belonged to (the note's context, vr_voicenotes.cpp). Where the dot sits for `item`,
// drawn at its row top `y` in menu coordinates -- just right of the row's label, in the gap before its value. False:
// this kind of row carries no icon (status text, an icon picker's row, a wide or group row).
[[nodiscard]] bool noteIconSpot(const Item& item, int y, float& xc, float& yc)
{
    if (item.hidden || iconRowOn(item) || item.kind == Item::Info || item.wide || item.look == Item::Note)
    {
        return false;
    }
    if (item.look == Item::Lead || item.look == Item::Sub)
    {
        // A group row (drawGroupRow's geometry, mirrored): the dot just right of the title -- or, when a tag hugs the
        // title (always, for a Sub's), just right of the tag. False when there's no room before the canvas' right edge.
        const int dim = letterSize(item);
        const int indent = groupLeft +
                           (item.look == Item::Lead ? 0 : static_cast<int>(CLAMP(0.f, vr_menu_group_indent.value, 40.f)));
        const int   minorDim   = static_cast<int>(za::round(8.f * CLAMP(0.5f, vr_menu_minor_scale.value, 1.f)));
        const char* tag        = item.tagArg ? item.tagArg(item.arg) : "";
        const int   tagLen     = static_cast<int>(ZA_STRLEN(tag));
        const char* tagLeft    = item.look == Item::Lead && item.tagLeftArg ? item.tagLeftArg(item.arg) : "";
        const char* text       = item.infoArg ? item.infoArg(item.arg) : item.label;
        const int   tagLeftLen = static_cast<int>(ZA_STRLEN(tagLeft));
        const int textX = item.look == Item::Sub ? indent + 10 : indent + (tagLeftLen > 0 ? minorDim * tagLeftLen + 6 : 0);
        const int textEnd = textX + dim * static_cast<int>(ZA_STRLEN(text));
        int       spot    = textEnd + 7;
        if (item.look == Item::Lead && tagLen > 0)
        {
            const int tagX = q_max(318 - minorDim * tagLen, textEnd + 6); // (its tag, right-aligned, never over the title)
            if (spot + 5 > tagX)
            {
                return false; // (the title reaches the tag: no room for the dot)
            }
        }
        else if (item.look == Item::Sub && tagLen > 0)
        {
            spot = textEnd + dim + minorDim * tagLen + 7; // (a Sub's tag hugs the title: the dot goes past it)
        }
        if (spot > 312)
        {
            return false; // (no room before the canvas' right edge)
        }
        xc = static_cast<float>(spot);
        yc = static_cast<float>(y) + static_cast<float>(dim) * 0.5f;
        return true;
    }
    if (item.kind == Item::Header)
    {
        // A section's centred title: the dot just right of its text.
        const HeaderFit head = headerFit(item, qvr::menu::isWorldInstance(drawnInstance));
        const float     cx   = qvr::menu::isWorldInstance(drawnInstance) ? worldCentreX : 160.f;
        xc                   = cx + static_cast<float>(head.dim * head.len) * 0.5f + 7.f;
        yc                   = static_cast<float>(y + fullHeight(item) - head.dim) + head.dim * 0.5f;
        return true;
    }
    if (item.look == Item::Button)
    {
        // A large centred button: the dot just right of the button.
        const int   dim = letterSize(item);
        const int   len = item.label ? static_cast<int>(ZA_STRLEN(item.label)) : 0;
        const float w   = za::fmax(static_cast<float>(dim * (len + 6)), 120.f);
        xc              = 160.f + w * 0.5f + 7.f;
        yc              = static_cast<float>(y) + static_cast<float>(fullHeight(item)) * 0.5f;
        return true;
    }
    // A normal setting row: just right of its right-aligned label, the row's middle.
    xc = static_cast<float>(midPos) - 20.f;
    yc = static_cast<float>(y) + static_cast<float>(fullHeight(item)) * 0.5f;
    return true;
}

// The note icon itself: the record dot (the colours' red), a hair of light round it so it reads on any row's fill.
void paintNoteIcon(float xc, float yc)
{
    const qvr::menupaint::Painter p;
    p.disc(xc, yc, 4.3f, glm::vec4{1.f, 1.f, 1.f, 0.28f});   // a soft light rim
    p.disc(xc, yc, 3.2f, qvr::menupaint::colors::recording); // the record dot
}

// Whether the mouse is on row `i`'s note icon (developer level only; the icon's spot as drawn, the list unlagged --
// the same geometry iconAtRow hit-tests with).
[[nodiscard]] bool noteIconAt(const za::Vector<Item>& list, int i, float cx, float cy)
{
    const int first = ui().scrolls[ui().page];
    if (i < first || i >= static_cast<int>(list.size()) || !qvr::menu::developerLevel())
    {
        return false;
    }
    float xc, yc;
    if (!noteIconSpot(list[i], layout().listTop + rowTop(list, first, i), xc, yc))
    {
        return false;
    }
    const float dx = cx - xc, dy = cy - yc;
    return dx * dx + dy * dy <= 49.f; // (7 px: the dot's size, plus a margin forgiving of a laser's aim)
}

// Row `item` at y, `open` its fold (0..1: a folding section's rows fade; a header's arrow turns), drawn as its look
// has it (Item::Look): a footer's fainter (vr_menu_minor_alpha).
void drawItem(const Item& item, int y, float open, bool selected)
{
    // (a group's note line too, unless its row is selected: then it reads as the rest of its row)
    float fade = item.look == Item::Minor || (item.look == Item::Note && !selected)
                     ? CLAMP(0.2f, vr_menu_minor_alpha.value, 1.f)
                     : 1.f;
    if (item.kind != Item::Header && open < 1.f)
    {
        fade *= VR_MenuFoldFade(open);
    }
    if (fade <= 0.f)
    {
        return;
    }
    rowFade = fade;
    if (fade < 1.f)
    {
        Draw_PushCanvasColor(1.f, 1.f, 1.f, fade);
    }
    drawItemLooked(item, y, open, selected);
    if (qvr::menu::developerLevel())
    {
        // The note icon (developer level), after the row so it sits on top, taking the row's fade.
        float xc, yc;
        if (noteIconSpot(item, y, xc, yc))
        {
            Draw_PushCanvasColor(1.f, 1.f, 1.f, fade); // the row's fade, not a widget's tint
            paintNoteIcon(xc, yc);
            Draw_PopCanvasColor();
        }
    }
    if (fade < 1.f)
    {
        Draw_PopCanvasColor();
    }
    rowFade = 1.f;
}

void searchText(float x, float y, float size, float width, const char* text, bool white);

// The same value widget is used on its page and in Search.
void drawItemValue(const Item& item, int left, int y, int y8, int dim, bool selected, int& right, int& widest, int width = 0)
{
    // A card can be narrower than a page. Fit just the value, keeping the bar at its normal size.
    const auto valueText = [&](const char* text, int offset)
    {
        if (!width || offset + dim * static_cast<int>(ZA_STRLEN(text)) <= width)
            return text;
        const float space = static_cast<float>(q_max(0, width - offset));
        const float size  = q_max(5.f, space / static_cast<float>(q_max(1, static_cast<int>(ZA_STRLEN(text)))));
        searchText(left + offset, y + (8.f - size) * .5f, size, space, text, false);
        return "";
    };
    char buf[64];
    switch (item.kind)
    {
        case Item::Slider:
        {
            if (const ColourRow* colour = colourRowOf(item.cvar)) // (a colour's row: its swatch and values, vr_menu_colour.inc)
            {
                char text[96];
                colourRowText(*colour, text, sizeof(text));
                drawColourRow(*colour, left, y8, text);
                right  = left + colourRowTextX + 8 * static_cast<int>(ZA_STRLEN(text));
                widest = left + colourRowTextX + 8 * colourRowTextWidest(*colour);
                break;
            }
            const float value = valueOf(item);
            if (item.negativeLabel && value < 0.f)
            {
                q_strlcpy(buf, item.negativeLabel, sizeof(buf));
            }
            else
            {
                sliderText(item, value, buf, sizeof(buf));
            }
            // Past an end: the thumb stays there, marked, and the value (the real one) is white.
            const float range = (value - item.min) / (item.max - item.min);
            const int   past  = item.negativeLabel && value < 0.f ? 0 : pastEnd(item, value);
            char        tinted[64];
            const char* text = valueText(past ? COM_TintString(buf, tinted, sizeof(tinted)) : buf, 96);
            if (!menuui::drawSlider(left, y8, range, past, text))
            {
                M_DrawSlider(left, y8, CLAMP(0.f, range, 1.f), text);
            }
            right  = left + 96 + 8 * static_cast<int>(ZA_STRLEN(buf));
            widest = left + 96 + 8 * widestSliderText(item);
            break;
        }
        case Item::Cycle:
            if (isToggle(item))
            {
                M_DrawCheckbox(left, y8, item.unavailable && !item.othersValue ? 0.f : valueOf(item)); // a switch in the VR menu style
                right = left + 20;
            }
            else
            {
                const char* choice = valueText(item.choices[currentChoice(item)].label, 0);
                if (item.look == Item::Big)
                {
                    M_PrintWhiteEx(left, y, dim, choice); // (Run Setup's Difficulty: its choice stands out)
                }
                else
                {
                    M_PrintEx(left, y, dim, choice);
                }
                right = left + dim * static_cast<int>(ZA_STRLEN(choice));
                for (const Choice& c : item.choices)
                {
                    widest = za::max(widest, left + dim * static_cast<int>(ZA_STRLEN(c.label)));
                }
            }
            break;
        case Item::Action:
            if (item.actionArg == beginNameEdit)
            {
                NameEdit&                field     = ui().nameEdit;
                const char*              var       = nameVar(item.arg);
                const bool               editing   = field.var && !strcmp(field.var, var);
                const int                size      = 8;
                const int                fullWidth = (NameEdit::limit + 1) * size;
                const int                span      = width ? q_min(width, fullWidth) : fullWidth;
                const menupaint::Painter p;
                namespace colors = menupaint::colors;
                p.rounded(left - 2, left + span + 2, y8 + 4, 4.f * p.k, 2.f, editing ? colors::highlightEdge : colors::boxBorder);
                p.rounded(left - 1, left + span + 1, y8 + 4, 4.f * p.k - 1.f, 2.f, colors::track);
                if (editing)
                    textedit::drawString(field.text, field.edit, left, y8, size, span);
                else
                    searchText(left, y8, size, span, Cvar_VariableString(var), true);
                right = widest = left + span + 2;
                break;
            }
            M_PrintEx(left - 4, y, dim, "...");
            right = left - 4 + 3 * dim;
            if (item.filterMatches > 0) // (a submenu with the filter's matches in it: menufilter2)
            {
                const char* note = va("%d match%s", item.filterMatches, item.filterMatches == 1 ? "" : "es");
                M_PrintWhiteEx(right + dim, y, dim, note);
                right += dim * (1 + static_cast<int>(ZA_STRLEN(note)));
            }
            break;
        case Item::Key:
            right = left + za::max(80, drawKeyRow(item, y8, selected));
            break;
        case Item::Classic: // (Ironwail's option: its value as its own row draws it)
        {
            if (M_Options_Opens(item.arg))
            {
                M_PrintEx(left - 4, y, dim, "...");
                right = left - 4 + 3 * dim;
                break;
            }
            float     frac = 0.f;
            const int how  = M_Options_Value(item.arg, buf, sizeof(buf), &frac);
            if (how == 1)
            {
                const char* text = valueText(buf, 96);
                if (!menuui::drawSlider(left, y8, frac, 0, text))
                {
                    M_DrawSlider(left, y8, frac, text);
                }
                right  = left + 96 + 8 * static_cast<int>(ZA_STRLEN(buf));
                widest = left + 96 + 8 * classicBarChars; // (its values unlisted: room for them)
            }
            else if (how == 2)
            {
                M_DrawCheckbox(left, y8, frac);
                right = left + 20;
            }
            else
            {
                M_PrintEx(left, y, dim, valueText(buf, 0));
                right  = left + dim * static_cast<int>(ZA_STRLEN(buf));
                widest = left + dim * classicTextChars;
            }
            break;
        }
        default:
            break;
    }
}

// A button's picture (Item::mark), as the shortcuts' icons (Misc/quakevr/make_mode_icons.py): 1 a headset from the
// front (its visor, the nose's notch, the strap over it), 2 a monitor on its stand; `s` the letters' size, x its left.
void drawButtonMark(int mark, float x, float yc, float s)
{
    const menupaint::Painter p;
    const glm::vec4          ink{0.96f, 0.93f, 0.86f, 1.f};
    const float              w = s * 1.5f;
    // From v0 to v1 below the middle, in the across units (the canvas is stretched upright by p.k: Painter's halves are
    // divided by it, so the centres are too).
    const auto box = [&](float x0, float x1, float v0, float v1, float r)
    { p.rounded(x0, x1, yc + (v0 + v1) * 0.5f / p.k, (v1 - v0) * 0.5f, r, ink); };
    if (mark == 1)
    {
        const float h = s * 0.8f, t = za::fmax(1.f, s * 0.14f);
        box(x + w * 0.1f, x + w * 0.9f, -h * 0.5f - t * 1.5f, -h * 0.5f, t * 0.5f); // (the strap's loop over it)
        box(x + w * 0.1f, x + w * 0.1f + t, -h * 0.5f - t * 1.5f, -h * 0.2f, 0.f);
        box(x + w * 0.9f - t, x + w * 0.9f, -h * 0.5f - t * 1.5f, -h * 0.2f, 0.f);
        box(x, x + w, -h * 0.3f, h * 0.2f, s * 0.2f);         // (the visor)
        box(x, x + w * 0.38f, -h * 0.1f, h * 0.5f, s * 0.2f); // (its sides, the nose's notch between)
        box(x + w * 0.62f, x + w, -h * 0.1f, h * 0.5f, s * 0.2f);
        return;
    }
    const float top = -s * 0.5f, bottom = s * 0.2f, t = za::fmax(1.f, s * 0.12f);
    box(x, x + w, top, top + t, 0.f); // (the screen's frame)
    box(x, x + w, bottom - t, bottom, 0.f);
    box(x, x + t, top, bottom, 0.f);
    box(x + w - t, x + w, top, bottom, 0.f);
    box(x + w * 0.44f, x + w * 0.56f, bottom, bottom + s * 0.18f, 0.f); // (the stand)
    box(x + w * 0.22f, x + w * 0.78f, bottom + s * 0.18f, bottom + s * 0.18f + t, 0.f);
}

void drawFavorite(const Item& item, float x, float cy, bool selected)
{
    const bool               pinned = pinnedSetting(item.cvar->name);
    const menupaint::Painter p;
    const auto ink = pinned ? menupaint::colors::thumb : glm::vec4{.72f, .66f, .55f, selected ? .85f : .38f};
    // Pixel star, dim until pinned.
    constexpr int mask[] = {8, 8, 127, 62, 28, 54, 34};
    for (int r = 0; r < 7; ++r)
        for (int j = 0; j < 7; ++j)
            if (mask[r] & (1 << j))
                p.rect(x + j - 3.5f, x + j - 2.5f, cy + (r - 3.f) / p.k, .52f, ink);
}

bool shortcutAction(const Item& item, bool pin, bool reset, int source)
{
    if (reset && item.kind != Item::Key && rowChanged(item) && !lockedItem(item))
    {
        noteEdit(item.cvar);
        resetRow(item);
        menuPages.done[source] = false;
        return true;
    }
    if (pin && canFavorite(item, ui().page) && !worldPanelPage(ui().page))
    {
        rememberShortcut(menuPages.favorites, item.cvar->name, 4096, true, ui().page == pageIndex(pageSearch) ? source : -1);
        menuPages.done[pageIndex(pageFavorites)] = false;
        menuui::uiSound(menuui::UiSound::Select);
        return true;
    }
    return false;
}

bool favoriteKey(int key)
{
    return key == K_INS || (key == K_XBUTTON && Key_Seat()->down[K_LSHOULDER]);
}

void drawItemLooked(const Item& item, int y, float open, bool selected)
{
    if (item.kind == Item::Header)
    {
        // Its letters (vr_menu_header_scale) from its row's bottom up into the gap above it; the fold's arrow left of
        // them, turned down while open.
        const HeaderFit head   = headerFit(item, menu::isWorldInstance(drawnInstance)); // (a long one fitted, or cut)
        const int       dim    = head.dim;
        const int       len    = head.len;
        const int       x      = static_cast<int>(za::round(
            (menu::isWorldInstance(drawnInstance) ? worldCentreX : 160.f) - static_cast<float>(dim * len) * 0.5f));
        const int       ty     = y + fullHeight(item) - dim;
        const bool      fold   = foldsOn(ui().page);
        const float     arrowX = static_cast<float>(x) - static_cast<float>(dim) * 0.5f - 5.f;
        if (selected && !drawRowBar(fold ? arrowX - static_cast<float>(dim) * 0.5f - 4.f : x - 4.f,
                                    static_cast<float>(x + dim * len + 4),
                                    ty,
                                    dim))
        {
            M_DrawArrowCursor(static_cast<int>(arrowX) - 16, ty + (dim - 8) / 2);
        }
        if (fold)
        {
            menuui::paintFoldArrow(arrowX,
                                   static_cast<float>(ty) + static_cast<float>(dim) * 0.5f,
                                   static_cast<float>(dim) * 0.32f,
                                   open);
        }
        // Part of a world panel's view (centred on the rows: not part of their middle). panelstudio, his note of
        // 2026-12-05: a header was never noted, so a fit panel's view (vr_worldui.cpp viewOf) ended at the last row
        // shown and a section folded below it (or every section folded: only the page's name left) was cut off.
        noteWorldRow(fold ? arrowX - static_cast<float>(dim) * 0.5f - 4.f : static_cast<float>(x - 4),
                     static_cast<float>(x + dim * len + 4),
                     static_cast<float>(ty),
                     static_cast<float>(ty + dim),
                     true);
        if (head.cut)
        {
            char shown[512];
            q_snprintf(shown, sizeof(shown), "%.*s..", za::max(0, za::min(len - 2, 500)), item.label);
            M_PrintWhiteEx(x, ty, dim, shown);
        }
        else
        {
            M_PrintWhiteEx(x, ty, dim, item.label);
        }
        return;
    }
    if (iconRowOn(item))
    {
        // (an icon picker: vr_menu_icons.inc; a locked one dimmed as a row is)
        const float fade = rowFade;
        rowFade *= lockedItem(item) ? 0.5f : 1.f;
        drawIconRow(item, y, selected);
        rowFade = fade;
        return;
    }
    if (item.look == Item::Button)
    {
        // A button of its own across the middle (Run Setup's Start), lit while selected.
        const int   dim   = letterSize(item);
        const int   len   = static_cast<int>(ZA_STRLEN(item.label));
        const int   markW = item.mark ? dim * 2 : 0; // (its picture, and a gap)
        const float w     = za::fmax(static_cast<float>(dim * (len + 6) + markW), 120.f);
        const float x0    = 160.f - w * 0.5f;
        const float half  = static_cast<float>(fullHeight(item)) * 0.5f;
        const float yc    = static_cast<float>(y) + half;
        menuui::paintButton(x0, x0 + w, yc, half, selected);
        const int textX = 160 - (dim * len + markW) / 2 + markW;
        if (item.mark)
        {
            drawButtonMark(item.mark, static_cast<float>(textX - markW), yc, static_cast<float>(dim));
        }
        M_PrintWhiteEx(textX, static_cast<int>(yc) - dim / 2, dim, item.label);
        return;
    }
    if (item.kind == Item::Info && item.progress)
    {
        const float f = item.progress();
        if (f < 0.f)
        {
            return;
        }
        // The bar from 16 to 200, its text from 208 (14 characters: "100% 1:02:03").
        constexpr int x0 = 16, x1 = 200;
        if (!menuui::drawProgress(x0, x1, y, f))
        {
            Draw_Fill(x0, y + 1, x1 - x0, 6, 4, 1.f); // (the palette's dark grey)
            Draw_Fill(x0, y + 1, static_cast<int>((x1 - x0) * CLAMP(0.f, f, 1.f)), 6, 192, 1.f); // (its yellow)
        }
        char text[15];
        q_strlcpy(text, item.info ? item.info() : "", sizeof(text));
        M_Print(x1 + 8, y, text);
        return;
    }
    if (item.kind == Item::Info)
    {
        char text[41];
        q_strlcpy(text, item.infoArg ? item.infoArg(item.arg) : item.info ? item.info() : "", sizeof(text));
        const int len = static_cast<int>(ZA_STRLEN(text));
        if (item.look == Item::Lead || item.look == Item::Sub)
        {
            // Bright (the start's pages: a title 16 high, as fits in 312; a line 8 high).
            const int dim = item.look == Item::Lead ? CLAMP(8, 312 / q_max(len, 1), 16) : 8;
            M_PrintWhiteEx(160 - dim * len / 2, y + za::max(fullHeight(item) - dim, 0) / 2, dim, text);
            return;
        }
        M_Print((320 - 8 * len) / 2, y + za::max(item.minHeight - 8, 0) / 2, text);
        return;
    }

    // A tint: 1 green (passed), 2 red (failed); `alpha` the row's dimming.
    const auto pushTint = [](int tint, float alpha)
    {
        if (tint == 1)
        {
            pushRowColor(0.45f, 1.f, 0.45f, alpha);
        }
        else if (tint == 2)
        {
            pushRowColor(1.f, 0.4f, 0.35f, alpha);
        }
        else if (tint == 3)
        {
            pushRowColor(1.f, 0.85f, 0.2f, alpha); // (yellow: the Sound Mixer's Mute on)
        }
        else
        {
            pushRowColor(1.f, 1.f, 1.f, alpha);
        }
    };
    if (item.wide && item.buttons > 0 && item.buttonLabel)
    {
        // A button row: its buttons side by side, the one picked bracketed while the item is selected.
        if (selected)
        {
            VR_MenuDrawHighlight(4, y);
        }
        const int cell = 320 / item.buttons;
        for (int b = 0; b < item.buttons; b++)
        {
            char       text[41];
            const bool picked = selected && b == CLAMP(0, ui().button, item.buttons - 1);
            q_snprintf(text, sizeof(text), picked ? "[ %s ]" : "%s", item.buttonLabel(item.arg, b));
            const int  x    = b * cell + (cell - 8 * static_cast<int>(ZA_STRLEN(text))) / 2;
            const bool dim  = item.buttonDim && item.buttonDim(item.arg, b);
            const int  tint = item.buttonTint ? item.buttonTint(item.arg, b) : 0;
            pushTint(tint, dim ? 0.35f : 1.f);
            if (picked || tint != 0)
            {
                M_PrintWhite(x, y, text);
            }
            else
            {
                M_Print(x, y, text);
            }
            Draw_PopCanvasColor();
        }
        return;
    }
    if (item.wide && (item.look == Item::Lead || item.look == Item::Sub || item.look == Item::Note))
    {
        drawGroupRow(item, y, selected);
        return;
    }
    if (item.wide)
    {
        // A row of a list: its text across the width, white while selected.
        char text[41];
        q_strlcpy(text, item.infoArg ? item.infoArg(item.arg) : item.label, sizeof(text));
        const bool dim  = item.dimArg && item.dimArg(item.arg);
        const int  tint = item.markArg ? item.markArg(item.arg) : 0;
        if (selected && item.dimArg)
        {
            VR_MenuDrawHighlight(4, y); // (the Checklist's: each line of the item picked; the VR style's only)
        }
        const bool tinted = dim || tint != 0;
        if (tinted)
        {
            pushTint(tint, dim ? 0.4f : 1.f);
        }
        if (selected || tint != 0)
        {
            M_PrintWhite(0, y, text);
        }
        else
        {
            M_Print(0, y, text);
        }
        if (tinted)
        {
            Draw_PopCanvasColor();
        }
        return;
    }

    if (item.toggles > 0 && item.toggleLabel)
    {
        // Small toggles from x 0 (Item::toggles: the Sound Mixer's M / S / P), then the meter's bar up to the label.
        for (int b = 0; b < item.toggles; b++)
        {
            const int tint = item.toggleTint ? item.toggleTint(item.arg, b) : 0;
            pushTint(tint, 1.f);
            const int x = b * menuToggleWidth + (menuToggleWidth - 8) / 2;
            if (tint != 0)
            {
                // On: boxed (the menu's theme can recolour a tint: the box shows it whatever the colours).
                Draw_Fill(x - 2, y - 2, 12, 1, 254, 1.f);
                Draw_Fill(x - 2, y + 9, 12, 1, 254, 1.f);
                Draw_Fill(x - 2, y - 2, 1, 12, 254, 1.f);
                Draw_Fill(x + 9, y - 2, 1, 12, 254, 1.f);
                M_PrintWhite(x, y, item.toggleLabel(item.arg, b));
            }
            else
            {
                M_Print(x, y, item.toggleLabel(item.arg, b));
            }
            Draw_PopCanvasColor();
        }
        if (item.meter)
        {
            const int   x0 = item.toggles * menuToggleWidth + 4;
            const int   x1 = x0 + item.meterWidth; // (one width down a page: the bars line up)
            const float f  = CLAMP(0.f, item.meter(item.arg), 1.f);
            const int col  = f > 0.9375f ? 250 : f > 0.875f ? 192 : 60; // (red over -3 dB of 48, yellow over -6, green)
            Draw_Fill(x0, y + 2, x1 - x0, 4, 1, 1.f);                   // (the palette's near black)
            Draw_Fill(x0, y + 2, static_cast<int>(static_cast<float>(x1 - x0) * f), 4, col, 1.f);
        }
    }

    // Its letters' size (a footer's smaller, Run Setup's Difficulty bigger: Item::Look), centred in its row as it is
    // unfolded; the selected row's bar from its label to its value's end.
    const int  dim    = item.look == Item::Normal ? 8 : letterSize(item);
    const int  labelX = midPos - 28 - dim * static_cast<int>(ZA_STRLEN(item.label));
    const bool marked = rowChanged(item);
    const int  y8     = y + (fullHeight(item) - 8) / 2; // (the widgets' own size: sliders, switches, key rows)
    y += (fullHeight(item) - dim) / 2;
    int right = midPos;
    // How far right the value can reach over every value the row can show (a world panel's fit: noteWorldRow), so a
    // panel's layout and its letters' size never change as a value does (his words 2026-12-01, words_1201t 11: "the
    // panel precalculated the maximum size needed and never dynamically resized/relayouted while changing options").
    int        widest = midPos;
    const bool locked = lockedItem(item); // the remote server's rule (or unavailable()): dimmed, its value shown
    const bool dimmed = locked || otherModeItem(item); // (the other mode's setting: dimmed alike, still changed here)
    if (dimmed)
    {
        pushRowColor(1.f, 1.f, 1.f, 0.5f);
    }
    if (menu::barePage())
    {
        M_PrintWhiteEx(labelX, y, dim, item.label); // (the start's pages: bright)
    }
    else
    {
        M_PrintEx(labelX, y, dim, item.label);
    }
    if (canFavorite(item, ui().page) && m_state == m_vr && !worldPanelPage(ui().page) && !menu::barePage())
    {
        drawFavorite(item, midPos - 9.f, y8 + 4.f, selected);
    }
    if (marked)
    {
        // Changed from its default (Changed Settings lists them): left of the label however long (a long label's
        // reaches left of x 0; pageRowsLeft keeps the corner's buttons clear of the mark too).
        M_PrintWhite(labelX - 10, y + (dim - 8) / 2, "*");
    }

    drawItemValue(item, midPos, y, y8, dim, selected, right, widest);
    if (dimmed)
    {
        Draw_PopCanvasColor();
    }
    noteWorldRow(static_cast<float>(labelX - 14),
                 static_cast<float>(za::max(right, widest) + 6),
                 static_cast<float>(y),
                 static_cast<float>(y + dim));

    if (selected)
    {
        if (drawRowBar(static_cast<float>(labelX - (marked ? 14 : 6)), static_cast<float>(right + 6), y, dim))
        {
            drawArrowChar(midPos - 20, y + (dim - 8) / 2);
        }
        else
        {
            M_DrawArrowCursor(midPos - 20, y + (dim - 8) / 2);
        }
    }
}

#include "vr_menu_help.inc"

// A slider's extent (vr_menu_rows.inc): none, Item::extend() or Item::extend(lo, hi).
struct Extent
{
    int   how; // 0 none, 1 four bars' widths, 2 lo..hi
    float lo;
    float hi;

    [[nodiscard]] Item apply(const Item& i) const
    {
        return how == 0 ? i : how == 1 ? i.extend() : i.extend(lo, hi);
    }
};

constexpr Extent noExt{0, 0.f, 0.f};

[[nodiscard]] constexpr Extent ext()
{
    return {1, 0.f, 0.f};
}

[[nodiscard]] constexpr Extent ext(float lo, float hi)
{
    return {2, lo, hi};
}

// vr_menu_rows.inc as data (buildtu, BUILD_SPEED.md): one constant table of every row, read by row(). (It was one
// switch of ~2800 cases each building its Item inline: 3.5-3.9 s of codegen, the build's costliest function.)
// A cycle's choices: one constant array per cycle row.
namespace rowchoices
{
#define QVR_TOGGLE(name, label, text)
#define QVR_TOGGLE_BYNAME(name, label, text)
#define QVR_SLIDER(name, label, lo, hi, step, format, extent, text)
#define QVR_SLIDER_BYNAME(name, label, lo, hi, step, format, extent, text)
#define QVR_CYCLE(name, label, text, ...)        constexpr Choice name[] = {__VA_ARGS__};
#define QVR_CYCLE_BYNAME(name, label, text, ...) constexpr Choice name[] = {__VA_ARGS__};
#define QVR_KEY(name, label, text)
#include "vr_menu_rows.inc"
#undef QVR_TOGGLE
#undef QVR_TOGGLE_BYNAME
#undef QVR_SLIDER
#undef QVR_SLIDER_BYNAME
#undef QVR_CYCLE
#undef QVR_CYCLE_BYNAME
#undef QVR_KEY
} // namespace rowchoices

struct RowSpec
{
    enum Kind : unsigned char
    {
        Toggle,
        Slider,
        Cycle,
        Key
    };

    Kind          kind;
    cvar_t*       cvar; // its cvar, or null: found by `name` when the page is built (the _BYNAME rows)
    const char*   name; // (the _BYNAME rows)
    const char*   label;
    const char*   help;
    float         lo, hi, step; // (sliders)
    const char*   format;       // (sliders)
    Extent        extent;       // (sliders)
    const Choice* choices;      // (cycles)
    int           choiceCount;
};

[[nodiscard]] constexpr RowSpec toggleSpec(cvar_t* cvar, const char* name, const char* label, const char* help)
{
    return {RowSpec::Toggle, cvar, name, label, help, 0.f, 0.f, 0.f, nullptr, noExt, nullptr, 0};
}

[[nodiscard]] constexpr RowSpec sliderSpec(
    cvar_t*     cvar,
    const char* name,
    const char* label,
    float       lo,
    float       hi,
    float       step,
    const char* format,
    Extent      extent,
    const char* help)
{
    return {RowSpec::Slider, cvar, name, label, help, lo, hi, step, format, extent, nullptr, 0};
}

template <int N>
[[nodiscard]] constexpr RowSpec cycleSpec(cvar_t*     cvar,
                                          const char* name,
                                          const char* label,
                                          const char* help,
                                          const Choice (&choices)[N])
{
    return {RowSpec::Cycle, cvar, name, label, help, 0.f, 0.f, 0.f, nullptr, noExt, choices, N};
}

[[nodiscard]] constexpr RowSpec keySpec(cvar_t* cvar, const char* label, const char* help)
{
    return {RowSpec::Key, cvar, nullptr, label, help, 0.f, 0.f, 0.f, nullptr, noExt, nullptr, 0};
}

constexpr RowSpec rowSpecs[] = {
#define QVR_TOGGLE(name, label, text)        toggleSpec(&name, nullptr, label, text),
#define QVR_TOGGLE_BYNAME(name, label, text) toggleSpec(nullptr, #name, label, text),
#define QVR_SLIDER(name, label, lo, hi, step, format, extent, text) \
    sliderSpec(&name, nullptr, label, lo, hi, step, format, extent, text),
#define QVR_SLIDER_BYNAME(name, label, lo, hi, step, format, extent, text) \
    sliderSpec(nullptr, #name, label, lo, hi, step, format, extent, text),
#define QVR_CYCLE(name, label, text, ...)        cycleSpec(&name, nullptr, label, text, rowchoices::name),
#define QVR_CYCLE_BYNAME(name, label, text, ...) cycleSpec(nullptr, #name, label, text, rowchoices::name),
#define QVR_KEY(name, label, text)               keySpec(&name, label, text),
#include "vr_menu_rows.inc"
#undef QVR_TOGGLE
#undef QVR_TOGGLE_BYNAME
#undef QVR_SLIDER
#undef QVR_SLIDER_BYNAME
#undef QVR_CYCLE
#undef QVR_CYCLE_BYNAME
#undef QVR_KEY
};

static_assert(sizeof(rowSpecs) / sizeof(rowSpecs[0]) == opt::Count, "rowSpecs: one per vr_menu_rows.inc row");

[[nodiscard]] Item row(opt::Id id)
{
    if (id < 0 || id >= opt::Count)
    {
        return header("?");
    }
    const RowSpec& s    = rowSpecs[id];
    cvar_t* const  cvar = s.cvar ? s.cvar : settingByName(s.name);
    switch (s.kind)
    {
        case RowSpec::Toggle:
            return cycle(s.label, cvar, {{0.f, "Off"}, {1.f, "On"}}).help(s.help);
        case RowSpec::Slider:
            return s.extent.apply(slider(s.label, cvar, s.lo, s.hi, s.step, s.format)).help(s.help);
        case RowSpec::Cycle:
            return cycle(s.label, cvar, za::Vector<Choice>{s.choices, s.choices + s.choiceCount}).help(s.help);
        case RowSpec::Key:
            return keyRow(s.label, *cvar).help(s.help);
    }
    return header("?");
}

// splitopts (SPLITSCREEN.md section 41): the player's own pages -- Player Appearance and its Ranger Head page, Colours
// (the player effects hue and every effect it tints), the flat Visor -- each a splitscreen player's own: their settings
// flagged CVAR_SEATPREF (vr_seatlook.cpp swaps them per seat). Not the voice (its sounds are made once, the window's:
// vr_voice.cpp) nor the menu's own aids (the mirror's place).
[[nodiscard]] bool seatPrefSetting(const cvar_t& var)
{
    const char* n = var.name;
    return ZA_STRNCMP(n, "vr_voice", 8) != 0 && (ZA_STRNCMP(n, "vr_menu_", 8) != 0 || ZA_STRSTR(n, "_hue") != nullptr);
}
} // namespace menu_detail

void qvr::menu::markSeatPrefPages()
{
    using namespace menu_detail;
    za::Vector<Item> (*const pages[])() =
        {pageVrsAppearance, pageAppearanceDetails, pageVrsRangerHead, pageColours, pageVisorSettings};
    for (za::Vector<Item> (*page)() : pages)
    {
        for (const Item& item : page())
        {
            if (!item.cvar)
            {
                continue;
            }
            // (a colour's row: every setting of the colour, colorrow; else the row's own)
            cvar_t* vars[rowCvarsMax];
            int     n = item.kind == Item::Slider ? colourSettings(item.cvar, vars, rowCvarsMax) : 0;
            if (n == 0)
            {
                vars[0] = item.cvar;
                n       = 1;
            }
            for (int k = 0; k < n; k++)
            {
                if (seatPrefSetting(*vars[k]))
                {
                    vars[k]->flags = static_cast<cvarflags_t>(vars[k]->flags | CVAR_SEATPREF);
                }
            }
        }
    }
}

#include "vr_menu_paths.inc"
#include "vr_menu_colourpop.inc" // (the colour pop-up: a colour row's picker, larger, OK / Cancel)
int qvr::menu::bodyCalibrationPage()
{
    return pageIndex(pageBodyCalibration);
}

int qvr::menu::appearancePage()
{
    return pageIndex(pageVrsAppearance);
}

int qvr::menu::coloursPage()
{
    return pageIndex(pageColours);
}

int qvr::menu::retroOverridePage()
{
    return pageIndex(pageRetroOverride);
}

int qvr::menu::hudPage()
{
    return pageIndex(pageVrsHudHapticsSound);
}

int qvr::menu::settingsPage()
{
    return PageMain;
}

int qvr::menu::doomPage()
{
    return pageIndex(pageDoom);
}

bool qvr::menu::rowPlace(const cvar_t* var, const char* label, int& row, float& cy)
{
    const auto& list  = items(ui().page);
    const int   first = ui().scrolls[ui().page];
    const int   last  = za::min(first + visibleRows(list), static_cast<int>(list.size()));
    for (int i = first; i < last; i++)
    {
        const Item& it = list[i];
        if (it.partOf == 0 && !it.hidden && // (a hidden row, the other mode's: no height, never under the mouse)
            ((var && it.cvar == var) || (label && it.label && !ZA_STRCMP(it.label, label))))
        {
            row = i;
            cy  = static_cast<float>(layout().listTop + rowTop(list, first, i)) +
                  static_cast<float>(rowHeight(list, i)) * 0.5f;
            return true;
        }
    }
    return false;
}

int qvr::menu::cursorRow()
{
    return ui().cursors[ui().page];
}

const cvar_t* qvr::menu::colourPopOpener()
{
    const ColourPop* pop = colourPopShown();
    return pop ? pop->opener : nullptr;
}

float qvr::menu::sliderX(float frac)
{
    return static_cast<float>(midPos) + 4.f + 72.f * frac;
}

// The fold animation's step: the pages' sections (stepFolds) and the main menu's (mainmenu3, his item 4: menu_main.c)
// alike, vr_menu_fold_time from folded to open (0: at once).
extern "C" float VR_MenuFoldStep(float open, float target, float dt)
{
    const float time = CLAMP(0.f, vr_menu_fold_time.value, 0.5f);
    const float step = time <= 0.f ? 1.f : CLAMP(0.f, dt / time, 1.f);
    return open < target ? za::fmin(open + step, target) : za::fmax(open - step, target);
}

// A folding row's opacity: gone before its row is half folded (no overlap to see).
extern "C" float VR_MenuFoldFade(float open)
{
    return CLAMP(0.f, (open - 0.35f) / 0.65f, 1.f);
}

// `togglemenu` in a menu: VR Calibration waiting on Body Calibration's page (paused, or the body's result not trusted)
// closes it at once, as the menu button does; elsewhere Quake's way (to the main menu first).
extern "C" qboolean M_ListPosition(int* cursor, int* scroll, qboolean set); // menu.c

extern "C" int VR_MenuToggleCloses()
{
    return m_state == m_vr && key_dest == key_menu && ui().page == pageIndex(pageBodyCalibration) &&
           qvr::setup::waitsOnMenu();
}

namespace
{
// Ironwail's screens (Key Setup, Controller and its calibration, Display, Graphics, Interface, Game) and the bind
// setup: opened from the VR pages, another menu or one another, their Back is M_Menu_Options_f (VR_Menu_Open).
[[nodiscard]] bool isScreen(int state)
{
    return state == m_keys || state == m_gamepad || state == m_calibration || state == m_video ||
           state == m_bindsetup || state == m_graphics || state == m_interface || state == m_game;
}
} // namespace

// One of those screens opening (menu.c, vr_bindsetup.cpp; m_state still what it opens from): it on the Back stack above
// what it was opened from (the page shown and its stack, another menu, another screen; nothing from the game), so its
// Back walks down the stack (VR_Menu_Open) and never loops (backloop: Key Setup from the main menu's Setup Bindings
// went back to Options, whose Back went to Key Setup again). By Back into it (leaveTo, or a screen's Back to its
// screen): the stack as it is.
extern "C" void VR_ScreenOpened(int state)
{
    const int place = outsidePlace(state);
    if (ui().navReturning || navTop() == place)
    {
        return;
    }
    if (m_state == m_vr && key_dest == key_menu)
    {
        navSyncTop();
    }
    else
    {
        navEnterFrom(outsideMenu());
    }
    navPush(place); // (on the stack already, under another screen: back down to it, what was above it dropped)
}

// The main menu's Options (and menu_vr); Back returns to the menu it was opened from (NavStack).
extern "C" void VR_Menu_Open()
{
    // Back from one of the screens (still shown: their Back calls this): what it was opened from (VR_ScreenOpened), the
    // stack under it as it was (Back from there goes on down). Opened from nowhere to go back to (the game, the console):
    // Options, a new stack (its Back: the main menu). Anything else: Options, Back returning to it (openFromAnywhere).
    if (key_dest == key_menu && isScreen(m_state))
    {
        const int place = outsidePlace(m_state);
        if (ui().nav.count >= 2 && navTop() == place)
        {
            ui().nav.count--;
            const int dest = navTop();
            if (dest >= 0)
            {
                enterVrMenu();
                showPage(dest);
                qvr::menuui::uiSound(qvr::menuui::UiSound::Select);
            }
            else
            {
                leaveTo(-1 - dest);
            }
            return;
        }
        navReset();
        enterVrMenu();
        navPush(PageMain);
        showPage(PageMain);
        qvr::menuui::uiSound(qvr::menuui::UiSound::Select);
        return;
    }
    openFromAnywhere(PageMain);
}

// The main menu's Player Appearance, Options and Advanced Settings rows (menu.c).
extern "C" void VR_OpenCoopSettings()
{
    openFromAnywhere(pageIndex(pageCoopSettings));
}

extern "C" void VR_OpenPlayerAppearance()
{
    openFromAnywhere(qvr::menu::appearancePage());
}

extern "C" void VR_Menu_OpenFromMain(int advanced)
{
    if (advanced)
    {
        qvr::menu::jumpToAdvanced();
    }
    else
    {
        VR_Menu_Open();
    }
}

// The main menu's Select Campaign row (menu.c), the credits and vr_campaign_menu: the official campaigns' page.
extern "C" void VR_OpenCampaignSelector()
{
    openFromAnywhere(pageIndex(pageCampaigns)); // (Back: the main menu, or up the tree from the hub's board)
}

// Ironwail's Levels opened by a jump (the main menu's Play Custom Map, the corner's Levels): Back from them returns
// here (VR_NavBack).
extern "C" void VR_NavJump(int state)
{
    if (m_state == m_vr && key_dest == key_menu)
    {
        navSyncTop();
    }
    else
    {
        navEnterFrom(outsideMenu());
    }
    navPush(outsidePlace(state));
    ui().navJumpPending = state;
}

// An outside menu opened (Ironwail's Levels; `previous` the menu shown before): by a jump or by Back into it, its place
// on the stack kept; from its own way in (Single Player, a mod's), the stack started again (its Back its own).
extern "C" void VR_NavEntered(int state, int previous)
{
    const bool kept     = ui().navJumpPending == state || ui().navReturning || previous == m_skill || previous == state;
    ui().navJumpPending = -1;
    if (!kept || navTop() != outsidePlace(state))
    {
        navReset();
    }
}

// Back from an outside menu entered by a jump: where it came from (nonzero), else 0 (its own Back).
extern "C" int VR_NavBack(int state)
{
    if (ui().nav.count < 2 || navTop() != outsidePlace(state))
    {
        navReset();
        return 0;
    }
    ui().nav.count--;
    const int dest = navTop();
    if (dest >= 0)
    {
        enterVrMenu();
        showPage(dest);
        qvr::menuui::uiSound(qvr::menuui::UiSound::Select);
    }
    else
    {
        leaveTo(-1 - dest);
    }
    return 1;
}

extern "C" void VR_OpenMapLibrary()
{
    qvr::menu::openMaps();
}

// The main menu's VR Tutorial and VR Hub rows, confirmed (menu.c): as the Play page's Tutorial and VR Hub.
extern "C" void VR_StartTutorial()
{
    Con_Printf("VR Tutorial: starting\n");
    playTutorial();
}

extern "C" void VR_StartHub()
{
    Con_Printf("VR Hub: going there\n");
    playHub();
}

// menu_vr [page [row]]: Options, or one of its pages (1: Advanced Settings), opened through the pages
// above it in the tree; menu_vr list: the pages' numbers and places; menu_vr dump: every page's rows.
void qvr::menu::handCalMatch_f()
{
    matchControllerPreview();
}

namespace
{
// menu_vr anchortest (Misc/quakevr/menu_anchor_test.sh; archive/REVIEW_NEXT_2026-11-18.md, finding 12): two panels on
// one page, rows added above the second panel's selection by a rebuild the first asked for (Menu Detail raised from
// Standard to Developer): the second keeps its row (by its label), on the same line of its view, and the first its own;
// Standard again, both back. The second panel is marked open without a headset (no New Panel: none to place it), and
// put back after, with Menu Detail. Ends "menu_anchor_test: N passed, M failed".
void anchorTest()
{
    testkit::Tally tally;
    char           line[256];
    const auto     check    = tally.reporter("menu_anchor_test");
    const float    levelWas = vr_menu_level.value;
    const auto     at       = [](int level, int page) -> const za::Vector<Item>&
    {
        Cvar_SetValueQuick(&vr_menu_level, static_cast<float>(level));
        return items(page);
    };
    // A page and two settings on it shown at both levels, rows added above the second at Developer.
    int page = -1, first = -1, firstHi = -1, second = -1, secondHi = -1;
    for (int p = PageMain; p < pageCount && page < 0; p++)
    {
        if (p == pageIndex(pageSearch) || p == pageIndex(pageConsole) || p == pageIndex(pageMaps) ||
            p == pageIndex(pageChanged))
        {
            continue;
        }
        const za::Vector<Item> lo   = at(LevelStandard, p);
        const za::Vector<Item> hi   = at(LevelDeveloper, p);
        const auto             inHi = [&](int i)
        {
            for (int j = 0; j < static_cast<int>(hi.size()); j++)
            {
                if (selectable(hi[j]) && !ZA_STRCMP(rowLabel(hi[j]), rowLabel(lo[i])) &&
                    !ZA_STRCMP(rowSection(hi, j), rowSection(lo, i)))
                {
                    return j;
                }
            }
            return -1;
        };
        int a = -1, aHi = -1;
        for (int i = 0; i < static_cast<int>(lo.size()) && page < 0; i++)
        {
            const int j = selectable(lo[i]) && rowLabel(lo[i])[0] ? inHi(i) : -1;
            if (j < 0)
            {
                continue;
            }
            if (a < 0)
            {
                a = i, aHi = j;
            }
            else if (i >= 4 && j > i)
            {
                page = p, first = a, firstHi = aHi, second = i, secondHi = j;
            }
        }
    }
    q_snprintf(line,
               sizeof(line),
               "a page with rows added above a setting at Developer (%s: row %d -> %d)",
               page >= 0 ? pages[page].title : "none",
               second,
               secondHi);
    check(page >= 0 && currentMenu == 0, line);
    if (page < 0 || currentMenu != 0)
    {
        Cvar_SetValueQuick(&vr_menu_level, levelWas);
        tally.verdict("menu_anchor_test");
        return;
    }
    const MenuInstance      panelWas  = menuInstances[1];
    const int               cursorWas = ui().cursors[page], scrollWas = ui().scrolls[page];
    const za::Vector<Item>& standard = at(LevelStandard, page);
    const za::String        firstLabel{rowLabel(standard[first])}, secondLabel{rowLabel(standard[second])};
    MenuInstance&           other = menuInstances[1];
    other.open                    = true;
    other.cursors[page]           = second;
    other.scrolls[page]           = second - 3; // (its fourth line)
    ui().cursors[page]            = first;
    ui().scrolls[page]            = 0;

    for (const int level : {static_cast<int>(LevelDeveloper), static_cast<int>(LevelStandard)})
    {
        const za::Vector<Item>& list = at(level, page); // (rebuilt for the first panel, ui())
        const int               c = other.cursors[page], c0 = ui().cursors[page];
        const int               want = level == LevelDeveloper ? secondHi : second;
        q_snprintf(line,
                   sizeof(line),
                   "%s: the other panel on \"%s\" (row %d, want %d), its fourth line (%d)",
                   levelName(level),
                   c >= 0 && c < static_cast<int>(list.size()) ? rowLabel(list[c]) : "?",
                   c,
                   want,
                   c - other.scrolls[page]);
        check(c == want && !ZA_STRCMP(rowLabel(list[c]), secondLabel.cStr()) && c - other.scrolls[page] == 3, line);
        q_snprintf(line,
                   sizeof(line),
                   "%s: the panel that rebuilt it on \"%s\" (want \"%s\")",
                   levelName(level),
                   c0 >= 0 && c0 < static_cast<int>(list.size()) ? rowLabel(list[c0]) : "?",
                   firstLabel.cStr());
        check(c0 == (level == LevelDeveloper ? firstHi : first) && !ZA_STRCMP(rowLabel(list[c0]), firstLabel.cStr()), line);
    }

    menuInstances[1]   = panelWas;
    ui().cursors[page] = cursorWas;
    ui().scrolls[page] = scrollWas;
    Cvar_SetValueQuick(&vr_menu_level, levelWas);
    tally.verdict("menu_anchor_test");
}

#include "vr_menu_search_test.inc" // menu_vr searchdump, searchcost

// menu_vr buildcost [n] (archive/REVIEW_NEXT_2026-11-18.md, finding 19: Item's modifiers): every page built anew, Changed
// Settings and Search's index (each building every page anew at Developer), n times each: the time and heap
// allocations a time on this thread. MBUILD lines.
void buildCost(int n)
{
    const auto measure = [n](const char* what, auto&& build)
    {
        const alloccount::Stats before = alloccount::statsThisThread();
        const za::I64           t0     = za::Clock::nowNanoseconds();
        for (int i = 0; i < n; i++)
        {
            build();
        }
        const za::I64           t1          = za::Clock::nowNanoseconds();
        const alloccount::Stats after       = alloccount::statsThisThread();
        za::U64                 allocations = 0;
        for (const alloccount::Kind k :
             {alloccount::Kind::New, alloccount::Kind::Malloc, alloccount::Kind::Calloc, alloccount::Kind::Realloc})
        {
            allocations += after.calls[static_cast<int>(k)] - before.calls[static_cast<int>(k)];
        }
        Con_Printf("MBUILD|%s|%.3f ms|%.0f allocations|%.0f KiB asked\n",
                   what,
                   za::nanosecondsToMilliseconds(t1 - t0) / n,
                   static_cast<double>(allocations) / n,
                   static_cast<double>(after.requestedBytes - before.requestedBytes) / 1024.0 / n);
    };
    const auto stale = []
    {
        for (int p = 0; p < pageCount; p++)
        {
            menuPages.done[p] = false;
        }
    };
    measure("every page",
            [&stale]
    {
        stale();
        for (int p = 0; p < pageCount; p++)
        {
            (void)items(p);
        }
    });
    measure("Changed Settings",
            [&stale]
    {
        stale();
        (void)pageChanged();
    });
    measure("Search's index",
            [&stale]
    {
        stale();
        buildSearchIndex();
    });
}

// menu_vr doomtest (Misc/quakevr/menu_doom_test.sh; archive/REVIEW_NEXT_2026-11-18.md, finding 19): the Doom page's WAD
// rows follow Search Again: a WAD dropped into quakevr/doom/wads (a 28-byte IWAD of the test's) and vr_doom_wads, a row
// more; the file removed and searched again, as before. Ends "menu_doom_test: N passed, M failed".
void doomTest()
{
    testkit::Tally tally;
    char           line[256];
    const auto     check   = tally.reporter("menu_doom_test");
    const int      page    = pageIndex(pageDoom);
    const auto     wadRows = [&]
    {
        const auto& list = items(page);
        return static_cast<int>(
            za::countIf(list.begin(), list.end(), [](const Item& item) { return item.infoArg == doom::wadRow; }));
    };
    const int        before = wadRows();
    const za::String path   = doom::dropInFolder() + "/qvr_menu_doom_test.wad";
    // An IWAD of one empty lump (the header, then its directory: offset 0, size 0, "E1M1").
    const unsigned char wad[28] = {'I', 'W', 'A', 'D', 1, 0, 0, 0, 12,  0,   0,   0,
                                   0,   0,   0,   0,   0, 0, 0, 0, 'E', '1', 'M', '1'};
    check(files::writeBytes(path.cStr(), wad, sizeof(wad)), "a test WAD written into the drop-in folder");
    Cmd_ExecuteString("vr_doom_wads", src_command); // (Search Again's command)
    const int added = wadRows();
    q_snprintf(line,
               sizeof(line),
               "after Search Again: %d WAD rows, %d before (one more, unless at the page's most)",
               added,
               before);
    check(added == before + 1 || (added == before && doom::wadCount() == before - 1), line);
    files::remove(path.cStr());
    Cmd_ExecuteString("vr_doom_wads", src_command);
    q_snprintf(line, sizeof(line), "the WAD removed, after Search Again: %d WAD rows", wadRows());
    check(wadRows() == before, line);
    tally.verdict("menu_doom_test");
}

// menu_vr pouchtest (Misc/quakevr/pouch_slider_test.sh; archive/ROUND25.md "comfort"): Holster Calibration's Ammo Pouch
// rows (vr_menu_holster_pouch_*) move the standing pouch's settings and its reach point (body::ammoPouchPosition, in
// the body's frame: forward, right, up), a setting moved elsewhere (Holster Setup's drag) shows on its row, Reset
// Holsters puts the pouch back. Run with a map loading: it waits a frame at a time until the game is on and the hands
// tracked (pouchTestFrames, at most pouchTestGiveUp). Ends "menu_pouch_test: N passed, M failed".
constexpr int pouchTestGiveUp = 1200;
int           pouchTestFrames = 0;

void pouchTest()
{
    const hands::State& s = hands::current();
    if ((!s.valid || cls.signon != SIGNONS) && pouchTestFrames < pouchTestGiveUp)
    {
        pouchTestFrames++;
        Cbuf_InsertText("wait;menu_vr pouchtest\n");
        return;
    }
    testkit::Tally tally;
    char           line[256];
    const auto     check = tally.reporter("menu_pouch_test");
    q_snprintf(line, sizeof(line), "the game on and the hands tracked (after %d frames)", pouchTestFrames);
    pouchTestFrames = 0;
    check(s.valid && cls.signon == SIGNONS, line);
    if (!s.valid)
    {
        tally.verdict("menu_pouch_test");
        return;
    }
    cvar_t* const     pouch[3] = {&vr_ammo_pouch_x, &vr_ammo_pouch_y, &vr_ammo_pouch_z};
    cvar_t* const     rows[3]  = {&vr_menu_holster_pouch_x, &vr_menu_holster_pouch_y, &vr_menu_holster_pouch_z};
    const char* const names[3] = {"Forward", "Right", "Up"};
    float             kept[3];
    for (int i = 0; i < 3; i++)
    {
        kept[i] = pouch[i]->value;
        Cvar_SetQuick(pouch[i], pouch[i]->default_string);
    }
    glm::vec3 axes[3];
    hands::angleVectors({0.f, s.bodyYaw, 0.f}, axes[0], axes[1], axes[2]);
    constexpr float moved = 3.f;
    for (int i = 0; i < 3; i++)
    {
        const glm::vec3 before = body::ammoPouchPosition(s);
        Cvar_SetValueQuick(rows[i], moved);
        const float     set    = pouch[i]->value - defaultOf(*pouch[i]);
        const glm::vec3 d      = body::ammoPouchPosition(s) - before;
        const float     along  = glm::dot(d, axes[i]);
        const float     across = glm::length(d - along * axes[i]);
        // (The body's fit scales the units by its proportions -- up about 1.5 times at the default height -- and
        // forward goes round the hips: that way, not much off it.)
        q_snprintf(line,
                   sizeof(line),
                   "Ammo Pouch %s %+.1f: its setting %+.2f from the default, the reach point %+.2f along, %.2f across",
                   names[i],
                   static_cast<double>(moved),
                   static_cast<double>(set),
                   static_cast<double>(along),
                   static_cast<double>(across));
        check(za::fabs(set - moved) < 1e-3f && along > 0.5f * moved && along < 2.f * moved && across < 0.25f * along, line);
    }
    // Holster Setup's drag sets vr_ammo_pouch_* itself: the rows show it the next time the page is built.
    Cvar_SetValueQuick(&vr_ammo_pouch_y, defaultOf(vr_ammo_pouch_y) - 2.f);
    (void)items(pageIndex(pageHolsterOffsets));
    q_snprintf(line,
               sizeof(line),
               "the pouch moved 2 left elsewhere: Ammo Pouch Right shows %+.2f",
               static_cast<double>(vr_menu_holster_pouch_y.value));
    check(za::fabs(vr_menu_holster_pouch_y.value + 2.f) < 1e-3f, line);
    resetHolsters();
    q_snprintf(line,
               sizeof(line),
               "Reset Holsters: the pouch at %.2f %.2f %.2f (its defaults)",
               static_cast<double>(vr_ammo_pouch_x.value),
               static_cast<double>(vr_ammo_pouch_y.value),
               static_cast<double>(vr_ammo_pouch_z.value));
    check(vr_ammo_pouch_x.value == defaultOf(vr_ammo_pouch_x) && vr_ammo_pouch_y.value == defaultOf(vr_ammo_pouch_y) &&
              vr_ammo_pouch_z.value == defaultOf(vr_ammo_pouch_z),
          line);
    for (int i = 0; i < 3; i++)
    {
        Cvar_SetValueQuick(pouch[i], kept[i]);
    }
    tally.verdict("menu_pouch_test");
}

// menu_vr backlooptest (Misc/quakevr/menu_backloop_test.sh; ROUND26 "backloop"): every way into Key Setup, Controller
// (and its calibration) and Controller Bindings (the main menu's bindings panel's Setup Bindings, a pad's bind setup
// from the main menu, Options' rows, the Locomotion page's Flat Keys, Options' Controller Bindings, menu_keys from the
// game, a corner jump out of Key Setup), then Back pressed (Escape and the pad's B in turn) until the main menu or the
// menu closed: within 8 presses, no screen or page twice, the first Back where it was opened from. The scenarios run
// one after another (a stale return left by one would show in the next). Ends "menu_backloop_test: N passed, M failed".
extern "C" void M_Menu_Keys_f(void);
extern "C" void M_Menu_Calibration_f(void);

void backLoopTest()
{
    testkit::Tally tally;
    const auto     check = tally.reporter("menu_backloop_test");
    // A place: closed (-1), a VR page (1000 + its number), another menu (its m_state).
    const auto place = []()
    {
        return key_dest != key_menu ? -1 : m_state == m_vr ? 1000 + ui().page : static_cast<int>(m_state);
    };
    const auto rowOn = [](int page, auto&& match) -> int
    {
        const za::Vector<Item>& list = items(page);
        for (int i = 0; i < static_cast<int>(list.size()); i++)
        {
            if (list[i].partOf == 0 && match(list[i]))
            {
                return i;
            }
        }
        return -1;
    };
    // Opens `page` from the main menu (Options, then down the tree) and presses its row `row` (-1: skipped).
    const auto pressRow = [](int page, int row)
    {
        M_Menu_Main_f();
        VR_Menu_Open();
        openInTree(page);
        if (row >= 0 && ui().page == page)
        {
            const Item item = items(page)[row]; // (a copy: the page may be rebuilt as the menu leaves)
            change(item, 1);
        }
    };
    // Back from what is shown now; `screen` the state the entry should show, `first` where the first Back goes.
    const auto run = [&](const char* name, int screen, int first)
    {
        char      what[256];
        const int start = place();
        q_snprintf(what, sizeof(what), "%s: shows %d (wanted %d)", name, start, screen);
        check(start == screen, what);
        int seen[16];
        int count     = 0;
        seen[count++] = start;
        char chain[256];
        q_snprintf(chain, sizeof(chain), "%d", start);
        bool repeat = false, ended = false;
        for (int press = 0; press < 8 && !ended; press++)
        {
            M_Keydown(press % 2 ? K_BBUTTON : K_ESCAPE, false);
            const int now = place();
            q_snprintf(chain + ZA_STRLEN(chain), sizeof(chain) - ZA_STRLEN(chain), " > %d", now);
            if (press == 0)
            {
                q_snprintf(what, sizeof(what), "%s: the first Back to %d (wanted %d)", name, now, first);
                check(now == first, what);
            }
            for (int i = 0; i < count; i++)
            {
                repeat = repeat || seen[i] == now;
            }
            seen[count++] = now;
            ended         = now == m_main || now == -1;
        }
        Con_Printf("menu_backloop_test: %s: %s\n", name, chain);
        q_snprintf(what, sizeof(what), "%s: the main menu or closed, nothing twice (%s)", name, chain);
        check(ended && !repeat, what);
    };

    const int controls   = pageIndex(pageControlsDesktop);
    const int loco       = pageIndex(pageLocomotionSettings);
    const int vrControls = pageIndex(pageVrsLocoControls);
    const int keySetupId = M_Options_IdOf("OPT_CUSTOMIZE"), gamepadId = M_Options_IdOf("OPT_GAMEPAD");

    // His report (2026-11-30): the main menu's Setup Bindings (no pad: Key Setup), Back.
    M_Menu_Main_f();
    qvr::bindpanel::setupBindings();
    run("main menu Setup Bindings (keyboard)", m_keys, m_main);
    M_Menu_Main_f();
    check(qvr::bindsetup::open(qvr::bindsetup::Model::XboxOne),
          "the bind setup opens for a pad"); // (Setup Bindings, a pad in use)
    run("main menu Setup Bindings (a pad)", m_bindsetup, m_main);

    const int keyRow = rowOn(controls, [&](const Item& it) { return it.kind == Item::Classic && it.arg == keySetupId; });
    const int padRow = rowOn(controls, [&](const Item& it) { return it.kind == Item::Classic && it.arg == gamepadId; });
    check(keyRow >= 0 && padRow >= 0, "Keyboard, Mouse and Controller has Key Setup and Controller");
    pressRow(controls, keyRow);
    run("Options > Keyboard, Mouse and Controller > Key Setup", m_keys, 1000 + controls);
    pressRow(controls, padRow);
    run("Options > Keyboard, Mouse and Controller > Controller", m_gamepad, 1000 + controls);
    pressRow(controls, padRow);
    M_Menu_Calibration_f();
    run("Controller > Calibration", m_calibration, m_gamepad);

    const int flatRow = rowOn(loco, [](const Item& it) {
        return it.kind == Item::Action && it.label && !ZA_STRNCMP(it.label, "Flat Keys", 9);
    });
    check(flatRow >= 0, "Locomotion has Flat Keys");
    pressRow(loco, flatRow);
    run("Locomotion > Flat Keys", m_keys, 1000 + loco);

    const int bindRow = rowOn(vrControls, [](const Item& it) {
        return it.kind == Item::Action && it.label && !ZA_STRCMP(it.label, "Controller Bindings");
    });
    check(bindRow >= 0, "Options' Controls has Controller Bindings");
    pressRow(vrControls, bindRow); // (flat with no pad: Key Setup; a headset: the controllers' screen)
    run("Controls > Controller Bindings", m_state == m_bindsetup ? m_bindsetup : m_keys, 1000 + vrControls);

    // From the game (menu_keys at the console): Options, then the main menu.
    key_dest = key_game;
    m_state  = m_none;
    M_Menu_Keys_f();
    run("menu_keys from the game", m_keys, 1000 + PageMain);

    // A corner jump out of Key Setup (opened from the main menu) to a VR page: Back to Key Setup, then the main menu.
    M_Menu_Main_f();
    qvr::bindpanel::setupBindings();
    openFromAnywhere(vrControls);
    run("Key Setup, a corner jump to Controls", 1000 + vrControls, m_keys);

    // His report again, after all that (nothing stale left behind).
    M_Menu_Main_f();
    qvr::bindpanel::setupBindings();
    run("main menu Setup Bindings again", m_keys, m_main);

    key_dest = key_game;
    m_state  = m_none;
    tally.verdict("menu_backloop_test");
}

// menu_vr changedtest (Misc/quakevr/menu_changed_test.sh; archive/REVIEW_NEXT_2026-11-18.md, finding 13): the menu's "changed"
// is the config's (sameSettingValue). A setting 1e-7 off its default (a line the config doesn't write) has no * and is
// not on Changed Settings; its default's number in other text ("0.50" for "0.5") is not changed either, and Reset All
// leaves it so (not counted) while it puts a changed one back. Two plain VR settings (no callback) found on the VR
// Settings' pages; every setting Reset All touches is a test run's. Ends "menu_changed_test: N passed, M failed".
void changedTest()
{
    testkit::Tally tally;
    char           line[256];
    const auto     check   = tally.reporter("menu_changed_test");
    cvar_t*        vars[2] = {};
    for (int p = 0; p < pageCount && !vars[1]; p++)
    {
        if (!vrSettingsPage(p))
        {
            continue;
        }
        for (const Item& item : items(p))
        {
            cvar_t*      var = item.kind == Item::Action ? nullptr : item.cvar;
            char*        end = nullptr;
            const double d   = var && var->default_string ? strtod(var->default_string, &end) : 0.0;
            if (!var || vars[1] || var == vars[0] || var->callback || wrapperCvar(*var) || keptOnResetAll(*var) ||
                serverrules::locked(var) || !end || end == var->default_string || *end || za::abs(d) > 100.0 ||
                ZA_STRCMP(var->string, var->default_string) != 0 || q_strncasecmp(var->name, "vr_", 3))
            {
                continue;
            }
            vars[vars[0] ? 1 : 0] = var;
        }
    }
    check(vars[0] && vars[1], "two plain VR settings at their defaults");
    if (!vars[0] || !vars[1])
    {
        tally.verdict("menu_changed_test");
        return;
    }
    cvar_t&    a      = *vars[0];
    cvar_t&    b      = *vars[1];
    const auto listed = [](const cvar_t* var)
    {
        const za::Vector<Item> list = pageChanged();
        return za::anyOf(list.begin(), list.end(), [var](const Item& item) { return item.cvar == var; });
    };

    Cvar_SetQuick(&a, va("%.9g", Q_atof(a.default_string) + 1e-7));
    q_snprintf(line,
               sizeof(line),
               "%s \"%s\" (default \"%s\"): not saved, no *, not on Changed Settings",
               a.name,
               a.string,
               a.default_string);
    check(!VR_ConfigSaves(&a) && !changedSetting(a) && !listed(&a), line);

    const za::String other = za::String{a.default_string} + (ZA_STRCHR(a.default_string, '.') ? "0" : ".0");
    Cvar_SetQuick(&a, other.cStr());
    Cvar_SetQuick(&b, va("%g", Q_atof(b.default_string) + 1.5));
    q_snprintf(line, sizeof(line), "%s \"%s\": not changed; %s \"%s\": changed and listed", a.name, a.string, b.name, b.string);
    check(!changedSetting(a) && !listed(&a) && changedSetting(b) && listed(&b), line);
    resetAll();
    resetAll(); // (pressed twice)
    q_snprintf(line,
               sizeof(line),
               "Reset All: %s kept \"%s\" (the same number), %s back to \"%s\"",
               a.name,
               a.string,
               b.name,
               b.string);
    check(!ZA_STRCMP(a.string, other.cStr()) && !ZA_STRCMP(b.string, b.default_string), line);

    Cvar_SetQuick(&a, a.default_string);
    tally.verdict("menu_changed_test");
}

#include "vr_menu_opts_test.inc" // menu_vr optstest (menuopts)

// menu_vr pageresettest (Misc/quakevr/menu_pagereset_test.sh; archive/ROUND25.md, "Reset This Page and changes on the weapon and
// prop pages"): the weapon pages pinned to the shotgun's slot (no game needed), its hotspot 1 X changed (and, to stay:
// its hotspot 2 X, its Shot Pitch on another page, the nailgun's hotspot 1 X): the * by the row, the row on Changed
// Settings under the shotgun's name (and prop 1's Mass under its), Reset This Page on Two-Handed (pressed twice) puts
// it back to the shotgun's weapons.txt default and leaves the others. Every value put back after. Ends
// "pagereset_test: N passed, M failed".
void pageResetTest()
{
    using weapons::Key;
    testkit::Tally tally;
    const auto     check = tally.reporter("pagereset_test");
    const int      shot = weapons::slotForName("progs/v_shot.mdl"), nail = weapons::slotForName("progs/v_nail.mdl");
    check(shot >= 0 && nail >= 0 && shot != nail, "the shotgun's and the nailgun's slots");
    if (shot < 0 || nail < 0 || shot == nail)
    {
        tally.verdict("pagereset_test");
        return;
    }
    cvar_t* const x1       = weapons::cvar(shot, weapons::hotspotKey(0, 1));
    cvar_t* const x2       = weapons::cvar(shot, weapons::hotspotKey(1, 1));
    cvar_t* const pitch    = weapons::cvar(shot, Key::ShotPitch);
    cvar_t* const nailX1   = weapons::cvar(nail, weapons::hotspotKey(0, 1));
    cvar_t* const propMass = props::cvar(0, props::Key::Mass);
    cvar_t* const all[]    = {x1, x2, pitch, nailX1, propMass};
    for (cvar_t* var : all)
    {
        Cvar_SetQuick(var, var->default_string);
    }
    const float hotspotWas = vr_weapon_hotspot.value, levelWas = vr_menu_level.value;
    Cvar_SetValueQuick(&vr_menu_level, LevelDeveloper);
    Cvar_SetValueQuick(&vr_weapon_hotspot, 1.f);
    pinSlotPages(shot);
    VR_Menu_Open();
    const int page = pageIndex(pageWofsTwoHanded);
    openInTree(page);
    check(ui().page == page, "Weapon Offsets - Two-Handed shown");
    check(!changedSetting(*x1), "the shotgun's hotspot 1 X unmarked at its default");
    const auto has = [](const za::Vector<Item>& list, const cvar_t* var)
    { return za::anyOf(list.begin(), list.end(), [&](const Item& item) { return item.cvar == var; }); };
    const auto resetRow = [](const za::Vector<Item>& list)
    {
        return za::anyOf(list.begin(), list.end(), [](const Item& item) {
            return item.kind == Item::Action && item.action == resetThisPage;
        });
    };
    check(has(items(page), x1) && resetRow(items(page)), "the page has hotspot 1 X and Reset This Page");
    check(resetRow(items(pageIndex(pageWeaponWeights))) && resetRow(items(pageIndex(pageWofsHand))),
          "Weapon Weights and Hand and Grip have Reset This Page");

    Cvar_SetValueQuick(x1, Q_atof(x1->default_string) + 1.5f);
    Cvar_SetValueQuick(x2, Q_atof(x2->default_string) + 2.5f);
    Cvar_SetValueQuick(pitch, Q_atof(pitch->default_string) + 1.f);
    Cvar_SetValueQuick(nailX1, Q_atof(nailX1->default_string) - 3.f);
    Cvar_SetValueQuick(propMass, Q_atof(propMass->default_string) + 2.f);
    check(changedSetting(*x1) && has(items(page), x1), "hotspot 1 X changed: its row marked (*)");

    // Changed Settings: the shotgun's rows under its name, the nailgun's under its.
    const za::Vector<Item> changed    = pageChanged();
    const za::String       shotHeader = za::String("Weapon: ") + weapons::cvar(shot, Key::ID)->string;
    int x1Row = -1, x1Header = -1, x2Row = -1, pitchRow = -1, nailRow = -1, propRow = -1, propHeader = -1;
    for (int i = 0; i < static_cast<int>(changed.size()); i++)
    {
        const Item& item = changed[i];
        if (item.kind == Item::Header && item.label && !ZA_STRNCMP(item.label, shotHeader.cStr(), shotHeader.size()))
        {
            x1Header = i;
        }
        if (item.kind == Item::Header && item.label && !ZA_STRNCMP(item.label, "Prop: ", 6) && propHeader < 0)
        {
            propHeader = i;
        }
        propRow  = item.cvar == propMass ? i : propRow;
        x1Row    = item.cvar == x1 ? i : x1Row;
        x2Row    = item.cvar == x2 ? i : x2Row;
        pitchRow = item.cvar == pitch ? i : pitchRow;
        nailRow  = item.cvar == nailX1 ? i : nailRow;
    }
    char line[256];
    q_snprintf(line,
               sizeof(line),
               "Changed Settings lists hotspot 1 X under the shotgun (\"%s\" under \"%s\")",
               x1Row >= 0 ? changed[x1Row].label : "none",
               x1Header >= 0 ? changed[x1Header].label : "none");
    check(x1Row > x1Header && x1Header >= 0 && ZA_STRSTR(changed[x1Row].label, "Hotspot 1"), line);
    check(x2Row > x1Header && pitchRow > x1Header && nailRow >= 0, "and hotspot 2 X, Shot Pitch, the nailgun's");
    check(x2Row >= 0 && ZA_STRSTR(changed[x2Row].label, "Hotspot 2") != nullptr, "hotspot 2 X labelled Hotspot 2");
    q_snprintf(line,
               sizeof(line),
               "a prop's Mass under its name (\"%s\" under \"%s\")",
               propRow >= 0 ? changed[propRow].label : "none",
               propHeader >= 0 ? changed[propHeader].label : "none");
    check(propRow > propHeader && propHeader >= 0, line);

    // Reset This Page, pressed twice: hotspot 1 X back, the rest kept.
    resetThisPage();
    check(changedSetting(*x1), "one press only arms it");
    resetThisPage();
    check(!changedSetting(*x1) && !ZA_STRCMP(x1->string, x1->default_string), "Reset This Page: hotspot 1 X at its default");
    check(changedSetting(*x2) && changedSetting(*pitch) && changedSetting(*nailX1),
          "hotspot 2 X, Shot Pitch (another page) and the nailgun's hotspot kept");
    check(vr_weapon_hotspot.value == 1.f, "the hotspot picked kept (the menu's state)");

    for (cvar_t* var : all)
    {
        Cvar_SetQuick(var, var->default_string);
    }
    Cvar_SetValueQuick(&vr_weapon_hotspot, hotspotWas);
    Cvar_SetValueQuick(&vr_menu_level, levelWas);
    pinSlotPages(-1);
    tally.verdict("pagereset_test");
}

// menu_vr graphicsrowstest (menupause, his notes 2026-12-03; flat-screen play): Display & Graphics' rows that follow
// other settings at once, the menu left open: DLSS Mode dimmed unless Upscaling is DLSS; NVIDIA Reflex dimmed exactly
// while Frame Generation runs (or Reflex can't run here); V-Sync and Frame Rate Limit set their cvars (vid_vsync,
// host_maxfps), the limit's choices with the monitor's rate. Verdict "graphicsrows_test: N passed, M failed".
// vrfps (his words 2026-12-04): V-Sync and Frame Rate Limit shown on the flat screen and never in VR (Grey as Hide): on
// Display & Graphics, in Search ("v-sync", "frame rate limit") and on Ironwail's Display screen (its last 3 rows). In
// VR only that is checked (the rest is flat-screen play's).
extern "C" int M_Options_DisplayRows(int* all); // menu.c

// The V-Sync and Frame Rate Limit rows shown (on `page` as it is now, by Search, on Ironwail's Display screen) exactly
// when the flat screen runs (vrfps).
void fpsRowsShownCheck(const char* name, testkit::Tally& tally, int page)
{
    const bool  vr      = vrActive();
    const float wasMode = vr_menu_other_mode.value;
    Cvar_SetValueQuick(&vr_menu_other_mode, 0.f); // Grey: the other mode's rows shown dimmed, these never in VR
    showPage(page);
    if (search.index.empty())
    {
        buildSearchIndex();
    }
    for (const char* label : {"V-Sync", "Frame Rate Limit"})
    {
        const Item* row = nullptr;
        for (const Item& item : items(page))
        {
            row = item.label && !ZA_STRCMP(item.label, label) ? &item : row;
        }
        const bool shown = row && !row->hidden;
        tally.check(row && shown == !vr,
                    name,
                    va("%s: %s row %s", vr ? "VR" : "flat screen", label, shown ? "shown" : "hidden"));
        const SearchQuery  q      = searchQuery(label);
        const SearchTables tables = searchTables(q);
        bool               found  = false;
        for (const SearchEntry& e : search.index)
        {
            bool byCvar = false;
            found = found || (!e.isPage && !ZA_STRCMP(e.label.cStr(), label) && searchScore(e, q, tables, byCvar) > 0.f);
        }
        tally.check(found == !vr,
                    name,
                    va("%s: Search %s \"%s\"", vr ? "VR" : "flat screen", found ? "finds" : "misses", label));
    }
    int       all  = 0;
    const int rows = M_Options_DisplayRows(&all);
    tally.check(rows == (vr ? all - 3 : all),
                name,
                va("%s: Ironwail's Display screen shows %d of its %d rows", vr ? "VR" : "flat screen", rows, all));
    Cvar_SetValueQuick(&vr_menu_other_mode, wasMode);
}

void graphicsRowsTest()
{
    constexpr const char* name = "graphicsrows_test";
    testkit::Tally        tally;
    const auto            check   = tally.reporter(name);
    cvar_t* const         upscale = Cvar_FindVar("vr_flat_upscale");
    cvar_t* const         fg      = Cvar_FindVar("vr_flat_dlss_fg");
    cvar_t* const         vsync   = Cvar_FindVar("vid_vsync");
    cvar_t* const         maxfps  = Cvar_FindVar("host_maxfps");
    if (vrActive())
    {
        VR_Menu_Open();
        fpsRowsShownCheck(name, tally, pageIndex(pageVrsDisplayGraphics)); // (vrfps: the VR part)
        tally.verdict(name);
        return;
    }
    if (!upscale || !fg || !vsync || !maxfps)
    {
        check(false, "flat-screen play, its cvars (vr_flat_upscale, vr_flat_dlss_fg, vid_vsync, host_maxfps)");
        tally.verdict(name);
        return;
    }
    const float was[] = {upscale->value, fg->value, vsync->value, maxfps->value};
    VR_Menu_Open();
    const int page = pageIndex(pageVrsDisplayGraphics);
    openInTree(page);
    check(ui().page == page, "Display & Graphics shown");
    // The row labelled `label` as the page is now (built again if what it follows changed).
    const auto rowOf = [&](const char* label) -> const Item*
    {
        for (const Item& item : items(page))
        {
            if (item.label && !ZA_STRCMP(item.label, label))
            {
                return &item;
            }
        }
        return nullptr;
    };
    const auto dimmed = [&rowOf](const char* label) { return rowOf(label) && rowOf(label)->unavailable; };

    // DLSS Mode: dimmed under another upscaler; with DLSS, only if DLSS can't run here.
    Cvar_SetValueQuick(upscale, 0.f);
    check(rowOf("DLSS Mode") && dimmed("DLSS Mode"), "Upscaling not DLSS: DLSS Mode dimmed");
    Cvar_SetValueQuick(upscale, 4.f);
    const bool dlssHere = dlss::unavailableReason() == nullptr;
    check(dimmed("DLSS Mode") == !dlssHere,
          va("Upscaling DLSS: DLSS Mode %s (DLSS %s here)",
             dimmed("DLSS Mode") ? "dimmed" : "live",
             dlssHere ? "runs" : "can't run"));

    // NVIDIA Reflex: follows Frame Generation at once, both ways (the menu open throughout).
    const bool reflexHere = reflex::unavailableReason() == nullptr;
    Cvar_SetValueQuick(fg, 1.f);
    const bool fgOn = dlssfg::wanted();
    check(rowOf("NVIDIA Reflex") && dimmed("NVIDIA Reflex") == (fgOn || !reflexHere),
          va("Frame Generation on (%s here): NVIDIA Reflex %s",
             fgOn ? "runs" : "can't run",
             dimmed("NVIDIA Reflex") ? "dimmed" : "live"));
    Cvar_SetValueQuick(fg, 0.f);
    check(dimmed("NVIDIA Reflex") == !reflexHere,
          va("Frame Generation off: NVIDIA Reflex %s at once (Reflex %s here)",
             dimmed("NVIDIA Reflex") ? "dimmed" : "live",
             reflexHere ? "runs" : "can't run"));

    // Old configs with a multi-refresh interval should display On.
    for (const float oldSync : {2.f, 3.f, 4.f})
    {
        Cvar_SetValueQuick(vsync, oldSync);
        const Item* r = rowOf("V-Sync");
        check(r && r->choices.size() == 3 && r->choices[currentChoice(*r)].value == 1.f,
              va("vid_vsync %g displays On", oldSync));
    }
    Cvar_SetValueQuick(vsync, 0.f);
    const float wantSync[] = {1.f, -1.f, 0.f};
    bool        syncOk     = rowOf("V-Sync") != nullptr;
    for (const float w : wantSync)
    {
        if (const Item* r = rowOf("V-Sync"))
        {
            change(*r, 1);
        }
        syncOk = syncOk && vsync->value == w;
    }
    check(syncOk, "V-Sync cycles Off > On > Adaptive > Off on vid_vsync");

    // Frame Rate Limit: Unlimited, then the next; the monitor's rate among the choices.
    Cvar_SetValueQuick(maxfps, 0.f);
    const Item* lim = rowOf("Frame Rate Limit");
    if (lim)
    {
        change(*lim, 1);
    }
    check(lim && maxfps->value == 30.f,
          va("Frame Rate Limit: right from Unlimited sets host_maxfps 30 (%g)", maxfps->value));
    bool monitor = vid.refreshrate <= 0;
    if (const Item* r = rowOf("Frame Rate Limit"))
    {
        for (const Choice& c : r->choices)
        {
            monitor = monitor || (static_cast<int>(c.value) == vid.refreshrate && ZA_STRSTR(c.label, "Match Monitor"));
        }
    }
    check(monitor, va("Frame Rate Limit: a choice matches the monitor (%d Hz)", vid.refreshrate));
    fpsRowsShownCheck(name, tally, page); // (vrfps: shown on the flat screen)

    Cvar_SetValueQuick(upscale, was[0]);
    Cvar_SetValueQuick(fg, was[1]);
    Cvar_SetValueQuick(vsync, was[2]);
    Cvar_SetValueQuick(maxfps, was[3]);
    tally.verdict(name);
}

// menu_vr grassmenutest [read] (grassmenu, his words 2026-12-04; flat or VR): Display and Graphics has one Grass row,
// Off / Low / Medium / High, and none of Grass Quality, Density, Distance, Wind or Interactive Grass (those, with Grass
// Height and the Grass row, under Advanced Settings > Graphics' Grass header); right steps Off > Low > Medium > High >
// Off on vr_grass and vr_grass_quality; the row reads both as they are set; Dynamic Lights under Lighting and no Quake
// Renderer section. Settings put back. Verdict "grassmenu_test: N passed, M failed". `read`: one line, the row's choice
// and the two settings (after a restart: the row reads the saved settings).
void grassMenuTest(bool readOnly)
{
    constexpr const char* name = "grassmenu_test";
    VR_Menu_Open();
    const int dg = pageIndex(pageVrsDisplayGraphics);
    const int ag = pageIndex(pageGraphics);
    openInTree(dg);
    // The row labelled `label` on `page` and the header above it (built again as the settings are now).
    const auto rowOf = [](int page, const char* label, const char** under = nullptr) -> const Item*
    {
        const char* header = nullptr;
        for (const Item& item : items(page))
        {
            header = item.kind == Item::Header ? item.label : header;
            if (item.kind != Item::Header && item.label && !ZA_STRCMP(item.label, label))
            {
                if (under)
                {
                    *under = header;
                }
                return &item;
            }
        }
        return nullptr;
    };
    const auto shown = [&rowOf]() -> const char*
    {
        const Item* r = rowOf(dg, "Grass");
        if (!r || !r->cvar)
        {
            return "(none)";
        }
        for (const Choice& c : r->choices)
        {
            if (za::fabs(c.value - r->cvar->value) < 0.5f)
            {
                return c.label;
            }
        }
        return "(no choice)";
    };
    if (readOnly)
    {
        Con_Printf("%s: row shows %s (vr_grass %g, vr_grass_quality %g)\n",
                   name,
                   shown(),
                   vr_grass.value,
                   vr_grass_quality.value);
        return;
    }
    testkit::Tally tally;
    const auto     check      = tally.reporter(name);
    const float    wasOn      = vr_grass.value;
    const float    wasQuality = vr_grass_quality.value;

    const Item* grass = rowOf(dg, "Grass");
    check(grass && grass->kind == Item::Cycle && grass->choices.size() == 4 &&
              !ZA_STRCMP(grass->choices[0].label, "Off") && !ZA_STRCMP(grass->choices[3].label, "High"),
          "Display and Graphics: one Grass row, Off / Low / Medium / High");
    for (const char* gone : {"Grass Quality", "Grass Density", "Grass Distance", "Grass Wind", "Interactive Grass"})
    {
        check(!rowOf(dg, gone), va("Display and Graphics: no %s row", gone));
    }
    bool        rendererHeader = false;
    const char* header         = nullptr;
    const char* under          = nullptr; // (the header above Dynamic Lights, Ironwail's OPT_DLIGHTS)
    for (const Item& item : items(dg))
    {
        header = item.kind == Item::Header ? item.label : header;
        rendererHeader = rendererHeader || (item.kind == Item::Header && item.label && ZA_STRSTR(item.label, "Renderer"));
        if (item.kind == Item::Classic && item.arg >= 0 && item.arg == M_Options_IdOf("OPT_DLIGHTS"))
        {
            under = header ? header : "(no header)";
        }
    }
    check(!rendererHeader, "Display and Graphics: no Quake Renderer section");
    check(under && !ZA_STRCMP(under, "Lighting"),
          va("Display and Graphics: Dynamic Lights under Lighting (%s)", under ? under : "not on the page"));
    for (const char* moved : {"Grass", "Grass Density", "Grass Distance", "Grass Height", "Grass Wind", "Interactive Grass"})
    {
        const char* h = nullptr;
        check(rowOf(ag, moved, &h) && h && !ZA_STRCMP(h, "Grass"),
              va("Advanced Settings > Graphics: %s under Grass", moved));
    }

    // Right steps Off > Low > Medium > High > Off, each on both settings.
    Cvar_SetValueQuick(&vr_grass, 0.f);
    check(!ZA_STRCMP(shown(), "Off"), va("vr_grass 0: the row reads Off (%s)", shown()));
    const char* const wantLabel[]   = {"Low", "Medium", "High", "Off"};
    const float       wantOn[]      = {1.f, 1.f, 1.f, 0.f};
    const float       wantQuality[] = {0.f, 1.f, 2.f, 2.f}; // (Off leaves the quality as it was)
    for (int k = 0; k < 4; k++)
    {
        if (const Item* r = rowOf(dg, "Grass"))
        {
            change(*r, 1);
        }
        check(vr_grass.value == wantOn[k] && vr_grass_quality.value == wantQuality[k] && !ZA_STRCMP(shown(), wantLabel[k]),
              va("right: %s sets vr_grass %g, vr_grass_quality %g (%g, %g; the row reads %s)",
                 wantLabel[k],
                 wantOn[k],
                 wantQuality[k],
                 vr_grass.value,
                 vr_grass_quality.value,
                 shown()));
    }
    // Read back: both settings set elsewhere (the console, a preset, a config) shown at once.
    Cvar_SetValueQuick(&vr_grass, 1.f);
    Cvar_SetValueQuick(&vr_grass_quality, 0.f);
    check(!ZA_STRCMP(shown(), "Low"), va("vr_grass 1, vr_grass_quality 0: the row reads Low (%s)", shown()));
    Cvar_SetValueQuick(&vr_grass_quality, 2.f);
    check(!ZA_STRCMP(shown(), "High"), va("vr_grass_quality 2: the row reads High (%s)", shown()));
    Cvar_SetValueQuick(&vr_grass, 0.f);
    check(!ZA_STRCMP(shown(), "Off"), va("vr_grass 0: the row reads Off (%s)", shown()));

    Cvar_SetValueQuick(&vr_grass, wasOn);
    Cvar_SetValueQuick(&vr_grass_quality, wasQuality);
    tally.verdict(name);
}

// flatbayonet: the attachments' mount frame (attach::KindInfo forward / across). The dagger on the shotguns by default:
// its blade along the barrel (its long axis within 2 degrees of the gun's forward), its guard level (across within 2
// degrees of horizontal). Each of its Pitch / Yaw / Roll turns about the blade's own axes: a roll keeps the blade where it
// is, a pitch keeps the guard's line, a yaw keeps up. His old (pre-frame) values convert to today's defaults
// (attach::convertOldMount, vr_wofs_version 80), and the blade's line and tip are kept by it. Values put back after.
template <typename Check>
void attachFrameChecks(const Check& check, int shot, int ssg)
{
    const attach::KindInfo* const d   = attach::info(attach::Dagger);
    const glm::vec3               f   = glm::normalize(d->forward);
    const glm::vec3               a   = glm::normalize(d->across);
    const glm::vec3               u   = glm::cross(f, a);
    const auto                    deg = [](const glm::vec3& p, const glm::vec3& q)
    { return glm::degrees(za::acos(za::clamp(glm::dot(glm::normalize(p), glm::normalize(q)), -1.f, 1.f))); };
    const int guns[2] = {shot, ssg};
    for (const int g : guns)
    {
        const attach::Mount m     = attach::mount(g, attach::Dagger);
        const glm::vec3     blade = m.basis * f, across = m.basis * a;
        char                line[200];
        q_snprintf(line,
                   sizeof(line),
                   "the dagger on %s: its blade along the barrel (%.2f deg off), its guard level (%.2f deg "
                   "off)",
                   g == shot ? "the shotgun" : "the super shotgun",
                   deg(blade, glm::vec3{1.f, 0.f, 0.f}),
                   za::fabs(90.f - deg(across, glm::vec3{0.f, 0.f, 1.f})));
        check(deg(blade, glm::vec3{1.f, 0.f, 0.f}) < 2.f && za::fabs(90.f - deg(across, glm::vec3{0.f, 0.f, 1.f})) < 2.f,
              line);
    }
    // Each turn about the blade's own axes (on the shotgun's mount, 30 degrees each, the others at their defaults).
    const weapons::Key  keys[3]  = {weapons::Key::Att2Pitch, weapons::Key::Att2Yaw, weapons::Key::Att2Roll};
    const char* const   names[3] = {"a pitch turns about the guard: its line kept",
                                    "a yaw turns about up: up kept",
                                    "a roll turns about the blade: the blade kept"};
    const attach::Mount was      = attach::mount(shot, attach::Dagger);
    for (int i = 0; i < 3; i++)
    {
        cvar_t* const c = weapons::cvar(shot, keys[i]);
        Cvar_SetValueQuick(c, c->value + 30.f);
        const attach::Mount m      = attach::mount(shot, attach::Dagger);
        const glm::vec3     kept   = i == 0 ? a : i == 1 ? u : f;
        const glm::vec3     turned = i == 0 ? f : i == 1 ? f : a;
        // (a yaw is about the gun's up, the frame's own up at no pitch or roll: the defaults' pitch is under a degree)
        const float keptOff = deg(m.basis * kept, was.basis * kept), turnedBy = deg(m.basis * turned, was.basis * turned);
        Cvar_SetQuick(c, c->default_string);
        char line[200];
        q_snprintf(line, sizeof(line), "dagger mount: %s (%.2f deg), its other axis turned %.1f deg", names[i], keptOff, turnedBy);
        check(keptOff < (i == 1 ? 1.5f : 0.05f) && za::fabs(turnedBy - 30.f) < 1.5f, line);
    }
    // His values before the frame (weapons.txt of 2026-11-27) converted: today's defaults, the blade and its tip kept
    // (less his dagger mount of 2026-11-30, the global vr_attach_dagger_* promoted in cleanup1: -2.79 / 0.339 / -1.47 then).
    const glm::vec3 promoted = glm::vec3{-1.f, 0.48f, -0.7f} - glm::vec3{-2.79f, 0.339f, -1.47f};
    struct Old
    {
        int       slot;
        glm::vec3 pos, angles;
    };
    const Old olds[2] = {{shot, {26.56f, 0.f, -2.5f}, {-70.f, 0.f, 180.f}},
                         {ssg, {20.19f, 0.f, 0.95f}, {-68.5f, 0.f, 180.f}}};
    // (The super shotgun's own dagger offset as it was then: 0 since his defaults of 2026-12-14, ddfec80d6e. Put back after.)
    const weapons::Key ssgKeys[3] = {weapons::Key::Att2X, weapons::Key::Att2Z, weapons::Key::Att2Pitch};
    const float        ssgThen[3] = {0.0055f, 0.533f, 0.76f};
    for (int i = 0; i < 3; i++)
    {
        Cvar_SetValueQuick(weapons::cvar(ssg, ssgKeys[i]), ssgThen[i]);
    }
    for (const Old& o : olds)
    {
        attach::Mount m = attach::mount(o.slot, attach::Dagger);
        m.pos -= promoted * m.scale;
        glm::vec3 pos = o.pos, angles = o.angles;
        attach::convertOldMount(attach::Dagger, pos, angles, m.scale * m.own);
        const glm::mat3 oldBasis = view::mountBasis(o.angles);
        const glm::vec3 oldTip   = o.pos + oldBasis * (d->tip * (m.scale * m.own));
        const float     posOff = glm::distance(pos, m.pos), angOff = glm::distance(angles, m.angles);
        const float     tipOff   = glm::distance(oldTip, attach::onGun(m, d->tip));
        const float     bladeOff = deg(oldBasis * f, m.basis * f);
        char            line[220];
        q_snprintf(line,
                   sizeof(line),
                   "his old dagger mount on slot %d converts to the default (%.3f units, %.2f deg off), "
                   "the tip kept (%.3f units), the blade's line kept (%.2f deg)",
                   o.slot,
                   posOff,
                   angOff,
                   tipOff,
                   bladeOff);
        check(posOff < 0.01f && angOff < 0.05f && tipOff < 0.01f && bladeOff < 0.05f, line);
    }
    for (const weapons::Key key : ssgKeys)
    {
        cvar_t* const c = weapons::cvar(ssg, key);
        Cvar_SetQuick(c, c->default_string);
    }
}

// mountoffs: every attachment hangs from its gun's mount (gun -> mnt_* -> vr_attach_<kind>_* -> attN_*). At the
// defaults every gun's bayonet and dagger are where they were before (weapons.txt of 2026-11-28: positions within 0.01,
// sizes and turns kept); moving or turning a gun's mount takes its bayonet and dagger along; a global offset moves
// every gun's; his config's moved nailgun mount (vr_wofs_mnt_y_04 0.68, before 81) converts to the mount where he put
// it, with the bayonet on it and the dagger moved as much. Values put back after.
template <typename Check>
void attachHierarchyChecks(const Check& check)
{
    using weapons::Key;
    struct Old
    {
        const char* gun{};
        glm::vec3   bayonet{};
        float       scale{};
        glm::vec3   dagger{};
        float       daggerPitch{};
        // (The gun's own dagger offset today less the one `dagger` was measured with, att2_x / att2_z in its mount's
        // units: bayofix's, all but the rocket launcher's x 0 again since his defaults of 2026-12-14, ddfec80d6e.)
        glm::vec2 own{0.f};
    };
    const Old olds[] =
        {{"progs/v_shot.mdl", {32.9f, 0.f, 2.84f}, 2.2727f, {26.55f, 0.77f, -1.717f}, -0.74f},
         {"progs/v_shot2.mdl", {26.f, 0.f, 3.62f}, 2.0833f, {20.199f, 0.706f, 1.668f}, 0.f, {-0.0055f, -0.533f}},
         // (bugsweep2: his nailgun mount promoted 11-28, 273a7e151: mnt_y -1.48 -> -0.0636, 0.68 of its 2.083 left; its
         // bayonet and dagger with it)
         {"progs/v_nail.mdl", {20.f, -0.0636f, 2.14f}, 2.083f, {14.188f, 0.6424f, -0.922f}, 0.f},
         {"progs/v_rock2.mdl", {50.6f, 0.f, -1.95f}, 2.941f, {42.394f, 0.997f, -6.274f}, 0.f, {1.f, 0.f}},
         {"progs/v_light.mdl", {33.4f, 0.f, 7.55f}, 2.857f, {25.429f, 0.969f, 3.35f}, 0.f},
         {"progs/v_enfrifle.mdl", {40.6f, 0.f, 4.28f}, 2.5f, {33.625f, 0.848f, 0.605f}, 0.f},
         {"progs/v_revolver.mdl", {20.26f, 0.f, 5.56f}, 2.222f, {14.06f, 0.753f, 2.293f}, 0.f}};
    // (Where the dagger is today: before bayofix's own offsets, moved by them, the mount level: in the gun's axes.)
    const auto daggerNow = [](const Old& o) { return o.dagger + glm::vec3{o.own.x, 0.f, o.own.y} * o.scale; };
    // (These positions were measured at the global dagger offset before his mount was promoted, cleanup1: checked
    // there, the defaults put back at the end.)
    const auto oldDaggerOffset = []
    {
        Cvar_SetValueQuick(&vr_attach_dagger_x, -2.79f);
        Cvar_SetValueQuick(&vr_attach_dagger_y, 0.339f);
        Cvar_SetValueQuick(&vr_attach_dagger_z, -1.47f);
    };
    oldDaggerOffset();
    const attach::KindInfo* const d        = attach::info(attach::Dagger);
    const glm::vec3               df       = glm::normalize(d->forward);
    float                         worstPos = 0.f, worstScale = 0.f, worstTurn = 0.f;
    bool                          all = true;
    for (const Old& o : olds)
    {
        const int slot = weapons::slotForName(o.gun);
        all            = all && slot >= 0;
        if (slot < 0)
        {
            continue;
        }
        const attach::Mount b = attach::mount(slot, attach::Bayonet), g = attach::mount(slot, attach::Dagger);
        const glm::mat3     oldDagger = view::mountBasis(glm::vec3{o.daggerPitch, 0.f, 0.f});
        worstPos   = za::max(worstPos, za::max(glm::distance(b.pos, o.bayonet), glm::distance(g.pos, daggerNow(o))));
        worstScale = za::max(worstScale, za::max(za::fabs(b.scale - o.scale), za::fabs(g.scale - o.scale)));
        worstTurn  = za::max(worstTurn,
                             za::max(glm::distance(b.basis[0], glm::vec3{1.f, 0.f, 0.f}),
                                     glm::distance(g.basis * df, oldDagger[0])));
    }
    char line[220];
    q_snprintf(line,
               sizeof(line),
               "at the defaults every gun's bayonet and dagger where they were, the daggers moved by bayofix "
               "(7 guns: %.4f units, sizes "
               "%.4f, turns %.4f)",
               worstPos,
               worstScale,
               worstTurn);
    check(all && worstPos < 0.01f && worstScale < 0.001f && worstTurn < 0.001f, line);

    // A moved and turned mount takes its bayonet and dagger along (the nailgun's).
    const int nail = weapons::slotForName("progs/v_nail.mdl");
    if (nail < 0)
    {
        Cvar_SetQuick(&vr_attach_dagger_x, vr_attach_dagger_x.default_string);
        Cvar_SetQuick(&vr_attach_dagger_y, vr_attach_dagger_y.default_string);
        Cvar_SetQuick(&vr_attach_dagger_z, vr_attach_dagger_z.default_string);
        return;
    }
    cvar_t* const       my   = weapons::cvar(nail, Key::MntY);
    cvar_t* const       myaw = weapons::cvar(nail, Key::MntYaw);
    const attach::Mount b0 = attach::mount(nail, attach::Bayonet), g0 = attach::mount(nail, attach::Dagger);
    const glm::vec3     mount0 = attach::mountValues(nail).pos;
    Cvar_SetValueQuick(my, my->value + 1.5f);
    const attach::Mount b1 = attach::mount(nail, attach::Bayonet), g1 = attach::mount(nail, attach::Dagger);
    const glm::vec3     shift{0.f, 1.5f, 0.f};
    q_snprintf(line,
               sizeof(line),
               "Mount Left 1.5 on the nailgun: the mount, its bayonet and its dagger 1.5 left (%.3f, %.3f, "
               "%.3f off)",
               glm::distance(attach::mountValues(nail).pos, mount0 + shift),
               glm::distance(b1.pos, b0.pos + shift),
               glm::distance(g1.pos, g0.pos + shift));
    check(glm::distance(attach::mountValues(nail).pos, mount0 + shift) < 1e-3f &&
              glm::distance(b1.pos, b0.pos + shift) < 1e-3f && glm::distance(g1.pos, g0.pos + shift) < 1e-3f,
          line);
    Cvar_SetQuick(my, my->default_string);
    Cvar_SetValueQuick(myaw, 20.f);
    const attach::Mount b2 = attach::mount(nail, attach::Bayonet), g2 = attach::mount(nail, attach::Dagger);
    const float         bTurn = glm::degrees(za::acos(za::clamp(glm::dot(b2.basis[0], b0.basis[0]), -1.f, 1.f)));
    const float         gTurn = glm::degrees(za::acos(za::clamp(glm::dot(g2.basis * df, g0.basis * df), -1.f, 1.f)));
    const float         keep  = za::fabs(
        glm::distance(attach::onGun(g2, d->tip), mount0) - glm::distance(attach::onGun(g0, d->tip), mount0));
    q_snprintf(line,
               sizeof(line),
               "Mount Yaw 20 on the nailgun: its bayonet turned %.2f deg, its dagger %.2f deg about the mount "
               "(its tip's distance kept: %.4f)",
               bTurn,
               gTurn,
               keep);
    check(za::fabs(bTurn - 20.f) < 0.05f && za::fabs(gTurn - 20.f) < 0.05f && keep < 1e-3f &&
              glm::distance(b2.pos, b0.pos) < 1e-3f,
          line);
    Cvar_SetQuick(myaw, myaw->default_string);

    // Every gun's offset moves every gun's (in each mount's units: its size times the offset).
    Cvar_SetValueQuick(&vr_attach_bayonet_z, 1.f);
    Cvar_SetValueQuick(&vr_attach_dagger_x, vr_attach_dagger_x.value + 0.5f);
    Cvar_SetValueQuick(&vr_attach_bayonet_scale, 1.5f);
    float worstB = 0.f, worstD = 0.f, worstS = 0.f;
    for (const Old& o : olds)
    {
        const int slot = weapons::slotForName(o.gun);
        if (slot < 0)
        {
            continue;
        }
        const attach::Mount b = attach::mount(slot, attach::Bayonet), g = attach::mount(slot, attach::Dagger);
        worstB = za::max(worstB, glm::distance(b.pos, o.bayonet + glm::vec3{0.f, 0.f, o.scale}));
        worstD = za::max(worstD, glm::distance(g.pos, daggerNow(o) + glm::vec3{0.5f * o.scale, 0.f, 0.f}));
        worstS = za::max(worstS, za::fabs(b.scale - 1.5f * o.scale));
    }
    Cvar_SetQuick(&vr_attach_bayonet_z, vr_attach_bayonet_z.default_string);
    oldDaggerOffset();
    Cvar_SetQuick(&vr_attach_bayonet_scale, vr_attach_bayonet_scale.default_string);
    q_snprintf(line,
               sizeof(line),
               "Every Bayonet Up 1, Every Dagger Forward +0.5, Every Bayonet Scale 1.5: every gun's moved "
               "by its mount's size times them (%.4f, %.4f, %.4f off)",
               worstB,
               worstD,
               worstS);
    check(worstB < 0.01f && worstD < 0.01f && worstS < 0.001f, line);

    // His config before 81: the nailgun's mount moved 0.68 left in the bayonet's units, the rest the defaults (as
    // takeMountOffsets81 reads them back from today's: the dagger where today's defaults put it, bayofix's offset in
    // it). (bugsweep2: the file's values before his promoted mount: today's nailgun less the 0.68 he moved it)
    // (embedfix: with the global dagger offset at its defaults, as a config from before 81 loads with (it has none of
    // its own) and as the conversion takes them out; the old offset the checks above set gave the dagger 4.07 off.)
    Cvar_SetQuick(&vr_attach_dagger_x, vr_attach_dagger_x.default_string);
    Cvar_SetQuick(&vr_attach_dagger_y, vr_attach_dagger_y.default_string);
    Cvar_SetQuick(&vr_attach_dagger_z, vr_attach_dagger_z.default_string);
    const glm::vec3     gDef = attach::mount(nail, attach::Dagger).pos; // (today's defaults: where it must end)
    const glm::vec3     moved{0.f, 0.68f * 2.083f, 0.f};
    attach::MountValues a1{glm::vec3{20.f, -1.48f, 2.14f}, glm::vec3{0.f}, 2.083f};
    attach::MountValues a2{gDef - moved, glm::vec3{0.f}, 2.083f};
    attach::MountValues mnt{glm::vec3{0.f, 0.68f, 0.f}, glm::vec3{0.f}, 1.f};
    attach::convertToMountOffsets(a1, a2, mnt);
    const weapons::Key keys[3][7] =
        {{Key::Att1X, Key::Att1Y, Key::Att1Z, Key::Att1Pitch, Key::Att1Yaw, Key::Att1Roll, Key::Att1Scale},
         {Key::Att2X, Key::Att2Y, Key::Att2Z, Key::Att2Pitch, Key::Att2Yaw, Key::Att2Roll, Key::Att2Scale},
         {Key::MntX, Key::MntY, Key::MntZ, Key::MntPitch, Key::MntYaw, Key::MntRoll, Key::MntSize}};
    const attach::MountValues* const vals[3] = {&a1, &a2, &mnt};
    for (int k = 0; k < 3; k++)
    {
        const attach::MountValues& v    = *vals[k];
        const float                a[7] = {v.pos.x, v.pos.y, v.pos.z, v.angles.x, v.angles.y, v.angles.z, v.scale};
        for (int i = 0; i < 7; i++)
        {
            Cvar_SetValueQuick(weapons::cvar(nail, keys[k][i]), a[i]);
        }
    }
    const attach::Mount b3 = attach::mount(nail, attach::Bayonet), g3 = attach::mount(nail, attach::Dagger);
    const glm::vec3     rail = attach::mountValues(nail).pos;
    for (int k = 0; k < 3; k++)
    {
        for (int i = 0; i < 7; i++)
        {
            cvar_t* const c = weapons::cvar(nail, keys[k][i]);
            Cvar_SetQuick(c, c->default_string);
        }
    }
    q_snprintf(line,
               sizeof(line),
               "his moved nailgun mount (mnt_y 0.68, before 81) converted: the mount at y %.3f, the bayonet "
               "on it (%.4f off), the dagger %.3f left as the mount (%.4f off), sizes kept (%.4f, %.4f)",
               rail.y,
               glm::distance(b3.pos, rail),
               moved.y,
               glm::distance(g3.pos, gDef),
               b3.scale,
               g3.scale);
    check(glm::distance(rail, glm::vec3{20.f, -1.48f, 2.14f} + moved) < 0.01f && glm::distance(b3.pos, rail) < 0.01f &&
              glm::distance(g3.pos, gDef) < 0.01f && za::fabs(b3.scale - 2.083f) < 0.001f &&
              za::fabs(g3.scale - 2.083f) < 0.001f,
          line);
    Cvar_SetQuick(&vr_attach_dagger_x, vr_attach_dagger_x.default_string);
    Cvar_SetQuick(&vr_attach_dagger_y, vr_attach_dagger_y.default_string);
    Cvar_SetQuick(&vr_attach_dagger_z, vr_attach_dagger_z.default_string);
}

// menu_vr attachtest (Misc/quakevr/attach_test.sh; attach2): Weapon Offsets > Attachments pinned to the shotgun's slot
// (no game needed): its Mount Forward row there (mountoffs: the mount the bayonet hangs from), a press right on it
// moves the mount forward by its step and the attachment system reads the new mount (attach::mount: the bayonet on it),
// a press left puts it back. A bayonet fits the shotgun and the super shotgun, not the super nailgun (weapons.txt
// att1_ok); bayomounts' guns too. Every value put back after. Ends "attachmenu_test: N passed, M failed".
void attachMenuTest()
{
    using weapons::Key;
    testkit::Tally tally;
    const auto     check = tally.reporter("attachmenu_test");
    const int      shot = weapons::slotForName("progs/v_shot.mdl"), ssg = weapons::slotForName("progs/v_shot2.mdl"),
                   nail = weapons::slotForName(
                       "progs/v_nail2.mdl"); // (bayomounts: the nailgun takes one now; the super nailgun not)
    check(shot >= 0 && ssg >= 0 && nail >= 0, "the shotgun's, the super shotgun's and the super nailgun's slots");
    // (bayomounts) the guns his 2026-11-28 list added, each with its bayonet's mount drawn (attach::railMount)
    bool more = true;
    for (const char* g :
         {"progs/v_nail.mdl",
          "progs/v_rock.mdl",
          "progs/v_rock2.mdl",
          "progs/v_light.mdl",
          "progs/v_prox.mdl",
          "progs/v_plasma.mdl#vr",
          "progs/v_gruntgun.mdl",
          "progs/v_enfrifle.mdl",
          "progs/v_revolver.mdl",
          "progs/v_multi.mdl",
          "progs/v_lava.mdl"})
    {
        const int s = weapons::slotForName(g);
        more        = more && s >= 0 && attach::mount(s, attach::Bayonet).fits && attach::mount(s, attach::Dagger).fits;
    }
    check(more,
          "a bayonet and a dagger fit the nailgun, the launchers, the lightning and plasma guns, the burst and laser "
          "rifles and the heavy revolver (bayomounts; the multi grenade and lava nailgun through their slots' inherit)");
    if (shot < 0 || ssg < 0 || nail < 0)
    {
        tally.verdict("attachmenu_test");
        return;
    }
    check(attach::mount(shot, attach::Bayonet).fits && attach::mount(ssg, attach::Bayonet).fits &&
              !attach::mount(nail, attach::Bayonet).fits,
          "a bayonet fits the shotgun and the super shotgun, not the super nailgun (att1_ok)");
    check(attach::mount(shot, attach::Dagger).fits && attach::mount(ssg, attach::Dagger).fits &&
              !attach::mount(nail, attach::Dagger).fits && attach::strikes(attach::Dagger),
          "a dagger fits the shotgun and the super shotgun as a bayonet, not the super nailgun (att2_ok; daggerattach)");
    attachFrameChecks(check, shot, ssg);
    attachHierarchyChecks(check);
    cvar_t* const x = weapons::cvar(shot, Key::MntX);
    Cvar_SetQuick(x, x->default_string);
    const float levelWas = vr_menu_level.value;
    Cvar_SetValueQuick(&vr_menu_level, LevelDeveloper);
    pinSlotPages(shot);
    VR_Menu_Open();
    const int page = pageIndex(pageWofsAttachments);
    openInTree(page);
    check(ui().page == page, "Weapon Offsets - Attachments shown");
    const za::Vector<Item> list    = items(page);
    const Item*            forward = nullptr;
    for (const Item& item : list)
    {
        forward = item.cvar == x ? &item : forward;
    }
    check(forward != nullptr, "the page has Mount Forward (the shotgun's mnt_x)");
    if (forward)
    {
        const float was = x->value;
        change(*forward, 1);
        char line[160];
        q_snprintf(line,
                   sizeof(line),
                   "a press right moves the mount forward (%.2f -> %.2f), the bayonet on it (%.2f)",
                   was,
                   x->value,
                   attach::mount(shot, attach::Bayonet).pos.x);
        check(x->value > was + 0.05f && x->value < was + 0.15f &&
                  za::fabs(attach::mount(shot, attach::Bayonet).pos.x - x->value) < 1e-4f,
              line);
        change(*forward, -1);
        check(za::abs(x->value - was) < 0.001f, "a press left puts it back");
    }
    Cvar_SetQuick(x, x->default_string);
    Cvar_SetValueQuick(&vr_menu_level, levelWas);
    pinSlotPages(-1);
    tally.verdict("attachmenu_test");
}

// The pages' numbers checked (menu_vr ids; at start, quiet unless something is wrong): each page is its number in
// pages[] (vr_menu_table.inc; its builders are each there once and every home is a page: checked while compiling).
// Here: each title once (vr_menu_positions and the boards' menu paths find a page by it), every page's homes reaching
// Options, and the builders the link folded into one address (harmless now: listed to show the check would have
// mattered; archive/ROUND22.md, "Menu pages known by number, not by builder"). Returns the problems found.
int checkPageIds(bool verbose)
{
    int problems = 0;
    for (int p = 0; p < pageCount; p++)
    {
        for (int q = 0; q < p; q++)
        {
            if (!ZA_STRCMP(pages[p].title, pages[q].title))
            {
                Con_Printf("menu ids: FAIL pages %d and %d are both \"%s\"\n", q, p, pages[p].title);
                problems++;
            }
        }
        int steps = 0;
        for (int h = p; !treeRoot(h) && steps <= pageCount; h = homeOf(h))
        {
            steps++;
        }
        if (steps > pageCount)
        {
            Con_Printf("menu ids: FAIL page %d \"%s\": its homes go round, never reaching Options\n", p, pages[p].title);
            problems++;
        }
    }
    int folded = 0;
    for (int p = 0; p < pageCount; p++)
    {
        for (int q = 0; q < p; q++)
        {
            if (pages[p].build.fn == pages[q].build.fn)
            {
                if (verbose)
                {
                    Con_Printf("menu ids: \"%s\" (%d) and \"%s\" (%d) share one builder's code (folded at link)\n",
                               pages[q].title,
                               q,
                               pages[p].title,
                               p);
                }
                folded++;
                break;
            }
        }
    }
    const int search = pageIndex(pageSearch), console = pageIndex(pageConsole), maps = pageIndex(pageMaps);
    if (search == console || search == maps || console == maps)
    {
        Con_Printf("menu ids: FAIL Search, Console and Map Library are not three pages (%d, %d, %d)\n", search, console, maps);
        problems++;
    }
    if (verbose || problems > 0)
    {
        Con_Printf("menu ids: %d pages, each its own number; %d share a builder's code with another; %s\n",
                   pageCount,
                   folded,
                   problems > 0 ? "FAIL" : "OK");
    }
    return problems;
}

// menu_vr expect <page title | closed | main | levels | single player | options | other>: the menu shown checked
// against it (the corner buttons' and links' tests, Misc/quakevr/menu_shortcuts_test.sh): "menu expect: PASS" or
// "FAIL ... got ..."; menu_vr expect done: "menu expect: N passed, M failed" (and the counts start again).
struct MenuExpect
{
    int passed{0};
    int failed{0};
};
MenuExpect menuExpect;

[[nodiscard]] const char* menuShownName()
{
    if (key_dest != key_menu)
    {
        return "closed";
    }
    if (m_state == m_vr)
    {
#ifndef QVR_RELEASE
        if (const char* submenu = tunablesTitle(ui().page))
        {
            return submenu; // (a Tunables submenu: the one shown)
        }
#endif
        return pages[ui().page].title;
    }
    return m_state == m_maps           ? "levels"
           : m_state == m_singleplayer ? "single player"
           : m_state == m_options      ? "options"
           : m_state == m_main         ? "main"
                                       : "other";
}

void menuExpectCommand(const char* text)
{
    char want[128];
    q_strlcpy(want, text[0] == '"' ? text + 1 : text, sizeof(want));
    for (za::SizeT n = ZA_STRLEN(want); n > 0 && (want[n - 1] == ' ' || want[n - 1] == '"' || want[n - 1] == '\n'); n--)
    {
        want[n - 1] = 0;
    }
    if (!q_strcasecmp(want, "done"))
    {
        qvr::testkit::verdict("menu expect", menuExpect.passed, menuExpect.failed);
        menuExpect = {};
        return;
    }
    const char* shown = menuShownName();
    if (!q_strncasecmp(want, "panels ", 7)) // (menu_vr expect panels <n>: the menu panels open, New Panel's)
    {
        int open = key_dest == key_menu ? 1 : 0; // (the first panel: the menu itself)
        for (int i = 1; i < qvr::menu::instanceCount; i++)
        {
            open += menuInstances[i].open ? 1 : 0;
        }
        shown = va("panels %d", open);
    }
    if (!q_strcasecmp(want, shown))
    {
        menuExpect.passed++;
        Con_Printf("menu expect: PASS %s\n", shown);
        return;
    }
    menuExpect.failed++;
    Con_Printf("menu expect: FAIL want \"%s\", got \"%s\"%s\n",
               want,
               shown,
               m_state == m_vr && key_dest == key_menu ? va(" (page %d)", ui().page) : "");
}

// menu_vr links (with the VR menu open; Misc/quakevr/menu_shortcuts_test.sh): every link on every page (a row opening
// a page: the groups' pages, the settings' homes on other pages) pressed as Enter presses it, from its page shown, and
// every Search entry opened as a picked result opens it; each must land on its own page (a tunable: its Tunables
// submenu, on its row). Prints the failures and
// "menu links: N links and M search entries opened, F failed". Leaves the menu on Options.
void checkLinks()
{
    if (key_dest != key_menu || m_state != m_vr)
    {
        Con_Printf("menu links: open the VR menu first (menu_vr 0)\n");
        return;
    }
    int links = 0, entries = 0, failed = 0;
    for (int p = 0; p < pageCount; p++)
    {
        const int n = static_cast<int>(items(p).size());
        for (int i = 0; i < n; i++)
        {
            showPage(p);
            const Item item = items(p)[i];
            if (item.kind != Item::Action || item.page < 0 || item.actionArg || item.command)
            {
                continue;
            }
            links++;
            change(item, 1);
            if (key_dest != key_menu || m_state != m_vr || ui().page != item.page)
            {
                Con_Printf("menu links: FAIL \"%s\" row \"%s\": want page %d \"%s\", got %s\n",
                           pages[p].title,
                           item.label ? item.label : "",
                           item.page,
                           item.page < pageCount ? pages[item.page].title : "?",
                           menuShownName());
                failed++;
                if (key_dest != key_menu || m_state != m_vr)
                {
                    showPage(PageMain);
                }
            }
        }
    }
    buildSearchIndex();
    const int count = static_cast<int>(search.index.size());
    for (int e = 0; e < count; e++)
    {
        showPage(pageIndex(pageSearch));
        const int                            target = search.index[e].page;
        const za::String                     label  = search.index[e].label;
        [[maybe_unused]] const cvar_t* const cvar   = search.index[e].isPage ? nullptr : search.index[e].cvar;
        openEntry(e, false); // The navigation sweep must not replace the player's actual recent list.
        entries++;
        bool landed = key_dest == key_menu && m_state == m_vr && ui().page == target;
#ifndef QVR_RELEASE
        if (!landed && target == pageIndex(pageTunables) && cvar && key_dest == key_menu && m_state == m_vr)
        {
            // A tunable opens its submenu (tunablesSearchTarget), on its row; the page's own rows (Show), the page.
            const int  shown = ui().page;
            const auto list  = items(shown);
            const int  at    = ui().cursors[shown];
            landed = tunablesTitle(shown) && at >= 0 && at < static_cast<int>(list.size()) && list[at].cvar == cvar;
        }
#endif
        if (!landed)
        {
            Con_Printf("menu links: FAIL search entry \"%s\": want page %d \"%s\", got %s\n",
                       label.cStr(),
                       target,
                       target >= 0 && target < pageCount ? pages[target].title : "?",
                       menuShownName());
            failed++;
        }
    }
    showPage(PageMain);
    Con_Printf("menu links: %d links and %d search entries opened, %d failed\n", links, entries, failed);
}

// menu_vr pos under a dialog (M_Confirm's, the flat screen's Quit): its box as drawn, against the menu's area (the flat
// VR menu panel's rect, or the window) and the menu canvas's scale: centred on it and at its scale (tests).
void printDialogBox()
{
    float x0, y0, x1, y1, unit;
    if (!M_DialogBox(&x0, &y0, &x1, &y1, &unit))
    {
        return;
    }
    Con_Printf("menu_vr pos: dialog box x %.0f..%.0f, y %.0f..%.0f (middle %.1f %.1f), %.2f px per unit\n",
               x0,
               x1,
               y0,
               y1,
               (x0 + x1) * 0.5f,
               (y0 + y1) * 0.5f,
               unit);
    if (VR_IsActive())
    {
        Con_Printf("menu_vr pos: dialog area: the headset's canvas\n");
        return;
    }
    int             ax = 0, ay = 0, aw = glwidth, ah = glheight;
    const bool      panel = VR_MenuFlatViewport(&ax, &ay, &aw, &ah) != 0;
    drawtransform_t t;
    Draw_GetCanvasTransform(CANVAS_MENU, &t);
    Con_Printf("menu_vr pos: dialog area: %s %d %d %d x %d (middle %.1f %.1f), the menu's %.2f px per unit\n",
               panel ? "the flat VR menu panel" : "the window",
               ax,
               ay,
               aw,
               ah,
               ax + aw * 0.5f,
               ay + ah * 0.5f,
               t.scale[0] * aw * 0.5f);
}
} // namespace

void qvr::menu::init()
{
    checkPageIds(false);
    for (const Preset& p : presets)
    {
        Cvar_SetCallback(p.choice, onPresetChosen);
    }
    Cvar_SetCallback(&vr_menu_turning, onWrapperSet);
    Cvar_SetCallback(&vr_menu_flat_crosshair, onWrapperSet);
    Cvar_SetCallback(&vr_menu_move_towards, onWrapperSet);
    for (const HandWrapper& w : handWrappers)
    {
        Cvar_SetCallback(w.wrapper, onWrapperSet);
    }
    for (const HolsterWrapper& w : holsterWrappers)
    {
        Cvar_SetCallback(w.wrapper, onWrapperSet);
    }
    Cvar_SetCallback(&vr_menu_bullettime, onWrapperSet);
    Cvar_SetCallback(&vr_menu_pickup_mode, onWrapperSet);
    Cvar_SetCallback(&vr_menu_grass, onWrapperSet);
    Cvar_SetCallback(&vr_menu_coop_preset, onWrapperSet);
    Cvar_SetCallback(&vr_menu_coop_markers, onWrapperSet);
    Cvar_SetCallback(&vr_menu_mic_device, onWrapperSet);
    Cvar_SetCallback(&vr_menu_desk_audio, onWrapperSet);
    Cvar_SetCallback(&vr_reload_mode, onReloadModeSet);
}

void qvr::menu::iconsGameDirChanged()
{
    menu_detail::iconsGameDirChangedImpl();
}

void qvr::menu::prepareIcons()
{
    menu_detail::prepareIconsImpl();
}

void qvr::menu::command_f()
{
    struct Subcommand
    {
        const char* name;
        void (*run)();
    };
    static constexpr Subcommand simpleCommands[] = {
        {"ids", [] { checkPageIds(true); }},
        {"links", checkLinks},
        {"dump", dumpPages},
        {"rows", printRows},
        {"buildcost", [] { buildCost(Cmd_Argc() > 2 ? za::max(Q_atoi(Cmd_Argv(2)), 1) : 5); }},
        {"searchcost", searchCost},
        {"doomtest", doomTest},
        {"pouchtest", pouchTest},
        {"changedtest", changedTest},
        {"anchortest", anchorTest},
        {"optstest", optsTest},
        {"consolepagetest", [] { consolePageTestRun(Cmd_Argc() > 2 && !q_strcasecmp(Cmd_Argv(2), "check")); }},
        {"backlooptest", backLoopTest},
        {"pageresettest", pageResetTest},
        {"attachtest", attachMenuTest},
        {"wheeltest", wheelTest},
        // (menupause: Display & Graphics' live rows)
        {"graphicsrowstest", graphicsRowsTest},
        // (grassmenu: the Grass row)
        {"grassmenutest", [] { grassMenuTest(Cmd_Argc() > 2 && !q_strcasecmp(Cmd_Argv(2), "read")); }},
        {"modes", [] { printModes(Cmd_Argc() > 2 ? Q_atoi(Cmd_Argv(2)) : -1); }},
        {"recent", [] { searchRecentCommand(Cmd_Argc() > 2 && !q_strcasecmp(Cmd_Argv(2), "clear")); }},
        {"helpcheck", [] { helpCheck(Cmd_Argc() > 2 ? Q_atoi(Cmd_Argv(2)) : 0); }},
    };
    if (Cmd_Argc() > 1)
    {
        const char* sub = Cmd_Argv(1);
        for (const Subcommand& entry : simpleCommands)
        {
            if (!q_strcasecmp(sub, entry.name))
            {
                entry.run();
                return;
            }
        }
    }
    if (Cmd_Argc() > 2 && !q_strcasecmp(Cmd_Argv(1), "expect"))
    {
        // (The rest of the line as typed: titles have spaces and apostrophes, which the arguments split.)
        const char* want = Cmd_Args();
        want += ZA_STRSPN(want, " \t");
        want += ZA_STRCSPN(want, " \t");
        want += ZA_STRSPN(want, " \t");
        menuExpectCommand(want);
        return;
    }
    if (Cmd_Argc() > 1 && !q_strcasecmp(Cmd_Argv(1), "list"))
    {
        for (int p = 0; p < pageCount; p++)
        {
            za::String path = pages[p].title;
            for (int q = p; !treeRoot(q); q = homeOf(q))
            {
                path = za::String{pages[homeOf(q)].title} + " > " + path;
            }
            Con_Printf("%2d %s\n", p, path.cStr());
        }
        return;
    }
    if (Cmd_Argc() > 2 && !q_strcasecmp(Cmd_Argv(1), "searchdump"))
    {
        searchDump(Cmd_Argv(2), Cmd_Argc() > 3 && !q_strcasecmp(Cmd_Argv(3), "fresh"));
        return;
    }
    if (Cmd_Argc() > 1 && !q_strcasecmp(Cmd_Argv(1), "shortcuts"))
    {
        if (Cmd_Argc() == 3 && !q_strcasecmp(Cmd_Argv(2), "reload"))
            menuPages.profile = za::String{};
        loadShortcuts();
        Con_Printf("MFAVCOUNT|%d\n", qvr::menu::favoriteCount());
        for (const auto& key : menuPages.favorites)
            Con_Printf("MPIN|%s\n", key.cStr());
        for (const auto& key : menuPages.edits)
            Con_Printf("MEDIT|%s\n", key.cStr());
        for (const auto& key : menuPages.visits)
            Con_Printf("MVISIT|%s\n", key.cStr());
        return;
    }
    // menu_vr fold <0|1> [section] (tests, screenshots; Menu Look): the VR page shown's section whose header starts
    // with [section] (unquoted words; none: every section) unfolded or folded, then MFOLD|page|header|folded|hidden rows.
    if (Cmd_Argc() > 2 && !q_strcasecmp(Cmd_Argv(1), "fold"))
    {
        if (m_state != m_vr)
        {
            Con_Printf("menu_vr fold: not on a VR page\n");
            return;
        }
        const bool fold      = Q_atoi(Cmd_Argv(2)) != 0;
        char       name[128] = "";
        for (int a = 3; a < Cmd_Argc(); a++)
        {
            q_strlcat(name, a > 3 ? " " : "", sizeof(name));
            q_strlcat(name, Cmd_Argv(a), sizeof(name));
        }
        const int page = ui().page;
        for (const Item& item : items(page))
        {
            if (item.kind == Item::Header && item.label && !q_strncasecmp(item.label, name, ZA_STRLEN(name)))
            {
                setFolded(page, item.label, fold);
            }
        }
        const auto& list   = items(page);
        int         hidden = 0;
        for (const Item& item : list)
        {
            hidden += item.kind != Item::Header && item.folded;
        }
        for (const Item& item : list)
        {
            if (item.kind == Item::Header)
            {
                Con_Printf("MFOLD|%s|%s|%d\n", pages[page].title, item.label ? item.label : "", item.folded ? 1 : 0);
            }
        }
        Con_Printf("menu_vr fold: %d rows folded on %s (folding %s)\n", hidden, pages[page].title, foldsOn(page) ? "on" : "off");
        return;
    }
    // menu_vr title <page title> (unquoted words): that page opened, as menu_vr <its number>.
    if (Cmd_Argc() > 2 && !q_strcasecmp(Cmd_Argv(1), "title"))
    {
        const char* title = Cmd_Args() + ZA_STRLEN(Cmd_Argv(1)) + 1;
        for (int p = PageMain; p < pageCount; p++)
        {
            if (!q_strcasecmp(pages[p].title, title) ||
                (p == pageIndex(pageChanged) && !q_strcasecmp(title, "Changed Settings")))
            {
                VR_Menu_Open();
                openInTree(p);
                return;
            }
        }
        Con_Printf("menu_vr title: no page \"%s\"\n", title);
        return;
    }
    if (Cmd_Argc() > 1 && !q_strcasecmp(Cmd_Argv(1), "pos"))
    {
        const char* corner = menuui::toolbarFocused() ? ", corner buttons selected" : "";
        if (key_dest == key_menu)
        {
            int        listCursor = 0, listScroll = 0;
            const bool onList = M_ListPosition(&listCursor, &listScroll, false);
            Con_Printf("menu_vr pos: state %d, %s cursor %d scroll %d\n",
                       m_state,
                       onList ? "list" : "no list",
                       listCursor,
                       listScroll);
            if (m_state == m_vr)
            {
                // (menupause: what keeps the corner's column off its labels)
                Con_Printf("menu_vr pos: content left %.0f (rows %d, help %d); corner buttons x %.0f..%.0f, labels %d\n",
                           menu::contentLeft(),
                           pageRowsLeft(),
                           (320 - 8 * helpColumns()) / 2,
                           menuui::toolbarLeft(),
                           menuui::toolbarRight(),
                           menuui::toolbarBeside() ? 1 : 0);
            }
            // The layout (menu coordinates): the corner's column left of the menu's text, the rows from the top.
            Con_Printf("menu_vr pos: text from x %.0f, buttons to x %.0f (%s), y %.1f\n",
                       menu::contentLeft(),
                       menuui::toolbarRight(),
                       menuui::toolbarBeside() ? "beside" : "over",
                       menuui::toolbarBottom());
            if (m_state == m_vr)
            {
                Con_Printf("menu_vr pos: rows from y %d, %d shown\n", layout().listTop, visibleRows(items(ui().page)));
            }
            float bx0, bx1, by0, by1;
            if (menuui::active())
            {
                const bool beside = menuui::bannerColumnRect(bx0, bx1, by0, by1);
                if (menuui::bannerColumnShown())
                {
                    Con_Printf("menu_vr pos: banner x %.0f..%.0f, y %.0f..%.0f (%s the buttons, from x %.0f)\n",
                               bx0,
                               bx1,
                               by0,
                               by1,
                               beside ? "at the right edge, not under" : "under",
                               menuui::toolbarLeft());
                }
                else
                {
                    Con_Printf("menu_vr pos: banner not drawn\n");
                }
            }
            menuui::printVersionLabel();
            menuui::printRecordingButton();
        }
        if (key_dest != key_menu || m_state != m_vr)
        {
            const char* name = key_dest != key_menu        ? "closed"
                               : m_state == m_maps         ? "levels"
                               : m_state == m_singleplayer ? "single player"
                               : m_state == m_options      ? "options"
                               : m_state == m_main         ? "main"
                                                           : "other";
            if (key_dest == key_menu && m_state == m_main)
            {
                int step, gap;
                M_Main_Layout(&step, &gap);
                Con_Printf("menu_vr pos: menu %d (%s), row \"%s\"%s (rows %d apart, groups %d more)\n",
                           static_cast<int>(m_state),
                           name,
                           M_Main_RowLabel(),
                           corner,
                           step,
                           gap);
                float rx0, rx1;
                M_Main_RowsExtent(&rx0, &rx1);
                Con_Printf("menu_vr pos: main rows x %.0f..%.0f (middle %.1f; the title's 160)\n", rx0, rx1, (rx0 + rx1) * 0.5f);
                float ry0, ry1, cy0, cy1;
                M_Main_RowsSpan(&ry0, &ry1, &cy0, &cy1);
                Con_Printf("menu_vr pos: main title and rows y %.0f..%.0f (middle %.1f; the canvas's y %.0f..%.0f, middle %.1f)\n",
                           ry0,
                           ry1,
                           (ry0 + ry1) * 0.5f,
                           cy0,
                           cy1,
                           (cy0 + cy1) * 0.5f);
                menuui::printLaser();
                return;
            }
            Con_Printf("menu_vr pos: menu %d (%s)%s%s\n",
                       static_cast<int>(m_state),
                       name,
                       corner,
                       key_dest == key_menu && m_state == m_singleplayer ? va(", row %d", m_singleplayer_cursor) : "");
            printDialogBox();
            return;
        }
        const auto& list    = items(ui().page);
        const int   cursor  = ui().cursors[ui().page];
        int         outside = m_none;
        const int   back    = backTarget(outside);
        Con_Printf("menu_vr pos: page %d \"%s\" (back to %d%s), row %d \"%s\" under \"%s\", scroll %d of %d rows%s\n",
                   ui().page,
                   pages[ui().page].title,
                   back,
                   outside != m_none ? va(", menu %d", outside) : "",
                   cursor,
                   rowLabel(list[cursor]),
                   rowSection(list, cursor),
                   ui().scrolls[ui().page],
                   static_cast<int>(list.size()),
                   corner);
        if (cursor < static_cast<int>(list.size()) && list[cursor].cvar && list[cursor].kind == Item::Slider)
        {
            char shown[64];
            sliderText(list[cursor], list[cursor].cvar->value, shown, sizeof(shown));
            Con_Printf("menu_vr pos: slider %s \"%s\" (shown %s), step %g%s\n",
                       list[cursor].cvar->name,
                       list[cursor].cvar->string,
                       shown,
                       sliderStep(list[cursor]),
                       fineHeld() ? " (fine)" : "");
        }
        if (const Item* open = dropDownItem())
        {
            const DropDown& d = ui().dropDown;
            Con_Printf("menu_vr pos: list open on row %d, %d choices, highlighted %d \"%s\", shows %d from %d, box x %d..%d y %d..%d\n",
                       d.row,
                       d.count,
                       d.hover,
                       open->choices[d.hover].label,
                       d.rows,
                       d.scroll,
                       d.x,
                       d.x + d.width,
                       d.top,
                       d.top + d.rows * 8);
        }
        return;
    }
    VR_Menu_Open();
    if (Cmd_Argc() > 1)
    {
        const int target = Q_atoi(Cmd_Argv(1));
        if (target >= PageMain && target < pageCount)
        {
            openInTree(target); // (Options: already shown)
            // menu_vr <page> <row>: the cursor on that row (counted from 0, headers and lines of text included), if it
            // can rest there (scripts, screenshots); or on the first setting whose label starts with <row>'s text
            // (menu_vr 90 "Holstered X").
            const auto& list = items(ui().page);
            int         row  = Cmd_Argc() > 2 ? Q_atoi(Cmd_Argv(2)) : -1;
            if (Cmd_Argc() > 2 && (Cmd_Argv(2)[0] < '0' || Cmd_Argv(2)[0] > '9'))
            {
                for (int i = 0; i < static_cast<int>(list.size()); i++)
                {
                    if (list[i].label && selectable(list[i]) &&
                        !q_strncasecmp(list[i].label, Cmd_Argv(2), ZA_STRLEN(Cmd_Argv(2))))
                    {
                        row = i;
                        break;
                    }
                }
            }
            if (row >= 0 && row < static_cast<int>(list.size()) && selectable(list[row]))
            {
                ui().cursors[ui().page] = row;
            }
        }
    }
}

bool qvr::menu::holsterPreview(int& hand, int& kind)
{
    if (m_state != m_vr || ui().page != pageIndex(pageWofsHolstered) || vr_weapon_holster_preview.value == 0.f ||
        weaponOffsetsSlot < 0 || weaponOffsetsSlot == weapons::fistSlot() || weaponOffsetsHolster < 0 ||
        weapons::heldSlot(weaponOffsetsHand) != weaponOffsetsHeldSlot)
    {
        return false; // not on the page, off, the empty hand, or the hand holds another weapon now
    }
    const cvar_t* chosen = selectedSetting();
    bool          on     = chosen && (chosen == &vr_weapon_holster || chosen == &vr_weapon_holster_preview);
    for (int f = 0; chosen && !on && f < weapons::holsteredFields; f++)
    {
        on = chosen == weapons::editCvar(weaponOffsetsSlot, weapons::holsteredKey(editedHolster(), f));
    }
    hand = weaponOffsetsHand;
    kind = weaponOffsetsHolster;
    return on;
}

int qvr::menu::attachPreview(int hand)
{
    if (m_state != m_vr || ui().page != pageIndex(pageWofsAttachments) || hand != weaponOffsetsHand ||
        weaponOffsetsSlot < 0 || weaponOffsetsSlot == weapons::fistSlot() ||
        weapons::heldSlot(weaponOffsetsHand) != weaponOffsetsHeldSlot)
    {
        return 0; // not on the page, the empty hand, another hand, or the hand holds another weapon now
    }
    return wofsAttachKind;
}

bool qvr::menu::flashlightMountPreview(int& hand)
{
    if (m_state != m_vr || ui().page != pageIndex(pageWofsFlashlight) || vr_flashlight_mount_preview.value == 0.f ||
        weaponOffsetsSlot < 0 || weaponOffsetsSlot == weapons::fistSlot() ||
        weapons::heldSlot(weaponOffsetsHand) != weaponOffsetsHeldSlot)
    {
        return false; // not on the page, off, the empty hand, or the hand holds another weapon now
    }
    hand = weaponOffsetsHand;
    return true;
}

namespace
{


// A setting placing (or showing) something worn on the body: the holsters, the pouches, the flashlight on the belt and
// on the head, the wrist gadget's mount, the virtual stock, the pauldrons.
[[nodiscard]] bool tweaksBody(const char* name)
{
    constexpr const char* prefixes[] =
        {"vr_menu_holster_",
         "vr_hip_offset_",
         "vr_hip_holster_",
         "vr_shoulder_holster_",
         "vr_upper_holster_",
         "vr_leg_holster_",
         "vr_grenade_pouch",
         "vr_ammo_pouch",
         "vr_flashlight_head",
         "vr_shoulder_offset_",
         "vr_virtual_stock",
         "vr_body_pauldron",
         "vr_holster_zone"};
    constexpr const char* names[] =
        {"vr_show_hip_holsters",
         "vr_show_shoulder_holsters",
         "vr_show_upper_holsters",
         "vr_show_grenade_pouch",
         "vr_show_flashlight_zones",
         "vr_show_virtual_stock",
         "vr_lighter_side",
         "vr_lighter_forward",
         "vr_lighter_armor_forward",
         "vr_lighter_up",
         "vr_lighter_out",
         "vr_lighter_tilt",
         "vr_lighter_yaw",
         "vr_lighter_roll",
         "vr_lighter_grab_range",
         "vr_flashlight_forward",
         "vr_flashlight_armor_forward",
         "vr_flashlight_up",
         "vr_flashlight_out",
         "vr_flashlight_tilt",
         "vr_flashlight_yaw",
         "vr_flashlight_roll",
         "vr_gadget_scale",
         "vr_gadget_x",
         "vr_gadget_y",
         "vr_gadget_z",
         "vr_gadget_pitch",
         "vr_gadget_yaw",
         "vr_gadget_roll"};
    for (const char* p : prefixes)
    {
        if (!ZA_STRNCMP(name, p, ZA_STRLEN(p)))
        {
            return true;
        }
    }
    for (const char* n : names)
    {
        if (!ZA_STRCMP(name, n))
        {
            return true;
        }
    }
    return false;
}

} // namespace

// The mouse in the page's scrollbar's column, along its track.
[[nodiscard]] bool scrollbarHovered(const za::Vector<Item>& list)
{
    const int top = layout().listTop;
    return onScrollColumn(m_mousex) && m_mousey >= top && m_mousey < top + 8 * trackRows(list);
}

// What a page draws straight from the mouse's place: its scrollbars' highlights (1: the page's, 2: the drop-down's).
[[nodiscard]] int scrollbarsHovered()
{
    int         y, height;
    const auto& list = items(ui().page);
    return (scrollbar(list, y, height) && scrollbarHovered(list) ? 1 : 0) |
           (ui().dropDown.open && onDropDownBar(m_mousex, m_mousey) ? 2 : 0);
}

#include "vr_menu_instances.inc"
#include "vr_menu_colour_test.inc"    // (vr_menu_colour_test)
#include "vr_menu_colourpop_test.inc" // (vr_menu_colourpop_test)
#include "vr_menu_note_test.inc"      // (vr_menu_note_test)
namespace
{
void savePositions();
} // namespace

extern "C" void VR_MenuSavePositions()
{
    // The first panel's (the menu as ever: the others' places are this session's).
    const int was = currentMenu;
    menu::selectInstance(0);
    savePositions();
    menu::selectInstance(was);
}

namespace
{
void savePositions()
{
    loadPositions();
    za::String text;
    const auto add = [&text](int p, const RowAnchor& a)
    {
        if (!a.valid)
        {
            return;
        }
        const za::String record = za::String{pages[p].title} + '|' + a.section + '|' + a.label + '|' +
                                  za::toString(a.index) + '|' + za::toString(a.line);
        // A label the format cannot hold. (There was also a 1000-character cap, what a config line's token held then:
        // only the ~12 most recent pages kept their position. A token and a command line now take any length (cmd.c),
        // and each page adds one record: about 90 characters, 7 KB for every page.)
        if (record.findFirstOf(";\"") != za::StringView::nPos || za::count(record.begin(), record.end(), '|') != 4)
        {
            return;
        }
        text += text.empty() ? "" : ";";
        text += record;
    };

    // The pages shown since the start, the most recent first; then those kept from before.
    za::Vector<int> order;
    for (int p = 0; p < pageCount; p++)
    {
        if (ui().visits[p] > 0)
        {
            order.pushBack(p);
        }
    }
    za::stableSort(order.begin(), order.end(), [](int a, int b) {
        return ui().visits[a] > ui().visits[b];
    }); // (stable: ties in the order std::sort gave a few)
    for (const int p : order)
    {
        add(p, ui().leftAnchors[p]);
    }
    order.clear();
    for (int p = 0; p < pageCount; p++)
    {
        if (ui().visits[p] == 0 && savedAnchors[p].valid)
        {
            order.pushBack(p);
        }
    }
    za::quickSort(order.begin(), order.end(), [](int a, int b) { return savedRank[a] < savedRank[b]; });
    for (const int p : order)
    {
        add(p, savedAnchors[p]);
    }

    if (text != vr_menu_positions.string)
    {
        Cvar_SetQuick(&vr_menu_positions, text.cStr());
    }
}
} // namespace


extern "C" void VR_Menu_Draw()
{
    syncPresets();                  // (Comfort, Handedness: the choice the settings match now)
    gorepresets::sync();            // (Gore: likewise)
    gameplaypresets::syncClassic(); // (vr_classic_quake: whether the three presets match Classic Quake)
    if (ui().page == pageIndex(pageSearch))
    {
        drawSearch();
        drawDropDown();
        return;
    }
    if (ui().page == pageIndex(pageConsole))
    {
        drawConsolePage();
        return;
    }
    if (ui().page == pageIndex(pageMaps))
    {
        drawMapsPage();
        return;
    }
    const auto& list   = items(ui().page);
    int&        cursor = ui().cursors[ui().page];
    int&        scroll = ui().scrolls[ui().page];

    // A row the filter panel leaves out selected (a menu path, Search, menu_vr <page> <row>): kept shown.
    if (filterKeepCursor(list, cursor))
    {
        (void)items(ui().page); // (the rows marked again)
    }
    // A setting selected in a folded section (a menu path, Search, menu_vr <page> <row>): its section unfolds.
    if (cursor < static_cast<int>(list.size()) && list[cursor].folded && list[cursor].kind != Item::Header)
    {
        if (const int h = headerOf(list, cursor); h >= 0)
        {
            setFolded(ui().page, list[h].label, false);
            (void)items(ui().page); // (the rows marked again)
        }
    }
    if (!worldPanelShown())
    {
        stepFolds(ui().page, list); // (a world panel's sections never fold: the menu's animation of its page left be)
    }

    if (!Key_Seat()->down[K_MOUSE1])
    {
        ui().sliderGrab = ui().scrollGrab = false;
    }

    const Layout l    = layout();
    const char*  name = pages[ui().page].title;
#ifndef QVR_RELEASE
    if (const char* submenu = tunablesTitle(ui().page))
    {
        name = submenu; // (a Tunables submenu: the one shown)
    }
#endif
    char refused[48];
    bool drawName = pageTitleDrawn(); // (under the breadcrumb trail: its last crumb names the page, menunav4)
    if (refusedNoteShown())
    {
        // A page for one panel at a time refused here (showPage): said a moment in its title's place, under the
        // breadcrumb trail, the rows moved down under it (layout; menulayout4: it was over the first row).
        q_snprintf(refused, sizeof(refused), "%.22s: in panel %d", pageShownTitle(ui().refusedPage), ui().refusedBy + 1);
        name     = refused;
        drawName = true;
    }
    if (drawName)
    {
        if (worldPanelShown())
        {
            // Centred on the panel's rows (worldCentreX), at its own size; part of the panel's fit (noteWorldRow).
            const int dim = pageNameDim();
            const int len = static_cast<int>(ZA_STRLEN(name));
            const int x   = static_cast<int>(za::round(worldCentreX - static_cast<float>(dim * len) * 0.5f));
            const int y   = pageTitleTop(l.top);
            M_PrintWhiteEx(x, y, dim, name);
            WorldName& wn = worldNames[currentMenu - menu::worldInstance];
            wn.set        = true;
            wn.box[0]     = static_cast<float>(x);
            wn.box[1]     = static_cast<float>(y);
            wn.box[2]     = static_cast<float>(dim);
            wn.box[3]     = static_cast<float>(pageTitleBottom(l.top));
            noteWorldRow(static_cast<float>(x - 4),
                         static_cast<float>(x + dim * len + 4),
                         static_cast<float>(y),
                         static_cast<float>(y + dim),
                         true);
        }
        else
        {
            M_PrintWhite((320 - 8 * static_cast<int>(ZA_STRLEN(name))) / 2, pageTitleTop(l.top), name);
        }
    }

    const int n = static_cast<int>(list.size());
    if (ui().flashCentre && ui().flashPage == ui().page)
    {
        // A Search result's row centred (its section unfolding: again each frame until the row is fully open).
        if (cursor == ui().flashRow && cursor < n)
        {
            scroll           = scrollCentring(list, cursor);
            ui().flashCentre = rowOpen(list, cursor) < 1.f;
        }
        else
        {
            ui().flashCentre = false;
        }
    }
    if (cursor < scroll)
    {
        scroll = cursor > 0 && list[cursor - 1].kind == Item::Header ? cursor - 1 : cursor;
    }
    if (cursor < n && cursor >= scroll + rowsFrom(list, scroll))
    {
        scroll = scrollShowing(list, cursor);
    }
    scroll         = CLAMP(0, scroll, maxScroll(list));
    const int rows = visibleRows(list);

    // Where the page is, to keep (on a change only: no strings built every frame).
    int& notedPage   = ui().notedPlace.page;
    int& notedCursor = ui().notedPlace.cursor;
    int& notedScroll = ui().notedPlace.scroll;
    int& notedBuild  = ui().notedPlace.build;
    if (ui().page != notedPage || cursor != notedCursor || scroll != notedScroll || builds[ui().page] != notedBuild)
    {
        notedPage   = ui().page;
        notedCursor = cursor;
        notedScroll = scroll;
        notedBuild  = builds[ui().page];
        noteLeft(ui().page, list);
    }

    // While the sticks' selection is on the corner's buttons, no row is selected (nor its help shown).
    const bool rowSelected = !VR_MenuSideFocus();
    // Smooth scrolling (scrollLag): while the rows slide, those coming in drawn too, the list's part clipped.
    const int lag   = scrollLag(n,
                                scroll,
                                listSpace(list),
                                [&](int first, int last)
    {
        int d = 0;
        for (int k = first; k < last; ++k)
            d += rowGap(list, k) + rowHeight(list, k);
        return d;
    });
    int       first = scroll, end = q_min(n, scroll + rows);
    for (int y = 0; lag > 0 && first > 0 && y < lag;)
    {
        first--;
        y += rowGap(list, first) + rowHeight(list, first);
    }
    for (int y = 0; lag < 0 && end < n && y < -lag; end++)
    {
        y += rowGap(list, end) + rowHeight(list, end);
    }
    if (lag != 0)
    {
        Draw_SetClipRect(glcanvas.left,
                         static_cast<float>(l.listTop - 1),
                         glcanvas.right - glcanvas.left,
                         static_cast<float>(listSpace(list) + 2));
    }
    for (int i = first; i < end; i++)
    {
        if (list[i].hidden || (list[i].kind != Item::Header && rowHeight(list, i) <= 0))
        {
            continue; // (folded, or left out by the filter panel)
        }
        const int y = l.listTop + rowTopFrom(list, scroll, i) + lag;
        if (i == ui().flashRow && ui().flashPage == ui().page)
        {
            drawFlash(list, i, y);
        }
        drawItem(list[i], y, rowOpen(list, i), rowSelected && i - list[i].partOf == cursor);
    }
    if (lag != 0)
    {
        Draw_ResetClipping();
    }

    if (int y, height; scrollbar(list, y, height))
    {
        ui().scrollbarX = scrollbarSpot(); // (the column's right edge: menulayout4)
        // Hovered (the laser or the mouse in its column, as a click takes it) or dragged: it looks so (VR_MenuDrawTextBox).
        const int trackBottom = l.listTop + 8 * trackRows(list);
        VR_MenuScrollbarState(ui().scrollGrab ? 2 : scrollbarHovered(list) ? 1 : 0, l.listTop, trackBottom);
        M_DrawTextBox(ui().scrollbarX - 4, l.listTop + y - 4, 0, height - 1);
    }

    if (const char* target = qvr::voicenotes::menuNoteTarget())
    {
        // A menu note recording: the status line in the help box's place -- what is being recorded, the ways to stop
        // it, and the recorder's own save at 3:00 (the menu is inert meanwhile, VR_Menu_Key).
        drawHelp(
            va("Recording note: %s. Enter, a click or the trigger stops it (Esc too, then goes back); a note saves on "
               "its own at 3:00.",
               target));
    }
    else if (cursor < n && rowSelected)
    {
        if (list[cursor].helpArg == checklistHelp)
        {
            checklist::hovered(list[cursor].arg >> 8); // (a checklist item under the cursor: a voice note's context)
        }
        const char* help = itemHelp(list[cursor]);
        if (help && !menu::barePage())
        {
            drawHelp(help);
        }
    }

    drawFilterPanel(); // right of the scrollbar (vr_menu_filter.inc)
    drawDropDown();    // over the rows, the help and the filter panel
    drawColourPop();   // over everything (vr_menu_colourpop.inc)

    if (cursor < n && list[cursor].cvar)
    {
        ui().drawnValue = valueOf(list[cursor]);
        ui().drawnFrame = host_framecount;
    }
}

extern "C" void VR_Menu_Key(int key, int repeat)
{
    if (nameEditKey(key))
        return;
    startmode::touched(); // (someone is at the question: its countdown stops)
    // A menu note recording (a row's note icon at developer level): the menu is inert until the note is stopped --
    // Enter, a click or the trigger saves it (the recorder's 180 s cap saves it on its own). Escape (and the other back
    // keys) always work: they save the note too, then go back as ever. An ordinary note (+voicenote, the off hand at
    // the mouth) never holds the menu up (reviewfix).
    if (qvr::voicenotes::menuNoteTarget())
    {
        const bool back = key == K_ESCAPE || key == K_BBUTTON || key == K_MOUSE2 || key == K_MOUSE4;
        if (back || (repeat == 0 && (key == K_ENTER || key == K_KP_ENTER || key == K_MOUSE1 || key == K_ABUTTON)))
        {
            qvr::voicenotes::stopMenuNote();
        }
        if (!back)
        {
            return;
        }
    }
    if (ui().page == pageIndex(pageSearch))
    {
        if (!dropDownKey(key))
            searchKey(key, repeat);
        return;
    }
    if (ui().page == pageIndex(pageConsole))
    {
        consoleKey(key);
        return;
    }
    if (ui().page == pageIndex(pageMaps))
    {
        mapsKey(key);
        return;
    }
    if (keyCapture.on() && keyCapture.world < 0)
    {
        // A key row waits for a key (as the Keys menu's rows do): Escape (or the console key) leaves the row as it was.
        const KeyCapture was = keyCapture;
        keyCapture           = KeyCapture{};
        M_VRKeyCapture(false);
        qvr::menuui::uiSound(qvr::menuui::UiSound::Adjust);
        if (key != K_ESCAPE && key != '`' && key > 0 && key < MAX_KEYS)
        {
            if (was.cvar)
            {
                setKeyRow(was.cvar, key);
                noteEdit(was.cvar);
            }
            else
            {
                bindKeyRow(nullptr, was.command, key);
            }
        }
        return;
    }
    if (colourPopKey(key, repeat != 0))
    {
        return; // (the colour pop-up's: vr_menu_colourpop.inc)
    }
    const auto& list   = items(ui().page);
    const int   cursor = ui().cursors[ui().page];

    if (ui().sliderGrab || ui().scrollGrab)
    {
        if (!Key_Seat()->down[K_MOUSE1] || key == K_ESCAPE || key == K_BBUTTON || key == K_MOUSE2)
        {
            ui().sliderGrab = ui().scrollGrab = false;
        }
        return;
    }

    if (dropDownKey(key))
    {
        return;
    }
    const bool pinKey = favoriteKey(key);
    if ((!pinKey && filterKey(key)) || (key == K_MOUSE1 && VR_MenuSideFocus()))
    {
        return; // (the filter panel's: vr_menu_filter.inc)
    }

    if (!repeat && (key == K_MOUSE1 || pinKey || key == K_DEL))
    {
        const int i = key == K_MOUSE1 ? rowAt(m_mousey) : cursor;
        if (i >= 0 && i < static_cast<int>(list.size()) && list[i].cvar && list[i].label && list[i].kind != Item::Action)
        {
            const auto& item = list[i];
            const int   dim  = item.look == Item::Normal ? 8 : letterSize(item);
            const float mark = midPos - 34.f - dim * static_cast<int>(ZA_STRLEN(item.label));
            if (shortcutAction(item,
                               pinKey || (key == K_MOUSE1 && za::fabs(m_mousex - (midPos - 9.f)) < 4.8f),
                               key == K_DEL || (key == K_MOUSE1 && za::fabs(m_mousex - mark) < 6.f),
                               ui().page))
                return;
        }
    }

    // Developer level: a click or the trigger on a row's note icon records a voice note tagged with this screen and
    // entry (vr_voicenotes), instead of the row's own action. It wins over the header fold and the row's click.
    if (key == K_MOUSE1 || key == K_ABUTTON)
    {
        const int i = rowAt(m_mousey);
        if (i >= 0 && noteIconAt(list, i, m_mousex, m_mousey))
        {
            // The note's title (the status line under the list) and its "menu:" context lines: the page, the section's
            // header when the row sits under one, the row itself, its cvar when it has one, and the row's kind.
            const za::String title = va("%s > %s", pages[ui().page].title, list[i].label ? list[i].label : "?");
            za::String       lines;
            lines += va("menu: %s\n", pages[ui().page].title);
            for (int j = i - 1; j >= 0; j--)
            {
                if (list[j].kind == Item::Header)
                {
                    lines += va("menu section: %s\n", list[j].label ? list[j].label : "?");
                    break;
                }
            }
            lines += va("menu item: %s\n", list[i].label ? list[i].label : "?");
            if (list[i].cvar)
            {
                lines += va("menu cvar: %s\n", list[i].cvar->name);
            }
            const char* kind = "row";
            if (list[i].kind == Item::Header)
            {
                kind = "section";
            }
            else if (list[i].kind == Item::Action && list[i].page >= 0)
            {
                kind = "page";
            }
            lines += va("menu kind: %s\n", kind);
            qvr::voicenotes::startMenuNote(title.cStr(), lines.cStr());
            return;
        }
    }

    // A section's header while sections fold: Enter, a click or the trigger folds or unfolds it; left folds, right
    // unfolds.
    if (cursor < static_cast<int>(list.size()) && list[cursor].kind == Item::Header && foldsOn(ui().page))
    {
        int        barY, barHeight;
        const bool onBar = onScrollColumn(m_mousex) && scrollbar(list, barY, barHeight);
        const bool click = key == K_MOUSE1 && !onBar && rowAt(m_mousey) == cursor;
        if (click || key == K_LEFTARROW || key == K_RIGHTARROW || key == K_ENTER || key == K_KP_ENTER || key == K_ABUTTON)
        {
            const bool fold = key == K_LEFTARROW ? true : key == K_RIGHTARROW ? false : !list[cursor].folded;
            if (fold != list[cursor].folded)
            {
                setFolded(ui().page, list[cursor].label, fold);
                qvr::menuui::uiSound(qvr::menuui::UiSound::Adjust);
            }
            return;
        }
    }

    switch (key)
    {
        case K_ESCAPE:
        case K_BBUTTON:
        case K_MOUSE2:
        case K_MOUSE4:
            goBack();
            break;

        // Up from the first setting, or down from the last: the corner's buttons (where shown), before
        // round to the other end; a held stick stops at the end first, a new push goes on.
        case K_MWHEELUP:
        case K_MWHEELDOWN:
            if (wheelScroll(list, key == K_MWHEELDOWN ? 1 : -1))
            {
                break;
            }
            qvr::menuui::uiSound(qvr::menuui::UiSound::Move); // (the page fits, or vr_menu_wheel_scroll 0: a row)
            moveCursor(list, key == K_MWHEELDOWN ? 1 : -1);
            break;

        case K_UPARROW:
            if (key == K_UPARROW && menuui::toolbarShown() && cursor == firstSelectable(list))
            {
                if (!repeat)
                {
                    menuui::focusToolbar(-1);
                }
                break;
            }
            qvr::menuui::uiSound(qvr::menuui::UiSound::Move);
            moveCursor(list, -1);
            break;

        case K_DOWNARROW:
            if (key == K_DOWNARROW && menuui::toolbarShown() && cursor == lastSelectable(list))
            {
                if (!repeat)
                {
                    menuui::focusToolbar(1);
                }
                break;
            }
            qvr::menuui::uiSound(qvr::menuui::UiSound::Move);
            moveCursor(list, 1);
            break;

        case K_BACKSPACE:
        case K_DEL:
        case K_YBUTTON:
            if (list[cursor].kind == Item::Key && list[cursor].cvar && !lockedItem(list[cursor])) // (a bind row: none)
            {
                if (list[cursor].cvar->string[0])
                    noteEdit(list[cursor].cvar);
                Cvar_SetQuick(list[cursor].cvar, "");
                qvr::menuui::uiSound(qvr::menuui::UiSound::Adjust);
            }
            break;

        case K_LEFTARROW:
        case K_RIGHTARROW:
            if (list[cursor].buttonPress)
            {
                // A button row: left and right pick its button.
                const int b = CLAMP(0, ui().button + (key == K_RIGHTARROW ? 1 : -1), list[cursor].buttons - 1);
                if (b != ui().button)
                {
                    ui().button = b;
                    qvr::menuui::uiSound(qvr::menuui::UiSound::Move);
                }
                break;
            }
            if (list[cursor].kind == Item::Slider && colourRowOf(list[cursor].cvar))
            {
                break; // (a colour's row: its settings are the pop-up's, Enter / A or a click)
            }
            change(list[cursor], key == K_RIGHTARROW ? 1 : -1, repeat);
            break;

        case K_MOUSE1:
            // On the scrollbar: it is dragged.
            if (int y, height; onScrollColumn(m_mousex) && scrollbar(list, y, height))
            {
                ui().scrollGrab = true;
                scrollTo(m_mousey);
                break;
            }
            // On the selected row (the one under the mouse): a slider is set there and dragged.
            if (rowAt(m_mousey) != cursor)
            {
                break;
            }
            if (list[cursor].toggles > 0 && list[cursor].togglePress && m_mousex >= 0 &&
                m_mousex < list[cursor].toggles * menuToggleWidth)
            {
                // A toggle left of the label (Item::toggles): pressed.
                qvr::menuui::uiSound(qvr::menuui::UiSound::Adjust);
                list[cursor].togglePress(list[cursor].arg, static_cast<int>(m_mousex) / menuToggleWidth);
                break;
            }
            if (list[cursor].kind == Item::Slider && colourRowOf(list[cursor].cvar))
            {
                if (!lockedItem(list[cursor]))
                {
                    openColourPop(list[cursor], &list, ui().page); // (a colour's row, anywhere on it: its pop-up)
                }
                break;
            }
            if (list[cursor].kind == Item::Slider)
            {
                if (m_mousex >= midPos - 12 && m_mousex <= midPos + 84)
                {
                    // A value past an end, its thumb at that end: a click on the thumb keeps it (a drag
                    // sets it, along the bar).
                    const Item& item = list[cursor];
                    const int past = item.negativeLabel && item.cvar->value < 0.f ? 0 : pastEnd(item, item.cvar->value);
                    const float thumb = midPos + 4.f + (past > 0 ? 72.f : 0.f);
                    grabSlider(item, cursor);
                    if (past && za::fabs(m_mousex - thumb) <= 6.f)
                    {
                        ui().sliderGrabHold = m_mousex;
                    }
                    else
                    {
                        setSliderAt(item, m_mousex);
                    }
                    qvr::menuui::uiSound(qvr::menuui::UiSound::Adjust);
                }
                break;
            }
            if (classicBar(list[cursor]) && m_mousex >= midPos - 12 && m_mousex <= midPos + 84)
            {
                // Ironwail's bar (Mouse Speed, Field Of View, Menu and HUD Scale...): set where clicked, then dragged
                grabSlider(list[cursor], cursor);
                setSliderAt(list[cursor], m_mousex);
                qvr::menuui::uiSound(qvr::menuui::UiSound::Adjust);
                break;
            }
            if (iconRowOn(list[cursor]))
            {
                (void)iconRowClick(list, cursor, m_mousex, m_mousey); // (the picture under it picked; between them nothing)
                break;
            }
            if (opensDropDown(list[cursor]))
            {
                openDropDown(list[cursor], cursor);
                break;
            }
            if (list[cursor].buttonPress)
            {
                // An item with a button row: a click on one of its buttons presses it; on its text, nothing.
                const int raw = rowAtRaw(m_mousey);
                if (raw < 0 || list[raw].buttons <= 0 || list[raw].partOf <= 0)
                {
                    break;
                }
                ui().button = buttonAt(list[raw], m_mousex);
            }
            change(list[cursor], 1);
            break;

        case K_ENTER:
        case K_KP_ENTER:
        case K_ABUTTON:
            if (opensDropDown(list[cursor]))
            {
                openDropDown(list[cursor], cursor);
            }
            else if (list[cursor].kind == Item::Slider && colourRowOf(list[cursor].cvar) && !lockedItem(list[cursor]))
            {
                openColourPop(list[cursor], &list, ui().page); // (a colour row: its pop-up)
            }
            else if (list[cursor].toggles > 0 && list[cursor].togglePress)
            {
                qvr::menuui::uiSound(qvr::menuui::UiSound::Adjust); // (a row with toggles: Enter / A its last one)
                list[cursor].togglePress(list[cursor].arg, list[cursor].toggles - 1);
            }
            else if (list[cursor].kind != Item::Slider)
            {
                change(list[cursor], 1);
            }
            break;

        default:
            break;
    }
}

// The mouse (or the laser pointer) over the list selects the row under it, and drags a grabbed
// slider.
extern "C" void VR_Menu_Char(int key)
{
    if (NameEdit& field = ui().nameEdit; field.var)
    {
        if (key >= 32 && key < 127)
            textedit::typeChar(field.text, field.edit, NameEdit::limit, key);
        return;
    }
    if (Key_Seat()->down[K_CTRL] && (key == 'f' || key == 'F'))
        return;
    if (!ui().dropDown.open && ui().page == pageIndex(pageSearch) && key >= 32 && key < 127)
    {
        typeInSearch(static_cast<char>(key));
    }
    if (ui().page == pageIndex(pageConsole) && key >= 32 && key < 127)
    {
        typeInConsole(static_cast<char>(key));
    }
    if (ui().page == pageIndex(pageMaps) && key >= 32 && key < 127)
    {
        mapsTypeIn(static_cast<char>(key));
    }
    if (key >= 32 && key < 127 && filterActive())
    {
        filterType(static_cast<char>(key)); // (the filter panel's box)
    }
}

extern "C" int VR_Menu_TextEntry()
{
    if (ui().nameEdit.var)
        return TEXTMODE_ON;
    const bool filter = filterActive();
    return ui().page == pageIndex(pageSearch) || ui().page == pageIndex(pageConsole) ||
                   ui().page == pageIndex(pageMaps) || filter
               ? TEXTMODE_NOPOPUP
               : TEXTMODE_OFF; // (the page's own keyboard)
}

extern "C" void VR_Menu_Mousemove(float cx, float cy)
{
    if (NameEdit& field = ui().nameEdit; field.var && Key_Seat()->down[K_MOUSE1])
    {
        textedit::mouseMove(field.text, field.edit, NameEdit::limit, cx);
        return;
    }
    if (ui().page == pageIndex(pageSearch))
    {
        if (!dropDownMousemove(cx, cy))
            searchMouse(cx, cy);
        return;
    }
    if (ui().page == pageIndex(pageConsole))
    {
        consoleMouse(cx); // (no buttons: typed with the floating keyboard; a drag on the line selects)
        return;
    }
    if (ui().page == pageIndex(pageMaps))
    {
        mapsMouse(cx, cy);
        return;
    }
    if (colourPopMousemove(cx, cy) || dropDownMousemove(cx, cy))
    {
        return;
    }

    startmode::pointer(cx, cy); // (a mouse moved at the start's question: its countdown stops)
    const auto& list   = items(ui().page);
    int&        cursor = ui().cursors[ui().page];

    if (ui().sliderGrab || ui().scrollGrab)
    {
        if (!Key_Seat()->down[K_MOUSE1])
        {
            ui().sliderGrab = ui().scrollGrab = false;
            return;
        }
        if (ui().scrollGrab)
        {
            scrollTo(cy);
        }
        else if (const Item* grabbed = grabbedSlider(list, cursor); !grabbed)
        {
            return; // (the row grabbed gone or changed: the grab let go, the mouse moves on as usual from the next move)
        }
        else if (ui().sliderGrabHold < 0.f || za::fabs(cx - ui().sliderGrabHold) >= 4.f)
        {
            ui().sliderGrabHold = -1.f;
            setSliderAt(*grabbed, cx);
        }
        return;
    }

    if (filterMouse(cx, cy) || VR_MenuSideFocus())
    {
        return; // (over the filter panel: its part lit, the rows left alone)
    }

    iconRowMouse(list, cx, cy); // (over an icon picker: the picture under it outlined)

    // Over a button row: the button under it picked.
    if (const int raw = rowAtRaw(cy);
        raw >= 0 && list[raw].buttons > 0 && list[raw].partOf > 0 && buttonAt(list[raw], cx) != ui().button)
    {
        ui().button = buttonAt(list[raw], cx);
        if (ui_mouse_sound.value)
        {
            qvr::menuui::uiSound(qvr::menuui::UiSound::Move);
        }
    }

    const int i = rowAt(cy);
    if (i < 0 || !navigable(list[i]) || i == cursor)
    {
        return;
    }
    cursor = i;
    if (ui_mouse_sound.value)
    {
        qvr::menuui::uiSound(qvr::menuui::UiSound::Move);
    }
}
