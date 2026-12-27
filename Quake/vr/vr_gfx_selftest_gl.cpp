// vr_gfx_selftest_gl.cpp -- see vr_gfx_selftest.hpp: the page's target and view on the renderer's core.

#include "vr_gfx_selftest.hpp"

#include "console.h"
#include "glquake.h"
#include "r_passes.h"
#include "sys.h"
#include "vr_device.hpp"
#include "vr_geom.hpp"
#include "vr_gfx.hpp"

#include "Zancle/Base/Memcpy.hpp"

namespace qvr::gfx::selftest
{
namespace
{

struct Page
{
    qvk_image color{}, depth{};
    qvk_cmd*  c{nullptr};
    r_view_t  view{}; // the page as a view: gfx:: takes the scene's transform and camera from it
    View      before; // what endPage puts back
};
mem::Device<Page> page;

[[nodiscard]] qvk_image makeImage(const char* name, qvk_format format, int width, int height)
{
    const qvk_image_desc desc{.name = name, .format = format, .width = width, .height = height, .use = QVK_DRAWN | QVK_COPIED};
    return qvk_image_create(&desc);
}

} // namespace

void whenDrawing(void (*draw)())
{
    // A frame is always being recorded, so at once. A pipeline met for the first time leaves its draws out until it is
    // made: waited for, and the page drawn again over itself.
    draw();
    for (int again = 0; again < 3 && qvk_pipelines_left() > 0; again++)
    {
        const double until = Sys_DoubleTime() + 20.0;
        while (qvk_pipelines_left() > 0 && Sys_DoubleTime() < until)
        {
            Sys_Sleep(1);
        }
        draw();
    }
    if (const int left = qvk_pipelines_left())
    {
        Con_Printf("%s: FAIL %d pipelines are not made, their draws are missing\n", pageName, left);
    }

    // The canvas and page use WINDOW. Finish their round before the eyes submit through VIEWS.
    qvk_submit(QVK_WINDOW);
}

Texture distancesTexture(int width, int height, const float* red, const char* label)
{
    // (An array of one layer: the scene's distances have a layer an eye.)
    const qvk_image_desc desc{.name   = label,
                              .format = QVK_R32F,
                              .kind   = QVK_2D_ARRAY,
                              .width  = width,
                              .height = height,
                              .layers = 1,
                              .use    = QVK_COPIED};
    const qvk_image      image = qvk_image_create(&desc);
    qvk_image_write(image, 0, 0, {0, 0, width, height}, red, width * static_cast<int>(sizeof(float)));
    return adoptImage(image, QVK_NEAREST);
}

bool beginPage(int width, int height, const glm::vec4& clear)
{
    View& before = page.before;
    ZA_MEMCPY(&before.viewProjection[0][0], r_matviewproj, sizeof(before.viewProjection));
    ZA_MEMCPY(&before.fog[0], r_framedata.fogdata, sizeof(before.fog));
    before.tone = r_framedata.scenetone[0];
    sceneCamera(before.eye, before.right, before.up);

    const qvk_image_desc* const is = qvk_image_info(page.color);
    if (!page.color.id || is->width != width || is->height != height)
    {
        qvk_image_destroy(&page.color);
        qvk_image_destroy(&page.depth);
        page.color = makeImage(pageName, QVK_RGBA8, width, height);
        page.depth = makeImage("vr_gfx_selftest depth", QVK_D24_S8, width, height);
    }
    page.view         = {};
    page.view.eyes    = 1;
    page.view.width   = width;
    page.view.height  = height;
    page.view.samples = 1;
    page.view.area    = {0, 0, width, height};
    page.view.stream  = QVK_WINDOW; // (after its canvas, which is drawn there)
    page.view.scene = page.view.composite = page.color;
    page.view.zbuffer = page.view.depth1x = page.depth;

    qvk_pass pass{};
    pass.name           = pageName;
    pass.color[0].image = page.color;
    pass.color[0].load  = QVK_CLEAR;
    ZA_MEMCPY(pass.color[0].clear, &clear[0], sizeof(pass.color[0].clear));
    pass.depth.image = page.depth;
    pass.depth.load  = QVK_CLEAR; // (to 0, the farthest)
    page.c           = R_BeginPass(QVK_WINDOW, &pass, 1, &page.view);
    if (!page.c)
    {
        Con_Printf("%s: FAIL no pass can begin here\n", pageName);
        return false;
    }
    qvk_set_view(page.c, &page.view.set);
    return true;
}

void setView(const View& view)
{
    ZA_MEMCPY(page.view.viewproj[0], &view.viewProjection[0][0], sizeof(view.viewProjection));
    geom::store(view.eye, page.view.origin[0]);
    geom::store(view.eye, page.view.middle);
    geom::store(view.right, page.view.axes[1]);
    geom::store(view.up, page.view.axes[2]);
    // The engine's own of the scene, which the fog and what is gathered are taken from.
    ZA_MEMCPY(r_matviewproj, &view.viewProjection[0][0], sizeof(view.viewProjection));
    ZA_MEMCPY(r_framedata.fogdata, &view.fog[0], sizeof(view.fog));
    r_framedata.scenetone[0] = view.tone;
    geom::store(view.eye, r_refdef.vieworg);
    geom::store(view.right, vright);
    geom::store(view.up, vup);
}

void endPage()
{
    R_EndPass(page.c);
    page.c = nullptr;
    setView(page.before);
}

} // namespace qvr::gfx::selftest
