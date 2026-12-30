// vr_soundmix.cpp -- the Sound Mixer (vr_soundmix.hpp; docs/vr-port/SOUND_MIX.md): each sound's category from
// quakevr/data/sound_categories.txt, each category's gain (its tunable's dB, Mute, Solo), the meters and the examples.

#include "vr_soundmix.hpp"

#include "q_stdinc.h"
#include "q_types.h"
#include "q_defs.h"
#include "bspfile.h"
#include "cmd.h"
#include "common.h"
#include "console.h"
#include "host.h"
#include "q_sound.h"
#include "strl_fn.h"

#include "Zancle/Container/Array.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Log10.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Pow.hpp"
#include "Zancle/String/String.hpp"
#include "Zancle/String/StringView.hpp"

#include "tunables/vr_tunables_misc_s.hpp"
#include "vr_api_content.h"
#include "vr_api_host.h"
#include "vr_client_scene.hpp"
#include "vr_asset_cache.hpp"
#include "vr_dynamite_fx.hpp"
#include "vr_engine_sound.hpp"
#include "vr_files.hpp"
#include "vr_monster_voices.hpp"
#include "vr_seat_ctx.hpp"
#include "vr_soundmix_test.hpp"
#include "vr_svstatus.hpp"
#include "vr_testkit.hpp"
#include "vr_tunables_api.hpp"

