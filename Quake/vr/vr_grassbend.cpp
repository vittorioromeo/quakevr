// vr_grassbend.cpp -- the grass's bend map (grassv2; vr_grassbend.hpp).

#include "vr_grassbend.hpp"
#include "vr_geom.hpp"
#include "vr_seat_dispatch.hpp"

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
#include "console.h"
#include "sys.h"
#include "vr_jobs.hpp"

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
    bool    movingContact{false};
};

// jobpool (perf2 item 3's design): the texture's rows split in BANDS bands of whole tile rows, splatted on the job pool
// a band a job. Each band runs every live shape in order over its own rows only (a texel's sum: the same shapes in the
// same order, the same floats) into its own list of the texels touched (frameSlot holds the index in its band's list
// plus 1: a texel's row is one band's, so no two jobs touch one slot), then writes them (writeTexel: its rows' texels
// and its tile rows' dirty bytes). One band of every row is the single pass it was (vr_grass_bend_verify's reference).
// jobpool3: a band is BAND_ROWS rows, and only the bands a live shape covers run, the most work first (its shapes'
// box texels on its rows: resolve), each running only the shapes over it (covers). A fight's shapes lie in a few rows:
// with 32-row bands in a fixed order one band held most of them, and the caller waited for it (combat_48: 0.47 ms of
// the 0.51 a frame). A band shares its tile row with others, so it notes the tiles it wrote (dirtyTiles), set after
// the join. Which thread runs a band, and when, changes no texel.
constexpr int BAND_ROWS = 4;
constexpr int BANDS     = SIZE / BAND_ROWS;
static_assert(TILE % BAND_ROWS == 0 && BANDS <= 256 && TILES <= 32, "a band within a tile row; bandOrder, dirtyTiles");
// A frame whose live shapes' boxes cover fewer texels than this splats its bands on the caller (the same bands, in
// order): a split costs the caller ~20-40 us of start-up (vr_jobs_sites), a texel ~20 ns.
constexpr za::U32 SPLIT_TEXELS = 4096;

struct Band
{
    int                    rowLo{0}; // its texture rows: [rowLo, rowHi)
    int                    rowHi{0};
    za::U32                dirtyTiles{0}; // the tiles of its tile row it wrote, a bit each (a band: set after the join)
    za::Vector<FrameTexel> frame;         // the texels its rows' shapes touched, in the order first touched
    za::Vector<za::U32>    frameIdx;
    za::U32                written{0}; // texels written (the frame's stats: summed after)
};

struct MapState
{
    za::Vector<Packed> texels; // SIZE * SIZE, row-major (y rows), allocated on first use
    za::Vector<Packed> upload; // an upload's rectangle packed tight (uploadRect; kept: no allocation a frame)
    za::Array<za::U8, TILES * TILES> dirty{};
    GLuint                           tex{0};
    glm::ivec2                       centre{0};
    bool                             centred{false};
    bool                             frozen{false};
    float                            now{0.f};
    float                            contactResponse{0.f};
    za::U32                          nowBits{0};
    float                            spring{0.f}; // (the frame's vr_grass_spring: splats compare with decays by it)
    Stats                            stats;
    double                           frameStart{0.0};
    // circles splatted lately (their key, when): one the same again within REFRESH is skipped (its texels still hold)
    za::Array<za::U64, RECENT> recentKey{};
    za::Array<float, RECENT>   recentTime{};
    // the texels this frame's shapes touched: what each held before the frame, and the frame's shapes' sum (combine),
    // in each band's list in the order first touched; frameIdx each one's texel, frameSlot each texel's place in its
    // band's list plus 1 (0: not touched this frame; SIZE * SIZE, allocated on first use). (pcprof: a lookup by index,
    // not a hash: the frame's end in a fight of 48 monsters went from 1.27 to 1.10 ms)
    za::Array<Band, BANDS> bands;
    Band                   whole; // (every row: vr_grass_bend_verify's reference)
    // the frame's work a band (its live shapes' box texels on its rows) and the bands to run, the most work first
    za::Array<za::U32, BANDS> bandWork{};
    za::Array<za::U8, BANDS>  bandOrder{};
    za::SizeT                 bandsToRun{0};
    za::Vector<za::U32>       frameSlot;
    // vr_grass_bend_verify: frames left to check, checked, texels that differed, the reference's texels
    int                              verifyLeft{0};
    int                              verifyFrames{0};
    za::U32                          verifyDiffer{0};
    za::U32                          verifyTexels{0};
    za::Vector<Packed>               verifyBefore, verifyRef;
    za::Array<za::U8, TILES * TILES> verifyDirty{};
    // the frame's shapes (resolve; kept: no allocation a frame) and the cells the splatted ones cover
    za::Vector<Shape>                shapes;
    za::Vector<Shape>                lastShapes; // the last whole frame's (printShapesOver)
    za::Array<za::U8, CELLS * CELLS> cells{};
    bool                             inFrame{false}; // between frameBegin and frameEnd (else a shape splats at once)
};

