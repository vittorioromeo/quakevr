// vr_occlusion.cpp -- the models that the world hides from the eyes, not drawn (VR_Occluded: r_alias.c's cull, r_world.c's).
//
// The map's PVS is what can be seen from anywhere in the room: in ad_magna three quarters of the triangles of the models in
// view stood behind walls. A tiler sorts every one of them into its tiles for nothing, and the CPU lights and poses them.
//
// The world's larger faces are drawn into a small depth buffer an eye on the job pool (raster), out of this very frame's
// matrices: nothing appears late, as it would with the GPU's occlusion queries, whose answer is some frames old. A model
// is hidden where its box is behind that buffer everywhere it covers, in both eyes. All errors are on the side of drawing:
// - a pixel's depth is the face's furthest within the pixel, a box's its nearest corner, a pixel more round it;
// - only opaque faces of the world; what a carved box reaches is cut out of them (punch); no brush model hides anything;
// - a model seen within the last frames (keepFrames) is drawn: a gap thinner than a pixel is found by some of them.
// Made only while there is enough in sight (worthModels, worthTriangles: what was asked about in the last round) and while it
// hides something: where it hid less than savedModels and savedTriangles it is tried again after restRounds.
//
// The compiler cut the walls into pieces of at most 240 units and wherever its tree's planes went through them: they are put
// together again (build), a third of the faces and fewer seams.

#include "vr_api_render.h"
#include "vr_geomod.hpp"
#include "vr_jobs.hpp"
#include "vr_mem.hpp"
#include "q_types.h"
#include "cvar.h"
#include "client.h"
#include "gl_model.h"
#include "render.h"
#include "r_passes.h"
#include "glquake.h"

#include "Zancle/Base/Ctzll.hpp"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Container/Array.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Ceil.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Floor.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sqrt.hpp"

#include <glm/geometric.hpp>
#include <glm/vec3.hpp>

extern "C" cvar_t r_showtris; // (gl_rmain.c)

namespace qvr::occlusion
{
namespace
{
constexpr int   bufferWidth    = 384;
constexpr int   mostRows       = 288;   // (both whole tiles)
constexpr int   mostBuffers    = 8;     // four views of two eyes
constexpr float nearest        = 1.f;   // units before the eye: what is nearer hides nothing and is never hidden
constexpr float smallestFace   = 256.f; // square units: smaller faces aren't kept
constexpr float smallestCover  = 4.f;   // the buffer's pixels a face must cover to be drawn into it
constexpr float boxMargin      = 2.f;   // units
constexpr int   mostCorners    = 24;    // of a face
constexpr int   tile           = 8;     // pixels: a square of them has its furthest depth beside it
constexpr int   keepFrames     = 16;    // a model that was seen is drawn this much longer
constexpr int   worthModels    = 48;
constexpr int   worthTriangles = 12000;
constexpr int   savedModels    = 32;
constexpr int   savedTriangles = 10000;
constexpr int   restRounds     = 90;
constexpr auto  tilesPerBuffer = static_cast<za::SizeT>(bufferWidth / tile) * (mostRows / tile);

struct Face
{
    glm::vec3 centre, normal;
    float     dist, radius, area;
    int       first, corners;
};

enum Lane
{
    centreX,
    centreY,
    centreZ,
    normalX,
    normalY,
    normalZ,
    distance,
    radius,
    area,
    lanesEach
};

struct Buffer
{
    glm::vec3 eye{0.f};
    float     m[16]{};
    glm::vec3 x{0.f}, y{0.f}, w{0.f}; // the direction through the picture's middle and by a whole half of it, at depth 1
    int                       rows{0};
    int                       kind{-1}, eye0{0}, seat{0}; // whose (r_view_t: a view is copied before it is drawn)
    const mleaf_t*            leaf{nullptr};
    int                       version{0}; // Round::version of `faces`
    za::Vector<unsigned char> seen;       // the leaf's PVS, a bit a leaf
    za::Vector<za::U64>       marked;     // one bit per face, including any pieces left by a cut
    za::Vector<Face>          faces;      // those in it
    za::Vector<float>         lanes;      // [Lane][face]: what raster chooses them by
    za::Vector<int>           chosen;     // [face]
    jobs::Future<void>        job;
};

struct Seen
{
    const void* key;
    int         frame;
    int         used;
};

struct Round
{
    int         used{0};                 // its buffers
    int         models{0}, triangles{0}; // asked about since the last round began
    int         hiddenModels{0}, hiddenTriangles{0};
    bool        tried{false};   // it had buffers
    bool        early{false};   // decided already, for the round to come
    int         rest{0};        // rounds without, still
    const void* faces{nullptr}; // the world's surfaces that State::faces are of
    int         version{0};     // counts the changes of State::faces
    int         boxes{0};       // the carved boxes cut out of them, and the last one
    glm::vec3   lo{0.f}, hi{0.f};
};

struct State
{
    za::Vector<Face>      faces;
    za::Vector<glm::vec3> corners;
    za::Vector<za::SizeT> leafStart; // ranges into leafFaces, indexed by PVS bit
    za::Vector<int>       leafFaces;
    za::Vector<za::SizeT> parents;  // only the extra faces appended by punch, in their order of creation
    za::Vector<float>     depth;    // [buffer][row][column]: 1 / the depth of what is nearest, 0 nothing
    za::Vector<float>     furthest; // [buffer][row][column] of the tiles: the least of their pixels
    za::Vector<Seen>      seen;     // by the model's address
    za::Vector<Buffer>    buffers;  // mostBuffers, made with the first round
    za::Vector<Round>     round;    // one
    auto                  members()
    {
        return qvr::mem::list(faces, corners, leafStart, leafFaces, parents, depth, furthest, seen, buffers, round);
    }
};
mem::Scratch<State> state{"occlusion"}; // seat-shared: the round being drawn (main thread; its jobs end with it)

// A face out of its corners (front side: the plane's); false: too small to hide anything.
bool measure(Face& f, const glm::vec3* c)
{
    f.centre = glm::vec3{0.f};
    f.radius = f.area = 0.f;
    for (int k = 0; k < f.corners; k++)
    {
        f.centre += c[k] / static_cast<float>(f.corners);
    }
    for (int k = 0; k < f.corners; k++)
    {
        f.radius = za::max(f.radius, glm::length(c[k] - f.centre));
        f.area += k >= 2 ? 0.5f * glm::length(glm::cross(c[k - 1] - c[0], c[k] - c[0])) : 0.f;
    }
    return f.area >= smallestFace;
}

// The compiler's pieces of the world's walls, put together to convex faces again.
struct Merger
{
    struct Piece
    {
        const mplane_t* plane;
        bool            back;
        int             into;  // the piece it has become part of, or itself
        int             first; // its corners in `loops`
        int             count;
    };
    struct Edge
    {
        int from{-1}, to{-1}, piece{-1};
    };
    const qmodel_t*   world;
    za::Vector<Piece> pieces;
    za::Vector<int>   loops; // vertices
    za::Vector<Edge>  edges; // by their two vertices and their plane; a power of two, never full

