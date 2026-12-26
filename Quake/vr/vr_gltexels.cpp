// vr_gltexels.cpp -- read-only shader storage read through buffer textures (OpenGL ES; quest2black, 2026-12-23).
//
// The Quest 2's Adreno 650 allows 4 storage blocks in a vertex shader and 4 in a fragment shader (the Quest 3's 12 and
// 12: its "GL limits:" line). A model's programs hold up to 9 and 5, the lit world's fragment shader 5: such a program
// does not link, and on the Quest a failed link is a console line, so what it draws is just not there. Where the driver
// offers fewer blocks than the heaviest program needs, the blocks in the table below -- each one a
// bare array of vec4 or uint, only read -- become buffer textures (samplerBuffer, core in ES 3.2): the same buffers,
// the same ranges, the same numbers, "Dents[i]" a texelFetch in the shader's text (rewrite, from VR_GLShaderSource's ES
// form) and GL_BindBufferRange's range given to the texture too (VR_GLTexelsBind). Left as storage: what is written,
// and the structs (instances, lights, decals), which fit in 4 by themselves.
//
// Every array has its own texture unit, past the ones the engine's textures use. The Quest 3 and the PC have room for
// the blocks: off there, their shaders' text untouched. Tests: vr_gltexels_test (the text), the reference's -gllimits.

#include "vr_gltexels.h"
#include "q_stdinc.h"
#include "sys.h"
#include "cmd.h"
#include "console.h"
#include "glquake.h"
#include "gl_texmgr.h"
#include "SDL_video.h"
#include "vr_strings.hpp"
#include "vr_testkit.hpp"
#include "Zancle/Base/Memcmp.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strchr.hpp"
#include "Zancle/Base/Strlen.hpp"
#include "Zancle/Base/Strstr.hpp"
#include "Zancle/String/String.hpp"

