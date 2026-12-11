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
#include "vr_drill.hpp"
#include "vr_geom.hpp"
#include "vr_hand.hpp"
#include "vr_blastcarve.hpp"
#include "vr_blastkinds.hpp"
#include "vr_brushes.hpp"
#include "vr_deform.hpp"
#include "vr_geomod.hpp"
#include "vr_modelmetadata.hpp"
#include "vr_particles.hpp"
#include "vr_progs.hpp"
#include "vr_protocol.hpp"
#include "vr_rubble.hpp"
#include "vr_trace.hpp"
#include "vr_units.hpp"
#include "vr_view.hpp"
#include "cvars/vr_cvars_debug.hpp"
#include "tunables/vr_tunables_misc_d.hpp"

namespace qvr::drill
{
namespace
{

constexpr int   widChainsaw     = 14;    // QC WID_CHAINSAW: the drill is it with ...
constexpr int   flagDrill       = 1;     // ... QVR_WPNFLAG_USE_SECONDARY_AMMO
constexpr int   flagChain       = 8;     // QVR_WPNFLAG_SAW_CHAIN: the trigger runs the bit
constexpr int   flagBore        = 16384; // QVR_WPNFLAG_DRILL_BORE: the bit grinds a wall (Quake/game/vr_chainsaw.cpp)
constexpr int   flagMetal       = 32768; // QVR_WPNFLAG_DRILL_METAL: ... a metal one
constexpr int   maxPlayers      = 64;    // the bores kept (players past it grind, never bore)
constexpr float lineMostMetres  = 4.f;   // a hand's muzzle never farther (vr_physics.cpp weaponLineMaxMetres)
constexpr float newBoreDot      = 0.94f; // the bit turned further than this off a hole's axis: a new hole
constexpr float holeMouthBehind = 1.f;   // units the carve starts out of the wall (a clean mouth)
// The model's bit (models_src/drill/README.md): its axis at z -3, from the sleeve at x 40.4 to the tip at 69.4.
constexpr glm::vec3 modelBitRoot{40.4f, 0.f, -3.f};
constexpr glm::vec3 modelBitTip{69.4f, 0.f, -3.f};

struct Bore
{
    bool      active{false};
    glm::vec3 entry{0.f}; // where the bit first met the wall
    glm::vec3 dir{0.f};   // the hole's axis
    float     acc{0.f};   // units bored since the last carve
};
Bore   bores[maxPlayers][2];   // seat-shared: the server's, per player and hand (0 main, 1 off)
double lastServerTime = 0.0;   // seat-shared: the server's clock (a new map or a load: the bores forgotten)
float  debrisDue[2]{0.f, 0.f}; // seat-shared: the local player's hands' debris owed (fractions carried)
double debrisTime = -1.0;      // seat-shared: the client time of the last debris frame


[[nodiscard]] bool metalAt(const glm::vec3& at, const glm::vec3& normal, char (&tex)[16])
{
    tex[0] = 0;
    if (!geomod::textureAt(glm::dvec3{at}, glm::dvec3{normal}, tex))
    {
        return false;
    }
    return blastcarve::materialOf(tex) == blastcarve::Material::Metal;
}

// The hole's radius with `depth` units of the bit in it: the step at its mouth.
[[nodiscard]] float holeRadius(float depth, float bitLength)
{
    const int tiers = za::max(1, static_cast<int>(vr_drill_bore_tiers.value));
    const int tier = za::clamp(static_cast<int>(depth / za::max(bitLength, 1.f) * static_cast<float>(tiers)), 0, tiers - 1);
    const float k = tiers > 1 ? static_cast<float>(tier) / static_cast<float>(tiers - 1) : 1.f;
    return (vr_drill_bore_tip.value + (vr_drill_bore_max.value - vr_drill_bore_tip.value) * k) *
           za::max(0.1f, vr_drill_bore_scale.value);
}

// One hand's running drill against the world: its flags' bore bits (in `flags`), and the hole bored deeper.
void grind(edict_t* ent, int hand, Bore& b, int& flags)
{
    const auto&     f    = progs::fields();
    const glm::vec3 from = progs::fieldVec(ent, hand == 0 ? f.handpos : f.offhandpos);
    const glm::vec3 tip  = progs::fieldVec(ent, hand == 0 ? f.muzzlepos : f.offmuzzlepos);
    const float     len  = glm::distance(from, tip);
    if (len < 1.f || len > lineMostMetres * units::metresToUnits())
    {
        b.active = false;
        return;
    }
    const glm::vec3 dir  = (tip - from) / len;
    const glm::vec3 root = from + (tip - from) * za::clamp(vr_drill_bit_from.value, 0.f, 1.f);
    const glm::vec3 end  = tip + dir * za::max(0.f, vr_drill_reach.value);
    const trace_t   tr   = worldtrace::serverLine(root, end, ent, MOVE_NOMONSTERS);
    if (tr.fraction >= 1.f || tr.allsolid)
    {
        b.active = false;
        return;
    }
    edict_t*   hit    = tr.ent;
    const int  mi     = hit ? static_cast<int>(hit->v.modelindex) : 0;
    const bool world  = !hit || hit == qcvm->edicts ||
                        (mi > 0 && mi < MAX_MODELS && sv.models[mi] && brushes::isRuntime(sv.models[mi]));
    const bool brushy = world || (hit && static_cast<int>(hit->v.solid) == SOLID_BSP);
    if (!brushy)
    {
        b.active = false; // (a thing, not a wall: the game's grind)
        return;
    }
    const glm::vec3 at     = geom::vec(tr.endpos);
    const glm::vec3 normal = geom::vec(tr.plane.normal);
    char            tex[16];
    flags |= flagBore | (metalAt(at, normal, tex) ? flagMetal : 0);
    if (!world || !geomod::enabled())
    {
        b.active = false; // (a door, a lift; or the world whole: ground, sparks, no hole)
        return;
    }
    geomod::prepare(); // (the map's classification on the pool before the first carve needs it)
    const float     bitLength = len * (1.f - za::clamp(vr_drill_bit_from.value, 0.f, 1.f));
    const float     reachOff  = za::max(bitLength, holeRadius(bitLength, bitLength)) + 2.f;
    const float     along     = b.active ? glm::dot(at - b.entry, b.dir) : 0.f;
    const glm::vec3 offAxis   = b.active ? (at - b.entry) - b.dir * along : glm::vec3{0.f};
    if (!b.active || glm::dot(dir, b.dir) < newBoreDot || glm::length(offAxis) > reachOff || along < -2.f)
    {
        b.active = true;
        b.entry  = at;
        b.dir    = dir;
        b.acc    = 0.f;
    }
    b.acc += za::max(0.f, vr_drill_bore_rate.value) * static_cast<float>(host_frametime);
    const float step = za::max(0.5f, vr_drill_bore_step.value);
    if (b.acc < step || geomod::staging() || blastcarve::pending() > 0)
    {
        return;
    }
    b.acc               = 0.f;
    const float   depth = za::max(0.f, glm::dot(at - b.entry, b.dir)) + step;
    deform::Carve s;
    s.kind   = deform::ShapeKind::Cylinder;
    s.a      = glm::dvec3{b.entry - b.dir * holeMouthBehind};
    s.b      = glm::dvec3{b.entry + b.dir * depth};
    s.radius = holeRadius(depth, bitLength);
    deform::WorldCarveStats st;
    const bool              ok = deform::carveWorld(s, 2, st) && st.made >= 0;
    if (vr_debug_chainsaw.value)
    {
        Con_Printf("drill: %s hand bores %s: depth %.1f radius %.2f at %.0f %.0f %.0f: %s (%d cut, %d made)\n",
                   hand == 0 ? "main" : "off",
                   tex[0] ? tex : "?",
                   depth,
                   s.radius,
                   at.x,
                   at.y,
                   at.z,
                   ok ? "carved" : "refused",
                   st.cut,
                   st.made);
    }
}

} // namespace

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
            if (static_cast<int>(w) != widChainsaw || !(was & flagDrill))
            {
                b.active = false;
                continue;
            }
            int flags = was & ~(flagBore | flagMetal);
            if (ran && (was & flagChain) && ent->v.health > 0.f)
            {
                grind(ent, hand, b, flags);
            }
            else
            {
                b.active = false;
            }
            if (flags != was)
            {
                field = static_cast<float>(flags);
            }
        }
    }
}

