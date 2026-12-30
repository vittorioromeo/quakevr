// vr_oneusescreen.cpp -- see vr_oneusescreen.hpp.
//
// Everything is laid out in the glass's own plane, in font pixels as the CRT screens' (a pixel is the screen's scale,
// 0.1 * wpntxt_scale world units): x right, y up, z out of the glass towards the reader. The glass is sized by its
// digits (two, three for a fuel gauge or a count of 100 and more) and the tick columns either side; the bezel round it
// is a chamfered frame (an inner lip, a flat front, a chamfered outer edge, its sides sunk 6 pixels behind the glass,
// into the gun) with a rivet in each corner.
//
// All of it is made of hard-edged blocks a font pixel big, as the texels of the guns' skins are: the segments, the
// ticks and the X, the glass's grime, and the bezel's paint (muted browns of Quake's palette: dirt in its corners and
// its inner lip, bare metal at its worn edges, scratches). Each block has one flat colour; the bezel is matt.

#include "vr_oneusescreen.hpp"
#include "q_types.h"
#include "cvar_type.h"
#include "client_seat.h"
#include "mathlib.h"
#include "cmd.h"
#include "console.h"
#include "client.h"
#include "host.h"
#include "glquake.h"
#include "vr_flatplay.hpp"
#include "vr_client_scene.hpp"
#include "vr_coil.hpp"
#include "vr_device.hpp"
#include "vr_gadget.hpp"
#include "vr_gfx.hpp"
#include "vr_glutil.hpp"
#include "vr_hand.hpp"
#include "vr_mem.hpp"
#include "vr_protocol.hpp"
#include "vr_testkit.hpp"
#include "vr_text3d.hpp"
#include "vr_view_internal.hpp"
#include "vr_weapons.hpp"
#include "cvars/vr_cvars_weapon.hpp"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Container/Array.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Floor.hpp"
#include "Zancle/Math/Fmod.hpp"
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

// What a screen shows: the number (-1: "--"), its digits' places, the ticks lit, spent.
struct Face
{
    int  number{0};
    int  places{2};
    int  ticks{0};
    bool spent{false};

    bool operator==(const Face&) const = default;
};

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

struct Queued
{
    glm::vec3 pos{};
    glm::mat3 basis{}; // the glass's axes (unit)
    Face      screen{};
    double    phase{};
    int       hand{-1};
    float     pixel{};
    bool      hasBezel{};
    Place     trim{};
    glm::vec3 light{};
    float     radius{};
    za::SizeT firstVert{0}; // slice in scratch.batch (built by the first eye that can see it)
    za::SizeT vertCount{0};
    int       seat{0};
};

// Each seat draws only its entries. Both eyes can reuse the vertices until clear() ends the frame.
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

constexpr int   tickBars     = 5;   // tick bars each side
constexpr float cell         = 1.f; // a block (font pixels)
constexpr float digitW       = 5.f; // a digit's width and height, a segment a block thick
constexpr float digitH       = 9.f;
constexpr float digitPitch   = 7.f; // a digit's step
constexpr int   tickCells    = 2;   // a tick bar's length (blocks; one thick)
constexpr float tickW        = static_cast<float>(tickCells) * cell;
constexpr float tickStep     = 2.f;
constexpr float tickGap      = 2.f;  // between the digits and a column of ticks
constexpr float glassMargin  = 1.5f; // beyond the ticks to the glass's edge
constexpr float glassMarginY = 2.f;
constexpr float inkLift      = 0.15f; // the digits and ticks over the glass (no fighting for depth)
constexpr float bezelWidth   = 3.6f;
constexpr float bezelDepth   = 6.f;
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
// The bezel's paint, dirtiest to most worn (Quake's browns and greys; lit by the world's light as the gun is), its rust
// and its bare metal.
constexpr za::Array<glm::vec3, 6> paint{glm::vec3{0.075f, 0.062f, 0.048f},
                                        glm::vec3{0.120f, 0.100f, 0.076f},
                                        glm::vec3{0.170f, 0.142f, 0.110f},
                                        glm::vec3{0.215f, 0.184f, 0.143f},
                                        glm::vec3{0.262f, 0.228f, 0.180f},
                                        glm::vec3{0.310f, 0.273f, 0.220f}};
