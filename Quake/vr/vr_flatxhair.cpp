// vr_flatxhair.cpp -- see vr_flatxhair.hpp.

#include "vr_flatxhair.hpp"
#include "keys_seat.h"
#include "vr_hand.hpp"
#include "vr_flatholster.hpp"
#include "vr_api_host.h"
#include "vr_api_runtime.h"
#include "cvars/vr_cvars_flat.hpp"
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/mat4x4.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>
#include <glm/ext/scalar_constants.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "q_limits.h"
#include "q_items.h"
#include "common.h"
#include "cmd.h"
#include "console.h"
#include "screen.h"
#include "client.h"
#include "world.h"
#include "keys.h"
#include "input.h"
#include "glquake.h"
#include "r_passes.h"
#include "host.h"
#include "vr_seat.hpp"
#include "vr_flatplay.hpp"
#include "vr_worldui.hpp"
#include "vr_flatreload.hpp"
#include "vr_flatsight.hpp"
#include "vr_flycam.hpp"
#include "vr_gadget.hpp"
#include "vr_geom.hpp"
#include "vr_gfx.hpp"
#include "vr_hands.hpp"
#include "vr_move.hpp"
#include "vr_profile.hpp"
#include "vr_stereo.hpp"
#include "vr_trace_client.hpp"
#include "tunables/vr_tunables_flat.hpp"
#include "vr_units.hpp"
#include "vr_weaponfx.hpp"
#include "vr_weapons.hpp"
#include "vr_weaponwheel.hpp"

#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Acos.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Exp.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Remainder.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/Math/Sqrt.hpp"
#include "vr_api_render.h"


