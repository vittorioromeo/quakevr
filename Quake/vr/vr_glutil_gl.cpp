// vr_glutil_gl.cpp -- see vr_glutil_gl.hpp: OpenGL's helpers, for the files not yet ported.

#include "vr_glutil_gl.hpp"
#include "q_stdinc.h"
#include "strl_fn.h"
#include "q_gl.h"
#include "console.h"
#include "sys.h"
#include "gl_texmgr.h"
#include "glquake.h"
#include "SDL_video.h"
#include "Zancle/Base/Memcmp.hpp"
#include "Zancle/Base/Memcpy.hpp"
#include "Zancle/Base/Memset.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "vr_api_fs.h"
#include "vr_device.hpp"
#include "q_gltypes.h"
#include "cvars/vr_cvars_debug.hpp"
#include "screen.h"
#include "vid.h"
#include "vr_api_client.h"
#include "vr_api_render.h"
#include "vr_engine_draw.hpp"
#include "vr_engine_render.hpp"
#include "vr_flatlook.hpp"
#include "vr_gatepicture.hpp"
#include "vr_gatetransition.hpp"
#include "vr_gfx.hpp"
#include "vr_profile.h"
#include "vr_stereo.hpp"
#include "vr_visor.hpp"

#if defined(SDL_FRAMEWORK) || defined(NO_SDL_CONFIG)
    #include <SDL2/SDL.h>
#else
    #include "SDL.h"
#endif


