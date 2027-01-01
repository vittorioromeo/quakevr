// Deterministic cutting tools. The server sends these exact planes with the existing cut record.
// Texture axes come from the struck face, independent of the client's textures, lighting or view.
#include "vr_blastcarve.hpp"
#include "strl_fn.h"
#include "vr_geom.hpp"
#include "vr_geomod.hpp"
#include "vr_random.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/mat3x3.hpp>

namespace qvr::blastcarve
{
namespace
{
constexpr double squash       = 0.8;
constexpr int    sphereFacets = 18;
// FNV-1a over a few numbers: the crater's seed.
[[nodiscard]] za::U32 hashInts(const int* v, int n)
{
    za::U32 h = 2166136261u;
    for (int i = 0; i < n; ++i)
    {
        za::U32 x = static_cast<za::U32>(v[i]);
        for (int b = 0; b < 4; ++b)
        {
            h ^= (x >> (b * 8)) & 0xffu;
            h *= 16777619u;
        }
    }
    return h ? h : 1u;
}

[[nodiscard]] double draw(za::U32& s, double lo, double hi)
{
    return static_cast<double>(vrand::xorshiftRange(s, static_cast<float>(lo), static_cast<float>(hi)));
}

// A turn from three seeded angles (Euler, any: it only scatters the facets' directions).
[[nodiscard]] glm::dmat3 randomTurn(za::U32& s)
{
    const double a = draw(s, 0.0, 6.2831853), b = draw(s, 0.0, 6.2831853), c = draw(s, 0.0, 6.2831853);
    double       ca = 0.0, sa = 0.0, cb = 0.0, sb = 0.0, cc = 0.0, sc = 0.0; // (portable: the same crater everywhere)
    geom::portableSinCos(a, sa, ca);
    geom::portableSinCos(b, sb, cb);
    geom::portableSinCos(c, sc, cc);
    const glm::dmat3 rz{ca, sa, 0.0, -sa, ca, 0.0, 0.0, 0.0, 1.0};
    const glm::dmat3 ry{cb, 0.0, -sb, 0.0, 1.0, 0.0, sb, 0.0, cb};
    const glm::dmat3 rx{1.0, 0.0, 0.0, 0.0, cc, sc, 0.0, -sc, cc};
    return rz * ry * rx;
}

// The sphere that holds a plan's polyhedron (what the carve reaches, the promoted box): its corners' farthest.
void holdFacets(Plan& p, bool shaped = false)
{
    brushes::Brush poly;
    for (const deform::FacetPlane& f : p.facets)
    {
        brushes::Face face;
        face.normal = f.n;
        face.dist   = f.d;
        poly.faces.pushBack(face);
    }
    // A long split's enclosing sphere can promote rooms on either side. Use the actual
    // corners we already visit. Keep the original bounds for ordinary blasts and drills.
    const bool segment = p.shape.kind != deform::ShapeKind::Sphere;
    p.lo = p.hi        = segment ? p.shape.a : p.centre;
    const auto   spine = p.shape.b - p.shape.a;
    const double len2  = glm::dot(spine, spine);
    double       far   = p.radius;
    brushes::forEachPolygon(poly,
                            [&](int, const glm::dvec3* pts, int cnt)
    {
        for (int i = 0; i < cnt; ++i)
        {
            p.lo         = glm::min(p.lo, pts[i]);
            p.hi         = glm::max(p.hi, pts[i]);
            glm::dvec3 d = pts[i] - (segment ? p.shape.a : p.centre);
            if (segment && len2 > 1e-8)
                d -= spine * za::clamp(glm::dot(spine, d) / len2, 0.0, 1.0);
            far = za::max(far, glm::length(d));
        }
    });
    if (!segment)
        p.shape.a = p.shape.b = p.centre;
    p.shape.radius = far + 0.5;
    if (!shaped || p.lo == p.hi)
        deform::shapeBounds(p.shape, p.lo, p.hi);
}


Plan start(const glm::dvec3& hit, const glm::dvec3& normal, double radius, const brushes::Face& face)
{
    Plan p;
    q_strlcpy(p.texture, face.texture, sizeof(p.texture));
    p.normal = glm::length(normal) > 1e-6 ? glm::normalize(normal) : glm::dvec3{0.0, 0.0, 1.0};
    p.radius = radius;
    p.centre = hit + p.normal * (radius * standOff);
    // The seed: the place (quarter units), the surface's way, the size -- nothing else, so the same blast is the
    // same crater.
    const int key[7] = {static_cast<int>(glm::floor(hit.x * 4.0 + 0.5)),
                        static_cast<int>(glm::floor(hit.y * 4.0 + 0.5)),
                        static_cast<int>(glm::floor(hit.z * 4.0 + 0.5)),
                        static_cast<int>(glm::floor(p.normal.x * 64.0 + 0.5)),
                        static_cast<int>(glm::floor(p.normal.y * 64.0 + 0.5)),
                        static_cast<int>(glm::floor(p.normal.z * 64.0 + 0.5)),
                        static_cast<int>(glm::floor(radius * 4.0 + 0.5))};
    p.seed           = hashInts(key, 7);
    return p;
}

// A basis in the face. Keep the signs of both texture coordinates, even on a mirrored wall.
struct Frame
{
    glm::dvec3 u{}, v{};