namespace qvr::flatxhair
{
namespace
{

enum Style : int
{
    Dot       = 0,
    Cross     = 1,
    CrossDot  = 2,
    Circle    = 3,
    CircleDot = 4,
    Tee       = 5,
    Chevron   = 6,
    Brackets  = 7,
    StyleCount
};

constexpr float shotRange = 2048.f; // QC FireBullets: 2048 past the muzzle
constexpr float backNear  = 96.f; // QC VR_ShotBackPoint: a hand further than this off its muzzle shoots from the muzzle
constexpr float unsnapShare = 1.5f; // a snapped place lets go of the centre only this far past the snap (no flicker at its edge)
constexpr float glowWidth    = 5.f;   // the glow's reach past the lines at vr_flat_xhair_glow 1 (pixels at 1080)
constexpr float markLength   = 0.55f; // two crosshairs: each one's mark on its hand's side, this share of its size
constexpr int   discSegments = 40;    // a circle or a dot, drawn as this many pieces round it
constexpr float blockedDim = 0.35f; // a gun the wall stops from firing (flatsight::wallBlocksFire): its crosshair this dim
constexpr float dimEase = 0.06f; // its dimming (the wall, a reload) eases in and out with this time constant (seconds)
constexpr double throwFresh = 0.1; // a throw's aim (noteThrowAim) holds this long (seconds of game time) past its last word

// The last move's shot line for each hand (noteMove).
struct ShotLine
{
    bool      valid{false};
    glm::vec3 muzzle{0.f};
    glm::vec3 hand{0.f};
    glm::vec3 dir{0.f};
    // A melee weapon's blow (flatplay::strikePath: a swing or a thrust, either grip): its tip's way through the strike,
    // what it meets or its end (muzzle and hand both at its end, `dir` its last step's way).
    bool      path{false};
    int       pathCount{0};
    glm::vec3 pathPts[flatplay::strikePathMost]{};
};

// One hand's crosshair this frame, in the view's pixels from its top left.
struct Aim
{
    bool  shown{false};     // a gun in the hand: its crosshair is drawn
    bool  had{false};       // `drawn` holds last frame's place
    bool  snapped{false};   // on the centre
    bool  blocked{false};   // its trigger is stopped (the wall)
    bool  reloading{false}; // its gun is away on its reload trip (flatreload::busy)
    float dim{1.f};         // its opacity for those (eased)
    float kick{0.f}; // its gun's drawn recoil now: muzzle rise (degrees) + kick back (cm) (weaponfx::recoilOffset)
    float spread{0.f}; // its lines pushed out from the point for that and a melee blow (pixels, smoothed: vr_flat_xhair_kick)
    float melee{0.f};         // its last melee blow's kick now (pixels at 1080: vr_flat_xhair_melee_*)
    int   strikeCount{0};     // that blow's number (flatplay::lastStrike)
    bool  strikeKnown{false}; // its crosshair was shown as it began: `strikeHit` is where it said the blow would land
    glm::vec3 strikeHit{0.f};
    glm::vec3 hit{0.f};   // where its shot stops
    glm::vec2 raw{0.f};   // that, projected
    glm::vec2 drawn{0.f}; // where it is drawn (smoothed)
};

// Pellet ends since the last probe (noteTracer).
struct Pellets
{
    glm::vec3 sum{0.f};
    int       count{0};
    // On the view as they landed, against the crosshair drawn then (a gun that moves after its shot, a recoil into a wall).
    glm::vec2 offSum{0.f}; // each one's place less the hand's drawn crosshair then (pixels)
    int       offCount{0};
};

struct FlatxhairState
{
    ShotLine  shot[HAND_COUNT];
    Aim       aim[HAND_COUNT];
    Pellets   pellets[HAND_COUNT];
    int       throwHand{-1}; // the hand winding up a throw (noteThrowAim), where it would land, and when that was said
    glm::vec3 throwAt{0.f};
    double    throwWhen{-1.0};
    glm::vec3 meleeLanded{0.f}; // where the last melee blow on the world struck (noteMeleeMark)
    int       meleeMarks{0};    // blows noted, and the ones the probe has reported
    int       meleeMarksSeen{0};
    int       frame{-1};
    bool      merged{true};    // two guns drawn as one
    bool      drawnAny{false}; // last frame drew one
    glm::vec2 centre{0.f};     // the crosshair's centre (the ironsight's picture moves it)
    glm::vec2 view{1.f};       // the view's size in pixels
    glm::mat4 viewProj{1.f};   // the window view's camera, last drawn
    // The window view's camera on the frame the last move was made (the shot's line is the hit's place against the view
    // then: update), and a move made since the last frame drawn.
    glm::mat4               shotViewProj{1.f};
    bool                    shotFresh{false};
    za::Vector<gfx::Vertex> tris;
    za::Vector<gfx::Vertex> glows;
};
// splitscreen (SPLITSCREEN.md, phase 3): the current seat's (seat::Part::FlatXhair)
[[nodiscard]] FlatxhairState& st()
{
    return seat::part<FlatxhairState>(seat::current(), seat::Part::FlatXhair);
}

// vr_flat_xhair_turntest: the mouse turns the view back and forth, and each frame the crosshairs are measured (pixels
// at 1080 rows): how far each one shown moves from the frame before (its jitter) and how far its hit is off the centre.
constexpr int turnSettle = 8; // the first frames of a run are not measured (the turn starting)
struct TurnTest
{
    int    left{0};      // frames still to turn
    int    frames{0};    // the run's frames
    int    swing{0};     // frames each way
    bool   trace{false}; // a line each frame too
    float  rate{0.f};    // degrees a second asked
    float  carry{0.f};   // mouse counts owed (whole ones are sent)
    float  yawWas{0.f};  // the view's yaw last frame
    double yawSum{0.0};  // the view's turn measured (degrees, unsigned)
    double timeSum{0.0};
    int    measured{0};
    struct Hand
    {
        int       seen{0};
        int       snapped{0};
        double    stepSq{0.0}; // the shown crosshair's move from the last frame, squared
        float     stepMax{0.f};
        double    offSq{0.f}; // the hit's (raw) distance from the centre, squared
        float     offMax{0.f};
        bool      was{false};
        glm::vec2 shownWas{0.f};
    } hand[HAND_COUNT];
};
// seat-shared: a test's own (one at a time)
TurnTest turn;

template <typename T>
[[nodiscard]] float tune(const T& v, float lo, float hi)
{
    return v.value != v.value ? lo : za::clamp(v.value, lo, hi);
}

[[nodiscard]] bool playing()
{
    // (A world panel's arrow cursor is up: no crosshair, his words 2026-12-01.)
    return flatplay::active() && vr_flat_xhair.value != 0.f && !worldui::pointing() && cls.state == ca_connected &&
           cls.signon == SIGNONS && cl.worldmodel && !cl.intermission && !CL_InCutscene() &&
           scr_viewsize.value < 130.f && cl.stats[STAT_HEALTH] > 0 && Key_SeatDest() != key_menu && !cls.demoplayback;
}

// QC VR_ShotBackPoint: behind the muzzle on the shot's line, level with the hand (a wall between: the hand).
[[nodiscard]] glm::vec3 backPoint(const ShotLine& s)
{
    const float back = glm::dot(s.muzzle - s.hand, s.dir);
    if (back <= 0.f || glm::distance(s.muzzle, s.hand) > backNear)
    {
        return s.muzzle;
    }
    const glm::vec3 at = s.muzzle - s.dir * back;
    const auto      tr = worldtrace::move(s.hand, glm::vec3{0.f}, glm::vec3{0.f}, at, MOVE_NOMONSTERS);
    if (tr && (tr->fraction < 1.f || tr->startsolid))
    {
        return s.hand;
    }
    return at;
}

// Where the shot stops (QC FireBullets: from the back point, 2048 past the muzzle; monsters' models, gibs and heads; on
// through the teleporters it crosses), as seen from here: through a gate, where the view through it shows it.
[[nodiscard]] worldtrace::ShotStop shotStop(const ShotLine& s)
{
    if (s.path)
    {
        // (What the tip meets in the strike is what it strikes, step by step along its way; nothing in its reach: where
        // its tip ends, the place on the view a thing must be for the blow to land on it. Not on along the blade:
        // tilted down, that is the floor ahead.)
        for (int i = 1; i < s.pathCount; i++)
        {
            const auto part = worldtrace::shotLine(s.pathPts[i - 1], s.pathPts[i], MOVE_NORMAL | MOVE_HITGIBS | MOVE_HITMODEL);
            if (part && part->gates == 0 && glm::distance(part->at, s.pathPts[i]) > 0.01f)
            {
                return *part;
            }
        }
        const glm::vec3 end = s.pathPts[za::max(s.pathCount - 1, 0)];
        return worldtrace::ShotStop{end, end, 0};
    }
    const glm::vec3 src  = backPoint(s);
    const glm::vec3 end  = src + s.dir * (shotRange + glm::distance(s.muzzle, src));
    const auto      stop = worldtrace::shotLine(src, end, MOVE_NORMAL | MOVE_HITGIBS | MOVE_HITMODEL);
    return stop ? *stop : worldtrace::ShotStop{end, end, 0};
}

[[nodiscard]] glm::vec3 shotHit(const ShotLine& s)
{
    return shotStop(s).seen;
}

// A world point on the view (pixels from its top left); false behind the eye.
[[nodiscard]] bool project(const glm::vec3& p, glm::vec2& out, const glm::mat4& viewProj = st().viewProj)
{
    const glm::vec4 c = viewProj * glm::vec4{p, 1.f};
    if (c.w <= 1e-3f)
    {
        return false;
    }
    out = {(c.x / c.w * 0.5f + 0.5f) * st().view.x, (0.5f - c.y / c.w * 0.5f) * st().view.y};
    return true;
}

// Hand `h` winds up a throw now (noteThrowAim, fresh): its crosshair is on where it would land.
[[nodiscard]] bool flatxhairThrowing(int h)
{
    return h == st().throwHand && st().throwWhen >= 0.0 && vr_gametime - st().throwWhen <= throwFresh &&
           vr_gametime >= st().throwWhen && vr_flat_xhair_throw_aim.value != 0.f;
}

// The hand holds a gun its crosshair is for: a weapon, not the fist, not one whose crosshair is forbidden (melee).
[[nodiscard]] bool gunIn(int h)
{
    const int slot = weapons::heldSlot(h);
    return slot >= 0 && slot != weapons::fistSlot() && weapons::value(slot, weapons::Key::CrosshairMode) != 1.f;
}

// Where hand `k`'s crosshair is shown this frame (two guns as one: the one between them, or the centre).
[[nodiscard]] glm::vec2 shownAt(int k)
{
    const Aim& l = st().aim[HAND_OFF];
    const Aim& r = st().aim[HAND_MAIN];
    if (l.shown && r.shown && st().merged)
    {
        return l.snapped && r.snapped ? st().centre : (l.drawn + r.drawn) * 0.5f;
    }
    return st().aim[k].drawn;
}

// vr_flat_xhair_turntest: this frame's crosshairs into the run's sums.
void measureTurn(float px)
{
    if (turn.frames <= 0 || turn.frames - turn.left < turnSettle)
    {
        return;
    }
    turn.measured++;
    for (int k = 0; k < HAND_COUNT; k++)
    {
        TurnTest::Hand& t = turn.hand[k];
        const Aim&      a = st().aim[k];
        if (!a.shown)
        {
            t.was = false;
            continue;
        }
        const glm::vec2 at = shownAt(k);
        if (turn.trace)
        {
            Con_Printf("flatxhair frame: %d %s raw %.1f %.1f shown %.1f %.1f wall %.2f\n",
                       turn.measured,
                       k == HAND_MAIN ? "main" : "off",
                       (a.raw.x - st().centre.x) / px,
                       (a.raw.y - st().centre.y) / px,
                       (at.x - st().centre.x) / px,
                       (at.y - st().centre.y) / px,
                       flatsight::wallShot(k));
        }
        const float off = glm::distance(a.raw, st().centre) / px;
        t.seen++;
        t.snapped += a.snapped ? 1 : 0;
        t.offSq += static_cast<double>(off * off);
        t.offMax = za::max(t.offMax, off);
        if (t.was)
        {
            const float step = glm::distance(at, t.shownWas) / px;
            t.stepSq += static_cast<double>(step * step);
            t.stepMax = za::max(t.stepMax, step);
        }
        t.was      = true;
        t.shownWas = at;
    }
}

void turnReport()
{
    const double secs = za::max(turn.timeSum, 1e-6);
    Con_Printf("flatxhair turn: asked %.0f deg/s, view turned %.0f deg/s over %d frames\n",
               turn.rate,
               turn.yawSum / secs,
               turn.measured);
    for (int k = 0; k < HAND_COUNT; k++)
    {
        const TurnTest::Hand& t = turn.hand[k];
        if (t.seen <= 1)
        {
            continue;
        }
        const double n = static_cast<double>(t.seen);
        Con_Printf("flatxhair turn: %s step rms %.2f max %.1f px\n",
                   k == HAND_MAIN ? "main" : "off",
                   za::sqrt(t.stepSq / (n - 1.0)),
                   t.stepMax);
        Con_Printf("flatxhair turn: %s off rms %.2f max %.1f px snapped %d/%d\n",
                   k == HAND_MAIN ? "main" : "off",
                   za::sqrt(t.offSq / n),
                   t.offMax,
                   t.snapped,
                   t.seen);
    }
    Con_Printf("flatxhair turn: done\n");
}

// Item 10 of his flat notes 2026-11-26 ("Melee attacks should also widen the crosshair similarly to how firing weapons
// does"): hand `k`'s melee blow's kick now (pixels at 1080), added to its gun's recoil's (update): vr_flat_xhair_melee_kick
// as its strike begins, by its weapon's weight (vr_flat_xhair_melee_mass; a fist's or a prop's vr_flat_xhair_melee_fist
// of it), back in over vr_flat_xhair_melee_decay. And a new blow's crosshair as it began (the probe's landed-against-said).
[[nodiscard]] float meleeKick(int k)
{
    Aim&  a     = st().aim[k];
    float since = 0.f, mass = 0.f;
    int   count = 0;
    if (!flatplay::lastStrike(k, since, count, mass))
    {
        return 0.f;
    }
    if (count != a.strikeCount)
    {
        a.strikeCount = count;
        a.strikeKnown = a.shown && a.had;
        a.strikeHit   = a.hit;
    }
    const float decay = tune(vr_flat_xhair_melee_decay, 0.01f, 2.f);
    if (since < 0.f || since > decay * 10.f)
    {
        return 0.f;
    }
    const float share = mass > 0.f   ? za::clamp(za::sqrt(mass / tune(vr_flat_xhair_melee_mass, 0.1f, 30.f)), 0.5f, 2.f)
                        : mass < 0.f ? 1.f // (a weapon with no weight in its data: the kick as it is)
                                     : tune(vr_flat_xhair_melee_fist, 0.f, 4.f);
    return tune(vr_flat_xhair_melee_kick, 0.f, 64.f) * share * za::exp(-since / decay);
}

// Once a frame: each hand's hit, its place on the view, snapped and smoothed.
void flatxhairUpdate(int w, int h)
{
    if (st().frame == host_framecount)
    {
        return;
    }
    st().frame    = host_framecount;
    st().view     = {static_cast<float>(w), static_cast<float>(h)};
    st().viewProj = glm::make_mat4(r_matviewproj);
    // The shot's line is the last move's, and a move goes with the server's tick (72 a second), not each frame drawn:
    // at 144 frames a second every other frame drew it a frame behind the view, and turning at 360 degrees a second its
    // point swung 30 pixels off the centre and back (archive/ROUND24.md, "The visor crosshair's jitter"). The hit is
    // placed against the view of the frame its move was made in instead: the gun turns with the view, so that is where
    // it goes (its next move's line), and a centred one stays on the centre whatever the turn.
    if (st().shotFresh)
    {
        st().shotViewProj = st().viewProj;
        st().shotFresh    = false;
    }
    float sx = 0.f, sy = 0.f;
    VR_FlatCrosshairShift(&sx, &sy); // (fractions of the height, x right, y down: the ironsight's picture moved)
    st().centre = st().view * 0.5f + glm::vec2{sx, sy} * st().view.y;

    const float px      = st().view.y / 1080.f;
    const float snap    = tune(vr_flat_xhair_snap, 0.f, 200.f) * px;
    const float tau     = tune(vr_flat_xhair_smooth, 0.f, 0.5f);
    const float dt      = za::clamp(static_cast<float>(host_frametime), 0.f, 0.1f);
    const float follow  = tau > 0.f ? 1.f - za::exp(-dt / tau) : 1.f;
    const float kickTau = tune(vr_flat_xhair_kick_smooth, 0.f, 0.3f);
    for (int k = 0; k < HAND_COUNT; k++)
    {
        Aim& a = st().aim[k];
        // A shot's feedback (his words 2026-11-10): the lines pushed out from the point, the same length, as far as the
        // gun's drawn recoil kicks it now (its own Weapon Offsets > Effects rise and kick, back to rest in its Recoil
        // Time), and a melee blow's as well (meleeKick), smoothed. Each hand's, its crosshair shown or not: a blow with
        // a melee weapon (no crosshair of its own) or a fist widens the one drawn (draw).
        glm::vec3 kickPos{0.f}, kickAngles{0.f};
        weaponfx::recoilOffset(k, glm::vec3{0.f}, kickPos, kickAngles);
        a.kick               = za::fabs(kickAngles.x) + glm::length(kickPos) * 100.f / units::metresToUnits();
        a.melee              = meleeKick(k);
        const float spreadTo = za::min(tune(vr_flat_xhair_kick, 0.f, 10.f) * a.kick + a.melee,
                                       tune(vr_flat_xhair_kick_max, 0.f, 64.f)) *
                               px;
        a.spread = kickTau > 0.f ? a.spread + (spreadTo - a.spread) * (1.f - za::exp(-dt / kickTau)) : spreadTo;
        // (A melee weapon's too, whatever its own crosshair setting: on where its blow lands, flatplay::strikePath. And
        // a hand winding up a throw, whatever it holds: on where the throw would land, noteThrowAim.)
        const bool fixed  = vr_flat_xhair_static.value !=
                            0.f; // (always on the centre: no throw landing, wall or reload reaction)
        const bool throws = !fixed && flatxhairThrowing(k);
        a.shown           = st().shot[k].valid && (gunIn(k) || st().shot[k].path || throws);
        if (!a.shown)
        {
            a.had = false;
            continue;
        }
        a.blocked = !fixed && !throws && flatsight::wallBlocksFire(k);
        // (Or drawn open, its muzzle turned away by its open pose: it can't fire either.)
        a.reloading = !fixed && !throws && (flatreload::busy(k) || flatreload::openShare(k) > 0.f);
        // Dimmed while the wall stops it or it is away reloading, eased both ways (a gun that can't fire now).
        const float dimTo = za::min(a.blocked ? blockedDim : 1.f,
                                    a.reloading ? tune(vr_flat_xhair_reload_alpha, 0.f, 1.f) : 1.f);
        a.dim             = a.had ? a.dim + (dimTo - a.dim) * (1.f - za::exp(-dt / dimEase)) : dimTo;
        a.hit             = fixed ? glm::vec3{0.f} : throws ? st().throwAt : shotHit(st().shot[k]);
        if (fixed || !project(a.hit, a.raw, st().shotViewProj))
        {
            a.raw = st().centre;
        }
        const float off = glm::distance(a.raw, st().centre);
        // (Away reloading, its muzzle down at the hip: held on the centre, where it comes back to, not on the floor's hit.)
        a.snapped            = fixed || a.reloading || off <= (a.snapped && a.had ? snap * unsnapShare : snap);
        const glm::vec2 want = glm::clamp(a.snapped ? st().centre : a.raw, glm::vec2{0.f}, st().view);
        a.drawn              = a.had ? a.drawn + (want - a.drawn) * follow : want;
        a.had                = true;
    }
    const Aim& l = st().aim[HAND_OFF];
    const Aim& r = st().aim[HAND_MAIN];
    if (l.shown && r.shown)
    {
        const float apart = glm::distance(l.drawn, r.drawn);
        st().merged       = (l.snapped && r.snapped) || apart <= (st().merged ? snap * unsnapShare : snap);
    }
    else
    {
        st().merged = true;
    }
    measureTurn(px);
}

// ---------------------------------------------------------------------------------------------------------------------
// Drawing: in the view's pixels, each edge antialiased by its coverage (a one-pixel ramp across the true edge).

struct Ink
{
    glm::vec3 rgb{1.f};
    float     alpha{1.f};
    bool      glow{false}; // added (premultiplied with no alpha)
};

[[nodiscard]] gfx::Vertex vert(const glm::vec2& p, const Ink& ink, float a)
{
    const float alpha = ink.alpha * a;
    gfx::Vertex v;
    v.pos   = {p.x / st().view.x * 2.f - 1.f, 1.f - p.y / st().view.y * 2.f, 0.f};
    v.color = {ink.rgb * alpha, ink.glow ? 0.f : alpha};
    return v;
}

void quad(za::Vector<gfx::Vertex>& out, const gfx::Vertex& a, const gfx::Vertex& b, const gfx::Vertex& c, const gfx::Vertex& d)
{
    out.pushBack(a);
    out.pushBack(b);
    out.pushBack(c);
    out.pushBack(a);
    out.pushBack(c);
    out.pushBack(d);
}

// A box about `c` along `u` (unit) and its perpendicular: solid within half sizes `in`, fading to nothing at `outer`.
void box(const glm::vec2& c, const glm::vec2& u, const glm::vec2& in, const glm::vec2& outer, const Ink& ink)
{
    za::Vector<gfx::Vertex>& out = ink.glow ? st().glows : st().tris;
    const glm::vec2          v{-u.y, u.x};
    const float              xs[4] = {-outer.x, -in.x, in.x, outer.x};
    const float              ys[4] = {-outer.y, -in.y, in.y, outer.y};
    // (Thinner than the ramp: dimmer, as its coverage.)
    const float thin = za::min(1.f, za::min(outer.x + in.x, outer.y + in.y));
    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            const auto at = [&](int x, int y)
            {
                const float a = (x == 0 || x == 3 || y == 0 || y == 3) ? 0.f : thin;
                return vert(c + u * xs[x] + v * ys[y], ink, a);
            };
            quad(out, at(i, j), at(i + 1, j), at(i + 1, j + 1), at(i, j + 1));
        }
    }
}

