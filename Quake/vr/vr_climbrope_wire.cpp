#include "vr_climbrope_wire.hpp"
#include "common.h"
#include "net.h"
#include "vr_protocol.hpp"
#include "Zancle/Math/MinMax.hpp"

namespace qvr::climbrope
{
// (chainbunch3, his VR note 2026-12-05 18:53: "the chain links still bunch together") Writes rope `r`'s pieces' rest
// lengths (QVR_SVC_ROPEREST): the client lays its drawn links and braid along them (braidNodes). Before, it took each
// piece's longest length seen as its rest; a chain stretches (only its shortening is limited), so a piece once pulled
// long (a slam into a wall, a hard swing) was drawn from then on with that many more links squeezed into it: its links
// bunched for good while the server's spacing was right.
// How many rest lengths writeRest writes for `r`: 1 when its pieces all share one (count byte 0), else each (at most
// 255), 0 for none: then no message at all (gemrev2 2.1: a count of 0 means "one shared" to parseRest, which read a
// float never written; and gemrev2 perf 4: writeSize reserves what is written, not 4 bytes a piece for a uniform rope).
[[nodiscard]] za::SizeT restFloats(const za::Vector<float>& rest, bool& same)
{
    const za::SizeT n = rest.size();
    same              = n > 0;
    for (za::SizeT j = 1; j < n && same; j++)
    {
        same = rest[j] == rest[0];
    }
    return same ? 1 : za::min(n, static_cast<za::SizeT>(255));
}

void writeRest(sizebuf_t* msg, int num, const za::Vector<float>& rest)
{
    bool            same  = false;
    const za::SizeT count = restFloats(rest, same);
    if (count == 0)
    {
        return;
    }
    MSG_WriteByte(msg, protocol::svc_quakevr);
    MSG_WriteByte(msg, protocol::QVR_SVC_ROPEREST);
    MSG_WriteShort(msg, num);
    MSG_WriteByte(msg, same ? 0 : static_cast<int>(count));
    for (za::SizeT j = 0; j < count; j++)
    {
        MSG_WriteFloat(msg, rest[j]);
    }
}

bool readRest(za::Vector<float>* rest, za::SizeT points)
{
    const int count = MSG_ReadByte();
    if (count < 0)
        return false;
    const int n = count == 0 ? 1 : count;
    if (net_message.cursize - msg_readcount < n * 4)
    {
        msg_badread = true;
        return false;
    }
    if (!rest)
    {
        msg_readcount += n * 4;
        return true;
    }
    if (!count)
    {
        rest->assign(points > 1 ? points - 1 : 0, MSG_ReadFloat());
        return true;
    }
    rest->clear();
    for (int i = 0; i < count; ++i)
        rest->pushBack(MSG_ReadFloat());
    return true;
}
} // namespace qvr::climbrope
