// vr_gllimits.cpp -- the driver's shader storage limits, and the optional features that need more than it offers.
//
// ssbo16 (2026-12-05): an Intel Iris Plus (GL 4.3, 16 storage buffer bindings, 16 storage blocks per stage) refused the
// alias fragment shader: its hot barrels' and recolours' masks were on bindings 16 and 17. Every binding is under 16
// now (qvr_checks glsl_bindings keeps it so); what we target: 16 storage bindings and 16 storage blocks per stage (the
// smallest a GPU we run on offers: Intel's), 24 uniform buffer bindings and 8 image units (ES 3.1's minimums).
//
// Fewer than that: OpenGL ES GPUs before the Quest 3's (the Quest 2's Adreno 650: 4 blocks in a vertex, 4 in a fragment
// shader, 24 in a compute shader): the read-only arrays become buffer textures there (vr_gltexels.cpp), and all fits.
//
// VR_GLLimitsDecide (GL_Init, before the shaders): the limits read, "-gllimits <bindings> <blocks per stage> [<fragment
// blocks> [<compute blocks>]]" setting them (a smaller GPU's, for tests: -gllimits 24 4 4 24 the Quest 2's); an
// optional feature whose binding is past them, or whose stage would hold more blocks than they allow, is left out of
// the shaders (its QVR_NO_SSBO_* define, VR_GLLimitDefines) and its buffer not bound, said in the console and
// gl_startup.log. Never an error for a limit.
//
// vr_gl_limits_audit [1] (Debug > Profiling and Memory's tests; 1: every program's line): every linked program's
// storage and uniform blocks against the limits in effect (the driver's, or -gllimits'), and the heaviest stages
// against heaviestBlocks (the table the decisions use); its verdict line "vr_gl_limits_audit: N programs, M over".

#include "vr_gllimits.h"
#include "vr_gltexels.h"
#include "vr_api_fs.h"
#include "vr_api_runtime.h"
#include "q_stdinc.h"
#include "common.h"
#include "strl_fn.h"
#include "cmd.h"
#include "console.h"
#include "q_gl.h"
#include "SDL_video.h"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Math/MinMax.hpp"

extern "C" void VR_GLStep(const char* fmt, ...);

