#include "vr_clientstamp.hpp"
#include "vr_geomod_replay.hpp"
// vr_drillfx.cpp -- the drill's bit grinding a wall, as the client shows it (vr_drillfx.hpp; ROUND28 "drillfx").

#include "vr_drill_material.hpp"
#include "q_types.h"
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/gtc/constants.hpp>
#include "mathlib.h"
#include "client.h"
#include "console.h"
#include "render.h"
#include "gl_model.h"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Fmod.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/Random/FastNonCryptoRng.hpp"
#include "cvars/vr_cvars_debug.hpp"
#include "cvars/vr_cvars_misc_d.hpp"
#include "tunables/vr_tunables_drill.hpp"
#include "vr_ambient.hpp"
#include "vr_backend.hpp"
#include "vr_blastkinds.hpp"
#include "vr_decals.hpp"
#include "vr_drillfx.hpp"
#include "vr_drill.hpp"
#include "vr_flatplay.hpp"
#include "vr_geomod.hpp"
#include "vr_gunfx.hpp"
#include "vr_particles.hpp"
#include "vr_physsound_client.hpp"
#include "vr_random.hpp"
#include "vr_rubble.hpp"
#include "vr_seat.hpp"
#include "vr_trace_client.hpp"
#include "vr_twohand.hpp"
#include "vr_units.hpp"
#include "vr_view.hpp"
#include "vr_weapons.hpp"

