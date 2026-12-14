#ifndef QVR_NO_TESTS
    // Client half of the listen-server tests. Game code never includes the view implementation.
    #include "vr_view_probes.hpp"
    #include "vr_view.hpp"
    #include "vr_shells.hpp"

namespace qvr::viewprobes
{
int gunCasingsThrown()
{
    return shells::gunCasingsThrown();
}

VrGunLook ownGunLook(int hand)
{
    return view::ownGunLook(hand);
}

float drawnAttachGap(const char* where, int ent)
{
    return view::drawnAttachGap(where, ent);
}
} // namespace qvr::viewprobes
#endif
