#include "q_types.h"
#include <glm/vec3.hpp>
#include "q_limits.h"
#include "common.h"
#include "mathlib.h"
#include "protocol.h"
#include "net.h"
#include "cmd.h"
#include "console.h"
#include "vr_api_proto.h"
#include "vr_protocol.hpp"

#include "Zancle/Algorithm/LowerBound.hpp"
#include "Zancle/Algorithm/Sort.hpp"
#include "Zancle/Algorithm/StableSort.hpp"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/Limits.hpp"
#include "Zancle/Base/Memcmp.hpp"
#include "Zancle/Base/Memcpy.hpp"
#include "Zancle/Base/Memset.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sqrt.hpp"

#include "vr_netsnap_codec.hpp"
#include "vr_netmove.hpp"
namespace qvr::netsnap
{

void Snapshot::clear()
{
    seq = 0;
    records.clear();
    bytes.clear();
}

void Snapshot::add(int key, const za::U8* d, int len)
{
    records.emplaceBack(Record{key, static_cast<za::I32>(bytes.size()), len});
    if (len > 0)
    {
        bytes.emplaceBackRange(d, static_cast<za::SizeT>(len));
    }
}

void Snapshot::sortByKey()
{
    za::quickSort(records.begin(), records.end(), [](const Record& a, const Record& b) { return a.key < b.key; });
}

const za::U8* Snapshot::data(const Record& r) const
{
    return bytes.data() + r.at;
}

namespace codec
{

[[nodiscard]] int varintSize(za::U32 u)
{
    int n = 1;
    for (; u >= 0x80u; u >>= 7)
    {
        n++;
    }
    return n;
}

[[nodiscard]] za::U32 entryHead(int key, int prevKey, int op)
{
    return (static_cast<za::U32>(key - prevKey) << 2) | static_cast<za::U32>(op);
}

// `cur`'s bytes as a delta from `base`'s (the same length): a byte a 8 groups (any changed), a mask byte each changed
// group, then its changed bytes. Its size; written into `buf` unless nullptr.
int bytesDelta(sizebuf_t* buf, const za::U8* base, const za::U8* cur, int len)
{
    const int groups = (len + 7) / 8;
    const int tops   = (groups + 7) / 8;
    za::U8    masks[maxDeltaLen / 8]{};
    za::U8    top[maxDeltaLen / 64]{};
    int       size = tops;
    for (int i = 0; i < len; i++)
    {
        if (base[i] != cur[i])
        {
            masks[i / 8] = static_cast<za::U8>(masks[i / 8] | (1 << (i % 8)));
            size++;
        }
    }
    for (int g = 0; g < groups; g++)
    {
        if (masks[g])
        {
            top[g / 8] = static_cast<za::U8>(top[g / 8] | (1 << (g % 8)));
            size++;
        }
    }
    if (!buf)
    {
        return size;
    }
    for (int t = 0; t < tops; t++)
    {
        MSG_WriteByte(buf, top[t]);
    }
    for (int g = 0; g < groups; g++)
    {
        if (!masks[g])
        {
            continue;
        }
        MSG_WriteByte(buf, masks[g]);
        for (int k = 0; k < 8; k++)
        {
            if (masks[g] & (1 << k))
            {
                MSG_WriteByte(buf, cur[g * 8 + k]);
            }
        }
    }
    return size;
}

// bytesDelta's, read from net_message (no further than `end`) onto `out` (the base's bytes): false when malformed.
[[nodiscard]] bool readBytesDelta(za::U8* out, int len, int end)
{
    const int groups = (len + 7) / 8;
    const int tops   = (groups + 7) / 8;
    za::U8    top[maxDeltaLen / 64]{};
    if (len > maxDeltaLen)
    {
        return false;
    }
    for (int t = 0; t < tops; t++)
    {
        if (msg_readcount >= end)
        {
            return false;
        }
        top[t] = static_cast<za::U8>(MSG_ReadByte());
    }
    for (int g = 0; g < groups; g++)
    {
        if (!(top[g / 8] & (1 << (g % 8))))
        {
            continue;
        }
        if (msg_readcount >= end)
        {
            return false;
        }
        const int mask = MSG_ReadByte();
        for (int k = 0; k < 8; k++)
        {
            if (!(mask & (1 << k)))
            {
                continue;
            }
            const int i = g * 8 + k;
            if (i >= len || msg_readcount >= end)
            {
                return false;
            }
            out[i] = static_cast<za::U8>(MSG_ReadByte());
        }
    }
    return !msg_badread;
}

void addFrom(Snapshot& to, const Snapshot& from, const Record& r)
{
    to.add(r.key, from.data(r), r.len);
}

// `s`'s record of `key` (records sorted by key), nullptr none.
[[nodiscard]] const Record* findKey(const Snapshot& s, int key)
{
    const Record* const first = s.records.data();
    const Record* const last  = first + s.records.size();
    const Record* const r     = za::lowerBound(first, last, key, [](const Record& x, int k) { return x.key < k; });
    return r != last && r->key == key ? r : nullptr;
}

// ---- B12b: an entity's update by its fields ---------------------------------------------------------------------------
//
// NetQuake's entity update (sv_main.c SV_WriteEntitiesToClient: its bits, its number, then each field its bits name, then
// Quake VR's own, vr_server.cpp VR_WriteEntityUpdate) changes its layout whenever a field comes or goes, and a moving
// thing's fields change every frame: byte by byte, against the base, a grunt's update cost about 10 B a frame. By its
// fields (opFields): [varint the changed fields' mask (fieldOrder: the ones that change most first; then the tail's, the
// bits')][varint the bits xor the base's, if changed][each changed field: zigzag varint its change modulo its size][the
// tail (what follows the last field), if changed: varint (length << 1 | delta), then bytesDelta of the base's or its
// bytes]. A field the base lacks counts from 0. Lossless whatever the bytes mean: the server only sends it when the
// client's decoding of it gives back the update exactly (fieldsVerify), else byte by byte or whole as before.

constexpr int wireFields = 16; // model, frame, colormap, skin, effects, origin1, angle1, origin2, angle2, origin3,
                               // angle3, alpha, scale, frame2, model2, lerpfinish: their order in the update
constexpr int wireBit[wireFields] =
    {U_MODEL,
     U_FRAME,
     U_COLORMAP,
     U_SKIN,
     U_EFFECTS,
     U_ORIGIN1,
     U_ANGLE1,
     U_ORIGIN2,
     U_ANGLE2,
     U_ORIGIN3,
     U_ANGLE3,
     U_ALPHA,
     U_SCALE,
     U_FRAME2,
     U_MODEL2,
     U_LERPFINISH};
constexpr int fieldOrder[wireFields] = {15, 1, 5, 7, 9, 8, 6, 10, 0, 2, 3, 4, 11, 12, 13, 14}; // mask bit 1 + i -> field
constexpr za::U32               maskTrend = 1u, maskTail = 1u << (wireFields + 1), maskBits = 1u << (wireFields + 2);
[[nodiscard]] constexpr za::U32 maskField(int m)
{
    return 1u << (1 + m);
}
[[nodiscard]] constexpr bool trendField(int f) // the origins and angles: a moving thing's
{
    return f >= 5 && f <= 10;
}

struct EntFields
{
    za::U32       bits{0};
    int           num{0};
    za::U32       v[wireFields]{}; // each present field's bytes as a little-endian number (absent: 0)
    const za::U8* tail{nullptr};
    int           tailLen{0};
};

[[nodiscard]] int fieldSize(int f, unsigned pflags)
{
    const bool coord = f == 5 || f == 7 || f == 9, angle = f == 6 || f == 8 || f == 10;
    if (coord)
    {
        return (pflags & (PRFL_FLOATCOORD | PRFL_INT32COORD)) ? 4 : (pflags & PRFL_24BITCOORD) ? 3 : 2;
    }
    if (angle)
    {
        return (pflags & PRFL_FLOATANGLE) ? 4 : (pflags & PRFL_SHORTANGLE) ? 2 : 1;
    }
    return 1;
}

// An update's bytes into its fields: false when they are not one (too short).
[[nodiscard]] bool parseFields(const za::U8* d, int len, unsigned pflags, EntFields& e)
{
    int        at   = 0;
    const auto take = [&](int n, za::U32& out)
    {
        if (at + n > len)
        {
            return false;
        }
        out = 0;
        for (int k = 0; k < n; k++)
        {
            out |= static_cast<za::U32>(d[at + k]) << (8 * k);
        }
        at += n;
        return true;
    };
    za::U32 b = 0;
    if (!take(1, e.bits) || !(e.bits & U_SIGNAL))
    {
        return false;
    }
    if ((e.bits & U_MOREBITS) && !(take(1, b) && ((e.bits |= b << 8), true)))
    {
        return false;
    }
    if ((e.bits & U_EXTEND1) && !(take(1, b) && ((e.bits |= b << 16), true)))
    {
        return false;
    }
    if ((e.bits & U_EXTEND2) && !(take(1, b) && ((e.bits |= b << 24), true)))
    {
        return false;
    }
    za::U32 num = 0;
    if (!take((e.bits & U_LONGENTITY) ? 2 : 1, num))
    {
        return false;
    }
    e.num = static_cast<int>(num);
    for (int f = 0; f < wireFields; f++)
    {
        e.v[f] = 0;
        if ((e.bits & static_cast<za::U32>(wireBit[f])) && !take(fieldSize(f, pflags), e.v[f]))
        {
            return false;
        }
    }
    e.tail    = d + at;
    e.tailLen = len - at;
    return true;
}

// The fields back into an update's bytes (at most `most`): its length, -1 when it does not fit.
[[nodiscard]] int writeFields(const EntFields& e, unsigned pflags, za::U8* out, int most)
{
    int        at  = 0;
    const auto put = [&](za::U32 v, int n)
    {
        for (int k = 0; k < n && at < most; k++)
        {
            out[at++] = static_cast<za::U8>(v >> (8 * k));
        }
    };
    put(e.bits, 1);
    if (e.bits & U_MOREBITS)
    {
        put(e.bits >> 8, 1);
    }
    if (e.bits & U_EXTEND1)
    {
        put(e.bits >> 16, 1);
    }
    if (e.bits & U_EXTEND2)
    {
        put(e.bits >> 24, 1);
    }
    put(static_cast<za::U32>(e.num), (e.bits & U_LONGENTITY) ? 2 : 1);
    for (int f = 0; f < wireFields; f++)
    {
        if (e.bits & static_cast<za::U32>(wireBit[f]))
        {
            put(e.v[f], fieldSize(f, pflags));
        }
    }
    if (at + e.tailLen > most)
    {
        return -1;
    }
    ZA_MEMCPY(out + at, e.tail, static_cast<za::SizeT>(e.tailLen));
    return at + e.tailLen;
}

int putVarint(za::U8* out, za::U32 v)
{
    int n = 0;
    for (; v >= 0x80u; v >>= 7)
    {
        out[n++] = static_cast<za::U8>(v | 0x80u);
    }
    out[n++] = static_cast<za::U8>(v);
    return n;
}

[[nodiscard]] bool getVarint(const za::U8* d, int len, int& at, za::U32& v)
{
    v = 0;
    for (int shift = 0; shift < 35; shift += 7)
    {
        if (at >= len)
        {
            return false;
        }
        const za::U8 b = d[at++];
        v |= static_cast<za::U32>(b & 0x7f) << shift;
        if (!(b & 0x80))
        {
            return true;
        }
    }
    return false;
}

// A field's change modulo its size (`n` bytes), zigzagged: small either way.
[[nodiscard]] za::U32 fieldChange(za::U32 base, za::U32 cur, int n)
{
    const za::U32 mask = n >= 4 ? 0xFFFFFFFFu : (1u << (8 * n)) - 1u;
    const za::U32 d    = (cur - base) & mask;
    const za::U32 half = n >= 4 ? 0x80000000u : 1u << (8 * n - 1);
    const za::I64 s    = d >= half ? static_cast<za::I64>(d) - static_cast<za::I64>(mask) - 1 : static_cast<za::I64>(d);
    return static_cast<za::U32>(s >= 0 ? s * 2 : -s * 2 - 1);
}

[[nodiscard]] za::U32 fieldApply(za::U32 base, za::U32 zig, int n)
{
    const za::U32 mask = n >= 4 ? 0xFFFFFFFFu : (1u << (8 * n)) - 1u;
    const za::I64 s    = (zig & 1u) ? -static_cast<za::I64>(zig >> 1) - 1 : static_cast<za::I64>(zig >> 1);
    return (base + static_cast<za::U32>(s)) & mask;
}


// Each field's reference (`ref`): the base's value, or with `trend` (the base's older record, `older`; `ahead` frames past
// the base, it `span` past the older) an origin's or angle's where its last change carries it (the base's plus that
// change times ahead / span, in integers: the same on both sides). False: no trend there (the older not an update).
[[nodiscard]] bool fieldRefs(const EntFields& b, const Trend* trend, const za::U8* older, int olderLen, unsigned pflags, za::U32* ref)
{
    ZA_MEMCPY(ref, b.v, sizeof(b.v));
    if (!trend)
    {
        return true;
    }
    EntFields o;
    if (!older || trend->span <= 0 || !parseFields(older, olderLen, pflags, o))
    {
        return false;
    }
    for (int f = 0; f < wireFields; f++)
    {
        const za::U32 bit = static_cast<za::U32>(wireBit[f]);
        if (!trendField(f) || !(b.bits & bit) || !(o.bits & bit))
        {
            continue;
        }
        const int     n    = fieldSize(f, pflags);
        const za::U32 zig  = fieldChange(o.v[f], b.v[f], n);
        const za::I64 d    = (zig & 1u) ? -static_cast<za::I64>(zig >> 1) - 1 : static_cast<za::I64>(zig >> 1);
        const za::I64 step = d * trend->ahead / trend->span;
        const za::U32 mask = n >= 4 ? 0xFFFFFFFFu : (1u << (8 * n)) - 1u;
        ref[f]             = (b.v[f] + static_cast<za::U32>(step)) & mask;
    }
    return true;
}

// `cur` (an entity's update) by its fields against `base`'s into `out` (at most fieldsMost): its size, -1 when not.
// With `trend` (and the base's older record), the origins and angles against their trend too when that is smaller.
[[nodiscard]] int fieldsEncode(
    const za::U8* base,
    int           baseLen,
    const za::U8* cur,
    int           curLen,
    unsigned      pflags,
    za::U8*       out,
    const Trend*  trend    = nullptr,
    const za::U8* older    = nullptr,
    int           olderLen = 0)
{
    EntFields b, c;
    if (curLen > maxDeltaLen || !parseFields(base, baseLen, pflags, b) || !parseFields(cur, curLen, pflags, c) ||
        b.num != c.num)
    {
        return -1;
    }
    za::U32    mask = 0;
    za::U32    zig[wireFields]{};
    za::U32    refs[2][wireFields];
    const bool trended = trend && fieldRefs(b, trend, older, olderLen, pflags, refs[1]);
    (void)fieldRefs(b, nullptr, nullptr, 0, pflags, refs[0]);
    int bestCost = 1 << 30;
    for (int k = 0; k < (trended ? 2 : 1); k++)
    {
        za::U32 km = k ? maskTrend : 0u;
        za::U32 kz[wireFields]{};
        int     cost = 0;
        for (int m = 0; m < wireFields; m++)
        {
            const int f = fieldOrder[m];
            if (!(c.bits & static_cast<za::U32>(wireBit[f])))
            {
                continue;
            }
            kz[m] = fieldChange(refs[k][f], c.v[f], fieldSize(f, pflags));
            km |= kz[m] != 0 ? maskField(m) : 0u;
            cost += kz[m] != 0 ? varintSize(kz[m]) : 0;
        }
        cost += varintSize(km);
        if (cost < bestCost)
        {
            bestCost = cost;
            mask     = km;
            ZA_MEMCPY(zig, kz, sizeof(zig));
        }
    }
    const bool tailSame = b.tailLen == c.tailLen && ZA_MEMCMP(b.tail, c.tail, static_cast<za::SizeT>(c.tailLen)) == 0;
    mask |= tailSame ? 0u : maskTail;
    mask |= b.bits != c.bits ? maskBits : 0u;
    int at = putVarint(out, mask);
    if (mask & maskBits)
    {
        at += putVarint(out + at, b.bits ^ c.bits);
    }
    for (int m = 0; m < wireFields; m++)
    {
        if (mask & maskField(m))
        {
            at += putVarint(out + at, zig[m]);
        }
    }
    if (!tailSame)
    {
        const bool delta = b.tailLen == c.tailLen && bytesDelta(nullptr, b.tail, c.tail, c.tailLen) < c.tailLen;
        at += putVarint(out + at, static_cast<za::U32>(c.tailLen) << 1 | (delta ? 1u : 0u));
        if (delta)
        {
            za::U8    tmp[maxDeltaLen + maxDeltaLen / 8 + maxDeltaLen / 64]{};
            sizebuf_t sb{};
            sb.data    = tmp;
            sb.maxsize = static_cast<int>(sizeof(tmp));
            bytesDelta(&sb, b.tail, c.tail, c.tailLen);
            if (at + sb.cursize > fieldsMost)
            {
                return -1;
            }
            ZA_MEMCPY(out + at, tmp, static_cast<za::SizeT>(sb.cursize));
            at += sb.cursize;
        }
        else
        {
            if (at + c.tailLen > fieldsMost)
            {
                return -1;
            }
            ZA_MEMCPY(out + at, c.tail, static_cast<za::SizeT>(c.tailLen));
            at += c.tailLen;
        }
    }
    return at;
}

// fieldsEncode's (`d`, at most `len` bytes) against `base` into `out` (fieldsMost): the update's length, -1 when
// malformed; `used`: the bytes read.
[[nodiscard]] int fieldsDecode(
    const za::U8* base,
    int           baseLen,
    const za::U8* d,
    int           len,
    unsigned      pflags,
    za::U8*       out,
    int&          used,
    const Trend*  trend    = nullptr,
    const za::U8* older    = nullptr,
    int           olderLen = 0)
{
    EntFields e;
    if (!parseFields(base, baseLen, pflags, e))
    {
        return -1;
    }
    int     at   = 0;
    za::U32 mask = 0, x = 0;
    if (!getVarint(d, len, at, mask) || mask >= (maskBits << 1))
    {
        return -1;
    }
    za::U32 ref[wireFields];
    if (!fieldRefs(e, (mask & maskTrend) ? trend : nullptr, older, olderLen, pflags, ref) || ((mask & maskTrend) && !trend))
    {
        return -1;
    }
    if ((mask & maskBits) && !(getVarint(d, len, at, x) && ((e.bits ^= x), true)))
    {
        return -1;
    }
    if (!(e.bits & U_SIGNAL))
    {
        return -1;
    }
    for (int m = 0; m < wireFields; m++)
    {
        const int  f       = fieldOrder[m];
        const bool present = (e.bits & static_cast<za::U32>(wireBit[f])) != 0;
        e.v[f]             = present ? ref[f] : 0;
        if (!(mask & maskField(m)))
        {
            continue;
        }
        za::U32 zig = 0;
        if (!present || !getVarint(d, len, at, zig))
        {
            return -1;
        }
        e.v[f] = fieldApply(ref[f], zig, fieldSize(f, pflags));
    }
    za::U8 tail[maxDeltaLen];
    if (mask & maskTail)
    {
        za::U32 head = 0;
        if (!getVarint(d, len, at, head) || (head >> 1) > static_cast<za::U32>(maxDeltaLen))
        {
            return -1;
        }
        const int tl = static_cast<int>(head >> 1);
        if (head & 1u)
        {
            if (tl != e.tailLen)
            {
                return -1;
            }
            ZA_MEMCPY(tail, e.tail, static_cast<za::SizeT>(tl));
            // (bytesDelta's layout, read from `d`)
            const int groups = (tl + 7) / 8, tops = (groups + 7) / 8;
            if (at + tops > len)
            {
                return -1;
            }
            const za::U8* top = d + at;
            at += tops;
            for (int g = 0; g < groups; g++)
            {
                if (!(top[g / 8] & (1 << (g % 8))))
                {
                    continue;
                }
                if (at >= len)
                {
                    return -1;
                }
                const int gm = d[at++];
                for (int k = 0; k < 8; k++)
                {
                    if (!(gm & (1 << k)))
                    {
                        continue;
                    }
                    if (g * 8 + k >= tl || at >= len)
                    {
                        return -1;
                    }
                    tail[g * 8 + k] = d[at++];
                }
            }
        }
        else
        {
            if (at + tl > len)
            {
                return -1;
            }
            ZA_MEMCPY(tail, d + at, static_cast<za::SizeT>(tl));
            at += tl;
        }
        e.tail    = tail;
        e.tailLen = tl;
    }
    used = at;
    return writeFields(e, pflags, out, fieldsMost);
}

// fieldsEncode's `size` bytes in fieldsBuf decode against `base` to `cur` exactly (else it is not sent: B12b's safety).
[[nodiscard]] bool fieldsVerify(
    const za::U8* base,
    int           baseLen,
    const za::U8* cur,
    int           curLen,
    const za::U8* fieldsBuf,
    int           size,
    unsigned      pflags,
    const Trend*  trend    = nullptr,
    const za::U8* older    = nullptr,
    int           olderLen = 0)
{
    za::U8    fieldsCheck[fieldsMost];
    int       used = 0;
    const int n    = fieldsDecode(base, baseLen, fieldsBuf, size, pflags, fieldsCheck, used, trend, older, olderLen);
    return n == curLen && used == size && ZA_MEMCMP(fieldsCheck, cur, static_cast<za::SizeT>(n)) == 0;
}

bool decode(const Snapshot* base, int bodyLen, Snapshot& out, unsigned pflags, const Trend* trend, const DecodeStats* stats)
{
    za::U8     fieldsCheck[fieldsMost];
    long long* tally = stats ? stats->bytes : nullptr;
    out.records.clear();
    out.bytes.clear();
    const int end = msg_readcount + bodyLen;
    if (bodyLen < 0 || end > net_message.cursize)
    {
        return false;
    }
    za::SizeT       bi         = 0;
    const za::SizeT bn         = base ? base->records.size() : 0;
    int             prevKey    = -1;
    int             tallyClass = 0, tallyAt = msg_readcount, tallyOp = -1;
    while (msg_readcount < end)
    {
        // (a key's step is at most the last key + 1, from none: the predict record alone in a delta was refused
        // under a limit of 2 x avatarKey -- mp_loss's undecodable snapshots, B8b)
        const int entryAt = msg_readcount;
        za::U32   head;
        if (!netmove::readVarint(head) || (head >> 2) == 0 || (head >> 2) > static_cast<za::U32>(keyLimit) ||
            prevKey + static_cast<int>(head >> 2) >= keyLimit)
        {
            return false;
        }
        const int key = prevKey + static_cast<int>(head >> 2);
        const int op  = static_cast<int>(head & 3u);
        prevKey       = key;
        if (tally)
        {
            tally[tallyClass] += entryAt - tallyAt; // (the entry before: its bytes to its class)
            if (tallyClass == 1 && tallyOp >= 0)
            {
                stats->entOps[tallyOp][0]++;
                stats->entOps[tallyOp][1] += entryAt - tallyAt;
            }
            tallyClass  = keyClass(key);
            tallyOp     = static_cast<int>(head & 3u);
            tallyAt     = entryAt;
            const int e = key - poseKey;
            if (op != opGone && e >= 0 && e < 65536)
            {
                stats->pose(e);
            }
        }
        while (bi < bn && base->records[bi].key < key)
        {
            addFrom(out, *base, base->records[bi++]); // (unchanged)
        }
        const Record* b = bi < bn && base->records[bi].key == key ? &base->records[bi] : nullptr;
        bi += b ? 1 : 0;
        if (op == opGone)
        {
            if (!b)
            {
                return false;
            }
            continue;
        }
        if (op == opWhole)
        {
            za::U32 len;
            if (!netmove::readVarint(len) || len > static_cast<za::U32>(end - msg_readcount))
            {
                return false;
            }
            out.add(key, net_message.data + msg_readcount, static_cast<int>(len));
            out.records.back().fresh = true;
            msg_readcount += static_cast<int>(len);
            continue;
        }
        if (!b)
        {
            return false;
        }
        if (op == opFields)
        {
            int           used = 0;
            const Record* o    = trend ? findKey(*trend->older, key) : nullptr;
            const int     n    = fieldsDecode(base->data(*b),
                                              b->len,
                                              net_message.data + msg_readcount,
                                              end - msg_readcount,
                                              pflags,
                                              fieldsCheck,
                                              used,
                                              trend,
                                              o ? trend->older->data(*o) : nullptr,
                                              o ? o->len : 0);
            if (n < 0)
            {
                return false;
            }
            out.add(key, fieldsCheck, n);
            out.records.back().fresh = true;
            msg_readcount += used;
            continue;
        }
        const za::I32 at = static_cast<za::I32>(out.bytes.size());
        addFrom(out, *base, *b);
        out.records.back().fresh = true;
        if (!readBytesDelta(out.bytes.data() + at, b->len, end))
        {
            return false;
        }
    }
    while (bi < bn)
    {
        addFrom(out, *base, base->records[bi++]);
    }
    if (tally)
    {
        tally[tallyClass] += msg_readcount - tallyAt;
        if (tallyClass == 1 && tallyOp >= 0)
        {
            stats->entOps[tallyOp][0]++;
            stats->entOps[tallyOp][1] += msg_readcount - tallyAt;
        }
    }
    return msg_readcount == end && !msg_badread;
}

} // namespace codec

} // namespace qvr::netsnap