    [[nodiscard]] glm::vec3 at(int vertex) const
    {
        const float* p = world->vertexes[vertex].position;
        return {p[0], p[1], p[2]};
    }
    [[nodiscard]] int whole(int piece)
    {
        while (pieces[static_cast<za::SizeT>(piece)].into != piece)
        {
            Piece& p = pieces[static_cast<za::SizeT>(piece)];
            p.into   = pieces[static_cast<za::SizeT>(p.into)].into;
            piece    = p.into;
        }
        return piece;
    }
    [[nodiscard]] za::SizeT slot(int from, int to) const
    {
        const auto h = static_cast<unsigned>(from) * 0x9e3779b1u ^ static_cast<unsigned>(to) * 0x85ebca6bu;
        return (h ^ h >> 15) & (edges.size() - 1);
    }
    void note(int piece)
    {
        const Piece& p = pieces[static_cast<za::SizeT>(piece)];
        for (int k = 0; k < p.count; k++)
        {
            const int from = loops[static_cast<za::SizeT>(p.first + k)];
            const int to   = loops[static_cast<za::SizeT>(p.first + (k + 1 == p.count ? 0 : k + 1))];
            za::SizeT i    = slot(from, to);
            while (edges[i].piece >= 0 && !(edges[i].from == from && edges[i].to == to && whole(edges[i].piece) == piece))
            {
                i = (i + 1) & (edges.size() - 1);
            }
            edges[i] = {from, to, piece};
        }
    }
    // The other piece of the plane along an edge, or -1.
    [[nodiscard]] int across(int piece, int from, int to)
    {
        const Piece& p = pieces[static_cast<za::SizeT>(piece)];
        for (za::SizeT i = slot(to, from); edges[i].piece >= 0; i = (i + 1) & (edges.size() - 1))
        {
            const int    other = edges[i].from == to && edges[i].to == from ? whole(edges[i].piece) : piece;
            const Piece& q     = pieces[static_cast<za::SizeT>(other)];
            if (other != piece && q.plane == p.plane && q.back == p.back)
            {
                return other;
            }
        }
        return -1;
    }
    // 1 the corner turns the way a convex face's do, 0 it is on a straight line, -1 inwards.
    [[nodiscard]] int turn(const Piece& p, int a, int b, int c) const
    {
        const glm::vec3 u = at(b) - at(a), v = at(c) - at(b);
        const float*    n    = p.plane->normal;
        const float     side = glm::dot(glm::cross(v, u), glm::vec3{n[0], n[1], n[2]}) * (p.back ? -1.f : 1.f);
        const float     flat = 1.e-3f * glm::length(u) * glm::length(v);
        return side > flat ? 1 : side < -flat ? -1 : 0;
    }
    // Two pieces along p's edge k into one, when it is convex.
    [[nodiscard]] bool join(int piece, int k)
    {
        const Piece p    = pieces[static_cast<za::SizeT>(piece)];
        const auto  mine = [&](int i) { return loops[static_cast<za::SizeT>(p.first + i % p.count)]; };
        const int   a = mine(k), b = mine(k + 1), other = across(piece, a, b);
        if (other < 0)
        {
            return false;
        }
        const Piece q      = pieces[static_cast<za::SizeT>(other)];
        const auto  theirs = [&](int i) { return loops[static_cast<za::SizeT>(q.first + i % q.count)]; };
        int         j      = 0;
        while (j < q.count && !(theirs(j) == b && theirs(j + 1) == a))
        {
            j++;
        }
        if (j == q.count)
        {
            return false; // (an edge it had before it grew)
        }
        const int atA = turn(p, mine(k + p.count - 1), a, theirs(j + 2));
        const int atB = turn(p, theirs(j + q.count - 1), b, mine(k + 2));
        if (atA < 0 || atB < 0 || p.count + q.count - 2 > mostCorners)
        {
            return false;
        }
        const int first = static_cast<int>(loops.size());
        for (int i = atB ? 1 : 2; i < p.count; i++) // b (unless straight), p's others
        {
            loops.pushBack(mine(k + i));
        }
        for (int i = atA ? 1 : 2; i < q.count; i++) // a, q's others
        {
            loops.pushBack(theirs(j + i));
        }
        const int count = static_cast<int>(loops.size()) - first;
        if (count < 3)
        {
            loops.resize(static_cast<za::SizeT>(first));
            return false;
        }
        pieces[static_cast<za::SizeT>(other)].into  = piece;
        pieces[static_cast<za::SizeT>(piece)].first = first;
        pieces[static_cast<za::SizeT>(piece)].count = count;
        note(piece);
        return true;
    }
};

// The world's opaque faces of some size.
void build(const qmodel_t* world)
{
    Merger          m{world, {}, {}, {}};
    za::Vector<int> pieceOf; // [surface]
    pieceOf.resize(static_cast<za::SizeT>(world->numsurfaces), -1);
    for (int i = 0; i < world->nummodelsurfaces; i++)
    {
        const msurface_t& s = world->surfaces[world->firstmodelsurface + i];
        if (s.flags & (SURF_DRAWTURB | SURF_DRAWSKY | SURF_DRAWFENCE | SURF_NOTEXTURE | SURF_DRAWTILED) || s.numedges < 3)
        {
            continue;
        }
        const int     piece = static_cast<int>(m.pieces.size());
        Merger::Piece p{s.plane, (s.flags & SURF_PLANEBACK) != 0, piece, static_cast<int>(m.loops.size()), 0};
        const auto    vertex = [&](int k)
        {
            const int e = world->surfedges[s.firstedge + (k + s.numedges) % s.numedges];
            return static_cast<int>(e >= 0 ? world->edges[e].v[0] : world->edges[-e].v[1]);
        };
        for (int k = 0; k < s.numedges; k++) // (without the corners that the compiler put on straight lines)
        {
            if (m.turn(p, p.count ? m.loops.back() : vertex(-1), vertex(k), vertex(k + 1)))
            {
                m.loops.pushBack(vertex(k));
                p.count++;
            }
        }
        if (p.count < 3 || p.count > mostCorners)
        {
            m.loops.resize(static_cast<za::SizeT>(p.first));
            continue;
        }
        m.pieces.pushBack(p);
        pieceOf[static_cast<za::SizeT>(world->firstmodelsurface + i)] = piece;
    }
    za::SizeT size = 1024;
    while (size < m.loops.size() * 6)
    {
        size *= 2;
    }
    m.edges.resize(size);
    const int count = static_cast<int>(m.pieces.size());
    for (int i = 0; i < count; i++)
    {
        m.note(i);
    }
    bool more = true;
    for (int pass = 0; more && pass < 4; pass++)
    {
        more = false;
        for (int i = 0; i < count; i++)
        {
            for (int k = 0; m.pieces[static_cast<za::SizeT>(i)].into == i && k < m.pieces[static_cast<za::SizeT>(i)].count;
                 k++)
            {
                while (k < m.pieces[static_cast<za::SizeT>(i)].count && m.join(i, k))
                {
                    more = true;
                    k    = 0;
                }
            }
        }
    }

    state.faces.clear();
    state.corners.clear();
    state.parents.clear();
    state.leafFaces.clear();
    state.leafStart.clear();
    za::Vector<int> faceOf; // [piece]
    faceOf.resize(static_cast<za::SizeT>(count), -1);
    for (int i = 0; i < count; i++)
    {
        const Merger::Piece& p = m.pieces[static_cast<za::SizeT>(i)];
        if (p.into != i)
        {
            continue;
        }
        Face f{};
        f.first   = static_cast<int>(state.corners.size());
        f.corners = p.count;
        for (int k = 0; k < p.count; k++)
        {
            state.corners.pushBack(m.at(m.loops[static_cast<za::SizeT>(p.first + k)]));
        }
        if (!measure(f, &state.corners[static_cast<za::SizeT>(f.first)]))
        {
            state.corners.resize(static_cast<za::SizeT>(f.first));
            continue;
        }
        const float side = p.back ? -1.f : 1.f;
        f.normal         = glm::vec3{p.plane->normal[0], p.plane->normal[1], p.plane->normal[2]} * side;
        f.dist           = p.plane->dist * side;

        faceOf[static_cast<za::SizeT>(i)] = static_cast<int>(state.faces.size());
        state.faces.pushBack(f);
    }
    // Keep the BSP's leaf-to-face direction. On a leaf change each eye can visit just
    // the visible leaves instead of testing every face in the map against the PVS.
    state.leafStart.pushBack(0);
    for (int l = 1; l <= world->numleafs; ++l)
    {
        const mleaf_t& leaf = world->leafs[l];
        for (int k = 0; k < leaf.nummarksurfaces; k++)
        {
            const int piece = pieceOf[static_cast<za::SizeT>(leaf.firstmarksurface[k])];
            const int face  = piece < 0 ? -1 : faceOf[static_cast<za::SizeT>(m.whole(piece))];
            if (face >= 0)
                state.leafFaces.pushBack(face);
        }
        state.leafStart.pushBack(state.leafFaces.size());
    }
    Round& round = state.round[0];
    round.faces  = world->surfaces;
    round.boxes  = 0;
    round.version++;
}

struct Polygon
{
    int                                   count{0};
    za::Array<glm::vec3, mostCorners + 1> at{};
};

// The part of `p` where its coordinate on an axis is over (`above`) or under a value.
[[nodiscard]] Polygon part(const Polygon& p, int axis, float value, bool above)
{
    Polygon    out;
    const auto far = [&](const glm::vec3& v) { return above ? v[axis] - value : value - v[axis]; };
    for (int i = 0; i < p.count; i++)
    {
        const glm::vec3 &c = p.at[static_cast<za::SizeT>(i)],
                        &d = p.at[static_cast<za::SizeT>(i + 1 == p.count ? 0 : i + 1)];
        if (far(c) >= 0.f && out.count <= mostCorners)
        {
            out.at[static_cast<za::SizeT>(out.count++)] = c;
        }
        if ((far(c) >= 0.f) != (far(d) >= 0.f) && out.count <= mostCorners)
        {
            out.at[static_cast<za::SizeT>(out.count++)] = c + (d - c) * (far(c) / (far(c) - far(d)));
        }
    }
    return out;
}

// A carved box cut out of the faces it reaches: what is left of each round it.
void punch(const glm::vec3& lo, const glm::vec3& hi)
{
    const glm::vec3 middle = (lo + hi) * 0.5f, half = (hi - lo) * 0.5f;
    const za::SizeT count = state.faces.size();
    for (za::SizeT i = 0; i < count; i++)
    {
        const Face f = state.faces[i];
        if (!f.corners || za::abs(glm::dot(f.normal, middle) - f.dist) > glm::dot(glm::abs(f.normal), half) ||
            glm::length(glm::max(glm::abs(f.centre - middle) - half, glm::vec3{0.f})) > f.radius)
        {
            continue;
        }
        Polygon               rest;
        za::Array<Polygon, 6> around;
        for (rest.count = 0; rest.count < f.corners; rest.count++)
        {
            rest.at[static_cast<za::SizeT>(rest.count)] = state.corners[static_cast<za::SizeT>(f.first + rest.count)];
        }
        for (int k = 0; k < 6 && rest.count >= 3; k++)
        {
            const float value                 = k & 1 ? hi[k / 2] : lo[k / 2];
            around[static_cast<za::SizeT>(k)] = part(rest, k / 2, value, k & 1);
            rest                              = part(rest, k / 2, value, !(k & 1));
        }
        if (rest.count < 3)
        {
            continue; // (it passes the box by)
        }
        state.faces[i].corners = 0;
        for (const Polygon& p : around)
        {
            Face piece    = f;
            piece.corners = p.count;
            if (p.count < 3 || p.count > mostCorners || !measure(piece, p.at.data()))
            {
                continue;
            }
            piece.first = static_cast<int>(state.corners.size());
            for (int k = 0; k < p.count; k++)
            {
                state.corners.pushBack(p.at[static_cast<za::SizeT>(k)]);
            }
            if (!state.faces[i].corners)
            {
                state.faces[i] = piece;
            }
            else
            {
                state.faces.pushBack(piece);
                state.parents.pushBack(i);
            }
        }
    }
}

// The faces of the world as it is now.
void prepare(const qmodel_t* world)
{
    Round&    round = state.round[0];
    const int boxes = geomod::boxCount();
    glm::vec3 lo{0.f}, hi{0.f};
    if (round.boxes && round.boxes <= boxes)
    {
        geomod::box(round.boxes - 1, lo, hi);
    }
    if (round.faces != world->surfaces || round.boxes > boxes || (round.boxes && (lo != round.lo || hi != round.hi)))
    {
        build(world);
    }
    for (; round.boxes < boxes; round.boxes++)
    {
        geomod::box(round.boxes, round.lo, round.hi);
        punch(round.lo - 1.f, round.hi + 1.f);
        round.version++;
    }
}

void draw(const Buffer& b, float* depth, const Face& f, const glm::vec3* corners)
{
    struct Corner
    {
        float x, y, w;
    };
    const float                        width = static_cast<float>(bufferWidth), height = static_cast<float>(b.rows);
    za::Array<Corner, mostCorners + 2> clip, out;
    int                                count = f.corners;
    bool                               cut   = false;
    for (int i = 0; i < f.corners; i++)
    {
        const glm::vec3& p              = corners[i];
        const float      w              = b.m[3] * p.x + b.m[7] * p.y + b.m[11] * p.z + b.m[15];
        clip[static_cast<za::SizeT>(i)] = {b.m[0] * p.x + b.m[4] * p.y + b.m[8] * p.z + b.m[12],
                                           b.m[1] * p.x + b.m[5] * p.y + b.m[9] * p.z + b.m[13],
                                           w};
        cut                             = cut || w < nearest;
    }
    if (cut) // at the near plane
    {
        count = 0;
        for (int i = 0; i < f.corners; i++)
        {
            const Corner &c = clip[static_cast<za::SizeT>(i)],
                         &d = clip[static_cast<za::SizeT>(i + 1 == f.corners ? 0 : i + 1)];
            if (c.w >= nearest && count <= mostCorners + 1)
            {
                out[static_cast<za::SizeT>(count++)] = c;
            }
            if ((c.w >= nearest) != (d.w >= nearest) && count <= mostCorners + 1)
            {
                const float t                        = (nearest - c.w) / (d.w - c.w);
                out[static_cast<za::SizeT>(count++)] = {c.x + (d.x - c.x) * t, c.y + (d.y - c.y) * t, nearest};
            }
        }
        if (count < 3)
        {
            return;
        }
    }
    // A convex face crosses each row once in each direction. Keep the two crossings
    // separate so an edge writes its span without clearing or reading either array.
    int rowAt[mostCorners + 2], y0 = b.rows, y1 = 0;
    for (int i = 0; i < count; i++) // onto the picture
    {
        const auto    j = static_cast<za::SizeT>(i);
        const Corner& c = cut ? out[j] : clip[j];
        const float   k = 0.5f / c.w;
        out[j]          = {(c.x * k + 0.5f) * width, (c.y * k + 0.5f) * height, 1.f};
        rowAt[i]        = static_cast<int>(za::ceil(za::clamp(out[j].y, 0.f, height) - 0.5f));
        y0              = za::min(y0, rowAt[i]);
        y1              = za::max(y1, rowAt[i]);
    }
    if (y0 >= y1)
        return;

    float across[2][mostRows];
    int   crossings = 0;
    // Android's profile-guided build otherwise emits scalar loops for the edges, pixel depths
    // and face tests. They have independent lanes, including on short spans.
    for (int i = 0; i < count; i++)
    {
        const int j = i + 1 == count ? 0 : i + 1;
        if (rowAt[i] == rowAt[j])
            continue;
        const bool  reversed = rowAt[i] > rowAt[j];
        const int   first = reversed ? j : i, last = reversed ? i : j;
        const auto& c    = out[static_cast<za::SizeT>(first)];
        const auto& d    = out[static_cast<za::SizeT>(last)];
        const int   from = rowAt[first], to = rowAt[last];
        const float step = (d.x - c.x) / (d.y - c.y);
        float*      span = across[reversed];
        crossings += to - from;
#if defined(__clang__) && defined(__aarch64__)
    #pragma clang loop vectorize_width(4) interleave_count(1)
#endif
        for (int y = from; y < to; y++)
        {
            const float x = c.x + (static_cast<float>(y) + 0.5f - c.y) * step;
            span[y]       = za::clamp(x, 0.f, width);
        }
    }
    if (crossings != 2 * (y1 - y0)) // a non-convex projection cannot safely hide anything
        return;
    // 1 / the depth is flat over the picture: at a pixel's middle, less what it changes to the pixel's corner.
    const float scale = 1.f / (f.dist - glm::dot(f.normal, b.eye));
    const float gx = glm::dot(f.normal, b.x) * scale * 2.f / width, gy = glm::dot(f.normal, b.y) * scale * 2.f / height;
    const float at = glm::dot(f.normal, b.w - b.x - b.y) * scale + 0.5f * (gx + gy) - 0.5f * (za::abs(gx) + za::abs(gy));
    for (int y = y0; y < y1; y++)
    {
        const float left  = za::min(across[0][y], across[1][y]);
        const float right = za::max(across[0][y], across[1][y]);
        const int   x0    = static_cast<int>(za::ceil(left - 0.5f));
        const int   x1    = static_cast<int>(za::ceil(right - 0.5f));
        const float base  = at + gy * static_cast<float>(y);
        float*      row   = depth + y * bufferWidth;
#if defined(__clang__) && defined(__aarch64__)
    #pragma clang loop vectorize_width(4) interleave_count(1)
#endif
        for (int x = x0; x < x1; x++)
        {
            const float d = base + gx * static_cast<float>(x);
            row[x]        = row[x] > d ? row[x] : d;
        }
    }
}

void raster(int index) // (a job)
{
    Buffer& b     = state.buffers[static_cast<za::SizeT>(index)];
    float*  depth = state.depth.data() + static_cast<za::SizeT>(index) * bufferWidth * mostRows;
    for (int i = 0; i < bufferWidth * b.rows; i++)
    {
        depth[i] = 0.f;
    }
    glm::vec3 side[4]; // the picture's four sides, inwards, through the eye
    for (int k = 0; k < 2; k++)
    {
        const glm::vec3 r{b.m[k], b.m[4 + k], b.m[8 + k]}, w{b.m[3], b.m[7], b.m[11]};
        side[k * 2]     = glm::normalize(w + r);
        side[k * 2 + 1] = glm::normalize(w - r);
    }
    // The pixels that a square unit covers one unit away, in the picture's middle.
    const float focal = 0.25f * static_cast<float>(bufferWidth * b.rows) / (glm::length(b.x) * glm::length(b.y));
    if (b.version != state.round[0].version)
    {
        b.version = state.round[0].version;
        b.marked.resize((state.faces.size() + 63) / 64);
        for (auto& word : b.marked)
            word = 0;
        const auto mark = [&](za::SizeT index) { b.marked[index / 64] |= za::U64{1} << (index % 64); };
        for (za::SizeT leaf = 0; leaf + 1 < state.leafStart.size(); ++leaf)
        {
            if (b.seen[leaf >> 3] & (1 << (leaf & 7)))
                for (auto k = state.leafStart[leaf]; k < state.leafStart[leaf + 1]; ++k)
                    mark(static_cast<za::SizeT>(state.leafFaces[k]));
        }
        // A cut's pieces share their parent's leaves. A piece can itself be cut again.
        const za::SizeT original = state.faces.size() - state.parents.size();
        for (za::SizeT k = 0; k < state.parents.size(); ++k)
        {
            const auto parent = state.parents[k];
            if (b.marked[parent / 64] & (za::U64{1} << (parent % 64)))
                mark(original + k);
        }
        b.faces.clear();
        for (za::SizeT k = 0; k < b.marked.size(); ++k)
        {
            for (auto bits = b.marked[k]; bits; bits &= bits - 1)
            {
                const Face& f = state.faces[k * 64 + static_cast<za::SizeT>(ZA_CTZLL(bits))];
                if (f.corners)
                    b.faces.pushBack(f);
            }
        }
        const za::SizeT n = b.faces.size();
        b.lanes.resize(n * lanesEach);
        b.chosen.resize(n);
        for (za::SizeT i = 0; i < n; i++)
        {
            const Face& f = b.faces[i];
            const float
                of[lanesEach]{f.centre.x, f.centre.y, f.centre.z, f.normal.x, f.normal.y, f.normal.z, f.dist, f.radius, f.area};
            for (za::SizeT k = 0; k < lanesEach; k++)
            {
                b.lanes[k * n + i] = of[k];
            }
        }
    }
    // Which face the eye, cover enough of the picture and aren't beside it. (No branches: four or eight at a time.)
    const int    n      = static_cast<int>(b.faces.size());
    const float* lane   = b.lanes.data();
    int*         chosen = b.chosen.data();
#if defined(__clang__) && defined(__aarch64__)
    #pragma clang loop vectorize_width(4) interleave_count(1)
#endif
    for (int i = 0; i < n; i++)
    {
        const float x = lane[centreX * n + i] - b.eye.x, y = lane[centreY * n + i] - b.eye.y,
                    z      = lane[centreZ * n + i] - b.eye.z;
        const float front  = lane[normalX * n + i] * b.eye.x + lane[normalY * n + i] * b.eye.y +
                             lane[normalZ * n + i] * b.eye.z - lane[distance * n + i];
        const float r      = lane[radius * n + i];
        const float square = x * x + y * y + z * z;
        const float cover  = lane[area * n + i] * front * focal; // (times the distance cubed)
        const float s0 = side[0].x * x + side[0].y * y + side[0].z * z, s1 = side[1].x * x + side[1].y * y + side[1].z * z;
        const float s2 = side[2].x * x + side[2].y * y + side[2].z * z, s3 = side[3].x * x + side[3].y * y + side[3].z * z;
        const int large = (square <= r * r * 4.f) |
                          (cover * cover >= smallestCover * smallestCover * square * square * square);
        const int in    = (s0 >= -r) & (s1 >= -r) & (s2 >= -r) & (s3 >= -r);
        chosen[i]       = (front >= 0.5f) & large & in;
    }
    for (int i = 0; i < n; i++)
    {
        if (chosen[i])
        {
            const Face& f = b.faces[static_cast<za::SizeT>(i)];
            draw(b, depth, f, &state.corners[static_cast<za::SizeT>(f.first)]);
        }
    }
    float* furthest = state.furthest.data() + static_cast<za::SizeT>(index) * tilesPerBuffer;
    for (int y = 0; y < b.rows; y += tile)
    {
        const float* row = depth + y * bufferWidth;
        float        least[bufferWidth];
        for (int x = 0; x < bufferWidth; x++)
        {
            least[x] = row[x];
        }
        for (int k = 1; k < tile && y + k < b.rows; k++)
        {
            row += bufferWidth;
            for (int x = 0; x < bufferWidth; x++)
            {
                least[x] = least[x] < row[x] ? least[x] : row[x];
            }
        }
        for (int x = 0; x < bufferWidth; x += tile)
        {
            float f = least[x];
            for (int k = 1; k < tile; k++)
            {
                f = za::min(f, least[x + k]);
            }
            furthest[y / tile * (bufferWidth / tile) + x / tile] = f;
        }
    }
}

[[nodiscard]] bool hiddenIn(const Buffer& b, const float* depth, const float* furthest, const glm::vec3& lo, const glm::vec3& hi)
{
    float x0 = 1.e9f, x1 = -1.e9f, y0 = 1.e9f, y1 = -1.e9f, front = 1.e9f;
    for (int i = 0; i < 8; i++)
    {
        const glm::vec3 p{i & 1 ? hi.x : lo.x, i & 2 ? hi.y : lo.y, i & 4 ? hi.z : lo.z};
        const float     w = b.m[3] * p.x + b.m[7] * p.y + b.m[11] * p.z + b.m[15];
        if (w < nearest * 2.f)
        {
            return false;
        }
        const float x = (b.m[0] * p.x + b.m[4] * p.y + b.m[8] * p.z + b.m[12]) / w;
        const float y = (b.m[1] * p.x + b.m[5] * p.y + b.m[9] * p.z + b.m[13]) / w;
        x0            = za::min(x0, x);
        x1            = za::max(x1, x);
        y0            = za::min(y0, y);
        y1            = za::max(y1, y);
        front         = za::min(front, w);
    }
    const auto column = [](float x, int most)
    {
        return static_cast<int>(
            za::floor(za::clamp((x * 0.5f + 0.5f) * static_cast<float>(most), -2.f, static_cast<float>(most) + 2.f)));
    };
    const int left = za::max(column(x0, bufferWidth) - 1, 0), right = za::min(column(x1, bufferWidth) + 1, bufferWidth - 1);
    const int   top = za::max(column(y0, b.rows) - 1, 0), bottom = za::min(column(y1, b.rows) + 1, b.rows - 1);
    const float limit = 1.f / front;
    for (int ty = top / tile; ty <= bottom / tile; ty++)
    {
        for (int tx = left / tile; tx <= right / tile; tx++)
        {
            if (furthest[ty * (bufferWidth / tile) + tx] > limit)
            {
                continue;
            }
            for (int y = za::max(top, ty * tile); y <= za::min(bottom, ty * tile + tile - 1); y++)
            {
                for (int x = za::max(left, tx * tile); x <= za::min(right, tx * tile + tile - 1); x++)
                {
                    if (depth[y * bufferWidth + x] <= limit)
                    {
                        return false;
                    }
                }
            }
        }
    }
    return true;
}
} // namespace
} // namespace qvr::occlusion