// A line from `a` to `b`, `width` across, square ends: its own edges ramped (`ramp` 1 pixel), or a glow `ramp` wide.
void bar(const glm::vec2& a, const glm::vec2& b, float width, float grow, float ramp, const Ink& ink)
{
    const glm::vec2 d   = b - a;
    const float     len = glm::length(d);
    const glm::vec2 u   = len > 1e-4f ? d / len : glm::vec2{1.f, 0.f};
    const glm::vec2 half{len * 0.5f + grow, width * 0.5f + grow};
    if (ink.glow)
    {
        box((a + b) * 0.5f, u, half, half + ramp, ink);
        return;
    }
    box((a + b) * 0.5f, u, glm::max(half - ramp * 0.5f, glm::vec2{0.f}), half + ramp * 0.5f, ink);
}

// A ring about `c` from radius `r0` to `r1` (0: a disc), with the same edges.
void ring(const glm::vec2& c, float r0, float r1, float grow, float ramp, const Ink& ink)
{
    za::Vector<gfx::Vertex>& out = ink.glow ? st().glows : st().tris;
    r0                           = r0 > 0.f ? za::max(0.f, r0 - grow) : 0.f;
    r1 += grow;
    // The radii across it and the opacity at each.
    float       rs[4];
    float       as[4];
    int         n    = 0;
    const float thin = za::min(1.f, (r1 - r0) / za::max(ramp, 1e-3f) + (r0 <= 0.f ? 1.f : 0.f));
    if (ink.glow)
    {
        if (r0 > 0.f)
        {
            rs[n] = za::max(0.f, r0 - ramp), as[n++] = 0.f;
        }
        rs[n] = r0, as[n++] = 1.f;
        rs[n] = r1, as[n++] = 1.f;
        rs[n] = r1 + ramp, as[n++] = 0.f;
    }
    else
    {
        if (r0 > 0.f)
        {
            rs[n] = za::max(0.f, r0 - ramp * 0.5f), as[n++] = 0.f;
            rs[n] = za::min(r0 + ramp * 0.5f, (r0 + r1) * 0.5f), as[n++] = thin;
        }
        else
        {
            rs[n] = 0.f, as[n++] = thin;
        }
        rs[n] = za::max(r1 - ramp * 0.5f, r0 > 0.f ? (r0 + r1) * 0.5f : 0.f), as[n++] = thin;
        rs[n] = r1 + ramp * 0.5f, as[n++] = 0.f;
    }
    for (int s = 0; s < discSegments; s++)
    {
        const float     t0 = 2.f * glm::pi<float>() * static_cast<float>(s) / discSegments;
        const float     t1 = 2.f * glm::pi<float>() * static_cast<float>(s + 1) / discSegments;
        const glm::vec2 e0{za::cos(t0), za::sin(t0)}, e1{za::cos(t1), za::sin(t1)};
        for (int i = 0; i + 1 < n; i++)
        {
            quad(out,
                 vert(c + e0 * rs[i], ink, as[i]),
                 vert(c + e1 * rs[i], ink, as[i]),
                 vert(c + e1 * rs[i + 1], ink, as[i + 1]),
                 vert(c + e0 * rs[i + 1], ink, as[i + 1]));
        }
    }
}

