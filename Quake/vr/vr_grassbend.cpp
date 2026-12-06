// vr_grassbend.cpp -- the grass's bend map (grassv2; vr_grassbend.hpp).

#include "vr_grassbend.hpp"
#include "vr_geom.hpp"

#include "Zancle/Base/BitCast.hpp"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Container/Array.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/Floor.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sqrt.hpp"

#include <glm/geometric.hpp>
#include <glm/packing.hpp>

#include "glquake.h"
#include "sys.h"

namespace qvr::grass::bendmap
{
namespace
{

constexpr int   MASK       = SIZE - 1;
constexpr int   HALF       = SIZE / 2;
constexpr int   TILE       = 16; // texels a dirty tile across
constexpr int   TILES      = SIZE / TILE;
constexpr float PUSH_RANGE = 8.f;    // the push stored as a snorm of this (radians)
constexpr float Z_RANGE    = 8192.f; // the bottom's height stored as a snorm of this (units: 0.25 steps)
constexpr float SWINGS     = 1.5f;   // the decay's swings past upright (vr_grass_spring their share)
// A texel holds what was written for this long before it springs back (grass_vertex_shader's GRASS_HOLD): a body lying
// still is written again only every REFRESH (not each frame: nothing to send), and its grass never starts to rise.
constexpr float HOLD    = 0.15f;
constexpr float REFRESH = 0.075f;
// Circles splatted lately (a still one is skipped till its REFRESH): a hash table's slots, two ways a key (grassjit:
// 1024 slots of one way, a ragdoll pile's ~100 circles nearly always had two on one slot, each splatted every frame,
// pulling the whole pile in with it: 0.2 ms more a frame).
constexpr int RECENT = 4096;
// The frame's shapes' footprints, in cells this many texels across (resolve: a still circle overlapping one splatted
// this frame is splatted too).
constexpr int CELL = 8;
// u/s: a circle slower than this is still (no lean toward where it goes; the same key: a ragdoll lying there creeps a
// little, its speed flickering under 1-2 u/s)
constexpr float STILL_SPEED = 3.f;
constexpr int   CELLS       = SIZE / CELL;

static_assert((SIZE & MASK) == 0, "the bend map's size must be a power of two");

// A shape the frame was given, kept till its end (resolve): which still circles may be skipped is settled over them all.
struct Shape
{
    Circle     circle{};
    glm::vec3  centre{0.f}; // a ring's (splatRing's arguments)
    float      front{0.f};
    float      width{0.f};
    float      maxRadius{0.f};
    float      strength{0.f};
    float      duration{0.f};
    za::U64    key{0};
    za::SizeT  slot{0};
    glm::ivec4 box{0}; // the texels it may touch (world cells: x0 y0 x1 y1)
    bool       ring{false};
    bool       live{false}; // splatted this frame
    bool       twin{false}; // the same as an earlier shape this frame: never splatted
};

// A texel as stored (GL_RGBA32UI): x the push (snorm16 x2), y the crush and the bottom's height (snorm16 x2), z when it
// was written (float bits; 0 nothing), w its spring-back time and its push's vertical reach (half x2).
struct Packed
{
    za::U32 push{0};
    za::U32 crushZ{0};
    za::U32 time{0};
    za::U32 durReach{0};
};
static_assert(sizeof(Packed) == 16, "a bend map texel is 16 bytes");

// A decoded texel (decode).
struct Decoded
{
    glm::vec2 push{0.f};
    float     crush{0.f};
    float     bottomZ{0.f};
    float     dur{0.f};
    float     reach{0.f};
    float     age{-1.f};
};

// A texel this frame's shapes touched: its value before the frame (its decay so far), the shapes' sum.
struct FrameTexel
{
    Decoded old;
    Decoded sum;
    bool    hadOld{false};
};

struct MapState
{
    za::Vector<Packed> texels; // SIZE * SIZE, row-major (y rows), allocated on first use
    za::Vector<Packed> upload; // an upload's rectangle packed tight (uploadRect; kept: no allocation a frame)
    za::Array<za::U8, TILES * TILES> dirty{};
    GLuint                           tex{0};
    glm::ivec2                       centre{0};
    bool                             centred{false};
    float                            now{0.f};
    za::U32                          nowBits{0};
    float                            spring{0.f}; // (the frame's vr_grass_spring: splats compare with decays by it)
    Stats                            stats;
    double                           frameStart{0.0};
    // circles splatted lately (their key, when): one the same again within REFRESH is skipped (its texels still hold)
    za::Array<za::U64, RECENT> recentKey{};
    za::Array<float, RECENT>   recentTime{};
    // the texels this frame's shapes touched: what each held before the frame, and the frame's shapes' sum (combine),
    // in the order first touched; frameIdx each one's texel, frameSlot each texel's place in them plus 1 (0: not
    // touched this frame; SIZE * SIZE, allocated on first use). (pcprof: a lookup by index, not a hash: the frame's end
    // in a fight of 48 monsters went from 1.27 to 1.10 ms)
    za::Vector<FrameTexel> frame;
    za::Vector<za::U32>    frameIdx;
    za::Vector<za::U32>    frameSlot;
    // the frame's shapes (resolve; kept: no allocation a frame) and the cells the splatted ones cover
    za::Vector<Shape>                shapes;
    za::Array<za::U8, CELLS * CELLS> cells{};
    bool                             inFrame{false}; // between frameBegin and frameEnd (else a shape splats at once)
};

// seat-shared: one map round the drawing view (splitscreen seats share the grass and its bends).
MapState map;

[[nodiscard]] za::U32 floatBits(const float f)
{
    return ZA_BIT_CAST(za::U32, f);
}

[[nodiscard]] float bitsFloat(const za::U32 u)
{
    return ZA_BIT_CAST(float, u);
}

// The decay curve (grass_vertex_shader's GrassDecay): 1 when written, easing out to 0 over `dur`, swinging past
// upright by `spring`'s share.
[[nodiscard]] float decay(const float ageWritten, const float dur, const float spring)
{
    const float age = ageWritten - HOLD;
    if (age <= 0.f)
    {
        return 1.f;
    }
    if (age >= dur)
    {
        return 0.f;
    }
    const float f   = age / dur;
    const float rem = 1.f - f;
    return rem * rem * (1.f - spring + spring * za::cos(f * 3.14159265f * 2.f * SWINGS));
}

[[nodiscard]] za::SizeT indexOf(const int cx, const int cy)
{
    return static_cast<za::SizeT>((cy & MASK) * SIZE + (cx & MASK));
}

[[nodiscard]] bool inWindow(const int cx, const int cy)
{
    return map.centred && cx >= map.centre.x - HALF && cx < map.centre.x + HALF && cy >= map.centre.y - HALF &&
           cy < map.centre.y + HALF;
}

void ensureTexture()
{
    if (map.texels.empty())
    {
        map.texels.resize(static_cast<za::SizeT>(SIZE) * SIZE, Packed{});
    }
    if (map.tex != 0)
    {
        return;
    }
    glGenTextures(1, &map.tex);
    GL_BindNative(GL_TEXTURE0, GL_TEXTURE_2D, 0); // (as uploadRect: unit 0 selected)
    GL_BindNative(GL_TEXTURE0, GL_TEXTURE_2D, map.tex);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA32UI, SIZE, SIZE, 0, GL_RGBA_INTEGER, GL_UNSIGNED_INT, map.texels.data());
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    GL_ObjectLabelFunc(GL_TEXTURE, map.tex, -1, "grass bend map"); // (vr_vram_report)
}

// Texels x0..x0+w-1, y0..y0+h-1 (in the texture, no wrap) sent to the GPU from the CPU copy.
void uploadRect(const int x0, const int y0, const int w, const int h)
{
    if (map.tex == 0 || w <= 0 || h <= 0)
    {
        return;
    }
    // (GL_BindNative skips a texture already bound there, unit and all: the null texture first makes it select unit 0,
    // so the upload never lands on another unit's texture, e.g. the shadow atlas the grass binds on unit 4)
    GL_BindNative(GL_TEXTURE0, GL_TEXTURE_2D, 0);
    GL_BindNative(GL_TEXTURE0, GL_TEXTURE_2D, map.tex);
    // The rectangle packed tight first (flatprof 2026-12-05): sent straight from the map's rows with
    // GL_UNPACK_ROW_LENGTH, the driver took 0.2-0.3 ms a call (NVIDIA, this integer format; two calls a frame with
    // your hands in e1m3's grass: 0.2-0.6 ms of CPU a frame); packed, 0.004 ms.
    const za::SizeT rowLen = static_cast<za::SizeT>(w);
    map.upload.resize(rowLen * static_cast<za::SizeT>(h));
    for (int y = 0; y < h; ++y)
    {
        const Packed* from = &map.texels[static_cast<za::SizeT>(y0 + y) * SIZE + static_cast<za::SizeT>(x0)];
        Packed*       to   = &map.upload[static_cast<za::SizeT>(y) * rowLen];
        for (za::SizeT x = 0; x < rowLen; ++x)
        {
            to[x] = from[x];
        }
    }
    glTexSubImage2D(GL_TEXTURE_2D, 0, x0, y0, w, h, GL_RGBA_INTEGER, GL_UNSIGNED_INT, map.upload.data());
    ++map.stats.uploadCalls;
    map.stats.uploadBytes += static_cast<za::U32>(w * h) * static_cast<za::U32>(sizeof(Packed));
}

// The world columns cx0..cx0+n-1 (all rows; n < SIZE) emptied and sent (recentring): at most two rectangles, the run
// wrapping round the texture's edge split in two (gemrev perf 1: a jump of n texels was n uploads, one a column).
void clearColumns(const int cx0, const int n)
{
    for (int i = 0; i < n; ++i)
    {
        const int x = (cx0 + i) & MASK;
        for (int y = 0; y < SIZE; ++y)
        {
            map.texels[static_cast<za::SizeT>(y) * SIZE + static_cast<za::SizeT>(x)] = Packed{};
        }
    }
    const int x0    = cx0 & MASK;
    const int first = za::min(n, SIZE - x0);
    uploadRect(x0, 0, first, SIZE);
    uploadRect(0, 0, n - first, SIZE); // (none if it did not wrap)
    map.stats.clearedTexels += static_cast<za::U32>(n * SIZE);
}

// The world rows cy0..cy0+n-1 (all columns; n < SIZE), the same.
void clearRows(const int cy0, const int n)
{
    for (int i = 0; i < n; ++i)
    {
        const int y = (cy0 + i) & MASK;
        for (int x = 0; x < SIZE; ++x)
        {
            map.texels[static_cast<za::SizeT>(y) * SIZE + static_cast<za::SizeT>(x)] = Packed{};
        }
    }
    const int y0    = cy0 & MASK;
    const int first = za::min(n, SIZE - y0);
    uploadRect(0, y0, SIZE, first);
    uploadRect(0, 0, SIZE, n - first);
    map.stats.clearedTexels += static_cast<za::U32>(n * SIZE);
}

void clearAll()
{
    for (Packed& p : map.texels)
    {
        p = Packed{};
    }
    for (za::U8& d : map.dirty)
    {
        d = 0;
    }
    // (nothing holds now: no circle may be skipped as still on what it wrote before; a map loaded again at the same
    // clock, as vr_grass_test's second e1m3, found its circles' keys there and skipped them all)
    for (za::SizeT i = 0; i < RECENT; ++i)
    {
        map.recentKey[i]  = 0;
        map.recentTime[i] = -1e9f;
    }
    uploadRect(0, 0, SIZE, SIZE);
}

[[nodiscard]] Decoded decode(const Packed& p)
{
    Decoded d;
    if (p.time == 0)
    {
        return d;
    }
    d.push             = glm::unpackSnorm2x16(p.push) * PUSH_RANGE;
    const glm::vec2 cz = glm::unpackSnorm2x16(p.crushZ);
    d.crush            = cz.x;
    d.bottomZ          = cz.y * Z_RANGE;
    const glm::vec2 dr = glm::unpackHalf2x16(p.durReach);
    d.dur              = dr.x;
    d.reach            = dr.y;
    d.age              = map.now - bitsFloat(p.time);
    if (d.age < 0.f || d.age >= d.dur + HOLD)
    {
        d.age = -1.f; // (spent, or from a clock gone back: nothing)
    }
    return d;
}

void writeTexel(const int cx, const int cy, const Decoded& v)
{
    Packed& p  = map.texels[indexOf(cx, cy)];
    p.push     = glm::packSnorm2x16(v.push / PUSH_RANGE);
    p.crushZ   = glm::packSnorm2x16(glm::vec2{za::clamp(v.crush, -1.f, 1.f), v.bottomZ / Z_RANGE});
    p.time     = map.nowBits;
    p.durReach = glm::packHalf2x16(glm::vec2{v.dur, v.reach});
    map.dirty[static_cast<za::SizeT>(((cy & MASK) / TILE) * TILES + (cx & MASK) / TILE)] = 1;
    ++map.stats.writtenTexels;
}

// A shape's mark on a texel. A frame's shapes over one texel add their pushes and keep the most crush (their sum,
// written at the frame's end: finalize). (The texel's old value is kept aside at the frame's first touch: summed onto a
// value carried over from an earlier frame, two still shapes refreshed together added one of them again at each
// refresh, the push growing to its most: bendfix, 2026-12-05.)
void combine(const int       cx,
             const int       cy,
             const glm::vec2 push,
             const float     crush,
             const float     bottomZ,
             const float     reach,
             const float     dur,
             const float     spring)
{
    if (glm::dot(push, push) < 1e-8f && crush <= 0.f)
    {
        return;
    }
    const za::U32 idx = static_cast<za::U32>(indexOf(cx, cy));
    if (map.frameSlot.empty())
    {
        map.frameSlot.resize(static_cast<za::SizeT>(SIZE) * SIZE, 0u);
    }
    const za::U32 slot = map.frameSlot[idx];
    if (slot == 0)
    {
        const Decoded cur = decode(map.texels[idx]);
        FrameTexel    ft;
        ft.hadOld = cur.age >= 0.f;
        if (ft.hadOld)
        {
            const float k = decay(cur.age, cur.dur, spring);
            ft.old        = cur;
            ft.old.push   = k > 0.f ? cur.push * k : glm::vec2{0.f};
            ft.old.crush  = cur.crush * k;
        }
        ft.sum.push    = push;
        ft.sum.crush   = crush;
        ft.sum.bottomZ = bottomZ;
        ft.sum.reach   = reach;
        ft.sum.dur     = dur;
        map.frame.pushBack(ft);
        map.frameIdx.pushBack(idx);
        map.frameSlot[idx] = static_cast<za::U32>(map.frame.size());
        return;
    }
    Decoded& s = map.frame[slot - 1].sum;
    s.push += push;
    // (the most crush's bottom; at a tie the lower one, whatever the shapes' order: two limbs fully crushing a texel at
    // different heights gave whichever came first's)
    s.bottomZ = (crush > s.crush || (crush == s.crush && bottomZ < s.bottomZ)) ? bottomZ : s.bottomZ;
    s.crush   = za::max(s.crush, crush);
    s.reach   = za::max(s.reach, reach);
    s.dur     = za::max(s.dur, dur);
}

// The texels the frame's shapes touched, written: each one's sum against what it held before the frame (its decay so
// far), the stronger of each kept, from now. One that would hold the same as now, written within REFRESH, is left as
// it is (nothing to send: a still pile splatted again with a neighbour each frame, grassjit).
void finalize()
{
    for (za::SizeT i = 0; i < map.frame.size(); ++i)
    {
        const FrameTexel& ft  = map.frame[i];
        const za::U32     idx = map.frameIdx[i];
        const Decoded&    sum = ft.sum;
        Decoded           out = sum;
        if (ft.hadOld)
        {
            const Decoded& old       = ft.old;
            const bool     takePush  = glm::dot(sum.push, sum.push) >= glm::dot(old.push, old.push);
            const bool     takeCrush = sum.crush >= old.crush;
            if (!takePush && !takeCrush)
            {
                continue; // (the old one is stronger: left as it was, ageing on)
            }
            out.push    = takePush ? sum.push : old.push;
            out.crush   = takeCrush ? sum.crush : za::max(old.crush, 0.f);
            out.bottomZ = (!takeCrush && old.crush > 0.f) ? old.bottomZ : sum.bottomZ;
            out.reach   = takePush ? sum.reach : old.reach;
            out.dur     = sum.dur;
        }
        const Packed& p = map.texels[idx];
        if (p.time != 0)
        {
            const float age = map.now - bitsFloat(p.time);
            if (age >= 0.f && age < REFRESH && p.push == glm::packSnorm2x16(out.push / PUSH_RANGE) &&
                p.crushZ == glm::packSnorm2x16(glm::vec2{za::clamp(out.crush, -1.f, 1.f), out.bottomZ / Z_RANGE}) &&
                p.durReach == glm::packHalf2x16(glm::vec2{out.dur, out.reach}))
            {
                continue;
            }
        }
        writeTexel(static_cast<int>(idx % SIZE), static_cast<int>(idx / SIZE), out);
    }
}

} // namespace

