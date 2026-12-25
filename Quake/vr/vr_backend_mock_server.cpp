#include "vr_mock_targets.hpp"
#include "vr_box3d.hpp"
#include "vr_disarmhull.hpp"
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/mat3x3.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>
#include <glm/ext/scalar_constants.hpp>
#include <glm/gtc/constants.hpp>
#include <glm/gtc/quaternion.hpp>
#include "sys.h"
#include "strl_fn.h"
#include "common.h"
#include "cmd.h"
#include "progs.h"
#include "server.h"
#include "console.h"
#include "vr_foegrab.hpp"
#include "vr_held.hpp"
#include "vr_progs.hpp"
#include "vr_units.hpp"
#include "vr_geom.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strstr.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/Fmax.hpp"

namespace qvr::mocktargets
{
bool origin(int seat, glm::vec3& out)
{
    const auto* p = progs::loopbackPlayer(seat);
    if (!p)
        return false;
    out = geom::vec(p->v.origin);
    return true;
}
// The thrown_weapon nearest the player (the server's: its qcvm pushed), or null; `armed`: an armed monster's held
// weapon (QC vr_ag_weapon) instead; `side` (armed): 0 either, 1 only one in a left hand, 2 only one in a right hand (QC
// .vr_ag_left: a dual wielder's).
static edict_t* nearestThrownWeapon(int seat, bool armed = false, int side = 0)
{
    edict_t* player = progs::loopbackPlayer(seat);
    if (!player)
        return nullptr;
    edict_t* best     = nullptr;
    float    bestDist = 0.f;
    progs::forEachEdict(svs.maxclients + 1,
                        [&](edict_t* e)
    {
        if (ZA_STRCMP(PR_GetString(e->v.classname), armed ? "vr_ag_weapon" : "thrown_weapon") != 0 || !e->v.modelindex)
        {
            return;
        }
        if (side != 0 && (progs::fieldFloatOr(e, progs::fields().vr_ag_left, 0.f) != 0.f) != (side == 1))
        {
            return;
        }
        const float d = glm::distance(geom::vec(e->v.origin), geom::vec(player->v.origin));
        if (!best || d < bestDist)
        {
            best     = e;
            bestDist = d;
        }
    });
    return best;
}


int weaponSpot(int seat, glm::vec3& handle, const char*& name)
{
    progs::ServerVm vm;
    int             num;
    edict_t*        best = nearestThrownWeapon(seat);
    num                  = best ? NUM_FOR_EDICT(best) : 0;
    name                 = best ? PR_GetString(best->v.netname) : "";
    if (best)
    {
        handle = geom::vec(best->v.origin);
    }

    return num;
}
// `armed` (agweapon): an armed monster's held weapon, `fraction` from the end behind its grip (0, a gun's stock) to the
// end ahead (1, its muzzle), at the middle of its slice there (in it, not on its top); `side` as nearestThrownWeapon's.
// `ordered` (weaponpalmfwd): a lying weapon's fraction ordered so too (0 behind, 1 its model's forward end).
bool weaponPoint(int seat, float fraction, float height, glm::vec3& out, bool armed, int side, bool ordered)
{
    if (!sv.active || svs.maxclients < 1)
    {
        return false;
    }
    progs::ServerVm       vm;
    edict_t*              best = nearestThrownWeapon(seat, armed, side);
    za::Vector<glm::vec3> verts;
    const bool            found = best && held::drawnVertices(best, verts) && !verts.empty();
    glm::vec3             ahead{1.f, 0.f, 0.f};
    const char*           name = found ? PR_GetString(best->v.netname) : "";
    if (found)
    {
        // (In its axes from its origin: to the world. An armed monster's: where it is drawn (disarmhull::weapon, the place
        // its disarm and grab volume is read at: the hand goes where you see the weapon), else the server's place.)
        glm::mat3          axes = held::axesFromAngles(best->v.angles, false);
        glm::vec3          origin{best->v.origin[0], best->v.origin[1], best->v.origin[2]};
        disarmhull::Placed placed;
        if (armed && disarmhull::weapon(best, placed))
        {
            axes   = placed.axes;
            origin = placed.origin;
        }
        ahead = axes[0];
        for (glm::vec3& v : verts)
        {
            v = origin + axes * v;
        }
    }
    if (!found)
    {
        return false;
    }
    glm::vec3 centre{0.f};
    for (const glm::vec3& v : verts)
    {
        centre += v;
    }
    centre /= static_cast<float>(verts.size());
    const auto farthest = [&](const glm::vec3& from)
    {
        glm::vec3 pick = from;
        for (const glm::vec3& v : verts)
        {
            if (glm::distance(v, from) > glm::distance(pick, from))
            {
                pick = v;
            }
        }
        return pick;
    };
    glm::vec3 a = farthest(centre);
    glm::vec3 b = farthest(a);
    if ((armed || ordered) && glm::dot(b - a, ahead) < 0.f)
    {
        const glm::vec3 t = a; // (0 behind, 1 ahead)
        a                 = b;
        b                 = t;
    }
    const glm::vec3 axis = glm::normalize(b - a + glm::vec3{0.f, 0.f, 1e-6f});
    const glm::vec3 at   = glm::mix(a, b, fraction);
    // Its slice there (the drawn points within a unit and a half along its length): their middle, and its top.
    glm::vec3 mid{0.f};
    float     top = -1e9f;
    int       n   = 0;
    for (const glm::vec3& v : verts)
    {
        if (za::fabs(glm::dot(v - at, axis)) <= 1.5f)
        {
            mid += v;
            top = za::fmax(top, v.z);
            n++;
        }
    }
    out = n ? glm::vec3{mid.x / n, mid.y / n, armed ? mid.z / n : top} : at;
    out.z += height * 0.01f * units::metresToUnits();
    Con_Printf("vr_mock_hand_to: %s, %.2f of the way along (%.1f units long): %.1f %.1f %.1f\n",
               name,
               fraction,
               glm::distance(a, b),
               out.x,
               out.y,
               out.z);
    return true;
}


int nearest(int seat, const char* classname, bool head, glm::vec3& target)
{
    glm::vec3 from;
    if (!origin(seat, from))
        return 0;
    progs::ServerVm vm;
    float           best  = 1e30f;
    int             found = 0;
    for (int i = svs.maxclients + 1; i < qcvm->num_edicts; i++)
    {
        const edict_t* e = EDICT_NUM(i);
        if (e->free || ZA_STRCMP(PR_GetString(e->v.classname), classname) != 0)
        {
            continue;
        }
        // (Not one already taken: a pickup put in the pack stays, undrawn and not solid, until it is removed or comes
        // back: room 8's second box of shells found the first, collected, by the hand at the holster.)
        if (!*PR_GetString(e->v.model) && static_cast<int>(e->v.solid) == SOLID_NOT)
        {
            continue;
        }
        const glm::vec3 at{e->v.origin[0], e->v.origin[1], e->v.origin[2]};
        if (glm::distance(at, from) < best)
        {
            best   = glm::distance(at, from);
            target = at;
            found  = i;
        }
    }

    if (found)
    {
        (void)box3d::limbFlesh(EDICT_NUM(found), target); // (a bent limb's origin is not in it)
    }
    if (head && found && !foegrab::headZoneCentre(EDICT_NUM(found), target))
        return -found;
    return found;
}
bool nearestMonster(int seat, glm::vec3& out)
{
    if (!sv.active)
    {
        return false;
    }
    const progs::ServerVm vm;
    const edict_t*        player = progs::loopbackPlayer(seat);
    if (!player)
        return false;
    const glm::vec3 from{player->v.origin[0], player->v.origin[1], player->v.origin[2]};
    const auto      middle = [](const edict_t* e)
    {
        return glm::vec3{(e->v.absmin[0] + e->v.absmax[0]) * 0.5f,
                         (e->v.absmin[1] + e->v.absmax[1]) * 0.5f,
                         (e->v.absmin[2] + e->v.absmax[2]) * 0.5f};
    };
    float          best    = 1e30f;
    const edict_t* nearest = progs::nearestBy(svs.maxclients + 1,
                                              1e30f,
                                              [&](const edict_t* e)
    {
        // (Not a training dummy, vr_dummy: it never dies; vrtutorial's in room 12b, nearer through the wall than the
        // arena's next wave, drew the playtest's walk out of the arena between waves.)
        const bool live = (static_cast<int>(e->v.flags) & FL_MONSTER) && e->v.health > 0.f && e->v.takedamage != 0.f &&
                          ZA_STRCMP(PR_GetString(e->v.classname), "vr_dummy") != 0;
        return live ? glm::distance(middle(e), from) : 1e30f;
    },
                                              &best);
    if (nearest)
    {
        out = middle(nearest);
    }
    return best < 1e29f;
}


int ragdoll(int seat, int part, glm::vec3& out, const glm::vec3* nearHand, const char* name)
{
    glm::vec3 from;
    if (!origin(seat, from))
        return 0;
    progs::ServerVm vm;
    return box3d::ragdollPartCentre(nearHand ? *nearHand : from, part, out, name);
}
bool walkTarget(const char* classname, const glm::vec3& at, float within, glm::vec2& target)
{
    float           best = within;
    progs::ServerVm vm;
    progs::forEachEdict(svs.maxclients + 1,
                        [&](const edict_t* e)
    {
        if (ZA_STRCMP(PR_GetString(e->v.classname), classname) != 0)
        {
            return;
        }
        const glm::vec2 mid{(e->v.absmin[0] + e->v.absmax[0]) * 0.5f, (e->v.absmin[1] + e->v.absmax[1]) * 0.5f};
        if (glm::distance(mid, glm::vec2{at.x, at.y}) < best)
        {
            best   = glm::distance(mid, glm::vec2{at.x, at.y});
            target = mid;
        }
    });

    return best < within;
}
} // namespace qvr::mocktargets
