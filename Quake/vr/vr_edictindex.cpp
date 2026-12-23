#include "q_types.h"
#include "q_entity_effects.h"
#include <stddef.h>
// vr_edictindex.cpp -- the server's edicts indexed by classname and by the bits of a few flag fields, kept exact as
// they change, so that find() on .classname and findflags() on those fields step straight to the next match instead of
// walking every edict (an edict is several KB: a walk of 1800 costs ~10 us, and secret2's fight made ~50 a frame).
// docs/vr-port/PERF_DECISIONS.md, 9; archive/ROUND21.md, "QuakeC's scans through an index".
//
// Exact, by construction: an edict's entry is read again from the edict after every change that can move it:
// - QuakeC's writes: every field store is OP_ADDRESS then OP_STOREP. OP_ADDRESS of a watched field records the address
//   (VR_EdictIndex_Address); the STOREP into it marks the edict (VR_EdictIndex_Stored), after the write. A recorded
//   address never stored into is marked when the outermost QuakeC call returns (VR_EdictIndex_TopLevelDone).
// - The engine's: an edict freed or taken (ED_AddToFreeList, ED_RemoveFromFreeList), cleared (ED_ClearEdict, ED_Alloc),
//   parsed (ED_ParseEdict), a client's fields cleared (host_cmd.c), Box3D's classnames: VR_EdictIndex_Touch. The
//   engine writes .flags itself only for the ground, water-jump, god and notarget bits: those bits are not indexed.
// - Text: a classname whose string is the progs' own or a string made once (PR_AllocString: the map's, a save's) is
//   listed under its text; any other (a temp string, a zoned one, an engine pointer) can change under the same
//   string_t without a write, so its edict is "volatile": its text is compared at the query, as find() did.
// - A load, a map, the progs: everything is read again at the next query (VR_EdictIndex_Reset).
// The same stores of .origin, .mins, .maxs and .solid (watchGeometry) mark the edict for findradius instead
// (vr_findradius.cpp), as do the engine's changes above (VR_EdictIndex_Touch).
// Checked against the walk (vr_edictindex_verify, removed 2026-10-09): 0 differences in 839,217 searches
// (PERF_DECISIONS.md 9).

#include "vr_edictindex.hpp"
#include "cmd.h"
#include "pr_comp.h"
#include "progdefs.h"
#include "progs.h"
#include "progs_private.h"
#include "server.h"
#include "console.h"
#include "host.h"
#include "Zancle/Algorithm/Sort.hpp"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/PtrDiffT.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "vr_engine_server.hpp"
#include "vr_findradius.hpp"
#include "vr_mem.hpp"
#include "vr_progs.hpp"
#include "vr_cvars.hpp"

#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Container/AnkerlUnorderedDense.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/String/String.hpp"
#include "Zancle/String/StringView.hpp"
#include "vr_api_progs.h"
#include "mathlib.h"
#include "common.h"


using namespace qvr;

