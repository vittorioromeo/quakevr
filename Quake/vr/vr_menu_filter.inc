// vr_menu_filter.inc -- the filter panel (his items 5 and 6, 2026-11-30; ROUND26.md, "menusearch"): on every settings
// page (not Search, the Console or the Map Library: their own boxes), a column right of the rows' scrollbar with a text
// box. What is typed there (the floating keyboard in the headset, a desktop keyboard, the flat gamepad's keyboard: X
// shows it) leaves on the page only the rows it matches, by Search's match (searchScore: the label, the help, the cvar's
// name; not the pages above, which every row of the page shares), a section's header kept while a row under it is shown
// (all its rows when the header itself matches), a folded section's matches shown; a submenu's row kept while anything
// below it matches, marked "N matches" (menufilter2); the best row selected as you type.
// Under the box: suggestions, the best matches here and in the pages below this one (with the way there), the best lit;
// one picked goes to it (a page below's: opened on its row, as a Search result; Enter does it for the best when nothing
// here matches). Under them: Expand All and Collapse All (the page's sections, vr_menu_folded), and the other mode's rows
// (menumerge's tags: VR only on a flat screen, flat only in the headset) Greyed out or Hidden (vr_menu_other_mode, kept).
// Each page keeps its own text while the game runs (Escape or the box's x clears it). Shown where the canvas has room
// right of the rows (vr_menu_filter_panel 0: never). vr_menu_filter_test checks it (Debug > Tests). Included by
// vr_menu_help.inc after vr_menu_maps.inc.

enum FilterHit
{
    FilterNone = -1,
    FilterBox,
    FilterClear,
    FilterExpand,
    FilterCollapse,
    FilterGrey,
    FilterHide,
    FilterSuggest, // + the suggestion's place
};

constexpr float filterPanelMaxWidth = 300.f; // menu x, where there is room (menufilter, his item 13)
constexpr float filterPanelGap      = 8.f;   // from the status box above and the zoom buttons below (true pixels)
constexpr float filterPanelMinWidth = 104.f; // less: no panel
constexpr float filterSuggestHeight = 15.f;  // a suggestion's two lines (menu y)
constexpr int   filterSuggestMax    = 40;    // (as many as the panel's height fits)
constexpr int   filterMaxQuery      = 48;
constexpr float filterMatch         = 0.25f; // a score that counts (as Search's results)

struct FilterSuggestion
{
    int   row{-1};   // this page's row (its built list), else -1
    int   entry{-1}; // a page below's row or page (search.index), else -1
    float score{0.f};
};

struct FilterLayout
{
    bool  shown{false};
    float x0{0.f}, x1{0.f}, top{0.f}, bottom{0.f}; // the panel (menu x and y)
    float k{1.f};                                  // the canvas's row spacing
    float boxY{0.f}, half{7.f};                    // the text box's middle (menu y), half its height (true pixels)
    float countY{0.f};                             // the line under it: how many match
    float listTop{0.f};                            // the suggestions
    int   rows{0};                                 // as many as fit
    float foldY{0.f}, modeY{0.f};                  // the button rows' middles: Expand/Collapse All, Grey/Hide
    float modeX{0.f};                              // the Grey button's left (its label left of it)
};

struct FilterState
{
    za::String            query[pageCount]; // each page's text
    textedit::StringField edit[pageCount];  // its caret and selection (vr_textedit.hpp)
    int                   version{1};       // any page's text changed
    int applied[pageCount]{}; // as applyFilter last marked the page: the version, its build, the mode (filterModeKey)
    int appliedBuild[pageCount]{};
    int appliedMode[pageCount]{};
    int appliedFolds[pageCount]{};
    int appliedWorld[pageCount]{}; // and for a world panel (1) or a menu (2): the footer left out on a world panel
    int keep[pageCount]{}; // a row put under the cursor from elsewhere (a path, Search) kept shown: its index + 1
    // The suggestions as last worked out: for that page, version, build and mode.
    int                          suggestPage{-1};
    int                          suggestVersion{0};
    int                          suggestBuild{-1};
    int                          suggestMode{0};
    za::Vector<FilterSuggestion> suggestions;
    int here{0};    // rows matched on the page, a submenu's row kept for its matches too (menufilter2)
    int matched{0}; // of them, the rows that match themselves (none: Enter goes to the best suggestion)
    int below{0};   // and in the pages below it
    // As last drawn.
    bool shown{false};
    int  shownPage{-1};
    int  hover{FilterNone};
    bool padKeyboard{false}; // the flat gamepad's keyboard shown for the box (X)
};
FilterState filterPanel; // seat-shared: the menus' page texts and panel, as Search's state (the rows it marks are shared)

[[nodiscard]] bool filterPageKind(int page)
{
    return vr_menu_filter_panel.value != 0.f && page >= 0 && page < pageCount && page != pageIndex(pageSearch) &&
           page != pageIndex(pageConsole) && page != pageIndex(pageMaps);
}

[[nodiscard]] int filterModeKey()
{
    return 1 + (vr_menu_other_mode.value != 0.f ? 2 : 0) + (vrActive() ? 1 : 0);
}

// A row's text and help as shown: a list's row (row(): Select Campaign's campaigns, their Continue) has them from its
// functions, its label empty (menufilter3: Select Campaign's filter left nothing shown, his item 7 of 2026-12-05).
[[nodiscard]] const char* filterRowText(const Item& item)
{
    const char* text = item.label && item.label[0] ? item.label : item.infoArg ? item.infoArg(item.arg) : nullptr;
    return text ? text : "";
}

