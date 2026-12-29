#pragma once

#include "q_types.h"
#include "bspfile.h"
#include "q_sound.h"
#include "Zancle/Math/MinMax.hpp"

namespace qvr::testkit
{
struct Tally;
}

namespace qvr::audio
{

void reportLoops(testkit::Tally& tally);

// Shared handle for finding, driving, and stopping a dynamic looping channel (NUM_AMBIENTS .. NUM_AMBIENTS + MAX_DYNAMIC_CHANNELS).
// Caller must call S_MixJoin() before active()/drive()/find() (stop() joins itself when non-null).
struct LoopHandle
{
    channel_t* ch{nullptr};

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

    [[nodiscard]] channel_t* active(const sfx_t* sfx, int ent, int entchannel) const
    {
        return ch && sfx && ch->sfx == sfx && ch->entnum == ent && ch->entchannel == entchannel ? ch : nullptr;
    }

    void stop(const sfx_t* sfx, int ent, int entchannel)
    {
        if (ch)
        {
            S_MixJoin();
            if (channel_t* live = active(sfx, ent, entchannel))
            {
                live->sfx = nullptr;
            }
        }
        ch = nullptr;
    }

    channel_t* drive(sfx_t* sfx, int ent, int entchannel, float volume, float attn, float pitch, const float* origin, bool setPitch = true)
    {
        channel_t* live = active(sfx, ent, entchannel);
        if (!live)
        {
            vec3_t org{origin[0], origin[1], origin[2]};
            S_StartSoundPitch(ent, entchannel, sfx, org, za::min(volume, 1.f), attn, pitch);
            ch = find(nullptr, sfx, ent, entchannel);
            return ch;
        }
        live->master_vol = static_cast<int>(za::min(volume, 1.f) * 255.f);
        if (setPitch)
        {
            live->pitch     = pitch;
            live->resampled = 1;
        }
        live->origin[0] = origin[0];
        live->origin[1] = origin[1];
        live->origin[2] = origin[2];
        return live;
    }
};

} // namespace qvr::audio