namespace qvr::gfx
{

namespace
{

// A program linked while the checks are deferred (beginDeferredChecks): its statuses read at endDeferredChecks.
struct DeferredProgram
{
    GLuint program{0};
    GLuint vs{0}; // (deleted at the link: kept by the program while attached, its status still there to read)
    GLuint fs{0};
    char   name[64]{};
};

// An owner's program variable and failure flag (ownDeferred): set at endDeferredChecks if its program failed.
struct DeferredOwner
{
    GLuint* program{nullptr};
    bool*   failed{nullptr};
};

// The programs that failed to compile or link (reportFailures): their names, "; "-separated.
int  failedPrograms = 0; // seat-shared: the GL programs are the engine's, not a seat's
char failedNames[512];   // seat-shared: as failedPrograms

void noteFailure(const char* name)
{
    if (!failedPrograms++)
    {
        failedNames[0] = 0;
    }
    if (strlen(failedNames) + strlen(name) + 3 < sizeof(failedNames))
    {
        q_strlcat(failedNames, name, sizeof(failedNames));
        q_strlcat(failedNames, "; ", sizeof(failedNames));
    }
}

bool                        deferring = false;
za::Vector<DeferredProgram> deferredPrograms;
za::Vector<DeferredOwner>   deferredOwners;

// Shader `shader`'s compile status, warning with its info log on a failure.
[[nodiscard]] bool compileStatus(const GLuint shader, const char* name)
{
    GLint ok = 0;
    GL_GetShaderivFunc(shader, GL_COMPILE_STATUS, &ok);
    if (!ok)
    {
        char log[2048];
        log[0] = 0;
        GL_GetShaderInfoLogFunc(shader, sizeof(log), nullptr, log);
        Con_Printf("ENGINE ERROR: VR: %s shader failed to compile:\n%s\n", name, log);
        noteFailure(name);
        (void)VR_GLESShaderError(nullptr); // (-glescompat: counted)
    }
    return ok != 0;
}

// Program `p`'s link status, warning with its info log on a failure.
[[nodiscard]] bool linkStatus(const GLuint p, const char* name)
{
    GLint ok = 0;
    GL_GetProgramivFunc(p, GL_LINK_STATUS, &ok);
    if (!ok)
    {
        char log[2048];
        log[0] = 0;
        GL_GetProgramInfoLogFunc(p, sizeof(log), nullptr, log);
        Con_Printf("ENGINE ERROR: VR: %s shader failed to link:\n%s\n", name, log);
        noteFailure(name);
        (void)VR_GLESShaderError(nullptr); // (-glescompat: counted)
    }
    return ok != 0;
}

constexpr const char* nothingVs = "#version 430\nvoid main() { gl_Position = vec4(0.0, 0.0, 2.0, 1.0); }\n"; // clipped
constexpr const char* nothingFs = "#version 430\nvoid main() { discard; }\n";
constexpr const char* nothingCs = "#version 430\nlayout(local_size_x = 1) in;\nvoid main() {}\n";

// A deferred program that failed and that no owner said it holds (ownDeferred): relinked from shaders that draw (or
// dispatch) nothing, the stages it had, so its holder never uses a deleted name (a safety net: every program
// gfx::precompilePrograms makes has its owner).
void relinkToNothing(const DeferredProgram& d)
{
    GLint type = 0;
    if (d.fs)
    {
        GL_GetShaderivFunc(d.fs, GL_SHADER_TYPE, &type);
    }
    const bool compute = type == GL_COMPUTE_SHADER;
    for (const GLuint s : {d.vs, d.fs})
    {
        if (s)
        {
            GL_DetachShaderFunc(d.program, s); // (flagged deleted at the link: gone now)
        }
    }
    const auto attach = [&](GLenum type, const char* source)
    {
        const GLuint s = GL_CreateShaderFunc(type);
        VR_GLShaderSource(s, 1, &source);
        GL_CompileShaderFunc(s);
        GL_AttachShaderFunc(d.program, s);
        GL_DeleteShaderFunc(s);
    };
    if (compute)
    {
        attach(GL_COMPUTE_SHADER, nothingCs);
    }
    else
    {
        attach(GL_VERTEX_SHADER, nothingVs);
        if (d.fs)
        {
            attach(GL_FRAGMENT_SHADER, nothingFs);
        }
    }
    GL_LinkProgramFunc(d.program);
    Con_Warning("VR: %s draws nothing\n", d.name);
}

} // namespace

namespace
{
using GetBufferSubDataFn = void(APIENTRY*)(GLenum, GLintptr, GLsizeiptr, void*);
using ClearTexImageFn    = void(APIENTRY*)(GLuint, GLint, GLenum, GLenum, const void*);
struct DesktopOnly // (looked up on first use; desktop GL's, not in ES)
{
    bool               looked{false};
    GetBufferSubDataFn getBufferSubData{nullptr};
    ClearTexImageFn    clearTexImage{nullptr};
};
DesktopOnly desktopOnly;

void lookUpDesktopOnly()
{
    if (!desktopOnly.looked)
    {
        desktopOnly.looked = true;
        desktopOnly.getBufferSubData = reinterpret_cast<GetBufferSubDataFn>(SDL_GL_GetProcAddress("glGetBufferSubData"));
        desktopOnly.clearTexImage = reinterpret_cast<ClearTexImageFn>(SDL_GL_GetProcAddress("glClearTexImage"));
    }
}

// readBuffer's ES form for a buffer mapped already (the persistent, coherent upload rings: GL_Upload's, kept under ES):
// mapped again it can't be (GL_INVALID_OPERATION), so its range is copied into a buffer of its own and that one read.
using GetBufferParameterivFn = void(APIENTRY*)(GLenum, GLenum, GLint*);
using CopyBufferSubDataFn    = void(APIENTRY*)(GLenum, GLenum, GLintptr, GLintptr, GLsizeiptr);
struct EsBufferCalls // (ES 3.0's core, looked up on first use: not in the engine's table)
{
    bool                   looked{false};
    GetBufferParameterivFn getBufferParameteriv{nullptr};
    CopyBufferSubDataFn    copyBufferSubData{nullptr};
};
EsBufferCalls esBuffer;

bool readMappedCopy(GLenum target, GLintptr offset, GLsizeiptr size, void* out)
{
    GLint previous = 0;
    glGetIntegerv(GL_COPY_WRITE_BUFFER_BINDING, &previous);
    GLuint copy = 0;
    GL_GenBuffersFunc(1, &copy);
    GL_BindBufferFunc(GL_COPY_WRITE_BUFFER, copy);
    GL_BufferDataFunc(GL_COPY_WRITE_BUFFER, size, nullptr, GL_STREAM_READ);
    esBuffer.copyBufferSubData(target, GL_COPY_WRITE_BUFFER, offset, 0, size);
    const void* p    = GL_MapBufferRangeFunc(GL_COPY_WRITE_BUFFER, 0, size, GL_MAP_READ_BIT);
    bool        read = false;
    if (p)
    {
        ZA_MEMCPY(out, p, static_cast<za::SizeT>(size));
        read = GL_UnmapBufferFunc(GL_COPY_WRITE_BUFFER) == GL_TRUE;
    }
    GL_BindBufferFunc(GL_COPY_WRITE_BUFFER, static_cast<GLuint>(previous));
    GL_DeleteBuffersFunc(1, &copy);
    return read;
}
} // namespace

void drawNoColour()
{
    const GLenum none = GL_NONE;
    GL_DrawBuffersFunc(1, &none);
}

bool readBuffer(GLenum target, GLintptr offset, GLsizeiptr size, void* out)
{
    if (VR_GLESCompat())
    {
        if (!esBuffer.looked)
        {
            esBuffer.looked               = true;
            esBuffer.getBufferParameteriv = reinterpret_cast<GetBufferParameterivFn>(
                SDL_GL_GetProcAddress("glGetBufferParameteriv"));
            esBuffer.copyBufferSubData = reinterpret_cast<CopyBufferSubDataFn>(SDL_GL_GetProcAddress("glCopyBufferSubData"));
        }
        GLint mapped = GL_FALSE;
        if (esBuffer.getBufferParameteriv)
        {
            esBuffer.getBufferParameteriv(target, GL_BUFFER_MAPPED, &mapped);
        }
        if (mapped && esBuffer.copyBufferSubData)
        {
            return readMappedCopy(target, offset, size, out);
        }
        const void* p = GL_MapBufferRangeFunc(target, offset, size, GL_MAP_READ_BIT);
        if (!p)
        {
            return false;
        }
        ZA_MEMCPY(out, p, static_cast<za::SizeT>(size));
        return GL_UnmapBufferFunc(target) == GL_TRUE;
    }
    lookUpDesktopOnly();
    if (!desktopOnly.getBufferSubData)
    {
        return false;
    }
    desktopOnly.getBufferSubData(target, offset, size, out);
    return true;
}

void clearTexture(GLuint tex, const float rgba[4])
{
    if (VR_GLESCompat())
    {
        GLint previous = 0;
        glGetIntegerv(GL_DRAW_FRAMEBUFFER_BINDING, &previous);
        GLuint fbo = 0;
        GL_GenFramebuffersFunc(1, &fbo);
        GL_BindFramebufferFunc(GL_DRAW_FRAMEBUFFER, fbo);
        GL_FramebufferTexture2DFunc(GL_DRAW_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, tex, 0);
        const GLenum colour = GL_COLOR_ATTACHMENT0;
        GL_DrawBuffersFunc(1, &colour);
        // (glClearTexImage, the call this stands for, ignores the scissor and the colour mask; a framebuffer clear
        // follows both: the whole texture, every channel, then they are put back, as readDepthBits does)
        GLboolean colourMask[4] = {GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE};
        glGetBooleanv(GL_COLOR_WRITEMASK, colourMask);
        const GLboolean scissor = glIsEnabled(GL_SCISSOR_TEST);
        glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);
        glDisable(GL_SCISSOR_TEST);
        GL_ClearBufferfvFunc(GL_COLOR, 0, rgba);
        glColorMask(colourMask[0], colourMask[1], colourMask[2], colourMask[3]);
        if (scissor)
        {
            glEnable(GL_SCISSOR_TEST);
        }
        GL_BindFramebufferFunc(GL_DRAW_FRAMEBUFFER, static_cast<GLuint>(previous));
        GL_DeleteFramebuffersFunc(1, &fbo);
        return;
    }
    lookUpDesktopOnly();
    if (desktopOnly.clearTexImage)
    {
        desktopOnly.clearTexImage(tex, 0, GL_RGBA, GL_FLOAT, rgba);
    }
}

