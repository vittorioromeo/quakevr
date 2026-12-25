// probe_rules_gles.hpp -- the reference that probe_rules compares with: OpenGL ES 3.2 without a window or a surface (EGL),
// on the Quest (Adreno's own driver, the one the game runs on today) and on Linux (Mesa's llvmpipe). Windows has no way to
// a GL context without a window, so there is no reference there.
//
// What is asked of GL: the values its fragment shaders see and the rows they land in, flat varyings, glPolygonOffset's
// depths, cube map lookups, a disabled attribute array, a clip distance whose plane is off, edges through pixel centres.

#pragma once

#if defined(_WIN32)
    #define PROBE_HAS_GLES 0
#else
    #define PROBE_HAS_GLES 1

    #include "probe_base.hpp"

    #include <EGL/egl.h>
    #include <EGL/eglext.h>
    #include <GLES3/gl32.h>
    #include <GLES2/gl2ext.h>
    #include <dlfcn.h>

    #include <cstdlib>
    #include <cstring>
    #include <string>
    #include <vector>


namespace gles
{
// The functions of GL ES that this file uses: fetched by name, so that no library has to be linked.
    #define PROBE_GLES_FUNCTIONS(X)                                                                                    \
        X(glActiveTexture)                                                                                             \
        X(glAttachShader)                                                                                              \
        X(glBindBuffer) X(glBindFramebuffer) X(glBindTexture) X(glBindVertexArray) X(glBufferData) X(                  \
            glCheckFramebufferStatus) X(glClear) X(glClearBufferfv) X(glClearBufferuiv) X(glClearDepthf)               \
            X(glClearStencil) X(glColorMask) X(glCompileShader) X(glCreateProgram) X(glCreateShader) X(glCullFace)     \
                X(glDepthFunc) X(glDepthMask) X(glDisable) X(glDrawArrays) X(glDrawBuffers) X(glEnable)                \
                    X(glEnableVertexAttribArray) X(glFinish) X(glFramebufferTexture2D) X(glFrontFace) X(glGenBuffers)  \
                        X(glGenFramebuffers) X(glGenTextures) X(glGenVertexArrays) X(glGetError) X(glGetMultisamplefv) \
                            X(glGetProgramInfoLog) X(glGetProgramiv) X(glGetShaderInfoLog) X(glGetShaderiv)            \
                                X(glGetString) X(glLinkProgram) X(glPolygonOffset) X(glReadBuffer) X(glReadPixels)     \
                                    X(glScissor) X(glShaderSource) X(glTexImage2D) X(glTexParameteri)                  \
                                        X(glTexStorage2D) X(glTexStorage2DMultisample) X(glUniform1f) X(glUniform4f)   \
                                            X(glUniform4fv) X(glUseProgram) X(glVertexAttribPointer) X(glViewport)

