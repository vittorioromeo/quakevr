// vr_menu_instances.inc -- menu instances (the toolgun's and the corner's menus), the toolgun's cheats, jumps to pages, scrolling.
// Split from vr_menu.cpp (a move): included where it was, so it shares that file's (anonymous-namespace) state.

bool qvr::menu::bodyClonePage()
{
    if (key_dest != key_menu || m_state != m_vr || ui().page < 0 || ui().page >= pageCount)
    {
        ui().bodyCloneLatch = -1;
        return false;
    }
    const PageRef b = PageRef::at(ui().page);
    if (vr_menu_body_clone.value >= 2.f || b == pageFlashlightMounts || b == pageWofsHolstered || b == pageVrsRangerHead ||
        b == pageHolsterZones || b == pageSeatedHolsters || b == pageVrsBodyEquipment || b == pageVrsHolsters ||
        (b == pageArmourStudio && static_cast<int>(vr_armourstudio_kind.value) == qvr::armourdata::KindPlayer) ||
        ui().bodyCloneLatch == ui().page)
    {
        return true;
    }
    const cvar_t* chosen = selectedSetting();
    ui().bodyCloneLatch  = chosen && tweaksBody(chosen->name) ? ui().page : -1;
    return ui().bodyCloneLatch == ui().page;
}

bool qvr::menu::armourStudioPage()
{
    return key_dest == key_menu && m_state == m_vr && ui().page >= 0 && ui().page < pageCount &&
           PageRef::at(ui().page) == pageArmourStudio;
}

bool qvr::menu::voiceChatPage()
{
    return key_dest == key_menu && m_state == m_vr && ui().page >= 0 && ui().page < pageCount &&
           PageRef::at(ui().page) == pageVoiceChat;
}

int qvr::menu::currentPage()
{
    return ui().page;
}

int qvr::menu::currentInstance()
{
    return currentMenu;
}

void qvr::menu::selectInstance(int instance)
{
    instance = CLAMP(0, instance, instanceSlots - 1); // (the world's too: worldDraw and the others below)
    if (instance == currentMenu)
    {
        return;
    }
    // Quake's menu state and the menus' mouse go with the instance (MenuInstance::quakeState).
    ui().quakeState = static_cast<int>(m_state);
    ui().mouseX     = m_mousex;
    ui().mouseY     = m_mousey;
    currentMenu     = instance;
    m_state         = static_cast<m_state_e>(ui().quakeState);
    m_mousex        = ui().mouseX;
    m_mousey        = ui().mouseY;
    M_RefreshBounds(); // (its menu's layout: the lists' mouse)
}

bool qvr::menu::instanceOpen(int instance)
{
    if (instance <= 0)
    {
        return key_dest == key_menu && mainState() != m_none;
    }
    // (Hidden while the menu is closed: the panels stay open in their places, shown again when it opens, MULTI_MENU.md.)
    return instance < instanceCount && menuInstances[instance].open && key_dest == key_menu && mainState() != m_none;
}

int qvr::menu::openInstances()
{
    int n = 0;
    for (int i = 0; i < instanceCount; i++)
    {
        n += instanceOpen(i) ? 1 : 0;
    }
    return n;
}

int qvr::menu::mainState()
{
    return currentMenu == 0 ? static_cast<int>(m_state) : menuInstances[0].quakeState;
}

bool qvr::menu::openInstance()
{
    if (key_dest != key_menu || m_state == m_none)
    {
        return false;
    }
    glm::vec3 corner, xAxis, yAxis;
    if (!panel::menuQuad(hands::current(), 0, corner, xAxis, yAxis))
    {
        Con_Printf("New Panel: only with the menu in the headset\n");
        qvr::menuui::uiSound(qvr::menuui::UiSound::Move);
        return false;
    }
    int slot = -1;
    for (int i = 1; i < instanceCount && slot < 0; i++)
    {
        slot = menuInstances[i].open ? -1 : i;
    }
    if (slot < 0)
    {
        Con_Printf("New Panel: %d panels open at most\n", instanceCount);
        qvr::menuui::uiSound(qvr::menuui::UiSound::Move);
        return false;
    }

    // The page shown here (not one for one panel at a time), else the VR Settings; each page's selection and scroll as
    // here, nothing under way.
    const int target = (m_state == m_vr || m_state == m_confirm) && !oneViewerGroup(ui().page) ? ui().page : PageMain;
    MenuInstance&       n    = menuInstances[slot];
    const MenuInstance& from = ui();
    n                        = MenuInstance{};
    for (int p = 0; p < pageCount; p++)
    {
        n.cursors[p]     = from.cursors[p];
        n.scrolls[p]     = from.scrolls[p];
        n.leftAnchors[p] = from.leftAnchors[p];
        n.visits[p]      = from.visits[p];
    }
    n.visitCount = from.visitCount;
    n.open       = true;
    n.quakeState = m_vr;
    n.page       = PageMain;

    selectInstance(slot);
    navReset();
    if (target == PageMain)
    {
        navPush(PageMain);
        showPage(PageMain);
    }
    else
    {
        openInTree(target);
    }
    panel::openMenuPanel(slot);
    qvr::menuui::uiSound(qvr::menuui::UiSound::Select);
    Con_DPrintf("menu panel %d opened: %s\n", slot + 1, pages[ui().page].title);
    return true;
}

namespace
{
void closeQuietly(int instance)
{
    if (instance <= 0 || instance >= menu::instanceCount || !menuInstances[instance].open)
    {
        return;
    }
    panel::closeMenuPanel(instance);
    if (currentMenu == instance)
    {
        menu::selectInstance(0);
    }
    menuInstances[instance].open       = false;
    menuInstances[instance].quakeState = m_none;
}
} // namespace

void qvr::menu::closeInstance(int instance)
{
    if (instance > 0 && instance < instanceCount && menuInstances[instance].open)
    {
        closeQuietly(instance);
        qvr::menuui::uiSound(qvr::menuui::UiSound::Select);
    }
}

void qvr::menu::tidyInstances()
{
    bool extras = false;
    for (int i = 1; i < instanceCount; i++)
    {
        extras = extras || menuInstances[i].open;
    }
    if (!extras)
    {
        return;
    }
    if (key_dest != key_menu || mainState() == m_none)
    {
        // The menu closed (from whichever panel): the panels are hidden, not closed (instanceOpen), each keeping its
        // page and place; the first is the current one again.
        if (currentMenu != 0)
        {
            const bool none = m_state == m_none;
            m_state         = m_vr;
            selectInstance(0);
            if (none)
            {
                m_state = m_none;
            }
        }
        return;
    }
    if (currentMenu != 0 && m_state != m_vr && m_state != m_confirm && m_state != m_maps)
    {
        // Out of the VR pages to one of Quake's menus (single: on the first panel; the Levels, from the corner's
        // button, stay on the panel pressed on); this panel stays on its page.
        const m_state_e state = m_state;
        m_state               = m_vr;
        selectInstance(0);
        m_state = state;
    }
}

void qvr::menu::drawInstance(int instance)
{
    const int was = currentMenu;
    drawnInstance = instance;
    selectInstance(instance);
    M_DrawPanel();
    selectInstance(was);
    drawnInstance = -1;
}

namespace
{

// The world instance current for a moment (menu::worldDraw, worldMouse, worldClick; vr_worldui.cpp): the menu's keys
// (key_dest: the menu code acts only in the menu) and the left mouse button held as asked (a slider's drag lets go when
// it is up: VR_Menu_Mousemove), on `page` (its own view of it: shown afresh when it showed another, or a click took it
// to another page or menu). All put back at its end: the game keeps the keys, the menus their state.
class WorldScope
{
public:
    WorldScope(int slot, int page, bool held) : was{currentMenu}, keys{key_dest}, mouse1{Key_Seat()->down[K_MOUSE1]}
    {
        key_dest                   = key_menu;
        Key_Seat()->down[K_MOUSE1] = held ? true : false;
        MenuInstance& w            = menuInstances[slot];
        const bool    fresh        = !w.open;
        if (fresh)
        {
            w      = MenuInstance{};
            w.open = true; // (its rows re-anchored with the panels' when its page is built again: items())
        }
        w.quakeState = m_vr;
        menu::selectInstance(slot);
        m_state = m_vr;
        menuui::setWorldHeight(worldHeights[slot - menu::worldInstance]); // (a tall panel's own: before its page's layout)
        if (fresh || ui().page != page)
        {
            navReset();
            navPush(page);
            showPage(page);
        }
    }
    ~WorldScope()
    {
        menuui::setWorldHeight(0);
        m_state = m_vr; // (a click that opened a dialog or one of Quake's menus: this panel stays on its page)
        menu::selectInstance(was);
        key_dest                   = keys;
        Key_Seat()->down[K_MOUSE1] = mouse1;
    }
    WorldScope(const WorldScope&)            = delete;
    WorldScope& operator=(const WorldScope&) = delete;

private:
    int       was;
    keydest_t keys;
    qboolean  mouse1;
};

} // namespace

void qvr::menu::worldDraw(int panel, int page, float (&transform)[4], bool held)
{
    const WorldScope scope{worldSlot(panel), page, held};
    // The titles centre on this panel's rows (its own, as last drawn: worldCentres): drawn again at once when they
    // moved (a page just opened), so the first frame is right too.
    float& centre = worldCentres[worldSlot(panel) - worldInstance];
    for (int pass = 0; pass < 2; pass++)
    {
        worldRows.count = 0;
        worldCentreX    = centre;
        drawnInstance   = worldSlot(panel);
        M_DrawPanel();
        drawnInstance = -1;
        // (The rows' middle, the title left out: centred on it, it would keep whatever middle it was drawn at first,
        // within the half unit, so a panel drawn again could be a unit wider or narrower: tutfix3's layout sweep.)
        float x0 = 0.f, x1 = 0.f;
        bool  any = false;
        for (int i = 0; i < worldRows.count; i++)
        {
            if (worldRows.centred[i])
            {
                continue;
            }
            x0  = any ? za::min(x0, worldRows.box[i][0]) : worldRows.box[i][0];
            x1  = any ? za::max(x1, worldRows.box[i][2]) : worldRows.box[i][2];
            any = true;
        }
        if (!any)
        {
            break;
        }
        const float now   = (x0 + x1) * 0.5f; // (the panel's view centres on its rows)
        const bool  moved = za::fabs(now - centre) > 0.5f;
        centre            = now;
        if (!moved)
        {
            break;
        }
    }
    drawtransform_t t{};
    Draw_GetCanvasTransform(CANVAS_MENU, &t); // (in the scope: the menu's layout, the VR style's in a headset)
    transform[0] = t.scale[0];
    transform[1] = t.scale[1];
    transform[2] = t.offset[0];
    transform[3] = t.offset[1];
}

void qvr::menu::worldMouse(int panel, int page, float x, float y, bool held)
{
    const WorldScope scope{worldSlot(panel), page, held};
    m_mousex = x;
    m_mousey = y;
    if (keyCapture.on() && keyCapture.world == worldSlot(panel))
    {
        return; // (tutbinds: its row waits for a key: the selection stays on it)
    }
    VR_Menu_Mousemove(x, y);
    ui().barsHovered = scrollbarsHovered();
}

int qvr::menu::worldCapture()
{
    return keyCapture.on() && keyCapture.world >= 0 ? keyCapture.world - worldInstance : -1;
}

void qvr::menu::worldCaptureCancel()
{
    if (keyCapture.on() && keyCapture.world >= 0)
    {
        keyCapture = KeyCapture{};
    }
}

void qvr::menu::worldCaptureKey(int key)
{
    if (!keyCapture.on() || keyCapture.world < 0 || key <= 0 || key >= MAX_KEYS)
    {
        return;
    }
    if (key == K_ESCAPE || Key_IsConsoleToggle(key))
    {
        keyCapture = KeyCapture{};
        menuui::uiSound(menuui::UiSound::Move);
        return;
    }
    if (!(Key_GetDeviceMaskForKeynum(key) & KDM_KEYBOARD_AND_MOUSE))
    {
        return; // (a gamepad's button: the keyboard's panel waits on)
    }
    const KeyCapture was = keyCapture;
    keyCapture           = KeyCapture{};
    bindKeyRow(was.cvar, was.command, key);
    menuui::uiSound(menuui::UiSound::Adjust);
    Con_DPrintf("worldui: key %s bound to %s\n", Key_KeynumToString(key), was.cvar ? was.cvar->name : was.command);
}

void qvr::menu::worldClick(int panel, int page, bool down)
{
    const WorldScope scope{worldSlot(panel), page, down};
    if (down)
    {
        VR_Menu_Key(K_MOUSE1, 0);
    }
    else
    {
        ui().sliderGrab = ui().scrollGrab = false;
    }
}

void qvr::menu::worldHeight(int panel, int menuPixels)
{
    worldHeights[worldSlot(panel) - worldInstance] = menuPixels;
}

bool qvr::menu::worldNameBox(int panel, float (&box)[4])
{
    const WorldName& n = worldNames[worldSlot(panel) - worldInstance];
    for (int i = 0; i < 4; i++)
    {
        box[i] = n.box[i];
    }
    return n.set;
}

void qvr::menu::worldView(int panel, const float (&box)[4])
{
    WorldView& v = worldViews[worldSlot(panel) - worldInstance];
    v.set        = true;
    for (int i = 0; i < 4; i++)
    {
        v.box[i] = box[i];
    }
}

bool qvr::menu::worldScroll(int panel, int page, int rows)
{
    const WorldScope scope{worldSlot(panel), page, false};
    return menu::scroll(rows);
}

int qvr::menu::worldSelection(int panel)
{
    const MenuInstance& w = menuInstances[worldSlot(panel)];
    if (!w.open || w.page < 0 || w.page >= pageCount)
    {
        return -1;
    }
    return w.dropDown.open && w.dropDown.page == w.page ? 1000 + w.dropDown.hover : w.cursors[w.page];
}

unsigned qvr::menu::worldLook(int panel)
{
    const MenuInstance& w = menuInstances[worldSlot(panel)];
    if (!w.open || w.page < 0 || w.page >= pageCount)
    {
        return 0u;
    }
    const int parts[] =
        {w.page,
         w.cursors[w.page],
         w.scrolls[w.page],
         static_cast<int>(w.scrollLag * 4.f),
         w.dropDown.open ? 1 : 0,
         w.colourPop.open ? 1 + w.colourPop.focus * 4 + (w.colourPop.grab + 1) * 64 : 0,
         w.dropDown.hover,
         w.dropDown.scroll,
         w.sliderGrab ? 1 : 0,
         w.scrollGrab ? 1 : 0,
         w.button,
         w.barsHovered,
         w.resetArmedPage,
         keyCapture.on() && keyCapture.world == worldSlot(panel) ? 1 : 0, // (tutbinds: "Press a key")
         static_cast<int>(key_bindgeneration)};                           // (a bind changed: its keys shown)
    unsigned h = 2166136261u;
    for (const int p : parts)
    {
        h = (h ^ static_cast<unsigned>(p)) * 16777619u;
    }
    return h;
}

int qvr::menu::pageByTitle(za::StringView title)
{
    for (int p = 0; p < pageCount; p++)
    {
        if (p == pageIndex(pageChanged) && title == "Changed Settings")
            return p;
        if (za::StringView{pages[p].title}.size() == title.size() &&
            !q_strncasecmp(pages[p].title, title.data(), static_cast<int>(title.size())))
        {
            return p;
        }
    }
    return -1;
}

int qvr::menu::footerRowsShown(int instance, int page)
{
    if (page < 0 || page >= pageCount)
    {
        return -1;
    }
    const int was = currentMenu;
    selectInstance(instance);
    int shown = 0;
    for (const Item& item : items(page)) // (marked for that instance: applyFilter)
    {
        const bool header = item.kind == Item::Header && item.look == Item::Minor && item.label &&
                            !ZA_STRCMP(item.label, "Advanced");
        shown += !item.hidden && (header || footerRow(item)) ? 1 : 0;
    }
    selectInstance(was);
    (void)items(page); // (marked again for the instance shown)
    return shown;
}

const char* qvr::menu::pageTitle(int page)
{
    return page >= 0 && page < pageCount ? pages[page].title : "";
}

const char* qvr::menu::worldRow(int panel, cvar_t*& setting)
{
    setting               = nullptr;
    const MenuInstance& w = menuInstances[worldSlot(panel)];
    if (!w.open || w.page < 0 || w.page >= pageCount)
    {
        return "";
    }
    const auto& list   = items(w.page);
    const int   cursor = w.cursors[w.page];
    if (cursor < 0 || cursor >= static_cast<int>(list.size()))
    {
        return "";
    }
    setting = list[cursor].cvar;
    return rowLabel(list[cursor]);
}

bool qvr::menu::worldRowSpan(int panel, int page, const char* label, float& y0, float& y1)
{
    const WorldScope scope{worldSlot(panel), page, false};
    const auto&      list  = items(ui().page);
    const int        first = ui().scrolls[ui().page];
    const int        last  = q_min(first + visibleRows(list), static_cast<int>(list.size()));
    for (int i = first; i < last; i++)
    {
        const char* name = rowLabel(list[i]);
        if (list[i].hidden || list[i].partOf != 0 || !name || q_strcasecmp(name, label) != 0)
        {
            continue;
        }
        y0 = static_cast<float>(layout().listTop + rowTopFrom(list, first, i));
        y1 = y0 + static_cast<float>(rowHeight(list, i));
        return true;
    }
    return false;
}

bool qvr::menu::worldContent(float top, float bottom, float (&box)[4])
{
    bool any = false;
    for (int i = 0; i < worldRows.count; i++)
    {
        const float* b = worldRows.box[i];
        if (top < bottom && (b[3] <= top || b[1] >= bottom))
        {
            continue; // (outside the rows asked about)
        }
        box[0] = any ? za::min(box[0], b[0]) : b[0];
        box[1] = any ? za::min(box[1], b[1]) : b[1];
        box[2] = any ? za::max(box[2], b[2]) : b[2];
        box[3] = any ? za::max(box[3], b[3]) : b[3];
        any    = true;
    }
    return any;
}

bool qvr::menu::worldPageShown(int page)
{
    if (page < 0 || page >= pageCount)
    {
        return false;
    }
    const auto& list = items(page);
    return za::anyOf(list.begin(), list.end(), [](const Item& item) {
        return item.kind != Item::Header && item.kind != Item::Info && !footerRow(item) && !otherModeItem(item);
    });
}

void qvr::menu::worldPageValues(int page, za::Vector<cvar_t*>& settings, za::Vector<za::String>& values)
{
    settings.clear();
    values.clear();
    if (page < 0 || page >= pageCount)
    {
        return;
    }
    const auto put = [&](cvar_t* c, za::String v)
    {
        settings.pushBack(c);
        values.pushBack(static_cast<za::String&&>(v));
    };
    for (const Item& item : items(page))
    {
        if (!item.cvar || item.hidden)
        {
            continue;
        }
        switch (item.kind)
        {
            case Item::Cycle:
                for (const Choice& c : item.choices)
                {
                    put(item.cvar, za::String{va("%g", c.value)});
                }
                break;
            case Item::Slider:
                put(item.cvar, za::String{va("%g", item.min)});
                put(item.cvar, za::String{va("%g", item.max)});
                put(item.cvar, za::String{va("%g", item.min + item.step)});
                if (item.negativeLabel)
                {
                    put(item.cvar, za::String{"-1"});
                }
                break;
            case Item::Classic:
            {
                // (Its choices are Ironwail's own: stepped through as its row steps them, then put back.)
                if (M_Options_Opens(item.arg))
                {
                    break;
                }
                const za::String was{item.cvar->string};
                constexpr int    mostSteps = 24;
                for (int s = 0; s < mostSteps; s++)
                {
                    M_Options_Adjust(item.arg, 1);
                    if (!ZA_STRCMP(item.cvar->string, was.cStr()))
                    {
                        break;
                    }
                    put(item.cvar, za::String{item.cvar->string});
                }
                Cvar_Set(item.cvar->name, was.cStr());
                break;
            }
            default:
                break;
        }
    }
}

bool qvr::menu::worldRowSlider(int panel)
{
    const MenuInstance& w = menuInstances[worldSlot(panel)];
    if (!w.open || w.page < 0 || w.page >= pageCount)
    {
        return false;
    }
    const auto& list   = items(w.page);
    const int   cursor = w.cursors[w.page];
    return cursor >= 0 && cursor < static_cast<int>(list.size()) && list[cursor].kind == Item::Slider && list[cursor].cvar;
}

void qvr::menu::panels_f()
{
    const char* arg = Cmd_Argc() > 1 ? Cmd_Argv(1) : "";
    const int   n   = Cmd_Argc() > 2 ? Q_atoi(Cmd_Argv(2)) - 1 : -1;
    if (!q_strcasecmp(arg, "open"))
    {
        openInstance();
        return;
    }
    if (!q_strcasecmp(arg, "close") && n >= 1 && n < instanceCount)
    {
        closeInstance(n);
        return;
    }
    if (!q_strcasecmp(arg, "focus") && n >= 0 && n < instanceCount && instanceOpen(n))
    {
        selectInstance(n);
        return;
    }
    if (arg[0])
    {
        Con_Printf(
            "vr_menu_panels [open | close <2..%d> | focus <1..%d>]: the menu panels open (MENUPANELS), or another opened, "
            "one closed or focused (the first closes with Back to game)\n",
            instanceCount,
            instanceCount);
        return;
    }
    Con_Printf("MENUPANELS open %d focused %d\n", openInstances(), currentMenu + 1);
    const int was = currentMenu;
    for (int i = 0; i < instanceCount; i++)
    {
        if (!instanceOpen(i))
        {
            continue;
        }
        selectInstance(i);
        const bool  vrPage = m_state == m_vr;
        const auto& list   = items(ui().page);
        const int   cursor = ui().cursors[ui().page];
        const char* row = vrPage && cursor >= 0 && cursor < static_cast<int>(list.size()) ? rowLabel(list[cursor]) : "";
        Con_Printf("MENUPANEL %d menu %d page %d \"%s\" row \"%s\" value %g drawn %d\n",
                   i + 1,
                   static_cast<int>(m_state),
                   vrPage ? ui().page : -1,
                   vrPage ? pages[ui().page].title : "",
                   row,
                   ui().drawnValue,
                   ui().drawnFrame >= 0 ? host_framecount - ui().drawnFrame : -1);
    }
    selectInstance(was);
}

extern "C" int VR_MenuDrawSelect()
{
    if (instanceDrawDepth++ > 0 || drawnInstance >= 0)
    {
        return -1;
    }
    menu::tidyInstances();
    if (currentMenu == 0 || !panel::menusInEyes())
    {
        return -1; // (on a flat screen, or the runtime's own panel: the focused panel's menu only)
    }
    const int was = currentMenu;
    menu::selectInstance(0);
    return was;
}

extern "C" int VR_MenuDrawRestore(int was)
{
    instanceDrawDepth--;
    if (was < 0)
    {
        return 0;
    }
    menu::selectInstance(was);
    return 1;
}

int qvr::menu::toolgunCheatCount()
{
    findToolgunCheats();
    return static_cast<int>(toolgunCheats.list.size());
}

const char* qvr::menu::toolgunCheatName(int i)
{
    return i >= 0 && i < toolgunCheatCount() ? toolgunCheats.list[i].name : "";
}

bool qvr::menu::toolgunCheatOn(int i)
{
    return i >= 0 && i < toolgunCheatCount() && toolgunCheatIsOn(toolgunCheats.list[i]);
}

void qvr::menu::toolgunCheatUse(int i)
{
    if (i < 0 || i >= toolgunCheatCount())
    {
        return;
    }
    const ToolgunCheat& c = toolgunCheats.list[i];
    if (c.cvar)
    {
        Cvar_SetValueQuick(c.cvar, c.cvar->value != 0.f ? 0.f : 1.f);
    }
    if (c.command)
    {
        runCommand(c.command);
    }
    if (c.action)
    {
        c.action();
    }
    Con_Printf("toolgun: %s\n", c.name);
}

