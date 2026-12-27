// SlimeVR Server VMC input, independent of the OpenXR runtime. Only the local headset owns this socket.
#ifdef _WIN32
    #ifndef NOMINMAX
        #define NOMINMAX
    #endif
    #include <winsock2.h>
#endif
#include "vr_slimelegs.hpp"
#include "vr_bodytrack.hpp"
#include "vr_legstrike.hpp"
#include "vr_legstrike_replay.hpp"
#include "vr_timescale.hpp"
#include "vr_move.hpp"
#include "vr_units.hpp"
#include "vr_geom.hpp"
#include "vr_game_values.hpp" // (every platform: StrikeImpulse)
#include "vr_avatar.hpp"
#include "vr_backend.hpp"
#include "vr_body_queries.hpp"
#include "vr_main.hpp"
#include "vr_view.hpp"
#include "client.h"
#include "vr_seat.hpp"
#include "vr_testkit.hpp"
#include "cvars/vr_cvars_bodytrack.hpp"
#include "tunables/vr_tunables_flat.hpp"
#include "tunables/vr_tunables_misc_b.hpp"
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
#include "Zancle/Math/Sqrt.hpp"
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
// A strike the player made while the picture stood still counts as it goes on, up to so long ago (s). After a longer
// stall (a map that loaded) none of those that waited does.
constexpr float  strikeAge = 0.50f;
constexpr double stall     = 1.0;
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
            if (name[0] != names[i][0] || ZA_STRCMP(name, names[i]))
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

// How a part of a leg turned between the last two samples (rad/s, the VMC room's or the leg's axes), for what is drawn
// between them and up to the display time. Calmed: less of it as the turn slows down or changes its way, so that a kick
// that stops or turns back is not drawn past its end.
struct Turning
{
    V    last{};
    V    rate{};
    void note(const V& turn, float dt)
    {
        const V     now = turn / dt;
        const float n = glm::length(now), before = glm::length(last);
        rate = n > 1e-4f && before > 1e-4f
                   ? now * za::max(0.f, glm::dot(now, last) / (n * before)) * za::min(1.f, n / before)
                   : V{0.f};
        last = now;
    }
    [[nodiscard]] Q ahead(float seconds) const
    {
        const float speed = glm::length(rate);
        return speed > 1e-4f ? glm::angleAxis(za::min(speed * seconds, 0.6f), rate / speed) : Q{1, 0, 0, 0};
    }
};
struct Leg
{
    Q     neutral[3]{};
    float thighUnits{}, shinUnits{};
    Q     shoe{1, 0, 0, 0}, rawShoe{1, 0, 0, 0};
    // The sample the turning is measured from, and what of the leg turns.
    V       fromThigh{}, fromShin{};
    Q       fromShoe{1, 0, 0, 0};
    Turning thighTurn{}, shinTurn{}, shoeTurn{};
    V       upper{down}, lower{down};
    V       rawThigh{}, rawShin{};
    double  strikeUntil{};
    float   share{}, gait{}; // of the pose drawn last: how much of it is tracked, how much the walk's animation

