// vr_burnfx.cpp -- the sound, smoke and embers of burning grass, moss and cobwebs (vr_burnfx.hpp).

#include "vr_burnfx.hpp"

#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Exp.hpp"
#include "Zancle/Math/Floor.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sqrt.hpp"

#include <glm/geometric.hpp>

#include "q_types.h"
#include "q_limits.h"
#include "bspfile.h"
#include "q_sound.h"
#include "client.h"
#include "progs.h"
#include "server.h"
#include "world.h"
#include "gl_model.h"
#include "vr_physsound.hpp"
#include "vr_amb_moss.hpp"
#include "vr_amb_webs.hpp"
#include "vr_grasssurf.hpp"
#include "cvars/vr_cvars_misc_a.hpp"
#include "cvars/vr_cvars_misc_g.hpp"
#include "cvars/vr_cvars_misc_m.hpp"
#include "tunables/vr_tunables_amb.hpp"
#include "tunables/vr_tunables_moss.hpp"
#include "Zancle/Container/Vector.hpp"
#include "cmd.h"
#include "console.h"
#include "render.h"
#include "sys.h"

#include "cvars/vr_cvars_misc_b.hpp"
#include "tunables/vr_tunables_grass.hpp"
#include "tunables/vr_tunables_misc_b.hpp"
#include "vr_geom.hpp"
#include "vr_hash.hpp"
#include "vr_mem.hpp"
#include "vr_particles.hpp"
#include "vr_random.hpp"