const cvar_t* qvr::menu::selectedSetting()
{
    if (m_state != m_vr)
    {
        return nullptr;
    }
    const auto& list   = items(ui().page);
    const int   cursor = ui().cursors[ui().page];
    return cursor >= 0 && cursor < static_cast<int>(list.size()) ? list[cursor].cvar : nullptr;
}

void qvr::menu::jumpToAdvanced()
{
    if (menuLevel() < LevelAdvanced)
    {
        Cvar_SetValueQuick(&vr_menu_level,
                           static_cast<float>(LevelAdvanced)); // (the corner's Advanced Settings: the pages it lists)
    }
    if (m_state == m_vr && ui().page == PageAdvanced)
    {
        qvr::menuui::uiSound(qvr::menuui::UiSound::Move);
        return;
    }
    openFromAnywhere(PageAdvanced); // (Back: where it was pressed)
}

void qvr::menu::editedSetting(const char* name)
{
    menu_detail::rememberShortcut(menu_detail::menuPages.edits, name, 30);
}

void qvr::menu::openSearch()
{
    openSearchPage();
}

int qvr::menu::favoriteCount()
{
    loadShortcuts();
    if (menuPages.resolvedFavorites < 0)
    {
        // Resolve only the saved pages, once per profile or pin change.
        menuPages.resolvedFavorites = 0;
        (void)items(pageIndex(pageFavorites));
    }
    return menuPages.resolvedFavorites;
}

void qvr::menu::openFavorites()
{
    const int target = pageIndex(pageFavorites);
    if (m_state != m_vr || ui().page != target)
        openFromAnywhere(target);
}

void qvr::menu::openDeskAudio()
{
    const int target = pageIndex(pageVrsHudHapticsSound);
    openFromAnywhere(target);
    const auto& list = items(target);
    for (int j = 0; j < static_cast<int>(list.size()); ++j)
        if (list[j].cvar == &vr_menu_desk_audio)
        {
            if (list[j].folded)
                setFolded(target, rowSection(list, j), false);
            ui().cursors[target] = j;
            ui().scrolls[target] = q_max(0, j - 3);
            break;
        }
}

void qvr::menu::openConsole()
{
    openConsolePage();
}

// The Map Library, from the corner's Maps button or Single Player > Map Library.
void qvr::menu::openMaps()
{
    openMapsPage();
}

// The floating keyboard's text fields (vr_vkeyboard.cpp): the current VR page's, its text, set from the keyboard's
// history row.
qvr::menu::TextField qvr::menu::textField()
{
    if (m_state != m_vr)
    {
        // (a list menu's filter panel: Load Autosave's, Play Custom Map's; vr_menu_listfilter.inc)
        const int list = listFilterShownList();
        return list >= 0 && listFilterOn(listFilters[list]) ? TextField::Filter : TextField::None;
    }
    const int page = ui().page;
    if (filterActive())
    {
        return TextField::Filter; // (the filter panel's box, vr_menu_filter.inc)
    }
    return page == pageIndex(pageSearch)    ? TextField::Search
           : page == pageIndex(pageConsole) ? TextField::Console
           : page == pageIndex(pageMaps)    ? TextField::Maps
                                            : TextField::None;
}

bool qvr::menu::filterKeyboardWanted()
{
    return textField() == TextField::Filter && filterPanel.padKeyboard;
}

za::String qvr::menu::fieldText(TextField field)
{
    switch (field)
    {
        case TextField::Search:
            return search.query;
        case TextField::Maps:
            return mapPage.query;
        case TextField::Filter:
            if (const int list = listFilterShownList(); m_state != m_vr)
            {
                return list >= 0 ? listFilters[list].query : za::String{};
            }
            return filterPanel.query[ui().page];
        case TextField::Console:
            return za::String{key_lines[edit_line] + 1};
        default:
            return za::String{};
    }
}

void qvr::menu::setFieldText(TextField field, const char* text)
{
    switch (field)
    {
        case TextField::Search:
            search.query = za::String{text};
            search.edit  = textedit::StringField{}; // (the caret at the end)
            runSearch();
            break;
        case TextField::Maps:
            mapPage.query = za::String{text};
            mapPage.edit  = textedit::StringField{};
            mapsShown();
            break;
        case TextField::Filter:
            if (const int list = listFilterShownList(); m_state != m_vr && list >= 0)
            {
                za::String t{text};
                if (static_cast<int>(t.size()) > filterMaxQuery)
                {
                    t = za::String{za::StringView{t}.substrByPosLen(0, filterMaxQuery)};
                }
                listFilters[list].edit = textedit::StringField{};
                listFilterSet(listFilters[list], t);
            }
            else if (m_state == m_vr && filterPageKind(ui().page))
            {
                za::String t{text};
                if (static_cast<int>(t.size()) > filterMaxQuery)
                {
                    t = za::String{za::StringView{t}.substrByPosLen(0, filterMaxQuery)};
                }
                filterPanel.edit[ui().page] = textedit::StringField{};
                filterSetQuery(ui().page, t);
            }
            break;
        case TextField::Console:
            q_strlcpy(key_lines[edit_line] + 1, text, MAXCMDLINE - 1);
            key_linepos       = static_cast<int>(strlen(key_lines[edit_line]));
            key_lineanchor    = -1;
            key_tabpartial[0] = '\0';
            key_tabhint[0]    = '\0';
            break;
        default:
            break;
    }
}

void qvr::menu::fieldCaret(TextField field, int& caret, int& anchor)
{
    const za::String             text = fieldText(field);
    const int                    len  = static_cast<int>(text.size());
    const textedit::StringField* f    = field == TextField::Search ? &search.edit
                                        : field == TextField::Maps ? &mapPage.edit
                                        : field == TextField::Filter && ui().page >= 0 && ui().page < pageCount
                                            ? &filterPanel.edit[ui().page]
                                            : nullptr;
    if (field == TextField::Console)
    {
        caret  = CLAMP(0, key_linepos - 1, len);
        anchor = key_lineanchor >= 1 ? CLAMP(0, key_lineanchor - 1, len) : -1;
        return;
    }
    caret  = f && f->caret >= 0 ? CLAMP(0, f->caret, len) : len;
    anchor = f && f->anchor >= 0 ? CLAMP(0, f->anchor, len) : -1;
}

// A letter from the floating keyboard on a page without a text field: Search, the letter typed after what was there.
void qvr::menu::typeIntoSearch(char ch)
{
    openSearchPage();
    typeInSearch(ch);
}

// maps_page [text]: the Map Library page, with the text typed in (as vr_menu_search is for the Search page).
void qvr::menu::mapsPage_f()
{
    mapPage.query = Cmd_Argc() >= 2 ? za::String{Cmd_Args()} : za::String{};
    openMapsPage();
}

// maps_page_pick <row> [source]: that row of the list picked (its detail shown; a Slipseer map's page read), the
// Source filter set first when given (0 both, 1 Quaddicted, 2 Slipseer). A test aid (screenshots, the debug menu).
void qvr::menu::mapsPagePick_f()
{
    if (Cmd_Argc() >= 3)
    {
        mapPage.source = CLAMP(0, Q_atoi(Cmd_Argv(2)), mapsSourceCount - 1);
    }
    mapsShown();
    int r = Cmd_Argc() >= 2 ? Q_atoi(Cmd_Argv(1)) : 0;
    if (Cmd_Argc() >= 2 && !isdigit(static_cast<unsigned char>(Cmd_Argv(1)[0])))
    {
        // A title instead of a row: the first whose title holds it (any case).
        r = -1;
        for (int i = 0; i < static_cast<int>(mapPage.results.size()) && r < 0; i++)
        {
            if (q_strcasestr(mapindex::index().field(mapPage.results[i]->title), Cmd_Argv(1)))
            {
                r = i;
            }
        }
    }
    mapsPick(r);
    mapsScrollTo(r);
    Con_Printf("maps_page_pick: row %d of %d%s\n",
               r,
               static_cast<int>(mapPage.results.size()),
               mapPage.picked >= 0 ? "" : " (none: out of the list)");
}

bool qvr::menu::nextRunPanelShown()
{
    return worldui::showsPage(pageIndex(pageRunSetupHub));
}

// vr_runsetup [hub|newgame|arena]: the screen for that start (the hub's teleporter's; Arena Mode's past its notice;
// tests and screenshots).
void qvr::menu::runSetup_f()
{
    const char* what = Cmd_Argc() > 1 ? Cmd_Argv(1) : "";
    if (!q_strcasecmp(what, "hub"))
    {
        if (serverrules::remote()) // (typed by a guest: the teleporter's own comes to the host alone)
        {
            Con_Printf("Run Setup: the host chooses the run\n");
            return;
        }
        if (runSetupHubStart()) // (vrstart: its Next Run panel's choices, the run started at once)
        {
            return;
        }
        if (hubArena()) // (no panel, Arena Mode chosen: the arena's own screen)
        {
            openRunSetupArena();
        }
        else
        {
            openRunSetup(runsetup::Launch::Hub, za::String{}, nullptr, -1, true);
        }
    }
    else if (!q_strcasecmp(what, "arena"))
    {
        openRunSetupArena();
    }
    else if (!q_strcasecmp(what, "rows")) // (what vrstart's Next Run panel shows now: hub_mode_test.py)
    {
        za::String rows;
        for (const Item& item : items(pageByTitle("Next Run")))
        {
            if (rows.size())
            {
                rows += " | ";
            }
            rows += item.label;
            if (item.kind == Item::Cycle) // (each choice, for the tests: mp_guestpanels)
            {
                Con_Printf("Next Run row: %s = %s%s\n",
                           item.label,
                           item.choices[currentChoice(item)].label,
                           lockedItem(item) ? " (locked)" : "");
            }
            else if (item.kind == Item::Info && item.info)
            {
                Con_Printf("Next Run line: %s\n", item.info());
            }
        }
        Con_Printf("Next Run panel: %s\n", rows.cStr());
    }
    else if (!q_strcasecmp(what, "newgame"))
    {
        openRunSetup(runsetup::Launch::NewGame, za::String{}, nullptr, -1, true);
    }
    else
    {
        openRunSetup(runsetup::Launch::None, za::String{}, nullptr, -1, false);
    }
}

extern "C" void VR_RunSetupNewGame()
{
    openRunSetup(runsetup::Launch::NewGame, za::String{}, nullptr, -1, true);
}

extern "C" void VR_RunSetupLevel(const char* map)
{
    openRunSetup(runsetup::Launch::Level, za::String{}, map, -1, mapinstall::mapHasSkillSelect(map));
}

namespace
{

// The Run Setup page shown's row `label`, or -1.
[[nodiscard]] int runSetupRowIndex(const char* label)
{
    const za::Vector<Item>& list = items(pageIndex(pageRunSetup));
    for (int i = 0; i < static_cast<int>(list.size()); i++)
    {
        if (list[i].kind == Item::Cycle && list[i].label && !strcmp(list[i].label, label))
        {
            return i;
        }
    }
    return -1;
}

// Picture `c` of the shown page's row `label` clicked as the mouse (or the laser) would: the row scrolled to the top,
// the mouse moved onto the picture's middle (iconCentre), the button pressed. True when the mouse's hit test found that
// picture and the row's cvar is that choice's after the click.
[[nodiscard]] bool runSetupClickIcon(const char* label, int c)
{
    const int page = pageIndex(pageRunSetup);
    const int r    = runSetupRowIndex(label);
    float     x = 0.f, y = 0.f;
    if (r < 0)
    {
        return false;
    }
    ui().scrolls[page] = r;
    if (!iconCentre(items(page), r, c, x, y))
    {
        return false;
    }
    cvar_t* const var  = items(page)[r].cvar;
    const float   want = items(page)[r].choices[static_cast<za::SizeT>(c)].value;
    VR_Menu_Mousemove(x, y);
    const bool hit = iconHover.page == page && iconHover.row == r && iconHover.icon == c && ui().cursors[page] == r;
    m_mousex       = x;
    m_mousey       = y;
    VR_Menu_Key(K_MOUSE1, 0); // (the page may be built anew after this: `var` and `want` read before)
    return hit && var->value == want;
}

// vr_runsetup_screen_test's icon pickers (vr_menu_icons.inc): Difficulty, the Starting gun and melee weapon and Enemy
// Count are icon rows, each choice picked by a click on its picture (the mouse's hit test) and stepped through by the
// keys; a click on the label picks nothing; Difficulty's four cards spaced as the weapon pickers'; a start hall has no
// Difficulty. Every pick set back.
void runSetupIconTest(testkit::Tally& t)
{
    constexpr const char* name  = "runsetup_screen";
    auto                  check = [&](bool ok, const char* what) { t.check(ok, name, what); };
    const int             page  = pageIndex(pageRunSetup);
    cvar_t* const         kept[] =
        {&vr_maps_skill, &vr_runpick_startgun, &vr_runpick_startmelee, &vr_runpick_enemycount, &vr_runpick_meleeonly};
    float was[5];
    for (int k = 0; k < 5; k++)
    {
        was[k] = kept[k]->value;
    }
    const za::String folded{vr_menu_folded.string};
    Cvar_Set("vr_menu_folded", ""); // (every section open: a folded row has no picture to click)
    Cvar_Set("vr_runpick_meleeonly", "0");
    VR_RunSetupLevel("e1m1");
    const char* const rows[] = {"Difficulty", "Starting gun", "Starting melee weapon", "Enemy Count"};
    for (const char* label : rows)
    {
        const int  r      = runSetupRowIndex(label);
        const bool picker = r >= 0 && iconRowOn(items(page)[r]);
        check(picker && fullHeight(items(page)[r]) > 32,
              va("%s: an icon picker (%d high)", label, picker ? fullHeight(items(page)[r]) : 0));
        if (!picker)
        {
            continue;
        }
        const int     n       = static_cast<int>(items(page)[r].choices.size());
        cvar_t* const var     = items(page)[r].cvar;
        int           clicked = 0;
        for (int c = n - 1; c >= 0; c--) // (from the last: each click a change)
        {
            clicked += runSetupClickIcon(label, c) ? 1 : 0;
        }
        check(clicked == n, va("%s: each of its %d pictures picked by a click on it (%d)", label, n, clicked));
        // A click on its label (above the pictures): nothing picked.
        {
            const int rr       = runSetupRowIndex(label);
            ui().scrolls[page] = rr;
            const float before = var->value;
            m_mousex           = 160.f;
            m_mousey           = static_cast<float>(layout().listTop + rowTop(items(page), rr, rr)) + 2.f;
            VR_Menu_Mousemove(m_mousex, m_mousey);
            VR_Menu_Key(K_MOUSE1, 0);
            check(ui().cursors[page] == rr && var->value == before && iconHover.icon < 0,
                  va("%s: a click on its label selects the row, picks nothing", label));
        }
        // The keys: right steps through each choice from the first, at the last it wraps to the first; left back.
        int stepped = 0;
        Cvar_SetValueQuick(var, items(page)[runSetupRowIndex(label)].choices[0].value);
        for (int c = 1; c <= n; c++)
        {
            ui().cursors[page] = runSetupRowIndex(label);
            VR_Menu_Key(K_RIGHTARROW, 0);
            stepped += var->value == items(page)[runSetupRowIndex(label)].choices[static_cast<za::SizeT>(c % n)].value
                           ? 1
                           : 0;
        }
        ui().cursors[page] = runSetupRowIndex(label);
        VR_Menu_Key(K_LEFTARROW, 0);
        stepped += var->value == items(page)[runSetupRowIndex(label)].choices[static_cast<za::SizeT>(n - 1)].value ? 1 : 0;
        check(stepped == n + 1, va("%s: right and left step through its choices (%d of %d)", label, stepped, n + 1));
    }
    // Difficulty's four cards spaced as the weapon pickers' (runsetup3: the same card width and vr_menu_icon_gap), at
    // the default gap and at the knob's top.
    const float gapWas = vr_menu_icon_gap.value;
    for (const char* g : {"16", "24", "4"})
    {
        Cvar_Set("vr_menu_icon_gap", g);
        const int           d    = runSetupRowIndex("Difficulty");
        const int           sg   = runSetupRowIndex("Starting gun");
        const int           sm   = runSetupRowIndex("Starting melee weapon");
        const bool          rows = d >= 0 && sg >= 0 && sm >= 0;
        const IconRowLayout ld   = rows ? iconRowLayout(items(page)[d]) : IconRowLayout{};
        const IconRowLayout lg   = rows ? iconRowLayout(items(page)[sg]) : IconRowLayout{};
        const IconRowLayout lm   = rows ? iconRowLayout(items(page)[sm]) : IconRowLayout{};
        check(rows && ld.n == 4 && ld.cell == lg.cell && ld.cell == lm.cell && ld.gap == lg.gap && ld.gap == lm.gap,
              va("gap %s: Difficulty's 4 cards %.1f apart (gap %.1f), the guns' %.1f (%.1f), the melee's %.1f (%.1f)",
                 g,
                 ld.cell,
                 ld.gap,
                 lg.cell,
                 lg.gap,
                 lm.cell,
                 lm.gap));
    }
    Cvar_SetValueQuick(&vr_menu_icon_gap, gapWas);
    goBack();
    // A start hall: no Difficulty at all.
    VR_RunSetupLevel("start");
    check(runSetupRowIndex("Difficulty") < 0 && runSetupRowIndex("Starting gun") >= 0,
          "a start hall: no Difficulty row, the mutators' pickers there");
    goBack();
    for (int k = 0; k < 5; k++)
    {
        Cvar_SetValueQuick(kept[k], was[k]);
    }
    Cvar_Set("vr_menu_folded", folded.cStr());
}

} // namespace

// vr_runsetup_screen_test: each way in opens the screen for its start (a start hall
// with skill selection: no Difficulty row), its rows the registry's, a held row shown as a line, Back cancels (nothing
// started, the picks kept), Start with nothing to start makes the picks the run's.
void qvr::menu::runSetupScreenTest_f()
{
    testkit::Tally        t;
    constexpr const char* name     = "runsetup_screen";
    auto                  check    = [&](bool ok, const char* what) { t.check(ok, name, what); };
    const int             page     = pageIndex(pageRunSetup);
    auto                  hasLabel = [](const za::Vector<Item>& items, const char* label)
    {
        for (const Item& it : items)
        {
            if (it.kind != Item::Header && it.label && !strcmp(it.label, label)) // (a row, not a section's header)
            {
                return true;
            }
        }
        return false;
    };
    auto shownFor = [&](runsetup::Launch launch) { return ui().page == page && runSetup.launch == launch; };
    // The label of the page's `nth` selectable row (0 the first), or "".
    auto nthSelectable = [](const za::Vector<Item>& list, int nth) -> const char*
    {
        for (const Item& it : list)
        {
            if (selectable(it) && nth-- == 0)
            {
                return it.label ? it.label : "";
            }
        }
        return "";
    };
    // Start first on every way in (runsetup3: his call 2026-11-15), the cursor on it; with skill halls no Difficulty,
    // without them Difficulty second.
    auto startFirst = [&](const za::Vector<Item>& list, bool halls, const char* way)
    {
        const bool first = !strcmp(nthSelectable(list, 0), "Start") && ui().cursors[page] == 0 && ui().scrolls[page] == 0;
        bool difficulty = false;
        for (const Item& it : list)
        {
            difficulty = difficulty || (it.kind == Item::Cycle && it.label && !strcmp(it.label, "Difficulty"));
        }
        const bool second = halls ? !difficulty : !strcmp(nthSelectable(list, 1), "Difficulty");
        check(first && second,
              va("%s: Start the first row, the cursor on it; %s (second: \"%s\")",
                 way,
                 halls ? "no Difficulty (skill halls)" : "Difficulty second",
                 nthSelectable(list, 1)));
    };
    check(mapinstall::mapHasSkillSelect("start"), "start.bsp has skill halls");
    check(!mapinstall::mapHasSkillSelect("e1m1"), "e1m1 has none");
    const float ask       = vr_runsetup_ask.value;
    const float meleeOnly = vr_runpick_meleeonly.value;
    Cvar_Set("vr_runsetup_ask", "1");

    // The Map Library's Play: a map without skill halls asks the difficulty.
    openRunSetup(runsetup::Launch::Library, za::String{"0000"}, "e1m1", -1, mapinstall::mapHasSkillSelect("e1m1"));
    za::Vector<Item> items = pageRunSetup();
    check(shownFor(runsetup::Launch::Library), "Map Library's Play opens it");
    const char* const rows[] =
        {"Difficulty",
         "Style",
         "Gore",
         "Armed Humanoids",
         "Smarter AI",
         "Starting gun",
         "Starting melee weapon",
         "Melee Only (no guns)",
         "Glass Cannon (2x DMG)",
         "Start"};
    bool allRows = true;
    for (const char* r : rows)
    {
        if (!hasLabel(items, r))
        {
            Con_Printf("runsetup_screen: no \"%s\" row\n", r);
            allRows = false;
        }
    }
    check(items.size() > 0 && items[0].kind != Item::Header && !hasLabel(items, "Run Setup"),
          "no title, no recap: the page starts with its first row");
    check(allRows, "its rows: Start, Difficulty, the presets, the mutators");
    startFirst(items, false, "the Map Library's Play (e1m1)");
    {
        // Then the presets: Style and Gore the next choices after Difficulty.
        check(!strcmp(nthSelectable(items, 2), "Style") && !strcmp(nthSelectable(items, 3), "Gore"),
              va("then the presets (\"%s\", \"%s\")", nthSelectable(items, 2), nthSelectable(items, 3)));
    }
    goBack();
    check(ui().page != page && runSetup.launch == runsetup::Launch::Library, "Back leaves it, nothing started");

    // A start map with skill halls: no Difficulty, the presets and mutators still asked.
    // (difficulty: the Difficulty row's choices, 0 none.)
    auto difficulty = [](const za::Vector<Item>& list)
    {
        for (const Item& it : list)
        {
            if (it.kind == Item::Cycle && it.label && !strcmp(it.label, "Difficulty"))
            {
                return static_cast<int>(it.choices.size());
            }
        }
        return 0;
    };
    openRunSetup(runsetup::Launch::Library, za::String{"0000"}, "start", -1, mapinstall::mapHasSkillSelect("start"));
    items = pageRunSetup();
    check(difficulty(items) == 0 && hasLabel(items, "Starting gun") && hasLabel(items, "Style"),
          "skill halls: no Difficulty, the presets and mutators asked");
    startFirst(items, true, "the Map Library's Play (start)");
    goBack();

    // New Game (menu.c's), Official Campaigns' row, the hub's teleporter.
    auto shown = [&]() -> const za::Vector<Item>& { return menu_detail::items(page); };
    VR_RunSetupNewGame();
    check(shownFor(runsetup::Launch::NewGame) && runSetup.skillHalls, "New Game opens it (start's halls)");
    startFirst(shown(), true, "New Game");
    goBack();
    if (VR_CampaignUnavailable(0) == 0)
    {
        openRunSetupCampaign(0);
        check(shownFor(runsetup::Launch::Campaign) && runSetup.campaign == 0, "Official Campaigns' row opens it");
        startFirst(shown(), true, "Official Campaigns' row");
        goBack();
    }
    // Arcane Dimensions: its experimental notice's Continue opens the screen too (his flat notes 2026-11-15: it started
    // at once), its Start the developer launch (runSetupStart). Not installed: nothing opened.
    {
        const int ad = qvr::ad::campaignIndex;
        openRunSetupExperimental(ad);
        check(VR_CampaignInstalled(ad) ? shownFor(runsetup::Launch::Campaign) && runSetup.campaign == ad
                                       : runSetup.campaign != ad || ui().page != page,
              "Arcane Dimensions' Continue opens it (installed) or nothing (not)");
        if (ui().page == page)
        {
            startFirst(shown(), true, "Arcane Dimensions' Continue");
            goBack();
        }
    }
    // Arena Mode (arenacamp): its notice's Continue opens its own screen: exactly Start, Difficulty, Gore,
    // Glass Cannon, Melee Only (no other row: the arena's balance), Start first; Back leaves it; the next way in has
    // the whole page again.
    if (VR_CampaignUnavailable(0) == 0)
    {
        openRunSetupArena();
        check(shownFor(runsetup::Launch::Arena) && runSetup.arena, "Arena Mode's Continue opens its screen");
        const char* const want[] =
            {"Start", "Difficulty", "Gore", "Glass Cannon (2x DMG)", "Melee Only (no guns)", "Every Foe an Elite"};
        int  n    = 0;
        bool same = true;
        for (const Item& it : pageRunSetup()) // (the page's own rows: not the menu's Reset This Page under them)
        {
            if (selectable(it))
            {
                same = same && n < 6 && it.label && !strcmp(it.label, want[n]);
                if (!same && n < 7)
                {
                    Con_Printf("runsetup_screen: Arena Mode's row %d: \"%s\"\n", n, it.label ? it.label : "");
                }
                n++;
            }
        }
        check(same && n == 6,
              va("Arena Mode: exactly Start, Difficulty, Gore, Glass Cannon, Melee Only, All Elites (%d rows)", n));
        startFirst(shown(), false, "Arena Mode");
        goBack();
        check(ui().page != page && runSetup.launch == runsetup::Launch::Arena,
              "Arena Mode: Back leaves it, nothing started");
        VR_RunSetupLevel("e1m1");
        check(!runSetup.arena && hasLabel(shown(), "Style") && hasLabel(shown(), "Armed Humanoids"),
              "the next way in (the Levels list): the whole page again");
        goBack();
    }
    // The Levels list after a start hall's launch (New Game's, the campaign's): the page as shown (the menu's built
    // rows, not a fresh build) has its Difficulty row at once (his flat report 2026-11-13: only after a fold).
    VR_RunSetupLevel("e1m1"); // (the flat Levels list's Enter: not the old difficulty menu)
    check(shownFor(runsetup::Launch::Level) && !runSetup.skillHalls && !strcmp(runSetup.map.cStr(), "e1m1") &&
              m_state != m_skill,
          "the Levels list opens it for that map (Difficulty asked)");
    check(difficulty(shown()) == 4, "after a start hall's launch: the shown page has Difficulty's four choices");
    check(!hasLabel(shown(), "Bloody Nightmare"), "no Bloody Nightmare anywhere on the page");
    startFirst(shown(), false, "the Levels list (e1m1)");
    Con_Printf("runsetup_screen: %d rows, %d in view from the top\n", static_cast<int>(shown().size()), rowsFrom(shown(), 0));
    goBack();
    VR_RunSetupLevel("start");
    check(shownFor(runsetup::Launch::Level) && runSetup.skillHalls, "the Levels list's start hall: its halls choose");
    check(difficulty(shown()) == 0, "... and the shown page has no Difficulty");
    startFirst(shown(), true, "the Levels list (start)");
    goBack();
    VR_RunSetupLevel("e1m1");
    check(difficulty(shown()) == 4, "a map after the start hall: the shown page has the four again");
    goBack();
    runSetupIconTest(t);
    Cbuf_InsertText("vr_runsetup hub\n");
    Cbuf_Execute();
    check(shownFor(runsetup::Launch::Hub), "the hub's teleporter (vr_runsetup hub) opens it");
    startFirst(shown(), true, "the hub's teleporter");

    // A held row: Melee Only holds the Starting gun (a line, the page rebuilt); the melee weapon stays a row.
    Cvar_Set("vr_runpick_meleeonly", "1");
    check(runSetupStale(), "Melee Only: the page is rebuilt");
    items = pageRunSetup();
    check(!hasLabel(items, "Starting gun") && hasLabel(items, "Starting melee weapon") && !runSetupStale(),
          "Starting gun held: shown as a line, the melee weapon a row");
    Cvar_SetValueQuick(&vr_runpick_meleeonly, meleeOnly);
    goBack();

    // Start with nothing to start: the picks are the run's (the presets as My Settings, kept in the test files: the
    // settings are not changed).
    gameplaypresets::kind().useTestFile(true);
    gorepresets::kind().useTestFile(true);
    gameplaypresets::kind().keepMine();
    gorepresets::kind().keepMine();
    const char* const presetPicks[] = {"vr_runpick_style", "vr_runpick_gore", "vr_runpick_armed", "vr_runpick_smartai"};
    float             presetValues[4];
    for (int i = 0; i < 4; i++)
    {
        presetValues[i] = Cvar_VariableValue(presetPicks[i]);
        Cvar_Set(presetPicks[i], "0");
    }
    runSetup.launch = runsetup::Launch::None;
    runSetupStart();
    bool same = true;
    for (int i = 0; i < runsetup::count(); i++)
    {
        same = same && runsetup::activeValue(i) == runsetup::pickValue(i);
    }
    check(same && key_dest == key_game, "Start: the picks made the run's, the menu closed");
    for (int i = 0; i < 4; i++)
    {
        Cvar_SetValue(presetPicks[i], presetValues[i]);
    }
    gameplaypresets::kind().useTestFile(false);
    gorepresets::kind().useTestFile(false);
    Cvar_SetValueQuick(&vr_runsetup_ask, ask);
    t.verdict(name);
}

