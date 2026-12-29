// vr_grasssound.cpp -- see vr_grasssound.hpp.

#include "vr_grasssound.hpp"
#include "vr_framestep.hpp"
#include "q_types.h"
#include "cvars/vr_cvars_misc_g.hpp"
#include "cvars/vr_cvars_snd.hpp"
#include "tunables/vr_tunables_footstep.hpp"
#include "tunables/vr_tunables_grass.hpp"
#include "vr_grass.hpp"
#include "vr_grassburn.hpp"
#include "vr_hands.hpp"
#include "vr_mem.hpp"
#include "vr_random.hpp"
#include "vr_seat.hpp"
#include "vr_testkit.hpp"
#include "vr_treeboughs.hpp"
#include "vr_entlists.hpp"

#include <glm/geometric.hpp>
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>

#include "q_limits.h"
#include "common.h"
#include "cmd.h"
#include "console.h"
#include "render.h"
#include "q_sound.h"
#include "client.h"
#include "gl_model.h"
#include "glquake.h"
#include "host.h"
#include "view.h"

#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strstr.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Random/FastNonCryptoRng.hpp"
#include "Zancle/String/String.hpp"

namespace qvr::grasssound
{
namespace
{

enum class Kind : int
{
    Rustle,
    Crush,
    Count
};

// Who made it: its own on/off (vr_grass_sound_player, _hands, _others; a crush: vr_grass_sound_crush) and the counts.
enum class Source : int
{
    Player,
    Hand,
    Other,
    Count
};

constexpr int kindCount   = static_cast<int>(Kind::Count);
constexpr int sourceCount = static_cast<int>(Source::Count);
constexpr int maxVariants = 5;
constexpr int maxVoices   = 16;
constexpr int channelBase = 240; // entity-0 channels for voice-stealing (disjoint from goresound's 200..239)

constexpr const char* kindNames[kindCount]     = {"rustle", "crush"};
constexpr const char* sourceNames[sourceCount] = {"player", "hand", "other"};

// The takes (make_grass_sounds.py), their attenuation (quiet things: they die off soon) and their length when not loaded.
struct KindInfo
{
    const char* files[maxVariants];
    int         count;
    float       attenuation;
    float       seconds;
};
constexpr KindInfo kinds[kindCount] = {
    {{"vr/grass/rustle1.wav", "vr/grass/rustle2.wav", "vr/grass/rustle3.wav", "vr/grass/rustle4.wav", "vr/grass/rustle5.wav"},
     5,
     2.f,
     0.38f},
    {{"vr/grass/crush1.wav", "vr/grass/crush2.wav", "vr/grass/crush3.wav", "vr/grass/crush4.wav", nullptr}, 4, 1.5f, 0.3f},
};

constexpr float  maxDistance = 1000.f; // units: farther is not heard at all
constexpr float  playerFeet  = 24.f;   // the player's origin over its feet
constexpr float  feetReach   = 12.f;   // units over the grassy floor the feet count as in it
constexpr float  restReach   = 4.f; // a thing stopping this near the floor landed on it (a flyer stopping over it: not)
constexpr float  jumpCut     = 64.f;   // units in a frame: a teleport, not a move
constexpr float  fastest     = 2000.f; // units/s: a networked move this fast is a jump in place (a spawn, a teleport)
constexpr float  pitchJitter = 0.8f;   // of vr_snd_pitch_jitter
constexpr float  lieRise     = 8.f;    // units over the lying height to stand again (a crush again)
constexpr double crushEvery  = 0.3;    // s: one thing's crushes at most this often (a bounce)
constexpr float  crushStopped = 0.35f; // a fall stopped: its downward speed under this share of the last one's

// One moving thing's: where it was, how far it went through grass since its last rustle, when it last made one, its
// last networked downward speed (its landing).
struct Mover
{
    glm::vec3 last{0.f};
    bool      has{false};
    float     walked{0.f};
    float     walkTime{0.f}; // s of the stride so far (its mean speed: the rustle's)
    float     pace{0.f};     // its speed, followed over vr_grass_sound_slow_time (moved)

