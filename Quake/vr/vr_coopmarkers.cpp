// vr_coopmarkers.cpp -- the other players' markers (vr_coopmarkers.hpp).

#include "vr_coopmarkers.hpp"
#include "q_types.h"
#include "client_seat.h"

#include "q_stdinc.h" /* (the C library its included pieces call) */
#include "cvar.h"     // (its .inc files)
#include "input.h"    // (its .inc files)
#include "net.h"      // (its .inc files)
#include "progs.h"    // (its .inc files)
#include "q_limits.h"
#include "common.h"
#include "mathlib.h"
#include "protocol.h"
#include "cmd.h"
#include "server.h"
#include "console.h"
#include "vid.h"
#include "screen.h"
#include "draw.h"
#include "render.h"
#include "client.h"
#include "world.h"
#include "gl_texmgr.h"
#include "glquake.h"
#include "host.h"
#include "vr_api_core.h"
#include "vr_api_host.h"
#include "vr_api_proto.h"
#include "vr_api_client.h"
#include "cvars/vr_cvars_misc_c.hpp"
#include "cvars/vr_cvars_player.hpp"
#include "vr_flatplay.hpp"
#include "vr_hands.hpp"
#include "vr_color.hpp"
#include "vr_playercolour.hpp"
#include "vr_hue.hpp"
#include "vr_mpavatar.hpp"
#include "vr_playerscheme.hpp"
#include "vr_progs.hpp"
#include "vr_seat.hpp"
#include "vr_protocol.hpp"
#include "vr_testkit.hpp"
#include "vr_text3d.hpp"
#include "tunables/vr_tunables_misc_c.hpp"
#include "vr_units.hpp"

#include "Zancle/Base/Memset.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strlen.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Asin.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Floor.hpp"
#include "Zancle/Math/Lround.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/Math/Tan.hpp"

#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>

using namespace qvr;

