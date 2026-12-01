/*
Copyright (C) 2020-2026 Vittorio Romeo and Quake VR contributors

This program is free software; you can redistribute it and/or
modify it under the terms of the GNU General Public License
as published by the Free Software Foundation; either version 2
of the License, or (at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.

See the GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with this program; if not, write to the Free Software
Foundation, Inc., 59 Temple Place - Suite 330, Boston, MA  02111-1307, USA.
*/

// vr_textedit.h -- the one text-field editor every text entry in the game uses (textedit, ROUND26): the console's
// line (the drop-down console and the VR Console page), chat (messagemode), the VR menus' Search, Map Library and
// filter boxes, Bind Setup's action search, the multiplayer Setup and LAN fields, and the floating keyboard's keys
// (sent through those fields). One set of rules, the usual modern ones:
//   Left/Right, Home/End move the caret; with Shift they extend the selection; Ctrl moves by word (Ctrl+Shift selects
//   by word); Backspace/Delete delete the selection, else a character (Ctrl: a word); typing or pasting replaces the
//   selection; Ctrl+A selects all; Ctrl+C/X/V copy, cut and paste (the system clipboard; also Ctrl+Insert,
//   Shift+Delete, Shift+Insert); Ctrl+Z undo, Ctrl+Y (or Ctrl+Shift+Z) redo; a click places the caret, Shift+click
//   extends, a double click selects a word, a triple click the whole text, a drag selects (flat mouse, VR laser).
// A field keeps its text in its own char buffer and the caret and anchor in ints of its own; a textedit_t wraps them
// for the call (C callers: console.c, keys.c, menu.c). Fields kept in a za::String go through a scratch buffer
// (vr_menu.hpp's menu::EditField).

#ifndef QVR_VR_TEXTEDIT_H
#define QVR_VR_TEXTEDIT_H

#ifdef __cplusplus
extern "C"
{
#endif

    typedef struct textedit_s
    {
        char* text;            // the field's characters, NUL-terminated
        int   cap;             // the buffer's size, the NUL's room included
        int   minpos;          // the first editable character (the console's ']' prompt: 1)
        int   maxlen;          // the longest text (0: cap - 1)
        int   caret;           // where typing goes
        int   anchor;          // the selection's other end (== caret, or < 0: no selection)
        int   overtype;        // typing replaces the character under the caret (the console's Insert toggle)
        int (*accept)(int ch); // a typed character as the field takes it (0: refused); NULL: printable ASCII
        const void* id;        // the field (its undo history, its mouse clicks); NULL: the buffer
    } textedit_t;

    // What a key or a character did: nothing (the caller's own keys), taken (the caret or the selection moved), or the
    // text changed (TEXTEDIT_CHANGED has the TEXTEDIT_HANDLED bit).
    enum
    {
        TEXTEDIT_IGNORED = 0,
        TEXTEDIT_HANDLED = 1,
        TEXTEDIT_CHANGED = 3
    };

    // A field around a buffer: its caret at the text's end, no selection.
    textedit_t TextEdit_Make(char* text, int cap, int minpos);

    // A key (keys.h) with these modifiers. Up/Down, Enter, Tab, Escape and the rest are left to the caller.
    int TextEdit_Key(textedit_t* te, int key, int shift, int ctrl);
    // The same with the modifiers as the keyboard holds them (Key_Seat: Shift, Ctrl, the Mac's Command as Ctrl).
    int TextEdit_KeyEvent(textedit_t* te, int key);
    // A typed character: the selection replaced by it (overtype: the character under the caret).
    int TextEdit_Char(textedit_t* te, int ch);
    // A string pasted or put in at the caret, replacing the selection (its first line; characters the field refuses
    // dropped).
    int TextEdit_Insert(textedit_t* te, const char* s);
    // The whole text replaced (the caret at its end, no selection), kept for undo.
    void TextEdit_Set(textedit_t* te, const char* s);
    // The caret and anchor inside the text (after the text changed elsewhere).
    void TextEdit_Clamp(textedit_t* te);
    // The selection, start < end; 0 when none.
    int  TextEdit_Selection(const textedit_t* te, int* start, int* end);
    void TextEdit_SelectAll(textedit_t* te);
    void TextEdit_DeleteSelection(textedit_t* te);

    // The mouse (and the VR laser, the menus' mouse): a press at character position `pos` (clicks counted here: 2 a
    // word, 3 the whole text; Shift extends), a drag while it is held, the release.
    void TextEdit_MouseDown(textedit_t* te, int pos, int shift);
    void TextEdit_MouseDrag(textedit_t* te, int pos);
    void TextEdit_MouseUp(void);
    int  TextEdit_MouseDragging(const textedit_t* te); // a drag under way in this field
    // The character position under x from a field's text drawn at x0 with `charw`-wide letters starting at `first`.
    int TextEdit_PosAt(const textedit_t* te, float x, float x0, float charw, int first);

    // The first character shown so that the caret shows in `visible` columns (a long text scrolled).
    int TextEdit_FirstShown(const textedit_t* te, int visible);
    // The selection's highlight behind characters drawn at (x, y) with `charw` x `charh` letters, `first` the first
    // shown and `visible` columns (Draw_FillEx: the 2D canvas the caller draws on).
    void TextEdit_DrawSelection(const textedit_t* te, int first, int visible, float x, float y, float charw, float charh, float alpha);

    // The undo history is one ring shared by every field, kept for the field last edited (another field's edit starts
    // it afresh).
    int TextEdit_Undo(textedit_t* te);
    int TextEdit_Redo(textedit_t* te);

    // vr_textedit_test's clipboard in place of the desktop's (on: copy and paste use a buffer of their own); its text.
    void        TextEdit_TestClipboard(int on);
    const char* TextEdit_TestClipboardText(void);

    void TextEdit_Init(void); // vr_textedit_test, vr_textedit_show (vr_textedit_test.cpp)

#ifdef __cplusplus
}
#endif

#endif
