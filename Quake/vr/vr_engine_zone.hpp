// vr_engine_zone.hpp -- engine symbols of the memory statistics (zone.c) that no engine header declares
// (vr_engine.hpp's list, split so that a VR file includes only the part it uses; docs/vr-port/PORTING.md).

#pragma once

#include "Zancle/Base/SizeT.hpp"

extern "C"
{
    void Z_Usage(za::SizeT* used,
                 za::SizeT* peak,
                 za::SizeT* count); // zone.c: the zone's bytes in use (headers included), most ever, blocks in use (vr_limits)
    void Hunk_Usage(int* used,
                    int* peak,
                    int* blocks); // zone.c: the hunk's bytes (headers included), most ever, blocks (vr_limits)
    void Cache_Usage(za::SizeT* used, za::SizeT* peak, int* entries); // zone.c: the cache's bytes, most ever, entries (vr_limits)
}