    #define PROBE_GLES_DECLARE(name) inline decltype(&::name) name = nullptr;
PROBE_GLES_FUNCTIONS(PROBE_GLES_DECLARE)
    #undef PROBE_GLES_DECLARE

inline PFNGLCLIPCONTROLEXTPROC glClipControlEXT = nullptr;

/// A context, made current. `why` is empty when it worked. It lives until the program ends.
class Context
{
public:
    Context()
    {
    #if !defined(__ANDROID__)
        // Mesa's software renderer, whatever GPU WSL offers: the counterpart of lavapipe.
        setenv("LIBGL_ALWAYS_SOFTWARE", "1", 1);
        setenv("GALLIUM_DRIVER", "llvmpipe", 1);
    #endif
        void* library = dlopen("libEGL.so.1", RTLD_NOW);

        if (library == nullptr)
        {
            library = dlopen("libEGL.so", RTLD_NOW); // (Android's name)
        }

        if (library == nullptr)
        {
            why = "no libEGL";
            return;
        }

        const auto egl = [&]<typename T>(T& function, const char* name)
        { function = reinterpret_cast<T>(dlsym(library, name)); };

        decltype(&eglGetProcAddress)       getProcAddress = nullptr;
        decltype(&eglGetDisplay)           getDisplay     = nullptr;
        decltype(&eglInitialize)           initialize     = nullptr;
        decltype(&eglBindAPI)              bindApi        = nullptr;
        decltype(&eglChooseConfig)         chooseConfig   = nullptr;
        decltype(&eglCreateContext)        createContext  = nullptr;
        decltype(&eglCreatePbufferSurface) createPbuffer  = nullptr;
        decltype(&eglMakeCurrent)          makeCurrent    = nullptr;
        egl(getProcAddress, "eglGetProcAddress");
        egl(getDisplay, "eglGetDisplay");
        egl(initialize, "eglInitialize");
        egl(bindApi, "eglBindAPI");
        egl(chooseConfig, "eglChooseConfig");
        egl(createContext, "eglCreateContext");
        egl(createPbuffer, "eglCreatePbufferSurface");
        egl(makeCurrent, "eglMakeCurrent");

        EGLDisplay display = EGL_NO_DISPLAY;
    #if defined(__ANDROID__)
        display = getDisplay(EGL_DEFAULT_DISPLAY);
    #else
        const auto platformDisplay = reinterpret_cast<PFNEGLGETPLATFORMDISPLAYEXTPROC>(
            getProcAddress("eglGetPlatformDisplayEXT"));

        if (platformDisplay != nullptr)
        {
            display = platformDisplay(EGL_PLATFORM_SURFACELESS_MESA, EGL_DEFAULT_DISPLAY, nullptr);
        }
    #endif

        if (display == EGL_NO_DISPLAY || initialize(display, nullptr, nullptr) != EGL_TRUE ||
            bindApi(EGL_OPENGL_ES_API) != EGL_TRUE)
        {
            why = "no EGL display";
            return;
        }

        const EGLint wanted[]  = {EGL_RENDERABLE_TYPE, EGL_OPENGL_ES3_BIT, EGL_SURFACE_TYPE, EGL_PBUFFER_BIT, EGL_NONE};
        EGLConfig    config    = nullptr;
        EGLint       count     = 0;
        const EGLint version[] = {EGL_CONTEXT_MAJOR_VERSION, 3, EGL_CONTEXT_MINOR_VERSION, 2, EGL_NONE};

        if (chooseConfig(display, wanted, &config, 1, &count) != EGL_TRUE || count == 0)
        {
            why = "no EGL config";
            return;
        }

        const EGLContext context = createContext(display, config, EGL_NO_CONTEXT, version);
        const EGLint     size[]  = {EGL_WIDTH, 16, EGL_HEIGHT, 16, EGL_NONE};
        const EGLSurface surface = createPbuffer(display, config, size); // (offscreen memory, never a window)

        if (context == EGL_NO_CONTEXT || makeCurrent(display, surface, surface, context) != EGL_TRUE)
        {
            why = "no OpenGL ES 3.2 context";
            return;
        }

        bool all = true;
    #define PROBE_GLES_LOAD(name)                                          \
        name = reinterpret_cast<decltype(&::name)>(getProcAddress(#name)); \
        all  = all && name != nullptr;
        PROBE_GLES_FUNCTIONS(PROBE_GLES_LOAD)
    #undef PROBE_GLES_LOAD
        glClipControlEXT = reinterpret_cast<PFNGLCLIPCONTROLEXTPROC>(getProcAddress("glClipControlEXT"));

        if (!all)
        {
            why = "a function of OpenGL ES 3.2 is missing";
            return;
        }

        renderer   = textOf(GL_RENDERER) + ", " + textOf(GL_VERSION);
        extensions = textOf(GL_EXTENSIONS) + " ";

        GLuint array = 0;
        glGenVertexArrays(1, &array);
        glBindVertexArray(array);

        if (!has("GL_EXT_color_buffer_float"))
        {
            why = "no float targets";
            return;
        }

        // The game's own set-up (gl_vidsdl.c, GL_SetupState): depth 0..1 and reversed, clockwise is the front.
        if (!has("GL_EXT_clip_control") || glClipControlEXT == nullptr)
        {
            why = "no clip control";
            return;
        }

        glClipControlEXT(GL_LOWER_LEFT_EXT, GL_ZERO_TO_ONE_EXT);
        glClearDepthf(0.f);
        glDepthFunc(GL_GEQUAL);
        glFrontFace(GL_CW);
    }

    [[nodiscard]] bool has(const char* extension) const
    {
        return extensions.find(std::string{extension} + " ") != std::string::npos;
    }

    std::string why;
    std::string renderer;

private:
    static std::string textOf(GLenum name)
    {
        const GLubyte* const text = glGetString(name);
        return text != nullptr ? reinterpret_cast<const char*>(text) : "";
    }

    std::string extensions;
};

inline GLuint program(const char* vertex, const char* fragment)
{
    const GLuint made = glCreateProgram();

    for (const auto& [stage, text] : {std::pair{GL_VERTEX_SHADER, vertex}, std::pair{GL_FRAGMENT_SHADER, fragment}})
    {
        const GLuint shader = glCreateShader(static_cast<GLenum>(stage));
        GLint        good   = 0;
        glShaderSource(shader, 1, &text, nullptr);
        glCompileShader(shader);
        glGetShaderiv(shader, GL_COMPILE_STATUS, &good);

        if (good == 0)
        {
            char log[1024] = {};
            glGetShaderInfoLog(shader, sizeof(log), nullptr, log);
            probe::fatal("the GL ES reference's shader: %s", log);
        }

        glAttachShader(made, shader);
    }

    GLint good = 0;
    glLinkProgram(made);
    glGetProgramiv(made, GL_LINK_STATUS, &good);

    if (good == 0)
    {
        char log[1024] = {};
        glGetProgramInfoLog(made, sizeof(log), nullptr, log);
        probe::fatal("the GL ES reference's program: %s", log);
    }

    return made;
}

inline GLuint texture(GLenum format, int width, int height)
{
    GLuint made = 0;
    glGenTextures(1, &made);
    glBindTexture(GL_TEXTURE_2D, made);
    glTexStorage2D(GL_TEXTURE_2D, 1, format, width, height);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    return made;
}

/// A framebuffer with these colour targets and, when it isn't 0, a depth texture at `depthPoint`. It is bound.
inline GLuint framebuffer(const std::vector<GLuint>& colours, GLuint depth = 0, GLenum depthPoint = GL_DEPTH_ATTACHMENT)
{
    GLuint              made = 0;
    std::vector<GLenum> buffers;
    glGenFramebuffers(1, &made);
    glBindFramebuffer(GL_FRAMEBUFFER, made);

    for (size_t i = 0; i < colours.size(); ++i)
    {
        buffers.push_back(static_cast<GLenum>(GL_COLOR_ATTACHMENT0 + i));
        glFramebufferTexture2D(GL_FRAMEBUFFER, buffers.back(), GL_TEXTURE_2D, colours[i], 0);
    }

    if (depth != 0)
    {
        glFramebufferTexture2D(GL_FRAMEBUFFER, depthPoint, GL_TEXTURE_2D, depth, 0);
    }

    if (!buffers.empty())
    {
        glDrawBuffers(static_cast<GLsizei>(buffers.size()), buffers.data());
    }

    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
    {
        probe::fatal("the GL ES reference's framebuffer is not complete");
    }

    return made;
}

/// The pixels of a colour target, the first row that glReadPixels gives first; four numbers a pixel.
template <typename T>
[[nodiscard]] std::vector<T> pixels(int target, int width, int height)
{
    std::vector<T> read(static_cast<size_t>(width) * static_cast<size_t>(height) * 4);
    glReadBuffer(static_cast<GLenum>(GL_COLOR_ATTACHMENT0 + target));

    if constexpr (std::is_same_v<T, float>)
    {
        glReadPixels(0, 0, width, height, GL_RGBA, GL_FLOAT, read.data());
    }
    else
    {
        glReadPixels(0, 0, width, height, GL_RGBA_INTEGER, GL_UNSIGNED_INT, read.data());
    }

    if (const GLenum error = glGetError(); error != GL_NO_ERROR)
    {
        probe::fatal("the GL ES reference: error 0x%x", error);
    }

    return read;
}

// The shaders: the texts of shaders/probe_rules*, with uniforms at fixed locations where Vulkan has push constants.

inline constexpr const char* quadVertex = R"(#version 320 es
precision highp float;
layout(location = 0) uniform vec4 corners[4];
out vec2 uv;
void main()
{
    const uint order[6] = uint[6](0u, 1u, 2u, 0u, 2u, 3u);
    gl_Position = corners[order[gl_VertexID]];
    uv          = gl_Position.xy / gl_Position.w * 0.5 + 0.5;
}
)";

inline constexpr const char* rowsFragment = R"(#version 320 es
precision highp float;
layout(location = 4) uniform vec4 more; // the viewport's height
in vec2 uv;
layout(location = 0) out vec4 result;
void main()
{
    result = vec4(gl_FragCoord.xy, dFdy(uv.y * more.x), gl_FrontFacing ? 1.0 : 0.0);
}
)";

inline constexpr const char* colourFragment = R"(#version 320 es
precision highp float;
layout(location = 4) uniform vec4 more;
layout(location = 0) out vec4 result;
void main()
{
    result = more;
}
)";