namespace
{
#ifndef GL_TEXTURE_RED_TYPE
    #define GL_TEXTURE_RED_TYPE 0x8C10
#endif
#ifndef GL_TEXTURE_DEPTH_TYPE
    #define GL_TEXTURE_DEPTH_TYPE 0x8C16
#endif

// readTexImage's ES form's depth copy: a triangle over the target, each texel's depth bits as an unsigned integer.
constexpr const char* depthBitsVs    = "";  // Quake/shaders/common/depth_bits.vert
constexpr const char* depthBitsFs    = "";  // Quake/shaders/common/depth_bits.frag
constexpr int         depthStripRows = 256; // rows read back at a time (RGBA_INTEGER: 16 bytes a texel)

struct EsReadback // (made on first use; the context's for the session)
{
    GLuint depthProgram{0};
    GLuint sampler{0}; // nearest, no comparison: the depth texture's own compare mode set aside
    bool   failed{false};
};
EsReadback esReadback;

[[nodiscard]] GLenum bindingOf(GLenum target)
{
    switch (target)
    {
        case GL_TEXTURE_2D:
            return GL_TEXTURE_BINDING_2D;
        case GL_TEXTURE_3D:
            return GL_TEXTURE_BINDING_3D;
        case GL_TEXTURE_2D_ARRAY:
            return GL_TEXTURE_BINDING_2D_ARRAY;
        default:
            return GL_TEXTURE_BINDING_CUBE_MAP; // (a face)
    }
}

[[nodiscard]] bool makeDepthBitsProgram()
{
    if (esReadback.depthProgram || esReadback.failed)
    {
        return esReadback.depthProgram != 0;
    }
    const auto stage = [](GLenum type, const char* source, const char* name) -> GLuint
    {
        const GLuint s = GL_CreateShaderFunc(type);
        VR_GLShaderSource(s, 1, &source);
        GL_CompileShaderFunc(s);
        if (!compileStatus(s, name))
        {
            GL_DeleteShaderFunc(s);
            return 0;
        }
        return s;
    };
    const GLuint vs         = stage(GL_VERTEX_SHADER, depthBitsVs, "readback depth bits vs");
    const GLuint fs         = stage(GL_FRAGMENT_SHADER, depthBitsFs, "readback depth bits fs");
    esReadback.depthProgram = vs && fs ? linkProgram(vs, fs, "readback depth bits") : 0;
    if (!esReadback.depthProgram)
    {
        GL_DeleteShaderFunc(vs);
        GL_DeleteShaderFunc(fs);
        esReadback.failed = true;
        return false;
    }
    GL_GenSamplersFunc(1, &esReadback.sampler);
    GL_SamplerParameteriFunc(esReadback.sampler, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    GL_SamplerParameteriFunc(esReadback.sampler, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    GL_SamplerParameteriFunc(esReadback.sampler, GL_TEXTURE_COMPARE_MODE, GL_NONE);
    return true;
}

// The depth bits of level `level` of 2D texture `tex` (w by h), drawn into an R32UI texture, read row strips at a time
// (as RGBA_INTEGER, the form ES guarantees) into `out` (w * h floats, rows `stride` bytes apart).
[[nodiscard]] bool readDepthBits(GLuint tex, GLint level, int w, int h, unsigned char* out, za::SizeT stride)
{
    if (!makeDepthBitsProgram())
    {
        return false;
    }
    GLint viewport[4] = {};
    glGetIntegerv(GL_VIEWPORT, viewport);
    GLboolean colourMask[4] = {};
    glGetBooleanv(GL_COLOR_WRITEMASK, colourMask);
    const GLboolean scissor = glIsEnabled(GL_SCISSOR_TEST);
    GLuint          bits    = 0;
    glGenTextures(1, &bits);
    GL_BindNative(GL_TEXTURE0, GL_TEXTURE_2D, bits);
    GL_TexStorage2DFunc(GL_TEXTURE_2D, 1, GL_R32UI, w, h);
    GLuint fbo = 0;
    GL_GenFramebuffersFunc(1, &fbo);
    GL_BindFramebufferFunc(GL_FRAMEBUFFER, fbo);
    GL_FramebufferTexture2DFunc(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, bits, 0);
    const GLenum colour = GL_COLOR_ATTACHMENT0;
    GL_DrawBuffersFunc(1, &colour);
    glReadBuffer(GL_COLOR_ATTACHMENT0);
    const bool complete = boundFramebufferComplete();
    if (complete)
    {
        glViewport(0, 0, w, h);
        glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);
        glDisable(GL_SCISSOR_TEST);
        GL_SetState(GLS_BLEND_OPAQUE | GLS_NO_ZTEST | GLS_NO_ZWRITE | GLS_CULL_NONE | GLS_ATTRIBS(0));
        GL_UseProgram(esReadback.depthProgram);
        GL_Uniform1iFunc(0, level);
        GL_BindNative(GL_TEXTURE0, GL_TEXTURE_2D, tex);
        GLint sampler = 0;
        glGetIntegerv(GL_SAMPLER_BINDING, &sampler);
        GL_BindSamplerFunc(0, esReadback.sampler);
        glDrawArrays(GL_TRIANGLES, 0, 3);
        GL_BindSamplerFunc(0, static_cast<GLuint>(sampler));
        za::Vector<GLuint> strip;
        strip.resize(static_cast<za::SizeT>(w) * depthStripRows * 4);
        GLint packAlignment = 4;
        glGetIntegerv(GL_PACK_ALIGNMENT, &packAlignment);
        glPixelStorei(GL_PACK_ALIGNMENT, 4);
        for (int y = 0; y < h; y += depthStripRows)
        {
            const int rows = za::min(depthStripRows, h - y);
            glReadPixels(0, y, w, rows, GL_RGBA_INTEGER, GL_UNSIGNED_INT, strip.data());
            for (int r = 0; r < rows; r++)
            {
                unsigned char* row = out + static_cast<za::SizeT>(y + r) * stride;
                for (int x = 0; x < w; x++)
                {
                    ZA_MEMCPY(row + static_cast<za::SizeT>(x) * 4, &strip[(static_cast<za::SizeT>(r) * w + x) * 4], 4);
                }
            }
        }
        glPixelStorei(GL_PACK_ALIGNMENT, packAlignment);
        glViewport(viewport[0], viewport[1], viewport[2], viewport[3]);
        glColorMask(colourMask[0], colourMask[1], colourMask[2], colourMask[3]);
        if (scissor)
        {
            glEnable(GL_SCISSOR_TEST);
        }
    }
    GL_DeleteFramebuffersFunc(1, &fbo);
    GL_DeleteNativeTexture(bits);
    return complete;
}

[[nodiscard]] int channelsOf(GLenum format)
{
    switch (format)
    {
        case GL_RGBA:
            return 4;
        case GL_RGB:
            return 3;
        case GL_RED:
        case GL_DEPTH_COMPONENT:
            return 1;
        default:
            return 0;
    }
}

// The ES form of readTexImage (the framebuffer bindings kept; `out` already zeroed).
[[nodiscard]] bool readTexImageEs(
    GLenum         target,
    GLint          level,
    GLenum         format,
    GLenum         type,
    unsigned char* out,
    int            w,
    int            h,
    int            layers,
    za::SizeT      stride)
{
    GLint name = 0;
    glGetIntegerv(bindingOf(target), &name);
    GLint depthType = GL_NONE, redType = GL_NONE, compressed = 0;
    glGetTexLevelParameteriv(target, level, GL_TEXTURE_DEPTH_TYPE, &depthType);
    glGetTexLevelParameteriv(target, level, GL_TEXTURE_RED_TYPE, &redType);
    glGetTexLevelParameteriv(target, level, GL_TEXTURE_COMPRESSED, &compressed);
    if (depthType != GL_NONE)
    {
        return format == GL_DEPTH_COMPONENT && type == GL_FLOAT && target == GL_TEXTURE_2D &&
               readDepthBits(static_cast<GLuint>(name), level, w, h, out, stride);
    }
    const bool floats = redType == GL_FLOAT;
    if (compressed || format == GL_DEPTH_COMPONENT || (!floats && redType != GL_UNSIGNED_NORMALIZED))
    {
        return false; // (integer and compressed textures: no ES read)
    }
    const int                 channels   = channelsOf(format);
    const za::SizeT           texelBytes = floats ? 16 : 4; // what glReadPixels gives: RGBA floats or bytes
    za::Vector<unsigned char> rgba;
    rgba.resize(static_cast<za::SizeT>(w) * static_cast<za::SizeT>(h) * texelBytes);
    GLint packAlignment = 4;
    glGetIntegerv(GL_PACK_ALIGNMENT, &packAlignment);
    glPixelStorei(GL_PACK_ALIGNMENT, 4);
    GLuint fbo = 0;
    GL_GenFramebuffersFunc(1, &fbo);
    GL_BindFramebufferFunc(GL_READ_FRAMEBUFFER, fbo);
    bool ok = true;
    for (int z = 0; z < layers && ok; z++)
    {
        if (target == GL_TEXTURE_3D || target == GL_TEXTURE_2D_ARRAY)
        {
            GL_FramebufferTextureLayerFunc(GL_READ_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, static_cast<GLuint>(name), level, z);
        }
        else
        {
            GL_FramebufferTexture2DFunc(GL_READ_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, target, static_cast<GLuint>(name), level);
        }
        glReadBuffer(GL_COLOR_ATTACHMENT0);
        ok = GL_CheckFramebufferStatusFunc(GL_READ_FRAMEBUFFER) == GL_FRAMEBUFFER_COMPLETE;
        if (!ok)
        {
            break;
        }
        glReadPixels(0, 0, w, h, GL_RGBA, floats ? GL_FLOAT : GL_UNSIGNED_BYTE, rgba.data());
        for (int y = 0; y < h; y++)
        {
            unsigned char* row = out + (static_cast<za::SizeT>(z) * h + y) * stride;
            for (int x = 0; x < w; x++)
            {
                const unsigned char* src = &rgba[(static_cast<za::SizeT>(y) * w + x) * texelBytes];
                for (int c = 0; c < channels; c++)
                {
                    const za::SizeT at = static_cast<za::SizeT>(x) * channels + c;
                    if (type == GL_FLOAT)
                    {
                        float v = 0.f;
                        if (floats)
                        {
                            ZA_MEMCPY(&v, src + c * 4, 4);
                        }
                        else
                        {
                            v = static_cast<float>(src[c]) / 255.f;
                        }
                        ZA_MEMCPY(row + at * 4, &v, 4);
                    }
                    else if (floats)
                    {
                        float v = 0.f;
                        ZA_MEMCPY(&v, src + c * 4, 4);
                        row[at] = static_cast<unsigned char>(za::clamp(v, 0.f, 1.f) * 255.f + 0.5f);
                    }
                    else
                    {
                        row[at] = src[c];
                    }
                }
            }
        }
    }
    GL_DeleteFramebuffersFunc(1, &fbo);
    glPixelStorei(GL_PACK_ALIGNMENT, packAlignment);
    return ok;
}
} // namespace

bool readTexImage(GLenum target, GLint level, GLenum format, GLenum type, void* out, bool esForm)
{
    GLint w = 0, h = 0, d = 1;
    glGetTexLevelParameteriv(target, level, GL_TEXTURE_WIDTH, &w);
    glGetTexLevelParameteriv(target, level, GL_TEXTURE_HEIGHT, &h);
    if (target == GL_TEXTURE_3D || target == GL_TEXTURE_2D_ARRAY)
    {
        glGetTexLevelParameteriv(target, level, GL_TEXTURE_DEPTH, &d);
    }
    const int       channels      = channelsOf(format);
    const za::SizeT typeBytes     = type == GL_FLOAT ? 4 : type == GL_UNSIGNED_BYTE ? 1 : 0;
    GLint           packAlignment = 4;
    glGetIntegerv(GL_PACK_ALIGNMENT, &packAlignment);
    const za::SizeT align  = static_cast<za::SizeT>(za::max(packAlignment, 1));
    const za::SizeT stride = (static_cast<za::SizeT>(w) * channels * typeBytes + align - 1) / align * align;
    const za::SizeT bytes  = stride * static_cast<za::SizeT>(h) * static_cast<za::SizeT>(d);
#ifdef __ANDROID__
    esForm = true; // (OpenGL ES has no glGetTexImage: the ES form, whatever was asked)
#endif
    if (!esForm)
    {
#ifndef __ANDROID__
        glGetTexImage(target, level, format, type, out);
#endif
        return true;
    }
    ZA_MEMSET(out, 0, bytes);
    if (!channels || !typeBytes || w <= 0 || h <= 0)
    {
        return false;
    }
    GLint drawFb = 0, readFb = 0;
    glGetIntegerv(GL_DRAW_FRAMEBUFFER_BINDING, &drawFb);
    glGetIntegerv(GL_READ_FRAMEBUFFER_BINDING, &readFb);
    GLint readBuffer = GL_BACK;
    glGetIntegerv(GL_READ_BUFFER, &readBuffer);
    const bool ok = readTexImageEs(target, level, format, type, static_cast<unsigned char*>(out), w, h, d, stride);
    GL_BindFramebufferFunc(GL_DRAW_FRAMEBUFFER, static_cast<GLuint>(drawFb));
    GL_BindFramebufferFunc(GL_READ_FRAMEBUFFER, static_cast<GLuint>(readFb));
    glReadBuffer(static_cast<GLenum>(readBuffer));
    return ok;
}

int readTexImageSame(GLenum target, GLint level, GLenum format, GLenum type, const char* what)
{
    GLint redType = GL_NONE, depthType = GL_NONE, compressed = 0;
    glGetTexLevelParameteriv(target, level, GL_TEXTURE_RED_TYPE, &redType);
    glGetTexLevelParameteriv(target, level, GL_TEXTURE_DEPTH_TYPE, &depthType);
    glGetTexLevelParameteriv(target, level, GL_TEXTURE_COMPRESSED, &compressed);
    if (compressed || (depthType == GL_NONE && redType != GL_FLOAT && redType != GL_UNSIGNED_NORMALIZED))
    {
        return -1;
    }
    GLint w = 0, h = 0, d = 1;
    glGetTexLevelParameteriv(target, level, GL_TEXTURE_WIDTH, &w);
    glGetTexLevelParameteriv(target, level, GL_TEXTURE_HEIGHT, &h);
    if (target == GL_TEXTURE_3D || target == GL_TEXTURE_2D_ARRAY)
    {
        glGetTexLevelParameteriv(target, level, GL_TEXTURE_DEPTH, &d);
    }
    if (w <= 0 || h <= 0 || d <= 0)
    {
        // A level with no storage (the bodies' glow textures before their first use): nothing to read. The PC's driver
        // says GL_NONE for its type and it was skipped above; the Quest's Adreno gives a type, so it failed as "not
        // read" (questprof).
        return -1;
    }
    const za::SizeT bytes = static_cast<za::SizeT>(w) * h * d * 4 * (type == GL_FLOAT ? 4 : 1) + 16; // (the most it needs)
    za::Vector<unsigned char> desktop, es;
    desktop.resize(bytes);
    es.resize(bytes);
    ZA_MEMSET(desktop.data(), 0, bytes);
    ZA_MEMSET(es.data(), 0, bytes);
    (void)readTexImage(target, level, format, type, desktop.data(), false);
    const bool read = readTexImage(target, level, format, type, es.data(), true);
    const bool same = read && ZA_MEMCMP(desktop.data(), es.data(), bytes) == 0;
    if (!same)
    {
        Con_Warning("readback %s (%dx%dx%d level %d): %s\n", what, w, h, d, level, read ? "differs" : "not read");
    }
    return same ? 1 : 0;
}

bool compiled(const GLuint shader, const char* name)
{
    return deferring || compileStatus(shader, name);
}

void beginDeferredChecks()
{
    deferring = gl_parallel_compile_able != 0;
    deferredPrograms.clear();
    deferredOwners.clear();
}

void ownDeferred(GLuint& program, bool* failed)
{
    if (deferring && program)
    {
        deferredOwners.pushBack(DeferredOwner{&program, failed});
    }
}

bool deferredComplete()
{
    constexpr GLenum completionStatus = 0x91B1; // GL_COMPLETION_STATUS_KHR (ARB's the same)
    for (const DeferredProgram& d : deferredPrograms)
    {
        GLint done = GL_FALSE;
        GL_GetProgramivFunc(d.program, completionStatus, &done);
        if (!done)
        {
            return false;
        }
    }
    return true;
}

void reportFailures()
{
    if (failedPrograms)
    {
        Con_Printf("ENGINE ERROR: %d VR shader program(s) failed to compile or link (their effect is off): %s\n",
                   failedPrograms,
                   failedNames);
        failedPrograms = 0;
    }
}

void endDeferredChecks()
{
    deferring = false;
    for (const DeferredProgram& d : deferredPrograms)
    {
        // (each status read waits for that one only: the rest went on compiling meanwhile)
        bool ok = !d.vs || compileStatus(d.vs, d.name);
        ok      = (!d.fs || compileStatus(d.fs, d.name)) && ok;
        ok      = ok && linkStatus(d.program, d.name);
        if (!ok)
        {
            // As a one-at-a-time make would have: the owner's program 0 and its failure flag set (its fallback
            // path or a skipped pass), the program deleted.
            bool owned = false;
            for (const DeferredOwner& o : deferredOwners)
            {
                if (*o.program == d.program)
                {
                    *o.program = 0;
                    if (o.failed)
                    {
                        *o.failed = true;
                    }
                    owned = true;
                }
            }
            if (owned)
            {
                GL_DeleteProgramFunc(d.program);
                continue;
            }
            relinkToNothing(d);
        }
        GL_ObjectLabelFunc(GL_PROGRAM, d.program, -1, d.name);
    }
    deferredPrograms.clear();
    deferredPrograms.shrinkToFit();
    deferredOwners.clear();
    deferredOwners.shrinkToFit();
}

GLuint linkProgram(const GLuint vs, const GLuint fs, const char* name)
{
    const GLuint p = GL_CreateProgramFunc();
    if (vs)
    {
        GL_AttachShaderFunc(p, vs);
    }
    if (fs)
    {
        GL_AttachShaderFunc(p, fs);
    }
    VR_GLStep("link %s", name);
    GL_LinkProgramFunc(p);
    if (vs)
    {
        GL_DeleteShaderFunc(vs);
    }
    if (fs)
    {
        GL_DeleteShaderFunc(fs);
    }
    if (deferring)
    {
        DeferredProgram d;
        d.program = p;
        d.vs      = vs;
        d.fs      = fs;
        q_strlcpy(d.name, name, sizeof(d.name));
        deferredPrograms.pushBack(d);
        return p; // (labelled at endDeferredChecks: the driver's label waits for the link)
    }
    GLint ok = 0;
    GL_GetProgramivFunc(p, GL_LINK_STATUS, &ok);
    if (!ok)
    {
        char log[2048];
        log[0] = 0;
        GL_GetProgramInfoLogFunc(p, sizeof(log), nullptr, log);
        Con_Printf("ENGINE ERROR: VR: %s shader failed to link:\n%s\n", name, log);
        noteFailure(name);
        (void)VR_GLESShaderError(nullptr); // (-glescompat: counted)
        GL_DeleteProgramFunc(p);
        return 0;
    }
    GL_ObjectLabelFunc(GL_PROGRAM, p, -1, name);
    return p;
}

bool boundFramebufferComplete()
{
    return GL_CheckFramebufferStatusFunc(GL_FRAMEBUFFER) == GL_FRAMEBUFFER_COMPLETE;
}

namespace
{

// Names not used yet, handed out from the end.
struct NameReserve
{
    static constexpr int size = 64;

