// vr_weathersound.cpp -- what the weather's sounds share (vr_weathersound.hpp).

#include "vr_weathersound.hpp"

#include "q_stdinc.h"
#include "q_types.h"
#include "q_defs.h"
#include "bspfile.h"
#include "client.h"
#include "common.h"
#include "host.h"
#include "q_sound.h"

#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"

#include "tunables/vr_tunables_rain.hpp"
#include "vr_client_scene.hpp"
#include "vr_geom.hpp"
#include "vr_rainmap.hpp"
#include "vr_trace_client.hpp"

namespace qvr::weathersound
{
namespace
{

constexpr int   CHANNEL  = 7;     // (a loop's: a new one on it takes the old one's place)
constexpr float FADE     = 0.45f; // seconds a voice takes from nothing to full
constexpr int   PLACES   = 12;    // looked at on a side
constexpr int   PER_LOOK = 10;    // traces a look, without the rain's map
constexpr float SKY_UP   = 8192.f;

struct State
{
    Open   open;
    double at{-1.0};
    bool   seen[SIDES * PLACES]{}; // by the traces: what each place was last time
    bool   seenHead{false};
    int    next{0};
};
mem::ClientScene<State> scene{"weather sounds"}; // how open it is round the listener's head
[[nodiscard]] State&    state()
{
    return scene.get();
}

// Whether the sky is straight over `p`.
[[nodiscard]] bool skyOver(const glm::vec3& p)
{
    if (worldtrace::clientSolid(p))
    {
        return false;
    }
    const trace_t tr = worldtrace::clientLine(p, p + glm::vec3{0.f, 0.f, SKY_UP});
    return tr.fraction < 1.f && worldtrace::clientContents(geom::vec(tr.endpos) + glm::vec3{0.f, 0.f, 2.f}) == CONTENTS_SKY;
}

[[nodiscard]] channel_t* playing(const Voice& v, const int entity)
{
    channel_t* ch = v.ch;
    return ch && v.sfx && ch->sfx == v.sfx && ch->entnum == entity && ch->entchannel == CHANNEL ? ch : nullptr;
}

} // namespace

void forget()
{
    state() = State{};
}

const Open& look(const glm::vec3& head)
{
    if (state().at >= 0.0 && realtime >= state().at && realtime - state().at < STEP * 0.5)
    {
        return state().open;
    }
    const bool  first  = state().at < 0.0;
    const bool  mapped = rainmap::ready();
    const float radius = za::clamp(vr_rain_open_radius.value, 64.f, 2048.f);
    const auto  place  = [&](const int s, const int k, float& w)
    {
        const float a = (static_cast<float>(s) + (static_cast<float>(k % 3) - 1.f) * 0.3f) * 1.5707963f;
        const float r = radius * (0.12f + 0.25f * static_cast<float>(k / 3));
        w             = 1.f / (1.f + r * (3.f / radius));
        return head + glm::vec3{za::cos(a) * r, za::sin(a) * r, 0.f};
    };
    if (!mapped)
    {
        const int n = first ? SIDES * PLACES : PER_LOOK;
        for (int i = 0; i < n; ++i)
        {
            const int at     = state().next;
            state().next     = (state().next + 1) % (SIDES * PLACES);
            float w          = 0.f;
            state().seen[at] = skyOver(place(at / PLACES, at % PLACES, w));
        }
        state().seenHead = skyOver(head);
    }
    state().at         = realtime;
    state().open       = Open{};
    state().open.under = mapped ? rainmap::rainsAt(head) : state().seenHead;
    for (int s = 0; s < SIDES; ++s)
    {
        float     got = 0.f, all = 0.f;
        glm::vec3 from{0.f};
        for (int k = 0; k < PLACES; ++k)
        {
            float           w = 0.f;
            const glm::vec3 p = place(s, k, w);
            all += w;
            bool& sky = state().seen[s * PLACES + k]; // (kept for when the rain's map goes)
            sky       = mapped ? rainmap::rainsAt(p) : sky;
            if (sky)
            {
                got += w;
                from += p * w;
            }
        }
        Side& side = state().open.sides[s];
        side.share = za::min(1.f, got / all * 1.15f);
        side.from  = got > 0.f ? from / got : head;
        state().open.all += side.share * (1.f / static_cast<float>(SIDES));
    }
    return state().open;
}

bool drive(Voice& v, const int entity, const float volume, const float dt)
{
    if (v.nextSfx && v.level <= EAR_LEVEL)
    {
        if (channel_t* ch = playing(v, entity))
        {
            ch->sfx = nullptr;
        }
        v.ch      = nullptr;
        v.sfx     = v.nextSfx;
        v.at      = v.nextAt;
        v.nextSfx = nullptr;
    }
    const float want = v.nextSfx ? 0.f : v.want;
    v.level += za::clamp(want - v.level, -dt / FADE, dt / FADE);
    channel_t* ch = playing(v, entity);
    if (!v.sfx || v.level * volume <= EAR_LEVEL)
    {
        if (ch)
        {
            ch->sfx = nullptr;
        }
        v.ch = nullptr;
        return false;
    }
    if (!ch)
    {
        vec3_t org;
        geom::store(v.at, org);
        S_StartSoundPitch(entity, CHANNEL, v.sfx, org, volume * v.level, 0.6f, v.pitch);
        v.ch = nullptr;
        for (int c = NUM_AMBIENTS; c < NUM_AMBIENTS + MAX_DYNAMIC_CHANNELS; ++c)
        {
            channel_t& o = snd_channels[c];
            if (o.sfx == v.sfx && o.entnum == entity && o.entchannel == CHANNEL)
            {
                v.ch = &o;
                break;
            }
        }
        return true;
    }
    ch->master_vol = static_cast<int>(za::min(1.f, volume * v.level) * 255.f);
    geom::store(v.at, ch->origin);
    return true;
}

void stop(Voice& v, const int entity)
{
    if (channel_t* ch = playing(v, entity))
    {
        ch->sfx = nullptr;
    }
    v = Voice{};
}

sfx_t* load(const char* name)
{
    char path[64];
    q_snprintf(path, sizeof(path), "sound/vr/weather/%s.wav", name);
    return COM_FileExists(path, nullptr) ? S_PrecacheSound(path + 6) : nullptr;
}

} // namespace qvr::weathersound
