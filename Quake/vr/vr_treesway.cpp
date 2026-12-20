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

struct Bough
{
    glm::vec3 root{0.f}, tip{0.f};
    float     foot{-1e30f}, head{1e30f}; // the picture's, as far as the faces reach
    float     swing{1.f};
    bool      used{false};
};

struct State
{
    za::Vector<Bough> boughs; // by texture placement (texinfo)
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

} // namespace qvr::treesway

extern "C" void VR_TreeSwayPrepare(void)
{
    using namespace qvr::treesway;
    const double t0 = Sys_DoubleTime();
    state()         = State{};
#ifdef __ANDROID__
    const qmodel_t* const m = nullptr; // (their cost: vr_treesway.hpp)
#else
    const qmodel_t* const m = cl.worldmodel;
#endif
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
        if (state().boughs.empty())
        {
            state().boughs.resize(static_cast<za::SizeT>(m->numtexinfo));
        }
        Bough&          b = state().boughs[static_cast<za::SizeT>(f.texinfo - m->texinfo)];
        const glm::vec3 v{f.texinfo->vecs[1][0], f.texinfo->vecs[1][1], f.texinfo->vecs[1][2]};
        state().stats.boughs += b.used ? 0 : 1;
        ++state().stats.faces;
        b.used = true;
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
        if (b.used)
        {
            const float down = GROUND_REACH * qvr::worldtrace::line(b.tip, b.tip - glm::vec3{0.f, 0.f, GROUND_REACH});
            b.swing          = LOW_SHARE + (1.f - LOW_SHARE) * za::clamp(down / TALL, 0.f, 1.f);
        }
    }
    state().stats.ms = static_cast<float>((Sys_DoubleTime() - t0) * 1000.0);
}

extern "C" void VR_TreeSwayVertex(const qmodel_t* m, const int face, float* pin, float centre[3])
{
    using namespace qvr::treesway;
    if (m != state().model || face < state().firstFace || state().boughs.empty())
    {
        return;
    }
    const msurface_t& f = m->surfaces[face];
    const Bough&      b = state().boughs[static_cast<za::SizeT>(f.texinfo - m->texinfo)];
    if (b.used && sways(*m, f))
    {
        *pin = -b.swing;
        qvr::geom::store(b.root, centre);
    }
}

extern "C" int VR_TreeSwayOn(void)
{
    return qvr::treesway::state().stats.boughs > 0;
}