void frameBegin(const glm::vec3& view, const float now, const float spring)
{
    map.frameStart = Sys_DoubleTime();
    for (const za::U32 idx : map.frameIdx)
    {
        map.frameSlot[idx] = 0u;
    }
    map.frame.clear();
    map.frameIdx.clear();
    map.shapes.clear();
    map.inFrame = true;
    map.spring  = spring;
    map.stats   = Stats{};
    ensureTexture();
    map.now     = now;
    map.nowBits = floatBits(za::max(now, 1e-4f));
    const glm::ivec2 c{static_cast<int>(za::floor(view.x / TEXEL)), static_cast<int>(za::floor(view.y / TEXEL))};
    if (!map.centred || za::abs(c.x - map.centre.x) >= SIZE || za::abs(c.y - map.centre.y) >= SIZE)
    {
        map.centre  = c;
        map.centred = true;
        clearAll();
        return;
    }
    // Cells entering the window take the texels of those leaving it: emptied (a column or row a texel moved).
    const int dx = c.x - map.centre.x;
    const int dy = c.y - map.centre.y;
    if (dx > 0)
    {
        clearColumns(map.centre.x + HALF, dx);
    }
    else if (dx < 0)
    {
        clearColumns(map.centre.x - HALF + dx, -dx);
    }
    if (dy > 0)
    {
        clearRows(map.centre.y + HALF, dy);
    }
    else if (dy < 0)
    {
        clearRows(map.centre.y - HALF + dy, -dy);
    }
    map.centre = c;
}

