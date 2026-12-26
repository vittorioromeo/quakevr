// vr_loadoutstudio.cpp -- the Loadout Rules window (vr_loadoutstudio.hpp).

#include "vr_loadoutstudio.hpp"

#include "q_stdinc.h"
#include "q_types.h"
#include "q_defs.h"
#include "cmd.h"
#include "common.h"
#include "console.h"
#include "input.h"
#include "keys.h"
#include "keys_seat.h"
#include "menu.h"
#include "strl_fn.h"

#include "SDL_events.h"
#include "SDL_mouse.h"

#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/String/String.hpp"

#include "thirdparty/imgui/imgui.h"
#include "vr_agpose.hpp"
#include "vr_api_host.h"
#include "vr_armourstudio.hpp"
#include "vr_deathstudio.hpp"
#include "vr_device.hpp"
#include "vr_files.hpp"
#include "vr_imgui.hpp"
#include "vr_loadouts.hpp"
#include "vr_map_authority.h"
#include "vr_reloadstudio.hpp"
#include "vr_rigstudio.hpp"
#include "vr_seat.hpp"
#include "vr_studiowalk.hpp"
#include "vr_testkit.hpp"
#include "vr_texstudio.hpp"
#include "vr_waveeditor.hpp"
#include "vr_weaponstudio.hpp"
#include "vr_weatherstudio.hpp"

#include <stdlib.h>
#include <string.h>

