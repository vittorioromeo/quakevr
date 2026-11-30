// vr_mapcheck.hpp -- the map check: a joining client compares the server's map files with its own (vr_mapcheck.cpp).
//
// At sign-on a Quake VR client asks ("vr_mapcheck_ask"); the server answers with QVR_SVC_MAPCHECK: a hash of its map's
// .bsp file (its bytes as loaded, from whichever pak or folder) and one of the map's permanent entities' companion file
// (vr_permanent.cpp; canonical text: line endings and trailing whitespace ignored). The client hashes its own the same
// way: a different .bsp refuses the join (vr_mp_mapcheck 0: a warning), a different companion file is a warning. Both
// hashes are the same bytes' on every platform (little-endian words, 64-bit sums). vr_mapcheck prints this game's.

#pragma once

namespace qvr::mapcheck
{

// The client command and vr_mapcheck (vr_server.cpp init).
void init();
// QVR_SVC_MAPCHECK, the server's answer (vr_client.cpp).
void parse();

} // namespace qvr::mapcheck
