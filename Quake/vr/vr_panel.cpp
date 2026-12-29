// vr_panel.cpp -- Ironwail's 2D layer (menus, console, HUD) in the headset.
//
// While the eyes are rendered, the 2D pass draws into an offscreen canvas instead of the
// window; the canvas is then composited over the desktop mirror, and shown in each eye:
// - while a menu or the console is open, as a panel floating in front of the player;
// - in game, the rest (centre prints, notify lines) on a panel that follows the head. The flat
//   HUD (Sbar_Draw, any hudstyle) is never in the headset: it is drawn on the window only (the
//   wrist gadget is the HUD in the eyes). With vr_hud_mode 0 the canvas gets a classic status bar
//   (the CANVAS_SBAR rectangle) instead, attached to a hand as the old engine's VR_DrawSbar
//   (vr_sbar_mode, vr_sbar_offset_*, vr_hud_scale).
// The screen-space crosshair is left out: in VR the hands aim.
// With the VR menu style (vr_menuui.cpp) the menu panel is sized by the menu's pixels, and a laser
// from a hand points at it.

#include "keys_seat.h"
#include "vr_hand.hpp"
#include "cvars/vr_cvars_menu.hpp"
#include "cvars/vr_cvars_misc_c.hpp"
#include "cvars/vr_cvars_misc_h.hpp"
#include "cvars/vr_cvars_misc_i.hpp"
#include "cvars/vr_cvars_misc_m.hpp"
#include "cvars/vr_cvars_misc_s.hpp"
#include "cvars/vr_cvars_misc_v.hpp"
#include "cvars/vr_cvars_misc_w.hpp"
#include "vr_deathview.hpp"
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/mat4x4.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>
#include <glm/ext/matrix_transform.hpp>
#include <glm/gtc/quaternion.hpp>
#include "common.h"
#include "console.h"
#include "vid.h"
#include "screen.h"
#include "draw.h"
#include "client.h"
#include "vr_seat.hpp"
#include "keys.h"
#include "menu.h"
#include "glquake.h"
#include "host.h"
#include "vr_engine_draw.hpp"
#include "vr_backend.hpp"
#include "vr_api_host.h"
#include "vr_api_client.h"
#include "vr_gadget.hpp"
#include "vr_flatholster.hpp"
#include "vr_gfx.hpp"
#include "vr_glutil.hpp"
#include "vr_hands.hpp"
#include "vr_highlights.hpp"
#include "vr_main.hpp"
#include "vr_mem.hpp"
#include "vr_menu.hpp"
#include "vr_menuui.hpp"
#include "vr_vkeyboard.hpp"
#include "vr_panel.hpp"
#include "vr_body.hpp"
#include "vr_profile.hpp"
#include "vr_text3d.hpp"
#include "vr_window.hpp"

#include "Zancle/Base/Exchange.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Ceil.hpp"
#include "Zancle/Math/Exp.hpp"
#include "Zancle/Math/Floor.hpp"
#include "Zancle/Math/Fmax.hpp"
#include "Zancle/Math/Fmin.hpp"
#include "Zancle/Math/Lround.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Remainder.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Acos.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "vr_api_runtime.h"
#include "cmd.h"
#include "vr_svstatus.hpp"
#include "vr_testkit.hpp"
#include "vr_toolgun.hpp"
#include "vr_visor.hpp"
#include "vr_arenacards.hpp"
#include "vr_worldui.hpp"
#include "vr_weaponwheel.hpp"
#include "vr_waveeditor.hpp"
#include "vr_api_render.h"


using namespace qvr;

