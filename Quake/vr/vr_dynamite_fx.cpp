// vr_dynamite_fx.cpp -- a short braided cord. Its free end lags a turn or a throw, and the burning tip
// travels back along the braid as the server counts it down.

#include "vr_dynamite_fx.hpp"
#include "vr_dynamite_shape.hpp"

#include "q_types.h"
#include "q_limits.h"
#include "bspfile.h"
#include "q_sound.h"
#include "protocol.h"
#include "client.h"
#include "host.h"
#include "gl_model.h"
#include "vr_client.hpp"
#include "vr_coil.hpp"
#include "vr_emissive.hpp"
#include "vr_geom.hpp"
#include "vr_mem.hpp"
#include "vr_particles.hpp"
#include "vr_random.hpp"
#include "vr_render.hpp"
#include "vr_trace.hpp"
#include "vr_view.hpp"

#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Math/Sin.hpp"

namespace qvr::dynamite
{
namespace
{
constexpr int   audioBase = -0x120000;
constexpr int   lightBase = -0x130000;
constexpr float thickness = 0.175f; // radius in model units

struct Cord
{
    int            n{};
    glm::vec3      path[segments + 1]{};
    int            frame{-1};
    glm::vec3      last{0.f}, lag{0.f}, speed{0.f};
    glm::vec3      origin{0.f}, x{0.f}, y{0.f}, z{0.f};
    float          scale{}, left{}, pulse{};
    bool           uploaded{};
    gfx::TubeBatch batch;
    glm::vec3      at(const glm::vec3& local) const
    {
        return origin + x * local.x + z * local.z;
    }
};

struct Prop
{
    int        number{};
    Cord       seats[MAX_SPLITSEATS];
    int        emitted{-1};
    channel_t* channel{nullptr};
    float      sparks{}, smoke{}, flames{};
};

struct State
{
    za::Vector<Prop> props;
    sfx_t*           loop{nullptr};
    za::U32          seed{0x64796e61u};
};
State state; // seat-shared: one sound and particle stream per network entity, a separate drawn cord for each view

void reset()
{
    for (Prop& p : state.props)
    {
        if (p.channel)
        {
            S_StopSound(audioBase - p.number, 1);
        }
    }
    state = State{};
}
// seat-shared: lifecycle of the shared prop list
mem::Reset clientReset{"dynamite", mem::ResetEvent::ClientState, mem::ResetPhase::State, &reset};

Prop& get(int number)
{
    for (Prop& p : state.props)
    {
        if (p.number == number)
        {
            return p;
        }
    }
    Prop& p  = state.props.emplaceBack();
    p.number = number;
    return p;
}

// Use the dry crackling loop already warmed by burnfx::prepare, pitched up to a hiss.
// A stolen channel no longer belongs to us. Only move it while it still plays this prop's sound.
void hiss(Prop& p, const glm::vec3& at)
{
    if (!state.loop)
    {
        state.loop = S_PrecacheSound("vr/burn_loop.wav");
        if (!state.loop)
        {
            return;
        }
    }
    const int ent = audioBase - p.number;
    S_MixJoin();
    if (p.channel && p.channel->sfx == state.loop && p.channel->entnum == ent && p.channel->entchannel == 1)
    {
        geom::store(at, p.channel->origin);
        return;
    }
    vec3_t pos{at.x, at.y, at.z};
    S_StartSoundPitch(ent, 1, state.loop, pos, 0.5f, 1.8f, 1.65f);
    p.channel = nullptr;
    for (int i = NUM_AMBIENTS; i < NUM_AMBIENTS + MAX_DYNAMIC_CHANNELS; ++i)
    {
        channel_t& c = snd_channels[i];
        if (c.sfx == state.loop && c.entnum == ent && c.entchannel == 1)
        {
            p.channel = &c;
            break;
        }
    }
}

void burn(Prop& p, const glm::vec3& tip, float dt, float scale, float pulse)
{
    if (p.emitted == host_framecount)
    {
        return; // split views share both pools
    }
    p.emitted = host_framecount;
    hiss(p, tip);
    if (!particles::enabled() || dt <= 0.f)
    {
        return;
    }
    particles::GunParticle glow;
    glow.kind  = particles::GunParticle::Glow;
    glow.org   = tip;
    glow.scale = 1.5f * scale * pulse;
    glow.life  = dt * 1.6f;
    glow.color = {1.f, 0.12f, 0.02f, 0.85f};
    (void)particles::gunParticle(glow);

    auto rand = [](float lo, float hi) { return vrand::lcgRange(state.seed, lo, hi); };
    for (p.flames += dt * 34.f; p.flames >= 1.f; --p.flames)
    {
        particles::hotTrail(tip, {rand(-2.f, 2.f), rand(-2.f, 2.f), 7.f}, {1.f, 0.22f, 0.015f}, 0.95f, 0.09f, false);
    }
    for (p.sparks += dt * 56.f; p.sparks >= 1.f; --p.sparks)
    {
        particles::GunParticle spark;
        spark.kind    = particles::GunParticle::Spark;
        spark.org     = tip;
        spark.vel     = glm::vec3{rand(-22.f, 22.f), rand(-22.f, 22.f), rand(-5.f, 34.f)} * scale;
        spark.scale   = scale * rand(0.13f, 0.22f);
        spark.life    = rand(0.06f, 0.16f);
        spark.color   = {1.f, rand(0.42f, 0.95f), 0.11f, 1.f};
        spark.gravity = 0.085f;
        spark.streak  = 0.018f;
        (void)particles::gunParticle(spark);
    }
    for (p.smoke += dt * 10.f; p.smoke >= 1.f; --p.smoke)
    {
        particles::GunParticle puff;
        puff.org   = tip;
        puff.vel   = glm::vec3{rand(-2.f, 2.f), rand(-2.f, 2.f), rand(7.f, 12.f)} * scale;
        puff.scale = 0.42f * scale;
        puff.grow  = 3.f * scale;
        puff.turb  = 18.f;
        puff.life  = 0.48f;
        puff.color = {0.72f, 0.66f, 0.58f, 0.4f};
        (void)particles::gunParticle(puff);
    }
}

// Bend each segment a little more than the previous one, keeping its length even when a finger
// pushes along it. Each perpendicular correction turns its segment by at most the correction's
// length in units of arc. The weights sum to left^2, so no point moves more than the lag.
void shape(Cord& c)
{
    c.n            = za::min(segments, static_cast<int>(c.left * segments) + 1);
    c.path[0]      = c.at(centreline[0]);
    float previous = 0.f;
    for (int i = 1; i <= c.n; ++i)
    {
        const float     t     = i == c.n ? c.left : static_cast<float>(i) / segments;
        const glm::vec3 local = (i == c.n ? tipLocal(t) : centreline[i]) - centreline[i - 1];
        const glm::vec3 rest  = c.x * local.x + c.z * local.z;
        const float     len   = glm::length(rest);
        const glm::vec3 along = len > 0.f ? rest / len : c.z / c.scale;
        const glm::vec3 side  = c.lag - along * glm::dot(c.lag, along);
        const glm::vec3 bent  = rest + side * (t * t - previous * previous);
        c.path[i]             = c.path[i - 1] + (len > 0.f ? glm::normalize(bent) * len : glm::vec3{0.f});
        previous              = t;
    }
}

// One impulse for the deepest brush, not one per overlapping finger sphere. The thick end
// hardly gives. The free end flicks away and carries on swinging as the hand leaves.
glm::vec3 brush(const Cord& c)
{
    float     deepest = 0.f;
    glm::vec3 push{0.f};
    for (int hand = 0; hand < 2; ++hand)
    {
        for (const glm::vec4& sphere : view::drawnHandSpheres(hand))
        {
            const glm::vec3 centre{sphere};
            const float     contact = sphere.w + thickness * c.scale;
            const float     reach   = contact + c.left * fuseLength * c.scale;
            const glm::vec3 root    = centre - c.path[0];
            if (glm::dot(root, root) > reach * reach)
            {
                continue;
            }
            for (int i = 1; i <= c.n; ++i)
            {
                const glm::vec3 delta = c.path[i] - centre;
                const float     d2    = glm::dot(delta, delta);
                if (d2 >= contact * contact)
                {
                    continue;
                }
                const float d     = glm::length(delta);
                const float depth = (contact - d) * za::min(c.left, static_cast<float>(i) / segments);
                if (depth > deepest)
                {
                    deepest = depth;
                    push    = (d > 0.0001f ? delta / d : c.y / c.scale) * depth;
                }
            }
        }
    }
    return push;
}

// The free end's spring follows the uncut tip, so burning down never kicks it. Let gravity
// pull across the curve even when still. Bound the bend to stay within the server's contact
// tolerance and keep it from winding up when the player teleports or turns quickly.
void bend(Cord& c, float dt)
{
    const glm::vec3 end  = c.at(centreline[segments]);
    const glm::vec3 move = end - c.last;
    const glm::vec3 sag{0.f, 0.f, -0.65f * c.scale};
    if (c.frame != host_framecount - 1 || glm::dot(move, move) > 400.f)
    {
        c.lag   = sag;
        c.speed = glm::vec3{0.f};
    }
    else if (dt > 0.f)
    {
        c.lag -= 0.55f * move;
        shape(c);
        glm::vec3 push = brush(c);
        // The floor or wall can stop the free end too. A leaf check first avoids tracing
        // every cord in the open.
        if (worldtrace::clientSolid(c.path[c.n]))
        {
            const auto tr = worldtrace::worldOnly(c.path[0], c.path[c.n]);
            if (tr.fraction < 1.f && !tr.startsolid)
            {
                push += geom::vec(tr.plane.normal) *
                        (glm::distance(geom::vec(tr.endpos), c.path[c.n]) + thickness * c.scale);
            }
        }
        while (dt > 0.f)
        {
            const float h = za::min(dt, 0.008f);
            c.speed += ((sag - c.lag) * 280.f + push * 1700.f - c.speed * 13.f) * h;
            c.lag += c.speed * h;
            dt -= h;
            const float length = glm::length(c.lag);
            if (length > 0.95f * c.scale)
            {
                const glm::vec3 dir = c.lag / length;
                c.lag               = dir * (0.95f * c.scale);
                c.speed -= dir * za::max(0.f, glm::dot(dir, c.speed));
            }
        }
    }
    shape(c);
    c.frame = host_framecount;
    c.last  = end;
}

void setup(Prop& p, const entity_t& e, float dt)
{
    Cord&       c     = p.seats[CL_SeatIndex()];
    const float left  = 1.f - (e.qvr_fuse & 127) / 127.f;
    const bool  lit   = (e.qvr_fuse & 128) != 0;
    const float pulse = lit ? 0.9f + 0.14f * za::sin(51.f * static_cast<float>(cl.time) + p.number) : 0.f;

    // drawnEntityMatrix takes raw alias vertices. Undo their packing for the model-space centreline.
    float m[16];
    render::drawnEntityMatrix(e, e.scale ? e.scale : ENTSCALE_DEFAULT, m);
    const auto* hdr = static_cast<const aliashdr_t*>(Mod_Extradata(e.model));
    if (!hdr->scale[0] || !hdr->scale[1] || !hdr->scale[2])
    {
        return;
    }
    const glm::vec3 x     = geom::vec(m) / hdr->scale[0];
    const glm::vec3 y     = geom::vec(m + 4) / hdr->scale[1];
    const glm::vec3 z     = geom::vec(m + 8) / hdr->scale[2];
    const float     scale = glm::length(z);
    if (scale < 0.001f || glm::length(y) < 0.001f || glm::length(x) < 0.001f)
    {
        return;
    }
    c.left     = left;
    c.pulse    = pulse;
    c.x        = x;
    c.y        = y;
    c.z        = z;
    c.scale    = scale;
    c.uploaded = false;
    c.origin   = geom::vec(m + 12) - x * hdr->scale_origin[0] - y * hdr->scale_origin[1] - z * hdr->scale_origin[2];
    bend(c, dt);
    if (lit)
    {
        const glm::vec3 tip = c.path[c.n];
        emissive::powerupGlowLight(lightBase - p.number, tip, pulse, 28.f * scale, {1.f, 0.10f, 0.018f});
        burn(p, tip, dt, scale, pulse);
    }
}

// Uploaded by the first eye, never by the headless view (which has no GL frame).
gfx::TubeBatch build(const Cord& c)
{
    const float     scale = c.scale, left = c.left, pulse = c.pulse;
    const auto&     y       = c.y;
    const auto&     z       = c.z;
    const float     radius  = thickness * scale;
    const glm::vec3 ambient = glm::max(coil::lightAt(c.at(centreline[0])), glm::vec3{0.12f});
    const glm::vec3 up      = z / scale;
    const int       n       = c.n;
    const auto&     path    = c.path;

    gfx::TubeRing rings[segments + 4];
    int           count = 0;
    for (int i = 0; i <= n; ++i)
    {
        const glm::vec3 d      = path[za::min(i + 1, n)] - path[za::max(i - 1, 0)];
        const glm::vec3 along  = glm::length(d) > 0.0001f ? glm::normalize(d) : up;
        const glm::vec3 across = glm::normalize(y - along * glm::dot(along, y));
        const float     t      = i == n ? left : static_cast<float>(i) / segments;
        const float     heat   = pulse * za::max(0.f, 1.f - (left - t) * 6.f);
        rings[count++]         = {{path[i], radius},
                                  {across, 0.f},
                                  {along, t * fuseLength * scale},
                                  {ambient + glm::vec3{5.f, 0.48f, 0.06f} * heat, 0.f},
                                  {0.f, 0.f, 0.f, 0.f},
                                  {up, 0.f}};
    }
    // Close the end face with the braid shader's cut-rope disc.
    gfx::TubeRing cap = rings[count - 1];
    cap.lampDir.w     = 10.f + radius;
    rings[count++]    = cap;
    cap.mid.w         = 0.f;
    rings[count++]    = cap;
    return gfx::uploadTube({rings, static_cast<za::SizeT>(count)});
}

} // namespace

void frame()
{
    const float dt = za::clamp(static_cast<float>(cl.time - cl.oldtime), 0.f, 0.05f);
    for (int i = 0; i < cl_numvisedicts; ++i)
    {
        const entity_t* e = cl_visedicts[i];
        if (!e || !e->qvr_fuse || !e->model || e->model->type != mod_alias || e->alpha == ENTALPHA_ZERO)
        {
            continue;
        }
        const int number = client::entityNumber(e);
        if (number > 0)
        {
            setup(get(number), *e, dt);
        }
    }
}

void drawOpaque()
{
    for (Prop& p : state.props)
    {
        Cord& c = p.seats[CL_SeatIndex()];
        if (c.frame == host_framecount)
        {
            if (!c.uploaded)
            {
                c.batch    = build(c);
                c.uploaded = true;
            }
            constexpr gfx::TubeBraid braid{};
            gfx::drawTube(c.batch,
                          8,
                          {0.77f, 0.54f, 0.32f},
                          glm::normalize(glm::vec3{0.3f, 0.2f, 1.f}),
                          glm::vec3{0.f},
                          false,
                          1.f,
                          3,
                          &braid);
        }
    }
}

void endFrame()
{
    for (za::SizeT i = state.props.size(); i > 0; --i)
    {
        Prop& p = state.props[i - 1];
        if (p.channel && p.emitted != host_framecount)
        {
            S_StopSound(audioBase - p.number, 1);
            p.channel = nullptr;
        }
        bool seen = false;
        for (const Cord& c : p.seats)
        {
            seen |= c.frame == host_framecount;
        }
        if (!seen)
        {
            p = state.props.back();
            state.props.popBack();
        }
    }
}
} // namespace qvr::dynamite