namespace qvr::occlusion
{
namespace
{
// Whether the buffers begun are these views' eyes: they are theirs then.
[[nodiscard]] bool taken(const r_view_t* views, int count)
{
    int at = 0;
    for (int pass = 0; pass < 2; pass++)
    {
        at = 0;
        for (int i = 0; i < count; i++)
        {
            for (int e = 0; e < views[i].eyes; e++, at++)
            {
                Buffer& b = state.buffers[static_cast<za::SizeT>(za::min(at, mostBuffers - 1))];
                if (pass)
                {
                    b.kind = views[i].kind;
                    b.eye0 = views[i].eye;
                    b.seat = views[i].seat;
                    continue;
                }
                bool same = at < state.round[0].used;
                for (int k = 0; same && k < 16; k++)
                {
                    same = k % 4 == 2 || b.m[k] == views[i].viewproj[e][k]; // (not the depth's row: nothing reads it)
                }
                if (!same)
                {
                    return false;
                }
            }
        }
        if (at != state.round[0].used)
        {
            return false;
        }
    }
    return true;
}
} // namespace
} // namespace qvr::occlusion

extern "C" qboolean VR_OcclusionBegin(const qmodel_t* world, const r_view_t* views, int count, qboolean early)
{
    using namespace qvr::occlusion;
    bool eyes = false;
    for (int i = 0; i < count; i++)
    {
        eyes = eyes || views[i].kind == R_VIEW_EYE || views[i].kind == R_VIEW_FLAT;
    }
    if (state.round.empty())
    {
        state.round.resize(1);
        state.buffers.resize(mostBuffers);
    }
    Round& round = state.round[0];
    if (!eyes)
    {
        return false; // (a cube's faces, a gate's picture: a round of their own, maybe within another)
    }
    const bool decided = round.early && !early;
    round.early        = early;
    if (decided && (!round.used || taken(views, count)))
    {
        return round.used > 0;
    }
    if (round.used)
    {
        VR_OcclusionEnd(); // (an error left the last one, or the eyes begun with aren't the round's)
    }
    const bool worth = decided || round.models >= worthModels || round.triangles >= worthTriangles;
    const bool saved = round.hiddenModels >= savedModels || round.hiddenTriangles >= savedTriangles;
    round.models = round.triangles = round.hiddenModels = round.hiddenTriangles = 0;
    if (!world || !r_drawworld.value || r_showtris.value || r_perf_mask & 4194304) // (the bit: occlusion_check.py)
    {
        return false;
    }
    prepare(world); // (worth it or not: a map's first frame has time for it)
    if (round.tried && !saved && !decided)
    {
        round.rest = restRounds;
    }
    round.tried = false;
    if (!worth || round.rest > 0)
    {
        round.rest = za::max(round.rest - 1, 0);
        return false;
    }
    int wanted = 0;
    for (int i = 0; i < count; i++)
    {
        wanted += views[i].kind == R_VIEW_EYE || views[i].kind == R_VIEW_FLAT ? views[i].eyes : 0;
    }
    wanted = za::min(wanted, mostBuffers);
    state.depth.resize(static_cast<za::SizeT>(bufferWidth) * mostRows * static_cast<za::SizeT>(wanted));
    state.furthest.resize(tilesPerBuffer * static_cast<za::SizeT>(wanted));
    state.seen.resize(4096);
    for (int i = 0; i < count; i++)
    {
        const r_view_t& v = views[i];
        if ((v.kind != R_VIEW_EYE && v.kind != R_VIEW_FLAT) || round.used + v.eyes > wanted || v.width <= 0)
        {
            continue;
        }
        const mleaf_t* leaf = Mod_PointInLeaf(const_cast<float*>(v.origin[0]), const_cast<qmodel_t*>(world));
        if (leaf->contents == CONTENTS_SOLID)
        {
            continue;
        }
        for (int e = 0; e < v.eyes; e++)
        {
            const int   at = round.used++;
            Buffer&     b  = state.buffers[static_cast<za::SizeT>(at)];
            const auto* m  = v.viewproj[e];
            for (int k = 0; k < 16; k++)
            {
                b.m[k] = m[k];
            }
            leaf = e ? Mod_PointInLeaf(const_cast<float*>(v.origin[e]), const_cast<qmodel_t*>(world)) : leaf;
            if (b.leaf != leaf || b.seen.empty())
            {
                b.version       = 0;
                const byte* pvs = Mod_LeafPVS(const_cast<mleaf_t*>(leaf), const_cast<qmodel_t*>(world));
                b.leaf          = leaf;
                b.seen.resize(static_cast<za::SizeT>(world->numleafs + 7) / 8);
                for (za::SizeT k = 0; k < b.seen.size(); k++)
                {
                    b.seen[k] = pvs[k];
                }
            }
            b.rows = za::clamp(bufferWidth * v.height / v.width, 64, mostRows);
            const glm::vec3 x{m[0], m[4], m[8]}, y{m[1], m[5], m[9]}, w{m[3], m[7], m[11]};
            const float     whole = 1.f / glm::dot(x, glm::cross(y, w));
            b.x                   = glm::cross(y, w) * whole;
            b.y                   = glm::cross(w, x) * whole;
            b.w                   = glm::cross(x, y) * whole;
            b.eye                 = -(b.x * m[12] + b.y * m[13] + b.w * m[15]);
            b.kind                = v.kind;
            b.eye0                = v.eye;
            b.seat                = v.seat;
            b.job                 = qvr::jobs::async([at] { raster(at); });
        }
    }
    round.tried = round.used > 0;
    return round.tried;
}