namespace
{

enum Stage
{
    stageVertex,
    stageFragment,
    stageCompute,
    stageCount
};

constexpr const char* stageNames[stageCount] = {"vertex", "fragment", "compute"};

struct Feature
{
    const char* name;
    const char* define;
    int         binding;
    Stage       stage;
    const char* without;
};

// In the order they are left out when a stage has too many blocks.
constexpr Feature features[QVR_GLFEAT_COUNT] = {
    {"hot barrels' masks", "QVR_NO_SSBO_BARRELMASK", QVR_SSBO_BINDING_BARRELMASK, stageFragment, "barrels glow whole"},
    {"recolour masks", "QVR_NO_SSBO_HUMMASK", QVR_SSBO_BINDING_HUMMASK, stageFragment, "no armed humanoids' recolours"},
};

// The most storage blocks one program's stage holds, every feature on (2026-12-05: the ES "alias body" form's vertex
// 9, the PC's alias 8; the alias program's fragment 5; cull/mark's compute 5; vr_gl_limits_audit checks it against
// every program linked, -glescompat for the ES forms).
constexpr int heaviestBlocks[stageCount] = {9, 5, 5};
// The most a program without the optional features holds (the ES "alias body" form's vertex 9, the lit world's fragment
// 5 since the carved boxes, cull/mark's compute 5): turning features off goes no lower.
constexpr int floorBlocks[stageCount] = {9, 5, 5};
// Both with the read-only arrays as buffer textures (vr_gltexels.cpp).
constexpr int texelBlocks[stageCount] = {qvr::gltexels::vertexBlocks, qvr::gltexels::fragmentBlocks, 5};

[[nodiscard]] int heaviest(int stage)
{
    return qvr::gltexels::on() ? texelBlocks[stage] : heaviestBlocks[stage];
}
[[nodiscard]] int floorOf(int stage)
{
    return qvr::gltexels::on() ? texelBlocks[stage] : floorBlocks[stage];
}

// The GL names (q_glapi.h: GL 4.3's program interface queries, also ES 3.1's).
constexpr GLenum refByVertex        = GL_REFERENCED_BY_VERTEX_SHADER;
constexpr GLenum refByFragment      = GL_REFERENCED_BY_FRAGMENT_SHADER;
constexpr GLenum refByCompute       = GL_REFERENCED_BY_COMPUTE_SHADER;
constexpr GLenum maxUboBindings     = GL_MAX_UNIFORM_BUFFER_BINDINGS;
constexpr GLenum maxVertexUbos      = GL_MAX_VERTEX_UNIFORM_BLOCKS;
constexpr GLenum maxFragmentUbos    = GL_MAX_FRAGMENT_UNIFORM_BLOCKS;
constexpr GLenum maxComputeUbos     = GL_MAX_COMPUTE_UNIFORM_BLOCKS;
constexpr GLenum maxVertexSsbos     = GL_MAX_VERTEX_SHADER_STORAGE_BLOCKS;
constexpr GLenum maxFragmentSsbos   = GL_MAX_FRAGMENT_SHADER_STORAGE_BLOCKS;
constexpr GLenum maxComputeSsbos    = GL_MAX_COMPUTE_SHADER_STORAGE_BLOCKS;
constexpr GLenum maxCombinedSsbos   = GL_MAX_COMBINED_SHADER_STORAGE_BLOCKS;
constexpr GLenum maxSsboBindings    = GL_MAX_SHADER_STORAGE_BUFFER_BINDINGS;
constexpr GLenum linkStatus         = GL_LINK_STATUS;
constexpr GLenum programLabel       = GL_PROGRAM;
constexpr GLenum ssboInterface      = GL_SHADER_STORAGE_BLOCK;
constexpr GLenum uboInterface       = GL_UNIFORM_BLOCK;
constexpr GLenum activeResources    = GL_ACTIVE_RESOURCES;
constexpr GLenum bufferBindingProp  = GL_BUFFER_BINDING;
constexpr GLuint programNamesToScan = 16384; // the audit's program names, 1 up (glIsProgram)

struct Limits
{
    int ssboBindings           = 0;
    int ssboBlocks[stageCount] = {};
    int ssboCombined           = 0;
    int uboBindings            = 0;
    int uboBlocks[stageCount]  = {};
    int simulatedBindings      = 0; // -gllimits (0: none)
    int simulatedBlocks        = 0;
    int simulatedFragment      = 0;
    int simulatedCompute       = 0;
};

struct State
{
    Limits               limits;
    bool                 decided              = false;
    bool                 commandAdded         = false;
    bool                 on[QVR_GLFEAT_COUNT] = {true, true};
    char                 defines[256]         = {};
    qvr::gltexels::State texels; // the arrays read as buffer textures (vr_gltexels.cpp)
};

State gllimits; // seat-shared: the GL context's limits, one for every seat

using IsProgramFn      = GLboolean(APIENTRY*)(GLuint);
using GetProgramivFn   = void(APIENTRY*)(GLuint, GLenum, GLint*);
using GetInterfaceFn   = void(APIENTRY*)(GLuint, GLenum, GLenum, GLint*);
using GetResourceFn    = void(APIENTRY*)(GLuint, GLenum, GLuint, GLsizei, const GLenum*, GLsizei, GLsizei*, GLint*);
using GetObjectLabelFn = void(APIENTRY*)(GLenum, GLuint, GLsizei, GLsizei*, GLchar*);

int readLimit(GLenum name)
{
    GLint v = 0;
    glGetIntegerv(name, &v);
    return v;
}

int lowered(int driver, int simulated)
{
    return simulated > 0 ? za::min(driver, simulated) : driver;
}

void readLimits(Limits& l)
{
    // "-gllimits <bindings> <blocks per stage> [<fragment blocks> [<compute blocks>]]" (0: the driver's)
    l.simulatedBindings = l.simulatedBlocks = l.simulatedFragment = l.simulatedCompute = 0;
    const int at                                                                       = COM_CheckParm("-gllimits");
    if (at && at < com_argc - 2)
    {
        l.simulatedBindings = Q_atoi(com_argv[at + 1]);
        l.simulatedBlocks   = Q_atoi(com_argv[at + 2]);
        const auto more     = [at](int i)
        {
            const char* s = at < com_argc - i ? com_argv[at + i] : "";
            return s[0] >= '0' && s[0] <= '9' ? Q_atoi(s) : 0;
        };
        l.simulatedFragment = more(3);
        l.simulatedCompute  = l.simulatedFragment ? more(4) : 0;
    }
    l.ssboBindings              = lowered(readLimit(maxSsboBindings), l.simulatedBindings);
    l.ssboBlocks[stageVertex]   = lowered(readLimit(maxVertexSsbos), l.simulatedBlocks);
    l.ssboBlocks[stageFragment] = lowered(lowered(readLimit(maxFragmentSsbos), l.simulatedBlocks), l.simulatedFragment);
    l.ssboBlocks[stageCompute]  = lowered(readLimit(maxComputeSsbos),
                                          l.simulatedCompute ? l.simulatedCompute : l.simulatedBlocks);
    l.ssboCombined              = readLimit(maxCombinedSsbos);
    l.uboBindings               = readLimit(maxUboBindings);
    l.uboBlocks[stageVertex]    = readLimit(maxVertexUbos);
    l.uboBlocks[stageFragment]  = readLimit(maxFragmentUbos);
    l.uboBlocks[stageCompute]   = readLimit(maxComputeUbos);
}

void auditCommand();

} // namespace

