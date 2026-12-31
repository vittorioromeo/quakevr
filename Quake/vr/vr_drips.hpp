#pragma once

// vr_drips.hpp -- drops dripping off things: water (and slime) off what was in it once it is out, and blood off wounded
// living monsters (vr_drips, vr_gore_wound_drips; archive/ROUND24.md, "Water drips"). One drip source a thing, of one liquid,
// its drops the gore's (gore::dropFrom: a trace down, the falling particle, its landing later) in the liquid's colour:
// blood lands as the gore's drops do (specks, a mark now and then, a drip heard); water and slime land as `landed` here
// (a few tiny specks, a soft rate-limited drip, no decal), into a liquid on the way a ripple.
//
// Wetness, 1 soaked .. 0 dry, for every alias model the client has (monsters, corpses, gibs, props, dropped weapons;
// looked at ten times a second: its box's bottom in water or slime) and for your own body, hands, held and holstered
// weapons (each frame): 1 while in the liquid, the waterline it came up to kept (a thing half in drips under it). Out of
// it, it dries in vr_wounds_wet_time (faster moving: vr_drips_dry_motion) and drips vr_drips_rate * wetness^vr_drips_curve
// drops a second from points under the waterline: a model's downward-facing triangles there (wounds::dripPoint), a
// gun's barrel towards its muzzle, a hand, your body's lower part (none close under the eyes; vr_drips_view of the
// rate). Swinging a wet weapon or hand fast throws drops off it (vr_drips_fling). Lava dries at once; nothing drips in
// or under a liquid.
//
// In the rain (vr_weather.hpp; where it falls through a thing's top, rainmap::rainsAt) each grows wet all over in
// vr_drips_rain_time seconds, to vr_drips_rain at most (less than a swim's, and less in a thin rain), and stays so; under
// a roof it dries in vr_drips_rain_dry. What a swim left wetter dries down to it first. No rain: nothing of this.
//
// A wounded monster (vr_gore_wound_drips; nothing with vr_gore 0) drips blood from where it was hit (its last four
// wounds, bound to its model as drawn: bloodstream::anchorPoint, a ragdoll's too) all the while its health is under
// vr_drips_blood_health of full: vr_drips_blood_rate times (vr_drips_blood_min + the rest times the share lost), more for
// a couple of seconds after a hit (vr_drips_blood_hit); out of sight it waits (10 s, then forgotten); its corpse drips on
// for vr_drips_blood_ragdoll s, tapering. Everything shares one budget: vr_drips_max drops a frame, round robin.

#include <glm/vec3.hpp>
#include <glm/vec4.hpp>

struct entity_s;

namespace qvr
{
class SeatStep;
class WorldStep;
} // namespace qvr

namespace qvr::drips
{

// A drop's liquid (gore::dropFrom's `liquid`).
enum class Liquid : int
{
    Blood = 0,
    Water = 1,
    Slime = 2
};

// Once a frame (vr_view.cpp, after the wounds): the wet things looked at, dried, their drops; the wounded's.
// `head`: the eyes (your own drops none close under them).
// For each local player (`own`, their eyes `head`): their own hands, body and weapons; with the frame's `world` step
// (null in the other passes) the world's things and the wounded too.
void frame(const SeatStep& own, const WorldStep* world, const glm::vec3& head);

// A wound event received (vr_wounds_net.cpp parseEvent; the QC's VR_Wound_Hit): entity `num` hit at `org` for `amount`
// (wounds Kind `kind`): a living monster's wound drips while it is hurt.
void onWound(int num, const glm::vec3& org, int amount, int kind);

// How wet `e` is (1 soaked .. 0 dry; 0 if not tracked): the wet coat's shine is derived from it each frame (wounds
// wetCoat), so whatever sets the wetness (a load too) sets the shine.
float wetOf(const entity_s* e);

// `e` removed on the server (wounds' KindClear): its wetness forgotten (a new thing in the slot starts dry).
void forget(const entity_s* e);
// Bleeding starts at parse time. Retire it in that same order, independent of the paint budget.
void forgetBleeder(int num);

// A water or slime drop from `dropFrom` landing at `where` (normal `normal`), `color` its: specks (vr_drips_splash) and
// a soft drip heard (vr_drips_volume).
void landed(int liquid, const glm::vec3& where, const glm::vec3& normal, const glm::vec4& color);

// A blood drop of the gore's landed (the test's: blood still lands as blood).
void noteBloodLanding();

// How wet the wettest of your own is (body, hands, weapons): the rain test's.
[[nodiscard]] float ownWet();

// All gone (a new map, vr_drips 0).
void clear();

// A saved game keeps what is wet (2026-11-15: a load had everything dry): SaveData_Fill's "// qvrwet <what> <num>
// <hand> <wet> <waterline> <liquid>" lines (valid until the next call); VR_ReadSaveInfo reads a save's (readSaveLines),
// its load takes them (onLoadGame, VR_OnLoadGame), and each is given back as the load's map shows it (a model by its
// entity number; your body, hands, held and holstered weapons by what they are), drying on from there.
[[nodiscard]] const char* saveLines();
void                      readSaveLines(const char* text);
void                      onLoadGame();

// vr_drips_info, vr_drips_soak, vr_drips_test, vr_drips_bleed_test.
void registerCommands();

} // namespace qvr::drips
