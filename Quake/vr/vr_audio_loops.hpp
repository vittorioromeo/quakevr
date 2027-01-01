#pragma once

#include "q_types.h"
#include "bspfile.h"
#include "q_sound.h"
#include <glm/vec3.hpp>

namespace qvr::testkit
{
struct Tally;
}

namespace qvr::audio
{

void reportLoops(testkit::Tally& tally);

// A looping sound on a dynamic channel (NUM_AMBIENTS .. NUM_AMBIENTS + MAX_DYNAMIC_CHANNELS) named by its sound, entity
// and entity channel: driven each frame it plays, then stopped. Neither waits for the pool's mix (S_SetLoop).
struct LoopHandle
{
    bool on{false}; // driven, and not stopped since

    // Its channel now (`hint` looked at first), or null: a read of the channels, the mix done first (S_MixJoin).
    [[nodiscard]] static channel_t* find(channel_t* hint, const sfx_t* sfx, int ent, int entchannel)
    {
        if (!sfx)
        {
            return nullptr;
        }
        if (hint && hint->sfx == sfx && hint->entnum == ent && hint->entchannel == entchannel)
        {
            return hint;
        }
        for (int i = NUM_AMBIENTS; i < NUM_AMBIENTS + MAX_DYNAMIC_CHANNELS; ++i)
        {
            channel_t& c = snd_channels[i];
            if (c.sfx == sfx && c.entnum == ent && c.entchannel == entchannel)
            {
                return &c;
            }
        }
        return nullptr;
    }

    // Its channel while driven, or null: joins the mix (the tests, the reports).
    [[nodiscard]] channel_t* playing(const sfx_t* sfx, int ent, int entchannel) const
    {
        if (!on)
        {
            return nullptr;
        }
        S_MixJoin();
        return find(nullptr, sfx, ent, entchannel);
    }

    void stop(sfx_t* sfx, int ent, int entchannel)
    {
        if (on)
        {
            vec3_t nowhere{};
            S_SetLoop(ent, entchannel, sfx, nowhere, 0.f, 1.f, 1.f);
        }
        on = false;
    }

    void drive(sfx_t* sfx, int ent, int entchannel, float volume, float attn, float pitch, const glm::vec3& at)
    {
        vec3_t org{at.x, at.y, at.z};
        S_SetLoop(ent, entchannel, sfx, org, volume, attn, pitch);
        on = sfx != nullptr && volume > 0.f;
    }
};

} // namespace qvr::audio
