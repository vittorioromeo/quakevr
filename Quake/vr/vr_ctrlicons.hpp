// vr_ctrlicons.hpp -- control icons in texts (ROUND26 "ctrlicons"; his VR note 2026-12-04: the calibration's and the
// tutorials' texts that name a control to press show the same icon the bindings page and the bindings reminder show,
// so it stays consistent and is a visual cue).
//
// A text names a control with "{btn:<id>}" just before its word ("pull the {btn:trigger}trigger"): drawn as that
// button's glyph on the controller in use (the headset panels' controller: bindpanel::headsetModel, vr_bindpanel_device
// forcing one; bindsetup::buttonGlyph, the same files gfx/vr/glyphs the Controller Bindings screen and the reminder
// show), iconColumns characters wide, and the word after it as written. Where it cannot be drawn (vr_ctrlicons 0, no VR
// controller: flat with the keyboard or a pad, an unknown name, a button the controller lacks, a renderer without
// icons) the token is dropped: the text alone, as before.
//
// Ids: trigger (the right hand's), trigger_l, trigger_r, grip, grip_l, grip_r, a, b (right), x, y (left), menu,
// click_l, click_r (a stick pressed), stick_l, stick_r, stick (a stick pushed: the drawn stick), stick_up, stick_down.
//
// Drawn by text3d (vr_text3d.cpp): the map boards' and the tip screens' CRT images (the tutorial's banners and tips),
// the overlay texts (VR Calibration's view texts: setup::drawViewText, Floor Calibration's panel, the pose recorder's).
// The rest show the text alone (plain): the plain world texts (vr_worldtext_crt 0), the gadget's hologram, centre
// prints (VR_ExpandMessageTokens).
//
// keycaps (his note 2026-12-05: keyboard keys "letters enclosed into a keyboard key" rather than in apostrophes; a
// mouse button its words and an icon of that button): "{cap:<label>}" is a keyboard key (msgtokens' {key:} gives it),
// its label drawn inside a keycap: a rounded border with a deeper lower edge round it, its room the label and a column
// each side (as wide as the quoted 'G' was: no text rewraps). Drawn by the boards' and tips' images (drawBoardImage)
// and centre prints (marked(): SCR_DrawCenterString, VR_DrawKeyCap2D); elsewhere the label alone (plain()). Not an
// icon: shown whatever vr_ctrlicons is. A mouse button is "{btn:mouse<n>}" (mouse1..mouse5, mousewheelup,
// mousewheeldown) before its words: the mouse's drawn glyph, that button dark, on any controller.
#pragma once

#include "Zancle/String/String.hpp"
#include "Zancle/String/StringView.hpp"

namespace qvr::ctrlicons
{

inline constexpr int iconColumns = 2; // an icon's room in a line (its picture, about a character's height, and a gap)
inline constexpr int maxIcons    = 48;
inline constexpr int maxCaps     = 48;
inline constexpr int maxCapLabel = 16; // a keycap's label's characters at most (Quake's key names: "KP_ENTER")

struct Icon
{
    int         line{0};   // in the shown text
    int         column{0}; // its first character's
    const void* pic{nullptr};
    bool        tall{false}; // keycaps: a mouse button's (drawn as tall as a keycap: its line given their room)
};
struct Cap
{
    int line{0};    // in the shown text
    int column{0};  // its room's first character's (a space, then the label, then a space)
    int columns{0}; // its room's
};
struct Shown
{
    za::String text; // the text with each shown icon's room as iconColumns spaces, each keycap's as " <label> ", the
                     // other tokens dropped
    Icon icons[maxIcons];
    int  count{0};
    Cap  caps[maxCaps];
    int  capCount{0};
};

// Whether `text` holds a token, {btn:} or {cap:} (nothing to do otherwise).
[[nodiscard]] bool has(za::StringView text);

// The {cap:<label>} token starting at `at` in `text`: its length (0: none there), its label into `label`.
[[nodiscard]] za::SizeT capAt(za::StringView text, za::SizeT at, char (&label)[maxCapLabel + 1]);

// `text` for the Quake font's centre print: each keycap as capStart, its label, capEnd (the same room: the marks drawn
// as the cap's sides, SCR_DrawCenterString); a mouse button's icon as iconMark and its code (its 2 columns: drawn as
// markedIcon(code), keycaps2), the other icons dropped.
inline constexpr char capStart = '\x01';
inline constexpr char capEnd   = '\x02';
inline constexpr char iconMark = '\x03';
void                  marked(za::StringView text, za::String& out);

// The icon a marked text's iconMark code names (nullptr: none, or vr_ctrlicons 0).
[[nodiscard]] const void* markedIcon(char code);

// `text` with marked()'s marks dropped (a centre print's text elsewhere: the gadget's hologram).
void unmarked(const char* text, za::String& out);

// A keycap's strokes over its room (`columns` characters from x, the line's top y; 8 units a character), filled by
// `fill(x, y, w, h, shade)` (shade 1: the border, below 1: the lower edge's depth).
struct CapRect
{
    float x, y, w, h, shade;
};
inline constexpr int capRectCount = 9;
void                 capRects(float x, float y, int columns, CapRect (&out)[capRectCount]);

// The token starting at `at` in `text`: its length (0: none there), and its id into `id` (up to idSize - 1 chars).
[[nodiscard]] za::SizeT tokenAt(za::StringView text, za::SizeT at, char* id = nullptr, za::SizeT idSize = 0);

// `id`'s glyph on the controller in use (nullptr: none, or vr_ctrlicons 0).
[[nodiscard]] const void* icon(const char* id);

// `text` as drawn with its icons (`icons` false: none, the text alone).
void layout(za::StringView text, Shown& out, bool icons = true);

// `text` with its tokens dropped (the renderers without icons).
void plain(za::StringView text, za::String& out);

// The columns `text` takes as layout draws it (a line: its width).
[[nodiscard]] za::SizeT width(za::StringView text);

// Changes whenever what icon() returns may (the controller, vr_ctrlicons): the images that hold icons drawn again.
[[nodiscard]] unsigned signature();

// Icons drawn so far (text3d counts them: vr_ctrlicons_test's report), by where.
struct Stats
{
    int overlay{0}; // the overlay texts' (VR Calibration's)
    int image{0};   // the boards' and tip screens' images
};
[[nodiscard]] Stats& stats();

// vr_ctrlicons_test (VR_ClientInit).
void init();

} // namespace qvr::ctrlicons