constexpr glm::vec3               rust{0.225f, 0.122f, 0.060f};
constexpr glm::vec3               bareMetal{0.400f, 0.365f, 0.310f};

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

// One layout for the CRT image and the direct geometry (CRT off or the spent X).
struct FacePlane
{
    glm::vec2    half;
    const Place* world;

    void rect(float l, float b, float r, float t, float z, const glm::vec3& colour) const
    {
        if (!world)
        {
            gfx::draw2D::fill(half.x + l, half.y - t, r - l, t - b, colour);
            return;
        }
        const glm::vec4 col{colour, 1.f};
        scratch.batch.reserveMore(4);
        for (const glm::vec3 p : {glm::vec3{l, b, z}, glm::vec3{r, b, z}, glm::vec3{r, t, z}, glm::vec3{l, t, z}})
            scratch.batch.unsafeEmplaceBack(gfx::Vertex{(*world)(p), {}, col});
    }
};

// A block's own random number (0..1), the same every frame.
[[nodiscard]] float blockNoise(int x, int y, int salt)
{
    za::U32 h = static_cast<za::U32>(x) * 374761393u + static_cast<za::U32>(y) * 668265263u +
                static_cast<za::U32>(salt) * 2246822519u;
    h         = (h ^ (h >> 13u)) * 1274126177u;
    h ^= h >> 16u;
    return static_cast<float>(h & 0xFFFFu) / 65535.f;
}

// The bezel shader uses the quad's spare UV and softness components for the face normal.
using Mesh = za::Vector<gfx::Vertex>;
void litQuad(Mesh&            mesh,
             const glm::vec3& a,
             const glm::vec3& b,
             const glm::vec3& c,
             const glm::vec3& d,
             const glm::vec3& n,
             const glm::vec3& paintColour,
             bool             cap = true)
{
    for (const glm::vec3& point : {a, b, c, d})
    {
        mesh.pushBack({point, glm::vec2{n}, {paintColour, cap ? 1.f : 0.f}, n.z});
    }
}

// The bezel's parts, by how they wear.
enum class Part
{
    Lip,     // round the glass: dirt gathers in it
    Front,   // painted: scratched, dirtier towards the corners
    Chamfer, // its edge: worn to the metal here and there
    Side     // into the gun: grimy
};

// The colour of the bezel's block at `c` (font pixels), `corner` 0..1 how near a corner it is.
[[nodiscard]] glm::vec3 blockColour(Part part, const glm::vec3& c, float corner)
{
    const int   x = static_cast<int>(za::floor(c.x)), y = static_cast<int>(za::floor(c.y));
    const int   salt = static_cast<int>(part) * 31 + static_cast<int>(za::floor(c.z * 0.8f)) * 7;
    const float fine = blockNoise(x, y, salt), patch = blockNoise(x >> 2, y >> 2, 5); // (patches of four blocks)
    float       level = 2.1f + patch * 1.6f + fine * 1.3f - corner * 1.7f;
    switch (part)
    {
        case Part::Lip:
            level -= 1.8f;
            break;
        case Part::Front:
            // (scratches: slanted lines a block wide, broken; and chips)
            if ((blockNoise(x * 2 + y * 3, 0, 11) > 0.90f && fine > 0.35f) || fine > 0.965f)
            {
                return bareMetal * (0.8f + 0.2f * patch);
            }
            break;
        case Part::Chamfer:
            if (fine > 0.66f)
            {
                return bareMetal * (0.72f + 0.28f * patch);
            }
            level += 0.5f;
            break;
        case Part::Side:
            level -= 1.f;
            break;
    }
    if (blockNoise(x, y, salt + 77) > 0.93f)
    {
        return rust;
    }
    return paint[static_cast<za::SizeT>(za::clamp(static_cast<int>(level), 0, static_cast<int>(paint.size()) - 1))];
}

