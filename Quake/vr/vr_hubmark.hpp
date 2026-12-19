// vr_hubmark.hpp -- the hub's chosen campaign, shown on its pillar by a ray of light (hubmode; his pick, 2026-12-19, over
// a flame and the SELECTED label).
//
// The map says where: an info_null on each campaign lectern's top (vrstart_gen.py, build_entities), `_vr_mark` "ray" and
// `_vr_choice` the campaign it stands for (vr_activestartpaknameidx's value; 100 Arena Mode, VR_HUB_ARENA). The ray: a
// soft warm beam from the pillar up to the sky, where it has faded out (hubselect), a glow at its foot and its light. The
// chosen one's button stays in as well: buttons.cpp VR_Buttons_ChoiceFrame.
// The chosen pillar's grows in fast and smooth, the one before dies down; a map just loaded (or a saved game) has it lit
// already. Client-side: the server only tells which campaign is chosen (STAT_QVR_HUBCHOICE), so a co-op guest sees the
// host's choice.
//
// A hub button that can't be used now has its embers out: the texture "hubstoneoff" instead of its own (hubbutton's; on
// every hub button's unseen back, so the map has it loaded). Which: the buttons under a greyed label
// (worldtext::WorldText::greyed: VR Calibration without a headset, as each client has it; a campaign not installed, as
// the server has it). VR_OffButtonTexture, asked by r_world.c's R_AddBModelPassCalls.
#pragma once

namespace qvr
{
class SeatCtx;
}

namespace qvr::hubmark
{

// What the hub's teleporter starts now (vr_activestartpaknameidx; VR_HUB_ARENA: Arena Mode), as the server has it; -1:
// not in the hub (a joined game's server said nothing yet).
[[nodiscard]] int chosen();
// The same for this machine's own server alone, as its game code asks: -1 off the hub.
[[nodiscard]] int chosenHere();

void init(); // vr_hub_mark

// Once a frame for each local player (vr_view.cpp): the marks' growth, their light in his view.
void frame(const SeatCtx& ctx);

// The scene's translucent pass, each view: the rays.
void drawTranslucent();

} // namespace qvr::hubmark