// One slot per local view. The texture and large buffers are lazy.
// Pass the map explicitly through the parallel splat: workers never read the active seat.
seat::PerSeat<za::UniquePtr<MapState>, seat::Lifetime::Managed, seat::Replication::Local> windows; // seat-shared: one map per seat
MapState& windowFor(const SeatCtx& ctx)
{
    auto& data = windows.get(ctx);
    if (!data)
        data = za::makeUnique<MapState>();
    return *data;
}
[[nodiscard]] MapState& window()
{
    return windowFor(seat::currentCtx());
}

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
    return rem * rem * (1.f + 2.f * f) * (1.f - spring + spring * za::cos(f * 3.14159265f * 2.f * SWINGS));
}

[[nodiscard]] za::SizeT indexOf(const int cx, const int cy)
{
    return static_cast<za::SizeT>((cy & MASK) * SIZE + (cx & MASK));
}

[[nodiscard]] bool inWindow(MapState& map, const int cx, const int cy)
{
    return map.centred && cx >= map.centre.x - HALF && cx < map.centre.x + HALF && cy >= map.centre.y - HALF &&
           cy < map.centre.y + HALF;
}

void ensureTexture()
{
    MapState& map = window();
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
    MapState& map = window();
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
    MapState& map = window();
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
    MapState& map = window();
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
    MapState& map = window();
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

[[nodiscard]] Decoded decode(MapState& map, const Packed& p)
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

void writeTexel(MapState& map, Band& band, const int cx, const int cy, const Decoded& v)
{
    Packed& p  = map.texels[indexOf(cx, cy)];
    p.push     = glm::packSnorm2x16(v.push / PUSH_RANGE);
    p.crushZ   = glm::packSnorm2x16(glm::vec2{za::clamp(v.crush, -1.f, 1.f), v.bottomZ / Z_RANGE});
    p.time     = map.nowBits;
    p.durReach = glm::packHalf2x16(glm::vec2{v.dur, v.reach});
    if (band.rowHi - band.rowLo <= TILE)
    {
        band.dirtyTiles |= 1u << ((cx & MASK) / TILE); // (its tile row's: shared with other bands, set after the join)
    }
    else
    {
        map.dirty[static_cast<za::SizeT>(((cy & MASK) / TILE) * TILES + (cx & MASK) / TILE)] = 1; // (the whole map's)
    }
    ++band.written;
}

// A shape's mark on a texel. A frame's shapes over one texel add their pushes and keep the most crush (their sum,
// written at the frame's end: finalize). (The texel's old value is kept aside at the frame's first touch: summed onto a
// value carried over from an earlier frame, two still shapes refreshed together added one of them again at each
// refresh, the push growing to its most: bendfix, 2026-12-05.)
// (Into `band`'s list: the texel's row is the band's; frameSlot sized before: resolve.)
void combine(MapState&       map,
             Band&           band,
             const int       cx,
             const int       cy,
             const glm::vec2 push,
             const float     crush,
             const float     bottomZ,
             const float     reach,
             const float     dur,
             const float     spring,
             const bool      movingContact = false)
{
    if (glm::dot(push, push) < 1e-8f && crush <= 0.f)
    {
        return;
    }
    const za::U32 idx  = static_cast<za::U32>(indexOf(cx, cy));
    const za::U32 slot = map.frameSlot[idx];
    if (slot == 0)
    {
        const Decoded cur = decode(map, map.texels[idx]);
        FrameTexel    ft;
        ft.hadOld = cur.age >= 0.f;
        if (ft.hadOld)
        {
            const float k = decay(cur.age, cur.dur, spring);
            ft.old        = cur;
            ft.old.push   = k > 0.f ? cur.push * k : glm::vec2{0.f};
            ft.old.crush  = cur.crush * k;
        }
        ft.movingContact = movingContact;
        ft.sum.push      = push;
        ft.sum.crush     = crush;
        ft.sum.bottomZ   = bottomZ;
        ft.sum.reach     = reach;
        ft.sum.dur       = dur;
        band.frame.pushBack(ft);
        band.frameIdx.pushBack(idx);
        map.frameSlot[idx] = static_cast<za::U32>(band.frame.size());
        return;
    }
    FrameTexel& ft = band.frame[slot - 1];
    ft.movingContact |= movingContact;
    Decoded& s = ft.sum;
    s.push += push;
    // (the most crush's bottom; at a tie the lower one, whatever the shapes' order: two limbs fully crushing a texel at
    // different heights gave whichever came first's)
    s.bottomZ = (crush > s.crush || (crush == s.crush && bottomZ < s.bottomZ)) ? bottomZ : s.bottomZ;
    s.crush   = za::max(s.crush, crush);
    s.reach   = s.reach < 0.f && reach < 0.f ? za::min(s.reach, reach) : za::max(s.reach, reach);
    s.dur     = za::max(s.dur, dur);
}

// The texels the frame's shapes touched, written: each one's sum against what it held before the frame (its decay so
// far), the stronger of each kept, from now. One that would hold the same as now, written within REFRESH, is left as
// it is (nothing to send: a still pile splatted again with a neighbour each frame, grassjit).
void finalize(MapState& map, Band& band)
{
    for (za::SizeT i = 0; i < band.frame.size(); ++i)
    {
        const FrameTexel& ft  = band.frame[i];
        const za::U32     idx = band.frameIdx[i];
        const Decoded&    sum = ft.sum;
        Decoded           out = sum;
        if (ft.hadOld)
        {
            const Decoded& old = ft.old;
            // A lifted prop should leave its imprint on the ground, not take it up with it (only for crushing shapes,
            // so hand swipes passing above recently stepped-on grass still bend the blades).
            const bool contact = sum.reach < 0.f;
            if (contact && sum.crush > 0.f && old.crush > 0.1f && sum.bottomZ > old.bottomZ + 1.f)
            {
                continue;
            }
            // The strongest bend alone latches a blade to the first stroke until the opposite
            // stroke overtakes it. Start turning as soon as the contact pushes back.
            const bool reverse   = contact && glm::dot(sum.push, old.push) < -0.01f;
            const bool takePush  = reverse || glm::dot(sum.push, sum.push) >= glm::dot(old.push, old.push);
            const bool takeCrush = sum.crush >= old.crush;
            if (!takePush && !takeCrush)
            {
                continue; // (the old one is stronger: left as it was, ageing on)
            }
            out.push    = takePush ? sum.push : old.push;
            out.crush   = takeCrush ? sum.crush : za::max(old.crush, 0.f);
            out.bottomZ = (!takeCrush && old.crush > 0.f) ? old.bottomZ : sum.bottomZ;
            out.reach   = takePush ? sum.reach : old.reach;
            out.dur     = sum.dur;
            // A moving foot (or several crossing fingers) may replace an equally strong bend facing another
            // way. Ease toward the new contact over a few frames. Use the actual time since this cell changed:
            // a still circle can skip frames, and must settle completely on its next refresh.
            // A moving contact can revisit on the same side after REFRESH, before reversing.
            if (map.inFrame && old.age > 0.f && (old.age < REFRESH || reverse || ft.movingContact))
            {
                const float f = old.age * 85.f;
                // A returning swipe can reach the same blade after several untouched frames.
                // Integrate this frame of new contact, not the age of the old stroke.
                const float response = contact ? map.contactResponse : 1.f - 1.f / (1.f + f + 0.5f * f * f);
                out.push             = old.push + (out.push - old.push) * response;
                // On renewed pressure an already flattened blade cannot spring upright as
                // two opposing pushes cancel. Keep the gradual onset for an untouched blade.
                const float slack    = reverse ? 1.f - za::max(0.f, old.crush) : 1.f;
                const float pressure = reverse ? 1.f - (1.f - response) * slack * slack : response;
                out.crush            = old.crush + (out.crush - old.crush) * pressure;
            }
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
        writeTexel(map, band, static_cast<int>(idx % SIZE), static_cast<int>(idx / SIZE), out);
    }
}

// A band's touched texels forgotten (frameSlot back to 0, its lists emptied).
void forget(MapState& map, Band& band)
{
    for (const za::U32 idx : band.frameIdx)
    {
        map.frameSlot[idx] = 0u;
    }
    band.frame.clear();
    band.frameIdx.clear();
}

} // namespace

static void releaseWindow(MapState& map);

void frameBegin(const glm::vec3& view, const float now, const float spring)
{
    MapState& map = window();
    if (seat::current().index == 0)
    {
        windows.forEachStored([](int i, za::UniquePtr<MapState>& other)
        {
            if (i && other && !seat::plays(i))
            {
                releaseWindow(*other);
                other = {};
            }
        });
    }
    map.frameStart = Sys_DoubleTime();
    for (Band& band : map.bands)
    {
        forget(map, band);
    }
    map.shapes.clear();
    map.inFrame = true;
    map.spring  = spring;
    map.stats   = Stats{};
    ensureTexture();
    const float dt      = za::clamp(now - map.now, 0.f, 0.1f);
    map.frozen          = map.centred && now == map.now;
    map.contactResponse = dt / (0.030f + dt);
    map.now             = now;
    map.nowBits         = floatBits(za::max(now, 1e-4f));
    const glm::ivec2 c{static_cast<int>(za::floor(view.x / TEXEL)), static_cast<int>(za::floor(view.y / TEXEL))};
    if (!map.centred || za::abs(c.x - map.centre.x) >= SIZE || za::abs(c.y - map.centre.y) >= SIZE)
    {
        map.centre  = c;
        map.centred = true;
        map.frozen  = false;
        clearAll();
        return;
    }
    // Cells entering the window take the texels of those leaving it: emptied (a column or row a texel moved).
    const int dx = c.x - map.centre.x;
    const int dy = c.y - map.centre.y;
    if (dx != 0 || dy != 0)
    {
        map.frozen = false;
    }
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
bool cellsOf(MapState& map, const glm::ivec4& box, const bool mark)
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

// (A texture row in the band.)
[[nodiscard]] bool inBand(const Band& band, const int cy)
{
    const int row = cy & MASK;
    return row >= band.rowLo && row < band.rowHi;
}

void drawCircle(MapState& map, Band& band, const Circle& c)
{
    const float     reachXY = za::max(c.pushRadius, c.footprint * 1.2f);
    const float     vLen    = glm::length(c.vel);
    const glm::vec2 velDir  = vLen > STILL_SPEED ? c.vel / vLen : glm::vec2{0.f};
    const float     toVel   = 0.55f * geom::smoothstep(STILL_SPEED, 68.f, vLen);
    // Preserve radial support under a stationary body. Open the soft centre as it sweeps across the grass.
    const float core  = za::max(0.25f, c.pushRadius * (0.76f * toVel));
    const float reach = (c.brushTips ? -1.f : 1.f) * za::max(c.verticalReach, za::max(c.pushRadius, c.footprint));
    const int   x0    = static_cast<int>(za::floor((c.bottom.x - reachXY) / TEXEL));
    const int   x1    = static_cast<int>(za::floor((c.bottom.x + reachXY) / TEXEL));
    const int   y0    = static_cast<int>(za::floor((c.bottom.y - reachXY) / TEXEL));
    const int   y1    = static_cast<int>(za::floor((c.bottom.y + reachXY) / TEXEL));
    for (int cy = y0; cy <= y1; ++cy)
    {
        if (!inBand(band, cy))
        {
            continue;
        }
        for (int cx = x0; cx <= x1; ++cx)
        {
            if (!inWindow(map, cx, cy))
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
                // Keep the side of a sweep pushing outward. Across the centre the radial component
                // crosses zero continuously and the moving contact combs the grass along its travel.
                const glm::vec2 radial = d / za::max(dist, core);
                const glm::vec2 dir    = radial + velDir * (toVel * (1.f - glm::dot(radial, velDir)));
                push                   = dir * (falloff * c.push / za::max(1.f, glm::length(dir)));
            }
            float crush = 0.f;
            if (c.footprint > 0.f)
            {
                crush = c.crush * (1.f - geom::smoothstep(c.footprint * 0.75f, c.footprint * 1.2f, dist));
            }
            combine(map, band, cx, cy, push, crush, c.bottom.z, reach, c.duration, map.spring, c.brushTips && vLen > STILL_SPEED);
        }
    }
}

void drawRing(MapState&        map,
              Band&            band,
              const glm::vec3& centre,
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
        if (!inBand(band, cy))
        {
            continue;
        }
        for (int cx = x0; cx <= x1; ++cx)
        {
            if (!inWindow(map, cx, cy))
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
            combine(map, band, cx, cy, dir * (ring * env * strength * 1.85f), 0.f, centre.z, maxRadius * 0.8f, duration, map.spring);
        }
    }
}

