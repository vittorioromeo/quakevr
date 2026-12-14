// vr_amb_webs.cpp -- cobwebs in dark corners, door frames and between close beams (ambwebs): vr_amb_webs.hpp says how.

#include "vr_amb_webs.hpp"
#include "vr_carvedecor.hpp"
#include "vr_portals.hpp"
#include "vr_amb_flies.hpp"

#include "Zancle/Algorithm/Sort.hpp"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Exp.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/Floor.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/Math/Sqrt.hpp"
#include "Zancle/String/String.hpp"

#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>

#include "q_types.h"
#include "client.h"
#include "cmd.h"
#include "common.h"
#include "console.h"
#include "cvar.h"
#include "gl_model.h"
#include "gl_texmgr.h"
#include "glquake.h"
#include "host.h"
#include "image.h"
#include "render.h"
#include "sys.h"
#include "world.h"

#include "cvars/vr_cvars_misc_a.hpp"
#include "tunables/vr_tunables_amb.hpp"

#include "vr_api_render.h"
#include "vr_flatplay.hpp"
#include "vr_grasshands.hpp"
#include "vr_main.hpp"
#include "vr_mem.hpp"
#include "vr_profile.hpp"
#include "vr_random.hpp"
#include "vr_savefx.hpp"
#include "vr_testkit.hpp"
#include "vr_tunables_api.hpp"
#include "vr_weapons.hpp"
#include "vr_hash.hpp"
#include "vr_hotsources.hpp"
#include "vr_burnfx.hpp"
#include "vr_seat.hpp"
#include "vr_players_iter.hpp"
#include "vr_seat_dispatch.hpp"
#include "cvars/vr_cvars_misc_b.hpp"

#include <stddef.h>