[[nodiscard]] const char* filterRowHelp(const Item& item)
{
    const char* help = item.helpText && item.helpText[0] ? item.helpText
                       : item.helpArg                    ? item.helpArg(item.arg)
                                                         : nullptr;
    return help ? help : "";
}

// A row's score for the words typed, from its text, the line under it (help) and its setting (Search's, without the
// pages above; fuzzy: near misses score too, below the exact name). Over filterMatch it matches. The one match of the
// settings pages' rows (filterRowScore) and the list menus' (vr_menu_listfilter.inc: menufix1205, his "we want
// filtering to be fuzzy" of 2026-12-05).
[[nodiscard]] float filterTextScore(
    const char*                   text,
    const char*                   help,
    const cvar_t*                 cvar,
    int                           level,
    bool                          isPage,
    const za::Vector<za::String>& words,
    const za::Vector<za::String>& tokens,
    const za::String&             phrase)
{
    SearchEntry e;
    e.lowLabel  = lowered(text ? text : "");
    e.lowHelp   = lowered(help ? help : "");
    e.lowCvar   = cvar ? lowered(cvar->name) : za::String{};
    e.level     = level;
    e.isPage    = isPage;
    bool byCvar = false;
    return searchScore(e, words, tokens, phrase, byCvar, false);
}

// The row's score for the words typed (filterTextScore).
[[nodiscard]] float filterRowScore(const Item&                   item,
                                   const za::Vector<za::String>& words,
                                   const za::Vector<za::String>& tokens,
                                   const za::String&             phrase)
{
    return filterTextScore(filterRowText(item),
                           filterRowHelp(item),
                           item.cvar,
                           item.level,
                           item.kind == Item::Action && item.page >= 0 && !item.actionArg,
                           words,
                           tokens,
                           phrase);
}

// Whether page `p` is under `ancestor` in the menus' tree (homeOf), not `ancestor` itself.
[[nodiscard]] bool pageBelow(int p, int ancestor)
{
    for (int steps = 0; steps < pageCount && p >= 0 && p < pageCount; steps++)
    {
        const int up = homeOf(p);
        if (up == p)
        {
            return false;
        }
        if (up == ancestor)
        {
            return true;
        }
        p = up;
    }
    return false;
}

// Search's index entries the words match (each row or page once: the same label on the same page counted once).
void filterIndexMatches(const za::Vector<za::String>& words,
                        const za::Vector<za::String>& tokens,
                        const za::String&             phrase,
                        za::Vector<FilterSuggestion>& out)
{
    out.clear();
    for (int i = 0; i < static_cast<int>(search.index.size()); i++)
    {
        const SearchEntry& e      = search.index[i];
        bool               byCvar = false;
        const float        s      = searchScore(e, words, tokens, phrase, byCvar, false);
        if (s <= filterMatch)
        {
            continue;
        }
        const bool twice = za::anyOf(out.begin(),
                                     out.end(),
                                     [&](const FilterSuggestion& o)
        {
            const SearchEntry& b = search.index[o.entry];
            return b.page == e.page && b.isPage == e.isPage && b.label == e.label;
        });
        if (!twice)
        {
            out.pushBack({-1, i, s});
        }
    }
}

// How many of `matches` (filterIndexMatches) are in submenu `link`: its rows, its pages below and theirs (not its own
// title: the link's row matches that itself).
[[nodiscard]] int filterMatchesIn(int link, const za::Vector<FilterSuggestion>& matches)
{
    int n = 0;
    for (const FilterSuggestion& m : matches)
    {
        const SearchEntry& e = search.index[m.entry];
        n += (e.page == link && !e.isPage) || pageBelow(e.page, link) ? 1 : 0;
    }
    return n;
}

