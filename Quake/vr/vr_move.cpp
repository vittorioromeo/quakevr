// vr_move.cpp -- VR clc_move block serialization. Vectors are sent as floats: hand
// velocities and offsets need more precision than protocol coordinates give.

#include "vr_move.hpp"
#include "vr_move_fields.hpp"
#include "vr_netquat.hpp"
#include <glm/vec3.hpp>
#include <glm/mat3x3.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>
#include <glm/gtc/quaternion.hpp>
#include "common.h"
#include "mathlib.h"

#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/IsFinite.hpp"
#include "Zancle/Base/Macros.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Round.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/Math/Sqrt.hpp"
#include "Zancle/Vocabulary/Optional.hpp"


namespace qvr
{
namespace
{

void writeVec3(sizebuf_t* buf, const glm::vec3& v)
{
    MSG_WriteFloat(buf, v.x);
    MSG_WriteFloat(buf, v.y);
    MSG_WriteFloat(buf, v.z);
}

// Reads the block's floats, noting whether each is finite: a NaN or an infinity (a broken or hostile client) would
// pass every "reject if x > limit" test downstream and end up in positions and velocities.
struct Reader
{
    bool finite{true};

    [[nodiscard]] float real()
    {
        const float f = MSG_ReadFloat();
        finite        = finite && ZA_ISFINITE(f);
        return f;
    }