namespace qvr::ambwebs
{
namespace
{

constexpr float TORCH_REACH = 14.f; // units: a web this near a taken torch's flame catches (and half its own size)
seat::PerSeat<burnfx::SeatDraw> seatDraws; // seat-shared: an entry a seat (burncost: its view's last draw, vr_burnfx_seats_test)
constexpr float WEB_FIRE    = 0.35f; // a burning web in burnt grass cells, times its radius (vr_burnfx.hpp lit)
constexpr int   WEB_LIGHTS  = 16;    // dynamic lights a frame the webs read, at most
constexpr int   VIEW_KEY    = 15;    // a view: its origin, its frustum's 4 normals
constexpr float TEAR_FADE   = 0.12f; // s the hole takes to open
constexpr float LIGHT_FLOOR = 0.22f; // the least light on a web (1: full)
// webcut (his words 2026-12-05: "Cutting the moss is really cool ... Could we do something similar for ... cobwebs?")
constexpr int   MAX_CUTS    = 4;     // cuts and holes a web keeps (more: it is shredded already)
constexpr int   CUT_GRID    = 8;     // a cut web's grid across (finer than whole ones: the slit and its slack)
constexpr int   MAX_GRID    = 8;     // the largest grid across
constexpr int   MAX_PIECES  = 48;    // loose pieces falling at once (the oldest goes)
constexpr int   RECENT_MAX  = 8;     // tears remembered for the flies (vr_amb_flies.cpp scatters near them)
constexpr float RECENT_TIME = 0.35f; // s a tear stays recent
constexpr float FAST_MOVER  = 400.f; // u/s: a mover this fast (a shot, a flying gib) tears at once, no stretch
constexpr float SLACK_FALL  = 0.3f;  // s cut threads take to fall slack
constexpr float PIECE_FALL  = 22.f;  // u/s a loose piece of silk falls at most (it drifts down)
constexpr float HAND_RADIUS = 4.f;   // a hand's size as a mover

// The atlas (cobwebres, his words 2026-12-11: "some cobwebs are a bit too stretched and they look ... pixelated ...
// slightly more high res ... less stretched in terms of the pixel size"): each kind drawn at several sizes, a web given
// the one its size needs at vr_amb_webs_texels pixels a unit (the same in both directions: not one small picture
// stretched over a long beam gap or a wide corner), its threads as far apart in the world whatever its size.
// clang-format off
constexpr int HUB_R[]   = {23, 32, 45, 64, 90, 128, 180}; // a full web, its hub in the middle (corners): its spokes, px
constexpr int SHEET_W[] = {34, 48, 68, 96, 136, 192};     // threads strung across (between beams): across, px
constexpr int SHEET_H[] = {12, 17, 24, 34, 48, 68};      // and down
// clang-format on
constexpr int HUB_N = static_cast<int>(sizeof(HUB_R) / sizeof(HUB_R[0]));
// A quarter web fanning from the cell's corner (door frames): one 64 x 64 picture over the whole web, as before
// cobwebres (his verdict 2026-12-11: the door frames' old look kept; they were the finest, 2..5 pixels a unit).
constexpr int FAN_PX      = 64;
constexpr int FAN_N       = 1;
constexpr int SHEET_WN    = static_cast<int>(sizeof(SHEET_W) / sizeof(SHEET_W[0]));
constexpr int SHEET_HN    = static_cast<int>(sizeof(SHEET_H) / sizeof(SHEET_H[0]));
constexpr int SPECK_PX    = 32; // CELL_SPECK (0): a fly's round blot
constexpr int CELL_HUB0   = 1;
constexpr int CELL_FAN0   = CELL_HUB0 + HUB_N;
constexpr int CELL_SHEET0 = CELL_FAN0 + FAN_N;
constexpr int CELL_COUNT  = CELL_SHEET0 + SHEET_WN * SHEET_HN;
constexpr int ATLAS_W     = 1024;
constexpr int CELL_GAP    = 2; // clear pixels between cells (and each cell's own clear border: no bleeding)
static_assert(CELL_SPECK == 0 && CELL_COUNT <= 255);

struct CellRect
{
    int x{0}, y{0}, w{0}, h{0};
};

struct AtlasLayout
{
    CellRect cells[CELL_COUNT]{};
    int      height{0};
};

// A cell's size: its picture and a clear pixel round it.
[[nodiscard]] constexpr CellRect cellSize(const int cell)
{
    if (cell < CELL_HUB0)
    {
        return {0, 0, SPECK_PX, SPECK_PX};
    }
    if (cell < CELL_FAN0)
    {
        const int s = HUB_R[cell - CELL_HUB0] * 2 + 4;
        return {0, 0, s, s};
    }
    if (cell < CELL_SHEET0)
    {
        return {0, 0, FAN_PX, FAN_PX};
    }
    const int k = cell - CELL_SHEET0;
    return {0, 0, SHEET_W[k / SHEET_HN] + 2, SHEET_H[k % SHEET_HN] + 2};
}

// The cells packed in shelves, tallest first; the atlas as tall as they need (a multiple of 16).
[[nodiscard]] constexpr AtlasLayout layAtlas()
{
    AtlasLayout l{};
    int         order[CELL_COUNT]{};
    for (int i = 0; i < CELL_COUNT; ++i)
    {
        l.cells[i] = cellSize(i);
        order[i]   = i;
        for (int j = i; j > 0 && l.cells[order[j]].h > l.cells[order[j - 1]].h; --j)
        {
            const int t  = order[j];
            order[j]     = order[j - 1];
            order[j - 1] = t;
        }
    }
    int x = 0, y = 0, shelf = 0;
    for (const int i : order)
    {
        CellRect& c = l.cells[i];
        if (x + c.w > ATLAS_W)
        {
            y += shelf + CELL_GAP;
            x     = 0;
            shelf = 0;
        }
        c.x   = x;
        c.y   = y;
        x     = x + c.w + CELL_GAP;
        shelf = shelf > c.h ? shelf : c.h;
    }
    l.height = (y + shelf + 15) / 16 * 16; // (not a power of two: GL 3 and GLES 3 mipmap any size)
    return l;
}

constexpr AtlasLayout ATLAS   = layAtlas();
constexpr int         ATLAS_H = ATLAS.height;
static_assert(ATLAS_H <= 1024);

enum class Kind : za::U8
{
    Corner,
    Door,
    Beam,
    Count,
};
constexpr const char* KIND_NAMES[] = {"corner", "door frame", "beam gap"};

// A cut through a web's threads (a blade's line across it) or a hole (a shot, a push that snapped them): the threads it
// crosses are gone, those near it hang slack from their other anchor.
struct Cut
{
    glm::vec3 a{0.f}; // its ends on the web's plane (a hole: a == b, its middle)
    glm::vec3 b{0.f};
    glm::vec3 dir{0.f};   // the way the cutter went (the flutter's way)
    glm::vec3 perp{0.f};  // in the plane, across the line (the two sides part along it)
    float     t{0.f};     // cl.time
    float     lastT{0.f}; // cl.time the stroke last went on (one stroke over several frames: one line)
    float     gap{0.f};   // a hole's radius
    float     reach{0.f}; // how far from the line the threads go slack
    float     slack{0.f}; // how far they droop
    float     open{0.f};  // how far the two sides part
    bool      hole{false};
};

struct Web
{
    glm::vec3 p[4]{};  // a triangle (corner, door) or a quad (beam: p0 p1 along the ceiling, p2 p3 under them)
    glm::vec2 uv[4]{}; // in its atlas cell
    glm::vec3 n{0.f};  // its plane's normal
    glm::vec3 centre{0.f};
    float     radius{0.f};
    glm::vec3 light[4]{}; // the baked light of each of its ceiling's light styles at level 1 (0..2: 1 Quake's full)
    za::U8    styles[4]{255, 255, 255, 255};
    float     phase{0.f};
    Kind      kind{Kind::Corner};
    za::U8    cell{0};     // its atlas cell (mapUv: its kind's picture at its size)
    float     texels{1.f}; // its picture's pixels a unit (cobwebres)
    // what happened to it (client state)
    float     tearT{-1.f}; // cl.time it was torn (< 0 whole)
    glm::vec3 tearAt{0.f};
    float     tearR{0.f};
    glm::vec3 tearDir{0.f};
    float     burnT{-1.f};   // cl.time it caught fire (< 0 never)
    bool      gone{false};   // (burnt by a torch from the start: never shown)
    bool      carved{false}; // geomodphys: an anchor's surface carved away (carveWebs; not kept: worked out again)
    glm::vec3 burnAt{0.f};
    za::U64   key{0}; // its corner and kind (the same web after a rebuild: its damage kept)
    Cut       cuts[MAX_CUTS]{};
    za::U8    cutCount{0};
    // a push stretching it (you, a hand, a monster: it gives, then the threads snap)
    float     strain{0.f};
    glm::vec3 strainAt{0.f};
    glm::vec3 strainDir{0.f};
    float     strainMax{0.f}; // the most it stretched (vr_amb_webs_test)
};

// A loose piece of silk a cut sheds: it drifts down, lies, fades.
struct Piece
{
    glm::vec3 pos{0.f};
    glm::vec3 vel{0.f};
    float     t{0.f}; // cl.time it came loose
    float     floorZ{0.f};
    float     size{3.f};
    float     spin{0.f};
    float     spinRate{1.f};
    float     phase{0.f};
    float     uv[2]{};
    float     du[2]{0.12f, 0.12f}; // its half size in its cell's uv (its web's pixels a unit: cobwebres)
    za::U8    cell{0};
    za::U8    rgb[3]{};
};

struct Recent
{
    glm::vec3 at{0.f};
    float     t{-100.f};
};

struct Mover
{
    glm::vec3 from{0.f};
    glm::vec3 to{0.f};
    float     radius{0.f};
};

struct FrameLight
{
    glm::vec3 pos{0.f};
    float     radius{0.f};
    glm::vec3 color{0.f};
    glm::vec4 spot{0.f};
};

struct Stats
{
    za::U32 placed[static_cast<int>(Kind::Count)]{};
    za::U32 candidates{0};
    za::U32 drawn{0};
    za::U32 verts{0};
    za::U32 torn{0};
    za::U32 burnt{0};
    za::U32 cuts{0};        // blade cuts
    za::U32 snaps{0};       // pushes that stretched a web till it snapped
    za::U32 pieces{0};      // loose pieces shed
    za::U32 trisCut{0};     // this frame: triangles of cut webs left out (the slits)
    za::U32 trisCutWebs{0}; // and the cut webs' triangles in all
    double  cutMs{0.0};     // the blades' sweeps against the webs (CPU, a frame, averaged)
    // the last blade seen (vr_amb_webs_test's diagnostics)
    int     bladeSlot{-2};
    float   bladeSpeed{0.f}; // the fastest since cleared
    float   bladeLen{0.f};
    bool    bladeHeld{false};
    za::U32 shotTears{0};  // webs torn by a hitscan shot's line (shotLine), since the map
    za::U32 moverTears{0}; // webs torn at once by a fast mover (a nail, a rocket, a flying gib), since the map
    double  buildMs{0.0};
    double  frameMs{0.0}; // the last frame's CPU (tears, burns, the vertices)
    double  frameMsAvg{0.0};
    int     views{0};     // the views (eyes, seats) given their own culled vertices this frame
    int     viewsLast{0}; // and the last frame
};

struct PlayerMotion
{
    glm::vec3 body{}, head{}, hands[2]{};
    bool      hasHand[2]{};
    int       frame{-10};
    int       player{};
};

struct LocalSweeps
{
    PlayerMotion motion;
    int          seen{-10};
    glm::vec3    bladeA[2]{}, bladeB[2]{};
    int          bladeAt[2]{-10, -10};
};

struct State
{
    const qmodel_t*            builtModel{nullptr};
    int                        builtLevel{-1};
    float                      builtKey{0.f}; // the tunables the placement read (a change rebuilds)
    za::Vector<Web>            webs;
    za::U64                    hash{0};
    Stats                      stats;
    GLuint                     atlas{0};
    float                      atlasTexels{0.f}; // vr_amb_webs_texels it was drawn at (another: drawn again)
    int                        frame{-1};
    za::Vector<Vertex>         verts;               // this view's
    int                        alightVerts{0};      // vertices in `verts` with fire > -999
    float                      viewKey[VIEW_KEY]{}; // the view they were culled for: its origin, its frustum's normals
    int                        viewKeyFrame{-1};
    za::Vector<glm::vec3>      lastPos; // each entity's origin the last frame it was seen
    za::Vector<int>            lastFrame;
    seat::PerSeat<LocalSweeps> local;
    PlayerMotion               remote[MAX_SCOREBOARD + 1]{};
    double                     nextFlames{0.0};
    double                     builtTime{0.0}; // cl.time of the build
    FrameLight                 lights[WEB_LIGHTS]{};
    int                        lightCount{0};
    // webcut: the blades' last ends, the loose pieces, the recent tears, the damage kept across rebuilds
    Piece           pieces[MAX_PIECES]{};
    int             pieceCount{0};
    double          piecesTime{0.0};
    Recent          recent[RECENT_MAX]{};
    int             recentNext{0};
    za::Vector<Web> kept; // every damaged web of this map, by key (a rebuild puts its damage back)
};
// seat-shared: one world's webs (splitscreen seats see the same torn and burnt webs; the movers are every seat's view).
State st;

// ---- scratch kept between builds (the placement's records) ---------------------------------------------------------

struct CornerRec
{
    za::U64 key{0};
    za::U32 surf{0};
};
struct Candidate
{
    Web     web;
    za::U32 order{0}; // its random draw (the lower first), then its corner key
    za::U64 key{0};
};
struct Scratch
{
    za::Vector<CornerRec> recs;
    za::Vector<Candidate> cands;
    za::Vector<int>       head;
    za::Vector<int>       next;
    za::Vector<float>     texDark; // per texture: its mean brightness (-1 not yet)
};
// seat-shared: the placement's scratch (a build at a time).
Scratch scratch;

void clientReset()
{
    st.builtModel = nullptr; // (a new map, a load: whole webs again)
    st.webs.clear();
    st.kept.clear();
    st.pieceCount = 0;
    for (Recent& r : st.recent)
    {
        r = Recent{};
    }
    st.lastPos.clear();
    st.lastFrame.clear();
    st.local = {};
    for (PlayerMotion& p : st.remote)
    {
        p = {};
    }
    st.nextFlames = 0.0; // (gemrev 5: the last map's cl.time kept the flames off this one's webs that long)
}
// seat-shared: a registration, not state.
mem::Reset clientStateReset{"ambwebs", mem::ResetEvent::ClientState, mem::ResetPhase::State, &clientReset};

[[nodiscard]] int level()
{
    return za::clamp(static_cast<int>(vr_amb_webs.value), 0, 3);
}

[[nodiscard]] float smooth(const float a, const float b, const float x)
{
    const float t = za::clamp((x - a) / (b - a), 0.f, 1.f);
    return t * t * (3.f - 2.f * t);
}

[[nodiscard]] float hash01(const za::U32 x)
{
    return static_cast<float>(hashU32(x) >> 8) * (1.f / 16777216.f);
}

// ---- the world: traces, leaves, textures, lightmaps ----------------------------------------------------------------

// A trace in the world's hull 0 from `from` along `dir` for `len`: true if it hit within it (not starting in a wall).
bool hitWithin(qmodel_t*        map,
               const glm::vec3& from,
               const glm::vec3& dir,
               const float      len,
               float*           dist   = nullptr,
               glm::vec3*       normal = nullptr)
{
    vec3_t  start{from.x, from.y, from.z};
    vec3_t  end{from.x + dir.x * len, from.y + dir.y * len, from.z + dir.z * len};
    trace_t tr{};
    tr.fraction = 1.f;
    tr.allsolid = true;
    VectorCopy(end, tr.endpos);
    SV_RecursiveHullCheck(map->hulls, 0, 0.f, 1.f, start, end, &tr);
    if (tr.startsolid || tr.allsolid || tr.fraction >= 1.f)
    {
        return false;
    }
    if (dist)
    {
        *dist = tr.fraction * len;
    }
    if (normal)
    {
        *normal = glm::vec3{tr.plane.normal[0], tr.plane.normal[1], tr.plane.normal[2]};
    }
    return true;
}

// How far a trace goes from `from` along `dir` (len if nothing is in the way).
[[nodiscard]] float reach(qmodel_t* map, const glm::vec3& from, const glm::vec3& dir, const float len)
{
    float d = len;
    return hitWithin(map, from, dir, len, &d) ? d : len;
}

[[nodiscard]] bool emptyAt(qmodel_t* map, const glm::vec3& p)
{
    vec3_t         v{p.x, p.y, p.z};
    const mleaf_t* leaf = Mod_PointInLeaf(v, map);
    return leaf && leaf->contents == CONTENTS_EMPTY;
}

[[nodiscard]] const texture_t* textureOf(const qmodel_t* m, const msurface_t* s)
{
    if (!s->texinfo || !m->textures || s->texinfo->texnum < 0 || s->texinfo->texnum >= m->numtextures)
    {
        return nullptr;
    }
    return m->textures[s->texinfo->texnum];
}

[[nodiscard]] bool hasWord(const char* name, const char* word)
{
    return q_strcasestr(name, word) != nullptr;
}

// A texture's mean brightness (0..1, from its palette pixels), cached by its number.
[[nodiscard]] float textureBrightness(const qmodel_t* m, const msurface_t* s)
{
    const texture_t* tx = textureOf(m, s);
    if (!tx || tx->width == 0 || tx->height == 0 || tx->width > 1024 || tx->height > 1024)
    {
        return 0.5f;
    }
    const int i = s->texinfo->texnum;
    if (scratch.texDark.size() < static_cast<za::SizeT>(m->numtextures))
    {
        scratch.texDark.resize(static_cast<za::SizeT>(m->numtextures), -1.f);
    }
    if (scratch.texDark[static_cast<za::SizeT>(i)] < 0.f)
    {
        const byte* px  = reinterpret_cast<const byte*>(tx + 1);
        const int   n   = static_cast<int>(tx->width * tx->height);
        float       sum = 0.f;
        for (int k = 0; k < n; k += 3)
        {
            const za::U32 c = d_8to24table[px[k]];
            sum += static_cast<float>((c & 0xffu) + ((c >> 8) & 0xffu) + ((c >> 16) & 0xffu)) * (1.f / 765.f);
        }
        scratch.texDark[static_cast<za::SizeT>(i)] = sum / static_cast<float>((n + 2) / 3);
    }
    return scratch.texDark[static_cast<za::SizeT>(i)];
}

// How readily a texture takes webs: 1 clean metal or tech, 1.5 anything else, 2 old stone, wood, brick, or a dark one.
[[nodiscard]] float textureAge(const qmodel_t* m, const msurface_t* s, bool palette = true)
{
    const texture_t* tx = textureOf(m, s);
    if (!tx)
    {
        return 1.5f;
    }
    const char* name = tx->name;
    if (palette && textureBrightness(m, s) < 0.2f)
    {
        return 2.f;
    }
    for (const char* w :
         {"wood", "wiz",   "stone", "brick", "bric",  "rock", "cop",  "city", "church", "ground", "dirt",
          "cave", "swamp", "mud",   "grave", "skull", "rune", "dung", "wall", "crate",  "rust",   "old"})
    {
        if (hasWord(name, w))
        {
            return 2.f;
        }
    }
    for (const char* w : {"tech", "comp", "metal", "met", "plat", "slip", "light", "base", "door", "button"})
    {
        if (hasWord(name, w))
        {
            return 1.f;
        }
    }
    return 1.5f;
}

// The baked light of a surface's lightmap at `pos`, each of its styles at level 1 (1: Quake's full light).
void sampleLightmap(const msurface_t* s, const glm::vec3& pos, glm::vec3 out[4], za::U8 styles[4])
{
    for (int i = 0; i < 4; ++i)
    {
        out[i]    = glm::vec3{0.f};
        styles[i] = 255;
    }
    if (!s->samples || !s->texinfo)
    {
        out[0]    = glm::vec3{0.5f};
        styles[0] = 0;
        return;
    }
    const float sc = pos.x * s->texinfo->vecs[0][0] + pos.y * s->texinfo->vecs[0][1] + pos.z * s->texinfo->vecs[0][2] +
                     s->texinfo->vecs[0][3];
    const float tc = pos.x * s->texinfo->vecs[1][0] + pos.y * s->texinfo->vecs[1][1] + pos.z * s->texinfo->vecs[1][2] +
                     s->texinfo->vecs[1][3];
    const int   smax = (s->extents[0] >> 4) + 1;
    const int   tmax = (s->extents[1] >> 4) + 1;
    const int   ds   = za::clamp(static_cast<int>(sc) - s->texturemins[0], 0, static_cast<int>(s->extents[0])) >> 4;
    const int   dt   = za::clamp(static_cast<int>(tc) - s->texturemins[1], 0, static_cast<int>(s->extents[1])) >> 4;
    const byte* base = s->samples + (za::clamp(dt, 0, tmax - 1) * smax + za::clamp(ds, 0, smax - 1)) * 3;
    for (int m = 0; m < MAXLIGHTMAPS && m < 4 && s->styles[m] != 255; ++m)
    {
        out[m]    = glm::vec3{base[0], base[1], base[2]} * (1.f / 128.f);
        styles[m] = s->styles[m];
        base += smax * tmax * 3;
    }
}

[[nodiscard]] glm::vec3 surfNormal(const msurface_t* s)
{
    const glm::vec3 n{s->plane->normal[0], s->plane->normal[1], s->plane->normal[2]};
    return (s->flags & SURF_PLANEBACK) ? -n : n;
}

// ---- placement ----------------------------------------------------------------------------------------------------

struct Face
{
    glm::vec3         n{0.f};
    const msurface_t* surf{nullptr};
};

[[nodiscard]] glm::vec3 horizontal(const glm::vec3& v)
{
    const glm::vec3 h{v.x, v.y, 0.f};
    const float     l = glm::length(h);
    return l > 1e-4f ? h / l : glm::vec3{0.f};
}

// The line where a wall (normal `wall`) meets a ceiling (normal `ceiling`), the way of `along` (cutburn: a web's top
// edge laid along it stays on both, the ceiling sloped or not); `along` itself if they are near parallel.
[[nodiscard]] glm::vec3 crease(const glm::vec3& wall, const glm::vec3& ceiling, const glm::vec3& along)
{
    const glm::vec3 e = glm::cross(wall, ceiling);
    const float     l = glm::length(e);
    if (l < 0.2f)
    {
        return along;
    }
    return glm::dot(e, along) < 0.f ? -e / l : e / l;
}

constexpr float LOOSE_GAP = 2.5f; // units: a web's end farther than this from its surface hangs loose
void            anchorGaps(qmodel_t* map, const Web& w, float& top, float& any);

[[nodiscard]] float texels()
{
    return za::clamp(vr_amb_webs_texels.value, 0.25f, 4.f);
}

// The first of `n` sizes at least `want` (none: the largest).
[[nodiscard]] int sizeAtLeast(const int* sizes, const int n, const float want)
{
    for (int i = 0; i < n; ++i)
    {
        if (static_cast<float>(sizes[i]) >= want)
        {
            return i;
        }
    }
    return n - 1;
}

// The one of `n` sizes nearest `want` (by ratio).
[[nodiscard]] int sizeNearest(const int* sizes, const int n, const float want)
{
    int   best = 0;
    float err  = 1e9f;
    for (int i = 0; i < n; ++i)
    {
        const float r = static_cast<float>(sizes[i]) / za::max(want, 1.f);
        const float e = r > 1.f ? r : 1.f / r;
        if (e < err)
        {
            err  = e;
            best = i;
        }
    }
    return best;
}

// cobwebres: web w's atlas cell (its kind's picture at the size it needs at vr_amb_webs_texels pixels a unit) and its
// corners' uvs in it, the same pixels a unit along and across. A corner: a piece of a full web round its middle (the
// smallest picture reaching its corners; its spokes cut by the walls and the ceiling). A door frame: a quarter web
// from its corner, its one picture as before (his choice). A beam gap: the sheet picture nearest its width and depth, whole (its threads end on both beams).
void mapUv(Web& w)
{
    const float t = texels();
    if (w.kind == Kind::Corner)
    {
        const glm::vec3 c    = (w.p[0] + w.p[1] + w.p[2]) / 3.f;
        const glm::vec3 ax   = glm::normalize(w.p[1] - w.p[0]);
        const glm::vec3 e2   = w.p[2] - w.p[0];
        const glm::vec3 ay   = glm::normalize(e2 - ax * glm::dot(ax, e2)); // (down: toward its bottom end)
        float           need = 1.f;
        for (int i = 0; i < 3; ++i)
        {
            need = za::max(need, glm::length(w.p[i] - c));
        }
        const int   k   = sizeAtLeast(HUB_R, HUB_N, need * t);
        const float r   = static_cast<float>(HUB_R[k]);
        const float d   = za::min(t, r / need);
        const float px  = r * 2.f + 4.f;
        const float mid = r + 2.f;
        w.cell          = static_cast<za::U8>(CELL_HUB0 + k);
        w.texels        = d;
        for (int i = 0; i < 3; ++i)
        {
            w.uv[i] = glm::vec2{mid + glm::dot(w.p[i] - c, ax) * d, mid + glm::dot(w.p[i] - c, ay) * d} / px;
        }
    }
    else if (w.kind == Kind::Door)
    {
        const float l1 = glm::length(w.p[1] - w.p[0]);
        const float l2 = glm::length(w.p[2] - w.p[0]);
        // (the old mapping, kept: the whole picture over the web, uv 0.02..0.98 at the texels' centres)
        constexpr float px   = static_cast<float>(FAN_PX);
        constexpr float lo   = (0.5f + 0.02f * (px - 1.f)) / px;
        constexpr float hi   = (0.5f + 0.98f * (px - 1.f)) / px;
        const float     need = za::max(za::max(l1, l2), 1.f);
        w.cell               = static_cast<za::U8>(CELL_FAN0);
        w.texels             = (hi - lo) * px / need;
        w.uv[0]              = glm::vec2{lo, lo};
        w.uv[1]              = glm::vec2{hi, lo};
        w.uv[2]              = glm::vec2{lo, hi};
    }
    else
    {
        const float g  = za::max(glm::length(w.p[1] - w.p[0]), 1.f);
        const float h  = za::max(glm::length(w.p[3] - w.p[0]), 1.f);
        const int   kw = sizeNearest(SHEET_W, SHEET_WN, g * t - 2.f);
        const float d  = static_cast<float>(SHEET_W[kw] + 2) / g;
        const int   kh = sizeNearest(SHEET_H, SHEET_HN, h * d - 2.f);
        w.cell         = static_cast<za::U8>(CELL_SHEET0 + kw * SHEET_HN + kh);
        w.texels       = d;
        w.uv[0]        = glm::vec2{0.f, 0.f};
        w.uv[1]        = glm::vec2{1.f, 0.f};
        w.uv[2]        = glm::vec2{1.f, 1.f};
        w.uv[3]        = glm::vec2{0.f, 1.f};
    }
}

bool finishWeb(qmodel_t* map, Web& w, const msurface_t* ceiling, const glm::vec3& at, const za::U32 seed)
{

    const int corners = w.kind == Kind::Beam ? 4 : 3;
    glm::vec3 c{0.f};
    for (int i = 0; i < corners; ++i)
    {
        c += w.p[i];
    }
    w.centre = c / static_cast<float>(corners);
    w.radius = 0.f;
    for (int i = 0; i < corners; ++i)
    {
        w.radius = za::max(w.radius, glm::length(w.p[i] - w.centre));
    }
    // (cutburn: its normal its own plane's, facing the way its kind's was: a corner's ends along sloped creases, or
    // reaching unequally along its walls, make a plane tilted off the corner's mean normal; the cuts, the shots' lines
    // and the pushes go through this plane)
    const glm::vec3 tn = glm::cross(w.p[1] - w.p[0], w.p[2] - w.p[0]);
    if (glm::length(tn) > 1e-3f)
    {
        w.n = glm::dot(tn, w.n) < 0.f ? -glm::normalize(tn) : glm::normalize(tn);
    }
    sampleLightmap(ceiling, at, w.light, w.styles);
    w.phase = hash01(seed ^ 0x51ed27u) * 6.2831853f;
    // (all of it in the open air: its middle, and each corner a little in from where it is anchored)
    bool open = emptyAt(map, w.centre);
    for (int i = 0; i < corners && open; ++i)
    {
        open = emptyAt(map, w.p[i] + (w.centre - w.p[i]) * 0.15f);
    }
    // (cutburn: and hung from its surfaces at every end: its top ends under the ceiling, each end on a surface; a web
    // that would hang loose is not placed: the next kind or corner is tried)
    float top = 0.f, any = 0.f;
    if (open)
    {
        anchorGaps(map, w, top, any);
    }
    return open && top <= LOOSE_GAP && any <= LOOSE_GAP;
}

// How well web `w` hangs from what it is strung between (cutburn, his notes 2026-12-05 16:17: "attached to the left
// side of the wall, but it's not attached to the ceiling, which is sloped"): its top ends' (a corner's two, a door
// frame's two on the lintel, a gap's two) gap to the ceiling straight over them (`top`, the most), and each anchor's
// gap to the nearest surface (`any`, the most; a corner's bottom end on the walls' edge). 16: none within 16 units.
void anchorGaps(qmodel_t* map, const Web& w, float& top, float& any)
{
    const int corners = w.kind == Kind::Beam ? 4 : 3;
    top               = 0.f;
    any               = 0.f;
    for (int i = 0; i < corners; ++i)
    {
        const glm::vec3 p = w.p[i];
        if (i < 2)
        {
            top = za::max(top, reach(map, p, glm::vec3{0.f, 0.f, 1.f}, 16.f));
        }
        float nearest = 16.f;
        for (int dx = -1; dx <= 1; ++dx)
        {
            for (int dy = -1; dy <= 1; ++dy)
            {
                for (int dz = -1; dz <= 1; ++dz)
                {
                    const int axes = (dx != 0 ? 1 : 0) + (dy != 0 ? 1 : 0) + (dz != 0 ? 1 : 0);
                    if (axes == 1 || axes == 3) // (the 6 axes and 8 diagonals: no surface farther than 1.7x off)
                    {
                        const glm::vec3 d = glm::normalize(
                            glm::vec3{static_cast<float>(dx), static_cast<float>(dy), static_cast<float>(dz)});
                        nearest = za::min(nearest, reach(map, p, d, 16.f));
                    }
                }
            }
        }
        any = za::max(any, nearest);
    }
}

// The corner at `v` with the faces meeting there: a web of each kind it can take (the first that fits), or none.
bool webAt(qmodel_t* map, const glm::vec3& v, const Face* faces, const int count, const za::U32 seed, const float size, Web& out)
{
    const Face* ceiling = nullptr;
    for (int i = 0; i < count; ++i)
    {
        if (faces[i].n.z < -0.7f && !ceiling)
        {
            ceiling = &faces[i];
        }
    }
    if (!ceiling)
    {
        return false;
    }
    const glm::vec3 nc = ceiling->n;
    const glm::vec3 up{0.f, 0.f, 1.f};
    const float     u1 = hash01(seed ^ 0x1234567u);
    const float     u2 = hash01(seed ^ 0x89abcdeu);
    const float     u3 = hash01(seed ^ 0x2468aceu);

    // A corner: a ceiling and two walls, concave (short traces from just inside it hit all three)
    if (vr_amb_webs_corners.value != 0.f)
    {
        for (int a = 0; a < count; ++a)
        {
            for (int b = a + 1; b < count; ++b)
            {
                const glm::vec3 na = faces[a].n;
                const glm::vec3 nb = faces[b].n;
                if (za::fabs(na.z) > 0.3f || za::fabs(nb.z) > 0.3f || za::fabs(glm::dot(na, nb)) > 0.5f)
                {
                    continue;
                }
                const glm::vec3 p = v + (na + nb + nc) * 3.f;
                if (!emptyAt(map, p) || !hitWithin(map, p, -na, 7.f) || !hitWithin(map, p, -nb, 7.f) ||
                    !hitWithin(map, p, -nc, 7.f))
                {
                    continue;
                }
                // Along wall a's crease with the ceiling, out of the corner (cutburn: a sloped ceiling's rise or fall
                // followed, so the web's top ends stay on both the wall and the ceiling; level along a flat one)
                const glm::vec3 da = crease(na, nc, horizontal(nb - na * glm::dot(na, nb)));
                const glm::vec3 db = crease(nb, nc, horizontal(na - nb * glm::dot(na, nb)));
                const float     r  = (26.f + 30.f * u1) * size;
                const float     ra = za::min(r * (0.8f + 0.4f * u2), reach(map, p, da, r * 1.2f + 4.f) * 0.85f);
                const float     rb = za::min(r * (0.8f + 0.4f * u3), reach(map, p, db, r * 1.2f + 4.f) * 0.85f);
                float           rd = za::min(r * (0.5f + 0.4f * u2 * u3), reach(map, p, -up, r + 4.f) * 0.8f);
                // (cutburn: its bottom end no lower than both walls go on down the corner's edge: a corner over an
                // opening or a beam's end leaves none to hang from)
                for (float k = 4.f; k <= rd + 3.f; k += 4.f)
                {
                    const glm::vec3 q = p - up * k;
                    if (!hitWithin(map, q, -na, 6.f) || !hitWithin(map, q, -nb, 6.f))
                    {
                        rd = za::min(rd, k - 4.f);
                        break;
                    }
                }
                if (ra < 8.f || rb < 8.f || rd < 6.f)
                {
                    continue;
                }
                // (the walls and the ceiling still there at its far corners)
                const glm::vec3 pa = p + da * (ra - 3.f);
                const glm::vec3 pb = p + db * (rb - 3.f);
                if (!hitWithin(map, pa, -na, 7.f) || !hitWithin(map, pa, -nc, 7.f) || !hitWithin(map, pb, -nb, 7.f) ||
                    !hitWithin(map, pb, -nc, 7.f))
                {
                    continue;
                }
                const glm::vec3 c = v + (na + nb + nc) * 0.4f;
                out.kind          = Kind::Corner;
                out.p[0]          = c + da * ra;
                out.p[1]          = c + db * rb;
                out.p[2]          = c - up * rd;
                out.n             = glm::normalize(na + nb + nc);
                if (finishWeb(map, out, ceiling->surf, v, seed))
                {
                    return true;
                }
            }
        }
    }

    // A door frame's top corner: a ceiling (the lintel), a jamb, and the wall's face turning away (convex)
    if (vr_amb_webs_doors.value != 0.f)
    {
        for (int j = 0; j < count; ++j)
        {
            const glm::vec3 nj = faces[j].n;
            if (za::fabs(nj.z) > 0.3f)
            {
                continue;
            }
            for (int f = 0; f < count; ++f)
            {
                const glm::vec3 nf = faces[f].n;
                if (f == j || za::fabs(nf.z) > 0.3f || za::fabs(glm::dot(nf, nj)) > 0.3f)
                {
                    continue;
                }
                const glm::vec3 p = v + nj * 3.f + nc * 3.f - nf * 3.f; // (in the opening, by its corner)
                if (!emptyAt(map, p) || !hitWithin(map, p, -nj, 6.f) || !hitWithin(map, p, -nc, 6.f) ||
                    hitWithin(map, p, nf, 12.f) || hitWithin(map, v + nf * 3.f + nj * 3.f + nc * 3.f, -nf, 8.f))
                {
                    continue;
                }
                const float width  = reach(map, p, nj, 160.f);
                const float height = reach(map, p, -up, 200.f);
                const float r      = za::min((12.f + 16.f * u1) * size, za::min(width * 0.35f, height * 0.3f));
                if (r < 6.f)
                {
                    continue;
                }
                const glm::vec3 c = v - nf * 2.f + nj * 0.4f + nc * 0.4f;
                out.kind          = Kind::Door;
                out.p[0]          = c;
                out.p[1]          = c + crease(nf, nc, nj) * r; // (along the lintel, sloped or not: cutburn)
                out.p[2]          = c - up * r * (0.8f + 0.3f * u2);
                out.n             = nf;
                if (finishWeb(map, out, ceiling->surf, v, seed))
                {
                    return true;
                }
            }
        }
    }

    // Between close beams (or a narrow gap under a ceiling): a wall here, another facing it 12..64 units across
    if (vr_amb_webs_beams.value != 0.f)
    {
        for (int a = 0; a < count; ++a)
        {
            const glm::vec3 na = faces[a].n;
            if (za::fabs(na.z) > 0.3f)
            {
                continue;
            }
            const glm::vec3 p = v + na * 2.f + nc * 2.f;
            float           g = 0.f;
            glm::vec3       hn{0.f};
            if (!emptyAt(map, p) || !hitWithin(map, p, na, 64.f, &g, &hn) || g < 10.f || glm::dot(hn, na) > -0.9f)
            {
                continue;
            }
            // How deep the gap goes, both walls still there
            float depth = 0.f;
            for (const float k : {6.f, 10.f, 14.f, 18.f, 24.f})
            {
                const glm::vec3 q = v + na * 2.f + nc * k;
                if (!emptyAt(map, q) || !hitWithin(map, q, -na, 4.f) || !hitWithin(map, q + na * (g - 2.f), na, 6.f))
                {
                    break;
                }
                depth = k;
            }
            if (depth < 6.f || !hitWithin(map, v + na * (g * 0.5f + 2.f) + nc * 2.f, -nc, 6.f))
            {
                continue;
            }
            const float     h = za::min(depth * (0.7f + 0.3f * u2), (6.f + 14.f * u1) * size);
            const glm::vec3 c = v + nc * 0.4f + na * 0.4f;
            out.kind          = Kind::Beam;
            out.p[0]          = c;
            // (across the gap along the ceiling, sloped or not: cutburn; level under a flat one)
            const glm::vec3 acrossRaw = na - nc * glm::dot(na, nc);
            const glm::vec3 across    = glm::length(acrossRaw) > 0.3f ? glm::normalize(acrossRaw) : na;
            out.p[1]                  = c + across * ((g + 1.2f) / za::max(glm::dot(across, na), 0.5f));
            out.p[2]                  = out.p[1] - up * h;
            out.p[3]                  = c - up * h;
            out.n                     = horizontal(glm::vec3{-na.y, na.x, 0.f});
            if (finishWeb(map, out, ceiling->surf, v, seed))
            {
                return true;
            }
        }
    }
    return false;
}

[[nodiscard]] za::U64 cornerKey(const float* v)
{
    const auto q = [](const float f)
    { return static_cast<za::U64>(static_cast<za::I64>(za::floor(f + 0.5f)) + 32768) & 0xfffffu; };
    return (q(v[0]) << 40) | (q(v[1]) << 20) | q(v[2]);
}

[[nodiscard]] za::U32 mapSeed(const qmodel_t* m)
{
    za::U32 h = 2166136261u;
    for (const char* p = m->name; *p; ++p)
    {
        h = (h ^ static_cast<za::U8>(*p)) * 16777619u;
    }
    return h;
}

[[nodiscard]] float placementKey()
{
    return vr_amb_webs_density.value * 1.31f + vr_amb_webs_size.value * 7.7f + vr_amb_webs_dark.value * 13.3f +
           vr_amb_webs_spacing.value * 0.173f + vr_amb_webs_corners.value * 101.f + vr_amb_webs_doors.value * 203.f +
           vr_amb_webs_beams.value * 409.f + vr_amb_webs_texels.value * 811.f; // (cobwebres: its uvs)
}

// ---- the damage kept for the map (webcut: a rebuild, Off and on again, a settings change put it back) ----------------

[[nodiscard]] bool damaged(const Web& w)
{
    return w.tearT >= 0.f || w.burnT >= 0.f || w.gone || w.cutCount > 0;
}

void copyDamage(Web& to, const Web& from)
{
    to.tearT    = from.tearT;
    to.tearAt   = from.tearAt;
    to.tearR    = from.tearR;
    to.tearDir  = from.tearDir;
    to.burnT    = from.burnT;
    to.gone     = from.gone;
    to.burnAt   = from.burnAt;
    to.cutCount = from.cutCount;
    for (int i = 0; i < MAX_CUTS; ++i)
    {
        to.cuts[i] = from.cuts[i];
    }
}

// The webs built now (this map's: a new map clears them first) into the kept list, by key.
void keepDamage()
{
    for (const Web& w : st.webs)
    {
        if (!damaged(w))
        {
            continue;
        }
        bool found = false;
        for (Web& k : st.kept)
        {
            if (k.key == w.key)
            {
                copyDamage(k, w);
                found = true;
                break;
            }
        }
        if (!found)
        {
            st.kept.pushBack(w);
        }
    }
}

void restoreDamage()
{
    if (st.kept.empty())
    {
        return;
    }
    for (Web& w : st.webs)
    {
        for (const Web& k : st.kept)
        {
            if (k.key == w.key)
            {
                copyDamage(w, k);
                st.stats.torn += w.tearT >= 0.f ? 1u : 0u;
                st.stats.burnt += w.burnT >= 0.f && !w.gone ? 1u : 0u;
                break;
            }
        }
    }
}

// geomodphys (vr_carvedecor.hpp): a web whose anchor's surface a carve took hung in the air; one with any anchor (a
// corner's ends, a beam's four) not on solid in any of the six ways, 4 units in, is left out (burntOut): not kept,
// worked out again when the boxes or the brushes change. seat-shared: the webs'.
cells::Subscriber carveCells{"webs", cells::KindBox | cells::KindBrush, 8.f}; // seat-shared: the webs'
cells::Taken      carveTaken;                                                 // seat-shared: carveRefresh's scratch
za::U32           carvedWebs = 0;                                             // seat-shared: those left out now

[[nodiscard]] bool anchorsGone(const Web& w)
{
    const int corners = w.kind == Kind::Beam ? 4 : 3;
    for (int i = 0; i < corners; ++i)
    {
        bool gone = true;
        for (int a = 0; a < 6 && gone; ++a)
        {
            glm::vec3 into{0.f};
            into[a / 2] = (a & 1) ? -1.f : 1.f;
            gone        = carvedecor::supportGone(w.p[i], into, 4.f);
        }
        if (gone)
        {
            return true;
        }
    }
    return false;
}

// (worldcells: `changed` the cells that changed, the webs they reach worked out again; null: every web)
void carveWebs(const cells::Taken* changed = nullptr)
{
    carvedWebs  = 0;
    int rebuilt = 0;
    for (Web& w : st.webs)
    {
        const glm::vec3 r{w.radius + 8.f};
        if (!changed || changed->meets(w.centre - r, w.centre + r))
        {
            w.carved = carvedecor::boxesMeet(w.centre - r, w.centre + r) && anchorsGone(w);
            ++rebuilt;
        }
        carvedWebs += w.carved ? 1u : 0u;
    }
    if (changed)
    {
        cells::noteRebuilt(carveCells, rebuilt);
    }
}

void carveRefresh()
{
    if (cells::take(carveCells, carveTaken))
    {
        carveWebs(&carveTaken);
    }
}

void build(const qmodel_t* m)
{
    const double t0 = Sys_DoubleTime();
    keepDamage(); // (the same map built again: its torn, cut and burnt webs stay so)
    st.webs.clear();
    st.stats      = Stats{};
    st.builtModel = m;
    st.builtLevel = level();
    st.builtKey   = placementKey();
    st.hash       = 0;
    scratch.texDark.clear();
    if (!m || !m->surfaces || st.builtLevel == 0)
    {
        return;
    }
    const za::U32 seed0 = mapSeed(m);

    // Every corner of the world's faces with the face (sky, liquids and the like left out)
    scratch.recs.clear();
    const int first = za::max(m->firstmodelsurface, 0);
    const int last  = za::min(first + m->nummodelsurfaces, m->numsurfaces);
    for (int si = first; si < last; ++si)
    {
        const msurface_t* s  = &m->surfaces[si];
        const texture_t*  tx = textureOf(m, s);
        if (!tx || (s->flags & (SURF_DRAWSKY | SURF_DRAWTURB | SURF_DRAWBACKGROUND)) || tx->type == TEXTYPE_SKY ||
            TEXTYPE_ISLIQUID(tx->type) || tx->type == TEXTYPE_CUTOUT)
        {
            continue;
        }
        for (int e = 0; e < s->numedges; ++e)
        {
            const int ei = m->surfedges[s->firstedge + e];
            const float* v = ei > 0 ? m->vertexes[m->edges[ei].v[0]].position : m->vertexes[m->edges[-ei].v[1]].position;
            scratch.recs.pushBack(CornerRec{cornerKey(v), static_cast<za::U32>(si)});
        }
    }
    za::quickSort(scratch.recs.begin(), scratch.recs.end(), [](const CornerRec& a, const CornerRec& b) {
        return a.key != b.key ? a.key < b.key : a.surf < b.surf;
    });

    // Each corner: its faces (one per plane), a web if one fits, kept if dark enough and drawn by the density
    const float     lv       = st.builtLevel == 1 ? 0.45f : st.builtLevel == 2 ? 1.f : 1.6f;
    const float     density  = za::clamp(vr_amb_webs_density.value, 0.f, 10.f) * lv;
    const float     size     = za::clamp(vr_amb_webs_size.value, 0.1f, 5.f);
    const float     dark     = za::clamp(vr_amb_webs_dark.value, 0.f, 4.f);
    constexpr float CHANCE[] = {0.6f, 0.13f, 0.35f}; // door frames halved: 153 to ~76 on e1m2 (his note 2026-12-05)
    scratch.cands.clear();
    for (za::SizeT i = 0; i < scratch.recs.size();)
    {
        za::SizeT j = i;
        Face      faces[8];
        int       count = 0;
        float     age   = 0.f;
        while (j < scratch.recs.size() && scratch.recs[j].key == scratch.recs[i].key)
        {
            const msurface_t* s    = &m->surfaces[scratch.recs[j].surf];
            const glm::vec3   n    = surfNormal(s);
            bool              seen = false;
            for (int k = 0; k < count; ++k)
            {
                seen = seen || glm::dot(faces[k].n, n) > 0.97f;
            }
            if (!seen && count < 8)
            {
                faces[count++] = Face{n, s};
                age            = za::max(age, textureAge(m, s));
            }
            ++j;
        }
        const za::U64 key = scratch.recs[i].key;
        const float*  pos = nullptr;
        {
            // (the corner's position, from its first face's edges)
            const msurface_t* s = &m->surfaces[scratch.recs[i].surf];
            for (int e = 0; e < s->numedges && !pos; ++e)
            {
                const int ei = m->surfedges[s->firstedge + e];
                const float* v = ei > 0 ? m->vertexes[m->edges[ei].v[0]].position : m->vertexes[m->edges[-ei].v[1]].position;
                pos = cornerKey(v) == key ? v : nullptr;
            }
        }
        i = j;
        if (count < 2 || !pos)
        {
            continue;
        }
        const za::U32   seed = seed0 ^ hashU32(static_cast<za::U32>(key) ^ hashU32(static_cast<za::U32>(key >> 32)));
        Web             w;
        const glm::vec3 v{pos[0], pos[1], pos[2]};
        if (!webAt(cl.worldmodel, v, faces, count, seed, size, w))
        {
            continue;
        }
        mapUv(w);
        ++st.stats.candidates;
        glm::vec3 l{0.f};
        for (int k = 0; k < 4; ++k)
        {
            l += w.light[k];
        }
        const float lit   = za::max(l.x, l.y, l.z);
        const float limit = dark * age;
        if (lit > limit)
        {
            continue;
        }
        const float chance = CHANCE[static_cast<int>(w.kind)] * density *
                             za::clamp(1.3f - 0.6f * lit / za::max(limit, 1e-3f), 0.5f, 1.3f);
        const float roll   = hash01(seed ^ 0xc0b3eb5u);
        if (roll >= chance)
        {
            continue;
        }
        scratch.cands.pushBack(Candidate{w, hashU32(seed ^ 0x7e57u), key});
    }

    // Kept apart: the candidates in their random order, each one kept if none kept is within the spacing
    za::quickSort(scratch.cands.begin(), scratch.cands.end(), [](const Candidate& a, const Candidate& b) {
        return a.order != b.order ? a.order < b.order : a.key < b.key;
    });
    const float   spacing = za::clamp(vr_amb_webs_spacing.value, 8.f, 2000.f);
    constexpr int BUCKETS = 4096;
    scratch.head.clear();
    scratch.head.resize(BUCKETS, -1);
    scratch.next.clear();
    const auto bucket = [](const int x, const int y, const int z)
    {
        return static_cast<int>(hashU32(static_cast<za::U32>(x) * 73856093u ^ static_cast<za::U32>(y) * 19349663u ^
                                        static_cast<za::U32>(z) * 83492791u) &
                                (BUCKETS - 1));
    };
    for (const Candidate& c : scratch.cands)
    {
        const int cx   = static_cast<int>(za::floor(c.web.centre.x / spacing));
        const int cy   = static_cast<int>(za::floor(c.web.centre.y / spacing));
        const int cz   = static_cast<int>(za::floor(c.web.centre.z / spacing));
        bool      near = false;
        for (int dx = -1; dx <= 1 && !near; ++dx)
        {
            for (int dy = -1; dy <= 1 && !near; ++dy)
            {
                for (int dz = -1; dz <= 1 && !near; ++dz)
                {
                    for (int k = scratch.head[static_cast<za::SizeT>(bucket(cx + dx, cy + dy, cz + dz))]; k >= 0 && !near;
                         k = scratch.next[static_cast<za::SizeT>(k)])
                    {
                        near = glm::length(st.webs[static_cast<za::SizeT>(k)].centre - c.web.centre) < spacing;
                    }
                }
            }
        }
        if (near)
        {
            continue;
        }
        const int b = bucket(cx, cy, cz);
        scratch.next.pushBack(scratch.head[static_cast<za::SizeT>(b)]);
        scratch.head[static_cast<za::SizeT>(b)] = static_cast<int>(st.webs.size());
        st.webs.pushBack(c.web);
        st.webs.back().key = c.key ^ (static_cast<za::U64>(c.web.kind) << 61);
        ++st.stats.placed[static_cast<int>(c.web.kind)];
    }
    restoreDamage();
    carveWebs();

    // The placement's hash (the same map and settings: the same webs on every client)
    za::U64 h = 1469598103934665603ull;
    for (const Web& w : st.webs)
    {
        for (const glm::vec3& p : w.p)
        {
            for (int k = 0; k < 3; ++k)
            {
                h = (h ^ static_cast<za::U64>(static_cast<za::I64>(za::floor(p[k] * 8.f + 0.5f)))) * 1099511628211ull;
            }
        }
        h = (h ^ static_cast<za::U64>(w.kind)) * 1099511628211ull;
    }
    st.hash          = h;
    st.stats.buildMs = (Sys_DoubleTime() - t0) * 1000.0;
    st.builtTime     = cl.time;
}

// ---- the atlas (drawn once, from the Quake palette's greys) ---------------------------------------------------------

struct Painter
{
    za::Vector<za::U8> px;
    za::U32            rng{0x2545f491u}; // (vrand::xorshift01's stream)
    bool               discard{false};   // nothing drawn, the stream still drawn from (paintOldFan's replay)