// vr_runlaunch_test: every way a run starts (the Levels list, the Map Library's Play, New Game, Official Campaigns, the
// hub's teleporter), each with other choices than the run before it, the screen's Start pressed: the map spawns with
// the new run's choices (never the last run's: his flat report 2026-11-13) and plays as they say (QC
// VR_Run_LaunchCheck: the loadout, Glass Cannon's blows on a monster and the training dummy by a gun's path and a
// hand's, Melee Only on the map's own guns and ammunition, the enemies' copies and swaps and the pickups' swaps on
// e1m1); a saved run loaded brings its choices, and the next start the screen's again. Driven a frame at a time
// (runLaunchTestFrame: each step waits for its map's player and the monsters' start thinks). Verdict "runlaunch: N
// passed, M failed". The presets as My Settings (test files) and every pick set back.
struct RunLaunchPicks
{
    int gun, melee, meleeOnly, glass, count, random, pickups;
};
// A: Melee Only (the gun held at Nothing), a dagger, 3x enemies. B: the revolver, Glass Cannon, 1x, Anything Goes
// enemies and pickups. G: Melee Only and Glass Cannon (the firing range's dummy).
// S: the spear start (shotgun, spear, 1x, no mutators).
constexpr RunLaunchPicks runLaunchPicks[] =
    {{0, 1, 1, 0, 2, 0, 0}, {2, 0, 0, 1, 0, 2, 2}, {0, 0, 1, 1, 0, 0, 0}, {0, 3, 0, 0, 0, 0, 0}};

enum class RunLaunchWay
{
    Level,
    Library,
    NewGame,
    Campaign,
    Map, // (a map by the console: the hub's, before its teleporter)
    Hub,
    Load,
    FiringRange, // the VR menu's Firing Range button (no Run Setup screen: the screen's mutators all the same)
    ConsoleRun,  // `vr_run glasscannon 0` then `map`: a run's choice set by hand is kept
    Arena,       // Select Campaign's Arena Mode (its own screen's Start): the arena's fixed choices, no autosave
    Scene,       // a checklist test scene (runLaunchScene, its map `map`): its settings set, waited for until it runs
};

struct RunLaunchStep
{
    RunLaunchWay way;
    const char*  map;     // the map it starts
    int          picks;   // runLaunchPicks' row, -1: none (a load: the saved run's)
    bool         check;   // checked (not the hub's own map)
    bool         loadout; // a new game: the run's starting weapons
    bool         save;    // saved after its check (the run the Load step brings back)
    const char*  what;
    // The presets picked before its Start (-1: the pick left as it is): Style (1 Classic, 2 Light, 3 Unleashed), Gore
    // (1 Full, 2 Minimal, 3 Off), Armed Humanoids (0 As Style, 1 Off, 2 On). Each other than the run before it: the
    // map spawns with them on its first start (presetlate: his flat report 2026-11-15, the second start only).
    int style;
    int gore;
    int armed;
};
constexpr RunLaunchStep runLaunchSteps[] = {
    // (Classic with picks row 0 on e1m1 is left out: Classic's full-size hulls leave two of 3x Enemy Count's copies in
    // solid there, VR_Run_LaunchCheck's miss; archive/ROUND25.md, "presetlate".)
    {RunLaunchWay::Level, "e1m1", 0, true, true, false, "the Levels list", 2, 2, 0},
    {RunLaunchWay::Level, "e1m1", 1, true, true, true, "the Levels list again, other choices", 1, 1, 0},
    {RunLaunchWay::Library, "e1m1", 0, true, true, false, "the Map Library's Play", 3, 3, 0},
    {RunLaunchWay::NewGame, "start", 1, true, true, false, "New Game", 1, 2, 0},
    {RunLaunchWay::Campaign, "start", 0, true, true, false, "Official Campaigns' row", 3, 1, 0},
    {RunLaunchWay::Map, "vrstart", -1, false, false, false, "the hub", -1, -1, -1},
    {RunLaunchWay::Hub, "start", 1, true, false, false, "the hub's teleporter", 2, 3, 2},
    {RunLaunchWay::Level, "vrfiringrange", 2, true, false, false, "the Levels list: the firing range", 3, 3, 0},
    {RunLaunchWay::Load, "e1m1", -1, true, false, false, "the saved run loaded", -1, -1, -1},
    {RunLaunchWay::Level, "e1m1", 0, true, true, false, "the Levels list after a load", 3, 2, 0},
    {RunLaunchWay::FiringRange, "vrfiringrange", 2, true, false, false, "the Firing Range button (no screen)", -1, -1, -1},
    {RunLaunchWay::ConsoleRun, "vrfiringrange", -1, true, false, false, "`vr_run glasscannon 0` then `map`", -1, -1, -1},
    // Arena Mode (arenacamp): picks row 1 (Glass Cannon on, random enemies and pickups the arena turns off), then the
    // Levels list: the player's own picks the run's again (Classic after the arena's Unleashed).
    {RunLaunchWay::Arena, "vrarena", 1, true, false, false, "Arena Mode", 1, 2, 0},
    {RunLaunchWay::Level, "e1m1", 1, true, true, false, "the Levels list after Arena Mode", 1, 3, 0},
    // His log (2026-11-14): a test scene running (classic_drops: Classic's armed humanoids and bursts off, kept to put
    // back), then the Levels list with Unleashed: the scene's settings put back before the run's are set, never over
    // them at the map's spawn (the first run Unleashed; nothing for beforeMapLoad to set back).
    {RunLaunchWay::Scene, "e1m1", -1, false, false, false, "the classic_drops test scene", -1, -1, -1},
    {RunLaunchWay::Level, "e1m1", 0, true, true, false, "the Levels list during a test scene", 3, 1, 0},
    {RunLaunchWay::Level, "e1m1", 3, true, true, false, "the Levels list: the spear start", 2, 2, 0},
};
constexpr const char* runLaunchScene     = "classic_drops";
constexpr int         runLaunchStepCount = static_cast<int>(sizeof(runLaunchSteps) / sizeof(runLaunchSteps[0]));
// The step whose Start is followed, before its `map`, by commands changing two of the Style's settings (the armed
// humanoids, the guns' reloading: as whatever set the last run's back in his game would): its map spawns with the
// Start's all the same, those two set back (runsetup::spawnPresetSets). Every other step: none to set back.
constexpr int         runLaunchDriftStep = 9;
constexpr const char* runLaunchDrift     = "vr_agrunt_repl 0\nvr_reload_mode 0\n";
constexpr int         runLaunchGiveUp    = 72 * 60; // frames a step may wait for its map (60 s of game time)
constexpr int         runLaunchSettle    = 48; // frames after the player is in: the monsters' start thinks (0.1-0.6 s)
// Arena Mode's step: past the level-start autosave's moment (2.5 s) and into a wave (vr_arena_goto 2 at runLaunchSettle).
constexpr int         runLaunchArenaSettle = 72 * 5;
constexpr const char* runLaunchArenaSave   = "autosave/vrarena"; // (the name an autosave of it would have)
constexpr const char* runLaunchPresets[] = {"vr_runpick_style", "vr_runpick_gore", "vr_runpick_armed", "vr_runpick_smartai"};

struct RunLaunchTest
{
    int            step{-1}; // -1: not running
    bool           launched{false};
    int            spawns{0};        // runsetup::session().report->spawns at the launch
    int            frames{0};        // waited for the map
    int            settled{0};       // frames since its player came in
    int            savedRun[64]{};   // the run saved (the Load step's)
    int            expect[64]{};     // the run set by hand (the ConsoleRun step's)
    float          picks[64]{};      // every pick as before the test
    float          arenaPicks[64]{}; // every pick before Arena Mode's Start (unchanged by it)
    float          autosave[2]{};    // sv_autosave, vr_autosave_level_start before Arena Mode's step (on during it)
    bool           arenaSaveBefore{false}; // an autosave/vrarena.sav there before it (not this test's to remove)
    float          ask{1.f};
    testkit::Tally tally;
};
RunLaunchTest runLaunch;

void runLaunchSetPicks(const RunLaunchPicks& p)
{
    Cvar_SetValueQuick(&vr_runpick_startgun, static_cast<float>(p.gun));
    Cvar_SetValueQuick(&vr_runpick_startmelee, static_cast<float>(p.melee));
    Cvar_SetValueQuick(&vr_runpick_meleeonly, static_cast<float>(p.meleeOnly));
    Cvar_SetValueQuick(&vr_runpick_glasscannon, static_cast<float>(p.glass));
    Cvar_SetValueQuick(&vr_runpick_enemycount, static_cast<float>(p.count));
    Cvar_SetValueQuick(&vr_runpick_enemyrandom, static_cast<float>(p.random));
    Cvar_SetValueQuick(&vr_runpick_pickups, static_cast<float>(p.pickups));
}

void runLaunchEnd()
{
    RunLaunchTest& t = runLaunch;
    for (int i = 0; i < runsetup::count() && i < 64; i++)
    {
        Cvar_SetValueQuick(runsetup::at(i).pick, t.picks[i]);
    }
    gameplaypresets::kind().useTestFile(false);
    gorepresets::kind().useTestFile(false);
    Cvar_SetValueQuick(&vr_runsetup_ask, t.ask);
    t.step = -1;
    t.tally.verdict("runlaunch");
}

// The step's way in, as a press of its Start (the screen opened, then its Start).
void runLaunchGo(const RunLaunchStep& s)
{
    if (s.picks >= 0)
    {
        runLaunchSetPicks(runLaunchPicks[s.picks]);
    }
    const int presets[] = {s.style, s.gore, s.armed};
    for (int p = 0; p < 3; p++)
    {
        if (presets[p] >= 0)
        {
            Cvar_SetValue(runLaunchPresets[p], static_cast<float>(presets[p])); // (as the screen's row sets it)
        }
    }
    switch (s.way)
    {
        case RunLaunchWay::Level:
            VR_RunSetupLevel(s.map);
            break;
        case RunLaunchWay::Library:
            openRunSetup(runsetup::Launch::Library, za::String{"0000"}, s.map, -1, mapinstall::mapHasSkillSelect(s.map));
            break;
        case RunLaunchWay::NewGame:
            VR_RunSetupNewGame();
            break;
        case RunLaunchWay::Campaign:
            openRunSetupCampaign(0);
            break;
        case RunLaunchWay::Arena:
            Cvar_Set("vr_runpick_ironman", "1"); // (his pick: left alone by the arena's Start, which forces Ironman off)
            for (int i = 0; i < runsetup::count() && i < 64; i++)
            {
                runLaunch.arenaPicks[i] = runsetup::at(i).pick->value;
            }
            runLaunch.autosave[0] = Cvar_VariableValue("sv_autosave");
            runLaunch.autosave[1] = vr_autosave_level_start.value;
            Cvar_Set("sv_autosave", "1"); // (on: none made all the same)
            Cvar_SetValueQuick(&vr_autosave_level_start, 1.f);
            runLaunch.arenaSaveBefore = qvr::files::exists(va("%s/%s.sav", com_gamedir, runLaunchArenaSave));
            openRunSetupArena();
            break;
        case RunLaunchWay::Hub:
            openRunSetup(runsetup::Launch::Hub, za::String{}, nullptr, -1, true);
            break;
        case RunLaunchWay::Map:
            Cbuf_AddText(va("map %s\n", s.map));
            return;
        case RunLaunchWay::Load:
            Cbuf_AddText("load rf_launch_b\n");
            return;
        case RunLaunchWay::Scene:
            Cbuf_AddText(va("vr_scenario %s\n", runLaunchScene));
            return;
        case RunLaunchWay::FiringRange:
            playFiringRange();
            return;
        case RunLaunchWay::ConsoleRun:
            Cmd_ExecuteString("vr_run glasscannon 0", src_command);
            for (int i = 0; i < runsetup::count() && i < 64; i++)
            {
                runLaunch.expect[i] = runsetup::activeValue(i); // (the run as set by hand, the picks not)
            }
            Cbuf_AddText(va("map %s\n", s.map));
            return;
    }
    runSetupStart();
    if (&s == &runLaunchSteps[runLaunchDriftStep])
    {
        Cbuf_InsertText(runLaunchDrift); // (ahead of the Start's `map`)
    }
    if (s.way == RunLaunchWay::Hub)
    {
        Cbuf_AddText("changelevel start\n"); // (the teleporter, vr_run_hubgo set: it lets him through)
    }
}

// Arena Mode's step, past its level start and into a wave (arenacamp): the player's picks unchanged by its Start, its
// fixed choices the run's, no autosave made (the level start's, a quiet moment's, vr_autosave_now refused); an "old"
// autosave of the arena (the test's own save under that name) offered nowhere: no Continue under Arena Mode, not
// Quake's Continue either. That save removed again (unless one was there before).
void runLaunchArenaCheck()
{
    RunLaunchTest&        t    = runLaunch;
    constexpr const char* name = "runlaunch";
    bool                  kept = true;
    for (int i = 0; i < runsetup::count() && i < 64; i++)
    {
        if (runsetup::at(i).pick->value != t.arenaPicks[i])
        {
            Con_Printf("runlaunch: Arena Mode: %s's pick %g, %g before\n",
                       runsetup::at(i).id,
                       runsetup::at(i).pick->value,
                       t.arenaPicks[i]);
            kept = false;
        }
    }
    t.tally.check(kept, name, "Arena Mode: the player's Run Setup picks unchanged by its Start");
    auto active = [](const char* id) { return runsetup::activeValue(runsetup::find(id)); };
    t.tally.check(active("style") == 3 && active("armed") == 2 && active("smartai") == 2 &&
                      active("rangedknights") == 0 && active("pickups") == 0 && active("enemyrandom") == 0 &&
                      active("glasscannon") == 1 && active("ironman") == 0 && vr_run_ironman.value == 0.f,
                  name,
                  va("Arena Mode: Ironman forced off (his pick on, unchanged), Unleashed, armed humanoids and smarter AI on, ranged knights left to the arena, the rest off; "
                     "Glass Cannon as picked (%s)",
                     runsetup::summary(false)));
    t.tally.check(vr_agrunt_repl.value != 0.f && vr_ai_enhanced.value != 0.f,
                  name,
                  "Arena Mode: the armed humanoids' and smarter AI's settings on");
    char path[MAX_OSPATH];
    q_snprintf(path, sizeof(path), "%s/%s.sav", com_gamedir, runLaunchArenaSave);
    t.tally.check(!VR_AutosaveAllowed(qvr::svstatus::local().mapName) && (t.arenaSaveBefore || !qvr::files::exists(path)),
                  name,
                  "Arena Mode: no autosave made (level start, 5 s in, a wave)");
    Cmd_ExecuteString("vr_autosave_now", src_command); // (refused, with its line)
    Cvar_SetValueQuick(&vr_arena_goto, 0.f);
    Cvar_SetValue("sv_autosave", t.autosave[0]);
    Cvar_SetValueQuick(&vr_autosave_level_start, t.autosave[1]);
    // No saving of any kind in the arena: save and quicksave write nothing (the line said), the Save menu refused.
    const char* nosaveProbe = "an_arena_nosave";
    char        probePath[MAX_OSPATH];
    q_snprintf(probePath, sizeof(probePath), "%s/%s.sav", com_gamedir, nosaveProbe);
    Cmd_ExecuteString(va("save %s", nosaveProbe), src_command);
    Cmd_ExecuteString("save quick", src_command);
    Host_WaitForSaveThread();
    Con_Printf("runlaunch: nosave: arena %d, probe %d, quick %d\n",
               VR_ArenaNoSave(),
               qvr::files::exists(probePath) ? 1 : 0,
               qvr::files::exists(va("%s/quick.sav", com_gamedir)) ? 1 : 0);
    t.tally.check(VR_ArenaNoSave() && !qvr::files::exists(probePath),
                  name,
                  "Arena Mode: save and quicksave refused (\"No saving in Arena Mode\"), no file written");
    // An old autosave of the arena (made some other way: never a Continue).
    (void)qvr::files::writeText(probePath, "5\nold arena autosave\n// qvr_package\n// qvr_package_title\n");
    (void)VR_LaunchContinueTestFixture(nosaveProbe, runLaunchArenaSave, "");
    (void)qvr::files::remove(probePath);
    VR_LaunchContinueRefresh();
    const za::Vector<Item> camps = pageCampaigns();
    const Item*            arena = nullptr;
    for (const Item& it : camps)
    {
        arena = !arena && it.infoArg == arenaModeTitle ? &it : arena;
    }
    // (Under the last campaign's row, pageCampaigns: Dwell and Quoth came after Arcane Dimensions, the last until then.)
    const bool  underLast  = arena && arena != camps.data() && (arena - 1)->infoArg == VR_CampaignTitle &&
                             (arena - 1)->arg == VR_CampaignCount() - 1;
    const bool  noContinue = arena && (arena + 1 == camps.data() + camps.size() || (arena + 1)->look != Item::Sub);
    const char* quakeSave  = VR_LaunchContinueSave(0, "");
    Con_Printf("runlaunch: arena's save there %d, Arena Mode's row %d, no Continue %d, Quake's Continue %s\n",
               qvr::files::exists(path) ? 1 : 0,
               arena ? 1 : 0,
               noContinue ? 1 : 0,
               quakeSave ? quakeSave : "none");
    t.tally.check(qvr::files::exists(path) && arena && noContinue && (!quakeSave || strcmp(quakeSave, runLaunchArenaSave)),
                  name,
                  "an autosave of the arena there: no Continue under Arena Mode, nor Quake's");
    t.tally.check(underLast && arena->look == Item::Lead && arena->tagArg &&
                      !strcmp(arena->tagArg(arena->arg), "experimental"),
                  name,
                  "Select Campaign: Arena Mode right under the last campaign, its look, \"experimental\" at its right");
    if (!t.arenaSaveBefore)
    {
        (void)VR_LaunchContinueTestFixture(nullptr, runLaunchArenaSave, "");
    }
}

// The run's presets in effect in the map it spawned, on its first start (presetlate): the settings Style, Gore and
// Armed Humanoids set (the Gameplay preset's level unless a row is set over it, the Gore preset's choice, the armed
// humanoids' and reloading's cvars), and the map as they say (QC VR_Run_PresetLaunchCheck: its grunts armed or not,
// the guns' reloading modes).
void runLaunchPresetCheck(const char* what)
{
    RunLaunchTest& t       = runLaunch;
    const int      style   = runsetup::activeValue(runsetup::find("style"));
    const int      gore    = runsetup::activeValue(runsetup::find("gore"));
    const int      armed   = runsetup::activeValue(runsetup::find("armed"));
    const int      smartai = runsetup::activeValue(runsetup::find("smartai"));
    if (style <= 0)
    {
        return; // (My Settings: the test's own; nothing to expect)
    }
    const bool armedOn = armed == 2 || (armed == 0 && style == 3);
    const bool level   = armed != 0 || smartai != 0 || gameplaypresets::kind().matchingLevel() == style - 1;
    const bool cvars   = (vr_agrunt_repl.value != 0.f) == armedOn && (vr_reload_mode.value == 0.f) == (style == 1);
    const bool goreOk  = gore <= 0 || gorepresets::matching() == gore;
    if (!level || !cvars || !goreOk)
    {
        Con_Printf(
            "runlaunch: %s: Style %d (preset level %d), Gore %d (preset %d), Armed %d: vr_agrunt_repl %g, "
            "vr_reload_mode %g\n",
            what,
            style,
            gameplaypresets::kind().matchingLevel(),
            gore,
            gorepresets::matching(),
            armed,
            vr_agrunt_repl.value,
            vr_reload_mode.value);
    }
    t.tally.check(level && cvars && goreOk,
                  "runlaunch",
                  va("%s: the presets' settings as the run's Style, Gore and Armed Humanoids", what));
    const bool grunts = !strcmp(qvr::svstatus::local().mapName, "e1m1") &&
                        runsetup::activeValue(runsetup::find("enemyrandom")) == 0;
    t.tally.check(runsetup::session()
                      .verify(runsetup::Check::Presets, armedOn ? 1.f : 0.f, style == 1 ? 0.f : 1.f, grunts ? 1.f : 0.f),
                  "runlaunch",
                  va("%s: the map spawned with them: grunts %s, reloading %s (VR_Run_PresetLaunchCheck)",
                     what,
                     armedOn ? "armed" : "plain",
                     style == 1 ? "off" : "on"));
}