namespace
{

constexpr int numBits = 24; // a flag field's bits indexed (findflags() asking for any other walks)

struct WatchedFloat
{
    const char* name{};
    int         mask{}; // the bits indexed: those only QuakeC writes
    // Indexed as one bit, "not 0" (the engine's own loops: nextNonzero), instead of its bits; findflags() on it walks.
    bool nonzero{false};
    // A string or function field (nonzero only): "not 0" is its int's (read as a float, a small one is a denormal that
    // a flush-to-zero CPU reads as 0).
    bool text{false};
};

// The float fields findflags() steps through by the index. .flags: not the bits the engine sets in C (sv_phys.c,
// sv_move.c, sv_user.c, host_cmd.c's god and notarget, Quake VR's ground flag).
constexpr int engineFlagBits = FL_GODMODE | FL_NOTARGET | FL_ONGROUND | FL_PARTIALGROUND | FL_WATERJUMP | FL_JUMPRELEASED;
constexpr int          allBits         = (1 << numBits) - 1;
constexpr WatchedFloat watchedFloats[] = {
    {"flags", allBits & ~engineFlagBits}, // FL_MONSTER, FL_CLIENT, FL_ITEM loops (liquids, wounds, stealth, shock)
    {"wt_state", allBits},                // the stealth AI's look about: lit wall torches
    {"stl_notice", allBits},              // ... and the bodies it can notice
    {"vr_letgo_fall", allBits},           // VR_Throw_SelfFrame
    {"vr_throw_self", allBits},           // ...
    {"MG_registered", allBits},           // MG_WorldFrame
    {"vr_flameprop", allBits},            // the live flames: VR_Burn_MapFrame, VR_Burn_MapBodiesFrame, the wall torches
    {"vr_hosecut", 1, true},              // AD's cut hoses' pieces (vr_adtank.cpp setupStubs)
    {"vr_skewer_grip", 1, true},          // the gibs a hand holds on a blade (vr_view_hands.cpp skewerGripped)
    {"vr_gib", allBits},     // the loose gibs and heads: deathmatch's cap (vr_dmloose.qc), a shot past a held one
    {"vr_ar_type", 1, true}, // the armour sent to the clients (vr_agarmor.cpp serverFrame; questopt5-3)
    {"vr_pp_type", 1, true}, // ... the player's plates' too
    {"modelindex", 1, true}, // the edicts with a model: the entity send, Box3D's sync (questopt5-4)
    // The server frame end's loops that tell the clients what changed (questopt5-17: each walked every edict a tick,
    // a far field of each, a cache miss in AD's 17 KB edicts): the weapon records (vr_server.cpp, vr_attach.cpp),
    // the arena's marked foes (vr_arenaxray.cpp), the armed humanoids' looks and their packs (vr_humlook.cpp).
    {"wi_uid", 1, true},
    {"vr_xray", 1, true},
    {"vr_hum_look", 1, true},
    {"vr_wp_state", 1, true},
    {"vr_stick_kind", 1, true},   // the thrown blades stuck in things (vr_axestick.cpp serverFrame; setStickKind)
    {"vr_rigseq", 1, true, true}, // the Rig Studio sequences QuakeC asks for (a string; vr_rigseq.cpp serverFrame)
    {"vr_climb_ladder", 1, true}, // the ladders' volumes: every handhold search asks for them (vr_climb.cpp)
    {"handtouch", 1, true, true}, // what a hand's touch does something to: each flatscreen player's button search
    {"effects", EF_MUZZLEFLASH}, // the flashes, a tick long: SV_CleanupEnts (the engine's own stores report themselves)
    {"vr_rigid", 1, true},       // the rigid props: Box3D's hulls made ahead (prebuildPropHulls; the engine's as well)
};
constexpr int maxFloats = static_cast<int>(sizeof(watchedFloats) / sizeof(watchedFloats[0]));
using Mask              = za::U32; // a pending mask: bit 0 for .classname, 2 << i for watchedFloats[i], physMask
static_assert(maxFloats <= 30, "a pending mask has bit 0 for .classname, 2 << i for watchedFloats[i], bit 31 physMask");
static_assert(2 + maxFloats < 0x40, "fieldwatch's values: 2 + i for watchedFloats[i], below watchPhys");
// fieldwatch's value for .movetype, .nextthink and .nextthink2 (questopt5-4): a store wakes the edict for SV_Physics's
// loop (physActive), which visits only the awake ones and puts back to sleep those its visit left with nothing to do.
constexpr unsigned char watchPhys      = 0x40;
constexpr Mask          physMask       = 0x80000000u;
constexpr int           classField     = static_cast<int>(offsetof(entvars_t, classname) / 4);
constexpr unsigned char watchClassname = 1; // fieldwatch's value for .classname; 2 + i for watchedFloats[i]
// fieldwatch's value for .origin, .mins, .maxs (each component) and .solid: not indexed here, but a store marks the
// edict for findradius (vr_findradius.cpp: tested by itself until it is linked again). Its Recorded mask is 0.
constexpr unsigned char watchGeometry = 0x80;
constexpr int           geometryFields[] =
    {static_cast<int>(offsetof(entvars_t, origin) / 4),
     static_cast<int>(offsetof(entvars_t, origin) / 4) + 1,
     static_cast<int>(offsetof(entvars_t, origin) / 4) + 2,
     static_cast<int>(offsetof(entvars_t, mins) / 4),
     static_cast<int>(offsetof(entvars_t, mins) / 4) + 1,
     static_cast<int>(offsetof(entvars_t, mins) / 4) + 2,
     static_cast<int>(offsetof(entvars_t, maxs) / 4),
     static_cast<int>(offsetof(entvars_t, maxs) / 4) + 1,
     static_cast<int>(offsetof(entvars_t, maxs) / 4) + 2,
     static_cast<int>(offsetof(entvars_t, solid) / 4)};
// fieldwatch's value for .velocity (each component; questopt5-19): not indexed here, but a store lists the edict as a
// possible mover for findradiusmoving (vr_findradius.cpp MayMove), as a store of .flags or a think field (watchPhys)
// does if it is one. Its Recorded mask is 0.
constexpr unsigned char watchVelocity    = 0xC0;
constexpr int           velocityFields[] = {static_cast<int>(offsetof(entvars_t, velocity) / 4),
                                            static_cast<int>(offsetof(entvars_t, velocity) / 4) + 1,
                                            static_cast<int>(offsetof(entvars_t, velocity) / 4) + 2};
constexpr int           flagsField       = static_cast<int>(offsetof(entvars_t, flags) / 4);
constexpr int           effectsField     = static_cast<int>(offsetof(entvars_t, effects) / 4);
constexpr Mask          allFields        = 0xffffffffu; // an edict's pending mask: every watched field

// A classname's text looked up without making a za::String of it (a transparent hash).
struct TextHash
{
    using is_transparent = void;
    [[nodiscard]] za::SizeT operator()(za::StringView s) const
    {
        return ankerl::unordered_dense::hash<za::StringView>{}(s);
    }
};
struct TextEqual
{
    using is_transparent = void;
    [[nodiscard]] bool operator()(za::StringView a, za::StringView b) const
    {
        return a == b;
    }
};

struct PhysWake
{
    float time; // its .nextthink or .nextthink2 when it went to sleep
    int   e;
};

// The index (the server's edicts; the main thread). Released at a map change (rebuilt at the next query).
struct EdictIndex
{
    bool                valid{false};
    int                 words{0}; // a bitset's 64-bit words (max_edicts)
    int                 maxEdicts{0};
    za::Vector<za::U64> floatBits;    // [numFloats][numBits][words]: the edicts with that bit set (in use)
    za::Vector<int>     floatValue;   // [numFloats][maxEdicts]: the masked bits each edict is listed under
    za::Vector<za::U64> classBits;    // [buckets][words]: the edicts in use whose classname is that text (stable)
    za::Vector<int>     classBucket;  // [maxEdicts]: the bucket each edict is listed under, -1 none
    za::Vector<za::U64> volatileBits; // [words]: edicts in use whose classname's text is read at the query
    ankerl::unordered_dense::map<za::String, int, TextHash, TextEqual> bucketOfText;
    ankerl::unordered_dense::map<int, int>                             bucketOfString; // a stable string_t's bucket
    za::Vector<Mask> pendingMask; // [maxEdicts]: the fields to read again (0: not pending)
    za::Vector<int>  pending;     // the edicts with a pending mask, in order of their first change
    // [words]: the edicts SV_Physics's loop visits (questopt5-4): every edict in use at a rebuild, any whose .movetype,
    // .nextthink or .nextthink2 was stored or that the engine changed (VR_EdictIndex_Touch) since, and one a think's
    // frame macro set to think (VR_EdictIndex_Thinks); cleared by a visit that leaves it free, or MOVETYPE_NONE with no
    // think set (physicsVisited): such an edict's visit does nothing until one of those changes.
    za::Vector<za::U64> physActive;
    // SV_Physics's timed sleep (questopt5-5): a MOVETYPE_NONE edict whose think is set but not due sleeps until a frame
    // where it can be (physTimedSleep). wakeAt [maxEdicts]: the time it sleeps until (0: not a timed sleep); wakes: a
    // min-heap of (time, edict) entries, stale ones (wakeAt changed since) skipped as they come out.
    za::Vector<float>    wakeAt;
    za::Vector<PhysWake> wakes;
    auto                 members()
    {
        return mem::list(valid,
                         words,
                         maxEdicts,
                         floatBits,
                         floatValue,
                         classBits,
                         classBucket,
                         volatileBits,
                         bucketOfText,
                         bucketOfString,
                         pendingMask,
                         pending,
                         physActive,
                         wakeAt,
                         wakes);
    }
};
mem::Cache<EdictIndex> edictIndex{"edict index", mem::MapChange};

// What the interpreter and the string table feed (the server VM; the main thread). Not released at a map change:
// sv.qcvm.fieldwatch points into fieldwatch until the progs are cleared (PR_ClearProgs) or loaded again.
struct Recorded
{
    int           ofs;     // OP_ADDRESS's result: the field's byte offset from the edicts' start
    Mask          mask;    // the watched field's bit in a pending mask
    unsigned char watched; // its fieldwatch value
};
struct Watch
{
    za::Vector<unsigned char> fieldwatch;   // [entityfields] 0, watchClassname or 2 + i
    za::Vector<unsigned char> stableSlot;   // [known strings] the slot's text is never changed (PR_AllocString)
    za::Vector<Recorded>      recorded;     // OP_ADDRESS of a watched field whose STOREP hasn't come
    int                       numFloats{0}; // watchedFloats the progs have (as floats)
    int                       floatField[maxFloats]{}; // [numFloats] the field's offset
    int                       floatMask[maxFloats]{};  // [numFloats] its bits indexed
    bool          floatNonzero[maxFloats]{};           // [numFloats] indexed as "not 0" (bit 0; WatchedFloat::nonzero)
    bool          floatText[maxFloats]{}; // [numFloats] a string field: its string_t not 0 (WatchedFloat::text)
    int           nextthink2{-1};         // .nextthink2's offset (-1: the progs have none)
    unsigned char flagsWatch{0};          // .flags' fieldwatch value (0: not watched)
    za::I64       queries{0}, rebuilds{0}, touches{0};
    za::I64 physFrames{0}, physVisits{0}, physWalked{0}; // SV_Physics's loops through physActive, edicts visited, walks
    za::I64 timedSleeps{0}, timedWakes{0};               // ... its timed sleeps begun and ended by their time
};
Watch watch;

// The pending mask VR_EdictIndex_Address records for a field's fieldwatch value (0: findradius's geometry).
[[nodiscard]] Mask maskOfWatched(int watched)
{
    if (watched == watchGeometry || watched == watchVelocity)
    {
        return 0;
    }
    if (watched == watchPhys)
    {
        return physMask;
    }
    return static_cast<Mask>(watched == watchClassname ? watchClassname : 2u << (watched - 2));
}

[[nodiscard]] edict_t* edictAt(int e)
{
    return reinterpret_cast<edict_t*>(
        reinterpret_cast<byte*>(sv.qcvm.edicts) + static_cast<za::SizeT>(e) * sv.qcvm.edict_size);
}

[[nodiscard]] float fieldFloat(const edict_t* ed, int field)
{
    return reinterpret_cast<const float*>(&ed->v)[field];
}

[[nodiscard]] int fieldInt(const edict_t* ed, int field)
{
    return reinterpret_cast<const int*>(&ed->v)[field];
}

// The first set bit in [from, end), or end.
[[nodiscard]] int nextBit(const za::U64* bits, int from, int end)
{
    if (from >= end)
    {
        return end;
    }
    int       w        = from >> 6;
    za::U64   word     = bits[w] & (~za::U64{0} << (from & 63));
    const int lastWord = (end - 1) >> 6;
    while (true)
    {
        if (word)
        {
            const int i = (w << 6) + __builtin_ctzll(word);
            return i < end ? i : end;
        }
        if (++w > lastWord)
        {
            return end;
        }
        word = bits[w];
    }
}

void setBit(za::U64* bits, int e, bool on)
{
    const za::U64 m = za::U64{1} << (e & 63);
    bits[e >> 6]    = on ? (bits[e >> 6] | m) : (bits[e >> 6] & ~m);
}

// A string_t whose text never changes: the progs' own strings, or a known string made once (PR_AllocString).
[[nodiscard]] bool stableString(int s)
{
    if (s >= 0)
    {
        return s < sv.qcvm.stringssize;
    }
    const int slot = -1 - s;
    return slot < QCVM_PRIVATE(&sv.qcvm)->numknownstrings && slot < static_cast<int>(watch.stableSlot.size()) &&
           watch.stableSlot[slot] != 0;
}

[[nodiscard]] int bucketForText(EdictIndex& ix, za::StringView text)
{
    const auto it = ix.bucketOfText.find(text);
    if (it != ix.bucketOfText.end())
    {
        return it->second;
    }
    const int b = static_cast<int>(ix.bucketOfText.size());
    ix.bucketOfText.emplace(za::String{text}, b);
    ix.classBits.resize(ix.classBits.size() + static_cast<za::SizeT>(ix.words), 0);
    return b;
}

void readClassname(EdictIndex& ix, int e, const edict_t* ed)
{
    int  bucket     = -1;
    bool isVolatile = false;
    if (!ed->free)
    {
        const int s = fieldInt(ed, classField);
        if (stableString(s))
        {
            const auto it = ix.bucketOfString.find(s);
            if (it != ix.bucketOfString.end())
            {
                bucket = it->second;
            }
            else
            {
                bucket = bucketForText(ix, za::StringView{PR_GetString(s)});
                ix.bucketOfString.emplace(s, bucket);
            }
        }
        else
        {
            isVolatile = true;
        }
    }
    const int old = ix.classBucket[e];
    if (old != bucket)
    {
        if (old >= 0)
        {
            setBit(ix.classBits.data() + static_cast<za::SizeT>(old) * ix.words, e, false);
        }
        if (bucket >= 0)
        {
            setBit(ix.classBits.data() + static_cast<za::SizeT>(bucket) * ix.words, e, true);
        }
        ix.classBucket[e] = bucket;
    }
    setBit(ix.volatileBits.data(), e, isVolatile);
}

void readFloat(EdictIndex& ix, int i, int e, const edict_t* ed)
{
    int now;
    if (watch.floatText[i])
    {
        now = !ed->free && fieldInt(ed, watch.floatField[i]) != 0 ? 1 : 0;
    }
    else
    {
        const float value = ed->free ? 0.f : fieldFloat(ed, watch.floatField[i]);
        now = watch.floatNonzero[i] ? (value != 0.f ? 1 : 0) : (static_cast<int>(value) & watch.floatMask[i]);
    }
    int& listed  = ix.floatValue[static_cast<za::SizeT>(i) * ix.maxEdicts + e];
    int  changed = listed ^ now;
    while (changed)
    {
        const int bit = __builtin_ctz(static_cast<unsigned>(changed));
        changed &= changed - 1;
        setBit(ix.floatBits.data() + (static_cast<za::SizeT>(i) * numBits + bit) * ix.words, e, (now >> bit) & 1);
    }
    listed = now;
}

void readEdict(EdictIndex& ix, int e, Mask mask)
{
    const edict_t* ed = edictAt(e);
    if (mask & watchClassname)
    {
        readClassname(ix, e, ed);
    }
    if ((mask & physMask) && !ed->free)
    {
        setBit(ix.physActive.data(), e, true);      // (awake: its next visit decides)
        ix.wakeAt[static_cast<za::SizeT>(e)] = 0.f; // (a timed sleep's heap entry stale)
    }
    for (int i = 0; i < watch.numFloats; i++)
    {
        if (mask & (2u << i))
        {
            readFloat(ix, i, e, ed);
        }
    }
}

// Everything read again from the edicts (the first query after a reset).
void rebuild(EdictIndex& ix)
{
    watch.rebuilds++;
    ix.maxEdicts = sv.qcvm.max_edicts;
    ix.words     = (ix.maxEdicts + 63) / 64;
    ix.floatBits.assign(static_cast<za::SizeT>(watch.numFloats) * numBits * ix.words, 0);
    ix.floatValue.assign(static_cast<za::SizeT>(watch.numFloats) * ix.maxEdicts, 0);
    ix.bucketOfText.clear();
    ix.bucketOfString.clear();
    ix.classBits.clear();
    ix.classBucket.assign(static_cast<za::SizeT>(ix.maxEdicts), -1);
    ix.volatileBits.assign(static_cast<za::SizeT>(ix.words), 0);
    ix.pendingMask.assign(static_cast<za::SizeT>(ix.maxEdicts), 0);
    ix.pending.clear();
    ix.physActive.assign(static_cast<za::SizeT>(ix.words), 0);
    ix.wakeAt.assign(static_cast<za::SizeT>(ix.maxEdicts), 0.f);
    ix.wakes.clear();
    ix.wakes.reserve(static_cast<za::SizeT>(ix.maxEdicts) * 2); // (compacted before it grows past: physSleepUntil)
    for (int e = 1; e < sv.qcvm.num_edicts; e++)
    {
        readEdict(ix, e, allFields);
    }
    ix.valid = true;
}

void flushPending(EdictIndex& ix)
{
    for (const int e : ix.pending)
    {
        readEdict(ix, e, ix.pendingMask[e]);
        ix.pendingMask[e] = 0;
    }
    ix.pending.clear();
}

// The index, up to date, for a query on the server VM; nullptr when there is none (the caller walks).
[[nodiscard]] EdictIndex* ready()
{
    EdictIndex& ix = edictIndex;
    if (qcvm != &sv.qcvm || !sv.qcvm.edicts || watch.fieldwatch.empty())
    {
        ix.valid = false; // (changes aren't followed: it starts afresh)
        return nullptr;
    }
    watch.queries++;
    if (!ix.valid || ix.maxEdicts != sv.qcvm.max_edicts)
    {
        rebuild(ix);
    }
    else
    {
        flushPending(ix);
    }
    return &ix;
}

void markPending(int e, Mask mask)
{
    EdictIndex& ix = edictIndex;
    if (!ix.valid || e <= 0 || e >= ix.maxEdicts)
    {
        return; // (not built: it will be read whole)
    }
    watch.touches++;
    if (!ix.pendingMask[e])
    {
        ix.pending.pushBack(e);
    }
    ix.pendingMask[e] |= mask;
}

[[nodiscard]] int edictOfOffset(int ofs)
{
    return PR_EdictOfOffset(&sv.qcvm, ofs);
}

// A recorded store done (or its call over): the index reads the edict again, or (mask 0, watchGeometry) findradius
// tests it by itself until it is linked again; a store of .velocity, .flags or a think field lists it for
// findradiusmoving (watchVelocity: always; the others if it is a mover).
void markStored(int e, Mask mask, unsigned char watched)
{
    if (watched == watchVelocity)
    {
        findradius::moverStored(e, true);
        return;
    }
    if (watched == watchPhys || (watched == watch.flagsWatch && watched != 0))
    {
        findradius::moverStored(e, false);
    }
    if (mask == 0)
    {
        findradius::markDirty(e);
        return;
    }
    markPending(e, mask);
}

} // namespace