qvr::gltexels::State& qvr::gltexels::state()
{
    return gllimits.texels;
}

extern "C" void VR_GLLimitsDecide(void)
{
    State& s = gllimits;
    readLimits(s.limits);
    const Limits& l = s.limits;
    if (VR_GLESForm(VR_GLES_FORM_GLSL) && (l.ssboBlocks[stageVertex] < heaviestBlocks[stageVertex] ||
                                           l.ssboBlocks[stageFragment] < heaviestBlocks[stageFragment]))
    {
        qvr::gltexels::turnOn();
        VR_GLStep("storage limits: vertex %d, fragment %d blocks: the shaders' read-only arrays %s",
                  l.ssboBlocks[stageVertex],
                  l.ssboBlocks[stageFragment],
                  qvr::gltexels::on() ? "through buffer textures" : "left as storage (no glTexBufferRange)");
        Con_SafePrintf("GL storage limits: %d vertex, %d fragment blocks a shader (%d, %d needed): the read-only arrays %s\n",
                       l.ssboBlocks[stageVertex],
                       l.ssboBlocks[stageFragment],
                       heaviestBlocks[stageVertex],
                       heaviestBlocks[stageFragment],
                       qvr::gltexels::on() ? "through buffer textures" : "left as storage: programs may fail to link");
    }
    for (int f = 0; f < QVR_GLFEAT_COUNT; f++)
    {
        s.on[f] = features[f].binding < l.ssboBindings;
    }
    for (int st = 0; st < stageCount; st++)
    {
        int blocks = heaviest(st);
        for (int f = 0; f < QVR_GLFEAT_COUNT; f++)
        {
            blocks -= (features[f].stage == st && !s.on[f]) ? 1 : 0;
        }
        for (int f = 0; f < QVR_GLFEAT_COUNT && blocks > l.ssboBlocks[st]; f++)
        {
            if (features[f].stage == st && s.on[f])
            {
                s.on[f] = false;
                blocks--;
            }
        }
        blocks = za::max(blocks, floorOf(st));
        if (blocks > l.ssboBlocks[st])
        {
            Con_Warning("GL storage limits: %d %s blocks needed, the driver offers %d: a program may fail to link\n",
                        blocks,
                        stageNames[st],
                        l.ssboBlocks[st]);
            VR_GLStep("storage limits: %d %s blocks needed, %d offered", blocks, stageNames[st], l.ssboBlocks[st]);
        }
    }
    s.defines[0] = 0;
    if (qvr::gltexels::on())
    {
        q_strlcat(s.defines, "#define QVR_FEW_STORAGE_BLOCKS 1\n", sizeof(s.defines)); // (gl_shaders.h, the world's fragment)
    }
    int off = 0;
    for (int f = 0; f < QVR_GLFEAT_COUNT; f++)
    {
        if (!s.on[f])
        {
            q_strlcat(s.defines, "#define ", sizeof(s.defines));
            q_strlcat(s.defines, features[f].define, sizeof(s.defines));
            q_strlcat(s.defines, "\n", sizeof(s.defines));
            Con_Warning("GL storage limits: %s off (%s): binding %d, %d %s blocks (bindings %d, blocks %d)\n",
                        features[f].name,
                        features[f].without,
                        features[f].binding,
                        heaviest(features[f].stage),
                        stageNames[features[f].stage],
                        l.ssboBindings,
                        l.ssboBlocks[features[f].stage]);
            off++;
        }
    }
    VR_GLStep("storage limits: bindings %d, blocks vertex %d, fragment %d, compute %d%s; %d feature(s) off%s%s",
              l.ssboBindings,
              l.ssboBlocks[stageVertex],
              l.ssboBlocks[stageFragment],
              l.ssboBlocks[stageCompute],
              (l.simulatedBindings || l.simulatedBlocks || l.simulatedFragment) ? " (-gllimits)" : "",
              off,
              off ? ": " : "",
              off ? s.defines : "");
    s.decided = true;
    if (!s.commandAdded)
    {
        Cmd_AddCommand("vr_gl_limits_audit", auditCommand);
        s.commandAdded = true;
    }
}