// One mesh per digit count. Lights and placement change independently for each gun.
struct Bezels
{
    za::Array<Mesh, 11>            meshes;
    za::Array<gfx::QuadUpload, 11> uploads{};
    auto                           members()
    {
        return mem::list(meshes, uploads);
    }
};
mem::Cache<Bezels> bezels{"oneuse bezels", mem::MapChange};

// The band between two loops, `rows` blocks across (`outward`: the band faces away from the middle, else towards it;
// `out` its share facing out of the glass).
void band(Mesh& mesh, const Loop& p, const Loop& q, float outward, float out, int rows, Part part)
{
    for (za::SizeT i = 0; i < p.size(); i++)
    {
        const za::SizeT j    = (i + 1) % p.size();
        const glm::vec3 mid  = (p[i] + p[j] + q[i] + q[j]) * 0.25f;
        const glm::vec3 side = glm::dot(glm::vec2{mid}, glm::vec2{mid}) > 0.f
                                   ? glm::vec3{glm::normalize(glm::vec2{mid}), 0.f}
                                   : glm::vec3{0.f};
        glm::vec3       n    = glm::cross(p[j] - p[i], q[i] - p[i]);
        if (glm::dot(n, side * outward + glm::vec3{0.f, 0.f, out}) < 0.f)
        {
            n = -n;
        }
        const float     len   = glm::length(q[j] - q[i]);
        const int       cols  = za::max(1, static_cast<int>(len / cell + 0.5f));
        const glm::vec3 along = glm::normalize(q[j] - q[i]);
        const float     inner = glm::dot(p[j] - p[i], along);
        const auto point = [&](int col, int row) // (square to the edge: the blocks stand straight, cut at the corners)
        {
            const float     u    = static_cast<float>(col) / static_cast<float>(cols),
                            v    = static_cast<float>(row) / static_cast<float>(rows);
            const glm::vec3 far  = glm::mix(q[i], q[j], u);
            const float     at0  = za::clamp(glm::dot(far - p[i], along), 0.f, za::max(inner, 0.f));
            const glm::vec3 near = glm::mix(p[i], p[j], inner > 0.f ? at0 / inner : 0.f);
            return glm::mix(near, far, v);
        };
        for (int col = 0; col < cols; col++)
        {
            const float fromEnd = za::min(static_cast<float>(col) + 0.5f, static_cast<float>(cols - col) - 0.5f) * cell;
            const float corner  = za::clamp(1.f - fromEnd / 4.f, 0.f, 1.f);
            for (int row = 0; row < rows; row++)
            {
                const glm::vec3 a = point(col, row), b = point(col + 1, row), c = point(col + 1, row + 1),
                                d = point(col, row + 1);
                litQuad(mesh, a, b, c, d, n, blockColour(part, (a + b + c + d) * 0.25f, corner));
            }
        }
    }
}

// A rivet: a dull square stud at `c` on the bezel's front (depth `z`), `h` its half size.
void rivet(Mesh& mesh, const glm::vec2& c, float z, float h)
{
    const glm::vec2 corner[4]{{-h, -h}, {h, -h}, {h, h}, {-h, h}};
    const float     top = z + h * 0.7f;
    for (int i = 0; i < 4; i++)
    {
        const glm::vec2 a = c + corner[i], b = c + corner[(i + 1) % 4];
        const glm::vec3 n{(corner[i] + corner[(i + 1) % 4]) * 0.5f, 0.f};
        litQuad(mesh, {a, z}, {b, z}, {b, top}, {a, top}, n, paint[0]);
    }

    litQuad(mesh,
            {c + corner[0], top},
            {c + corner[1], top},
            {c + corner[2], top},
            {c + corner[3], top},
            {0.f, 0.f, 1.f},
            paint[4]);
}

