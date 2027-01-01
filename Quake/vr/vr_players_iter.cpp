#include "vr_players_iter.hpp"

#include "vr_mpavatar.hpp"
#include "vr_geom.hpp"
#include "host.h"
#include "Zancle/Math/MinMax.hpp"

namespace qvr
{
namespace
{
struct PosedHands
{
    glm::vec3              pos[2]{};
    int                    frame{-2};
    int                    entity{};
    const struct qmodel_s* world{};
    bool                   flat{};
    bool                   valid{};
};
seat::PerSeat<PosedHands, seat::Lifetime::Client, seat::Replication::Local> poses{"posed hands"};

[[nodiscard]] bool fresh(const PosedHands& p, int entity, const struct qmodel_s* world)
{
    return p.valid && p.entity == entity && p.world == world && p.frame <= host_framecount &&
           p.frame >= host_framecount - 1;
}
} // namespace

void recordPlayerHands(const SeatCtx& view, bool flat, bool valid, const glm::vec3& off, const glm::vec3& main)
{
    poses.get(view) = PosedHands{{off, main}, host_framecount, view.viewEntity(), view.client().worldmodel, flat, valid};
}

bool localPlayerHands(const SeatCtx& view, glm::vec3 out[2])
{
    const PosedHands& p = poses.get(view);
    out[0]              = p.pos[0];
    out[1]              = p.pos[1];
    return fresh(p, view.viewEntity(), view.client().worldmodel);
}

za::Span<const entity_t> nonPlayerEntities(const SeatCtx& view)
{
    const auto& client = view.client();
    const int   first  = client.maxclients + 1;
    if (!view.entities() || first < 1 || first >= client.num_entities)
        return {};
    return {view.entities() + first, static_cast<za::SizeT>(client.num_entities - first)};
}

za::Span<const scoreboard_t> playerScores(const SeatCtx& view)
{
    const auto& client = view.client();
    if (!client.scores || client.maxclients <= 0)
        return {};
    return {client.scores, static_cast<za::SizeT>(za::min(client.maxclients, static_cast<int>(MAX_SCOREBOARD)))};
}

void forEachVisiblePlayer(const SeatCtx& view, za::FunctionRef<void(const PlayerSample&)> visit)
{
    const auto& client = view.client();
    const int   own    = view.viewEntity();
    if (!view.entities())
    {
        return;
    }
    if (own > 0 && own < client.num_entities)
    {
        const entity_t& e = view.entities()[own];
        const glm::vec3 o = geom::vec(e.origin);
        PlayerSample    me{own, view.index(), e, nullptr, o, view.eye(), geom::vec(client.velocity)};
        me.hasHand[0] = me.hasHand[1] = localPlayerHands(view, me.handPos);
        me.isFlat                     = poses.get(view).flat;
        visit(me);
    }
    if (client.maxclients <= 1)
    {
        return;
    }
    // A seat can be visible as both a network copy and a local rig. Use the
    // receiving view's body and velocity, but the live rig's hand positions.
    int               owner[MAX_SCOREBOARD + 1]{};
    const PosedHands* localPoses[seat::maxSeats]{};
    if (seat::inPlay() > 1)
    {
        seat::forEachLocalSeat([&](const SeatCtx& other)
        {
            if (other.client().worldmodel == client.worldmodel && other.viewEntity() <= MAX_SCOREBOARD)
            {
                localPoses[other.index()] = &poses.get(other);
                owner[other.viewEntity()] = other.index() + 1;
            }
        });
    }
    const float dt   = za::max(static_cast<float>(client.mtime[0] - client.mtime[1]), 0.01f);
    const int   last = za::min(za::min(client.maxclients, client.num_entities - 1), static_cast<int>(MAX_SCOREBOARD));
    for (int i = 1; i <= last; ++i)
    {
        const entity_t& e = view.entities()[i];
        if (i == own || e.msgtime != client.mtime[0])
        {
            continue;
        }
        const mpavatar::Avatar* a = mpavatar::of(view, i);
        if (!e.model && !a)
        {
            continue;
        }
        const glm::vec3 o = geom::vec(e.origin);
        const glm::vec3 v = (geom::vec(e.msg_origins[0]) - geom::vec(e.msg_origins[1])) / dt;
        PlayerSample    p{i, owner[i] - 1, e, a, o, o + (a ? a->head : glm::vec3{0.f, 0.f, 22.f}), v};
        if (p.localSeat >= 0)
        {
            const PosedHands& local = *localPoses[p.localSeat];
            p.isFlat                = local.flat;
            if (fresh(local, i, client.worldmodel))
            {
                p.hasHand[0] = p.hasHand[1] = true;
                p.handPos[0]                = local.pos[0];
                p.handPos[1]                = local.pos[1];
            }
        }
        if (!p.hasHand[0] && a)
        {
            p.isFlat = a->flat;
            for (int h = 0; h < 2; ++h)
            {
                if (a->hands[h].flags & (VrDrawnHand::handBit | VrDrawnHand::solveBit))
                {
                    p.hasHand[h] = true;
                    p.handPos[h] = o + a->hands[h].handOrigin;
                }
            }
        }
        visit(p);
    }
}
} // namespace qvr