namespace qvr::gltexels
{
namespace
{
State texels; // seat-shared: the GL context's

struct Array
{
    const char* name;    // the block's one array
    int         binding; // the block's
    bool        words;   // uint, else vec4
};

// clang-format off
constexpr Array arrays[] = {
    // the models' vertex shader (gl_shaders.h, vr_glsl_alias.h)
    {"SmoothRest",     8,  false},
    {"SmoothSwing",    9,  false},
    {"PoseFrac",       11, true},
    {"Dents",          12, false},
    {"MotionPrev",     14, false},
    // the models' fragment shader (BarrelMasks stays storage: 3 blocks fit in 4, and with it as a texture too the whole
    // form had 17 samplers, one past OpenGL ES's 16)
    {"HumMasks",       4,  true},
    // the world's (vr_glsl_world.h)
    {"vert_cmd",       5,  true},
    {"cmd_call",       6,  true},
    {"PermDecalTable", 10, true},
    {"DecalReach",     12, true},
};
// clang-format on
static_assert(arrayCount == static_cast<int>(sizeof(arrays) / sizeof(arrays[0])));
constexpr int firstUnit = 32; // the engine's textures use the units up to 19

[[nodiscard]] bool wordChar(char c)
{
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '_';
}

[[nodiscard]] za::SizeT skipSpace(const char* s, za::SizeT i)
{
    while (s[i] == ' ' || s[i] == '\t' || s[i] == '\n' || s[i] == '\r')
    {
        i++;
    }
    return i;
}

// The table's array named by the whole word at s + i (-1: none); `end` past the word.
[[nodiscard]] int arrayAt(const char* s, za::SizeT i, za::SizeT& end)
{
    end = i;
    while (wordChar(s[end]))
    {
        end++;
    }
    for (int k = 0; k < arrayCount; k++)
    {
        if (ZA_STRLEN(arrays[k].name) == end - i && ZA_MEMCMP(arrays[k].name, s + i, end - i) == 0)
        {
            return k;
        }
    }
    return -1;
}

// A storage block's declaration at s + i holding one of the table's arrays and nothing else ("layout(std430, binding=N)
// restrict readonly buffer B { uint Name[]; };"): the array, `end` past it; -1 when it is another block's.
[[nodiscard]] int blockAt(const char* s, za::SizeT i, za::SizeT& end)
{
    constexpr const char* layoutStart = "layout(std430";
    if (!strings::startsWith(s + i, layoutStart))
    {
        return -1;
    }
    const char* const open  = ZA_STRCHR(s + i, '{');
    const char* const close = open ? ZA_STRCHR(open, '}') : nullptr;
    const char* const semi  = ZA_STRCHR(s + i, ';');
    if (!close || !semi || semi < open) // (a layout with no block of its own)
    {
        return -1;
    }
    za::SizeT  at    = skipSpace(s, static_cast<za::SizeT>(open + 1 - s));
    const bool words = strings::startsWith(s + at, "uint ");
    if (!words && !strings::startsWith(s + at, "vec4 "))
    {
        return -1;
    }
    at = skipSpace(s, at + 5);
    za::SizeT nameEnd;
    const int k = arrayAt(s, at, nameEnd);
    if (k < 0 || arrays[k].words != words || !strings::startsWith(s + nameEnd, "[];") ||
        skipSpace(s, nameEnd + 3) != static_cast<za::SizeT>(close - s))
    {
        return -1;
    }
    end = skipSpace(s, static_cast<za::SizeT>(close + 1 - s));
    end += s[end] == ';' ? 1 : 0;
    return k;
}

// s + i: an index's '['. The place past its ']' (0: none on the line).
[[nodiscard]] za::SizeT indexEnd(const char* s, za::SizeT i)
{
    int depth = 0;
    do
    {
        depth += s[i] == '[' ? 1 : s[i] == ']' ? -1 : 0;
        i++;
    } while (depth > 0 && s[i] && s[i] != '\n');
    return depth == 0 ? i : 0;
}

void rewriteInto(za::String& out, const char* s, za::SizeT length)
{
    for (za::SizeT i = 0; i < length;)
    {
        if (!wordChar(s[i]))
        {
            out += s[i++];
            continue;
        }
        za::SizeT end;
        if (const int block = blockAt(s, i, end); block >= 0)
        {
            out += va("layout(binding=%d) uniform highp %s %s;",
                      firstUnit + block,
                      arrays[block].words ? "usamplerBuffer" : "samplerBuffer",
                      arrays[block].name);
            i = end;
            continue;
        }
        const int k = arrayAt(s, i, end);
        if (k >= 0 && s[end] == '[')
        {
            if (const za::SizeT past = indexEnd(s, end))
            {
                out += "texelFetch(";
                out += arrays[k].name;
                out += ", int(";
                rewriteInto(out, s + end + 1, past - end - 2); // (an index may read another: cmd_call[vert_cmd[i]])
                out += arrays[k].words ? ")).x" : "))";
                i = past;
                continue;
            }
        }
        if (k >= 0 && strings::startsWith(s + end, ".length()"))
        {
            out += va("textureSize(%s)", arrays[k].name);
            i = end + ZA_STRLEN(".length()");
            continue;
        }
        out += za::String{s + i, end - i};
        i = end;
    }
}

// vr_gltexels_test: the shaders' own declarations and reads, as the rewrite must give them; and what it must leave.
void texelsTest_f()
{
    struct Case
    {
        const char* what;
        const char* in;
        const char* out;
    };
    static constexpr Case cases[] = {
        {"a one-line block of vec4",
         "layout(std430, binding=12) restrict readonly buffer DentBuffer { vec4 Dents[]; };\n",
         "layout(binding=35) uniform highp samplerBuffer Dents;\n"},
        {"a block of uint over lines",
         "	layout(std430, binding=11) restrict readonly buffer PoseFracBuffer\n	{\n		uint PoseFrac[];\n	};\n",
         "	layout(binding=34) uniform highp usamplerBuffer PoseFrac;\n"},
        {"reads",
         "vec4 c = Dents[i], m = Dents[i + 1u];",
         "vec4 c = texelFetch(Dents, int(i)), m = texelFetch(Dents, int(i + 1u));"},
        {"a component of a read", "flesh = Dents[fv >> 2u][fv & 3u];", "flesh = texelFetch(Dents, int(fv >> 2u))[fv & 3u];"},
        {"a read in an index",
         "int(cmd_call[vert_cmd[gl_VertexID]])",
         "int(texelFetch(cmd_call, int(texelFetch(vert_cmd, int(gl_VertexID)).x)).x)"},
        {"a length", "uint(DecalReach.length())", "uint(textureSize(DecalReach))"},
        {"a written block left",
         "layout(std430, binding=13) restrict writeonly buffer MotionCurBuffer { vec4 MotionCur[]; };\nMotionCur[i] = v;",
         "layout(std430, binding=13) restrict writeonly buffer MotionCurBuffer { vec4 MotionCur[]; };\nMotionCur[i] = v;"},
        {"a block with more in it left",
         "layout(std430, binding=11) restrict readonly buffer WorldHoleBuffer\n{\n	uint hole_boxes;\n	vec4 holes[];\n};\n",
         "layout(std430, binding=11) restrict readonly buffer WorldHoleBuffer\n{\n	uint hole_boxes;\n	vec4 holes[];\n};\n"},
        {"names that only hold one left", "vec4 aDents[2]; // Dents: see DentsX[1]", "vec4 aDents[2]; // Dents: see DentsX[1]"},
    };
    testkit::Tally t;
    for (const Case& c : cases)
    {
        const za::String got = rewriteText(c.in);
        t.check(got == c.out, "vr_gltexels_test", va("%s: \"%s\"", c.what, got.cStr()));
    }
    Con_Printf("vr_gltexels_test: buffer textures for the shaders' storage are %s in this run\n", on() ? "on" : "off");
    t.verdict("vr_gltexels_test");
}

} // namespace

za::String rewriteText(const char* text)
{
    za::String out;
    rewriteInto(out, text, ZA_STRLEN(text));
    return out;
}

za::String rewrite(const za::String& text)
{
    return state().on ? rewriteText(text.cStr()) : text;
}

bool on()
{
    return state().on;
}

void turnOn()
{
    if (state().on)
    {
        return;
    }
    state().texBufferRange = reinterpret_cast<TexBufferRangeFn>(SDL_GL_GetProcAddress("glTexBufferRange"));
    if (!state().texBufferRange) // (core in ES 3.2 and GL 4.3)
    {
        Con_Warning("GL storage limits: no glTexBufferRange: the models' programs may fail to link\n");
        return;
    }
    glGenTextures(arrayCount, state().textures);
    for (int k = 0; k < arrayCount; k++)
    {
        GL_BindNative(GL_TEXTURE0 + firstUnit + k, GL_TEXTURE_BUFFER, state().textures[k]);
    }
    state().on = true;
}

extern "C" void VR_GLTexelsBind(GLuint binding, GLuint buffer, GLintptr offset, GLsizeiptr size)
{
    if (!state().on || !buffer || size <= 0)
    {
        return;
    }
    for (int k = 0; k < arrayCount; k++)
    {
        if (static_cast<GLuint>(arrays[k].binding) == binding)
        {
            GL_BindNative(GL_TEXTURE0 + firstUnit + k, GL_TEXTURE_BUFFER, state().textures[k]);
            state().texBufferRange(GL_TEXTURE_BUFFER, arrays[k].words ? GL_R32UI : GL_RGBA32F, buffer, offset, size);
        }
    }
}

// (the ranges GL_Upload and the mesh pools give are aligned for storage: for buffer textures too while on)
extern "C" int VR_GLTexelsAlign(void)
{
    GLint align = 1;
    if (state().on)
    {
        glGetIntegerv(GL_TEXTURE_BUFFER_OFFSET_ALIGNMENT, &align);
    }
    return align;
}

extern "C" void VR_GLTexelsInit(void)
{
    Cmd_AddCommand("vr_gltexels_test", texelsTest_f);
}

State& state()
{
    return texels;
}

} // namespace qvr::gltexels