void makeBezel(Mesh& mesh, const glm::vec2& g)
{
    constexpr float c = 0.8f;                                                  // the glass's corner cut
    const Loop back  = loop(g + glm::vec2{bezelWidth}, c + 0.9f, -bezelDepth); // Deep enough to enclose a tilted glass.
    const Loop lipIn = loop(g, c, -0.3f);
    const Loop lipOut = loop(g + glm::vec2{0.7f}, c + 0.3f, 1.3f);
    const Loop front  = loop(g + glm::vec2{2.9f}, c + 0.6f, 1.3f);
    const Loop edge   = loop(g + glm::vec2{bezelWidth}, c + 0.9f, 0.6f);
    band(mesh, lipIn, lipOut, -1.f, 0.6f, 1, Part::Lip); // the inner lip, facing in and out
    band(mesh, lipOut, front, 0.f, 1.f, 2, Part::Front); // the front
    band(mesh, front, edge, 1.f, 1.f, 1, Part::Chamfer); // the chamfer
    band(mesh, edge, back, 1.f, 0.f, 4, Part::Side);     // the sides (into the gun)
    for (za::SizeT i = 1; i + 2 < back.size(); i += 2)
    {
        litQuad(mesh, back[0], back[i], back[i + 1], back[i + 2], {0.f, 0.f, -1.f}, paint[1], false);
    }
    const glm::vec2 r = g + glm::vec2{1.8f};
    for (const glm::vec2 s : {glm::vec2{1.f, 1.f}, glm::vec2{-1.f, 1.f}, glm::vec2{-1.f, -1.f}, glm::vec2{1.f, -1.f}})
    {
        rivet(mesh, r * s, 1.3f, 0.6f);
    }
}

// The glass: a dark face in blocks, a little lighter at its top, dirty towards its edges, with smears of dust. Blocks
// of one colour in a row are one quad.
void glass(const FacePlane& at, const glm::vec3& top, const glm::vec3& bottom)
{
    const glm::vec2 g = at.half;
    constexpr glm::vec3 dust{0.060f, 0.050f, 0.036f};
    const int  cols = static_cast<int>(2.f * g.x / cell + 0.5f), rows = static_cast<int>(2.f * g.y / cell + 0.5f);
    const auto kind = [&](int x, int y) // 0 clean, 1 dusty, 2 grime
    {
        const int   edge  = za::min(za::min(x, cols - 1 - x), za::min(y, rows - 1 - y));
        const int   ends  = za::min(x, cols - 1 - x) + za::min(y, rows - 1 - y); // (0 in a corner)
        const float noise = blockNoise(x, y, 3);
        if (ends <= 1 || (ends <= 3 && noise > 0.45f) || (edge == 0 && noise > 0.7f))
        {
            return 2;
        }
        return blockNoise(x - y, 0, 9) > 0.86f && noise > 0.3f ? 1 : 0;
    };
    const auto x0 = [&](int x) { return -g.x + 2.f * g.x * static_cast<float>(x) / static_cast<float>(cols); };
    for (int y = 0; y < rows; y++)
    {
        const float v = static_cast<float>(y) / static_cast<float>(rows - 1);
        const glm::vec3 clean = glm::mix(bottom, top, static_cast<float>(static_cast<int>(v * 3.99f)) / 3.f); // (four steps)
        const float y0 = -g.y + 2.f * g.y * static_cast<float>(y) / static_cast<float>(rows),
                    y1 = y0 + 2.f * g.y / static_cast<float>(rows);
        for (int x = 0; x < cols;)
        {
            const int k   = kind(x, y);
            int       end = x + 1;
            while (end < cols && kind(end, y) == k)
            {
                end++;
            }
            const glm::vec3 colour = k == 0 ? clean : k == 1 ? clean + dust * 0.55f : clean * 0.4f + dust * 0.45f;
            at.rect(x0(x), y0, x0(end), y1, 0.f, colour);
            x = end;
        }
    }
}

