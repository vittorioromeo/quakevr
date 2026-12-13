// vr_maptex.hpp -- a map's textures that carry no pixels (a shipped map built with id's textures: their names and
// sizes only), filled at its load from the player's own Quake maps by name. See vr_maptex.cpp; Mod_LoadTextures calls
// VR_MapTexFill (vr_api_render.h).
#pragma once

namespace qvr::maptex
{

// vr_maptex: the map loading now (or last), how many of its textures were filled and how many not found.
void registerCommands();

} // namespace qvr::maptex
