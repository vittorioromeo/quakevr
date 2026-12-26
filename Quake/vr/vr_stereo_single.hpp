// vr_stereo_single.hpp -- both eyes in one view (vr_stereo_single; docs/vr-port/STEREO.md): every pass of theirs drawn
// once, into images of two layers, by the same shaders as an eye a pass. Whether a frame's eyes are, and why not.

#pragma once

#include "r_passes.h"

namespace qvr::stereosingle
{

void init(); // its commands (vr_stereo_single_info, vr_multiview_check)

// Once a frame (VR_RenderView): whether its eyes are to be one view (vr_stereo_single on, the device able).
[[nodiscard]] bool wanted();
// ... and yet can't: `why`, a literal, for vr_stereo_single_info.
void twoPass(const char* why);
// `v` is what is set up and drawn now, if it holds both eyes (null: no such view).
void drawn(const r_view_t* v);
// The frame's eyes are done.
void endFrame();

} // namespace qvr::stereosingle