// The page's rows marked (Item::hidden) for its text and vr_menu_other_mode; a folded section's matches unfolded while
// the text is there (Item::folded; the folds as vr_menu_folded has them again when it is cleared). A submenu's row is
// kept (and marked: Item::filterMatches) while anything below it matches (menufilter2, his item 5 of 2026-11-30).
void applyFilter(int page, za::Vector<Item>& list)
{
    const int mode = filterModeKey();
    const int world = worldPanelShown() ? 1 : 2; // (a page shown on a world panel and in a menu: marked for each in turn)
    if (filterPanel.applied[page] == filterPanel.version && filterPanel.appliedBuild[page] == builds[page] &&
        filterPanel.appliedMode[page] == mode && filterPanel.appliedFolds[page] == folds.version &&
        filterPanel.appliedWorld[page] == world)
    {
        return;
    }
    filterPanel.appliedWorld[page] = world;
    // The mode changed since (Hide or Grey set from the console or a config, a headset session started or ended): no
    // row kept shown for the cursor, which goes to the first row shown if its own is left out (menuvis3: the other
    // mode's rows never shown greyed under Hide).
    const bool modeChanged = filterPanel.appliedMode[page] != 0 && filterPanel.appliedMode[page] != mode;
    if (modeChanged)
    {
        filterPanel.keep[page] = 0;
    }
    filterPanel.applied[page]      = filterPanel.version;
    filterPanel.appliedBuild[page] = builds[page];
    filterPanel.appliedMode[page]  = mode;
    filterPanel.appliedFolds[page] = folds.version;
    folds.applied[page]            = -1; // (the folds marked again first: a match unfolded before stays so no longer)
    applyFolds(page, list);

    // (A page all of the other mode, opened anyway (its link is hidden: a menu path, a board's button, Search): its
    // rows shown greyed rather than an empty page. menuvis3.)
    const bool allOther = !za::anyOf(list.begin(), list.end(), [](const Item& item) {
        return item.kind != Item::Header && item.kind != Item::Info && !footerRow(item) && !otherModeItem(item);
    });
    // (A world panel's own page shows its mode's rows alone, whatever Hide or Grey says: worldPanelPage.)
    const bool             hideOther = (vr_menu_other_mode.value != 0.f || worldPanelPage(page)) && !allOther;
    za::Vector<za::String> words;
    za::Vector<za::String> tokens;
    const za::String       phrase = filterPageKind(page) ? lowered(filterPanel.query[page].cStr()) : za::String{};
    splitQuery(phrase, words, tokens);
    const bool                   filtering   = !words.empty();
    const int                    keep        = filterPanel.keep[page] - 1;
    const int                    n           = static_cast<int>(list.size());
    const auto                   shownByMode = [&](const Item& item) { return !hideOther || !otherModeItem(item); };
    za::Vector<FilterSuggestion> matches; // (Search's index: built as the text is set, filterSetQuery)
    if (filtering)
    {
        filterIndexMatches(words, tokens, phrase, matches);
    }
    for (int i = 0; i < n; i++)
    {
        Item& item         = list[i];
        item.filterMatches = 0;
        if (item.kind == Item::Header)
        {
            continue; // (below: by its section)
        }
        const bool link = item.kind == Item::Action && item.page >= 0 && item.page < pageCount && !item.actionArg;
        if (filtering && link)
        {
            item.filterMatches = filterMatchesIn(item.page, matches);
        }
        const bool shown = shownByMode(item) && (!filtering || item.filterMatches > 0 ||
                                                 filterRowScore(item, words, tokens, phrase) > filterMatch);
        item.hidden = (!shown && i != keep) || (item.vrHidden && vrActive()); // (vrfps: never in VR, Item::vrHidden)
    }
    // A row of buttons: shown whole when one of them is.
    for (int i = 0; i < n; i++)
    {
        if (list[i].partOf > 0 && !list[i].hidden)
        {
            list[i - list[i].partOf].hidden = false;
        }
    }
    for (int i = 0; i < n; i++)
    {
        if (list[i].partOf > 0)
        {
            list[i].hidden = list[i - list[i].partOf].hidden;
        }
    }
    // Each header: its rows all shown when it matches; itself shown while one of its rows is.
    for (int h = 0; h < n; h++)
    {
        if (list[h].kind != Item::Header)
        {
            continue;
        }
        int end = h + 1;
        while (end < n && list[end].kind != Item::Header)
        {
            end++;
        }
        if (filtering && filterRowScore(list[h], words, tokens, phrase) > filterMatch)
        {
            for (int i = h + 1; i < end; i++)
            {
                list[i].hidden = (!shownByMode(list[i]) && i != keep) || (list[i].vrHidden && vrActive());
            }
        }
        bool any = !filtering && !hideOther;
        for (int i = h + 1; i < end && !any; i++)
        {
            any = !list[i].hidden;
        }
        list[h].hidden = !any; // (never kept alone for the cursor: filterKeepCursor keeps rows, not headers)
    }
    if (filtering)
    {
        for (Item& item : list)
        {
            item.folded = item.kind == Item::Header ? item.folded : item.folded && item.hidden;
        }
    }
    // A world panel (the calibration room's, the tutorial's...) never shows the menu's "Advanced" footer section (Reset
    // This Page, Menu Detail; a page's own rows under it too): his note 2026-12-05, wuicrisp. The menus keep it.
    bool footerLeftOut = false;
    for (int h = 0; world == 1 && h < n; h++)
    {
        const Item& head = list[h];
        if (head.kind != Item::Header || head.look != Item::Minor || !head.label || ZA_STRCMP(head.label, "Advanced"))
        {
            continue;
        }
        for (int i = h; i < n && (i == h || list[i].kind != Item::Header); i++)
        {
            list[i].hidden = true;
        }
        footerLeftOut = true;
    }
    if (int& cursor = ui().cursors[page]; (modeChanged || footerLeftOut) && cursor >= 0 && cursor < n && list[cursor].hidden)
    {
        cursor = firstSetting(list);
    }
}