void viewFrame()
{
    const double now = cl.time;
    const float  dt  = debrisTime < 0.0 ? 0.f : static_cast<float>(za::clamp(now - debrisTime, 0.0, 0.1));
    debrisTime       = now;
    for (int h = 0; h < 2; h++)
    {
        const view::ViewEntity* ve = view::heldWeapon(h);
        const int flags = cl.stats[h == HAND_MAIN ? protocol::STAT_QVR_WEAPONFLAGS : protocol::STAT_QVR_WEAPONFLAGS2];
        if (!ve || !ve->ent.model || !modelmeta::is(ve->ent.model, modelmeta::Id::VDrill) || !(flags & flagBore) ||
            vr_drill_debris.value <= 0.f)
        {
            debrisDue[h] = 0.f;
            continue;
        }
        debrisDue[h] += vr_drill_debris.value * dt;
        const int n = static_cast<int>(debrisDue[h]);
        if (n <= 0)
        {
            continue;
        }
        debrisDue[h] -= static_cast<float>(n);
        const glm::vec3 root = view::modelPoint(*ve, modelBitRoot);
        const glm::vec3 tip  = view::modelPoint(*ve, modelBitTip);
        const glm::vec3 axis = tip - root;
        const float     len  = glm::length(axis);
        if (len < 0.01f)
        {
            continue;
        }
        const glm::vec3 dir = axis / len;
        const trace_t   tr  = worldtrace::world(root, tip + dir * (za::max(0.f, vr_drill_reach.value) + 1.f));
        const glm::vec3 at  = tr.fraction < 1.f ? geom::vec(tr.endpos) : tip;
        const glm::vec3 nrm = tr.fraction < 1.f ? geom::vec(tr.plane.normal) : -dir;
        char            tex[16];
        if ((flags & flagMetal) || (!metalAt(at, nrm, tex) && !tex[0]))
        {
            particles::contactSparks(at + nrm * 0.5f, 4 * n); // metal (or no texture known): sparks off the bit
            continue;
        }
        const auto seed = static_cast<za::U32>(now * 1000.0) * 2u + static_cast<za::U32>(h);
        rubble::spawn(tex, at + nrm * 0.5f, nrm, 1.5f, n, seed); // chips of the wall and dust out of the hole
    }
}

} // namespace qvr::drill
