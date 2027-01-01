// vr_coopmarkers.cpp -- the other players' markers (vr_coopmarkers.hpp).

#include "vr_seat_ctx.hpp"
#include "vr_studio_world.hpp"
#include "vr_svstatus.hpp"
#include "vr_map_resources.hpp"
#include "vr_seat_observations.hpp"
#include "vr_coopmarkers_hosted.hpp"
#include "vr_coopmarkers.hpp"
#include "q_types.h"
#include "client_seat.h"

#include "q_stdinc.h" /* (the C library its included pieces call) */
#include "cvar.h"     // (its .inc files)
#include "input.h"    // (its .inc files)
#include "net.h"      // (its .inc files)
#include "edict.h"    // (its .inc files)
#include "q_limits.h"
#include "common.h"
#include "mathlib.h"
#include "protocol.h"
#include "cmd.h"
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
#include "vr_players_iter.hpp"
#include "vr_seat.hpp"
#include "vr_protocol.hpp"
#include "vr_testkit.hpp"
#include "vr_text3d.hpp"
#include "vr_trace_client.hpp"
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
    int         slot{0};
    const char* name{""}; // as his seat's scoreboard has it
    glm::vec3   at{0.f};  // the marker's foot, over his head (world)
    glm::vec3   rgb{1.f};
    float       dist{0.f};    // from the eye to his origin, units
    bool        clear{false}; // a line of sight to him (his eyes or his middle)
    bool        down{false};
    Kind        kind{Kind::Edge};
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
        bool      down{false};
    } entries[maxMarkers];
};
Drawn drawn[MAX_SPLITSEATS]; // seat-shared: by seat (each seat's entry written in its own pass)