namespace
{

enum class Kind : int
{
    Seen   = 0, // in view and in sight: the marker over him
    Hidden = 1, // in the view's field behind a wall: the marker dimmed (vr_coop_markers_hidden 1)
    Edge   = 2  // out of view (or behind a wall with vr_coop_markers_hidden 0): an arrow at the edge toward him
};
const char* const kindNames[3] = {"seen", "hidden", "edge"};

// A view: its eye, its frame and its field (the tangents of its half widths).
struct View
{
    glm::vec3 org{0.f};
    glm::vec3 fwd{1.f, 0.f, 0.f};
    glm::vec3 right{0.f, -1.f, 0.f};
    glm::vec3 up{0.f, 0.f, 1.f};
    float     tanX{1.f};
    float     tanY{1.f};
};

struct Marker
{
    int       slot{0};
    glm::vec3 at{0.f}; // the marker's foot, over his head (world)
    glm::vec3 rgb{1.f};
    float     dist{0.f};    // from the eye to his origin, units
    bool      clear{false}; // a line of sight to him (his eyes or his middle)
    Kind      kind{Kind::Edge};
    glm::vec2 ndc{0.f}; // Seen, Hidden: his marker's place in the view's field (-1..1, x right, y up); Edge: toward him (unit)
    int scheme{0}; // nameicons: his control scheme's icon by his name (vr_playerscheme.hpp; 0 none)
};

constexpr int    maxMarkers = MAX_SCOREBOARD;
constexpr float  overHead   = 40.f;   // the marker's foot over his origin (the player's box tops at 32)
constexpr float  eyeHeight  = 22.f;   // his eyes over his origin (the line of sight's first target)
constexpr double posFresh   = 0.75;   // a place the server sent is used this long (s of the server's clock)
constexpr float vrCharAngle = 0.019f; // in a headset: a character's height, as the tangent of its angle (about 1.1 deg)

// Each seat's markers as last drawn: the report's and the test's record.
struct Drawn
{
    int  frame{-1};
    int  count{0};
    View view;
    struct Entry
    {
        int       slot{0};
        Kind      kind{Kind::Edge};
        glm::vec2 screen{0.f}; // in its view: 0..1 from the top left (an edge arrow's on its border)
        float     dist{0.f};
        glm::vec3 rgb{1.f};
        int       scheme{0}; // (the icon drawn: 0 none)
    } entries[maxMarkers];
};
Drawn drawn[MAX_SPLITSEATS]; // seat-shared: by seat (each seat's entry written in its own pass)

double sentAt[MAX_SCOREBOARD]{}; // seat-shared: the server's (when each client was last sent the places)

// A server slot's player in the game: a client spawned, or a bot (no connection: in the game once made).
[[nodiscard]] bool inGame(const client_t& c)
{
    return c.active && c.edict && !c.edict->free && (c.spawned || !c.netconnection);
}

[[nodiscard]] bool coopmarkersEnabled()
{
    return vr_coop_markers.value != 0.f && cls.state == ca_connected && cls.signon == SIGNONS && cl.worldmodel &&
           cl.maxclients > 1 && cl.gametype != GAME_DEATHMATCH && !cl.intermission;
}

// A grey (or black) shirt's marker colour, by slot: a player whose hue never came (an older server's) still told apart.
const glm::vec3 slotColours[8]{{1.f, 0.45f, 0.4f},
                               {0.45f, 1.f, 0.45f},
                               {0.5f, 0.7f, 1.f},
                               {1.f, 0.95f, 0.4f},
                               {0.4f, 1.f, 1.f},
                               {1.f, 0.5f, 1.f},
                               {1.f, 0.7f, 0.35f},
                               {0.85f, 0.85f, 0.85f}};

// splitmenu2, fxhsl: his Player Effects colour (hue, saturation and lightness, sent with his place), bright and a
// little pale to read on any wall (playercolour::markerRgb); without it his shirt's colour, as bright as it goes (a
// dark one readable); a grey one his slot's (slotColours).
[[nodiscard]] glm::vec3 rgbOf(const int slot)
{
    if (playercolour::Colour c; playercolour::slotColour(slot, c))
    {
        return playercolour::markerRgb(c);
    }
    const int   index = (cl.scores[slot].colors & 0xf0) + 8; // (sbar.c's Sbar_ColorForMap)
    const byte* p     = reinterpret_cast<const byte*>(&d_8to24table[index]);
    glm::vec3   c{p[0] / 255.f, p[1] / 255.f, p[2] / 255.f};
    const float most = za::max(c.r, za::max(c.g, c.b));
    if (most < 0.08f || (za::abs(c.r - c.g) < 0.06f && za::abs(c.g - c.b) < 0.06f))
    {
        return slotColours[slot & 7];
    }
    return glm::mix(c / most, glm::vec3{1.f}, 0.15f);
}

// The world's line of sight (hull 0) from a to b.
[[nodiscard]] bool lineClear(const glm::vec3& a, const glm::vec3& b)
{
    trace_t trace;
    ZA_MEMSET(&trace, 0, sizeof trace);
    trace.fraction = 1.f;
    vec3_t from{a.x, a.y, a.z};
    vec3_t to{b.x, b.y, b.z};
    SV_RecursiveHullCheck(cl.worldmodel->hulls, 0, 0.f, 1.f, from, to, &trace);
    return trace.fraction >= 1.f && !trace.allsolid;
}

// Where the marker goes in view `v` (the flat view's and the headset's alike).
void place(const View& v, Marker& m)
{
    const glm::vec3 d     = m.at - v.org;
    const float     depth = glm::dot(d, v.fwd), x = glm::dot(d, v.right), y = glm::dot(d, v.up);
    glm::vec2       n{0.f};
    bool            inField = false;
    if (depth > 1.f)
    {
        n       = glm::vec2{x / (depth * v.tanX), y / (depth * v.tanY)};
        inField = za::abs(n.x) <= 1.f && za::abs(n.y) <= 1.f;
    }
    if (inField && (m.clear || vr_coop_markers_hidden.value != 0.f))
    {
        m.kind = m.clear ? Kind::Seen : Kind::Hidden;
        m.ndc  = n;
        return;
    }
    m.kind        = Kind::Edge;
    glm::vec2 dir = depth > 1.f ? n : glm::vec2{x / v.tanX, y / v.tanY};
    m.ndc         = glm::length(dir) > 1e-4f ? glm::normalize(dir) : glm::vec2{0.f, -1.f};
}

// The other players this client knows where they are, placed in view `v`.
int collect(const View& v, Marker* out)
{
    int n = 0;
    for (int slot = 0; slot < cl.maxclients && slot < MAX_SCOREBOARD; slot++)
    {
        if (slot + 1 == cl.viewentity || !cl.scores[slot].name[0])
        {
            continue;
        }
        const entity_t& e     = cl_entities[slot + 1];
        const bool      fresh = e.model && e.msgtime == cl.mtime[0]; // (in the server's last message: in his sight)
        glm::vec3       org;
        if (fresh)
        {
            org = glm::vec3{e.origin[0], e.origin[1], e.origin[2]};
        }
        else if (const double t = cl.qvr_playerpos_time[slot]; t > 0.0 && t <= cl.mtime[0] && cl.mtime[0] - t <= posFresh)
        {
            org = glm::vec3{cl.qvr_playerpos[slot][0], cl.qvr_playerpos[slot][1], cl.qvr_playerpos[slot][2]};
        }
        else
        {
            continue;
        }
        Marker& m = out[n++];
        m.slot    = slot;
        m.at      = org + glm::vec3{0.f, 0.f, overHead};
        m.rgb     = rgbOf(slot);
        m.scheme  = vr_coop_markers_icons.value != 0.f ? cl.qvr_playerscheme[slot] : 0;
        m.dist    = glm::length(org - v.org);
        m.clear   = fresh && (lineClear(v.org, org + glm::vec3{0.f, 0.f, eyeHeight}) || lineClear(v.org, org));
        place(v, m);
    }
    return n;
}

Drawn& record(const View& v)
{
    Drawn& d = drawn[CLAMP(0, CL_SeatIndex(), MAX_SPLITSEATS - 1)];
    d.frame  = host_framecount;
    d.view   = v;
    d.count  = 0;
    return d;
}

void recordEntry(Drawn& d, const Marker& m, const glm::vec2& screen)
{
    Drawn::Entry& e = d.entries[d.count++];
    e.slot          = m.slot;
    e.kind          = m.kind;
    e.screen        = screen;
    e.dist          = m.dist;
    e.rgb           = m.rgb;
    e.scheme        = m.scheme;
}

[[nodiscard]] const char* distText(const Marker& m)
{
    return va("%du", static_cast<int>(m.dist + 0.5f));
}

// ---- Flatscreen: the seat's 2D pass ----------------------------------------------------------------------------------

// A triangle in the canvas, on a darker one a little larger (readable on any wall).
void flatArrow(const glm::vec2& a, const glm::vec2& b, const glm::vec2& c, const glm::vec3& rgb, float alpha)
{
    const glm::vec2 mid = (a + b + c) / 3.f;
    const glm::vec2 oa = mid + (a - mid) * 1.35f, ob = mid + (b - mid) * 1.35f, oc = mid + (c - mid) * 1.35f;
    const float     black[3]{0.f, 0.f, 0.f};
    const float     outline[8]{oa.x, oa.y, ob.x, ob.y, oc.x, oc.y, oc.x, oc.y};
    Draw_FillQuad(outline, black, 0.5f * alpha);
    const float xy[8]{a.x, a.y, b.x, b.y, c.x, c.y, c.x, c.y};
    Draw_FillQuad(xy, &rgb.x, alpha);
}

struct FlatBox
{
    float x0, y0, x1, y1; // the view's rectangle in the canvas
};

[[nodiscard]] float labelHeight(float cs)
{
    return cs * 1.95f;
}

// nameicons: an icon's height and width, and its gap to the name, for characters `cs` (the flat label's and the headset's)
[[nodiscard]] float iconTall(float cs)
{
    return cs * 1.6f;
}
[[nodiscard]] float iconWide(float cs)
{
    return iconTall(cs) * (playerscheme::iconWidth / playerscheme::iconHeight);
}
[[nodiscard]] float iconGap(float cs)
{
    return cs * 0.4f;
}

// His control scheme's icon (vr_playerscheme.hpp), its top left at `at`, `h` tall: its shapes in his colour, its
// cut-outs dark.
void flatIcon(const glm::vec2& at, float h, int scheme, const glm::vec3& rgb, float alpha)
{
    const float k = h / playerscheme::iconHeight;
    const float black[3]{0.f, 0.f, 0.f};
    for (const playerscheme::IconQuad& q : playerscheme::icon(scheme))
    {
        float xy[8];
        for (int i = 0; i < 4; i++)
        {
            xy[2 * i]     = at.x + q.x[i] * k;
            xy[2 * i + 1] = at.y + q.y[i] * k;
        }
        Draw_FillQuad(xy, q.cut ? black : &rgb.x, q.cut ? 0.85f * alpha : alpha);
    }
}

// His name over his distance (smaller), centred on `centre`, kept inside the view, on a dark backing; his control
// scheme's icon at their left (nameicons; `scheme` 0 none).
void flatLabel(const glm::vec2& centre,
               const char*      name,
               const char*      dist,
               float            cs,
               const glm::vec3& rgb,
               float            alpha,
               int              scheme,
               const FlatBox&   box)
{
    const float ds = cs * 0.75f;
    const float wn = static_cast<float>(ZA_STRLEN(name)) * cs, wd = static_cast<float>(ZA_STRLEN(dist)) * ds;
    const float wt = za::max(wn, wd), h = labelHeight(cs), pad = cs * 0.25f;
    const float wi = scheme ? iconWide(cs) + iconGap(cs) : 0.f; // (the icon and its gap, at the text's left)
    const float w  = wi + wt;
    const float x0 = za::clamp(centre.x - w * 0.5f, box.x0 + pad, za::max(box.x0 + pad, box.x1 - w - pad));
    const float y0 = za::clamp(centre.y - h * 0.5f, box.y0 + pad, za::max(box.y0 + pad, box.y1 - h - pad));
    const float black[3]{0.f, 0.f, 0.f};
    Draw_FillEx(x0 - pad, y0 - pad, w + 2.f * pad, h + 2.f * pad, black, 0.4f * alpha);
    if (scheme)
    {
        flatIcon(glm::vec2{x0, y0 + (h - iconTall(cs)) * 0.5f}, iconTall(cs), scheme, rgb, alpha);
    }
    GL_PushCanvasColor(rgb.r, rgb.g, rgb.b, alpha);
    Draw_StringEx(x0 + wi + (wt - wn) * 0.5f, y0, cs, name);
    Draw_StringEx(x0 + wi + (wt - wd) * 0.5f, y0 + cs * 1.2f, ds, dist);
    GL_PopCanvasColor();
}

} // namespace