inline constexpr const char* flatVertex = R"(#version 320 es
precision highp float;
layout(location = 4) uniform vec4 more; // a strip; how many triangles
flat out uint vertex;
void main()
{
    uint  i = uint(gl_VertexID);
    float n = more.y;
    vec2  p;
    if (more.x == 0.0)
        p = vec2((float(i / 3u) + (i % 3u == 1u ? 1.0 : 0.0)) / n, i % 3u == 2u ? 1.0 : 0.0);
    else
        p = vec2(float(i) / (n + 1.0), float(i & 1u));
    gl_Position = vec4(p * 2.0 - 1.0, 0.5, 1.0);
    vertex      = i;
}
)";

inline constexpr const char* flatFragment = R"(#version 320 es
precision highp float;
precision highp int;
flat in uint vertex;
layout(location = 0) out uvec4 result;
void main()
{
    result = uvec4(vertex, uint(gl_PrimitiveID), 0u, 1u);
}
)";

/// The depth texture's content, as bits: glReadPixels can't read depth in GL ES.
inline constexpr const char* depthFragment = R"(#version 320 es
precision highp float;
precision highp int;
precision highp sampler2D;
layout(binding = 0) uniform sampler2D depths;
layout(location = 0) out uvec4 result;
void main()
{
    result = uvec4(floatBitsToUint(texelFetch(depths, ivec2(gl_FragCoord.xy), 0).r), 0u, 0u, 1u);
}
)";

