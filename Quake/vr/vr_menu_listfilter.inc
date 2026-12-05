// vr_menu_listfilter.inc -- a list menu's filter panel (menufilter3, his items 6 and 9 of 2026-12-05): Load Autosave's
// (vr/iw/menu_autosaves.c) and Play Custom Map's (menu.c's Levels), the settings pages' panel (vr_menu_filter.inc)
// right of their scrollbar, drawn by the same code and worked the same way: its box (typed into from a keyboard, the
// floating keyboard in the headset, the flat gamepad's keyboard: X shows it), its x and Escape to clear it, Backspace,
// how many match, the best matches (Search's match: a row's name and the line under it) best first, one picked selected
// in the list. The menu keeps only the rows that match (VR_ListFilterAdd), the best selected as you type. No Expand or
// Collapse All, no Grey or Hide (no sections nor the other mode's rows there). Each list keeps its text while the game
// runs. menu_listfilter (tests) sets it; vr_menu_listfilter_test checks it. Included by vr_menu_help.inc after
// vr_menu_filter.inc.

struct ListFilterRow
{
    int        id{-1}; // the menu's own (a level's index, an autosave's)
    float      score{0.f};
    bool       shown{true};
    za::String name;
    za::String detail;
};

struct ListFilter
{
    za::String                query;
    textedit::StringField     edit;
    int                       version{1};
    za::Vector<ListFilterRow> rows;    // as the menu last listed them (VR_ListFilterAdd)
    za::Vector<int>           matches; // of them, those matched (with text), best first once sorted
    bool                      sorted{true};
    int                       shown{0};
    FilterLayout              layout;         // as last drawn
    bool                      laidOut{false}; // (not drawn yet: keys taken as if it were shown)
    int                       hover{FilterNone};
};
ListFilter listFilters[VR_LISTFILTER_COUNT]; // seat-shared, as the settings pages' panel (filterPanel)

[[nodiscard]] ListFilter* listFilter(int list)
{
    return list >= 0 && list < VR_LISTFILTER_COUNT ? &listFilters[list] : nullptr;
}

// The panel takes typing: on, and shown when last drawn (a list never drawn yet: as if it were).
[[nodiscard]] bool listFilterOn(const ListFilter& lf)
{
    return vr_menu_filter_panel.value != 0.f && (!lf.laidOut || lf.layout.shown);
}

// The list menu shown now that has a panel (VR_LISTFILTER_*), else -1.
[[nodiscard]] int listFilterShownList()
{
    if (key_dest != key_menu)
    {
        return -1;
    }
    if (m_state == m_maps)
    {
        return VR_LISTFILTER_LEVELS;
    }
    return m_state == m_autosaves && M_Autosaves_Filterable() ? VR_LISTFILTER_AUTOSAVES : -1;
}

void listFilterSet(ListFilter& lf, const za::String& text)
{
    lf.query = text;
    lf.version++;
}

// The box's text (a picked suggestion, the x, Escape: the list whole again).
void listFilterClear(ListFilter& lf)
{
    lf.edit = textedit::StringField{};
    listFilterSet(lf, za::String{});
}

extern "C" int VR_ListFilterReserve(void)
{
    return vr_menu_filter_panel.value != 0.f ? static_cast<int>(filterPanelWidth) + 8 : 0;
}

extern "C" int VR_ListFilterVersion(int list)
{
    const ListFilter* lf = listFilter(list);
    return lf ? lf->version : 0;
}

extern "C" const char* VR_ListFilterText(int list)
{
    const ListFilter* lf = listFilter(list);
    return lf && vr_menu_filter_panel.value != 0.f ? lf->query.cStr() : "";
}

extern "C" void VR_ListFilterClear(int list)
{
    if (ListFilter* lf = listFilter(list); lf && !lf->query.empty())
    {
        listFilterClear(*lf);
    }
}

extern "C" void VR_ListFilterBegin(int list)
{
    if (ListFilter* lf = listFilter(list))
    {
        lf->rows.clear();
        lf->matches.clear();
        lf->shown = 0;
    }
}

