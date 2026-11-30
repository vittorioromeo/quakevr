#pragma once
// vr_findradius.hpp -- findradius() through the area grid, exact (vr_findradius.cpp); the engine's hooks are in
// vr_api.h (VR_FindRadius_*).

namespace qvr::findradius
{

void registerCommands(); // vr_findradius_stats

// Server edict e's .origin, .mins, .maxs or .solid was written (QuakeC's store, through the edict index's field
// watch): findradius tests it by itself until it is linked again.
void markDirty(int e);

// Server edict e's .velocity (`velocity`), or its .flags, .movetype or think fields, was written by QuakeC (the edict
// index's field watch): findradiusmoving lists it as a possible mover (any velocity store; the others only if it is one).
void moverStored(int e, bool velocity);

} // namespace qvr::findradius
