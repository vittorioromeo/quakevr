// vr_treesway.cpp -- the boughs of the map's trees sway in its wind (vr_treesway.hpp).

#include "vr_treesway.hpp"

#include "q_stdinc.h"
#include "q_types.h"
#include "q_defs.h"
#include "bspfile.h"
#include "client.h"
#include "common.h"
#include "gl_model.h"
#include "sys.h"

#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"

#include <glm/geometric.hpp>
#include <glm/vec3.hpp>

#include "vr_api_render.h"
#include "vr_client_scene.hpp"
#include "vr_geom.hpp"
#include "vr_trace_client.hpp"

namespace qvr::treesway
{
namespace
{

constexpr const char* leafy[]      = {"bough", "twig", "branch", "leaf", "leaves", "fern", "foliage"};
constexpr float       TALL         = 260.f; // units over the ground: a bough up here swings freely,
constexpr float       LOW_SHARE    = 0.4f;  // ... one at the ground this much of it
constexpr float       GROUND_REACH = 600.f;
constexpr float       MOST_SWING   = 0.999f; // (under 1: the vertex's number is the bough's plus its swing)

struct State
{
    za::Vector<Bough> boughs;
    za::Vector<int>   byPlacement; // by texture placement (texinfo): its bough, -1 none
    const qmodel_t*   model{nullptr};
    int               firstFace{0};
    Stats             stats;
};
mem::ClientScene<State> scene{"trees' boughs"}; // the map's trees
[[nodiscard]] State&    state()
{
    return scene.get();
}

[[nodiscard]] bool isLeafy(const texture_t* t)
{
    if (!t || t->name[0] != '{')
    {
        return false;
    }
    for (const char* word : leafy)
    {
        if (q_strcasestr(t->name, word))
        {
            return true;
        }
    }
    return false;
}

[[nodiscard]] bool sways(const qmodel_t& m, const msurface_t& f)
{
    return (f.flags & SURF_DRAWFENCE) && isLeafy(m.textures[f.texinfo->texnum]);
}

[[nodiscard]] glm::vec3 vertexOf(const qmodel_t& m, const msurface_t& f, const int k)
{
    const int e = m.surfedges[f.firstedge + k];
    return geom::vec(m.vertexes[e > 0 ? m.edges[e].v[0] : m.edges[-e].v[1]].position);
}

} // namespace

const Stats& stats()
{
    return state().stats;
}

za::Span<const Bough> boughs()
{
    const za::Vector<Bough>& all = state().boughs;
    return za::Span<const Bough>{all.data(), all.size()};
}

int boughOf(const qmodel_s& m, const int face)
{
    if (&m != state().model || face < state().firstFace || state().boughs.empty())
    {
        return -1;
    }
    const msurface_t& f = m.surfaces[face];
    return sways(m, f) ? state().byPlacement[static_cast<za::SizeT>(f.texinfo - m.texinfo)] : -1;
}

int firstFace()
{
    return state().firstFace;
}

} // namespace qvr::treesway

extern "C" void VR_TreeSwayPrepare(void)
{
    using namespace qvr::treesway;
    const double t0         = Sys_DoubleTime();
    state()                 = State{};
    const qmodel_t* const m = cl.worldmodel;
    if (!m || m->numsubmodels < 2)
    {
        return;
    }
    state().model = m;
    state().firstFace = m->submodels[0].firstface + m->submodels[0].numfaces; // (the world's own are culled by their planes)
    for (int i = state().firstFace; i < m->numsurfaces; ++i)
    {
        const msurface_t& f = m->surfaces[i];
        if (!sways(*m, f))
        {
            continue;
        }
        if (state().byPlacement.empty())
        {
            state().byPlacement.resize(static_cast<za::SizeT>(m->numtexinfo), -1);
        }
        int& number = state().byPlacement[static_cast<za::SizeT>(f.texinfo - m->texinfo)];
        if (number < 0)
        {
            number = static_cast<int>(state().boughs.size());
            state().boughs.pushBack(Bough{});
        }
        Bough&          b = state().boughs[static_cast<za::SizeT>(number)];
        const glm::vec3 v = qvr::geom::vec(f.texinfo->vecs[1]);
        ++state().stats.faces;
        for (int k = 0; k < f.numedges; ++k)
        {
            const glm::vec3 p = vertexOf(*m, f, k);
            const float     t = glm::dot(p, v);
            if (t > b.foot || (t == b.foot && p.z > b.root.z))
            {
                b.foot = t;
                b.root = p;
            }
            if (t < b.head)
            {
                b.head = t;
                b.tip  = p;
            }
        }
    }
    for (Bough& b : state().boughs)
    {
        const float down = GROUND_REACH * qvr::worldtrace::line(b.tip, b.tip - glm::vec3{0.f, 0.f, GROUND_REACH});
        b.swing          = LOW_SHARE + (1.f - LOW_SHARE) * za::clamp(down / TALL, 0.f, 1.f);
    }
    state().stats.boughs = static_cast<int>(state().boughs.size());
    state().stats.ms     = static_cast<float>((Sys_DoubleTime() - t0) * 1000.0);
}

extern "C" void VR_TreeSwayVertex(const qmodel_t* m, const int face, float* pin, float centre[3])
{
    using namespace qvr::treesway;
    const int number = boughOf(*m, face);
    if (number >= 0)
    {
        const Bough& b = state().boughs[static_cast<za::SizeT>(number)];
        *pin           = -(static_cast<float>(za::min(number, MOST_BOUGHS - 1)) + za::min(b.swing, MOST_SWING));
        qvr::geom::store(b.root, centre);
    }
}

extern "C" int VR_TreeSwayOn(void)
{
#ifdef __ANDROID__
    return VR_TreeBoughsLive(); // (no sway there: vr_treesway.hpp)
#else
    return qvr::treesway::state().stats.boughs > 0;
#endif
}
