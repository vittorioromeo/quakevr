// vr_geomod_draw.cpp -- the carved world's boxes for the renderer (vr_geomod.hpp; DEFORMATION.md "Path 3"): inside a
// promoted box the world's own faces give way to the runtime brushes promoted from them, so the solid world's shaders
// discard the world's fragments there (QVR_WORLD_HOLES_DISCARD, vr_glsl_surface.h). The boxes' buffer is uploaded when
// they change (geomod::version) and bound before the world's draws (r_world.c) and the shadow casters' (vr_lighting.cpp).
// (Was the world holes' buffer, Path 2's spheres, before geomodflag removed them: the branch parked/worldholes.)

#include "q_types.h"
#include <glm/vec3.hpp>
#include "vr_api_render.h"
#include "gl_model.h"
#include "render.h"
#include "vr_gfx.hpp"
#include "vr_geomod.hpp"

namespace qvr::geomod
{
namespace
{

// Binding 11: the alias shaders' PoseFracBuffer is the slot's other reader, bound for the models' draws after the
// world's (the same sharing as the recolour masks' 4 and the decals'); the world's path never binds it -- 7 is the
// gather's remap (r_world.c), the array items and the casters' FaceBuffer.
constexpr unsigned boxBinding = 11;

unsigned           uploaded = 0; // seat-shared: the one world buffer's state (the boxes' version it holds; 0: none)
gfx::StorageBuffer boxBuffer;    // seat-shared: the one world buffer (one GL context)

// The upload's staging (QVR_WORLD_HOLES_BUFFER's layout, std430): the boxes' count and three pads (the vec4s start
// 16-aligned), then each box's lo and hi (a vec4 each).
struct Upload
{
    unsigned header[4];
    float    data[8 * maxBoxes];
};

void uploadBoxes()
{
    Upload    u{};
    const int boxes = boxCount();
    u.header[0]     = static_cast<unsigned>(boxes);
    // Shrunk by an eighth of a unit: the world's face overlaps the brush's own along the box's edge (no crack).
    for (int i = 0; i < boxes; ++i)
    {
        glm::vec3 lo{}, hi{};
        box(i, lo, hi);
        float* d = &u.data[8 * i];
        d[0]     = lo.x + 0.125f;
        d[1]     = lo.y + 0.125f;
        d[2]     = lo.z + 0.125f;
        d[4]     = hi.x - 0.125f;
        d[5]     = hi.y - 0.125f;
        d[6]     = hi.z - 0.125f;
    }
    gfx::upload(boxBuffer, &u, sizeof(u.header) + static_cast<za::SizeT>(8 * boxes) * sizeof(u.data[0]));
}

} // namespace
} // namespace qvr::geomod

// The renderer's bridge (vr_api_render.h): the boxes' buffer on binding 11, uploaded when they changed. Main thread.
extern "C" void VR_GeomodBoxesBind(void)
{
    using namespace qvr::geomod;
    if (version() != uploaded)
    {
        uploaded = version();
        uploadBoxes();
    }
    qvr::gfx::bindStorage(boxBinding, boxBuffer);
}

// ... how many boxes there are (r_world.c: the pre-pass's program, while any are; the shadows' discard).
extern "C" int VR_GeomodBoxesCount(void)
{
    return qvr::geomod::boxCount();
}

// ... a static brush entity drawn as the world's own faces are inside them (geomodents; vr_geomod.hpp).
extern "C" int VR_GeomodCarvedBModel(const entity_t* e)
{
    return qvr::geomod::boxCount() > 0 && e && e->model &&
                   qvr::geomod::carvedModelDrawn(e->model, e->origin, e->angles, e->frame, e->alpha)
               ? 1
               : 0;
}
