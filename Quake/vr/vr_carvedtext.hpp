// vr_carvedtext.hpp -- world texts cut into what is behind them (hubtext, ROUND28): the hub's signs and name plates.
//
// A world text with a look (worldtext::Look) is no screen of its own: its letters are laid on the surface it stands on
// and multiply what is drawn there (gfx::Blend::Modulate's way), so the wood's or the iron's own texture, light, shadows
// and fog show through. Each letter is a square of gfx/vr/carved_letters.png, a distance field
// (Misc/quakevr/make_carved_letters.py: our own letters): the shader (vr_carvedtext_glsl.h) takes a V-shaped groove's
// depth from it, walks the eye's ray into the groove, and lights its walls from where the map's lights near it are (and
// the moving ones: shots, the flashlight), against the flat surface's light. Any text at any time: nothing is drawn
// ahead, a change of text is other squares.
//
// Where: a text's `pos` is on the surface, its `angles` face it, `box` the room the letters have there (units), `scale`
// the largest size of a capital (8 units times it); the letters shrink until they fit the box. Small letters are cut as
// small capitals. Drawn per eye in the opaque pass (VR_DrawSceneOpaque), after the decals; no depth written.

#pragma once

namespace qvr::carvedtext
{

// This view's cut texts (worldtext::clientTexts with a look).
void draw();

} // namespace qvr::carvedtext
