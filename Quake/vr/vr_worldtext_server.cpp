#include "vr_signs_wire.hpp"
#include "vr_protocol.hpp"
#include "vr_shared_world.hpp"
#include "progs.h"
#include "server.h"
#include "vr_api_proto.h"
#include "console.h"
#include "cvar_type.h"
#include "cvars/vr_cvars_misc_t.hpp"
#include "Zancle/Base/Strstr.hpp"
#include "Zancle/Base/Macros.hpp"
#include "Zancle/Base/Strlen.hpp"
using namespace qvr::protocol;
namespace qvr::worldtext
{
using namespace qvr::signs;
namespace
{
seat::SharedWorld<za::Vector<WorldText>, seat::Replication::Replicated> serverTexts{"worldtext"};
[[nodiscard]] WorldText&                                                serverText(int handle)
{
    if (handle < 0 || handle >= static_cast<int>(serverTexts.get().size()))
    {
        PR_RunError("invalid world text handle %d", handle);
    }

    return serverTexts.get()[handle];
}

// Changes made while the map is loading are not broadcast: spawning clients get the full
// list from serverWriteAll instead.
[[nodiscard]] sizebuf_t* broadcast()
{
    return sv.state == ss_active ? &sv.reliable_datagram : nullptr;
}

} // namespace
int serverMake()
{
    if (serverTexts.get().size() >= maxWorldTexts)
    {
        PR_RunError("too many world texts (max %d)", maxWorldTexts);
    }

    serverTexts.get().emplaceBack();
    const int handle = static_cast<int>(serverTexts.get().size() - 1);
    if (sizebuf_t* msg = broadcast())
    {
        beginMessage(msg, QVR_SVC_WORLDTEXT_MAKE, handle);
    }
    return handle;
}

void serverSetText(int handle, const char* text)
{
    WorldText& wt = serverText(handle);
    // Match QC changelevel_touch on the host even when a joiner's tutorial history differs.
    constexpr const char* exitToken = "{calibration exit}";
    if (const char* at = ZA_STRSTR(text, exitToken))
    {
        za::String expanded;
        do
        {
            expanded.append(text, static_cast<za::SizeT>(at - text));
            expanded.append(vr_tutorial_started.value == 0.f ? "VR TUTORIAL" : "VR HUB");
            text = at + ZA_STRLEN(exitToken);
            at   = ZA_STRSTR(text, exitToken);
        } while (at);
        expanded.append(text);
        wt.text = ZA_MOVE(expanded);
    }
    else
        wt.text = text;
    if (sizebuf_t* msg = broadcast())
    {
        writeText(msg, handle, wt);
    }
}

void serverSetPos(int handle, const glm::vec3& pos)
{
    WorldText& wt = serverText(handle);
    wt.pos        = pos;
    if (sizebuf_t* msg = broadcast())
    {
        writePos(msg, handle, wt, sv.protocolflags);
    }
}

void serverSetAngles(int handle, const glm::vec3& angles)
{
    WorldText& wt = serverText(handle);
    wt.angles     = angles;
    if (sizebuf_t* msg = broadcast())
    {
        writeAngles(msg, handle, wt);
    }
}

void serverSetHAlign(int handle, HAlign hAlign)
{
    WorldText& wt = serverText(handle);
    wt.hAlign     = hAlign;
    if (sizebuf_t* msg = broadcast())
    {
        writeHAlign(msg, handle, wt);
    }
}

void serverSetScale(int handle, float scale)
{
    WorldText& wt = serverText(handle);
    wt.scale      = scale;
    if (sizebuf_t* msg = broadcast())
    {
        writeScale(msg, handle, wt);
    }
}

void serverSetLook(int handle, Look look, bool dim, const glm::vec2& box)
{
    WorldText& wt = serverText(handle);
    wt.look       = look;
    wt.dim        = dim;
    wt.box        = box;
    if (sizebuf_t* msg = broadcast())
    {
        writeLook(msg, handle, wt);
    }
}

void serverWriteAll(sizebuf_t* msg)
{
    writeAll(msg, serverTexts.get(), sv.protocolflags);
}

// Unreliable, like particles: a number lost now and then does not matter.
void serverFloatText(const glm::vec3& pos, const char* text, const glm::vec3& color, float scale)
{
    sizebuf_t* msg  = &sv.datagram;
    const int  size = 2 + 3 * 4 + 4 + static_cast<int>(ZA_STRLEN(text)) + 1;
    if (sv.state != ss_active || msg->cursize + size > msg->maxsize)
    {
        return;
    }

    MSG_WriteByte(msg, svc_quakevr);
    MSG_WriteByte(msg, QVR_SVC_FLOATTEXT);
    for (int i = 0; i < 3; i++)
    {
        MSG_WriteCoord(msg, pos[i], sv.protocolflags);
    }
    for (int i = 0; i < 3; i++)
    {
        MSG_WriteByte(msg, CLAMP(0, static_cast<int>(color[i] * 255.f + 0.5f), 255));
    }
    MSG_WriteByte(msg, CLAMP(1, static_cast<int>(scale * 32.f + 0.5f), 255));
    MSG_WriteString(msg, text);
    VR_BroadcastMessageEnd(); // a boundary (vr_server.cpp)
}

const za::Vector<WorldText>& serverTextList()
{
    return serverTexts.get();
}

} // namespace qvr::worldtext