void VR_EdictIndex_ProgsLoaded()
{
    // fieldwatch for the server's progs (the qcvm current: PR_LoadProgs's).
    watch.fieldwatch.assign(static_cast<za::SizeT>(qcvm->progs->entityfields), 0);
    watch.recorded.clear();
    watch.fieldwatch[classField] = watchClassname;
    for (const int f : geometryFields)
    {
        watch.fieldwatch[f] = watchGeometry;
    }
    for (const int f : velocityFields)
    {
        watch.fieldwatch[f] = watchVelocity;
    }
    watch.fieldwatch[offsetof(entvars_t, movetype) / 4]  = watchPhys;
    watch.fieldwatch[offsetof(entvars_t, nextthink) / 4] = watchPhys;
    watch.nextthink2                                     = ED_FindFieldOffset("nextthink2");
    if (watch.nextthink2 >= 0 && watch.nextthink2 < qcvm->progs->entityfields && watch.fieldwatch[watch.nextthink2] == 0)
    {
        watch.fieldwatch[watch.nextthink2] = watchPhys;
    }
    else
    {
        watch.nextthink2 = -1;
    }
    int n = 0;
    for (const WatchedFloat& w : watchedFloats)
    {
        // (a field the progs lack, or of another type, isn't watched; its findflags() walks)
        const int ofs = ED_FindFieldOffset(w.name);
        if (ofs < 0 || ofs >= qcvm->progs->entityfields || watch.fieldwatch[ofs] != 0)
        {
            continue;
        }
        const ddef_t* def = nullptr;
        for (int i = 0; i < qcvm->progs->numfielddefs; i++)
        {
            if (qcvm->fielddefs[i].ofs == ofs && !ZA_STRCMP(PR_GetString(qcvm->fielddefs[i].s_name), w.name))
            {
                def = &qcvm->fielddefs[i];
                break;
            }
        }
        const int type = def ? def->type & ~DEF_SAVEGLOBAL : ev_void;
        if (w.text ? type != ev_string && type != ev_function : type != ev_float)
        {
            continue;
        }
        watch.fieldwatch[ofs] = static_cast<unsigned char>(2 + n);
        watch.floatField[n]   = ofs;
        watch.floatMask[n]    = w.mask;
        watch.floatNonzero[n] = w.nonzero;
        watch.floatText[n]    = w.text;
        n++;
    }
    watch.numFloats    = n;
    watch.flagsWatch   = watch.fieldwatch[flagsField] >= 2 && watch.fieldwatch[flagsField] < 2 + n
                             ? watch.fieldwatch[flagsField]
                             : 0;
    qcvm->fieldwatch   = watch.fieldwatch.data();
    qcvm->fieldwatch_n = static_cast<int>(watch.fieldwatch.size());
    qcvm->watchpending = 0;
    edictIndex.valid   = false;
}

