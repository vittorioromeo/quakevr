// vr_amb_webs.hpp -- cobwebs (ambwebs; his request 2026-12-05: "Cobwebs: in concave corners (wall-wall-ceiling), door frames
// and between close beams on dark/old textures ... translucent strands ... faint, catching the flashlight. They tear when
// you, a monster or a projectile passes through ... burn with fire"; docs/vr-port/archive/ROUND26.md, "ambwebs").
//
// - Placed once a map (prewarm, or the first draw), deterministic per map: the world's face corners are gathered with the
//   faces meeting at each; a corner where a ceiling and two walls meet (concave: short traces from just inside it hit all
//   three) gets a corner web across it, the top corner of an opening (a ceiling and a jamb, the wall's face turning away)
//   a door-frame web, a ceiling's edge with a facing wall 12..64 units across (close beams, a narrow gap) a hanging
//   sheet. Only where it is dark enough (the baked light there; old stone, wood and brick or a dark texture allow more
//   light than clean metal and tech), then by a hash of the map and the corner against the density, kept apart.
// - Drawn in the translucent pass (after the particles: VR_DrawSceneTranslucent) as one draw: every web near enough
//   built on the CPU once a frame as a few triangles (a small grid: they sag, sway and flutter), lit per vertex by
//   the baked light at its light styles' levels and the dynamic lights (a spot's cone: your torch lights only what is
//   in its beam), from an atlas of webs drawn at start from the Quake palette's greys: corners and beam gaps at several sizes, a
//   web given the one its size needs at vr_amb_webs_texels pixels a unit, the same along and across (cobwebres); door
//   frames their one old picture.
// - Torn by what passes through (you, your hands, monsters, shots, impacts): a hole where it went, the pieces round it
//   flutter (vr_amb_webs_flutter) then hang; burnt by explosions and flames (a quick glow, then gone). Client state,
//   from what this client sees (MP: the same on every client that saw the same things); a new map starts whole.
// - Cut (webcut, his words 2026-12-05: "Cutting the moss is really cool ... Could we do something similar for grass and
//   cobwebs?"): a held blade (VR, or the flat screen's melee swing) faster than vr_amb_webs_cut_speed cuts the threads
//   it crosses: a slit along its path, the threads near it slack (they droop and sway from their other anchor), loose
//   pieces drifting down and fading; through a web's middle it tears open. You, your hands and slow monsters press a
//   web: it stretches, then the pressed threads snap (vr_amb_webs_body_stretch). The damage is kept for the map (a
//   rebuild, Off and on: put back), not saved. The flies near a fresh tear scatter.
// - vr_amb_webs_test, vr_amb_webs_info, vr_amb_webs_goto; Debug > Ambient > Cobwebs.
#pragma once

#include "Zancle/Base/IntTypes.hpp"
#include <glm/vec3.hpp>
#include "vr_burnfx.hpp"

struct qmodel_s;
namespace qvr::ambwebs
{
// Server only: check local placement around a fuse, independent of streamed client effects.
[[nodiscard]] bool serverContact(qmodel_s* world, const glm::vec3& at, const glm::vec3& source, float reach);


// A vertex of the ambient effects' one program (glprogs.ambwebs): world position, atlas uv, colour (rgb lit, a alpha).
// burnall: and a burning web's fire there: the seconds since the fire's front passed it (under 0: still to come; -1000:
// nothing burns: a whole web, a cut piece, a fly).
struct Vertex
{
    float  pos[3];
    float  uv[2];
    za::U8 rgba[4];
    float  fire{-1000.f};
};

void init();     // commands (once at client init)
void prepare();  // the map's webs placed now (VR_NewMap prewarm)
void shutdown(); // the GL objects freed (video shutdown)
// The translucent pass (VR_DrawSceneTranslucent): the webs, then the flies (vr_amb_flies.cpp, through drawVertices).
void drawTranslucent();
// An explosion (burn) or a shot's impact at `pos` (cl_tent.c): the webs within `radius` burnt, or torn where it hit.
void hit(const glm::vec3& pos, float radius, bool burn);
// A pocket flame must reach the web itself, not just its bounding sphere.
void touchFlame(const glm::vec3& at, float radius);
// A hitscan shot's line (a pellet's tracer line, vr_weaponfx.cpp parseTracer; a beam, cl_tent.c CL_ParseBeam): every
// web it goes through torn there (cutburn). The webs torn.
int shotLine(const glm::vec3& from, const glm::vec3& to);
// Once a frame (vr_view.cpp, the hands posed): your hands tear the webs they go through.
// Called before vr_grasshands.cpp's frame (the blades' points wanted from it).
void handsFrame(bool valid, const glm::vec3& off, const glm::vec3& main);
// webcut: the webs torn, cut or snapped in the last moment (vr_amb_flies.cpp: the flies near one scatter); the count.
int recentTears(glm::vec3* out, int room);
// Your hands this frame (vr_amb_flies.cpp: they scatter the flies); false if not posed.
bool handPositions(glm::vec3 out[2]);
// vr_amb_webs_test's steps, once a host frame.
void testFrame();
// Debug > Ambient > Cobwebs: its status lines (0 the map's webs, 1 drawn and cost, 2 torn and burnt).
[[nodiscard]] const char* pageLine(int line);

// For vr_amb_flies.cpp: the program bound with the atlas and these vertices drawn as triangles (blended, no depth
// write); the atlas cell of a round speck (uv 0..1 in it mapped by cellUv).
void                 drawVertices(const Vertex* v, int count);
void                 cellUv(int cell, float u, float v, float out[2]);
inline constexpr int CELL_SPECK = 0;

} // namespace qvr::ambwebs

namespace qvr::savefx
{
struct Writer;
struct Reader;
} // namespace qvr::savefx

namespace qvr::ambwebs
{
// savefx (vr_savefx.cpp): every damaged web's damage (built or kept) into a saved game, by key; back into the kept list
// (after the client's clear, before the loaded map's build: the build puts it back). `shift` moves the saved cl.time
// to the loaded game's. loadFx false: the section was cut short.
void saveFx(savefx::Writer& w);
bool loadFx(savefx::Reader& r, float shift);
// vr_savefx_test: a hash of the built webs' damage (keys, tears, burns, cut lines), the webs damaged, and damage done
// to the `n` webs nearest `at` (torn, cut off its middle, cut through, burnt in turn; the number done).
[[nodiscard]] za::U64 damageHash();
[[nodiscard]] int     damagedCount();
int                   testDamage(const glm::vec3& at, int n);
// geomodphys (vr_carvedecor.hpp): the webs left out because a carve took an anchor's surface; the webs (all, and the
// shown) within r of p, the first's centre (vr_geomodphys_test).
[[nodiscard]] za::U32 carvedWebsLeftOut();
void                  websNear(const glm::vec3& p, float r, int& all, int& shown, glm::vec3* first = nullptr);
// vr_burnfx_test: the whole web nearest `from` whose middle `ok` takes (false: none), and whether the one there burns.
[[nodiscard]] bool pickWeb(const glm::vec3& from, bool (*ok)(const glm::vec3& at), glm::vec3& centre);
[[nodiscard]] bool webBurns(const glm::vec3& centre);
// burncost: seat `seat`'s view's last draw (vr_burnfx.hpp SeatDraw); every whole web within `radius` of `view` set on
// fire where it is nearest it (the count).
[[nodiscard]] burnfx::SeatDraw seatDraw(int seat);
int                            burnNear(const glm::vec3& view, float radius);
} // namespace qvr::ambwebs