// The suggestions for the page shown (worked out again when its text, its rows or the mode changed): its rows matched
// and the rows and pages below it (Search's index, when built), the best first.
void filterRefresh()
{
    const int page = ui().page;
    const int mode = filterModeKey();
    if (filterPanel.suggestPage == page && filterPanel.suggestVersion == filterPanel.version &&
        filterPanel.suggestBuild == builds[page] && filterPanel.suggestMode == mode)
    {
        return;
    }
    filterPanel.suggestPage    = page;
    filterPanel.suggestVersion = filterPanel.version;
    filterPanel.suggestBuild   = builds[page];
    filterPanel.suggestMode    = mode;
    filterPanel.suggestions.clear();
    filterPanel.here = filterPanel.matched = filterPanel.below = 0;
    za::Vector<za::String> words;
    za::Vector<za::String> tokens;
    const za::String       phrase = lowered(filterPanel.query[page].cStr());
    splitQuery(phrase, words, tokens);
    if (words.empty() || !filterPageKind(page))
    {
        return;
    }
    const za::Vector<Item>& list = menuPages.built[page];
    for (int i = 0; i < static_cast<int>(list.size()); i++)
    {
        const Item& item = list[i];
        if (item.hidden || item.kind == Item::Header || !selectable(item) || !filterRowText(item)[0] || item.partOf > 0)
        {
            continue;
        }
        const float s = filterRowScore(item, words, tokens, phrase);
        if (s > filterMatch)
        {
            filterPanel.suggestions.pushBack({i, -1, s});
            filterPanel.here++;
            filterPanel.matched++;
        }
        else if (item.filterMatches > 0) // (shown for what is in it: its matches are the suggestions below)
        {
            filterPanel.here++;
        }
    }
    za::Vector<FilterSuggestion> matches;
    filterIndexMatches(words, tokens, phrase, matches);
    for (const FilterSuggestion& s : matches)
    {
        const SearchEntry& e = search.index[s.entry];
        // (a page linked from this one: its row here, matched above)
        if (pageBelow(e.page, page) && !(e.isPage && homeOf(e.page) == page))
        {
            filterPanel.suggestions.pushBack(s);
            filterPanel.below++;
        }
    }
    za::stableSort(filterPanel.suggestions.begin(),
                   filterPanel.suggestions.end(),
                   [](const FilterSuggestion& a, const FilterSuggestion& b) { return a.score > b.score; });
}

// The page's text set: its rows marked again, the best row here selected (else the cursor kept on a row shown).
void filterSetQuery(int page, const za::String& text)
{
    if (!text.empty() && search.index.empty())
    {
        // (the pages below's rows: Search's index, built once; before the text's version, as the pages it builds are
        // marked again after with all of it: a submenu's row kept for its matches, applyFilter)
        buildSearchIndex();
    }
    filterPanel.query[page] = text;
    filterPanel.version++;
    filterPanel.keep[page] = 0;
    // (rows hidden or shown and the cursor moved under a slider held or a drop-down open: both let go, menufilter)
    ui().sliderGrab = false;
    closeDropDown();
    const za::Vector<Item>& list = items(page);
    if (page != ui().page)
    {
        return;
    }
    filterRefresh();
    int& cursor = ui().cursors[page];
    for (const FilterSuggestion& s : filterPanel.suggestions)
    {
        if (s.row >= 0)
        {
            cursor             = s.row;
            ui().scrolls[page] = 0; // (scrolled to show it as the page is drawn)
            return;
        }
    }
    if (cursor >= static_cast<int>(list.size()) || list[cursor].hidden)
    {
        cursor             = firstSetting(list);
        ui().scrolls[page] = 0;
    }
}

// A letter typed into the box (keyBackspace: the last taken off; keyClear: the box emptied).
void filterType(char ch)
{
    const int  page = ui().page;
    za::String text = filterPanel.query[page];
    if (ch == keyBackspace)
    {
        if (textedit::key(text, filterPanel.edit[page], filterMaxQuery, K_BACKSPACE, true) != TEXTEDIT_CHANGED)
        {
            return;
        }
    }
    else if (ch == keyClear)
    {
        text                   = za::String{};
        filterPanel.edit[page] = textedit::StringField{};
    }
    else if (textedit::typeChar(text, filterPanel.edit[page], filterMaxQuery, ch) != TEXTEDIT_CHANGED)
    {
        return;
    }
    filterSetQuery(page, text);
}

// Every section of the page shown folded (Collapse All) or open (Expand All).
void filterFoldAll(bool fold)
{
    const int page = ui().page;
    if (!foldsOn(page))
    {
        return;
    }
    za::Vector<za::String> headers;
    for (const Item& item : items(page))
    {
        if (item.kind == Item::Header && item.label && item.label[0])
        {
            headers.pushBack(za::String{item.label});
        }
    }
    for (const za::String& h : headers)
    {
        setFolded(page, h.cStr(), fold);
    }
    const za::Vector<Item>& list   = items(page);
    int&                    cursor = ui().cursors[page];
    if (fold && cursor < static_cast<int>(list.size()) && list[cursor].kind != Item::Header)
    {
        if (const int h = headerOf(list, cursor); h >= 0)
        {
            cursor = h; // (its row folded away: on its section's header)
        }
    }
    qvr::menuui::uiSound(qvr::menuui::UiSound::Adjust);
}

// The other mode's rows greyed out (0) or hidden (1): the cursor kept on a row shown.
void filterSetOtherMode(int hide)
{
    Cvar_SetValueQuick(&vr_menu_other_mode, static_cast<float>(hide));
    const int               page   = ui().page;
    const za::Vector<Item>& list   = items(page);
    int&                    cursor = ui().cursors[page];
    if (cursor >= static_cast<int>(list.size()) || list[cursor].hidden)
    {
        cursor = firstSetting(list);
    }
    qvr::menuui::uiSound(qvr::menuui::UiSound::Adjust);
}