// The frame's shapes splatted (grassjit, 2026-12-05). A circle the same as one splatted within REFRESH (a still body)
// is skipped, its texels still holding, unless it overlaps a shape splatted this frame: then it is splatted too, so a
// texel's sum is always every shape over it. (Skipped alone, a ragdoll's still limbs, each refreshed at its own frame,
// wrote their texels with only some of the limbs: the crush, its bottom and the push changed each frame, the blades
// under a ragdoll jittering for good.) Its refresh then falls in step with the others'.
// The recent table's slot holding the shape's key (its two ways), RECENT if neither.
[[nodiscard]] za::SizeT findRecent(MapState& map, const Shape& s)
{
    const za::SizeT other = s.slot ^ 1u;
    return map.recentKey[s.slot] == s.key ? s.slot : (map.recentKey[other] == s.key ? other : RECENT);
}

// Whether the shape's key was splatted already this frame.
[[nodiscard]] bool splatNow(MapState& map, const Shape& s)
{
    const za::SizeT at = findRecent(map, s);
    return at < RECENT && map.recentTime[at] == map.now;
}

// The shape splatted now: its key's slot (or the way splatted longer ago) given the time.
void markRecent(MapState& map, const Shape& s)
{
    za::SizeT at = findRecent(map, s);
    if (at == RECENT)
    {
        const za::SizeT other = s.slot ^ 1u;
        at                    = (map.now - map.recentTime[s.slot] >= map.now - map.recentTime[other]) ? s.slot : other;
    }
    map.recentKey[at]  = s.key;
    map.recentTime[at] = map.now;
}

