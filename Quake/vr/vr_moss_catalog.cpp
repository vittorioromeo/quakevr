// Texture overrides and material defaults shared between server probes and rendered growth.
#include "vr_alloccount.h"
#include "vr_moss_catalog.hpp"
#include "vr_surface_material.hpp"
#include "vr_process.hpp"
#include "vr_files.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/String/String.hpp"
#include "q_types.h"
#include "q_ctype.h"
#include "common.h"
#include "console.h"
#include "gl_model.h"
#include "strl_fn.h"
namespace qvr::ambmoss
{
[[nodiscard]] static bool patternMatch(const char* pat, const char* s)
{
    for (;; ++pat, ++s)
    {
        if (*pat == '*')
        {
            while (*pat == '*')
            {
                ++pat;
            }
            if (!*pat)
            {
                return true;
            }
            for (; *s; ++s)
            {
                if (patternMatch(pat, s))
                {
                    return true;
                }
            }
            return false;
        }
        const char a = static_cast<char>(q_tolower(*pat));
        const char b = static_cast<char>(q_tolower(*s));
        if (!a)
        {
            return !b;
        }
        if (!b || (a != '?' && a != b))
        {
            return false;
        }
    }
}

// ---- the marks file (quakevr/ambient_moss.txt) ------------------------------------------------------------------

namespace
{
struct Catalog
{
    za::Vector<Mark> entries;
    const char*      file{"ambient_moss.txt"};
    int              generation{};
    bool             loaded{};
};
mem::Process<Catalog> catalog;
} // namespace
const char* marksFile()
{
    return catalog.file;
}
int marksCount()
{
    return static_cast<int>(catalog.entries.size());
}
int marksGeneration()
{
    if (!catalog.loaded)
        marksLoad();
    return catalog.generation;
}
void useMarksFile(const char* file)
{
    catalog.file = file ? file : "ambient_moss.txt";
    marksLoad();
}
void marksLoad()
{
    catalog.entries.clear();
    catalog.loaded = true;
    ++catalog.generation;
    char* data = reinterpret_cast<char*>(COM_LoadMallocFile(marksFile(), nullptr));
    if (!data)
    {
        Con_DPrintf("moss: no %s (Auto for every texture)\n", marksFile());
        return;
    }
    int lineNo = 0;
    files::forLines(za::StringView{data},
                    [&](const za::StringView line)
    {
        ++lineNo;
        files::Words words{line};
        za::String   name, kind;
        if (!words.next(name) || name.cStr()[0] == '#' || !words.next(kind))
        {
            return;
        }
        Mark m{};
        q_strlcpy(m.pattern, name.cStr(), sizeof(m.pattern));
        bool known = false;
        for (int k = 0; k < 5; ++k)
        {
            if (!q_strcasecmp(kind.cStr(), KIND_NAMES[k]))
            {
                m.kind = static_cast<Kind>(k);
                known  = true;
            }
        }
        if (!known)
        {
            Con_Warning("%s:%d: %s is not auto, moss, roots, both or never\n", marksFile(), lineNo, kind.cStr());
            return;
        }
        za::String key;
        float      value = 0.f;
        while (words.next(key) && words.next(value))
        {
            if (!q_strcasecmp(key.cStr(), "density"))
            {
                m.density = za::clamp(value, 0.f, 10.f);
            }
            else if (!q_strcasecmp(key.cStr(), "length"))
            {
                m.length = za::clamp(value, 0.1f, 5.f);
            }
        }
        catalog.entries.pushBack(m);
    });
    VR_HeapFree(data);
    Con_DPrintf("moss: %d texture marks from %s\n", static_cast<int>(catalog.entries.size()), marksFile());
}

[[nodiscard]] const Mark* markFor(const char* tex)
{
    if (!catalog.loaded)
    {
        marksLoad();
    }
    // (an exact name first, then the first pattern that matches, in the file's order)
    for (const Mark& m : catalog.entries)
    {
        if (!q_strcasecmp(m.pattern, tex))
        {
            return &m;
        }
    }
    for (const Mark& m : catalog.entries)
    {
        if (patternMatch(m.pattern, tex))
        {
            return &m;
        }
    }
    return nullptr;
}

// What grows under a texture: its mark, else Auto (the debris's material of its name).
[[nodiscard]] TextureKind resolveKind(const texture_t* tx)
{
    TextureKind k{};
    k.tex      = tx;
    Kind  kind = Kind::Auto;
    float dens = 1.f, len = 1.f;
    if (const Mark* m = markFor(tx->name))
    {
        kind  = m->kind;
        dens  = m->density;
        len   = m->length;
        k.why = "its mark";
    }
    if (kind == Kind::Auto)
    {
        switch (debris::materialOf(tx->name))
        {
            case debris::Material::Natural:
                kind = Kind::Roots, k.rootShare = 0.6f, k.why = "Auto: natural";
                break;
            case debris::Material::Fieldstone:
                kind = Kind::Both, k.rootShare = 0.3f, k.why = "Auto: fieldstone";
                break;
            case debris::Material::Masonry:
                kind = Kind::Moss, k.rootShare = 0.12f, k.why = "Auto: masonry";
                break;
            case debris::Material::Brick:
                kind = Kind::Moss, k.rootShare = 0.08f, k.why = "Auto: brick";
                break;
            case debris::Material::Wood:
                kind = Kind::Both, k.rootShare = 0.25f, k.why = "Auto: wood";
                break;
            default:
                kind = Kind::Never, k.why = "Auto: not rock, brick, wood or dirt";
                break;
        }
    }
    else
    {
        k.rootShare = kind == Kind::Moss ? 0.1f : kind == Kind::Roots ? 0.85f : 0.45f;
    }
    k.grows   = kind != Kind::Never && dens > 0.f;
    k.density = dens;
    k.length  = len;
    return k;
}

} // namespace qvr::ambmoss