// Suggestion `i` picked: a row here selected (flashed, centred), a page below's opened on its row (Search's way).
void filterOpen(int i)
{
    filterRefresh();
    if (i < 0 || i >= static_cast<int>(filterPanel.suggestions.size()))
    {
        return;
    }
    const FilterSuggestion s = filterPanel.suggestions[i];
    if (s.row >= 0)
    {
        const int page     = ui().page;
        ui().cursors[page] = s.row;
        ui().flashPage     = page;
        ui().flashRow      = s.row;
        ui().flashStart    = realtime;
        ui().flashCentre   = true;
        qvr::menuui::uiSound(qvr::menuui::UiSound::Select);
        return;
    }
    openEntry(s.entry);
}

// ----------------------------------------------------------------------------
// Layout and drawing
// ----------------------------------------------------------------------------

// Panel `f` (its x0, x1, top and bottom set; cr: the canvas's right) kept clear of the banner, its parts placed: the
// box, the count, the suggestions and (buttons: a settings page's) Expand/Collapse All and Grey/Hide at its foot; shown
// if it has room. A settings page's (filterLayout) and a list menu's (listFilterLayout).
void filterPlaceParts(FilterLayout& f, float cr, bool buttons)
{
    // Clear of the banner (the VR menu style's logo column, where it reaches the panel): narrower beside it while the
    // panel keeps its least width there (listpanelpos: a 16:9 window's right column; above it, it was a few rows
    // tall), else above it. Its full-size place, not as drawn: the menu's content narrows the banner differently on
    // each menu, and the panel's place is the same on all.
    float bx0, bx1, by0, by1;
    if (menuui::bannerColumnNominal(bx0, bx1, by0, by1) && bx0 < f.x1 + 2.f && bx1 > f.x0 - 2.f && by1 > f.top &&
        by0 < f.bottom)
    {
        if (bx0 - 4.f - f.x0 >= za::fmin(cr - 4.f - f.x0, filterPanelMinWidth))
        {
            f.x1 = bx0 - 4.f;
        }
        else
        {
            f.bottom = za::fmin(f.bottom, by0 - 4.f);
        }
    }
    f.boxY              = f.top + 9.f + f.half / f.k;
    f.countY            = f.boxY + (f.half + 3.f) / f.k;
    f.listTop           = f.countY + 9.f;
    f.modeY             = buttons ? f.bottom - 8.f : -1e9f; // (no buttons: never hit)
    f.foldY             = buttons ? f.modeY - 14.f : -1e9f;
    f.modeX             = f.x0 + 4.f + 5.f * 10.f + 2.f; // (after "Flat only:")
    const float listEnd = buttons ? f.foldY - 8.f : f.bottom - 3.f;
    f.rows              = CLAMP(0, static_cast<int>((listEnd - f.listTop) / filterSuggestHeight), filterSuggestMax);
    f.shown             = f.x1 - f.x0 >= filterPanelMinWidth && listEnd >= f.listTop;
}

// The filter panel's place, the same on every screen that has one (listpanelpos, his words 2026-12-05: "The position
// of the filter panel and its layout should be consistent in all screens, please use the same code path"): the settings
// pages (filterLayout: Select Campaign, Choose a Map...) and the list menus (listFilterLayout: Play Custom Map, Load
// Autosave). In the right column: from the content column's right edge and vr_menu_column_gap (never over the centre
// area nor its border), as wide as the canvas leaves room for up to filterPanelMaxWidth; down the free height between
// the top right corner's status box and the bottom right corner's zoom buttons, filterPanelGap from each (so centred
// between them). No content column (no menu open): not shown. Its parts: filterPlaceParts (buttons: a settings page's).
[[nodiscard]] FilterLayout filterPanelPlace(bool buttons)
{
    FilterLayout f;
    float        cx0, cx1, cy0, cy1;
    if (VR_MenuPreview() || !menuui::contentColumn(cx0, cx1, cy0, cy1))
    {
        return f;
    }
    drawtransform_t t;
    Draw_GetCanvasTransform(CANVAS_MENU, &t);
    float canvasLeft, canvasTop, cr, canvasBottom;
    Draw_GetTransformBounds(&t, &canvasLeft, &canvasTop, &cr, &canvasBottom);
    f.k               = za::fmax(1.f, -t.scale[1] * vid.guiheight / (t.scale[0] * vid.guiwidth));
    f.x0              = cx1 + CLAMP(0.f, vr_menu_column_gap.value, 64.f);
    f.x1              = za::fmin(cr - 4.f, f.x0 + filterPanelMaxWidth);
    const float above = za::fmax(canvasTop, menuui::statusBottom(cr)); // (as if it reached under the status box)
    const float below = za::fmin(canvasBottom, menuui::zoomButtonsTop());
    f.top             = above + filterPanelGap / f.k;
    f.bottom          = below - filterPanelGap / f.k;
    filterPlaceParts(f, cr, buttons);
    return f;
}

[[nodiscard]] FilterLayout filterLayout()
{
    if (m_state != m_vr || !filterPageKind(ui().page))
    {
        return FilterLayout{};
    }
    return filterPanelPlace(true);
}

// The page shown has the panel (laid out now: a key can come before the page is drawn, and a hidden flat window draws
// nothing).
[[nodiscard]] bool filterActive()
{
    return filterLayout().shown;
}

[[nodiscard]] bool onFilterPanel(const FilterLayout& f, float x, float y)
{
    return f.shown && x >= f.x0 - 2.f && x <= f.x1 + 2.f && y >= f.top && y <= f.bottom;
}