jobs::Site bandsSite{"grass bend map bands"}; // seat-shared: the call site's counters (vr_jobs_sites)

// Whether the shape's box's rows meet the band's (texture rows: they wrap, as indexOf's).
[[nodiscard]] bool covers(const Shape& s, const Band& band)
{
    const int h = s.box.w - s.box.y + 1;
    if (h >= SIZE || band.rowHi - band.rowLo >= SIZE)
    {
        return true;
    }
    const int a = s.box.y & MASK;
    return ((band.rowLo - a) & MASK) < h || ((a - band.rowLo) & MASK) < band.rowHi - band.rowLo;
}

// The frame's live shapes over the band's rows, in order, then its texels written.
void splatBand(MapState& map, Band& band)
{
    for (const Shape& s : map.shapes)
    {
        if (!s.live || !covers(s, band))
        {
            continue;
        }
        if (s.ring)
        {
            drawRing(map, band, s.centre, s.front, s.width, s.maxRadius, s.strength, s.duration);
        }
        else
        {
            drawCircle(map, band, s.circle);
        }
    }
    finalize(map, band);
}

void initBands()
{
    MapState& map = window();
    for (int b = 0; b < BANDS; ++b)
    {
        map.bands[static_cast<za::SizeT>(b)].rowLo = b * BAND_ROWS;
        map.bands[static_cast<za::SizeT>(b)].rowHi = (b + 1) * BAND_ROWS;
    }
    map.whole.rowLo = 0;
    map.whole.rowHi = SIZE;
}