    [[nodiscard]] glm::vec3 vec3()
    {
        glm::vec3 v;
        v.x = real();
        v.y = real();
        v.z = real();
        return v;
    }
};

// (writeDrawnHand: eighths of a unit from `origin`, a short each; angles in 16 bits; whatever the protocol's flags)
void writeEighths(sizebuf_t* buf, const glm::vec3& v, const glm::vec3& origin)
{
    for (int i = 0; i < 3; i++)
    {
        MSG_WriteShort(buf, za::clamp(static_cast<int>(za::round((v[i] - origin[i]) * 8.f)), -32767, 32767));
    }
}

[[nodiscard]] glm::vec3 readEighths(const glm::vec3& origin)
{
    glm::vec3 v;
    for (int i = 0; i < 3; i++)
    {
        v[i] = origin[i] + static_cast<float>(MSG_ReadShort()) / 8.f;
    }
    return v;
}

void writeAngles16(sizebuf_t* buf, const glm::vec3& a)
{
    for (int i = 0; i < 3; i++)
    {
        MSG_WriteShort(buf, static_cast<int>(za::round(a[i] * 65536.f / 360.f)) & 65535);
    }
}

[[nodiscard]] glm::vec3 readAngles16()
{
    glm::vec3 a;
    for (int i = 0; i < 3; i++)
    {
        a[i] = static_cast<float>(MSG_ReadShort()) * (360.f / 65536.f);
    }
    return a;
}

[[nodiscard]] int curlByte(float c)
{
    return za::clamp(static_cast<int>(za::round(c * 16.f)), -128, 127);
}

} // namespace

float quantizedCurl(float c)
{
    return static_cast<float>(curlByte(c)) / 16.f;
}

void writeGunLook(sizebuf_t* buf, const VrGunLook& l)
{
    // (the player's mode bits with or without a gun: his holstered guns are drawn by them)
    const za::U8 bits = (l.bits & VrGunLook::gunBit) ? l.bits : (l.bits & ~VrGunLook::revolverBit);
    MSG_WriteByte(buf, bits);
    if (!(bits & VrGunLook::gunBit))
    {
        return;
    }
    MSG_WriteShort(buf, l.flags);
    MSG_WriteByte(buf, l.clip);
    MSG_WriteByte(buf, l.clipSize);
    MSG_WriteByte(buf, l.attach);
    if (bits & VrGunLook::revolverBit)
    {
        const int rv = l.revolver & 0xFFFFFF; // (18 bits used: vr_protocol.hpp, STAT_QVR_REVOLVER)
        MSG_WriteByte(buf, rv & 255);
        MSG_WriteByte(buf, (rv >> 8) & 255);
        MSG_WriteByte(buf, (rv >> 16) & 255);
        MSG_WriteByte(buf, static_cast<int>(za::round(l.cylinder / 360.f * 256.f)) & 255);
    }
}

VrGunLook readGunLook()
{
    VrGunLook l;
    l.bits = static_cast<za::U8>(MSG_ReadByte());
    if (!(l.bits & VrGunLook::gunBit))
    {
        l.bits &= static_cast<za::U8>(~VrGunLook::revolverBit);
        return l;
    }
    l.flags    = static_cast<za::U16>(MSG_ReadShort());
    l.clip     = static_cast<za::U8>(MSG_ReadByte());
    l.clipSize = static_cast<za::U8>(MSG_ReadByte());
    l.attach   = static_cast<za::U8>(MSG_ReadByte());
    if (l.bits & VrGunLook::revolverBit)
    {
        const int b0 = MSG_ReadByte();
        const int b1 = MSG_ReadByte();
        const int b2 = MSG_ReadByte();
        l.revolver   = b0 | (b1 << 8) | (b2 << 16);
        l.cylinder   = static_cast<float>(MSG_ReadByte()) * (360.f / 256.f);
    }
    return l;
}

namespace
{
// (syncfix3) What a gear piece is placed from: the gadget and its straps from the hand that wears them (its place and
// turn), the rest from his body (`origin`, its yaw). Unchanged while he walks, turns or swings his arms: the avatar's
// bytes stay the same, so its snapshot record's delta stays small (the move's own: vr_netmove.cpp's visitMove).
struct GearFrame
{
    glm::vec3 from;
    glm::vec3 turn;
    glm::mat3 basis{1.f}; // forward, left, up
};

[[nodiscard]] GearFrame bodyFrame(const glm::vec3& origin, float yaw)
{
    const float c = za::cos(glm::radians(yaw)), s = za::sin(glm::radians(yaw));
    return {origin, {0.f, yaw, 0.f}, {{c, s, 0.f}, {-s, c, 0.f}, {0.f, 0.f, 1.f}}};
}

// Use only a hand actually sent. The gadget and its straps share one basis, including pitch and roll.
[[nodiscard]] GearFrame wristFrame(const VrDrawnGear& gear, const VrDrawnHand* hands, const GearFrame& body)
{
    constexpr int wristMask = (1 << VrDrawnGear::pouch) - (1 << VrDrawnGear::gadget);
    if (!(gear.shown & wristMask))
    {
        return body;
    }
    const VrDrawnHand& h = hands[gear.wrist ? 1 : 0];
    if (!(h.flags & (VrDrawnHand::handBit | VrDrawnHand::solveBit)))
    {
        return body;
    }
    vec3_t ang{h.handAngles.x, h.handAngles.y, h.handAngles.z}, fwd, right, up;
    AngleVectors(ang, fwd, right, up);
    return {h.handOrigin, h.handAngles, {{fwd[0], fwd[1], fwd[2]}, {-right[0], -right[1], -right[2]}, {up[0], up[1], up[2]}}};
}

[[nodiscard]] glm::vec3 gearLocal(const glm::vec3& x, const GearFrame& f)
{
    return (x - f.from) * f.basis;
}

[[nodiscard]] glm::vec3 gearWorld(const glm::vec3& l, const GearFrame& f)
{
    return f.from + f.basis * l;
}

[[nodiscard]] glm::vec3 readGearAngles(const GearFrame& frame)
{
    const glm::vec3 a = readAngles16() + frame.turn;
    return a - 360.f * glm::floor((a + 180.f) / 360.f);
}
} // namespace

namespace
{
// Raw moves (loopback and seats) and avatar records use the same layouts.
// One traversal for input, output and the compile-time coverage check; only
// the leaf codecs below know which direction the data travels.
enum class RawOp
{
    Write,
    Read,
    Inspect
};

template <RawOp op>
struct Raw
{
    sizebuf_t*            buf{};
    Reader                in{};
    movefields::Coverage* coverage{};

    template <class T>
    constexpr void field(T& value, auto write, auto read)
    {
        if constexpr (op == RawOp::Inspect)
            coverage->touch(value);
        else if constexpr (op == RawOp::Write)
            write(buf, value);
        else
            value = static_cast<T>(read());
    }

