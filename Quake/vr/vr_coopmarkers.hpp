// vr_coopmarkers.hpp -- the other players' markers (vr_coop_markers; his item 14 of 2026-11-28, docs/vr-port/SPLITSCREEN.md
// section 37): in co-op (splitscreen seats or online; never in deathmatch) each other player seen in view gets a marker in
// his colour over his head: a small arrow down to him, his name and his distance in units. A player in the view's field
// but behind a wall (a line of sight through the world's hull) gets the same marker dimmed (vr_coop_markers_hidden 1, the
// default) or an edge arrow (0); one out of view an arrow at the view's edge pointing toward him, with his name and
// distance. Flatscreen: drawn in each seat's 2D pass over its tile's view (VR_CoopMarkersDraw). In a headset: over the
// eye's image with the overlay texts (text3d's queueOverlay: never in a wall), at most vr_coop_markers_vr_dist away, as
// large on screen at any distance; out of a vr_coop_markers_vr_cone around where he looks, the arrow on that cone's edge.
// One placement for both (place): the view's frame and its field (the flat view's fov, the headset's cone).
// Where a player is: his entity while the server sends it (in this client's sight), else his place as the server last
// sent it (QVR_SVC_PLAYERPOS3, VR_WritePlayerPositions: every client, vr_coop_markers_sendhz a second, never in
// deathmatch; cl.qvr_playerpos, so each seat's own and cleared with each map).
#pragma once

struct client_state_s;
namespace qvr::coopmarkers
{
// PLAYERPOS3 uses the high bit of the slot byte for a revivable teammate.
inline constexpr int downBit = 0x80;

// VR_ClientInit: the report and the test's commands.
void init();

// Once a frame (vr_main.cpp, after text3d::clear): in a headset, the markers queued for this frame's eyes; the test's step.
void frame();

// Positions for the receiving seat. Older demo records include appearance.
void parse(client_state_s& recipient, int subcmd);

} // namespace qvr::coopmarkers