extern "C" void VR_EdictIndex_Reset()
{
    edictIndex.valid = false;
}

extern "C" void VR_EdictIndex_Touch(edict_t* ed)
{
    VR_FindRadius_Dirty(ed); // (freed, taken, cleared, parsed: any field may have changed)
    if (!edictIndex.valid || !sv.qcvm.edicts)
    {
        return;
    }
    const byte* p    = reinterpret_cast<const byte*>(ed);
    const byte* base = reinterpret_cast<const byte*>(sv.qcvm.edicts);
    if (p < base || p >= base + static_cast<za::SizeT>(sv.qcvm.max_edicts) * sv.qcvm.edict_size)
    {
        return; // (the client VM's)
    }
    markPending(edictOfOffset(static_cast<int>(p - base)), allFields);
}

extern "C" void VR_EdictIndex_StringSlot(int slot, int stable)
{
    if (slot < 0)
    {
        return;
    }
    if (slot >= static_cast<int>(watch.stableSlot.size()))
    {
        if (!stable)
        {
            return;
        }
        watch.stableSlot.resize(static_cast<za::SizeT>(slot) + 256, 0);
    }
    if (watch.stableSlot[slot] && !stable)
    {
        edictIndex.valid = false; // (a string made once given back: its edicts' text may change; never seen)
    }
    watch.stableSlot[slot] = static_cast<unsigned char>(stable ? 1 : 0);
}