namespace
{

[[nodiscard]] int floorDiv(const int v, const int d)
{
    return v >= 0 ? v / d : -((-v + d - 1) / d);
}

// The cells a shape's texels lie in: marked (`mark`), or whether any is marked.
bool cellsOf(const glm::ivec4& box, const bool mark)
{
    const int cx0 = floorDiv(box.x, CELL), cx1 = za::min(floorDiv(box.z, CELL), cx0 + CELLS - 1);
    const int cy0 = floorDiv(box.y, CELL), cy1 = za::min(floorDiv(box.w, CELL), cy0 + CELLS - 1);
    for (int cy = cy0; cy <= cy1; ++cy)
    {
        for (int cx = cx0; cx <= cx1; ++cx)
        {
            za::U8& cell = map.cells[static_cast<za::SizeT>((cy & (CELLS - 1)) * CELLS + (cx & (CELLS - 1)))];
            if (mark)
            {
                cell = 1;
            }
            else if (cell != 0)
            {
                return true;
            }
        }
    }
    return false;
}

[[nodiscard]] glm::ivec4 boxOf(const glm::vec3& centre, const float reach)
{
    return glm::ivec4{static_cast<int>(za::floor((centre.x - reach) / TEXEL)),
                      static_cast<int>(za::floor((centre.y - reach) / TEXEL)),
                      static_cast<int>(za::floor((centre.x + reach) / TEXEL)),
                      static_cast<int>(za::floor((centre.y + reach) / TEXEL))};
}

void drawCircle(const Circle& c)
{
    const float     reachXY = za::max(c.pushRadius, c.footprint * 1.2f);
    const float     vLen    = glm::length(c.vel);
    const glm::vec2 velDir  = vLen > STILL_SPEED ? c.vel / vLen : glm::vec2{0.f};
    const float     toVel   = 0.32f * za::min(vLen / 40.f, 1.f);
    const float     reach   = za::max(c.pushRadius, c.footprint);
    const int       x0      = static_cast<int>(za::floor((c.bottom.x - reachXY) / TEXEL));
    const int       x1      = static_cast<int>(za::floor((c.bottom.x + reachXY) / TEXEL));
    const int       y0      = static_cast<int>(za::floor((c.bottom.y - reachXY) / TEXEL));
    const int       y1      = static_cast<int>(za::floor((c.bottom.y + reachXY) / TEXEL));
    for (int cy = y0; cy <= y1; ++cy)
    {
        for (int cx = x0; cx <= x1; ++cx)
        {
            if (!inWindow(cx, cy))
            {
                continue;
            }
            const glm::vec2 d{(static_cast<float>(cx) + 0.5f) * TEXEL - c.bottom.x,
                              (static_cast<float>(cy) + 0.5f) * TEXEL - c.bottom.y};
            const float     dist = glm::length(d);
            glm::vec2       push{0.f};
            if (dist < c.pushRadius)
            {
                const float falloff = 1.f - geom::smoothstep(c.pushRadius * 0.5f, c.pushRadius, dist);
                glm::vec2   dir     = dist > 0.01f ? d / dist : velDir;
                if (vLen > STILL_SPEED)
                {
                    const glm::vec2 m = dir + (velDir - dir) * toVel;
                    const float     l = glm::length(m);
                    dir               = l > 1e-4f ? m / l : dir;
                }
                push = dir * (falloff * c.push);
            }
            float crush = 0.f;
            if (c.footprint > 0.f)
            {
                crush = c.crush * (1.f - geom::smoothstep(c.footprint * 0.75f, c.footprint * 1.2f, dist));
            }
            combine(cx, cy, push, crush, c.bottom.z, reach, c.duration, map.spring);
        }
    }
}

void drawRing(const glm::vec3& centre,
              const float      front,
              const float      width,
              const float      maxRadius,
              const float      strength,
              const float      duration)
{
    const float outer = za::min(front + width, maxRadius);
    const float inner = za::max(front - width, 0.f);
    const int   x0    = static_cast<int>(za::floor((centre.x - outer) / TEXEL));
    const int   x1    = static_cast<int>(za::floor((centre.x + outer) / TEXEL));
    const int   y0    = static_cast<int>(za::floor((centre.y - outer) / TEXEL));
    const int   y1    = static_cast<int>(za::floor((centre.y + outer) / TEXEL));
    for (int cy = y0; cy <= y1; ++cy)
    {
        for (int cx = x0; cx <= x1; ++cx)
        {
            if (!inWindow(cx, cy))
            {
                continue;
            }
            const glm::vec2 d{(static_cast<float>(cx) + 0.5f) * TEXEL - centre.x,
                              (static_cast<float>(cy) + 0.5f) * TEXEL - centre.y};
            const float     dist = glm::length(d);
            if (dist < inner || dist > outer)
            {
                continue;
            }
            const float ring = 1.f - geom::smoothstep(0.f, width, za::fabs(dist - front));
            const float env  = 1.f - geom::smoothstep(maxRadius * 0.45f, maxRadius, dist);
            if (ring * env <= 0.f)
            {
                continue;
            }
            const glm::vec2 dir = dist > 0.01f ? d / dist : glm::vec2{1.f, 0.f};
            combine(cx, cy, dir * (ring * env * strength * 1.85f), 0.f, centre.z, maxRadius * 0.8f, duration, map.spring);
        }
    }
}

// The frame's shapes splatted (grassjit, 2026-12-05). A circle the same as one splatted within REFRESH (a still body)
// is skipped, its texels still holding, unless it overlaps a shape splatted this frame: then it is splatted too, so a
// texel's sum is always every shape over it. (Skipped alone, a ragdoll's still limbs, each refreshed at its own frame,
// wrote their texels with only some of the limbs: the crush, its bottom and the push changed each frame, the blades
// under a ragdoll jittering for good.) Its refresh then falls in step with the others'.
// The recent table's slot holding the shape's key (its two ways), RECENT if neither.
[[nodiscard]] za::SizeT findRecent(const Shape& s)
{
    const za::SizeT other = s.slot ^ 1u;
    return map.recentKey[s.slot] == s.key ? s.slot : (map.recentKey[other] == s.key ? other : RECENT);
}

// Whether the shape's key was splatted already this frame.
[[nodiscard]] bool splatNow(const Shape& s)
{
    const za::SizeT at = findRecent(s);
    return at < RECENT && map.recentTime[at] == map.now;
}

// The shape splatted now: its key's slot (or the way splatted longer ago) given the time.
void markRecent(const Shape& s)
{
    za::SizeT at = findRecent(s);
    if (at == RECENT)
    {
        const za::SizeT other = s.slot ^ 1u;
        at                    = (map.now - map.recentTime[s.slot] >= map.now - map.recentTime[other]) ? s.slot : other;
    }
    map.recentKey[at]  = s.key;
    map.recentTime[at] = map.now;
}

void resolve()
{
    za::SizeT live = 0;
    for (Shape& s : map.shapes)
    {
        if (s.ring)
        {
            s.live = true;
        }
        else if (splatNow(s))
        {
            s.twin = true; // (the same again this frame: once is enough)
        }
        else
        {
            const za::SizeT at = findRecent(s);
            s.live = !(at < RECENT && map.now - map.recentTime[at] >= 0.f && map.now - map.recentTime[at] < REFRESH);
            if (s.live)
            {
                markRecent(s);
            }
        }
        live += s.live ? 1 : 0;
    }
    if (live > 0 && live < map.shapes.size())
    {
        for (za::U8& c : map.cells)
        {
            c = 0;
        }
        for (const Shape& s : map.shapes)
        {
            if (s.live)
            {
                cellsOf(s.box, true);
            }
        }
        // (over and over: one pulled in may overlap another still one)
        bool more = true;
        while (more)
        {
            more = false;
            for (Shape& s : map.shapes)
            {
                if (!s.live && !s.twin && cellsOf(s.box, false))
                {
                    if (splatNow(s))
                    {
                        s.twin = true; // (a still one's twin pulled in already)
                        continue;
                    }
                    s.live = true;
                    markRecent(s);
                    cellsOf(s.box, true);
                    ++map.stats.pulled;
                    more = true;
                }
            }
        }
    }
    for (const Shape& s : map.shapes)
    {
        if (!s.live)
        {
            ++map.stats.skipped;
        }
        else if (s.ring)
        {
            drawRing(s.centre, s.front, s.width, s.maxRadius, s.strength, s.duration);
        }
        else
        {
            drawCircle(s.circle);
        }
    }
    map.shapes.clear();
    finalize();
}

} // namespace

