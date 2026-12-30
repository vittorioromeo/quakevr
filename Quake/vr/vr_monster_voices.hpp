#pragma once

#include "Zancle/Base/Strcmp.hpp"

// Pain first, followed by any other struggle cries and idles. A preview uses
// the same first pain call as the monster's gameplay class, including AD skins.
namespace qvr::monstervoice
{
struct VoiceSet
{
    const char* classname;
    const char* samples[6];
};
inline constexpr VoiceSet voiceSets[] = {
    {"monster_ogre", {"ogre/ogpain1.wav", "ogre/ogidle.wav", "ogre/ogidle2.wav"}},
    {"monster_demon1", {"demon/dpain1.wav", "demon/idle1.wav"}},
    {"monster_dog", {"dog/dpain1.wav", "dog/idle.wav"}},
    {"monster_army", {"soldier/pain1.wav", "soldier/pain2.wav", "soldier/idle.wav"}},
    {"monster_enforcer", {"enforcer/pain1.wav", "enforcer/pain2.wav", "enforcer/idle1.wav"}},
    {"monster_knight", {"knight/khurt.wav", "knight/idle.wav"}},
    {"monster_hell_knight", {"hknight/pain1.wav", "hknight/grunt.wav", "hknight/idle.wav"}},
    {"monster_zombie", {"zombie/z_pain.wav", "zombie/z_pain1.wav", "zombie/z_idle.wav", "zombie/z_idle1.wav"}},
};

[[nodiscard]] inline const VoiceSet* forClass(const char* classname)
{
    for (const VoiceSet& set : voiceSets)
        if (!ZA_STRCMP(set.classname, classname))
            return &set;
    return nullptr;
}

// Struggle uses CHAN_AUTO to avoid cutting off pain sounds. Only its voice
// clips animate a mouth on that channel, never impacts or weapon sounds.
[[nodiscard]] inline bool isStruggleSample(const char* name)
{
    for (const VoiceSet& set : voiceSets)
        for (const char* sample : set.samples)
            if (sample && !ZA_STRCMP(sample, name))
                return true;
    return false;
}
} // namespace qvr::monstervoice