extern "C" void VR_EdictIndex_Address(int ofs, int watched)
{
    watch.recorded.pushBack(Recorded{ofs, maskOfWatched(watched), static_cast<unsigned char>(watched)});
    sv.qcvm.watchpending = static_cast<int>(watch.recorded.size());
}

extern "C" void VR_EdictIndex_Stored(int ofs)
{
    for (za::SizeT i = watch.recorded.size(); i-- > 0;)
    {
        if (watch.recorded[i].ofs == ofs)
        {
            markStored(edictOfOffset(ofs), watch.recorded[i].mask, watch.recorded[i].watched);
            watch.recorded.erase(watch.recorded.begin() + static_cast<za::PtrDiffT>(i));
            break;
        }
    }
    sv.qcvm.watchpending = static_cast<int>(watch.recorded.size());
}

extern "C" void VR_EdictIndex_TopLevelDone()
{
    for (const Recorded& r : watch.recorded)
    {
        markStored(edictOfOffset(r.ofs), r.mask, r.watched);
    }
    watch.recorded.clear();
    sv.qcvm.watchpending = 0;
}

extern "C" int VR_EdictIndex_Find(int start, int field, const char* s)
{
    if (field != classField)
    {
        return -1;
    }
    EdictIndex* ix = ready();
    if (!ix)
    {
        return -1;
    }
    const int      end    = sv.qcvm.num_edicts;
    const auto     it     = ix->bucketOfText.find(za::StringView{s});
    const za::U64* bucket = it != ix->bucketOfText.end()
                                ? ix->classBits.data() + static_cast<za::SizeT>(it->second) * ix->words
                                : nullptr;
    int            found  = 0;
    for (int e = start + 1; e < end;)
    {
        const int b = bucket ? nextBit(bucket, e, end) : end;
        const int v = nextBit(ix->volatileBits.data(), e, b);
        if (v < b)
        {
            // (a volatile classname: find()'s own test)
            const char* t = PR_GetString(fieldInt(edictAt(v), field));
            if (t && !ZA_STRCMP(t, s))
            {
                found = v;
                break;
            }
            e = v + 1;
            continue;
        }
        found = b < end ? b : 0;
        break;
    }
    return found;
}

extern "C" int VR_EdictIndex_FindFlags(int start, int field, int flags)
{
    if (field < 0 || field >= static_cast<int>(watch.fieldwatch.size()) || watch.fieldwatch[field] < 2 || flags <= 0)
    {
        return -1;
    }
    EdictIndex* ix = ready();
    if (!ix)
    {
        return -1;
    }
    const int i = watch.fieldwatch[field] - 2;
    if (i >= watch.numFloats || watch.floatNonzero[i] || (flags & ~watch.floatMask[i]))
    {
        return -1; // (an engine-written bit, or a field indexed as "not 0": walked)
    }
    const int end  = sv.qcvm.num_edicts;
    int       best = end;
    for (int bits = flags; bits; bits &= bits - 1)
    {
        const int bit = __builtin_ctz(static_cast<unsigned>(bits));
        best = nextBit(ix->floatBits.data() + (static_cast<za::SizeT>(i) * numBits + bit) * ix->words, start + 1, best);
    }
    return best < end ? best : 0;
}

namespace
{
// seat-shared: the server's (vr_edictindex_physcheck: SV_Physics's sleeping edicts checked every frame)
bool    physCheck{false};
za::I64 physCheckWrong{0}; // seat-shared: the server's

// Whether a visit of `ed` by SV_Physics's loop would do nothing, as long as none of the watched fields changes: free,
// or MOVETYPE_NONE with no think set (SV_Physics_None: SV_RunThink with neither .nextthink nor .nextthink2 above 0) and
// sendinterval clear (what the visit leaves it).
[[nodiscard]] bool physIdle(const edict_t* ed)
{
    if (ed->free)
    {
        return true;
    }
    return static_cast<int>(ed->v.movetype) == MOVETYPE_NONE && ed->v.nextthink <= 0.f &&
           (watch.nextthink2 < 0 || fieldFloat(ed, watch.nextthink2) <= 0.f) && !ed->sendinterval;
}

// SV_Physics's interval to the next think sent (the loop's johnfitz part) for a think set at `nextthink` whose last ran
// at `oldthinktime`: whether it would be sent if the frame changed.
[[nodiscard]] bool intervalSent(float nextthink, float oldthinktime)
{
    const int j = Q_rint((nextthink - oldthinktime) * 255);
    return j >= 0 && j < 256 && j != 25 && j != 26;
}

// The time a MOVETYPE_NONE edict's visits do nothing until (questopt5-5), 0 if they may do something now: its think set
// (.nextthink or .nextthink2 above 0) but neither due before that (SV_RunThink: due when not past time + the frame),
// and what the visits leave in sendinterval the same until then: clear, and clear whatever its .frame becomes (no
// interval to send, or .nextthink not set). Not a monster while Freeze Monsters is on (it delays a frozen one's think
// at each visit: VR_MonsterFrozen; VR_EdictIndex_PhysicsWake wakes every sleeper when it is turned on).
[[nodiscard]] float physTimedSleep(const edict_t* ed)
{
    if (ed->free || static_cast<int>(ed->v.movetype) != MOVETYPE_NONE || ed->sendinterval ||
        (qvr::vr_freeze_monsters.value != 0.f && (static_cast<int>(ed->v.flags) & FL_MONSTER)))
    {
        return 0.f;
    }
    const float t1 = ed->v.nextthink;
    const float t2 = watch.nextthink2 < 0 ? 0.f : fieldFloat(ed, watch.nextthink2);
    if (t1 > 0.f && intervalSent(t1, ed->oldthinktime))
    {
        return 0.f;
    }
    const float t = t1 > 0.f && t2 > 0.f ? za::min(t1, t2) : (t1 > 0.f ? t1 : t2);
    // (not worth it under two frames)
    return static_cast<double>(t) > sv.qcvm.time + 2.0 * host_frametime ? t : 0.f;
}

// The wakes' min-heap.
void wakePush(za::Vector<PhysWake>& h, PhysWake w)
{
    h.pushBack(w);
    za::SizeT i = h.size() - 1;
    while (i > 0)
    {
        const za::SizeT parent = (i - 1) / 2;
        if (!(h[i].time < h[parent].time))
        {
            break;
        }
        const PhysWake tmp = h[i];
        h[i]               = h[parent];
        h[parent]          = tmp;
        i                  = parent;
    }
}

void wakePop(za::Vector<PhysWake>& h)
{
    h[0] = h.back();
    h.popBack();
    const za::SizeT n = h.size();
    za::SizeT       i = 0;
    while (true)
    {
        const za::SizeT l = 2 * i + 1;
        const za::SizeT r = l + 1;
        za::SizeT       m = i;
        if (l < n && h[l].time < h[m].time)
        {
            m = l;
        }
        if (r < n && h[r].time < h[m].time)
        {
            m = r;
        }
        if (m == i)
        {
            break;
        }
        const PhysWake tmp = h[i];
        h[i]               = h[m];
        h[m]               = tmp;
        i                  = m;
    }
}

// The heap rebuilt from wakeAt when stale entries filled it (an edict woken by a store and put to sleep again leaves
// its old entry behind until its time).
void wakeCompact(EdictIndex& ix)
{
    ix.wakes.clear();
    for (int e = 1; e < ix.maxEdicts; e++)
    {
        if (ix.wakeAt[static_cast<za::SizeT>(e)] > 0.f)
        {
            wakePush(ix.wakes, PhysWake{ix.wakeAt[static_cast<za::SizeT>(e)], e});
        }
    }
}
} // namespace

