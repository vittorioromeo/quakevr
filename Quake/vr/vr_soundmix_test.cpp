// vr_soundmix_test.cpp -- vr_soundmix_test: the Sound Mixer measured (vr_soundmix.hpp). On a map: the rules' choices
// for a few sounds (the player's own shot "guns", the same file from anything else "enemyfire"); then the monster-voice
// example (soldier/sight1.wav: not a shot, which is varied each time) played alone (its category soloed, the music off:
// nothing else heard) four times, at 0 dB, at -6 dB, at 0 dB again and muted, the whole of each (its room's tail too)
// summed from the final mix (S_OutputStats: the output's energy): first as the settings are (wet: a spatial voice, its
// HRTF and reverb), then with Quake's mixer (dry: vr_snd_spatial 0). The -6 dB one 6 dB under the 0 dB ones (dry within
// 0.05, wet within 0.4); the second 0 dB one as the first (dry within 0.01; wet within 0.3: the voice's simulation moves
// a little from one play to the next); the muted one silent; each at its category's gain as soon as it is started (a mix
// may paint it before S_Update's next look); the meter shows it while it plays. Verdict:
// `soundmix_test: N passed, M failed`.

#include "vr_soundmix_test.hpp"

#include "q_stdinc.h"
#include "q_types.h"
#include "q_defs.h"
#include "cmd.h"
#include "common.h"
#include "console.h"
#include "host.h"
#include "sys.h"
#include "q_sound.h"

#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Log10.hpp"
#include "Zancle/Math/MinMax.hpp"

#include "cvars/vr_cvars_snd.hpp"
#include "vr_api_content.h"
#include "vr_client_scene.hpp"
#include "vr_soundmix.hpp"
#include "vr_testkit.hpp"

