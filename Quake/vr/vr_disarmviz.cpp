#include "vr_pose_hosts.hpp"
// vr_disarmviz.cpp -- Debug > Show Disarm Volumes (vr_debug_disarm): see vr_disarmviz.hpp.

#include "vr_disarmviz_internal.hpp"
#include "vr_seat_dispatch.hpp"
#include "vr_svstatus.hpp"
#include "vr_disarmviz.hpp"
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>
#include "q_limits.h"
#include "strl_fn.h"
#include "common.h"
#include "pr_comp.h"
#include "edict.h"
#include "console.h"
#include "client.h"
#include "host.h"

#include "cvars/vr_cvars_agrunt.hpp"
#include "cvars/vr_cvars_debug.hpp"
#include "cvars/vr_cvars_player.hpp"
#include "vr_geom.hpp"
#include "vr_lines.hpp"
#include "vr_mpavatar.hpp"
#include "vr_text3d.hpp"
#include "vr_units.hpp"

#include "Zancle/Base/Limits.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Container/Array.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"


namespace qvr::disarmviz
{
namespace
{

using Reports = za::Array<Shown, MAX_SCOREBOARD + 1>;
seat::PerSeat<Reports, seat::Lifetime::Client, seat::Replication::Local> reports{"disarm reports"};
[[nodiscard]] bool                                                       fresh(double t)
{
    const double now = svstatus::local().mapTime;
    return t >= 0.0 && now >= t && now - t <= shownFresh;
}

// ---- drawing ----

void label(const char* text, const glm::vec3& at, const glm::vec3& eye)
{
    const glm::vec3 to = at - eye;
    text3d::queueOverlay(text, at, glm::vec3{0.f, glm::degrees(za::atan2(to.y, to.x)), 0.f}, 0.05f);
}

const glm::vec4 orange{1.f, 0.55f, 0.1f, 0.9f};
const glm::vec4 yellow{1.f, 0.95f, 0.15f, 1.f};
const glm::vec4 green{0.2f, 1.f, 0.3f, 1.f};
const glm::vec4 magenta{1.f, 0.25f, 1.f, 0.8f};
const glm::vec4 cyan{0.2f, 0.9f, 1.f, 0.8f};
const glm::vec4 red{1.f, 0.15f, 0.15f, 0.85f};
const glm::vec4 white{1.f, 1.f, 1.f, 0.85f};
const glm::vec4 blue{0.35f, 0.55f, 1.f, 0.9f};
const glm::vec4 grey{0.8f, 0.8f, 0.8f, 0.35f};

[[nodiscard]] glm::vec4 faint(glm::vec4 c)
{
    c.a *= 0.35f;
    return c;
}

[[nodiscard]] glm::vec4 hitColour(int what)
{
    switch (what)
    {
        case 1:
            return cyan;
        case 2:
            return red;
        case 4:
            return magenta;
        case 5:
            return yellow;
        default:
            return white;
    }
}

[[nodiscard]] bool tugged(int num)
{
    const auto& viz = qvr::localpose::host().disarm.world();
    for (int i = 0; i < viz.shapeCount; i++)
    {
        if (viz.shapes[static_cast<za::SizeT>(i)].kind == Tug && viz.shapes[static_cast<za::SizeT>(i)].num == num)
        {
            return true;
        }
    }
    return false;
}

[[nodiscard]] bool hovered(const Fists& pose, int num)
{
    if (!fresh(pose.fistTime))
    {
        return false;
    }
    return (pose.hover[0].weapon == num && pose.hover[0].takes) || (pose.hover[1].weapon == num && pose.hover[1].takes);
}

// (bots4) A wire capsule a..b of radius r (a sphere when they meet): a ring round each end across its axis, the four
// sides, and each end's two half rings away from the other end.
void capsule(const glm::vec3& a, const glm::vec3& b, float r, const glm::vec4& colour, float width)
{
    constexpr int   steps  = 16;
    const glm::vec3 d      = b - a;
    const float     len    = glm::length(d);
    const glm::vec3 axis   = len > 0.01f ? d / len : glm::vec3{0.f, 0.f, 1.f};
    const glm::vec3 helper = za::abs(axis.z) < 0.9f ? glm::vec3{0.f, 0.f, 1.f} : glm::vec3{1.f, 0.f, 0.f};
    const glm::vec3 u = glm::normalize(glm::cross(axis, helper)), v = glm::cross(axis, u);
    const auto      arc = [&](const glm::vec3& c, const glm::vec3& x, const glm::vec3& y, float from, float to)
    {
        for (int i = 0; i < steps; i++)
        {
            const float t0 = from + (to - from) * static_cast<float>(i) / steps;
            const float t1 = from + (to - from) * static_cast<float>(i + 1) / steps;
            lines::line(c + (x * za::cos(t0) + y * za::sin(t0)) * r,
                        c + (x * za::cos(t1) + y * za::sin(t1)) * r,
                        width,
                        colour,
                        colour);
        }
    };
    constexpr float pi = 3.14159265f;
    arc(a, u, v, 0.f, 2.f * pi);
    arc(b, u, v, 0.f, 2.f * pi);
    arc(a, u, -axis, 0.f, pi);
    arc(a, v, -axis, 0.f, pi);
    arc(b, u, axis, 0.f, pi);
    arc(b, v, axis, 0.f, pi);
    if (len > 0.01f)
    {
        for (const glm::vec3& side : {u, -u, v, -v})
        {
            lines::line(a + side * r, b + side * r, width, colour, colour);
        }
    }
}

// (bots4) Player `num`'s volume of `kind` (PlayerGrab...), drawn and counted (the harness's line). Not the viewer's own.
void playerVolume(Reports& players, int viewer, int num, int kind, const glm::vec3& a, const glm::vec3& b, float r)
{
    if (num <= 0 || num > MAX_SCOREBOARD || num == viewer)
    {
        return;
    }
    constexpr float thin = 0.12f;
    switch (kind)
    {
        case PlayerGrab:
            capsule(a, b, r, orange, thin * 1.5f);
            break;
        case PlayerSpot:
            capsule(a, b, r, faint(orange), thin);
            break;
        case PlayerShotW:
            capsule(a, b, r, magenta, thin);
            break;
        case PlayerShotH:
            capsule(a, b, r, cyan, thin);
            break;
        default:
            return;
    }

    Shown& s = players[static_cast<za::SizeT>(num)];
    if (s.frame != host_framecount)
        s = Shown{host_framecount};
    if (kind == PlayerGrab && s.grabs < 2 && (!s.grabs || s.a[0] != a || s.b[0] != b))
    {
        s.a[s.grabs] = a;
        s.b[s.grabs] = b;
        ++s.grabs;
    }
    ++s.count;
}

// (bots4) A client (no server here): the other players' volumes rebuilt from their weapons as drawn here (mpavatar:
// a bot's placed by the server, a player's where his client drew it), by the rules the host sent (QVR_RULE: grab
// and pvp, the reach, the shot volumes). No hotspots (not sent): the line and the hand.
void clientPlayers(Reports& players, int viewer, int capacity)
{
    const float reach = vr_player_disarm_reach.value * 0.01f * units::metresToUnits();
    const bool  grab  = vr_player_disarm_pvp.value != 0.f && vr_player_disarm_grab.value != 0.f;
    const bool  shot  = (vr_player_disarm.value != 0.f || vr_player_disarm_pvp.value != 0.f) &&
                        vr_player_disarm_chance.value > 0.f;
    const int   parts = static_cast<int>(vr_agrunt_shotdisarm_parts.value);
    for (int e = 1; e <= za::min(capacity, MAX_SCOREBOARD); e++)
    {
        for (int side = 0; side < 2; side++)
        {
            glm::vec3 butt{0.f}, muzzle{0.f}, hand{0.f};
            if (e == viewer || !mpavatar::drawnWeapon(e, side, butt, muzzle, hand))
            {
                continue;
            }
            if (grab)
            {
                playerVolume(players, viewer, e, PlayerGrab, butt, muzzle, reach);
            }
            if (shot && parts != 1)
            {
                playerVolume(players, viewer, e, PlayerShotW, butt, muzzle, shotWeaponRadius + vr_agrunt_vol_shot_weapon.value);
            }
            if (shot && parts != 0)
            {
                playerVolume(players, viewer, e, PlayerShotH, hand, hand, shotHandRadius + vr_agrunt_vol_shot_hand.value);
            }
        }
    }
}

void drawShape(Reports& players, int viewer, const Fists& pose, const Shape& s)
{
    constexpr float thin = 0.12f, thick = 0.3f;
    switch (s.kind)
    {
        case PlayerGrab:
        case PlayerSpot:
        case PlayerShotW:
        case PlayerShotH:
            playerVolume(players, viewer, s.num, s.kind, s.a, s.b, s.radius);
            break;
        case WeaponHit:
        {
            // (its hull grown by the strike's units, and its line: the parry's)
            const bool      tug = tugged(s.num), hover = hovered(pose, s.num);
            const glm::vec4 c = tug ? green : hover ? yellow : orange;
            qvr::localpose::host().disarm.weaponHull(s.num, s.radius, c, tug || hover ? thick : thin * 1.5f);
            lines::line(s.a, s.b, thin, c, c);
            break;
        }
        case HandHit:
            qvr::localpose::host().disarm.handHull(s, orange, thin * 1.5f);
            break;
        case WeaponShot:
            qvr::localpose::host().disarm.weaponHull(s.num, s.radius, magenta, thin);
            break;
        case WeaponNear:
            qvr::localpose::host().disarm.weaponHull(s.num, s.radius, faint(magenta), thin);
            break;
        case HandShot:
            qvr::localpose::host().disarm.handHull(s, cyan, thin);
            break;
        case HandNear:
            qvr::localpose::host().disarm.handHull(s, faint(cyan), thin);
            break;
        case GripBlow:
            qvr::localpose::host().disarm.weaponHull(s.num, s.radius, red, thin);
            break;
        case LimbBlow:
            qvr::localpose::host().disarm.handHull(s, red, thin);
            break;
        case RagPart:
            qvr::localpose::host().disarm.limb(s, white, thin * 1.5f);
            break;
        case PlayerStrike:
            lines::line(s.a, s.b, thin * 2.f, white, white);
            lines::point(s.a, 1.2f, white);
            break;
        case PlayerSweep:
            lines::line(s.a, s.b, thin * 2.f, blue, blue);
            break;
        case DirYours:
            lines::line(s.a, s.b, thick, s.radius > 0.5f ? green : red, s.radius > 0.5f ? green : red);
            break;
        case DirBlade:
            lines::line(s.a, s.b, thick, white, white);
            break;
        case DirWay:
            lines::line(s.a, s.b, thin * 2.f, yellow, yellow);
            lines::point(s.a, 1.5f, yellow);
            break;
        case Tug:
        {
            // The hand to the grip, and its progress: a bar over the grip, filled green to the share won.
            lines::line(s.a, s.b, thick, green, green);
            const glm::vec3 bar = s.b + glm::vec3{0.f, 0.f, 6.f};
            const glm::vec3 span{0.f, 0.f, 8.f};
            lines::line(bar, bar + span, thick, grey, grey);
            lines::line(bar, bar + span * za::min(za::max(s.radius, 0.f), 1.f), thick * 2.f, green, green);
            break;
        }
        default:
            break;
    }
}

void drawFists(const Fists& pose)
{
    if (!fresh(pose.fistTime))
    {
        return;
    }
    for (int h = 0; h < 2; h++)
    {
        const Hover&    hv = pose.hover[h];
        const glm::vec4 c  = hv.takes ? yellow : grey;
        for (const glm::vec4& s : pose.fist[h])
        {
            lines::point(glm::vec3{s}, 2.f * s.w, glm::vec4{c.r, c.g, c.b, hv.takes ? 0.45f : 0.2f});
        }
        if (hv.weapon > 0)
        {
            // The fist's nearest sphere to the weapon's nearest surface point (green within the allowance).
            const glm::vec4 lc = hv.takes ? green : faint(white);
            lines::line(hv.from, hv.to, 0.15f, lc, lc);
            lines::point(hv.to, 0.8f, lc);
        }
    }
}

} // namespace

bool onImpl()
{
    return vr_debug_disarm.value != 0.f;
}


bool playerShown(int ent, Shown& out)
{
    if (ent <= 0 || ent > MAX_SCOREBOARD)
        return false;
    const auto& s = reports.get(seat::currentCtx({}))[static_cast<za::SizeT>(ent)];
    if (!s.count || s.frame < host_framecount - 1)
        return false;
    out = s;
    return true;
}
void draw(const glm::vec3& eye)
{
    if (!on())
    {
        return;
    }
    const auto ctx     = seat::currentCtx({});
    auto&      players = reports.get(ctx);
    if (!svstatus::local().active)
    {
        if (cls.state == ca_connected && !cls.demoplayback)
        {
            clientPlayers(players,
                          ctx.client().viewentity,
                          ctx.client().maxclients); // (bots4: a client's own rebuild of the other players' volumes)
        }
        return;
    }
    const auto& viz  = qvr::localpose::host().disarm.world();
    const auto& pose = qvr::localpose::host().disarm.fistsFor(ctx.index());
    if (fresh(viz.time))
    {
        {
            for (int i = 0; i < viz.shapeCount; i++)
            {
                drawShape(players, ctx.client().viewentity, pose, viz.shapes[static_cast<za::SizeT>(i)]);
            }
        }
        const float cm = 100.f / units::metresToUnits();
        for (int i = 0; i < viz.labelCount; i++)
        {
            // Its state, and each hand near it: how far its fist is, and whether a grip takes it.
            const Label& l = viz.labels[static_cast<za::SizeT>(i)];
            char         text[640];
            int          n = q_snprintf(text, sizeof(text), "%s", l.text);
            for (int h = 0; h < 2 && fresh(pose.fistTime); h++)
            {
                const Hover& hv = pose.hover[h];
                if (hv.weapon == l.num && n > 0 && n < static_cast<int>(sizeof(text)))
                {
                    n += q_snprintf(text + n,
                                    sizeof(text) - static_cast<za::SizeT>(n),
                                    "\n%s: %s %.1f cm (%.1f)%s",
                                    h == 0 ? "off" : "main",
                                    hv.takes ? "GRIP TAKES" : "fist",
                                    static_cast<double>(hv.gap * cm),
                                    static_cast<double>(hv.allowed * cm),
                                    hv.swept ? " swept" : "");
                }
            }
            label(text, l.at, eye);
        }
    }
    drawFists(pose);
    const double now = svstatus::local().mapTime;
    for (const Verdict& v : viz.verdicts)
    {
        if (v.time >= 0.0 && now >= v.time && now - v.time <= tugShown)
        {
            label(v.text, v.at, eye);
        }
    }
    if (viz.hitTime >= 0.0 && now >= viz.hitTime && now - viz.hitTime <= hitShown)
    {
        const glm::vec4 c = hitColour(viz.hitWhat);
        const glm::vec3 x{3.f, 0.f, 0.f}, y{0.f, 3.f, 0.f}, z{0.f, 0.f, 3.f};
        lines::point(viz.hitAt, 2.5f, c);
        lines::line(viz.hitAt - x, viz.hitAt + x, 0.25f, c, c);
        lines::line(viz.hitAt - y, viz.hitAt + y, 0.25f, c, c);
        lines::line(viz.hitAt - z, viz.hitAt + z, 0.25f, c, c);
        label(viz.hitText, viz.hitAt + glm::vec3{0.f, 0.f, 5.f}, eye);
    }
}

} // namespace qvr::disarmviz
