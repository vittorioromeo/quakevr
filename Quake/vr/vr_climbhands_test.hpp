#pragma once

// vr_climbhands_test.hpp -- vr_climbhands_test (climbhands, his flat note 2026-12-03, items 1 and 2): flat-screen
// play's climbing hands and the weapons in them. See vr_climbhands_test.cpp.

namespace qvr::climbhandstest
{

// Registers vr_climbhands_test.
void init();

// A client frame of flat-screen play (vr_flatmove.cpp frame): the test's step, if it runs.
void frame();

} // namespace qvr::climbhandstest
