// Union the non-player movers as each local view is assembled. A second seat
// can see a different PVS, but an entity shared by two views sweeps only once.
#if defined(QVR_SERVER_TU) || defined(QVR_SHARED_TU)
    #error "Visible mover sampling is client-only"
#endif
#pragma once

#include "vr_seat_ctx.hpp"
#include "vr_geom.hpp"
#include "host.h"
#include "gl_model.h"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/MinMax.hpp"

namespace qvr
{
class VisibleMovers
{
    struct Motion
    {
        glm::vec3       at{0.f};
        int             frame{-10};
        const qmodel_t* model{nullptr};
    };
    struct Counts
    {
        int unique{}, shared{}, moved{};
    };
    seat::PerSeat<Counts, seat::Lifetime::Managed, seat::Replication::Local> counts;
    za::Vector<Motion>                                                       history;

public:
    void clear()
    {
        history.clear();
        counts = {};
    }

    [[nodiscard]] const auto& last(const SeatCtx& ctx) const
    {
        return counts.get(ctx);
    }

    // Call once for each seat, after its visible list is ready. Track actual
    // entities only. The client also appends avatar parts and other view models.
    template <class Fn>
    void visit(const SeatCtx& ctx, float range, Fn&& fn)
    {
        auto& n            = counts.get(ctx);
        n                  = {};
        const auto& client = ctx.client();
        const auto* base   = ctx.entities();
        if (!base || client.num_entities <= 0 || !ctx.visibleCount())
        {
            return;
        }
        if (history.size() < static_cast<za::SizeT>(client.num_entities))
        {
            history.resize(static_cast<za::SizeT>(client.num_entities), Motion{});
        }
        const float dt = static_cast<float>(za::max(client.time - client.oldtime, 1e-3));
        for (int i = 0; i < ctx.visibleCount(); ++i)
        {
            const entity_t* e = ctx.visible(i);
            if (!e || !e->model || e->model->type != mod_alias || e < base || e >= base + client.num_entities)
            {
                continue;
            }
            const int num = static_cast<int>(e - base);
            if (num <= client.maxclients || num == ctx.viewEntity())
            {
                continue;
            }
            Motion& previous = history[static_cast<za::SizeT>(num)];
            if (previous.frame == host_framecount)
            {
                ++n.shared;
                continue;
            }
            const glm::vec3 at = geom::vec(e->origin);
            const glm::vec3 d  = at - ctx.eye();
            if (range > 0.f && glm::dot(d, d) > range * range)
            {
                continue; // still eligible if another seat sees it up close
            }
            ++n.unique;
            if (previous.frame == host_framecount - 1 && previous.model == e->model)
            {
                const glm::vec3 move  = at - previous.at;
                const float     dist2 = glm::dot(move, move);
                if (dist2 > 0.f && dist2 < 300.f * 300.f)
                {
                    ++n.moved;
                    fn(*e->model, previous.at, at, dist2, dt);
                }
            }
            previous = Motion{at, host_framecount, e->model};
        }
    }
};
} // namespace qvr
