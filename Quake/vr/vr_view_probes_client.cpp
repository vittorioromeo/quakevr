#ifndef QVR_NO_TESTS
    // Client half of the listen-server tests. Game code never includes the view implementation.
    #include "vr_view_probes.hpp"
    #include "vr_move.hpp"
    #include "vr_seat_ctx.hpp"
    #include "vr_agarmor.hpp"
    #include "vr_beastarmour.hpp"
    #include "vr_view.hpp"
    #include "vr_shells.hpp"

namespace qvr::viewprobes
{
namespace
{
template <class Query>
int observe(int viewer, Query query)
{
    int  result = -1;
    bool seen   = false;
    seat::forEachLocalSeat([&](const SeatCtx& ctx)
    {
        if (viewer && viewer != ctx.viewEntity())
            return;
        seat::Scope scope{ctx.mutableSeat()};
        const int   next = query();
        result           = seen && result != next ? -1 : next;
        seen             = true;
    });
    return result;
}
} // namespace

int receivedArmour(int wearer, int field)
{
    return observe(0, [&] { return agarmor::clientState(wearer, field); });
}
int playerPlates(int viewer, int field)
{
    return observe(viewer, [&] { return agarmor::clientState(viewer, field); });
}
int drawnBeastPieces(int viewer, bool parts)
{
    return observe(viewer, [&] { return beastarmour::drawnCount(parts); });
}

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
