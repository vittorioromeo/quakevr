#include "vr_signs_wire.hpp"
#include "vr_protocol.hpp"
#include "vr_shared_world.hpp"
#include "progs.h"
#include "server.h"
#include "console.h"
#include "vr_debris.hpp"
using namespace qvr::protocol;
namespace qvr::tips
{
using namespace qvr::signs;
namespace
{
seat::SharedWorld<za::Vector<MapTip>, seat::Replication::Replicated> serverTips{"tips"};
[[nodiscard]] MapTip&                                                serverTip(int handle)
{
    if (handle < 0 || handle >= static_cast<int>(serverTips.get().size()))
    {
        PR_RunError("invalid tip handle %d", handle);
    }

    return serverTips.get()[static_cast<za::SizeT>(handle)];
}

// Changes made while the map is loading are not broadcast: spawning clients get the full list from serverWriteAll.
[[nodiscard]] sizebuf_t* broadcast()
{
    return sv.state == ss_active ? &sv.reliable_datagram : nullptr;
}

// The map's worldspawn "_vr_tips_repeat": every tip in it repeats (a tutorial map). Read here, as QC never sees a key
// that starts with '_'.
[[nodiscard]] int mapFlags()
{
    return debris::worldspawnValue("_vr_tips_repeat", 0.f) > 0.f ? Repeat : 0;
}

} // namespace

void serverMapStarted(bool fromSave)
{
    // The worldspawn's "_vr_tips_reset_on_start" 1 (vrtutorial): a play of the map from its start shows every tip of
    // it again (each once in that play); a saved game of it keeps the tips its play has shown. Read here, as QC never
    // sees a key that starts with '_'.
    if (fromSave || !sv.name[0] || debris::worldspawnValue("_vr_tips_reset_on_start", 0.f) <= 0.f)
    {
        return;
    }
    clearLocalHistory(sv.name);
}
int serverMake()
{
    if (serverTips.get().size() >= static_cast<za::SizeT>(maxMapTips))
    {
        PR_RunError("too many map tips (max %d)", maxMapTips);
    }

    serverTips.get().emplaceBack();
    const int handle              = static_cast<int>(serverTips.get().size() - 1);
    serverTips.get().back().flags = mapFlags();
    if (sizebuf_t* msg = broadcast())
    {
        beginMessage(msg, QVR_SVC_TIP_MAKE, handle);
        beginMessage(msg, QVR_SVC_TIP_FLAGS, handle);
        MSG_WriteByte(msg, serverTips.get().back().flags);
    }
    return handle;
}

void serverSetName(int handle, const char* name)
{
    MapTip& mt = serverTip(handle);
    mt.name    = name;
    if (sizebuf_t* msg = broadcast())
    {
        beginMessage(msg, QVR_SVC_TIP_NAME, handle);
        MSG_WriteString(msg, mt.name.cStr());
    }
}

void serverSetText(int handle, const char* text)
{
    MapTip& mt = serverTip(handle);
    mt.text    = text;
    if (sizebuf_t* msg = broadcast())
    {
        beginMessage(msg, QVR_SVC_TIP_TEXT, handle);
        MSG_WriteString(msg, mt.text.cStr());
    }
}

void serverSetPos(int handle, const glm::vec3& pos)
{
    MapTip& mt = serverTip(handle);
    mt.pos     = pos;
    if (sizebuf_t* msg = broadcast())
    {
        beginMessage(msg, QVR_SVC_TIP_POS, handle);
        for (int i = 0; i < 3; i++)
        {
            MSG_WriteCoord(msg, mt.pos[i], sv.protocolflags);
        }
    }
}

void serverSetEntity(int handle, int ent, const char* classname)
{
    MapTip& mt     = serverTip(handle);
    mt.ent         = ent;
    mt.followClass = ent >= 0 && classname ? classname : "";
    if (sizebuf_t* msg = broadcast())
    {
        beginMessage(msg, QVR_SVC_TIP_ENT, handle);
        MSG_WriteShort(msg, mt.ent);
    }
}

void serverSetDistance(int handle, float distance)
{
    MapTip& mt  = serverTip(handle);
    mt.distance = distance;
    if (sizebuf_t* msg = broadcast())
    {
        beginMessage(msg, QVR_SVC_TIP_DISTANCE, handle);
        MSG_WriteFloat(msg, mt.distance);
    }
}

void serverSetSize(int handle, float size)
{
    MapTip& mt = serverTip(handle);
    mt.size    = size;
    if (sizebuf_t* msg = broadcast())
    {
        beginMessage(msg, QVR_SVC_TIP_SIZE, handle);
        MSG_WriteFloat(msg, mt.size);
    }
}

void serverSetDelay(int handle, float delay)
{
    MapTip& mt = serverTip(handle);
    mt.delay   = delay;
    if (sizebuf_t* msg = broadcast())
    {
        beginMessage(msg, QVR_SVC_TIP_DELAY, handle);
        MSG_WriteFloat(msg, mt.delay);
    }
}

void serverSetFlags(int handle, int flags)
{
    MapTip& mt = serverTip(handle);
    mt.flags   = flags | mapFlags();
    if (sizebuf_t* msg = broadcast())
    {
        beginMessage(msg, QVR_SVC_TIP_FLAGS, handle);
        MSG_WriteByte(msg, mt.flags);
    }
}

void serverFrame()
{
    for (int handle = 0; handle < static_cast<int>(serverTips.get().size()); handle++)
    {
        const MapTip& mt = serverTips.get()[static_cast<za::SizeT>(handle)];
        if (mt.ent < 0)
        {
            continue;
        }
        // Freed, or another entity in its slot (a loaded game; a slot freed in the map's first seconds is taken at
        // once): the tip would follow whatever takes it next.
        const edict_t* ed = mt.ent < qcvm->num_edicts ? EDICT_NUM(mt.ent) : nullptr;
        if (ed && !ed->free && mt.followClass == PR_GetString(ed->v.classname))
        {
            continue;
        }
        serverSetEntity(handle, goneEntity, nullptr);
    }
}

void serverWriteAll(sizebuf_t* msg)
{
    writeAll(msg, serverTips.get(), sv.protocolflags);
}

} // namespace qvr::tips