    void plot(const int cell, const int x, const int y, const float a, const int grey)
    {
        const CellRect& r = ATLAS.cells[cell];
        if (discard || x < 1 || y < 1 || x >= r.w - 1 || y >= r.h - 1)
        {
            return; // (a clear border: no bleeding between cells)
        }
        za::U8*      p  = &px[static_cast<za::SizeT>(((r.y + y) * ATLAS_W + r.x + x) * 4)];
        const za::U8 al = static_cast<za::U8>(za::clamp(a, 0.f, 1.f) * 255.f);
        if (al > p[3])
        {
            const za::U32 c = d_8to24table[grey & 255];
            p[0]            = static_cast<za::U8>(c & 0xffu);
            p[1]            = static_cast<za::U8>((c >> 8) & 0xffu);
            p[2]            = static_cast<za::U8>((c >> 16) & 0xffu);
            p[3]            = al;
        }
    }
    // A thread from a to b (a pixel wide, now and then broken), its grey from the palette's grey ramp.
    void line(const int cell, const glm::vec2 a, const glm::vec2 b, const float alpha, const float breaks)
    {
        const float len  = glm::length(b - a);
        const int   n    = za::max(static_cast<int>(len * 1.5f), 1);
        int         grey = 9 + static_cast<int>(vrand::xorshift01(rng) * 5.f);
        bool        gap  = false;
        for (int i = 0; i <= n; ++i)
        {
            if ((i & 3) == 0)
            {
                gap  = vrand::xorshift01(rng) < breaks;
                grey = za::clamp(grey + static_cast<int>(vrand::xorshift01(rng) * 3.f) - 1, 7, 14);
            }
            if (!gap)
            {
                const glm::vec2 p = a + (b - a) * (static_cast<float>(i) / static_cast<float>(n));
                plot(cell, static_cast<int>(p.x), static_cast<int>(p.y), alpha, grey);
            }
        }
    }
    // A sagging thread: two halves through a middle pulled toward `toward` by `sag`.
    void sagLine(const int cell, const glm::vec2 a, const glm::vec2 b, const glm::vec2 toward, const float sag, const float alpha)
    {
        const glm::vec2 mid = (a + b) * 0.5f;
        const glm::vec2 m   = mid + (toward - mid) * sag;
        line(cell, a, m, alpha, 0.05f);
        line(cell, m, b, alpha, 0.05f);
    }
    // Specks of dust over the cell: `per64` for a 64 x 64 pixel cell's area.
    void dust(const int cell, const float per64, const float alpha)
    {
        const CellRect& r     = ATLAS.cells[cell];
        const int       count = za::max(static_cast<int>(per64 * static_cast<float>(r.w * r.h) / 4096.f + 0.5f), 1);
        for (int i = 0; i < count; ++i)
        {
            plot(cell,
                 static_cast<int>(vrand::xorshift01(rng) * static_cast<float>(r.w)),
                 static_cast<int>(vrand::xorshift01(rng) * static_cast<float>(r.h)),
                 alpha,
                 5 + static_cast<int>(vrand::xorshift01(rng) * 3.f));
        }
    }
};

// A full web of `rad` pixels, its hub in the cell's middle: spokes and a spiral sagging between them, the spiral's
// turns 3..4.5 units apart at `t` pixels a unit (cobwebres: as far apart in the world whatever the web's size).
void paintHub(Painter& pt, const int cell, const int rad, const float t)
{
    constexpr int   MAX_SPOKES = 20;
    const float     rf         = static_cast<float>(rad);
    const glm::vec2 hub{rf + 2.f, rf + 2.f};
    const int       spokes = za::clamp(6 + rad / 6, 7, MAX_SPOKES);
    float           ang[MAX_SPOKES];
    for (int i = 0; i < spokes; ++i)
    {
        ang[i] = (static_cast<float>(i) + (vrand::xorshift01(pt.rng) - 0.5f) * 0.35f) * 6.2831853f /
                 static_cast<float>(spokes);
        pt.line(cell, hub, hub + glm::vec2{za::cos(ang[i]), za::sin(ang[i])} * rf, 0.85f, 0.04f);
    }
    for (float r = 2.f * t; r < rf - 1.f; r += (3.f + 1.5f * vrand::xorshift01(pt.rng)) * t)
    {
        for (int i = 0; i < spokes; ++i)
        {
            if (vrand::xorshift01(pt.rng) < 0.16f)
            {
                continue;
            }
            const float     a0 = ang[i];
            const float     a1 = ang[(i + 1) % spokes] + (i + 1 == spokes ? 6.2831853f : 0.f);
            const glm::vec2 p0 = hub + glm::vec2{za::cos(a0), za::sin(a0)} * r;
            const glm::vec2 p1 = hub +
                                 glm::vec2{za::cos(a1), za::sin(a1)} * (r * (0.95f + 0.1f * vrand::xorshift01(pt.rng)));
            pt.sagLine(cell, p0, p1, hub, 0.08f, 0.6f);
        }
    }
    pt.dust(cell, 50.f, 0.3f);
}

// The door frames' quarter web as it was before cobwebres (his verdict 2026-12-11: their old look kept), pixel for
// pixel: the old atlas's stream replayed from its start through the full web it drew first (nothing drawn), then the
// fan from the corner (1, 1) of a 64 x 64 cell: its two edges the anchors, arcs between the spokes, a dusty corner.
void paintOldFan(Painter& pt, const int cell)
{
    const za::U32 keep = pt.rng;
    pt.rng             = 0x2545f491u;
    pt.discard         = true;
    {
        const glm::vec2 hub{31.5f, 31.5f};
        constexpr int   spokes = 11;
        float           ang[spokes];
        for (int i = 0; i < spokes; ++i)
        {
            ang[i] = (static_cast<float>(i) + (vrand::xorshift01(pt.rng) - 0.5f) * 0.35f) * 6.2831853f / spokes;
            pt.line(cell, hub, hub + glm::vec2{za::cos(ang[i]), za::sin(ang[i])} * 31.f, 0.85f, 0.04f);
        }
        for (float r = 3.f; r < 30.f; r += 2.4f + vrand::xorshift01(pt.rng) * 1.2f)
        {
            for (int i = 0; i < spokes; ++i)
            {
                if (vrand::xorshift01(pt.rng) < 0.16f)
                {
                    continue;
                }
                const float     a0 = ang[i];
                const float     a1 = ang[(i + 1) % spokes] + (i + 1 == spokes ? 6.2831853f : 0.f);
                const glm::vec2 p0 = hub + glm::vec2{za::cos(a0), za::sin(a0)} * r;
                const glm::vec2 p1 = hub + glm::vec2{za::cos(a1), za::sin(a1)} *
                                               (r * (0.95f + 0.1f * vrand::xorshift01(pt.rng)));
                pt.sagLine(cell, p0, p1, hub, 0.08f, 0.6f);
            }
        }
        pt.dust(cell, 50.f, 0.3f);
    }
    pt.discard = false;
    const glm::vec2 hub{1.f, 1.f};
    constexpr int   spokes = 7;
    float           ang[spokes];
    for (int i = 0; i < spokes; ++i)
    {
        const float t = static_cast<float>(i) / (spokes - 1);
        ang[i]        = (t + (i > 0 && i < spokes - 1 ? (vrand::xorshift01(pt.rng) - 0.5f) * 0.12f : 0.f)) * 1.5707963f;
        pt.line(cell,
                hub,
                hub + glm::vec2{za::cos(ang[i]), za::sin(ang[i])} * 62.f,
                i == 0 || i == spokes - 1 ? 0.9f : 0.8f,
                0.04f);
    }
    for (float r = 5.f; r < 60.f; r += 3.5f + vrand::xorshift01(pt.rng) * 2.f)
    {
        for (int i = 0; i + 1 < spokes; ++i)
        {
            if (vrand::xorshift01(pt.rng) < 0.18f)
            {
                continue;
            }
            const glm::vec2 p0 = hub + glm::vec2{za::cos(ang[i]), za::sin(ang[i])} * r;
            const glm::vec2 p1 = hub + glm::vec2{za::cos(ang[i + 1]), za::sin(ang[i + 1])} *
                                           (r * (0.94f + 0.12f * vrand::xorshift01(pt.rng)));
            pt.sagLine(cell, p0, p1, hub, 0.1f, 0.6f);
        }
    }
    for (int i = 0; i < 120; ++i) // (a dusty sheet in the corner)
    {
        const float a = vrand::xorshift01(pt.rng) * 1.5707963f;
        const float r = vrand::xorshift01(pt.rng) * vrand::xorshift01(pt.rng) * 14.f;
        pt.plot(cell, static_cast<int>(1.f + za::cos(a) * r), static_cast<int>(1.f + za::sin(a) * r), 0.3f, 6);
    }
    pt.dust(cell, 30.f, 0.25f);
    pt.rng = keep;
}

// A sheet `wid` x `hgt` pixels between beams: threads strung across about 2.2 units apart at `t` pixels a unit (more of
// them near the top), sagging, a few hanging loose and a few slanting across.
void paintSheet(Painter& pt, const int cell, const int wid, const int hgt, const float t)
{
    const float wf      = static_cast<float>(wid);
    const float hf      = static_cast<float>(hgt);
    const int   threads = za::clamp(static_cast<int>(hf / (3.f * t)) + 1, 2, 12);
    for (int i = 0; i < threads; ++i)
    {
        const float     y0  = 1.f + (static_cast<float>(i) + 0.2f + 0.6f * vrand::xorshift01(pt.rng)) * (hf - 2.f) /
                                        static_cast<float>(threads) * 0.85f;
        const float     y1  = za::clamp(y0 + (vrand::xorshift01(pt.rng) - 0.5f) * 2.f * t, 1.f, hf);
        const float     ym  = (y0 + y1) * 0.5f;
        const float     sag = (0.6f + 1.6f * vrand::xorshift01(pt.rng)) * t * (0.5f + wf / (96.f * t)); // px down
        const glm::vec2 low{wf * 0.5f + 1.f, hf};
        pt.sagLine(cell, glm::vec2{1.f, y0}, glm::vec2{wf, y1}, low, za::min(sag / za::max(hf - ym, 1.f), 1.f), 0.55f);
    }
    const int hanging = za::max(wid / 16, 1);
    for (int i = 0; i < hanging; ++i)
    {
        const float x = 3.f + vrand::xorshift01(pt.rng) * (wf - 4.f);
        pt.line(cell,
                glm::vec2{x, 1.f},
                glm::vec2{x + (vrand::xorshift01(pt.rng) - 0.5f) * wf * 0.125f,
                          (0.3f + 0.67f * vrand::xorshift01(pt.rng)) * hf},
                0.5f,
                0.08f);
    }
    const int slanting = za::max(wid / 24, 1);
    for (int i = 0; i < slanting; ++i)
    {
        pt.line(cell,
                glm::vec2{1.f, 1.f + vrand::xorshift01(pt.rng) * hf * 0.47f},
                glm::vec2{wf, 1.f + vrand::xorshift01(pt.rng) * hf * 0.78f},
                0.45f,
                0.1f);
    }
    pt.dust(cell, 30.f, 0.2f);
}

// Every cell drawn, the webs' at `t` pixels a unit.
void paintAtlas(Painter& pt, const float t)
{
    pt.px.clear();
    pt.px.resize(static_cast<za::SizeT>(ATLAS_W * ATLAS_H * 4), za::U8{0});
    for (int k = 0; k < HUB_N; ++k)
    {
        paintHub(pt, CELL_HUB0 + k, HUB_R[k], t);
    }
    paintOldFan(pt, CELL_FAN0);
    for (int kw = 0; kw < SHEET_WN; ++kw)
    {
        for (int kh = 0; kh < SHEET_HN; ++kh)
        {
            paintSheet(pt, CELL_SHEET0 + kw * SHEET_HN + kh, SHEET_W[kw], SHEET_H[kh], t);
        }
    }
    // A speck (a fly): a dark round blot
    constexpr float mid = static_cast<float>(SPECK_PX) * 0.5f - 0.5f;
    for (int y = 0; y < SPECK_PX; ++y)
    {
        for (int x = 0; x < SPECK_PX; ++x)
        {
            const float d = glm::length(glm::vec2{static_cast<float>(x) - mid, static_cast<float>(y) - mid});
            pt.plot(CELL_SPECK, x, y, 1.f - smooth(mid * 0.64f, mid * 0.9f, d), 2);
        }
    }
}

// vr_amb_webs_atlas: the atlas written to webs_atlas.png in the game folder (Debug > Ambient: its pictures checked).
void atlasDump_f()
{
    Painter pt;
    paintAtlas(pt, texels());
    const bool ok = Image_WritePNG("webs_atlas.png", pt.px.data(), ATLAS_W, ATLAS_H, 32, false);
    Con_Printf("vr_amb_webs_atlas: %s (%d x %d, %d pictures, %.2f pixels a unit)\n",
               ok ? "webs_atlas.png written" : "could not write webs_atlas.png",
               ATLAS_W,
               ATLAS_H,
               CELL_COUNT,
               static_cast<double>(texels()));
}

// The atlas made (or made again at another vr_amb_webs_texels).
void ensureAtlas()
{
    const float t = texels();
    if (st.atlas != 0 && st.atlasTexels == t)
    {
        return;
    }
    if (st.atlas != 0)
    {
        GL_DeleteNativeTexture(st.atlas);
        st.atlas = 0;
    }
    Painter pt;
    paintAtlas(pt, t);
    st.atlasTexels = t;
    glGenTextures(1, &st.atlas);
    GL_BindNative(GL_TEXTURE0, GL_TEXTURE_2D, st.atlas);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, ATLAS_W, ATLAS_H, 0, GL_RGBA, GL_UNSIGNED_BYTE, pt.px.data());
    glPixelStorei(GL_UNPACK_ALIGNMENT, 4);
    GL_GenerateMipmapFunc(GL_TEXTURE_2D);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST); // (pixel threads, Quake's look)
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    GL_ObjectLabelFunc(GL_TEXTURE, st.atlas, -1, "ambient webs atlas"); // (vr_vram_report)
}

// ---- tearing and burning ------------------------------------------------------------------------------------------

// The point of triangle abc nearest p (Ericson, Real-Time Collision Detection 5.1.5).
[[nodiscard]] glm::vec3 nearestOnTriangle(const glm::vec3& p, const glm::vec3& a, const glm::vec3& b, const glm::vec3& c)
{
    const glm::vec3 ab = b - a, ac = c - a, ap = p - a;
    const float     d1 = glm::dot(ab, ap), d2 = glm::dot(ac, ap);
    if (d1 <= 0.f && d2 <= 0.f)
    {
        return a;
    }
    const glm::vec3 bp = p - b;
    const float     d3 = glm::dot(ab, bp), d4 = glm::dot(ac, bp);
    if (d3 >= 0.f && d4 <= d3)
    {
        return b;
    }
    const float vc = d1 * d4 - d3 * d2;
    if (vc <= 0.f && d1 >= 0.f && d3 <= 0.f)
    {
        return a + ab * (d1 / (d1 - d3));
    }
    const glm::vec3 cp = p - c;
    const float     d5 = glm::dot(ab, cp), d6 = glm::dot(ac, cp);
    if (d6 >= 0.f && d5 <= d6)
    {
        return c;
    }
    const float vb = d5 * d2 - d1 * d6;
    if (vb <= 0.f && d2 >= 0.f && d6 <= 0.f)
    {
        return a + ac * (d2 / (d2 - d6));
    }
    const float va = d3 * d6 - d5 * d4;
    if (va <= 0.f && (d4 - d3) >= 0.f && (d5 - d6) >= 0.f)
    {
        return b + (c - b) * ((d4 - d3) / ((d4 - d3) + (d5 - d6)));
    }
    const float denom = 1.f / (va + vb + vc);
    return a + ab * (vb * denom) + ac * (vc * denom);
}

