// vr_propthink.hpp -- a force-grabbable thing's think in the engine: QC forcegrabbable_think_impl's work (water, dust,
// settling after a throw) as the propthink builtin. See
// vr_propthink.cpp.

#pragma once

#include "Zancle/Base/IntTypes.hpp"

struct edict_s;

namespace qvr::propthink
{

void PF_propthink(); // float(float particles) propthink (QC builtins.qc)

// (aditemthink) True when propthink(particles) on `self` would change nothing at all (no field, no random() drawn, no
// message): out of water a while with its water state cleared, no dust possible (`particles` 0 or neither on the
// ground nor in water) and settled. False whenever unsure (in any water: it thinks).
[[nodiscard]] bool idle(edict_s* self, float particles);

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