// The shape about `c` in one ink: grown by `grow` (the outline's), ramped by `ramp` (1 pixel; the glow's reach).
// `side`: -1 the left hand's mark, 1 the right's, 0 none. `spread`: the shot's feedback (Aim::spread, pixels): every
// line pushed that much further out from the point, its length kept (the cross's gap widened, the circle's radius, the
// brackets' box, the chevron dropped; the dot alone has no lines to move).
void shape(const glm::vec2& c, int style, float grow, float ramp, int side, float spread, const Ink& ink)
{
    const float px    = st().view.y / 1080.f;
    const float size0 = tune(vr_flat_xhair_size, 1.f, 64.f) * px;
    const float thick = tune(vr_flat_xhair_thickness, 0.5f, 12.f) * px;
    const float gap   = za::min(tune(vr_flat_xhair_gap, 0.f, 48.f) * px, size0 * 0.9f) + spread;
    const float size  = size0 + spread;
    const float dot   = za::max(thick * 0.75f, 1.f);
    const auto  arm   = [&](const glm::vec2& way) { bar(c + way * gap, c + way * size, thick, grow, ramp, ink); };
    switch (style)
    {
        case Dot:
            ring(c, 0.f, za::max(dot, size0 * 0.25f), grow, ramp, ink);
            break;
        case Cross:
        case CrossDot:
            arm({1.f, 0.f});
            arm({-1.f, 0.f});
            arm({0.f, 1.f});
            arm({0.f, -1.f});
            if (style == CrossDot)
            {
                ring(c, 0.f, dot, grow, ramp, ink);
            }
            break;
        case Circle:
        case CircleDot:
            ring(c, za::max(size - thick, 0.f), size, grow, ramp, ink);
            if (style == CircleDot)
            {
                ring(c, 0.f, dot, grow, ramp, ink);
            }
            break;
        case Tee:
            arm({1.f, 0.f});
            arm({-1.f, 0.f});
            arm({0.f, 1.f});
            ring(c, 0.f, dot, grow, ramp, ink);
            break;
        case Chevron:
        {
            // A "^" whose tip is on the point, its legs down and out.
            const glm::vec2 left = glm::normalize(glm::vec2{-1.f, 1.2f}), right = glm::normalize(glm::vec2{1.f, 1.2f});
            const glm::vec2 tip = c + glm::vec2{0.f, gap * 0.5f};
            bar(tip, tip + left * size0, thick, grow, ramp, ink);
            bar(tip, tip + right * size0, thick, grow, ramp, ink);
            ring(c, 0.f, dot, grow, ramp, ink);
            break;
        }
        default: // Brackets: the four corners of a box `size` from the point, and the dot on it.
        {
            const float l = size0 * 0.45f;
            for (int sx = -1; sx <= 1; sx += 2)
            {
                for (int sy = -1; sy <= 1; sy += 2)
                {
                    const glm::vec2 k = c + glm::vec2{sx * size, sy * size};
                    bar(k, k - glm::vec2{sx * l, 0.f}, thick, grow, ramp, ink);
                    bar(k - glm::vec2{0.f, sy * (thick * 0.5f)}, k - glm::vec2{0.f, sy * l}, thick, grow, ramp, ink);
                }
            }
            ring(c, 0.f, dot, grow, ramp, ink);
            break;
        }
    }
    if (side != 0)
    {
        // Its hand's mark: a short upright line outside it on that side.
        const float x    = static_cast<float>(side) * (size + gap - spread + thick * 2.f);
        const float half = size0 * markLength * 0.5f;
        bar(c + glm::vec2{x, -half}, c + glm::vec2{x, half}, thick, grow, ramp, ink);
    }
}

