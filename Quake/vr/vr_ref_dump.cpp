// vr_ref_dump.cpp -- see vr_ref.hpp: an image's or a buffer's raw bytes, by its GL label. The names, the formats' bytes
// and the rules both sides keep: docs/vr-port/vulkan/DUMP_NAMES.md.
//   vr_dump image <name> <level> <file>    a level's texels: rows as GL has them (the first one the bottom), no gaps,
//                                          the layers, slices or faces one after the other
//   vr_dump buffer <name> 0 <file>         the whole buffer
//   vr_dump list <file>                    every texture, renderbuffer and buffer with its label, size and hashes
// A '_' in the name stands for a blank too. "<name>:stencil": a depth and stencil image's stencil. More than one with
// the name: "<name>#<n>", n from 0 in the list's order; without it the first is taken, and it is said.

#include "vr_ref.hpp"

#include "cmd.h"
#include "console.h"
#include "glquake.h"
#include "vr_device.hpp"
#include "vr_files.hpp"
#include "vr_glutil.hpp"
#include "vr_strings.hpp"
#include "vr_testkit.hpp"

#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/Macros.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Container/Vector.hpp"

#include "SDL_video.h"

#include <stdio.h>
#include <string.h>

namespace qvr::ref
{
namespace
{

using GetParameterFn       = void(APIENTRY*)(GLuint, GLenum, GLint*);
using GetLevelParameterFn  = void(APIENTRY*)(GLuint, GLint, GLenum, GLint*);
using GetParameter64Fn     = void(APIENTRY*)(GLuint, GLenum, GLint64*);
using GetObjectLabelFn     = void(APIENTRY*)(GLenum, GLuint, GLsizei, GLsizei*, GLchar*);
using GetTextureImageFn    = void(APIENTRY*)(GLuint, GLint, GLenum, GLenum, GLsizei, void*);
using GetCompressedImageFn = void(APIENTRY*)(GLuint, GLint, GLsizei, void*);
using GetBufferSubDataFn   = void(APIENTRY*)(GLuint, GLintptr, GLsizeiptr, void*);
using IsFn                 = GLboolean(APIENTRY*)(GLuint);

struct GlFns
{
    bool                 looked{false};
    GetParameterFn       texture{nullptr};
    GetLevelParameterFn  level{nullptr};
    GetParameterFn       renderbuffer{nullptr};
    GetParameter64Fn     buffer{nullptr};
    GetObjectLabelFn     label{nullptr};
    GetTextureImageFn    image{nullptr};
    GetCompressedImageFn compressed{nullptr};
    GetBufferSubDataFn   bytes{nullptr};
    IsFn                 isRenderbuffer{nullptr};
    IsFn                 isBuffer{nullptr};
};
mem::Device<GlFns> gl;

template <typename Fn>
void get(Fn& fn, const char* name)
{
    fn = reinterpret_cast<Fn>(SDL_GL_GetProcAddress(name));
}

[[nodiscard]] bool ready()
{
    if (!gl.looked)
    {
        gl.looked = true;
        get(gl.texture, "glGetTextureParameteriv");
        get(gl.level, "glGetTextureLevelParameteriv");
        get(gl.renderbuffer, "glGetNamedRenderbufferParameteriv");
        get(gl.buffer, "glGetNamedBufferParameteri64v");
        get(gl.label, "glGetObjectLabel");
        get(gl.image, "glGetTextureImage");
        get(gl.compressed, "glGetCompressedTextureImage");
        get(gl.bytes, "glGetNamedBufferSubData");
        get(gl.isRenderbuffer, "glIsRenderbuffer");
        get(gl.isBuffer, "glIsBuffer");
    }
    return gl.texture && gl.level && gl.renderbuffer && gl.buffer && gl.label && gl.image && gl.compressed && gl.bytes;
}

void clearErrors()
{
    while (glGetError() != GL_NO_ERROR)
    {
    }
}

// How a format's texels are read, and what of them a file holds (`bytes` a texel; 0: 4x4 blocks as they are).
struct Format
{
    GLint       internal;
    const char* name;
    GLenum      format;
    GLenum      type;
    int         bytes;
};
constexpr GLenum halfFloat = 0x140B;
constexpr GLenum stencil   = 0x1901; // GL_STENCIL_INDEX
constexpr GLenum rgInteger = 0x8228;
constexpr Format formats[] = {
    {GL_R8, "R8", GL_RED, GL_UNSIGNED_BYTE, 1},
    {GL_RG8, "RG8", GL_RG, GL_UNSIGNED_BYTE, 2},
    {GL_RGB8, "RGB8", GL_RGBA, GL_UNSIGNED_BYTE, 4}, // (as RGBA8, alpha 255: Vulkan has no RGB8)
    {GL_RGB, "RGB8", GL_RGBA, GL_UNSIGNED_BYTE, 4},
    {GL_RGBA8, "RGBA8", GL_RGBA, GL_UNSIGNED_BYTE, 4},
    {GL_RGBA, "RGBA8", GL_RGBA, GL_UNSIGNED_BYTE, 4},
    {GL_SRGB8, "SRGB8", GL_RGBA, GL_UNSIGNED_BYTE, 4}, // (the stored bytes, not decoded)
    {GL_SRGB8_ALPHA8, "SRGB8_A8", GL_RGBA, GL_UNSIGNED_BYTE, 4},
    {0x822A, "R16", GL_RED, GL_UNSIGNED_SHORT, 2},
    {0x805B, "RGBA16", GL_RGBA, GL_UNSIGNED_SHORT, 8},
    {0x822D, "R16F", GL_RED, halfFloat, 2},
    {GL_RG16F, "RG16F", GL_RG, halfFloat, 4},
    {GL_RGB16F, "RGB16F", GL_RGBA, halfFloat, 8}, // (as RGBA16F, alpha 1)
    {GL_RGBA16F, "RGBA16F", GL_RGBA, halfFloat, 8},
    {GL_R32F, "R32F", GL_RED, GL_FLOAT, 4},
    {0x8230, "RG32F", GL_RG, GL_FLOAT, 8},
    {GL_RGBA32F, "RGBA32F", GL_RGBA, GL_FLOAT, 16},
    {GL_R11F_G11F_B10F, "R11G11B10F", GL_RGB, 0x8C3B /* UNSIGNED_INT_10F_11F_11F_REV */, 4},
    {GL_RGB10_A2, "RGB10_A2", GL_RGBA, 0x8368 /* UNSIGNED_INT_2_10_10_10_REV */, 4},
    {GL_R8UI, "R8UI", GL_RED_INTEGER, GL_UNSIGNED_BYTE, 1},
    {0x8234, "R16UI", GL_RED_INTEGER, GL_UNSIGNED_SHORT, 2},
    {GL_R32UI, "R32UI", GL_RED_INTEGER, GL_UNSIGNED_INT, 4},
    {0x8238, "RG8UI", rgInteger, GL_UNSIGNED_BYTE, 2},
    {0x823A, "RG16UI", rgInteger, GL_UNSIGNED_SHORT, 4},
    {GL_RG32UI, "RG32UI", rgInteger, GL_UNSIGNED_INT, 8},
    {0x8D7C, "RGBA8UI", GL_RGBA_INTEGER, GL_UNSIGNED_BYTE, 4},
    {0x8D76, "RGBA16UI", GL_RGBA_INTEGER, GL_UNSIGNED_SHORT, 8},
    {GL_RGBA16I, "RGBA16I", GL_RGBA_INTEGER, GL_SHORT, 8},
    {GL_RGBA32UI, "RGBA32UI", GL_RGBA_INTEGER, GL_UNSIGNED_INT, 16},
    {GL_DEPTH_COMPONENT, "D24", GL_DEPTH_COMPONENT, GL_FLOAT, 4},
    {GL_DEPTH_COMPONENT16, "D16", GL_DEPTH_COMPONENT, GL_FLOAT, 4},
    {GL_DEPTH_COMPONENT24, "D24", GL_DEPTH_COMPONENT, GL_FLOAT, 4},
    {GL_DEPTH_COMPONENT32F, "D32F", GL_DEPTH_COMPONENT, GL_FLOAT, 4},
    {GL_DEPTH24_STENCIL8, "D24S8", GL_DEPTH_COMPONENT, GL_FLOAT, 4},
    {GL_DEPTH32F_STENCIL8, "D32FS8", GL_DEPTH_COMPONENT, GL_FLOAT, 4},
    {0x8D48, "S8", stencil, GL_UNSIGNED_BYTE, 1},
    {0x8E8C, "BC7", 0, 0, 0},
    {0x8E8D, "BC7_SRGB", 0, 0, 0},
    {0x8E8F, "BC6H_UF", 0, 0, 0},
    {0x8E8E, "BC6H_SF", 0, 0, 0},
    {0x83F0, "BC1", 0, 0, 0},
    {0x83F1, "BC1A", 0, 0, 0},
    {0x83F3, "BC3", 0, 0, 0},
    {0x8DBB, "BC4", 0, 0, 0},
    {0x8DBD, "BC5", 0, 0, 0},
};

[[nodiscard]] const Format* formatOf(GLint internal)
{
    for (const Format& f : formats)
    {
        if (f.internal == internal)
        {
            return &f;
        }
    }
    return nullptr;
}

enum class Kind
{
    Texture,
    Renderbuffer,
    Buffer,
};

struct Object
{
    Kind       kind{Kind::Texture};
    GLuint     name{0};
    za::String label;
    GLint      target{0};
    GLint      width{0}, height{0}, depth{0}; // (layers, slices; a cube's 6 faces)
    GLint      levels{0}, samples{0}, format{0};
    za::I64    bytes{0}; // a buffer's
};

[[nodiscard]] const char* shapeOf(GLint target)
{
    switch (target)
    {
        case GL_TEXTURE_2D:
            return "2D";
        case GL_TEXTURE_3D:
            return "3D";
        case 0x8C1A:
            return "2DArray";
        case GL_TEXTURE_CUBE_MAP:
            return "Cube";
        case 0x9009:
            return "CubeArray";
        case 0x9100:
            return "2DMS";
        case 0x9102:
            return "2DMSArray";
        case GL_TEXTURE_BUFFER:
            return "TexelBuffer";
        case 0x0DE0:
            return "1D";
        default:
            return "?";
    }
}

[[nodiscard]] bool describe(Kind kind, GLuint name, Object& o)
{
    o.kind = kind;
    o.name = name;
    clearErrors();
    if (kind == Kind::Buffer)
    {
        GLint64 size = 0;
        gl.buffer(name, GL_BUFFER_SIZE, &size);
        o.bytes = size;
        clearErrors();
        return size > 0;
    }
    if (kind == Kind::Renderbuffer)
    {
        gl.renderbuffer(name, 0x8D42, &o.width);
        gl.renderbuffer(name, 0x8D43, &o.height);
        gl.renderbuffer(name, 0x8CAB, &o.samples);
        gl.renderbuffer(name, 0x8D44, &o.format);
        o.depth  = 1;
        o.levels = 1;
        clearErrors();
        return o.width > 0;
    }
    gl.texture(name, GL_TEXTURE_TARGET, &o.target);
    if (glGetError() != GL_NO_ERROR || o.target == 0 || o.target == GL_TEXTURE_BUFFER)
    {
        clearErrors();
        return false;
    }
    GLint immutable = 0, most = 16;
    gl.texture(name, GL_TEXTURE_IMMUTABLE_FORMAT, &immutable);
    if (immutable)
    {
        gl.texture(name, GL_TEXTURE_IMMUTABLE_LEVELS, &most);
    }
    o.levels = immutable ? most : 0;
    for (int level = 0; !immutable && level < most; level++)
    {
        GLint width = 0;
        gl.level(name, level, GL_TEXTURE_WIDTH, &width);
        if (width <= 0)
        {
            break;
        }
        o.levels = level + 1;
    }
    gl.level(name, 0, GL_TEXTURE_WIDTH, &o.width);
    gl.level(name, 0, GL_TEXTURE_HEIGHT, &o.height);
    gl.level(name, 0, GL_TEXTURE_DEPTH, &o.depth);
    gl.level(name, 0, GL_TEXTURE_SAMPLES, &o.samples);
    gl.level(name, 0, GL_TEXTURE_INTERNAL_FORMAT, &o.format);
    o.depth = o.target == GL_TEXTURE_CUBE_MAP ? 6 : o.depth;
    clearErrors();
    return o.levels > 0;
}

[[nodiscard]] bool isNamed(const za::String& label, za::StringView wanted)
{
    if (label.size() != wanted.size())
    {
        return false;
    }
    for (za::SizeT i = 0; i < wanted.size(); i++)
    {
        if (label[i] != wanted[i] && !(label[i] == ' ' && wanted[i] == '_'))
        {
            return false;
        }
    }
    return true;
}

// Every object of a kind (named `wanted`, when that is given: the label is asked first, a query each, as each waits for
// the driver).
template <typename F>
void forObjects(Kind kind, const za::StringView* wanted, F&& f)
{
    gfx::writeLabels(); // (those of what was made in play)
    const auto is = [kind](GLuint name)
    {
        return kind == Kind::Texture  ? glIsTexture(name) != GL_FALSE
               : kind == Kind::Buffer ? gl.isBuffer(name) != GL_FALSE
                                      : gl.isRenderbuffer(name) != GL_FALSE;
    };
    // (every name GL hands out, until 4096 in a row are no objects: as vr_vram_report)
    for (GLuint name = 1, misses = 0; misses < 4096 && name < (1u << 22); name++)
    {
        if (!is(name))
        {
            misses++;
            continue;
        }
        misses = 0;
        Object o;
        o.label = labelOf(kind == Kind::Texture ? 0x1702 : kind == Kind::Buffer ? 0x82E0 : 0x8D41, name);
        if ((!wanted || isNamed(o.label, *wanted)) && describe(kind, name, o))
        {
            f(o);
        }
    }
}

[[nodiscard]] const char* refusal(const Object& o, int level, bool ofStencil)
{
    if (o.kind == Kind::Renderbuffer)
    {
        return "a renderbuffer: OpenGL gives no bytes of one";
    }
    if (o.samples > 1)
    {
        return "more samples than one: dump what it is resolved into";
    }
    if (level < 0 || level >= o.levels)
    {
        return "no such level";
    }
    const Format* f = formatOf(o.format);
    if (!f)
    {
        return "a format not in vr_ref_dump.cpp's table";
    }
    if (ofStencil && o.format != GL_DEPTH24_STENCIL8 && o.format != GL_DEPTH32F_STENCIL8 && o.format != 0x8D48)
    {
        return "no stencil in it";
    }
    return nullptr;
}

// A level's bytes (refusal() asked before).
[[nodiscard]] bool readImage(const Object& o, int level, bool ofStencil, za::Vector<unsigned char>& out)
{
    const Format* f     = formatOf(o.format);
    GLint         w     = 0;
    GLint         h     = 0;
    GLint         d     = 0;
    GLint         size  = 0;
    const int     faces = o.target == GL_TEXTURE_CUBE_MAP ? 6 : 1;
    gl.level(o.name, level, GL_TEXTURE_WIDTH, &w);
    gl.level(o.name, level, GL_TEXTURE_HEIGHT, &h);
    gl.level(o.name, level, GL_TEXTURE_DEPTH, &d);
    if (f->bytes == 0)
    {
        gl.level(o.name, level, GL_TEXTURE_COMPRESSED_IMAGE_SIZE, &size); // (a face's; of an array, all its layers')
        size *= faces;
    }
    else
    {
        size = w * q_max(h, 1) * q_max(d, 1) * faces * (ofStencil ? 1 : f->bytes);
    }
    out.resize(static_cast<za::SizeT>(size));

    static constexpr GLenum stores[]  = {0x0D05, 0x0D02, 0x0D03, 0x0D04, 0x806B, 0x806C}; // GL_PACK_ALIGNMENT ..
    GLint                   before[6] = {};
    GLint                   pack      = 0;
    for (int i = 0; i < 6; i++)
    {
        glGetIntegerv(stores[i], &before[i]);
        glPixelStorei(stores[i], i == 0 ? 1 : 0);
    }
    glGetIntegerv(0x88ED, &pack); // GL_PIXEL_PACK_BUFFER_BINDING
    GL_BindBufferFunc(0x88EB, 0);
    clearErrors();
    if (f->bytes == 0)
    {
        gl.compressed(o.name, level, size, out.data());
    }
    else if (ofStencil)
    {
        gl.image(o.name, level, stencil, GL_UNSIGNED_BYTE, size, out.data());
    }
    else
    {
        gl.image(o.name, level, f->format, f->type, size, out.data());
    }
    const bool ok = glGetError() == GL_NO_ERROR;
    clearErrors();
    GL_BindBufferFunc(0x88EB, static_cast<GLuint>(pack));
    for (int i = 0; i < 6; i++)
    {
        glPixelStorei(stores[i], before[i]);
    }
    return ok;
}

[[nodiscard]] bool readBuffer(const Object& o, za::Vector<unsigned char>& out)
{
    out.resize(static_cast<za::SizeT>(o.bytes));
    clearErrors();
    gl.bytes(o.name, 0, static_cast<GLsizeiptr>(o.bytes), out.data());
    const bool ok = glGetError() == GL_NO_ERROR; // (one mapped for the frame: not readable)
    clearErrors();
    return ok;
}

[[nodiscard]] za::U64 hashOf(const za::Vector<unsigned char>& bytes) // FNV-1a, 64 bits
{
    za::U64 h = 0xcbf29ce484222325ull;
    for (const unsigned char b : bytes)
    {
        h = (h ^ b) * 0x100000001b3ull;
    }
    return h;
}

[[nodiscard]] za::String describeText(const Object& o)
{
    za::String out;
    if (o.kind == Kind::Buffer)
    {
        strings::appendf(out, "%lld bytes", static_cast<long long>(o.bytes));
        return out;
    }
    strings::appendf(out,
                     "%s %dx%dx%d, %d level%s, %s%s",
                     o.kind == Kind::Renderbuffer ? "renderbuffer" : shapeOf(o.target),
                     o.width,
                     o.height,
                     o.depth,
                     o.levels,
                     o.levels == 1 ? "" : "s",
                     formatName(o.format).cStr(),
                     o.samples > 1 ? va(", %d samples", o.samples) : "");
    return out;
}

// One image or buffer by name into `bytes`; what went wrong is said. `what`: the object, in words.
[[nodiscard]] bool dump(bool image, const char* wanted, int level, za::Vector<unsigned char>& bytes, za::String& what)
{
    za::String name{wanted};
    int        nth       = -1;
    bool       ofStencil = false;
    for (za::SizeT i = name.size(); i-- > 0;)
    {
        if (name[i] == '#' && i + 1 < name.size() && name[i + 1] >= '0' && name[i + 1] <= '9')
        {
            nth = Q_atoi(name.cStr() + i + 1);
            name.erase(i);
            break;
        }
    }
    static constexpr char suffix[] = ":stencil";
    if (image && name.size() > sizeof(suffix) - 1 &&
        ZA_STRCMP(name.cStr() + name.size() - (sizeof(suffix) - 1), suffix) == 0)
    {
        ofStencil = true;
        name.erase(name.size() - (sizeof(suffix) - 1));
    }

    za::Vector<Object>   found;
    const za::StringView only{name};
    const auto           note = [&](Object& o) { found.pushBack(ZA_MOVE(o)); };
    if (image)
    {
        forObjects(Kind::Texture, &only, note);
        forObjects(Kind::Renderbuffer, &only, note);
    }
    else
    {
        forObjects(Kind::Buffer, &only, note);
    }
    if (found.empty() || nth >= static_cast<int>(found.size()))
    {
        Con_Printf("vr_dump: FAIL no %s \"%s\"%s\n",
                   image ? "image" : "buffer",
                   wanted,
                   found.empty() ? "" : va(" (%d with that name)", static_cast<int>(found.size())));
        return false;
    }
    if (found.size() > 1 && nth < 0)
    {
        Con_Printf("vr_dump: %d with the name \"%s\", the first taken (\"%s#<n>\" names one):\n",
                   static_cast<int>(found.size()),
                   wanted,
                   wanted);
        for (za::SizeT i = 0; i < found.size() && i < 8; i++)
        {
            Con_Printf("  #%d %s\n", static_cast<int>(i), describeText(found[i]).cStr());
        }
    }
    const Object& o = found[static_cast<za::SizeT>(q_max(nth, 0))];
    what            = describeText(o);
    if (const char* why = image ? refusal(o, level, ofStencil) : nullptr)
    {
        Con_Printf("vr_dump: FAIL \"%s\" level %d (%s): %s\n", wanted, level, what.cStr(), why);
        return false;
    }
    if (!(image ? readImage(o, level, ofStencil, bytes) : readBuffer(o, bytes)))
    {
        Con_Printf("vr_dump: FAIL \"%s\" level %d (%s): OpenGL gave an error\n", wanted, level, what.cStr());
        return false;
    }
    return true;
}

void writeList(const char* path)
{
    FILE* f = fopen(path, "wb");
    if (!f)
    {
        Con_Printf("vr_dump: FAIL cannot write %s\n", path);
        return;
    }
    // kind, label, shape, size, levels, samples, format or bytes, then each level's hash ("-": not readable)
    int                       counts[3] = {}, nameless = 0;
    za::Vector<unsigned char> bytes;
    for (const Kind kind : {Kind::Texture, Kind::Renderbuffer, Kind::Buffer})
    {
        forObjects(kind,
                   nullptr,
                   [&](Object& o)
        {
            counts[static_cast<int>(kind)]++;
            nameless += o.label.empty() ? 1 : 0;
            const char* label = o.label.empty() ? "(none)" : o.label.cStr();
            if (kind == Kind::Buffer)
            {
                fprintf(f, "buffer\t%s\t\t%lld\t1\t1\t\t", label, static_cast<long long>(o.bytes));
                const bool ok = readBuffer(o, bytes); // (before its hash: a call's arguments have no order)
                fprintf(f, ok ? "%016llx\n" : "-\n", static_cast<unsigned long long>(ok ? hashOf(bytes) : 0));
                return;
            }
            fprintf(f,
                    "%s\t%s\t%s\t%dx%dx%d\t%d\t%d\t%s\t",
                    kind == Kind::Texture ? "image" : "renderbuffer",
                    label,
                    kind == Kind::Texture ? shapeOf(o.target) : "2D",
                    o.width,
                    o.height,
                    o.depth,
                    o.levels,
                    q_max(o.samples, 1),
                    formatName(o.format).cStr());
            for (int level = 0; level < o.levels; level++)
            {
                const bool ok = !refusal(o, level, false) && readImage(o, level, false, bytes);
                fprintf(f, level ? "," : "");
                fprintf(f, ok ? "%016llx" : "-", static_cast<unsigned long long>(ok ? hashOf(bytes) : 0));
            }
            fprintf(f, "\n");
        });
    }
    fclose(f);
    Con_Printf("vr_dump: %d textures, %d renderbuffers, %d buffers (%d without a label) listed in %s\n",
               counts[0],
               counts[1],
               counts[2],
               nameless,
               path);
}

} // namespace

za::String labelOf(GLenum kind, GLuint name)
{
    char    buf[256] = "";
    GLsizei length   = 0;
    if (!ready() || name == 0)
    {
        return {};
    }
    gl.label(kind, name, sizeof(buf), &length, buf);
    buf[length > 0 && length < static_cast<GLsizei>(sizeof(buf)) ? length : 0] = '\0';
    return za::String{buf};
}

za::String formatName(GLint internalFormat)
{
    const Format* f = formatOf(internalFormat);
    return za::String{f ? f->name : va("0x%X", static_cast<unsigned>(internalFormat))};
}

void dump_f()
{
    if (!ready())
    {
        Con_Printf("vr_dump: FAIL needs OpenGL 4.5\n");
        return;
    }
    const char* what = Cmd_Argc() > 1 ? Cmd_Argv(1) : "";
    if (Cmd_Argc() == 3 && ZA_STRCMP(what, "list") == 0)
    {
        writeList(Cmd_Argv(2));
        return;
    }
    const bool image = ZA_STRCMP(what, "image") == 0;
    if (Cmd_Argc() != 5 || (!image && ZA_STRCMP(what, "buffer") != 0))
    {
        Con_Printf("vr_dump image|buffer <name> <level> <file> | vr_dump list <file>\n");
        return;
    }
    za::Vector<unsigned char> bytes;
    za::String                about;
    if (!dump(image, Cmd_Argv(2), Q_atoi(Cmd_Argv(3)), bytes, about))
    {
        return;
    }
    if (!files::writeBytes(Cmd_Argv(4), bytes.data(), bytes.size()))
    {
        Con_Printf("vr_dump: FAIL cannot write %s\n", Cmd_Argv(4));
        return;
    }
    Con_Printf("vr_dump: \"%s\" level %d: %s: %d bytes, hash %016llx, written to %s\n",
               Cmd_Argv(2),
               Q_atoi(Cmd_Argv(3)),
               about.cStr(),
               static_cast<int>(bytes.size()),
               static_cast<unsigned long long>(hashOf(bytes)),
               Cmd_Argv(4));
}

// vr_dump_test [<folder>]: textures and a buffer planted with known bytes, dumped by the command into files (the folder
// must be there), and the files' bytes and the list's hashes compared with what was planted. The planted ones stay, for
// the port's own check.
void dumpTest_f()
{
    static constexpr const char* testName = "vr_dump_test";
    testkit::Tally               tally;
    if (!ready())
    {
        tally.check(false, testName, "needs OpenGL 4.5");
        tally.verdict(testName);
        return;
    }
    const za::String dir   = Cmd_Argc() > 1 ? za::String{Cmd_Argv(1)} : files::profileDir();
    const auto       plant = [](int count, int salt)
    {
        za::Vector<unsigned char> v;
        for (int i = 0; i < count; i++)
        {
            v.pushBack(static_cast<unsigned char>((i * 167 + i / 251 + salt) & 0xFF));
        }
        return v;
    };
    const auto check = [&](const char* kind, const char* name, int level, const za::Vector<unsigned char>& want)
    {
        za::String file{va("%s_%d.bin", name, level)};
        for (char& c : file)
        {
            c = c == ':' ? '_' : c; // (":stencil": no file's name on Windows)
        }
        const za::String path = files::join(dir, file);
        Cmd_ExecuteString(va("vr_dump %s %s %d \"%s\"", kind, name, level, path.cStr()), src_command);
        za::Vector<unsigned char> got;
        const bool                read  = files::readBytes(path.cStr(), got);
        int                       wrong = read && got.size() == want.size() ? 0 : -1;
        for (za::SizeT i = 0; wrong >= 0 && i < want.size(); i++)
        {
            wrong += got[i] != want[i] ? 1 : 0;
        }
        tally.check(wrong == 0,
                    testName,
                    va("%s %s level %d: %d bytes read, %d wanted, %d differ",
                       kind,
                       name,
                       level,
                       static_cast<int>(got.size()),
                       static_cast<int>(want.size()),
                       wrong));
        Con_Printf("%s: %s %s level %d: %d bytes\n", testName, kind, name, level, static_cast<int>(got.size()));
    };

    GLint alignment = 4, unpack = 0, bound2D = 0, boundArray = 0;
    glGetIntegerv(GL_UNPACK_ALIGNMENT, &alignment);
    glGetIntegerv(0x88EF, &unpack);
    glGetIntegerv(0x8069, &bound2D);
    glGetIntegerv(0x8C1D, &boundArray);
    GL_BindBufferFunc(0x88EC, 0); // GL_PIXEL_UNPACK_BUFFER
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

    // An array of 3 layers with 2 levels: each level's layers in one file.
    GLuint array = 0;
    glGenTextures(1, &array);
    GL_BindNative(GL_TEXTURE0, 0x8C1A, array);
    GL_TexStorage3DFunc(0x8C1A, 2, GL_RGBA8, 6, 4, 3);
    GL_ObjectLabelFunc(0x1702, array, -1, "vr_dump planted array");
    const za::Vector<unsigned char> level0 = plant(6 * 4 * 3 * 4, 13), level1 = plant(3 * 2 * 3 * 4, 77);
    GL_TexSubImage3DFunc(0x8C1A, 0, 0, 0, 0, 6, 4, 3, GL_RGBA, GL_UNSIGNED_BYTE, level0.data());
    GL_TexSubImage3DFunc(0x8C1A, 1, 0, 0, 0, 3, 2, 3, GL_RGBA, GL_UNSIGNED_BYTE, level1.data());

    // One of each other kind: rows whose length is no multiple of 4, RGB8 as RGBA8, half floats, whole numbers.
    const auto make = [](const char* label, GLenum internal, int w, int h, GLenum format, GLenum type, const void* data)
    {
        GLuint tex = 0;
        glGenTextures(1, &tex);
        GL_BindNative(GL_TEXTURE0, GL_TEXTURE_2D, tex);
        GL_TexStorage2DFunc(GL_TEXTURE_2D, 1, internal, w, h);
        GL_ObjectLabelFunc(0x1702, tex, -1, label);
        glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, w, h, format, type, data);
    };
    const za::Vector<unsigned char> bytes8 = plant(7 * 5, 3), rgb = plant(7 * 5 * 3, 5), words = plant(5 * 3 * 4, 9);
    make("vr_dump planted R8", GL_R8, 7, 5, GL_RED, GL_UNSIGNED_BYTE, bytes8.data());
    make("vr_dump planted RGB8", GL_RGB8, 7, 5, GL_RGB, GL_UNSIGNED_BYTE, rgb.data());
    make("vr_dump planted R32UI", GL_R32UI, 5, 3, GL_RED_INTEGER, GL_UNSIGNED_INT, words.data());
    za::Vector<unsigned char> rgba, half;
    for (int i = 0; i < 7 * 5; i++)
    {
        for (int c = 0; c < 4; c++)
        {
            rgba.pushBack(c == 3 ? 255 : rgb[static_cast<za::SizeT>(i * 3 + c)]);
        }
    }
    for (int i = 0; i < 5 * 3 * 4; i++)
    {
        const unsigned v = 0x3C00u + static_cast<unsigned>(i) * 37u; // (1.0 and on: no infinities among them)
        half.pushBack(static_cast<unsigned char>(v & 0xFF));
        half.pushBack(static_cast<unsigned char>(v >> 8));
    }
    make("vr_dump planted RGBA16F", GL_RGBA16F, 5, 3, GL_RGBA, halfFloat, half.data());