    double lastSound{-1e9};
    double lastCrush{-1e9};
    float  vz{0.f};
    double msgTime{-1.0};
    bool   onGround{true};
};

struct Voice
{
    double end{0.0};
    float  dist{0.f};
};

struct Sounds
{
    sfx_t* sfx[kindCount][maxVariants]{};
    float  seconds[kindCount][maxVariants]{};
    bool   loaded{false};
};

// The test's counts: each kind and source played (or, in the test's own steps, asked: the voices not capped), the
// loudest volume and the last.
struct Counts
{
    int   n[kindCount][sourceCount]{};
    float loudest[kindCount][sourceCount]{};
};

struct GrassSoundState
{
    Mover             players[MAX_SPLITSEATS];
    Mover             hands[MAX_SCOREBOARD + 1][2];
    za::Vector<Mover> ents;
    bool              lying[MAX_SPLITSEATS]{};
    double            lastTime{-1.0};
    Voice             voices[maxVoices]{};
    int               last[kindCount]{-1, -1};
    Counts            counts;
    bool              noCap{false}; // (vr_grass_sound_test's own steps: every one asked counted, near or far)
    const char*       who{nullptr}; // (the entity's model now: vr_grass_sound_debug's lines)
};

// seat-shared: the listener is the first seat's.
GrassSoundState st;
// seat-shared: loaded once.
Sounds sounds;
// seat-shared: the takes' and pitches' dice.
za::FastNonCryptoRng rng{0x9a55e0d1ull};

void clientReset()
{
    st = GrassSoundState{};
}
// seat-shared: a registration, not state.
mem::Reset clientStateReset{"grasssound", mem::ResetEvent::ClientWorld, mem::ResetPhase::State, &clientReset};

[[nodiscard]] bool on()
{
    return vr_grass_sound.value != 0.f && vr_grass.value != 0.f && vr_grass_sound_volume.value > 0.f &&
           cls.state == ca_connected && cl.worldmodel;
}

void load()
{
    for (int k = 0; k < kindCount; ++k)
    {
        for (int v = 0; v < kinds[k].count; ++v)
        {
            sfx_t* s             = S_PrecacheSound(kinds[k].files[v]);
            sounds.sfx[k][v]     = s;
            const sfxcache_t* c  = s ? S_LoadSound(s) : nullptr;
            sounds.seconds[k][v] = c && c->speed > 0 ? static_cast<float>(c->length) / static_cast<float>(c->speed)
                                                     : kinds[k].seconds;
        }
    }
    sounds.loaded = true;
}

// A take of `k`, never the last one.
[[nodiscard]] int pick(const int k)
{
    if (!sounds.loaded)
    {
        load();
    }
    return vrand::pickNonRepeating(rng, kinds[k].count, st.last[k]);
}

// From 0 at `lo` to 1 at `hi`.
[[nodiscard]] float ramp(const float x, const float lo, const float hi)
{
    return hi > lo ? za::clamp((x - lo) / (hi - lo), 0.f, 1.f) : (x >= hi ? 1.f : 0.f);
}

// A rustle's volume at `speed` over grass `density` (a thing's walk), before vr_grass_sound_volume.
[[nodiscard]] float rustleVolume(const float speed, const float density)
{
    const float t = ramp(speed, vr_grass_sound_walk_speed.value, vr_grass_sound_run_speed.value);
    return (vr_grass_sound_walk_vol.value + (vr_grass_sound_run_vol.value - vr_grass_sound_walk_vol.value) * t) *
           za::clamp(density, 0.f, 1.5f);
}

// A hand's: from a quarter at its slowest to full at four times that.
[[nodiscard]] float handVolume(const float speed, const float density)
{
    const float lo = za::max(vr_grass_sound_hand_speed.value, 1.f);
    return vr_grass_sound_hand_vol.value * (0.25f + 0.75f * ramp(speed, lo, lo * 4.f)) * za::clamp(density, 0.f, 1.5f);
}

// A crush's: from a fall's speed (units/s), its weight (1 a body's or a crate's; a gib's less) and the grass.
[[nodiscard]] float crushVolume(const float fall, const float weight, const float density)
{
    const float lo = za::max(vr_grass_sound_crush_speed.value, 1.f);
    return vr_grass_sound_crush_vol.value * (0.3f + 0.7f * ramp(fall, lo, lo * 4.f)) * za::clamp(weight, 0.2f, 1.5f) *
           za::clamp(density, 0.f, 1.5f);
}

[[nodiscard]] bool sourceOn(const Kind k, const Source s)
{
    if (k == Kind::Crush)
    {
        return vr_grass_sound_crush.value != 0.f;
    }
    const float v = s == Source::Player ? vr_grass_sound_player.value
                    : s == Source::Hand ? vr_grass_sound_hands.value
                                        : vr_grass_sound_others.value;
    return v != 0.f;
}

void log(const Kind k, const Source s, const char* what, const glm::vec3& at, const float density, const float speed, const float vol)
{
    if (vr_grass_sound_debug.value != 0.f)
    {
        Con_Printf("grasssound: %s %s%s%s %s at %.0f %.0f %.0f grass %.2f speed %.0f vol %.3f\n",
                   kindNames[static_cast<int>(k)],
                   sourceNames[static_cast<int>(s)],
                   st.who ? " " : "",
                   st.who ? st.who : "",
                   what,
                   at.x,
                   at.y,
                   at.z,
                   density,
                   speed,
                   vol);
    }
}

// One sound of `k` from `at`: dropped when too quiet or too far, or (the nearest vr_grass_sound_max kept) capped.
void emit(const Kind k, const Source s, const glm::vec3& at, const float density, const float speed, float vol)
{
    vol *= za::clamp(vr_grass_sound_volume.value, 0.f, 4.f);
    if (vol < 0.004f)
    {
        log(k, s, "quiet", at, density, speed, vol);
        return;
    }
    float dist = glm::length(at - glm::vec3{r_refdef.vieworg[0], r_refdef.vieworg[1], r_refdef.vieworg[2]});
    for (int i = 1; i < seat::maxSeats; ++i)
    {
        if (!seat::plays(i))
        {
            continue;
        }
        const seatview_t* sv = V_SeatViewOf(i);
        if (sv && sv->drawnframes > 0)
        {
            const float d = glm::length(at - glm::vec3{sv->drawnorg[0], sv->drawnorg[1], sv->drawnorg[2]});
            dist          = za::min(dist, d);
        }
    }
    if (dist > maxDistance && !st.noCap)
    {
        log(k, s, "far", at, density, speed, vol);
        return;
    }
    const int v    = pick(static_cast<int>(k));
    const int most = za::clamp(static_cast<int>(vr_grass_sound_max.value), 1, maxVoices);
    int       slot = -1;
    for (int i = 0; i < most && !st.noCap; ++i)
    {
        if (st.voices[i].end <= realtime)
        {
            slot = i;
            break;
        }
        if (st.voices[i].dist > dist && (slot < 0 || st.voices[i].dist > st.voices[slot].dist))
        {
            slot = i; // (a farther one gives way)
        }
    }
    if (slot < 0 && !st.noCap)
    {
        log(k, s, "capped", at, density, speed, vol);
        return;
    }
    const float pct   = za::clamp(vr_snd_pitch_jitter.value, 0.f, 25.f) * 0.01f * pitchJitter;
    const float pitch = 1.f + rng.getF(-pct, pct);
    if (slot >= 0)
    {
        st.voices[slot] = Voice{realtime + sounds.seconds[static_cast<int>(k)][v] / pitch, dist};
    }
    if (sfx_t* sfx = sounds.sfx[static_cast<int>(k)][v])
    {
        vec3_t    org{at.x, at.y, at.z};
        const int channel = slot >= 0 ? channelBase + slot : 0;
        S_StartSoundPitch(0, channel, sfx, org, za::min(vol, 1.f), kinds[static_cast<int>(k)].attenuation, pitch);
    }
    Counts& c = st.counts;
    ++c.n[static_cast<int>(k)][static_cast<int>(s)];
    c.loudest[static_cast<int>(k)][static_cast<int>(s)] = za::max(c.loudest[static_cast<int>(k)][static_cast<int>(s)], vol);
    log(k, s, "played", at, density, speed, vol);
}

// A thing moving through grass this frame: `at` its bottom (a hand: its place), `speed` units/s along the floor, `dt`
// s, `reach` units over the floor it counts as in the grass, `size` its stride's scale. One rustle each stride, at most
// one each gap; slower than the slowest: silent (and its stride starts again).
void moved(Mover&           m,
           const Source     s,
           const glm::vec3& at,
           const float      speed,
           const float      dt,
           const float      reach,
           const float      size,
           const double     now,
           const bool       loose = false)
{
    const bool  hand   = s == Source::Hand || loose;
    const float slow   = hand ? vr_grass_sound_hand_speed.value : vr_grass_sound_min_speed.value;
    const float stride = za::max(hand ? vr_grass_sound_hand_stride.value : vr_grass_sound_stride.value, 1.f) * size;
    // A quick graze can end before a full stride. Start on contact, then
    // accumulate distance, preserving the speed filter across uneven samples.
    const bool contact = hand && (!m.has || now - m.msgTime > 0.1);
    if (hand)
    {
        if (contact)
        {
            m.walked = m.walkTime = 0.f;
            m.pace                = speed;
        }
        m.has     = true;
        m.msgTime = now;
    }
    // Its pace, not one frame's reading, is held against the slowest speed: a frame's speed is the move between two
    // poses over that frame's time, and in real time it reads far off the thing's own (grassflake: a hand swept at 72
    // u/s read 15 to 390 u/s frame to frame; each frame under the slowest speed started the stride again, and the
    // sweep made no sound at all). The pace follows the readings over vr_grass_sound_slow_time.
    const float over = za::max(vr_grass_sound_slow_time.value, 0.f);
    m.pace += (speed - m.pace) * (dt > 0.f ? dt / (over + dt) : 0.f);
    if (!sourceOn(Kind::Rustle, s) || m.pace < za::max(slow, 1.f))
    {
        m.walked = m.walkTime = 0.f;
        return;
    }
    const float density = grass::densityAt(at, reach);
    if (density <= 0.f)
    {
        m.walked = m.walkTime = 0.f;
        return;
    }
    m.walked += speed * dt;
    m.walkTime += dt;
    if ((!contact && m.walked < stride) || now - m.lastSound < vr_grass_sound_gap.value)
    {
        return;
    }
    // (the stride's mean speed, not the last frame's reading: the rustle's loudness is the move's)
    const float mean = m.walked / za::max(m.walkTime, 1e-4f);
    m.walked = m.walkTime = 0.f;
    m.lastSound           = now;
    emit(Kind::Rustle, s, at, density, mean, hand ? handVolume(mean, density) : rustleVolume(mean, density));
}

// Something coming down at `fall` units/s onto `at` (its bottom), of `weight`: a crush if it is grass and fast enough.
void landed(Mover& m, const Source s, const glm::vec3& at, const float fall, const float weight, const double now)
{
    if (!sourceOn(Kind::Crush, s) || fall < vr_grass_sound_crush_speed.value || now - m.lastCrush < crushEvery)
    {
        return;
    }
    const float density = grass::densityAt(at, s == Source::Other ? restReach : feetReach);
    if (density <= 0.f)
    {
        return;
    }
    m.lastCrush = now;
    emit(Kind::Crush, s, at, density, fall, crushVolume(fall, weight, density));
}

// Every local player (seat 0 and splitscreen seats): feet rustles on the ground, landing crushes, lying down.
void playerFrame(const float dt, const double now)
{
    for (int s = 0; s < seat::maxSeats; ++s)
    {
        Mover& m = st.players[s];
        if (s > 0 && !seat::plays(s))
        {
            m.has       = false;
            st.lying[s] = false;
            continue;
        }
        const clientseat_t* cs = s == 0 ? cl_seat : seat::netIfMade(s);
        if (!cs || cs->cstatic.signon != SIGNONS)
        {
            m.has       = false;
            st.lying[s] = false;
            continue;
        }
        const client_state_t& c = cs->cstate;
        const entity_t* ent = s == 0 ? (c.viewentity > 0 && c.viewentity < c.num_entities ? &cl_entities[c.viewentity] : nullptr)
                                     : (c.viewentity > 0 && c.viewentity < c.num_entities && cs->entities
                                            ? &cs->entities[c.viewentity]
                                            : nullptr);
        if (!ent)
        {
            continue;
        }
        const glm::vec3 feet{ent->origin[0], ent->origin[1], ent->origin[2] - playerFeet};
        if (!m.has || glm::length(feet - m.last) > jumpCut)
        {
            m      = Mover{};
            m.has  = true;
            m.last = feet;
            continue;
        }
        // (your move in the frame, the stick's and the room's: walking in the room through grass rustles too)
        const float speed = glm::length(glm::vec2{feet - m.last}) / dt;
        m.last            = feet;
        const bool ground = c.onground != 0;
        if (ground && !m.onGround)
        {
            landed(m, Source::Player, feet, -m.vz, 1.f, now);
        }
        m.onGround = ground;
        m.vz       = c.velocity[2];
        if (ground)
        {
            moved(m, Source::Player, feet, speed, dt, feetReach, 1.f, now);
        }
        // Lying down on the grass (your eyes this low over your feet): one crush, again only after you rise.
        const seatview_t* sv    = s > 0 ? V_SeatViewOf(s) : nullptr;
        const float       eyeZ  = s == 0 ? r_refdef.vieworg[2]
                                         : (sv && sv->drawnframes > 0 ? sv->drawnorg[2] : ent->origin[2] + 22.f);
        const float       eyeUp = eyeZ - feet.z;
        const float       lie   = vr_grass_sound_lie_height.value;
        if (st.lying[s] && eyeUp > lie + lieRise)
        {
            st.lying[s] = false;
        }
        else if (!st.lying[s] && ground && eyeUp < lie && vr_grass_body.value > 0.f)
        {
            st.lying[s] = true;
            landed(m, Source::Player, feet, vr_grass_sound_crush_speed.value * 2.f, 1.f, now);
        }
    }
}

// The client's entities on the grass: monsters, other players, props, gibs and bodies (their networked moves).
void othersFrame(const float dt, const double now)
{
    if (st.ents.size() < static_cast<za::SizeT>(cl.num_entities))
    {
        st.ents.resize(static_cast<za::SizeT>(cl.num_entities));
    }
    const float msgDt = za::max(static_cast<float>(cl.mtime[0] - cl.mtime[1]), 0.01f);
    // (the entities themselves, not the drawn list: that one holds the view's own models too, and is the last frame's
    // while the view is set up)
    for (const int num : entlists::here(ENTLIST_MODEL))
    {
        const entity_t* e = &cl_entities[num];
        if (num == cl.viewentity || seat::localSeatOf(num) >= 0 || !e->model || e->msgtime != cl.mtime[0] ||
            e->model->type != mod_alias)
        {
            continue; // (gone, local player already handled in playerFrame, not updated, a door, a lift, a sprite)
        }
        Mover&          m = st.ents[static_cast<za::SizeT>(num)];
        const glm::vec3 o{e->origin[0], e->origin[1], e->origin[2]};
        const glm::vec3 v = (glm::vec3{e->msg_origins[0][0], e->msg_origins[0][1], e->msg_origins[0][2]} -
                             glm::vec3{e->msg_origins[1][0], e->msg_origins[1][1], e->msg_origins[1][2]}) /
                            msgDt;
        if (!m.has || glm::length(o - m.last) > jumpCut || glm::length(v) > fastest)
        {
            m         = Mover{};
            m.has     = true;
            m.last    = o;
            m.msgTime = e->msgtime;
            continue;
        }
        m.last = o;
        const float halfW = za::max(e->model->maxs[0] - e->model->mins[0], e->model->maxs[1] - e->model->mins[1]) * 0.5f;
        const float     size = za::clamp(halfW / 16.f, 0.5f, 2.5f);
        const glm::vec3 bottom{o.x, o.y, o.z + za::min(e->model->mins[2], 0.f)};
        st.who = e->model->name;
        moved(m, Source::Other, bottom, glm::length(glm::vec2{v}), dt, feetReach + 8.f, za::max(size, 0.7f), now);
        if (e->msgtime != m.msgTime)
        {
            // (a new networked move: a fall stopped on the grass)
            if (m.vz < -vr_grass_sound_crush_speed.value && v.z > m.vz * crushStopped)
            {
                landed(m, Source::Other, bottom, -m.vz, size, now);
            }
            m.vz      = v.z;
            m.msgTime = e->msgtime;
        }
        st.who = nullptr;
    }
}

// ---- vr_grass_sound_test [map] -----------------------------------------------------------------------------------------
// On a grassy map (e1m3), from its widest grassy floor and the player's start (a bare floor): the decisions on their own
// (walk, run, standing, a hand sweeping low and high, a grunt walking, a ragdoll falling, a crate dropped, a slow fall, the
// bare floor, Grass Off), then you walking on the grass for a second (+forward) and standing on it (silent). Ends on
// "vr_grass_sound_test: N passed, M failed".

enum class TestStep : int
{
    Off,
    Load,  // the map: waiting for it and its grass
    Place, // set on the grass: waiting to stand there
    Walk,  // +forward: counted frames
    Stand, // -forward: settling, then counted frames standing
    Watch, // a grunt and a crate spawned by you: counted frames
};

constexpr int testWalkFrames  = 72;
constexpr int testSettle      = 36;
constexpr int testStandFrames = 72;
constexpr int testWatchFrames = 288;
constexpr int testGiveUp      = 3000;

struct GrassSoundTest
{
    TestStep       step{TestStep::Off};
    za::String     map;
    int            frames{0};
    testkit::Tally tally;
    glm::vec3      spot{0.f};
    glm::vec3      bare{0.f};
    Counts         before;
};

// seat-shared: the test's state.
GrassSoundTest test;

void check(const bool ok, const char* what)
{
    test.tally.check(ok);
    Con_Printf("vr_grass_sound_test: %s %s\n", ok ? "PASS" : "FAIL", what);
}

void finish()
{
    Cbuf_AddText("-forward\n");
    test.tally.verdict("vr_grass_sound_test");
    test.step = TestStep::Off;
}

// `frames` frames of a thing moving at `speed` (its own Mover, the test's clock): the rustles it made.
[[nodiscard]] int simulate(
    const Source     s,
    const glm::vec3& at,
    const float      speed,
    const int        frames,
    const float      reach,
    const float      size,
    float*           loudest,
    const bool       uneven = false)
{
    constexpr float dt = 1.f / 72.f;
    Mover           m;
    const int       before                    = st.counts.n[0][static_cast<int>(s)];
    const float     was                       = st.counts.loudest[0][static_cast<int>(s)];
    st.counts.loudest[0][static_cast<int>(s)] = 0.f;
    for (int f = 0; f < frames; ++f)
    {
        // (`uneven`: the same move read 0.2 of its speed one frame in three and 1.4 the others, as a real-time
        // frame reads it)
        moved(m, s, at, uneven ? speed * (f % 3 == 0 ? 0.2f : 1.4f) : speed, dt, reach, size, static_cast<double>(f) * dt);
    }
    if (loudest)
    {
        *loudest = st.counts.loudest[0][static_cast<int>(s)];
    }
    st.counts.loudest[0][static_cast<int>(s)] = za::max(was, st.counts.loudest[0][static_cast<int>(s)]);
    return st.counts.n[0][static_cast<int>(s)] - before;
}

// A fall at `fall` units/s of `weight` onto `at`: whether it crushed.
[[nodiscard]] bool simulateFall(const glm::vec3& at, const float fall, const float weight, float* vol)
{
    Mover     m;
    const int before                                      = st.counts.n[1][static_cast<int>(Source::Other)];
    st.counts.loudest[1][static_cast<int>(Source::Other)] = 0.f;
    landed(m, Source::Other, at, fall, weight, 10.0);
    if (vol)
    {
        *vol = st.counts.loudest[1][static_cast<int>(Source::Other)];
    }
    return st.counts.n[1][static_cast<int>(Source::Other)] > before;
}

// Your step's volume at `speed` (vr_playersteps.cpp's walk to run, straight between).
[[nodiscard]] float stepVolume(const float speed)
{
    const float t = ramp(speed, vr_footstep_player_walk_speed.value, vr_footstep_player_run_speed.value);
    return (vr_footstep_player_walk_vol.value + (vr_footstep_player_run_vol.value - vr_footstep_player_walk_vol.value) * t) *
           vr_footstep_player_volume.value;
}

void testDecisions()
{
    const glm::vec3 g = test.spot + glm::vec3{0.f, 0.f, 1.f};
    const glm::vec3 b = test.bare + glm::vec3{0.f, 0.f, 1.f};
    const float     d = grass::densityAt(g, feetReach);
    check(d > 0.2f, va("grass under the grassy floor's middle (%.2f at %.0f %.0f %.0f)", d, g.x, g.y, g.z));
    check(grass::densityAt(b, feetReach) == 0.f, va("none on the start's bare floor (%.0f %.0f %.0f)", b.x, b.y, b.z));
    check(grass::densityAt(g + glm::vec3{0.f, 0.f, 60.f}, feetReach) == 0.f, "none 60 units over the grass");
    // (grassshade2: a floor laid over turf, vrfiringrange's walkways, is not grass; the hand's reach too)
    for (const float reach : {feetReach, feetReach + 8.f})
    {
        const grass::BareFloorSweep sw = grass::sweepBareFloors(reach);
        char                        first[96]{};
        if (sw.grassy)
        {
            q_snprintf(first,
                       sizeof(first),
                       " (first: %s at %.0f %.0f %.0f)",
                       sw.firstTex,
                       sw.firstAt.x,
                       sw.firstAt.y,
                       sw.firstAt.z);
        }
        check(sw.checked > 0 && sw.grassy == 0,
              va("bare floors silent (reach %.0f): %d spots checked, %d over turf in reach silenced, %d with grass%s",
                 reach,
                 sw.checked,
                 sw.overTurf,
                 sw.grassy,
                 first));
        // (the turf itself still rustles: only where a brush lies over it is it silenced)
        check(sw.turfChecked > 0 && sw.turfGrownSilenced * 20 <= sw.turfChecked,
              va("the turf's own spots still grassy (reach %.0f): %d of %d silenced by the cover check, %d of those with "
                 "blades grown",
                 reach,
                 sw.turfSilenced,
                 sw.turfChecked,
                 sw.turfGrownSilenced));
    }

    st.noCap       = true;
    float     walk = 0.f, run = 0.f, hand = 0.f;
    const int walked = simulate(Source::Player, g, 150.f, 72, feetReach, 1.f, &walk);
    check(walked >= 2 && walked <= 6, va("walking a second through grass (150 u/s): %d rustles", walked));
    const int ran = simulate(Source::Player, g, 320.f, 72, feetReach, 1.f, &run);
    check(ran > walked && ran <= 10, va("running a second (320 u/s): more rustles (%d)", ran));
    check(walk > 0.f && run > walk, va("running rustles louder than walking (%.3f, %.3f)", run, walk));
    check(walk <= stepVolume(150.f) && run <= stepVolume(320.f),
          va("not louder than your steps (walk %.3f of %.3f, run %.3f of %.3f)", walk, stepVolume(150.f), run, stepVolume(320.f)));
    check(simulate(Source::Player, g, 0.f, 144, feetReach, 1.f, nullptr) == 0, "standing still on grass: silent");
    check(simulate(Source::Player, g, 20.f, 144, feetReach, 1.f, nullptr) == 0, "shifting your weight (20 u/s): silent");
    check(simulate(Source::Player, b, 150.f, 72, feetReach, 1.f, nullptr) == 0, "walking on the bare floor: silent");

    const float top   = grass::burnmap::cutSpan();
    const int   swept = simulate(Source::Hand, g + glm::vec3{0.f, 0.f, 8.f}, 120.f, 36, top, 1.f, &hand);
    check(simulate(Source::Hand, g + glm::vec3{0.f, 0.f, 4.f}, 20.f, 3, top, 1.f, nullptr) == 1,
          "a brief slow brush through the blades rustles on contact");
    check(swept >= 1,
          va("a hand sweeping through the blades (8 over the floor, 120 u/s): %d rustles, vol %.3f", swept, hand));
    const glm::vec3 over = g + glm::vec3{0.f, 0.f, top + 20.f};
    if (grass::densityAt(over, top) > 0.f)
    {
        // (vrfiringrange: its widest flat turf face lies by a grassy slope that rises within the hand's reach there)
        Con_Printf("vr_grass_sound_test: (skipped) a hand over the tops: another turf face within reach of it here\n");
    }
    else
    {
        const int above = simulate(Source::Hand, over, 120.f, 36, top, 1.f, nullptr);
        check(above == 0, va("a hand sweeping over the blades' tops (%.0f over): silent (%d)", top + 20.f, above));
    }
    check(simulate(Source::Hand, g + glm::vec3{0.f, 0.f, 8.f}, 0.f, 72, top, 1.f, nullptr) == 0,
          "a hand resting in the blades: silent");
    // (grassflake) The same sweep read unevenly frame to frame, as real time reads it, sounds as the even one does.
    float     evenVol = 0.f, unevenVol = 0.f;
    const int even   = simulate(Source::Hand, g + glm::vec3{0.f, 0.f, 8.f}, 72.f, 72, top, 1.f, &evenVol);
    const int uneven = simulate(Source::Hand, g + glm::vec3{0.f, 0.f, 8.f}, 72.f, 72, top, 1.f, &unevenVol, true);
    check(even >= 2 && uneven >= even - 1 && uneven <= even + 1 && za::fabs(unevenVol - evenVol) < 0.25f * evenVol + 0.01f,
          va("a hand at 72 u/s read unevenly frame to frame (14 and 101 u/s): %d rustles, vol %.3f (read evenly: %d, %.3f)",
             uneven,
             unevenVol,
             even,
             evenVol));
    check(simulate(Source::Hand, g + glm::vec3{0.f, 0.f, 8.f}, vr_grass_sound_hand_speed.value * 0.75f, 144, top, 1.f, nullptr, true) ==
              0,
          "a hand under the configured minimum speed, read unevenly: silent");

    const int grunt = simulate(Source::Other, g, 100.f, 72, feetReach + 8.f, 1.f, nullptr);
    check(grunt >= 1, va("a grunt walking through grass (100 u/s): %d rustles", grunt));

    float body = 0.f, crate = 0.f, gib = 0.f;
    check(simulateFall(g, 350.f, 1.25f, &body), va("a ragdoll falling onto grass (350 u/s): a crush, vol %.3f", body));
    check(simulateFall(g, 300.f, 1.f, &crate), va("a crate dropped onto grass (300 u/s): a crush, vol %.3f", crate));
    check(simulateFall(g, 300.f, 0.3f, &gib) && gib < crate, va("a gib's crush softer than a crate's (%.3f)", gib));
    check(!simulateFall(g, 60.f, 1.f, nullptr), "a slow settle (60 u/s): no crush");
    check(!simulateFall(b, 350.f, 1.25f, nullptr), "a ragdoll falling on the bare floor: no crush");

    Cvar_SetValueQuick(&vr_grass_sound, 0.f);
    check(!on(), "Grass Sounds off: none");
    Cvar_SetValueQuick(&vr_grass_sound, 1.f);
    const float grass = vr_grass.value;
    Cvar_SetValueQuick(&vr_grass, 0.f);
    check(grass::densityAt(g, feetReach) == 0.f && simulate(Source::Player, g, 150.f, 72, feetReach, 1.f, nullptr) == 0,
          "grass Off: no grass under the floor, no rustle");
    Cvar_SetValueQuick(&vr_grass, grass);
    st.noCap = false;
}

void testFrame()
{
    if (test.step == TestStep::Off)
    {
        return;
    }
    if (++test.frames > testGiveUp)
    {
        check(false, "timed out");
        finish();
        return;
    }
    const bool ready = cls.signon == SIGNONS && cl.worldmodel && cl.viewentity > 0 && cl.viewentity < cl.num_entities;
    switch (test.step)
    {
        case TestStep::Load:
        {
            if (!ready || test.frames < 8 || !ZA_STRSTR(cl.worldmodel->name, va("/%s.bsp", test.map.cStr())) ||
                !grass::landSpot(test.spot))
            {
                return;
            }
            const entity_t& pe = cl_entities[cl.viewentity];
            test.bare          = glm::vec3{pe.origin[0], pe.origin[1], pe.origin[2] - playerFeet};
            testDecisions();
            Cbuf_AddText(va("setpos %.1f %.1f %.1f\n", test.spot.x, test.spot.y, test.spot.z + playerFeet + 1.f));
            test.step   = TestStep::Place;
            test.frames = 0;
            return;
        }
        case TestStep::Place:
        {
            const entity_t* pe = ready ? &cl_entities[cl.viewentity] : nullptr; // (gemrev low: checked first)
            if (!pe || glm::length(glm::vec2{pe->origin[0] - test.spot.x, pe->origin[1] - test.spot.y}) > 4.f ||
                !cl.onground || test.frames < 8)
            {
                return;
            }
            test.before = st.counts;
            Cbuf_AddText("+forward\n");
            test.step   = TestStep::Walk;
            test.frames = 0;
            return;
        }
        case TestStep::Walk:
        {
            if (test.frames < testWalkFrames)
            {
                return;
            }
            const int n = st.counts.n[0][0] - test.before.n[0][0];
            check(n >= 1, va("you walking on the grass a second: %d rustles (loudest %.3f)", n, st.counts.loudest[0][0]));
            Cbuf_AddText("-forward\n");
            test.step   = TestStep::Stand;
            test.frames = 0;
            return;
        }
        case TestStep::Stand:
        {
            if (test.frames == testSettle)
            {
                test.before = st.counts;
            }
            if (test.frames < testSettle + testStandFrames)
            {
                return;
            }
            const entity_t& pe = cl_entities[cl.viewentity];
            const glm::vec3 feet{pe.origin[0], pe.origin[1], pe.origin[2] - playerFeet};
            const int       n = st.counts.n[0][0] - test.before.n[0][0];
            check(n == 0,
                  va("you standing still (on grass %.2f, %.2f without the cover check, at %.0f %.0f %.0f): %d rustles",
                     grass::densityAt(feet, feetReach),
                     grass::densityAt(feet, feetReach, false),
                     feet.x,
                     feet.y,
                     feet.z,
                     n));
            // (then a grunt and a crate by you, for vr_grass_sound_debug's lines: what they do is theirs, not checked)
            Cbuf_AddText("god\nvr_physics_spawn monster_army 160\nvr_physics_spawn vr_crate 48 40\n");
            test.before = st.counts;
            test.step   = TestStep::Watch;
            test.frames = 0;
            return;
        }
        case TestStep::Watch:
        {
            if (test.frames < testWatchFrames)
            {
                return;
            }
            Con_Printf("vr_grass_sound_test: (seen, not checked) others in %d frames: %d rustles, %d crushes\n",
                       testWatchFrames,
                       st.counts.n[0][2] - test.before.n[0][2],
                       st.counts.n[1][2] - test.before.n[1][2]);
            finish();
            return;
        }
        default:
            return;
    }
}

void test_f()
{
    if (test.step != TestStep::Off)
    {
        Con_Printf("vr_grass_sound_test: already running\n");
        return;
    }
    test      = GrassSoundTest{};
    test.map  = za::String{Cmd_Argc() > 1 ? Cmd_Argv(1) : "e1m3"};
    test.step = TestStep::Load;
    Cvar_SetValueQuick(&vr_grass_sound, 1.f);
    if (vr_grass.value == 0.f)
    {
        Cvar_SetValueQuick(&vr_grass, 1.f);
    }
    Cbuf_AddText(va("map %s\n", Cmd_Quote(test.map.cStr())));
}

} // namespace

// Use the fastest point actually splatted, including a held object's far end.
// One sound at contact, then a stride between rustles. A second view of a
// player in this frame sees the same contact without advancing its stride.
void brush(int player, int hand, const glm::vec3& at, float speed, double now, float dt)
{
    const Source source = player ? Source::Hand : Source::Other;
    if (player < 0 || player > MAX_SCOREBOARD || hand < 0 || hand > 1 || dt <= 0.f || dt > 0.25f || !on())
    {
        return;
    }
    Mover& m = st.hands[player][hand];
    if (!m.has || now > m.msgTime)
    {
        moved(m, source, at, speed, dt, grass::burnmap::cutSpan(), 1.f, now, player == 0);
    }
}

void frame(const WorldStep&)
{
    testFrame();
    if (!on())
    {
        for (Mover& pm : st.players)
        {
            pm.has = false;
        }
        st.lastTime = -1.0;
        return;
    }
    const double now = cl.time;
    const float  dt  = static_cast<float>(now - st.lastTime);
    st.lastTime      = now;
    if (dt <= 0.f || dt > 0.25f)
    {
        return; // (paused, or the first frame)
    }
    playerFrame(dt, now);
    othersFrame(dt, now);
}

void leaves(const glm::vec3& at, const float speed, double& last, const double now)
{
    if (vr_grass_sound.value == 0.f || vr_grass_sound_volume.value <= 0.f || cls.state != ca_connected || !cl.worldmodel)
    {
        return;
    }
    if (now < last)
    {
        last = -1e9;
    }
    if (!sourceOn(Kind::Rustle, Source::Hand) || speed < za::max(vr_grass_sound_hand_speed.value, 1.f) ||
        now - last < za::max(static_cast<double>(vr_grass_sound_gap.value), 0.1) * 2.0)
    {
        return;
    }
    last = now;
    emit(Kind::Rustle, Source::Hand, at, 1.f, speed, handVolume(speed, 1.f));
}

void prepare()
{
    if (!sounds.loaded && vr_grass_sound.value != 0.f && (vr_grass.value != 0.f || treeboughs::any()))
    {
        load();
    }
}

int rustles(const bool hands)
{
    return st.counts.n[static_cast<int>(Kind::Rustle)][static_cast<int>(hands ? Source::Hand : Source::Player)];
}

void registerCommands()
{
    Cmd_AddCommand("vr_grass_sound_test", test_f);
}

} // namespace qvr::grasssound