extern "C" int VR_EdictIndex_NextPhysics(int from, int end)
{
    EdictIndex* ix = ready();
    if (!ix)
    {
        watch.physWalked++;
        return -1;
    }
    watch.physFrames += from == svs.maxclients + 1 ? 1 : 0; // (a loop's first call)
    const int e = nextBit(ix->physActive.data(), from, za::min(end, ix->maxEdicts));
    if (e < end)
    {
        watch.physVisits++;
        return e;
    }
    return end;
}

extern "C" void VR_EdictIndex_PhysicsVisited(int e)
{
    EdictIndex& ix = edictIndex;
    if (!ix.valid || e <= 0 || e >= ix.maxEdicts)
    {
        return;
    }
    const edict_t* ed    = edictAt(e);
    float          until = 0.f;
    if (!physIdle(ed))
    {
        until = (static_cast<int>(sv_perf_off.value) & 256) ? 0.f : physTimedSleep(ed);
        if (until <= 0.f)
        {
            return;
        }
        if (ix.wakes.size() + 1 >= static_cast<za::SizeT>(ix.maxEdicts) * 2)
        {
            wakeCompact(ix);
        }
        wakePush(ix.wakes, PhysWake{until, e});
        watch.timedSleeps++;
    }
    ix.wakeAt[static_cast<za::SizeT>(e)] = until;
    setBit(ix.physActive.data(), e, false);
    // (its stores so far were read just now: only a later one wakes it)
    ix.pendingMask[e] = static_cast<Mask>(ix.pendingMask[e] & ~physMask);
}

extern "C" void VR_EdictIndex_Thinks(edict_t* ed)
{
    EdictIndex& ix = edictIndex;
    if (!ix.valid || !sv.qcvm.edicts)
    {
        return;
    }
    const byte* p    = reinterpret_cast<const byte*>(ed);
    const byte* base = reinterpret_cast<const byte*>(sv.qcvm.edicts);
    if (p < base || p >= base + static_cast<za::SizeT>(ix.maxEdicts) * sv.qcvm.edict_size)
    {
        return; // (the client VM's)
    }
    const int e = edictOfOffset(static_cast<int>(p - base));
    setBit(ix.physActive.data(), e, true);
    ix.wakeAt[static_cast<za::SizeT>(e)] = 0.f; // (its heap entry stale)
}

extern "C" void VR_EdictIndex_PhysicsWake(void)
{
    EdictIndex* ix = ready();
    if (!ix)
    {
        return;
    }
    // Due this frame when not past time + the frame (SV_RunThink; a NONE edict never runs in the player's time); half a
    // frame sooner for floats' sake (a visit before its think is due does nothing and sleeps it again).
    // Freeze Monsters on: every sleeper woken (a monster among them must be visited each frame; none sleeps while on).
    const double until = qvr::vr_freeze_monsters.value != 0.f ? 1e30 : sv.qcvm.time + 1.5 * host_frametime;
    while (!ix->wakes.empty() && static_cast<double>(ix->wakes[0].time) <= until)
    {
        const PhysWake w = ix->wakes[0];
        wakePop(ix->wakes);
        float& at = ix->wakeAt[static_cast<za::SizeT>(w.e)];
        if (at == w.time)
        {
            at = 0.f;
            setBit(ix->physActive.data(), w.e, true);
            watch.timedWakes++;
        }
    }
}

extern "C" int VR_EdictIndex_NextModel(int from)
{
    constexpr int field = static_cast<int>(offsetof(entvars_t, modelindex) / 4);
    if (qcvm != &sv.qcvm || (static_cast<int>(sv_perf_off.value) & 128) ||
        field >= static_cast<int>(watch.fieldwatch.size()) || watch.fieldwatch[field] < 2 ||
        watch.fieldwatch[field] >= 2 + watch.numFloats)
    {
        return -1;
    }
    EdictIndex* ix = ready();
    if (!ix)
    {
        return -1;
    }
    const int i     = watch.fieldwatch[field] - 2;
    const int end   = sv.qcvm.num_edicts;
    const int found = nextBit(ix->floatBits.data() + static_cast<za::SizeT>(i) * numBits * ix->words, from + 1, end);
    return found < end ? found : 0;
}

extern "C" void VR_EdictIndex_FieldStored(edict_t* ed, int field)
{
    qvr::edictindex::fieldStored(ed, field);
}

