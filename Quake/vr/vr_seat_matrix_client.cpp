// Same ownership and visibility checks from a headset, a desktop seat or a
// remote client. The test map keeps the two players in each other's PVS.
#ifndef QVR_NO_TESTS
    #include "vr_players_iter.hpp"
    #include "vr_cheats.hpp"
    #include "console.h"
    #include "vr_seat_observations.hpp"

namespace qvr
{
void seatMatrix_f()
{
    seat::PerSeat<int, seat::Lifetime::Managed, seat::Replication::Local> owners;
    int  flying = 0, mask = 0, views = 0, self = 0, local = 0, remote = 0, network = 0;
    bool valid = true;
    seat::forEachLocalSeat([&](const SeatCtx& view)
    {
        const int bit = 1 << view.index();
        valid &= !(mask & bit);
        mask |= bit;
        if (cheats::noclip(view))
            flying |= bit;
        ++views;
        network += view.isRemoteClient();
        if (!view.isRemoteClient() && !seatobs::fixture().localHands(view.index(), view.viewEntity()))
        {
            Con_Printf("seat_matrix: missing local hand placement for seat %d entity %d\n", view.index(), view.viewEntity());
            valid = false;
        }
        owners.get(view) = view.viewEntity();
    });
    seat::forEachLocalSeat([&](const SeatCtx& view)
    {
        int  mine = 0;
        bool seen[MAX_SCOREBOARD + 1]{};
        forEachVisiblePlayer(view,
                             [&](const PlayerSample& p)
        {
            if (p.entNum <= 0 || p.entNum > MAX_SCOREBOARD || seen[p.entNum])
            {
                valid = false;
                return;
            }
            seen[p.entNum] = true;
            valid &= &p.entity == &view.entities()[p.entNum];
            if (p.entNum == owners.get(view))
            {
                ++mine;
                valid &= p.localSeat == view.index();
            }
            else if (p.isRemote())
                ++remote;
            else
            {
                ++local;
                bool matched = false;
                seat::forEachLocalSeat([&](const SeatCtx& other) {
                    matched |= other.index() == p.localSeat && other.index() != view.index() &&
                               owners.get(other) == p.entNum;
                });
                valid &= matched;
            }
        });
        valid &= mine == 1;
        self += mine;
    });
    Con_Printf("seat_matrix: %s mask=%d views=%d self=%d local=%d remote=%d net=%d noclip=%d\n",
               valid && views ? "ok" : "FAIL",
               mask,
               views,
               self,
               local,
               remote,
               network,
               flying);
}
} // namespace qvr
#endif