[[nodiscard]] glm::vec3 nearestOnWeb(const Web& w, const glm::vec3& p)
{
    glm::vec3 q = nearestOnTriangle(p, w.p[0], w.p[1], w.p[2]);
    if (w.kind == Kind::Beam)
    {
        const glm::vec3 q2 = nearestOnTriangle(p, w.p[0], w.p[2], w.p[3]);
        q                  = glm::length(q2 - p) < glm::length(q - p) ? q2 : q;
    }
    return q;
}

[[nodiscard]] float distToSegment(const glm::vec3& p, const glm::vec3& a, const glm::vec3& b)
{
    const glm::vec3 ab = b - a;
    const float     l2 = glm::dot(ab, ab);
    const float     t  = l2 > 1e-6f ? za::clamp(glm::dot(p - a, ab) / l2, 0.f, 1.f) : 0.f;
    return glm::length(a + ab * t - p);
}

[[nodiscard]] float cross2(const glm::vec2& a, const glm::vec2& b, const glm::vec2& c)
{
    return (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
}

[[nodiscard]] bool segmentsCross(const glm::vec2& a, const glm::vec2& b, const glm::vec2& c, const glm::vec2& d)
{
    const float d1 = cross2(c, d, a), d2 = cross2(c, d, b), d3 = cross2(a, b, c), d4 = cross2(a, b, d);
    return ((d1 > 0.f) != (d2 > 0.f)) && ((d3 > 0.f) != (d4 > 0.f));
}

// Segment ab through triangle pqr (2D): an end inside it, or crossing one of its sides.
[[nodiscard]] bool segmentCrossesTriangle(const glm::vec2& a,
                                          const glm::vec2& b,
                                          const glm::vec2& p,
                                          const glm::vec2& q,
                                          const glm::vec2& r)
{
    const auto inside = [&](const glm::vec2& x)
    {
        const float s0 = cross2(p, q, x), s1 = cross2(q, r, x), s2 = cross2(r, p, x);
        return (s0 >= 0.f && s1 >= 0.f && s2 >= 0.f) || (s0 <= 0.f && s1 <= 0.f && s2 <= 0.f);
    };
    return inside(a) || inside(b) || segmentsCross(a, b, p, q) || segmentsCross(a, b, q, r) || segmentsCross(a, b, r, p);
}

void noteRecent(const glm::vec3& at)
{
    st.recent[st.recentNext] = Recent{at, static_cast<float>(cl.time)};
    st.recentNext            = (st.recentNext + 1) % RECENT_MAX;
}

// A web's first damage (the stats, vr_amb_webs_test's "torn" checks)
void markTorn(Web& w, const glm::vec3& at, const glm::vec3& dir, const float r)
{
    if (w.tearT >= 0.f)
    {
        return;
    }
    w.tearT   = static_cast<float>(cl.time);
    w.tearAt  = at;
    w.tearR   = r;
    w.tearDir = dir;
    ++st.stats.torn;
}

// A hole torn at `at` (a shot, a push that snapped the threads): `radius` the passer's size.
void tear(Web& w, const glm::vec3& at, const glm::vec3& dir, const float radius)
{
    if (w.burnT >= 0.f || w.cutCount >= MAX_CUTS)
    {
        return;
    }
    const float r = za::clamp(vr_amb_webs_hole.value, 0.f, 3.f) * w.radius + radius;
    for (int i = 0; i < w.cutCount; ++i)
    {
        if (w.cuts[i].hole && glm::length(w.cuts[i].a - at) < w.cuts[i].gap)
        {
            return; // (through a hole already there)
        }
    }
    Cut& c = w.cuts[w.cutCount++];
    c      = Cut{};
    c.a    = at;
    c.b    = at;
    c.dir  = dir;
    c.t    = static_cast<float>(cl.time);
    c.gap  = r;
    c.hole = true;
    markTorn(w, at, dir, r);
    noteRecent(at);
}

// A blade's line across web w from `a` to `b` (on its plane, inside it): the threads it crosses cut; through its middle
// the web tears open (its halves fall slack), else the cut threads near the line droop from their other anchor.
void spawnPieces(const Web& w, const glm::vec3& a, const glm::vec3& b, const glm::vec3& dir);
void addCut(Web& w, const glm::vec3& a, const glm::vec3& b, const glm::vec3& dir)
{
    if (w.burnT >= 0.f)
    {
        return;
    }
    const float now = static_cast<float>(cl.time);
    // (the same blade's next frame of one stroke: the line goes on)
    for (int i = 0; i < w.cutCount; ++i)
    {
        Cut&        c    = w.cuts[i];
        const float near = za::max(4.f, w.radius * 0.25f);
        if (!c.hole && now - c.lastT < 0.1f && (distToSegment(a, c.a, c.b) < near || distToSegment(b, c.a, c.b) < near))
        {
            // (the line: the two of its ends and the new ones farthest apart)
            const glm::vec3 pts[4]{c.a, c.b, a, b};
            float           best = -1.f;
            for (int p = 0; p < 4; ++p)
            {
                for (int q = p + 1; q < 4; ++q)
                {
                    if (glm::length(pts[q] - pts[p]) > best)
                    {
                        best = glm::length(pts[q] - pts[p]);
                        c.a  = pts[p];
                        c.b  = pts[q];
                    }
                }
            }
            const glm::vec3 across = glm::cross(w.n, c.b - c.a);
            c.perp                 = glm::length(across) > 1e-4f ? glm::normalize(across) : c.perp;
            c.lastT                = now;
            if (distToSegment(w.centre, c.a, c.b) < w.radius * 0.3f) // (on through its middle now: it falls open)
            {
                const float slack = za::clamp(vr_amb_webs_cut_slack.value, 0.f, 4.f);
                c.reach           = w.radius * 0.9f;
                c.slack           = w.radius * 0.45f * slack;
                c.open            = w.radius * 0.18f * slack;
            }
            return;
        }
    }
    if (w.cutCount >= MAX_CUTS)
    {
        return;
    }
    const float slack      = za::clamp(vr_amb_webs_cut_slack.value, 0.f, 4.f);
    const bool  middle     = distToSegment(w.centre, a, b) < w.radius * 0.3f;
    Cut&        c          = w.cuts[w.cutCount++];
    c                      = Cut{};
    c.a                    = a;
    c.b                    = b;
    c.dir                  = dir;
    const glm::vec3 across = glm::cross(w.n, b - a);
    c.perp                 = glm::length(across) > 1e-4f ? glm::normalize(across) : glm::vec3{0.f, 0.f, 1.f};
    c.t                    = now;
    c.lastT                = now;
    c.reach                = w.radius * (middle ? 0.9f : 0.45f);
    c.slack                = w.radius * (middle ? 0.45f : 0.15f) * slack;
    c.open                 = middle ? w.radius * 0.18f * slack : 1.2f;
    markTorn(w, (a + b) * 0.5f, dir, 0.f);
    ++st.stats.cuts;
    noteRecent((a + b) * 0.5f);
    spawnPieces(w, a, b, dir);
}

void burn(Web& w, const glm::vec3& from)
{
    if (w.burnT >= 0.f)
    {
        return;
    }
    w.burnT  = static_cast<float>(cl.time);
    w.burnAt = nearestOnWeb(w, from);
    if (!burnfx::fireShown())
    {
        w.gone = true;
    }
    ++st.stats.burnt;
}

// burnall: a web burns as the grass does (vr_burnfx.hpp: one fire's speed and time; gl_shaders.h ambwebs: its look).
// The seconds the fire's front takes along the web to a point `d` units from where the flame touched it, and the
// seconds a thread is alight once the front is there (thin and dry: WEB_TIME of a blade's, its front at WEB_SPEED of the grass's).
[[nodiscard]] float webFrontTime(const float d)
{
    const float speed = burnfx::fireSpeed() * burnfx::WEB_SPEED;
    return speed > 0.f ? d / speed : 0.f;
}

[[nodiscard]] float webFireTime()
{
    return burnfx::fireTime() * burnfx::WEB_TIME;
}

// (with the Burning Glow at 0 a web that catches is gone at once, as the grass is burnt at once)
[[nodiscard]] bool burntOut(const Web& w)
{
    return w.gone || w.carved ||
           (w.burnT >= 0.f &&
            (!burnfx::fireShown() ||
             static_cast<float>(cl.time) - w.burnT > webFrontTime(w.radius * 2.f) + burnfx::WEB_UNEVEN + webFireTime()));
}

// A slow passer (you, a hand, a walking monster) pressing on web w at its nearest point q: the web gives (stretches
// along the push), and past vr_amb_webs_body_stretch the threads it presses snap (a hole its size).
void press(Web& w, const Mover& mv, const glm::vec3& dir)
{
    const float s0 = glm::dot(mv.from - w.p[0], w.n);
    const float s1 = glm::dot(mv.to - w.p[0], w.n);
    // (its middle went through the web's plane this frame: where, and was that on the web)
    const bool      crossed = (s0 > 0.f) != (s1 > 0.f);
    const glm::vec3 through = crossed ? mv.from + (mv.to - mv.from) * (s0 / (s0 - s1)) : mv.to;
    const glm::vec3 q       = nearestOnWeb(w, through);
    const float     dist    = glm::length(q - through);
    if (dist > mv.radius)
    {
        return;
    }
    for (int i = 0; i < w.cutCount; ++i)
    {
        const Cut& c = w.cuts[i];
        if (c.hole ? glm::length(q - c.a) < c.gap * 0.9f : distToSegment(q, c.a, c.b) < mv.radius + 1.f)
        {
            return; // (going through a hole or a slit already there)
        }
    }
    const float side = za::fabs(s0) > 0.01f ? (s0 > 0.f ? 1.f : -1.f) : (glm::dot(dir, w.n) > 0.f ? -1.f : 1.f);
    // (over its face: how far the passer's front pressed past the web's rest; at an edge, how far into it; its middle
    // through the web's face: the threads it pressed have snapped)
    const bool  over = glm::length(q - (through - w.n * glm::dot(through - w.p[0], w.n))) < 0.5f;
    const float push = over ? mv.radius - side * s1 : mv.radius - dist;
    if (push > za::clamp(vr_amb_webs_body_stretch.value, 0.f, 64.f) || (crossed && over))
    {
        tear(w, q, dir, mv.radius);
        ++st.stats.snaps;
        w.strain = 0.f;
        return;
    }
    if (push > w.strain)
    {
        w.strain    = push;
        w.strainAt  = q;
        w.strainDir = w.n * -side;
        w.strainMax = za::max(w.strainMax, push);
    }
}

// A mover's sweep this frame against every web near it: a fast one (a shot, a flying gib) tears each it goes through
// where it went; a slow one (`gentle`: you, your hands, a walking monster) presses it (press: it stretches, then snaps).
void sweep(const Mover& mv, const bool gentle = false)
{
    const glm::vec3 d     = mv.to - mv.from;
    const float     len   = glm::length(d);
    const glm::vec3 dir   = len > 1e-3f ? d / len : glm::vec3{0.f, 0.f, -1.f};
    const int       steps = za::clamp(static_cast<int>(len / za::max(mv.radius, 1.f)) + 1, 1, 16);
    if (gentle && vr_amb_webs_body_tear.value == 0.f)
    {
        return;
    }
    for (Web& w : st.webs)
    {
        if (w.burnT >= 0.f || w.cutCount >= MAX_CUTS || w.carved)
        {
            continue;
        }
        // (the sweep's segment against its bounding sphere first)
        const float t  = len > 1e-3f ? za::clamp(glm::dot(w.centre - mv.from, dir), 0.f, len) : 0.f;
        const float dc = glm::length(mv.from + dir * t - w.centre);
        if (dc > w.radius + mv.radius)
        {
            continue;
        }
        if (gentle)
        {
            press(w, mv, dir);
            continue;
        }
        for (int s = 0; s <= steps; ++s)
        {
            const glm::vec3 p = mv.from + d * (static_cast<float>(s) / static_cast<float>(steps));
            const glm::vec3 q = nearestOnWeb(w, p);
            if (glm::length(q - p) <= mv.radius)
            {
                tear(w, q, dir, mv.radius);
                ++st.stats.moverTears;
                break;
            }
        }
    }
}

[[nodiscard]] bool bodyModel(const qmodel_t* m)
{
    return m && m->type == mod_alias;
}

// ---- blades (webcut) ------------------------------------------------------------------------------------------------

// Segment [a, b] clipped to web w's outline (its plane's triangle or quad); false if none of it is inside.
[[nodiscard]] bool clipToWeb(const Web& w, glm::vec3& a, glm::vec3& b)
{
    const int count = w.kind == Kind::Beam ? 4 : 3;
    glm::vec3 mid{0.f};
    for (int i = 0; i < count; ++i)
    {
        mid += w.p[i];
    }
    mid /= static_cast<float>(count);
    float           t0 = 0.f, t1 = 1.f;
    const glm::vec3 d = b - a;
    for (int i = 0; i < count; ++i)
    {
        const glm::vec3 e0 = w.p[i], e1 = w.p[(i + 1) % count];
        glm::vec3       in = glm::cross(w.n, e1 - e0);
        if (glm::dot(in, mid - e0) < 0.f)
        {
            in = -in;
        }
        const float num = glm::dot(in, a - e0);
        const float den = glm::dot(in, d);
        if (za::fabs(den) < 1e-6f)
        {
            if (num < 0.f)
            {
                return false;
            }
            continue;
        }
        const float t = -num / den;
        if (den > 0.f)
        {
            t0 = za::max(t0, t);
        }
        else
        {
            t1 = za::min(t1, t);
        }
    }
    if (t1 - t0 < 1e-4f)
    {
        return false;
    }
    const glm::vec3 a0 = a;
    a                  = a0 + d * t0;
    b                  = a0 + d * t1;
    return true;
}

// A blade's sweep this frame: its edge from (a0, b0) to (a1, b1). Each web the swept quad passes through is cut along
// the line where it crossed the web's plane. The cuts made.
int bladeSweep(const glm::vec3& a0, const glm::vec3& b0, const glm::vec3& a1, const glm::vec3& b1, const glm::vec3& vel)
{
    int made = 0;
    if (vr_amb_webs_cut.value == 0.f)
    {
        return made;
    }
    const glm::vec3 lo  = glm::min(glm::min(a0, b0), glm::min(a1, b1));
    const glm::vec3 hi  = glm::max(glm::max(a0, b0), glm::max(a1, b1));
    const float     sp  = glm::length(vel);
    const glm::vec3 dir = sp > 1e-3f ? vel / sp : glm::vec3{0.f, 0.f, -1.f};
    const glm::vec3 quad[4]{a0, b0, b1, a1};
    for (Web& w : st.webs)
    {
        if (w.burnT >= 0.f || burntOut(w))
        {
            continue;
        }
        const glm::vec3 c = glm::clamp(w.centre, lo, hi);
        if (glm::length(c - w.centre) > w.radius)
        {
            continue;
        }
        // (where the quad's edges cross the plane)
        glm::vec3 hit[4];
        int       hits = 0;
        for (int i = 0; i < 4 && hits < 4; ++i)
        {
            const glm::vec3& p   = quad[i];
            const glm::vec3& q   = quad[(i + 1) % 4];
            const float      sp0 = glm::dot(p - w.p[0], w.n);
            const float      sq  = glm::dot(q - w.p[0], w.n);
            if ((sp0 < 0.f) != (sq < 0.f))
            {
                hit[hits++] = p + (q - p) * (sp0 / (sp0 - sq));
            }
        }
        if (hits < 2)
        {
            continue;
        }
        glm::vec3 a = hit[0], b = hit[1];
        if (glm::length(b - a) < 0.5f || !clipToWeb(w, a, b))
        {
            continue;
        }
        addCut(w, a, b, dir);
        ++made;
    }
    return made;
}

// Your hands' blades this frame (VR or the flat screen's melee swing: the hands as drawn, vr_grasshands.cpp's points).
void bladesFrame(LocalSweeps& local)
{
    if (vr_amb_webs_cut.value == 0.f)
    {
        local.bladeAt[0] = local.bladeAt[1] = -10;
        return;
    }
    const double t0 = Sys_DoubleTime();
    for (int h = 0; h < 2; ++h)
    {
        constexpr int ROOM = 10;
        float         at[ROOM * 3], rad[ROOM], vel[ROOM * 3], ha[3], hb[3];
        int           slot = -2;
        const int     n    = grass::grasshands::handPoints(h, at, rad, vel, ROOM, ha, hb, slot);
        if (n < 2)
        {
            local.bladeAt[h] = -10;
            continue;
        }
        float     fastest = 0.f;
        glm::vec3 fastVel{0.f};
        for (int i = 1; i < n; ++i)
        {
            const glm::vec3 v{vel[i * 3], vel[i * 3 + 1], vel[i * 3 + 2]};
            if (glm::length(v) > fastest)
            {
                fastest = glm::length(v);
                fastVel = v;
            }
        }
        const glm::vec3 a{ha[0], ha[1], ha[2]}, b{hb[0], hb[1], hb[2]};
        st.stats.bladeSlot  = slot;
        st.stats.bladeSpeed = za::max(st.stats.bladeSpeed, fastest);
        st.stats.bladeLen   = glm::length(b - a);
        st.stats.bladeHeld  = grass::grasshands::bladeHeld(h, slot); // (false for slot < 0)
        // (cutburn, his words 2026-12-05: cobwebs are light, "any melee weapon" cuts them: the crowbar, a gun's barrel)
        if (local.bladeAt[h] == host_framecount - 1 && slot >= 0 && fastest >= vr_amb_webs_cut_speed.value &&
            glm::length(a - local.bladeA[h]) < 24.f) // (a jump: a teleport, a new pose)
        {
            (void)bladeSweep(local.bladeA[h], local.bladeB[h], a, b, fastVel);
        }
        local.bladeA[h]  = a;
        local.bladeB[h]  = b;
        local.bladeAt[h] = host_framecount;
    }
    st.stats.cutMs = st.stats.cutMs * 0.95 + (Sys_DoubleTime() - t0) * 1000.0 * 0.05;
}

// ---- loose pieces ---------------------------------------------------------------------------------------------------

// The atlas uv (in the web's cell, 0..1) at point p of web w (on its plane)
[[nodiscard]] glm::vec2 uvAt(const Web& w, const glm::vec3& p)
{
    const auto bary = [&](const int i0, const int i1, const int i2, glm::vec3& out)
    {
        const glm::vec3 v0 = w.p[i1] - w.p[i0], v1 = w.p[i2] - w.p[i0], v2 = p - w.p[i0];
        const float     d00 = glm::dot(v0, v0), d01 = glm::dot(v0, v1), d11 = glm::dot(v1, v1);
        const float     d20 = glm::dot(v2, v0), d21 = glm::dot(v2, v1);
        const float     den = d00 * d11 - d01 * d01;
        if (za::fabs(den) < 1e-6f)
        {
            out = glm::vec3{1.f, 0.f, 0.f};
            return;
        }
        const float v = (d11 * d20 - d01 * d21) / den;
        const float u = (d00 * d21 - d01 * d20) / den;
        out           = glm::vec3{1.f - v - u, v, u};
    };
    glm::vec3 k;
    bary(0, 1, 2, k);
    if (w.kind == Kind::Beam && k.z > 0.f && k.y < 0.f)
    {
        bary(0, 2, 3, k);
        return w.uv[0] * k.x + w.uv[2] * k.y + w.uv[3] * k.z;
    }
    return w.uv[0] * k.x + w.uv[1] * k.y + w.uv[2] * k.z;
}

[[nodiscard]] glm::vec3 bakedLight(const Web& w);

void spawnPieces(const Web& w, const glm::vec3& a, const glm::vec3& b, const glm::vec3& dir)
{
    const int count = za::clamp(static_cast<int>(vr_amb_webs_cut_pieces.value + 0.5f), 0, 8);
    if (count == 0)
    {
        return;
    }
    const glm::vec3 lit = glm::max(bakedLight(w), glm::vec3{LIGHT_FLOOR}) * za::clamp(vr_amb_webs_bright.value, 0.f, 4.f);
    const glm::vec3 down{0.f, 0.f, -1.f};
    const float     drop = reach(cl.worldmodel, (a + b) * 0.5f, down, 1024.f);
    for (int i = 0; i < count; ++i)
    {
        if (st.pieceCount >= MAX_PIECES)
        {
            for (int k = 1; k < MAX_PIECES; ++k)
            {
                st.pieces[k - 1] = st.pieces[k];
            }
            --st.pieceCount;
        }
        const za::U32 seed = hashU32(static_cast<za::U32>(w.key) ^ static_cast<za::U32>(w.key >> 32) ^
                                     (static_cast<za::U32>(st.stats.pieces) * 0x9e3779b9u));
        Piece&        p    = st.pieces[st.pieceCount++];
        const float   f    = (static_cast<float>(i) + 0.5f) / static_cast<float>(count);
        p                  = Piece{};
        p.pos              = a + (b - a) * f;
        p.vel              = dir * (10.f + 12.f * hash01(seed)) + glm::vec3{0.f, 0.f, 4.f};
        p.t                = static_cast<float>(cl.time);
        p.floorZ           = (a.z + b.z) * 0.5f - drop + 0.5f;
        p.size             = (1.8f + 2.2f * hash01(seed ^ 0x51u)) * za::clamp(vr_amb_webs_size.value, 0.3f, 2.5f);
        p.spin             = 6.283f * hash01(seed ^ 0x77u);
        p.spinRate         = (hash01(seed ^ 0x99u) - 0.5f) * 3.f;
        p.phase            = 6.283f * hash01(seed ^ 0x3au);
        const glm::vec2 uv = uvAt(w, p.pos);
        const CellRect& cr = ATLAS.cells[w.cell];
        p.du[0]            = za::clamp(p.size * w.texels / static_cast<float>(cr.w), 0.03f, 0.4f); // (cobwebres)
        p.du[1]            = za::clamp(p.size * w.texels / static_cast<float>(cr.h), 0.03f, 0.4f);
        p.uv[0]            = za::clamp(uv.x, p.du[0], 1.f - p.du[0]);
        p.uv[1]            = za::clamp(uv.y, p.du[1], 1.f - p.du[1]);
        p.cell             = w.cell;
        p.rgb[0]           = static_cast<za::U8>(za::clamp(lit.x * 0.5f, 0.f, 1.f) * 255.f);
        p.rgb[1]           = static_cast<za::U8>(za::clamp(lit.y * 0.5f, 0.f, 1.f) * 255.f);
        p.rgb[2]           = static_cast<za::U8>(za::clamp(lit.z * 0.5f, 0.f, 1.f) * 255.f);
        ++st.stats.pieces;
    }
}

// The pieces drift down (light: terminal speed PIECE_FALL, a sideways flutter), lie, fade (vr_amb_webs_cut_life).
void piecesStep()
{
    const float dt   = static_cast<float>(za::clamp(cl.time - st.piecesTime, 0.0, 0.1));
    st.piecesTime    = cl.time;
    const float now  = static_cast<float>(cl.time);
    const float life = za::clamp(vr_amb_webs_cut_life.value, 0.2f, 60.f);
    int         keep = 0;
    for (int i = 0; i < st.pieceCount; ++i)
    {
        Piece& p = st.pieces[i];
        if (now - p.t > life)
        {
            continue;
        }
        if (p.pos.z > p.floorZ)
        {
            p.vel.x *= 1.f - za::min(dt * 2.5f, 1.f);
            p.vel.y *= 1.f - za::min(dt * 2.5f, 1.f);
            p.vel.z = za::max(p.vel.z - 60.f * dt, -PIECE_FALL);
            p.pos += p.vel * dt;
            p.spin += p.spinRate * dt;
            p.pos.z = za::max(p.pos.z, p.floorZ);
        }
        st.pieces[keep++] = p;
    }
    st.pieceCount = keep;
}

// The pieces' quads (a flat scrap of the web's own texture, turning as it drifts, fading at the end).
void piecesVertices()
{
    const float now  = static_cast<float>(cl.time);
    const float life = za::clamp(vr_amb_webs_cut_life.value, 0.2f, 60.f);
    const float a0   = za::clamp(vr_amb_webs_alpha.value, 0.f, 1.f);
    for (int i = 0; i < st.pieceCount; ++i)
    {
        const Piece& p     = st.pieces[i];
        const float  age   = now - p.t;
        const float  alpha = a0 * (1.f - smooth(life - 1.f, life, age));
        const bool   lying = p.pos.z <= p.floorZ + 0.01f;
        const float  tilt  = lying ? 0.f : 0.9f + 0.4f * za::sin(age * 3.1f + p.phase);
        const glm::vec3 sway = lying ? glm::vec3{0.f}
                                     : glm::vec3{za::sin(age * 2.3f + p.phase), za::cos(age * 1.9f + p.phase), 0.f} * 2.f;
        const glm::vec3 c = p.pos + sway;
        const glm::vec3 u{za::cos(p.spin), za::sin(p.spin), 0.f};
        const glm::vec3 side{-u.y, u.x, 0.f};
        const glm::vec3 v = side * za::cos(tilt) + glm::vec3{0.f, 0.f, za::sin(tilt)};
        const float     s = p.size;
        const glm::vec3 q[4]{c - u * s - v * s, c + u * s - v * s, c + u * s + v * s, c - u * s + v * s};
        const float     du = p.du[0];
        const float     dv = p.du[1];
        float           uv[4][2];
        cellUv(p.cell, p.uv[0] - du, p.uv[1] + dv, uv[0]);
        cellUv(p.cell, p.uv[0] + du, p.uv[1] + dv, uv[1]);
        cellUv(p.cell, p.uv[0] + du, p.uv[1] - dv, uv[2]);
        cellUv(p.cell, p.uv[0] - du, p.uv[1] - dv, uv[3]);
        const za::U8 al = static_cast<za::U8>(za::clamp(alpha, 0.f, 1.f) * 255.f);
        for (const int k : {0, 1, 2, 0, 2, 3})
        {
            st.verts.pushBack(Vertex{{q[k].x, q[k].y, q[k].z}, {uv[k][0], uv[k][1]}, {p.rgb[0], p.rgb[1], p.rgb[2], al}});
        }
    }
}

// The webs the hot things burn: one in flight those it goes through, every frame; the others (every `tick`) those near
// their flame, foot to tip.
void burnHot(const za::Span<const hot::Source> hots, const bool tick)
{
    const float r = za::clamp(vr_amb_webs_burn.value, 0.f, 2000.f) / 3.f;
    for (za::SizeT i = 0; i < hots.size() && r > 0.f; ++i)
    {
        const hot::Source& s = hots[i];
        if (!tick && !s.moving)
        {
            continue;
        }
        // (a held torch's: its flame at the web; a metre off it caught before)
        const float reach = s.kind == hot::Kind::Torch && !s.standing ? TORCH_REACH * s.grow
                            : s.moving                                ? s.size + 4.f
                                                                      : r * s.grow;
        for (Web& w : st.webs)
        {
            // (the flame's nearest point to it, foot to tip)
            const glm::vec3 p = s.moving
                                    ? s.at
                                    : glm::vec3{s.at.x, s.at.y, za::clamp(w.centre.z, s.bottom, za::max(s.bottom, s.top))};
            if (w.burnT < 0.f && !w.carved && glm::length(w.centre - p) < reach + w.radius * 0.5f)
            {
                burn(w, p);
                if (!s.standing)
                {
                    burnfx::lit(w.burnAt, w.radius * WEB_FIRE);
                }
                if (cl.time - st.builtTime < 3.0)
                {
                    w.gone = true; // (by a flame from the start, a torch's: never there, no glow)
                    --st.stats.burnt;
                }
            }
        }
    }
}

// Every seat gets one pass with its own rig. Remote players in two seats' PVS
// share history by entity number. Never bridge a missing update or a teleport.
void playerTears(const SeatCtx& ctx)
{
    LocalSweeps& local = st.local.get(ctx);
    if (local.seen == host_framecount || vr_amb_webs_tear.value == 0.f)
    {
        return;
    }
    local.seen = host_framecount;
    bladesFrame(local);
    const float far = za::clamp(vr_amb_webs_distance.value, 100.f, 8000.f);
    forEachVisiblePlayer(ctx,
                         [&](const PlayerSample& p)
    {
        const bool self = p.entNum == ctx.viewEntity();
        if (!self && (!p.isRemote() || glm::length(p.origin - ctx.eye()) > far))
        {
            return;
        }
        PlayerMotion& prev = self ? local.motion : st.remote[p.entNum];
        if (prev.frame == host_framecount)
        {
            return;
        }
        if (prev.player == p.entNum && prev.frame == host_framecount - 1 && glm::length(p.origin - prev.body) < 200.f)
        {
            for (float dz : {-12.f, 8.f, 26.f})
            {
                const glm::vec3 offset{0.f, 0.f, dz};
                sweep(Mover{prev.body + offset, p.origin + offset, 14.f}, true);
            }
            if (glm::length(p.head - prev.head) < 200.f)
            {
                sweep(Mover{prev.head, p.head, 6.f}, true);
            }
            for (int h = 0; h < 2; ++h)
            {
                if (prev.hasHand[h] && p.hasHand[h] && glm::length(p.handPos[h] - prev.hands[h]) < 100.f)
                {
                    sweep(Mover{prev.hands[h], p.handPos[h], HAND_RADIUS}, true);
                }
            }
        }
        prev.player = p.entNum;
        prev.frame  = host_framecount;
        prev.body   = p.origin;
        prev.head   = p.head;
        for (int h = 0; h < 2; ++h)
        {
            prev.hasHand[h] = p.hasHand[h];
            prev.hands[h]   = p.handPos[h];
        }
    });
}

// One shared step for spring return, non-player movers and flames.
void tearsAndBurns(const SeatCtx& ctx)
{
    // (a push let go: the web springs back)
    const float springDt = static_cast<float>(za::clamp(cl.time - cl.oldtime, 0.0, 0.1));
    for (Web& w : st.webs)
    {
        if (w.strain > 0.f)
        {
            w.strain = w.strain > 0.05f ? w.strain * za::exp(-springDt * 14.f) : 0.f;
        }
    }
    if (vr_amb_webs_tear.value != 0.f)
    {
        playerTears(ctx);
        const glm::vec3& view = ctx.eye();

        // What you see moving
        const float far = za::clamp(vr_amb_webs_distance.value, 100.f, 8000.f);
        if (st.lastPos.size() < static_cast<za::SizeT>(cl_max_edicts))
        {
            st.lastPos.resize(static_cast<za::SizeT>(cl_max_edicts), glm::vec3{0.f});
            st.lastFrame.resize(static_cast<za::SizeT>(cl_max_edicts), -10);
        }
        for (int i = 0; i < cl_numvisedicts; ++i)
        {
            const entity_t* e = cl_visedicts[i];
            if (!e || !bodyModel(e->model) || e < cl_entities || e >= cl_entities + cl_max_edicts)
            {
                continue;
            }
            const int num = static_cast<int>(e - cl_entities);
            if ((num >= 1 && num <= ctx.client().maxclients) || num == ctx.viewEntity())
            {
                continue; // players were already sampled, including avatars
            }
            const glm::vec3 p{e->origin[0], e->origin[1], e->origin[2]};
            const za::SizeT k     = static_cast<za::SizeT>(num);
            const bool      known = st.lastFrame[k] == host_framecount - 1;
            const glm::vec3 from  = st.lastPos[k];
            st.lastPos[k]         = p;
            st.lastFrame[k]       = host_framecount;
            if (!known || glm::length(p - from) < 0.25f || glm::length(p - from) > 300.f || glm::length(p - view) > far)
            {
                continue;
            }
            const glm::vec3 mins{e->model->mins[0], e->model->mins[1], e->model->mins[2]};
            const glm::vec3 maxs{e->model->maxs[0], e->model->maxs[1], e->model->maxs[2]};
            const float     halfW = za::clamp(za::max(maxs.x - mins.x, maxs.y - mins.y) * 0.5f, 3.f, 32.f);
            const float     midZ  = (mins.z + maxs.z) * 0.5f;
            const float     halfH = za::max((maxs.z - mins.z) * 0.5f - halfW, 0.f);
            const float     dtE   = static_cast<float>(za::max(cl.time - cl.oldtime, 1e-3));
            const bool      slow  = glm::length(p - from) / dtE < FAST_MOVER;
            for (const float dz : {midZ - halfH, midZ + halfH})
            {
                sweep(Mover{from + glm::vec3{0.f, 0.f, dz}, p + glm::vec3{0.f, 0.f, dz}, halfW}, slow);
                if (halfH <= 0.f)
                {
                    break;
                }
            }
        }
    }
    // The hot things (vr_hotsources.cpp: a burning body's, a torch's, a fireball, the flamethrower's, a flare, a lava
    // nail): the webs within a third of the burn radius burnt; those still every 0.2 s, those in flight every frame
    // (within their own size: the thing goes through)
    const bool tick = cl.time >= st.nextFlames || st.nextFlames - cl.time > 0.2; // (cl.time gone back: a load)
    st.nextFlames   = tick ? cl.time + 0.2 : st.nextFlames;
    burnHot(hot::sources(), tick);
}

// ---- the vertices ---------------------------------------------------------------------------------------------------

void gatherLights()
{
    st.lightCount = 0;
    for (int i = 0; i < r_framedata.numlights && i < MAX_DLIGHTS && st.lightCount < WEB_LIGHTS; ++i)
    {
        const gpulight_t& l = r_lightbuffer.lights[i];
        if (l.shadow[3] != 0.f || l.gatelo[3] != 0.f || l.radius <= 0.f)
        {
            continue; // (a map light's shadow entry, a light through a portal, none)
        }
        const glm::vec3 axis{l.spot[0], l.spot[1], l.spot[2]};
        st.lights[st.lightCount++] = FrameLight{{l.pos[0], l.pos[1], l.pos[2]},
                                                l.radius,
                                                {l.color[0], l.color[1], l.color[2]},
                                                glm::dot(axis, axis) > 0.f ? glm::vec4{axis, l.spot[3]} : glm::vec4{0.f}};
    }
}

[[nodiscard]] glm::vec3 bakedLight(const Web& w)
{
    glm::vec3 c{0.f};
    for (int i = 0; i < 4 && w.styles[i] != 255; ++i)
    {
        c += w.light[i] * (w.styles[i] < MAX_LIGHTSTYLES ? r_lightbuffer.lightstyles[w.styles[i]] : 1.f);
    }
    return c;
}

// The dynamic lights at p (a spot's only in its cone), 1: Quake's full light.
[[nodiscard]] glm::vec3 dynamicLight(const glm::vec3& p, const int* near, const int nearCount)
{
    glm::vec3 c{0.f};
    for (int k = 0; k < nearCount; ++k)
    {
        const FrameLight& l  = st.lights[near[k]];
        const glm::vec3   to = p - l.pos;
        const float       d2 = glm::dot(to, to);
        if (d2 >= l.radius * l.radius)
        {
            continue;
        }
        const float dist = za::sqrt(d2);
        float       add  = l.radius - dist;
        if (l.spot.w != 0.f && dist > 1e-3f)
        {
            const float t = za::clamp(l.spot.w - glm::dot(glm::vec3{l.spot}, to) / dist, 0.f, 1.f);
            add *= 1.f - t * t * (3.f - 2.f * t);
        }
        c += za::max(add, 0.f) * l.color * (1.f / 128.f);
    }
    return c;
}

// The vertices of every web near enough and in view (with a margin: the other eye) for this frame.
void buildVertices(const glm::vec3& view)
{
    st.verts.clear();
    st.alightVerts = 0;
    st.stats.drawn = 0;
    gatherLights();
    const float     far    = za::clamp(vr_amb_webs_distance.value, 100.f, 8000.f);
    const float     now    = static_cast<float>(cl.time);
    const int       lv     = level();
    const int       nWhole = lv == 1 ? 2 : lv == 2 ? 4 : 6; // (its grid: Low 2, Medium 4, High 6 across; cut: CUT_GRID)
    const float     alpha0 = za::clamp(vr_amb_webs_alpha.value, 0.f, 1.f);
    const float     bright = za::clamp(vr_amb_webs_bright.value, 0.f, 4.f);
    const float     sway   = za::clamp(vr_amb_webs_sway.value, 0.f, 10.f);
    const float     flutT  = za::max(vr_amb_webs_flutter.value, 0.05f);
    const bool      show   = vr_amb_webs_show.value != 0.f;
    const glm::vec3 down{0.f, 0.f, -1.f};
    struct GridPoint
    {
        glm::vec3 pos;
        glm::vec2 flat; // its rest place in the web's plane (a cut's slit: the triangles it crosses left out)
        float     u, v;
        za::U8    rgba[4];
        float     fire; // (burnall: Vertex::fire)
    };
    GridPoint grid[(MAX_GRID + 1) * (MAX_GRID + 1)];
    int       nearLights[WEB_LIGHTS];
    st.stats.trisCut     = 0;
    st.stats.trisCutWebs = 0;
    for (Web& w : st.webs)
    {
        const float dist = glm::length(w.centre - view);
        if (dist > far + w.radius || burntOut(w))
        {
            continue;
        }
        vec3_t mins{w.centre.x - w.radius - 16.f, w.centre.y - w.radius - 16.f, w.centre.z - w.radius - 16.f};
        vec3_t maxs{w.centre.x + w.radius + 16.f, w.centre.y + w.radius + 16.f, w.centre.z + w.radius + 16.f};
        if (dist > w.radius + 32.f && R_CullBox(mins, maxs))
        {
            continue;
        }
        ++st.stats.drawn;
        const float     fade      = 1.f - smooth(far * 0.8f, far, dist);
        const glm::vec3 baked     = bakedLight(w);
        int             nearCount = 0;
        for (int k = 0; k < st.lightCount; ++k)
        {
            if (glm::length(st.lights[k].pos - w.centre) < st.lights[k].radius + w.radius)
            {
                nearLights[nearCount++] = k;
            }
        }
        const bool  quad    = w.kind == Kind::Beam;
        const int   n       = w.cutCount > 0 ? za::max(nWhole, CUT_GRID) : nWhole;
        const float burnAge = w.burnT >= 0.f ? now - w.burnT : -1.f;
        const float fireT   = webFireTime();
        // (the plane's axes: the grid's rest places flat, for the slits)
        const glm::vec3 ax   = glm::normalize(w.p[1] - w.p[0]);
        const glm::vec3 ay   = glm::cross(w.n, ax);
        const auto      flat = [&](const glm::vec3& q)
        { return glm::vec2{glm::dot(q - w.p[0], ax), glm::dot(q - w.p[0], ay)}; };
        const float swayAmp = sway * za::min(w.radius * 0.03f, 1.2f) * (dist < 900.f ? 1.f : 0.f);
        // Its grid's points: a triangle's barycentric rows (i + j <= n), a quad's n+1 x n+1
        int count = 0;
        for (int j = 0; j <= n; ++j)
        {
            for (int i = 0; i <= (quad ? n : n - j); ++i)
            {
                const float a = static_cast<float>(i) / static_cast<float>(n);
                const float b = static_cast<float>(j) / static_cast<float>(n);
                glm::vec3   p;
                glm::vec2   uv;
                float       inner; // 0 on its anchored edges, 1 at its middle
                if (quad)
                {
                    const glm::vec3 top = w.p[0] + (w.p[1] - w.p[0]) * a;
                    const glm::vec3 bot = w.p[3] + (w.p[2] - w.p[3]) * a;
                    p                   = top + (bot - top) * b;
                    uv    = glm::vec2{w.uv[0].x + (w.uv[1].x - w.uv[0].x) * a, w.uv[0].y + (w.uv[3].y - w.uv[0].y) * b};
                    inner = 4.f * a * (1.f - a) * za::sqrt(b);
                }
                else
                {
                    const float c = 1.f - a - b;
                    p             = w.p[0] * c + w.p[1] * a + w.p[2] * b;
                    uv            = w.uv[0] * c + w.uv[1] * a + w.uv[2] * b;
                    inner         = za::min(27.f * a * b * c, 1.f);
                }
                const glm::vec3 rest = p;
                // Sag, drift
                p += down * (inner * w.radius * 0.1f);
                p += w.n * (swayAmp * inner * za::sin(now * 0.9f + w.phase + (a - b) * 2.1f));
                float alpha = alpha0 * fade;
                float fire  = -1000.f;
                for (int ci = 0; ci < w.cutCount; ++ci)
                {
                    const Cut&  c   = w.cuts[ci];
                    const float age = now - c.t;
                    const float env = za::clamp(1.f - age / flutT, 0.f, 1.f);
                    if (c.hole)
                    {
                        // A hole: the threads gone round it, those at its rim flutter, then hang lower
                        const float d   = glm::length(rest - c.a);
                        const float cut = smooth(c.gap * 0.75f, c.gap * 1.05f, d);
                        alpha *= 1.f + (cut - 1.f) * za::min(age / TEAR_FADE, 1.f);
                        const float nearHole = 1.f - smooth(c.gap, c.gap * 2.2f, d);
                        p += (w.n + c.dir * 0.5f) *
                             (nearHole * env * env * 2.5f * za::sin(age * 13.f + d * 0.4f + w.phase));
                        p += down * (nearHole * za::min(age * 3.f, 1.f) * c.gap * 0.3f);
                        continue;
                    }
                    // A cut: the threads near the line hang slack from their other anchor (they fall, bounce a little,
                    // part from the line), flutter, then sway more than the whole web does
                    const float d = distToSegment(rest, c.a, c.b);
                    const float k = 1.f - smooth(0.f, c.reach, d);
                    if (k <= 0.f)
                    {
                        continue;
                    }
                    const float fall = age >= SLACK_FALL ? 1.f : 1.f - (1.f - age / SLACK_FALL) * (1.f - age / SLACK_FALL);
                    const float bounce = 1.f + 0.15f * za::exp(-age * 4.f) * za::sin(age * 16.f);
                    const float side   = glm::dot(rest - c.a, c.perp) >= 0.f ? 1.f : -1.f;
                    const float hang   = za::sqrt(za::max(inner, 0.f));
                    p += c.perp * (side * c.open * k * fall);
                    p += down * (c.slack * k * hang * fall * bounce);
                    p += (w.n + c.dir * 0.5f) * (k * env * env * 1.8f * za::sin(age * 11.f + d * 0.5f + w.phase));
                    p += w.n * (k * hang * (swayAmp + 0.4f) * 1.5f * za::sin(now * 1.4f + w.phase + d * 0.2f));
                    alpha *= 1.f - 0.25f * k;
                }
                if (w.strain > 0.f)
                {
                    // Pressed: it gives along the push round where it is pressed, held at its anchors
                    const float d = glm::length(rest - w.strainAt);
                    const float k = 1.f - smooth(0.f, w.radius * 0.8f + 4.f, d);
                    p += w.strainDir * (w.strain * k * za::sqrt(za::max(inner, 0.f)) * 1.2f);
                }
                if (burnAge >= 0.f)
                {
                    // burnall: the fire's front goes along the web from where the flame touched it; the shader burns
                    // each texel of thread as it comes (`fire`: the seconds since). The threads it parts curl away:
                    // those the front is about to reach draw back toward what still holds them and lift off the
                    // web's plane, held at the anchored edges; what is left behind it (the embers) falls.
                    const glm::vec3 off   = rest - w.burnAt;
                    const float     dAt   = glm::length(off);
                    const float     local = burnAge - webFrontTime(dAt);
                    fire                  = local;
                    const float curl      = smooth(-0.35f, 0.05f, local) * inner;
                    if (curl > 0.f)
                    {
                        p += (dAt > 0.01f ? off / dAt : glm::vec3{0.f}) * (curl * za::min(w.radius * 0.12f, 4.f));
                        p += w.n * (curl * za::min(w.radius * 0.1f, 3.f) *
                                    (0.6f + 0.4f * za::sin(now * 9.f + w.phase + dAt * 0.3f)));
                    }
                    if (local > 0.f)
                    {
                        p += down * (za::min(local, fireT) * 10.f * inner);
                    }
                }
                // (a floor under the light: dusty threads show a little against a dark corner, as the eye sees them)
                glm::vec3 light = glm::max(baked + dynamicLight(rest, nearLights, nearCount), glm::vec3{LIGHT_FLOOR}) * bright;
                if (show)
                {
                    light = w.tearT >= 0.f || burnAge >= 0.f ? glm::vec3{2.f, 0.2f, 0.2f} : glm::vec3{0.3f, 2.f, 0.3f};
                    alpha = za::max(alpha, 0.9f);
                }
                GridPoint& g = grid[count++];
                g.pos        = p;
                g.flat       = flat(rest);
                float cuv[2];
                cellUv(show ? CELL_SPECK : w.cell, show ? 0.5f : uv.x, show ? 0.5f : uv.y, cuv); // (shown: solid)
                g.u       = cuv[0];
                g.v       = cuv[1];
                g.rgba[0] = static_cast<za::U8>(za::clamp(light.x * 0.5f, 0.f, 1.f) * 255.f);
                g.rgba[1] = static_cast<za::U8>(za::clamp(light.y * 0.5f, 0.f, 1.f) * 255.f);
                g.rgba[2] = static_cast<za::U8>(za::clamp(light.z * 0.5f, 0.f, 1.f) * 255.f);
                g.rgba[3] = static_cast<za::U8>(za::clamp(alpha, 0.f, 1.f) * 255.f);
                g.fire    = show ? -1000.f : fire;
            }
        }
        // (a cut's line, flat: the triangles it crosses are left out, a slit where its threads were)
        glm::vec2 slitA[MAX_CUTS], slitB[MAX_CUTS];
        int       slits = 0;
        for (int ci = 0; ci < w.cutCount; ++ci)
        {
            if (!w.cuts[ci].hole)
            {
                slitA[slits]   = flat(w.cuts[ci].a);
                slitB[slits++] = flat(w.cuts[ci].b);
            }
        }
        const auto emit = [&](const int k0, const int k1, const int k2)
        {
            if (w.cutCount > 0)
            {
                ++st.stats.trisCutWebs;
                for (int s = 0; s < slits; ++s)
                {
                    if (segmentCrossesTriangle(slitA[s], slitB[s], grid[k0].flat, grid[k1].flat, grid[k2].flat))
                    {
                        ++st.stats.trisCut;
                        return;
                    }
                }
            }
            for (const int k : {k0, k1, k2})
            {
                const GridPoint& g = grid[k];
                st.alightVerts += g.fire > -999.f ? 1 : 0;
                st.verts.pushBack(
                    Vertex{{g.pos.x, g.pos.y, g.pos.z}, {g.u, g.v}, {g.rgba[0], g.rgba[1], g.rgba[2], g.rgba[3]}, g.fire});
            }
        };
        if (quad)
        {
            for (int j = 0; j < n; ++j)
            {
                for (int i = 0; i < n; ++i)
                {
                    const int k = j * (n + 1) + i;
                    emit(k, k + 1, k + n + 1);
                    emit(k + 1, k + n + 2, k + n + 1);
                }
            }
        }
        else
        {
            // (row j starts at rowStart(j); it has n - j + 1 points)
            int rowStart = 0;
            for (int j = 0; j < n; ++j)
            {
                const int len  = n - j + 1;
                const int next = rowStart + len;
                for (int i = 0; i < len - 1; ++i)
                {
                    emit(rowStart + i, rowStart + i + 1, next + i);
                    if (i < len - 2)
                    {
                        emit(rowStart + i + 1, next + i + 1, next + i);
                    }
                }
                rowStart = next;
            }
        }
    }
    piecesVertices();
    st.stats.verts = static_cast<za::U32>(st.verts.size());
}

// Once a host frame: built for the map, the tears and burns. (The vertices: per view, viewVertices.)
void frame()
{
    if (st.frame == host_framecount)
    {
        if (seat::inPlay() > 1 && st.local.get(seat::current().index).seen != host_framecount)
        {
            playerTears(seat::currentCtx(portals::cameraOrigin()));
        }
        return;
    }
    st.frame            = host_framecount;
    st.stats.frameMsAvg = st.stats.frameMsAvg * 0.95 + st.stats.frameMs * 0.05; // (the last frame's, its views too)
    st.stats.viewsLast  = st.stats.views;
    st.stats.views      = 0;
    const double t0     = Sys_DoubleTime();
    if (st.builtModel != cl.worldmodel || st.builtLevel != level() || st.builtKey != placementKey())
    {
        build(cl.worldmodel);
    }
    carveRefresh();
    const glm::vec3 view = portals::cameraOrigin(); // (a gate's view drawn first: its camera's, seatviews)
    tearsAndBurns(seat::currentCtx(view));
    piecesStep();
    st.stats.frameMs = (Sys_DoubleTime() - t0) * 1000.0;
}

// The vertices for the view being drawn: each eye and each splitscreen seat culls with its own frustum (gemrev 1.3:
// one list built in the first view popped webs at the other eye's outer edge and hid seat 2's).
void viewVertices()
{
    // (the same view drawn again this frame, its origin and frustum unchanged: the list it has)
    float key[VIEW_KEY];
    for (int i = 0; i < 3; ++i)
    {
        key[i] = r_refdef.vieworg[i];
        for (int p = 0; p < 4; ++p)
        {
            key[3 + p * 3 + i] = frustum[p].normal[i];
        }
    }
    bool same = st.viewKeyFrame == host_framecount;
    for (int i = 0; i < VIEW_KEY; ++i)
    {
        same          = same && key[i] == st.viewKey[i];
        st.viewKey[i] = key[i];
    }
    if (same)
    {
        return;
    }
    st.viewKeyFrame = host_framecount;
    const double t0 = Sys_DoubleTime();
    buildVertices(glm::vec3{r_refdef.vieworg[0], r_refdef.vieworg[1], r_refdef.vieworg[2]});
    st.stats.frameMs += (Sys_DoubleTime() - t0) * 1000.0;
    ++st.stats.views;
}

// The webs freed (the atlas kept while the flies draw with it: drawTranslucent frees it once both are off).
void release()
{
    keepDamage();
    st.pieceCount = 0;
    st.webs.clear();
    st.webs.shrinkToFit();
    st.verts.clear();
    st.alightVerts = 0;
    st.verts.shrinkToFit();
    scratch.recs.clear();
    scratch.recs.shrinkToFit();
    scratch.cands.clear();
    scratch.cands.shrinkToFit();
    st.builtModel = nullptr;
    st.builtLevel = 0;
    st.stats      = Stats{};
}

[[nodiscard]] za::U32 bytes()
{
    return static_cast<za::U32>((st.webs.capacity() + st.kept.capacity()) * sizeof(Web) +
                                st.verts.capacity() * sizeof(Vertex) + sizeof(st.pieces)) +
           (st.atlas != 0 ? static_cast<za::U32>(ATLAS_W * ATLAS_H * 4 * 4 / 3) : 0u);
}

// ---- commands -----------------------------------------------------------------------------------------------------

void info_f()
{
    Con_Printf(
        "vr_amb_webs: level %d, %u webs (%u corners, %u door frames, %u beam gaps) of %u candidates, hash %016llx, "
        "built in %.2f ms\n",
        level(),
        static_cast<unsigned>(st.webs.size()),
        st.stats.placed[0],
        st.stats.placed[1],
        st.stats.placed[2],
        st.stats.candidates,
        static_cast<unsigned long long>(st.hash),
        st.stats.buildMs);
    Con_Printf(
        "vr_amb_webs: %u drawn (%u vertices; %d views culled their own last frame), %u torn, %u burnt, CPU %.3f "
        "ms a frame, %.2f MB\n",
        st.stats.drawn,
        st.stats.verts,
        st.stats.viewsLast,
        st.stats.torn,
        st.stats.burnt,
        st.stats.frameMsAvg,
        static_cast<double>(bytes()) / (1024.0 * 1024.0));
    Con_Printf(
        "vr_amb_webs: %u blade cuts, %u snapped by a push, %u pieces shed (%d falling), blades' sweep %.4f ms a "
        "frame, %u webs' damage kept\n",
        st.stats.cuts,
        st.stats.snaps,
        st.stats.pieces,
        st.pieceCount,
        st.stats.cutMs,
        static_cast<unsigned>(st.kept.size()));
}

// The web nearest `p` (with kind `k` unless -1), -1 if none.
[[nodiscard]] int nearestWeb(const glm::vec3& p, const int k, const bool whole)
{
    int   best = -1;
    float bd   = 1e30f;
    for (za::SizeT i = 0; i < st.webs.size(); ++i)
    {
        const Web& w = st.webs[i];
        if ((k >= 0 && static_cast<int>(w.kind) != k) || burntOut(w) || (whole && (w.tearT >= 0.f || w.burnT >= 0.f)))
        {
            continue;
        }
        const float d = glm::length(w.centre - p);
        if (d < bd)
        {
            bd   = d;
            best = static_cast<int>(i);
        }
    }
    return best;
}

// Where to stand to look at web i: in front of it (its normal's side, on the floor), and the angles.
void viewOf(const Web& w, glm::vec3& at, glm::vec3& angles)
{
    glm::vec3 n = w.n;
    n.z         = 0.f;
    n           = glm::length(n) > 0.1f ? glm::normalize(n) : glm::vec3{1.f, 0.f, 0.f};
    // (in the air in front of it, a little under it: noclip floats you there; the origin 22 under the eyes)
    // (as far as the room lets you, in sight of it: a trace from it)
    const glm::vec3 out   = glm::normalize(n * (w.radius + 36.f) - glm::vec3{0.f, 0.f, 12.f});
    const float     room  = reach(cl.worldmodel, w.centre, out, w.radius + 38.f);
    glm::vec3       eye   = w.centre + out * za::max(room - 8.f, 4.f);
    at                    = eye - glm::vec3{0.f, 0.f, 22.f};
    const glm::vec3 d     = w.centre - (at + glm::vec3{0.f, 0.f, 22.f});
    const float     yaw   = za::atan2(d.y, d.x) * 57.29578f;
    const float     dist  = za::sqrt(d.x * d.x + d.y * d.y);
    const float     pitch = -za::atan2(d.z, dist) * 57.29578f;
    angles                = glm::vec3{pitch, yaw, 0.f};
}

void goto_f()
{
    const int k = Cmd_Argc() > 1 ? za::clamp(Q_atoi(Cmd_Argv(1)), -1, 2) : -1;
    frame();
    const glm::vec3 view{r_refdef.vieworg[0], r_refdef.vieworg[1], r_refdef.vieworg[2]};
    const int       i = nearestWeb(view + glm::vec3{0.f, 0.f, 0.f}, k, false);
    if (i < 0)
    {
        Con_Printf("vr_amb_webs_goto: no web on this map%s\n", k >= 0 ? " of that kind" : "");
        return;
    }
    glm::vec3 at, ang;
    viewOf(st.webs[static_cast<za::SizeT>(i)], at, ang);
    // (inserted, not added: from a script or a scene the rest of its lines are already queued, and an added setpos ran
    // only after them all)
    Cbuf_InsertText(va("setpos %.0f %.0f %.0f %.0f %.0f 0\n", at.x, at.y, at.z, ang.x, ang.y));
    cl.viewangles[PITCH] = ang.x; // (the flat screen's view turned to it too)
    cl.viewangles[YAW]   = ang.y;
    Con_Printf("vr_amb_webs_goto: a %s web at (%.0f %.0f %.0f)\n",
               KIND_NAMES[static_cast<int>(st.webs[static_cast<za::SizeT>(i)].kind)],
               st.webs[static_cast<za::SizeT>(i)].centre.x,
               st.webs[static_cast<za::SizeT>(i)].centre.y,
               st.webs[static_cast<za::SizeT>(i)].centre.z);
}

void tearHere_f()
{
    const glm::vec3 view{r_refdef.vieworg[0], r_refdef.vieworg[1], r_refdef.vieworg[2]};
    const int       i = nearestWeb(view, -1, true);
    if (i >= 0)
    {
        Web& w = st.webs[static_cast<za::SizeT>(i)];
        tear(w, w.centre, w.n, 4.f);
    }
}

// A blade's stroke straight through web w: its edge along the plane's axis `along`, across the line `off` (a share of
// its size) from its middle, from `depth` in front of the web to `depth` behind it. The cuts made.
int strokeThrough(const Web& w, const float off, const float depth = 6.f)
{
    const glm::vec3 ax    = glm::normalize(w.p[1] - w.p[0]);
    const glm::vec3 along = glm::cross(w.n, ax);
    const glm::vec3 c     = w.centre + ax * (off * w.radius);
    const glm::vec3 e     = along * (w.radius * 1.6f);
    return bladeSweep(c + w.n * depth - e, c + w.n * depth + e, c - w.n * depth - e, c - w.n * depth + e, w.n * -300.f);
}

// vr_amb_webs_cut_nearest [off]: the nearest whole web cut by a blade's stroke `off` of its size from its middle (0:
// through it: it tears open).
void cutHere_f()
{
    const glm::vec3 view{r_refdef.vieworg[0], r_refdef.vieworg[1], r_refdef.vieworg[2]};
    const int       i = nearestWeb(view, -1, true);
    if (i < 0)
    {
        Con_Printf("vr_amb_webs_cut_nearest: no whole web on this map\n");
        return;
    }
    const float off = Cmd_Argc() > 1 ? za::clamp(static_cast<float>(Q_atof(Cmd_Argv(1))), -0.9f, 0.9f) : 0.f;
    Con_Printf("vr_amb_webs_cut_nearest: %d cut\n", strokeThrough(st.webs[static_cast<za::SizeT>(i)], off));
}

// vr_amb_webs_cut_bench [n]: n blade strokes in front of you against every web (the cost of a swing's sweep), the webs
// and pieces as they were afterwards.
void cutBench_f()
{
    const int n = Cmd_Argc() > 1 ? za::clamp(Q_atoi(Cmd_Argv(1)), 1, 100000) : 2000;
    frame();
    const za::Vector<Web> saved      = st.webs;
    const int             savedCount = st.pieceCount;
    const Stats           savedStats = st.stats;
    const glm::vec3       view{r_refdef.vieworg[0], r_refdef.vieworg[1], r_refdef.vieworg[2]};
    int                   cuts = 0;
    const double          t0   = Sys_DoubleTime();
    for (int k = 0; k < n; ++k)
    {
        const float     f = static_cast<float>(k % 64) / 64.f * 6.283f;
        const glm::vec3 c = view + glm::vec3{za::cos(f) * 30.f, za::sin(f) * 30.f, 0.f};
        cuts += bladeSweep(c,
                           c + glm::vec3{0.f, 0.f, 28.f},
                           c + glm::vec3{4.f, 0.f, 0.f},
                           c + glm::vec3{4.f, 0.f, 28.f},
                           glm::vec3{300.f, 0.f, 0.f});
    }
    const double ms = (Sys_DoubleTime() - t0) * 1000.0;
    st.webs         = saved;
    st.pieceCount   = za::min(savedCount, st.pieceCount);
    st.stats        = savedStats;
    Con_Printf("vr_amb_webs_cut_bench: %d strokes against %u webs: %.3f us a stroke (%d cuts made, undone)\n",
               n,
               static_cast<unsigned>(saved.size()),
               ms * 1000.0 / n,
               cuts);
}

// burncost: the webs on fire or burnt, as numbers two machines can compare (mp_mossfire): how many, the sum of their
// places and of the points their fires began at, how many are alight now.
void fireInfo_f()
{
    int     burnt = 0, alight = 0;
    za::U32 sum = 0;
    for (const Web& w : st.webs)
    {
        if (w.burnT < 0.f)
        {
            continue;
        }
        ++burnt;
        alight += burntOut(w) ? 0 : 1;
        za::U32 h = 0;
        for (const float q : {w.centre.x, w.centre.y, w.centre.z, w.burnAt.x, w.burnAt.y, w.burnAt.z})
        {
            h = hashU32(h ^ static_cast<za::U32>(static_cast<int>(za::floor(q * 4.f + 0.5f))));
        }
        sum += h;
    }
    Con_Printf("vr_amb_webs_fire_info: %d webs burnt (sum %08x), %d alight now\n", burnt, static_cast<unsigned>(sum), alight);
}

// burncost: vr_amb_webs_burn_nearest all [radius 600]: every whole web that near the view set on fire where it is
// nearest the view (the cost runs' "many webs alight": review/burncost/bench.sh). The count.
int burnAround(const glm::vec3& view, const float radius)
{
    int n = 0;
    for (Web& w : st.webs)
    {
        if (w.burnT < 0.f && !w.gone && !w.carved && glm::length(w.centre - view) <= radius + w.radius)
        {
            burn(w, view);
            ++n;
        }
    }
    return n;
}

void burnHere_f()
{
    const glm::vec3 view{r_refdef.vieworg[0], r_refdef.vieworg[1], r_refdef.vieworg[2]};
    if (Cmd_Argc() > 1 && Cmd_Argv(1)[0] == 'a')
    {
        const int n = burnAround(view, Cmd_Argc() > 2 ? static_cast<float>(Q_atof(Cmd_Argv(2))) : 600.f);
        Con_Printf("vr_amb_webs_burn_nearest: %d webs set on fire\n", n);
        return;
    }
    // (vr_amb_webs_burn_nearest [here|end] [kind: 0 corner, 1 door frame, 2 beam gap]: the nearest web, or the nearest
    // whole one of that kind)
    const int i = Cmd_Argc() > 2 ? nearestWeb(view, Q_atoi(Cmd_Argv(2)), true) : nearestWeb(view, -1, false);
    if (i >= 0)
    {
        // (vr_amb_webs_burn_nearest here: lit where it is nearest the view, as a torch held to it; else at its first end)
        Web& w = st.webs[static_cast<za::SizeT>(i)];
        burn(w, Cmd_Argc() > 1 && Cmd_Argv(1)[0] == 'h' ? view : w.p[0]);
        // (and where to look at it from, on your side of it: review/burnall/strips.sh's cameras)
        const glm::vec3 pn = glm::normalize(glm::cross(w.p[1] - w.p[0], w.p[2] - w.p[0])); // (its plane's)
        const glm::vec3 n  = glm::dot(view - w.centre, pn) >= 0.f ? pn : -pn;
        const glm::vec3 a = w.centre + n * 40.f, b = w.centre + n * 200.f;
        const float     pitch = za::atan2(n.z, za::sqrt(n.x * n.x + n.y * n.y)) * (180.f / 3.14159265f);
        const float     yaw   = za::atan2(-n.y, -n.x) * (180.f / 3.14159265f);
        Con_Printf(
            "vr_amb_webs_burn_nearest: a %s web %.0f across at %.0f %.0f %.0f; face on: setpos %.0f %.0f %.0f %.0f %.0f 0 (40 "
            "off), setpos %.0f %.0f %.0f %.0f %.0f 0 (200 off)\n",
            KIND_NAMES[static_cast<int>(w.kind)],
            w.radius * 2.f,
            w.centre.x,
            w.centre.y,
            w.centre.z,
            a.x,
            a.y,
            a.z - 22.f,
            pitch,
            yaw,
            b.x,
            b.y,
            b.z - 22.f,
            pitch,
            yaw);
    }
}


// The webs hanging loose (anchorGaps: a top end off its ceiling, or any end off every surface, by more than
// LOOSE_GAP); the first `print` of them printed. The count.
int looseWebs(const int print)
{
    int loose = 0;
    for (const Web& w : st.webs)
    {
        float top = 0.f, any = 0.f;
        anchorGaps(cl.worldmodel, w, top, any);
        if (top <= LOOSE_GAP && any <= LOOSE_GAP)
        {
            continue;
        }
        if (loose < print)
        {
            Con_Printf(
                "  loose %s web at %.0f %.0f %.0f: its top ends %.1f under the ceiling, an end %.1f off the nearest "
                "surface\n",
                KIND_NAMES[static_cast<int>(w.kind)],
                w.centre.x,
                w.centre.y,
                w.centre.z,
                top,
                any);
        }
        ++loose;
    }
    return loose;
}

// vr_amb_webs_anchors [n]: how many of the map's webs hang loose at an end, the first n (8) of them (Debug > Ambient)
void anchors_f()
{
    const int n = looseWebs(Cmd_Argc() > 1 ? Q_atoi(Cmd_Argv(1)) : 8);
    Con_Printf("vr_amb_webs_anchors: %s: %d of %u webs loose (an end over %.1f units off its surface)\n",
               cl.worldmodel ? cl.worldmodel->name : "no map",
               n,
               static_cast<unsigned>(st.webs.size()),
               LOOSE_GAP);
}

// ---- vr_amb_webs_test -----------------------------------------------------------------------------------------------

constexpr const char* TEST         = "vr_amb_webs_test";
constexpr int         TEST_SETTLE  = 6;    // frames after the map's signon before its checks
constexpr int         TEST_GIVE_UP = 3000; // frames a step may wait (a safety net: "timed out")

enum class Step
{
    Idle,
    Load,
    Placed,
    Look,
    Torn,
    Walk,
    Walked,
    CutGo,   // webcut: in front of a whole web
    Cut,     // a blade's strokes: off a web's middle, through another's; Cut Off, Body Tear Off
    CutLook, // the slit drawn, the slack fallen, the pieces drifting
    SwingGo, // the mock's hand with the axe beside a whole web
    Swing,   // swept across in front of it, the blade through it
    Swung,
    Restream,  // built again at High
    Restream2, // and back at Medium: the damage kept
    Restream3, // Off, then Medium again: kept
    BurnGo,
    Burnt,
    Reload,
    Again,
    Off,
};

struct Test
{
    Step           step{Step::Idle};
    za::String     map;
    int            frames{0};
    int            waited{0};
    testkit::Tally tally;
    za::U64        hash{0};
    za::SizeT      count{0};
    int            web{-1};
    int            burnWeb{-1};
    glm::vec3      walkFrom{0.f};
    glm::vec3      walkTo{0.f};
    int            walkStep{0};
    float          oldLevel{2.f};
    za::U64        cutKey{0};
    float          cutT{0.f};
    int            cutCount{0};
    float          pieceZ{0.f};
    float          oldCut{1.f};
    float          oldBody{1.f};
    glm::vec3      swingFrom{0.f};
    glm::vec3      swingTo{0.f};
    za::U32        swingSnaps{0};
};
// seat-shared: one test at a time, the local game's (it loads maps).
Test test;

void check(const bool ok, const char* what)
{
    test.tally.check(ok, TEST, what);
    if (ok)
    {
        Con_Printf("%s: ok %s\n", TEST, what);
    }
}

void testGo(const Step s)
{
    test.step   = s;
    test.frames = 0;
}

void testFinish()
{
    Cvar_SetValueQuick(&vr_amb_webs, test.oldLevel);
    testkit::verdict(TEST, test.tally.passed, test.tally.failed);
    test.step = Step::Idle;
}

[[nodiscard]] bool mapReady()
{
    return cls.state == ca_connected && cls.signon == SIGNONS && cl.worldmodel &&
           !q_strcasecmp(cl.worldmodel->name, va("maps/%s.bsp", test.map.cStr()));
}

void test_f()
{
    test          = Test{};
    test.map      = za::String{Cmd_Argc() > 1 ? Cmd_Argv(1) : "e1m2"};
    test.oldLevel = vr_amb_webs.value;
    Cvar_SetValueQuick(&vr_amb_webs, 2.f);
    Cbuf_AddText(va("map %s\n", test.map.cStr()));
    testGo(Step::Load);
}

} // namespace

