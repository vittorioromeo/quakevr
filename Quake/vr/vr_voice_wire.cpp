// Shared by the voice relay and the client's capture and playback paths.
#include "vr_voice_wire.hpp"
#include "net.h"
#include "Zancle/Math/Clamp.hpp"

namespace qvr::voicechat
{
void writeFrame(sizebuf_t* msg, const Frame& f)
{
    MSG_WriteShort(msg, f.seq);
    MSG_WriteByte(msg, f.flags);
    MSG_WriteByte(msg, f.len);
    SZ_Write(msg, f.data, f.len);
}

bool readFrame(Frame& f)
{
    f.seq         = static_cast<za::U16>(MSG_ReadShort());
    f.flags       = static_cast<za::U8>(MSG_ReadByte());
    const int len = MSG_ReadByte();
    f.len         = static_cast<za::U8>(za::clamp(len, 0, maxFrameBytes));
    for (int k = 0; k < len; k++)
    {
        const int b = MSG_ReadByte();
        if (k < maxFrameBytes)
        {
            f.data[k] = static_cast<za::U8>(b);
        }
    }
    return !msg_badread && len >= 0 && len <= maxFrameBytes;
}

WireRead::WireRead(const sizebuf_t& from) : saved{net_message}, savedCount{msg_readcount}, savedBad{msg_badread}
{
    net_message = from;
    MSG_BeginReading();
}
void WireRead::restore()
{
    net_message   = saved;
    msg_readcount = savedCount;
    msg_badread   = savedBad;
}
} // namespace qvr::voicechat
