// vr_weatherstudio.cpp -- the Weather Studio's window (vr_weatherstudio.hpp).

#include "vr_weatherstudio.hpp"

#include "q_stdinc.h"
#include "q_types.h"
#include "q_defs.h"
#include "client.h"
#include "cmd.h"
#include "common.h"
#include "console.h"
#include "gl_texmgr.h"
#include "glquake.h"
#include "host.h"
#include "input.h"
#include "keys.h"
#include "keys_seat.h"
#include "menu.h"
#include "render.h"
#include "strl_fn.h"

#include "SDL_events.h"
#include "SDL_mouse.h"

#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"

#include <glm/vec3.hpp>

#include "cvars/vr_cvars_misc_r.hpp"
#include "cvars/vr_cvars_misc_s.hpp"
#include "thirdparty/imgui/imgui.h"
#include "vr_api_host.h"
#include "vr_armourstudio.hpp"
#include "vr_deathstudio.hpp"
#include "vr_geom.hpp"
#include "vr_imgui.hpp"
#include "vr_imgui_qvk.hpp"
#include "vr_lightning.hpp"
#include "vr_rain.hpp"
#include "vr_rainmap.hpp"
#include "vr_rainsound.hpp"
#include "vr_reloadstudio.hpp"
#include "vr_rigstudio.hpp"
#include "vr_seat.hpp"
#include "vr_studiowalk.hpp"
#include "vr_texstudio.hpp"
#include "vr_thundersound.hpp"
#include "vr_waveeditor.hpp"
#include "vr_weaponstudio.hpp"
#include "vr_weather.hpp"
#include "vr_wind.hpp"

#include <string.h>

