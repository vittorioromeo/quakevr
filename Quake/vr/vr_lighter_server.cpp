// The server reads validated network poses, independent of the local view.
#include "vr_lighter_server.hpp"
#include "vr_burn_server.hpp"
#include "vr_lighter_shape.hpp"
#include "q_types.h"
#include "q_defs.h"
#include "mathlib.h"
#include "edict.h"
#include "server.h"
#include "world.h"
#include "vr_hand.hpp"
#include "vr_server.hpp"
#include "vr_protocol.hpp"
#include "vr_move.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"
#include <glm/gtc/quaternion.hpp>

namespace qvr::lighter
{
// Only dedicated ignition queries accept this small flame. Never publish it to the general heat-source list.
static bool serverWick(client_t& c, glm::vec3& p)
{
    if (!c.active || !c.spawned || !c.edict || c.edict->v.health <= 0)
        return false;
    const auto* m = server::clientMove(c.edict);
    if (!m)
        return false;
    const auto& l = m->lamp;
    if (!(l.flags & VrDrawnLamp::lighterBit) || !(l.lid & VrDrawnLamp::burning) || (l.lid & 15) < 5 || (l.lid & 15) > 8)
        return false;
    const int  hand = (l.lid & VrDrawnLamp::main) ? HAND_MAIN : HAND_OFF;
    const bool away = (l.lid & VrDrawnLamp::loose) != 0;
    if (!away && !(m->buttons & (hand ? protocol::QVR_BUTTON_MAINHANDBUSY : protocol::QVR_BUTTON_OFFHANDBUSY)))
        return false;
    p = l.lighterAt + (l.lighterRot * lighterpose::wickOffset + glm::vec3{0.f, 0.f, 0.45f}) * l.lighterScale();
    if (!(glm::distance(p, away ? m->origin : m->hands[hand].pos) < (away ? 400.f : 12.f)))
        return false;
    if (!away && m->origin != glm::vec3{0.f})
    {
        const glm::vec3 edictOrg{c.edict->v.origin[0], c.edict->v.origin[1], c.edict->v.origin[2]};
        p += edictOrg - m->origin;
    }
    return true;
}

void sampleWicks(const ServerCtx& ctx)
{
    for (int i = 0; i < svs.maxclients; ++i)
    {
        glm::vec3 p;
        if (serverWick(svs.clients[i], p))
            burnfx::serverSource(ctx, p, burnfx::Source::Lighter);
    }
}

static edict_t* contact(const glm::vec3& a, const glm::vec3& b, float radius)
{
    for (int i = 0; i < svs.maxclients; ++i)
    {
        auto&     c = svs.clients[i];
        glm::vec3 p;
        if (!serverWick(c, p))
            continue;
        const auto d = b - a;
        glm::vec3  q = a + d * za::clamp(glm::dot(p - a, d) / za::max(0.001f, glm::dot(d, d)), 0.f, 1.f);
        if (!(glm::distance(p, q) < radius))
            continue;
        const auto tr = SV_Move(&p.x, vec3_origin, vec3_origin, &q.x, MOVE_NOMONSTERS, c.edict);
        if (!tr.startsolid && tr.fraction == 1.f)
            return c.edict;
    }
    return nullptr;
}
edict_t* touchesFuse(const ServerCtx&, const glm::vec3& a, const glm::vec3& b)
{
    return contact(a, b, 1.45f);
}

bool touchesTorch(const ServerCtx&, const glm::vec3& head)
{
    return contact(head, head, 3.f) != nullptr;
}
} // namespace qvr::lighter