    GLuint names[size]{};
    int    left{0};

    template <class Gen>
    void topUp(Gen&& gen)
    {
        if (left < size)
        {
            gen(size - left, names + left);
            left = size;
        }
    }

    template <class Gen>
    [[nodiscard]] GLuint take(Gen&& gen)
    {
        if (left == 0)
        {
            topUp(gen);
        }
        return names[--left];
    }
};
constexpr auto genTextures     = [](GLsizei n, GLuint* out) { glGenTextures(n, out); };
constexpr auto genFramebuffers = [](GLsizei n, GLuint* out) { GL_GenFramebuffersFunc(n, out); };


struct LabelDue
{
    GLenum      kind{0};
    GLuint      name{0};
    const char* label{nullptr};
};

struct Reserves
{
    za::Vector<LabelDue> labels;
    NameReserve          textures, framebuffers;
};
mem::Device<Reserves> reserves;

} // namespace

GLuint textureName()
{
    return reserves.textures.take(genTextures);
}

GLuint framebufferName()
{
    return reserves.framebuffers.take(genFramebuffers);
}

void labelLater(GLenum kind, GLuint name, const char* label)
{
    reserves.labels.pushBack({kind, name, label});
}

void writeLabels()
{
    for (const LabelDue& l : reserves.labels)
    {
        GL_ObjectLabelFunc(l.kind, l.name, -1, l.label);
    }
    reserves.labels.clear();
}

void forgetLabel(GLenum kind, GLuint name)
{
    za::SizeT kept = 0;
    for (const LabelDue& l : reserves.labels)
    {
        if (l.kind != kind || l.name != name)
        {
            reserves.labels[kept++] = l;
        }
    }
    reserves.labels.resize(kept);
}

void topUpNames()
{
    writeLabels();
    reserves.textures.topUp(genTextures);
    reserves.framebuffers.topUp(genFramebuffers);
}

namespace
{

[[nodiscard]] GLuint compile(GLenum type, const char* source, const char* name)
{
    VR_GLStep("compile %s %s shader",
              name,
              type == GL_VERTEX_SHADER     ? "vertex"
              : type == GL_FRAGMENT_SHADER ? "fragment"
                                           : "compute");
    const GLuint shader = GL_CreateShaderFunc(type);
    VR_GLShaderSource(shader, 1, &source); // (-glescompat: as ES 3.2 GLSL)
    GL_CompileShaderFunc(shader);
    (void)gfx::compiled(shader, name); // (a failed one still given: its program's link fails)
    return shader;
}

} // namespace

unsigned glProgram(const char* vertex, const char* fragment, const char* name)
{
    const GLuint vs = compile(GL_VERTEX_SHADER, vertex, name);
    // (OpenGL ES links no graphics program without a fragment shader: an empty one there; gl_shaders.c the same)
    const char* const fsSource = fragment                         ? fragment
                                 : VR_GLESForm(VR_GLES_FORM_GLSL) ? "#version 430\nvoid main() {}\n"
                                                                  : nullptr;
    const GLuint      fs       = fsSource ? compile(GL_FRAGMENT_SHADER, fsSource, name) : 0;
    return gfx::linkProgram(vs, fs, name);
}

void bindStorage(unsigned, const StorageBuffer&)
{
}

void bindTexture(unsigned unit, qvk_tex texture)
{
    GL_BindNative(GL_TEXTURE0 + unit, GL_TEXTURE_2D, texture);
}

void canvasBlendAlpha()
{
    glcanvas.blendmode = QVK_BLEND_ALPHA;
}

static void submitPrograms() // (the unported modules' own: VR_PrecompileProgramsBegin)
{
    flatlook::precompilePrograms();
    visor::precompilePrograms();
    bloom::precompilePrograms();
    bttrails::precompilePrograms();
    dynres::precompilePrograms();
    foveated::precompilePrograms();
    gatepicture::precompilePrograms();
    gatetransition::precompilePrograms();
    haze::precompilePrograms();
    lighting::precompilePrograms();
    stereo::precompilePrograms();
    temporal::precompilePrograms();
    upscale::precompilePrograms();
    water::precompilePrograms();
}

void precompilePrograms()
{
    gfx::beginDeferredChecks(); // (the driver's threads compile them all: statuses read at the end)
    submitPrograms();
    gfx::endDeferredChecks();
}

} // namespace qvr::gfx

