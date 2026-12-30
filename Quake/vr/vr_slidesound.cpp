// vr_slidesound.cpp -- flat-screen play's slide sound (vr_slidesound.hpp; archive/ROUND24.md, "Lying body: slide and prone").

#include "vr_slidesound.hpp"
#include "q_types.h"

#include "tunables/vr_tunables_flat.hpp"
#include "q_limits.h"
#include "bspfile.h"
#include "q_sound.h"
#include "client.h"
#include "vr_clientstamp.hpp"
#include "vr_flatmove.hpp"
#include "vr_audio_loops.hpp"
#include "vr_geom.hpp"
#include "vr_client_scene.hpp"
#include "vr_mpavatar.hpp"
#include "vr_random.hpp"
#include "vr_seat.hpp"
#include "vr_slide.hpp"

#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Random/FastNonCryptoRng.hpp"

#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/geometric.hpp>

namespace qvr::slidesound
{

namespace
{

constexpr const char* startName = "vr/slide_start.wav";
constexpr const char* loopName  = "vr/slide_loop.wav";
constexpr const char* crawlNames[4] =
    {"vr/phys/scrape_soft1.wav", "vr/phys/scrape_soft2.wav", "vr/phys/scrape_soft3.wav", "vr/phys/scrape_soft4.wav"};
constexpr float fullSpeed   = 480.f; // units/s: the scrape at its loudest and highest
constexpr float fadeIn      = 0.08f; // seconds the scrape takes to come up
constexpr float fadeOut     = 0.18f; // ... and to die away once the slide ends
constexpr float pitchLow    = 0.8f;  // the scrape's rate slow .. fast
constexpr float pitchHigh   = 1.12f;
constexpr int   loopChannel = 7; // the player's own channel for it (one sound at a time on it: it replaces)

// One player's scrape: yours (on your view entity), or another player's (syncfix5: on his entity, from his copy's
// slide, the server's word in his avatar; heard where he is).
struct Voice
{
    audio::LoopHandle ch;
    bool              wasSliding{false};
    float             level{0.f}; // the scrape's volume now (0..1, before vr_flat_slide_sound)
};

// The other players' (syncfix5): their voices, where each was last frame and his speed along the floor from it.
struct Other
{
    Voice       v;
    glm::vec3   lastAt{0.f};
    double      lastTime{-1.0};
    float       speed{0.f};
    ClientStamp lastScuff;
    float       scuffInterval{};
    int         lastCrawl{-1};
};

struct SlidesoundState
{
    sfx_t*               start{nullptr};
    sfx_t*               loop{nullptr};
    sfx_t*               crawl[4]{};
    Voice                own;
    double               lastTime{-1.0};
    int                  starts{0};      // slides started (the tests)
    float                peakLevel{0.f}; // the loudest this slide (the tests)
    Other                others[MAX_SCOREBOARD + 1];
    za::FastNonCryptoRng crawlRng{0x511de0a1ull};
};
mem::ClientScene<SlidesoundState> voices{"slidesound"};

void stopLoop(Voice& v, int ent)
{
    v.ch.stop(voices.get().loop, ent, loopChannel);
}

// Voice `v` of entity `ent` (at `org`, going `speed` along the floor) this frame: the scuff as a slide starts, the scrape
// following the speed while it lasts, dying away after. `on` false: none (the scrape stops). True: a slide started.
bool drive(Voice& v, int ent, bool on, bool sliding, float speed, const glm::vec3& org, float volume, float dt)
{
    auto&      st      = voices.get();
    const bool started = sliding && !v.wasSliding;
    if (started && st.start && volume > 0.f)
    {
        vec3_t o{org.x, org.y, org.z};
        S_StartSound(ent, 0, st.start, o, volume, 1.f);
    }
    v.wasSliding = sliding;
    // The scrape follows the speed along the floor: louder and higher the faster, fading as it slows; gone once it ends.
    const float want = sliding ? za::clamp(speed / fullSpeed, 0.f, 1.f) : 0.f;
    const float rate = want > v.level ? 1.f / fadeIn : 1.f / fadeOut;
    v.level += za::clamp(want - v.level, -rate * dt, rate * dt);
    if (!on || !st.loop || volume <= 0.f || v.level < 0.01f || ent <= 0)
    {
        stopLoop(v, ent);
        if (!on)
        {
            v.level      = 0.f;
            v.wasSliding = false;
        }
        return started;
    }
    const float pitch = pitchLow + (pitchHigh - pitchLow) * v.level;
    const float o[3]  = {org.x, org.y, org.z};
    S_MixJoin();
    (void)v.ch.drive(st.loop, ent, loopChannel, volume * v.level, 1.f, pitch, o);
    return started;
}

// The other players' slides and prone crawls (syncfix5): his copy's (the server's slide/lying in his avatar), heard
// from him as he hears his own; not seat 0's own entity (yours above); local splitscreen seats remain audible even if
// occluded from seat 0's view.
void othersFrame(float volume, const clientseat_t& net)
{
    const auto& client = net.cstate;
    auto&       st     = voices.get();
    for (int p = 1; p <= MAX_SCOREBOARD; p++)
    {
        Other&                  o = st.others[p];
        const mpavatar::Avatar* a = p != client.viewentity && p <= client.maxclients && net.cstatic.signon == SIGNONS
                                        ? mpavatar::of(p)
                                        : nullptr;
        const int               localSeat = a ? seat::localSeatOf(p) : -1;
        const bool              audible   = a && (mpavatar::drawnNow(p) || (localSeat > 0 && seat::plays(localSeat)));
        if (!audible)
        {
            // The avatar can vanish while its slide is still fading out. A new player in
            // this slot should inherit neither the loop nor the previous player's velocity.
            if (o.lastTime >= 0.0)
            {
                stopLoop(o.v, p);
                o = Other{};
            }
            continue;
        }
        const glm::vec3 at = net.entities && p > 0 && p < client.num_entities ? geom::vec(net.entities[p].origin) : o.lastAt;
        const float dt = o.lastTime >= 0.0 ? za::clamp(static_cast<float>(client.time - o.lastTime), 0.f, 0.1f) : 0.f;
        if (dt > 0.f)
        {
            const float now = glm::length(glm::vec2{at.x - o.lastAt.x, at.y - o.lastAt.y}) / dt;
            o.speed += (za::min(now, 2.f * fullSpeed) - o.speed) *
                       za::min(1.f, dt * 12.f); // (his place steps at the snapshots: eased)
        }
        o.lastAt   = at;
        o.lastTime = client.time;
        (void)drive(o.v, p, true, a->sliding, o.speed, at, volume, dt);
        const bool lying = (a->moves & mpavatar::avatarLying) != 0;
        if (lying && !a->sliding && o.speed > 20.f && volume > 0.f && !o.lastScuff.within(o.scuffInterval))
        {
            const int idx = vrand::pickNonRepeating(st.crawlRng, 4, o.lastCrawl);
            if (sfx_t* sfx = st.crawl[idx])
            {
                vec3_t      org{at.x, at.y, at.z};
                const float crawlVol = volume * za::clamp(o.speed / 120.f, 0.15f, 0.45f);
                const float pitch    = 0.92f + st.crawlRng.getF(0.f, 0.16f);
                S_StartSoundPitch(p, 0, sfx, org, crawlVol, 1.5f, pitch);
            }
            o.lastScuff.mark();
            o.scuffInterval = za::clamp(80.f / o.speed, 0.35f, 0.9f);
        }
    }
}

} // namespace

void prepare()
{
    auto& st = voices.get();
    st.start = S_PrecacheSound(startName);
    st.loop  = S_PrecacheSound(loopName);
    for (int i = 0; i < 4; ++i)
    {
        st.crawl[i] = S_PrecacheSound(crawlNames[i]);
    }
}

void frame(bool on)
{
    auto& st = voices.get();
    // The primary player drives the one mix. Additional local players use their avatar below.
    const auto& net    = *CL_SeatNetOf(0);
    const auto& client = net.cstate;
    const float dt     = st.lastTime >= 0.0 ? za::clamp(static_cast<float>(client.time - st.lastTime), 0.f, 0.1f) : 0.f;
    st.lastTime        = client.time;
    const float     volume  = za::clamp(vr_flat_slide_sound.value, 0.f, 1.f);
    const bool      sliding = on && (flatmove::sliding() || slide::headsetSliding()) && client.viewentity > 0 &&
                              net.cstatic.signon == SIGNONS;
    const float     speed   = glm::length(glm::vec2{client.velocity[0], client.velocity[1]});
    const glm::vec3 org     = net.entities && client.viewentity > 0 && client.viewentity < client.num_entities
                                  ? geom::vec(net.entities[client.viewentity].origin)
                                  : glm::vec3{0.f};
    if (sliding && !st.own.wasSliding)
    {
        st.starts++;
        st.peakLevel = 0.f;
    }
    (void)drive(st.own, client.viewentity, on, sliding, speed, org, volume, dt);
    st.peakLevel = za::max(st.peakLevel, st.own.level);
    othersFrame(volume, net);
}

float level()
{
    return voices.get().own.level;
}

int starts()
{
    return voices.get().starts;
}

float peakLevel()
{
    return voices.get().peakLevel;
}

} // namespace qvr::slidesound
