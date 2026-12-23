// vr_ownvolume.cpp -- see vr_ownvolume_wire.hpp: the player's own volumes on the server's marked sounds. Split screen:
// one mixer, so the game's settings (seat 1's), as for every other volume. vr_ownvolume_test: the loudness against what
// the server sent before (it applied the setting itself), at each step of the sliders.

#include "vr_ownvolume.hpp"
#include "vr_ownvolume_wire.hpp"
#include "q_types.h"
#include "cmd.h"
#include "cvar_type.h"
#include "q_sound.h"
#include "strl_fn.h"
#include "common.h"
#include "vr_api_content.h"
#include "vr_seat.hpp"
#include "vr_testkit.hpp"
#include "cvars/vr_cvars_arena.hpp"
#include "cvars/vr_cvars_burn.hpp"
#include "cvars/vr_cvars_misc_b.hpp"
#include "cvars/vr_cvars_misc_c.hpp"
#include "cvars/vr_cvars_misc_h.hpp"
#include "cvars/vr_cvars_player.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"

namespace qvr::ownvolume
{
namespace
{

struct Own
{
    const char*   sound;
    const cvar_t* setting;
    float         sent;
};

constexpr const char* sting = "vr/disarm_sting.wav"; // (to him alone, a playvol: vr_playerdisarm.cpp)

// (Quake's own sounds among them are others' too: only the marked ones are these.)
constexpr Own owns[] = {
    {"vr/headshot.wav", &vr_headshot_sound, headshotSent},
    {"vr/counter_open.wav", &vr_counter_sound, counterSent},
    {"vr/counter.wav", &vr_counter_sound, counterSent},
    {"vr/bash.wav", &vr_bash_sound, bashSent},
    {"vr/bash_parry.wav", &vr_bash_sound, bashSent},
    {"vr/shove.wav", &vr_bash_sound, bashSent},
    {"vr/parry.wav", &vr_bash_sound, bashSent},
    {"player/axhit2.wav", &vr_bash_sound, bashSent}, // (under the parry's)
    {"vr/nail_sizzle1.wav", &vr_burn_nail_sound, nailSent},
    {"vr/nail_sizzle2.wav", &vr_burn_nail_sound, nailSent},
    {"vr/disarm_clang.wav", &vr_player_disarm_sound, disarmSent},
    {"weapons/tink1.wav", &vr_player_disarm_sound, disarmSent}, // (the grip loosening)
    {"misc/menu1.wav", &vr_arena_countdown_sound, countdownSent},
    {"misc/talk.wav", &vr_arena_countdown_sound, countdownSent},
};

// Seat 1's value of it, whichever seat's client reads the sound: each seat may keep its own (CVAR_SEATPREF), and the
// first one to read a sound starts it for all.
[[nodiscard]] float settingNow(const cvar_t& setting)
{
    return za::clamp(static_cast<float>(Q_atof(seat::lookString(0, &setting))), 0.f, 1.f);
}

[[nodiscard]] bool marked(float attenuation)
{
    return (static_cast<int>(attenuation * 64.f) & 63) == 1;
}

// A marked sound's volume byte at the player's `setting`, 0: silent.
[[nodiscard]] int applied(int volume, float setting, float sent)
{
    const float own = za::clamp(setting, 0.f, 1.f);
    // (the half: the byte was cut, not rounded, from what was sent)
    return own <= 0.f ? 0 : za::min(255, static_cast<int>((static_cast<float>(volume) + 0.5f) * own / sent));
}

// The sting's volume at the player's `setting`; unmarked (an older server's, a demo's from before): as it was sent.
[[nodiscard]] float stingApplied(float volume, float setting)
{
    return volume > 1.f ? volume * (disarmSent / stingSent) * setting : volume;
}

void test_f()
{
    testkit::Tally tally;
    // What the game code sends of its setting (a share for one hand's bash, a parry's second sound, a doused nail).
    struct Case
    {
        const char* what;
        float       sent, share;
    };
    static constexpr Case cases[] = {
        {"headshot, disarm, countdown", headshotSent, 1.f},
        {"counter, both hands' bash, parry", bashSent, 1.f},
        {"one hand's bash", bashSent, 0.7f},
        {"the parry's second sound", bashSent, 0.35f},
        {"a nail catching fire", nailSent, 1.f},
        {"a nail put out", nailSent, 0.7f},
    };
    for (const Case& c : cases)
    {
        int worst = 0;
        for (int step = 0; step <= 20; step++)
        {
            const float setting = static_cast<float>(step) * 0.05f;
            const int   before  = static_cast<int>(setting * c.share * 255.f);
            const int   now     = applied(static_cast<int>(c.sent * c.share * 255.f), setting, c.sent);
            worst               = za::max(worst, za::abs(now - before));
        }
        char got[64];
        q_snprintf(got, sizeof(got), "at most %d of 255 off", worst);
        tally.check(worst <= 1, c.what, got);
    }
    tally.check(applied(255, 0.f, 1.f) == 0, "0 is silent", "heard");
    tally.check(marked(1.f + mark) && marked(mark) && marked(2.f + mark) && marked(3.f + mark), "the mark is read", "not");
    tally.check(!marked(0.f) && !marked(1.f) && !marked(2.f) && !marked(3.f) && !marked(0.5f), "no other has it", "one has");
    tally.check(stingApplied(stingSent, 0.f) == 0.f && za::abs(stingApplied(stingSent, 0.5f) - 0.5f) < 0.001f,
                "the sting at his setting",
                "not");
    tally.check(stingApplied(1.f, 0.5f) == 1.f && stingApplied(0.5f, 0.5f) == 0.5f, "an older game's sting as sent", "not");
    tally.verdict("vr_ownvolume_test");
}

} // namespace

void registerCommands()
{
    Cmd_AddCommand("vr_ownvolume_test", test_f);
}

} // namespace qvr::ownvolume

// CL_ParseStartSoundPacket: a marked sound at the player's own volume, the mark taken off; 0: silent, not played.
extern "C" int VR_SndOwnVolume(const sfx_t* sfx, int* volume, float* attenuation)
{
    using namespace qvr::ownvolume;
    if (!sfx || !marked(*attenuation))
    {
        return 1;
    }
    for (const Own& o : owns)
    {
        if (!q_strcasecmp(sfx->name, o.sound))
        {
            *attenuation -= mark;
            *volume = applied(*volume, settingNow(*o.setting), o.sent);
            return *volume > 0;
        }
    }
    return 1;
}

// S_PlayVol: the disarm's sting at the player's own volume.
extern "C" float VR_SndOwnPlayVol(const char* name, float volume)
{
    using namespace qvr::ownvolume;
    return q_strcasecmp(name, sting) ? volume : stingApplied(volume, settingNow(qvr::vr_player_disarm_sound));
}
