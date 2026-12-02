// vr_textedit_test.cpp -- the one text-field editor's tests (vr_textedit.h):
//   vr_textedit_test        each rule of the core on a field of its own (the caret, the selection, words, deleting,
//                           replacing, Ctrl+A/C/X/V/Z/Y, the console's prompt, a field's filter and length, overtype,
//                           the mouse's clicks and drags), then the game's fields typed into as the desk keyboard and
//                           the floating keyboard type: the console's line, Search's box, the keyboard's keys on Search
//                           (Shift latched + arrows). Its own clipboard (the desktop's untouched). Ends with
//                           "vr_textedit_test: N passed, M failed".
//   vr_textedit_show <console|search>   that field with "hello world" typed and "world" selected (review screenshots).

#include "keys_seat.h"

#include "common.h"
#include "cmd.h"
#include "console.h"
#include "keys.h"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/String/String.hpp"
#include "Zancle/String/StringView.hpp"
#include "vr_textedit.h"
#include "vr_menu.hpp"
#include "vr_testkit.hpp"
#include "vr_vkeyboard.hpp"


namespace
{

qvr::testkit::Tally tally; // seat-shared: one test

void check(bool ok, const char* what)
{
    if (tally.check(ok, "vr_textedit_test", what))
    {
        Con_DPrintf("vr_textedit_test: PASS %s\n", what);
    }
}

// The field under test, its expected text, caret and selection (-1, -1: none).
void expect(const textedit_t& te, const char* text, int caret, int selA, int selB, const char* what)
{
    int a = -1, b = -1;
    TextEdit_Selection(&te, &a, &b);
    const bool ok = !ZA_STRCMP(te.text, text) && te.caret == caret && a == selA && b == selB;
    check(ok,
          va("%s: \"%s\" caret %d sel %d-%d (want \"%s\" %d %d-%d)", what, te.text, te.caret, a, b, text, caret, selA, selB));
}

void typeAll(textedit_t& te, const char* s)
{
    for (; *s; s++)
    {
        TextEdit_Char(&te, *s);
    }
}

int digitsOnly(int ch)
{
    return ch >= '0' && ch <= '9' ? ch : 0;
}

void coreRules()
{
    char       buf[64] = "";
    textedit_t te      = TextEdit_Make(buf, sizeof(buf), 0);
    typeAll(te, "hello world");
    expect(te, "hello world", 11, -1, -1, "typing");
    TextEdit_Key(&te, K_LEFTARROW, 0, 0);
    expect(te, "hello world", 10, -1, -1, "Left");
    TextEdit_Key(&te, K_HOME, 0, 0);
    expect(te, "hello world", 0, -1, -1, "Home");
    TextEdit_Key(&te, K_END, 0, 0);
    expect(te, "hello world", 11, -1, -1, "End");
    TextEdit_Key(&te, K_LEFTARROW, 1, 0);
    TextEdit_Key(&te, K_LEFTARROW, 1, 0);
    TextEdit_Key(&te, K_LEFTARROW, 1, 0);
    expect(te, "hello world", 8, 8, 11, "Shift+Left selects characters");
    TextEdit_Char(&te, 'X');
    expect(te, "hello woX", 9, -1, -1, "typing replaces the selection");
    TextEdit_Key(&te, K_LEFTARROW, 0, 1);
    expect(te, "hello woX", 6, -1, -1, "Ctrl+Left: a word back");
    TextEdit_Key(&te, K_LEFTARROW, 0, 1);
    expect(te, "hello woX", 0, -1, -1, "Ctrl+Left again: the first word");
    TextEdit_Key(&te, K_RIGHTARROW, 0, 1);
    expect(te, "hello woX", 6, -1, -1, "Ctrl+Right: the next word");
    TextEdit_Key(&te, K_HOME, 0, 0);
    TextEdit_Key(&te, K_RIGHTARROW, 1, 1);
    expect(te, "hello woX", 6, 0, 6, "Ctrl+Shift+Right selects a word");
    TextEdit_Key(&te, K_BACKSPACE, 0, 0);
    expect(te, "woX", 0, -1, -1, "Backspace deletes the selection");

    TextEdit_Set(&te, "foo bar baz");
    expect(te, "foo bar baz", 11, -1, -1, "set");
    TextEdit_Key(&te, K_BACKSPACE, 0, 1);
    expect(te, "foo bar ", 8, -1, -1, "Ctrl+Backspace deletes a word");
    TextEdit_Key(&te, K_HOME, 0, 0);
    TextEdit_Key(&te, K_DEL, 0, 1);
    expect(te, "bar ", 0, -1, -1, "Ctrl+Delete deletes a word");
    TextEdit_Key(&te, K_DEL, 0, 0);
    expect(te, "ar ", 0, -1, -1, "Delete: a character");
    TextEdit_Key(&te, K_BACKSPACE, 0, 0);
    expect(te, "ar ", 0, -1, -1, "Backspace at the start: nothing");
    TextEdit_Key(&te, K_END, 0, 0);
    TextEdit_Key(&te, K_BACKSPACE, 0, 0);
    expect(te, "ar", 2, -1, -1, "Backspace: a character");

    TextEdit_Set(&te, "abc def");
    TextEdit_Key(&te, 'a', 0, 1);
    expect(te, "abc def", 7, 0, 7, "Ctrl+A selects all");
    TextEdit_Key(&te, K_LEFTARROW, 0, 0);
    expect(te, "abc def", 0, -1, -1, "Left with a selection: its start");
    TextEdit_Key(&te, K_END, 1, 0);
    TextEdit_Key(&te, K_RIGHTARROW, 0, 0);
    expect(te, "abc def", 7, -1, -1, "Right with a selection: its end");
    TextEdit_Set(&te, "abc def");
    TextEdit_Key(&te, K_HOME, 0, 0);
    TextEdit_Key(&te, K_RIGHTARROW, 0, 0);
    TextEdit_Key(&te, K_RIGHTARROW, 0, 0);
    TextEdit_Key(&te, K_RIGHTARROW, 0, 0);
    TextEdit_Key(&te, K_END, 1, 0);
    expect(te, "abc def", 7, 3, 7, "Shift+End");
    TextEdit_Key(&te, K_HOME, 1, 0);
    expect(te, "abc def", 0, 0, 3, "Shift+Home (from the same anchor)");

    // Copy, cut and paste (the test's own clipboard).
    TextEdit_TestClipboard(1);
    TextEdit_Set(&te, "abc");
    TextEdit_Key(&te, 'a', 0, 1);
    TextEdit_Key(&te, 'c', 0, 1);
    check(!ZA_STRCMP(TextEdit_TestClipboardText(), "abc"), "Ctrl+C copies the selection");
    TextEdit_Key(&te, K_END, 0, 0);
    TextEdit_Key(&te, 'v', 0, 1);
    expect(te, "abcabc", 6, -1, -1, "Ctrl+V pastes at the caret");
    TextEdit_Key(&te, K_LEFTARROW, 1, 0);
    TextEdit_Key(&te, K_LEFTARROW, 1, 0);
    TextEdit_Key(&te, 'x', 0, 1);
    expect(te, "abca", 4, -1, -1, "Ctrl+X cuts");
    check(!ZA_STRCMP(TextEdit_TestClipboardText(), "bc"), "Ctrl+X: the cut text on the clipboard");
    TextEdit_Key(&te, K_HOME, 1, 0);
    TextEdit_Key(&te, K_INS, 1, 0);
    expect(te, "bc", 2, -1, -1, "Shift+Insert pastes over the selection");
    TextEdit_TestClipboard(0);

    // Undo and redo: typing merged into one step.
    TextEdit_Set(&te, "");
    typeAll(te, "abc");
    TextEdit_Key(&te, 'z', 0, 1);
    expect(te, "", 0, -1, -1, "Ctrl+Z undoes the typing");
    TextEdit_Key(&te, 'y', 0, 1);
    expect(te, "abc", 3, -1, -1, "Ctrl+Y redoes it");
    TextEdit_Key(&te, K_BACKSPACE, 0, 1);
    expect(te, "", 0, -1, -1, "Ctrl+Backspace: the word");
    TextEdit_Key(&te, 'z', 0, 1);
    expect(te, "abc", 3, -1, -1, "Ctrl+Z undoes the delete");
    TextEdit_Key(&te, 'z', 1, 1);
    expect(te, "", 0, -1, -1, "Ctrl+Shift+Z redoes it");

    // The console's prompt: never edited, never selected.
    char       line[32] = "]abc";
    textedit_t con      = TextEdit_Make(line, sizeof(line), 1);
    TextEdit_Key(&con, K_HOME, 0, 0);
    expect(con, "]abc", 1, -1, -1, "the prompt: Home stops after it");
    TextEdit_Key(&con, K_BACKSPACE, 0, 0);
    expect(con, "]abc", 1, -1, -1, "the prompt: Backspace keeps it");
    TextEdit_Key(&con, 'a', 0, 1);
    expect(con, "]abc", 4, 1, 4, "the prompt: Ctrl+A selects after it");
    TextEdit_Key(&con, K_BACKSPACE, 0, 0);
    expect(con, "]", 1, -1, -1, "the prompt: the selection deleted, the prompt kept");

    // A field's filter (the LAN port's digits) and length; overtype.
    char       port[8] = "";
    textedit_t num     = TextEdit_Make(port, sizeof(port), 0);
    num.accept         = digitsOnly;
    num.maxlen         = 5;
    typeAll(num, "12a3456789");
    expect(num, "12345", 5, -1, -1, "a filter and a length");
    num.overtype = 1;
    TextEdit_Key(&num, K_HOME, 0, 0);
    TextEdit_Char(&num, '9');
    expect(num, "92345", 1, -1, -1, "overtype");

    // The mouse: a click, a drag, a double click (a word), a triple click (all), Shift+click.
    TextEdit_Set(&te, "one two three");
    TextEdit_MouseDown(&te, 2, 0);
    TextEdit_MouseUp();
    expect(te, "one two three", 2, -1, -1, "a click places the caret");
    TextEdit_MouseDown(&te, 5, 0);
    TextEdit_MouseDrag(&te, 10);
    TextEdit_MouseUp();
    expect(te, "one two three", 10, 5, 10, "a drag selects");
    TextEdit_MouseDown(&te, 6, 0);
    TextEdit_MouseUp();
    TextEdit_MouseDown(&te, 6, 0);
    TextEdit_MouseUp();
    expect(te, "one two three", 7, 4, 7, "a double click selects the word");
    TextEdit_MouseDown(&te, 6, 0);
    TextEdit_MouseUp();
    expect(te, "one two three", 13, 0, 13, "a triple click selects all");
    TextEdit_MouseDown(&te, 1, 0);
    TextEdit_MouseUp();
    TextEdit_MouseDown(&te, 9, 1);
    TextEdit_MouseUp();
    expect(te, "one two three", 9, 1, 9, "Shift+click extends");
    check(TextEdit_PosAt(&te, 8.f * 3.4f + 2.f, 2.f, 8.f, 0) == 3 && TextEdit_PosAt(&te, 8.f * 3.6f + 2.f, 2.f, 8.f, 0) == 4,
          "a click's character: the nearest gap");
}

// ---------------------------------------------------------------------------------------------------------------------
// The game's fields, typed into as the keyboards type
// ---------------------------------------------------------------------------------------------------------------------

void tap(int key)
{
    Key_Event(key, true);
    Key_Event(key, false);
}

void chord(int mod1, int mod2, int key)
{
    Key_Event(mod1, true);
    if (mod2)
    {
        Key_Event(mod2, true);
    }
    tap(key);
    if (mod2)
    {
        Key_Event(mod2, false);
    }
    Key_Event(mod1, false);
}

void typeEvents(const char* s)
{
    for (; *s; s++)
    {
        Char_Event(*s);
    }
}

void expectField(qvr::menu::TextField field, const char* text, int caret, int anchor, const char* what)
{
    const za::String got = qvr::menu::fieldText(field);
    int              c = 0, a = 0;
    qvr::menu::fieldCaret(field, c, a);
    check(got == za::StringView{text} && c == caret && a == anchor,
          va("%s: \"%s\" caret %d anchor %d (want \"%s\" %d %d)", what, got.cStr(), c, a, text, caret, anchor));
}

void consoleField()
{
    if (key_dest != key_console)
    {
        Con_ToggleConsole_f();
    }
    check(key_dest == key_console, "the console is down");
    using qvr::menu::TextField;
    typeEvents("echo hello world");
    expectField(TextField::Console, "echo hello world", 16, -1, "console: typed");
    chord(K_CTRL, K_SHIFT, K_LEFTARROW);
    expectField(TextField::Console, "echo hello world", 11, 16, "console: Ctrl+Shift+Left selects a word");
    typeEvents("there");
    expectField(TextField::Console, "echo hello there", 16, -1, "console: typing replaces it");
    chord(K_SHIFT, 0, K_HOME);
    expectField(TextField::Console, "echo hello there", 0, 16, "console: Shift+Home");
    tap(K_RIGHTARROW);
    chord(K_CTRL, 0, K_BACKSPACE);
    expectField(TextField::Console, "echo hello ", 11, -1, "console: Right ends the selection, Ctrl+Backspace a word");
    chord(K_CTRL, 0, 'z');
    expectField(TextField::Console, "echo hello there", 16, -1, "console: Ctrl+Z");
    chord(K_CTRL, 0, 'a');
    tap(K_DEL);
    expectField(TextField::Console, "", 0, -1, "console: Ctrl+A, Delete");
    Con_ToggleConsole_f();
}

void searchField()
{
    using qvr::menu::TextField;
    qvr::menu::openSearch();
    qvr::menu::setFieldText(TextField::Search, "");
    check(qvr::menu::textField() == TextField::Search, "Search is open");
    typeEvents("god mode");
    expectField(TextField::Search, "god mode", 8, -1, "Search: typed");
    tap(K_LEFTARROW);
    tap(K_LEFTARROW);
    expectField(TextField::Search, "god mode", 6, -1, "Search: Left moves the caret");
    chord(K_SHIFT, 0, K_HOME);
    expectField(TextField::Search, "god mode", 0, 6, "Search: Shift+Home selects");
    typeEvents("x");
    expectField(TextField::Search, "xde", 1, -1, "Search: typing replaces the selection");
    chord(K_CTRL, 0, K_DEL);
    expectField(TextField::Search, "x", 1, -1, "Search: Ctrl+Delete");

    // The floating keyboard's keys, through the same editor: Shift latched + its arrows select.
    qvr::menu::setFieldText(TextField::Search, "");
    qvr::vkeyboard::pressNamed("a");
    qvr::vkeyboard::pressNamed("b");
    qvr::vkeyboard::pressNamed("c");
    expectField(TextField::Search, "abc", 3, -1, "keyboard: typed");
    qvr::vkeyboard::pressNamed("Shift");
    qvr::vkeyboard::pressNamed("<-");
    qvr::vkeyboard::pressNamed("<-");
    expectField(TextField::Search, "abc", 1, 3, "keyboard: Shift latched + <- selects");
    check(qvr::vkeyboard::shiftLatched(), "keyboard: Shift stays latched for the arrows");
    qvr::vkeyboard::pressNamed("Bksp");
    expectField(TextField::Search, "a", 1, -1, "keyboard: Bksp deletes the selection");
    qvr::vkeyboard::pressNamed("Shift");
    qvr::vkeyboard::pressNamed("->");
    expectField(TextField::Search, "a", 1, -1, "keyboard: -> at the end");

    // The console's key opens the console from Search, its character never typed into the box (his note 12).
    if (!Key_IsConsoleToggle('`'))
    {
        Cbuf_AddText("bind \"`\" toggleconsole\n");
        Cbuf_Execute();
    }
    qvr::menu::setFieldText(TextField::Search, "ab");
    Key_Event('`', true);
    Char_Event('`'); // (the character the system sends after the key)
    Key_Event('`', false);
    Cbuf_Execute();
    check(key_dest == key_console, "the console key opens the console from Search");
    expectField(TextField::Search, "ab", 2, -1, "the console key: nothing typed into Search's box");
    Char_Event('z');
    check(!ZA_STRCMP(key_lines[edit_line], "]z"), va("the next letter goes to the console (\"%s\")", key_lines[edit_line]));
    Con_ToggleConsole_f();
    qvr::menu::setFieldText(TextField::Search, "");
}

void texteditTestTest_f()
{
    tally.reset();
    coreRules();
    consoleField();
    searchField();
    tally.verdict("vr_textedit_test");
}

// vr_textedit_show <console|search>: "hello world" typed into that field, "world" selected (review screenshots).
void show_f()
{
    const bool console = Cmd_Argc() >= 2 && !q_strcasecmp(Cmd_Argv(1), "console");
    if (console)
    {
        if (key_dest != key_console)
        {
            Con_ToggleConsole_f();
        }
        qvr::menu::setFieldText(qvr::menu::TextField::Console, "echo hello world");
    }
    else
    {
        qvr::menu::openSearch();
        qvr::menu::setFieldText(qvr::menu::TextField::Search, "hello world");
    }
    chord(K_CTRL, K_SHIFT, K_LEFTARROW);
}

} // namespace

extern "C" void TextEdit_Init(void)
{
    Cmd_AddCommand("vr_textedit_test", texteditTestTest_f);
    Cmd_AddCommand("vr_textedit_show", show_f);
}