namespace
{

constexpr glm::vec4 wholeCanvas{0.f, 0.f, 1.f, 1.f};
constexpr glm::vec4 noMask{0.f, 0.f, 0.f, 0.f};

gfx::RenderTarget canvas;
bool              drawingToCanvas = false;

// The headset's eye images: their pixels per unit of tangent up the view (their projection's), from the last eye
// rendered; 0 before one was. What the canvas is sized for (vr_menu_resolution).
float eyePixelsPerTan = 0.f;

// The canvas's quads, each draw (the main thread).
struct PanelScratch
{
    za::Vector<gfx::Vertex> vertices;
    auto                    members()
    {
        return qvr::mem::list(vertices);
    }
};
mem::Scratch<PanelScratch> panelScratch{"panel"};
bool                       stereoThisFrame = false;

bool panelWasVisible = false;
bool panelWasForGame = false; // seat-shared: the headset's panel, as panelWasVisible; shown for the game (shownForGame)
double panelInEyesTime = -1.0; // when the panel was last shown in the eyes

// The menu panel moved by a hand (menuui's grab: placeMenu), kept while it stays open: its middle from the player's box
// (playerOrigin) and its axes, in the play space (turned back by its yaw: it turns and walks with the player). Not
// placed: in front of the head, its yaw frozen when it appears, turning with the player.
struct MenuPlacement
{
    bool      placed{false};
    glm::vec3 offset{0.f};
    glm::vec3 right{0.f, -1.f, 0.f};
    glm::vec3 up{0.f, 0.f, 1.f};
};

// Each VR menu's panel (menu::instanceCount, MULTI_MENU.md): where it is, and the canvas it is drawn into (the first's:
// the 2D layer's own; the others their own, drawn after it: VR_End2D). The current menu's: curPanel().
struct MenuPanel
{
    MenuPlacement     placement;
    float             yawOffset{0.f}; // in front of the head: its yaw in the play space, frozen when it appears
    gfx::RenderTarget own;            // (the panels after the first)
    // Where it was last (vr_menu_panel_remember), from the first panel: its middle and axes along the first's right, up
    // and facing (away from the viewer).
    bool      remembered{false};
    glm::vec3 centre{0.f}, right{0.f}, up{0.f};
};
MenuPanel menuPanels[menu::instanceSlots];

[[nodiscard]] MenuPanel& curPanel()
{
    return menuPanels[menu::currentInstance()];
}

[[nodiscard]] const gfx::RenderTarget& menuCanvas(int instance)
{
    return instance > 0 ? menuPanels[instance].own : canvas;
}

// The 2D pass's target while it draws (the canvas, or a panel's own: VR_CanvasPixels).
const gfx::RenderTarget* drawTarget = &canvas;

// The in-game HUD panel follows the head, smoothly.
bool      hudAnglesValid = false;
glm::vec2 hudAngles{0.f}; // pitch, yaw
double    hudAnglesTime = 0.0;

// Crosshair setting, while the 2D pass draws into the canvas without it.
float savedCrosshair = 0.f;

// The HUD left out of the canvas this 2D pass, for the window (VR_SbarInCanvas).
bool windowHudPending = false;

// With vr_hud_mode 0 (a status bar on a hand), or dead with the gadget hidden (body::gearHiddenForDeath), the canvas
// holds the classic status bar regardless of hudstyle.
[[nodiscard]] bool handSbar()
{
    return static_cast<int>(vr_hud_mode.value) == 0 || body::gearHiddenForDeath();
}

// Draws the canvas as a quad: `mvp` maps the quad's (0..1, 0..1) to clip space, and its corners
// to `uvRect` (u0, v0, u1, v1) of the canvas; texels inside `mask` (same layout, empty when
// u1 <= u0) are left out, with a texel round them: the filtering at the hole's edge would
// otherwise blend in the texels just inside it, a faint outline of the status bar in front of the
// head. The canvas holds colours already multiplied by their alpha (2D was drawn over transparent
// black). `target`: the canvas drawn (a menu's: menuCanvas).
void drawCanvas(const glm::mat4&         mvp,
                const glm::vec4&         uvRect = wholeCanvas,
                const glm::vec4&         mask   = noMask,
                const gfx::RenderTarget& target = canvas)
{
    if (!target.tex)
    {
        return;
    }

    za::Vector<gfx::Vertex>& vertices = panelScratch.vertices;
    vertices.clear();

    const glm::vec2 uv0{uvRect.x, uvRect.y};
    const glm::vec2 uv1{uvRect.z, uvRect.w};
    const auto      rect = [&](float x0, float y0, float x1, float y1)
    {
        if (x1 <= x0 || y1 <= y0)
        {
            return;
        }
        for (const glm::vec2 c : {glm::vec2{x0, y0}, {x1, y0}, {x1, y1}, {x0, y0}, {x1, y1}, {x0, y1}})
        {
            vertices.pushBack({{c.x, c.y, 0.f}, glm::mix(uv0, uv1, c)});
        }
    };

    if (mask.z <= mask.x)
    {
        rect(0.f, 0.f, 1.f, 1.f);
    }
    else
    {
        // The quad around the mask's hole (in the quad's coordinates), a texel wider all round.
        const glm::vec2 m0    = (glm::vec2{mask.x, mask.y} - uv0) / (uv1 - uv0);
        const glm::vec2 m1    = (glm::vec2{mask.z, mask.w} - uv0) / (uv1 - uv0);
        const glm::vec2 texel = glm::abs(1.f / (glm::vec2{target.width, target.height} * (uv1 - uv0)));
        const glm::vec2 lo    = glm::clamp(glm::min(m0, m1) - texel, 0.f, 1.f);
        const glm::vec2 hi    = glm::clamp(glm::max(m0, m1) + texel, 0.f, 1.f);
        rect(0.f, 0.f, 1.f, lo.y);
        rect(0.f, hi.y, 1.f, 1.f);
        rect(0.f, lo.y, lo.x, hi.y);
        rect(hi.x, lo.y, 1.f, hi.y);
    }

    gfx::draw(vertices,
              mvp,
              {.shade = gfx::Shade::Texture, .blend = gfx::Blend::Premultiplied, .depthTest = false, .depthWrite = false},
              target.tex);
}

[[nodiscard]] bool panelVisible()
{
    return key_dest != key_game || con_forcedup || scr_drawloading || cl.intermission;
}

// The quad's model matrix: corner (0, 0) at `origin`, spanning `xAxis` and `yAxis`.
[[nodiscard]] glm::mat4 quad(const glm::vec3& origin, const glm::vec3& xAxis, const glm::vec3& yAxis)
{
    glm::mat4 model{1.f};
    model[0] = glm::vec4{xAxis, 0.f};
    model[1] = glm::vec4{yAxis, 0.f};
    model[2] = glm::vec4{0.f};
    model[3] = glm::vec4{origin, 1.f};
    return model;
}

// The canvas on a panel vr_menu_distance in front of the head, the way `angles` look, `height`
// units high (as wide as `target`'s shape): its corner (0, 0) and the axes spanning it.
void facingQuad(const glm::vec3&         head,
                const glm::vec3&         angles,
                float                    height,
                glm::vec3&               corner,
                glm::vec3&               xAxis,
                glm::vec3&               yAxis,
                const gfx::RenderTarget& target = canvas)
{
    glm::vec3 fwd, right, up;
    hands::angleVectors(angles, fwd, right, up);

    const float     width  = height * static_cast<float>(target.width) /
                             static_cast<float>(target.height > 0 ? target.height : 1);
    const glm::vec3 centre = head + fwd * vr_menu_distance.value;
    corner                 = centre - right * (width * 0.5f) - up * (height * 0.5f);
    xAxis                  = right * width;
    yAxis                  = up * height;
}

// The canvas on that panel (`mask` as drawCanvas's): the menus' and the in-game HUD's.
void drawFacing(const hands::State& s, const glm::vec3& angles, float height, const glm::vec4& mask = noMask)
{
    glm::vec3 corner, xAxis, yAxis;
    facingQuad(s.head, angles, height, corner, xAxis, yAxis);
    drawCanvas(gfx::sceneViewProjection() * quad(corner, xAxis, yAxis), wholeCanvas, mask);
}

// The panel's height: 200 of the menu's pixels at vr_menu_scale units each, or with the VR menu
// style, as many as fill the canvas's height.
[[nodiscard]] float panelHeight()
{
    const float styled = menuui::panelHeight();
    return styled > 0.f ? styled : 200.f * vr_menu_scale.value;
}

// The canvas shown for the game itself, not a menu: the end of level's stats, the episode's end text, the loading plaque,
// the console. Then the first panel is in front of the head wherever a hand or New Panel left the menu's (kept for the
// menu's next opening): left in the play space, it could be anywhere round the player at the intermission's camera
// (his note e1m1_2026-11-30_17-19-44: no completion screen in front of him; the death menu's VR_MenuPanelInFront).
[[nodiscard]] bool shownForGame()
{
    return key_dest != key_menu;
}

// The end of a level's stats and an episode's end text (the intermission, shown for the game): the first panel this
// many times its size (vr_intermission_panel_scale; his note e1m2_2026-12-02_17-21-55: "a bit too small. It should be
// twice as big in VR"), grown about its middle. 1 otherwise.
[[nodiscard]] float intermissionScale(int instance)
{
    return instance == 0 && cl.intermission && shownForGame() ? za::clamp(vr_intermission_panel_scale.value, 0.5f, 6.f) : 1.f;
}

// Panel `instance`'s quad: where a hand put it, else in front of the head.
void menuPanelQuad(const hands::State& s, int instance, glm::vec3& corner, glm::vec3& xAxis, glm::vec3& yAxis)
{
    const float          height    = panelHeight() * intermissionScale(instance);
    const MenuPlacement& placement = menuPanels[instance].placement;
    const gfx::RenderTarget& target = menuCanvas(instance).tex ? menuCanvas(instance) : canvas; // (its shape: the canvas's)
    if (!placement.placed || (instance == 0 && shownForGame()))
    {
        facingQuad(s.head, {0.f, menuPanels[instance].yawOffset + hands::playSpaceYaw(), 0.f}, height, corner, xAxis, yAxis, target);
        return;
    }
    const float     turn   = hands::playSpaceYaw();
    const float     width  = height * static_cast<float>(target.width) /
                             static_cast<float>(target.height > 0 ? target.height : 1);
    const glm::vec3 right  = hands::rotateYaw(placement.right, turn);
    const glm::vec3 up     = hands::rotateYaw(placement.up, turn);
    const glm::vec3 centre = s.playerOrigin + hands::rotateYaw(placement.offset, turn);
    corner                 = centre - right * (width * 0.5f) - up * (height * 0.5f);
    xAxis                  = right * width;
    yAxis                  = up * height;
}

// The status bar's rectangle in the canvas (u0, v0, u1, v1; v up), and how many of its 48
// rows are drawn. Empty without a status bar for a hand (handSbar).
struct SbarRect
{
    glm::vec4 uv{0.f};
    float     rows{0.f};
};

[[nodiscard]] SbarRect sbarRect()
{
    // As SCR_CalcRefdef's sb_lines, which is also 0 for a translucent status bar (it is drawn
    // all the same, only not given its own screen lines).
    SbarRect r;
    if (!handSbar() || cl.intermission || scr_viewsize.value >= 120.f)
    {
        return r;
    }
    r.rows = scr_viewsize.value >= 110.f ? 24.f : 48.f;

    // Placed as the canvas's classic status bar was (SCR_DrawSbar).
    drawtransform_t  t;
    const hudstyle_t style = hudstyle;
    hudstyle               = HUD_CLASSIC;
    Draw_GetCanvasTransform(CANVAS_SBAR, &t);
    hudstyle = style;

    const auto toUv = [](float ndc) { return (ndc + 1.f) * 0.5f; };
    r.uv            = {toUv(t.offset[0]),
                       toUv(48.f * t.scale[1] + t.offset[1]),
                       toUv(320.f * t.scale[0] + t.offset[0]),
                       toUv((48.f - r.rows) * t.scale[1] + t.offset[1])};
    return r;
}

// The status bar on a hand, placed as the old engine's VR_DrawSbar: model space is the status
// bar's pixels (x right, y down), scaled by vr_hud_scale.
void drawSbar(const hands::State& s, const SbarRect& r)
{
    const float scale = vr_hud_scale.value;
    glm::mat4   m{1.f};

    if (static_cast<int>(vr_sbar_mode.value) == 0) // main hand
    {
        const glm::vec3& rot = s.rot[HAND_MAIN];
        glm::vec3        fwd, right, up;
        hands::angleVectors(rot, fwd, right, up);

        m = glm::translate(m, s.pos[HAND_MAIN] - right * 5.f);
        m = glm::rotate(m, glm::radians(rot.y - 90.f), glm::vec3{0.f, 0.f, 1.f});
        m = glm::rotate(m, glm::radians(90.f + 45.f + rot.x), glm::vec3{-1.f, 0.f, 0.f});
        m = glm::translate(m, glm::vec3{-(320.f * scale / 2.f), 0.f, 10.f});
    }
    else // off hand
    {
        glm::vec3 fwd, right, up;
        hands::angleVectors(s.rot[HAND_OFF], fwd, right, up);

        glm::quat q = glm::quatLookAt(fwd, up);
        q           = glm::rotate(q, vr_sbar_offset_pitch.value, glm::vec3{1.f, 0.f, 0.f});
        q           = glm::rotate(q, vr_sbar_offset_yaw.value, glm::vec3{0.f, 1.f, 0.f});
        q           = glm::rotate(q, vr_sbar_offset_roll.value, glm::vec3{0.f, 0.f, 1.f});

        m = glm::translate(m, s.pos[HAND_OFF]);
        m = m * glm::mat4_cast(glm::normalize(q));
        m = glm::translate(m, glm::vec3{vr_sbar_offset_x.value, vr_sbar_offset_y.value, vr_sbar_offset_z.value});
    }
    m = glm::scale(m, glm::vec3{scale});

    // Rows 48 - rows .. 48 of the status bar are drawn; the quad's v goes up the canvas.
    const glm::vec3 origin = m * glm::vec4{0.f, 48.f, 0.f, 1.f};
    const glm::vec3 xAxis  = m * glm::vec4{320.f, 0.f, 0.f, 0.f};
    const glm::vec3 yAxis  = m * glm::vec4{0.f, -r.rows, 0.f, 0.f};
    drawCanvas(gfx::sceneViewProjection() * quad(origin, xAxis, yAxis), r.uv);
}

// Everything else of the in-game 2D layer, on a panel following the head.
void drawHud(const hands::State& s, const glm::vec4& mask)
{
    const glm::vec2 head{s.headAngles.x, s.headAngles.y};
    const float     dt = static_cast<float>(CLAMP(0.0, realtime - hudAnglesTime, 0.1));
    hudAnglesTime      = realtime;

    if (!hudAnglesValid)
    {
        hudAngles      = head;
        hudAnglesValid = true;
    }
    else
    {
        // (vr_view_text_smooth: as the view messages; 0.1 s fixed before 2026-10-23.)
        const float tau = za::max(vr_view_text_smooth.value, 0.f);
        const float t   = tau > 0.f ? 1.f - za::exp(-dt / tau) : 1.f;
        hudAngles.x += (head.x - hudAngles.x) * t;
        hudAngles.y += za::remainder(head.y - hudAngles.y, 360.f) * t;
    }

    drawFacing(s, {hudAngles.x, hudAngles.y, 0.f}, 200.f * vr_menu_scale.value, mask);
}

// The centre print in the headset (vr_center_panel): the flat visor's own centre popup (visor::renderHeadsetCenter: its
// glass face, bevelled frame and glows, its contents in the gadget font, its scanlines, fade and pop in, drawn by the
// flat visor's code into a texture) as a panel of the HUD's own place and size (a visor pixel is vr_center_panel_scale
// menu pixels, vr_menu_scale units), its text at the height Quake's flat screen puts it, following the head as the HUD.
struct CenterPanel
{
    int claimed{-100}; // the frame it was last given (the game's centre print or a view message)
    int draws{0};      // the quads drawn
};
// seat-shared: the headset's centre-print panel (the headset is seat 1's; per-seat panels: phase 7)
CenterPanel centerPanel;

[[nodiscard]] bool centerPanelOn()
{
    return vr_center_panel.value != 0.f && vrActive();
}

void drawCenterPanel(const hands::State& s)
{
    const visor::HeadsetCenter look = visor::headsetCenter();
    if (!centerPanelOn() || !look.shown || look.size.x <= 0.f || look.size.y <= 0.f)
    {
        return;
    }
    const float menuUnit = vr_menu_scale.value;
    const float unit   = menuUnit * za::clamp(vr_center_panel_scale.value, 0.25f, 8.f); // (grown about its top middle)
    const float height = 200.f * menuUnit;
    glm::vec3   corner, xAxis, yAxis;
    glm::vec3   head = s.head, facing{hudAngles.x, hudAngles.y, 0.f};
    deathview::place(s, head, facing); // (dead, the view in the body's head: in front of it, not where you stood)
    facingQuad(head, facing, height, corner, xAxis, yAxis);
    const glm::vec3 right = glm::normalize(xAxis), up = glm::normalize(yAxis);
    const glm::vec3 middle = corner + xAxis * 0.5f + yAxis * 0.5f;
    // Quake's centre print: its first line at 70 of the screen's 200 rows (48 with more than 4 lines), a margin above it.
    const glm::vec2   text        = look.contentsSize;
    const float       top         = (text.y > 4.f * 10.f + 12.f ? 48.f : 70.f) - 5.f;
    const glm::vec3   textTopLeft = middle - right * (text.x * 0.5f * unit) + up * ((100.f - top) * menuUnit);
    const glm::vec3   topLeft     = textTopLeft - right * (look.contentsAt.x * unit) + up * (look.contentsAt.y * unit);
    const glm::vec3   w = right * (look.size.x * unit), h = up * (look.size.y * unit);
    const glm::vec3   lowLeft = topLeft - h;
    const glm::vec4   tint{1.f}; // (its fades are in it: the composite's)
    const gfx::Vertex v[4]    = {{lowLeft, {0.f, 0.f}, tint},
                                 {lowLeft + w, {1.f, 0.f}, tint},
                                 {lowLeft + w + h, {1.f, 1.f}, tint},
                                 {lowLeft + h, {0.f, 1.f}, tint}};
    const gfx::Vertex tris[6] = {v[0], v[1], v[2], v[0], v[2], v[3]};
    gfx::draw(tris,
              gfx::sceneViewProjection(),
              {.shade = gfx::Shade::Texture, .blend = gfx::Blend::Premultiplied, .depthTest = false, .depthWrite = false},
              look.texture);
    centerPanel.draws++;
}

// The canvas's size in pixels. In the eyes with vr_menu_resolution, that many of its pixels to each of the eye image's
// across the panel seen head-on (the menu panel's height or the HUD panel's, the larger: one size for both, made once),
// mipmapped (trilinear, anisotropic): drawn smaller than it is, the text keeps whole edges instead of being stretched
// and smoothed over the eye's pixels (NOTES.md vrstart_2026-10-09_10-42-28: the menu looked blurry). Its shape is the
// window's: the 2D pass lays out on the window's virtual screen (vid.guiwidth x vid.guiheight). Else (0, or the
// runtime's own panel before a map) the window's size, as before.
[[nodiscard]] glm::ivec2 canvasPixels()
{
    const glm::ivec2 window{vid.width, vid.height};
    const float      resolution = CLAMP(0.f, vr_menu_resolution.value, 3.f);
    if (resolution <= 0.f || !stereoThisFrame || eyePixelsPerTan <= 0.f || window.x <= 0 || window.y <= 0)
    {
        return window;
    }
    const float height = za::fmax(menuui::styledPanelHeight(), 200.f * vr_menu_scale.value * intermissionScale(0));
    const float pixels = resolution * eyePixelsPerTan * height / za::fmax(1.f, vr_menu_distance.value);

    // Whole steps of 64 rows (a slider dragged doesn't make it again each frame), at most 4096 across (about 50 MB with its mipmaps).
    constexpr float maxSide = 4096.f;
    const float     aspect  = static_cast<float>(window.x) / static_cast<float>(window.y);
    float           h       = za::fmin(za::ceil(za::fmax(pixels, 64.f) / 64.f) * 64.f, maxSide);
    h                       = za::fmin(h, za::floor(maxSide / aspect));
    return {static_cast<int>(za::lround(h * aspect)), static_cast<int>(h)};
}

// The canvas into the backend's panel image, when it has one; then the frame, which has no eyes (menus before a map,
// the console, loading), is finished at once with its panel, as the eyes' frames are after their images: not by the
// next frame's VR_BeginFrame, after the window's swap and the rest of the host frame.
void copyToRuntimePanel()
{
    Backend* be = backend();
    if (!be)
    {
        return;
    }
    const qvk_image image = be->acquirePanelImage(canvas.width, canvas.height);
    if (image.id)
    {
        gfx::copy(canvas, image);
        be->releasePanelImage();
    }
    if (be->frameActive())
    {
        be->endFrame(false);
    }
}

} // namespace