namespace qvr::burnfx
{
namespace
{

constexpr const char* LOOP_NAME  = "vr/burn_loop.wav";
constexpr const char* CATCH_NAME = "vr/burn_catch.wav";

constexpr int   ENTITY       = -0x0F1C00; // the fronts' sounds' entity (one a front, down from here; no real one)
constexpr int   CHANNEL      = 1;         // (one sound at a time on it: it replaces)
constexpr int   SPOTS        = 8;         // the last places that caught, a front's (the smoke leaves them)
constexpr float JOIN         = 160.f;     // units: what catches this near a front joins it
constexpr float COOL         = 1.5f;      // s: a front's heat falls to 1/e of itself
constexpr float HEAT_MOST    = 60.f;      // (a blast's field: near out in about six seconds, not more)
constexpr float OUT          = 0.4f;      // the heat under which a front is out
constexpr float DYING        = 0.6f;      // s after something last caught that the fire starts to die down
constexpr float LAST         = 2.5f;      // ... and is out (a moss strand burns 1.8 s, vr_amb_moss.cpp)
constexpr float SILENT       = 0.02f;     // the level under which its sound stops
constexpr float FADE_IN      = 0.12f;     // s: its sound up from nothing to full
constexpr float FADE_OUT     = 0.5f;      // ... and down
constexpr float WHOOSH_FROM  = 24.f;      // the amount caught at once that whooshes
constexpr float WHOOSH_EVERY = 0.7f;      // s between two whooshes
constexpr float ATTENUATION  = 1.6f;      // (nearer than Quake's 1: a small fire)
constexpr float FX_FAR       = 900.f;     // units: no smoke or embers of a fire farther than this
constexpr float PUFFS        = 7.f;       // smoke puffs a second of a front at its fullest
constexpr float EMBERS       = 9.f;       // and embers
constexpr float SMOKE_ALPHA  = 0.6f;      // (drillburn s3: 0.4 was "not really visible")
constexpr float SMOKE_SIZE   = 0.55f;     // (of a smouldering body's wisps, a quarter of a torch's: small, soft)
constexpr float SMOKE_NEAR   = 18.f;      // units: no puff made this near the eye (one would fill the view)

struct Front
{
    glm::vec3  at{0.f};
    float      heat{0.f};
    float      caught{0.f}; // told since the last frame (the whoosh)
    float      quiet{0.f};  // s since something last caught
    glm::vec3  spots[SPOTS]{};
    int        spotCount{0};
    int        spotNext{0};
    float      puffsOwed{0.f};
    float      embersOwed{0.f};
    float      loud{0.f}; // its sound's level now
    channel_t* ch{nullptr};
};

struct State
{
    sfx_t*  loop{nullptr};
    sfx_t*  whoosh{nullptr};
    Front   fronts[FRONTS];
    bool    any{false}; // a front alight, or still heard
    double  last{-1.0};
    double  nextWhoosh{0.0};
    za::U32 rng{0x6275726eu};
    Stats   stats;
};
// seat-shared: one world's fires (the seats see and hear the same ones).
State st;

// A front's level (0..1) of its heat: a tuft's little, a field's all of it; gone LAST seconds after the last flame.
[[nodiscard]] float levelOf(const Front& f)
{
    const float going = za::clamp((f.quiet - DYING) / (LAST - DYING), 0.f, 1.f);
    return (1.f - za::exp(-f.heat / za::max(vr_burnfx_full.value, 1.f))) * (1.f - going) * (1.f - going);
}

[[nodiscard]] channel_t* playing(const Front& f, const int ent)
{
    channel_t* ch = f.ch;
    return ch && st.loop && ch->sfx == st.loop && ch->entnum == ent && ch->entchannel == CHANNEL ? ch : nullptr;
}

void stopSound(Front& f, const int ent)
{
    if (f.ch)
    {
        S_MixJoin(); // (a read of the channels on the main thread: the pool's mix done first, S_MixKick)
        if (channel_t* ch = playing(f, ent))
        {
            ch->sfx = nullptr;
        }
        f.ch = nullptr;
    }
    f.loud = 0.f;
}

// The front's crackle at its level now, where it burns now: started (looping: its cue point) or kept up to date.
void sound(Front& f, const int i, const float dt)
{
    const int   ent    = ENTITY - i;
    const float volume = za::clamp(vr_burnfx_sound.value, 0.f, 1.f);
    const float want   = levelOf(f);
    f.loud += za::clamp(want - f.loud, -dt / FADE_OUT, dt / FADE_IN);
    if (volume <= 0.f || !st.loop || f.loud < SILENT)
    {
        if (f.ch)
        {
            stopSound(f, ent);
        }
        return;
    }
    const float gain  = volume * za::sqrt(f.loud); // (a tuft's soft, not lost under the rest)
    const float pitch = 1.12f - 0.2f * f.loud;     // (a big fire lower)
    S_MixJoin();                                   // (a read of the channels on the main thread, as above)
    channel_t* ch = playing(f, ent);
    if (!ch)
    {
        vec3_t o{f.at.x, f.at.y, f.at.z};
        S_StartSoundPitch(ent, CHANNEL, st.loop, o, gain, ATTENUATION, pitch);
        f.ch = nullptr;
        for (int k = 0; k < NUM_AMBIENTS + MAX_DYNAMIC_CHANNELS; ++k)
        {
            channel_t& c = snd_channels[k];
            if (c.sfx == st.loop && c.entnum == ent && c.entchannel == CHANNEL)
            {
                f.ch = &c;
                break;
            }
        }
        ch = f.ch;
        if (!ch)
        {
            return; // (no sound system, or not heard: tried again next frame)
        }
    }
    ch->master_vol = static_cast<int>(gain * 255.f);
    ch->pitch      = pitch;
    ch->resampled  = 1; // (its end reckoned again at the new rate: snd_mix.c)
    geom::store(f.at, ch->origin);
}

// The smoke and the embers of a front over `dt`, from the last places that caught.
void particles(Front& f, const float dt)
{
    if (f.spotCount == 0 || !particles::enabled())
    {
        return;
    }
    const glm::vec3 eye{r_refdef.vieworg[0], r_refdef.vieworg[1], r_refdef.vieworg[2]};
    if (glm::distance(eye, f.at) > FX_FAR)
    {
        return;
    }
    const float level = levelOf(f);
    const auto  spot  = [&f](const float spread)
    {
        const int k = za::min(static_cast<int>(vrand::xorshift01(st.rng) * static_cast<float>(f.spotCount)),
                              f.spotCount - 1);
        return f.spots[k] + glm::vec3{vrand::xorshiftRange(st.rng, -spread, spread),
                                      vrand::xorshiftRange(st.rng, -spread, spread),
                                      vrand::xorshiftRange(st.rng, 0.f, spread * 0.5f)};
    };
    const float size = za::clamp(vr_burnfx_smoke_size.value, 0.2f, 6.f);
    f.puffsOwed += dt * PUFFS * level * za::clamp(vr_burnfx_smoke.value, 0.f, 8.f);
    for (; f.puffsOwed >= 1.f; f.puffsOwed -= 1.f)
    {
        const glm::vec3 from = spot(5.f);
        if (glm::distance(from, eye) < SMOKE_NEAR)
        {
            continue;
        }
        particles::smoulderSmoke(from, glm::vec3{0.f, 0.f, 1.f}, 1, SMOKE_ALPHA * (0.5f + 0.5f * level), SMOKE_SIZE * size);
        ++st.stats.puffs;
    }
    f.embersOwed += dt * EMBERS * level * za::clamp(vr_burnfx_embers.value, 0.f, 4.f);
    for (; f.embersOwed >= 1.f; f.embersOwed -= 1.f)
    {
        const glm::vec3 vel{vrand::xorshiftRange(st.rng, -14.f, 14.f),
                            vrand::xorshiftRange(st.rng, -14.f, 14.f),
                            vrand::xorshiftRange(st.rng, 18.f, 46.f)};
        particles::hotEmber(spot(5.f), vel, glm::vec3{1.f, 0.42f, 0.08f}, 0.9f);
        ++st.stats.embers;
    }
}

// What caught this frame, if it was a lot at once: the whoosh of it going up.
void whoosh(Front& f)
{
    const float caught = f.caught;
    f.caught           = 0.f;
    if (caught < WHOOSH_FROM || cl.time < st.nextWhoosh || !st.whoosh)
    {
        return;
    }
    const float volume = za::clamp(vr_burnfx_sound.value, 0.f, 1.f) * za::clamp(0.35f + caught * 0.004f, 0.f, 1.f);
    if (volume > 0.f)
    {
        vec3_t o{f.at.x, f.at.y, f.at.z};
        S_StartSoundPitch(0, 0, st.whoosh, o, volume, ATTENUATION, vrand::xorshiftRange(st.rng, 0.9f, 1.1f));
        ++st.stats.whooshes;
    }
    st.nextWhoosh = cl.time + static_cast<double>(WHOOSH_EVERY);
}

void info_f()
{
    const Stats s = stats();
    Con_Printf(
        "vr_burnfx_info: %d fires alight (level %.2f), %d heard; since the map: %.0f told, %d puffs, %d embers, %d "
        "whooshes; most %.3f ms a frame\n",
        s.alight,
        s.level,
        s.voices,
        s.told,
        s.puffs,
        s.embers,
        s.whooshes,
        s.mostMs);
}

// (the sounds stop with the client: a new map's S_StopAllSounds)
void reset()
{
    for (Front& f : st.fronts)
    {
        f = Front{};
    }
    st.any        = false;
    st.last       = -1.0;
    st.nextWhoosh = 0.0;
    st.stats      = Stats{};
}
// seat-shared: a registration, not state.
mem::Reset burnfxClientStateReset{"burnfx", mem::ResetEvent::ClientState, mem::ResetPhase::State, &reset};

// The front's unevenness at a cell, in seconds (about -1..1 times FRONT_LOBES + FRONT_CELL): value noise 5 cells
// wide (the lobes) plus the cell's own.
[[nodiscard]] float frontNoise(const int gx, const int gy)
{
    constexpr int LOBE = 5;
    const int     lx   = static_cast<int>(za::floor(static_cast<float>(gx) / static_cast<float>(LOBE)));
    const int     ly   = static_cast<int>(za::floor(static_cast<float>(gy) / static_cast<float>(LOBE)));
    const float   fx   = static_cast<float>(gx - lx * LOBE) / static_cast<float>(LOBE);
    const float   fy   = static_cast<float>(gy - ly * LOBE) / static_cast<float>(LOBE);
    const float   sx   = fx * fx * (3.f - 2.f * fx);
    const float   sy   = fy * fy * (3.f - 2.f * fy);
    constexpr int SALT = 7919;
    const float   a    = cellNoise(lx + SALT, ly);
    const float   b    = cellNoise(lx + 1 + SALT, ly);
    const float   c    = cellNoise(lx + SALT, ly + 1);
    const float   d    = cellNoise(lx + 1 + SALT, ly + 1);
    const float   lobe = (a + (b - a) * sx) + ((c + (d - c) * sx) - (a + (b - a) * sx)) * sy;
    return lobe * 2.f * FRONT_LOBES + cellNoise(gx - SALT, gy + SALT) * 2.f * FRONT_CELL;
}

} // namespace

float cellNoise(const int gx, const int gy)
{
    const za::U32 h = hashU32(static_cast<za::U32>(gx) * 73856093u ^ static_cast<za::U32>(gy) * 19349663u ^ 0x6275726eu);
    return static_cast<float>(h & 0xffffu) * (1.f / 65535.f) - 0.5f;
}

bool fireShown()
{
    return vr_burnfx_glow.value > 0.f;
}

float fireGlow()
{
    return za::clamp(vr_burnfx_glow.value, 0.f, 4.f);
}

float fireSpeed()
{
    return za::max(vr_grass_burn_spread.value, 0.f);
}

float fireTime()
{
    return za::clamp(vr_grass_burn_time.value, 0.2f, 20.f);
}

float frontWait(const float d, const int gx, const int gy)
{
    const float speed = fireSpeed();
    if (speed <= 0.f)
    {
        return 0.f;
    }
    const float t = d / speed;
    return za::max(t + frontNoise(gx, gy) * za::min(t * 4.f, 1.f), 0.f);
}

// The server remembers recent causes of ignition, never a client's audible fronts or streamed
// chunks. Only query vegetation near a fuse within one of those areas. Sampling moving sources
// at ten Hz bounds the work independently of the render rate and the number of seats.
namespace
{
struct Area
{
    glm::vec3 at;
    Source    source;
    double    start, last;
};
struct Heat
{
    za::Vector<Area> areas;
    double           next{};
    bool             active{}, sample{};
};
Heat heat; // seat-shared: authoritative server state

void resetHeat()
{
    heat = Heat{};
}
// seat-shared: registration for the server world
mem::Reset heatReset{"vegetation heat", mem::ResetEvent::ServerWorld, mem::ResetPhase::State, &resetHeat};

bool enabled()
{
    return sv.worldmodel && fireShown() &&
           (vr_grass.value > 0.f || (vr_moss.value > 0.f && vr_moss_burn.value > 0.f) ||
            (vr_amb_webs.value > 0.f && vr_amb_webs_burn.value > 0.f));
}

bool clearPath(glm::vec3 a, glm::vec3 b)
{
    const trace_t tr = SV_Move(&a.x, vec3_origin, vec3_origin, &b.x, MOVE_NOMONSTERS, nullptr);
    return !tr.startsolid && !tr.allsolid && tr.fraction == 1.f;
}
} // namespace

bool serverTick(bool present)
{
    heat.active = present;
    if (!present)
    {
        heat.areas.clear();
        heat.next   = 0;
        heat.sample = false;
        return false;
    }
    const double now = sv.qcvm.time;
    heat.sample      = now >= heat.next;
    if (!heat.sample)
        return false;
    heat.next = now + 0.1;
    if (!enabled())
    {
        heat.areas.clear();
        heat.sample = false;
        return false;
    }
    const double lifetime = fireTime() + (fireSpeed() > 0.f ? za::min(5.f, 512.f / fireSpeed()) : 0.f) + 0.4;
    for (za::SizeT i = heat.areas.size(); i > 0; --i)
    {
        Area& area = heat.areas[i - 1];
        if (now - area.last > lifetime)
        {
            area = heat.areas.back();
            heat.areas.popBack();
        }
    }
    return true;
}

void serverSource(const glm::vec3& pos, Source source)
{
    if (!heat.active || !enabled() || (source != Source::Blast && !heat.sample))
        return;
    const double now = sv.qcvm.time;
    for (Area& area : heat.areas)
    {
        const glm::vec3 d = pos - area.at;
        if (source == area.source && glm::dot(d, d) < 4.f)
        {
            // A stationary flame does not repeatedly set the same patch alight.
            if (source == Source::Blast || now - area.last > 0.3)
            {
                area.start = now;
                area.at    = pos;
            }
            area.last = now;
            return;
        }
    }
    constexpr za::SizeT capacity = 1024;
    if (heat.areas.empty())
        heat.areas.reserve(capacity);
    if (heat.areas.size() < capacity)
        heat.areas.pushBack(Area{pos, source, now, now});
}

bool touches(const glm::vec3& at)
{
    if (!heat.sample || heat.areas.empty())
        return false;
    const double now      = sv.qcvm.time;
    const float  duration = fireTime();
    const float  speed    = fireSpeed();
    // At most one placement probe for each kind, even when a trail of fire overlaps itself.
    struct Probe
    {
        const Area* area{};
        float       reach{}, margin{-6.f};
        void        consider(const Area& a, float r, float distance)
        {
            if (r > 0.f && r - distance > margin)
            {
                area   = &a;
                reach  = r;
                margin = r - distance;
            }
        }
    };
    Probe clumps, webs;
    bool  checkedFloor = false;
    for (const Area& area : heat.areas)
    {
        const float     age   = static_cast<float>(now - area.start);
        const bool      blast = area.source == Source::Blast;
        const bool      small = area.source == Source::Lighter;
        const float     grass = vr_grass.value > 0.f
                                    ? (small ? za::min(8.f, vr_grass_burn_flame.value)
                                             : (blast ? vr_grass_burn_blast.value : vr_grass_burn_flame.value))
                                    : 0.f;
        const float     moss  = vr_moss.value > 0.f && vr_moss_burn.value > 0.f
                                    ? (small ? 1.3f : (blast ? vr_moss_burn_blast.value : vr_moss_burn_flame.value))
                                    : 0.f;
        const float     web   = vr_amb_webs.value > 0.f && vr_amb_webs_burn.value > 0.f
                                    ? (small ? 1.f : vr_amb_webs_burn.value * (blast ? 1.f : 1.f / 3.f))
                                    : 0.f;
        const glm::vec3 delta = at - area.at;
        const float     reach = za::max(grass, za::max(moss, web)) + 6.f;
        if (glm::dot(delta, delta) > reach * reach || age < 0.f)
            continue;
        const float distance = glm::length(delta);
        const float delay    = speed > 0.f ? distance / speed : 0.f;
        if (age < delay || age > delay / WEB_SPEED + duration || !clearPath(area.at, at))
            continue;

        // A grass cell at the fuse's feet: the same texture marks as the renderer, no
        // dependence on the host's PVS. The flame cannot jump to a different storey.
        if (!checkedFloor && grass > 0.f && distance < grass + 6.f && age < delay + duration)
        {
            checkedFloor            = true;
            const msurface_t* floor = physsound::surfaceOnSegment(sv.worldmodel, at, at - glm::vec3{0.f, 0.f, 6.f});
            if (floor && grass::surf::outwardNormal(floor).z > 0.5f)
            {
                const texture_t* tx = grass::surf::texture(sv.worldmodel, floor);
                if (tx && grass::surf::turf(tx))
                    return true;
            }
        }
        if (age < delay + duration)
            clumps.consider(area, moss, distance);
        if (age >= delay / WEB_SPEED && age < delay / WEB_SPEED + duration * WEB_TIME)
            webs.consider(area, web, distance);
    }
    return (clumps.area && ambmoss::serverContact(sv.worldmodel, at, clumps.area->at, clumps.reach)) ||
           (webs.area && ambwebs::serverContact(sv.worldmodel, at, webs.area->at, webs.reach));
}

void lit(const glm::vec3& at, const float amount)
{
    if (amount <= 0.f)
    {
        return;
    }
    // The nearest front within reach; else one that is out; else the coolest, if this is the bigger fire; else the
    // nearest all the same (its heat, not its place).
    Front* near = nullptr;
    Front* cool = &st.fronts[0];
    float  best = 1e30f;
    for (Front& f : st.fronts)
    {
        cool          = f.heat < cool->heat ? &f : cool;
        const float d = glm::distance(f.at, at);
        if (f.heat > 0.f && d < best)
        {
            best = d;
            near = &f;
        }
    }
    const bool join = near && best < JOIN;
    if (!join && cool->heat > 0.f && cool->heat >= amount)
    {
        return; // (FRONTS bigger fires burn already)
    }
    Front& f = join ? *near : *cool;
    if (!join)
    {
        // (a new fire: its sound follows it there from the start, up from nothing)
        f.heat      = 0.f;
        f.loud      = 0.f;
        f.caught    = 0.f;
        f.spotCount = 0;
        f.spotNext  = 0;
    }
    const float share = join ? za::clamp(amount * 3.f / (f.heat + amount * 3.f), 0.f, 1.f) : 1.f; // (it follows the front)
    f.at   = f.at + (at - f.at) * share;
    f.heat = za::min(f.heat + amount, HEAT_MOST);
    f.caught += amount;
    f.quiet             = 0.f;
    f.spots[f.spotNext] = at;
    f.spotNext          = (f.spotNext + 1) % SPOTS;
    f.spotCount         = za::min(f.spotCount + 1, SPOTS);
    st.stats.told += amount;
    st.any = true;
}

void prepare()
{
    st.loop   = S_PrecacheSound(LOOP_NAME);
    st.whoosh = S_PrecacheSound(CATCH_NAME);
}

void init()
{
    Cmd_AddCommand("vr_burnfx_info", info_f); // Debug > Ambient: the fires heard and smoking now, counts, cost
    testInit();
}

void frame()
{
    if (!st.any)
    {
        st.last = cl.time;
        return; // (nothing burns: nothing done)
    }
    const double t0 = Sys_DoubleTime();
    const float  dt = st.last >= 0.0 ? za::clamp(static_cast<float>(cl.time - st.last), 0.f, 0.1f) : 0.f;
    st.last         = cl.time;
    const bool on   = cls.state == ca_connected && cls.signon == SIGNONS && cl.worldmodel;
    st.any          = false;
    for (int i = 0; i < FRONTS; ++i)
    {
        Front& f = st.fronts[i];
        if (!on)
        {
            stopSound(f, ENTITY - i);
            f = Front{};
            continue;
        }
        whoosh(f);
        sound(f, i, dt);
        particles(f, dt);
        f.quiet += dt;
        f.heat = f.heat > OUT && f.quiet < LAST ? f.heat * za::exp(-dt / COOL) : 0.f;
        st.any = st.any || f.heat > 0.f || f.ch || f.loud > 0.f;
    }
    st.stats.mostMs = za::max(st.stats.mostMs, (Sys_DoubleTime() - t0) * 1000.0);
}

Stats stats()
{
    Stats s = st.stats;
    S_MixJoin(); // (the channels read, as above)
    for (int i = 0; i < FRONTS; ++i)
    {
        const Front& f = st.fronts[i];
        s.alight += f.heat > 0.f ? 1 : 0;
        s.level = za::max(s.level, f.heat > 0.f ? levelOf(f) : 0.f);
        s.voices += playing(f, ENTITY - i) ? 1 : 0;
    }
    return s;
}

void clear()
{
    for (int i = 0; i < FRONTS; ++i)
    {
        stopSound(st.fronts[i], ENTITY - i);
    }
    reset();
}

} // namespace qvr::burnfx
