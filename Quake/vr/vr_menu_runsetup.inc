// vr_menu_runsetup.inc -- the Run Setup screen (included by vr_menu_maps.inc): a run's difficulty, presets and
// mutators before it starts, flat and VR alike (a VR page; the flat menus open it as their own). Opened by the Map
// Library's Play, Single Player > New Game (menu.c), Official Campaigns' rows and the hub's teleporter (QC
// vr_run.qc: `vr_runsetup hub`). Its rows are the registry's (vr_runsetup.cpp): each a cycle on vr_runpick_<id>, a
// line instead while another's rule holds it; Start makes them the run's (runsetup::start) and starts what opened it.
// Start is always the page's first row (his call, 2026-11-15: runsetup3). A start map with skill halls (id's start, a
// pack's hall: the campaigns, New Game, the hub, such a package): its halls choose the difficulty, so the page has no
// Difficulty at all (Start, then the presets and mutators); elsewhere the Difficulty picker comes right after Start.
// Difficulty, the Starting gun and melee weapon and Enemy Count are icon pickers (vr_menu_icons.inc).
// vrstart's Next Run panel (a world panel on the dais left of the hub's teleporter: pageRunSetupHub; a headset's and a
// flat screen's, runpanel2) shows the same rows, and the teleporter then starts the run as it says instead of opening
// this screen (runSetupHubStart; vr_worldui 0: this screen as before). With Arena Mode chosen at the hub's pillars the
// panel has the arena's rows and the teleporter starts the arena (hubmode: hubArena).

// What opened it, and what the page was built for (rebuilt when that or a held row changes: runSetupStale).
struct RunSetupState
{
    runsetup::Launch launch{runsetup::Launch::None};
    za::String       sha;
    za::String       map; // "": the package's start map
    int              campaign{-1};
    bool             skillHalls{false};
    bool             arena{false}; // Arena Mode's screen (its own rows: runsetup::arenaShows), kept after its Start
    int              builtKey{-1};
    int              builtHalls{-1};
    int              builtArena{-1};
    int              hubBuiltKey{-1}; // (vrstart's Next Run panel's page: pageRunSetupHub)
    int              hubBuiltArena{-1};
    int              hubBuiltGuest{-1}; // (runSetupGuest())
};
RunSetupState runSetup;

// The icon pickers' pictures (vr_menu_icons.inc), one a choice in the registry's order:
// the guns and melee weapons the toolgun's thumbnails of their models, Nothing a bare hand, Difficulty's emblems,
// Enemy Count's grunts. In the screen's order (a row's Mutator::order: the melee weapon's Nothing last).
constexpr MenuIcon runSetupSkillIcons[] =
    {{.emblem = MenuIcon::Easy}, {.emblem = MenuIcon::Normal}, {.emblem = MenuIcon::Hard}, {.emblem = MenuIcon::Nightmare}};
constexpr MenuIcon runSetupGunIcons[]   = {{.model = "progs/v_shot.mdl", .side = true},
                                           {.model = "progs/v_nailpistol.mdl", .side = true},
                                           {.model = "progs/v_revolver.mdl", .side = true},
                                           {.emblem = MenuIcon::Hand}};
constexpr MenuIcon runSetupMeleeIcons[] = {{.model = "progs/v_axe.mdl", .side = true},
                                           {.model = "progs/v_dagger.mdl", .side = true},
                                           {.model = "progs/v_spear.mdl", .side = true},
                                           {.emblem = MenuIcon::Hand}};
constexpr MenuIcon runSetupCountIcons[] = {{.model = "progs/soldier.mdl", .figures = 1},
                                           {.model = "progs/soldier.mdl", .figures = 2},
                                           {.model = "progs/soldier.mdl", .figures = 3}};
struct RunSetupIconRow
{
    const char*     id;
    const MenuIcon* icons;
    int             count;
};
constexpr RunSetupIconRow runSetupIconRows[] = {
    {"skill", runSetupSkillIcons, 4},
    {"startgun", runSetupGunIcons, 4},
    {"startmelee", runSetupMeleeIcons, 4},
    {"enemycount", runSetupCountIcons, 3},
};

// Registry row i's pictures (as many as its choices), or nullptr.
const MenuIcon* runSetupIcons(int i)
{
    const runsetup::Mutator& m = runsetup::at(i);
    for (const RunSetupIconRow& r : runSetupIconRows)
    {
        if (!strcmp(r.id, m.id) && r.count == m.optionCount())
        {
            return r.icons;
        }
    }
    return nullptr;
}

