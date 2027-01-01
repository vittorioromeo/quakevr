#include "vr_svstatus.hpp"
// vr_savefx.cpp -- the grass's burns and cuts, the moss's burns and cuts and the cobwebs' damage in saved games
// (vr_savefx.hpp; ROUND26 "savefx").

#include "vr_savefx.hpp"
#include "vr_treeboughs.hpp"
#include "vr_rubble.hpp"

#include "Zancle/Math/Floor.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/String/String.hpp"

#include <glm/vec2.hpp>
#include <glm/vec3.hpp>

#include <string.h>

#include "q_stdinc.h"
#include "client.h"
#include "cmd.h"
#include "common.h"
#include "console.h"
#include "host.h"
#include "edict.h"
#include "sys.h"

#include "vr_amb_moss.hpp"
#include "vr_amb_webs.hpp"
#include "vr_grassburn.hpp"
#include "vr_gear_net.hpp"
#include "vr_api_core.h"
#include "vr_flatplay.hpp"
#include "vr_player_controls.hpp"
#include "vr_save_fields.hpp"
#include "vr_mem.hpp"
#include "vr_testkit.hpp"

namespace qvr::savefx
{

// ---- the writer and reader --------------------------------------------------------------------------------------------

void Writer::u8(const za::U8 v)
{
    out.pushBack(v);
}

void Writer::u16(const za::U16 v)
{
    u8(static_cast<za::U8>(v & 0xffu));
    u8(static_cast<za::U8>(v >> 8));
}

void Writer::u32(const za::U32 v)
{
    u16(static_cast<za::U16>(v & 0xffffu));
    u16(static_cast<za::U16>(v >> 16));
}

void Writer::u64(const za::U64 v)
{
    u32(static_cast<za::U32>(v & 0xffffffffu));
    u32(static_cast<za::U32>(v >> 32));
}

void Writer::i32(const za::I32 v)
{
    u32(static_cast<za::U32>(v));
}

void Writer::f32(const float v)
{
    za::U32 bits = 0;
    memcpy(&bits, &v, sizeof(bits));
    u32(bits);
}

// PackBits: a header byte h, then h + 1 bytes as they are (h < 128), or one byte repeated 257 - h times (h > 128).
void Writer::packed(const za::U8* data, const za::SizeT n)
{
    za::SizeT i = 0;
    while (i < n)
    {
        za::SizeT j = i + 1;
        while (j < n && data[j] == data[i] && j - i < 128)
        {
            ++j;
        }
        if (j - i >= 3)
        {
            u8(static_cast<za::U8>(257 - (j - i)));
            u8(data[i]);
            i = j;
            continue;
        }
        const za::SizeT start = i;
        while (i < n && i - start < 128)
        {
            if (i + 2 < n && data[i] == data[i + 1] && data[i] == data[i + 2])
            {
                break; // (a run starts here)
            }
            ++i;
        }
        u8(static_cast<za::U8>(i - start - 1));
        for (za::SizeT k = start; k < i; ++k)
        {
            u8(data[k]);
        }
    }
}

za::U8 Reader::u8()
{
    if (p >= end)
    {
        ok = false;
        return 0;
    }
    return *p++;
}

za::U16 Reader::u16()
{
    const za::U16 lo = u8();
    return static_cast<za::U16>(lo | (static_cast<za::U16>(u8()) << 8));
}

za::U32 Reader::u32()
{
    const za::U32 lo = u16();
    return lo | (static_cast<za::U32>(u16()) << 16);
}

za::U64 Reader::u64()
{
    const za::U64 lo = u32();
    return lo | (static_cast<za::U64>(u32()) << 32);
}

za::I32 Reader::i32()
{
    return static_cast<za::I32>(u32());
}

float Reader::f32()
{
    const za::U32 bits = u32();
    float         v    = 0.f;
    memcpy(&v, &bits, sizeof(v));
    return v;
}

bool Reader::packed(za::U8* out, const za::SizeT n)
{
    za::SizeT i = 0;
    while (i < n && ok)
    {
        const za::U8 h = u8();
        if (h < 128)
        {
            const za::SizeT len = static_cast<za::SizeT>(h) + 1;
            if (i + len > n)
            {
                ok = false;
                break;
            }
            for (za::SizeT k = 0; k < len; ++k)
            {
                out[i++] = u8();
            }
        }
        else if (h > 128)
        {
            const za::SizeT len = 257 - static_cast<za::SizeT>(h);
            const za::U8    v   = u8();
            if (i + len > n)
            {
                ok = false;
                break;
            }
            for (za::SizeT k = 0; k < len; ++k)
            {
                out[i++] = v;
            }
        }
    }
    return ok && i == n;
}

namespace
{

constexpr za::SizeT   LINE_CHARS = 4000; // base64 characters a line (a multiple of 4)
constexpr const char* B64        = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
constexpr int         SECTIONS   = static_cast<int>(Section::Count);

[[nodiscard]] int b64Value(const char c)
{
    return c >= 'A' && c <= 'Z'   ? c - 'A'
           : c >= 'a' && c <= 'z' ? c - 'a' + 26
           : c >= '0' && c <= '9' ? c - '0' + 52
           : c == '+'             ? 62
           : c == '/'             ? 63
                                  : -1;
}

enum class Phase
{
    None,      // nothing to restore
    Staged,    // read with a save being loaded (VR_ReadSaveInfo)
    Confirmed, // the load went ahead (VR_OnLoadGame): armed at the client's next clear
    Armed,     // the loaded map's: taken by the systems (until the client's next clear)
};

struct Span
{
    za::SizeT at{0};
    za::SizeT size{0};
    bool      present{false};
    bool      taken{false};
};

struct SaveFx
{
    // the last save's lines (valid until the next fill: the save's thread writes them)
    za::String         lines;
    za::Vector<za::U8> blob;
    za::U32            savedBytes{0}; // the last save's lines, characters
    za::U32            savedRaw{0};   // its blob
    double             saveMs{0.0};
    za::U32            saves{0};
    bool               suppressNext{false}; // (vr_savefx_test: the next save without its lines, as an older build's)
    // the save being loaded
    Phase              phase{Phase::None};
    bool               gearPending{};
    bool               controlsPending{};
    za::Vector<za::U8> staged;
    Span               spans[SECTIONS];
    char               map[64]{};
    float              saveTime{0.f};
    float              shift{0.f};
    double             readMs{0.0};
    double             applyMs{0.0};
    za::U32            loads{0};
    za::U32            reads{0}; // saves read for a load (with the lines or without)
};
// seat-shared: one game's save (the world's marks are shared by the seats).
SaveFx fx;

void section(za::Vector<za::U8>& blob, const Section s, za::Vector<za::U8>& bytes)
{
    bool any = false;
    for (const za::U8 b : bytes)
    {
        any = any || b != 0;
    }
    if (!any)
    {
        return; // (only zero counts: nothing to keep)
    }
    Writer w{blob};
    w.u8(static_cast<za::U8>(s));
    w.u32(static_cast<za::U32>(bytes.size()));
    for (const za::U8 b : bytes)
    {
        blob.pushBack(b);
    }
}

void buildLines()
{
    fx.lines.clear();
    fx.blob.clear();
    za::Vector<za::U8> bytes;
    {
        Writer w{bytes};
        grass::burnmap::saveFx(w);
        section(fx.blob, Section::Grass, bytes);
    }
    bytes.clear();
    {
        Writer w{bytes};
        ambmoss::saveFx(w);
        section(fx.blob, Section::Moss, bytes);
    }
    bytes.clear();
    {
        Writer w{bytes};
        ambwebs::saveFx(w);
        section(fx.blob, Section::Webs, bytes);
    }
    bytes.clear();
    {
        Writer w{bytes};
        treeboughs::saveFx(w);
        section(fx.blob, Section::Boughs, bytes);
    }
    bytes.clear();
    {
        Writer w{bytes};
        rubble::saveFx(w);
        section(fx.blob, Section::Rubble, bytes);
    }
    if (fx.blob.empty())
    {
        return;
    }
    fx.lines += va("// qvrfx 1 map %s time %.3f n %d\n", cl.mapname, cl.time, static_cast<int>(fx.blob.size()));
    za::SizeT column = 0;
    for (za::SizeT i = 0; i < fx.blob.size(); i += 3)
    {
        if (column == 0)
        {
            fx.lines += "// qvrf ";
        }
        const za::SizeT left = fx.blob.size() - i;
        const unsigned  v    = (static_cast<unsigned>(fx.blob[i]) << 16) |
                               (left > 1 ? static_cast<unsigned>(fx.blob[i + 1]) << 8 : 0u) |
                               (left > 2 ? static_cast<unsigned>(fx.blob[i + 2]) : 0u);
        fx.lines += B64[(v >> 18) & 63];
        fx.lines += B64[(v >> 12) & 63];
        fx.lines += left > 1 ? B64[(v >> 6) & 63] : '=';
        fx.lines += left > 2 ? B64[v & 63] : '=';
        column += 4;
        if (column >= LINE_CHARS || i + 3 >= fx.blob.size())
        {
            fx.lines += '\n';
            column = 0;
        }
    }
}

void drop()
{
    fx.phase           = Phase::None;
    fx.controlsPending = false;
    fx.gearPending     = false;
    fx.staged.clear();
    for (Span& s : fx.spans)
    {
        s = Span{};
    }
}

// The client's clear (a new serverinfo): a confirmed load's marks armed for its map and the grass's and webs' put back
// now (after their own clears: this reset's phase is the last); an armed one's map left: dropped. (A listen server's
// clear in the load's own SV_SpawnServer, VR_OnClearMemory, comes between the read and the load's end: staged kept.)
void onClientClear()
{
    if (fx.phase == Phase::Staged)
    {
        return;
    }
    if (fx.phase != Phase::Confirmed)
    {
        drop();
        return;
    }
    fx.phase                = Phase::Armed;
    const double t0         = Sys_DoubleTime();
    const auto   hostStatus = qvr::svstatus::local();
    fx.gearPending          = hostStatus.singlePlayer();
    fx.controlsPending      = hostStatus.singlePlayer();
    const char* at          = hostStatus.active ? hostStatus.mapName : "";
    float       shift       = 0.f;
    if (Reader r = take(Section::Grass, at, shift); r.ok && !grass::burnmap::loadFx(r, shift))
    {
        Con_Printf("savefx: the saved game's grass burns and cuts are cut short: not kept\n");
        grass::burnmap::clear();
    }
    if (Reader r = take(Section::Webs, at, shift); r.ok && !ambwebs::loadFx(r, shift))
    {
        Con_Printf("savefx: the saved game's cobweb damage is cut short: not all kept\n");
    }
    fx.applyMs = (Sys_DoubleTime() - t0) * 1000.0;
}
// seat-shared: a registration, not state.
mem::Reset clientStateReset{"savefx", mem::ResetEvent::ClientWorld, mem::ResetPhase::Settings, &onClientClear};

// ---- vr_savefx_test ---------------------------------------------------------------------------------------------------

constexpr int  TEST_SETTLE  = 90;   // frames a map needs after its signon (the moss streamed round you, the webs built)
constexpr int  TEST_GIVE_UP = 2400; // frames any one step may wait (a safety net: "timed out")
constexpr auto TEST_NAME    = "vr_savefx_test";

enum class Step
{
    Idle,
    MapIn,     // the test's map loading
    Damage,    // burn, cut, tear
    Saved,     // "save savefx_test" issued: written?
    SavedOld,  // "save savefx_old" (no lines) issued: written?
    OtherMap,  // e1m1 loading: fresh there
    Loaded,    // "load savefx_test": the same marks
    LoadedOld, // "load savefx_old": fresh
};

struct Marks
{
    za::U64 grass{0};
    bool    grassEmpty{true};
    za::U64 moss{0};
    za::U32 mossCut{0};
    za::U64 webs{0};
    int     websDamaged{0};
};

struct Test
{
    Step           step{Step::Idle};
    int            frames{0};
    int            settled{0};
    za::U32        saves{0};
    za::U32        reads{0}; // fx.reads when the step's load was issued
    char           map[64]{};
    char           mapNow[64]{};
    Marks          before;
    Marks          fresh;
    testkit::Tally tally;
    za::U32        bytes{0};
    za::U32        raw{0};
    double         saveMs{0.0};
};
// seat-shared: the one test run.
Test test;

[[nodiscard]] Marks marksNow()
{
    Marks m;
    m.grass       = grass::burnmap::hash();
    m.grassEmpty  = grass::burnmap::empty();
    m.moss        = ambmoss::savedHash();
    m.mossCut     = ambmoss::cutStrandsLive();
    m.webs        = ambwebs::damageHash();
    m.websDamaged = ambwebs::damagedCount();
    return m;
}

void check(const bool ok, const char* what)
{
    test.tally.check(ok, TEST_NAME, what);
    if (ok)
    {
        Con_Printf("%s: ok %s\n", TEST_NAME, what);
    }
}

void finish()
{
    Con_Printf(
        "%s: the save's marks %u bytes of lines (%u packed), written in %.3f ms; read %.3f ms, put back %.3f ms "
        "(the clock moved %.3f s)\n",
        TEST_NAME,
        test.bytes,
        test.raw,
        test.saveMs,
        fx.readMs,
        fx.applyMs,
        fx.shift);
    test.tally.verdict(TEST_NAME);
    test.step = Step::Idle;
}

// The map `name` in and settled (its signon done, then TEST_SETTLE frames).
[[nodiscard]] bool mapSettled(const char* name)
{
    if (cls.signon != SIGNONS || !cl.worldmodel || q_strcasecmp(cl.mapname, name) != 0)
    {
        test.settled = 0;
        return false;
    }
    return ++test.settled >= TEST_SETTLE;
}

void go(const Step s)
{
    test.step    = s;
    test.frames  = 0;
    test.settled = 0;
}

void damage()
{
    const glm::vec3 at{cl_entities[cl.viewentity].origin[0],
                       cl_entities[cl.viewentity].origin[1],
                       cl_entities[cl.viewentity].origin[2]};
    // grass: a rocket's burn at your feet, scattered blasts' circles round you, rows of cuts (heavy: the size's case)
    int blasts = grass::burnmap::blast(at, 4.f) ? 1 : 0;
    for (int dy = -1400; dy <= 1400; dy += 200)
    {
        for (int dx = -1400; dx <= 1400; dx += 200)
        {
            blasts += grass::burnmap::disc(glm::vec2{at.x + static_cast<float>(dx), at.y + static_cast<float>(dy)}, 72.f, 1.f, false)
                          ? 1
                          : 0;
        }
    }
    int cuts = 0;
    for (int gy = -60; gy <= 60; gy += 3)
    {
        for (int gx = -120; gx <= 120; ++gx)
        {
            const float x = at.x + static_cast<float>(gx) * grass::burnmap::CELL + 100.f;
            const float y = at.y + static_cast<float>(gy) * grass::burnmap::CELL + 100.f;
            cuts += grass::burnmap::cut(glm::vec2{x, y}, 3.f + static_cast<float>((gx + gy + 400) % 9)) ? 1 : 0;
        }
    }
    const int moss = ambmoss::testDamage(60, 200);
    const int webs = ambwebs::testDamage(at, 8);
    Con_Printf("%s: grass: %d blasts' circles burnt, %d cells cut; moss %d burnt or cut; %d webs damaged\n",
               TEST_NAME,
               blasts,
               cuts,
               moss,
               webs);
    test.before = marksNow();
    check(!test.before.grassEmpty, "the grass burnt and cut");
    check(test.before.mossCut > 0, va("moss strands cut (%u)", test.before.mossCut));
    check(test.before.websDamaged > 0, va("webs damaged (%d)", test.before.websDamaged));
}

void testFrame_()
{
    if (test.step == Step::Idle)
    {
        return;
    }
    if (++test.frames > TEST_GIVE_UP)
    {
        check(false, va("timed out (step %d)", static_cast<int>(test.step)));
        finish();
        return;
    }
    switch (test.step)
    {
        case Step::MapIn:
            if (mapSettled(test.map))
            {
                Cbuf_AddText("god; notarget\n"); // (no monster tears, burns or kills meanwhile; saved with the player)
                test.fresh = marksNow();         // (the map as it starts: its lava edges, nothing cut or damaged)
                damage();
                go(Step::Damage);
            }
            break;
        case Step::Damage:
            test.saves = fx.saves;
            Cbuf_AddText("save savefx_test 0\n");
            go(Step::Saved);
            break;
        case Step::Saved:
            if (fx.saves != test.saves && !Host_IsSaving())
            {
                test.bytes  = fx.savedBytes;
                test.raw    = fx.savedRaw;
                test.saveMs = fx.saveMs;
                check(test.bytes > 0, va("the save has the marks' lines (%u bytes)", test.bytes));
                test.saves      = fx.saves;
                fx.suppressNext = true;
                Cbuf_AddText("save savefx_old 0\n");
                go(Step::SavedOld);
            }
            break;
        case Step::SavedOld:
            if (fx.saves != test.saves && !Host_IsSaving())
            {
                Cbuf_AddText(va("map %s\n", Cmd_Quote(q_strcasecmp(test.map, "e1m1") ? "e1m1" : "e1m2")));
                q_strlcpy(test.mapNow, q_strcasecmp(test.map, "e1m1") ? "e1m1" : "e1m2", sizeof(test.mapNow));
                go(Step::OtherMap);
            }
            break;
        case Step::OtherMap:
            if (mapSettled(test.mapNow))
            {
                const Marks m = marksNow();
                check(m.grassEmpty && m.websDamaged == 0, "another map: nothing burnt, cut or torn there");
                test.reads = fx.reads;
                Cbuf_AddText("load savefx_test\n");
                go(Step::Loaded);
            }
            break;
        case Step::Loaded:
            if (fx.reads != test.reads && mapSettled(test.map))
            {
                const Marks m = marksNow();
                check(m.grass == test.before.grass,
                      va("loaded: the grass's burns and cuts the same (%016llx)", static_cast<unsigned long long>(m.grass)));
                check(m.moss == test.before.moss,
                      va("loaded: the moss's burns and cuts the same (%016llx)", static_cast<unsigned long long>(m.moss)));
                check(m.mossCut == test.before.mossCut,
                      va("loaded: the moss strands drawn cut (%u, %u before)", m.mossCut, test.before.mossCut));
                check(m.webs == test.before.webs && m.websDamaged == test.before.websDamaged,
                      va("loaded: the webs' damage the same (%d webs)", m.websDamaged));
                int       compared = 0;
                const int differs  = grass::burnmap::textureDiffers(compared);
                check(differs <= 0,
                      va("loaded: the grass's texture equals the store (%d of %d tiles differ)", differs, compared));
                test.reads = fx.reads;
                Cbuf_AddText("load savefx_old\n");
                go(Step::LoadedOld);
            }
            break;
        case Step::LoadedOld:
            if (fx.reads != test.reads && mapSettled(test.map))
            {
                const Marks m = marksNow();
                check(m.grass == test.fresh.grass && m.moss == test.fresh.moss && m.mossCut == 0 &&
                          m.websDamaged == test.fresh.websDamaged,
                      "a save without the lines (an older build's) loads fresh");
                finish();
            }
            break;
        default:
            break;
    }
}

// A new persistent member needs no field list. The runtime half can
// contain non-serializable resources and must survive the round trip.
void checkPlayerFields()
{
    struct Persistent
    {
        bool                 on{};
        flatplay::ProneState stance;
        int                  count{};
    };
    struct Transient
    {
        const char* label{};
    };
    static_assert(layout<Persistent>().size == 15);
    struct Pair
    {
        float x, y;
    };
    struct Swapped
    {
        float y, x;
    };
    struct Retyped
    {
        float x;
        int   y;
    };
#if QVR_SAVE_FINGERPRINTS
    static_assert(layout<Pair>().fingerprint != layout<Swapped>().fingerprint);
#endif
    static_assert(layout<Pair>().fingerprint != layout<Retyped>().fingerprint);
    player::State<Persistent, Transient> from{}, to{};
    from.on              = true;
    from.stance.proneLin = 0.5f;
    from.count           = 0x1234;
    to.label             = TEST_NAME;
    za::Vector<za::U8> bytes;
    Writer             w{bytes};
    savefx::fields(w, from.persistent());
    Reader r{bytes.data(), bytes.data() + bytes.size(), true};
    savefx::fields(r, to.persistent());
    check(r.ok && r.p == r.end && to.on && to.stance.proneLin == 0.5f && to.count == 0x1234 && to.label == TEST_NAME,
          "nested player values restored without touching transient state");
    check(bytes.size() == 15 && bytes[11] == 0x34 && bytes[12] == 0x12, "player fields use the stable unpadded layout");
    bytes[0] = 2;
    r        = {bytes.data(), bytes.data() + bytes.size(), true};
    savefx::fields(r, to.persistent());
    check(!r.ok, "invalid player boolean rejected");

    // Exercise both optional payloads even when no gear is equipped.
    lighter::LighterPersistent lighterRecord{};
    lighterRecord.trip.hand = 1;
    magholster::SavedFlight flight{};
    bytes.clear();
    w.u8(1);
    fields(w, lighterRecord);
    fields(w, flight);
    check(bytes.size() == gearNet::table[gearNet::Lighter].state.maxBytes, "snapshot budget includes a trip and a flight");
}

QVR_DEBUG_CMD void test_f()
{
    test = Test{};
    checkPlayerFields();
    const char* map = Cmd_Argc() > 1 ? Cmd_Argv(1) : "e1m3";
    q_strlcpy(test.map, map, sizeof(test.map));
    Con_Printf("%s: %s: burn, cut and tear; save; %s; load: the same; an older build's save: fresh\n",
               TEST_NAME,
               test.map,
               q_strcasecmp(test.map, "e1m1") ? "e1m1" : "e1m2");
    Cbuf_AddText(va("map %s\n", Cmd_Quote(test.map)));
    go(Step::MapIn);
}

QVR_DEBUG_CMD void info_f()
{
    static constexpr const char* PHASES[] = {"none", "staged", "confirmed", "armed"};
    Con_Printf("savefx: the last save's marks %u bytes of lines (%u packed), %.3f ms (%u saves)\n",
               fx.savedBytes,
               fx.savedRaw,
               fx.saveMs,
               fx.saves);
    Con_Printf("savefx: the last load's %s (%s), read %.3f ms, put back %.3f ms (%u loads)\n",
               fx.map[0] ? fx.map : "-",
               PHASES[static_cast<int>(fx.phase)],
               fx.readMs,
               fx.applyMs,
               fx.loads);
}

} // namespace

Reader take(const Section s, const char* map, float& shift)
{
    Reader    r;
    const int i = static_cast<int>(s);
    if (fx.phase != Phase::Armed || i <= 0 || i >= SECTIONS || !map || q_strcasecmp(map, fx.map) != 0)
    {
        return r;
    }
    Span& span = fx.spans[i];
    if (!span.present || span.taken)
    {
        return r;
    }
    span.taken = true;
    shift      = fx.shift;
    r.p        = fx.staged.data() + span.at;
    r.end      = r.p + span.size;
    r.ok       = true;
    return r;
}

namespace
{
struct Control
{
    enum Mode
    {
        Flat,
        Headset,
        Both
    };
    Section tag;
    Mode    mode;
    int     maxBytes;
    void (&save)(Writer&);
    void (&restore)(Reader&);

