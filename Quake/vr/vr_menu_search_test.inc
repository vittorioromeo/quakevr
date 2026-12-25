// vr_menu_search_test.inc -- Search's checks and timings (menu_vr searchdump, searchcost). Included by vr_menu.cpp
// after vr_menu_instances.inc.

// menu_vr searchdump <file> [fresh: the index dropped and built at once first]: the whole index and what a list of queries
// finds, as text in the game's folder: two builds' (or an index built over frames and one built at once) compared line by line.
void searchDump(const char* name, bool fresh)
{
    if (fresh)
    {
        searchForget();
        buildSearchIndex();
    }
    static constexpr const char* queries[] =
        {"g",
         "ga",
         "gam",
         "gamm",
         "gamma",
         "vol",
         "volume",
         "music",
         "brightness",
         "snap turning",
         "smooth turning",
         "turn speed",
         "teleport",
         "teleport range",
         "resolution",
         "render scale",
         "dlss",
         "taa",
         "antialiasing",
         "shadow",
         "shadows",
         "blood",
         "gore",
         "gib_health",
         "vr_gib_health",
         "vr_snap",
         "grass",
         "vegetation",
         "destruction",
         "geomod",
         "shootable lights",
         "holster",
         "holsters",
         "left hand",
         "hand",
         "two hand",
         "recoil",
         "reload",
         "reloading",
         "bullet time",
         "bullettime",
         "slow",
         "bot",
         "bots",
         "split screen",
         "splitscreen",
         "server",
         "host",
         "map",
         "maps",
         "fov",
         "field of view",
         "mouse",
         "sensitivity",
         "invert",
         "crosshair",
         "hud",
         "visor",
         "weapon weight",
         "melee",
         "parry",
         "haptics",
         "vibration",
         "calibration",
         "height",
         "arm length",
         "reset",
         "save",
         "quit",
         "developer",
         "volme",
         "telport",
         "holstre",
         "zzzz",
         "a",
         "e",
         "the",
         "stiffness",
         "friction",
         "damage scale",
         "vr_agrunt",
         "vr_",
         "scale",
         "difficulty"};
    za::String text;
    for (const SearchEntry& e : search.index)
    {
        text += va("ENTRY|%s|%s|%s|%d|%s|%d|%d|%d|%d|%d|%d|%g|%g\n",
                   e.label.cStr(),
                   e.path().cStr(),
                   e.section().cStr(),
                   e.sourceRow,
                   e.cvar ? e.cvar->name : "-",
                   e.page,
                   e.level,
                   e.isPage ? 1 : 0,
                   e.vrHidden ? 1 : 0,
                   e.tunable ? 1 : 0,
                   e.ranged ? 1 : 0,
                   static_cast<double>(e.lo),
                   static_cast<double>(e.hi));
        text += "LOW|";
        text += e.lowLabel;
        text += '|';
        text += search.places[e.place].lowPath;
        text += '|';
        text += e.lowCvar;
        text += '\n';
    }
    for (int p = 0; p < pageCount; p++)
    {
        text += va("PAGE|%d|%s|%d|%d\n", p, pages[p].title, search.parent[p], search.pageEntry[p]);
    }
    const za::String was       = search.query;
    const int        filterWas = search.filter;
    for (const int filter : searchFilters)
    {
        search.filter = filter;
        for (const char* q : queries)
        {
            search.query = q;
            runSearch();
            text += va("QUERY|%d|%s|%d\n", filter, q, static_cast<int>(search.results.size()));
            for (const SearchResult& r : search.results)
            {
                text += va("R|%d|%.6f|%d\n", r.entry, static_cast<double>(r.score), r.byCvar ? 1 : 0);
            }
        }
    }
    search.query  = was;
    search.filter = filterWas;
    runSearch();
    const bool ok = files::writeText(va("%s/%s", com_gamedir, name), text);
    Con_Printf("SDUMP|%s|%d entries|%d bytes|%s|%s\n",
               name,
               static_cast<int>(search.index.size()),
               static_cast<int>(text.size()),
               ok ? "written" : "NOT WRITTEN",
               search.refresh.running ? "reading" : "whole");
}

// menu_vr searchcost [reset]: the longest and the total time of each part of Search since the last reset (SCOST lines).
void searchCost()
{
    for (int i = 0; i < SearchTimedCount; i++)
    {
        SearchPartTime& t = search.times[i];
        Con_Printf("SCOST|%s|%d times|longest %.3f ms|total %.3f ms\n",
                   searchTimedNames[i],
                   t.count,
                   t.longest * 1000.0,
                   t.total * 1000.0);
        t = {};
    }
}
