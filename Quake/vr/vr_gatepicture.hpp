// vr_gatepicture.hpp -- the hub's teleporter showing the place it leads to (hubportal; docs/vr-port/archive/ROUND28.md): a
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
// - Made in advance too (vr_prepare_pictures.hpp: by Setup, or by vr_gate_pictures), all settings at their defaults.
//   One taken on a visit shows the player's own settings: the preparation takes it again, a visit keeps either.
// - Not under OpenGL ES (the Quest): the shimmer stays.
// - Round either, the edge of the arch glows inwards in the portal's violet (GateGlow, vr_glsl_surface.h), everywhere:
//   part of the teleport faces' own draw. It goes as the rim opens on the step through (gatetransition::archGlow).
#pragma once

typedef struct clientseat_s clientseat_t; // client_seat.h
#include "refdef.h"

#include <glm/vec3.hpp>

namespace qvr::gatepicture
{

// The hub portal's violet: the arch's glowing edge, the rim of the step through it and, darkened, its cover
// (vr_gatetransition.cpp). The lights before the arch are the map's: vrstart_gen.py VIOLET.
inline constexpr glm::vec3 portalViolet{0.55f, 0.2f, 0.95f};

void init();               // vr_gate_picture
void precompilePrograms(); // gfx::precompilePrograms, at start-up: no compile in the frame that takes a picture

// SCR_UpdateScreen, round the frame's views: the world's entities before the hands and the body are added to them; then
// the picture taken (the map's first frame), and the hub's gate looked after.
void beforeViews(const clientseat_t& net);
void afterViews(clientseat_t& net, refdef_t& view);

// VR_WaterView: the gate in the frame data (GatePicture): the picture's eye in the hub (xyz) and how much of it shows
// (w, 0 none); the gate's box; its edge's glow (rgb) and how strong it is (w).
void frameData(float picture[4][4]);

// The picture of the map in play, for the run that enters the campaigns' first maps in turn.
enum class Looked
{
    Pending, // the map's first frame not drawn yet, or its picture being packed and written
    Made,    // taken, and on the disk
    Kept,    // on the disk already, of what the map shows now
    None,    // not taken: not a campaign's first map, or the player not at its start point
};
[[nodiscard]] Looked looked();
[[nodiscard]] bool   possible(); // pictures can be taken here (not under OpenGL ES)
enum class Taking
{
    Visit,   // play: a first map's when none is kept of what it shows
    Held,    // none: Setup's preparation loads the first maps before the relight too, and a shipped cache's run must
             // never hold one
    Missing, // the preparation: when it has made none yet of what the map shows
    All,     // the preparation: always
};
void setTaking(Taking taking);

// What the hub's teleporter can start (vr_activestartpaknameidx): a campaign's index, or VR_HUB_ARENA (Arena Mode).
[[nodiscard]] bool        choiceOffered(int choice); // installed (Arena Mode: with Quake)
[[nodiscard]] int         choiceAfter(int choice); // the next one offered (-1: the first), -1: no more; Arena Mode last
[[nodiscard]] int         choiceNamed(const char* name); // its folder's (id1, hipnotic, ...), or "arena"; -1: none
[[nodiscard]] const char* choiceName(int choice);
[[nodiscard]] const char* choiceTitle(int choice);
[[nodiscard]] int         choiceCampaign(int choice); // the campaign it is played in
[[nodiscard]] const char* firstMap(int choice);

// For the step through the gate (vr_gatetransition.cpp): the gate's eye and the way through it (one of its two; false:
// no gate on this map); the picture it shows, the caller's from then on (0: none; a texture as the gate's); which way
// one faces who arrives on the map in play (false: not at its start point).
[[nodiscard]] bool     gatePlace(glm::vec3& eye, glm::vec3& ahead);
[[nodiscard]] unsigned carry();
[[nodiscard]] bool     arrivalYaw(const clientseat_t& net, float& yaw);

// `choice`'s picture was made anew (by another copy of the game): the hub's gate reads it again if it shows it.
void refresh(int choice);

} // namespace qvr::gatepicture