// A block of ink, its middle at `c`; lit ones burn a little unevenly.
void inkBlock(const FacePlane& at, const glm::vec2& c, float z, const glm::vec3& colour)
{
    constexpr float h = cell * 0.5f;
    const float uneven = 0.84f +
                         0.16f *
                             blockNoise(static_cast<int>(za::floor(c.x * 2.f)), static_cast<int>(za::floor(c.y * 2.f)), 1);
    at.rect(c.x - h, c.y - h, c.x + h, c.y + h, z, colour * uneven);
}

// A digit: each segment three blocks, and a block in each joint whose segments (all but one of them) are lit.
void digit(const FacePlane& at, const glm::vec2& centre, unsigned bits, const glm::vec3& ink, const glm::vec3& ghost)
{
    // a..g: the middle block, and whether it stands
    constexpr struct
    {
        float x, y;
        bool  upright;
    } segments[7]{{0.f, 4.f, false},
                  {2.f, 2.f, true},
                  {2.f, -2.f, true},
                  {0.f, -4.f, false},
                  {-2.f, -2.f, true},
                  {-2.f, 2.f, true},
                  {0.f, 0.f, false}};
    const auto block = [&](float x, float y, bool lit)
    { inkBlock(at, centre + glm::vec2{x, y} * cell, inkLift, lit ? ink : ghost); };
    for (int s = 0; s < 7; s++)
    {
        const auto& seg = segments[s];
        for (int k = -1; k <= 1; k++)
        {
            const float step = static_cast<float>(k);
            block(seg.x + (seg.upright ? 0.f : step), seg.y + (seg.upright ? step : 0.f), ((bits >> s) & 1u) != 0u);
        }
    }
    // (the joints lit: dark ones are the display's gaps)
    constexpr struct
    {
        float    x, y;
        unsigned of;
    } joints[6]{{-2.f, 4.f, 0x21}, {2.f, 4.f, 0x03}, {-2.f, 0.f, 0x70}, {2.f, 0.f, 0x46}, {-2.f, -4.f, 0x18}, {2.f, -4.f, 0x0C}};
    for (const auto& j : joints)
    {
        const unsigned on = bits & j.of, off = j.of & ~bits;
        if (on != 0u && (on & (on - 1u)) != 0u && (off & (off - 1u)) == 0u)
        {
            block(j.x, j.y, true);
        }
    }
}

void face(const FacePlane& at, const Face& f)
{
    const glm::vec3& ink   = f.spent ? redInk : amberInk;
    const glm::vec3& ghost = f.spent ? redGhost : amberGhost;
    glass(at, f.spent ? redGlassTop : amberGlassTop, f.spent ? redGlassBottom : amberGlassBottom);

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
        for (int i = 0; i < tickBars; i++)
        {
            const float y = (static_cast<float>(i) - (tickBars - 1) * 0.5f) * tickStep;
            for (int k = 0; k < tickCells; k++)
            {
                const float x = side * (digitsHalf + tickGap + (static_cast<float>(k) + 0.5f) * cell);
                inkBlock(at, {x, y}, inkLift, i < f.ticks ? ink * 0.72f : ghost); // (dimmer: the number reads first)
            }
        }
    }

    // Spent: the big X, corner to corner, in steps of a block, two high.
    if (f.spent)
    {
        const glm::vec2 h{at.half.x - 1.5f, at.half.y - 2.f};
        const int       steps = static_cast<int>(2.f * h.x / cell + 0.5f);
        for (int i = 0; i <= steps; i++)
        {
            const float x    = -h.x + static_cast<float>(i) * cell;
            const float rise = za::floor(x / h.x * h.y / cell + 0.5f) * cell;
            for (const float y : {rise, -rise})
            {
                inkBlock(at, {x, y - 0.5f * cell}, xLift, redInk);
                inkBlock(at, {x, y + 0.5f * cell}, xLift, redInk);
            }
        }
    }
}

