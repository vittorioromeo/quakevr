// vr_teleport.cpp -- see vr_teleport.hpp. Ported from the old engine's VR_DoTeleportation.
//
// While +teleport is held, the player's own box (as wide as he is: vr_hull_width hosting, Quake's 32 on a remote
// client; as tall as he is now, crouched too) is swept from him along the off hand's aim, up to vr_teleport_range
// units; triggers (a teleporter's, the start map's skill gates) are not solid to it, so it aims through them and lands
// beyond. Where the box stops is a spot where he fits. It is valid when the box came down on a floor or a gentle slope
// (normal z 0.75 .. 1). Otherwise (teleport2, issue #30: a wall, a steep slope, a ledge's edge) it snaps to the nearest
// spot he can stand on (resolve: the box swept there from the aimed spot, so never through a wall or a grate, a floor
// under it), vr_teleport_snap across and vr_teleport_snap_drop down at most, towards the player first; red when none.
// A grate whose gaps are narrower than the box is never aimed through (the box doesn't fit them). Landing inside a
// teleporter's trigger is allowed: the teleporter then fires (the start map's skill gates: aim into one).
// Letting go on a valid or snapped spot sends it with the move (VRBITS0_TELEPORTING); the server moves the player
// there (VR_ClientTeleport: his box must fit, as here). The aim is drawn as a line to a ghost of the player standing
// there (teleport2, his words 2026-12-10: "a ghost version of the player model", the flat TAB menu's body: his body as
// posed now, avatar::posedMesh, see-through; a fading cylinder where no body is posed), tinted: his teleport hue valid,
// amber snapped, red where it can't land.
//
// Smooth + Teleport (vr_teleport_enabled 2; archive/ROUND24.md "Teleport and smooth locomotion together"): the moving
// stick walks as ever and the turning stick's push forward aims with that stick's hand (vr_input.cpp routeSticks: back
// to the middle lands, pulled back cancels; its left and right still turn, never while it aims). +teleport works too.
// Every teleport in this mode is from the ground only (never in the air, hanging from a ledge or swimming: red), and
// arrives standing still (VR_ClientTeleport: no walk's or shove's momentum carried through).

#include "vr_seat_observations.hpp"
#include "vr_teleport.hpp"
#include "vr_hand.hpp"
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include "q_limits.h"
#include "strl_fn.h"
#include "common.h"
#include "cvar.h"
#include "cmd.h"
#include "progs.h"
#include "console.h"
#include "world.h"
#include "Zancle/Math/Fabs.hpp"
#include "vr_hands.hpp"
#include "vr_climb.hpp"
#include "cvars/vr_cvars_misc_e.hpp"
#include "cvars/vr_cvars_misc_s.hpp"
#include "cvars/vr_cvars_misc_t.hpp"
#include "vr_geom.hpp"
#include "vr_hue.hpp"
#include "vr_lines.hpp"
#include "vr_main.hpp"
#include "vr_local_motion_client.hpp"
#include "vr_seat_ctx.hpp"
#include "vr_seat_dispatch.hpp"
#include "vr_testkit.hpp"
#include "vr_trace_client.hpp"
#include "vr_teleport_fixture.hpp"
#include "vr_seat.hpp"
#include "vr_avatar.hpp"
#include "vr_mem.hpp"
#include "tunables/vr_tunables_misc_t.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/Math/Fmax.hpp"