// The part of panel `f` at (x, y): with text in its box (its x), `suggestions` listed (a list menu's panel: no buttons).
[[nodiscard]] int filterHitAt(const FilterLayout& f, float x, float y, bool hasText, int suggestions)
{
    if (!onFilterPanel(f, x, y))
    {
        return FilterNone;
    }
    const float boxHalf = (f.half + 1.f) / f.k;
    if (za::fabs(y - f.boxY) <= boxHalf)
    {
        return hasText && x >= f.x1 - 14.f ? FilterClear : FilterBox;
    }
    if (y >= f.listTop && f.rows > 0)
    {
        const int i = static_cast<int>((y - f.listTop) / filterSuggestHeight);
        if (i < f.rows && i < suggestions)
        {
            return FilterSuggest + i;
        }
    }
    const float buttonHalf = 6.5f / f.k;
    const float mid        = (f.x0 + f.x1) * 0.5f;
    if (za::fabs(y - f.foldY) <= buttonHalf)
    {
        return x < mid ? FilterExpand : FilterCollapse;
    }
    if (za::fabs(y - f.modeY) <= buttonHalf && x >= f.modeX)
    {
        return x < (f.modeX + f.x1 - 4.f) * 0.5f ? FilterGrey : FilterHide;
    }
    return FilterNone;
}

// The settings page's panel's part at (x, y).
[[nodiscard]] int filterHitAt(const FilterLayout& f, float x, float y)
{
    return filterHitAt(f, x, y, !filterPanel.query[ui().page].empty(), static_cast<int>(filterPanel.suggestions.size()));
}

// Text that keeps its end where it is cut ("..ands > Grips"): a path.
void filterTextEnd(float x, float y, float size, float width, const char* text, bool white)
{
    const int fit = q_max(static_cast<int>(width / size), 0);
    const int n   = static_cast<int>(strlen(text));
    if (n <= fit)
    {
        searchText(x, y, size, width, text, white);
        return;
    }
    for (int i = 0; i < fit; i++)
    {
        const char c = i < 2 ? '.' : text[n - fit + i];
        Draw_CharacterEx(x + size * static_cast<float>(i), y, size, size, white ? c : (c | 128));
    }
}

void drawFilterButton(const menupaint::Painter& p,
                      const FilterLayout&       f,
                      float                     x0,
                      float                     x1,
                      float                     yc,
                      const char*               label,
                      bool                      hot,
                      bool                      chosen,
                      bool                      enabled)
{
    namespace colors = menupaint::colors;
    const float half = 5.5f;
    p.rounded(x0, x1, yc, half, 2.5f, (hot || chosen) && enabled ? colors::highlightEdge : colors::boxBorder);
    p.rounded(x0 + 1.f, x1 - 1.f, yc, half - 1.f, 2.f, hot && enabled ? colors::buttonHover : colors::boxFill);
    const float w = 6.f * static_cast<float>(strlen(label));
    searchText((x0 + x1 - w) * 0.5f, yc - 3.f, 6.f, x1 - x0 - 2.f, label, enabled && (hot || chosen));
    if (chosen)
    {
        p.rect(x0 + 5.f, x1 - 5.f, yc + (half - 1.8f) / f.k, 0.6f, colors::fill);
    }
}

// The panel's frame and title, its text box (what is typed, its end if it is long, and a caret; an x to clear it) and
// the line under it: a settings page's (drawFilterPanel) and a list menu's (listFilterDraw) alike.
void drawFilterTop(const menupaint::Painter& p,
                   const FilterLayout&       f,
                   const char*               title,
                   const za::String&         query,
                   textedit::StringField&    edit,
                   int                       hover,
                   const char*               count)
{
    namespace colors    = menupaint::colors;
    const float width   = f.x1 - f.x0;
    const float mid     = (f.top + f.bottom) * 0.5f;
    const float halfAll = (f.bottom - f.top) * 0.5f * f.k;
    p.rounded(f.x0, f.x1, mid, halfAll, 4.f, colors::boxBorder);
    p.rounded(f.x0 + 1.f, f.x1 - 1.f, mid, halfAll - 1.f, 3.f, colors::boxFill);
    searchText(f.x0 + 4.f, f.top + 3.f, 6.f, width - 8.f, title, false);
    const bool boxLit = hover == FilterBox || filterPanel.padKeyboard;
    p.rounded(f.x0 + 3.f, f.x1 - 3.f, f.boxY, f.half, 3.f, boxLit ? colors::highlightEdge : colors::boxBorder);
    p.rounded(f.x0 + 4.f, f.x1 - 4.f, f.boxY, f.half - 1.f, 2.f, colors::track);
    const float textWidth = width - 8.f - 8.f - 12.f;
    if (query.empty())
    {
        searchText(f.x0 + 7.f, f.boxY - 3.5f, 7.f, textWidth, "Type to filter...", false);
    }
    else
    {
        textedit::drawString(query, edit, f.x0 + 7.f, f.boxY - 3.5f, 7.f, textWidth); // (textedit)
        searchText(f.x1 - 13.f, f.boxY - 3.5f, 7.f, 8.f, "x", hover == FilterClear);
    }
    searchText(f.x0 + 5.f, f.countY, 5.f, width - 10.f, count, false);
}

