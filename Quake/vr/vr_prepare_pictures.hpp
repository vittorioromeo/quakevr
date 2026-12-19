#pragma once

// vr_prepare_pictures.hpp -- the hub gate's pictures (vr_gatepicture.hpp) made in advance: each installed campaign the
// hub offers, then its Arena Mode, made the active one in turn, its first map loaded, its picture taken. A map that
// doesn't load, or gives no picture, is passed over. Only in a run of its own (vr_prepare.hpp, -preparepictures),
// hidden and muted, that writes no config: Setup's, or the copy of the game that vr_gate_pictures starts
// (vr_gatepictures.hpp). Both are this code.
//
// The same maps give the same pictures, byte for byte, whatever the player's settings: every saved setting is at its
// default here (the view, the graphics, the mutators, the difficulty), the clock and the random numbers are fixed. Only
// which relit maps are used stays his (vr_relit_maps, vr_relight_use): they are other maps, and in the picture's key.

#include "vr_gatepicture.hpp"

namespace qvr::prepare::pictures
{

// From the first campaign (`only` >= 0: that choice of the hub's alone, gatepicture::choiceNamed). `taking`: Missing or
// All. `say` gets vr_prepare.hpp's "step pictures", "picture" and "result pictures" lines.
void begin(gatepicture::Taking taking, int only, void (*say)(const char*));

// Each host frame's end; false: it is done.
[[nodiscard]] bool frame();

} // namespace qvr::prepare::pictures
