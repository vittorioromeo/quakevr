// vr_setup.cpp -- see vr_setup.hpp.

#include "cvar_type.h"
#include "keys_seat.h"
#include "vr_menuui.hpp"
#include "vr_setup.hpp"
#include "vr_bodycal.hpp"
#include "vr_caldemo.hpp"
#include "vr_ctrlicons.hpp"
#include "vr_floorcal.hpp"
#include "vr_config.hpp"
#include "cvars/vr_cvars_misc_a.hpp"
#include "cvars/vr_cvars_misc_b.hpp"
#include "cvars/vr_cvars_misc_h.hpp"
#include "cvars/vr_cvars_misc_s.hpp"
#include "cvars/vr_cvars_misc_t.hpp"
#include "cvars/vr_cvars_misc_v.hpp"
#include <glm/vec3.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>
#include "q_items.h"
#include "strl_fn.h"
#include "common.h"
#include "cvar.h"
#include "cmd.h"
#include "progs.h"
#include "server.h"
#include "console.h"
#include "client.h"
#include "gl_model.h"
#include "keys.h"
#include "menu.h"
#include "host.h"
#include "vr_backend.hpp"
#include "vr_flatplay.hpp"
#include "vr_gameplaypresets.hpp"
#include "vr_hands.hpp"
#include "vr_holstersetup.hpp"
#include "vr_input.hpp"
#include "vr_main.hpp"
#include "vr_mem.hpp"
#include "vr_menu.hpp"
#include "vr_panel.hpp"
#include "vr_progs.hpp"
#include "vr_still.hpp"
#include "vr_text3d.hpp"
#include "vr_units.hpp"
#include "vr_geom.hpp"

#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strcspn.hpp"
#include "Zancle/Base/Strlen.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Ceil.hpp"
#include "Zancle/Math/Exp.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Remainder.hpp"
#include "Zancle/String/String.hpp"
#include "Zancle/String/StringView.hpp"
#include "vr_api_content.h"