namespace qvr::weatherstudio
{
namespace
{

using weather::Weather;

constexpr int   MAP_SIDE   = 160;   // texels of the picture from above
constexpr float MAP_REACH  = 900.f; // units from you to its edge
constexpr int   MOST_UNDO  = 200;
constexpr int   MOST_SPOTS = 48;

// A slider's row: the file's key, its name and what it does.
struct Row
{
    const char* key;
    const char* label;
    const char* format;
    const char* help;
};
constexpr Row rainRows[] = {
    {"rain", "Amount", "%.2f", "How much it rains: 0 none, 1 a light rain, 3 a downpour."},
    {"length", "Drop Length", "%.2fx", "How long a drop's streak is, times the usual."},
    {"speed", "Drop Speed", "%.2fx", "How fast the drops fall, times the usual."},
    {"size", "Drop Width", "%.2fx", "How wide the drops are, times the usual (whole pixels on screen)."},
    {"splash", "Splashes", "%.2fx", "The splashes on the ground and the rings on water, times the usual."},
    {"angle", "Slant", "%.0f deg", "How far off straight down it falls, the way the wind blows. The shelter follows it."},
};
constexpr Row wetRows[] = {
    {"wet",
     "Wetness",
     "%.2f",
     "How wet what the rain can reach looks, whatever its texture: darker and glossier; dry under a roof. Works without rain too."},
    {"puddles", "Puddles", "%.2f", "How much water stands in the low parts of the ground, between its stones and in its seams."},
    {"wetdark", "Darkness", "%.2f", "How much darker stone and wood get where they are wet, on this map."},
    {"wetlights", "Reflections", "%.2fx", "How strongly the fires, the lanterns and the moon lie on wet ground, on this map."},
};
constexpr Row windRows[] = {
    {"winddir",
     "Direction",
     "%.0f deg",
     "The way the wind blows to: 0 is +X, 90 is +Y. The rain, the grass, the moss, the trees and the dust follow it."},
};
constexpr Row gustRows[] = {
    {"gust", "Gust Strength", "%.2f", "How hard the wind blows in its gusts, now and then. 0: no gusts."},
    {"gustmin", "Shortest Pause", "%.0f s", "The least time from one gust's end to the next."},
    {"gustmax", "Longest Pause", "%.0f s", "The most time from one gust's end to the next."},
    {"gustlength", "Gust Length", "%.1f s", "How long a gust lasts, about: each from 0.6 to 1.4 times this."},
    {"gustturn", "Gust Turn", "%.0f deg", "How far off the wind's direction a gust may blow, either way."},
};
constexpr Row windRow =
    {"wind",
     "Strength",
     "%.2fx",
     "The steady wind on this map, times the player's own Grass Wind: the grass, the moss, the trees and the dust."};
constexpr Row soundRows[] = {
    {"sound", "Rain Volume", "%.2fx", "How loud the rain is heard, times the usual."},
    {"drops", "Single Drops", "%.2fx", "How often a single drop is heard close by, times the usual. 0: never."},
    {"windsound", "Wind Volume", "%.2fx", "How loud the wind and its gusts are heard, times the usual. 0: silent."},
};
constexpr Row stormRows[] = {
    {"lightning",
     "Flash Strength",
     "%.2f",
     "How strongly lightning lights up the sky and what lies under it. 0: no storm, no thunder."},
    {"flashmin", "Shortest Wait", "%.0f s", "The least time from one strike to the next."},
    {"flashmax", "Longest Wait", "%.0f s", "The most time from one strike to the next."},
    {"strikenear",
     "Nearest",
     "%.1f km",
     "How near it strikes at the nearest. The thunder comes 3 seconds later for each km: under 0.9 km a hard crack, over 2.6 a dull rumble."},
    {"strikefar",
     "Farthest",
     "%.1f km",
     "How far off it strikes at the farthest: dimmer, its bolt smaller, its thunder later and duller."},
    {"bolts", "Bolts", "%.2f", "How many of the strikes show a bolt in the sky: 0 none, 0.5 every other one, 1 all."},
    {"thunder", "Thunder Volume", "%.2fx", "How loud the thunder is, times the usual. 0: silent."},
};

struct Spot
{
    char  name[32]{};
    float x{0.f}, y{0.f};
};

struct Window
{
    bool                open{false}, askClose{false};
    studiowalk::Keys    walk;
    za::Vector<Weather> undo, redo;
    Weather             before; // as it was when the slider held was taken
    char                said[160]{};
    // the picture from above
    qvk_image           tex{};
    za::Vector<za::U32> texels;
    double              drawnAt{-1.0};
    int                 sheltered{0}, rained{0};
    // the GPU's time of the rain: two marks round it a view, read when they are ready
    int   spotCount{0};
    Spot  spots[MOST_SPOTS];
    char  scrollTo[32]{}; // the row to bring into view once (vr_weatherstudio <row>)
    char  clickName[32]{};
    int   clickPhase{0};
    float clickX{0.f}, clickY{0.f};
};
Window win; // seat-shared: the one desktop window

[[nodiscard]] const weather::Key* keyNamed(const char* name)
{
    int                 n    = 0;
    const weather::Key* keys = weather::keys(n);
    for (int i = 0; i < n; ++i)
    {
        if (!strcmp(keys[i].name, name))
        {
            return &keys[i];
        }
    }
    return nullptr;
}

void remember(const Weather& was)
{
    if (win.undo.size() >= static_cast<za::SizeT>(MOST_UNDO))
    {
        win.undo.erase(win.undo.begin());
    }
    win.undo.pushBack(was);
    win.redo.clear();
}

// One change made at once (a button's).
void change(const Weather& to)
{
    if (!weather::same(to, weather::now()))
    {
        remember(weather::now());
        weather::set(to);
    }
}

void step(za::Vector<Weather>& from, za::Vector<Weather>& into)
{
    if (!from.empty())
    {
        into.pushBack(weather::now());
        weather::set(from.back());
        from.popBack();
    }
}

void noteSpot(const char* name)
{
    const bool asked = !strcmp(name, win.scrollTo);
    if (asked || (win.clickPhase == 1 && !strcmp(name, win.clickName))) // (the test's: scrolled to, as he would)
    {
        if (!ImGui::IsItemVisible())
        {
            ImGui::SetScrollHereY();
        }
        else if (asked)
        {
            win.scrollTo[0] = '\0'; // (there: from now on the scrolling is yours)
        }
    }
    if (win.spotCount < MOST_SPOTS)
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
    if (ImGui::IsItemHovered(ImGuiHoveredFlags_DelayShort))
    {
        ImGui::SetNextWindowSize(ImVec2{380.f, 0.f});
        ImGui::BeginTooltip();
        ImGui::TextWrapped("%s", text);
        ImGui::EndTooltip();
    }
}

[[nodiscard]] bool button(const char* label, const char* help)
{
    const bool pressed = ImGui::Button(label);
    noteSpot(label);
    tip(help);
    return pressed;
}

void slider(const Row& row)
{
    const weather::Key* k = keyNamed(row.key);
    if (!k)
    {
        return;
    }
    Weather w = weather::now();
    if (w.*(k->value) < 0.f && (k->value == &Weather::wetDark || k->value == &Weather::wetLights))
    {
        w.*(k->value) = k->value == &Weather::wetDark ? weather::wetDark() : weather::wetLights(); // (not set: everyone's)
    }
    ImGui::SetNextItemWidth(230.f);
    const bool moved = ImGui::SliderFloat(row.label, &(w.*(k->value)), za::max(k->lo, 0.f), k->hi, row.format, ImGuiSliderFlags_AlwaysClamp);
    if (ImGui::IsItemActivated())
    {
        win.before = weather::now();
    }
    noteSpot(row.key);
    tip(row.help);
    if (moved)
    {
        weather::set(w);
    }
    if (ImGui::IsItemDeactivatedAfterEdit() && !weather::same(win.before, weather::now()))
    {
        remember(win.before);
    }
}

// ---- The shelter from above -------------------------------------------------------------------------------------------

void drawMap()
{
    const glm::vec3 eye  = geom::vec(r_refdef.vieworg);
    const float     cell = MAP_REACH * 2.f / static_cast<float>(MAP_SIDE);
    if (win.drawnAt < 0.0 || realtime < win.drawnAt || realtime - win.drawnAt > 0.25)
    {
        win.drawnAt = realtime;
        win.texels.resize(static_cast<za::SizeT>(MAP_SIDE) * MAP_SIDE);
        win.sheltered = win.rained = 0;
        for (int y = 0; y < MAP_SIDE; ++y)
        {
            for (int x = 0; x < MAP_SIDE; ++x)
            {
                // (north up: +Y at the top)
                const glm::vec3 p{eye.x - MAP_REACH + (static_cast<float>(x) + 0.5f) * cell,
                                  eye.y + MAP_REACH - (static_cast<float>(y) + 0.5f) * cell,
                                  eye.z};
                rainmap::Fall   f;
                za::U32         c = 0xff181818u; // (ABGR) nothing falls there at all
                if (rainmap::fallAt(p, f))
                {
                    const bool roof = p.z < f.bottom - 8.f && f.bottom - p.z < 800.f;
                    win.sheltered += roof ? 1 : 0;
                    win.rained += roof ? 0 : 1;
                    const float up = za::clamp(0.75f + (f.bottom - (eye.z - 56.f)) * 0.0012f, 0.35f, 1.f);
                    const auto  on = [up](int v) { return static_cast<za::U32>(static_cast<float>(v) * up); };
                    c              = roof       ? 0xff000000u | on(60) << 16 | on(130) << 8 | on(230)
                                     : f.liquid ? 0xff000000u | on(170) << 16 | on(90) << 8 | on(40)
                                                : 0xff000000u | on(120) << 16 | on(125) << 8 | on(110);
                }
                win.texels[static_cast<za::SizeT>(y * MAP_SIDE + x)] = c;
            }
        }
        const qvk_image_desc desc{.name = "weather studio map", .format = QVK_RGBA8, .width = MAP_SIDE, .height = MAP_SIDE};
        qvk_image_ensure(&win.tex, &desc);
        qvk_image_write(win.tex, 0, 0, {0, 0, MAP_SIDE, MAP_SIDE}, win.texels.data(), 0);
    }
    constexpr float side = 320.f;
    const ImVec2    a    = ImGui::GetCursorScreenPos();
    ImGui::Image(imgui::texture(win.tex), ImVec2{side, side});
    noteSpot("map");
    tip("The map from above, you in the middle. Orange: under a roof, dry where you stand. Grey and blue: rained on, "
        "ground and water. Dark: no sky over it.");
    ImDrawList*  list = ImGui::GetWindowDrawList();
    const ImVec2 mid{a.x + side * 0.5f, a.y + side * 0.5f};
    const float  yaw = cl.viewangles[YAW] * 0.0174533f;
    list->AddCircleFilled(mid, 4.f, IM_COL32(255, 255, 255, 255));
    list->AddLine(mid, ImVec2{mid.x + za::cos(yaw) * 16.f, mid.y - za::sin(yaw) * 16.f}, IM_COL32(255, 255, 255, 255), 2.f);
    const float  wind = weather::now().windDir * 0.0174533f;
    const ImVec2 from{a.x + 26.f, a.y + 26.f};
    const ImVec2 to{from.x + za::cos(wind) * 18.f, from.y - za::sin(wind) * 18.f};
    list->AddLine(from, to, IM_COL32(140, 220, 255, 255), 2.f);
    list->AddCircleFilled(to, 3.f, IM_COL32(140, 220, 255, 255));
}

// ---- The window -------------------------------------------------------------------------------------------------------

void saveRow()
{
    const bool changed = []
    {
        const weather::Entry* own = weather::find(weather::campaign(), weather::map());
        const weather::Entry* all = own ? own : weather::find(weather::campaign(), "*");
        return !weather::same(all ? all->weather : Weather{}, weather::now());
    }();
    ImGui::TextUnformatted(changed ? "Changed, not saved" : "As saved");
    if (button("Save for This Map", "Written to data/weather.txt: this map has it from now on, at every load."))
    {
        q_snprintf(win.said,
                   sizeof(win.said),
                   weather::save(false) ? "Saved for %s" : "%s could not be written",
                   weather::map());
    }
    ImGui::SameLine();
    if (button("Save for the Campaign",
               "Written to data/weather.txt for every map of this campaign that has no line of its own."))
    {
        q_snprintf(win.said,
                   sizeof(win.said),
                   weather::save(true) ? "Saved for all of %s" : "%s could not be written",
                   weather::campaign());
    }
    if (weather::ownEntry())
    {
        ImGui::SameLine();
        if (button("Forget This Map's", "Takes this map's line out of data/weather.txt: the campaign's (or none) applies."))
        {
            const Weather was = weather::now();
            q_snprintf(win.said,
                       sizeof(win.said),
                       weather::forget(false) ? "%s's line taken out" : "%s could not be written",
                       weather::map());
            remember(was);
        }
    }
    if (win.said[0])
    {
        ImGui::TextDisabled("%s", win.said);
    }
}

void editRow()
{
    ImGui::BeginDisabled(win.undo.empty());
    if (button("Undo", "Ctrl+Z"))
    {
        step(win.undo, win.redo);
    }
    ImGui::EndDisabled();
    ImGui::SameLine();
    ImGui::BeginDisabled(win.redo.empty());
    if (button("Redo", "Ctrl+Y"))
    {
        step(win.redo, win.undo);
    }
    ImGui::EndDisabled();
    ImGui::SameLine();
    if (button("As Saved", "Back to what the file says for this map."))
    {
        const weather::Entry* own = weather::find(weather::campaign(), weather::map());
        const weather::Entry* all = own ? own : weather::find(weather::campaign(), "*");
        change(all ? all->weather : Weather{});
    }
    ImGui::SameLine();
    if (button("Light Rain", "Everything as usual, with a light rain."))
    {
        Weather w;
        w.rain = 1.f;
        change(w);
    }
    ImGui::SameLine();
    ImGui::SetNextItemWidth(190.f);
    if (ImGui::BeginCombo("##copy", "Copy from..."))
    {
        for (const weather::Entry& e : weather::entries())
        {
            char name[160];
            q_snprintf(name, sizeof(name), "%s  %s", e.campaign.cStr(), e.map == "*" ? "(whole campaign)" : e.map.cStr());
            if (ImGui::Selectable(name))
            {
                change(e.weather);
            }
        }
        ImGui::EndCombo();
    }
    noteSpot("copy");
    tip("Another map's weather, put on this one.");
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

void drawWindow()
{
    win.spotCount   = 0;
    const ImVec2 ds = ImGui::GetIO().DisplaySize;
    ImGui::SetNextWindowPos(ImVec2{za::max(0.f, ds.x - 436.f), 16.f}, ImGuiCond_Appearing);
    ImGui::SetNextWindowSize(ImVec2{480.f, za::min(900.f, ds.y - 32.f)}, ImGuiCond_Appearing);
    bool       keep  = true;
    const bool shown = ImGui::Begin("Weather Studio", &keep, ImGuiWindowFlags_NoSavedSettings);
    if (!keep || (ImGui::IsKeyPressed(ImGuiKey_Escape, false) && !ImGui::GetIO().WantTextInput))
    {
        win.askClose = true; // (closed after ImGui::End, never from inside the window)
    }
    if (shown)
    {
        ImGui::Text("%s  (campaign: %s)", weather::map(), weather::campaign());
        if (weather::randomNow())
        {
            ImGui::TextDisabled("Random weather: \"%s\" (seed %u); Save makes it this map's own",
                                weather::randomName(),
                                static_cast<unsigned>(weather::randomSeed()));
        }
        else
        {
            ImGui::TextDisabled("%s",
                                weather::ownEntry()   ? "This map has weather of its own"
                                : weather::hasEntry() ? "The whole campaign's weather"
                                                      : "No weather set: clear, and everyone's own wind");
        }
        if (vr_rain.value == 0.f)
        {
            ImGui::TextWrapped(
                "Weather Effects are off in Options > Display and Graphics: no rain or storm is drawn or heard.");
        }
        else if (vr_rain.value == 3.f)
        {
            ImGui::TextWrapped(
                "Weather Effects are Always Random: Save writes this map's line, not used until "
                "Authored + Random or Authored Only.");
        }
        saveRow();
        ImGui::Separator();
        editRow();
        ImGui::SeparatorText("Rain");
        for (const Row& r : rainRows)
        {
            slider(r);
        }
        ImGui::SeparatorText("Wet Ground and Walls");
        for (const Row& r : wetRows)
        {
            slider(r);
        }
        ImGui::SeparatorText("Wind");
        bool own = weather::now().wind >= 0.f;
        if (ImGui::Checkbox("This map's own wind", &own))
        {
            Weather w = weather::now();
            w.wind    = own ? 1.f : -1.f;
            change(w);
        }
        noteSpot("ownwind");
        tip("The grass, moss and dust blow this map's way. Off: as everywhere.");
        if (own)
        {
            slider(windRow);
        }
        for (const Row& r : windRows)
        {
            slider(r);
        }
        for (const Row& r : gustRows)
        {
            slider(r);
        }
        ImGui::BeginDisabled(!gusts::gusty());
        if (button("Gust Now", "The next gust at once."))
        {
            gusts::blowNow();
        }
        ImGui::EndDisabled();
        if (gusts::gusty())
        {
            const float  now = gusts::strongNow();
            const double in  = gusts::nextIn();
            ImGui::SameLine();
            ImGui::ProgressBar(now, ImVec2{120.f, 0.f}, "");
            ImGui::SameLine();
            ImGui::TextDisabled(in > 0.0 ? "now %.2f, the next in %.0f s" : "now %.2f", static_cast<double>(now), in);
        }
        ImGui::SeparatorText("Storm");
        for (const Row& r : stormRows)
        {
            slider(r);
        }
        ImGui::BeginDisabled(!lightning::stormy());
        if (button("Strike Now", "A strike at once, with its thunder after it."))
        {
            lightning::strikeNow();
        }
        ImGui::EndDisabled();
        if (lightning::stormy())
        {
            ImGui::SameLine();
            ImGui::TextDisabled("the last %.1f km off, the next in %.0f s%s",
                                static_cast<double>(lightning::last().km),
                                lightning::nextIn(),
                                thundersound::now().files == 0 ? " (no sound files)" : "");
            if (vr_storm_flashes.value != 2.f)
            {
                ImGui::TextWrapped("Lightning Flashes is at %s in Options > Display and Graphics.",
                                   vr_storm_flashes.value != 0.f ? "Soft" : "Off");
            }
        }
        ImGui::SeparatorText("Sound");
        for (const Row& r : soundRows)
        {
            slider(r);
        }
        const rainsound::Now& s = rainsound::now();
        ImGui::TextDisabled("Open sky round you %.0f%%, roof %.0f%%, %d voices%s",
                            static_cast<double>(s.open * 100.f),
                            static_cast<double>(s.roof * 100.f),
                            s.voices,
                            s.files == 0 && weather::raining() ? " (no sound files)" : "");
        ImGui::SeparatorText("Shelter");
        if (rainmap::ready())
        {
            drawMap();
        }
        else
        {
            ImGui::TextDisabled(weather::mapWanted() ? "No sky on this map: no rain falls" : "No rain here");
        }
        const rainmap::Stats& m = rainmap::stats();
        ImGui::TextDisabled("%d drops, %d splashes drawn; GPU %.3f ms a view",
                            rain::lastDrops(),
                            rain::lastSplashes(),
                            rain::gpuMs());
        ImGui::TextDisabled("Shelter: %.1f units a cell, made in %.0f ms", static_cast<double>(m.cell), m.bakeMs + m.lightMs);
    }
    ImGui::End();
}

[[nodiscard]] bool otherTool()
{
    return rigstudio::active() || waveeditor::shown() || waveeditor::holds() || weaponstudio::active() ||
           armourstudio::windowOpen() || reloadstudio::open() || deathstudio::open() || texstudio::open();
}

void openWindow()
{
    if (win.open || seat::devToolRefused("weatherstudio"))
    {
        return;
    }
    if (VR_IsActive())
    {
        Con_Printf("weatherstudio: the Weather Studio is flat-screen only (start the game with -flatscreenmode)\n");
        return;
    }
    if (!cl.worldmodel || cls.signon != SIGNONS)
    {
        Con_Printf("weatherstudio: load the map first\n");
        return;
    }
    if (otherTool())
    {
        Con_Printf("weatherstudio: close the other ImGui tool first\n");
        return;
    }
    if (!imgui::ensure())
    {
        Con_Printf("weatherstudio: ImGui could not be started\n");
        return;
    }
    win.open     = true;
    win.askClose = false;
    win.said[0]  = '\0';
    win.drawnAt  = -1.0;
    Key_ClearStates(); // (keys held as it opens let go: their releases go to the window)
    key_dest = key_game;
    m_state  = m_none;
    Con_Printf("weatherstudio: window open -- vr_weatherstudio toggles it, Escape or its X closes it\n");
}

void closeWindow()
{
    if (!win.open)
    {
        return;
    }
    studiowalk::stop(win.walk);
    win.open = win.askClose = false;
    win.clickPhase          = 0;
    win.scrollTo[0]         = '\0';
    win.undo.clear();
    win.redo.clear();
    imgui::want(false);
    IN_Activate();
    Con_Printf("weatherstudio: window closed\n");
}

void weatherstudio_f()
{
    const char* sub = Cmd_Argc() > 1 ? Cmd_Argv(1) : "toggle";
    if (!strcmp(sub, "close") || (!strcmp(sub, "toggle") && win.open))
    {
        closeWindow();
    }
    else
    {
        openWindow();
        if (win.open && strcmp(sub, "open") != 0 &&
            strcmp(sub, "toggle") != 0) // (a row's name, "map": scrolled to, for pictures)
        {
            q_strlcpy(win.scrollTo, sub, sizeof(win.scrollTo));
        }
    }
}

} // namespace

void init()
{
    Cmd_AddCommand("vr_weatherstudio", weatherstudio_f);
}

void frame()
{
    if (!win.open)
    {
        return;
    }
    if (VR_IsActive() || otherTool() || !cl.worldmodel || cls.signon != SIGNONS)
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
    drawWindow();
    if (win.askClose)
    {
        closeWindow();
    }
}

void shutdown()
{
    closeWindow();
    qvk_image_destroy(&win.tex);
}

bool open()
{
    return win.open;
}

void show(const bool on)
{
    on ? openWindow() : closeWindow();
}

// 1: found (scrolled to) -> 2: scrolled, found again -> 3: the mouse there -> 4: pressed -> 5: let go -> done.
bool click(const char* name, bool& found)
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
        for (int i = 0; i < win.spotCount; ++i)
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

void mapCounts(int& sheltered, int& rained)
{
    sheltered = win.sheltered;
    rained    = win.rained;
}

} // namespace qvr::weatherstudio