void splatCircle(const Circle& c)
{
    if (!map.centred)
    {
        return;
    }
    const float reachXY = za::max(c.pushRadius, c.footprint * 1.2f);
    if (reachXY <= 0.f)
    {
        return;
    }
    ++map.stats.shapes;
    const auto q = [](const float v, const float scale)
    { return static_cast<za::U64>(static_cast<za::U32>(static_cast<int>(za::floor(v * scale + 0.5f))) & 0xffffu); };
    // (a body creeping slower than STILL_SPEED is still: its speed's last flickers no new key each frame)
    const glm::vec2 keyVel = glm::length(c.vel) > STILL_SPEED ? c.vel : glm::vec2{0.f};
    Shape           s;
    s.circle = c;
    s.key    = (q(c.bottom.x, 4.f) | q(c.bottom.y, 4.f) << 16 | q(c.bottom.z, 4.f) << 32 |
                q(keyVel.x + keyVel.y * 7.f, 1.f) << 48) ^
               (q(c.pushRadius, 16.f) * 0x9E3779B97F4A7C15ull) ^ (q(c.footprint, 16.f) * 0xC2B2AE3D27D4EB4Full) ^
               (q(c.push * 64.f + c.crush * 4096.f, 1.f) * 0x165667B19E3779F9ull) ^
               (q(c.duration, 64.f) * 0x27D4EB2F165667C5ull);
    s.slot   = static_cast<za::SizeT>((s.key ^ (s.key >> 29) ^ (s.key >> 47)) & (RECENT - 1));
    s.box    = boxOf(c.bottom, reachXY);
    map.shapes.pushBack(s);
    if (!map.inFrame)
    {
        resolve(); // (outside a frame, vr_grass_test's: at once)
    }
}

