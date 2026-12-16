// Personal lists contain setting names and page titles only. Never persist values or cvar pointers.
using ShortcutNames = za::Vector<za::String>;

bool runSetupPage(int page)
{
    return page == pageIndex(pageRunSetup) || page == pageIndex(pageRunSetupHub);
}

bool shortcutList(int page)
{
    return page == pageIndex(pageFavorites) || page == pageIndex(pageRecentSettings) || page == pageIndex(pageRecentPages);
}

void loadShortcuts()
{
    if (!com_gamedir[0] || menuPages.profile == com_gamedir)
        return;
    menuPages.profile                        = com_gamedir;
    menuPages.resolvedFavorites              = -1;
    menuPages.done[pageIndex(pageFavorites)] = false;
    menuPages.favorites.clear();
    menuPages.edits.clear();
    menuPages.visits.clear();
    za::String text;
    if (!files::readText((menuPages.profile + "/menu_shortcuts.txt").cStr(), text))
        return;
    files::forLines(text,
                    [](za::StringView line)
    {
        if (line.endsWith('\r'))
            line.removeSuffix(1);
        if (line.size() < 3 || line[1] != ' ')
            return;
        if (line[0] == 'F')
        {
            const auto bar = line.find('|');
            if (bar == za::StringView::nPos || bar <= 2 || bar + 1 >= line.size())
                return;
            const int page = menu::pageByTitle(line.substrByPosLen(bar + 1));
            if (page < 0 || runSetupPage(page) || shortcutList(page) || page == pageIndex(pageChanged) ||
                page == pageIndex(pageShortcuts))
                return;
        }
        auto& list = line[0] == 'F' ? menuPages.favorites : line[0] == 'E' ? menuPages.edits : menuPages.visits;
        if ((line[0] == 'F' || (line[0] == 'E' && list.size() < 30) || (line[0] == 'P' && list.size() < 8)) &&
            line.size() < 512)
            list.emplaceBack(line.substrByPosLen(2));
    });
}

void saveShortcuts()
{
    za::String text;
    for (const auto& key : menuPages.favorites)
        text += za::String{"F "} + key + "\n";
    for (const auto& key : menuPages.edits)
        text += za::String{"E "} + key + "\n";
    for (const auto& key : menuPages.visits)
        text += za::String{"P "} + key + "\n";
    if (!menuPages.profile.empty() && !files::writeText((menuPages.profile + "/menu_shortcuts.txt").cStr(), text))
        Con_DWarning("Could not save menu shortcuts\n");
}

za::StringView shortcutName(const za::String& key)
{
    const za::StringView text{key};
    const auto           bar = text.find('|');
    return bar == za::StringView::nPos ? text : text.substrByPosLen(0, bar);
}

za::String settingKey(const char* name)
{
    // Keep the original page when editing a copy. Resolve just that page on the next launch.
    if (shortcutList(ui().page) || ui().page == pageIndex(pageChanged))
    {
        for (const auto* list : {&menuPages.favorites, &menuPages.edits})
            for (const auto& key : *list)
                if (shortcutName(key) == name)
                    return key;
    }
    const auto onPage = [&](int p)
    {
        return !shortcutList(p) && p != pageIndex(pageChanged) &&
               za::anyOf(menuPages.built[p].begin(), menuPages.built[p].end(), [&](const Item& row) {
            return row.cvar && !ZA_STRCMP(row.cvar->name, name);
        });
    };
    if (!ZA_STRCMP(name, "volume") || !ZA_STRCMP(name, "bgmvolume"))
        return za::String{name} + "|" + pages[pageIndex(pageVrsHudHapticsSound)].title;
    if (onPage(ui().page))
        return za::String{name} + "|" + pages[ui().page].title;
    for (int p = 0; p < pageCount; p++)
        if (onPage(p))
            return za::String{name} + "|" + pages[p].title;
    return za::String{name};
}

// Count and stars use the same resolved rows. A stale key must not hide a
// new pin for the same cvar on a different page.
bool pinnedSetting(const char* name)
{
    if (menuPages.resolvedFavorites >= 0)
    {
        const auto& rows = menuPages.built[pageIndex(pageFavorites)];
        return za::anyOf(rows.begin(), rows.end(), [&](const Item& row) {
            return row.cvar && !ZA_STRCMP(row.cvar->name, name);
        });
    }
    return za::anyOf(menuPages.favorites.begin(), menuPages.favorites.end(), [&](const za::String& key) {
        return shortcutName(key) == name;
    });
}

void rememberShortcut(ShortcutNames& list, const char* name, int limit, bool toggle = false, int source = -1)
{
    loadShortcuts();
    if (!toggle && !list.empty() && shortcutName(list[0]) == name &&
        (&list == &menuPages.visits || list[0].size() > ZA_STRLEN(name)))
        return;
    const bool    found = toggle && pinnedSetting(name);
    ShortcutNames next;
    if (!toggle || !found)
        next.pushBack(&list == &menuPages.visits ? za::String{name}
                      : source >= 0              ? za::String{name} + "|" + pages[source].title
                                                 : settingKey(name));
    for (const auto& key : list)
        if (shortcutName(key) != name && static_cast<int>(next.size()) < limit)
            next.pushBack(key);
    list = ZA_MOVE(next);
    if (&list == &menuPages.favorites)
        menuPages.resolvedFavorites = -1;
    saveShortcuts();
}

bool canFavorite(const Item& item, int page)
{
    return !runSetupPage(page) && item.cvar && item.cvar != &vr_menu_level && item.kind != Item::Action &&
           item.kind != Item::Header && !slotValue(*item.cvar);
}

// Only explicit edits reach this function. Do not monitor cvar callbacks, config loads or temporary engine overrides.
void noteEdit(const cvar_t* var)
{
    if (var && var != &vr_menu_level && !slotValue(*var) && m_state == m_vr)
        rememberShortcut(menuPages.edits, var->name, 30);
}

void notePage(int page)
{
    loadShortcuts();
    if (!worldPanelPage(page) && !shortcutList(page) && page != pageIndex(pageShortcuts) && page != pageIndex(pageSearch) &&
        page != pageIndex(pageConsole) && page != pageIndex(pageMaps) && page != pageIndex(pageChanged))
        rememberShortcut(menuPages.visits, pages[page].title, 8);
}