    legstrike::Foot foot;
};
struct Tracking
{
    int    pending{};
    bool   sending{}, chestCalibrated{};
    Leg    legs[2]{};
    Q      reference{1, 0, 0, 0}, hipRest{1, 0, 0, 0}, chestRest{1, 0, 0, 0};
    Q      hip{1, 0, 0, 0}, chest{1, 0, 0, 0};
    bool   hasChest{};
    V      push{}, target{};
    bool   contact{}, allowed{};
    int    impulse{}, striker{};
    float  head{}, power{};
    float  drop{};
    bool   aligned{}, live{};
    int    mode{}, port{}, tag{}, count{}, rejected{};
    int    late{}, mostWaited{}; // packets out of order or doubled, the most samples a frame found waiting
    float  longest{};            // the longest between two frames that read some, s
    double last{-1}, lastTick{-1}, alignAt{-1}, tagUntil{}, retry{};
    double strikeClock{1}; // the strike detector's: the samples' own times, whenever they were read
    double turnFrom{-1};   // the server's time of the sample the turning is measured from (< 0: none)
    double clockLag{};     // this clock less the server's, by the packets that waited least to be read
    double sampled{};      // when the last sample was made, on this clock
    float  ahead{};        // seconds the drawn legs are ahead of it
    float  stamp{-1}, weight{}, offset{}, yaw{};
    char   line[96]{};
};
struct Session : Tracking
{
    Session()                          = default;
    Session(const Session&)            = delete;
    Session& operator=(const Session&) = delete;
    void     reset()
    {
        static_cast<Tracking&>(*this) = Tracking{};
    }
    // The samples since the last frame, the oldest first: about half a second of them, which only a stall fills.
    Bones waiting[64]{};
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
    if (seat::currentIsDesk())
        return nullptr;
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
// Every sample that came since the last frame, into `waiting`: how many.
int receive(Session& s, double now)
{

    auto& sock   = s.sock;
    auto& packet = s.packet;
    if (sock == INVALID_SOCKET)
    {
        if (now < s.retry)
            return 0;
        s.retry = now + 2;
        WSADATA w{};
        if (WSAStartup(MAKEWORD(2, 2), &w))
            return 0;
        sock = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
        if (sock == INVALID_SOCKET)
        {
            WSACleanup();
            return 0;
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
            return 0;
        }
        // A full buffer drops the newest packets: room for a few seconds.
        const int room = 1 << 20;
        setsockopt(sock, SOL_SOCKET, SO_RCVBUF, reinterpret_cast<const char*>(&room), sizeof(room));
    }
    constexpr int most  = sizeof(s.waiting) / sizeof(s.waiting[0]);
    int           count = 0;
    for (int i = 0; i < 1024; i++)
    {
        const int n = recv(sock, reinterpret_cast<char*>(packet), sizeof(packet), 0);
        if (n == SOCKET_ERROR && WSAGetLastError() != WSAEMSGSIZE)
            break;
        Bones b;
        if (n == SOCKET_ERROR || !Reader{packet, n}.bundle(b))
        {
            s.rejected++;
            continue;
        }
        // Out of order or doubled. Not after a silence, nor far back: a server started anew.
        const float before = count ? s.waiting[count - 1].stamp : s.stamp;
        if (b.stamp >= 0.f && b.stamp <= before && (now - s.last < stale || (count && before - b.stamp < 1.f)))
        {
            s.late++;
            continue;
        }
        if (count && b.stamp < 0.f && before < 0.f)
            count--; // (without times only the newest tells anything)
        else if (count == most)
        {
            for (int k = 1; k < most; k++)
                s.waiting[k - 1] = s.waiting[k];
            count--;
        }
        s.waiting[count++] = b;
    }
    s.mostWaited = za::max(s.mostWaited, count);
    if (count && s.last >= 0)
        s.longest = za::max(s.longest, float(now - s.last));
    return count;
}
#else
void closeInput(Session& s)
{
}
int receive(Session&, double)
{
    return 0;
}
#endif
V rotate(const V& v, float yaw)
{
    return legstrike::turned(v, yaw);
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
    Con_Printf("SlimeVR: %s, %d samples, %d rejected, weight %.2f\n", status(0), s.count, s.rejected, s.weight);
    Con_Printf("SlimeVR: %d late, at most %d samples a frame, at most %.0f ms between two frames with some\n",
               s.late,
               s.mostWaited,
               s.longest * 1000.f);
    if (s.aligned)
        Con_Printf("  alignment %.1f hip %.1f chest %.1f blend %.2f\n",
                   glm::degrees(heading(s.reference)),
                   glm::degrees(heading(s.hip)),
                   glm::degrees(heading(s.chest)),
                   torso().weight);
    for (const Leg& l : s.legs)
    {
        V          ankle{}, pole{1, 0, 0};
        const auto axesAt = leg(&l == s.legs ? 0 : 1, V{0, 0, 0.86f}, 0.43f, 0.43f, 0.f, 0.f, 1.f, ankle, pole);
        Con_Printf("  reference ankle target %.3f m horizontal %.3f m high, stretch %.3f\n",
                   glm::length(glm::vec2{ankle}),
                   ankle.z,
                   axesAt.stretch);
        Con_Printf("  displacement %.3f %.3f %.3f m armed %d toe %.2f %.2f %.2f\n",
                   l.foot.at.x,
                   l.foot.at.y,
                   l.foot.at.z,
                   int(l.foot.armed),
                   axes(l.shoe * V{0, 0, 1}).x,
                   axes(l.shoe * V{0, 0, 1}).y,
                   axes(l.shoe * V{0, 0, 1}).z);
    }
}

// Only extend a reaching leg. Keep motion thresholds, ankle height and
// power in actual tracking space, so extra reach cannot trigger attacks.
float extension(const V& upper, const V& lower)
{
    const float r = glm::length(glm::vec2{upper + lower}) * 0.43f;
    const float t = za::clamp((r - 0.40f) / 0.40f, 0.f, 1.f);
    return 1.f + za::clamp(vr_bodytrack_slime_stretch.value, 0.f, 0.25f) * t * t * (3.f - 2.f * t);
}

// Use the last fitted avatar lengths. Before the first body pose, fall
// back to the calibrated reference skeleton. The classifier deliberately
// uses normalized lengths so changing render scale cannot fake velocity.
V ankleUnits(const Leg& leg)
{
    const float ref = 0.43f * units::bodyScale() * units::metresToUnits();
    return (leg.rawThigh - down) * (leg.thighUnits > 0.f ? leg.thighUnits : ref) +
           (leg.rawShin - down) * (leg.shinUnits > 0.f ? leg.shinUnits : ref);
}
V extendContact(V point, const Leg& leg)
{
    if (glm::length(point) > 47.f)
        point = glm::normalize(point) * 47.f;
    const float gain = za::min(extension(leg.rawThigh, leg.rawShin), 47.f / za::max(1.f, glm::length(glm::vec2{point})));
    return {point.x * gain, point.y * gain, point.z};
}

// The way from one direction, or one rotation, to another: the axis times the angle.
V turnOf(const V& from, const V& to)
{
    const V     c = glm::cross(from, to);
    const float n = glm::length(c);
    return n > 1e-6f ? c * (za::atan2(n, glm::dot(from, to)) / n) : V{0.f};
}
V turnOf(const Q& from, const Q& to)
{
    Q d = to * glm::conjugate(from);
    if (d.w < 0.f)
        d = -d;
    const V     c{d.x, d.y, d.z};
    const float n = glm::length(c);
    return n > 1e-6f ? c * (2.f * za::atan2(n, d.w) / n) : V{0.f};
}

// A new sample: when it was made on this clock, and how fast the legs turn from the one before it. The server's stamps
// say how far apart two samples are; when they were read here only says when a frame looked.
void noteSample(Session& s, const Bones& b, double now, bool fresh)
{
    const double stamp = b.stamp >= 0.f ? double(b.stamp) : now;
    const double lag   = now - stamp;
    s.clockLag         = fresh ? lag : za::min(lag, s.clockLag + 0.00002); // (the clocks may drift by a little)
    s.sampled          = stamp + s.clockLag;
    const double since = stamp - s.turnFrom;
    if (!fresh && s.turnFrom >= 0 && since >= 0. && since < 0.004)
        return; // (too close together to tell a speed by: with the next one)
    const bool known = !fresh && s.turnFrom >= 0 && since > 0. && since < 0.05;
    s.turnFrom       = stamp;
    for (Leg& l : s.legs)
    {
        if (known)
        {
            l.thighTurn.note(turnOf(l.fromThigh, l.rawThigh), float(since));
            l.shinTurn.note(turnOf(l.fromShin, l.rawShin), float(since));
            l.shoeTurn.note(turnOf(l.fromShoe, l.rawShoe), float(since));
        }
        else
            l.thighTurn = l.shinTurn = l.shoeTurn = Turning{};
        l.fromThigh = l.rawThigh;
        l.fromShin  = l.rawShin;
        l.fromShoe  = l.rawShoe;
    }
}

// The legs as drawn and touching things, every frame: the server sends a pose some 65 times a second, and the head and
// the hands are where they will be as the frame is shown, so the last sample is turned on to that time. Kicks are told
// from the samples themselves (gesture).
void draw(Session& s, double now, float tick, bool fresh)
{
    // The runtime's display time is on this clock with every Windows runtime (the performance counter).
    const double shown = tracking().displayTime - now;
    const double lead  = shown > -0.01 && shown < 0.1 ? shown : double(vr_bodytrack_slime_lead.value);
    s.ahead            = float(za::clamp(now + lead - s.sampled, 0., double(vr_bodytrack_slime_ahead.value)));
    const float tau    = za::clamp(vr_bodytrack_slime_smooth.value, 0.f, 0.15f);
    const float alpha  = fresh || tau <= 0.f ? 1.f : 1.f - za::exp(-tick / tau);
    for (Leg& l : s.legs)
    {
        l.upper = unit(glm::mix(l.upper, l.thighTurn.ahead(s.ahead) * l.rawThigh, alpha), down);
        l.lower = unit(glm::mix(l.lower, l.shinTurn.ahead(s.ahead) * l.rawShin, alpha), down);
        l.shoe  = glm::normalize(glm::slerp(l.shoe, l.shoeTurn.ahead(s.ahead) * l.rawShoe, alpha));
    }
}

legstrike::Settings strikeSettings()
{
    const float speed = za::clamp(vr_bodytrack_slime_speed.value, 0.5f, 4.f);
    return {.speed       = speed,
            .fullSpeed   = za::clamp(vr_bodytrack_slime_maxspeed.value, speed + 0.1f, 8.f),
            .reach       = za::clamp(vr_bodytrack_slime_range.value, 0.12f, 0.55f),
            .sweepHeight = za::clamp(vr_bodytrack_slime_sweep.value, 0.05f, 0.80f)};
}

// One sample of a leg through the detector (vr_legstrike.cpp); a strike becomes the pending attack, unless it is
// `over`: from a sample that waited too long.
int gesture(Session& s, Leg& l, float dt, double now, bool allowed, bool over, float yaw, float head)
{
    legstrike::Strike hit;
    const bool        struck = legstrike::feed(l.foot,
                                               {.thigh    = l.rawThigh,
                                                .shin     = l.rawShin,
                                                .standing = s.legs[&l == s.legs ? 1 : 0].foot.at.z,
                                                .drop     = s.drop,
                                                .dt       = dt,
                                                .now      = s.strikeClock,
                                                .toHead   = yaw - head,
                                                .clock    = timescale::current(),
                                                .allowed  = allowed,
                                                .thighs   = s.mode == 2},
                                               strikeSettings(),
                                               hit);
    if (l.foot.swinging && !over)
        l.strikeUntil = now + 0.15;
    if (!struck || over)
        return 0;
    const V&    pos     = hit.at;
    const float r       = glm::length(glm::vec2(pos));
    const int   impulse = static_cast<int>(hit.kind);
    // The high nibble carries the kick heading relative to the head, in 15
    // degree steps. The sweep's low bit 3 selects the direction of its arc.
    // A vertical stomp has no reliable azimuth. Default to the space
    // directly in front of the player instead of amplifying IMU jitter.
    const float degrees = r < 0.08f ? 0.f : glm::degrees(za::atan2(pos.y, pos.x));
    const int   sector  = za::clamp(int(za::round(degrees / 15.f)), -7, 7);
    s.tag               = ((sector + 8) << 4) | VrKick::active | VrKick::posed |
                          ((hit.kind == StrikeImpulse::sweep && hit.lateral > 0.f) ? VrKick::sweepLeft : 0);
    s.push              = rotate(glm::normalize(hit.velocity), head) * (hit.power * 8.f);
    s.target            = rotate(ankleUnits(l), yaw);
    s.target.z = hit.kind == StrikeImpulse::stomp ? 2.f : 3.f + za::max(0.f, s.target.z - s.drop * units::metresToUnits());
    if (hit.kind == StrikeImpulse::sweep) // (at the legs, however high a hip out of line puts the foot)
        s.target.z = za::min(s.target.z, 14.f);
    s.target += rotate(hit.lead, head) * units::metresToUnits();
    // Offset from hip centre to ankle and toe.
    s.target += rotate(V{0.f, &l == s.legs ? 4.f : -4.f, 0.f}, head);
    if (r > 0.08f)
        s.target += rotate(V{pos.x, pos.y, 0.f}, head) * (8.f / r);
    s.target      = extendContact(s.target, l);
    s.power       = hit.power;
    s.striker     = &l == s.legs ? 0 : 1;
    s.pending     = impulse;
    l.strikeUntil = now + 0.35;
    if (vr_bodytrack_slime_debug.value)
        Con_Printf("SlimeVR: %s impulse %d angle %d reach %.2f speed %.2f power %.2f height %.2f\n",
                   &l == s.legs ? "left" : "right",
                   impulse,
                   sector * 15,
                   r,
                   hit.speed,
                   hit.power,
                   hit.height);
    return impulse;
}

// What a sample is read with.
struct Now
{
    double now{};
    float  since{}; // from the sample before it, by the server's clock where it has one (0: not known)
    float  head{};
    bool   allowed{}, over{};
    bool   fresh{}; // nothing to go on from the one before
    bool   reset{}; // the pose to align to
};

// A sample: the trunk, both legs and their strikes. The attack, if it holds one.
int update(Session& s, const Bones& b, const Now& at)
{
    const float tau       = za::clamp(vr_bodytrack_slime_smooth.value, 0.f, 0.15f);
    const float alpha     = at.fresh || at.since <= 0.f || tau <= 0.f ? 1.f : 1.f - za::exp(-at.since / tau);
    const Q     hips      = s.reference * b.q[0];
    s.hip                 = glm::normalize(glm::slerp(s.hip, hips * s.hipRest, alpha));
    const bool chestValid = (b.mask & 0x180u) == 0x180u;
    if (chestValid)
    {
        const Q chest = hips * b.q[7] * b.q[8] * ((b.mask & 0x200u) ? b.q[9] : Q{1, 0, 0, 0});
        if (!s.chestCalibrated)
        {
            s.chestCalibrated = true;
            s.chestRest       = glm::conjugate(chest);
        }
        s.hasChest = true;
        s.chest    = glm::normalize(glm::slerp(s.chest, chest * s.chestRest, alpha));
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
        if (at.reset)
        {
            l            = Leg{};
            l.neutral[0] = glm::conjugate(upper);
            l.neutral[1] = glm::conjugate(lower);
            l.neutral[2] = glm::conjugate(shoe);
        }
        l.rawShoe    = glm::normalize(shoe * l.neutral[2]);
        const V shin = direction(lower * l.neutral[1]);
        // Without thighs we can observe only shin inclination. Approximate
        // a straight leg, with a forward bend for a tucked heel.
        V thigh = direction(upper * l.neutral[0]);
        if (s.mode == 1)
        {
            // Recover a forward knee from a tucked heel even after a
            // physical turn. The calf's yaw supplies its own forward axis.
            thigh = legstrike::guessedThigh(shin, axes((lower * l.neutral[1]) * V{0, 0, 1}));
        }
        l.rawThigh    = thigh;
        l.rawShin     = shin;
        const int hit = gesture(s, l, at.since, at.now, !attack && at.allowed, at.over, s.yaw, at.head);
        if (hit)
            attack = hit;
    }
    noteSample(s, b, at.now, at.fresh);
    return attack;
}

// vr_slime_shape_test: the bodies of the drawn legs against the drawn mesh, cm: how far the mesh comes out of them, and
// how far their corners are from it. Where two parts meet the bodies overlap as the mesh bends: what is within the next
// part's body counts as covered, and the rings two bones share, which fold as a joint bends, have a bound of their own.
void shapeCheck(const SeatCtx& ctx)
{
    static constexpr const char* names[] = {"thigh", "shin", "foot"};
    const int                    me      = ctx.client().viewentity;
    const auto&                  bodies  = bodyview::local();
    const float                  cm      = 100.f / units::metresToUnits();
    const glm::vec3 origin{ctx.entities()[me].origin[0], ctx.entities()[me].origin[1], ctx.entities()[me].origin[2]};
    const V         shift = view::netDrawnShift(origin);
    za::Vector<glm::vec4> mesh;
    float                 worst = 0.f, worstJoint = 0.f;
    int                   found = 0;
    // How far a point is out of the leg's bodies, or of all but one (`but`), cm.
    const auto apart = [&](int side, int but, const V& p)
    {
        float least = 1e9f;
        for (int part = 0; part < VrLegs::parts; ++part)
            if (float gap = 0.f; part != but && bodies.legGap(me, side, part, p, gap))
                least = za::min(least, gap * cm);
        return least;
    };
    for (int side = 0; side < 2; ++side)
        for (int part = 0; part < VrLegs::parts; ++part)
        {
            float out = -1e9f, off = 0.f, joint = 0.f, gap = 0.f;
            if (!avatar::legMesh(side, part, mesh) || !bodies.legGap(me, side, part, V{mesh[0]}, gap))
            {
                Con_Printf("legshape: %s %s: no body\n", side ? "right" : "left", names[part]);
                continue;
            }
            for (glm::vec4& v : mesh)
            {
                v += glm::vec4{shift, 0.f};
                float& most = part < 2 && v.w < 0.97f ? joint : out;
                most        = za::max(most, apart(side, -1, V{v}));
            }
            // How past a point is out of the hull of the drawn part, cm (a stretched part has no vertices along its middle).
            const auto beyond = [&](const V& p)
            {
                float past = 0.f;
                for (int d = 0; d < 256; ++d)
                {
                    const float z = 1.f - 2.f * (static_cast<float>(d) + 0.5f) / 256.f,
                                a = 2.39996323f * static_cast<float>(d);
                    const V     dir{za::sqrt(1.f - z * z) * za::cos(a), za::sqrt(1.f - z * z) * za::sin(a), z};
                    float       most = -1e9f;
                    for (const glm::vec4& v : mesh)
                        most = za::max(most, glm::dot(V{v}, dir));
                    past = za::max(past, (glm::dot(p, dir) - most) * cm);
                }
                return past;
            };
            V         corners[64];
            const int count = bodies.legCorners(me, side, part, corners, 64);
            for (int i = 0; i < count; ++i)
            {
                if (apart(side, part, corners[i]) < 0.f)
                    continue;
                float nearest = 1e9f, held = 0.f;
                for (const glm::vec4& v : mesh)
                    if (const float away = glm::distance(V{v}, corners[i]) * cm; away < nearest)
                    {
                        nearest = away;
                        held    = v.w;
                    }
                float& most = part < 2 && held < 0.97f ? joint : off;
                most        = za::max(most, part == 2 ? nearest : za::min(nearest, beyond(corners[i])));
            }
            found++;
            worst      = za::max(worst, za::max(out, off));
            worstJoint = za::max(worstJoint, joint);
            Con_Printf("legshape: %s %s: the mesh %.2f cm out of it, its %d corners %.2f cm off the mesh, at the joints %.2f cm\n",
                       side ? "right" : "left",
                       names[part],
                       out,
                       count,
                       off,
                       joint);
        }
    Con_Printf("legshape: %d parts, worst %.2f cm, at the joints %.2f cm\n", found, worst, worstJoint);
    const bool ok = found == 6 && worst <= 1.f && worstJoint <= 3.f;
    testkit::verdict("legshape", ok, !ok);
}
void shapeTest()
{
    seat::withLocalSeat(0, shapeCheck);
}

// vr_slime_replay <file>: recorded takes through the detector, with the settings as they are.
void replay_f()
{
    if (Cmd_Argc() != 2)
    {
        Con_Printf("vr_slime_replay <Misc/quakevr/slimelegs/takes.txt>\n");
        return;
    }
    legstrike::replay(Cmd_Argv(1),
                      strikeSettings(),
                      {.kick = vr_flat_kick_cooldown.value, .sweep = vr_flat_legsweep_cooldown.value});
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
    Cmd_AddCommand("vr_slime_shape_test", shapeTest);
    Cmd_AddCommand("vr_slime_replay", replay_f);
}
bool kicking()
{
    const auto* s = currentSession();
    return s && s->mode && s->live && s->aligned && vr_bodytrack_slime_kicks.value != 0.f;
}
int pendingImpulse()
{
    auto* s = currentSession();
    if (!s || !s->pending || !s->tag || !kicking())
        return 0;
    s->sending = true;
    return s->pending;
}

int sample(V& push, V& foot)
{
    auto* session = currentSession();
    if (!session)
        return 0;
    auto& s = *session;
    if (!s.mode || !s.live || !s.aligned)
        return 0;
    if (!s.sending)
    {
        return 0;
    }
    s.sending  = false;
    s.pending  = 0;
    s.tagUntil = Sys_DoubleTime() + 0.14; // pause the legs' pushing only, never expire a queued attack
    push       = s.push;
    foot       = s.target;
    return s.tag;
}

void contacts(VrLegs& out, const V& origin, const V& shift)
{
    const auto* s        = currentSession();
    const bool  striking = s && Sys_DoubleTime() < s->tagUntil;
    if (!s || !s->mode || !s->live || !s->aligned || !s->contact ||
        (vr_bodytrack_slime_contacts.value == 0.f && !striking) || !avatar::drawnLegs(out))
        return;
    for (int side = 0; side < 2; ++side)
    {
        // While the walk's animation has the legs only the boots push: a stride must not kick things about.
        const Leg& l     = s->legs[side];
        const int  parts = l.share < 0.5f && l.gait < 0.1f ? 0 : l.gait > 0.1f ? 1 << 2 : (1 << VrLegs::parts) - 1;
        out.shown |= static_cast<za::U8>(parts << (side * VrLegs::parts));
        for (auto& part : out.part[side])
            part.at += shift - origin;
    }
    if (striking && out.shown)
        out.shown |= VrLegs::striking;
}

int frame(bool interactive, bool allowed, float headYaw, float turnYaw, float drop)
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
        s.reset();
        s.mode = mode;
        s.port = port;
    }
    if (!mode)
        return 0;
    if (!interactive || !s.aligned || !s.live || !vr_bodytrack_slime_kicks.value)
        s.pending = 0;
    s.sending = false;
    allowed   = allowed && !s.pending;
    s.impulse = 0;
    s.allowed = allowed;
    if (!interactive)
    {
        s.contact = false;
        s.tag     = 0;
    }
    s.head            = headYaw;
    const double now  = Sys_DoubleTime();
    const float  tick = float(za::clamp(now - s.lastTick, 0., 0.05));
    s.lastTick        = now;
    const int  count  = receive(s, now);
    const bool gap    = s.last < 0 || now - s.last > stale;
    if (gap)
    {
        s.live    = false;
        s.pending = 0;
        s.tag     = 0;
    }
    if (!count)
    {
        if (!s.live)
            s.weight = za::max(0.f, s.weight - tick * 6.f);
        else if (s.aligned)
        {
            s.yaw = s.offset + turnYaw; // (a turn on the stick goes on between two samples)
            draw(s, now, tick, false);
        }
        return 0;
    }
    if (gap)
        s.weight = 0.f;
    const float  dt      = gap ? 0.f : float(now - s.last);
    const bool   stalled = now - s.last > stall;
    const Bones& newest  = s.waiting[count - 1];
    s.last               = now;
    s.live               = true;
    const bool reset     = s.alignAt >= 0 && now >= s.alignAt;
    if (reset)
    {
        s.alignAt = -1;
        s.aligned = true;
        s.offset  = headYaw - turnYaw;
        // Changing the zero pose alone leaves the axes of a swing in the
        // old VMC room. Express both current and neutral rotations in the
        // facing frame first. Unity Y yaw has the opposite sign to Quake Z.
        s.reference = glm::angleAxis(heading(newest.q[0]), V{0, 1, 0});
        s.hipRest   = glm::conjugate(s.reference * newest.q[0]);
        s.hasChest = s.chestCalibrated = false;
    }
    if (!s.aligned)
    {
        s.count += count;
        s.stamp = newest.stamp;
        return 0;
    }
    s.drop     = za::clamp(drop, 0.f, 0.55f);
    s.yaw      = s.offset + turnYaw;
    s.weight   = za::min(1.f, s.weight + dt * 5.f);
    int attack = 0;
    // Each sample at its own time, however many a frame found: a kick is over in 100 to 200 ms.
    for (int i = reset ? count - 1 : 0; i < count; i++)
    {
        const Bones& b    = s.waiting[i];
        const float  sent = b.stamp >= 0.f && s.stamp >= 0.f ? b.stamp - s.stamp : 0.f;
        // (Without the server's clock, or as it jumps, by this one's: the first of a frame only.)
        const float since = sent > 0.f && sent < 0.1f ? sent : i ? 0.f : dt;
        const Now   at{.now     = now,
                       .since   = since,
                       .head    = headYaw,
                       .allowed = !attack && allowed && !stalled && !reset && vr_bodytrack_slime_kicks.value != 0.f,
                       .over    = b.stamp >= 0.f && newest.stamp - b.stamp > strikeAge,
                       .fresh   = reset || (gap && !i) || sent < 0.f,
                       .reset   = reset};
        s.count++;
        s.stamp = b.stamp;
        s.strikeClock += since;
        if (const int hit = update(s, b, at))
            attack = hit;
    }
    draw(s, now, tick, gap || reset);
    s.impulse = attack;
    s.contact = interactive && !reset;
    return attack;
}

