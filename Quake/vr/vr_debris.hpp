// vr_debris.hpp -- rocks and bricks lying about the maps (docs/vr-port/archive/ROUND21.md, "Rocks and bricks").
//
// At map load, after the map's own entities (QC vr_debris.qc, the first server frame, before the baselines), pieces are
// placed at the foot of walls, where a floor meets them: along each wall face's bottom edge, more in corners. What the
// textures there are made of decides what lies there (materialOf: a name-pattern table that holds for id's textures and
// for QRP's, which keep id's names): rocks on natural floors (grass, dirt, ground, rock) and at the foot of rock and
// stone walls; bricks at the foot of brick walls. Each spot is checked (a flat floor of the world's own, open air
// above, no liquid, room round the piece, clear of doors, lifts, teleporters, triggers, items, monsters and starts) and
// the pieces vary in model, size, turn and skin (the skin nearest the colour of the texture it lies by). Deterministic:
// a seed from the map's name (and vr_debris_seed), the same layout at every load.
//
// Limits: vr_debris_max a map, vr_debris_area_max an area, vr_debris_spacing between spots, and never more than leaves
// vr_debris_edicts_left entities free. In multiplayer at most vr_debris_mp_max (-1: as single player; server entities:
// each in sight costs every remote client's 1400-byte datagram; archive/MP_DESIGN.md, "Debris"). None in the maps of
// vr_debris_exclude, or in a map whose worldspawn has "_vr_debris" "0" (another number scales the chance).

#pragma once

#include <glm/vec3.hpp>
#include "q_defs.h"
#include "progs.h"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/SizeT.hpp"

#include "Zancle/Container/Vector.hpp"


struct texture_s;

namespace qvr::debris
{

// What a texture is made of, by its name.
enum class Material : int
{
    None,       // not a surface (sky, liquids, trigger, clip)
    Natural,    // ground, grass, dirt, mud, sand, gravel, moss, rock (rock1_2, rock4_1): rocks lie on it and by it
    Fieldstone, // walls of rough stones, cobbles (wall14_*, church1_2, city6_7): rocks at their foot
    Masonry,    // dressed stone blocks (wiz1_*, stone*, wswamp2_*, city4_*): a few rocks at their foot
    Brick,      // brick walls (*brick*, city2_*, city1_4): bricks at their foot
    Metal,      // metal, tech bases, computers, doors, lights: nothing
    Wood,       // wood: nothing
    Other,      // the rest: nothing
};

[[nodiscard]] Material materialOf(const char* texture);

// Small helpers (also vr_crates.cpp's): FNV-1a of a string, a line through the level only (no entities), the contents
// at a point.
[[nodiscard]] za::U64 hashString(const char* s, za::U64 h = 1469598103934665603ull);

// What a map-start plan (the rocks', the crates') is made from, hashed: equal keys make the same plan, so a restart of
// the map (a death in AD: their 200-250 ms) takes the last one again. planKey: the map (its name, the
// game directory, the world's geometry, textures and light), the settings (every vr_crate*, vr_debris* and vr_place_*
// cvar, vr_world_scale, the player count), the entities' boxes as the plan finds them (obstacles), the edicts' count;
// each planner adds its models' sizes and skins (add).
struct PlanKey
{
    za::U64 h = 1469598103934665603ull;
    za::U64 parts[4]{}; // (vr_debug_crates, vr_debug_debris: the key after the settings, the map, the entities, all)
    void    add(const void* data, za::SizeT bytes);
    void    add(float v)
    {
        add(&v, sizeof(v));
    }
    void add(int v)
    {
        add(&v, sizeof(v));
    }
    void add(const char* s);
};
[[nodiscard]] const char* materialName(Material m);

// `t`'s average colour as it looks (OKLab), which a piece's skin is picked by; kept for the map, or until a look
// changes (textweaks: forgetColours).
[[nodiscard]] glm::vec3 colourOf(const texture_s* t);
void                    forgetColours();

// What entities a piece (or a crate: vr_crates.cpp) keeps away from: their boxes, grown by a margin.
struct Obstacle
{
    glm::vec3   lo, hi;
    const char* why; // its classname (valid while the map lasts)
};

// The map's entities and static things (wall torches, flames) as boxes to keep clear of, each grown by its kind's margin
// (doors, lifts and whatever moves 48 units and as far as they go; teleporters, changelevels, starts 64; other triggers
// 24; items, weapons, monsters, explosive boxes, torches 40; anything else with a model or a solid 24) and `extra`.
void                  gatherObstacles(za::Vector<Obstacle>& out, float extra = 0.f);
[[nodiscard]] PlanKey hostedPlanKey();
[[nodiscard]] PlanKey planKey(const za::Vector<Obstacle>& obstacles);

// A number the map's worldspawn sets for Quake VR (`key`: "_vr_debris", "_vr_crates", "_vr_tips_repeat"), `absent` if
// it has none. (QC cannot read these: the engine drops the keys that start with '_' as it spawns the entities.)
[[nodiscard]] float worldspawnValue(const char* key, float absent = 1.f);

// Whether `name` is one of the names in `list` (spaces, commas or semicolons between; case ignored).
[[nodiscard]] bool inList(const char* list, const char* name);

// Whether this map gets pieces (vr_debris, single player or vr_debris_mp_max, not excluded, its worldspawn's "_vr_debris").
[[nodiscard]] bool enabledHere();

// A new map is loading: what was gathered for the last one goes (VR_OnSpawnServerBeforeLoad).
void reset();

// The new map's server is up (VR_OnSpawnServerAfterLoad): vr_debug_debris prints how long it took.
void afterLoad();

// Places the pieces for the map now loaded (after its entities spawned); how many.
int plan();

// The model of piece `i` of the last plan ("" if none).
[[nodiscard]] const char* modelOf(int i);

// Puts piece `i` on `e` (its model set, precached): its skin, size, turn, and its place resting on the floor, its box,
// on the ground. Its kind: 1 a rock, 2 a brick; 0 if there is no such piece.
int put(edict_t* e, int i);

// A piece placed by the map (QC vr_debris_piece; its model set, precached, one of the rocks' or bricks'; its skin and
// "angle" set): sized as the pieces lying about, level, turned by its yaw, resting on the floor at its origin (its
// lowest corner there), its box, on the ground. Its kind: 1 a rock, 2 a brick; 0 if its model is neither.
int putPlaced(edict_t* e);

} // namespace qvr::debris