namespace qvr::soundmix
{
namespace
{

struct Info
{
    const char*    id;
    const char*    label;
    const char*    help;
    const Tunable* db;
    bool           own;     // its example is the player's own (played at him)
    const char*    example; // its example's sound (any loaded one of it when this one isn't there)
};

// (The order of Category; the labels and help are the tunables' rows', vr_tunables_rows.inc "Sound > Sound Mixer".)
const Info infos[CategoryCount] = {
    {"guns", "Your Guns", "your shots and their extra layers (thump, tail, mechanism)", &vr_soundmix_guns, true, "weapons/guncock.wav"},
    {"enemyfire", "Enemy Attacks", "monsters' and grunts' shots, spells and swings", &vr_soundmix_enemyfire, false, "soldier/sattck1.wav"},
    {"explosions", "Explosions", "rockets, grenades, barrels, monsters blowing up", &vr_soundmix_explosions, false, "weapons/r_exp3.wav"},
    {"impacts",
     "Impacts and Gore",
     "hits, gibs, gore, bullet and nail impacts, breakage, glass",
     &vr_soundmix_impacts,
     false,
     "player/udeath.wav"},
    {"monsters",
     "Monster Voices",
     "monsters' sight, pain, death and idle sounds, their steps and wings",
     &vr_soundmix_monsters,
     false,
     "soldier/sight1.wav"},
    {"body",
     "Your Body",
     "your footsteps, jumps, landing, pain, breathing, swimming, climbing, the rope",
     &vr_soundmix_body,
     true,
     "player/plyrjmp8.wav"},
    {"handling",
     "Weapon Handling",
     "reloads, cocking, holsters, grabbing, throwing, swings, casings",
     &vr_soundmix_handling,
     true,
     "vr/reload_mag_in.wav"},
    {"items", "Items and Pickups", "pickups, powerups, keys", &vr_soundmix_items, true, "items/health1.wav"},
    {"world", "World Mechanics", "doors, plats, buttons, teleporters, triggers, traps", &vr_soundmix_world, false, "doors/stndr1.wav"},
    {"ambient", "Ambient", "a map's ambients: water, lava, wind, fire, hums, drips", &vr_soundmix_ambient, false, "ambience/fire1.wav"},
    {"weather", "Weather", "rain, thunder and the weather's wind", &vr_soundmix_weather, false, "vr/weather/thunder_mid1.wav"},
    {"physics", "Physics Props", "props knocking, scraping and being grabbed", &vr_soundmix_physics, false, "vr/phys/wood_m1.wav"},
    {"interface", "Interface", "menu, notices, secrets, the gadget", &vr_soundmix_interface, true, "misc/menu1.wav"},
    {"voice", "Voice Chat", "the other players' voices", &vr_soundmix_voice, false, nullptr},
    {"doom", "Wrist Doom", "Doom on the wrist", &vr_soundmix_doom, false, nullptr},
};

constexpr const char* rulesFile  = "data/sound_categories.txt";
constexpr int         exampleEnt = -4300; // the examples' entity (no entity's: vr_windsound's are -4100 down)
constexpr float       meterHold  = 1.f;   // seconds a meter's peak is held
constexpr float       silentDb   = -100.f;
constexpr float       holdOut    = 0.08f; // seconds the held loops take to fall silent as the world stops (no click)
constexpr float       holdIn     = 0.15f; // ... and to come back
constexpr int         noCategory = -1;
constexpr int         fallback   = World; // a sound no rule names

struct Rule
{
    za::String  glob;
    signed char category{noCategory};
    signed char own{noCategory}; // the player's own: this one instead (noCategory: the same)
};

struct Mouth
{
    int   entity;
    float open;
};

struct RulesCache
{
    za::Vector<Rule> rules;
    za::String       gamedir;
    int              generation{0}; // the rules' (sfx_t mixgen: the categories looked up with them); 0: not read
    bool             read{false};
    auto             members()
    {
        return mem::list(rules, gamedir, generation, read);
    }
};
// Shared by all listeners. A new mount or an explicit reload invalidates the categories cached on sfx_t.
mem::AssetCache<RulesCache> rulesCache{"sound categories"};

struct State
{
    za::Array<bool, CategoryCount>         mute{};
    za::Array<bool, CategoryCount>         solo{};
    za::Array<float, CategoryCount>        lastDb{};
    za::Array<float, CategoryCount>        linear{};
    bool                                   gainsMade{false};
    za::Array<float, CategoryCount>        peak{};    // the meter: the loudest held
    za::Array<double, CategoryCount>       peakAt{};  // ... since
    float                                  hold{1.f}; // the held loops' gain (VR_SndHold): 0 while the world stands
    double                                 holdLast{-1.0}; // ... last stepped (realtime)
    za::Array<Mouth, MAX_DYNAMIC_CHANNELS> mouths{};
    int                                    speaking{};
    double                                 voicesAt{};
};
mem::ClientScene<State> scene{"sound mixer"}; // Mute and Solo, the meters (a map change clears them)

State& st()
{
    return scene.get();
}

[[nodiscard]] int categoryNamed(za::StringView name)
{
    for (int c = 0; c < CategoryCount; c++)
    {
        if (name == za::StringView{infos[c].id})
        {
            return c;
        }
    }
    return noCategory;
}

void readRules()
{
    rulesCache.read    = true;
    rulesCache.gamedir = com_gamedir;
    rulesCache.rules.clear();
    rulesCache.generation++;
    for (int i = 0; i < S_KnownSfxSlots(); i++)
    {
        if (sfx_t* s = S_KnownSfxAt(i))
        {
            s->mixgen = 0; // (looked up again after reload / gamedir change)
        }
    }
    char* text = reinterpret_cast<char*>(COM_LoadMallocFile(rulesFile, nullptr));
    if (!text)
    {
        Con_Printf("soundmix: no %s: every sound is \"%s\"\n", rulesFile, infos[fallback].id);
        return;
    }
    int line = 0;
    files::forLines(za::StringView{text},
                    [&](za::StringView l)
    {
        line++;
        const za::SizeT hash = l.find('#');
        files::Words    words{hash == za::StringView::nPos ? l : l.substrByPosLen(0, hash)};
        za::String      glob, cat, own;
        if (!words.next(glob))
        {
            return;
        }
        Rule r;
        r.glob = glob;
        if (words.next(cat))
        {
            r.category = static_cast<signed char>(categoryNamed(cat));
        }
        if (words.next(own))
        {
            r.own = static_cast<signed char>(categoryNamed(own));
        }
        if (r.category == noCategory || (!own.empty() && r.own == noCategory))
        {
            Con_Printf("soundmix: %s:%d: no such category in \"%s\"\n", rulesFile, line, za::String{l}.cStr());
            return;
        }
        rulesCache.rules.pushBack(static_cast<Rule&&>(r));
    });
    free(text);
}

void ensureRules()
{
    if (!rulesCache.read || rulesCache.gamedir != com_gamedir)
    {
        readRules();
    }
}

// Its categories, looked up once a reading of the rules (the sfx's mixgen).
void lookUp(sfx_t* sfx)
{
    if (sfx->mixgen == rulesCache.generation)
    {
        return;
    }
    sfx->mixgen = rulesCache.generation;
    sfx->mixcat = sfx->mixown = noCategory;
    sfx->mixcat               = static_cast<signed char>(categoryOf(sfx->name, false));
    sfx->mixown               = static_cast<signed char>(categoryOf(sfx->name, true));
}

[[nodiscard]] int channelCategory(const channel_t* ch)
{
    ensureRules();
    lookUp(ch->sfx);
    const int c = S_ChannelOwn(ch) ? ch->sfx->mixown : ch->sfx->mixcat;
    return c < 0 ? fallback : c;
}

// The world stands still: the server ran it not (paused, single player's menu or console: a multiplayer game's menu
// stops nothing), a paused game of another's, a demo held.
[[nodiscard]] bool worldStands()
{
    bool stands = svstatus::local().stands;
    seat::forEachLocalSeat([&](const SeatCtx& player) { stands |= player.paused(); });
    return stands;
}

// A channel's sound goes on for as long as something in the world does (a saw's engine, a drill, a flame thrower, a
// door moving, a prop scraping): held while the world stands. Not a map's or the weather's ambience, voice chat, the
// menus' own, the wrist's Doom, nor this page's examples.
[[nodiscard]] const sfxcache_t* heldLoop(const channel_t* ch)
{
    const za::PtrDiffT index = ch - snd_channels;
    if (!ch->sfx || index < NUM_AMBIENTS || index >= NUM_AMBIENTS + MAX_DYNAMIC_CHANNELS || ch->entnum == exampleEnt)
    {
        return nullptr;
    }
    switch (channelCategory(ch))
    {
        case Ambient: // (a fuse's hiss is the burning grass's sound)
            if (!dynamite::soundEntity(ch->entnum))
            {
                return nullptr;
            }
            break;
        case Weather:
        case Interface:
        case Voice:
        case Doom:
            return nullptr;
        default:
            break;
    }
    const sfxcache_t* const sc = S_LoadSound(ch->sfx);
    return sc && sc->loopstart >= 0 ? sc : nullptr;
}

void makeGains()
{
    bool anySolo = false;
    for (int c = 0; c < CategoryCount; c++)
    {
        anySolo = anySolo || st().solo[c];
    }
    for (int c = 0; c < CategoryCount; c++)
    {
        const float d    = infos[c].db->value;
        st().lastDb[c]   = d;
        const bool heard = !st().mute[c] && (!anySolo || st().solo[c]);
        st().linear[c]   = !heard ? 0.f : d == 0.f ? 1.f : za::pow(10.f, d / 20.f);
    }
    st().gainsMade = true;
}

// Its loudest sample, 0..1 (once; a sound not in the cache: 1 until it is).
[[nodiscard]] float soundPeak(sfx_t* sfx)
{
    if (sfx->mixpeak > 0.f)
    {
        return sfx->mixpeak;
    }
    const sfxcache_t* sc = static_cast<const sfxcache_t*>(Cache_Check(&sfx->cache));
    if (!sc || sc->length <= 0)
    {
        return 1.f;
    }
    int most = 0;
    for (int i = 0; i < sc->length; i++)
    {
        const int s = S_HeldAt(sc, i);
        most        = za::max(most, s < 0 ? -s : s);
    }
    sfx->mixpeak = za::max(1e-6f, static_cast<float>(most) / 32768.f);
    return sfx->mixpeak;
}

// Sample the voice itself while the mixer is joined. About 40 ms of speech smooths out
// individual cycles. Follow the audible sample, accounting for the queued mix.
float voiceLevel(const channel_t* ch, float peak)
{
    const auto* sc = static_cast<const sfxcache_t*>(Cache_Check(&ch->sfx->cache));
    if (!sc || sc->loopstart >= 0 || sc->speed <= 0)
    {
        return 0.f;
    }
    const int pos   = ch->pos -
                      static_cast<int>(static_cast<float>(paintedtime - soundtime) * VR_SndRate() * S_CHANPITCH(ch));
    const int half  = sc->speed / 50;
    const int end   = za::min(sc->length, pos + half);
    const int step  = za::max(sc->speed / 5000, 1);
    int       total = 0, count = 0;
    for (int i = za::max(0, pos - half); i < end; i += step)
    {
        const int s = S_HeldAt(sc, i);
        total += s < 0 ? -s : s;
        count++;
    }
    const float level = count ? static_cast<float>(total) / (32768.f * peak * static_cast<float>(count)) : 0.f;
    return za::clamp((level - 0.015f) * 3.8f, 0.f, 1.f);
}

[[nodiscard]] int argCategory(int arg)
{
    const char* name = Cmd_Argv(arg);
    for (int c = 0; c < CategoryCount; c++)
    {
        if (!q_strcasecmp(name, infos[c].id) || !q_strcasecmp(name, infos[c].label))
        {
            return c;
        }
    }
    Con_Printf("soundmix: no category \"%s\" (vr_soundmix_list)\n", name);
    return noCategory;
}

void list_f()
{
    Con_Printf("Sound Mixer: %d rules (%s)\n", static_cast<int>(rulesCache.rules.size()), rulesFile);
    for (int c = 0; c < CategoryCount; c++)
    {
        const float m = meterDb(c);
        Con_Printf("  %-10s %-18s %+6.1f dB%s%s  meter %s\n",
                   infos[c].id,
                   infos[c].label,
                   db(c),
                   st().mute[c] ? " MUTE" : "",
                   st().solo[c] ? " SOLO" : "",
                   m <= silentDb ? "-" : va("%.1f dB", m));
    }
}

void set_f()
{
    if (Cmd_Argc() < 3)
    {
        Con_Printf("vr_soundmix_set <category> <dB>: a category's loudness (0: as made; vr_soundmix_list)\n");
        return;
    }
    const int c = argCategory(1);
    if (c != noCategory)
    {
        setDb(c, static_cast<float>(Q_atof(Cmd_Argv(2))));
        Con_Printf("soundmix: %s %+.1f dB\n", infos[c].id, db(c));
    }
}

void toggleArg(bool mute)
{
    if (Cmd_Argc() < 2)
    {
        Con_Printf("vr_soundmix_%s <category|all> [0|1]: (no value: toggled)\n", mute ? "mute" : "solo");
        return;
    }
    const bool all    = !q_strcasecmp(Cmd_Argv(1), "all");
    const int  target = all ? -1 : argCategory(1);
    if (!all && target == noCategory)
    {
        return;
    }
    for (int c = 0; c < CategoryCount; c++)
    {
        if (!all && c != target)
        {
            continue;
        }
        const bool now = mute ? muted(c) : soloed(c);
        const bool on  = Cmd_Argc() > 2 ? Q_atoi(Cmd_Argv(2)) != 0 : !now;
        mute ? setMuted(c, on) : setSoloed(c, on);
        if (!all)
        {
            break;
        }
    }
}

void mute_f()
{
    toggleArg(true);
}

void solo_f()
{
    toggleArg(false);
}

void play_f()
{
    if (Cmd_Argc() < 2)
    {
        Con_Printf("vr_soundmix_play <category>: one of its sounds\n");
        return;
    }
    const int c = argCategory(1);
    if (c != noCategory && !play(c))
    {
        Con_Printf("soundmix: no %s sound loaded to play\n", infos[c].id);
    }
}

void which_f()
{
    if (Cmd_Argc() < 2)
    {
        Con_Printf("vr_soundmix_which <sound>: its category (played by others, by you)\n");
        return;
    }
    const int a = categoryOf(Cmd_Argv(1), false);
    const int b = categoryOf(Cmd_Argv(1), true);
    Con_Printf("soundmix: %s: %s, yours %s\n", Cmd_Argv(1), a < 0 ? "(none)" : infos[a].id, b < 0 ? "(none)" : infos[b].id);
}

void reload_f()
{
    readRules();
    Con_Printf("soundmix: %d rules\n", static_cast<int>(rulesCache.rules.size()));
}

// vr_soundmix_check [file]: every sound of the file (Misc/quakevr/sound_list.py's: a name a line, first word) and every
// sound known now has a category; the verdict line `soundmix_check: N passed, M failed`.
void check_f()
{
    readRules();
    za::Array<int, CategoryCount> counts{};
    int                           passed = 0, failed = 0;
    auto                          one = [&](const char* name)
    {
        const int c = categoryOf(name, false);
        const int o = categoryOf(name, true);
        if (c < 0 || o < 0)
        {
            if (failed < 40)
            {
                Con_Printf("soundmix_check: no category: %s\n", name);
            }
            failed++;
            return;
        }
        counts[c]++;
        passed++;
    };
    if (Cmd_Argc() > 1)
    {
        za::String text;
        if (!files::readText(Cmd_Argv(1), text))
        {
            Con_Printf("soundmix_check: can't read %s\n", Cmd_Argv(1));
            failed++;
        }
        files::forLines(za::StringView{text.cStr()},
                        [&](za::StringView l)
        {
            files::Words w{l};
            za::String   name;
            if (w.next(name))
            {
                one(name.cStr());
            }
        });
    }
    for (int i = 0; i < S_KnownSfxSlots(); i++)
    {
        const sfx_t* s = S_KnownSfxAt(i);
        if (s && s->name[0])
        {
            one(s->name);
        }
    }
    for (int c = 0; c < CategoryCount; c++)
    {
        Con_Printf("soundmix_check: %-10s %d\n", infos[c].id, counts[c]);
    }
    testkit::verdict("soundmix_check", passed, failed);
}

} // namespace

float mouthOpen(int entity)
{
    const State& s    = st();
    float        open = 0.f;
    if (realtime - s.voicesAt < 0.2)
    {
        for (int i = 0; i < s.speaking; i++)
        {
            if (s.mouths[i].entity == entity)
            {
                // A struggle cry can overlap a pain call on the same monster.
                open = za::max(open, s.mouths[i].open);
            }
        }
    }
    return open;
}

const char* id(int category)
{
    return infos[category].id;
}

const char* label(int category)
{
    return infos[category].label;
}

const char* help(int category)
{
    return infos[category].help;
}

int tunable(int category)
{
    return tunableIndex(infos[category].db->name);
}

int categoryOf(const char* name, bool own)
{
    ensureRules();
    za::StringView n{name};
    if (n.size() > 6 && !q_strncasecmp(name, "sound/", 6))
    {
        n = n.substrByPosLen(6, n.size() - 6);
    }
    for (const Rule& r : rulesCache.rules)
    {
        if (files::globMatch(r.glob, n))
        {
            return own && r.own != noCategory ? r.own : r.category;
        }
    }
    return noCategory;
}

float db(int category)
{
    return infos[category].db->value;
}

void setDb(int category, float value)
{
    tunableSet(tunable(category), va("%g", za::clamp(value, -60.f, 24.f)));
    st().gainsMade = false;
}

bool muted(int category)
{
    return st().mute[category];
}

void setMuted(int category, bool on)
{
    st().mute[category] = on;
    st().gainsMade      = false;
}

bool soloed(int category)
{
    return st().solo[category];
}

void setSoloed(int category, bool on)
{
    st().solo[category] = on;
    st().gainsMade      = false;
}

float gain(int category)
{
    if (!st().gainsMade || infos[category].db->value != st().lastDb[category])
    {
        makeGains();
    }
    return st().linear[category];
}

float meterDb(int category)
{
    const float p = realtime - st().peakAt[category] <= meterHold ? st().peak[category] : 0.f;
    return p > 0.f ? za::max(silentDb, 20.f * za::log10(p)) : silentDb;
}

bool play(int category)
{
    const Info& in = infos[category];
    sfx_t* sfx = in.example && COM_FileExists(va("sound/%s", in.example), nullptr) ? S_PrecacheSound(in.example) : nullptr;
    for (int i = 0; !sfx && i < S_KnownSfxSlots(); i++)
    {
        sfx_t* s = S_KnownSfxAt(i);
        if (s && s->name[0] && categoryOf(s->name, in.own) == category && q_strncasecmp(s->name, "qvr_voicechat/", 14))
        {
            sfx = s;
        }
    }
    if (!sfx)
    {
        return false;
    }
    vec3_t at;
    for (int k = 0; k < 3; k++)
    {
        at[k] = listener_origin[k] + (in.own ? 0.f : listener_forward[k] * 160.f);
    }
    const int  me  = S_ListenerEntity();
    const bool own = in.own && me > 0;
    S_StartSound(own ? me : exampleEnt, 0, sfx, at, 1.f, own ? 0.f : 1.f);
    return true;
}

void init()
{
    Cmd_AddCommand("vr_soundmix_list", list_f);
    Cmd_AddCommand("vr_soundmix_set", set_f);
    Cmd_AddCommand("vr_soundmix_mute", mute_f);
    Cmd_AddCommand("vr_soundmix_solo", solo_f);
    Cmd_AddCommand("vr_soundmix_play", play_f);
    Cmd_AddCommand("vr_soundmix_which", which_f);
    Cmd_AddCommand("vr_soundmix_check", check_f);
    Cmd_AddCommand("vr_soundmix_reload", reload_f);
    test::init(); // vr_soundmix_test (vr_soundmix_test.cpp)
}

} // namespace qvr::soundmix

