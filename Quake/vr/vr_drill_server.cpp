#include "vr_connection.hpp"
#include "vr_drill_internal.hpp"
#include "q_types.h"
#include <glm/vec3.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include "q_limits.h"
#include "common.h"
#include "mathlib.h"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "vr_drill.hpp"
#include "vr_drillfx.hpp"
#include "vr_geom.hpp"
#include "vr_hand.hpp"
#include "tunables/vr_tunables_drill.hpp"
#include "progs.h"
#include "server.h"
#include "console.h"
#include "gl_model.h"
#include "host.h"
#include "vr_blastcarve.hpp"
#include "vr_blastkinds.hpp"
#include "vr_brushes.hpp"
#include "vr_geomod.hpp"
#include "vr_progs.hpp"
#include "vr_trace_server.hpp"
#include "vr_units.hpp"
#include "cvars/vr_cvars_debug.hpp"
#include "cvars/vr_cvars_misc_d.hpp"
namespace qvr::drill
{
namespace
{

constexpr float lineMostMetres = 4.f; // a hand's muzzle never farther (vr_physics.cpp weaponLineMaxMetres)
// A hand's bore (drill6, 2026-12-11: one sphere a carve round the bit's tip, as big as vr_drill_bore_radius; his
// words: the stepped hole was overthought, and too small to cut anything useful). The carve itself is a blast's
// (blastcarve::bore: promoted, solved on the job pool and made over frames).
struct Bore
{
    bool      saw{false};
    bool      hasEntry{false}; // the bit met the wall since its trigger last ran it
    glm::vec3 entry{0.f};      // ... where (the depth's zero)
    glm::vec3 way{0.f};        // ... the bit's way then
    bool      hasLast{false};  // a carve made (its centre: `last`)
    glm::vec3 last{0.f};
    double    next{0.0}; // the server time the next carve may be made (vr_drill_bore_interval)
    // drillburn s2 (his words: "it should make the same amount of holes with the same size", each only once the bit
    // was held on its spot for the material's time): the place on the wall's face the bit's line meets, and how long
    // it has been held there. Moving off it (vr_drill_hold_tolerance) or letting up starts over.
    bool      hasSpot{false};
    glm::vec3 spot{0.f};
    float     held{0.f};    // seconds on `spot`
    double    heldAt{-1e9}; // the server time it was last on it
    // vr_debug_chainsaw 2 (and vr_drill_test through): what the bit did this frame, printed when it changes.
    const char* why{nullptr};
    int         whyEnt{-1};
    int         whyFrames{0};
};
struct Pair
{
    Bore hand[2];
};
seat::PerConnection<Pair, seat::Replication::Authoritative> bores{"drill progress"};
Stats                              counts; // seat-shared: the bores' and grinds' counts (vr_drill_test)
[[nodiscard]] blastcarve::Material materialAt(const glm::vec3& at, const glm::vec3& normal, char (&tex)[16])
{
    tex[0] = 0;
    if (!geomod::textureAt(glm::dvec3{at}, glm::dvec3{normal}, tex))
    {
        return blastcarve::Material::Unknown;
    }
    return blastcarve::materialOf(tex);
}

constexpr int whyMost = 48, whyLen = 640;
char          whyLines[whyMost][whyLen]; // seat-shared: the test's line's last changes (the server's; whyDump)
int           whyCount = 0;              // seat-shared

void clearBores()
{
    for (int i = 0; i < MAX_SCOREBOARD; ++i)
        bores.get(i) = {};
    counts   = {};
    whyCount = 0;
}
mem::Reset drillReset{"drill map", mem::ResetEvent::ServerWorld, mem::ResetPhase::State, &clearBores};

// vr_debug_chainsaw 2, and the test's line: what a hand's running bit did this frame (what it rests on, the contact,
// the hold, the carve under way), a line each time that changes.
void noteWhy(edict_t* ent, int hand, Bore& b, const char* what, const trace_t* tr)
{
    const bool line = counts.lineOn && hand == 0 && ent == progs::loopbackPlayer(counts.lineSeat);
    if (!line && vr_debug_chainsaw.value < 2.f)
    {
        return;
    }
    edict_t*  hit = tr ? tr->ent : nullptr;
    const int num = hit ? static_cast<int>(NUM_FOR_EDICT(hit)) : -1;
    if (what == b.why && num == b.whyEnt)
    {
        b.whyFrames++;
        return;
    }
    const int mi = hit ? static_cast<int>(hit->v.modelindex) : 0;
    char      on[256];
    on[0] = 0;
    if (tr)
    {
        q_snprintf(on,
                   sizeof(on),
                   "; on ent %d %s solid %d model %s at %.1f %.1f %.1f (normal %.2f %.2f %.2f), frac %.3f%s",
                   num,
                   hit ? PR_GetString(hit->v.classname) : "none",
                   hit ? static_cast<int>(hit->v.solid) : -1,
                   mi > 0 && mi < MAX_MODELS && sv.models[mi] ? sv.models[mi]->name : "-",
                   tr->endpos[0],
                   tr->endpos[1],
                   tr->endpos[2],
                   tr->plane.normal[0],
                   tr->plane.normal[1],
                   tr->plane.normal[2],
                   tr->fraction,
                   tr->startsolid ? " startsolid" : "");
    }
    const blastcarve::Stats& cs   = blastcarve::stats();
    char*                    text = whyLines[whyCount % whyMost];
    q_snprintf(text,
               whyLen,
               "drill_why: %.3f %s: %s (before: %s, %d frames)%s; held %.2f, last carve %.1f %.1f %.1f, carves pending "
               "%d (step %d), staging %d, cut %d, refused %d\n",
               qcvm->time,
               hand == 0 ? "main" : "off",
               what,
               b.why ? b.why : "-",
               b.whyFrames,
               on,
               b.held,
               b.last.x,
               b.last.y,
               b.last.z,
               blastcarve::pending(),
               blastcarve::pendingStep(),
               geomod::staging() ? 1 : 0,
               cs.carved,
               cs.refused);
    if (vr_debug_chainsaw.value >= 2.f)
    {
        Con_Printf("%s", text); // (said as it happens; the test's line alone: kept, said by whyDump)
    }
    else
    {
        whyCount++;
    }
    b.why       = what;
    b.whyEnt    = num;
    b.whyFrames = 1;
}

// vr_drill_test through: the bit put on the test's line (Stats::lineOn), its tip pressed into what the line meets.
[[nodiscard]] bool onTestLine(edict_t* ent, glm::vec3& from, glm::vec3& tip)
{
    const glm::vec3 o = geom::vec(counts.lineFrom), d = geom::vec(counts.lineDir);
    const trace_t   tr = worldtrace::serverLine(o, o + d * counts.lineMost, ent, MOVE_NOMONSTERS);
    if (tr.startsolid || tr.allsolid || tr.fraction >= 1.f)
    {
        if (!counts.lineDone)
        {
            counts.lineDone = true;
            Con_Printf("drill_through: the line's end, %d spheres\n", counts.centreCount);
        }
        return false;
    }
    const float len = glm::distance(from, tip);
    tip             = geom::vec(tr.endpos) + d * counts.linePush;
    from            = tip - d * len;
    return true;
}

// One hand's running drill against the world (player `player`): its flags' bore bits (in `flags`), and a sphere
// carved round its tip when it may (blastcarve::bore).
void grind(edict_t* ent, int hand, Bore& b, int& flags)
{
    const auto& f    = progs::fields();
    glm::vec3   from = progs::fieldVec(ent, hand == 0 ? f.handpos : f.offhandpos);
    glm::vec3   tip  = progs::fieldVec(ent, hand == 0 ? f.muzzlepos : f.offmuzzlepos);
    const auto  why  = [&](const char* what, const trace_t* t = nullptr) { noteWhy(ent, hand, b, what, t); };
    if (counts.lineOn && hand == 0 && ent == progs::loopbackPlayer(counts.lineSeat) && !onTestLine(ent, from, tip))
    {
        why("the test's line ended");
        return;
    }
    const float len = glm::distance(from, tip);
    if (len < 1.f || len > lineMostMetres * units::metresToUnits())
    {
        why("no bit line");
        return;
    }
    const glm::vec3 dir = (tip - from) / len;
    // From the grip for the saw, so a blade already through a thin wall cannot find wood behind it.
    const glm::vec3 root  = b.saw ? from : tip - dir * bitLength(len);
    const float     reach = za::max(0.f, vr_drill_reach.value);
    // (From the bit's back, which the walls' hold keeps out of them with the housing, past the tip: the tip may be in
    // the wall, vr_drill_penetrate.)
    // (drillflat: flat play lets the housing in behind the bit, vr_drill_flat_penetrate: the bit's back in the wall,
    // the line is the hand's, which stays out.)
    // (drilldecal s0: nor is a wall missed that the bit's back has passed right through -- flat play's drill let 22
    // units into a plank wall of 8 while the hold's time ran: the line from the bit's back met nothing, the hold was
    // lost and the wall never gave. From the hand then: what lies between it and the bit's back is that wall.)
    trace_t tr = worldtrace::serverLine(root, tip + dir * reach, ent, MOVE_NOMONSTERS);
    if (!b.saw && (tr.startsolid || tr.fraction >= 1.f))
    {
        tr = worldtrace::serverLine(from, tip + dir * reach, ent, MOVE_NOMONSTERS);
    }
    if (tr.fraction >= 1.f || tr.allsolid)
    {
        why("in the air", &tr);
        return; // (in the air, or in its hole short of the walls)
    }
    edict_t*   hit    = tr.ent;
    const int  mi     = hit ? static_cast<int>(hit->v.modelindex) : 0;
    const bool world  = !hit || hit == qcvm->edicts ||
                        (mi > 0 && mi < MAX_MODELS && sv.models[mi] && brushes::isRuntime(sv.models[mi]));
    const bool brushy = world || (hit && static_cast<int>(hit->v.solid) == SOLID_BSP);
    if (!brushy)
    {
        why("a thing, not a wall", &tr);
        return; // (a thing, not a wall: the game's grind)
    }
    const glm::vec3 at     = geom::vec(tr.endpos);
    const glm::vec3 normal = geom::vec(tr.plane.normal);
    char            tex[16];
    const auto      material = materialAt(at, normal, tex);
    if (b.saw && (!world || !geomod::enabled() || tr.startsolid || material != blastcarve::Material::Wood))
    {
        b.hasSpot = b.hasEntry = false;
        why("no cuttable wood", &tr);
        return;
    }
    flags |= flagBore | (material == blastcarve::Material::Metal ? flagMetal : 0);
    if (!world || !geomod::enabled())
    {
        if (vr_debug_chainsaw.value)
        {
            Con_Printf("drill: grinds %s, no hole (%s)\n",
                       hit ? PR_GetString(hit->v.classname) : "the world",
                       world ? "the destructible world off" : "not the world");
        }
        why("a brush that takes no hole", &tr);
        return; // (a door, a lift; or the world whole: ground, sparks, no hole)
    }
    if (!b.hasEntry)
    {
        b.hasEntry = true;
        b.entry    = at;
        b.way      = dir;
    }
    // The hold: the wall gives once the bit was held on this spot of its face for its material's time.
    const float need = b.saw ? za::max(0.f, vr_drill_hold_time.value) * za::max(0.f, vr_drill_hold_wood.value)
                             : drillfx::holdSeconds(tex, (flags & flagMetal) != 0);
    if (const float gap = static_cast<float>(qcvm->time - b.heldAt);
        !b.hasSpot || !keepsContact(gap) || glm::distance(at, b.spot) > za::max(0.f, vr_drill_hold_tolerance.value))
    {
        counts.holdLost += b.hasSpot && keepsContact(gap) && b.held > 0.1f ? 1 : 0;
        b.hasSpot = true;
        b.spot    = at;
        b.held    = 0.f;
    }
    else
    {
        b.held += gap;
    }
    b.heldAt = qcvm->time;
    // The sphere's centre: the place on the wall's face the bit's line meets, however far in the tip is pushed.
    // (drillburn s2: held on its spot the bit may be pushed its whole length in before the wall gives: a sphere round
    // a tip deeper than its radius was a closed pocket, and flat play's hole 7 units off the crosshair. drilldecal s0:
    // on the face itself, not up to half a radius past it: a hole's bottom is then a radius on from its centre, the
    // spheres a radius apart whatever the push, as when a bit was pushed in at a hand's pace before the hold --
    // "the same amount of holes with the same size"; half a radius past made them a radius and a half apart, a third
    // fewer a metre with narrower necks between: vr_drill_test through, 28 apart, 1.11 a metre for 1.75.)
    const glm::vec3 centre = at;
    const double    now    = qcvm->time;
    if (now < b.next || (b.hasLast && glm::distance(centre, b.last) < za::max(0.f, vr_drill_bore_move.value)))
    {
        why(now < b.next ? "too soon after a carve" : "held where it last carved", &tr);
        return; // (too soon, or held where it last carved)
    }
    if (geomod::staging() || blastcarve::pending() > 0)
    {
        why("a carve under way", &tr);
        return; // (a carve under way: the next one after it)
    }
    if (b.held < need)
    {
        why("the hold's time running", &tr);
        return; // (not held on its spot long enough yet: it grinds, the strain rising)
    }
    geomod::prepare(); // (the map's classification on the pool before the first carve needs it)
    const float               radius = za::max(1.f, vr_drill_bore_radius.value);
    const blastcarve::Outcome o      = blastcarve::bore(glm::dvec3{centre}, glm::dvec3{normal}, radius, b.saw);
    const bool                ok     = o == blastcarve::Outcome::Queued;
    (ok ? counts.carves : counts.refused)++;
    why(ok ? "a sphere queued" : "a sphere refused", &tr);
    b.next = now + za::max(0.f, vr_drill_bore_interval.value);
    if (ok)
    {
        b.hasLast = true;
        b.last    = centre;
        if (counts.centreCount < Stats::maxCentres)
        {
            float* c = counts.centres[counts.centreCount++];
            c[0] = centre.x, c[1] = centre.y, c[2] = centre.z;
        }
        counts.carveHeld = b.held;
        b.hasSpot        = false; // (the hole's bottom is a new spot: held again, at the same pace)
        b.held           = 0.f;
        observeCarve(progs::loopbackSeat(ent), centre);
        counts.widest  = za::max(counts.widest, radius);
        counts.deepest = za::max(counts.deepest, glm::dot(centre - b.entry, b.way) + radius);
    }
    if (vr_debug_chainsaw.value)
    {
        Con_Printf("%s: %s hand bores %s at %.1f %.1f %.1f, %.1f past where it met the wall, radius %.1f: %s\n",
                   b.saw ? "saw" : "drill",
                   hand == 0 ? "main" : "off",
                   tex[0] ? tex : "?",
                   centre.x,
                   centre.y,
                   centre.z,
                   glm::dot(centre - b.entry, b.way),
                   radius,
                   blastcarve::outcomeName(o));
    }
}

} // namespace

Stats& stats()
{
    return counts;
}

void whyDump(const bool say)
{
    for (int i = za::max(0, whyCount - whyMost); say && i < whyCount; i++)
    {
        Con_Printf("%s", whyLines[i % whyMost]);
    }
    whyCount = 0;
}

void noteGrind(float hurt, bool bled, bool bound)
{
    counts.grinds++;
    counts.damage += hurt;
    counts.bled += bled ? 1 : 0;
    counts.binds += bound ? 1 : 0;
}

void serverFrame(bool ran)
{
    if (!sv.active || !sv.worldmodel)
    {
        return;
    }
    const progs::ServerVm vm;
    const auto&           f = progs::fields();
    if (f.weaponflags < 0 || f.weaponflags2 < 0 || f.weapon2 < 0 || f.muzzlepos < 0 || f.offmuzzlepos < 0)
    {
        return;
    }
    for (int i = 0; i < svs.maxclients && i < MAX_SCOREBOARD; i++)
    {
        client_t& c = svs.clients[i];
        if (!c.active || !c.edict || c.edict->free)
        {
            continue;
        }
        edict_t* ent = c.edict;
        for (int hand = 0; hand < 2; hand++)
        {
            const float w     = hand == 0 ? ent->v.weapon : progs::fieldFloat(ent, f.weapon2);
            float&      field = progs::fieldFloat(ent, hand == 0 ? f.weaponflags : f.weaponflags2);
            const int   was   = static_cast<int>(field);
            Bore&       b     = bores.get(i).hand[hand];
            const bool  runs  = static_cast<int>(w) == widChainsaw && (was & flagChain);
            if (!runs || !ran || ent->v.health <= 0.f)
            {
                b.hasEntry = false; // (a new press starts a new hole's depth; its last carve kept: held still, none)
            }
            if (static_cast<int>(w) != widChainsaw)
                continue;
            const bool saw = !(was & flagDrill);
            if (b.saw != saw)
            {
                b     = Bore{};
                b.saw = saw;
            }
            int flags = was & ~(flagBore | flagMetal);
            if (ran && runs && ent->v.health > 0.f)
            {
                grind(ent, hand, b, flags);
            }
            else
            {
                // (drillfloor: a test's stall was this -- the tank run dry under a trigger held 18 s)
                const char* idle = !ran                 ? "no server frame"
                                   : runs               ? "dead"
                                   : (was & flagEngine) ? "the trigger up"
                                                        : "its engine stopped (the tank empty?)";
                noteWhy(ent, hand, b, idle, nullptr);
            }
            if (flags != was)
            {
                field = static_cast<float>(flags);
            }
        }
    }
}

} // namespace qvr::drill
