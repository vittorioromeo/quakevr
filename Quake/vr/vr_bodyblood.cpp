// vr_bodyblood.cpp -- see vr_bodyblood.hpp.

#include "vr_ambient.hpp"
#include "vr_random.hpp"
#include "vr_bodyblood.hpp"
#include "vr_seat_dispatch.hpp"
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include "q_items.h"
#include "render.h"
#include "client.h"
#include "gl_model.h"
#include "host.h"
#include "vr_avatar.hpp"
#include "vr_hands.hpp"
#include "cvars/vr_cvars_body.hpp"
#include "tunables/vr_tunables_misc_p.hpp"
#include "vr_goresound.hpp"
#include "vr_decals.hpp"
#include "vr_lines.hpp"
#include "vr_trace_client.hpp"
#include "vr_units.hpp"

#include "Zancle/Algorithm/Erase.hpp"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Chrono/Clock.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Exp.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/Math/Sqrt.hpp"
#include "Zancle/Random/FastNonCryptoRng.hpp"
#include "vr_geom_closest.hpp"


namespace qvr::bodyblood
{
namespace
{

// Sizes in metres of the player's body (times units::bodyScale()), as make_vrbody.py's.
constexpr float forearmLength = 0.25f;
constexpr float handLength    = 0.085f; // the wrist to the knuckles
constexpr float elbowRadius   = 0.04f;
constexpr float wristRadius   = 0.027f;
constexpr float handRadius    = 0.022f;

constexpr za::SizeT maxDrops = 64;

// Drops per second from each arm, by the damage skin (0..3); a hit adds more for a while.
constexpr float dripRate[4] = {0.f, 0.35f, 0.9f, 1.8f};

// A hand's limb, as a chain from the elbow through the wrist to the knuckles: the forearm (while
// the body is posed) and the hand (while it is drawn).
struct Limb
{
    bool      forearm{false};
    bool      hand{false};
    glm::vec3 elbow{0.f};
    glm::vec3 armWrist{0.f}; // the body's wrist, where its forearm ends
    glm::vec3 wrist{0.f};    // the drawn hand's
    glm::vec3 knuckles{0.f};
    float     m2w{1.f};
};

enum Segment : za::U8
{
    Forearm,
    Hand
};

enum class Phase : za::U8
{
    Hanging, // gathering under the limb, carried by it
    Falling,
    Speck // a splash, thrown up off the floor
};

struct Drop
{
    Phase     phase{Phase::Hanging};
    za::U8    hand{0};
    Segment   segment{Forearm};
    float     along{0.f}; // 0..1 along the segment (towards the knuckles)
    glm::vec3 pos{0.f};
    glm::vec3 vel{0.f};
    float     size{1.f}; // across, in world units
    float     age{0.f};
    float     life{0.f};   // how long it hangs, or a speck flies
    float     floorZ{0.f}; // specks: gone below it
    bool      gone{false};
};

// A second view drawn in this host frame has its own wrists, clock and emitters.
struct Emitter
{
    za::Vector<Drop> drops;
    za::Vector<Drop> splashes; // thrown up this frame, added after the others move
    Limb             limbs[2];
    glm::vec3        lastWrist[2]{glm::vec3{0.f}, glm::vec3{0.f}};
    glm::vec3        handVel[2]{glm::vec3{0.f}, glm::vec3{0.f}}; // world units per second
    bool             haveLastWrist[2]{false, false};
    float            pending[2]{0.f, 0.f}; // drops owed to each arm
    float            burst      = 0.f;     // a recent hit: more drops, fading
    int              lastHealth = 0;
    double           lastTime   = -1.0;
    int              lastFrame  = -1;
    const qmodel_t*  lastWorld  = nullptr;
    double           lastMark{-1.0};
    lightcache_t     shadeLight{};
};
seat::PerSeat<Emitter, seat::Lifetime::Client, seat::Replication::Local> emitters{"body blood"};
Emitter&                                                                 currentEmitter()
{
    return emitters.get(seat::currentCtx({}));
}


za::FastNonCryptoRng rng{static_cast<za::U64>(za::Clock::nowNanoseconds())}; // a new sequence every run

// A point on the limb's axis, the direction along it, and the limb's radius there.
bool axisPoint(const Limb& l, Segment segment, float along, glm::vec3& centre, glm::vec3& axis, float& radius)
{
    if (segment == Forearm ? !l.forearm : !l.hand)
    {
        return false;
    }
    const glm::vec3 a = segment == Forearm ? l.elbow : l.wrist;
    const glm::vec3 b = segment == Forearm ? l.armWrist : l.knuckles;
    centre            = glm::mix(a, b, along);
    axis              = geom::safeNormalize(b - a, glm::vec3{0.f, 0.f, -1.f}, 1e-4f);
    radius            = (segment == Forearm ? glm::mix(elbowRadius, wristRadius, along) : handRadius) * l.m2w;
    return true;
}

// The underside of the limb there: where blood gathers into a drop. On a level limb, below the
// axis; on an upright one, below its end.
bool underside(const Limb& l, Segment segment, float along, glm::vec3& out)
{
    glm::vec3 centre, axis;
    float     radius;
    if (!axisPoint(l, segment, along, centre, axis, radius))
    {
        return false;
    }
    const glm::vec3 down{0.f, 0.f, -1.f};
    const glm::vec3 across = down - axis * glm::dot(down, axis); // length: how level the limb is
    out                    = centre + (across + down * (1.f - glm::length(across))) * radius;
    return true;
}

// Where a new drop gathers on `hand`'s limb: anywhere on it, or, the steeper it slopes, more
// likely at its lower end, where the blood runs to.
bool pickSpot(const Limb& l, Segment& segment, float& along)
{
    if (!l.forearm && !l.hand)
    {
        return false;
    }
    segment = !l.hand ? Forearm : !l.forearm ? Hand : vrand::range(rng, 0.f, 1.f) < 0.65f ? Forearm : Hand;
    along   = vrand::range(rng, 0.1f, 0.95f);

    const glm::vec3 top    = l.forearm ? l.elbow : l.wrist;
    const glm::vec3 bottom = l.hand ? l.knuckles : l.armWrist;
    const float     slope  = geom::safeNormalize(bottom - top, glm::vec3{0.f}, 1e-4f).z; // < 0: the fingers are lower
    const float     steep  = za::clamp((za::fabs(slope) - 0.35f) / 0.5f, 0.f, 1.f);
    if (vrand::range(rng, 0.f, 1.f) < steep)
    {
        if (slope < 0.f)
        {
            segment = l.hand ? Hand : Forearm;
            along   = 1.f;
        }
        else
        {
            segment = l.forearm ? Forearm : Hand;
            along   = 0.f;
        }
    }
    return true;
}

// Close under the eyes (a hand raised to the face): no drops there, to fall across the view.
[[nodiscard]] bool nearEyes(const hands::State& s, const glm::vec3& p, float m2w)
{
    if (vr_player_gore_eye_clear.value <= 0.f)
    {
        return false; // (Your Gore: Eye Clearance 0, the default: drops at the face too)
    }
    const glm::vec2 flat{p.x - s.head.x, p.y - s.head.y};
    return p.z > s.head.z - 0.3f * m2w && glm::length(flat) < 0.5f * m2w;
}

void addDrop(Emitter& emitter, const hands::State& s, int hand, bool flung)
{
    const Limb& l = emitter.limbs[hand];
    Drop        d;
    if (emitter.drops.size() >= maxDrops || !pickSpot(l, d.segment, d.along) ||
        !underside(l, d.segment, d.along, d.pos) || nearEyes(s, d.pos, l.m2w))
    {
        return;
    }
    d.hand = static_cast<za::U8>(hand);
    d.size = vrand::range(rng, 0.006f, 0.01f) * l.m2w * za::clamp(vr_body_blood_amount.value, 0.25f, 4.f);
    if (flung)
    {
        // Thrown off the swung arm at once, a little behind its speed.
        d.phase = Phase::Falling;
        d.vel   = emitter.handVel[hand] * vrand::range(rng, 0.6f, 1.f);
    }
    else
    {
        // It hangs a moment, swelling; less just after a hit, when the blood runs faster.
        d.life = vrand::range(rng, 0.35f, 0.8f) / (1.f + emitter.burst);
    }
    emitter.drops.pushBack(d);
}

// A drop reaches a surface: specks thrown up off a floor, and a mark on it (vr_body_blood_marks: the
// chance, vr_body_blood_mark_size; at most one every 0.08 s: a steady drip would otherwise fill the
// decal budget).

void land(Emitter& emitter, const Drop& d, const glm::vec3& where, const glm::vec3& normal, float m2w)
{
    if (normal.z < 0.6f)
    {
        return; // a wall: it runs down out of sight
    }
    const float amount = za::clamp(vr_body_blood_amount.value, 0.25f, 4.f);
    goresound::drip(where, za::clamp(0.6f + 0.4f * d.size, 0.6f, 1.f));
    if (vrand::range(rng, 0.f, 1.f) < za::clamp(vr_body_blood_marks.value, 0.f, 1.f) &&
        (cl.time < emitter.lastMark || cl.time - emitter.lastMark > 0.08))
    {
        emitter.lastMark = cl.time;
        decals::drop(where,
                     vrand::range(rng, 3.5f, 6.5f) * za::clamp(vr_body_blood_mark_size.value, 0.25f, 4.f) *
                         za::sqrt(amount));
    }
    const int specks = static_cast<int>((2.f + vrand::range(rng, 0.f, 2.99f)) * za::sqrt(amount));
    for (int i = 0; i < specks && emitter.drops.size() + emitter.splashes.size() < maxDrops; i++)
    {
        Drop sp;
        sp.phase        = Phase::Speck;
        sp.pos          = where + normal * 0.1f;
        const float a   = vrand::range(rng, 0.f, 6.2831853f);
        const float out = vrand::range(rng, 0.2f, 0.6f) * m2w;
        sp.vel          = {za::cos(a) * out, za::sin(a) * out, vrand::range(rng, 0.4f, 0.9f) * m2w};
        sp.size         = d.size * vrand::range(rng, 0.3f, 0.5f);
        sp.life         = vrand::range(rng, 0.15f, 0.3f);
        sp.floorZ       = where.z;
        emitter.splashes.pushBack(sp);
    }
}

void simulate(Emitter& emitter, float dt, float m2w)
{
    const float gravity  = 9.81f * units::metresToUnits(); // real gravity, not Quake's
    const float terminal = 7.f * units::metresToUnits();
    const float fling    = 2.2f * units::metresToUnits();

    for (Drop& d : emitter.drops)
    {
        d.age += dt;
        switch (d.phase)
        {
            case Phase::Hanging:
            {
                const bool swung = glm::length(emitter.handVel[d.hand]) > fling && d.age > 0.05f;
                glm::vec3  at;
                if (!underside(emitter.limbs[d.hand], d.segment, d.along, at))
                {
                    d.phase = Phase::Falling; // the limb is gone (hidden): let it go where it was
                    d.age   = 0.f;
                    break;
                }
                const float grow = za::min(1.f, d.age / za::max(0.05f, d.life));
                d.pos            = at + glm::vec3{0.f, 0.f, -0.5f * d.size * grow};
                if (d.age >= d.life || swung)
                {
                    d.phase = Phase::Falling;
                    d.vel   = emitter.handVel[d.hand] * (swung ? vrand::range(rng, 0.6f, 1.f) : 0.8f);
                    d.age   = 0.f;
                }
                break;
            }
            case Phase::Falling:
            {
                d.vel.z              = za::max(d.vel.z - gravity * dt, -terminal);
                const glm::vec3 next = d.pos + d.vel * dt;
                const trace_t   tr   = worldtrace::world(d.pos, next);
                if (tr.startsolid || tr.allsolid)
                {
                    d.gone = true; // it started in a wall
                }
                else if (tr.fraction < 1.f)
                {
                    land(emitter, d, worldtrace::endPos(tr), worldtrace::normal(tr), m2w);
                    d.gone = true;
                }
                else
                {
                    d.pos  = next;
                    d.gone = d.age > 3.f;
                }
                break;
            }
            case Phase::Speck:
                d.vel.z -= gravity * dt;
                d.pos += d.vel * dt;
                d.gone = d.age > d.life || d.pos.z < d.floorZ;
                break;
        }
    }
    za::vectorEraseIf(emitter.drops, [](const Drop& d) { return d.gone; });
    emitter.drops.emplaceBackRange(emitter.splashes.data(), emitter.splashes.size());
    emitter.splashes.clear();
}

// How lit the player's surroundings are (the lightmap under the hands), for the drops' colour:
// the lines they are drawn with take no light of their own.

[[nodiscard]] float shade(Emitter& emitter, const hands::State& s)
{
    lightcache_t& cache = emitter.shadeLight;
    if (!cl.worldmodel)
    {
        return 1.f;
    }
    const glm::vec3 p     = (s.pos[0] + s.pos[1]) * 0.5f;
    const float     light = static_cast<float>(ambient::lightPoint(p, cache)); // 128: Quake's full light
    return za::clamp(za::max(light, 24.f) / 110.f, 0.2f, 1.4f);
}

void draw(Emitter& emitter, const hands::State& s)
{
    if (emitter.drops.empty())
    {
        return;
    }
    const float     k     = shade(emitter, s);
    const glm::vec3 blood = glm::min(glm::vec3{0.33f, 0.015f, 0.011f} * k, glm::vec3{1.f});
    const glm::vec4 solid{blood, 0.95f};
    const glm::vec4 faded{blood, 0.f};

    for (const Drop& d : emitter.drops)
    {
        switch (d.phase)
        {
            case Phase::Hanging:
            {
                // A drop swelling under the skin, with a thin neck while it is big.
                const float grow = za::min(1.f, d.age / za::max(0.05f, d.life));
                glm::vec3   at;
                if (grow > 0.4f && underside(emitter.limbs[d.hand], d.segment, d.along, at))
                {
                    lines::line(at, d.pos, d.size * 0.4f * grow, solid, solid);
                }
                lines::point(d.pos, d.size * (0.35f + 0.65f * grow), solid);
                break;
            }
            case Phase::Falling:
            {
                // Streaked along its fall, the faster the longer.
                glm::vec3   trail = -d.vel * 0.03f;
                const float len   = glm::length(trail);
                const float lo    = d.size * 0.8f;
                const float hi    = 0.1f * units::metresToUnits();
                trail             = len > 1e-4f ? trail * (za::clamp(len, lo, hi) / len) : glm::vec3{0.f, 0.f, lo};
                lines::line(d.pos, d.pos + trail, d.size * 0.8f, solid, faded);
                lines::point(d.pos, d.size, solid);
                break;
            }
            case Phase::Speck:
                lines::point(d.pos, d.size, {blood, 0.85f * (1.f - d.age / d.life)});
                break;
        }
    }
}

} // namespace

void update(const hands::State& s, const avatar::HandPose* const drawnHands[2], int damage)
{
    auto& emitter = currentEmitter();
    if (host_framecount == emitter.lastFrame)
    {
        return; // once per frame, however often the view is set up
    }
    emitter.lastFrame = host_framecount;

    if (!vr_body_blood.value || cl.worldmodel != emitter.lastWorld)
    {
        clear();
        emitter.lastWorld = cl.worldmodel;
        if (!vr_body_blood.value)
        {
            return;
        }
    }

    // Time: the game's (the drops stop with it); a long gap (a load, the view gone) starts over.
    double dtd       = emitter.lastTime < 0.0 ? 0.0 : cl.time - emitter.lastTime;
    emitter.lastTime = cl.time;
    if (dtd < 0.0 || dtd > 0.25)
    {
        clear();
        emitter.lastTime = cl.time;
        dtd              = 0.0;
    }
    const float dt = static_cast<float>(dtd);

    const float m2w   = units::metresToUnits() * units::bodyScale();
    const float girth = avatar::buildShape(avatar::bodyBuild()).limbs; // lean, athletic, brawny, feminine

    // The limbs, where they are this frame.
    for (int hand = 0; hand < 2; hand++)
    {
        Limb& l = emitter.limbs[hand];
        l       = Limb{};
        l.m2w   = m2w * girth;

        glm::vec3 wrist, direction;
        if (avatar::forearm(hand, wrist, direction))
        {
            l.forearm  = true;
            l.armWrist = wrist;
            avatar::ForearmFrame fa;
            const float          along = avatar::forearmFrame(hand, 0.f, fa)
                                             ? fa.length // (as solved: calibrated arms their own)
                                             : forearmLength * m2w * za::max(0.5f, vr_body_arm_length.value);
            l.elbow = wrist - geom::safeNormalize(direction, glm::vec3{0.f, 0.f, 1.f}, 1e-4f) * along;
        }
        if (const avatar::HandPose* hp = drawnHands[hand])
        {
            l.hand     = true;
            l.wrist    = hp->wrist;
            l.knuckles = hp->wrist + hp->forward * (handLength * m2w);
        }

        // The arm's speed (the world's: walking counts), to fling drops off a swing.
        const bool      any = l.forearm || l.hand;
        const glm::vec3 w   = l.hand ? l.wrist : l.armWrist;
        if (any && emitter.haveLastWrist[hand] && dt > 0.f)
        {
            const glm::vec3 moved = w - emitter.lastWrist[hand];
            const glm::vec3 v     = glm::length(moved) > 0.6f * m2w ? glm::vec3{0.f} : moved / dt; // a teleport
            emitter.handVel[hand] = glm::mix(emitter.handVel[hand], v, 0.5f);
        }
        else if (!any)
        {
            emitter.handVel[hand] = glm::vec3{0.f};
        }
        emitter.haveLastWrist[hand] = any;
        emitter.lastWrist[hand]     = w;
    }

    // A hit: more drops at once, fading over a couple of seconds.
    const int health = cl.stats[STAT_HEALTH];
    if (emitter.lastHealth > 0 && health > 0 && health < emitter.lastHealth)
    {
        emitter.burst = za::min(2.5f, emitter.burst + static_cast<float>(emitter.lastHealth - health) / 15.f);
    }
    emitter.lastHealth = health;
    emitter.burst *= za::exp(-dt / 1.2f);

    // New drops, from the wounds the skins show.
    damage           = za::clamp(damage, 0, 3);
    const float mult = za::clamp(vr_body_blood.value, 0.f, 4.f);
    for (int hand = 0; hand < 2; hand++)
    {
        if (damage == 0 || dt <= 0.f)
        {
            emitter.pending[hand] = 0.f;
            continue;
        }
        const float rate = (dripRate[damage] + emitter.burst * 2.f) * mult;
        emitter.pending[hand] += rate * dt * vrand::range(rng, 0.4f, 1.6f);
        while (emitter.pending[hand] >= 1.f)
        {
            emitter.pending[hand] -= 1.f;
            addDrop(emitter, s, hand, false);
        }

        // Swinging a hurt arm hard flings drops off it.
        const float speed = glm::length(emitter.handVel[hand]) / units::metresToUnits(); // m/s
        if (speed > 2.2f && vrand::range(rng, 0.f, 1.f) < (speed - 2.2f) * 1.5f * mult * damage / 3.f * dt)
        {
            addDrop(emitter, s, hand, true);
        }
    }

    if (dt > 0.f)
    {
        simulate(emitter, dt, m2w);
    }
    draw(emitter, s);
}

void clear()
{
    auto& emitter = currentEmitter();
    emitter.drops.clear();
    emitter.lastHealth = 0;
    emitter.lastMark   = -1.0;
    emitter.pending[0] = emitter.pending[1] = 0.f;
    emitter.haveLastWrist[0] = emitter.haveLastWrist[1] = false;
    emitter.handVel[0] = emitter.handVel[1] = glm::vec3{0.f};
    emitter.burst                           = 0.f;
    emitter.lastTime                        = -1.0;
}

} // namespace qvr::bodyblood
