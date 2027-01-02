// vr_geomod_draw.cpp -- the carved world's boxes for the renderer (vr_geomod.hpp; DEFORMATION.md "Path 3"): inside a
// promoted box the world's own faces give way to the runtime brushes promoted from them, so the solid world's shaders
// discard the world's fragments there (shaders/world/holes_discard.glsl). The boxes' buffer is uploaded when
// they change (geomod::version) and bound before the world's draws (r_world.c) and the shadow casters' (vr_lighting.cpp).
// (Was the world holes' buffer, Path 2's spheres, before geomodflag removed them: the branch parked/worldholes.)

#include "q_types.h"
#include <math.h>
#include <string.h>
#include <glm/vec3.hpp>
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Container/Vector.hpp"
#include "vr_api_render.h"
#include "gl_model.h"
#include "render.h"
#include "vk/qvk.h"
#include "vr_geomod.hpp"
#include "vr_gfx.hpp"
#include "vr_mem.hpp"
#include "vr_profile.hpp"

namespace qvr::geomod
{
namespace
{

unsigned           uploaded = 0; // seat-shared: version of the boxes in the world buffer
gfx::StorageBuffer boxBuffer{};  // seat-shared: the world's QVK_VS_HOLES

const void* warmWorld = nullptr; // seat-shared: the world VR_GeomodHolesWarm last drew the holes' program early for
int         warmFrame = -1;      // seat-shared: ... in this frame (r_framecount: every view of it)

// geomodcap: the boxes' grid (QVR_WORLD_HOLES_DISCARD's): cells of cellSize units, hashed into `buckets` (a power of
// two), each listing the boxes that meet a cell hashed to it.
constexpr float       cellSize = 256.f;
constexpr za::U32     buckets  = 4096u;
[[nodiscard]] za::U32 cellHash(int x, int y, int z)
{
    return (static_cast<za::U32>(x) * 73856093u ^ static_cast<za::U32>(y) * 19349663u ^ static_cast<za::U32>(z) * 83492791u) &
           (buckets - 1u);
}

// A float's bits as the buffer's word (the shader's uintBitsToFloat; the lists' entries as floats, exact to 2^24).
[[nodiscard]] za::U32 floatBits(float f)
{
    za::U32 u = 0;
    memcpy(&u, &f, sizeof(u));
    return u;
}

// The upload (QVR_WORLD_HOLES_BUFFER's layout, std430, as words): the boxes' count, the buckets, the cells' inverse
// size and the lists' first vec4 (the vec4s start 16-aligned), then each box's lo and hi (a vec4 each), each bucket's
// first entry and count, the lists.
struct BoxUpload
{
    za::Vector<int>       cells;
    za::Vector<za::U32>   count, first, seen, words;
    za::Vector<glm::vec3> lo, hi;
};
mem::Scratch<BoxUpload> uploadScratch{"world holes"};

void uploadBoxes()
{
    QVR_PROFILE("world holes upload");
    const int   boxes   = boxCount();
    const float inv     = 1.f / cellSize;
    BoxUpload&  scratch = uploadScratch;
    auto&       cells   = scratch.cells;
    auto&       count   = scratch.count;
    auto&       first   = scratch.first;
    auto&       seen    = scratch.seen;
    auto&       words   = scratch.words;
    auto&       lo      = scratch.lo;
    auto&       hi      = scratch.hi;
    cells.resize(static_cast<za::SizeT>(boxes) * 6);
    count.assign(buckets, 0u);
    first.resize(buckets);
    lo.resize(static_cast<za::SizeT>(boxes));
    hi.resize(static_cast<za::SizeT>(boxes));
    // Shrunk by an eighth of a unit: the world's face overlaps the brush's own along the box's edge (no crack).
    const auto eachCell = [&](int i, auto&& f)
    {
        const int* c = &cells[static_cast<za::SizeT>(i) * 6];
        for (int x = c[0]; x <= c[3]; ++x)
        {
            for (int y = c[1]; y <= c[4]; ++y)
            {
                for (int z = c[2]; z <= c[5]; ++z)
                {
                    f(cellHash(x, y, z));
                }
            }
        }
    };
    seen.assign(buckets, 0xffffffffu); // (a box listed once in a bucket its cells share)
    for (int i = 0; i < boxes; ++i)
    {
        const za::SizeT k = static_cast<za::SizeT>(i);
        box(i, lo[k], hi[k]);
        lo[k] += glm::vec3{0.125f};
        hi[k] -= glm::vec3{0.125f};
        for (int a = 0; a < 3; ++a)
        {
            cells[k * 6 + static_cast<za::SizeT>(a)]     = static_cast<int>(floorf(lo[k][a] * inv));
            cells[k * 6 + 3 + static_cast<za::SizeT>(a)] = static_cast<int>(floorf(hi[k][a] * inv));
        }
        eachCell(i,
                 [&](za::U32 h)
        {
            count[h] += seen[h] != static_cast<za::U32>(i) ? 1u : 0u;
            seen[h] = static_cast<za::U32>(i);
        });
    }
    za::U32 entries = 0;
    for (za::U32 h = 0; h < buckets; ++h)
    {
        first[h] = entries;
        entries += count[h];
        count[h] = 0;
    }
    const za::U32 listAt = 2u * static_cast<za::U32>(boxes) + buckets; // (the lists' first vec4)
    words.assign(4 + 4 * static_cast<za::SizeT>(listAt + (entries + 3u) / 4u), 0u);
    words[0] = static_cast<za::U32>(boxes);
    words[1] = buckets;
    words[2] = floatBits(inv);
    words[3] = listAt;
    seen.assign(buckets, 0xffffffffu);
    for (int i = 0; i < boxes; ++i)
    {
        const za::SizeT k = static_cast<za::SizeT>(i);
        za::U32*        d = &words[4 + 8 * k];
        for (int a = 0; a < 3; ++a)
        {
            d[a]     = floatBits(lo[k][a]);
            d[4 + a] = floatBits(hi[k][a]);
        }
        eachCell(i,
                 [&](za::U32 h)
        {
            if (seen[h] != static_cast<za::U32>(i))
            {
                seen[h] = static_cast<za::U32>(i);
                words[4 + 4 * static_cast<za::SizeT>(listAt) + first[h] + count[h]++] = floatBits(static_cast<float>(i));
            }
        });
    }
    for (za::U32 h = 0; h < buckets; ++h)
    {
        za::U32* d = &words[4 + 4 * static_cast<za::SizeT>(2u * static_cast<za::U32>(boxes) + h)];
        d[0]       = floatBits(static_cast<float>(first[h]));
        d[1]       = floatBits(static_cast<float>(count[h]));
    }
    // Retain spare capacity. gfx retires the old allocation on growth or if
    // this frame already handed the previous version to a shadow or eye draw.
    gfx::upload(boxBuffer, words.data(), words.size() * sizeof(za::U32));
}

} // namespace
} // namespace qvr::geomod

