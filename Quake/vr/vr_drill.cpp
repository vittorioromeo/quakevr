// vr_drill.cpp -- the drill's bit in the world (vr_drill.hpp).

#include "q_types.h"
#include <glm/vec3.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include "q_limits.h"
#include "common.h"
#include "mathlib.h"
#include "progs.h"
#include "server.h"
#include "console.h"
#include "render.h"
#include "client.h"
#include "gl_model.h"
#include "host.h"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "vr_avatar.hpp"
#include "vr_drill.hpp"
#include "vr_drillfx.hpp"
#include "vr_flatplay.hpp"
#include "vr_flatsight.hpp"
#include "vr_geom.hpp"
#include "vr_hand.hpp"
#include "vr_hands.hpp"
#include "vr_blastcarve.hpp"
#include "vr_blastkinds.hpp"
#include "vr_brushes.hpp"
#include "vr_geomod.hpp"
#include "vr_modelmetadata.hpp"
#include "vr_mpavatar.hpp"
#include "vr_profile.hpp"
#include "vr_progs.hpp"
#include "vr_protocol.hpp"
#include "vr_seat.hpp"
#include "vr_trace.hpp"
#include "vr_twohand.hpp"
#include "vr_units.hpp"
#include "vr_view.hpp"
#include "vr_weapons.hpp"
#include "cvars/vr_cvars_debug.hpp"
#include "tunables/vr_tunables_drill.hpp"