namespace qvr::panel
{

namespace
{

// vr_intermission_test (Debug > Tests): the player put in the level's exit (vr_goto_exit), then the end-of-level stats
// (the intermission's overlay, drawn into the canvas) checked shown in the headset: the canvas's panel drawn in the
// eyes, in front of the head. In flat, the overlay's conditions (gl_screen.c's SCR_UpdateScreen). `finale` (an
// episode's last level: e1m7): then jump pressed until the episode's end text (cl.intermission 2), checked the same.
// Its verdict line: "intermission_test: N passed, M failed".
constexpr const char* intermissionTestName = "intermission_test";
constexpr int intermissionTestSettle = 20; // frames of the intermission before the checks (the panel placed and drawn)
constexpr int intermissionTestGiveUp = 1200; // (the finale: the stats' 5 s before a press goes on)

struct IntermissionTest
{
    int  step{-1}; // 0: waiting for the intermission; 1: settling, then the checks; 2: pressing for the finale; -1: off
    int  stage{1}; // the intermission checked: 1 the end of level's stats, 2 the episode's end text
    bool finale{false};
    int  frames{0};
    int  settled{0};
    testkit::Tally tally;
};
IntermissionTest intermissionTest; // seat-shared (the headset's)

void intermissionTestEnd()
{
    intermissionTest.step = -1;
    intermissionTest.tally.verdict(intermissionTestName);
}

void intermissionTest_f()
{
    if (!qvr::svstatus::local().active || cls.state != ca_connected)
    {
        Con_Printf("%s: FAIL no game running (map e1m1 first)\n", intermissionTestName);
        intermissionTest = IntermissionTest{};
        intermissionTestEnd();
        return;
    }
    intermissionTest      = IntermissionTest{};
    intermissionTest.step = 0;
    bool unplaced         = false;
    bool walk             = false;
    for (int i = 1; i < Cmd_Argc(); i++)
    {
        unplaced                = unplaced || !q_strcasecmp(Cmd_Argv(i), "unplaced");
        walk                    = walk || !q_strcasecmp(Cmd_Argv(i), "walk");
        intermissionTest.finale = intermissionTest.finale || !q_strcasecmp(Cmd_Argv(i), "finale");
    }
    const hands::State& s           = hands::current();
    const bool          placeBehind = VR_IsActive() && s.valid && !unplaced;
    if (placeBehind)
    {
        // The menu's panel left behind the player (a hand moved it, or New Panel kept it, before the menu closed): his
        // note's case. Kept in the play space as placeInstance keeps it.
        glm::vec3 fwd, right, up;
        hands::angleVectors({0.f, s.headAngles.y, 0.f}, fwd, right, up);
        const float turn        = hands::playSpaceYaw();
        menuPanels[0].placement = {true,
                                   hands::rotateYaw(s.head - fwd * vr_menu_distance.value - s.playerOrigin, -turn),
                                   hands::rotateYaw(right, -turn),
                                   hands::rotateYaw(up, -turn)};
    }
    Cbuf_AddText(walk ? "+forward\n" : "vr_goto_exit\n");
    Con_Printf("%s: started (%s%s%s)\n",
               intermissionTestName,
               VR_IsActive() ? "headset" : "flat",
               placeBehind ? ", the menu's panel left behind the player" : "",
               walk ? ", walking ahead into the exit" : "");
}

void intermissionTestFrame()
{
    IntermissionTest& t = intermissionTest;
    if (t.step < 0)
    {
        return;
    }
    if (++t.frames > intermissionTestGiveUp)
    {
        t.tally.check(false, intermissionTestName, va("step %d: timed out (intermission %d)", t.step, cl.intermission));
        intermissionTestEnd();
        return;
    }
    if (t.step == 0)
    {
        if (cl.intermission)
        {
            Cbuf_AddText("-forward\n"); // (walk's)
            t.step = 1;
        }
        return;
    }
    if (t.step == 2)
    {
        if (cl.intermission == 2)
        {
            Cbuf_AddText("-jump\n");
            t.step    = 1;
            t.settled = 0;
            return;
        }
        Cbuf_AddText(t.frames % 8 < 4 ? "+jump\n" : "-jump\n"); // (a press: the stats' 5 s first)
        return;
    }
    if (++t.settled < intermissionTestSettle)
    {
        return;
    }
    testkit::Tally& tally = t.tally;
    const char*     name  = intermissionTestName;
    tally.check(cl.intermission == t.stage,
                name,
                va("%s (cl.intermission %d)",
                   t.stage == 1 ? "the end of level's stats" : "the episode's end text",
                   cl.intermission));
    tally.check(key_dest == key_game, name, va("the game's keys (key_dest %d): gl_screen.c draws the overlay", key_dest));
    tally.check(!scr_drawloading && !con_forcedup, name, "no loading plaque nor forced console over it");
    if (VR_IsActive())
    {
        const hands::State& s = hands::current();
        tally.check(panelVisible(), name, "the canvas shown as a panel (panelVisible)");
        tally.check(realtime - panelInEyesTime < 0.25,
                    name,
                    va("the panel drawn in the eyes (last %.2f s ago)", realtime - panelInEyesTime));
        glm::vec3 corner, xAxis, yAxis;
        menuPanelQuad(s, 0, corner, xAxis, yAxis);
        const glm::vec3 centre = corner + (xAxis + yAxis) * 0.5f;
        glm::vec3       fwd, right, up;
        hands::angleVectors(s.headAngles, fwd, right, up);
        const glm::vec3 to    = glm::normalize(centre - s.head);
        const float     angle = glm::degrees(za::acos(za::clamp(glm::dot(to, fwd), -1.f, 1.f)));
        Con_Printf(
            "%s: head %.0f %.0f %.0f angles %.1f %.1f, panel centre %.0f %.0f %.0f (%.1f deg off the view), "
            "yaw offset %.1f, play-space yaw %.1f\n",
            name,
            s.head.x,
            s.head.y,
            s.head.z,
            s.headAngles.x,
            s.headAngles.y,
            centre.x,
            centre.y,
            centre.z,
            angle,
            menuPanels[0].yawOffset,
            hands::playSpaceYaw());
        // (Its yaw: the panel stays level at the head's height, so a pitched head is off by its pitch.)
        const float yawOff = za::fabs(za::remainder(glm::degrees(za::atan2(to.y, to.x)) - s.headAngles.y, 360.f));
        tally.check(yawOff < 10.f, name, va("the panel in front of the head (%.1f degrees off its yaw)", yawOff));
        // vrmenu3 (his note e1m2_2026-12-02_17-21-55): vr_intermission_panel_scale times the HUD panel's height.
        const float hudHeight = 200.f * vr_menu_scale.value;
        const float want      = hudHeight * za::clamp(vr_intermission_panel_scale.value, 0.5f, 6.f);
        tally.check(za::fabs(glm::length(yAxis) - want) < 0.01f * want && glm::length(yAxis) > hudHeight * 1.01f,
                    name,
                    va("the panel %.1f units high, vr_intermission_panel_scale %.2f times the HUD's %.1f",
                       glm::length(yAxis),
                       vr_intermission_panel_scale.value,
                       hudHeight));
        if (t.stage == 2)
        {
            tally.check(!VR_CenterPrintOnWrist(), name, "the episode's end text on the panel, not in the wrist's hologram");
        }
    }
    else
    {
        tally.check(!VR_LoadingPlaque(), name, "flat: no level change waiting (the overlay drawn in the window)");
    }
    if (t.finale && t.stage == 1)
    {
        t.stage = 2;
        t.step  = 2;
        return;
    }
    intermissionTestEnd();
}

} // namespace

void init()
{
    Cmd_AddCommand("vr_intermission_test", intermissionTest_f);
}

void setStereoThisFrame(bool stereo)
{
    stereoThisFrame = stereo;
}

void noteEyeImage(float pixelsPerTan)
{
    eyePixelsPerTan = pixelsPerTan;
}

void drawInEye(const hands::State& s, bool headText)
{
    QVR_GPU_PROFILE("hud panel");
    const bool visible = panelVisible();
    if (visible && !panelWasVisible)
    {
        for (MenuPanel& p : menuPanels) // (opened again: in front of the head, unless a hand or New Panel placed it)
        {
            if (!p.placement.placed)
            {
                p.yawOffset = s.headAngles.y - hands::playSpaceYaw();
            }
        }
    }
    const bool forGame = visible && shownForGame();
    if (forGame && !panelWasForGame && menuPanels[0].placement.placed)
    {
        menuPanels[0].yawOffset = s.headAngles.y - hands::playSpaceYaw(); // (in front of the head, not where it was put)
    }
    panelWasVisible = visible;
    panelWasForGame = forGame;

    if (!canvas.tex)
    {
        return;
    }

    if (!visible)
    {
        // In game: the status bar on a hand (unless the wrist gadget shows the HUD: its screen is
        // drawn in the scene, gadget::drawScreen), the rest in front of the head.
        const SbarRect sbar = sbarRect();
        // (Not in the Immersive death view: the hands are where you stand, far from the view: vr_deathview.cpp.)
        if (!gadget::active() && sbar.rows > 0.f && !deathview::immersive() && !deathview::lookingOn())
        {
            drawSbar(s, sbar);
        }
        if (headText)
        {
            drawHud(s, sbar.rows > 0.f ? sbar.uv : noMask);
            drawCenterPanel(s);
        }
        toolgun::panel::drawInEye(s); // (the toolgun's panel over the gun, and the laser at it: open in the game)
        arenacards::drawInEye(s);     // (the Survival Arena's perk cards in front of you, and the lasers at them)
        weaponwheel::drawInEye(s);    // (the weapon wheel round the hand that holds its button)
        waveeditor::drawInEye(s);     // (the Arena Wave Editor's panel in front of you, and the lasers at it)
        worldui::drawInEye(s);        // (the laser at a map's menu panel)
        return;
    }
    hudAnglesValid = false;

    // Each menu's panel (the others' while open, drawn this frame: VR_End2D), the farthest first (they overlap where
    // moved so).
    int   order[menu::instanceCount];
    float distance[menu::instanceCount];
    int   count = 0;
    for (int i = 0; i < menu::instanceCount; i++)
    {
        glm::vec3 corner, xAxis, yAxis;
        if (i > 0 && (!menu::instanceOpen(i) || !menuPanels[i].own.tex))
        {
            continue;
        }
        menuPanelQuad(s, i, corner, xAxis, yAxis);
        distance[i] = glm::distance(s.head, corner + (xAxis + yAxis) * 0.5f);
        int at      = count++;
        for (; at > 0 && distance[order[at - 1]] < distance[i]; at--)
        {
            order[at] = order[at - 1];
        }
        order[at] = i;
    }
    for (int k = 0; k < count; k++)
    {
        glm::vec3 corner, xAxis, yAxis;
        menuPanelQuad(s, order[k], corner, xAxis, yAxis);
        drawCanvas(gfx::sceneViewProjection() * quad(corner, xAxis, yAxis), wholeCanvas, noMask, menuCanvas(order[k]));
    }
    panelInEyesTime = realtime;
    vkeyboard::drawInEye(s); // the floating keyboard under the menu's panel
    menuui::drawInEye(s);    // the laser pointer, over the panel
}

bool menuQuad(const hands::State& s, glm::vec3& corner, glm::vec3& xAxis, glm::vec3& yAxis)
{
    return menuQuad(s, menu::currentInstance(), corner, xAxis, yAxis);
}

bool menuQuad(const hands::State& s, int instance, glm::vec3& corner, glm::vec3& xAxis, glm::vec3& yAxis)
{
    // Shown in the eyes (not on the runtime's own panel, without a world), and placed.
    if (instance < 0 || instance >= menu::instanceCount || (instance > 0 && !menu::instanceOpen(instance)) ||
        !menuCanvas(instance).tex || !panelWasVisible || !panelVisible() || realtime - panelInEyesTime > 0.25)
    {
        return false;
    }
    menuPanelQuad(s, instance, corner, xAxis, yAxis);
    return true;
}

bool menusInEyes()
{
    return stereoThisFrame && panelVisible();
}

namespace
{

void placeInstance(const hands::State& s, int instance, const glm::vec3& centre, const glm::vec3& right, const glm::vec3& up)
{
    const float turn               = hands::playSpaceYaw();
    menuPanels[instance].placement = {true,
                                      hands::rotateYaw(centre - s.playerOrigin, -turn),
                                      hands::rotateYaw(right, -turn),
                                      hands::rotateYaw(up, -turn)};
}

// A panel's middle and unit axes (right, up; facing: away from the viewer).
struct PanelFrame
{
    glm::vec3 centre, right, up, facing;
};

[[nodiscard]] PanelFrame panelFrame(const hands::State& s, int instance)
{
    glm::vec3 corner, xAxis, yAxis;
    menuPanelQuad(s, instance, corner, xAxis, yAxis);
    PanelFrame f{corner + (xAxis + yAxis) * 0.5f, glm::normalize(xAxis), glm::normalize(yAxis), glm::vec3{0.f}};
    f.facing = glm::normalize(glm::cross(f.up, f.right));
    return f;
}

} // namespace

void openMenuPanel(int instance)
{
    if (instance <= 0 || instance >= menu::instanceCount)
    {
        return;
    }
    const hands::State& s = hands::current();
    MenuPanel&          p = menuPanels[instance];
    p.yawOffset           = menuPanels[0].yawOffset;
    p.placement           = menuPanels[0].placement;
    // Its own canvas, the first's size, before the first draw (its quad's shape).
    if (canvas.tex)
    {
        if (!p.own.ensure(canvas.width, canvas.height, gfx::RenderTargetFormat{.mipmaps = canvas.levels > 1}, "panel canvas"))
        {
            Con_Warning("VR: could not allocate a menu panel's canvas\n");
        }
    }

    // The first panel kept where it is now (else it follows the head about, and they would not stay side by side).
    const PanelFrame first = panelFrame(s, 0);
    placeInstance(s, 0, first.centre, first.right, first.up);

    if (p.remembered && vr_menu_panel_remember.value)
    {
        const auto from = [&first](const glm::vec3& v)
        { return first.right * v.x + first.up * v.y + first.facing * v.z; };
        placeInstance(s, instance, first.centre + from(p.centre), glm::normalize(from(p.right)), glm::normalize(from(p.up)));
        return;
    }

    // Beside the first: the second right of it, the third left, turned round the head so that their edges meet (as far
    // from the head, facing it).
    glm::vec3 corner, xAxis, yAxis;
    menuPanelQuad(s, 0, corner, xAxis, yAxis);
    glm::vec3 away        = first.centre - s.head;
    away.z                = 0.f;
    const float     reach = za::fmax(1.f, glm::length(away));
    const float     turn  = glm::degrees(2.f * za::atan2(glm::length(xAxis) * 0.5f * 1.04f, reach)) *
                            (instance == 1 ? -1.f : 1.f);
    const glm::vec3 pivot{s.head.x, s.head.y, first.centre.z};
    Con_DPrintf("menu panel %d beside the first: turned %.1f degrees round the head (%.0f units away, %.0f wide)\n",
                instance + 1,
                turn,
                reach,
                glm::length(xAxis));
    placeInstance(s,
                  instance,
                  pivot + hands::rotateYaw(first.centre - pivot, turn),
                  hands::rotateYaw(first.right, turn),
                  hands::rotateYaw(first.up, turn));
}

void closeMenuPanel(int instance)
{
    if (instance <= 0 || instance >= menu::instanceCount)
    {
        return;
    }
    MenuPanel&          p = menuPanels[instance];
    const hands::State& s = hands::current();
    if (s.valid && p.own.tex)
    {
        const PanelFrame first = panelFrame(s, 0);
        const PanelFrame f     = panelFrame(s, instance);
        const auto       to    = [&first](const glm::vec3& v)
        { return glm::vec3{glm::dot(v, first.right), glm::dot(v, first.up), glm::dot(v, first.facing)}; };
        p.remembered = true;
        p.centre     = to(f.centre - first.centre);
        p.right      = to(f.right);
        p.up         = to(f.up);
    }
    p.own.destroy();
}

void placeMenu(const hands::State& s, const glm::vec3& centre, const glm::vec3& right, const glm::vec3& up)
{
    placeInstance(s, menu::currentInstance(), centre, right, up);
}

void unplaceMenu()
{
    curPanel().placement.placed = false;
    curPanel().remembered       = false;
}

bool menuPlaced()
{
    return curPanel().placement.placed;
}

bool statusBarOnHand()
{
    return handSbar();
}

} // namespace qvr::panel