// Suggestion `i`: its name and, under it, where it is; the first (the best) framed, the one under the pointer lit.
void drawFilterSuggestion(const menupaint::Painter& p, const FilterLayout& f, int i, const char* name, const char* where, bool hot)
{
    namespace colors  = menupaint::colors;
    const float width = f.x1 - f.x0;
    const float y     = f.listTop + filterSuggestHeight * static_cast<float>(i);
    const float yc    = y + filterSuggestHeight * 0.5f - 0.5f;
    if (i == 0)
    {
        p.rounded(f.x0 + 3.f, f.x1 - 3.f, yc, 6.8f * f.k, 2.f, colors::highlightEdge); // (the most relevant)
        p.rounded(f.x0 + 4.f, f.x1 - 4.f, yc, 6.8f * f.k - 1.f, 2.f, hot ? colors::buttonHover : colors::boxFill);
    }
    else if (hot)
    {
        p.rounded(f.x0 + 3.f, f.x1 - 3.f, yc, 6.8f * f.k, 2.f, colors::buttonHover);
    }
    searchText(f.x0 + 7.f, y + 1.5f, 6.f, width - 12.f, name, i == 0 || hot);
    filterTextEnd(f.x0 + 7.f, y + 8.5f, 5.f, width - 12.f, where, false);
}

void drawFilterPanel()
{
    const FilterLayout f    = filterLayout();
    const int          page = ui().page;
    filterPanel.shown       = f.shown;
    filterPanel.shownPage   = page;
    if (!f.shown)
    {
        if (page >= 0 && page < pageCount && !filterPanel.query[page].empty())
        {
            filterPanel.query[page] = za::String{}; // (no room for it now: the page whole again)
            filterPanel.version++;
        }
        return;
    }
    filterRefresh();
    const menupaint::Painter p;
    const za::String&        query = filterPanel.query[page];
    const int                hover = filterPanel.hover;

    // How many match; the suggestions, the best lit.
    char count[64];
    if (query.empty())
    {
        q_snprintf(count, sizeof(count), "Titles, cvars and help");
    }
    else if (filterPanel.here + filterPanel.below == 0)
    {
        q_snprintf(count, sizeof(count), "No match");
    }
    else
    {
        q_snprintf(count, sizeof(count), "%d here, %d in submenus", filterPanel.here, filterPanel.below);
    }
    drawFilterTop(p, f, "Filter this page", query, filterPanel.edit[page], hover, count);
    const int n = q_min(f.rows, static_cast<int>(filterPanel.suggestions.size()));
    for (int i = 0; i < n; i++)
    {
        const FilterSuggestion& s = filterPanel.suggestions[i];
        char                    name[80];
        const char*             where = "on this page";
        if (s.row >= 0)
        {
            q_snprintf(name, sizeof(name), "%s", filterRowText(menuPages.built[page][s.row]));
        }
        else
        {
            const SearchEntry& e = search.index[s.entry];
            q_snprintf(name, sizeof(name), "%s%s", e.label.cStr(), e.isPage ? " >" : "");
            where = e.path.cStr();
        }
        drawFilterSuggestion(p, f, i, name, where, hover == FilterSuggest + i);
    }

    // Expand All, Collapse All; the other mode's rows.
    const bool folding = foldsOn(page);
    drawFilterButton(p, f, f.x0 + 4.f, (f.x0 + f.x1) * 0.5f - 1.5f, f.foldY, "Expand all", hover == FilterExpand, false, folding);
    drawFilterButton(p, f, (f.x0 + f.x1) * 0.5f + 1.5f, f.x1 - 4.f, f.foldY, "Collapse all", hover == FilterCollapse, false, folding);
    searchText(f.x0 + 5.f, f.modeY - 2.5f, 5.f, f.modeX - f.x0 - 6.f, vrActive() ? "Flat only:" : "VR only:", false);
    const bool  hide  = vr_menu_other_mode.value != 0.f;
    const float split = (f.modeX + f.x1 - 4.f) * 0.5f;
    drawFilterButton(p, f, f.modeX, split - 1.5f, f.modeY, "Grey", hover == FilterGrey, !hide, true);
    drawFilterButton(p, f, split + 1.5f, f.x1 - 4.f, f.modeY, "Hide", hover == FilterHide, hide, true);
}

// ----------------------------------------------------------------------------
// Input
// ----------------------------------------------------------------------------

// The laser or the mouse over the panel: its part under it lit (true: on the panel, the rows left alone).
bool filterMouse(float x, float y)
{
    const FilterLayout f   = filterLayout();
    const int          was = filterPanel.hover;
    filterPanel.hover      = filterHitAt(f, x, y);
    if (filterPanel.hover != was && filterPanel.hover != FilterNone && ui_mouse_sound.value)
    {
        qvr::menuui::uiSound(qvr::menuui::UiSound::Move);
    }
    return onFilterPanel(f, x, y);
}

// A part of the panel pressed (FilterHit).
void filterPress(int hit)
{
    const int page = ui().page;
    switch (hit)
    {
        case FilterBox:
            filterPanel.padKeyboard = !filterPanel.padKeyboard;
            qvr::menuui::uiSound(qvr::menuui::UiSound::Select);
            break;
        case FilterClear:
            filterSetQuery(page, za::String{});
            qvr::menuui::uiSound(qvr::menuui::UiSound::Adjust);
            break;
        case FilterExpand:
            filterFoldAll(false);
            break;
        case FilterCollapse:
            filterFoldAll(true);
            break;
        case FilterGrey:
            filterSetOtherMode(0);
            break;
        case FilterHide:
            filterSetOtherMode(1);
            break;
        default:
            if (hit >= FilterSuggest)
            {
                filterOpen(hit - FilterSuggest);
            }
            break;
    }
}