namespace qvr::teleport
{
namespace
{

// A seat's teleport (seat::Part::Teleport): what it holds, where it aims.
struct Gesture
{
    bool      held{false};      // +teleport
    bool      stickHeld{false}; // the turning stick aiming (Smooth + Teleport: stickAim)
    int       stickHand{HAND_MAIN};
    int       aimHand{HAND_OFF}; // the hand this aim began with: the off hand for +teleport, the stick's for the stick
    bool      wasHeld{false};
    bool      impactValid{false};
    glm::vec3 impact{0.f};
    Aim       lastAim; // as last resolved (teleport2)
    int       sent{0}; // teleports sent (vr_teleport_both_test's count)
};

[[nodiscard]] Gesture& gesture()
{
    return seat::part<Gesture>(seat::current(), seat::Part::Teleport);
}

constexpr float floorNormal   = 0.75f; // a floor or a gentle slope
constexpr float aimHalfHeight = 12.f; // the aimed box's feet this far under the aim's line (its height is the player's)
constexpr float snapStep      = 12.f; // the snap's search: rings this far apart

// The ghost's mesh (avatar::posedMesh: the flat TAB menu's body), rebuilt each frame it is drawn.
struct GhostScratch
{
    za::Vector<glm::vec3>     verts;
    za::Vector<unsigned>      tris;
    za::Vector<unsigned char> parts;
    auto                      members()
    {
        return mem::list(verts, tris, parts);
    }
};
mem::Scratch<GhostScratch> ghostScratch{// seat-shared: rebuilt before each use (VR plays one seat)
                                        "teleport ghost"};

void teleportDown_f()
{
    gesture().held = true;
}

void teleportUp_f()
{
    gesture().held = false;
}

[[nodiscard]] int mode()
{
    return static_cast<int>(vr_teleport_enabled.value);
}

// Smooth + Teleport's rule: from the ground only (this machine's server's player, or a remote client's own as his
// server sends it: B3d; VR_ClientTeleport checks again).
[[nodiscard]] bool standing(const SeatCtx& ctx)
{
    if (climb::holding(HAND_OFF) || climb::holding(HAND_MAIN))
    {
        return false;
    }
    const auto player = localmotion::sample(ctx);
    return player.onGround && player.waterLevel < 2;
}

// A floor under the player's box at `at` within `drop` units: where the box comes down on it.
[[nodiscard]] za::Optional<glm::vec3> floorUnder(const glm::vec3& at, float drop, const glm::vec3& lo, const glm::vec3& hi)
{
    const auto tr = worldtrace::move(at, lo, hi, at - glm::vec3{0.f, 0.f, drop}, MOVE_NOMONSTERS);
    if (!tr || tr->startsolid || tr->allsolid || tr->fraction >= 1.f || tr->plane.normal[2] < floorNormal)
    {
        return za::nullOpt;
    }
    return za::makeOptional(worldtrace::endPos(*tr));
}

// The player's box from `from` towards `to`: where it gets, if all the way (a blocked sweep's nearer spots are other
// rings' of the snap's search).
[[nodiscard]] za::Optional<glm::vec3> sweptTo(const glm::vec3& from, const glm::vec3& to, const glm::vec3& lo, const glm::vec3& hi)
{
    const auto tr = worldtrace::move(from, lo, hi, to, MOVE_NOMONSTERS);
    if (!tr || tr->startsolid || tr->allsolid || tr->fraction < 1.f)
    {
        return za::nullOpt;
    }
    return za::makeOptional(worldtrace::endPos(*tr));
}

[[nodiscard]] glm::vec3 turnedZ(const glm::vec3& d, float degrees)
{
    const float r = glm::radians(degrees);
    const float c = za::cos(r), s = za::sin(r);
    return {d.x * c - d.y * s, d.x * s + d.y * c, 0.f};
}

// The ghost: the player's body as posed now (the flat TAB menu's, avatar::posedMesh with its head) moved to stand on
// `spot` (his origin there; facing as he does: a teleport keeps his yaw), see-through in `tint`, its faces turned away
// from the eyes left out and its outline stronger (a ghost's rim); a cylinder fading upwards where no body is posed.
// A ring on the floor under it either way.
void drawGhost(const hands::State& s, const Aim& aim, const glm::vec4& tint)
{
    const auto&     spot = aim.spot;
    const auto&     lo   = aim.mins;
    const auto&     hi   = aim.maxs;
    const glm::vec3 feet = spot + glm::vec3{0.f, 0.f, lo.z};
    GhostScratch&   g    = ghostScratch;
    if (avatar::posedMesh(g.verts, g.tris, g.parts, true) && g.tris.size() >= 3 && !g.verts.empty())
    {
        const glm::vec3 shift = spot - s.playerOrigin;
        // The way the mesh's triangles wind: their normals out from its middle.
        glm::vec3 mid{0.f};
        for (const glm::vec3& v : g.verts)
        {
            mid += v;
        }
        mid /= static_cast<float>(g.verts.size());
        float out = 0.f;
        for (za::SizeT i = 0; i + 2 < g.tris.size(); i += 3)
        {
            const glm::vec3& a = g.verts[g.tris[i]];
            out += glm::dot(glm::cross(g.verts[g.tris[i + 1]] - a, g.verts[g.tris[i + 2]] - a), a - mid);
        }
        const float     wind  = out < 0.f ? -1.f : 1.f;
        const glm::vec3 light = glm::normalize(glm::vec3{0.4f, 0.3f, 1.f});
        for (za::SizeT i = 0; i + 2 < g.tris.size(); i += 3)
        {
            const glm::vec3 a = g.verts[g.tris[i]] + shift;
            const glm::vec3 b = g.verts[g.tris[i + 1]] + shift;
            const glm::vec3 c = g.verts[g.tris[i + 2]] + shift;
            glm::vec3       n = glm::cross(b - a, c - a) * wind;
            const float     l = glm::length(n);
            if (l < 1e-6f)
            {
                continue;
            }
            n /= l;
            const float facing = glm::dot(n, glm::normalize(s.head - a));
            if (facing <= 0.f)
            {
                continue;
            }
            const float rim   = 1.f - facing;
            const float shade = 0.55f + 0.45f * za::fmax(0.f, glm::dot(n, light));
            lines::triangle(a,
                            b,
                            c,
                            {glm::min(glm::vec3{tint} * shade + glm::vec3{0.35f * rim * rim}, glm::vec3{1.f}),
                             za::clamp(tint.a * (0.3f + 0.7f * rim * rim), 0.f, 1.f)});
        }
    }
    else
    {
        // No body posed: a cylinder his size, fading upwards (issue #33's marker).
        constexpr int sides = 16;
        constexpr int bands = 4;
        const float   r     = za::fmax(hi.x, 8.f);
        const float   h     = hi.z - lo.z;
        for (int i = 0; i < sides; i++)
        {
            const glm::vec3 d0 = turnedZ({r, 0.f, 0.f}, 360.f * static_cast<float>(i) / sides);
            const glm::vec3 d1 = turnedZ({r, 0.f, 0.f}, 360.f * static_cast<float>(i + 1) / sides);
            for (int k = 0; k < bands; k++)
            {
                const glm::vec3 z0{0.f, 0.f, h * static_cast<float>(k) / bands};
                const glm::vec3 z1{0.f, 0.f, h * static_cast<float>(k + 1) / bands};
                const glm::vec4 c{glm::vec3{tint}, tint.a * 0.6f * (1.f - static_cast<float>(k) / bands)};
                lines::triangle(feet + d0 + z0, feet + d1 + z0, feet + d1 + z1, c);
                lines::triangle(feet + d0 + z0, feet + d1 + z1, feet + d0 + z1, c);
            }
        }
    }
    // The ring on the floor.
    constexpr int ringSides = 24;
    const float   ringR     = za::fmax(hi.x, 8.f) + 2.f;
    for (int i = 0; i < ringSides; i++)
    {
        const glm::vec3 up{0.f, 0.f, 0.5f};
        lines::sceneLine(feet + up + turnedZ({ringR, 0.f, 0.f}, 360.f * static_cast<float>(i) / ringSides),
                         feet + up + turnedZ({ringR, 0.f, 0.f}, 360.f * static_cast<float>(i + 1) / ringSides),
                         1.2f,
                         tint,
                         tint);
    }
}

void drawAim(const hands::State& s, const Aim& aim, int hand)
{
    // Where it can land in the player's hue (vr_teleport_hue; made in blue, 228), amber where it snapped, red where it
    // can't.
    const glm::vec4 color = aim.landing == Landing::Valid     ? hue::color(vr_teleport_hue, 0.8f, 1.f, 0.7f)
                            : aim.landing == Landing::Snapped ? glm::vec4{1.f, 0.72f, 0.2f, 0.7f}
                                                              : glm::vec4{1.f, 0.f, 0.f, 0.5f};
    const glm::vec4 faded{color.r, color.g, color.b, 0.f};

    const auto&     lo       = aim.mins;
    const glm::vec3 start    = s.pos[hand];
    const glm::vec3 feet     = aim.spot + glm::vec3{0.f, 0.f, lo.z};
    const glm::vec3 fadedEnd = glm::mix(start, feet, 0.15f);
    lines::line(start, fadedEnd, 0.6f, faded, color);
    lines::line(fadedEnd, feet, 0.6f, color, color);
    if (aim.struck)
    {
        drawGhost(s, aim, color);
    }
}

// ---- vr_teleport_both_test (Debug > Tests > Teleport: Smooth + Teleport): Smooth + Teleport on the mock headset, from
// vrtesthall's open floor (or where you stand: "here"). The moving stick walks and never teleports; the turning stick's
// push forward aims (no turning, no +moveup, the moving stick not walking meanwhile) and its return lands on the aimed
// spot standing still (momentum from the walk not carried); pulled back cancels; left and right still snap-turn; no
// teleport from the air. Then the single modes as before: 1 the stick's forward is +moveup and +teleport aims, 0
// nothing aims. Then the sticks swapped (vr_stick_swap 1): the off hand's stick aims, the main hand's walks. Ends with
// "teleport both: N passed, M failed" (each phase gives up after a few seconds: FAIL "timed out").
constexpr int bothPhaseFrames = 360; // a phase's safety net (5 s of game time)

struct BothTest
{
    bool           active{false};
    bool           here{false};
    int            phase{0};
    int            frames{0}; // in this phase
    testkit::Tally tally;
    glm::vec3      mark{0.f};  // the origin when the phase's measure began
    float          yaw{0.f};   // the view's yaw then
    float          speed{0.f}; // the horizontal speed then
    int            sentAt{0};  // teleports sent then
    glm::vec3      aimed{0.f};
    char           saved[4][32]{}; // vr_teleport_enabled, vr_snap_turn, vr_stick_swap, vr_enable_joystick_turn
};

cvar_t* const bothCvars[4] = {&vr_teleport_enabled, &vr_snap_turn, &vr_stick_swap, &vr_enable_joystick_turn};

struct BothRun
{
    BothTest&           both;
    const Gesture&      g;
    const SeatCtx&      ctx;
    const hands::State& handsState;
    void                bothCheck(bool ok, const char* what)
    {
        if (both.tally.check(ok, "teleport both", what))
        {
            Con_Printf("teleport both: ok %s\n", what);
        }
    }