extern "C" void VR_CoopMarkersDraw(void)
{
    if (VR_IsActive() || !coopmarkersEnabled())
    {
        drawn[CLAMP(0, CL_SeatIndex(), MAX_SPLITSEATS - 1)].count = 0;
        return;
    }
    View v;
    v.org = glm::vec3{r_refdef.vieworg[0], r_refdef.vieworg[1], r_refdef.vieworg[2]};
    hands::angleVectors(glm::vec3{r_refdef.viewangles[0], r_refdef.viewangles[1], r_refdef.viewangles[2]}, v.fwd, v.right, v.up);
    v.tanX = za::tan(glm::radians(za::clamp(r_refdef.fov_x, 1.f, 179.f) * 0.5f));
    v.tanY = za::tan(glm::radians(za::clamp(r_refdef.fov_y, 1.f, 179.f) * 0.5f));
    Marker    markers[maxMarkers];
    const int n   = collect(v, markers);
    Drawn&    rec = record(v);
    if (n == 0)
    {
        return;
    }
    GL_SetCanvas(CANVAS_DEFAULT);
    // The view's rectangle in the canvas (the tile's gui pixels; r_refdef.vrect is in its GL pixels).
    const float     kx = static_cast<float>(vid.guiwidth) / static_cast<float>(za::max(1, glwidth));
    const float     ky = static_cast<float>(vid.guiheight) / static_cast<float>(za::max(1, glheight));
    const FlatBox   box{r_refdef.vrect.x * kx,
                        r_refdef.vrect.y * ky,
                        (r_refdef.vrect.x + r_refdef.vrect.width) * kx,
                        (r_refdef.vrect.y + r_refdef.vrect.height) * ky};
    const glm::vec2 centre{(box.x0 + box.x1) * 0.5f, (box.y0 + box.y1) * 0.5f};
    const glm::vec2 half{za::max(1.f, (box.x1 - box.x0) * 0.5f), za::max(1.f, (box.y1 - box.y0) * 0.5f)};
    // The font's 8 pixels times 1 a 540-high view, 2 a 1080 (in halves), times vr_coop_markers_size.
    const float steps = za::max(1.f, za::floor(2.f * half.y * 2.f / 540.f) * 0.5f);
    const float cs    = 8.f * steps * za::clamp(vr_coop_markers_size.value, 0.25f, 6.f);
    for (int i = 0; i < n; i++)
    {
        const Marker& m    = markers[i];
        const char*   name = cl.scores[m.slot].name;
        const char*   dist = distText(m);
        if (m.kind != Kind::Edge)
        {
            const float     alpha = m.kind == Kind::Seen ? 1.f : 0.45f;
            const glm::vec2 s{centre.x + m.ndc.x * half.x, centre.y - m.ndc.y * half.y};
            const float     a = cs * 0.55f;
            flatArrow(glm::vec2{s.x - a, s.y - 1.3f * a}, glm::vec2{s.x + a, s.y - 1.3f * a}, s, m.rgb, alpha);
            flatLabel(glm::vec2{s.x, s.y - 1.3f * a - cs * 0.45f - labelHeight(cs) * 0.5f},
                      name,
                      dist,
                      cs,
                      m.rgb,
                      alpha,
                      m.scheme,
                      box);
            recordEntry(rec, m, (s - glm::vec2{box.x0, box.y0}) / (half * 2.f));
            continue;
        }
        // An arrow at the view's edge (inset), on the ray from its middle toward him; his label inward of it.
        const glm::vec2 dc{m.ndc.x, -m.ndc.y};
        const float     margin = cs * 1.6f;
        const float     hx = za::max(1.f, half.x - margin), hy = za::max(1.f, half.y - margin);
        const float     t = za::min(hx / za::max(za::abs(dc.x), 1e-4f), hy / za::max(za::abs(dc.y), 1e-4f));
        const glm::vec2 p = centre + dc * t;
        const glm::vec2 perp{-dc.y, dc.x};
        const float     a = cs * 0.7f;
        flatArrow(p - dc * (0.5f * a) + perp * a, p + dc * (1.2f * a), p - dc * (0.5f * a) - perp * a, m.rgb, 1.f);
        flatLabel(p - dc * (1.2f * a + cs * 2.2f), name, dist, cs, m.rgb, 1.f, m.scheme, box);
        recordEntry(rec, m, (p - glm::vec2{box.x0, box.y0}) / (half * 2.f));
    }
}

