#include "vr_signs_wire.hpp"
#include "vr_protocol.hpp"
namespace qvr::signs
{
using namespace qvr::protocol;
using tips::MapTip;
using worldtext::WorldText;
void beginMessage(sizebuf_t* msg, int subcmd, int handle)
{
    MSG_WriteByte(msg, svc_quakevr);
    MSG_WriteByte(msg, subcmd);
    MSG_WriteShort(msg, handle);
}

void writeText(sizebuf_t* msg, int handle, const WorldText& wt)
{
    beginMessage(msg, QVR_SVC_WORLDTEXT_TEXT, handle);
    MSG_WriteString(msg, wt.raw.empty() ? wt.text.cStr() : wt.raw.cStr()); // (a demo's: as sent, resolved as it plays)
}

void writePos(sizebuf_t* msg, int handle, const WorldText& wt, unsigned int protocolflags)
{
    beginMessage(msg, QVR_SVC_WORLDTEXT_POS, handle);
    for (int i = 0; i < 3; i++)
    {
        MSG_WriteCoord(msg, wt.pos[i], protocolflags);
    }
}

void writeAngles(sizebuf_t* msg, int handle, const WorldText& wt)
{
    beginMessage(msg, QVR_SVC_WORLDTEXT_ANGLES, handle);
    for (int i = 0; i < 3; i++)
    {
        MSG_WriteFloat(msg, wt.angles[i]);
    }
}

void writeHAlign(sizebuf_t* msg, int handle, const WorldText& wt)
{
    beginMessage(msg, QVR_SVC_WORLDTEXT_HALIGN, handle);
    MSG_WriteByte(msg, static_cast<int>(wt.hAlign));
}

void writeScale(sizebuf_t* msg, int handle, const WorldText& wt)
{
    beginMessage(msg, QVR_SVC_WORLDTEXT_SCALE, handle);
    MSG_WriteFloat(msg, wt.scale);
}

void writeLook(sizebuf_t* msg, int handle, const WorldText& wt)
{
    beginMessage(msg, QVR_SVC_WORLDTEXT_LOOK, handle);
    MSG_WriteByte(msg, static_cast<int>(wt.look) | (wt.dim ? 128 : 0));
    MSG_WriteFloat(msg, wt.box.x);
    MSG_WriteFloat(msg, wt.box.y);
}

void writeAll(sizebuf_t* msg, const za::Vector<WorldText>& texts, unsigned int protocolflags)
{
    for (int handle = 0; handle < static_cast<int>(texts.size()); handle++)
    {
        const WorldText& wt = texts[handle];
        beginMessage(msg, QVR_SVC_WORLDTEXT_MAKE, handle);
        writeText(msg, handle, wt);
        writePos(msg, handle, wt, protocolflags);
        writeAngles(msg, handle, wt);
        writeHAlign(msg, handle, wt);
        writeScale(msg, handle, wt);
        if (wt.look != worldtext::Look::Screen)
        {
            writeLook(msg, handle, wt);
        }
    }
}

void writeTip(sizebuf_t* msg, int handle, const MapTip& mt, unsigned int protocolflags)
{
    beginMessage(msg, QVR_SVC_TIP_NAME, handle);
    MSG_WriteString(msg, mt.name.cStr());
    beginMessage(msg, QVR_SVC_TIP_TEXT, handle);
    MSG_WriteString(msg, mt.text.cStr());
    beginMessage(msg, QVR_SVC_TIP_POS, handle);
    for (int i = 0; i < 3; i++)
    {
        MSG_WriteCoord(msg, mt.pos[i], protocolflags);
    }
    beginMessage(msg, QVR_SVC_TIP_ENT, handle);
    MSG_WriteShort(msg, mt.ent);
    beginMessage(msg, QVR_SVC_TIP_DISTANCE, handle);
    MSG_WriteFloat(msg, mt.distance);
    beginMessage(msg, QVR_SVC_TIP_SIZE, handle);
    MSG_WriteFloat(msg, mt.size);
    beginMessage(msg, QVR_SVC_TIP_DELAY, handle);
    MSG_WriteFloat(msg, mt.delay);
    beginMessage(msg, QVR_SVC_TIP_FLAGS, handle);
    MSG_WriteByte(msg, mt.flags);
}

// The whole list: for a spawning client (the server's), or a demo recorded in the middle of a map (the client's mirror).
void writeAll(sizebuf_t* msg, const za::Vector<MapTip>& list, unsigned int protocolflags)
{
    for (int handle = 0; handle < static_cast<int>(list.size()); handle++)
    {
        beginMessage(msg, QVR_SVC_TIP_MAKE, handle);
        writeTip(msg, handle, list[static_cast<za::SizeT>(handle)], protocolflags);
    }
}

} // namespace qvr::signs
