// Shared command parsing and network quantization. No per-player storage.
#include "vr_playercolour.hpp"
#include "vr_hue.hpp"
#include "common.h"
#include "cmd.h"
#include "Zancle/Base/IsFinite.hpp"
#include "Zancle/Math/Fmod.hpp"
#include "Zancle/Math/Lround.hpp"
namespace qvr::playercolour
{
[[nodiscard]] float wrapHue(float h)
{
    h = za::fmod(h, 360.f);
    return h < 0.f ? h + 360.f : h;
}

// A number from a client's command: its value, or `fallback` when missing or not finite.
[[nodiscard]] static float argOr(const int i, const float fallback)
{
    if (Cmd_Argc() <= i)
    {
        return fallback;
    }
    const float v = Q_atof(Cmd_Argv(i));
    return ZA_ISFINITE(v) ? v : fallback;
}

// The colour a "vr_hue <degrees> [<saturation> <lightness>]" command names (the hue alone, a client before fxhsl:
// his saturation and lightness the defaults).
[[nodiscard]] Colour colourFromArgs()
{
    const float h = Q_atof(Cmd_Argv(1));
    return Colour{ZA_ISFINITE(h) ? wrapHue(h) : -1.f,
                  CLAMP(0.f, argOr(2, 1.f), 2.f),
                  CLAMP(0.f, argOr(3, hue::lightnessAsMade), 1.f)};
}

float hueOfByte(const int b)
{
    return b >= 0 && b < 180 ? static_cast<float>(b) * 2.f : -1.f;
}

int satByteOf(const float s)
{
    return static_cast<int>(za::lround(CLAMP(0.f, s, 2.f) * 100.f));
}

int lightByteOf(const float l)
{
    return static_cast<int>(za::lround(CLAMP(0.f, l, 1.f) * 200.f));
}

float satOfByte(const int b)
{
    return b >= 0 && b <= 200 ? static_cast<float>(b) / 100.f : 1.f;
}

float lightOfByte(const int b)
{
    return b >= 0 && b <= 200 ? static_cast<float>(b) / 200.f : hue::lightnessAsMade;
}

} // namespace qvr::playercolour