namespace qvr::drillfx
{
namespace
{

// The model's bit (models_src/drill/README.md, vr_drill.cpp): its axis at z -3 from the sleeve (x 40.4) to the pilot's
// tip (69.4); its widest step's radius.
constexpr glm::vec3 modelBitRoot{40.4f, 0.f, -3.f};
constexpr glm::vec3 modelBitTip{69.4f, 0.f, -3.f};
constexpr float     modelBitLength = 29.f;
constexpr float     modelBitRadius = 5.82f;
constexpr int       maxGrinders    = 2 + 2 * 65;  // your hands, then the other players' (2 + entity x 2 + hand)
constexpr double    lookupEvery    = 0.15;        // seconds between a grind's looks at the wall's texture and light
constexpr float     lookupMove     = 6.f;         // ... or once it moved this far
constexpr double    buzzEvery      = 0.05;        // seconds between the controllers' buzzes
constexpr float     hotFrom        = 0.3f;        // the bit's heat from which it smokes (as a barrel's: vr_gunfx.cpp)
constexpr glm::vec3 modelBitRear{0.f, 0.f, -3.f}; // the bit's axis at the rear handle (the hand's end of the drill)
constexpr int       flagSpin  = 8;                // QVR_WPNFLAG_SAW_CHAIN: the trigger runs the bit
constexpr double    workLatch = 1.0; // seconds a spinning bit heats on after it last ground (a bore's let-ups)


// A material's character (its colours and shares; the amounts are the tunables).
struct Look
{
    glm::vec3 tint;      // its dust's colour mixed into the wall's texture's
    float     tintShare; // ... this much
    float     dust;      // times vr_drill_fx_dust
    float     chips;     // times vr_drill_fx_chips
    float     chunks;    // times vr_drill_debris
    glm::vec3 smoke;     // its smoke's colour (0: its dust's)
    glm::vec3 glow;      // the grinding glow's colour
    float     glowShare; // ... its brightness
    float     hz;        // the controllers' buzz, times vr_drill_haptic_hz
};
// clang-format off
constexpr Look looks[] = {
    // metal: a little grey dust, bright swarf, no chunks; hot grey-blue smoke; a white-hot bite; a high buzz
    {{0.45f, 0.45f, 0.48f}, 0.6f,  0.25f, 0.7f, 0.f,  {0.55f, 0.57f, 0.62f}, {1.f, 0.8f, 0.5f},   1.f,  1.6f},
    // stone (brick, rock): pale dust of the wall
    {{0.72f, 0.7f, 0.66f},  0.3f,  1.f,   1.f,  1.f,  {0.f, 0.f, 0.f},       {1.f, 0.48f, 0.16f}, 0.7f, 1.f},
    // wood: pale sawdust, many chips; dark smoke (it scorches)
    {{0.86f, 0.72f, 0.5f},  0.45f, 0.9f,  1.4f, 0.7f, {0.32f, 0.28f, 0.25f}, {1.f, 0.36f, 0.08f}, 0.45f, 0.7f},
    // dirt: brown, more dust, crumbs
    {{0.5f, 0.4f, 0.3f},    0.2f,  1.4f,  0.8f, 1.2f, {0.f, 0.f, 0.f},       {0.8f, 0.35f, 0.1f}, 0.25f, 0.6f},
};
// clang-format on
static_assert(sizeof(looks) / sizeof(looks[0]) == static_cast<int>(Mat::Count));

// What each grind owes (fractions carried from frame to frame).
enum Owed : int
{
    Sparks,
    Dust,
    Chips,
    Smoke,
    Glow,
    Chunks,
    Wisps,
    OwedCount
};

// One drill's grinding, by its key (Grinder::key).
struct Grind
{
    double      texTime{-1e9}; // cl.time its wall was last looked at
    glm::vec3   texAt{0.f};    // ... where
    char        tex[16]{};
    Mat         mat{Mat::Stone};
    glm::vec3   colour{0.5f};  // its dust's colour, lit by the place
    float       shade{0.7f};   // the place's light on what is drawn as its colour (dust, chips, smoke)
    float       ramp{0.f};     // 0..1: the shake and the buzz coming up as it bites, dying away after
    float       strength{0.f}; // the material times the push (its last grinding)
    float       owed[OwedCount]{};
    ClientStamp buzzed;
    bool        grinding{false}; // this frame
    ClientStamp workTime;        // it last ground (drillflat: the bit heats on through a bore's let-ups)
    float       workHeat{0.f};   // ... how fast it heated then (the push times the material's share)
    // drillburn s2: the spot of the wall its drawn bit bites, how long it has, and how far that is to giving (0..1)
    bool      hasHold{false};
    glm::vec3 holdAt{0.f};
    float     held{0.f};
    float     strain{0.f};
    // drilldecal s1: the spot's pit (decals::drillPit): the wall's normal there, whether one is laid, its turn so far
    glm::vec3 holdNrm{0.f};
    bool      pit{false};
    bool      pitNone{false}; // ... the spot took none (not asked again till the spot changes)
    float     pitSpin{0.f};
    // vr_debug_chainsaw 2: what the drawn bit's spot did this frame (the pit's why), said when it changes
    const char* why{nullptr};
    int         whyFrames{0};
};

struct DrillHands
{
    Grind hands[2];
};

[[nodiscard]] DrillHands& local()
{
    return seat::part<DrillHands>(seat::current(), seat::Part::DrillFx);
}

Grind                remote[maxGrinders - 2];    // seat-shared: the remote players' drills by entity and hand
float                budget    = 0.f;            // seat-shared: the particles' budget left (vr_drill_fx_cap)
double               lastFrame = -1.0;           // seat-shared: the client time of the last endFrame
Stats                counts;                     // seat-shared: the self-test's counts
za::FastNonCryptoRng rng{0x2545F4914F6CDD1Dull}; // seat-shared: visual only
lightcache_t         lightCache;                 // seat-shared: the grinds' places' light lookups
za::U32              chunkSeed = 0x9E3779B9u;    // seat-shared: the chunks' tumbles

constexpr float pitAfter = 0.06f; // seconds a spot is held before its pit is laid

// vr_debug_chainsaw 2: a `drillfx_why:` line each time what a drawn bit's spot does changes -- the drawn bit's
// contact (its line's fraction, whether its back is in the wall), the server's bore flag, the strain, the pit.
void noteWhy(Grind& s, const Grinder& g, const char* what, const trace_t* tr, const float depth)
{
    if (vr_debug_chainsaw.value < 2.f)
    {
        return;
    }
    if (what == s.why)
    {
        s.whyFrames++;
        return;
    }
    Con_Printf(
        "drillfx_why: %.3f drill %d: %s (before: %s, %d frames); flags %d, line frac %.3f%s, tip %.1f past the "
        "face, spot %.1f %.1f %.1f, held %.2f, strain %.2f, pit %s\n",
        cl.time,
        g.key,
        what,
        s.why ? s.why : "-",
        s.whyFrames,
        g.flags,
        tr ? tr->fraction : -1.f,
        tr && tr->startsolid ? " startsolid" : "",
        depth,
        s.holdAt.x,
        s.holdAt.y,
        s.holdAt.z,
        s.held,
        s.strain,
        s.pit       ? "laid"
        : s.pitNone ? "refused"
                    : "none");
    s.why       = what;
    s.whyFrames = 1;
}

// drilldecal s1: the pit's drill, the same in every local view (a player's entity and hand).
[[nodiscard]] int pitKey(const Grinder& g)
{
    return (g.key < 2 ? cl.viewentity : g.player) * 2 + g.hand;
}

// The bit left its spot (moved off, let up, or the wall gave): its pit stays as a chipped mark, or goes with the wall's
// face where the hole now is (nothing left within 2 units of the spot along its normal).
void endPitKey(Grind& s, int key)
{
    if (!s.pit)
    {
        return;
    }
    s.pit              = false;
    const trace_t face = worldtrace::world(s.holdAt + s.holdNrm * 2.f, s.holdAt - s.holdNrm * 2.f);
    const bool    gone = !face.startsolid && face.fraction >= 1.f;
    (gone ? counts.pitGone : counts.pitLeft)++;
    decals::drillPitEnd(key, gone);
}

void endPit(Grind& s, const Grinder& g)
{
    endPitKey(s, pitKey(g));
}

// The spot's pit as the hold stands (his words: "a continuously growing and rotating jagged parallax decal ... without
// actually making the carving until it's time to"): from Pit: First Bite of its size to the whole of it as the strain
// goes 0 to 1, turning; the whole of it fits the hole's mouth (the bore's radius), so the hole takes its place.
const char* holdPit(Grind& s, const Grinder& g, const float dt)
{
    if (!vr_drill_pit.value)
    {
        endPit(s, g);
        return "Drilling Wear off";
    }
    if (!s.pit && (s.held < pitAfter || s.pitNone))
    {
        // (a bit sweeping over a wall, a ragged hole's bottom: no trail of specks, no grid made for each)
        return s.pitNone ? "the spot takes no mark" : "the spot not held long enough yet";
    }
    const float from = za::clamp(vr_drill_pit_from.value, 0.05f, 1.f);
    s.pitSpin        = glm::mod(s.pitSpin + dt * vr_drill_pit_spin.value * 6.2831853f, 6.2831853f);
    const bool laid  = decals::drillPit(pitKey(g),
                                        s.holdAt,
                                        s.holdNrm,
                                        2.f * za::max(1.f, vr_drill_bore_radius.value) *
                                            za::clamp(vr_drill_pit_size.value, 0.1f, 1.f),
                                        za::max(0.f, vr_drill_pit_depth.value),
                                        from + (1.f - from) * s.strain,
                                        s.pitSpin);
    s.pitNone        = !laid;
    s.pit            = laid;
    counts.pitFrames += laid ? 1 : 0;
    if (laid)
    {
        counts.pitAt[0] = s.holdAt.x, counts.pitAt[1] = s.holdAt.y, counts.pitAt[2] = s.holdAt.z;
    }
    return laid ? "the pit laid" : "the spot takes no mark";
}

[[nodiscard]] bool fxOn()
{
    return vr_drill_fx.value != 0.f;
}

[[nodiscard]] float hardness(Mat m)
{
    switch (m)
    {
        case Mat::Metal:
            return za::max(0.f, vr_drill_fx_metal.value);
        case Mat::Wood:
            return za::max(0.f, vr_drill_fx_wood.value);
        case Mat::Dirt:
            return za::max(0.f, vr_drill_fx_dirt.value);
        default:
            return za::max(0.f, vr_drill_fx_stone.value);
    }
}

[[nodiscard]] float heatOf(Mat m)
{
    switch (m)
    {
        case Mat::Metal:
            return za::max(0.f, vr_drill_heat_metal.value);
        case Mat::Wood:
        case Mat::Dirt:
            return za::max(0.f, vr_drill_heat_soft.value);
        default:
            return 1.f;
    }
}

[[nodiscard]] const Look& lookOf(Mat m)
{
    return looks[static_cast<int>(m)];
}

// The place's light on what is drawn as its colour (as the bullets' dust: vr_impacts.cpp): dim in the dark, never black.
[[nodiscard]] float shadeAt(const glm::vec3& p)
{
    const float light = za::clamp(static_cast<float>(ambient::lightPoint(p, lightCache)) / 128.f, 0.f, 1.6f);
    return 0.35f + 0.5f * za::min(light, 1.3f);
}

// The wall's dust's colour (unlit): its texture's average with the material's tint.
[[nodiscard]] glm::vec3 dustColour(const char* tex, Mat m)
{
    const Look& l = lookOf(m);
    glm::vec3   c = l.tint;
    if (tex && tex[0] && rubble::colourOf(tex, c))
    {
        c = glm::mix(c, l.tint, l.tintShare);
    }
    return c;
}

// Particles of the budget: `want` asked, the ones given (`burst`: a carve's, which may borrow ahead).
[[nodiscard]] int take(int want, bool burst)
{
    if (want <= 0)
    {
        return 0;
    }
    const float cap  = za::max(0.f, vr_drill_fx_cap.value);
    const float most = burst ? budget + cap * 0.5f : budget;
    const int   got  = za::clamp(static_cast<int>(most), 0, want);
    budget -= static_cast<float>(got);
    counts.capped += want - got;
    return got;
}

// The whole number due of `owed` after `rate` a second for `dt` (its fraction kept).
[[nodiscard]] int due(float& owed, float rate, float dt)
{
    owed += za::max(0.f, rate) * dt;
    const int n = static_cast<int>(owed);
    owed -= static_cast<float>(n);
    return n;
}

[[nodiscard]] glm::vec3 inBall()
{
    return glm::vec3{vrand::range(rng, -1.f, 1.f), vrand::range(rng, -1.f, 1.f), vrand::range(rng, -1.f, 1.f)};
}

[[nodiscard]] int put(const particles::GunParticle& g)
{
    return particles::gunParticle(g) ? 1 : 0;
}

// Two unit vectors square to `n` and to each other.
void basis(const glm::vec3& n, glm::vec3& a, glm::vec3& b)
{
    const glm::vec3 ref = glm::abs(n.z) < 0.9f ? glm::vec3{0.f, 0.f, 1.f} : glm::vec3{1.f, 0.f, 0.f};
    a                   = glm::normalize(glm::cross(n, ref));
    b                   = glm::cross(n, a);
}

// Where the bit bites: `at` on the wall's face, `nrm` out of it, the bit's way `dir`, its radius there `radius`.
struct Bite
{
    glm::vec3 at{0.f}, nrm{0.f}, dir{0.f}, u{0.f}, v{0.f};
    float     radius{1.f};
};

// A point on the bit's rim at the face (`out`: its way out from the axis) and the way it turns there.
[[nodiscard]] glm::vec3 rim(const Bite& b, glm::vec3& out, glm::vec3& turn, float from)
{
    const float a = vrand::range(rng, 0.f, glm::two_pi<float>());
    out           = b.u * za::cos(a) + b.v * za::sin(a);
    turn          = glm::cross(b.dir, out); // (the bit turns right-handed about its way)
    return b.at + b.nrm * 0.75f + out * (b.radius * vrand::range(rng, from, 1.f));
}

void sparks(const Bite& b, Mat m, int n)
{
    for (int i = 0; i < n; i++)
    {
        glm::vec3              out, turn;
        particles::GunParticle g;
        g.kind = particles::GunParticle::Spark;
        g.org  = rim(b, out, turn, 0.6f);
        if (m == Mat::Metal)
        {
            g.vel   = turn * vrand::range(rng, 150.f, 380.f) + b.nrm * vrand::range(rng, 60.f, 200.f) +
                      out * vrand::range(rng, 20.f, 80.f);
            g.color = glm::vec4{1.f, vrand::range(rng, 0.8f, 0.95f), vrand::range(rng, 0.45f, 0.7f), 1.f};
            g.scale = vrand::range(rng, 0.6f, 1.f);
            g.life  = vrand::range(rng, 0.12f, 0.35f);
        }
        else
        {
            g.vel   = turn * vrand::range(rng, 100.f, 260.f) + b.nrm * vrand::range(rng, 40.f, 140.f) +
                      out * vrand::range(rng, 10.f, 50.f);
            g.color = glm::vec4{1.f, vrand::range(rng, 0.45f, 0.6f), vrand::range(rng, 0.12f, 0.22f), 1.f};
            g.scale = vrand::range(rng, 0.5f, 0.8f);
            g.life  = vrand::range(rng, 0.1f, 0.25f);
        }
        g.drag    = 1.5f;
        g.gravity = 1.f;
        g.streak  = 0.03f;
        counts.sparks += put(g);
    }
}

void dust(const Bite& b, const glm::vec3& colour, int n)
{
    for (int i = 0; i < n; i++)
    {
        glm::vec3              out, turn;
        particles::GunParticle g;
        g.kind        = particles::GunParticle::Smoke;
        g.org         = rim(b, out, turn, 0.3f) + b.nrm * 0.75f;
        g.vel         = b.nrm * vrand::range(rng, 20.f, 60.f) + turn * vrand::range(rng, 20.f, 60.f) + inBall() * 10.f;
        const float k = vrand::range(rng, 0.9f, 1.1f);
        g.color       = glm::vec4{colour * k, vrand::range(rng, 0.35f, 0.55f)};
        g.scale       = vrand::range(rng, 1.5f, 3.f);
        g.grow        = vrand::range(rng, 10.f, 16.f);
        g.life        = vrand::range(rng, 0.5f, 1.f);
        g.drag        = 3.5f;
        g.gravity     = 0.04f;
        g.turb        = 15.f;
        counts.dust += put(g);
    }
}

void chips(const Bite& b, Mat m, const glm::vec3& colour, float shade, int n)
{
    for (int i = 0; i < n; i++)
    {
        glm::vec3              out, turn;
        particles::GunParticle g;
        g.kind = particles::GunParticle::Chip;
        g.org  = rim(b, out, turn, 0.7f);
        g.vel  = turn * vrand::range(rng, 90.f, 200.f) + b.nrm * vrand::range(rng, 30.f, 110.f) +
                 glm::vec3{0.f, 0.f, vrand::range(rng, 10.f, 50.f)};
        // (metal: bright swarf; the rest: bits of the wall, some darker)
        const glm::vec3 c = m == Mat::Metal ? glm::vec3{0.78f, 0.78f, 0.8f} * (shade + 0.25f)
                                            : colour * vrand::range(rng, 0.7f, 1.1f);
        g.color           = glm::vec4{c, 1.f};
        g.scale           = vrand::range(rng, 0.5f, 1.1f);
        g.life            = vrand::range(rng, 0.4f, 0.8f);
        g.drag            = 1.f;
        g.gravity         = 1.f;
        counts.chips += put(g);
    }
}

void smoke(const glm::vec3& at, const glm::vec3& nrm, const glm::vec3& colour, int n, float spread)
{
    for (int i = 0; i < n; i++)
    {
        particles::GunParticle g;
        g.kind    = particles::GunParticle::Smoke;
        g.org     = at + nrm * vrand::range(rng, 2.f, 5.f) + inBall() * spread;
        g.vel     = nrm * vrand::range(rng, 5.f, 15.f) + glm::vec3{0.f, 0.f, vrand::range(rng, 3.f, 8.f)};
        g.color   = glm::vec4{colour * vrand::range(rng, 0.9f, 1.1f), vrand::range(rng, 0.14f, 0.24f)};
        g.scale   = vrand::range(rng, 3.f, 5.f);
        g.grow    = vrand::range(rng, 5.f, 9.f);
        g.life    = za::max(0.1f, vr_drill_fx_smoke_life.value) * vrand::range(rng, 0.7f, 1.3f);
        g.drag    = 1.5f;
        g.gravity = -0.03f;
        g.turb    = 20.f;
        g.fadeIn  = 0.2f;
        counts.smoke += put(g);
    }
}

void glow(const Bite& b, Mat m, float strength, int n)
{
    const Look& l = lookOf(m);
    for (int i = 0; i < n; i++)
    {
        particles::GunParticle g;
        g.kind  = particles::GunParticle::Glow;
        g.org   = b.at + b.nrm * 0.6f + inBall() * (b.radius * 0.3f);
        g.color = glm::vec4{l.glow * l.glowShare, za::clamp(0.35f + 0.4f * strength, 0.f, 1.f)};
        g.scale = vrand::range(rng, 2.2f, 3.2f) * za::max(0.f, vr_drill_fx_glow.value) *
                  (0.6f + 0.4f * za::min(strength, 1.5f));
        g.life  = vrand::range(rng, 0.06f, 0.1f);
        counts.glow += put(g);
    }
}

int chunks(const Bite& b, const char* tex, int n)
{
    int made = 0;
    for (int i = 0; i < n && tex[0]; i++)
    {
        glm::vec3       out, turn;
        const glm::vec3 at  = rim(b, out, turn, 0.5f) + b.nrm * 0.75f;
        const glm::vec3 vel = turn * vrand::range(rng, 60.f, 140.f) + b.nrm * vrand::range(rng, 50.f, 130.f) +
                              glm::vec3{0.f, 0.f, vrand::range(rng, 20.f, 70.f)};
        rubble::fling(tex, at, vel, vrand::range(rng, 0.1f, 0.22f), chunkSeed += 0x9E3779B9u);
        made++;
    }
    counts.chunks += made;
    return made;
}

// A hot bit's thin wisps (its heat over hotFrom), off the bit from `root` to `tip`.
int wisps(Grind& s, const glm::vec3& root, const glm::vec3& tip, float heat, float dt)
{
    if (heat <= hotFrom)
    {
        s.owed[Wisps] = 0.f;
        return 0;
    }
    const int n = take(due(s.owed[Wisps], 14.f * (heat - hotFrom) / (1.f - hotFrom), dt), false);
    for (int i = 0; i < n; i++)
    {
        particles::GunParticle g;
        g.kind = particles::GunParticle::Smoke;
        g.org  = glm::mix(root, tip, vrand::range(rng, 0.2f, 1.f)) + glm::vec3{0.f, 0.f, vrand::range(rng, 0.f, 0.6f)};
        g.vel  = glm::vec3{0.f, 0.f, vrand::range(rng, 8.f, 14.f)};
        const float grey = vrand::range(rng, 0.42f, 0.52f);
        g.color          = glm::vec4{grey, grey, grey, 0.12f};
        g.scale          = vrand::range(rng, 0.7f, 1.1f);
        g.grow           = vrand::range(rng, 3.f, 5.f);
        g.life           = vrand::range(rng, 0.8f, 1.2f);
        g.drag           = 1.5f;
        g.gravity        = -0.06f;
        counts.smoke += put(g);
    }
    return n;
}

// An engine's buzz on one axis (-1..1) at `hz`: three sines out of step on each axis and hand (as the chainsaw's).
[[nodiscard]] float buzz(float t, float hz, int hand, int axis)
{
    constexpr float mult[3]{1.f, 1.53f, 2.26f};
    constexpr float share[3]{0.5f, 0.3f, 0.2f};
    float           n = 0.f;
    for (int k = 0; k < 3; k++)
    {
        const float f = hz * mult[k] * (1.f + 0.047f * static_cast<float>(axis) + 0.089f * static_cast<float>(hand));
        const float phase = 1.7f * static_cast<float>(hand) + 2.3f * static_cast<float>(axis) +
                            0.9f * static_cast<float>(k);
        n += share[k] * za::sin(glm::two_pi<float>() * f * t + phase);
    }
    return n;
}

// ... with the slow grinding wobble (`wobble` its share), kept within -1..1.
[[nodiscard]] float shakeAt(float t, int hand, int axis)
{
    const float wobble = za::clamp(vr_drill_shake_wobble.value, 0.f, 2.f);
    const float slow   = za::sin(glm::two_pi<float>() * (5.3f + 0.7f * static_cast<float>(axis)) * t +
                                 1.1f * static_cast<float>(axis) + 2.9f * static_cast<float>(hand));
    return (buzz(t, za::max(1.f, vr_drill_shake_hz.value), hand, axis) + wobble * slow) / (1.f + wobble);
}

[[nodiscard]] float clock()
{
    return static_cast<float>(za::fmod(cl.time, 1000.0));
}

// Your hand `hand`'s controllers buzzing as its drill grinds (both: the bar's hand the stronger).
void buzzHands(Grind& s, int hand)
{
    if (hand < 0 || hand > 1 || s.ramp <= 0.02f || s.buzzed.within(buzzEvery))
    {
        return;
    }
    s.buzzed.mark();
    const float k  = s.ramp * za::min(s.strength, 1.5f) * vrand::range(rng, 0.85f, 1.15f);
    const float hz = za::max(1.f, vr_drill_haptic_hz.value) * lookOf(s.mat).hz;
    haptics::pulse(hand, 0.07f, za::clamp(vr_drill_haptic.value * k, 0.f, 1.f), hz);
    counts.haptics++;
    const float two = za::clamp(twohand::transition(hand), 0.f, 1.f);
    if (two > 0.f)
    {
        haptics::pulse(1 - hand, 0.07f, za::clamp(vr_drill_haptic_bar.value * k * two, 0.f, 1.f), hz);
        counts.haptics++;
    }
}

} // namespace

int grind(const Grinder& g, bool grinding, float dt)
{
    if (g.key < 0 || g.key >= maxGrinders || !g.ve || !g.ve->ent.model || !cl.worldmodel)
    {
        return 0;
    }
    const bool      yours = g.key < 2;
    Grind&          s     = yours ? local().hands[g.key] : remote[g.key - 2];
    const glm::vec3 root  = view::modelPoint(*g.ve, modelBitRoot);
    const glm::vec3 tip   = view::modelPoint(*g.ve, modelBitTip);
    const float     len   = glm::distance(root, tip);
    const int       slot  = weapons::slotForModel(g.ve->ent.model);
    const float     heat  = yours ? gunfx::barrelHeat(g.hand, weapons::heldSlot(g.hand)).heat
                                  : gunfx::otherBarrelHeat(g.player, g.hand, slot).heat;
    int             made  = fxOn() ? wisps(s, root, tip, heat, dt) : 0;
    // The bit heats (the guns' barrel heat: it glows, lights and smokes, cooling once it stops), `rate` its share of
    // vr_drill_heat_time's.
    const auto heatBit = [&](float rate)
    {
        const float add = dt / za::max(0.1f, vr_drill_heat_time.value) * rate;
        if (yours)
        {
            gunfx::frictionHeat(g.hand, weapons::heldSlot(g.hand), add);
            counts.peakHeat = za::max(counts.peakHeat, heat);
        }
        else
        {
            gunfx::otherFrictionHeat(g.player, g.hand, slot, add);
            counts.peakRemoteHeat = za::max(counts.peakRemoteHeat, heat);
        }
    };
    if (!grinding || !fxOn() || len < 0.01f)
    {
        noteWhy(s,
                g,
                !grinding ? "not grinding (no bore flag)"
                : !fxOn() ? "the drill's effects off"
                          : "no bit",
                nullptr,
                0.f);
        if (!drill::keepsContact(s.workTime.age()))
        {
            endPit(s, g);
            s.hasHold = false;
            s.held = s.strain = 0.f;
        }
        // (drillflat, his flat note 2026-12-12: the bit never glowed as he bored. Each sphere it carves leaves its bit
        // in the air till it reaches the hole's bottom: walked into a wall for 5 s it ground 23 frames and peaked at
        // 0.146, under the glow's 0.15. It heats on through those let-ups, its bit still spinning, as it last ground.)
        if (fxOn() && (g.flags & flagSpin) && s.workTime.within(workLatch))
        {
            heatBit(s.workHeat);
        }
        return made;
    }
    // Where the drawn bit meets the wall: from its sleeve along it, past its tip as far as the server grinds.
    Bite b;
    b.dir             = (tip - root) / len;
    b.radius          = modelBitRadius * len / modelBitLength;
    const float reach = za::max(0.f, vr_drill_reach.value) + 1.f;
    trace_t     tr    = worldtrace::world(root, tip + b.dir * reach);
    float       depth = 0.f; // the tip past the face it met
    // (drillflat: flat play's housing let into the wall behind the bit, drill::bitFree: the face from the grip's end.)
    // (drilldecal s0: and a thin wall the bit's back has passed right through, as the server: vr_drill.cpp grind.)
    if (const glm::vec3 rear = view::modelPoint(*g.ve, modelBitRear); (tr.startsolid && !tr.allsolid) || tr.fraction >= 1.f)
    {
        const trace_t far = worldtrace::world(rear, tip + b.dir * reach);
        if (!far.startsolid && far.fraction < 1.f)
        {
            const float all = glm::distance(rear, tip);
            tr              = far;
            tr.fraction     = za::clamp(((all + reach) * far.fraction - (all - len)) / (len + reach), 0.f, 1.f);
        }
    }
    if (tr.startsolid || tr.allsolid)
    {
        b.at  = root;
        b.nrm = -b.dir;
        depth = len;
    }
    else if (tr.fraction < 1.f)
    {
        b.at  = worldtrace::endPos(tr);
        b.nrm = worldtrace::normal(tr);
        depth = len - tr.fraction * (len + reach);
    }
    else
    {
        b.at  = tip; // (in its hole, the server's line meeting its bottom: at the tip)
        b.nrm = -b.dir;
    }
    basis(b.dir, b.u, b.v);
    // The wall's material, colour and light (a look now and then, or once the bite moved).
    if (cl.time - s.texTime > lookupEvery || cl.time < s.texTime || glm::distance(b.at, s.texAt) > lookupMove)
    {
        s.texTime = cl.time;
        s.texAt   = b.at;
        if (!geomodnet::runtime().textureAt(glm::dvec3{b.at}, glm::dvec3{b.nrm}, s.tex))
        {
            s.tex[0] = 0;
        }
        s.mat    = matOf(s.tex, (g.flags & 32768) != 0); // (QVR_WPNFLAG_DRILL_METAL: the server's word)
        s.shade  = shadeAt(b.at + b.nrm * 2.f);
        s.colour = dustColour(s.tex, s.mat) * s.shade;
    }
    // drillburn s2: on a wall that gives, the effects build with how long the bit has bitten this spot (the server's
    // rule, here by the drawn bit): from Hold: Effects at First to at the End of the usual; a wall that never gives
    // (a door, the world whole) grinds as it did.
    float       gain  = 1.f;
    const float need  = holdSeconds(s.tex, (g.flags & 32768) != 0);
    const bool  gives = geomod::enabled() && need > 0.f && (tr.startsolid || tr.fraction < 1.f);
    if (!gives)
    {
        noteWhy(s, g, "a wall that never gives, or none met", &tr, depth);
        endPit(s, g);
        s.hasHold = false;
        s.held = s.strain = 0.f;
    }
    else
    {
        // A hidden bit gets no grind calls. Check the gap on return too, and count brief breaks as the server does.
        const double gap = s.workTime.age();
        if (!s.hasHold || !drill::keepsContact(gap) ||
            glm::distance(b.at, s.holdAt) > za::max(0.f, vr_drill_hold_tolerance.value))
        {
            endPit(s, g);
            s.pitNone = false;
            s.hasHold = true;
            s.holdAt  = b.at;
            s.holdNrm = b.nrm;
            s.held    = 0.f;
        }
        else
        {
            s.held += static_cast<float>(gap);
        }
        s.strain = za::clamp(s.held / need, 0.f, 1.f);
        if (tr.fraction < 1.f && !tr.startsolid)
        {
            // (the face met from outside it: its place and normal are the wall's)
            noteWhy(s, g, holdPit(s, g, dt), &tr, depth);
        }
        else
        {
            noteWhy(s, g, "the bit's line starts in the wall: no face met from outside", &tr, depth);
        }
        const float from  = za::max(0.f, vr_drill_hold_fx_from.value);
        gain              = from + (za::max(0.f, vr_drill_hold_fx_to.value) - from) * s.strain;
        counts.peakStrain = za::max(counts.peakStrain, s.strain);
        counts.gainLow    = za::min(counts.gainLow, gain);
        counts.gainHigh   = za::max(counts.gainHigh, gain);
    }
    // How hard it is pushed: the tip past the face (flat: at least Press, Flat).
    const float pmin  = za::clamp(vr_drill_fx_press_min.value, 0.f, 1.f);
    float       press = pmin + (1.f - pmin) * za::clamp(depth / za::max(0.1f, vr_drill_fx_press_depth.value), 0.f, 1.f);
    if (yours && flatplay::active())
    {
        press = za::max(press, za::clamp(vr_drill_fx_press_flat.value, 0.f, 1.f));
    }
    const Look& l   = lookOf(s.mat);
    const float k   = hardness(s.mat) * press * gain;
    s.strength      = k;
    s.grinding      = true;
    counts.strength = k;
    counts.material = static_cast<int>(s.mat);
    counts.frames++;
    counts.remoteFrames += yours ? 0 : 1;

    const float sparkRate = s.mat == Mat::Metal   ? vr_drill_fx_sparks_metal.value
                            : s.mat == Mat::Stone ? vr_drill_fx_sparks_stone.value
                                                  : 0.f;
    const int   nSparks   = take(due(s.owed[Sparks], sparkRate * press * gain, dt), false);
    const int   nDust     = take(due(s.owed[Dust], vr_drill_fx_dust.value * l.dust * k, dt), false);
    const int   nChips    = take(due(s.owed[Chips], vr_drill_fx_chips.value * l.chips * k, dt), false);
    const int   nSmoke    = take(due(s.owed[Smoke], vr_drill_fx_smoke.value * k, dt), false);
    const int   nGlow     = vr_drill_fx_glow.value > 0.f ? take(due(s.owed[Glow], 40.f, dt), false) : 0;
    const int   nChunks   = due(s.owed[Chunks], vr_drill_debris.value * l.chunks * k, dt);
    sparks(b, s.mat, nSparks);
    dust(b, s.colour, nDust);
    chips(b, s.mat, s.colour, s.shade, nChips);
    const glm::vec3 smokeColour = glm::dot(l.smoke, l.smoke) > 0.f ? l.smoke * s.shade : s.colour;
    smoke(b.at, b.nrm, smokeColour, nSmoke, b.radius);
    glow(b, s.mat, k, nGlow);
    made += nSparks + nDust + nChips + nSmoke + nGlow + chunks(b, s.tex, nChunks);
    if (!yours)
    {
        counts.remoteMade += made;
    }

    s.workTime.mark();
    s.workHeat = press * heatOf(s.mat);
    heatBit(s.workHeat);
    return made;
}

void endFrame(float dt)
{
    const bool first = seat::current().index == 0;
    if (first && cl.time < lastFrame - 1.0)
    {
        clear(); // (a new map or a load: the clock went back; a client's clock steps back a little with the net)
    }
    if (first)
    {
        lastFrame       = cl.time;
        const float cap = za::max(0.f, vr_drill_fx_cap.value);
        budget          = za::min(budget + cap * dt, cap * 0.25f);
    }
    const float in = za::max(0.001f, vr_drill_shake_in.value), out = za::max(0.001f, vr_drill_shake_out.value);
    auto&       hands = local().hands;
    // (the other players' grinds, shared: once, in the last seat's; a seat that left can leave a gap before it)
    bool last = true;
    for (int i = seat::current().index + 1; i < seat::maxSeats; i++)
    {
        last = last && !seat::plays(i);
    }
    for (int key = 0; key < (last ? maxGrinders : 2); key++)
    {
        Grind& s = key < 2 ? hands[key] : remote[key - 2];
        s.ramp   = s.grinding ? za::min(1.f, s.ramp + dt / in) : za::max(0.f, s.ramp - dt / out);
        if (key < 2 && fxOn())
        {
            buzzHands(s, key);
        }
        if (!s.grinding && (s.pit || s.hasHold) && !drill::keepsContact(s.workTime.age()))
        {
            const int pk = key < 2 ? cl.viewentity * 2 + key : key - 2;
            endPitKey(s, pk);
            s.hasHold = false;
            s.held = s.strain = 0.f;
        }
        s.grinding = false;
    }
}

void carved(const glm::vec3& centre, const glm::vec3& normal, float radius, const char* texture, za::U32 seed)
{
    if (!cl.worldmodel || radius <= 0.f)
    {
        return;
    }
    // A deep crack with a sharper snap over it, distinct from the grind and the small pieces landing.
    // Once per cut, shared by the seats. Physics sound volume applies even when the visual effects are off.
    const char* tex      = texture ? texture : "";
    const auto  material = physsound::materialOfTexture(tex);
    physsound::localImpact(material, 2, centre, 1.f, 0.75f);
    physsound::localImpact(material, 1, centre, 0.55f, 1.1f);

    const float amount = za::max(0.f, vr_drill_fx_burst.value);
    if (!fxOn() || amount <= 0.f)
    {
        return;
    }
    const Mat       m      = matOf(tex, false);
    const Look&     l      = lookOf(m);
    const glm::vec3 n      = glm::length(normal) > 1e-4f ? glm::normalize(normal) : glm::vec3{0.f, 0.f, 1.f};
    const float     shade  = shadeAt(centre + n * radius);
    const glm::vec3 colour = dustColour(tex, m) * shade;
    za::U32         s      = seed | 1u;
    int             made   = 0;
    // A dense cloud of the wall's dust filling the hole and rolling out of its mouth (the hole appears behind it).
    const int nDust = take(static_cast<int>(36.f * amount * za::max(l.dust, 0.4f) + 0.5f), true);
    for (int i = 0; i < nDust; i++)
    {
        particles::GunParticle g;
        g.kind        = particles::GunParticle::Smoke;
        g.org         = centre + n * (radius * 0.3f) + inBall() * (radius * 0.5f);
        g.vel         = n * vrand::range(rng, 30.f, 90.f) + inBall() * 25.f;
        const float k = vrand::range(rng, 0.85f, 1.1f);
        g.color       = glm::vec4{colour * k, vrand::range(rng, 0.6f, 0.8f)};
        g.scale       = vrand::range(rng, 4.f, 7.f);
        g.grow        = vrand::range(rng, 16.f, 24.f);
        g.life        = vrand::range(rng, 0.5f, 0.9f);
        g.drag        = 3.f;
        g.gravity     = 0.05f;
        g.turb        = 15.f;
        made += put(g);
    }
    glm::vec3 t1, t2;
    basis(n, t1, t2);
    const int nChips = take(static_cast<int>(32.f * amount * l.chips + 0.5f), true);
    for (int i = 0; i < nChips; i++)
    {
        particles::GunParticle g;
        g.kind               = particles::GunParticle::Chip;
        const float     a    = vrand::range(rng, 0.f, glm::two_pi<float>());
        const glm::vec3 side = t1 * za::cos(a) + t2 * za::sin(a);
        g.org                = centre + n * (radius * 0.3f) + side * (radius * vrand::range(rng, 0.f, 0.6f));
        g.vel                = n * vrand::range(rng, 80.f, 200.f) + side * vrand::range(rng, 30.f, 120.f) +
                               glm::vec3{0.f, 0.f, vrand::range(rng, 20.f, 80.f)};
        const glm::vec3 c    = m == Mat::Metal ? glm::vec3{0.78f, 0.78f, 0.8f} * (shade + 0.25f)
                                               : colour * vrand::range(rng, 0.7f, 1.1f);
        g.color              = glm::vec4{c, 1.f};
        g.scale              = vrand::range(rng, 0.7f, 1.4f);
        g.life               = vrand::range(rng, 0.5f, 0.9f);
        g.drag               = 1.f;
        g.gravity            = 1.f;
        made += put(g);
    }
    Bite b;
    b.at     = centre + n * (radius * 0.3f);
    b.nrm    = n;
    b.dir    = -n;
    b.radius = radius * 0.6f;
    basis(b.dir, b.u, b.v);
    const int nSparks = take(static_cast<int>((m == Mat::Metal   ? 24.f
                                               : m == Mat::Stone ? 6.f
                                                                 : 0.f) *
                                                  amount +
                                              0.5f),
                             true);
    sparks(b, m, nSparks);
    const glm::vec3 smokeColour = glm::dot(l.smoke, l.smoke) > 0.f ? l.smoke * shade : colour;
    const int       nSmoke      = take(static_cast<int>(3.f * amount + 0.5f), true);
    smoke(b.at, n, smokeColour, nSmoke, radius * 0.4f);
    made += nSparks + nSmoke;
    // Throw larger pieces clear of the dust, including slivers of metal when the wall finally gives.
    const int nChunks = static_cast<int>(9.f * amount * za::max(l.chunks, 0.35f) + 0.5f);
    const int before  = rubble::thrownCount();
    for (int i = 0; i < nChunks && tex[0]; i++)
    {
        const float     a    = vrand::xorshiftRange(s, 0.f, glm::two_pi<float>());
        const glm::vec3 side = t1 * za::cos(a) + t2 * za::sin(a);
        const glm::vec3 vel  = n * vrand::xorshiftRange(s, 90.f, 220.f) + side * vrand::xorshiftRange(s, 20.f, 110.f) +
                               glm::vec3{0.f, 0.f, vrand::xorshiftRange(s, 30.f, 110.f)};
        rubble::fling(tex, centre + n * (radius * 0.4f) + side * (radius * 0.3f), vel, vrand::xorshiftRange(s, 0.25f, 0.55f), s);
    }
    made += rubble::thrownCount() - before;
    counts.bursts++;
    counts.burstMade += made;
}

void claw(const glm::vec3& at, const glm::vec3& normal, float hard)
{
    if (hard <= 0.f || glm::length(normal) < 1e-3f)
    {
        return;
    }
    const glm::vec3 n = glm::normalize(normal);
    char            tex[16]{};
    if (!geomodnet::runtime().textureAt(glm::dvec3{at}, glm::dvec3{n}, tex))
    {
        tex[0] = 0;
    }
    const Mat       m      = matOf(tex, false);
    const Look&     l      = lookOf(m);
    const float     shade  = shadeAt(at + n * 6.f);
    const glm::vec3 colour = dustColour(tex, m) * shade;
    glm::vec3       t1, t2;
    basis(n, t1, t2);
    const auto side = [&]
    {
        const float a = vrand::range(rng, 0.f, glm::two_pi<float>());
        return t1 * za::cos(a) + t2 * za::sin(a);
    };
    const int nDust = take(static_cast<int>(7.f * hard * za::max(l.dust, 0.35f) + 0.5f), true);
    for (int i = 0; i < nDust; i++)
    {
        particles::GunParticle g;
        g.kind    = particles::GunParticle::Smoke;
        g.org     = at + n * 2.f + side() * vrand::range(rng, 0.f, 6.f);
        g.vel     = n * vrand::range(rng, 12.f, 45.f) + side() * vrand::range(rng, 5.f, 30.f);
        g.color   = glm::vec4{colour * vrand::range(rng, 0.9f, 1.15f), vrand::range(rng, 0.4f, 0.6f)};
        g.scale   = vrand::range(rng, 2.f, 4.f);
        g.grow    = vrand::range(rng, 9.f, 16.f);
        g.life    = vrand::range(rng, 0.7f, 1.4f);
        g.drag    = 3.f;
        g.gravity = 0.06f; // (it sinks down the wall)
        g.turb    = 12.f;
        counts.dust += put(g);
    }
    const int nChips = take(static_cast<int>(9.f * hard * za::max(l.chips, 0.3f) + 0.5f), true);
    for (int i = 0; i < nChips; i++)
    {
        particles::GunParticle g;
        g.kind    = particles::GunParticle::Chip;
        g.org     = at + n + side() * vrand::range(rng, 0.f, 5.f);
        g.vel     = n * vrand::range(rng, 30.f, 110.f) + side() * vrand::range(rng, 15.f, 70.f);
        g.color   = glm::vec4{(m == Mat::Metal ? glm::vec3{0.78f, 0.78f, 0.8f} * (shade + 0.25f)
                                               : colour * vrand::range(rng, 0.7f, 1.1f)),
                              1.f};
        g.scale   = vrand::range(rng, 0.6f, 1.3f);
        g.life    = vrand::range(rng, 0.6f, 1.1f);
        g.drag    = 0.6f;
        g.gravity = 1.f;
        counts.chips += put(g);
    }
    if (m == Mat::Metal)
    {
        Bite b;
        b.at     = at;
        b.nrm    = n;
        b.dir    = -n;
        b.radius = 4.f;
        basis(b.dir, b.u, b.v);
        sparks(b, m, take(static_cast<int>(6.f * hard + 0.5f), true));
    }
    const int nChunks = m == Mat::Metal ? 0 : static_cast<int>(1.6f * hard + vrand::range(rng, 0.f, 0.9f));
    for (int i = 0; i < nChunks && tex[0]; i++)
    {
        const glm::vec3 vel = n * vrand::range(rng, 35.f, 100.f) + side() * vrand::range(rng, 10.f, 50.f);
        rubble::fling(tex, at + n * 3.f + side() * 4.f, vel, vrand::range(rng, 0.14f, 0.3f), chunkSeed += 0x9E3779B9u);
    }
}

void handShake(int hand, float two, glm::vec3& pos, glm::vec3& angles)
{
    pos    = glm::vec3{0.f};
    angles = glm::vec3{0.f};
    if (hand < 0 || hand > 1 || !fxOn())
    {
        return;
    }
    const Grind& s  = local().hands[hand];
    const float  k  = s.ramp * s.strength;
    const float  mm = za::max(0.f, vr_drill_shake_mm.value) * k *
                      (1.f - za::clamp(two, 0.f, 1.f) * (1.f - za::clamp(vr_drill_shake_2h.value, 0.f, 1.f)));
    if (mm <= 0.f)
    {
        return;
    }
    const float t = clock();
    pos = glm::vec3{shakeAt(t, hand, 0), shakeAt(t, hand, 1), shakeAt(t, hand, 2)} * (mm * 0.001f * units::metresToUnits());
    angles           = glm::vec3{shakeAt(t, hand, 3), shakeAt(t, hand, 4), shakeAt(t, hand, 5)} *
                       (mm * za::max(0.f, vr_drill_shake_turn.value));
    counts.peakShake = za::max(counts.peakShake, mm);
}

void flatView(glm::vec3& angles)
{
    if (!fxOn() || vr_drill_shake_flat.value == 0.f || !flatplay::active())
    {
        return;
    }
    const auto& grinds = local().hands;
    const float k   = za::min(za::max(grinds[0].ramp * grinds[0].strength, grinds[1].ramp * grinds[1].strength), 1.5f);
    const float deg = za::max(0.f, vr_drill_shake_flat_deg.value) * k;
    if (deg <= 0.f)
    {
        return;
    }
    const float t = clock() * 0.5f; // (the view's slower than the hands')
    angles.x += deg * shakeAt(t, 2, 0);
    angles.y += deg * 0.6f * shakeAt(t, 2, 1);
    angles.z += deg * 0.5f * shakeAt(t, 2, 2);
    counts.peakFlat = za::max(counts.peakFlat, deg);
}

Stats& stats()
{
    return counts;
}


float strainOf(int player, int hand)
{
    if (hand < 0 || hand > 1)
    {
        return 0.f;
    }
    if (player <= 0)
    {
        return local().hands[hand].strain;
    }
    const int key = player * 2 + hand;
    return key < maxGrinders - 2 ? remote[key].strain : 0.f;
}

void clear()
{
    for (int i = 0; i < seat::maxSeats; i++)
    {
        seat::resetPart<DrillHands>(seat::at(i), seat::Part::DrillFx);
    }
    for (Grind& g : remote)
    {
        g = Grind{};
    }
    budget    = 0.f;
    lastFrame = -1.0;
    counts    = Stats{};
}

} // namespace qvr::drillfx
