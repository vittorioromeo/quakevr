// vr_geomod_net.cpp -- the carved world in multiplayer; see vr_geomod_net.hpp and docs/vr-port/DEFORMATION.md ("Path 3
// stage D").

#include "q_types.h"
#include <string.h>
#include <glm/vec3.hpp>
#include <glm/common.hpp>
#include <glm/trigonometric.hpp>
#include "common.h"
#include "mathlib.h"
#include "cmd.h"
#include "console.h"
#include "progs.h"
#include "server.h"
#include "client.h"
#include "render.h"
#include "gl_model.h"
#include "glquake.h"
#include "strl_fn.h"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/Memcpy.hpp"
#include "Zancle/Base/Memset.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/String/String.hpp"
#include "host.h"
#include "vr_api.h"
#include "cvars/vr_cvars_misc_g.hpp"
#include "vr_api_content.h"
#include "vr_api_host.h"
#include "vr_api_phys.h"
#include "vr_blastcarve.hpp"
#include "vr_brushes.hpp"
#include "vr_deform.hpp"
#include "vr_files.hpp"
#include "vr_geomod.hpp"
#include "vr_geomod_water.hpp"
#include "vr_worldcells.hpp"
#include "vr_geomoddoors.hpp"
#include "vr_hull.hpp"
#include "vr_mem.hpp"
#include "vr_progs.hpp"
#include "vr_protocol.hpp"
#include "vr_rubble.hpp"
#include "vr_drillfx.hpp"
#include "vr_testkit.hpp"
#include "vr_trace.hpp"
#include "vr_worldrelight.hpp"
#include "vr_geom.hpp"
#include "vr_geomod_net.hpp"