void runLaunchCheck(const RunLaunchStep& s)
{
    RunLaunchTest& t = runLaunch;
    char           what[128];
    q_snprintf(what, sizeof(what), "%s (%s)", s.what, qvr::svstatus::local().mapName);
    bool spawned = true;
    bool now     = true;
    for (int i = 0; i < runsetup::count() && i < 64; i++)
    {
        const int want = s.way == RunLaunchWay::Load         ? t.savedRun[i]
                         : s.way == RunLaunchWay::ConsoleRun ? t.expect[i]
                         : s.way == RunLaunchWay::Arena      ? runsetup::arenaValue(i)
                                                             : runsetup::pickValue(i);
        if (runsetup::session().report->value(i) != want || runsetup::activeValue(i) != want)
        {
            Con_Printf("runlaunch: %s: %s spawned with %d, %d now; the run's: %d\n",
                       what,
                       runsetup::at(i).id,
                       runsetup::session().report->value(i),
                       runsetup::activeValue(i),
                       want);
        }
        spawned = spawned && runsetup::session().report->value(i) == want;
        now     = now && runsetup::activeValue(i) == want;
    }
    t.tally.check(spawned, "runlaunch", va("%s: the map spawned with the run's choices", what));
    t.tally.check(now, "runlaunch", va("%s: the run's choices", what));
    auto        active = [](const char* id) { return static_cast<float>(runsetup::activeValue(runsetup::find(id))); };
    const float w      = active("startgun") * 10.f + active("startmelee");
    const float gm     = active("glasscannon") + 2.f * active("meleeonly") + (s.loadout ? 4.f : 0.f);
    const float en     = active("enemycount") + 3.f * active("enemyrandom") + 9.f * active("pickups");
    t.tally.check(runsetup::session().verify(runsetup::Check::Loadout, w, gm, en),
                  "runlaunch",
                  va("%s: the game as they say (VR_Run_LaunchCheck)", what));
    runLaunchPresetCheck(what);
    const bool drift = &s == &runLaunchSteps[runLaunchDriftStep];
    t.tally.check(runsetup::session().report->presetSets == (drift ? 2 : 0),
                  "runlaunch",
                  va("%s: %s (%d set back)",
                     what,
                     drift ? "the two settings changed after its Start set back to the Start's before the map spawned"
                           : "no preset setting changed between its Start and the map's spawn",
                     runsetup::session().report->presetSets));
    if (s.save)
    {
        for (int i = 0; i < runsetup::count() && i < 64; i++)
        {
            t.savedRun[i] = runsetup::activeValue(i);
        }
        Cbuf_AddText("save rf_launch_b\n");
    }
    if (s.way == RunLaunchWay::Arena)
    {
        runLaunchArenaCheck();
    }
    Con_Printf("runlaunch: checked %s: %s\n", what, runsetup::summary(false));
}

void qvr::menu::runLaunchTestFrame()
{
    RunLaunchTest& t = runLaunch;
    if (t.step < 0)
    {
        return;
    }
    if (t.step >= runLaunchStepCount)
    {
        runLaunchEnd();
        return;
    }
    const RunLaunchStep& s = runLaunchSteps[t.step];
    if (!t.launched)
    {
        if (s.way == RunLaunchWay::Campaign && VR_CampaignUnavailable(0) != 0)
        {
            Con_Printf("runlaunch: %s skipped (id's campaign unavailable)\n", s.what);
            t.step++;
            return;
        }
        if (s.way == RunLaunchWay::Library && !mapindex::find(za::String{"0000"}))
        {
            // (No map index in a test run: the package's play is refused after the Start. The Start's own part, the
            // run's choices, is the screen's for every way in: checked here.)
            runLaunchGo(s);
            bool now = true;
            for (int i = 0; i < runsetup::count(); i++)
            {
                now = now && runsetup::activeValue(i) == runsetup::pickValue(i);
            }
            t.tally.check(now, "runlaunch", va("%s: its Start made the choices the run's (no package to play)", s.what));
            Con_Printf("runlaunch: checked %s: the run's choices only (no map index here)\n", s.what);
            t.step++;
            return;
        }
        t.launched = true;
        t.spawns   = runsetup::session().report->spawns;
        t.frames   = 0;
        t.settled  = 0;
        runLaunchGo(s);
        return;
    }
    if (++t.frames > runLaunchGiveUp)
    {
        t.tally.check(false,
                      "runlaunch",
                      va("%s: timed out (sv %s, spawns %d)",
                         s.what,
                         qvr::svstatus::local().mapName,
                         runsetup::session().report->spawns - t.spawns));
        runLaunchEnd();
        return;
    }
    if (runsetup::session().report->spawns == t.spawns || !qvr::svstatus::local().active ||
        strcmp(qvr::svstatus::local().mapName, s.map) != 0 || cls.signon != SIGNONS || cl.stats[STAT_HEALTH] <= 0)
    {
        return;
    }
    const bool arena = s.way == RunLaunchWay::Arena;
    if (arena && t.settled == runLaunchSettle)
    {
        Cvar_Set("vr_arena_goto", "2"); // (into a wave: none autosaved there either)
    }
    if (++t.settled < (arena ? runLaunchArenaSettle : runLaunchSettle) ||
        (s.way == RunLaunchWay::Scene && !scenario::active())) // (the scene running: its things placed)
    {
        return;
    }
    if (s.check)
    {
        runLaunchCheck(s);
    }
    t.step++;
    t.launched = false;
}

void qvr::menu::runLaunchTest_f()
{
    RunLaunchTest& t = runLaunch;
    t                = RunLaunchTest{};
    for (int i = 0; i < runsetup::count() && i < 64; i++)
    {
        t.picks[i] = runsetup::at(i).pick->value;
    }
    t.ask = vr_runsetup_ask.value;
    Cvar_Set("vr_runsetup_ask", "1");
    // The presets as My Settings, kept in the test files: his settings are not changed.
    gameplaypresets::kind().useTestFile(true);
    gorepresets::kind().useTestFile(true);
    gameplaypresets::kind().keepMine();
    gorepresets::kind().keepMine();
    for (const char* p : runLaunchPresets)
    {
        Cvar_Set(p, "0");
    }
    Cvar_Set("vr_runpick_ironman", "0");
    t.step = 0;
}

// vr_continue_rows_test: Continue on the launch rows (vr_continue.cpp). Without an autosave Quake's row has no
// Continue; a run (Hard, Classic, Glass Cannon) played and saved into autosave/: Official Campaigns gets "Continue
// (just now): <the run's summary>" under Quake's row, and a map package's autosave (the fixture: that save as a
// package's) gives the Map Library's Continue the same; the row pressed with other run choices loads that save, the
// menu closed, the run's choices back; the fixtures removed, no Continue again. Phases (it queues each next one
// itself): start, save (waits for the player to be in), check, loaded. Ends with its verdict line.
namespace
{
constexpr const char* continueTestSave       = "autosave/co_continue_test";
constexpr const char* continueTestCopy       = "autosave/co_continue_pkg";
constexpr const char* continueTestSha        = "c0471e57c0471e57c0471e57c0471e57c0471e57c0471e57c0471e57c0471e57";
constexpr int         continueTestWaitFrames = 600;
struct ContinueTest
{
    testkit::Tally tally;
    int            waited{0};
    float          autosave{0.f}; // sv_autosave before it
    char           summary[160]{};
    char           label[192]{};
};
ContinueTest continueTest;

// Quake's Continue row on Official Campaigns as built now (nullptr: none).
const Item* continueTestRow(const za::Vector<Item>& items)
{
    for (const Item& it : items)
    {
        if (it.kind == Item::Action && it.infoArg == campaignContinueLabel && it.arg == 0)
        {
            return &it;
        }
    }
    return nullptr;
}
} // namespace

void qvr::menu::continueRowsTest_f()
{
    constexpr const char* name  = "continue_rows";
    ContinueTest&         t     = continueTest;
    auto                  check = [&](bool ok, const char* what) { t.tally.check(ok, name, what); };
    const char*           phase = Cmd_Argc() > 1 ? Cmd_Argv(1) : "start";
    if (!strcmp(phase, "start"))
    {
        t          = ContinueTest{};
        t.autosave = Cvar_VariableValue("sv_autosave");
        Cvar_SetValue("sv_autosave", 0.f); // (no autosave of its own: the test's save is the only one it makes)
        Host_WaitForSaveThread();
        VR_LaunchContinueTestFixture(nullptr, continueTestSave, "");
        VR_LaunchContinueTestFixture(nullptr, continueTestCopy, "");
        const za::Vector<Item> before = pageCampaigns();
        const char*            other  = VR_LaunchContinueSave(0, "");
        if (other)
        {
            Con_Printf("continue_rows: the absence check skipped: another Quake autosave is there (%s)\n", other);
        }
        else
        {
            check(!continueTestRow(before), "no autosave: Quake's row has no Continue");
        }
        check(!VR_LaunchContinueSave(0, continueTestSha), "no autosave: the package has no Continue");
        Cbuf_AddText("vr_run skill 2\nvr_run style 1\nvr_run glasscannon 1\nmap e1m1\nvr_continue_rows_test save\n");
        return;
    }
    if (!strcmp(phase, "save"))
    {
        const auto player = qvr::localmotion::host().sample(CL_SeatIndex());
        const bool in     = cls.signon == SIGNONS && player.alive;
        if (!in)
        {
            if (++t.waited > continueTestWaitFrames)
            {
                check(false, "timed out: the player never came in");
                Cvar_SetValue("sv_autosave", t.autosave);
                t.tally.verdict(name);
                return;
            }
            Cbuf_AddText("wait\nvr_continue_rows_test save\n");
            return;
        }
        q_strlcpy(t.summary, runsetup::summary(false), sizeof(t.summary));
        q_snprintf(t.label, sizeof(t.label), "Continue (just now): %s", t.summary); // (the Map Library's button)
        Cbuf_AddText(va("save %s\nvr_continue_rows_test check\n", continueTestSave));
        return;
    }
    if (!strcmp(phase, "check"))
    {
        Host_WaitForSaveThread();
        check(VR_LaunchContinueTestFixture(continueTestSave, continueTestCopy, continueTestSha) == 1,
              "the package's fixture written");
        const za::Vector<Item> items = pageCampaigns();
        const Item*            row   = continueTestRow(items);
        char                   label[192];
        const Item* note = row && row + 1 < items.data() + items.size() && (row + 1)->partOf == 1 ? row + 1 : nullptr;
        q_snprintf(label,
                   sizeof(label),
                   "%s (%s) / %s",
                   row ? row->infoArg(row->arg) : "",
                   row && row->tagArg ? row->tagArg(row->arg) : "",
                   note ? note->infoArg(note->arg) : "");
        char expected[192];
        q_snprintf(expected, sizeof(expected), "Continue (just now) / %s", t.summary);
        if (row && strcmp(label, expected))
        {
            Con_Printf("continue_rows: the row reads \"%s\", expected \"%s\"\n", label, expected);
        }
        check(row && !strcmp(label, expected), "Quake's row has its Continue (its age), the run's summary under it");
        check(row && row != &items[0] && (row - 1)->infoArg == VR_CampaignTitle && (row - 1)->arg == 0,
              "its Continue right under Quake's row");
        // Select Campaign's look (archive/ROUND25.md, "campvis"): the campaign a group's title, its Continue under it,
        // the run a note line; Quake ready: no tag; a long run cut at a part, never mid-word.
        check(row && note && (row - 1)->look == Item::Lead && row->look == Item::Sub && note->look == Item::Note,
              "Quake's title, its Continue and its run line drawn as a group");
        check(VR_CampaignUnavailable(0) != 0 || !campaignTag(0)[0], "Quake ready: no status tag");
        char fit[64];
        fitAtWord("Normal / Unleashed / Armed humanoids / Glass cannon", 34, fit, sizeof(fit));
        check(!strcmp(fit, "Normal / Unleashed ..."), va("a long run cut at a part (\"%s\")", fit));
        fitAtWord("Hard / Classic", 34, fit, sizeof(fit));
        check(!strcmp(fit, "Hard / Classic"), "a short run whole");
        const char* save = VR_LaunchContinueSave(0, "");
        check(save && !strcmp(save, continueTestSave), "it is the save just made");
        const char* pkg = VR_LaunchContinueLabel(0, continueTestSha, 0);
        check(pkg && !strcmp(pkg, t.label), "the Map Library's package has its Continue, the same summary");
        const char* pkgSave = VR_LaunchContinueSave(0, continueTestSha);
        check(pkgSave && !strcmp(pkgSave, continueTestCopy), "the package's Continue is its own autosave");
        Con_Printf("continue_rows: %s | package: %s\n", label, pkg ? pkg : "none");
        if (!row)
        {
            Cvar_SetValue("sv_autosave", t.autosave);
            t.tally.verdict(name);
            return;
        }
        // Other choices now: the load must bring the run's back.
        Cbuf_AddText("vr_run skill 0\nvr_run style 3\nvr_run glasscannon 0\nvr_continue_rows_test press\n");
        return;
    }
    if (!strcmp(phase, "press"))
    {
        check(strcmp(runsetup::summary(false), t.summary) != 0, "other run choices before the press");
        // The row pressed as the menu does (Official Campaigns open).
        VR_OpenCampaignSelector();
        const za::Vector<Item> items = pageCampaigns();
        const Item*            row   = continueTestRow(items);
        check(row != nullptr && m_state == m_vr, "the page open, its Continue there");
        if (row)
        {
            row->actionArg(row->arg);
        }
        Cbuf_AddText("vr_continue_rows_test loaded\n");
        return;
    }
    if (!strcmp(phase, "loaded"))
    {
        check(key_dest == key_game && m_state == m_none, "the menu closed");
        check(qvr::svstatus::local().active && !strcmp(qvr::svstatus::local().mapName, "e1m1"), "the save loaded (e1m1)");
        check(!strcmp(runsetup::summary(false), t.summary), "the run's choices back from the save");
        check(static_cast<int>(Cvar_VariableValue("skill")) == 2, "skill 2 (Hard) back");
        Con_Printf("continue_rows: the run after the load: %s\n", runsetup::summary(false));
        VR_LaunchContinueTestFixture(nullptr, continueTestSave, "");
        VR_LaunchContinueTestFixture(nullptr, continueTestCopy, "");
        const za::Vector<Item> after = pageCampaigns();
        check(!continueTestRow(after) || VR_LaunchContinueSave(0, ""), "its autosave removed: no Continue from it");
        check(!VR_LaunchContinueSave(0, continueTestSha), "the package's removed: no Continue");
        Cvar_SetValue("sv_autosave", t.autosave);
        t.tally.verdict(name);
        return;
    }
    Con_Printf("usage: vr_continue_rows_test [start]\n");
}

// maps_page_stats (Debug > Tools).
void qvr::menu::mapsPageStats_f()
{
    mapsPageStatsPrint();
}

// vr_appearance_random: Player Appearance > Randomize, from the console (tests).
void qvr::menu::randomAppearance_f()
{
    if (Cmd_Argc() > 1)
    {
        menu_detail::randomState = static_cast<uint32_t>(Q_atoi(Cmd_Argv(1))) | 1u;
    }
    menu_detail::randomAppearance();
}

// vr_menu_search <text>: the Search page's results for the text, best first, with their scores and pages.
// vr_menu_slider_step <cvar> <steps> [fine]: the slider of `cvar` (the first on the VR menus' pages) stepped that many
// times (negative: down) as the menu's keys step it, with the fine modifier held if "fine"; each value printed as the
// cvar holds it and as the slider shows it (the plain steps' round values: the author's note
// vrfiringrange_2026-10-07_22-23-40).
void qvr::menu::sliderStep_f()
{
    if (Cmd_Argc() < 3)
    {
        Con_Printf("vr_menu_slider_step <cvar> <steps> [fine]\n");
        return;
    }
    const char* name  = Cmd_Argv(1);
    const int   steps = Q_atoi(Cmd_Argv(2));
    const bool  fine  = Cmd_Argc() > 3 && !q_strcasecmp(Cmd_Argv(3), "fine");
    const int   was   = levelOverride;
    levelOverride     = LevelDeveloper;
    for (int p = 0; p < pageCount; p++)
    {
        if (p == pageIndex(pageSearch) || p == pageIndex(pageChanged))
        {
            continue;
        }
        for (const Item& found : items(p))
        {
            if (found.kind != Item::Slider || !found.cvar || q_strcasecmp(found.cvar->name, name))
            {
                continue;
            }
            const Item item = found; // (change may build the page again)
            fineForced      = fine;
            for (int i = 0; i < za::abs(steps); i++)
            {
                change(item, steps > 0 ? 1 : -1);
                char text[64];
                sliderText(item, item.cvar->value, text, sizeof(text));
                Con_Printf("vr_menu_slider_step: %s \"%s\" shown %s\n", item.cvar->name, item.cvar->string, text);
            }
            fineForced    = false;
            levelOverride = was;
            return;
        }
    }
    levelOverride = was;
    Con_Printf("vr_menu_slider_step: no slider of %s\n", name);
}

// vr_menu_preset_cycle_test (Debug > Tools; ROUND26.md, "vrmisc"): each preset row (Comfort, Handedness, Gore Preset)
// stepped forward through twice its choices and back again, the menu's syncs after each step (as the next frame's draw
// does): every step shows another choice, never Custom (shownOnlyChoice): Left-handed stepped on is Right-handed again.
// The settings are put back after (Gore's through its My Settings test file). Ends with its verdict line.
void qvr::menu::presetCycleTest_f()
{
    constexpr const char* name = "vr_menu_preset_cycle_test";
    testkit::Tally        tally;
    // Comfort's and Handedness's settings as they are (every one their choices set: the first choice's list).
    struct Kept
    {
        const char* cvar;
        float       value;
    };
    Kept kept[16]{};
    int  keptCount = 0;
    for (const Preset& p : presets)
    {
        for (const PresetSetting& s : p.choices[0].settings)
        {
            if (s.cvar && keptCount < 16)
            {
                kept[keptCount++] = Kept{s.cvar, Cvar_VariableValue(s.cvar)};
            }
        }
    }
    gorepresets::kind().useTestFile(true);
    gorepresets::kind().keepMine();
    const auto syncAll = []
    {
        syncPresets();
        gorepresets::sync();
    };
    cvar_t* const rows[] = {&vr_comfort_preset, &vr_handedness, &vr_gore_preset};
    const int     was    = levelOverride;
    levelOverride        = LevelDeveloper;
    for (cvar_t* const var : rows)
    {
        const Item* found = nullptr;
        for (int p = 0; p < pageCount && !found; p++)
        {
            if (p == pageIndex(pageSearch) || p == pageIndex(pageChanged))
            {
                continue;
            }
            for (const Item& i : items(p))
            {
                if (i.kind == Item::Cycle && i.cvar == var)
                {
                    found = &i;
                    break;
                }
            }
        }
        if (!tally.check(found != nullptr, name, va("%s: its row found", var->name)))
        {
            continue;
        }
        const Item item = *found; // (change may build the page again)
        const int  n    = static_cast<int>(item.choices.size());
        Cvar_SetValue(var->name, item.choices[n - 1].value); // (the last choice: Left-handed, Full Freedom, Off)
        syncAll();
        bool  moved = true, neverCustom = true;
        float stuckAt = -1.f;
        for (int dir = 1; dir >= -1; dir -= 2)
        {
            for (int step = 0; step < 2 * n; step++)
            {
                const float before = var->value;
                change(item, dir);
                syncAll();
                if (var->value == before && moved)
                {
                    moved   = false;
                    stuckAt = before;
                }
                neverCustom = neverCustom && !shownOnlyChoice(var, var->value);
            }
        }
        tally.check(moved, name, va("%s: every step shows another choice (stuck at %g)", var->name, stuckAt));
        tally.check(neverCustom, name, va("%s: a step never lands on Custom", var->name));
    }
    levelOverride = was;
    for (int i = 0; i < keptCount; i++)
    {
        Cvar_SetValue(kept[i].cvar, kept[i].value);
    }
    (void)gorepresets::restoreMine();
    gorepresets::kind().useTestFile(false);
    syncAll();
    tally.verdict(name);
}

// vr_menu_flash_test (Debug > Tools; archive/ROUND25.md, "campvis"): a Search result opened ("Arm Drip Rate", on Gore)
// lands on its row, which flashes (vr_menu_flash_time) and is scrolled to the list's middle (as far as the page lets
// it); the flash is over once its time has passed; with vr_menu_flash_time 0 nothing flashes. Phases (it queues each
// next one itself, a frame apart): start, land (until the centring settles), fade (until the flash's time is over),
// off. Ends with its verdict line.
namespace
{
struct FlashTest
{
    testkit::Tally tally;
    int            frames{0};
    float          time{1.5f}; // vr_menu_flash_time before it
};
FlashTest             flashTest;
constexpr int         flashTestMaxFrames = 72 * 8;          // (the give-up: the flash's longest is 5 s)
constexpr const char* flashTestRow       = "Arm Drip Rate"; // (the middle of Gore, a long page: room to centre it)
} // namespace

void qvr::menu::flashTest_f()
{
    constexpr const char* name   = "menu_flash";
    FlashTest&            t      = flashTest;
    auto                  check  = [&](bool ok, const char* what) { t.tally.check(ok, name, what); };
    const char*           phase  = Cmd_Argc() > 1 ? Cmd_Argv(1) : "start";
    const auto            giveUp = [&](const char* what)
    {
        check(false, what);
        Cvar_SetValue("vr_menu_flash_time", t.time);
        t.tally.verdict(name);
    };
    if (!strcmp(phase, "start"))
    {
        t      = FlashTest{};
        t.time = vr_menu_flash_time.value;
        Cvar_SetValue("vr_menu_flash_time", 1.5f);
        Cbuf_AddText(va("menu_vr\nvr_menu_search -open %s\nwait\nvr_menu_flash_test land\n", flashTestRow));
        return;
    }
    if (!strcmp(phase, "land"))
    {
        if (ui().flashCentre && ++t.frames < flashTestMaxFrames)
        {
            Cbuf_AddText("wait\nvr_menu_flash_test land\n");
            return;
        }
        const auto& list   = items(ui().page);
        const int   cursor = ui().cursors[ui().page];
        const bool  onRow  = cursor >= 0 && cursor < static_cast<int>(list.size());
        check(!ui().flashCentre, "the page drawn, its centring settled");
        check(onRow && list[cursor].label && !strcmp(list[cursor].label, flashTestRow),
              va("the page open on %s's row", flashTestRow));
        check(ui().flashPage == ui().page && ui().flashRow == cursor, "the flash on that row");
        check(flashAlpha() > 0.f, va("it flashes (strength now %.2f)", flashAlpha()));
        if (onRow)
        {
            const int scroll = ui().scrolls[ui().page];
            const int middle = rowTop(list, scroll, cursor) + rowHeight(list, cursor) / 2;
            const int space  = listSpace(list);
            Con_Printf("menu_flash: row %d at %d of the list's %d (scroll %d of %d)\n",
                       cursor,
                       middle,
                       space,
                       scroll,
                       maxScroll(list));
            check(abs(middle - space / 2) <= 10 || scroll == maxScroll(list) || scroll == 0, "the row in the list's middle");
        }
        t.frames = 0;
        Cbuf_AddText("wait\nvr_menu_flash_test fade\n");
        return;
    }
    if (!strcmp(phase, "fade"))
    {
        if (realtime - ui().flashStart < 1.5 + 0.05)
        {
            if (++t.frames >= flashTestMaxFrames)
            {
                giveUp("timed out: the flash's time never passed");
                return;
            }
            Cbuf_AddText("wait\nvr_menu_flash_test fade\n");
            return;
        }
        check(flashAlpha() == 0.f, "the flash over after its time");
        Cvar_SetValue("vr_menu_flash_time", 0.f);
        Cbuf_AddText(va("vr_menu_search -open %s\nwait\nvr_menu_flash_test off\n", flashTestRow));
        return;
    }
    if (!strcmp(phase, "off"))
    {
        check(flashAlpha() == 0.f, "vr_menu_flash_time 0: no flash");
        Cvar_SetValue("vr_menu_flash_time", t.time);
        t.tally.verdict(name);
    }
}

