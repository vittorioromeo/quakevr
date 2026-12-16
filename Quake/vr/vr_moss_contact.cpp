#include "vr_moss_geometry.hpp"
#include "vr_surface_material.hpp"
#include "vr_vegetation_query.hpp"
#include "vr_grasssurf.hpp"
#include "vr_physsound.hpp"
#include "vr_shared_world.hpp"
#include "q_types.h"
#include "common.h"
#include "gl_model.h"
#include "Zancle/Math/Clamp.hpp"
#include <glm/geometric.hpp>
namespace qvr::ambmoss
{
namespace
{
seat::SharedWorld<Face, seat::Replication::Authoritative> serverFace{"moss probe"};
struct Query
{
    glm::vec3 at, source;
    float     radius;
    bool      found{};
};
bool contactClump(void* context, const Clump& cluster)
{
    auto& q = *static_cast<Query*>(context);
    for (int i = 0; i < cluster.count; ++i)
    {
        const auto& strand     = cluster.strands[i];
        const auto  nearStrand = [&](glm::vec3 p, float radius)
        {
            glm::vec3 d = p - strand.root;
            d.z -= za::clamp(d.z, -strand.length, 0.f);
            return glm::dot(d, d) <= radius * radius;
        };
        if (nearStrand(q.at, 6.f) && nearStrand(q.source, q.radius))
        {
            q.found = true;
            return true;
        }
    }
    return false;
}
} // namespace

// Server only. Reuse the two scratch arrays, never stream chunks or sample renderer colours.
// Test the overhead face only, bounding work even on abnormally large custom maps.
bool serverContact(qmodel_t* world, const char* mapName, const glm::vec3& at, const glm::vec3& source, float radius)
{
    const auto* s = physsound::surfaceOnSegment(world, at, at + glm::vec3{0.f, 0.f, 256.f});
    if (!s || !s->plane || s->numedges > 64 ||
        (s->flags & (SURF_DRAWSKY | SURF_DRAWTURB | SURF_DRAWTILED | SURF_DRAWBACKGROUND)))
        return false;
    const glm::vec3 n  = grass::surf::outwardNormal(s);
    const auto*     tx = grass::surf::texture(world, s);
    if (n.z > MIN_DOWN || !tx || tx->type == TEXTYPE_SKY || TEXTYPE_ISLIQUID(tx->type) || tx->type == TEXTYPE_CUTOUT)
        return false;
    const auto tk = resolveKind(tx);
    if (!tk.grows)
        return false;
    Face&   f = serverFace.get();
    za::U32 planeKey;
    if (!seedFace(f, world, s, tx, static_cast<int>(s - world->surfaces), n, static_cast<za::U32>(debris::hashString(mapName)), planeKey))
        return false;
    const za::SizeT count = f.poly.size();
    f.lip.resize(count);
    for (za::SizeT e = 0; e < count; ++e)
    {
        const glm::vec3 a = f.poly[e], b = f.poly[(e + 1) % count];
        const glm::vec3 out = -glm::cross(n, b - a) * f.wind;
        f.lip[e]            = 0.f;
        if (glm::length(out) < 1e-4f || glm::length(b - a) < 2.f)
            continue;
        const glm::vec3 past  = (a + b) * 0.5f + glm::normalize(out) * 2.f;
        const auto*     other = physsound::surfaceOnSegment(world, past + n, past - n);
        if (other && other->plane == s->plane)
            continue;
        f.lip[e] = contentsAt(past + n * 1.5f, world) == CONTENTS_EMPTY ? 1.f : 0.5f;
    }
    // Server growth follows the medium preset independent of local rendering,
    // including the host's streaming budgets and density overrides.
    constexpr Shape
        placement{.level = 1, .density = 1.f, .length = 1.f, .spacing = 14.f, .edge = 28.f, .inner = 0.05f, .roots = 1.f};
    Query    query{at, source, radius};
    FacePart part;
    part.jTo = 512;
    grow({world, f, tk, placement}, {}, part, &at, &query, contactClump);
    return query.found;
}
} // namespace qvr::ambmoss
