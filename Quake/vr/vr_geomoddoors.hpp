// vr_geomoddoors.hpp -- doors blown off their hinges (geomoddoors; his words 2026-12-10: "would be nice for unlocked
// doors or doors that do not need keys ... detect that the geometry surrounding the door (i.e. door frame) has been
// destroyed up to a certain point so that we can automatically trigger the physics-based destruction of the door").
//
// Under the destructible world (vr_geomod) and its own switch (vr_geomod_doors). A door group (func_door's pieces
// linked by their owner: a double door is one group) that needs no key (vr_itemId, items, AD's ad_moditems), is no
// secret door, is an upright panel (thin across, under 64 units and 0.4 of its next side: not a lift, a trapdoor, a
// bridge or a block -- e1m1's rising pillar and slime bridge are func_doors), no side under 32 units, and fits
// vr_geomod_door_size_max:
//   - Blown off: every T_RadiusDamage blast (blastcarve::blast's start) gives each piece Quake's radius damage at its
//     nearest point (damage - half the distance, seen from the blast); summed past vr_geomod_door_damage times the
//     square root of its face's area over 64x64 (0.85x .. 1.25x: 136 to 200 at the default, two direct rockets),
//     the whole group comes off, each piece thrown from the blast (vr_geomod_door_throw, _spin). Its body is born in
//     its frame (a door's edges run into the walls, the lintel, the jambs' edges): for wayOutTime the level's contacts
//     on its way out (wayOut) that don't hold it up are let go (vr_box3d_contacts.cpp doorBornInside), and a double
//     door's leaves (made interlocked) never meet, so it flies out of the doorway instead of jamming there.
//   - Falls out: after each carve (the carved boxes' version, the craters cut), a group a carved box reaches measures
//     its frame: the world solid (as compiled) 4 and 12 units beside its sides and over its top, every 8 units; once
//     vr_geomod_door_frame of it is no longer solid in the carved world, the group falls out (a small push away from
//     the carve).
// Coming off (detach, at the server frame's end, outside the game's own code): the group's use runs once if it was shut
// (at rest at its pos1): its targets fire and the message clears, as if opened; then each piece is left inert (not
// solid, no model, MOVETYPE_NONE, its think, touch, use and blocked SUB_Null: a button that targets it later does
// nothing) and so is the group's touch field; each piece's model goes on a new entity, `vr_door_body`: a Box3D prop
// (MOVETYPE_BOUNCE, .vr_rigid) made of the brushes' convex pieces (vr_box3d_props.cpp, as its mover body had them),
// not solid to Quake's movement (players, monsters and shots pass; the players' bodies push it). The navmesh's movers
// are SOLID_BSP only: the doorway opens to the monsters at once.
//
// geomoddoors2 (his flat test 2026-12-10: "the doors break in 6-8 evenly fractured pieces with real collision and
// weight ... further broken down 1-2 times ... small enough, cosmetic debris without collision and fade away"): each
// leaf now breaks as it comes off into vr_geomod_door_bits_min.._max pieces (Voronoi cells of its own solid, seeded by
// the map and the leaf: vr_geomoddoors_frac.hpp), each a `vr_door_bit` entity drawing its own alias model (made from
// its name everywhere: MP, saves). A piece is SOLID_BBOX (vr_rigid 2, as an explosive box: Box3D keeps Quake's box
// round it as it turns): players and monsters are stopped by it (a player steps onto a low one), rockets burst on it,
// nails and shots hit it; it weighs its volume times its material's density. A blast past vr_geomod_door_bit_damage
// (times its size over 24) breaks it again in vr_geomod_door_rebreak_min.._max (3 a blast at most, none while 128
// pieces stand), up to vr_geomod_door_levels breaks in all; the last break's pieces, and any under
// vr_geomod_door_bit_small, are debris: not solid, meeting only the level, fading after vr_geomod_door_bit_fade. The
// models are made ahead one a frame (a door's first break's once the map runs, a piece's next break's once it is
// made), so a break costs its entities alone. The door's movement's sound is stopped as it comes off (svc_stopsound).
// Leaves of one door don't meet for wayOutTime only; a leaf's own pieces always do (they were seen passing through
// each other). A game without late precaches (AD's progs) still gets whole bodies.
//
// Saves keep it as entities (the inert pieces, the bodies); multiplayer clients get the bodies as any entity (nothing
// of the carved world's journal is needed). The save's qvrworld lines keep accumulated blast damage to standing doors.
#pragma once

