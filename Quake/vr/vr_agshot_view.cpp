#include "vr_agshot_view.hpp"
#include "vr_hitreact.hpp"
#include "vr_geom.hpp"
#include "client.h"
#include <glm/geometric.hpp>
namespace qvr::agshotmeasure
{
Observation observedImpl(int num, int prop)
{
    Observation r{};

    if (num > 0 && num < cl.num_entities)
    {
        const entity_t& ce = cl_entities[num];
        // (stepped in the last 0.25 s: a monster's steps come a think apart, 0.1 s; the client's move lerp keeps the last)
        r.moved = glm::length(geom::vec(ce.msg_origins[0]) - geom::vec(ce.msg_origins[1])) > 0.5f ||
                  (glm::length(geom::vec(ce.currentorigin) - geom::vec(ce.previousorigin)) > 1.f &&
                   cl.time - ce.movelerpstart < 0.25);
    }

    if (cls.state == ca_connected)
    {
        r.rotated = hitreact::drawnWeaponTurn(prop, r.turn, r.offset) &&
                    (glm::length(r.turn) > 0.f || glm::length(r.offset) > 0.f);
        glm::vec3 at{}, up{};
        r.drawn = hitreact::drawnWeapon(prop, at, r.forward, up);
    }
    return r;
}
} // namespace qvr::agshotmeasure