// Only the readout goes into the image. All eyes and seats showing the same
// digits and ticks can share it, with their own CRT timing on the final quad.
struct Readout
{
    gfx::RenderTarget target;
    Face              face;
    za::U64           used{};
};
struct Images
{
    za::Array<Readout, 32> entries{};
};
mem::Device<Images> images;

[[nodiscard]] gfx::Texture readout(const Face& f, const glm::vec2& half)
{
    const auto frame  = qvk_frame_number();
    Readout*   oldest = nullptr;
    Readout*   same   = nullptr;
    for (auto& image : images.entries)
    {
        if (image.target.tex && image.face == f)
        {
            image.used = frame;
            return image.target.tex;
        }
        // A BEFORE pass must never overwrite an image referenced by this frame.
        if (image.target.tex && image.used == frame)
            continue;
        if (!oldest || image.used < oldest->used)
            oldest = &image;
        if (image.target.tex && image.face.places == f.places && (!same || image.used < same->used))
            same = &image;
    }
    Readout*  image = same ? same : oldest;
    const int w = static_cast<int>(2.f * half.x), h = static_cast<int>(2.f * half.y);
    if (!image || !image->target.ensure(w * 4, h * 4, {.mipmaps = true}, "one-use ammo"))
        return 0;
    gfx::begin2D(image->target, w, h, QVK_BEFORE);
    face({half, nullptr}, f);
    gfx::end2D();
    image->face = f;
    image->used = frame;
    return image->target.tex;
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
    t.check(s.crt == (!empty && vr_weapon_screen_crt.value > 0.f), prefix, "CRT on the amber glass only when enabled");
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
    Con_Printf("%s: slot %d, count %d of %d%s, shows %d, ticks %d, %s, CRT %d glitch %.3f\n",
               prefix,
               s.slot,
               s.count,
               s.full,
               s.fuel ? " (fuel)" : "",
               s.shown,
               s.ticks,
               s.spent ? "spent (red X)" : "amber",
               s.crt ? 1 : 0,
               s.glitch);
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
    q.basis[0] = {r[0], r[1], r[2]};
    q.basis[1] = {u[0], u[1], u[2]};
    q.basis[2] = glm::normalize(glm::cross(q.basis[0], q.basis[1])); // (facing back along the gun: as the CRT screens' glass)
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
    q.screen               = faceOf(count, full, fuel);
    q.hand                 = hand;
    // Keep a held gun's timing stable as other weapons enter and leave the view.
    q.phase                = 1.7 * slot + 3.7 * (hand >= 0 ? hand : 2 + static_cast<int>(scratch.queued.size()));
    q.pixel                = pixel;
    const glm::vec2 g      = glassHalf(q.screen.places);
    float           extent = glm::length(glm::vec3{g, xLift});
    if (pixel > 0.f && bezelScale > 0.f)
    {
        const glm::mat3 axes = q.basis * pixel;
        q.hasBezel           = true;
        q.trim               = {pos + axes * bezelOffset, axes * localTurn(bezelAngles) * bezelScale};
        q.light              = coil::lightAt(pos);
        // Include the deepest corners of the bezel, however it is turned or offset.
        extent = za::max(extent,
                         glm::length(bezelOffset) +
                             bezelScale * glm::length(glm::vec3{g + glm::vec2{bezelWidth}, bezelDepth}));
    }
    q.radius = pixel * extent + 0.1f;
    q.seat   = CL_SeatIndex();
    scratch.queued.pushBack(q);
    if (hand == HAND_MAIN || hand == HAND_OFF)
    {
        shownBy.get()[static_cast<za::SizeT>(hand)] =
            {.frame = host_framecount,
             .slot  = slot,
             .count = count,
             .full  = full,
             .shown = q.screen.number,
             .ticks = q.screen.ticks,
             .fuel  = fuel,
             .spent = q.screen.spent};
    }
}

