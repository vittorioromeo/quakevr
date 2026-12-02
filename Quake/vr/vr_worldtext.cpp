// vr_worldtext.cpp -- see vr_worldtext.hpp.

#include "vr_worldtext.hpp"
#include "cvar_type.h"
#include "keys_seat.h"
#include "vr_arenacards.hpp"
#include "vr_mem.hpp"
#include "vr_waveeditor.hpp"
#include "cvars/vr_cvars_arena.hpp"
#include "cvars/vr_cvars_misc_c.hpp"
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include "common.h"
#include "progs.h"
#include "server.h"
#include "console.h"
#include "screen.h"
#include "client.h"
#include "keys.h"
#include "host.h"
#include "Zancle/Math/MinMax.hpp"
#include "vr_gadget.hpp"
#include "vr_main.hpp"
#include "vr_menu.hpp"
#include "vr_msgtokens.hpp"
#include "vr_panel.hpp"
#include "vr_protocol.hpp"
#include "vr_setup.hpp"

#include "Zancle/Algorithm/Erase.hpp"
#include "Zancle/Base/Macros.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strlen.hpp"
#include "Zancle/Base/Strncmp.hpp"
#include "Zancle/Base/Strstr.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/String/String.hpp"
#include "vr_api_proto.h"


extern "C" cvar_t con_notifyfade, con_notifyfadetime; // (console.c: the centre print's fade at the end of its time)

using namespace qvr::protocol;

namespace qvr::worldtext
{
namespace
{

constexpr int maxWorldTexts = 4096;

constexpr za::SizeT maxFloatTexts = 256;

za::Vector<WorldText> serverTexts;
za::Vector<WorldText> clientTextList;
za::Vector<FloatText> clientFloatTextList;
unsigned              clientListGeneration{1}; // clientGeneration
unsigned clientTokenSignature{0}; // msgtokens::signature() the boards' tokens were last resolved at (clientTexts)

// The view message (clientParseViewMessage): its text (the first line gold when a blank line follows, as VR
// Calibration's titles), from and to (client time); none: an empty text.
struct ViewMessage
{
    za::String text;
    double     start{0.0};
    double     end{0.0};
    bool       arena{false}; // the Survival Arena's (QVR_SVC_ARENAMESSAGE)
};
ViewMessage viewMessage;
int         arenaInView = 0; // the arena's messages shown in the middle of the view (arenaInViewCount)

[[nodiscard]] WorldText& serverText(int handle)
{
    if (handle < 0 || handle >= static_cast<int>(serverTexts.size()))
    {
        PR_RunError("invalid world text handle %d", handle);
    }

    return serverTexts[handle];
}

// Changes made while the map is loading are not broadcast: spawning clients get the full
// list from serverWriteAll instead.
[[nodiscard]] sizebuf_t* broadcast()
{
    return sv.state == ss_active ? &sv.reliable_datagram : nullptr;
}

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
    }
}

[[nodiscard]] WorldText& clientText(int handle)
{
    if (handle < 0 || handle >= maxWorldTexts)
    {
        Host_Error("svc_quakevr: bad world text handle %d", handle);
    }

    if (handle >= static_cast<int>(clientTextList.size()))
    {
        clientTextList.resize(handle + 1);
    }

    return clientTextList[handle];
}

} // namespace

void serverReset()
{
    serverTexts.clear();
}

namespace
{
// Forgotten with the server's world (vr_mem.hpp's resets): the texts the server sent.
mem::Reset serverWorldReset{"worldtext", mem::ResetEvent::ServerWorld, mem::ResetPhase::State, &serverReset};
} // namespace

int serverMake()
{
    if (serverTexts.size() >= maxWorldTexts)
    {
        PR_RunError("too many world texts (max %d)", maxWorldTexts);
    }

    serverTexts.emplaceBack();
    const int handle = static_cast<int>(serverTexts.size() - 1);
    if (sizebuf_t* msg = broadcast())
    {
        beginMessage(msg, QVR_SVC_WORLDTEXT_MAKE, handle);
    }
    return handle;
}

