// vr_runsetup.hpp -- the run setup: a run's difficulty, presets and mutators (docs/vr-port/MUTATORS.md: how to add one;
// archive/ROUND25.md, "runsetup").
//
// A run is a game from its start (New Game, the Map Library's Play, an Official Campaign, the hub's teleporter) to the
// next. Its choices are one registry (vr_run_choices.cpp, `registry`): each an id, a label, its options, its default, a
// help line, its section on the Run Setup screen, and what it does:
// - vr_runpick_<id> (saved in the config): the screen's choice, selected next time;
// - vr_run_<id> (in the config only if it sets settings): the run's own, set from the pick when the run starts
// (start()), written into every
//   saved game (the `// qvr_run` line: saveLine()) and set back from it when one is loaded (readSaveLines(),
//   onLoadGame()); a changelevel keeps it (a cvar). The QC reads it (vr_run.qc's hooks, a file per mutator);
// - apply(value, phase): what a choice sets beyond its cvar (the difficulty, the presets, the armed and AI switches);
// - forced(): a rule another choice imposes (Melee Only holds the Starting gun at nothing), the screen showing it held.
// Presets never overwrite the player's settings without keeping them: the Gameplay and Gore presets' first apply keeps
// My Settings (vr_presets.cpp), and "My Settings" is a Style and Gore choice of its own.

#pragma once

struct cvar_s;

namespace qvr::runsetup
{

// What starts the run, for the screen's Start (the menu's side: vr_menu_runsetup.inc).
enum class Launch
{
    None,
    Library,  // the Map Library's Play (a package, a map)
    NewGame,  // the flat main menu's New Game (map start)
    Campaign, // Official Campaigns' row
    Level,    // the flat Levels list (menu_maps, a map by name): `map <name>`
    Hub,      // the hub's teleporter to the start map
    Arena,    // Select Campaign's Arena Mode: the Survival Arena (vrarena) with the arena's run (startArena)
};

enum class Section
{
    Difficulty,
    Presets,
    Mutators,
};

enum class Phase
{
    Start, // a run begins (the screen's Start, `vr_run start`)
    Load,  // a saved game of a run is loaded
};

constexpr int maxOptions = 5;

// A registry line (designated initializers: a line names only what it needs; the rest is the defaults below).
struct Mutator
{
    const char* id{nullptr};    // vr_runpick_<id>, vr_run_<id>, the save line's key
    const char* label{nullptr}; // the screen's row
    Section     section{Section::Mutators};
    const char* options[maxOptions]{}; // the choices (value = index; saved picks keep these numbers)
    const int*  order{nullptr};        // the screen's order of the values (as many as the options); nullptr: theirs
    const char* tags[maxOptions]{};    // the run's summary ("Hard / Unleashed / Glass cannon"): each value's part,
                                       // nullptr or "": none
    int         def{0};                // vr_runpick_<id>'s default (vr_cvars.inc says the same)
    int         oldSave{0};            // a saved game without the run line: this value (-1: left as it is now)
    const char* help{nullptr};
    cvar_s*     pick{nullptr};               // vr_runpick_<id>
    cvar_s*     active{nullptr};             // vr_run_<id>
    void (*apply)(int value, Phase phase){}; // nullptr: only the cvar (the QC reads it)
    int (*forced)(){};                       // the value another choice holds this one at, or -1; nullptr: never
    bool (*shown)(){};                       // nullptr: always shown
    const char* heldBy{nullptr};             // the choice whose rule holds it (the screen: "held by ..."), or nullptr
    bool        ownRow{true}; // false: no row on the screen (a saved game's Bloody Nightmare: the summary's)

