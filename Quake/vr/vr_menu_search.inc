// vr_menu_search.inc -- Search (the corner's Search button, vr_menuui.cpp): a text box and a keyboard on the left, the
// settings, actions and pages that match on the right, the best first, updated as you type; one picked opens its page
// on it (Back returns here). Every page and row is looked through, whatever Menu Detail shows: a result above it says
// the level, and picking it raises Menu Detail to that. Included by vr_menu.cpp (its pages and items()).
//
// The match: each word typed is looked for in the label (a whole word, a word's start, inside a word, its letters in
// order, or a word with one letter wrong), then in the help (a little less), the pages above and the cvar's name
// (less again); every word must be found somewhere. The label holding the whole text typed, at its start best, comes
// first; then shorter labels. A word with underscores in it is a cvar's name (or a part of one, "gib_health"): matched
// against the cvar's whole name, below the labels unless typed in full. vr_menu_search <text> prints the results (the
// same ranking).
//
// Under the keyboard, the last results opened (searchRecentMax, the latest first): one picked opens it as a result
// does. Kept across starts in quakevr/search_recent.txt (one a line: "row|" or "page|", its path, " > ", its label);
// one no longer found (renamed, removed) is left out of the list shown. menu_vr recent [clear] prints them (SRECENT,
// with where each is drawn, for the tests) or clears them.

struct SearchEntry
{
    za::String    label; // the row's label, or the page's title
    za::String    path;  // the pages above it, from its root (menuRoots): "Advanced Settings > Combat"
    za::String    section;
    int           sourceRow{-1};
    za::String    lowLabel; // lower case, for matching
    za::String    lowHelp;
    za::String    lowPath;
    za::String    lowCvar;
    const cvar_t* cvar{nullptr}; // a setting's row: its cvar (menu::forEachSettingPath)
    int           page{-1};      // where it is (a page: itself)
    int           level{0};      // the Menu Detail it shows from
    bool          isPage{false};
    bool          vrHidden{false}; // a row never shown in VR (Item::vrHidden, vrfps): not found while a headset runs
    bool  tunable{false}; // on the Tunables pages (a development build's: vr_menu_tunables.inc), the page itself too
    bool  ranged{false};  // a slider's or a cycle's row: the values it can set, lo..hi (menu::forEachSettingRange)
    float lo{0.f};
    float hi{0.f};
};

// The values a slider (its extent and a negative step's label included) or a cycle (its choices) can set; false: none.
[[nodiscard]] bool itemRange(const Item& item, float& lo, float& hi)
{
    if (item.kind == Item::Slider)
    {
        lo = item.extendable ? q_min(item.min, item.hardMin) : item.min;
        hi = item.extendable ? q_max(item.max, item.hardMax) : item.max;
        if (item.negativeLabel)
        {
            lo = q_min(lo, -1.f); // (any value below 0 shows the label)
        }
        return lo <= hi;
    }
    if (item.kind == Item::Cycle && !item.choices.empty())
    {
        lo = hi = item.choices[0].value;
        for (const Choice& c : item.choices)
        {
            lo = q_min(lo, c.value);
            hi = q_max(hi, c.value);
        }
        return true;
    }
    return false;
}

// Release builds omit the two filters that distinguish runtime tunables from cvars.
enum SearchFilter
{
    SearchBoth,
    SearchCvars,
    SearchTunables,
    SearchGameplay,
    SearchFilterCount
};
constexpr const char* searchFilterLabels[SearchFilterCount] = {"Both", "Cvars", "Tunables", "Gameplay"};
#ifdef QVR_RELEASE
constexpr int searchFilters[] = {SearchBoth, SearchGameplay};
#else
constexpr int searchFilters[] = {SearchBoth, SearchCvars, SearchTunables, SearchGameplay};
#endif
const char* searchFilterTitle(int i)
{
    return i == SearchBoth ? "All" : searchFilterLabels[i];
}

struct SearchResult
{
    int   entry;
    float score;
    bool  byCvar{false}; // found by its cvar's name rather than its words (the cvar shown with it)
};

constexpr int   searchMaxResults   = 60;
constexpr int   searchRecentMax    = 20;   // results opened kept under the text box
constexpr float searchRecentHeight = 11.f; // a line of them (menu y)
constexpr int   searchMaxQuery     = 48;   // (the longest cvars' names)

struct SearchState
{
    za::String               query;
    textedit::StringField    edit; // the box's caret and selection (vr_textedit.hpp)
    za::Vector<SearchEntry>  index;
    za::Vector<SearchResult> results;
    bool                     stale{true};
    int                      parent[pageCount]{};
    int                      pageEntry[pageCount]{};
    int                      drag{-1};
    bool                     barDrag{false};
    int                      lag{0};
    int                      resultScroll{0};   // the first result shown
    int                      hoverResult{-1};   // under the laser or the mouse
    int                      focusResult{-1};   // the sticks' selection: a result (-1: the laser's)
    int                      visibleResults{1}; // as last drawn
    za::Vector<za::String>   recent;        // the results opened last, the latest first (their keys: searchEntryKey)
    za::Vector<int>          recentEntries; // each one's entry in `index` now (-1: not found)
    bool                     recentLoaded{false};
    int                      hoverRecent{-1};    // under the laser or the mouse
    int                      focusRecent{-1};    // the sticks' selection
    int                      filter{SearchBoth}; // the filter row's choice (SearchFilter)
    int                      hoverFilter{-1};    // its button under the laser or the mouse
    int                      focusFilter{-1};    // the sticks' selection
};
SearchState search;

// A cvar identifies repeated labels within a page. Actions and pages retain their path keys.
[[nodiscard]] za::String searchEntryKey(const SearchEntry& e)
{
    if (e.cvar)
        return za::String{"setting|"} + pages[e.page].title + "|" + e.cvar->name;
    return za::String{e.isPage ? "page|" : "row|"} + e.path + (e.path.empty() ? "" : " > ") + e.label;
}

[[nodiscard]] za::String searchRecentPath()
{
    return za::String{com_gamedir} + "/search_recent.txt";
}

// The recent list's entries found in the index (built again whenever the index is).
void searchResolveRecent()
{
    search.recentEntries.clear();
    for (const za::String& key : search.recent)
    {
        const za::StringView saved{key};
        const bool           setting = saved.startsWith("setting|");
        const auto           bar     = saved.rfind('|');
        const auto           name    = setting ? saved.substrByPosLen(bar + 1) : za::StringView{};
        int                  found   = -1;
        for (int i = 0; i < static_cast<int>(search.index.size()); ++i)
        {
            const auto& e = search.index[i];
            if (setting)
            {
                if (!e.cvar || name != e.cvar->name || searchEntryKey(e) != key)
                    continue;
            }
            else
            {
                if (!saved.endsWith(e.label.cStr()))
                    continue;
                const auto old = za::String{e.isPage ? "page|" : "row|"} + e.path + (e.path.empty() ? "" : " > ") + e.label;
                if (old != key)
                    continue;
            }
            found = i;
            break;
        }
        search.recentEntries.pushBack(found);
    }
}

void searchLoadRecent()
{
    search.recentLoaded = true;
    search.recent.clear();
    za::String text;
    if (!files::readText(searchRecentPath().cStr(), text))
    {
        return;
    }
    files::forLines(text,
                    [](za::StringView line)
    {
        while (line.endsWith('\r') || line.endsWith(' '))
        {
            line.removeSuffix(1);
        }
        if (!line.empty() && static_cast<int>(search.recent.size()) < searchRecentMax)
        {
            // Saved under the page's old names, "Advanced VR Options" (renamed Advanced Options, his words 2026-11-30) or
            // "Advanced Options" (renamed Advanced Settings, menurows: his words 2026-11-30 item 23),
            // maybe from when it was under the VR Settings (a link there before): its own tree now.
            const za::StringView oldNames[]{"Options > Advanced VR Options", "Advanced VR Options", "Advanced Options"};
            const za::SizeT      bar = line.find('|');
            for (const za::StringView old : oldNames)
            {
                if (bar != za::StringView::nPos && line.substrByPosLen(bar + 1).startsWith(old))
                {
                    search.recent.emplaceBack(za::String{line.substrByPosLen(0, bar + 1)} + za::String{"Advanced Settings"} +
                                              za::String{line.substrByPosLen(bar + 1 + old.size())});
                    return;
                }
            }
            search.recent.emplaceBack(line);
        }
    });
}

void searchSaveRecent()
{
    za::String text;
    for (const za::String& key : search.recent)
    {
        text += key;
        text += '\n';
    }
    if (!files::writeText(searchRecentPath().cStr(), text))
    {
        Con_Printf("menu search: couldn't write %s\n", searchRecentPath().cStr());
    }
}

