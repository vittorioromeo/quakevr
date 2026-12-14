// vr_dynamite_fx.hpp -- the client effects on the two carried and thrown props.
#pragma once

namespace qvr::dynamite
{
void frame();      // once per seat, after carried models follow the hands
void drawOpaque(); // each eye
void endFrame();   // drop props gone from every seat and silence their loops
} // namespace qvr::dynamite