void splatRing(const glm::vec3& centre,
               const float      front,
               const float      width,
               const float      maxRadius,
               const float      strength,
               const float      duration)
{
    if (!map.centred || front - width > maxRadius)
    {
        return;
    }
    ++map.stats.shapes;
    Shape s;
    s.ring      = true;
    s.centre    = centre;
    s.front     = front;
    s.width     = width;
    s.maxRadius = maxRadius;
    s.strength  = strength;
    s.duration  = duration;
    s.box       = boxOf(centre, za::min(front + width, maxRadius));
    map.shapes.pushBack(s);
    if (!map.inFrame)
    {
        resolve();
    }
}

void frameEnd()
{
    resolve();
    map.inFrame = false;
    // Each tile row's runs of written tiles, one upload a run.
    for (int ty = 0; ty < TILES; ++ty)
    {
        int tx = 0;
        while (tx < TILES)
        {
            if (!map.dirty[static_cast<za::SizeT>(ty * TILES + tx)])
            {
                ++tx;
                continue;
            }
            const int start = tx;
            while (tx < TILES && map.dirty[static_cast<za::SizeT>(ty * TILES + tx)])
            {
                map.dirty[static_cast<za::SizeT>(ty * TILES + tx)] = 0;
                ++tx;
            }
            uploadRect(start * TILE, ty * TILE, (tx - start) * TILE, TILE);
        }
    }
    map.stats.splatMs = (Sys_DoubleTime() - map.frameStart) * 1000.0;
}