// While drawing into the canvas, alpha blending must also build up the alpha channel as
// "covered so far" (ONE, ONE_MINUS_SRC_ALPHA): with the colour's blend applied to alpha too, a
// translucent pixel would store alpha squared, and the canvas would let too much through
// where it is composited (in the eyes, on the runtime's panel).
extern "C" int VR_CanvasBlend()
{
    return drawingToCanvas || VR_WaterUiMaskOn(); // (QVK_BLEND_CANVAS)
}

extern "C" void VR_Begin2D()
{
    panel::intermissionTestFrame(); // (each frame, flat too; the eyes, if any, drawn)

    // With VR active the 2D layer always goes to the canvas: into the eyes when they were
    // rendered, else onto the runtime's panel (menus before a map, the console, loading).
    drawingToCanvas = stereoThisFrame || vrActive();
    if (!drawingToCanvas)
    {
        return;
    }

    savedCrosshair  = crosshair.value;
    crosshair.value = 0.f;

    const glm::ivec2 size = canvasPixels();
    const bool       own  = size.x != vid.width || size.y != vid.height;
    // (Without eyes the runtime's panel shows it in this frame, else the next frame's eyes do.)
    gfx::beginCanvas(canvas, size.x, size.y, own, -CLAMP(0.f, vr_menu_sharpen.value, 1.f), stereoThisFrame ? QVK_WINDOW : QVK_BEFORE);
}