// vr_menu_search_filter_test (Debug > Tools; archive/ROUND25.md, "searchfilter"): Search's filter row (Show: Both,
// Cvars, Tunables). The results for a text under each choice (Cvars: no tunable; Tunables: tunables only; Both: the two
// together), then each way of choosing: the mouse's click on Tunables, the laser's trigger on Cvars, the sticks (up
// from the first result onto the row, across, A; down: the recent list or the results). A release build: no row (its
// layout has none, the filter refused), every result shown. Phases (each queues the next itself): start, open, mouse,
// laser. The filter and the text are put back. Ends with its verdict line.
namespace
{
struct SearchFilterTest
{
    testkit::Tally tally;
    int            filter{SearchBoth}; // before it
    za::String     query;
    int            counts[SearchFilterCount]{};
};
SearchFilterTest      searchFilterTest;
constexpr const char* searchFilterTestText = "recoil"; // (both kinds, under searchMaxResults: 12 settings, 6 tunables)
} // namespace

// vr_menu_filter [text] (Debug, tests): the page shown filtered by `text` (none: cleared), then
// FILTER|<rows shown>|<matched here>|<in submenus>|<best>.
void qvr::menu::filter_f()
{
    filterCommand(Cmd_Argc() > 1 ? Cmd_Args() : "");
}

// vr_menu_filter_test (Debug > Tests; ROUND26.md, "menusearch"): the filter panel right of the scrollbar. On Menu Look:
// "gap" typed (as a keyboard types: Char_Event) leaves only the rows Search's match finds (each shown row matched, each
// left out not; a header only with a row of its section), the best row selected, the suggestions best first; an exact
// label first; Backspace takes a letter off, Escape clears the text (the page stays). Collapse All (the mouse) folds every
// section, Expand All (the laser in the headset, else the mouse) opens them. On Options' root: Hide (the mouse) leaves
// out every row of the other mode, Grey shows them again. "recoil" typed there keeps Display and Graphics (its matches
// below it: marked), every row shown matching or holding matches, no header alone; nothing matched: nothing shown (no
// stray header: menufilter2); cleared: every row back. "teleport rang" typed there: the best suggestion is in a submenu
// (Teleport Range, which Menu Look no longer holds: menunav4 moved Advanced Settings out of Options); the mouse on it
// opens its page on its row; back on the root, Enter (nothing matched there) does the same. Phases (each queues the next
// itself, a frame apart): start, type, typed, back, cleared, collapsed, expanded, root, hidden, greyed, recoil, nomatch,
// unfiltered, sub, jumped, again, entered. vr_menu_other_mode and vr_menu_folded are put back. Ends with its verdict line.
namespace
{
struct FilterTest
{
    testkit::Tally tally;
    float          otherMode{0.f};
    za::String     folded;
    int            target{-1}; // the page the submenu's suggestion opens
    za::String     label;      // its row
    // The slider held while typing (grab..hovered): its setting, its value before and as the press set it, where.
    cvar_t* slider{nullptr};
    float   sliderStart{0.f};
    float   sliderHeld{0.f};
    float   cy{0.f};
};
FilterTest filterTest; // seat-shared: a console test's tally, run from one console
} // namespace

void qvr::menu::filterTest_f()
{
    constexpr const char* name  = "menu_filter";
    FilterTest&           t     = filterTest;
    auto                  check = [&](bool ok, const char* what) { t.tally.check(ok, name, what); };
    const char*           phase = Cmd_Argc() > 1 ? Cmd_Argv(1) : "start";
    const int             look  = pageIndex(pageMenuLook);
    const auto            spot  = [&](int hit)
    {
        const FilterLayout f     = filterLayout();
        const float        mid   = (f.x0 + f.x1) * 0.5f;
        const float        split = (f.modeX + f.x1 - 4.f) * 0.5f;
        switch (hit)
        {
            case FilterBox:
                return va("%.1f %.1f", mid, f.boxY);
            case FilterExpand:
                return va("%.1f %.1f", (f.x0 + mid) * 0.5f, f.foldY);
            case FilterCollapse:
                return va("%.1f %.1f", (mid + f.x1) * 0.5f, f.foldY);
            case FilterGrey:
                return va("%.1f %.1f", (f.modeX + split) * 0.5f, f.modeY);
            case FilterHide:
                return va("%.1f %.1f", (split + f.x1 - 4.f) * 0.5f, f.modeY);
            default:
                return va("%.1f %.1f", mid, f.listTop + filterSuggestHeight * static_cast<float>(hit - FilterSuggest) + 7.f);
        }
    };
    const auto press = [&](int hit, const char* next)
    {
        if (vrActive() && hit == FilterExpand)
        {
            Cbuf_AddText(
                va("vr_mock_laser %s\nwait\nwait\nwait\nvr_mock_button main trigger 1\nwait\nwait\nwait\n"
                   "vr_mock_button main trigger 0\nwait\nwait\nvr_mock_laser off\nwait\nvr_menu_filter_test %s\n",
                   spot(hit),
                   next));
            return;
        }
        Cbuf_AddText(va("wait\nvr_mock_mouse %s click\nwait\nvr_menu_filter_test %s\n", spot(hit), next));
    };
    const auto finish = [&]
    {
        filterPanel.query[look]     = za::String{};
        filterPanel.query[PageMain] = za::String{};
        filterPanel.version++;
        if (t.slider)
        {
            Cvar_SetValueQuick(t.slider, t.sliderStart);
        }
        Cvar_SetValue("vr_menu_other_mode", t.otherMode);
        Cvar_Set("vr_menu_folded", t.folded.cStr());
        t.tally.verdict(name);
    };
    const auto suggestionsSorted = [&]
    {
        for (za::SizeT i = 1; i < filterPanel.suggestions.size(); i++)
        {
            if (filterPanel.suggestions[i].score > filterPanel.suggestions[i - 1].score)
            {
                return false;
            }
        }
        return true;
    };
    if (!strcmp(phase, "start"))
    {
        t           = FilterTest{};
        t.otherMode = vr_menu_other_mode.value;
        t.folded    = za::String{vr_menu_folded.string};
        Cvar_SetValue("vr_menu_other_mode", 0.f);
        Cvar_Set("vr_menu_folded", "");
        filterPanel.query[look]     = za::String{};
        filterPanel.query[PageMain] = za::String{};
        filterPanel.version++;
        Cbuf_AddText("menu_vr\nwait\nvr_menu_filter_test type\n");
        return;
    }
    if (!strcmp(phase, "type"))
    {
        openInTree(look);
        Cbuf_AddText("wait\nwait\nvr_mock_key text gap\nwait\nvr_menu_filter_test typed\n");
        return;
    }
    if (!strcmp(phase, "typed"))
    {
        const FilterLayout f = filterLayout();
        Con_Printf("menu_filter: panel %.0f..%.0f x, %.0f..%.0f y, %d suggestions fit\n", f.x0, f.x1, f.top, f.bottom, f.rows);
        check(ui().page == look && f.shown, "Menu Look shown with its filter panel");
        {
            // His item 13: as wide as there is room for (up to twice its width), down to the rows' end, clear of the banner.
            drawtransform_t dt;
            Draw_GetCanvasTransform(CANVAS_MENU, &dt);
            float canvasLeft, canvasTop, cr, canvasBottom;
            Draw_GetTransformBounds(&dt, &canvasLeft, &canvasTop, &cr, &canvasBottom);
            const float wide = za::fmin(cr - 4.f, f.x0 + filterPanelMaxWidth);
            float       bx0, bx1, by0, by1;
            (void)menuui::bannerColumnRect(bx0, bx1, by0, by1);
            const bool  banner  = menuui::bannerColumnShown();
            const bool  overlap = banner && bx0 < f.x1 && bx1 > f.x0 && by0 < f.bottom && by1 > f.top;
            const float end     = za::fmin(static_cast<float>(layout().bottom) - 2.f, menuui::zoomButtonsTop() - 4.f);
            check(f.x1 >= wide - 0.5f || banner,
                  va("the panel as wide as there is room for (%.0f of %.0f)", f.x1 - f.x0, wide - f.x0));
            check(f.bottom >= end - 0.5f || banner, va("the panel down to the rows' end (%.0f of %.0f)", f.bottom, end));
            check(!overlap, "the panel clear of the banner");
        }
        check(filterPanel.query[look] == za::String{"gap"},
              va("\"gap\" typed into the box (got \"%s\")", filterPanel.query[look].cStr()));
        const za::Vector<Item>& list = items(look);
        za::Vector<za::String>  words;
        za::Vector<za::String>  tokens;
        splitQuery(za::String{"gap"}, words, tokens);
        int       shown = 0, hidden = 0, wrong = 0, lonelyHeaders = 0;
        const int n = static_cast<int>(list.size());
        for (int i = 0; i < n; i++)
        {
            const Item& item = list[i];
            if (item.kind == Item::Header)
            {
                bool any = false;
                for (int k = i + 1; k < n && list[k].kind != Item::Header; k++)
                {
                    any = any || !list[k].hidden;
                }
                lonelyHeaders += !item.hidden && !any;
                continue;
            }
            const bool match = filterRowScore(item, words, tokens, za::String{"gap"}) > filterMatch;
            shown += !item.hidden;
            hidden += item.hidden;
            wrong += item.partOf == 0 && item.hidden == match;
        }
        Con_Printf("menu_filter: \"gap\" on Menu Look: %d rows shown, %d left out, best \"%s\"\n",
                   shown,
                   hidden,
                   filterPanel.suggestions.empty()       ? ""
                   : filterPanel.suggestions[0].row >= 0 ? rowLabel(list[filterPanel.suggestions[0].row])
                                                         : "(below)");
        check(shown > 0 && hidden > 0, "some rows shown, some left out");
        check(wrong == 0, va("each row shown matches, each left out does not (%d wrong)", wrong));
        check(lonelyHeaders == 0, "no header shown without a row under it");
        check(!filterPanel.suggestions.empty() && suggestionsSorted(), "suggestions, the best first");
        const int cursor = ui().cursors[look];
        check(!filterPanel.suggestions.empty() && filterPanel.suggestions[0].row == cursor, "the best row selected");
        filterSetQuery(look, za::String{"Fold Animation Time"});
        check(!filterPanel.suggestions.empty() && filterPanel.suggestions[0].row >= 0 &&
                  !strcmp(rowLabel(list[filterPanel.suggestions[0].row]), "Fold Animation Time"),
              "an exact label: first");
        filterSetQuery(look, za::String{"gap"});
        Cbuf_AddText("vr_mock_key backspace\nwait\nvr_menu_filter_test back\n");
        return;
    }
    if (!strcmp(phase, "back"))
    {
        check(filterPanel.query[look] == za::String{"ga"}, "Backspace: a letter off");
        Cbuf_AddText("vr_mock_key escape\nwait\nvr_menu_filter_test cleared\n");
        return;
    }
    if (!strcmp(phase, "cleared"))
    {
        check(ui().page == look && filterPanel.query[look].empty(), "Escape: the text cleared, the page kept");
        const za::Vector<Item>& list = items(look);
        check(!za::anyOf(list.begin(), list.end(), [](const Item& i) { return i.hidden; }), "every row back");
        press(FilterCollapse, "collapsed");
        return;
    }
    if (!strcmp(phase, "collapsed"))
    {
        const za::Vector<Item>& list    = items(look);
        int                     headers = 0, open = 0;
        for (const Item& item : list)
        {
            headers += item.kind == Item::Header;
            open += item.kind == Item::Header && !item.folded;
        }
        check(headers > 1 && open == 0, va("Collapse All: every section folded (%d of %d open)", open, headers));
        press(FilterExpand, "expanded");
        return;
    }
    if (!strcmp(phase, "expanded"))
    {
        const za::Vector<Item>& list = items(look);
        check(!za::anyOf(list.begin(), list.end(), [](const Item& i) { return i.folded; }),
              vrActive() ? "Expand All (the laser): every section open" : "Expand All: every section open");
        Cbuf_AddText("menu_vr\nwait\nwait\nvr_menu_filter_test root\n");
        return;
    }
    if (!strcmp(phase, "root"))
    {
        check(ui().page == PageMain && filterLayout().shown, "Options' root shown with its filter panel");
        const za::Vector<Item>& list  = items(PageMain);
        int                     other = 0;
        for (const Item& item : list)
        {
            other += item.kind != Item::Header && otherModeItem(item);
        }
        Con_Printf("menu_filter: %d rows of the other mode on Options' root\n", other);
        check(other > 0, "the other mode's rows on Options' root");
        press(FilterHide, "hidden");
        return;
    }
    if (!strcmp(phase, "hidden"))
    {
        const za::Vector<Item>& list  = items(PageMain);
        int                     wrong = 0, shown = 0;
        for (const Item& item : list)
        {
            if (item.kind != Item::Header)
            {
                wrong += item.hidden != otherModeItem(item);
                shown += !item.hidden;
            }
        }
        check(vr_menu_other_mode.value == 1.f && wrong == 0 && shown > 0,
              va("Hide: the other mode's rows left out, the rest shown (%d wrong)", wrong));
        const int cursor = ui().cursors[PageMain];
        check(cursor < static_cast<int>(list.size()) && !list[cursor].hidden, "the cursor on a row shown");
        press(FilterGrey, "greyed");
        return;
    }
    if (!strcmp(phase, "greyed"))
    {
        const za::Vector<Item>& list = items(PageMain);
        check(vr_menu_other_mode.value == 0.f &&
                  !za::anyOf(list.begin(), list.end(), [](const Item& i) { return i.hidden; }),
              "Grey: every row shown again");
        Cbuf_AddText("vr_mock_key text recoil\nwait\nvr_menu_filter_test recoil\n");
        return;
    }
    // His item 5 (2026-11-30; menufilter2): a submenu's row kept (and marked) while anything below it matches, no
    // header without a row; nothing matched: no stray header (the cursor's, "Calibration").
    const auto lonelyHeaders = [](const za::Vector<Item>& list)
    {
        int       lonely = 0;
        const int n      = static_cast<int>(list.size());
        for (int i = 0; i < n; i++)
        {
            if (list[i].kind != Item::Header || list[i].hidden)
            {
                continue;
            }
            bool any = false;
            for (int k = i + 1; k < n && list[k].kind != Item::Header; k++)
            {
                any = any || !list[k].hidden;
            }
            lonely += !any;
        }
        return lonely;
    };
    if (!strcmp(phase, "recoil"))
    {
        filterRefresh();
        const za::Vector<Item>& list = items(PageMain);
        za::Vector<za::String>  words;
        za::Vector<za::String>  tokens;
        const za::String        phrase{"recoil"};
        splitQuery(phrase, words, tokens);
        const int                    display = pageIndex(pageVrsDisplayGraphics);
        za::Vector<FilterSuggestion> matches;
        filterIndexMatches(words, tokens, phrase, matches);
        int  kept = 0, wrong = 0, shownRows = 0;
        bool displayKept = false;
        for (const Item& item : list)
        {
            if (item.kind == Item::Header)
            {
                continue;
            }
            const bool direct = filterRowScore(item, words, tokens, phrase) > filterMatch;
            const bool link   = item.kind == Item::Action && item.page >= 0 && !item.actionArg;
            const int  inside = link ? filterMatchesIn(item.page, matches) : 0;
            shownRows += !item.hidden && selectable(item);
            kept += !item.hidden && item.filterMatches > 0;
            wrong += item.partOf == 0 && (item.hidden == (direct || inside > 0) || item.filterMatches != inside);
            if (link && item.page == display)
            {
                displayKept = !item.hidden && item.filterMatches > 0;
                Con_Printf("menu_filter: \"recoil\" on Options: %s %s, %d matches\n",
                           item.label,
                           item.hidden ? "left out" : "shown",
                           item.filterMatches);
            }
        }
        Con_Printf("menu_filter: \"recoil\" on Options: %d rows shown (%d submenus for their matches), %d here, %d below\n",
                   shownRows,
                   kept,
                   filterPanel.here,
                   filterPanel.below);
        check(filterPanel.query[PageMain] == phrase,
              va("\"recoil\" typed on Options (got \"%s\")", filterPanel.query[PageMain].cStr()));
        check(displayKept, "Display and Graphics kept, marked with its matches");
        check(wrong == 0, va("each row shown matches or has matches below, each left out neither (%d wrong)", wrong));
        check(lonelyHeaders(list) == 0, "no header shown without a row under it");
        check(filterPanel.here == shownRows && kept > 0,
              va("\"here\" counts the submenus kept (%d of %d rows)", filterPanel.here, shownRows));
        filterSetQuery(PageMain, za::String{"zqxjzqxj"});
        Cbuf_AddText("wait\nwait\nvr_menu_filter_test nomatch\n");
        return;
    }
    if (!strcmp(phase, "nomatch"))
    {
        int& cursor = ui().cursors[PageMain];
        if (filterKeepCursor(items(PageMain), cursor)) // (as the page is drawn: a hidden flat window draws nothing)
        {
            (void)items(PageMain);
        }
        const za::Vector<Item>& list  = items(PageMain);
        int                     shown = 0;
        for (const Item& item : list)
        {
            shown += !item.hidden;
        }
        check(shown == 0, va("nothing matched: nothing shown, no stray header (%d shown)", shown));
        filterSetQuery(PageMain, za::String{});
        Cbuf_AddText("wait\nvr_menu_filter_test unfiltered\n");
        return;
    }
    if (!strcmp(phase, "unfiltered"))
    {
        const za::Vector<Item>& list = items(PageMain);
        check(!za::anyOf(list.begin(), list.end(), [](const Item& i) { return i.hidden || i.filterMatches != 0; }),
              "cleared: every row back, no submenu marked");
        Cbuf_AddText("vr_mock_key text \"teleport rang\"\nwait\nvr_menu_filter_test sub\n");
        return;
    }
    if (!strcmp(phase, "sub"))
    {
        filterRefresh();
        const FilterLayout f = filterLayout();
        check(filterPanel.below > 0,
              va("\"teleport rang\" on the root: found in submenus (%d here, %d below)", filterPanel.here, filterPanel.below));
        const bool best = !filterPanel.suggestions.empty() && filterPanel.suggestions[0].entry >= 0 &&
                          search.index[filterPanel.suggestions[0].entry].label == za::String{"Teleport Range"};
        check(best && f.rows > 0,
              va("the best suggestion: Teleport Range, in a submenu (\"%s\", %d rows)",
                 !filterPanel.suggestions.empty() && filterPanel.suggestions[0].entry >= 0
                     ? search.index[filterPanel.suggestions[0].entry].label.cStr()
                     : "",
                 f.rows));
        if (!best || f.rows <= 0)
        {
            finish();
            return;
        }
        const SearchEntry& e = search.index[filterPanel.suggestions[0].entry];
        t.target             = e.page;
        t.label              = e.label;
        Con_Printf("menu_filter: best \"%s\" at %s\n", e.label.cStr(), e.path.cStr());
        press(FilterSuggest, "jumped");
        return;
    }
    const auto onTarget = [&]
    {
        const int               page   = ui().page;
        const za::Vector<Item>& list   = items(page);
        const int               cursor = ui().cursors[page];
        return page == t.target && cursor < static_cast<int>(list.size()) && t.label == za::String{rowLabel(list[cursor])};
    };
    if (!strcmp(phase, "jumped"))
    {
        check(onTarget(), "the suggestion clicked: its page opened on its row");
        Cbuf_AddText("menu_vr\nwait\nwait\nvr_menu_filter_test again\n");
        return;
    }
    if (!strcmp(phase, "again"))
    {
        filterRefresh();
        check(ui().page == PageMain && filterPanel.query[PageMain] == za::String{"teleport rang"},
              "back on the root: its text kept");
        if (filterPanel.matched != 0)
        {
            Con_Printf("menu_filter: %d rows match here: Enter not tried\n", filterPanel.matched);
            finish();
            return;
        }
        Cbuf_AddText("vr_mock_key enter\nwait\nvr_menu_filter_test entered\n");
        return;
    }
    if (!strcmp(phase, "entered"))
    {
        check(onTarget(), "Enter, nothing matched here: the best suggestion opened");
        Cbuf_AddText("menu_vr\nwait\nvr_menu_filter_test grab\n");
        return;
    }
    // His crash (menufilter, item 11): a slider held with the mouse while the box's typing moves the cursor to a
    // command row (Unfold Every Section: no setting); the next move dragged that row as a slider.
    if (!strcmp(phase, "grab"))
    {
        openInTree(look);
        filterSetQuery(look, za::String{});
        const za::Vector<Item>& list = items(look);
        int                     row  = -1;
        for (int i = 0; i < static_cast<int>(list.size()) && row < 0; i++)
        {
            row = list[i].kind == Item::Slider && list[i].cvar && list[i].partOf == 0 ? i : -1;
        }
        check(row >= 0, "a slider on Menu Look");
        if (row < 0)
        {
            finish();
            return;
        }
        t.slider           = list[row].cvar;
        t.sliderStart      = t.slider->value;
        ui().cursors[look] = row;
        ui().scrolls[look] = row;
        Cbuf_AddText("wait\nwait\nvr_menu_filter_test grabat\n");
        return;
    }
    if (!strcmp(phase, "grabat"))
    {
        int row = -1;
        check(rowPlace(t.slider, nullptr, row, t.cy), va("%s's row shown", t.slider->name));
        Cbuf_AddText(va("vr_mock_mouse %.1f %.1f\nwait\nvr_mock_mouse press\nwait\nwait\nvr_menu_filter_test held\n",
                        sliderX(0.5f),
                        t.cy));
        return;
    }
    if (!strcmp(phase, "held"))
    {
        check(ui().sliderGrab, "the slider grabbed by the mouse");
        t.sliderHeld = t.slider->value;
        Cbuf_AddText(
            va("vr_mock_key text \"unfold every\"\nwait\nvr_mock_mouse %.1f %.1f\nwait\nvr_mock_mouse %.1f %.1f\nwait\n"
               "vr_menu_filter_test moved\n",
               sliderX(0.1f),
               t.cy,
               sliderX(0.9f),
               t.cy));
        return;
    }
    if (!strcmp(phase, "moved"))
    {
        check(filterPanel.query[look] == za::String{"unfold every"}, "typed while the slider was held");
        check(!ui().sliderGrab, "the typing let the slider go");
        check(t.slider->value == t.sliderHeld, va("the mouse moved on: %s left as the press set it", t.slider->name));
        // Then the row under the mouse filtered away and back, the mouse moved over each time.
        Cbuf_AddText(
            va("vr_mock_mouse release\nwait\nvr_mock_key escape\nwait\nvr_mock_mouse %.1f %.1f\nwait\n"
               "vr_mock_key text \"unfold every\"\nwait\nvr_mock_mouse %.1f %.1f\nwait\nvr_mock_key escape\nwait\n"
               "vr_mock_mouse %.1f %.1f\nwait\nvr_menu_filter_test hovered\n",
               sliderX(0.5f),
               t.cy,
               sliderX(0.4f),
               t.cy,
               sliderX(0.5f),
               t.cy));
        return;
    }
    if (!strcmp(phase, "hovered"))
    {
        const za::Vector<Item>& list   = items(look);
        const int               cursor = ui().cursors[look];
        check(ui().page == look && filterPanel.query[look].empty(), "the hovered row filtered away and back: text cleared");
        check(cursor >= 0 && cursor < static_cast<int>(list.size()) && !list[cursor].hidden, "the cursor on a row shown");
        check(t.slider->value == t.sliderHeld, va("hovering set nothing (%s)", t.slider->name));
        finish();
    }
}