// vr_grass_bend_verify: the frame splatted first as one band of every row on this thread (the single pass it was), its
// texels kept aside and the map put back as it was before it.
void verifyReference()
{
    MapState& map    = window();
    map.verifyBefore = map.texels;
    map.verifyDirty  = map.dirty;
    splatBand(map, map.whole);
    map.verifyRef = map.texels;
    map.verifyTexels += map.whole.written;
    map.whole.written = 0;
    forget(map, map.whole);
    map.texels = map.verifyBefore;
    map.dirty  = map.verifyDirty;
}

// ... then the bands' texels compared with it; the verdict after the last frame.
void verifyCompare()
{
    MapState& map    = window();
    za::U32   differ = 0;
    for (za::SizeT i = 0; i < map.texels.size(); ++i)
    {
        const Packed& a = map.texels[i];
        const Packed& b = map.verifyRef[i];
        differ += (a.push != b.push || a.crushZ != b.crushZ || a.time != b.time || a.durReach != b.durReach) ? 1u : 0u;
    }
    map.verifyDiffer += differ;
    ++map.verifyFrames;
    if (--map.verifyLeft > 0)
    {
        return;
    }
    Con_Printf("vr_grass_bend_verify: %d frames, %u texels written by the single pass, %u differ in the bands' map: %s\n",
               map.verifyFrames,
               map.verifyTexels,
               map.verifyDiffer,
               map.verifyDiffer == 0 && map.verifyTexels > 0 ? "PASS" : "FAIL");
    map.verifyBefore = za::Vector<Packed>{};
    map.verifyRef    = za::Vector<Packed>{};
}