    constexpr bool applies(bool flat) const
    {
        return mode == Both || mode == (flat ? Flat : Headset);
    }
};

template <class T>
void saveControl(Writer& w)
{
    T saved = T::capture();
    savefx::fields(w, saved);
}

template <class T>
void restoreControl(Reader& r)
{
    T saved{};
    savefx::fields(r, saved);
    if (r.ok && r.p == r.end)
        saved.apply();
}

template <class T, za::U64 Expected>
constexpr Control control(Section tag, Control::Mode mode)
{
    return {tag, mode, 1 + checkedBytes<T, Expected>(), saveControl<T>, restoreControl<T>};
}

constexpr Control controls[]{
    control<flatplay::ProneState, 0xfff6f8f0bcf389bbull>(Section::Prone, Control::Flat),
    control<flatmove::LeanState, 0xc6cc42d115991867ull>(Section::Lean, Control::Flat),
    control<flatsight::AimState, 0xbf122dd79b2458b5ull>(Section::Aim, Control::Flat),
    control<seated::CrouchState, 0x146297a21a849adaull>(Section::Crouch, Control::Headset),
    control<bullettime::BulletTimeState, 0x30472a65246c06a2ull>(Section::BulletTime, Control::Both),
    control<gearlights::GearLightsState, 0x8e907d37511d45e4ull>(Section::GearLights, Control::Both),
    control<input::SprintState, 0x99875a6a5ee81707ull>(Section::Sprint, Control::Both),
    control<chainsaw::SawCordState, 0x1834f29201f7b2c7ull>(Section::SawCord, Control::Both),
};

// Keep stable numeric IDs independent of table order. Both registration types
// require codec references, so declaring a tag without its owner or either
// direction of the codec fails the build.
static_assert(
    []
{
    int owners[SECTIONS]{};
    for (const auto& c : controls)
        ++owners[static_cast<int>(c.tag)];
    for (const auto& g : gearNet::table)
        ++owners[static_cast<int>(g.state.section)];
    for (int tag = 0; tag < SECTIONS; ++tag)
        if (owners[tag] != (tag > static_cast<int>(Section::Boughs) && tag != static_cast<int>(Section::Rubble) ? 1 : 0))
            return false;
    return true;
}(),
    "Each player section needs exactly one gear or control codec");

// One version byte and a tag + u16 length per included section. Check
// each input mode separately, including optional trips and both flights.
constexpr int snapshotBytes(bool flat)
{
    int bytes = 1;
    for (const auto& c : controls)
        if (c.applies(flat))
            bytes += 3 + c.maxBytes;
    for (const auto& g : gearNet::table)
        bytes += 3 + g.state.maxBytes;
    return bytes;
}
static_assert(snapshotBytes(true) <= PlayerSnapshot::capacity && snapshotBytes(false) <= PlayerSnapshot::capacity,
              "Persistent player state exceeds snapshot capacity");

struct PlayerChannel
{
    PlayerSnapshot     incoming, last;
    int                generation{};
    bool               controlsPending{}, gearPending{};
    za::Vector<za::U8> scratch;
};
seat::PerSeat<PlayerChannel, seat::Lifetime::Client, seat::Replication::Replicated> players{"player save"};

bool encode(PlayerSnapshot& out, PlayerChannel& ch)
{
    // A save immediately after signon must not replace a pending restore
    // with an unposed hand or default controls.
    if (ch.controlsPending || ch.gearPending)
    {
        out = ch.incoming;
        return true;
    }
    out.bytes[0] = PlayerSnapshot::version;
    out.size     = 1;
    auto append  = [&](Section tag, auto save, bool versioned)
    {
        auto& payload = ch.scratch;
        payload.clear();
        Writer w{payload};
        if (versioned)
            w.u8(1);
        save(w);
        if (payload.empty())
            return true;
        if (out.size + 3 + payload.size() > PlayerSnapshot::capacity)
            return false;
        out.bytes[out.size++] = static_cast<za::U8>(tag);
        out.bytes[out.size++] = static_cast<za::U8>(payload.size());
        out.bytes[out.size++] = static_cast<za::U8>(payload.size() >> 8);
        for (auto v : payload)
            out.bytes[out.size++] = v;
        return true;
    };
    for (const auto& c : controls)
        if (c.applies(flatplay::active()) && !append(c.tag, c.save, true))
            return false;
    for (const auto& g : gearNet::table)
        if (!append(g.state.section, g.state.save, false))
            return false;
    return true;
}

Reader playerSection(const PlayerChannel& ch, const SeatCtx& ctx, Section tag)
{
    if (!ch.incoming.size)
    {
        // Pre-player snapshots kept the host's sections with its world marks.
        float shift{};
        return take(tag, ctx.client().mapname, shift);
    }
    const auto& s = ch.incoming;
    for (int p = 1; p < s.size;)
    {
        const auto id = s.bytes[p++];
        const int  n  = s.bytes[p] | (s.bytes[p + 1] << 8);
        p += 2;
        if (id == static_cast<za::U8>(tag))
            return {s.bytes + p, s.bytes + p + n, true};
        p += n;
    }
    return {};
}
} // namespace

bool capturePlayer(int seatIndex, PlayerSnapshot& out)
{
    bool captured = false;
    seat::withLocalSeat(seatIndex,
                        [&](const SeatCtx& ctx)
    {
        const seat::Scope scope(ctx.mutableSeat());
        if (!encode(out, players.get(ctx)))
            Host_Error("Player snapshot exceeds its wire budget");
        captured = true;
    });
    return captured;
}

void sendPlayer(const SeatCtx& ctx, sizebuf_s& reliable)
{
    auto& ch = players.get(ctx);
    if (!ch.generation || ch.controlsPending || ch.gearPending || !ctx.signedOn())
        return;
    PlayerSnapshot s;
    if (!encode(s, ch))
        Host_Error("Player snapshot exceeds its wire budget");
    if (ch.last.size == s.size && !memcmp(ch.last.bytes, s.bytes, s.size))
        return;
    // Reliable deltas are relative to the last queued snapshot. When full
    // coalesce changes until the newest complete snapshot fits.
    if (reliable.cursize + 7 + s.size > reliable.maxsize)
        return;
    MSG_WriteByte(&reliable, QVR_CLC_PLAYER_SAVE);
    MSG_WriteLong(&reliable, ch.generation);
    MSG_WriteShort(&reliable, s.size);
    SZ_Write(&reliable, s.bytes, s.size);
    ch.last = s;
}

void readPlayer(const SeatCtx& ctx)
{
    auto& ch       = players.get(ctx);
    ch             = {};
    ch.generation  = MSG_ReadLong();
    const int size = MSG_ReadShort();
    if (msg_badread || size < 0 || size > PlayerSnapshot::capacity)
        Host_Error("Invalid player snapshot size");
    if (!size)
        return;
    auto& s = ch.incoming;
    s.size  = static_cast<za::U16>(size);
    for (int i = 0; i < size; ++i)
        s.bytes[i] = static_cast<za::U8>(MSG_ReadByte());
    if (msg_badread || !s.valid())
        Host_Error("Invalid player snapshot");
    ch.controlsPending = ch.gearPending = true;
}

void restoreControls()
{
    seat::forEachLocalSeat([](const SeatCtx& ctx)
    {
        auto&      ch     = players.get(ctx);
        const bool legacy = ctx.index() == 0 && fx.controlsPending;
        if ((!ch.controlsPending && !legacy) || !ctx.signedOn())
            return;
        const seat::Scope scope(ctx.mutableSeat());
        ch.controlsPending = false;
        if (legacy)
            fx.controlsPending = false;
        for (const auto& c : controls)
        {
            if (!c.applies(flatplay::active()))
                continue;
            if (Reader r = playerSection(ch, ctx, c.tag); r.ok && r.u8() == 1)
                c.restore(r);
        }
    });
}

void restoreGear(const SeatCtx& ctx)
{
    auto&      ch     = players.get(ctx);
    const bool legacy = ctx.index() == 0 && fx.gearPending;
    if ((!ch.gearPending && !legacy) || !ctx.signedOn())
        return;
    ch.gearPending = false;
    if (legacy)
        fx.gearPending = false;
    for (const auto& g : gearNet::table)
    {
        if (Reader r = playerSection(ch, ctx, g.state.section); r.ok)
            g.state.restore(r);
        else if (ch.incoming.size)
            g.state.reset();
    }
}

void readSaveLines(const char* text)
{
    drop();
    ++fx.reads;
    const double t0     = Sys_DoubleTime();
    const char*  header = text ? strstr(text, "\n// qvrfx 1 map ") : nullptr;
    int          count  = 0;
    if (!header || sscanf(header + 1, "// qvrfx 1 map %63s time %f n %d", fx.map, &fx.saveTime, &count) != 3 || count <= 0)
    {
        fx.map[0] = 0;
        return;
    }
    unsigned v    = 0;
    int      bits = 0;
    for (const char* p = strstr(text, "\n// qvrf "); p; p = strstr(p + 1, "\n// qvrf "))
    {
        for (const char* c = p + 9; *c && *c != '\r' && *c != '\n' && *c != '='; c++)
        {
            const int x = b64Value(*c);
            if (x < 0)
            {
                continue;
            }
            v = (v << 6) | static_cast<unsigned>(x);
            bits += 6;
            if (bits >= 8)
            {
                bits -= 8;
                fx.staged.pushBack(static_cast<za::U8>((v >> bits) & 0xFF));
            }
        }
    }
    if (fx.staged.size() < static_cast<za::SizeT>(count))
    {
        Con_Printf("savefx: the saved game's client state is cut short: not kept\n");
        drop();
        return;
    }
    fx.staged.resize(static_cast<za::SizeT>(count));
    // the sections (an unknown tag skipped: a later build's)
    Reader r{fx.staged.data(), fx.staged.data() + fx.staged.size(), true};
    while (r.ok && r.p < r.end)
    {
        const int     tag  = r.u8();
        const za::U32 size = r.u32();
        if (!r.ok || size > static_cast<za::U32>(r.end - r.p))
        {
            break;
        }
        if (tag > 0 && tag < SECTIONS)
        {
            fx.spans[tag] = Span{static_cast<za::SizeT>(r.p - fx.staged.data()), size, true, false};
        }
        r.p += size;
    }
    fx.phase  = Phase::Staged;
    fx.readMs = (Sys_DoubleTime() - t0) * 1000.0;
}

void onLoadGame()
{
    if (fx.phase != Phase::Staged)
    {
        return;
    }
    fx.phase = Phase::Confirmed;
    fx.shift = static_cast<float>(qvr::svstatus::local().mapTime) -
               fx.saveTime; // (the loaded game's clock is the save's: about 0)
    ++fx.loads;
}

void init()
{
    Cmd_AddCommand("vr_savefx_info", info_f);
    Cmd_AddCommand("vr_savefx_test", test_f);
}

void testFrame()
{
    testFrame_();
}

} // namespace qvr::savefx

using namespace qvr;

// SaveData_Fill: the grass's, moss's and cobwebs' marks as the save's "// qvrfx" and "// qvrf" lines ("" none; valid
// until the next).
extern "C" const char* VR_SaveFxLines(void)
{
    using savefx::fx;
    const double t0 = Sys_DoubleTime();
    fx.lines.clear();
    fx.blob.clear();
    if (fx.suppressNext)
    {
        fx.suppressNext = false; // (vr_savefx_test: an older build's save)
    }
    else
    {
        savefx::buildLines();
    }
    fx.savedBytes = static_cast<za::U32>(fx.lines.size());
    fx.savedRaw   = static_cast<za::U32>(fx.blob.size());
    fx.saveMs     = (Sys_DoubleTime() - t0) * 1000.0;
    ++fx.saves;
    return fx.lines.cStr();
}
