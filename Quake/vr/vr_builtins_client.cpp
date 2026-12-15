#include "cvar.h"
#include "glquake.h"
#include "vr_local_effects.hpp"
#include "vr_seat_ctx.hpp"
#include "vr_view.hpp"
#include "vr_animrec.hpp"
#include "vr_flatxhair.hpp"
#include "vr_flatgrenade.hpp"
extern "C" cvar_t v_iyaw_level, v_iroll_level, v_ipitch_level; // (view.c)
namespace qvr::localeffects
{
namespace
{
template <class Fn>
void withView(int seatIndex, Fn fn)
{
    if (seatIndex < 0)
        return;
    seat::forEachLocalSeat([&](const SeatCtx& ctx)
    {
        if (ctx.index() != seatIndex)
            return;
        const seat::Scope scope{ctx.mutableSeat()};
        fn();
    });
}
} // namespace
// The client's own cvars the QC reads, which a dedicated server (no renderer, no view) never registers: registered
// there at their defaults when the QC asks for them, so that its QC reads Quake's defaults (and its tests do not count
// them as unknown names: MP B11 part 2). Elsewhere: none.
[[nodiscard]] const cvar_t* dedicatedClientCvar(const char* name)
{
    if (cls.state != ca_dedicated)
    {
        return nullptr;
    }
    for (cvar_t* v : {&r_wateralpha, &v_iyaw_level, &v_iroll_level, &v_ipitch_level})
    {
        if (q_strcasecmp(v->name, name) == 0)
        {
            Cvar_RegisterVariable(v);
            return v;
        }
    }
    return nullptr;
}

bool connected()
{
    return cls.state == ca_connected;
}
void animation(int seat, const char* event, int hand, const char* detail)
{
    withView(seat, [&] { animrec::event(event, hand, detail); });
}
void throwAim(int seat, int hand, const glm::vec3& at)
{
    withView(seat, [&] { flatxhair::noteThrowAim(hand, at); });
}
glm::vec3 releaseShift(int seat, int hand)
{
    glm::vec3 shift{};
    withView(seat, [&] { shift = flatgrenade::releaseShift(hand); });
    return shift;
}
selfcollide::FlameTouch mapTouch(int seat, const glm::vec3& a, const glm::vec3& b, float radius, unsigned mask)
{
    selfcollide::FlameTouch t;
    withView(seat,
             [&]
    {
        selfcollide::keepShapes();
        if (radius >= 0.f)
            t = selfcollide::flameTouch(a, b, radius, -1, mask);
    });
    return t;
}
glm::vec3 muzzle(qmodel_s* model, int slot, const glm::vec3& origin, const glm::vec3& angles)
{
    entity_t ent{};
    ent.model = model;
    for (int i = 0; i < 3; i++)
    {
        ent.origin[i] = origin[i];
        ent.angles[i] = angles[i];
    }
    const glm::vec3 muzzle = view::anchorPosition(ent,
                                                  false,
                                                  1.f,
                                                  weapons::anchor(slot, weapons::Key::MuzzleAnchor),
                                                  weapons::vec(slot,
                                                               weapons::Key::MuzzleOffsetX,
                                                               weapons::Key::MuzzleOffsetY,
                                                               weapons::Key::MuzzleOffsetZ));

    return muzzle;
}
glm::vec3 revolver(int seat, int what, int entity, int part)
{
    glm::vec3 result{-1.f};
    withView(seat,
             [&]
    {
        float swing = 0.f;
        int   num   = 0;
        bool  gun   = false;
        if (what == 60)
        {
            if (view::embeddedRevolverProbe(part, swing, num, gun))
                result = {swing, float(num), gun ? 1.f : 0.f};
        }
        else if (what == 63)
        {
            bool on = false, handle = false;
            if (view::embedPinProbe(part, on, handle, num))
                result = {on ? 1.f : 0.f, handle ? 1.f : 0.f, float(num)};
        }
        else
        {
            const bool drawn = what == 64 ? view::holsterRevolverProbe(part, swing, num)
                                          : view::worldRevolverProbe(entity, swing, num);
            result           = drawn ? glm::vec3{swing, float(num), 1.f} : glm::vec3{};
        }
    });
    return result;
}
} // namespace qvr::localeffects