extern "C" int VR_CanvasPixels(int* width, int* height)
{
    if (!drawingToCanvas || !drawTarget->tex)
    {
        return 0;
    }
    *width  = drawTarget->width;
    *height = drawTarget->height;
    return 1;
}

namespace
{

// The menus of the panels after the first, each into its own canvas (as the first's size), after the 2D pass: shown in
// the eyes next frame, as the canvas (drawInEye).
void renderMenuPanels()
{
    if (!stereoThisFrame || !panelVisible() || key_dest != key_menu || menu::openInstances() < 2)
    {
        return;
    }
    QVR_GPU_PROFILE("menu panels");
    for (int i = 1; i < menu::instanceCount; i++)
    {
        if (menu::instanceOpen(i))
        {
            panel::drawIntoCanvas(menuPanels[i].own, canvas.width, canvas.height, canvas.levels > 1, [i] {
                menu::drawInstance(i);
            });
        }
    }
    M_RefreshBounds(); // (the focused menu's again: its mouse and lists)
}

} // namespace

namespace qvr::panel
{

void drawIntoCanvas(gfx::RenderTarget& target, int width, int height, bool mipmaps, za::FunctionRef<void()> draw)
{
    const gfx::RenderTarget* const was        = drawTarget;
    const bool                     wasDrawing = drawingToCanvas;
    drawingToCanvas                           = true;
    drawTarget                                = &target;
    gfx::beginCanvas(target, width, height, mipmaps, -CLAMP(0.f, vr_menu_sharpen.value, 1.f));
    Draw_Set2D();
    draw();
    Draw_ResetClipping();    // (and flushed)
    drawingToCanvas = false; // (before: endCanvas puts the usual blend back)
    drawTarget      = was;
    gfx::endCanvas();
    drawingToCanvas = wasDrawing;
}

void centerShow(const char* text, float alpha)
{
    if (!centerPanelOn() || !text || !text[0])
    {
        return;
    }
    visor::claimCenter(text, alpha);
    centerPanel.claimed = host_framecount;
}

void centerStatus()
{
    const CenterPanel&       c     = centerPanel;
    const gadget::VisorImage image = gadget::visorImage(gadget::VisorCenter);
    Con_Printf("center panel: %s, claimed %d (frame %d), image %.0fx%.0f %s, %d draws\n",
               centerPanelOn() ? "on" : "off",
               c.claimed,
               host_framecount,
               image.size.x,
               image.size.y,
               image.shown ? "shown" : "not shown",
               c.draws);
    visor::headsetCenterStatus();
}

} // namespace qvr::panel

