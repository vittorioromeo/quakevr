#pragma once
#include "vr_netsnap.hpp"
#include "Zancle/Vocabulary/FunctionRef.hpp"
namespace qvr::netsnap::codec
{
inline constexpr int   opGone      = 0;
inline constexpr int   opWhole     = 1;
inline constexpr int   opDelta     = 2;
inline constexpr int   maxDeltaLen = 2048;      // a longer record always goes whole
inline constexpr int   headerMost  = 2 + 5 * 3; // svc_quakevr, the sub-command and three varints
inline constexpr int   opFields    = 3;
inline constexpr int   fieldsMost  = maxDeltaLen + 64; // an update's bytes at most (a longer one: not by its fields)
inline constexpr float nearUnits   = 256.f;            // a record's weight: 1 here, halving each this much farther ...
inline constexpr float aheadWeight = 2.f; // ... twice ahead of his view (within 60 degrees), twice again another player's

struct DecodeStats
{
    long long* bytes;
    long long (*entOps)[2];
    za::FunctionRef<void(int)> pose;
};
[[nodiscard]] bool          decode(const Snapshot*    base,
                                   int                bodyLen,
                                   Snapshot&          out,
                                   unsigned           pflags,
                                   const Trend*       trend,
                                   const DecodeStats* stats = nullptr);
[[nodiscard]] int           varintSize(za::U32 u);
[[nodiscard]] za::U32       entryHead(int key, int prevKey, int op);
int                         bytesDelta(sizebuf_t* buf, const za::U8* base, const za::U8* cur, int len);
void                        addFrom(Snapshot& to, const Snapshot& from, const Record& r);
[[nodiscard]] const Record* findKey(const Snapshot& s, int key);
[[nodiscard]] int           fieldsEncode(
    const za::U8* base,
    int           baseLen,
    const za::U8* cur,
    int           curLen,
    unsigned      pflags,
    za::U8*       out,
    const Trend*  trend,
    const za::U8* older,
    int           olderLen);
[[nodiscard]] bool fieldsVerify(
    const za::U8* base,
    int           baseLen,
    const za::U8* cur,
    int           curLen,
    const za::U8* fieldsBuf,
    int           size,
    unsigned      pflags,
    const Trend*  trend,
    const za::U8* older,
    int           olderLen);
} // namespace qvr::netsnap::codec
