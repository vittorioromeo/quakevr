// Shared streaming for grass and moss. A seat streaming around its own camera
// keeps chunks in use by the other seats, even when their views do not overlap.
#pragma once

#include "vr_seat.hpp"
#include "client.h"
#include <glm/vec3.hpp>

namespace qvr::grass
{
struct OtherViews
{
    glm::vec3 eyes[seat::maxSeats - 1];
    int       count{0};

    OtherViews()
    {
        if (seat::inPlay() <= 1)
        {
            return;
        }
        for (int i = 0; i < seat::maxSeats; ++i)
        {
            const clientseat_t* c = i != seat::current().index && seat::plays(i) ? seat::netIfMade(i) : nullptr;
            if (c && c->cstatic.signon == SIGNONS && c->cstate.worldmodel == cl.worldmodel &&
                c->cstate.viewentity > 0 && c->cstate.viewentity < c->cstate.num_entities)
            {
                const auto& p = c->entities[c->cstate.viewentity].origin;
                eyes[count++] = glm::vec3{p[0], p[1], p[2]};
            }
        }
    }

    template <typename Key, typename Distance>
    [[nodiscard]] bool nearChunk(const Key& key, float reach, Distance distance) const
    {
        for (int i = 0; i < count; ++i)
        {
            if (distance(key, eyes[i]) <= reach)
            {
                return true;
            }
        }
        return false;
    }
};
} // namespace qvr::grass
