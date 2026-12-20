#include "vr_seat_observations.hpp"
#include "vr_ledge_debug.hpp"
#include "vr_seat_dispatch.hpp"
#include "vr_svstatus.hpp"
#include "vr_hull.hpp"
#include "vr_mem.hpp"
#include "vr_lines.hpp"
#include "cvars/vr_cvars_climb.hpp"
#include "cvars/vr_cvars_debug.hpp"
#include "Zancle/Math/MinMax.hpp"
namespace qvr::ledges
{
namespace
{
struct DrawScratch
{
    za::Vector<Mover> movers;
    za::Vector<int>   nearby;
    Map               props; // the solid props' ledges as they lie now
    za::Vector<int>   nums;  // and each one's prop
    auto              members()
    {
        return mem::list(props, nums, movers, nearby);
    }
};
mem::Scratch<DrawScratch> drawScratch{"ledges draw"};

} // namespace

void debugDraw()
{
    if (!vr_debug_ledges.value || !svstatus::local().active)
        return;
    const auto ctx = seat::currentCtx();
    if (!ctx.hasWorld())
        return;
    const auto      eye   = ctx.eye();
    const float     range = za::max(64.f, vr_debug_ledges.value > 1.f ? vr_debug_ledges.value : 512.f);
    const glm::vec3 lipColour{0.2f, 1.f, 0.3f}, trimColour{1.f, 0.9f, 0.1f}, moverColour{1.f, 0.45f, 0.9f};
    auto&           nearby  = drawScratch.nearby;
    const auto      drawMap = [&](const Map& m, const glm::vec3& offset, bool mover)
    {
        nearby.clear();
        m.nearby(eye - offset - glm::vec3{range}, eye - offset + glm::vec3{range}, nearby);
        for (const int i : nearby)
        {
            const Edge&     e = m.edges[static_cast<za::SizeT>(i)];
            const glm::vec3 a = e.a + offset, b = e.point(e.len) + offset;
            const glm::vec3 base = mover ? moverColour : lipColour;
            // (geomodledge: a world ledge reaching a carved box is drawn in 8-unit pieces, those carved away left out)
            const bool carved = m.ofWorld && hull::carvedReach(e.mins, e.maxs);
            if (!carved)
            {
                lines::glow(a, b, 0.8f, glm::vec4{base, 1.f}, glm::vec4{base, 1.f});
            }
            // Every 8 units: the way out (a tick, yellow where the drop starts further out than 2 units: a trim, a rung
            // below), and the top's depth in (grey; a short stub for a top deeper than maxDepth).
            // NOLINTNEXTLINE(bugprone-float-loop-counter,clang-analyzer-security.FloatLoopCounter): exact: k/16 start and step, no drift
            for (float t = 0.f; t <= e.len + 1e-3f; t += 8.f)
            {
                const float at = za::min(t, e.len);
                if (carved)
                {
                    const float next = za::min(t + 8.f, e.len);
                    if (carvedAway(m, e.point(at)))
                    {
                        continue;
                    }
                    if (next > at && !carvedAway(m, e.point(next)))
                    {
                        lines::glow(e.point(at) + offset,
                                    e.point(next) + offset,
                                    0.8f,
                                    glm::vec4{base, 1.f},
                                    glm::vec4{base, 1.f});
                    }
                }
                const Sample&   s    = m.sampleAt(e, at);
                const glm::vec3 p    = e.point(at) + offset;
                const glm::vec3 tick = s.dropOut > 2.f ? trimColour : base;
                lines::glow(p, p + e.out * 4.f, 0.6f, glm::vec4{tick, 1.f}, glm::vec4{tick, 0.6f});
                // (a top deeper than the map measures: a short stub)
                const float depth = s.depth >= maxDepth ? 6.f : s.depth;
                lines::line(p,
                            p - e.out * depth,
                            0.3f,
                            glm::vec4{0.85f, 0.85f, 0.85f, 0.8f},
                            glm::vec4{0.85f, 0.85f, 0.85f, 0.2f});
            }
        }
    };
    if (const Map* world = ledges::world())
    {
        drawMap(*world, glm::vec3{0.f}, false);
    }

    qvr::seatobs::fixture().ledges.collectMovers(drawScratch.movers);
    for (const auto& mover : drawScratch.movers)
        if (const Map* m = of(mover.model))
            drawMap(*m, mover.origin, true);
    // The solid props' ledges as they lie now (vr_climb_props), orange; their ticks every 8 units as above.
    if (vr_climb_props.value != 0.f)
    {
        const glm::vec3  propColour{1.f, 0.55f, 0.1f};
        Map&             props = drawScratch.props;
        za::Vector<int>& nums  = drawScratch.nums;

        qvr::seatobs::fixture().ledges.collectProps(eye, range, props, nums);
        for (const Edge& e : props.edges)
        {
            const Sample& s = props.sampleAt(e, 0.f);
            lines::glow(e.a, e.point(e.len), 0.8f, glm::vec4{propColour, 1.f}, glm::vec4{propColour, 1.f});
            // NOLINTNEXTLINE(bugprone-float-loop-counter,clang-analyzer-security.FloatLoopCounter): exact: k/16 start and step, no drift
            for (float t = 0.f; t <= e.len + 1e-3f; t += 8.f)
            {
                const glm::vec3 q    = e.point(za::min(t, e.len));
                const glm::vec3 tick = s.dropOut > 2.f ? trimColour : propColour;
                lines::glow(q, q + e.out * 4.f, 0.6f, glm::vec4{tick, 1.f}, glm::vec4{tick, 0.6f});
                lines::line(q,
                            q - e.out * za::min(s.depth, maxDepth),
                            0.3f,
                            glm::vec4{0.85f, 0.85f, 0.85f, 0.8f},
                            glm::vec4{0.85f, 0.85f, 0.85f, 0.2f});
            }
        }
    }
}

} // namespace qvr::ledges
