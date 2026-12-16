// vr_limits.hpp -- the hardcoded limits' usage (the vr_limits command) and the warnings for the silent ones (vr_limits.cpp).

#pragma once

namespace qvr::limits
{

struct ServerUsage
{
    bool active{}, hasProgs{};
    int  edicts{}, maxEdicts{}, models{}, sounds{}, styles{}, buffers{}, maxBuffers{};
    int  strings{}, maxStrings{}, fields{}, globals{};
};
ServerUsage serverUsage();
// The process-wide counters include server datagram overflows even without a local client.
void printHits();

// vr_limits: every limit's usage against its maximum.
void command_f();

} // namespace qvr::limits
