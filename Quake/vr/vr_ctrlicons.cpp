#include "keys.h"
#include "q_defs.h"
#include "common.h"
#include "cmd.h"
#include "client.h"
#include "host.h"
// vr_ctrlicons.cpp -- control icons in texts: see vr_ctrlicons.hpp.

#include "vr_ctrlicons.hpp"

#include "cmd.h"
#include "console.h"
#include "draw.h"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strlen.hpp"
#include "Zancle/Base/Strncmp.hpp"
#include "cvars/vr_cvars_misc_c.hpp"
#include "vr_bindpanel.hpp"
#include "vr_bindsetup.hpp"
#include "vr_testkit.hpp"

namespace qvr::ctrlicons
{
namespace
{

constexpr za::StringView tokenStart{"{btn:"};
constexpr za::StringView capStartToken{"{cap:"};
constexpr za::SizeT      maxIdSize = 24;
// keycaps2: the icons a centre print keeps (marked(): iconMark, then '1' + the index), the mouse's buttons.
constexpr const char* markedIds[] = {"mouse1", "mouse2", "mouse3", "mouse4", "mouse5", "mousewheelup", "mousewheeldown"};

Stats drawnStats; // seat-shared: icons drawn so far (a count for the test's report)

} // namespace

bool has(za::StringView text)
{
    return text.find(tokenStart) != za::StringView::nPos || text.find(capStartToken) != za::StringView::nPos;
}

za::SizeT capAt(za::StringView text, za::SizeT at, char (&label)[maxCapLabel + 1])
{
    if (at >= text.size() || text[at] != '{' || !text.substrByPosLen(at).startsWith(capStartToken))
    {
        return 0;
    }
    // The label runs to the first '}' after its first character (the key '}' is "{cap:}}"), on one line.
    const za::SizeT from = at + capStartToken.size();
    za::SizeT       end  = from + 1;
    while (end < text.size() && end - from <= static_cast<za::SizeT>(maxCapLabel) && text[end] != '}' && text[end] != '\n')
    {
        end++;
    }
    if (from >= text.size() || text[from] == '\n' || end >= text.size() || text[end] != '}' ||
        end - from > static_cast<za::SizeT>(maxCapLabel))
    {
        return 0; // (not a token: shown as written)
    }
    for (za::SizeT i = from; i < end; i++)
    {
        label[i - from] = text[i];
    }
    label[end - from] = '\0';
    return end + 1 - at;
}

za::SizeT tokenAt(za::StringView text, za::SizeT at, char* id, za::SizeT idSize)
{
    if (at >= text.size() || text[at] != '{' || !text.substrByPosLen(at).startsWith(tokenStart))
    {
        return 0;
    }
    const za::SizeT from = at + tokenStart.size();
    za::SizeT       end  = from;
    while (end < text.size() && end - from < maxIdSize &&
           ((text[end] >= 'a' && text[end] <= 'z') || (text[end] >= '0' && text[end] <= '9') || text[end] == '_'))
    {
        end++;
    }
    if (end >= text.size() || text[end] != '}' || end == from)
    {
        return 0; // (not a token: shown as written)
    }
    if (id && idSize > 0)
    {
        const za::SizeT n = za::min(end - from, idSize - 1);
        for (za::SizeT i = 0; i < n; i++)
        {
            id[i] = text[from + i];
        }
        id[n] = '\0';
    }
    return end + 1 - at;
}

const void* icon(const char* id)
{
    if (vr_ctrlicons.value == 0.f)
    {
        return nullptr;
    }
    return bindsetup::buttonGlyph(bindpanel::headsetModel(), id);
}

void layout(za::StringView text, Shown& out, bool icons)
{
    out.text.clear();
    out.count    = 0;
    out.capCount = 0;
    int line     = 0;
    int column   = 0;
    for (za::SizeT i = 0; i < text.size();)
    {
        char label[maxCapLabel + 1];
        if (const za::SizeT c = capAt(text, i, label))
        {
            i += c;
            const int len = static_cast<int>(ZA_STRLEN(label));
            if (out.capCount < maxCaps)
            {
                out.caps[out.capCount++] = {.line = line, .column = column, .columns = len + 2};
            }
            out.text += ' ';
            out.text += label;
            out.text += ' ';
            column += len + 2;
            continue;
        }
        char            id[maxIdSize + 1];
        const za::SizeT n = tokenAt(text, i, id, sizeof(id));
        if (n == 0)
        {
            const char c = text[i++];
            out.text += c;
            column = c == '\n' ? 0 : column + 1;
            line += c == '\n' ? 1 : 0;
            continue;
        }
        i += n;
        const void* pic = icons && out.count < maxIcons ? icon(id) : nullptr;
        if (!pic)
        {
            continue; // (the text alone)
        }
        out.icons[out.count++] = {.line = line, .column = column, .pic = pic, .tall = !ZA_STRNCMP(id, "mouse", 5)};
        for (int k = 0; k < iconColumns; k++)
        {
            out.text += ' ';
        }
        column += iconColumns;
    }
}

void plain(za::StringView text, za::String& out)
{
    out.clear();
    for (za::SizeT i = 0; i < text.size();)
    {
        char label[maxCapLabel + 1];
        if (const za::SizeT c = capAt(text, i, label))
        {
            out += label; // (the label alone)
            i += c;
            continue;
        }
        const za::SizeT n = tokenAt(text, i);
        if (n == 0)
        {
            out += text[i++];
        }
        i += n;
    }
}

void marked(za::StringView text, za::String& out)
{
    out.clear();
    for (za::SizeT i = 0; i < text.size();)
    {
        char label[maxCapLabel + 1];
        if (const za::SizeT c = capAt(text, i, label))
        {
            out += capStart;
            out += label;
            out += capEnd;
            i += c;
            continue;
        }
        char            id[maxIdSize + 1];
        const za::SizeT n = tokenAt(text, i, id, sizeof(id));
        if (n == 0)
        {
            out += text[i++];
            continue;
        }
        i += n;
        // keycaps2: a mouse button's icon kept (iconMark and its code: the same 2 columns); a controller's dropped.
        for (za::SizeT k = 0; k < sizeof(markedIds) / sizeof(markedIds[0]); k++)
        {
            if (!ZA_STRCMP(id, markedIds[k]) && icon(id))
            {
                out += iconMark;
                out += static_cast<char>('1' + k);
            }
        }
    }
}

const void* markedIcon(char code)
{
    const int k = code - '1';
    return k >= 0 && k < static_cast<int>(sizeof(markedIds) / sizeof(markedIds[0])) ? icon(markedIds[k]) : nullptr;
}

void unmarked(const char* text, za::String& out)
{
    out.clear();
    for (; text && *text; text++)
    {
        if (*text == iconMark)
        {
            text += text[1] ? 1 : 0; // (its code too)
            continue;
        }
        if (*text != capStart && *text != capEnd)
        {
            out += *text;
        }
    }
}

void capRects(float x, float y, int columns, CapRect (&out)[capRectCount])
{
    // The border 3 units in from the room's ends, 2.75 over and under the line (the letters clear of it by about 1.75:
    // the boards give such a line that room), its corners cut (rounded), its lower edge deeper with a dim line over it
    // (raised).
    constexpr float t = 1.f, r = 1.f;
    const float     left = x + 3.f, right = x + 8.f * static_cast<float>(columns) - 3.f;
    const float     top = y - 2.75f, bottom = y + 10.75f;
    const float     w = right - left, h = bottom - top;
    out[0] = {left + r, top, w - 2.f * r, t, 0.5f};                       // top
    out[1] = {left + r, bottom - 1.5f * t, w - 2.f * r, 1.5f * t, 0.65f}; // the deep lower edge
    out[2] = {left, top + r, t, h - 2.f * r - t, 0.5f};                   // left
    out[3] = {right - t, top + r, t, h - 2.f * r - t, 0.5f};              // right
    out[4] = {left + t, bottom - 2.5f * t, w - 2.f * t, t, 0.25f};        // its shade over the edge
    out[5] = {left + t * 0.5f, top + t * 0.5f, t, t, 0.3f};               // the corners, softened
    out[6] = {right - t * 1.5f, top + t * 0.5f, t, t, 0.3f};
    out[7] = {left + t * 0.5f, bottom - t * 2.f, t, t, 0.4f};
    out[8] = {right - t * 1.5f, bottom - t * 2.f, t, t, 0.4f};
}

za::SizeT width(za::StringView text)
{
    za::SizeT w = 0;
    for (za::SizeT i = 0; i < text.size();)
    {
        char label[maxCapLabel + 1];
        if (const za::SizeT c = capAt(text, i, label))
        {
            w += ZA_STRLEN(label) + 2;
            i += c;
            continue;
        }
        char            id[maxIdSize + 1];
        const za::SizeT n = tokenAt(text, i, id, sizeof(id));
        if (n == 0)
        {
            i++;
            w++;
            continue;
        }
        i += n;
        w += icon(id) ? iconColumns : 0;
    }
    return w;
}

unsigned signature()
{
    return static_cast<unsigned>(bindpanel::headsetModel()) * 2u + (vr_ctrlicons.value != 0.f ? 1u : 0u);
}

Stats& stats()
{
    return drawnStats;
}

namespace
{

// ---------------------------------------------------------------------------------------------------------------------
// vr_ctrlicons_test [drawn]: the names' glyphs on two VR controller families (a Quest 3's and an Index's: the files the
// Controller Bindings screen shows), none on a pad or the keyboard; a text laid out with the controller in use (run it
// with vr_bindpanel_device quest3: an icon's room, its place, the word kept), the text alone with vr_ctrlicons 0, an
// unknown name and a broken token. `drawn`: also that icons were drawn so far, in an overlay text (VR Calibration's)
// and in a board's or a tip's image (the tutorial's). Ends "ctrlicons_test: N passed, M failed".

void checkGlyph(testkit::Tally& t, bindsetup::Model m, const char* id, const char* want)
{
    const char* name = "";
    const void* pic  = bindsetup::buttonGlyph(m, id, &name);
    const bool  ok   = want ? pic && !ZA_STRCMP(name, want) : !pic;
    t.check(ok);
    Con_Printf("ctrlicons: %s %s %s: \"%s\"%s (want %s)\n",
               ok ? "ok" : "FAIL",
               bindsetup::modelId(m),
               id,
               name,
               pic ? "" : " none",
               want ? want : "none");
}

void check(testkit::Tally& t, bool ok, const char* what)
{
    t.check(ok);
    Con_Printf("ctrlicons: %s %s\n", ok ? "ok" : "FAIL", what);
}

void test_f()
{
    testkit::Tally t;
    using bindsetup::Model;
    checkGlyph(t, Model::Quest3, "trigger_l", "quest_trigger_left");
    checkGlyph(t, Model::Quest3, "trigger", "quest_trigger_right");
    checkGlyph(t, Model::Quest3, "grip_r", "quest_grip_right");
    checkGlyph(t, Model::Quest3, "a", "quest_button_a");
    checkGlyph(t, Model::Quest3, "y", "quest_button_y");
    checkGlyph(t, Model::Quest3, "menu", "quest_button_menu");
    checkGlyph(t, Model::Quest3, "click_l", "quest_stick_l_press");
    checkGlyph(t, Model::Quest3, "stick_l", "drawn_stick");
    checkGlyph(t, Model::Index, "trigger_r", "index_rt");
    checkGlyph(t, Model::Index, "trigger_l", "index_lt");
    checkGlyph(t, Model::Index, "x", "index_button_a"); // (the left hand's first face button)
    checkGlyph(t, Model::Index, "grip", "drawn_grip");
    checkGlyph(t, Model::XboxOne, "a", nullptr); // (a pad: flat play's own bindings, the text alone)
    checkGlyph(t, Model::Keyboard, "trigger", nullptr);
    checkGlyph(t, Model::Quest3, "nosuchbutton", nullptr);

    const Model m = bindpanel::headsetModel();
    Con_Printf("ctrlicons: controller in use %s, vr_ctrlicons %g\n",
               bindsetup::modelId(m),
               static_cast<double>(vr_ctrlicons.value));
    Shown s;
    layout("Pull the {btn:trigger}trigger.\n{btn:grip}Grip: again", s);
    const bool vrModel = bindsetup::buttonGlyph(m, "trigger") != nullptr;
    if (vrModel && vr_ctrlicons.value != 0.f)
    {
        check(t, s.text == za::String{"Pull the   trigger.\n  Grip: again"}, va("the icons' room: \"%s\"", s.text.cStr()));
        check(t,
              s.count == 2 && s.icons[0].line == 0 && s.icons[0].column == 9 && s.icons[1].line == 1 &&
                  s.icons[1].column == 0,
              va("two icons, at line 0 column 9 and line 1 column 0 (%d)", s.count));
        check(t, width("Pull the {btn:trigger}trigger.") == 19, "the line's width counts the icon's room");
    }
    else
    {
        check(t, s.text == za::String{"Pull the trigger.\nGrip: again"} && s.count == 0, "no VR controller: the text alone");
    }
    const float was = vr_ctrlicons.value;
    Cvar_SetValueQuick(&vr_ctrlicons, 0.f);
    layout("Pull the {btn:trigger}trigger.", s);
    check(t, s.text == za::String{"Pull the trigger."} && s.count == 0, "vr_ctrlicons 0: the text alone");
    check(t, width("Pull the {btn:trigger}trigger.") == 17, "vr_ctrlicons 0: no room for it");
    Cvar_SetValueQuick(&vr_ctrlicons, was);
    layout("Press {btn:nosuchbutton}it and {btn:Trigger} {btn:trigger", s);
    check(t,
          s.text == za::String{"Press it and {btn:Trigger} {btn:trigger"},
          va("an unknown name dropped, broken tokens kept: \"%s\"", s.text.cStr()));
    za::String p;
    plain("Hold {btn:trigger_l}the trigger", p);
    check(t, p == za::String{"Hold the trigger"}, "plain: the tokens dropped");
    check(t, has("a {btn:a}A") && !has("a {key:+jump}"), "has: a {btn:} token, not a {key:}");

    // keycaps: a key's label in its cap's room (as wide as the quoted key was), the mouse's glyphs on any device.
    layout("Press {cap:G} or {cap:SPACE}.\n{cap:}}!", s);
    check(t,
          s.text == za::String{"Press  G  or  SPACE .\n } !"} && s.capCount == 3 && s.caps[0].column == 6 &&
              s.caps[0].columns == 3 && s.caps[1].column == 13 && s.caps[1].columns == 7 && s.caps[2].line == 1 &&
              s.caps[2].column == 0,
          va("keycaps laid out: \"%s\" (%d)", s.text.cStr(), s.capCount));
    check(t, width("Press {cap:SPACE}.") == 14, "keycaps: the line's width counts a cap's room");
    plain("Press {cap:G} to {btn:mouse4}Mouse 4", p);
    check(t, p == za::String{"Press G to Mouse 4"}, va("keycaps plain: the label alone \"%s\"", p.cStr()));
    marked("Hold {cap:SHIFT}{btn:trigger}", p);
    check(t, p == za::String{"Hold \x01SHIFT\x02"}, "keycaps marked: the centre print's marks, the icon dropped");
    za::String u;
    unmarked(p.cStr(), u);
    check(t, u == za::String{"Hold SHIFT"}, "keycaps unmarked: the hologram's text");
    // keycaps2: a mouse button's icon kept in a centre print (its mark and code), dropped for the hologram.
    marked("Fire: {btn:mouse1}Left Click", p);
    check(t,
          vr_ctrlicons.value == 0.f || p == za::String{"Fire: \x03"
                                                       "1Left Click"},
          va("keycaps2 marked: the mouse's icon kept \"%s\"", p.cStr()));
    check(t, vr_ctrlicons.value == 0.f || markedIcon('1') != nullptr, "keycaps2: the marked icon's picture");
    unmarked(p.cStr(), u);
    check(t, u == za::String{"Fire: Left Click"}, "keycaps2 unmarked: the icon's mark dropped");
    layout("{cap:} {cap:TOOLONGKEYNAME_XXXXX} {cap:A", s);
    check(t, s.capCount == 0, va("keycaps: broken tokens kept as written \"%s\"", s.text.cStr()));
    checkGlyph(t, Model::Keyboard, "mouse1", "drawn_mouse_left");
    checkGlyph(t, Model::Quest3, "mouse4", "drawn_mouse_m4");
    checkGlyph(t, Model::XboxOne, "mousewheeldown", "drawn_mouse_wheeldown");
    checkGlyph(t, Model::Keyboard, "mouse9", nullptr);
    check(t, !ZA_STRCMP(bindsetup::mouseGlyphId(K_MOUSE5), "mouse5") && !bindsetup::mouseGlyphId('g'), "mouse ids by key");

    if (Cmd_Argc() > 1 && !ZA_STRCMP(Cmd_Argv(1), "drawn"))
    {
        Con_Printf("ctrlicons: drawn so far: overlay %d, images %d\n", drawnStats.overlay, drawnStats.image);
        check(t, drawnStats.overlay > 0, "icons drawn in an overlay text (VR Calibration's)");
        check(t, drawnStats.image > 0, "icons drawn in a board's or a tip's image (the tutorial's)");
    }
    testkit::verdict("ctrlicons_test", t.passed, t.failed);
}

} // namespace

void init()
{
    Cmd_AddCommand("vr_ctrlicons_test", test_f);
}

} // namespace qvr::ctrlicons

