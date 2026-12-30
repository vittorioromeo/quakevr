// vr_thundersound.cpp -- the thunder (vr_thundersound.hpp).

#include "vr_thundersound.hpp"

#include "q_stdinc.h"
#include "q_types.h"
#include "q_defs.h"
#include "client.h"
#include "common.h"
#include "host.h"
#include "q_sound.h"

#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"

#include <glm/geometric.hpp>

#include "tunables/vr_tunables_misc_t.hpp"
#include "vr_client_scene.hpp"
#include "vr_geom.hpp"
#include "vr_lightning.hpp"
#include "vr_trace_client.hpp"
#include "vr_weather.hpp"
#include "vr_weathersound.hpp"

namespace qvr::thundersound
{
namespace
{

constexpr int         KINDS       = 3;
constexpr int         TAKES       = 4;
constexpr const char* kindNames[] = {"near", "mid", "far"};
constexpr int         CLAPS    = 8; // on their way at once (20 km off and one every 2.4 s: more than that are let go)
constexpr int         VOICES   = 6; // two claps of three sounds
constexpr int         ENTITY   = -4200; // the voices' own entity numbers, downwards (no entity's)
constexpr int         FAR_KIND = 2;

struct Clap
{
    double  due{0.0}; // cl.time
    float   km{0.f}, way{0.f};
    za::U32 seed{0};
    bool    waits{false};
};

// How loud a sound of a clap is closed in under a roof, and in the open.
struct Part
{
    float inside{1.f}, open{1.f};
};
constexpr Part BRIGHT{0.12f, 1.f}; // a near one's and a middling one's own take: sinks under a roof
constexpr Part UNDER{0.9f, 0.6f};  // the far rumble under those: what is left of them there
constexpr Part ALONE{0.8f, 1.f};   // a far one's own

// A sound of a clap.
struct Voice
{
    channel_t* ch{nullptr};
    sfx_t*     sfx{nullptr};
    float      volume{0.f};
    Part       part;
};

struct State
{
    sfx_t* sfx[KINDS][TAKES]{};
    sfx_t* ids{nullptr}; // id's own, the player's
    Clap   claps[CLAPS];
    Voice  voices[VOICES];
    int    voiceAt{0};
    int    takeWas[KINDS]{-1, -1, -1};
    float  open{1.f}; // how open it is round you, eased
    double lastLook{-1.0};
    bool   loaded{false};
    Now    now;
};
mem::ClientScene<State> scene{"thunder"}; // the listener's thunder
[[nodiscard]] State&    state()
{
    return scene.get();
}

[[nodiscard]] float chanceOf(const za::U32 seed, const za::U32 k)
{
    za::U32 h = (seed ^ (k * 0x9e3779b9u)) * 0x45d9f3bu;
    h         = (h ^ (h >> 15u)) * 0x2c1b3c6du;
    return static_cast<float>((h ^ (h >> 13u)) >> 8u) * (1.f / 16777216.f);
}

[[nodiscard]] float gainOf(const Voice& v)
{
    return v.part.inside + (v.part.open - v.part.inside) * state().open * state().open;
}

// Where it is heard from: out in the open the strike's side of you, under a roof the opening nearest that way.
[[nodiscard]] glm::vec3 placeOf(const weathersound::Open& open, const glm::vec3& head, const glm::vec3& way)
{
    const glm::vec3 out = head + way * 200.f + glm::vec3{0.f, 0.f, 70.f};
    if (open.under && worldtrace::seesSky(out, glm::vec3{0.f, 0.f, 1.f}))
    {
        return out;
    }
    float     best = 0.f;
    glm::vec3 at   = head + glm::vec3{0.f, 0.f, 64.f};
    for (const weathersound::Side& s : open.sides)
    {
        const float off   = glm::length(s.from - head);
        const float score = s.share * (1.1f + (off > 1.f ? glm::dot(s.from - head, way) / off : 0.f));
        if (score > best)
        {
            best = score;
            at   = s.from;
        }
    }
    return at;
}

void start(sfx_t* sfx, const glm::vec3& at, const float volume, const float pitch, const Part& part)
{
    if (!sfx || volume <= 0.f)
    {
        return;
    }
    const int i     = state().voiceAt;
    state().voiceAt = (i + 1) % VOICES;
    Voice& v        = state().voices[i];
    v               = Voice{nullptr, sfx, volume, part};
    vec3_t org;
    geom::store(at, org);
    S_StartSoundPitch(ENTITY - i, weathersound::CHANNEL, sfx, org, za::min(1.f, volume * gainOf(v)), 0.1f, pitch);
    v.ch = weathersound::playing(nullptr, sfx, ENTITY - i);
}

void clap(const Clap& c, const glm::vec3& head)
{
    const int       kind = kindOf(c.km);
    const int       take = nextTake(state().takeWas[kind], chanceOf(c.seed, 1u));
    const float     loud = za::clamp(vr_thunder_volume.value, 0.f, 1.f) * weather::now().thunder / (1.f + c.km * 0.12f);
    const glm::vec3 at   = placeOf(weathersound::look(head), head, glm::vec3{za::cos(c.way), za::sin(c.way), 0.f});
    const float     pitch = 0.93f + 0.14f * chanceOf(c.seed, 2u);
    state().takeWas[kind] = take;
    start(state().sfx[kind][take], at, loud, pitch, kind == FAR_KIND ? ALONE : BRIGHT);
    if (kind != FAR_KIND)
    {
        const int under           = nextTake(state().takeWas[FAR_KIND], chanceOf(c.seed, 3u));
        state().takeWas[FAR_KIND] = under;
        start(state().sfx[FAR_KIND][under], at, loud * 0.8f, pitch, UNDER);
        start(state().ids, at, loud * (kind == 0 ? 0.35f : 0.25f), pitch * 0.9f, BRIGHT);
    }
    ++state().now.claps;
    state().now.kind = kind;
    state().now.take = take;
}

void silence()
{
    if (state().now.voices > 0)
    {
        S_MixJoin();
        for (int i = 0; i < VOICES; ++i)
        {
            Voice& v = state().voices[i];
            if (channel_t* ch = weathersound::playing(v.ch, v.sfx, ENTITY - i))
            {
                ch->sfx = nullptr;
            }
            v.ch  = nullptr;
            v.sfx = nullptr;
        }
    }
    const int files = state().now.files, claps = state().now.claps;
    for (Clap& c : state().claps)
    {
        c.waits = false;
    }
    state().now       = Now{};
    state().now.files = files;
    state().now.claps = claps;
}

} // namespace

const Now& now()
{
    return state().now;
}

int kindOf(const float km)
{
    return km < NEAR_KM ? 0 : km < FAR_KM ? 1 : 2;
}

int nextTake(const int was, const float chance)
{
    if (was < 0)
    {
        return za::min(TAKES - 1, static_cast<int>(chance * static_cast<float>(TAKES)));
    }
    return (was + 1 + za::min(TAKES - 2, static_cast<int>(chance * static_cast<float>(TAKES - 1)))) % TAKES;
}

void prepare()
{
    // (the load stopped every sound: nothing of ours plays)
    state() = State{};
    if (!lightning::stormy())
    {
        return;
    }
    state().loaded = true;
    for (int k = 0; k < KINDS; ++k)
    {
        for (int i = 0; i < TAKES; ++i)
        {
            char name[32];
            q_snprintf(name, sizeof(name), "thunder_%s%d", kindNames[k], i + 1);
            state().sfx[k][i] = weathersound::load(name);
            state().now.files += state().sfx[k][i] ? 1 : 0;
        }
    }
    state().ids = COM_FileExists("sound/ambience/thunder1.wav", nullptr) ? S_PrecacheSound("ambience/thunder1.wav") : nullptr;
}

void after(const lightning::Strike& s)
{
    for (Clap& c : state().claps)
    {
        if (!c.waits)
        {
            c = Clap{s.at + static_cast<double>(s.km / lightning::SOUND_KM_S), s.km, s.way, s.seed, true};
            return;
        }
    }
}

void frame(const glm::vec3& head, bool signedOn)
{
    if (!lightning::stormy() || !signedOn)
    {
        if (state().loaded)
        {
            silence();
        }
        return;
    }
    if (!state().loaded)
    {
        prepare(); // (the storm came after the load: the studio)
    }
    int        waiting = 0;
    const bool looks   = realtime < state().lastLook || realtime - state().lastLook >= weathersound::STEP;
    bool       due     = false;
    for (Clap& c : state().claps)
    {
        c.waits = c.waits && c.due - lightning::time() < 120.0; // (another game's clock)
        due     = due || (c.waits && lightning::time() >= c.due);
        waiting += c.waits ? 1 : 0;
    }
    state().now.waiting = waiting;
    if ((!looks && !due) || (waiting == 0 && state().now.voices == 0))
    {
        return;
    }
    const weathersound::Open& open = weathersound::look(head);
    const float               want = open.under ? 1.f : za::min(1.f, open.all);
    const float dt = state().lastLook < 0.0 ? 1.f : za::clamp(static_cast<float>(realtime - state().lastLook), 0.f, 1.f);
    state().open = state().now.voices == 0 ? want : state().open + za::clamp(want - state().open, -dt * 1.5f, dt * 1.5f);
    state().lastLook = realtime;
    S_MixJoin(); // (the channels read on the main thread: the pool's mix done first)
    for (Clap& c : state().claps)
    {
        if (c.waits && lightning::time() >= c.due)
        {
            c.waits = false;
            if (lightning::time() - c.due < 1.0)
            {
                clap(c, head);
            }
        }
    }
    state().now.open   = state().open;
    state().now.voices = 0;
    for (int i = 0; i < VOICES; ++i)
    {
        Voice& v = state().voices[i];
        v.ch     = weathersound::playing(v.ch, v.sfx, ENTITY - i);
        if (v.ch)
        {
            v.ch->master_vol = static_cast<int>(za::min(1.f, v.volume * gainOf(v)) * 255.f);
            ++state().now.voices;
        }
    }
}

} // namespace qvr::thundersound
