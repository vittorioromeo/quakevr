// vr_amb_motes.cpp -- dust motes and ash in the light, on the GPU (vr_amb_motes.hpp).

#include "vr_amb_motes.hpp"

#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"

#include <glm/geometric.hpp>

#include "client.h"
#include "console.h"
#include "glquake.h"
#include "host.h"
#include "sys.h"

#include "cvars/vr_cvars_grass.hpp"
#include "cvars/vr_cvars_misc_a.hpp"
#include "tunables/vr_tunables_amb.hpp"
#include "vr_gfx.hpp"
#include "vr_glutil.hpp"
#include "vr_profile.hpp"

namespace qvr::ambshafts::motes
{
namespace
{

// vr_amb_motes 1..3: the most motes a view, the most in one volume.
constexpr int   LEVEL_TOTAL[4]      = {0, 600, 1600, 4000};
constexpr int   LEVEL_PER_VOLUME[4] = {0, 120, 320, 800};
constexpr float BOX_UNIT            = 64.f * 64.f * 64.f;
constexpr float MOTES_PER_BOX       = 26.f; // in a 64-unit cube of lit air, at density 1
constexpr int   MIN_PER_VOLUME      = 6;

struct MotesState
{
    int  drawn{0}, draws{0}, ash{0};
    char line[160]{};
};
MotesState motesState; // seat-shared: the last view's counts

} // namespace

void init()
{
}

void shutdown()
{
}

void idle()
{
    motesState.drawn = motesState.draws = motesState.ash = 0;
}

void draw(const za::Span<const Volume> volumes)
{
    const int lvl = za::clamp(static_cast<int>(vr_amb_motes.value), 0, 3);
    idle();
    if (lvl == 0 || volumes.size() == 0 || vr_amb_motes_density.value <= 0.f)
    {
        return;
    }
    if (!glprogs.amb_motes) // (gl_shaders.c's: its multiview twin made and checked with the others)
    {
        return;
    }
    QVR_GPU_PROFILE("amb motes");
    const float speed = za::max(0.f, vr_amb_motes_speed.value);
    const float wind  = za::clamp(vr_grass_wind.value, 0.f, 2.5f);
    // (the grass's wind sways the blades; the dust drifts slowly with it, and settles)
    const glm::vec3 drift = glm::vec3{2.2f, 0.9f, 0.f} * (wind * speed) + glm::vec3{0.f, 0.f, -0.35f * speed};

    GL_UseProgram(glprogs.amb_motes);
    GL_Uniform4fFunc(1, r_framedata.eyepos[0], r_framedata.eyepos[1], r_framedata.eyepos[2], static_cast<float>(cl.time));
    GL_Uniform4fFunc(2,
                     za::max(0.01f, vr_amb_motes_size.value),
                     za::max(0.f, vr_amb_motes_bright.value),
                     za::clamp(vr_amb_motes_twinkle.value, 0.f, 1.f),
                     za::clamp(vr_amb_motes_distance.value, 32.f, 8192.f));
    GL_Uniform4fFunc(7, drift.x, drift.y, drift.z, 3.f * za::min(1.f, speed));
    GL_SetState(GLS_BLEND_ALPHA | GLS_NO_ZWRITE | GLS_CULL_NONE | GLS_ATTRIBS(0));
    glBlendFunc(GL_ONE, GL_ONE_MINUS_SRC_ALPHA);

    const float ashOn   = vr_amb_motes_ash.value != 0.f ? za::clamp(vr_amb_motes_ash_share.value, 0.f, 1.f) : 0.f;
    int         left    = LEVEL_TOTAL[lvl];
    const float density = za::max(0.f, vr_amb_motes_density.value);
    for (const Volume& v : volumes)
    {
        if (left <= 0)
        {
            break;
        }
        const float box   = v.length * (2.f * v.radius) * (2.f * v.radius) / BOX_UNIT;
        const float share = v.kind == VolumeKind::Cone ? 1.4f : 1.f;
        const int   want  = za::clamp(static_cast<int>(box * MOTES_PER_BOX * share * density),
                                      MIN_PER_VOLUME,
                                      LEVEL_PER_VOLUME[lvl]);
        const int   n     = za::min(want, left);
        // An explosion's site is all ash (ash off: none).
        const float ash = v.hot > 0.f
                              ? (v.kind == VolumeKind::Sphere && v.rise < 0.f ? (ashOn > 0.f ? 0.9f : -1.f) : ashOn * v.hot)
                              : 0.f;
        if (ash < 0.f)
        {
            continue;
        }
        GL_Uniform4fFunc(3, v.base.x, v.base.y, v.base.z, static_cast<float>(v.kind));
        GL_Uniform4fFunc(4, v.axis.x, v.axis.y, v.axis.z, v.length);
        GL_Uniform4fFunc(5, v.color.x, v.color.y, v.color.z, v.radius);
        GL_Uniform4fFunc(6, static_cast<float>(v.seed & 0xFFFFFFu), ash, v.rise, v.fade);
        GL_DrawArraysInstancedFunc(GL_TRIANGLES, 0, 6, n);
        left -= n;
        motesState.drawn += n;
        motesState.ash += static_cast<int>(static_cast<float>(n) * ash);
        motesState.draws++;
    }
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA); // (what GLS_BLEND_ALPHA expects)
}

int lastDrawn()
{
    return motesState.drawn;
}

int lastDraws()
{
    return motesState.draws;
}

int lastAsh()
{
    return motesState.ash;
}

const char* statsLine()
{
    q_snprintf(motesState.line,
               sizeof(motesState.line),
               "Motes: %d drawn (%d ash) in %d draws, of %d at most",
               motesState.drawn,
               motesState.ash,
               motesState.draws,
               LEVEL_TOTAL[za::clamp(static_cast<int>(vr_amb_motes.value), 0, 3)]);
    return motesState.line;
}

} // namespace qvr::ambshafts::motes
