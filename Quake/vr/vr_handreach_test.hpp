// vr_handreach_test.hpp -- vr_hand_reach_test: a headset hand reaches onto e1m1's alcove ledge (his note e1m1
// 16-21-51), and still no hand through the walls round it (btnhand7). docs/vr-port/archive/ROUND26.md, "btnhand7".

#pragma once

namespace qvr::handreach
{
void init();      // the command
void testFrame(); // its steps, once a host frame
} // namespace qvr::handreach