    constexpr void byteValue(auto& x)
    {
        field(x, MSG_WriteByte, MSG_ReadByte);
    }
    constexpr void word(auto& x)
    {
        field(x, MSG_WriteShort, MSG_ReadShort);
    }
    constexpr void flag(auto& x)
    {
        field(x, MSG_WriteByte, [] { return MSG_ReadByte() == 1; });
    }
    constexpr void real(auto& x)
    {
        field(x, MSG_WriteFloat, [this] { return in.real(); });
    }
    constexpr void vector(auto& x)
    {
        field(x, writeVec3, [this] { return in.vec3(); });
    }
    constexpr void pos(auto& x, const glm::vec3& origin)
    {
        field(x, [&](auto* b, const auto& v) { writeEighths(b, v, origin); }, [&] { return readEighths(origin); });
    }
    constexpr void quant(auto& x, float scale, bool byte = false, int lo = -32767)
    {
        field(x,
              [=](auto* b, float v)
        {
            const int n = za::clamp(static_cast<int>(za::round(v * scale)), lo, byte ? 255 : 32767);
            if (byte)
                MSG_WriteByte(b, n);
            else
                MSG_WriteShort(b, n);
        },
              [=] { return static_cast<float>(byte ? MSG_ReadByte() : MSG_ReadShort()) / scale; });
    }
    constexpr void rotation(auto& x, bool wide)
    {
        field(x,
              [wide](auto* b, const glm::quat& v)
        {
            const glm::quat q = v.w < 0.f ? -v : v;
            for (int i = 0; i < 3; i++)
            {
                if (wide)
                    MSG_WriteShort(b, za::clamp(static_cast<int>(za::round(q[i] * 32767.f)), -32767, 32767));
                else
                    MSG_WriteChar(b, za::clamp(static_cast<int>(za::round(q[i] * 127.f)), -127, 127));
            }
        },
              [wide]
        {
            glm::vec3 v;
            for (int i = 0; i < 3; i++)
                v[i] = wide ? static_cast<float>(MSG_ReadShort()) / 32767.f : static_cast<float>(MSG_ReadChar()) / 127.f;
            const float w2 = 1.f - glm::dot(v, v);
            return glm::normalize(glm::quat{w2 > 0.f ? za::sqrt(w2) : 0.f, v.x, v.y, v.z});
        });
    }

    constexpr void hand(auto& h, const glm::vec3& origin)
    {
        byteValue(h.flags);
        const bool solve = (h.flags & VrDrawnHand::solveBit) != 0;
        if (solve || (h.flags & VrDrawnHand::handBit))
        {
            pos(h.handOrigin, origin);
            field(h.handAngles, writeAngles16, readAngles16);
            if (!solve)
            {
                for (auto& finger : h.curl)
                    for (auto& c : finger)
                        field(c, [](auto* b, float v) { MSG_WriteChar(b, curlByte(v)); }, [] {
                            return static_cast<float>(MSG_ReadChar()) / 16.f;
                        });
                rotation(h.thumb, false);
            }
        }
        if (solve || (h.flags & VrDrawnHand::weaponBit))
        {
            word(h.weaponModel);
            byteValue(h.weaponFrame);
            if (!solve)
                byteValue(h.weaponSkin);
        }
        if (h.flags & VrDrawnHand::weaponBit)
        {
            pos(h.weaponOrigin, origin);
            field(h.weaponAngles, writeAngles16, readAngles16);
        }
    }

    constexpr void action(auto& a)
    {
        field(a.kind,
              [](auto* b, int k) { MSG_WriteByte(b, k < bodyaction::KindCount ? k : bodyaction::None); },
              []
        {
            const int k = MSG_ReadByte();
            return k >= 0 && k < bodyaction::KindCount ? k : bodyaction::None;
        });
        if (a.kind == bodyaction::None || a.kind >= bodyaction::KindCount)
            return;
        byteValue(a.flags);
        quant(a.since, 1000.f, false, 0);
        quant(a.speed, 255.f, true, 0);
        quant(a.aimRel, 8.f);
        field(a.normal,
              [](auto* b, const auto& v)
        {
            for (int k = 0; k < 3; k++)
                MSG_WriteChar(b, za::clamp(static_cast<int>(za::round(v[k] * 127.f)), -127, 127));
        },
              []
        {
            glm::vec3 n;
            for (int k = 0; k < 3; k++)
                n[k] = static_cast<float>(MSG_ReadChar()) / 127.f;
            return glm::length(n) > 1e-3f ? glm::normalize(n) : glm::vec3{0.f, 0.f, 1.f};
        });
        quant(a.ahead, 8.f);
    }

    constexpr void body(auto& p)
    {
        flag(p.valid);
        if (!p.valid)
            return;
        field(p.yaw, [](auto* b, float v) {
            MSG_WriteShort(b, static_cast<int>(za::round(v * 65536.f / 360.f)) & 65535);
        }, [] { return static_cast<float>(MSG_ReadShort()) * (360.f / 65536.f); });
        quant(p.headHeight, 1000.f);
        quant(p.standingHeight, 1000.f);
        quant(p.leanHold, 255.f, true, 0);
        action(p.action);
    }