void cellUv(const int cell, const float u, const float v, float out[2])
{
    // (u, v 0..1 across the cell's whole rectangle, its clear border too: cobwebres)
    const CellRect& r = ATLAS.cells[za::clamp(cell, 0, CELL_COUNT - 1)];
    out[0]            = (static_cast<float>(r.x) + u * static_cast<float>(r.w)) / static_cast<float>(ATLAS_W);
    out[1]            = (static_cast<float>(r.y) + v * static_cast<float>(r.h)) / static_cast<float>(ATLAS_H);
}

void testFrame()
{
    LocalSweeps& local = st.local.get(seat::current().index);
    if (test.step == Step::Idle)
    {
        return;
    }
    ++test.frames;
    if (++test.waited > TEST_GIVE_UP)
    {
        check(false, "timed out");
        testFinish();
        return;
    }
    const glm::vec3 view{r_refdef.vieworg[0], r_refdef.vieworg[1], r_refdef.vieworg[2]};
    switch (test.step)
    {
        case Step::Load:
        case Step::Reload:
            if (!mapReady() || test.frames < TEST_SETTLE)
            {
                return;
            }
            frame();
            test.waited = 0;
            if (test.step == Step::Reload)
            {
                check(st.hash == test.hash && st.webs.size() == test.count,
                      "the same webs placed loading the map again (hash)");
                check(st.stats.torn == 0 && st.stats.burnt == 0, "a new load starts with every web whole");
                Cvar_SetValueQuick(&vr_amb_webs, 0.f);
                testGo(Step::Off);
                return;
            }
            Con_Printf("%s: %s: %u webs (%u corners, %u door frames, %u beam gaps) of %u candidates in %.2f ms\n",
                       TEST,
                       test.map.cStr(),
                       static_cast<unsigned>(st.webs.size()),
                       st.stats.placed[0],
                       st.stats.placed[1],
                       st.stats.placed[2],
                       st.stats.candidates,
                       st.stats.buildMs);
            check(!st.webs.empty(), "webs placed on the map");
            {
                int bad = 0;
                for (const Web& w : st.webs)
                {
                    const bool ok = emptyAt(cl.worldmodel, w.centre) && w.radius > 4.f && w.radius < 120.f;
                    if (!ok && bad < 5)
                    {
                        Con_Printf("%s: a %s web at (%.0f %.0f %.0f), radius %.1f, %s\n",
                                   TEST,
                                   KIND_NAMES[static_cast<int>(w.kind)],
                                   w.centre.x,
                                   w.centre.y,
                                   w.centre.z,
                                   w.radius,
                                   emptyAt(cl.worldmodel, w.centre) ? "in the open" : "in a wall");
                    }
                    bad += ok ? 0 : 1;
                }
                check(bad == 0, "every web in the open air, a sensible size");
            }
            {
                // cutburn: each web hangs from its surfaces at every end (a sloped ceiling's too)
                const int loose = looseWebs(5);
                check(loose == 0,
                      va("every web attached at its ends: %d of %u loose (over %.1f units off)",
                         loose,
                         static_cast<unsigned>(st.webs.size()),
                         LOOSE_GAP));
            }
            {
                // cutburn: a hitscan shot's line through a web (a pellet's tracer line, a beam) tears it; one passing
                // beside it nothing
                // (the map's last whole web: not the nearest whole ones the later steps take; not one a torch burnt)
                const int nearest = nearestWeb(view, -1, true);
                int       sw      = static_cast<int>(st.webs.size()) - 1;
                while (sw >= 0 &&
                       (sw == nearest || st.webs[static_cast<za::SizeT>(sw)].burnT >= 0.f ||
                        st.webs[static_cast<za::SizeT>(sw)].gone || damaged(st.webs[static_cast<za::SizeT>(sw)])))
                {
                    --sw;
                }
                check(sw >= 0, "a whole web for the shot's line");
                if (sw >= 0)
                {
                    Web&            w      = st.webs[static_cast<za::SizeT>(sw)];
                    const glm::vec3 side   = glm::normalize(w.p[0] - w.centre);
                    const glm::vec3 beside = w.centre + side * (w.radius + 12.f);
                    const int       miss   = shotLine(beside + w.n * 200.f, beside - w.n * 200.f);
                    const int       hit    = shotLine(w.centre + w.n * 300.f + side * 2.f, w.centre - w.n * 40.f);
                    check(miss == 0 && hit >= 1 && w.tearT >= 0.f,
                          va("a shot's line through a web tears it (%d torn), one beside it nothing (%d)", hit, miss));
                }
            }
            test.hash  = st.hash;
            test.count = st.webs.size();
            test.web   = nearestWeb(view, -1, true);
            if (test.web >= 0)
            {
                glm::vec3 at, ang;
                viewOf(st.webs[static_cast<za::SizeT>(test.web)], at, ang);
                // (notarget: the monsters' shots tear the webs they go through now: cutburn)
                Cbuf_AddText(
                    va("god; noclip; notarget; setpos %.0f %.0f %.0f %.0f %.0f 0\n", at.x, at.y, at.z, ang.x, ang.y));
            }
            testGo(Step::Look);
            return;
        case Step::Look:
            if (test.frames < 10)
            {
                return;
            }
            check(st.stats.drawn > 0 && st.stats.verts > 0, "webs drawn in front of you");
            // gemrev 1.3: each eye culls the webs with its own frustum (the first eye's list popped at the other's edge)
            Con_Printf("%s: %d views culled their own webs last frame\n", TEST, st.stats.viewsLast);
            check(st.stats.viewsLast >= (vrActive() ? 2 : 1), "each eye given its own culled webs");
            if (test.web >= 0)
            {
                // A shot through it: the path a nail takes, swept as the moving entities are
                Web& w = st.webs[static_cast<za::SizeT>(test.web)];
                sweep(Mover{w.centre + w.n * 30.f, w.centre - w.n * 30.f, 2.f});
                check(w.tearT >= 0.f, "a shot through a web tears it");
                check(glm::length(w.tearAt - w.centre) < 2.f, "torn where it went through");
            }
            testGo(Step::Torn);
            return;
        case Step::Torn:
        {
            // (its flutter over, then hanging still: the pieces' place the same from one frame to the next)
            const int flutterFrames = static_cast<int>(za::max(vr_amb_webs_flutter.value, 0.f) * 72.f) + 20;
            if (test.frames < flutterFrames || test.web < 0)
            {
                if (test.web < 0)
                {
                    testGo(Step::Walk);
                }
                return;
            }
            const za::SizeT before = st.verts.size();
            check(before > 0, "a torn web still drawn (its pieces)");
            // The player walking (noclip) through another web: your body tears it
            const int wi = nearestWeb(view, -1, true);
            if (wi >= 0)
            {
                const Web& w  = st.webs[static_cast<za::SizeT>(wi)];
                test.web      = wi;
                test.walkFrom = w.centre + w.n * 40.f - glm::vec3{0.f, 0.f, 26.f};
                test.walkTo   = w.centre - w.n * 40.f - glm::vec3{0.f, 0.f, 26.f};
                test.walkStep = 0;
            }
            testGo(wi >= 0 ? Step::Walk : Step::Walked);
            return;
        }
        case Step::Walk:
        {
            // 16 steps of 5 units across it (a slow walk through it, a frame a step)
            const float     t = static_cast<float>(test.walkStep) / 16.f;
            const glm::vec3 p = test.walkFrom + (test.walkTo - test.walkFrom) * t;
            Cbuf_AddText(va("setpos %.1f %.1f %.1f\n", p.x, p.y, p.z));
            if (++test.walkStep > 18)
            {
                testGo(Step::Walked);
            }
            return;
        }
        case Step::Walked:
            if (test.frames < 3)
            {
                return;
            }
            check(test.web >= 0 && st.webs[static_cast<za::SizeT>(test.web)].tearT >= 0.f, "walking through a web tears it");
            if (test.web >= 0)
            {
                const Web& w = st.webs[static_cast<za::SizeT>(test.web)];
                check(w.strainMax > 0.5f && st.stats.snaps > 0,
                      va("pushing through it stretched it first (%.1f u), then its threads snapped (%u snaps)",
                         w.strainMax,
                         st.stats.snaps));
            }
            testGo(Step::CutGo);
            return;
        case Step::CutGo:
        {
            test.web = nearestWeb(view, -1, true);
            if (test.web >= 0)
            {
                glm::vec3 at, ang;
                viewOf(st.webs[static_cast<za::SizeT>(test.web)], at, ang);
                Cbuf_AddText(va("setpos %.0f %.0f %.0f %.0f %.0f 0\n", at.x, at.y, at.z, ang.x, ang.y));
                // (cutburn2: the teleport is no walk through the webs from this frame on, not only from Cut's first:
                // the body's sweep from the walk's end to here went through this very web on e1m1 and e4m1, now that
                // each web lies on its own triangle's plane)
                local.motion = {};
            }
            testGo(test.web >= 0 ? Step::Cut : Step::BurnGo);
            return;
        }
        case Step::Cut:
        {
            if (test.frames < 10)
            {
                local.motion     = {};  // (the teleport is no walk through the webs: as SwingGo's)
                local.bladeAt[0] = -10; // (nor the held gun's settling after it a swing: any weapon cuts a web)
                local.bladeAt[1] = -10;
                return;
            }
            Web&          w      = st.webs[static_cast<za::SizeT>(test.web)];
            const za::U32 pieces = st.stats.pieces;
            const int     made   = strokeThrough(w, 0.5f);
            check(made >= 1 && w.cutCount == 1 && !w.cuts[0].hole,
                  va("a blade's stroke cuts a web (%d cut; the web has %d cuts, %s, torn %s)",
                     made,
                     static_cast<int>(w.cutCount),
                     w.cutCount > 0 && w.cuts[0].hole ? "the first a hole" : "the first a line",
                     w.tearT >= 0.f ? "yes" : "no"));
            if (w.cutCount == 1)
            {
                // (on the stroke's line: half its size out from the middle along the plane's first axis)
                const glm::vec3 ax   = glm::normalize(w.p[1] - w.p[0]);
                const float     offA = glm::dot(w.cuts[0].a - w.centre, ax) - 0.5f * w.radius;
                const float     offB = glm::dot(w.cuts[0].b - w.centre, ax) - 0.5f * w.radius;
                const float     len  = glm::length(w.cuts[0].b - w.cuts[0].a);
                check(za::fabs(offA) < 0.5f && za::fabs(offB) < 0.5f && len > 1.f && len < w.radius * 2.5f,
                      va("the cut along the blade's path, inside the web (%.2f, %.2f off, %.1f long)", offA, offB, len));
                check(w.cuts[0].open < 2.f, "off its middle: a slit, the web not fallen open");
                test.cutKey   = w.key;
                test.cutT     = w.cuts[0].t;
                test.cutCount = w.cutCount;
            }
            check(st.stats.pieces > pieces && st.pieceCount > 0, va("the cut sheds pieces (%u)", st.stats.pieces - pieces));
            test.pieceZ = st.pieceCount > 0 ? st.pieces[st.pieceCount - 1].pos.z : 0.f;
            glm::vec3 recent[4];
            check(recentTears(recent, 4) > 0, "a fresh tear for the flies to scatter from");
            // Through another web's middle: it falls open
            const int other = nearestWeb(w.centre, -1, true);
            if (other >= 0)
            {
                Web& o = st.webs[static_cast<za::SizeT>(other)];
                (void)strokeThrough(o, 0.f);
                check(o.cutCount == 1 && o.cuts[0].open > 2.f, "a cut through a web's middle tears it open");
            }
            // Cut Off: a blade's stroke cuts nothing; Body Tear Off: a slow push neither stretches nor tears
            test.oldCut  = vr_amb_webs_cut.value;
            test.oldBody = vr_amb_webs_body_tear.value;
            tunableSet(tunableIndex("vr_amb_webs_cut"), "0");
            tunableSet(tunableIndex("vr_amb_webs_body_tear"), "0");
            const int third = nearestWeb(w.centre + glm::vec3{0.f, 0.f, 1.f}, -1, true);
            if (third >= 0)
            {
                Web& t3 = st.webs[static_cast<za::SizeT>(third)];
                check(strokeThrough(t3, 0.f) == 0 && t3.cutCount == 0, "Cut by Blades Off: a stroke cuts nothing");
                sweep(Mover{t3.centre + t3.n * 6.f, t3.centre + t3.n * 3.f, 4.f}, true);
                check(t3.strain == 0.f && t3.cutCount == 0, "Body and Hands Tear Off: a push does nothing");
            }
            tunableSet(tunableIndex("vr_amb_webs_cut"), va("%g", static_cast<double>(test.oldCut)));
            tunableSet(tunableIndex("vr_amb_webs_body_tear"), va("%g", static_cast<double>(test.oldBody)));
            testGo(Step::CutLook);
            return;
        }
        case Step::CutLook:
        {
            if (test.frames < static_cast<int>(SLACK_FALL * 72.f) + 20)
            {
                return;
            }
            check(st.stats.trisCut > 0 && st.stats.trisCut * 3 < st.stats.trisCutWebs,
                  va("only the crossed threads cut: %u of the cut webs' %u triangles left out",
                     st.stats.trisCut,
                     st.stats.trisCutWebs));
            check(st.pieceCount > 0 && st.pieces[st.pieceCount - 1].pos.z < test.pieceZ - 2.f,
                  va("its pieces drift down (%.1f u)",
                     st.pieceCount > 0 ? test.pieceZ - st.pieces[st.pieceCount - 1].pos.z : 0.f));
            testGo(Step::SwingGo);
            return;
        }
        case Step::SwingGo:
        {
            // The real path: the mock's hand holding the axe, swept across in front of a web, its blade through it
            if (test.frames == 1)
            {
                test.web = nearestWeb(view, -1, true);
                if (test.web < 0)
                {
                    testGo(Step::Swung);
                    return;
                }
                const Web& w = st.webs[static_cast<za::SizeT>(test.web)];
                glm::vec3  at, ang;
                viewOf(w, at, ang);
                if (flatplay::active())
                {
                    // (the flat screen: you close in front of it, at its height, the axe swung at it)
                    const glm::vec3 eye = w.centre + w.n * 18.f;
                    const glm::vec3 d   = w.centre - eye;
                    at                  = eye - glm::vec3{0.f, 0.f, 22.f};
                    ang                 = glm::vec3{-za::atan2(d.z, za::sqrt(d.x * d.x + d.y * d.y)) * 57.29578f,
                                                    za::atan2(d.y, d.x) * 57.29578f,
                                                    0.f};
                }
                // (cutburn: the crowbar, blunt: any weapon cuts a web)
                Cbuf_AddText(va("+grabright\nvr_mock_button main grip 1\nimpulse 167\nsetpos %.1f %.1f %.1f %.1f %.1f 0\n",
                                at.x,
                                at.y,
                                at.z,
                                ang.x,
                                ang.y));
                // (a chop through its middle: the axe's edge crosses the web a little before the hand, which then
                // goes through the slit it made)
                test.swingFrom = w.centre + w.n * 14.f;
                test.swingTo   = w.centre - w.n * 10.f;
                return;
            }
            if (test.frames < 60)
            {
                local.motion = {}; // (the teleport is no walk through the webs)
                if (!flatplay::active())
                {
                    Cbuf_AddText(
                        va("vr_mock_hand_to main %.1f %.1f %.1f\n", test.swingFrom.x, test.swingFrom.y, test.swingFrom.z));
                }
                return;
            }
            test.swingSnaps = st.stats.snaps;
            test.walkStep   = 0;
            testGo(Step::Swing);
            return;
        }
        case Step::Swing:
        {
            if (flatplay::active())
            {
                // The flat screen's melee swing (attack held a moment)
                Cbuf_AddText(test.walkStep == 0 ? "+attack\n" : test.walkStep == 6 ? "-attack\n" : "");
                if (++test.walkStep > 60)
                {
                    testGo(Step::Swung);
                }
                return;
            }
            const float     t = static_cast<float>(test.walkStep) / 12.f;
            const glm::vec3 p = test.swingFrom + (test.swingTo - test.swingFrom) * za::min(t, 1.f);
            Cbuf_AddText(va("vr_mock_hand_to main %.1f %.1f %.1f\n", p.x, p.y, p.z));
            if (++test.walkStep > 16)
            {
                testGo(Step::Swung);
            }
            return;
        }
        case Step::Swung:
        {
            if (test.web >= 0)
            {
                const Web& w = st.webs[static_cast<za::SizeT>(test.web)];
                glm::vec3  posed[2]{};
                (void)handPositions(posed);
                const glm::vec3 hand    = posed[1];
                bool            anyLine = false;
                for (int i = 0; i < w.cutCount; ++i)
                {
                    anyLine = anyLine || !w.cuts[i].hole;
                }
                // (VR: a chop, the blade first, the hand through its slit; flat: the melee swing cuts it)
                const bool ok = flatplay::active()
                                    ? anyLine
                                    : w.cutCount >= 1 && !w.cuts[0].hole && st.stats.snaps == test.swingSnaps;
                check(ok,
                      va("the hand's crowbar (blunt: any weapon cuts a web) swung through a web cuts it, no hole (%d cuts, %s; held %s; blade %s slot %d "
                         "%s, %.0f u long, %.0f u/s; its ends %.1f / %.1f off the web's plane, the hand %.1f)",
                         static_cast<int>(w.cutCount),
                         w.cutCount > 0 && w.cuts[0].hole ? "a hole" : "a line",
                         weapons::heldModel(1) ? weapons::heldModel(1)->name : "nothing",
                         local.bladeAt[1] >= host_framecount - 1 ? "seen" : "not seen",
                         st.stats.bladeSlot,
                         st.stats.bladeHeld ? "a blade" : "no blade",
                         st.stats.bladeLen,
                         st.stats.bladeSpeed,
                         glm::dot(local.bladeA[1] - w.p[0], w.n),
                         glm::dot(local.bladeB[1] - w.p[0], w.n),
                         glm::dot(hand - w.p[0], w.n)));
            }
            Cbuf_AddText("-grabright\nvr_mock_button main grip 0\n");
            Cvar_SetValueQuick(&vr_amb_webs, 3.f);
            testGo(Step::Restream);
            return;
        }
        case Step::Restream:
        case Step::Restream2:
        case Step::Restream3:
        {
            if (test.frames < 3)
            {
                return;
            }
            if (test.step == Step::Restream)
            {
                check(st.builtLevel == 3, "the webs built again at High");
                Cvar_SetValueQuick(&vr_amb_webs, 2.f);
                testGo(Step::Restream2);
                return;
            }
            const Web* found = nullptr;
            for (const Web& w : st.webs)
            {
                found = w.key == test.cutKey ? &w : found;
            }
            check(found && found->cutCount == test.cutCount && found->cuts[0].t == test.cutT,
                  test.step == Step::Restream2 ? "built again (High, then Medium): the cut web still cut"
                                               : "Cobwebs Off and on again: the cut web still cut");
            if (test.step == Step::Restream2)
            {
                Cvar_SetValueQuick(&vr_amb_webs, 0.f);
                release(); // (as the draw does with Cobwebs Off)
                check(st.webs.empty(), "Cobwebs Off: the webs freed");
                Cvar_SetValueQuick(&vr_amb_webs, 2.f);
                testGo(Step::Restream3);
                return;
            }
            testGo(Step::BurnGo);
            return;
        }
        case Step::BurnGo:
            // An explosion beside another: burnt, then gone
            test.burnWeb = nearestWeb(view, -1, true);
            if (test.burnWeb >= 0)
            {
                hit(st.webs[static_cast<za::SizeT>(test.burnWeb)].centre + glm::vec3{0.f, 0.f, -20.f}, 120.f, true);
                check(st.webs[static_cast<za::SizeT>(test.burnWeb)].burnT >= 0.f, "an explosion sets a web near it on fire");
            }
            // ... and each hot thing at one's middle (vr_hotsources.cpp: the flamethrower's flame, a held torch's, a flare)
            for (const char* model :
                 {"progs/s_burst_flame.spr", "progs/vrtorch.mdl", "progs/vr_flare.mdl", "progs/spike.mdl"})
            {
                int pick = -1;
                for (za::SizeT k = 0; k < st.webs.size() && pick < 0; ++k)
                {
                    const Web& w = st.webs[k];
                    pick         = w.burnT < 0.f && !w.gone && !w.carved ? static_cast<int>(k) : -1;
                }
                if (pick < 0)
                {
                    check(false, va("a web to try %s at", model));
                    continue;
                }
                const bool burns = hot::kindOf(model) != hot::Kind::None;
                hot::testClear();
                hot::testAdd(model, st.webs[static_cast<za::SizeT>(pick)].centre, 12);
                burnHot(hot::gatherAt(cl.time), true);
                hot::testClear();
                check((st.webs[static_cast<za::SizeT>(pick)].burnT >= 0.f) == burns,
                      va("%s (%s) at a web: %s", model, hot::kindName(hot::kindOf(model)), burns ? "on fire" : "nothing"));
            }
            testGo(Step::Burnt);
            return;
        case Step::Burnt:
        {
            // (burnall: gone once the fire's front has crossed it and its last thread's time is up, and not at once)
            const Web*  bw   = test.burnWeb >= 0 ? &st.webs[static_cast<za::SizeT>(test.burnWeb)] : nullptr;
            const float most = bw ? webFrontTime(bw->radius * 2.f) + burnfx::WEB_UNEVEN + webFireTime() : 0.f;
            if (bw && test.frames == 2)
            {
                check(!burnfx::fireShown() || !burntOut(*bw), "a web on fire is drawn while its fire crosses it");
            }
            if (bw && !burntOut(*bw) && static_cast<float>(test.frames) < (most + 1.f) * 72.f)
            {
                return;
            }
            check(bw && burntOut(*bw), va("a burnt web is gone after its fire (%.2f s at most)", most));
            // burncost: the Burning Glow at 0: a web that catches is gone at once, no fire drawn
            {
                const float glow = vr_burnfx_glow.value;
                Web*        gw   = nullptr;
                for (Web& w : st.webs)
                {
                    gw = !gw && w.burnT < 0.f && !w.gone && !w.carved ? &w : gw;
                }
                if (gw)
                {
                    Cvar_SetValueQuick(&vr_burnfx_glow, 0.f);
                    burn(*gw, gw->centre);
                    check(gw->burnT >= 0.f && burntOut(*gw), "Burning Glow 0: a web that catches is gone at once (no fire)");
                    Cvar_SetValueQuick(&vr_burnfx_glow, glow);
                }
                else
                {
                    check(false, "a whole web to try Burning Glow 0 at");
                }
            }
            Cbuf_AddText(va("map %s\n", test.map.cStr()));
            testGo(Step::Reload);
            return;
        }
        case Step::Off:
            if (test.frames < 3)
            {
                return;
            }
            check(st.webs.empty() && st.verts.empty() && st.atlas == 0, "Cobwebs Off: nothing kept, nothing drawn");
            testFinish();
            return;
        default:
            return;
    }
}