extern "C" int VR_ListFilterAdd(int list, int id, const char* name, const char* detail)
{
    ListFilter* lf = listFilter(list);
    if (!lf)
    {
        return 1;
    }
    ListFilterRow r;
    r.id     = id;
    r.name   = za::String{name ? name : ""};
    r.detail = za::String{detail ? detail : ""};
    za::Vector<za::String> words;
    za::Vector<za::String> tokens;
    const za::String       phrase = lowered(VR_ListFilterText(list));
    splitQuery(phrase, words, tokens);
    if (!words.empty())
    {
        // Each word typed found in its name or the line under it (no near misses: "e1m1" is not e1m2); the best first
        // by Search's score (the exact name first).
        SearchEntry e;
        e.lowLabel = lowered(r.name.cStr());
        e.lowHelp  = lowered(r.detail.cStr());
        r.shown    = true;
        for (const za::String& w : words)
        {
            r.shown = r.shown && (za::StringView{e.lowLabel}.find(za::StringView{w}) != za::StringView::nPos ||
                                  za::StringView{e.lowHelp}.find(za::StringView{w}) != za::StringView::nPos);
        }
        bool byCvar = false;
        r.score     = r.shown ? searchScore(e, words, tokens, phrase, byCvar, false) : 0.f;
        if (r.shown)
        {
            lf->matches.pushBack(static_cast<int>(lf->rows.size()));
            lf->sorted = false;
        }
    }
    const bool shown = r.shown;
    lf->shown += shown ? 1 : 0;
    lf->rows.pushBack(r);
    return shown ? 1 : 0;
}

// The matches best first (the list's order among equals).
void listFilterSort(ListFilter& lf)
{
    if (lf.sorted)
    {
        return;
    }
    za::stableSort(lf.matches.begin(), lf.matches.end(), [&](int a, int b) {
        return lf.rows[static_cast<za::SizeT>(a)].score > lf.rows[static_cast<za::SizeT>(b)].score;
    });
    lf.sorted = true;
}

extern "C" int VR_ListFilterBest(int list)
{
    ListFilter* lf = listFilter(list);
    if (!lf || lf->matches.empty())
    {
        return -1;
    }
    listFilterSort(*lf);
    return lf->rows[static_cast<za::SizeT>(lf->matches[0])].id;
}

// The panel's place: its left at x0 (right of the list's scrollbar), from top to bottom (menu y), as wide as the canvas
// leaves room for up to twice its width.
[[nodiscard]] FilterLayout listFilterLayout(float x0, float top, float bottom)
{
    FilterLayout    f;
    drawtransform_t t;
    Draw_GetCanvasTransform(CANVAS_MENU, &t);
    float canvasLeft, canvasTop, cr, canvasBottom;
    Draw_GetTransformBounds(&t, &canvasLeft, &canvasTop, &cr, &canvasBottom);
    f.k      = za::fmax(1.f, -t.scale[1] * vid.guiheight / (t.scale[0] * vid.guiwidth));
    f.x0     = x0;
    f.x1     = za::fmin(cr - 4.f, f.x0 + filterPanelMaxWidth);
    f.top    = za::fmax(top, menuui::statusBottom(f.x1) + 4.f);
    f.bottom = za::fmin(bottom, menuui::zoomButtonsTop() - 4.f);
    filterPlaceParts(f, cr, false);
    return f;
}

extern "C" void VR_ListFilterDraw(int list, float x0, float top, float bottom)
{
    ListFilter* lf = listFilter(list);
    if (!lf)
    {
        return;
    }
    lf->layout  = vr_menu_filter_panel.value != 0.f ? listFilterLayout(x0, top, bottom) : FilterLayout{};
    lf->laidOut = true;
    if (!lf->layout.shown)
    {
        if (!lf->query.empty())
        {
            listFilterClear(*lf); // (no room for it now: the list whole again)
        }
        return;
    }
    const FilterLayout&      f = lf->layout;
    const menupaint::Painter p;
    char                     count[64];
    if (lf->query.empty())
    {
        q_snprintf(count, sizeof(count), "Names and titles");
    }
    else if (lf->matches.empty())
    {
        q_snprintf(count, sizeof(count), "No match");
    }
    else
    {
        q_snprintf(count, sizeof(count), "%d of %d shown", lf->shown, static_cast<int>(lf->rows.size()));
    }
    drawFilterTop(p, f, "Filter this list", lf->query, lf->edit, lf->hover, count);
    listFilterSort(*lf);
    const int n = q_min(f.rows, static_cast<int>(lf->matches.size()));
    for (int i = 0; i < n; i++)
    {
        const ListFilterRow& r = lf->rows[static_cast<za::SizeT>(lf->matches[static_cast<za::SizeT>(i)])];
        drawFilterSuggestion(p, f, i, r.name.cStr(), r.detail.cStr(), lf->hover == FilterSuggest + i);
    }
}

extern "C" int VR_ListFilterMouse(int list, float x, float y)
{
    ListFilter* lf = listFilter(list);
    if (!lf || !lf->laidOut || !lf->layout.shown)
    {
        return 0;
    }
    const int was = lf->hover;
    lf->hover     = filterHitAt(lf->layout, x, y, !lf->query.empty(), static_cast<int>(lf->matches.size()));
    if (lf->hover != was && lf->hover != FilterNone && ui_mouse_sound.value)
    {
        qvr::menuui::uiSound(qvr::menuui::UiSound::Move);
    }
    return onFilterPanel(lf->layout, x, y) ? 1 : 0;
}

