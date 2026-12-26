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
#include "vr_screenguess.hpp"
#include "vr_seat.hpp"
#include "vr_seat_ctx.hpp"
#include "vr_testkit.hpp"
#include "vr_textweaks.hpp"
#include "vr_texstudio.hpp"
#include "vr_shootlights.hpp"
#include "vr_studiowalk.hpp"
#include "vr_waveeditor.hpp"
#include "vr_weaponstudio.hpp"
#include "vr_weatherstudio.hpp"

#include "thirdparty/imgui/imgui.h"
#include "thirdparty/imgui/imgui_internal.h" // (ScrollbarEx, the wheeling window)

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
constexpr int         maxSpots       = 128;
constexpr int         testStepFrames = 400;
constexpr float       reach          = 8192.f;
constexpr za::SizeT   undoKept       = 100;
constexpr float       maxTexelSide   = 48.f; // Paint Lamps zoomed in: pixels a texel at most
constexpr float       gridTexelSide  = 8.f;  // ... its grid drawn from here
constexpr int         leastScreen    = 4;    // a screen's area: texels a side at least
constexpr int         mostScreens    = 32;   // ... and how many to a texture

// What a texture keeps, by the groups Copy and Paste choose from.
enum Group : unsigned
{
    GroupLook        = 1,
    GroupDestruction = 2,
    GroupGrass       = 4,
    GroupMoss        = 8,
    GroupAll         = 15,
};

enum PaintTool : int
{
    ToolPaint  = 0,
    ToolErase  = 1,
    ToolFill   = 2, // a bright region
    ToolScreen = 3, // computer screens: rectangles drawn, moved, resized
};

// What the left button does to the screen picked.
enum ScreenDrag : int
{
    DragNew   = 0,
    DragMove  = 1,
    DragEdges = 2,
};
enum Edge : unsigned
{
    EdgeLeft   = 1,
    EdgeRight  = 2,
    EdgeTop    = 4,
    EdgeBottom = 8,
};

// A texture's computer screens: the lines of screens.txt that speak of its picture on this map.
struct Screens
{
    int                   w{0}, h{0}; // (0: not on this map, nothing known)
    unsigned long long    picture{0}; // (0: not worked out: no line names a picture)
    geomodtex::ScreenLine own, any;   // its picture's alone; any picture's of its name and size
};

struct Settings
{
    textweaks::Look      look{};
    geomodtex::Marks     marks{};
    za::Vector<za::U8>   paint; // (shootlights5: its painted lamps, paintW x paintH; empty: found from its texels)
    int                  paintW{0}, paintH{0};
    Screens              screens;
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
    bool               mask{false}; // of the painted lamps or the screens alone (the picture's own Undo may take it)
    char               what[32]{};
    za::Vector<Change> changes;
};

struct Spot // a widget's middle, by name (the test's mouse clicks there)
{
    char  name[32];
    float x, y;
};

// Paint Lamps' picture: what of the texture it shows, and where on the screen.
struct PaintView
{
    float scale{0.f};          // pixels a texel as zoomed (0: the whole texture)
    float x{0.f}, y{0.f};      // the texel at its corner (below 0: a margin)
    float px{1.f};             // pixels a texel as drawn
    float left{0.f}, top{0.f}; // its corner on the screen
    float side{256.f};
};

// What a click would do to the mask: the texels the tool covers there, and how many of them it would change.
struct Preview
{
    const texture_t*   tx{nullptr};
    int                x{0}, y{0}, tool{0}, brush{0};
    unsigned           serial{0}; // (the mask's: win.paintSerial)
    za::Vector<za::U8> shape;
    int                covered{0}, changed{0};
    int                fills{0}; // bright regions worked out so far (the test's)
};

struct Feed // a frame of the test's mouse
{
    float    x, y, wheel;
    bool     left, middle;
    ImGuiKey key; // pressed with Ctrl (0: none)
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
    unsigned           paintSerial{1}; // (bumped at each change of paintMask)
    PaintView          view;
    Preview            preview;
    bool               stroking{false}, strokeChanged{false}, panning{false};
    int                strokeX{0}, strokeY{0}, strokeW{0}, strokeH{0}; // its last texel, its texture's size
    int                texelX{0}, texelY{0};                           // under the mouse (may be past the picture)
    bool               overPaint{false}, previewed{false};             // the mouse is over the picture; a preview shown
    bool               toPaint{false};   // (vr_texstudio paint <texture>: scrolled to Paint Lamps once)
    const char*        inFront{nullptr}; // (shootlights6: the model before the texture under the crosshair; null: none)
    int                paintTool{ToolPaint};
    int                brush{1}; // the brush's radius in texels (1: one texel)
    // screens: the areas shown (as kept, taken with the mask; while one is dragged or its corners slid, as they will be)
    za::Vector<geomodtex::ScreenArea> screens;
    geomodtex::ScreenArea             screenWas; // the one dragged, before
    int                               screenPicked{-1}, screenDrag{DragNew};
    unsigned                          screenEdges{0};
    float                             dragX{0.f}, dragY{0.f};
    bool screenOnly{false};  // they are this picture's alone (else any's of the name and size)
    bool screenGuess{false}; // nobody has looked at them yet (screens.txt: guess)

    bool posed{false}; // (vr_texstudio over: the mouse kept on a texel of the picture, for pictures)
    int  poseX{0}, poseY{0};

    studiowalk::Keys walk; // W A S D: walking now