namespace qvr::setup
{
namespace
{

// ---------------------------------------------------------------------------------------------------------------------
// The wall buttons' settings: each button steps its setting to the next preset (after the last, the first).

struct Preset
{
    float       value;
    const char* name;
};

struct Option
{
    const char* key{};   // vr_setup_option <key>
    const char* label{}; // in the message
    const char* cvar{};
    Preset      presets[4]{};
    int         count{};
    // The headset's only (the controllers' turning, sticks and grip, the wrist gadget, the worn flashlight's side, the
    // standing or seated body, the world's scale): nothing on the flat screen reads it. In flatscreen play its button
    // changes nothing and its screen says "VR only", greyed (option_f, drawOptionScreens; his ask 2026-11-25).
    bool vrOnly{false};
};

constexpr Option options[] = {
    // clang-format off
    {"turning", "Turning", "vr_snap_turn", {{0.f, "Smooth"}, {30.f, "Snap 30"}, {45.f, "Snap 45"}, {90.f, "Snap 90"}}, 4, true},
    {"turnspeed", "Smooth Turn Speed", "vr_turn_speed", {{2.f, "Slow"}, {3.25f, "Normal"}, {5.f, "Fast"}}, 3, true},
    {"movedir", "Move Towards", "vr_movement_mode", {{1.f, "Head"}, {0.f, "Hand"}}, 2, true},
    {"sticks", "Swap Stick Functions", "vr_stick_swap", {{0.f, "Left moves"}, {1.f, "Right moves"}}, 2, true},
    {"run", "Default Speed", "cl_alwaysrun", {{1.f, "Run"}, {0.f, "Walk"}}, 2},
    {"teleport", "Teleport", "vr_teleport_enabled", {{0.f, "Off"}, {1.f, "Bound Button"}, {2.f, "Smooth + Teleport"}}, 3, true},
    {"grip", "Weapon Grip", "vr_weapon_grip_mode", {{0.f, "Hold"}, {1.f, "Sticky"}}, 2, true},
    {"gadget", "Wrist Gadget Arm", "vr_gadget_arm", {{0.f, "Left"}, {1.f, "Right"}}, 2, true},
    {"torch", "Flashlight Side", "vr_flashlight_side", {{0.f, "Left"}, {1.f, "Right"}}, 2, true},
    {"position", "Position", "vr_bodycal_seated", {{0.f, "Standing"}, {1.f, "Seated"}}, 2, true},
    {"scale", "World Scale", "vr_world_scale", {{1.f, "1.00: world larger"}, {1.2f, "1.20: normal"}, {1.5f, "1.50: world smaller"}}, 3, true},
    {"body", "Body", "vr_body_mode", {{0.f, "Off"}, {2.f, "Torso and Arms"}, {3.f, "Full Body"}}, 3},
    {"hud", "HUD", "vr_hud_mode", {{1.f, "Wrist Gadget"}, {0.f, "Status Bar"}}, 2, true},
    {"crosshair", "Crosshair", "vr_crosshair", {{0.f, "Off"}, {1.f, "Dot"}, {2.f, "Laser"}, {3.f, "Soft Laser"}}, 4},
    {"swim", "Swimming", "vr_swim", {{1.f, "Immersive"}, {0.f, "Vanilla"}}, 2},
    // clang-format on
    // vrstart's settings pavilion (archive/ROUND21.md, "vrstart"): the old hub's raw-cvar buttons, with their screens now
    {"holsters", "Weapon Mode", "vr_holster_mode", {{0.f, "Immersive"}, {1.f, "Quick Slots"}}, 2},
    {"reload", "Reloading", "vr_reload_mode", {{3.f, "Immersive"}, {2.f, "Hip Holsters"}, {1.f, "All Holsters"}, {0.f, "Off"}}, 4},
    {"twohand", "Two-Handed Aim", "vr_2h_mode", {{2.f, "Virtual Stock"}, {1.f, "Basic"}, {0.f, "Off"}}, 3},
    {"tips", "Tips", "vr_tips", {{1.f, "Floating Screens"}, {2.f, "Wrist Gadget"}, {0.f, "Off"}}, 3},
    // Classic Quake (vr_gameplaypresets.cpp): Graphics Off, Gore Minimal, Gameplay Classic; pressed again, the three
    // presets' My Settings back. vr_classic_quake shows whether the settings match it (syncOption, before each read).
    {"classic", "Classic Quake", "vr_classic_quake", {{1.f, "On"}, {0.f, "Off: your settings"}}, 2},
};

// The headset-only settings' screens drawn greyed last frame (flatscreen play: drawOptionScreens), for vr_setup_option list.
int greyedScreensDrawn = 0; // seat-shared: a diagnostic count (vr_setup_option list)

// The option's cvar as the settings are now (Classic Quake's is a state of three presets, not a saved setting).
void syncOption(const Option& o)
{
    if (!ZA_STRCMP(o.key, "classic"))
    {
        gameplaypresets::syncClassic();
    }
}

[[nodiscard]] const Option* findOption(const char* key)
{
    for (const Option& o : options)
    {
        if (!q_strcasecmp(o.key, key))
        {
            return &o;
        }
    }
    return nullptr;
}

// The preset the setting is on (-1: none of them, a value set elsewhere).
[[nodiscard]] int currentPreset(const Option& o, const cvar_t& var)
{
    for (int i = 0; i < o.count; i++)
    {
        if (za::fabs(var.value - o.presets[i].value) < 0.001f)
        {
            return i;
        }
    }
    return -1;
}

void option_f()
{
    if (Cmd_Argc() < 2 || !q_strcasecmp(Cmd_Argv(1), "list"))
    {
        Con_Printf(
            "vr_setup_option <key> [preset]: steps a setting to its next preset (or to preset 0..n-1), prints it and "
            "saves the config (the calibration room's buttons)\n");
        for (const Option& o : options)
        {
            syncOption(o);
            const cvar_t* var = Cvar_FindVar(o.cvar);
            const int     at  = var ? currentPreset(o, *var) : -1;
            Con_Printf("  %-10s %s (%s %s): %s%s\n",
                       o.key,
                       o.label,
                       o.cvar,
                       var ? var->string : "?",
                       at >= 0 ? o.presets[at].name : "custom",
                       o.vrOnly ? " [VR only]" : "");
        }
        Con_Printf("vr_setup_option: flatscreen play %d, VR-only screens greyed last frame %d\n",
                   flatplay::active() ? 1 : 0,
                   greyedScreensDrawn);
        return;
    }
    const Option* o   = findOption(Cmd_Argv(1));
    cvar_t*       var = o ? Cvar_FindVar(o->cvar) : nullptr;
    if (!o || !var)
    {
        Con_Printf("vr_setup_option: no setting \"%s\" (vr_setup_option list)\n", Cmd_Argv(1));
        return;
    }
    if (o->vrOnly && flatplay::active())
    {
        Con_Printf("%s: VR only, no effect on the flat screen (unchanged: %s)\n", o->label, var->string);
        return;
    }
    syncOption(*o);
    const int at   = currentPreset(*o, *var);
    const int next = Cmd_Argc() > 2 ? CLAMP(0, Q_atoi(Cmd_Argv(2)), o->count - 1) : (at + 1) % o->count;
    Cvar_SetValueQuick(var, o->presets[next].value);
    Con_Printf("%s: %s\n", o->label, o->presets[next].name);
    saveConfigNow();
}

// The edicts whose targetname starts "vr_" (the setting, campaign and Continue buttons drawOptionScreens labels),
// listed again every half second or when the map or the edict count changes: every frame's walk of every edict's
// targetname cost 0.1-0.2 ms a frame in Arcane Dimensions' big maps (4000 edicts, thousands of targetnames). A button
// given such a name later shows its screen within half a second.
struct OptionScreenList
{
    const qmodel_t* world{nullptr};
    int             numEdicts{-1};
    double          nextScan{0.0};
    za::Vector<int> nums;
};
OptionScreenList optionScreens;

[[nodiscard]] bool vrTargetName(const edict_t* e)
{
    if (e->free || !e->v.targetname)
    {
        return false;
    }
    const char* t = PR_GetString(e->v.targetname);
    return (t[0] == 'v' || t[0] == 'V') && (t[1] == 'r' || t[1] == 'R') && t[2] == '_';
}

void listOptionScreens()
{
    OptionScreenList& l = optionScreens;
    if (l.world == sv.worldmodel && l.numEdicts == qcvm->num_edicts && realtime < l.nextScan)
    {
        return;
    }
    l.world     = sv.worldmodel;
    l.numEdicts = qcvm->num_edicts;
    l.nextScan  = realtime + 0.5;
    l.nums.clear();
    for (int i = 1; i < qcvm->num_edicts; i++)
    {
        if (vrTargetName(EDICT_NUM(i)))
        {
            l.nums.pushBack(i);
        }
    }
}

// The value screen above each of the map's setting buttons (the server's edicts: a local game).
void drawOptionScreens()
{
    greyedScreensDrawn = 0;
    if (!sv.active || !sv.worldmodel || cls.state != ca_connected || (!vrActive() && !flatplay::active()))
    {
        return;
    }
    const bool    flat          = flatplay::active();
    int           greyedScreens = 0;
    qcvm_t* const old           = qcvm;
    if (old != &sv.qcvm)
    {
        if (old)
        {
            PR_SwitchQCVM(nullptr);
        }
        PR_SwitchQCVM(&sv.qcvm);
    }
    constexpr const char* prefix       = "vr_setup_option ";
    const za::SizeT       prefixLength = ZA_STRLEN(prefix);
    // The button's label board's top over its top (QC buttons.qc), when it has one: a screen goes above it, 2 clear of
    // it (its half height: 0.3's characters, vr_text3d.cpp's screens), or at least `least` over the button's top.
    const int  labelTopField = qvr::progs::fields().vr_button_label_top;
    const auto overTop       = [&](edict_t* e, float least)
    {
        const eval_t* const v          = labelTopField >= 0 ? GetEdictFieldValue(e, labelTopField) : nullptr;
        constexpr float     screenHalf = 2.4f * 0.5f + 2.4f * 0.375f + 2.4f * 0.3f;
        return v ? za::max(least, v->_float + 2.f + screenHalf) : least;
    };
    // A button's box where it rests (the author, 2026-10-09: the screens rode the press into the wall): its box now,
    // less how far it has moved from its rest place (QC's pos1, where func_button starts: its origin then).
    const int  pos1Field = qvr::progs::fields().pos1;
    const auto restBox   = [&](edict_t* e, glm::vec3& lo, glm::vec3& hi)
    {
        glm::vec3           moved{0.f};
        const eval_t* const p = pos1Field >= 0 ? GetEdictFieldValue(e, pos1Field) : nullptr;
        if (p && !ZA_STRCMP(PR_GetString(e->v.classname), "func_button"))
        {
            moved = geom::vec(e->v.origin) - geom::vec(p->vector);
        }
        lo = geom::vec(e->v.absmin) - moved;
        hi = geom::vec(e->v.absmax) - moved;
    };
    listOptionScreens();
    for (const int i : optionScreens.nums)
    {
        edict_t* e = i < qcvm->num_edicts ? EDICT_NUM(i) : nullptr;
        if (!e || !vrTargetName(e)) // (freed, or named otherwise, since the list was made)
        {
            continue;
        }
        const char* target = PR_GetString(e->v.targetname);
        // A hub's campaign buttons ("vr_activestartpaknameidx <n>; ..."): "SELECTED" over the one chosen (the portal
        // takes you to its start)
        constexpr const char* campaignPrefix = "vr_activestartpaknameidx ";
        const za::SizeT       campaignLength = ZA_STRLEN(campaignPrefix);
        if (!q_strncasecmp(target, campaignPrefix, campaignLength))
        {
            if (Q_atoi(target + campaignLength) == static_cast<int>(qvr::vr_activestartpaknameidx.value))
            {
                glm::vec3 lo, hi;
                restBox(e, lo, hi);
                const glm::vec3 dir{e->v.movedir[0], e->v.movedir[1], e->v.movedir[2]};
                // (in front of the button: a lectern's cap may overhang it)
                const glm::vec3 at3 = 0.5f * (lo + hi) + glm::vec3{0.f, 0.f, 0.5f * (hi.z - lo.z) + overTop(e, 14.f)} -
                                      dir * 8.f;
                text3d::queue("SELECTED",
                              at3,
                              glm::vec3{0.f, glm::degrees(za::atan2(dir.y, dir.x)), 0.f},
                              text3d::Align::Centre,
                              0.3f,
                              true);
            }
            continue;
        }
        // The hub's Continue button ("vr_continue"; QC keeps it only when there is a save to continue): its save, the
        // map, the campaign and when, on a screen above its label (vr_continue.cpp).
        if (!q_strncasecmp(target, "vr_continue", 11) && VR_ContinueAvailable())
        {
            char title[96], detail[96];
            VR_ContinueDescribe(title, sizeof(title), detail, sizeof(detail));
            glm::vec3 lo, hi;
            restBox(e, lo, hi);
            const glm::vec3 dir{e->v.movedir[0], e->v.movedir[1], e->v.movedir[2]};
            // (above the lectern's cap: the button is 18 below its top)
            const glm::vec3 at3 = 0.5f * (lo + hi) + glm::vec3{0.f, 0.f, 0.5f * (hi.z - lo.z) + overTop(e, 24.f)} + dir * 2.f;
            text3d::queue(va("%s\n%s", title, detail),
                          at3,
                          glm::vec3{0.f, glm::degrees(za::atan2(dir.y, dir.x)), 0.f},
                          text3d::Align::Centre,
                          0.3f,
                          true);
            continue;
        }
        if (q_strncasecmp(target, prefix, prefixLength))
        {
            continue;
        }
        char key[32];
        q_strlcpy(key, target + prefixLength, sizeof(key));
        key[ZA_STRCSPN(key, " ;\n")] = 0;
        const Option* o              = findOption(key);
        const cvar_t* var            = o ? Cvar_FindVar(o->cvar) : nullptr;
        if (!var)
        {
            continue;
        }
        syncOption(*o);
        const int at = currentPreset(*o, *var);
        // (A headset-only setting in flatscreen play: greyed, its button does nothing: option_f.)
        const bool  greyed = flat && o->vrOnly;
        const char* text   = greyed ? "VR only" : at >= 0 ? o->presets[at].name : va("custom: %s", var->string);
        // Above the button at rest, just off the panel it is set in (it is pushed along movedir, into the panel): still
        // while it is pressed.
        glm::vec3 lo, hi;
        restBox(e, lo, hi);
        const glm::vec3     dir{e->v.movedir[0], e->v.movedir[1], e->v.movedir[2]};
        const glm::vec3     centre = 0.5f * (lo + hi);
        const glm::vec3     at3    = centre + glm::vec3{0.f, 0.f, 0.5f * (hi.z - lo.z) + overTop(e, 9.f)} + dir * 2.f;
        const float         yaw    = glm::degrees(za::atan2(dir.y, dir.x));
        constexpr glm::vec3 grey{0.4f, 0.4f, 0.4f};
        text3d::queue(text, at3, glm::vec3{0.f, yaw, 0.f}, text3d::Align::Centre, 0.3f, true, greyed ? &grey : nullptr);
        greyedScreens += greyed ? 1 : 0;
    }
    greyedScreensDrawn = greyedScreens;
    if (old != &sv.qcvm)
    {
        PR_SwitchQCVM(nullptr);
        if (old)
        {
            PR_SwitchQCVM(old);
        }
    }
}

// ---------------------------------------------------------------------------------------------------------------------
// The steps

enum class Step
{
    Idle,
    Welcome,    // the welcome, before the steps (a start: not a restart after the menu)
    Floor,      // Floor Calibration running (vr_floorcal.hpp): first, can't be skipped
    Intro,      // a few seconds to stand in place (or set Position to Seated)
    Height,     // standing tall and still
    Body,       // Body Calibration running
    BodyReview, // its page open on a result it didn't trust
    Paused,     // the menu open in the calibration room (on Body Calibration's page): starts over when it closes
    Done,       // the summary
};

constexpr double      welcomeSeconds = 7.0;
constexpr double      introSeconds   = 8.0;
constexpr double      readSeconds    = 3.0;    // a step's instructions before its countdown
constexpr double      stillSeconds   = 1.0;    // the head held this still...
constexpr float       stillMetres    = 0.015f; // ...within this
constexpr double      gotItSeconds   = 1.2;
constexpr double      doneSeconds    = 12.0;
constexpr const char* roomMap        = "vrcalibration";

struct Flow
{
    Step   step{Step::Idle};
    double start{0.0};     // the step's, realtime
    bool   pending{false}; // vr_setup: starts when the room has loaded
    int    roomWorld{-1};  // the room's load the setup last started on by itself (flowFrame: any way into the room)
    int    world{0};
    bool   got{false}; // the step's measurement taken ("got it" shown)
    double gotAt{0.0};
    still::Countdown countdown;
    bool             counted{false};
    glm::vec3        anchor{0.f}; // the head's place since it last moved (tracking metres)
    double           anchorAt{0.0};
    const char*      body{""};          // the summary's line: how the body step ended
    const char*      floor{""};         // ... and the floor step
    bool             floorDone{false};  // the floor step over in this run (a restart after the menu: the intro)
    bool             holdRoom{false};   // vr_poserec has the room: no setup starting there
    bool             heightOnly{false}; // the height step alone (the room's Calibrations panel: vr_calroom height)
    float            ghostYaw{0.f};     // where the head looked as the step began: the height step's ghost stands there
    // vr_setup_debug: the ghost (stickman) from its first frame shown in this run to the summary
    bool ghostSeen{false};
    int  ghostShown{0};
    int  ghostHidden{0}; // frames it wasn't drawn in (but those with the menu open)
    Step traced{Step::Idle};
};
Flow flow;

// The text shown, built each frame (the main thread).
struct SetupScratch
{
    za::String text;
    za::String wrapped; // drawViewText's, its long lines broken
    auto       members()
    {
        return qvr::mem::list(text, wrapped);
    }
};
mem::Scratch<SetupScratch> setupScratch{"setup"};

// `s` in the console font's gold letters.
void appendGold(za::String& out, const char* s)
{
    for (const char* c = s; *c; c++)
    {
        out += static_cast<char>(*c | 0x80);
    }
}

[[nodiscard]] bool seated()
{
    return vr_bodycal_seated.value != 0.f;
}

[[nodiscard]] const char* stepName(Step step)
{
    switch (step)
    {
        case Step::Idle:
            return "idle";
        case Step::Welcome:
            return "welcome";
        case Step::Floor:
            return "floor";
        case Step::Intro:
            return "intro";
        case Step::Height:
            return "height";
        case Step::Body:
            return "body";
        case Step::BodyReview:
            return "body review";
        case Step::Paused:
            return "paused";
        case Step::Done:
            return "done";
    }
    return "?";
}

// Where the room's doorway leads (QC changelevel_touch): the tutorial until it has been started once (a first start's
// way), else the hub.
[[nodiscard]] bool exitToTutorial()
{
    return vr_tutorial_started.value == 0.f;
}

void enter(Step step)
{
    flow.step             = step;
    flow.start            = realtime;
    flow.got              = false;
    flow.counted          = false;
    flow.anchorAt         = realtime;
    flow.anchor           = tracking().head.position;
    const hands::State& s = hands::current();
    flow.ghostYaw         = s.valid ? s.headAngles.y : 0.f;
}

// The calibration room is loaded (a local game in it).
[[nodiscard]] bool inRoom()
{
    return sv.active && !q_strcasecmp(sv.name, roomMap);
}

void stop(const char* why)
{
    if (flow.step == Step::Idle)
    {
        return;
    }
    flow.step       = Step::Idle;
    flow.heightOnly = false;
    if (why)
    {
        qvr::menuui::uiSound(qvr::menuui::UiSound::Adjust);
        Con_Printf("VR Calibration stopped (%s): the main menu's VR Calibration runs it again\n", why);
    }
}

// The menu opened while the setup runs. In the calibration room (calibration only: no buttons) it pauses on Body
// Calibration's page, whose first row is Position (standing or seated), and starts over when the menu closes; elsewhere
// (`vr_setup here`) it stops.
void menuOpened()
{
    if (!inRoom() || flow.heightOnly)
    {
        stop("the menu");
        return;
    }
    flow.step = Step::Paused;
    menu::reopen(menu::bodyCalibrationPage());
    Con_Printf(
        "VR Calibration: paused on Body Calibration's page (Position: standing or seated); it starts over when the "
        "menu closes\n");
}

// The floor step (Floor Calibration, its own panel); if it can't start, the intro.
void startFloor()
{
    enter(Step::Floor);
    if (!floorcal::start(-1, true))
    {
        flow.floorDone = true;
        flow.floor     = "Floor: not measured";
        enter(Step::Intro);
    }
}

// `welcome`: a start (the room loaded, vr_setup here): the welcome first; a restart (the menu closed): the steps (the
// floor's, until it is done).
void begin(bool welcome)
{
    flow.world      = worldGeneration();
    flow.body       = "Body: skipped";
    flow.heightOnly = false;
    if (welcome)
    {
        flow.ghostSeen   = false;
        flow.ghostShown  = 0;
        flow.ghostHidden = 0;
        flow.floorDone   = false;
        flow.floor       = "Floor: not measured";
    }
    if (welcome)
    {
        enter(Step::Welcome);
    }
    else if (!flow.floorDone)
    {
        startFloor();
    }
    else
    {
        enter(Step::Intro);
    }
    Con_Printf(inRoom() ? "VR Calibration: starting (body); the menu button pauses it\n"
                        : "VR Calibration: starting (body); the menu button stops it\n");
}

// The dialog's Set Up Holsters: Holster Setup at once, no menu page reopened after it.
void startHolsterSetup()
{
    (void)holstersetup::start(-1);
}

// The author, 2026-10-22: after calibrating, a dialog asks whether to set up the holsters now (Holster Setup, single
// player only, as it pauses the game). It carries the summary: the summary's text, floating where the dialog shows,
// ends when it opens (flowFrame's Done step).
void askHolsterSetup()
{
    if (!sv.active || svs.maxclients != 1 || cls.demoplayback)
    {
        return;
    }
    za::String text = va("VR Calibration done.\nHeight: eyes at %.2f m.\n",
                         static_cast<double>(vr_height_calibration.value));
    if (inRoom())
    {
        text += exitToTutorial() ? "The glowing doorway behind you\nleads to the tutorial.\n"
                                 : "The glowing doorway behind you\nleads to the VR Hub.\n";
    }
    text += "\nSet up your holsters now?\nDrag and drop them on your body.";
    Con_Printf("VR Calibration: asking to set up the holsters\n");
    M_Confirm(text.cStr(), "Set Up Holsters", "Not Now", 0.f, startHolsterSetup);
}

void finish()
{
    enter(Step::Done);
    qvr::menuui::uiSound(qvr::menuui::UiSound::Talk);
    Con_Printf(!inRoom()          ? "VR Calibration: done.\n"
               : exitToTutorial() ? "VR Calibration: done. The glowing doorway behind you leads to the tutorial.\n"
                                  : "VR Calibration: done. The glowing doorway behind you leads to the VR Hub.\n");
    if (vr_setup_debug.value != 0.f)
    {
        Con_Printf(
            "vr_setup_debug: the stickman %s: shown %d frames, hidden %d since it first showed (menu frames not "
            "counted)\n",
            flow.ghostSeen ? "shown" : "never shown",
            flow.ghostShown,
            flow.ghostHidden);
    }
    saveConfigNow();
    askHolsterSetup();
}

void startBody();

// The intro over. Standing: straight to Body Calibration, whose first pose (Stand Tall) measures the height itself; the
// separate height step asked for the same pose twice. Seated: Body Calibration has no such pose, so the height step.
void afterIntro()
{
    if (seated())
    {
        enter(Step::Height);
        return;
    }
    const hands::State& s = hands::current();
    flow.ghostYaw = s.valid ? s.headAngles.y : flow.ghostYaw; // the intro's ghost stands where the head looks now
    startBody();
}

void startBody()
{
    const float ghostYaw = flow.ghostYaw; // the height step's ghost's: the body step's stands there too
    enter(Step::Body);
    // Tests: a take of raw tracking played alongside, from the calibration's first frame (TESTING.md, "Body calibration").
    if (vr_setup_test_take.string[0])
    {
        Cmd_ExecuteString(va("vr_motion_play \"%s\" watch noplace", vr_setup_test_take.string), src_command);
    }
    if (!bodycal::restart(-1))
    {
        Con_Printf("VR Calibration: Body Calibration couldn't start: skipped\n");
        finish();
        return;
    }
    bodycal::setGhostYaw(ghostYaw);
}

void afterBody()
{
    if (bodycal::phase() == bodycal::Phase::Result && bodycal::trusted())
    {
        bodycal::apply(); // prints and saves
        flow.body = "Body: measured";
        finish();
        return;
    }
    if (bodycal::phase() == bodycal::Phase::Result)
    {
        Con_Printf(
            "VR Calibration: the body's poses didn't agree: its page shows why (redo a pose, Apply or Cancel); "
            "close the menu to go on\n");
        flow.body = "Body: see its page";
        menu::reopen(menu::bodyCalibrationPage());
        enter(Step::BodyReview);
        return;
    }
    za::String path;
    Con_Printf("VR Calibration: the body wasn't measured: run it again later from %s\n",
               menu::pathTo("Body Calibration", path) ? path.cStr() : "the Body Calibration page");
    flow.body = "Body: not measured";
    finish();
}

// The step's text, floating ahead of the eyes (as Body Calibration's), `drop` metres below them.
void drawText(za::StringView text, float drop = 0.18f)
{
    drawViewText(text, drop);
}

void heightFrame(double now, za::String& text)
{
    const TrackingState& t = tracking();
    appendGold(text, "HEIGHT");
    text += "\n";
    text += seated() ? "Sit up straight and look ahead.\nHold still." : "Stand up straight and look ahead.\nHold still.";
    text += "\n\n";
    // The headset off (vr_xr_user_presence): no height read from a headset on a desk; the count starts again once it
    // is back on (from PR #75, by Kasper Olesen).
    if (const Backend* b = backend(); b && !b->userPresent() && !flow.got)
    {
        text += "Put on your headset to calibrate.";
        flow.start = flow.anchorAt = now;
        flow.counted               = false;
        return;
    }
    if (flow.got)
    {
        text += "got it";
        if (now - flow.gotAt >= gotItSeconds && flow.heightOnly)
        {
            flow.step       = Step::Idle; // (the panel's height alone: back to the room)
            flow.heightOnly = false;
            Con_Printf("VR Calibration: height step done\n");
        }
        else if (now - flow.gotAt >= gotItSeconds)
        {
            startBody();
        }
        return;
    }
    if (now - flow.start < readSeconds)
    {
        text += "get ready";
        return;
    }
    if (!flow.counted)
    {
        flow.counted = true;
        flow.countdown.start(now);
    }
    if (!flow.countdown.update(now))
    {
        text += va("%d", flow.countdown.remaining(now));
        return;
    }
    const glm::vec3 head = t.head.position;
    if (!t.head.valid || glm::distance(head, flow.anchor) > stillMetres)
    {
        flow.anchor   = head;
        flow.anchorAt = now;
    }
    const float eyes = head.y;
    if (eyes < 0.5f || eyes > 2.5f)
    {
        text += va("is the headset on? (eyes at %.2f m)", eyes);
        flow.anchorAt = now;
        return;
    }
    text += "hold still";
    if (now - flow.anchorAt < stillSeconds)
    {
        return;
    }
    // Seated, the seated height (vr_seated.hpp: the game stands you up by the standing height less it); the standing
    // height (the body's size) stays.
    Cvar_SetValueQuick(seated() ? &vr_seated_height : &vr_height_calibration, eyes);
    Con_Printf("VR Calibration: height set: your eyes at %.2f m%s\n",
               eyes,
               seated() ? va(" seated (standing: %.2f m, Height in VR Settings)", vr_height_calibration.value) : "");
    if (!seated() && eyes < 1.3f)
    {
        Con_Printf(
            "VR Calibration: that's low for standing. Playing seated? Open the menu: Position (on the page it opens) to "
            "Seated, then close it to start over\n");
    }
    flow.got   = true;
    flow.gotAt = now;
    qvr::menuui::uiSound(qvr::menuui::UiSound::Select);
}

void flowFrame()
{
    if (flow.pending && sv.active && cls.state == ca_connected && cls.signon == SIGNONS && cl.worldmodel &&
        !q_strcasecmp(sv.name, roomMap))
    {
        flow.pending   = false;
        flow.roomWorld = worldGeneration();
        begin(true);
    }
    // The room entered any other way (the hub's VR Calibration button is "map vrcalibration", a changelevel, the
    // console): the room is for calibrating only, so the setup starts there too, once per load of it. A load held by
    // the Pose Data Recorder counts as started (none after it either).
    if (flow.holdRoom && inRoom())
    {
        flow.roomWorld = worldGeneration();
    }
    if (flow.step == Step::Idle && !flow.holdRoom && inRoom() && cls.state == ca_connected && cls.signon == SIGNONS &&
        cl.worldmodel && vrActive() && flow.roomWorld != worldGeneration())
    {
        flow.roomWorld = worldGeneration();
        begin(true);
    }
    if (flow.step == Step::Idle)
    {
        return;
    }
    if (flow.world != worldGeneration() || cls.state != ca_connected || cls.signon != SIGNONS || cl.intermission ||
        !vrActive())
    {
        stop(nullptr);
        return;
    }
    if (cl.stats[STAT_HEALTH] <= 0)
    {
        stop("you died");
        return;
    }
    const double now = realtime;
    if (flow.step == Step::Paused)
    {
        if (key_dest == key_menu)
        {
            return;
        }
        begin(false); // and its first frame now (the stickman with it: no frame without it)
    }
    if (flow.step == Step::BodyReview)
    {
        if (key_dest != key_menu && bodycal::phase() != bodycal::Phase::Capturing)
        {
            finish();
        }
        return;
    }
    if (flow.step == Step::Body)
    {
        if (bodycal::phase() == bodycal::Phase::Capturing)
        {
            return; // its own text and ghost
        }
        if (vr_setup_test_take.string[0])
        {
            Cmd_ExecuteString("vr_motion_play stop", src_command); // the test's take ends with the poses
        }
        if (key_dest == key_menu)
        {
            menuOpened();
            return;
        }
        afterBody();
        return;
    }
    if (flow.step == Step::Floor)
    {
        if (floorcal::active())
        {
            return; // its own panel
        }
        if (key_dest == key_menu || floorcal::lastOutcome() == floorcal::Outcome::Cancelled)
        {
            menuOpened(); // paused: the floor again when the menu closes
            return;
        }
        flow.floorDone = true;
        flow.floor     = floorcal::lastOutcome() == floorcal::Outcome::Measured ? "Floor: measured" : "Floor: skipped";
        enter(Step::Intro);
    }
    if (key_dest == key_menu && flow.step != Step::Done)
    {
        menuOpened();
        return;
    }

    za::String& text = setupScratch.text;
    text.clear();
    if (flow.step == Step::Welcome && now - flow.start >= welcomeSeconds)
    {
        startFloor();
        if (flow.step == Step::Floor)
        {
            return;
        }
    }
    if (flow.step == Step::Welcome)
    {
        // The author, 2026-10-10: the calibration started too abruptly. In the middle of the view, a few seconds.
        appendGold(text, "WELCOME TO QUAKE VR: UNLEASHED!");
        text +=
            "\n\nWe will shortly begin the calibration.\nFirst the floor: hold a {btn:trigger}trigger,\nthen touch the "
            "floor with that controller.\nThen you will be "
            "asked to pose and make\ncertain movements to calibrate your body.";
        drawText(text, 0.f);
        return;
    }
    appendGold(text, "VR CALIBRATION");
    text += "\n";
    switch (flow.step)
    {
        case Step::Intro:
        {
            // Body Calibration's first pose from here on, facing you (the author, 2026-10-10: the stickman, once shown,
            // stays until the end; the menu's restart comes back here): seated, none.
            const hands::State& hs = hands::current();
            if (!seated() && hs.valid)
            {
                bodycal::drawStandingGhost(hs.headAngles.y);
            }
            const int left = static_cast<int>(za::ceil(introSeconds - (now - flow.start)));
            text += seated() ? "Your height, then your body.\n\n" : "Your body, in a few poses.\n\n";
            text += seated() ? "Seated: sit where you will play.\n" : "Stand in the middle of your play space.\n";
            text += inRoom() ? "Playing seated? Open the menu: set\nPosition to Seated, then close it.\n\n" : "\n";
            text += va("starting in %d", za::max(left, 1));
            if (now - flow.start >= introSeconds)
            {
                afterIntro();
            }
            break;
        }
        case Step::Height:
            // Body Calibration's first pose, standing tall, shown from the height step on (the author, 2026-10-10: the
            // ghost appeared only with Body Calibration); seated, no standing figure.
            if (!seated())
            {
                bodycal::drawStandingGhost(flow.ghostYaw);
            }
            heightFrame(now, text);
            break;
        case Step::Done:
        {
            appendGold(text, "DONE");
            // The height as the body step left it (its first pose measures it again).
            text += va("\nHeight: eyes at %.2f m\n%s\n%s\n\n", vr_height_calibration.value, flow.floor, flow.body);
            if (inRoom())
            {
                // Where its doorway leads: the tutorial at a first start (QC changelevel_touch), else the hub.
                text += exitToTutorial() ? "The glowing doorway behind you\nleads to the tutorial."
                                         : "The glowing doorway behind you\nleads to the VR Hub.";
            }
            if (now - flow.start >= doneSeconds || key_dest == key_menu)
            {
                flow.step = Step::Idle;
            }
            break;
        }
        default:
            break;
    }
    if (flow.step != Step::Idle && flow.step != Step::Body)
    {
        text += flow.step == Step::Done ? "" : va("\n\n%s: %s", input::menuButtonName(), inRoom() ? "pause" : "stop");
        drawText(text);
    }
}

// vr_setup_debug: each step's start, and the stickman's frames from its first shown in a run to the summary (printed
// there); 2: every frame (shown or hidden, the step). After flowFrame: bodycal::frame (vr_main.cpp) drew its ghost first.
void traceFrame()
{
    if (flow.step == Step::Idle || flow.step == Step::Done)
    {
        flow.traced = flow.step;
        return;
    }
    const bool shown = bodycal::ghostFrame() == host_framecount;
    const bool menu  = key_dest == key_menu;
    flow.ghostSeen   = flow.ghostSeen || shown;
    if (flow.ghostSeen && !menu)
    {
        (shown ? flow.ghostShown : flow.ghostHidden)++;
    }
    if (vr_setup_debug.value == 0.f)
    {
        flow.traced = flow.step;
        return;
    }
    if (flow.traced != flow.step)
    {
        Con_Printf("vr_setup_debug: %.2f %s (stickman %s)\n", realtime, stepName(flow.step), shown ? "shown" : "hidden");
        flow.traced = flow.step;
    }
    if (vr_setup_debug.value >= 2.f || (flow.ghostSeen && !shown && !menu))
    {
        Con_Printf("vr_setup_debug: frame %d %s stickman %s%s\n",
                   host_framecount,
                   stepName(flow.step),
                   shown ? "shown" : "HIDDEN",
                   menu ? " (menu)" : "");
    }
}

// vr_setup: the calibration room, a new game in it, the setup starting there; vr_setup here: the setup in this map now.
void setup_f()
{
    if (Cmd_Argc() > 1 && !q_strcasecmp(Cmd_Argv(1), "here"))
    {
        if (cls.state != ca_connected || !sv.active)
        {
            Con_Printf("vr_setup here: in a game\n");
            return;
        }
        if (bodycal::phase() == bodycal::Phase::Capturing)
        {
            return;
        }
        begin(true);
        return;
    }
    stop(nullptr);
    flow.pending = true;
    // Next, before anything else queued (a test script's next commands).
    Cbuf_InsertText(va("disconnect\nmaxplayers 1\ndeathmatch 0\ncoop 0\nmap %s\n", roomMap));
}

void skip_f()
{
    switch (flow.step)
    {
        case Step::Welcome:
            startFloor();
            break;
        case Step::Floor:
            floorcal::skip(); // (a console command, for tests: the players' step can't be skipped)
            break;
        case Step::Intro:
            afterIntro();
            break;
        case Step::Height:
            startBody();
            break;
        case Step::Body:
            bodycal::stop(); // its result, if any, is left to its page
            finish();
            break;
        case Step::BodyReview:
            finish();
            break;
        case Step::Paused:
            begin(false);
            break;
        case Step::Done:
            flow.step = Step::Idle;
            break;
        default:
            Con_Printf("vr_setup_skip: the setup isn't running\n");
            break;
    }
}

void stop_f()
{
    stop("vr_setup_stop");
}

// vr_calroom <setup | height | floor | body | hands | holsters>: the calibration room's Calibrations panel's buttons
// (calibpanels, his VR note 2026-12-04: "quick access to the height setup, the hand calibration and so on, as a world
// UI menu"; vr_menu_settings.inc pageCalRoomActions). Each starts what the menus (or the room's own setup) start:
// setup, the whole room's calibration from its welcome; height, the setup's height step alone (get ready, a countdown,
// hold still; seated: the seated height); floor, Floor Calibration; body, Body Calibration (its page reopened with the
// result to Apply, as the menu's Start); hands, the menu at Hand/Gun Calibration; holsters, Holster Setup. The room's
// setup running (its welcome, intro, a height step, its summary) stops first: the panel's choice wins. A pose being
// taken, a floor being measured or Holster Setup open: refused (the menu button ends them).
void calroom_f()
{
    const char* what = Cmd_Argc() > 1 ? Cmd_Argv(1) : "";
    if (cls.state != ca_connected || !sv.active || !vrActive())
    {
        Con_Printf("vr_calroom: in a game, with the headset\n");
        return;
    }
    if (bodycal::phase() == bodycal::Phase::Capturing || floorcal::active() || holstersetup::active())
    {
        Con_Printf("vr_calroom: a calibration is running: finish it first (the menu button stops it)\n");
        return;
    }
    const bool known = !q_strcasecmp(what, "setup") || !q_strcasecmp(what, "height") || !q_strcasecmp(what, "floor") ||
                       !q_strcasecmp(what, "body") || !q_strcasecmp(what, "hands") || !q_strcasecmp(what, "holsters");
    if (!known)
    {
        Con_Printf("vr_calroom <setup | height | floor | body | hands | holsters>\n");
        return;
    }
    if (flow.step != Step::Idle)
    {
        flow.step       = Step::Idle; // (quietly: the panel's choice follows)
        flow.heightOnly = false;
    }
    Con_Printf("vr_calroom: %s\n", what);
    if (!q_strcasecmp(what, "setup"))
    {
        begin(true);
    }
    else if (!q_strcasecmp(what, "height"))
    {
        flow.world = worldGeneration();
        enter(Step::Height);
        flow.heightOnly = true;
    }
    else if (!q_strcasecmp(what, "floor"))
    {
        (void)floorcal::start(-1, false);
    }
    else if (!q_strcasecmp(what, "body"))
    {
        (void)bodycal::start(menu::bodyCalibrationPage());
    }
    else if (!q_strcasecmp(what, "hands"))
    {
        menu::reopen(menu::pageByTitle("Hand/Gun Calibration"));
    }
    else
    {
        (void)holstersetup::start(-1);
    }
}

} // namespace

namespace
{

// The view's text: its characters' size (text3d units of 8 a character: 0.42 units, about 0.85 degrees each at 0.9 m
// ahead with World Scale 1.2) and its longest line (about 37 degrees across; a longer one is broken at its last space
// before that). The author, 2026-10-10: "increase the size ... by roughly 15-20%" (0.045 before: 18% larger now).
constexpr float     viewTextScale   = 0.053f;
constexpr za::SizeT viewTextColumns = 44;
constexpr za::SizeT noSpace         = ~za::SizeT{0}; // (wrapLines: no space in the line yet)

// `text` into `out`, each line longer than `columns` broken at its last space (a plain or a gold one) at or before
// it (a word longer than that: where it reaches it).
void wrapLines(za::StringView text, za::SizeT columns, za::String& out)
{
    out.clear();
    za::SizeT lineStart = 0; // in out
    za::SizeT lastSpace = noSpace;
    // (ctrlicons: a control's icon token kept whole, as wide as its icon is drawn)
    const auto lineWidth = [&out, &lineStart] { return ctrlicons::width(za::StringView{out}.substrByPosLen(lineStart)); };
    for (za::SizeT i = 0; i < text.size(); i++)
    {
        const char      c     = text[i];
        const za::SizeT token = ctrlicons::tokenAt(text, i);
        if (token > 0)
        {
            out += text.substrByPosLen(i, token);
            i += token - 1;
            continue;
        }
        if (c == '\n')
        {
            out += c;
            lineStart = out.size();
            lastSpace = noSpace;
            continue;
        }
        if (lineWidth() >= columns)
        {
            if ((c & 0x7f) == ' ') // (a space just past the line: the break, in its place)
            {
                out += '\n';
                lineStart = out.size();
                lastSpace = noSpace;
                continue;
            }
            if (lastSpace != noSpace && lastSpace > lineStart)
            {
                out[lastSpace] = '\n';
                lineStart      = lastSpace + 1;
            }
            else
            {
                out += '\n';
                lineStart = out.size();
            }
            lastSpace = noSpace;
        }
        if ((c & 0x7f) == ' ')
        {
            lastSpace = out.size();
        }
        out += c;
    }
}

} // namespace

namespace
{
// The view text's turn (viewTextYaw): the head's yaw followed smoothly (the author's note vrstart_2026-10-23_01-23-46:
// it jumped to each turn of the head at once).
struct ViewTextFollow
{
    bool   valid{false};
    float  yaw{0.f};  // degrees
    double time{0.0}; // realtime of the last call
};
ViewTextFollow viewTextFollow;
} // namespace

float viewTextYaw(const hands::State& s)
{
    ViewTextFollow& f      = viewTextFollow;
    const double    dtFull = realtime - f.time;
    f.time                 = realtime;
    const float tau        = za::max(vr_view_text_smooth.value, 0.f);
    if (!f.valid || dtFull > 0.5 || dtFull < 0.0 || tau <= 0.f)
    {
        f.valid = true; // (none shown for a while: the next starts where you look)
        f.yaw   = s.headAngles.y;
        return f.yaw;
    }
    const float k = 1.f - za::exp(-static_cast<float>(dtFull) / tau);
    f.yaw += za::remainder(s.headAngles.y - f.yaw, 360.f) * k;
    f.yaw = za::remainder(f.yaw, 360.f);
    return f.yaw;
}

void drawViewText(za::StringView text, float drop)
{
    const hands::State& s = hands::current();
    if (!s.valid)
    {
        return;
    }
    const float     m2u = units::metresToUnits();
    const float     yaw = viewTextYaw(s);
    const glm::vec3 fwd = hands::forward(glm::vec3{0.f, yaw, 0.f});
    // (calibux2: in the calibration room above the figure, before the front board)
    const glm::vec3 at      = s.head + fwd * (0.9f * m2u) - glm::vec3{0.f, 0.f, caldemo::textDrop(drop) * m2u};
    za::String&     wrapped = setupScratch.wrapped;
    wrapLines(text, viewTextColumns, wrapped);
    text3d::queueOverlay(wrapped, at, glm::vec3{0.f, yaw, 0.f}, viewTextScale);
}

namespace
{
// vr_view_text_status (Debug: View Text Follow; tests): the yaw the view texts follow now and the head's.
void viewTextStatus_f()
{
    const hands::State& s = hands::current();
    Con_Printf("view text: follow yaw %.2f head yaw %.2f smooth %.2f s (%s)\n",
               viewTextFollow.yaw,
               s.headAngles.y,
               vr_view_text_smooth.value,
               viewTextFollow.valid && realtime - viewTextFollow.time < 0.5 ? "following" : "idle");
}
} // namespace

void init()
{
    Cmd_AddCommand("vr_view_text_status", viewTextStatus_f);
    Cmd_AddCommand("vr_center_panel_info", panel::centerStatus);
    Cmd_AddCommand("vr_setup", setup_f);
    Cmd_AddCommand("vr_setup_option", option_f);
    Cmd_AddCommand("vr_setup_skip", skip_f);
    Cmd_AddCommand("vr_setup_stop", stop_f);
    Cmd_AddCommand("vr_calroom", calroom_f);
    Cmd_AddCommand("vr_menu_path_check", menu::pathCheck_f);
    Cmd_AddCommand("vr_menu_dump", menu::dump_f);
    Cmd_AddCommand("vr_menu_row", menu::row_f); // (geomodkinds: a row's page and greying, for the tests)
    Cmd_AddCommand("vr_menu_dump_paths", menu::dumpPaths_f);
    Cmd_AddCommand("vr_menu_dump_settings", menu::dumpSettings_f);
#ifndef QVR_RELEASE
    Cmd_AddCommand("vr_tunables_tree", menu::tunablesTree_f);
#endif
    Cmd_AddCommand("vr_menu_press", menu::press_f);
}

void frame()
{
    // A first start (vr_setup_pending, vr_cvars.cpp) begun without the headset: VR Calibration once it tracks, with no
    // game running or in the vrstart hub (where VR starts), as the main menu's VR Calibration row; only once. (Started
    // with VR on, vr_startgame goes to the calibration room at once: vr_main.cpp.)
    if (vr_setup_pending.value != 0.f && vrActive() && tracking().head.valid &&
        (!sv.active || !ZA_STRCMP(sv.name, VR_HubMap())) && !running() && !flow.pending)
    {
        Cvar_SetValueQuick(&vr_setup_pending, 0.f);
        Con_Printf("VR: a first start: VR Calibration (the main menu's first row runs it again)\n");
        Cbuf_AddText("vr_setup\n");
    }
    flowFrame();
    traceFrame();
    drawOptionScreens();
}

bool running()
{
    return flow.step != Step::Idle;
}

const char* stepName()
{
    return stepName(flow.step);
}

void holdRoom(bool hold)
{
    flow.holdRoom = hold;
}

bool waitsOnMenu()
{
    return flow.step == Step::BodyReview || flow.step == Step::Paused;
}

const char* exitBoardName()
{
    return exitToTutorial() ? "VR TUTORIAL" : "VR HUB";
}

} // namespace qvr::setup
