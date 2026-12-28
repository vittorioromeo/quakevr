// vr_worldui.cpp -- see vr_worldui.hpp.

#include "vr_worldui.hpp"
#include "vr_api_content.h"
#include "q_types.h"
#include "cvar_type.h"
#include "vr_api_phys.h" // (VR_ClientCarvedLine)
#include "keys_seat.h"
#include "vr_hand.hpp"
#include "cvars/vr_cvars_misc_w.hpp"
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/mat4x4.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>
#include "common.h"
#include "mathlib.h"
#include "cmd.h"
#include "console.h"
#include "client.h"
#include "client_seat.h"
#include "keys.h"
#include "menu.h" // (vr_runpanel_test: the Run Setup screen closed, m_state)
#include "render.h"
#include "vid.h"
#include "draw.h"
#include "screen.h"
#include "host.h"
#include "world.h"
#include "cvars/vr_cvars_menu.hpp"
#include "cvars/vr_cvars_misc_b.hpp"
#include "cvars/vr_cvars_misc_h.hpp"
#include "vr_backend.hpp"
#include "vr_bindsetup.hpp"
#include "vr_seat.hpp"
#include "vr_seat_ctx.hpp"
#include "cvars/vr_cvars_flat.hpp"
#include "input.h"
#include "SDL_gamecontroller.h"
#include "vr_bodycal.hpp"
#include "vr_floorcal.hpp"
#include "vr_geomod.hpp"
#include "vr_holstersetup.hpp"
#include "vr_setup.hpp"
#include "vr_flatfgrab.hpp"
#include "vr_flathand.hpp"
#include "vr_flatholster.hpp"
#include "vr_flatplay.hpp"
#include "vr_flashlight.hpp"
#include "vr_geom.hpp"
#include "vr_grip.hpp"
#include "vr_held.hpp"
#include "vr_handrig.hpp"
#include "vr_view.hpp"
#include "tunables/vr_tunables_flat.hpp"
#include <glm/mat3x3.hpp>
#include <glm/matrix.hpp>
#include <glm/gtc/quaternion.hpp>
#include "gl_texmgr.h"
#include "glquake.h"
#include "vr_gfx.hpp"
#include "vr_glutil.hpp"
#include "vr_main.hpp"
#include "vr_menu.hpp"
#include "vr_spillpad.hpp"
#include "vr_menuui.hpp"
#include "vr_panel.hpp"
#include "vr_profile.hpp"
#include "vr_runsetup.hpp"
#include "vr_svstatus.hpp"
#include "vr_testkit.hpp"
#include "vr_text3d.hpp"

#include "Zancle/Algorithm/AnyOf.hpp"
#include "Zancle/Base/Memset.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strncmp.hpp"
#include "Zancle/Base/Strstr.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Acos.hpp"
#include "Zancle/Math/Asin.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/String/String.hpp"

#include <stdio.h>
#include <stdlib.h>

using namespace qvr;

namespace
{

constexpr const char* className = QVR_WORLDUI_CLASS;
constexpr int         maxPanels = 32;
// The page's whole canvas (the menus' panel: its 320 x vr_menu_height rows filling its height), each panel's drawn into
// it in turn, its clip copied out to the panel's own image. canvasHeight pixels high, the window's shape (the 2D pass
// lays out on the window's virtual screen, as the headset's canvas does: vr_panel.cpp canvasPixels).
constexpr int canvasHeight   = 1024;
constexpr int canvasMaxWidth = 4096;

[[nodiscard]] int canvasWidth()
{
    const float aspect = vid.height > 0 ? static_cast<float>(vid.width) / static_cast<float>(vid.height) : 4.f / 3.f;
    return za::clamp(static_cast<int>(canvasHeight * aspect + 0.5f), 64, canvasMaxWidth);
}
constexpr float facingDot = 0.2f; // the pointer meets the face at least this square on (the cosine of its slant)

// Why a panel was drawn afresh (vr_worldui_redraws), the first that holds in this order.
enum class RedrawReason
{
    First,    // never drawn yet
    Settings, // a cvar changed, any one
    Menu,     // its own menu's state: page, row, scroll, drop-down (worldLook)
    Held,     // a click on it went down or up
    Pointer,  // a pointer came, left or moved over it, its menu no longer in the canvas (or the binding screen's)
    Timer,    // nothing changed: vr_worldui_refresh
    Count
};
constexpr const char* redrawReasonNames[] = {"first", "settings", "menu", "held", "pointer", "timer"};

// What goes into a panel's look, apart (for the reason alone).
struct LookParts
{
    unsigned settings{0}, menu{0}, held{0};
};

[[nodiscard]] constexpr glm::vec3 farAway()
{
    return glm::vec3{1e9f};
}
static_assert(seat::maxSeats == 4); // (Panel::hiddenEye)

struct Panel
{
    glm::vec3  origin{0.f};
    glm::vec3  right{0.f}, up{0.f}, normal{0.f}; // the face's axes (unit; right as seen from the front) and its front
    za::String pageName;
    int        page{-1};
    glm::vec4  clip{0.f, 0.f, 320.f, 200.f}; // menu coordinates: x0 y0 x1 y1 (y down); the map's (unless `fit`)
    bool       fit{true};                    // clip "fit" (the default): the page's rows as drawn, all of them
    glm::vec4  view{0.f, 0.f, 320.f, 200.f}; // the part shown: the clip, its rows centred across it (or the fit)
    float      width{64.f};
    float      frame{2.f}; // its bezel's measure (a board's character size)
    float reach{0.f}; // the map's `reach` (units): a big panel used from further (the larger of it and vr_worldui_reach)
    // hubhut: the map's `height` (units; fit panels): the face this tall whatever rows its page has in this mode (0: as
    // tall as its rows). fitAcross: how much of its page (menu units) its own rows need across for that shape.
    float height{0.f};
    float fitAcross{0.f};
    int   menuHeight{0}; // the map's `menuheight` (menu pixels): its page laid out taller, more rows (0: the menu's)
    // tutbinds: page "Controller Bindings" is that screen (bindsetup::worldDraw), not a menu page; `session` the map's
    // (keyboard, controller; none: either): shown only in that kind of session (sessionOk).
    bool bindScreen{false};
    int session{0}; // 0 any, 1 keyboard and mouse (a flat screen, no gamepad in use), 2 a controller (a headset, a gamepad)
    float             halfW{0.f}, halfH{0.f};
    gfx::RenderTarget face; // the clip's image (the board's face)
    // The targets of the other sizes it has shown (its page's rows come and go): kept, and taken again at that size.
    // Remaking the target at every change held that frame up by 2 to 6 ms (perf1220). oldFaceNext: the one given up when full.
    za::Array<gfx::RenderTarget, 6> oldFaces{};
    int                             oldFaceNext{0};
    glm::ivec2                      facePixels{0};
    bool                            drawn{false};
    // Its menu drawn again only when something it shows changed (look: the settings, its menu's selection and scroll, a
    // click held on it), or every vr_worldui_refresh seconds (anything else). A pointer moving on it (arrow: the
    // pointers' places) has only its face made again, from the menu still in the canvas (canvasSerial: the canvas's).
    unsigned                                              look{0};
    unsigned                                              arrow{0};
    int                                                   canvasSerial{0};
    double                                                drawnAt{-1e9};
    int                                                   redraws{0};
    int                                                   arrows{0}; // (the face alone)
    LookParts                                             lookParts{};
    za::Array<int, static_cast<int>(RedrawReason::Count)> redrawsBy{}; // vr_worldui_redraws: how many for each reason
    double                                                redrawMs{0.0}, redrawWorstMs{0.0}; // ... and their CPU time
    int                                                   arrowsCounted{0};
    double                                                arrowMs{0.0}; // (the faces' alone)
    // (idlecost) Found hidden behind a wall (seenFrom) with this look from this eye: not traced again until either
    // changes (the eye by more than hiddenMoved) or a carve opens the line of sight.
    unsigned hiddenCarve{0};
    unsigned hiddenLook{0};
    za::Array<glm::vec3, seat::maxSeats> hiddenEye{farAway(), farAway(), farAway(), farAway()}; // by seat (farAway: not traced)
    int queuedFrame{-1}; // host_framecount it was last put in the scene (vr_worldui_seats_test)
    // A clipped panel's scroll (menu units down its page) and its range: its page's rows above and below the clip.
    float scroll{0.f}, scrollLeast{0.f}, scrollMost{0.f};
};

enum class Source
{
    None,
    View, // the view's middle (flat screen)
    Hand, // a hand's laser (headset)
    Mock, // vr_worldui_point
};

struct Hit
{
    bool      valid{false};
    int       panel{-1};
    Source    source{Source::None};
    int       hand{-1};
    glm::vec3 point{0.f};
    glm::vec2 face{0.f}; // where on the face: 0..1 across, 0..1 down
    glm::vec2 menu{0.f}; // the menu's coordinates there
};

struct MockPointer
{
    bool       on{false};
    int        panel{0};
    glm::vec2  face{0.5f};
    za::String row; // (vr_worldui_point's row form: face.y on that row's middle, as laid out each frame)
};

// The world UI test (vr_worldui_test): its steps, a frame at a time.
struct WorlduiTest
{
    int            step{-1}; // -1: not running
    int            frames{0};
    float          scanV{0.f};
    cvar_t*        setting{nullptr};
    za::String     was;
    bool           changed{false};
    const cvar_t*  tried{nullptr};
    bool           suppressChecked{false};
    float          wasPoint{1.f};    // vr_flat_wuipoint before the test
    float          wasDropdown{0.f}; // vr_menu_dropdown before the test
    int            settled{0};       // frames the pose has held
    int            adsPhase{0}; // btnhand5, step 19: 0 pointing, 1 aiming (the hand back on the grip), 2 pointing again
    float          dragU{0.6f}; // the slider's drag: where across the face the view is turned to
    float          lastValue{0.f};
    int            valueSteps{0}; // the slider's changes while dragged
    int            modePanel{-1}; // vrtutorial's Turning panel
    bool           seenTurning{false}, seenMouse{false};
    int            soundsAtClick{0}; // menuui::worldSoundsPlayed at the +attack (menupause)
    testkit::Tally tally;
};

// A pointer: each hand's laser (headset; the two on two panels at once), the main one the view's middle (flat screen).
struct Pointer
{
    Hit    hit;
    bool   held{false}; // the click is held (its panel's: heldPanel)
    int    heldPanel{-1};
    Source heldSource{Source::None};
    // The ticks (his brief: "haptic ticks as the laser crosses rows/slider steps (as the menu does)"): the selection
    // and the held slider's value last seen on its panel.
    int           tickPanel{-1};
    int           tickSelection{-1};
    const cvar_t* tickSetting{nullptr};
    float         tickValue{0.f};
    int           ticks{0};
    double        stickNext{0.0}; // (a stick held on a tall panel: the next row's time)
};

// vr_worldui_face_test (vrstart's hut, or any map with two menu panels in view; a headset or a flat screen): a panel's
// face as the frame left it against its whole menu drawn afresh in the same frame, every pixel (vr_worldui_refresh 0
// meanwhile, so nothing else freshens it): the pointer still, moving, gone, on two panels at once, gone from both; a
// slider pressed and dragged (the panel itself each frame, all a few frames after it is let go). Ends
// "worldui_face_test: N passed, M failed".
struct FaceTest
{
    int                step{-1};
    int                frames{0};
    int                panels[2]{-1, -1};
    unsigned           want{0}; // the panels compared after this frame's drawing
    int                compared{0}, differ{0}, worst{0}, differing{0};
    int                before{0}, changes{0}, arrows{0};
    int                slider{-1};
    float              v{0.f};
    int                rowPanel{-1}; // the row to press: which of the two panels, where on it, a slider's
    bool               slides{false};
    glm::vec2          rowAt{0.5f};
    cvar_t*            setting{nullptr};
    za::String         was, last;
    float              wasRefresh{1.f};
    za::Vector<za::U8> face, fresh, prior;
    testkit::Tally     tally;
};

// vr_worldui_seats_test (below).
struct SeatsTest
{
    testkit::Tally tally;
    int            step{-1};
    int            frames{0};
    int            redraws[maxPanels]{};
    int            clicks{0};
    int            hints{0};
    float          wasRefresh{1.f};
    float          wasSplitMenu{0.f};
};

struct WorlduiState
{
    za::Vector<Panel> panels;
    const qmodel_t*   readFor{nullptr}; // the world its panels were read from
    const char*       readEnts{
        nullptr}; // (and that world's entity text: a new map's model may take the old one's slot, so the pointer alone goes stale)
    char readName[MAX_QPATH]{}; // (and its file name, for the same reason: dopa's start showed vrstart's four panels)
    gfx::RenderTarget canvas;
    int               canvasSerial{0}; // counts the menus drawn into it: the panel with this number is the one in it
    glm::vec4         canvasClip{0.f}; // that panel's part of it (0..1): left, top, right, bottom
    int               nextPanel{0};    // whose turn it is to be drawn again (one a frame)
    Pointer           ptrs[2]; // by hand (HAND_OFF, HAND_MAIN); the flat screen's view and the mock's: HAND_MAIN's
    MockPointer       mock[2];
    WorlduiTest       test;
    FaceTest          faceTest;
    SeatsTest         seatsTest;
    int               clicks{0};
    double    hintNext[seat::maxSeats]{}; // seats 2-4: when the next hint may come (realtime), and how many came
    int       hints[seat::maxSeats]{};    // (seatHint)
    za::SizeT facesPeak{0};               // the most the panels' images have taken on this map (bytes: vr_worldui_dump)
};
WorlduiState st; // seat-shared: the map's panels and seat 1's pointers (the keyboard and mouse's, the headset's)

// The main pointer (the flat screen's, the mock's, a headset's main hand).
[[nodiscard]] Pointer& pm()
{
    return st.ptrs[HAND_MAIN];
}

[[nodiscard]] glm::vec3 parseVec(const char* s)
{
    glm::vec3 v{0.f};
    if (sscanf(s, "%f %f %f", &v.x, &v.y, &v.z) != 3)
    {
        return glm::vec3{0.f};
    }
    return v;
}

void worlduiPlace(Panel& p, float yaw)
{
    const float a = glm::radians(yaw);
    p.normal      = glm::vec3{za::cos(a), za::sin(a), 0.f};
    p.up          = glm::vec3{0.f, 0.f, 1.f};
    p.right       = glm::normalize(glm::cross(-p.normal, p.up)); // (as the one facing it sees it)
}

// Its size from the clip's shape (menu units are not square: the rows are spaced out) once its image is known, else
// the clip's units.
void size(Panel& p)
{
    const float cw = za::max(p.view.z - p.view.x, 1.f), ch = za::max(p.view.w - p.view.y, 1.f);
    const float aspect = p.facePixels.x > 0 ? static_cast<float>(p.facePixels.y) / static_cast<float>(p.facePixels.x)
                                            : ch / cw;
    p.halfW            = p.width * 0.5f;
    p.halfH            = p.fit && p.height > 0.f ? p.height * 0.5f : p.width * aspect * 0.5f;
}

constexpr const char* bindScreenPage = "Controller Bindings"; // (tutbinds: the binding screen's panel's `page`)

void resolve(Panel& p)
{
    p.bindScreen = !q_strcasecmp(p.pageName.cStr(), bindScreenPage);
    p.page       = p.bindScreen ? -1 : menu::pageByTitle(p.pageName);
    if (p.page < 0 && !p.bindScreen)
    {
        Con_Warning("%s: no menu page \"%s\"\n", className, p.pageName.cStr());
    }
    size(p);
}

// tutbinds: a controller in use (his words, note vrtutorial_2026-12-06_01-03-35: "selectively replace the screen
// depending on the session type, whether it's VR or flat screen or controller directly on the same wall"): a headset,
// or on a flat screen a gamepad the device last used (as the bindings reminder panel picks: vr_bindpanel.cpp).
// vr_worldui_session (Debug > World Panels; the tests): the session forced, 1 keyboard and mouse, 2 a controller (a
// flat screen with no gamepad then shows a generic gamepad's picture); 0 as detected.
int sessionForced{0}; // seat-shared: seat 1's

[[nodiscard]] bool controllerSession()
{
    if (sessionForced != 0)
    {
        return sessionForced == 2;
    }
    return vrActive() || IN_SeatUsesGamepad(0) != 0;
}

[[nodiscard]] bool sessionOk(const Panel& p)
{
    return p.session == 0 || (p.session == 2) == controllerSession();
}

// Its page found and with a row of this mode's: else not drawn nor pointed at (tutfix3: vrtutorial's Swimming Style on
// a flat screen, where none of its rows apply). tutbinds: and of this session's kind; the binding screen's: with a
// controller to show.
[[nodiscard]] bool shown(const Panel& p)
{
    if (!sessionOk(p))
    {
        return false;
    }
    if (p.bindScreen)
    {
        return controllerSession(); // (its picture: the controller in use, else a generic gamepad's)
    }
    return p.page >= 0 && menu::worldPageShown(p.page);
}

// The part of its page panel `p` shows, from what the page drew (menu::worldContent; his words 2026-12-01: "ensure the
// contents of the menus are properly centered in the world-space panels"): a fit panel's every row and a margin round
// them; a clipped one's clip moved across so the rows in it sit in its middle (its size and rows as the map has them).
// A fit panel with the map's `height`: the part shown grown to the face's shape, its rows in its middle across and from
// its top; panels of one size (the hub's hut) all show as much as the one that needs the most, so their letters are one
// size too. `tall`: a menu unit's height over its width, as drawn.
void viewOf(Panel& p, float tall)
{
    constexpr float margin = 8.f;
    float           box[4]{};
    if (p.fit)
    {
        if (menu::worldContent(0.f, 0.f, box))
        {
            p.view = {box[0] - margin, box[1] - margin, box[2] + margin, box[3] + margin};
            if (p.height > 0.f && tall > 0.f)
            {
                const float shape = p.height / (p.width * tall); // (the part's height over its width)
                const float need  = za::max(p.view.z - p.view.x, (p.view.w - p.view.y) / shape);
                const bool  moved = za::fabs(need - p.fitAcross) > 0.5f;
                p.fitAcross       = need;
                float across      = need;
                for (Panel& o : st.panels)
                {
                    if (&o == &p || !o.fit || o.height != p.height || o.width != p.width || !shown(o))
                    {
                        continue;
                    }
                    across = za::max(across, o.fitAcross);
                    if (moved)
                    {
                        o.drawnAt = -1e9; // (drawn again, to this one's letters)
                        o.look    = 0;
                    }
                }
                const float middle = (box[0] + box[2]) * 0.5f;
                p.view.x           = middle - across * 0.5f;
                p.view.z           = middle + across * 0.5f;
                p.view.w           = p.view.y + across * shape;
            }
        }
        return;
    }
    // (Scrolled: the clip moved down its page, within its rows above and below it; brief worldui3: "scrolling a panel
    // taller than its clip".)
    if (menu::worldContent(0.f, 0.f, box))
    {
        p.scrollLeast = za::min(0.f, box[1] - margin * 0.5f - p.clip.y);
        p.scrollMost  = za::max(0.f, box[3] + margin * 0.5f - p.clip.w);
    }
    p.scroll = za::clamp(p.scroll, p.scrollLeast, p.scrollMost);
    p.view   = p.clip;
    p.view.y += p.scroll;
    p.view.w += p.scroll;
    if (menu::worldContent(p.view.y, p.view.w, box))
    {
        const float shift = (box[0] + box[2]) * 0.5f - (p.clip.x + p.clip.z) * 0.5f;
        p.view.x += shift;
        p.view.z += shift;
    }
}

// What a panel's image takes: RGBA8 and its mipmaps (a third more).
[[nodiscard]] za::SizeT faceBytes(const gfx::RenderTarget& f)
{
    return f.tex ? static_cast<za::SizeT>(f.width) * static_cast<za::SizeT>(f.height) * 16u / 3u : 0u;
}

// The panels' images now: those shown, and the other sizes kept (`kept`, how many: `count`).
[[nodiscard]] za::SizeT facesBytes(za::SizeT& kept, int& count)
{
    za::SizeT shownBytes = 0;
    kept                 = 0;
    count                = 0;
    for (const Panel& p : st.panels)
    {
        shownBytes += faceBytes(p.face);
        for (const gfx::RenderTarget& old : p.oldFaces)
        {
            kept += faceBytes(old);
            count += old.tex ? 1 : 0;
        }
    }
    return shownBytes;
}

// p.face set aside for another size: the kept target of `pixels`, or an empty one (ensure() makes it), in its place.
void faceOfSize(Panel& p, const glm::ivec2& pixels)
{
    if (!p.face.tex || (p.face.width == pixels.x && p.face.height == pixels.y))
    {
        return;
    }
    gfx::RenderTarget* place = nullptr;
    for (gfx::RenderTarget& old : p.oldFaces)
    {
        if (old.tex && old.width == pixels.x && old.height == pixels.y)
        {
            place = &old;
            break;
        }
        if (!old.tex && !place)
        {
            place = &old;
        }
    }
    if (!place)
    {
        place         = &p.oldFaces[p.oldFaceNext];
        p.oldFaceNext = (p.oldFaceNext + 1) % static_cast<int>(p.oldFaces.size());
        place->destroy();
    }
    const gfx::RenderTarget was = p.face;
    p.face                      = *place;
    *place                      = was;
}

void destroyFaces(Panel& p)
{
    p.face.destroy();
    for (gfx::RenderTarget& old : p.oldFaces)
    {
        old.destroy();
    }
}

// The map's panels, from its entities (each client's own: the server frees them).
void faceTestEnd();

void readMap()
{
    const char* ents = cl.worldmodel ? cl.worldmodel->entities : nullptr;
    const char* name = cl.worldmodel ? cl.worldmodel->name : "";
    if (st.readFor == cl.worldmodel && st.readEnts == ents && !q_strcasecmp(st.readName, name))
    {
        return;
    }
    if (st.faceTest.step >= 0)
    {
        st.faceTest.tally.check(false, "worldui_face_test", "map changed during test");
        faceTestEnd();
    }
    st.readFor  = cl.worldmodel;
    st.readEnts = ents;
    q_strlcpy(st.readName, name, sizeof(st.readName));
    if (menu::worldCapture() >= 0) // gemrev3 1.2: the last map's row waiting for a key stops waiting
    {
        menu::worldCaptureCancel();
    }
    bindsetup::worldReset(); // (gemrev3 2: its Controller Bindings screen afresh too)
    for (Panel& p : st.panels)
    {
        destroyFaces(p);
    }
    st.panels.clear();
    st.facesPeak = 0;
    for (int i = 0; i < menu::worldInstances; i++)
    {
        menu::worldHeight(i, 0); // (the last map's tall panels' heights gone)
    }
    st.ptrs[HAND_OFF]  = {};
    st.ptrs[HAND_MAIN] = {};
    const char* data   = cl.worldmodel ? cl.worldmodel->entities : nullptr;
    while (data)
    {
        data = COM_Parse(data);
        if (!data || com_token[0] != '{')
        {
            break;
        }
        Panel p;
        bool  ours = false;
        float yaw  = 0.f;
        while (data)
        {
            data = COM_Parse(data);
            if (!data || com_token[0] == '}')
            {
                break;
            }
            char key[64];
            q_strlcpy(key, com_token, sizeof(key));
            data = COM_Parse(data);
            if (!data)
            {
                break;
            }
            if (!q_strcasecmp(key, "classname"))
            {
                ours = !q_strcasecmp(com_token, className);
            }
            else if (!q_strcasecmp(key, "origin"))
            {
                p.origin = parseVec(com_token);
            }
            else if (!q_strcasecmp(key, "angle"))
            {
                yaw = static_cast<float>(atof(com_token));
            }
            else if (!q_strcasecmp(key, "angles"))
            {
                yaw = parseVec(com_token).y;
            }
            else if (!q_strcasecmp(key, "page"))
            {
                p.pageName = za::String{com_token};
            }
            else if (!q_strcasecmp(key, "clip"))
            {
                glm::vec4 c;
                if (sscanf(com_token, "%f %f %f %f", &c.x, &c.y, &c.z, &c.w) == 4 && c.z > c.x && c.w > c.y)
                {
                    p.clip = p.view = c;
                    p.fit           = false;
                }
            }
            else if (!q_strcasecmp(key, "width"))
            {
                p.width = za::clamp(static_cast<float>(atof(com_token)), 4.f, 1024.f);
            }
            else if (!q_strcasecmp(key, "height"))
            {
                p.height = za::clamp(static_cast<float>(atof(com_token)), 0.f, 1024.f);
            }
            else if (!q_strcasecmp(key, "frame"))
            {
                p.frame = za::clamp(static_cast<float>(atof(com_token)), 0.f, 16.f);
            }
            else if (!q_strcasecmp(key, "reach"))
            {
                p.reach = za::clamp(static_cast<float>(atof(com_token)), 0.f, 1024.f);
            }
            else if (!q_strcasecmp(key, "menuheight"))
            {
                p.menuHeight = za::clamp(atoi(com_token), 0, 1600);
            }
            else if (!q_strcasecmp(key, "session"))
            {
                p.session = !q_strcasecmp(com_token, "keyboard") ? 1 : !q_strcasecmp(com_token, "controller") ? 2 : 0;
            }
        }
        if (ours && static_cast<int>(st.panels.size()) >= menu::worldInstances)
        {
            // (tutbinds: each panel has a world menu instance of its own; one past them would share the first's page,
            // selection and key capture: left out, said. vrtutorial_gen.py check_worldui_panels stops the map earlier.)
            Con_Warning("%s: more than %d panels in this map (menu::worldInstances): \"%s\" left out\n",
                        className,
                        menu::worldInstances,
                        p.pageName.cStr());
            ours = false;
        }
        static_assert(menu::worldInstances <= maxPanels); // (gemrev3 4: the cap above keeps the map's within maxPanels)
        if (ours)
        {
            worlduiPlace(p, yaw);
            resolve(p);
            menu::worldHeight(static_cast<int>(st.panels.size()), p.menuHeight);
            st.panels.pushBack(static_cast<Panel&&>(p));
        }
    }
    Con_DPrintf("worldui: %d menu panel(s) in this map\n", static_cast<int>(st.panels.size()));
}

[[nodiscard]] bool usable()
{
    return vr_worldui.value != 0.f && cls.state == ca_connected && cl.worldmodel && !cl.intermission;
}

// Where the ray (o, d) meets panel `i` (its front, square enough on, within reach): its spot on the face.
[[nodiscard]] bool intersect(int i, const glm::vec3& o, const glm::vec3& d, float reach, Hit& out, bool clampToFace = false)
{
    const Panel& p = st.panels[i];
    if (!shown(p) || !p.drawn)
    {
        return false;
    }
    const float denom = glm::dot(d, p.normal);
    if (!clampToFace && denom > -facingDot)
    {
        return false;
    }
    if (za::fabs(denom) < 1e-4f)
    {
        return false;
    }
    const float t = glm::dot(p.origin - o, p.normal) / denom;
    if (!clampToFace && (t <= 0.f || t > reach))
    {
        return false;
    }
    const glm::vec3 at = o + d * t;
    float           a = glm::dot(at - p.origin, p.right), b = glm::dot(at - p.origin, p.up);
    if (clampToFace)
    {
        a = za::clamp(a, -p.halfW, p.halfW);
        b = za::clamp(b, -p.halfH, p.halfH);
    }
    else if (za::fabs(a) > p.halfW || za::fabs(b) > p.halfH)
    {
        return false;
    }
    out.valid = true;
    out.panel = i;
    out.point = p.origin + p.right * a + p.up * b;
    out.face  = {a / (2.f * p.halfW) + 0.5f, 0.5f - b / (2.f * p.halfH)};
    out.menu  = {p.view.x + out.face.x * (p.view.z - p.view.x), p.view.y + out.face.y * (p.view.w - p.view.y)};
    return true;
}

// (idlecost, his words 2026-12-01: far, undisturbed world-space screens cost nothing) This frame's panel work, for
// vr_worldui_idle_test: panels redrawn, wall traces (seenFrom's lines), panels queued for the scene, panels culled.
struct IdleStats
{
    int redrawn{0}, traces{0}, queued{0}, culled{0};
    int redrawn0{0}, traces0{0}, queued0{0}; // panel 0's (the test's)
};
IdleStats idleStats; // seat-shared: the client's, this frame
IdleStats idleLast; // seat-shared: the last whole frame's (frame's queue, render's redraws and traces: vr_worldui_idle_test)

// Whether the world is clear from `a` to `b` (hull 0: the walls; brief worldui3: "walls hide a panel (no pointing or
// drawing through walls)").
[[nodiscard]] bool clearLine(const glm::vec3& a, const glm::vec3& b)
{
    if (!cl.worldmodel)
    {
        return false;
    }
    trace_t trace;
    ZA_MEMSET(&trace, 0, sizeof trace);
    trace.fraction = 1.f;
    vec3_t from{a.x, a.y, a.z};
    vec3_t to{b.x, b.y, b.z};
    if (!VR_ClientCarvedLine(from, to, &trace)) // (geomodtraces: a panel seen through a carve's hole)
    {
        SV_RecursiveHullCheck(cl.worldmodel->hulls, 0, 0.f, 1.f, from, to, &trace);
    }
    return trace.fraction >= 1.f && !trace.allsolid;
}

// Whether panel `p` can be seen from `eye`: its middle or a corner (a hair in front of its face) in clear sight.
[[nodiscard]] bool seenFrom(const Panel& p, const glm::vec3& eye)
{
    if (glm::dot(eye - p.origin, p.normal) <= 0.f)
    {
        return false; // (behind it)
    }
    const glm::vec3 front = p.origin + p.normal * 2.f;
    const glm::vec2 spots[5]{{0.f, 0.f}, {-0.9f, -0.9f}, {0.9f, -0.9f}, {0.9f, 0.9f}, {-0.9f, 0.9f}};
    for (const glm::vec2& s : spots)
    {
        idleStats.traces++;
        if (clearLine(eye, front + p.right * (s.x * p.halfW) + p.up * (s.y * p.halfH)))
        {
            return true;
        }
    }
    return false;
}

constexpr float viewCone = 75.f;   // degrees off the view's way a panel may be and count as in view (a headset's half
                                   // field of view is 45-55: the rest the head's turn by the next frame)
constexpr float hiddenMoved = 2.f; // units the eye moves before a panel hidden by a wall is traced again

// Whether panel `p` is in the view's cone from `eye` (looking along `fwd`), its size allowed for (vr_worldui_cull 0: always).
[[nodiscard]] bool inView(const Panel& p, const glm::vec3& eye, const glm::vec3& fwd)
{
    if (vr_worldui_cull.value == 0.f)
    {
        return true;
    }
    const glm::vec3 to       = p.origin - eye;
    const float     distance = glm::length(to);
    const float     radius   = glm::length(glm::vec2{p.halfW, p.halfH}) + p.frame;
    if (distance <= radius)
    {
        return true;
    }
    const float off = glm::degrees(za::acos(za::clamp(glm::dot(to / distance, fwd), -1.f, 1.f)));
    return off <= viewCone + glm::degrees(za::asin(za::clamp(radius / distance, 0.f, 1.f)));
}

// The nearest panel the ray meets, with nothing in the way.
[[nodiscard]] Hit nearest(const glm::vec3& o, const glm::vec3& d, Source source, int hand)
{
    Hit   best;
    float bestDistance = 0.f;
    for (int i = 0; i < static_cast<int>(st.panels.size()); i++)
    {
        Hit         h;
        const float reach = za::max(za::max(vr_worldui_reach.value, st.panels[i].reach), 1.f);
        if (intersect(i, o, d, reach, h) &&
            (idleStats.traces++, idleStats.traces0 += i == 0, clearLine(o, h.point + st.panels[i].normal)))
        {
            const float distance = glm::distance(o, h.point);
            if (!best.valid || distance < bestDistance)
            {
                best         = h;
                bestDistance = distance;
            }
        }
    }
    best.source = source;
    best.hand   = hand;
    return best;
}

void viewRay(glm::vec3& o, glm::vec3& d)
{
    vec3_t f, r, u;
    AngleVectors(r_refdef.viewangles, f, r, u);
    o = glm::vec3{r_refdef.vieworg[0], r_refdef.vieworg[1], r_refdef.vieworg[2]};
    d = glm::vec3{f[0], f[1], f[2]};
}

// Every player's eye and way of looking (splitscreen: the panels are drawn for whoever sees them; one player: his alone).
struct Eyes
{
    int       n{0};
    int       seat[seat::maxSeats]{};
    glm::vec3 at[seat::maxSeats]{};
    glm::vec3 fwd[seat::maxSeats]{};
};

[[nodiscard]] Eyes allEyes()
{
    Eyes e;
    seat::forEachLocalSeat([&e](const SeatCtx& ctx)
    {
        glm::vec3& at  = e.at[e.n];
        glm::vec3& fwd = e.fwd[e.n];
        viewRay(at, fwd); // (the current seat's)
        if (ctx.index() != CL_SeatIndex())
        {
            const refdef_t& own = ctx.seat().refdef; // (the others keep their own)
            vec3_t          angles{own.viewangles[0], own.viewangles[1], own.viewangles[2]}, f, right, up;
            AngleVectors(angles, f, right, up);
            at  = ctx.eye();
            fwd = {f[0], f[1], f[2]};
        }
        e.seat[e.n++] = ctx.index();
    });
    return e;
}

// A mock's spot on its row (vr_worldui_point's row form): the row's middle as the panel's page lays it out now, as a
// fraction down the panel's face (its view). False: no such row shown (the spot points at nothing).
[[nodiscard]] bool mockRowFace(const MockPointer& mock, float& down)
{
    const Panel& p = st.panels[mock.panel];
    float        y0, y1;
    if (p.page < 0 || p.view.w <= p.view.y || !menu::worldRowSpan(mock.panel, p.page, mock.row.cStr(), y0, y1))
    {
        return false;
    }
    down = ((y0 + y1) * 0.5f - p.view.y) / (p.view.w - p.view.y);
    return true;
}

// This frame's pointer of hand `hand`: its mock's, else its laser (headset), else (the main one) the view's middle
// (flat screen).
[[nodiscard]] Hit point(const hands::State& s, int hand)
{
    const MockPointer& mock = st.mock[hand];
    if (mock.on)
    {
        Hit h;
        if (mock.panel >= 0 && mock.panel < static_cast<int>(st.panels.size()) &&
            (!mock.row.cStr()[0] || mockRowFace(mock, st.mock[hand].face.y)))
        {
            const Panel&    p    = st.panels[mock.panel];
            const glm::vec3 spot = p.origin + p.right * ((mock.face.x - 0.5f) * 2.f * p.halfW) +
                                   p.up * ((0.5f - mock.face.y) * 2.f * p.halfH);
            const glm::vec3 from = spot + p.normal * 32.f;
            if (intersect(mock.panel, from, -p.normal, 64.f, h) && !clearLine(from, h.point + p.normal))
            {
                h = {};
            }
        }
        h.source = Source::Mock;
        h.hand   = hand;
        return h;
    }
    if (st.mock[HAND_MAIN].on || st.mock[HAND_OFF].on)
    {
        return {}; // (a test's mock on the other hand: this one points at nothing)
    }
    if (vrActive())
    {
        glm::vec3 o, d;
        return menuui::laserRay(s, hand, o, d) ? nearest(o, d, Source::Hand, hand) : Hit{};
    }
    if (hand != HAND_MAIN)
    {
        return {};
    }
    glm::vec3 o, d;
    viewRay(o, d);
    return nearest(o, d, Source::View, hand);
}

// A held click keeps to its panel (a slider dragged off its edge): the pointer's ray met with its plane, kept on it.
[[nodiscard]] Hit heldPoint(const hands::State& s, int hand)
{
    const Pointer& ptr = st.ptrs[hand];
    Hit            h;
    glm::vec3      o, d;
    if (ptr.heldSource == Source::Mock)
    {
        return point(s, hand);
    }
    if (ptr.heldSource == Source::Hand ? !menuui::laserRay(s, hand, o, d) : (viewRay(o, d), false))
    {
        return h;
    }
    (void)intersect(ptr.heldPanel, o, d, 0.f, h, true);
    h.source = ptr.heldSource;
    h.hand   = hand;
    return h;
}

void press(Pointer& ptr, bool down)
{
    if (down)
    {
        ptr.held       = true;
        ptr.heldPanel  = ptr.hit.panel;
        ptr.heldSource = ptr.hit.source;
        st.clicks++;
        if (st.panels[ptr.heldPanel].bindScreen)
        {
            bindsetup::worldClick(ptr.hit.menu.x, ptr.hit.menu.y, true);
            return;
        }
        menu::worldClick(ptr.heldPanel, st.panels[ptr.heldPanel].page, true);
        return;
    }
    if (ptr.held && ptr.heldPanel < static_cast<int>(st.panels.size()))
    {
        if (st.panels[ptr.heldPanel].bindScreen)
        {
            bindsetup::worldClick(ptr.hit.menu.x, ptr.hit.menu.y, false);
        }
        else
        {
            menu::worldClick(ptr.heldPanel, st.panels[ptr.heldPanel].page, false);
        }
    }
    ptr.held      = false;
    ptr.heldPanel = -1;
}

// A pointer's tick: its hand's (a headset's), and counted (the tests).
void tick(Pointer& ptr, int hand)
{
    ptr.ticks++;
    if (vrActive())
    {
        haptics::pulse(hand, 0.01f, 0.12f, 200.f); // (the menu's: vr_menuui.cpp pointTo)
    }
}

// The ticks as the pointer crosses rows (its menu's selection moved, a drop-down's highlight) or a held slider steps.
void ticks(Pointer& ptr, int hand)
{
    if (!ptr.hit.valid)
    {
        ptr.tickPanel   = -1;
        ptr.tickSetting = nullptr;
        return;
    }
    const int panel     = ptr.hit.panel;
    const int selection = menu::worldSelection(panel);
    if (panel == ptr.tickPanel && selection != ptr.tickSelection && selection >= 0)
    {
        tick(ptr, hand);
    }
    ptr.tickPanel     = panel;
    ptr.tickSelection = selection;
    cvar_t* setting   = nullptr;
    (void)menu::worldRow(panel, setting);
    if (!ptr.held || !menu::worldRowSlider(panel))
    {
        setting = nullptr;
    }
    if (setting && setting == ptr.tickSetting && setting->value != ptr.tickValue)
    {
        tick(ptr, hand);
    }
    ptr.tickSetting = setting;
    ptr.tickValue   = setting ? setting->value : 0.f;
}

// Scrolls the page of the panel `ptr` points at by `rows`: a clipped panel's clip down its page, else (or at its end)
// its menu's own list. False: it can't.
bool scrollPanel(const Pointer& ptr, int rows)
{
    if (!ptr.hit.valid || rows == 0)
    {
        return false;
    }
    Panel& p = st.panels[ptr.hit.panel];
    if (p.bindScreen)
    {
        return bindsetup::worldScroll(rows); // (its action list's, while open)
    }
    if (!p.fit)
    {
        const float want = za::clamp(p.scroll + static_cast<float>(rows) * 8.f, p.scrollLeast, p.scrollMost);
        if (want != p.scroll)
        {
            p.scroll = want;
            p.look   = 0u; // (drawn again)
            return true;
        }
    }
    return menu::worldScroll(ptr.hit.panel, p.page, rows);
}

// Whether that panel can scroll at all (a clip shorter than its page, or its menu's list longer than the menu).
[[nodiscard]] bool scrolls(const Pointer& ptr)
{
    if (!ptr.hit.valid)
    {
        return false;
    }
    const Panel& p = st.panels[ptr.hit.panel];
    if (p.bindScreen)
    {
        return bindsetup::worldScroll(0); // (its action list, while open)
    }
    return (!p.fit && p.scrollMost > p.scrollLeast) || menu::worldScroll(ptr.hit.panel, p.page, 0);
}

// Flat-screen play: the pointing hand (his words 2026-12-01: "in flatscreen, when in range to use a world-space menu
// panel, if both hands are empty, the left hand is placed to the side of the player's body, and the right hand points
// with the index towards the cursor"). The main hand points (index out, the other fingers and the thumb closed: the
// finger curls as a headset's grip held with the trigger untouched, vr_view.cpp updateFingerFrames), the other rests at
// his side; both eased in and out together over vr_flat_wuipoint_time.
// (flathandpress, his words 2026-12-05: "any free hand should take onto that role (right hand should be the priority,
// but if the right hand is busy, then we can use the left as well), and if the player is holding a single weapons with
// 2H the off-hand should cleanly smoothy detach and become the pointing hand": the pointing hand is vr_flathand.cpp's
// pick, kept while the pose is on; the other hand rests at his side only when it is free too.)
struct FlatPoint
{
    float         share{0.f}; // the pose's share, before its ease
    int           hand{-1};   // the pointing hand (flathand's pick; -1: none)
    flathand::Why why{flathand::Why::None};
    double        last{-1.0};    // cl.time of its last step
    bool          wanted{false}; // the pose was wanted last frame (its return's first frame: flathand::gripTakesBack)
    glm::vec3     cursor{0.f};   // the cursor's point (kept while the pose eases out)
    glm::vec3     indexDir[2]{{1.f, 0.f, 0.f},
                              {1.f, 0.f, 0.f}}; // the drawn index finger's way in its hand's frame (fwd, left, up)
    glm::vec3     indexBase[2]{glm::vec3{0.f}, glm::vec3{0.f}}; // its knuckle there (units off the hand's place)
    bool          measured[2]{false, false};
    float  off{-1.f}; // degrees the drawn index finger is off the way from its knuckle to the cursor (-1: not known)
    float  restDrop{0.f};  // the resting hand's place below its shoulder (units)
    double clickAt{-1e9};  // cl.time of the last press of attack on a panel (the poke's start)
    double clickEnd{-1e9}; // cl.time of its release (1e9 while attack is held: the hand stays out)
    float  clickPush{0.f}; // the poke's reach towards the cursor this frame (units)
    float  clickMost{0.f}; // its most since the test last cleared it
};
FlatPoint fp; // seat-shared: flat play is seat 1's alone (the keyboard and mouse), as st's pointer

[[nodiscard]] glm::mat3 axesOf(const glm::vec3& rot)
{
    glm::vec3 f, r, u;
    hands::angleVectors(rot, f, r, u);
    return glm::mat3{f, -r, u};
}

// Unit axes: `a`, then `b` square to it (or `fallback` when `b` lies along it), then their cross.
[[nodiscard]] glm::mat3 frameAlong(const glm::vec3& a, const glm::vec3& b, const glm::vec3& fallback)
{
    glm::vec3 side = b - a * glm::dot(a, b);
    if (glm::length(side) < 1e-3f)
    {
        side = fallback - a * glm::dot(a, fallback);
    }
    side = glm::normalize(side);
    return glm::mat3{a, side, glm::cross(a, side)};
}

[[nodiscard]] bool flatPointWanted()
{
    if (vrActive() || !flatplay::active() || vr_flat_wuipoint.value == 0.f || !pm().hit.valid ||
        (pm().hit.source != Source::View && pm().hit.source != Source::Mock))
    {
        return false;
    }
    // A hand to point with: flathand's pick (flatPose), the other keeping what it holds.
    return true;
}

// The pointing hand's index finger as last drawn, in its hand's frame (the model's own: measured, not assumed), and how
// far off the way to the cursor it is.
void measureIndex(int h)
{
    glm::vec3 p[4], palm, pos, rot;
    if (!view::drawnFingerPoints(h, handrig::Index, p, palm) || !view::drawnHandPose(h, pos, rot) ||
        glm::distance(p[0], p[3]) < 0.5f)
    {
        return;
    }
    const glm::mat3 toLocal = glm::transpose(axesOf(rot));
    const glm::vec3 dir     = toLocal * glm::normalize(p[3] - p[0]);
    const glm::vec3 base    = toLocal * (p[0] - pos);
    const float     k       = fp.measured[h] ? 0.25f : 1.f;
    fp.indexDir[h]          = glm::normalize(fp.indexDir[h] + (dir - fp.indexDir[h]) * k);
    fp.indexBase[h] += (base - fp.indexBase[h]) * k;
    fp.measured[h]       = true;
    const glm::vec3 want = fp.cursor - p[0];
    if (glm::length(want) > 1e-3f)
    {
        fp.off = glm::degrees(za::acos(za::clamp(glm::dot(glm::normalize(p[3] - p[0]), glm::normalize(want)), -1.f, 1.f)));
    }
}

void testFrame();
void panelsTestFrame();
void headTestFrame();
void idleTestFrame();
void faceTestFrame();
void mapTestFrame();
void runPanelTestFrame();
void calRoomTestFrame();
void keysTestFrame();
void seatsTestFrame();

// The panel's face from its menu in the canvas (st.canvasClip), the pointers' arrows over it.
void drawFace(Panel& p, int i)
{
    const glm::ivec2 pixels = p.facePixels;
    const glm::vec4& at     = st.canvasClip;
    gfx::begin2D(p.face, pixels.x, pixels.y);
    const glm::vec4   white{1.f};
    const gfx::Vertex c[4]    = {{{-1.f, -1.f, 0.f}, {at.x, at.w}, white},
                                 {{1.f, -1.f, 0.f}, {at.z, at.w}, white},
                                 {{1.f, 1.f, 0.f}, {at.z, at.y}, white},
                                 {{-1.f, 1.f, 0.f}, {at.x, at.y}, white}};
    const gfx::Vertex quad[6] = {c[0], c[1], c[2], c[0], c[2], c[3]};
    gfx::draw(quad,
              glm::mat4{1.f},
              {.shade = gfx::Shade::Texture, .blend = gfx::Blend::Opaque, .depthTest = false, .depthWrite = false},
              st.canvas.tex);
    for (const Pointer& ptr : st.ptrs)
    {
        if (!ptr.hit.valid || ptr.hit.panel != i)
        {
            continue;
        }
        // The arrow where the pointer is (his mockup: the flat screen's cursor; in a headset under the laser's spot).
        const float W = static_cast<float>(pixels.x), H = static_cast<float>(pixels.y);
        flatholster::drawCursorArrow({ptr.hit.face.x * W, ptr.hit.face.y * H},
                                     za::max(W / za::max(p.view.z - p.view.x, 1.f) * 12.f, 8.f),
                                     [W, H](float x, float y)
        { return glm::vec3{x / W * 2.f - 1.f, 1.f - y / H * 2.f, 0.f}; },
                                     1.f);
    }
    gfx::end2D();
}

// The panel's menu drawn afresh into the canvas, and its face from it. False: nothing to show.
[[nodiscard]] bool drawMenu(Panel& p, int i, bool held, int canvasWide)
{
    st.canvasSerial++;
    float t[4]{}; // the menu's canvas transform as drawn: scale x, y, offset x, y (to the canvas's -1..1)
    if (p.bindScreen)
    {
        // (tutbinds: the binding screen, the pointer on it its mouse; its part shown what it drew)
        glm::vec2 at{-1000.f};
        bool      on = false;
        for (const Pointer& ptr : st.ptrs)
        {
            if (ptr.hit.valid && ptr.hit.panel == i)
            {
                at = ptr.hit.menu;
                on = true;
            }
        }
        float box[4]{};
        panel::drawIntoCanvas(st.canvas, canvasWide, canvasHeight, false, [&] {
            bindsetup::worldDraw(at.x, at.y, on, held, t, box);
        });
        p.view = {box[0], box[1], box[2], box[3]};
    }
    else
    {
        panel::drawIntoCanvas(st.canvas, canvasWide, canvasHeight, false, [&] { menu::worldDraw(i, p.page, t, held); });
    }
    if (!st.canvas.tex || t[0] == 0.f || t[1] == 0.f)
    {
        return false;
    }
    if (!p.bindScreen)
    {
        viewOf(p, za::fabs(t[1]) * static_cast<float>(canvasHeight) / (za::fabs(t[0]) * static_cast<float>(canvasWide)));
    }
    {
        const float box[4]{p.view.x, p.view.y, p.view.z, p.view.w};
        menu::worldView(i, box);
    }
    // The clip in the canvas (0..1, v up: menu y grows down).
    const float u0 = (p.view.x * t[0] + t[2] + 1.f) * 0.5f, u1 = (p.view.z * t[0] + t[2] + 1.f) * 0.5f;
    const float vTop = (p.view.y * t[1] + t[3] + 1.f) * 0.5f, vBottom = (p.view.w * t[1] + t[3] + 1.f) * 0.5f;
    const glm::ivec2 pixels{za::clamp(static_cast<int>((u1 - u0) * canvasWide + 0.5f), 8, canvasWide),
                            za::clamp(static_cast<int>(za::fabs(vTop - vBottom) * canvasHeight + 0.5f), 8, canvasHeight)};
    const bool resized = !p.face.tex || p.face.width != pixels.x || p.face.height != pixels.y;
    faceOfSize(p, pixels);
    if (!p.face.ensure(pixels.x, pixels.y, gfx::RenderTargetFormat{.mipmaps = true}, "world menu panel"))
    {
        return false;
    }
    if (resized)
    {
        za::SizeT       kept       = 0;
        int             count      = 0;
        const za::SizeT shownBytes = facesBytes(kept, count);
        st.facesPeak               = za::max(st.facesPeak, shownBytes + kept);
    }
    p.facePixels = pixels;
    size(p);
    st.canvasClip  = {u0, vTop, u1, vBottom};
    p.canvasSerial = st.canvasSerial;
    drawFace(p, i);
    p.drawn = true;
    return true;
}

[[nodiscard]] bool readFace(const Panel& p, za::Vector<za::U8>& out)
{
    out.resize(static_cast<za::SizeT>(p.face.width) * static_cast<za::SizeT>(p.face.height) * 4u);
    return qvk_read(p.face.image, 0, 0, {0, 0, p.face.width, p.face.height}, QVK_RGBA8, out.data());
}

void faceTestCompare(int canvasWide)
{
    for (int i = 0; i < static_cast<int>(st.panels.size()); i++)
    {
        Panel& p = st.panels[i];
        if (!(st.faceTest.want & (1u << i)) || !p.drawn || !p.face.tex)
        {
            continue;
        }
        bool held = false;
        for (const Pointer& ptr : st.ptrs)
        {
            held = held || (ptr.held && ptr.heldPanel == i);
        }
        const bool read = readFace(p, st.faceTest.face);
        // (At the clock of its last drawing: its selected row's arrow blinks, as of then until the next.)
        const double now = realtime;
        realtime         = p.drawnAt;
        const bool drawn = drawMenu(p, i, held, canvasWide);
        realtime         = now;
        const bool fresh = readFace(p, st.faceTest.fresh);
        int differ = !read || !drawn || !fresh || st.faceTest.face.size() != st.faceTest.fresh.size() ? 1000000 : 0;
        for (za::SizeT k = 0; differ < 1000000 && k < st.faceTest.face.size(); k++)
        {
            const int d = abs(static_cast<int>(st.faceTest.face[k]) - static_cast<int>(st.faceTest.fresh[k]));
            differ += d > 0 ? 1 : 0;
            st.faceTest.worst = za::max(st.faceTest.worst, d);
        }
        st.faceTest.compared++;
        st.faceTest.differ += differ;
        st.faceTest.differing += differ ? 1 : 0;
    }
    st.faceTest.want = 0;
}

} // namespace