void resolve()
{
    MapState& map = window();
    if (map.bands[0].rowHi == 0)
    {
        initBands();
    }
    za::SizeT live = 0;
    for (Shape& s : map.shapes)
    {
        if (s.ring)
        {
            s.live = true;
        }
        else if (splatNow(map, s))
        {
            s.twin = true; // (the same again this frame: once is enough)
        }
        else
        {
            const za::SizeT at = findRecent(map, s);
            s.live = !(at < RECENT && map.now - map.recentTime[at] >= 0.f && map.now - map.recentTime[at] < REFRESH);
            if (s.live)
            {
                markRecent(map, s);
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
                cellsOf(map, s.box, true);
            }
        }
        // (over and over: one pulled in may overlap another still one)
        bool more = true;
        while (more)
        {
            more = false;
            for (Shape& s : map.shapes)
            {
                if (!s.live && !s.twin && cellsOf(map, s.box, false))
                {
                    if (splatNow(map, s))
                    {
                        s.twin = true; // (a still one's twin pulled in already)
                        continue;
                    }
                    s.live = true;
                    markRecent(map, s);
                    cellsOf(map, s.box, true);
                    ++map.stats.pulled;
                    more = true;
                }
            }
        }
    }
    za::U32 texels = 0; // (the live shapes' boxes: whether to split)
    map.bandWork.fill(0u);
    for (Shape& s : map.shapes)
    {
        if (!s.live)
        {
            ++map.stats.skipped;
            continue;
        }
        const za::U32 w = static_cast<za::U32>(za::clamp(s.box.z - s.box.x + 1, 0, SIZE));
        const int     h = za::clamp(s.box.w - s.box.y + 1, 0, SIZE);
        texels += w * static_cast<za::U32>(h);
        // (its rows' bands: the texture's rows wrap, as indexOf's)
        for (int y = s.box.y; y < s.box.y + h; ++y)
        {
            map.bandWork[static_cast<za::SizeT>((y & MASK) / BAND_ROWS)] += w;
        }
    }
    // (the bands with work, the most first; at a tie the lower: an insertion sort of at most BANDS)
    map.bandsToRun = 0;
    for (int b = 0; b < BANDS; ++b)
    {
        const za::U32 work = map.bandWork[static_cast<za::SizeT>(b)];
        if (work == 0)
        {
            continue;
        }
        za::SizeT at = map.bandsToRun++;
        for (; at > 0 && map.bandWork[map.bandOrder[at - 1]] < work; --at)
        {
            map.bandOrder[at] = map.bandOrder[at - 1];
        }
        map.bandOrder[at] = static_cast<za::U8>(b);
    }
    if (map.frameSlot.empty())
    {
        map.frameSlot.resize(static_cast<za::SizeT>(SIZE) * SIZE, 0u);
    }
    const bool verify = map.verifyLeft > 0 && map.inFrame;
    if (verify)
    {
        verifyReference();
    }
    jobs::parallelFor(bandsSite,
                      map.bandsToRun,
                      1,
                      [&map](const za::SizeT begin, const za::SizeT end)
    {
        for (za::SizeT i = begin; i < end; ++i)
        {
            splatBand(map, map.bands[map.bandOrder[i]]);
        }
    },
                      texels >= SPLIT_TEXELS);
    for (Band& band : map.bands)
    {
        map.stats.writtenTexels += band.written;
        band.written        = 0;
        const za::SizeT row = static_cast<za::SizeT>(band.rowLo / TILE) * TILES;
        for (int tx = 0; band.dirtyTiles != 0 && tx < TILES; ++tx)
        {
            map.dirty[row + static_cast<za::SizeT>(tx)] |= static_cast<za::U8>((band.dirtyTiles >> tx) & 1u);
        }
        band.dirtyTiles = 0;
    }
    if (verify)
    {
        verifyCompare();
    }
    if (map.inFrame)
    {
        map.shapes.swap(map.lastShapes); // (the frame's, kept for printShapesOver; both keep their storage)
    }
    map.shapes.clear();
}

} // namespace

