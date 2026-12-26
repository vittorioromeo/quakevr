// vr_vram.cpp -- see vr_vram.hpp. The core names every image and buffer that it has (qvk_memory_report); the name each
// was made with says what it is.

#include "vr_vram.hpp"
#include "sys.h"
#include "common.h"
#include "cmd.h"
#include "console.h"
#include "client.h"
#include "gl_model.h" // cl.worldmodel->name
#include "Zancle/Base/Macros.hpp"
#include "Zancle/Base/Strchr.hpp"
#include "vr_files.hpp"
#include "vk/qvk.h"
#include "vr_gpustats.hpp"

#include "Zancle/Algorithm/Sort.hpp"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strstr.hpp"
#include "Zancle/Container/AnkerlUnorderedDense.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/String/String.hpp"

#include <stdio.h>
#include <time.h>

namespace qvr::vram
{
namespace
{

// ---- What the core has ---------------------------------------------------------------------------------

struct Format
{
    const char* name;
    int         bytes; // a texel's
};
constexpr Format formats[] = {
    // clang-format off
    {"none", 0}, {"RGBA8", 4}, {"RGBA8_SRGB", 4}, {"BGRA8", 4}, {"RGB10A2", 4}, {"RGBA16F", 8}, {"RGBA32F", 16},
    {"RG11B10F", 4}, {"R8", 1}, {"RG8", 2}, {"R8UI", 1}, {"R32UI", 4}, {"R16F", 2}, {"R32F", 4}, {"RG16F", 4},
    {"RG32UI", 8}, {"RGBA16I", 8}, {"RGBA32UI", 16}, {"D16", 2}, {"D32F", 4}, {"D32F_S8", 8}, {"D24_S8", 4},
    // clang-format on
};
static_assert(sizeof(formats) / sizeof(formats[0]) == QVK_FMT_COUNT);

// One image or buffer.
struct Object
{
    bool           image{false};
    za::U32        id{0}; // an image's
    za::String     label;
    qvk_image_desc desc{}; // an image's
    double         bytes{0.0};