namespace qvr::worldui
{

static spillpad::List& takeList()
{
    return spillpad::lists[CLAMP(0, CL_SeatIndex(), MAX_SPLITSEATS - 1)];
}

void tablets(const hands::State& s)
{
    auto& list = takeList();
    list.held = list.visible = 0;
    const auto previousMain  = list.pointer[HAND_MAIN];
    const auto previousOff   = list.pointer[HAND_OFF];
    for (auto& ptr : list.pointer)
    {
        ptr.entity = 0;
        ptr.target = -1;
    }
    if (!cl.worldmodel || q_strcasecmp(cl.mapname, "vrspillway"))
        return;

    struct Glass
    {
        int       num, station;
        glm::vec3 centre, normal, up;
    };
    Glass glass[spillpad::count]; // one pad at each station
    for (int num = 1; num < cl.num_entities && list.visible < spillpad::count; ++num)
    {
        const entity_t& e = cl_entities[num];
        if (!e.model || e.skinnum < 0 || e.skinnum >= spillpad::count || ZA_STRCMP(e.model->name, "progs/vr_spillpad.mdl"))
            continue;
        const glm::mat3 rot     = held::axesFromAngles(e.angles, false);
        const glm::vec3 origin  = geom::vec(e.origin);
        const glm::vec3 eye     = s.head - origin;
        const glm::vec3 normal  = glm::dot(eye, rot[2]) < 0.f ? -rot[2] : rot[2];
        const bool      carried = held::heldEntity(0) == num || held::heldEntity(1) == num;
        if (carried)
        {
            list.held = num;
            list.last = e.skinnum;
        }
        // Face the reader on a table, including tablets left upside down. A held one turns with the wrist.
        const bool flip       = !carried && (glm::abs(rot[1].z) > .5f ? rot[1].z < 0.f : glm::dot(eye, rot[1]) > 0.f);
        glass[list.visible++] = {num, e.skinnum, origin + .6f * normal, normal, flip ? -rot[1] : rot[1]};
    }
    for (int h = 0; h < 2; ++h)
    {
        auto& ptr = list.pointer[h];
        if (key_dest != key_game || held::heldEntity(h) || st.ptrs[h].held)
            continue;
        glm::vec3 o, d;
        if (!menuui::laserRay(s, h, o, d))
            continue;
        float nearest = 72.f;
        for (int i = 0; i < list.visible; ++i)
        {
            const Glass& g   = glass[i];
            const float  dot = glm::dot(d, g.normal);
            if (dot >= -.05f)
                continue;
            const float t = glm::dot(g.centre - o, g.normal) / dot;
            if (t < 0.f || t >= nearest)
                continue;
            const glm::vec3 point = o + t * d;
            const glm::vec3 delta = point - g.centre;
            const float     x     = glm::dot(delta, glm::cross(g.up, g.normal));
            const float     y     = glm::dot(delta, g.up);
            if (glm::abs(x) > 6.5f || glm::abs(y) > 4.35f || !clearLine(o, point))
                continue;
            nearest     = t;
            ptr.entity  = g.num;
            ptr.station = g.station;
            ptr.target  = spillpad::List::target(g.station, x, y);
            ptr.spot    = point;
            ptr.x       = x;
            ptr.y       = y;
        }
        const auto& previous = h == HAND_MAIN ? previousMain : previousOff;
        if (ptr.target >= 0 && (ptr.entity != previous.entity || ptr.target != previous.target))
            haptics::pulse(h, .01f, .12f, 200.f);
    }
    for (int i = 0; i < list.visible; ++i)
    {
        const Glass& g     = glass[i];
        const auto&  page  = spillpad::pages[g.station];
        int          focus = -1;
        for (const auto& ptr : list.pointer)
            if (ptr.entity == g.num && ptr.target >= 0)
                focus = ptr.target;
        char line[80];
        q_snprintf(line, sizeof(line), "%02d %-14s %02d/%02d", g.station + 1, page.title, list.checked(g.station), page.size());
        za::String text{line};
        for (int row = 0; row < spillpad::rows; ++row)
        {
            if (row < page.size())
                q_snprintf(line,
                           sizeof(line),
                           "\n\n\n%c%c%c %-20s",
                           focus == row ? '>' : '[',
                           list.done[g.station][row] ? 'X' : ' ',
                           focus == row ? '<' : ']',
                           page.items[row]);
            else
                q_snprintf(line, sizeof(line), "\n\n\n ");
            text += line;
        }
        text += list.checked(g.station) == page.size() ? "\n\n\n      TAKE COMPLETE     " : "\n\n\n    POINT + TRIGGER     ";
        const auto angles = hands::anglesFromVectors(-g.normal, g.up);
        text3d::queue(text, g.centre, angles, text3d::Align::Centre, .0625f, true);
        // Keep the aim point in scene captures that omit the eye's laser overlay.
        const glm::vec3 ink{1.f, .65f, .16f};
        for (const auto& ptr : list.pointer)
            if (ptr.entity == g.num)
                text3d::queue("+", ptr.spot + .10f * g.normal, angles, text3d::Align::Centre, .055f, false, &ink);
    }
}

bool pointing()
{
    // (the pointer is player 1's: another splitscreen player's crosshair and tips are not its)
    return CL_SeatIndex() == 0 && (st.ptrs[HAND_MAIN].hit.valid || st.ptrs[HAND_OFF].hit.valid);
}

bool showsPage(int page)
{
    if (page < 0 || !usable())
    {
        return false;
    }
    readMap();
    for (const Panel& p : st.panels)
    {
        if (p.page == page && shown(p))
        {
            return true;
        }
    }
    return false;
}

void frame(const hands::State& s)
{
    idleLast  = idleStats; // (vr_worldui_idle_test: the last whole frame's)
    idleStats = IdleStats{};
    if (!usable())
    {
        for (Pointer& ptr : st.ptrs)
        {
            ptr.hit  = {};
            ptr.held = false;
        }
        if (menu::worldCapture() >= 0) // gemrev3 1.2: no panels now (vr_worldui 0, the intermission, no map): a row
        {                              // waiting for a key stops waiting (else the next game key went to it)
            menu::worldCaptureCancel();
        }
        runPanelTestFrame(); // (its vr_worldui 0 step: the panels off)
        keysTestFrame();     // (likewise: its step 8)
        return;
    }
    readMap();
    const bool inGame = key_dest == key_game;
    // tutbinds: a keys panel's row waiting for a key stops waiting when the game loses the keys (the menu, the console)
    // or its panel is gone (not shown in this session now, or far behind: walked away from)
    if (const int waiting = menu::worldCapture(); waiting >= 0)
    {
        glm::vec3 eye, fwd;
        viewRay(eye, fwd);
        const bool gone = waiting >= static_cast<int>(st.panels.size()) || !shown(st.panels[waiting]) ||
                          glm::distance(eye, st.panels[waiting].origin) >
                              za::max(za::max(vr_worldui_reach.value, st.panels[waiting].reach), 64.f) * 3.f;
        // (gemrev3 2: the panel's own reach counted, as point() does: was vr_worldui_reach alone)
        if (!inGame || gone)
        {
            menu::worldCaptureCancel();
        }
    }
    for (const int hand : {HAND_MAIN, HAND_OFF})
    {
        Pointer& ptr = st.ptrs[hand];
        ptr.hit      = inGame ? (ptr.held ? heldPoint(s, hand) : point(s, hand)) : Hit{};
        if (takeList().pointer[hand].entity && !ptr.held && ptr.hit.source == Source::Hand)
            ptr.hit = {};
    }
    // Two hands on one panel (its menu has one mouse): the one holding a click keeps it, else the main hand.
    Pointer&       off  = st.ptrs[HAND_OFF];
    const Pointer& main = st.ptrs[HAND_MAIN];
    if (off.hit.valid && main.hit.valid && off.hit.panel == main.hit.panel && !(off.held && !main.held))
    {
        off.hit = {};
    }
    else if (off.hit.valid && main.hit.valid && off.hit.panel == main.hit.panel)
    {
        st.ptrs[HAND_MAIN].hit = {};
    }
    for (const int hand : {HAND_MAIN, HAND_OFF})
    {
        Pointer& ptr = st.ptrs[hand];
        if (ptr.held && !ptr.hit.valid)
        {
            press(ptr, false);
        }
        if (ptr.hit.valid && !st.panels[ptr.hit.panel].bindScreen) // (the binding screen's: its drawing reads it)
        {
            menu::worldMouse(ptr.hit.panel, st.panels[ptr.hit.panel].page, ptr.hit.menu.x, ptr.hit.menu.y, ptr.held);
        }
        ticks(ptr, hand);
    }

    // This test retires its temporary panel. Do that before queueImageBoard copies the image handle for both eyes.
    panelsTestFrame();
    const Eyes eyes = allEyes();
    for (Panel& p : st.panels)
    {
        if (!shown(p) || !p.drawn || !p.face.tex)
        {
            continue;
        }
        const float most = za::max(vr_worldui_draw_distance.value, 64.f) * 2.f;
        bool        near = false, seen = false;
        for (int e = 0; e < eyes.n && !seen; e++)
        {
            if (glm::distance(eyes.at[e], p.origin) < most)
            {
                near = true;
                seen = inView(p, eyes.at[e], eyes.fwd[e]);
            }
        }
        if (near)
        {
            if (!seen)
            {
                idleStats.culled++; // (idlecost: behind him, not queued)
                continue;
            }
            idleStats.queued++;
            idleStats.queued0 += &p == st.panels.data() ? 1 : 0;
            p.queuedFrame = host_framecount;
            // (A hair off the wall: its bezel's box goes behind the face.)
            text3d::queueImageBoard(p.face.tex,
                                    p.facePixels,
                                    p.origin + p.normal * (p.frame * 0.6f + 0.5f),
                                    p.right,
                                    p.up,
                                    {p.halfW, p.halfH},
                                    p.frame);
        }
    }
    testFrame();
    headTestFrame();
    idleTestFrame();
    faceTestFrame();
    mapTestFrame();
    runPanelTestFrame();
    calRoomTestFrame();
    keysTestFrame();
    seatsTestFrame();
}

void render()
{
    if (!usable() || key_dest != key_game || st.panels.empty())
    {
        return;
    }
    QVR_GPU_PROFILE("world menu panels");
    const Eyes eyes       = allEyes();
    const int  canvasWide = canvasWidth();
    // The panels a pointer is on first (a click shows in the next frame), then the others, one menu drawn a frame, in
    // turn (a setting changed under several: the others a frame later each). A first drawing never waits.
    const int count = static_cast<int>(st.panels.size());
    const int turn  = st.nextPanel;
    bool      spent = false;
    for (int k = 0; k < count * 2; k++)
    {
        const bool others  = k >= count;
        const int  i       = others ? (turn + k) % count : k;
        Panel&     p       = st.panels[i];
        bool       pointed = false;
        for (const Pointer& ptr : st.ptrs)
        {
            pointed = pointed || (ptr.hit.valid && ptr.hit.panel == i);
        }
        if (pointed == others)
        {
            continue;
        }
        if (!shown(p))
        {
            continue;
        }
        // Near and in view of any player (idlecost: else drawn afresh when it comes into view, a head's turn ahead: viewCone).
        bool sees[seat::maxSeats]{};
        bool inViewOfAny = false;
        for (int e = 0; e < eyes.n; e++)
        {
            sees[e]     = glm::distance(eyes.at[e], p.origin) <= za::max(vr_worldui_draw_distance.value, 64.f) &&
                          inView(p, eyes.at[e], eyes.fwd[e]);
            inViewOfAny = inViewOfAny || sees[e];
        }
        if (p.drawn && !inViewOfAny)
        {
            continue;
        }
        // Drawn again only when what it shows changed (brief worldui3: "redraw a panel only when something changed (its
        // page's values, hover, press)"), or now and then (vr_worldui_refresh: anything else its page shows), and not
        // through a wall (the first drawing aside: its size).
        bool      held  = false;
        unsigned  arrow = 0u;
        LookParts parts{cvar_changes,
                        (p.bindScreen ? bindsetup::worldLook() : menu::worldLook(i)) ^
                            (static_cast<unsigned>(canvasWide) << 20) ^ (vrActive() ? 0x5bd1e995u : 0u),
                        0u};
        for (const Pointer& ptr : st.ptrs)
        {
            held = held || (ptr.held && ptr.heldPanel == i);
            if (ptr.hit.valid && ptr.hit.panel == i)
            {
                const int at = static_cast<int>(ptr.hit.face.x * 512.f) * 4096 + static_cast<int>(ptr.hit.face.y * 512.f);
                arrow      = (arrow ^ static_cast<unsigned>(at + 1)) * 16777619u;
                parts.held = parts.held * 2u + (ptr.held ? 1u : 0u);
            }
        }
        // (The binding screen draws from the pointer's place itself.)
        const unsigned look = ((parts.settings * 2654435761u) ^ parts.menu ^ (p.bindScreen ? arrow : 0u)) * 16777619u ^
                              parts.held;
        const float    refresh = vr_worldui_refresh.value;
        const bool     stale   = refresh > 0.f && realtime - p.drawnAt >= static_cast<double>(refresh);
        const bool     changed = !p.drawn || look != p.look || stale;
        if (!changed && arrow == p.arrow)
        {
            continue;
        }
        const bool menuToo = changed || p.canvasSerial != st.canvasSerial; // (its menu is no longer the canvas's)
        if (menuToo && spent && p.drawn && others)
        {
            continue; // (its turn comes)
        }
        // (idlecost) A panel found hidden by a wall is not traced again every frame while nothing changed: only once
        // its look, the carved world or the eye (hiddenMoved) has. Splitscreen: hidden from every player who looks its way.
        const unsigned carve    = geomod::version();
        const unsigned seenLook = look ^ arrow;
        if (seenLook != p.hiddenLook || carve != p.hiddenCarve || vr_worldui_cull.value == 0.f)
        {
            p.hiddenEye = {farAway(), farAway(), farAway(), farAway()};
        }
        const int tracesWere = idleStats.traces;
        bool      hidden     = p.drawn;
        for (int e = 0; e < eyes.n && hidden; e++)
        {
            glm::vec3& hiddenFrom = p.hiddenEye[eyes.seat[e]];
            if (!sees[e] || glm::distance(eyes.at[e], hiddenFrom) < hiddenMoved)
            {
                continue;
            }
            hidden     = !seenFrom(p, eyes.at[e]);
            hiddenFrom = hidden ? eyes.at[e] : farAway();
        }
        idleStats.traces0 += i == 0 ? idleStats.traces - tracesWere : 0;
        if (hidden)
        {
            p.hiddenCarve = carve;
            p.hiddenLook  = seenLook;
            continue;
        }
        const double began = profile::nowSeconds();
        p.hiddenEye        = {farAway(), farAway(), farAway(), farAway()};
        p.arrow            = arrow;
        if (!menuToo)
        {
            drawFace(p, i);
            p.arrows++;
            p.arrowsCounted++;
            p.arrowMs += (profile::nowSeconds() - began) * 1000.0;
            continue;
        }
        const RedrawReason reason = !p.drawn                                 ? RedrawReason::First
                                    : parts.settings != p.lookParts.settings ? RedrawReason::Settings
                                    : parts.menu != p.lookParts.menu         ? RedrawReason::Menu
                                    : parts.held != p.lookParts.held         ? RedrawReason::Held
                                    : look != p.look ? (p.bindScreen ? RedrawReason::Pointer : RedrawReason::Menu)
                                    : stale          ? RedrawReason::Timer
                                                     : RedrawReason::Pointer;
        if (!drawMenu(p, i, held, canvasWide))
        {
            p.drawn = false;
            continue;
        }

        p.redrawsBy[static_cast<int>(reason)]++;
        p.lookParts = parts;
        p.look      = look;
        p.drawnAt   = realtime;
        p.redraws++;
        spent        = true;
        st.nextPanel = others ? (i + 1) % count : st.nextPanel;
        idleStats.redrawn++;
        idleStats.redrawn0 += i == 0 ? 1 : 0;
        const double ms = (profile::nowSeconds() - began) * 1000.0;
        p.redrawMs += ms;
        p.redrawWorstMs = za::max(p.redrawWorstMs, ms);
    }
    if (st.faceTest.want)
    {
        faceTestCompare(canvasWide);
    }
}

void drawInEye(const hands::State& s)
{
    for (const int hand : {HAND_MAIN, HAND_OFF})
    {
        const Pointer& ptr = st.ptrs[hand];
        glm::vec3      o, d;
        const auto&    pad = takeList().pointer[hand];
        if (pad.entity && menuui::laserRay(s, hand, o, d))
            menuui::drawLaser(o, pad.spot, true, pad.pressed, .38f);
        else if (ptr.hit.valid && ptr.hit.source == Source::Hand && menuui::laserRay(s, hand, o, d))
        {
            menuui::drawLaser(o, ptr.hit.point, true, ptr.held, 1.f);
        }
    }
}

bool button(int hand, posing::Button b, bool down)
{
    if (b != posing::Button::Trigger || (hand != HAND_MAIN && hand != HAND_OFF))
    {
        return false;
    }
    auto& pad = takeList().pointer[hand];
    if (!down && pad.pressed)
    {
        pad.pressed = false;
        return true;
    }
    if (down && pad.entity && key_dest == key_game && cl.worldmodel && !q_strcasecmp(cl.mapname, "vrspillway"))
    {
        if (!pad.pressed && pad.target >= 0)
        {
            const bool changed = takeList().select(pad.station, pad.target);
            haptics::pulse(hand, .035f, changed ? .45f : .18f, 160.f);
            S_LocalSound(!changed                      ? "vr/worldui_deny.wav"
                         : pad.target < spillpad::rows ? "vr/worldui_select.wav"
                                                       : "vr/worldui_adjust.wav");
        }
        pad.pressed = true;
        return true;
    }
    Pointer& ptr = st.ptrs[hand];
    if (!down)
    {
        if (ptr.held && ptr.heldSource != Source::View)
        {
            press(ptr, false);
            return true;
        }
        return false;
    }
    if (!ptr.held && ptr.hit.valid && (ptr.hit.source == Source::Hand || ptr.hit.source == Source::Mock))
    {
        press(ptr, true);
        return true;
    }
    return false;
}

// Seats 2-4 only look at the map's panels: one firing with the middle of his view on one is told, in his own tile,
// which button opens his own settings (his menu: vr_seatmenu.cpp). Not with scr_splitmenu 1: the menu is then
// everyone's, with player 1's settings in it.
static void seatHint()
{
    constexpr double wait    = 20.0; // seconds before the same player is told again
    constexpr float  shows   = 4.f;
    const int        s       = CL_SeatIndex();
    bool             playing = false;
    seat::withLocalSeat(s,
                        [&](const SeatCtx& ctx)
    {
        const client_state_t& c = ctx.client();
        playing                 = !c.paused && !c.intermission && c.stats[STAT_HEALTH] > 0;
    });
    if (s >= seat::maxSeats || realtime < st.hintNext[s] || key_dest != key_game || !VR_SeatMenusOn() ||
        !VR_MenuSeatMay() || !playing || SCR_CenterPrintShowing())
    {
        return;
    }
    glm::vec3 o, d;
    viewRay(o, d);
    if (!nearest(o, d, Source::View, HAND_MAIN).valid)
    {
        return;
    }
    SCR_CenterPrintFor(va("Press %s for your own settings", bindsetup::menuButtonName()), shows);
    st.hintNext[s] = realtime + wait;
    st.hints[s]++;
}

bool attack(bool down)
{
    if (CL_SeatIndex() != 0)
    {
        if (down)
        {
            seatHint();
        }
        return false; // (the pointer is player 1's: another splitscreen player's fire is his shot)
    }
    Pointer& ptr = pm();
    if (!down)
    {
        if (ptr.held && (ptr.heldSource == Source::View || ptr.heldSource == Source::Mock))
        {
            fp.clickEnd = cl.time;
            press(ptr, false);
            return true;
        }
        return false;
    }
    if (!ptr.held && ptr.hit.valid && (ptr.hit.source == Source::View || ptr.hit.source == Source::Mock) &&
        key_dest == key_game)
    {
        press(ptr, true);
        fp.clickAt  = cl.time; // (the pointing hand's poke: flatPose)
        fp.clickEnd = 1e9;
        return true;
    }
    return false;
}

bool wheel(int key, bool down)
{
    const Pointer& ptr = pm();
    if ((key != K_MWHEELUP && key != K_MWHEELDOWN) || key_dest != key_game || !ptr.hit.valid ||
        (ptr.hit.source != Source::View && ptr.hit.source != Source::Mock))
    {
        return false;
    }
    if (down)
    {
        (void)scrollPanel(ptr, key == K_MWHEELDOWN ? 1 : -1);
    }
    return true; // (pointing at a panel: the wheel is its, not the weapons')
}

bool stick(int hand, float y)
{
    if (hand != HAND_MAIN && hand != HAND_OFF)
    {
        return false;
    }
    Pointer&        ptr      = st.ptrs[hand];
    constexpr float deadzone = 0.3f;
    if (!ptr.hit.valid || ptr.hit.source != Source::Hand || !scrolls(ptr))
    {
        return false;
    }
    if (za::fabs(y) < deadzone)
    {
        ptr.stickNext = 0.0;
        return false;
    }
    // A row at once, then one every 0.15 s while it is held (stick up: up the page).
    if (realtime >= ptr.stickNext)
    {
        if (scrollPanel(ptr, y > 0.f ? -1 : 1))
        {
            tick(ptr, hand);
        }
        ptr.stickNext = realtime + (ptr.stickNext == 0.0 ? 0.35 : 0.15);
    }
    return true;
}

float flatPointShare(int hand)
{
    return CL_SeatIndex() == 0 && hand >= 0 && hand == fp.hand && !vrActive() && flatplay::active()
               ? geom::smooth01(fp.share)
               : 0.f;
}

void flatPose(hands::State& s, const glm::vec3& aim)
{
    // The pose is player 1's, as the pointer is: every splitscreen seat poses its hands through here, and player 2's
    // took it too (and moved its easing on twice a frame).
    if (CL_SeatIndex() != 0)
    {
        return;
    }
    const double dt = fp.last >= 0.0 ? za::clamp(cl.time - fp.last, 0.0, 0.1) : 0.0;
    fp.last         = cl.time;
    // (btnhand5: aiming down the sights or zooming, the hand goes back onto the weapon: flathand::aimTakesBack.)
    bool want = flatPointWanted() && !flathand::aimTakesBack();
    // The pointing hand: the main one free, else the off one, else a two-handed grip's (it lets go); kept while the
    // pose is on (a hand taken from it eases out first, then the other eases in).
    const flathand::Rules rules{.offHand = vr_flat_wuipoint_off.value != 0.f, .twoHand = vr_flat_wuipoint_2h.value != 0.f};
    const flathand::Pick pick = flathand::available(flathand::User::Panel, rules, fp.share > 0.f ? fp.hand : -1);
    want                      = want && pick.hand >= 0 && (fp.share <= 0.f || fp.hand < 0 || pick.hand == fp.hand);
    if (want && (fp.share <= 0.f || fp.hand < 0))
    {
        fp.hand = pick.hand;
        fp.why  = pick.why;
    }
    if (want)
    {
        fp.cursor = pm().hit.point;
    }
    // (flathandpress2: going back onto a two-handed grip, the pose held while the grip takes the hand under it, then
    // the hand straight from the pointing pose to the grip: flathand::gripTakesBack.)
    const float time      = za::clamp(vr_flat_wuipoint_time.value, 0.02f, 2.f);
    const bool  returning = !want && fp.share > 0.f && fp.hand >= 0;
    if (!(returning && flathand::gripTakesBack(fp.hand, fp.wanted)))
    {
        fp.share = za::clamp(fp.share + (want ? 1.f : -1.f) * static_cast<float>(dt) / time, 0.f, 1.f);
    }
    fp.wanted = want;
    if (fp.share <= 0.f && !want)
    {
        fp.hand = -1;
        fp.why  = flathand::Why::None;
    }
    if (vrActive() || !flatplay::active())
    {
        fp.share = 0.f;
        fp.hand  = -1;
    }
    flathand::hold(flathand::User::Panel, fp.hand, !want);
    fp.off        = -1.f;
    const float k = geom::smooth01(fp.share);
    if (k <= 0.f || fp.hand < 0)
    {
        return;
    }
    // The frame the flat hands are placed in (the view's yaw and roll, its pitch held to vr_flat_pose_pitch).
    const float posePitch = za::clamp(vr_flat_pose_pitch.value, 0.f, 90.f);
    glm::vec3   fwd, right, up;
    hands::angleVectors(glm::vec3{za::clamp(aim.x, -posePitch, posePitch), aim.y, aim.z}, fwd, right, up);
    const float     span  = flatplay::armReach();
    const glm::vec3 nudge = flatplay::eyeNudge(aim);
    const glm::vec3 worldUp{0.f, 0.f, 1.f};

    // The other hand at his side (only when it is empty too: otherwise it keeps what it holds and its normal pose):
    // placed off its shoulder, turned from level (its fingers down, turned and rolled in).
    fp.restDrop = 0.f;
    if (const int rest = 1 - fp.hand; flathand::free(rest) && !flathand::busy(rest))
    {
        const int       h        = rest;
        const float     side     = h == HAND_OFF ? -1.f : 1.f;
        const glm::vec3 shoulder = flatplay::shoulderOf(s, h) + nudge;
        const glm::vec3 pos      = shoulder + (fwd * flatplay::poseNum(vr_flat_wuipoint_rest_fwd) +
                                               right * (side * flatplay::poseNum(vr_flat_wuipoint_rest_out)) -
                                               up * flatplay::poseNum(vr_flat_wuipoint_rest_down)) *
                                                  span;
        const glm::vec3 rot{za::clamp(vr_flat_wuipoint_rest_pitch.value, -90.f, 90.f),
                            aim.y + side * za::clamp(vr_flat_wuipoint_rest_yaw.value, -90.f, 90.f),
                            side * za::clamp(vr_flat_wuipoint_rest_roll.value, -180.f, 180.f)};
        flatfgrab::blendHand(s, h, pos, axesOf(rot), k);
        fp.restDrop = glm::dot(shoulder - s.pos[h], worldUp);
    }

    // The pointing hand: off its shoulder, turned so its index finger (as its model has it: measureIndex) lies on the
    // line from its knuckle to the cursor, the palm down, rolled in by vr_flat_wuipoint_roll (mirrored for the left).
    const int             h    = fp.hand;
    const float           side = h == HAND_OFF ? -1.f : 1.f;
    const glm::vec3       pos  = flatplay::shoulderOf(s, h) + nudge +
                                 (fwd * flatplay::poseNum(vr_flat_wuipoint_fwd) +
                                  right * (side * flatplay::poseNum(vr_flat_wuipoint_out)) -
                                  up * flatplay::poseNum(vr_flat_wuipoint_down)) *
                                     span;
    const grip::HandFrame hf   = grip::handFrame(h, h == HAND_OFF, true);
    const glm::vec3 palmLocal  = glm::length(hf.palmNormal) > 1e-3f ? glm::normalize(hf.palmNormal)
                                                                    : glm::vec3{0.f, h == HAND_OFF ? -1.f : 1.f, 0.f};
    glm::vec3       indexLocal = fp.indexDir[h];
    if (!fp.measured[h])
    {
        indexLocal = glm::normalize(glm::vec3{1.f, 0.f, 0.f} - palmLocal * palmLocal.x);
    }
    const glm::mat3 local = frameAlong(indexLocal, palmLocal, glm::vec3{0.f, 0.f, 1.f});
    const float     yaw   = glm::radians(-side * za::clamp(vr_flat_wuipoint_yaw.value, -45.f, 45.f));
    const float     pitch = glm::radians(-za::clamp(vr_flat_wuipoint_pitch.value, -45.f, 45.f));
    const float     roll  = glm::radians(side * za::clamp(vr_flat_wuipoint_roll.value, -180.f, 180.f));
    glm::mat3       axes  = axesOf(aim);
    glm::vec3       from  = pos;
    for (int pass = 0; pass < 2; pass++) // (the knuckle is off the hand's place: aimed again from where it lands)
    {
        glm::vec3 dir            = fp.cursor - from;
        dir                      = glm::length(dir) > 1e-3f ? glm::normalize(dir) : fwd;
        dir                      = glm::angleAxis(yaw, worldUp) * dir;
        glm::vec3 across         = glm::cross(dir, worldUp);
        across                   = glm::length(across) > 1e-3f ? glm::normalize(across) : right;
        dir                      = glm::normalize(glm::angleAxis(pitch, across) * dir);
        const glm::vec3 palmDown = -worldUp - dir * glm::dot(dir, -worldUp);
        const glm::vec3 palm = glm::angleAxis(roll, dir) * (glm::length(palmDown) > 1e-3f ? glm::normalize(palmDown) : -up);
        axes = frameAlong(dir, palm, -up) * glm::transpose(local);
        from = pos + axes * fp.indexBase[h];
    }
    // The click's poke (his words 2026-12-01, words_1201f: "a 'click motion' towards the center of the screen on a rising
    // edge of the attack button press"): out towards the cursor quickly (the first 40% of vr_flat_wuipoint_click_time),
    // back more slowly, vr_flat_wuipoint_click_reach units at its most; the finger keeps its aim.
    const float clickTime = za::clamp(vr_flat_wuipoint_click_time.value, 0.04f, 2.f);
    // Eased (smootherstep) out over the first 40% of the time, held at full reach while attack is down and for
    // vr_flat_wuipoint_click_hold after (at least as long as the way out took), eased back over the other 60%.
    const double inEnd   = fp.clickAt + 0.4 * clickTime;
    const double holdEnd = za::max(inEnd, fp.clickEnd) +
                           static_cast<double>(za::clamp(vr_flat_wuipoint_click_hold.value, 0.f, 2.f));
    const auto   ease    = [](float x)
    {
        x = za::clamp(x, 0.f, 1.f);
        return x * x * x * (x * (x * 6.f - 15.f) + 10.f);
    };
    float poke = 0.f;
    if (cl.time >= fp.clickAt)
    {
        poke = cl.time < inEnd
                   ? ease(static_cast<float>((cl.time - fp.clickAt) / (0.4 * clickTime)))
                   : (cl.time <= holdEnd ? 1.f : 1.f - ease(static_cast<float>((cl.time - holdEnd) / (0.6 * clickTime))));
    }
    glm::vec3 toCursor = fp.cursor - pos;
    toCursor           = glm::length(toCursor) > 1e-3f ? glm::normalize(toCursor) : fwd;
    fp.clickPush       = poke * za::clamp(vr_flat_wuipoint_click_reach.value, 0.f, 32.f) * k;
    fp.clickMost       = za::max(fp.clickMost, fp.clickPush);
    // The click's target pose, tweakable: a move (view forward, right, up) and a turn (pitch, yaw, roll) at full poke.
    const glm::vec3 shift = fwd * flatplay::poseNum(vr_flat_wuipoint_click_fwd) +
                            right * flatplay::poseNum(vr_flat_wuipoint_click_right) +
                            up * flatplay::poseNum(vr_flat_wuipoint_click_up);
    const float     kp    = poke * k;
    const glm::mat3 turn  = glm::mat3_cast(
        glm::angleAxis(glm::radians(-za::clamp(vr_flat_wuipoint_click_yaw.value, -90.f, 90.f)) * kp, worldUp) *
        glm::angleAxis(glm::radians(-za::clamp(vr_flat_wuipoint_click_pitch.value, -90.f, 90.f)) * kp, right) *
        glm::angleAxis(glm::radians(za::clamp(vr_flat_wuipoint_click_roll.value, -180.f, 180.f)) * kp, fwd));
    flatfgrab::blendHand(s, h, pos + toCursor * fp.clickPush + shift * kp, turn * axes, k);
    if (k >= 0.999f)
    {
        measureIndex(h);
    }
}

} // namespace qvr::worldui