void drawLists()
{
    const auto flush = [](za::Vector<gfx::Vertex>& v)
    {
        if (!v.empty())
        {
            gfx::draw({v.data(), v.size()},
                      glm::mat4{1.f},
                      {.shade      = gfx::Shade::Color,
                       .blend      = gfx::Blend::Premultiplied,
                       .depthTest  = false,
                       .depthWrite = false,
                       .clipSpace  = true});
        }
        v.clear();
    };
    flush(st().glows);
    flush(st().tris);
}

// One crosshair at `c`: glow, outline, lines.
void one(const glm::vec2& c, int side, float dim, float spread)
{
    const gadget::VisorColors colors = gadget::visorColors();
    // The frame's green at full brightness (the visor's own line is a dim one, on a dark face).
    const float     peak    = za::max(za::max(colors.line.r, colors.line.g), za::max(colors.line.b, 1e-3f));
    const glm::vec3 lineRgb = glm::min(colors.line / peak, glm::vec3{1.f});
    const float     opacity = tune(vr_flat_xhair_opacity, 0.f, 1.f) * dim * flatsight::crosshairFade() *
                              flatholster::crosshairAlpha() * // (faded out under the holster menu: vr_flatholster.cpp)
                              weaponwheel::crosshairAlpha();  // (and under the weapon wheel: vr_weaponwheel.cpp)
    if (opacity <= 0.f)
    {
        return;
    }
    const int   style   = static_cast<int>(tune(vr_flat_xhair_style, 0.f, static_cast<float>(StyleCount - 1)));
    const float px      = st().view.y / 1080.f;
    const float glow    = tune(vr_flat_xhair_glow, 0.f, 2.f);
    const float outline = tune(vr_flat_xhair_outline, 0.f, 6.f) * px;
    if (glow > 0.f)
    {
        shape(c, style, outline, glowWidth * px * za::max(glow, 0.5f), side, spread, {lineRgb, 0.35f * glow * opacity, true});
    }
    if (outline > 0.f)
    {
        shape(c, style, outline, 1.f, side, spread, {colors.face * 0.5f, 0.75f * opacity, false});
    }
    drawLists(); // (the outline under the lines, whatever their order)
    shape(c, style, 0.f, 1.f, side, spread, {lineRgb, opacity, false});
    drawLists();
}

