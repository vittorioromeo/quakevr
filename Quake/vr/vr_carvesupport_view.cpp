#include "vr_carvesupport_view.hpp"
#include "q_types.h"
#include "common.h"
#include "protocol.h"
#include "render.h"
#include "q_sound.h"
#include "client.h"
#include "gl_model.h"
#include "vr_audio.hpp"
#include "vr_particles.hpp"
#include "vr_brushlight.hpp"
#include "vr_seat_ctx.hpp"
#include <glm/geometric.hpp>
namespace qvr::carvesupport
{
namespace
{
struct Applied
{
    za::U32 grid{}, serial{};
    int     statics{};
};
seat::PerSeat<Applied, seat::Lifetime::Client, seat::Replication::Local> applied{"carve support"};
[[nodiscard]] bool                                                       atSpot(const float* a, const glm::vec3& b)
{
    return glm::distance(glm::vec3{a[0], a[1], a[2]}, b) < 1.f;
}

// The static sounds at the item (a flame's crackle: QC's ambientsound) silenced, or given their volume back.
void quiet(Item& it, const bool on)
{
    if (on == (it.soundVolume >= 0))
    {
        return;
    }
    S_MixJoin();
    int was = -1;
    for (int c = MAX_DYNAMIC_CHANNELS + NUM_AMBIENTS; c < total_channels; c++)
    {
        channel_t& ch = snd_channels[c];
        if (ch.sfx && atSpot(ch.origin, it.origin))
        {
            was           = on ? ch.master_vol : was;
            ch.master_vol = on ? 0 : it.soundVolume;
        }
    }
    it.soundVolume = on ? was : -1;
}

// Seat `s`'s static entities at the items drawn or not as the items are; seat 0: the flames' sounds, and the smoke and
// hiss of each put out in play.
void applyClient(const int s, clientseat_t& net, za::Vector<Item>& items)
{
    for (Item& it : items)
    {
        bool flame = false;
        for (int i = 0; i < net.cstate.num_statics; i++)
        {
            entity_t& e = net.static_entities[i];
            if (e.model && atSpot(e.origin, it.origin))
            {
                e.alpha = it.gone ? static_cast<byte>(ENTALPHA_ZERO) : e.baseline.alpha;
                flame   = true;
            }
        }
        if (s != 0)
        {
            continue;
        }
        quiet(it, it.gone);
        if (it.puff && flame)
        {
            const glm::vec3 top = it.origin + glm::vec3{0.f, 0.f, 8.f};
            (void)particles::spawn(top, glm::vec3{0.f, 0.f, 20.f}, particles::Preset::Smoke, 6);
            audio::playAt(S_PrecacheSound("vr/torch_out.wav"), top, 0.8f, 1.f);
        }
        it.puff = false;
    }
}

} // namespace

void applyToSeatsImpl(const qmodel_t* world, za::U32 grid, za::U32 serial, za::Vector<Item>& items)
{
    seat::forEachLocalSeat([&](const SeatCtx& ctx)
    {
        if (ctx.client().worldmodel != world)
            return;
        auto&     seen  = applied.get(ctx);
        const int count = ctx.client().num_statics;
        if (seen.grid == grid && seen.serial == serial && seen.statics == count)
            return;
        seen = {grid, serial, count};
        applyClient(ctx.index(), seat::netOf(ctx.mutableSeat()), items);
    });
}
// What the active view draws at this position.
[[nodiscard]] StaticFlame staticAt(const glm::vec3& at)
{
    for (int i = 0; i < cl.num_statics; i++)
    {
        const entity_t& e = cl_static_entities[i];
        if (e.model && glm::distance(glm::vec3{e.origin[0], e.origin[1], e.origin[2]}, at) < 1.f)
        {
            return e.alpha == ENTALPHA_ZERO ? StaticFlame::Hidden : StaticFlame::Shown;
        }
    }
    return StaticFlame::Missing;
}

// The static sounds at `at` that can be heard.
[[nodiscard]] int soundsAt(const glm::vec3& at)
{
    S_MixJoin();
    int n = 0;
    for (int c = MAX_DYNAMIC_CHANNELS + NUM_AMBIENTS; c < total_channels; c++)
    {
        const channel_t& ch = snd_channels[c];
        n += ch.sfx && ch.master_vol > 0 && glm::distance(glm::vec3{ch.origin[0], ch.origin[1], ch.origin[2]}, at) < 1.f
                 ? 1
                 : 0;
    }
    return n;
}

// Whether the map light at `at` is switched off (false: lit, or no light there).
[[nodiscard]] bool lightOutAt(const glm::vec3& at)
{
    for (int j = 0; j < brushlight::lightCount(); j++)
    {
        brushlight::LightView l;
        if (brushlight::lightView(j, l) && !l.generated && glm::distance(glm::vec3{l.origin}, at) < 1.f)
        {
            return l.off;
        }
    }
    return false;
}

} // namespace qvr::carvesupport
