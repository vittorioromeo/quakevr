// vr_texstudio_window.cpp -- the Texture Tweaks window (vr_texstudio; textweaks): everything a map texture keeps by hand,
// in one floating ImGui window over play: its look (vr_textweaks.hpp, baked live), how it breaks (vr_geomodtex.hpp),
// what grows on it (vr_grassmarks.hpp) and what hangs from it (vr_amb_moss.hpp). It replaced Debug > Grass > Texture Marks.
//
// The texture shown is the one under the crosshair, until one is picked from the list or clicked in the view (Lock). A
// look changes as its slider is dragged (that texture alone is baked again); the marks change as a slider is let go (the
// grass regrows with them). Each change is written to its file as it ends, and Undo takes it back. With Edit the Whole
// Family every change goes to the texture's relatives by name too.
//
// Input as the other studios' (vr_armourstudio_window.cpp): ImGui has the mouse and the keys; here the right mouse
// button held turns the view and W A S D walk, so that the next wall can be looked at with the window open. Flat screen
// only; never with another ImGui tool: it does not open while one is, and closes when one opens.

#include "q_stdinc.h"
#include "q_types.h"
#include "q_defs.h"
#include "common.h"
#include "console.h"
#include "cmd.h"
#include "cvar.h"
#include "client.h"
#include "input.h"
#include "keys.h"
#include "keys_seat.h"
#include "menu.h"
#include "render.h"
#include "strl_fn.h"
#include "gl_model.h"
#include "gl_texmgr.h"
#include "glquake.h"
#include "mathlib.h"
#include "cvars/vr_cvars_misc_g.hpp"
#include "tunables/vr_tunables_grass.hpp"
#include "cvars/vr_cvars_misc_t.hpp"
#include "vr_amb_moss.hpp"
#include "vr_armourstudio.hpp"
#include "vr_blastkinds.hpp"
#include "vr_deathstudio.hpp"
#include "vr_files.hpp"
#include "vr_geomodtex.hpp"
#include "vr_grass.hpp"
#include "vr_grassmarks.hpp"
#include "vr_imgui.hpp"
#include "vr_physsound.hpp"
#include "vr_reloadstudio.hpp"
#include "vr_rigstudio.hpp"
#include "vr_seat.hpp"
#include "vr_seat_ctx.hpp"
#include "vr_testkit.hpp"
#include "vr_textweaks.hpp"
#include "vr_texstudio.hpp"
#include "vr_shootlights.hpp"
#include "vr_waveeditor.hpp"
#include "vr_weaponstudio.hpp"

#include "thirdparty/imgui/imgui.h"

#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/String/String.hpp"

#include "SDL_events.h"
#include "SDL_mouse.h"

#include <glm/glm.hpp>

#include <math.h>
#include <string.h>

extern "C" int VR_IsActive(void);

namespace qvr::texstudio
{
namespace
{

using textweaks::nameSize;

constexpr const char* testName = "texstudio";
constexpr float       winMinW = 640.f, winMinH = 420.f;
constexpr int         maxSpots       = 96;
constexpr int         testStepFrames = 400;
constexpr float       reach          = 8192.f;
constexpr za::SizeT   undoKept       = 100;

// What a texture keeps, by the groups Copy and Paste choose from.
enum Group : unsigned
{
    GroupLook        = 1,
    GroupDestruction = 2,
    GroupGrass       = 4,
    GroupMoss        = 8,
    GroupAll         = 15,
};

struct Settings
{
    textweaks::Look      look{};
    geomodtex::Marks     marks{};
    za::Vector<za::U8>   paint; // (shootlights5: its painted lamps, paintW x paintH; empty: found from its texels)
    int                  paintW{0}, paintH{0};
    grass::TextureMark   grass{};
    ambmoss::TextureMoss moss{};
};

struct Change
{
    char     name[nameSize]{};
    Settings before{}, after{};
};

// One edit: what it changed, of one texture or a family.
struct Edit
{
    unsigned           groups{0};
    za::Vector<Change> changes;
};

struct Spot // a widget's middle, by name (the test's mouse clicks there)
{
    char  name[32];
    float x, y;
};

struct Window
{
    bool  open{false}, askClose{false}, placed{false};
    float x{0.f}, y{0.f}, w{860.f}, h{760.f};

    char               name[nameSize]{}; // the texture shown
    bool               lock{false};      // ... kept (else the crosshair's)
    bool               family{false};    // an edit goes to its relatives too
    textweaks::Related how{textweaks::Related::Set};
    bool               known{false}; // the list: every texture met (else the map's)
    bool               changedOnly{false};
    char               search[32]{};
    za::Vector<const texture_t*> textures; // the map's, by name's number - 1 (nullptr: not on this map), each frame anew
    za::Vector<int> listed;                // the list's rows
    za::Vector<int> relatives;

    unsigned         copyGroups{GroupAll};
    bool             copied{false};
    char             copiedFrom[nameSize]{};
    Settings         copy{};
    za::Vector<Edit> undo, redo;
    Edit             edit;      // the one being made (a slider held)
    float            held{0.f}; // ... a mark's slider's value meanwhile
    ImGuiID          heldId{0};
    char             said[96]{}; // the last thing done

    // shootlights5: Paint Lamps -- the mask shown (paintFor's at paintGen; during a stroke the stroke's)
    char               paintFor[nameSize]{};
    unsigned           paintGen{0xffffffffu};
    za::Vector<za::U8> paintMask;
    bool               stroking{false};
    bool               toPaint{false};   // (vr_texstudio paint <texture>: scrolled to Paint Lamps once)
    const char*        inFront{nullptr}; // (shootlights6: the model before the texture under the crosshair; null: none)
    int                paintTool{0};     // 0 paint, 1 erase, 2 fill a bright region
    int                brush{1};         // the brush's radius in texels (1: one texel)

    bool walking[4]{}; // W A S D held

