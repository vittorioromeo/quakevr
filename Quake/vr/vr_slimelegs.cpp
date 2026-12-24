// SlimeVR Server VMC input, independent of the OpenXR runtime. Only the local headset owns this socket.
#ifdef _WIN32
    #ifndef NOMINMAX
        #define NOMINMAX
    #endif
    #include <winsock2.h>
#endif
#include "vr_slimelegs.hpp"
#include "vr_bodytrack.hpp"
#include "vr_timescale.hpp"
#include "vr_move.hpp"
#include "cvars/vr_cvars_bodytrack.hpp"
#include "cmd.h"
#include "console.h"
#include "sys.h"
#include <glm/gtc/quaternion.hpp>
#include <glm/gtc/constants.hpp>
#include <glm/vec2.hpp>
#include "vr_seat_ctx.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Exp.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Round.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Base/IsFinite.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Memcpy.hpp"
#include "Zancle/Base/Memcmp.hpp"
#include "Zancle/Base/Memchr.hpp"
#include <cstdio>

namespace qvr::slimelegs
{
namespace
{
using V = glm::vec3;
using Q = glm::quat;
constexpr V      down{0, 0, -1};
constexpr double stale = 0.20;
struct Bones
{
    Q        q[10]{};
    unsigned mask{};
    float    stamp{-1.f};
};

// OSC strings include a zero terminator and padding. SlimeVR sends one flat
// bundle per skeleton update. Never combine joints from different datagrams.
struct Reader
{
    const unsigned char* p;
    int                  left;
    unsigned             word()
    {
        const unsigned n = (unsigned(p[0]) << 24) | (unsigned(p[1]) << 16) | (unsigned(p[2]) << 8) | p[3];
        p += 4;
        left -= 4;
        return n;
    }
    float real()
    {
        const unsigned n = word();
        float          f;
        ZA_MEMCPY(&f, &n, 4);
        return f;
    }
    const char* string()
    {
        const auto* end = static_cast<const unsigned char*>(ZA_MEMCHR(p, 0, left));
        if (!end)
            return nullptr;
        const int n = (int(end - p) + 4) & ~3;
        if (n > left)
            return nullptr;
        const char* s = reinterpret_cast<const char*>(p);
        p += n;
        left -= n;
        return s;
    }
    bool message(Bones& b)
    {
        const char* addr = string();
        if (!addr)
            return false;
        const char* types = string();
        if (!types)
            return false;
        if (!ZA_STRCMP(addr, "/VMC/Ext/T") && !ZA_STRCMP(types, ",f") && left == 4)
        {
            b.stamp = real();
            return ZA_ISFINITE(b.stamp) && b.stamp >= 0.f;
        }
        if (!ZA_STRCMP(addr, "/VMC/Ext/OK") && !ZA_STRCMP(types, ",i") && left == 4)
            return word() == 1;
        if (ZA_STRCMP(addr, "/VMC/Ext/Bone/Pos"))
            return true;
        if (ZA_STRCMP(types, ",sfffffff"))
            return false;
        const char* name = string();
        if (!name || left != 28)
            return false;
        constexpr const char* names[] =
            {"Hips",
             "LeftUpperLeg",
             "LeftLowerLeg",
             "RightUpperLeg",
             "RightLowerLeg",
             "LeftFoot",
             "RightFoot",
             "Spine",
             "Chest",
             "UpperChest"};
        for (int i = 0; i < 10; i++)
        {
            if (ZA_STRCMP(name, names[i]))
                continue;
            p += 12;
            left -= 12;
            const float x = real(), y = real(), z = real(), w = real();
            const Q     q{w, x, y, z};
            const float n = glm::dot(q, q);
            if (!(n > 0.81f && n < 1.21f) || (b.mask & (1u << i)))
                return false;
            b.q[i] = glm::normalize(q);
            b.mask |= 1u << i;
            break;
        }
        return true;
    }
    bool bundle(Bones& b)
    {
        if (left < 16 || ZA_MEMCMP(p, "#bundle", 8))
            return false;
        p += 16;
        left -= 16;
        while (left >= 4)
        {
            const unsigned size = word();
            if (!size || size > unsigned(left) || (size & 3) || !Reader{p, int(size)}.message(b))
                return false;
            p += size;
            left -= int(size);
        }
        return !left && (b.mask & 31u) == 31u;
    }
};

struct Leg
{
    Q      neutral[3]{};
    Q      shoe{1, 0, 0, 0};
    V      upper{down}, lower{down}, prev{}, velocity{};
    float  peak{}, elapsed{};
    V      windup{};
    float  highSpeed{};
    bool   arc{};
    double quiet{-1}, strikeUntil{};
    bool   armed{};
};
struct Session
{
    Leg    legs[2]{};
    Q      reference{1, 0, 0, 0}, hipRest{1, 0, 0, 0}, chestRest{1, 0, 0, 0};
    Q      hip{1, 0, 0, 0}, chest{1, 0, 0, 0};
    bool   hasChest{};
    V      push{}, target{};
    float  drop{};
    bool   aligned{}, live{};
    int    mode{}, port{}, tag{}, count{}, rejected{};
    double last{-1}, lastTick{-1}, alignAt{-1}, tagUntil{}, retry{};
    float  stamp{-1}, weight{}, offset{}, yaw{};
    char   line[96]{};
#ifdef _WIN32
    SOCKET        sock = INVALID_SOCKET;
    unsigned char packet[16384]{};
    ~Session()
    {
        if (sock != INVALID_SOCKET)
        {
            closesocket(sock);
            WSACleanup();
        }
    }
#endif
};
// Only seat zero owns the PC headset, including in mixed split-screen.
Session* currentSession()
{
    Session* out = nullptr;
    seat::withLocalSeat(0, [&](const SeatCtx& ctx) {
        out = &seat::part<Session>(ctx.mutableSeat(), seat::Part::SlimeLegs);
    });
    return out;
}
#ifdef _WIN32
void closeInput(Session& s)
{

    auto& sock = s.sock;
    if (sock != INVALID_SOCKET)
    {
        closesocket(sock);
        WSACleanup();
        sock = INVALID_SOCKET;
    }
}
bool receive(Session& s, Bones& latest, double now)
{

    auto& sock   = s.sock;
    auto& packet = s.packet;
    if (sock == INVALID_SOCKET)
    {
        if (now < s.retry)
            return false;
        s.retry = now + 2;
        WSADATA w{};
        if (WSAStartup(MAKEWORD(2, 2), &w))
            return false;
        sock = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
        if (sock == INVALID_SOCKET)
        {
            WSACleanup();
            return false;
        }
        sockaddr_in a{};
        a.sin_family      = AF_INET;
        a.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
        a.sin_port        = htons(static_cast<unsigned short>(s.port));
        u_long nb         = 1;
        if (ioctlsocket(sock, FIONBIO, &nb) || bind(sock, reinterpret_cast<sockaddr*>(&a), sizeof(a)))
        {
            Con_Printf("SlimeVR: cannot open loopback UDP %d\n", s.port);
            closeInput(s);
            return false;
        }
    }
    bool got = false;
    for (int i = 0; i < 32; i++)
    {
        const int n = recv(sock, reinterpret_cast<char*>(packet), sizeof(packet), 0);
        if (n == SOCKET_ERROR)
            break;
        Bones b;
        if (!Reader{packet, n}.bundle(b))
        {
            s.rejected++;
            continue;
        }
        if (b.stamp >= 0 && b.stamp <= (got ? latest.stamp : s.stamp) && now - s.last < stale)
            continue;
        latest = b;
        got    = true;
    }
    return got;
}
#else
void closeInput(Session& s)
{
}
bool receive(Session& s, Bones&, double)
{
    return false;
}
#endif
V rotate(const V& v, float yaw)
{
    const float r = glm::radians(yaw);
    return {v.x * za::cos(r) - v.y * za::sin(r), v.x * za::sin(r) + v.y * za::cos(r), v.z};
}
V axes(V u)
{
    return {u.z, -u.x, u.y}; // Unity right/up/forward to Quake forward/left/up
}
V direction(Q q)
{
    return axes(q * V{0, -1, 0});
}
float heading(Q q)
{
    const V axis = axes(q * V{0, 0, 1});
    return za::atan2(axis.y, axis.x);
}
V unit(V a, V fallback)
{
    return glm::dot(a, a) > 1e-6f ? glm::normalize(a) : fallback;
}
void align()
{
    auto* session = currentSession();
    if (!session)
        return;
    auto& s   = *session;
    s.tag     = 0;
    s.alignAt = Sys_DoubleTime() + 1.;
    s.aligned = false;
    s.weight  = 0;
}
void report()
{
    auto* session = currentSession();
    if (!session)
        return;
    auto& s = *session;
    Con_Printf("SlimeVR: %s, %d frames, %d rejected, weight %.2f\n", status(0), s.count, s.rejected, s.weight);
    if (s.aligned)
        Con_Printf("  alignment %.1f hip %.1f chest %.1f blend %.2f\n",
                   glm::degrees(heading(s.reference)),
                   glm::degrees(heading(s.hip)),
                   glm::degrees(heading(s.chest)),
                   torso().weight);
    for (const Leg& l : s.legs)
        Con_Printf("  displacement %.3f %.3f %.3f m armed %d toe %.2f %.2f %.2f\n",
                   l.prev.x,
                   l.prev.y,
                   l.prev.z,
                   int(l.armed),
                   axes(l.shoe * V{0, 0, 1}).x,
                   axes(l.shoe * V{0, 0, 1}).y,
                   axes(l.shoe * V{0, 0, 1}).z);
}

// Detector coordinates stay in the tracking room. Stick movement, snap turns
// and generated Quest legs cannot add velocity. Arm only after settling.
int gesture(Session& s, Leg& l, V foot, float dt, double now, bool allowed, float yaw, float head)
{

    const V delta = foot - l.prev;
    l.prev        = foot;
    if (!allowed || dt <= 0.f || dt > 0.09f || glm::length(delta) > 0.26f)
    {
        l.armed     = false;
        l.quiet     = -1;
        l.peak      = 0;
        l.velocity  = {};
        l.highSpeed = 0.f;
        return 0;
    }
    l.velocity        = glm::mix(l.velocity, delta / dt, 1.f - za::exp(-dt / 0.04f));
    const float r     = glm::length(glm::vec2(foot));
    const float speed = za::clamp(vr_bodytrack_slime_speed.value, 0.5f, 4.f);
    const float reach = za::clamp(vr_bodytrack_slime_range.value, 0.12f, 0.55f);
    if (r < 0.10f && foot.z < 0.07f && glm::length(l.velocity) < 0.35f)
    {
        if (l.quiet < 0)
            l.quiet = now;
        if (now - l.quiet > 0.18)
        {
            l.armed     = true;
            l.peak      = 0;
            l.highSpeed = 0.f;
        }
    }
    else
        l.quiet = -1;
    if (!l.armed)
        return 0;
    l.peak              = za::max(l.peak, foot.z);
    const float clock   = za::clamp(timescale::current(), 0.05f, 1.f);
    const V     pos     = rotate(foot, yaw - head);
    V           v       = rotate(l.velocity, yaw - head) / clock;
    const float height  = za::max(0.f, foot.z - s.drop);
    const float out     = (pos.x * v.x + pos.y * v.y) / za::max(r, 0.01f);
    const float lateral = (pos.x * v.y - pos.y * v.x) / za::max(r, 0.01f);
    int         impulse = 0;
    // Wait briefly for extension. A straight side kick rises, a shin
    // sweep stays low, and the fastest part often precedes contact.
    if (r >= reach && pos.x >= -0.18f * r && out >= speed && out >= za::abs(lateral))
    {
        if (!l.highSpeed)
        {
            l.arc     = false;
            l.elapsed = 0.f;
        }
        if (out > l.highSpeed)
        {
            l.highSpeed = out;
            l.windup    = v;
        }
    }
    if (r >= reach * 0.8f && pos.x > -0.08f && height < 0.18f && za::abs(lateral) >= speed &&
        za::abs(lateral) > za::abs(out) && (!l.highSpeed || za::abs(lateral) > l.highSpeed))
    {
        if (!l.highSpeed || !l.arc)
            l.elapsed = 0.f;
        l.arc       = true;
        l.highSpeed = za::abs(lateral);
        l.windup    = v;
    }
    if (l.highSpeed)
        l.elapsed += dt * clock;
    float measured = 0.f;
    if (l.peak > reach * 0.5f && height < 0.12f && r < reach && v.z <= -speed)
    {
        impulse  = 114;
        measured = -v.z;
    }
    else if (l.highSpeed && (l.elapsed >= 0.085f || (l.arc ? za::abs(lateral) : out) < 0.5f * l.highSpeed))
    {
        v        = l.windup;
        measured = l.highSpeed;
        impulse  = height < 0.18f && (l.arc || za::abs(v.y) > 1.5f * za::abs(v.x)) ? 113 : 19;
    }
    if (!impulse)
        return 0;
    // The high nibble carries the kick heading relative to the head, in 15
    // degree steps. The sweep's low bit 3 selects the direction of its arc.
    // A vertical stomp has no reliable azimuth. Default to the space
    // directly in front of the player instead of amplifying IMU jitter.
    const float degrees = r < 0.08f ? 0.f : glm::degrees(za::atan2(pos.y, pos.x));
    const int   sector  = za::clamp(int(za::round(degrees / 15.f)), -7, 7);
    const float top     = za::clamp(vr_bodytrack_slime_maxspeed.value, speed + 0.1f, 8.f);
    const float power   = 0.55f + za::clamp((measured - speed) / (top - speed), 0.f, 1.f);
    s.tag      = ((sector + 8) << 4) | VrKick::active | VrKick::posed | ((impulse == 113 && lateral > 0.f) ? 8 : 0);
    s.push     = rotate(glm::normalize(v), head) * (power * 8.f);
    s.target   = rotate(foot, yaw) * 40.f;
    s.target.z = impulse == 114 ? 2.f : 3.f + height * 40.f;
    // Offset from hip centre to ankle and toe.
    s.target += rotate(V{0.f, &l == s.legs ? 4.f : -4.f, 0.f}, head);
    if (r > 0.08f)
        s.target += rotate(V{pos.x, pos.y, 0.f}, head) * (8.f / r);
    if (glm::length(s.target) > 47.f)
        s.target = glm::normalize(s.target) * 47.f;
    s.tagUntil    = now + 0.20;
    l.strikeUntil = now + 0.35;
    l.armed       = false;
    if (vr_bodytrack_slime_debug.value)
        Con_Printf("SlimeVR: %s impulse %d angle %d reach %.2f speed %.2f power %.2f height %.2f\n",
                   &l == s.legs ? "left" : "right",
                   impulse,
                   sector * 15,
                   r,
                   measured,
                   power,
                   height);
    return impulse;
}
} // namespace

const char* status(int)
{
    auto* session = currentSession();
    if (!session)
        return "No headset seat";
    auto&       s    = *session;
    auto&       line = s.line;
    const char* text = !s.mode          ? "Off"
                       : !s.live        ? "Waiting for VMC"
                       : s.alignAt >= 0 ? "Stand straight"
                       : !s.aligned     ? "Select Align Legs"
                                        : "Tracking legs";
    snprintf(line, sizeof(line), "%s   UDP %d", text, s.port ? s.port : 39539);
    return line;
}
void init()
{
    Cmd_AddCommand("vr_slime_align", align);
    Cmd_AddCommand("vr_slime_status", report);
}
int sample(V& push, V& foot)
{
    auto* session = currentSession();
    if (!session)
        return 0;
    auto& s = *session;
    if (!s.mode || !s.tag || Sys_DoubleTime() >= s.tagUntil)
        return 0;
    push = s.push;
    foot = s.target;
    return s.tag;
}

int frame(bool allowed, float headYaw, float turnYaw, float drop)
{
    auto* session = currentSession();
    if (!session)
        return 0;
    auto&     s    = *session;
    const int mode = vr_bodytrack_slime.value >= 2 ? 2 : vr_bodytrack_slime.value >= 1 ? 1 : 0;
    if (!mode && !s.mode)
        return 0;
    const float requested = vr_bodytrack_slime_port.value;
    const int   port      = requested >= 1024.f && requested <= 65535.f ? int(requested) : 39539;
    if (mode != s.mode || port != s.port)
    {
        closeInput(s);
        s      = Session{};
        s.mode = mode;
        s.port = port;
    }
    if (!mode)
        return 0;
    const double now  = Sys_DoubleTime();
    const float  tick = float(za::clamp(now - s.lastTick, 0., 0.05));
    s.lastTick        = now;
    Bones      b;
    const bool got = receive(s, b, now);
    const bool gap = s.last < 0 || now - s.last > stale;
    if (gap)
    {
        s.live = false;
        s.tag  = 0;
    }
    if (!got)
    {
        if (!s.live)
            s.weight = za::max(0.f, s.weight - tick * 6.f);
        return 0;
    }
    if (gap)
        s.weight = 0.f;
    const float dt = gap ? 0.f : float(now - s.last);
    s.count++;
    s.last           = now;
    s.stamp          = b.stamp;
    s.live           = true;
    const bool reset = s.alignAt >= 0 && now >= s.alignAt;
    if (reset)
    {
        s.alignAt = -1;
        s.aligned = true;
        s.offset  = headYaw - turnYaw;
        // Changing the zero pose alone leaves the axes of a swing in the
        // old VMC room. Express both current and neutral rotations in the
        // facing frame first. Unity Y yaw has the opposite sign to Quake Z.
        s.reference = glm::angleAxis(heading(b.q[0]), V{0, 1, 0});
        s.hipRest   = glm::conjugate(s.reference * b.q[0]);
        s.hasChest  = false;
    }
    if (!s.aligned)
        return 0;
    s.drop                = za::clamp(drop, 0.f, 0.55f);
    s.yaw                 = s.offset + turnYaw;
    s.weight              = za::min(1.f, s.weight + dt * 5.f);
    const float tau       = za::clamp(vr_bodytrack_slime_smooth.value, 0.f, 0.15f);
    const float alpha     = gap || reset || tau <= 0.f ? 1.f : 1.f - za::exp(-dt / tau);
    const Q     hips      = s.reference * b.q[0];
    s.hip                 = glm::normalize(glm::slerp(s.hip, hips * s.hipRest, alpha));
    const bool chestValid = (b.mask & 0x180u) == 0x180u;
    if (chestValid)
    {
        const Q chest = hips * b.q[7] * b.q[8] * ((b.mask & 0x200u) ? b.q[9] : Q{1, 0, 0, 0});
        if (reset)
        {
            s.chestRest = glm::conjugate(chest);
            s.hasChest  = true;
        }
        s.chest = glm::normalize(glm::slerp(s.chest, chest * s.chestRest, alpha));
    }
    else
        s.hasChest = false;
    int attack = 0;
    for (int i = 0; i < 2; i++)
    {
        Leg&    l     = s.legs[i];
        const Q upper = hips * b.q[1 + 2 * i], lower = upper * b.q[2 + 2 * i];
        // Without dedicated foot sensors SlimeVR sends the identity local
        // foot rotation, effectively carrying the foot with the lower leg.
        const Q shoe = lower * ((b.mask & (1u << (5 + i))) ? b.q[5 + i] : Q{1, 0, 0, 0});
        if (reset)
        {
            l            = Leg{};
            l.neutral[0] = glm::conjugate(upper);
            l.neutral[1] = glm::conjugate(lower);
            l.neutral[2] = glm::conjugate(shoe);
        }
        l.shoe       = glm::normalize(glm::slerp(l.shoe, shoe * l.neutral[2], alpha));
        const V shin = direction(lower * l.neutral[1]);
        // Without thighs we can observe only shin inclination. Approximate
        // a straight leg, with a forward bend for a tucked heel.
        V thigh = direction(upper * l.neutral[0]);
        if (mode == 1)
        {
            // Recover a forward knee from a tucked heel even after a
            // physical turn. The calf's yaw supplies its own forward axis.
            const V axis    = (lower * l.neutral[1]) * V{0, 0, 1};
            const V forward = unit(V{axis.z, -axis.x, 0.f}, V{1, 0, 0});
            thigh           = shin - 2.f * za::min(0.f, glm::dot(forward, shin)) * forward;
        }
        l.upper      = unit(glm::mix(l.upper, thigh, alpha), down);
        l.lower      = unit(glm::mix(l.lower, shin, alpha), down);
        const V foot = (l.upper + l.lower - 2.f * down) * 0.43f;
        const int hit = gesture(s, l, foot, dt, now, !attack && allowed && vr_bodytrack_slime_kicks.value != 0.f && !reset, s.yaw, headYaw);
        if (hit)
            attack = hit;
    }
    // A deliberate slow push can move a loose object without a combat
    // impulse. Keep attack packets intact throughout their delivery window.
    if (!attack && allowed && now >= s.tagUntil)
    {
        const Leg&  l     = glm::length(s.legs[0].velocity) > glm::length(s.legs[1].velocity) ? s.legs[0] : s.legs[1];
        const float speed = glm::length(l.velocity) / za::clamp(timescale::current(), 0.05f, 1.f);
        if (speed >= 0.22f && speed < za::clamp(vr_bodytrack_slime_speed.value, 0.5f, 4.f) &&
            glm::dot(l.velocity, l.prev) > 0.f && glm::length(l.prev) > 0.08f && !l.highSpeed)
        {
            s.tag      = 0x80 | VrKick::posed;
            s.tagUntil = now + 0.045;
            s.push     = rotate(glm::normalize(l.velocity), s.yaw) * za::min(2.8f, speed * 1.6f);
            s.target   = rotate(l.prev, s.yaw) * 40.f + rotate(V{5.f, &l == s.legs ? 4.f : -4.f, 0.f}, headYaw);
            s.target.z = 3.f + 40.f * za::max(0.f, l.prev.z - s.drop);
        }
    }
    return attack;
}

bodytrack::Trunk torso()
{
    bodytrack::Trunk t{};
    auto*            s = currentSession();
    if (!s || !s->aligned || !s->hasChest || !s->mode || s->weight <= 0.f)
        return t;
    t.weight  = s->weight * za::clamp(vr_bodytrack_slime_torso.value, 0.f, 1.f);
    t.hipsYaw = s->yaw + glm::degrees(heading(s->hip));
    t.twist   = glm::degrees(heading(s->chest) - heading(s->hip));
    // Keep the neck anchored to the headset. Use the middle of the
    // pelvis and chest orientations to approximate the spine direction.
    const V spine = rotate(-direction(glm::slerp(s->hip, s->chest, 0.5f)), s->yaw);
    t.dir         = unit(V{spine.x, spine.y, 0.f}, V{0.f});
    t.tilt        = za::atan2(glm::length(glm::vec2{spine}), za::max(0.1f, spine.z));
    return t;
}

bodytrack::FootAxes leg(int side, const V& hip, float thigh, float shin, float floor, float gait, float keep, V& foot, V& knee)
{
    auto* session = currentSession();
    if (!session)
        return {};
    auto& s = *session;
    if (s.weight <= 0.f || keep <= 0.f)
        return {};
    const Leg&  l      = s.legs[side];
    const float walk   = za::clamp(vr_bodytrack_slime_walk.value, 0.f, 1.f);
    const float strike = za::clamp(float(l.strikeUntil - Sys_DoubleTime()) * 8.f, 0.f, 1.f);
    const float motion = 1.f - za::clamp(gait, 0.f, 1.f) * (1.f - walk) * (1.f - strike);
    const float w      = za::clamp(vr_bodytrack_slime_weight.value * keep * motion * s.weight, 0.f, 1.f);
    const V     upper = rotate(l.upper, s.yaw), lower = rotate(l.lower, s.yaw);
    V           at = hip + upper * thigh + lower * shin;
    at.z           = za::max(at.z, floor);
    foot           = glm::mix(foot, at, w);
    const V axis   = unit(at - hip, down);
    const V bend   = upper - axis * glm::dot(axis, upper);
    if (glm::dot(bend, bend) > 0.001f)
        knee = unit(glm::mix(knee, glm::normalize(bend), w), knee);
    return {rotate(axes(l.shoe * V{0, 0, 1}), s.yaw),
            rotate(axes(l.shoe * V{0, 1, 0}), s.yaw),
            w * za::clamp(vr_bodytrack_slime_feet.value, 0.f, 1.f)};
}
} // namespace qvr::slimelegs
