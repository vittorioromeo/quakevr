#pragma once

// vr_dazzletest.hpp -- the Rig Studio's Dazzle Shield tests (vr_dazzle_test.cpp; archive/ROUND26.md "dazzlerig2"; Debug >
// Tests): headless, a level loaded, flat screen or headset. vr_rigstudio_test_dazzle: the Dazzle Shield keys
// (agpose::Dazzle, set as the Rig Studio sets them) move the shield a frozen subject shows by exactly what they say;
// verdict "rigstudio_dazzle: N passed, M failed". vr_rigstudio_test_dazzlesweep [options]: the shield with every weapon
// each kind may hold (aim error, forearm spread per shared key, head clips, class isolation); verdict "dazzlesweep: N
// passed, M failed". Both put the pose keys (vr_agrunt_poses) back as they were.

namespace qvr::dazzletest
{

void init();               // the commands: vr_rigstudio_test_dazzle, vr_rigstudio_test_dazzlesweep
void frame(bool signedOn); // vr_main's client frame: a running test's step (nothing otherwise)
void shutdown();           // a running test stopped (its subject removed, the keys and settings put back)

} // namespace qvr::dazzletest
