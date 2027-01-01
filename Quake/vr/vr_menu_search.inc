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

// A text's words (vr_menu_search.inc's vocabulary, SearchState::words) and its letters: what the match reads.
struct SearchText
{
    int     first{0}; // in SearchState::texts
    int     count{0};
    za::U64 letters{0};    // a bit a letter and digit in it (letterBit)
    bool    single{false}; // the text is its one word, nothing else
};

// Where rows are: the pages above them and their section, one for all the rows there.
struct SearchPlace
{
    za::String path; // the pages above, from their root (menuRoots): "Advanced Settings > Combat"
    za::String section;
    za::String lowPath; // both, lower case, for matching
    SearchText pathWords;
    int        depth{0}; // the path's '>'
};

struct SearchEntry
{
    za::String    label;    // the row's label, or the page's title
    za::String    lowLabel; // lower case, for matching
    za::String    lowCvar;
    SearchText    labelWords, helpWords, cvarWords;
    int           place{0}; // SearchState::places
    int           sourceRow{-1};
    const cvar_t* cvar{nullptr}; // a setting's row: its cvar (menu::forEachSettingPath)
    int           page{-1};      // where it is (a page: itself)
    int           level{0};      // the Menu Detail it shows from
    bool          isPage{false};
    bool          vrHidden{false}; // a row never shown in VR (Item::vrHidden, vrfps): not found while a headset runs
    bool  tunable{false}; // on the Tunables pages (a development build's: vr_menu_tunables.inc), the page itself too
    bool  ranged{false};  // a slider's or a cycle's row: the values it can set, lo..hi (menu::forEachSettingRange)
    float lo{0.f};
    float hi{0.f};