// menu_listfilter <autosaves|levels> [text] (tests): a list menu's filter text (vr_menu_listfilter.inc).
void qvr::menu::listFilter_f()
{
    listFilterCommand();
}

// vr_menu_listfilter_test (Debug > Tests; ROUND26.md, "menufilter3"): every list menu's filter panel returns the rows
// expected. Select Campaign (a settings page's panel, its rows row()'s: his item 7): each campaign's title typed leaves
// its row shown and makes it the best suggestion; nonsense shows nothing; cleared, every row back. Play Custom Map (his
// item 9): a level's name typed as a keyboard types (Char_Event) lists every level whose name or title holds it and the
// near misses (menufix1205: fuzzy, the settings pages' match; the panel's count and the menu's list agree), those named
// so ranked above the near misses, the exact name the best and selected; Backspace keeps every level holding the
// shorter text, Escape clears it (the menu stays), nonsense lists none; a suggestion clicked (the mouse, where the panel
// is drawn) selects its level. Load Autosave (his item 6): an autosave's map typed lists every autosave holding it (and
// near misses, ranked below), the best selected; nonsense
// none; Escape all again (no autosave: made one first, on e1m1). Phases (each queues the next): start, campaigns,
// levels, levelstyped, levelsback, levelscleared, levelsnone, levelsclick, levelsclicked, autosaves, autosavesmade,
// autosavestyped, autosavesnone, autosavescleared; then listpanelpos's geom, geomopen, geompage, geomcheck, geomdone:
// at each size (geomSizes; VR: the headset's canvas) the panel on every screen with one in the same place (in the
// canvas's pixels), in the right column clear of the list, the centre area, the corners' boxes and the banner. Ends
// with its verdict line; vr_menu_filter_panel and the window's size put back.
namespace
{
struct ListFilterTest
{
    testkit::Tally tally;
    float          panel{1.f};
    za::String     target; // the level or the word typed
    int            shown{0};
    int            made{0}; // frames waited for the autosave made
    // listpanelpos: the panel's place on every screen at each window size (geom): the first screen's, the window's own
    FilterLayout first;
    int          windowW{0}, windowH{0};
};
ListFilterTest listFilterTest; // seat-shared: a console test's tally, run from one console

// listpanelpos: the window sizes the panel's place is checked at on a flat screen (ultrawide as his, 16:9, small); the
// headset's canvas alone in VR. The screens with a filter panel: Play Custom Map, Load Autosave, Choose a Map (the list
// menus), Select Campaign and Options (settings pages).
struct GeomSize
{
    int w, h;
};
constexpr GeomSize    geomSizes[] = {{3440, 1441}, {1920, 1080}, {960, 540}};
constexpr int         geomScreens = 5;
constexpr const char* geomScreenNames[geomScreens] =
    {"Play Custom Map", "Load Autosave", "Choose a Map", "Select Campaign", "Options"};
} // namespace

extern "C" void M_Menu_MapsPick(const char* current, void (*done)(const char* name)); // menu.c: the map picker

void qvr::menu::listFilterTest_f()
{
    constexpr const char* name   = "menu_listfilter";
    ListFilterTest&       t      = listFilterTest;
    auto                  check  = [&](bool ok, const char* what) { t.tally.check(ok, name, what); };
    const char*           phase  = Cmd_Argc() > 1 ? Cmd_Argv(1) : "start";
    ListFilter&           lv     = listFilters[VR_LISTFILTER_LEVELS];
    ListFilter&           as     = listFilters[VR_LISTFILTER_AUTOSAVES];
    const auto            finish = [&]
    {
        VR_ListFilterClear(VR_LISTFILTER_LEVELS);
        VR_ListFilterClear(VR_LISTFILTER_AUTOSAVES);
        Cvar_SetValue("vr_menu_filter_panel", t.panel);
        t.tally.verdict(name);
    };
    // The rows whose name or line under it holds `text` (lower case), as the list last listed them.
    const auto holding = [](const ListFilter& lf, const char* text)
    {
        const za::String low   = lowered(text);
        int              count = 0;
        for (const ListFilterRow& r : lf.rows)
        {
            count += za::StringView{lowered(r.name.cStr())}.find(za::StringView{low}) != za::StringView::nPos ||
                             za::StringView{lowered(r.detail.cStr())}.find(za::StringView{low}) != za::StringView::nPos
                         ? 1
                         : 0;
        }
        return count;
    };
    // menufix1205 (fuzzy, his "Keep showing near misses"): every row holding `text` listed; the listed rows that hold it
    // nowhere (near misses) counted in `near`; and ranked: no row whose name holds it after a near miss (best first).
    const auto ranked = [](ListFilter& lf, const char* text, int& near)
    {
        const za::String low = lowered(text);
        const auto       has = [&](const za::String& s)
        { return za::StringView{lowered(s.cStr())}.find(za::StringView{low}) != za::StringView::nPos; };
        bool ok   = true;
        bool miss = false;
        near      = 0;
        for (const ListFilterRow& r : lf.rows)
        {
            ok = ok && (r.shown || (!has(r.name) && !has(r.detail)));
        }
        listFilterSort(lf);
        for (const int m : lf.matches)
        {
            const ListFilterRow& r = lf.rows[static_cast<za::SizeT>(m)];
            const bool           n = !has(r.name) && !has(r.detail);
            near += n ? 1 : 0;
            ok   = ok && !(miss && has(r.name));
            miss = miss || n;
        }
        return ok;
    };
    if (!strcmp(phase, "start"))
    {
        t       = ListFilterTest{};
        t.panel = vr_menu_filter_panel.value;
        Cvar_SetValue("vr_menu_filter_panel", 1.f);
        VR_ListFilterClear(VR_LISTFILTER_LEVELS);
        VR_ListFilterClear(VR_LISTFILTER_AUTOSAVES);
        Cbuf_AddText("menu_vr\nwait\nvr_menu_listfilter_test campaigns\n");
        return;
    }
    if (!strcmp(phase, "campaigns"))
    {
        const int page = pageIndex(pageCampaigns);
        openInTree(page);
        check(ui().page == page && filterPageKind(page), "Select Campaign shown, with its filter panel");
        const auto shownRows = [&]
        {
            int n = 0;
            for (const Item& item : items(page))
            {
                n += !item.hidden && item.kind != Item::Header ? 1 : 0;
            }
            return n;
        };
        const int all = shownRows();
        for (int c = 0; c < VR_CampaignCount(); c++)
        {
            const char* title = VR_CampaignTitle(c);
            filterSetQuery(page, za::String{title});
            filterRefresh();
            bool rowShown = false;
            for (const Item& item : items(page))
            {
                rowShown = rowShown || (!item.hidden && item.actionArg == selectCampaignRow && item.arg == c);
            }
            const char* best = !filterPanel.suggestions.empty() && filterPanel.suggestions[0].row >= 0
                                   ? filterRowText(menuPages.built[page][filterPanel.suggestions[0].row])
                                   : "";
            check(rowShown, va("\"%s\" typed: its row shown", title));
            check(!strcmp(best, title), va("\"%s\" typed: the best suggestion (\"%s\")", title, best));
        }
        filterSetQuery(page, za::String{"zzqxj"});
        check(shownRows() == 0, "nonsense typed: no row shown");
        filterSetQuery(page, za::String{});
        check(shownRows() == all, va("cleared: every row back (%d)", all));
        Cbuf_AddText("menu_maps\nwait\nwait\nvr_menu_listfilter_test levels\n");
        return;
    }
    if (!strcmp(phase, "levels"))
    {
        const int total = M_Maps_ShownCount();
        check(m_state == m_maps && total > 0 && total == static_cast<int>(lv.rows.size()) && lv.shown == total,
              va("Play Custom Map lists every level (%d) with nothing typed", total));
        t.target = za::String{lv.rows.empty() ? "e1m1" : lv.rows[0].name.cStr()};
        for (const ListFilterRow& r : lv.rows)
        {
            if (!q_strcasecmp(r.name.cStr(), "e1m1"))
            {
                t.target = za::String{"e1m1"};
            }
        }
        Cbuf_AddText(va("vr_mock_key text %s\nwait\nwait\nvr_menu_listfilter_test levelstyped\n", t.target.cStr()));
        return;
    }
    if (!strcmp(phase, "levelstyped"))
    {
        const int  listed = M_Maps_ShownCount();
        const int  expect = holding(lv, t.target.cStr());
        int        near   = 0;
        const bool order  = ranked(lv, t.target.cStr(), near);
        Con_Printf("menu_listfilter: \"%s\": %d levels listed, %d holding it, %d near misses, of %d\n",
                   t.target.cStr(),
                   listed,
                   expect,
                   near,
                   static_cast<int>(lv.rows.size()));
        check(lv.query == t.target, va("typed into the panel's box (\"%s\")", lv.query.cStr()));
        check(listed == lv.shown && listed == expect + near && expect > 0,
              "the levels holding it listed, and the near misses");
        check(order, "every level holding it listed, those named so ranked above the near misses");
        check(near > 0 || lv.rows.size() < 2, va("near misses kept (%d: fuzzy, his ask)", near));
        check(!lv.matches.empty() &&
                  !q_strcasecmp(lv.rows[static_cast<za::SizeT>(lv.matches[0])].name.cStr(), t.target.cStr()),
              "the exact name the best");
        check(!q_strcasecmp(M_Maps_CursorName(), t.target.cStr()), va("it selected (%s)", M_Maps_CursorName()));
        t.shown = listed;
        Cbuf_AddText("vr_mock_key backspace\nwait\nwait\nvr_menu_listfilter_test levelsback\n");
        return;
    }
    if (!strcmp(phase, "levelsback"))
    {
        const za::String less{za::StringView{t.target}.substrByPosLen(0, t.target.size() - 1)};
        int              near = 0;
        check(lv.query == less && ranked(lv, less.cStr(), near) && M_Maps_ShownCount() >= holding(lv, less.cStr()) &&
                  holding(lv, less.cStr()) >= holding(lv, t.target.cStr()),
              va("Backspace: a letter off, every level holding it listed (%d)", M_Maps_ShownCount()));
        Cbuf_AddText("vr_mock_key escape\nwait\nwait\nvr_menu_listfilter_test levelscleared\n");
        return;
    }
    if (!strcmp(phase, "levelscleared"))
    {
        check(m_state == m_maps && lv.query.empty() && M_Maps_ShownCount() == static_cast<int>(lv.rows.size()),
              "Escape: the text cleared, every level back, the menu still shown");
        Cbuf_AddText("vr_mock_key text zzqxj\nwait\nwait\nvr_menu_listfilter_test levelsnone\n");
        return;
    }
    if (!strcmp(phase, "levelsnone"))
    {
        check(M_Maps_ShownCount() == 0 && lv.matches.empty(), "nonsense typed: no level listed");
        Cbuf_AddText(va("vr_mock_key escape\nwait\nvr_mock_key text %s\nwait\nwait\nvr_menu_listfilter_test levelsclick\n",
                        za::String{za::StringView{t.target}.substrByPosLen(0, t.target.size() - 1)}.cStr()));
        return;
    }
    if (!strcmp(phase, "levelsclick"))
    {
        listFilterSort(lv);
        if (!lv.laidOut || !lv.layout.shown || lv.matches.size() < 2 || lv.layout.rows < 2)
        {
            Con_Printf("menu_listfilter: the panel not drawn here: the click left out\n");
            Cbuf_AddText("vr_mock_key escape\nwait\nmenu_autosaves\nwait\nwait\nvr_menu_listfilter_test autosaves\n");
            return;
        }
        const FilterLayout& f = lv.layout;
        t.target              = lv.rows[static_cast<za::SizeT>(lv.matches[1])].name;
        Cbuf_AddText(va("vr_mock_mouse %.1f %.1f click\nwait\nwait\nvr_menu_listfilter_test levelsclicked\n",
                        (f.x0 + f.x1) * 0.5f,
                        f.listTop + filterSuggestHeight + 7.f));
        return;
    }
    if (!strcmp(phase, "levelsclicked"))
    {
        check(!q_strcasecmp(M_Maps_CursorName(), t.target.cStr()),
              va("the second suggestion clicked: %s selected (%s)", t.target.cStr(), M_Maps_CursorName()));
        Cbuf_AddText("vr_mock_key escape\nwait\nmenu_autosaves\nwait\nwait\nvr_menu_listfilter_test autosaves\n");
        return;
    }
    if (!strcmp(phase, "autosaves") || !strcmp(phase, "autosavesmade"))
    {
        const int count = M_Autosaves_ShownCount();
        if (count == 0 && !strcmp(phase, "autosaves"))
        {
            // (none yet: one made on e1m1, waited for as the menu lists it, 600 frames at most)
            Cbuf_AddText(
                "map e1m1\nwait\nwait\nvr_autosave_now\nwait\nwait\nmenu_autosaves\nwait\nvr_menu_listfilter_test autosavesmade\n");
            return;
        }
        if (count == 0 && t.made++ < 600)
        {
            Cbuf_AddText("menu_autosaves\nwait\nvr_menu_listfilter_test autosavesmade\n");
            return;
        }
        check(m_state == m_autosaves && count > 0 && count == static_cast<int>(as.rows.size()),
              va("Load Autosave lists every autosave (%d) with nothing typed", count));
        if (count == 0)
        {
            finish();
            return;
        }
        // (the first word of the newest's first line: its map)
        const char* line = as.rows[0].name.cStr();
        int         n    = 0;
        while (line[n] && line[n] != ' ' && line[n] != ':' && n < 32)
        {
            n++;
        }
        t.target = za::String{za::StringView{line}.substrByPosLen(0, static_cast<za::SizeT>(n))};
        Cbuf_AddText(va("vr_mock_key text %s\nwait\nwait\nvr_menu_listfilter_test autosavestyped\n", t.target.cStr()));
        return;
    }
    if (!strcmp(phase, "autosavestyped"))
    {
        const int  listed = M_Autosaves_ShownCount();
        const int  expect = holding(as, t.target.cStr());
        int        near   = 0;
        const bool order  = ranked(as, t.target.cStr(), near);
        Con_Printf("menu_listfilter: \"%s\": %d autosaves listed, %d holding it, %d near misses, of %d\n",
                   t.target.cStr(),
                   listed,
                   expect,
                   near,
                   static_cast<int>(as.rows.size()));
        check(as.query == t.target, va("typed into the panel's box (\"%s\")", as.query.cStr()));
        check(listed == expect + near && expect > 0, "the autosaves holding it listed, and the near misses");
        check(order, "every autosave holding it listed, those named so ranked above the near misses");
        check(M_Autosaves_CursorIndex() == VR_ListFilterBest(VR_LISTFILTER_AUTOSAVES), "the best selected");
        Cbuf_AddText("vr_mock_key text zzqxj\nwait\nwait\nvr_menu_listfilter_test autosavesnone\n");
        return;
    }
    if (!strcmp(phase, "autosavesnone"))
    {
        check(M_Autosaves_ShownCount() == 0, "nonsense added: no autosave listed");
        check(M_Autosaves_CursorRow() >= 0 && M_Autosaves_CursorRow() < M_Autosaves_RowCount(),
              va("the cursor on a row still listed (row %d of %d, gemrev2 2.4)",
                 M_Autosaves_CursorRow(),
                 M_Autosaves_RowCount()));
        Cbuf_AddText("vr_mock_key escape\nwait\nwait\nvr_menu_listfilter_test autosavescleared\n");
        return;
    }
    if (!strcmp(phase, "autosavescleared"))
    {
        check(m_state == m_autosaves && as.query.empty() && M_Autosaves_ShownCount() == static_cast<int>(as.rows.size()),
              va("Escape: the text cleared, every autosave back, the menu still shown (menu %d, \"%s\", %d of %d)",
                 static_cast<int>(m_state),
                 as.query.cStr(),
                 M_Autosaves_ShownCount(),
                 static_cast<int>(as.rows.size())));
        t.windowW = glwidth;
        t.windowH = glheight;
        Cbuf_AddText("vr_menu_listfilter_test geom 0\n");
        return;
    }
    // listpanelpos: at each size (flat: the window resized, as a player's drag; VR: the headset's canvas), every
    // screen's panel in the same place: in the right column, clear of the centre area, the list, its count and
    // scrollbar, the side columns, below the status box and above the zoom buttons.
    const int geomCount = vrActive() ? 1 : static_cast<int>(sizeof(geomSizes) / sizeof(geomSizes[0]));
    if (!strcmp(phase, "geom"))
    {
        const int i = Cmd_Argc() > 2 ? atoi(Cmd_Argv(2)) : 0;
        if (i >= geomCount)
        {
            if (!vrActive())
            {
                Cbuf_AddText(va("vr_d3dbridge_resize %d %d\nwait\nwait\n", t.windowW, t.windowH));
            }
            Cbuf_AddText("menu_main\nwait\nvr_menu_listfilter_test geomdone\n");
            return;
        }
        if (!vrActive())
        {
            Cbuf_AddText(va("vr_d3dbridge_resize %d %d\nwait\nwait\nwait\n", geomSizes[i].w, geomSizes[i].h));
        }
        Cbuf_AddText(va("vr_menu_listfilter_test geomopen %d 0\n", i));
        return;
    }
    if (!strcmp(phase, "geomdone"))
    {
        finish();
        return;
    }
    const int gi = Cmd_Argc() > 2 ? atoi(Cmd_Argv(2)) : 0;
    const int gs = Cmd_Argc() > 3 ? atoi(Cmd_Argv(3)) : 0;
    if (!strcmp(phase, "geomopen"))
    {
        if (gs == 0 && !vrActive())
        {
            check(glwidth == geomSizes[gi].w && glheight == geomSizes[gi].h,
                  va("the window resized to %d x %d (%d x %d)", geomSizes[gi].w, geomSizes[gi].h, glwidth, glheight));
        }
        lv.laidOut = as.laidOut = false;
        switch (gs)
        {
            case 0:
                Cbuf_AddText("menu_maps\n");
                break;
            case 1:
                Cbuf_AddText("menu_autosaves\n");
                break;
            case 2:
                M_Menu_MapsPick(nullptr, [](const char*) {});
                break;
            default: // (a settings page: the VR menus opened first, as the campaigns phase does)
                Cbuf_AddText(va("menu_vr\nwait\nvr_menu_listfilter_test geompage %d %d\n", gi, gs));
                return;
        }
        Cbuf_AddText(va("wait\nwait\nwait\nvr_menu_listfilter_test geomcheck %d %d\n", gi, gs));
        return;
    }
    if (!strcmp(phase, "geompage"))
    {
        openInTree(gs == 3 ? pageIndex(pageCampaigns) : PageMain);
        Cbuf_AddText(va("wait\nwait\nwait\nvr_menu_listfilter_test geomcheck %d %d\n", gi, gs));
        return;
    }
    if (!strcmp(phase, "geomcheck"))
    {
        const bool         list  = gs <= 2;
        const ListFilter&  lf    = gs == 1 ? as : lv;
        const FilterLayout f     = list ? lf.layout : filterLayout();
        const char*        where = geomScreenNames[gs];
        char               size[32];
        q_snprintf(size, sizeof(size), vrActive() ? "the headset's canvas" : "%d x %d", glwidth, glheight);
        check(!list || lf.laidOut, va("%s at %s: its panel laid out (menu %d)", where, size, static_cast<int>(m_state)));
        // In the canvas's pixels (each menu's canvas spaces its rows its own way: menu y differs, the place on the
        // panel must not).
        FilterLayout px = f;
        {
            drawtransform_t tr;
            Draw_GetCanvasTransform(CANVAS_MENU, &tr);
            float l, tp, r, b;
            Draw_GetTransformBounds(&tr, &l, &tp, &r, &b);
            const auto gx = [&](float x) { return (x - l) / (r - l) * static_cast<float>(vid.guiwidth); };
            const auto gy = [&](float y) { return (y - tp) / (b - tp) * static_cast<float>(vid.guiheight); };
            px.x0         = gx(f.x0);
            px.x1         = gx(f.x1);
            px.top        = gy(f.top);
            px.bottom     = gy(f.bottom);
        }
        if (gs == 0)
        {
            t.first = px;
            Con_Printf("menu_listfilter: panel at %s: %s, pixels x %.0f..%.0f, y %.0f..%.0f of %d x %d\n",
                       size,
                       f.shown ? "shown" : "not shown (no room: Ironwail's search)",
                       px.x0,
                       px.x1,
                       px.top,
                       px.bottom,
                       vid.guiwidth,
                       vid.guiheight);
        }
        else
        {
            const FilterLayout& a = t.first;
            check(f.shown == a.shown &&
                      (!f.shown || (za::fabs(px.x0 - a.x0) <= 1.f && za::fabs(px.x1 - a.x1) <= 1.f &&
                                    za::fabs(px.top - a.top) <= 1.f && za::fabs(px.bottom - a.bottom) <= 1.f)),
                  va("%s at %s: the panel where Play Custom Map's is (pixels x %.0f..%.0f, y %.0f..%.0f)",
                     where,
                     size,
                     px.x0,
                     px.x1,
                     px.top,
                     px.bottom));
        }
        if (f.shown)
        {
            float cx0, cx1, cy0, cy1;
            (void)menuui::contentColumn(cx0, cx1, cy0, cy1);
            drawtransform_t tr;
            Draw_GetCanvasTransform(CANVAS_MENU, &tr);
            float canvasLeft, canvasTop, cr, canvasBottom;
            Draw_GetTransformBounds(&tr, &canvasLeft, &canvasTop, &cr, &canvasBottom);
            check(f.x0 >= cx1 + 0.5f && f.x1 <= cr && f.x0 > menuui::toolbarRight(),
                  va("%s at %s: in the right column (x %.1f..%.1f; centre area to %.1f, canvas to %.1f)",
                     where,
                     size,
                     f.x0,
                     f.x1,
                     cx1,
                     cr));
            check(f.top >= menuui::statusBottom(cr) && f.bottom <= menuui::zoomButtonsTop(),
                  va("%s at %s: between the status box (%.1f) and the zoom buttons (%.1f): y %.1f..%.1f",
                     where,
                     size,
                     menuui::statusBottom(cr),
                     menuui::zoomButtonsTop(),
                     f.top,
                     f.bottom));
            if (list)
            {
                check(lf.listRight <= f.x0 - 2.f,
                      va("%s at %s: clear of the list, its count and scrollbar (to x %.1f)", where, size, lf.listRight));
            }
            float      bx0, bx1, by0, by1;
            const bool beside = menuui::bannerColumnRect(bx0, bx1, by0, by1);
            check(!beside || !menuui::bannerColumnShown() || bx0 >= f.x1 || bx1 <= f.x0 || by0 >= f.bottom || by1 <= f.top,
                  va("%s at %s: clear of the banner", where, size));
        }
        // (Choose a Map left as it is: the next screen opened over it; Play Custom Map's own list again: M_Menu_Maps)
        Cbuf_AddText(gs + 1 < geomScreens ? va("vr_menu_listfilter_test geomopen %d %d\n", gi, gs + 1)
                                          : va("vr_menu_listfilter_test geom %d\n", gi + 1));
    }
}

