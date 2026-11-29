// vr_vkeyboard.cpp -- the floating keyboard (vr_vkeyboard.hpp; ROUND26.md "vrkeyboard").
//
// One image (keyW x keyH virtual pixels, drawn with Quake's 2D functions into its own target each frame it shows), shown
// on a quad below the menu's panel in the headset or over the window's foot on a flat screen with a gamepad. Its keys
// are sent as a desktop keyboard's: Char_Event for what they type, Key_Event for Backspace, Tab, Enter and the arrows, so
// that every page and the console take them as they take typing (vr_menu.cpp VR_Menu_Char and the pages' keys,
// keys.c's Key_Console and Char_Console).

#include "vr_vkeyboard.hpp"

#include "vr_backend.hpp"
#include "vr_cvars.hpp"
#include "vr_files.hpp"
#include "vr_gfx.hpp"
#include "vr_glutil.hpp"
#include "vr_main.hpp"
#include "vr_menu.hpp"
#include "vr_menupaint.hpp"
#include "vr_menuui.hpp"
#include "vr_panel.hpp"
#include "vr_toolpanel.hpp"
#include "vr_testkit.hpp"
#include "vr_units.hpp"

#include "Zancle/Base/Exchange.hpp"
#include "Zancle/Base/Strlen.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/String/String.hpp"
#include "Zancle/String/StringView.hpp"
#include "vr_api.h"

#include <string.h>

extern "C" {
void Char_Event(int key); // keys.c: a letter typed
}

namespace qvr::vkeyboard
{
namespace
{

// ---------------------------------------------------------------------------------------------------------------------
// The layout: virtual pixels, y down. A bar at the top (the field and its text; dragged to move the keyboard), five rows
// of keys 15 units across, the history row under them, the resize grip in the bottom right corner.
// ---------------------------------------------------------------------------------------------------------------------

constexpr float keyW = 360.f;
constexpr float keyH = 158.f;
constexpr float barH = 14.f;
constexpr float margin = 4.f;
constexpr float rowH = 22.f;
constexpr float rowsTop = barH + 2.f;
constexpr float historyTop = rowsTop + 5.f * rowH + 2.f;
constexpr float gripSize = 14.f;
constexpr int texels = 3; // texels a virtual pixel (sharp letters at arm's length)

enum class Act : unsigned char
{
    Char,
    Backspace,
    Tab,
    Caps,
    Enter,
    Shift,
    Clear,
    Left,
    Right,
    Up,
    Down,
};

struct Key
{
    Act act;
    char lower, upper; // typed (Act::Char; Space is ' ')
    const char* label; // a wide key's (else its letter)
    float x0, y0, x1, y1;
};

struct Wide
{
    Act act;
    const char* label;
    float units;
};

// Each row: a wide key before its letters, the letters (lower and with Shift), a wide key after them.
struct RowDef
{
    Wide before;
    const char* lower;
    const char* upper;
    Wide after;
};

constexpr RowDef rowDefs[4] = {
    {{Act::Char, nullptr, 0.f}, "`1234567890-=", "~!@#$%^&*()_+", {Act::Backspace, "Bksp", 2.f}},
    {{Act::Tab, "Tab", 1.5f}, "qwertyuiop[]\\", "QWERTYUIOP{}|", {Act::Char, nullptr, 0.f}},
    {{Act::Caps, "Caps", 1.75f}, "asdfghjkl;'", "ASDFGHJKL:\"", {Act::Enter, "Enter", 2.25f}},
    {{Act::Shift, "Shift", 2.25f}, "zxcvbnm,./", "ZXCVBNM<>?", {Act::Shift, "Shift", 2.75f}},
};
constexpr Wide bottomRow[] = {{Act::Clear, "Clear", 2.f}, {Act::Char, "Space", 7.f}, {Act::Left, "<-", 1.5f},
    {Act::Right, "->", 1.5f}, {Act::Up, "Up", 1.5f}, {Act::Down, "Dn", 1.5f}};

constexpr int maxKeys = 64;
constexpr int historyMax = 8;     // a kind's inputs kept
constexpr int historyChips = 8;   // shown at most

// What a spot of the image is: a key (its index), the bar, the grip, a history chip.
constexpr int elemNone = -1;
constexpr int elemBar = 1000;
constexpr int elemGrip = 1001;
constexpr int elemHistory = 2000;

enum Kind
{
    KindSearch,
    KindConsole,
    KindMaps,
    KindCount
};
constexpr const char* kindNames[KindCount] = {"search", "console", "maps"};

struct Chip
{
    float x0, x1;
    za::String text;
};

struct Keyboard
{
    Key keys[maxKeys]{};
    int count{0};

    bool shift{false}, caps{false};
    bool vrShown{false}, flatShown{false};
    int shownFrame{-1};

    // In the headset: the quad (bottom left corner, axes across and up), and each hand's laser on it.
    bool quadValid{false};
    glm::vec3 corner{0.f}, xAxis{0.f}, yAxis{0.f};
    glm::vec3 topCentre{0.f}, right{0.f}, up{0.f}, toward{0.f}; // the menu panel's bottom middle and axes
    float panelWidth{1.f};
    bool hit[HAND_COUNT]{};
    glm::vec3 point[HAND_COUNT]{};
    glm::vec2 px[HAND_COUNT]{};
    int hover[HAND_COUNT]{elemNone, elemNone};
    bool triggerTaken[HAND_COUNT]{};
    bool gripTaken[HAND_COUNT]{};
    int held[HAND_COUNT]{elemNone, elemNone}; // a key held (Backspace and the arrows repeat)
    double repeatAt[HAND_COUNT]{};

    // A drag (the bar, or a grip anywhere) or a resize (the grip corner) under way.
    int dragHand{-1}, resizeHand{-1};
    float dragDistance{0.f};
    glm::vec3 dragOffset{0.f};

