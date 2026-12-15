#pragma once
#include "vr_geomod_water.hpp"
#include "vr_brushes_internal.hpp"
#include "bspfile.h"
#include "render.h"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Vocabulary/UniquePtr.hpp"
namespace qvr::geomodwater
{
using brushes::detail::Winding;
constexpr double riseSeconds = 0.8;
// A liquid met: its kind, surface height and look (one a kind and height: two pools at one height share it).
struct Source
{
    int        contents = CONTENTS_WATER;
    double     level    = 0.0;
    texture_t* tex      = nullptr;
    float      vecs[2][4]{};
};

// The flood's part a working out added: it rises from zStart (its lowest cell's bottom) to the level.
struct Rise
{
    double     t0 = 0.0, zStart = 0.0, level = 0.0;
    glm::dvec3 breach{0.0}; // its cells' middle that met the liquid, at the surface
    int        source  = 0;
    bool       settled = false;
    double     fxNext  = 0.0;
    int        fxCount = 0;
};

// A surface's model: the polygons of one rise, both ways up, in one runtime brush slot.
struct FloodModel
{
    brushes::detail::Built built;
    qmodel_t               mod{};
    entity_t               ent{};
    int                    slot = -1;
    int                    rise = 0;
    za::U32                epoch{0};
    bool                   uploaded{false};
};

struct Surface
{
    Winding w;
    int     rise = 0;
    za::U64 key  = 0; // the flooded cell under it (its rise's, once applied)
};

[[nodiscard]] inline bool riseDone(const Rise& r, double now)
{
    return r.settled || now - r.t0 >= riseSeconds;
}

[[nodiscard]] inline double riseHeight(const Rise& r, double now)
{
    if (r.settled)
    {
        return r.level;
    }
    const double f = za::clamp((now - r.t0) / riseSeconds, 0.0, 1.0);
    return r.zStart + (r.level - r.zStart) * f * f * (3.0 - 2.0 * f);
}

struct Scene
{
    za::Vector<Source>                    sources;
    za::Vector<Rise>                      rises;
    za::Vector<Surface>                   surfaces;
    za::Vector<za::UniquePtr<FloodModel>> models;
    za::Vector<unsigned>                  flatLight; // a slot's lightmap: the light straight on
    bool                                  modelsStale = false;
};

// The solved surfaces and their disposable render slots share a map lifetime.
Scene& scene();
void   dropModels(Scene& state);
void   updateFloods(bool carving);
void   advanceFloods();
void   spill(const glm::vec3& at, const glm::vec3& direction, bool sound);
void   breach(const glm::vec3& at, bool first);
int    hostedContents(float* point);
bool   crossing(const qmodel_t*   world,
                const glm::dvec3& from,
                const glm::dvec3& delta,
                double&           fraction,
                int (*contentsAt)(const glm::vec3&));
} // namespace qvr::geomodwater