// vr_menu_ironwail_test (Debug > Tests; ROUND26.md, "ironwailrows"): Ironwail's own options on our pages (Item::Classic)
// as our rows. For Mouse Speed, Field Of View, Always Run (three settings), View Bob (two) and Animations (two): the row
// found on its page, its settings at their defaults unmarked; one step right (M_Options_Adjust, as its row's) marks it
// (rowChanged: drawItem's *) and lists it on Changed Settings; Reset This Page (pressed twice) on its page puts every
// setting of it back to its default. Search finds it by its label and by its cvar's name, and its result opens its page
// on its row; the page's filter panel, typed its label or its cvar's name, keeps it and leaves out others. A link to an
// Ironwail screen (Display) says what it opens. Every setting of each page touched is put back after. "show": Mouse
// Speed changed and its page shown (a review screenshot; `vr_menu_ironwail_test restore` after). Ends with its verdict.
namespace
{
struct IronwailKept
{
    cvar_t*    var{nullptr};
    za::String value;
};
struct IronwailTest
{
    za::Vector<IronwailKept> kept;
    float                    level{0.f};
    float                    otherMode{0.f};
};
IronwailTest ironwailTest; // seat-shared: a console test's state, run from one console

// The page and row of Ironwail's option `id` (-1: on none), every page built at the developer level.
[[nodiscard]] bool findClassicRow(int id, int& page, int& row)
{
    for (int p = 0; p < pageCount; p++)
    {
        if (p == pageIndex(pageChanged) || p == pageIndex(pageSearch))
        {
            continue;
        }
        const za::Vector<Item>& list = items(p);
        for (int i = 0; i < static_cast<int>(list.size()); i++)
        {
            if (list[i].kind == Item::Classic && list[i].arg == id)
            {
                page = p;
                row  = i;
                return true;
            }
        }
    }
    page = row = -1;
    return false;
}

// Every setting of the page's rows kept (once each), to be put back after.
void keepPageSettings(int page)
{
    for (const Item& item : items(page))
    {
        cvar_t*   vars[rowCvarsMax];
        const int n = rowCvars(item, vars);
        for (int k = 0; k < n; k++)
        {
            const bool have = za::anyOf(ironwailTest.kept.begin(), ironwailTest.kept.end(), [&](const IronwailKept& c) {
                return c.var == vars[k];
            });
            if (!have)
            {
                ironwailTest.kept.pushBack({vars[k], za::String{vars[k]->string}});
            }
        }
    }
}

void restoreIronwailTest()
{
    for (const IronwailKept& c : ironwailTest.kept)
    {
        Cvar_SetQuick(c.var, c.value.cStr());
    }
    ironwailTest.kept.clear();
    Cvar_SetValueQuick(&vr_menu_level, ironwailTest.level);
    Cvar_SetValue("vr_menu_other_mode", ironwailTest.otherMode);
}
} // namespace

void qvr::menu::ironwailTest_f()
{
    constexpr const char* name  = "menu_ironwail";
    const char*           phase = Cmd_Argc() > 1 ? Cmd_Argv(1) : "start";
    IronwailTest&         t     = ironwailTest;
    if (!strcmp(phase, "restore"))
    {
        restoreIronwailTest();
        return;
    }
    if (!strcmp(phase, "start") || !strcmp(phase, "show"))
    {
        t           = IronwailTest{};
        t.level     = vr_menu_level.value;
        t.otherMode = vr_menu_other_mode.value;
        Cvar_SetValueQuick(&vr_menu_level, LevelDeveloper);
        Cvar_SetValue("vr_menu_other_mode", 0.f); // (the other mode's rows greyed, not hidden)
        if (strcmp(phase, "show") != 0)
        {
            Cbuf_AddText("menu_vr\nwait\nvr_menu_ironwail_test run\n");
            return;
        }
        // (show: the menu open already, `menu_vr` before it: its page shown now, for the screenshot after it)
        int page = -1, row = -1;
        if (findClassicRow(M_Options_IdOf("OPT_MOUSESPEED"), page, row))
        {
            keepPageSettings(page);
            Cvar_SetValueQuick(&sensitivity, Q_atof(sensitivity.default_string) + 2.f);
            openInTree(page);
            ui().cursors[page] = row;
            Con_Printf("%s: shown %s, Mouse Speed %s (default %s)\n",
                       name,
                       pages[page].title,
                       sensitivity.string,
                       sensitivity.default_string);
        }
        return;
    }
    if (strcmp(phase, "run") != 0)
    {
        Con_Printf("vr_menu_ironwail_test [show|restore]: Ironwail's options as the VR menu's own rows\n");
        return;
    }
    testkit::Tally tally;
    const auto     check = [&](bool ok, const char* what)
    {
        if (tally.check(ok, name, what))
        {
            Con_Printf("%s: PASS %s\n", name, what);
        }
    };
    // (OPT_WATERWARP since menurows: Animations' row is gone, Graphics - Models and Effects' Model Animation is r_lerpmodels)
    const char* const ids[] = {"OPT_MOUSESPEED", "OPT_FOV", "OPT_UIMOUSE", "OPT_VIEWBOB", "OPT_WATERWARP"};
    for (const char* idName : ids)
    {
        const int id   = M_Options_IdOf(idName);
        int       page = -1, row = -1;
        check(id >= 0 && findClassicRow(id, page, row), va("%s: on a page", idName));
        if (page < 0)
        {
            continue;
        }
        keepPageSettings(page);
        const Item       item = items(page)[row];
        cvar_t*          vars[rowCvarsMax];
        const int        n = rowCvars(item, vars);
        const za::String label{rowLabel(item)};
        const za::String whatS{va("%s (%s, %s)", label.cStr(), idName, pages[page].title)};
        check(n > 0 && item.cvar == vars[0], va("%s: its cvar %s (%d settings)", whatS.cStr(), n ? vars[0]->name : "-", n));
        if (n == 0)
        {
            continue;
        }
        (void)resetRow(item);
        check(!rowChanged(item), va("%s: at its defaults, unmarked", whatS.cStr()));
        M_Options_Adjust(id, 1); // (these five set their cvars at once: no command queued)
        check(rowChanged(item),
              va("%s: one step right: marked (%s \"%s\", default \"%s\")",
                 whatS.cStr(),
                 vars[0]->name,
                 vars[0]->string,
                 vars[0]->default_string));
        const za::Vector<Item> changed = pageChanged();
        // (its row, or another page's row of its cvar listed first: r_lerpmodels is Advanced Settings' Model Animation too)
        check(za::anyOf(changed.begin(),
                        changed.end(),
                        [&](const Item& c) { return (c.kind == Item::Classic && c.arg == id) || c.cvar == vars[0]; }),
              va("%s: on Changed Settings", whatS.cStr()));

        openInTree(page);
        check(ui().page == page, va("%s: its page shown", whatS.cStr()));
        resetThisPage();
        resetThisPage(); // (pressed twice)
        bool back = true;
        for (int k = 0; k < n; k++)
        {
            back = back && sameSettingValue(vars[k]->string, vars[k]->default_string);
        }
        check(back && !rowChanged(item), va("%s: Reset This Page: every setting back to its default", whatS.cStr()));

        // Search: by its label and by its cvar's name; its result opens its page on its row.
        buildSearchIndex();
        const auto searchFinds = [&](const char* text)
        {
            search.query = za::String{text};
            runSearch();
            for (const SearchResult& r : search.results)
            {
                const SearchEntry& e = search.index[r.entry];
                if (!e.isPage && e.page == page && e.label == label)
                {
                    return r.entry;
                }
            }
            return -1;
        };
        const int byLabel = searchFinds(label.cStr());
        check(byLabel >= 0, va("%s: Search finds it by its label", whatS.cStr()));
        check(searchFinds(vars[0]->name) >= 0,
              va("%s: Search finds it by its cvar's name %s", whatS.cStr(), vars[0]->name));
        if (byLabel >= 0)
        {
            openEntry(byLabel);
            const za::Vector<Item>& now = items(ui().page);
            const int               at  = ui().cursors[ui().page];
            check(ui().page == page && at >= 0 && at < static_cast<int>(now.size()) && now[at].kind == Item::Classic &&
                      now[at].arg == id,
                  va("%s: its result opens its page on its row", whatS.cStr()));
        }

        // The page's filter panel: its label, then its cvar's name, keeps it and leaves out others.
        openInTree(page);
        for (const char* text : {label.cStr(), vars[0]->name})
        {
            filterSetQuery(page, za::String{text});
            const za::Vector<Item>& shown = items(page);
            int                     kept = -1, hidden = 0;
            for (int i = 0; i < static_cast<int>(shown.size()); i++)
            {
                kept = shown[i].kind == Item::Classic && shown[i].arg == id && !shown[i].hidden ? i : kept;
                hidden += shown[i].hidden;
            }
            check(kept >= 0 && hidden > 0,
                  va("%s: the filter \"%s\" keeps it (%d rows left out)", whatS.cStr(), text, hidden));
        }
        filterSetQuery(page, za::String{});
    }

    // A link to Ironwail's screen: no setting, its help saying what it opens.
    int page = -1, row = -1;
    if (findClassicRow(M_Options_IdOf("OPT_VIDEO"), page, row))
    {
        const Item& link = items(page)[row];
        check(!link.cvar && !rowChanged(link) && link.helpText && link.helpText[0],
              "Resolution and Display Mode (Ironwail's Display screen): no setting, its help says what it opens");
    }
    restoreIronwailTest();
    tally.verdict(name);
}


void qvr::menu::searchFilterTest_f()
{
    constexpr const char* name  = "menu_search_filter";
    SearchFilterTest&     t     = searchFilterTest;
    auto                  check = [&](bool ok, const char* what) { t.tally.check(ok, name, what); };
    const char*           phase = Cmd_Argc() > 1 ? Cmd_Argv(1) : "start";
    // Every result shown under the filter is of its kind.
    const auto allOf = [&](bool tunable)
    {
        return !za::anyOf(search.results.begin(), search.results.end(), [&](const SearchResult& r) {
            return search.index[r.entry].tunable != tunable;
        });
    };
    const auto finish = [&]
    {
        search.filter = t.filter;
        search.query  = t.query;
        runSearch();
        t.tally.verdict(name);
    };
    const auto spot = [&](int f)
    {
        const SearchLayout s = searchPageLayout();
        return va("%.0f %.0f", (s.filterX0[f] + s.filterX1[f]) * 0.5f, s.filterYc);
    };
    if (!strcmp(phase, "start"))
    {
        t        = SearchFilterTest{};
        t.filter = search.filter;
        t.query  = search.query;
        Cbuf_AddText("menu_vr\nwait\nvr_menu_search_filter_test open\n");
        return;
    }
    if (!strcmp(phase, "open"))
    {
        openSearchPage();
        check(key_dest == key_menu && m_state == m_vr && ui().page == pageIndex(pageSearch), "the Search page shown");
        if (float cx0, cx1, cy0, cy1; menuui::contentColumn(cx0, cx1, cy0, cy1))
        {
            // (menulayout4, his item 16: the content column's full width, no empty room left of the recent list.)
            const SearchLayout s = searchPageLayout();
            check(za::fabs(s.left - (cx0 + 4.f)) < 0.5f && za::fabs(s.right - (cx1 - 4.f)) < 0.5f &&
                      pageRight(pageSearch) <= cx1,
                  va("the page the column's full width (x %.1f..%.1f, the column %.1f..%.1f)", s.left, s.right, cx0, cx1));
        }
        search.query = searchFilterTestText;
        searchSetFilter(SearchGameplay);
        check(!za::anyOf(search.results.begin(),
                         search.results.end(),
                         [](const SearchResult& r)
        {
            const auto& e = search.index[r.entry];
            return e.tunable || e.level >= LevelDeveloper;
        }),
              "Gameplay hides developer tools and tuning");
#ifdef QVR_RELEASE
        searchSetFilter(SearchBoth);
        check(searchPageLayout().filter && allOf(false) && !search.results.empty(),
              "All and Gameplay available without tunables");
        finish();
        return;
#else
        search.query = "brightness";
        searchSetFilter(SearchTunables);
        int  named      = 0;
        bool flashlight = false;
        for (int r = 0; r < static_cast<int>(search.results.size()); ++r)
        {
            const auto& e = search.index[search.results[r].entry];
            if (e.label == "Brightness" && !e.section.empty())
                ++named;
            if (e.lowCvar == "vr_flashlight_brightness")
                flashlight = e.section == "Flashlight" && searchControl(r) != nullptr;
        }
        check(flashlight && named >= 2, "Brightness keeps Flashlight and other sections distinct and editable");
        search.query = searchFilterTestText;
#endif
        for (int f = 0; f < SearchFilterCount; f++)
        {
            searchSetFilter(f);
            t.counts[f] = static_cast<int>(search.results.size());
            Con_Printf("menu_search_filter: \"%s\", show %s: %d results\n",
                       searchFilterTestText,
                       searchFilterLabels[f],
                       t.counts[f]);
            if (f == SearchCvars || f == SearchTunables)
            {
                check(t.counts[f] > 0 && allOf(f == SearchTunables),
                      va("show %s: only its kind, some found", searchFilterLabels[f]));
            }
        }
        const int both = t.counts[SearchBoth], sum = t.counts[SearchCvars] + t.counts[SearchTunables];
        check(both < searchMaxResults && both == sum, va("show Both: the two together (%d of %d)", both, sum));
        check(searchPageLayout().filter, "the filter row laid out");
        searchSetFilter(SearchBoth);
        Cbuf_AddText(va("wait\nvr_mock_mouse %s click\nwait\nvr_menu_search_filter_test mouse\n", spot(SearchTunables)));
        return;
    }
    if (!strcmp(phase, "mouse"))
    {
        check(search.filter == SearchTunables && allOf(true) &&
                  static_cast<int>(search.results.size()) == t.counts[SearchTunables],
              "the mouse's click on Tunables: the tunables' results at once");
        if (!menuui::inHeadset())
        {
            Cbuf_AddText(va("wait\nvr_mock_mouse %s click\nwait\nvr_menu_search_filter_test pointer\n", spot(SearchCvars)));
            return;
        }
        Cbuf_AddText(
            va("vr_mock_laser %s\nwait\nwait\nwait\nvr_mock_button main trigger 1\nwait\nwait\nwait\n"
               "vr_mock_button main trigger 0\nwait\nwait\nwait\nvr_menu_search_filter_test pointer\n",
               spot(SearchCvars)));
        return;
    }
    if (!strcmp(phase, "pointer"))
    {
        check(search.filter == SearchCvars && allOf(false) &&
                  static_cast<int>(search.results.size()) == t.counts[SearchCvars],
              "selecting Cvars with the active pointer shows settings results");
        check(search.hoverFilter == SearchCvars, "the pointer over Cvars lights it");
        if (menuui::inHeadset())
            Cbuf_AddText("vr_mock_laser off\n");
        // The sticks: up from the first result onto the row (its first button), across twice, A; down again.
        search.hoverResult = search.hoverRecent = search.hoverFilter = -1;
        search.focusRecent = search.focusFilter = -1;
        search.focusResult                      = 0;
        searchKey(K_UPARROW);
        check(search.focusFilter == SearchBoth && search.focusResult < 0, "up from the first result: the filter row's Both");
        searchKey(K_RIGHTARROW);
        searchKey(K_RIGHTARROW);
        searchKey(K_ABUTTON);
        check(search.filter == SearchTunables && allOf(true), "across to Tunables and A: chosen");
        searchKey(K_DOWNARROW);
        check(search.focusFilter < 0 && (search.focusRecent == 0 || search.focusResult >= 0),
              "down from the row: the recent list or the results");
        finish();
    }
}

// vr_menu_stop_test (Debug > Tools; archive/ROUND25.md, "campvis"): a menu opened while walking stops the player. On
// e1m1, +forward walks him; the VR Settings opened over the running game (live preview): within 3 frames no movement
// button is held and the server's last move is 0, then he comes to rest; the menu closed, he stays at rest (nothing
// resumes until pressed again). Phases (each queues the next itself, a frame apart): start, in (waits for the player),
// walk, menu, rest, closed. Ends with its verdict line.
namespace
{
struct StopTest
{
    testkit::Tally tally;
    int            frames{0};
};
StopTest            stopTest;
constexpr int       stopTestWalkFrames  = 36; // (half a second of walking: well past the run-up)
constexpr int       stopTestInputFrames = 3; // (the release: at the menu's first move; the server has it a frame later)
constexpr int       stopTestMaxFrames   = 600; // (the give-up)
[[nodiscard]] float stopTestSpeed()
{
    const auto player = qvr::localmotion::host().sample(CL_SeatIndex());
    return za::sqrt(player.velocity.x * player.velocity.x + player.velocity.y * player.velocity.y);
}
} // namespace

void qvr::menu::stopTest_f()
{
    constexpr const char* name   = "menu_stop";
    StopTest&             t      = stopTest;
    auto                  check  = [&](bool ok, const char* what) { t.tally.check(ok, name, what); };
    const char*           phase  = Cmd_Argc() > 1 ? Cmd_Argv(1) : "start";
    const auto            next   = [&](const char* p) { Cbuf_AddText(va("wait\nvr_menu_stop_test %s\n", p)); };
    const auto            giveUp = [&](const char* what)
    {
        check(false, what);
        Cbuf_AddText("-forward\n");
        t.tally.verdict(name);
    };
    if (!strcmp(phase, "start"))
    {
        t = StopTest{};
        Cbuf_AddText("map e1m1\nvr_menu_stop_test in\n");
        return;
    }
    if (++t.frames > stopTestMaxFrames)
    {
        giveUp(va("timed out in phase %s", phase));
        return;
    }
    if (!strcmp(phase, "in"))
    {
        const auto player = qvr::localmotion::host().sample(CL_SeatIndex());
        if (!(cls.signon == SIGNONS && player.alive))
        {
            next("in");
            return;
        }
        t.frames = 0;
        Cbuf_AddText("+forward\n");
        next("walk");
        return;
    }
    if (!strcmp(phase, "walk"))
    {
        if (t.frames < stopTestWalkFrames)
        {
            next("walk");
            return;
        }
        Con_Printf("menu_stop: walking at %.0f\n", stopTestSpeed());
        check(stopTestSpeed() > 100.f, "+forward walks him");
        check(CL_MoveButtonsHeld() > 0, "forward held");
        t.frames = 0;
        Cbuf_AddText("menu_vr\n");
        next("menu");
        return;
    }
    if (!strcmp(phase, "menu"))
    {
        if (t.frames < stopTestInputFrames)
        {
            next("menu");
            return;
        }
        check(key_dest == key_menu, "the menu open");
        const bool runs = VR_MenuRunsGame() != 0;
        check(runs, "the game running on under it (live preview)");
        check(CL_MoveButtonsHeld() == 0, "no movement button held once it opened");
        check(qvr::menuserver::local().stationaryInput(CL_SeatIndex()), "the server's move 0");
        t.frames = 0;
        next("rest");
        return;
    }
    if (!strcmp(phase, "rest"))
    {
        if (stopTestSpeed() > 1.f)
        {
            if (t.frames % 24 == 0)
            {
                Con_Printf("menu_stop: speed %.0f at %d frames (server time %.2f)\n",
                           stopTestSpeed(),
                           t.frames,
                           qvr::svstatus::local().mapTime);
            }
            next("rest");
            return;
        }
        Con_Printf("menu_stop: at rest after %d frames\n", t.frames + stopTestInputFrames);
        // (friction stops him: under a second; before, the world slid him on at his walking speed into a wall)
        check(t.frames + stopTestInputFrames <= 72, "he comes to rest under the menu within a second");
        t.frames = 0;
        runSetupCloseMenu(); // (closed as a page's own close does)
        next("closed");
        return;
    }
    if (!strcmp(phase, "closed"))
    {
        if (t.frames < stopTestWalkFrames)
        {
            next("closed");
            return;
        }
        check(key_dest == key_game, "the menu closed");
        Con_Printf("menu_stop: %.0f after the close\n", stopTestSpeed());
        check(stopTestSpeed() < 1.f && CL_MoveButtonsHeld() == 0, "nothing resumes on the close");
        t.tally.verdict(name);
    }
}

void qvr::menu::search_f()
{
    if (Cmd_Argc() < 2)
    {
        Con_Printf(
            "vr_menu_search [-filter all|cvars|tunables|gameplay] [-open] <text>: the VR menus' settings, actions and "
            "pages matching it, best first (-filter: the Search page's filter row set so, kept; a development "
            "build's; -open: the best opened, as Search's first result picked)\n");
        return;
    }
    buildSearchIndex();
    int arg = 1;
    if (!strcmp(Cmd_Argv(arg), "-filter") && Cmd_Argc() > arg + 1)
    {
        int f = -1;
        for (int i : searchFilters)
        {
            f = !q_strcasecmp(Cmd_Argv(arg + 1), searchFilterLabels[i]) ? i : f;
        }
        if (!q_strcasecmp(Cmd_Argv(arg + 1), "all"))
            f = SearchBoth;
        if (f < 0)
        {
            Con_Printf("vr_menu_search: %s\n", "choose a visible filter (All or Gameplay in release builds)");
            return;
        }
        searchSetFilter(f);
        const SearchLayout s = searchPageLayout();
        Con_Printf("vr_menu_search: filter %s; its buttons at", searchFilterLabels[search.filter]);
        for (int i : searchFilters)
        {
            Con_Printf(" %s %.0f %.0f", searchFilterLabels[i], (s.filterX0[i] + s.filterX1[i]) * 0.5f, s.filterYc);
        }
        Con_Printf("\n");
        arg += 2;
        if (Cmd_Argc() <= arg)
        {
            return;
        }
    }
    const bool open = !strcmp(Cmd_Argv(arg), "-open");
    arg += open ? 1 : 0;
    za::String text;
    for (; arg < Cmd_Argc(); arg++)
    {
        if (!text.empty())
        {
            text += ' ';
        }
        text += Cmd_Argv(arg);
    }
    search.query = text;
    runSearch();
    if (open)
    {
        if (!search.results.empty())
        {
            openResult(0);
        }
        Con_Printf("vr_menu_search -open \"%s\": %s (on %s)\n",
                   search.query.cStr(),
                   search.results.empty() ? "no result" : search.index[search.results[0].entry].label.cStr(),
                   menuShownName());
        return;
    }
    Con_Printf("vr_menu_search \"%s\"%s: %d results (of %d rows and pages)\n",
               search.query.cStr(),
               va(" (show %s)", searchFilterLabels[search.filter]),
               static_cast<int>(search.results.size()),
               static_cast<int>(search.index.size()));
    for (int r = 0; r < static_cast<int>(search.results.size()) && r < 15; r++)
    {
        const SearchEntry& e = search.index[search.results[r].entry];
        Con_Printf("%2d %.2f %s%s | %s%s%s%s%s\n",
                   r + 1,
                   search.results[r].score,
                   e.label.cStr(),
                   e.isPage ? " (page)" : "",
                   e.path.cStr(),
                   e.section.empty() ? "" : " > ",
                   e.section.cStr(),
                   search.results[r].byCvar ? va(": %s", e.lowCvar.cStr()) : "",
                   e.level > menuLevel() ? va(" (%s)", levelName(e.level)) : "");
    }
}

namespace
{

// What the page itself draws (contentLeft, contentRightBelow, contentLeftBelow without the content column).
[[nodiscard]] float pageContentLeft()
{
    if (m_state != m_vr)
    {
        return static_cast<float>(M_ContentLeft());
    }
    const auto build = PageRef::at(ui().page);
    if (build == pageSearch || build == pageMaps || build == pageConsole)
    {
        return 0.f; // (Search and the Map Library from x 12 at least; the console's page right of the buttons)
    }
    return static_cast<float>(q_min(pageRowsLeft(), (320 - 8 * helpColumns()) / 2));
}

[[nodiscard]] float pageContentRightBelow(float y);
[[nodiscard]] float pageContentLeftBelow(float y);

} // namespace

// The VR menu style's content column (menulayout3, his item 20): the corner's widgets keep clear of all of it, top to
// bottom, as of what the page draws in it (vr_menuui.cpp, menuui::contentColumn).
float qvr::menu::contentLeft()
{
    float       x0, x1, y0, y1;
    const float page = pageContentLeft();
    return menuui::contentColumn(x0, x1, y0, y1) ? za::fmin(x0, page) : page;
}

