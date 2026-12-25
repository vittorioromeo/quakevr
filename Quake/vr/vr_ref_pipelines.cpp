// vr_ref_pipelines.cpp -- see vr_ref.hpp: with QVR_REF_PIPELINES=<file>[|<n>] in the environment, each different
// (program, state, pass) that a draw or a dispatch is made with is added to the file, once a run: OpenGL's own state
// read back at the call, as numbers. Misc/quakevr/vulkan/pipelines.py puts the runs' files together and names the state
// as the port does. Reading the state costs some 60 calls a draw, so after the first frames only every n-th frame is
// looked at (4).
//
// A line: fields separated by tabs, each `key=value`:
//   program  its GL label            site   file:line            mode    the primitives (dispatch: a compute program)
//   when     start | play: made before the first map stood, or in one
//   blend    off | srcRGB,dstRGB,srcA,dstA,eqRGB,eqA (a second draw buffer's after a '/')
//   cmask    colour writes as bits, a draw buffer each            drawn   colour outputs written
//   depth    off | func,write     clamp 0|1      offset off | factor,units
//   stencil  off | func,ref,readmask,writemask,fail,zfail,zpass   (the back face's after a '/' when it differs)
//   cull     off | face           front 0x900 clockwise          wire 0|1
//   samples  the target's; shading 0|1 (each sample shaded); atoc 0|1
//   clips    the clip distances that are on, as bits
//   layout   each attribute on: index:size,type,norm,integer,stride,offset,divisor
//   fbo      the framebuffer's label; colour, zs: label|format|samples|views of what is attached

#include "vr_ref.hpp"

#include "console.h"
#include "glquake.h"
#include "vr_device.hpp"
#include "vr_glutil.hpp"
#include "vr_seat_ctx.hpp"
#include "vr_strings.hpp"

#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/Macros.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/UIntPtrT.hpp"
#include "Zancle/Container/AnkerlUnorderedDense.hpp"

#include "SDL_video.h"

#include <stdio.h>
#include <stdlib.h>

