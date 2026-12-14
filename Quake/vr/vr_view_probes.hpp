// Read-only client observations for the two listen-server game regression tests.
#pragma once

#if defined(QVR_SHARED_TU) || (defined(QVR_SERVER_TU) && !defined(QVR_GAME_TEST_TU))
    #error "View probes are only available to game tests"
#endif

#ifndef QVR_NO_TESTS
    #include "vr_move.hpp"

namespace qvr::viewprobes
{
[[nodiscard]] int       gunCasingsThrown();
[[nodiscard]] VrGunLook ownGunLook(int hand);
[[nodiscard]] float     drawnAttachGap(const char* where, int ent);
} // namespace qvr::viewprobes
#endif
