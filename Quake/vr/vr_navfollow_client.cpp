#include "vr_navfollow_path.hpp"
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>
#include "vr_geom.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Remainder.hpp"
#include "Zancle/Math/Sin.hpp"
#include "vr_seat_dispatch.hpp"
#include "q_limits.h"
#include "common.h"
#include "protocol.h"
#include "cmd.h"
#include "console.h"
#include "client.h"
#include "host.h"
#include "vr_nav.hpp"
#include "vr_client.hpp"
#include "vr_navfollow.hpp"

#include "cvars/vr_cvars_misc_n.hpp"
#include "vr_hands.hpp"
#include "vr_lines.hpp"
#include "vr_main.hpp"
#include "vr_protocol.hpp"
#include "tunables/vr_tunables_nav.hpp"

#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strlen.hpp"
namespace qvr::navfollow
{
namespace
{

constexpr float turnRate = 540.f; // the view's turn toward the next corner (degrees a second)
constexpr int   maxSlots = MAX_SCOREBOARD;

// ---- Client: what the server sent, the steering, the hand-back ----------------------------------------------------------

struct Client
{
    int             state   = stateOff;
    bool            partial = false;
    int             target  = 0;
    nav::PathCorner corners[maxCorners];
    int             count  = 0;
    za::U32         serial = 0;
    Steer           steer;
    Input           last;
    bool            driving = false, paused = false, jump = false, haveLook = false;
    double          pausedUntil = 0.0;
    float           lookYaw = 0.f, lookPitch = 0.f; // the view as the follower left it (a change since: his own look)
};

struct View
{
    static constexpr int seatInlineBytes = 9000; // fixed per-view array, no allocation during updates
    Client               control;
    BotPath              botPaths[maxSlots]{};
    bool                 botPathsAsked{};
    int                  botLinesDrawn{};
};
seat::PerSeat<View, seat::Lifetime::Client, seat::Replication::Replicated> views{"navigation paths"};
// Client: the bots' paths asked of the server while vr_nav_debug is on (and forgotten when off or on a new connection).
void askBotPaths(View& view)
{
    const bool connected = cls.state == ca_connected && cls.signon == SIGNONS && !cls.demoplayback;
    const bool want      = connected && vr_nav_debug.value != 0.f;
    if (want != view.botPathsAsked)
    {
        if (connected)
        {
            qvr::client::forwardCommand(va("vr_nav_botpaths %d", want ? 1 : 0)); // (mpoverflow: held while full)
        }
        view.botPathsAsked = want;
    }
    if (!want)
    {
        for (BotPath& p : view.botPaths)
        {
            p.count = 0;
        }
    }
}

// ---- Client side --------------------------------------------------------------------------------------------------------

void forward_f()
{
    if (Cmd_Argc() != 2)
    {
        Con_Printf(
            "vr_nav_follow <name | slot | next | 0>: walk after that player along the navmesh (slots as status numbers "
            "them); your own move or look hands control back, it resumes after vr_nav_follow_idle s\n");
        return;
    }
    if (cls.state != ca_connected || cls.signon != SIGNONS)
    {
        Con_Printf("vr_nav_follow: not in a game\n");
        return;
    }
    qvr::client::forwardCommand(va("vr_nav_follow_ask \"%s\"", Cmd_Argv(1))); // (mpoverflow: held while full)
}

void navfollowStatus_f()
{
    const auto      ctx  = seat::currentCtx({});
    const auto&     view = views.get(ctx);
    const Client&   c    = view.control;
    const glm::vec3 f    = ctx.entities() && ctx.viewEntity() > 0 && ctx.viewEntity() < ctx.client().num_entities
                               ? geom::vec(ctx.entities()[ctx.viewEntity()].origin)
                               : glm::vec3{0.f};
    Con_Printf("navfollow: state=%d target=%d partial=%d corners=%d next=%d driving=%d paused=%d arrived=%d at=%.0f %.0f %.0f\n",
               c.state,
               c.target,
               c.partial ? 1 : 0,
               c.count,
               c.steer.next,
               c.driving ? 1 : 0,
               c.paused ? 1 : 0,
               c.last.arrived ? 1 : 0,
               f.x,
               f.y,
               f.z);
    int paths = 0, corners = 0;
    for (const BotPath& p : view.botPaths)
    {
        paths += p.count >= 2 ? 1 : 0;
        corners += p.count >= 2 ? p.count : 0;
    }
    Con_Printf("navbots: asked=%d paths=%d corners=%d drawn=%d\n", view.botPathsAsked ? 1 : 0, paths, corners, view.botLinesDrawn);
}

const char* stateName(int s)
{
    return s == stateOn         ? "following"
           : s == stateBuilding ? "the navmesh for your size is building"
           : s == stateNoPath   ? "no path (off the navmesh)"
                                : "off";
}

} // namespace
void initClient()
{
    Cmd_AddCommand("vr_nav_follow", forward_f);
    Cmd_AddCommand("vr_nav_follow_status", navfollowStatus_f);
}
void parseBotPath()
{
    const int slot = MSG_ReadByte();
    const int next = MSG_ReadByte();
    const int n    = MSG_ReadByte();
    BotPath   p;
    for (int i = 0; i < n; ++i)
    {
        const int link = MSG_ReadByte();
        glm::vec3 at;
        for (int k = 0; k < 3; ++k)
        {
            at[k] = MSG_ReadCoord(cl.protocolflags);
        }
        if (p.count < maxCorners && link >= 0 && link <= static_cast<int>(nav::LinkKind::tele))
        {
            p.corners[p.count++] = {at, static_cast<nav::LinkKind>(link)};
        }
    }
    if (msg_badread || slot < 0 || slot >= maxSlots)
    {
        return;
    }
    p.next                                         = za::clamp(next, 0, za::max(p.count - 1, 0));
    views.get(seat::currentCtx({})).botPaths[slot] = p;
}

void parse()
{
    const auto ctx    = seat::currentCtx({});
    auto&      c      = views.get(ctx).control;
    const int  state  = MSG_ReadByte();
    const int  flags  = MSG_ReadByte();
    const int  target = MSG_ReadShort();
    const int  n      = MSG_ReadByte();
    int        kept   = 0;
    for (int i = 0; i < n; ++i)
    {
        const int link = MSG_ReadByte();
        glm::vec3 at;
        for (int k = 0; k < 3; ++k)
        {
            at[k] = MSG_ReadCoord(cl.protocolflags);
        }
        if (kept < maxCorners && link >= 0 && link <= static_cast<int>(nav::LinkKind::tele))
        {
            c.corners[kept++] = {at, static_cast<nav::LinkKind>(link)};
        }
    }
    if (msg_badread)
    {
        return;
    }
    if (state != c.state)
    {
        Con_Printf("vr_nav_follow: %s\n", stateName(state));
    }
    c.state   = state >= stateOff && state <= stateNoPath ? state : stateOff;
    c.partial = (flags & 1) != 0;
    c.target  = target;
    c.count   = c.state == stateOn ? kept : 0;
    ++c.serial;
    if (c.state == stateOff)
    {
        c.driving = c.paused = c.jump = false;
        c.last                        = {};
    }
}

bool clientMove(float* forwardmove, float* sidemove, float* upmove, bool stick)
{
    const auto ctx = seat::currentCtx({});
    auto&      c   = views.get(ctx).control;
    c.jump         = false;
    if (cls.state != ca_connected || cls.signon != SIGNONS)
    {
        if (c.state != stateOff)
        {
            c = {};
        }
        return false;
    }
    if (c.state == stateOff || ctx.client().intermission)
    {
        c.driving = false;
        return false;
    }
    const bool   headset = vrActive();
    const double now     = ctx.client().time;
    // His own input: a move key or stick, the jump, or (flat) a look since the follower turned the view.
    const bool looked = !headset && c.haveLook &&
                        (za::abs(za::remainder(ctx.client().viewangles[YAW] - c.lookYaw, 360.f)) > 0.5f ||
                         za::abs(ctx.client().viewangles[PITCH] - c.lookPitch) > 0.5f);
    const bool own    = *forwardmove != 0.f || *sidemove != 0.f || *upmove != 0.f || stick ||
                        (CL_SeatInput()->jump.state & 1) || looked;
    c.lookYaw         = ctx.client().viewangles[YAW];
    c.lookPitch       = ctx.client().viewangles[PITCH];
    c.haveLook        = true;
    if (own)
    {
        if (!c.paused)
        {
            Con_Printf("vr_nav_follow: yours (your own input); it walks on after %.1f s without any\n",
                       static_cast<double>(vr_nav_follow_idle.value));
        }
        c.paused      = true;
        c.driving     = false;
        c.pausedUntil = now + static_cast<double>(za::max(vr_nav_follow_idle.value, 0.f));
        return false;
    }
    if (c.paused && now < c.pausedUntil)
    {
        return false;
    }
    if (c.paused)
    {
        Con_Printf("vr_nav_follow: walking on\n");
        c.paused = false;
    }
    if (!ctx.entities() || ctx.viewEntity() <= 0 || ctx.viewEntity() >= ctx.client().num_entities)
        return false;
    const glm::vec3 org = geom::vec(ctx.entities()[ctx.viewEntity()].origin);
    const glm::vec3 feet{org.x, org.y, org.z - 24.f};
    c.last    = steer(c.steer, c.corners, c.count, c.serial, feet, now, za::max(vr_nav_follow_stop.value, 0.f));
    c.driving = true;
    // Turn toward it as a human would, no faster than turnRate: the play space (a headset), else the view's yaw.
    const hands::State& hs    = hands::current();
    const float         ref   = headset && hs.valid ? hs.headAngles.y : ctx.client().viewangles[YAW];
    const float         dt    = za::clamp(static_cast<float>(host_frametime), 0.f, 0.1f);
    const float         delta = za::remainder(c.last.yaw - ref, 360.f);
    const float         turn  = za::clamp(delta, -turnRate * dt, turnRate * dt);
    if (c.count >= 2)
    {
        if (headset)
        {
            hands::addTurn(turn);
        }
        else
        {
            cl.viewangles[YAW] = za::remainder(ctx.client().viewangles[YAW] + turn, 360.f);
            c.lookYaw          = ctx.client().viewangles[YAW];
        }
    }
    // Forward along the wanted way, at his walking pace (the run key's, if he always runs), in the move's own frame:
    // the view's yaw as it is sent (flat: after this frame's turn; a headset's play space turns from the next frame).
    *forwardmove = *sidemove = *upmove = 0.f;
    if (c.last.move)
    {
        const float speed = cl_forwardspeed.value * (cl_alwaysrun.value != 0.f ? cl_movespeedkey.value : 1.f);
        const float rad   = glm::radians(headset ? delta : delta - turn);
        *forwardmove      = za::cos(rad) * speed;
        *sidemove         = -za::sin(rad) * speed;
    }
    c.jump = c.last.jump;
    return true;
}

bool jumpNow()
{
    return views.get(seat::currentCtx({})).control.jump;
}

void debugDraw()
{
    auto& view = views.get(seat::currentCtx({}));
    askBotPaths(view);
    view.botLinesDrawn = 0;
    if (vr_nav_debug.value == 0.f)
    {
        return;
    }
    const glm::vec3 up{0.f, 0.f, 6.f};
    const glm::vec4 yellow{1.f, 0.9f, 0.1f, 1.f}, cyan{0.1f, 0.9f, 0.95f, 1.f}, white{1.f, 1.f, 1.f, 1.f};
    const glm::vec4 magenta{1.f, 0.2f, 0.9f, 1.f};
    // Each bot's navmesh path (vr_bot_navmesh), as the server sent it: magenta, a teleporter's jump cyan, its next
    // corner a white post.
    for (const BotPath& p : view.botPaths)
    {
        if (p.count < 2)
        {
            continue;
        }
        for (int i = 0; i + 1 < p.count; ++i)
        {
            const bool jump = p.corners[i].link == nav::LinkKind::tele && i > 0 &&
                              p.corners[i - 1].link == nav::LinkKind::tele;
            lines::sceneLine(p.corners[i].at + up, p.corners[i + 1].at + up, 2.f, jump ? cyan : magenta, jump ? cyan : magenta);
            ++view.botLinesDrawn;
        }
        const glm::vec3 n = p.corners[p.next].at + up;
        lines::sceneLine(n, n + glm::vec3{0.f, 0.f, 24.f}, 3.f, white, white);
    }
    const Client& c = view.control;
    if (c.state != stateOn || c.count < 2)
    {
        return;
    }
    for (int i = 0; i + 1 < c.count; ++i)
    {
        // (a teleporter's trigger middle to its destination: the jump, cyan)
        const bool jump = c.corners[i].link == nav::LinkKind::tele && i > 0 && c.corners[i - 1].link == nav::LinkKind::tele;
        lines::sceneLine(c.corners[i].at + up, c.corners[i + 1].at + up, 2.f, jump ? cyan : yellow, jump ? cyan : yellow);
    }
    const glm::vec3 n = c.corners[za::clamp(c.steer.next, 0, c.count - 1)].at + up;
    lines::sceneLine(n, n + glm::vec3{0.f, 0.f, 24.f}, 3.f, white, white);
}

} // namespace qvr::navfollow
