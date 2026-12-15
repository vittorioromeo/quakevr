// vr_textedit.cpp -- the one text-field editor (vr_textedit.h): the rules every text entry follows, the shared undo
// history and mouse clicks, the selection's highlight.

#include "vr_textedit.hpp"
#include "q_types.h"

#include "q_stdinc.h"
#include "arch_def.h" // PLATFORM_OSX / PLATFORM_MAC (the paste key)
#include "strl_fn.h"
#include "zone.h"
#include "platform.h"
#include "draw.h"
#include "keys.h"
#include "host.h"
#include "Zancle/Base/Memcpy.hpp"
#include "Zancle/Base/Memmove.hpp"
#include "Zancle/Base/Strlen.hpp"
#include "Zancle/String/String.hpp"
#include "vr_textedit.h"

#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"


#include "SDL_clipboard.h"

namespace
{

constexpr int    undoDepth       = 32;         // the edits kept
constexpr int    undoText        = MAXCMDLINE; // a snapshot's room (the longest field: the console's line)
constexpr double doubleClickTime = 0.4;        // seconds between a double (or triple) click's presses

enum class EditKind
{
    Other,
    Typing,
    Backspace,
    Delete
};

struct Snapshot
{
    char text[undoText];
    int  caret;
    int  anchor;
};

// The undo and redo stacks of the field last edited (`owner`), consecutive typing (or deleting) merged into one step.
struct History
{
    const void* owner{nullptr};
    Snapshot    undo[undoDepth]{};
    int         undoCount{0};
    Snapshot    redo[undoDepth]{};
    int         redoCount{0};
    EditKind    lastKind{EditKind::Other};
    int         lastCaret{-1};
};
History history; // seat-shared: one keyboard

// The mouse's press in a field: its clicks counted for a double or triple click, a drag while held.
struct Mouse
{
    const void* owner{nullptr};
    double      time{-1.0};
    int         pos{0};
    int         clicks{0};
    bool        down{false};
};
Mouse mouse; // seat-shared: one mouse

// vr_textedit_test's own clipboard: the tests never touch the desktop's (his copied text kept).
struct TestClipboard
{
    bool on{false};
    char text[undoText]{};
};
TestClipboard testClipboard; // seat-shared: one test

[[nodiscard]] const void* fieldId(const textedit_t* te)
{
    return te->id ? te->id : te->text;
}

[[nodiscard]] int length(const textedit_t* te)
{
    return static_cast<int>(ZA_STRLEN(te->text));
}

[[nodiscard]] int limit(const textedit_t* te)
{
    return te->maxlen > 0 ? za::min(te->maxlen, te->cap - 1) : te->cap - 1;
}

// A word's letters: letters and digits (a coloured letter as its plain one); the rest (spaces, '_', punctuation)
// separate words, as the console's Ctrl+arrows always did.
[[nodiscard]] bool wordChar(char c)
{
    const int u = static_cast<unsigned char>(c) & 127;
    return (u >= 'a' && u <= 'z') || (u >= 'A' && u <= 'Z') || (u >= '0' && u <= '9');
}

[[nodiscard]] int wordLeft(const textedit_t* te, int pos)
{
    while (pos > te->minpos && !wordChar(te->text[pos - 1]))
    {
        pos--;
    }
    while (pos > te->minpos && wordChar(te->text[pos - 1]))
    {
        pos--;
    }
    return pos;
}

[[nodiscard]] int wordRight(const textedit_t* te, int pos)
{
    const int len = length(te);
    while (pos < len && wordChar(te->text[pos]))
    {
        pos++;
    }
    while (pos < len && !wordChar(te->text[pos]))
    {
        pos++;
    }
    return pos;
}

[[nodiscard]] int accepted(const textedit_t* te, int ch)
{
    if (te->accept)
    {
        return te->accept(ch);
    }
    return ch >= 32 && ch < 127 ? ch : 0;
}

void save(const textedit_t* te, Snapshot& s)
{
    q_strlcpy(s.text, te->text, sizeof(s.text));
    s.caret  = te->caret;
    s.anchor = te->anchor;
}

void restore(textedit_t* te, const Snapshot& s)
{
    q_strlcpy(te->text, s.text, static_cast<size_t>(te->cap));
    te->caret  = s.caret;
    te->anchor = s.anchor;
    TextEdit_Clamp(te);
}

void push(Snapshot* stack, int& count, const textedit_t* te)
{
    if (count == undoDepth)
    {
        ZA_MEMMOVE(stack, stack + 1, sizeof(Snapshot) * (undoDepth - 1));
        count--;
    }
    save(te, stack[count++]);
}

// An edit about to happen: the text before it kept for undo (consecutive typing at the caret one step).
void noteEdit(const textedit_t* te, EditKind kind)
{
    if (te->cap > undoText)
    {
        return; // (no field is longer than the console's line)
    }
    if (history.owner != fieldId(te))
    {
        history       = History{};
        history.owner = fieldId(te);
    }
    const bool merge = kind != EditKind::Other && kind == history.lastKind && te->caret == history.lastCaret &&
                       !TextEdit_Selection(te, nullptr, nullptr) && history.undoCount > 0;
    if (!merge)
    {
        push(history.undo, history.undoCount, te);
    }
    history.redoCount = 0;
    history.lastKind  = kind;
}

// After the edit: where the caret ended (the next typing merges if it goes on from there).
void edited(const textedit_t* te)
{
    history.lastCaret = te->caret;
}

void removeRange(textedit_t* te, int a, int b)
{
    const int len = length(te);
    ZA_MEMMOVE(te->text + a, te->text + b, static_cast<size_t>(len - b + 1));
    te->caret  = a;
    te->anchor = -1;
}

// `n` characters (already accepted) in place of the selection; false when nothing changed.
bool replaceSelection(textedit_t* te, const char* s, int n, EditKind kind)
{
    int        a = te->caret, b = te->caret;
    const bool sel = TextEdit_Selection(te, &a, &b) != 0;
    const int  len = length(te);
    n              = za::min(n, limit(te) - (len - (b - a)));
    if (n <= 0 && !sel)
    {
        return false;
    }
    noteEdit(te, sel ? EditKind::Other : kind);
    n = za::max(n, 0);
    ZA_MEMMOVE(te->text + a + n, te->text + b, static_cast<size_t>(len - b + 1));
    ZA_MEMCPY(te->text + a, s, static_cast<size_t>(n));
    te->caret  = a + n;
    te->anchor = -1;
    edited(te);
    return true;
}

// The selection to the system clipboard (a coloured letter as its plain one).
void copySelection(const textedit_t* te)
{
    int a, b;
    if (!TextEdit_Selection(te, &a, &b))
    {
        return;
    }
    char text[undoText];
    int  n = 0;
    for (int i = a; i < b && n < undoText - 1; i++)
    {
        text[n++] = static_cast<char>(static_cast<unsigned char>(te->text[i]) & 127);
    }
    text[n] = '\0';
    if (testClipboard.on)
    {
        q_strlcpy(testClipboard.text, text, sizeof(testClipboard.text));
        return;
    }
    SDL_SetClipboardText(text);
}

int paste(textedit_t* te)
{
    if (testClipboard.on)
    {
        return TextEdit_Insert(te, testClipboard.text);
    }
    char* clip = PL_GetClipboardData();
    if (!clip)
    {
        return TEXTEDIT_HANDLED;
    }
    const int r = TextEdit_Insert(te, clip);
    Z_Free(clip);
    return r;
}

// The caret moved to `pos`: the selection extended (Shift) or dropped.
int moveTo(textedit_t* te, int pos, int shift)
{
    if (shift)
    {
        if (te->anchor < 0)
        {
            te->anchor = te->caret;
        }
    }
    else
    {
        te->anchor = -1;
    }
    te->caret        = pos;
    history.lastKind = EditKind::Other;
    return TEXTEDIT_HANDLED;
}

} // namespace