void draw(qvk_image target, int x, int y, int w, int h)
{
    flatxhairUpdate(w, h);
    st().drawnAny    = false;
    const Aim&     l = st().aim[HAND_OFF];
    const Aim&     r = st().aim[HAND_MAIN];
    const qvk_pass pass{.name = "flat crosshair", .color = {{.image = target, .load = QVK_LOAD}}, .area = {x, y, w, h}};
    qvk_cmd* const c = R_BeginPass(QVK_WINDOW, &pass, 1, nullptr);
    const qvk_view none{};
    qvk_set_view(c, &none);
    if (l.shown && r.shown && !st().merged)
    {
        one(l.drawn, -1, l.dim, l.spread);
        one(r.drawn, 1, r.dim, r.spread);
    }
    else if (l.shown && r.shown)
    {
        // (One for both: as bright as the brighter, the gun still able to fire; spread as the more kicked of the two.)
        one(shownAt(HAND_MAIN), 0, za::max(l.dim, r.dim), za::max(l.spread, r.spread));
    }
    else if (l.shown || r.shown)
    {
        // (The other hand's melee blow widens it too: no crosshair of its own.)
        const Aim& a = l.shown ? l : r;
        one(a.drawn, 0, a.dim, za::max(l.spread, r.spread));
    }
    else
    {
        // (No gun: where he looks, for the hands, the grab and the punch; a blow's kick its lines' spread.)
        one(st().centre, 0, 1.f, za::max(l.spread, r.spread));
    }
    st().drawnAny = true;
    R_EndPass(c);
}