extern "C" int VR_GLFeatureOn(int feature)
{
    return feature < 0 || feature >= QVR_GLFEAT_COUNT || gllimits.on[feature] ? 1 : 0;
}

extern "C" const char* VR_GLLimitDefines(void)
{
    return gllimits.defines;
}

namespace
{

struct ProgramBlocks
{
    int ssbo[stageCount]     = {};
    int ubo[stageCount]      = {};
    int ssboMaxBinding       = -1;
    int uboMaxBinding        = -1;
    int duplicate            = -1; // a binding two storage blocks share (-1: none)
    int samplers[stageCount] = {};
};

template <typename Fn>
Fn proc(const char* name)
{
    return reinterpret_cast<Fn>(SDL_GL_GetProcAddress(name));
}

void countBlocks(GetInterfaceFn iface, GetResourceFn resource, GLuint program, GLenum interfaceName, ProgramBlocks& b)
{
    const bool ssbo  = interfaceName == ssboInterface;
    GLint      count = 0;
    iface(program, interfaceName, activeResources, &count);
    za::U32 seen = 0; // the storage bindings 0..31 taken
    for (GLint i = 0; i < count; i++)
    {
        const GLenum props[4] = {bufferBindingProp, refByVertex, refByFragment, refByCompute};
        GLint        v[4]     = {-1, 0, 0, 0};
        resource(program, interfaceName, static_cast<GLuint>(i), 4, props, 4, nullptr, v);
        int* perStage = ssbo ? b.ssbo : b.ubo;
        for (int st = 0; st < stageCount; st++)
        {
            perStage[st] += v[1 + st] ? 1 : 0;
        }
        int& maxBinding = ssbo ? b.ssboMaxBinding : b.uboMaxBinding;
        maxBinding      = za::max(maxBinding, static_cast<int>(v[0]));
        if (ssbo && v[0] >= 0 && v[0] < 32)
        {
            const za::U32 bit = 1u << static_cast<za::U32>(v[0]);
            b.duplicate       = (seen & bit) ? static_cast<int>(v[0]) : b.duplicate;
            seen |= bit;
        }
    }
}

// The program's samplers in use, a stage each: OpenGL ES promises 16 a stage, and the Quests' Adrenos have no more (the
// buffer textures of vr_gltexels.cpp are samplers too).
constexpr int esSamplers = 16;

[[nodiscard]] bool samplerType(GLint type)
{
    return (type >= 0x8B5D && type <= 0x8B64) || (type >= 0x8DC0 && type <= 0x8DC5) ||
           (type >= 0x8DC9 && type <= 0x8DD8) || (type >= 0x900C && type <= 0x900F) || (type >= 0x9108 && type <= 0x910D);
}

void countSamplers(GetInterfaceFn iface, GetResourceFn resource, GLuint program, ProgramBlocks& b)
{
    GLint count = 0;
    iface(program, GL_UNIFORM, activeResources, &count);
    for (GLint i = 0; i < count; i++)
    {
        const GLenum props[5] = {GL_TYPE, GL_ARRAY_SIZE, refByVertex, refByFragment, refByCompute};
        GLint        v[5]     = {};
        resource(program, GL_UNIFORM, static_cast<GLuint>(i), 5, props, 5, nullptr, v);
        for (int st = 0; st < stageCount && samplerType(v[0]); st++)
        {
            b.samplers[st] += v[2 + st] ? v[1] : 0;
        }
    }
}

void auditCommand()
{
    const State&  s         = gllimits;
    const Limits& l         = s.limits;
    const bool    verbose   = Cmd_Argc() > 1 && Q_atoi(Cmd_Argv(1)) != 0;
    const auto    isProgram = proc<IsProgramFn>("glIsProgram");
    const auto    programiv = proc<GetProgramivFn>("glGetProgramiv");
    const auto    iface     = proc<GetInterfaceFn>("glGetProgramInterfaceiv");
    const auto    resource  = proc<GetResourceFn>("glGetProgramResourceiv");
    const auto    getLabel  = proc<GetObjectLabelFn>("glGetObjectLabel");
    if (!s.decided || !isProgram || !programiv || !iface || !resource)
    {
        Con_Printf("vr_gl_limits_audit: 0 programs, 1 over (no GL 4.3 program queries)\n");
        return;
    }
    int  programs = 0, over = 0;
    int  mostSamplers             = 0;
    int  most[stageCount]         = {};
    char mostName[stageCount][96] = {};
    for (GLuint p = 1; p <= programNamesToScan; p++)
    {
        if (!isProgram(p))
        {
            continue;
        }
        GLint linked = 0;
        programiv(p, linkStatus, &linked);
        if (!linked)
        {
            continue;
        }
        char name[96] = "?";
        if (getLabel)
        {
            getLabel(programLabel, p, sizeof(name), nullptr, name);
            name[0] = name[0] ? name[0] : '?';
        }
        ProgramBlocks b;
        countBlocks(iface, resource, p, ssboInterface, b);
        countBlocks(iface, resource, p, uboInterface, b);
        countSamplers(iface, resource, p, b);
        programs++;
        bool bad = b.ssboMaxBinding >= l.ssboBindings || b.uboMaxBinding >= l.uboBindings || b.duplicate >= 0 ||
                   b.ssbo[0] + b.ssbo[1] + b.ssbo[2] > l.ssboCombined;
        for (int st = 0; st < stageCount; st++)
        {
            bad          = bad || b.ssbo[st] > l.ssboBlocks[st] || b.ubo[st] > l.uboBlocks[st] ||
                           (VR_GLESForm(VR_GLES_FORM_GLSL) && b.samplers[st] > esSamplers);
            mostSamplers = za::max(mostSamplers, b.samplers[st]);
            if (b.ssbo[st] > most[st])
            {
                most[st] = b.ssbo[st];
                q_strlcpy(mostName[st], name, sizeof(mostName[st]));
            }
        }
        over += bad ? 1 : 0;
        if (bad || verbose)
        {
            Con_Printf(
                "limits_audit: %s%s: storage vs %d fs %d cs %d, binding <= %d%s; uniform vs %d fs %d cs %d, "
                "binding <= %d; samplers vs %d fs %d cs %d\n",
                bad ? "OVER " : "",
                name,
                b.ssbo[stageVertex],
                b.ssbo[stageFragment],
                b.ssbo[stageCompute],
                b.ssboMaxBinding,
                b.duplicate >= 0 ? " (two blocks share one)" : "",
                b.ubo[stageVertex],
                b.ubo[stageFragment],
                b.ubo[stageCompute],
                b.uboMaxBinding,
                b.samplers[stageVertex],
                b.samplers[stageFragment],
                b.samplers[stageCompute]);
        }
    }
    int stale = 0;
    for (int st = 0; st < stageCount; st++)
    {
        // A stage heavier than the table says: its decisions would let a program past the limits (heaviestBlocks).
        int expected = heaviest(st);
        for (int f = 0; f < QVR_GLFEAT_COUNT; f++)
        {
            expected -= (features[f].stage == st && !s.on[f]) ? 1 : 0;
        }
        expected = za::max(expected, floorOf(st));
        stale += most[st] > expected ? 1 : 0;
        Con_Printf("limits_audit: heaviest %s stage %d storage blocks (%s), the table's %d%s\n",
                   stageNames[st],
                   most[st],
                   mostName[st][0] ? mostName[st] : "-",
                   expected,
                   most[st] > expected ? ": STALE (heaviestBlocks, vr_gllimits.cpp)" : "");
    }
    Con_Printf("limits_audit: at most %d samplers in a stage (OpenGL ES: %d)\n", mostSamplers, esSamplers);
    Con_Printf("vr_gl_limits_audit: %d programs, %d over (bindings %d, storage blocks vs %d fs %d cs %d%s)\n",
               programs,
               over + stale,
               l.ssboBindings,
               l.ssboBlocks[stageVertex],
               l.ssboBlocks[stageFragment],
               l.ssboBlocks[stageCompute],
               (l.simulatedBindings || l.simulatedBlocks || l.simulatedFragment) ? ", -gllimits" : "");
}

} // namespace