    [[nodiscard]] const za::String& path() const;
    [[nodiscard]] const za::String& section() const;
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

// How long Search's parts take (menu_vr searchcost: the longest, the total; vr_menu_search_test.inc).
enum SearchTimed
{
    SearchOpen,  // the page opened (openSearchPage)
    SearchIndex, // the index built at once, or one step of it
    SearchFind,  // the results found (runSearch)
    SearchDraw,  // the page drawn
    SearchTimedCount
};
constexpr const char* searchTimedNames[SearchTimedCount] = {"open", "index", "find", "draw"};
struct SearchPartTime
{
    int    count{0};
    double longest{0.0}; // seconds
    double total{0.0};
};

// Every page reached from Options or Advanced Settings (menuRoots) through the pages' links, breadth first
// (as menu paths, resolvePath), at Developer: each with the page whose link opens it, that link's label, the Menu
// Detail the way there needs, and the way there ("Advanced Settings > Combat"). Search's index and Save Default's menu
// paths (forEachSettingPath).
struct PageTree
{
    int        from[pageCount];
    za::String link[pageCount]; // (copies: a label may be a text written again)
    int        needs[pageCount]{};
    int        queue[pageCount];
    int        queued{0};
    za::String paths[pageCount]; // to each page, itself included
};

// A page's entries in the index: they follow each other. `signature`: what they were made from (searchPageSignature).
struct SearchPart
{
    int     page{-1};
    za::U64 signature{0};
    int     first{0};
    int     count{-1};   // (-1: the page is not in the index)
    bool    kept{false}; // SearchRefresh: the index's own entries, not `made`'s
};

// The index being read again from the pages, a little each frame (searchStep).
struct SearchRefresh
{
    bool                    running{false};
    bool                    again{false};   // Search opened meanwhile: read once more after this
    bool                    changed{false}; // a page's entries differ from the index's
    PageTree                tree;
    int                     at{0}; // the page being read (tree.queue)
    bool                    rowsMade{false};
    za::Vector<Item>        rows; // its rows, from `row` on not looked at yet
    int                     row{0};
    int                     place{-1}; // its section's place (-1: not made yet)
    za::String              section;
    SearchPart              part;
    za::Vector<SearchEntry> made; // the entries of the pages that differ
    za::Vector<SearchPart>  parts;
};

// How each word of the vocabulary and each place matches one word typed (kept while it is typed on: SearchTables).
struct SearchWordTable
{
    za::String        word;
    za::U64           letters{0};
    za::Vector<float> words;  // wordPartMatch, by SearchState::words
    za::Vector<float> places; // the paths' wordMatch, by SearchState::places
};
constexpr int searchTablesMax = 12;

// What the pages depend on besides their own state: read again when it changes (searchFrame).
struct SearchKey
{
    int        cvars{-1};
    bool       vr{false};
    bool       qcTests{false};
    bool       inLevel{false};
    int        held[2]{-1, -1}; // the weapons in the hands (Weapon Offsets' and Weights' rows)
    unsigned   paths{0};        // the game folders (a campaign's: com_gamedir stays quakevr)
    za::String game;
    bool       operator==(const SearchKey& o) const
    {
        return cvars == o.cvars && vr == o.vr && qcTests == o.qcTests && inLevel == o.inLevel && held[0] == o.held[0] &&
               held[1] == o.held[1] && paths == o.paths && game == o.game;
    }
};

struct SearchWordHash
{
    using is_transparent = void;
    using is_avalanching = void;
    [[nodiscard]] za::U64 operator()(za::StringView word) const noexcept
    {
        return ankerl::unordered_dense::hash<za::StringView>{}(word);
    }
};
struct SearchWordEqual
{
    using is_transparent = void;
    [[nodiscard]] bool operator()(za::StringView a, za::StringView b) const noexcept
    {
        return a == b;
    }
};

struct SearchState
{
    za::String              query;
    textedit::StringField   edit; // the box's caret and selection (vr_textedit.hpp)
    za::Vector<SearchEntry> index;
    za::Vector<SearchPlace> places; // (added to only: searchForget)
    za::Vector<za::String>  words;  // every different word of the entries' texts (added to only)
    ankerl::unordered_dense::map<za::String, int, SearchWordHash, SearchWordEqual> wordIds; // its place in `words`
    za::Vector<int>             texts;         // the texts' words, one text after another (SearchText)
    za::SizeT                   textsWhole{0}; // its size as the whole index was last made
    za::Vector<SearchWordTable> tables;
    SearchPart                  parts[pageCount];
    SearchRefresh               refresh;
    SearchKey                   key;                   // as the last refresh started
    float                       pageCost[pageCount]{}; // seconds each page's rows took to make last (0: never made)
    bool                        started{false};        // searchFrame's look-ups at the start done
    bool                        searched{false};       // runSearch since the last searchFrame: that frame's work
    bool                        busy{false};           // it ran in this frame
    za::Vector<SearchResult>    results;
    bool                        stale{true};
    int                         parent[pageCount]{};
    int                         pageEntry[pageCount]{};
    int                         drag{-1};
    bool                        barDrag{false};
    int                         lag{0};
    int                         resultScroll{0};   // the first result shown
    int                         hoverResult{-1};   // under the laser or the mouse
    int                         focusResult{-1};   // the sticks' selection: a result (-1: the laser's)
    int                         visibleResults{1}; // as last drawn
    za::Vector<za::String>      recent;        // the results opened last, the latest first (their keys: searchEntryKey)
    za::Vector<int>             recentEntries; // each one's entry in `index` now (-1: not found)
    bool                        recentLoaded{false};
    int                         hoverRecent{-1};    // under the laser or the mouse
    int                         focusRecent{-1};    // the sticks' selection
    int                         filter{SearchBoth}; // the filter row's choice (SearchFilter)
    int                         hoverFilter{-1};    // its button under the laser or the mouse
    int                         focusFilter{-1};    // the sticks' selection
    SearchPartTime              times[SearchTimedCount];
};
SearchState search;

const za::String& SearchEntry::path() const
{
    return search.places[place].path;
}

const za::String& SearchEntry::section() const
{
    return search.places[place].section;
}

// Times one part from here to the scope's end.
struct SearchTimer
{
    SearchTimed part;
    double      start{Sys_DoubleTime()};
    explicit SearchTimer(SearchTimed p) : part{p}
    {
    }
    ~SearchTimer()
    {
        const double    took = Sys_DoubleTime() - start;
        SearchPartTime& t    = search.times[part];
        t.count++;
        t.longest = za::max(t.longest, took);
        t.total += took;
    }
    SearchTimer(const SearchTimer&)            = delete;
    SearchTimer& operator=(const SearchTimer&) = delete;
};

// A cvar identifies repeated labels within a page. Actions and pages retain their path keys.
[[nodiscard]] za::String searchEntryKey(const SearchEntry& e)
{
    if (e.cvar)
        return za::String{"setting|"} + pages[e.page].title + "|" + e.cvar->name;
    return za::String{e.isPage ? "page|" : "row|"} + e.path() + (e.path().empty() ? "" : " > ") + e.label;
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
                const auto old = za::String{e.isPage ? "page|" : "row|"} + e.path() + (e.path().empty() ? "" : " > ") +
                                 e.label;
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
            // maybe from when it was under Options (a link there before): its own tree now.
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

// The bit of a letter or digit (0: neither) in a text's letters (SearchText).
[[nodiscard]] constexpr za::U64 letterBit(char c)
{
    return c >= 'a' && c <= 'z' ? za::U64{1} << (c - 'a') : c >= '0' && c <= '9' ? za::U64{1} << (26 + c - '0') : 0;
}

[[nodiscard]] za::U64 lettersOf(za::StringView text)
{
    za::U64 letters = 0;
    for (const char c : text)
    {
        letters |= letterBit(c);
    }
    return letters;
}

// `f(word)` for each word (letters and digits) of a text.
template <typename F>
void forWords(za::StringView t, F&& f)
{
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
        f(t.substrByPosLen(i, j - i));
        i = j;
    }
}

// How well one word typed matches one word of a text: 0.9 the word, 0.8 its start (less as it goes on), 0.6 inside it,
// 0.45 with one letter wrong, 0.4 its start so; 0 none. (A word typed is letters and digits only: found in a text, it
// is inside one of its words.)
[[nodiscard]] float wordPartMatch(za::StringView w, za::StringView part)
{
    float best = 0.f;
    if (part == w)
    {
        return 0.9f;
    }
    if (part.startsWith(w))
    {
        return 0.8f - 0.1f * za::fmin(1.f, static_cast<float>(part.size() - w.size()) / 8.f);
    }
    if (w.size() >= 4 && editDistance(part, w, 1) <= 1)
    {
        best = 0.45f;
    }
    else if (w.size() >= 5 && part.size() > w.size() && editDistance(part.substrByPosLen(0, w.size()), w, 1) <= 1)
    {
        best = 0.4f;
    }
    return part.size() > w.size() && part.find(w) != za::StringView::nPos ? 0.6f : best;
}

// A word typed's letters found in order in a text: up to 0.3, by how close they are; 0: not.
[[nodiscard]] float lettersMatch(za::StringView w, za::StringView t)
{
    if (w.size() < 3)
    {
        return 0.f;
    }
    za::SizeT first = za::StringView::nPos, at = 0, k = 0;
    for (; at < t.size() && k < w.size(); at++)
    {
        if (t[at] == w[k])
        {
            first = k == 0 ? at : first;
            k++;
        }
    }
    return k == w.size() ? 0.3f * static_cast<float>(w.size()) / static_cast<float>(at - first) : 0.f;
}

// How well one word typed matches a text (lower case): 1 the whole text, else its best word (wordPartMatch), and,
// `fuzzy`, its letters in order (lettersMatch); 0 none.
[[nodiscard]] float wordMatch(za::StringView w, za::StringView t, bool fuzzy)
{
    if (w.empty() || t.empty())
    {
        return 0.f;
    }
    if (t == w)
    {
        return 1.f;
    }
    float best = 0.f;
    forWords(t, [&](za::StringView part) { best = za::fmax(best, wordPartMatch(w, part)); });
    return best < 0.3f && fuzzy ? za::fmax(best, lettersMatch(w, t)) : best;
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

// A text typed, as the match takes it: lower case, split into words (at spaces and punctuation) and tokens (not at
// underscores: cvars' names). Search's and the page filters' (vr_menu_filter.inc, vr_menu_listfilter.inc).
struct SearchQuery
{
    struct Alias
    {
        const char* setting;
        float       score;
    };
    za::String             phrase;
    za::Vector<za::String> words;
    za::Vector<za::String> tokens;
    bool                   named{false}; // an underscore typed (no label has one): a cvar's name meant
    za::Vector<Alias>      aliases;      // the settings the phrase is another name of
};

[[nodiscard]] SearchQuery searchQuery(const char* text)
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
    SearchQuery q;
    q.phrase = lowered(text);
    for (za::SizeT i = 0; i < q.phrase.size();)
    {
        const auto inName = [&](char c) { return alnum(c) || c == '_'; };
        while (i < q.phrase.size() && !inName(q.phrase[i]))
        {
            i++;
        }
        za::SizeT j = i;
        while (j < q.phrase.size() && inName(q.phrase[j]))
        {
            j++;
        }
        if (j > i)
        {
            q.tokens.pushBack(za::String{za::StringView{q.phrase}.substrByPosLen(i, j - i)});
        }
        i = j;
    }
    forWords(q.phrase, [&](za::StringView word) { q.words.pushBack(za::String{word}); });
    q.named = za::StringView{q.phrase}.find('_') != za::StringView::nPos;
    for (const auto& a : aliases)
    {
        if (q.phrase == a.alias)
        {
            q.aliases.pushBack({a.setting, a.score});
        }
    }
    return q;
}

// The score of a text for what is typed (0: one of the words found nowhere). `wordScore(i)`: word i's best match in it
// (its label, its help a little less, the pages above and the cvar's name less again). `byCvar`: found by its cvar's
// name, below the labels' matches unless the name is typed in full. `depth`: how many pages deep it is. `byPath` false:
// the pages above not looked in (the page filter: every row of a page shares them; vr_menu_filter.inc).
template <typename WordScore>
[[nodiscard]] float searchScoreOf(
    const SearchQuery& q,
    const za::String&  lowLabel,
    const za::String&  lowCvar,
    int                level,
    bool               isPage,
    int                depth,
    bool&              byCvar,
    bool               byPath,
    WordScore&&        wordScore)
{
    float     total = 0.f;
    const int words = static_cast<int>(q.words.size());
    for (int w = 0; w < words; w++)
    {
        const float s = wordScore(w);
        if (s <= 0.f)
        {
            total = 0.f;
            break;
        }
        total += s;
    }
    total /= static_cast<float>(words);
    if (total > 0.f && lowLabel == q.phrase)
    {
        total += 0.6f;
    }
    else if (total > 0.f && lowLabel.startsWith(q.phrase))
    {
        total += 0.35f;
    }
    else if (total > 0.f && za::StringView{lowLabel}.find(za::StringView{q.phrase}) != za::StringView::nPos)
    {
        total += 0.2f;
    }
    // The cvar's name: each name typed found in it (a word without an underscore, in the words above too). An
    // underscore typed: a cvar's name meant, the words' matches less.
    byCvar = false;
    if (q.named)
    {
        total *= 0.8f;
    }
    if (q.named && !lowCvar.empty())
    {
        float named = 0.f;
        for (const za::String& t : q.tokens)
        {
            const float s = cvarMatch(t, lowCvar);
            if (s <= 0.f)
            {
                named = 0.f;
                break;
            }
            named += s;
        }
        named = 0.9f * named / static_cast<float>(q.tokens.size());
        named += q.tokens.size() == 1 && q.tokens[0] == lowCvar ? 0.9f : 0.f; // the whole name: first
        if (named > total)
        {
            total  = named;
            byCvar = true;
        }
    }
    // A synonym beats a partial or help match, but never the exact label.
    if (byPath)
    {
        for (const SearchQuery::Alias& a : q.aliases)
        {
            if (lowCvar == a.setting)
            {
                total = za::fmax(total, a.score);
            }
        }
    }
    if (lowLabel == q.phrase)
    {
        total = za::fmax(total, 2.f);
    }
    if (total <= 0.f)
    {
        return 0.f;
    }
    total += isPage ? 0.05f : 0.f;                         // a page first among equals
    total += level <= menuLevel() ? 0.08f : 0.f;           // one shown now before one above Menu Detail
    total -= 0.002f * static_cast<float>(lowLabel.size()); // shorter labels first among equals
    total -= 0.01f * static_cast<float>(depth);            // and nearer Options
    return total;
}

// The index matched: each word typed is compared once with each different word of the index (its vocabulary) and each
// place, then every entry's score is looked up by its words. (Compared with every text of every entry, a letter typed
// took 14-31 ms: flatmenu, 2026-12-25.) A word's table is kept while the text goes on, and filled up as the
// vocabulary grows.
struct SearchTables
{
    const SearchWordTable* of[searchTablesMax]{};
    int                    count{0};
};

[[nodiscard]] SearchTables searchTables(const SearchQuery& q)
{
    SearchTables out;
    if (static_cast<int>(search.tables.size() + q.words.size()) > searchTablesMax)
    {
        search.tables.clear();
    }
    search.tables.reserve(searchTablesMax); // (their addresses kept below)
    for (const za::String& word : q.words)
    {
        if (out.count == searchTablesMax)
        {
            break; // (more words than any text typed has: the rest not looked for)
        }
        SearchWordTable* table = nullptr;
        for (SearchWordTable& t : search.tables)
        {
            table = t.word == word ? &t : table;
        }
        if (!table)
        {
            table          = &search.tables.emplaceBack();
            table->word    = word;
            table->letters = lettersOf(word);
        }
        table->words.reserve(search.words.size());
        for (za::SizeT i = table->words.size(); i < search.words.size(); i++)
        {
            table->words.pushBack(wordPartMatch(word, search.words[i]));
        }
        for (za::SizeT i = table->places.size(); i < search.places.size(); i++)
        {
            table->places.pushBack(wordMatch(word, search.places[i].lowPath, true));
        }
        out.of[out.count++] = table;
    }
    return out;
}

// wordMatch without its `fuzzy` letters, from the word's table.
[[nodiscard]] float tableMatch(const SearchWordTable& table, const SearchText& text)
{
    float best = 0.f;
    for (int i = text.first; i < text.first + text.count; i++)
    {
        best = za::max(best, table.words[search.texts[i]]);
    }
    return text.single && best == 0.9f ? 1.f : best;
}

// An entry's score for what is typed (searchScoreOf), `tables` the query's.
[[nodiscard]] float searchScore(const SearchEntry& e, const SearchQuery& q, const SearchTables& tables, bool& byCvar, bool byPath = true)
{
    byCvar = false;
    if (e.vrHidden && vrActive())
    {
        return 0.f; // (vrfps: a row never shown in VR is not found there either)
    }
    const auto wordScore = [&](int w)
    {
        if (w >= tables.count)
        {
            return 1.f;
        }
        // (The most any part can still give is known: the parts that can't change the best are not looked at.)
        const SearchWordTable& t     = *tables.of[w];
        const float            label = tableMatch(t, e.labelWords);
        float                  best  = label;
        if (best < 0.55f)
        {
            best = za::max(best, 0.55f * tableMatch(t, e.helpWords));
        }
        float cvar = 1.f;
        if (best < 0.5f)
        {
            cvar = tableMatch(t, e.cvarWords);
            best = za::max(best, 0.5f * cvar);
        }
        if (byPath && best < 0.4f)
        {
            best = za::max(best, 0.4f * t.places[e.place]);
        }
        if (label < 0.3f && best < 0.3f && !(t.letters & ~e.labelWords.letters))
        {
            best = za::max(best, lettersMatch(t.word, e.lowLabel));
        }
        if (cvar < 0.3f && best < 0.15f && !(t.letters & ~e.cvarWords.letters))
        {
            best = za::max(best, 0.5f * lettersMatch(t.word, e.lowCvar));
        }
        return best;
    };
    return searchScoreOf(q, e.lowLabel, e.lowCvar, e.level, e.isPage, search.places[e.place].depth, byCvar, byPath, wordScore);
}

// The pages walked as Search's index has them, every page and row (Developer; the Tunables page's every row), each
// built for its links and rows alone (pathsOnly: no row's mode, as resolvePath; a page shown is built again for it).
// Undone when it goes.
struct SettingPathsWalk
{
    int  wasLevel{levelOverride};
    bool wasPathsOnly{pathsOnly};
    SettingPathsWalk()
    {
        levelOverride = LevelDeveloper;
        pathsOnly     = true;
#ifndef QVR_RELEASE
        tunablesPageUnfiltered = true; // (vr_menu_tunables.inc)
#endif
    }
    ~SettingPathsWalk()
    {
        levelOverride = wasLevel;
        pathsOnly     = wasPathsOnly;
#ifndef QVR_RELEASE
        tunablesPageUnfiltered = false;
#endif
    }
    SettingPathsWalk(const SettingPathsWalk&)            = delete;
    SettingPathsWalk& operator=(const SettingPathsWalk&) = delete;
};

// The walk's start: the roots, each its own way in.
void startPageTree(PageTree& t)
{
    t.queued = 0;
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
}

// The walk's next page `p`, its rows `rows`: its path made, and the pages its links open queued.
void walkPage(PageTree& t, int p, const za::Vector<Item>& rows)
{
    t.paths[p] = isMenuRoot(p) ? za::String{pages[p].title} : t.paths[t.from[p]] + " > " + t.link[p];
    for (const Item& item : rows)
    {
        const bool isLink = item.kind == Item::Action && item.page >= 0 && item.page < pageCount && !item.actionArg;
        if (isLink && !item.relatedSetting && item.label && t.from[item.page] < 0)
        {
            t.from[item.page]   = p;
            t.link[item.page]   = item.label;
            t.needs[item.page]  = q_max(q_max(t.needs[p], item.level), pages[item.page].level);
            t.queue[t.queued++] = item.page;
        }
    }
}

// A page whose rows are other pages' (Search, Modified Settings, Favorites...): not walked.
[[nodiscard]] bool listsOtherPages(int p)
{
    return p == pageIndex(pageSearch) || p == pageIndex(pageChanged) || shortcutList(p);
}

// The tree walked (levelOverride and tunablesPageUnfiltered set by the caller: every page and row). With `until`
// (Sys_DoubleTime), the walk stops once a page's build ends after it: false (the pages built so far stay built).
bool walkPageTree(PageTree& t, double until = 0.0)
{
    startPageTree(t);
    for (int q = 0; q < t.queued; q++)
    {
        const int p = t.queue[q];
        if (listsOtherPages(p))
        {
            walkPage(t, p, {});
            continue;
        }
        walkPage(t, p, items(p));
        if (until > 0.0 && Sys_DoubleTime() > until)
        {
            return false;
        }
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

// On the Tunables pages (Search's filter row: SearchTunables).
[[nodiscard]] bool onTunablesPages([[maybe_unused]] int p)
{
#ifndef QVR_RELEASE
    return p == pageIndex(pageTunables) || tunablesTitle(p) != nullptr;
#else
    return false;
#endif
}

// A text's words kept (the vocabulary's numbers), those not met before added to the vocabulary.
[[nodiscard]] SearchText searchTextOf(za::StringView low)
{
    SearchText out;
    out.first   = static_cast<int>(search.texts.size());
    out.letters = lettersOf(low);
    forWords(low,
             [&](za::StringView word)
    {
        out.single = word.size() == low.size();
        auto it    = search.wordIds.find(word);
        if (it == search.wordIds.end())
        {
            it = search.wordIds.emplace(za::String{word}, static_cast<int>(search.words.size())).first;
            search.words.pushBack(za::String{word});
        }
        search.texts.pushBack(it->second);
        out.count++;
    });
    return out;
}

[[nodiscard]] int searchPlaceOf(const za::String& path, const za::String& section)
{
    SearchPlace p;
    p.path    = path;
    p.section = section;
    p.lowPath = lowered(path.cStr());
    if (!section.empty())
    {
        p.lowPath += za::String{" > "} + lowered(section.cStr());
    }
    p.pathWords = searchTextOf(p.lowPath);
    p.depth     = static_cast<int>(za::count(path.begin(), path.end(), '>'));
    search.places.pushBack(ZA_MOVE(p));
    return static_cast<int>(search.places.size()) - 1;
}

// Everything `p`'s entries are made from, as a number: the same, they are too.
[[nodiscard]] za::U64 searchPageSignature(int p, const PageTree& tree, const za::Vector<Item>& rows)
{
    za::U64    h     = hashBytesSeed;
    const auto text  = [&h](const char* t) { h = t ? hashBytes(h, t, ZA_STRLEN(t) + 1) : hashBytes(h, "\1", 2); };
    const auto value = [&h](const auto& v) { h = hashBytes(h, &v, sizeof(v)); };
    text(tree.paths[p].cStr());
    text(tree.link[p].cStr());
    value(tree.needs[p]);
    value(onTunablesPages(p));
    for (int i = 0; i < static_cast<int>(rows.size()); i++)
    {
        const Item& item = rows[i];
        if (item.kind == Item::Header)
        {
            text(item.label);
        }
        if (!indexedRow(item))
        {
            continue;
        }
        value(i);
        value(item.kind);
        value(item.level);
        value(item.vrHidden);
        value(item.cvar);
        text(item.label);
        text(item.helpText);
        float lo = 0.f, hi = 0.f;
        if (item.cvar && itemRange(item, lo, hi))
        {
            value(lo);
            value(hi);
        }
    }
    return h;
}

// The page's own entry (not Options': the root the others are under).
void searchMakePage(int p)
{
    SearchRefresh&  r    = search.refresh;
    const PageTree& tree = r.tree;
    if (p == PageMain)
    {
        return;
    }
    SearchEntry e;
    e.label      = tree.link[p];
    e.place      = searchPlaceOf(isMenuRoot(p) ? za::String{} : tree.paths[tree.from[p]],
                                 za::String{}); // (Advanced Settings: its own root)
    e.page       = p;
    e.level      = tree.needs[p];
    e.isPage     = true;
    e.tunable    = onTunablesPages(p);
    e.lowLabel   = lowered(tree.link[p].cStr());
    e.labelWords = searchTextOf(e.lowLabel);
    e.helpWords  = searchTextOf(lowered(pages[p].title));
    r.made.pushBack(ZA_MOVE(e));
}

// The refresh's page's next row: its section, or its entry.
void searchMakeRow(int p)
{
    SearchRefresh&  r    = search.refresh;
    const PageTree& tree = r.tree;
    const Item&     item = r.rows[r.row];
    if (item.kind == Item::Header)
    {
        r.section        = item.label ? item.label : "";
        r.place          = -1;
        const auto split = za::StringView{r.section}.find('>');
        if (split > 0 && split != za::StringView::nPos &&
            za::StringView{r.section}.substrByPosLen(0, split - 1) == za::StringView{r.section}.substrByPosLen(split + 2))
        {
            r.section = za::String{za::StringView{r.section}.substrByPosLen(0, split - 1)};
        }
    }
    if (!indexedRow(item))
    {
        return; // (links: their pages; the lists' rows: their own)
    }
    if (r.place < 0)
    {
        r.place = searchPlaceOf(tree.paths[p], r.section);
    }
    SearchEntry e;
    e.sourceRow  = r.row;
    e.label      = item.label;
    e.place      = r.place;
    e.page       = p;
    e.level      = q_max(tree.needs[p], item.level);
    e.vrHidden   = item.vrHidden;
    e.tunable    = onTunablesPages(p);
    e.lowLabel   = lowered(item.label);
    e.labelWords = searchTextOf(e.lowLabel);
    e.helpWords  = searchTextOf(lowered(item.helpText));
    e.lowCvar    = item.cvar ? lowered(item.cvar->name) : za::String{};
    e.cvarWords  = searchTextOf(e.lowCvar);
    e.cvar       = item.kind != Item::Action && item.kind != Item::Key ? item.cvar : nullptr;
    e.ranged     = e.cvar && itemRange(item, e.lo, e.hi);
    r.made.pushBack(ZA_MOVE(e));
}

void runSearch();

// The whole index dropped (its vocabulary too).
void searchForget()
{
    search.index.clear();
    search.results.clear();
    search.places.clear();
    search.words.clear();
    search.wordIds.clear();
    search.texts.clear();
    search.tables.clear();
    search.textsWhole = 0;
    for (SearchPart& part : search.parts)
    {
        part = {};
    }
    search.refresh.running = false;
}

[[nodiscard]] SearchKey searchKeyNow()
{
    const bool inLevel = seatobs::signedOn(0);
    return {Cvar_Count(),
            vrActive(),
            qcTestsBuilt(),
            inLevel,
            {inLevel ? weapons::heldSlot(0) : -1, inLevel ? weapons::heldSlot(1) : -1},
            toolgun::searchPathsStamp(),
            za::String{com_gamedir}};
}

// The index read again from the pages as they are now, from the next searchStep on; the one there is kept meanwhile.
void searchRefresh()
{
    if (search.texts.size() > 2 * search.textsWhole + 100000)
    {
        searchForget(); // (the texts of pages that changed many times over)
    }
    SearchRefresh& r = search.refresh;
    r.running        = true;
    r.again          = false;
    r.changed        = false;
    r.at             = 0;
    r.rowsMade       = false;
    r.made.clear();
    r.parts.clear();
    startPageTree(r.tree);
    search.key = searchKeyNow();
}

// The refresh given up half way (the menu closed, the game or its state changed): the next one starts over, so that no
// index is half of one state and half of another. The index there is kept.
void searchAbandon()
{
    search.refresh.running  = false;
    search.refresh.rowsMade = false;
    search.refresh.rows.clear();
    search.refresh.made.clear();
    search.key = {};
}

// The refresh done: the index put together from its own entries and the new ones, the results found again in it where
// they were scrolled.
void searchFinishRefresh()
{
    SearchRefresh& r = search.refresh;
    r.running        = false;
    r.rows.clear();
    for (int p = 0; p < pageCount; p++)
    {
        search.parent[p] = r.tree.from[p];
    }
    // (Another page gone, or the pages in another order: as a change.)
    int  first = 0;
    bool same  = !r.changed;
    for (const SearchPart& part : r.parts)
    {
        same = same && part.first == first;
        first += part.count;
    }
    same = same && first == static_cast<int>(search.index.size());
    if (!same)
    {
        za::Vector<SearchEntry> index;
        for (SearchPart& part : search.parts)
        {
            part = {};
        }
        const bool allNew = static_cast<int>(r.made.size()) == first; // (the first time: taken as it is)
        index.reserve(allNew ? 0 : first);
        for (SearchPart part : r.parts)
        {
            if (allNew)
            {
                search.parts[part.page]     = part;
                search.pageEntry[part.page] = part.page == PageMain ? -1 : part.first;
                continue;
            }
            auto&     from = part.kept ? search.index : r.made;
            const int to   = static_cast<int>(index.size());
            for (int i = part.first; i < part.first + part.count; i++)
            {
                index.pushBack(ZA_MOVE(from[i]));
            }
            part.first                  = to;
            search.parts[part.page]     = part;
            search.pageEntry[part.page] = part.page == PageMain ? -1 : to;
        }
        if (search.index.empty())
        {
            search.textsWhole = search.texts.size();
        }
        search.index      = allNew ? ZA_MOVE(r.made) : ZA_MOVE(index);
        const int  scroll = search.resultScroll, focus = search.focusResult, hover = search.hoverResult;
        const auto shown = search.results.size();
        runSearch();
        if (search.results.size() == shown)
        {
            search.resultScroll = scroll;
            search.focusResult  = focus;
            search.hoverResult  = hover;
        }
    }
    r.made.clear();
    if (!search.recentLoaded)
    {
        searchLoadRecent();
        same = false;
    }
    if (!same)
    {
        searchResolveRecent();
    }
    // The pages keep the state they were made for (the weapon in hand, a phase): a page shown is made again for it.
    for (const MenuInstance& m : menuInstances)
    {
        if (m.open || &m == &ui())
        {
            menuPages.done[m.page] = false;
        }
    }
}

constexpr double searchStepSeconds = 0.0015; // of a frame, while a menu is open and the index is read (searchFrame)
constexpr float  searchNewPageCost = 0.001f; // seconds a page's rows are taken to need the first time

// What a page's rows need that takes long, done a little at a time or alone: true once they can be made.
[[nodiscard]] bool searchPageReady(int p, double until)
{
    if (p == pageIndex(pageAdMonsterTests) || p == pageIndex(pageSpawnWeapons))
    {
        return adFilesReady(until);
    }
#ifndef QVR_RELEASE
    if (p == pageIndex(pageTunables) && until > 0.0 && tunablesHelpToMake())
    {
        tunablesMakeHelp();
        return false;
    }
#endif
    return true;
}

// The refresh gone on with, for about `seconds` (0: to its end): true once it is done. Every page reached from Options
// or Advanced Settings (menuRoots) and every row on it, at Developer, with the way there: the links' labels, breadth
// first (as menu paths, resolvePath). A page that gives what it gave keeps its entries.
bool searchStep(double seconds)
{
    SearchRefresh& r = search.refresh;
    if (!r.running)
    {
        return true;
    }
    const SearchTimer      timer{SearchIndex};
    const double           until = seconds > 0.0 ? timer.start + seconds : 0.0;
    const auto             over  = [until](double more) { return until > 0.0 && Sys_DoubleTime() + more > until; };
    const SettingPathsWalk walk;
#ifndef QVR_RELEASE
    // (The Tunables page's list the menu shows is not touched: neither is what it was made for.)
    struct KeepKey
    {
        int was{tunablesPageKey};
        KeepKey()                          = default;
        KeepKey(const KeepKey&)            = delete;
        KeepKey& operator=(const KeepKey&) = delete;
        ~KeepKey()
        {
            tunablesPageKey = was;
        }
    } const keepKey;
#endif
    bool worked = false;
    while (r.at < r.tree.queued)
    {
        const int p = r.tree.queue[r.at];
        if (listsOtherPages(p))
        {
            walkPage(r.tree, p, {});
            r.at++;
            continue;
        }
        if (!r.rowsMade)
        {
            // (A page's rows are made at once: only started when they should fit, by the time they took before.)
            const float cost = search.pageCost[p] > 0.f ? search.pageCost[p] : searchNewPageCost;
            if ((worked && over(static_cast<double>(cost))) || !searchPageReady(p, until))
            {
                return false;
            }
            const double t0 = Sys_DoubleTime();
            makePageRows(p, LevelDeveloper, false, r.rows);
            search.pageCost[p] = static_cast<float>(Sys_DoubleTime() - t0);
            worked             = true;
            walkPage(r.tree, p, r.rows);
            r.part                 = {p, searchPageSignature(p, r.tree, r.rows), 0, 0, false};
            const SearchPart& have = search.parts[p];
            if (have.count >= 0 && have.signature == r.part.signature)
            {
                r.part.first = have.first;
                r.part.count = have.count;
                r.part.kept  = true;
                r.parts.pushBack(r.part);
                r.at++;
                continue;
            }
            r.changed    = true;
            r.rowsMade   = true;
            r.row        = 0;
            r.place      = -1;
            r.section    = za::String{};
            r.part.first = static_cast<int>(r.made.size());
            searchMakePage(p);
        }
        while (r.row < static_cast<int>(r.rows.size()))
        {
            searchMakeRow(p);
            r.row++;
            // (Between frames only the Tunables page's, thousands with lasting texts: another's may be written over.)
            if (r.row % 16 == 0 && onTunablesPages(p) && over(0.0))
            {
                return false;
            }
        }
        worked       = true;
        r.part.count = static_cast<int>(r.made.size()) - r.part.first;
        r.parts.pushBack(r.part);
        r.rowsMade = false;
        r.at++;
    }
    if (worked && r.changed && until > 0.0)
    {
        return false; // (a frame of its own)
    }
    const bool again = r.again && until > 0.0;
    searchFinishRefresh();
    if (again)
    {
        searchRefresh();
    }
    return !again;
}

// The index as the pages are now, at once.
void buildSearchIndex()
{
    searchRefresh();
    (void)searchStep(0.0);
    search.drag = -1;
    search.results.clear();
    search.stale = true;
}

[[nodiscard]] bool searchFilterPasses(const SearchEntry& e)
{
    if (search.filter == SearchGameplay)
        return e.level < LevelDeveloper && !e.tunable;
    return search.filter == SearchBoth || e.tunable == (search.filter == SearchTunables);
}

void runSearch()
{
    const SearchTimer timer{SearchFind};
    search.stale    = false;
    search.searched = true;
    search.drag = search.hoverResult = -1;
    search.results.clear();
    search.resultScroll = 0;
    search.lag          = 0;
    search.barDrag      = false;
    if (ui().page == pageIndex(pageSearch))
        ui().lagPage = -1;
    search.focusResult  = -1;
    const SearchQuery q = searchQuery(search.query.cStr());
    if (q.words.empty())
    {
        return;
    }
    const SearchTables tables = searchTables(q);
    for (int i = 0; i < static_cast<int>(search.index.size()); i++)
    {
        if (!searchFilterPasses(search.index[i]))
        {
            continue;
        }
        bool        byCvar = false;
        const float s      = searchScore(search.index[i], q, tables, byCvar);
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
            return o.page == e.page && o.isPage == e.isPage && o.label == e.label && o.section() == e.section() &&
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
                    openColourPop(list[i], &list, target); // (a colour's row: its picker open on it, colorrow)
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
    if (search.busy && e.tunable && !menuPages.done[e.page])
        return nullptr;          // (thousands of rows made: not in the frame of a search, the next)
    const SettingPathsWalk walk; // (no page's modes: this row's alone, below)
    (void)items(e.page);
    auto& rows = menuPages.built[e.page];
    if (e.sourceRow < 0 || e.sourceRow >= static_cast<int>(rows.size()))
        return nullptr;
    Item& item = rows[e.sourceRow];
    if (item.cvar != e.cvar || !item.label || e.label != item.label)
        return nullptr;
    if (!canFavorite(item, e.page))
        return nullptr;
    stampMode(item, e.page);
    return &item;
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
    if (!e.section().empty())
        add(e.section().cStr(), search.results[r].entry);
    int page = e.isPage ? search.parent[e.page] : e.page;
    if (!e.section().empty() && e.section() == pages[page].title)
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
    const SearchTimer timer{SearchDraw};
    if (search.index.empty() && !search.refresh.running)
    {
        searchRefresh(); // (opened another way than its button: the menu reopened on it, menu_vr)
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
            za::StringView  where{e.section().empty() ? e.path() : e.section()};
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
                   search.index.empty()              ? "Reading the settings..."
                   : search.query.empty()            ? "Results show here"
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
                Draw_PopCanvasColor();
        }
        searchTrail(s, r, search.hoverResult == r ? m_mousex : s.left, m_mousey, true);
        if (partial)
            Draw_PopCanvasColor();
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
                    e.path().cStr(),
                    e.section().empty() ? "" : " > ",
                    e.section().cStr(),
                    e.path().empty() ? "" : " > ",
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
    const SearchTimer timer{SearchOpen};
    if (search.refresh.running)
    {
        search.refresh.again = true; // (settings changed since it began: gone over once more after it)
    }
    else
    {
        searchRefresh(); // (the index there is searched meanwhile; built ahead by searchFrame)
    }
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
                   e.path().cStr(),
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
