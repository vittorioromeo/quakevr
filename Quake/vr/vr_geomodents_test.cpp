// vr_geomodents_test.cpp -- the static brush entities' carve self-test (geomodents; vr_geomod.hpp "Static brush
// entities"; Misc/quakevr/geomodents_test.sh). vr_geomodents_test <phase> <submodel> on a map you host, vr_geomod 1,
// ending on "geomodents_<phase>: N passed, M failed". The entity is the one whose model is *<submodel>; its probe: a
// line from outside its thinnest side to the middle of its bounds.
//   carve     -- a static func_wall: on the list, blocking the probe; a sphere (r 24) carved at its middle makes pieces
//                of its own (its group, its own textures), the probe then passes the hole, its brushes outside the box
//                still block (its own clip), and the client draws it as the world (its faces give way in the box).
//   ghost     -- a func_illusionary: carved, its pieces are ghosts (never solid), none solid.
//   untouched -- one not on the list (a targetname): the same carve leaves it whole: no pieces, the probe blocked.
//   after     -- after a save's load: the pieces the last carve or ghost phase counted, the probe through the hole.
//   nav       -- (after a carve and vr_nav_settle) the navmesh's tiles it reached rebuilt with the entity's carved
//                brushes replaced by their pieces, as the world's (geomodwaterfix).
//   remove    -- its edict freed as QC's remove does: at the next server frame its pieces go too.

#include "vr_carve_observations.hpp"
#include "q_types.h"
#include "Zancle/Math/Abs.hpp"
#include <stdlib.h>
#include <string.h>
#include <glm/vec3.hpp>
#include <glm/geometric.hpp>
#include "common.h"
#include "mathlib.h"
#include "cmd.h"
#include "progs.h"
#include "server.h"
#include "console.h"
#include "world.h"
#include "gl_model.h"
#include "strl_fn.h"
#include "Zancle/Math/MinMax.hpp"
#include "vr_api_render.h"
#include "vr_brushes.hpp"
#include "vr_deform.hpp"
#include "vr_geomod.hpp"
#include "vr_hull.hpp"
#include "vr_nav.hpp"
#include "vr_progs.hpp"
#include "vr_testkit.hpp"
#include "vr_geomodents_test.hpp"
#include "cvars/vr_cvars_misc_g.hpp"