namespace qvr::loadoutstudio
{
namespace
{

using loadouts::Arms;
using loadouts::Hand;
using loadouts::Odds;
using loadouts::OddsRequest;
using loadouts::Rule;
using loadouts::Rules;

constexpr int mostUndo       = 200;
constexpr int mostSpots      = 96;
constexpr int lastMapOffered = 12;

constexpr const char* handTitles[] = {"Main weapon", "Sidearm", "Melee weapon", "Both hands"};
constexpr const char* handHelp =
    "Main weapon: the right hand's. Sidearm: the left hand's, if it goes with the right one's (two big guns do not). Melee "
    "weapon: the ogre's and the knights' right hand, a grunt's or an enforcer's left. Both hands: one in each.";

struct Spot
{
    char  name[32]{};
    float x{0.f}, y{0.f};
};

struct Window
{
    bool              signedOn{false}; // in a level (each frame)
    bool              open{false}, askClose{false};
    studiowalk::Keys  walk;
    za::Vector<Rules> undo, redo;
    bool              held{false}; // a slider is held: its whole drag is one change
    int               kind{0};     // the tab shown
    int               pickTab{-1}; // the tab to go to
    int               chosen{-1};  // the rule edited
    char              said[160]{};
    // the odds
    Odds odds[loadouts::skillCount];
    int  oddsKind{-1}; // the kind they are of
    int  map{5};
    Arms arms{Arms::All};
    int  opening{0}; // counted: each asks for its own
    // the test's clicks
    int   spotCount{0};
    Spot  spots[mostSpots];
    char  clickName[32]{};
    int   clickPhase{0};
    float clickX{0.f}, clickY{0.f};
#ifndef QVR_RELEASE
    int            test{0}; // the step, 0: not running
    testkit::Tally tally;
    byte*          fileWas{nullptr};
    za::String     wanted; // the rules saved, as text
#endif
};
mem::Device<Window> win;

void step(za::Vector<Rules>& from, za::Vector<Rules>& into)
{
    if (!from.empty())
    {
        into.pushBack(loadouts::current());
        loadouts::set(from.back());
        from.popBack();
    }
}

void noteSpot(const char* name)
{
    if (win.clickPhase == 1 && !ImGui::IsItemVisible() && !strcmp(name, win.clickName))
    {
        ImGui::SetScrollHereY(); // (the test's: scrolled to, as he would)
    }
    if (win.spotCount < mostSpots)
    {
        const ImVec2 a = ImGui::GetItemRectMin(), b = ImGui::GetItemRectMax();
        Spot&        s = win.spots[win.spotCount++];
        q_strlcpy(s.name, name, sizeof(s.name));
        s.x = (a.x + b.x) * 0.5f;
        s.y = (a.y + b.y) * 0.5f;
    }
}

void tip(const char* text)
{
    if (ImGui::IsItemHovered(ImGuiHoveredFlags_DelayShort | ImGuiHoveredFlags_AllowWhenDisabled))
    {
        ImGui::SetNextWindowSize(ImVec2{380.f, 0.f});
        ImGui::BeginTooltip();
        ImGui::TextWrapped("%s", text);
        ImGui::EndTooltip();
    }
}

[[nodiscard]] bool button(const char* label, const char* help, bool enabled = true)
{
    ImGui::BeginDisabled(!enabled);
    const bool pressed = ImGui::Button(label);
    ImGui::EndDisabled();
    noteSpot(label);
    tip(help);
    return pressed;
}

// ---- A rule's pickers -------------------------------------------------------------------------------------------------

// `weapon`: a row of the weapons' table, or -1 (`any`) and, with `none`, emptyHanded.
void weaponPicker(const char* label, int& weapon, const char* any, const char* none, bool meleeOnly, const char* help)
{
    ImGui::SetNextItemWidth(250.f);
    const char* const shown  = weapon >= 0                       ? loadouts::weaponTitle(weapon)
                               : weapon == loadouts::emptyHanded ? none
                                                                 : any;
    const bool        opened = ImGui::BeginCombo(label, shown, ImGuiComboFlags_HeightLarge);
    if (opened)
    {
        if (any && ImGui::Selectable(any, weapon == loadouts::anyWeapon))
        {
            weapon = loadouts::anyWeapon;
        }
        if (none && ImGui::Selectable(none, weapon == loadouts::emptyHanded))
        {
            weapon = loadouts::emptyHanded;
        }
        for (const bool melee : {false, true})
        {
            if (!melee && meleeOnly)
            {
                continue;
            }
            ImGui::SeparatorText(melee ? "Melee" : "Guns");
            for (int i = 0; i < loadouts::weaponCount(); i++)
            {
                if (loadouts::weaponMelee(i) != melee)
                {
                    continue;
                }
                ImGui::PushID(i);
                if (ImGui::Selectable(loadouts::weaponTitle(i), i == weapon))
                {
                    weapon = i;
                }
                ImGui::PopID();
                if (win.clickPhase > 0 && win.clickName[0] == '=' && !strcmp(win.clickName + 1, loadouts::weaponKey(i)))
                {
                    noteSpot(win.clickName);
                }
            }
        }
        ImGui::EndCombo();
    }
    else
    {
        noteSpot(label);
        tip(help);
    }
}

void skillPicker(const char* label, int& skill)
{
    ImGui::SetNextItemWidth(120.f);
    if (ImGui::BeginCombo(label, loadouts::skillTitle(skill)))
    {
        for (int s = 0; s < loadouts::skillCount; s++)
        {
            if (ImGui::Selectable(loadouts::skillTitle(s), s == skill))
            {
                skill = s;
            }
        }
        ImGui::EndCombo();
    }
}

void mapPicker(const char* label, int& map, const char* any)
{
    ImGui::SetNextItemWidth(120.f);
    if (ImGui::BeginCombo(label, map > 0 ? va("Map %d", map) : any))
    {
        for (int m = 0; m <= lastMapOffered; m++)
        {
            if (ImGui::Selectable(m > 0 ? va("Map %d", m) : any, m == map))
            {
                map = m;
            }
        }
        ImGui::EndCombo();
    }
}

void editRule(Rule& r)
{
    ImGui::SetNextItemWidth(250.f);
    const int hand = static_cast<int>(r.hand);
    if (ImGui::BeginCombo("Hand", handTitles[hand]))
    {
        for (int h = 0; h < static_cast<int>(Hand::Count); h++)
        {
            if (ImGui::Selectable(handTitles[h], h == hand))
            {
                r.hand = static_cast<Hand>(h);
            }
        }
        ImGui::EndCombo();
    }
    tip(handHelp);
    if (r.hand == Hand::Melee && !loadouts::weaponMelee(r.weapon))
    {
        r.weapon = loadouts::weaponOfKey("axe"); // (a gun is no melee weapon)
    }
    ImGui::SameLine(380.f);
    weaponPicker("Weapon", r.weapon, nullptr, nullptr, r.hand == Hand::Melee, "What they hold when the rule hits.");

    ImGui::SetNextItemWidth(250.f);
    ImGui::SliderFloat("On Easy", &r.chance, 0.f, 100.f, "%.0f%%", ImGuiSliderFlags_AlwaysClamp);
    noteSpot("On Easy");
    tip("How many of them it hits on Easy, of those no rule above has given that hand a weapon. Ctrl+click to type it.");
    ImGui::SameLine(380.f);
    ImGui::SetNextItemWidth(250.f);
    ImGui::SliderFloat("More on Nightmare", &r.harder, -100.f, 100.f, "%+.0f%%", ImGuiSliderFlags_AlwaysClamp);
    tip("Added on Nightmare; a third of it on Normal, two thirds on Hard.");

    ImGui::TextDisabled("Only when (all that are set):");
    weaponPicker("Eligible for",
                 r.eligible,
                 "(not asked)",
                 nullptr,
                 false,
                 "A player is eligible for this weapon: they have it, or have earned it. As for the replacements' own picks; "
                 "Wild Weaponry makes them all eligible.");
    ImGui::SameLine(380.f);
    weaponPicker("Owns", r.owns, "(not asked)", nullptr, false, "A player has this weapon right now.");
    weaponPicker("Instead of",
                 r.instead,
                 "(not asked)",
                 "Nothing (an empty hand)",
                 false,
                 "What that hand would hold with no rule: the map's enemy's own weapon, or the one the settings gave it.");
    mapPicker("From", r.mapFrom, "Any map");
    tip("The map's number in its episode: e1m4 is map 4.");
    ImGui::SameLine();
    mapPicker("To", r.mapTo, "The last");
    if (r.mapTo > 0 && r.mapFrom > r.mapTo)
    {
        r.mapTo = r.mapFrom;
    }
    ImGui::SameLine(380.f);
    skillPicker("to##skillfrom", r.skillFrom);
    ImGui::SameLine();
    skillPicker("Skill", r.skillTo);
    r.skillTo = za::max(r.skillFrom, r.skillTo);
}

// ---- The odds ---------------------------------------------------------------------------------------------------------

[[nodiscard]] OddsRequest wantedOdds()
{
    return {.kind = win.kind, .map = win.map, .arms = win.arms, .opening = win.opening};
}

// The server asked for what the window shows, and what it has answered read back: a frame or more later. Till then the
// odds shown stay (a slider dragged does not blink), but never another kind's.
void refreshOdds()
{
    if (win.oddsKind != win.kind)
    {
        win.oddsKind = win.kind;
        for (Odds& o : win.odds)
        {
            o = Odds{};
        }
    }
    if (VR_HostsWorld())
    {
        loadouts::askOdds(wantedOdds());
        (void)loadouts::readOdds(wantedOdds(), win.odds);
    }
}

[[nodiscard]] float share(int count, int skill)
{
    return static_cast<float>(count) * 100.f / static_cast<float>(za::max(1, win.odds[skill].rolls));
}

void oddsRows(const char* title, const int (Odds::*hand)[loadouts::mostWeapons + 1])
{
    ImGui::TableNextRow();
    ImGui::TableNextColumn();
    ImGui::TextDisabled("%s", title);
    const int count = loadouts::weaponCount();
    for (int i = 0; i <= count; i++)
    {
        int most = 0;
        for (const Odds& o : win.odds)
        {
            most = za::max(most, (o.*hand)[i]);
        }
        if (most == 0)
        {
            continue;
        }
        ImGui::TableNextRow();
        ImGui::TableNextColumn();
        ImGui::Text("  %s", i < count ? loadouts::weaponTitle(i) : "Nothing");
        for (int s = 0; s < loadouts::skillCount; s++)
        {
            ImGui::TableNextColumn();
            const float percent = share((win.odds[s].*hand)[i], s);
            percent > 0.f ? ImGui::Text("%.1f%%", static_cast<double>(percent)) : ImGui::TextDisabled("-");
        }
    }
}

void drawOdds()
{
    ImGui::SeparatorText(va("What %s spawn with", agpose::kindsName(win.kind)));
    ImGui::SetNextItemWidth(150.f);
    ImGui::SliderInt("##map", &win.map, 1, lastMapOffered, "Map %d");
    tip("The map's number in its episode, for these odds.");
    ImGui::SameLine();
    ImGui::SetNextItemWidth(320.f);
    constexpr const char* armsTitles[] = {"The players' weapons right now",
                                          "Players with every weapon",
                                          "Players with their first weapons"};
    int                   arms         = static_cast<int>(win.arms);
    if (ImGui::Combo("##arms", &arms, armsTitles, 3))
    {
        win.arms = static_cast<Arms>(arms);
    }
    tip("What the odds take the players to have and be eligible for.");
    if (!VR_HostsWorld())
    {
        ImGui::TextWrapped(
            "No odds here: the game that runs the map rolls them, and this one is another computer's. Its own "
            "rules count there, not these.");
        return;
    }
    if (win.odds[0].rolls == 0)
    {
        ImGui::TextDisabled("Rolling...");
        return;
    }
    ImGui::SameLine();
    ImGui::TextDisabled("(%d rolled)", win.odds[0].rolls);
    if (ImGui::BeginTable("odds", 1 + loadouts::skillCount, ImGuiTableFlags_RowBg | ImGuiTableFlags_BordersInnerV))
    {
        ImGui::TableSetupColumn("", ImGuiTableColumnFlags_WidthStretch, 2.4f);
        for (int s = 0; s < loadouts::skillCount; s++)
        {
            ImGui::TableSetupColumn(loadouts::skillTitle(s), ImGuiTableColumnFlags_WidthStretch, 1.f);
        }
        ImGui::TableHeadersRow();
        ImGui::TableNextRow();
        ImGui::TableNextColumn();
        ImGui::TextUnformatted("No rule hits: their usual weapons");
        for (int s = 0; s < loadouts::skillCount; s++)
        {
            ImGui::TableNextColumn();
            ImGui::Text("%.1f%%", static_cast<double>(share(win.odds[s].usual, s)));
        }
        oddsRows("Right hand", &Odds::right);
        oddsRows("Left hand", &Odds::left);
        ImGui::EndTable();
    }
}

// ---- The window -------------------------------------------------------------------------------------------------------

void fileRow()
{
    if (button("Save", "Written to data/loadouts.txt: the rules of every kind, from now on."))
    {
        q_strlcpy(win.said, loadouts::save() ? "Saved" : "data/loadouts.txt could not be written", sizeof(win.said));
    }
    ImGui::SameLine();
    Rules read;
    if (button("Revert", "Every kind's rules back to what data/loadouts.txt says.") && loadouts::readFile(false, read))
    {
        loadouts::set(read);
    }
    ImGui::SameLine();
    if (button("Defaults", "Every kind's rules as they came with the game. Not written until you Save.") &&
        loadouts::readFile(true, read))
    {
        loadouts::set(read);
    }
    ImGui::SameLine();
    if (button("Undo", "Ctrl+Z", !win.undo.empty()))
    {
        step(win.undo, win.redo);
    }
    ImGui::SameLine();
    if (button("Redo", "Ctrl+Y", !win.redo.empty()))
    {
        step(win.redo, win.undo);
    }
    ImGui::SameLine();
    ImGui::TextDisabled("%s", !loadouts::matchesFile() ? "Changed, not saved" : win.said[0] ? win.said : "As saved");
    const ImGuiIO& io = ImGui::GetIO();
    if (io.KeyCtrl && !io.WantTextInput)
    {
        if (ImGui::IsKeyPressed(ImGuiKey_Z, false))
        {
            step(win.undo, win.redo);
        }
        if (ImGui::IsKeyPressed(ImGuiKey_Y, false))
        {
            step(win.redo, win.undo);
        }
    }
}

// The tab's rules, one under the other: its words, its odds, and the pickers of the one chosen.
void drawRules(int kind, za::Vector<Rule>& rules)
{
    enum class Do
    {
        Nothing,
        Up,
        Down,
        Copy,
        Remove
    };
    Do  what = Do::Nothing;
    int on   = -1;
    for (int i = 0; i < static_cast<int>(rules.size()); i++)
    {
        Rule& r = rules[static_cast<za::SizeT>(i)];
        ImGui::PushID(i);
        ImGui::Separator();
        const bool edited = win.chosen == i;
        ImGui::PushTextWrapPos(ImGui::GetCursorPosX() + ImGui::GetContentRegionAvail().x - 8.f);
        const ImVec2     at = ImGui::GetCursorPos();
        const za::String words{va("%d.  %s", i + 1, loadouts::sentence(kind, r).cStr())};
        const float high = ImGui::CalcTextSize(words.cStr(), nullptr, false, ImGui::GetContentRegionAvail().x - 8.f).y;
        if (ImGui::Selectable("##rule", edited, 0, ImVec2{0.f, high}))
        {
            win.chosen = edited ? -1 : i;
        }
        noteSpot(va("rule %d", i + 1));
        tip("Click to change it.");
        ImGui::SetCursorPos(at);
        ImGui::TextUnformatted(words.cStr());
        ImGui::PopTextWrapPos();
        const Odds* const o = win.odds;
        if (o[0].rolls > 0)
        {
            ImGui::TextDisabled("     It arms %.1f%% on Easy, %.1f%% on Normal, %.1f%% on Hard, %.1f%% on Nightmare",
                                static_cast<double>(share(o[0].rule[i], 0)),
                                static_cast<double>(share(o[1].rule[i], 1)),
                                static_cast<double>(share(o[2].rule[i], 2)),
                                static_cast<double>(share(o[3].rule[i], 3)));
        }
        if (edited)
        {
            ImGui::Indent(24.f);
            editRule(r);
            const auto act = [&](const char* label, const char* help, Do does, bool enabled)
            {
                if (button(label, help, enabled))
                {
                    what = does;
                    on   = i;
                }
                ImGui::SameLine();
            };
            act("Move Up", "Tried before the one above it.", Do::Up, i > 0);
            act("Move Down", "Tried after the one below it.", Do::Down, i + 1 < static_cast<int>(rules.size()));
            act("Copy", "Another one like it, under it.", Do::Copy, static_cast<int>(rules.size()) < loadouts::mostRules);
            act("Remove", "Undo brings it back.", Do::Remove, true);
            ImGui::NewLine();
            ImGui::Unindent(24.f);
        }
        ImGui::PopID();
    }
    ImGui::Separator();
    if (button("Add a Rule", "A new one at the end, to change as you like.", static_cast<int>(rules.size()) < loadouts::mostRules))
    {
        Rule r;
        r.hand   = Hand::Main;
        r.weapon = loadouts::weaponOfKey("shotgun");
        r.chance = 10.f;
        rules.pushBack(r);
        win.chosen = static_cast<int>(rules.size()) - 1;
    }
    if (what == Do::Nothing)
    {
        return;
    }
    // (the list made anew in its new order)
    za::Vector<Rule> made;
    const int        other = what == Do::Up ? on - 1 : what == Do::Down ? on + 1 : on;
    for (int i = 0; i < static_cast<int>(rules.size()); i++)
    {
        if (what == Do::Remove && i == on)
        {
            continue;
        }
        const int from = what == Do::Copy || what == Do::Remove ? i : i == on ? other : i == other ? on : i;
        made.pushBack(rules[static_cast<za::SizeT>(from)]);
        if (what == Do::Copy && i == on)
        {
            made.pushBack(rules[static_cast<za::SizeT>(i)]);
        }
    }
    rules      = made;
    win.chosen = what == Do::Remove ? -1 : what == Do::Copy ? on + 1 : other;
}

void drawWindow()
{
    win.spotCount   = 0;
    const ImVec2 ds = ImGui::GetIO().DisplaySize;
    ImGui::SetNextWindowPos(ImVec2{16.f, 16.f}, ImGuiCond_Appearing);
    ImGui::SetNextWindowSize(ImVec2{za::min(840.f, ds.x - 32.f), za::min(1000.f, ds.y - 32.f)}, ImGuiCond_Appearing);
    bool       keep  = true;
    const bool shown = ImGui::Begin("Loadout Rules", &keep, ImGuiWindowFlags_NoSavedSettings);
    if (!keep || (ImGui::IsKeyPressed(ImGuiKey_Escape, false) && !ImGui::GetIO().WantTextInput &&
                  !ImGui::IsPopupOpen(nullptr, ImGuiPopupFlags_AnyPopupId | ImGuiPopupFlags_AnyPopupLevel)))
    {
        win.askClose = true; // (closed after ImGui::End, never from inside the window)
    }
    if (shown)
    {
        fileRow();
        ImGui::TextWrapped(
            "What an armed humanoid a map spawns may hold instead of its usual weapon. A kind's rules are tried from the top; the "
            "first that hits fills that hand. They count from the next map load; a weapon a map gives itself is never changed.");
        if (ImGui::BeginTabBar("kinds"))
        {
            for (int kind = 0; kind < loadouts::kindCount; kind++)
            {
                const int  count = static_cast<int>(loadouts::of(kind).size());
                const bool go    = win.pickTab == kind;
                // (the title may change with the count, its id does not)
                const za::String title{count > 0 ? va("%s (%d)###%d", agpose::kindTitle(kind), count, kind)
                                                 : va("%s###%d", agpose::kindTitle(kind), kind)};
                const bool on = ImGui::BeginTabItem(title.cStr(), nullptr, go ? ImGuiTabItemFlags_SetSelected : 0);
                noteSpot(va("tab %d", kind));
                if (!on)
                {
                    continue;
                }
                if (win.kind != kind && win.pickTab < 0)
                {
                    win.kind   = kind;
                    win.chosen = -1;
                }
                if (go)
                {
                    win.kind    = kind;
                    win.pickTab = -1;
                }
                if (ImGui::BeginChild("rules"))
                {
                    Rules now = loadouts::current();
                    if (now.kinds[kind].empty())
                    {
                        ImGui::TextDisabled("No rules: they hold what the settings and the map give them.");
                    }
                    drawRules(kind, now.kinds[kind]);
                    if (!loadouts::same(now, loadouts::current()))
                    {
                        loadouts::set(now);
                    }
                    ImGui::Spacing();
                    drawOdds();
                }
                ImGui::EndChild();
                ImGui::EndTabItem();
            }
            ImGui::EndTabBar();
        }
    }
    ImGui::End();
}

// The window drawn, whatever it changed in one undo (a slider's whole drag one).
void drawAndRemember()
{
    const Rules     before = loadouts::current();
    const za::SizeT undos = win.undo.size(), redos = win.redo.size();
    drawWindow();
    const bool stepped = win.undo.size() != undos || win.redo.size() != redos;
    if (!stepped && !loadouts::same(before, loadouts::current()))
    {
        if (!win.held)
        {
            if (win.undo.size() >= static_cast<za::SizeT>(mostUndo))
            {
                win.undo.erase(win.undo.begin());
            }
            win.undo.pushBack(before);
        }
        win.redo.clear();
        win.said[0] = '\0';
        win.held    = ImGui::IsAnyItemActive();
    }
    win.held = win.held && ImGui::IsAnyItemActive();
}

[[nodiscard]] bool otherTool()
{
    return rigstudio::active() || waveeditor::shown() || waveeditor::holds() || weaponstudio::active() ||
           armourstudio::windowOpen() || reloadstudio::open() || deathstudio::open() || texstudio::open() ||
           weatherstudio::open();
}

void openWindow()
{
    if (win.open || seat::devToolRefused("loadoutstudio"))
    {
        return;
    }
    if (VR_IsActive())
    {
        Con_Printf(
            "loadoutstudio: the Loadout Rules window is flat-screen only (start the game with -flatscreenmode); in VR, "
            "edit data/loadouts.txt and vr_loadouts_reload\n");
        return;
    }
    if (!win.signedOn)
    {
        Con_Printf("loadoutstudio: load a map first\n");
        return;
    }
    if (otherTool())
    {
        Con_Printf("loadoutstudio: close the other ImGui tool first\n");
        return;
    }
    if (!imgui::ensure())
    {
        Con_Printf("loadoutstudio: ImGui could not be started\n");
        return;
    }
    win.open     = true;
    win.askClose = false;
    win.said[0]  = '\0';
    win.oddsKind = -1; // (the last opening's odds gone)
    win.opening++;
    win.pickTab = win.pickTab < 0 ? win.kind : win.pickTab;
    Key_ClearStates(); // (keys held as it opens let go: their releases go to the window)
    key_dest = key_game;
    m_state  = m_none;
    Con_Printf("loadoutstudio: window open -- vr_loadoutstudio toggles it, Escape or its X closes it\n");
}

void closeWindow()
{
    if (!win.open)
    {
        return;
    }
    studiowalk::stop(win.walk);
    win.open = win.askClose = win.held = false;
    win.clickPhase                     = 0;
    win.undo.clear();
    win.redo.clear();
    imgui::want(false);
    IN_Activate();
    Con_Printf("loadoutstudio: window closed\n");
}

#ifndef QVR_RELEASE

// ---- Its test ---------------------------------------------------------------------------------------------------------

// The mouse put on the widget of this name and pressed (several frames: false until it is done; one that isn't there is
// done at once, `found` false). 1: found (scrolled to) -> 2: found again -> 3: the mouse there -> 4: pressed -> 5: let go.
[[nodiscard]] bool click(const char* name, bool& found)
{
    if (win.clickPhase == 0)
    {
        q_strlcpy(win.clickName, name, sizeof(win.clickName));
        win.clickPhase = 1;
        return false;
    }
    if (win.clickPhase <= 2)
    {
        found = false;
        for (int i = 0; i < win.spotCount; i++)
        {
            if (!strcmp(win.spots[i].name, name))
            {
                win.clickX = win.spots[i].x;
                win.clickY = win.spots[i].y;
                found      = true;
            }
        }
        if (!found || !win.open)
        {
            win.clickPhase = 0;
            return true;
        }
    }
    if (++win.clickPhase > 6)
    {
        found          = true; // (it was there to press: above)
        win.clickPhase = 0;
        return true;
    }
    return false;
}

void check(bool ok, const char* what)
{
    win.tally.check(ok);
    Con_Printf("loadoutstudio_test: %s %s\n", ok ? "PASS" : "FAIL", what);
}

[[nodiscard]] za::String textNow()
{
    return loadouts::text(loadouts::current());
}

constexpr int ogreTab = 6;

// The clicks, one after the other, and what is checked after each.
struct TestClick
{
    const char* name;
    bool (*ok)();
    const char* what;
};
[[nodiscard]] bool gives(const Rule& rule, const char* weapon)
{
    return rule.weapon == loadouts::weaponOfKey(weapon);
}
[[nodiscard]] const za::Vector<Rule>& ogres()
{
    return loadouts::of(ogreTab);
}
constexpr TestClick testClicks[] = {
    {"Defaults", [] { return ogres().size() >= 3; }, "Defaults: the shipped ogre rules"},
    {"tab 6", [] { return win.kind == ogreTab; }, "the ogre's tab"},
    {"Add a Rule",
     [] { return win.chosen == static_cast<int>(ogres().size()) - 1 && ogres().back().chance == 10.f; },
     "a rule added, chosen"},
    {"Weapon", [] { return true; }, "its weapons listed"},
    {"=lightning", [] { return gives(ogres().back(), "lightning"); }, "its weapon picked from the list"},
    {"Move Up",
     [] { return gives(ogres()[ogres().size() - 2], "lightning") && win.chosen == static_cast<int>(ogres().size()) - 2; },
     "moved up one"},
    {"rule 1", [] { return win.chosen == 0; }, "the first rule chosen"},
    {"Remove", [] { return !gives(ogres()[0], "drill") && !loadouts::matchesFile(); }, "the first rule (the drill) removed"},
    {"Undo", [] { return gives(ogres()[0], "drill"); }, "Undo brings it back"},
    {"Redo", [] { return !gives(ogres()[0], "drill"); }, "Redo removes it again"},
    {"Save",
     []
{
    win.wanted = textNow();
    loadouts::set({});
    return loadouts::load() && textNow() == win.wanted;
},
     "saved, forgotten and read from the file: the same rules"},
    {"Defaults", [] { return !(textNow() == win.wanted) && !loadouts::matchesFile(); }, "Defaults: the shipped rules, not saved"},
    {"Revert", [] { return textNow() == win.wanted && loadouts::matchesFile(); }, "Revert: the saved ones"},
};
constexpr int testClickCount = static_cast<int>(sizeof(testClicks) / sizeof(testClicks[0]));

void startTest()
{
    openWindow();
    if (!win.open)
    {
        testkit::verdict("loadoutstudio_test", 0, 1); // (no window)
        return;
    }
    free(win.fileWas);
    win.fileWas = COM_LoadMallocFile("data/loadouts.txt", nullptr);
    win.tally.reset();
    win.test = 1;
}

void testFrame()
{
    if (win.test <= 0)
    {
        return;
    }
    if (win.test <= testClickCount)
    {
        const TestClick& c     = testClicks[win.test - 1];
        bool             found = false;
        if (!click(c.name, found))
        {
            return;
        }
        check(found && c.ok(), found ? c.what : va("%s: no \"%s\" in the window", c.what, c.name));
        win.test++;
        return;
    }
    if (win.odds[0].rolls < loadouts::oddsRolls && win.test++ < 600)
    {
        return; // (the odds of the rules shown)
    }
    int counted = 0;
    for (const int n : win.odds[3].left)
    {
        counted += n;
    }
    // (an answer to another question, or to other rules, is never read as this one's)
    Odds        other[loadouts::skillCount];
    OddsRequest question = wantedOdds();
    const bool  mine     = loadouts::readOdds(question, other);
    question.map++;
    const bool another = loadouts::readOdds(question, other);
    loadouts::set(Rules{loadouts::current()});
    const bool stale = loadouts::readOdds(wantedOdds(), other);
    check(mine && !another && !stale, "odds read for their own request and rules only");
    check(win.odds[0].rolls >= loadouts::oddsRolls && counted == win.odds[3].rolls,
          va("the odds rolled: %d a skill", win.odds[0].rolls));
    // (the file as it was, byte for byte)
    char path[MAX_OSPATH];
    if (win.fileWas)
    {
        check(files::writeBytes(files::quakevrWritePath("data/loadouts.txt", path, sizeof(path)),
                                win.fileWas,
                                strlen(reinterpret_cast<const char*>(win.fileWas))),
              "the file put back");
        free(win.fileWas);
        win.fileWas = nullptr;
    }
    (void)loadouts::load();
    win.tally.verdict("loadoutstudio_test");
    win.test = 0;
}

#endif

void loadoutstudio_f()
{
    const char* sub = Cmd_Argc() > 1 ? Cmd_Argv(1) : "toggle";
#ifndef QVR_RELEASE
    if (!strcmp(sub, "test"))
    {
        startTest();
        return;
    }
#endif
    for (int kind = 0; kind < loadouts::kindCount; kind++)
    {
        if (!q_strcasecmp(sub, agpose::kindName(kind)))
        {
            win.pickTab = kind;
            win.kind    = kind;
            win.chosen  = Cmd_Argc() > 2 ? atoi(Cmd_Argv(2)) - 1 : -1; // (a rule by its number, its pickers open)
        }
    }
    if (!strcmp(sub, "close") || (!strcmp(sub, "toggle") && win.open))
    {
        closeWindow();
    }
    else
    {
        openWindow();
    }
}

} // namespace

void init()
{
    Cmd_AddCommand("vr_loadoutstudio", loadoutstudio_f);
}

void frame(const bool signedOn)
{
    win.signedOn = signedOn;
    if (!win.open)
    {
        return;
    }
    if (VR_IsActive() || otherTool() || !win.signedOn)
    {
        closeWindow(); // (a headset session started, another tool opened, or the map went)
        return;
    }
    imgui::setPanel({}, 0, 0, 1.f); // (the screen only: no headset panel)
    imgui::want(true);
    if (win.clickPhase > 0)
    {
        imgui::feedMouse(win.clickX, win.clickY, win.clickPhase == 4, 0.f);
    }
    if (!imgui::beginFrame())
    {
        return;
    }
    if (SDL_GetRelativeMouseMode())
    {
        SDL_SetRelativeMouseMode(SDL_FALSE);
    }
    if (SDL_ShowCursor(SDL_QUERY) != SDL_ENABLE)
    {
        SDL_ShowCursor(SDL_ENABLE);
    }
    studiowalk::frame(win.walk);
    refreshOdds();
    drawAndRemember();
#ifndef QVR_RELEASE
    testFrame();
#endif
    if (win.askClose)
    {
        closeWindow();
    }
}

void shutdown()
{
    closeWindow();
}

bool open()
{
    return win.open;
}

} // namespace qvr::loadoutstudio
