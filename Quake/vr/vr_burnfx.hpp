// vr_burnfx.hpp -- what burning growth sounds and looks like (burnfx, his VR note 2026-12-12 17:02: "it would be nice
// to have like a burning sound and maybe a tiny bit of smoke particles when I burn grass by using a handheld torch"): a
// crackle, a catching whoosh, thin smoke and a few embers where grass (vr_grassburn.cpp), hanging moss
// (vr_amb_moss.cpp) and cobwebs (vr_amb_webs.cpp) burn now.
//
// Each of them tells what has just caught (lit): where, and how much. That feeds at most FRONTS burning fronts, each a
// heat that dies away in a second or two and a place that follows what catches; a front is one looping sound (its
// volume its heat) and a few particles a second from the last spots that caught. Never one per blade, strand or thread:
// a field set alight costs what a tuft does. A small patch is all but silent.
//
// What was burnt already (a saved game's, a chunk grown again, a brazier's under the moss as you come in sight of it)
// is not told, so nothing sounds. Client-side, from what every client sees (as the burns are): nothing is sent.
#pragma once

#include <glm/vec3.hpp>

namespace qvr::burnfx
{

inline constexpr int FRONTS = 2; // fires heard and smoking at once (the nearest fires join into one)

// Something caught fire at `at`: `amount` in burnt grass cells' worth (8 x 8 units; a moss strand about half, a cobweb
// about ten). Cheap: a few additions.
void lit(const glm::vec3& at, float amount);

// Server only. No sample is taken from client effects or the listener's sound state.
enum class Source
{
    Blast,
    Flame,
    Lighter
};
[[nodiscard]] bool serverTick(bool present);
void               serverSource(const glm::vec3& at, Source source);
[[nodiscard]] bool touches(const glm::vec3& at);

// burnall (his words 2026-12-13: "The new grass burning effects are awesome, can you make the moss and cobweb also use
// that same effect?"): the one fire's timing, the grass's (vr_grassburn.cpp), the hanging moss's and the cobwebs'. Its
// look is the shaders' one piece (vr_glsl.h QvrFireClock, QvrFireLight). Nothing in it is random: the same flame burns
// the same way on every machine.
inline constexpr float FRONT_LOBES = 0.22f; // seconds the front is ahead or behind, by lobe (5 cells wide)
inline constexpr float FRONT_CELL  = 0.07f; // ... and by cell
// (a cobweb, thin and dry, and a hand or two across: a thread is gone in a fifth of a blade's time, and the front
// crosses it at under half the grass's speed: at the grass's the fire was across the web before its first thread had
// gone, the whole web orange at once, no front to see)
inline constexpr float WEB_TIME   = 0.2f;  // a cobweb's thread: this share of fireTime()
inline constexpr float WEB_SPEED  = 0.45f; // a cobweb's front: this share of fireSpeed()
inline constexpr float WEB_UNEVEN = 0.11f; // seconds a web's front is uneven by (the web shader's patches and texels)

// A cell's own noise, -0.5..0.5 (the ragged edge of a burn and of a fire's front).
[[nodiscard]] float cellNoise(int gx, int gy);
// Whether a fire is shown at all (Graphics > Ambient > Burning Glow over 0; at 0 what burns is burnt at once).
[[nodiscard]] bool fireShown();

// burncost (vr_burnfx_seats_test): what a splitscreen seat's view last drew of the moss or of the webs, and by which
// clock: both seats must see the same fire (ambmoss::seatDraw, ambwebs::seatDraw).
struct SeatDraw
{
    int   frame{-1};  // host_framecount of that draw
    float clock{0.f}; // the fire's clock then (cl.time)
    int   drawn{0};   // the strands drawn (the webs: their vertices)
    int   alight{0};  // moss: the strands alight on the map (the views share them); webs: the vertices alight
};
// The fire's light, times (the Burning Glow setting, 0..4): the shaders' `glow`.
[[nodiscard]] float fireGlow();
// Units a second the fire's front spreads from where it was lit (vr_grass_burn_spread; 0: everything at once).
[[nodiscard]] float fireSpeed();
// Seconds a piece (a cell of grass, a strand of moss) is alight once the front has reached it (vr_grass_burn_time).
[[nodiscard]] float fireTime();
// When the front reaches a piece `d` units from where the fire was lit, seconds from now (0 or more): d / fireSpeed(),
// uneven by the piece's 8-unit cell (gx, gy): value noise 5 cells wide (the lobes) plus the cell's own; the unevenness
// grows in over the first cells (the middle catches at once).
[[nodiscard]] float frontWait(float d, int gx, int gy);

void prepare(); // its sounds precached (a map's load)
void init();    // vr_burnfx_info, vr_burnfx_test
void frame();   // once a host frame: the sounds and the particles; nothing while nothing burns

// For the test and vr_burnfx_info: the fronts alight, the loudest one's level (0..1), the loops playing; counted since
// the map's start: the smoke puffs, the embers, the whooshes, the amount told; and the most a frame() took.
struct Stats
{
    int    alight{0};
    float  level{0.f};
    int    voices{0};
    int    puffs{0};
    int    embers{0};
    int    whooshes{0};
    float  told{0.f};
    double mostMs{0.0};
};
[[nodiscard]] Stats stats();
void                clear(); // every front out, the counts zero

void testInit();  // vr_burnfx_test (vr_burnfx_test.cpp)
void testFrame(); // its steps, once a host frame

} // namespace qvr::burnfx
