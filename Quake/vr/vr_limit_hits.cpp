// Process-wide overflow reports shared by dedicated and interactive hosts.
#include "vr_limits.hpp"
#include "vr_process.hpp"
#include "vr_api_content.h"
#include "console.h"

namespace qvr::limits
{
namespace
{
struct Hit
{
    const char* name;
    const char* what;
    int         count;
};

struct Totals
{
    Hit hits[QVR_LIMIT_COUNT]{
        {"MAX_TEMP_ENTITIES", "temporary entities (beams' segments, torch flames) not drawn", 0},
        {"MAX_DLIGHTS", "dynamic lights taking over the first one", 0},
        {"datagram", "frames whose farther entities were not sent (Packet overflow)", 0},
    };
};
mem::Process<Totals> totals;

void hit(int limit)
{
    if (limit < 0 || limit >= QVR_LIMIT_COUNT)
    {
        return;
    }
    Hit& h = totals.hits[limit];
    if (h.count++ == 0)
    {
        Con_Printf(
            "\x02"
            "Limit reached: %s: %s (vr_limits)\n",
            h.name,
            h.what);
    }
}

} // namespace

void printHits()
{
    Con_Printf(
        "\x02"
        "Overflows this session (were silent)\n");
    for (const Hit& h : totals.hits)
    {
        Con_Printf("%s%-22s %9d  %s\n", h.count ? "\x02" : "", h.name, h.count, h.what);
    }
}

} // namespace qvr::limits

extern "C" void VR_LimitHit(int limit)
{
    qvr::limits::hit(limit);
}
