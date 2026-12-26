// vr_bloodflow.hpp -- dynamic blood propagation, gravity flow, 90-degree ledge wrapping, branching rivulets,
// and surface smearing (vr_gore_flow, vr_gore_smear).
//
// Replaces static circular corpse/stream pools and straight wall streaks with a budgeted CPU surface-crawling
// simulation:
//   - Active "flow fronts" crawl across static world geometry (floors, slopes, stairs, walls) with finite blood
//     volume so corpses and wall runs naturally taper into a bulbous teardrop bead and dry out.
//   - Gravity pulls fronts downhill on slopes and walls; multi-frequency noise adds organic meandering so paths
//     twist naturally instead of running in straight lines.
//   - A pool that reaches past a ledge goes on down its face: the same mark folded over the edge (its outline unbroken),
//     and runs from all along the wet part of the edge. A floor tendril that gets to one gathers there and goes over the
//     same way; with nothing under the edge, it drips off.
//   - When a wall rivulet reaches a floor crease, it pools along the base of the wall.
//   - Every stamped segment settles into the permanent decal layer (vr_permdecals.cpp), so finished blood networks
//     stay permanently at zero ongoing per-frame cost.
//   - Dragging corpses, ragdoll limbs, gibs, bloody props, or walking/sliding through wet pools leaves directional
//     smear trails (Mark::Smear) and perturbs active nearby flow fronts.

#pragma once

#include <glm/vec3.hpp>

struct entity_s;

namespace qvr::bloodflow
{

// True when revamped dynamic blood flow is active (vr_gore_flow, vr_gore > 0, vr_decals, world loaded).
[[nodiscard]] bool enabled();

// True when blood smearing is active (vr_gore_smear, vr_gore > 0, vr_decals, world loaded).
[[nodiscard]] bool smearEnabled();

// Corpse death pool: organic multi-lobe base pool, radial impact spray, and finite outward/downhill flow fronts.
void spawnCorpsePool(const glm::vec3& where, const glm::vec3& normal, float size);

// Resting gib pool: small organic pool + 1-2 short creeping tendrils.
void spawnGibPool(const glm::vec3& where, const glm::vec3& normal, float size);

// Wall/slope run: 1-3 twisting, branching gravity rivulets from `where` on surface `normal`, starting after `delay` s.
void spawnWallRun(const glm::vec3& where, const glm::vec3& normal, float width, float volumeScale = 1.f, float delay = 0.f);

// Bloodstream ("waterfall") landing integration: feeds volume into nearby pools or starts creeping floor/wall flows.
void feedStream(const glm::vec3& where, const glm::vec3& normal, float strength, const glm::vec3& velocity);

// Directional blood smear on a surface (used by dragged corpses, gibs, props, boots exiting pools, sliding hands).
// Also perturbs any active flow front right under `at`.
void smear(const glm::vec3& at, const glm::vec3& normal, const glm::vec3& dir, float width, float length, float strength = 1.f);

// What a tracked mover is: its keys apart from the others' (moverKey).
enum class MoverKind
{
    Entity = 1, // `id` an entity's number: a gib, a bloody prop
    Limb   = 2, // a ragdoll's limb's end (limbTrail's key)
    Part   = 3  // a ragdoll's body part: entity * 8 + part
};
[[nodiscard]] constexpr int moverKey(MoverKind kind, int id)
{
    return static_cast<int>(kind) * 0x10000000 + id;
}

// Track a moving entity/limb/gib/prop (`key`: moverKey) for ground/surface blood smearing when dragged or sliding.
// `piece`: the gib, brain chunk, tooth or scrap it is: a small one's smear is as wide as it is drawn, across the way it
// goes (a gib of the usual size, a limb, a body: by `radius`). Its key is its entity's.
void trackMover(int key, const glm::vec3& at, bool bloody, float radius = 10.f, const entity_s* piece = nullptr);

// How big `piece` (entity `num`) is drawn beside a gib of the usual size: 1 for one as big or bigger, down to 0.1 for a tooth. Its drops.
[[nodiscard]] float pieceShare(const entity_s& piece, int num);

// Once a frame (called from gore::frame): steps active flow fronts within a strict per-frame trace budget and
// updates mover smearing for nearby bloody ragdolls/props.
void frame();

// Reset all active fronts, pool feeders, and smear trackers (new map).
void clear();

// Diagnostics (vr_decal_count).
void count();

// Console commands: vr_bloodflow_info, vr_bloodflow_test.
void registerCommands();

} // namespace qvr::bloodflow