extern "C" void VR_PrecompilePrograms(void)
{
    qvr::gfx::precompilePrograms();
}

// The queued start-up (gl_shaders.c GL_CreateShadersAsync, QUEST_OPTIMISATIONS.md 6zi): submitted, not waited for;
// polled each frame of the loading panel (GL_COMPLETION_STATUS_KHR), their statuses read once all are done. Without the
// driver's parallel compile they are made here, one at a time (as VR_PrecompilePrograms).
extern "C" int VR_PrecompileProgramsBegin(void)
{
    qvr::gfx::beginDeferredChecks();
    qvr::gfx::submitPrograms();
    if (qvr::gfx::deferredComplete())
    {
        qvr::gfx::endDeferredChecks();
        return 0;
    }
    return 1;
}

extern "C" int VR_PrecompileProgramsPoll(void)
{
    if (!qvr::gfx::deferredComplete())
    {
        return 1;
    }
    qvr::gfx::endDeferredChecks();
    return 0;
}

namespace
{

// VR_BindOpaqueScene's resolve: the r_framecount it is of (once a view).
struct OpaqueSceneResolve
{
    int frame = -1;
};
OpaqueSceneResolve opaqueSceneResolve;

} // namespace

// The opaque scene's colours, which translucent liquids read to bend what is behind them (vr_water.cpp): only while
// they draw into the OIT buffers (the scene's colours are not a target then). With multisampling, the resolved scene's
// texture: VR_BindOpaqueScene resolves the scene into it before they read it.
extern "C" qvk_tex VR_OpaqueSceneTexture(void)
{
    if (R_GetEffectiveAlphaMode() != ALPHAMODE_OIT)
    {
        return 0;
    }
    if (framebufs.scene.samples > 1)
    {
        return framebufs.resolved_scene.color_tex;
    }
    if (GL_NeedsSceneEffects())
    {
        return framebufs.scene.color_tex;
    }
    return GL_NeedsPostprocess() ? framebufs.composite.color_tex : 0;
}

