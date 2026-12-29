// vr_shootlights.hpp -- shootlights: the lamps of the world's light-emitting textures shot out (his words, 2026-12-17:
// "bullets, projectiles, and splash damage [should] damage and eventually destroy these lights in a convincing fashion,
// reusing the real-time relighting technology to affect the level's lighting").
//
// - Lamps: a texture's glowing regions, found from its texels, not its name (any expansion's glow texture: Dawn of the
//   Machine's mg_tech04_8g as id's tlight02): its fullbright texels (palette 224-255), small gaps closed (a 3x3
//   closing), joined 8-way across the tile's edges; a region of 8 texels or more is a lamp (tlight02: 4, tlight11: its
//   band). Each tile of a region on a world surface is one lamp (most of it on the face): tlight02's four lamps a
//   tile, each shot out on its own. A region across the whole tile (a band: tlight11's pillar) is one light: its lamps
//   that touch (the pillar's faces, the next tile along the band) break together.
// - Damage (server): a hitscan pellet (TraceAttack), a nail (spike_touch, superspike_touch) on a lamp's texels
//   exactly (the texture-space point of the surface it struck: its frame or the wall beside it is no hit), and a
//   blast (T_RadiusDamage: its damage fading to none at vr_shootlights_blast_reach of its radius -- lightsroom: the
//   lamps by it, not every one in the room -- with the line from the blast clear to the lamp).
//   A lamp's health: vr_shootlights_health x its texture's Light Health (Texture Tweaks > Destruction). A hit: glass
//   chips and a glass tink, the lamp flickering; broken: a bigger shower of glass, a glass break, the lamp drawn dark
//   (its glowing texels darkened, not the face), and its lights out (lightfixtures: the relight darkens the room).
// - A light's lamps (client): the lamps on the surfaces it faces within vr_shootlights_reach, the nearest and those
//   about as near (a light between four lamps has the four); an ericw "_surface" light: every lamp of its surface. It
//   goes out once all of its lamps are broken. A lamp of no light still goes dark.
// - Server-authoritative: the broken lamps in order, each client sent them reliably (QVR_SVC_SHOOTLIGHT; a joining or
//   loading one all of them first, quietly); the hits unreliable to all. Saved games keep them (`// qvrlamp` lines).
//   A carved fixture still goes out as before (lightfixtures; a lamp in a carved box is no longer drawn dark here).
// - Texture Tweaks (vr_texstudio): per texture "Shootable Light" (auto: a glowing texture not animated, its glow under
//   three quarters of it; on; off) and "Light Health" (x), kept in geomod_textures.txt (vr_geomodtex.hpp).
// - shootlights5: a light panel without fullbrights (any name) is lit by its brightest texels (panelCut); a `{`
//   texture's see-through index 255 is never lamp; lava and fire by name are no lamps unmarked; a small texture's lamps
//   may be smaller (minTexelsOf). Paint Lamps (Texture Tweaks): a texture's lamp texels by hand (lamp_paint.txt),
//   exactly those. Light Strength: its lamps' lights relit that strong (lightGain; lightfixtures).
// - lampverdicts: his review of every map's lamp textures is in geomod_textures.txt (lightshoot 1 a light, 0 none). A
//   light so marked with this frame unlit has its animation's first lit frame's lamps. Liquids, the sky and the map
//   editors' textures (skip, clip, hint, trigger) are never lamps.
// - screens: the computer screens of the textures in quakevr/data/screens.txt (geomodtex::screensOf), each one lamp from
//   bezel to bezel whatever of it glows, on every frame of its animation: shot anywhere on its glass (its frame is no
//   hit) all of it goes dark and cracked, with glass, its break's sound and electric sparks; a light right by it goes
//   out. A wall's face split across one: its parts break as one. Saved and sent as the lamps are; a button's never.
#pragma once

#include <glm/vec3.hpp>

#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/String/String.hpp"

struct texture_s;
struct edict_s;