void init()
{
    Cmd_AddCommand("vr_amb_webs_info", info_f);
    Cmd_AddCommand("vr_amb_webs_goto", goto_f); // vr_amb_webs_goto [kind: 0 corner, 1 door frame, 2 beam gap]
    // (not vr_amb_webs_tear / _burn: those are tunables' names, a command of the same name never registers)
    Cmd_AddCommand("vr_amb_webs_tear_nearest", tearHere_f); // the nearest whole web torn through its middle
    Cmd_AddCommand("vr_amb_webs_burn_nearest", burnHere_f); // the nearest web set on fire
    Cmd_AddCommand("vr_amb_webs_fire_info", fireInfo_f);    // (burncost: the burning webs as numbers, mp_mossfire)
    Cmd_AddCommand("vr_amb_webs_cut_nearest", cutHere_f); // vr_amb_webs_cut_nearest [off]: a blade's stroke through it
    Cmd_AddCommand("vr_amb_webs_cut_bench", cutBench_f);  // vr_amb_webs_cut_bench [n]: a swing's sweep's cost
    Cmd_AddCommand("vr_amb_webs_test", test_f);           // vr_amb_webs_test [map]
    Cmd_AddCommand("vr_amb_webs_anchors", anchors_f);     // vr_amb_webs_anchors [n]: the webs hanging loose at an end
    Cmd_AddCommand("vr_amb_webs_atlas", atlasDump_f);     // the atlas written to webs_atlas.png (cobwebres)
}