// VR_OpaqueSceneTexture on unit 6, for the translucent liquids' refraction (r_world.c), readable: with multisampling
// and the refraction on (vr_water_refraction: r_framedata.water[2]) the scene is resolved into it first, once a view
// (the translucent pass draws into the OIT buffers, so it stays the opaque scene; R_WarpScaleView's resolve of the
// whole scene may reuse the texture after the pass), and the translucent pass's target bound again.
extern "C" void VR_BindOpaqueScene(void)
{
    const GLuint tex = VR_OpaqueSceneTexture();
    if (tex && framebufs.scene.samples > 1 && r_framedata.water[2] > 0.f && opaqueSceneResolve.frame != r_framecount)
    {
        qvk_tex color, depth;
        int     samples, viewport[4];
        VR_SceneTarget(&color, &depth, &samples, viewport);
        VR_ProfileBeginGPU("refraction resolve");
        GL_BeginGroup("MSAA resolve (refraction)");
        GL_BindFramebufferFunc(GL_READ_FRAMEBUFFER, qvr::gfx::sceneFramebuffer());
        GL_BindFramebufferFunc(GL_DRAW_FRAMEBUFFER, framebufs.resolved_scene.fbo);
        GL_BlitFramebufferFunc(0, 0, viewport[2], viewport[3], 0, 0, viewport[2], viewport[3], GL_COLOR_BUFFER_BIT, GL_NEAREST);
        R_RestoreTranslucentTarget();
        GL_EndGroup();
        VR_ProfileEnd();
        opaqueSceneResolve.frame = r_framecount;
    }
    GL_BindNative(GL_TEXTURE6, GL_TEXTURE_2D, tex);
}