// keycaps: a centre print's keycap (SCR_DrawCenterString: its marked room, `columns` characters from x on the line at
// y, the canvas's 8 units a character), in the Quake font's light grey, `alpha` as the text.
extern "C" void VR_DrawKeyCap2D(float x, float y, int columns, float alpha)
{
    qvr::ctrlicons::CapRect r[qvr::ctrlicons::capRectCount];
    qvr::ctrlicons::capRects(x, y, columns, r);
    for (const qvr::ctrlicons::CapRect& c : r)
    {
        constexpr float rgb[3] = {0.78f, 0.76f, 0.7f}; // (2D: no glow; the Quake font's grey)
        Draw_FillEx(c.x, c.y, c.w, c.h, rgb, alpha * za::min(1.f, c.shade * 1.6f));
    }
}

// keycaps2: a centre print's marked icon (SCR_DrawCenterString: iconMark and `code` at x, the line at y, 2 characters'
// room): the icon 1.4 characters square, centred on its line; `alpha` as the text.
extern "C" void VR_DrawMarkedIcon2D(float x, float y, char code, float alpha)
{
    if (const void* pic = qvr::ctrlicons::markedIcon(code))
    {
        constexpr float side = 8.f * 1.4f;
        Draw_SubPic(x + 0.4f,
                    y - (side - 8.f) * 0.5f,
                    side,
                    side,
                    static_cast<qpic_t*>(const_cast<void*>(pic)),
                    0.f,
                    0.f,
                    1.f,
                    1.f,
                    nullptr,
                    alpha);
    }
}
