#include "vr_slide.hpp"

#include "q_types.h"

#include "cvars/vr_cvars_flat.hpp"
#include "cvars/vr_cvars_misc_f.hpp"
#include "cvars/vr_cvars_misc_s.hpp"

#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>
#include <glm/ext/scalar_constants.hpp>
#include <glm/gtc/constants.hpp>

#include "console.h"

#include "Zancle/Math/Fabs.hpp"
#include "vr_geom.hpp"

#include "tunables/vr_tunables_flat.hpp"
#include "vr_units.hpp"

#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Exp.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/Math/Sqrt.hpp"


namespace qvr::slide

{
constexpr float steerBack = 0.35f; // radians (20 degrees) round straight back where the move keys don't steer a slide

bool floorNeeded(const Slide& s, bool enabled, bool held)
{
    return (enabled && held) || s.on;
}

bool move(Slide& s, const MoveIn& in, const Tuning& t, const float* wishdir, float wishspeed, float* velocity)
{
    const bool   held    = in.held;
    const bool   pressed = held && !s.held;
    const double now     = in.now;
    // On the ground: Quake's flag, or the floor right under him and not going up (moving fast, the flag is off every
    // other move: the walk's clip down to the floor sets it only on the moves that meet it).
    // A jump: going up with the jump key held since it (QC PlayerJump clears FL_JUMPRELEASED until the key is let go).
    // Going up alone is no jump: up a ramp or a step at a slide's speed the floor's clip gives him more than jumpedUp.
    const bool      jumped = velocity[2] > jumpedUp && in.jumpHeld;
    const glm::vec3 normal = in.floorFound ? in.normal : glm::vec3{0.f, 0.f, 1.f};
    const bool      ground = in.onground || (in.floorFound && !jumped);
    const bool      landed = ground && !s.grounded;
    s.held                 = held;
    s.grounded             = ground;
    const float zWas       = s.lastZ;
    s.lastZ                = in.originZ;
    const glm::vec2 vel{velocity[0], velocity[1]};
    const float     speed = glm::length(vel);

    if (!in.enabled || !held || in.waterLevel >= 2 || !in.walking)
    {
        s.endWhy = s.on ? (!held                ? "the key let go"
                           : !in.enabled        ? "prone"
                           : in.waterLevel >= 2 ? "water"
                                                : "not a walk")
                        : s.endWhy;
        endSlide(s, now, t.cooldown);
        return false;
    }
    if (s.on && !ground)
    {
        if (jumped && !s.airborne)
        {
            s.jumpEnds++;
            s.endWhy = "a jump";
            endSlide(s, now, t.cooldown); // a jump: Quake's air move keeps the speed
        }
        else
        {
            s.airborne = true; // off a ledge: on again when he lands
            s.airSteps++;
        }
        return false;
    }
    if (s.on && s.airborne && ground)
    {
        s.airborne = false;
    }
    if (!s.on)
    {
        if (!ground || (!pressed && !landed) || speed < za::max(t.least, 1.f) ||
            now < s.cooldownUntil) // (>= 1: the boost divides by it)
        {
            if (pressed && vr_flatplay_debug.value)
            {
                Con_Printf("slide: none on the press: ground %d, speed %.0f (least %.0f), cooldown %.2f s left\n",
                           ground ? 1 : 0,
                           speed,
                           t.least,
                           za::max(0.0, s.cooldownUntil - now));
            }
            return false;
        }
        // Too tired for its first part: no slide, a plain crouch (the decision of 2026-11-10: not a weaker slide; the
        // tired run is slower already, vr_stamina_speed).
        if (t.staminaPart > 0.f && in.staminaLeft + 1e-3f < t.staminaPart)
        {
            s.tiredRefusals++;
            if (vr_flatplay_debug.value)
            {
                Con_Printf("slide: none: %.1f stamina left, its first part is %.1f\n", in.staminaLeft, t.staminaPart);
            }
            return false;
        }
        if (vr_flatplay_debug.value)
        {
            Con_Printf("slide: on at %.0f u/s (least %.0f)\n", speed, t.least);
        }
        s.on = true;
        s.starts++;
        s.groundSteps = s.airSteps = 0;
        s.startSpeed               = speed;
        s.startedAt                = now;
        s.partsPaid                = 0;
        s.staminaPaid              = 0.f; // (its first part: the caller's payParts, at once)
        const float boosted        = za::max(speed, za::min(speed + t.boost, t.top));
        velocity[0] *= boosted / speed;
        velocity[1] *= boosted / speed;
        return true;
    }
    const glm::vec2 wish = wishspeed > 1.f ? glm::vec2{wishdir[0], wishdir[1]} : glm::vec2{0.f};
    s.groundSteps++;
    // Up a step (the last move rose on a level floor: a ramp's rise is its slope's): the speed a ramp as steep would
    // have taken over the step's length, vr_flat_slide_slope * rise / speed. Stairs slow it as a ramp does.
    glm::vec2   stepped = vel;
    const float rise    = in.originZ - zWas;
    if (rise > 1.f && rise < 24.f && glm::length(glm::vec2{normal.x, normal.y}) <= 0.02f && speed > 1.f)
    {
        const float loss = t.slope * rise / za::max(speed, 100.f);
        stepped *= za::max(0.f, speed - loss) / speed;
    }
    const SlideStep st = slideStep(stepped, normal, wish, in.dt, t);
    velocity[0]        = st.vel.x;
    velocity[1]        = st.vel.y;
    if (st.ended)
    {
        s.endWhy = "slowed";
        endSlide(s, now, t.cooldown); // into the crouch (flatscreen, the key held) or his own height (a headset): the walk's friction from the next move
    }
    return true;
}

bool stepsUp(const Slide& s)
{
    return s.on && !s.airborne && s.grounded;
}


bool slideOn()
{
    return vr_flat_slide.ofThisSeat() != 0.f;
}


int slideStaminaParts()
{
    return static_cast<int>(za::clamp(vr_flat_slide_stamina_parts.value, 1.f, 6.f));
}


Tuning cvarTuning()
{
    Tuning t;
    t.least        = za::clamp(vr_flat_slide_min.value, 0.f, 400.f);
    t.top          = za::clamp(vr_flat_slide_max.value, 200.f, 1000.f);
    t.boost        = za::clamp(vr_flat_slide_boost.value, 0.f, 200.f);
    t.end          = za::clamp(vr_flat_slide_end.value, 0.f, 300.f);
    t.slope        = za::clamp(vr_flat_slide_slope.value, 0.f, 2000.f);
    t.steer        = za::clamp(vr_flat_slide_steer.value, 0.f, 180.f);
    t.friction     = za::clamp(vr_flat_slide_friction.value, 0.f, 1000.f);
    t.cooldown     = za::clamp(vr_flat_slide_cooldown.value, 0.f, 3.f);
    t.staminaPart  = 0.f; // (tuning(): the server's stamina pool)
    t.staminaStep  = za::clamp(vr_flat_slide_stamina_step.value, 0.f, 1.f);
    t.staminaParts = slideStaminaParts();
    return t;
}


void endSlide(Slide& s, double now, float cooldown)
{
    if (s.on)
    {
        s.cooldownUntil = now + cooldown;
        s.endedAt       = now;
    }
    s.on       = false;
    s.airborne = false;
}


float slideEye()
{
    // (Quake's standing eyes: its view height 22 over the box's middle, 24 over its feet.)
    return 46.f - za::clamp(vr_flat_crouch_drop.value, 0.f, 40.f) - za::clamp(vr_flat_slide_drop.value, 0.f, 14.f);
}


SlideStep slideStep(const glm::vec2& vel, const glm::vec3& normal, const glm::vec2& wish, float dt)
{
    return slideStep(vel, normal, wish, dt, cvarTuning());
}

SlideStep slideStep(const glm::vec2& vel, const glm::vec3& normal, const glm::vec2& wish, float dt, const Tuning& t)
{
    SlideStep out{vel, false};
    // Down the slope: the floor's normal leans toward the way down; its level part is the slope's sine.
    const glm::vec2 down{normal.x, normal.y};
    const float     sine = glm::length(down);
    if (sine > 0.02f)
    {
        out.vel += down * (t.slope * dt);
    }
    float speed = glm::length(out.vel);
    // The move keys turn it a little.
    const float steer = glm::radians(t.steer) * dt;
    if (steer > 0.f && speed > 1.f && glm::length(wish) > 0.1f)
    {
        const float have = za::atan2(out.vel.y, out.vel.x);
        float       want = za::atan2(wish.y, wish.x) - have;
        while (want > glm::pi<float>())
        {
            want -= 2.f * glm::pi<float>();
        }
        while (want < -glm::pi<float>())
        {
            want += 2.f * glm::pi<float>();
        }
        // Toward any way but straight back: A or D alone ask for 90 degrees off the view, and the slide's way is seldom
        // the view's (he turned the mouse, or it already curved), so a side key often asked a little behind it and
        // the old "only ahead of it" turned nothing. A key held straight back (within steerBack of it) is no brake
        // and no turn round.
        if (za::abs(want) < glm::pi<float>() - steerBack)
        {
            const float turn = have + za::clamp(want, -steer, steer);
            out.vel          = glm::vec2{za::cos(turn), za::sin(turn)} * speed;
        }
    }
    const float friction = t.friction;
    const float top      = t.top;
    const float newSpeed = za::min(za::max(0.f, speed - friction * dt), top);
    out.vel              = speed > 1e-3f ? out.vel * (newSpeed / speed) : glm::vec2{0.f};
    speed                = newSpeed;
    out.ended            = speed < t.end;
    return out;
}


} // namespace qvr::slide