namespace qvr::geomodnet
{
namespace
{

// The records' kinds (QVR_SVC_GEOMOD's): an edit made again, and pieces taken as they are (a saved game's, or a replay
// that came out otherwise: the server's answer).
enum class Kind : za::U8
{
    Promote = 1,
    Cut     = 2,
    Merge   = 3,
    Loaded  = 4, // a saved game's boxes and pieces
    // carvefast6: a crater's cut with its pieces merged where they make one, as one edit (blastcarve::cutMergeIn; a
    // Cut's parameters)
    CutMerge = 5
};
// The messages (QVR_SVC_GEOMOD's first byte).
enum class Msg : za::U8
{
    Op     = 1, // an edit to make again: its parameters, the ids its pieces take, its checksum, its rubble
    Begin  = 2, // pieces as they are: the edit (and its removed ids, checksum) ...
    Pieces = 3, // ... some of its pieces ...
    End    = 4, // ... all of them sent
    Live   = 5, // the history a joining client is sent is all sent: the records after it are new (their rubble thrown)
    Boxes  = 6, // ... some of its boxes (between Begin and Pieces: a much carved map's list is past a whole message)
};
constexpr int piecesBytes = 1200;  // a Pieces message's pieces, about (each a reliable message's part)
constexpr int boxesEach   = 25;    // a Boxes message's boxes at most (48 bytes each: about piecesBytes)
constexpr int frameBytes  = 8000;  // written to a client's reliable message in a server frame at most ...
constexpr int messageRoom = 16000; // ... and only while it holds less than this
constexpr int maxSlots    = 16;    // (MAX_SCOREBOARD)

struct Rubble
{
    bool      on{false};
    bool      drill{false}; // drillfx: a drill's hole's piece: its burst (vr_drillfx.cpp), not a crater's rubble
    char      texture[16]{};
    glm::vec3 at{0.f}, normal{0.f, 0.f, 1.f};
    float     radius{0.f};
    za::U32   seed{0};
};

// One edit of the carved world (the server's record; a client's decoded one).
struct Op
{
    za::U32                        seq{0};
    Kind                           kind{Kind::Promote};
    glm::dvec3                     lo{0.0}, hi{0.0}; // Promote, Merge
    deform::Carve                  shape;            // Cut
    za::Vector<deform::FacetPlane> facets;
    za::Vector<int>                ids;     // the world pieces it made, in order (a client's replay takes them)
    za::Vector<brushes::Brush>     made;    // ... as made (the server's; an answer's, as they are)
    za::Vector<int>                removed; // the world pieces it removed
    za::Vector<glm::dvec3>         boxes;   // Loaded: every box
    za::U32                        sum{0};
    Rubble                         rubble;
    bool                           asIs{false}; // its pieces as they are (Loaded, or the server's answer)
    bool                           reply{false};
};

// ---------------------------------------------------------------------------------------------------------------------
// The checksum: FNV-1a over the world pieces an edit made (id, group, every face's planes, texture and alignment, the
// doubles' own bits) and the ids it removed.

struct Hash
{
    za::U32 h = 2166136261u;
    void    bytes(const void* p, za::SizeT n)
    {
        const auto* b = static_cast<const za::U8*>(p);
        for (za::SizeT i = 0; i < n; ++i)
        {
            h ^= b[i];
            h *= 16777619u;
        }
    }
    void num(double d)
    {
        bytes(&d, sizeof(d));
    }
    void num(int v)
    {
        bytes(&v, sizeof(v));
    }
    void vec(const glm::dvec3& v)
    {
        num(v.x);
        num(v.y);
        num(v.z);
    }
    void brush(const brushes::Brush& b)
    {
        num(b.id);
        num(b.group);
        num(static_cast<int>(b.faces.size()));
        for (const brushes::Face& f : b.faces)
        {
            vec(f.normal);
            num(f.dist);
            bytes(f.texture, strnlen(f.texture, sizeof(f.texture)));
            vec(f.uAxis);
            vec(f.vAxis);
            num(f.uOffset);
            num(f.vOffset);
            num(f.rotation);
            num(f.scaleU);
            num(f.scaleV);
        }
    }
};

[[nodiscard]] za::U32 checksum(const za::Vector<brushes::Brush>& made, const za::Vector<int>& removed)
{
    Hash h;
    for (const brushes::Brush& b : made)
    {
        h.brush(b);
    }
    for (const int id : removed)
    {
        h.num(id);
    }
    return h.h;
}

// Every world piece's, in id order (vr_geomod_net hash: the server's and a replica's compared).
[[nodiscard]] za::U32 worldHash(int& pieces)
{
    Hash h;
    pieces = 0;
    brushes::forEach([&](const brushes::Brush& b)
    {
        if (geomod::isWorldPiece(b.group))
        {
            h.brush(b);
            ++pieces;
        }
    });
    return h.h;
}

// ---------------------------------------------------------------------------------------------------------------------
// xplatmath: where two machines' pieces part. A replay that was not the server's says where its pieces first differ
// from the server's (when those come: the field, both values and their bits); vr_geomod_net dump writes every brush's
// numbers as their bits, for two machines' files to be compared (Misc/quakevr/xplat_hash_check.py).

constexpr int         faceFieldCount = brushes::faceNumberCount;
constexpr const char* faceFieldNames[faceFieldCount] =
    {"normal.x",
     "normal.y",
     "normal.z",
     "dist",
     "uAxis.x",
     "uAxis.y",
     "uAxis.z",
     "vAxis.x",
     "vAxis.y",
     "vAxis.z",
     "uOffset",
     "vOffset",
     "rotation",
     "scaleU",
     "scaleV"};

[[nodiscard]] za::U64 bitsOf(double d)
{
    za::U64 u = 0;
    ZA_MEMCPY(&u, &d, sizeof(u));
    return u;
}

void sayDifference(za::U32 seq, const za::Vector<brushes::Brush>& here, const za::Vector<brushes::Brush>& server)
{
    int       piecesDiffer = 0, numbers = 0;
    double    most       = 0.0;
    char      first[320] = "";
    const int n          = static_cast<int>(za::min(here.size(), server.size()));
    for (int i = 0; i < n; ++i)
    {
        const brushes::Brush& a       = here[static_cast<za::SizeT>(i)];
        const brushes::Brush& b       = server[static_cast<za::SizeT>(i)];
        bool                  differs = a.id != b.id || a.group != b.group || a.faces.size() != b.faces.size();
        if (differs && !first[0])
        {
            q_snprintf(first,
                       sizeof(first),
                       "piece %d: id %d (the server's %d), group %d (%d), %d faces (%d)",
                       i,
                       a.id,
                       b.id,
                       a.group,
                       b.group,
                       static_cast<int>(a.faces.size()),
                       static_cast<int>(b.faces.size()));
        }
        const int nf = static_cast<int>(za::min(a.faces.size(), b.faces.size()));
        for (int k = 0; k < nf; ++k)
        {
            const brushes::Face& fa = a.faces[static_cast<za::SizeT>(k)];
            const brushes::Face& fb = b.faces[static_cast<za::SizeT>(k)];
            if (strncmp(fa.texture, fb.texture, sizeof(fa.texture)) != 0)
            {
                differs = true;
                if (!first[0])
                {
                    q_snprintf(first, sizeof(first), "piece %d face %d: texture %.16s (%.16s)", i, k, fa.texture, fb.texture);
                }
            }
            double va[faceFieldCount], vb[faceFieldCount];
            brushes::faceNumbers(fa, va);
            brushes::faceNumbers(fb, vb);
            for (int m = 0; m < faceFieldCount; ++m)
            {
                if (bitsOf(va[m]) == bitsOf(vb[m]))
                {
                    continue;
                }
                differs = true;
                ++numbers;
                most = za::max(most, za::abs(va[m] - vb[m]));
                if (!first[0])
                {
                    q_snprintf(first,
                               sizeof(first),
                               "piece %d face %d %s: %.17g (%016llx), the server's %.17g (%016llx)",
                               i,
                               k,
                               faceFieldNames[m],
                               va[m],
                               static_cast<unsigned long long>(bitsOf(va[m])),
                               vb[m],
                               static_cast<unsigned long long>(bitsOf(vb[m])));
                }
            }
        }
        piecesDiffer += differs ? 1 : 0;
    }
    Con_Printf(
        "geomodnet: record %u here against the server's: %d of %d pieces differ (%d made here), %d numbers, the "
        "most by %.3g; first: %s\n",
        seq,
        piecesDiffer,
        static_cast<int>(server.size()),
        static_cast<int>(here.size()),
        numbers,
        most,
        first[0] ? first : "none");
}

// vr_geomod_net dump <file>: every brush (its id, group, faces: texture and numbers as their bits) and the carved
// boxes into <game folder>/<file>.
void dumpTo(const char* name)
{
    za::String text;
    text += va("// vr_geomod_net dump: %s, boxes %d\n", sv.active ? "server" : "client", geomod::boxCount());
    for (const glm::dvec3& p : geomod::boxList())
    {
        text += va("box %016llx %016llx %016llx\n",
                   static_cast<unsigned long long>(bitsOf(p.x)),
                   static_cast<unsigned long long>(bitsOf(p.y)),
                   static_cast<unsigned long long>(bitsOf(p.z)));
    }
    int count = 0;
    brushes::forEach([&](const brushes::Brush& b)
    {
        ++count;
        text += va("brush %d group %d faces %d\n", b.id, b.group, static_cast<int>(b.faces.size()));
        for (const brushes::Face& f : b.faces)
        {
            double v[faceFieldCount];
            brushes::faceNumbers(f, v);
            text += va(" %.16s", f.texture);
            for (const double d : v)
            {
                text += va(" %016llx", static_cast<unsigned long long>(bitsOf(d)));
            }
            text += "\n";
        }
    });
    const za::String path{va("%s/%s", com_gamedir, name)};
    const bool       ok = files::writeText(path.cStr(), text);
    Con_Printf("geomodnet_dump: %d brushes into %s%s\n", count, path.cStr(), ok ? "" : ": NOT written");
}

// vr_geomod_net xplat: the carved world's hashes that two machines' runs of the same script compare
// (xplat_hash_check.py): the world pieces, every brush, the boxes, the floods, the relit light, the doors' last body.
int xplatWaits = 0; // seat-shared: the frames vr_geomod_net xplat waited for the relight and the floods (one console)

// The C library's sine and cosine against geom::portableSinCos over the carve's angles (a cylinder's sides, a crater's
// golden-angle facets, 512 more): each's hash, and how many of the library's differ from the portable ones. Two
// machines' libm hashes differing is why the shapes use the portable ones (xplatmath).
void trigHashes(za::U32& libm, za::U32& portable, int& differ)
{
    Hash      lh, ph;
    int       n     = 0;
    const int count = 6 + 7 + 6 * 41 + 24 + 512;
    differ          = 0;
    for (int k = 0; k < count && n < count; ++k, ++n)
    {
        double a = 0.0;
        if (k < 24)
        {
            a = 2.39996322972865332 * k; // (blastcarve's golden angle)
        }
        else if (k < 24 + 512)
        {
            a = (k - 24) * 0.1234567;
        }
        else
        {
            const int j = k - 24 - 512, sides = 6 + j / 41, i = j % 41;
            a = i < sides ? 2.0 * 3.14159265358979323846 * i / sides : 0.0; // (deform's cylinder sides)
        }
        const double ls = za::sin(a), lc = za::cos(a);
        double       ps = 0.0, pc = 0.0;
        geom::portableSinCos(a, ps, pc);
        lh.num(ls);
        lh.num(lc);
        ph.num(ps);
        ph.num(pc);
        differ += (bitsOf(ls) != bitsOf(ps)) + (bitsOf(lc) != bitsOf(pc));
    }
    libm     = lh.h;
    portable = ph.h;
}

void sayXplat(const char* label)
{
    // (said once the relight is idle and no flood rises: what they end on, not how far they got; 60 s at most)
    if ((!worldrelight::idle() || geomodwater::stats().rising > 0) && xplatWaits < 72 * 60)
    {
        ++xplatWaits;
        Cbuf_InsertText(va("wait\nvr_geomod_net xplat %s\n", label));
        return;
    }
    xplatWaits   = 0;
    za::U32 libm = 0, portable = 0;
    int     trigDiffer = 0;
    trigHashes(libm, portable, trigDiffer);
    int           pieces = 0;
    const za::U32 world  = worldHash(pieces);
    Hash          all;
    int           count = 0;
    brushes::forEach([&](const brushes::Brush& b)
    {
        all.brush(b);
        ++count;
    });
    Hash boxes;
    for (const glm::dvec3& p : geomod::boxList())
    {
        boxes.vec(p);
    }
    const geomodwater::Stats  ws = geomodwater::stats();
    const geomoddoors::Stats& ds = geomoddoors::stats();
    Hash                      door;
    if (sv.active && ds.lastBody > 0 && ds.lastBody < sv.qcvm.num_edicts)
    {
        PR_SwitchQCVM(&sv.qcvm);
        const edict_t* e = EDICT_NUM(ds.lastBody);
        door.bytes(e->v.origin, sizeof(e->v.origin));
        door.bytes(e->v.angles, sizeof(e->v.angles));
        PR_SwitchQCVM(nullptr);
    }
    Con_Printf(
        "geomodnet_xplat: label=%s pieces=%d world=%08x brushes=%d all=%08x boxes=%d boxhash=%08x\ngeomodnet_xplat: floods=%d cells=%d "
        "water=%08x\ngeomodnet_xplat: relit=%d relight=%016llx relight_idle=%d doors=%d door_body=%08x\n"
        "geomodnet_xplat: libm=%08x portable=%08x libm_vs_portable=%d\n",
        label,
        pieces,
        world,
        count,
        all.h,
        geomod::boxCount(),
        boxes.h,
        ws.floods,
        ws.cells,
        ws.hash,
        worldrelight::stats().relit,
        static_cast<unsigned long long>(worldrelight::hash()),
        worldrelight::idle() ? 1 : 0,
        ds.blown + ds.fell,
        door.h,
        libm,
        portable,
        trigDiffer);
}

// ---------------------------------------------------------------------------------------------------------------------
// The wire (QVR_SVC_GEOMOD): bytes made here, written whole into a client's reliable message; doubles as their bits.

struct Writer
{
    za::Vector<za::U8> b;
    void               u8(int v)
    {
        b.pushBack(static_cast<za::U8>(v));
    }
    void i16(int v)
    {
        u8(v & 0xff);
        u8((v >> 8) & 0xff);
    }
    void i32(za::U32 v)
    {
        for (int i = 0; i < 4; ++i)
        {
            u8(static_cast<int>((v >> (i * 8)) & 0xffu));
        }
    }
    void f32(float f)
    {
        za::U32 v = 0;
        ZA_MEMCPY(&v, &f, sizeof(v));
        i32(v);
    }
    void f64(double d)
    {
        za::U64 v = 0;
        ZA_MEMCPY(&v, &d, sizeof(v));
        i32(static_cast<za::U32>(v));
        i32(static_cast<za::U32>(v >> 32));
    }
    void vec(const glm::dvec3& v)
    {
        f64(v.x);
        f64(v.y);
        f64(v.z);
    }
    void str(const char* s)
    {
        for (; *s; ++s)
        {
            u8(*s);
        }
        u8(0);
    }
};

[[nodiscard]] double readF64()
{
    const za::U64 lo = static_cast<za::U32>(MSG_ReadLong());
    const za::U64 hi = static_cast<za::U32>(MSG_ReadLong());
    const za::U64 v  = lo | (hi << 32);
    double        d  = 0.0;
    ZA_MEMCPY(&d, &v, sizeof(d));
    return d;
}

[[nodiscard]] glm::dvec3 readVec()
{
    glm::dvec3 v;
    v.x = readF64();
    v.y = readF64();
    v.z = readF64();
    return v;
}

[[nodiscard]] float readF32()
{
    const za::U32 v = static_cast<za::U32>(MSG_ReadLong());
    float         f = 0.f;
    ZA_MEMCPY(&f, &v, sizeof(f));
    return f;
}

void writeBrush(Writer& w, const brushes::Brush& b)
{
    w.i16(b.id);
    w.i32(static_cast<za::U32>(b.group));
    w.u8(static_cast<int>(b.faces.size()));
    for (const brushes::Face& f : b.faces)
    {
        w.vec(f.normal);
        w.f64(f.dist);
        char tex[17]{};
        q_strlcpy(tex, f.texture, sizeof(tex));
        w.str(tex);
        w.vec(f.uAxis);
        w.vec(f.vAxis);
        w.f64(f.uOffset);
        w.f64(f.vOffset);
        w.f64(f.rotation);
        w.f64(f.scaleU);
        w.f64(f.scaleV);
    }
}

[[nodiscard]] brushes::Brush readBrush()
{
    brushes::Brush b;
    b.id        = MSG_ReadShort();
    b.group     = MSG_ReadLong();
    const int n = MSG_ReadByte();
    for (int i = 0; i < n && !msg_badread; ++i)
    {
        brushes::Face f;
        f.normal = readVec();
        f.dist   = readF64();
        q_strlcpy(f.texture, MSG_ReadString(), sizeof(f.texture));
        f.uAxis    = readVec();
        f.vAxis    = readVec();
        f.uOffset  = readF64();
        f.vOffset  = readF64();
        f.rotation = readF64();
        f.scaleU   = readF64();
        f.scaleV   = readF64();
        b.faces.pushBack(f);
    }
    return b;
}

// The edit's own part: its kind and what makes it.
void writeEdit(Writer& w, const Op& op)
{
    w.i32(op.seq);
    w.u8(static_cast<int>(op.kind));
    switch (op.kind)
    {
        case Kind::Promote:
        case Kind::Merge:
            w.vec(op.lo);
            w.vec(op.hi);
            break;
        case Kind::Cut:
        case Kind::CutMerge:
            w.u8(static_cast<int>(op.shape.kind));
            w.vec(op.shape.a);
            w.vec(op.shape.b);
            w.f64(op.shape.radius);
            w.i16(static_cast<int>(op.facets.size()));
            for (const deform::FacetPlane& f : op.facets)
            {
                w.vec(f.n);
                w.f64(f.d);
            }
            break;
        case Kind::Loaded:
            break;
    }
}

void readEdit(Op& op)
{
    op.seq  = static_cast<za::U32>(MSG_ReadLong());
    op.kind = static_cast<Kind>(MSG_ReadByte());
    switch (op.kind)
    {
        case Kind::Promote:
        case Kind::Merge:
            op.lo = readVec();
            op.hi = readVec();
            break;
        case Kind::Cut:
        case Kind::CutMerge:
        {
            op.shape.kind   = static_cast<deform::ShapeKind>(MSG_ReadByte());
            op.shape.a      = readVec();
            op.shape.b      = readVec();
            op.shape.radius = readF64();
            const int n     = MSG_ReadShort();
            for (int i = 0; i < n && !msg_badread; ++i)
            {
                deform::FacetPlane f;
                f.n = readVec();
                f.d = readF64();
                op.facets.pushBack(f);
            }
            break;
        }
        case Kind::Loaded:
            break;
    }
}

void writeRubble(Writer& w, const Rubble& r)
{
    w.u8(r.on ? (r.drill ? 2 : 1) : 0); // (2: the drill's burst, drillfx)
    if (r.on)
    {
        w.str(r.texture);
        w.f32(r.at.x);
        w.f32(r.at.y);
        w.f32(r.at.z);
        w.f32(r.normal.x);
        w.f32(r.normal.y);
        w.f32(r.normal.z);
        w.f32(r.radius);
        w.i32(r.seed);
    }
}

void readRubble(Rubble& r)
{
    const int on = MSG_ReadByte();
    r.on         = on != 0;
    r.drill      = on == 2;
    if (r.on)
    {
        q_strlcpy(r.texture, MSG_ReadString(), sizeof(r.texture));
        r.at.x     = readF32();
        r.at.y     = readF32();
        r.at.z     = readF32();
        r.normal.x = readF32();
        r.normal.y = readF32();
        r.normal.z = readF32();
        r.radius   = readF32();
        r.seed     = static_cast<za::U32>(MSG_ReadLong());
    }
}

void head(Writer& w, Msg m)
{
    w.u8(protocol::svc_quakevr);
    w.u8(protocol::QVR_SVC_GEOMOD);
    w.u8(static_cast<int>(m));
}

// An edit as its messages: made again (Op), or its pieces as they are (Begin, Boxes..., Pieces..., End).
void encode(const Op& op, bool asIs, bool reply, za::Vector<za::Vector<za::U8>>& out)
{
    if (!asIs)
    {
        Writer w;
        head(w, Msg::Op);
        writeEdit(w, op);
        w.i16(static_cast<int>(op.ids.size()));
        for (const int id : op.ids)
        {
            w.i16(id);
        }
        w.i32(op.sum);
        writeRubble(w, op.rubble);
        out.pushBack(ZA_MOVE(w.b));
        return;
    }
    Writer w;
    head(w, Msg::Begin);
    writeEdit(w, op);
    w.u8(reply ? 1 : 0);
    w.i16(static_cast<int>(op.removed.size()));
    for (const int id : op.removed)
    {
        w.i16(id);
    }
    w.i16(static_cast<int>(op.made.size()));
    w.i32(op.sum);
    writeRubble(w, op.rubble);
    out.pushBack(ZA_MOVE(w.b));
    const za::SizeT boxes = op.boxes.size() / 2;
    for (za::SizeT at = 0; at < boxes;)
    {
        Writer          b;
        const za::SizeT n = za::min(boxes - at, static_cast<za::SizeT>(boxesEach));
        head(b, Msg::Boxes);
        b.i32(op.seq);
        b.u8(static_cast<int>(n));
        for (za::SizeT i = at * 2; i < (at + n) * 2; ++i)
        {
            b.vec(op.boxes[i]);
        }
        out.pushBack(ZA_MOVE(b.b));
        at += n;
    }
    za::SizeT k = 0;
    while (k < op.made.size())
    {
        Writer p;
        head(p, Msg::Pieces);
        p.i32(op.seq);
        const za::SizeT countAt = p.b.size();
        p.u8(0);
        int n = 0;
        while (k < op.made.size() && n < 255 && (n == 0 || static_cast<int>(p.b.size()) < piecesBytes))
        {
            writeBrush(p, op.made[k++]);
            ++n;
        }
        p.b[countAt] = static_cast<za::U8>(n);
        out.pushBack(ZA_MOVE(p.b));
    }
    Writer e;
    head(e, Msg::End);
    e.i32(op.seq);
    out.pushBack(ZA_MOVE(e.b));
}

// ---------------------------------------------------------------------------------------------------------------------
// The server: the map's records, each client's place in them.

struct Record
{
    Op                             op;
    za::Vector<za::Vector<za::U8>> wire; // its messages (made at its first send)
};

struct Slot
{
    bool                           replica{false}; // it replays (it asked)
    bool                           live{false};    // Live sent (its history all written)
    za::SizeT                      next{0};        // the record it is at ...
    za::SizeT                      part{0};        // ... and that record's message
    za::Vector<za::Vector<za::U8>> answers;        // pieces as they are it asked for (first)
    za::U64                        bytes{0};
    int                            records{0};
    int piecesSent{0}, piecesHidden{0}; // world piece entities this frame (sent past the PVS)
};

struct Server
{
    za::Vector<Record> history;
    Slot               slots[maxSlots];
    bool               recording{false}; // (a Recorder on: none inside it)
};
Server server; // seat-shared: the server's map's carve (one server)

void resetServer()
{
    server.history.clear();
    for (Slot& s : server.slots)
    {
        s = Slot{};
    }
    server.recording = false;
}
mem::Reset serverWorldReset{"geomod net", mem::ResetEvent::ServerWorld, mem::ResetPhase::State, &resetServer}; // seat-shared: a registration

[[nodiscard]] bool recordsHere()
{
    return sv.active && svs.maxclients > 1;
}

void commit(Op&& op)
{
    op.seq = static_cast<za::U32>(server.history.size());
    for (const brushes::Brush& b : op.made)
    {
        op.ids.pushBack(b.id);
    }
    op.sum = checksum(op.made, op.removed);
    Record r;
    r.op = static_cast<Op&&>(op);
    server.history.pushBack(static_cast<Record&&>(r));
}

// ---------------------------------------------------------------------------------------------------------------------
// The client: its replica's state.

struct Replica
{
    za::U32                    expect{0}; // the next record's number
    bool                       waiting{false};
    bool                       waitDrill{false}; // play this live bore's break when its replacement pieces arrive
    za::U32                    waitSeq{0};       // the record whose pieces it asked for
    za::Vector<Op>             held;             // records come while it waits (made after the answer)
    Op                         incoming;         // pieces as they are, coming (Begin .. End)
    bool                       receiving{false};
    int                        replayed{0}, mismatches{0}, answers{0}, loaded{0};
    bool                       forceMismatch{false};
    bool                       live{false}; // the history all had (a late joiner throws no rubble for the old craters)
    za::U64                    bytes{0};
    za::Vector<entity_t>       ents;       // [brush id - 1]: its piece drawn
    za::Vector<entity_t>       groupEnts;  // geomodcap2: a group's model drawn (a cell's world pieces as one)
    za::Vector<brushes::Brush> mismatched; // the last replay not the server's: its pieces (compared with the server's)
    za::U32                    mismatchedSeq{0};
};
Replica replica;            // seat-shared: the remote client's connection (seat 0's: one per connection)
bool    predictOff = false; // seat-shared: vr_geomod_net predict 0 (the test's red run: the compiled world predicted)

void resetReplica()
{
    replica = Replica{};
}
mem::Reset clientStateReset{"geomod net replica", mem::ResetEvent::ClientState, mem::ResetPhase::State, &resetReplica}; // seat-shared: a registration

[[nodiscard]] bool isReplica()
{
    return !sv.active && cls.state == ca_connected && cl.worldmodel && !cls.demoplayback;
}

// A replay's pieces undone: those it made removed, those it removed made again (their ids), the boxes as before.
void undo(const brushes::Journal& j, const za::Vector<glm::dvec3>& boxesBefore)
{
    brushes::setReplica(true);
    for (za::SizeT i = j.made.size(); i > 0; --i)
    {
        (void)brushes::remove(j.made[i - 1].id);
    }
    for (const brushes::Brush& b : j.removed)
    {
        (void)brushes::create(b, b.id);
    }
    geomod::setBoxes(boxesBefore);
    brushes::setReplica(false);
}

void throwRubble(const Rubble& r)
{
    if (r.on && r.drill)
    {
        drillfx::carved(r.at, r.normal, r.radius, r.texture, r.seed); // (its own settings: vr_drill_fx)
        return;
    }
    if (!r.on || vr_geomod_rubble.value == 0.f)
    {
        return;
    }
    rubble::spawn(r.texture, r.at, r.normal, r.radius, rubble::countFor(r.texture, r.radius), r.seed);
}

void ask(za::U32 seq)
{
    MSG_WriteByte(&cls.message, clc_stringcmd);
    MSG_WriteString(&cls.message, va("vr_geomod_resend %u", seq));
}

// Pieces as they are: those the server removed gone, its pieces made with its ids, the boxes its (a promote's box with
// them).
void applyAsIs(const Op& op)
{
    brushes::Journal j;
    brushes::setReplica(true);
    brushes::setJournal(&j);
    for (const int id : op.removed)
    {
        (void)brushes::remove(id);
    }
    for (const brushes::Brush& b : op.made)
    {
        (void)brushes::create(b, b.id);
    }
    brushes::setJournal(nullptr);
    brushes::setReplica(false);
    if (op.kind == Kind::Loaded)
    {
        geomod::setBoxes(op.boxes);
        ++replica.loaded;
    }
    else if (op.kind == Kind::Promote)
    {
        za::Vector<glm::dvec3> boxes = geomod::boxList();
        boxes.pushBack(op.lo);
        boxes.pushBack(op.hi);
        geomod::setBoxes(boxes);
    }
    za::Vector<int> removed;
    for (const brushes::Brush& b : j.removed)
    {
        removed.pushBack(b.id);
    }
    const za::U32 sum = checksum(j.made, removed);
    Con_Printf("geomodnet: record %u's pieces taken as they are (%d made, %d removed): checksum %08x, %s\n",
               op.seq,
               static_cast<int>(j.made.size()),
               static_cast<int>(removed.size()),
               sum,
               sum == op.sum ? "the server's" : "NOT the server's");
    if (op.reply && replica.mismatchedSeq == op.seq && !replica.mismatched.empty())
    {
        sayDifference(op.seq, replica.mismatched, j.made); // (xplatmath: where this machine's replay parted)
        replica.mismatched.clear();
    }
}

// An edit made again here; its checksum not the server's: undone and its pieces asked for (the records after it wait).
void replay(const Op& op)
{
    const za::Vector<glm::dvec3> before = geomod::boxList();
    brushes::Journal             j;
    j.ids   = op.ids;
    bool ok = true;
    brushes::setReplica(true);
    brushes::setJournal(&j);
    switch (op.kind)
    {
        case Kind::Promote:
        {
            geomod::PromoteStats st;
            ok = geomod::promote(op.lo, op.hi, st);
            break;
        }
        case Kind::Cut:
        {
            deform::WorldCarveStats st;
            ok = deform::carveWorld(op.shape, 1, st, false, true, &op.facets) && st.made >= 0;
            break;
        }
        case Kind::Merge:
            (void)blastcarve::mergeIn(op.lo, op.hi);
            break;
        case Kind::CutMerge:
        {
            const progs::ServerVm vm; // (as carveWorld's cut)
            int                   made = 0;
            ok                         = hull::carvedWorldModel() != nullptr;
            if (ok)
            {
                // (carveislands: the islands the cut takes away fall as this client's own debris, as its rubble)
                (void)blastcarve::cutMergeIn(op.shape, op.facets, made, replica.live);
                ok = made >= 0;
            }
            break;
        }
        case Kind::Loaded:
            break;
    }
    brushes::setJournal(nullptr);
    brushes::setReplica(false);
    za::Vector<int> removed;
    for (const brushes::Brush& b : j.removed)
    {
        removed.pushBack(b.id);
    }
    za::U32 sum = checksum(j.made, removed);
    if (replica.forceMismatch)
    {
        sum ^= 0x5a5a5a5au; // (vr_geomod_net mismatch: the test's fallback)
        replica.forceMismatch = false;
    }
    ++replica.replayed;
    const bool match = ok && sum == op.sum;
    if (replica.live && (!op.rubble.drill || match))
    {
        throwRubble(op.rubble);
    }
    if (match)
    {
        return;
    }
    ++replica.mismatches;
    Con_Printf(
        "geomodnet: record %u made otherwise here (checksum %08x, the server's %08x; %d pieces made, the "
        "server's %d): undone, its pieces asked for\n",
        op.seq,
        sum,
        op.sum,
        static_cast<int>(j.made.size()),
        static_cast<int>(op.ids.size()));
    replica.mismatched    = j.made;
    replica.mismatchedSeq = op.seq;
    undo(j, before);
    replica.waiting   = true;
    replica.waitDrill = replica.live && op.rubble.on && op.rubble.drill;
    replica.waitSeq   = op.seq;
    ask(op.seq);
}

void process(Op&& op)
{
    if (op.seq < replica.expect)
    {
        return; // (had: another seat's copy)
    }
    replica.expect = op.seq + 1;
    if (op.asIs)
    {
        applyAsIs(op);
        return;
    }
    replay(op);
}

void handle(Op&& op)
{
    if (op.reply)
    {
        if (!replica.waiting || op.seq != replica.waitSeq)
        {
            return;
        }
        applyAsIs(op);
        if (replica.waitDrill)
        {
            throwRubble(op.rubble);
            replica.waitDrill = false;
        }
        ++replica.answers;
        replica.waiting     = false;
        za::Vector<Op> held = static_cast<za::Vector<Op>&&>(replica.held);
        replica.held.clear();
        for (Op& h : held)
        {
            if (replica.waiting)
            {
                replica.held.pushBack(static_cast<Op&&>(h));
                continue;
            }
            process(static_cast<Op&&>(h));
        }
        return;
    }
    if (replica.waiting)
    {
        // History queued behind a mismatch may only be processed after the live marker.
        if (!replica.live && op.rubble.drill)
        {
            op.rubble.on = false;
        }
        replica.held.pushBack(static_cast<Op&&>(op));
        return;
    }
    process(static_cast<Op&&>(op));
}

void keep(Op& op, const brushes::Journal& j)
{
    for (const brushes::Brush& b : j.made)
    {
        if (geomod::isWorldPiece(b.group))
        {
            op.made.pushBack(b);
        }
    }
    for (const brushes::Brush& b : j.removed)
    {
        if (geomod::isWorldPiece(b.group))
        {
            op.removed.pushBack(b.id);
        }
    }
}

constexpr za::SizeT none    = ~za::SizeT{0};
za::SizeT           lastCut = none; // seat-shared: the server's last cut record (its rubble noted after it)

// vr_geomod_replica: a remote client replays the carves (its signon's ask): its records from the first.
void replica_f()
{
    if (cmd_source != src_client || !sv.active || !host_client)
    {
        return;
    }
    const int slot = static_cast<int>(host_client - svs.clients);
    if (slot < 0 || slot >= maxSlots || slot == progs::hostSlot())
    {
        return;
    }
    server.slots[slot]         = Slot{};
    server.slots[slot].replica = true;
}

// vr_geomod_resend <record>: a replica's replay came out otherwise: that record's pieces as they are.
void resend_f()
{
    if (cmd_source != src_client || !sv.active || !host_client || Cmd_Argc() < 2)
    {
        return;
    }
    const int       slot = static_cast<int>(host_client - svs.clients);
    const za::SizeT seq  = static_cast<za::SizeT>(Q_atoi(Cmd_Argv(1)));
    if (slot < 0 || slot >= maxSlots || !server.slots[slot].replica || seq >= server.history.size())
    {
        return;
    }
    encode(server.history[seq].op, true, true, server.slots[slot].answers);
    Con_DPrintf("geomodnet: record %d's pieces sent to slot %d as they are\n", static_cast<int>(seq), slot);
}

// vr_geomod_net <hash | stats | mismatch | predict 0/1>: the carved world's pieces' hash (the server's, a replica's),
// the records sent and the world pieces sent or held back as entities (each slot's), a replica's replays; mismatch: the
// next replay's checksum made wrong (the fallback's test); predict 0: a replica's prediction and traces meet the
// compiled world (the test's red run); aim x y z yaw: this client's own aiming traces 256 along the yaw from x y z
// (geomodcltrace: how far the map as compiled lets a line go, the teleport's box and the crosshair's point as they
// trace it, a hand's line: worldtrace's, through the carved world).
QVR_DEBUG_CMD void net_f()
{
    const char* what = Cmd_Argc() > 1 ? Cmd_Argv(1) : "stats";
    if (!q_strcasecmp(what, "predict"))
    {
        predictOff = Cmd_Argc() > 2 && Q_atoi(Cmd_Argv(2)) == 0;
        Con_Printf("geomodnet: the prediction and the client's traces meet the carved world: %s\n",
                   predictOff ? "off" : "on");
        return;
    }
    if (!q_strcasecmp(what, "aim"))
    {
        if (Cmd_Argc() < 6 || !cl.worldmodel)
        {
            Con_Printf("vr_geomod_net aim <x> <y> <z> <yaw>: needs a map\n");
            return;
        }
        constexpr float reach = 256.f;
        const float     yaw   = glm::radians(Q_atof(Cmd_Argv(5)));
        const glm::vec3 from{Q_atof(Cmd_Argv(2)), Q_atof(Cmd_Argv(3)), Q_atof(Cmd_Argv(4))};
        const glm::vec3 to = from + glm::vec3{za::cos(yaw), za::sin(yaw), 0.f} * reach;
        trace_t         compiled;
        ZA_MEMSET(&compiled, 0, sizeof(compiled));
        compiled.fraction = 1.f;
        compiled.allsolid = true;
        vec3_t a{from.x, from.y, from.z}, b{to.x, to.y, to.z};
        VectorCopy(b, compiled.endpos);
        SV_RecursiveHullCheck(cl.worldmodel->hulls, 0, 0.f, 1.f, a, b, &compiled);
        // (vr_teleport.cpp's box and vr_crosshair.cpp's point, by worldtrace::move as they call it)
        const auto  tele  = worldtrace::move(from, {-6.f, -6.f, -12.f}, {6.f, 6.f, 12.f}, to, MOVE_NORMAL);
        const auto  xhair = worldtrace::move(from, glm::vec3{0.f}, glm::vec3{0.f}, to, MOVE_NOMONSTERS);
        const float hand  = worldtrace::line(from, to);
        Con_Printf("geomodnet_aim: compiled=%.1f tele=%.1f xhair=%.1f hand=%.1f boxes=%d\n",
                   static_cast<double>(compiled.fraction * reach),
                   static_cast<double>(tele ? tele->fraction * reach : -1.f),
                   static_cast<double>(xhair ? xhair->fraction * reach : -1.f),
                   static_cast<double>(hand * reach),
                   geomod::boxCount());
        return;
    }
    if (!q_strcasecmp(what, "mismatch"))
    {
        replica.forceMismatch = true;
        Con_Printf("geomodnet: the next replay's checksum made wrong\n");
        return;
    }
    if (!q_strcasecmp(what, "dump"))
    {
        dumpTo(Cmd_Argc() > 2 ? Cmd_Argv(2) : "geomod_dump.txt");
        return;
    }
    if (!q_strcasecmp(what, "xplat"))
    {
        sayXplat(Cmd_Argc() > 2 ? Cmd_Argv(2) : "-");
        return;
    }
    if (!q_strcasecmp(what, "hash"))
    {
        int           pieces = 0;
        const za::U32 h      = worldHash(pieces);
        Con_Printf("geomodnet_hash: side=%s pieces=%d boxes=%d hash=%08x records=%d\n",
                   sv.active ? "server" : "replica",
                   pieces,
                   geomod::boxCount(),
                   h,
                   sv.active ? static_cast<int>(server.history.size()) : static_cast<int>(replica.expect));
        return;
    }
    if (sv.active)
    {
        const int n = za::min(svs.maxclients, maxSlots);
        for (int i = 0; i < n; ++i)
        {
            const Slot& s = server.slots[i];
            if (!svs.clients[i].active)
            {
                continue;
            }
            Con_Printf("geomodnet_stats: slot=%d replica=%d records=%d/%d bytes=%llu pieces_sent=%d pieces_held=%d\n",
                       i,
                       s.replica ? 1 : 0,
                       s.records,
                       static_cast<int>(server.history.size()),
                       static_cast<unsigned long long>(s.bytes),
                       s.piecesSent,
                       s.piecesHidden);
        }
        return;
    }
    Con_Printf(
        "geomodnet_stats: replica records=%u replayed=%d mismatches=%d answers=%d loaded=%d waiting=%d held=%d "
        "bytes=%llu live=%d rubble=%d\n",
        replica.expect,
        replica.replayed,
        replica.mismatches,
        replica.answers,
        replica.loaded,
        replica.waiting ? 1 : 0,
        static_cast<int>(replica.held.size()),
        static_cast<unsigned long long>(replica.bytes),
        replica.live ? 1 : 0,
        rubble::thrownCount());
}

} // namespace

// ---------------------------------------------------------------------------------------------------------------------

Recorder::Recorder() : on(recordsHere() && !server.recording)
{
    if (on)
    {
        server.recording = true;
        lastCut          = none;
        brushes::setJournal(&j);
    }
}

Recorder::~Recorder()
{
    if (on)
    {
        brushes::setJournal(nullptr);
        server.recording = false;
    }
}

void Recorder::promote(const glm::dvec3& lo, const glm::dvec3& hi, const brushes::Journal& made)
{
    if (!on)
    {
        return;
    }
    Op op;
    op.kind = Kind::Promote;
    op.lo   = lo;
    op.hi   = hi;
    keep(op, made);
    keep(op, j);
    commit(static_cast<Op&&>(op));
}

void Recorder::cut(const deform::Carve& s, const za::Vector<deform::FacetPlane>& facets)
{
    if (!on)
    {
        return;
    }
    Op op;
    op.kind   = Kind::Cut;
    op.shape  = s;
    op.facets = facets;
    keep(op, j);
    if (op.made.empty() && op.removed.empty())
    {
        return; // (Path 1's chunks alone: no world piece)
    }
    commit(static_cast<Op&&>(op));
    lastCut = server.history.size() - 1;
}

void Recorder::cutMerge(const deform::Carve& s, const za::Vector<deform::FacetPlane>& facets)
{
    if (!on)
    {
        return;
    }
    Op op;
    op.kind   = Kind::CutMerge;
    op.shape  = s;
    op.facets = facets;
    keep(op, j);
    if (op.made.empty() && op.removed.empty())
    {
        return; // (Path 1's chunks alone: no world piece)
    }
    commit(static_cast<Op&&>(op));
    lastCut = server.history.size() - 1;
}

void Recorder::merge(const glm::dvec3& lo, const glm::dvec3& hi)
{
    if (!on)
    {
        return;
    }
    Op op;
    op.kind = Kind::Merge;
    op.lo   = lo;
    op.hi   = hi;
    keep(op, j);
    if (op.made.empty() && op.removed.empty())
    {
        return;
    }
    commit(static_cast<Op&&>(op));
}

void noteRubble(const char* texture, const glm::vec3& at, const glm::vec3& normal, float radius, za::U32 seed, bool drill)
{
    if (!recordsHere() || lastCut >= server.history.size())
    {
        return;
    }
    Record& r         = server.history[lastCut];
    r.op.rubble.on    = true;
    r.op.rubble.drill = drill;
    q_strlcpy(r.op.rubble.texture, texture, sizeof(r.op.rubble.texture));
    r.op.rubble.at     = at;
    r.op.rubble.normal = normal;
    r.op.rubble.radius = radius;
    r.op.rubble.seed   = seed;
    r.wire.clear(); // (made again with it, if not sent yet)
    lastCut = none;
}

void noteLoaded()
{
    if (!recordsHere())
    {
        return;
    }
    Op op;
    op.kind  = Kind::Loaded;
    op.asIs  = true;
    op.boxes = geomod::boxList();
    brushes::forEach([&](const brushes::Brush& b)
    {
        if (geomod::isWorldPiece(b.group))
        {
            op.made.pushBack(b);
        }
    });
    if (op.made.empty() && op.boxes.empty())
    {
        return;
    }
    commit(static_cast<Op&&>(op));
}

void serverFrame()
{
    if (!sv.active || (!geomod::enabled() && server.history.empty()))
    {
        return; // (the destructible world off and nothing carved, nor loaded carved: no QVR_SVC_GEOMOD at all)
    }
    const int n = za::min(svs.maxclients, maxSlots);
    for (int i = 0; i < n; ++i)
    {
        client_t* c = svs.clients + i;
        Slot&     s = server.slots[i];
        if (!c->active)
        {
            if (s.replica)
            {
                s = Slot{};
            }
            continue;
        }
        if (!s.replica)
        {
            continue;
        }
        if (!s.live && s.answers.empty() && s.next >= server.history.size() && c->message.cursize + 8 < messageRoom)
        {
            Writer w; // (its history all written)
            head(w, Msg::Live);
            SZ_Write(&c->message, w.b.data(), static_cast<int>(w.b.size()));
            s.live = true;
        }
        int budget = frameBytes;
        while (budget > 0 && c->message.cursize < messageRoom)
        {
            const za::Vector<za::U8>* blob   = nullptr;
            const bool                answer = !s.answers.empty();
            if (answer)
            {
                blob = &s.answers[0];
            }
            else if (s.next < server.history.size())
            {
                Record& r = server.history[s.next];
                if (r.wire.empty())
                {
                    encode(r.op, r.op.asIs, false, r.wire);
                }
                blob = &r.wire[s.part];
            }
            if (!blob)
            {
                break;
            }
            const int len = static_cast<int>(blob->size());
            if (c->message.cursize + len > c->message.maxsize - 64)
            {
                break;
            }
            SZ_Write(&c->message, blob->data(), len);
            budget -= len;
            s.bytes += static_cast<za::U64>(len);
            if (answer)
            {
                s.answers.erase(s.answers.begin());
            }
            else if (++s.part >= server.history[s.next].wire.size())
            {
                s.part = 0;
                ++s.next;
                ++s.records;
            }
        }
    }
}

bool hiddenFrom(const edict_t* ent, int slot)
{
    if (slot < 0 || slot >= maxSlots || geomod::boxCount() == 0 || !ent->v.model)
    {
        return false;
    }
    const brushes::Brush* b = brushes::find(brushes::ofModel(PR_GetString(ent->v.model)));
    if (!b || !geomod::isWorldPiece(b->group))
    {
        return false;
    }
    Slot& s = server.slots[slot];
    if (s.replica)
    {
        ++s.piecesHidden;
        return true;
    }
    ++s.piecesSent;
    return false;
}

void parse()
{
    const int start = msg_readcount;
    const Msg m     = static_cast<Msg>(MSG_ReadByte());
    switch (m)
    {
        case Msg::Op:
        {
            Op op;
            readEdit(op);
            const int n = MSG_ReadShort();
            for (int i = 0; i < n && !msg_badread; ++i)
            {
                op.ids.pushBack(MSG_ReadShort());
            }
            op.sum = static_cast<za::U32>(MSG_ReadLong());
            readRubble(op.rubble);
            if (!msg_badread && isReplica())
            {
                handle(static_cast<Op&&>(op));
            }
            break;
        }
        case Msg::Begin:
        {
            Op op;
            readEdit(op);
            op.asIs     = true;
            op.reply    = MSG_ReadByte() != 0;
            const int r = MSG_ReadShort();
            for (int i = 0; i < r && !msg_badread; ++i)
            {
                op.removed.pushBack(MSG_ReadShort());
            }
            (void)MSG_ReadShort(); // piece count on the wire (End closes the record)
            op.sum = static_cast<za::U32>(MSG_ReadLong());
            readRubble(op.rubble);
            replica.incoming  = static_cast<Op&&>(op);
            replica.receiving = true;
            break;
        }
        case Msg::Boxes:
        {
            const za::U32 seq = static_cast<za::U32>(MSG_ReadLong());
            const int     n   = MSG_ReadByte();
            for (int i = 0; i < n * 2 && !msg_badread; ++i)
            {
                const glm::dvec3 v = readVec();
                if (replica.receiving && seq == replica.incoming.seq)
                {
                    replica.incoming.boxes.pushBack(v);
                }
            }
            break;
        }
        case Msg::Pieces:
        {
            const za::U32 seq = static_cast<za::U32>(MSG_ReadLong());
            const int     n   = MSG_ReadByte();
            for (int i = 0; i < n && !msg_badread; ++i)
            {
                brushes::Brush b = readBrush();
                if (replica.receiving && seq == replica.incoming.seq)
                {
                    replica.incoming.made.pushBack(b);
                }
            }
            break;
        }
        case Msg::End:
        {
            const za::U32 seq = static_cast<za::U32>(MSG_ReadLong());
            if (replica.receiving && seq == replica.incoming.seq)
            {
                replica.receiving = false;
                Op op             = static_cast<Op&&>(replica.incoming);
                replica.incoming  = Op{};
                if (isReplica() && !msg_badread)
                {
                    handle(static_cast<Op&&>(op));
                }
            }
            break;
        }
        case Msg::Live:
            replica.live = true;
            break;
        default:
            Host_Error("QVR_SVC_GEOMOD: unknown message %d", static_cast<int>(m));
    }
    replica.bytes += static_cast<za::U64>(msg_readcount - start + 2);
}

void ask()
{
    if (cls.demoplayback || sv.active || CL_SeatIndex() != 0 || !(cl.protocolflags & PRFL_QUAKEVR))
    {
        return;
    }
    MSG_WriteByte(&cls.message, clc_stringcmd);
    MSG_WriteString(&cls.message, "vr_geomod_replica"); // (always: the server's vr_geomod decides whether it carves)
    if (geomod::enabled())
    {
        geomod::prepare(); // (geomodperf2: its map's classification on the pool now, not in the first replayed carve)
    }
}

void addToScene()
{
    if (!isReplica() || geomod::boxCount() == 0)
    {
        return;
    }
    // (the entities' room made first: the scene keeps pointers to them)
    za::SizeT ids = 0;
    brushes::forEach([&](const brushes::Brush& b) { ids = za::max(ids, static_cast<za::SizeT>(b.id)); });
    if (replica.ents.size() < ids)
    {
        replica.ents.resize(ids);
    }
    brushes::forEach([&](const brushes::Brush& b)
    {
        qmodel_t* model = nullptr;
        glm::vec3 origin{0.f};
        if (!geomod::isWorldPiece(b.group) || cl_numvisedicts >= MAX_VISEDICTS || brushes::inGroup(b.id) ||
            !brushes::modelOf(b.id, model, origin))
        {
            return;
        }
        entity_t& e = replica.ents[static_cast<za::SizeT>(b.id - 1)];
        if (e.model != model)
        {
            ZA_MEMSET(&e, 0, sizeof(e));
        }
        e.model    = model;
        e.colormap = vid.colormap;
        e.alpha    = ENTALPHA_DEFAULT;
        e.scale    = ENTSCALE_DEFAULT;
        for (int i = 0; i < 3; ++i)
        {
            e.origin[i] = origin[i];
            e.angles[i] = 0.f;
        }
        cl_visedicts[cl_numvisedicts++] = &e;
    });
    // geomodcap2: the groups (a cell's world pieces as one model, at the origin), made here as the host makes them
    za::SizeT groups = 0;
    brushes::forEachGroupModel([&](qmodel_t*) { ++groups; });
    if (replica.groupEnts.size() < groups)
    {
        replica.groupEnts.resize(groups);
    }
    za::SizeT k = 0;
    brushes::forEachGroupModel([&](qmodel_t* model)
    {
        if (cl_numvisedicts >= MAX_VISEDICTS || k >= replica.groupEnts.size())
        {
            return;
        }
        entity_t& e = replica.groupEnts[k++];
        if (e.model != model)
        {
            ZA_MEMSET(&e, 0, sizeof(e));
        }
        e.model                         = model;
        e.colormap                      = vid.colormap;
        e.alpha                         = ENTALPHA_DEFAULT;
        e.scale                         = ENTSCALE_DEFAULT;
        cl_visedicts[cl_numvisedicts++] = &e;
    });
}

bool clientTrace(const float* start, const float* mins, const float* maxs, const float* end, trace_t& trace)
{
    return !sv.active && worldTrace(start, mins, maxs, end, trace);
}

thread_local za::Vector<int> nearBrushes; // seat-shared: each grid lighting worker also traces the carved world

bool worldTraceMeetsPieces()
{
    return !(predictOff && !sv.active);
}

bool worldTrace(const float* start, const float* mins, const float* maxs, const float* end, trace_t& trace)
{
    if (geomod::boxCount() == 0 || (predictOff && !sv.active))
    {
        return false;
    }
    trace_t t;
    ZA_MEMSET(&t, 0, sizeof(t));
    if (!VR_GeomodClipWorld(start, mins, maxs, end, &t, false))
    {
        return false;
    }
    // The pieces (each a convex brush: its model's planes and bevels), the nearest taken as SV_ClipToLinks takes them.
    const glm::vec3 s{start[0], start[1], start[2]}, e{end[0], end[1], end[2]};
    const glm::vec3 mn{mins[0], mins[1], mins[2]}, mx{maxs[0], maxs[1], maxs[2]};
    const glm::vec3 lo = glm::min(s, e) + mn - 1.f, hi = glm::max(s, e) + mx + 1.f;
    const auto      piece = [&](const brushes::Brush& b)
    {
        qmodel_t* m = nullptr;
        glm::vec3 o{0.f};
        if (!geomod::isWorldPiece(b.group) || geomod::isGhostPiece(b.group) || !brushes::modelOf(b.id, m, o))
        {
            return;
        }
        for (int i = 0; i < 3; ++i)
        {
            if (m->mins[i] + o[i] > hi[i] || m->maxs[i] + o[i] < lo[i])
            {
                return;
            }
        }
        trace_t pt;
        if (!brushes::clipBox(m, s - o, mn, mx, e - o, pt))
        {
            return;
        }
        for (int i = 0; i < 3; ++i)
        {
            pt.endpos[i] += o[i];
        }
        if (pt.allsolid || pt.startsolid || pt.fraction < t.fraction)
        {
            const bool was = t.startsolid;
            t              = pt;
            t.startsolid   = t.startsolid || was;
        }
    };
    // (geomoddraw: the brushes whose cells meet the line's box, in the registry's order -- every brush's, as before,
    // when the index is not this world's. His 300-blast e1m1: each of the hands' finger lines went through every
    // piece, 1.2 ms a frame of "hand walls")
    const cells::DynIndex& index = cells::brushIndex();
    if (index.world && index.world == cells::grid().world)
    {
        cells::listIn(index, lo, hi, nearBrushes);
        for (const int id : nearBrushes)
        {
            if (const brushes::Brush* b = brushes::find(id))
            {
                piece(*b);
            }
        }
    }
    else
    {
        brushes::forEach(piece);
    }
    trace = t;
    return true;
}

void registerCommands()
{
    Cmd_AddCommand_ClientCommand("vr_geomod_replica", replica_f);
    Cmd_AddCommand_ClientCommand("vr_geomod_resend", resend_f);
    Cmd_AddCommand("vr_geomod_net", net_f);
}

} // namespace qvr::geomodnet

// ---------------------------------------------------------------------------------------------------------------------
// The engine's hooks.

extern "C" int VR_GeomodHiddenFrom(const edict_t* ent, const edict_t* clent)
{
    if (!clent || !sv.active)
    {
        return 0;
    }
    return qvr::geomodnet::hiddenFrom(ent, NUM_FOR_EDICT(const_cast<edict_t*>(clent)) - 1) ? 1 : 0;
}

extern "C" void VR_GeomodNetAsk(void)
{
    qvr::geomodnet::ask();
}