// (the Difficulty section has no header: it follows Start, the next sections' headers give the gap)
constexpr const char* runSetupSections[] = {nullptr, "Presets", "Mutators"};

// A row held by another's rule: "Starting gun: Nothing (Melee Only)".
const char* runSetupHeldLine(int i)
{
    const runsetup::Mutator& m = runsetup::at(i);
    return va("%s: %s (%s)", m.label, m.options[runsetup::pickValue(i)], m.heldBy ? m.heldBy : "held");
}

bool runSetupStale()
{
    return runSetup.builtKey != runsetup::pageKey() || runSetup.builtHalls != (runSetup.skillHalls ? 1 : 0) ||
           runSetup.builtArena != (runSetup.arena ? 1 : 0);
}

void runSetupCloseMenu()
{
    IN_Activate();
    key_dest = key_game;
    m_state  = m_none;
}

// Start: the picks made the run's, then what opened the screen starts it.
void runSetupStart()
{
    const runsetup::Launch launch = runSetup.launch;
    runsetup::session().start(launch);
    runSetup.launch = runsetup::Launch::None;
    switch (launch)
    {
        case runsetup::Launch::Arena:
            // Quake's campaign, then the arena (vr_campaign_hub: the game folders rebuilt first when another campaign
            // is the active one; the map closes the menu).
            Con_Printf("VR: Arena Mode started from the menu.\n");
            Cbuf_InsertText("vr_campaign_hub vrarena\n");
            return;
        case runsetup::Launch::Library:
            if (mapinstall::play(runSetup.sha,
                                 runSetup.map.size() ? runSetup.map.cStr() : nullptr,
                                 runSetup.skillHalls ? -1 : runsetup::activeValue(runsetup::find("skill"))))
            {
                S_LocalSound("misc/menu3.wav");
                return;
            }
            S_LocalSound("misc/menu1.wav");
            goBack(); // (the library shows why: the package's line)
            return;
        case runsetup::Launch::NewGame:
            M_NewGameStart();
            return;
        case runsetup::Launch::Campaign:
            if (VR_CampaignExperimental(runSetup.campaign))
            {
                // Arcane Dimensions, Dwell (experimental, confirmed before the screen): the developer launch, as the
                // menu's row did before it went through this screen.
                Cbuf_InsertText(va("vr_campaign_native %s\n", Cmd_Quote(VR_CampaignFolder(runSetup.campaign))));
                return;
            }
            VR_SelectCampaign(runSetup.campaign);
            return;
        case runsetup::Launch::Level:
            M_LevelStart(runSetup.map.cStr(), runSetup.skillHalls ? -1 : runsetup::activeValue(runsetup::find("skill")));
            return;
        case runsetup::Launch::Hub:
            Cvar_Set("vr_run_hubgo", "1"); // (the teleporter lets the player through: QC vr_run.qc)
            runSetupCloseMenu();
            return;
        case runsetup::Launch::None:
            runSetupCloseMenu();
            return;
    }
}

// The mutators in groups (archive/ROUND25.md, "Menu look"), each its own section in this order; a mutator
// in none goes under the last.
struct RunSetupGroup
{
    const char* title;
    const char* ids[10];
};
constexpr RunSetupGroup runSetupGroups[] = {
    // clang-format off
    {"Rules", {"startgun", "startmelee", "meleeonly", "glasscannon", "ironman"}},
    {"Enemies", {"armed", "rangedknights", "wildweapons", "armoredfoes", "allelites", "smartai", "enemycount", "enemyrandom", "promote"}},
    {"World", {"pickups"}},
    // clang-format on
};
constexpr int runSetupGroupCount = static_cast<int>(sizeof(runSetupGroups) / sizeof(runSetupGroups[0]));

// Mutator `id`'s group (the last for one in none).
int runSetupGroupOf(const char* id)
{
    for (int g = 0; g < runSetupGroupCount; g++)
    {
        for (const char* listed : runSetupGroups[g].ids)
        {
            if (listed && !strcmp(listed, id))
            {
                return g;
            }
        }
    }
    return runSetupGroupCount - 1;
}

// Registry row i: a cycle (Difficulty big: Item::Big), or a line while another's rule holds it (`keepHeight`: as high
// as its row would be, the line in its middle: vrstart's Next Run panel never changes size).
[[nodiscard]] Item runSetupFreeRow(int i)
{
    const runsetup::Mutator& m = runsetup::at(i);
    za::Vector<Choice>       choices;
    for (int o = 0; o < m.optionCount(); o++)
    {
        const int v = m.order ? m.order[o] : o; // (the screen's order; the value kept: Mutator::order)
        choices.pushBack(Choice{static_cast<float>(v), m.options[v]});
    }
    Item row = cycle(m.label, *m.pick, ZA_MOVE(choices)).help(m.help);
    if (const MenuIcon* icons = runSetupIcons(i))
    {
        row = row.iconPicker(icons);
    }
    return i == runsetup::find("skill") ? row.big() : row;
}