extern "C" int VR_WorldUiKey(int key, int down)
{
    return worldui::wheel(key, down != 0) ? 1 : 0;
}

extern "C" int VR_WorldUiCapture(int key)
{
    if (menu::worldCapture() < 0)
    {
        return 0;
    }
    menu::worldCaptureKey(key);
    return 1;
}

extern "C" int VR_WorldUiWaiting()
{
    return menu::worldCapture() >= 0 ? 1 : 0;
}

extern "C" int VR_WorldUiAttack(int down)
{
    return worldui::attack(down != 0) ? 1 : 0;
}

namespace
{

void dump_f()
{
    readMap();
    Con_Printf("WORLDUI panels %d pointing %d panel %d source %d held %d clicks %d\n",
               static_cast<int>(st.panels.size()),
               pm().hit.valid ? 1 : 0,
               pm().hit.panel,
               static_cast<int>(pm().hit.source),
               pm().held ? 1 : 0,
               st.clicks);
    for (int i = 0; i < static_cast<int>(st.panels.size()); i++)
    {
        const Panel& p = st.panels[i];
        Con_Printf("WORLDUI %d page \"%s\" (%d) at %.0f %.0f %.0f facing %.2f %.2f clip %g %g %g %g size %.1f x %.1f image %d x %d drawn %d\n",
                   i,
                   p.pageName.cStr(),
                   p.page,
                   p.origin.x,
                   p.origin.y,
                   p.origin.z,
                   p.normal.x,
                   p.normal.y,
                   p.view.x,
                   p.view.y,
                   p.view.z,
                   p.view.w,
                   p.halfW * 2.f,
                   p.halfH * 2.f,
                   p.facePixels.x,
                   p.facePixels.y,
                   p.drawn ? 1 : 0);
    }
    {
        constexpr double mb    = 1024.0 * 1024.0;
        za::SizeT        kept  = 0;
        int              count = 0;
        const za::SizeT  now   = facesBytes(kept, count);
        Con_Printf("WORLDUI memory: images %.2f MB, %d other sizes kept %.2f MB, most at once %.2f MB (canvas %d x %d)\n",
                   static_cast<double>(now) / mb,
                   count,
                   static_cast<double>(kept) / mb,
                   static_cast<double>(st.facesPeak) / mb,
                   st.canvas.width,
                   st.canvas.height);
    }
    if (pm().hit.valid)
    {
        cvar_t*     setting = nullptr;
        const char* row     = menu::worldRow(pm().hit.panel, setting);
        Con_Printf("WORLDUI cursor menu %.1f %.1f face %.2f %.2f row \"%s\" %s %s\n",
                   pm().hit.menu.x,
                   pm().hit.menu.y,
                   pm().hit.face.x,
                   pm().hit.face.y,
                   row,
                   setting ? setting->name : "-",
                   setting ? setting->string : "");
    }
}

// vr_worldui_redraws [reset]: how often each of the map's panels was drawn afresh, why, and what it took the main thread.
void redraws_f()
{
    for (int i = 0; i < static_cast<int>(st.panels.size()); i++)
    {
        Panel& p = st.panels[i];
        if (Cmd_Argc() >= 2 && !q_strcasecmp(Cmd_Argv(1), "reset"))
        {
            p.redrawsBy = {};
            p.redrawMs = p.redrawWorstMs = p.arrowMs = 0.0;
            p.arrowsCounted                          = 0;
            continue;
        }
        int total = 0;
        Con_Printf("WORLDUI_REDRAWS %d \"%s\":", i, p.pageName.cStr());
        for (int r = 0; r < static_cast<int>(RedrawReason::Count); r++)
        {
            Con_Printf(" %s %d", redrawReasonNames[r], p.redrawsBy[r]);
            total += p.redrawsBy[r];
        }
        Con_Printf("; %d in all, mean %.2f ms, worst %.2f ms; the arrow alone %d, mean %.2f ms\n",
                   total,
                   total ? p.redrawMs / total : 0.0,
                   p.redrawWorstMs,
                   p.arrowsCounted,
                   p.arrowsCounted ? p.arrowMs / p.arrowsCounted : 0.0);
    }
}

// vr_worldui_point <panel> <across> <down> | <panel> <across> row <label> | scroll <rows> (the wheel there) | off: a
// mock pointer on panel n (from 0) at that spot of its face (0..1 each), whatever the view or the hands (tests; the
// attack button and either trigger click there). The row form: down on the middle of the row so labelled, wherever the
// page lays it out (swimpanel: a fixed spot went stale when the panel's layout changed, and landed on its page name).
void point_f()
{
    if (Cmd_Argc() >= 2 && !q_strcasecmp(Cmd_Argv(1), "off"))
    {
        st.mock[HAND_MAIN].on = false;
        return;
    }
    if (Cmd_Argc() >= 3 && !q_strcasecmp(Cmd_Argv(1), "scroll"))
    {
        (void)scrollPanel(pm(), atoi(Cmd_Argv(2)));
        return;
    }
    if (Cmd_Argc() < 4 || (!q_strcasecmp(Cmd_Argv(3), "row") && Cmd_Argc() < 5))
    {
        Con_Printf(
            "vr_worldui_point <panel> <across 0..1> <down 0..1> | <panel> <across> row <label> | scroll <rows> | off\n");
        return;
    }
    const bool byRow = !q_strcasecmp(Cmd_Argv(3), "row");
    st.mock[HAND_MAIN] = {true,
                          atoi(Cmd_Argv(1)),
                          {static_cast<float>(atof(Cmd_Argv(2))), byRow ? 0.5f : static_cast<float>(atof(Cmd_Argv(3)))}};
    if (!byRow)
    {
        return;
    }
    char label[128] = "";
    for (int i = 4; i < Cmd_Argc(); i++)
    {
        if (i > 4)
        {
            q_strlcat(label, " ", sizeof(label));
        }
        q_strlcat(label, Cmd_Argv(i), sizeof(label));
    }
    MockPointer& mock = st.mock[HAND_MAIN];
    mock.row          = za::String{label};
    if (mock.panel < 0 || mock.panel >= static_cast<int>(st.panels.size()) || !mockRowFace(mock, mock.face.y))
    {
        Con_Printf("vr_worldui_point: panel %d shows no row \"%s\" now\n", mock.panel, label);
        return;
    }
    Con_Printf("vr_worldui_point: panel %d row \"%s\" at %.2f %.2f\n", mock.panel, label, mock.face.x, mock.face.y);
}

// vr_worldui_add [page] [width] [x0 y0 x1 y1]: a menu panel (Locomotion by default; the clip as the entity's) in front
// of you, 48 units off, facing you, for this map (a debug aid: Debug > Tools).
void add_f()
{
    readMap();
    if (!usable() || static_cast<int>(st.panels.size()) >= maxPanels)
    {
        Con_Printf("vr_worldui_add: not in a map, or %d panels already\n", maxPanels);
        return;
    }
    Panel p;
    p.pageName = za::String{Cmd_Argc() >= 2 ? Cmd_Argv(1) : "Locomotion"};
    p.width    = Cmd_Argc() >= 3 ? za::clamp(static_cast<float>(atof(Cmd_Argv(2))), 4.f, 1024.f) : 64.f;
    if (Cmd_Argc() >= 7)
    {
        const glm::vec4 c{atof(Cmd_Argv(3)), atof(Cmd_Argv(4)), atof(Cmd_Argv(5)), atof(Cmd_Argv(6))};
        if (c.z > c.x && c.w > c.y)
        {
            p.clip = p.view = c;
            p.fit           = false;
        }
    }
    glm::vec3 o, d;
    viewRay(o, d);
    d.z      = 0.f;
    d        = glm::length(d) > 1e-3f ? glm::normalize(d) : glm::vec3{1.f, 0.f, 0.f};
    p.origin = o + d * 48.f;
    worlduiPlace(p, glm::degrees(za::atan2(-d.y, -d.x)));
    resolve(p);
    st.panels.pushBack(static_cast<Panel&&>(p));
    Con_Printf("vr_worldui_add: panel %d, page \"%s\"\n",
               static_cast<int>(st.panels.size()) - 1,
               st.panels.back().pageName.cStr());
}

// The world UI tests' panel 0: vrtutorial's settings room had a clipped Locomotion panel on its south wall, the map's
// first; the author had it taken out of the map (2026-11-30: "get rid of the temporary panel"), so the tests put the
// same panel back there for themselves (vrtutorial_gen.py's WORLDUI_*: page, clip, width, height; added, so a
// reading of the map drops it). Only in vrtutorial, and only when panel 0 is not a Locomotion panel already (an
// older vrtutorial.bsp has it, or a test run before put it there).
void testPanel()
{
    readMap();
    if (!usable() || !q_strcasestr(cl.worldmodel->name, "vrtutorial") || static_cast<int>(st.panels.size()) >= maxPanels)
    {
        return;
    }
    if (!st.panels.empty() && !q_strcasecmp(st.panels[0].pageName.cStr(), "Locomotion"))
    {
        return;
    }
    Panel p;
    p.pageName = za::String{"Locomotion"};
    p.clip = p.view = glm::vec4{-40.f, -44.f, 350.f, 46.f};
    p.fit           = false;
    p.width         = 96.f;
    p.origin        = glm::vec3{1776.f, 385.f, 60.f};
    worlduiPlace(p, 90.f);
    resolve(p);
    st.panels.insert(st.panels.begin(), static_cast<Panel&&>(p));
}

// vr_worldui_test: panel 0 (testPanel: vrtutorial's): read, drawn; a row found by the mock pointer down its face;
// +attack there is the menu's click (the row's setting changed, the attack not pressed in the game) and -attack its
// end; off the panel +attack is the game's. On a flat screen, the view's middle on it from in front (setpos) points at
// it. Ends "worldui_test: N passed, M failed" (a step waits at most 200 frames: FAIL "timed out").
void worlduiTest_f()
{
    testPanel();
    st.test             = WorlduiTest{};
    st.test.step        = 0;
    st.test.wasDropdown = vr_menu_dropdown.value;
    Cvar_SetValueQuick(&vr_menu_dropdown, 0.f); // (a click steps a choice: vr_worldui_panels_test tries the drop-downs)
    st.mock[HAND_MAIN].on = false;
    Con_Printf("worldui_test: started\n");
}

constexpr int testGiveUp = 200;

// The view turned (as the mouse turns it: cl.viewangles) so its middle is on panel 0 at `across`, `down` of its face.
float acrossAt(int panel, float menuX)
{
    const Panel& p = st.panels[panel];
    return (menuX - p.view.x) / za::max(p.view.z - p.view.x, 1.f);
}

void aimView(float across, float down)
{
    if (st.panels.empty())
    {
        return;
    }
    const Panel& p = st.panels[0];
    const glm::vec3 spot = p.origin + p.right * ((across - 0.5f) * 2.f * p.halfW) + p.up * ((0.5f - down) * 2.f * p.halfH);
    const glm::vec3 d    = spot - glm::vec3{r_refdef.vieworg[0], r_refdef.vieworg[1], r_refdef.vieworg[2]};
    cl.viewangles[PITCH] = -glm::degrees(za::atan2(d.z, glm::length(glm::vec2{d.x, d.y})));
    cl.viewangles[YAW]   = glm::degrees(za::atan2(d.y, d.x));
}

void testEnd()
{
    WorlduiTest& t        = st.test;
    st.mock[HAND_MAIN].on = false;
    if (t.setting)
    {
        Cvar_Set(t.setting->name, t.was.cStr());
    }
    t.step = -1;
    Cvar_SetValueQuick(&vr_menu_dropdown, t.wasDropdown);
    t.tally.verdict("worldui_test");
}

void testFrame()
{
    WorlduiTest& t = st.test;
    if (t.step < 0)
    {
        return;
    }
    constexpr const char* name = "worldui_test";
    if (++t.frames > testGiveUp)
    {
        t.tally.check(false, name, va("step %d: timed out", t.step));
        testEnd();
        return;
    }
    const auto next = []
    {
        st.test.step++;
        st.test.frames  = 0;
        st.test.settled = 0;
    };
    seatinput_t* const in = CL_SeatInput();
    switch (t.step)
    {
        case 0:
        {
            const bool any = !st.panels.empty();
            t.tally.check(any && st.panels[0].page >= 0,
                          name,
                          va("the map's panel read: %d panel(s), the first's page \"%s\" found",
                             static_cast<int>(st.panels.size()),
                             any ? st.panels[0].pageName.cStr() : ""));
            if (!any || st.panels[0].page < 0)
            {
                testEnd();
                return;
            }
            // Nothing pointed at (the mock off; the test begins away from it): +attack is the game's.
            if (!pm().hit.valid)
            {
                const bool taken = worldui::attack(true);
                t.tally.check(!taken, name, "pointing at no panel: the attack button is the game's");
            }
            next();
            return;
        }
        case 1:
            if (st.panels[0].drawn && st.panels[0].face.tex)
            {
                t.tally.check(true,
                              name,
                              va("drawn: its image %d x %d, %.0f x %.0f units",
                                 st.panels[0].facePixels.x,
                                 st.panels[0].facePixels.y,
                                 st.panels[0].halfW * 2.f,
                                 st.panels[0].halfH * 2.f));
                // A world panel never shows the menu's "Advanced" footer (Reset This Page, Menu Detail; wuicrisp, his
                // note 2026-12-05), on any page; the menu keeps it on the same page.
                const int cal   = menu::pageByTitle("Calibration Settings");
                const int world = menu::footerRowsShown(menu::worldSlot(0), cal);
                const int flat  = menu::footerRowsShown(0, cal);
                t.tally.check(cal >= 0 && world == 0 && flat > 0,
                              name,
                              va("the menu's Advanced footer: %d row(s) on a world panel, %d in the menu", world, flat));
                t.scanV = 0.04f;
                st.mock[HAND_MAIN] = {true, 0, {0.67f, t.scanV}}; // (over the rows' widgets: a click there changes a setting)
                next();
            }
            return;
        case 2:
        {
            // Down the face a step a frame (the mouse moved there this frame) to a row with a setting.
            cvar_t*     setting = nullptr;
            const char* row     = pm().hit.valid ? menu::worldRow(pm().hit.panel, setting) : "";
            if (pm().hit.valid && setting && row[0] && setting != t.tried)
            {
                t.setting = setting;
                t.tried   = setting;
                t.was     = za::String{setting->string};
                Con_Printf("worldui_test: row \"%s\" (%s %s) at %.2f down\n", row, setting->name, setting->string, t.scanV);
                t.soundsAtClick = menuui::worldSoundsPlayed();
                Cmd_ExecuteString("+attack", src_command);
                next();
                return;
            }
            t.scanV += 0.04f;
            if (t.scanV > 0.97f)
            {
                t.tally.check(false, name, "a row with a setting under the pointer somewhere down the face");
                testEnd();
                return;
            }
            st.mock[HAND_MAIN].face.y = t.scanV;
            return;
        }
        case 3:
        {
            t.changed = ZA_STRCMP(t.setting->string, t.was.cStr()) != 0;
            Con_Printf("worldui_test: +attack: %s %s -> %s\n", t.setting->name, t.was.cStr(), t.setting->string);
            if (t.changed || !t.suppressChecked)
            {
                t.tally.check(pm().held && (in->attack.state & 1) == 0,
                              name,
                              "+attack on it: the attack not pressed in the game (the menu's click held instead)");
                t.suppressChecked = true;
            }
            Cmd_ExecuteString("-attack", src_command);
            next();
            return;
        }
        case 4:
            if (!t.changed)
            {
                // (A row a click leaves as it was: a drop-down's, a label: the next one down.)
                t.tally.check(!pm().held, name, "-attack: the click let go");
                Cvar_Set(t.setting->name, t.was.cStr());
                t.setting = nullptr;
                t.scanV += 0.04f;
                if (t.scanV > 0.97f)
                {
                    t.tally.check(false, name, "a row a click changes, somewhere down the face");
                    testEnd();
                    return;
                }
                st.mock[HAND_MAIN].face.y = t.scanV;
                t.step                    = 2;
                t.frames                  = 0;
                return;
            }
            t.tally.check(true, name, va("the click changed %s: %s -> %s", t.setting->name, t.was.cStr(), t.setting->string));
            t.tally.check(!pm().held && (in->attack.state & 1) == 0, name, "-attack: the click let go");
            {
                // (menupause) The click's sound the panel's own terminal sound, not the menu's.
                const int   played = menuui::worldSoundsPlayed() - t.soundsAtClick;
                const char* last   = menuui::worldSoundLast();
                const bool  own    = played > 0 && !q_strncasecmp(last, "vr/worldui_", 11);
                if (t.tally.check(own, name, va("the click's sound the panel's own (%d played, last %s)", played, last)))
                {
                    Con_Printf("worldui_test: PASS the click's sound the panel's own (%d played, last %s)\n", played, last);
                }
            }
            Cvar_Set(t.setting->name, t.was.cStr());
            st.mock[HAND_MAIN].on = false;
            if (vrActive())
            {
                t.step   = 11; // (the flat screen's view and pointing hand skipped)
                t.frames = 0;
                return;
            }
            {
                // In front of it, 64 units off, looking at its middle (the eye 22 over the origin).
                const Panel&    p   = st.panels[0];
                const glm::vec3 at  = p.origin + p.normal * 64.f;
                const float     yaw = glm::degrees(za::atan2(-p.normal.y, -p.normal.x));
                Cbuf_InsertText(va("setpos %g %g %g 0 %g 0\n", at.x, at.y, at.z - 22.f, yaw));
            }
            next();
            return;
        case 5:
            if (pm().hit.valid && pm().hit.source == Source::View && pm().hit.panel == 0)
            {
                t.tally.check(true,
                              name,
                              va("the view's middle from in front: on it at %.2f %.2f of its face",
                                 pm().hit.face.x,
                                 pm().hit.face.y));
                if (!flatplay::active())
                {
                    testEnd();
                    return;
                }
                t.wasPoint = vr_flat_wuipoint.value;
                Cbuf_AddText("tune vr_flat_wuipoint 1\n");
                next();
            }
            return;
        case 6:
            // The pointing hand (flat play, both hands empty): eased in, its fingers settled (a second at the full
            // pose), the drawn index finger on the line to the cursor, the other hand down at his side.
            if (fp.share >= 1.f && fp.off >= 0.f && ++t.settled >= 72)
            {
                t.tally.check(fp.off < 8.f,
                              name,
                              va("flat, hands empty: the drawn index finger points at the cursor (%.1f deg off)", fp.off));
                t.tally.check(fp.restDrop > 0.4f * flatplay::armReach(),
                              name,
                              va("the other hand rests at his side (%.1f units below its shoulder)", fp.restDrop));
                Cbuf_AddText("screenshot\n"); // (his review: pointing, then as before)
                t.scanV = 0.5f;
                next();
            }
            return;
        case 7:
        {
            // A slider row under the view's middle (the face scanned down from its middle, a step every other frame:
            // the view turned there, the mouse moved there).
            aimView(acrossAt(0, 212.f), t.scanV); // (a slider's track: the menu's midPos 204 to 288)
            if ((t.frames & 1) == 0)
            {
                return;
            }
            cvar_t* setting = nullptr;
            (void)menu::worldRow(0, setting);
            // (The view's middle there already: on the slider's track, where a press grabs it, as in the menu.)
            if (pm().hit.valid && pm().hit.source == Source::View &&
                za::fabs(pm().hit.face.x - acrossAt(0, 212.f)) < 0.02f && setting && menu::worldRowSlider(0))
            {
                t.setting    = setting;
                t.was        = za::String{setting->string};
                t.lastValue  = setting->value;
                t.valueSteps = 0;
                fp.clickMost = 0.f;
                Con_Printf("worldui_test: slider %s %s at %.2f down: the attack key held (K_MOUSE1 down)\n",
                           setting->name,
                           setting->string,
                           t.scanV);
                Key_Event(K_MOUSE1, true);    // (the real key: its binding's +attack)
                t.dragU = acrossAt(0, 284.f); // (along the track, to its start)
                next();
                return;
            }
            t.scanV = t.scanV >= 0.96f ? 0.04f : t.scanV + 0.04f;
            if (t.frames > 120)
            {
                t.tally.check(false, name, "a slider row under the view's middle somewhere on the face");
                testEnd();
            }
            return;
        }
        case 8:
            // Held: the view swept along the slider (as the mouse turns it), the slider following.
            aimView(t.dragU, t.scanV);
            if (!pm().held)
            {
                return; // (the key's +attack not run yet)
            }
            if (t.settled++ == 0)
            {
                t.tally.check((in->attack.state & 1) == 0,
                              name,
                              "the attack key held on the slider: the game's attack not pressed");
            }
            if (t.setting->value != t.lastValue)
            {
                t.valueSteps++;
                t.lastValue = t.setting->value;
            }
            if (t.settled % 10 == 1)
            {
                Con_Printf("worldui_test: drag at %.3f: hit %d menu %.1f %.1f, %s %s\n",
                           t.dragU,
                           pm().hit.valid ? 1 : 0,
                           pm().hit.menu.x,
                           pm().hit.menu.y,
                           t.setting->name,
                           t.setting->string);
            }
            t.dragU -= 0.005f;
            if (t.dragU <= acrossAt(0, 196.f))
            {
                Key_Event(K_MOUSE1, false);
                next();
            }
            return;
        case 9:
            if (pm().held)
            {
                return;
            }
            Con_Printf("worldui_test: dragged %s %s -> %s, %d steps\n",
                       t.setting->name,
                       t.was.cStr(),
                       t.setting->string,
                       t.valueSteps);
            t.tally.check(t.valueSteps >= 3,
                          name,
                          va("the attack key held, the view swept along the slider: it followed (%d changes, %s -> %s)",
                             t.valueSteps,
                             t.was.cStr(),
                             t.setting->string));
            t.tally.check(fp.clickMost > 0.5f * za::clamp(vr_flat_wuipoint_click_reach.value, 0.f, 32.f),
                          name,
                          va("the press poked the pointing hand towards the cursor (%.1f units at its most)", fp.clickMost));
            Cvar_Set(t.setting->name, t.was.cStr());
            t.setting = nullptr;
            aimView(0.5f, 0.5f);
            Cbuf_AddText("tune vr_flat_wuipoint 0\n");
            next();
            return;
        case 10:
            if (fp.share <= 0.f && ++t.settled >= 36)
            {
                t.tally.check(true, name, "vr_flat_wuipoint 0: the hands back to their own pose");
                Cbuf_AddText(va("screenshot\ntune vr_flat_wuipoint %g\n", t.wasPoint));
                t.step = 15; // (flathandpress's phase, steps 16 to 20; the off hand's, 13 to 15; then on to step 11)
                next();
            }
            return;
        case 16:
            // flathandpress (his words 2026-12-05: "any free hand should take onto that role (right hand should be the
            // priority, but if the right hand is busy, then we can use the left as well)"): the axe in the main hand
            // (one-handed in flat play), the off hand empty: the off hand points.
            Cbuf_AddText("tune vr_flat_wuipoint 1\nimpulse 152\n");
            next();
            return;
        case 17:
            if (flatplay::heldIn(HAND_MAIN) >= 0 && fp.hand == HAND_OFF && fp.share >= 1.f && fp.off >= 0.f &&
                ++t.settled >= 72)
            {
                t.tally.check(fp.off < 8.f,
                              name,
                              va("flat, the main hand holds the axe: the off hand's index finger points at the cursor (%.1f deg off)",
                                 fp.off));
                Con_Printf("worldui_test: the main hand busy: hand %d points (%s), %.1f deg off\n",
                           fp.hand,
                           flathand::whyName(fp.why),
                           fp.off);
                // (his review; then the shotgun, in both hands, the pose off while the off hand takes its grip)
                Cbuf_AddText("screenshot\ntune vr_flat_wuipoint 0\nimpulse 154\n");
                next();
            }
            else if (t.frames > 300)
            {
                t.tally.check(false,
                              name,
                              va("the off hand points with the axe in the main hand (main held %d, hand %d, share %.2f, off %.1f)",
                                 flatplay::heldIn(HAND_MAIN),
                                 fp.hand,
                                 fp.share,
                                 fp.off));
                t.step = 20;
                next();
            }
            return;
        case 18:
            // "if the player is holding a single weapons with 2H the off-hand should cleanly smoothy detach and become
            // the pointing hand": the pose off while the shotgun comes to the main hand and the off hand takes its
            // grip, then on again.
            if (fp.share <= 0.f && flatplay::heldIn(HAND_MAIN) >= 0 && flathand::onGrip(HAND_OFF) && ++t.settled >= 36)
            {
                Cbuf_AddText("tune vr_flat_wuipoint 1\n");
                next();
            }
            else if (t.frames > 250)
            {
                t.tally.check(false,
                              name,
                              va("the shotgun in both hands, the pose off (share %.2f, main held %d, off on grip %d)",
                                 fp.share,
                                 flatplay::heldIn(HAND_MAIN),
                                 flathand::onGrip(HAND_OFF) ? 1 : 0));
                t.step = 20;
                next();
            }
            return;
        case 19:
            // btnhand5 (his note vrfiringrange 15-54-03: aiming, "the interaction should be overridden by the aiming
            // and the hand should go back onto the gun"): the ironsight asked for while pointing: the off hand back on
            // the shotgun's grip; let go: it points again.
            if (t.adsPhase == 1)
            {
                if (fp.share <= 0.f && flathand::onGrip(HAND_OFF) && ++t.settled >= 24)
                {
                    t.tally.check(!flathand::busy(HAND_OFF),
                                  name,
                                  "flat, aiming down the sights at a panel: the pointing hand back on the shotgun's grip");
                    Con_Printf("worldui_test: aiming: the pointing off, the off hand on the grip after %d frames\n",
                               t.frames);
                    Cbuf_AddText("screenshot\nvr_flat_aim 0\n");
                    t.adsPhase = 2;
                    t.settled  = 0;
                    t.frames   = 0;
                }
                else if (t.frames > 250)
                {
                    t.tally.check(false,
                                  name,
                                  va("aiming at a panel: the off hand back on the grip (share %.2f, on grip %d)",
                                     fp.share,
                                     flathand::onGrip(HAND_OFF) ? 1 : 0));
                    Cbuf_AddText("vr_flat_aim 0\n");
                    t.adsPhase = 2;
                    t.settled  = 0;
                    t.frames   = 0;
                }
                return;
            }
            // The off hand off the grip and pointing (the shotgun one-handed meanwhile).
            if (fp.hand == HAND_OFF && fp.share >= 1.f && fp.off >= 0.f && ++t.settled >= 72)
            {
                t.tally.check(fp.why == flathand::Why::TwoHand && fp.off < 8.f && !flathand::onGrip(HAND_OFF),
                              name,
                              va("flat, the shotgun in both hands: the off hand let go and points (%s, %.1f deg off)%s",
                                 flathand::whyName(fp.why),
                                 fp.off,
                                 t.adsPhase == 2 ? ", again after the aim" : ""));
                Con_Printf("worldui_test: two-handed: hand %d points (%s), %.1f deg off\n",
                           fp.hand,
                           flathand::whyName(fp.why),
                           fp.off);
                if (t.adsPhase == 0)
                {
                    Cbuf_AddText("screenshot\nvr_flat_aim 1\n");
                    t.adsPhase = 1;
                    t.settled  = 0;
                    t.frames   = 0;
                    return;
                }
                Cbuf_AddText("screenshot\ntune vr_flat_wuipoint 0\n"); // (his review; then the pose off: back on the grip)
                next();
            }
            else if (t.frames > 250)
            {
                t.tally.check(false,
                              name,
                              va("the off hand leaves the shotgun's grip and points (hand %d, why %s, share %.2f, off %.1f)",
                                 fp.hand,
                                 flathand::whyName(fp.why),
                                 fp.share,
                                 fp.off));
                Cbuf_AddText("tune vr_flat_wuipoint 0\n");
                next();
            }
            return;
        case 20:
            if (fp.share <= 0.f && flathand::onGrip(HAND_OFF) && ++t.settled >= 36)
            {
                t.tally.check(!flathand::busy(HAND_OFF), name, "the pointing off: the off hand back on the shotgun's grip");
                Cbuf_AddText(va("screenshot\ntune vr_flat_wuipoint %g\nimpulse 150\n", t.wasPoint));
                next();
            }
            else if (t.frames > 250)
            {
                t.tally.check(false,
                              name,
                              va("the off hand takes the shotgun's grip again (share %.2f, on grip %d)",
                                 fp.share,
                                 flathand::onGrip(HAND_OFF) ? 1 : 0));
                Cbuf_AddText(va("tune vr_flat_wuipoint %g\nimpulse 150\n", t.wasPoint));
                next();
            }
            return;
        case 21:
            // The main hand empty again (the fist) for the off hand's gib phase.
            if (flatplay::heldIn(HAND_MAIN) < 0 && ++t.settled >= 36)
            {
                t.step = 12;
                next();
            }
            else if (t.frames > 250)
            {
                t.tally.check(false, name, "the main hand empty again (impulse 150)");
                t.step = 12;
                next();
            }
            return;
        case 13:
            // His words 2026-12-01: "if the left hand is busy but right hand is empty, the pointing hand animations and clicking
            // should still happen": a gib into the off hand (impulse 245), the main hand empty, the pointing on.
            Cbuf_AddText("tune vr_flat_wuipoint 1\nimpulse 245\n");
            fp.clickMost = 0.f;
            next();
            return;
        case 14:
            if (!held::handEmpty(HAND_OFF) && held::handEmpty(HAND_MAIN) && fp.share >= 1.f && fp.off >= 0.f &&
                ++t.settled >= 72)
            {
                t.tally.check(fp.off < 8.f,
                              name,
                              va("flat, the off hand holds a gib, the main hand empty: the drawn index finger points at the cursor (%.1f deg off)",
                                 fp.off));
                t.tally.check(fp.restDrop == 0.f, name, "the off hand keeps its gib (not dropped to his side)");
                Cbuf_AddText("screenshot\n"); // (his review)
                Key_Event(K_MOUSE1, true);    // the attack key: the poke
                next();
            }
            else if (t.frames > 150)
            {
                t.tally.check(false,
                              name,
                              va("the pointing hand with a gib in the off hand (off hand empty %d, share %.2f, off %.1f)",
                                 held::handEmpty(HAND_OFF) ? 1 : 0,
                                 fp.share,
                                 fp.off));
                t.step = 10;
                next();
            }
            return;
        case 15:
            if (t.frames == 30)
            {
                Key_Event(K_MOUSE1, false);
            }
            if (t.frames >= 40)
            {
                t.tally.check(fp.clickMost > 0.5f * za::clamp(vr_flat_wuipoint_click_reach.value, 0.f, 32.f),
                              name,
                              va("the click poked the pointing hand with a gib in the off hand (%.1f units at its most)",
                                 fp.clickMost));
                t.tally.check(!held::handEmpty(HAND_OFF), name, "the off hand's gib is still held after the click");
                Cbuf_AddText(va("tune vr_flat_wuipoint %g\n", t.wasPoint));
                t.step = 10;
                next();
            }
            return;
        case 11:
        {
            // vrtutorial's two settings panels (his words 2026-12-01, words_1201e): their pages found and drawn, their
            // rows fitted and centred, and the Turning one's rows this mode's alone (a headset's Turning, a flat
            // screen's Mouse Speed), the mock pointer down its face.
            t.modePanel = -1;
            int pair    = 0;
            for (int i = 0; i < static_cast<int>(st.panels.size()); i++)
            {
                const Panel& p     = st.panels[i];
                const char*  title = menu::pageTitle(p.page);
                if (p.page >= 0 && p.drawn && p.fit &&
                    (!ZA_STRCMP(title, "Turning and Looking") || !ZA_STRCMP(title, "Moving")))
                {
                    pair++;
                    Con_Printf("worldui_test: panel %d \"%s\": shows %g %g %g %g (%.0f x %.0f units)\n",
                               i,
                               menu::pageTitle(p.page),
                               p.view.x,
                               p.view.y,
                               p.view.z,
                               p.view.w,
                               p.halfW * 2.f,
                               p.halfH * 2.f);
                    if (!ZA_STRCMP(title, "Turning and Looking"))
                    {
                        t.modePanel = i;
                    }
                }
            }
            t.tally.check(pair == 2 && t.modePanel >= 0, name, va("the settings room's two panels read and drawn (%d)", pair));
            if (t.modePanel < 0)
            {
                testEnd();
                return;
            }
            t.scanV       = 0.02f;
            t.seenTurning = t.seenMouse = false;
            st.mock[HAND_MAIN]          = {true, t.modePanel, {0.5f, t.scanV}};
            next();
            return;
        }
        case 12:
        {
            cvar_t* setting = nullptr;
            const char* row = pm().hit.valid && pm().hit.panel == t.modePanel ? menu::worldRow(t.modePanel, setting) : "";
            t.seenTurning = t.seenTurning || (setting && !ZA_STRCMP(setting->name, "vr_snap_turn"));
            t.seenMouse   = t.seenMouse || ZA_STRSTR(row, "Mouse") != nullptr;
            t.scanV += 0.04f;
            if (t.scanV < 0.99f)
            {
                st.mock[HAND_MAIN].face.y = t.scanV;
                return;
            }
            const bool vr = vrActive();
            t.tally.check(vr ? t.seenTurning && !t.seenMouse : t.seenMouse && !t.seenTurning,
                          name,
                          va("the Turning panel shows this mode's rows alone (%s): Turning %s, Mouse Speed %s",
                             vr ? "headset" : "flat screen",
                             t.seenTurning ? "shown" : "not shown",
                             t.seenMouse ? "shown" : "not shown"));
            testEnd();
            return;
        }
        default:
            testEnd();
            return;
    }
}

// vr_worldui_panels_test (vrtutorial; brief worldui3, phase 2): a wall hides a panel (no pointing, no drawing through
// it), a panel is drawn again only on a change (none while nothing changes; a setting; the pointer moving on it), the
// clipped Locomotion panel scrolls (the wheel), a click on a choice row opens its drop-down on the panel and a second
// click picks, the pointer's ticks (rows crossed, a held slider's steps), two hands on two panels at once (the mocks);
// then (tutpanels) the pool's, the firing range's and the darkness lesson's panels: each found, drawn fitted, its rows
// this mode's alone (the mock down its face), a screenshot of each for review.
// Ends "worldui_panels_test: N passed, M failed" (a step waits at most 300 frames: FAIL "timed out").
struct PanelsTest
{
    int           step{-1};
    int           frames{0};
    int           hidden{-1};
    int           savedPage{-1};
    float         wasRefresh{1.f};
    float         wasDropdown{0.f};
    int           before{0}, othersBefore{0}, arrowsBefore{0};
    float         v{0.f}, x{0.f};
    int           ticksBefore{0};
    int           selection{-1};
    cvar_t*       setting{nullptr};
    const cvar_t* tried{nullptr};
    za::String    was;
    cvar_t*       setting2{nullptr};
    za::String    was2;
    int           turning{-1}, moving{-1};
    glm::vec3     target{0.f};
    // (tutpanels) the pool's, the firing range's and the darkness lesson's panels: which is being read, its panel, what
    // its rows showed
    int            tutAt{0};
    int            tutPanel{-1};
    bool           tutSawWant{false};
    int            tutRows{0};
    int            tutWrong{0};
    za::String     tutWrongName;
    testkit::Tally tally;
};
PanelsTest pt; // seat-shared, as st

// vrtutorial's bespoke panels besides the settings room's (tutpanels, his VR notes 2026-11-30): each page's title, a
// row a headset must show on it and one a flat screen must.
struct TutPanelCheck
{
    const char* title;
    const char* vrWant;
    const char* flatWant;
};
// (flatWant none: the panel is not shown on a flat screen, none of its rows applying: tutfix3.)
constexpr TutPanelCheck tutPanelChecks[]{
    {"Swimming Style", "vr_swim", nullptr},
    {"Mantling", "vr_climb_push", "vr_flat_mantle"}, // (vrmantle)
    {"Weapon Settings", "vr_reload_mode", "vr_flat_xhair_static"},
    {"Flashlight and Darkness", "vr_flashlight_side", "vr_flat_key_flashlight"},
};
constexpr int tutPanelCount = static_cast<int>(sizeof(tutPanelChecks) / sizeof(tutPanelChecks[0]));
// Their one mode's rows (vrOnly / flatOnly, byMode's halves): never shown in the other mode.
constexpr const char* tutVrRows[]{"vr_swim",
                                  "vr_swim_stick_speed",
                                  "vr_water_jump",
                                  "vr_climb_push",
                                  "vr_climb_push_weapons",
                                  "vr_climb_push_water",
                                  "vr_climb_push_strict",
                                  "vr_2h_mode",
                                  "vr_weapon_grip_mode",
                                  "vr_magholster",
                                  "vr_crosshair",
                                  "vr_flashlight_side"};
constexpr const char* tutFlatRows[]{"vr_flat_mantle",
                                    "vr_flat_autoreload",
                                    "vr_flat_aim_mode",
                                    "vr_menu_flat_crosshair",
                                    "vr_flat_key_flashlight",
                                    "vr_flat_xhair_static"};
// Rows on none of them, in either mode (his words 2026-12-01, words_1201t 10: the air supply "a balance setting not
// meant to be changed by the user", the underwater warp "niche/deprecated").
constexpr const char* tutNoRows[]{"vr_air_supply", "r_waterwarp"};

[[nodiscard]] bool namedIn(const char* name, const char* const* names, int count)
{
    for (int i = 0; i < count; i++)
    {
        if (!ZA_STRCMP(name, names[i]))
        {
            return true;
        }
    }
    return false;
}

int totalRedraws()
{
    int n = 0;
    for (const Panel& p : st.panels)
    {
        n += p.redraws;
    }
    return n;
}

void aimViewAt(int panel, float across, float down)
{
    const Panel& p = st.panels[panel];
    const glm::vec3 spot = p.origin + p.right * ((across - 0.5f) * 2.f * p.halfW) + p.up * ((0.5f - down) * 2.f * p.halfH);
    const glm::vec3 d    = spot - glm::vec3{r_refdef.vieworg[0], r_refdef.vieworg[1], r_refdef.vieworg[2]};
    cl.viewangles[PITCH] = -glm::degrees(za::atan2(d.z, glm::length(glm::vec2{d.x, d.y})));
    cl.viewangles[YAW]   = glm::degrees(za::atan2(d.y, d.x));
}

void panelsTest_f()
{
    testPanel();
    pt                    = PanelsTest{};
    pt.step               = 0;
    st.mock[HAND_MAIN].on = st.mock[HAND_OFF].on = false;
    Con_Printf("worldui_panels_test: started\n");
}

void panelsTestEnd()
{
    st.mock[HAND_MAIN].on = st.mock[HAND_OFF].on = false;
    if (pt.setting)
    {
        Cvar_Set(pt.setting->name, pt.was.cStr());
    }
    if (pt.setting2)
    {
        Cvar_Set(pt.setting2->name, pt.was2.cStr());
    }
    if (pt.step >= 1)
    {
        Cvar_SetValueQuick(&vr_worldui_refresh, pt.wasRefresh);
    }
    if (pt.step >= 10 && pt.step <= 12)
    {
        Cvar_SetValueQuick(&vr_menu_dropdown, pt.wasDropdown);
    }
    pt.step = -1;
    pt.tally.verdict("worldui_panels_test");
}

void panelsTestFrame()
{
    PanelsTest& t = pt;
    if (t.step < 0)
    {
        return;
    }
    constexpr const char* name = "worldui_panels_test";
    if (++t.frames > 300)
    {
        t.tally.check(false, name, va("step %d: timed out", t.step));
        panelsTestEnd();
        return;
    }
    const auto next = []
    {
        pt.step++;
        pt.frames = 0;
    };
    MockPointer& mock     = st.mock[HAND_MAIN];
    const auto   faceDown = [](int panel, float menuRows)
    {
        const Panel& p = st.panels[panel];
        return menuRows * 8.f / za::max(p.view.w - p.view.y, 1.f);
    };
    switch (t.step)
    {
        case 0:
        {
            const bool ok = !st.panels.empty() && st.panels[0].page >= 0 && st.panels[0].drawn;
            if (!ok)
            {
                return; // (drawn on its first frame)
            }
            for (int i = 0; i < static_cast<int>(st.panels.size()); i++)
            {
                const char* title = menu::pageTitle(st.panels[i].page);
                t.turning         = !ZA_STRCMP(title, "Turning and Looking") ? i : t.turning;
                t.moving          = !ZA_STRCMP(title, "Moving") ? i : t.moving;
            }
            t.tally.check(true,
                          name,
                          va("vrtutorial's panels read: %d, Turning %d, Moving %d",
                             static_cast<int>(st.panels.size()),
                             t.turning,
                             t.moving));
            t.wasRefresh = vr_worldui_refresh.value;
            Cvar_SetValueQuick(&vr_worldui_refresh, 0.f); // (drawn again on a change alone)
            const Panel& p = st.panels[0];
            t.target       = p.origin + p.normal * 64.f;
            Cbuf_InsertText(va("setpos %g %g %g 0 %g 0\n",
                               t.target.x,
                               t.target.y,
                               t.target.z - 22.f,
                               glm::degrees(za::atan2(-p.normal.y, -p.normal.x))));
            next();
            return;
        }
        case 1:
        {
            const glm::vec3 eye{r_refdef.vieworg[0], r_refdef.vieworg[1], r_refdef.vieworg[2]};
            if (t.frames < 4 || glm::distance(eye, t.target) > 30.f)
            {
                return;
            }
            // A copy of panel 0 in the wall behind it (16 units in), panel 0 put aside; the view's middle on it.
            Panel h;
            {
                const Panel& p = st.panels[0];
                h.origin       = p.origin - p.normal * 16.f;
                h.right        = p.right;
                h.up           = p.up;
                h.normal       = p.normal;
                h.pageName     = p.pageName;
                h.page         = p.page;
                h.clip         = p.clip;
                h.view         = p.view;
                h.fit          = p.fit;
                h.width        = p.width;
                h.halfW        = p.halfW;
                h.halfH        = p.halfH;
                h.facePixels   = p.facePixels;
            }
            h.drawn           = true; // (as if drawn before: only seen now decides)
            t.savedPage       = st.panels[0].page;
            st.panels[0].page = -1;
            st.panels.pushBack(static_cast<Panel&&>(h));
            t.hidden = static_cast<int>(st.panels.size()) - 1;
            aimViewAt(t.hidden, 0.5f, 0.5f);
            next();
            return;
        }
        case 2:
            aimViewAt(t.hidden, 0.5f, 0.5f);
            if (t.frames < 4)
            {
                return;
            }
            t.tally.check(!pm().hit.valid, name, "a panel behind a wall: the view's middle on it doesn't point at it");
            t.tally.check(st.panels[t.hidden].redraws == 0,
                          name,
                          va("a panel behind a wall: not drawn (%d times)", st.panels[t.hidden].redraws));
            mock = {true, t.hidden, {0.5f, 0.5f}};
            next();
            return;
        case 3:
            if (t.frames < 3)
            {
                return;
            }
            t.tally.check(!pm().hit.valid, name, "a laser (the mock's) through the wall onto it: not pointing");
            mock.on                    = vrActive(); // (a headset: the mock's laser; flat: the view's middle)
            st.panels[t.hidden].origin = st.panels[0].origin + st.panels[0].normal * 1.f;
            next();
            return;
        case 4:
            aimViewAt(t.hidden, 0.5f, 0.5f);
            if (t.frames < 4)
            {
                return;
            }
            t.tally.check(pm().hit.valid && pm().hit.panel == t.hidden,
                          name,
                          vrActive() ? "the same panel in front of the wall: the mock's laser points at it"
                                     : "the same panel in front of the wall: pointed at");
            mock.on = false;
            t.tally.check(st.panels[t.hidden].redraws >= 1,
                          name,
                          va("the same panel in front of the wall: drawn (%d times)", st.panels[t.hidden].redraws));
            for (Pointer& ptr : st.ptrs)
            {
                ptr.hit = {};
            }
            destroyFaces(st.panels.back());
            st.panels.popBack();
            st.panels[0].page    = t.savedPage;
            st.panels[0].look    = 0u;
            cl.viewangles[PITCH] = -80.f; // (at the ceiling: no panel pointed at)
            next();
            return;
        case 5:
            cl.viewangles[PITCH] = -80.f;
            if (t.frames == 4)
            {
                t.before = totalRedraws();
            }
            if (t.frames < 40)
            {
                return;
            }
            t.tally.check(totalRedraws() == t.before,
                          name,
                          va("nothing changed for 36 frames: no panel drawn again (%d drawings)", totalRedraws() - t.before));
            Cvar_SetValueQuick(&vr_worldui_reach, vr_worldui_reach.value + 1.f);
            next();
            return;
        case 6:
            cl.viewangles[PITCH] = -80.f;
            if (t.frames < 3)
            {
                return;
            }
            t.tally.check(totalRedraws() > t.before,
                          name,
                          va("a setting changed: the panels drawn again (%d drawings)", totalRedraws() - t.before));
            Cvar_SetValueQuick(&vr_worldui_reach, vr_worldui_reach.value - 1.f);
            mock = {true, 0, {0.3f, 0.5f}};
            next();
            return;
        case 7:
            if (t.frames == 3)
            {
                t.before       = st.panels[0].redraws;
                t.arrowsBefore = st.panels[0].arrows;
                t.othersBefore = totalRedraws() - t.before;
            }
            if (t.frames < 3)
            {
                return;
            }
            if (t.frames < 13)
            {
                mock.face.x += 0.04f;
                return;
            }
            // (Its rows under the pointer are the same all along: the arrow alone is drawn again.)
            t.tally.check(st.panels[0].arrows - t.arrowsBefore >= 8 && st.panels[0].redraws - t.before <= 2 &&
                              totalRedraws() - st.panels[0].redraws == t.othersBefore,
                          name,
                          va("the pointer moving on a panel: its arrow drawn again %d times in 10 frames, its menu %d, the others %d",
                             st.panels[0].arrows - t.arrowsBefore,
                             st.panels[0].redraws - t.before,
                             totalRedraws() - st.panels[0].redraws - t.othersBefore));
            mock.face = {0.5f, 0.5f};
            next();
            return;
        case 8:
        {
            if (t.frames < 3)
            {
                return;
            }
            Panel&      p    = st.panels[0];
            const float was  = p.scroll;
            const bool  took = worldui::wheel(K_MWHEELDOWN, true);
            Con_Printf("worldui_panels_test: panel 0 scrolls %g .. %g, at %g -> %g\n", p.scrollLeast, p.scrollMost, was, p.scroll);
            t.tally.check(took && p.scrollMost > 0.f && p.scroll == za::min(was + 8.f, p.scrollMost),
                          name,
                          va("the wheel on the clipped Locomotion panel (its page longer than its clip): scrolled a row (%g -> %g of %g)",
                             was,
                             p.scroll,
                             p.scrollMost));
            next();
            return;
        }
        case 9:
        {
            if (t.frames < 3)
            {
                return;
            }
            Panel& p = st.panels[0];
            t.tally.check(za::fabs(p.view.y - (p.clip.y + p.scroll)) < 0.01f,
                          name,
                          va("it shows its page lower down (%g, its clip from %g)", p.view.y, p.clip.y));
            for (int i = 0; i < 3; i++)
            {
                (void)worldui::wheel(K_MWHEELUP, true);
            }
            t.tally.check(p.scroll <= 0.f, name, va("and back up (%g)", p.scroll));
            p.scroll      = 0.f;
            t.wasDropdown = vr_menu_dropdown.value;
            Cvar_SetValueQuick(&vr_menu_dropdown, 2.f); // (every choice row a drop-down)
            t.v  = 0.04f;
            mock = {true, 0, {0.67f, t.v}};
            next();
            return;
        }
        case 10:
            // A choice row (a click opens its drop-down) down panel 0's face.
            if (t.frames < 3)
            {
                return;
            }
            if (menu::worldSelection(0) >= 1000)
            {
                t.selection = menu::worldSelection(0);
                t.tally.check(true,
                              name,
                              va("a click on a choice row (%s): its drop-down open on the panel",
                                 t.setting ? t.setting->name : "-"));
                mock.face.y += faceDown(0, 2.f);
                next();
                return;
            }
            if (t.setting)
            {
                Cvar_Set(t.setting->name, t.was.cStr()); // (a switch the click flipped: put back, on down)
                t.setting = nullptr;
                t.v += 0.04f;
                mock.face.y = t.v;
                t.frames    = 0;
                if (t.v > 0.97f)
                {
                    t.tally.check(false, name, "a choice row with a drop-down on panel 0");
                    panelsTestEnd();
                }
                return;
            }
            {
                cvar_t* setting = nullptr;
                (void)menu::worldRow(0, setting);
                if (setting && setting != t.tried)
                {
                    t.setting = setting;
                    t.tried   = setting;
                    t.was     = za::String{setting->string};
                    (void)worldui::attack(true);
                    (void)worldui::attack(false);
                    t.frames = 0;
                    return;
                }
            }
            t.v += 0.04f;
            mock.face.y = t.v;
            t.frames    = 0;
            if (t.v > 0.97f)
            {
                t.tally.check(false, name, "a choice row with a drop-down on panel 0");
                panelsTestEnd();
            }
            return;
        case 11:
            if (!vrActive())
            {
                aimViewAt(0, 0.5f, 0.5f); // (his review: the drop-down on the panel, flat; the mock still points)
            }
            if (t.frames < 3)
            {
                return;
            }
            Cbuf_AddText("screenshot\n");
            {
                const int now = menu::worldSelection(0);
                t.tally.check(now >= 1000 && now != t.selection,
                              name,
                              va("the pointer moved down it: another choice highlighted (%d -> %d)",
                                 t.selection - 1000,
                                 now - 1000));
            }
            (void)worldui::attack(true);
            (void)worldui::attack(false);
            next();
            return;
        case 12:
            if (t.frames < 3)
            {
                return;
            }
            t.tally.check(menu::worldSelection(0) < 1000 && ZA_STRCMP(t.setting->string, t.was.cStr()) != 0,
                          name,
                          va("a click on it picked it, the list closed: %s %s -> %s",
                             t.setting->name,
                             t.was.cStr(),
                             t.setting->string));
            Cvar_Set(t.setting->name, t.was.cStr());
            t.setting = nullptr;
            Cvar_SetValueQuick(&vr_menu_dropdown, t.wasDropdown);
            t.v           = 0.04f;
            mock          = {true, 0, {0.67f, t.v}};
            t.ticksBefore = pm().ticks;
            next();
            return;
        case 13:
            // Down the face: a tick at each row crossed.
            if (t.frames < 2)
            {
                return;
            }
            t.v += 0.04f;
            mock.face.y = t.v;
            if (t.v < 0.97f)
            {
                return;
            }
            t.tally.check(pm().ticks - t.ticksBefore >= 3,
                          name,
                          va("the pointer down the panel: %d ticks (rows crossed)", pm().ticks - t.ticksBefore));
            t.v       = 0.04f;
            t.x       = acrossAt(0, 212.f);
            mock.face = {t.x, t.v};
            next();
            return;
        case 14:
        {
            // A slider's track down the face: the press held, the pointer along it, a tick at each step.
            if (t.frames < 3)
            {
                return;
            }
            cvar_t* setting = nullptr;
            (void)menu::worldRow(0, setting);
            // (the pointer on a row: the selection is the row under it. Off the rows, over the page's name at the top
            // (bigger since wuihead), the selection is still the last row crossed (step 13's), and a press there grabs
            // nothing: the drag then set nothing, "0 ticks")
            float      rowBox[4]{};
            const bool onRow = pm().hit.valid && pm().hit.panel == 0 &&
                               menu::worldContent(pm().hit.menu.y - 0.5f, pm().hit.menu.y + 0.5f, rowBox);
            if (setting && onRow && menu::worldRowSlider(0))
            {
                t.setting     = setting;
                t.was         = za::String{setting->string};
                t.ticksBefore = pm().ticks;
                (void)worldui::attack(true);
                t.x = acrossAt(0, 284.f);
                next();
                return;
            }
            t.v += 0.04f;
            mock.face.y = t.v;
            t.frames    = 0;
            if (t.v > 0.97f)
            {
                t.tally.check(false, name, "a slider on panel 0");
                panelsTestEnd();
            }
            return;
        }
        case 15:
            mock.face.x = t.x;
            t.x -= 0.005f;
            if (t.x > acrossAt(0, 196.f))
            {
                return;
            }
            (void)worldui::attack(false);
            t.tally.check(pm().ticks - t.ticksBefore >= 3,
                          name,
                          va("a held slider dragged (%s %s -> %s): %d ticks",
                             t.setting->name,
                             t.was.cStr(),
                             t.setting->string,
                             pm().ticks - t.ticksBefore));
            Cvar_Set(t.setting->name, t.was.cStr());
            t.setting = nullptr;
            if (t.turning < 0 || t.moving < 0)
            {
                t.tally.check(false, name, "the Turning and Moving panels for two hands");
                panelsTestEnd();
                return;
            }
            mock              = {true, t.turning, {0.5f, 0.5f}};
            st.mock[HAND_OFF] = {true, t.moving, {0.5f, 0.5f}};
            next();
            return;
        case 16:
        {
            if (t.frames < 3)
            {
                return;
            }
            const Pointer& a = st.ptrs[HAND_MAIN];
            const Pointer& b = st.ptrs[HAND_OFF];
            t.tally.check(a.hit.valid && b.hit.valid && a.hit.panel == t.turning && b.hit.panel == t.moving,
                          name,
                          va("two hands on two panels: the main hand's on %d, the off hand's on %d",
                             a.hit.valid ? a.hit.panel : -1,
                             b.hit.valid ? b.hit.panel : -1));
            (void)menu::worldRow(t.turning, t.setting);
            (void)menu::worldRow(t.moving, t.setting2);
            t.was               = za::String{t.setting ? t.setting->string : ""};
            t.was2              = za::String{t.setting2 ? t.setting2->string : ""};
            const int  clicks   = st.clicks;
            const bool mainTook = worldui::button(HAND_MAIN, posing::Button::Trigger, true);
            const bool offTook  = worldui::button(HAND_OFF, posing::Button::Trigger, true);
            t.tally.check(mainTook && offTook && a.held && b.held && st.clicks == clicks + 2,
                          name,
                          "both triggers: each panel's click, both held at once");
            (void)worldui::button(HAND_MAIN, posing::Button::Trigger, false);
            (void)worldui::button(HAND_OFF, posing::Button::Trigger, false);
            t.tally.check(!a.held && !b.held, name, "both let go");
            st.mock[HAND_MAIN].on = st.mock[HAND_OFF].on = false;
            if (vrActive())
            {
                t.step   = 18; // (the other panels)
                t.frames = 0;
                return;
            }
            {
                // (His review, flat: the settings wall from in front, no tip over its panels.)
                const Panel& p = st.panels[t.turning];
                t.target       = (p.origin + st.panels[t.moving].origin) * 0.5f + p.normal * 96.f;
                Cbuf_InsertText(va("setpos %g %g %g 0 %g 0\n",
                                   t.target.x,
                                   t.target.y,
                                   t.target.z - 22.f,
                                   glm::degrees(za::atan2(-p.normal.y, -p.normal.x))));
            }
            next();
            return;
        }
        case 17:
        {
            const glm::vec3 eye{r_refdef.vieworg[0], r_refdef.vieworg[1], r_refdef.vieworg[2]};
            cl.viewangles[PITCH] = 0.f;
            if (t.frames < 72 || glm::distance(eye, t.target) > 30.f)
            {
                return; // (a second there: a tip's fade in)
            }
            Cbuf_AddText("screenshot\n");
            next();
            return;
        }
        case 18:
        {
            // vrtutorial's other panels (tutpanels: the pool's, the firing range's, the darkness lesson's): each found.
            int found = 0;
            for (const TutPanelCheck& c : tutPanelChecks)
            {
                for (const Panel& p : st.panels)
                {
                    found += p.page >= 0 && !ZA_STRCMP(menu::pageTitle(p.page), c.title) ? 1 : 0;
                }
            }
            t.tally.check(found == tutPanelCount,
                          name,
                          va("the pool's, the range's and the darkness lesson's panels read (%d of %d)", found, tutPanelCount));
            t.tutAt = 0;
            next();
            return;
        }
        case 19:
        {
            // In front of the next one (64 units), as the settings wall's.
            if (t.tutAt >= tutPanelCount)
            {
                panelsTestEnd();
                return;
            }
            t.tutPanel = -1;
            for (int i = 0; i < static_cast<int>(st.panels.size()); i++)
            {
                const Panel& p = st.panels[i];
                t.tutPanel = p.page >= 0 && !ZA_STRCMP(menu::pageTitle(p.page), tutPanelChecks[t.tutAt].title) ? i : t.tutPanel;
            }
            if (t.tutPanel < 0)
            {
                t.tally.check(false, name, va("the %s panel", tutPanelChecks[t.tutAt].title));
                t.tutAt++;
                t.frames = 0;
                return;
            }
            const Panel&         p    = st.panels[t.tutPanel];
            const TutPanelCheck& c    = tutPanelChecks[t.tutAt];
            const char*          want = vrActive() ? c.vrWant : c.flatWant;
            t.tally.check(shown(p) == (want != nullptr),
                          name,
                          va("the %s panel %s (%s)",
                             c.title,
                             shown(p) ? "shown" : "not shown",
                             vrActive() ? "a headset" : "a flat screen"));
            if (!want || !shown(p))
            {
                t.tutAt++;
                t.frames = 0;
                return;
            }
            t.target = p.origin + p.normal * 64.f;
            Cbuf_InsertText(va("setpos %g %g %g 0 %g 0\n",
                               t.target.x,
                               t.target.y,
                               t.target.z - 22.f,
                               glm::degrees(za::atan2(-p.normal.y, -p.normal.x))));
            t.tutSawWant   = false;
            t.tutRows      = 0;
            t.tutWrong     = 0;
            t.tutWrongName = za::String{};
            next();
            return;
        }
        case 20:
        {
            const glm::vec3 eye{r_refdef.vieworg[0], r_refdef.vieworg[1], r_refdef.vieworg[2]};
            if (!vrActive())
            {
                aimViewAt(t.tutPanel, 0.5f, 0.5f);
            }
            if (t.frames < 6 || glm::distance(eye, t.target) > 30.f)
            {
                return;
            }
            const Panel& p = st.panels[t.tutPanel];
            t.tally.check(p.drawn && p.fit,
                          name,
                          va("the %s panel drawn, fitted to its rows (%.0f x %.0f units)",
                             tutPanelChecks[t.tutAt].title,
                             p.halfW * 2.f,
                             p.halfH * 2.f));
            t.v  = 0.02f;
            mock = {true, t.tutPanel, {0.5f, t.v}};
            next();
            return;
        }
        case 21:
        {
            // The mock down its face: each row's setting, this mode's alone.
            if (!vrActive())
            {
                aimViewAt(t.tutPanel, 0.5f, 0.5f);
            }
            if (t.frames < 2)
            {
                return;
            }
            const TutPanelCheck& c       = tutPanelChecks[t.tutAt];
            cvar_t*              setting = nullptr;
            if (pm().hit.valid && pm().hit.panel == t.tutPanel)
            {
                (void)menu::worldRow(t.tutPanel, setting);
            }
            if (setting)
            {
                t.tutRows++;
                t.tutSawWant     = t.tutSawWant || !ZA_STRCMP(setting->name, vrActive() ? c.vrWant : c.flatWant);
                const bool wrong = (vrActive() ? namedIn(setting->name,
                                                         tutFlatRows,
                                                         static_cast<int>(sizeof(tutFlatRows) / sizeof(tutFlatRows[0])))
                                               : namedIn(setting->name,
                                                         tutVrRows,
                                                         static_cast<int>(sizeof(tutVrRows) / sizeof(tutVrRows[0])))) ||
                                   namedIn(setting->name,
                                           tutNoRows,
                                           static_cast<int>(sizeof(tutNoRows) / sizeof(tutNoRows[0])));
                if (wrong)
                {
                    t.tutWrong++;
                    t.tutWrongName = za::String{setting->name};
                }
            }
            t.v += 0.04f;
            mock.face.y = t.v;
            t.frames    = 0;
            if (t.v < 0.99f)
            {
                return;
            }
            t.tally.check(t.tutSawWant && t.tutWrong == 0,
                          name,
                          va("the %s panel's rows: %s's %s shown, %d of the other mode's (%s) over %d samples",
                             c.title,
                             vrActive() ? "a headset" : "a flat screen",
                             vrActive() ? c.vrWant : c.flatWant,
                             t.tutWrong,
                             t.tutWrong ? t.tutWrongName.cStr() : "none",
                             t.tutRows));
            mock.on = false;
            next();
            return;
        }
        case 22:
            // (His review: the panel from in front, flat and in the mock headset.)
            if (!vrActive())
            {
                aimViewAt(t.tutPanel, 0.5f, 0.5f);
            }
            if (t.frames == 3)
            {
                Cbuf_AddText("screenshot\n");
            }
            if (t.frames < 6)
            {
                return;
            }
            t.tutAt++;
            t.step   = 19;
            t.frames = 0;
            return;
        default:
            panelsTestEnd();
            return;
    }
}

// vr_worldui_head_test (vrtutorial; wuihead2: his "the new options do nothing at all"): each of the page name's tunables
// (size, space above, space below) set live (the console's tune, as the Tunables page does) must show on the Turning panel
// within a few frames: the name's letters' size and x, its y, the rows' top under it. Ends "worldui_head_test: N passed, M failed".
struct HeadTest
{
    int            step{-1};
    int            frames{0};
    int            panel{-1};
    int            before{0};
    float          was[4]{};
    float          wasRefresh{0.f};
    glm::vec3      target{0.f};
    testkit::Tally tally;
};
HeadTest ht; // seat-shared

// ---------------------------------------------------------------------------------------------------------------------
// vr_worldui_idle_test (idlecost, his words 2026-12-01: "world-space UI screens that are far away from any player and
// undisturbed do not cause any load on the CPU/GPU"; vrtutorial, a headset's or flat play): panel 0 (testPanel) drawn
// afresh every frame (vr_worldui_refresh 0.01: as busy as a panel gets), then moved, the view kept: in front of the eye
// (counted: redrawn and queued every frame), behind it (counted: no redraw, no trace, not queued), behind it with
// vr_worldui_cull 0 (the cost before: redrawn and traced every frame), past twice the draw distance ahead (nothing),
// and in front again (drawn afresh the first frame). idleFrames frames a phase; the "worldui_idle: cost" lines are the
// report's table. Ends "vr_worldui_idle_test: N passed, M failed" (a safety give-up after 60 s of frames).
struct IdleTest
{
    int            stage{0}; // 0 off
    int            frames{0};
    int            total{0};
    testkit::Tally tally;
    float          wasRefresh{1.f}, wasCull{1.f};
    int            redrawn{0}, traces{0}, queued{0}, culled{0};
    int            redrawn0{0}, traces0{0}, queued0{0};
};
IdleTest              idleTest; // seat-shared: a test's state
constexpr const char* idleTestName = "vr_worldui_idle_test";
constexpr int         idleFrames   = 72;
constexpr int         idleGiveUp   = 72 * 60;

// Panel 0 put `distance` along the view's way from the eye (negative: behind it), facing the eye.
void idlePut(float distance)
{
    glm::vec3 eye, fwd;
    viewRay(eye, fwd);
    fwd.z                  = 0.f;
    fwd                    = glm::length(fwd) > 1e-3f ? glm::normalize(fwd) : glm::vec3{1.f, 0.f, 0.f};
    Panel& p               = st.panels[0];
    p.origin               = eye + fwd * distance;
    const glm::vec3 facing = glm::normalize(eye - p.origin);
    worlduiPlace(p, glm::degrees(za::atan2(facing.y, facing.x)));
}

void idleTestFrame()
{
    IdleTest& t = idleTest;
    if (!t.stage)
    {
        return;
    }
    t.frames++;
    t.total++;
    const auto next = [&](int stage)
    {
        // NOLINTNEXTLINE(clang-analyzer-core.NullDereference): analyzer: a [&] capture/reference seen as unset
        t.stage   = stage;
        t.frames  = 0;
        t.redrawn = t.traces = t.queued = t.culled = 0;
        t.redrawn0 = t.traces0 = t.queued0 = 0;
    };
    const auto count = [&](const char* phase)
    {
        if (t.frames > 1) // (the first frame's work was the phase before's)
        {
            t.redrawn += idleLast.redrawn;
            t.traces += idleLast.traces;
            t.queued += idleLast.queued;
            t.culled += idleLast.culled;
            t.redrawn0 += idleLast.redrawn0;
            t.traces0 += idleLast.traces0;
            t.queued0 += idleLast.queued0;
        }
        if (t.frames <= idleFrames)
        {
            return false;
        }
        const float n = static_cast<float>(idleFrames);
        Con_Printf(
            "worldui_idle: cost %s: a frame, panel 0: %.2f redrawn, %.2f traces, %.2f queued (every panel: %.2f, %.2f, %.2f; "
            "%.2f culled)\n",
            phase,
            t.redrawn0 / n,
            t.traces0 / n,
            t.queued0 / n,
            t.redrawn / n,
            t.traces / n,
            t.queued / n,
            t.culled / n);
        return true;
    };
    if (st.panels.empty() || (t.total > idleGiveUp && t.stage < 99))
    {
        t.tally.check(false, idleTestName, st.panels.empty() ? "no panel" : "timed out");
        next(99);
    }
    switch (t.stage)
    {
        case 1: // drawn once
            if (st.panels[0].drawn)
            {
                Cvar_SetValueQuick(&vr_worldui_refresh, 0.01f);
                Cvar_SetValueQuick(&vr_worldui_cull, 1.f);
                idlePut(64.f);
                next(2);
            }
            break;
        case 2:
            if (count("in front of him"))
            {
                t.tally.check(t.redrawn0 >= idleFrames / 2 && t.queued0 == idleFrames,
                              idleTestName,
                              "in front: redrawn and queued");
                idlePut(-64.f);
                next(3);
            }
            break;
        case 3:
            if (count("behind him (vr_worldui_cull 1)"))
            {
                t.tally.check(t.redrawn0 == 0 && t.traces0 == 0 && t.queued0 == 0,
                              idleTestName,
                              "behind him: no redraw, no trace, not queued");
                Cvar_SetValueQuick(&vr_worldui_cull, 0.f);
                next(4);
            }
            break;
        case 4:
            if (count("behind him (vr_worldui_cull 0: before)"))
            {
                t.tally.check(t.redrawn0 >= idleFrames / 2, idleTestName, "cull off: redrawn behind him (as before)");
                Cvar_SetValueQuick(&vr_worldui_cull, 1.f);
                idlePut(za::max(vr_worldui_draw_distance.value, 64.f) * 3.f);
                next(5);
            }
            break;
        case 5:
            if (count("far ahead (3x the draw distance)"))
            {
                t.tally.check(t.redrawn0 == 0 && t.traces0 == 0 && t.queued0 == 0,
                              idleTestName,
                              "far: no redraw, no trace, not queued");
                idlePut(-64.f);
                next(6);
            }
            break;
        case 6: // unseen a while, then in front again: drawn afresh the first frame
            if (t.frames == 4)
            {
                idlePut(64.f);
            }
            else if (t.frames == 5) // (the frame it was put there: its render)
            {
                t.tally.check(idleLast.redrawn0 >= 1, idleTestName, "back in front: drawn afresh the first frame");
                Con_Printf("worldui_idle: back in front: %s\n", idleLast.redrawn0 >= 1 ? "drawn afresh" : "NOT drawn");
            }
            else if (t.frames == 6) // (and queued for the scene from the next)
            {
                t.tally.check(idleLast.queued0 == 1, idleTestName, "back in front: queued");
                next(99);
            }
            break;
        default:
            Cvar_SetValueQuick(&vr_worldui_refresh, t.wasRefresh);
            Cvar_SetValueQuick(&vr_worldui_cull, t.wasCull);
            t.tally.verdict(idleTestName);
            t.stage = 0;
            break;
    }
}

void faceTestEnd()
{
    st.mock[HAND_MAIN].on = st.mock[HAND_OFF].on = false;
    if (st.faceTest.setting)
    {
        Cvar_Set(st.faceTest.setting->name, st.faceTest.was.cStr());
    }
    Cvar_SetValueQuick(&vr_worldui_refresh, st.faceTest.wasRefresh);
    st.faceTest.tally.verdict("worldui_face_test");
    st.faceTest = FaceTest{};
}

void faceTestFrame()
{
    constexpr const char* name = "worldui_face_test";
    FaceTest&             t    = st.faceTest;
    if (t.step < 0)
    {
        return;
    }
    const auto next = [&](int step)
    {
        t.step     = step;
        t.frames   = 0;
        t.compared = t.differ = t.worst = t.differing = t.changes = 0;
        t.arrows                                                  = 0;
        for (const Panel& p : st.panels)
        {
            t.arrows -= p.arrows;
        }
    };
    const auto same = [&](int least, const char* what)
    {
        int arrows = t.arrows;
        for (const Panel& p : st.panels)
        {
            arrows += p.arrows;
        }
        t.tally.check(t.compared >= least && t.differ == 0,
                      name,
                      va("%s: %d faces compared, %d of them not as drawn afresh (%d values, by at most %d); the arrow alone drawn %d times",
                         what,
                         t.compared,
                         t.differing,
                         t.differ,
                         t.worst,
                         arrows));
    };
    MockPointer&   mock  = st.mock[HAND_MAIN];
    MockPointer&   other = st.mock[HAND_OFF];
    const unsigned both  = t.step > 0 ? (1u << t.panels[0]) | (1u << t.panels[1]) : 0u;
    if (++t.frames > 400)
    {
        t.tally.check(false, name, va("step %d: timed out", t.step));
        faceTestEnd();
        return;
    }
    switch (t.step)
    {
        case 0:
        {
            if (t.frames < 40)
            {
                return;
            }
            glm::vec3 eye, fwd;
            viewRay(eye, fwd);
            int found = 0;
            for (int i = 0; i < static_cast<int>(st.panels.size()) && found < 2; i++)
            {
                const Panel& p = st.panels[i];
                if (shown(p) && p.drawn && !p.bindScreen && inView(p, eye, fwd) && seenFrom(p, eye) &&
                    glm::distance(eye, p.origin) < za::max(vr_worldui_draw_distance.value, 64.f))
                {
                    t.panels[found++] = i;
                }
            }
            t.tally.check(found == 2, name, va("two menu panels in view (%d, %d)", t.panels[0], t.panels[1]));
            if (found < 2)
            {
                faceTestEnd();
                return;
            }
            mock = {true, t.panels[0], {0.5f, 0.5f}};
            next(1);
            return;
        }
        case 1:
            t.want = t.frames == 10 ? both : 0u;
            if (t.frames > 10)
            {
                same(2, "the pointer still");
                next(2);
            }
            return;
        case 2:
        {
            // (Across and down the whole face: rows, the values, the scrollbar's column.)
            const float at = static_cast<float>(t.frames) / 60.f;
            mock.face      = {0.04f + 0.95f * (t.frames % 30) / 30.f, 0.04f + 0.92f * za::min(at, 1.f)};
            t.want         = t.frames % 7 == 0 ? both : 0u;
            if (t.frames > 60)
            {
                t.want = 0u;
                same(16, "the pointer moving");
                mock.on = false;
                next(3);
            }
            return;
        }
        case 3:
            t.want = t.frames == 1 || t.frames == 3 ? both : 0u;
            if (t.frames > 3)
            {
                same(4, "the pointer gone from it");
                mock  = {true, t.panels[0], {0.3f, 0.3f}};
                other = {true, t.panels[1], {0.6f, 0.6f}};
                next(4);
            }
            return;
        case 4:
            mock.face.x += 0.011f;
            other.face.y -= 0.013f;
            t.want = t.frames % 5 == 0 ? both : 0u;
            if (t.frames > 30)
            {
                t.want = 0u;
                same(12, "two pointers on two panels, both moving");
                mock.on = other.on = false;
                next(5);
            }
            return;
        case 5:
            t.want = t.frames == 4 ? both : 0u;
            if (t.frames > 4)
            {
                same(2, "both gone");
                t.slider = 0;
                t.v      = 0.04f;
                mock     = {true, t.panels[0], {acrossAt(t.panels[0], 212.f), t.v}};
                next(6);
            }
            return;
        case 6:
        {
            // A slider's row down the first panel, else the other; none on either: the first setting's row met.
            if (t.frames % 3 != 0)
            {
                return;
            }
            const int   panel   = t.panels[t.slider];
            cvar_t*     setting = nullptr;
            float       y0 = 0.f, y1 = 0.f;
            const char* label = menu::worldRow(panel, setting);
            // (The row's own place: over the page's name the selection is still the last row crossed.)
            const bool onRow  = pm().hit.valid && pm().hit.panel == panel && label[0] &&
                                menu::worldRowSpan(panel, st.panels[panel].page, label, y0, y1) &&
                                pm().hit.menu.y >= y0 && pm().hit.menu.y <= y1;
            const bool slides = setting && onRow && menu::worldRowSlider(panel);
            if (setting && onRow && (slides || t.rowPanel < 0))
            {
                const Panel& p = st.panels[panel];
                t.rowPanel     = t.slider;
                t.slides       = slides;
                t.rowAt = {acrossAt(panel, 212.f), ((y0 + y1) * 0.5f - p.view.y) / za::max(p.view.w - p.view.y, 1.f)};
            }
            t.v += 0.02f;
            if (t.v > 0.97f)
            {
                t.v = 0.04f;
                t.slider++;
            }
            if (slides || t.slider > 1)
            {
                if (t.rowPanel < 0)
                {
                    t.tally.check(false, name, "a setting's row on either panel");
                    faceTestEnd();
                    return;
                }
                t.slider = t.rowPanel;
                mock     = {true, t.panels[t.slider], t.rowAt};
                next(9);
                return;
            }
            mock = {true, t.panels[t.slider], {acrossAt(t.panels[t.slider], 212.f), t.v}};
            return;
        }
        case 9:
        {
            // The pointer settled on the row's middle, then the press.
            const int panel = t.panels[t.slider];
            t.want          = t.frames == 5 ? 1u << panel : 0u;
            if (t.frames < 6)
            {
                return;
            }
            cvar_t* setting = nullptr;
            (void)menu::worldRow(panel, setting);
            if (!setting)
            {
                t.tally.check(false, name, "the row's setting under the pointer");
                faceTestEnd();
                return;
            }
            same(1, "on the row to press");
            t.prior   = t.fresh;
            t.setting = setting;
            t.was     = za::String{setting->string};
            t.last    = t.was;
            next(7);
            t.before = st.panels[panel].redraws;
            (void)(vrActive() ? worldui::button(HAND_MAIN, posing::Button::Trigger, true) : worldui::attack(true));
            t.want = 1u << panel;
            return;
        }
        case 7:
        {
            const int panel = t.panels[t.slider];
            if (t.frames == 1)
            {
                const bool changed = t.prior.size() != t.face.size() ||
                                     ZA_MEMCMP(t.prior.data(), t.face.data(), t.face.size()) != 0;
                t.tally.check(pm().held && changed && st.panels[panel].redraws > t.before && t.compared == 1 && t.differ == 0,
                              name,
                              va("the press on %s (%s -> %s): its panel's picture %s in that frame, %d values not as drawn afresh",
                                 t.setting->name,
                                 t.was.cStr(),
                                 t.setting->string,
                                 changed ? "changed" : "THE SAME",
                                 t.differ));
            }
            if (ZA_STRCMP(t.last.cStr(), t.setting->string) != 0)
            {
                t.last = za::String{t.setting->string};
                t.changes++;
            }
            mock.face.x = acrossAt(panel, 212.f + (t.slides ? 2.f * static_cast<float>(t.frames) : 0.f));
            t.want      = 1u << panel;
            if (t.frames > 30)
            {
                t.want = 0u;
                same(30,
                     va("%s %s, its value changed in %d frames, its own panel",
                        t.setting->name,
                        t.slides ? "dragged" : "held",
                        t.changes));
                if (t.slides)
                {
                    t.tally.check(t.changes >= 3, name, va("the slider moved (%s -> %s)", t.was.cStr(), t.setting->string));
                }
                (void)(vrActive() ? worldui::button(HAND_MAIN, posing::Button::Trigger, false) : worldui::attack(false));
                next(8);
            }
            return;
        }
        case 8:
            t.want = t.frames == 3 ? both : 0u;
            if (t.frames > 3)
            {
                same(2, "let go, three frames later both panels");
                faceTestEnd();
            }
            return;
        default:
            faceTestEnd();
            return;
    }
}

void faceTest_f()
{
    readMap();
    if (st.faceTest.step >= 0)
    {
        return;
    }
    st.faceTest.wasRefresh = vr_worldui_refresh.value;
    st.faceTest.step       = 0;
    st.mock[HAND_MAIN].on = st.mock[HAND_OFF].on = false;
    Cvar_SetValueQuick(&vr_worldui_refresh, 0.f);
    Con_Printf("worldui_face_test: started\n");
}

void idleTest_f()
{
    testPanel();
    if (st.panels.empty())
    {
        Con_Printf("%s: FAIL usage: vr_worldui_idle_test in vrtutorial\n", idleTestName);
        testkit::verdict(idleTestName, 0, 1);
        return;
    }
    idleTest            = IdleTest{};
    idleTest.wasRefresh = vr_worldui_refresh.value;
    idleTest.wasCull    = vr_worldui_cull.value;
    idleTest.stage      = 1;
}

void headTest_f()
{
    testPanel();
    ht      = HeadTest{};
    ht.step = 0;
    Con_Printf("worldui_head_test: started\n");
}

void headTestEnd()
{
    Cbuf_AddText(
        "tune_reset vr_flat_wuitext_head\ntune_reset vr_flat_wuitext_head_above\ntune_reset vr_flat_wuitext_head_below\n");
    Cvar_SetValueQuick(&vr_worldui_refresh, ht.wasRefresh);
    ht.step = -1;
    ht.tally.verdict("worldui_head_test");
}

void headTestFrame()
{
    HeadTest& t = ht;
    if (t.step < 0)
    {
        return;
    }
    constexpr const char* name = "worldui_head_test";
    if (++t.frames > 300)
    {
        t.tally.check(false, name, va("step %d: timed out", t.step));
        headTestEnd();
        return;
    }
    struct Change
    {
        const char* cvar;
        const char* value;
    };
    // (Each tunable at two values; the second step of a pair is checked against the first.)
    static constexpr Change changes[]{{"vr_flat_wuitext_head", "1"},
                                      {"vr_flat_wuitext_head", "2.5"},
                                      {"vr_flat_wuitext_head_above", "0"},
                                      {"vr_flat_wuitext_head_above", "14"},
                                      {"vr_flat_wuitext_head_below", "0"},
                                      {"vr_flat_wuitext_head_below", "14"}};
    constexpr int           count = static_cast<int>(sizeof(changes) / sizeof(changes[0]));
    if (t.step == 0)
    {
        if (st.panels.empty() || st.panels[0].page < 0 || !st.panels[0].drawn)
        {
            return;
        }
        for (int i = 0; i < static_cast<int>(st.panels.size()); i++)
        {
            t.panel = !ZA_STRCMP(menu::pageTitle(st.panels[i].page), "Turning and Looking") ? i : t.panel;
        }
        if (t.panel < 0)
        {
            t.tally.check(false, name, "the Turning and Looking panel");
            headTestEnd();
            return;
        }
        t.wasRefresh = vr_worldui_refresh.value;
        Cvar_SetValueQuick(&vr_worldui_refresh, 0.f); // (drawn again on a change alone)
        const Panel& p = st.panels[t.panel];
        t.target       = p.origin + p.normal * 64.f;
        Cbuf_InsertText(va("setpos %g %g %g 0 %g 0\n",
                           t.target.x,
                           t.target.y,
                           t.target.z - 22.f,
                           glm::degrees(za::atan2(-p.normal.y, -p.normal.x))));
        t.step   = 1;
        t.frames = 0;
        return;
    }
    const glm::vec3 eye{r_refdef.vieworg[0], r_refdef.vieworg[1], r_refdef.vieworg[2]};
    if (t.step == 1)
    {
        if (t.frames < 6 || glm::distance(eye, t.target) > 30.f)
        {
            return;
        }
        t.step   = 2;
        t.frames = 0;
        t.before = -1;
        return;
    }
    const int c = t.step - 2;
    if (c >= count)
    {
        headTestEnd();
        return;
    }
    cl.viewangles[PITCH] = 0.f;
    const Panel& p       = st.panels[t.panel];
    if (t.before < 0)
    {
        t.before = p.redraws;
        Cbuf_AddText(va("tune %s %s\n", changes[c].cvar, changes[c].value));
        return;
    }
    float box[4]{};
    if (p.redraws <= t.before || t.frames < 2 || !menu::worldNameBox(t.panel, box))
    {
        return; // (the tune runs next frame; the panel is drawn again after it)
    }
    if (c % 2 == 1)
    {
        const float delta = c < 2 ? box[2] - t.was[2] : c < 4 ? box[1] - t.was[1] : box[3] - t.was[3];
        t.tally.check(delta > 0.5f,
                      name,
                      va("%s %s: drawn again within %d frames; the name's size %g -> %g, y %g -> %g, rows' top %g -> %g",
                         changes[c].cvar,
                         changes[c].value,
                         t.frames,
                         t.was[2],
                         box[2],
                         t.was[1],
                         box[1],
                         t.was[3],
                         box[3]));
        if (c < 2)
        {
            t.tally.check(za::fabs(box[0] - t.was[0]) > 0.5f,
                          name,
                          va("the bigger name's left edge moved (%g -> %g): still centred", t.was[0], box[0]));
        }
    }
    for (int i = 0; i < 4; i++)
    {
        t.was[i] = box[i];
    }
    t.step++;
    t.frames = 0;
    t.before = -1;
}

// vr_worldui_map_test [nobuttons] [page title ...] (any map; written for vrstart's settings pavilion, his note
// vrstart_2026-11-30_17-01-41): the named pages each on a panel of the map; with "nobuttons", no setting buttons
// (vr_setup_option) left in it. Then each panel in turn, stood in front of it: drawn, the mock pointer down its face
// finds rows and only this mode's (no headset-only setting on a flat screen, no desktop one in a headset), and a click
// on its last row with a setting changes it (put back at once). Ends "worldui_map_test: N passed, M failed".
struct MapTest
{
    int                    step{-1};
    int                    frames{0};
    int                    panel{0};
    float                  scanV{0.f};
    int                    rows{0};
    int                    wrong{0};
    za::String             lastRow;
    za::String             wrongNames;
    za::String             clickRow; // the row with it: clicked at its middle, as laid out (MockPointer::row)
    cvar_t*                setting{nullptr};
    za::String             was;
    glm::vec3              target{0.f};
    float                  wasDropdown{0.f};
    za::Vector<za::String> want;
    bool                   noButtons{false};
    // (tutfix3) The layout sweep: every value of every row set in turn (menu::worldPageValues), the panel's part shown
    // and its image's size the same through them all; the settings put back after.
    za::Vector<cvar_t*>    sweepSettings;
    za::Vector<za::String> sweepValues;
    za::Vector<za::String> sweepWas;
    int                    sweepAt{0};
    int                    sweepRedraws{0};
    int                    sweepMoved{0};
    glm::vec4              sweepView{0.f};
    glm::ivec2             sweepPixels{0};
    za::String             sweepFirstMoved;
    // (hutpanels) Every setting a row down the panels' faces showed, for vrstart's pavilion's checks (mapTestEnd).
    za::Vector<za::String> seen;
    testkit::Tally         tally;
};
MapTest mt; // seat-shared

void sweepRestore()
{
    for (int i = static_cast<int>(mt.sweepSettings.size()) - 1; i >= 0; i--)
    {
        Cvar_Set(mt.sweepSettings[i]->name, mt.sweepWas[i].cStr());
    }
    mt.sweepSettings.clear();
    mt.sweepValues.clear();
    mt.sweepWas.clear();
}

void mapTest_f()
{
    readMap();
    mt = MapTest{};
    for (int i = 1; i < Cmd_Argc(); i++)
    {
        if (!ZA_STRCMP(Cmd_Argv(i), "nobuttons"))
        {
            mt.noButtons = true;
        }
        else
        {
            mt.want.pushBack(za::String{Cmd_Argv(i)});
        }
    }
    mt.wasDropdown = vr_menu_dropdown.value;
    Cvar_SetValueQuick(&vr_menu_dropdown, 0.f); // (a click steps a choice)
    mt.step = 0;
    Con_Printf("worldui_map_test: started\n");
}

// vrstart's settings pavilion (hutpanels, his words 2026-12-11): the headset's rows a flat screen never shows (its body
// full always, no tips, forward speed or swimming row) shown in a headset; a flat screen's own; the retired weapon mode
// in neither.
void hutChecks()
{
    if (!cl.worldmodel || !ZA_STRSTR(cl.worldmodel->name, "/vrstart.bsp"))
    {
        return;
    }
    const auto was = [](const char* name)
    {
        for (const za::String& s : mt.seen)
        {
            if (!ZA_STRCMP(s.cStr(), name))
            {
                return true;
            }
        }
        return false;
    };
    // hubhut (his words 2026-12-19: "all the interactive panels had the same width/height as the biggest one of them"):
    // one size, letters of one size, every page's rows inside its face, in this mode.
    const Panel* first = nullptr;
    int          sized = 0;
    bool         same = true, fits = true;
    for (const Panel& p : st.panels)
    {
        if (!p.fit || p.height <= 0.f || !shown(p))
        {
            continue;
        }
        sized++;
        first = first ? first : &p;
        same  = same && za::fabs(p.halfW - first->halfW) < 0.01f && za::fabs(p.halfH - first->halfH) < 0.01f &&
                za::fabs((p.view.z - p.view.x) - (first->view.z - first->view.x)) < 1.f;
        fits  = fits && p.fitAcross > 0.f && p.fitAcross <= p.view.z - p.view.x + 1.f;
    }
    mt.tally.check(sized == 4 && same,
                   "worldui_map_test",
                   va("vrstart's pavilion: its %d panels one size, their letters too", sized));
    mt.tally.check(sized == 4 && fits, "worldui_map_test", "vrstart's pavilion: every panel's rows inside its face");
    for (const Panel& p : st.panels)
    {
        if (p.fit && p.height > 0.f && shown(p))
        {
            Con_Printf("worldui_map_test: page %d needs %.0f menu units across, all show %.0f\n",
                       p.page,
                       p.fitAcross,
                       p.view.z - p.view.x);
        }
    }
    constexpr const char* bothRows[]{"vr_rain", "vr_ambient_light", "vr_light_contrast"};
    for (const char* n : bothRows)
    {
        mt.tally.check(was(n), "worldui_map_test", va("vrstart's pavilion shows %s", n));
    }
    constexpr const char* vrRows[]{"vr_body_mode",
                                   "vr_tips",
                                   "cl_forwardspeed",
                                   "vr_swim",
                                   "vr_reload_mode",
                                   "vr_snap_turn",
                                   "vr_render_scale",
                                   "vr_menu_grass",
                                   "vr_gamma",
                                   "vr_forcegrab_button",
                                   "vr_forcegrab_aim",
                                   "vr_forcegrab_leniency"};
    constexpr const char*
        flatRows[]{"vr_reload_mode", "vr_menu_flat_crosshair", "vr_flat_upscale", "vr_menu_grass", "gamma", "cl_alwaysrun"};
    if (vrActive())
    {
        for (const char* n : vrRows)
        {
            mt.tally.check(was(n), "worldui_map_test", va("vrstart's pavilion shows %s (headset)", n));
        }
    }
    else
    {
        for (const char* n : flatRows)
        {
            mt.tally.check(was(n), "worldui_map_test", va("vrstart's pavilion shows %s (flat screen)", n));
        }
        for (const char* n : vrRows)
        {
            const bool both = !ZA_STRCMP(n, "vr_menu_grass") || !ZA_STRCMP(n, "vr_reload_mode");
            mt.tally.check(both || !was(n), "worldui_map_test", va("vrstart's pavilion hides %s on a flat screen", n));
        }
    }
}

void mapTestEnd()
{
    hutChecks();
    sweepRestore();
    st.mock[HAND_MAIN].on = false;
    Cvar_SetValueQuick(&vr_menu_dropdown, mt.wasDropdown);
    mt.step = -1;
    mt.tally.verdict("worldui_map_test");
}

// A setting the other mode's rows hold (the pavilion's and vrtutorial's pages): hidden on a world panel in this mode.
[[nodiscard]] bool otherModeSetting(const cvar_t& c, bool vr)
{
    static constexpr const char*
                                 headsetOnly[]{"vr_snap_turn",
                                               "vr_turn_speed",
                                               "vr_stick_swap",
                                               "vr_bodycal_seated",
                                               "vr_world_scale",
                                               "vr_comfort_preset",
                                               "vr_movement_mode",
                                               "vr_teleport_enabled",
                                               "vr_hud_mode",
                                               "vr_crosshair",
                                               "vr_weapon_grip_mode",
                                               "vr_gadget_arm",
                                               "vr_flashlight_side",
                                               "vr_2h_mode",
                                               "vr_body_mode",
                                               "vr_tips",
                                               "cl_forwardspeed",
                                               "vr_swim",
                                               "vr_armrun",
                                               "vr_armrun_leniency",
                                               "vr_render_scale",
                                               "vr_upscale",
                                               "vr_bloom",
                                               "vr_forcegrab_button",
                                               "vr_forcegrab_aim"};
    static constexpr const char* desktopOnly[]{"vr_menu_flat_crosshair", "sensitivity", "fov", "m_pitch"};
    if (vr)
    {
        if (!ZA_STRNCMP(c.name, "vr_flat_", 8))
        {
            return true;
        }
        for (const char* n : desktopOnly)
        {
            if (!ZA_STRCMP(c.name, n))
            {
                return true;
            }
        }
        return false;
    }
    for (const char* n : headsetOnly)
    {
        if (!ZA_STRCMP(c.name, n))
        {
            return true;
        }
    }
    return false;
}

void mapTestFrame()
{
    MapTest& t = mt;
    if (t.step < 0)
    {
        return;
    }
    constexpr const char* name = "worldui_map_test";
    if (++t.frames > 300)
    {
        t.tally.check(false, name, va("panel %d, step %d: timed out", t.panel, t.step));
        if (t.setting)
        {
            Cvar_Set(t.setting->name, t.was.cStr());
        }
        mapTestEnd();
        return;
    }
    const auto next = [](int step)
    {
        mt.step   = step;
        mt.frames = 0;
    };
    const int  count = static_cast<int>(st.panels.size());
    const bool vr    = vrActive();
    switch (t.step)
    {
        case 0:
        {
            t.tally.check(count > 0, name, va("the map's panels read: %d", count));
            for (int i = 0; i < count; i++)
            {
                t.tally.check(st.panels[i].page >= 0 || st.panels[i].bindScreen, // (tutbinds: a screen, no menu page)
                              name,
                              va("panel %d: its page \"%s\" found", i, st.panels[i].pageName.cStr()));
            }
            for (const za::String& w : t.want)
            {
                bool found = false;
                for (int i = 0; i < count; i++)
                {
                    found = found || (st.panels[i].page >= 0 && !ZA_STRCMP(menu::pageTitle(st.panels[i].page), w.cStr()));
                }
                t.tally.check(found, name, va("a panel shows \"%s\"", w.cStr()));
            }
            if (t.noButtons)
            {
                const char* ents = cl.worldmodel ? cl.worldmodel->entities : nullptr;
                t.tally.check(ents && !ZA_STRSTR(ents, "vr_setup_option"),
                              name,
                              "no setting buttons (vr_setup_option) left in the map");
            }
            if (count == 0)
            {
                mapTestEnd();
                return;
            }
            t.panel = 0;
            next(1);
            return;
        }
        case 1:
        {
            // In front of it, 64 units off, facing it (the eye 22 over the origin).
            const Panel& p = st.panels[t.panel];
            if (!shown(p))
            {
                // (A page with none of this mode's rows: no panel at all, tutfix3. Not drawn, not pointed at.)
                t.tally.check(p.page >= 0 || p.bindScreen,
                              name,
                              va("panel %d \"%s\": none of this mode's rows, not shown", t.panel, p.pageName.cStr()));
                next(6);
                t.frames = 2;
                return;
            }
            t.target = p.origin + p.normal * 64.f;
            Cbuf_InsertText(va("setpos %g %g %g 0 %g 0\n",
                               t.target.x,
                               t.target.y,
                               t.target.z - 22.f,
                               glm::degrees(za::atan2(-p.normal.y, -p.normal.x))));
            st.mock[HAND_MAIN].on = false;
            next(2);
            return;
        }
        case 2:
        {
            const Panel&    p = st.panels[t.panel];
            const glm::vec2 eye{r_refdef.vieworg[0], r_refdef.vieworg[1]};
            if (t.frames < 6 || glm::distance(eye, glm::vec2{t.target.x, t.target.y}) > 30.f || !p.drawn || !p.face.tex)
            {
                return;
            }
            t.tally.check(true,
                          name,
                          va("panel %d \"%s\": drawn from in front (%.0f x %.0f units)",
                             t.panel,
                             p.bindScreen ? p.pageName.cStr() : menu::pageTitle(p.page),
                             p.halfW * 2.f,
                             p.halfH * 2.f));
            if (p.bindScreen)
            {
                next(6); // (no menu rows on it)
                return;
            }
            t.scanV = 0.02f;
            t.rows = t.wrong = 0;
            t.lastRow        = za::String{};
            t.wrongNames     = za::String{};
            t.clickRow       = za::String{};
            t.setting        = nullptr;
            // (The layout sweep first, the pointer off its rows.)
            menu::worldPageValues(p.page, t.sweepSettings, t.sweepValues);
            t.sweepWas.clear();
            for (cvar_t* c : t.sweepSettings)
            {
                t.sweepWas.pushBack(za::String{c->string});
            }
            t.sweepAt         = 0;
            t.sweepMoved      = 0;
            t.sweepFirstMoved = za::String{};
            t.sweepView       = p.view;
            t.sweepPixels     = p.facePixels;
            next(10);
            return;
        }
        case 10:
        {
            // The next value set (none left: the verdict, the settings put back, on to the rows' scan).
            const Panel& p = st.panels[t.panel];
            if (t.sweepAt >= static_cast<int>(t.sweepSettings.size()))
            {
                t.tally.check(t.sweepMoved == 0,
                              name,
                              va("panel %d \"%s\": the same layout through its rows' %d values (%.0f..%.0f x %.0f..%.0f, %dx%d px)%s%s",
                                 t.panel,
                                 menu::pageTitle(p.page),
                                 static_cast<int>(t.sweepSettings.size()),
                                 t.sweepView.x,
                                 t.sweepView.z,
                                 t.sweepView.y,
                                 t.sweepView.w,
                                 t.sweepPixels.x,
                                 t.sweepPixels.y,
                                 t.sweepMoved ? ": changed with " : "",
                                 t.sweepFirstMoved.cStr()));
                sweepRestore();
                st.mock[HAND_MAIN] = {true, t.panel, {0.67f, t.scanV}};
                next(3);
                return;
            }
            if (!ZA_STRCMP(t.sweepSettings[t.sweepAt]->string, t.sweepValues[t.sweepAt].cStr()))
            {
                t.sweepAt++; // (already so: shown as it is)
                t.frames = 0;
                return;
            }
            t.sweepRedraws = p.redraws;
            Cvar_Set(t.sweepSettings[t.sweepAt]->name, t.sweepValues[t.sweepAt].cStr());
            next(11);
            return;
        }
        case 11:
        {
            // Drawn again with it (a setting changed: its look), its part shown compared.
            const Panel& p = st.panels[t.panel];
            if (t.frames < 2 || p.redraws == t.sweepRedraws)
            {
                return;
            }
            const glm::vec4 d = glm::abs(p.view - t.sweepView);
            if (d.x > 0.5f || d.y > 0.5f || d.z > 0.5f || d.w > 0.5f || p.facePixels != t.sweepPixels)
            {
                if (!t.sweepMoved++)
                {
                    t.sweepFirstMoved = za::String{
                        va("%s %s (%.0f..%.0f x %.0f..%.0f, %dx%d px)",
                           t.sweepSettings[t.sweepAt]->name,
                           t.sweepValues[t.sweepAt].cStr(),
                           p.view.x,
                           p.view.z,
                           p.view.y,
                           p.view.w,
                           p.facePixels.x,
                           p.facePixels.y)};
                }
            }
            t.sweepAt++;
            next(10);
            return;
        }
        case 3:
        {
            // Down the face, a step a frame: the rows under the pointer (the mouse moved there last frame).
            cvar_t*     setting = nullptr;
            const char* row     = pm().hit.valid && pm().hit.panel == t.panel ? menu::worldRow(t.panel, setting) : "";
            // (The click goes to the row's own middle: above the first row, over the page's name, and below the last
            // one the margin keeps it selected but a click there hits nothing.)
            const bool newRow = row[0] && ZA_STRCMP(row, t.lastRow.cStr()) != 0;
            if (setting && !otherModeSetting(*setting, vr) && newRow)
            {
                t.setting  = setting;
                t.clickRow = za::String{row};
            }
            if (newRow)
            {
                t.rows++;
                t.lastRow = za::String{row};
                if (setting)
                {
                    t.seen.pushBack(za::String{setting->name});
                }
                if (setting && otherModeSetting(*setting, vr))
                {
                    t.wrong++;
                    t.wrongNames += za::String{setting->name};
                    t.wrongNames += za::String{" "};
                }
            }
            // (Steps finer than a tall panel's rows, runpanel3: Next Run's are 0.022 of its face, and a coarser step
            // could first meet the last row at its foot, its click then below it.)
            t.scanV += 0.01f;
            if (t.scanV < 0.99f)
            {
                st.mock[HAND_MAIN].face.y = t.scanV;
                return;
            }
            const Panel& p = st.panels[t.panel];
            // (A page with one row of this mode's, the tutorial's Moving on a flat screen, shows that one.)
            const int pageRows = menu::worldPageRows(p.page);
            t.tally.check(t.rows >= za::max(za::min(pageRows, 2), 1) && t.wrong == 0,
                          name,
                          va("panel %d \"%s\": %d rows down its face of its %d, this mode's (%s) alone%s%s",
                             t.panel,
                             menu::pageTitle(p.page),
                             t.rows,
                             pageRows,
                             vr ? "headset" : "flat screen",
                             t.wrong ? ": the other mode's " : "",
                             t.wrongNames.cStr()));
            if (!t.setting)
            {
                t.tally.check(false, name, va("panel %d: a row with a setting", t.panel));
                next(6);
                return;
            }
            t.was                     = za::String{t.setting->string};
            st.mock[HAND_MAIN].row    = t.clickRow;
            st.mock[HAND_MAIN].face.x = 0.67f;
            next(4);
            return;
        }
        case 4:
            if (t.frames < 2)
            {
                return; // (the mouse there)
            }
            Cmd_ExecuteString("+attack", src_command);
            next(5);
            return;
        case 5:
        {
            // (tutbinds: a key's row clicked waits for its key and changes nothing yet; Escape cancels it.)
            if (menu::worldCapture() == t.panel)
            {
                Cmd_ExecuteString("-attack", src_command);
                menu::worldCaptureKey(K_ESCAPE);
                t.tally.check(menu::worldCapture() < 0 && !ZA_STRCMP(t.setting->string, t.was.cStr()),
                              name,
                              va("panel %d: a click on the key row \"%s\" waits for a key, Escape cancels (%s %s)",
                                 t.panel,
                                 t.clickRow.cStr(),
                                 t.setting->name,
                                 t.setting->string));
                t.setting = nullptr;
                next(6);
                return;
            }
            const bool changed = ZA_STRCMP(t.setting->string, t.was.cStr()) != 0;
            if (!changed && t.frames < 10)
            {
                return;
            }
            Cmd_ExecuteString("-attack", src_command);
            if (!changed && st.mock[HAND_MAIN].face.x < 0.8f)
            {
                // (A bar set where it is clicked may already be there: once more, further along it.)
                st.mock[HAND_MAIN].face.x = 0.88f;
                next(4);
                return;
            }
            t.tally.check(changed,
                          name,
                          va("panel %d: a click changed %s (%s -> %s)",
                             t.panel,
                             t.setting->name,
                             t.was.cStr(),
                             t.setting->string));
            Cvar_Set(t.setting->name, t.was.cStr());
            t.setting = nullptr;
            next(6);
            return;
        }
        case 6:
            if (t.frames < 2)
            {
                return; // (the click let go)
            }
            t.panel++;
            if (t.panel >= count)
            {
                mapTestEnd();
                return;
            }
            next(1);
            return;
        default:
            mapTestEnd();
            return;
    }
}

// ---------------------------------------------------------------------------------------------------------------------
// vr_runpanel_test (vrstart; runpanel, his words 2026-12-03: the run setup immersive in VR, a tall panel 90 degrees
// left of the portal; runpanel2: flat play's too, on the platform before the portal). A headset or a flat screen alike:
// the Next Run panel is shown, stands left of the teleporter as one faces it, on the dais in front of it, beside the
// way in (a player's walk from the step into the portal clear), taller than wide, its middle near eye height, met by a
// laser from the teleporter's step; the pointer (the mock's laser; flat: the view's middle) down its face finds every
// Run Setup choice's row (the registry's shown rows, the difficulty aside: the start map's halls choose it); a click on
// Glass Cannon's row changes its pick, the flat Run Setup screen's own setting; its rows spaced out, the panel no
// taller than it fits on the dais (runpanel3, his words 2026-12-03: "get rid of the recap label ... add more vertical
// breathing room ... or make the slab and panel a bit shorter": no recap lines, the rows 1.45 apart, was 1.33); with
// vr_worldui 0 the teleporter's command opens the Run Setup screen instead (closed again); then the player put in the
// teleporter: the start map loads with that run (vr_run_glasscannon), no screen opened. The pick put back. Ends
// "runpanel_test: N passed, M failed".
struct RunPanelTest
{
    int                       step{-1};
    int                       frames{0};
    int                       panel{-1};
    glm::vec3                 portal{0.f}; // the teleporter's trigger's middle
    glm::vec3                 floor{0.f};  // ... and its bottom's middle
    glm::vec3                 stand{0.f};  // where one stands to step in (an origin)
    float                     scanV{0.f};
    za::Vector<const cvar_t*> seen;
    float                     clickV{-1.f};
    cvar_t*                   pick{nullptr}; // Glass Cannon's
    float                     was{0.f};
    float                     want{0.f};
    float                     wasDropdown{0.f};
    float                     wasWorldui{1.f};
    za::String                wasFolded; // vr_menu_folded before
    testkit::Tally            tally;
};
RunPanelTest rpt; // seat-shared

// His vr_menu_folded of 2026-12-05 (panelstudio): every Next Run section folded, which cut the panel down to its name.
// Run with it: a world panel's sections never fold (vr_menu.cpp foldsOn), so the panel is as it is with none.
constexpr const char* runPanelHisFolds =
    "Options - Height and Hand Calibration|Hands;Next Run|Enemies;Next Run|World;"
    "Next Run|Rules;Next Run|Presets";

constexpr const char* runPanelName   = "runpanel_test";
constexpr int         runPanelGiveUp = 72 * 30; // frames a step may take (the start map's load included)

// The map's teleporter to the start map (vrstart's: a trigger_changelevel, "map" "start"): its box's middle and floor.
[[nodiscard]] bool runPanelPortal(glm::vec3& mid, glm::vec3& floor)
{
    const char* data = cl.worldmodel ? cl.worldmodel->entities : nullptr;
    while (data)
    {
        data = COM_Parse(data);
        if (!data || com_token[0] != '{')
        {
            break;
        }
        bool trigger = false, toStart = false;
        char model[16]{};
        while (data)
        {
            data = COM_Parse(data);
            if (!data || com_token[0] == '}')
            {
                break;
            }
            char key[64];
            q_strlcpy(key, com_token, sizeof(key));
            data = COM_Parse(data);
            if (!data)
            {
                break;
            }
            if (!q_strcasecmp(key, "classname"))
            {
                trigger = !q_strcasecmp(com_token, "trigger_changelevel");
            }
            else if (!q_strcasecmp(key, "map"))
            {
                toStart = !q_strcasecmp(com_token, "start");
            }
            else if (!q_strcasecmp(key, "model"))
            {
                q_strlcpy(model, com_token, sizeof(model));
            }
        }
        for (int i = 1; trigger && toStart && model[0] && i < MAX_MODELS && cl.model_precache[i]; i++)
        {
            const qmodel_t* m = cl.model_precache[i];
            if (!q_strcasecmp(m->name, model))
            {
                const glm::vec3 lo{m->mins[0], m->mins[1], m->mins[2]}, hi{m->maxs[0], m->maxs[1], m->maxs[2]};
                mid   = (lo + hi) * 0.5f;
                floor = {mid.x, mid.y, lo.z};
                return true;
            }
        }
    }
    return false;
}

void runPanelEnd()
{
    RunPanelTest& t = rpt;
    if (t.pick)
    {
        Cvar_SetValueQuick(t.pick, t.was);
    }
    st.mock[HAND_MAIN].on = false;
    Cvar_SetValueQuick(&vr_menu_dropdown, t.wasDropdown);
    Cvar_SetValueQuick(&vr_worldui, t.wasWorldui);
    Cvar_Set("vr_menu_folded", t.wasFolded.cStr());
    Cmd_ExecuteString("-attack", src_command);
    t.step = -1;
    t.tally.verdict(runPanelName);
}

// A player's walk from `a` to `b` (origins) clear of the world (its hull 1, as SV_Move: the map's brushes only).
[[nodiscard]] bool clearWalk(const glm::vec3& a, const glm::vec3& b)
{
    if (!cl.worldmodel)
    {
        return false;
    }
    trace_t trace;
    ZA_MEMSET(&trace, 0, sizeof trace);
    trace.fraction = 1.f;
    vec3_t  from{a.x, a.y, a.z};
    vec3_t  to{b.x, b.y, b.z};
    hull_t& hull = cl.worldmodel->hulls[1];
    SV_RecursiveHullCheck(&hull, hull.firstclipnode, 0.f, 1.f, from, to, &trace);
    return trace.fraction >= 1.f && !trace.allsolid && !trace.startsolid;
}

// The pointer at (across, down) on the test's panel: the mock's laser in a headset, the view's middle on a flat screen.
void runPanelPoint(float across, float down)
{
    if (vrActive())
    {
        st.mock[HAND_MAIN] = {true, rpt.panel, {across, down}};
    }
    else
    {
        aimViewAt(rpt.panel, across, down);
    }
}

void runPanelTest_f()
{
    readMap();
    rpt             = RunPanelTest{};
    rpt.wasDropdown = vr_menu_dropdown.value;
    rpt.wasWorldui  = vr_worldui.value;
    rpt.wasFolded   = za::String{vr_menu_folded.string};
    Cvar_SetValueQuick(&vr_menu_dropdown, 0.f);   // (a click steps a choice)
    Cvar_Set("vr_menu_folded", runPanelHisFolds); // (panelstudio: his folds hide nothing on the panel)
    const int gc = runsetup::find("glasscannon");
    rpt.pick     = gc >= 0 ? runsetup::at(gc).pick : nullptr;
    rpt.was      = rpt.pick ? rpt.pick->value : 0.f;
    rpt.step     = 0;
    Con_Printf("%s: started (%s)\n", runPanelName, vrActive() ? "headset" : "flat screen");
}

void runPanelTestFrame()
{
    RunPanelTest& t = rpt;
    if (t.step < 0)
    {
        return;
    }
    const char* name = runPanelName;
    if (++t.frames > runPanelGiveUp)
    {
        t.tally.check(false, name, va("step %d: timed out", t.step));
        runPanelEnd();
        return;
    }
    const auto next = [](int step)
    {
        rpt.step   = step;
        rpt.frames = 0;
    };
    const int  page = menu::pageByTitle("Next Run");
    const bool vr   = vrActive();
    switch (t.step)
    {
        case 0:
        {
            for (int i = 0; i < static_cast<int>(st.panels.size()); i++)
            {
                t.panel = st.panels[i].page == page && page >= 0 ? i : t.panel;
            }
            const bool portal = runPanelPortal(t.portal, t.floor);
            t.tally.check(t.panel >= 0, name, "the map has the Next Run panel (func_vr_worldui \"Next Run\")");
            t.tally.check(portal, name, "the map has the teleporter to the start map");
            if (t.panel < 0 || !portal || !t.pick)
            {
                runPanelEnd();
                return;
            }
            // (vrstart's teleporter faces south, vrstart_gen.py GATE: one steps in facing north, +y; left is -x)
            const glm::vec3 facing{0.f, 1.f, 0.f}, left{-1.f, 0.f, 0.f};
            t.stand        = {t.floor.x - facing.x * 56.f, t.floor.y - facing.y * 56.f, t.floor.z + 26.f};
            const Panel& p = st.panels[t.panel];
            t.tally.check(shown(p) && worldui::showsPage(page),
                          name,
                          va("the panel is shown (%s: both modes', runpanel2)", vr ? "a headset" : "a flat screen"));
            const glm::vec2 to{p.origin.x - t.stand.x, p.origin.y - t.stand.y};
            const glm::vec2 dir      = glm::normalize(to);
            const float     side     = glm::dot(dir, glm::vec2{left.x, left.y});
            const float     facesYou = glm::dot(glm::vec2{p.normal.x, p.normal.y}, -dir);
            t.tally.check(side > 0.85f,
                          name,
                          va("the panel is left of the teleporter as one faces it (%.0f degrees off the left, %.0f units)",
                             glm::degrees(za::acos(za::clamp(side, -1.f, 1.f))),
                             glm::length(to)));
            t.tally.check(facesYou > 0.85f, name, "... its face turned to the teleporter's step");
            t.tally.check(za::fabs(p.origin.z - (t.floor.z + 46.f)) < 20.f,
                          name,
                          va("... its middle near eye height (%.0f units over the step)", p.origin.z - t.floor.z));
            // runpanel2 (his words 2026-12-03: "move it to the platform before the portal"): on the dais, in front of the
            // portal and near its step, beside the way in, which stays clear (a player's walk from the step into it).
            const float ahead = (t.portal.y - p.origin.y) * facing.y + (t.portal.x - p.origin.x) * facing.x;
            t.tally.check(ahead > 0.f && ahead < 96.f && glm::length(to) < 96.f,
                          name,
                          va("... on the platform before the portal (%.0f units in front of it, %.0f from the step)",
                             ahead,
                             glm::length(to)));
            const glm::vec3 in{t.portal.x, t.portal.y, t.stand.z};
            t.tally.check(clearWalk(t.stand, in), name, "... the walk from the step into the portal clear");
            Cbuf_InsertText(va("setpos %g %g %g 0 %g 0\n",
                               t.stand.x,
                               t.stand.y,
                               t.stand.z,
                               glm::degrees(za::atan2(-p.normal.y, -p.normal.x))));
            next(1);
            return;
        }
        case 1:
        {
            // Drawn, then a laser from the step's eye to the panel's middle meets it, nothing in the way.
            const Panel& p = st.panels[t.panel];
            if (t.frames < 6 || !p.drawn || !p.face.tex)
            {
                return;
            }
            t.tally.check(p.halfH > p.halfW,
                          name,
                          va("the panel is drawn, taller than wide (%.0f x %.0f units)", p.halfW * 2.f, p.halfH * 2.f));
            // Its rows' spacing over Quake's (its face's shape over its view's, in menu pixels): the recap lines gone
            // (runpanel3), their room spent on the rows' breathing room, the panel no taller than before (106.5).
            const float viewW   = p.view.z - p.view.x;
            const float viewH   = p.view.w - p.view.y;
            const float spacing = viewH > 0.f && p.halfW > 0.f ? (p.halfH / p.halfW) * (viewW / viewH) : 0.f;
            t.tally.check(spacing > 1.4f && p.halfH * 2.f < 108.f,
                          name,
                          va("... its rows spaced out (%.2f apart over Quake's; was 1.33), no taller than it was "
                             "(%.1f units; was 106.5)",
                             spacing,
                             p.halfH * 2.f));
            Con_Printf("%s: the panel %.1f units tall, its rows %.2f apart over Quake's\n", name, p.halfH * 2.f, spacing);
            const glm::vec3 eye{r_refdef.vieworg[0], r_refdef.vieworg[1], r_refdef.vieworg[2]};
            Hit             h;
            const float     reach = za::max(vr_worldui_reach.value, p.reach);
            t.tally.check(intersect(t.panel, eye, glm::normalize(p.origin - eye), reach, h) &&
                              clearLine(eye, h.point + p.normal),
                          name,
                          va("a laser from the teleporter's step meets it (%.0f units, reach %.0f)",
                             glm::distance(eye, p.origin),
                             reach));
            runPanelPoint(0.67f, 0.01f);
            t.scanV = 0.01f;
            next(2);
            return;
        }
        case 2:
        {
            // Down the face, a step a frame: each row's setting under the pointer (the mouse moved there last frame).
            cvar_t*     setting = nullptr;
            const char* row     = pm().hit.valid && pm().hit.panel == t.panel ? menu::worldRow(t.panel, setting) : "";
            if (row[0] && setting &&
                !za::anyOf(t.seen.begin(), t.seen.end(), [&](const cvar_t* c) { return c == setting; }))
            {
                t.seen.pushBack(setting);
                if (setting == t.pick)
                {
                    t.clickV = t.scanV; // (a step inside its row's top)
                }
            }
            t.scanV += 0.01f;
            if (t.scanV < 0.99f)
            {
                runPanelPoint(0.67f, t.scanV);
                return;
            }
            int        missing = 0;
            za::String names;
            for (int i = 0; i < runsetup::count(); i++)
            {
                const runsetup::Mutator& m = runsetup::at(i);
                if (!m.isShown() || !m.ownRow || !ZA_STRCMP(m.id, "skill") || runsetup::forcedValue(i) >= 0)
                {
                    continue;
                }
                if (!za::anyOf(t.seen.begin(), t.seen.end(), [&](const cvar_t* c) { return c == m.pick; }))
                {
                    missing++;
                    names += za::String{va("%s ", m.id)};
                }
            }
            t.tally.check(missing == 0,
                          name,
                          va("every Run Setup choice has its row on the panel (%d settings found)%s%s",
                             static_cast<int>(t.seen.size()),
                             missing ? ": missing " : "",
                             names.cStr()));
            const int skillRow = runsetup::find("skill");
            t.tally.check(skillRow >= 0 && !za::anyOf(t.seen.begin(),
                                                      t.seen.end(),
                                                      [&](const cvar_t* c) { return c == runsetup::at(skillRow).pick; }),
                          name,
                          "... and no Difficulty (the start map's halls choose it)");
            if (t.clickV < 0.f)
            {
                t.tally.check(false, name, "Glass Cannon's row found");
                runPanelEnd();
                return;
            }
            runPanelPoint(0.67f, t.clickV);
            next(3);
            return;
        }
        case 3:
            if (t.frames < 2)
            {
                runPanelPoint(0.67f, t.clickV);
                return; // (the mouse there)
            }
            Cmd_ExecuteString("+attack", src_command);
            next(4);
            return;
        case 4:
        {
            const bool changed = t.pick->value != t.was;
            if (!changed && t.frames < 10)
            {
                return;
            }
            Cmd_ExecuteString("-attack", src_command);
            t.want = t.pick->value;
            t.tally.check(changed,
                          name,
                          va("a click on Glass Cannon's row changed %s (%g -> %g)", t.pick->name, t.was, t.want));
            za::Vector<cvar_t*>    settings;
            za::Vector<za::String> values;
            menu::worldPageValues(menu::pageByTitle("Run Setup"), settings, values);
            t.tally.check(za::anyOf(settings.begin(), settings.end(), [&](const cvar_t* c) { return c == t.pick; }),
                          name,
                          "... the flat Run Setup screen's own setting");
            st.mock[HAND_MAIN].on = false;
            // vr_worldui 0 (no panels): the teleporter's command opens the Run Setup screen as before.
            Cvar_SetValueQuick(&vr_worldui, 0.f);
            Cmd_ExecuteString("vr_runsetup hub", src_command);
            next(6);
            return;
        }
        case 6:
        {
            if (menu::currentPage() != menu::pageByTitle("Run Setup") || key_dest != key_menu)
            {
                return;
            }
            t.tally.check(cl.worldmodel && ZA_STRSTR(cl.worldmodel->name, "/vrstart.bsp"),
                          name,
                          "vr_worldui 0: the teleporter's vr_runsetup hub opens the Run Setup screen (the map stays)");
            key_dest = key_game; // (closed unstarted, as a player's Back out of it)
            m_state  = m_none;
            Cvar_SetValueQuick(&vr_worldui, t.wasWorldui);
            // Into the teleporter (its middle, facing in): the start map with this run.
            Cbuf_InsertText(va("setpos %g %g %g 0 90 0\n", t.portal.x, t.portal.y, t.floor.z + 26.f));
            next(5);
            return;
        }
        case 5:
        {
            const bool inStart = cls.signon == SIGNONS && cl.worldmodel && ZA_STRSTR(cl.worldmodel->name, "/start.bsp");
            if (!inStart)
            {
                return;
            }
            const int gc = runsetup::find("glasscannon");
            t.tally.check(runsetup::activeValue(gc) == static_cast<int>(t.want),
                          name,
                          va("into the teleporter: the start map with the panel's run (vr_run_glasscannon %d, %s)",
                             runsetup::activeValue(gc),
                             runsetup::summary(false, false)));
            t.tally.check(key_dest == key_game, name, "... no Run Setup screen opened");
            runPanelEnd();
            return;
        }
        default:
            runPanelEnd();
            return;
    }
}

// ---------------------------------------------------------------------------------------------------------------------
// vr_calroom_test (vrcalibration; calibpanels, his VR note 2026-12-04: the room's right board's text replaced by a world
// menu that starts each calibration it named, a left one with the calibration's settings). Headset: both panels found,
// shown, inside their boards and clear of the figure and the front board, met by a laser from the calibration spot; on
// the right one ("Calibrations") each row clicked with the mock pointer starts its flow (the whole setup at its welcome,
// the height step alone run to its end, Floor Calibration, Body Calibration, the menu at Hand/Gun Calibration, Holster
// Setup), each then ended as a player would and the room back (the game's keys, nothing running); on the left one
// ("Calibration Settings") its rows found, a click on Hand Forward's bar moves the drawn hands at once and redraws the
// panel, a click on Position steps it (all put back). Flat screen: neither panel shown. Ends "calroom_test: N passed,
// M failed".
enum class CalAction
{
    Setup,
    Height,
    Floor,
    Body,
    Hands,
    Holsters,
};

struct CalActionRow
{
    const char* row;
    CalAction   action;
};

constexpr CalActionRow calActions[] = {
    {"Whole Calibration Again", CalAction::Setup},
    {"Height Setup", CalAction::Height},
    {"Floor Calibration", CalAction::Floor},
    {"Body Calibration", CalAction::Body},
    {"Hand/Gun Calibration", CalAction::Hands},
    {"Holster Setup", CalAction::Holsters},
};
constexpr int calActionCount = static_cast<int>(sizeof(calActions) / sizeof(calActions[0]));

constexpr const char* calSettingsRows[] =
    {"Position", "Height", "Floor Offset", "Handedness", "Upper Arm", "Forearm", "Show Controller", "Hand Forward", "Hand Roll"};

struct CalRoomTest
{
    int                    step{-1};
    int                    frames{0};
    int                    right{-1}, left{-1};
    int                    panel{-1}; // the one scanned
    float                  scanV{0.f};
    za::Vector<za::String> rows;    // the scanned panel's rows, their spots down its face
    za::Vector<float>      rowV;    // where each was first met
    za::Vector<float>      rowLast; // and last
    int                    action{0};
    bool                   pageSeen{false}; // (Body Calibration: its page reopened with the stop)
    float                  wasHeight{0.f}, wasHandX{0.f}, wasSeated{0.f};
    glm::vec3              offsetBefore{0.f};
    int                    redrawsBefore{0};
    testkit::Tally         tally;
};
CalRoomTest           crt; // seat-shared
constexpr const char* calRoomName = "calroom_test";

void calRoomEnd()
{
    CalRoomTest& t        = crt;
    st.mock[HAND_MAIN].on = false;
    Cmd_ExecuteString("-attack", src_command);
    Cvar_SetValueQuick(&vr_height_calibration, t.wasHeight);
    Cvar_SetValueQuick(&vr_menu_hands_x, t.wasHandX);
    Cvar_SetValueQuick(&vr_bodycal_seated, t.wasSeated);
    t.step = -1;
    t.tally.verdict(calRoomName);
}

[[nodiscard]] int calPanel(const char* title)
{
    for (int i = 0; i < static_cast<int>(st.panels.size()); i++)
    {
        if (st.panels[i].page >= 0 && !ZA_STRCMP(menu::pageTitle(st.panels[i].page), title))
        {
            return i;
        }
    }
    return -1;
}

[[nodiscard]] float calRowV(const char* row)
{
    for (int i = 0; i < static_cast<int>(crt.rows.size()); i++)
    {
        if (!ZA_STRCMP(crt.rows[i].cStr(), row))
        {
            // A step inside its top; the first row, met from the scan's start (selected over the page's name above
            // it, where a click hits nothing), a step above its foot.
            return crt.rowV[i] > 0.025f ? crt.rowV[i] : crt.rowLast[i] - 0.01f;
        }
    }
    return -1.f;
}

void calRoomTest_f()
{
    readMap();
    crt           = CalRoomTest{};
    crt.wasHeight = vr_height_calibration.value;
    crt.wasHandX  = vr_menu_hands_x.value;
    crt.wasSeated = vr_bodycal_seated.value;
    crt.step      = 0;
    Con_Printf("%s: started (%s)\n", calRoomName, vrActive() ? "headset" : "flat screen");
}

// Whether action `a`'s flow has started.
[[nodiscard]] bool calStarted(CalAction a)
{
    switch (a)
    {
        case CalAction::Setup:
            return setup::running() && !ZA_STRCMP(setup::stepName(), "welcome");
        case CalAction::Height:
            return setup::running() && !ZA_STRCMP(setup::stepName(), "height");
        case CalAction::Floor:
            return floorcal::active();
        case CalAction::Body:
            return bodycal::phase() == bodycal::Phase::Capturing;
        case CalAction::Hands:
            return key_dest == key_menu && menu::currentPage() == menu::pageByTitle("Hand/Gun Calibration");
        case CalAction::Holsters:
            return holstersetup::active();
    }
    return false;
}

// Ended as a player would (the setup stopped, the floor skipped, the poses stopped, the menu closed, Holster Setup
// cancelled); the height step ends by itself.
void calFinish(CalAction a)
{
    switch (a)
    {
        case CalAction::Setup:
            Cmd_ExecuteString("vr_setup_stop", src_command);
            break;
        case CalAction::Height:
            break;
        case CalAction::Floor:
            floorcal::skip();
            break;
        case CalAction::Body:
            bodycal::stop();
            break;
        case CalAction::Hands:
            menuui::backToGame(HAND_MAIN);
            break;
        case CalAction::Holsters:
            holstersetup::finish(false);
            break;
    }
}

void calRoomTestFrame()
{
    CalRoomTest& t = crt;
    if (t.step < 0)
    {
        return;
    }
    constexpr const char* name      = calRoomName;
    const bool            waitsLong = t.step == 6 && calActions[t.action].action == CalAction::Height;
    if (++t.frames > (waitsLong ? 1800 : 300))
    {
        t.tally.check(false, name, va("step %d (row %d): timed out", t.step, t.action));
        calRoomEnd();
        return;
    }
    const auto next = [](int step)
    {
        crt.step   = step;
        crt.frames = 0;
    };
    // The spot's eye turned to panel `i` (in a headset the view's yaw is the game's plus the head's: the mock's ahead).
    const auto face = [](int i)
    {
        const Panel& p = st.panels[i];
        Cbuf_InsertText(va("setpos 0 0 26 0 %g 0\n", glm::degrees(za::atan2(-p.normal.y, -p.normal.x))));
    };
    // A panel's checks once drawn: within its board (104 x 120), clear of the figure (0 134) and the front board (y 148
    // on), met by a laser from the spot.
    const auto placed = [&](int i, const char* title)
    {
        const Panel& p = st.panels[i];
        t.tally.check(p.halfW * 2.f <= 104.f && p.halfH * 2.f <= 120.f,
                      name,
                      va("\"%s\" drawn, inside its board (%.0f x %.0f units; the board 104 x 120)",
                         title,
                         p.halfW * 2.f,
                         p.halfH * 2.f));
        t.tally.check(za::fabs(p.origin.y) + p.halfW < 100.f && za::fabs(p.origin.x) > 120.f,
                      name,
                      va("\"%s\" on a side wall (%.0f %.0f), clear of the figure and the front board",
                         title,
                         p.origin.x,
                         p.origin.y));
        const glm::vec3 eye{r_refdef.vieworg[0], r_refdef.vieworg[1], r_refdef.vieworg[2]};
        Hit             h;
        const float     reach = za::max(vr_worldui_reach.value, p.reach);
        t.tally.check(intersect(i, eye, glm::normalize(p.origin - eye), reach, h) && clearLine(eye, h.point + p.normal),
                      name,
                      va("\"%s\": a laser from the calibration spot meets it (%.0f units, reach %.0f)",
                         title,
                         glm::distance(eye, p.origin),
                         reach));
    };
    // Down the face a step a frame (the mouse moved there last frame): each row's name and first spot. True when done.
    const auto scan = [&]() -> bool
    {
        cvar_t*     setting = nullptr;
        const char* row     = pm().hit.valid && pm().hit.panel == t.panel ? menu::worldRow(t.panel, setting) : "";
        if (row[0] && calRowV(row) < 0.f)
        {
            t.rows.pushBack(za::String{row});
            t.rowV.pushBack(t.scanV + 0.01f); // (a step inside its top)
            t.rowLast.pushBack(t.scanV);
        }
        else if (row[0] && !ZA_STRCMP(t.rows.back().cStr(), row))
        {
            t.rowLast.back() = t.scanV;
        }
        t.scanV += 0.01f;
        st.mock[HAND_MAIN].face.y = t.scanV;
        return t.scanV >= 0.99f;
    };
    switch (t.step)
    {
        case 0:
        {
            t.right = calPanel("Calibrations");
            t.left  = calPanel("Calibration Settings");
            t.tally.check(t.right >= 0 && t.left >= 0,
                          name,
                          va("the room's panels read: Calibrations %d, Calibration Settings %d", t.right, t.left));
            if (t.right < 0 || t.left < 0)
            {
                calRoomEnd();
                return;
            }
            if (!vrActive())
            {
                t.tally.check(!shown(st.panels[t.right]) && !shown(st.panels[t.left]),
                              name,
                              "flat screen: neither panel shown (calibration is the headset's)");
                calRoomEnd();
                return;
            }
            Cmd_ExecuteString("vr_setup_stop", src_command); // (the room's setup, begun as it loaded)
            face(t.right);
            next(1);
            return;
        }
        case 1:
        {
            const Panel& p = st.panels[t.right];
            if (t.frames < 6 || !p.drawn || !p.face.tex)
            {
                return;
            }
            placed(t.right, "Calibrations");
            t.panel            = t.right;
            t.scanV            = 0.01f;
            st.mock[HAND_MAIN] = {true, t.right, {0.5f, t.scanV}};
            next(2);
            return;
        }
        case 2:
        {
            if (!scan())
            {
                return;
            }
            for (const CalActionRow& a : calActions)
            {
                t.tally.check(calRowV(a.row) >= 0.f, name, va("Calibrations: its row \"%s\" found", a.row));
            }
            t.action = 0;
            next(3);
            return;
        }
        case 3:
        {
            // The next row pointed at (none left: the left panel).
            if (t.action >= calActionCount)
            {
                face(t.left);
                next(7);
                return;
            }
            const float v = calRowV(calActions[t.action].row);
            if (v < 0.f)
            {
                t.action++;
                return;
            }
            if (calActions[t.action].action == CalAction::Height)
            {
                Cvar_SetValueQuick(&vr_height_calibration, 1.234f); // (the step's measure shows as a change)
            }
            st.mock[HAND_MAIN] = {true, t.right, {0.5f, v}};
            t.pageSeen         = false;
            next(4);
            return;
        }
        case 4:
            if (t.frames < 3 || !pm().hit.valid)
            {
                return; // (the mouse there)
            }
            Cmd_ExecuteString("+attack", src_command);
            next(5);
            return;
        case 5:
        {
            if (t.frames == 1)
            {
                Cmd_ExecuteString("-attack", src_command);
            }
            const CalActionRow& a = calActions[t.action];
            if (!calStarted(a.action))
            {
                if (t.frames >= 60)
                {
                    t.tally.check(false, name, va("\"%s\" clicked: its flow started", a.row));
                    t.action++;
                    next(3);
                }
                return;
            }
            t.tally.check(true, name, va("\"%s\" clicked: its flow started (%d frames)", a.row, t.frames));
            st.mock[HAND_MAIN].on = false; // (the pointer away, as the player's hands go to the flow)
            calFinish(a.action);
            next(6);
            return;
        }
        case 6:
        {
            const CalActionRow& a = calActions[t.action];
            if (a.action == CalAction::Body && key_dest == key_menu && menu::currentPage() == menu::bodyCalibrationPage())
            {
                t.pageSeen = true; // (its page reopened with the poses stopped: closed as the player would)
                menuui::backToGame(HAND_MAIN);
                return;
            }
            const bool back = key_dest == key_game && !setup::running() && !floorcal::active() &&
                              bodycal::phase() != bodycal::Phase::Capturing && !holstersetup::active();
            if (!back || t.frames < 3)
            {
                return;
            }
            if (a.action == CalAction::Height)
            {
                t.tally.check(vr_height_calibration.value != 1.234f,
                              name,
                              va("\"%s\": the height step ran to its end and set the height (%.2f m), back to the room",
                                 a.row,
                                 vr_height_calibration.value));
                Cvar_SetValueQuick(&vr_height_calibration, t.wasHeight);
            }
            else
            {
                t.tally.check(a.action != CalAction::Body || t.pageSeen,
                              name,
                              va("\"%s\": ended, back to the room (the game's keys, nothing running)%s",
                                 a.row,
                                 a.action == CalAction::Body ? "; its page reopened on the way" : ""));
            }
            t.action++;
            next(3);
            return;
        }
        case 7:
        {
            const Panel& p = st.panels[t.left];
            if (t.frames < 6 || !p.drawn || !p.face.tex)
            {
                return;
            }
            placed(t.left, "Calibration Settings");
            t.panel = t.left;
            t.rows.clear();
            t.rowV.clear();
            t.rowLast.clear();
            t.scanV            = 0.01f;
            st.mock[HAND_MAIN] = {true, t.left, {0.5f, t.scanV}};
            next(8);
            return;
        }
        case 8:
        {
            if (!scan())
            {
                return;
            }
            for (const char* row : calSettingsRows)
            {
                t.tally.check(calRowV(row) >= 0.f, name, va("Calibration Settings: its row \"%s\" found", row));
            }
            const float v = calRowV("Hand Forward");
            if (v < 0.f)
            {
                calRoomEnd();
                return;
            }
            t.offsetBefore     = hands::calibrationOffset(HAND_MAIN);
            t.redrawsBefore    = st.panels[t.left].redraws;
            st.mock[HAND_MAIN] = {true, t.left, {0.67f, v}};
            next(9);
            return;
        }
        case 9:
            if (t.frames < 3 || !pm().hit.valid)
            {
                return;
            }
            Cmd_ExecuteString("+attack", src_command);
            next(10);
            return;
        case 10:
        {
            if (t.frames == 1)
            {
                Cmd_ExecuteString("-attack", src_command);
            }
            const float moved = glm::distance(hands::calibrationOffset(HAND_MAIN), t.offsetBefore);
            const bool  done  = vr_menu_hands_x.value != t.wasHandX && moved > 0.01f &&
                                st.panels[t.left].redraws > t.redrawsBefore;
            if (!done && t.frames < 20)
            {
                return;
            }
            if (!done && st.mock[HAND_MAIN].face.x < 0.8f)
            {
                st.mock[HAND_MAIN].face.x = 0.88f; // (a bar set where it is clicked may be there already: further on)
                next(9);
                return;
            }
            t.tally.check(done,
                          name,
                          va("a click on Hand Forward's bar: %g -> %g cm, the drawn hand moved %.2f units at once, the "
                             "panel redrawn (%d -> %d)",
                             t.wasHandX,
                             vr_menu_hands_x.value,
                             moved,
                             t.redrawsBefore,
                             st.panels[t.left].redraws));
            Cvar_SetValueQuick(&vr_menu_hands_x, t.wasHandX);
            const float v = calRowV("Position");
            if (v < 0.f)
            {
                calRoomEnd();
                return;
            }
            st.mock[HAND_MAIN] = {true, t.left, {0.67f, v}};
            next(11);
            return;
        }
        case 11:
            if (t.frames < 3 || !pm().hit.valid)
            {
                return;
            }
            Cmd_ExecuteString("+attack", src_command);
            next(12);
            return;
        case 12:
        {
            if (t.frames == 1)
            {
                Cmd_ExecuteString("-attack", src_command);
            }
            const bool changed = vr_bodycal_seated.value != t.wasSeated;
            if (!changed && t.frames < 20)
            {
                return;
            }
            t.tally.check(changed,
                          name,
                          va("a click on Position: %s", vr_bodycal_seated.value != 0.f ? "Seated" : "Standing"));
            calRoomEnd();
            return;
        }
        default:
            calRoomEnd();
            return;
    }
}

// ---------------------------------------------------------------------------------------------------------------------
// vr_worldui_keys_test (tutbinds): vrtutorial's keys wall (load the scene tutorial_keys first). A flat screen: the keys
// panels' rows rebound through the real Key_Event (Escape cancels and opens no menu; a key bound works in the game; a
// movement key and Enter pressed while a row waits reach nothing but the row; the binds follow the Keys menu's rule,
// a gamepad key kept), a flat key's row, Reset, vr_worldui 0 while a row waits (it stops waiting); then, the session forced
// to a controller's, the Controller Bindings screen on the wall (a label's action picked from its list, Reset to Defaults).
// A headset (the mock): that screen alone. The map's panels within menu::worldInstances. Ends on "worldui_keys_test: N passed, M failed".

constexpr const char* keysTestName = "worldui_keys_test";
constexpr int         keysGiveUp   = 72 * 20; // frames a step may take (a panel's first drawing, a sweep)
constexpr int         keysSavedKeys[]{'w', 'i', 's', 'k', K_UPARROW, K_ENTER, K_SPACE, 'c', K_DPAD_UP};

struct KeysTest
{
    int                    step{-1};
    int                    frames{0}; // in this step
    int                    moving{-1}, screen{-1};
    float                  v{0.f};
    float                  rowV[8]{}; // the Moving panel's rows' heights (face), by keysRows
    za::String             lastLabel; // (the sweep: the row selected the step before)
    za::String             savedBinds[sizeof(keysSavedKeys) / sizeof(keysSavedKeys[0])];
    za::Vector<za::String> savedFlat;
    int                    padKey{-1};
    za::String             padBefore;
    const char*            padPick{nullptr};
    int                    sub{0};
    testkit::Tally         tally;
};
KeysTest              kt; // seat-shared, as st
constexpr const char* keysRows[]{"Forward", "Jump", "Crouch / Slide", "Reset These Keys"};
constexpr int         keysRowCount = static_cast<int>(sizeof(keysRows) / sizeof(keysRows[0]));

[[nodiscard]] int panelPaged(const char* name, bool bindScreen)
{
    for (int i = 0; i < static_cast<int>(st.panels.size()); i++)
    {
        if (bindScreen ? st.panels[i].bindScreen : !q_strcasecmp(st.panels[i].pageName.cStr(), name))
        {
            return i;
        }
    }
    return -1;
}

// The mock pointer on panel `panel` at `face`, or (menu coordinates) at (x, y).
void keysPoint(int panel, glm::vec2 face)
{
    st.mock[HAND_MAIN] = MockPointer{true, panel, face};
}
void keysPointMenu(int panel, float x, float y)
{
    const Panel& p = st.panels[panel];
    keysPoint(panel,
              {(x - p.view.x) / za::max(p.view.z - p.view.x, 1.f), (y - p.view.y) / za::max(p.view.w - p.view.y, 1.f)});
}

[[nodiscard]] int keysCount(const char* command, int (&keys)[3])
{
    return Key_GetKeysForCommand(command, keys, 3, KDM_KEYBOARD_AND_MOUSE);
}
[[nodiscard]] bool keysBound(int key, const char* command)
{
    const char* b = Key_Seat()->bindings[key];
    return command ? b && !ZA_STRCMP(b, command) : !b || !b[0];
}

void keysEnd()
{
    st.mock[HAND_MAIN].on = false;
    sessionForced         = 0;
    menu::worldCaptureCancel();
    for (int i = 0; i < static_cast<int>(sizeof(keysSavedKeys) / sizeof(keysSavedKeys[0])); i++)
    {
        Key_SetBinding(keysSavedKeys[i], kt.savedBinds[i].empty() ? nullptr : kt.savedBinds[i].cStr());
    }
    const auto cvars = flatplay::keyCvars();
    for (int i = 0; i < static_cast<int>(kt.savedFlat.size()) && i < static_cast<int>(cvars.size()); i++)
    {
        Cvar_SetQuick(cvars[i], kt.savedFlat[i].cStr());
    }
    kt.tally.check(static_cast<int>(st.panels.size()) <= menu::worldInstances,
                   keysTestName,
                   "the map's panels within menu::worldInstances");
    kt.step = -1;
    kt.tally.verdict(keysTestName);
}

void keysNext(int step)
{
    kt.step   = step;
    kt.frames = 0;
    kt.sub    = 0;
}

void keysTest_f()
{
    kt      = KeysTest{};
    kt.step = 0;
    int i   = 0;
    for (const int k : keysSavedKeys)
    {
        kt.savedBinds[i++] = Key_Seat()->bindings[k] ? Key_Seat()->bindings[k] : "";
    }
    for (const cvar_t* c : flatplay::keyCvars())
    {
        kt.savedFlat.pushBack(za::String{c->string});
    }
    Con_Printf("%s: started\n", keysTestName);
}

// A click on the mock's spot over three frames (pressed, let go, settled): true once done.
[[nodiscard]] bool keysClick()
{
    switch (kt.sub++)
    {
        case 0:
            return false; // (the mock's spot reached: its row selected)
        case 1:
            (void)worldui::attack(true);
            return false;
        case 2:
            (void)worldui::attack(false);
            return false;
        default:
            return true;
    }
}

// Clicks row `row` (keysRows) of the Moving panel: true once done.
[[nodiscard]] bool keysClickRow(int row)
{
    if (kt.sub == 0)
    {
        keysPoint(kt.moving, {0.3f, kt.rowV[row]});
    }
    return keysClick();
}

void keysPress(int key)
{
    Key_Event(key, true);
}
void keysRelease(int key)
{
    Key_Event(key, false);
}

void keysTestFrame()
{
    if (kt.step < 0 || (!usable() && kt.step != 8)) // (no panels: only step 8 goes on, its vr_worldui 0)
    {
        return;
    }
    if (++kt.frames > keysGiveUp)
    {
        kt.tally.check(false, keysTestName, va("step %d: timed out", kt.step));
        keysEnd();
        return;
    }
    testkit::Tally& t = kt.tally;
    switch (kt.step)
    {
        case 0: // the wall read and drawn
        {
            sessionForced = vrActive() ? 0 : 1;
            kt.moving     = panelPaged("Keys: Moving and Fighting", false);
            kt.screen     = panelPaged(nullptr, true);
            if (vrActive())
            {
                if (kt.screen >= 0 && st.panels[kt.screen].drawn && kt.frames > 2)
                {
                    t.check(!shown(st.panels[kt.moving]), keysTestName, "headset: no keys panel");
                    keysNext(20);
                }
                return;
            }
            if (kt.moving >= 0 && st.panels[kt.moving].drawn && kt.frames > 2)
            {
                t.check(kt.screen >= 0 && !shown(st.panels[kt.screen]),
                        keysTestName,
                        "keyboard: the Controller Bindings panel hidden");
                keysNext(1);
                kt.v = 0.9f; // (first low on it: the selection off its first row, so the sweep sees it arrive)
                keysPoint(kt.moving, {0.3f, kt.v});
            }
            return;
        }
        case 1: // the rows' heights: a sweep down the panel (a row's: where the selection moved onto it)
        {
            cvar_t*          setting = nullptr;
            const za::String label{menu::worldRow(kt.moving, setting)};
            if (kt.frames < 4)
            {
                kt.lastLabel = label;
                kt.v         = 0.01f;
                keysPoint(kt.moving, {0.3f, kt.v});
                return;
            }
            for (int r = 0; r < keysRowCount; r++)
            {
                if (pm().hit.valid && label != kt.lastLabel && label == za::String{keysRows[r]} && kt.rowV[r] == 0.f)
                {
                    kt.rowV[r] = kt.v + 0.005f; // (a little inside it: the mock's spot read was the step before)
                }
            }
            kt.lastLabel = label;
            kt.v += 0.01f;
            if (kt.v < 0.99f)
            {
                keysPoint(kt.moving, {0.3f, kt.v});
                return;
            }
            bool all = true;
            for (int r = 0; r < keysRowCount; r++)
            {
                all = all && t.check(kt.rowV[r] > 0.f, keysTestName, va("row \"%s\" found on the panel", keysRows[r]));
            }
            if (!all)
            {
                keysEnd();
                return;
            }
            keysNext(2);
            return;
        }
        case 2: // Forward clicked: waits; Escape cancels, no menu, nothing changed
        {
            if (!keysClickRow(0))
            {
                return;
            }
            t.check(menu::worldCapture() >= 0, keysTestName, "a click on Forward: it waits for a key");
            int       was[3];
            const int n = keysCount("+forward", was);
            keysPress(K_ESCAPE);
            keysRelease(K_ESCAPE);
            int now[3];
            t.check(menu::worldCapture() < 0, keysTestName, "Escape: it stops waiting");
            t.check(key_dest == key_game, keysTestName, "Escape while waiting: no menu");
            t.check(keysCount("+forward", now) == n && now[0] == was[0], keysTestName, "Escape: Forward's keys as they were");
            keysNext(3);
            return;
        }
        case 3: // Forward clicked, I pressed: bound as the Keys menu binds it (added), never down for the game
        {
            if (kt.sub < 4 && !keysClickRow(0))
            {
                return;
            }
            if (kt.sub == 4)
            {
                int       was[3];
                const int n = keysCount("+forward", was);
                keysPress('i');
                kt.sub++;
                t.check(menu::worldCapture() < 0, keysTestName, "I: no longer waiting");
                t.check(!Key_Seat()->down['i'], keysTestName, "I: not down for the game");
                t.check(keysBound('i', "+forward"), keysTestName, "I: bound to Forward");
                int now[3];
                t.check(keysCount("+forward", now) == (n < 3 ? n + 1 : 1),
                        keysTestName,
                        "I: added to Forward's keys (the Keys menu's rule)");
                return;
            }
            if (kt.sub == 5)
            {
                keysRelease('i');
                kt.sub++;
                return;
            }
            if (kt.sub == 6) // it works in the game
            {
                keysPress('i');
                kt.sub++;
                return;
            }
            if (kt.sub < 9)
            {
                kt.sub++;
                return;
            }
            t.check((seat::current().input.forward.state & 1) != 0, keysTestName, "I held: the game moves forward");
            keysRelease('i');
            keysNext(4);
            return;
        }
        case 4: // a movement key while waiting: S reaches only the row (Forward's keys full: all cleared, then S)
        {
            if (kt.sub < 4 && !keysClickRow(0))
            {
                return;
            }
            if (kt.sub == 4)
            {
                t.check(menu::worldCapture() >= 0, keysTestName, "Forward waits again");
                Key_SetBinding(K_DPAD_UP, "+forward"); // (gemrev3 1.1: a gamepad key the keyboard clear must keep)
                keysPress('s');
                kt.sub++;
                return;
            }
            if (kt.sub < 7)
            {
                kt.sub++;
                return;
            }
            int keys[3];
            t.check((seat::current().input.back.state & 1) == 0, keysTestName, "S while waiting: the game never stepped back");
            t.check(!Key_Seat()->down['s'], keysTestName, "S while waiting: not down for the game");
            t.check(keysBound('s', "+forward") && keysCount("+forward", keys) == 1,
                    keysTestName,
                    "S: Forward's one key (its three cleared first, as the Keys menu does)");
            t.check(keysBound(K_DPAD_UP, "+forward"),
                    keysTestName,
                    "S: Forward's gamepad key kept (only the keyboard's cleared)");
            keysRelease('s');
            keysNext(5);
            return;
        }
        case 5: // Enter while waiting (Jump): the row's, no menu, no jump
        {
            if (kt.sub < 4 && !keysClickRow(1))
            {
                return;
            }
            if (kt.sub == 4)
            {
                keysPress(K_ENTER);
                kt.sub++;
                return;
            }
            if (kt.sub < 7)
            {
                kt.sub++;
                return;
            }
            t.check(key_dest == key_game, keysTestName, "Enter while waiting: no menu");
            t.check((seat::current().input.jump.state & 1) == 0, keysTestName, "Enter while waiting: no jump");
            t.check(keysBound(K_ENTER, "+jump"), keysTestName, "Enter: bound to Jump");
            keysRelease(K_ENTER);
            keysNext(6);
            return;
        }
        case 6: // a flat key's row: its first key replaced, the key taken off its Quake bind
        {
            if (kt.sub < 4 && !keysClickRow(2))
            {
                return;
            }
            keysPress('k');
            t.check(flatplay::keyNum(vr_flat_key_crouch, 0) == 'k', keysTestName, "K: Crouch's first key");
            t.check(!Key_Seat()->down['k'], keysTestName, "K: not down for the game");
            keysRelease('k');
            keysNext(7);
            return;
        }
        case 7: // Reset These Keys: the panel's keys back
        {
            if (!keysClickRow(3))
            {
                return;
            }
            int keys[3];
            t.check(keysBound('w', "+forward") && keysBound(K_UPARROW, "+forward") && keysCount("+forward", keys) == 2,
                    keysTestName,
                    "Reset: Forward's W and UPARROW again");
            t.check(keysBound('s', "+back"), keysTestName, "Reset: S steps back again");
            t.check(!keysBound(K_ENTER, "+jump") && keysBound(K_SPACE, "+jump"), keysTestName, "Reset: Jump's SPACE alone");
            t.check(!ZA_STRCMP(vr_flat_key_crouch.string, vr_flat_key_crouch.default_string),
                    keysTestName,
                    "Reset: Crouch's keys its default's");
            t.check(keysBound(K_DPAD_UP, "+forward"), keysTestName, "Reset: Forward's gamepad key kept");
            keysNext(8);
            return;
        }
        case 8: // gemrev3 1.2: Forward waiting, the panels gone (vr_worldui 0): it stops waiting
        {
            if (kt.sub < 4 && !keysClickRow(0))
            {
                return;
            }
            if (kt.sub == 4)
            {
                t.check(menu::worldCapture() >= 0, keysTestName, "Forward waits (before vr_worldui 0)");
                Cvar_SetValueQuick(&vr_worldui, 0.f);
                kt.sub++;
                return;
            }
            if (kt.sub < 6) // (one frame of worldui::frame with no panels)
            {
                kt.sub++;
                return;
            }
            t.check(menu::worldCapture() < 0, keysTestName, "vr_worldui 0: Forward no longer waits");
            Cvar_SetValueQuick(&vr_worldui, 1.f);
            sessionForced = 2; // (the gamepad's wall)
            keysNext(20);
            return;
        }
        case 20: // the Controller Bindings screen: a label's action picked from its list
        {
            if (kt.screen < 0 || !shown(st.panels[kt.screen]) || !st.panels[kt.screen].drawn)
            {
                if (kt.frames == 2)
                {
                    t.check(kt.screen >= 0 && shown(st.panels[kt.screen]), keysTestName, "a controller: its screen shown");
                }
                return;
            }
            if (kt.sub == 0)
            {
                if (!vrActive())
                {
                    t.check(!shown(st.panels[kt.moving]), keysTestName, "a controller: the keys panels hidden");
                }
                float box[4];
                int   key = -1;
                for (int i = 0; bindsetup::worldLabel(i, box, key); i++)
                {
                    if (key >= 0)
                    {
                        break;
                    }
                }
                if (!t.check(key >= 0, keysTestName, "a label with a button"))
                {
                    keysEnd();
                    return;
                }
                kt.padKey    = key;
                kt.padBefore = bindsetup::worldBinding(key);
                keysPointMenu(kt.screen, (box[0] + box[2]) * 0.5f, (box[1] + box[3]) * 0.5f);
            }
            if (!keysClick())
            {
                return;
            }
            float       x = 0.f, y = 0.f;
            const char* command = nullptr;
            int         r       = 0;
            while (bindsetup::worldListRow(r, x, y, command) && !ZA_STRCMP(command, kt.padBefore.cStr()))
            {
                r++;
            }
            if (!t.check(bindsetup::worldListRow(r, x, y, command), keysTestName, "the label's click: its action list"))
            {
                Con_Printf("worldui_keys_test: (no list: key %s, bound '%s', row %d, hit %d on panel %d, mock %.3f %.3f, view %.1f %.1f %.1f %.1f)\n",
                           Key_KeynumToString(kt.padKey),
                           kt.padBefore.cStr(),
                           r,
                           pm().hit.valid ? 1 : 0,
                           pm().hit.panel,
                           st.mock[HAND_MAIN].face.x,
                           st.mock[HAND_MAIN].face.y,
                           st.panels[kt.screen].view.x,
                           st.panels[kt.screen].view.y,
                           st.panels[kt.screen].view.z,
                           st.panels[kt.screen].view.w);
                keysEnd();
                return;
            }
            kt.padPick = command;
            keysPointMenu(kt.screen, x, y);
            keysNext(21);
            return;
        }
        case 21: // the list's row picked: the button does that now
        {
            if (!keysClick())
            {
                return;
            }
            t.check(!ZA_STRCMP(bindsetup::worldBinding(kt.padKey), kt.padPick),
                    keysTestName,
                    va("the button bound to the action picked (%s, is %s)", kt.padPick, bindsetup::worldBinding(kt.padKey)));
            float x = 0.f, y = 0.f;
            t.check(bindsetup::worldResetButton(x, y), keysTestName, "the screen's Reset to Defaults");
            keysPointMenu(kt.screen, x, y);
            keysNext(22);
            return;
        }
        case 22: // Reset to Defaults: the button's binding back
        {
            if (!keysClick())
            {
                return;
            }
            t.check(!ZA_STRCMP(bindsetup::worldBinding(kt.padKey), kt.padBefore.cStr()),
                    keysTestName,
                    va("Reset to Defaults: the button's action back (%s)", kt.padBefore.cStr()));
            keysEnd();
            return;
        }
        default:
            keysEnd();
            return;
    }
}

// vr_worldui_seats_test (-flatscreenmode, a local coop game of 2 slots, run right before `map vrstart`): two seats in
// the hub's hut, back to back: the panels behind seat 1 are put in the scene and drawn afresh for seat 2. Both facing
// one wall: the other wall's panels cost nothing. Seat 1 pointing at a panel: seat 2's fire is his shot and neither
// clicks the panel nor lets go of seat 1's click; seat 1's own fire is the click. Then the hint (seatHint), by seat 2's
// pad: none away from a panel, at one in seat 2's tile alone with his shot still fired, not again at once, again after
// its wait, none with a menu open or scr_splitmenu 1; the button it names opens seat 2's own menu.
constexpr const char* seatsTestName = "worldui_seats_test";

void seatsCheck(bool ok, const char* what)
{
    if (st.seatsTest.tally.check(ok, seatsTestName, what))
    {
        Con_Printf("%s: PASS %s\n", seatsTestName, what);
    }
}

[[nodiscard]] bool seatSignedOn(int s)
{
    const clientseat_t* n = CL_SeatNetIfMade(s);
    return n && n->cstatic.state == ca_connected && n->cstatic.signon == SIGNONS;
}

// The hut's panels (the map's `height`s) on its north wall (facing south) or its south wall.
[[nodiscard]] bool onWall(const Panel& p, bool north)
{
    return p.height > 0.f && (north ? p.normal.y < -0.5f : p.normal.y > 0.5f);
}

// How many of a wall's panels are in this frame's scene (`redrawn`: drawn afresh since the last change instead).
[[nodiscard]] int wallCount(bool north, bool redrawn)
{
    int n = 0;
    for (int i = 0; i < static_cast<int>(st.panels.size()); i++)
    {
        const Panel& p = st.panels[i];
        n += onWall(p, north) && (redrawn ? p.redraws > st.seatsTest.redraws[i] : p.queuedFrame == host_framecount) ? 1 : 0;
    }
    return n;
}

// A setting changed: every panel in view is to be drawn afresh (the timer's redraws off: 1000 s and more).
void seatsChange(float refresh)
{
    for (int i = 0; i < static_cast<int>(st.panels.size()); i++)
    {
        st.seatsTest.redraws[i] = st.panels[i].redraws;
    }
    Cvar_SetValueQuick(&vr_worldui_refresh, refresh);
}

void seatsTest_f()
{
    st.seatsTest            = SeatsTest{};
    st.seatsTest.step       = 0;
    st.seatsTest.wasRefresh = vr_worldui_refresh.value;
}

void seatsNext()
{
    st.seatsTest.step++;
    st.seatsTest.frames = 0;
}

// Seat 2 put `back` units in front of the first panel of the north wall, looking at its middle (`aim`: from where his
// eye is now) or up at the ceiling.
void seatsLook(bool aim)
{
    for (const Panel& p : st.panels)
    {
        if (!onWall(p, true))
        {
            continue;
        }
        const glm::vec3 at    = p.origin + p.normal * 64.f;
        float           pitch = -85.f, yaw = 90.f;
        if (aim)
        {
            seat::withLocalSeat(1,
                                [&](const SeatCtx& ctx)
            {
                const glm::vec3 d = p.origin - ctx.eye();
                pitch             = -glm::degrees(za::atan2(d.z, glm::length(glm::vec2{d.x, d.y})));
                yaw               = glm::degrees(za::atan2(d.y, d.x));
            });
        }
        Cbuf_AddText(va("seat 2 setpos %.1f %.1f %.1f %.2f %.2f 0\n", at.x, at.y, at.z, pitch, yaw));
        return;
    }
}

// Seat `s`'s tile shows the hint now.
[[nodiscard]] bool seatHinted(int s)
{
    const seathud_t* hud = SCR_SeatHudOf(s);
    return hud && hud->centertime_off > 0.f && ZA_STRSTR(hud->centerstring, "own settings");
}

// The hint's steps fire with seat 2's right trigger, as he would: pressed at frame 3, looked at at frame 8, let go then.
[[nodiscard]] bool seatsShot()
{
    SeatsTest& t = st.seatsTest;
    if (t.frames == 1)
    {
        t.hints = st.hints[1];
    }
    if (t.frames == 3)
    {
        IN_MockPadTriggers(0, 0.f, 1.f);
    }
    if (t.frames == 8)
    {
        IN_MockPadTriggers(0, 0.f, 0.f);
        return true;
    }
    return false;
}

[[nodiscard]] bool seatFires(const int seat) // its +attack is down in the game
{
    bool fires = false;
    seat::forEachLocalSeat([&](const SeatCtx& ctx)
    { fires = fires || (ctx.index() == seat && (ctx.seat().input.attack.state & 1) != 0); });
    return fires;
}

void seatsTestFrame()
{
    SeatsTest& t = st.seatsTest;
    if (t.step < 0)
    {
        return;
    }
    if (++t.frames > 72 * 40)
    {
        seatsCheck(false, va("timed out (step %d)", t.step));
        t.step   = 99;
        t.frames = 0;
    }
    constexpr int settle = 72 * 2; // (the panels' first drawings, the seats' views there)
    switch (t.step)
    {
        case 0: // the game
            if (svstatus::local().supports(2) && seatSignedOn(0))
            {
                IN_MockPad(0, true);
                seatsCheck(seat::joinPad(0) == 1, "seat 2 joins by a pad");
                seatsNext();
            }
            return;
        case 1: // seat 2 in: back to back in the hut
            if (seatSignedOn(1) && seat::plays(1))
            {
                Cbuf_AddText("seat 1 notarget\nseat 2 notarget\nseat 1 god\nseat 2 god\n");
                Cbuf_AddText("seat 1 setpos -108 -120 152 0 90 0\nseat 2 setpos -60 -72 152 0 270 0\n");
                seatsNext();
            }
            return;
        case 2:
            if (t.frames < settle)
            {
                return;
            }
            seatsCheck(wallCount(true, false) == 2,
                       va("back to back: the wall seat 1 faces is in the scene (%d of 2)", wallCount(true, false)));
            seatsCheck(wallCount(false, false) == 2,
                       va("... and the wall seat 2 faces (%d of 2)", wallCount(false, false)));
            seatsChange(1000.f);
            Cbuf_AddText("screenshot\n");
            seatsNext();
            return;
        case 3: // (one menu a frame)
            if (t.frames < 30)
            {
                return;
            }
            seatsCheck(wallCount(true, true) == 2,
                       va("a setting changed: seat 1's panels drawn afresh (%d of 2)", wallCount(true, true)));
            seatsCheck(wallCount(false, true) == 2, va("... and seat 2's (%d of 2)", wallCount(false, true)));
            // Seat 1's pointer on an empty edge of a panel; seat 2 fires.
            for (int i = 0; i < static_cast<int>(st.panels.size()); i++)
            {
                if (onWall(st.panels[i], true))
                {
                    st.mock[HAND_MAIN] = {true, i, {0.005f, 0.995f}};
                    break;
                }
            }
            t.clicks = st.clicks;
            seatsNext();
            return;
        case 4:
            if (t.frames == 3)
            {
                Cbuf_AddText("seat 2 +attack\n");
            }
            if (t.frames < 6)
            {
                return;
            }
            {
                seatsCheck(pm().hit.valid, "seat 1 points at a panel");
                seatsCheck(seatFires(1), "... seat 2's fire is his shot");
                seatsCheck(st.clicks == t.clicks && !pm().held,
                           va("... and no click on seat 1's panel (%d)", st.clicks - t.clicks));
            }
            Cbuf_AddText("seat 2 -attack\nseat 1 +attack\n");
            seatsNext();
            return;
        case 5: // seat 1 holds his click; seat 2 fires and lets go meanwhile
            if (t.frames == 3)
            {
                seatsCheck(st.clicks == t.clicks + 1 && pm().held && !seatFires(0),
                           va("seat 1's own fire is the click, not a shot (%d)", st.clicks - t.clicks));
                Cbuf_AddText("seat 2 +attack\n");
            }
            if (t.frames == 6)
            {
                Cbuf_AddText("seat 2 -attack\n");
            }
            if (t.frames < 9)
            {
                return;
            }
            seatsCheck(pm().held && !seatFires(1), "... held on while seat 2 fires and lets go");
            Cbuf_AddText("seat 1 -attack\n");
            seatsNext();
            return;
        case 6: // both look north
            if (t.frames == 3)
            {
                seatsCheck(!pm().held, "... and let go by seat 1");
                st.mock[HAND_MAIN].on = false;
                Cbuf_AddText("seat 2 setpos -60 -120 152 0 90 0\n");
            }
            if (t.frames < settle)
            {
                return;
            }
            seatsCheck(wallCount(true, false) == 2, "both face one wall: its panels are in the scene");
            seatsCheck(wallCount(false, false) == 0, va("... the other wall's are not (%d)", wallCount(false, false)));
            seatsChange(2000.f);
            seatsNext();
            return;
        case 7:
            if (t.frames < 30)
            {
                return;
            }
            seatsCheck(wallCount(true, true) == 2, "a setting changed: that wall's panels drawn afresh");
            seatsCheck(wallCount(false, true) == 0, va("... the other wall's not (%d)", wallCount(false, true)));
            seatsLook(false);
            seatsNext();
            return;
        case 8: // the hint: none yet (the fires above came from a panel's edge at most), seat 2 looking away from a panel
            if (t.frames == 1)
            {
                st.hintNext[1] = 0.0;
            }
            if (t.frames < settle)
            {
                return;
            }
            t.frames = 0;
            t.step++;
            return;
        case 9:
            if (!seatsShot())
            {
                return;
            }
            seatsCheck(seatFires(1) && st.hints[1] == t.hints && !seatHinted(1), "seat 2 fires away from a panel: no hint");
            seatsLook(true);
            seatsNext();
            return;
        case 10:
            if (t.frames < settle)
            {
                return;
            }
            seatsLook(true); // (from where he stands now)
            seatsNext();
            return;
        case 11:
            if (t.frames < settle)
            {
                return;
            }
            seatsNext();
            return;
        case 12:
            if (!seatsShot())
            {
                return;
            }
            seatsCheck(seatHinted(1) && st.hints[1] == t.hints + 1,
                       va("seat 2 fires at a panel: told \"%s\"", SCR_SeatHudOf(1)->centerstring));
            seatsCheck(seatFires(1), "... and his shot is fired");
            seatsCheck(!seatHinted(0) && st.hints[0] == 0, "... in his tile alone");
            seatsCheck(ZA_STRSTR(SCR_SeatHudOf(1)->centerstring, "Press Start for your own settings") != nullptr,
                       "... by the name of his pad's button");
            seatsNext();
            return;
        case 13:
            if (t.frames == 20)
            {
                Cbuf_AddText("screenshot\n");
            }
            if (t.frames < 72 * 6)
            {
                return; // (the hint gone)
            }
            seatsNext();
            return;
        case 14:
            if (!seatsShot())
            {
                return;
            }
            seatsCheck(seatFires(1) && st.hints[1] == t.hints && !seatHinted(1), "fired again soon after: no second hint");
            t.wasSplitMenu = Cvar_VariableValue("scr_splitmenu");
            Cvar_SetValue("scr_splitmenu", 1.f);
            seatsNext();
            return;
        case 15:
            if (t.frames < 72 * 16)
            {
                return; // (its wait over)
            }
            seatsNext();
            return;
        case 16:
            if (!seatsShot())
            {
                return;
            }
            seatsCheck(seatFires(1) && st.hints[1] == t.hints && !seatHinted(1),
                       "the menu the whole window's (scr_splitmenu 1, not his own settings): no hint");
            Cvar_SetValue("scr_splitmenu", t.wasSplitMenu);
            seatsNext();
            return;
        case 17:
            if (t.frames < 10)
            {
                return;
            }
            seatsNext();
            return;
        case 18:
            if (!seatsShot())
            {
                return;
            }
            seatsCheck(seatHinted(1) && st.hints[1] == t.hints + 1, "after its wait: told again");
            seatsNext();
            return;
        case 19: // the button it names
            if (t.frames == 3)
            {
                IN_MockPadButton(0, SDL_CONTROLLER_BUTTON_START, true);
            }
            if (t.frames == 8)
            {
                IN_MockPadButton(0, SDL_CONTROLLER_BUTTON_START, false);
                seatsCheck(key_dest == key_menu && VR_MenuSeatOwner() == 1 && VR_MenuSeat() == 1,
                           "his Start opens his own menu (its settings his: CVAR_SEATPREF)");
                st.hintNext[1] = 0.0;
                t.hints        = st.hints[1];
                Cbuf_AddText("seat 2 +attack\n");
            }
            if (t.frames < 12)
            {
                return;
            }
            seatsCheck(st.hints[1] == t.hints, "a menu open: no hint");
            Cbuf_AddText("seat 2 -attack\n");
            IN_MockPadButton(0, SDL_CONTROLLER_BUTTON_START, true);
            seatsNext();
            return;
        case 20:
            if (t.frames == 5)
            {
                IN_MockPadButton(0, SDL_CONTROLLER_BUTTON_START, false);
            }
            if (t.frames < 10)
            {
                return;
            }
            seatsCheck(key_dest == key_game && st.hints[0] == 0, "the menu shut; seat 1 was never told");
            seatsNext();
            return;
        default:
            st.mock[HAND_MAIN].on = false;
            IN_MockPadTriggers(0, 0.f, 0.f);
            if (seat::plays(1))
            {
                seat::leaveSeat(1);
            }
            IN_MockPad(0, false);
            Cvar_SetValueQuick(&vr_worldui_refresh, t.wasRefresh);
            t.step = -1;
            t.tally.verdict(seatsTestName);
            return;
    }
}

// vr_worldui_session [keyboard|controller|auto] (Debug > World Panels): the wall's session forced (sessionForced).
void session_f()
{
    if (Cmd_Argc() > 1)
    {
        const char* a = Cmd_Argv(1);
        sessionForced = !q_strcasecmp(a, "keyboard") ? 1 : !q_strcasecmp(a, "controller") ? 2 : 0;
    }
    Con_Printf("vr_worldui_session: %s (%s now)\n",
               sessionForced == 1   ? "keyboard"
               : sessionForced == 2 ? "controller"
                                    : "auto",
               controllerSession() ? "a controller" : "the keyboard and mouse");
}

} // namespace