void drawOpaque(const glm::mat4& viewProjection)
{
    const int seat  = CL_SeatIndex();
    int       index = 0;
    for (Queued& q : scratch.queued)
    {
        const int slot = index++; // (seat-shared motion table: keep slot indices distinct across splitscreen seats)
        if (q.seat != seat || q.pixel <= 0.f)
        {
            continue;
        }
        glm::mat4 now{q.basis};
        now[3]                  = glm::vec4{q.pos, 1.f};
        const glm::mat4* motion = text3d::otherScreenMotion(slot, now, &scratch);
        // The current eye's frustum is only available here. Flat model FOV can extend beyond it.
        if (!flatplay::active())
        {
            vec3_t mins{q.pos.x - q.radius, q.pos.y - q.radius, q.pos.z - q.radius};
            vec3_t maxs{q.pos.x + q.radius, q.pos.y + q.radius, q.pos.z + q.radius};
            if (R_CullBox(mins, maxs))
            {
                continue;
            }
        }
        const gfx::State state{.shade        = gfx::Shade::Color,
                               .blend        = gfx::Blend::Opaque,
                               .depthTest    = true,
                               .depthWrite   = true,
                               .flatModelFov = true,
                               .prevFromNow  = motion};
        const glm::vec2 g = glassHalf(q.screen.places);
        const Place at{q.pos, q.basis * q.pixel};
        const float crt = q.screen.spent ? 0.f : za::clamp(vr_weapon_screen_crt.value, 0.f, 2.f);
        if (const auto texture = crt > 0.f ? readout(q.screen, g) : 0)
        {
            const double clock  = realtime + q.phase;
            const float  glitch = gadget::glitch(clock) * za::min(crt, 1.f);
            gfx::State   screen = state;
            screen.shade        = gfx::Shade::Screen;
            screen.params       = {static_cast<float>(za::fmod(clock, 1000.0)), crt, glitch, gadget::textGlow()};
            screen.screen       = {g * 4.f, 1.f}; // two scanlines per block
            screen.trueColor    = true;
            const glm::vec4   tint{amberInk, 1.f};
            const gfx::Vertex bl{at({-g.x, -g.y, 0.f}), {0.f, 0.f}, tint};
            const gfx::Vertex br{at({g.x, -g.y, 0.f}), {1.f, 0.f}, tint};
            const gfx::Vertex tr{at({g.x, g.y, 0.f}), {1.f, 1.f}, tint};
            const gfx::Vertex tl{at({-g.x, g.y, 0.f}), {0.f, 1.f}, tint};
            const gfx::Vertex quad[]{bl, br, tr, bl, tr, tl};
            gfx::draw(quad, viewProjection, screen, texture);
            if (q.hand == HAND_MAIN || q.hand == HAND_OFF)
            {
                Shown& shown = shownBy.get()[static_cast<za::SizeT>(q.hand)];
                shown.crt    = true;
                shown.glitch = glitch;
            }
        }
        else
        {
            if (!q.vertCount)
            {
                q.firstVert = scratch.batch.size();
                face({g, &at}, q.screen);
                q.vertCount = scratch.batch.size() - q.firstVert;
            }
            gfx::drawQuads(za::Span<const gfx::Vertex>{scratch.batch.data() + q.firstVert, q.vertCount}, viewProjection, state);
        }
        if (q.hasBezel)
        {
            const auto digits = static_cast<za::SizeT>(q.screen.places);
            Mesh&      mesh   = bezels.meshes[digits];
            if (mesh.empty())
                makeBezel(mesh, g);
            glm::mat4 model{q.trim.axes};
            model[3] = {q.trim.origin, 1.f};
            gfx::drawBezel(bezels.uploads[digits], {mesh.data(), mesh.size()}, viewProjection, model, q.light, state);
        }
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