void prepare()
{
    if (level() != 0 && cl.worldmodel)
    {
        build(cl.worldmodel);
    }
}

void shutdown()
{
    release();
    if (st.atlas != 0)
    {
        GL_DeleteNativeTexture(st.atlas);
        st.atlas = 0;
    }
}

int shotLine(const glm::vec3& from, const glm::vec3& to)
{
    // (cutburn, his words 2026-12-05: "any projectile or gunfire" cuts a cobweb: a hitscan shot's whole line, not only
    // where it hit; the projectiles are swept as the moving entities are, tearsAndBurns)
    constexpr float SHOT_RADIUS = 3.f;
    const glm::vec3 d           = to - from;
    const float     len         = glm::length(d);
    if (level() == 0 || st.webs.empty() || vr_amb_webs_tear.value == 0.f || len < 1e-3f)
    {
        return 0;
    }
    const glm::vec3 dir = d / len;
    int             n   = 0;
    for (Web& w : st.webs)
    {
        if (w.burnT >= 0.f || w.cutCount >= MAX_CUTS || w.carved)
        {
            continue;
        }
        const float t = za::clamp(glm::dot(w.centre - from, dir), 0.f, len);
        if (glm::length(from + dir * t - w.centre) > w.radius + SHOT_RADIUS)
        {
            continue;
        }
        const float across = glm::dot(dir, w.n);
        if (za::fabs(across) < 1e-3f)
        {
            continue; // (along its plane: it grazes nothing)
        }
        const float s = glm::dot(w.p[0] - from, w.n) / across;
        if (s < 0.f || s > len)
        {
            continue;
        }
        const glm::vec3 p = from + dir * s;
        const glm::vec3 q = nearestOnWeb(w, p);
        if (glm::length(q - p) > SHOT_RADIUS)
        {
            continue;
        }
        tear(w, q, dir, SHOT_RADIUS);
        ++n;
    }
    st.stats.shotTears += static_cast<za::U32>(n);
    return n;
}