extern "C" float VR_SndMixGain(const channel_t* ch)
{
    if (!ch->sfx)
    {
        return 1.f;
    }
    return qvr::soundmix::gain(qvr::soundmix::channelCategory(ch));
}

extern "C" void VR_SndHoldStep(void)
{
    using namespace qvr::soundmix;
    State&      s    = st();
    const float want = worldStands() ? 0.f : 1.f;
    const float dt   = s.holdLast >= 0.0 ? static_cast<float>(realtime - s.holdLast) : 1.f;
    const float most = za::max(dt, 0.f) / (want < s.hold ? holdOut : holdIn);
    s.hold += za::clamp(want - s.hold, -most, most);
    s.holdLast = realtime;
}

extern "C" void VR_SndHold(channel_t* ch)
{
    using namespace qvr::soundmix;
    const float g = st().hold;
    if (g >= 1.f)
    {
        return;
    }
    const sfxcache_t* const sc = heldLoop(ch);
    if (!sc)
    {
        return;
    }
    const auto scale = [g](int& v) { v = static_cast<int>(static_cast<float>(v) * g); };
    scale(ch->leftvol);
    scale(ch->rightvol);
    scale(ch->deskleft);
    scale(ch->deskright);
    ch->mixgain *= g; // (its spatial voice's)
    if (g <= 0.f && ch->end <= paintedtime)
    {
        // (not painted, its end would fall behind, and a menu's sound take the channel as one long done: the loop lost)
        ch->pos = sc->loopstart;
        ch->end = paintedtime + static_cast<int>(static_cast<float>(sc->length - ch->pos) / S_CHANPITCH(ch));
    }
}

