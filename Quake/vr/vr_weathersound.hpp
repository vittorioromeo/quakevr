// vr_weathersound.hpp -- what the weather's sounds share (vr_rainsound.hpp, vr_windsound.hpp): how open it is round
// your head, and their looping voices.
//
// - The look: the four sides of you, how open to the sky each is within vr_rain_open_radius units and where from. Read
//   from the rain's map where there is one, else (a wind and no rain) by a few traces up each time, all of them in half
//   a second. Looked at once each STEP, for both.
// - A voice: a loop placed in the world, so the spatial audio muffles it through walls; it fades in and out, and moves.
#pragma once

#include <glm/vec3.hpp>

typedef struct channel_t channel_t;
typedef struct sfx_s     sfx_t;

namespace qvr::weathersound
{

constexpr int    SIDES     = 4;
constexpr double STEP      = 0.1;   // seconds between looks
constexpr float  EAR_LEVEL = 0.01f; // under this a voice is let go

struct Side
{
    float     share{0.f}; // 0 closed .. 1 open
    glm::vec3 from{0.f};  // the middle of what is open there
};
struct Open
{
    Side  sides[SIDES];
    float all{0.f};     // the four together
    bool  under{false}; // the sky is open over the head itself
};
[[nodiscard]] const Open& look(const glm::vec3& head);
void                      forget(); // a map's load

struct Voice
{
    channel_t* ch{nullptr};
    sfx_t*     sfx{nullptr}; // playing, or to play
    glm::vec3  at{0.f};
    float      level{0.f}, want{0.f};
    float      pitch{1.f};
    sfx_t*     nextSfx{nullptr}; // another place waiting for this one to fade out
    glm::vec3  nextAt{0.f};
};
// Once a look, the mix joined (S_MixJoin): `entity` the voice's own number, below every entity's. True while it plays.
bool drive(Voice& v, int entity, float volume, float dt);
void stop(Voice& v, int entity);

// The channel a sound of ours plays on: `ch` where it still does, else looked for; none once it has ended.
constexpr int            CHANNEL = 7; // (a loop's: a new one on it takes the old one's place)
[[nodiscard]] channel_t* playing(channel_t* ch, const sfx_t* sfx, int entity);

// sound/vr/weather/<name>.wav, or none if the file isn't there.
[[nodiscard]] sfx_t* load(const char* name);

} // namespace qvr::weathersound
