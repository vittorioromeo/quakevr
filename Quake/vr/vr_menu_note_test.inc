// vr_menu_note_test.inc -- vr_menu_note_test (Debug > Tests; included by vr_menu.cpp; ROUND27.md, "menunotes"): the
// record icon a developer-level menu row grows just right of its label, and the voice note a click on it records.
//
// Driven from the console in phases, the way vr_menu_colour_test is: each phase re-enters through Cbuf, so the frame in
// between can run (the menu paints, the mock mouse lands, a recording gathers samples). start opens the main menu at
// the developer level with the test tone on; find picks a visible row whose icon hit-tests -- checking the icon goes
// inert at the standard level -- and presses the mouse on it; hold waits until the note has gathered a second (a fresh
// press started it and the button stays held, so nothing else stops it), then presses Enter; drain waits for the note's
// files to land and checks the .txt carries the screen and entry the click tagged and the .wav is a note of real
// length. Every exit puts the cvars start changed back, releases the mouse, and prints the tally. Ends on
// "vr_menu_note_test: N passed, M failed".
//
// Included at file scope in vr_menu.cpp: the bare menu_detail names (items, ui, layout, pages, rowTop, rowHeight,
// visibleRows, rowAt, noteIconSpot, noteIconAt, Item, LevelStandard, LevelDeveloper, pageCount) and testkit:: resolve
// through the usings vr_menu_internal.hpp sets up, as they do for the other menu tests.

namespace
{

struct MenuNoteTest
{
    testkit::Tally tally;
    // The cvars start changes, so the end puts them back exactly as they were.
    float      keptLevel{0.f};
    float      keptNotes{0.f};
    float      keptTone{0.f};
    int        step{0};       // 0 idle; 1 from start until the end
    int        tries{0};      // frames spent waiting for the menu to be on a page
    int        holdTries{0};  // frames spent waiting for the note to gather a second
    int        drainTries{0}; // frames spent waiting for the note's files to land
    int        row{-1};       // the row clicked
    float      xc{0.f};       // and its icon's spot
    float      yc{0.f};
    za::String pageTitle; // what the click tags the note with: the screen and the entry
    za::String itemLabel;
};

MenuNoteTest menuNoteTest; // seat-shared: a console test's state, run from one console at a time

constexpr const char* menuNoteTestName    = "vr_menu_note_test";
constexpr int         menuNoteOpenGiveUp  = 60;    // frames to wait for the menu to be on a page
constexpr int         menuNoteHoldGiveUp  = 3000;  // frames to wait for a second of note (about the frame rate's worth)
constexpr int         menuNoteDrainGiveUp = 3000;  // frames to wait for the note's files to land
constexpr double      menuNoteMinSeconds  = 0.8;   // the shortest note stop() keeps (vr_voicenotes.cpp's minSeconds)
constexpr int         menuNoteRate        = 16000; // the tone's sample rate (wantedRate)

bool noteCheck(bool ok, const char* what)
{
    const bool passed = menuNoteTest.tally.check(ok, menuNoteTestName, what);
    if (passed)
    {
        Con_Printf("%s: PASS %s\n", menuNoteTestName, what);
    }
    return passed;
}

// Puts back everything start changed and ends the run: the mouse release is harmless when nothing was held.
void menuNoteTestEnd()
{
    Cvar_SetValueQuick(&vr_menu_level, menuNoteTest.keptLevel);
    Cvar_SetValueQuick(&vr_notes, menuNoteTest.keptNotes);
    Cvar_SetValueQuick(&vr_test_note_tone, menuNoteTest.keptTone);
    Cbuf_AddText("vr_mock_mouse release\n"); // the start's press, still held until now
    menuNoteTest.step = 0;
    menuNoteTest.tally.verdict(menuNoteTestName);
}

// vr_voicenotes.cpp's fileExists and readFile, under names this translation unit has not used already (the other menu
// tests' helpers share its anonymous namespace).
[[nodiscard]] bool noteFileExists(const za::String& path, long* size = nullptr)
{
    FILE* f = fopen(path.cStr(), "rb");
    if (f == nullptr)
    {
        return false;
    }
    if (size != nullptr)
    {
        fseek(f, 0, SEEK_END);
        *size = ftell(f);
    }
    fclose(f);
    return true;
}

[[nodiscard]] za::String noteReadFile(const za::String& path)
{
    za::String text;
    FILE*      f = fopen(path.cStr(), "rb");
    if (f != nullptr)
    {
        char buffer[1024];
        for (size_t got; (got = fread(buffer, 1, sizeof(buffer), f)) > 0;)
        {
            text.append(za::StringView{buffer, got});
        }
        fclose(f);
    }
    return text;
}

} // namespace