namespace qvr::soundmix::test
{
namespace
{

constexpr int         rounds         = 8; // 0 dB, -6 dB, 0 dB again, muted: as set (wet), then Quake's mixer (dry)
constexpr float       dbOf[rounds]   = {0.f, -6.f, 0.f, 0.f, 0.f, -6.f, 0.f, 0.f};
constexpr double      longestSeconds = 60.0; // (wall clock) waited for it all
constexpr const char* sound          = "soldier/sight1.wav";

struct Test
{
    int    step{0}; // 0: not running
    double startedAt{0.0};
    int    want{0}; // the output samples that hold the whole sound and its tail
    int    round{0};
    int    passed{0}, failed{0};
    double energy[rounds]{};
    bool   wet[2]{};     // each pass: a spatial voice played it
    float  spatial{2.f}; // vr_snd_spatial as it was
    int    startsOff{0}; // the plays not at their category's gain once started
    float  meterMost{-100.f};
    float  limiter{1.f};
    float  music{1.f};
    float  dbWas{0.f};
};
mem::ClientScene<Test> scene{"sound mixer test"};

Test& tst()
{
    return scene.get();
}

void check(bool ok, const char* what)
{
    Con_Printf("soundmix_test: %s: %s\n", ok ? "PASS" : "FAIL", what);
    (ok ? tst().passed : tst().failed)++;
}

[[nodiscard]] channel_t* playing()
{
    for (int i = 0; i < total_channels; i++)
    {
        channel_t* ch = &snd_channels[i];
        if (ch->sfx && !q_strcasecmp(ch->sfx->name, sound))
        {
            return ch;
        }
    }
    return nullptr;
}

void finish()
{
    setSoloed(Monsters, false);
    setDb(Monsters, tst().dbWas);
    Cvar_SetValueQuick(&vr_snd_limiter, tst().limiter);
    Cvar_SetValueQuick(&vr_snd_spatial, tst().spatial);
    if (cvar_t* v = Cvar_FindVar("bgmvolume"))
    {
        Cvar_SetValueQuick(v, tst().music);
    }
    setMuted(Monsters, false);
    testkit::verdict("soundmix_test", tst().passed, tst().failed);
    tst().step = 0;
}

void test_f()
{
    tst()           = Test{};
    tst().step      = 1;
    tst().startedAt = Sys_DoubleTime();
    tst().limiter   = vr_snd_limiter.value;
    tst().spatial   = vr_snd_spatial.value;
    tst().music     = Cvar_VariableValue("bgmvolume");
    tst().dbWas     = db(Monsters);
    check(categoryOf("weapons/guncock.wav", true) == Guns, "weapons/guncock.wav played by you: guns");
    check(categoryOf("weapons/guncock.wav", false) == EnemyFire, "... by anything else: enemyfire");
    check(categoryOf("sound/ambience/fire1.wav", false) == Ambient, "ambience/fire1.wav (sound/ before it): ambient");
    check(categoryOf("vr/derived/gun_thump_shot.wav", true) == Guns, "a gun's extra layer, yours: guns");
    check(categoryOf("ogre/ogwake.wav", false) == Monsters, "ogre/ogwake.wav: monsters");
    check(categoryOf("no/such/thing", false) == -1, "a sound no rule names: none (then world)");
    if (S_ListenerEntity() <= 0 || !shm)
    {
        check(false, "a map loaded and sound on");
        finish();
    }
}

} // namespace

void frame()
{
    if (!tst().step)
    {
        return;
    }
    if (Sys_DoubleTime() - tst().startedAt > longestSeconds)
    {
        check(false, va("done in time (step %d, round %d)", tst().step, tst().round));
        finish();
        return;
    }
    snd_outputstats_t out;
    switch (tst().step)
    {
        case 1: // (this round's loudness, everything else silent, the limiter off: the mix as painted)
            setSoloed(Monsters, true);
            setDb(Monsters, dbOf[tst().round]);
            Cvar_SetValueQuick(&vr_snd_limiter, 0.f);
            setMuted(Monsters, tst().round % 4 == 3);
            Cvar_SetValueQuick(&vr_snd_spatial, tst().round < 4 ? tst().spatial : 0.f);
            if (cvar_t* v = Cvar_FindVar("bgmvolume"))
            {
                Cvar_SetValueQuick(v, 0.f); // (the music: not a sound of the mixer's)
            }
            S_OutputStats(&out, true);
            tst().step = 2;
            break;
        case 2: // (a tenth of a second painted at the new settings first, then the count from nothing)
            S_OutputStats(&out, false);
            if (out.painted >= shm->speed / 10)
            {
                S_OutputStats(&out, true);
                tst().step = 3;
            }
            break;
        case 3:
            if (!play(Monsters))
            {
                check(false, "the example played");
                finish();
                return;
            }
            S_MixJoin(); // (the start queued while a mix ran: made)
            if (const channel_t* ch = playing(); ch && za::abs(ch->mixgain - gain(Monsters)) > 1e-6f)
            {
                Con_Printf("soundmix_test: round %d starts at a gain of %.3f, not %.3f\n",
                           tst().round,
                           ch->mixgain,
                           gain(Monsters));
                tst().startsOff++;
            }
            tst().want = 0;
            tst().step = 4;
            break;
        case 4: // (the sound's length painted and half a second more: the room's tail)
        {
            if (channel_t* ch = playing(); ch && tst().want == 0)
            {
                const sfxcache_t* sc = static_cast<const sfxcache_t*>(Cache_Check(&ch->sfx->cache));
                tst().want           = sc && sc->speed > 0
                                           ? static_cast<int>(static_cast<double>(sc->length) * shm->speed / sc->speed)
                                           : shm->speed;
                tst().want += shm->speed / 2;
            }
            if (channel_t* ch = playing())
            {
                tst().wet[tst().round / 4] = tst().wet[tst().round / 4] || VR_SndOwns(ch);
                tst().meterMost            = za::max(tst().meterMost, meterDb(Monsters));
            }
            S_OutputStats(&out, false);
            if (tst().want == 0 && out.painted >= shm->speed)
            {
                tst().want = out.painted; // (none started: a muted one is not even started)
            }
            if (tst().want > 0 && out.painted >= tst().want)
            {
                tst().energy[tst().round] = out.mainrms > -199.0
                                                ? out.mainrms + 10.0 * za::log10(static_cast<double>(out.painted))
                                                : -200.0;
                Con_Printf("soundmix_test: round %d at %+.0f dB: energy %.3f dB over %d samples (%s)\n",
                           tst().round,
                           dbOf[tst().round],
                           tst().energy[tst().round],
                           out.painted,
                           tst().wet[tst().round / 4] ? "wet: spatial voice" : "dry: Quake's mixer");
                tst().round++;
                tst().step = tst().round < rounds ? 1 : 5;
            }
            break;
        }
        case 5:
        {
            for (int p = 0; p < 2; p++)
            {
                const double* e    = tst().energy + p * 4;
                const char*   how  = tst().wet[p] ? "wet" : "dry";
                const double  down = e[1] - (e[0] + e[2]) / 2.0; // (against both 0 dB plays)
                const double  same = e[2] - e[0];
                // (a spatial voice's simulation moves a little from one play to the next; Quake's mixer is exact)
                const double tolerance = tst().wet[p] ? 0.3 : 0.01;
                check(e[0] > -150.0, va("%s: the example heard (%.1f dB)", how, e[0]));
                check(za::abs(down + 6.0) <= (tst().wet[p] ? 0.4 : 0.05), va("%s: -6 dB: %.3f dB quieter", how, -down));
                check(za::abs(same) <= tolerance, va("%s: 0 dB again: %.3f dB off the first", how, same));
                check(e[3] < e[0] - 40.0, va("%s: muted: %.1f dB under it", how, e[0] - e[3]));
            }
            check(tst().startsOff == 0, "each play starts at its category's gain");
            check(tst().meterMost > -60.f, va("the meter showed it (%.1f dB)", tst().meterMost));
            finish();
            break;
        }
        default:
            break;
    }
}

void init()
{
    Cmd_AddCommand("vr_soundmix_test", test_f);
}

} // namespace qvr::soundmix::test
