#pragma once

// vr_lookout_test.hpp -- vr_lookout_test (lookout, his flat note 2026-12-03: a wooden piece out of the lookout's side
// to hang a toolgun rope from, up the lookout by the rope). See vr_lookout_test.cpp.

namespace qvr::lookouttest
{

// Registers vr_lookout_test.
void init();

// A client frame (vr_flatmove.cpp frame, flat-screen play or a headset's): the test's step, if it runs.
void frame();

} // namespace qvr::lookouttest
