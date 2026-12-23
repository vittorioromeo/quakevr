// vr_screenguess.hpp -- a first guess at the computer screens of a texture: the glass inside its bezel. For the Texture
// Tweaks window's First Guess and for a `guess` line of screens.txt (vr_geomodtex.hpp), until somebody has looked.
#pragma once

#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Container/Vector.hpp"

namespace qvr::geomodtex
{
struct ScreenArea;
}

namespace qvr::screenguess
{

// The screens of a w x h texture (`px`: its palette texels), top to bottom; none where none stands out. A glass is a
// rectangle whose four sides each step up to a brighter bezel nearly all along. Of the screens approved by hand on
// 2026-12-20 it finds 6 in 10 (the others: no plain bezel, or a brighter frame round several).
void find(int w, int h, const za::U8* px, za::Vector<geomodtex::ScreenArea>& out);

} // namespace qvr::screenguess