[[nodiscard]] bool coopmarkersEnabled(const SeatCtx& seat)
{
    const client_state_t& client = seat.client();
    return vr_coop_markers.value != 0.f && seat.signedOn() && client.maxclients > 1 &&
           client.gametype != GAME_DEATHMATCH && !client.intermission;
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

// splitmenu2, fxhsl: his Player Effects colour (hue, saturation and lightness, sent on change), bright and a
// little pale to read on any wall (playercolour::markerRgb); without it his shirt's colour, as bright as it goes (a
// dark one readable); a grey one his slot's (slotColours).
[[nodiscard]] glm::vec3 rgbOf(const int slot, const scoreboard_t& score)
{
    if (playercolour::Colour c; playercolour::slotColour(slot, c))
    {
        return playercolour::markerRgb(c);
    }
    const int   index = (score.colors & 0xf0) + 8; // (sbar.c's Sbar_ColorForMap)
    const byte* p     = reinterpret_cast<const byte*>(&d_8to24table[index]);
    glm::vec3   c{p[0] / 255.f, p[1] / 255.f, p[2] / 255.f};
    const float most = za::max(c.r, za::max(c.g, c.b));
    if (most < 0.08f || (za::abs(c.r - c.g) < 0.06f && za::abs(c.g - c.b) < 0.06f))
    {
        return slotColours[slot & 7];
    }
    return glm::mix(c / most, glm::vec3{1.f}, 0.15f);
}

// The world's line of sight (hull 0; a carve's holes open: geomodcltrace) from a to b.
[[nodiscard]] bool lineClear(const glm::vec3& a, const glm::vec3& b)
{
    const trace_t trace = worldtrace::worldOnly(a, b);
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

// The other players this seat's client knows where they are, placed in its view `v`.
int collect(const SeatCtx& seat, const View& v, Marker* out)
{
    const client_state_t&              client = seat.client();
    const za::Span<const scoreboard_t> scores = playerScores(seat);
    int                                n      = 0;
    for (int slot = 0; slot < static_cast<int>(scores.size()); slot++)
    {
        if (slot + 1 == seat.viewEntity() || !scores[slot].name[0])
        {
            continue;
        }
        const entity_t& e     = seat.entities()[slot + 1];
        const bool      fresh = e.model && e.msgtime == client.mtime[0]; // (in the server's last message: in his sight)
        const double    sent = client.qvr_playerpos_time[slot], age = client.mtime[0] - sent;
        const bool placed = sent > 0.0 && age >= 0.0 && age <= posFresh; // (the place the server sent is new enough)
        glm::vec3  org;
        if (fresh)
        {
            org = glm::vec3{e.origin[0], e.origin[1], e.origin[2]};
        }
        else if (placed)
        {
            const vec3_t& at = client.qvr_playerpos[slot];
            org              = glm::vec3{at[0], at[1], at[2]};
        }
        else
        {
            continue;
        }
        Marker& m = out[n++];
        m.slot    = slot;
        m.name    = scores[slot].name;
        m.down    = client.qvr_playerdown[slot] && placed;
        m.at      = org + glm::vec3{0.f, 0.f, m.down ? 12.f : overHead};
        m.rgb     = m.down ? glm::vec3{1.f, 0.47f, 0.22f} : rgbOf(slot, scores[slot]);
        m.scheme  = vr_coop_markers_icons.value != 0.f ? client.qvr_playerscheme[slot] : 0;
        m.dist    = glm::length(org - v.org);
        // A simulated body replaces its player's entity, even in plain sight.
        m.clear = m.down ? lineClear(v.org, org)
                         : fresh && (lineClear(v.org, org + glm::vec3{0.f, 0.f, eyeHeight}) || lineClear(v.org, org));
        place(v, m);
    }
    return n;
}

Drawn& record(const SeatCtx& seat, const View& v)
{
    Drawn& d = drawn[seat.index()];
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
    e.down          = m.down;
}

[[nodiscard]] const char* distText(const Marker& m)
{
    return va(m.down ? "REVIVE  %du" : "%du", static_cast<int>(m.dist + 0.5f));
}

// Replace the input-device glyph while help is needed. The cross remains legible
// at a distance and still appears when the optional device icons are hidden.
[[nodiscard]] za::Span<const playerscheme::IconQuad> markerIcon(const Marker& m)
{
    static constexpr playerscheme::IconQuad cross[] = {
        {{9, 15, 15, 9}, {0, 0, 16, 16}, false},
        {{4, 9, 9, 4}, {5, 5, 11, 11}, false},
        {{15, 20, 20, 15}, {5, 5, 11, 11}, false},
    };
    return m.down ? za::Span<const playerscheme::IconQuad>{cross} : playerscheme::icon(m.scheme);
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

[[nodiscard]] float labelHeight(float cs, bool down = false)
{
    return cs * (down ? 2.1f : 1.95f);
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
void flatIcon(const glm::vec2& at, float h, const Marker& m, float alpha)
{
    const float k = h / playerscheme::iconHeight;
    const float black[3]{0.f, 0.f, 0.f};
    for (const playerscheme::IconQuad& q : markerIcon(m))
    {
        float xy[8];
        for (int i = 0; i < 4; i++)
        {
            xy[2 * i]     = at.x + q.x[i] * k;
            xy[2 * i + 1] = at.y + q.y[i] * k;
        }
        Draw_FillQuad(xy, q.cut ? black : &m.rgb.x, q.cut ? 0.85f * alpha : alpha);
    }
}

// His name over his distance (smaller), centred on `centre`, kept inside the view, on a dark backing; his control
// scheme's icon at their left (nameicons; `scheme` 0 none).
void flatLabel(const glm::vec2& centre, const char* name, const char* dist, float cs, const Marker& m, float alpha, const FlatBox& box)
{
    const glm::vec3& rgb = m.rgb;
    const float      ds  = cs * (m.down ? 0.9f : 0.75f);
    const float      wn = static_cast<float>(ZA_STRLEN(name)) * cs, wd = static_cast<float>(ZA_STRLEN(dist)) * ds;
    const float      wt = za::max(wn, wd), h = labelHeight(cs, m.down), pad = cs * 0.25f;
    const float      wi = m.down || m.scheme ? iconWide(cs) + iconGap(cs) : 0.f;
    const float      w  = wi + wt;
    const float      x0 = za::clamp(centre.x - w * 0.5f, box.x0 + pad, za::max(box.x0 + pad, box.x1 - w - pad));
    const float      y0 = za::clamp(centre.y - h * 0.5f, box.y0 + pad, za::max(box.y0 + pad, box.y1 - h - pad));
    const float      black[3]{0.f, 0.f, 0.f};
    Draw_FillEx(x0 - pad, y0 - pad, w + 2.f * pad, h + 2.f * pad, black, (m.down ? 0.75f : 0.4f) * alpha);
    if (wi)
    {
        flatIcon(glm::vec2{x0, y0 + (h - iconTall(cs)) * 0.5f}, iconTall(cs), m, alpha);
    }
    Draw_PushCanvasColor(rgb.r, rgb.g, rgb.b, alpha);
    Draw_StringEx(x0 + wi + (wt - wn) * 0.5f, y0, cs, name);
    Draw_StringEx(x0 + wi + (wt - wd) * 0.5f, y0 + cs * 1.2f, ds, dist);
    Draw_PopCanvasColor();
}

void flatMarkers(const SeatCtx& seat)
{
    if (VR_IsActive() || !coopmarkersEnabled(seat))
    {
        return;
    }
    View v;
    v.org = glm::vec3{r_refdef.vieworg[0], r_refdef.vieworg[1], r_refdef.vieworg[2]};
    hands::angleVectors(glm::vec3{r_refdef.viewangles[0], r_refdef.viewangles[1], r_refdef.viewangles[2]}, v.fwd, v.right, v.up);
    v.tanX = za::tan(glm::radians(za::clamp(r_refdef.fov_x, 1.f, 179.f) * 0.5f));
    v.tanY = za::tan(glm::radians(za::clamp(r_refdef.fov_y, 1.f, 179.f) * 0.5f));
    Marker    markers[maxMarkers];
    const int n   = collect(seat, v, markers);
    Drawn&    rec = record(seat, v);
    if (n == 0)
    {
        return;
    }
    Draw_SetCanvas(CANVAS_DEFAULT);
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
    const float steps    = za::max(1.f, za::floor(2.f * half.y * 2.f / 540.f) * 0.5f);
    const float baseSize = 8.f * steps * za::clamp(vr_coop_markers_size.value, 0.25f, 6.f);
    for (int i = 0; i < n; i++)
    {
        const Marker& m    = markers[i];
        const float   cs   = baseSize * (m.down ? 1.25f : 1.f);
        const char*   dist = distText(m);
        if (m.kind != Kind::Edge)
        {
            const float     alpha = m.kind == Kind::Seen ? 1.f : 0.45f;
            const glm::vec2 s{centre.x + m.ndc.x * half.x, centre.y - m.ndc.y * half.y};
            const float     a = cs * 0.55f;
            flatArrow(glm::vec2{s.x - a, s.y - 1.3f * a}, glm::vec2{s.x + a, s.y - 1.3f * a}, s, m.rgb, alpha);
            flatLabel(glm::vec2{s.x, s.y - 1.3f * a - cs * 0.45f - labelHeight(cs, m.down) * 0.5f}, m.name, dist, cs, m, alpha, box);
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
        flatLabel(p - dc * (1.2f * a + cs * 2.2f), m.name, dist, cs, m, 1.f, box);
        recordEntry(rec, m, (p - glm::vec2{box.x0, box.y0}) / (half * 2.f));
    }
}

} // namespace

extern "C" void VR_CoopMarkersDraw(void)
{
    if (VR_IsActive())
    {
        return;
    }
    const int mine    = CLAMP(0, CL_SeatIndex(), MAX_SPLITSEATS - 1);
    drawn[mine].count = 0; // (none drawn: no level yet)
    seat::withLocalSeat(mine, flatMarkers);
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
    const char*     name   = m.name;
    const char*     dist   = distText(m);
    const char*     text   = va("%s\n%s", name, dist);
    const glm::vec3 tint   = m.rgb * (alpha < 1.f ? 0.6f : 1.f);
    const glm::vec3 angles = facing(eye, centre);
    if (!m.scheme && !m.down)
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
    for (const playerscheme::IconQuad& q : markerIcon(m))
    {
        glm::vec3 c[4];
        for (int i = 0; i < 4; i++)
        {
            c[i] = topLeft + r * (q.x[i] * k) - u * (q.y[i] * k);
        }
        text3d::queueOverlayShape(c[0], c[1], c[2], c[3], q.cut ? glm::vec4{0.f, 0.f, 0.f, 0.85f * alpha} : glm::vec4{tint, alpha});
    }
}

void vrMarkers(const SeatCtx& seat)
{
    if (!VR_IsActive() || flatplay::active())
    {
        return; // (flatscreen: each seat's 2D pass, VR_CoopMarkersDraw)
    }
    if (!coopmarkersEnabled(seat))
    {
        drawn[seat.index()].count = 0;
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
    const int   n    = collect(seat, v, markers);
    Drawn&      rec  = record(seat, v);
    const float most = za::clamp(vr_coop_markers_vr_dist.value, 0.25f, 20.f) * units::metresToUnits();
    const float size = za::clamp(vr_coop_markers_size.value, 0.25f, 6.f) *
                       za::clamp(vr_coop_markers_vr_size.value, 0.25f, 2.f);
    for (int i = 0; i < n; i++)
    {
        const Marker& m     = markers[i];
        const float   angle = vrCharAngle * size * (m.down ? 1.4f : 1.f);
        if (m.kind != Kind::Edge)
        {
            // Along the line to his marker, at most `most` away: as large on screen at any distance, never in a wall.
            const glm::vec3 to  = m.at - v.org;
            const float     far = glm::length(to);
            const float     d   = za::min(far, most);
            const glm::vec3 p   = v.org + to * (d / za::max(far, 1e-3f));
            const float     cs = d * angle, scale = cs / 8.f;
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
        const float     cs = most * angle, scale = cs / 8.f;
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
            Con_Printf("coopmarkers:   slot %d \"%s\" %s at %.2f %.2f, %.0f units, colour %.2f %.2f %.2f, icon %s%s\n",
                       e.slot + 1,
                       net && e.slot < net->cstate.maxclients ? net->cstate.scores[e.slot].name : "?",
                       kindNames[static_cast<int>(e.kind)],
                       e.screen.x,
                       e.screen.y,
                       e.dist,
                       e.rgb.r,
                       e.rgb.g,
                       e.rgb.b,
                       e.down ? "cross" : playerscheme::name(e.scheme),
                       e.down ? " + REVIVE" : "");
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
    seat::withLocalSeat(CL_SeatIndex(), vrMarkers);
    testFrame();
}

void qvr::coopmarkers::parse(client_state_s& recipient, int subcmd)
{
    const int count = MSG_ReadByte();
    for (int i = 0; i < count; i++)
    {
        const int  raw  = MSG_ReadByte();
        const bool down = subcmd == protocol::QVR_SVC_PLAYERPOS3 && raw >= 0 && (raw & downBit) != 0;
        const int  slot = down ? raw & ~downBit : raw;
        vec3_t     o;
        for (int k = 0; k < 3; k++)
        {
            o[k] = MSG_ReadCoord(recipient.protocolflags);
        }
        if (slot >= 0 && slot < MAX_SCOREBOARD)
        {
            VectorCopy(o, recipient.qvr_playerpos[slot]);
            recipient.qvr_playerdown[slot]     = down;
            recipient.qvr_playerpos_time[slot] = recipient.mtime[0];
        }
        if (subcmd == protocol::QVR_SVC_PLAYERPOS3)
            continue;
        // Legacy demo records also carried appearance in each position update.
        const int hue    = MSG_ReadByte();
        const int scheme = MSG_ReadByte();
        const int sat    = subcmd == protocol::QVR_SVC_PLAYERPOS2 ? MSG_ReadByte() : 255;
        const int light  = subcmd == protocol::QVR_SVC_PLAYERPOS2 ? MSG_ReadByte() : 255;
        if (slot >= 0 && slot < MAX_SCOREBOARD)
        {
            recipient.qvr_playerhue[slot]    = hue == 255 ? 0 : hue + 1; // (none: 0, as parseColours: gemrev2 2.6)
            recipient.qvr_playersat[slot]    = sat == 255 ? 0 : sat + 1;
            recipient.qvr_playerlight[slot]  = light == 255 ? 0 : light + 1;
            recipient.qvr_playerscheme[slot] = scheme < playerscheme::schemeCount ? scheme : 0;
        }
    }
    recipient.qvr_playerpos_count++;
}