void splatCircle(const Circle& c)
{
    MapState& map = window();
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
               (q(c.duration, 64.f) * 0x27D4EB2F165667C5ull) ^ (q(c.verticalReach, 8.f) << 28) ^
               (c.brushTips ? 0xCA51F6730050B413ull : 0ull);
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
    MapState& map = window();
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
    MapState& map = window();
    if (map.frozen)
    {
        map.inFrame = false;
        map.shapes.clear();
        return;
    }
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

void clear(const SeatCtx& ctx)
{
    if (!windows.get(ctx))
        return;
    MapState& map       = *windows.get(ctx);
    map.centred         = false; // the next frame empties this view and uploads it
    map.now             = 0.f;
    map.contactResponse = 0.f;
}

void verify(const int frames)
{
    MapState& map    = window();
    map.verifyLeft   = za::max(frames, 1);
    map.verifyFrames = 0;
    map.verifyDiffer = 0;
    map.verifyTexels = 0;
}

static void releaseWindow(MapState& map)
{
    if (map.tex != 0)
    {
        GL_DeleteNativeTexture(map.tex);
        map.tex = 0;
    }
    map.texels          = za::Vector<Packed>{};
    map.upload          = za::Vector<Packed>{};
    map.shapes          = za::Vector<Shape>{};
    map.lastShapes      = za::Vector<Shape>{};
    map.inFrame         = false;
    map.now             = 0.f;
    map.contactResponse = 0.f;
    for (Band& band : map.bands)
    {
        band.frame    = {};
        band.frameIdx = {};
    }
    map.verifyBefore   = {};
    map.verifyRef      = {};
    map.verifyLeft     = 0;
    map.whole.frame    = {};
    map.whole.frameIdx = {};
    map.frameSlot      = {};
    map.centred        = false;
    for (za::U8& d : map.dirty)
    {
        d = 0;
    }
}

void release()
{
    windows.forEachStored([](int, za::UniquePtr<MapState>& map)
    {
        if (map)
            releaseWindow(*map);
    });
}

unsigned texture()
{
    MapState& map = window();
    return map.tex;
}

bool live()
{
    MapState& map = window();
    return map.tex != 0 && map.centred;
}

glm::vec4 uniform0()
{
    MapState& map = window();
    return glm::vec4{TEXEL, static_cast<float>(SIZE), static_cast<float>(map.centre.x), static_cast<float>(map.centre.y)};
}

glm::vec2 fadeSpan()
{
    const float end = static_cast<float>(HALF - 2) * TEXEL;
    return glm::vec2{end * 0.8f, end};
}

const Stats& stats()
{
    MapState& map = window();
    return map.stats;
}

za::U32 activeTexels()
{
    MapState& map = window();
    za::U32   n   = 0;
    for (const Packed& p : map.texels)
    {
        if (p.time != 0 && decode(map, p).age >= 0.f)
        {
            ++n;
        }
    }
    return n;
}

za::U32 bytes()
{
    MapState&     map = window();
    const za::U32 one = static_cast<za::U32>(SIZE * SIZE * sizeof(Packed));
    return (map.texels.empty() ? 0u : one) + (map.tex != 0 ? one : 0u);
}

void printShapesOver(const char* who, const glm::vec3& p)
{
    MapState& map = window();
    const int cx  = static_cast<int>(za::floor(p.x / TEXEL));
    const int cy  = static_cast<int>(za::floor(p.y / TEXEL));
    int       n   = 0;
    for (const Shape& s : map.lastShapes)
    {
        if (s.ring || cx < s.box.x || cx > s.box.z || cy < s.box.y || cy > s.box.w)
        {
            continue;
        }
        const Circle& c = s.circle;
        Con_Printf(
            "%s: shape %d over it: bottom %.0f %.0f %.0f (%.0f away, %.1f under it), push %.2f within %.0f, crush "
            "%.2f within %.0f%s\n",
            who,
            ++n,
            c.bottom.x,
            c.bottom.y,
            c.bottom.z,
            glm::length(glm::vec2{c.bottom} - glm::vec2{p}),
            p.z - c.bottom.z,
            c.push,
            c.pushRadius,
            c.crush,
            c.footprint,
            s.twin   ? " (a twin)"
            : s.live ? ""
                     : " (still: skipped)");
    }
    if (n == 0)
    {
        Con_Printf("%s: no shape of the last frame's %d over it\n", who, static_cast<int>(map.lastShapes.size()));
    }
}

int shapesAt(const glm::vec3& p, const float zReach)
{
    MapState& map = window();
    const int cx  = static_cast<int>(za::floor(p.x / TEXEL));
    const int cy  = static_cast<int>(za::floor(p.y / TEXEL));
    int       n   = 0;
    for (const Shape& s : map.lastShapes)
    {
        n += !s.ring && cx >= s.box.x && cx <= s.box.z && cy >= s.box.y && cy <= s.box.w &&
                     za::fabs(s.circle.bottom.z - p.z) <= zReach
                 ? 1
                 : 0;
    }
    return n;
}

Texel read(const glm::vec3& p, const float spring)
{
    MapState& map = window();
    Texel     t;
    const int cx = static_cast<int>(za::floor(p.x / TEXEL));
    const int cy = static_cast<int>(za::floor(p.y / TEXEL));
    if (map.texels.empty() || !inWindow(map, cx, cy))
    {
        return t;
    }
    const Decoded d = decode(map, map.texels[indexOf(cx, cy)]);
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