    constexpr void lamp(auto& l, const glm::vec3& origin)
    {
        const auto flags = [](int f) { return (f & VrDrawnLamp::placedBit) ? f : f & VrDrawnLamp::lighterBit; };
        field(l.flags, [=](auto* b, int f) { MSG_WriteByte(b, flags(f)); }, [=] { return flags(MSG_ReadByte()); });
        if (l.flags & VrDrawnLamp::lighterBit)
        {
            byteValue(l.lid);
            byteValue(l.size16);
            pos(l.lighterAt, origin);
            field(l.lighterRot, [](auto* b, const auto& q) {
                MSG_WriteLong(b, static_cast<int>(netquat::pack(q)));
            }, [] { return netquat::unpack(static_cast<za::U32>(MSG_ReadLong())); });
        }
        if (!(l.flags & VrDrawnLamp::placedBit))
            return;
        pos(l.origin, origin);
        rotation(l.rot, true);
        if (l.flags & VrDrawnLamp::litBit)
            quant(l.range, 1.f, false, 0);
    }

    constexpr void placed(auto& at, auto& angles, const GearFrame& f)
    {
        field(at, [&](auto* b, const auto& v) { writeEighths(b, gearLocal(v, f), glm::vec3{0.f}); }, [&] {
            return gearWorld(readEighths(glm::vec3{0.f}), f);
        });
        field(angles, [&](auto* b, const auto& v) { writeAngles16(b, v - f.turn); }, [&] { return readGearAngles(f); });
    }

    constexpr void holsters(auto& h, const glm::vec3& origin, bool points, float yaw)
    {
        flag(h.valid);
        if (!h.valid)
            return;
        if (points)
            for (auto& p : h.at)
                pos(p, origin);
        byteValue(h.weapons);
        byteValue(h.mirrored);
        GearFrame f{};
        if (!points)
            f = bodyFrame(origin, yaw);
        for (int i = 0; i < VrDrawnHolsters::count; i++)
        {
            if (!(h.weapons & (1 << i)))
                continue;
            word(h.model[i]);
            byteValue(h.frame[i]);
            byteValue(h.skin[i]);
            if (points)
            {
                pos(h.origin[i], origin);
                field(h.angles[i], writeAngles16, readAngles16);
            }
            else
                placed(h.origin[i], h.angles[i], f);
        }
    }

    constexpr void gear(auto& g, const glm::vec3& origin, float yaw, const VrDrawnHand* hands)
    {
        word(g.shown);
        word(g.mirrored);
        field(g.wrist, MSG_WriteByte, [] { return MSG_ReadByte() ? 1 : 0; });
        GearFrame bodyAxes{}, wrist{};
        if constexpr (op != RawOp::Inspect)
        {
            bodyAxes = bodyFrame(origin, yaw);
            wrist    = wristFrame(g, hands, bodyAxes);
        }
        for (int i = 0; i < VrDrawnGear::count; i++)
        {
            if (!(g.shown & (1 << i)))
                continue;
            word(g.model[i]);
            byteValue(g.frame[i]);
            byteValue(g.skin[i]);
            byteValue(g.scale[i]);
            placed(g.origin[i], g.angles[i], i >= VrDrawnGear::gadget && i < VrDrawnGear::pouch ? wrist : bodyAxes);
        }
        if (g.shown & (1 << VrDrawnGear::ammoPouch))
        {
            byteValue(g.pouchKind);
            byteValue(g.pouchCount);
            byteValue(g.pouchKind2);
            byteValue(g.pouchCount2);
        }
    }

