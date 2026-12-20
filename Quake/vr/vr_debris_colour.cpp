#include "q_types.h"
#include "common.h"
#include "bspfile.h"
#include "progs.h"
#include "gl_model.h"
#include "vr_palette.h"
#include "vr_mem.hpp"
#include "vr_brush_materials.hpp"
#include "vr_debris.hpp"
#include "vr_debris_colour.hpp"
#include "Zancle/Math/Cbrt.hpp"
#include "Zancle/Math/Pow.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Container/AnkerlUnorderedDense.hpp"
namespace qvr::debris
{
// sRGB (0..255) to OKLab: distances there follow what the eye sees.
[[nodiscard]] glm::vec3 okLab(const glm::vec3& rgb)
{
    const auto lin = [](float c)
    {
        c /= 255.f;
        return c <= 0.04045f ? c / 12.92f : za::pow((c + 0.055f) / 1.055f, 2.4f);
    };
    const float r = lin(rgb.r), g = lin(rgb.g), b = lin(rgb.b);
    const float l = za::cbrt(0.4122214708f * r + 0.5363325363f * g + 0.0514459929f * b);
    const float m = za::cbrt(0.2119034982f * r + 0.6806995451f * g + 0.1073969566f * b);
    const float s = za::cbrt(0.0883024619f * r + 0.2817188376f * g + 0.6299787005f * b);
    return {0.2104542553f * l + 0.7936177850f * m - 0.0040720468f * s,
            1.9779984951f * l - 2.4285922050f * m + 0.4505937099f * s,
            0.0259040371f * l + 0.7827717662f * m - 0.8086757660f * s};
}

namespace
{
// The map's textures' average colours, by texture: pointers into the hunk, so released with it at every map
// change (the check it replaces, the world model's pointer, kept them across a reload of the same map, whose model
// keeps its slot while its textures are made anew).
struct DebrisCache
{
    ankerl::unordered_dense::map<const texture_t*, glm::vec3> textureLab;
    auto                                                      members()
    {
        return qvr::mem::list(textureLab);
    }
};
mem::Cache<DebrisCache> cache{"debris", mem::MapChange | mem::GameDirChange};

} // namespace
// A texture's average colour (OKLab), from its pixels (the BSP's own: QRP's replacements keep their hue).
[[nodiscard]] glm::vec3 colourOf(const texture_t* t)
{
    if (!t)
    {
        return glm::vec3{0.4f, 0.f, 0.f};
    }
    if (auto it = cache.textureLab.find(t); it != cache.textureLab.end())
    {
        return it->second;
    }
    glm::vec3      sum{0.f};
    const unsigned n       = t->width * t->height;
    const byte*    px      = reinterpret_cast<const byte*>(t + 1);
    const unsigned step    = za::max(1u, n / 4096u);
    unsigned       count   = 0;
    const auto*    palette = VR_BasePalette();
    for (unsigned i = 0; i < n; i += step, count++)
    {
        sum += paletteRgb(palette, px[i]);
    }
    glm::vec3 mean = count ? sum / static_cast<float>(count) : glm::vec3{80.f};
    // A listen host can match cosmetic skins to its edited textures. The map pixels
    // and mounted palette suffice on a dedicated host. Neither changes placement.
    if (const auto* view = brushes::materialView())
        mean = view->tint(t, mean);
    const glm::vec3 lab = okLab(mean);
    cache.textureLab.emplace(t, lab);
    return lab;
}

void forgetColours()
{
    cache.textureLab.clear();
}

} // namespace qvr::debris