// A guest of a network game at vrstart's Next Run panel (guestpanels): the run starts from the host's choices, never
// from his, so the panel shows what the host's game says it would start with (STAT_QVR_NEXTRUN; 0 from an older one),
// locked. His own vr_runpick_* are neither shown nor touched: the Run Setup screen, which starts a game of his own (New
// Game, Official Campaigns, the Map Library), has them as ever. -1: no guest.
[[nodiscard]] int runSetupGuest()
{
    int packed = -1;
    if (serverrules::remote())
    {
        seat::withLocalSeat(0, [&](const SeatCtx& ctx) { packed = ctx.client().stats[protocol::STAT_QVR_NEXTRUN]; });
    }
    return packed;
}

const char* runSetupGuestLine()
{
    return "The host chooses the run.";
}

[[nodiscard]] Item runSetupGuestRow(int i)
{
    constexpr const char* why =
        "The host chooses the run: this is what it starts with. Your own choices are kept for the games "
        "you start.";
    const int v   = runsetup::packedValue(runSetupGuest(), i);
    Item      row = runSetupFreeRow(i);
    if (v < 0) // (not sent: the row's place kept, no choice named)
    {
        Item line      = cycle(row.label, *row.cvar, {Choice{0.f, "Host's choice"}});
        line.minHeight = fullHeight(row);
        return ZA_MOVE(line).unavailableBecause(why).shownAs(0.f);
    }
    for (Choice& c : row.choices)
    {
        if (!strcmp(c.label, "My Settings"))
        {
            c.label = "Host's Own";
        }
    }
    return ZA_MOVE(row).unavailableBecause(why).shownAs(static_cast<float>(v));
}

void runSetupRow(za::Vector<Item>& items, int i, bool keepHeight = false)
{
    if (keepHeight && serverrules::remote())
    {
        items.pushBack(runSetupGuestRow(i)); // (keepHeight: the Next Run panel's rows alone)
        return;
    }
    if (runsetup::forcedValue(i) >= 0)
    {
        Item line = infoLine(runSetupHeldLine, i);
        if (keepHeight)
        {
            line.minHeight = fullHeight(runSetupFreeRow(i));
        }
        items.pushBack(ZA_MOVE(line));
        return;
    }
    items.pushBack(runSetupFreeRow(i));
}

void runSetupRegistryRows(za::Vector<Item>& items, bool skillHalls, bool keepHeight = false);

// World's Destruction (runpreset2, his words 2026-12-11): the destructible world itself (vr_geomod 0 Off, 1 Normal, 2
// Unrestricted: no reinforced walls), the World > Destructible World row's setting, not a run's choice (kept as set, as
// that row keeps it); after the run's World rows on the Run Setup screen and vrstart's Next Run panel.
[[nodiscard]] Item runSetupDestructionRow()
{
    za::Vector<Choice> choices;
    choices.pushBack(Choice{0.f, "Off"});
    choices.pushBack(Choice{1.f, "Normal"});
    choices.pushBack(Choice{2.f, "Unrestricted"});
    return cycle("Destruction", vr_geomod, ZA_MOVE(choices))
        .help(
            "The destructible world: Off (Quake's walls), Normal (walls break; doors, lifts and the way on stay "
            "whole), Unrestricted (pretty much anything breaks, locked doors too). The World > Destructible World setting.");
}

// Arena Mode's rows (archive/ROUND25.md, "arenacamp"): Difficulty, Gore, Glass Cannon, Melee Only, All Elites (no
// Ironman: the arena never saves), nothing else (his call 2026-11-15: the rest would disrupt the arena's balance;
// runsetup::arenaValue fixes them). Its Run Setup screen's and, with it chosen, vrstart's Next Run panel's.
void runSetupArenaRows(za::Vector<Item>& items, bool keepHeight = false)
{
    constexpr const char* order[]  = {"skill", "gore", "glasscannon", "meleeonly", "allelites"};
    constexpr const char* before[] = {nullptr, "Presets", "Rules", nullptr, nullptr};
    for (int o = 0; o < 5; o++)
    {
        const int i = runsetup::find(order[o]);
        if (before[o])
        {
            items.pushBack(header(before[o]));
        }
        if (i >= 0 && runsetup::arenaShows(i))
        {
            runSetupRow(items, i, keepHeight);
        }
    }
}

