// vr_screenguess.cpp -- see vr_screenguess.hpp.

#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "vr_geomodtex.hpp"
#include "vr_palette.h"
#include "vr_screenguess.hpp"

#include <math.h>

namespace qvr::screenguess
{
namespace
{

constexpr int   mostSide  = 256;   // a larger texture: no guess
constexpr int   leastSide = 10;    // a screen's, texels
constexpr float leastArea = 0.04f; // ... of its texture
constexpr int   longest   = 6;     // ... times as long as wide at most
constexpr int   stepUp    = 3;     // brighter by this: a step up (64: twice as bright)
constexpr int   stepMost  = 48;    // ... a texel's counts this much at most
constexpr float stepsUp   = 0.8f;  // a side: this share of its texels step up,
constexpr float stepMean  = 4.f;   // ... by this on average
constexpr float sizePower = 0.1f;  // how much a larger glass is worth
constexpr float nearBest  = 0.8f;  // another screen beside the best one: worth this much of it

// The steps across the lines between texels, summed along each line: [line][texels before].
struct Steps
{
    int             length{0};
    za::Vector<int> sum, up, down;

    void begin(const int lines, const int texels)
    {
        length            = texels + 1;
        const za::SizeT n = static_cast<za::SizeT>(lines + 1) * static_cast<za::SizeT>(length);
        sum.assign(n, 0);
        up.assign(n, 0);
        down.assign(n, 0);
    }

    [[nodiscard]] za::SizeT at(const int line, const int texel) const
    {
        return static_cast<za::SizeT>(line * length + texel);
    }

    void add(const int line, const int texel, const int step)
    {
        const za::SizeT i = at(line, texel);
        sum[i + 1]        = sum[i] + za::clamp(step, -stepMost, stepMost);
        up[i + 1]         = up[i] + (step >= stepUp ? 1 : 0);
        down[i + 1]       = down[i] + (step <= -stepUp ? 1 : 0);
    }

    // The mean step out of the glass over texels from..to of `line` (`outward` 1: brighter further on); 0: no side.
    [[nodiscard]] float side(const int line, const int from, const int to, const int outward) const
    {
        const za::SizeT a = at(line, from), b = at(line, to);
        const float     n    = static_cast<float>(to - from);
        const int       some = outward > 0 ? up[b] - up[a] : down[b] - down[a];
        const float     mean = static_cast<float>((sum[b] - sum[a]) * outward) / n;
        return static_cast<float>(some) >= stepsUp * n && mean >= stepMean ? mean : 0.f;
    }
};

struct Found
{
    float                 worth{0.f};
    geomodtex::ScreenArea area;
};

[[nodiscard]] bool apart(const geomodtex::ScreenArea& a, const geomodtex::ScreenArea& b)
{
    return a.x1 <= b.x0 || b.x1 <= a.x0 || a.y1 <= b.y0 || b.y1 <= a.y0;
}

// A side's texels without its corners', which may be cut or round.
[[nodiscard]] int cornerOf(const int side)
{
    return za::min(3, side / 6);
}

} // namespace

void find(const int w, const int h, const za::U8* px, za::Vector<geomodtex::ScreenArea>& out)
{
    out.clear();
    if (w <= leastSide || h <= leastSide || w > mostSide || h > mostSide)
    {
        return;
    }
    const unsigned char* palette = VR_BasePalette();
    int                  light[256];
    for (int i = 0; i < 256; ++i)
    {
        const int b = za::max(palette[3 * i], za::max(palette[3 * i + 1], palette[3 * i + 2]));
        light[i]    = static_cast<int>(64.f * log2f(static_cast<float>(b) + 16.f));
    }
    const auto at = [&](const int x, const int y) { return light[px[y * w + x]]; };
    Steps      across, down; // (line x: between columns x - 1 and x; line y: between rows)
    across.begin(w, h);
    down.begin(h, w);
    for (int x = 1; x < w; ++x)
    {
        for (int y = 0; y < h; ++y)
        {
            across.add(x, y, at(x, y) - at(x - 1, y));
        }
    }
    for (int y = 1; y < h; ++y)
    {
        for (int x = 0; x < w; ++x)
        {
            down.add(y, x, at(x, y) - at(x, y - 1));
        }
    }

    za::Vector<Found> found;
    za::Vector<float> right(static_cast<za::SizeT>(w), 0.f);
    for (int y0 = 1; y0 < h - leastSide; ++y0)
    {
        for (int y1 = y0 + leastSide; y1 < h; ++y1)
        {
            const int tall = y1 - y0, a = y0 + cornerOf(tall), b = y1 - cornerOf(tall);
            for (int x = 1; x < w; ++x)
            {
                right[static_cast<za::SizeT>(x)] = across.side(x, a, b, 1);
            }
            for (int x0 = 1; x0 < w - leastSide; ++x0)
            {
                const float left = across.side(x0, a, b, -1);
                for (int x1 = x0 + leastSide; left > 0.f && x1 < w; ++x1)
                {
                    const int   wide = x1 - x0;
                    const float far  = right[static_cast<za::SizeT>(x1)];
                    if (far == 0.f || static_cast<float>(wide * tall) < leastArea * static_cast<float>(w * h) ||
                        wide > longest * tall || tall > longest * wide)
                    {
                        continue;
                    }
                    const int   c = x0 + cornerOf(wide), d = x1 - cornerOf(wide);
                    const float top = down.side(y0, c, d, -1), bottom = down.side(y1, c, d, 1);
                    if (top > 0.f && bottom > 0.f)
                    {
                        const float least = za::min(za::min(left, far), za::min(top, bottom));
                        const float mean  = (left + far + top + bottom) * 0.25f;
                        found.pushBack(Found{(least + mean) * 0.5f * powf(static_cast<float>(wide * tall), sizePower),
                                             geomodtex::ScreenArea{x0, y0, x1, y1, 0}});
                    }
                }
            }
        }
    }

    // (the best one, then each next best that touches none before it)
    float best = 0.f;
    while (true)
    {
        const Found* next = nullptr;
        for (const Found& f : found)
        {
            bool clear = f.worth >= best * nearBest && (!next || f.worth > next->worth);
            for (za::SizeT i = 0; clear && i < out.size(); ++i)
            {
                clear = apart(f.area, out[i]);
            }
            next = clear ? &f : next;
        }
        if (!next)
        {
            break;
        }
        best = out.empty() ? next->worth : best;
        out.pushBack(next->area);
        for (za::SizeT i = out.size() - 1; i > 0; --i) // (top to bottom, left to right)
        {
            const geomodtex::ScreenArea a = out[i - 1], b = out[i];
            if (a.y0 < b.y0 || (a.y0 == b.y0 && a.x0 <= b.x0))
            {
                break;
            }
            out[i - 1] = b;
            out[i]     = a;
        }
    }
}

} // namespace qvr::screenguess