namespace qvr::worldui
{

void registerCommands()
{
    Cmd_AddCommand("vr_worldui_dump", dump_f);
    Cmd_AddCommand("vr_spillpad",
                   []
    {
        auto& list = takeList();
        if (!q_strcasecmp(Cmd_Argv(1), "clear"))
            list = {};
        if (!q_strcasecmp(Cmd_Argv(1), "near"))
        {
            for (int n = 1; n < cl.num_entities; ++n)
            {
                const entity_t& e = cl_entities[n];
                if (e.model && !ZA_STRCMP(e.model->name, "progs/vr_spillpad.mdl") && e.skinnum >= 0 &&
                    e.skinnum < spillpad::count &&
                    glm::distance(geom::vec(e.origin), geom::vec(cl_entities[cl.viewentity].origin)) < 222.f)
                    Con_Printf("Local tablet %d %s checked %d\n",
                               e.skinnum + 1,
                               spillpad::pages[e.skinnum].title,
                               list.checked(e.skinnum));
            }
        }
        const auto& ptr = list.pointer[HAND_MAIN];
        Con_Printf("Spillpad: entity %d page %d checked %d screens %d pointed %d target %d at %.2f %.2f\n",
                   list.held,
                   list.last + 1,
                   list.checked(list.last),
                   list.visible,
                   ptr.entity,
                   ptr.target,
                   ptr.x,
                   ptr.y);
    });
    Cmd_AddCommand("vr_worldui_point", point_f);
    Cmd_AddCommand("vr_worldui_redraws", redraws_f);
    Cmd_AddCommand("vr_worldui_add", add_f);
    Cmd_AddCommand("vr_worldui_test", worlduiTest_f);
    Cmd_AddCommand("vr_worldui_panels_test", panelsTest_f);
    Cmd_AddCommand("vr_worldui_head_test", headTest_f);
    Cmd_AddCommand("vr_worldui_idle_test", idleTest_f);
    Cmd_AddCommand("vr_worldui_face_test", faceTest_f);
    Cmd_AddCommand("vr_worldui_map_test", mapTest_f);
    Cmd_AddCommand("vr_worldui_seats_test", seatsTest_f);
    Cmd_AddCommand("vr_runpanel_test", runPanelTest_f);
    Cmd_AddCommand("vr_calroom_test", calRoomTest_f);
    Cmd_AddCommand("vr_worldui_keys_test", keysTest_f);
    Cmd_AddCommand("vr_worldui_session", session_f);
}

} // namespace qvr::worldui