namespace
{

// ---- In a headset: over the eye's image -----------------------------------------------------------------------------

// Quake angles facing the eye from `p` (its text upright, toward him).
[[nodiscard]] glm::vec3 facing(const glm::vec3& eye, const glm::vec3& p)
{
    const glm::vec3 to  = p - eye;
    const float     len = za::max(glm::length(to), 1e-3f);
    return glm::vec3{glm::degrees(-za::asin(za::clamp(to.z / len, -1.f, 1.f))), glm::degrees(za::atan2(to.y, to.x)), 0.f};
}

void vrArrow(const glm::vec3& tip, const glm::vec3& b1, const glm::vec3& b2, const glm::vec3& rgb, float alpha)
{
    const glm::vec3 mid = (tip + b1 + b2) / 3.f;
    text3d::queueOverlayShape(mid + (b1 - mid) * 1.35f,
                              mid + (tip - mid) * 1.35f,
                              mid + (b2 - mid) * 1.35f,
                              mid + (b2 - mid) * 1.35f,
                              glm::vec4{0.f, 0.f, 0.f, 0.5f * alpha});
    text3d::queueOverlayShape(b1, tip, b2, b2, glm::vec4{rgb, alpha});
}

void vrLabel(const glm::vec3& eye, const glm::vec3& centre, const Marker& m, float scale, float alpha)
{
    const char*     name   = cl.scores[m.slot].name;
    const char*     dist   = distText(m);
    const char*     text   = va("%s\n%s", name, dist);
    const glm::vec3 tint   = m.rgb * (alpha < 1.f ? 0.6f : 1.f);
    const glm::vec3 angles = facing(eye, centre);
    if (!m.scheme)
    {
        text3d::queueOverlay(text, centre, angles, scale, {}, 0.45f * alpha, &tint);
        return;
    }
    // nameicons: his control scheme's icon at the text's left, on a backing of its own meeting the text's (text3d's
    // overlay: lines of `cs` characters, its backing `cs` * 0.4 round them).
    const float cs = 8.f * scale, pad = cs * 0.4f;
    const float wt = cs * static_cast<float>(za::max(ZA_STRLEN(name), ZA_STRLEN(dist)));
    const float wi = iconWide(cs) + iconGap(cs), w = wi + wt;
    glm::vec3   f, r, u;
    hands::angleVectors(angles, f, r, u);
    text3d::queueOverlay(text, centre + r * (w * 0.5f - wt * 0.5f), angles, scale, {}, 0.45f * alpha, &tint);
    const float left = -w * 0.5f - pad, right = w * 0.5f - wt - pad, half = cs + pad; // (2 lines)
    text3d::queueOverlayShape(centre + r * left - u * half,
                              centre + r * right - u * half,
                              centre + r * right + u * half,
                              centre + r * left + u * half,
                              glm::vec4{0.f, 0.f, 0.f, 0.45f * alpha});
    const float     k       = iconTall(cs) / playerscheme::iconHeight;
    const glm::vec3 topLeft = centre + r * (-w * 0.5f) + u * (iconTall(cs) * 0.5f);
    for (const playerscheme::IconQuad& q : playerscheme::icon(m.scheme))
    {
        glm::vec3 c[4];
        for (int i = 0; i < 4; i++)
        {
            c[i] = topLeft + r * (q.x[i] * k) - u * (q.y[i] * k);
        }
        text3d::queueOverlayShape(c[0], c[1], c[2], c[3], q.cut ? glm::vec4{0.f, 0.f, 0.f, 0.85f * alpha} : glm::vec4{tint, alpha});
    }
}

void vrMarkers()
{
    if (!VR_IsActive() || flatplay::active())
    {
        return; // (flatscreen: each seat's 2D pass, VR_CoopMarkersDraw)
    }
    if (!coopmarkersEnabled())
    {
        drawn[0].count = 0;
        return;
    }
    const hands::State& s = hands::current();
    if (!s.valid)
    {
        return;
    }
    View v;
    v.org = s.head;
    hands::angleVectors(s.headAngles, v.fwd, v.right, v.up);
    const float cone = glm::radians(za::clamp(vr_coop_markers_vr_cone.value, 5.f, 80.f));
    v.tanX = v.tanY = za::tan(cone);
    Marker      markers[maxMarkers];
    const int   n    = collect(v, markers);
    Drawn&      rec  = record(v);
    const float most = za::clamp(vr_coop_markers_vr_dist.value, 0.25f, 20.f) * units::metresToUnits();
    const float size = za::clamp(vr_coop_markers_size.value, 0.25f, 6.f);
    for (int i = 0; i < n; i++)
    {
        const Marker& m = markers[i];
        if (m.kind != Kind::Edge)
        {
            // Along the line to his marker, at most `most` away: as large on screen at any distance, never in a wall.
            const glm::vec3 to  = m.at - v.org;
            const float     far = glm::length(to);
            const float     d   = za::min(far, most);
            const glm::vec3 p   = v.org + to * (d / za::max(far, 1e-3f));
            const float     cs = d * vrCharAngle * size, scale = cs / 8.f;
            glm::vec3       f, r, u;
            hands::angleVectors(facing(v.org, p), f, r, u);
            const float alpha = m.kind == Kind::Seen ? 1.f : 0.45f;
            const float a     = cs * 0.55f;
            vrArrow(p, p + u * (1.3f * a) - r * a, p + u * (1.3f * a) + r * a, m.rgb, alpha);
            vrLabel(v.org, p + u * (1.3f * a + cs * 0.45f + cs), m, scale, alpha);
            recordEntry(rec, m, glm::vec2{0.5f + 0.5f * m.ndc.x, 0.5f - 0.5f * m.ndc.y});
            continue;
        }
        // On the cone's edge toward him, `most` away; the arrow pointing out along it, his label inward.
        const glm::vec3 w  = glm::normalize(v.right * m.ndc.x + v.up * m.ndc.y);
        const glm::vec3 p  = v.org + (v.fwd * za::cos(cone) + w * za::sin(cone)) * most;
        const float     cs = most * vrCharAngle * size, scale = cs / 8.f;
        glm::vec3       f, r, u;
        hands::angleVectors(facing(v.org, p), f, r, u);
        glm::vec2 inPlane{glm::dot(w, r), glm::dot(w, u)};
        inPlane             = glm::length(inPlane) > 1e-4f ? glm::normalize(inPlane) : glm::vec2{0.f, -1.f};
        const glm::vec3 out = r * inPlane.x + u * inPlane.y, side = u * inPlane.x - r * inPlane.y;
        const float     a = cs * 0.7f;
        vrArrow(p + out * (1.2f * a), p - out * (0.5f * a) + side * a, p - out * (0.5f * a) - side * a, m.rgb, 1.f);
        vrLabel(v.org, p - out * (1.2f * a + cs * 2.4f), m, scale, 1.f);
        recordEntry(rec, m, glm::vec2{0.5f + 0.5f * m.ndc.x, 0.5f - 0.5f * m.ndc.y});
    }
}

// ---- The report ------------------------------------------------------------------------------------------------------

void report_f()
{
    Con_Printf("coopmarkers: vr_coop_markers %g, hidden %g, %s\n",
               vr_coop_markers.value,
               vr_coop_markers_hidden.value,
               VR_IsActive() && !flatplay::active() ? "headset" : "flatscreen");
    for (int s = 0; s < MAX_SPLITSEATS; s++)
    {
        if (s > 0 && !CL_SeatPlays(s))
        {
            continue;
        }
        const Drawn&        d   = drawn[s];
        const clientseat_t* net = CL_SeatNetIfMade(s);
        Con_Printf("coopmarkers: seat %d: %d markers (frame %d), %d place messages\n",
                   s + 1,
                   d.count,
                   d.frame,
                   net ? net->cstate.qvr_playerpos_count : 0);
        if (net)
        {
            // nameicons: the control schemes this seat's client has from its server, by slot (as its icons show them)
            Con_Printf("coopmarkers: seat %d schemes:", s + 1);
            for (int slot = 0; slot < net->cstate.maxclients && slot < MAX_SCOREBOARD; slot++)
            {
                if (net->cstate.scores[slot].name[0])
                {
                    Con_Printf(" %d=%s", slot + 1, playerscheme::name(net->cstate.qvr_playerscheme[slot]));
                }
            }
            Con_Printf("\n");
        }
        for (int i = 0; i < d.count; i++)
        {
            const Drawn::Entry& e = d.entries[i];
            Con_Printf("coopmarkers:   slot %d \"%s\" %s at %.2f %.2f, %.0f units, colour %.2f %.2f %.2f, icon %s\n",
                       e.slot + 1,
                       net && e.slot < net->cstate.maxclients ? net->cstate.scores[e.slot].name : "?",
                       kindNames[static_cast<int>(e.kind)],
                       e.screen.x,
                       e.screen.y,
                       e.dist,
                       e.rgb.r,
                       e.rgb.g,
                       e.rgb.b,
                       playerscheme::name(e.scheme));
        }
    }
}

#include "vr_coopmarkers_test.inc"

} // namespace