    Frame(const glm::dvec3& n, const brushes::Face& face)
    {
        u = face.uAxis - n * glm::dot(n, face.uAxis);
        if (glm::length(u) < 1e-5)
            u = glm::cross(n, glm::abs(n.z) > 0.9 ? glm::dvec3{0, 1, 0} : glm::dvec3{0, 0, 1});
        u = glm::normalize(u);
        v = glm::cross(n, u);
        if (glm::dot(v, face.vAxis) < 0.0)
            v = -v;
    }
};

void cap(Plan& p, const glm::dvec3& n, const glm::dvec3& origin, double dist)
{
    p.facets.pushBack(deform::FacetPlane{n, glm::dot(n, origin) + dist});
}

// Snap to the texture grid, then inset the two outer courses in opposite directions by half a brick.
void brick(Plan& p, const glm::dvec3& hit, double depth, double roughness, const brushes::Face& face)
{
    const Frame  frame{p.normal, face};
    const double r = p.radius;
    p.shape.kind   = deform::ShapeKind::Courses;
    p.shape.a      = hit;
    p.shape.b      = hit - p.normal * depth;
    p.facets.reserve(12);
    cap(p, p.normal, hit, 1.0);
    cap(p, -p.normal, hit, depth);
    // Chip the four exposed ends independently, keeping the course joints shared.
    auto       seed = p.seed;
    const auto snap = [&](const glm::dvec3& axis, double extent, double scale, double offset, double spacing)
    {
        const double phase = glm::dot(hit, axis) + offset * scale;
        return glm::floor((phase + extent) / spacing + 0.5) * spacing - phase + draw(seed, -0.22, 0.22) * spacing * roughness;
    };
    const double w      = za::clamp(16.0 * glm::abs(face.scaleU), 1.0, r * 0.48);
    const double h      = za::clamp(16.0 * glm::abs(face.scaleV), 1.0, r * 0.48);
    const double left   = -snap(frame.u, -r * 1.13, face.scaleU, face.uOffset, w);
    const double right  = snap(frame.u, r * 1.13, face.scaleU, face.uOffset, w);
    const double bottom = -snap(frame.v, -r * 0.90, face.scaleV, face.vOffset, h);
    const double top    = snap(frame.v, r * 0.90, face.scaleV, face.vOffset, h);
    // The impact spalls a wider patch of facing bricks than it dislodges at the back.
    // Taper the courses together. The edges still meet at every depth.
    const double slope = 0.38 / depth;
    const auto   side  = [&](const glm::dvec3& axis, double extent)
    {
        const auto   n   = axis - p.normal * (extent * slope);
        const double len = glm::length(n);
        cap(p, n / len, hit, extent / len);
    };
    side(-frame.u, left);
    side(frame.u, right);
    side(-frame.v, bottom);
    side(frame.v, top);
    for (int i = 0; i < 2; ++i)
    {
        const bool shift = (p.seed & 1u) == static_cast<unsigned>(i);
        side(i ? frame.v : -frame.v, (i ? top : bottom) - h);
        side(-frame.u, za::max(0.25 * r, left - (shift ? w : 2.0 * w)));
        side(frame.u, za::max(0.25 * r, right - (shift ? 2.0 * w : w)));
    }
    const double u = za::max(left, right), v = za::max(bottom, top);
    // The front cap extends a unit out of the wall. Include the taper over that unit
    // when nearby trim or an earlier, irregular opening protrudes in front of the hit.
    const double extent2 = za::max(u * u + (v - h) * (v - h), (u - w) * (u - w) + v * v);
    p.shape.radius       = glm::sqrt(1.0 + extent2 * (1.0 + slope) * (1.0 + slope)) + 0.5;
    const auto span      = (glm::abs(frame.u) * u + glm::abs(frame.v) * v) * (1.0 + slope);
    p.lo                 = glm::min(hit + p.normal, p.shape.b) - span;
    p.hi                 = glm::max(hit + p.normal, p.shape.b) + span;
}

// Shear a tapered polygon along the shot. At distance t its section parallel to the wall has
// radius r - slope*t. Caps parallel to the wall leave no ledge across an oblique exit.
void taper(Plan&                p,
           const glm::dvec3&    hit,
           const glm::dvec3&    dir,
           double               depth,
           double               end,
           double               roughness,
           Material             m,
           const brushes::Face& face)
{
    const Frame  frame{p.normal, face};
    const auto   axis     = glm::dot(dir, p.normal) < -0.3 ? glm::normalize(dir) : -p.normal;
    const double into     = glm::dot(axis, p.normal);
    const double stretch  = m == Material::Wood    ? 1.0 + 0.65 * roughness
                            : m == Material::Metal ? 1.0 + 0.24 * roughness
                                                   : 1.0;
    const int    sides    = m == Material::Dirt ? 12 : m == Material::Rock || m == Material::Metal ? 6 : 8;
    const double jitter   = (m == Material::Dirt ? 0.04 : m == Material::Glass ? 0.32 : 0.19) * roughness;
    const bool   vertical = m == Material::Metal || (m == Material::Wood && geomod::verticalGrain(face.texture));
    p.shape.kind          = deform::ShapeKind::Taper;
    p.shape.a             = hit;
    p.shape.b             = hit + axis * depth;
    const bool glass      = m == Material::Glass;
    const bool split      = (m == Material::Wood || glass) && p.radius >= 6.0 && roughness > 0.0;
    p.facets.reserve(sides + (split ? 6 : 2));
    cap(p, p.normal, hit, za::min(1.0, depth * -into * 0.2));
    cap(p, -p.normal, p.shape.b, 0.0);
    za::U32      s     = p.seed;
    const double angle = m == Material::Wood    ? 0.0
                         : m == Material::Metal ? roughness * draw(s, -0.5, 0.5)
                                                : draw(s, 0.0, 3.141592653589793);
    const auto   plane = [&](const glm::dvec3& side, double radius)
    {
        const double slope = radius * (1.0 - end) / depth;
        const auto   n     = side + p.normal * ((slope - glm::dot(side, axis)) / into);
        const double len   = glm::length(n);
        cap(p, n / len, hit, radius / len);
    };
    const auto grain  = vertical ? frame.v : frame.u;
    const auto across = vertical ? frame.u : frame.v;
    for (int i = 0; i < sides; ++i)
    {
        double sn{}, cs{};
        // Vary the directions as well as the distances. Evenly spaced flats on a
        // shattered pane or torn sheet look machined, especially at arm's length.
        const double turn = m == Material::Glass || m == Material::Metal ? roughness * draw(s, -0.31, 0.31) : 0.;
        geom::portableSinCos(angle + 6.283185307179586 * (i + 0.5 + turn) / sides, sn, cs);
        plane(grain * (cs / stretch) + across * (sn * stretch), p.radius * draw(s, 1.0 - jitter, 1.0 + jitter));
    }
    holdFacets(p, true);
    if (split)
    {
        // Leave one sliver attached at each end. The same shear and scale as the outer
        // polygon keep them connected through the depth of an oblique shot.
        p.shape.kind      = deform::ShapeKind::Splinters;
        const double lean = (s & 1u) ? 1.0 : -1.0;
        // Splinters follow the board. A pane breaks in two unrelated directions,
        // with broader shards still attached to its rim.
        auto along = grain, side = across;
        for (double sign : {-1.0, 1.0})
        {
            // A full chop leaves clearance for a body between the short broken ends.
            const bool wide = end >= 1.0 && p.radius >= 24.0;
            if (glass)
            {
                double sn{}, cs{};
                geom::portableSinCos(angle + draw(s, -0.68, 0.68), sn, cs);
                along = grain * cs + across * sn;
                side  = across * cs - grain * sn;
            }
            const double length = p.radius * stretch *
                                  (wide    ? draw(s, 0.73, 0.84)
                                   : glass ? draw(s, 0.45, 0.78)
                                           : draw(s, 0.57, 0.75));
            const double offset = p.radius / stretch * draw(s, 0.13, 0.33);
            const auto   tip    = sign * (along * length + side * (lean * offset));
            for (double edge : {-1.0, 1.0})
            {
                const auto n = along * sign + side * (edge * (glass ? draw(s, 1.5, 3.0) : draw(s, 4.0, 6.5)));
                plane(n, glm::dot(tip, n));
            }
        }
    }
}
} // namespace

Plan chip(const glm::dvec3&    hit,
          const glm::dvec3&    normal,
          const glm::dvec3&    direction,
          double               radius,
          double               depth,
          bool                 through,
          double               roughness,
          Material             material,
          const brushes::Face& face)
{
    Plan p    = start(hit, normal, radius, face);
    p.centre  = hit;
    roughness = za::clamp(roughness, 0.0, 1.0);
    if (!roughness)
        material = Material::Unknown;
    if (material == Material::Brick && !through && radius >= 8.0 && glm::dot(direction, p.normal) < -0.99)
    {
        brick(p, hit, depth, roughness, face);
    }
    else
    {
        const bool chopped = material == Material::Wood && radius >= 24.0;
        taper(p, hit, direction, depth, through ? (chopped ? 1.0 : 1.52) : 0.48, roughness, material, face);
    }
    return p;
}

Plan plan(const glm::dvec3&    hit,
          const glm::dvec3&    normal,
          double               radius,
          double               roughness,
          Material             material,
          const brushes::Face& face)
{
    Plan    p = start(hit, normal, radius, face);
    za::U32 s = p.seed;
    roughness = za::clamp(roughness, 0.0, 1.0);
    // A vertical course or a torn plate leaves a sheer lip on a floor. A walkable
    // surface needs the sloping crater that the player and monster hulls can climb.
    if (roughness == 0.0 || p.normal.z >= 0.7)
        material = Material::Unknown;
    if (material == Material::Brick && radius >= 8.0)
    {
        brick(p, hit, radius * 0.68, roughness, face);
        return p;
    }
    if (material == Material::Wood || material == Material::Glass)
    {
        const double end = material == Material::Glass ? 0.93 : 0.50;
        taper(p, hit, -p.normal, radius * (squash - standOff), end, roughness, material, face);
        return p;
    }
    // Facets: a Fibonacci sphere's directions (any count, evenly spread), fewer for small blasts, turned at random.
    int        n = za::clamp(static_cast<int>(6.0 + radius * 0.25 + 0.5), 12, 24);
    glm::dvec3 seam{};
    if (material == Material::Metal)
    {
        // Plates part in a jagged tear along the panel. Keep the angular base of an explosive
        // crater so a second blast in it can still find the sloping walls.
        seam = Frame{p.normal, face}.u;
        n    = 12;
        roughness *= 0.80;
    }
    else if (material == Material::Rock)
    {
        n         = za::max(10, n - 4); // broad split faces
        roughness = za::min(1.0, roughness * 1.3);
    }
    else if (material == Material::Dirt)
    {
        n = za::min(24, n + 2);
        roughness *= 0.16;
    }
    // Stone and unmapped masonry keep the original angular crater.
    p.facets.reserve(n);
    const glm::dmat3 turn = randomTurn(s);
    const double     gold = 2.39996322972865332; // the golden angle
    for (int i = 0; i < n; ++i)
    {
        const double z  = 1.0 - 2.0 * (i + 0.5) / n;
        const double r  = glm::sqrt(za::max(0.0, 1.0 - z * z));
        double       sg = 0.0, cg = 0.0;
        geom::portableSinCos(gold * i, sg, cg);
        const glm::dvec3 d = turn * glm::dvec3{r * cg, r * sg, z};
        // The plane tangent to the ellipsoid (the sphere squashed along the normal): its support along d.
        const double k  = glm::dot(d, p.normal);
        const double sp = glm::sqrt(za::max(1e-9, 1.0 + (squash * squash - 1.0) * k * k));
        // Pushed in and out: rock broken off, a few facets cut deeper (a chunk gone).
        double jitter = draw(s, -0.22, 0.12);
        if (draw(s, 0.0, 1.0) < 0.2)
        {
            jitter -= 0.2;
        }
        deform::FacetPlane f;
        f.n                = d;
        const double metal = material == Material::Metal ? 1.0 - 0.32 * roughness * glm::abs(glm::dot(d, seam)) : 1.0;
        f.d                = glm::dot(d, p.centre) + radius * sp * metal * (1.0 + roughness * jitter);
        p.facets.pushBack(f);
    }
    holdFacets(p, material != Material::Unknown && material != Material::Stone);
    return p;
}


Plan sphere(const glm::dvec3& centre, const glm::dvec3& normal, double radius)
{
    Plan p;
    p.normal = glm::length(normal) > 1e-6 ? glm::normalize(normal) : glm::dvec3{0.0, 0.0, 1.0};
    p.radius = radius;
    p.centre = centre;
    // The seed: the place (quarter units) and the size; its facets an even Fibonacci sphere's, turned by it.
    const int key[4]      = {static_cast<int>(glm::floor(centre.x * 4.0 + 0.5)),
                             static_cast<int>(glm::floor(centre.y * 4.0 + 0.5)),
                             static_cast<int>(glm::floor(centre.z * 4.0 + 0.5)),
                             static_cast<int>(glm::floor(radius * 4.0 + 0.5))};
    p.seed                = hashInts(key, 4);
    za::U32          s    = p.seed;
    const glm::dmat3 turn = randomTurn(s);
    const double     gold = 2.39996322972865332; // the golden angle
    for (int i = 0; i < sphereFacets; ++i)
    {
        const double z  = 1.0 - 2.0 * (i + 0.5) / sphereFacets;
        const double r  = glm::sqrt(za::max(0.0, 1.0 - z * z));
        double       sg = 0.0, cg = 0.0;
        geom::portableSinCos(gold * i, sg, cg);
        deform::FacetPlane f;
        f.n = turn * glm::dvec3{r * cg, r * sg, z};
        f.d = glm::dot(f.n, centre) + radius;
        p.facets.pushBack(f);
    }
    holdFacets(p);
    return p;
}
} // namespace qvr::blastcarve