namespace qvr::shootlights
{

// ---- Server (main thread) --------------------------------------------------------------------------------------------

// A hitscan pellet of `damage` that hit `ent` (trace_ent: the world, or a brush model's entity -- a door, a lift, a
// rising pillar; anything else is no lamp) at `at` (trace_endpos) going `dir`. Also a melee blow (a fist, a blade, a
// club, a gun's butt: VR_Melee_WallMark) and a thrown or knocked prop's hard hit (vr_box3d_step.cpp).
void bullet(const glm::vec3& at, const glm::vec3& dir, float damage, const ::edict_s* ent = nullptr);
// True when the blow reached a lamp. A sweep samples several lines but only strikes a lamp once.
bool melee(const glm::vec3& at, const glm::vec3& normal, float damage, const ::edict_s* ent);
// A projectile of `damage` that touched `ent` (as bullet's) at `at` (its origin) going `dir` (its velocity).
void projectile(const glm::vec3& at, const glm::vec3& dir, float damage, const ::edict_s* ent = nullptr);
// A blast of `damage` at `origin` reaching `radius` (T_RadiusDamage's).
void splash(const glm::vec3& origin, float damage, float radius);
// A prop's strike of `damage` on `ent` (the world or a brush model) at `at` going `dir` (shootlights4): as a bullet's,
// and every lamp of that entity facing the strike whose box is within `radius` of `at` on its face (a crate's face
// flat on the wall covers the lamps under it; Box3D's hit point is one corner of it).
void strike(const glm::vec3& at, const glm::vec3& dir, float damage, const ::edict_s* ent, float radius);
// Once a server frame (VR_ServerFrameEnd): the frame's hits added up, lamps broken, the clients sent them.
void serverFrame();
// Saved games: the broken lamps as `// qvrlamp <surface> <region> <tile s> <tile t>` lines; read before the load,
// restored after it.
void appendSaveLines(za::String& out);
void readSaveLines(const char* text);
void restoreAfterLoad();

// ---- Client (main thread) --------------------------------------------------------------------------------------------

void parse(); // QVR_SVC_SHOOTLIGHT
void draw();  // the broken and flickering lamps darkened (each eye, the opaque pass)
// Light `light` (brushlight's number): the share of it its broken lamps take off (shootlights2: each lamp its glowing
// area's share of all of the light's lamps; 1 all broken, 0 none). serial: bumped at each change (lightfixtures).
[[nodiscard]] double lightDim(int light);
// shootlights5: light `light`'s Light Strength (Texture Tweaks, per texture): its lamps' textures', by their area (1:
// none set, or no lamps). lightfixtures relights it at that strength (a dimmed light's share of what is left).
[[nodiscard]] double  lightGain(int light);
[[nodiscard]] za::U32 serial();
// The client's broken lamps of the world (not a brush model's) as flat boxes on their planes: what is left of each in
// a carve (a runtime piece's face there) drawn without its glow (lightfixtures' dark list; shootlights2).
struct DarkRect
{
    glm::dvec3 normal{0.0, 0.0, 1.0};
    double     dist{0.0};
    glm::dvec3 lo{0.0}, hi{0.0};
};
void brokenRects(za::Vector<DarkRect>& out);

// ---- Either --------------------------------------------------------------------------------------------------------

// The lamps a tile of texture `t` has (0: none), and whether a shot breaks them (its mark, or auto).
[[nodiscard]] int  lampsOf(const ::texture_s* t);
[[nodiscard]] bool shootable(const ::texture_s* t, bool screens = true); // (false: its computer screens left out)
// shootlights5 (Texture Tweaks > Paint Lamps): texture `t`'s lamp texels now (width x height, 1 a lamp's; painted or
// found), and those found from its texels alone (its painted lamps left out).
void lampMask(const ::texture_s* t, za::Vector<za::U8>& out);
void foundMask(const ::texture_s* t, za::Vector<za::U8>& out);
// screens: texture `t`'s computer screens (width x height: each texel's screen, 0 on; 255 none). Not in the masks above.
void screenMask(const ::texture_s* t, za::Vector<za::U8>& out);

// vr_shootlights_lamps [mend|aim]: the map's lamps, those broken; mend: every one whole again (server); aim: what
// the player points at (Debug > World).
void registerCommands();
// vr_shootlights_seen (the client's: its broken lamps and their sign, for the multiplayer test)
void registerClientCommands();
// vr_shootlights_test (vr_shootlights_test.cpp).
void registerTestCommands();

// ---- The tests' (vr_shootlights_test.cpp) ---------------------------------------------------------------------------

struct LampView
{
    int        surface{-1}, region{0}, ti{0}, tj{0}, cluster{0}, sub{0};
    double     weight{0.0};
    glm::dvec3 centre{0.0}, normal{0.0}; // (now: a brush model's where its entity is)
    char       texture[16]{};
};
// The server's world's lamps (building them if not yet): their count, the i-th; whether one is broken there, its
// damage taken.
[[nodiscard]] int  serverLamps();
bool               serverLamp(int i, LampView& out);
[[nodiscard]] bool serverBroken(int i);
// The client's: broken there; the lights (brushlight's numbers) whose lamps include it.
[[nodiscard]] bool clientBroken(int i);
// ... the area (square units) of it drawn dark now (a carve's box over it: what is left of its face; 0 not broken).
[[nodiscard]] double clientDarkArea(int i);
void                 lightsOfLamp(int i, int* out, int max, int& n);
// Effects seen by the client since start-up: hits, breaks (live), sounds started.
struct Counts
{
    int hits{0}, breaks{0}, quiet{0}, sounds{0}, drawn{0}, breakSounds{0};
};
[[nodiscard]] const Counts& counts();

} // namespace qvr::shootlights