    Spot           spots[maxSpots]{};
    int            spotCount{0};
    int            step{0}, stepFrames{0}, clickPhase{0}, clickWait{0}, keyPhase{0};
    char           clickName[32]{};
    float          clickX{0.f}, clickY{0.f};
    char           testTex[nameSize]{}, testOther[nameSize]{};
    float          testBright{0.f};
    char           testWall[nameSize]{};      // the wall clicked in the view
    int            dragFrames{0}, walkKey{0}; // (the mock's: the right button held, a key held: 1 W, 2 A, 3 S, 4 D)
    vec3_t         testAngles{}, testFrom{};
    za::String     mossWas; // his ambient_moss.txt, never touched
    za::String     lookFile, geoFile, grassFile;
    testkit::Tally tally;
};
Window win; // seat-shared: a developer's window over the local game

// ---- The textures -----------------------------------------------------------------------------------------------------

[[nodiscard]] int numberOf(const char* name)
{
    for (int i = 0; textweaks::knownName(i)[0]; ++i)
    {
        if (!q_strcasecmp(textweaks::knownName(i), name))
        {
            return i;
        }
    }
    return -1;
}

void findTextures()
{
    win.textures.clear();
    for (int i = 0; textweaks::knownName(i)[0]; ++i)
    {
        win.textures.pushBack(nullptr);
    }
    const qmodel_t* m = cl.worldmodel;
    for (int i = 0; m && i < m->numtextures; ++i)
    {
        const texture_t* tx = m->textures[i];
        const int        id = tx && tx->gltexture ? TexMgr_TweakOf(tx->gltexture) : 0;
        if (id > 0 && id <= static_cast<int>(win.textures.size()) && !win.textures[static_cast<za::SizeT>(id - 1)])
        {
            win.textures[static_cast<za::SizeT>(id - 1)] = tx;
        }
    }
}

[[nodiscard]] const texture_t* textureAt(const int number)
{
    return number >= 0 && number < static_cast<int>(win.textures.size())
               ? win.textures[static_cast<za::SizeT>(number)]
               : nullptr;
}

// The name a texture's grass and moss marks are kept under: the map's own (an animation's first frame's, prefix and all).
[[nodiscard]] const char* markName(const char* name, char out[nameSize])
{
    const texture_t* tx = textureAt(numberOf(name));
    q_strlcpy(out, tx ? tx->name : name, nameSize);
    return out;
}

[[nodiscard]] Settings read(const char* name)
{
    char     own[nameSize];
    Settings s;
    s.look  = textweaks::lookOf(name);
    s.marks = geomodtex::marksOf(name);
    if (!geomodtex::paintOf(name, s.paintW, s.paintH, s.paint))
    {
        s.paint.clear();
        s.paintW = s.paintH = 0;
    }
    if (const grass::TextureMark* m = grass::findMark(markName(name, own)))
    {
        s.grass = *m;
    }
    s.moss = ambmoss::mossOf(own);
    return s;
}

[[nodiscard]] bool same(const geomodtex::Marks& a, const geomodtex::Marks& b)
{
    return a.material == b.material && a.size == b.size && a.resist == b.resist && a.debris == b.debris &&
           a.weight == b.weight && a.lightShoot == b.lightShoot && a.lightHealth == b.lightHealth &&
           a.lightCut == b.lightCut && a.lightGrow == b.lightGrow && a.lightStrength == b.lightStrength;
}

[[nodiscard]] bool samePaint(const Settings& a, const Settings& b)
{
    if (a.paint.size() != b.paint.size() || (!a.paint.empty() && (a.paintW != b.paintW || a.paintH != b.paintH)))
    {
        return false;
    }
    for (za::SizeT i = 0; i < a.paint.size(); ++i)
    {
        if ((a.paint[i] != 0) != (b.paint[i] != 0))
        {
            return false;
        }
    }
    return true;
}

[[nodiscard]] bool same(const grass::TextureMark& a, const grass::TextureMark& b)
{
    return a.kind == b.kind && a.band == b.band && a.low == b.low && a.density == b.density && a.height == b.height;
}

[[nodiscard]] bool same(const ambmoss::TextureMoss& a, const ambmoss::TextureMoss& b)
{
    return a.kind == b.kind && a.density == b.density && a.length == b.length;
}

[[nodiscard]] bool same(const Settings& a, const Settings& b, const unsigned groups)
{
    return (!(groups & GroupLook) || textweaks::same(a.look, b.look)) &&
           (!(groups & GroupDestruction) || (same(a.marks, b.marks) && samePaint(a, b))) &&
           (!(groups & GroupGrass) || same(a.grass, b.grass)) && (!(groups & GroupMoss) || same(a.moss, b.moss));
}

// `s`'s groups kept for `name`: only what differs is written (a marks file written regrows what it marks).
void write(const char* name, const Settings& s, const unsigned groups)
{
    const Settings now = read(name);
    char           own[nameSize];
    (void)markName(name, own);
    bool ok = true;
    if (groups & GroupLook)
    {
        textweaks::set(name, s.look);
    }
    if ((groups & GroupDestruction) && !same(now.marks, s.marks))
    {
        ok = geomodtex::set(name, s.marks) && ok;
    }
    if ((groups & GroupDestruction) && !samePaint(now, s))
    {
        ok = geomodtex::setPaint(name, s.paintW, s.paintH, s.paint) && ok;
    }
    if ((groups & GroupGrass) && !same(now.grass, s.grass))
    {
        ok = grass::setMark(own, s.grass) && ok;
    }
    if ((groups & GroupMoss) && !same(now.moss, s.moss))
    {
        ok = ambmoss::setMoss(own, s.moss) && ok;
    }
    if (!ok)
    {
        q_snprintf(win.said, sizeof(win.said), "%s: its marks could NOT be written", name);
    }
}

[[nodiscard]] bool isChanged(const char* name)
{
    return !same(read(name), Settings{}, GroupAll);
}

// ---- The edits --------------------------------------------------------------------------------------------------------

// An edit of `groups` begins: what it may change, as it is now.
void begin(const unsigned groups)
{
    win.edit        = Edit{};
    win.edit.groups = groups;
    const auto add  = [&](const char* name)
    {
        Change c;
        q_strlcpy(c.name, name, sizeof(c.name));
        c.before = c.after = read(name);
        win.edit.changes.pushBack(c);
    };
    add(win.name);
    if (win.family)
    {
        for (const int r : win.relatives)
        {
            if (q_strcasecmp(textweaks::knownName(r), win.name))
            {
                add(textweaks::knownName(r));
            }
        }
    }
}

// ... `change` made to each of its textures.
template <typename F>
void apply(const F& change)
{
    for (Change& c : win.edit.changes)
    {
        change(c.after);
        write(c.name, c.after, win.edit.groups);
    }
}

// A marks-only edit must leave a hand-edited texture_tweaks.txt alone, including on Undo and Redo.
void saveLook(const unsigned groups)
{
    if ((groups & GroupLook) && textweaks::unsaved() && !textweaks::save())
    {
        q_snprintf(win.said, sizeof(win.said), "%s could NOT be written", textweaks::fileName());
    }
}

// ... and ends: the look's file written, the edit kept for Undo (one that changed nothing is none).
void end(const char* what)
{
    if (win.edit.changes.empty())
    {
        return;
    }
    bool changed = false;
    for (Change& c : win.edit.changes)
    {
        c.after = read(c.name); // (as kept: clamped)
        changed = changed || !same(c.before, c.after, win.edit.groups);
    }
    if (changed)
    {
        q_snprintf(win.said, sizeof(win.said), "%s: %s%s", what, win.name, win.edit.changes.size() > 1 ? " and its family" : "");
        saveLook(win.edit.groups);
        if (win.undo.size() >= undoKept)
        {
            win.undo.erase(win.undo.begin());
        }
        win.undo.pushBack(win.edit);
        win.redo.clear();
    }
    win.edit = Edit{};
}

template <typename F>
void editOnce(const unsigned groups, const char* what, const F& change)
{
    begin(groups);
    apply(change);
    end(what);
}

void takeBack(za::Vector<Edit>& from, za::Vector<Edit>& to, const bool before)
{
    if (from.empty())
    {
        return;
    }
    const Edit e = from.back();
    from.popBack();
    for (const Change& c : e.changes)
    {
        write(c.name, before ? c.before : c.after, e.groups);
    }
    to.pushBack(e);
    q_snprintf(win.said, sizeof(win.said), "%s: %s", before ? "Undone" : "Done again", e.changes[0].name);
    saveLook(e.groups);
}

void paste()
{
    const Settings from   = win.copy;
    const unsigned groups = win.copyGroups;
    editOnce(groups,
             "Pasted",
             [&](Settings& s)
    {
        s.look  = groups & GroupLook ? from.look : s.look;
        s.marks = groups & GroupDestruction ? from.marks : s.marks;
        s.grass = groups & GroupGrass ? from.grass : s.grass;
        s.moss  = groups & GroupMoss ? from.moss : s.moss;
    });
}

void copy()
{
    win.copy   = read(win.name);
    win.copied = true;
    q_strlcpy(win.copiedFrom, win.name, sizeof(win.copiedFrom));
    q_snprintf(win.said, sizeof(win.said), "Copied: %s", win.name);
}

// The texture shown changed: an edit under way ends on the one it was for.
void show(const char* name, const bool lock)
{
    if (q_strcasecmp(name, win.name))
    {
        end("Changed");
        win.heldId = 0;
        q_strlcpy(win.name, name, sizeof(win.name));
    }
    win.lock = win.lock || lock;
}

// ---- The aim ----------------------------------------------------------------------------------------------------------

[[nodiscard]] const texture_t* textureAlong(const glm::vec3& from, const glm::vec3& dir, float* distance = nullptr)
{
    const texture_t* found = nullptr;
    float            near  = reach;
    const auto       look  = [&](const qmodel_t* m, const glm::vec3& origin)
    {
        const glm::vec3   at = from - origin; // (a turned door: as if not turned)
        const msurface_t* s  = physsound::surfaceOnSegment(m, at, at + dir * reach);
        if (!s)
        {
            return;
        }
        const glm::vec3 n{s->plane->normal[0], s->plane->normal[1], s->plane->normal[2]};
        const float     along = glm::dot(n, dir);
        const float     d     = za::fabs(along) > 1e-6f ? (s->plane->dist - glm::dot(n, at)) / along : 0.f;
        if (d >= 0.f && d < near)
        {
            near  = d;
            found = m->textures[s->texinfo->texnum];
        }
    };
    look(cl.worldmodel, glm::vec3{0.f});
    for (int i = 0; i < cl_numvisedicts; ++i)
    {
        const entity_t* e = cl_visedicts[i];
        if (e && e->model && e->model->type == mod_brush && e != &cl_entities[0])
        {
            look(e->model, glm::vec3{e->origin[0], e->origin[1], e->origin[2]});
        }
    }
    // (shootlights6: the map's static brush models -- func_illusionary's lamps, grates -- are in cl_visedicts only
    // while a view is drawn)
    seat::withLocalSeat(0,
                        [&](const SeatCtx& view)
    {
        for (int i = 0; i < view.client().num_statics; ++i)
        {
            const entity_t& e = view.statics()[i];
            if (e.model && e.model->type == mod_brush)
            {
                look(e.model, glm::vec3{e.origin[0], e.origin[1], e.origin[2]});
            }
        }
    });
    if (distance)
    {
        *distance = near;
    }
    return found;
}

// The model (a torch, a thing lying there) the line meets before `near` units, by its box: its name; null: none.
[[nodiscard]] const char* modelAlong(const glm::vec3& from, const glm::vec3& dir, float near)
{
    const char* found = nullptr;
    const auto  look  = [&](const entity_t& e)
    {
        if (!e.model || e.model->type != mod_alias)
        {
            return;
        }
        float lo = 0.f, hi = near;
        for (int a = 0; a < 3; ++a)
        {
            const float at = from[a] - e.origin[a];
            if (za::fabs(dir[a]) < 1e-6f)
            {
                if (at < e.model->mins[a] || at > e.model->maxs[a])
                {
                    return;
                }
                continue;
            }
            const float t0 = (e.model->mins[a] - at) / dir[a], t1 = (e.model->maxs[a] - at) / dir[a];
            lo = za::max(lo, za::min(t0, t1));
            hi = za::min(hi, za::max(t0, t1));
        }
        if (lo > 1.f && lo <= hi && lo < near) // (not his own: the view starts in it)
        {
            near  = lo;
            found = e.model->name;
        }
    };
    seat::withLocalSeat(0,
                        [&](const SeatCtx& view)
    {
        for (int i = 0; i < view.visibleCount(); ++i)
        {
            if (view.visible(i))
            {
                look(*view.visible(i));
            }
        }
        for (int i = 0; i < view.client().num_statics; ++i)
        {
            look(view.statics()[i]);
        }
    });
    return found;
}

// The texture at a point of the screen (0..1 across and down; the middle: the crosshair's).
// `model`: the model in front of it there (null: none).
[[nodiscard]] const texture_t* textureOnScreen(const float x, const float y, const char** model = nullptr)
{
    if (!cl.worldmodel)
    {
        return nullptr;
    }
    vec3_t f, r, u;
    AngleVectors(r_refdef.viewangles, f, r, u);
    const float     half = static_cast<float>(M_PI) / 360.f;
    const float     sx   = (x * 2.f - 1.f) * tanf(r_refdef.fov_x * half);
    const float     sy   = (1.f - y * 2.f) * tanf(r_refdef.fov_y * half);
    const glm::vec3 dir  = glm::normalize(
        glm::vec3{f[0], f[1], f[2]} + glm::vec3{r[0], r[1], r[2]} * sx + glm::vec3{u[0], u[1], u[2]} * sy);
    const glm::vec3  from{r_refdef.vieworg[0], r_refdef.vieworg[1], r_refdef.vieworg[2]};
    float            away  = reach;
    const texture_t* found = textureAlong(from, dir, &away);
    if (model)
    {
        *model = modelAlong(from, dir, away);
    }
    return found;
}

void stopWalking()
{
    constexpr const char* moves[4] = {"forward", "moveleft", "back", "moveright"};
    for (int i = 0; i < 4; ++i)
    {
        if (win.walking[i])
        {
            Cbuf_AddText(va("-%s %d\n", moves[i], 901 + i));
            win.walking[i] = false;
        }
    }
}

// The view under the window: a click picks, the right button turns, W A S D walk.
void viewInput()
{
    const ImGuiIO& io = ImGui::GetIO();
    if (!io.WantCaptureMouse && ImGui::IsMouseClicked(ImGuiMouseButton_Left) && io.DisplaySize.x > 0.f)
    {
        if (const texture_t* tx = textureOnScreen(io.MousePos.x / io.DisplaySize.x, io.MousePos.y / io.DisplaySize.y))
        {
            show(textweaks::keyOf(tx->name), true);
        }
    }
    if (!io.WantCaptureMouse && ImGui::IsMouseDown(ImGuiMouseButton_Right))
    {
        const float turn     = 0.022f * za::max(sensitivity.value, 1.f);
        cl.viewangles[YAW]   = anglemod(cl.viewangles[YAW] - io.MouseDelta.x * turn);
        cl.viewangles[PITCH] = za::clamp(cl.viewangles[PITCH] + io.MouseDelta.y * turn, -89.f, 89.f);
    }
    constexpr const char* moves[4] = {"forward", "moveleft", "back", "moveright"};
    constexpr ImGuiKey    keys[4]  = {ImGuiKey_W, ImGuiKey_A, ImGuiKey_S, ImGuiKey_D};
    for (int i = 0; i < 4; ++i)
    {
        const bool down = ImGui::IsKeyDown(keys[i]) && !io.WantTextInput && !io.KeyCtrl;
        if (down != win.walking[i])
        {
            Cbuf_AddText(va("%c%s %d\n", down ? '+' : '-', moves[i], 901 + i));
            win.walking[i] = down;
        }
    }
}

// ---- The widgets ------------------------------------------------------------------------------------------------------

void noteSpot(const char* name)
{
    if (win.clickPhase == 1 && !ImGui::IsItemVisible() && !strcmp(name, win.clickName))
    {
        ImGui::SetScrollHereY(); // (the test's: scrolled to, as he would)
    }
    if (win.spotCount >= maxSpots)
    {
        return;
    }
    const ImVec2 a = ImGui::GetItemRectMin(), b = ImGui::GetItemRectMax();
    Spot&        s = win.spots[win.spotCount++];
    q_strlcpy(s.name, name, sizeof(s.name));
    s.x = (a.x + b.x) * 0.5f;
    s.y = (a.y + b.y) * 0.5f;
}

void tip(const char* text)
{
    if (ImGui::IsItemHovered(ImGuiHoveredFlags_DelayShort))
    {
        ImGui::SetNextWindowSize(ImVec2{420.f, 0.f});
        ImGui::BeginTooltip();
        ImGui::TextWrapped("%s", text);
        ImGui::EndTooltip();
    }
}

[[nodiscard]] bool button(const char* label, const char* spot, const char* help)
{
    const bool pressed = ImGui::Button(label);
    noteSpot(spot);
    tip(help);
    return pressed;
}

// A texture's image, its alpha (a fullbright's mark, a relief's height) not taken as see-through but a cutout's.
void image(gltexture_t* glt, const float side, const bool cutout)
{
    if (!glt || !glt->texnum)
    {
        ImGui::Dummy(ImVec2{side, side});
        return;
    }
    const float  most = za::max(za::max(static_cast<float>(glt->width), static_cast<float>(glt->height)), 1.f);
    const ImVec2 size{side * static_cast<float>(glt->width) / most, side * static_cast<float>(glt->height) / most};
    const ImVec2 at = ImGui::GetCursorScreenPos();
    ImGui::Dummy(ImVec2{side, side});
    ImDrawList* list = ImGui::GetWindowDrawList();
    if (!ImGui::IsItemVisible())
    {
        return;
    }
    const ImVec2 a{at.x + (side - size.x) * 0.5f, at.y + (side - size.y) * 0.5f};
    if (!cutout)
    {
        list->AddCallback([](const ImDrawList*, const ImDrawCmd*) { glDisable(GL_BLEND); }, nullptr);
    }
    list->AddImage(static_cast<ImTextureID>(glt->texnum), a, ImVec2{a.x + size.x, a.y + size.y});
    if (!cutout)
    {
        list->AddCallback([](const ImDrawList*, const ImDrawCmd*) { glEnable(GL_BLEND); }, nullptr);
    }
}

[[nodiscard]] bool isCutout(const texture_t* tx)
{
    return tx && tx->type == TEXTYPE_CUTOUT;
}

// A row of the list, or a relative: its icon, its name, a star if anything of it is set. True: picked.
[[nodiscard]] bool textureRow(const int number, const float side, const char* spot)
{
    const char*      name = textweaks::knownName(number);
    const texture_t* tx   = textureAt(number);
    ImGui::PushID(number);
    const ImVec2 at     = ImGui::GetCursorPos();
    const bool   picked = ImGui::Selectable("##pick", !q_strcasecmp(name, win.name), 0, ImVec2{0.f, side});
    if (spot)
    {
        noteSpot(spot);
    }
    const ImVec2 next = ImGui::GetCursorPos();
    ImGui::SetCursorPos(at);
    image(tx ? tx->gltexture : nullptr, side, isCutout(tx));
    ImGui::SameLine();
    ImGui::SetCursorPosY(at.y + (side - ImGui::GetTextLineHeight()) * 0.5f);
    ImGui::Text("%s%s%s", name, isChanged(name) ? " *" : "", tx ? "" : "  (not on this map)");
    ImGui::SetCursorPos(next);
    ImGui::Dummy(ImVec2{0.f, 0.f});
    ImGui::PopID();
    return picked;
}

// A value's Reset, after its slider; true: pressed.
[[nodiscard]] bool resetButton(const bool isDefault, const char* spot)
{
    ImGui::SameLine();
    ImGui::BeginDisabled(isDefault);
    const bool pressed = ImGui::SmallButton("Reset");
    ImGui::EndDisabled();
    noteSpot(spot);
    return pressed;
}

// A look's number: live as it is dragged.
void lookRow(const char* label, const char* spot, float textweaks::Look::* field, const float hi, const char* help)
{
    ImGui::PushID(spot);
    float v = textweaks::lookOf(win.name).*field;
    ImGui::SetNextItemWidth(230.f);
    const bool moved = ImGui::SliderFloat(label, &v, 0.f, hi, "x%.2f", ImGuiSliderFlags_AlwaysClamp);
    noteSpot(spot);
    tip(help);
    if (ImGui::IsItemActivated())
    {
        begin(GroupLook);
    }
    if (moved && !win.edit.changes.empty())
    {
        apply([&](Settings& s) { s.look.*field = v; });
    }
    if (ImGui::IsItemDeactivated())
    {
        end(label);
    }
    char reset[32];
    q_snprintf(reset, sizeof(reset), "reset_%s", spot);
    if (resetButton(textweaks::lookOf(win.name).*field == 1.f, reset))
    {
        editOnce(GroupLook, label, [&](Settings& s) { s.look.*field = 1.f; });
    }
    ImGui::PopID();
}

// A mark's number: set as the slider is let go (each change writes its file and regrows or reads it).
template <typename Get>
void markRow(const char*    label,
             const unsigned group,
             const float    shown,
             const float    def,
             const float    lo,
             const float    hi,
             const char*    help,
             const Get&     field)
{
    ImGui::PushID(label);
    const ImGuiID id = ImGui::GetID(label);
    float         v  = win.heldId == id ? win.held : shown;
    ImGui::SetNextItemWidth(230.f);
    (void)ImGui::SliderFloat(label, &v, lo, hi, "%.2f", ImGuiSliderFlags_AlwaysClamp);
    tip(help);
    if (ImGui::IsItemActive())
    {
        win.heldId = id;
        win.held   = v;
    }
    if (ImGui::IsItemDeactivated())
    {
        win.heldId = 0;
        if (za::fabs(v - shown) > 1e-4f)
        {
            editOnce(group, label, [&](Settings& s) { field(s) = v; });
        }
    }
    if (resetButton(za::fabs(shown - def) < 1e-4f, label))
    {
        editOnce(group, label, [&](Settings& s) { field(s) = def; });
    }
    ImGui::PopID();
}

// ---- The parts --------------------------------------------------------------------------------------------------------

void drawList()
{
    ImGui::SetNextItemWidth(-1.f);
    (void)ImGui::InputTextWithHint("##search", "Search by name", win.search, sizeof(win.search));
    if (ImGui::RadioButton("This Map", !win.known))
    {
        win.known = false;
    }
    noteSpot("this_map");
    ImGui::SameLine();
    if (ImGui::RadioButton("All Known", win.known))
    {
        win.known = true;
    }
    noteSpot("all_known");
    tip("Every texture met since the game started, and those in texture_tweaks.txt: one not on this map has no picture, but "
        "can be set all the same.");
    (void)ImGui::Checkbox("Only Changed", &win.changedOnly);
    tip("Only the textures with something set (the starred ones).");

    win.listed.clear();
    char want[sizeof(win.search)];
    q_strlcpy(want, win.search, sizeof(want));
    q_strlwr(want);
    for (int i = 0; i < static_cast<int>(win.textures.size()); ++i)
    {
        char name[nameSize];
        q_strlcpy(name, textweaks::knownName(i), sizeof(name));
        q_strlwr(name);
        if ((win.known || textureAt(i)) && (!want[0] || strstr(name, want)) && (!win.changedOnly || isChanged(name)))
        {
            win.listed.pushBack(i);
        }
    }
    ImGui::TextDisabled("%d textures", static_cast<int>(win.listed.size()));
    ImGui::BeginChild("list");
    const float      side = 44.f;
    ImGuiListClipper clip;
    clip.Begin(static_cast<int>(win.listed.size()), side + ImGui::GetStyle().ItemSpacing.y * 2.f);
    while (clip.Step())
    {
        for (int i = clip.DisplayStart; i < clip.DisplayEnd; ++i)
        {
            const int number = win.listed[static_cast<za::SizeT>(i)];
            if (textureRow(number, side, i == 0 ? "first_listed" : nullptr))
            {
                show(textweaks::knownName(number), true);
            }
        }
    }
    clip.End();
    ImGui::EndChild();
}

void drawPreview(const texture_t* tx)
{
    const float side = 176.f;
    image(tx ? tx->gltexture : nullptr, side, isCutout(tx));
    tip("As it is drawn, its look baked in.");
    gltexture_t* nm = tx ? TexMgr_NormalMap(tx->gltexture) : nullptr;
    if (nm && nm != TexMgr_NormalMap(nullptr))
    {
        ImGui::SameLine();
        image(nm, side, true);
        tip("Its relief (normal map).");
    }
    if (!tx)
    {
        ImGui::TextDisabled("Not on this map: no picture. What is set is kept and used where it is.");
        return;
    }
    ImGui::TextDisabled("%u x %u, %s%s",
                        tx->gltexture ? tx->gltexture->width : tx->width,
                        tx->gltexture ? tx->gltexture->height : tx->height,
                        tx->gltexture && strchr(tx->gltexture->name, ':') ? "the map's own" : "a replacement image",
                        nm && nm != TexMgr_NormalMap(nullptr) ? "" : ", no relief map");
}

void drawLook()
{
    using textweaks::Look;
    ImGui::SeparatorText("Look");
    lookRow("Brightness", "brightness", &Look::bright, 3.f, "Its colours, times. Baked into the texture: it costs nothing to draw.");
    lookRow("Contrast",
            "contrast",
            &Look::contrast,
            3.f,
            "Its colours spread about their mean, times (0: one flat tone). Its glowing texels are left out.");
    lookRow("Saturation", "saturation", &Look::sat, 3.f, "Its colours' strength, times (0: grey).");
    lookRow("Relief",
            "relief",
            &Look::relief,
            textweaks::maxRelief,
            "How deep its bumps look, times (0: flat). It needs a relief map (the second picture).");
    if (button("Reset Look", "reset_look", "All four back to as made."))
    {
        editOnce(GroupLook, "Reset Look", [](Settings& s) { s.look = {}; });
    }
    ImGui::SameLine();
    ImGui::TextDisabled("(?)");
    tip("There is no size here: a wall's texture is laid out by the map, so its panels, doors, buttons and trims meet the "
        "edges they were drawn for, and another size would shift them all.\n\nA crater's inside is not a map's texture: its "
        "look is the Carve Look's (Debug > Tunables). Where a crater shows the wall's own texture inside, the Carve Look "
        "works on top of what is set here.");
}

// shootlights5: a bright region of texture `tx` from texel x, y (4-way, round the tile's edges): the texels within
// fillSpread of its brightness.
void fillRegion(const texture_t* tx, const int x0, const int y0, za::Vector<za::U8>& mask)
{
    constexpr int fillSpread = 40;
    const int     W = static_cast<int>(tx->width), H = static_cast<int>(tx->height);
    const za::U8* px     = reinterpret_cast<const za::U8*>(tx + 1);
    const auto    bright = [&](const int i)
    {
        const unsigned c = d_8to24table[px[i]];
        return static_cast<int>(za::max(c & 0xffu, za::max((c >> 8) & 0xffu, (c >> 16) & 0xffu)));
    };
    const int          b0 = bright(y0 * W + x0);
    za::Vector<int>    stack;
    za::Vector<za::U8> seen(mask.size(), 0);
    stack.pushBack(y0 * W + x0);
    seen[static_cast<za::SizeT>(y0 * W + x0)] = 1;
    while (!stack.empty())
    {
        const int i = stack.back();
        stack.popBack();
        mask[static_cast<za::SizeT>(i)] = 1;
        const int x = i % W, y = i / W;
        const int next[4] = {y * W + (x + 1) % W, y * W + (x + W - 1) % W, ((y + 1) % H) * W + x, ((y + H - 1) % H) * W + x};
        for (const int k : next)
        {
            if (!seen[static_cast<za::SizeT>(k)] && za::abs(bright(k) - b0) <= fillSpread)
            {
                seen[static_cast<za::SizeT>(k)] = 1;
                stack.pushBack(k);
            }
        }
    }
}

// shootlights5: its lamps painted by hand on a big picture of it (the left button: paint, erase or fill a bright
// region), kept in lamp_paint.txt as a stroke ends (Undo takes it back). Painted, its lamps are those texels exactly.
void drawPaint(const texture_t* tx)
{
    ImGui::SeparatorText("Paint Lamps");
    if (win.toPaint)
    {
        ImGui::SetScrollHereY(0.15f);
        win.toPaint = false;
    }
    if (!tx || tx->width == 0 || tx->height == 0 || tx->width > 1024 || tx->height > 1024)
    {
        ImGui::TextDisabled("(not on this map: nothing to paint on)");
        return;
    }
    const int       W = static_cast<int>(tx->width), H = static_cast<int>(tx->height);
    const za::SizeT n       = static_cast<za::SizeT>(W) * static_cast<za::SizeT>(H);
    const Settings  now     = read(win.name);
    const bool      painted = !now.paint.empty() && now.paintW == W && now.paintH == H;
    if (!win.stroking && (q_strcasecmp(win.paintFor, win.name) || win.paintGen != geomodtex::generation()))
    {
        q_strlcpy(win.paintFor, win.name, sizeof(win.paintFor));
        win.paintGen = geomodtex::generation();
        shootlights::lampMask(tx, win.paintMask);
    }
    if (win.paintMask.size() != n)
    {
        win.paintMask.assign(n, 0);
    }
    (void)ImGui::RadioButton("Paint", &win.paintTool, 0);
    noteSpot("paint_tool");
    ImGui::SameLine();
    (void)ImGui::RadioButton("Erase", &win.paintTool, 1);
    noteSpot("erase_tool");
    ImGui::SameLine();
    (void)ImGui::RadioButton("Fill Bright Region", &win.paintTool, 2);
    noteSpot("fill_tool");
    tip("Paint and Erase: the left button held over the picture. Fill: a click marks the texels joined to it of about "
        "its brightness (a lamp's lit panel).");
    ImGui::SetNextItemWidth(120.f);
    (void)ImGui::SliderInt("Brush", &win.brush, 1, 4);
    // (the picture: as image() lays it out, the lamps over it in green)
    const float  side = 256.f;
    const float  most = static_cast<float>(za::max(W, H));
    const ImVec2 size{side * static_cast<float>(W) / most, side * static_cast<float>(H) / most};
    const ImVec2 at = ImGui::GetCursorScreenPos();
    const ImVec2 a{at.x + (side - size.x) * 0.5f, at.y + (side - size.y) * 0.5f};
    image(tx->gltexture, side, isCutout(tx));
    noteSpot("paint_image");
    const bool  over = ImGui::IsItemHovered();
    const float tw = size.x / static_cast<float>(W), th = size.y / static_cast<float>(H);
    if (ImGui::IsItemVisible())
    {
        ImDrawList* list = ImGui::GetWindowDrawList();
        for (int y = 0; y < H; ++y)
        {
            for (int x = 0; x < W;)
            {
                if (!win.paintMask[static_cast<za::SizeT>(y * W + x)])
                {
                    ++x;
                    continue;
                }
                const int x1 = x;
                while (x < W && win.paintMask[static_cast<za::SizeT>(y * W + x)])
                {
                    ++x;
                }
                list->AddRectFilled(ImVec2{a.x + tw * static_cast<float>(x1), a.y + th * static_cast<float>(y)},
                                    ImVec2{a.x + tw * static_cast<float>(x), a.y + th * static_cast<float>(y + 1)},
                                    IM_COL32(40, 255, 90, 120));
            }
        }
    }
    const ImVec2 mouse = ImGui::GetIO().MousePos;
    const int    mx = static_cast<int>((mouse.x - a.x) / tw), my = static_cast<int>((mouse.y - a.y) / th);
    const bool   in = over && mouse.x >= a.x && mouse.y >= a.y && mx >= 0 && my >= 0 && mx < W && my < H;
    if (in && ImGui::IsMouseClicked(ImGuiMouseButton_Left))
    {
        if (win.paintTool == 2)
        {
            fillRegion(tx, mx, my, win.paintMask);
            win.stroking = true;
        }
        else
        {
            win.stroking = true;
        }
    }
    if (win.stroking && win.paintTool != 2 && in && ImGui::IsMouseDown(ImGuiMouseButton_Left))
    {
        const int r = win.brush - 1;
        for (int dy = -r; dy <= r; ++dy)
        {
            for (int dx = -r; dx <= r; ++dx)
            {
                if (dx * dx + dy * dy <= r * r)
                {
                    const int x = (mx + dx + W) % W, y = (my + dy + H) % H;
                    win.paintMask[static_cast<za::SizeT>(y * W + x)] = win.paintTool == 0 ? 1 : 0;
                }
            }
        }
    }
    if (win.stroking && !ImGui::IsMouseDown(ImGuiMouseButton_Left))
    {
        win.stroking                 = false;
        const za::Vector<za::U8> was = win.paintMask;
        editOnce(GroupDestruction,
                 "Paint Lamps",
                 [&](Settings& s)
        {
            s.paint  = was;
            s.paintW = W;
            s.paintH = H;
        });
        win.paintGen = 0xffffffffu; // (shown again as kept)
    }
    ImGui::SameLine();
    ImGui::BeginGroup();
    int texels = 0;
    for (const za::U8 v : win.paintMask)
    {
        texels += v ? 1 : 0;
    }
    ImGui::TextDisabled("%s", painted ? "Painted" : "Found");
    ImGui::TextDisabled("%d texels", texels);
    if (in)
    {
        ImGui::TextDisabled("texel %d %d", mx, my);
    }
    if (button("From Found",
               "paint_found",
               "Its lamps as found from its texels (fullbrights, or its brightest texels), kept as painted: a start to "
               "paint on."))
    {
        za::Vector<za::U8> found;
        shootlights::foundMask(tx, found);
        editOnce(GroupDestruction,
                 "Paint Lamps",
                 [&](Settings& s)
        {
            s.paint  = found;
            s.paintW = W;
            s.paintH = H;
        });
    }
    ImGui::BeginDisabled(!painted);
    if (button("Clear", "paint_clear", "Its painted lamps forgotten: found from its texels again."))
    {
        editOnce(GroupDestruction,
                 "Clear Paint",
                 [](Settings& s)
        {
            s.paint.clear();
            s.paintW = s.paintH = 0;
        });
    }
    ImGui::EndDisabled();
    ImGui::EndGroup();
}

void drawDestruction()
{
    using blastcarve::Material;
    ImGui::SeparatorText("Destruction");
    for (int i = 0; i < 3; ++i)
    {
        ImGui::TextDisabled("%s", geomodtex::statusLine(win.name, i));
    }
    const geomodtex::Marks m        = geomodtex::marksOf(win.name);
    constexpr const char*  labels[] = {"Auto (Its Name)", "Plain", "Metal", "Stone", "Brick", "Rock", "Wood", "Dirt"};
    int                    chosen   = m.material + 1;
    ImGui::SetNextItemWidth(230.f);
    if (ImGui::Combo("Material", &chosen, labels, IM_ARRAYSIZE(labels)))
    {
        editOnce(GroupDestruction, "Material", [&](Settings& s) { s.marks.material = chosen - 1; });
    }
    tip("What it breaks as: its craters' size, the inside they show and a blown-off door's weight. Auto: what its name reads "
        "as (World > Destructible World > Materials). A change takes at the next crater.");
    markRow("Crater Size",
            GroupDestruction,
            m.size,
            1.f,
            0.f,
            3.f,
            "Its craters this many times as wide, on its material's. 0: it never carves.",
            [](Settings& s) -> float& { return s.marks.size; });
    markRow("Resistance",
            GroupDestruction,
            m.resist,
            1.f,
            0.25f,
            8.f,
            "The damage it takes for the same crater, times: a weak blast may carve nothing.",
            [](Settings& s) -> float& { return s.marks.resist; });
    markRow("Rubble",
            GroupDestruction,
            m.debris,
            1.f,
            0.f,
            4.f,
            "Its craters throw this many times the rubble.",
            [](Settings& s) -> float& { return s.marks.debris; });
    markRow("Door Weight",
            GroupDestruction,
            m.weight,
            1.f,
            0.25f,
            4.f,
            "A door of it blown off this many times as heavy, on its material's.",
            [](Settings& s) -> float& { return s.marks.weight; });
    // shootlights (vr_shootlights.hpp): its lamps, the glowing parts a shot breaks
    const texture_t*      shown         = textureAt(numberOf(win.name));
    const int             lamps         = shown ? shootlights::lampsOf(shown) : -1;
    constexpr const char* lightLabels[] = {"Auto", "Off", "On"};
    int                   shoot         = m.lightShoot + 1;
    ImGui::SetNextItemWidth(230.f);
    if (ImGui::Combo("Shootable Light", &shoot, lightLabels, IM_ARRAYSIZE(lightLabels)))
    {
        editOnce(GroupDestruction, "Shootable Light", [&](Settings& s) { s.marks.lightShoot = shoot - 1; });
    }
    tip("Whether a shot or a blow breaks its lamps (its glowing parts): glass, the lamp dark, its light dimmed by its share "
        "and the room relit. Auto: yes for a glowing texture (an animated one: a light's). On a button or a switch you press "
        "it never breaks, whatever this says.");
    ImGui::SameLine();
    if (lamps < 0)
    {
        ImGui::TextDisabled("(not on this map)");
    }
    else if (lamps == 0)
    {
        ImGui::TextDisabled("(no glowing parts: paint them below)");
    }
    else
    {
        ImGui::TextDisabled("(%d lamp%s a tile: %s)",
                            lamps,
                            lamps == 1 ? "" : "s",
                            shootlights::shootable(shown) ? "shot out" : "not shot");
    }
    markRow("Light Health",
            GroupDestruction,
            m.lightHealth,
            1.f,
            0.25f,
            8.f,
            "The damage its lamps take before they break, times (two shotgun blasts at 1).",
            [](Settings& s) -> float& { return s.marks.lightHealth; });
    // shootlights2: what counts as lamp (its threshold) and its rim grown with it
    int cut = m.lightCut;
    ImGui::SetNextItemWidth(230.f);
    if (ImGui::SliderInt("Light Threshold", &cut, -1, 255, cut < 0 ? "Auto" : (cut == 0 ? "Fullbright" : "%d")))
    {
        editOnce(GroupDestruction, "Light Threshold", [&](Settings& s) { s.marks.lightCut = cut; });
    }
    tip("What counts as lamp: Fullbright, its glowing (fullbright) texels; 1-255, also every texel at least this bright "
        "(its brightest channel): lamps painted without fullbrights. Auto: fullbright, or 200 for a light texture without "
        "any.");
    constexpr const char* growLabels[] = {"Auto (2)", "0", "1", "2"};
    int                   grow         = m.lightGrow + 1;
    ImGui::SetNextItemWidth(230.f);
    if (ImGui::Combo("Light Edge Grow", &grow, growLabels, IM_ARRAYSIZE(growLabels)))
    {
        editOnce(GroupDestruction, "Light Edge Grow", [&](Settings& s) { s.marks.lightGrow = grow - 1; });
    }
    tip("Each lamp grown by this many texels so its lit rim goes dark with it when broken (lamps never merge).");
    markRow("Light Strength",
            GroupDestruction,
            m.lightStrength,
            1.f,
            0.f,
            4.f,
            "The light its lamps give, times: the map's lights by its lamps (a light by several textures' lamps: by their "
            "area) relit that strong round them, at once, no reload (Advanced > Destructible World > Shootable Lights "
            "on). Also the glow lights vr_relight makes of it, at the map's next relight. Its own look (its glowing "
            "texels' brightness): Look > Brightness.",
            [](Settings& s) -> float& { return s.marks.lightStrength; });
    drawPaint(shown);
    if (button("Reset Destruction",
               "reset_destruction",
               "Back to its material's (its line in geomod_textures.txt removed, its painted lamps too)."))
    {
        editOnce(GroupDestruction,
                 "Reset Destruction",
                 [](Settings& s)
        {
            s.marks = {};
            s.paint.clear();
            s.paintW = s.paintH = 0;
        });
    }
}

void drawGrowth()
{
    char                     own[nameSize];
    const grass::TextureMark m = read(win.name).grass;
    (void)markName(win.name, own);
    ImGui::SeparatorText("Grass and Moss");
    ImGui::TextDisabled("%s", grass::statusLine(own, 0));
    ImGui::TextDisabled("%s", grass::statusLine(own, 1));
    constexpr const char* kinds[] = {"Auto", "Grass", "Grout", "Never"};
    int                   kind    = static_cast<int>(m.kind);
    ImGui::SetNextItemWidth(230.f);
    if (ImGui::Combo("Grass", &kind, kinds, IM_ARRAYSIZE(kinds)))
    {
        editOnce(GroupGrass, "Grass", [&](Settings& s) { s.grass.kind = static_cast<grass::Mark>(kind); });
    }
    tip("What grows on its floors. Auto: by its name (grass, moss, swamp...), then by its tiles (weeds in the grout). Grass: "
        "turf. Grout: small weeds in its grout lines (Grout Weeds on). Never: nothing.");
    const float ownBand = m.kind == grass::Mark::Grass ? 1.f : za::clamp(vr_grass_grout_band.value, 0.f, 1.f);
    markRow("Relief Band",
            GroupGrass,
            m.band < 0.f ? ownBand : m.band,
            ownBand,
            0.f,
            1.f,
            "Grout: the relief's height (0 the deepest, 1 the surface) counted as grout lines. Grass: the top of the band where turf grows (1: everywhere).",
            [](Settings& s) -> float& { return s.grass.band; });
    markRow("Band Floor",
            GroupGrass,
            m.low,
            0.f,
            0.f,
            1.f,
            "Grass only: turf grows on texels between this and the band (0.5 to 1: on the raised parts, not in the cracks).",
            [](Settings& s) -> float& { return s.grass.low; });
    markRow("Density", GroupGrass, m.density, 1.f, 0.f, 4.f, "Its turf or weeds this many times as many.", [](Settings& s) -> float& {
        return s.grass.density;
    });
    markRow("Height", GroupGrass, m.height, 1.f, 0.25f, 3.f, "Its blades this many times as tall.", [](Settings& s) -> float& {
        return s.grass.height;
    });
    bool mask = vr_grass_grout_show.value != 0.f;
    if (ImGui::Checkbox("Show the Grout Mask", &mask))
    {
        Cvar_SetValueQuick(&vr_grass_grout_show, mask ? 1.f : 0.f);
    }
    tip("A short magenta stub on every grout-line texel near you, a green one on each texel in a Grass band.");
    const ambmoss::TextureMoss moss    = ambmoss::mossOf(own);
    constexpr const char*      hangs[] = {"Auto", "Moss", "Roots", "Both", "Never"};
    int                        hang    = moss.kind;
    ImGui::SetNextItemWidth(230.f);
    const bool hangOpen = ImGui::BeginCombo("Hanging Moss", hangs[hang]);
    if (!hangOpen)
    {
        noteSpot("moss");
        tip("What hangs from its ceilings and ledges. Auto: by its name.");
    }
    else
    {
        for (int i = 0; i < IM_ARRAYSIZE(hangs); ++i)
        {
            if (ImGui::Selectable(hangs[i], i == moss.kind))
            {
                hang = i;
            }
            noteSpot(va("moss_%d", i));
            if (i == moss.kind)
            {
                ImGui::SetItemDefaultFocus();
            }
        }
        ImGui::EndCombo();
    }
    if (hang != moss.kind)
    {
        editOnce(GroupMoss, "Hanging Moss", [&](Settings& s) { s.moss.kind = hang; });
    }
    if (button("Reset Grass and Moss",
               "reset_growth",
               "Both back to Auto (their lines in grass_textures.txt and ambient_moss.txt removed)."))
    {
        editOnce(GroupGrass | GroupMoss,
                 "Reset Grass and Moss",
                 [](Settings& s)
        {
            s.grass = {};
            s.moss  = {};
        });
    }
}

void drawCopy()
{
    ImGui::SeparatorText("Copy and Paste");
    const auto group = [](const char* label, const unsigned bit)
    {
        bool on = (win.copyGroups & bit) != 0;
        if (ImGui::Checkbox(label, &on))
        {
            win.copyGroups = on ? win.copyGroups | bit : win.copyGroups & ~bit;
        }
    };
    if (button("Copy", "copy", "This texture's settings kept, to paste on another."))
    {
        copy();
    }
    ImGui::SameLine();
    ImGui::BeginDisabled(!win.copied || !win.copyGroups);
    if (button("Paste",
               "paste",
               "The copied settings of the groups ticked here given to this texture (and to its family, with Edit the Whole Family)."))
    {
        paste();
    }
    ImGui::EndDisabled();
    ImGui::SameLine();
    group("Look", GroupLook);
    ImGui::SameLine();
    group("Destruction##copy", GroupDestruction);
    ImGui::SameLine();
    group("Grass##copy", GroupGrass);
    ImGui::SameLine();
    group("Moss##copy", GroupMoss);
    if (win.copied)
    {
        ImGui::TextDisabled("Copied from %s", win.copiedFrom);
    }
}

void drawFamily()
{
    using textweaks::Related;
    char stem[nameSize];
    textweaks::stemOf(win.name, win.how, stem);
    ImGui::SeparatorText(va("Family: %s... (%d)###family", stem, static_cast<int>(win.relatives.size())));
    (void)ImGui::Checkbox("Edit the Whole Family", &win.family);
    noteSpot("family");
    tip("Every change made here goes to all the textures below: the value changed only, what else each has stays.");
    ImGui::SameLine();
    if (ImGui::RadioButton("Same Set", win.how == Related::Set))
    {
        win.how = Related::Set;
    }
    tip("city2_1 with city2_2 and city2_5.");
    ImGui::SameLine();
    if (ImGui::RadioButton("Same Word", win.how == Related::Word))
    {
        win.how = Related::Word;
    }
    tip("city2_1 with city4_7 too.");
    if (button("Copy All of This One's Settings to the Family",
               "to_family",
               "The groups ticked under Copy and Paste, from this texture to each of these."))
    {
        const bool was = win.family;
        win.family     = true;
        copy();
        paste();
        win.family = was;
    }
    // (its members' pictures side by side, two rows of them at once: a click shows one, its name under the mouse)
    const float side = 56.f, gap = ImGui::GetStyle().ItemSpacing.x;
    const int   across = za::max(static_cast<int>((ImGui::GetContentRegionAvail().x - 20.f) / (side + gap)), 1);
    const int   rows   = (static_cast<int>(win.relatives.size()) + across - 1) / across;
    int         picked = -1, n = 0;
    ImGui::BeginChild("relatives", ImVec2{0.f, static_cast<float>(za::min(rows, 2)) * (side + gap) + gap});
    for (const int r : win.relatives)
    {
        const char*      name = textweaks::knownName(r);
        const texture_t* tx   = textureAt(r);
        if (n++ % across != 0)
        {
            ImGui::SameLine();
        }
        ImGui::PushID(r);
        const ImVec2 at = ImGui::GetCursorPos();
        if (ImGui::Selectable("##relative", !q_strcasecmp(name, win.name), 0, ImVec2{side, side}))
        {
            picked = r;
        }
        tip(va("%s%s%s", name, isChanged(name) ? " *" : "", tx ? "" : " (not on this map)"));
        ImGui::SetCursorPos(ImVec2{at.x + 3.f, at.y + 3.f});
        image(tx ? tx->gltexture : nullptr, side - 6.f, isCutout(tx));
        ImGui::SetCursorPos(at);
        ImGui::Dummy(ImVec2{side, side});
        ImGui::PopID();
    }
    ImGui::EndChild();
    if (picked >= 0)
    {
        show(textweaks::knownName(picked), true);
    }
}

void drawTexture()
{
    if (button("Undo", "undo", "The last change taken back (Ctrl+Z).") ||
        (ImGui::IsKeyChordPressed(ImGuiMod_Ctrl | ImGuiKey_Z) && !ImGui::GetIO().WantTextInput))
    {
        takeBack(win.undo, win.redo, true);
    }
    ImGui::SameLine();
    if (button("Redo", "redo", "... and made again (Ctrl+Y).") ||
        (ImGui::IsKeyChordPressed(ImGuiMod_Ctrl | ImGuiKey_Y) && !ImGui::GetIO().WantTextInput))
    {
        takeBack(win.redo, win.undo, false);
    }
    ImGui::SameLine();
    if (button("Reload the Files",
               "reload",
               "The four files read again (edited by hand): texture_tweaks.txt, geomod_textures.txt, grass_textures.txt and ambient_moss.txt."))
    {
        textweaks::load();
        geomodtex::load();
        grass::reloadMarks();
        Cbuf_AddText("vr_moss_marks_reload\n");
        win.undo.clear();
        win.redo.clear();
        q_strlcpy(win.said, "The files read again", sizeof(win.said));
    }
    ImGui::SameLine();
    ImGui::TextDisabled("%s", win.said);
    if (ImGui::Checkbox("Lock", &win.lock) && win.lock && !win.name[0])
    {
        win.lock = false;
    }
    noteSpot("lock");
    tip("Off: the texture under the crosshair is shown. On: this one stays. Picking one from a list or clicking a wall in "
        "the view locks it. The right mouse button held in the view looks round, W A S D walk.");
    ImGui::SameLine();
    if (!win.name[0])
    {
        ImGui::TextUnformatted("Look at a wall, or pick a texture from the list.");
        return;
    }
    ImGui::Text("%s%s", win.name, win.lock ? "" : "  (under the crosshair)");
    if (!win.lock && win.inFront) // (shootlights6: what it can't edit, said)
    {
        ImGui::TextDisabled("In front of it: %s, a model with its own skin. Only the map's textures can be edited here.",
                            win.inFront);
    }

    win.relatives.clear();
    for (int i = 0; i < static_cast<int>(win.textures.size()); ++i)
    {
        if (textweaks::related(textweaks::knownName(i), win.name, win.how))
        {
            win.relatives.pushBack(i);
        }
    }
    ImGui::BeginChild("texture");
    drawPreview(textureAt(numberOf(win.name)));
    drawFamily();
    drawLook();
    drawCopy();
    drawDestruction();
    drawGrowth();
    ImGui::Separator();
    if (button("Reset Everything of This Texture", "reset_all", "Its look, destruction, grass and moss, all as made."))
    {
        editOnce(GroupAll, "Reset", [](Settings& s) { s = {}; });
    }
    ImGui::EndChild();
}

void drawWindow()
{
    win.spotCount   = 0;
    const ImVec2 ds = ImGui::GetIO().DisplaySize;
    if (!win.placed)
    {
        win.placed = true;
        win.w      = za::min(win.w, za::max(winMinW, ds.x * 0.48f)); // (the crosshair's wall stays in sight beside it)
        win.h      = za::min(win.h, ds.y - 32.f);
        win.x      = za::max(0.f, ds.x - win.w - 16.f);
        win.y      = 16.f;
    }
    win.w = za::clamp(win.w, winMinW, za::max(winMinW, ds.x));
    win.h = za::clamp(win.h, winMinH, za::max(winMinH, ds.y));
    win.x = za::clamp(win.x, 0.f, za::max(0.f, ds.x - 96.f));
    win.y = za::clamp(win.y, 0.f, za::max(0.f, ds.y - 32.f));
    ImGui::SetNextWindowPos(ImVec2{win.x, win.y}, ImGuiCond_Appearing);
    ImGui::SetNextWindowSize(ImVec2{win.w, win.h}, ImGuiCond_Appearing);
    ImGui::SetNextWindowSizeConstraints(ImVec2{winMinW, winMinH}, ImVec2{za::max(winMinW, ds.x), za::max(winMinH, ds.y)});
    bool       keep  = true;
    const bool shown = ImGui::Begin("Texture Tweaks", &keep, ImGuiWindowFlags_NoSavedSettings);
    if (!keep || (ImGui::IsKeyPressed(ImGuiKey_Escape, false) && !ImGui::GetIO().WantTextInput))
    {
        win.askClose = true; // (closed after ImGui::End, never from inside the window)
    }
    if (shown)
    {
        ImGui::BeginChild("left", ImVec2{230.f, 0.f}, ImGuiChildFlags_Borders | ImGuiChildFlags_ResizeX);
        drawList();
        ImGui::EndChild();
        ImGui::SameLine();
        ImGui::BeginChild("right");
        drawTexture();
        ImGui::EndChild();
        const ImVec2 p = ImGui::GetWindowPos(), s = ImGui::GetWindowSize();
        win.x = p.x;
        win.y = p.y;
        win.w = s.x;
        win.h = s.y;
    }
    ImGui::End();
}

// ---- Open and close -----------------------------------------------------------------------------------------------------

[[nodiscard]] bool otherTool()
{
    return rigstudio::active() || waveeditor::shown() || waveeditor::holds() || weaponstudio::active() ||
           armourstudio::windowOpen() || reloadstudio::open() || deathstudio::open();
}

void openWindow()
{
    if (win.open || seat::devToolRefused("texstudio window"))
    {
        return;
    }
    if (VR_IsActive())
    {
        Con_Printf("texstudio: the Texture Tweaks window is flat-screen only (start the game with -flatscreenmode)\n");
        return;
    }
    if (otherTool())
    {
        Con_Printf("texstudio: close the other ImGui tool first\n");
        return;
    }
    if (!imgui::ensure())
    {
        Con_Printf("texstudio: ImGui could not be started\n");
        return;
    }
    win.open     = true;
    win.askClose = false;
    Key_ClearStates(); // (keys held as it opens let go: their releases go to the window)
    key_dest = key_game;
    m_state  = m_none;
    Con_Printf("texstudio: window open -- vr_texstudio (or its key) toggles it, Escape or its X closes it\n");
}

void closeWindow()
{
    if (!win.open)
    {
        return;
    }
    end("Changed"); // (a slider still held)
    stopWalking();
    win.open = win.askClose = false;
    if (win.keyPhase > 0)
    {
        ImGui::GetIO().AddKeyEvent(ImGuiKey_Escape, false); // (the test's Escape, never left held)
        win.keyPhase = 0;
    }
    win.clickPhase = 0;
    imgui::want(false);
    IN_Activate();
    Con_Printf("texstudio: window closed\n");
}

// ---- The test (vr_texstudio test) ----------------------------------------------------------------------------------------

void testVerdict()
{
    closeWindow();
    Cvar_Set("vr_textweaks_file", win.lookFile.cStr());
    Cvar_Set("vr_geomod_tex_file", win.geoFile.cStr());
    Cvar_Set("vr_grass_marks_file", win.grassFile.cStr());
    textweaks::load();
    geomodtex::load();
    grass::reloadMarks();
    ambmoss::useMarksFile(nullptr);
    win.undo.clear();
    win.redo.clear();
    win.walkKey = win.dragFrames = 0;
    win.family = win.lock = win.copied = false;
    win.step                           = 0;
    win.tally.verdict(testName);
}

constexpr const char* mossTestFile = "ambient_moss_test.txt";
constexpr ImGuiKey    walkKeys[4]  = {ImGuiKey_W, ImGuiKey_A, ImGuiKey_S, ImGuiKey_D};

[[nodiscard]] za::String hisMoss()
{
    char       path[MAX_OSPATH];
    za::String all;
    (void)files::readText(files::quakevrWritePath("ambient_moss.txt", path, sizeof(path)), all);
    return all;
}

// A wall of another texture in the view beside the window, its middle pressed as the mouse would.
[[nodiscard]] bool clickWall()
{
    const ImVec2 ds = ImGui::GetIO().DisplaySize;
    for (float y = 0.2f; y < 0.8f; y += 0.05f)
    {
        for (float x = 0.03f; x * ds.x < win.x - 24.f; x += 0.03f)
        {
            const texture_t* tx = textureOnScreen(x, y);
            if (tx && q_strcasecmp(textweaks::keyOf(tx->name), win.name) != 0)
            {
                q_strlcpy(win.testWall, textweaks::keyOf(tx->name), sizeof(win.testWall));
                win.clickX = x * ds.x;
                win.clickY = y * ds.y;
                imgui::feedMouse(win.clickX, win.clickY, false, 0.f);
                win.clickPhase = 2;
                return true;
            }
        }
    }
    return false;
}

// How far you went since the key was pressed, along the way it should take you (+ that way), units.
[[nodiscard]] float walked(const int key)
{
    vec3_t f, r, u;
    vec3_t level = {0.f, win.testAngles[YAW], 0.f};
    AngleVectors(level, f, r, u);
    const float* dir  = key == 1 || key == 3 ? f : r;
    const float* at   = cl_entities[cl.viewentity].origin;
    const float  gone = (at[0] - win.testFrom[0]) * dir[0] + (at[1] - win.testFrom[1]) * dir[1];
    return key == 1 || key == 4 ? gone : -gone;
}

void walk(const int key)
{
    VectorCopy(cl_entities[cl.viewentity].origin, win.testFrom);
    VectorCopy(cl.viewangles, win.testAngles);
    win.walkKey = key;
    ImGui::GetIO().AddKeyEvent(walkKeys[key - 1], true);
}

void click(const char* name)
{
    q_strlcpy(win.clickName, name, sizeof(win.clickName));
    win.clickPhase = 1;
    win.clickWait  = 3; // (frames for a scroll to it)
}

// The mock mouse and key, before the frame begins: a click moves there, presses, lets go.
void feedMock()
{
    if (win.keyPhase > 0)
    {
        ImGui::GetIO().AddKeyEvent(ImGuiKey_Escape, win.keyPhase == 1);
        win.keyPhase = win.keyPhase == 1 ? 2 : 0;
    }
    if (win.dragFrames > 0) // (the right button held in the view: 6 pixels right and 3 down a frame, then let go)
    {
        --win.dragFrames;
        win.clickX += 6.f;
        win.clickY += 3.f;
        imgui::feedMouse(win.clickX, win.clickY, false, 0.f, win.dragFrames > 0);
        return;
    }
    if (win.clickPhase == 1 && --win.clickWait <= 0)
    {
        const Spot* s = nullptr;
        for (int i = 0; i < win.spotCount; ++i)
        {
            s = !strcmp(win.spots[i].name, win.clickName) ? &win.spots[i] : s;
        }
        if (!win.tally.check(s != nullptr, testName, va("no widget named %s", win.clickName)))
        {
            win.clickPhase = 0;
            return;
        }
        win.clickX = s->x;
        win.clickY = s->y;
        imgui::feedMouse(win.clickX, win.clickY, false, 0.f);
        win.clickPhase = 2;
    }
    else if (win.clickPhase >= 2)
    {
        imgui::feedMouse(win.clickX, win.clickY, win.clickPhase == 2, 0.f);
        win.clickPhase = win.clickPhase == 2 ? 3 : 0;
    }
}

[[nodiscard]] bool fileHas(const char* file, const char* text)
{
    char       path[MAX_OSPATH];
    za::String all;
    return files::readText(files::quakevrWritePath(file, path, sizeof(path)), all) && strstr(all.cStr(), text) != nullptr;
}

// One step a frame, each on its own condition; a step that waits too long fails as timed out.
void testFrame()
{
    if (win.step == 0 || win.clickPhase != 0 || win.keyPhase != 0 || win.dragFrames != 0)
    {
        return;
    }
    auto&       t      = win.tally;
    const float bright = textweaks::lookOf(win.testTex).bright;
    const auto  after  = [&](const bool ok, const char* what)
    {
        if (ok)
        {
            t.check(true);
            ++win.step;
            win.stepFrames = 0;
            return true;
        }
        if (++win.stepFrames > testStepFrames)
        {
            t.check(false, testName, va("timed out: %s", what));
            testVerdict();
        }
        return false;
    };
    switch (win.step)
    {
        case 1: // drawn, on the crosshair's wall, with a list
            if (after(win.spotCount > 10 && win.name[0] && !win.listed.empty(),
                      "the window drawn on the crosshair's texture"))
            {
                Con_Printf("%s: %s under the crosshair, %d textures on the map\n",
                           testName,
                           win.name,
                           static_cast<int>(win.listed.size()));
                // (a texture with relatives, and one of those)
                for (const int i : win.listed)
                {
                    for (const int k : win.listed)
                    {
                        if (i != k && !win.testTex[0] &&
                            textweaks::related(textweaks::knownName(i), textweaks::knownName(k), textweaks::Related::Set))
                        {
                            q_strlcpy(win.testTex, textweaks::knownName(i), sizeof(win.testTex));
                            q_strlcpy(win.testOther, textweaks::knownName(k), sizeof(win.testOther));
                        }
                    }
                }
                t.check(win.testTex[0] != 0, testName, "no family on this map");
                q_strlcpy(win.search, win.testTex, sizeof(win.search)); // (the search finds it)
            }
            return;
        case 2:
            if (after(win.listed.size() >= 1 && !q_strcasecmp(textweaks::knownName(win.listed[0]), win.testTex),
                      "the search's first row"))
            {
                click("first_listed");
            }
            return;
        case 3:
            if (after(win.lock && !q_strcasecmp(win.name, win.testTex), "a row clicked: shown and locked"))
            {
                click("brightness");
            }
            return;
        case 4: // (a press on the slider sets what is there)
            if (after(bright > 1.1f && !textweaks::unsaved() && fileHas(textweaks::fileName(), win.testTex),
                      "the slider pressed: set and written"))
            {
                t.check(textweaks::lookOf(win.testOther).bright == 1.f, testName, "its relative changed too");
                win.testBright = bright;
                click("undo");
            }
            return;
        case 5:
            if (after(bright == 1.f && !fileHas(textweaks::fileName(), va("%s brightness", win.testTex)), "Undo"))
            {
                click("redo");
            }
            return;
        case 6:
            if (after(bright == win.testBright, "Redo"))
            {
                editOnce(GroupDestruction | GroupGrass,
                         "Test",
                         [](Settings& s)
                {
                    s.marks.size = 2.f;
                    s.grass.kind = grass::Mark::Never;
                });
                t.check(fileHas(geomodtex::fileName(), "size 2.00") && fileHas(grass::marksName(), "never"),
                        testName,
                        "the marks in their files");
                win.copyGroups = GroupLook | GroupDestruction | GroupGrass;
                click("copy");
            }
            return;
        case 7:
            if (after(win.copied, "Copy"))
            {
                show(win.testOther, true);
                click("paste");
            }
            return;
        case 8:
            if (after(same(read(win.testOther), read(win.testTex), win.copyGroups), "Paste: the relative as the first"))
            {
                show(win.testTex, true);
                click("family");
            }
            return;
        case 9:
            if (after(win.family, "Edit the Whole Family"))
            {
                click("reset_look");
            }
            return;
        case 10:
        {
            bool all = win.relatives.size() > 1;
            for (const int r : win.relatives)
            {
                all = all && textweaks::isDefault(textweaks::lookOf(textweaks::knownName(r)));
            }
            if (after(all && geomodtex::marksOf(win.testOther).size == 2.f, "Reset Look on the family, its marks kept"))
            {
                // (the colours and the relief as they are drawn: the family's textures baked)
                editOnce(GroupAll, "Test", [](Settings& s) { s = {}; });
                t.check(geomodtex::count() == 0 && grass::markCount() == 0 && textweaks::count() == 0,
                        testName,
                        "all reset: no line left");
                win.family = false;
                click("moss");
            }
            return;
        }
        case 11: // (its list open: Never)
        {
            bool listed = false;
            for (int i = 0; i < win.spotCount; ++i)
            {
                listed = listed || !strcmp(win.spots[i].name, "moss_4");
            }
            if (after(listed, "Hanging Moss's list opens"))
            {
                click("moss_4");
            }
            return;
        }
        case 12:
        {
            char      own[nameSize];
            const int kind = ambmoss::mossOf(markName(win.testTex, own)).kind;
            if (after(kind == 4 && fileHas(mossTestFile, va("%s never", own)), "Hanging Moss: Never set and written"))
            {
                char path[MAX_OSPATH];
                (void)files::writeText(files::quakevrWritePath(textweaks::fileName(), path, sizeof(path)), "// hand edit");
                click("undo");
            }
            return;
        }
        case 13:
        {
            char own[nameSize];
            if (after(ambmoss::mossOf(markName(win.testTex, own)).kind == 0 && !fileHas(mossTestFile, own),
                      "Hanging Moss: Undo"))
            {
                t.check(fileHas(textweaks::fileName(), "// hand edit"), testName, "moss undo rewrote the looks file");
                t.check(clickWall(), testName, "no wall of another texture beside the window");
            }
            return;
        }
        case 14:
            if (after(win.lock && !q_strcasecmp(win.name, win.testWall),
                      va("a wall clicked: %s shown and locked", win.testWall)))
            {
                Con_Printf("%s: %s picked by a click on its wall\n", testName, win.testWall);
                VectorCopy(cl.viewangles, win.testAngles);
                win.dragFrames = 12; // (from the wall just clicked)
            }
            return;
        case 15:
        {
            const float yaw   = anglemod(win.testAngles[YAW] - cl.viewangles[YAW]);
            const float pitch = cl.viewangles[PITCH] - win.testAngles[PITCH];
            if (after(yaw > 0.5f && yaw < 90.f && pitch > 0.2f && pitch < 45.f && !ImGui::IsMouseDown(ImGuiMouseButton_Right),
                      va("the right button held turns the view (%.1f right, %.1f down)", yaw, pitch)))
            {
                t.check(!q_strcasecmp(win.name, win.testWall), testName, "looking round changed the texture shown");
                VectorCopy(win.testAngles, cl.viewangles);
                walk(1);
            }
            return;
        }
        case 16: // W, then S, A, D: each walks its way while held
        case 18:
        case 20:
        case 22:
            if (after(walked(win.walkKey) > 6.f,
                      va("key %d held walks (%.1f units its way)", win.walkKey, walked(win.walkKey))))
            {
                ImGui::GetIO().AddKeyEvent(walkKeys[win.walkKey - 1], false);
            }
            return;
        case 17: // ... and let go stands still
        case 19:
        case 21:
        case 23:
            if (after(!win.walking[win.walkKey - 1] && za::fabs(cl.velocity[0]) + za::fabs(cl.velocity[1]) < 1.f,
                      va("key %d let go stops", win.walkKey)))
            {
                constexpr int next[4] = {3, 4, 2, 0}; // (W S A D: back where it began)
                const int     key     = next[win.walkKey - 1];
                if (key)
                {
                    walk(key);
                }
                else
                {
                    t.check(hisMoss() == win.mossWas, testName, "ambient_moss.txt was written");
                    win.keyPhase = 1;
                }
            }
            return;
        default: // Escape: closed, the mouse given back
            if (after(!win.open && !imgui::wanted(), "Escape closes it"))
            {
                testVerdict();
            }
            return;
    }
}

void startTest()
{
    win.tally.reset();
    if (VR_IsActive())
    {
        openWindow();
        win.tally.check(!win.open && !imgui::wanted(), testName, "the window opened in a headset session");
        win.tally.verdict(testName);
        return;
    }
    if (!cl.worldmodel)
    {
        Con_Printf("%s: a map first\n", testName);
        return;
    }
    // (files of its own, empty: his are never touched)
    win.lookFile  = za::String{vr_textweaks_file.string};
    win.geoFile   = za::String{vr_geomod_tex_file.string};
    win.grassFile = za::String{vr_grass_marks_file.string};
    char path[MAX_OSPATH];
    Cvar_Set("vr_textweaks_file", "data/texture_tweaks_test.txt");
    Cvar_Set("vr_geomod_tex_file", "data/geomod_textures_test.txt");
    Cvar_Set("vr_grass_marks_file", "grass_textures_test.txt");
    for (const char* file : {textweaks::fileName(), geomodtex::fileName(), grass::marksName()})
    {
        (void)files::writeBytes(files::quakevrWritePath(file, path, sizeof(path)), "", 0);
    }
    (void)files::writeBytes(files::quakevrWritePath(mossTestFile, path, sizeof(path)), "", 0);
    win.mossWas = hisMoss();
    ambmoss::useMarksFile(mossTestFile);
    textweaks::load();
    geomodtex::load();
    grass::reloadMarks();
    win.testTex[0] = win.testOther[0] = win.search[0] = win.name[0] = '\0';
    win.lock = win.family = win.known = win.changedOnly = false;
    win.how                                             = textweaks::Related::Set;
    openWindow();
    win.step       = 1;
    win.stepFrames = 0;
    if (!win.tally.check(win.open, testName, "the window did not open"))
    {
        testVerdict();
    }
}

// vr_texstudio [open|close|toggle|test|<texture>|paint <texture>]
void texstudio_f()
{
    const char* sub = Cmd_Argc() > 1 ? Cmd_Argv(1) : "toggle";
    if (!strcmp(sub, "test"))
    {
        startTest();
    }
    else if (!strcmp(sub, "paint") && Cmd_Argc() > 2) // (shootlights5: on a texture, scrolled to its Paint Lamps)
    {
        openWindow();
        if (win.open)
        {
            show(textweaks::keyOf(Cmd_Argv(2)), true);
            win.toPaint = true;
        }
    }
    else if (!strcmp(sub, "close") || (!strcmp(sub, "toggle") && win.open))
    {
        closeWindow();
    }
    else
    {
        openWindow();
        if (win.open && strcmp(sub, "open") != 0 && strcmp(sub, "toggle") != 0)
        {
            show(textweaks::keyOf(sub), true); // (a texture's name)
        }
    }
}

} // namespace

void init()
{
    Cmd_AddCommand("vr_texstudio", texstudio_f);
}

void frame()
{
    if (!win.open)
    {
        if (win.step != 0)
        {
            testFrame(); // (its last step: the window shut by its Escape)
        }
        return;
    }
    if (VR_IsActive() || otherTool())
    {
        closeWindow(); // (a headset session started, or another tool opened: theirs from now on)
        return;
    }
    imgui::setPanel(0, 0, 0, 1.f); // (the screen only: no headset panel)
    imgui::want(true);
    feedMock();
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
    findTextures();
    if (!win.lock && win.edit.changes.empty() && win.heldId == 0)
    {
        win.inFront = nullptr;
        if (const texture_t* tx = textureOnScreen(0.5f, 0.5f, &win.inFront))
        {
            show(textweaks::keyOf(tx->name), false);
        }
    }
    testFrame();
    if (!win.open)
    {
        return; // (the test's verdict closed it)
    }
    viewInput();
    drawWindow();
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

} // namespace qvr::texstudio