extern "C" void VR_SndMixMeter(void)
{
    using namespace qvr::soundmix;
    za::Array<float, CategoryCount> now{};
    State&                          sceneState = st();
    sceneState.speaking                        = 0;
    sceneState.voicesAt                        = realtime;
    for (int i = 0; i < total_channels; i++)
    {
        channel_t* ch = &snd_channels[i];
        if (!ch->sfx || (!ch->leftvol && !ch->rightvol))
        {
            continue;
        }
        const int   c     = channelCategory(ch);
        const float peak  = soundPeak(ch->sfx);
        const float level = static_cast<float>(za::max(ch->leftvol, ch->rightvol)) / 255.f * peak;
        now[c]            = za::max(now[c], level);
        if (c == Monsters && ch->entnum > 0 && i >= NUM_AMBIENTS && i < NUM_AMBIENTS + MAX_DYNAMIC_CHANNELS &&
            (ch->entchannel == 2 /* CHAN_VOICE */ ||
             (ch->entchannel == 0 && qvr::monstervoice::isStruggleSample(ch->sfx->name))))
        {
            sceneState.mouths[sceneState.speaking++] = Mouth{ch->entnum, voiceLevel(ch, peak)};
        }
    }
    for (int c = 0; c < CategoryCount; c++)
    {
        if (now[c] >= st().peak[c] || realtime - st().peakAt[c] > meterHold)
        {
            st().peak[c]   = now[c];
            st().peakAt[c] = realtime;
        }
    }
    test::frame(); // (vr_soundmix_test, while it runs)
}
