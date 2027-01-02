// vr_physsound.hpp -- the physics sounds (docs/vr-port/archive/ROUND21.md, "Physics sounds"): Box3D's props knocking
// into the level and each other (by what they are made of, how heavy they are and how hard they hit), scraping while
// they slide with friction, and a climbing hand taking a hold. Server side: sent to every client as Quake's sounds are.
// See vr_physsound.cpp.
#pragma once
#include <glm/vec3.hpp>
#include "vr_model_fwd.hpp"

#include "Zancle/Base/IntTypes.hpp"


typedef struct edict_s    edict_t;
typedef struct msurface_s msurface_t;

namespace qvr::physsound
{

// What a prop sounds like: its impacts' and scrapes' recordings (quakevr/sound/vr/phys, make_physics_sounds.py).
enum class Material : za::U8
{
    None,  // silent here (a grenade: its own bounce, QC vr_grenade.qc)
    Wood,  // crates and their pieces, wall torches
    Metal, // weapons, ammo, health and explosive boxes, armour, keys, the flashlight, other pickups
    Stone, // rocks (vr_debris.cpp)
    Brick, // bricks
    Soft,  // backpacks
    Flesh, // gibs and heads
    Dirt,  // earth: a clod off a carved bank, a piece of a door of earth (the soft thuds)
    Count
};

// The material of the prop `ent` drawn with `model` (by its model and class).
[[nodiscard]] Material    materialOf(edict_t* ent, const qmodel_t* model);
[[nodiscard]] const char* materialName(Material m);

// What a loose piece of the level with `texture` sounds like (a broken door's pieces, a crater's chunks): its
// destruction material (vr_blastkinds.hpp materialOf: its mark, else its name) -- wood, metal, brick and dirt their
// own, stone and rock stone -- and, for a texture that has none, what a hand or a foot on it hears (vr_debris.hpp
// materialOf: grab's and wallKick's wood and metal; bricks; earth), stone when that knows no better. Never None.
[[nodiscard]] Material materialOfTexture(const char* texture);

// A door, or a piece of one, broke into pieces at `at` (the server's: vr_geomoddoors.cpp): its material's heavy
// knock, `volume` loud (before vr_physsound), `pitch` its rate. The recording's name ("" none sent).
const char* breakSound(Material material, const glm::vec3& at, float volume, float pitch = 1.f);

// A new map, loading (VR_OnSpawnServerBeforeLoad): the sounds precached (with Quake VR's progs), the bodies' state
// forgotten.
void precache();
void wallDamage(const glm::vec3& at, bool melting, int stage);

// While a map loads (as precache): another sound of Quake VR's precached for the server (`name` a literal: it outlives
// the server), with Quake VR's progs. Its index, 0 if not.
int precacheOne(const char* name);

// A sound precached by precacheOne from entity `ent` on `channel` (0: any free one) at `at`, as SV_StartSound sends it (by
// precache index), at playback rate `pitch` (1 as recorded); false: not sent. jitterPitch: a rate within
// vr_snd_pitch_jitter percent of 1.
bool emitSound(int ent, int channel, int index, float volume, float attenuation, const glm::vec3& at, float pitch);
[[nodiscard]] float jitterPitch(za::U32& randomState);
#ifdef QVR_SERVER_TU
[[nodiscard]] float jitterPitch();
#endif

// Box3D's hit events, each step (vr_box3d.cpp touches): prop `num` (of `material`, `mass` kg) hit something at `speed`
// m/s (the contact's approach) at `at` (units). Only the loudest of a frame per prop plays (frameEnd). `body`: a
// ragdoll's part or a pushable corpse (`num` the corpse, `mass` the part's): vr_physsound_bodies loud, from
// vr_physsound_body_min_speed, at most every two vr_physsound_interval per body (not per part).
void hit(int num, Material material, float mass, float speed, const glm::vec3& at, bool body = false);

// A prop sliding this frame (vr_box3d.cpp, its contacts after the step): `slip` m/s at its contacts, `press` how hard
// it is pressed onto them (1: its weight). Called once a frame for each prop that slides; one not called stops
// scraping. `body`: a ragdoll's or a pushable corpse's drag (`mass` the sliding part's), vr_physsound_bodies loud.
void slide(int num, Material material, float mass, float slip, float press, const glm::vec3& at, bool body = false);

// The tests (QC physsoundinfo): entity `num`'s impact sounds played since the map began (what 0), the server's time of
// its last (1; -1 none), that one's volume (2).
[[nodiscard]] float info(int num, int what);

// The end of Box3D's frame (VR_PhysicsFrameEnd): the frame's hits played (rate-limited per prop, the loudest first) and
// the scrapes carried on or stopped.
void frameEnd();
void onEdictFreed(int num); // ED_Free: clear per-edict cooldown/scrape state before slot reuse

// Whether scrapes are wanted at all (vr_physsound, vr_physsound_scrape): Box3D skips looking at the contacts if not.
[[nodiscard]] bool scrapesWanted();

// A climbing hand of `player` took a hold at `at` (world units) on the brush entity `holdEnt` (nullptr: the world): a
// palm's slap with a tap of what the hold is made of (the texture under it: wood, metal, stone).
void grab(edict_t* player, const glm::vec3& at, edict_t* holdEnt);

// A wall jump's foot (vr_walljump.cpp): `player` kicked off the wall facing `normal` at `at` (world units, on its face)
// of brush entity `wallEnt` (nullptr: the world): a sole's short dull impact on a hard wall (impacts: no longer the
// boot's heavy step, "a heavy step of a shambler or an ogre"), on wood or metal with a lighter knock of it (the texture
// under the foot), always solid (walljump3: never the soft impacts, "a bouncing ball or trampoline"), `volume` loud
// (before vr_physsound). Its material's name ("" none played); `played` the sounds sent. (kicksound) A front kick on a
// wall, a door, any brush too (vr_melee_bash.cpp VR_FlatKick_Sound).
const char* wallKick(edict_t* player, const glm::vec3& at, const glm::vec3& normal, edict_t* wallEnt, float volume, int& played);
// (wallsound) A fist's blow (`gun`: a gun's butt or barrel) of `player` on the wall, door or brush `wallEnt` (nullptr:
// the world) facing `normal`, at `at`: the short dull impact, and over it a light knock of the wood or metal struck; a
// gun's heavier knock, on stone its own metal's. `volume` loud (before vr_physsound). As wallKick else.
const char* wallBlow(edict_t*         player,
                     const glm::vec3& at,
                     const glm::vec3& normal,
                     edict_t*         wallEnt,
                     bool             gun,
                     float            volume,
                     int&             played);
// (kicksound) Whether the sound `name` is the dull impact of wallKick, wallKickOff and wallBlow (one of its recordings).
[[nodiscard]] bool isWallKick(const char* name);
// (impacts) A wall jump off a big solid entity `target` (a live monster or player, a crate, a pole): wallKick's short
// dull impact, softer, over a body's soft thud or a prop's own material's knock. Its material's name ("body" for one
// that is no prop); `played` the sounds sent. (kicksound) A front kick on a loose thing that takes no damage too.
const char* wallKickOff(edict_t* player, const glm::vec3& at, edict_t* target, float volume, int& played);
// (walljump3's test; impacts) The recordings a wall kick on `material` ("wood", "metal", "stone") picks from: the dull
// impact's and the knock's sets' first files (stone: the impact alone, both); false: no such material.
[[nodiscard]] bool wallKickSets(const char* material, const char*& plant, const char*& knock);

// A flat stomp's foot (stomp3, vr_melee_bash.cpp VR_FlatStomp): `player` stamped down at `at` (world units) on `target`
// (nullptr: his floor, `floorEnt` the brush under him, nullptr the world): a body's heavy flesh thud, a loose prop's
// heavy knock of its own material, else wallKick's boot knock of the floor's texture (wood, metal, stone), `volume`
// loud (before vr_physsound). Its material's name ("" none played); `played` the sounds sent.
const char* stomp(edict_t* player, const glm::vec3& at, edict_t* target, edict_t* floorEnt, float volume, int& played);

// A climbing hand of `player` took climbable rope entity `rope` at `at` (vr_climbrope.cpp): a chain's grip is a metal
// one (grab's metal set, vr_physsound_chain loud); a rope's the slap a hold of no texture makes (grab's, as before).
// Rate-limited per rope (ropeGap): hand over hand plays every other take at most. (ropes7) A climbing pole's: a metal
// pole the metal grip, a wooden one the wooden hold's grip (grab's wood set), vr_physsound_grab loud.
enum class RopeMaterial
{
    Rope,
    Chain,
    MetalPole,
    WoodPole,
};
void ropeGrab(edict_t* player, const glm::vec3& at, int rope, RopeMaterial material);
// (ropeswim) Climbable rope `rope` takes the weight of `player` (his entity's number) at `at` (his hands), `load` 0 (as
// much as standing on the floor)
// .. 1 (caught in a long fall, the low point of a big swing: vr_climbrope.cpp strainRider): its fibres creak, the
// harder the louder and the higher, from the middle their strain. vr_physsound_strain loud.
void ropeStrain(int player, const glm::vec3& at, int rope, float load);
// The tests (vr_rope_sound_test): rope entity `num`'s creaks since the map began, the last one's recording and load.
struct RopeStrains
{
    int         count{0};
    const char* last{""};
    float       load{0.f};
};
[[nodiscard]] RopeStrains ropeStrainInfo(int num);
// (ropecut) Climbable rope `rope` cut by a blade at `at`: its fibres ripped (heard there).
void ropeCut(int rope, const glm::vec3& at);
// (ropes13) A player sliding down climbable rope `rope` (flat play's crouch, vr_climb.cpp): one grain of its material's
// scrape (a rope's soft one, a wooden pole's wood, a chain's or metal pole's metal) on his own channel, following him;
// the next one is due ropeSlideGrainGap after. Counted among the rope's sounds (ropeSoundInfo). ropeSlideStop: his
// scrape cut off (the slide ended).
inline constexpr double ropeSlideGrainGap = 0.42; // seconds: a grain's length (0.5) less its fade
bool                    ropeSlideGrain(edict_t* player, int rope, RopeMaterial material);
void                    ropeSlideStop(edict_t* player);

// Chain `rope` this frame (vr_climbrope.cpp serverFrame): its fastest link moving `speed` units/s at `at`, its links
// `jostle` units/s against their neighbours. Knocked hard enough (pushed, shot, taken, climbed:
// vr_physsound_chain_knock; ropes8b: not a mere swing, nor held still) and moving (vr_physsound_chain_speed) its links
// clink (the light metal knocks), quiet (vr_physsound_chain), the harder the more often (every 0.6 s to 0.25 s).
void chainMoves(int rope, const glm::vec3& at, float speed, float jostle);

// The tests (vr_rope_sound_test): rope entity `num`'s sounds since the map began (count) and its last one's recording
// ("" none); (ropes8b) `clinks`: a chain's clinks among them.
[[nodiscard]] const char* ropeSoundInfo(int num, int& count, int* clinks = nullptr);

// The first surface of brush model `m` the segment from `start` to `end` (the model's own space) crosses where its
// texture's extents hold the crossing; nullptr: none (the grab's walk, shared: the stealth AI's see-through trace).
[[nodiscard]] const msurface_t* surfaceOnSegment(const qmodel_t* m, const glm::vec3& start, const glm::vec3& end);

} // namespace qvr::physsound
