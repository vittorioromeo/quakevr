// vr_tonemap.cpp -- the eyes' tone curve, colour grade and last dither (see shaders/common/tone.glsl).

#include "vr_tonemap.hpp"
#include "q_types.h"
#include "vr_bullettime.hpp"
#include "cvars/vr_cvars_misc_c.hpp"
#include "cvars/vr_cvars_misc_d.hpp"
#include "cvars/vr_cvars_misc_e.hpp"
#include "cvars/vr_cvars_misc_g.hpp"
#include "cvars/vr_cvars_misc_t.hpp"
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include "common.h"
#include "zone.h"
#include "cvar.h"
#include "console.h"
#include "client.h"
#include "image.h"
#include "host.h"
#include "keys.h"
#include "qvk_programs.h"
#include "r_passes.h"
#include "vr_bloom.hpp"
#include "vr_flatlook.hpp"
#include "vr_flatplay.hpp"
#include "vr_glutil.hpp"
#include "vr_input.hpp"
#include "vr_stereo.hpp"
#include "tunables/vr_tunables_misc_d.hpp"
#include "vr_visor.hpp"

#include "Zancle/Base/Memcpy.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Clamp.hpp"

#include "vr_api_render.h"


namespace qvr::tonemap
{
namespace
{

// The curve's knee, white point and the float scene's top: vr_tonemap.hpp (flat-screen tone mapping shares them).

// The grades: quakevr/gfx/vr/grade_<name>.png (Misc/quakevr/make_grades.py), loaded when first used.
struct Grade
{
    const char* name;
    qvk_image   table;
    bool        failed;
};
Grade grades[] = {{"film", {}, false}, {"cold", {}, false}, {"warm", {}, false}, {"moss", {}, false}, {"violet", {}, false}};
enum GradeIndex
{
    Film,
    Cold,
    Warm,
    Moss,
    Violet
};

// vr_grade 4: by episode (the map's name: e1m* ... e4m*), others (start, end, mission packs, mods) Quake VR's.
[[nodiscard]] int episodeGrade()
{
    const char* m = cl.mapname;
    if (m[0] == 'e' && m[1] >= '1' && m[1] <= '4' && m[2] == 'm')
    {
        constexpr int byEpisode[] = {Cold, Moss, Warm, Violet};
        return byEpisode[m[1] - '1'];
    }
    return Film;
}

[[nodiscard]] qvk_image gradeTable(Grade& g)
{
    if (g.table.id || g.failed)
    {
        return g.table;
    }
    const int      mark = Hunk_LowMark();
    int            w = 0, h = 0;
    enum srcformat fmt;
    const byte*    data = Image_LoadImage(va("gfx/vr/grade_%s", g.name), &w, &h, &fmt);
    if (!data || h < 2 || w != h * h)
    {
        Hunk_FreeToLowMark(mark);
        Con_Warning("VR: colour grade gfx/vr/grade_%s.png missing or not an N*N x N strip\n", g.name);
        g.failed = true;
        return {};
    }
    const int n = h;
    const qvk_image_desc
        d{.name = va("vr grade %s", g.name), .format = QVK_RGBA8, .kind = QVK_3D, .width = n, .height = n, .depth = n};
    g.table = qvk_image_create(&d);
    // The strip's texel (x = b * n + r, y = g) is the table's (r, g, b): its slice b the strip's square b.
    for (int b = 0; b < n; b++)
    {
        qvk_image_write(g.table, 0, b, qvk_rect{0, 0, n, n}, data + static_cast<za::SizeT>(b) * n * 4, w * 4);
    }
    Hunk_FreeToLowMark(mark);
    return g.table;
}

[[nodiscard]] bool gradeOn()
{
    const int choice = static_cast<int>(vr_grade.value);
    return choice >= 1 && choice <= 4 && vr_grade_strength.value > 0.f;
}

} // namespace

bool active()
{
    return vr_tonemap.value > 0.f;
}

qvk_format sceneImageFormat()
{
    // The cheaper packed format must support the scene's scaled copies too (haze, upscaling).
    return !active() ? QVK_RGB10A2 : vr_tonemap.value >= 2.f && qvk_device()->rg11_blit ? QVK_RG11B10F : QVK_RGBA16F;
}

glm::vec4 toneOf(qvk_tex& grade)
{
    glm::vec4 p{active() ? za::clamp(vr_exposure.value, 0.1f, 4.f) : 0.f, knee, white, 0.f};
    grade = 0;
    if (gradeOn())
    {
        constexpr int   byChoice[] = {Film, Cold, Warm};
        const int       choice     = static_cast<int>(vr_grade.value);
        const qvk_image table      = gradeTable(grades[choice == 4 ? episodeGrade() : byChoice[choice - 1]]);
        if (table.id)
        {
            grade = qvk_sample(table, QVK_LINEAR);
            p.w   = za::clamp(vr_grade_strength.value, 0.f, 1.f);
        }
    }
    return p;
}

bool postInScene()
{
    // The scene's shaders roll the world's, the liquids' and the models' colours off at exposure 1 (the particles and
    // sprites aren't scaled); the headset's gamma and contrast are the post-process's alone; the rest the finish's.
    return vr_exposure.value == 1.f && vr_gamma.value == 1.f && vr_contrast.value == 1.f;
}

bool finishWanted()
{
    const bool dither = vr_dither.value > 0.f && vr_dither_in_scene.value <= 0.f;
    return gradeOn() || dither || bullettime::look().strength > 0.f || input::comfortVignette() > 0.f;
}

namespace
{

// Whose noise the eyes' dither is: the shaders add, times the noise's steps, `right` (1: the right eye's own), `both`
// (1: of a pass of both eyes, the second's own) and `offset` (the frame's, 0: fixed).
struct DitherSeed
{
    float right = 0.f, both = 0.f, offset = 0.f;
};

[[nodiscard]] DitherSeed ditherSeed(int eye, int eyes)
{
    const int  mode = static_cast<int>(vr_dither.value);
    const bool own  = mode != 3; // (each eye its own: unrelated, so they don't fuse into a layer)
    return {own && eyes < 2 && eye == 1 ? 1.f : 0.f,
            own && eyes == 2 ? 1.f : 0.f,
            mode == 2 ? static_cast<float>(host_framecount % 64) : 0.f};
}

void put(float (&to)[4], float x, float y, float z, float w)
{
    to[0] = x;
    to[1] = y;
    to[2] = z;
    to[3] = w;
}

template <typename Block>
void putSlowLook(Block& b, const bullettime::Look& slow, float comfortVignette)
{
    put(b.SlowLook, slow.strength, slow.desaturate, slow.vignette, comfortVignette);
    b.SlowTint[0] = slow.tint.x;
    b.SlowTint[1] = slow.tint.y;
    b.SlowTint[2] = slow.tint.z;
}

// What an eye's last pass does to its colours besides the headset's gamma and contrast: post/grade_dither.glsl's part
// of the block, the same in the post-process and in the finish that reads the tile, and the tone curve.
template <typename Block>
void putEye(Block& b, const r_view_t& v)
{
    const glm::vec4  tone = toneOf(b.GradeLUT_);
    const DitherSeed seed = ditherSeed(v.eye, v.eyes);
    put(b.Tone, tone.x, tone.y, tone.z, tone.w);
    put(b.Dither, vr_dither.value > 0.f ? 1.f / 255.f : 0.f, seed.right, seed.offset, seed.both);
    putSlowLook(b, bullettime::look(), input::comfortVignette()); // (the eyes only: not the spectator camera)
}

// Flatscreen play's window needs the post-process pass while bullet time's look is on (GL_NeedsPostprocess).
// The look is a whole-window pass: with the menu or the console up it would tint them too, so it waits (flat single
// player and every splitscreen tile alike; the headset's panels are drawn after the eyes' post-process: unaffected).
[[nodiscard]] bool flatLookWanted()
{
    return flatplay::active() && key_dest != key_menu && key_dest != key_console && bullettime::look().strength > 0.f;
}

// Over an eye's colours in the tile: r_passes.c's step 3 of the direct path.
constexpr qvk_state finishState{.program = QVK_TILE_GRADE,
                                .vertex  = QVK_V_NONE,
                                .cull    = QVK_CULL_NONE,
                                .flags   = QVK_FULL_RATE}; // (each pixel its own: the scene's edges)

} // namespace
} // namespace qvr::tonemap