extern "C" void VR_OcclusionEnd(void)
{
    using namespace qvr::occlusion;
    for (Buffer& b : state.buffers)
    {
        if (b.job.valid())
        {
            b.job.get();
        }
        b.kind = -1;
    }
    state.round[0].used = 0;
}

namespace qvr::occlusion
{
namespace
{
struct Answer
{
    bool hidden, reject; // now; and for longer than the grace period
};
// The box against the buffers of the view's eyes.
Answer ask(const r_view_t* view, const void* key, const float* mins, const float* maxs)
{
    if (!view || (view->kind != R_VIEW_EYE && view->kind != R_VIEW_FLAT) || state.round.empty())
    {
        return {false, false};
    }
    const Round&    round  = state.round[0];
    const glm::vec3 lo     = glm::vec3{mins[0], mins[1], mins[2]} - boxMargin,
                    hi     = glm::vec3{maxs[0], maxs[1], maxs[2]} + boxMargin;
    int             asked  = 0;
    bool            hidden = true;
    for (int i = 0; hidden && i < round.used; i++)
    {
        Buffer& b = state.buffers[static_cast<za::SizeT>(i)];
        if (b.kind != view->kind || b.eye0 != view->eye || b.seat != view->seat)
        {
            continue;
        }
        if (b.job.valid())
        {
            b.job.get();
        }
        asked++;
        hidden = hiddenIn(b,
                          state.depth.data() + static_cast<za::SizeT>(i) * bufferWidth * mostRows,
                          state.furthest.data() + static_cast<za::SizeT>(i) * tilesPerBuffer,
                          lo,
                          hi);
    }
    if (!asked)
    {
        return {false, false};
    }
    const auto address = reinterpret_cast<za::SizeT>(key);
    const auto hash    = (address >> 4 ^ address >> 16);
    // Four ways in the original space. A colliding entity must not restart another model's grace period
    // every frame. Keep the last use separate from the last visible frame.
    Seen* const ways = &state.seen[(hash & (state.seen.size() / 4 - 1)) * 4];
    Seen*       slot = ways;
    for (int i = 0; i < 4; ++i)
    {
        if (ways[i].key == key || !ways[i].key)
        {
            slot = &ways[i];
            break;
        }
        if (ways[i].used < slot->used)
        {
            slot = &ways[i];
        }
    }
    const bool reject = hidden && slot->key == key &&
                        (r_framecount - slot->frame > keepFrames || r_framecount < slot->frame);
    if (!hidden || slot->key != key)
    {
        slot->key   = key;
        slot->frame = r_framecount;
    }
    slot->used = r_framecount;
    return {hidden, reject};
}

void count(bool hidden, int triangles)
{
    Round& round = state.round[0];
    round.models++;
    round.triangles += triangles;
    round.hiddenModels += hidden;
    round.hiddenTriangles += hidden ? triangles : 0;
}
} // namespace
} // namespace qvr::occlusion

extern "C" qboolean VR_Occluded(const r_view_t* view, const void* key, const float* mins, const float* maxs, int triangles)
{
    using namespace qvr::occlusion;
    if (!view || (view->kind != R_VIEW_EYE && view->kind != R_VIEW_FLAT) || state.round.empty())
    {
        return false;
    }
    const Answer a = ask(view, key, mins, maxs);
    count(a.hidden, triangles);
    return a.reject;
}

extern "C" qboolean VR_OccludedAhead(const r_view_t* view, const void* key, const float* mins, const float* maxs, int triangles)
{
    using namespace qvr::occlusion;
    const Answer a = ask(view, static_cast<const byte*>(key) + 16, mins, maxs); // (inside the model: no other's key)
    if (a.reject)
    {
        count(true, triangles);
    }
    return a.reject;
}