void clear()
{
    map.centred = false; // (the next frame empties it all and sends it)
}

void release()
{
    if (map.tex != 0)
    {
        GL_DeleteNativeTexture(map.tex);
        map.tex = 0;
    }
    map.texels    = za::Vector<Packed>{};
    map.upload    = za::Vector<Packed>{};
    map.shapes    = za::Vector<Shape>{};
    map.inFrame   = false;
    map.frame     = {};
    map.frameIdx  = {};
    map.frameSlot = {};
    map.centred   = false;
    for (za::U8& d : map.dirty)
    {
        d = 0;
    }
}

unsigned texture()
{
    return map.tex;
}

bool live()
{
    return map.tex != 0 && map.centred;
}

glm::vec4 uniform0()
{
    return glm::vec4{TEXEL, static_cast<float>(SIZE), static_cast<float>(map.centre.x), static_cast<float>(map.centre.y)};
}

glm::vec2 fadeSpan()
{
    const float end = static_cast<float>(HALF - 2) * TEXEL;
    return glm::vec2{end * 0.8f, end};
}

const Stats& stats()
{
    return map.stats;
}

za::U32 activeTexels()
{
    za::U32 n = 0;
    for (const Packed& p : map.texels)
    {
        if (p.time != 0 && decode(p).age >= 0.f)
        {
            ++n;
        }
    }
    return n;
}

za::U32 bytes()
{
    const za::U32 one = static_cast<za::U32>(SIZE * SIZE * sizeof(Packed));
    return (map.texels.empty() ? 0u : one) + (map.tex != 0 ? one : 0u);
}

Texel read(const glm::vec3& p, const float spring)
{
    Texel     t;
    const int cx = static_cast<int>(za::floor(p.x / TEXEL));
    const int cy = static_cast<int>(za::floor(p.y / TEXEL));
    if (map.texels.empty() || !inWindow(cx, cy))
    {
        return t;
    }
    const Decoded d = decode(map.texels[indexOf(cx, cy)]);
    if (d.age < 0.f)
    {
        return t;
    }
    const float k = decay(d.age, d.dur, spring);
    t.push        = d.push * k;
    t.crush       = d.crush * k;
    t.bottomZ     = d.bottomZ;
    t.reach       = d.reach;
    t.age         = d.age;
    return t;
}

} // namespace qvr::grass::bendmap