za::Vector<Item> pageRunSetup()
{
    runSetup.builtKey   = runsetup::pageKey();
    runSetup.builtHalls = runSetup.skillHalls ? 1 : 0;
    runSetup.builtArena = runSetup.arena ? 1 : 0;
    za::Vector<Item> items;
    // Start: a big button of its own, always the page's first row (his call, 2026-11-15); the Difficulty picker (none
    // with skill halls) right after it, the sections below after their own gap.
    if (runSetup.arena)
    {
        items.pushBack(
            action("Start", runSetupStart)
                .help("Starts Arena Mode with these choices: Unleashed, armed humanoids and the smarter AI "
                      "always, the other mutators off (All Elites as picked); your Run Setup for other runs is left as it is. Back: "
                      "not started.")
                .button());
        runSetupArenaRows(items);
        return items;
    }
    items.pushBack(action("Start", runSetupStart)
                       .help("Starts the run with these choices (kept for next time; each saved game keeps its run's "
                             "and sets them back when loaded). Back: not started.")
                       .button());
    runSetupRegistryRows(items, runSetup.skillHalls);
    return items;
}

// The page vrstart's Next Run panel shows (func_vr_worldui "Next Run" left of the hub's teleporter; his words
// 2026-12-03: the run setup immersive in VR): the Run Setup screen's own rows (runSetupRegistryRows: a choice added to
// the registry is on both) as the hub's teleporter's screen has them (no Difficulty: the start map's halls), no Start:
// walking into the portal starts the run (runSetupHubStart). No recap lines over the rows (his words 2026-12-03,
// runpanel3: "get rid of the recap label under "Next Run", I feel it's redundant"): the rows say it. A headset's and a
// flat screen's alike (his words 2026-12-03, runpanel2: "enable the new panel in flatscreen mode (not just VR)"): flat
// play points at it with the view's middle and clicks with attack, as on every world panel.
// hubmode (his words 2026-12-19: "dynamically adapted its contents to the selected mode, using the arena mode subset of
// options if arena mode is selected"): the arena's rows while its pillar is the chosen one.
[[nodiscard]] bool hubArena()
{
    return hubmark::chosen() == VR_HUB_ARENA;
}

za::Vector<Item> pageRunSetupHub()
{
    runSetup.hubBuiltKey   = runsetup::pageKey();
    runSetup.hubBuiltArena = hubArena() ? 1 : 0;
    runSetup.hubBuiltGuest = runSetupGuest();
    za::Vector<Item> items;
    if (serverrules::remote())
    {
        items.pushBack(info(runSetupGuestLine));
    }
    if (hubArena())
    {
        items.pushBack(header("Arena Mode"));
        runSetupArenaRows(items, true);
        return items;
    }
    runSetupRegistryRows(items, true, true); // (a held row as high as its own: the size kept)
    return items;
}

bool runSetupHubStale()
{
    return runSetup.hubBuiltKey != runsetup::pageKey() || runSetup.hubBuiltArena != (hubArena() ? 1 : 0) ||
           runSetup.hubBuiltGuest != runSetupGuest();
}

// The hub's teleporter (`vr_runsetup hub`) with the Next Run panel in the map (a headset or a flat screen): the run
// starts at once as the panel says (the screen's Start for the hub: the picks made the run's, vr_run_hubgo set, the
// teleporter letting the player through). False: no panel here (vr_worldui 0, another map): the screen opens as before.
bool runSetupHubStart()
{
    if (!menu::nextRunPanelShown())
    {
        return false;
    }
    runSetup.sha      = za::String{};
    runSetup.map      = za::String{};
    runSetup.campaign = -1;
    runSetup.arena    = false;
    if (hubArena())
    {
        runSetup.launch     = runsetup::Launch::Arena;
        runSetup.skillHalls = false;
        Con_Printf("Run Setup: the portal starts Arena Mode as the Next Run panel says\n");
        runSetupStart();
        return true;
    }
    runSetup.launch     = runsetup::Launch::Hub;
    runSetup.skillHalls = true;
    const char* chosen  = runsetup::summary(true, false);
    Con_Printf("Run Setup: the portal starts the run as the Next Run panel says (%s)\n",
               chosen[0] ? chosen : "the standard run");
    runSetupStart();
    return true;
}