inline constexpr const char* cubeFragment = R"(#version 320 es
precision highp float;
precision highp int;
layout(binding = 0) uniform samplerCube cube;
layout(location = 0) out vec4 result;
void main()
{
    ivec2 p = ivec2(gl_FragCoord.xy);
    vec3  d = vec3(p.x * 7 % 17 - 8, p.y * 5 % 19 - 9, (p.x + p.y * 3) % 13 - 6) + vec3(0.3, 0.2, 0.1);
    result  = textureLod(cube, d, 0.0);
}
)";

inline constexpr const char* unsetVertex = R"(#version 320 es
precision highp float;
layout(location = 0) uniform vec4 corners[4];
layout(location = 5) in vec4 missing; // its array stays off
flat out vec4 seen;
void main()
{
    const uint order[6] = uint[6](0u, 1u, 2u, 0u, 2u, 3u);
    gl_Position = corners[order[gl_VertexID]];
    seen        = missing;
}
)";

inline constexpr const char* unsetFragment = R"(#version 320 es
precision highp float;
flat in vec4 seen;
layout(location = 0) out vec4 result;
void main()
{
    result = seen;
}
)";

inline constexpr const char* clipVertex = R"(#version 320 es
#extension GL_EXT_clip_cull_distance : require
precision highp float;
layout(location = 0) uniform vec4 corners[4];
layout(location = 8) uniform float distance;
out highp float gl_ClipDistance[2];
void main()
{
    const uint order[6] = uint[6](0u, 1u, 2u, 0u, 2u, 3u);
    gl_Position        = corners[order[gl_VertexID]];
    gl_ClipDistance[0] = distance;
    gl_ClipDistance[1] = 1.0;
}
)";
} // namespace gles
#endif