    [[nodiscard]] glm::vec3 bothOrigin(const localmotion::Sample* p)
    {
        return {p->origin[0], p->origin[1], p->origin[2]};
    }

    [[nodiscard]] float bothSpeed(const localmotion::Sample* p)
    {
        return glm::length(glm::vec2{p->velocity[0], p->velocity[1]});
    }

    [[nodiscard]] float bothFlat(glm::vec3 a, glm::vec3 b)
    {
        return glm::length(glm::vec2{a.x - b.x, a.y - b.y});
    }

    [[nodiscard]] float bothYaw()
    {
        return handsState.headAngles.y;
    }

    [[nodiscard]] bool bothGrounded(const localmotion::Sample* p)
    {
        return p->onGround;
    }

    // Back to vrtesthall's open floor facing its 640 free units (unless "here").
    void bothPlace(localmotion::Sample* p)
    {
        if (!both.here)
        {
            qvr::seatobs::fixture().teleportTests.place(ctx.index(), {0.f, -288.f, 25.f}, 90.f, true);
            *p = localmotion::host().sample(ctx.index());
        }
    }

    void bothNext(const localmotion::Sample* p, const char* commands)
    {
        both.phase++;
        both.frames = 0;
        both.mark   = bothOrigin(p);
        both.yaw    = bothYaw();
        both.speed  = bothSpeed(p);
        both.sentAt = g.sent;
        if (commands)
        {
            Cbuf_AddText(commands);
        }
    }

