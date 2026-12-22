// vr_lootbeams.hpp -- loot beams (vr_lootbeams; archive/ROUND22.md, "Loot beams"): a soft pillar of light rising from
// the middle of a thing lying about to pick up, as Diablo's and Path of Exile's, so loot stands out among the corpses
// and gibs. The switches are settings (vr_lootbeams, a toggle per category: vr_lootbeam_<category>); the look and
// timing are tuning constants (vr_lootbeam_hue_<category>, opacity, length, ...: Tunables > Graphics > Loot Beams):
// weapons (dropped, thrown, a map's; the expansions' and Arcane Dimensions' guns, the crossbow: any weapon prop) and
// magazines fuller than vr_lootbeam_mag_min on by default; ammo, health, armour, power-ups, keys and runes, backpacks
// off. Never while held, holstered (both drawn by the view, not lying about), carried (the server says so:
// vr_server.cpp lootByte) or moving (thrown, falling, flying home): it fades in once the thing has lain still
// vr_lootbeam_settle seconds. It fades out as your head comes near it (vr_lootbeam_near), and far away if wanted. A
// dropped toolgun (a weapon prop drawn as progs/v_toolgun.mdl) has its own hue and a longer beam
// (vr_lootbeam_hue_toolgun, vr_lootbeam_toolgun_length: magenta, twice as high), found among many weapons.
//
// Cost: the things are found once a frame (the visible entities), each eye draws all the beams in one draw: two soft
// crossed shells turned towards the eye about the vertical (a core and its glow) and a small flare at the base, 42
// vertices a beam.

#pragma once

#include "vr_gfx.hpp"

#include <glm/vec3.hpp>

#include "Zancle/Container/Vector.hpp"

namespace qvr
{
class SeatStep;
}

namespace qvr::lootbeams
{

void init(); // vr_lootbeams_report, vr_lootbeam_test

// A pillar of light's vertices (42, gfx::Shade::SoftEdge, added to the scene), for the view at `eye` (camera `right`,
// `up`): two shells turned towards the eye about the vertical (a core `half` wide each side and a glow three times as
// wide and dimmer), each fading in from just under `base`, brightest a little above it, then fading out up its
// `length`; and a flare round `flare`. `light`: its brightness (0..1). A loot beam's; the hub's ray (vr_hubmark.cpp).
struct Pillar
{
    glm::vec3 base{0.f};
    glm::vec3 flare{0.f};
    glm::vec3 color{1.f};
    float     light{1.f};
    float     length{0.f};
    float     half{0.f};
};
void appendPillar(za::Vector<gfx::Vertex>& out, const Pillar& p, const glm::vec3& eye, const glm::vec3& right, const glm::vec3& up);

// Each player's beams found (VR_SetupViewEntities).
void frame(const SeatStep& own);
// The scene's translucent pass (VR_DrawSceneTranslucent), each view: the beams.
void drawTranslucent();

} // namespace qvr::lootbeams
