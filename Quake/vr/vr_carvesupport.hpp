// vr_carvesupport.hpp -- attachfall: what a map mounts on its walls and stands on its floors goes when a carve takes
// the solid it was on (his words 2026-12-12: "drilling (or blasting) the wall behind a wall torch doesn't make the
// torch fall"; a pedestal destroyed "leaves the flame floating in midair").
//
// - Items (at a world's first use): the map's entities that are mounted lights with a model, from its entity lump (the
//   same on a server and on a remote client): a classname beginning "light_torch" is mounted on a wall (the nearest
//   solid round it, sideways), one beginning "light_flame" stands on what is under it. Each keeps a few points inside
//   that solid, as compiled (a wall torch's: behind its flame and behind its stick's foot; a flame's: under it).
// - Gone: one of an item's points no longer solid in the carved world (carvedecor::supportGone: the point inside a
//   carved box and open there). Looked at only when the carved world changes, and only the items the changed cells
//   reach (a cells::Subscriber, vr_worldcells.hpp): no scan a frame, nothing with no carve.
// - What follows, each side from the same carved world (nothing of its own sent or saved; a saved game's load and a
//   remote client's replica give the same):
//     the server: the game's VR_Fire_SupportGone, once an item -- a wall torch still on its wall comes off and drops as
//       the prop it is when taken (its mount's detach rule: vr_mount, vr_walltorch), a static flame's fire spot is
//       marked out (it burns nothing; told again after a load, whose spawns make the spots anew);
//     the client: a static flame (or a static torch: vr_walltorch 0) there is drawn no more (ENTALPHA_ZERO: its fire
//       particles, dynamic light and wobble go with it), its crackle silenced, a puff of smoke and a hiss as it goes
//       out in play;
//     the light: the map light at the item goes out, the room relit (vr_lightfixtures.cpp asks gone()).
//   A reset of the carved world (a debug command's) gives the flames' looks and the lights back; the torches stay where
//   they fell and the fire spots out until the map starts again.
#pragma once

#include <glm/vec3.hpp>

namespace qvr::carvesupport
{

// The map's item at `origin` (a light entity's: within a unit); -1: none. Main thread; the items found if not yet.
[[nodiscard]] int itemAt(const glm::dvec3& origin);
// The items the carved world's changes reach looked at again (main thread; cheap with none); true if one changed.
bool refresh();
// Whether item `item`'s support is gone, as of the last refresh.
[[nodiscard]] bool gone(int item);

// Once a server frame (VR_ServerFrameEnd): the game told of each item gone since.
void serverFrame();
// Once a client frame (VR_UpdateDevices' world step): the static flames put out or lit again, every seat's.
void clientFrame();

// The self-test's view of an item.
struct ItemView
{
    glm::vec3 origin{0.f}, into{0.f}, point{0.f}; // (point: its first support point)
    bool      wall{false};
    int       points{0};
    bool      gone{false};
};
[[nodiscard]] int count();
// The map's fire spots (its static flames that burn you) still burning, as the game said when last told of an item
// gone (-1: not told yet).
[[nodiscard]] int burningSpots();
bool              view(int item, ItemView& out);

// vr_carve_support (Debug > World), vr_carvesupport_test (vr_carvesupport_test.cpp).
void registerCommands();
void registerTestCommands();

} // namespace qvr::carvesupport