    [[nodiscard]] const char* kind() const
    {
        return image ? "image" : "buffer";
    }
    [[nodiscard]] int layers() const // (a cube's faces, a volume's slices)
    {
        return za::max(desc.layers, 1) * (desc.kind == QVK_CUBE ? 6 : 1) * za::max(desc.depth, 1);
    }
};

// A runtime's image has no memory of ours: its size by its description.
[[nodiscard]] double describedBytes(const Object& o)
{
    double texels = 0.0;
    for (int level = 0; level < za::max(o.desc.levels, 1); level++)
    {
        texels += static_cast<double>(za::max(o.desc.width >> level, 1)) * za::max(o.desc.height >> level, 1);
    }
    return texels * o.layers() * za::max(o.desc.samples, 1) * formats[o.desc.format].bytes;
}

void addObject(void* ctx, const char* name, qvk_image image, uint64_t bytes, uint32_t)
{
    Object o;
    o.image = image.id != 0;
    o.id    = image.id;
    o.label = name;
    o.bytes = static_cast<double>(bytes);
    if (o.image)
    {
        o.desc = *qvk_image_info(image);
        if (!bytes && !(o.desc.use & QVK_TILE))
        {
            o.bytes = describedBytes(o);
        }
    }
    static_cast<za::Vector<Object>*>(ctx)->pushBack(ZA_MOVE(o));
}

// ---- What each object is ----------------------------------------------------------------------------

// The group: its label, digits as '#' ("lightmap0003" and "lightmap0004" one group), a model's textures by model
// ("progs/ogre.mdl:frame0" -> "progs/ogre.mdl").
[[nodiscard]] za::String groupOf(const za::String& label)
{
    za::String      g;
    const char*     s     = label.cStr();
    const char*     end   = ZA_STRCHR(s, '|');
    const char*     colon = ZA_STRCHR(s, ':');
    const za::SizeT n     = colon && (ZA_STRSTR(s, ".mdl") || ZA_STRSTR(s, ".bsp") || ZA_STRSTR(s, ".spr"))
                                ? static_cast<za::SizeT>(colon - s)
                            : end ? static_cast<za::SizeT>(end - s)
                                  : label.size();
    for (za::SizeT i = 0; i < n; i++)
    {
        const char c = s[i];
        if (c >= '0' && c <= '9')
        {
            if (g.empty() || g[g.size() - 1] != '#')
            {
                g += '#';
            }
        }
        else
        {
            g += c;
        }
    }
    return g;
}

// The categories, the first whose words the label holds (lower case); the order matters.
struct Rule
{
    const char* category;
    const char* words[12];
};
constexpr Rule rules[] = {
    // clang-format off
    {"xr swapchain images (runtime's)", {"xr swapchain", nullptr}},
    {"eye scene targets (colour, depth, msaa, oit)", {"scene", "oit ", "composite", "resolve", "stereo", nullptr}},
    {"shadow atlases", {"shadow", nullptr}},
    {"post targets: bloom, tonemap, upscale, foveation", {"bloom", "tonemap", "upscale", "fovea", "sharpen", "resample", nullptr}},
    {"effect targets: haze, water, particles, trails", {"haze", "water", "particle under", "half-res", "trail", "liquid", nullptr}},
    {"envmaps, light clusters", {"envmap", "cube", "light cluster", "lighting", nullptr}},
    {"gates/portals", {"portal", "gate", nullptr}},
    {"text3d screens, panels, menu, gadgets", {"text", "screen", "canvas", "menu", "hud", "board", "gadget", "spectator", nullptr}},
    {"wounds, blood, gore", {"wound", "blood", "gore", "wash", "spatter", nullptr}},
    {"decals, particle atlases, detail", {"decal", "particle atlas", "detail", nullptr}},
    {"generated normal maps (vrnorm)", {"_norm", "vrnorm", nullptr}},
    {"lightmaps", {"lightmap", "luxmap", nullptr}},
    {"world textures (bsp)", {".bsp", nullptr}},
    {"model skins (mdl, HD replacements, limbs)", {".mdl", "progs/", nullptr}},
    {"sprites", {".spr", nullptr}},
    {"sky", {"sky", nullptr}},
    {"2D: console, font, pics, palette", {"conchars", "gfx/", "wad", "conback", "char", "scrap", "palette", nullptr}},
    {"buffers: vertices, uniforms, uploads", {"buffer", "vbo", "ubo", "ssbo", "upload", "frame", "vert", "indices", nullptr}},
    // clang-format on
};

// Render targets: sized by the eyes' resolution (the settings'), not by what the map loads.
[[nodiscard]] bool isTargetCategory(const char* category)
{
    return ZA_STRSTR(category, "target") || ZA_STRSTR(category, "swapchain") || ZA_STRSTR(category, "post:") ||
           ZA_STRSTR(category, "shadow atlases") || ZA_STRSTR(category, "gates");
}

[[nodiscard]] const char* categoryOf(const Object& o)
{
    char      lower[160];
    za::SizeT n = 0;
    for (; n < o.label.size() && n + 1 < sizeof(lower); n++)
    {
        const char c = o.label[n];
        lower[n]     = c >= 'A' && c <= 'Z' ? static_cast<char>(c - 'A' + 'a') : c;
    }
    lower[n] = '\0';
    for (const Rule& r : rules)
    {
        for (const char* const* w = r.words; *w; w++)
        {
            if (ZA_STRSTR(lower, *w))
            {
                return r.category;
            }
        }
    }
    return !o.image ? "other buffers" : "other textures";
}

// ---- What the last report found ------------------------------------------------------------------------

struct Sum
{
    double bytes{0.0};
    int    count{0};
};

struct Last
{
    bool                                          scanned{false};
    ankerl::unordered_dense::map<za::String, Sum> objects; // by keyOf, the bytes of one
};
Last last;

// The same name and size are the same object to `diff`: a texture made anew as it was is no change.
[[nodiscard]] za::String keyOf(const Object& o)
{
    char size[32];
    snprintf(size, sizeof(size), "|%.0f", o.bytes);
    return o.label + size;
}

[[nodiscard]] double mb(double bytes)
{
    return bytes / 1048576.0;
}

void writeCsv(const za::Vector<Object>& objects)
{
    const za::String path = files::profileFile("vram_", time(nullptr));
    FILE*            f    = fopen(path.cStr(), "w");
    if (!f)
    {
        Con_Printf("vr_vram_report: cannot write %s\n", path.cStr());
        return;
    }
    fprintf(f, "kind,name,category,group,label,width,height,depth,levels,samples,format,kb\n");
    for (const Object& o : objects)
    {
        const auto field = [](za::String text)
        {
            for (char& c : text)
            {
                c = c == ',' || c == '"' ? ';' : c;
            }
            return text;
        };
        fprintf(f,
                "%s,%u,%s,%s,%s,%d,%d,%d,%d,%d,%s,%.1f\n",
                o.kind(),
                o.id,
                field(categoryOf(o)).cStr(),
                field(groupOf(o.label)).cStr(),
                field(o.label).cStr(),
                o.desc.width,
                o.desc.height,
                o.image ? o.layers() : 0,
                o.desc.levels,
                o.desc.samples,
                o.image ? formats[o.desc.format].name : "",
                o.bytes / 1024.0);
    }
    fclose(f);
    Con_Printf("vr_vram_report: %d objects written to %s\n", static_cast<int>(objects.size()), path.cStr());
}

} // namespace

namespace
{

// The objects' sums (report_f): by category, by group, by kind, all of them, the render targets.
struct Sums
{
    ankerl::unordered_dense::map<za::String, Sum> byCategory, byGroup;
    Sum                                           images, buffers, total, targets;
};

// Categories, groups.
Sums sumUp(const za::Vector<Object>& objects)
{
    Sums                                           sums;
    ankerl::unordered_dense::map<za::String, Sum>& byCategory = sums.byCategory;
    ankerl::unordered_dense::map<za::String, Sum>& byGroup    = sums.byGroup;
    Sum &images = sums.images, &buffers = sums.buffers, &total = sums.total, &targets = sums.targets;
    for (const Object& o : objects)
    {
        const char* cat = categoryOf(o);
        Sum&        c   = byCategory[za::String{cat}];
        c.bytes += o.bytes;
        c.count++;
        Sum& g = byGroup[groupOf(o.label)];
        g.bytes += o.bytes;
        g.count++;
        Sum& k = o.image ? images : buffers;
        k.bytes += o.bytes;
        k.count++;
        total.bytes += o.bytes;
        total.count++;
        if ((o.desc.use & QVK_DRAWN) || isTargetCategory(cat))
        {
            targets.bytes += o.bytes;
            targets.count++;
        }
    }
    return sums;
}

// Windows' count (gpustats): ours and the others'.
struct ProcessVram
{
    za::Vector<gpustats::ProgramVram> programs;
    double                            selfMb = -1.0, selfShared = 0.0, othersMb = 0.0;
    gpustats::Vram                    device;
};

ProcessVram processVram()
{
    ProcessVram pv;
    pv.programs    = gpustats::programVram();
    double &selfMb = pv.selfMb, &selfShared = pv.selfShared, &othersMb = pv.othersMb;
    for (const gpustats::ProgramVram& p : pv.programs)
    {
        if (p.self)
        {
            selfMb     = p.dedicatedMb;
            selfShared = p.sharedMb;
        }
        else
        {
            othersMb += p.dedicatedMb;
        }
    }
    gpustats::readVramNow();
    pv.device = gpustats::latestVram();
    return pv;
}

// The report's head: Windows' count, the render targets, the images and the buffers.
void printTotals(const Sums& sums, const ProcessVram& pv, double scanMs)
{
    const double          selfMb = pv.selfMb, selfShared = pv.selfShared, othersMb = pv.othersMb;
    const gpustats::Vram& device = pv.device;
    const Sum &           images = sums.images, &buffers = sums.buffers, &total = sums.total, &targets = sums.targets;
    Con_Printf("vr_vram_report, map \"%s\" (%.1f ms)\n", cl.worldmodel ? cl.worldmodel->name : "", scanMs);
    if (selfMb >= 0.0)
    {
        Con_Printf("  this process (Windows): %.0f MB dedicated, %.0f MB shared; other programs %.0f MB",
                   selfMb,
                   selfShared,
                   othersMb);
        if (device.totalMb > 0)
        {
            Con_Printf("; the GPU: %d of %d MB used", device.totalMb - device.freeMb, device.totalMb);
        }
        Con_Printf("\n");
    }
    else
    {
        Con_Printf("  this process: not counted here (Windows' GPU Process Memory counters)\n");
    }
    Con_Printf("  render targets (sized by the eyes, not the map): %.0f MB in %d\n", mb(targets.bytes), targets.count);
    Con_Printf("  the renderer's: %.0f MB = images %.0f MB (%d), buffers %.0f MB (%d)\n",
               mb(total.bytes),
               mb(images.bytes),
               images.count,
               mb(buffers.bytes),
               buffers.count);
    if (selfMb >= 0.0)
    {
        Con_Printf("  not in them (driver, shaders, the runtime's own, room in the renderer's blocks): %.0f MB\n",
                   selfMb - mb(total.bytes));
    }
}

// By category, by group (the largest 24, or `all`), the largest objects, the programs on the GPU.
void printLists(const Sums& sums, const za::Vector<Object>& objects, const za::Vector<gpustats::ProgramVram>& programs, bool all)
{
    const ankerl::unordered_dense::map<za::String, Sum>& byCategory = sums.byCategory;
    const ankerl::unordered_dense::map<za::String, Sum>& byGroup    = sums.byGroup;
    const auto sorted = [](const ankerl::unordered_dense::map<za::String, Sum>& m)
    {
        za::Vector<const ankerl::unordered_dense::map<za::String, Sum>::value_type*> v;
        for (const auto& e : m)
        {
            v.pushBack(&e);
        }
        za::quickSort(v.begin(), v.end(), [](const auto* a, const auto* b) { return a->second.bytes > b->second.bytes; });
        return v;
    };
    Con_Printf("  by category:\n");
    for (const auto* e : sorted(byCategory))
    {
        Con_Printf("    %8.1f MB  %4d  %s\n", mb(e->second.bytes), e->second.count, e->first.cStr());
    }
    const int groupLines = all ? 100000 : 24;
    Con_Printf("  by group (the largest %s):\n", all ? "first" : "24; 'all' for every one");
    int shown = 0;
    for (const auto* e : sorted(byGroup))
    {
        if (shown++ >= groupLines || (!all && e->second.bytes < 1024.0 * 64))
        {
            break;
        }
        Con_Printf("    %8.1f MB  %4d  %s\n", mb(e->second.bytes), e->second.count, e->first.cStr());
    }
    Con_Printf("  the largest objects:\n");
    za::Vector<const Object*> big;
    for (const Object& o : objects)
    {
        big.pushBack(&o);
    }
    za::quickSort(big.begin(), big.end(), [](const Object* a, const Object* b) { return a->bytes > b->bytes; });
    for (za::SizeT i = 0; i < big.size() && i < 12; i++)
    {
        const Object& o = *big[i];
        if (o.image)
        {
            Con_Printf("    %8.1f MB  image %dx%dx%d %d lv %d smp %s \"%s\"\n",
                       mb(o.bytes),
                       o.desc.width,
                       o.desc.height,
                       o.layers(),
                       o.desc.levels,
                       o.desc.samples,
                       formats[o.desc.format].name,
                       o.label.cStr());
        }
        else
        {
            Con_Printf("    %8.1f MB  buffer \"%s\"\n", mb(o.bytes), o.label.cStr());
        }
    }
    if (!programs.empty())
    {
        Con_Printf("  programs on the GPU (dedicated MB):");
        int listed = 0;
        for (const gpustats::ProgramVram& p : programs)
        {
            if (listed++ >= 10 || p.dedicatedMb < 20.0)
            {
                break;
            }
            Con_Printf(" %s%s %.0f", p.name.cStr(), p.self ? " (us)" : "", p.dedicatedMb);
        }
        Con_Printf("\n");
    }
}

[[nodiscard]] ankerl::unordered_dense::map<za::String, Sum> byKey(const za::Vector<Object>& objects)
{
    ankerl::unordered_dense::map<za::String, Sum> m;
    for (const Object& o : objects)
    {
        Sum& s  = m[keyOf(o)];
        s.bytes = o.bytes;
        s.count++;
    }
    return m;
}

// What came and went since the last report.
void printDiff(const za::Vector<Object>& objects)
{
    ankerl::unordered_dense::map<za::String, Sum> made, freed;
    const auto                                    now  = byKey(objects);
    const auto                                    more = [](const auto& a, const auto& b, auto& out)
    {
        for (const auto& [key, s] : a)
        {
            const auto it = b.find(key);
            const int  n  = s.count - (it == b.end() ? 0 : it->second.count);
            if (n > 0)
            {
                Sum& g = out[groupOf(key)];
                g.bytes += s.bytes * n;
                g.count += n;
            }
        }
    };
    more(now, last.objects, made);
    more(last.objects, now, freed);
    Sum madeAll, freedAll;
    for (const auto& [g, s] : made)
    {
        madeAll.bytes += s.bytes;
        madeAll.count += s.count;
    }
    for (const auto& [g, s] : freed)
    {
        freedAll.bytes += s.bytes;
        freedAll.count += s.count;
    }
    Con_Printf("  since the last report: %.1f MB made (%d), %.1f MB freed (%d); by group, the largest net first:\n",
               mb(madeAll.bytes),
               madeAll.count,
               mb(freedAll.bytes),
               freedAll.count);
    ankerl::unordered_dense::map<za::String, Sum> net;
    for (const auto& [g, s] : made)
    {
        net[g].bytes += s.bytes;
        net[g].count += s.count;
    }
    for (const auto& [g, s] : freed)
    {
        net[g].bytes -= s.bytes;
        net[g].count -= s.count;
    }
    za::Vector<const decltype(net)::value_type*> v;
    for (const auto& e : net)
    {
        v.pushBack(&e);
    }
    za::quickSort(v.begin(), v.end(), [](const auto* a, const auto* b) {
        return ZA_MATH_FABS(a->second.bytes) > ZA_MATH_FABS(b->second.bytes);
    });
    for (za::SizeT i = 0; i < v.size() && i < 16; i++)
    {
        const auto& [g, s] = *v[i];
        const Sum m        = made.contains(g) ? made[g] : Sum{};
        const Sum f        = freed.contains(g) ? freed[g] : Sum{};
        Con_Printf("    %+8.1f MB (%+d): made %d (%.1f MB), freed %d (%.1f MB)  %s\n",
                   mb(s.bytes),
                   s.count,
                   m.count,
                   mb(m.bytes),
                   f.count,
                   mb(f.bytes),
                   g.cStr());
    }
}

// This report kept for the next (diff).
void remember(const za::Vector<Object>& objects)
{
    last.objects = byKey(objects);
    last.scanned = true;
}

} // namespace

void report_f()
{
    bool diff = false, csv = false, all = false;
    for (int i = 1; i < Cmd_Argc(); i++)
    {
        const char* a = Cmd_Argv(i);
        diff |= !q_strcasecmp(a, "diff");
        csv |= !q_strcasecmp(a, "csv");
        all |= !q_strcasecmp(a, "all");
    }
    const double       start = Sys_DoubleTime();
    za::Vector<Object> objects;
    qvk_memory_report(addObject, &objects);
    const double scanMs = (Sys_DoubleTime() - start) * 1000.0;

    const Sums        sums = sumUp(objects);
    const ProcessVram pv   = processVram();
    printTotals(sums, pv, scanMs);
    printLists(sums, objects, pv.programs, all);
    if (diff && last.scanned)
    {
        printDiff(objects);
    }
    remember(objects);
    if (csv)
    {
        writeCsv(objects);
    }
}

} // namespace qvr::vram