void qvr::coopmarkers::init()
{
    Cmd_AddCommand("vr_coop_markers_report", report_f);
    Cmd_AddCommand("vr_coop_markers_test", test_f);
}

void qvr::coopmarkers::frame()
{
    vrMarkers();
    testFrame();
}

void qvr::coopmarkers::parse(const bool withColour)
{
    const int count = MSG_ReadByte();
    for (int i = 0; i < count; i++)
    {
        const int slot = MSG_ReadByte();
        vec3_t    o;
        for (int k = 0; k < 3; k++)
        {
            o[k] = MSG_ReadCoord(cl.protocolflags);
        }
        const int hue    = MSG_ReadByte(); // (splitmenu2: his hue, QVR_NET_VERSION 52)
        const int scheme = MSG_ReadByte(); // (nameicons: his control scheme, QVR_NET_VERSION 55)
        // (fxhsl: his saturation and lightness, QVR_SVC_PLAYERPOS2, QVR_NET_VERSION 56; the older message without them:
        // none, his defaults)
        const int sat   = withColour ? MSG_ReadByte() : 255;
        const int light = withColour ? MSG_ReadByte() : 255;
        if (slot >= 0 && slot < MAX_SCOREBOARD)
        {
            VectorCopy(o, cl.qvr_playerpos[slot]);
            cl.qvr_playerpos_time[slot] = cl.mtime[0];
            cl.qvr_playerhue[slot]      = hue == 255 ? 0 : hue + 1; // (none: 0, as parseColours: gemrev2 2.6)
            cl.qvr_playersat[slot]      = sat == 255 ? 0 : sat + 1;
            cl.qvr_playerlight[slot]    = light == 255 ? 0 : light + 1;
            cl.qvr_playerscheme[slot]   = scheme < playerscheme::schemeCount ? scheme : 0;
        }
    }
    cl.qvr_playerpos_count++;
}

