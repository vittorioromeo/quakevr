// Shared streaming for grass and moss. A seat streaming around its own camera
// keeps chunks in use by the other seats, even when their views do not overlap.
#pragma once

#include "vr_seat_ctx.hpp"
#include <glm/vec3.hpp>

namespace qvr::grass
{
struct OtherViews
{
    glm::vec3 eyes[seat::maxSeats - 1];
    int       count{0};

    explicit OtherViews(const SeatCtx& view)
    {
        if (seat::inPlay() <= 1)
        {
            return;
        }
        seat::forEachLocalSeat([&](const SeatCtx& other)
        {
            if (other.index() != view.index() && other.client().worldmodel == view.client().worldmodel)
            {
                const auto& p = other.entities()[other.viewEntity()].origin;
                eyes[count++] = glm::vec3{p[0], p[1], p[2]};
            }
        });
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