float qvr::menu::contentRightBelow(float y)
{
    float       x0, x1, y0, y1;
    const float page = pageContentRightBelow(y);
    return menuui::contentColumn(x0, x1, y0, y1) && y < y1 ? za::fmax(x1, page) : page;
}

float qvr::menu::contentLeftBelow(float y)
{
    float       x0, x1, y0, y1;
    const float page = pageContentLeftBelow(y);
    return menuui::contentColumn(x0, x1, y0, y1) && y < y1 ? za::fmin(x0, page) : page;
}

float qvr::menu::pageLeftBelow(float y)
{
    return pageContentLeftBelow(y);
}

namespace
{

float pageContentRightBelow(float y)
{
    if (m_state != m_vr)
    {
        return M_ContentRightBelow(y);
    }
    const auto   build = PageRef::at(ui().page);
    const Layout l     = layout();
    if (build == pageConsole || build == pageSearch || build == pageMaps)
    {
        return y < static_cast<float>(l.bottom) ? pageRight(build) : -1e9f; // (their keyboards and buttons down to the bottom)
    }
    // The rows down to the help's box (or the bottom), as far right as their scrollbar's box (scrollbarX + 12); the
    // help centred at its widest (helpColumns), its paging bar right of it (drawHelp).
    const za::Vector<Item>& list  = menuPages.built[ui().page];
    const bool              help  = hasHelp(list);
    float                   right = -1e9f;
    if (y < static_cast<float>(help ? l.helpTop - 4 : l.bottom - 8))
    {
        right = static_cast<float>(scrollbarSpot() + 12);
    }
    // The filter panel right of the scrollbar (vr_menu_filter.inc).
    if (const FilterLayout f = filterLayout(); f.shown && y >= f.top && y <= f.bottom)
    {
        right = za::fmax(right, f.x1);
    }
    if (help && y < static_cast<float>(l.helpTop + 8 * helpBoxLines()))
    {
        right = za::fmax(right, static_cast<float>((320 + 8 * helpColumns()) / 2 + 5));
    }
    return right;
}

float pageContentLeftBelow(float y)
{
    if (m_state != m_vr)
    {
        return M_ContentLeftBelow(y);
    }
    const auto   build = PageRef::at(ui().page);
    const Layout l     = layout();
    if (build == pageConsole || build == pageSearch || build == pageMaps)
    {
        return y < static_cast<float>(l.bottom) ? pageContentLeft() : 1e9f; // (down to the bottom)
    }
    // As contentRightBelow: the rows down to the help's box (or the bottom), the help under them.
    const za::Vector<Item>& list = menuPages.built[ui().page];
    const bool              help = hasHelp(list);
    float                   left = 1e9f;
    if (y < static_cast<float>(help ? l.helpTop - 4 : l.bottom - 8))
    {
        left = static_cast<float>(pageRowsLeft());
    }
    if (help && y < static_cast<float>(l.helpTop + 8 * helpBoxLines()))
    {
        left = za::fmin(left, static_cast<float>((320 - 8 * helpColumns()) / 2 - 5));
    }
    return left;
}

} // namespace

int qvr::menu::breadcrumbs(Crumb* out, int max)
{
    if (isWorldInstance(currentMenu))
    {
        return 0; // (a map's menu panel: its page's rows alone, no trail over them)
    }
    int        n   = 0;
    const auto add = [&](const char* label, int page, int state)
    {
        if (n < max)
        {
            out[n++] = {label, page, state};
        }
    };
    add("Main Menu", -1, m_main);
    switch (m_state)
    {
        case m_main:
            break;
        case m_singleplayer:
            break; // (mainmenusect: Single Player's and Multiplayer's rows are the main menu's sections: no crumb)
        case m_load:
            add("Load", -1, m_load);
            break;
        case m_save:
            add("Save", -1, m_save);
            break;
        case m_autosaves:
            add(M_Autosaves_Filterable() ? "Load Autosave" : "Death Options", -1, m_autosaves);
            break; // (the main menu's row: menunav4, his item 7)
        case m_skill:
            add("Difficulty", -1, m_skill);
            break;
        case m_maps:
            add(M_Maps_Picking() ? "Choose a Map" : "Play Custom Map", -1, m_maps); // (splitmenu3: a screen's map picker)
            break;
        case m_multiplayer:
            break;
        case m_setup:
            add("Setup", -1, m_setup);
            break;
        case m_lanconfig:
            add("Join or Host", -1, m_lanconfig);
            break;
        case m_gameoptions:
            add("Game Options", -1, m_gameoptions);
            break;
        case m_search:
        case m_slist:
            add("Servers", -1, m_state);
            break;
        case m_splitscreen:
            add("Splitscreen", -1, m_splitscreen);
            break;
        case m_keys:
            add(pages[PageMain].title, PageMain, m_vr);
            add("Key Setup", -1, m_keys);
            break;
        case m_bindsetup:
            add(pages[PageMain].title, PageMain, m_vr);
            add("Controller Bindings", -1, m_bindsetup);
            break;
        case m_vr:
            // Up the tree to its root (Options, Advanced Settings, the Map Library: the main menu's children, menunav4).
            if (ui().page >= 0 && ui().page < pageCount)
            {
                for (const int p : treeChain(ui().page, true))
                {
                    add(pageShownTitle(p), p, m_vr); // (without its parent's name: menunav4, his item 2)
                }
            }
            break;
        default:
            return 0; // (a dialog over a menu, the credits, Ironwail's own Options screens)
    }
    return n;
}

void qvr::menu::openCrumb(const Crumb& c)
{
    // (menunav4, his items 1 and 6: every crumb opens its page, Options from its pages too; one sound each time.)
    if (c.page >= 0 && c.page < pageCount)
    {
        openCrumbPage(c.page);
        return;
    }
    if (c.state != m_state)
    {
        if (c.state == m_main)
        {
            navReset(); // (as the main menu's own way in: the VR pages' Back stack started again)
        }
        menuui::openMenu(c.state);
        m_entersound = true; // (the menu's sound as it is drawn, once: not a second one over it)
    }
}

bool qvr::menu::developerLevel()
{
    return menuLevel() >= LevelDeveloper;
}

void qvr::menu::jumpToChecklist()
{
    const int target = pageIndex(pageChecklist);
    checklist::refresh(true);
    if (m_state == m_vr && ui().page == target)
    {
        qvr::menuui::uiSound(qvr::menuui::UiSound::Move);
        return;
    }
    openFromAnywhere(target);
}

void qvr::menu::jumpToSettings()
{
    if (m_state == m_vr && ui().page == PageMain)
    {
        qvr::menuui::uiSound(qvr::menuui::UiSound::Move);
        return;
    }
    openFromAnywhere(PageMain);
}

// (The VR pages' Back stack started again: the main menu is the top, its Back the game.)
void qvr::menu::jumpToMainMenu()
{
    if (m_state == m_main && key_dest == key_menu)
    {
        qvr::menuui::uiSound(qvr::menuui::UiSound::Move);
        return;
    }
    navReset();
    M_Menu_Main_f();
}

void qvr::menu::jumpToRagtool()
{
    const int target = pageIndex(pageRagtool);
    if (m_state == m_vr && key_dest == key_menu && ui().page == target)
    {
        qvr::menuui::uiSound(qvr::menuui::UiSound::Move);
        return;
    }
    openFromAnywhere(target);
}

void qvr::menu::jumpToArmourStudio()
{
    if (!armourStudioPage())
    {
        openFromAnywhere(pageIndex(pageArmourStudio));
    }
}

void qvr::menu::jumpToRelighting()
{
    const int target = pageIndex(pageGraphicsRelighting);
    if (menuLevel() < pages[target].level)
    {
        Cvar_SetValueQuick(&vr_menu_level, static_cast<float>(pages[target].level)); // (as the corner's Advanced Settings)
    }
    if (m_state == m_vr && ui().page == target)
    {
        qvr::menuui::uiSound(qvr::menuui::UiSound::Move);
        return;
    }
    openFromAnywhere(target); // (Back: where it was pressed)
}

void qvr::menu::jumpToRecording()
{
    const int target = pageIndex(pageRecording);
    if (m_state == m_vr && ui().page == target)
    {
        qvr::menuui::uiSound(qvr::menuui::UiSound::Move);
        return;
    }
    openFromAnywhere(target); // (Back: where it was pressed)
}

void qvr::menu::selectEnd(int dir)
{
    if (m_state == m_vr && ui().page == pageIndex(pageSearch))
    {
        // From the corner's buttons: the filter row's choice (a development build's), else the first result.
        search.focusFilter = search.filter;
        search.focusResult = -1;
        return;
    }
    if (m_state == m_vr && ui().page == pageIndex(pageConsole))
    {
        return; // (the console's line: typed with the floating keyboard)
    }
    if (m_state == m_vr && ui().page == pageIndex(pageMaps))
    {
        mapPage.focusResult = mapPage.results.empty() ? -1 : mapPage.resultScroll; // from the corner's buttons: the list
        mapPage.focusButton = mapPage.results.empty() ? 0 : -1;
        return;
    }
    if (m_state == m_vr)
    {
        const auto& list        = items(ui().page);
        ui().cursors[ui().page] = dir > 0 ? firstSelectable(list) : lastSelectable(list);
    }
}

void qvr::menu::reopen(int target)
{
    if (target < PageMain || target >= pageCount)
    {
        target = PageMain;
    }
    enterVrMenu();
    if (navTop() != target)
    {
        navReset(); // (its way back gone: up the tree)
        navPush(target);
    }
    showPage(target); // its cursor, scroll and way back as they were
}

bool qvr::menu::escapeLocal()
{
    if (colourPopShown())
    {
        return true; // (the colour pop-up's Cancel, on a VR page or Setup: vr_menu_colourpop.inc)
    }
    // (the filter panel's text too: Escape clears it first, vr_menu_filter.inc; a list menu's too, vr_menu_listfilter.inc)
    if (const int list = listFilterShownList(); m_state != m_vr && list >= 0)
    {
        return !listFilters[list].query.empty() && listFilterOn(listFilters[list]);
    }
    return m_state == m_vr && (ui().sliderGrab || ui().scrollGrab || dropDownItem() != nullptr ||
                               (filterPageKind(ui().page) && !filterPanel.query[ui().page].empty() && filterActive()));
}

bool qvr::menu::scroll(int rows)
{
    if (m_state != m_vr || ui().sliderGrab || ui().scrollGrab || colourPopShown())
    {
        return false; // (the colour pop-up: the stick navigates it, as the arrow keys)
    }
    if (ui().page == pageIndex(pageConsole))
    {
        consoleScroll(-rows); // (the stick down: newer)
        return true;
    }
    if (ui().page == pageIndex(pageMaps))
    {
        mapPage.resultScroll -= rows; // (the stick down: the next packages)
        mapsScrollTo(-1);
        return true;
    }
    if (dropDownItem())
    {
        // The stick moves the open list's highlight, the list scrolling with it.
        ui().dropDown.hover = CLAMP(0, ui().dropDown.hover + rows, ui().dropDown.count - 1);
        dropDownShowHover();
        return true;
    }
    const auto& list = items(ui().page);
    const int   most = maxScroll(list);
    if (most <= 0)
    {
        return false;
    }
    ui().scrolls[ui().page] = CLAMP(0, ui().scrolls[ui().page] + rows, most);
    keepCursorVisible();
    return true;
}

// vr_menu_quick_test (Debug > Tools; ROUND26.md, "menuquick"; his words 2026-11-30): the main menu's rows (Play
// Tutorial, Go to Hub, Advanced Settings; VR Calibration only with VR on), the corner's buttons (each label its page's
// title; Console only with VR on), and a long page's scrollbar (8 wide, inside its track, clear below the status box,
// lit hovered and dragged), a refused page's note under the breadcrumbs and smooth scrolling (menulayout4). Run it flat
// (-flatscreenmode) and in the headset. Phases (each queues the next): start, main, page, bar, hover, drag, smooth,
// slide, settled, instant. vr_menu_status and vr_menu_smooth_scroll are put back. Ends with its verdict line.
namespace
{
struct QuickMenuTest
{
    testkit::Tally tally;
    float          status{1.f}; // vr_menu_status before it
    float          smooth{1.f}; // vr_menu_smooth_scroll before it (menulayout4)
    int            scroll{0};   // the page's scroll before a wheel notch
};
QuickMenuTest quickMenuTest; // seat-shared: a console test's tally, run from one console
} // namespace

void qvr::menu::quickMenuTest_f()
{
    constexpr const char* name  = "menu_quick";
    QuickMenuTest&        t     = quickMenuTest;
    auto                  check = [&](bool ok, const char* what) { t.tally.check(ok, name, what); };
    const char*           phase = Cmd_Argc() > 1 ? Cmd_Argv(1) : "start";
    const bool            vr    = vrActive();
    // `next` queued after that many frames (a wait each).
    const auto afterFrames = [](int frames, const char* next)
    {
        char buf[512] = "";
        for (int i = 0; i < frames; i++)
        {
            q_strlcat(buf, "wait\n", sizeof(buf));
        }
        q_strlcat(buf, next, sizeof(buf));
        Cbuf_AddText(buf);
    };
    const auto finish = [&]
    {
        Key_Event(K_MOUSE1, false);
        Cvar_SetValueQuick(&vr_menu_status, t.status);
        Con_Printf("%s: %s\n", name, vr ? "in the headset" : "on a flat screen");
        t.tally.verdict(name);
    };
    if (!strcmp(phase, "start"))
    {
        t        = QuickMenuTest{};
        t.status = vr_menu_status.value;
        Cvar_SetValueQuick(&vr_menu_status, 1.f); // (the status box drawn: the scrollbar keeps clear of it)
        Cbuf_AddText("menu_main\nwait\nwait\nvr_menu_quick_test main\n");
        return;
    }
    if (!strcmp(phase, "main"))
    {
        check(key_dest == key_menu && m_state == m_main, "the main menu shown");
        bool calibration = false, tutorial = false, hub = false, advanced = false, old = false;
        for (int i = 0; i < 64; i++)
        {
            const char* label = M_Main_ShownRow(i);
            if (!label)
            {
                continue;
            }
            Con_Printf("%s: main menu row \"%s\"\n", name, label);
            calibration |= !strcmp(label, "VR Calibration");
            tutorial |= !strcmp(label, "Play Tutorial");
            hub |= !strcmp(label, "Go to Hub");
            advanced |= !strcmp(label, "Advanced Settings");
            old |= !strcmp(label, "VR Tutorial") || !strcmp(label, "VR Hub") || !strcmp(label, "Advanced VR") ||
                   !strcmp(label, "VR Settings"); // (menumerge: merged into Options)
        }
        check(calibration == vr, vr ? "VR Calibration shown in the headset" : "no VR Calibration on a flat screen");
        check(tutorial && hub && advanced && !old, "Play Tutorial, Go to Hub, Advanced Settings (none of the old names)");
        const char* console = menuui::toolShownLabel("console");
        check((console != nullptr) == vr, vr ? "the corner's Console in the headset" : "no corner Console on a flat screen");
        // Each corner button is named as the menu row that opens the same: the main menu's for VR Settings, Advanced
        // Options, Play Custom Map (Levels) and Download Maps (the Map Library); Graphics' Relighting row; Search's page.
        const auto mainRow = [](const char* label)
        {
            for (int i = 0; i < 64; i++)
            {
                if (const char* row = M_Main_ShownRow(i); row && label && !strcmp(row, label))
                {
                    return true;
                }
            }
            return false;
        };
        for (const char* tool : {"settings", "advanced", "levels", "maps"})
        {
            const char* label = menuui::toolShownLabel(tool);
            Con_Printf("%s: corner button %s \"%s\"\n", name, tool, label ? label : "(not shown)");
            check(mainRow(label), va("the corner's %s named as its main menu row", tool));
        }
        const char* relighting = menuui::toolShownLabel("relighting");
        check(relighting && !strcmp(va("Graphics - %s", relighting), pages[pageIndex(pageGraphicsRelighting)].title),
              "the corner's Relighting named as Graphics' row (its page's title less \"Graphics - \")");
        const char* search = menuui::toolShownLabel("search");
        check(search && !strcmp(search, pages[pageIndex(pageSearch)].title), "the corner's Search named as its page");
        Cbuf_AddText("menu_vr\nwait\nvr_menu_quick_test page\n");
        return;
    }
    if (!strcmp(phase, "page"))
    {
        openPage(pageIndex(pageLocomotionSettings)); // (a long page: its rows scroll)
        Cbuf_AddText("vr_mock_mouse 0 0\nwait\nwait\nvr_menu_quick_test bar\n");
        return;
    }
    const auto&              list = items(ui().page);
    int                      barY = 0, barHeight = 0;
    const bool               scrolls     = scrollbar(list, barY, barHeight);
    const Layout             l           = layout();
    const float              trackTop    = static_cast<float>(l.listTop),
                             trackBottom = static_cast<float>(l.listTop + 8 * trackRows(list));
    const menuui::ThumbDrawn thumb       = menuui::lastThumb();
    if (!strcmp(phase, "bar"))
    {
        check(m_state == m_vr && ui().page == pageIndex(pageLocomotionSettings) && scrolls,
              "Locomotion shown, its rows scroll");
        const float status = menuui::statusBottom(thumb.x1);
        Con_Printf("%s: thumb x %.1f-%.1f y %.1f-%.1f, track %.1f-%.1f, status box bottom %.1f, look %d\n",
                   name,
                   thumb.x0,
                   thumb.x1,
                   thumb.top,
                   thumb.bottom,
                   trackTop,
                   trackBottom,
                   status,
                   thumb.state);
        check(thumb.drawn && za::fabs(thumb.x1 - thumb.x0 - 8.f) < 0.01f, "the thumb drawn 8 wide");
        check(thumb.top >= trackTop - 0.01f && thumb.bottom <= trackBottom + 0.01f, "the thumb inside its track");
        check(thumb.top > status, "the thumb below the status box");
        if (float cx0, cx1, cy0, cy1; menuui::contentColumn(cx0, cx1, cy0, cy1))
        {
            // (menulayout4, his item 3: at the column's right edge, clear of the rows' values.)
            check(thumb.x1 <= cx1 - 2.f && thumb.x1 >= cx1 - 8.f && thumb.x0 > static_cast<float>(midPos + 188),
                  va("the thumb at the content column's right edge (x %.1f-%.1f, the column to %.1f)", thumb.x0, thumb.x1, cx1));
        }
        check(thumb.state == 0, "the thumb as it is with the mouse away");
        Cbuf_AddText(va("vr_mock_mouse %d %d\nwait\nwait\nvr_menu_quick_test hover\n",
                        ui().scrollbarX + 4,
                        static_cast<int>(trackTop) + barY + 4));
        return;
    }
    if (!strcmp(phase, "hover"))
    {
        check(thumb.state == 1, "the thumb lit with the mouse over the bar");
        Key_Event(K_MOUSE1, true); // (the bar taken: a drag)
        Cbuf_AddText("wait\nwait\nvr_menu_quick_test drag\n");
        return;
    }
    if (!strcmp(phase, "drag"))
    {
        check(ui().scrollGrab && thumb.state == 2, "the thumb lit brightest while the bar is dragged");
        // menulayout4: a page refused here (another panel shows it) said under the breadcrumb trail, the rows under it.
        const int    rowsBefore = layout().listTop;
        const int    keptPage = ui().refusedPage, keptBy = ui().refusedBy;
        const double keptTime = ui().refusedTime;
        ui().refusedPage      = pageIndex(pageSearch);
        ui().refusedBy        = 1;
        ui().refusedTime      = realtime;
        const Layout noted    = layout();
        const int    noteTop  = pageTitleTop(noted.top);
        ui().refusedPage      = keptPage;
        ui().refusedBy        = keptBy;
        ui().refusedTime      = keptTime;
        const float crumbs    = menuui::breadcrumbBottom();
        check((crumbs <= -1e8f || static_cast<float>(noteTop) >= crumbs) && noted.listTop >= noteTop + 8 &&
                  noted.listTop >= rowsBefore,
              va("the refused page's note under the trail (y %d, trail to %.1f), the rows under it (from %d, %d before)",
                 noteTop,
                 crumbs,
                 noted.listTop,
                 rowsBefore));
        // menulayout4 (his item 12): smooth scrolling, from the page's top.
        Key_Event(K_MOUSE1, false);
        t.smooth = vr_menu_smooth_scroll.value;
        Cvar_SetValueQuick(&vr_menu_smooth_scroll, 1.f);
        ui().scrolls[ui().page] = 0;
        ui().cursors[ui().page] = firstSelectable(list);
        Cbuf_AddText("vr_mock_mouse 0 0\n");
        afterFrames(40, "vr_menu_quick_test smooth\n");
        return;
    }
    // Smooth scrolling (scrollLag): at rest at the top; the wheel's notch: the rows drawn behind the scroll, sliding to
    // it within 40 frames (vr_menu_smooth_scroll_speed 24: about 0.25 s); off: at once.
    if (!strcmp(phase, "smooth"))
    {
        check(ui().scrolls[ui().page] == 0 && ui().scrollLag == 0.f, "smooth scrolling: at rest at the page's top");
        t.scroll               = ui().scrolls[ui().page];
        const int cursorBefore = ui().cursors[ui().page];
        (void)wheelScroll(list, 1);
        Con_Printf("%s: a wheel notch: scroll %d -> %d, the cursor %d -> %d\n",
                   name,
                   t.scroll,
                   ui().scrolls[ui().page],
                   cursorBefore,
                   ui().cursors[ui().page]);
        Cbuf_AddText("wait\nwait\nvr_menu_quick_test slide\n");
        return;
    }
    if (!strcmp(phase, "slide"))
    {
        Con_Printf("%s: scrolled %d -> %d (of %d, the cursor on %d), the rows %.1f behind\n",
                   name,
                   t.scroll,
                   ui().scrolls[ui().page],
                   maxScroll(list),
                   ui().cursors[ui().page],
                   ui().scrollLag);
        check(ui().scrolls[ui().page] > t.scroll && ui().scrollLag > 0.5f,
              "smooth scrolling: a wheel notch scrolls at once, the rows drawn sliding up behind it");
        afterFrames(40, "vr_menu_quick_test settled\n");
        return;
    }
    if (!strcmp(phase, "settled"))
    {
        Con_Printf("%s: settled at %d, the rows %.1f behind\n", name, ui().scrolls[ui().page], ui().scrollLag);
        check(ui().scrollLag == 0.f, "smooth scrolling: the rows where the scroll puts them within 40 frames");
        Cvar_SetValueQuick(&vr_menu_smooth_scroll, 0.f);
        t.scroll = ui().scrolls[ui().page];
        (void)wheelScroll(list, -1);
        Cbuf_AddText("wait\nwait\nvr_menu_quick_test instant\n");
        return;
    }
    if (!strcmp(phase, "instant"))
    {
        check(ui().scrolls[ui().page] < t.scroll && ui().scrollLag == 0.f, "smooth scrolling off: the rows jump at once");
        Cvar_SetValueQuick(&vr_menu_smooth_scroll, t.smooth);
        finish();
    }
}

// The start's question and VR Didn't Start (vr_startmode.cpp), on the player's own menu.
[[nodiscard]] static int startPage(bool failure)
{
    return failure ? pageIndex(pageStartFailure) : pageIndex(pageStartQuestion);
}

bool qvr::menu::startPageShown(bool failure)
{
    return key_dest == key_menu && m_state == m_vr && ui().page == startPage(failure);
}

void qvr::menu::openStartPage(bool failure)
{
    selectInstance(0);
    openFromAnywhere(startPage(failure));
}

bool qvr::menu::barePage()
{
    return startPageShown(false) || startPageShown(true);
}

const char* qvr::menu::startPageRowLabel()
{
    const auto& list = menuPages.built[ui().page];
    const int   row  = ui().cursors[ui().page];
    return row >= 0 && row < static_cast<int>(list.size()) && list[row].label ? list[row].label : "";
}

void qvr::menu::closeStartPage()
{
    if (startPageShown(false) || startPageShown(true))
    {
        navReset();
        IN_Activate();
        key_dest = key_game;
        m_state  = m_none;
    }
}
