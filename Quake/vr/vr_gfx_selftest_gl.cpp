// vr_gfx_selftest_gl.cpp -- see vr_gfx_selftest.hpp: the page's target and view under OpenGL.

#include "vr_gfx_selftest.hpp"

#include "console.h"
#include "glquake.h"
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
    GLuint color{0}, depth{0}, fbo{0};
    int    width{0}, height{0};
    GLuint boundBefore{0}; // what endPage puts back
    GLint  viewportBefore[4]{};
    View   viewBefore;
};
mem::Device<Page> page;

[[nodiscard]] GLuint makeTexture(GLenum format, int width, int height, const char* label)
{
    GLuint tex = 0;
    glGenTextures(1, &tex);
    GL_BindNative(GL_TEXTURE0, GL_TEXTURE_2D, tex);
    GL_TexStorage2DFunc(GL_TEXTURE_2D, 1, format, width, height);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    GL_ObjectLabelFunc(GL_TEXTURE, tex, -1, label);
    return tex;
}

} // namespace

void whenDrawing(void (*draw)())
{
    // Between two frames the buffer that GL_Upload writes into is the next one's already, and the GPU may still read it
    // for an older frame (written over there, it hung now and then): waited for here as a frame's beginning does.
    GL_AcquireFrameResources();
    draw();
}

Texture distancesTexture(int width, int height, const float* red, const char* label)
{
    const GLuint tex = makeTexture(GL_R32F, width, height, label);
    glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, width, height, GL_RED, GL_FLOAT, red);
    return tex;
}

bool beginPage(int width, int height, const glm::vec4& clear)
{
    if (!gl_clipcontrol_able)
    {
        Con_Printf("%s: FAIL needs reversed Z (glClipControl)\n", pageName);
        return false;
    }
    page.boundBefore = GL_BoundDrawFramebuffer();
    glGetIntegerv(GL_VIEWPORT, page.viewportBefore);
    View& before = page.viewBefore;
    ZA_MEMCPY(&before.viewProjection[0][0], r_matviewproj, sizeof(before.viewProjection));
    ZA_MEMCPY(&before.fog[0], r_framedata.fogdata, sizeof(before.fog));
    before.tone = r_framedata.scenetone[0];
    sceneCamera(before.eye, before.right, before.up);
    if (!page.fbo || page.width != width || page.height != height)
    {
        if (page.fbo)
        {
            GL_DeleteNativeTexture(page.color);
            GL_DeleteNativeTexture(page.depth);
            GL_DeleteFramebuffersFunc(1, &page.fbo);
        }
        page.color  = makeTexture(GL_RGBA8, width, height, pageName);
        page.depth  = makeTexture(GL_DEPTH24_STENCIL8, width, height, "vr_gfx_selftest depth");
        page.width  = width;
        page.height = height;
        GL_GenFramebuffersFunc(1, &page.fbo);
        GL_BindFramebufferFunc(GL_FRAMEBUFFER, page.fbo);
        GL_ObjectLabelFunc(GL_FRAMEBUFFER, page.fbo, -1, pageName);
        GL_FramebufferTexture2DFunc(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, page.color, 0);
        GL_FramebufferTexture2DFunc(GL_FRAMEBUFFER, GL_DEPTH_STENCIL_ATTACHMENT, GL_TEXTURE_2D, page.depth, 0);
    }
    GL_BindFramebufferFunc(GL_FRAMEBUFFER, page.fbo);
    if (GL_CheckFramebufferStatusFunc(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
    {
        Con_Printf("%s: FAIL the page's framebuffer is not complete\n", pageName);
        endPage();
        return false;
    }
    glViewport(0, 0, width, height);
    glDisable(GL_SCISSOR_TEST);
    GL_SetState(GLS_BLEND_OPAQUE | GLS_CULL_NONE | GLS_ATTRIBS(0)); // (the depth's writes on: a clear keeps to them)
    const float far0 = 0.f;
    GL_ClearBufferfvFunc(GL_COLOR, 0, &clear[0]);
    GL_ClearBufferfvFunc(GL_DEPTH, 0, &far0);
    glClearStencil(0);
    glClear(GL_STENCIL_BUFFER_BIT);
    return true;
}

void setView(const View& view)
{
    ZA_MEMCPY(r_matviewproj, &view.viewProjection[0][0], sizeof(view.viewProjection));
    ZA_MEMCPY(r_framedata.fogdata, &view.fog[0], sizeof(view.fog));
    r_framedata.scenetone[0] = view.tone;
    geom::store(view.eye, r_refdef.vieworg);
    geom::store(view.right, vright);
    geom::store(view.up, vup);
}

void endPage()
{
    setView(page.viewBefore);
    GL_BindFramebufferFunc(GL_FRAMEBUFFER, page.boundBefore);
    glViewport(page.viewportBefore[0], page.viewportBefore[1], page.viewportBefore[2], page.viewportBefore[3]);
}

} // namespace qvr::gfx::selftest