extern "C" void VR_EdictIndex_PhysicsCheck(void)
{
    if (!physCheck || qcvm != &sv.qcvm)
    {
        return;
    }
    EdictIndex* ix = ready();
    if (!ix)
    {
        return;
    }
    for (int e = svs.maxclients + 1; e < sv.qcvm.num_edicts; e++)
    {
        const edict_t* ed    = edictAt(e);
        const bool     awake = (ix->physActive[static_cast<za::SizeT>(e) >> 6] >> (e & 63)) & 1;
        if (awake || ed->free)
        {
            continue;
        }
        // What a visit this frame would do (SV_Physics_None, after the wake: VR_EdictIndex_PhysicsWake): a think due, a
        // monster's think set while Freeze Monsters is on, or sendinterval changed.
        const double due    = sv.qcvm.time + host_frametime;
        const float  t2     = watch.nextthink2 < 0 ? 0.f : fieldFloat(ed, watch.nextthink2);
        const bool   sends  = ed->v.nextthink > sv.qcvm.time && ed->v.frame != ed->oldframe &&
                              intervalSent(ed->v.nextthink, ed->oldthinktime);
        const bool   thinks = ed->v.nextthink > 0.f || t2 > 0.f;
        if (static_cast<int>(ed->v.movetype) != MOVETYPE_NONE || (ed->v.nextthink > 0.f && ed->v.nextthink <= due) ||
            (t2 > 0.f && t2 <= due) || sends != (ed->sendinterval != 0) ||
            (thinks && qvr::vr_freeze_monsters.value != 0.f && (static_cast<int>(ed->v.flags) & FL_MONSTER)))
        {
            physCheckWrong++;
            Con_Printf("vr_edictindex_physcheck: edict %d (%s) asleep: movetype %d nextthink %.3f sendinterval %d\n",
                       e,
                       PR_GetString(ed->v.classname),
                       static_cast<int>(ed->v.movetype),
                       ed->v.nextthink,
                       ed->sendinterval ? 1 : 0);
        }
    }
}

