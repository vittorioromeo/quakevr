// vr_carvedtext.hpp -- world texts cut into what is behind them (hubtext, ROUND28): the hub's signs and name plates.
//
// A world text with a look (worldtext::Look) is no screen of its own: its letters are laid on the surface it stands on
// and multiply what is drawn there (gfx::Blend::Modulate's way), so the wood's own texture, light, shadows and fog show
// through. The letters are Quake's console font as the player's game has it (conchars, from gfx.wad or a mod's), square
// steps and all: a picture of distances to their edges is made from it when first needed (makeFont). The shader
// (shaders/ambient/carvedtext.frag) takes a groove's depth from that, walks the eye's ray into it, and lights its walls
// from where the map's lights near it are (and the moving ones: shots, the flashlight), against the flat surface's
// light. Any text at any time: nothing is drawn ahead, a change of text is other squares.
//
// Where: a text's `pos` is on the surface, its `angles` face it, `box` the room the letters have there (units), `scale`
// the largest size of a capital (8 units times it); the letters shrink until they fit the box. The text "{continue}" is
// the save Continue would load, as it is now (the hub's lectern). Drawn per eye in the opaque pass
// (VR_DrawSceneOpaque), after the decals; no depth written.

#pragma once

namespace qvr::carvedtext
{

// This view's cut texts (worldtext::clientTexts with a look).
void draw();

// Draw_LoadPics has read the console font again: the letters are made anew.
void fontChanged();

} // namespace qvr::carvedtext