void serverSetText(int handle, const char* text)
{
    WorldText& wt = serverText(handle);
    // The calibration room's doorway board names where it leads ({calibration exit}: the tutorial at a first start,
    // else the hub; vr_setup.hpp), as the room loads.
    constexpr const char* exitToken = "{calibration exit}";
    if (const char* at = ZA_STRSTR(text, exitToken))
    {
        za::String expanded;
        expanded.append(text, static_cast<za::SizeT>(at - text));
        expanded.append(setup::exitBoardName());
        expanded.append(at + ZA_STRLEN(exitToken));
        serverSetText(handle, expanded.cStr());
        return;
    }
    // A board may name a VR Settings page ({menu:Locomotion}): its path from the main menu, as the menus are now (the
    // calibration room's boards, vr_setup.hpp).
    wt.text = ZA_STRSTR(text, "{menu:") ? menu::expandPaths(text, 34, nullptr) : za::String{text};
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

void serverWriteAll(sizebuf_t* msg)
{
    writeAll(msg, serverTexts, sv.protocolflags);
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

void clientWriteAll(sizebuf_t* msg)
{
    writeAll(msg, clientTextList, cl.protocolflags);
}

void clientReset()
{
    clientTextList.clear();
    clientFloatTextList.clear();
    viewMessage          = ViewMessage{};
    clientListGeneration = clientListGeneration == ~0u ? 1u : clientListGeneration + 1u;
}

namespace
{
// Forgotten when the client's state is cleared (vr_mem.hpp's resets): the texts received.
mem::Reset worldtextClientStateReset{"worldtext", mem::ResetEvent::ClientState, mem::ResetPhase::State, &clientReset};
} // namespace

unsigned clientGeneration()
{
    return clientListGeneration;
}

void clientParseFloatText()
{
    FloatText ft;
    for (int i = 0; i < 3; i++)
    {
        ft.pos[i] = MSG_ReadCoord(cl.protocolflags);
    }
    for (int i = 0; i < 3; i++)
    {
        ft.color[i] = static_cast<float>(MSG_ReadByte()) / 255.f;
    }
    ft.scale = static_cast<float>(MSG_ReadByte()) / 32.f;
    ft.text  = MSG_ReadString();
    ft.start = cl.time;

    if (clientFloatTextList.size() < maxFloatTexts)
    {
        clientFloatTextList.pushBack(ZA_MOVE(ft));
    }
}

void clientParseViewMessage(bool arena)
{
    const float      seconds = static_cast<float>(MSG_ReadShort()) / 10.f;
    const za::String shown   = msgtokens::expand(MSG_ReadString()); // (the mode's wording, the player's keys)
    const char*      text    = shown.cStr();
    // The arena's, in the headset: the wrist gadget's hologram (vr_arena_wrist), unless it has none (another HUD, the
    // hologram off, recording mode): then in view as before.
    const bool wrist = arena && vrActive() && vr_arena_wrist.value != 0.f && gadget::arenaMessage(text, seconds);
    Con_DPrintf("%s message: %.1f s at %.2f (%s)\n",
                arena ? "arena" : "view",
                seconds,
                cl.time,
                wrist        ? "on the wrist"
                : vrActive() ? "in view"
                             : "centre print");
    if (wrist)
    {
        if (viewMessage.arena)
        {
            viewMessage = ViewMessage{}; // (an arena line still up in view, the option just turned on: gone)
        }
        return;
    }
    if (arena)
    {
        arenaInView++;
    }
    if (!vrActive())
    {
        // A flat screen: the centre print, held that long.
        SCR_CenterPrintFor(text, seconds);
        viewMessage = ViewMessage{};
        return;
    }
    viewMessage.arena = arena;
    viewMessage.text.clear();
    const char* blank = ZA_STRSTR(text, "\n\n");
    for (const char* c = text; *c; c++)
    {
        viewMessage.text += static_cast<char>(blank && c < blank ? (*c | 0x80) : *c);
    }
    viewMessage.start = cl.time;
    viewMessage.end   = cl.time + seconds;
}

int arenaInViewCount()
{
    return arenaInView;
}

bool viewMessageShowing()
{
    // (Not from before a jump back in time: a demo restarted.)
    return !viewMessage.text.empty() && cl.time < viewMessage.end && cl.time >= viewMessage.start - 1.0 && !cl.intermission;
}

void viewMessageFrame()
{
    if (!viewMessageShowing() || key_dest != key_game || cl.paused || arenacards::shown() ||
        waveeditor::shown()) // (not over the perk cards)
    {
        return;
    }
    if (vr_center_panel.value != 0.f)
    {
        // The flat screen's centre print style (vr_center_panel): the same panel as the game's centre prints, Quake's fade at
        // the end of its time (con_notifyfade). (The blank-line marking's high bits off: that coloured the first paragraph.)
        za::String plain;
        for (const char c : viewMessage.text)
        {
            plain += static_cast<char>(c & 0x7f);
        }
        const float fade = za::max(con_notifyfade.value * con_notifyfadetime.value, 0.f);
        const float left = static_cast<float>(viewMessage.end - cl.time);
        panel::centerShow(plain.cStr(), fade > 0.f ? za::min(left / fade, 1.f) : 1.f);
        return;
    }
    setup::drawViewText(viewMessage.text, 0.f); // as the calibration's welcome
}

const za::Vector<FloatText>& clientFloatTexts(double now)
{
    // Done, or from before a jump back in time (a demo restarted).
    za::vectorEraseIf(clientFloatTextList,
                      [now](const FloatText& ft) { return now > ft.start + floatTextLife || now < ft.start - 1.0; });
    return clientFloatTextList;
}

void clientParse(int subcmd)
{
    WorldText& wt = clientText(MSG_ReadShort());

    switch (subcmd)
    {
        case QVR_SVC_WORLDTEXT_MAKE:
            wt = WorldText{};
            break;
        case QVR_SVC_WORLDTEXT_TEXT:
        {
            const char* text = MSG_ReadString();
            wt.raw           = msgtokens::has(text) ? za::String{text} : za::String{};
            wt.text          = wt.raw.empty() ? za::String{text} : msgtokens::expand(text);
            break;
        }
        case QVR_SVC_WORLDTEXT_POS:
            for (int i = 0; i < 3; i++)
            {
                wt.pos[i] = MSG_ReadCoord(cl.protocolflags);
            }
            break;
        case QVR_SVC_WORLDTEXT_ANGLES:
            for (int i = 0; i < 3; i++)
            {
                wt.angles[i] = MSG_ReadFloat();
            }
            break;
        case QVR_SVC_WORLDTEXT_HALIGN:
            wt.hAlign = static_cast<HAlign>(MSG_ReadByte());
            break;
        case QVR_SVC_WORLDTEXT_SCALE:
            wt.scale = MSG_ReadFloat();
            break;
        default:
            Host_Error("svc_quakevr: bad world text command %d", subcmd);
    }
}

const za::Vector<WorldText>& clientTexts()
{
    // A board naming a key or with a flat wording, resolved again when the binds or the mode change.
    const unsigned sig = msgtokens::signature();
    if (sig != clientTokenSignature)
    {
        clientTokenSignature = sig;
        for (WorldText& wt : clientTextList)
        {
            if (!wt.raw.empty())
            {
                wt.text = msgtokens::expand(wt.raw.cStr());
            }
        }
    }
    return clientTextList;
}

const za::Vector<WorldText>& serverTextList()
{
    return serverTexts;
}

bool isPanel(const char* text)
{
    return !ZA_STRNCMP(text, "{arena:", 7);
}

glm::vec2 halfSize(const WorldText& t)
{
    if (isPanel(t.text.cStr()))
    {
        return glm::vec2{static_cast<float>(panelWidth), static_cast<float>(panelHeight)} * (t.scale * 0.5f);
    }
    int longest = 0, line = 0, lines = 1;
    for (const char* c = t.text.cStr(); *c; c++)
    {
        if (*c == '\n')
        {
            lines++;
            line = 0;
            continue;
        }
        line++;
        longest = line > longest ? line : longest;
    }
    const float charSize = 8.f * t.scale; // (vr_text3d.cpp's: a line 1.25 of it)
    return glm::vec2{charSize * static_cast<float>(longest), charSize * 1.25f * static_cast<float>(lines)} * 0.5f;
}

} // namespace qvr::worldtext