namespace qvr::edictindex
{

namespace
{

// vr_edictindex_stats: the index's counts since the last (and resets them).
void stats_f()
{
    Con_Printf("vr_edictindex: %lld queries, %lld rebuilds, %lld edicts read again\n",
               static_cast<long long>(watch.queries),
               static_cast<long long>(watch.rebuilds),
               static_cast<long long>(watch.touches));
    watch.queries = watch.rebuilds = watch.touches = 0;
    Con_Printf(
        "vr_edictindex: SV_Physics: %lld loops through the awake edicts (%.1f visited each), %lld edicts walked; "
        "physcheck %s, %lld wrong\n",
        static_cast<long long>(watch.physFrames),
        watch.physFrames ? static_cast<double>(watch.physVisits) / static_cast<double>(watch.physFrames) : 0.0,
        static_cast<long long>(watch.physWalked),
        physCheck ? "on" : "off",
        static_cast<long long>(physCheckWrong));
    watch.physFrames = watch.physVisits = watch.physWalked = 0;
    const EdictIndex& heapOf                               = edictIndex;
    Con_Printf("vr_edictindex: timed sleeps %lld, woken by their time %lld, %d in the heap\n",
               static_cast<long long>(watch.timedSleeps),
               static_cast<long long>(watch.timedWakes),
               static_cast<int>(heapOf.wakes.size()));
    watch.timedSleeps = watch.timedWakes = 0;
    // The awake edicts now by movetype (those with a think set in brackets).
    const EdictIndex& ix = edictIndex;
    if (ix.valid && sv.active)
    {
        int byType[16]{}, thinking[16]{};
        int noneLater{0}, noneFrameDep{0}, tossRest{0}, tossRestWorld{0}, noneWhy[5]{};
        for (int e = svs.maxclients + 1; e < sv.qcvm.num_edicts; e++)
        {
            const edict_t* ed = edictAt(e);
            if (!((ix.physActive[static_cast<za::SizeT>(e) >> 6] >> (e & 63)) & 1) || ed->free)
            {
                continue;
            }
            const int m = static_cast<int>(ed->v.movetype) & 15;
            byType[m]++;
            thinking[m] += ed->v.nextthink > 0.f ? 1 : 0;
            if (m == MOVETYPE_NONE && ed->v.nextthink > 0.f)
            {
                // why it is awake: a monster, sendinterval set, an interval to send, its think within two frames
                const int why = (static_cast<int>(ed->v.flags) & FL_MONSTER)      ? 0
                                : ed->sendinterval                                ? 1
                                : intervalSent(ed->v.nextthink, ed->oldthinktime) ? 2
                                : ed->v.nextthink <= static_cast<float>(sv.qcvm.time + 2.0 * host_frametime)
                                    ? 3
                                    : 4;
                noneWhy[why]++;
                if (noneWhy[why] <= 3)
                {
                    const progs::ServerVm vm;
                    Con_Printf("vr_edictindex: awake none (%d) %d %s next in %.3f, last interval %.3f\n",
                               why,
                               e,
                               PR_GetString(ed->v.classname),
                               ed->v.nextthink - sv.qcvm.time,
                               static_cast<double>(ed->v.nextthink - ed->oldthinktime));
                }
            }
            if (m == MOVETYPE_NONE && ed->v.nextthink > static_cast<float>(sv.qcvm.time + 0.1))
            {
                noneLater++;
                const int j = Q_rint((ed->v.nextthink - ed->oldthinktime) * 255);
                noneFrameDep += (j >= 0 && j < 256 && j != 25 && j != 26) ? 1 : 0;
            }
            if ((m == MOVETYPE_TOSS || m == MOVETYPE_BOUNCE) && (static_cast<int>(ed->v.flags) & FL_ONGROUND) &&
                ed->v.nextthink <= 0.f)
            {
                tossRest++;
                tossRestWorld += ed->v.groundentity == 0 ? 1 : 0;
            }
        }
        Con_Printf(
            "vr_edictindex: awake none with a think not due in 0.1 s: %d (%d frame-dependent); toss at rest no "
            "think: %d (%d on the world)\n",
            noneLater,
            noneFrameDep,
            tossRest,
            tossRestWorld);
        Con_Printf(
            "vr_edictindex: awake none thinking: %d monsters, %d sendinterval, %d an interval to send, %d due "
            "within two frames, %d other\n",
            noneWhy[0],
            noneWhy[1],
            noneWhy[2],
            noneWhy[3],
            noneWhy[4]);
        Con_Printf("vr_edictindex: awake by movetype:");
        for (int m = 0; m < 16; m++)
        {
            if (byType[m])
            {
                Con_Printf(" %d: %d (%d)", m, byType[m], thinking[m]);
            }
        }
        Con_Printf("\n");
    }
}

// vr_edictindex_physcheck [0|1]: SV_Physics's sleeping edicts checked every frame against what a visit would do (each
// one that would do something printed); the count in vr_edictindex_stats.
void physcheck_f()
{
    physCheck      = Cmd_Argc() > 1 ? Q_atoi(Cmd_Argv(1)) != 0 : !physCheck;
    physCheckWrong = 0;
    Con_Printf("vr_edictindex_physcheck %d\n", physCheck ? 1 : 0);
}

// watchedFloats' entry the progs have for `field` (its offset), -1 none.
[[nodiscard]] int watchedFloatOf(int field)
{
    if (field < 0 || field >= static_cast<int>(watch.fieldwatch.size()) || watch.fieldwatch[field] < 2 ||
        watch.fieldwatch[field] == watchGeometry)
    {
        return -1;
    }
    const int i = watch.fieldwatch[field] - 2;
    return i < watch.numFloats ? i : -1;
}

} // namespace

void registerCommands()
{
    Cmd_AddCommand("vr_edictindex_stats", stats_f);
    Cmd_AddCommand("vr_edictindex_physcheck", physcheck_f);
}

int nextNonzero(int from, int field)
{
    const int i = watchedFloatOf(field);
    if (i >= 0 && watch.floatNonzero[i] && qcvm == &sv.qcvm)
    {
        if (EdictIndex* ix = ready())
        {
            const int end = sv.qcvm.num_edicts;
            const int found = nextBit(ix->floatBits.data() + static_cast<za::SizeT>(i) * numBits * ix->words, from + 1, end);
            return found < end ? found : 0;
        }
    }
    const bool text = i >= 0 && watch.floatText[i];
    for (int e = from + 1; e < qcvm->num_edicts; e++)
    {
        const edict_t* ed = EDICT_NUM(e);
        if (!ed->free && (text ? fieldInt(ed, field) != 0 : fieldFloat(ed, field) != 0.f))
        {
            return e;
        }
    }
    return 0;
}

int nextAwake(int from, int end)
{
    const EdictIndex* ix = ready();
    const int         e  = ix ? nextBit(ix->physActive.data(), from + 1, za::min(end, ix->maxEdicts)) : from + 1;
    return e < end ? e : 0;
}

namespace
{
// nextFlagged and nextEffect: any of `bits` in the float `field`.
[[nodiscard]] int nextWithBits(int from, int field, int bits)
{
    // (another VM current: the walk, the index left as it is)
    const int found = qcvm == &sv.qcvm ? VR_EdictIndex_FindFlags(from, field, bits) : -1;
    if (found >= 0)
    {
        return found;
    }
    for (int e = from + 1; e < qcvm->num_edicts; e++)
    {
        const edict_t* ed = EDICT_NUM(e);
        if (!ed->free && (static_cast<int>(fieldFloat(ed, field)) & bits))
        {
            return e;
        }
    }
    return 0;
}
} // namespace

int nextFlagged(int from, int bits)
{
    return nextWithBits(from, flagsField, bits);
}

int nextEffect(int from, int bits)
{
    return nextWithBits(from, effectsField, bits);
}

void setEffects(edict_t* ed, int effects)
{
    ed->v.effects = static_cast<float>(effects);
    fieldStored(ed, effectsField);
}

void flaggedOrKept(int from, int bits, const za::Vector<int>& kept, za::Vector<int>& out)
{
    out.clear();
    const int end = qcvm->num_edicts;
    za::SizeT k   = 0;
    while (k < kept.size() && kept[k] <= from)
    {
        k++;
    }
    for (int e = nextFlagged(from, bits);; e = nextFlagged(e, bits))
    {
        const int upTo = e > 0 ? e : end;
        for (; k < kept.size() && kept[k] < upTo; k++)
        {
            if (kept[k] < end)
            {
                out.pushBack(kept[k]);
            }
        }
        if (e <= 0)
        {
            break;
        }
        out.pushBack(e);
        if (k < kept.size() && kept[k] == e)
        {
            k++;
        }
    }
}

void nonzeroOrKept(int from, const int* fields, int numFields, const za::Vector<int>& kept, za::Vector<int>& out)
{
    out.clear();
    for (int k = 0; k < numFields; k++)
    {
        for (int e = fields[k] >= 0 ? nextNonzero(from, fields[k]) : 0; e > 0; e = nextNonzero(e, fields[k]))
        {
            out.pushBack(e);
        }
    }
    for (const int e : kept)
    {
        if (e > from)
        {
            out.pushBack(e);
        }
    }
    za::quickSort(out.data(), out.data() + out.size());
    za::SizeT n = 0;
    for (za::SizeT i = 0; i < out.size(); i++)
    {
        if (n == 0 || out[n - 1] != out[i])
        {
            out[n++] = out[i];
        }
    }
    out.resize(n);
}

int nextClassname(int from, const char* name)
{
    const int found = qcvm == &sv.qcvm ? VR_EdictIndex_Find(from, classField, name) : -1;
    if (found >= 0)
    {
        return found;
    }
    for (int e = from + 1; e < qcvm->num_edicts; e++)
    {
        const edict_t* ed = EDICT_NUM(e);
        const char*    t  = ed->free ? nullptr : PR_GetString(fieldInt(ed, classField));
        if (t && !ZA_STRCMP(t, name))
        {
            return e;
        }
    }
    return 0;
}

void fieldStored(edict_t* ed, int field)
{
    if (!sv.qcvm.edicts || field < 0 || field >= static_cast<int>(watch.fieldwatch.size()))
    {
        return;
    }
    const unsigned char watched = watch.fieldwatch[field];
    if (!edictIndex.valid && watched != watchGeometry && watched != watchVelocity && watched != watchPhys &&
        watched != watch.flagsWatch)
    {
        return; // (not built: it will be read whole)
    }
    const byte* p    = reinterpret_cast<const byte*>(ed);
    const byte* base = reinterpret_cast<const byte*>(sv.qcvm.edicts);
    if (watched == 0 || p < base || p >= base + static_cast<za::SizeT>(sv.qcvm.max_edicts) * sv.qcvm.edict_size)
    {
        return;
    }
    // (the mask VR_EdictIndex_Address records for that field's STOREP)
    markStored(edictOfOffset(static_cast<int>(p - base)), maskOfWatched(watched), watched);
}

} // namespace qvr::edictindex

// SV_CleanupEnts (sv_main.c): the muzzle flashes of the tick just sent, gone. Every edict was visited for it, each on
// another page: 5,300 a tick in ad_tears for a flash every ten (fightsync, 2026-12-23).
extern "C" void VR_ClearMuzzleFlashes(void)
{
    for (int e = qvr::edictindex::nextEffect(0, EF_MUZZLEFLASH); e > 0; e = qvr::edictindex::nextEffect(e, EF_MUZZLEFLASH))
    {
        edict_t* ed = EDICT_NUM(e);
        qvr::edictindex::setEffects(ed, static_cast<int>(ed->v.effects) & ~EF_MUZZLEFLASH);
    }
}