// The registry's rows as the screen lists them (Difficulty unless `skillHalls`, then the presets, then the mutators in
// their groups): the Run Setup screen's and vrstart's Next Run panel's alike.
void runSetupRegistryRows(za::Vector<Item>& items, bool skillHalls, bool keepHeight)
{
    for (int s = 0; s < 3; s++)
    {
        const bool mutators = s == static_cast<int>(runsetup::Section::Mutators);
        if (runSetupSections[s] && !mutators)
        {
            items.pushBack(header(runSetupSections[s]));
        }
        const auto shown = [s, skillHalls](int i)
        {
            const runsetup::Mutator& m = runsetup::at(i);
            return static_cast<int>(m.section) == s && m.isShown() && m.ownRow &&
                   !(skillHalls && i == runsetup::find("skill"));
        };
        if (mutators)
        {
            for (int g = 0; g < runSetupGroupCount; g++)
            {
                const za::SizeT before = items.size();
                items.pushBack(header(runSetupGroups[g].title));
                for (const char* id : runSetupGroups[g].ids)
                {
                    if (const int i = id ? runsetup::find(id) : -1; i >= 0 && shown(i))
                    {
                        runSetupRow(items, i, keepHeight);
                    }
                }
                for (int i = 0; g == runSetupGroupCount - 1 && i < runsetup::count(); i++)
                {
                    if (shown(i) && runSetupGroupOf(runsetup::at(i).id) == g)
                    {
                        bool listed = false;
                        for (const char* id : runSetupGroups[g].ids)
                        {
                            listed = listed || (id && !strcmp(id, runsetup::at(i).id));
                        }
                        if (!listed)
                        {
                            runSetupRow(items, i, keepHeight); // (a mutator in no group: the last's)
                        }
                    }
                }
                if (!strcmp(runSetupGroups[g].title, "World"))
                {
                    items.pushBack(runSetupDestructionRow());
                }
                if (items.size() == before + 1)
                {
                    items.popBack(); // (a group with nothing shown: no header)
                }
            }
            continue;
        }
        for (int i = 0; i < runsetup::count(); i++)
        {
            if (shown(i))
            {
                runSetupRow(items, i, keepHeight);
            }
        }
    }
}

// The screen opened for `launch` (its cursor on Start: the last choices are one press away), or, with
// vr_runsetup_ask 0, the run started at once with them.
void openRunSetup(runsetup::Launch launch, const za::String& sha, const char* map, int campaign, bool skillHalls)
{
    runSetup.launch     = launch;
    runSetup.sha        = sha;
    runSetup.map        = map ? za::String{map} : za::String{};
    runSetup.campaign   = campaign;
    runSetup.skillHalls = skillHalls;
    runSetup.arena      = launch == runsetup::Launch::Arena;
    if (vr_runsetup_ask.value == 0.f)
    {
        runSetupStart();
        return;
    }
    const int page = pageIndex(pageRunSetup);
    openFromAnywhere(page);
    // Built anew for this launch (its Difficulty row or none, its held rows), never the last launch's rows:
    // runSetupStale alone missed it (a page built for the size above it counted as this launch's).
    // NOLINTNEXTLINE(clang-analyzer-security.ArrayBound): a registered page's index
    menuPages.done[page] = false;
    (void)items(page);
    // At its top, the cursor on Start (the first row: the last choices one press away).
    ui().scrolls[page] = 0;
    ui().cursors[page] = 0;
}

void openRunSetupCampaign(int index)
{
    if (VR_CampaignUnavailable(index) != 0)
    {
        VR_SelectCampaign(index); // (only its reason printed)
        return;
    }
    openRunSetup(runsetup::Launch::Campaign, za::String{}, nullptr, index, true);
}

// Arcane Dimensions or Dwell, its experimental notice answered Continue (vr_menu.cpp selectCampaignRow): the Run Setup
// screen as the other campaigns get, its Start the developer launch (runSetupStart). Not installed: only the reason.
void openRunSetupExperimental(int index)
{
    if (!VR_CampaignInstalled(index))
    {
        VR_SelectCampaign(index);
        return;
    }
    openRunSetup(runsetup::Launch::Campaign, za::String{}, nullptr, index, true);
}

// Arena Mode, its experimental notice answered Continue (vr_menu.cpp selectArenaRow): the arena's own Run Setup screen
// (pageRunSetup: its five rows), its Start the arena (runSetupStart). Quake's campaign unavailable: its reason printed.
void openRunSetupArena()
{
    if (VR_CampaignUnavailable(0) != 0)
    {
        VR_SelectCampaign(0); // (only its reason printed)
        return;
    }
    openRunSetup(runsetup::Launch::Arena, za::String{}, "vrarena", -1, false);
}
