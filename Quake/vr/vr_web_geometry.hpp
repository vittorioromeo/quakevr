// Shared BSP web placement. Damage, atlas UVs and render settings belong to the client.
#pragma once
#include "Zancle/Base/IntTypes.hpp"
#include <glm/vec3.hpp>
struct qmodel_s;
struct msurface_s;
namespace qvr::ambwebs
{
enum class Kind : za::U8
{
    Corner,
    Door,
    Beam,
    Count,
};
struct Placement
{
    glm::vec3 p[4]{}; // a triangle (corner, door) or a quad (beam: p0 p1 along the ceiling, p2 p3 under them)
    glm::vec3 n{0.f}; // its plane's normal
    glm::vec3 centre{0.f};
    float     radius{0.f};
    glm::vec3 light[4]{}; // the baked light of each of its ceiling's light styles at level 1 (0..2: 1 Quake's full)
    za::U8    styles[4]{255, 255, 255, 255};
    float     phase{0.f};
    Kind      kind{Kind::Corner};
};
struct Face
{
    glm::vec3         n{0.f};
    const msurface_s* surf{nullptr};
};

constexpr float LOOSE_GAP = 2.5f; // units: a web's end farther than this from its surface hangs loose
void            anchorGaps(qmodel_s* map, const Placement& w, float& top, float& any);

struct Enabled
{
    bool corners{true}, doors{true}, beams{true};
};
[[nodiscard]] float hash01(za::U32 x);
[[nodiscard]] float reach(qmodel_s*, const glm::vec3&, const glm::vec3&, float);
[[nodiscard]] bool  emptyAt(qmodel_s*, const glm::vec3&);
[[nodiscard]] float textureAge(const qmodel_s*, const msurface_s*, bool dark);
[[nodiscard]] bool webAt(qmodel_s*, const glm::vec3&, const Face*, int count, za::U32 seed, float size, Placement&, Enabled);
[[nodiscard]] bool      selected(const Placement&, za::U32 seed, float limit, float density);
[[nodiscard]] za::U64   cornerKey(const float*);
[[nodiscard]] za::U32   mapSeed(const qmodel_s*);
[[nodiscard]] glm::vec3 nearestOnWeb(const Placement&, const glm::vec3&);
} // namespace qvr::ambwebs