    // Flat: where the image is over the window (pixels, y down).
    float fx0{0.f}, fy0{0.f}, fw{0.f}, fh{0.f};
    int flatHover{elemNone};

    gfx::RenderTarget target;

    // The history: each kind's inputs, the latest first (search and maps kept in vrkeyboard_history.txt).
    za::Vector<za::String> history[KindCount];
    bool historyLoaded{false};
    int lastKind{-1};
    za::String lastText;

    int presses{0};
};
Keyboard kb; // seat-shared: one keyboard, the open menu's (the headset's, or seat 1's flat menu)

void layoutKeys()
{
    if(kb.count > 0)
    {
        return;
    }
    const float unit = (keyW - 2.f * margin) / 15.f;
    const auto add = [](Act act, char lo, char hi, const char* label, float x, float y, float w) {
        if(kb.count < maxKeys)
        {
            kb.keys[kb.count++] = {act, lo, hi, label, x + 1.f, y + 1.f, x + w - 1.f, y + rowH - 1.f};
        }
    };
    float y = rowsTop;
    for(const RowDef& r : rowDefs)
    {
        float x = margin;
        if(r.before.units > 0.f)
        {
            add(r.before.act, 0, 0, r.before.label, x, y, r.before.units * unit);
            x += r.before.units * unit;
        }
        const int n = static_cast<int>(ZA_STRLEN(r.lower));
        const float rest = 15.f - r.before.units - r.after.units;
        const float each = rest / static_cast<float>(n) * unit; // (Tab's row: its backslash as wide as the rest)
        for(int i = 0; i < n; i++)
        {
            add(Act::Char, r.lower[i], r.upper[i], nullptr, x, y, each);
            x += each;
        }
        if(r.after.units > 0.f)
        {
            add(r.after.act, 0, 0, r.after.label, x, y, r.after.units * unit);
        }
        y += rowH;
    }
    float x = margin;
    for(const Wide& w : bottomRow)
    {
        const bool space = w.act == Act::Char;
        add(w.act, space ? ' ' : 0, space ? ' ' : 0, w.label, x, y, w.units * unit);
        x += w.units * unit;
    }
}

// ---------------------------------------------------------------------------------------------------------------------
// The field typed into, its kind's history
// ---------------------------------------------------------------------------------------------------------------------

[[nodiscard]] bool consoleDown()
{
    return key_dest == key_console;
}

[[nodiscard]] int currentKind()
{
    if(consoleDown())
    {
        return KindConsole;
    }
    switch(menu::textField())
    {
        case menu::TextField::Console: return KindConsole;
        case menu::TextField::Maps: return KindMaps;
        default: return KindSearch; // (a page without a field: a letter opens Search; a filter panel's box: Search's history)
    }
}

[[nodiscard]] menu::TextField kindField(int kind)
{
    if(kind == KindSearch && menu::textField() == menu::TextField::Filter)
    {
        return menu::TextField::Filter; // (a settings page's filter panel: Search's kind, its history shared)
    }
    return kind == KindConsole ? menu::TextField::Console : kind == KindMaps ? menu::TextField::Maps : menu::TextField::Search;
}

[[nodiscard]] za::String historyPath()
{
    return za::String{com_gamedir} + "/vrkeyboard_history.txt";
}

void loadHistory()
{
    if(kb.historyLoaded)
    {
        return;
    }
    kb.historyLoaded = true;
    za::String text;
    if(!files::readText(historyPath().cStr(), text))
    {
        return;
    }
    files::forLines(text, [](za::StringView line) {
        while(line.endsWith('\r'))
        {
            line.removeSuffix(1);
        }
        const za::SizeT bar = line.find('|');
        if(bar == za::StringView::nPos || bar + 1 >= line.size())
        {
            return;
        }
        for(int k = 0; k < KindCount; k++)
        {
            if(k != KindConsole && line.substrByPosLen(0, bar) == za::StringView{kindNames[k]} &&
                static_cast<int>(kb.history[k].size()) < historyMax)
            {
                kb.history[k].emplaceBack(line.substrByPosLen(bar + 1));
            }
        }
    });
}

void saveHistory()
{
    za::String text;
    for(int k = 0; k < KindCount; k++)
    {
        for(int i = 0; k != KindConsole && i < static_cast<int>(kb.history[k].size()); i++)
        {
            text += kindNames[k];
            text += '|';
            text += kb.history[k][static_cast<za::SizeT>(i)];
            text += '\n';
        }
    }
    if(!files::writeText(historyPath().cStr(), text))
    {
        Con_Printf("vr keyboard: couldn't write %s\n", historyPath().cStr());
    }
}

// An input kept first in its kind's history (moved up when there already); the oldest past historyMax dropped.
void noteHistory(int kind, const za::String& text)
{
    if(kind == KindConsole || text.empty())
    {
        return; // (the console keeps its own: Enter)
    }
    loadHistory();
    za::Vector<za::String>& h = kb.history[kind];
    za::Vector<za::String> kept;
    kept.pushBack(text);
    for(const za::String& old : h)
    {
        if(old != text && static_cast<int>(kept.size()) < historyMax)
        {
            kept.pushBack(old);
        }
    }
    h = static_cast<za::Vector<za::String>&&>(kept);
    saveHistory();
}

// The console's own history (key_lines before the line typed), the latest first, no repeats.
void consoleHistory(za::Vector<za::String>& out)
{
    out.clear();
    for(int i = 1; i < CMDLINES && static_cast<int>(out.size()) < historyMax; i++)
    {
        const char* line = key_lines[(edit_line - i + CMDLINES) % CMDLINES] + 1;
        if(!line[0])
        {
            continue;
        }
        bool seen = false;
        for(const za::String& s : out)
        {
            seen = seen || s == za::StringView{line};
        }
        if(!seen)
        {
            out.emplaceBack(line);
        }
    }
}

// The history chips shown for the current kind, laid out along the history row.
void chips(za::Vector<Chip>& out)
{
    out.clear();
    const int kind = currentKind();
    za::Vector<za::String> console;
    if(kind == KindConsole)
    {
        consoleHistory(console);
    }
    else
    {
        loadHistory();
    }
    const za::Vector<za::String>& h = kind == KindConsole ? console : kb.history[kind];
    float x = margin + 6.f * 8.f + 4.f; // (after "History")
    for(int i = 0; i < static_cast<int>(h.size()) && i < historyChips; i++)
    {
        const za::String& t = h[static_cast<za::SizeT>(i)];
        const float w = static_cast<float>(za::min(static_cast<int>(t.size()), 18)) * 6.f + 8.f;
        if(x + w > keyW - gripSize - 2.f)
        {
            break;
        }
        out.pushBack({x, x + w, t});
        x += w + 3.f;
    }
}

// The field's text as the keyboard last saw it: when the field changes (another page, the console up or down), what
// was typed in the one left is kept in its history.
void trackField()
{
    const bool console = consoleDown();
    const menu::TextField field = console ? menu::TextField::None : menu::textField();
    const bool hasField = field == menu::TextField::Search || field == menu::TextField::Maps || field == menu::TextField::Filter;
    const int kind = hasField ? (field == menu::TextField::Maps ? KindMaps : KindSearch) : -1;
    if(kind != kb.lastKind)
    {
        if(kb.lastKind >= 0)
        {
            noteHistory(kb.lastKind, kb.lastText);
        }
        kb.lastKind = kind;
    }
    kb.lastText = kind >= 0 ? menu::fieldText(field) : za::String{};
}

// ---------------------------------------------------------------------------------------------------------------------
// Sending a key
// ---------------------------------------------------------------------------------------------------------------------

[[nodiscard]] bool upperCase()
{
    return kb.shift != kb.caps;
}

void sendKey(int key)
{
    Key_Event(key, true);
    Key_Event(key, false);
}

// A letter typed: to the console or a menu that takes text, else (a VR page without a field, Quake's menus) Search.
void typeChar(char ch)
{
    if(consoleDown() || M_TextEntry() != TEXTMODE_OFF)
    {
        Char_Event(ch);
        return;
    }
    if(m_state != m_none && key_dest == key_menu)
    {
        menu::typeIntoSearch(ch);
    }
}

void press(int k)
{
    if(k < 0 || k >= kb.count)
    {
        return;
    }
    const Key& key = kb.keys[k];
    kb.presses++;
    switch(key.act)
    {
        case Act::Char:
        {
            const bool letter = key.lower >= 'a' && key.lower <= 'z';
            const char ch = letter ? (upperCase() ? key.upper : key.lower) : (kb.shift ? key.upper : key.lower);
            typeChar(ch);
            kb.shift = false; // (one key)
            break;
        }
        case Act::Backspace: sendKey(K_BACKSPACE); break;
        case Act::Tab: sendKey(K_TAB); break;
        case Act::Left: sendKey(K_LEFTARROW); break;
        case Act::Right: sendKey(K_RIGHTARROW); break;
        case Act::Up: sendKey(K_UPARROW); break;
        case Act::Down: sendKey(K_DOWNARROW); break;
        case Act::Caps: kb.caps = !kb.caps; break;
        case Act::Shift: kb.shift = !kb.shift; break;
        case Act::Clear:
        {
            const int kind = currentKind();
            if(consoleDown() || menu::textField() != menu::TextField::None)
            {
                menu::setFieldText(kindField(kind), "");
            }
            break;
        }
        case Act::Enter:
        {
            const int kind = currentKind();
            if(kind != KindConsole && menu::textField() != menu::TextField::None)
            {
                noteHistory(kind, menu::fieldText(kindField(kind))); // (kept before Enter takes it on)
            }
            sendKey(K_ENTER);
            break;
        }
    }
}

// A history chip: its text back in the field (Search opened for it from a page without one).
void useHistory(int i)
{
    za::Vector<Chip> list;
    chips(list);
    if(i < 0 || i >= static_cast<int>(list.size()))
    {
        return;
    }
    const int kind = currentKind();
    if(!consoleDown() && menu::textField() == menu::TextField::None)
    {
        menu::openSearch();
    }
    menu::setFieldText(kindField(kind), list[static_cast<za::SizeT>(i)].text.cStr());
    kb.presses++;
}

// What is at virtual pixel `p`.
[[nodiscard]] int elementAt(const glm::vec2& p)
{
    if(p.x < 0.f || p.y < 0.f || p.x > keyW || p.y > keyH)
    {
        return elemNone;
    }
    if(p.x >= keyW - gripSize && p.y >= keyH - gripSize)
    {
        return elemGrip;
    }
    if(p.y < barH)
    {
        return elemBar;
    }
    layoutKeys();
    for(int k = 0; k < kb.count; k++)
    {
        const Key& key = kb.keys[k];
        if(p.x >= key.x0 - 1.f && p.x < key.x1 + 1.f && p.y >= key.y0 - 1.f && p.y < key.y1 + 1.f)
        {
            return k;
        }
    }
    if(p.y >= historyTop)
    {
        za::Vector<Chip> list;
        chips(list);
        for(int i = 0; i < static_cast<int>(list.size()); i++)
        {
            if(p.x >= list[static_cast<za::SizeT>(i)].x0 && p.x < list[static_cast<za::SizeT>(i)].x1)
            {
                return elemHistory + i;
            }
        }
    }
    return elemNone;
}

[[nodiscard]] bool repeats(int elem)
{
    if(elem < 0 || elem >= kb.count)
    {
        return false;
    }
    const Act a = kb.keys[elem].act;
    return a == Act::Backspace || a == Act::Left || a == Act::Right || a == Act::Up || a == Act::Down;
}

// An element clicked (laser or pad): a key pressed, a chip used. The bar and the grip are the headset's (drag, resize).
void click(int elem)
{
    if(elem >= elemHistory)
    {
        useHistory(elem - elemHistory);
    }
    else if(elem >= 0 && elem < kb.count)
    {
        press(elem);
    }
    else
    {
        return;
    }
    S_LocalSound("misc/menu1.wav");
}

// ---------------------------------------------------------------------------------------------------------------------
// Where it is
// ---------------------------------------------------------------------------------------------------------------------

[[nodiscard]] bool menuOpen()
{
    return (key_dest == key_menu && m_state != m_none) || consoleDown();
}

[[nodiscard]] float cm()
{
    return units::metresToUnits() * 0.01f;
}

// The quad from the menu panel's: its top edge's middle vr_keyboard_x, _y, _z cm from the panel's bottom middle (right,
// up, towards the viewer), vr_keyboard_size of its width wide, tilted back vr_keyboard_tilt degrees.
[[nodiscard]] bool placeQuad(const hands::State& s)
{
    glm::vec3 corner, xAxis, yAxis;
    if(!s.valid || !panel::menuQuad(s, corner, xAxis, yAxis))
    {
        return false;
    }
    kb.panelWidth = glm::length(xAxis);
    kb.right = xAxis / za::max(kb.panelWidth, 1e-3f);
    kb.up = glm::normalize(yAxis);
    kb.toward = glm::normalize(glm::cross(kb.right, kb.up)); // (right x up: out of the panel, at the viewer)
    const glm::vec3 bottom = corner + xAxis * 0.5f;
    kb.topCentre = bottom + (kb.right * vr_keyboard_x.value + kb.up * vr_keyboard_y.value + kb.toward * vr_keyboard_z.value) * cm();
    const float width = za::clamp(vr_keyboard_size.value, 0.2f, 2.f) * kb.panelWidth;
    const float height = width * keyH / keyW;
    const float tilt = za::clamp(vr_keyboard_tilt.value, -10.f, 80.f) * 3.14159265f / 180.f;
    const glm::vec3 kUp = kb.up * za::cos(tilt) - kb.toward * za::sin(tilt); // (its top edge leant away)
    kb.xAxis = kb.right * width;
    kb.yAxis = kUp * height;
    kb.corner = kb.topCentre - kb.xAxis * 0.5f - kb.yAxis;
    return true;
}

// Where a ray meets the quad: the point and its virtual pixel (false: not on it).
[[nodiscard]] bool rayHit(const glm::vec3& origin, const glm::vec3& dir, glm::vec3& point, glm::vec2& px, bool anywhere = false)
{
    const glm::vec3 normal = glm::cross(kb.xAxis, kb.yAxis);
    const float along = glm::dot(dir, normal);
    if(za::fabs(along) < 1e-6f)
    {
        return false;
    }
    const float t = glm::dot(kb.corner - origin, normal) / along;
    if(t <= 0.f)
    {
        return false;
    }
    point = origin + dir * t;
    const glm::vec2 uv{glm::dot(point - kb.corner, kb.xAxis) / glm::dot(kb.xAxis, kb.xAxis),
        glm::dot(point - kb.corner, kb.yAxis) / glm::dot(kb.yAxis, kb.yAxis)};
    px = {uv.x * keyW, (1.f - uv.y) * keyH};
    return anywhere || (uv.x >= 0.f && uv.x <= 1.f && uv.y >= 0.f && uv.y <= 1.f);
}

void followDrag(const hands::State& s)
{
    glm::vec3 origin, dir;
    if(kb.dragHand >= 0 && menuui::laserRay(s, kb.dragHand, origin, dir))
    {
        const glm::vec3 top = origin + dir * kb.dragDistance - kb.dragOffset;
        const glm::vec3 bottom = kb.topCentre - (kb.right * vr_keyboard_x.value + kb.up * vr_keyboard_y.value +
                                                    kb.toward * vr_keyboard_z.value) * cm();
        const glm::vec3 d = (top - bottom) / cm();
        Cvar_SetValueQuick(&vr_keyboard_x, za::clamp(glm::dot(d, kb.right), -200.f, 200.f));
        Cvar_SetValueQuick(&vr_keyboard_y, za::clamp(glm::dot(d, kb.up), -200.f, 200.f));
        Cvar_SetValueQuick(&vr_keyboard_z, za::clamp(glm::dot(d, kb.toward), -100.f, 150.f));
    }
    glm::vec3 point;
    glm::vec2 px;
    if(kb.resizeHand >= 0 && menuui::laserRay(s, kb.resizeHand, origin, dir) && rayHit(origin, dir, point, px, true))
    {
        const float half = glm::dot(point - kb.topCentre, kb.right); // (the grip's corner: half the width out)
        Cvar_SetValueQuick(&vr_keyboard_size, za::clamp(2.f * half / za::max(kb.panelWidth, 1e-3f), 0.3f, 1.6f));
    }
}

} // namespace

// ---------------------------------------------------------------------------------------------------------------------

void update(const hands::State& s)
{
    layoutKeys();
    kb.vrShown = vr_keyboard.value != 0.f && VR_IsActive() && menuOpen() && placeQuad(s);
    kb.quadValid = kb.vrShown;
    if(!kb.vrShown)
    {
        for(int h = 0; h < HAND_COUNT; h++)
        {
            kb.hit[h] = false;
            kb.hover[h] = kb.held[h] = elemNone;
        }
        kb.dragHand = kb.resizeHand = -1;
        return;
    }
    followDrag(s);
    (void)placeQuad(s); // (moved or resized: the lasers on where it is now)
    for(int h = 0; h < HAND_COUNT; h++)
    {
        glm::vec3 origin, dir;
        kb.hit[h] = menuui::laserRay(s, h, origin, dir) && rayHit(origin, dir, kb.point[h], kb.px[h]);
        const int was = kb.hover[h];
        kb.hover[h] = kb.hit[h] ? elementAt(kb.px[h]) : elemNone;
        if(kb.hover[h] != was && kb.hover[h] != elemNone)
        {
            haptics::pulse(h, 0.01f, 0.12f, 200.f);
        }
        // A held Backspace or arrow repeats: after half a second, ten times a second.
        if(kb.held[h] >= 0 && kb.hover[h] == kb.held[h] && realtime >= kb.repeatAt[h])
        {
            press(kb.held[h]);
            kb.repeatAt[h] = realtime + 0.1;
        }
    }
}

bool trigger(int hand, bool down)
{
    if(hand < 0 || hand >= HAND_COUNT)
    {
        return false;
    }
    if(!down)
    {
        kb.held[hand] = elemNone;
        if(kb.dragHand == hand || kb.resizeHand == hand)
        {
            kb.dragHand = kb.dragHand == hand ? -1 : kb.dragHand;
            kb.resizeHand = kb.resizeHand == hand ? -1 : kb.resizeHand;
        }
        const bool taken = kb.triggerTaken[hand];
        kb.triggerTaken[hand] = false;
        return taken;
    }
    if(!kb.vrShown || !kb.hit[hand])
    {
        return false;
    }
    kb.triggerTaken[hand] = true;
    const int elem = kb.hover[hand];
    if(elem == elemBar)
    {
        kb.dragHand = hand;
        kb.dragDistance = glm::distance(kb.point[hand], hands::current().head); // (re-measured below from the hand)
        glm::vec3 origin, dir;
        if(menuui::laserRay(hands::current(), hand, origin, dir))
        {
            kb.dragDistance = glm::distance(kb.point[hand], origin);
        }
        kb.dragOffset = kb.point[hand] - kb.topCentre;
        haptics::pulse(hand, 0.03f, 0.3f, 200.f);
        return true;
    }
    if(elem == elemGrip)
    {
        kb.resizeHand = hand;
        haptics::pulse(hand, 0.03f, 0.3f, 200.f);
        return true;
    }
    click(elem);
    if(repeats(elem))
    {
        kb.held[hand] = elem;
        kb.repeatAt[hand] = realtime + 0.5;
    }
    haptics::pulse(hand, 0.02f, 0.25f, 200.f);
    return true;
}

bool grip(int hand, bool down)
{
    if(hand < 0 || hand >= HAND_COUNT)
    {
        return false;
    }
    if(!down)
    {
        if(kb.dragHand == hand)
        {
            kb.dragHand = -1;
        }
        return za::exchange(kb.gripTaken[hand], false);
    }
    if(!kb.vrShown || !kb.hit[hand] || kb.dragHand >= 0)
    {
        return false;
    }
    glm::vec3 origin, dir;
    if(!menuui::laserRay(hands::current(), hand, origin, dir))
    {
        return false;
    }
    kb.gripTaken[hand] = true;
    kb.dragHand = hand;
    kb.dragDistance = glm::distance(kb.point[hand], origin);
    kb.dragOffset = kb.point[hand] - kb.topCentre;
    haptics::pulse(hand, 0.03f, 0.3f, 200.f);
    return true;
}

bool laserOn(int hand, glm::vec3* point)
{
    if(hand < 0 || hand >= HAND_COUNT || !kb.vrShown)
    {
        return false;
    }
    const bool held = kb.dragHand == hand || kb.resizeHand == hand;
    if(point && (kb.hit[hand] || held))
    {
        *point = kb.hit[hand] ? kb.point[hand] : kb.topCentre;
    }
    return kb.hit[hand] || held;
}

bool shown()
{
    return kb.vrShown || kb.flatShown;
}

// ---------------------------------------------------------------------------------------------------------------------
// Drawing
// ---------------------------------------------------------------------------------------------------------------------

namespace
{

void drawImage()
{
    namespace colors = menupaint::colors;
    using toolpanel::Rect;
    const auto hot = [](int elem) {
        return kb.hover[0] == elem || kb.hover[1] == elem || (kb.flatShown && kb.flatHover == elem);
    };
    toolpanel::fill({0.f, 0.f, keyW, keyH}, colors::boxBorder);
    toolpanel::fill({1.f, 1.f, keyW - 1.f, keyH - 1.f}, glm::vec4{0.05f, 0.04f, 0.03f, 1.f});

    // The bar: the field and its text, a grip mark at each end (dragged in the headset).
    toolpanel::fill({1.f, 1.f, keyW - 1.f, barH}, hot(elemBar) || kb.dragHand >= 0 ? colors::buttonHover : colors::track);
    const int kind = currentKind();
    const bool field = consoleDown() || menu::textField() != menu::TextField::None;
    char title[80];
    if(field)
    {
        const za::String text = menu::fieldText(kindField(kind));
        const int fit = 40;
        const int n = static_cast<int>(text.size());
        const bool filter = !consoleDown() && menu::textField() == menu::TextField::Filter;
        q_snprintf(title, sizeof(title), "%s: %s%s",
            kind == KindConsole ? "Console" : kind == KindMaps ? "Maps" : filter ? "Filter" : "Search",
            n > fit ? ".." : "", text.cStr() + (n > fit ? n - fit : 0));
    }
    else
    {
        q_snprintf(title, sizeof(title), "Type to search");
    }
    toolpanel::text(margin + 2.f, 4.f, 7.f, title, false);
    if(field && static_cast<int>(realtime * 2.0) % 2 == 0)
    {
        toolpanel::text(margin + 2.f + 7.f * static_cast<float>(ZA_STRLEN(title)), 4.f, 7.f, "_", false);
    }
    toolpanel::text(keyW - margin - 6.f * 4.f, 4.f, 6.f, ":::", true);

    // The keys: a letter's case as it will type, Shift and Caps lit while on.
    layoutKeys();
    for(int k = 0; k < kb.count; k++)
    {
        const Key& key = kb.keys[k];
        const bool on = (key.act == Act::Shift && kb.shift) || (key.act == Act::Caps && kb.caps);
        const bool lit = hot(k) || kb.held[0] == k || kb.held[1] == k;
        toolpanel::fill({key.x0, key.y0, key.x1, key.y1}, lit || on ? colors::highlightEdge : colors::boxBorder);
        toolpanel::fill({key.x0 + 1.f, key.y0 + 1.f, key.x1 - 1.f, key.y1 - 1.f},
            lit ? colors::buttonHover : on ? glm::vec4{0.30f, 0.18f, 0.06f, 1.f} : colors::boxFill);
        char letter[2] = {0, 0};
        const char* label = key.label;
        if(!label)
        {
            const bool alpha = key.lower >= 'a' && key.lower <= 'z';
            letter[0] = alpha ? (upperCase() ? key.upper : key.lower) : (kb.shift ? key.upper : key.lower);
            label = letter;
        }
        const float dim = key.label ? 7.f : 9.f;
        toolpanel::textFit((key.x0 + key.x1) * 0.5f, (key.y0 + key.y1) * 0.5f - dim * 0.5f, key.x1 - key.x0 - 4.f, dim, label,
            !(lit || on));
    }

    // The history row: the field kind's inputs, the latest first.
    toolpanel::text(margin + 2.f, historyTop + 4.f, 6.f, "Recent", true);
    za::Vector<Chip> list;
    chips(list);
    for(int i = 0; i < static_cast<int>(list.size()); i++)
    {
        const Chip& c = list[static_cast<za::SizeT>(i)];
        const bool lit = hot(elemHistory + i);
        toolpanel::fill({c.x0, historyTop + 1.f, c.x1, keyH - 3.f}, lit ? colors::highlightEdge : colors::boxBorder);
        toolpanel::fill({c.x0 + 1.f, historyTop + 2.f, c.x1 - 1.f, keyH - 4.f}, lit ? colors::buttonHover : colors::boxFill);
        char shown[20];
        q_snprintf(shown, sizeof(shown), "%.18s", c.text.cStr());
        toolpanel::text(c.x0 + 4.f, historyTop + 5.f, 6.f, shown, !lit);
    }
    if(list.empty())
    {
        toolpanel::text(margin + 2.f + 7.f * 6.f, historyTop + 5.f, 6.f, "none yet", true);
    }

    // The resize grip: a few diagonal ticks in the corner (the headset's).
    const bool gripLit = hot(elemGrip) || kb.resizeHand >= 0;
    for(int i = 0; i < 3; i++)
    {
        const float o = 4.f + 3.f * static_cast<float>(i);
        toolpanel::fill({keyW - o - 1.f, keyH - 4.f, keyW - o + 1.f, keyH - 2.f}, gripLit ? colors::thumb : colors::fill);
        toolpanel::fill({keyW - 4.f, keyH - o - 1.f, keyW - 2.f, keyH - o + 1.f}, gripLit ? colors::thumb : colors::fill);
    }
}

[[nodiscard]] bool flatWanted()
{
    const int mode = static_cast<int>(vr_keyboard_flat.value);
    return vr_keyboard.value != 0.f && !VR_IsActive() && key_dest == key_menu && m_state != m_none &&
           menu::textField() != menu::TextField::None && (mode >= 2 || (mode == 1 && IN_GamepadLastUsed())) &&
           (menu::textField() != menu::TextField::Filter || menu::filterKeyboardWanted()); // (a filter panel: X shows it)
}

// Flat: vr_keyboard_flat_size of the window's width (no taller than 40% of it), centred at its foot.
void placeFlat()
{
    const float W = static_cast<float>(vid.width), H = static_cast<float>(vid.height);
    kb.fw = za::clamp(vr_keyboard_flat_size.value, 0.2f, 1.f) * W;
    kb.fh = kb.fw * keyH / keyW;
    if(kb.fh > H * 0.4f)
    {
        kb.fh = H * 0.4f;
        kb.fw = kb.fh * keyW / keyH;
    }
    kb.fx0 = (W - kb.fw) * 0.5f;
    kb.fy0 = H - kb.fh - H * 0.02f;
}

[[nodiscard]] glm::vec2 flatPixel(float x, float y)
{
    return {(x - static_cast<float>(glx) - kb.fx0) / za::max(kb.fw, 1.f) * keyW,
        (y - static_cast<float>(gly) - kb.fy0) / za::max(kb.fh, 1.f) * keyH};
}

} // namespace

void render()
{
    kb.flatShown = flatWanted();
    if(kb.flatShown)
    {
        placeFlat();
        float x, y;
        kb.flatHover = menuui::padCursor(x, y) ? elementAt(flatPixel(x, y)) : elemNone;
    }
    if(!kb.vrShown && !kb.flatShown)
    {
        return;
    }
    if(!kb.target.ensure(static_cast<int>(keyW) * texels, static_cast<int>(keyH) * texels,
           gfx::RenderTargetFormat{.mipmaps = true, .fboName = "vr canvas"}, "vr keyboard"))
    {
        Con_Warning("VR: the keyboard's framebuffer is incomplete\n");
        return;
    }
    gfx::begin2D(kb.target, static_cast<int>(keyW), static_cast<int>(keyH));
    drawImage();
    gfx::end2D();
}

void drawInEye(const hands::State& s)
{
    if(!kb.vrShown || !kb.target.tex || !s.valid)
    {
        return;
    }
    const glm::vec4 white{1.f};
    const gfx::Vertex c[4] = {{kb.corner, {0.f, 0.f}, white}, {kb.corner + kb.xAxis, {1.f, 0.f}, white},
        {kb.corner + kb.xAxis + kb.yAxis, {1.f, 1.f}, white}, {kb.corner + kb.yAxis, {0.f, 1.f}, white}};
    const gfx::Vertex quad[6] = {c[0], c[1], c[2], c[0], c[2], c[3]};
    gfx::draw(quad, gfx::sceneViewProjection(),
        {.shade = gfx::Shade::Texture, .blend = gfx::Blend::Opaque, .depthTest = false, .depthWrite = false}, kb.target.tex);
}

void drawFlat()
{
    if(!kb.flatShown || !kb.target.tex || vid.width <= 0 || vid.height <= 0)
    {
        return;
    }
    const float W = static_cast<float>(vid.width), H = static_cast<float>(vid.height);
    const auto ndc = [W, H](float x, float y) { return glm::vec3{x / W * 2.f - 1.f, 1.f - y / H * 2.f, 0.f}; };
    const glm::vec4 white{1.f};
    const float x0 = kb.fx0, y0 = kb.fy0, w = kb.fw, h = kb.fh;
    const gfx::Vertex c[4] = {{ndc(x0, y0 + h), {0.f, 0.f}, white}, {ndc(x0 + w, y0 + h), {1.f, 0.f}, white},
        {ndc(x0 + w, y0), {1.f, 1.f}, white}, {ndc(x0, y0), {0.f, 1.f}, white}};
    const gfx::Vertex quad[6] = {c[0], c[1], c[2], c[0], c[2], c[3]};
    gfx::draw(quad, glm::mat4{1.f}, {.shade = gfx::Shade::Texture, .blend = gfx::Blend::Opaque, .depthTest = false, .depthWrite = false},
        kb.target.tex);
}

bool flatClick(float x, float y)
{
    if(!kb.flatShown)
    {
        return false;
    }
    const int elem = elementAt(flatPixel(x, y));
    if(elem == elemNone)
    {
        return false;
    }
    click(elem);
    return true;
}

// ---------------------------------------------------------------------------------------------------------------------
// Commands and the test
// ---------------------------------------------------------------------------------------------------------------------

namespace
{

// vr_keyboard_test: each field typed into with the keyboard's keys (by the hit tests where the headset's or the flat
// screen's image is: a key's middle sent back through elementAt), the text checked after each step; Clear, Backspace,
// Shift, Caps Lock, a history chip put back. In the headset also the drop-down console, and its Time button pressed with
// the laser's pointer (Con_VRPointer). Ends with "vr_keyboard_test: N passed, M failed".
struct Test
{
    bool running{false};
    int step{0};
    int screen{0};
    int wait{0};
    int tries{0};
    bool timestampsWere{false};
    testkit::Tally tally;
};
Test test; // seat-shared: the one test running

constexpr int screenCount = 4; // Search, Console page, Map Library, drop-down console (headset only)

void check(bool ok, const char* what)
{
    test.tally.check(ok, "vr_keyboard_test", what);
    if(ok)
    {
        Con_Printf("vr_keyboard_test: PASS %s\n", what);
    }
}

[[nodiscard]] int keyFor(Act act, char lower)
{
    layoutKeys();
    for(int k = 0; k < kb.count; k++)
    {
        if(kb.keys[k].act == act && (act != Act::Char || kb.keys[k].lower == lower))
        {
            return k;
        }
    }
    return -1;
}

// A key clicked through the hit test at its middle: the headset's laser (a ray from the head at it) or the flat screen's
// pad cursor (its window pixel).
void tap(Act act, char lower = 0)
{
    const int k = keyFor(act, lower);
    if(k < 0)
    {
        check(false, "a key missing");
        return;
    }
    const Key& key = kb.keys[k];
    const glm::vec2 mid{(key.x0 + key.x1) * 0.5f, (key.y0 + key.y1) * 0.5f};
    if(kb.flatShown)
    {
        const float x = static_cast<float>(glx) + kb.fx0 + mid.x / keyW * kb.fw;
        const float y = static_cast<float>(gly) + kb.fy0 + mid.y / keyH * kb.fh;
        if(!flatClick(x, y))
        {
            check(false, "the flat screen's key not under the pad cursor");
        }
        return;
    }
    const glm::vec3 spot = kb.corner + kb.xAxis * (mid.x / keyW) + kb.yAxis * (1.f - mid.y / keyH);
    const glm::vec3 head = hands::current().head;
    glm::vec3 point;
    glm::vec2 px;
    const int elem = rayHit(head, glm::normalize(spot - head), point, px) ? elementAt(px) : elemNone;
    if(elem != k)
    {
        check(false, "the laser's ray not on the key");
        return;
    }
    click(elem);
}

[[nodiscard]] int screenKind()
{
    return test.screen == 1 || test.screen == 3 ? KindConsole : test.screen == 2 ? KindMaps : KindSearch;
}

void openScreen()
{
    if(key_dest == key_console)
    {
        Con_ToggleConsole_f();
    }
    switch(test.screen)
    {
        case 0: menu::openSearch(); break;
        case 1: menu::openConsole(); break;
        case 2: menu::openMaps(); break;
        default:
            menu::openSearch(); // (a menu under it, as he has it)
            Con_ToggleConsole_f();
            break;
    }
}

void expectText(const char* want, const char* what)
{
    const za::String got = menu::fieldText(kindField(screenKind()));
    char line[160];
    q_snprintf(line, sizeof(line), "%s %s: \"%s\" (want \"%s\")", test.screen == 3 ? "drop-down console" : kindNames[screenKind()],
        what, got.cStr(), want);
    check(got == za::StringView{want}, line);
}

void finish()
{
    test.running = false;
    if(key_dest == key_console)
    {
        Con_ToggleConsole_f();
    }
    test.tally.verdict("vr_keyboard_test");
}

void testFrame()
{
    if(!test.running)
    {
        return;
    }
    if(test.wait > 0)
    {
        test.wait--;
        return;
    }
    const int screens = VR_IsActive() ? screenCount : 3;
    if(test.screen >= screens)
    {
        finish();
        return;
    }
    // Each screen: opened (the keyboard shown within 30 frames), typed into, left (its text kept in its history), opened
    // again and the history chip used.
    switch(test.step)
    {
        case 0:
            openScreen();
            test.wait = 3;
            test.step++;
            return;
        case 1:
            if(!shown())
            {
                if(++test.tries < 30)
                {
                    return; // (its quad from the panel's as drawn: a frame or two)
                }
                check(false, "the keyboard not shown");
                test.screen++;
                test.step = 0;
                test.tries = 0;
                return;
            }
            test.tries = 0;
            check(true, "the keyboard shown");
            tap(Act::Clear);
            expectText("", "Clear");
            tap(Act::Char, 'a');
            tap(Act::Char, 'b');
            expectText("ab", "typed");
            tap(Act::Backspace);
            expectText("a", "Backspace");
            tap(Act::Shift);
            tap(Act::Char, 'b');
            tap(Act::Char, '1');
            expectText("aB1", "Shift (one key)");
            tap(Act::Caps);
            tap(Act::Char, 'c');
            tap(Act::Shift);
            tap(Act::Char, '1');
            expectText("aB1C!", "Caps Lock (and Shift's symbol)");
            tap(Act::Caps);
            tap(Act::Char, 'd');
            expectText("aB1C!d", "Caps Lock off");
            test.wait = 2; // (the field followed a frame with its text: trackField)
            test.step = 4;
            return;
        case 4:
            if(test.screen == 1 || test.screen == 3)
            {
                tap(Act::Enter); // (the console's history: the line run, an unknown command)
            }
            else
            {
                menu::openSearch(); // (left for another page: kept in the history)
                if(test.screen == 0)
                {
                    menu::openMaps();
                }
            }
            test.wait = 3;
            test.step = 2;
            return;
        case 2:
            if(test.screen == 3)
            {
                // The drop-down console's Time button pressed with the laser's pointer (the laser's way: vr_menuui.cpp).
                int x, y;
                const float was = Cvar_VariableValue("con_timestamps");
                if(Con_ButtonWindowCentre("timestamps", &x, &y))
                {
                    Con_VRPointer(true, x, y);
                    Con_Mousemove(x, y);
                    Key_Event(K_MOUSE1, true);
                    test.step = 10; // (released a few frames on: the console reads the button's state as it draws)
                    test.wait = 2;
                    test.timestampsWere = was != 0.f;
                    return;
                }
                check(false, "the console's Time button not found");
            }
            openScreen();
            test.wait = 3;
            test.step = 3;
            return;
        case 10:
            Key_Event(K_MOUSE1, false);
            test.wait = 2;
            test.step = 11;
            return;
        case 11:
            Con_VRPointer(false, 0, 0);
            check((Cvar_VariableValue("con_timestamps") != 0.f) != test.timestampsWere, "the console's Time button pressed with the laser");
            Cvar_Set("con_timestamps", test.timestampsWere ? "1" : "0");
            openScreen();
            test.wait = 3;
            test.step = 3;
            return;
        case 3:
            tap(Act::Clear);
            expectText("", "Clear again");
            if(za::Vector<Chip> list; (chips(list), !list.empty()))
            {
                const Chip& c = list[0];
                const glm::vec2 mid{(c.x0 + c.x1) * 0.5f, (historyTop + keyH) * 0.5f};
                const int elem = elementAt(mid);
                check(elem == elemHistory, "the history chip under its middle");
                click(elem);
            }
            expectText("aB1C!d", "the history's input put back");
            menu::setFieldText(kindField(screenKind()), "");
            test.screen++;
            test.step = 0;
            return;
        default: finish(); return;
    }
}

void test_f()
{
    test = Test{};
    test.running = true;
    kb.shift = kb.caps = false;
    Con_Printf("vr_keyboard_test: %s\n", VR_IsActive() ? "headset" : "flat screen");
}

void reset_f()
{
    for(cvar_t* v : {&vr_keyboard_x, &vr_keyboard_y, &vr_keyboard_z, &vr_keyboard_size, &vr_keyboard_tilt})
    {
        Cvar_SetQuick(v, v->default_string);
    }
}

// vr_keyboard_info: whether it shows, where, its state, the lasers on it.
void info_f()
{
    Con_Printf("vr keyboard: %s, shift %d caps %d, %d presses, quad corner %.1f %.1f %.1f across %.1f up %.1f, hover %d %d, "
               "drag %d resize %d, flat %.0f %.0f %.0fx%.0f\n",
        kb.vrShown ? "in the headset" : kb.flatShown ? "on the flat screen" : "hidden", kb.shift, kb.caps, kb.presses,
        kb.corner.x, kb.corner.y, kb.corner.z, glm::length(kb.xAxis), glm::length(kb.yAxis), kb.hover[0], kb.hover[1],
        kb.dragHand, kb.resizeHand, kb.fx0, kb.fy0, kb.fw, kb.fh);
}

} // namespace

void frame()
{
    trackField();
    testFrame();
}

namespace
{
// vr_keyboard_open <search|console|maps|dropdown> [text]: that field opened with the text typed in (screenshots, a test
// aid).
void open_f()
{
    const char* what = Cmd_Argc() >= 2 ? Cmd_Argv(1) : "search";
    const char* text = Cmd_Argc() >= 3 ? Cmd_Argv(2) : "";
    test.screen = !strcmp(what, "console") ? 1 : !strcmp(what, "maps") ? 2 : !strcmp(what, "dropdown") ? 3 : 0;
    openScreen();
    menu::setFieldText(kindField(screenKind()), text);
}
} // namespace

void registerCommands()
{
    Cmd_AddCommand("vr_keyboard_open", open_f);
    Cmd_AddCommand("vr_keyboard_test", test_f);
    Cmd_AddCommand("vr_keyboard_reset", reset_f);
    Cmd_AddCommand("vr_keyboard_info", info_f);
}

} // namespace qvr::vkeyboard
