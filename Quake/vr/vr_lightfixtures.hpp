// vr_lightfixtures.hpp -- geomodlights: a light fixture blasted away switches its lights off, the room round it relit
// darker by the world's relight (vr_worldrelight.cpp) and the brushes' bake (vr_brushlight.cpp).
//
// - Fixtures (at a world's first use): the world's surfaces with a light texture (a name with "light" or "lite" in it,
//   no liquid, no sky). A light entity belongs to each such surface it faces within vr_geomod_lights_reach units (id's
//   maps put a point light just off each lamp); an ericw "_surface" template's light belongs to the surface it was made
//   at (vr_brushlight.cpp makes those, one a surface). A wall torch's or a standing flame's own light is held by what
//   the torch or the flame is mounted on (attachfall, vr_carvesupport.hpp): out when a carve takes that. A light with
//   neither never goes out.
// - Destroyed: a few points of each fixture surface (its middle, and towards its corners) tested against the carved
//   world: a point inside no promoted box is the world's surface still drawn; inside one, a runtime piece's face must
//   lie there (on its plane, facing the same way). A light goes out once vr_geomod_lights_broken of its fixtures'
//   points are gone; checked each time the boxes or the brushes change (and after every reset).
// - Derived from the carved world alone: a saved game's load, a remote client's replica and the server switch the same
//   lights off from the same boxes and pieces (nothing of their own sent or saved).
// - skylight: what is left in place of a lamp whose lights are all out no longer glows: a runtime piece's face on such
//   a fixture's surface is drawn with the texture's unlit twin (unlitTwin: the same texels, all of them lit by the
//   lightmap), the pieces there made again when a fixture goes dark or comes back (brushes::retexture). A lamp only
//   chipped, its light still on, keeps its glow.
#pragma once

#include <glm/vec3.hpp>

#include "Zancle/Container/Vector.hpp"

struct texture_s;

namespace qvr::lightfixtures
{

// Forget the fixtures and the lights' state (a new world, a load): every light lit again at the next update.
void reset();
// carvefast6: the current world's fixtures found now if not yet (main thread; the relight's frame at a map's start: a
// map of many lights took a millisecond or two of its first carve's frame). Nothing else changes: update decides.
void prepare();
// Main thread, the bake and the relight stopped (vr_worldrelight.cpp frame): the fixtures found if not yet, then (when
// the carved world changed since the last) each light with fixtures switched off or on as they are now
// (brushlight::setLightOff). The lights switched this call into `changed`; true if any.
bool update(za::Vector<int>& changed);
// A light out, or one forced off or on not yet switched (the relight's frame goes on with no carve).
[[nodiscard]] bool busy();
// The lights switched off or dimmed now (shootlights: lamps shot out; their origin and reach: the relight keeps the
// surfaces in it relit).
struct Off
{
    glm::dvec3 origin{0.0};
    double     reach{0.0};
};
[[nodiscard]] const za::Vector<Off>& offLights();
// skylight: a fixture surface all of whose lights are out (its plane, outward; its bounds).
struct Dark
{
    glm::dvec3 normal{0.0, 0.0, 1.0};
    double     dist{0.0};
    glm::dvec3 lo{0.0}, hi{0.0};
};
// Whether a texture's name makes its surfaces fixtures ("light", "lite"; no liquid, no sky). Any thread.
[[nodiscard]] bool lightTexture(const char* name);
// The dark fixtures now (main thread; update keeps it). onDark: whether a face with middle `p` facing `n` lies on one
// of `dark` (any thread: the list's own data only).
[[nodiscard]] const za::Vector<Dark>& dark();
[[nodiscard]] bool                    onDark(const za::Vector<Dark>& dark, const glm::dvec3& p, const glm::dvec3& n);
// The twin of world texture `t` without its glow (main thread; made at its first use); null: `t` doesn't glow.
[[nodiscard]] ::texture_s* unlitTwin(::texture_s* t);
[[nodiscard]] bool         isTwin(const ::texture_s* t); // (whether `t` is such a twin)

// Light `light`'s fixtures: their number; the first one's middle and outward normal (tests).
int fixtureOf(int light, glm::dvec3& centre, glm::dvec3& normal);

// vr_light_fixtures (Debug > World, the relight's rows), vr_lightfixtures_test (vr_lightfixtures_test.cpp).
void registerCommands();
void registerTestCommands();

} // namespace qvr::lightfixtures
