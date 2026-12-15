// vr_playerscheme.cpp -- nameicons: each player's control scheme, for his marker's icon (vr_playerscheme.hpp).

#include "vr_seat_ctx.hpp"
#include "vr_playerscheme.hpp"
#include "cvar_type.h"
#include "client_seat.h"

#include "vr_client.hpp"
#include "cvars/vr_cvars_misc_c.hpp"
#include "q_limits.h"
#include "common.h"
#include "cvar.h"
#include "protocol.h"
#include "cmd.h"
#include "client.h"
#include "input.h"
#include "vr_api_host.h"

namespace qvr::playerscheme
{
namespace
{

struct History
{
    int sent{-1};
};
seat::PerSeat<History, seat::Lifetime::Client, seat::Replication::Local> history{"sent control scheme"};

// ---- The icons: 24 x 16, y down ------------------------------------------------------------------------------------

constexpr IconQuad rect(const float x0, const float y0, const float x1, const float y1, const bool cut = false)
{
    return IconQuad{{x0, x1, x1, x0}, {y0, y0, y1, y1}, cut};
}
constexpr IconQuad quad(
    const float ax,
    const float ay,
    const float bx,
    const float by,
    const float cx,
    const float cy,
    const float dx,
    const float dy,
    const bool  cut = false)
{
    return IconQuad{{ax, bx, cx, dx}, {ay, by, cy, dy}, cut};
}

// A headset: the visor (its corners cut), the straps at its sides and over it; its lenses and the nose's notch cut out.
constexpr IconQuad headsetIcon[] =
    {rect(3.f, 3.f, 21.f, 12.f),
     quad(2.f, 4.5f, 3.f, 3.f, 3.f, 12.f, 2.f, 10.5f),
     quad(21.f, 3.f, 22.f, 4.5f, 22.f, 10.5f, 21.f, 12.f),
     rect(0.f, 6.f, 2.f, 8.5f),
     rect(22.f, 6.f, 24.f, 8.5f),
     rect(8.f, 1.f, 16.f, 3.f),
     rect(5.f, 5.f, 10.5f, 9.f, true),
     rect(13.5f, 5.f, 19.f, 9.f, true),
     quad(10.f, 12.f, 12.f, 9.5f, 14.f, 12.f, 14.f, 12.f, true)};

// Keyboard and mouse: the keyboard (two rows of keys and the space bar cut out), the mouse on its cable at its right
// (its buttons' seams cut out).
constexpr IconQuad keyboardMouseIcon[] =
    {rect(0.f, 5.f, 15.5f, 14.f),
     quad(18.f, 6.5f, 19.5f, 4.5f, 21.5f, 4.5f, 23.f, 6.5f),
     rect(18.f, 6.5f, 23.f, 12.5f),
     quad(18.f, 12.5f, 23.f, 12.5f, 21.5f, 14.5f, 19.5f, 14.5f),
     rect(20.2f, 1.5f, 20.8f, 4.5f),
     rect(1.5f, 6.5f, 3.1f, 8.3f, true),
     rect(4.2f, 6.5f, 5.8f, 8.3f, true),
     rect(6.9f, 6.5f, 8.5f, 8.3f, true),
     rect(9.6f, 6.5f, 11.2f, 8.3f, true),
     rect(12.3f, 6.5f, 13.9f, 8.3f, true),
     rect(1.5f, 9.3f, 3.1f, 11.1f, true),
     rect(4.2f, 9.3f, 5.8f, 11.1f, true),
     rect(6.9f, 9.3f, 8.5f, 11.1f, true),
     rect(9.6f, 9.3f, 11.2f, 11.1f, true),
     rect(12.3f, 9.3f, 13.9f, 11.1f, true),
     rect(4.2f, 12.f, 11.2f, 13.f, true),
     rect(20.2f, 4.5f, 20.8f, 8.3f, true),
     rect(18.f, 8.3f, 23.f, 8.9f, true)};

// A gamepad: its body and its two grips; the d-pad and the four face buttons cut out.
constexpr IconQuad gamepadIcon[] =
    {rect(5.f, 4.f, 19.f, 10.5f),
     quad(5.f, 4.f, 10.f, 9.5f, 5.f, 14.f, 1.f, 9.f),
     quad(19.f, 4.f, 23.f, 9.f, 19.f, 14.f, 14.f, 9.5f),
     rect(4.3f, 6.7f, 8.7f, 7.9f, true),
     rect(5.9f, 5.1f, 7.1f, 9.5f, true),
     rect(15.6f, 5.f, 16.8f, 6.2f, true),
     rect(17.4f, 6.7f, 18.6f, 7.9f, true),
     rect(13.8f, 6.7f, 15.f, 7.9f, true),
     rect(15.6f, 8.4f, 16.8f, 9.6f, true)};

} // namespace

const char* name(const int scheme)
{
    switch (scheme)
    {
        case Headset:
            return "headset";
        case KeyboardMouse:
            return "kbm";
        case Gamepad:
            return "gamepad";
        default:
            return "none";
    }
}

int current()
{
    if (const int forced = static_cast<int>(vr_coop_markers_scheme.value); forced > None && forced < schemeCount)
    {
        return forced; // (Debug: the scheme this game's players say)
    }
    if (VR_IsActive() && CL_SeatIndex() == 0)
    {
        return Headset; // (seat 1's, the headset's: the mixed desk seat and a pad's seat beside it are not)
    }
    return IN_SeatUsesGamepad(CL_SeatIndex()) ? Gamepad : KeyboardMouse;
}

void send(const SeatCtx& ctx)
{
    if (cls.state != ca_connected || cls.signon != SIGNONS || cls.demoplayback)
    {
        return;
    }
    const int s    = current();
    auto&     last = history.get(ctx).sent;
    if (s != last && qvr::client::roomForCommand(16))
    {
        last = s;
        MSG_WriteByte(&cls.message, clc_stringcmd);
        MSG_WriteString(&cls.message, va("vr_scheme %d\n", s));
    }
}

za::Span<const IconQuad> icon(const int scheme)
{
    switch (scheme)
    {
        case Headset:
            return za::Span<const IconQuad>{headsetIcon};
        case KeyboardMouse:
            return za::Span<const IconQuad>{keyboardMouseIcon};
        case Gamepad:
            return za::Span<const IconQuad>{gamepadIcon};
        default:
            return {};
    }
}

} // namespace qvr::playerscheme
