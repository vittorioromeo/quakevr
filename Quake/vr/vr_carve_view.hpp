#pragma once
#include "Zancle/Vocabulary/FunctionRef.hpp"
#include <glm/vec3.hpp>
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Container/Vector.hpp"
struct qmodel_s;
namespace qvr::carveview
{
using See = za::FunctionRef<void(const char*, const float*, const float*, int, int, bool)>;
void replicaBrushes(See see);
int  lightAt(const qmodel_s* world, float* at);
// carveislands: a piece of an island a cut took away (vr_carveislands.hpp), for its debris.
struct IslandBit
{
    glm::vec3 at{0.f};
    float     volume{0.f};       // its own
    float     islandVolume{0.f}; // its island's
    char      texture[16]{};
};

void throwIslands(za::Vector<IslandBit>& bits, const glm::dvec3& from, za::U32 seed);
void bore(const glm::vec3& centre, const glm::vec3& normal, float radius, const char* texture, za::U32 seed);
// Values share the existing effect byte of a geomod edit. No extra messages or bytes for weapon hits.
// The opposite mouth is already on the wire as the end of the cut's spine.
enum class Effect : za::U8
{
    None,
    Blast,
    Drill,
    Chip,
    Exit,
    Hot,
    HotExit,
    Blow // a wall struck by a shambler: a blast's rubble, cracks round it and no scorch
};
struct Burst
{
    Effect             effect{Effect::None};
    char               texture[16]{};
    glm::vec3          at{0.f}, normal{0.f, 0.f, 1.f}, tip{0.f};
    float              radius{};
    za::U32            seed{};
    [[nodiscard]] bool through() const
    {
        return effect == Effect::Exit || effect == Effect::HotExit;
    }
    [[nodiscard]] bool hot() const
    {
        return effect == Effect::Hot || effect == Effect::HotExit;
    }
};
void published(const Burst& burst);
void rubbleFx(za::Vector<IslandBit>& bits, const glm::dvec3& centre, const Burst& burst);
} // namespace qvr::carveview
