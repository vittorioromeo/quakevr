// vr_permanent.hpp -- permanent entities (docs/vr-port/TOOLGUN.md, "Permanent entities"): what the toolgun spawns with
// its panel's Permanent switch on (vr_toolgun_permanent) is also written to a companion file for the map, and every
// load of that map (a new game, a changelevel, a loaded save, a multiplayer server) spawns the file's entities with the
// map's own. The files ship with the game: quakevr/permanent/<game>/<map>.ent (<game> the folder the map came from:
// id1, hipnotic, ad...), entity-lump blocks as a map's, each with its "_permanent" number (a key the map parser skips).
//
// A loaded save keeps its own copies (they are its edicts): its "// qvrperm" lines say which edicts are which entries
// and the highest entry the game knew, so an entry added to the file since the save is spawned once and one taken or
// broken in that game is not made again. With the toolgun out each one has a "permanent" label (VR: over the eye's
// image; flat screen: the 2D pass); the toolgun's Remove takes it out of the file too.
//
// The format is generic: a block is a map entity's keys, spawned as a live spawn (box3d::runLiveSpawn: an item placed
// at once, a torch kept an entity). What the toolgun records of a spawn is its spawn keys (classname, origin, angles,
// its model and float keys) and, for a class whose look is set after its spawn function (a rope's, a pole's), the
// fields that hold it (keptFields in vr_permanent.cpp). A new kind (a monster: its armour and infection; a runtime
// brush: its box and textures, vr_brushes.cpp) is a line there or a key its spawn reads: TOOLGUN.md says how.

#pragma once

#include <glm/vec3.hpp>
#include "q_defs.h"
#include "progs.h"

namespace qvr::hands
{
struct State;
}

namespace qvr::permanent
{

// What the toolgun gave the spawn function (box3d::spawnClass's arguments): recorded as the entity's keys.
struct Spawn
{
    const char* classname{""};
    glm::vec3   origin{0.f};
    glm::vec3   angles{0.f};
    const char* model{nullptr}; // given to its spawn function (a rock's, a brick's): its "model"
    const char* key{nullptr};
    float       value{0.f};
    const char* key2{nullptr};
    float       value2{0.f};
    float       weaponFlags{0.f};
};

// The toolgun made `e` from `s` with the Permanent switch on: it is written to the map's file (true), or why not is
// printed (a monster: not yet; no map). The server's VM current.
bool record(edict_t* e, const Spawn& s);

// The toolgun's Remove is taking entity `num`: a permanent one is taken out of its file too (true).
bool removing(int num);

// Entity `num` is one of the file's (its entry's number, 0 not).
[[nodiscard]] int entryOf(int num);

// An edict freed (vr_builtins.cpp onEdictFree): no longer the entry's.
void forget(int num);

// The map's companion entities spawned (sv_main.c SV_SpawnServer, right after the map's own: their models precached
// with the map's); in a save's load, before its edicts replace them.
void spawnMap();

// A save's lines: written with it (SaveData_Fill), read before its load (VR_ReadSaveInfo), used after it
// (VR_OnLoadGame: the entries the save never knew spawned).
[[nodiscard]] const char* saveLines();
void                      readSaveLines(const char* text);
void                      restoreAfterLoad();

// The labels, with the toolgun in a hand: in a headset (toolgun::frame), over the eye's image; flat screen, in the
// seat's 2D pass with the coop markers (gl_screen.c VR_PermanentLabelsDraw).
void labels(const hands::State& s);
void drawFlat();

// The physgun let go of entity `num` (vr_toolgun_physgun.inc dragEnd): a permanent one's entry gets its origin and
// angles once it has come to rest (a frozen one at once, a dropped one where it lands; settling() meanwhile).
void               moved(int num);
[[nodiscard]] bool settling();
// Once a host frame (vr_main.cpp).
void frame();
// The scene's opaque pass (vr_text3d.cpp VR_DrawSceneOpaque): vr_toolgun_permanent_loadtest's look at the frame drawn.
void drawCheck(int seat);
// vr_toolgun_permanent_list, vr_toolgun_permanent_test, vr_toolgun_permanent_loadtest.
void registerCommands();

// The companion file's path for a map ("e1m1") as this game finds it: quakevr/<vr_toolgun_permanent_dir>/<the game
// folder the map's .bsp comes from>/<map>.ent (the server's, and a joining client's map check: vr_mapcheck.cpp).
void companionPath(const char* map, char* out, int size);

} // namespace qvr::permanent
