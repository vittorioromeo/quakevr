#pragma once
#include <glm/vec3.hpp>
#include "Zancle/Container/Vector.hpp"

struct edict_s;
namespace qvr::climbrope
{
inline constexpr int    maxPieces = 64;
[[nodiscard]] bool      isRopeClass(const char* classname);
[[nodiscard]] glm::vec3 strungEnd(const glm::vec3& at, const glm::vec3& normal, bool pole);
// (toolsync3) The spawn panel's rope settings (vr_rope_spawn_*, clamped): the toolgun's ropes are made with their
// creator's, carried in his Spawn action as numbers (toolact::Action::settings), not the server's cvars.
struct SpawnSettings
{
    float length{128.f}, thickness{2.f}, poleThickness{4.f};
    int   segments{0};
    float mass{0.f}, stiffness{0.f}, damping{0.f};
    bool  pinned{false}, metal{false};
    float slack{0.f}, span{0.f}, rise{0.f};
};
inline constexpr int        spawnSettingsCount = 12;
[[nodiscard]] SpawnSettings spawnSettingsFromCvars();
void                        spawnSettingsToNumbers(const SpawnSettings& s, float* out); // spawnSettingsCount of them
[[nodiscard]] SpawnSettings spawnSettingsFromNumbers(const float* in);                  // (clamped as the cvars are)
// (toolpreview, his ask 2026-12-03: "the toolgun preview for ropes/chains/poles/etc actually showed the length and
// thickness properly") The toolgun's ghost of the rope it would make, drawn see-through as a rope is (drawOpaque) this
// frame: the same settings and traces as the spawn (toolgunPlaced's layout, toolgunStrung's ends, make()'s floor), so
// its length and thickness are the made rope's. A hung rope hangs from the ceiling to the floor, the rest of it lying
// along the floor away from the player; a pole stands; a strung rope sags (a curve as long as the rope).
struct GhostShape
{
    glm::vec3 top{0.f}, end{0.f};
    float     length{0.f};    // the rope's (units; make()'s params.length)
    float     thickness{0.f}; // units across
    float     drawn{0.f};     // its points' length (units)
    bool      chain{false}, pole{false}, metal{false};
};

struct Preview
{
    const char* classname{};
    glm::vec3   at{}, end{};
    float       yaw{};
    bool        twoPoint{};
};

namespace placement
{
inline constexpr float poleThickest = 12.f;
// (toolpreview) How the toolgun places a rope at its ghost (toolgunPlaced): hung from the ceiling above, a pole
// standing from the floor, or strung the ghost's way (the Span). Its traces and settings in one place, the spawn's and
// the preview's (ghostPlaced), so the ghost shows what is made.
enum class Placing
{
    Hung,
    Standing,
    Strung
};
struct Layout
{
    Placing   how{Placing::Hung};
    glm::vec3 top{0.f};
    glm::vec3 end{0.f};    // (Strung: its rope_end)
    float     length{0.f}; // its rope_length (Strung: 0, the line's and its slack)
    float     slack{0.f};  // (Strung)
};


struct Hit
{
    glm::vec3 end;
    float     fraction;
};
using Trace = Hit (*)(const glm::vec3&, const glm::vec3&, edict_s*);
[[nodiscard]] Layout layoutPlaced(bool pole, const glm::vec3& at, float yaw, edict_s* pass, const SpawnSettings& s, Trace trace);
[[nodiscard]] GhostShape preview(const Preview& request, Trace trace, za::Vector<glm::vec3>& points);
[[nodiscard]] float      spawnThickness(const SpawnSettings& s, bool pole);
} // namespace placement
} // namespace qvr::climbrope