void capture(Capture& out)
{
    const auto* session = currentSession();
    if (!session || !session->mode)
        return;
    const auto& s = *session;
    out.mode      = s.mode;
    out.sequence  = s.count;
    out.stamp     = s.stamp;
    out.age       = s.last < 0 ? -1.f : float(Sys_DoubleTime() - s.last);
    out.live      = s.live;
    out.aligned   = s.aligned;
    out.allowed   = s.allowed;
    out.contacts  = s.contact && s.live && vr_bodytrack_slime_contacts.value != 0.f && Sys_DoubleTime() >= s.tagUntil;
    out.drop      = s.drop;
    out.clock     = za::clamp(timescale::current(), 0.05f, 1.f);
    out.speed     = vr_bodytrack_slime_speed.value;
    out.reach     = vr_bodytrack_slime_range.value;
    out.sweep     = vr_bodytrack_slime_sweep.value;
    out.stretch   = vr_bodytrack_slime_stretch.value;
    out.smooth    = vr_bodytrack_slime_smooth.value;
    out.ahead     = s.ahead;
    out.impulse   = s.impulse;
    out.striker   = s.impulse ? s.striker + 1 : 0;
    out.power     = s.impulse ? s.power : 0.f;
    for (int i = 0; i < 2; ++i)
    {
        const auto& l   = s.legs[i];
        auto&       dst = out.legs[i];
        const float yaw = s.yaw - s.head;
        dst.thigh       = rotate(l.rawThigh, yaw);
        dst.shin        = rotate(l.rawShin, yaw);
        dst.ankle       = rotate(l.foot.at, yaw);
        dst.filtered    = rotate((l.upper + l.lower - 2.f * down) * 0.43f, yaw);
        dst.velocity    = rotate(l.foot.velocity, yaw);
        dst.toes        = rotate(axes(l.shoe * V{0, 0, 1}), yaw);
        dst.armed       = l.foot.armed;
        dst.peak        = l.foot.top;
        dst.descent     = l.foot.fallSpeed;
    }
}

