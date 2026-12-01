#pragma once

// vr_textedit.hpp -- the one text-field editor (vr_textedit.h) for the VR menus' fields: a za::String field's caret and
// selection, its box drawn (the selection highlighted, the caret a bar) and hit by the mouse or the laser.

#include "vr_textedit.h"

#include "Zancle/String/String.hpp"

namespace qvr::textedit
{

// Where a field's text was last drawn (the mouse's hits): its letters from x, `size` wide, between top and bottom;
// `first` the first character shown, `visible` the columns.
struct Box
{
    float x{0.f}, top{0.f}, bottom{0.f}, size{8.f};
    int   first{0};
    int   visible{0};
    bool  shown{false};
};

// A za::String field: its caret (-1: the text's end) and the selection's anchor (-1: none), its box.
struct StringField
{
    int caret{-1};
    int anchor{-1};
    Box box;
};

// The field as a textedit_t over a scratch buffer (the text copied in; `maxLen` its longest text).
[[nodiscard]] textedit_t open(const za::String& s, StringField& f, int maxLen);
// The edit kept: the caret and selection; the text when it changed. True when the text changed.
bool close(za::String& s, StringField& f, const textedit_t& te, int result);

// A key for the field (the modifiers as the keyboard holds them): TEXTEDIT_IGNORED when the field leaves it to the
// page. `plainArrows`: Left and Right without Shift or Ctrl move the caret (else the page's: its rows).
int key(za::String& s, StringField& f, int maxLen, int key, bool plainArrows);
// A typed character.
int typeChar(za::String& s, StringField& f, int maxLen, int ch);

// A press (K_MOUSE1) at the menu's (x, y): true when it is on the field's box (its caret placed, a word or the text
// selected); the mouse's (or laser's) moves while it is held drag the selection.
bool mouseDown(za::String& s, StringField& f, int maxLen, float x, float y);
void mouseMove(za::String& s, StringField& f, int maxLen, float x);
// The same for a field kept in a char buffer (the console's line: Key_LineEdit).
bool mouseDownField(textedit_t& te, Box& box, float x, float y);
void mouseMoveField(textedit_t& te, const Box& box, float x);

// The field's text from (x, y) in `size` letters, no wider than `width`: the selection highlighted behind it, the caret
// a blinking bar (`caret`), scrolled to keep the caret shown (box.first kept from frame to frame).
void draw(const textedit_t& te, Box& box, float x, float y, float size, float width, bool caret = true);
void drawString(const za::String& s, StringField& f, float x, float y, float size, float width, bool caret = true);

} // namespace qvr::textedit