    // Depth and stencil: one cleared value each, exact in 24 bits and in a float.
    GLuint depth = 0;
    glGenTextures(1, &depth);
    GL_BindNative(GL_TEXTURE0, GL_TEXTURE_2D, depth);
    GL_TexStorage2DFunc(GL_TEXTURE_2D, 1, GL_DEPTH32F_STENCIL8, 4, 3);
    GL_ObjectLabelFunc(0x1702, depth, -1, "vr_dump planted depth");
    struct DepthStencil
    {
        float    depth;
        unsigned stencil;
    };
    za::Vector<DepthStencil>  both;
    za::Vector<unsigned char> depths, stencils;
    for (int i = 0; i < 12; i++)
    {
        const DepthStencil v{static_cast<float>(i) / 16.f, static_cast<unsigned>(i * 21)};
        both.pushBack(v);
        const unsigned char* b = reinterpret_cast<const unsigned char*>(&v.depth);
        for (int k = 0; k < 4; k++)
        {
            depths.pushBack(b[k]);
        }
        stencils.pushBack(static_cast<unsigned char>(v.stencil));
    }
    glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, 4, 3, 0x84F9, 0x8DAD, both.data()); // GL_DEPTH_STENCIL, FLOAT_32_.._24_8_REV

    GLuint                          buffer = 0;
    const za::Vector<unsigned char> stored = plant(1003, 21);
    GL_GenBuffersFunc(1, &buffer);
    GL_BindBufferFunc(0x8F36, buffer); // GL_COPY_READ_BUFFER
    GL_BufferDataFunc(0x8F36, 1003, stored.data(), GL_STATIC_DRAW);
    GL_ObjectLabelFunc(0x82E0, buffer, -1, "vr_dump planted buffer");
    GL_BindBufferFunc(0x8F36, 0);

    glPixelStorei(GL_UNPACK_ALIGNMENT, alignment);
    GL_BindBufferFunc(0x88EC, static_cast<GLuint>(unpack));
    GL_BindNative(GL_TEXTURE0, GL_TEXTURE_2D, static_cast<GLuint>(bound2D));
    GL_BindNative(GL_TEXTURE0, 0x8C1A, static_cast<GLuint>(boundArray));

    check("image", "vr_dump_planted_array", 0, level0);
    check("image", "vr_dump_planted_array", 1, level1);
    check("image", "vr_dump_planted_R8", 0, bytes8);
    check("image", "vr_dump_planted_RGB8", 0, rgba);
    check("image", "vr_dump_planted_R32UI", 0, words);
    check("image", "vr_dump_planted_RGBA16F", 0, half);
    check("image", "vr_dump_planted_depth", 0, depths);
    check("image", "vr_dump_planted_depth:stencil", 0, stencils);
    check("buffer", "vr_dump_planted_buffer", 0, stored);

    // The list's hashes: those of the planted bytes (a level's after a comma).
    const za::String listPath = files::join(dir, "vr_dump_list.txt");
    Cmd_ExecuteString(va("vr_dump list \"%s\"", listPath.cStr()), src_command);
    za::String list;
    const bool listed = files::readText(listPath.cStr(), list);
    const auto hashed = [&](const char* label, const za::Vector<unsigned char>& a, const za::Vector<unsigned char>* b)
    {
        za::String want{va("%016llx", static_cast<unsigned long long>(hashOf(a)))};
        if (b)
        {
            want += va(",%016llx", static_cast<unsigned long long>(hashOf(*b)));
        }
        const char* const line = listed ? strstr(list.cStr(), va("\t%s\t", label)) : nullptr;
        const char* const end  = line ? strchr(line, '\n') : nullptr;
        const char* const at   = line ? strstr(line, va("\t%s", want.cStr())) : nullptr;
        tally.check(at && end && at < end, testName, va("the list's hash of \"%s\" is not %s", label, want.cStr()));
    };
    hashed("vr_dump planted array", level0, &level1);
    hashed("vr_dump planted R8", bytes8, nullptr);
    hashed("vr_dump planted depth", depths, nullptr);
    hashed("vr_dump planted buffer", stored, nullptr);
    tally.verdict(testName);
}

} // namespace qvr::ref