    [[nodiscard]] int optionCount() const
    {
        int n = 0;
        while (n < maxOptions && options[n])
        {
            n++;
        }
        return n;
    }
    [[nodiscard]] bool isShown() const
    {
        return !shown || shown();
    }
};

[[nodiscard]] int            count();
[[nodiscard]] const Mutator& at(int i);
[[nodiscard]] int            find(const char* id); // -1: none

// The value a row starts the run with: its forced one, else its pick.
[[nodiscard]] int pickValue(int i);
[[nodiscard]] int activeValue(int i);
[[nodiscard]] int forcedValue(int i); // -1: free

// The run starts: every vr_run_<id> from its pick (forced ones held), each apply(Start). `mapNow`: its `map` comes at
// once (the Levels list, New Game, a campaign, the Map Library): that map spawns with the presets' settings exactly as
// this Start set them (beforeMapLoad sets back any changed in between; presetlate). false: the hub's teleporter, the
// screen without a launch, `vr_run start` (the map comes later: the player's own changes meanwhile stay).
void start(bool mapNow = true);

// Arena Mode (Select Campaign's row under Arcane Dimensions; archive/ROUND25.md, "arenacamp"): its Run Setup screen
// shows only Difficulty, Gore, Ironman, Glass Cannon and Melee Only (arenaShows: the player's picks); every other
// choice is fixed for the arena's balance (arenaValue: Unleashed, Armed Humanoids and Smarter AI on, Ranged Knights off
// -- the arena's waves bring gun knights in themselves -- the rest at their defaults). startArena starts the run with
// those values, the picks untouched (the next run's Start sets its own again).
[[nodiscard]] bool arenaShows(int i);
[[nodiscard]] int  arenaValue(int i);
void               startArena();

// Host_Map_f (VR_RunNewGame): a new game (the tutorial, vrtutorial: always Easy and the basic run setup, whatever the
// Run Setup says -- his VR session 2026-11-30: all-elites made its first enemy an elite; the picks stay, put back
// after). Begun by the screen's Start, the hub's end of a run or `vr_run <id> <value>`, or with a run's cvar set by
// hand since the last map: as set; else (the Firing Range button, `map` typed) the screen's mutators made the run's
// (never the last run's), the rows that write settings left to the screen's Start.
void newGame(const char* map);

// VR_OnSpawnServerBeforeLoad, before a map's entities spawn: a map started (not a saved game) in a game begun without
// the Run Setup's Start (a map from the console, `vr_run <id> <value>`) gets its run seed now, so its restarts and
// changelevels keep one layout too; the run's values it spawns with are kept (vr_runlaunch_test).
void beforeMapLoad(bool loadingSave);


// What the hub's teleporter would start the run with now, packed for the guests (STAT_QVR_NEXTRUN). Arena Mode: the
// host's picks and the arena's own. A campaign: the host's picks too, in co-op while his Next Run panel stands there
// (portalStart); else (deathmatch, a dedicated server, no panel, vr_runsetup_ask 0) the run's values as they are, set
// when the hub's `map` ran.
[[nodiscard]] int portalValues();

// The hub's teleporter in co-op, network or splitscreen, whoever walked in (VR_CanChangeCampaignMap, as its level
// change begins: one a map, everyone taken along): the run made the host's picks, as his Next Run panel shows them.
// Without that panel nothing: the run as it is, and never the Run Setup screen in the middle of a shared game. Outside
// co-op the teleporter asks first (QC VR_Run_HubAsks). `mapNow`: start()'s.
void portalStart(bool mapNow);

// Choices packed into one positive number (never 0), and row `i`'s value out of it, -1 not known (nothing sent, a row
// this protocol does not carry).
[[nodiscard]] int packValues(int (*value)(int));
[[nodiscard]] int packedValue(int packed, int i);

// The hub (a VR map, not a run): the mutators back to their defaults (the presets stay as they are).
void endRun();

// "Hard / Unleashed / Pistol start": the picks (the screen) or the run's. `withSkill` false: the difficulty left out (a
// start map's skill halls choose it: vrstart's Next Run panel).
[[nodiscard]] const char* summary(bool picks, bool withSkill = true);

// A saved game's run summary, from its `// qvr_run` line (`text`: the save's head), without loading it or changing the
// run: Select Campaign's and the Map Library's Continue (vr_continue.cpp). `saveSkill`: the save's own skill (a save
// without the line); a choice it doesn't say is left out.
[[nodiscard]] const char* saveSummary(const char* text, int saveSkill);

// SaveData_Fill (VR_SaveContext): "// qvr_run id=v id=v ... seed=v\n" (seed: vr_run_seed, set back on the load).
[[nodiscard]] const char* saveLine();

// ... and "// qvr_settings <vr_run_settings_id> name=value ...\n": which run's settings the game is played with, and the
// Gameplay and Gore presets' rows that are not as the run's choices set them (the player's changes since its start).
[[nodiscard]] const char* settingsLine();

// VR_ReadSaveInfo: the loading save's lines kept; onLoadGame (VR_OnBeginLoadGame) sets the run from them, or the
// old-save values with a console line when it has none. A save of the run being played (its settings' id is
// vr_run_settings_id: a death, Load, Continue after the program was started again) changes no setting; another run's
// brings back its presets, then what the player had changed in it when it was saved.
void readSaveLines(const char* text);
void onLoadGame();

// Ironman is on in this run (vr_run_ironman): no saving (C: VR_RunIronman, VR_RunIronmanRefusesSave).
[[nodiscard]] int ironman();

// A key that changes when a row is held or let go, or shown or hidden (the screen rebuilt then).
[[nodiscard]] int pageKey();

void init(); // the console commands (vr_run, vr_runsetup_test)

} // namespace qvr::runsetup
