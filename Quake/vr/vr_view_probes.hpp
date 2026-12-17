// Read-only client observations for listen-server game regression tests.
#pragma once

#if defined(QVR_SHARED_TU) || (defined(QVR_SERVER_TU) && !defined(QVR_GAME_TEST_TU))
    #error "View probes are only available to game tests"
#endif

#if !defined(QVR_NO_TESTS) && !defined(QVR_DEDICATED)
namespace qvr
{
struct VrGunLook;
}

namespace qvr::viewprobes
{
// Replicated armour must agree across the local views. Draw counts depend on the viewer.
[[nodiscard]] int       receivedArmour(int wearer, int field);
[[nodiscard]] int       playerPlates(int viewer, int field);
[[nodiscard]] int       drawnBeastPieces(int viewer, bool parts);
[[nodiscard]] int       gunCasingsThrown();
[[nodiscard]] VrGunLook ownGunLook(int hand);
[[nodiscard]] float     drawnAttachGap(const char* where, int ent);
[[nodiscard]] float     attachedGlow(int entnum, float& gunGlow);
[[nodiscard]] float     lastCarryCheckGap(int hand);
[[nodiscard]] float     lastCarryCheckHandle(int hand);
} // namespace qvr::viewprobes
#endif
