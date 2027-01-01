// vr_soundmix.hpp -- the Sound Mixer (docs/vr-port/SOUND_MIX.md): every sound the game plays is in one category (your
// guns, enemy attacks, explosions, ...: quakevr/data/sound_categories.txt, its path's first matching line; who plays it
// may choose another: the player's own shot is "your guns", a grunt's the same file "enemy attacks"), and each category
// has a loudness in dB (the tunables vr_soundmix_<id>: 0 as made). The gain multiplies the channel's volume at the ear
// where Quake spatializes it (snd_dma.c SND_Spatialize, the ambients, the desk player's) and the spatial voices' input
// (vr_audio.cpp channelInput): before the HRTF and the reverb, so a sound and its room move together; every frame, so a
// loop follows. Client side only. Debug > Sound Mixer: a slider, Mute, Solo, Play and a meter for each.
#pragma once

namespace qvr::soundmix
{

[[nodiscard]] bool paused();

enum Category : int
{
    Guns,
    EnemyFire,
    Explosions,
    Impacts,
    Monsters,
    Body,
    Handling,
    Items,
    World,
    Ambient,
    Weather,
    Physics,
    Interface,
    Voice,
    Doom,
    CategoryCount
};

void init(); // the console commands (vr_soundmix_list, _set, _mute, _solo, _play, _which, _check, _reload)

[[nodiscard]] const char* id(int category);      // "guns" (its tunable: vr_soundmix_guns)
[[nodiscard]] const char* label(int category);   // "Your Guns"
[[nodiscard]] const char* help(int category);    // what is in it
[[nodiscard]] int         tunable(int category); // its TunableId (-1 in a release build)

// The category of a sound (its path under sound/), played by the player himself or by anything else; -1: no line of
// the rules matches (it is then "world").
[[nodiscard]] int categoryOf(const char* name, bool own);

[[nodiscard]] float db(int category);              // its loudness now, dB
void                setDb(int category, float db); // (a development build: tunes vr_soundmix_<id>)
[[nodiscard]] bool  muted(int category);
void                setMuted(int category, bool on);
[[nodiscard]] bool  soloed(int category); // any soloed: only the soloed ones heard
void                setSoloed(int category, bool on);
[[nodiscard]] float gain(int category); // linear, with mute and solo: what the channels are multiplied by

// The meter: the loudest of its sounds at your ear in the last second (dB; full scale at full volume 0 dB; -100: none
// played), from each playing channel's volumes and its sound's loudest sample.
[[nodiscard]] float meterDb(int category);

// Current voice envelope for an armed humanoid, independent of listener distance.
[[nodiscard]] float mouthOpen(int entity);

// One of its sounds played as an example (the player's own for his categories, else ahead of you); false: none found.
bool play(int category);

} // namespace qvr::soundmix