namespace qvr::ref
{
namespace
{

using GetVertexAttribivFn        = void(APIENTRY*)(GLuint, GLenum, GLint*);
using GetVertexAttribPointervFn  = void(APIENTRY*)(GLuint, GLenum, void**);
using GetIntegeriFn              = void(APIENTRY*)(GLenum, GLuint, GLint*);
using GetBooleaniFn              = void(APIENTRY*)(GLenum, GLuint, GLboolean*);
using GetFramebufferAttachmentFn = void(APIENTRY*)(GLenum, GLenum, GLenum, GLint*);
using GetObjectParameterFn       = void(APIENTRY*)(GLuint, GLenum, GLint*);
using GetTextureLevelParameterFn = void(APIENTRY*)(GLuint, GLint, GLenum, GLint*);

constexpr int firstFrames = 30; // all looked at: what is drawn once, as a map starts

struct Target
{
    za::String text;
    int        colours{0};
};

struct Pipelines
{
    bool                                           looked{false};
    FILE*                                          file{nullptr};
    int                                            every{4};
    unsigned                                       frame{0};  // the last frame a draw came in
    int                                            frames{0}; // frames counted since the last map
    const void*                                    world{nullptr};
    ankerl::unordered_dense::map<za::String, bool> seen;
    ankerl::unordered_dense::map<GLuint, Target>   targets; // this frame's framebuffers, described
    GetVertexAttribivFn                            attrib{nullptr};
    GetVertexAttribPointervFn                      attribPointer{nullptr};
    GetIntegeriFn                                  integeri{nullptr};
    GetBooleaniFn                                  booleani{nullptr};
    GetFramebufferAttachmentFn                     attachment{nullptr};
    GetTextureLevelParameterFn                     textureLevel{nullptr};
    GetObjectParameterFn                           renderbuffer{nullptr};
};
mem::Device<Pipelines> rec;

template <typename Fn>
void get(Fn& fn, const char* name)
{
    fn = reinterpret_cast<Fn>(SDL_GL_GetProcAddress(name));
}

void look()
{
    rec.looked      = true;
    const char* env = getenv("QVR_REF_PIPELINES");
    if (!env || !*env)
    {
        return;
    }
    za::String path{env};
    for (za::SizeT i = 0; i < path.size(); i++)
    {
        if (path[i] == '|')
        {
            rec.every = q_max(1, Q_atoi(path.cStr() + i + 1));
            path.erase(i);
            break;
        }
    }
    get(rec.attrib, "glGetVertexAttribiv");
    get(rec.attribPointer, "glGetVertexAttribPointerv");
    get(rec.integeri, "glGetIntegeri_v");
    get(rec.booleani, "glGetBooleani_v");
    get(rec.attachment, "glGetFramebufferAttachmentParameteriv");
    get(rec.textureLevel, "glGetTextureLevelParameteriv");
    get(rec.renderbuffer, "glGetNamedRenderbufferParameteriv");
    if (!rec.attrib || !rec.attribPointer || !rec.integeri || !rec.booleani || !rec.attachment || !rec.textureLevel ||
        !rec.renderbuffer)
    {
        Con_Warning("QVR_REF_PIPELINES: needs OpenGL 4.5's queries\n");
        return;
    }
    rec.file = fopen(path.cStr(), "ab");
    if (!rec.file)
    {
        Con_Warning("QVR_REF_PIPELINES: cannot write %s\n", path.cStr());
    }
}

[[nodiscard]] GLint integer(GLenum name)
{
    GLint v[4]{};
    glGetIntegerv(name, v);
    return v[0];
}

[[nodiscard]] int on(GLenum cap)
{
    return glIsEnabled(cap) ? 1 : 0;
}

void appendAttachment(za::String& out, GLenum point)
{
    GLint type = 0, name = 0, level = 0, views = 0, layered = 0;
    rec.attachment(GL_DRAW_FRAMEBUFFER, point, 0x8CD0, &type); // GL_FRAMEBUFFER_ATTACHMENT_OBJECT_TYPE
    if (type == 0)
    {
        out += "none";
        return;
    }
    if (type == 0x8218) // GL_FRAMEBUFFER_DEFAULT
    {
        out += "window";
        return;
    }
    GLint format = 0, samples = 0;
    rec.attachment(GL_DRAW_FRAMEBUFFER, point, 0x8CD1, &name);
    if (type == GL_RENDERBUFFER)
    {
        rec.renderbuffer(static_cast<GLuint>(name), 0x8D44, &format);
        rec.renderbuffer(static_cast<GLuint>(name), 0x8CAB, &samples);
    }
    else
    {
        rec.attachment(GL_DRAW_FRAMEBUFFER, point, 0x8CD2, &level);   // .._TEXTURE_LEVEL
        rec.attachment(GL_DRAW_FRAMEBUFFER, point, 0x8DA7, &layered); // GL_FRAMEBUFFER_ATTACHMENT_LAYERED
        rec.attachment(GL_DRAW_FRAMEBUFFER, point, 0x9630, &views);   // .._TEXTURE_NUM_VIEWS_OVR
        rec.textureLevel(static_cast<GLuint>(name), level, GL_TEXTURE_INTERNAL_FORMAT, &format);
        rec.textureLevel(static_cast<GLuint>(name), level, GL_TEXTURE_SAMPLES, &samples);
    }
    const za::String label = labelOf(type == GL_RENDERBUFFER ? 0x8D41 : 0x1702, static_cast<GLuint>(name));
    strings::appendf(out,
                     "%s|%s|%d|%s%d",
                     label.empty() ? "?" : label.cStr(),
                     formatName(format).cStr(),
                     q_max(samples, 1),
                     layered && !views ? "layered" : "",
                     q_max(views, 1));
}

[[nodiscard]] const Target& target()
{
    const GLuint fbo   = static_cast<GLuint>(integer(GL_DRAW_FRAMEBUFFER_BINDING));
    const auto   found = rec.targets.find(fbo);
    if (found != rec.targets.end())
    {
        return found->second;
    }
    Target      made;
    za::String& out = made.text;
    if (fbo == 0)
    {
        out          = "fbo=window\tcolour=window\tzs=window";
        made.colours = 1;
    }
    else
    {
        const za::String label = labelOf(0x8D40, fbo); // GL_FRAMEBUFFER
        strings::appendf(out, "fbo=%s\tcolour=", label.empty() ? "?" : label.cStr());
        int& colours = made.colours;
        for (int i = 0; i < 8; i++)
        {
            const GLint buffer = integer(0x8825 + static_cast<GLenum>(i)); // GL_DRAW_BUFFER0
            if (buffer < GL_COLOR_ATTACHMENT0 || buffer >= GL_COLOR_ATTACHMENT0 + 8)
            {
                continue;
            }
            out += colours++ ? "/" : "";
            appendAttachment(out, static_cast<GLenum>(buffer));
        }
        out += colours ? "" : "none";
        out += "\tzs=";
        appendAttachment(out, GL_DEPTH_ATTACHMENT);
    }
    // (the draw buffers are the framebuffer's own state; one whose attachments change in the frame keeps its formats)
    return rec.targets[fbo] = ZA_MOVE(made);
}

void appendStencil(za::String& out, bool back)
{
    static constexpr GLenum front[] = {0x0B92, 0x0B97, 0x0B93, 0x0B98, 0x0B94, 0x0B95, 0x0B96};
    static constexpr GLenum rear[]  = {0x8800, 0x8CA3, 0x8CA4, 0x8CA5, 0x8801, 0x8802, 0x8803};
    for (int i = 0; i < 7; i++)
    {
        strings::appendf(out, "%s0x%X", i ? "," : "", static_cast<unsigned>(integer((back ? rear : front)[i])));
    }
}

void appendLayout(za::String& out)
{
    struct Attrib
    {
        GLint   v[7]; // size, type, normalized, integer, stride, divisor, buffer
        za::U64 at;
        int     index;
    };
    static constexpr GLenum names[] = {0x8623, 0x8625, 0x886A, 0x88FD, 0x8624, 0x88FE, 0x889F};
    Attrib                  attribs[16];
    int                     count = 0;
    for (int i = 0; i < 16; i++)
    {
        GLint enabled = 0;
        rec.attrib(static_cast<GLuint>(i), 0x8622, &enabled);
        if (!enabled)
        {
            continue;
        }
        Attrib& a = attribs[count++];
        a.index   = i;
        for (int n = 0; n < 7; n++)
        {
            a.v[n] = 0;
            rec.attrib(static_cast<GLuint>(i), names[n], &a.v[n]);
        }
        void* offset = nullptr;
        rec.attribPointer(static_cast<GLuint>(i), 0x8645, &offset);
        a.at = reinterpret_cast<za::UIntPtrT>(offset);
    }
    // (the offset within one vertex: where in the buffer the draw's vertices start is the draw's, not the layout's)
    for (int i = 0; i < count; i++)
    {
        const Attrib& a     = attribs[i];
        za::U64       start = a.at;
        for (int k = 0; k < count; k++)
        {
            const Attrib& b = attribs[k];
            if (b.v[6] == a.v[6] && b.v[4] == a.v[4] && b.at < start)
            {
                start = b.at;
            }
        }
        const za::U64 within = a.v[4] > 0 ? (a.at - start) % static_cast<za::U64>(a.v[4]) : a.at - start;
        strings::appendf(out,
                         "%s%d:%d,0x%X,%d,%d,%d,%d,%d",
                         i ? ";" : "",
                         a.index,
                         a.v[0],
                         static_cast<unsigned>(a.v[1]),
                         a.v[2],
                         a.v[3],
                         a.v[4],
                         static_cast<int>(within),
                         a.v[5]);
    }
    out += count ? "" : "none";
}

[[nodiscard]] const char* siteFile(const char* file)
{
    const char* name = file;
    for (const char* c = file; *c; c++)
    {
        name = *c == '/' || *c == '\\' ? c + 1 : name;
    }
    return name;
}

} // namespace

bool recordingPipelines()
{
    if (!rec.looked)
    {
        look();
    }
    return rec.file != nullptr;
}

void notePipeline(const char* file, int line, unsigned mode)
{
    if (rec.frame != gl_frameres_serial)
    {
        rec.frame = gl_frameres_serial;
        rec.frames++;
        rec.targets.clear();
        gfx::writeLabels(); // (those of what was made in play)
        const void* world = nullptr;
        seat::withLocalSeat(0, [&](const SeatCtx& ctx) { world = ctx.hasWorld() ? ctx.client().worldmodel : nullptr; });
        if (rec.world != world)
        {
            rec.world  = world;
            rec.frames = 0;
        }
    }
    if (rec.frames > firstFrames && rec.frames % rec.every != 0)
    {
        return;
    }

    const GLuint     program = static_cast<GLuint>(integer(0x8B8D)); // GL_CURRENT_PROGRAM
    const za::String label   = labelOf(0x82E2, program);             // GL_PROGRAM
    const za::String macros  = GL_ProgramMacros(program); // (whole, where the label is cut at 255 characters)
    za::String       key     = "program=";
    const char*      name    = label.empty() ? GL_ProgramName(program) : label.cStr();
    for (const char* c = name; *c && (macros.empty() || *c != '|'); c++)
    {
        key += *c == '\t' || *c == '\n' ? ' ' : *c;
    }
    for (const char* line = macros.cStr(); *line && *line != '\n';) // "#define OIT 0" a line, an empty one last
    {
        key += line == macros.cStr() ? "|" : "; ";
        line += sizeof("#define ") - 1;
        while (*line && *line != '\n')
        {
            key += *line++;
        }
        line += *line == '\n';
    }
    if (mode == VR_REF_DISPATCH)
    {
        key += "\tmode=dispatch";
    }
    else
    {
        strings::appendf(key, "\tmode=0x%X\tblend=", mode);
        const Target& pass  = target();
        const int     drawn = pass.colours;
        for (int i = 0; i < q_max(drawn, 1); i++)
        {
            const GLuint at = static_cast<GLuint>(i);
            key += i ? "/" : "";
            GLint v[6]{};
            GLint enabled = 0;
            rec.integeri(GL_BLEND, at, &enabled);
            if (!enabled)
            {
                key += "off";
                continue;
            }
            static constexpr GLenum names[] = {0x80C9, 0x80C8, 0x80CB, 0x80CA, 0x8009, 0x883D};
            for (int n = 0; n < 6; n++)
            {
                rec.integeri(names[n], at, &v[n]);
                strings::appendf(key, "%s0x%X", n ? "," : "", static_cast<unsigned>(v[n]));
            }
        }
        key += "\tcmask=";
        for (int i = 0; i < q_max(drawn, 1); i++)
        {
            GLboolean m[4]{};
            rec.booleani(GL_COLOR_WRITEMASK, static_cast<GLuint>(i), m);
            strings::appendf(key, "%s%d", i ? "/" : "", (m[0] ? 1 : 0) | (m[1] ? 2 : 0) | (m[2] ? 4 : 0) | (m[3] ? 8 : 0));
        }
        strings::appendf(key, "\tdrawn=%d\tdepth=", drawn);
        if (on(GL_DEPTH_TEST))
        {
            GLboolean write = GL_FALSE;
            glGetBooleanv(GL_DEPTH_WRITEMASK, &write);
            strings::appendf(key, "0x%X,%d", static_cast<unsigned>(integer(GL_DEPTH_FUNC)), write ? 1 : 0);
        }
        else
        {
            key += "off";
        }
        strings::appendf(key, "\tclamp=%d\toffset=", on(0x864F)); // GL_DEPTH_CLAMP
        if (on(GL_POLYGON_OFFSET_FILL))
        {
            GLfloat factor = 0.f, units = 0.f;
            glGetFloatv(0x8038, &factor);
            glGetFloatv(0x2A00, &units);
            strings::appendf(key, "%g,%g", static_cast<double>(factor), static_cast<double>(units));
        }
        else
        {
            key += "off";
        }
        key += "\tstencil=";
        if (on(GL_STENCIL_TEST))
        {
            za::String front, back;
            appendStencil(front, false);
            appendStencil(back, true);
            key += front;
            if (back != front)
            {
                key += "/";
                key += back;
            }
        }
        else
        {
            key += "off";
        }
        key += "\tcull=";
        if (on(GL_CULL_FACE))
        {
            strings::appendf(key, "0x%X", static_cast<unsigned>(integer(0x0B45)));
        }
        else
        {
            key += "off";
        }
        int clips = 0;
        for (int i = 0; i < 8; i++)
        {
            clips |= on(GL_CLIP_DISTANCE0 + static_cast<GLenum>(i)) << i;
        }
        strings::appendf(key,
                         "\tfront=0x%X\twire=%d\tshading=%d\tatoc=%d\tclips=%d\tlayout=",
                         static_cast<unsigned>(integer(0x0B46)),
                         integer(0x0B40) == 0x1B01 ? 1 : 0,
                         on(GL_SAMPLE_SHADING),
                         on(0x809E),
                         clips);
        appendLayout(key);
        key += '\t';
        key += pass.text;
    }
    const bool playing = rec.world != nullptr;
    // (the same one from both: the start's is the one that counts, and it comes first)
    if (!rec.seen.try_emplace(key, playing).second)
    {
        return;
    }
    strings::appendf(key, "\twhen=%s\tsite=%s:%d\n", playing ? "play" : "start", siteFile(file), line);
    fwrite(key.cStr(), 1, key.size(), rec.file);
    fflush(rec.file);
}

} // namespace qvr::ref