void qvr::menu::menuNoteTest_f()
{
    MenuNoteTest& t     = menuNoteTest;
    const char*   phase = Cmd_Argc() > 1 ? Cmd_Argv(1) : "start";

    if (!strcmp(phase, "start"))
    {
        if (t.step != 0 || qvr::voicenotes::recordingNow())
        {
            Con_Printf("%s: already running, or a note is being recorded\n", menuNoteTestName);
            return;
        }
        if (cls.state != ca_connected || !cl.worldmodel)
        {
            Con_Printf("%s: needs a map\n", menuNoteTestName);
            testkit::verdict(menuNoteTestName, 0, 1);
            return;
        }
        t           = MenuNoteTest{};
        t.keptLevel = vr_menu_level.value;
        t.keptNotes = vr_notes.value;
        t.keptTone  = vr_test_note_tone.value;
        t.step      = 1;
        Cvar_SetValueQuick(&vr_menu_level, LevelDeveloper); // the icon is a developer-level thing
        Cvar_SetValueQuick(&vr_notes, 1.f);                 // (a note with Voice Notes off records nothing)
        Cvar_SetValueQuick(&vr_test_note_tone, 440.f);      // (the test tone: no microphone, and a fixed rate)
        Cbuf_AddText("menu_vr\nwait\nvr_menu_note_test find\n");
        return;
    }

    if (!strcmp(phase, "find"))
    {
        // (menu_vr opened the main menu a frame or two ago: wait for it to be on a page before its rows are read)
        if (!(key_dest == key_menu && ui().page >= 0 && ui().page < pageCount))
        {
            if (++t.tries >= menuNoteOpenGiveUp)
            {
                noteCheck(false, "the menu opened on a page");
                menuNoteTestEnd();
                return;
            }
            Cbuf_AddText("wait\nvr_menu_note_test find\n");
            return;
        }
        const auto& list  = items(ui().page);
        const int   first = ui().scrolls[ui().page];
        const int   last  = first + visibleRows(list);
        bool        found = false;
        for (int i = first; i < last && i < static_cast<int>(list.size()); i++)
        {
            const Item& item = list[i];
            if (item.kind == Item::Header || item.label == nullptr || rowHeight(list, i) <= 0)
            {
                continue; // (a section's title, a row without a label, or one folded away: not the one)
            }
            float xc = 0.f;
            float yc = 0.f;
            if (!noteIconSpot(item, layout().listTop + rowTop(list, first, i), xc, yc))
            {
                continue; // (this kind of row carries no icon)
            }
            if (rowAt(yc) != i)
            {
                continue; // (the spot does not map back to this row: borderline geometry, not the one)
            }
            t.row       = i;
            t.xc        = xc;
            t.yc        = yc;
            t.pageTitle = pages[ui().page].title;
            t.itemLabel = item.label;
            found       = true;
            break;
        }
        if (!noteCheck(found, "a note icon on a row of the page"))
        {
            menuNoteTestEnd();
            return;
        }
        noteCheck(noteIconAt(list, t.row, t.xc, t.yc), "the icon hit-tests at developer level");
        const float level = vr_menu_level.value;
        Cvar_SetValueQuick(&vr_menu_level, LevelStandard);
        const bool inert = !noteIconAt(list, t.row, t.xc, t.yc);
        Cvar_SetValueQuick(&vr_menu_level, level);
        noteCheck(inert, "no icon hit-tests at standard level");
        Cbuf_AddText(va("vr_mock_mouse %.2f %.2f\nwait\nvr_mock_mouse press\nwait\nvr_menu_note_test hold\n", t.xc, t.yc));
        return;
    }

    if (!strcmp(phase, "hold"))
    {
        if (qvr::voicenotes::noteRecordedSeconds() < 1.0)
        {
            if (++t.holdTries >= menuNoteHoldGiveUp)
            {
                noteCheck(false, "the click's recording gathered a second");
                menuNoteTestEnd();
                return;
            }
            Cbuf_AddText("wait\nvr_menu_note_test hold\n");
            return;
        }
        Cbuf_AddText("vr_mock_key enter\nwait\nvr_menu_note_test drain\n"); // Enter stops the note (VR_Menu_Key)
        return;
    }

    if (!strcmp(phase, "drain"))
    {
        if (qvr::voicenotes::recordingNow() || qvr::voicenotes::noteFilesPending() > 0)
        {
            if (++t.drainTries >= menuNoteDrainGiveUp)
            {
                noteCheck(false, "the note's files landed");
                menuNoteTestEnd();
                return;
            }
            Cbuf_AddText("wait\nvr_menu_note_test drain\n");
            return;
        }
        const za::String path = qvr::voicenotes::lastNoteBase(); // the note's base: notes/<map>_<stamp>
        if (path.empty())
        {
            noteCheck(false, "the note's files landed");
            menuNoteTestEnd();
            return;
        }
        const za::String text     = noteReadFile(path + ".txt");
        const za::String wantPage = va("menu: %s", t.pageTitle.cStr());
        noteCheck(text.contains(wantPage.cStr()), "the note's .txt tagged with the menu screen");
        const za::String wantItem = va("menu item: %s", t.itemLabel.cStr());
        noteCheck(text.contains(wantItem.cStr()), "the note's .txt tagged with the entry");
        long wav = 0;
        noteCheck(noteFileExists(path + ".wav", &wav) && wav > 44 + static_cast<long>(menuNoteMinSeconds * menuNoteRate * 2),
                  "the note's .wav is a note of real length");
        menuNoteTestEnd(); // the menu stays open, as the colour test leaves it
        return;
    }

    Con_Printf("%s: a menu row's note icon at developer level, and the note a click on it records\n", menuNoteTestName);
}
