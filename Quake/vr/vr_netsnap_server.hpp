#pragma once
#if defined(QVR_CLIENT_TU) || defined(QVR_SHARED_TU)
    #error "Server-only netsnap API"
#endif
#include "server.h"
#include "vr_netsnap.hpp"
namespace qvr::netsnap
{
// Server (sv_main.c through vr_api.h). begin: whether this datagram's records go into a snapshot (a remote client that
// sends QVR_CLC_MOVES, vr_net_snapshots on); then take() cuts each record off the end of `msg`; end() writes the snapshot.
[[nodiscard]] bool serverBegin(client_t* client);
// (B13c) vr_net_sendhz: whether a remote snapshot client gets his datagram this server frame (on his beat), else held.
[[nodiscard]] bool serverSendsNow(client_t* client);
// (ragsync2) The player entity of the client whose snapshot is being made (0: none): his own hands' holds in it.
[[nodiscard]] int serverPlayer();
// (review 2026-11-18, finding 12) What a remote client may be sent a second, B/s (0: no cap): his vr_net_rate under the
// server's vr_net_rate_max (his 0: the server's). The snapshot's bucket and the voice relay's share of it.
[[nodiscard]] int clientRate(const client_t* client);
void              serverTake(sizebuf_t* msg, int at, int key);
void              serverRecord(int key, const za::U8* data, int len);
void              serverEnd(sizebuf_t* msg);
void serverCharge(int bytes);          // the datagram whose snapshot serverEnd wrote: its size, off his rate's bucket
void serverAck(int slot, za::U32 seq); // QVR_CLC_MOVES's acknowledgement
void serverResetMap(int slot);         // A new map on an existing connection keeps sequence and traffic counters.
// (B13c) What his client drew a record from: the server times of his kept snapshots made at or before `upTo` that
// carried record `key` new or changed (his interpolation buffer took a place from each), newest first, at most `most`,
// back to one without the record (out of his sight: his buffer starts again after it) -> their count; `oldest`: the
// oldest time walked (-1: no snapshots kept, NetQuake's datagrams); `sightBegan`: the walk ended at one without it.
// The first fresh sample at or before stopAt completes the interpolation bracket.
int serverSentTimes(int slot, int key, double upTo, double stopAt, double* out, int most, double& oldest, bool& sightBegan);
struct ServerCounts
{
    int       sent{0}, full{0}, delta{0}, cut{0};
    int       rate{0};       // his rate (B/s; 0 none)
    long long waited{0};     // changed records that waited (his rate, or a full datagram)
    int       waitFrames{0}; // snapshots in which any waited
    long long bytes{0};
    long long cosmeticBytes{0};  // (B12c) the cosmetic fragments' entries' bytes ...
    long long cosmeticWaited{0}; // ... and their changed records that waited for their budget (or his rate)
    long long ragHeld{0};        // (ragsync) ragdolls' changed records held by vr_net_ragdoll_bytes
    long long ragWaited{0};      // (ragsync2) ragdolls' records that waited (held, or no room left by the others)
    za::U32   seq{0}, acked{0};
};
[[nodiscard]] ServerCounts serverCounts(int slot);

// Last real change transmitted for each entity. An unacknowledged change
// can have displaced the client's displayed pose even if the base matches.
struct EntityDelivery
{
    za::U32*           changed{};
    int                count{};
    za::U32            sequence{};
    [[nodiscard]] bool tracks(int key) const
    {
        return key > 0 && key < count;
    }
};

// unsent is zeroed per snapshot. Pre-mark a based record to defer it even when an entity refresh is due.
// The encoder also marks records deferred by its budget.
// `cosmetic` (one a `cur` record, or nullptr) marks the cosmetic fragments' records, whose changed entries take at most
// `cosmeticBudget` bytes (by priority, with `prio`; B12c), the rest waiting as a rate's do; with `cosmeticFill` (> 0)
// only what the other entries leave under that many bytes of body (B18). With `prio`, the ragdolls' changed records
// (keyClass 5) go only in the room every other entry leaves, under `ragSoft` bytes of body too (>= 0; ragsync2).
int encode(const Snapshot* base,
           const Snapshot& cur,
           sizebuf_t*      body,
           int             budget,
           Snapshot&       sent,
           unsigned        pflags,
           const Trend*    trend,
           const float*    prio           = nullptr,
           za::U8*         unsent         = nullptr,
           int             soft           = -1,
           const za::U8*   cosmetic       = nullptr,
           int             cosmeticBudget = -1,
           int             cosmeticFill   = -1,
           int             ragSoft        = -1,
           EntityDelivery  delivery       = {});
// vr_netsnap_selftest (the codec: full, delta, gone, unchanged, a budget's cut; ends "netsnap selftest: N passed, M
// failed").
void selftest_f();
void init();

} // namespace qvr::netsnap