// World and shadow draws share the same grid of carved boxes. Never retain a range past this version.
extern "C" qvk_range VR_GeomodBoxes(void)
{
    using namespace qvr::geomod;
    if (!boxCount())
    {
        if (boxBuffer.size)
        {
            qvr::gfx::destroy(boxBuffer);
        }
        return {};
    }
    if (version() != uploaded || !boxBuffer.size)
    {
        uploaded = version();
        uploadBoxes();
    }
    return qvr::gfx::range(boxBuffer);
}

// ... how many boxes there are (r_world.c: the pre-pass's program, while any are; the shadows' discard).
extern "C" int VR_GeomodBoxesCount(void)
{
    return qvr::geomod::boxCount();
}

// Use the holes pipeline on the first frame of a destructible map, before the first crater.
extern "C" int VR_GeomodHolesWarm(const void* world, int frame)
{
    using namespace qvr::geomod;
    if (!enabled() || !world)
    {
        return 0;
    }
    if (warmWorld != world)
    {
        warmWorld = world;
        warmFrame = frame;
    }
    return warmFrame == frame ? 1 : 0;
}

// ... a static brush entity drawn as the world's own faces are inside them (geomodents; vr_geomod.hpp).
extern "C" int VR_GeomodCarvedBModel(const entity_t* e)
{
    return qvr::geomod::boxCount() > 0 && e && e->model &&
                   qvr::geomod::carvedModelDrawn(e->model, e->origin, e->angles, e->frame, e->alpha)
               ? 1
               : 0;
}
