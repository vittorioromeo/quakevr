// Wire encoding and decoding shared by both peers.
#include "vr_netmove.hpp"
#include "vr_protocol.hpp"
#include "vr_move_fields.hpp"
#include "q_types.h"
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>
#include <glm/gtc/quaternion.hpp>
#include "q_limits.h"
#include "common.h"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "vr_move.hpp"
#include "vr_api_core.h"
#include "vr_api_proto.h"
#include "vr_melee_shared.h"

#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/IsFinite.hpp"
#include "Zancle/Base/Memcmp.hpp"
#include "Zancle/Base/Memset.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/Fmod.hpp"
#include "Zancle/Math/Round.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/Math/Sqrt.hpp"


namespace qvr::netmove
{
namespace
{

// Quanta per unit of each kind of field.
constexpr float posScale   = 64.f; // places and offsets: 64ths of a unit
constexpr float drawnScale = 8.f;  // the drawn hands' and holsters' places: eighths (as the avatar sends them)
constexpr float angScale   = 65536.f / 360.f; // angles: 65536ths of a turn (not wrapped: the value as it was)
// (syncfix4) The worn gear's places and turns in their frames, coarser: quarters and 4096ths of a turn (0.09 deg); the
// finer steps changed with every move from the frames' own rounding (mp_loss's link up at its bound).
constexpr float   gearScale    = 4.f;
constexpr float   gearAngScale = 4096.f / 360.f;
constexpr float   velScale     = 1024.f;   // speeds (metres or units a second), angular speeds
constexpr float   unitScale    = 4096.f;   // unit directions
constexpr float   timeScale    = 1000.f;   // the client's time, throw ages: milliseconds
constexpr float   clockScale   = 100000.f; // the poses' clock (wraps at VR_POSE_CLOCK_WRAP, 1024 s): 10 microseconds
constexpr za::I32 quantMost    = 1 << 30;

[[nodiscard]] za::I32 toQuant(float x, float scale)
{
    if (!ZA_ISFINITE(x))
    {
        return 0;
    }
    const float r = za::round(x * scale);
    return r >= static_cast<float>(quantMost)
               ? quantMost
               : (r <= -static_cast<float>(quantMost) ? -quantMost : static_cast<za::I32>(r));
}

// A box's axes before its centre. Derive presence from the same quantized axis at
// both ends, including an axis so small that it rounds to zero. No extra flag.
template <class V>
constexpr void visitBox(VrMove::Box& box, const glm::vec3& origin, V& v)
{
    for (int i = 1; i < 4; ++i)
    {
        v.abs(box[i], posScale);
    }
    v.rel(box[0], v.lastAxis() ? origin : glm::vec3{0.f}, posScale);
}

[[nodiscard]] constexpr glm::vec2 yawAxes(float yaw)
{
    return yaw == 0.f ? glm::vec2{1.f, 0.f} : glm::vec2{za::cos(glm::radians(yaw)), za::sin(glm::radians(yaw))};
}

// Quantize hidden placements at their reference frame (no delta). The
// holsters clear them on decode; absent worn gear retains its old place.
enum class Placement
{
    Drawn,
    Anchor, // the server uses the holster attachment itself for gameplay
    Clear,
    Keep
};

// The move's fields in their order, each with its kind: one list for counting, quantizing and dequantizing. Its origin
// first (the places from it follow).
template <class V>
constexpr void visitMove(WireMove& m, V& v)
{
    VrMove& r = m.vr;
    v.abs(r.origin, posScale);
    const glm::vec3& o = r.origin;
    v.real(m.time, timeScale);
    v.real(m.frameTime, clockScale);
    v.real(m.viewBack, clockScale);
    v.abs(m.viewAngles, angScale);
    v.integer(m.forward);
    v.integer(m.side);
    v.integer(m.up);
    v.integer(m.buttons);
    v.abs(r.headAngles, angScale);
    v.real(r.vrYaw, angScale);
    for (VrHandMove& h : r.hands)
    {
        v.rel(h.pos, o, posScale);
        v.abs(h.rot, angScale);
        v.abs(h.vel, velScale);
        v.abs(h.throwVel, velScale);
        v.real(h.velMag, velScale);
        v.abs(h.angVel, velScale);
        v.abs(h.throwFlick, velScale);
        v.rel(h.throwPos, o, posScale);
        v.real(h.throwAge, timeScale);
        v.rel(h.tracked, o, posScale);
        v.abs(h.ownVel, velScale);
    }
    v.abs(r.headVel, velScale);
    v.rel(r.muzzlePos[0], o, posScale);
    v.rel(r.muzzlePos[1], o, posScale);
    v.integer(r.vrBits0);
    v.integer(r.armStroke);
    v.abs(r.teleportTarget, posScale);
    v.integer(r.hotspots[0]);
    v.integer(r.hotspots[1]);
    v.abs(r.roomscaleMove, posScale);
    v.integer(r.buttons);
    v.integer(r.sawCord);
    v.integer(r.handDrop);
    v.integer(r.handSynth);
    v.rel(r.headPos, o, posScale);
    for (int h = 0; h < 2; h++)
    {
        v.abs(r.shotRot[h], angScale);
        v.rel(r.loadPort[h], o, posScale);
        v.abs(r.loadPortAxis[h], unitScale);
        v.abs(r.loadPortFace[h], unitScale);
        v.abs(r.launchOfs[h], posScale);
        visitBox(r.magBox[h], o, v);
    }
    visitBox(r.ammoPouch, o, v);
    v.integer(r.lampLit);
    v.rel(r.lampLens, o, posScale);
    v.abs(r.lampDir, unitScale);
    v.real(r.lampRange, 16.f);
    v.real(r.lampCos, unitScale);
    v.real(r.poseClock, clockScale);
    v.real(r.light, unitScale);
    for (VrDrawnHand& h : r.drawn)
    {
        v.integer(h.flags);
        v.rel(h.handOrigin, o, drawnScale);
        v.abs(h.handAngles, angScale);
        for (auto& finger : h.curl)
        {
            for (float& c : finger)
            {
                v.real(c, 16.f);
            }
        }
        v.thumb(h.thumb);
        v.integer(h.weaponModel);
        v.integer(h.weaponFrame);
        v.integer(h.weaponSkin);
        v.rel(h.weaponOrigin, o, drawnScale);
        v.abs(h.weaponAngles, angScale);
    }
    VrBodyPose& b = r.body;
    v.integer(b.valid);
    v.real(b.yaw, angScale);
    v.real(b.headHeight, 1000.f);
    v.real(b.standingHeight, 1000.f);
    v.real(b.leanHold, 255.f);
    v.integer(b.action.kind); // (flatanimsync: his body action, as writeBodyPose)
    v.integer(b.action.flags);
    v.real(b.action.since, 1000.f);
    v.real(b.action.speed, 255.f);
    v.real(b.action.aimRel, 8.f);
    v.abs(b.action.normal, 127.f);
    v.real(b.action.ahead, 8.f);
    const glm::vec3  bodyTurn{0.f, b.valid ? b.yaw : 0.f, 0.f};
    const glm::vec2  bodyAxes = yawAxes(bodyTurn.y);
    VrDrawnHolsters& hs       = r.holsters;
    v.integer(hs.valid);
    v.integer(hs.weapons);
    v.integer(hs.mirrored);
    // (78) The body's sway goes up once, in the holsters' points (side by side: few groups of the delta). The guns'
    // places and turns in them don't: the others' clients work them out from the body (mpavatar's wearHolsters).
    for (glm::vec3& at : hs.at)
    {
        v.framed(at, o, bodyAxes, drawnScale, hs.valid ? Placement::Anchor : Placement::Clear);
    }
    for (int i = 0; i < VrDrawnHolsters::count; i++)
    {
        v.integer(hs.model[i]);
        v.integer(hs.frame[i]);
        v.integer(hs.skin[i]);
    }
    VrDrawnGear& gear = r.gear; // (his worn gear as drawn: the others draw it, syncfix)
    v.integer(gear.shown);
    v.integer(gear.mirrored);
    v.integer(gear.wrist);
    // (syncfix3) Each piece from what it is worn on: the gadget and its straps from the hand that wears them (place and
    // turn), the rest from his body (its yaw): unchanged while he walks, turns or swings his arms, so the delta from
    // the acknowledged move stays empty (the move up grew by half under 10% loss sent from his origin).
    const VrDrawnHand& wristHand = r.drawn[gear.wrist ? 1 : 0];
    const glm::vec2    wristAxes = yawAxes(wristHand.handAngles.y);
    for (int i = 0; i < VrDrawnGear::count; i++)
    {
        v.integer(gear.model[i]);
        v.integer(gear.frame[i]);
        v.integer(gear.skin[i]);
        v.integer(gear.scale[i]);
    }
    for (int i = 0; i < VrDrawnGear::count; i++)
    {
        const bool       onWrist = i >= VrDrawnGear::gadget && i < VrDrawnGear::pouch;
        const glm::vec3& from    = onWrist ? wristHand.handOrigin : o;
        const glm::vec3& turn    = onWrist ? wristHand.handAngles : bodyTurn;
        // (a piece not drawn: zeros from its frame, not the world's origin seen from a moving frame -- that changed
        // with every move; read back, it is left as it was)
        // (78) A sheath's neither, but a flat-screen player's hips': they ride his thighs (VrDrawnGear::placed).
        const bool shown = (gear.shown & (1 << i)) != 0 &&
                           VrDrawnGear::placed(i, (r.vrBits0 & protocol::moveFlatplayBit) != 0);
        const auto place = shown ? Placement::Drawn : Placement::Keep;
        v.framed(gear.origin[i], from, onWrist ? wristAxes : bodyAxes, gearScale, place);
        v.turned(gear.angles[i], turn, gearAngScale, place);
    }
    VrDrawnLamp& lamp = r.lamp; // (his torch as drawn: the others draw and light it, wpnsync)
    v.integer(lamp.flags);
    v.rel(lamp.origin, o, drawnScale);
    v.thumb(lamp.rot, 32767.f);
    v.real(lamp.range, 1.f);
    v.integer(lamp.lid);
    v.integer(lamp.size16);
    v.abs(lamp.lighterAt, drawnScale);
    v.thumb(lamp.lighterRot, 32767.f);
    // Flat hand reach is client -> server, independent of the server's target hint.
    v.integer(r.pressButton);
    v.integer(r.pressHand);
    v.integer(r.kick.flags);
    v.abs(r.kick.hip, drawnScale);
    v.abs(r.kick.foot, drawnScale);
    v.integer(r.legs.shown);
    for (auto& side : r.legs.part)
    {
        for (VrLegs::Part& part : side)
        {
            v.abs(part.at, posScale);
            v.thumb(part.rot, 32767.f);
            v.real(part.length, 1000.f);
        }
    }
    v.integer(r.legs.revision);
}

struct Counter : movefields::Coverage
{
    int            n{0};
    constexpr void real(float& value, float)
    {
        touch(value);
        n++;
    }
    constexpr void abs(glm::vec3& value, float)
    {
        touch(value);
        n += 3;
    }
    constexpr void rel(glm::vec3& value, const glm::vec3&, float)
    {
        touch(value);
        n += 3;
    }
    [[nodiscard]] constexpr bool lastAxis() const
    {
        return false;
    }
    constexpr void framed(glm::vec3& value, const glm::vec3&, const glm::vec2&, float, Placement)
    {
        touch(value);
        n += 3;
    }
    constexpr void turned(glm::vec3& value, const glm::vec3&, float, Placement)
    {
        touch(value);
        n += 3;
    }
    template <class T>
    constexpr void integer(T& value)
    {
        touch(value);
        n++;
    }
    constexpr void thumb(glm::quat& value, float = 127.f)
    {
        touch(value);
        n += 3;
    }
};

[[nodiscard]] constexpr int countValues()
{
    WireMove m;
    Counter  c;
    movefields::populate(m.vr);
    visitMove(m, c);
    for (auto& part : m.vr.legs.shape) // supplied by the slot's calibration
        for (auto& corner : part)
            c.touch(corner);
    // Ammo counts are supplied by the server to avatars. Never trust a
    // client's copy of these fields or spend delta bits sending them up.
    c.touch(m.vr.gear.pouchKind);
    c.touch(m.vr.gear.pouchCount);
    c.touch(m.vr.gear.pouchKind2);
    c.touch(m.vr.gear.pouchCount2);
    for (int i = 0; i < VrDrawnHolsters::count; i++) // (worked out by the others' clients)
    {
        c.touch(m.vr.holsters.origin[i]);
        c.touch(m.vr.holsters.angles[i]);
    }
    c.touch(m.impulse); // (a Press: writePress)
    return c.complete(m) ? c.n : -1;
}

// The move's values, counted at compile time: a move grown past maxValues would overflow Quant::v (quantize).
constexpr int valueCount = countValues();
static_assert(valueCount > 0, "QVR_CLC_MOVES: visitMove missed a WireMove or VrMove field");
static_assert(valueCount <= maxValues, "a move's values outgrew netmove::maxValues (Quant::v)");

struct Quantizer
{
    Quant&       q;
    const Quant* previous;
    int          i{0};
    void         real(float& x, float scale)
    {
        q.v[i++] = toQuant(x, scale);
    }
    void abs(glm::vec3& x, float scale)
    {
        for (int k = 0; k < 3; k++)
        {
            q.v[i++] = toQuant(x[k], scale);
        }
    }
    void rel(glm::vec3& x, const glm::vec3& o, float scale)
    {
        for (int k = 0; k < 3; k++)
        {
            q.v[i++] = toQuant(x[k] - o[k], scale);
        }
    }
    [[nodiscard]] bool lastAxis() const
    {
        return q.v[i - 1] || q.v[i - 2] || q.v[i - 3];
    }
    void framed(glm::vec3& x, const glm::vec3& o, const glm::vec2& axes, float scale, Placement place)
    {
        const bool      present = place == Placement::Drawn || place == Placement::Anchor;
        const glm::vec3 d       = present ? x - o : glm::vec3{0.f};
        const float     c = axes.x, s = axes.y;
        // Hold one step of visual motion (1/8 unit holstered, 1/4 worn).
        // Keep gameplay anchors at full precision and clear absent pieces.
        const int slack = place == Placement::Drawn ? 1 : 0;
        equipment(toQuant(d.x * c + d.y * s, scale), slack);
        equipment(toQuant(d.y * c - d.x * s, scale), slack);
        equipment(toQuant(d.z, scale), slack);
    }
    void equipment(za::I32 value, int slack)
    {
        const auto last = previous ? previous->v[i] : value;
        q.v[i++]        = value >= last - slack && value <= last + slack ? last : value;
    }
    void turned(glm::vec3& a, const glm::vec3& ref, float scale, Placement place)
    {
        for (int k = 0; k < 3; k++)
        {
            // Tiny relative rotations of worn and holstered models change several
            // delta groups every tick while walking. Hold at most four quanta
            // (0.36 degrees) against the last transmitted value, never cumulatively.
            const auto turn = place == Placement::Drawn ? toQuant(a[k] - ref[k], scale) : 0;
            equipment(turn, place == Placement::Drawn ? 4 : 0);
        }
    }
    template <class T>
    void integer(T& x)
    {
        q.v[i++] = static_cast<za::I32>(x);
    }
    void thumb(glm::quat& t, float scale = 127.f)
    {
        // x, y, z with w >= 0 (w from them), in 127ths (`scale`ths): as writeDrawnHand
        const glm::quat u    = t.w < 0.f ? -t : t;
        const int       most = static_cast<int>(scale);
        for (int k = 0; k < 3; k++)
        {
            q.v[i++] = za::clamp(toQuant(u[k], scale), -most, most);
        }
    }
};

struct Dequantizer
{
    const Quant& q;
    int          i{0};
    void         real(float& x, float scale)
    {
        x = static_cast<float>(q.v[i++]) / scale;
    }
    void abs(glm::vec3& x, float scale)
    {
        for (int k = 0; k < 3; k++)
        {
            x[k] = static_cast<float>(q.v[i++]) / scale;
        }
    }
    void rel(glm::vec3& x, const glm::vec3& o, float scale)
    {
        for (int k = 0; k < 3; k++)
        {
            x[k] = o[k] + static_cast<float>(q.v[i++]) / scale;
        }
    }
    [[nodiscard]] bool lastAxis() const
    {
        return q.v[i - 1] || q.v[i - 2] || q.v[i - 3];
    }
    void framed(glm::vec3& x, const glm::vec3& o, const glm::vec2& axes, float scale, Placement place)
    {
        const float c = axes.x, s = axes.y;
        const float fx = static_cast<float>(q.v[i++]) / scale, fy = static_cast<float>(q.v[i++]) / scale;
        const float fz = static_cast<float>(q.v[i++]) / scale;
        if (place == Placement::Drawn || place == Placement::Anchor)
            x = glm::vec3{o.x + fx * c - fy * s, o.y + fx * s + fy * c, o.z + fz};
        else if (place == Placement::Clear)
            x = glm::vec3{0.f};
    }
    void turned(glm::vec3& a, const glm::vec3& ref, float scale, Placement place)
    {
        if (place != Placement::Drawn)
        {
            i += 3;
            if (place == Placement::Clear)
                a = glm::vec3{0.f};
            return;
        }
        for (int k = 0; k < 3; k++)
            a[k] = ref[k] + static_cast<float>(q.v[i++]) / scale;
    }
    template <class T>
    void integer(T& x)
    {
        x = static_cast<T>(q.v[i++]);
    }
    void thumb(glm::quat& t, float scale = 127.f)
    {
        glm::vec3 v;
        for (int k = 0; k < 3; k++)
        {
            v[k] = static_cast<float>(q.v[i++]) / scale;
        }
        const float w2 = 1.f - glm::dot(v, v);
        t              = glm::normalize(glm::quat{w2 > 0.f ? za::sqrt(w2) : 0.f, v.x, v.y, v.z});
    }
};

} // namespace

void writeVarint(sizebuf_t* buf, za::U32 u)
{
    while (u >= 0x80u)
    {
        MSG_WriteByte(buf, static_cast<int>((u & 0x7Fu) | 0x80u));
        u >>= 7;
    }
    MSG_WriteByte(buf, static_cast<int>(u));
}

bool readVarint(za::U32& u)
{
    u = 0;
    for (int shift = 0; shift < 35; shift += 7)
    {
        const int b = MSG_ReadByte();
        if (b < 0 || msg_badread)
        {
            return false;
        }
        u |= static_cast<za::U32>(b & 0x7F) << shift;
        if (!(b & 0x80))
        {
            return true;
        }
    }
    return false;
}

namespace
{

[[nodiscard]] za::U32 zigzag(za::I32 d)
{
    return (static_cast<za::U32>(d) << 1) ^ static_cast<za::U32>(d >> 31);
}

[[nodiscard]] za::I32 unzigzag(za::U32 u)
{
    return static_cast<za::I32>((u >> 1) ^ (0u - (u & 1u)));
}


constexpr int maxGroups = (maxValues + 7) / 8;

} // namespace

int numValues()
{
    return valueCount;
}

void quantize(const WireMove& m, Quant& q, const Quant* previous)
{
    Quantizer v{q, previous};
    visitMove(const_cast<WireMove&>(m), v); // (the quantizer only reads)
}

void dequantize(const Quant& q, WireMove& m)
{
    Dequantizer v{q};
    visitMove(m, v);
}

void writeDelta(sizebuf_t* buf, const Quant& base, const Quant& q)
{
    const int n      = valueCount;
    const int groups = (n + 7) / 8;
    za::U8    groupMask[maxGroups]{};
    za::U8    top[(maxGroups + 7) / 8]{};
    for (int i = 0; i < n; i++)
    {
        if (q.v[i] != base.v[i])
        {
            groupMask[i / 8] = static_cast<za::U8>(groupMask[i / 8] | (1 << (i % 8)));
        }
    }
    for (int g = 0; g < groups; g++)
    {
        if (groupMask[g])
        {
            top[g / 8] = static_cast<za::U8>(top[g / 8] | (1 << (g % 8)));
        }
    }
    // One bit per 64 values.
    static_assert(maxGroups <= 16 * 8);
    unsigned present = 0;
    for (int t = 0; t < (groups + 7) / 8; ++t)
        if (top[t])
            present |= 1u << t;
    MSG_WriteShort(buf, static_cast<int>(present));
    for (int t = 0; t < (groups + 7) / 8; ++t)
        if (top[t])
            MSG_WriteByte(buf, top[t]);
    for (int g = 0; g < groups; g++)
    {
        if (!groupMask[g])
        {
            continue;
        }
        MSG_WriteByte(buf, groupMask[g]);
        for (int k = 0; k < 8; k++)
        {
            if (groupMask[g] & (1 << k))
            {
                const int i = g * 8 + k;
                writeVarint(buf,
                            zigzag(static_cast<za::I32>(static_cast<za::U32>(q.v[i]) - static_cast<za::U32>(base.v[i]))));
            }
        }
    }
}

bool readDelta(const Quant& base, Quant& q)
{
    const int n      = valueCount;
    const int groups = (n + 7) / 8;
    q                = base;
    za::U8         top[(maxGroups + 7) / 8]{};
    const unsigned present = static_cast<unsigned>(MSG_ReadShort()) & 0xffffu;
    if (msg_badread || (present >> ((groups + 7) / 8)))
        return false;
    for (int t = 0; t < (groups + 7) / 8; t++)
    {
        if (!(present & (1u << t)))
            continue;
        const int b = MSG_ReadByte();
        if (b < 0 || msg_badread)
        {
            return false;
        }
        top[t] = static_cast<za::U8>(b);
    }
    for (int g = 0; g < groups; g++)
    {
        if (!(top[g / 8] & (1 << (g % 8))))
        {
            continue;
        }
        const int mask = MSG_ReadByte();
        if (mask < 0 || msg_badread)
        {
            return false;
        }
        for (int k = 0; k < 8; k++)
        {
            const int i = g * 8 + k;
            if (!(mask & (1 << k)))
            {
                continue;
            }
            za::U32 u;
            if (!readVarint(u) || i >= n)
            {
                return false;
            }
            q.v[i] = static_cast<za::I32>(static_cast<za::U32>(base.v[i]) + static_cast<za::U32>(unzigzag(u)));
        }
    }
    return true;
}


void writeAck(sizebuf_t* msg, MoveSeq move, PressId accepted)
{
    MSG_WriteByte(msg, protocol::svc_quakevr);
    MSG_WriteByte(msg, protocol::QVR_SVC_MOVEACK);
    writeVarint(msg, move.value);
    writeVarint(msg, accepted.value);
}

bool readAck(MoveSeq& move, PressId& accepted)
{
    return readVarint(move.value) && readVarint(accepted.value);
}

// [byte: 1 an impulse, 2 buttons, 4 a strike][varint how many moves before `newest`], then what the byte says.
void writePress(sizebuf_t* buf, const Press& p, za::U32 newest)
{
    const bool strike = p.kick.tracked();
    MSG_WriteByte(buf, (p.impulse ? 1 : 0) | (p.buttons ? 2 : 0) | (strike ? 4 : 0));
    writeVarint(buf, newest - p.seq.value);
    if (p.impulse)
    {
        MSG_WriteByte(buf, p.impulse);
    }
    if (p.buttons)
    {
        MSG_WriteByte(buf, p.buttons);
    }
    if (strike)
    {
        MSG_WriteByte(buf, p.kick.flags);
        for (const glm::vec3* at : {&p.kick.hip, &p.kick.foot})
        {
            for (int k = 0; k < 3; k++)
            {
                writeVarint(buf, zigzag(toQuant((*at)[k], drawnScale)));
            }
        }
        writeVarint(buf, zigzag(toQuant(p.yaw, gearAngScale)));
    }
}

bool readPress(Press& p, za::U32 newest)
{
    p              = Press{};
    const int what = MSG_ReadByte();
    za::U32   back;
    if (what < 1 || what > 7 || !readVarint(back) || back >= newest)
    {
        return false;
    }
    p.seq = {newest - back};
    if (what & 1)
    {
        p.impulse = static_cast<za::U8>(MSG_ReadByte());
    }
    if (what & 2)
    {
        p.buttons = static_cast<za::U8>(MSG_ReadByte());
    }
    if (what & 4)
    {
        p.kick.flags = static_cast<za::U8>(MSG_ReadByte());
        float at[7];
        for (float& x : at)
        {
            za::U32 u;
            if (!readVarint(u))
            {
                return false;
            }
            x = static_cast<float>(unzigzag(u));
        }
        p.kick.hip  = glm::vec3{at[0], at[1], at[2]} / drawnScale;
        p.kick.foot = glm::vec3{at[3], at[4], at[5]} / drawnScale;
        p.yaw       = at[6] / gearAngScale;
    }
    return !msg_badread;
}

} // namespace qvr::netmove