    constexpr void move(auto& m)
    {
        vector(m.headAngles);
        real(m.vrYaw);
        for (auto& h : m.hands)
        {
            vector(h.pos);
            vector(h.rot);
            vector(h.vel);
            vector(h.throwVel);
            real(h.velMag);
            vector(h.angVel);
            vector(h.throwFlick);
            vector(h.throwPos);
            real(h.throwAge);
            vector(h.tracked);
            vector(h.ownVel);
        }
        vector(m.headVel);
        for (auto& x : m.muzzlePos)
            vector(x);
        byteValue(m.armStroke);
        word(m.vrBits0);
        vector(m.teleportTarget);
        for (auto& x : m.hotspots)
            byteValue(x);
        vector(m.roomscaleMove);
        byteValue(m.buttons);
        byteValue(m.sawCord);
        byteValue(m.handDrop);
        word(m.handSynth);
        vector(m.origin);
        vector(m.headPos);
        for (auto& x : m.shotRot)
            vector(x);
        for (auto& x : m.loadPort)
            vector(x);
        for (auto& x : m.loadPortAxis)
            vector(x);
        for (auto& x : m.loadPortFace)
            vector(x);
        for (auto& x : m.launchOfs)
            vector(x);
        for (auto& box : m.magBox)
            for (auto& x : box)
                vector(x);
        for (auto& x : m.ammoPouch)
            vector(x);
        flag(m.lampLit);
        if (m.lampLit)
        {
            vector(m.lampLens);
            vector(m.lampDir);
            real(m.lampRange);
            real(m.lampCos);
        }
        real(m.poseClock);
        real(m.light);
        const glm::vec3 origin = in.finite ? m.origin : glm::vec3{0.f};
        for (auto& h : m.drawn)
            hand(h, origin);
        body(m.body);
        holsters(m.holsters, origin, true, 0.f);
        lamp(m.lamp, origin);
        gear(m.gear, origin, m.body.valid ? m.body.yaw : 0.f, m.drawn.data());
        word(m.pressButton);
        word(m.pressHand);
        byteValue(m.kick.flags);
        if (m.kick.flags & VrKick::posed)
        {
            vector(m.kick.hip);
            vector(m.kick.foot);
        }
        byteValue(m.legs.shown);
        if (m.legs.shown)
        {
            for (auto& side : m.legs.part)
                for (auto& part : side)
                {
                    vector(part.at);
                    rotation(part.rot, true);
                    real(part.length);
                }
            word(m.legs.revision);
        }
    }
};
static_assert(
    []
{
    VrMove m;
    movefields::populate(m);
    movefields::Coverage fields;
    Raw<RawOp::Inspect>{.coverage = &fields}.move(m);
    for (auto& part : m.legs.shape) // supplied by the slot's calibration, even for loopback
        for (auto& corner : part)
            fields.touch(corner);
    return fields.complete(m);
}(),
    "clc_move: raw move codec missed a VrMove field");

using Out = Raw<RawOp::Write>;
using In  = Raw<RawOp::Read>;
} // namespace

void writeDrawnHand(sizebuf_t* buf, const VrDrawnHand& h, const glm::vec3& origin)
{
    Out{buf}.hand(h, origin);
}
VrDrawnHand readDrawnHand(const glm::vec3& origin)
{
    VrDrawnHand h;
    In{}.hand(h, origin);
    return h;
}
void bodyaction::write(sizebuf_s* buf, const bodyaction::State& a)
{
    Out{buf}.action(a);
}
bodyaction::State bodyaction::read()
{
    bodyaction::State a;
    In{}.action(a);
    return a;
}
void writeBodyPose(sizebuf_t* buf, const VrBodyPose& p)
{
    Out{buf}.body(p);
}
VrBodyPose readBodyPose()
{
    VrBodyPose p;
    In{}.body(p);
    return p;
}
void writeDrawnHolsters(sizebuf_t* buf, const VrDrawnHolsters& h, const glm::vec3& origin, bool points, float bodyYaw)
{
    Out{buf}.holsters(h, origin, points, bodyYaw);
}
VrDrawnHolsters readDrawnHolsters(const glm::vec3& origin, bool points, float bodyYaw)
{
    VrDrawnHolsters h;
    In{}.holsters(h, origin, points, bodyYaw);
    return h;
}
void writeDrawnLamp(sizebuf_t* buf, const VrDrawnLamp& l, const glm::vec3& origin)
{
    Out{buf}.lamp(l, origin);
}
VrDrawnLamp readDrawnLamp(const glm::vec3& origin)
{
    VrDrawnLamp l;
    In{}.lamp(l, origin);
    return l;
}
void writeDrawnGear(sizebuf_t* buf, const VrDrawnGear& g, const glm::vec3& origin, float bodyYaw, const VrDrawnHand* hands)
{
    Out{buf}.gear(g, origin, bodyYaw, hands);
}
VrDrawnGear readDrawnGear(const glm::vec3& origin, float bodyYaw, const VrDrawnHand* hands)
{
    VrDrawnGear g;
    In{}.gear(g, origin, bodyYaw, hands);
    return g;
}
void writeVrMove(sizebuf_t* buf, const VrMove& move)
{
    Out{buf}.move(move);
}
za::Optional<VrMove> readVrMove()
{
    In     in;
    VrMove move;
    in.move(move);
    if (!in.in.finite)
        return za::nullOpt;
    return za::makeOptional(ZA_MOVE(move));
}
} // namespace qvr