void probe_f()
{
    if (!flatplay::active())
    {
        Con_Printf("flatxhair: flatscreen play only\n");
        return;
    }
    // (Short lines: the console wraps long ones.)
    const float px = st().view.y / 1080.f;
    Con_Printf("flatxhair: on %d drawn %d merged %d style %d\n",
               playing() ? 1 : 0,
               st().drawnAny ? 1 : 0,
               st().merged ? 1 : 0,
               static_cast<int>(vr_flat_xhair_style.value));
    Con_Printf("flatxhair: view %.0f %.0f centre %.1f %.1f snap %.1f px\n",
               st().view.x,
               st().view.y,
               st().centre.x,
               st().centre.y,
               tune(vr_flat_xhair_snap, 0.f, 200.f) * px);
    // (Why not, when not: the mode's cvar, a menu, dead, an intermission, viewsize 130.)
    Con_Printf("flatxhair: why xhair %g menu %d health %d intermission %d viewsize %g\n",
               vr_flat_xhair.value,
               Key_SeatDest() == key_menu ? 1 : 0,
               cl.stats[STAT_HEALTH],
               cl.intermission,
               scr_viewsize.value);
    for (int k = 0; k < HAND_COUNT; k++)
    {
        const Aim&  a    = st().aim[k];
        const char* name = k == HAND_MAIN ? "main" : "off";
        Con_Printf("flatxhair: %s shown %d snapped %d blocked %d drawn %.1f %.1f off %.1f\n",
                   name,
                   a.shown ? 1 : 0,
                   a.snapped ? 1 : 0,
                   a.blocked ? 1 : 0,
                   a.drawn.x,
                   a.drawn.y,
                   glm::distance(a.drawn, st().centre));
        Con_Printf("flatxhair: %s dim %.2f reload %d wall %.2f\n", name, a.dim, a.reloading ? 1 : 0, flatsight::wallShot(k));
        Con_Printf("flatxhair: %s kick %.2f spread %.2f px\n", name, a.kick, a.spread);
        Con_Printf("flatxhair: %s melee kick %.2f px blows %d path %d\n",
                   name,
                   a.melee,
                   a.strikeCount,
                   st().shot[k].path ? 1 : 0);
        if (flatxhairThrowing(k))
        {
            Con_Printf("flatxhair: %s throw aim %.1f %.1f %.1f\n", name, st().throwAt.x, st().throwAt.y, st().throwAt.z);
        }
        if (st().shot[k].path)
        {
            const ShotLine&  s  = st().shot[k];
            const glm::vec3& p0 = s.pathPts[0];
            const glm::vec3& p1 = s.pathPts[za::max(s.pathCount - 1, 0)];
            Con_Printf("flatxhair: %s path %.1f %.1f %.1f to %.1f %.1f %.1f points %d\n",
                       name,
                       p0.x,
                       p0.y,
                       p0.z,
                       p1.x,
                       p1.y,
                       p1.z,
                       s.pathCount);
        }
        // The gun as drawn: where its barrel's line (the weapon's Shot Pitch and Yaw on its drawn angles) goes from its
        // drawn muzzle, against the shot's line as sent (degrees between the two ways; the barrel's hit on the view).
        glm::vec3 gunMuzzle{0.f}, gunRot{0.f};
        glm::vec2 gunAt{0.f};
        if (a.shown && flatsight::drawnGun(k, gunMuzzle, gunRot))
        {
            const ShotLine gun{true,
                               gunMuzzle,
                               st().shot[k].hand,
                               hands::forward(weapons::shotAngles(gunRot, weapons::heldSlot(k), k == HAND_OFF))};
            const float    apart = glm::degrees(za::acos(za::clamp(glm::dot(gun.dir, st().shot[k].dir), -1.f, 1.f)));
            const bool     seen  = project(shotHit(gun), gunAt);
            Con_Printf("flatxhair: %s gun way %.1f deg seen %d from drawn %.1f px\n",
                       name,
                       apart,
                       seen ? 1 : 0,
                       glm::distance(gunAt, a.drawn));
            Con_Printf("flatxhair: %s dirs gun %.2f %.2f %.2f shot %.2f %.2f %.2f\n",
                       name,
                       gun.dir.x,
                       gun.dir.y,
                       gun.dir.z,
                       st().shot[k].dir.x,
                       st().shot[k].dir.y,
                       st().shot[k].dir.z);
        }
        Con_Printf("flatxhair: %s raw %.1f %.1f off %.1f hit %.1f %.1f %.1f\n",
                   name,
                   a.raw.x,
                   a.raw.y,
                   glm::distance(a.raw, st().centre),
                   a.hit.x,
                   a.hit.y,
                   a.hit.z);
        // Through teleporters (vr_portals_walk): where the shot as sent lands in the world, against what the middle of
        // the screen is on (its ray on through the gates as the shots go), the far room's places both.
        if (st().shot[k].valid)
        {
            glm::vec3 org, dir;
            flatplay::crosshairRay(hands::current(), geom::vec(cl.viewangles), org, dir);
            const auto centre = worldtrace::shotLine(org, org + dir * shotRange, MOVE_NORMAL | MOVE_HITGIBS | MOVE_HITMODEL);
            const worldtrace::ShotStop shot = shotStop(st().shot[k]);
            if (centre)
            {
                Con_Printf("flatxhair: %s gates shot %d centre %d lands %.1f %.1f %.1f apart %.2f\n",
                           name,
                           shot.gates,
                           centre->gates,
                           shot.at.x,
                           shot.at.y,
                           shot.at.z,
                           glm::distance(shot.at, centre->at));
            }
        }
        Pellets& p = st().pellets[k];
        if (p.count > 0)
        {
            // Where his pellets landed (their mean), on the view now, against the drawn crosshair and the centre.
            const glm::vec3 mean = p.sum / static_cast<float>(p.count);
            glm::vec2       at{0.f};
            const bool      seen = project(mean, at);
            Con_Printf("flatxhair: %s pellets %d from drawn %.1f px from centre %.1f px from gun %.1f px\n",
                       name,
                       p.count,
                       glm::distance(at, a.drawn),
                       glm::distance(at, st().centre),
                       glm::distance(at, gunAt));
            Con_Printf("flatxhair: %s landed %.1f %.1f %.1f seen %d at %.1f %.1f from hit %.1f\n",
                       name,
                       mean.x,
                       mean.y,
                       mean.z,
                       seen ? 1 : 0,
                       at.x,
                       at.y,
                       glm::distance(mean, a.hit));
            if (p.offCount > 0)
            {
                Con_Printf("flatxhair: %s fired from drawn then %.1f px\n",
                           name,
                           glm::length(p.offSum / static_cast<float>(p.offCount)));
            }
        }
        p = {};
    }
    // The melee blow that struck the world since the last probe, against where the crosshair of the hand that struck
    // last said it would land as it began (units apart, and on the view now).
    if (st().meleeMarks != st().meleeMarksSeen)
    {
        st().meleeMarksSeen = st().meleeMarks;
        const int  k        = st().aim[HAND_MAIN].strikeCount > 0 ? HAND_MAIN : HAND_OFF;
        const Aim& a        = st().aim[k];
        glm::vec2  landedAt{0.f}, saidAt{0.f};
        const bool seen = project(st().meleeLanded, landedAt) && project(a.strikeHit, saidAt);
        Con_Printf("flatxhair: %s melee landed %.1f %.1f %.1f\n",
                   k == HAND_MAIN ? "main" : "off",
                   st().meleeLanded.x,
                   st().meleeLanded.y,
                   st().meleeLanded.z);
        Con_Printf("flatxhair: %s melee said %d %.1f %.1f %.1f apart %.1f px %.1f\n",
                   k == HAND_MAIN ? "main" : "off",
                   a.strikeKnown ? 1 : 0,
                   a.strikeHit.x,
                   a.strikeHit.y,
                   a.strikeHit.z,
                   glm::distance(a.strikeHit, st().meleeLanded),
                   seen ? glm::distance(landedAt, saidAt) / px : -1.f);
    }
}

