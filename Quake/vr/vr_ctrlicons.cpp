// vr_ctrlicons.cpp -- control icons in texts: see vr_ctrlicons.hpp.

#include "quakedef.h"
#include "vr_ctrlicons.hpp"

#include "cmd.h"
#include "console.h"
#include "Zancle/Base/Strcmp.hpp"
#include "cvars/vr_cvars_misc_c.hpp"
#include "vr_bindpanel.hpp"
#include "vr_bindsetup.hpp"
#include "vr_testkit.hpp"

namespace qvr::ctrlicons
{
namespace
{

constexpr za::StringView tokenStart{"{btn:"};
constexpr za::SizeT      maxIdSize = 24;

Stats drawnStats; // seat-shared: icons drawn so far (a count for the test's report)

} // namespace

bool has(za::StringView text)
{
    return text.find(tokenStart) != za::StringView::nPos;
}

za::SizeT tokenAt(za::StringView text, za::SizeT at, char* id, za::SizeT idSize)
{
    if (at >= text.size() || text[at] != '{' || !text.substrByPosLen(at).startsWith(tokenStart))
    {
        return 0;
    }
    const za::SizeT from = at + tokenStart.size();
    za::SizeT       end  = from;
    while (end < text.size() && end - from < maxIdSize && ((text[end] >= 'a' && text[end] <= 'z') || text[end] == '_'))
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
    out.count  = 0;
    int line   = 0;
    int column = 0;
    for (za::SizeT i = 0; i < text.size();)
    {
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
        out.icons[out.count++] = {.line = line, .column = column, .pic = pic};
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
        const za::SizeT n = tokenAt(text, i);
        if (n == 0)
        {
            out += text[i++];
        }
        i += n;
    }
}

za::SizeT width(za::StringView text)
{
    za::SizeT w = 0;
    for (za::SizeT i = 0; i < text.size();)
    {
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
        check(t, width("Pull the {btn:trigger}trigger.") == 21, "the line's width counts the icon's room");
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
