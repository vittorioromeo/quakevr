#include "vr_foegrab.hpp"
#include "vr_api_host.h"
#include "vr_protocol.hpp"

namespace qvr::foegrab
{
bool holding(int hand)
{
    return hand >= 0 && hand <= 1 && (cl.stats[protocol::STAT_QVR_FOEGRAB] & (1 << hand)) != 0;
}
} // namespace qvr::foegrab