burnfx::SeatDraw seatDraw(const int seat)
{
    return seatDraws.get(za::clamp(seat, 0, seat::maxSeats - 1));
}

int burnNear(const glm::vec3& view, const float radius)
{
    return burnAround(view, radius);
}

// Reconstruct only nearby candidates in the fuse's leaf, using the same seeds, geometry
// and light checks as a client. No atlas, global spacing pass, damage or visibility state.
bool serverContact(qmodel_t* world, const glm::vec3& at, const glm::vec3& source, float radius)
{
    if (!level() || vr_amb_webs_density.value <= 0.f)
        return false;
    vec3_t         pos{at.x, at.y, at.z};
    const mleaf_t* leaf = Mod_PointInLeaf(pos, world);
    if (!leaf || !leaf->firstmarksurface || !world->surfaces)
        return false;
    const auto nearFace = [&](int i)
    {
        const msurface_t* s  = &world->surfaces[leaf->firstmarksurface[i]];
        const texture_t*  tx = textureOf(world, s);
        if (!s->plane || s->numedges > 64 || !tx || (s->flags & (SURF_DRAWSKY | SURF_DRAWTURB | SURF_DRAWBACKGROUND)) ||
            tx->type == TEXTYPE_SKY || TEXTYPE_ISLIQUID(tx->type) || tx->type == TEXTYPE_CUTOUT)
            return static_cast<const msurface_t*>(nullptr);
        return s;
    };
    const auto vertex = [&](const msurface_t* s, int e)
    {
        const int edge = world->surfedges[s->firstedge + e];
        return world->vertexes[world->edges[edge > 0 ? edge : -edge].v[edge > 0 ? 0 : 1]].position;
    };
    const float     size    = za::clamp(vr_amb_webs_size.value, 0.1f, 5.f);
    const float     density = za::clamp(vr_amb_webs_density.value, 0.f, 10.f) *
                              (level() == 1   ? 0.45f
                               : level() == 2 ? 1.f
                                              : 1.6f);
    constexpr float chance[]{0.6f, 0.13f, 0.35f};
    int             budget = 16;
    const int       limit  = za::min(leaf->nummarksurfaces, 128);
    for (int i = 0; i < limit; ++i)
    {
        const auto* ceiling = nearFace(i);
        if (!ceiling || surfNormal(ceiling).z >= -0.7f)
            continue;
        for (int edge = 0; edge < ceiling->numedges; ++edge)
        {
            const float*    p = vertex(ceiling, edge);
            const glm::vec3 v{p[0], p[1], p[2]};
            if (v.z < at.z - 6.f || glm::distance(v, at) > 56.f * size + 6.f)
                continue;
            if (--budget < 0)
                return false;
            const za::U64 key = cornerKey(p);
            Face          faces[8];
            int           count = 0;
            for (int j = 0; j < limit && count < 8; ++j)
            {
                const auto* s = nearFace(j);
                if (!s)
                    continue;
                const glm::vec3 n    = surfNormal(s);
                bool            seen = false;
                for (int k = 0; k < count; ++k)
                    seen |= glm::dot(faces[k].n, n) > 0.97f;
                for (int k = 0; !seen && k < s->numedges; ++k)
                {
                    if (cornerKey(vertex(s, k)) == key)
                    {
                        faces[count++] = {n, s};
                        break;
                    }
                }
            }
            const za::U32 seed = mapSeed(world) ^
                                 hashU32(static_cast<za::U32>(key) ^ hashU32(static_cast<za::U32>(key >> 32)));
            Web           w;
            if (count < 2 || !webAt(world, v, faces, count, seed, size, w) ||
                glm::distance(nearestOnWeb(w, at), at) > 6.f || glm::distance(nearestOnWeb(w, source), source) > radius)
                continue;
            const glm::vec3 l   = w.light[0] + w.light[1] + w.light[2] + w.light[3];
            const float     lit = za::max(l.x, za::max(l.y, l.z));
            float           age = 0.f;
            for (int k = 0; k < count; ++k)
                age = za::max(age, textureAge(world, faces[k].surf, false));
            const float dark = za::clamp(vr_amb_webs_dark.value, 0.f, 4.f) * age;
            if (lit <= dark &&
                hash01(seed ^ 0xc0b3eb5u) < chance[static_cast<int>(w.kind)] * density *
                                                za::clamp(1.3f - 0.6f * lit / za::max(dark, 1e-3f), 0.5f, 1.3f))
                return true;
        }
    }
    return false;
}

void touchFlame(const glm::vec3& at, float radius)
{
    if (!level() || vr_amb_webs_burn.value <= 0.f)
    {
        return;
    }
    for (Web& w : st.webs)
    {
        if (w.burnT < 0.f && !w.gone && !w.carved && glm::distance(w.centre, at) < w.radius + radius &&
            glm::distance(nearestOnWeb(w, at), at) < radius)
        {
            burn(w, at);
            burnfx::lit(w.burnAt, w.radius * WEB_FIRE);
        }
    }
}

void hit(const glm::vec3& pos, const float radius, const bool burnIt)
{
    if (level() == 0 || st.webs.empty())
    {
        return;
    }
    const float r = burnIt ? za::clamp(vr_amb_webs_burn.value, 0.f, 2000.f) * (radius / 120.f) : radius;
    for (Web& w : st.webs)
    {
        if (glm::length(w.centre - pos) > r + w.radius)
        {
            continue;
        }
        if (burnIt)
        {
            if (w.burnT < 0.f && !w.gone && !w.carved)
            {
                burn(w, pos);
                burnfx::lit(w.burnAt, w.radius * WEB_FIRE);
            }
        }
        else if (vr_amb_webs_tear.value != 0.f)
        {
            const glm::vec3 q = nearestOnWeb(w, pos);
            if (glm::length(q - pos) <= r)
            {
                tear(w, q, w.n, r);
            }
        }
    }
}

int recentTears(glm::vec3* out, const int room)
{
    int         n   = 0;
    const float now = static_cast<float>(cl.time);
    for (const Recent& r : st.recent)
    {
        if (n < room && now - r.t >= 0.f && now - r.t < RECENT_TIME)
        {
            out[n++] = r.at;
        }
    }
    return n;
}

void requestBlades()
{
    // (before vr_grasshands.cpp's frame: the blades' points wanted with the grass and the moss off; the moss's draw
    // sets the flag for itself later in the frame)
    if (level() != 0 && vr_amb_webs_tear.value != 0.f && vr_amb_webs_cut.value != 0.f)
    {
        grass::grasshands::alsoWanted(true);
    }
}

bool handPositions(glm::vec3 out[2])
{
    return localPlayerHands(seat::currentCtx(), out);
}

void drawVertices(const Vertex* v, const int count)
{
    if (count <= 0 || !glprogs.ambwebs)
    {
        return;
    }
    ensureAtlas();
    GLuint  buf = 0;
    GLbyte* ofs = nullptr;
    GL_Upload(GL_ARRAY_BUFFER, v, static_cast<size_t>(count) * sizeof(Vertex), &buf, &ofs);
    GL_UseProgram(glprogs.ambwebs);
    GL_SetState(GLS_BLEND_ALPHA | GLS_NO_ZWRITE | GLS_CULL_NONE | GLS_ATTRIBS(4));
    // (burnall: a burning web's fire: its glow, a thread's time alight, the flicker's clock)
    GL_Uniform4fFunc(0, burnfx::fireGlow(), webFireTime(), static_cast<float>(cl.time), 0.f);
    GL_BindNative(GL_TEXTURE0, GL_TEXTURE_2D, st.atlas);
    GL_BindBuffer(GL_ARRAY_BUFFER, buf);
    GL_VertexAttribPointerFunc(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), ofs + offsetof(Vertex, pos));
    GL_VertexAttribPointerFunc(1, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), ofs + offsetof(Vertex, uv));
    GL_VertexAttribPointerFunc(2, 4, GL_UNSIGNED_BYTE, GL_TRUE, sizeof(Vertex), ofs + offsetof(Vertex, rgba));
    GL_VertexAttribPointerFunc(3, 1, GL_FLOAT, GL_FALSE, sizeof(Vertex), ofs + offsetof(Vertex, fire));
    glDrawArrays(GL_TRIANGLES, 0, count);
}

void drawTranslucent()
{
    // Single-pass stereo: drawn in each eye's own view after the multiview pass (as the grass)
    if (!cl.worldmodel || VR_StereoSinglePhase() == 1)
    {
        return;
    }
    if (level() == 0)
    {
        if (st.builtModel || !st.webs.empty())
        {
            release(); // (Off: nothing kept)
        }
    }
    else
    {
        frame();
        viewVertices();
        // (burncost: this seat's view's draw, for vr_burnfx_seats_test)
        seatDraws.get(seat::current().index) = burnfx::SeatDraw{host_framecount,
                                                                static_cast<float>(cl.time),
                                                                static_cast<int>(st.verts.size()),
                                                                st.alightVerts};
        if (!st.verts.empty())
        {
            QVR_GPU_PROFILE("vr cobwebs");
            drawVertices(st.verts.data(), static_cast<int>(st.verts.size()));
        }
    }
    ambflies::draw(); // (the flies: the same program and atlas)
    if (level() == 0 && ambflies::idle() && st.atlas != 0)
    {
        GL_DeleteNativeTexture(st.atlas);
        st.atlas = 0;
    }
}

const char* pageLine(const int line)
{
    switch (line)
    {
        case 0:
            return va("Webs on this map: %u (%u corners, %u door frames, %u beam gaps)",
                      static_cast<unsigned>(st.webs.size()),
                      st.stats.placed[0],
                      st.stats.placed[1],
                      st.stats.placed[2]);
        case 1:
            return va("Drawn: %u webs, %u vertices; CPU %.3f ms a frame; %.2f MB",
                      st.stats.drawn,
                      st.stats.verts,
                      st.stats.frameMsAvg,
                      static_cast<double>(bytes()) / (1024.0 * 1024.0));
        default:
            return va("Torn: %u (cut %u, snapped %u); burnt: %u; pieces %d; placed in %.1f ms",
                      st.stats.torn,
                      st.stats.cuts,
                      st.stats.snaps,
                      st.stats.burnt,
                      st.pieceCount,
                      st.stats.buildMs);
    }
}

// ---- savefx: the damage in a saved game -----------------------------------------------------------------------------
//
// u32 webs, each: u64 key, u8 what (1 torn, 2 burnt, 4 gone), the tear (t, at, radius, dir), the burn (t, at), u8 cuts,
// each: a, b, dir, perp, t, lastT, gap, reach, slack, open, u8 hole. Times are cl.time (moved to the loaded game's).

namespace
{

void putVec(savefx::Writer& w, const glm::vec3& v)
{
    w.f32(v.x);
    w.f32(v.y);
    w.f32(v.z);
}

[[nodiscard]] glm::vec3 getVec(savefx::Reader& r)
{
    const float x = r.f32();
    const float y = r.f32();
    const float z = r.f32();
    return glm::vec3{x, y, z};
}

void putDamage(savefx::Writer& w, const Web& web)
{
    w.u64(web.key);
    const za::U8 what = static_cast<za::U8>(
        (web.tearT >= 0.f ? 1u : 0u) | (web.burnT >= 0.f ? 2u : 0u) | (web.gone ? 4u : 0u));
    w.u8(what);
    if (what & 1u)
    {
        w.f32(web.tearT);
        putVec(w, web.tearAt);
        w.f32(web.tearR);
        putVec(w, web.tearDir);
    }
    if (what & 2u)
    {
        w.f32(web.burnT);
        putVec(w, web.burnAt);
    }
    const int n = za::clamp(static_cast<int>(web.cutCount), 0, MAX_CUTS);
    w.u8(static_cast<za::U8>(n));
    for (int i = 0; i < n; ++i)
    {
        const Cut& c = web.cuts[i];
        putVec(w, c.a);
        putVec(w, c.b);
        putVec(w, c.dir);
        putVec(w, c.perp);
        w.f32(c.t);
        w.f32(c.lastT);
        w.f32(c.gap);
        w.f32(c.reach);
        w.f32(c.slack);
        w.f32(c.open);
        w.u8(c.hole ? 1u : 0u);
    }
}

// A saved time on the loaded game's clock (a set time stays set: >= 0).
[[nodiscard]] float shifted(const float t, const float shift)
{
    return t < 0.f ? t : za::max(t + shift, 0.f);
}

} // namespace

void saveFx(savefx::Writer& w)
{
    za::U32 count = 0;
    for (const Web& web : st.webs)
    {
        count += damaged(web) ? 1u : 0u;
    }
    // (the kept list's webs not built now: Cobwebs Off, or a build at another level that placed them elsewhere)
    auto built = [](const za::U64 key)
    {
        for (const Web& web : st.webs)
        {
            if (web.key == key && damaged(web))
            {
                return true;
            }
        }
        return false;
    };
    for (const Web& k : st.kept)
    {
        count += damaged(k) && !built(k.key) ? 1u : 0u;
    }
    w.u32(count);
    for (const Web& web : st.webs)
    {
        if (damaged(web))
        {
            putDamage(w, web);
        }
    }
    for (const Web& k : st.kept)
    {
        if (damaged(k) && !built(k.key))
        {
            putDamage(w, k);
        }
    }
}

bool loadFx(savefx::Reader& r, const float shift)
{
    const za::U32 count = r.u32();
    if (!r.ok || count > 100000u)
    {
        return false;
    }
    for (za::U32 i = 0; i < count; ++i)
    {
        Web web;
        web.key           = r.u64();
        const za::U8 what = r.u8();
        if (what & 1u)
        {
            web.tearT   = shifted(r.f32(), shift);
            web.tearAt  = getVec(r);
            web.tearR   = r.f32();
            web.tearDir = getVec(r);
        }
        if (what & 2u)
        {
            web.burnT  = shifted(r.f32(), shift);
            web.burnAt = getVec(r);
        }
        web.gone    = (what & 4u) != 0;
        const int n = r.u8();
        if (!r.ok || n > MAX_CUTS)
        {
            return false;
        }
        web.cutCount = static_cast<za::U8>(n);
        for (int c = 0; c < n; ++c)
        {
            Cut& cut  = web.cuts[c];
            cut.a     = getVec(r);
            cut.b     = getVec(r);
            cut.dir   = getVec(r);
            cut.perp  = getVec(r);
            cut.t     = shifted(r.f32(), shift);
            cut.lastT = shifted(r.f32(), shift);
            cut.gap   = r.f32();
            cut.reach = r.f32();
            cut.slack = r.f32();
            cut.open  = r.f32();
            cut.hole  = r.u8() != 0;
        }
        if (!r.ok)
        {
            return false;
        }
        st.kept.pushBack(web);
    }
    // (webs already built on this map: theirs given back now; else the build does)
    restoreDamage();
    return true;
}

za::U32 carvedWebsLeftOut()
{
    return carvedWebs;
}

void websNear(const glm::vec3& p, const float r, int& all, int& shown, glm::vec3* first)
{
    all   = 0;
    shown = 0;
    for (const Web& w : st.webs)
    {
        if (glm::distance(w.centre, p) > r)
        {
            continue;
        }
        if (first && all == 0)
        {
            *first = w.centre;
        }
        all++;
        shown += w.carved ? 0 : 1;
    }
}

bool pickWeb(const glm::vec3& from, bool (*ok)(const glm::vec3& at), glm::vec3& centre)
{
    float best = 1e30f;
    for (const Web& w : st.webs)
    {
        const float d = glm::distance(w.centre, from);
        if (d < best && !damaged(w) && !w.carved && ok(w.centre))
        {
            best   = d;
            centre = w.centre;
        }
    }
    return best < 1e30f;
}

bool webBurns(const glm::vec3& centre)
{
    for (const Web& w : st.webs)
    {
        if (glm::distance(w.centre, centre) < 0.01f)
        {
            return w.burnT >= 0.f;
        }
    }
    return false;
}

za::U64 damageHash()
{
    za::Vector<za::U64> parts;
    auto q = [](const float v) { return static_cast<za::U64>(static_cast<za::I32>(za::floor(v * 16.f + 0.5f))); };
    for (const Web& web : st.webs)
    {
        if (!damaged(web))
        {
            continue;
        }
        za::U64 h = web.key * 1099511628211ull ^ (web.tearT >= 0.f ? 1u : 0u) ^ (web.burnT >= 0.f ? 2u : 0u) ^
                    (web.gone ? 4u : 0u) ^ (static_cast<za::U64>(web.cutCount) << 3);
        for (int i = 0; i < web.cutCount && i < MAX_CUTS; ++i)
        {
            const Cut& c = web.cuts[i];
            h            = (h ^ q(c.a.x) ^ (q(c.a.y) << 16) ^ (q(c.a.z) << 32) ^ (q(c.b.x) << 8) ^ (q(c.b.y) << 24) ^
                            (q(c.b.z) << 40) ^ (c.hole ? 1ull << 63 : 0ull)) *
                           1099511628211ull;
        }
        parts.pushBack(h);
    }
    za::quickSort(parts.begin(), parts.end(), [](const za::U64 a, const za::U64 b) { return a < b; });
    za::U64 h = 1469598103934665603ull;
    for (const za::U64 v : parts)
    {
        h = (h ^ v) * 1099511628211ull;
    }
    return h;
}

int damagedCount()
{
    int n = 0;
    for (const Web& web : st.webs)
    {
        n += damaged(web) ? 1 : 0;
    }
    return n;
}

int testDamage(const glm::vec3& at, const int n)
{
    int done = 0;
    for (int k = 0; k < n; ++k)
    {
        const int i = nearestWeb(at, -1, true);
        if (i < 0)
        {
            break;
        }
        Web& w = st.webs[static_cast<za::SizeT>(i)];
        switch (k % 4)
        {
            case 0:
                tear(w, w.centre, w.n, 4.f);
                break;
            case 1:
                (void)strokeThrough(w, 0.5f);
                break;
            case 2:
                (void)strokeThrough(w, 0.f);
                break;
            default:
                hit(w.centre, 2.f, true);
                break;
        }
        done += damaged(w) ? 1 : 0;
        if (!damaged(w))
        {
            tear(w, w.centre, w.n, 4.f); // (a stroke that missed its threads: torn instead, so the next is another web)
            done += damaged(w) ? 1 : 0;
        }
    }
    return done;
}

} // namespace qvr::ambwebs

extern "C" void VR_AmbWebsHit(const vec3_t pos, const float radius, const qboolean burn)
{
    qvr::ambwebs::hit(glm::vec3{pos[0], pos[1], pos[2]}, radius, burn != 0);
}

extern "C" void VR_AmbWebsShot(const vec3_t from, const vec3_t to)
{
    (void)qvr::ambwebs::shotLine(glm::vec3{from[0], from[1], from[2]}, glm::vec3{to[0], to[1], to[2]});
}