namespace qvr::geomodents
{

namespace
{

// The last carve's or ghost phase's pieces (after's: the same after a load). The server's test, not a player's.
int lastPieces = -1; // seat-shared: the server's test entity
int lastGhosts = -1; // seat-shared: the server's test entity

// The edict whose model is *sub (0: none: made static, or removed).
[[nodiscard]] int edictOf(int sub)
{
    for (int e = 1; e < qcvm->num_edicts; ++e)
    {
        const edict_t* ed  = EDICT_NUM(e);
        const int      idx = static_cast<int>(ed->v.modelindex);
        if (!ed->free && idx > 0 && idx < MAX_MODELS && sv.models[idx] && sv.models[idx]->name[0] == '*' &&
            atoi(sv.models[idx]->name + 1) == sub)
        {
            return e;
        }
    }
    return 0;
}

// The side the probes come from (-1, 1: the first whose probe meets the entity first), and the edge probe's result
// before the carve (its entity, its fraction; -2: none made).
double lastDir  = -1.0; // seat-shared: the server's test entity
int    edgeNum  = -2;   // seat-shared: the server's test entity
float  edgeFrac = 1.f;  // seat-shared: the server's test entity

// The probe: from outside the thinnest side of *sub's largest solid brush (a fence or a frame has holes in its bounds'
// middle) (the side `lastDir`) to its middle (offset `side` along its longest).
void probe(int sub, double side, glm::dvec3& from, glm::dvec3& to, double& halfLong)
{
    const dmodel_t& m = sv.worldmodel->submodels[sub];
    glm::dvec3      lo{m.mins[0], m.mins[1], m.mins[2]}, hi{m.maxs[0], m.maxs[1], m.maxs[2]};
    int             first = 0, count = 0;
    double          most = -1.0;
    if (hull::subSolids(sub, first, count))
    {
        for (int i = first; i < first + count; ++i)
        {
            glm::dvec3       blo{}, bhi{};
            const glm::dvec3 s = hull::worldSolidBounds(i, blo, bhi) ? bhi - blo : glm::dvec3{0.0};
            if (s.x * s.y * s.z > most)
            {
                most = s.x * s.y * s.z;
                lo   = blo;
                hi   = bhi;
            }
        }
    }
    const glm::dvec3 size = hi - lo;
    int              thin = 0, wide = 0;
    for (int a = 1; a < 3; ++a)
    {
        thin = size[a] < size[thin] ? a : thin;
        wide = size[a] > size[wide] ? a : wide;
    }
    to = (lo + hi) * 0.5;
    to[wide] += side;
    from = to;
    from[thin] += lastDir * (size[thin] * 0.5 + 24.0);
    halfLong = size[wide] * 0.5;
}

[[nodiscard]] trace_t line(const glm::dvec3& a, const glm::dvec3& b)
{
    vec3_t s{static_cast<float>(a.x), static_cast<float>(a.y), static_cast<float>(a.z)};
    vec3_t e{static_cast<float>(b.x), static_cast<float>(b.y), static_cast<float>(b.z)};
    vec3_t z{0.f, 0.f, 0.f};
    return SV_Move(s, z, z, e, MOVE_NOMONSTERS, progs::placementPlayer(Cmd_LocalSeat()));
}

[[nodiscard]] int numOf(const trace_t& tr)
{
    return tr.ent ? NUM_FOR_EDICT(tr.ent) : -1;
}

// A sphere carved at *sub's middle.
int carveAt(int sub)
{
    glm::dvec3 from{}, to{};
    double     half = 0.0;
    probe(sub, 0.0, from, to, half);
    deform::Carve s;
    s.kind = deform::ShapeKind::Sphere;
    s.a = s.b = to;
    s.radius  = 24.0;
    deform::WorldCarveStats st;
    return deform::carveWorld(s, 1, st) ? st.made : -1;
}

// Whether `tex` is one of *sub's own surfaces' textures.
[[nodiscard]] bool ownTexture(int sub, const char* tex)
{
    const qmodel_t* w = sv.worldmodel;
    const dmodel_t& m = w->submodels[sub];
    for (int i = 0; i < m.numfaces; ++i)
    {
        const msurface_t& s = w->surfaces[m.firstface + i];
        const int         t = s.texinfo ? s.texinfo->texnum : -1;
        if (t >= 0 && t < w->numtextures && w->textures[t] && !q_strcasecmp(w->textures[t]->name, tex))
        {
            return true;
        }
    }
    return false;
}

// The edge probe (near the end of its longest side, past the carve's box) now: its entity and fraction; false: the
// entity is too short for one.
bool edgeProbe(int sub, int& num, float& frac)
{
    glm::dvec3 from{}, to{};
    double     half = 0.0;
    probe(sub, 0.0, from, to, half);
    if (half - 8.0 <= 48.0)
    {
        return false;
    }
    probe(sub, half - 8.0, from, to, half);
    const trace_t edge = line(from, to);
    num                = numOf(edge);
    frac               = edge.fraction;
    return true;
}

// The probe through the hole passes (nothing met up to the middle); past the box its brushes still block as before.
void checkHole(testkit::Tally& t, const char* name, int sub)
{
    glm::dvec3 from{}, to{};
    double     half = 0.0;
    probe(sub, 0.0, from, to, half);
    const trace_t through = line(from, to);
    char          what[160];
    q_snprintf(what, sizeof(what), "the probe passes the hole (fraction %.3f, met %d)", through.fraction, numOf(through));
    t.check(through.fraction >= 1.f, name, what);
    int   num  = 0;
    float frac = 1.f;
    if (edgeNum != -2 && edgeProbe(sub, num, frac))
    {
        q_snprintf(what,
                   sizeof(what),
                   "past the box it blocks as before (met %d at %.3f; before %d at %.3f)",
                   num,
                   frac,
                   edgeNum,
                   edgeFrac);
        t.check(num == edgeNum && za::abs(frac - edgeFrac) < 0.01f && frac < 1.f, name, what);
    }
}

QVR_DEBUG_CMD void test_f()
{
    const char* phase = Cmd_Argc() > 1 ? Cmd_Argv(1) : "";
    const int   sub   = Cmd_Argc() > 2 ? atoi(Cmd_Argv(2)) : 0;
    char        name[64];
    q_snprintf(name, sizeof(name), "geomodents_%s", phase);
    testkit::Tally t;
    if (!sv.active || !progs::placementPlayer(Cmd_LocalSeat()) || !geomod::enabled() || !sv.worldmodel || sub <= 0 ||
        sub >= sv.worldmodel->numsubmodels)
    {
        Con_Printf(
            "vr_geomodents_test carve|race|ghost|untouched|after|nav|remove <submodel>: a game you host, vr_geomod 1\n");
        t.check(false, name, "no hosted game with vr_geomod 1, or no such submodel");
        t.verdict(name);
        return;
    }
    const progs::ServerVm vm;
    const int             num = edictOf(sub);
    glm::dvec3            from{}, to{};
    double                half = 0.0;
    probe(sub, 0.0, from, to, half);
    char what[160];
    int  pieces = 0, ghosts = 0;
    if (!strcmp(phase, "carve") || !strcmp(phase, "untouched"))
    {
        const bool      carve = !strcmp(phase, "carve");
        const dmodel_t& m     = sv.worldmodel->submodels[sub];
        // (the side whose probe starts in the open and meets it first: a wall flush against the map's, or set in a
        // niche, on one side is probed from the other)
        for (const double dir : {-1.0, 1.0})
        {
            lastDir = dir;
            probe(sub, 0.0, from, to, half);
            const trace_t tr = line(from, to);
            if (numOf(tr) == num && !tr.startsolid)
            {
                break;
            }
        }
        edgeNum = edgeProbe(sub, edgeNum, edgeFrac) ? edgeNum : -2;
        Con_Printf("geomodents: *%d bounds (%.0f %.0f %.0f)-(%.0f %.0f %.0f), probe (%.0f %.0f %.0f) -> (%.0f %.0f %.0f)\n",
                   sub,
                   m.mins[0],
                   m.mins[1],
                   m.mins[2],
                   m.maxs[0],
                   m.maxs[1],
                   m.maxs[2],
                   from.x,
                   from.y,
                   from.z,
                   to.x,
                   to.y,
                   to.z);
        const trace_t before = line(from, to);
        q_snprintf(what, sizeof(what), "*%d (edict %d) blocks the probe before (met %d)", sub, num, numOf(before));
        t.check(num > 0 && before.fraction < 1.f && numOf(before) == num, name, what);
        t.check(geomod::carvableEntity(num) == carve, name, carve ? "on the list" : "not on the list (a targetname)");
        const int made = carveAt(sub);
        geomod::entityPieces(sub, pieces, ghosts);
        q_snprintf(what, sizeof(what), "the carve made %d pieces; *%d's own: %d (ghosts %d)", made, sub, pieces, ghosts);
        t.check(made > 0 && (carve ? pieces > 0 && ghosts == 0 : pieces == 0 && ghosts == 0), name, what);
        if (carve)
        {
            int own = 0, all = 0;
            brushes::forEach([&](const brushes::Brush& b)
            {
                if (geomod::entityPieceSub(b.group) == sub && !b.faces.empty())
                {
                    ++all;
                    own += ownTexture(sub, b.faces[0].texture) || !q_strcasecmp(b.faces[0].texture, geomod::coreName) ? 1 : 0;
                }
            });
            q_snprintf(what, sizeof(what), "its pieces wear its own textures (%d of %d)", own, all);
            t.check(all > 0 && own == all, name, what);
            checkHole(t, name, sub);
            const edict_t* ed = EDICT_NUM(num);
            t.check(geomod::carvedModelDrawn(sv.models[static_cast<int>(ed->v.modelindex)],
                                             ed->v.origin,
                                             ed->v.angles,
                                             static_cast<int>(ed->v.frame),
                                             ed->alpha),
                    name,
                    "drawn as the world (its faces give way in the box)");
            const int drawn = carveobs::view().drawn(num);
            if (drawn >= 0)
                t.check(drawn == 1, name, "the client draws it as the world");
            lastPieces = pieces;
            lastGhosts = ghosts;
        }
        else
        {
            // (the world round it is pieces now: met where it was, by it or a piece on its face)
            const trace_t         after = line(from, to);
            const brushes::Brush* hit   = numOf(after) > 0 ? brushes::find(brushes::ofEntity(numOf(after))) : nullptr;
            q_snprintf(what,
                       sizeof(what),
                       "it still blocks the probe (met %d (group %x) at %.3f; before at %.3f)",
                       numOf(after),
                       hit ? static_cast<unsigned>(hit->group) : 0u,
                       after.fraction,
                       before.fraction);
            t.check(after.fraction < 1.f && za::abs(after.fraction - before.fraction) < 0.01f, name, what);
        }
    }
    else if (!strcmp(phase, "race"))
    {
        // (a blast asks whether an entity carves while another crater's pieces are being made on the pool: they read
        // the same list of the static entities, which the asking made again in place)
        probe(sub, 0.0, from, to, half);
        const bool staged = geomod::stage(to - 40.0, to + 40.0);
        t.check(staged, name, "a crater's promote under way");
        int asked = 0, no = 0;
        for (const double t0 = Sys_DoubleTime(); Sys_DoubleTime() - t0 < 0.3; ++asked)
        {
            no += geomod::carvableEntity(num) ? 0 : 1;
        }
        geomod::PromoteStats st;
        bool                 ok = false;
        while (!geomod::advance(1e9, st, ok))
        {
        }
        geomod::entityPieces(sub, pieces, ghosts);
        q_snprintf(what, sizeof(what), "asked %d times meanwhile, always carvable (%d no)", asked, no);
        t.check(asked > 0 && no == 0, name, what);
        q_snprintf(what, sizeof(what), "the entity's pieces are its own (%d, %d ghosts)", pieces, ghosts);
        t.check(ok && pieces > 0 && ghosts == 0, name, what);
    }
    else if (!strcmp(phase, "ghost"))
    {
        const int made = carveAt(sub);
        geomod::entityPieces(sub, pieces, ghosts);
        q_snprintf(what, sizeof(what), "the carve made %d pieces; *%d's: %d ghosts, %d solid", made, sub, ghosts, pieces);
        t.check(made > 0 && ghosts > 0 && pieces == 0, name, what);
        int solid = 0;
        brushes::forEach([&](const brushes::Brush& b)
        {
            const int e = geomod::entityPieceSub(b.group) == sub ? brushes::entityOf(b.id) : 0;
            solid += e > 0 && static_cast<int>(EDICT_NUM(e)->v.solid) != SOLID_NOT ? 1 : 0;
        });
        q_snprintf(what, sizeof(what), "none of its pieces is solid (%d are)", solid);
        t.check(solid == 0, name, what);
        lastPieces = pieces;
        lastGhosts = ghosts;
    }
    else if (!strcmp(phase, "after"))
    {
        geomod::entityPieces(sub, pieces, ghosts);
        q_snprintf(what, sizeof(what), "its pieces back: %d solid, %d ghosts (saved %d, %d)", pieces, ghosts, lastPieces, lastGhosts);
        t.check(pieces == lastPieces && ghosts == lastGhosts && pieces + ghosts > 0, name, what);
        if (pieces > 0)
        {
            checkHole(t, name, sub);
        }
    }
    else if (!strcmp(phase, "nav"))
    {
        // (after vr_nav_settle: the navmesh's tiles the carve reached built from the carved world, the entity's carved
        // brushes replaced by their pieces as the world's are)
        const float removed = nav::obstacles(15), rebuilt = nav::obstacles(9);
        q_snprintf(what,
                   sizeof(what),
                   "the navmesh's carve replaced %.0f of the static entities' brushes, %.0f tiles rebuilt",
                   static_cast<double>(removed),
                   static_cast<double>(rebuilt));
        t.check(removed > 0.f && rebuilt > 0.f, name, what);
    }
    else if (!strcmp(phase, "remove"))
    {
        geomod::entityPieces(sub, pieces, ghosts);
        t.check(num > 0 && pieces > 0, name, "a carved entity with pieces");
        if (num > 0)
        {
            ED_Free(EDICT_NUM(num)); // (QC's remove)
        }
        geomod::serverFrame();
        geomod::entityPieces(sub, pieces, ghosts);
        q_snprintf(what, sizeof(what), "its pieces gone with it (%d left)", pieces + ghosts);
        t.check(pieces + ghosts == 0, name, what);
    }
    else
    {
        t.check(false, name, "no such phase");
    }
    t.verdict(name);
}

} // namespace

void registerCommands()
{
    Cmd_AddCommand("vr_geomodents_test", test_f);
}

} // namespace qvr::geomodents