// SV_SendClientDatagram: the other players' places, vr_coop_markers_sendhz a second, to every client (the loopback's
// too: the seats' markers of the players out of their sight); never in deathmatch (no seeing through walls there).
extern "C" void VR_WritePlayerPositions(sizebuf_t* msg, client_s* client)
{
    const int slot = static_cast<int>(client - svs.clients);
    if (!(sv.protocolflags & PRFL_QUAKEVR) || deathmatch.value != 0.f || svs.maxclients < 2 || slot < 0 ||
        slot >= MAX_SCOREBOARD || !client->spawned)
    {
        return;
    }
    const double now   = sv.qcvm.time;
    const double every = 1.0 / za::clamp(static_cast<double>(vr_coop_markers_sendhz.value), 0.5, 72.0);
    if (now >= sentAt[slot] && now - sentAt[slot] < every - 1e-6)
    {
        return;
    }
    int others = 0;
    for (int i = 0; i < svs.maxclients && i < MAX_SCOREBOARD; i++)
    {
        others += (i != slot && inGame(svs.clients[i])) ? 1 : 0;
    }
    // (a slot, its coordinates (of 4 bytes at most), its hue, its scheme, its saturation and lightness)
    constexpr int recBytes = 1 + 3 * 4 + 4;
    if (others == 0 || msg->maxsize - msg->cursize < 3 + others * recBytes)
    {
        return;
    }
    sentAt[slot] = now;
    MSG_WriteByte(msg, protocol::svc_quakevr);
    MSG_WriteByte(msg, protocol::QVR_SVC_PLAYERPOS2); // (fxhsl; QVR_SVC_PLAYERPOS, without the colour, only read)
    MSG_WriteByte(msg, others);
    for (int i = 0; i < svs.maxclients && i < MAX_SCOREBOARD; i++)
    {
        const client_t& c = svs.clients[i];
        if (i == slot || !inGame(c))
        {
            continue;
        }
        MSG_WriteByte(msg, i);
        for (int k = 0; k < 3; k++)
        {
            MSG_WriteCoord(msg, c.edict->v.origin[k], sv.protocolflags);
        }
        MSG_WriteByte(msg, playercolour::hueByte(i));    // (his Player Effects Hue: his marker's colour; 255 none)
        MSG_WriteByte(msg, playerscheme::schemeByte(i)); // (nameicons: his control scheme, his marker's icon; 0 none)
        MSG_WriteByte(msg, playercolour::satByte(i));    // (fxhsl: his saturation and lightness; 255 none)
        MSG_WriteByte(msg, playercolour::lightByte(i));
    }
}
