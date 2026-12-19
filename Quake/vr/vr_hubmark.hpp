// vr_hubmark.hpp -- the hub's chosen campaign, shown on its pillar (hubmode; his words 2026-12-19: "either a ray of light
// or flame smoothly but quickly appearing on top of it, instead of a boring "selected" label").
//
// The map says where and how: an info_null on each campaign lectern's top (vrstart_gen.py, build_entities), `_vr_choice`
// the campaign it stands for (vr_activestartpaknameidx's value; 100 Arena Mode, VR_HUB_ARENA) and `_vr_mark` its look:
//   "flame": one of the hub's own fires (progs/flame2.mdl, the braziers'), its tongues and its light;
//   "ray": a ray of light standing on the pillar (vr_lootbeams.hpp's pillar, warm and tall), its light.
// The chosen pillar's grows in fast and smooth, the one before dies down; a map just loaded (or a saved game) has it
// burning already. Client-side: the server only tells which campaign is chosen (STAT_QVR_HUBCHOICE), so a co-op guest
// sees the host's choice.
#pragma once

#include <glm/vec3.hpp>

struct entity_s;

namespace qvr
{
class SeatCtx;
}

namespace qvr::hubmark
{

// What the hub's teleporter starts now (vr_activestartpaknameidx; VR_HUB_ARENA: Arena Mode), as the server has it; -1:
// not in the hub (a joined game's server said nothing yet).
[[nodiscard]] int chosen();

void init(); // vr_hub_mark

// Once a frame for each local player, with the view's other effects (vr_view.cpp), before fireparticles::frame: the
// marks' growth, the flame's model and light in his view; its tongues, the whole world's, with `shared` (once).
void frame(const SeatCtx& ctx, bool shared);

// The scene's translucent pass, each view: the rays.
void drawTranslucent();

// VR_AliasPreTransform (as walltorch::stretch): a mark's flame's own scale, finer than Ironwail's sixteenths.
[[nodiscard]] bool stretch(const entity_s* e, glm::vec3& k);

} // namespace qvr::hubmark
