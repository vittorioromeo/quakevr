// vr_ladders.hpp -- climbable ladders the toolgun makes (docs/vr-port/TOOLGUN.md, "Ladders"; his ask 2026-12-01: "A way
// to spawn climbable ladders from the toolgun would be nice. The ladder in vrtutorial is a good example."). A ladder is
// two rails and rungs between them, of wood or metal, its length, width, rung spacing, rail and rung thickness the
// spawn panel's (Spawn > Props > Ropes > Settings > Ladder), placed against the wall aimed at (its foot on the floor
// under the aim) or standing where the ghost stands.
//
// It is climbed as vrtutorial's ladder is (whose rungs are brushes): its rails and rungs are runtime brushes
// (vr_brushes.cpp: the map's own kind of geometry), so a headset's hands take its rungs as ledges and the flat ladder
// (vr_climb.cpp flatLadder) climbs it, on the same code as every rung ladder. The brushes are what is seen (laddertex):
// drawn as the world, lit by their baked light, with id1's dark wood or grimy metal (texture() below), the world's
// relief and parallax, the texture laid along each rail, rung and bracket. While the physgun moves it (and if its
// texture could not be loaded), the brushes are hidden (alpha 1/254: still sent, so a client's own moves meet them) and
// it is drawn as the climbing poles are (gfx::drawTube) where its entity is: `vr_ladder`, SOLID_NOT, its box the
// ladder's (the toolgun aims at it, its permanent label over it). Its settings are fields a save keeps (rope_length its
// length, rope_slack its width, rope_segments its rung spacing, rope_thickness its rails', rope_mass its rungs',
// rope_style 1 metal, rope_pinned 1 on a wall: its brackets); its brushes are made from it the frame after (and again
// once it has stood still after the physgun moved it), each in group `groupBase` + its entity's number (a save's brush
// lines keep it). Listen server only, as the runtime brushes.
#pragma once

#include <glm/vec3.hpp>
#include "q_defs.h"
#include "progs.h"
#include "Zancle/Vocabulary/FunctionRef.hpp"

struct texture_s; // (gl_model.h)

namespace qvr::ladders
{

constexpr const char* className = "vr_ladder";
constexpr int         groupBase = 1 << 20; // a ladder's brushes' group: this + its entity's number
// Whether a brush of this group is a ladder's (a rail, a rung, a bracket).
[[nodiscard]] constexpr bool isLadderPiece(int group)
{
    return group > groupBase && group < 2 * groupBase;
}

struct Params
{
    float length{128.f}; // units: the rails' height
    float width{24.f};   // units between the rails (the rungs' length)
    float spacing{20.f}; // units from rung to rung (the first 0.8 of it over the foot, as vrtutorial's)
    float rail{3.f};     // units across a rail
    float rung{3.f};     // units across a rung
    bool  metal{false};  // else wood
    bool  wall{false};   // against a wall (brackets drawn to it)
};

[[nodiscard]] bool isClass(const char* classname);
// The spawn panel's (vr_ladder_spawn_*).
[[nodiscard]] Params clamped(Params p);
[[nodiscard]] Params fromCvars();
// (toolsync3) The spawn panel's settings as numbers (paramCount: length, width, spacing, rail, rung, metal) and back
// (clamped): a remote player's Spawn action carries his own (toolact::Action::settings).
inline constexpr int paramCount = 6;
void                 toNumbers(const Params& p, float* out);
[[nodiscard]] Params fromNumbers(const float* in);
[[nodiscard]] Params paramsOf(edict_t* e);
// Its rungs, and brushes (two rails and its rungs).
[[nodiscard]] int rungCount(const Params& p);
[[nodiscard]] int brushesWanted(const Params& p); // its rails, rungs and (on a wall) its four brackets
// Where a ladder goes for an aim meeting a surface at `point`, its normal `normal`: a wall (not a floor or a ceiling):
// its back on the wall, facing out of it, its foot on the floor under the point (`wall` true); else standing at the
// point facing `facingYaw`. The server's VM current.
void placeAt(const glm::vec3& point, const glm::vec3& normal, float facingYaw, glm::vec3& foot, float& yaw, bool& wall);
// Made (its entity now, its brushes the next frame); null without Quake VR's progs. The server's VM current.
edict_t* make(const glm::vec3& foot, float yaw, const Params& p);
// The keys a permanent entry keeps of it (besides classname, origin and angles), and one made from such keys (`get`: a
// key's value, null if absent). The server's VM current.
void     keysOf(edict_t* e, za::FunctionRef<void(const char* key, const char* value)> f);
edict_t* makeFromKeys(za::FunctionRef<const char*(const char* key)> get);
// The ladder whose rail or rung brush entity `num` is (0: none).
[[nodiscard]] int ofBrushEntity(int num);
// The nearest ladder whose box the line from `from` along `dir` meets within `range` (its entity, `distance` how far;
// 0: none): the toolgun's aim (it has no model).
[[nodiscard]] int pick(const glm::vec3& from, const glm::vec3& dir, float range, float& distance);
// Ladder `num`'s brushes as made now.
[[nodiscard]] int brushCount(int num);
// An edict freed (vr_builtins.cpp onEdictFree): a ladder's brushes go with it.
void edictFreed(int num);
// Once a host frame (VR_UpdatePlacedEntities): each ladder's brushes made where it stands, the drawn ones gathered, the test.
void frame();
// The scene's opaque pass (vr_text3d.cpp VR_DrawSceneOpaque).
void drawOpaque();
void parsePoses();
// The ladders' own textures (laddertex: id1's dark deep-grained wood and grimy rusted metal, from maps/start.bsp whatever
// the map, with the world's normal map and parallax heights), by the name their brushes' faces give
// (vr_brushes_model.cpp worldTexture, after the map's): null for another name, or if it could not be loaded.
[[nodiscard]] ::texture_s* texture(const char* name);
// The ladders drawn this frame whose foot is within `within` units of `at` (vr_toolgun_permanent_loadtest).
[[nodiscard]] int drawnNear(const glm::vec3& at, float within);
// vr_ladder_test.
void registerCommands();

} // namespace qvr::ladders