extern "C"
{

    textedit_t TextEdit_Make(char* text, int cap, int minpos)
    {
        textedit_t te{};
        te.text   = text;
        te.cap    = cap;
        te.minpos = minpos;
        te.caret  = static_cast<int>(ZA_STRLEN(text));
        te.anchor = -1;
        TextEdit_Clamp(&te);
        return te;
    }

    void TextEdit_Clamp(textedit_t* te)
    {
        const int len = length(te);
        te->minpos    = za::clamp(te->minpos, 0, len);
        te->caret     = za::clamp(te->caret, te->minpos, len);
        if (te->anchor >= 0)
        {
            te->anchor = za::clamp(te->anchor, te->minpos, len);
        }
    }

    int TextEdit_Selection(const textedit_t* te, int* start, int* end)
    {
        if (te->anchor < 0 || te->anchor == te->caret)
        {
            return 0;
        }
        if (start)
        {
            *start = za::min(te->anchor, te->caret);
        }
        if (end)
        {
            *end = za::max(te->anchor, te->caret);
        }
        return 1;
    }

    void TextEdit_SelectAll(textedit_t* te)
    {
        te->anchor = te->minpos;
        te->caret  = length(te);
    }

    void TextEdit_DeleteSelection(textedit_t* te)
    {
        int a, b;
        if (TextEdit_Selection(te, &a, &b))
        {
            noteEdit(te, EditKind::Other);
            removeRange(te, a, b);
            edited(te);
        }
    }

    int TextEdit_Char(textedit_t* te, int ch)
    {
        TextEdit_Clamp(te);
        ch = accepted(te, ch);
        if (!ch)
        {
            return TEXTEDIT_IGNORED;
        }
        const char c = static_cast<char>(ch);
        if (te->overtype && !TextEdit_Selection(te, nullptr, nullptr) && te->caret < length(te))
        {
            noteEdit(te, EditKind::Typing);
            te->text[te->caret++] = c;
            te->anchor            = -1;
            edited(te);
            return TEXTEDIT_CHANGED;
        }
        return replaceSelection(te, &c, 1, EditKind::Typing) ? TEXTEDIT_CHANGED : TEXTEDIT_HANDLED;
    }

    int TextEdit_Insert(textedit_t* te, const char* s)
    {
        TextEdit_Clamp(te);
        char buf[undoText];
        int  n = 0;
        for (; *s && *s != '\n' && *s != '\r' && n < undoText - 1; s++)
        {
            const int ch = accepted(te, static_cast<unsigned char>(*s) == '\t' ? ' ' : static_cast<unsigned char>(*s));
            if (ch)
            {
                buf[n++] = static_cast<char>(ch);
            }
        }
        return replaceSelection(te, buf, n, EditKind::Other) ? TEXTEDIT_CHANGED : TEXTEDIT_HANDLED;
    }

    void TextEdit_Set(textedit_t* te, const char* s)
    {
        noteEdit(te, EditKind::Other);
        q_strlcpy(te->text + te->minpos, s, static_cast<size_t>(limit(te) - te->minpos + 1));
        te->caret  = length(te);
        te->anchor = -1;
        edited(te);
    }

    int TextEdit_Undo(textedit_t* te)
    {
        if (history.owner != fieldId(te) || history.undoCount == 0)
        {
            return TEXTEDIT_HANDLED;
        }
        push(history.redo, history.redoCount, te);
        restore(te, history.undo[--history.undoCount]);
        history.lastKind = EditKind::Other;
        return TEXTEDIT_CHANGED;
    }

    int TextEdit_Redo(textedit_t* te)
    {
        if (history.owner != fieldId(te) || history.redoCount == 0)
        {
            return TEXTEDIT_HANDLED;
        }
        push(history.undo, history.undoCount, te);
        restore(te, history.redo[--history.redoCount]);
        history.lastKind = EditKind::Other;
        return TEXTEDIT_CHANGED;
    }

    int TextEdit_Key(textedit_t* te, int key, int shift, int ctrl)
    {
        TextEdit_Clamp(te);
        const int  len = length(te);
        int        a = te->caret, b = te->caret;
        const bool sel = TextEdit_Selection(te, &a, &b) != 0;
        switch (key)
        {
            case K_LEFTARROW:
                if (sel && !shift && !ctrl)
                {
                    return moveTo(te, a, 0);
                }
                return moveTo(te, ctrl ? wordLeft(te, te->caret) : za::max(te->minpos, te->caret - 1), shift);
            case K_RIGHTARROW:
                if (sel && !shift && !ctrl)
                {
                    return moveTo(te, b, 0);
                }
                return moveTo(te, ctrl ? wordRight(te, te->caret) : za::min(len, te->caret + 1), shift);
            case K_HOME:
                return moveTo(te, te->minpos, shift);
            case K_END:
                return moveTo(te, len, shift);
            case K_BACKSPACE:
                if (sel)
                {
                    TextEdit_DeleteSelection(te);
                    return TEXTEDIT_CHANGED;
                }
                if (te->caret > te->minpos)
                {
                    const int from = ctrl ? wordLeft(te, te->caret) : te->caret - 1;
                    noteEdit(te, ctrl ? EditKind::Other : EditKind::Backspace);
                    removeRange(te, from, te->caret);
                    edited(te);
                    return TEXTEDIT_CHANGED;
                }
                return TEXTEDIT_HANDLED;
            case K_DEL:
                if (sel && shift && !ctrl)
                {
                    copySelection(te); // (Shift+Delete: cut)
                }
                if (sel)
                {
                    TextEdit_DeleteSelection(te);
                    return TEXTEDIT_CHANGED;
                }
                if (te->caret < len)
                {
                    const int to = ctrl ? wordRight(te, te->caret) : te->caret + 1;
                    noteEdit(te, ctrl ? EditKind::Other : EditKind::Delete);
                    removeRange(te, te->caret, to);
                    edited(te);
                    return TEXTEDIT_CHANGED;
                }
                return TEXTEDIT_HANDLED;
            case K_INS:
                if (ctrl && !shift)
                {
                    copySelection(te);
                    return TEXTEDIT_HANDLED;
                }
                if (shift && !ctrl)
                {
                    return paste(te);
                }
                return TEXTEDIT_IGNORED; // (the console's Insert: overtype on or off)
            default:
                break;
        }
        if (!ctrl)
        {
            return TEXTEDIT_IGNORED;
        }
        switch (key)
        {
            case 'a':
            case 'A':
                TextEdit_SelectAll(te);
                return TEXTEDIT_HANDLED;
            case 'c':
            case 'C':
                if (!sel)
                {
                    return TEXTEDIT_IGNORED; // (the console's Ctrl+C: its text's selection copied, else the line dropped)
                }
                copySelection(te);
                return TEXTEDIT_HANDLED;
            case 'x':
            case 'X':
                if (!sel)
                {
                    return TEXTEDIT_HANDLED;
                }
                copySelection(te);
                TextEdit_DeleteSelection(te);
                return TEXTEDIT_CHANGED;
            case 'v':
            case 'V':
                return paste(te);
            case 'z':
            case 'Z':
                return shift ? TextEdit_Redo(te) : TextEdit_Undo(te);
            case 'y':
            case 'Y':
                return TextEdit_Redo(te);
            default:
                return TEXTEDIT_IGNORED;
        }
    }

    int TextEdit_KeyEvent(textedit_t* te, int key)
    {
        const qboolean* down = Key_Seat()->down;
        int             ctrl = down[K_CTRL];
#if defined(PLATFORM_OSX) || defined(PLATFORM_MAC)
        ctrl = ctrl || down[K_COMMAND];
#endif
        return TextEdit_Key(te, key, down[K_SHIFT], ctrl);
    }

    void TextEdit_MouseDown(textedit_t* te, int pos, int shift)
    {
        TextEdit_Clamp(te);
        const int len    = length(te);
        pos              = za::clamp(pos, te->minpos, len);
        const bool again = mouse.owner == fieldId(te) && realtime - mouse.time < doubleClickTime && mouse.pos == pos &&
                           !shift;
        mouse.clicks     = again ? za::min(mouse.clicks + 1, 3) : 1;
        mouse.owner      = fieldId(te);
        mouse.time       = realtime;
        mouse.pos        = pos;
        mouse.down       = true;
        history.lastKind = EditKind::Other;
        if (mouse.clicks == 1)
        {
            if (shift && te->anchor < 0)
            {
                te->anchor = te->caret;
            }
            else if (!shift)
            {
                te->anchor = pos;
            }
            te->caret = pos;
            return;
        }
        if (mouse.clicks == 3)
        {
            TextEdit_SelectAll(te);
            return;
        }
        // A double click: the word under it (between words: the gap's one character).
        int a = pos, b = pos;
        while (a > te->minpos && wordChar(te->text[a - 1]))
        {
            a--;
        }
        while (b < len && wordChar(te->text[b]))
        {
            b++;
        }
        if (a == b)
        {
            b = za::min(len, pos + 1);
        }
        te->anchor = a;
        te->caret  = b;
    }

    void TextEdit_MouseDrag(textedit_t* te, int pos)
    {
        if (!mouse.down || mouse.owner != fieldId(te) || mouse.clicks != 1)
        {
            return;
        }
        TextEdit_Clamp(te);
        if (te->anchor < 0)
        {
            te->anchor = te->caret;
        }
        te->caret = za::clamp(pos, te->minpos, length(te));
    }

    void TextEdit_MouseUp(void)
    {
        mouse.down = false;
    }

    void TextEdit_TestClipboard(int on)
    {
        testClipboard    = TestClipboard{};
        testClipboard.on = on != 0;
    }

    const char* TextEdit_TestClipboardText(void)
    {
        return testClipboard.text;
    }

    int TextEdit_MouseDragging(const textedit_t* te)
    {
        return mouse.down && mouse.owner == fieldId(te);
    }

    int TextEdit_PosAt(const textedit_t* te, float x, float x0, float charw, int first)
    {
        const int col = static_cast<int>((x - x0) / charw + 0.5f + 1000.f) - 1000;
        return za::clamp(first + col, te->minpos, length(te));
    }

    int TextEdit_FirstShown(const textedit_t* te, int visible)
    {
        return za::clamp(te->caret - visible + 1, 0, za::max(length(te), 0));
    }

    void TextEdit_DrawSelection(const textedit_t* te, int first, int visible, float x, float y, float charw, float charh, float alpha)
    {
        int a, b;
        if (!TextEdit_Selection(te, &a, &b))
        {
            return;
        }
        a = za::max(a, first);
        b = za::min(b, first + visible);
        if (b <= a)
        {
            return;
        }
        static constexpr float rgb[3] = {0.25f, 0.5f, 1.f}; // (the desktop's selection blue)
        Draw_FillEx(x + charw * static_cast<float>(a - first), y, charw * static_cast<float>(b - a), charh, rgb, alpha);
    }

} // extern "C"