    Spot       spots[maxSpots]{};
    int        spotCount{0};
    int        step{0}, stepFrames{0}, clickPhase{0}, clickWait{0}, keyPhase{0};
    char       clickName[32]{};
    float      clickX{0.f}, clickY{0.f};
    char       testTex[nameSize]{}, testOther[nameSize]{};
    float      testBright{0.f};
    char       testWall[nameSize]{};      // the wall clicked in the view
    int        dragFrames{0}, walkKey{0}; // (the mock's: the right button held, a key held: 1 W, 2 A, 3 S, 4 D)
    vec3_t     testAngles{}, testFrom{};
    za::String mossWas; // his ambient_moss.txt, never touched
    za::String lookFile, geoFile, grassFile;
    // (Paint Lamps' part: paintTest)
    za::Vector<Feed>   feeds;
    za::SizeT          fed{0};
    bool               keyFed{false};
    int                paintStep{0}, paintCase{0}, aimX{0}, aimY{0}, fillsBegan{0};
    za::SizeT          undoBegan{0};
    float              wasX{0.f}, wasY{0.f}, wasTop{0.f}, wasScale{0.f}, wasViewX{0.f}, wasViewY{0.f};
    za::Vector<za::U8> maskFirst, maskBegan, maskStroke, foreseen;
    za::String         paintWas, fileBegan, fileStroke; // paintWas: his lamp_paint.txt, never touched
    // (the screens' own test: screenTest)
    bool                              screensTested{false};
    za::String                        screensWas; // his screens.txt, never touched
    za::Vector<geomodtex::ScreenArea> screensKept;
    testkit::Tally                    tally;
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

[[nodiscard]] const qmodel_t* theMap()
{
    return cl.worldmodel;
}

void findTextures()
{
    win.textures.clear();
    for (int i = 0; textweaks::knownName(i)[0]; ++i)
    {
        win.textures.pushBack(nullptr);
    }
    const qmodel_t* m = theMap();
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

[[nodiscard]] const za::U8* texelsOf(const texture_t* tx)
{
    return reinterpret_cast<const za::U8*>(tx + 1);
}

[[nodiscard]] bool isPicture(const texture_t* tx) // of a size that lamps and screens are kept for
{
    return tx && tx->width > 0 && tx->height > 0 && tx->width <= 1024 && tx->height <= 1024;
}

// `picture`: its number worked out whatever the lines say (an edit's; else only where a line names one).
[[nodiscard]] Screens readScreens(const char* name, const bool picture)
{
    const texture_t* tx = textureAt(numberOf(name));
    Screens          s;
    if (!isPicture(tx))
    {
        return s;
    }
    s.w   = static_cast<int>(tx->width);
    s.h   = static_cast<int>(tx->height);
    s.any = geomodtex::screenLine(name, s.w, s.h, 0);
    if (picture || geomodtex::screenPictures(name, s.w, s.h))
    {
        s.picture = geomodtex::pictureOf(s.w, s.h, texelsOf(tx));
        s.own     = geomodtex::screenLine(name, s.w, s.h, s.picture);
    }
    return s;
}

[[nodiscard]] bool hasScreens(const char* name)
{
    const Screens s = readScreens(name, false);
    return s.own.has || s.any.has;
}

[[nodiscard]] Settings read(const char* name, const bool picture = false)
{
    char     own[nameSize];
    Settings s;
    s.screens = readScreens(name, picture);
    s.look    = textweaks::lookOf(name);
    s.marks   = geomodtex::marksOf(name);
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

[[nodiscard]] bool same(const za::Vector<geomodtex::ScreenArea>& a, const za::Vector<geomodtex::ScreenArea>& b)
{
    bool equal = a.size() == b.size();
    for (za::SizeT i = 0; equal && i < a.size(); ++i)
    {
        equal = a[i] == b[i];
    }
    return equal;
}

[[nodiscard]] bool same(const geomodtex::ScreenLine& a, const geomodtex::ScreenLine& b)
{
    return a.has == b.has && a.guess == b.guess && same(a.areas, b.areas);
}

[[nodiscard]] bool same(const Screens& a, const Screens& b)
{
    return same(a.own, b.own) && same(a.any, b.any);
}

// Nothing set, for the same picture.
[[nodiscard]] Settings asMade(const Settings& s)
{
    Settings none;
    none.screens.w       = s.screens.w;
    none.screens.h       = s.screens.h;
    none.screens.picture = s.screens.picture;
    return none;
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
           (!(groups & GroupDestruction) || (same(a.marks, b.marks) && samePaint(a, b) && same(a.screens, b.screens))) &&
           (!(groups & GroupGrass) || same(a.grass, b.grass)) && (!(groups & GroupMoss) || same(a.moss, b.moss));
}

// The lines of `s` in screens.txt, for the picture they were read of (another map may show another by now).
[[nodiscard]] bool writeScreens(const char* name, const Screens& s)
{
    bool       ok   = true;
    const auto line = [&](const unsigned long long picture, const geomodtex::ScreenLine& to)
    {
        if (!same(geomodtex::screenLine(name, s.w, s.h, picture), to))
        {
            ok = geomodtex::setScreenLine(name, s.w, s.h, picture, to) && ok;
        }
    };
    if (s.w > 0)
    {
        line(0, s.any);
        if (s.picture)
        {
            line(s.picture, s.own);
        }
    }
    return ok;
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
    if (groups & GroupDestruction)
    {
        ok = writeScreens(name, s.screens) && ok;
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
        c.before = c.after = read(name, (groups & GroupDestruction) != 0);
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
        c.after = read(c.name, (win.edit.groups & GroupDestruction) != 0); // (as kept: clamped)
        changed = changed || !same(c.before, c.after, win.edit.groups);
    }
    if (changed)
    {
        q_snprintf(win.said, sizeof(win.said), "%s: %s%s", what, win.name, win.edit.changes.size() > 1 ? " and its family" : "");
        q_strlcpy(win.edit.what, what, sizeof(win.edit.what));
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

void endStroke();

// The texture shown changed: an edit under way ends on the one it was for.
void show(const char* name, const bool lock)
{
    if (q_strcasecmp(name, win.name))
    {
        endStroke();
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
    studiowalk::frame(win.walk);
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

// A texture's image from a to b, its alpha (a fullbright's mark, a relief's height) not taken as see-through but a
// cutout's. Sharp: its texels not smoothed.
void drawImage(ImDrawList* list, const gltexture_t* glt, const ImVec2 a, const ImVec2 b, const bool cutout, const bool sharp)
{
    if (!cutout)
    {
        list->AddCallback([](const ImDrawList*, const ImDrawCmd*) { glDisable(GL_BLEND); }, nullptr);
    }
    if (sharp)
    {
        list->AddCallback(ImGui::GetPlatformIO().DrawCallback_SetSamplerNearest, nullptr);
    }
    list->AddImage(static_cast<ImTextureID>(glt->texnum), a, b);
    if (sharp)
    {
        list->AddCallback(ImGui::GetPlatformIO().DrawCallback_SetSamplerLinear, nullptr);
    }
    if (!cutout)
    {
        list->AddCallback([](const ImDrawList*, const ImDrawCmd*) { glEnable(GL_BLEND); }, nullptr);
    }
}

// ... in a square of `side`.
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
    if (!ImGui::IsItemVisible())
    {
        return;
    }
    const ImVec2 a{at.x + (side - size.x) * 0.5f, at.y + (side - size.y) * 0.5f};
    drawImage(ImGui::GetWindowDrawList(), glt, a, ImVec2{a.x + size.x, a.y + size.y}, cutout, false);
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
    lookRow("Puddles",
            "puddles",
            &Look::puddles,
            textweaks::maxPuddles,
            "How much of it the rain floods, times the map's Puddles (1: automatic, by its relief; 0: never). Seen at once where it rains.");
    if (button("Reset Look", "reset_look", "All five back to as made."))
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

// ---- Paint Lamps ------------------------------------------------------------------------------------------------------

// The texels of a W x H texture the round brush covers about x0, y0 (none past its edges).
template <typename F>
void brushTexels(const int x0, const int y0, const int W, const int H, const F& texel)
{
    const int r = win.brush - 1;
    for (int y = za::max(y0 - r, 0); y <= za::min(y0 + r, H - 1); ++y)
    {
        for (int x = za::max(x0 - r, 0); x <= za::min(x0 + r, W - 1); ++x)
        {
            if ((x - x0) * (x - x0) + (y - y0) * (y - y0) <= r * r)
            {
                texel(static_cast<za::SizeT>(y * W + x));
            }
        }
    }
}

[[nodiscard]] za::U8 toolMark() // what the tool makes of a texel: a lamp's (1) or not (0)
{
    return win.paintTool == ToolErase ? 0 : 1;
}

// The mask changed: the preview is worked out again.
void maskTouched()
{
    ++win.paintSerial;
}

// What a click on texel x, y would cover with the tool in hand, kept until the texel, the tool or the mask is another.
void preview(const texture_t* tx, const int x, const int y)
{
    Preview& p = win.preview;
    if (p.tx == tx && p.x == x && p.y == y && p.tool == win.paintTool && p.brush == win.brush && p.serial == win.paintSerial)
    {
        return;
    }
    const int W = static_cast<int>(tx->width), H = static_cast<int>(tx->height);
    p.tx     = tx;
    p.x      = x;
    p.y      = y;
    p.tool   = win.paintTool;
    p.brush  = win.brush;
    p.serial = win.paintSerial;
    p.shape.assign(win.paintMask.size(), 0);
    if (win.paintTool != ToolFill)
    {
        brushTexels(x, y, W, H, [&](const za::SizeT i) { p.shape[i] = 1; });
    }
    else if (x >= 0 && y >= 0 && x < W && y < H)
    {
        fillRegion(tx, x, y, p.shape);
        ++p.fills;
    }
    p.covered = p.changed = 0;
    for (za::SizeT i = 0; i < p.shape.size(); ++i)
    {
        p.covered += p.shape[i];
        p.changed += p.shape[i] && win.paintMask[i] != toolMark() ? 1 : 0;
    }
}

// The mask `mask` kept for the texture shown (and its family): one step of the window's Undo.
void keepMask(const char* what, const za::Vector<za::U8>& mask, const int W, const int H)
{
    begin(GroupDestruction);
    win.edit.mask = true;
    apply([&](Settings& s)
    {
        s.paint  = mask;
        s.paintW = W;
        s.paintH = H;
    });
    end(what);
}

// ---- Screens: a texture's computer screens (screens.txt), rectangles over the same picture ----------------------------

// The shown texture's screens as kept.
void takeScreens(const texture_t* tx)
{
    const Screens                s    = readScreens(win.name, false);
    const geomodtex::ScreenLine& line = s.own.has ? s.own : s.any;
    win.screenOnly                    = line.has ? s.own.has : win.screenOnly;
    win.screenGuess                   = line.guess;
    if (!geomodtex::screensOf(win.name, s.w, s.h, texelsOf(tx), win.screens))
    {
        win.screens.clear();
    }
    if (win.screenPicked >= static_cast<int>(win.screens.size()))
    {
        win.screenPicked = -1;
    }
}

// `areas` kept as the shown texture's screens (and those of its family's textures of its size): one step of Undo.
void keepScreens(const char* what, const za::Vector<geomodtex::ScreenArea>& areas)
{
    const Screens shown = readScreens(win.name, false);
    begin(GroupDestruction);
    win.edit.mask = true;
    apply([&](Settings& s)
    {
        if (s.screens.w == shown.w && s.screens.h == shown.h)
        {
            geomodtex::ScreenLine& line = win.screenOnly ? s.screens.own : s.screens.any;
            line.areas                  = areas;
            line.guess                  = false;
            line.has = !areas.empty() || (win.screenOnly && s.screens.any.has); // (none, whatever any's)
        }
    });
    end(what);
    win.paintGen = 0xffffffffu; // (shown again as kept)
}

// What is marked made this picture's alone, or any's of its name and size.
void screensFor(const bool only)
{
    win.screenOnly = only;
    begin(GroupDestruction);
    win.edit.mask = true;
    apply([&](Settings& s)
    {
        geomodtex::ScreenLine& from = only ? s.screens.any : s.screens.own;
        geomodtex::ScreenLine& to   = only ? s.screens.own : s.screens.any;
        if (from.guess || !from.areas.empty())
        {
            to = from;
        }
        from = {};
    });
    end(only ? "This Picture Only" : "Any Picture");
}

// The screen at fx, fy (texels), the picked one first; `edges`: those of its edges held there. -1 none.
[[nodiscard]] int screenUnder(const float fx, const float fy, unsigned& edges)
{
    const auto on = [&](const int i)
    {
        const geomodtex::ScreenArea& a  = win.screens[static_cast<za::SizeT>(i)];
        const float                  x0 = static_cast<float>(a.x0), x1 = static_cast<float>(a.x1);
        const float                  y0 = static_cast<float>(a.y0), y1 = static_cast<float>(a.y1);
        const float                  hold = za::min(7.f / win.view.px, za::min(x1 - x0, y1 - y0) * 0.25f);
        if (fx < x0 - hold || fx > x1 + hold || fy < y0 - hold || fy > y1 + hold)
        {
            return false;
        }
        edges = (fx < x0 + hold ? EdgeLeft : 0u) | (fx > x1 - hold ? EdgeRight : 0u) | (fy < y0 + hold ? EdgeTop : 0u) |
                (fy > y1 - hold ? EdgeBottom : 0u);
        return true;
    };
    edges = 0;
    if (win.screenPicked >= 0 && on(win.screenPicked))
    {
        return win.screenPicked;
    }
    for (int i = 0; i < static_cast<int>(win.screens.size()); ++i)
    {
        if (on(i))
        {
            return i;
        }
    }
    return -1;
}

// The picked screen as the mouse at fx, fy has it, in a W x H texture.
void dragScreen(const float fx, const float fy, const int W, const int H)
{
    geomodtex::ScreenArea        a   = win.screenWas;
    const geomodtex::ScreenArea& was = win.screenWas;
    const int dx = static_cast<int>(roundf(fx - win.dragX)), dy = static_cast<int>(roundf(fy - win.dragY));
    if (win.screenDrag == DragNew)
    {
        const int mx = za::clamp(static_cast<int>(floorf(fx)), 0, W - 1),
                  my = za::clamp(static_cast<int>(floorf(fy)), 0, H - 1);
        a.x0         = za::min(was.x0, mx);
        a.x1         = za::max(was.x0, mx) + 1;
        a.y0         = za::min(was.y0, my);
        a.y1         = za::max(was.y0, my) + 1;
    }
    else if (win.screenDrag == DragMove)
    {
        const int x = za::clamp(dx, -was.x0, W - was.x1), y = za::clamp(dy, -was.y0, H - was.y1);
        a.x0 += x;
        a.x1 += x;
        a.y0 += y;
        a.y1 += y;
    }
    else
    {
        a.x0 = win.screenEdges & EdgeLeft ? za::clamp(was.x0 + dx, 0, was.x1 - leastScreen) : a.x0;
        a.x1 = win.screenEdges & EdgeRight ? za::clamp(was.x1 + dx, was.x0 + leastScreen, W) : a.x1;
        a.y0 = win.screenEdges & EdgeTop ? za::clamp(was.y0 + dy, 0, was.y1 - leastScreen) : a.y0;
        a.y1 = win.screenEdges & EdgeBottom ? za::clamp(was.y1 + dy, was.y0 + leastScreen, H) : a.y1;
    }
    a.corner                                              = za::min(a.corner, za::min(a.x1 - a.x0, a.y1 - a.y0) / 2);
    win.screens[static_cast<za::SizeT>(win.screenPicked)] = a;
}

// The left button over the picture: on a screen it moves it, on its edge resizes it, elsewhere draws a new one.
void screenMouse(const bool over, const float fx, const float fy, const int W, const int H)
{
    unsigned  edges = win.screenEdges;
    const int under = win.stroking ? win.screenPicked : (over ? screenUnder(fx, fy, edges) : -1);
    if (under >= 0 && !(win.stroking && win.screenDrag == DragNew))
    {
        const bool across = (edges & (EdgeLeft | EdgeRight)) != 0, down = (edges & (EdgeTop | EdgeBottom)) != 0;
        const bool falls = (edges & EdgeLeft) != 0 == ((edges & EdgeTop) != 0); // (top left, bottom right)
        ImGui::SetMouseCursor(
            across && down
                ? (falls ? ImGuiMouseCursor_ResizeNWSE : ImGuiMouseCursor_ResizeNESW)
                : (across ? ImGuiMouseCursor_ResizeEW : (down ? ImGuiMouseCursor_ResizeNS : ImGuiMouseCursor_ResizeAll)));
    }
    if (over && !win.panning && !win.stroking && ImGui::IsMouseClicked(ImGuiMouseButton_Left))
    {
        const int x = static_cast<int>(floorf(fx)), y = static_cast<int>(floorf(fy));
        win.screenPicked = under;
        if (under < 0 && (x < 0 || y < 0 || x >= W || y >= H || win.screens.size() >= mostScreens))
        {
            return; // (beside the texture)
        }
        if (under < 0)
        {
            win.screens.pushBack(geomodtex::ScreenArea{x, y, x + 1, y + 1, 0});
            win.screenPicked = static_cast<int>(win.screens.size()) - 1;
        }
        win.screenDrag  = under < 0 ? DragNew : (edges ? DragEdges : DragMove);
        win.screenEdges = edges;
        win.screenWas   = win.screens[static_cast<za::SizeT>(win.screenPicked)];
        win.dragX       = fx;
        win.dragY       = fy;
        win.stroking    = true;
    }
    else if (win.stroking)
    {
        dragScreen(fx, fy, W, H);
    }
    if (win.stroking && !ImGui::IsMouseDown(ImGuiMouseButton_Left))
    {
        endStroke();
    }
}

// The screen dragged is let go: kept if it is another; a click that drew nothing to speak of picks none.
void endScreenDrag()
{
    constexpr const char*       did[]  = {"Draw Screen", "Move Screen", "Resize Screen"};
    const bool                  drawn  = win.screenDrag == DragNew;
    const geomodtex::ScreenArea a      = win.screens[static_cast<za::SizeT>(win.screenPicked)];
    const bool                  enough = a.x1 - a.x0 >= leastScreen && a.y1 - a.y0 >= leastScreen;
    if (drawn && !enough)
    {
        win.screens.popBack();
        win.screenPicked = -1;
    }
    else if (drawn || !(a == win.screenWas))
    {
        const za::Vector<geomodtex::ScreenArea> areas = win.screens;
        keepScreens(did[za::clamp(win.screenDrag, 0, 2)], areas);
    }
}

// The stroke under way ends: kept, if it changed a texel.
void endStroke()
{
    if (!win.stroking)
    {
        return;
    }
    constexpr const char* did[] = {"Paint Lamps", "Erase Lamps", "Fill Lamps"};
    win.stroking                = false;
    if (win.paintTool == ToolScreen)
    {
        endScreenDrag();
        return;
    }
    if (win.strokeChanged)
    {
        const za::Vector<za::U8> mask = win.paintMask;
        keepMask(did[za::clamp(win.paintTool, 0, 2)], mask, win.strokeW, win.strokeH);
        win.paintGen = 0xffffffffu; // (shown again as kept)
    }
}

// `from`'s latest step is one of the shown texture's mask: the mask's own Undo (or Redo) may take it. Any other step
// it leaves to the window's: never one taken back unseen.
[[nodiscard]] bool maskStep(const za::Vector<Edit>& from)
{
    if (from.empty() || !from.back().mask)
    {
        return false;
    }
    for (const Change& c : from.back().changes)
    {
        if (!q_strcasecmp(c.name, win.name))
        {
            return true;
        }
    }
    return false;
}

// The mask's Undo or Redo, by its button or its key with the mouse over the picture.
void maskTakeBack(const bool undo)
{
    za::Vector<Edit>& from = undo ? win.undo : win.redo;
    if (win.stroking)
    {
        return;
    }
    if (maskStep(from))
    {
        takeBack(from, undo ? win.redo : win.undo, undo);
        return;
    }
    if (!from.empty())
    {
        q_snprintf(win.said,
                   sizeof(win.said),
                   "Not this picture's: %s of %s (%s up here)",
                   from.back().what,
                   from.back().changes[0].name,
                   undo ? "Undo" : "Redo");
    }
}

void maskButton(const bool undo)
{
    const za::Vector<Edit>& from = undo ? win.undo : win.redo;
    ImGui::BeginDisabled(!maskStep(from));
    if (ImGui::Button(undo ? "Undo##mask" : "Redo##mask"))
    {
        maskTakeBack(undo);
    }
    ImGui::EndDisabled();
    noteSpot(undo ? "mask_undo" : "mask_redo");
    if (!ImGui::IsItemHovered(ImGuiHoveredFlags_DelayShort | ImGuiHoveredFlags_AllowWhenDisabled))
    {
        return;
    }
    const char* key = undo ? "Ctrl+Z" : "Ctrl+Y";
    if (from.empty() || maskStep(from))
    {
        ImGui::SetTooltip(undo ? "The last change on this picture taken back: a stroke, a fill, a screen drawn, moved or\n"
                                 "removed (%s with the mouse over the picture)."
                               : "... and made again (%s with the mouse over the picture).",
                          key);
    }
    else
    {
        ImGui::SetTooltip("The latest change is not of this picture: %s of %s.\nThe %s at the top of the window takes it.",
                          from.back().what,
                          from.back().changes[0].name,
                          undo ? "Undo" : "Redo");
    }
}

// The picture's view: at its ends it stays on the picture; an axis that fits is centred.
void placeView(const int W, const int H)
{
    PaintView&  v     = win.view;
    const float fit   = v.side / static_cast<float>(za::max(W, H));
    const float big   = za::max(maxTexelSide, fit * 2.f);
    v.px              = v.scale > fit * 1.001f ? za::min(v.scale, big) : fit;
    v.scale           = v.scale > fit * 1.001f ? v.px : 0.f; // (0: fitted, also when the window's size changes)
    const float span  = v.side / v.px;
    const auto  place = [&](const float at, const float size)
    { return size <= span ? (size - span) * 0.5f : za::clamp(at, 0.f, size - span); };
    v.x = place(v.x, static_cast<float>(W));
    v.y = place(v.y, static_cast<float>(H));
}

// ... zoomed `times`, what is at sx, sy (pixels from the picture's corner) staying there.
void zoomView(const int W, const int H, const float times, const float sx, const float sy)
{
    PaintView&  v = win.view;
    const float x = v.x + sx / v.px, y = v.y + sy / v.px;
    v.scale = v.px * times;
    placeView(W, H);
    v.x = x - sx / v.px;
    v.y = y - sy / v.px;
    placeView(W, H);
}

// The texels x0..x1-1, y0..y1-1 of a texture (those in the view), drawn in runs.
struct Texels
{
    int x0, y0, x1, y1;
};

[[nodiscard]] ImVec2 onScreen(const float x, const float y)
{
    const PaintView& v = win.view;
    return ImVec2{v.left + (x - v.x) * v.px, v.top + (y - v.y) * v.px};
}

// ... a texel's middle.
[[nodiscard]] ImVec2 texelSpot(const int x, const int y)
{
    return onScreen(static_cast<float>(x) + 0.5f, static_cast<float>(y) + 0.5f);
}

template <typename F>
void fillTexels(ImDrawList* list, const Texels& t, const F& in, const ImU32 colour)
{
    for (int y = t.y0; y < t.y1; ++y)
    {
        for (int x = t.x0; x < t.x1; ++x)
        {
            const int from = x;
            while (x < t.x1 && in(x, y))
            {
                ++x;
            }
            if (x > from)
            {
                list->AddRectFilled(onScreen(static_cast<float>(from), static_cast<float>(y)),
                                    onScreen(static_cast<float>(x), static_cast<float>(y + 1)),
                                    colour);
            }
        }
    }
}

// The edges between texels that are in and texels that are not, `thick` pixels wide.
template <typename F>
void outlineTexels(ImDrawList* list, const Texels& t, const F& in, const ImU32 colour, const float thick)
{
    const float half = thick * 0.5f;
    const auto  line = [&](const float x0, const float y0, const float x1, const float y1)
    {
        const ImVec2 a = onScreen(x0, y0), b = onScreen(x1, y1);
        list->AddRectFilled(ImVec2{a.x - half, a.y - half}, ImVec2{b.x + half, b.y + half}, colour);
    };
    for (int y = t.y0; y <= t.y1; ++y)
    {
        for (int x = t.x0; x < t.x1; ++x)
        {
            const int from = x;
            while (x < t.x1 && in(x, y - 1) != in(x, y))
            {
                ++x;
            }
            if (x > from)
            {
                line(static_cast<float>(from), static_cast<float>(y), static_cast<float>(x), static_cast<float>(y));
            }
        }
    }
    for (int x = t.x0; x <= t.x1; ++x)
    {
        for (int y = t.y0; y < t.y1; ++y)
        {
            const int from = y;
            while (y < t.y1 && in(x - 1, y) != in(x, y))
            {
                ++y;
            }
            if (y > from)
            {
                line(static_cast<float>(x), static_cast<float>(from), static_cast<float>(x), static_cast<float>(y));
            }
        }
    }
}

// The screens over the picture, their exact texels: orange, the picked one lighter with its corners marked.
void drawScreens(ImDrawList* list, const Texels& shown)
{
    const float thick = win.view.px >= gridTexelSide ? 2.f : 1.f;
    for (int i = 0; i < static_cast<int>(win.screens.size()); ++i)
    {
        const geomodtex::ScreenArea& a      = win.screens[static_cast<za::SizeT>(i)];
        const bool                   picked = i == win.screenPicked && win.paintTool == ToolScreen;
        const ImU32                  line   = picked ? IM_COL32(255, 225, 120, 255) : IM_COL32(255, 150, 30, 255);
        const auto                   in     = [&](const int x, const int y) { return a.covers(x, y); };
        if (win.paintTool == ToolScreen)
        {
            fillTexels(list, shown, in, picked ? IM_COL32(255, 200, 80, 60) : IM_COL32(255, 150, 30, 45));
        }
        outlineTexels(list, shown, in, IM_COL32(0, 0, 0, 255), thick + 2.f);
        outlineTexels(list, shown, in, line, thick);
        for (int k = 0; picked && k < 4; ++k)
        {
            const ImVec2 c = onScreen(static_cast<float>(k & 1 ? a.x1 : a.x0), static_cast<float>(k & 2 ? a.y1 : a.y0));
            list->AddRectFilled(ImVec2{c.x - 4.f, c.y - 4.f}, ImVec2{c.x + 4.f, c.y + 4.f}, IM_COL32(0, 0, 0, 255));
            list->AddRectFilled(ImVec2{c.x - 3.f, c.y - 3.f}, ImVec2{c.x + 3.f, c.y + 3.f}, line);
        }
    }
}

// The picture in its view: its texels, its lamps in green, its screens in orange, a grid when they are large, and what
// a click would change.
void drawMaskPicture(const texture_t* tx, const bool previewed)
{
    const PaintView& v = win.view;
    const int        W = static_cast<int>(tx->width), H = static_cast<int>(tx->height);
    ImDrawList*      list = ImGui::GetWindowDrawList();
    const ImVec2     a{v.left, v.top}, b{v.left + v.side, v.top + v.side};
    const ImVec2     p0 = onScreen(0.f, 0.f), p1 = onScreen(static_cast<float>(W), static_cast<float>(H));
    const Texels     shown{za::max(static_cast<int>(floorf(v.x)), 0),
                           za::max(static_cast<int>(floorf(v.y)), 0),
                           za::min(static_cast<int>(ceilf(v.x + v.side / v.px)), W),
                           za::min(static_cast<int>(ceilf(v.y + v.side / v.px)), H)};
    list->PushClipRect(a, b, true);
    list->AddRectFilled(a, b, IM_COL32(24, 24, 28, 255));
    if (tx->gltexture && tx->gltexture->texnum)
    {
        // (sharp texels; a replacement image with more pixels than the screen has here stays smoothed)
        const bool sharp = v.px * static_cast<float>(W) >= static_cast<float>(tx->gltexture->width);
        drawImage(list, tx->gltexture, p0, p1, isCutout(tx), sharp);
    }
    const auto at     = [&](const int x, const int y) { return static_cast<za::SizeT>(y * W + x); };
    const auto within = [&](const int x, const int y) { return x >= 0 && y >= 0 && x < W && y < H; };
    fillTexels(list, shown, [&](const int x, const int y) {
        return win.paintMask[at(x, y)] != 0;
    }, IM_COL32(40, 255, 90, 120));
    if (v.px >= gridTexelSide)
    {
        for (int x = shown.x0; x <= shown.x1; ++x)
        {
            const ImVec2 top = onScreen(static_cast<float>(x), static_cast<float>(shown.y0));
            list->AddRectFilled(top, ImVec2{top.x + 1.f, za::min(p1.y, b.y)}, IM_COL32(128, 128, 128, 90));
        }
        for (int y = shown.y0; y <= shown.y1; ++y)
        {
            const ImVec2 left = onScreen(static_cast<float>(shown.x0), static_cast<float>(y));
            list->AddRectFilled(left, ImVec2{za::min(p1.x, b.x), left.y + 1.f}, IM_COL32(128, 128, 128, 90));
        }
    }
    drawScreens(list, shown);
    list->PopClipRect();
    if (!previewed || win.preview.covered == 0)
    {
        return;
    }
    // (cyan: marked; magenta, crossed out: erased. The outline is the brush or the region whole, on black so that it
    // reads on any texture; only the texels that would change are filled)
    const Preview& p      = win.preview;
    const bool     erase  = p.tool == ToolErase;
    const ImU32    line   = erase ? IM_COL32(255, 60, 235, 255) : IM_COL32(60, 245, 255, 255);
    const ImU32    fill   = erase ? IM_COL32(255, 40, 220, 120) : IM_COL32(40, 225, 255, 150);
    const auto     covers = [&](const int x, const int y) { return within(x, y) && p.shape[at(x, y)] != 0; };
    const auto changes = [&](const int x, const int y) { return covers(x, y) && win.paintMask[at(x, y)] != toolMark(); };
    list->PushClipRect(ImVec2{a.x - 2.f, a.y - 2.f}, ImVec2{b.x + 2.f, b.y + 2.f}, true);
    fillTexels(list, shown, changes, fill);
    if (erase && v.px >= 6.f)
    {
        for (int y = shown.y0; y < shown.y1; ++y)
        {
            for (int x = shown.x0; x < shown.x1; ++x)
            {
                if (changes(x, y))
                {
                    const ImVec2 c0 = onScreen(static_cast<float>(x) + 0.2f, static_cast<float>(y) + 0.2f);
                    const ImVec2 c1 = onScreen(static_cast<float>(x) + 0.8f, static_cast<float>(y) + 0.8f);
                    list->AddLine(c0, c1, line, 1.5f);
                    list->AddLine(ImVec2{c0.x, c1.y}, ImVec2{c1.x, c0.y}, line, 1.5f);
                }
            }
        }
    }
    const float thick = v.px >= gridTexelSide ? 2.f : 1.f;
    outlineTexels(list, shown, covers, IM_COL32(0, 0, 0, 255), thick + 2.f);
    outlineTexels(list, shown, covers, line, thick);
    list->PopClipRect();
}

// The scroll bars under and beside the picture, while it is larger than its view.
void viewBars(const int W, const int H, const float bar)
{
    PaintView& v = win.view;
    for (const bool across : {true, false})
    {
        const float  size  = static_cast<float>(across ? W : H) * v.px;
        float&       at    = across ? v.x : v.y;
        const ImRect place = across ? ImRect{v.left, v.top + v.side + 2.f, v.left + v.side, v.top + v.side + 2.f + bar}
                                    : ImRect{v.left + v.side + 2.f, v.top, v.left + v.side + 2.f + bar, v.top + v.side};
        ImS64        pos   = static_cast<ImS64>(at * v.px);
        if (size > v.side + 1.f &&
            ImGui::ScrollbarEx(place,
                               ImGui::GetID(across ? "##paint_across" : "##paint_down"),
                               across ? ImGuiAxis_X : ImGuiAxis_Y,
                               &pos,
                               static_cast<ImS64>(v.side),
                               static_cast<ImS64>(size)))
        {
            at = static_cast<float>(pos) / v.px; // (held: the next frame's view)
        }
    }
}

// The mouse over the picture: the wheel zooms to the texel under it, the middle button drags the picture, the left one
// paints, erases or fills. The picture is an item of its own that takes the press, so the window never moves with it.
void paintMouse(const texture_t* tx, const bool over)
{
    PaintView&     v  = win.view;
    const ImGuiIO& io = ImGui::GetIO();
    const int      W = static_cast<int>(tx->width), H = static_cast<int>(tx->height);
    // (a page scrolled past the picture keeps the wheel until the mouse moves: ImGui's wheeling window)
    if (over && !ImGui::GetCurrentContext()->WheelingWindow)
    {
        (void)ImGui::SetItemKeyOwner(ImGuiKey_MouseWheelX);
        (void)ImGui::SetItemKeyOwner(ImGuiKey_MouseWheelY);
        if (io.MouseWheel != 0.f)
        {
            zoomView(W, H, powf(1.25f, io.MouseWheel), io.MousePos.x - v.left, io.MousePos.y - v.top);
        }
    }
    if (win.panning)
    {
        win.panning = ImGui::IsMouseDown(ImGuiMouseButton_Middle);
        v.x -= io.MouseDelta.x / v.px;
        v.y -= io.MouseDelta.y / v.px;
        placeView(W, H);
    }
    else if (over && !win.stroking && ImGui::IsMouseClicked(ImGuiMouseButton_Middle))
    {
        win.panning = true;
    }
    if (!ImGui::IsMousePosValid())
    {
        endStroke(); // (the game's window left for another)
        return;
    }
    const int mx = static_cast<int>(floorf(v.x + (io.MousePos.x - v.left) / v.px));
    const int my = static_cast<int>(floorf(v.y + (io.MousePos.y - v.top) / v.px));
    win.texelX   = mx;
    win.texelY   = my;
    if (win.paintTool == ToolScreen)
    {
        screenMouse(over, v.x + (io.MousePos.x - v.left) / v.px, v.y + (io.MousePos.y - v.top) / v.px, W, H);
        return;
    }
    const auto stamp = [&](const int x, const int y)
    {
        brushTexels(x,
                    y,
                    W,
                    H,
                    [&](const za::SizeT i)
        {
            if (win.paintMask[i] != toolMark())
            {
                win.paintMask[i]  = toolMark();
                win.strokeChanged = true;
                maskTouched();
            }
        });
    };
    if (over && !win.panning && !win.stroking && ImGui::IsMouseClicked(ImGuiMouseButton_Left))
    {
        win.stroking      = true;
        win.strokeChanged = false;
        win.strokeW       = W;
        win.strokeH       = H;
        win.strokeX       = mx;
        win.strokeY       = my;
        if (win.paintTool != ToolFill)
        {
            stamp(mx, my);
        }
        else
        {
            preview(tx, mx, my); // (what was shown is what is marked)
            for (za::SizeT i = 0; i < win.paintMask.size(); ++i)
            {
                win.paintMask[i] = win.paintMask[i] || win.preview.shape[i] ? 1 : 0;
            }
            win.strokeChanged = win.preview.changed > 0;
            maskTouched();
        }
    }
    else if (win.stroking && win.paintTool != ToolFill)
    {
        // (every texel on the way from where it was the frame before: a fast stroke has no gaps)
        const int dx = mx - win.strokeX, dy = my - win.strokeY, steps = za::max(za::abs(dx), za::abs(dy));
        for (int i = 1; i <= steps; ++i)
        {
            const float f = static_cast<float>(i) / static_cast<float>(steps);
            stamp(win.strokeX + static_cast<int>(roundf(static_cast<float>(dx) * f)),
                  win.strokeY + static_cast<int>(roundf(static_cast<float>(dy) * f)));
        }
        win.strokeX = mx;
        win.strokeY = my;
    }
    if (win.stroking && !ImGui::IsMouseDown(ImGuiMouseButton_Left))
    {
        endStroke();
    }
}

// What is beside the picture with a lamp's tool in hand.
void maskButtons(const texture_t* tx, const bool over)
{
    const int W = static_cast<int>(tx->width), H = static_cast<int>(tx->height);
    int       texels = 0;
    for (const za::U8 m : win.paintMask)
    {
        texels += m ? 1 : 0;
    }
    const Settings now     = read(win.name);
    const bool     painted = !now.paint.empty() && now.paintW == W && now.paintH == H;
    ImGui::TextDisabled("%s", painted ? "Painted" : "Found");
    ImGui::TextDisabled("%d texels", texels);
    if (button("From Found",
               "paint_found",
               "Its lamps as found from its texels (fullbrights, or its brightest texels), kept as painted: a start to "
               "paint on."))
    {
        za::Vector<za::U8> found;
        shootlights::foundMask(tx, found);
        keepMask("From Found", found, W, H);
    }
    ImGui::BeginDisabled(!painted);
    if (button("Clear", "paint_clear", "Its painted lamps forgotten: found from its texels again."))
    {
        keepMask("Clear Paint", za::Vector<za::U8>{}, 0, 0);
    }
    ImGui::EndDisabled();
    if (over && win.texelX >= 0 && win.texelY >= 0 && win.texelX < W && win.texelY < H)
    {
        ImGui::TextDisabled("texel %d %d", win.texelX, win.texelY);
        ImGui::TextDisabled("%s %d", win.paintTool == ToolErase ? "erases" : "marks", win.preview.changed);
    }
}

// The Screens tool's line over the picture: the picked screen's cut corners.
void cornerRow()
{
    const bool picked = win.screenPicked >= 0;
    int        cut    = picked ? win.screens[static_cast<za::SizeT>(win.screenPicked)].corner : 0;
    int        most   = 1;
    if (picked)
    {
        const geomodtex::ScreenArea& a = win.screens[static_cast<za::SizeT>(win.screenPicked)];
        most                           = za::max(za::min(a.x1 - a.x0, a.y1 - a.y0) / 2, 1);
    }
    ImGui::BeginDisabled(!picked);
    ImGui::SetNextItemWidth(120.f);
    if (ImGui::SliderInt("Corner Cut", &cut, 0, most, "%d", ImGuiSliderFlags_AlwaysClamp) && picked)
    {
        win.screens[static_cast<za::SizeT>(win.screenPicked)].corner = cut; // (kept as the slider is let go)
    }
    ImGui::EndDisabled();
    noteSpot("screen_corner");
    if (ImGui::IsItemDeactivatedAfterEdit() && picked)
    {
        const za::Vector<geomodtex::ScreenArea> areas = win.screens;
        keepScreens("Corner Cut", areas);
    }
    tip("The picked screen's corners cut off by this many texels, for a glass with round or cut corners.");
}

// ... and what is beside the picture.
void screenButtons(const texture_t* tx, const bool over)
{
    const int  W = static_cast<int>(tx->width), H = static_cast<int>(tx->height);
    const auto keep = [](const char* what, za::Vector<geomodtex::ScreenArea> areas) { keepScreens(what, areas); };
    ImGui::TextDisabled(win.screens.empty() ? "No screen" : "%d screen%s",
                        static_cast<int>(win.screens.size()),
                        win.screens.size() == 1 ? "" : "s");
    if (win.screenPicked >= 0)
    {
        const geomodtex::ScreenArea& a = win.screens[static_cast<za::SizeT>(win.screenPicked)];
        ImGui::TextDisabled("%d x %d at %d, %d", a.x1 - a.x0, a.y1 - a.y0, a.x0, a.y0);
    }
    if (win.screenGuess)
    {
        ImGui::TextDisabled("Guessed, not looked");
        ImGui::TextDisabled("at yet");
        if (button("Looks Right", "screen_right", "The guess kept as it is shown."))
        {
            keep("Looks Right", win.screens);
        }
    }
    ImGui::BeginDisabled(!win.screens.empty());
    if (button("First Guess",
               "screen_guess",
               "The glass looked for inside its bezel: a start to move and resize. Not every screen is found."))
    {
        za::Vector<geomodtex::ScreenArea> found;
        screenguess::find(W, H, texelsOf(tx), found);
        if (found.empty())
        {
            q_strlcpy(win.said, "No screen found by itself: drag one over the picture", sizeof(win.said));
        }
        else
        {
            keep("First Guess", found);
        }
    }
    ImGui::EndDisabled();
    ImGui::BeginDisabled(win.screenPicked < 0);
    const bool pressed = button("Remove", "screen_remove", "The picked screen removed (Delete with the mouse over the picture).");
    ImGui::EndDisabled();
    if (win.screenPicked >= 0 && !win.stroking && (pressed || (over && ImGui::IsKeyPressed(ImGuiKey_Delete, false))))
    {
        za::Vector<geomodtex::ScreenArea> left = win.screens;
        left.erase(left.begin() + win.screenPicked);
        win.screenPicked = -1;
        keep("Remove Screen", left);
    }
    ImGui::BeginDisabled(win.screens.empty());
    if (button("Remove All", "screen_clear", "No screen on this texture."))
    {
        win.screenPicked = -1;
        keep("Remove Screens", {});
    }
    ImGui::EndDisabled();
}

// ... and under it: whose the screens are.
void screenScope(const texture_t* tx)
{
    const bool moving = tx->name[0] == '+' || tx->name[0] == '-';
    ImGui::TextUnformatted("These screens are for:");
    if (ImGui::RadioButton("Any Picture of This Name and Size", !win.screenOnly) && win.screenOnly)
    {
        screensFor(false);
    }
    noteSpot("screen_any");
    tip("Maps can hold different pictures under one name. Every one of this size gets these screens, but one that has its own.");
    ImGui::BeginDisabled(moving && !win.screenOnly);
    if (ImGui::RadioButton("This Picture Only", win.screenOnly) && !win.screenOnly)
    {
        screensFor(true);
    }
    ImGui::EndDisabled();
    noteSpot("screen_only");
    tip("Only the picture shown here: another map's texture of the same name keeps none of it.");
    if (moving)
    {
        ImGui::TextDisabled("An animated texture: every frame of it has these screens.");
    }
    if (!win.screens.empty() && shootlights::lampsOf(tx) == 0)
    {
        ImGui::TextDisabled("Not in the game: a liquid, the sky or a map editor's texture never breaks.");
    }
}

// What the tools do, in plain words, and what wins where a lamp and a screen meet.
void paintHelp()
{
    if (win.paintTool == ToolScreen)
    {
        ImGui::TextWrapped(
            "A screen cracks, all of it at one shot. Drag over the picture to draw one, from bezel to bezel; "
            "drag it to move it, drag its edge to resize it.");
    }
    else
    {
        ImGui::TextWrapped("A lamp goes dark when it is shot, and its light with it.%s",
                           win.screens.empty() ? "" : " Orange is a screen: it wins over a lamp under it.");
    }
}

// shootlights5, masktool: its lamps painted by hand on a big picture of it (the left button: paint, erase or fill a
// bright region), kept in lamp_paint.txt as a stroke ends. Painted, its lamps are those texels exactly. Its computer
// screens drawn on the same picture (ToolScreen), kept in screens.txt. `keys`: Ctrl+Z and Ctrl+Y are the picture's (the
// mouse was over it).
void drawPaint(const texture_t* tx, const bool keys)
{
    ImGui::SeparatorText("Paint Lamps and Screens");
    if (win.toPaint)
    {
        ImGui::SetScrollHereY(0.f); // (the whole picture in a low window)
        win.toPaint = false;
    }
    if (!isPicture(tx))
    {
        ImGui::TextDisabled("(not on this map: nothing to paint on)");
        return;
    }
    if (keys && ImGui::IsKeyChordPressed(ImGuiMod_Ctrl | ImGuiKey_Z))
    {
        maskTakeBack(true);
    }
    if (keys && ImGui::IsKeyChordPressed(ImGuiMod_Ctrl | ImGuiKey_Y))
    {
        maskTakeBack(false);
    }
    const int       W = static_cast<int>(tx->width), H = static_cast<int>(tx->height);
    const za::SizeT n = static_cast<za::SizeT>(W) * static_cast<za::SizeT>(H);
    PaintView&      v = win.view;
    if (!win.stroking && (q_strcasecmp(win.paintFor, win.name) || win.paintGen != geomodtex::generation()))
    {
        if (q_strcasecmp(win.paintFor, win.name))
        {
            v.scale          = 0.f; // (another texture: whole)
            win.screenPicked = -1;
            win.screenOnly   = false;
        }
        q_strlcpy(win.paintFor, win.name, sizeof(win.paintFor));
        win.paintGen = geomodtex::generation();
        shootlights::lampMask(tx, win.paintMask);
        maskTouched();
        takeScreens(tx);
    }
    if (win.paintMask.size() != n)
    {
        win.paintMask.assign(n, 0);
        maskTouched();
    }
    (void)ImGui::RadioButton("Paint", &win.paintTool, ToolPaint);
    noteSpot("paint_tool");
    ImGui::SameLine();
    (void)ImGui::RadioButton("Erase", &win.paintTool, ToolErase);
    noteSpot("erase_tool");
    ImGui::SameLine();
    (void)ImGui::RadioButton("Fill Bright Region", &win.paintTool, ToolFill);
    noteSpot("fill_tool");
    tip("Paint and Erase: the left button held over the picture. Fill: a click marks the texels joined to it of about "
        "its brightness (a lamp's lit panel).\n\nUnder the mouse: what a click would mark (cyan) or erase (magenta). The "
        "wheel zooms to the mouse, the middle button held drags the picture.");
    ImGui::SameLine();
    (void)ImGui::RadioButton("Screens", &win.paintTool, ToolScreen);
    noteSpot("screen_tool");
    tip("Its computer screens, each broken whole: glass off it, cracked and dark, sparks. On a button or a switch you press "
        "none breaks. Kept in quakevr/data/screens.txt; the map in front of you has them at once.");
    paintHelp();

    const float bar = ImGui::GetStyle().ScrollbarSize;
    v.side          = za::clamp(floorf(ImGui::GetContentRegionAvail().x - bar - 140.f), 256.f, 512.f);
    placeView(W, H);
    if (win.paintTool == ToolScreen)
    {
        cornerRow();
    }
    else
    {
        ImGui::SetNextItemWidth(120.f);
        (void)ImGui::SliderInt("Brush", &win.brush, 1, 4);
    }
    win.brush = za::clamp(win.brush, 1, 4);
    ImGui::SameLine(0.f, 18.f);
    maskButton(true);
    ImGui::SameLine();
    maskButton(false);

    const ImVec2 at = ImGui::GetCursorScreenPos();
    v.left          = at.x;
    v.top           = at.y;
    (void)ImGui::InvisibleButton("##paint_picture",
                                 ImVec2{v.side, v.side},
                                 ImGuiButtonFlags_MouseButtonLeft | ImGuiButtonFlags_MouseButtonMiddle);
    noteSpot("paint_image");
    const bool over = ImGui::IsItemHovered();
    paintMouse(tx, over);
    const bool near = (over || win.stroking) && !win.panning && ImGui::IsMousePosValid() && win.paintTool != ToolScreen;
    if (near)
    {
        preview(tx, win.texelX, win.texelY);
    }
    win.overPaint = over;
    win.previewed = near;
    if (ImGui::IsItemVisible())
    {
        drawMaskPicture(tx, near);
    }
    viewBars(W, H, bar);
    ImGui::SetCursorScreenPos(at);
    ImGui::Dummy(ImVec2{v.side + 2.f + bar, v.side + 2.f + bar});

    ImGui::SameLine();
    ImGui::BeginGroup();
    ImGui::TextDisabled("zoom x%.1f", v.px * static_cast<float>(za::max(W, H)) / v.side);
    if (button("-", "zoom_out", "Zoom out (the wheel over the picture)."))
    {
        zoomView(W, H, 1.f / 1.5f, v.side * 0.5f, v.side * 0.5f);
    }
    ImGui::SameLine();
    if (button("+", "zoom_in", "Zoom in (the wheel over the picture)."))
    {
        zoomView(W, H, 1.5f, v.side * 0.5f, v.side * 0.5f);
    }
    ImGui::SameLine();
    if (button("Fit", "zoom_fit", "The whole texture."))
    {
        v.scale = 0.f;
        placeView(W, H);
    }
    if (win.paintTool == ToolScreen)
    {
        screenButtons(tx, over);
    }
    else
    {
        maskButtons(tx, over);
    }
    ImGui::EndGroup();
    if (win.paintTool == ToolScreen)
    {
        screenScope(tx);
    }
}

void drawDestruction(const bool maskKeys)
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
    else if (hasScreens(win.name))
    {
        ImGui::TextDisabled("(computer screens on it, below: those break either way)");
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
            "area) relit that strong round them, at once, no reload (Advanced Settings > World > Shootable Lights "
            "on). Also the glow lights vr_relight makes of it, at the map's next relight. Its own look (its glowing "
            "texels' brightness): Look > Brightness.",
            [](Settings& s) -> float& { return s.marks.lightStrength; });
    drawPaint(shown, maskKeys);
    if (button("Reset Destruction",
               "reset_destruction",
               "Back to its material's (its line in geomod_textures.txt removed, its painted lamps and its screens too)."))
    {
        editOnce(GroupDestruction, "Reset Destruction", [](Settings& s) { s = asMade(s); });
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
    // (with the mouse over Paint Lamps' picture Ctrl+Z and Ctrl+Y are the mask's; during a stroke nobody's)
    const bool typing    = ImGui::GetIO().WantTextInput;
    const bool overPaint = win.overPaint;
    const bool keys      = !typing && !overPaint && !win.stroking;
    win.overPaint        = false;
    if (button("Undo", "undo", "The last change taken back (Ctrl+Z).") ||
        (keys && ImGui::IsKeyChordPressed(ImGuiMod_Ctrl | ImGuiKey_Z)))
    {
        takeBack(win.undo, win.redo, true);
    }
    ImGui::SameLine();
    if (button("Redo", "redo", "... and made again (Ctrl+Y).") ||
        (keys && ImGui::IsKeyChordPressed(ImGuiMod_Ctrl | ImGuiKey_Y)))
    {
        takeBack(win.redo, win.undo, false);
    }
    ImGui::SameLine();
    if (button("Reload the Files",
               "reload",
               "The files read again (edited by hand): texture_tweaks.txt, geomod_textures.txt, lamp_paint.txt, screens.txt, "
               "grass_textures.txt and ambient_moss.txt."))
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
    // (NoMove: a press that misses the picture or a slider does not drag the window; its title bar moves it)
    ImGui::BeginChild("texture", ImVec2{0.f, 0.f}, ImGuiChildFlags_None, ImGuiWindowFlags_NoMove);
    drawPreview(textureAt(numberOf(win.name)));
    drawFamily();
    drawLook();
    drawCopy();
    drawDestruction(typing ? false : overPaint);
    drawGrowth();
    ImGui::Separator();
    if (button("Reset Everything of This Texture", "reset_all", "Its look, destruction, grass and moss, all as made."))
    {
        editOnce(GroupAll, "Reset", [](Settings& s) { s = asMade(s); });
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
           armourstudio::windowOpen() || reloadstudio::open() || deathstudio::open() || weatherstudio::open();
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
    endStroke();
    win.panning = win.overPaint = win.posed = false;
    end("Changed");             // (a slider still held)
    win.paintGen = 0xffffffffu; // (a corner cut slid but not kept: shown as kept again)
    studiowalk::stop(win.walk);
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

// His marks and screens again (vr_texstudio test done: after the screens' test's shot, which needs them till then).
void endMarks()
{
    if (win.geoFile.size() > 0)
    {
        Cvar_Set("vr_geomod_tex_file", win.geoFile.cStr());
        geomodtex::load();
        Con_Printf("%s: %s and %s again\n", testName, geomodtex::fileName(), geomodtex::screensFileName());
    }
}

// The window closed, the test's other files put away, his read again.
void endTest()
{
    closeWindow();
    Cvar_Set("vr_textweaks_file", win.lookFile.cStr());
    Cvar_Set("vr_grass_marks_file", win.grassFile.cStr());
    geomodtex::usePaintFile(nullptr);
    textweaks::load();
    geomodtex::load();
    grass::reloadMarks();
    ambmoss::useMarksFile(nullptr);
    win.feeds.clear();
    win.fed = 0;
    win.undo.clear();
    win.redo.clear();
    win.walkKey = win.dragFrames = 0;
    win.family = win.lock = win.copied = false;
    win.step                           = 0;
}

void testVerdict()
{
    endTest();
    endMarks();
    win.tally.verdict(testName);
}

constexpr const char* mossTestFile   = "ambient_moss_test.txt";
constexpr const char* paintTestFile  = "data/lamp_paint_test.txt";
constexpr const char* screenTestFile = "data/screens_test.txt";
constexpr ImGuiKey    walkKeys[4]    = {ImGuiKey_W, ImGuiKey_A, ImGuiKey_S, ImGuiKey_D};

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
    if (!win.feeds.empty()) // (Paint Lamps' part: a frame each)
    {
        ImGuiIO& io = ImGui::GetIO();
        if (win.keyFed)
        {
            io.AddKeyEvent(ImGuiKey_Z, false);
            io.AddKeyEvent(ImGuiKey_Y, false);
            io.AddKeyEvent(ImGuiMod_Ctrl, false);
            win.keyFed = false;
        }
        const Feed f = win.feeds[win.fed++];
        if (f.key != ImGuiKey_None)
        {
            io.AddKeyEvent(ImGuiMod_Ctrl, true);
            io.AddKeyEvent(f.key, true);
            win.keyFed = true;
        }
        win.clickX = f.x;
        win.clickY = f.y;
        imgui::feedMouse(f.x, f.y, f.left, f.wheel, false, f.middle);
        if (win.fed >= win.feeds.size())
        {
            win.feeds.clear();
            win.fed = 0;
        }
        return;
    }
    if (win.posed && win.step == 0)
    {
        const ImVec2 at = texelSpot(win.poseX, win.poseY);
        imgui::feedMouse(at.x, at.y, false, 0.f);
        return;
    }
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

// ---- The test's Paint Lamps part (masktool) -----------------------------------------------------------------------------

[[nodiscard]] za::String dataFile(const char* name)
{
    char       path[MAX_OSPATH];
    za::String all;
    (void)files::readText(files::quakevrWritePath(name, path, sizeof(path)), all);
    return all;
}

// The mouse's next frames: `frames` of them at x, y, its buttons held or not.
void feed(const ImVec2 at, const int frames, const bool left = false, const bool middle = false, const float wheel = 0.f)
{
    for (int i = 0; i < frames; ++i)
    {
        win.feeds.pushBack(Feed{at.x, at.y, wheel, left, middle, ImGuiKey_None});
    }
}

void feedKey(const ImVec2 at, const ImGuiKey key) // Ctrl and `key`, the mouse at `at`
{
    win.feeds.pushBack(Feed{at.x, at.y, 0.f, false, false, key});
    feed(at, 3);
}

// The texture painted on: lamps found in it, 32 texels a side or more, and a size that shows its texels well.
[[nodiscard]] const texture_t* paintable()
{
    for (const texture_t* tx : win.textures)
    {
        if (!tx || tx->width < 32 || tx->height < 32 || tx->width > 128 || tx->height > 128)
        {
            continue;
        }
        za::Vector<za::U8> found;
        shootlights::lampMask(tx, found);
        int lamps = 0;
        for (const za::U8 f : found)
        {
            lamps += f;
        }
        if (lamps > 16 && lamps < static_cast<int>(found.size()) / 2)
        {
            return tx;
        }
    }
    return nullptr;
}

// The window, its page and the picture's place as they were when the last strokes began.
void notePlace()
{
    win.wasX      = win.x;
    win.wasY      = win.y;
    win.wasTop    = win.view.top;
    win.wasScale  = win.view.px;
    win.wasViewX  = win.view.x;
    win.wasViewY  = win.view.y;
    win.maskBegan = win.paintMask;
}

void checkPlace(const char* when, const bool view = true)
{
    win.tally.check(win.x == win.wasX && win.y == win.wasY,
                    testName,
                    va("%s: the window moved by %.0f %.0f", when, win.x - win.wasX, win.y - win.wasY));
    win.tally.check(win.view.top == win.wasTop, testName, va("%s: the page scrolled", when));
    if (view)
    {
        win.tally.check(win.view.px == win.wasScale && win.view.x == win.wasViewX && win.view.y == win.wasViewY,
                        testName,
                        va("%s: the zoom or the place changed (%.2f px, was %.2f)", when, win.view.px, win.wasScale));
    }
}

// The kept mask, the game's lamps and the window's picture are all `mask`.
void checkMask(const za::Vector<za::U8>& mask, const char* when)
{
    const texture_t*   tx = textureAt(numberOf(win.name));
    za::Vector<za::U8> lamps;
    shootlights::lampMask(tx, lamps);
    int shown = 0, game = 0;
    for (za::SizeT i = 0; i < mask.size(); ++i)
    {
        shown += win.paintMask[i] != mask[i];
        game += lamps[i] != mask[i];
    }
    win.tally.check(shown == 0 && game == 0,
                    testName,
                    va("%s: %d texels of the picture and %d of the game's lamps are not as they should be", when, shown, game));
}

// One step a call, the mouse's fed frames done: what the last ones did looked at, the next fed. True: all done.
[[nodiscard]] bool paintTest()
{
    auto&            t  = win.tally;
    const texture_t* tx = textureAt(numberOf(win.name));
    const int        W = tx ? static_cast<int>(tx->width) : 0, H = tx ? static_cast<int>(tx->height) : 0;
    const PaintView& v    = win.view;
    const int        step = win.paintStep++;
    const int        row  = H / 2;
    if (step == 0)
    {
        const texture_t* pick = paintable();
        if (!t.check(pick != nullptr, testName, "no texture with lamps on this map to paint on"))
        {
            return true;
        }
        show(textweaks::keyOf(pick->name), true);
        win.toPaint   = true;
        win.paintTool = ToolPaint;
        win.brush     = 1;
        feed(ImVec2{4.f, 4.f}, 6);
        return false;
    }
    if (step == 1) // a fast stroke along a row, out of the picture, across the window and back over it
    {
        Con_Printf("%s: painting on %s, %d x %d, %.2f px a texel fitted\n", testName, win.name, W, H, v.px);
        t.check(v.scale == 0.f && v.px * static_cast<float>(za::max(W, H)) <= v.side + 0.5f, testName, "not fitted at first");
        win.fileBegan  = dataFile(geomodtex::paintFileName());
        win.maskFirst  = win.paintMask;
        win.undoBegan  = win.undo.size();
        const ImVec2 a = texelSpot(3, row), b = texelSpot(W - 6, row);
        notePlace();
        feed(a, 3);
        feed(a, 1, true);
        feed(b, 1, true);
        feed(ImVec2{v.left + v.side + 60.f, b.y}, 1, true);
        feed(ImVec2{win.x - 80.f, b.y}, 1, true);
        feed(ImVec2{win.x - 80.f, b.y}, 3);
        return false;
    }
    if (step == 2)
    {
        za::Vector<za::U8> wanted = win.maskFirst;
        for (int x = 0; x < W; ++x)
        {
            wanted[static_cast<za::SizeT>(row * W + x)] = 1;
        }
        checkMask(wanted, "a fast stroke");
        checkPlace("a stroke that left the picture");
        t.check(win.undo.size() == win.undoBegan + 1 && maskStep(win.undo), testName, "a stroke is not one step of Undo");
        win.fileStroke = dataFile(geomodtex::paintFileName());
        t.check(win.fileStroke != win.fileBegan, testName, "the stroke was not written");
        win.maskStroke = win.paintMask;
        click("mask_undo");
        return false;
    }
    if (step == 3) // Undo by its button, then by Ctrl+Z: the mask, the lamps and the file back
    {
        checkMask(win.maskFirst, "Undo");
        t.check(dataFile(geomodtex::paintFileName()) == win.fileBegan, testName, "Undo: the file is not back byte for byte");
        checkPlace("Undo");
        click("mask_redo");
        return false;
    }
    if (step == 4)
    {
        checkMask(win.maskStroke, "Redo");
        t.check(dataFile(geomodtex::paintFileName()) == win.fileStroke, testName, "Redo: the file is not the stroke's");
        feedKey(texelSpot(W / 2, row), ImGuiKey_Z);
        return false;
    }
    if (step == 5)
    {
        checkMask(win.maskFirst, "Ctrl+Z over the picture");
        t.check(dataFile(geomodtex::paintFileName()) == win.fileBegan, testName, "Ctrl+Z: the file is not back byte for byte");
        checkPlace("Ctrl+Z");
        feedKey(texelSpot(W / 2, row), ImGuiKey_Y);
        return false;
    }
    if (step == 6)
    {
        checkMask(win.maskStroke, "Ctrl+Y over the picture");
        feedKey(texelSpot(W / 2, row), ImGuiKey_Z);
        win.paintCase = 0;
        win.paintStep = 10;
        return false;
    }
    // Each tool, the whole texture and then zoomed in, with a small brush and a large one in the corner.
    constexpr int cases = 9;
    const int     tool  = win.paintCase % 3;
    const auto    what  = [&](const char* text)
    {
        constexpr const char* names[] = {"paint", "erase", "fill"};
        constexpr const char* where[] = {"whole", "in the corner", "zoomed in"};
        return va("%s, %s: %s", names[tool], where[win.paintCase / 3], text);
    };
    switch (step)
    {
        case 10:
        {
            constexpr const char* spots[] = {"paint_tool", "erase_tool", "fill_tool"};
            if (win.paintCase == 0)
            {
                checkMask(win.maskFirst, "before the tools");
            }
            win.brush = win.paintCase < 3 ? 2 : 4;
            if (win.paintCase / 3 == 2)
            {
                win.view.scale = 0.f; // (its texel found on the whole picture, then zoomed to)
            }
            click(spots[tool]);
            return false;
        }
        case 11: // the texel the tool changes most plainly: a lamp's to erase, none's to mark
        {
            int best = 1 << 30;
            for (int i = 0; i < W * H; ++i)
            {
                const int far = win.paintCase / 3 == 1 ? i % W + i / W : za::abs(i % W - W / 2) + za::abs(i / W - H / 2);
                if ((win.paintMask[static_cast<za::SizeT>(i)] != 0) == (tool == ToolErase) && far < best)
                {
                    best     = far;
                    win.aimX = i % W;
                    win.aimY = i / W;
                }
            }
            t.check(win.paintTool == tool, testName, what("not the tool in hand"));
            if (win.paintCase / 3 == 2)
            {
                feed(texelSpot(win.aimX, win.aimY), 3);
                feed(texelSpot(win.aimX, win.aimY), 1, false, false, 6.f);
            }
            feed(texelSpot(win.aimX, win.aimY), 3);
            return false;
        }
        case 12:
            notePlace();
            win.fillsBegan = win.preview.fills;
            win.fileBegan  = dataFile(geomodtex::paintFileName());
            t.check(win.texelX == win.aimX && win.texelY == win.aimY && win.previewed,
                    testName,
                    what(va("the mouse is over texel %d %d, not %d %d", win.texelX, win.texelY, win.aimX, win.aimY)));
            t.check(win.paintCase / 3 < 2 || v.px > 1.5f * v.side / static_cast<float>(za::max(W, H)),
                    testName,
                    what("not zoomed in"));
            feed(ImVec2{win.clickX, win.clickY}, 4); // (held still: nothing worked out again)
            return false;
        case 13:
        {
            t.check(win.preview.fills == win.fillsBegan, testName, what("the region worked out again with nothing changed"));
            t.check(win.preview.changed > 0, testName, what("the preview shows nothing"));
            win.foreseen.assign(win.paintMask.size(), 0);
            for (za::SizeT i = 0; i < win.foreseen.size(); ++i)
            {
                win.foreseen[i] = win.preview.shape[i] && win.paintMask[i] != toolMark() ? 1 : 0;
            }
            const ImVec2 at{win.clickX, win.clickY};
            feed(at, 2, true);
            feed(at, 3);
            return false;
        }
        case 14:
        {
            int off = 0, changed = 0;
            for (za::SizeT i = 0; i < win.foreseen.size(); ++i)
            {
                const bool is = win.paintMask[i] != win.maskBegan[i];
                off += is != (win.foreseen[i] != 0);
                changed += is;
            }
            t.check(off == 0 && changed > 0, testName, what(va("%d texels changed, %d not as previewed", changed, off)));
            Con_Printf("%s: %s\n", testName, what(va("%d texels changed as previewed, %.1f px a texel", changed, v.px)));
            checkMask(za::Vector<za::U8>{win.paintMask}, what("the click"));
            checkPlace("a click");
            // (held and pulled out of the picture and the window: nothing but the picture may follow)
            feed(ImVec2{win.clickX + 40.f, win.clickY + 25.f}, 1);
            feed(ImVec2{win.clickX + 40.f, win.clickY + 25.f}, 2, true);
            feed(ImVec2{win.x - 60.f, win.clickY + 90.f}, 3, true);
            feed(ImVec2{win.x - 60.f, win.clickY + 90.f}, 3);
            return false;
        }
        case 15: // all of it taken back, over the picture
            checkPlace(what("held and pulled away"));
            for (za::SizeT i = win.undoBegan; i < win.undo.size(); ++i)
            {
                feedKey(texelSpot(win.aimX, win.aimY), ImGuiKey_Z);
            }
            return false;
        case 16:
            checkMask(win.maskFirst, what("taken back"));
            t.check(dataFile(geomodtex::paintFileName()) == win.fileBegan,
                    testName,
                    what("the file is not back byte for byte"));
            checkPlace(what("taken back"));
            win.paintStep = ++win.paintCase < cases ? 10 : 17;
            return false;
        case 17: // the wheel again: the texel under the mouse stays, the page does not scroll
            notePlace();
            feed(texelSpot(win.aimX, win.aimY), 3);
            feed(texelSpot(win.aimX, win.aimY), 1, false, false, 2.f);
            feed(texelSpot(win.aimX, win.aimY), 3);
            return false;
        case 18:
            t.check(v.px > win.wasScale * 1.5f && win.texelX == win.aimX && win.texelY == win.aimY,
                    testName,
                    va("the wheel: %.1f px a texel, was %.1f; texel %d %d, was %d %d",
                       v.px,
                       win.wasScale,
                       win.texelX,
                       win.texelY,
                       win.aimX,
                       win.aimY));
            checkPlace("the wheel", false);
            notePlace(); // (the middle button drags the picture)
            feed(ImVec2{v.left + 90.f, v.top + 90.f}, 2);
            feed(ImVec2{v.left + 90.f, v.top + 90.f}, 2, false, true);
            feed(ImVec2{v.left + 60.f, v.top + 70.f}, 2, false, true);
            feed(ImVec2{v.left + 60.f, v.top + 70.f}, 3);
            return false;
        case 19:
            t.check(za::fabs(v.x - win.wasViewX) + za::fabs(v.y - win.wasViewY) > 0.5f && v.px == win.wasScale,
                    testName,
                    "the middle button does not drag the picture");
            checkPlace("the middle button", false);
            checkMask(win.maskFirst, "the middle button");
            click("zoom_fit");
            return false;
        case 20: // Fit; then a change that is not the mask's on top of one that is
        {
            t.check(v.scale == 0.f, testName, "Fit");
            za::Vector<za::U8> one = win.maskFirst;
            one[0]                 = one[0] ? 0 : 1;
            keepMask("Paint Lamps", one, W, H);
            editOnce(GroupLook, "Test", [](Settings& s) { s.look.bright = 1.5f; });
            win.undoBegan = win.undo.size();
            feed(texelSpot(W / 2, row), 2);
            feedKey(texelSpot(W / 2, row), ImGuiKey_Z);
            return false;
        }
        case 21:
            t.check(win.undo.size() == win.undoBegan && textweaks::lookOf(win.name).bright == 1.5f && !maskStep(win.undo),
                    testName,
                    "Ctrl+Z over the picture took back another change");
            click("undo"); // (the window's: the brightness)
            return false;
        case 22:
            t.check(textweaks::lookOf(win.name).bright == 1.f && maskStep(win.undo),
                    testName,
                    "the window's Undo: the look first");
            click("mask_undo");
            return false;
        case 23: // the title bar still moves the window; another texture starts whole
            checkMask(win.maskFirst, "the mask's Undo after the window's");
            t.check(dataFile(geomodtex::paintFileName()) == win.fileBegan,
                    testName,
                    "at the end: the file is not back byte for byte");
            notePlace();
            win.view.scale = 30.f;
            show(win.testOther, true);
            feed(ImVec2{win.x + 200.f, win.y + 8.f}, 2);
            feed(ImVec2{win.x + 200.f, win.y + 8.f}, 2, true);
            feed(ImVec2{win.x + 170.f, win.y + 20.f}, 2, true);
            feed(ImVec2{win.x + 170.f, win.y + 20.f}, 3);
            return false;
        case 24:
            t.check(win.x < win.wasX && win.y > win.wasY,
                    testName,
                    va("the title bar moved the window by %.0f %.0f", win.x - win.wasX, win.y - win.wasY));
            t.check(win.view.scale == 0.f, testName, "another texture does not start whole");
            return true;
        default:
            t.check(false, testName, va("no step %d", step));
            return true;
    }
}

// ---- The screens' test (vr_texstudio test screens [texture]) --------------------------------------------------------------

constexpr const char* screenTestName = "texstudio_screens";

// A texture of the map without screens, a whole tile of it on a wall (what the shot after it needs); null none.
[[nodiscard]] const texture_t* screenWall()
{
    const qmodel_t* m = theMap();
    for (int i = 0; m && i < m->nummodelsurfaces; ++i)
    {
        const msurface_t& f  = m->surfaces[m->firstmodelsurface + i];
        const texture_t*  tx = m->textures[f.texinfo->texnum];
        if (isPicture(tx) && tx->width >= 64 && tx->height >= 64 && !(f.flags & (SURF_DRAWTURB | SURF_DRAWSKY)) &&
            za::fabs(f.plane->normal[2]) < 0.1f && f.extents[0] >= static_cast<int>(tx->width) * 2 &&
            f.extents[1] >= static_cast<int>(tx->height) * 2 && tx->name[0] != '+' && tx->name[0] != '-' &&
            numberOf(textweaks::keyOf(tx->name)) >= 0 && !hasScreens(textweaks::keyOf(tx->name)) &&
            shootlights::lampsOf(tx) == 0)
        {
            return tx;
        }
    }
    return nullptr;
}

// The window's screens, the list's and the game's are all `areas`.
void checkScreens(const za::Vector<geomodtex::ScreenArea>& areas, const char* when)
{
    const texture_t*                  tx = textureAt(numberOf(win.name));
    const int                         W = static_cast<int>(tx->width), H = static_cast<int>(tx->height);
    za::Vector<geomodtex::ScreenArea> listed;
    za::Vector<za::U8>                mask;
    (void)geomodtex::screensOf(win.name, W, H, texelsOf(tx), listed);
    shootlights::screenMask(tx, mask);
    int off = 0;
    for (int i = 0; i < W * H; ++i)
    {
        int want = 255;
        for (int k = static_cast<int>(areas.size()) - 1; k >= 0; --k)
        {
            want = areas[static_cast<za::SizeT>(k)].covers(i % W, i / W) ? k : want;
        }
        off += mask[static_cast<za::SizeT>(i)] != want ? 1 : 0;
    }
    win.tally.check(same(win.screens, areas), screenTestName, va("%s: the window shows others", when));
    win.tally.check(same(listed, areas), screenTestName, va("%s: the list has others", when));
    win.tally.check(off == 0, screenTestName, va("%s: %d texels of the game's screens are not as marked", when, off));
}

// The left button pressed at texel x0, y0, moved to x1, y1 and let go there.
void feedDrag(const float x0, const float y0, const float x1, const float y1)
{
    feed(onScreen(x0, y0), 3);
    feed(onScreen(x0, y0), 2, true);
    feed(onScreen((x0 + x1) * 0.5f, (y0 + y1) * 0.5f), 1, true);
    feed(onScreen(x1, y1), 2, true);
    feed(onScreen(x1, y1), 3);
}

[[nodiscard]] bool screenLineIs(const char* text)
{
    return fileHas(screenTestFile, va("%s %s\n", win.name, text));
}

// One step a call, as paintTest. True: all done.
[[nodiscard]] bool screenTest()
{
    auto&             t  = win.tally;
    const char* const n  = screenTestName;
    const texture_t*  tx = textureAt(numberOf(win.name));
    const int         W = tx ? static_cast<int>(tx->width) : 0, H = tx ? static_cast<int>(tx->height) : 0;
    const int         step = win.paintStep++;
    using Area             = geomodtex::ScreenArea;
    using Areas            = za::Vector<Area>;
    const Area  first{12, 10, 45, 33, 0}; // (drawn at 8, 8, moved by 4, 2)
    const char* size = va("%d %d", W, H);
    if (step > 0 && !t.check(tx != nullptr && W >= 64 && H >= 64, n, "the texture is not on this map, or too small"))
    {
        return true;
    }
    switch (step)
    {
        case 0:
        {
            const texture_t* pick = win.testTex[0] ? textureAt(numberOf(win.testTex)) : screenWall();
            if (!t.check(pick != nullptr, n, "no texture without screens on a whole wall of this map"))
            {
                return true;
            }
            show(textweaks::keyOf(pick->name), true);
            if (win.paintCase++ == 0)
            {
                win.toPaint   = true; // (the whole picture in the window, then its tool)
                win.paintStep = 0;
                feed(ImVec2{4.f, 4.f}, 6);
                return false;
            }
            click("screen_tool");
            return false;
        }
        case 1: // drawn: a rectangle dragged
            Con_Printf("%s: screens on %s, %d x %d, %.2f px a texel\n", n, win.name, W, H, win.view.px);
            t.check(win.paintTool == ToolScreen && win.screens.empty() && !hasScreens(win.name), n, "it has screens already");
            win.fileBegan = dataFile(screenTestFile);
            win.undoBegan = win.undo.size();
            notePlace();
            feedDrag(8.5f, 8.5f, 40.5f, 30.5f);
            return false;
        case 2:
            checkScreens(Areas{Area{8, 8, 41, 31, 0}}, "drawn");
            checkPlace("a screen drawn");
            t.check(screenLineIs(va("%s * 8,8,41,31", size)), n, "drawn: not written");
            t.check(win.undo.size() == win.undoBegan + 1 && maskStep(win.undo), n, "drawn: not one step of Undo");
            geomodtex::load(); // (the file read again)
            feed(onScreen(20.5f, 20.5f), 3);
            return false;
        case 3:
            checkScreens(Areas{Area{8, 8, 41, 31, 0}}, "read again");
            feedDrag(20.5f, 20.5f, 24.5f, 22.5f); // moved
            return false;
        case 4:
            checkScreens(Areas{first}, "moved");
            feedDrag(45.f, 20.f, 49.f, 20.f); // its right edge
            return false;
        case 5:
            checkScreens(Areas{Area{12, 10, 49, 33, 0}}, "its edge dragged");
            feedDrag(12.f, 10.f, 9.f, 6.f); // its top left corner
            return false;
        case 6:
            checkScreens(Areas{Area{9, 6, 49, 33, 0}}, "its corner dragged");
            click("screen_corner"); // (a press on the slider sets what is there)
            return false;
        case 7:
        {
            const int cut = win.screens.size() == 1 ? win.screens[0].corner : 0;
            t.check(cut > 0 && cut < 14, n, va("Corner Cut: %d", cut));
            checkScreens(Areas{Area{9, 6, 49, 33, cut}}, "its corners cut");
            t.check(screenLineIs(va("%s * 9,6,49,33,%d", size, cut)), n, "its corners cut: not written");
            t.check(win.undo.size() == win.undoBegan + 5, n, "five edits are not five steps of Undo");
            win.screensKept = win.screens;
            feedDrag(20.5f, 40.5f, 50.5f, 54.5f); // another one
            return false;
        }
        case 8:
            win.screensKept.pushBack(Area{20, 40, 51, 55, 0});
            checkScreens(win.screensKept, "a second one");
            click("screen_remove");
            return false;
        case 9:
            win.screensKept.popBack();
            checkScreens(win.screensKept, "the second removed");
            click("mask_undo");
            return false;
        case 10:
            t.check(win.screens.size() == 2, n, "Undo: the second one back");
            feedKey(onScreen(30.f, 20.f), ImGuiKey_Y);
            return false;
        case 11:
            checkScreens(win.screensKept, "Ctrl+Y over the picture");
            click("screen_only");
            return false;
        case 12: // this picture's alone: one with another texel has none
        {
            checkScreens(win.screensKept, "This Picture Only");
            za::Vector<za::U8> other(texelsOf(tx), texelsOf(tx) + W * H);
            other[0] = static_cast<za::U8>(other[0] ^ 1);
            Areas got;
            t.check(!geomodtex::screensOf(win.name, W, H, other.data(), got),
                    n,
                    "This Picture Only: another picture has them too");
            t.check(fileHas(screenTestFile, va("%s %s %016llx ", win.name, size, geomodtex::pictureOf(W, H, texelsOf(tx)))),
                    n,
                    "This Picture Only: its picture is not in the file");
            // (... and none for this one, whatever any picture's line says)
            (void)geomodtex::setScreenLine(win.name, W, H, 0, geomodtex::ScreenLine{true, false, Areas{first}});
            const geomodtex::ScreenLine own = geomodtex::screenLine(win.name, W, H, geomodtex::pictureOf(W, H, texelsOf(tx)));
            keepScreens("Remove Screens", {});
            t.check(!geomodtex::screensOf(win.name, W, H, texelsOf(tx), got) &&
                        geomodtex::screensOf(win.name, W, H, other.data(), got) && got.size() == 1,
                    n,
                    "none for this picture, one for any other");
            geomodtex::load();
            t.check(!geomodtex::screensOf(win.name, W, H, texelsOf(tx), got), n, "none for this picture: read again");
            (void)geomodtex::setScreenLine(win.name, W, H, 0, {});
            (void)geomodtex::setScreenLine(win.name, W, H, geomodtex::pictureOf(W, H, texelsOf(tx)), own);
            win.undo.popBack();
            click("screen_any");
            return false;
        }
        case 13: // both a lamp and a screen: the screen has it
        {
            checkScreens(win.screensKept, "Any Picture");
            za::Vector<za::U8> lamp(static_cast<za::SizeT>(W * H), 0);
            for (int i = 0; i < W * H; ++i)
            {
                lamp[static_cast<za::SizeT>(i)] = first.covers(i % W, i / W) ? 1 : 0;
            }
            keepMask("Paint Lamps", lamp, W, H);
            feed(onScreen(30.f, 20.f), 3);
            return false;
        }
        case 14:
            checkScreens(win.screensKept, "a lamp painted under it");
            click("mask_undo");
            return false;
        case 15: // the first guess, on none; then a `guess` line the game follows
        {
            Areas found, got;
            // (a picture made here, whatever the map's has: two dark glasses in brighter frames, and a plain one)
            za::Vector<za::U8> made(static_cast<za::SizeT>(64 * 64), 6);
            screenguess::find(64, 64, made.data(), got);
            t.check(got.empty(), n, "First Guess: a screen on a plain picture");
            const Areas glass{Area{10, 8, 52, 26, 0}, Area{10, 34, 52, 56, 0}};
            for (int i = 0; i < 64 * 64; ++i)
            {
                const bool in                   = glass[0].covers(i % 64, i / 64) || glass[1].covers(i % 64, i / 64);
                made[static_cast<za::SizeT>(i)] = in ? 1 : 10;
            }
            screenguess::find(64, 64, made.data(), got);
            t.check(same(got, glass), n, va("First Guess: %d screens on a picture of two", static_cast<int>(got.size())));
            screenguess::find(W, H, texelsOf(tx), found);
            keepScreens("Remove Screens", {});
            (void)geomodtex::setScreenLine(win.name, W, H, 0, geomodtex::ScreenLine{true, true, {}});
            geomodtex::load();
            (void)geomodtex::screensOf(win.name, W, H, texelsOf(tx), got);
            t.check(same(got, found) && screenLineIs(va("%s * guess", size)), n, "a guess line: not the guess's areas");
            (void)geomodtex::setScreenLine(win.name, W, H, 0, {});
            Con_Printf("%s: %d screens guessed on %s\n", n, static_cast<int>(found.size()), win.name);
            click("screen_guess");
            win.maskFirst.assign(1, static_cast<za::U8>(found.size()));
            return false;
        }
        case 16:
            t.check(win.screens.size() == win.maskFirst[0], n, "First Guess");
            for (za::SizeT i = win.undoBegan; i < win.undo.size(); ++i) // (all of it taken back)
            {
                feedKey(onScreen(30.f, 20.f), ImGuiKey_Z);
            }
            return false;
        case 17:
            checkScreens(Areas{}, "all taken back");
            t.check(win.undo.size() == win.undoBegan, n, "all taken back: steps left");
            t.check(dataFile(screenTestFile) == win.fileBegan, n, "all taken back: the file is not as it was byte for byte");
            for (int i = 0; i < 5; ++i) // (and the first one made again, for the shot)
            {
                feedKey(onScreen(30.f, 20.f), ImGuiKey_Y);
            }
            return false;
        default:
            checkScreens(win.screensKept, "made again");
            return true;
    }
}

// Its verdict; then the screen it made is shot (vr_shootlights_test screens_shot, which gives the game its own list back).
void screenVerdict()
{
    win.tally.check(dataFile("data/screens.txt") == win.screensWas, screenTestName, "screens.txt was written");
    char shot[nameSize];
    q_strlcpy(shot, win.name, sizeof(shot));
    endTest();
    win.tally.verdict(screenTestName);
    Cbuf_AddText(va("vr_shootlights_test screens_shot %s\n", Cmd_Quote(shot)));
}

// One step a frame, each on its own condition; a step that waits too long fails as timed out.
void testFrame()
{
    if (win.step == 0 || win.clickPhase != 0 || win.keyPhase != 0 || win.dragFrames != 0 || !win.feeds.empty())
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
    if (win.screensTested) // (each of its steps once the mouse has been still for some frames)
    {
        if (win.spotCount > 10 && ++win.stepFrames >= 4)
        {
            win.stepFrames = 0;
            if (screenTest())
            {
                screenVerdict();
            }
        }
        return;
    }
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
            if (after(!win.walk.down[win.walkKey - 1] && za::fabs(cl.velocity[0]) + za::fabs(cl.velocity[1]) < 1.f,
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
                }
            }
            return;
        case 24: // (each of its steps once the mouse has been still for some frames)
            if (++win.stepFrames < 4)
            {
                return;
            }
            win.stepFrames = 0;
            if (paintTest())
            {
                ++win.step;
                t.check(dataFile("data/lamp_paint.txt") == win.paintWas, testName, "lamp_paint.txt was written");
                win.keyPhase = 1;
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

// `screens`: the screens' own test, on texture `on` ("": one of the map's).
void startTest(const bool screens, const char* on)
{
    win.tally.reset();
    win.screensTested = screens;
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
    win.lookFile = za::String{vr_textweaks_file.string};
    endMarks(); // (a screens' test cut short)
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
    win.paintWas = dataFile("data/lamp_paint.txt"); // (a copy of his: what is undone must give it back)
    (void)files::writeBytes(files::quakevrWritePath(paintTestFile, path, sizeof(path)),
                            win.paintWas.cStr(),
                            win.paintWas.size());
    geomodtex::usePaintFile(paintTestFile);
    win.screensWas = dataFile("data/screens.txt");
    (void)files::writeBytes(files::quakevrWritePath(screenTestFile, path, sizeof(path)),
                            win.screensWas.cStr(),
                            win.screensWas.size());
    win.paintStep = win.paintCase = 0;
    textweaks::load();
    geomodtex::load();
    grass::reloadMarks();
    win.testTex[0] = win.testOther[0] = win.search[0] = win.name[0] = '\0';
    win.lock = win.family = win.known = win.changedOnly = false;
    win.how                                             = textweaks::Related::Set;
    q_strlcpy(win.testTex, on, sizeof(win.testTex));
    openWindow();
    win.step       = 1;
    win.stepFrames = 0;
    if (!win.tally.check(win.open, testName, "the window did not open"))
    {
        testVerdict();
    }
}

// vr_texstudio over <texel x> <texel y> [pixels a texel, 0 fitted] [paint|erase|fill] [brush]: Paint Lamps as with the
// mouse on that texel, until the window closes (pictures of the previews, headless).
void pose()
{
    win.posed        = Cmd_Argc() > 3;
    win.poseX        = atoi(Cmd_Argv(2));
    win.poseY        = atoi(Cmd_Argv(3));
    const char* tool = Cmd_Argv(5);
    win.paintTool    = !strcmp(tool, "erase") ? ToolErase : (!strcmp(tool, "fill") ? ToolFill : ToolPaint);
    win.paintTool    = !strcmp(tool, "screens") ? ToolScreen : win.paintTool;
    win.brush        = za::clamp(atoi(Cmd_Argv(6)), 1, 4);
    PaintView& v     = win.view;
    v.scale          = static_cast<float>(atof(Cmd_Argv(4)));
    const float px   = za::max(v.scale, 0.01f);
    v.x              = static_cast<float>(win.poseX) + 0.5f - v.side * 0.5f / px;
    v.y              = static_cast<float>(win.poseY) + 0.5f - v.side * 0.5f / px;
}

// vr_texstudio [open|close|toggle|test [screens [<texture>]]|<texture>|paint <texture>|screens <texture>|over ...]
void texstudio_f()
{
    const char* sub = Cmd_Argc() > 1 ? Cmd_Argv(1) : "toggle";
    if (!strcmp(sub, "test") && !strcmp(Cmd_Argv(2), "done"))
    {
        endMarks();
    }
    else if (!strcmp(sub, "test"))
    {
        startTest(!strcmp(Cmd_Argv(2), "screens"), textweaks::keyOf(Cmd_Argv(3)));
    }
    else if ((!strcmp(sub, "paint") || !strcmp(sub, "screens")) && Cmd_Argc() > 2) // (on a texture, scrolled to its picture)
    {
        openWindow();
        if (win.open)
        {
            show(textweaks::keyOf(Cmd_Argv(2)), true);
            endStroke(); // (one under way is the tool's before)
            win.toPaint   = true;
            win.paintTool = sub[0] == 's' ? ToolScreen : ToolPaint;
        }
    }
    else if (!strcmp(sub, "over"))
    {
        pose();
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
    imgui::setPanel({}, 0, 0, 1.f); // (the screen only: no headset panel)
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
    if (!win.lock && win.edit.changes.empty() && win.heldId == 0 && !win.stroking)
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