using namespace qvr;

extern "C" float VR_SceneTone(void)
{
    if (stereo::isRenderingEye())
    {
        // Drawn straight into the eye's 8-bit image (stereo::directEye): no post-process, so the world, the liquids and
        // the models roll their colours off with the curve themselves (negative: the exposure; QvrSceneTone,
        // common/scene_tone.glsl).
        if (stereo::directEye() && tonemap::active() && !tonemap::curveInFinish)
        {
            return -za::clamp(vr_exposure.value, 0.1f, 4.f);
        }
        return tonemap::active() ? tonemap::sceneMax : 1.f;
    }
    return flatlook::floatScene() ? tonemap::sceneMax : 1.f; // flat-screen tone mapping (vr_flat_tonemap)
}

extern "C" float VR_SceneDither(float dither)
{
    // (the eyes' post-process dithers into the 8-bit image. Drawn straight into it (vr_dither_in_scene; qeye): the
    // scene's shaders add the same noise themselves (QvrScreenDither, common/noise.glsl), so the finish need not run
    // for it alone: negative, -1 - its seed; else the finish dithers. Called only without the software look, softemu.)
    if (!stereo::isRenderingEye() || vr_dither.value <= 0.f)
    {
        return dither;
    }
    tonemap::sceneDithered = stereo::directEye() && !tonemap::curveInFinish && vr_dither_in_scene.value > 0.f;
    if (!tonemap::sceneDithered)
    {
        return 0.f;
    }
    const tonemap::DitherSeed seed = tonemap::ditherSeed(stereo::eye(), VR_StereoSinglePhase() == 1 ? 2 : 1);
    return -1.f - (seed.right + 2.f * seed.both + 4.f * seed.offset);
}

