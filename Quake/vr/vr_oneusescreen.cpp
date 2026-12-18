// vr_oneusescreen.cpp -- see vr_oneusescreen.hpp.
//
// Everything is laid out in the glass's own plane, in font pixels as the CRT screens' (a pixel is the screen's scale,
// 0.1 * wpntxt_scale world units): x right, y up, z out of the glass towards the reader. The glass is sized by its
// digits (two, three for a fuel gauge or a count of 100 and more) and the tick columns either side; the bezel round it
// is a chamfered frame (an inner lip, a flat front, a chamfered outer edge, its sides sunk 6 pixels behind the glass,
// into the gun) with a rivet in each corner.

#include "vr_oneusescreen.hpp"
#include "q_types.h"
#include "cvar_type.h"
#include "client_seat.h"
#include "mathlib.h"
#include "cmd.h"
#include "console.h"
#include "client.h"
#include "host.h"
#include "vr_client_scene.hpp"
#include "vr_coil.hpp"
#include "vr_gfx.hpp"
#include "vr_hand.hpp"
#include "vr_mem.hpp"
#include "vr_protocol.hpp"
#include "vr_testkit.hpp"
#include "vr_text3d.hpp"
#include "vr_view_internal.hpp"
#include "vr_weapons.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Container/Array.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/Math/Clamp.hpp"
#include <glm/vec2.hpp>
#include <glm/vec4.hpp>
#include <glm/mat3x3.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>

