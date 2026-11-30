// vr_worldui.cpp -- see vr_worldui.hpp.

#include "vr_worldui.hpp"
#include "q_types.h"
#include "cvar_type.h"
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
#include "render.h"
#include "vid.h"
#include "draw.h"
#include "screen.h"
#include "vr_flatfgrab.hpp"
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
#include "vr_gfx.hpp"
#include "vr_glutil.hpp"
#include "vr_main.hpp"
#include "vr_menu.hpp"
#include "vr_menuui.hpp"
#include "vr_panel.hpp"
#include "vr_profile.hpp"
#include "vr_testkit.hpp"
#include "vr_text3d.hpp"

#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strstr.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Acos.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/String/String.hpp"
#include "Zancle/String/StringView.hpp"

#include <stdio.h>
#include <stdlib.h>

using namespace qvr;

namespace
{

constexpr const char* className = "func_vr_worldui";
constexpr int maxPanels = 32;
// The page's whole canvas (the menus' panel: its 320 x vr_menu_height rows filling its height), each panel's drawn into
// it in turn, its clip copied out to the panel's own image. canvasHeight pixels high, the window's shape (the 2D pass
// lays out on the window's virtual screen, as the headset's canvas does: vr_panel.cpp canvasPixels).
constexpr int canvasHeight = 1024;
constexpr int canvasMaxWidth = 4096;

[[nodiscard]] int canvasWidth()
{
    const float aspect = vid.height > 0 ? static_cast<float>(vid.width) / static_cast<float>(vid.height) : 4.f / 3.f;
    return za::clamp(static_cast<int>(canvasHeight * aspect + 0.5f), 64, canvasMaxWidth);
}
constexpr float facingDot = 0.2f; // the pointer meets the face at least this square on (the cosine of its slant)

struct Panel
{
    glm::vec3 origin{0.f};
    glm::vec3 right{0.f}, up{0.f}, normal{0.f}; // the face's axes (unit; right as seen from the front) and its front
    za::String pageName;
    int page{-1};
    glm::vec4 clip{0.f, 0.f, 320.f, 200.f}; // menu coordinates: x0 y0 x1 y1 (y down); the map's (unless `fit`)
    bool fit{true};                          // clip "fit" (the default): the page's rows as drawn, all of them
    glm::vec4 view{0.f, 0.f, 320.f, 200.f};  // the part shown: the clip, its rows centred across it (or the fit)
    float width{64.f};
    float frame{2.f}; // its bezel's measure (a board's character size)
    float halfW{0.f}, halfH{0.f};
    gfx::RenderTarget face; // the clip's image (the board's face)
    glm::ivec2 facePixels{0};
    bool drawn{false};
    bool added{false}; // vr_worldui_add's (kept over the map's reading)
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
    bool valid{false};
    int panel{-1};
    Source source{Source::None};
    int hand{-1};
    glm::vec3 point{0.f};
    glm::vec2 face{0.f}; // where on the face: 0..1 across, 0..1 down
    glm::vec2 menu{0.f}; // the menu's coordinates there
};

struct MockPointer
{
    bool on{false};
    int panel{0};
    glm::vec2 face{0.5f};
};

// The world UI test (vr_worldui_test): its steps, a frame at a time.
struct Test
{
    int step{-1}; // -1: not running
    int frames{0};
    int scanRow{0};
    float scanV{0.f};
    cvar_t* setting{nullptr};
    za::String was;
    bool changed{false};
    const cvar_t* tried{nullptr};
    bool suppressChecked{false};
    glm::vec3 viewTarget{0.f};
    float wasPoint{1.f}; // vr_flat_wuipoint before the test
    int settled{0};      // frames the pose has held
    float dragU{0.6f};   // the slider's drag: where across the face the view is turned to
    float lastValue{0.f};
    int valueSteps{0};   // the slider's changes while dragged
    int modePanel{-1};   // vrtutorial's Turning panel
    bool seenTurning{false}, seenMouse{false};
    testkit::Tally tally;
};

struct State
{
    za::Vector<Panel> panels;
    const qmodel_t* readFor{nullptr}; // the world its panels were read from
    gfx::RenderTarget canvas;
    Hit hit;
    bool held{false}; // the click is held (its panel's: heldPanel)
    int heldPanel{-1};
    Source heldSource{Source::None};
    int heldHand{-1};
    MockPointer mock;
    Test test;
    int clicks{0};
};
State st; // seat-shared: the map's panels and seat 1's pointer (the keyboard and mouse's, the headset's)

[[nodiscard]] glm::vec3 parseVec(const char* s)
{
    glm::vec3 v{0.f};
    if(sscanf(s, "%f %f %f", &v.x, &v.y, &v.z) != 3)
    {
        return glm::vec3{0.f};
    }
    return v;
}

void place(Panel& p, float yaw)
{
    const float a = glm::radians(yaw);
    p.normal = glm::vec3{za::cos(a), za::sin(a), 0.f};
    p.up = glm::vec3{0.f, 0.f, 1.f};
    p.right = glm::normalize(glm::cross(-p.normal, p.up)); // (as the one facing it sees it)
}

// Its size from the clip's shape (menu units are not square: the rows are spaced out) once its image is known, else
// the clip's units.
void size(Panel& p)
{
    const float cw = za::max(p.view.z - p.view.x, 1.f), ch = za::max(p.view.w - p.view.y, 1.f);
    const float aspect = p.facePixels.x > 0 ? static_cast<float>(p.facePixels.y) / static_cast<float>(p.facePixels.x) : ch / cw;
    p.halfW = p.width * 0.5f;
    p.halfH = p.width * aspect * 0.5f;
}

void resolve(Panel& p)
{
    p.page = menu::pageByTitle(p.pageName);
    if(p.page < 0)
    {
        Con_Warning("%s: no menu page \"%s\"\n", className, p.pageName.cStr());
    }
    size(p);
}

// The part of its page panel `p` shows, from what the page drew (menu::worldContent; his words 2026-12-01: "ensure the
// contents of the menus are properly centered in the world-space panels"): a fit panel's every row and a margin round
// them; a clipped one's clip moved across so the rows in it sit in its middle (its size and rows as the map has them).
void viewOf(Panel& p)
{
    constexpr float margin = 8.f;
    float box[4]{};
    if(p.fit)
    {
        if(menu::worldContent(0.f, 0.f, box))
        {
            p.view = {box[0] - margin, box[1] - margin, box[2] + margin, box[3] + margin};
        }
        return;
    }
    p.view = p.clip;
    if(menu::worldContent(p.clip.y, p.clip.w, box))
    {
        const float shift = (box[0] + box[2]) * 0.5f - (p.clip.x + p.clip.z) * 0.5f;
        p.view.x += shift;
        p.view.z += shift;
    }
}

// The map's panels, from its entities (each client's own: the server frees them).
void readMap()
{
    if(st.readFor == cl.worldmodel)
    {
        return;
    }
    st.readFor = cl.worldmodel;
    st.panels.clear();
    st.hit = {};
    st.held = false;
    const char* data = cl.worldmodel ? cl.worldmodel->entities : nullptr;
    while(data)
    {
        data = COM_Parse(data);
        if(!data || com_token[0] != '{')
        {
            break;
        }
        Panel p;
        bool ours = false;
        float yaw = 0.f;
        while(data)
        {
            data = COM_Parse(data);
            if(!data || com_token[0] == '}')
            {
                break;
            }
            char key[64];
            q_strlcpy(key, com_token, sizeof(key));
            data = COM_Parse(data);
            if(!data)
            {
                break;
            }
            if(!q_strcasecmp(key, "classname"))
            {
                ours = !q_strcasecmp(com_token, className);
            }
            else if(!q_strcasecmp(key, "origin"))
            {
                p.origin = parseVec(com_token);
            }
            else if(!q_strcasecmp(key, "angle"))
            {
                yaw = static_cast<float>(atof(com_token));
            }
            else if(!q_strcasecmp(key, "angles"))
            {
                yaw = parseVec(com_token).y;
            }
            else if(!q_strcasecmp(key, "page"))
            {
                p.pageName = za::String{com_token};
            }
            else if(!q_strcasecmp(key, "clip"))
            {
                glm::vec4 c;
                if(sscanf(com_token, "%f %f %f %f", &c.x, &c.y, &c.z, &c.w) == 4 && c.z > c.x && c.w > c.y)
                {
                    p.clip = p.view = c;
                    p.fit = false;
                }
            }
            else if(!q_strcasecmp(key, "width"))
            {
                p.width = za::clamp(static_cast<float>(atof(com_token)), 4.f, 1024.f);
            }
            else if(!q_strcasecmp(key, "frame"))
            {
                p.frame = za::clamp(static_cast<float>(atof(com_token)), 0.f, 16.f);
            }
        }
        if(ours && static_cast<int>(st.panels.size()) < maxPanels)
        {
            place(p, yaw);
            resolve(p);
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
    if(p.page < 0 || !p.drawn)
    {
        return false;
    }
    const float denom = glm::dot(d, p.normal);
    if(!clampToFace && denom > -facingDot)
    {
        return false;
    }
    if(za::fabs(denom) < 1e-4f)
    {
        return false;
    }
    const float t = glm::dot(p.origin - o, p.normal) / denom;
    if(!clampToFace && (t <= 0.f || t > reach))
    {
        return false;
    }
    const glm::vec3 at = o + d * t;
    float a = glm::dot(at - p.origin, p.right), b = glm::dot(at - p.origin, p.up);
    if(clampToFace)
    {
        a = za::clamp(a, -p.halfW, p.halfW);
        b = za::clamp(b, -p.halfH, p.halfH);
    }
    else if(za::fabs(a) > p.halfW || za::fabs(b) > p.halfH)
    {
        return false;
    }
    out.valid = true;
    out.panel = i;
    out.point = p.origin + p.right * a + p.up * b;
    out.face = {a / (2.f * p.halfW) + 0.5f, 0.5f - b / (2.f * p.halfH)};
    out.menu = {p.view.x + out.face.x * (p.view.z - p.view.x), p.view.y + out.face.y * (p.view.w - p.view.y)};
    return true;
}

// The nearest panel the ray meets.
[[nodiscard]] Hit nearest(const glm::vec3& o, const glm::vec3& d, Source source, int hand)
{
    Hit best;
    float bestDistance = 0.f;
    const float reach = za::max(vr_worldui_reach.value, 1.f);
    for(int i = 0; i < static_cast<int>(st.panels.size()); i++)
    {
        Hit h;
        if(intersect(i, o, d, reach, h))
        {
            const float distance = glm::distance(o, h.point);
            if(!best.valid || distance < bestDistance)
            {
                best = h;
                bestDistance = distance;
            }
        }
    }
    best.source = source;
    best.hand = hand;
    return best;
}

void viewRay(glm::vec3& o, glm::vec3& d)
{
    vec3_t f, r, u;
    AngleVectors(r_refdef.viewangles, f, r, u);
    o = glm::vec3{r_refdef.vieworg[0], r_refdef.vieworg[1], r_refdef.vieworg[2]};
    d = glm::vec3{f[0], f[1], f[2]};
}

// This frame's pointer: the mock's, else a hand's laser (headset), else the view's middle (flat screen).
[[nodiscard]] Hit point(const hands::State& s)
{
    if(st.mock.on)
    {
        Hit h;
        if(st.mock.panel >= 0 && st.mock.panel < static_cast<int>(st.panels.size()))
        {
            const Panel& p = st.panels[st.mock.panel];
            const glm::vec3 spot = p.origin + p.right * ((st.mock.face.x - 0.5f) * 2.f * p.halfW) +
                                   p.up * ((0.5f - st.mock.face.y) * 2.f * p.halfH);
            (void)intersect(st.mock.panel, spot + p.normal * 32.f, -p.normal, 64.f, h);
        }
        h.source = Source::Mock;
        h.hand = HAND_MAIN;
        return h;
    }
    if(vrActive())
    {
        for(int hand : {HAND_MAIN, HAND_OFF})
        {
            glm::vec3 o, d;
            if(menuui::laserRay(s, hand, o, d))
            {
                const Hit h = nearest(o, d, Source::Hand, hand);
                if(h.valid)
                {
                    return h;
                }
            }
        }
        return {};
    }
    glm::vec3 o, d;
    viewRay(o, d);
    return nearest(o, d, Source::View, -1);
}

// A held click keeps to its panel (a slider dragged off its edge): the pointer's ray met with its plane, kept on it.
[[nodiscard]] Hit heldPoint(const hands::State& s)
{
    Hit h;
    glm::vec3 o, d;
    if(st.heldSource == Source::Mock)
    {
        return point(s);
    }
    if(st.heldSource == Source::Hand ? !menuui::laserRay(s, st.heldHand, o, d) : (viewRay(o, d), false))
    {
        return h;
    }
    (void)intersect(st.heldPanel, o, d, 0.f, h, true);
    h.source = st.heldSource;
    h.hand = st.heldHand;
    return h;
}

void press(bool down)
{
    if(down)
    {
        st.held = true;
        st.heldPanel = st.hit.panel;
        st.heldSource = st.hit.source;
        st.heldHand = st.hit.hand;
        st.clicks++;
        menu::worldClick(st.heldPanel, st.panels[st.heldPanel].page, true);
        return;
    }
    if(st.held && st.heldPanel < static_cast<int>(st.panels.size()))
    {
        menu::worldClick(st.heldPanel, st.panels[st.heldPanel].page, false);
    }
    st.held = false;
    st.heldPanel = -1;
}

// Flat-screen play: the pointing hand (his words 2026-12-01: "in flatscreen, when in range to use a world-space menu
// panel, if both hands are empty, the left hand is placed to the side of the player's body, and the right hand points
// with the index towards the cursor"). The main hand points (index out, the other fingers and the thumb closed: the
// finger curls as a headset's grip held with the trigger untouched, vr_view.cpp updateFingerFrames), the other rests at
// his side; both eased in and out together over vr_flat_wuipoint_time.
struct FlatPoint
{
    float share{0.f};       // the pose's share, before its ease
    double last{-1.0};      // cl.time of its last step
    glm::vec3 cursor{0.f};  // the cursor's point (kept while the pose eases out)
    glm::vec3 indexDir[2]{{1.f, 0.f, 0.f}, {1.f, 0.f, 0.f}}; // the drawn index finger's way in its hand's frame (fwd, left, up)
    glm::vec3 indexBase[2]{glm::vec3{0.f}, glm::vec3{0.f}}; // its knuckle there (units off the hand's place)
    bool measured[2]{false, false};
    float off{-1.f};        // degrees the drawn index finger is off the way from its knuckle to the cursor (-1: not known)
    float restDrop{0.f};    // the resting hand's place below its shoulder (units)
    double clickAt{-1e9};   // cl.time of the last press of attack on a panel (the poke's start)
    double clickEnd{-1e9};  // cl.time of its release (1e9 while attack is held: the hand stays out)
    float clickPush{0.f};   // the poke's reach towards the cursor this frame (units)
    float clickMost{0.f};   // its most since the test last cleared it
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
    if(glm::length(side) < 1e-3f)
    {
        side = fallback - a * glm::dot(a, fallback);
    }
    side = glm::normalize(side);
    return glm::mat3{a, side, glm::cross(a, side)};
}

[[nodiscard]] bool flatPointWanted()
{
    if(vrActive() || !flatplay::active() || vr_flat_wuipoint.value == 0.f || !st.hit.valid ||
        (st.hit.source != Source::View && st.hit.source != Source::Mock))
    {
        return false;
    }
    for(int h : {HAND_OFF, HAND_MAIN})
    {
        if(!held::handEmpty(h) || flashlight::holds(h) || flatfgrab::busy(h))
        {
            return false;
        }
    }
    return true;
}

// The pointing hand's index finger as last drawn, in its hand's frame (the model's own: measured, not assumed), and how far
// off the way to the cursor it is.
void measureIndex(int h)
{
    glm::vec3 p[4], palm, pos, rot;
    if(!view::drawnFingerPoints(h, handrig::Index, p, palm) || !view::drawnHandPose(h, pos, rot) || glm::distance(p[0], p[3]) < 0.5f)
    {
        return;
    }
    const glm::mat3 toLocal = glm::transpose(axesOf(rot));
    const glm::vec3 dir = toLocal * glm::normalize(p[3] - p[0]);
    const glm::vec3 base = toLocal * (p[0] - pos);
    const float k = fp.measured[h] ? 0.25f : 1.f;
    fp.indexDir[h] = glm::normalize(fp.indexDir[h] + (dir - fp.indexDir[h]) * k);
    fp.indexBase[h] += (base - fp.indexBase[h]) * k;
    fp.measured[h] = true;
    const glm::vec3 want = fp.cursor - p[0];
    if(glm::length(want) > 1e-3f)
    {
        fp.off = glm::degrees(za::acos(za::clamp(glm::dot(glm::normalize(p[3] - p[0]), glm::normalize(want)), -1.f, 1.f)));
    }
}

void testFrame();

} // namespace

namespace qvr::worldui
{

bool pointing()
{
    return st.hit.valid;
}

void frame(const hands::State& s)
{
    if(!usable())
    {
        st.hit = {};
        st.held = false;
        return;
    }
    readMap();
    const bool inGame = key_dest == key_game;
    st.hit = inGame ? (st.held ? heldPoint(s) : point(s)) : Hit{};
    if(st.held && !st.hit.valid)
    {
        press(false);
    }
    if(st.hit.valid)
    {
        menu::worldMouse(st.hit.panel, st.panels[st.hit.panel].page, st.hit.menu.x, st.hit.menu.y, st.held);
    }

    const glm::vec3 eye{r_refdef.vieworg[0], r_refdef.vieworg[1], r_refdef.vieworg[2]};
    for(const Panel& p : st.panels)
    {
        if(p.drawn && p.face.tex && glm::distance(eye, p.origin) < za::max(vr_worldui_draw_distance.value, 64.f) * 2.f)
        {
            // (A hair off the wall: its bezel's box goes behind the face.)
            text3d::queueImageBoard(p.face.tex, p.facePixels, p.origin + p.normal * (p.frame * 0.6f + 0.5f), p.right,
                p.up, {p.halfW, p.halfH}, p.frame);
        }
    }
    testFrame();
}

void render()
{
    if(!usable() || key_dest != key_game || st.panels.empty())
    {
        return;
    }
    QVR_GPU_PROFILE("world menu panels");
    const glm::vec3 eye{r_refdef.vieworg[0], r_refdef.vieworg[1], r_refdef.vieworg[2]};
    for(int i = 0; i < static_cast<int>(st.panels.size()); i++)
    {
        Panel& p = st.panels[i];
        if(p.page < 0 || (p.drawn && glm::distance(eye, p.origin) > za::max(vr_worldui_draw_distance.value, 64.f)))
        {
            continue;
        }
        float t[4]{}; // the menu's canvas transform as drawn: scale x, y, offset x, y (to the canvas's -1..1)
        const int canvasWide = canvasWidth();
        panel::drawIntoCanvas(st.canvas, canvasWide, canvasHeight, false, [&] { menu::worldDraw(i, p.page, t, st.held && st.heldPanel == i); });
        if(!st.canvas.tex || t[0] == 0.f || t[1] == 0.f)
        {
            continue;
        }
        viewOf(p);
        // The clip in the canvas (0..1, v up: menu y grows down).
        const float u0 = (p.view.x * t[0] + t[2] + 1.f) * 0.5f, u1 = (p.view.z * t[0] + t[2] + 1.f) * 0.5f;
        const float vTop = (p.view.y * t[1] + t[3] + 1.f) * 0.5f, vBottom = (p.view.w * t[1] + t[3] + 1.f) * 0.5f;
        const glm::ivec2 pixels{za::clamp(static_cast<int>((u1 - u0) * canvasWide + 0.5f), 8, canvasWide),
            za::clamp(static_cast<int>(za::fabs(vTop - vBottom) * canvasHeight + 0.5f), 8, canvasHeight)};
        if(!p.face.ensure(pixels.x, pixels.y, gfx::RenderTargetFormat{.mipmaps = true, .fboName = "vr canvas"}, "world menu panel"))
        {
            continue;
        }
        p.facePixels = pixels;
        size(p);
        gfx::begin2D(p.face, pixels.x, pixels.y);
        const glm::vec4 white{1.f};
        const gfx::Vertex c[4] = {{{-1.f, -1.f, 0.f}, {u0, vBottom}, white}, {{1.f, -1.f, 0.f}, {u1, vBottom}, white},
            {{1.f, 1.f, 0.f}, {u1, vTop}, white}, {{-1.f, 1.f, 0.f}, {u0, vTop}, white}};
        const gfx::Vertex quad[6] = {c[0], c[1], c[2], c[0], c[2], c[3]};
        gfx::draw(quad, glm::mat4{1.f}, {.shade = gfx::Shade::Texture, .blend = gfx::Blend::Opaque, .depthTest = false, .depthWrite = false},
            st.canvas.tex);
        if(st.hit.valid && st.hit.panel == i)
        {
            // The arrow where the pointer is (his mockup: the flat screen's cursor; in a headset under the laser's spot).
            const float W = static_cast<float>(pixels.x), H = static_cast<float>(pixels.y);
            flatholster::drawCursorArrow({st.hit.face.x * W, st.hit.face.y * H}, za::max(W / za::max(p.view.z - p.view.x, 1.f) * 12.f, 8.f),
                [W, H](float x, float y) { return glm::vec3{x / W * 2.f - 1.f, 1.f - y / H * 2.f, 0.f}; }, 1.f);
        }
        gfx::end2D();
        p.drawn = true;
    }
}

void drawInEye(const hands::State& s)
{
    if(!st.hit.valid || st.hit.source != Source::Hand)
    {
        return;
    }
    glm::vec3 o, d;
    if(menuui::laserRay(s, st.hit.hand, o, d))
    {
        menuui::drawLaser(o, st.hit.point, true, st.held, 1.f);
    }
}

bool button(int hand, posing::Button b, bool down)
{
    if(b != posing::Button::Trigger)
    {
        return false;
    }
    if(!down)
    {
        if(st.held && st.heldHand == hand && st.heldSource != Source::View)
        {
            press(false);
            return true;
        }
        return false;
    }
    if(!st.held && st.hit.valid && st.hit.hand == hand && (st.hit.source == Source::Hand || st.hit.source == Source::Mock))
    {
        press(true);
        return true;
    }
    return false;
}

bool attack(bool down)
{
    if(!down)
    {
        if(st.held && (st.heldSource == Source::View || st.heldSource == Source::Mock))
        {
            fp.clickEnd = cl.time;
            press(false);
            return true;
        }
        return false;
    }
    if(!st.held && st.hit.valid && (st.hit.source == Source::View || st.hit.source == Source::Mock) && key_dest == key_game)
    {
        press(true);
        fp.clickAt = cl.time; // (the pointing hand's poke: flatPose)
        fp.clickEnd = 1e9;
        return true;
    }
    return false;
}

float flatPointShare(int hand)
{
    return hand == HAND_MAIN && !vrActive() && flatplay::active() ? geom::smooth01(fp.share) : 0.f;
}

void flatPose(hands::State& s, const glm::vec3& aim)
{
    const double dt = fp.last >= 0.0 ? za::clamp(cl.time - fp.last, 0.0, 0.1) : 0.0;
    fp.last = cl.time;
    const bool want = flatPointWanted();
    if(want)
    {
        fp.cursor = st.hit.point;
    }
    const float time = za::clamp(vr_flat_wuipoint_time.value, 0.02f, 2.f);
    fp.share = za::clamp(fp.share + (want ? 1.f : -1.f) * static_cast<float>(dt) / time, 0.f, 1.f);
    fp.off = -1.f;
    const float k = geom::smooth01(fp.share);
    if(k <= 0.f || vrActive() || !flatplay::active())
    {
        return;
    }
    // The frame the flat hands are placed in (the view's yaw and roll, its pitch held to vr_flat_pose_pitch).
    const float posePitch = za::clamp(vr_flat_pose_pitch.value, 0.f, 90.f);
    glm::vec3 fwd, right, up;
    hands::angleVectors(glm::vec3{za::clamp(aim.x, -posePitch, posePitch), aim.y, aim.z}, fwd, right, up);
    const float span = flatplay::armReach();
    const glm::vec3 nudge = flatplay::eyeNudge(aim);
    const glm::vec3 worldUp{0.f, 0.f, 1.f};

    // The other hand at his side: placed off its shoulder, turned from level (its fingers down, turned and rolled in).
    {
        const int h = HAND_OFF;
        const float side = -1.f;
        const glm::vec3 shoulder = flatplay::shoulderOf(s, h) + nudge;
        const glm::vec3 pos = shoulder + (fwd * flatplay::poseNum(vr_flat_wuipoint_rest_fwd) +
                                             right * (side * flatplay::poseNum(vr_flat_wuipoint_rest_out)) -
                                             up * flatplay::poseNum(vr_flat_wuipoint_rest_down)) *
                                             span;
        const glm::vec3 rot{za::clamp(vr_flat_wuipoint_rest_pitch.value, -90.f, 90.f),
            aim.y + side * za::clamp(vr_flat_wuipoint_rest_yaw.value, -90.f, 90.f), side * za::clamp(vr_flat_wuipoint_rest_roll.value, -180.f, 180.f)};
        flatfgrab::blendHand(s, h, pos, axesOf(rot), k);
        fp.restDrop = glm::dot(shoulder - s.pos[h], worldUp);
    }

    // The main hand: off its shoulder, turned so its index finger (as its model has it: measureIndex) lies on the line
    // from its knuckle to the cursor, the palm down, rolled in by vr_flat_wuipoint_roll.
    const int h = HAND_MAIN;
    const float side = h == HAND_OFF ? -1.f : 1.f;
    const glm::vec3 pos = flatplay::shoulderOf(s, h) + nudge +
                          (fwd * flatplay::poseNum(vr_flat_wuipoint_fwd) + right * (side * flatplay::poseNum(vr_flat_wuipoint_out)) -
                              up * flatplay::poseNum(vr_flat_wuipoint_down)) *
                              span;
    const grip::HandFrame hf = grip::handFrame(h, h == HAND_OFF, true);
    const glm::vec3 palmLocal =
        glm::length(hf.palmNormal) > 1e-3f ? glm::normalize(hf.palmNormal) : glm::vec3{0.f, h == HAND_OFF ? -1.f : 1.f, 0.f};
    glm::vec3 indexLocal = fp.indexDir[h];
    if(!fp.measured[h])
    {
        indexLocal = glm::normalize(glm::vec3{1.f, 0.f, 0.f} - palmLocal * palmLocal.x);
    }
    const glm::mat3 local = frameAlong(indexLocal, palmLocal, glm::vec3{0.f, 0.f, 1.f});
    const float yaw = glm::radians(-side * za::clamp(vr_flat_wuipoint_yaw.value, -45.f, 45.f));
    const float pitch = glm::radians(-za::clamp(vr_flat_wuipoint_pitch.value, -45.f, 45.f));
    const float roll = glm::radians(side * za::clamp(vr_flat_wuipoint_roll.value, -180.f, 180.f));
    glm::mat3 axes = axesOf(aim);
    glm::vec3 from = pos;
    for(int pass = 0; pass < 2; pass++) // (the knuckle is off the hand's place: aimed again from where it lands)
    {
        glm::vec3 dir = fp.cursor - from;
        dir = glm::length(dir) > 1e-3f ? glm::normalize(dir) : fwd;
        dir = glm::angleAxis(yaw, worldUp) * dir;
        glm::vec3 across = glm::cross(dir, worldUp);
        across = glm::length(across) > 1e-3f ? glm::normalize(across) : right;
        dir = glm::normalize(glm::angleAxis(pitch, across) * dir);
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
    const double inEnd = fp.clickAt + 0.4 * clickTime;
    const double holdEnd = za::max(inEnd, fp.clickEnd) + static_cast<double>(za::clamp(vr_flat_wuipoint_click_hold.value, 0.f, 2.f));
    const auto ease = [](float x) {
        x = za::clamp(x, 0.f, 1.f);
        return x * x * x * (x * (x * 6.f - 15.f) + 10.f);
    };
    float poke = 0.f;
    if(cl.time >= fp.clickAt)
    {
        poke = cl.time < inEnd ? ease(static_cast<float>((cl.time - fp.clickAt) / (0.4 * clickTime)))
                               : (cl.time <= holdEnd ? 1.f : 1.f - ease(static_cast<float>((cl.time - holdEnd) / (0.6 * clickTime))));
    }
    glm::vec3 toCursor = fp.cursor - pos;
    toCursor = glm::length(toCursor) > 1e-3f ? glm::normalize(toCursor) : fwd;
    fp.clickPush = poke * za::clamp(vr_flat_wuipoint_click_reach.value, 0.f, 32.f) * k;
    fp.clickMost = za::max(fp.clickMost, fp.clickPush);
    // The click's target pose, tweakable: a move (view forward, right, up) and a turn (pitch, yaw, roll) at full poke.
    const glm::vec3 shift = fwd * flatplay::poseNum(vr_flat_wuipoint_click_fwd) + right * flatplay::poseNum(vr_flat_wuipoint_click_right) +
                            up * flatplay::poseNum(vr_flat_wuipoint_click_up);
    const float kp = poke * k;
    const glm::mat3 turn = glm::mat3_cast(
        glm::angleAxis(glm::radians(-za::clamp(vr_flat_wuipoint_click_yaw.value, -90.f, 90.f)) * kp, worldUp) *
        glm::angleAxis(glm::radians(-za::clamp(vr_flat_wuipoint_click_pitch.value, -90.f, 90.f)) * kp, right) *
        glm::angleAxis(glm::radians(za::clamp(vr_flat_wuipoint_click_roll.value, -180.f, 180.f)) * kp, fwd));
    flatfgrab::blendHand(s, h, pos + toCursor * fp.clickPush + shift * kp, turn * axes, k);
    if(k >= 0.999f)
    {
        measureIndex(h);
    }
}

} // namespace qvr::worldui

extern "C" int VR_WorldUiAttack(int down)
{
    return worldui::attack(down != 0) ? 1 : 0;
}

extern "C" int VR_ClientOnlyClass(const char* classname)
{
    return classname && !q_strcasecmp(classname, className) ? 1 : 0;
}

namespace
{

void dump_f()
{
    readMap();
    Con_Printf("WORLDUI panels %d pointing %d panel %d source %d held %d clicks %d\n", static_cast<int>(st.panels.size()),
        st.hit.valid ? 1 : 0, st.hit.panel, static_cast<int>(st.hit.source), st.held ? 1 : 0, st.clicks);
    for(int i = 0; i < static_cast<int>(st.panels.size()); i++)
    {
        const Panel& p = st.panels[i];
        Con_Printf("WORLDUI %d page \"%s\" (%d) at %.0f %.0f %.0f facing %.2f %.2f clip %g %g %g %g size %.1f x %.1f image %d x %d drawn %d\n",
            i, p.pageName.cStr(), p.page, p.origin.x, p.origin.y, p.origin.z, p.normal.x, p.normal.y, p.view.x, p.view.y,
            p.view.z, p.view.w, p.halfW * 2.f, p.halfH * 2.f, p.facePixels.x, p.facePixels.y, p.drawn ? 1 : 0);
    }
    if(st.hit.valid)
    {
        cvar_t* setting = nullptr;
        const char* row = menu::worldRow(st.hit.panel, setting);
        Con_Printf("WORLDUI cursor menu %.1f %.1f face %.2f %.2f row \"%s\" %s %s\n", st.hit.menu.x, st.hit.menu.y,
            st.hit.face.x, st.hit.face.y, row, setting ? setting->name : "-", setting ? setting->string : "");
    }
}

// vr_worldui_point <panel> <across> <down> | off: a mock pointer on panel n (from 0) at that spot of its face (0..1
// each), whatever the view or the hands (tests; the attack button and either trigger click there).
void point_f()
{
    if(Cmd_Argc() >= 2 && !q_strcasecmp(Cmd_Argv(1), "off"))
    {
        st.mock.on = false;
        return;
    }
    if(Cmd_Argc() < 4)
    {
        Con_Printf("vr_worldui_point <panel> <across 0..1> <down 0..1> | off\n");
        return;
    }
    st.mock = {true, atoi(Cmd_Argv(1)), {static_cast<float>(atof(Cmd_Argv(2))), static_cast<float>(atof(Cmd_Argv(3)))}};
}

// vr_worldui_add [page] [width] [x0 y0 x1 y1]: a menu panel (Locomotion by default; the clip as the entity's) in front of you, 48 units off,
// facing you, for this map (a debug aid: Debug > Tools).
void add_f()
{
    readMap();
    if(!usable() || static_cast<int>(st.panels.size()) >= maxPanels)
    {
        Con_Printf("vr_worldui_add: not in a map, or %d panels already\n", maxPanels);
        return;
    }
    Panel p;
    p.pageName = za::String{Cmd_Argc() >= 2 ? Cmd_Argv(1) : "Locomotion"};
    p.width = Cmd_Argc() >= 3 ? za::clamp(static_cast<float>(atof(Cmd_Argv(2))), 4.f, 1024.f) : 64.f;
    if(Cmd_Argc() >= 7)
    {
        const glm::vec4 c{atof(Cmd_Argv(3)), atof(Cmd_Argv(4)), atof(Cmd_Argv(5)), atof(Cmd_Argv(6))};
        if(c.z > c.x && c.w > c.y)
        {
            p.clip = p.view = c;
            p.fit = false;
        }
    }
    p.added = true;
    glm::vec3 o, d;
    viewRay(o, d);
    d.z = 0.f;
    d = glm::length(d) > 1e-3f ? glm::normalize(d) : glm::vec3{1.f, 0.f, 0.f};
    p.origin = o + d * 48.f;
    place(p, glm::degrees(za::atan2(-d.y, -d.x)));
    resolve(p);
    st.panels.pushBack(static_cast<Panel&&>(p));
    Con_Printf("vr_worldui_add: panel %d, page \"%s\"\n", static_cast<int>(st.panels.size()) - 1, st.panels.back().pageName.cStr());
}

// vr_worldui_test: the map's first panel (vrtutorial's): read, drawn; a row found by the mock pointer down its face;
// +attack there is the menu's click (the row's setting changed, the attack not pressed in the game) and -attack its
// end; off the panel +attack is the game's. On a flat screen, the view's middle on it from in front (setpos) points at
// it. Ends "worldui_test: N passed, M failed" (a step waits at most 200 frames: FAIL "timed out").
void test_f()
{
    readMap();
    st.test = Test{};
    st.test.step = 0;
    st.mock.on = false;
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
    if(st.panels.empty())
    {
        return;
    }
    const Panel& p = st.panels[0];
    const glm::vec3 spot = p.origin + p.right * ((across - 0.5f) * 2.f * p.halfW) + p.up * ((0.5f - down) * 2.f * p.halfH);
    const glm::vec3 d = spot - glm::vec3{r_refdef.vieworg[0], r_refdef.vieworg[1], r_refdef.vieworg[2]};
    cl.viewangles[PITCH] = -glm::degrees(za::atan2(d.z, glm::length(glm::vec2{d.x, d.y})));
    cl.viewangles[YAW] = glm::degrees(za::atan2(d.y, d.x));
}

void testEnd()
{
    Test& t = st.test;
    st.mock.on = false;
    if(t.setting)
    {
        Cvar_Set(t.setting->name, t.was.cStr());
    }
    t.step = -1;
    t.tally.verdict("worldui_test");
}

void testFrame()
{
    Test& t = st.test;
    if(t.step < 0)
    {
        return;
    }
    constexpr const char* name = "worldui_test";
    if(++t.frames > testGiveUp)
    {
        t.tally.check(false, name, va("step %d: timed out", t.step));
        testEnd();
        return;
    }
    const auto next = [] {
        st.test.step++;
        st.test.frames = 0;
        st.test.settled = 0;
    };
    seatinput_t* const in = CL_SeatInput();
    switch(t.step)
    {
        case 0:
        {
            const bool any = !st.panels.empty();
            t.tally.check(any && st.panels[0].page >= 0, name,
                va("the map's panel read: %d panel(s), the first's page \"%s\" found", static_cast<int>(st.panels.size()),
                    any ? st.panels[0].pageName.cStr() : ""));
            if(!any || st.panels[0].page < 0)
            {
                testEnd();
                return;
            }
            // Nothing pointed at (the mock off; the test begins away from it): +attack is the game's.
            if(!st.hit.valid)
            {
                const bool taken = worldui::attack(true);
                t.tally.check(!taken, name, "pointing at no panel: the attack button is the game's");
            }
            next();
            return;
        }
        case 1:
            if(st.panels[0].drawn && st.panels[0].face.tex)
            {
                t.tally.check(true, name, va("drawn: its image %d x %d, %.0f x %.0f units", st.panels[0].facePixels.x,
                                              st.panels[0].facePixels.y, st.panels[0].halfW * 2.f, st.panels[0].halfH * 2.f));
                t.scanV = 0.04f;
                st.mock = {true, 0, {0.67f, t.scanV}}; // (over the rows' widgets: a click there changes a setting)
                next();
            }
            return;
        case 2:
        {
            // Down the face a step a frame (the mouse moved there this frame) to a row with a setting.
            cvar_t* setting = nullptr;
            const char* row = st.hit.valid ? menu::worldRow(st.hit.panel, setting) : "";
            if(st.hit.valid && setting && row[0] && setting != t.tried)
            {
                t.setting = setting;
                t.tried = setting;
                t.was = za::String{setting->string};
                Con_Printf("worldui_test: row \"%s\" (%s %s) at %.2f down\n", row, setting->name, setting->string, t.scanV);
                Cmd_ExecuteString("+attack", src_command);
                next();
                return;
            }
            t.scanV += 0.04f;
            if(t.scanV > 0.97f)
            {
                t.tally.check(false, name, "a row with a setting under the pointer somewhere down the face");
                testEnd();
                return;
            }
            st.mock.face.y = t.scanV;
            return;
        }
        case 3:
        {
            t.changed = ZA_STRCMP(t.setting->string, t.was.cStr()) != 0;
            Con_Printf("worldui_test: +attack: %s %s -> %s\n", t.setting->name, t.was.cStr(), t.setting->string);
            if(t.changed || !t.suppressChecked)
            {
                t.tally.check(st.held && (in->attack.state & 1) == 0, name,
                    "+attack on it: the attack not pressed in the game (the menu's click held instead)");
                t.suppressChecked = true;
            }
            Cmd_ExecuteString("-attack", src_command);
            next();
            return;
        }
        case 4:
            if(!t.changed)
            {
                // (A row a click leaves as it was: a drop-down's, a label: the next one down.)
                t.tally.check(!st.held, name, "-attack: the click let go");
                Cvar_Set(t.setting->name, t.was.cStr());
                t.setting = nullptr;
                t.scanV += 0.04f;
                if(t.scanV > 0.97f)
                {
                    t.tally.check(false, name, "a row a click changes, somewhere down the face");
                    testEnd();
                    return;
                }
                st.mock.face.y = t.scanV;
                t.step = 2;
                t.frames = 0;
                return;
            }
            t.tally.check(true, name, va("the click changed %s: %s -> %s", t.setting->name, t.was.cStr(), t.setting->string));
            t.tally.check(!st.held && (in->attack.state & 1) == 0, name, "-attack: the click let go");
            Cvar_Set(t.setting->name, t.was.cStr());
            st.mock.on = false;
            if(vrActive())
            {
                t.step = 11; // (the flat screen's view and pointing hand skipped)
                t.frames = 0;
                return;
            }
            {
                // In front of it, 64 units off, looking at its middle (the eye 22 over the origin).
                const Panel& p = st.panels[0];
                const glm::vec3 at = p.origin + p.normal * 64.f;
                const float yaw = glm::degrees(za::atan2(-p.normal.y, -p.normal.x));
                t.viewTarget = at;
                Cbuf_AddText(va("setpos %g %g %g 0 %g 0\n", at.x, at.y, at.z - 22.f, yaw));
            }
            next();
            return;
        case 5:
            if(st.hit.valid && st.hit.source == Source::View && st.hit.panel == 0)
            {
                t.tally.check(true, name, va("the view's middle from in front: on it at %.2f %.2f of its face", st.hit.face.x,
                                              st.hit.face.y));
                if(!flatplay::active())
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
            // The pointing hand (flat play, both hands empty): eased in, its fingers settled (a second at the full pose),
            // the drawn index finger on the line to the cursor, the other hand down at his side.
            if(fp.share >= 1.f && fp.off >= 0.f && ++t.settled >= 72)
            {
                t.tally.check(fp.off < 8.f, name, va("flat, hands empty: the drawn index finger points at the cursor (%.1f deg off)", fp.off));
                t.tally.check(fp.restDrop > 0.4f * flatplay::armReach(), name,
                    va("the other hand rests at his side (%.1f units below its shoulder)", fp.restDrop));
                Cbuf_AddText("screenshot\n"); // (his review: pointing, then as before)
                t.scanV = 0.5f;
                next();
            }
            return;
        case 7:
        {
            // A slider row under the view's middle (the face scanned down from its middle, a step every other frame: the
            // view turned there, the mouse moved there).
            aimView(acrossAt(0, 212.f), t.scanV); // (a slider's track: the menu's midPos 204 to 288)
            if((t.frames & 1) == 0)
            {
                return;
            }
            cvar_t* setting = nullptr;
            (void)menu::worldRow(0, setting);
            // (The view's middle there already: on the slider's track, where a press grabs it, as in the menu.)
            if(st.hit.valid && st.hit.source == Source::View && za::fabs(st.hit.face.x - acrossAt(0, 212.f)) < 0.02f && setting &&
                menu::worldRowSlider(0))
            {
                t.setting = setting;
                t.was = za::String{setting->string};
                t.lastValue = setting->value;
                t.valueSteps = 0;
                fp.clickMost = 0.f;
                Con_Printf("worldui_test: slider %s %s at %.2f down: the attack key held (K_MOUSE1 down)\n", setting->name,
                    setting->string, t.scanV);
                Key_Event(K_MOUSE1, true); // (the real key: its binding's +attack)
                t.dragU = acrossAt(0, 284.f); // (along the track, to its start)
                next();
                return;
            }
            t.scanV = t.scanV >= 0.96f ? 0.04f : t.scanV + 0.04f;
            if(t.frames > 120)
            {
                t.tally.check(false, name, "a slider row under the view's middle somewhere on the face");
                testEnd();
            }
            return;
        }
        case 8:
            // Held: the view swept along the slider (as the mouse turns it), the slider following.
            aimView(t.dragU, t.scanV);
            if(!st.held)
            {
                return; // (the key's +attack not run yet)
            }
            if(t.settled++ == 0)
            {
                t.tally.check((in->attack.state & 1) == 0, name, "the attack key held on the slider: the game's attack not pressed");
            }
            if(t.setting->value != t.lastValue)
            {
                t.valueSteps++;
                t.lastValue = t.setting->value;
            }
            if(t.settled % 10 == 1)
            {
                Con_Printf("worldui_test: drag at %.3f: hit %d menu %.1f %.1f, %s %s\n", t.dragU, st.hit.valid ? 1 : 0, st.hit.menu.x,
                    st.hit.menu.y, t.setting->name, t.setting->string);
            }
            t.dragU -= 0.005f;
            if(t.dragU <= acrossAt(0, 196.f))
            {
                Key_Event(K_MOUSE1, false);
                next();
            }
            return;
        case 9:
            if(st.held)
            {
                return;
            }
            Con_Printf("worldui_test: dragged %s %s -> %s, %d steps\n", t.setting->name, t.was.cStr(), t.setting->string, t.valueSteps);
            t.tally.check(t.valueSteps >= 3, name,
                va("the attack key held, the view swept along the slider: it followed (%d changes, %s -> %s)", t.valueSteps,
                    t.was.cStr(), t.setting->string));
            t.tally.check(fp.clickMost > 0.5f * za::clamp(vr_flat_wuipoint_click_reach.value, 0.f, 32.f), name,
                va("the press poked the pointing hand towards the cursor (%.1f units at its most)", fp.clickMost));
            Cvar_Set(t.setting->name, t.was.cStr());
            t.setting = nullptr;
            aimView(0.5f, 0.5f);
            Cbuf_AddText("tune vr_flat_wuipoint 0\n");
            next();
            return;
        case 10:
            if(fp.share <= 0.f && ++t.settled >= 36)
            {
                t.tally.check(true, name, "vr_flat_wuipoint 0: the hands back to their own pose");
                Cbuf_AddText(va("screenshot\ntune vr_flat_wuipoint %g\n", t.wasPoint));
                next();
            }
            return;
        case 11:
        {
            // vrtutorial's two settings panels (his words 2026-12-01, words_1201e): their pages found and drawn, their rows
            // fitted and centred, and the Turning one's rows this mode's alone (a headset's Turning, a flat screen's Mouse
            // Speed), the mock pointer down its face.
            t.modePanel = -1;
            int pair = 0;
            for(int i = 0; i < static_cast<int>(st.panels.size()); i++)
            {
                const Panel& p = st.panels[i];
                const char* title = menu::pageTitle(p.page);
                if(p.page >= 0 && p.drawn && p.fit && (!ZA_STRCMP(title, "Turning and Looking") || !ZA_STRCMP(title, "Moving")))
                {
                    pair++;
                    Con_Printf("worldui_test: panel %d \"%s\": shows %g %g %g %g (%.0f x %.0f units)\n", i, menu::pageTitle(p.page),
                        p.view.x, p.view.y, p.view.z, p.view.w, p.halfW * 2.f, p.halfH * 2.f);
                    if(!ZA_STRCMP(title, "Turning and Looking"))
                    {
                        t.modePanel = i;
                    }
                }
            }
            t.tally.check(pair == 2 && t.modePanel >= 0, name, va("the settings room's two panels read and drawn (%d)", pair));
            if(t.modePanel < 0)
            {
                testEnd();
                return;
            }
            t.scanV = 0.02f;
            t.seenTurning = t.seenMouse = false;
            st.mock = {true, t.modePanel, {0.5f, t.scanV}};
            next();
            return;
        }
        case 12:
        {
            cvar_t* setting = nullptr;
            const char* row = st.hit.valid && st.hit.panel == t.modePanel ? menu::worldRow(t.modePanel, setting) : "";
            t.seenTurning = t.seenTurning || (setting && !ZA_STRCMP(setting->name, "vr_snap_turn"));
            t.seenMouse = t.seenMouse || ZA_STRSTR(row, "Mouse") != nullptr;
            t.scanV += 0.04f;
            if(t.scanV < 0.99f)
            {
                st.mock.face.y = t.scanV;
                return;
            }
            const bool vr = vrActive();
            t.tally.check(vr ? t.seenTurning && !t.seenMouse : t.seenMouse && !t.seenTurning, name,
                va("the Turning panel shows this mode's rows alone (%s): Turning %s, Mouse Speed %s", vr ? "headset" : "flat screen",
                    t.seenTurning ? "shown" : "not shown", t.seenMouse ? "shown" : "not shown"));
            testEnd();
            return;
        }
        default: testEnd(); return;
    }
}

} // namespace

namespace qvr::worldui
{

void registerCommands()
{
    Cmd_AddCommand("vr_worldui_dump", dump_f);
    Cmd_AddCommand("vr_worldui_point", point_f);
    Cmd_AddCommand("vr_worldui_add", add_f);
    Cmd_AddCommand("vr_worldui_test", test_f);
}

} // namespace qvr::worldui
