// vr_windsound.cpp -- the map's wind heard (vr_windsound.hpp).

#include "vr_windsound.hpp"

#include "q_stdinc.h"
#include "q_types.h"
#include "q_defs.h"
#include "client.h"
#include "common.h"
#include "host.h"
#include "q_sound.h"
#include "glquake.h"

#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sqrt.hpp"

#include <glm/geometric.hpp>
#include <glm/vec3.hpp>

#include "tunables/vr_tunables_misc_w.hpp"
#include "vr_client_scene.hpp"
#include "vr_geom.hpp"
#include "vr_weather.hpp"
#include "vr_weathersound.hpp"
#include "vr_wind.hpp"

namespace qvr::windsound
{
namespace
{

enum Sound : int
{
    Bed,
    Blowing,
    SoundCount,
};
constexpr const char* soundFiles[SoundCount] = {"wind_bed", "wind_gust"};
constexpr int         HALVES                 = 2; // round you, each two of the four sides
constexpr int         VOICES                 = SoundCount * HALVES;
constexpr int         ENTITY                 = -4100; // the voices' own entity numbers, downwards (no entity's)
constexpr float       HALF_PITCH[HALVES]     = {0.96f, 1.05f}; // (one recording twice over: never in step)

struct State
{
    sfx_t*              sfx[SoundCount]{};
    weathersound::Voice voices[VOICES]{};
    double              lastLook{-1.0};
    bool                loaded{false}, playing{false};
    Now                 now;
};
mem::ClientScene<State> scene{"wind's sound"}; // the listener's wind
[[nodiscard]] State&    state()
{
    return scene.get();
}

void silence()
{
    if (state().playing)
    {
        S_MixJoin();
        for (int i = 0; i < VOICES; ++i)
        {
            weathersound::stop(state().voices[i], ENTITY - i);
        }
        state().playing = false;
    }
    state().now.voices = 0;
    state().now.bed = state().now.gust = state().now.open = 0.f;
}

} // namespace

const Now& now()
{
    return state().now;
}

void prepare()
{
    // (the load stopped every sound: nothing of ours plays)
    state() = State{};
    if (!weather::windHeard())
    {
        return;
    }
    state().loaded = true;
    for (int i = 0; i < SoundCount; ++i)
    {
        state().sfx[i] = weathersound::load(soundFiles[i]);
        state().now.files += state().sfx[i] ? 1 : 0;
    }
}

void frame()
{
    if (!weather::windHeard() || cls.signon != SIGNONS)
    {
        silence();
        return;
    }
    if (!state().loaded)
    {
        prepare(); // (the wind came after the load: the studio)
    }
    if (state().now.files == 0 || (realtime >= state().lastLook && realtime - state().lastLook < weathersound::STEP))
    {
        return;
    }
    const float dt = state().lastLook < 0.0 ? 0.f : za::clamp(static_cast<float>(realtime - state().lastLook), 0.f, 0.25f);
    state().lastLook = realtime;

    const glm::vec3           head = geom::vec(r_refdef.vieworg);
    const weathersound::Open& open = weathersound::look(head);
    const weather::Weather&   w    = weather::now();
    const float               blow = za::min(1.f, glm::length(gusts::at(glm::vec2{head})));
    // (a little wind is heard, twice as much not twice as loud; a gust's loudness grows with the air's speed)
    const float bed      = w.wind > 0.f ? za::min(1.f, 0.3f * za::sqrt(w.wind)) : w.gust > 0.f ? 0.15f : 0.f;
    const float gusting  = blow * za::sqrt(blow);
    const float volume   = za::clamp(vr_wind_volume.value * w.windSound, 0.f, 1.f);
    const float wants[2] = {bed, gusting};
    S_MixJoin(); // (the channels read on the main thread: the pool's mix done first)
    state().now.voices = 0;
    state().now.open   = open.all;
    state().now.bed    = bed * open.all;
    state().now.gust   = gusting * open.all;
    for (int h = 0; h < HALVES; ++h)
    {
        const weathersound::Side &a = open.sides[h * 2], &b = open.sides[h * 2 + 1];
        const float               both  = a.share + b.share;
        const float               share = open.under ? za::max(0.6f, both * 0.5f) : both * 0.5f;
        glm::vec3                 from  = both > 0.f ? (a.from * a.share + b.from * b.share) / both : head;
        if (glm::length(from - head) < 48.f)
        {
            // (in the open the two halves are beside you, not in your head)
            from = head + glm::vec3{h == 0 ? 48.f : -48.f, h == 0 ? 48.f : -48.f, 16.f};
        }
        for (int s = 0; s < SoundCount; ++s)
        {
            const int            i = s * HALVES + h;
            weathersound::Voice& v = state().voices[i];
            v.sfx                  = state().sfx[s];
            v.pitch                = HALF_PITCH[h];
            v.want                 = wants[s] * share;
            v.at                   = v.level > weathersound::EAR_LEVEL ? v.at + (from - v.at) * 0.35f : from;
            state().now.voices += weathersound::drive(v, ENTITY - i, volume, dt) ? 1 : 0;
        }
    }
    state().playing = state().playing || state().now.voices > 0;
}

} // namespace qvr::windsound
