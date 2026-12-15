#include "vr_magholster_test.hpp"
#include "client.h"
#include "vr_protocol.hpp"
namespace qvr::magholstertest
{
void testFrame()
{
    const auto& c = cl;
    stepFrame({cls.signon == SIGNONS && c.worldmodel,
               c.stats[protocol::STAT_QVR_MAGBIND0 + SLOT],
               c.stats[protocol::STAT_QVR_WEAPONUID],
               c.stats[protocol::STAT_QVR_HOLSTERWEAPONUID0 + SLOT]});
}
} // namespace qvr::magholstertest