    void bothFinish()
    {
        for (int i = 0; i < 4; i++)
        {
            Cvar_SetQuick(bothCvars[i], both.saved[i]);
        }
        Cbuf_AddText(
            "-teleport; -jump; vr_mock_stick main 0 0; vr_mock_stick off 0 0; vr_mock_hand main; vr_mock_hand off\n");
        both.tally.verdict("teleport both");
        both.active = false;
    }

    void bothTimeout(const char* what)
    {
        bothCheck(false, va("timed out: %s", what));
        bothFinish();
    }

    // Phases: each waits on its condition (the player, an aim, a landing) or a counted span the logic needs (a walk's
    // frames, a settle), and gives up after bothPhaseFrames.
    void bothTick()
    {
        auto  sample = localmotion::host().sample(ctx.index()); // bothTick tests seat 0 only
        auto* p      = sample.valid ? &sample : nullptr;
        if (!p)
        {
            if (++both.frames > bothPhaseFrames)
            {
                bothTimeout("no player");
            }
            return;
        }
        both.frames++;
        const float moved  = bothFlat(bothOrigin(p), both.mark);
        const float turned = za::fabs(geom::yawDelta(bothYaw(), both.yaw));
        const bool  aiming = g.wasHeld;
        if (aiming)
        {
            both.aimed = g.impact; // (the last aim's spot: where a release sends the player)
        }
        switch (both.phase)
        {
            case 0: // place the player, the hands pointing down ahead
                if (!bothGrounded(p) || !vrActive())
                {
                    break;
                }
                Cvar_SetQuick(&vr_teleport_enabled, "2");
                Cvar_SetQuick(&vr_snap_turn, "45");
                Cvar_SetQuick(&vr_stick_swap, "0");
                Cvar_SetQuick(&vr_enable_joystick_turn, "1");
                bothPlace(p);
                bothNext(p,
                         "vr_mock_stick main 0 0; vr_mock_stick off 0 0; vr_mock_hand main 0.2 1.1 -0.3 60 0 0; "
                         "vr_mock_hand off -0.2 1.1 -0.3 60 0 0\n");
                return;
            case 1: // settled (the place and the turn taken, on the ground): walk with the moving stick
                if (both.frames < 24 || !bothGrounded(p))
                {
                    break;
                }
                bothNext(p, "vr_mock_stick off 0 1\n");
                return;
            case 2: // half a second's walk: moved, no aim, no teleport, no turn
                if (both.frames < 36)
                {
                    if (aiming)
                    {
                        bothCheck(false, va("walking aims nothing (frame %d)", both.frames));
                    }
                    break;
                }
                bothCheck(moved > 48.f && g.sent == both.sentAt && turned < 0.5f,
                          va("the moving stick walks: %.0f units, %d teleports, turned %.1f", moved, g.sent - both.sentAt, turned));
                bothNext(p, "vr_mock_stick main 0 1\n"); // (still walking: the aim begins at a run)
                return;
            case 3: // the turning stick forward: aiming, onto a valid spot
                if (!aiming || !g.impactValid)
                {
                    break;
                }
                bothNext(p, nullptr);
                return;
            case 4: // eight frames' aim, the moving stick still pushed: slowing (not walking), not turning, no +moveup
                if ((ctx.seat().input.up.state & 1) != 0)
                {
                    bothCheck(false, "the aim is no +moveup");
                    bothFinish();
                    return;
                }
                if (both.frames < 8)
                {
                    break;
                }
                bothCheck(aiming && turned < 0.5f && bothSpeed(p) < both.speed - 10.f,
                          va("aiming: no turn (%.1f), no walk (speed %.0f -> %.0f)", turned, both.speed, bothSpeed(p)));
                bothNext(p, "vr_mock_stick main 0 0; vr_mock_stick off 0 0\n");
                both.speed = bothSpeed(p);
                return;
            case 5: // let go: the landing, on the aimed spot, standing still
                if (g.sent == both.sentAt || glm::distance(bothOrigin(p), both.aimed) > 1.f)
                {
                    break;
                }
                bothCheck(g.sent == both.sentAt + 1 && moved > 48.f && glm::distance(bothOrigin(p), both.aimed) < 1.f &&
                              bothSpeed(p) < 1.f && turned < 0.5f,
                          va("jumped %.0f units, landed %.1f from the aimed spot, speed %.0f before -> %.1f, turned %.1f",
                             moved,
                             glm::distance(bothOrigin(p), both.aimed),
                             both.speed,
                             bothSpeed(p),
                             turned));
                bothNext(p, nullptr);
                return;
            case 6: // settle, then aim again
                if (both.frames < 12)
                {
                    break;
                }
                bothNext(p, "vr_mock_stick main 0 1\n");
                return;
            case 7: // aiming: pull back to cancel
                if (!aiming)
                {
                    break;
                }
                bothNext(p, "vr_mock_stick main 0 -1\n");
                return;
            case 8: // the aim ended: back to the middle
                if (aiming)
                {
                    break;
                }
                bothNext(p, "vr_mock_stick main 0 0\n");
                return;
            case 9: // a dozen frames: no teleport, no turn
                if (both.frames < 12)
                {
                    break;
                }
                bothCheck(g.sent == both.sentAt && turned < 0.5f && moved < 1.f,
                          va("pulled back cancels: %d teleports, turned %.1f, moved %.1f", g.sent - both.sentAt, turned, moved));
                bothNext(p, "vr_mock_stick main 1 0\n");
                return;
            case 10: // the turning stick's right: a 45-degree snap, no aim
                if (turned < 1.f && both.frames < 12)
                {
                    break;
                }
                bothCheck(za::fabs(turned - 45.f) < 1.f && !aiming && g.sent == both.sentAt,
                          va("left and right still snap-turn: %.1f degrees, aiming %d", turned, aiming ? 1 : 0));
                bothNext(p, "vr_mock_stick main 0 0\n");
                return;
            case 11: // settle, then jump
                if (both.frames < 12)
                {
                    break;
                }
                bothNext(p, "+jump\n");
                return;
            case 12: // in the air: aim
                if (bothGrounded(p))
                {
                    break;
                }
                bothNext(p, "-jump; vr_mock_stick main 0 1\n");
                return;
            case 13: // aiming in the air: red; let go while still in the air
                if (!aiming)
                {
                    break;
                }
                bothCheck(!g.impactValid && !bothGrounded(p),
                          va("in the air the aim is red (valid %d)", g.impactValid ? 1 : 0));
                bothNext(p, "vr_mock_stick main 0 0\n");
                return;
            case 14: // landed by falling, a few frames on: no teleport
                if (!bothGrounded(p) || both.frames < 4)
                {
                    break;
                }
                bothCheck(g.sent == both.sentAt, va("no teleport from the air: %d sent", g.sent - both.sentAt));
                Cvar_SetQuick(&vr_teleport_enabled, "1");
                bothPlace(p);
                bothNext(p, "vr_mock_stick main 0 1\n");
                return;
            case 15: // Teleport 1 (unchanged): the turning stick's forward is +moveup, no aim
                if (both.frames < 8)
                {
                    break;
                }
                bothCheck(!aiming && (ctx.seat().input.up.state & 1) != 0,
                          va("Teleport 1: the stick's forward is +moveup, aiming %d", aiming ? 1 : 0));
                bothNext(p, "vr_mock_stick main 0 0; +teleport\n");
                return;
            case 16: // ... and +teleport aims with the off hand
                if (!aiming || !g.impactValid)
                {
                    break;
                }
                bothCheck(g.aimHand == HAND_OFF, "Teleport 1: +teleport aims with the off hand");
                bothNext(p, "-teleport\n");
                return;
            case 17:
                if (g.sent == both.sentAt || glm::distance(bothOrigin(p), both.aimed) > 1.f)
                {
                    break;
                }
                bothCheck(true, "Teleport 1: +teleport lands");
                Cvar_SetQuick(&vr_teleport_enabled, "0");
                bothNext(p, "+teleport; vr_mock_stick main 0 1\n");
                return;
            case 18: // Teleport 0: neither aims
                if (both.frames < 12)
                {
                    break;
                }
                bothCheck(!aiming && g.sent == both.sentAt, "Teleport 0: neither +teleport nor the stick aims");
                Cvar_SetQuick(&vr_teleport_enabled, "2");
                Cvar_SetQuick(&vr_stick_swap, "1");
                bothPlace(p);
                bothNext(p, "-teleport; vr_mock_stick main 0 0\n");
                return;
            case 19: // the sticks swapped (vr_stick_swap 1): the off hand's stick aims
                if (both.frames < 12)
                {
                    break;
                }
                bothNext(p, "vr_mock_stick off 0 1\n");
                return;
            case 20:
                if (!aiming || !g.impactValid)
                {
                    break;
                }
                bothCheck(g.aimHand == HAND_OFF, "sticks swapped: the off hand's stick aims with the off hand");
                bothNext(p, "vr_mock_stick off 0 0\n");
                return;
            case 21:
                if (g.sent == both.sentAt || glm::distance(bothOrigin(p), both.aimed) > 1.f)
                {
                    break;
                }
                bothCheck(bothSpeed(p) < 1.f, "sticks swapped: lands");
                bothNext(p, "vr_mock_stick main 0 1\n");
                return;
            case 22: // ... and the main hand's walks
                if (both.frames < 36)
                {
                    if (aiming)
                    {
                        bothCheck(false, va("sticks swapped: walking aims nothing (frame %d)", both.frames));
                    }
                    break;
                }
                bothCheck(moved > 48.f && g.sent == both.sentAt,
                          va("sticks swapped: the main hand's stick walks: %.0f units, %d teleports",
                             moved,
                             g.sent - both.sentAt));
                bothFinish();
                return;
            default:
                bothFinish();
                return;
        }
        if (both.frames > bothPhaseFrames)
        {
            bothTimeout(va("phase %d (teleports %d, moved %.0f, aiming %d, valid %d, on the ground %d)",
                           both.phase,
                           g.sent - both.sentAt,
                           moved,
                           aiming ? 1 : 0,
                           g.impactValid ? 1 : 0,
                           bothGrounded(p) ? 1 : 0));
        }
    }
};

void bothTest_f()
{
    if (Cmd_LocalSeat() != 0)
        return; // Exercises the primary headset and its mock sticks.
    auto& both = seat::part<BothTest>(seat::current(), seat::Part::TeleportBoth);
    if (both.active)
    {
        Con_Printf("teleport both: already running\n");
        return;
    }
    // (Run with the map's load, as headless: phase 0 waits for the player in VR, on the ground.)
    both      = BothTest{};
    both.here = Cmd_Argc() > 1 && !q_strcasecmp(Cmd_Argv(1), "here");
    for (int i = 0; i < 4; i++)
    {
        q_strlcpy(both.saved[i], bothCvars[i]->string, sizeof(both.saved[i]));
    }
    both.active = true;
    Con_Printf("teleport both: start%s\n", both.here ? " (here)" : " (vrtesthall's floor)");
}

} // namespace

void init()
{
    Cmd_AddCommand("+teleport", teleportDown_f);
    Cmd_AddCommand("-teleport", teleportUp_f);
    Cmd_AddCommand("vr_teleport_both_test", bothTest_f);
    snapTestInit();
}

Status status()
{
    const Gesture& g = gesture();
    return {g.wasHeld, g.impactValid, g.impact, g.sent, g.lastAim.landing == Landing::Snapped};
}

void playerBox(int seat, glm::vec3& lo, glm::vec3& hi)
{
    lo                = {-16.f, -16.f, -24.f};
    hi                = {16.f, 16.f, 32.f};
    const auto player = localmotion::host().sample(seat);
    if (player.valid && player.maxs.x - player.mins.x == 32.f && player.maxs.y - player.mins.y == 32.f)
    {
        lo = player.mins;
        hi = player.maxs;
    }
}

Aim resolve(int seat, const glm::vec3& start, const glm::vec3& end)
{
    Aim aim;
    playerBox(seat, aim.mins, aim.maxs);
    const auto& lo = aim.mins;
    const auto& hi = aim.maxs;
    // The aimed box: the player's width (32 wide: his own narrowed box hosting, vr_hull.hpp moveBox) and height (Quake's
    // hull's, or his crouched box's, from its feet), its feet aimHalfHeight under the line: where it stops, his box fits.
    const auto found = worldtrace::move(start, {lo.x, lo.y, -aimHalfHeight}, {hi.x, hi.y, aimHalfHeight}, end, MOVE_NORMAL);
    if (!found)
    {
        return aim;
    }
    const trace_t& tr = *found;
    aim.hit  = worldtrace::endPos(tr) + glm::vec3{0.f, 0.f, -aimHalfHeight - lo.z}; // (his origin: feet the same)
    aim.spot = aim.hit;
    if (tr.allsolid || tr.fraction >= 1.f)
    {
        return aim; // (nothing within range: no spot)
    }
    aim.struck = true;
    if (tr.plane.normal[2] >= floorNormal)
    {
        aim.landing = Landing::Valid;
        return aim;
    }

    // Snapped: the nearest spot he can stand on, his box swept there from the aimed spot (so never through a wall or a
    // grate), then down onto a floor; across in rings round it (eight ways), from the aimed spot's height and from as
    // high as the box rises over it (a ledge's lip aimed at from under it: its top; a pit's wall: its rim). Nearest by
    // the way across (half again away from the player: towards him first) and a quarter of the way up or down (a drop
    // to a wall's foot is near); the rings stop once no further one can be nearer.
    const float most = vr_teleport_snap.value;
    const float drop = vr_teleport_snap_drop.value;
    if (most <= 0.f || drop <= 0.f)
    {
        return aim;
    }
    glm::vec3 back{start.x - aim.hit.x, start.y - aim.hit.y, 0.f};
    if (glm::length(back) < 1.f)
    {
        back = {tr.plane.normal[0], tr.plane.normal[1], 0.f};
    }
    back             = glm::length(back) > 1e-3f ? glm::normalize(back) : glm::vec3{1.f, 0.f, 0.f};
    glm::vec3 raised = aim.hit;
    if (const auto up = worldtrace::move(aim.hit, lo, hi, aim.hit + glm::vec3{0.f, 0.f, most}, MOVE_NOMONSTERS);
        up && !up->startsolid && !up->allsolid)
    {
        raised = worldtrace::endPos(*up);
    }
    const bool  rises   = raised.z - aim.hit.z > snapStep;
    const float turns[] = {0.f, 45.f, -45.f, 90.f, -90.f, 135.f, -135.f, 180.f};
    float       best    = 1e30f;
    for (float r = 0.f; r <= most + 0.01f && best > r; r += snapStep)
    {
        for (int level = 0; level < (rises ? 2 : 1); level++)
        {
            const glm::vec3 from = level == 0 ? aim.hit : raised;
            const float     down = drop + (from.z - aim.hit.z);
            for (const float t : turns)
            {
                if (r == 0.f && (t != 0.f || level > 0))
                {
                    break; // (the aimed spot's own column: once)
                }
                const glm::vec3 way = turnedZ(back, t);
                const za::Optional<glm::vec3> at = r == 0.f ? za::makeOptional(from) : sweptTo(from, from + way * r, lo, hi);
                if (!at)
                {
                    continue;
                }
                if (const auto floor = floorUnder(*at, down, lo, hi))
                {
                    const float across = glm::length(glm::vec2{floor->x - aim.hit.x, floor->y - aim.hit.y});
                    const float cost   = across * (glm::dot(way, back) < -0.1f ? 1.5f : 1.f) +
                                         0.25f * za::fabs(floor->z - aim.hit.z);
                    if (cost < best)
                    {
                        best        = cost;
                        aim.spot    = *floor;
                        aim.landing = Landing::Snapped;
                    }
                }
            }
        }
    }
    return aim;
}

bool stickMode()
{
    return mode() == 2;
}

void stickAim(const SeatCtx& ctx, int hand, bool on, bool cancel)
{
    Gesture& g  = seat::part<Gesture>(ctx.mutableSeat(), seat::Part::Teleport);
    g.stickHeld = on && !cancel;
    g.stickHand = hand;
    if (cancel)
    {
        g.impactValid = false; // (never sent: wasHeld's release needs a valid spot)
    }
}

bool update(const SeatCtx& ctx, const hands::State& s, glm::vec3& target)
{
    Gesture& g = seat::part<Gesture>(ctx.mutableSeat(), seat::Part::Teleport);
    if (auto* both = seat::partIfMade<BothTest>(ctx.mutableSeat(), seat::Part::TeleportBoth); both && both->active)
        BothRun{*both, g, ctx, s}.bothTick();
    switch (snapTestTick(ctx, vrActive(), s.valid, g.lastAim, target))
    {
        case SnapAction::Show:
            drawAim(s, g.lastAim, HAND_OFF);
            return false;
        case SnapAction::Send:
            ++g.sent;
            return true;
        case SnapAction::None:
            break;
    }

    const bool button = g.held && mode() != 0;
    const bool stick  = g.stickHeld && stickMode();
    const bool aiming = (button || stick) && s.valid;
    if (aiming && !g.wasHeld)
    {
        g.aimHand = stick ? g.stickHand : HAND_OFF;
    }

    bool release = false;
    if (aiming)
    {
        g.lastAim     = resolve(ctx.index(),
                                s.playerOrigin,
                                s.pos[g.aimHand] + hands::forward(s.rot[g.aimHand]) * vr_teleport_range.value);
        g.impact      = g.lastAim.spot;
        g.impactValid = g.lastAim.landing != Landing::None && (!stickMode() || standing(ctx));
        if (!g.impactValid)
        {
            g.lastAim.landing = Landing::None; // (red: not from the air in Smooth + Teleport)
        }
        drawAim(s, g.lastAim, g.aimHand);
    }
    else if (g.wasHeld && g.impactValid)
    {
        release       = true;
        target        = g.impact;
        g.impactValid = false;
        g.sent++;
    }

    g.wasHeld = aiming;
    return release;
}

} // namespace qvr::teleport
