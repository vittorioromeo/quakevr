// vr_puddles.cpp -- how high the water stands on each ground texture (vr_puddles.hpp).

#include "vr_puddles.hpp"

#include "q_stdinc.h"
#include "q_types.h"

#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sqrt.hpp"

#include "vr_api_render.h"
#include "vr_textweaks.hpp"
#include "vr_weather.hpp"

namespace qvr::puddles
{
namespace
{

constexpr int   BINS  = 32;
constexpr int   STEPS = 45; // levels tried, up to 1.8
constexpr float STEP  = 0.04f;

[[nodiscard]] float smooth(const float lo, const float hi, const float x)
{
    const float t = za::clamp((x - lo) / (hi - lo), 0.f, 1.f);
    return t * t * (3.f - 2.f * t);
}

} // namespace

float wetness(const float h, const float level, const float low)
{
    return za::max(smooth(0.f, 0.12f, level * (low * 1.9f - 0.25f) - h + 0.06f),
                   0.8f * smooth(0.f, 0.1f, level * (1.1f + 0.4f * low) - h));
}

float levelAt(const Levels& l, const float slider)
{
    if (slider <= 0.f)
    {
        return 0.f;
    }
    if (l.best <= 0.f) // (no heights: the shader's soft patches, whose heights are spread evenly)
    {
        return za::min(slider, 1.f) * 0.65f;
    }
    return slider < BEST ? l.dry + (l.best - l.dry) * (slider / BEST)
                         : l.best + (l.full - l.best) * za::min((slider - BEST) / (1.f - BEST), 1.f);
}

} // namespace qvr::puddles

extern "C" void VR_PuddleLevels(const byte* data, const int n, float out[4])
{
    using namespace qvr::puddles;
    unsigned counts[256]{};
    for (int i = 0; i < n; i++)
    {
        counts[data[i * 4 + 3]]++;
    }
    float at[BINS]{}, share[BINS]{};
    float mean = 0.f, square = 0.f;
    int   lowest = 255, highest = 0;
    for (int h = 0; h < 256; ++h)
    {
        if (!counts[h])
        {
            continue;
        }
        const float v = static_cast<float>(h) / 255.f, c = static_cast<float>(counts[h]) / static_cast<float>(n);
        at[h * BINS / 256] += v * c;
        share[h * BINS / 256] += c;
        mean += v * c;
        square += v * v * c;
        lowest  = za::min(lowest, h);
        highest = h;
    }
    out[0] = out[1] = out[2] = out[3] = 0.f;
    if (highest - lowest < 4)
    {
        return; // flat
    }
    Levels l;
    l.lie = za::min(4.f * za::sqrt(za::max(square - mean * mean, 0.f)), 1.f);
    float wet[STEPS + 1]{}, spread[STEPS + 1]{};
    for (int s = 1; s <= STEPS; ++s)
    {
        for (const float place : {-0.23f, 0.f, 0.23f}) // (the noise's lowest tenth, its middle, its highest)
        {
            float m = 0.f, m2 = 0.f;
            for (int b = 0; b < BINS; ++b)
            {
                if (share[b] > 0.f)
                {
                    const float w = wetness(at[b] / share[b], STEP * static_cast<float>(s), 0.5f + place * l.lie);
                    m += w * share[b];
                    m2 += w * w * share[b];
                }
            }
            wet[s] += m / 3.f;
            spread[s] += za::sqrt(za::max(m2 - m * m, 0.f)) / 3.f;
        }
    }
    int best = 1;
    for (int s = 2; s <= STEPS; ++s)
    {
        best = spread[s] > spread[best] ? s : best;
    }
    // Between the steps: the top of the parabola through the widest and its neighbours.
    const float a = spread[best - 1], b = spread[best], c = best < STEPS ? spread[best + 1] : b;
    const float bend = a - 2.f * b + c;
    l.best = STEP * (static_cast<float>(best) + (bend < -1e-6f ? za::clamp(0.5f * (a - c) / bend, -0.5f, 0.5f) : 0.f));
    const auto reaches = [&](const float share2)
    {
        for (int s = 1; s <= STEPS; ++s)
        {
            if (wet[s] >= share2)
            {
                return STEP * (static_cast<float>(s - 1) + (share2 - wet[s - 1]) / za::max(wet[s] - wet[s - 1], 1e-6f));
            }
        }
        return STEP * static_cast<float>(STEPS);
    };
    l.dry  = za::min(reaches(0.01f), l.best);
    l.full = za::max(reaches(0.93f), l.best);
    out[0] = l.dry;
    out[1] = l.best;
    out[2] = l.full;
    out[3] = l.lie;
}

extern "C" void VR_PuddleCall(const float levels[4], const int tweak, float out[4])
{
    using namespace qvr;
    const float slider = weather::now().puddles;
    out[0] = out[1] = out[2] = out[3] = 0.f;
    if (slider <= 0.f)
    {
        return;
    }
    const puddles::Levels l{levels[0], levels[1], levels[2], levels[3]};
    out[0] = puddles::levelAt(l, slider * VR_TexTweakPuddles(tweak));
    out[1] = l.best > 0.f ? l.lie : -1.f;
}

extern "C" int VR_PuddleHeights()
{
#ifdef __ANDROID__
    return 0; // (no wet ground there: half the normal map's memory)
#else
    return NORMALMAP_HEIGHTS | NORMALMAP_FLAT;
#endif
}