// ---------------------------------------------------------------------------------------------------------------------
// The VR menus' fields (vr_textedit.hpp)
// ---------------------------------------------------------------------------------------------------------------------

namespace
{

char stringScratch[MAXCMDLINE]; // seat-shared: one field edited at a time (a za::String field's text while edited)

[[nodiscard]] bool textKeyHeld(int k)
{
    return Key_Seat()->down[k] != 0;
}

[[nodiscard]] bool inBox(const qvr::textedit::Box& box, float x, float y)
{
    return box.shown && y >= box.top && y <= box.bottom && x >= box.x - box.size &&
           x <= box.x + box.size * static_cast<float>(box.visible + 1);
}

} // namespace

namespace qvr::textedit
{

textedit_t open(const za::String& s, StringField& f, int maxLen)
{
    q_strlcpy(stringScratch, s.cStr(), sizeof(stringScratch));
    textedit_t te = TextEdit_Make(stringScratch, static_cast<int>(sizeof(stringScratch)), 0);
    te.maxlen     = maxLen;
    te.id         = &f;
    if (f.caret >= 0)
    {
        te.caret  = f.caret;
        te.anchor = f.anchor;
        TextEdit_Clamp(&te);
    }
    return te;
}

bool close(za::String& s, StringField& f, const textedit_t& te, int result)
{
    f.caret  = te.caret;
    f.anchor = TextEdit_Selection(&te, nullptr, nullptr) ? te.anchor : -1;
    if (result != TEXTEDIT_IGNORED)
    {
        key_blinktime = realtime; // (the caret shown while it moves)
    }
    if (result != TEXTEDIT_CHANGED)
    {
        return false;
    }
    s = za::String{stringScratch};
    return true;
}

int key(za::String& s, StringField& f, int maxLen, int k, bool plainArrows)
{
    if (!plainArrows && (k == K_LEFTARROW || k == K_RIGHTARROW) && !textKeyHeld(K_SHIFT) && !textKeyHeld(K_CTRL))
    {
        return TEXTEDIT_IGNORED;
    }
    textedit_t te = open(s, f, maxLen);
    const int  r  = TextEdit_KeyEvent(&te, k);
    close(s, f, te, r);
    return r;
}

int typeChar(za::String& s, StringField& f, int maxLen, int ch)
{
    textedit_t te = open(s, f, maxLen);
    const int  r  = TextEdit_Char(&te, ch);
    close(s, f, te, r);
    return r;
}

bool mouseDownField(textedit_t& te, Box& box, float x, float y)
{
    if (!inBox(box, x, y))
    {
        return false;
    }
    TextEdit_MouseDown(&te, TextEdit_PosAt(&te, x, box.x, box.size, box.first), textKeyHeld(K_SHIFT));
    return true;
}

void mouseMoveField(textedit_t& te, const Box& box, float x)
{
    if (!textKeyHeld(K_MOUSE1))
    {
        TextEdit_MouseUp();
        return;
    }
    if (TextEdit_MouseDragging(&te))
    {
        TextEdit_MouseDrag(&te, TextEdit_PosAt(&te, x, box.x, box.size, box.first));
    }
}

bool mouseDown(za::String& s, StringField& f, int maxLen, float x, float y)
{
    textedit_t te  = open(s, f, maxLen);
    const bool hit = mouseDownField(te, f.box, x, y);
    close(s, f, te, TEXTEDIT_HANDLED);
    return hit;
}

void mouseMove(za::String& s, StringField& f, int maxLen, float x)
{
    textedit_t te = open(s, f, maxLen);
    mouseMoveField(te, f.box, x);
    close(s, f, te, TEXTEDIT_HANDLED);
}

void draw(const textedit_t& te, Box& box, float x, float y, float size, float width, bool caret)
{
    const int len     = static_cast<int>(ZA_STRLEN(te.text));
    const int visible = za::max(static_cast<int>(width / size) - 1, 1);
    // Scrolled only as far as the caret needs (a long text: its end in view while typing at the end).
    int first = za::clamp(box.first, 0, za::max(len - visible + 1, 0));
    if (te.caret < first)
    {
        first = te.caret;
    }
    else if (te.caret > first + visible - 1)
    {
        first = te.caret - visible + 1;
    }
    box = Box{x, y - size * 0.5f, y + size * 1.5f, size, first, visible, true};
    TextEdit_DrawSelection(&te, first, visible, x, y - size * 0.125f, size, size * 1.25f, 0.6f);
    for (int i = first; i < len && i < first + visible; i++)
    {
        // NOLINTNEXTLINE(clang-analyzer-security.ArrayBound): first is 0..len (caret >= 0)
        Draw_CharacterEx(x + size * static_cast<float>(i - first), y, size, size, static_cast<unsigned char>(te.text[i]));
    }
    if (caret && static_cast<int>((realtime - key_blinktime) * 2.0) % 2 == 0)
    {
        static constexpr float white[3] = {1.f, 1.f, 1.f};
        Draw_FillEx(x + size * static_cast<float>(te.caret - first) - size * 0.0625f,
                    y - size * 0.125f,
                    za::max(size * 0.125f, 1.f),
                    size * 1.25f,
                    white,
                    0.9f);
    }
}

void drawString(const za::String& s, StringField& f, float x, float y, float size, float width, bool caret)
{
    za::String copy = s;
    textedit_t te   = open(copy, f, 0);
    draw(te, f.box, x, y, size, width, caret);
}

} // namespace qvr::textedit