namespace qvr::drill
{
namespace
{

constexpr int   widChainsaw    = 14;    // QC WID_CHAINSAW: the drill is it with ...
constexpr int   flagDrill      = 1;     // ... QVR_WPNFLAG_USE_SECONDARY_AMMO
constexpr int   flagEngine     = 4;     // QVR_WPNFLAG_SAW_RUNNING: its engine runs (it has fuel)
constexpr int   flagChain      = 8;     // QVR_WPNFLAG_SAW_CHAIN: the trigger runs the bit
constexpr int   flagBore       = 16384; // QVR_WPNFLAG_DRILL_BORE: the bit grinds a wall (Quake/game/vr_chainsaw.cpp)
constexpr int   flagMetal      = 32768; // QVR_WPNFLAG_DRILL_METAL: ... a metal one
constexpr int   maxPlayers     = 64;    // the bores kept (players past it grind, never bore)
constexpr float lineMostMetres = 4.f;   // a hand's muzzle never farther (vr_physics.cpp weaponLineMaxMetres)
constexpr float boreLatch = 0.5f; // bitFree: seconds the bit stays let into the walls after it last spun (a let-up)
// The model's bit (models_src/drill/README.md): its axis at z -3, from the sleeve at x 40.4 to the tip at 69.4.
constexpr glm::vec3 modelBitRoot{40.4f, 0.f, -3.f};
constexpr glm::vec3 modelBitTip{69.4f, 0.f, -3.f};
// The bit's radius along it as the model has it, back from its point (x 69.4), in the model's units: a spiral cone
// (drillfeel), measured in slices from progs/v_drill.mdl by Misc/quakevr/models_src/drill/drill_measure.py (--check
// holds this table to the model), each slice's widest. The bit's length and its widest radius (a foe's grind, the
// walls' hold letting it in); the hole itself is a sphere (drill6).
// clang-format off
constexpr BitStep steps[] = {
    { 0.f,  5.f, 1.92f}, // the point: x 64.4 .. 69.4
    { 5.f, 10.f, 3.17f},
    {10.f, 15.f, 4.32f},
    {15.f, 20.f, 5.27f},
    {20.f, 25.f, 5.87f}, // x 44.4 .. 49.4 (the widest: into the chuck's sleeve)
};
// clang-format on
constexpr int   stepCount   = static_cast<int>(sizeof(steps) / sizeof(steps[0]));
constexpr float modelTipLen = 69.47f; // the model's grip (its origin) to the pilot's tip (69.4, 0, -3)

// A hand's bore (drill6, 2026-12-11: one sphere a carve round the bit's tip, as big as vr_drill_bore_radius; his
// words: the stepped hole was overthought, and too small to cut anything useful). The carve itself is a blast's
// (blastcarve::bore: promoted, solved on the job pool and made over frames).
struct Bore
{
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
Bore            bores[maxPlayers][2];     // seat-shared: the server's, per player and hand (0 main, 1 off)
double          lastServerTime = 0.0;     // seat-shared: the server's clock (a new map or a load: the bores forgotten)
const qmodel_t* drillModel     = nullptr; // seat-shared: progs/v_drill.mdl, looked up once (the model table keeps it)
Stats           counts;                   // seat-shared: the bores' and grinds' counts (vr_drill_test)
int             driven[maxPlayers + 1][2]{}; // seat-shared: host frame by remote player and hand
struct DrillSeat
{
    double boreSeen[2]{-1e9, -1e9};
    double debrisTime{-1.0};
};

[[nodiscard]] DrillSeat& local()
{
    return seat::part<DrillSeat>(seat::current(), seat::Part::Drill);
}

[[nodiscard]] bool metalAt(const glm::vec3& at, const glm::vec3& normal, char (&tex)[16])
{
    tex[0] = 0;
    if (!geomod::textureAt(glm::dvec3{at}, glm::dvec3{normal}, tex))
    {
        return false;
    }
    return blastcarve::materialOf(tex) == blastcarve::Material::Metal;
}

constexpr int flatRestFrames = 36; // (Stats: the crosshair's point at rest this many client frames, half a second)

constexpr int whyMost = 48, whyLen = 640;
char          whyLines[whyMost][whyLen]; // seat-shared: the test's line's last changes (the server's; whyDump)
int           whyCount = 0;              // seat-shared

// vr_debug_chainsaw 2, and the test's line: what a hand's running bit did this frame (what it rests on, the contact,
// the hold, the carve under way), a line each time that changes.
void noteWhy(edict_t* ent, int hand, Bore& b, const char* what, const trace_t* tr)
{
    const bool line = counts.lineOn && hand == 0 && ent == progs::localPlayer();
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
    if (counts.lineOn && hand == 0 && ent == progs::localPlayer() && !onTestLine(ent, from, tip))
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
    const glm::vec3 dir   = (tip - from) / len;
    const float     bit   = za::min(steps[stepCount - 1].to * unitsPerModelUnit(len), len); // (to the widest's back)
    const glm::vec3 root  = tip - dir * bit;
    const float     reach = za::max(0.f, vr_drill_reach.value);
    // (From the bit's back, which the walls' hold keeps out of them with the housing, past the tip: the tip may be in
    // the wall, vr_drill_penetrate.)
    // (drillflat: flat play lets the housing in behind the bit, vr_drill_flat_penetrate: the bit's back in the wall,
    // the line is the hand's, which stays out.)
    // (drilldecal s0: nor is a wall missed that the bit's back has passed right through -- flat play's drill let 22
    // units into a plank wall of 8 while the hold's time ran: the line from the bit's back met nothing, the hold was
    // lost and the wall never gave. From the hand then: what lies between it and the bit's back is that wall.)
    trace_t tr = worldtrace::serverLine(root, tip + dir * reach, ent, MOVE_NOMONSTERS);
    if (tr.startsolid || tr.fraction >= 1.f)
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
    flags |= flagBore | (metalAt(at, normal, tex) ? flagMetal : 0);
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
    const float need = drillfx::holdSeconds(tex, (flags & flagMetal) != 0);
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
    const blastcarve::Outcome o      = blastcarve::bore(glm::dvec3{centre}, glm::dvec3{normal}, radius);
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
        // (the crosshair's point at rest: on a new one, his fresh hole's bottom, the aim still eases, and how far it
        // has come by the next sphere is the carve's time on the pool: 0.1 to 1.7 units off at the floor, 3.1 once)
        if (counts.measureFlatAim && flatplay::active() && counts.flatSteady > flatRestFrames)
        {
            glm::vec3 org, ray;
            flatplay::crosshairRay(hands::current(), geom::vec(cl.viewangles), org, ray);
            counts.rayAlong = glm::dot(centre - org, ray);
            counts.rayOff   = glm::length((centre - org) - ray * counts.rayAlong);
            counts.raySpheres++;
        }
        counts.widest  = za::max(counts.widest, radius);
        counts.deepest = za::max(counts.deepest, glm::dot(centre - b.entry, b.way) + radius);
    }
    if (vr_debug_chainsaw.value)
    {
        Con_Printf("drill: %s hand bores %s at %.1f %.1f %.1f, %.1f past where it met the wall, radius %.1f: %s\n",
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

const BitStep* bitSteps(int& count)
{
    count = stepCount;
    return steps;
}

float unitsPerModelUnit(float handToTip)
{
    if (!drillModel)
    {
        drillModel = Mod_ForName("progs/v_drill.mdl", false);
    }
    const weapons::ModelTransform t = drillModel ? weapons::modelTransform(drillModel) : weapons::ModelTransform{};
    if (t.active && t.scale.x > 0.f && t.k > 0.f)
    {
        return t.scale.x * t.k; // (the drawn drill's: its Scale times the guns' scale, as the client draws it)
    }
    return handToTip > 0.f ? handToTip / modelTipLen : 0.38f; // (no slot: the hand to the tip as the model's)
}

float bitRadius(float handToTip)
{
    return steps[stepCount - 1].radius * unitsPerModelUnit(handToTip);
}

float bitFree(int hand, float handToTip)
{
    if (hand < 0 || hand > 1)
    {
        return 0.f;
    }
    auto&                   boreSeen = local().boreSeen;
    const view::ViewEntity* ve       = view::heldWeapon(hand);
    if (!ve || !ve->ent.model || !modelmeta::is(ve->ent.model, modelmeta::Id::VDrill))
    {
        boreSeen[hand] = -1e9;
        return 0.f;
    }
    const double now   = cl.time;
    const int    flags = cl.stats[hand == HAND_MAIN ? protocol::STAT_QVR_WEAPONFLAGS : protocol::STAT_QVR_WEAPONFLAGS2];
    if (vr_drill_penetrate.value == 0.f)
    {
        boreSeen[hand] = -1e9;
        return 0.f; // (held out of the walls as any weapon)
    }
    if (flags & (flagChain | flagBore))
    {
        boreSeen[hand] = now;
    }
    else if (flatplay::active() || now < boreSeen[hand] || now - boreSeen[hand] > static_cast<double>(boreLatch))
    {
        boreSeen[hand] = -1e9; // (a map's or a load's clock gone back: forgotten)
        return 0.f;
    }
    const float bit = za::min(steps[stepCount - 1].to * unitsPerModelUnit(handToTip), handToTip);
    // (drillflat, his flat note 2026-12-12: "Maybe also allow a higher amount of drill penetration".)
    return flatplay::active() ? za::max(bit, za::clamp(vr_drill_flat_penetrate.value, 0.f, 0.95f) * handToTip) : bit;
}

bool running(int hand)
{
    const int flags = cl.stats[hand == HAND_MAIN ? protocol::STAT_QVR_WEAPONFLAGS : protocol::STAT_QVR_WEAPONFLAGS2];
    return (flags & flagChain) != 0 && held(hand);
}

bool held(int hand)
{
    const qmodel_t* m = hand == 0 || hand == 1 ? weapons::heldModel(hand) : nullptr;
    return m && modelmeta::is(m, modelmeta::Id::VDrill);
}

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
    if (qcvm->time < lastServerTime)
    {
        for (auto& p : bores)
        {
            p[0] = Bore{};
            p[1] = Bore{};
        }
        counts = Stats{};
    }
    lastServerTime = qcvm->time;
    const progs::ServerVm vm;
    const auto&           f = progs::fields();
    if (f.weaponflags < 0 || f.weaponflags2 < 0 || f.weapon2 < 0 || f.muzzlepos < 0 || f.offmuzzlepos < 0)
    {
        return;
    }
    for (int i = 0; i < svs.maxclients && i < maxPlayers; i++)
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
            Bore&       b     = bores[i][hand];
            const bool  runs  = static_cast<int>(w) == widChainsaw && (was & flagDrill) && (was & flagChain);
            if (!runs || !ran || ent->v.health <= 0.f)
            {
                b.hasEntry = false; // (a new press starts a new hole's depth; its last carve kept: held still, none)
            }
            if (static_cast<int>(w) != widChainsaw || !(was & flagDrill))
            {
                continue;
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

namespace
{

// drillfeel (vr_drill_test arms): flat play's arms this frame as drawn, whatever the main hand holds.
void measureArms()
{
    constexpr float open = 0.05f; // units: a wrist off its arm's end by more is seen
    if (counts.sweepAt < counts.sweepFrames)
    {
        counts.sweepAt++;
        const float at   = static_cast<float>(counts.sweepAt) / static_cast<float>(counts.sweepFrames);
        cl.viewangles[0] = glm::mix(counts.sweepFrom, counts.sweepTo, at);
    }
    if (counts.armSkip > 0)
    {
        counts.armSkip--;
        return;
    }
    const bool on = twohand::helping(HAND_OFF);
    counts.armFrames++;
    counts.armOn = counts.armOn || on;
    counts.armLost += counts.armOn && !on ? 1 : 0;
    for (int h = 0; h < 2; h++)
    {
        const float stretch = avatar::armStretched(1 - h), gap = avatar::armWristGap(1 - h);
        if (stretch > counts.armStretch[h])
        {
            counts.armStretch[h] = stretch;
            counts.armPitch[h]   = cl.viewangles[0];
        }
        counts.armSum[h] += stretch;
        counts.armGap[h] = za::max(counts.armGap[h], gap);
        counts.armOpen[h] += gap > open ? 1 : 0;
    }
    const view::ViewEntity* ve = view::heldWeapon(HAND_MAIN);
    if (ve && ve->ent.model && modelmeta::is(ve->ent.model, modelmeta::Id::VDrill))
    {
        const glm::vec3 a = view::modelPoint(*ve, modelBitRoot), b = view::modelPoint(*ve, modelBitTip);
        const glm::vec3 p   = flatsight::crosshairHit(hands::current(), geom::vec(cl.viewangles));
        const glm::vec3 way = glm::normalize(b - a);
        const float     off = glm::length((p - a) - way * glm::dot(p - a, way));
        counts.armAimOff    = za::max(counts.armAimOff, off);
        counts.armAimSum += off;
        const glm::vec3 eye = geom::vec(r_refdef.vieworg);
        counts.armTip       = za::max(counts.armTip, glm::distance(b, eye));
        counts.armPoint     = glm::distance(p, eye);
    }
}

} // namespace

void viewFrame()
{
    QVR_PROFILE("drill fx");
    double&      debrisTime = local().debrisTime;
    const double now        = cl.time;
    const float dt = debrisTime < 0.0 || now < debrisTime ? 0.f : static_cast<float>(za::clamp(now - debrisTime, 0.0, 0.1));
    debrisTime = now;
    if (counts.measureFlatArms && flatplay::active() && dt > 0.f)
    {
        measureArms();
    }
    // Your hands' drills: their grinding's effects, their bits' heat and smoke (vr_drillfx.cpp).
    for (int h = 0; h < 2; h++)
    {
        const view::ViewEntity* ve = view::heldWeapon(h);
        const int flags = cl.stats[h == HAND_MAIN ? protocol::STAT_QVR_WEAPONFLAGS : protocol::STAT_QVR_WEAPONFLAGS2];
        if (ve && ve->ent.model && modelmeta::is(ve->ent.model, modelmeta::Id::VDrill))
        {
            (void)drillfx::grind(drillfx::Grinder{ve, flags, h, 0, h}, (flags & flagBore) != 0, dt);
            // drillflat (vr_drill_test flataim): flat play's drill against the crosshair, its other hand on its bar.
            if (counts.measureFlatAim && flatplay::active() && dt > 0.f)
            {
                const glm::vec3 a = view::modelPoint(*ve, modelBitRoot), b = view::modelPoint(*ve, modelBitTip);
                const glm::vec3 p   = flatsight::crosshairHit(hands::current(), geom::vec(cl.viewangles));
                const glm::vec3 way = glm::normalize(b - a);
                const glm::vec3 was{counts.flatPoint[0], counts.flatPoint[1], counts.flatPoint[2]};
                counts.flatSteady   = glm::distance(p, was) < 1.f ? counts.flatSteady + 1 : 0;
                counts.flatPoint[0] = p.x;
                counts.flatPoint[1] = p.y;
                counts.flatPoint[2] = p.z;
                if (counts.flatSteady > flatRestFrames)
                {
                    counts.flatFrames++;
                    const glm::vec3 off = (p - a) - way * glm::dot(p - a, way);
                    counts.flatOffSum[0] += off.x;
                    counts.flatOffSum[1] += off.y;
                    counts.flatOffSum[2] += off.z;
                    counts.flatOff = glm::length(
                                         glm::vec3{counts.flatOffSum[0], counts.flatOffSum[1], counts.flatOffSum[2]}) /
                                     static_cast<float>(counts.flatFrames);
                }
                const bool on       = twohand::helping(1 - h);
                counts.flatGripSeen = counts.flatGripSeen || on;
                counts.flatGripLost += counts.flatGripSeen && !on ? 1 : 0;
            }
        }
    }
    // The other players' drills (multiplayer): their copies' bits, their flags as the server sends them (his avatar's
    // guns' looks), so the sparks, dust and chips fly out of the holes they bore here too, and their bits heat.
    // The first seat that sees each remote hand drives its shared effects this frame.
    for (int e = 1; e <= cl.maxclients && e <= maxPlayers; e++)
    {
        const mpavatar::Avatar* av = e != cl.viewentity && seat::localSeatOf(e) < 0 ? mpavatar::of(e) : nullptr;
        for (int h = 0; h < 2; h++)
        {
            if (!av || !av->valid || driven[e][h] == host_framecount || !av->look[h].has(VrGunLook::gunBit))
            {
                continue;
            }
            const view::ViewEntity* ve = mpavatar::drawnWeapon(e, h);
            if (!ve || !ve->ent.model || !modelmeta::is(ve->ent.model, modelmeta::Id::VDrill))
            {
                continue;
            }
            const int  flags = static_cast<int>(av->look[h].flags);
            const bool bores = (flags & flagDrill) && (flags & flagBore);
            counts.remoteBoring += bores;
            driven[e][h] = host_framecount;
            counts.remoteDebris += drillfx::grind(drillfx::Grinder{ve, flags, 2 + e * 2 + h, e, h}, bores, dt);
        }
    }
    drillfx::endFrame(dt);
}

} // namespace qvr::drill
