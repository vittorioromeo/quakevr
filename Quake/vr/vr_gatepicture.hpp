// vr_gatepicture.hpp -- the hub's teleporter showing the place it leads to (hubportal; docs/vr-port/ROUND28.md): a
// still picture with depth of the chosen campaign's first map, seen from where the player arrives.
//
// - Taken (afterViews) as a campaign's first map is entered, before anything moves: five square views round the arrival
//   point's eye (stereo::renderStill: no HUD, hands, weapon or player), brought into one picture of the half sphere in
//   front of it: the colour, and how far each texel is. Read back and packed off the main thread.
// - Kept in the disk cache (`gatepictures`, vr_diskcache.hpp), one a campaign, map and kind of relighting (none,
//   relit/, relit_custom/), with a hash of what it shows (the lightmaps, the entities, the textures): taken again when
//   that changes. Never shipped: it shows the game's own art.
// - Shown (frameData, texture) on the hub gate's teleport faces while the campaign chosen on the lecterns has one:
//   LiquidGatePicture (vr_glsl_surface.h) follows each eye's ray into the picture's distances, so it shifts as the head
//   moves and is right in each eye. None: the teleporter's own shimmer.
// - Not under OpenGL ES (the Quest): the shimmer stays.
#pragma once

typedef struct clientseat_s clientseat_t; // client_seat.h
#include "refdef.h"

namespace qvr::gatepicture
{

void init();               // vr_gate_picture
void precompilePrograms(); // gfx::precompilePrograms, at start-up: no compile in the frame that takes a picture

// SCR_UpdateScreen, round the frame's views: the world's entities before the hands and the body are added to them; then
// the picture taken (the map's first frame), and the hub's gate looked after.
void beforeViews(const clientseat_t& net);
void afterViews(clientseat_t& net, refdef_t& view);

// VR_WaterView: the gate in the frame data (GatePicture): the picture's eye in the hub (xyz) and how much of it shows
// (w, 0 none); the gate's box.
void frameData(float picture[3][4]);

// VR_Shutdown, before the GL context and the pool go: what the pool still reads or writes finished.
void shutdown();

} // namespace qvr::gatepicture