#include <glm/vec3.hpp>

#include "Zancle/Container/Vector.hpp"
#include "edict.h"
#include "Zancle/String/String.hpp"

namespace qvr::geomoddoors
{
void appendSaveLines(za::String& out);
void restoreDamage(const za::Vector<za::String>& lines);

inline constexpr int maxPieces = 8; // a group's pieces looked at (Quake's double doors: 2; a few maps' 4)

// Why a group stays on.
enum class Stay : int
{
    No,     // it can come off
    Key,    // it needs a key
    Secret, // a secret door
    Flat,   // no upright panel: a lift, a trapdoor, a bridge, a block
    Small,  // a side under 32 units (a trap's spike)
    Big,    // bigger than vr_geomod_door_size_max
    Count
};
[[nodiscard]] const char* stayName(Stay s);

// A door group as it stands: its master (the owner) and pieces, their box shut (at pos1), its thin axis (0 x, 1 y).
struct Group
{
    int       master{0};
    int       pieces[maxPieces]{};
    int       count{0};
    glm::vec3 lo{0.f}, hi{0.f};
    int       thin{0};
    Stay      stay{Stay::No};
};

// The door groups standing now (not yet off). The server's VM current.
void groups(za::Vector<Group>& out);
// The share of `g`'s frame carved away (0..1) and how many of its points were solid as compiled (0: no frame; then 0).
[[nodiscard]] float frameGone(const Group& g, int* samples = nullptr);

// Why a door came off.
enum class Why : int
{
    Blast,
    Frame,
    Command,
};

// Group `master` off its hinges now (its pieces thrown from `from` at `strength` times vr_geomod_door_throw; Frame: a
// small push away from it); false when it is no group that can come off. The server's VM current.
bool detach(int master, const glm::vec3& from, float strength, Why why, edict_t* activator);

// T_RadiusDamage's blast (blastcarve::blast, the destructible world on): its damage given to the doors near `origin`.
void blast(edict_t* inflictor, const glm::vec3& origin, float damage);
// Once a server frame (VR_ServerFrameEnd): the doors due to come off, the frame checks after a carve.
void serverFrame();
// A frame with no server tick (VR_BetweenTicks): one of the pieces' models that a door near you may need made ahead.
void betweenTicks();

// The self-test's: the bodies made from now on watched, "geomoddoors: bodies at rest (N)" said once all lie still.
void watch(bool on);

// Whether `ent` is a door's body: a broken door's piece (isBit), or a whole one (AD's progs: no late precaches; a game
// saved before the pieces): Box3D makes that of its brushes' convex pieces.
[[nodiscard]] bool isBody(const edict_t* ent);
// doorgrab: Door Debris Weight (vr_geomod_door_weight, 0.05x .. 20x), and a wooden door's density at it (kg/m^3): a
// piece the size of the small crate (32 units a side) weighs what it does (40 kg, props.txt), so a piece weighs by its
// volume, and a broken piece's pieces weigh together what it did.
[[nodiscard]] float weight();
// The share of a wooden crate of its volume a door's piece weighs (vr_geomod_door_hollow, 0.25: a panel, not a block).
[[nodiscard]] float hollow();
[[nodiscard]] float bodyDensity();
// The density of the door's body or piece `ent` (Box3D's densityOf, so its mass everywhere: box3d::propMass):
// bodyDensity times its door's material's (its main texture's: wood 1x, unknown 1.25x, dirt 1.75x, metal 2x, stone,
// brick and rock 2.5x; times the texture's weight mark).
[[nodiscard]] float density(const edict_t* ent);
// The mass (kg) of piece `ent`: its cell's volume (the fracture's own, so a broken piece's pieces weigh together what
// it did) in small crates, times its material's and Door Debris Weight. 0: no piece (Box3D's massSetting).
[[nodiscard]] float bitMass(const edict_t* ent);
// That volume (units^3). 0: no piece.
[[nodiscard]] float bitVolume(const edict_t* ent);
// A light piece's rank for staying when more than vr_geomod_door_bits_light lie about (the highest stay): its size
// (the cube root of its volume, units), more the nearer a player is (8 units' worth beside him, none at 192 units),
// and before all others one a hand has had (the last held first). Exempt: in a hand, or let go of in the last 20 s
// (never picked to fade).
struct Keep
{
    float  score{0.f};
    float  size{0.f};    // units
    float  player{1e9f}; // units to the nearest player
    double held{-1.0};   // when a hand last had it (the server's time; -1: never, or before a load)
    bool   exempt{false};
};
[[nodiscard]] Keep keepOf(const edict_t* ent);
// geomoddoors2: a broken door's piece ("vr_door_bit", vr_geomoddoors_frac.hpp's model). doorgrab: one of three kinds,
// by its size (the cube root of its volume) as it is made. Solid (bitSolid; vr_geomod_door_bit_small or bigger, not
// the last break's): a prop handled as a crate is in every way (the game's VR_DoorBit_Setup: the crate's own set-up),
// breaking again. Light (bitLight; smaller, or the last break's): as a crate's board or a brick -- picked up, force
// grabbed, thrown, never in a player's way; they stay, the lowest ranked (keepOf) fading once more than
// vr_geomod_door_bits_light lie about. Rubble (bitCosmetic; under vr_geomod_door_bit_rubble): seen only, meeting the
// level alone in Box3D, fading after vr_geomod_door_bit_fade. A piece in a hand never fades, and breaks again in the
// hand (the hand lets go). The door leaf it is of (its submodel; a whole body: its model index). Box3D's rule: the
// bodies of one break from different leaves don't meet for wayOutTime (a double door's leaves are made interlocked); a
// leaf's own pieces always do (they are cut from it: they touch, they don't overlap).
[[nodiscard]] bool isBit(const edict_t* ent);
[[nodiscard]] bool bitSolid(const edict_t* ent);
[[nodiscard]] bool bitLight(const edict_t* ent);
[[nodiscard]] bool bitCosmetic(const edict_t* ent);
[[nodiscard]] int  leafOf(const edict_t* ent);
// The main texture (its leaf's biggest face's) of the door `ent` is the body or a piece of; false: no door's body.
[[nodiscard]] bool bodyTexture(const edict_t* ent, char (&out)[16]);
// A door of `texture`'s density multiple (bitDensity's): its material's (as above) times its weight mark
// (texmarksmat, vr_geomodtex.hpp).
inline constexpr float unknownDensity = 1.25f;
[[nodiscard]] float    textureDensity(const char* texture);
// A door's body just made (its first wayOutTime seconds): its way out of its doorway, the box round where it stood
// stretched along its thin axis as far as the world lets it go (4 units the other way; 8 over its top, 4 round its
// sides). Box3D lets go of the level's contacts in it that don't hold it up (its door's grooves, the lintel, the jambs'
// edges it slides along), so it leaves the doorway instead of jamming there. False for any other entity.
constexpr float    wayOutTime = 0.5f; // s
[[nodiscard]] bool wayOut(int num, glm::vec3& lo, glm::vec3& hi);

struct Stats
{
    int       blown{0}, fell{0};  // groups off since the map's load, by a blast and by their frame
    int       fired{0};           // groups whose use ran as they came off
    int       bodies{0};          // bodies made
    int       lastMaster{0};      // the last group off (its master's edict number)
    int       lastBody{0};        // ... its first body
    float     lastFrameGone{0.f}; // the last frame check's share (the last group checked)
    glm::vec3 lastThrow{0.f};     // the last body's velocity as made
    int       bits{0};            // pieces made (geomoddoors2) ...
    int       cosmetic{0};        // ... of which rubble (not solid, fading)
    int       light{0};           // ... of which light (picked up, thrown; doorgrab)
    int       lastPieces{0};      // the last leaf broken: its pieces
    int       rebroken{0};        // pieces broken again
    int       lastRebreak{0};     // ... the last one's pieces
    int       faded{0};           // small pieces faded and gone
    int       silenced{0};        // door pieces whose sounds were stopped as they came off
    glm::vec3 lastBlast{0.f};     // the last blast's origin (blast)
    float     lastBreakMs{0.f};   // the last frame's breaks (their pieces made, their models built), main thread
    float     worstBreakMs{0.f};  // ... the most since the map's load
};
[[nodiscard]] const Stats& stats();

void registerCommands();
void registerClientCommands();

} // namespace qvr::geomoddoors