extern "C" int VR_ListFilterChar(int list, int key)
{
    ListFilter* lf = listFilter(list);
    if (!lf || !listFilterOn(*lf) || key < 32 || key >= 127)
    {
        return 0;
    }
    za::String text = lf->query;
    if (textedit::typeChar(text, lf->edit, filterMaxQuery, static_cast<char>(key)) == TEXTEDIT_CHANGED)
    {
        listFilterSet(*lf, text);
    }
    return 1;
}

extern "C" int VR_ListFilterKey(int list, int key)
{
    ListFilter* lf = listFilter(list);
    if (!lf || !listFilterOn(*lf))
    {
        return VR_LISTFILTER_NOTTAKEN;
    }
    if (key == K_MOUSE1)
    {
        if (!lf->laidOut || !onFilterPanel(lf->layout, m_mousex, m_mousey))
        {
            return VR_LISTFILTER_NOTTAKEN;
        }
        const int hit = filterHitAt(lf->layout, m_mousex, m_mousey, !lf->query.empty(), static_cast<int>(lf->matches.size()));
        if (hit == FilterBox)
        {
            if (!lf->query.empty())
            {
                textedit::mouseDown(lf->query, lf->edit, filterMaxQuery, m_mousex, m_mousey);
            }
            filterPanel.padKeyboard = !filterPanel.padKeyboard;
            qvr::menuui::uiSound(qvr::menuui::UiSound::Select);
        }
        else if (hit == FilterClear)
        {
            listFilterClear(*lf);
            qvr::menuui::uiSound(qvr::menuui::UiSound::Adjust);
        }
        else if (hit >= FilterSuggest && hit - FilterSuggest < static_cast<int>(lf->matches.size()))
        {
            listFilterSort(*lf);
            qvr::menuui::uiSound(qvr::menuui::UiSound::Select);
            return lf->rows[static_cast<za::SizeT>(lf->matches[static_cast<za::SizeT>(hit - FilterSuggest)])].id;
        }
        return VR_LISTFILTER_TAKEN;
    }
    if (!lf->query.empty())
    {
        // The box's editing keys (textedit): Home, End, Delete, Shift's and Ctrl's (Left and Right alone: the list's).
        za::String text = lf->query;
        const int r = key == K_BACKSPACE ? TEXTEDIT_IGNORED : textedit::key(text, lf->edit, filterMaxQuery, key, false);
        if (r == TEXTEDIT_CHANGED)
        {
            listFilterSet(*lf, text);
        }
        if (r != TEXTEDIT_IGNORED)
        {
            return VR_LISTFILTER_TAKEN;
        }
    }
    if (key == K_XBUTTON)
    {
        filterPanel.padKeyboard = !filterPanel.padKeyboard;
        qvr::menuui::uiSound(qvr::menuui::UiSound::Select);
        return VR_LISTFILTER_TAKEN;
    }
    if (lf->query.empty())
    {
        return VR_LISTFILTER_NOTTAKEN;
    }
    if (key == K_BACKSPACE)
    {
        za::String text = lf->query;
        if (textedit::key(text, lf->edit, filterMaxQuery, K_BACKSPACE, true) == TEXTEDIT_CHANGED)
        {
            listFilterSet(*lf, text);
        }
        return VR_LISTFILTER_TAKEN;
    }
    if (key == K_ESCAPE)
    {
        listFilterClear(*lf);
        qvr::menuui::uiSound(qvr::menuui::UiSound::Adjust);
        return VR_LISTFILTER_TAKEN;
    }
    return VR_LISTFILTER_NOTTAKEN;
}

// menu_listfilter <autosaves|levels> [text] (tests): the list's text set (none: cleared); the menu lists its rows again
// as it is next drawn or pressed. LISTFILTER|<list>|<text> said.
void listFilterCommand()
{
    if (Cmd_Argc() < 2)
    {
        Con_Printf("menu_listfilter <autosaves|levels> [text]: a list menu's filter panel's text\n");
        return;
    }
    const int   list = !q_strcasecmp(Cmd_Argv(1), "levels") ? VR_LISTFILTER_LEVELS : VR_LISTFILTER_AUTOSAVES;
    ListFilter& lf   = listFilters[list];
    lf.edit          = textedit::StringField{};
    listFilterSet(lf, za::String{Cmd_Argc() > 2 ? Cmd_Argv(2) : ""});
    Con_Printf("LISTFILTER|%s|%s\n", Cmd_Argv(1), lf.query.cStr());
}