namespace qvr::oneusescreen
{
namespace
{
using weapons::Key;

struct Queued
{
    glm::vec3 pos{};
    glm::vec3 right{}, up{}, out{}; // the glass's axes (unit)
    za::SizeT firstVert{0};         // slice in scratch.batch (built once in queue(), drawn per eye)
    za::SizeT vertCount{0};
    int       seat{0};
};

// This frame's queue (each entry its seat's: drawn in that seat's pass alone; emptied once a frame, clear) and a pass's
// vertices (laid out anew for each screen drawn).
struct OneUseScratch
{
    za::Vector<Queued>      queued;
    za::Vector<gfx::Vertex> batch;
    auto                    members()
    {
        return qvr::mem::list(queued, batch);
    }
};
mem::Scratch<OneUseScratch> scratch{"oneusescreen"};
// The hands' screens as last queued (vr_oneuse_screen_test reads the main hand's after a frame).
mem::ClientScene<za::Array<Shown, 2>> shownBy{"oneusescreen shown"};

constexpr int   tickBars     = 5;     // tick bars each side
constexpr float digitW       = 5.f;   // a digit's width and height (font pixels)
constexpr float digitH       = 9.f;   //
constexpr float segT         = 1.25f; // a segment's thickness
constexpr float segGap       = 0.22f; // the gap at its ends
constexpr float digitPitch   = 6.6f;  // a digit's step
constexpr float slant        = 0.1f;  // the digits' lean (x per y)
constexpr float tickW        = 2.6f;  // a tick bar's length, thickness and step
constexpr float tickT        = 0.8f;
constexpr float tickStep     = 1.9f;
constexpr float tickGap      = 1.8f; // between the digits and a column of ticks
constexpr float glassMargin  = 1.6f; // beyond the ticks to the glass's edge
constexpr float glassMarginY = 2.2f;
constexpr float inkLift      = 0.15f; // the digits and ticks over the glass (no fighting for depth)
constexpr float xLift        = 0.25f; // the X over them

// The palette: emissive, so the same in any light (the glass's dark face, its unlit segments' ghost, the lit ink).
constexpr glm::vec3 amberInk{1.f, 0.62f, 0.12f};
constexpr glm::vec3 amberGhost{0.095f, 0.052f, 0.012f};
constexpr glm::vec3 amberGlassTop{0.045f, 0.03f, 0.016f};
constexpr glm::vec3 amberGlassBottom{0.016f, 0.011f, 0.007f};
constexpr glm::vec3 redInk{1.f, 0.13f, 0.08f};
constexpr glm::vec3 redGhost{0.12f, 0.018f, 0.014f};
constexpr glm::vec3 redGlassTop{0.16f, 0.02f, 0.016f};
constexpr glm::vec3 redGlassBottom{0.06f, 0.008f, 0.006f};
// The bezel's metal (lit by the world's light as the gun is) and its rivets.
constexpr glm::vec3 metal{0.43f, 0.39f, 0.34f};
constexpr glm::vec3 rivetMetal{0.62f, 0.55f, 0.45f};
constexpr glm::vec3 keyLight{0.2873f, 0.1916f, 0.9385f}; // (normalised 0.3 0.2 1: the cords' key, vr_chainsaw.cpp)

// Seven segments, a..g (bit 0..6), per digit; '-' the middle one.
constexpr unsigned char segmentsOf[10] = {0x3F, 0x06, 0x5B, 0x4F, 0x66, 0x6D, 0x7D, 0x07, 0x7F, 0x6F};
constexpr unsigned char dashSegments   = 0x40;

[[nodiscard]] int digitsOf(int n)
{
    int d = 1;
    for (; n >= 10; n /= 10)
    {
        d++;
    }
    return d;
}

// What a screen shows: the number (-1: "--"), its digits' places, the ticks lit, spent.
struct Face
{
    int  number{0};
    int  places{2};
    int  ticks{0};
    bool spent{false};
};

[[nodiscard]] Face faceOf(int count, int full, bool fuel)
{
    Face f;
    if (count < 0)
    {
        f.number = -1;
        f.places = fuel ? 3 : za::max(2, digitsOf(full));
        f.ticks  = 0;
        return f;
    }
    const int top = za::max(full, za::max(count, 1));
    f.spent       = count == 0;
    // (Fuel as a percentage of the full tank, never 0 while some is left.)
    f.number = fuel ? za::max(count > 0 ? 1 : 0, (count * 100 + top / 2) / top) : count;
    f.places = fuel ? 3 : za::max(2, digitsOf(za::max(top, count)));
    f.ticks  = count <= 0 ? 0 : za::max(1, (count * tickBars + top - 1) / top);
    return f;
}

// The glass's half size for `places` digits.
[[nodiscard]] glm::vec2 glassHalf(int places)
{
    const float digitsHalf = (static_cast<float>(places) * digitPitch - (digitPitch - digitW)) * 0.5f;
    return {digitsHalf + tickGap + tickW + glassMargin, digitH * 0.5f + glassMarginY};
}

// A frame's corners round its middle: a rectangle `h` (half size) with its corners cut `c`, at depth `z`.
using Loop = za::Array<glm::vec3, 8>;
[[nodiscard]] Loop loop(const glm::vec2& h, float c, float z)
{
    return {glm::vec3{h.x, -h.y + c, z},
            glm::vec3{h.x, h.y - c, z},
            glm::vec3{h.x - c, h.y, z},
            glm::vec3{-h.x + c, h.y, z},
            glm::vec3{-h.x, h.y - c, z},
            glm::vec3{-h.x, -h.y + c, z},
            glm::vec3{-h.x + c, -h.y, z},
            glm::vec3{h.x - c, -h.y, z}};
}

// Laying a screen's triangles out in the world: a point of its glass's plane (font pixels) or of its bezel's.
struct Place
{
    glm::vec3               origin;
    glm::mat3               axes; // world from local (each column a world axis, a font pixel long)
    [[nodiscard]] glm::vec3 operator()(const glm::vec3& p) const
    {
        return origin + axes * p;
    }
};

void emissiveTri(const Place& at, const glm::vec3& a, const glm::vec3& b, const glm::vec3& c, const glm::vec3& colour)
{
    const glm::vec4 col{colour, 1.f};
    scratch.batch.pushBack({at(a), {0.f, 0.f}, col});
    scratch.batch.pushBack({at(b), {0.f, 0.f}, col});
    scratch.batch.pushBack({at(c), {0.f, 0.f}, col});
}

void emissiveQuad(const Place&     at,
                  const glm::vec3& a,
                  const glm::vec3& b,
                  const glm::vec3& c,
                  const glm::vec3& d,
                  const glm::vec3& colour)
{
    emissiveTri(at, a, b, c, colour);
    emissiveTri(at, a, c, d, colour);
}

void litTri(const Place&     at,
            const glm::vec3& a,
            const glm::vec3& b,
            const glm::vec3& c,
            const glm::vec3& hint,
            const glm::vec3& albedo,
            const glm::vec3& light)
{
    glm::vec3 n = glm::cross(b - a, c - a);
    if (glm::dot(n, hint) < 0.f)
    {
        n = -n;
    }
    const glm::vec3 w     = glm::normalize(at.axes * n);
    const float     shade = 0.5f + 0.5f * za::max(0.f, glm::dot(w, keyLight)) + 0.12f * za::max(0.f, w.z);
    const glm::vec3 col   = glm::min(albedo * light * shade, glm::vec3{1.f});
    emissiveTri(at, a, b, c, col);
}

// A lit face of the bezel: its colour from its normal (world), turned to face `hint` (local: which way it should face).
void litQuad(const Place&     at,
             const glm::vec3& a,
             const glm::vec3& b,
             const glm::vec3& c,
             const glm::vec3& d,
             const glm::vec3& hint,
             const glm::vec3& albedo,
             const glm::vec3& light)
{
    glm::vec3 n = glm::cross(b - a, d - a);
    if (glm::dot(n, n) < 1e-12f)
    {
        n = glm::cross(c - b, d - b);
    }
    if (glm::dot(n, hint) < 0.f)
    {
        n = -n;
    }
    const glm::vec3 w     = glm::normalize(at.axes * n);
    const float     shade = 0.5f + 0.5f * za::max(0.f, glm::dot(w, keyLight)) + 0.12f * za::max(0.f, w.z);
    const glm::vec3 col   = glm::min(albedo * light * shade, glm::vec3{1.f});
    emissiveQuad(at, a, b, c, d, col);
}

// The band between two loops (`outward`: the band faces away from the middle, else towards it; `out` its share facing
// out of the glass).
void band(const Place& at, const Loop& p, const Loop& q, float outward, float out, const glm::vec3& light)
{
    for (za::SizeT i = 0; i < p.size(); i++)
    {
        const za::SizeT j    = (i + 1) % p.size();
        const glm::vec3 mid  = (p[i] + p[j] + q[i] + q[j]) * 0.25f;
        const glm::vec3 side = glm::dot(glm::vec2{mid}, glm::vec2{mid}) > 0.f
                                   ? glm::vec3{glm::normalize(glm::vec2{mid}), 0.f}
                                   : glm::vec3{0.f};
        litQuad(at, p[i], p[j], q[j], q[i], side * outward + glm::vec3{0.f, 0.f, out}, metal, light);
    }
}

// A rivet's dome: a low octagonal stud at `c` on the bezel's front (depth `z`).
void rivet(const Place& at, const glm::vec2& c, float z, float r, const glm::vec3& light)
{
    constexpr int sides = 8;
    for (int i = 0; i < sides; i++)
    {
        const float     a0 = static_cast<float>(i) * (6.2831853f / sides);
        const float     a1 = static_cast<float>(i + 1) * (6.2831853f / sides);
        const glm::vec2 d0{za::cos(a0), za::sin(a0)}, d1{za::cos(a1), za::sin(a1)};
        const glm::vec3 b0{c + d0 * r, z}, b1{c + d1 * r, z};
        const glm::vec3 t0{c + d0 * (r * 0.55f), z + r * 0.75f}, t1{c + d1 * (r * 0.55f), z + r * 0.75f};
        const glm::vec3 top{c, z + r * 0.85f};
        litQuad(at, b0, b1, t1, t0, glm::vec3{(d0 + d1) * 0.5f, 0.6f}, rivetMetal, light);
        litTri(at, t0, t1, top, glm::vec3{0.f, 0.f, 1.f}, rivetMetal, light);
    }
}

void bezel(const Place& at, const glm::vec2& g, const glm::vec3& light)
{
    constexpr float c      = 0.8f; // the glass's corner cut
    const Loop      lipIn  = loop(g, c, -0.3f);
    const Loop      lipOut = loop(g + glm::vec2{0.7f}, c + 0.3f, 1.3f);
    const Loop      front  = loop(g + glm::vec2{2.9f}, c + 0.6f, 1.3f);
    const Loop      edge   = loop(g + glm::vec2{3.6f}, c + 0.9f, 0.6f);
    const Loop back = loop(g + glm::vec2{3.6f}, c + 0.9f, -6.f); // (deep: a glass tilted on a flat top stays boxed in down to it)
    band(at, lipIn, lipOut, -1.f, 0.6f, light);                  // the inner lip, facing in and out
    band(at, lipOut, front, 0.f, 1.f, light);                    // the front
    band(at, front, edge, 1.f, 1.f, light);                      // the chamfer
    band(at, edge, back, 1.f, 0.f, light);                       // the sides (into the gun)
    for (za::SizeT i = 1; i + 1 < back.size(); i++)
    {
        litTri(at, back[0], back[i], back[i + 1], glm::vec3{0.f, 0.f, -1.f}, metal, light);
    }
    const glm::vec2 r = g + glm::vec2{1.8f};
    for (const glm::vec2 s : {glm::vec2{1.f, 1.f}, glm::vec2{-1.f, 1.f}, glm::vec2{-1.f, -1.f}, glm::vec2{1.f, -1.f}})
    {
        rivet(at, r * s, 1.3f, 0.62f, light);
    }
}

// The glass: a dark face, lighter at its top (a faint sheen), its corners cut as the bezel's opening.
void glass(const Place& at, const glm::vec2& g, const glm::vec3& top, const glm::vec3& bottom)
{
    const Loop      l = loop(g, 0.8f, 0.f);
    const glm::vec3 mid{0.f};
    const glm::vec3 midCol = (top + bottom) * 0.5f;
    for (za::SizeT i = 0; i < l.size(); i++)
    {
        const za::SizeT j    = (i + 1) % l.size();
        const auto      at01 = [&](const glm::vec3& p)
        { return glm::mix(bottom, top, CLAMP(0.f, p.y / (2.f * g.y) + 0.5f, 1.f)); };
        const glm::vec4 cm{midCol, 1.f}, ci{at01(l[i]), 1.f}, cj{at01(l[j]), 1.f};
        scratch.batch.pushBack({at(mid), {0.f, 0.f}, cm});
        scratch.batch.pushBack({at(l[i]), {0.f, 0.f}, ci});
        scratch.batch.pushBack({at(l[j]), {0.f, 0.f}, cj});
    }
}

// A segment from `a` to `b` (a digit's local points): a long hexagon, pointed at its ends.
void segment(const Place& at, glm::vec2 a, glm::vec2 b, const glm::vec2& digit, const glm::vec3& colour)
{
    const glm::vec2 d = glm::normalize(b - a), n{-d.y, d.x};
    a += d * segGap;
    b -= d * segGap;
    const float     h = segT * 0.5f;
    const glm::vec2 p[6]{a, a + d * h + n * h, b - d * h + n * h, b, b - d * h - n * h, a + d * h - n * h};
    glm::vec3       w[6];
    for (int i = 0; i < 6; i++)
    {
        const glm::vec2 q = p[i] + digit;
        w[i]              = glm::vec3{q.x + slant * p[i].y, q.y, inkLift};
    }
    for (int i = 1; i < 5; i++)
    {
        emissiveTri(at, w[0], w[i], w[i + 1], colour);
    }
}

void digit(const Place& at, const glm::vec2& centre, unsigned bits, const glm::vec3& ink, const glm::vec3& ghost)
{
    const float     x = digitW * 0.5f, y = digitH * 0.5f;
    const glm::vec2 ends[7][2] = {{{-x, y}, {x, y}},
                                  {{x, y}, {x, 0.f}},
                                  {{x, 0.f}, {x, -y}},
                                  {{-x, -y}, {x, -y}},
                                  {{-x, 0.f}, {-x, -y}},
                                  {{-x, y}, {-x, 0.f}},
                                  {{-x, 0.f}, {x, 0.f}}};
    for (int s = 0; s < 7; s++)
    {
        segment(at, ends[s][0], ends[s][1], centre, (bits >> s) & 1u ? ink : ghost);
    }
}

void face(const Place& at, const Face& f, const glm::vec2& g)
{
    const glm::vec3& ink   = f.spent ? redInk : amberInk;
    const glm::vec3& ghost = f.spent ? redGhost : amberGhost;
    glass(at, g, f.spent ? redGlassTop : amberGlassTop, f.spent ? redGlassBottom : amberGlassBottom);

    // The digits, right-aligned (the places before the number's ghosts alone); spent: ghosts under the X.
    const float firstX = -(static_cast<float>(f.places - 1) * digitPitch) * 0.5f;
    for (int i = 0; i < f.places; i++)
    {
        const int fromRight = f.places - 1 - i;
        unsigned  bits      = 0;
        if (!f.spent)
        {
            if (f.number < 0)
            {
                bits = fromRight < 2 ? dashSegments : 0u;
            }
            else
            {
                int n = f.number;
                for (int k = 0; k < fromRight; k++)
                {
                    n /= 10;
                }
                bits = n > 0 || fromRight == 0 ? segmentsOf[n % 10] : 0u;
            }
        }
        digit(at, {firstX + static_cast<float>(i) * digitPitch, 0.f}, bits, ink, ghost);
    }

    // The tick bars either side, lit from the bottom up as full as it is.
    const float digitsHalf = (static_cast<float>(f.places) * digitPitch - (digitPitch - digitW)) * 0.5f;
    for (const float side : {-1.f, 1.f})
    {
        const float x0 = side * (digitsHalf + tickGap), x1 = side * (digitsHalf + tickGap + tickW);
        for (int i = 0; i < tickBars; i++)
        {
            const float y = (static_cast<float>(i) - (tickBars - 1) * 0.5f) * tickStep;
            emissiveQuad(at,
                         {x0, y - tickT * 0.5f, inkLift},
                         {x1, y - tickT * 0.5f, inkLift},
                         {x1, y + tickT * 0.5f, inkLift},
                         {x0, y + tickT * 0.5f, inkLift},
                         i < f.ticks ? ink : ghost);
        }
    }

    // Spent: the big X, corner to corner.
    if (f.spent)
    {
        const glm::vec2 h = g - glm::vec2{1.4f};
        for (const float s : {-1.f, 1.f})
        {
            const glm::vec2 a{-h.x, -h.y * s}, b{h.x, h.y * s};
            const glm::vec2 d = glm::normalize(b - a), n = glm::vec2{-d.y, d.x} * 0.85f;
            emissiveQuad(at, {a - n, xLift}, {b - n, xLift + 0.01f * s}, {b + n, xLift + 0.01f * s}, {a + n, xLift}, redInk);
        }
    }
}

[[nodiscard]] glm::mat3 localTurn(const glm::vec3& angles)
{
    // Pitch about the glass's right (its top tipping back, as the screen's own pitch), yaw about its up, roll about
    // its out.
    const float     p = glm::radians(angles.x), y = glm::radians(angles.y), r = glm::radians(angles.z);
    const glm::mat3 pitch{1.f, 0.f, 0.f, 0.f, za::cos(p), -za::sin(p), 0.f, za::sin(p), za::cos(p)};
    const glm::mat3 yaw{za::cos(y), 0.f, za::sin(y), 0.f, 1.f, 0.f, -za::sin(y), 0.f, za::cos(y)};
    const glm::mat3 roll{za::cos(r), za::sin(r), 0.f, -za::sin(r), za::cos(r), 0.f, 0.f, 0.f, 1.f};
    return yaw * pitch * roll;
}

QVR_DEBUG_CMD void test_f()
{
    // vr_oneuse_screen_test <name> full|low|empty [slot]: the main hand's One-Use screen this frame (queued within the
    // last few): its gun's style (and its weapons.txt slot, given), and full (no X, every tick lit, its count at least
    // its full count), low (fewer ticks than full) or empty (red, the X, no ticks, a count of 0). Its count is the
    // hand's ammo counter as queued (queueWeaponText).
    const char* name  = Cmd_Argc() > 1 ? Cmd_Argv(1) : "screen";
    const char* state = Cmd_Argc() > 2 ? Cmd_Argv(2) : "full";
    char        prefix[96];
    q_snprintf(prefix, sizeof(prefix), "oneuse_%s", name);
    testkit::Tally t;
    const Shown&   s = shownBy.get()[HAND_MAIN];
    t.check(s.frame >= 0 && host_framecount - s.frame <= 3, prefix, "the main hand's One-Use screen drawn");
    t.check(s.slot >= 0 && styled(s.slot), prefix, "its weapon's style is One-Use");
    char what[160];
    if (Cmd_Argc() > 3)
    {
        q_snprintf(what, sizeof(what), "its weapon's slot %d is %s", s.slot, Cmd_Argv(3));
        t.check(s.slot == Q_atoi(Cmd_Argv(3)), prefix, what);
    }
    const bool empty = !q_strcasecmp(state, "empty");
    q_snprintf(what, sizeof(what), "%s: shown %d of full %d, ticks %d, spent %d", state, s.shown, s.full, s.ticks, s.spent ? 1 : 0);
    t.check(s.spent == empty && (empty ? s.ticks == 0 && s.count == 0 : s.ticks > 0 && s.count > 0), prefix, what);
    if (!q_strcasecmp(state, "full"))
    {
        t.check(s.ticks == tickBars && s.count >= s.full && s.full > 0, prefix, what);
    }
    else if (!q_strcasecmp(state, "low"))
    {
        t.check(s.ticks < tickBars, prefix, what);
    }
    Con_Printf("%s: slot %d, count %d of %d%s, shows %d, ticks %d, %s\n",
               prefix,
               s.slot,
               s.count,
               s.full,
               s.fuel ? " (fuel)" : "",
               s.shown,
               s.ticks,
               s.spent ? "spent (red X)" : "amber");
    t.verdict(prefix);
}

} // namespace

bool styled(int slot)
{
    return slot >= 0 && weapons::value(slot, Key::WpnTextStyle) == 1.f;
}

void queue(int slot, const glm::vec3& pos, const glm::vec3& angles, bool mirrored, int count, int hand)
{
    if (slot < 0)
    {
        return;
    }
    Queued q;
    q.pos = pos;
    vec3_t av{angles.x, angles.y, angles.z}, f, r, u;
    AngleVectors(av, f, r, u);
    q.right = {r[0], r[1], r[2]};
    q.up    = {u[0], u[1], u[2]};
    q.out   = glm::normalize(glm::cross(q.right, q.up)); // (facing back along the gun: as the CRT screens' glass)
    const float pixel       = 0.1f * weapons::value(slot, Key::WpnTextScale);
    const int   full        = static_cast<int>(weapons::value(slot, Key::WpnTextFull) + 0.5f);
    const bool  fuel        = weapons::value(slot, Key::WpnTextFuel) != 0.f;
    glm::vec3   bezelOffset = weapons::vec(slot, Key::WpnBezelX, Key::WpnBezelY, Key::WpnBezelZ);
    glm::vec3   bezelAngles = weapons::vec(slot, Key::WpnBezelPitch, Key::WpnBezelYaw, Key::WpnBezelRoll);
    const float bezelScale  = weapons::value(slot, Key::WpnBezelScale);
    if (mirrored)
    {
        // (The glass is never mirrored; the bezel keeps its place on the mirrored gun as the CRT screens' offset.)
        bezelOffset.x = -bezelOffset.x;
        bezelAngles.y = -bezelAngles.y;
        bezelAngles.z = -bezelAngles.z;
    }
    const Face screenFace = faceOf(count, full, fuel);
    if (pixel > 0.f)
    {
        q.firstVert       = scratch.batch.size();
        const glm::vec2 g = glassHalf(screenFace.places);
        const glm::mat3 axes{q.right * pixel, q.up * pixel, q.out * pixel};
        face({q.pos, axes}, screenFace, g);
        if (bezelScale > 0.f)
        {
            const glm::mat3 turned = axes * localTurn(bezelAngles) * bezelScale;
            bezel({q.pos + axes * bezelOffset, turned}, g, coil::lightAt(q.pos));
        }
        q.vertCount = scratch.batch.size() - q.firstVert;
    }
    q.seat = CL_SeatIndex();
    scratch.queued.pushBack(q);
    if (hand == HAND_MAIN || hand == HAND_OFF)
    {
        shownBy.get()[static_cast<za::SizeT>(hand)] =
            {.frame = host_framecount,
             .slot  = slot,
             .count = count,
             .full  = full,
             .shown = screenFace.number,
             .ticks = screenFace.ticks,
             .fuel  = fuel,
             .spent = screenFace.spent};
    }
}

void drawOpaque(const glm::mat4& viewProjection)
{
    const int seat  = CL_SeatIndex();
    int       index = 0;
    for (const Queued& q : scratch.queued)
    {
        const int slot = index++; // (seat-shared motion table: keep slot indices distinct across splitscreen seats)
        if (q.seat != seat || q.vertCount == 0)
        {
            continue;
        }
        glm::mat4 now{glm::mat3{q.right, q.up, q.out}};
        now[3] = glm::vec4{q.pos, 1.f};
        gfx::draw(za::Span<const gfx::Vertex>{scratch.batch.data() + q.firstVert, q.vertCount},
                  viewProjection,
                  {.shade        = gfx::Shade::Color,
                   .blend        = gfx::Blend::Opaque,
                   .depthTest    = true,
                   .depthWrite   = true,
                   .flatModelFov = true,
                   .prevFromNow  = text3d::otherScreenMotion(slot, now, &scratch)});
    }
}

void clear()
{
    scratch.queued.clear();
    scratch.batch.clear();
}

void init()
{
    Cmd_AddCommand("vr_oneuse_screen_test", test_f); // vr_oneuse_screen_test <name> full|low|empty
}

} // namespace qvr::oneusescreen