GLuint qvr::gfx::sceneFramebuffer()
{
    return GL_NeedsSceneEffects() ? framebufs.scene.fbo : GL_NeedsPostprocess() ? framebufs.composite.fbo : 0u;
}

// What the scene is drawn into (R_SetupGL's): its colour and depth/stencil textures (multisampled with samples > 1) and
// its viewport: vr_water.cpp's scene distances (the shoreline foam: any alpha mode, with multisampling too) and
// vr_haze.cpp's copy of the scene. No textures: the window's own.
extern "C" void VR_SceneTarget(qvk_tex* color, qvk_tex* depth, int* samples, int viewport[4])
{
    if (GL_NeedsSceneEffects())
    {
        *color      = framebufs.scene.color_tex;
        *depth      = framebufs.scene.depth_stencil_tex;
        *samples    = framebufs.scene.samples;
        viewport[0] = viewport[1] = 0;
        R_SceneDrawnSize(&viewport[2], &viewport[3]);
        return;
    }
    *samples    = 1;
    viewport[0] = glx + r_refdef.vrect.x;
    viewport[1] = gly + glheight - r_refdef.vrect.y - r_refdef.vrect.height;
    viewport[2] = r_refdef.vrect.width;
    viewport[3] = r_refdef.vrect.height;
    if (!GL_NeedsPostprocess())
    {
        *color = *depth = 0;
        return;
    }
    // An eye drawn straight into its swapchain image (stereo::directEye): no colour texture of ours to read (the image
    // is the framebuffer's), and with a depth renderbuffer of its own (2) no depth texture either.
    const int direct = qvr::stereo::directEye();
    *color           = direct ? 0u : framebufs.composite.color_tex;
    *depth           = direct >= 2 ? 0u : framebufs.composite.depth_stencil_tex;
}

extern "C" void VR_NativeTextureDeleted(qvk_tex texnum)
{
    qvr::gfx::forgetLabel(GL_TEXTURE, texnum);
}

extern "C" void VR_GLGetTexImage(unsigned target, int level, unsigned format, unsigned type, void* pixels)
{
    (void)qvr::gfx::readTexImage(target, level, format, type, pixels, VR_GLESCompat() != 0);
}

extern "C" int VR_GLReadTexImageSame(unsigned target, int level, unsigned format, unsigned type, const char* what)
{
    return qvr::gfx::readTexImageSame(target, level, format, type, what);
}