// vr_flat_xhair_turntest [degrees a second, 360] [frames, 144] [frames each way, 36]
void turnTest_f()
{
    if (!flatplay::active())
    {
        Con_Printf("flatxhair: flatscreen play only\n");
        return;
    }
    turn        = TurnTest{};
    turn.rate   = Cmd_Argc() > 1 ? Q_atof(Cmd_Argv(1)) : 360.f;
    turn.frames = turn.left = za::clamp(Cmd_Argc() > 2 ? Q_atoi(Cmd_Argv(2)) : 144, turnSettle + 2, 100000);
    turn.swing              = za::max(Cmd_Argc() > 3 ? Q_atoi(Cmd_Argv(3)) : 36, 1);
    turn.trace              = Cmd_Argc() > 4 && Q_atoi(Cmd_Argv(4)) != 0;
    turn.yawWas             = cl.viewangles[YAW];
}

} // namespace

bool replacesCrosshair()
{
    // (Also while a world panel's cursor is up: Quake's own crosshair is hidden then too.)
    return flatplay::active() && (vr_flat_xhair.value != 0.f || worldui::pointing());
}

void noteMove(const VrMove& move)
{
    st().shotFresh = true;
    for (int k = 0; k < HAND_COUNT; k++)
    {
        ShotLine& s = st().shot[k];
        s.valid     = true;
        s.muzzle    = move.muzzlePos[k];
        s.hand      = move.hands[k].pos;
        s.dir       = hands::forward(move.shotRot[k]);
        // (A melee weapon strikes where its blow takes it, a swing or a thrust in either grip, not along its shot's
        // line (a flipped spear's pointed back over the shoulder): the crosshair goes on that.)
        s.path = vr_flat_xhair_thrust_path.value != 0.f && flatplay::strikePath(k, s.pathPts, s.pathCount) &&
                 s.pathCount >= 2;
        if (s.path)
        {
            const glm::vec3& end  = s.pathPts[s.pathCount - 1];
            const glm::vec3  step = end - s.pathPts[s.pathCount - 2];
            s.muzzle = s.hand = end;
            s.dir             = glm::length(step) > 1e-3f ? glm::normalize(step) : s.dir;
        }
    }
}

void noteThrowAim(int hand, const glm::vec3& at)
{
    st().throwHand = hand >= 0 && hand < HAND_COUNT ? hand : -1;
    st().throwAt   = at;
    st().throwWhen = vr_gametime;
}

void noteMeleeMark(const glm::vec3& at)
{
    st().meleeLanded = at;
    st().meleeMarks++;
}

void noteTracer(int hand, const glm::vec3& to)
{
    if (hand >= 0 && hand < HAND_COUNT)
    {
        Pellets& p = st().pellets[hand];
        p.sum += to;
        p.count++;
        glm::vec2 at{0.f};
        if (st().aim[hand].shown && st().aim[hand].had && project(to, at))
        {
            p.offSum += at - st().aim[hand].drawn;
            p.offCount++;
        }
    }
}

bool lastHit(int hand, glm::vec3& hit, float& offPx)
{
    if (hand < 0 || hand >= HAND_COUNT || !st().aim[hand].shown)
    {
        return false;
    }
    const Aim& a = st().aim[hand];
    hit          = a.hit;
    offPx        = glm::distance(a.raw, st().centre) * 1080.f / za::max(1.f, st().view.y);
    return true;
}

void init()
{
    Cmd_AddCommand("vr_flat_xhair_probe", probe_f);
    Cmd_AddCommand("vr_flat_xhair_turntest", turnTest_f);
}

void frame()
{
    if (turn.left <= 0)
    {
        return;
    }
    if (turn.left < turn.frames)
    {
        const float dt = za::clamp(static_cast<float>(host_frametime), 0.f, 0.1f);
        turn.yawSum += static_cast<double>(za::fabs(za::remainder(cl.viewangles[YAW] - turn.yawWas, 360.f)));
        turn.timeSum += static_cast<double>(dt);
    }
    turn.yawWas = cl.viewangles[YAW];
    turn.left--;
    if (turn.left <= 0)
    {
        turnReport();
        turn = TurnTest{};
        return;
    }
    // The mouse's counts for this frame's share of the turn (Quake's yaw: sensitivity times m_yaw a count), one way
    // then the other every `swing` frames.
    const int   done     = turn.frames - turn.left;
    const float way      = (done / za::max(turn.swing, 1)) % 2 == 0 ? 1.f : -1.f;
    const float perCount = za::max(za::fabs(sensitivity.value * m_yaw.value), 1e-4f);
    const float dt       = za::clamp(static_cast<float>(host_frametime), 0.f, 0.1f);
    turn.carry += way * turn.rate * dt / perCount;
    const int counts = static_cast<int>(turn.carry);
    turn.carry -= static_cast<float>(counts);
    IN_MockMouseMotion(counts, 0);
}

} // namespace qvr::flatxhair

using namespace qvr;

extern "C" int VR_FlatXhairOn(void)
{
    return flatxhair::replacesCrosshair() ? 1 : 0;
}

// R_RenderView, after the visor: the crosshair over the window's view (never an eye's, nor a teleporter's camera).
extern "C" void VR_DrawFlatCrosshair(qvk_image target, int x, int y, int w, int h)
{
    if (stereo::isRenderingEye() || VR_PortalDrawing() || w < 16 || h < 16)
    {
        return;
    }
    if (!flatxhair::playing() || flycam::on() || VR_GateTransitionOverlay() < 0.5f)
    {
        flatxhair::st().drawnAny = false;
        return;
    }
    QVR_GPU_PROFILE("flat crosshair");
    flatxhair::draw(target, x, y, w, h); // (the window's)
}
