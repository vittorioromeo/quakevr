// vr_propthink.hpp -- water and settling after a throw for force-grabbable things.
#pragma once

#include "Zancle/Base/IntTypes.hpp"

struct edict_s;

namespace qvr::propthink
{

void PF_propthink(); // the original float argument is reserved

// True when the water state is clear and the object is settled. Anything uncertain still thinks.
[[nodiscard]] bool idle(edict_s* self);

// The pickups' idle think (forcegrabbable_item_think, items.cpp): skipped while idle (sv_perf_off 262144: never), or
// with vr_itemthink_verify 1 made in full and checked to have changed nothing (a difference stops the skipping).
[[nodiscard]] bool itemGateOn();
[[nodiscard]] bool itemVerifying();
void               itemSkipped(); // (counted: vr_itemthink_stats)
void               itemThought(); // (a full think, idle or not)

// What a think could change: the edict's fields (their hash, .nextthink taken as `nextthinkAs`), the server stream's
// draws and the messages' sizes.
struct ItemMark
{
    unsigned long long fields   = 0;
    za::U64            draws    = 0;
    int                datagram = 0;
    int                reliable = 0;
};
[[nodiscard]] ItemMark itemMark(edict_s* self, float nextthinkAs);
// The full think of an idle one ended: its mark now against `before` (taken with the .nextthink the skip sets).
void itemVerified(edict_s* self, const ItemMark& before);

void registerCommands(); // vr_itemthink_verify, vr_itemthink_stats

} // namespace qvr::propthink
