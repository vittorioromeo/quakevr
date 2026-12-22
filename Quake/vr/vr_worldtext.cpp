// vr_worldtext.cpp -- see vr_worldtext.hpp.

#include "vr_signs_wire.hpp"
#include "vr_worldtext.hpp"
#include "cvar_type.h"
#include "keys_seat.h"
#include "vr_arenacards.hpp"
#include "vr_mem.hpp"
#include "vr_waveeditor.hpp"
#include "cvars/vr_cvars_arena.hpp"
#include "cvars/vr_cvars_misc_c.hpp"
#include <string.h>
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include "common.h"
#include "progs.h"
#include "console.h"
#include "screen.h"
#include "client.h"
#include "keys.h"
#include "host.h"
#include "Zancle/Math/MinMax.hpp"
#include "vr_gadget.hpp"
#include "vr_main.hpp"
#include "vr_menu_paths.hpp"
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
using namespace qvr::signs;
namespace
{

constexpr za::SizeT maxFloatTexts = 256;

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
ViewMessage viewMessage[MAX_SPLITSEATS]; // by seat (CL_SeatIndex)
int         arenaInView = 0;             // the arena's messages shown in the middle of the view (arenaInViewCount)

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

// `wt`'s text as shown, from `sent` (its tokens resolved, a greyed label's mark taken off).
void show(WorldText& wt, const char* sent)
{
    wt.text             = msgtokens::expand(sent);
    const za::SizeT off = ZA_STRLEN(msgtokens::offToken);
    wt.greyed           = !ZA_STRNCMP(wt.text.cStr(), msgtokens::offToken, off);
    if (wt.greyed)
    {
        wt.text = za::String{wt.text.cStr() + off};
    }
}

} // namespace

void clientWriteAll(sizebuf_t* msg)
{
    writeAll(msg, clientTextList, cl.protocolflags);
}

void clientReset()
{
    clientTextList.clear();
    clientFloatTextList.clear();
    for (ViewMessage& m : viewMessage)
    {
        m = ViewMessage{};
    }
    clientListGeneration = clientListGeneration == ~0u ? 1u : clientListGeneration + 1u;
}

namespace
{
// Forgotten when the client's state is cleared (vr_mem.hpp's resets): the texts received.
mem::Reset worldtextClientStateReset{"worldtext", mem::ResetEvent::ClientWorld, mem::ResetPhase::State, &clientReset};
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
    const int  seat  = CL_SeatIndex(); // (whose message is being read)
    Con_DPrintf("%s message: %.1f s at %.2f (%s) seat %d: %.*s\n",
                arena ? "arena" : "view",
                seconds,
                cl.time,
                wrist        ? "on the wrist"
                : vrActive() ? "in view"
                             : "centre print",
                seat + 1,
                static_cast<int>(strcspn(text, "\n")),
                text);
    ViewMessage& mine = viewMessage[seat];
    if (wrist)
    {
        if (mine.arena)
        {
            mine = ViewMessage{}; // (an arena line still up in view, the option just turned on: gone)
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
        mine = ViewMessage{};
        return;
    }
    mine.arena = arena;
    mine.text.clear();
    const char* blank = ZA_STRSTR(text, "\n\n");
    for (const char* c = text; *c; c++)
    {
        mine.text += static_cast<char>(blank && c < blank ? (*c | 0x80) : *c);
    }
    mine.start = cl.time;
    mine.end   = cl.time + seconds;
}

int arenaInViewCount()
{
    return arenaInView;
}

bool viewMessageShowing()
{
    // (Not from before a jump back in time: a demo restarted.)
    const ViewMessage& m = viewMessage[CL_SeatIndex()];
    return !m.text.empty() && cl.time < m.end && cl.time >= m.start - 1.0 && !cl.intermission;
}

void viewMessageFrame()
{
    if (!viewMessageShowing() || key_dest != key_game || cl.paused || arenacards::shown() ||
        waveeditor::shown()) // (not over the perk cards)
    {
        return;
    }
    const ViewMessage& mine = viewMessage[CL_SeatIndex()];
    if (vr_center_panel.value != 0.f)
    {
        // The flat screen's centre print style (vr_center_panel): the same panel as the game's centre prints, Quake's fade at
        // the end of its time (con_notifyfade). (The blank-line marking's high bits off: that coloured the first paragraph.)
        za::String plain;
        for (const char c : mine.text)
        {
            plain += static_cast<char>(c & 0x7f);
        }
        const float fade = za::max(con_notifyfade.value * con_notifyfadetime.value, 0.f);
        const float left = static_cast<float>(mine.end - cl.time);
        panel::centerShow(plain.cStr(), fade > 0.f ? za::min(left / fade, 1.f) : 1.f);
        return;
    }
    setup::drawViewText(mine.text, 0.f); // as the calibration's welcome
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
            // Resolve the local menu once, before the mode/key tokens that can change during play.
            za::String paths;
            if (ZA_STRSTR(text, "{menu:"))
            {
                paths = menu::expandPaths(text, 34, nullptr);
                text  = paths.cStr();
            }
            wt.raw = msgtokens::has(text) ? za::String{text} : za::String{};
            show(wt, text);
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
        case QVR_SVC_WORLDTEXT_LOOK:
        {
            const int look = MSG_ReadByte();
            wt.look        = (look & 127) < static_cast<int>(Look::Count) ? static_cast<Look>(look & 127) : Look::Wood;
            wt.dim         = (look & 128) != 0;
            wt.box.x       = MSG_ReadFloat();
            wt.box.y       = MSG_ReadFloat();
            break;
        }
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
                show(wt, wt.raw.cStr());
            }
        }
    }
    return clientTextList;
}

bool isPanel(const char* text)
{
    return !ZA_STRNCMP(text, "{arena:", 7);
}

} // namespace qvr::worldtext