// SCR_CheckDrawCenterString: the game's centre print for the headset's panel (not on the wrist, not the intermission's,
// nor the options menu's preview, which draws on the canvas).
extern "C" int VR_CenterPrintInView(const char* text, float alpha)
{
    if (!text || cl.intermission || !centerPanelOn())
    {
        return 0;
    }
    qvr::panel::centerShow(text, alpha);
    return 1;
}

extern "C" int VR_SbarInCanvas()
{
    if (!drawingToCanvas)
    {
        return 1;
    }
    windowHudPending = true;
    return handSbar() ? 2 : 0;
}

// Flatscreen play's panels over the window, the current seat's: the toolgun's panel and the holster menu, each with its
// cursor (one seat: from VR_End2D; seats in tiles: each seat's pass, in its tile: gl_screen.c's SCR_DrawSeatHud).
extern "C" void VR_FlatSeatPanels(void)
{
    toolgun::panel::drawFlat(); // (the toolgun's panel, its cursor on it)
    flatholster::draw();        // (the holster menu, its cursor on it: vr_flatholster.cpp)
    weaponwheel::drawFlat();    // (the weapon wheel on 1 / 2 held, where that hand is: vr_weaponwheel.cpp)
}

extern "C" void VR_End2D(void (*windowHud)())
{
    if (!drawingToCanvas)
    {
        Draw_EndWindow();          // (the images below have passes of their own)
        text3d::renderScreens();   // world-board images also belong to the ordinary flat-screen view
        worldui::render();         // the maps' menu panels' images (vr_worldui.cpp)
        if (SCR_SeatsDrawn() <= 1) // (seats in tiles: each seat's in its pass, VR_VisorSeatPanels and VR_FlatSeatPanels)
        {
            visor::renderPanels(); // (flatscreen play's visor HUD: its panels' images, shown in the next frame's view)
        }
        vkeyboard::render(); // (the floating keyboard over the window's foot: a gamepad's, vr_keyboard_flat)
        Draw_BeginWindow();
        if (SCR_SeatsDrawn() <= 1)
        {
            VR_FlatSeatPanels(); // (the toolgun's panel, the holster menu, the weapon wheel)
        }
        vkeyboard::drawFlat();
        menuui::drawPadCursor(); // (a gamepad's cursor over the menus: vr_menuui.cpp, padflat; seat 1's full menu)
        highlights::drawFlash(); // (trailerflat: the sync mark's flash over the whole flat window, last)
        return;
    }
    drawingToCanvas = false;
    crosshair.value = savedCrosshair;

    // Back to the window, with the HUD and the 2D layer over the mirrored eye.
    gfx::endCanvas();
    if (!stereoThisFrame)
    {
        copyToRuntimePanel(); // (first: the image's release submits, and nothing may be in QVK_WINDOW yet)
    }
    renderMenuPanels();     // (the menu panels after the first, MULTI_MENU.md)
    vkeyboard::render();    // the floating keyboard's image, shown in the eyes next frame
    gadget::renderScreen(); // shown in the eyes next frame, as the canvas
    if (centerPanelOn())    // (the centre print's panel, likewise: while it is up or fading)
    {
        visor::renderHeadsetCenter();
    }
    toolgun::panel::render(); // (the toolgun's panel, likewise)
    worldui::render();        // (the maps' menu panels, likewise)
    arenacards::render();     // (the perk cards' panel, likewise)
    weaponwheel::render();    // (the weapon wheel's image, likewise)
    // The flat HUD over the window's view of the eyes (NOTES.md vrfiringrange_2026-09-30_11-20-33): the mirror's
    // (vr_window_hud_mirror, on) and the spectator camera's (vr_window_hud_spectator, off: a recording shows the
    // game as the headset does, with the wrist gadget).
    // window::update runs only when eyes are submitted. A desk player can
    // join or leave during a skipped frame, so use the current seat assignment.
    const int          desk = CL_SeatDesk();
    const window::View view = window::view();
    // (VR_NoWindow: no window is shown: neither its HUD nor the canvas over it, QUEST_OPTIMISATIONS.md 6o)
    const bool noWindow = stereoThisFrame && VR_NoWindow();
    // (mixedseats: over the desk seat's view, never the headset player's HUD: its own is drawn in its pass)
    const bool windowHudShown = !noWindow && !desk &&
                                (!stereoThisFrame || (view == window::View::Spectator ? vr_window_hud_spectator.value
                                                                                      : vr_window_hud_mirror.value) != 0.f);
    if (za::exchange(windowHudPending, false) && windowHud && windowHudShown)
    {
        windowHud();
    }

    // Not over the smoothed mirror or the spectator camera (vr_window.cpp), for recording: the window shows the HUD and
    // the menus as the headset does, in the world; the console still, while it is down.
    // (mixedseats: nor over the desk seat's view: the headset's menus and texts are the headset player's)
    const bool recording = stereoThisFrame && (view == window::View::Smoothed || view == window::View::Spectator);
    // Nor, in game, over an eye's raw view with vr_mirror_hide_hud_text: in game the canvas holds only the head-locked
    // text (centre prints, notify lines), which the mirrored eye leaves out too (vr_stereo.cpp).
    const bool headTextHidden = stereoThisFrame && view == window::View::Raw && vr_mirror_hide_hud_text.value != 0.f &&
                                !panelVisible();
    // (mixedseats phase 3: over the desk seat's view never the headset's console: the desk player's own is in his pass)
    const auto finishWindow = [&]
    {
        if (!noWindow)
        {
            Draw_BeginWindow(); // (open already after the window's HUD)
        }
        if (!noWindow && !desk && ((!recording && !headTextHidden) || key_dest == key_console || con_forcedup))
        {
            glm::mat4 toNdc{1.f};
            toNdc[0][0]         = 2.f;
            toNdc[1][1]         = 2.f;
            toNdc[3]            = glm::vec4{-1.f, -1.f, 0.f, 1.f};
            const SbarRect sbar = sbarRect(); // the hand's status bar: the window has its own HUD
            drawCanvas(toNdc, wholeCanvas, sbar.rows > 0.f ? sbar.uv : noMask);
        }

        if (stereoThisFrame && !noWindow)
        {
            highlights::drawFlash(); // the sync mark's flash, over everything the window shows (never the headset)
        }
    };
    if (desk)
    {
        const seat::Scope owner(desk);
        finishWindow();
    }
    else
        finishWindow();
    stereoThisFrame = false;
}