// bugs1207: a pad's B while the box's on-screen keyboard shows (X or a click on the box opened it): the keyboard hidden
// and nothing else (true: taken); a second B goes back. Shown: the flat screen's (vr_vkeyboard flatWanted), or the one
// Splitscreen's map list steers with its pads (X's: their sticks on the menu's cursor). Otherwise (the headset's
// floating keyboard, always there) B goes back.
bool filterKeyboardBack(int key)
{
    if (key != K_BBUTTON || !qvr::menu::filterKeyboardWanted() ||
        (!qvr::vkeyboard::flatShown() && !M_Splitscreen_OwnsPads()))
    {
        return false;
    }
    filterPanel.padKeyboard = false;
    qvr::menuui::uiSound(qvr::menuui::UiSound::Adjust);
    return true;
}

// The page's keys the panel takes first (true: taken): a click on it; X (the flat gamepad's keyboard for the box);
// while there is text, Backspace takes a letter off, Escape clears it, Enter goes to the best suggestion when nothing
// here matches.
bool filterKey(int key)
{
    const int page = ui().page;
    if (!filterActive())
    {
        return false;
    }
    if (key == K_MOUSE1)
    {
        const FilterLayout f = filterLayout();
        if (!onFilterPanel(f, m_mousex, m_mousey))
        {
            return false;
        }
        const int hit = filterHitAt(f, m_mousex, m_mousey);
        if (hit == FilterBox && !filterPanel.query[page].empty())
        {
            textedit::mouseDown(filterPanel.query[page], filterPanel.edit[page], filterMaxQuery, m_mousex, m_mousey);
        }
        filterPress(hit);
        return true;
    }
    if (filterKeyboardBack(key))
    {
        return true;
    }
    if (!filterPanel.query[page].empty())
    {
        // The box's editing keys (textedit): Home, End, Delete, Shift's and Ctrl's (Left and Right alone: the rows').
        za::String text = filterPanel.query[page];
        const int  r    = key == K_BACKSPACE ? TEXTEDIT_IGNORED
                                             : textedit::key(text, filterPanel.edit[page], filterMaxQuery, key, false);
        if (r == TEXTEDIT_CHANGED)
        {
            filterSetQuery(page, text);
        }
        if (r != TEXTEDIT_IGNORED)
        {
            return true;
        }
    }
    if (key == K_XBUTTON)
    {
        filterPress(FilterBox);
        return true;
    }
    if (filterPanel.query[page].empty())
    {
        return false;
    }
    switch (key)
    {
        case K_BACKSPACE:
            filterType(keyBackspace);
            return true;
        case K_ESCAPE:
            filterSetQuery(page, za::String{});
            qvr::menuui::uiSound(qvr::menuui::UiSound::Adjust);
            return true;
        case K_ENTER:
        case K_KP_ENTER:
            filterRefresh();
            if (filterPanel.matched == 0 && !filterPanel.suggestions.empty())
            {
                filterOpen(0);
                return true;
            }
            return false;
        default:
            return false;
    }
}

// The page shown with its cursor on a row the filter leaves out (put there by a path, Search, menu_vr): that row kept
// shown (with its header), the text left as it is.
bool filterKeepCursor(const za::Vector<Item>& list, int cursor)
{
    const int page = ui().page;
    // (a header never: shown only with a row of its section; the cursor on one when nothing is shown, as firstSetting
    // leaves it, kept the stray "Calibration" header, his item 5 of 2026-11-30)
    if (cursor < 0 || cursor >= static_cast<int>(list.size()) || !list[cursor].hidden ||
        list[cursor].kind == Item::Header || filterPanel.keep[page] == cursor + 1)
    {
        return false;
    }
    filterPanel.keep[page]    = cursor + 1;
    filterPanel.applied[page] = 0; // (marked again at the next items())
    return true;
}

// The mouse or the laser in the scrollbar's column (as far right as the filter panel, where it is shown).
[[nodiscard]] bool onScrollColumn(float x)
{
    const bool panel = filterActive();
    return x >= static_cast<float>(ui().scrollbarX - 8) && (!panel || x < static_cast<float>(ui().scrollbarX + 18));
}

// menu_vr filter [text] (tests): the page's text set (none: cleared), then FILTER|<shown rows>|<here>|<below>|<best>.
void filterCommand(const char* text)
{
    const int page = ui().page;
    if (!filterPageKind(page))
    {
        Con_Printf("menu_vr filter: no filter panel on %s\n", pages[page].title);
        return;
    }
    filterSetQuery(page, za::String{text ? text : ""});
    filterRefresh();
    int shown = 0;
    for (const Item& item : items(page))
    {
        shown += !item.hidden && item.kind != Item::Header;
    }
    const char* best = "";
    if (!filterPanel.suggestions.empty())
    {
        const FilterSuggestion& s = filterPanel.suggestions[0];
        best = s.row >= 0 ? filterRowText(menuPages.built[page][s.row]) : search.index[s.entry].label.cStr();
    }
    Con_Printf("FILTER|%d|%d|%d|%s\n", shown, filterPanel.here, filterPanel.below, best);
}