bodytrack::Trunk torso()
{
    bodytrack::Trunk t{};
    auto*            s = currentSession();
    if (!s || !s->aligned || !s->hasChest || !s->mode || s->weight <= 0.f)
        return t;
    t.weight  = s->weight * za::clamp(vr_bodytrack_slime_torso.value, 0.f, 1.f);
    t.hipsYaw = s->yaw + glm::degrees(heading(s->hip));
    t.twist   = geom::wrap180(glm::degrees(heading(s->chest) - heading(s->hip)));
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
    auto& l = s.legs[side];
    l.share = 0.f;
    l.gait  = gait;
    if (s.weight <= 0.f || keep <= 0.f)
        return {};
    if (thigh > 1.f && shin > 1.f)
    {
        l.thighUnits = thigh;
        l.shinUnits  = shin;
    }
    const float walk   = za::clamp(vr_bodytrack_slime_walk.value, 0.f, 1.f);
    const float strike = za::clamp(float(l.strikeUntil - Sys_DoubleTime()) * 8.f, 0.f, 1.f);
    const float motion = 1.f - za::clamp(gait, 0.f, 1.f) * (1.f - walk) * (1.f - strike);
    const float w      = za::clamp(vr_bodytrack_slime_weight.value * keep * motion * s.weight, 0.f, 1.f);
    l.share            = w;
    const V     upper = rotate(l.upper, s.yaw), lower = rotate(l.lower, s.yaw);
    const float gain   = extension(l.upper, l.lower);
    V           offset = upper * thigh + lower * shin;
    offset.x *= gain;
    offset.y *= gain;
    V at         = hip + offset;
    at.z         = za::max(at.z, floor);
    foot         = glm::mix(foot, at, w);
    const V axis = unit(at - hip, down);
    const V bend = upper - axis * glm::dot(axis, upper);
    if (glm::dot(bend, bend) > 0.001f)
        knee = unit(glm::mix(knee, glm::normalize(bend), w), knee);
    return {rotate(axes(l.shoe * V{0, 0, 1}), s.yaw),
            rotate(axes(l.shoe * V{0, 1, 0}), s.yaw),
            w * za::clamp(vr_bodytrack_slime_feet.value, 0.f, 1.f),
            w,
            1.f + (gain - 1.f) * w};
}
} // namespace qvr::slimelegs