// An entry opened: first in the recent list (moved up when it is there already), the oldest past searchRecentMax
// dropped; saved at once.
void searchNoteRecent(int entry)
{
    const za::String       key = searchEntryKey(search.index[entry]);
    za::Vector<za::String> list{key};
    for (const za::String& k : search.recent)
    {
        if (k != key && static_cast<int>(list.size()) < searchRecentMax)
        {
            list.pushBack(k);
        }
    }
    search.recent = ZA_MOVE(list);
    searchResolveRecent();
    searchSaveRecent();
}

// The recent list's rows shown (those found), in order: their places in `recent`.
[[nodiscard]] int searchRecentShown(int* rows)
{
    int n = 0;
    for (int i = 0; i < static_cast<int>(search.recentEntries.size()); i++)
    {
        if (search.recentEntries[i] >= 0)
        {
            rows[n++] = i;
        }
    }
    return n;
}

[[nodiscard]] za::String lowered(const char* text)
{
    za::String s = text ? text : "";
    for (char& c : s)
    {
        c = (c >= 'A' && c <= 'Z') ? static_cast<char>(c - 'A' + 'a') : c;
    }
    return s;
}

[[nodiscard]] bool alnum(char c)
{
    return (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9');
}

// Letters swapped, missing, extra or wrong: at most `limit` of them (the optimal string alignment distance), else
// limit + 1.
[[nodiscard]] int editDistance(za::StringView a, za::StringView b, int limit)
{
    const int n = static_cast<int>(a.size());
    const int m = static_cast<int>(b.size());
    if (za::abs(n - m) > limit || n > 31 || m > 31)
    {
        return limit + 1;
    }
    int d[33][33];
    for (int i = 0; i <= n; i++)
    {
        d[i][0] = i;
    }
    for (int j = 0; j <= m; j++)
    {
        d[0][j] = j;
    }
    for (int i = 1; i <= n; i++)
    {
        int rowBest = limit + 1;
        for (int j = 1; j <= m; j++)
        {
            const int cost = a[i - 1] == b[j - 1] ? 0 : 1;
            d[i][j]        = q_min(q_min(d[i - 1][j] + 1, d[i][j - 1] + 1), d[i - 1][j - 1] + cost);
            if (i > 1 && j > 1 && a[i - 1] == b[j - 2] && a[i - 2] == b[j - 1])
            {
                d[i][j] = q_min(d[i][j], d[i - 2][j - 2] + 1);
            }
            rowBest = q_min(rowBest, d[i][j]);
        }
        if (rowBest > limit)
        {
            return limit + 1;
        }
    }
    return d[n][m];
}

// How well one word typed matches a text (lower case): 1 the whole text, 0.9 a word of it, 0.8 a word's start (less as
// the word goes on), 0.6 inside a word, 0.45 a word with one letter wrong (0.4 a word's start so), and, `fuzzy`, its
// letters in order (up to 0.3, by how close they are); 0 none.
[[nodiscard]] float wordMatch(const za::String& word, const za::String& text, bool fuzzy)
{
    if (word.empty() || text.empty())
    {
        return 0.f;
    }
    if (text == word)
    {
        return 1.f;
    }
    float                best = 0.f;
    const za::StringView t{text};
    const za::StringView w{word};
    for (za::SizeT i = 0; i < t.size();)
    {
        if (!alnum(t[i]))
        {
            i++;
            continue;
        }
        za::SizeT j = i;
        while (j < t.size() && alnum(t[j]))
        {
            j++;
        }
        const za::StringView part = t.substrByPosLen(i, j - i);
        if (part == w)
        {
            best = za::fmax(best, 0.9f);
        }
        else if (part.startsWith(w))
        {
            best = za::fmax(best, 0.8f - 0.1f * za::fmin(1.f, static_cast<float>(part.size() - w.size()) / 8.f));
        }
        else if (w.size() >= 4 && editDistance(part, w, 1) <= 1)
        {
            best = za::fmax(best, 0.45f);
        }
        else if (w.size() >= 5 && part.size() > w.size() && editDistance(part.substrByPosLen(0, w.size()), w, 1) <= 1)
        {
            best = za::fmax(best, 0.4f);
        }
        i = j;
    }
    if (best < 0.6f && t.find(w) != za::StringView::nPos)
    {
        best = 0.6f;
    }
    if (best < 0.3f && fuzzy && w.size() >= 3)
    {
        za::SizeT first = za::StringView::nPos, at = 0, k = 0;
        for (; at < t.size() && k < w.size(); at++)
        {
            if (t[at] == w[k])
            {
                first = k == 0 ? at : first;
                k++;
            }
        }
        if (k == w.size())
        {
            const float span = static_cast<float>(at - first);
            best             = za::fmax(best, 0.3f * static_cast<float>(w.size()) / span);
        }
    }
    return best;
}

// How well a name typed (its underscores kept) matches a cvar's whole name: 1 the name, 0.85 its end from an underscore
// ("gib_health"), 0.8 its start, 0.7 inside it, 0.45 the name with one letter wrong; 0 none.
[[nodiscard]] float cvarMatch(const za::String& token, const za::String& name)
{
    if (token.empty() || name.empty())
    {
        return 0.f;
    }
    if (token == name)
    {
        return 1.f;
    }
    const za::StringView n{name};
    const za::StringView t{token};
    if (n.size() > t.size() && n.endsWith(t) && n[n.size() - t.size() - 1] == '_')
    {
        return 0.85f;
    }
    if (n.startsWith(t))
    {
        return 0.8f;
    }
    if (n.find(t) != za::StringView::nPos)
    {
        return 0.7f;
    }
    return t.size() >= 6 && editDistance(n, t, 1) <= 1 ? 0.45f : 0.f;
}

// The entry's score for the words typed (0: one of them found nowhere); `byCvar`: found by its cvar's name (`tokens`:
// the text split at spaces only, underscores kept), below the labels' matches unless the name is typed in full.
// `byPath` false: the pages above not looked in (the page filter: every row of a page shares them; vr_menu_filter.inc).
[[nodiscard]] float searchScore(const SearchEntry&            e,
                                const za::Vector<za::String>& words,
                                const za::Vector<za::String>& tokens,
                                const za::String&             phrase,
                                bool&                         byCvar,
                                bool                          byPath = true)
{
    if (e.vrHidden && vrActive())
    {
        return 0.f; // (vrfps: a row never shown in VR is not found there either)
    }
    float total = 0.f;
    for (const za::String& w : words)
    {
        const float s = za::fmax(za::fmax(wordMatch(w, e.lowLabel, true), 0.55f * wordMatch(w, e.lowHelp, false)),
                                 za::fmax(byPath ? 0.4f * wordMatch(w, e.lowPath, true) : 0.f,
                                          0.5f * wordMatch(w, e.lowCvar, true)));
        if (s <= 0.f)
        {
            total = 0.f;
            break;
        }
        total += s;
    }
    total /= static_cast<float>(words.size());
    if (total > 0.f && e.lowLabel == phrase)
    {
        total += 0.6f;
    }
    else if (total > 0.f && e.lowLabel.startsWith(phrase))
    {
        total += 0.35f;
    }
    else if (total > 0.f && za::StringView{e.lowLabel}.find(za::StringView{phrase}) != za::StringView::nPos)
    {
        total += 0.2f;
    }
    // The cvar's name: each name typed found in it (a word without an underscore, in the words above too). An
    // underscore typed (no label has one): a cvar's name meant, the words' matches less.
    byCvar = false;
    if (za::anyOf(tokens.begin(), tokens.end(), [](const za::String& t) {
        return za::StringView{t}.find('_') != za::StringView::nPos;
    }))
    {
        total *= 0.8f;
    }
    if (!e.lowCvar.empty() && za::anyOf(tokens.begin(), tokens.end(), [](const za::String& t) {
        return za::StringView{t}.find('_') != za::StringView::nPos;
    }))
    {
        float named = 0.f;
        for (const za::String& t : tokens)
        {
            const float s = cvarMatch(t, e.lowCvar);
            if (s <= 0.f)
            {
                named = 0.f;
                break;
            }
            named += s;
        }
        named = 0.9f * named / static_cast<float>(tokens.size());
        named += tokens.size() == 1 && tokens[0] == e.lowCvar ? 0.9f : 0.f; // the whole name: first
        if (named > total)
        {
            total  = named;
            byCvar = true;
        }
    }
    // A synonym beats a partial or help match, but never the exact label.
    if (byPath && !e.lowCvar.empty())
    {
        static constexpr struct
        {
            const char* alias;
            const char* setting;
            float       score{1.42f};
        } aliases[] =
            {{"brightness", "gamma"},
             {"brightness", "vr_gamma"},
             {"smooth turning", "vr_menu_turning"},
             {"continuous turning", "vr_menu_turning"},
             {"continuous turning", "vr_snap_turn"},
             {"turn speed", "vr_turn_speed"},
             {"resolution", "vr_render_scale"},
             {"resolution", "vr_flat_render_scale"},
             {"resolution", "vr_flat_upscale", 1.36f},
             {"grass", "vr_menu_grass"},
             {"vegetation", "vr_menu_grass"},
             {"vegetation", "vr_grass_quality"},
             {"destruction", "vr_geomod"},
             {"unrestricted", "vr_geomod"},
             {"extreme", "vr_geomod"}, // (volname: vr_geomod 2 was named Extreme until beta 14)
             {"destructible walls", "vr_geomod"},
             {"geomodding", "vr_geomod"},
             {"shootable lights", "vr_shootlights"},
             {"destroyable lights", "vr_shootlights"},
             {"destructible lights", "vr_shootlights"},
             {"breakable lights", "vr_shootlights"},
             {"sound", "volume"},
             {"music", "bgmvolume"},
             {"turning speed", "vr_turn_speed"},
             {"field of view", "fov"},
             {"snap turning", "vr_menu_turning"}};
        for (const auto& a : aliases)
            if (phrase == a.alias && e.lowCvar == a.setting)
                total = za::fmax(total, a.score);
    }
    if (e.lowLabel == phrase)
        total = za::fmax(total, 2.f);
    if (total <= 0.f)
    {
        return 0.f;
    }
    total += e.isPage ? 0.05f : 0.f;                         // a page first among equals
    total += e.level <= menuLevel() ? 0.08f : 0.f;           // one shown now before one above Menu Detail
    total -= 0.002f * static_cast<float>(e.lowLabel.size()); // shorter labels first among equals
    total -= 0.01f * static_cast<float>(za::count(e.path.begin(), e.path.end(), '>')); // and nearer VR Settings
    return total;
}

// Every page reached from the VR Settings or the Advanced Settings (menuRoots) through the pages' links, breadth first
// (as menu paths, resolvePath), at Developer: each with the page whose link opens it, that link's label, the Menu
// Detail the way there needs, and the way there ("Advanced Settings > Combat"). Search's index and Save Default's menu
// paths (forEachSettingPath).
struct PageTree
{
    int         from[pageCount];
    const char* link[pageCount]{};
    int         needs[pageCount]{};
    int         queue[pageCount];
    int         queued{0};
    za::String  paths[pageCount]; // to each page, itself included
};

// The tree walked (levelOverride and tunablesPageUnfiltered set by the caller: every page and row). With `until`
// (Sys_DoubleTime), the walk stops once a page's build ends after it: false (the pages built so far stay built).
bool walkPageTree(PageTree& t, double until = 0.0)
{
    for (int& f : t.from)
    {
        f = -1;
    }
    for (const int root : menuRoots)
    {
        t.from[root]        = root;
        t.link[root]        = pages[root].title;
        t.needs[root]       = pages[root].level;
        t.queue[t.queued++] = root;
    }
    for (int q = 0; q < t.queued; q++)
    {
        const int p = t.queue[q];
        if (p == pageIndex(pageSearch) || p == pageIndex(pageChanged) || shortcutList(p))
        {
            continue;
        }
        for (const Item& item : items(p))
        {
            const bool isLink = item.kind == Item::Action && item.page >= 0 && item.page < pageCount && !item.actionArg;
            if (isLink && item.label && t.from[item.page] < 0)
            {
                t.from[item.page]   = p;
                t.link[item.page]   = item.label;
                t.needs[item.page]  = q_max(q_max(t.needs[p], item.level), pages[item.page].level);
                t.queue[t.queued++] = item.page;
            }
        }
        if (until > 0.0 && Sys_DoubleTime() > until)
        {
            return false;
        }
    }
    for (int q = 0; q < t.queued; q++)
    {
        const int p = t.queue[q];
        t.paths[p]  = isMenuRoot(p) ? za::String{pages[p].title} : t.paths[t.from[p]] + " > " + t.link[p];
    }
    return true;
}

// A row Search lists (and Save Default's menu paths name): a setting, a button, a key; not a link (its page is listed),
// a heading, a list's row or Menu Detail.
[[nodiscard]] bool indexedRow(const Item& item)
{
    const bool isLink = item.kind == Item::Action && item.page >= 0 && !item.actionArg;
    return !isLink && item.label && item.label[0] && selectable(item) && !item.wide && item.cvar != &vr_menu_level;
}

// Every page reached from the VR Settings or the Advanced Settings (menuRoots) and every row on it, at Developer (the
// pages built for it again as they are next shown), with the way there: the links' labels, breadth first (as menu
// paths, resolvePath).
void buildSearchIndex()
{
    search.index.clear();
    search.drag   = -1;
    const int was = levelOverride;
    levelOverride = LevelDeveloper;
#ifndef QVR_RELEASE
    tunablesPageUnfiltered = true; // the Tunables page's every row, whatever it shows (vr_menu_tunables.inc)
#endif
    PageTree tree;
    (void)walkPageTree(tree);
    const auto& from   = tree.from;
    const auto& link   = tree.link;
    const auto& needs  = tree.needs;
    const auto& queue  = tree.queue;
    const int   queued = tree.queued;
    const auto& paths  = tree.paths;
    // The Tunables pages (Search's filter row: SearchTunables).
    const auto onTunables = [](int p)
    {
#ifndef QVR_RELEASE
        return p == pageIndex(pageTunables) || tunablesTitle(p) != nullptr;
#else
        (void)p;
        return false;
#endif
    };
    for (int q = 0; q < queued; q++)
    {
        const int p = queue[q];
        if (p == pageIndex(pageSearch) || p == pageIndex(pageChanged) || shortcutList(p))
        {
            continue;
        }
        search.parent[p]    = from[p];
        search.pageEntry[p] = -1;
        if (p != PageMain)
        {
            search.pageEntry[p] = static_cast<int>(search.index.size());
            SearchEntry e;
            e.label    = link[p];
            e.path     = isMenuRoot(p) ? za::String{} : paths[from[p]]; // (Advanced Settings: its own root)
            e.page     = p;
            e.level    = needs[p];
            e.isPage   = true;
            e.tunable  = onTunables(p);
            e.lowLabel = lowered(link[p]);
            e.lowHelp  = lowered(pages[p].title);
            e.lowPath  = lowered(e.path.cStr());
            search.index.pushBack(ZA_MOVE(e));
        }
        const auto& rows = items(p);
        za::String  section;
        for (const Item& item : rows)
        {
            if (item.kind == Item::Header)
            {
                section          = item.label ? item.label : "";
                const auto split = za::StringView{section}.find('>');
                if (split > 0 && split != za::StringView::nPos &&
                    za::StringView{section}.substrByPosLen(0, split - 1) ==
                        za::StringView{section}.substrByPosLen(split + 2))
                    section = za::String{za::StringView{section}.substrByPosLen(0, split - 1)};
            }
            if (!indexedRow(item))
            {
                continue; // (links: their pages; the lists' rows: their own)
            }
            SearchEntry e;
            e.sourceRow = static_cast<int>(&item - &rows[0]);
            e.section   = section;
            e.label     = item.label;
            e.path      = paths[p];
            e.page      = p;
            e.level     = q_max(needs[p], item.level);
            e.vrHidden  = item.vrHidden;
            e.tunable   = onTunables(p);
            e.lowLabel  = lowered(item.label);
            e.lowHelp   = lowered(item.helpText);
            e.lowPath   = lowered(e.path.cStr());
            if (!section.empty())
                e.lowPath += za::String{" > "} + lowered(section.cStr());
            e.lowCvar = item.cvar ? lowered(item.cvar->name) : za::String{};
            e.cvar    = item.kind != Item::Action && item.kind != Item::Key ? item.cvar : nullptr;
            e.ranged  = e.cvar && itemRange(item, e.lo, e.hi);
            search.index.pushBack(ZA_MOVE(e));
        }
    }
    levelOverride = was;
#ifndef QVR_RELEASE
    tunablesPageUnfiltered = false;
#endif
    if (!search.recentLoaded)
    {
        searchLoadRecent();
    }
    searchResolveRecent();
    search.results.clear();
    search.stale = true;
}

[[nodiscard]] bool searchFilterPasses(const SearchEntry& e)
{
    if (search.filter == SearchGameplay)
        return e.level < LevelDeveloper && !e.tunable;
    return search.filter == SearchBoth || e.tunable == (search.filter == SearchTunables);
}

// The text typed (lower case: `phrase`) split into words (at spaces and punctuation) and tokens (at spaces and
// punctuation, but not at underscores: cvars' names), as searchScore takes them. Search's and the page filter's
// (vr_menu_filter.inc).
void splitQuery(const za::String& phrase, za::Vector<za::String>& words, za::Vector<za::String>& tokens)
{
    for (za::SizeT i = 0; i < phrase.size();)
    {
        const auto inName = [&](char c) { return alnum(c) || c == '_'; };
        while (i < phrase.size() && !inName(phrase[i]))
        {
            i++;
        }
        za::SizeT j = i;
        while (j < phrase.size() && inName(phrase[j]))
        {
            j++;
        }
        if (j > i)
        {
            tokens.pushBack(za::String{za::StringView{phrase}.substrByPosLen(i, j - i)});
        }
        i = j;
    }
    for (za::SizeT i = 0; i < phrase.size();)
    {
        while (i < phrase.size() && !alnum(phrase[i]))
        {
            i++;
        }
        za::SizeT j = i;
        while (j < phrase.size() && alnum(phrase[j]))
        {
            j++;
        }
        if (j > i)
        {
            words.pushBack(za::String{za::StringView{phrase}.substrByPosLen(i, j - i)});
        }
        i = j;
    }
}

void runSearch()
{
    search.stale = false;
    search.drag = search.hoverResult = -1;
    search.results.clear();
    search.resultScroll = 0;
    search.lag          = 0;
    search.barDrag      = false;
    if (ui().page == pageIndex(pageSearch))
        ui().lagPage = -1;
    search.focusResult = -1;
    za::Vector<za::String> words;
    za::Vector<za::String> tokens;
    const za::String       phrase = lowered(search.query.cStr());
    splitQuery(phrase, words, tokens);
    if (words.empty())
    {
        return;
    }
    for (int i = 0; i < static_cast<int>(search.index.size()); i++)
    {
        if (!searchFilterPasses(search.index[i]))
        {
            continue;
        }
        bool        byCvar = false;
        const float s      = searchScore(search.index[i], words, tokens, phrase, byCvar);
        if (s > 0.25f)
        {
            search.results.pushBack({i, s, byCvar});
        }
    }
    za::stableSort(search.results.begin(), search.results.end(), [](const SearchResult& a, const SearchResult& b) {
        return a.score > b.score;
    });
    // The same row reached twice (a label on two pages is two rows; the same page listed twice is one).
    za::Vector<SearchResult> kept;
    for (const SearchResult& r : search.results)
    {
        const SearchEntry& e     = search.index[r.entry];
        const bool         twice = za::anyOf(kept.begin(),
                                             kept.end(),
                                             [&](const SearchResult& k)
        {
            const SearchEntry& o = search.index[k.entry];
            return o.page == e.page && o.isPage == e.isPage && o.label == e.label && o.section == e.section &&
                   o.cvar == e.cvar;
        });
        if (!twice && static_cast<int>(kept.size()) < searchMaxResults)
        {
            kept.pushBack(r);
            if (static_cast<int>(kept.size()) == searchMaxResults)
                break;
        }
    }
    // Rank before grouping so a precise developer match survives the result cap.
    za::stableSort(kept.begin(), kept.end(), [](const SearchResult& a, const SearchResult& b) {
        return search.index[a.entry].level < LevelDeveloper && search.index[b.entry].level >= LevelDeveloper;
    });
    search.results = ZA_MOVE(kept);
}

// Opens the result's page on its row (raising Menu Detail to show it); Back from it: Search.
// Opens an entry's page on it (a result picked, or one of the recent list's), and notes it in the recent list.
void openEntry(int entry, bool remember = true)
{
    if (entry < 0 || entry >= static_cast<int>(search.index.size()))
    {
        return;
    }
    if (remember)
        searchNoteRecent(entry);
    const SearchEntry& e = search.index[entry];
    if (e.level > menuLevel())
    {
        Cvar_SetValueQuick(&vr_menu_level, static_cast<float>(e.level));
    }
    int                 target = e.page;
    const za::String    label  = e.label;
    const bool          isPage = e.isPage;
    const cvar_t* const cvar   = e.cvar;
#ifndef QVR_RELEASE
    if (target == pageIndex(pageTunables))
    {
        target = tunablesSearchTarget(target, cvar); // its submenu (any other: every row shown)
    }
#endif
    // Keep the search, selection and scroll on the stack, even for a result on the caller's page.
    navSyncTop();
    if (navTop() == pageIndex(pageSearch) && ui().nav.count < NavStack::capacity)
        ui().nav.places[ui().nav.count++] = target;
    else
        navPush(target);
    showPage(target);
    if (!isPage)
    {
        const auto& list = items(target);
        int         at   = -1;
        for (int i = 0; i < static_cast<int>(list.size()) && cvar; i++)
        {
            if (list[i].cvar == cvar && selectable(list[i]))
            {
                at = i; // its setting's row (a label can be on a page twice: the Tunables page's "Stiffness")
                break;
            }
        }
        for (int i = 0; i < static_cast<int>(list.size()); i++)
        {
            if (at >= 0 && i != at)
            {
                continue;
            }
            if (list[i].label && selectable(list[i]) && label == list[i].label)
            {
                if (list[i].folded)
                    setFolded(target, rowSection(list, i), false);
                ui().cursors[target] = i;
                ui().scrolls[target] = q_max(i - 3, 0);
                // (flashed and centred as the page is drawn: drawFlash, vr_menu_flash_time)
                ui().flashPage   = target;
                ui().flashRow    = i;
                ui().flashStart  = realtime;
                ui().flashCentre = true;
                Con_DPrintf("menu search: flash %s row %d\n", pages[target].title, i);
                if (list[i].kind == Item::Slider && colourRowOf(list[i].cvar) && !lockedItem(list[i]))
                {
                    openColourPop(list[i], &list, target, false); // (a colour's row: its picker open on it, colorrow)
                }
                break;
            }
        }
    }
    Con_DPrintf("menu search: \"%s\" opens %s%s%s (Back: results)\n",
                search.query.cStr(),
                pages[target].title,
                isPage ? "" : " on ",
                isPage ? "" : label.cStr());
    S_LocalSound("misc/menu2.wav");
}

void openResult(int r)
{
    if (r >= 0 && r < static_cast<int>(search.results.size()))
    {
        openEntry(search.results[r].entry);
    }
}

// The recent list's row `i` (of those shown) opened.
void openRecent(int i)
{
    int       rows[searchRecentMax];
    const int n = searchRecentShown(rows);
    if (i >= 0 && i < n)
    {
        openEntry(search.recentEntries[rows[i]]);
    }
}

// ----------------------------------------------------------------------------
// The page: layout and drawing
// ----------------------------------------------------------------------------

// What typeInSearch and mapsTypeIn take besides letters: a Backspace, the box cleared (a keyboard's Delete).
constexpr char keyBackspace = 8;
constexpr char keyClear     = 1;

struct SearchLayout
{
    float left, right, split; // the text box and the recent list from left to split, the results from split to right
    float boxY;               // the text box's middle
    float half;               // half a key's (and the box's) height, true pixels
    float k;                  // the canvas's row spacing (Painter's)
    float resultsTop, resultsBottom;
    int   visible{1}, track{0}, thumb{0};
    float cardHeight{32.f};
    bool  scrolls() const
    {
        return thumb > 0;
    }
    bool onBar(float x, float y) const
    {
        return scrolls() && x >= right && x <= right + 18.f && y >= resultsTop && y < resultsBottom;
    }
    float recentTop;     // the recent list under the text box: its title's line, its rows under it
    bool  filter{false}; // the filter row over the text box (searchPageLayout; the Map Library's page: none)
    float filterYc{0.f}; // its middle
    float filterX0[SearchFilterCount]{}, filterX1[SearchFilterCount]{}; // its buttons (SearchFilter)
};

constexpr float searchResultHeight = 32.f; // a result's two lines (menu y)

// The text box at the top of the left column (`boxHalf`: half its height, true pixels; `gap`: room under it, true
// pixels), the recent list right under it, the results right of them from `splitFraction` across. The page's own keys
// were under the box before the floating keyboard took their place (vr_vkeyboard.cpp, vrkeyboard): the results now
// have most of the width, the recent list the column's height.
[[nodiscard]] SearchLayout searchLayout(float maxWidth = 460.f, float splitFraction = 0.38f, float boxHalf = 8.5f, float gap = 1.f)
{
    const Layout    l = layout();
    drawtransform_t t;
    Draw_GetCanvasTransform(CANVAS_MENU, &t);
    float cLeft, ct, cr, cb;
    Draw_GetTransformBounds(&t, &cLeft, &ct, &cr, &cb);
    SearchLayout s;
    s.k     = za::fmax(1.f, -t.scale[1] * vid.guiheight / (t.scale[0] * vid.guiwidth));
    s.left  = za::fmax(cLeft + 4.f, 12.f); // (right of the corner's buttons)
    s.right = za::fmin(cr - 4.f, s.left + maxWidth);
    (void)columnEdges(s.left, s.right); // (the content column's full width: menulayout4, his item 16, no empty room left)
    s.split         = s.left + (s.right - s.left) * splitFraction;
    s.half          = boxHalf;
    s.boxY          = static_cast<float>(l.listTop) + s.half / s.k;
    s.resultsTop    = static_cast<float>(l.listTop);
    s.resultsBottom = static_cast<float>(l.helpTop) - 4.f; // (the help under them)
    s.recentTop     = s.boxY + (s.half + 6.f + 2.f * gap) / s.k;
    return s;
}

// Layout of Search including the filter row over the text box, at the
// results' top, and the box and the recent list a row lower.
[[nodiscard]] SearchLayout searchPageLayout()
{
    SearchLayout s    = searchLayout();
    const float  step = (2.f * s.half + 3.f) / s.k;
    s.filter          = true;
    s.filterYc        = s.boxY;
    s.boxY += step;
    s.recentTop += step;
    float total = 0.f;
    for (int i : searchFilters)
        total += 2.f + static_cast<float>(strlen(searchFilterTitle(i)));
    const float unit = (s.split - 6.f - s.left) / total;
    float       x    = s.left;
    for (int i : searchFilters)
    {
        s.filterX0[i] = x + 1.f;
        x += unit * (2.f + static_cast<float>(strlen(searchFilterTitle(i))));
        s.filterX1[i] = x - 1.f;
    }
    const float h = s.resultsBottom - s.resultsTop;
    const int   n = static_cast<int>(search.results.size());
    s.visible     = q_max(1, static_cast<int>(h / searchResultHeight));
    if (n > s.visible)
    {
        // Leave part of the next row visible without hiding any part of the last result at the end.
        s.visible    = q_max(1, static_cast<int>((h - 11.f) / searchResultHeight));
        s.cardHeight = CLAMP(30.f, (h - 12.f) / s.visible, 36.f);
        s.track      = q_max(2, static_cast<int>(h / 8.f));
        s.thumb      = CLAMP(2, static_cast<int>(s.track * s.visible / static_cast<float>(n) + .5f), s.track);
        s.right -= 16.f;
    }
    return s;
}

void searchScrollBar(const SearchLayout& s, float y)
{
    const int most = q_max(0, static_cast<int>(search.results.size()) - s.visible);
    search.resultScroll = CLAMP(0,
                                static_cast<int>(
                                    (y - s.resultsTop - s.thumb * 4.f) * most / q_max(1, (s.track - s.thumb) * 8) + .5f),
                                most);
    search.focusResult = search.hoverResult = -1;
    ui().lagPage                            = -1;
}

[[nodiscard]] int searchFilterAt(const SearchLayout& s, float x, float y)
{
    const float h = (s.half + 1.5f) / s.k;
    for (int i : searchFilters)
    {
        if (x >= s.filterX0[i] - 1.f && x <= s.filterX1[i] + 1.f && y >= s.filterYc - h && y <= s.filterYc + h)
        {
            return i;
        }
    }
    return -1;
}

// The filter row's choice made: the results again at once.
void searchSetFilter(int f)
{
    search.filter = CLAMP(0, f, SearchFilterCount - 1);
    runSearch();
}

// The recent list's rows that fit above the help (the Map Library's page has none: it reuses the layout).
[[nodiscard]] int searchRecentRows(const SearchLayout& s)
{
    return CLAMP(0, static_cast<int>((s.resultsBottom - s.recentTop - 8.f) / searchRecentHeight), searchRecentMax);
}

[[nodiscard]] float searchRecentY(const SearchLayout& s, int i)
{
    return s.recentTop + 8.f + searchRecentHeight * static_cast<float>(i);
}

// The recent list's row (of those shown) under a spot (-1: none).
[[nodiscard]] int searchRecentAt(const SearchLayout& s, float x, float y)
{
    int       rows[searchRecentMax];
    const int n = q_min(searchRecentShown(rows), searchRecentRows(s));
    if (x < s.left || x > s.split - 6.f || y < searchRecentY(s, 0) - 2.f)
    {
        return -1;
    }
    const int i = static_cast<int>((y - searchRecentY(s, 0) + 2.f) / searchRecentHeight);
    return i >= 0 && i < n ? i : -1;
}

[[nodiscard]] int searchResultAt(const SearchLayout& s, float x, float y)
{
    const float local = y - s.resultsTop - search.lag;
    if (x < s.split || x >= s.right || y < s.resultsTop || y >= s.resultsBottom)
        return -1;
    const int delta = static_cast<int>(za::floor(local / s.cardHeight));
    if (local - delta * s.cardHeight > 30.f)
        return -1;
    const int r = search.resultScroll + delta;
    return r >= 0 && r < static_cast<int>(search.results.size()) ? r : -1;
}

// Text in `size`-pixel letters from x, no wider than `width` (cut with "..").
void searchText(float x, float y, float size, float width, const char* text, bool white)
{
    const int fit = q_max(static_cast<int>(width / size), 0);
    const int n   = static_cast<int>(strlen(text));
    for (int i = 0; i < n && i < fit; i++)
    {
        const char c = n > fit && i >= fit - 2 ? '.' : text[i];
        Draw_CharacterEx(x + size * static_cast<float>(i), y, size, size, white ? c : (c | 128));
    }
}

// A letter typed into the box (textedit: at the caret, in place of the selection), a Backspace, the box cleared.
void typeInSearch(char ch)
{
    if (ch == keyBackspace)
    {
        textedit::key(search.query, search.edit, searchMaxQuery, K_BACKSPACE, true);
    }
    else if (ch == keyClear)
    {
        search.query = za::String{};
        search.edit  = textedit::StringField{};
    }
    else
    {
        textedit::typeChar(search.query, search.edit, searchMaxQuery, ch);
    }
    runSearch();
}

// A key for the box (textedit, vr_textedit.h): true when it took it. Left and Right move the caret while nothing on
// the page is picked (else they move between the rows); Home, End, Backspace, Delete and Ctrl's keys always.
bool searchEditKey(int key)
{
    const bool rowPicked = search.focusResult >= 0 || search.focusRecent >= 0 || search.focusFilter >= 0;
    const int  r = textedit::key(search.query, search.edit, searchMaxQuery, key, !rowPicked && !search.query.empty());
    if (r == TEXTEDIT_CHANGED)
    {
        runSearch();
    }
    return r != TEXTEDIT_IGNORED;
}

// Resolve by identity, never retain a pointer into a page across a rebuild.
const Item* searchSource(int r)
{
    if (r < 0 || r >= static_cast<int>(search.results.size()))
        return nullptr;
    const auto& e = search.index[search.results[r].entry];
    if (!e.cvar || slotValue(*e.cvar))
        return nullptr;
    const int was = levelOverride;
    levelOverride = LevelDeveloper;
#ifndef QVR_RELEASE
    const bool unfiltered  = tunablesPageUnfiltered;
    tunablesPageUnfiltered = true;
#endif
    const auto& rows = items(e.page);
    levelOverride    = was;
#ifndef QVR_RELEASE
    tunablesPageUnfiltered = unfiltered;
#endif
    if (e.sourceRow < 0 || e.sourceRow >= static_cast<int>(rows.size()))
        return nullptr;
    const Item& item = rows[e.sourceRow];
    if (item.cvar != e.cvar || !item.label || e.label != item.label)
        return nullptr;
    return canFavorite(item, e.page) ? &item : nullptr;
}

bool searchEditable(const Item& item)
{
    return (item.kind == Item::Slider && !colourRowOf(item.cvar)) || (item.kind == Item::Cycle && !item.choices.empty()) ||
           (item.kind == Item::Classic && !M_Options_Opens(item.arg));
}

const Item* searchControl(int r)
{
    const Item* item = searchSource(r);
    return item && searchEditable(*item) ? item : nullptr;
}

int searchControlX(const SearchLayout& s)
{
    return static_cast<int>(s.right - q_min(164.f, (s.right - s.split) * .54f));
}

float searchCardY(const SearchLayout& s, int r)
{
    return s.resultsTop + search.lag + s.cardHeight * static_cast<float>(r - search.resultScroll);
}

// Lay out from the leaf so the subsection survives even on a narrow panel.
// A page chip opens that ancestor. The last chip opens the exact setting.
int searchTrail(const SearchLayout& s, int r, float mx, float my, bool paint)
{
    const auto& e     = search.index[search.results[r].entry];
    const float y     = searchCardY(s, r) + 22.f;
    float       left  = s.split + 6.f;
    const float right = s.right - 4.f;
    struct Chip
    {
        const char* text;
        int         entry;
        float       width;
    };
    Chip            chips[12];
    int             n    = 0;
    float           used = 0;
    constexpr float size = 6.f;
    char            tail[96];
    const auto      add = [&](const char* label, int entry)
    {
        if (n >= 12)
            return false;
        float w = 8.f + size * static_cast<float>(strlen(label));
        if (used + w > right - left)
        {
            if (n)
                return false;
            const int len = CLAMP(1, static_cast<int>((right - left - 8.f) / size) - 2, 92);
            q_snprintf(tail, sizeof(tail), "..%s", label + q_max(0, static_cast<int>(strlen(label)) - len));
            label = tail;
            w     = 8.f + size * static_cast<float>(strlen(label));
        }
        chips[n++] = {label, entry, w};
        used += w + 2.f * size;
        return true;
    };
    if (!e.section.empty())
        add(e.section.cStr(), search.results[r].entry);
    int page = e.isPage ? search.parent[e.page] : e.page;
    if (!e.section.empty() && e.section == pages[page].title)
        page = search.parent[page];
    while (page >= 0)
    {
        const int   entry = search.pageEntry[page];
        const char* title = entry >= 0 ? search.index[entry].label.cStr() : pages[page].title;
        if (!add(title, entry) || search.parent[page] == page)
            break;
        page = search.parent[page];
    }
    int hit = -1;
    for (int i = n - 1; i >= 0; --i)
    {
        const auto& c   = chips[i];
        const bool  hot = mx >= left && mx < left + c.width && za::fabs(my - y) <= 6.f;
        if (hot)
            hit = c.entry >= 0 ? c.entry : -2;
        if (paint)
            menuui::drawCrumbChip(left, left + c.width, y, size * .5f + 1.5f, size, 4.f, c.text, hot, i == 0, i != 0);
        left += c.width + 2.f * size;
    }
    return hit;
}

void drawSearch()
{
    if (search.index.empty())
    {
        buildSearchIndex(); // (opened another way than its button: the menu reopened on it, menu_vr)
    }
    if (search.stale)
        runSearch();
    if (!Key_Seat()->down[K_MOUSE1])
        search.drag = -1;
    const SearchLayout       s = searchPageLayout();
    const menupaint::Painter p;
    namespace colors = menupaint::colors;
    const Layout l   = layout();
    if (pageTitleDrawn()) // (under the breadcrumb trail: named by its last crumb, menunav4)
    {
        M_PrintWhite((320 - 8 * 6) / 2, pageTitleTop(l.top), "Search");
    }

    // The filter row: the choice lit, a bar under its label.
    if (s.filter)
    {
        for (int i : searchFilters)
        {
            const bool hot    = search.hoverFilter == i || search.focusFilter == i;
            const bool chosen = search.filter == i;
            p.rounded(s.filterX0[i], s.filterX1[i], s.filterYc, s.half, 3.f, hot || chosen ? colors::highlightEdge : colors::boxBorder);
            p.rounded(s.filterX0[i] + 1.f,
                      s.filterX1[i] - 1.f,
                      s.filterYc,
                      s.half - 1.f,
                      2.f,
                      hot ? colors::buttonHover : colors::boxFill);
            const char* label = searchFilterTitle(i);
            const float size  = q_min(8.f, (s.filterX1[i] - s.filterX0[i] - 7.f) / static_cast<float>(strlen(label)));
            const float w     = size * static_cast<float>(strlen(label));
            searchText((s.filterX0[i] + s.filterX1[i] - w) * 0.5f,
                       s.filterYc - size * .6f,
                       size,
                       s.filterX1[i] - s.filterX0[i],
                       label,
                       hot || chosen);
            if (chosen)
            {
                p.rect(s.filterX0[i] + 6.f, s.filterX1[i] - 6.f, s.filterYc + (s.half - 2.5f) / s.k, 0.8f, colors::fill);
            }
        }
    }

    // The text box: what is typed, a cursor after it.
    p.rounded(s.left, s.split - 6.f, s.boxY, s.half, 3.f, colors::boxBorder);
    p.rounded(s.left + 1.f, s.split - 7.f, s.boxY, s.half - 1.f, 2.f, colors::boxFill);
    const float textWidth = s.split - 6.f - s.left - 12.f;
    if (search.query.empty())
    {
        searchText(s.left + 5.f, s.boxY - 4.f, 8.f, textWidth, "Type a setting's name...", false);
    }
    else
    {
        textedit::drawString(search.query, search.edit, s.left + 5.f, s.boxY - 4.f, 8.f, textWidth); // (textedit)
    }

    // The recent list: what was opened last, the latest first; each label, and the page it is on in small letters.
    {
        int         rows[searchRecentMax];
        const int   n     = q_min(searchRecentShown(rows), searchRecentRows(s));
        const float width = s.split - 6.f - s.left;
        if (searchRecentRows(s) > 0)
        {
            searchText(s.left, s.recentTop, 6.f, width, n > 0 ? "Opened recently:" : "Opened recently: none yet", false);
        }
        for (int i = 0; i < n; i++)
        {
            const SearchEntry& e   = search.index[search.recentEntries[rows[i]]];
            const float        y   = searchRecentY(s, i);
            const bool         hot = search.hoverRecent == i || search.focusRecent == i;
            p.rounded(s.left, s.split - 6.f, y + 3.5f, 5.f * s.k, 2.f, hot ? colors::buttonHover : colors::boxFill);
            if (hot)
            {
                p.rounded(s.left - 1.f, s.split - 5.f, y + 3.5f, 6.f * s.k, 2.f, colors::listHover);
            }
            za::StringView  where{e.section.empty() ? e.path : e.section};
            const za::SizeT cut = where.rfind('>');
            if (cut != za::StringView::nPos && cut + 2 <= where.size())
            {
                where.removePrefix(cut + 2); // the page it is on (a page: the one linking it)
            }
            char name[64];
            q_snprintf(name, sizeof(name), "%s%s", e.label.cStr(), e.isPage ? " >" : "");
            const float whereWidth = q_min(5.f * static_cast<float>(where.size()), width * 0.4f);
            const float nameWidth  = width - 8.f - whereWidth - 6.f;
            const float nameSize = za::fmax(5.f, za::fmin(7.f, nameWidth / q_max(static_cast<float>(strlen(name)), 1.f)));
            searchText(s.left + 4.f, y + (7.f - nameSize), nameSize, nameWidth, name, true);
            char page[64];
            q_snprintf(page, sizeof(page), "%.*s", static_cast<int>(q_min(where.size(), sizeof(page) - 1)), where.data());
            searchText(s.split - 10.f - whereWidth, y + 2.f, 5.f, whereWidth, page, false);
        }
    }

    // The results: the label, and under it in small letters the pages it is on (the last of them if long), and the
    // Menu Detail it needs if above the one shown.
    const float x0        = s.split + 2.f;
    const float width     = s.right - x0;
    search.visibleResults = s.visible;
    const int n           = static_cast<int>(search.results.size());
    if (n == 0)
    {
        searchText(x0,
                   s.resultsTop + 2.f,
                   6.f,
                   width,
                   search.query.empty()              ? "Results show here"
                   : search.filter == SearchCvars    ? "Nothing found (Show: Cvars)"
                   : search.filter == SearchTunables ? "Nothing found (Show: Tunables)"
                                                     : "Nothing found",
                   false);
    }
    search.resultScroll = CLAMP(0, search.resultScroll, q_max(0, n - s.visible));
    search.lag = scrollLag(n, search.resultScroll, static_cast<int>(s.resultsBottom - s.resultsTop), [&](int a, int b) {
        return static_cast<int>(za::round((b - a) * s.cardHeight));
    });
    if (!Key_Seat()->down[K_MOUSE1])
        search.barDrag = false;
    if (search.focusResult < 0 && !search.barDrag && search.drag < 0 && !ui().dropDown.open && menuui::pointerOn(true))
        search.hoverResult = searchResultAt(s, m_mousex, m_mousey);
    Draw_SetClipRect(s.split, s.resultsTop, s.right - s.split, s.resultsBottom - s.resultsTop);
    for (int r = q_max(0, search.resultScroll - q_max(0, search.lag) / static_cast<int>(s.cardHeight) - 1); r < n; ++r)
    {
        const SearchEntry& e = search.index[search.results[r].entry];
        const float        y = searchCardY(s, r);
        if (y >= s.resultsBottom)
            break;
        if (y + 30.f <= s.resultsTop)
            continue;
        const bool hot     = search.hoverResult == r || (search.hoverResult < 0 && search.focusResult == r);
        const bool dev     = e.level >= LevelDeveloper;
        const bool partial = y + 30.f > s.resultsBottom;
        if (partial)
            pushRowColor(1.f, 1.f, 1.f, .55f);
        p.rounded(x0 - 2.f,
                  s.right,
                  y + 15.f,
                  15.f * s.k,
                  3.f,
                  hot ? glm::vec4{.54f, .15f, .09f, .95f} : glm::vec4{.17f, .035f, .023f, .85f});
        p.rounded(x0 - 1.f,
                  s.right - 1.f,
                  y + 15.f,
                  14.f * s.k,
                  2.f,
                  hot ? glm::vec4{.17f, .045f, .03f, .94f} : glm::vec4{.052f, .018f, .012f, .92f});
        if (dev)
            searchText(s.right - 22.f, y + 5.f, 6.f, 20.f, "Dev", true);
        const Item* item       = searchSource(r);
        const int   vx         = searchControlX(s);
        const float labelX     = x0 + (item ? 17.f : 4.f);
        const float labelWidth = (item ? vx - 17.f : s.right - (dev ? 24.f : 4.f)) - labelX;
        if (item)
        {
            drawFavorite(*item, vx - 9.f, y + 8.f, hot);
            if (rowChanged(*item))
                M_PrintWhite(static_cast<int>(x0 + 4.f), static_cast<int>(y + 4.f), "*");
        }
        const char* mode = e.lowCvar == "vr_render_scale"        ? " (Headset)"
                           : e.lowCvar == "vr_flat_render_scale" ? " (Desktop)"
                                                                 : "";
        char        name[192];
        q_snprintf(name, sizeof(name), "%s%s%s", e.label.cStr(), mode, e.isPage ? " >" : "");
        const float size = CLAMP(5.f, labelWidth / q_max(1.f, static_cast<float>(strlen(name))), 8.f);
        searchText(labelX, y + 8.f - size * .5f, size, labelWidth, name, true);
        if (item && searchEditable(*item))
        {
            const bool dim = lockedItem(*item) || otherModeItem(*item);
            if (dim)
                pushRowColor(1.f, 1.f, 1.f, .5f);
            int       end = vx, widest = vx;
            const int top = static_cast<int>(y + 4.f);
            drawItemValue(*item, vx, top, top, 8, false, end, widest, static_cast<int>(s.right) - vx - (dev ? 24 : 4));
            if (dim)
                GL_PopCanvasColor();
        }
        searchTrail(s, r, search.hoverResult == r ? m_mousex : s.left, m_mousey, true);
        if (partial)
            GL_PopCanvasColor();
    }
    Draw_ResetClipping();
    if (s.scrolls())
    {
        const int top    = static_cast<int>(s.resultsTop);
        const int offset = static_cast<int>(search.resultScroll * 8.f * (s.track - s.thumb) / (n - s.visible) + .5f);
        VR_MenuScrollbarState(search.barDrag ? 2 : s.onBar(m_mousex, m_mousey) ? 1 : 0, top, top + s.track * 8);
        M_DrawTextBox(scrollbarSpot() - 4, top + offset - 4, 0, s.thumb - 1);
        char more[32];
        q_snprintf(more,
                   sizeof(more),
                   "%d-%d of %d",
                   search.resultScroll + 1,
                   q_min(search.resultScroll + search.visibleResults, n),
                   n);
        searchText(s.right - 5.f * static_cast<float>(strlen(more)), s.resultsTop - 7.f, 5.f, width, more, false);
    }

    const int selected = search.hoverResult >= 0 ? search.hoverResult : search.focusResult;
    if (selected >= 0 && selected < n)
    {
        const auto& e = search.index[search.results[selected].entry];
        drawHelp(va("%s%s%s%s%s%s%s%s",
                    e.path.cStr(),
                    e.section.empty() ? "" : " > ",
                    e.section.cStr(),
                    e.path.empty() ? "" : " > ",
                    e.label.cStr(),
                    e.cvar ? " = " : "",
                    e.cvar ? e.cvar->string : "",
                    search.results[selected].byCvar ? va(" (%s)", e.lowCvar.cStr()) : ""));
        return;
    }
    drawHelp(search.focusFilter >= 0 || search.hoverFilter >= 0
                 ? "Gameplay excludes Developer tools and tunables. All includes every menu detail level."
             : search.focusRecent >= 0 || search.hoverRecent >= 0
                 ? "Opened recently, the latest first: pick one to open its page on it again, as a result. Kept across "
                   "starts (quakevr/search_recent.txt)."
             : n == 0 || (search.focusResult < 0 && search.hoverResult < 0)
                 ? "Type to search. Drag a slider or click a value to edit it. Select a label to open its page."
                 : "Use Left and Right to adjust a selected value. Enter opens its page.");
}

// ----------------------------------------------------------------------------
// The page: input
// ----------------------------------------------------------------------------

void searchScrollTo(int r)
{
    search.resultScroll = CLAMP(0,
                                search.resultScroll,
                                q_max(static_cast<int>(search.results.size()) - search.visibleResults, 0));
    if (r >= 0)
    {
        search.resultScroll = r < search.resultScroll                            ? r
                              : r >= search.resultScroll + search.visibleResults ? r - search.visibleResults + 1
                                                                                 : search.resultScroll;
    }
}

// The sticks' selection moved: the filter row (a development build's) over the recent list (left of the results) and
// the results (right); up from the top: the corner's buttons.
void searchMove(int dx, int dy)
{
    const SearchLayout s       = searchPageLayout();
    const int          results = static_cast<int>(search.results.size());
    int                recentRows[searchRecentMax];
    const int          recents = q_min(searchRecentShown(recentRows), searchRecentRows(s));
    const auto         toTop   = [&]()
    {
        if (s.filter)
        {
            search.focusFilter = 0;
        }
        else
        {
            menuui::focusToolbar(-1); // up from the top: the corner's buttons
        }
    };
    if (search.focusFilter >= 0)
    {
        if (dx != 0)
        {
            int next = search.focusFilter + dx;
#ifdef QVR_RELEASE
            next = search.focusFilter + dx * SearchGameplay;
#endif
            if (next >= 0 && next < SearchFilterCount)
            {
                search.focusFilter = next;
            }
            else if (dx > 0 && results > 0)
            {
                search.focusFilter = -1;
                search.focusResult = search.resultScroll;
            }
        }
        else if (dy > 0 && (recents > 0 || results > 0))
        {
            search.focusFilter                                      = -1;
            (recents > 0 ? search.focusRecent : search.focusResult) = recents > 0 ? 0 : search.resultScroll;
        }
        else if (dy < 0)
        {
            search.focusFilter = -1;
            menuui::focusToolbar(-1); // up from the filter row: the corner's buttons
        }
        return;
    }
    if (search.focusRecent >= 0)
    {
        if (dx > 0 && results > 0)
        {
            search.focusRecent = -1;
            search.focusResult = search.resultScroll;
        }
        else if (dy < 0 && search.focusRecent == 0)
        {
            search.focusRecent = -1;
            toTop();
        }
        else if (dy != 0)
        {
            search.focusRecent = CLAMP(0, search.focusRecent + dy, q_max(recents - 1, 0));
        }
        return;
    }
    if (search.focusResult >= 0)
    {
        if (dx < 0 && recents > 0)
        {
            search.focusResult = -1;
            search.focusRecent = 0;
            return;
        }
        if (dy < 0 && search.focusResult == 0)
        {
            search.focusResult = -1;
            toTop();
            return;
        }
        search.focusResult = CLAMP(0, search.focusResult + dy, q_max(results - 1, 0));
        searchScrollTo(search.focusResult);
        return;
    }
    // Nothing selected yet: the first result, else the recent list's first.
    if (results > 0)
    {
        search.focusResult = search.resultScroll;
    }
    else if (recents > 0)
    {
        search.focusRecent = 0;
    }
}

bool searchCombo(const SearchLayout& s, int r)
{
    const Item* item = searchControl(r);
    if (!item || !opensDropDown(*item))
        return false;
    if (!lockedItem(*item))
        openDropDown(*item, r, searchControlX(s), static_cast<int>(searchCardY(s, r) + 4.f), static_cast<int>(s.right));
    return true;
}

void searchKey(int key, bool repeat = false)
{
    const SearchLayout s = searchPageLayout();
    switch (key)
    {
        case K_ESCAPE:
        case K_BBUTTON:
        case K_MOUSE2:
        case K_MOUSE4:
            goBack();
            return;
        default:
            break;
    }
    if ((key == K_LEFTARROW || key == K_RIGHTARROW) && search.focusResult >= 0)
    {
        if (const Item* item = searchControl(search.focusResult))
        {
            change(*item, key == K_LEFTARROW ? -1 : 1);
            return;
        }
    }
    if (search.focusResult >= 0 && search.focusResult < static_cast<int>(search.results.size()) &&
        (favoriteKey(key) || key == K_DEL))
    {
        const int r = search.focusResult;
        if (!repeat)
            if (const auto* item = searchSource(r))
                shortcutAction(*item, favoriteKey(key), key == K_DEL, search.index[search.results[r].entry].page);
        return;
    }
    if (searchEditKey(key))
    {
        return;
    }
    switch (key)
    {
        case K_UPARROW:
            searchMove(0, -1);
            S_LocalSound("misc/menu1.wav");
            return;
        case K_DOWNARROW:
            searchMove(0, 1);
            S_LocalSound("misc/menu1.wav");
            return;
        case K_LEFTARROW:
            searchMove(-1, 0);
            S_LocalSound("misc/menu1.wav");
            return;
        case K_RIGHTARROW:
            searchMove(1, 0);
            S_LocalSound("misc/menu1.wav");
            return;
        case K_MWHEELUP:
        case K_MWHEELDOWN:
            search.focusResult = -1;
            search.resultScroll += (key == K_MWHEELUP ? -1 : 1) * q_max(1, menuui::wheelRows(search.visibleResults));
            searchScrollTo(-1);
            return;
        case K_ENTER:
        case K_KP_ENTER:
            // A keyboard's Enter: the filter, recent row or result picked, else the first result.
            if (search.focusFilter >= 0)
            {
                searchSetFilter(search.focusFilter);
                S_LocalSound("misc/menu1.wav");
                return;
            }
            if (search.focusRecent >= 0)
            {
                openRecent(search.focusRecent);
                return;
            }
            if (!searchCombo(s, search.focusResult))
                openResult(search.focusResult >= 0 ? search.focusResult : 0);
            return;
        case K_ABUTTON:
            if (search.focusFilter >= 0)
            {
                searchSetFilter(search.focusFilter);
                S_LocalSound("misc/menu1.wav");
            }
            else if (search.focusRecent >= 0)
            {
                openRecent(search.focusRecent);
            }
            else if (search.focusResult >= 0)
            {
                if (!searchCombo(s, search.focusResult))
                    openResult(search.focusResult);
            }
            return;
        case K_MOUSE1:
            if (s.onBar(m_mousex, m_mousey))
            {
                search.barDrag = true;
                searchScrollBar(s, m_mousey);
                return;
            }
            if (textedit::mouseDown(search.query, search.edit, searchMaxQuery, m_mousex, m_mousey))
            {
                search.focusResult = search.focusRecent = search.focusFilter = -1; // (the box's: Left and Right its caret's)
                return;
            }
            if (const int filter = searchFilterAt(s, m_mousex, m_mousey); filter >= 0)
            {
                searchSetFilter(filter);
                S_LocalSound("misc/menu1.wav");
                return;
            }
            if (const int recent = searchRecentAt(s, m_mousex, m_mousey); recent >= 0)
            {
                openRecent(recent);
                return;
            }
            if (const int r = searchResultAt(s, m_mousex, m_mousey); r >= 0)
            {
                const int hit = searchTrail(s, r, m_mousex, m_mousey, false);
                if (hit == -2)
                {
                    openFromAnywhere(PageMain);
                    return;
                }
                if (hit >= 0)
                {
                    openEntry(hit);
                    return;
                }
                const int vx = searchControlX(s);
                if (m_mousey < searchCardY(s, r) + 15.f && !repeat)
                {
                    if (const auto* item = searchSource(r))
                        if (shortcutAction(*item,
                                           za::fabs(m_mousex - (vx - 9.f)) <= 6.f,
                                           za::fabs(m_mousex - (s.split + 10.f)) <= 6.f,
                                           search.index[search.results[r].entry].page))
                            return;
                }
                if (m_mousex >= vx - 3 && m_mousey < searchCardY(s, r) + 15.f)
                {
                    if (const Item* item = searchControl(r))
                    {
                        if (searchCombo(s, r))
                            return;
                        if (item->kind == Item::Slider || classicBar(*item))
                        {
                            search.drag = r;
                            setSliderAt(*item, midPos + m_mousex - vx);
                        }
                        else
                            change(*item, 1);
                        return;
                    }
                }
                openResult(r);
            }
            return;
        default:
            return; // (typing: VR_Menu_Char)
    }
}

void searchMouse(float x, float y)
{
    textedit::mouseMove(search.query, search.edit, searchMaxQuery, x); // (a drag in the box: its selection)
    const SearchLayout s = searchPageLayout();
    if (search.barDrag && Key_Seat()->down[K_MOUSE1])
    {
        searchScrollBar(s, y);
        return;
    }
    search.barDrag = false;
    if (search.drag >= 0 && Key_Seat()->down[K_MOUSE1])
    {
        if (const Item* item = searchControl(search.drag))
            setSliderAt(*item, midPos + x - searchControlX(s));
        return;
    }
    search.drag      = -1;
    const int filter = searchFilterAt(s, x, y);
    const int result = filter >= 0 ? -1 : searchResultAt(s, x, y);
    const int recent = result >= 0 || filter >= 0 ? -1 : searchRecentAt(s, x, y);
    if ((result >= 0 && result != search.hoverResult) || (recent >= 0 && recent != search.hoverRecent) ||
        (filter >= 0 && filter != search.hoverFilter))
    {
        search.focusResult = search.focusRecent = search.focusFilter = -1; // the laser's now
        if (ui_mouse_sound.value)
        {
            S_LocalSound("misc/menu1.wav");
        }
    }
    search.hoverResult = result;
    search.hoverRecent = recent;
    search.hoverFilter = filter;
}

// Search, from any menu (the corner's button): the text as it was left, the results again (the pages may have
// changed).
void openSearchPage()
{
    const int target = pageIndex(pageSearch);
    if (m_state == m_vr && ui().page == target)
    {
        S_LocalSound("misc/menu1.wav");
        return;
    }
    buildSearchIndex();
    runSearch();
    search.hoverResult = search.hoverRecent = search.hoverFilter = -1;
    search.focusResult = search.focusRecent = search.focusFilter = -1;
    openFromAnywhere(target); // (Back: where it was opened from)
}

// menu_vr recent [clear]: the recent list (SRECENT: its row shown, or "-" when no longer found; the label, the path;
// where it is drawn while Search is shown, its middle in menu coordinates, for vr_mock_laser / vr_mock_mouse), or the
// list cleared.
void searchRecentCommand(bool clear)
{
    if (search.index.empty())
    {
        buildSearchIndex();
    }
    if (clear)
    {
        search.recent.clear();
        searchResolveRecent();
        searchSaveRecent();
    }
    const SearchLayout s     = searchPageLayout();
    int                shown = 0;
    for (int i = 0; i < static_cast<int>(search.recent.size()); i++)
    {
        const int entry = search.recentEntries[i];
        if (entry < 0)
        {
            Con_Printf("SRECENT|-|%s\n", search.recent[i].cStr());
            continue;
        }
        const SearchEntry& e = search.index[entry];
        Con_Printf("SRECENT|%d|%s|%s|%.0f %.0f\n",
                   shown,
                   e.label.cStr(),
                   e.path.cStr(),
                   (s.left + s.split - 6.f) * 0.5f,
                   searchRecentY(s, shown) + 3.5f);
        shown++;
    }
    Con_Printf("SRECENT %d kept, %d shown (room for %d); first result at %.0f %.0f\n",
               static_cast<int>(search.recent.size()),
               shown,
               searchRecentRows(s),
               (s.split + s.right) * 0.5f,
               s.resultsTop + 4.f);
}
