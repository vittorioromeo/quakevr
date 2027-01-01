// Combat damage belongs to the server's world, independent of the seat and any local impact effects.
#pragma once
#include <glm/vec3.hpp>
#include "Zancle/String/String.hpp"
#include "Zancle/Container/Vector.hpp"

struct edict_s;
namespace qvr::carveview
{
struct Burst;
}

namespace qvr::breach
{
enum class Weapon
{
    Pellet,
    Nail,
    SuperNail,
    Lightning,
    Axe,
    Blade,
    Blunt
};

inline constexpr float beamReach = 600.f;

// Only real contacts. The centre ray of a discharge, every pellet, a bolt touch, or the once-per-blow wall mark.
// For lightning, direction spans the current segment up to contact. Include travel before the last portal.
void hit(Weapon           weapon,
         edict_s*         owner,
         edict_s*         target,
         const glm::vec3& at,
         const glm::vec3& normal,
         const glm::vec3& direction,
         float            damage,
         bool             quad        = false,
         float            priorTravel = 0.f);
void submit(bool flush);
void published(int index, carveview::Burst& fx);
void refused(int index);
void appendSaveLines(za::String& text);
void restoreAfterLoad(const za::Vector<za::String>& lines);

struct Stats
{
    int   hits{}, spots{}, queued{}, cuts{}, exits{}, continued{}, refused{};
    float lastDepth{}, lastRadius{}, lastDamage{};
};
[[nodiscard]] Stats stats();
} // namespace qvr::breach

namespace qc
{
// Game hooks invoked after a successful cut, with the server VM current.
bool VR_ContinueShot(edict_s*            shooter,
                     const glm::vec3&    from,
                     const glm::vec3&    dir,
                     float               damage,
                     qvr::breach::Weapon weapon,
                     float               travelled);
} // namespace qc