extern "C" int VR_FlatBulletTimeLook(void)
{
    return tonemap::flatLookWanted() ? 1 : 0;
}

// The fields of VR_PostDraw's block that are the tone curve's, the grade's, the dither's, bullet time's and the glow's:
// an eye's, or flatscreen play's window's. The rest of the block stays zero.
extern "C" void VR_PostTone(void* block, const r_view_t* v)
{
    qvk_block_postprocess& b = *static_cast<qvk_block_postprocess*>(block);
    if (v->kind == R_VIEW_EYE)
    {
        tonemap::putEye(b, *v);
        if (v->bloom.id)
        {
            const glm::vec4 map = bloom::map(v->bloom, v->width, v->height);
            tonemap::put(b.BloomMap, map.x, map.y, map.z, map.w);
            b.BloomTexture_ = qvk_sample(v->bloom, QVK_LINEAR);
            b.BloomStrength = 1.f; // (the strength in it: vr_bloom.cpp)
        }
        return;
    }
    // Flatscreen play's graded view (vr_flatlook.cpp) dithered into the 8-bit window as the eyes are (vr_dither; fixed)
    b.Dither[0] = flatlook::active() && vr_dither.value > 0.f ? 1.f / 255.f : 0.f;
    if (!tonemap::flatLookWanted())
    {
        return;
    }
    // flatscreen play: the window gets bullet time's look, the same tunables and easing as the eyes
    tonemap::putSlowLook(b, bullettime::look(), 0.f);
    // The visor's panels keep their colours (vr_flat_visor_no_bt_tint): its layer's alpha leaves them alone.
    glm::vec4 rect{0.f};
    b.VisorMask_ = visor::tintMask(rect);
    tonemap::put(b.VisorRect, rect.x, rect.y, b.VisorMask_ ? rect.z : 0.f, rect.w);
}

// The direct path's last step: each pixel read where the scene left it, in the tile. The scene drawn into the headset's
// own image: what tonemap::finishWanted lists, over it, nothing when none of it is on. Into a float image in the tile
// (R_TARGET_TILE): always, the only thing that writes the headset's image, the tone curve too.
extern "C" void VR_Finish_Draw(qvk_cmd* c, const r_view_t* v)
{
    const bool own = v->scene.id != v->output.id;
    if (!own && !tonemap::finishWanted())
    {
        return;
    }
    qvk_block_tile_grade b{.PostView = {static_cast<float>(v->width),
                                        static_cast<float>(v->height),
                                        static_cast<float>(v->area.x),
                                        0.f}}; // (rows count from the part's own: R_EyesBlockFlipped)
    tonemap::putEye(b, *v);
    if (!own)
    {
        b.Tone[0] = 0.f; // (the scene's shaders rolled their colours off: VR_SceneTone)
    }
    if (tonemap::sceneDithered)
    {
        b.Dither[0] = 0.f;
    }
    gfx::fullscreen(c, tonemap::finishState, b);
}
