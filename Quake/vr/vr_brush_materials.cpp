#include "q_types.h"
#include "common.h"
#include "vr_brush_materials.hpp"
#include "vr_process.hpp"
#include "vr_map_resources.hpp"
#include "vr_asset_cache.hpp"
#include "vr_brushes.hpp"
#include "vr_api_render.h"
#include "strl_fn.h"
#include "Zancle/Base/Strncmp.hpp"
#include "Zancle/Base/Strlen.hpp"
#include "Zancle/Math/Abs.hpp"
#include <glm/geometric.hpp>
#include <glm/vector_relational.hpp>

namespace qvr::brushes
{
namespace
{
// The world's textures a brush may have (usableTexture), in its order, and its default (the most used plain one), found
// once a world (the panel asks each frame): the main thread's. Emptied at a map change (the world's textures go with
// the hunk; a later world may be in the same slot) and a game directory change.
struct TextureCache
{
    const qmodel_t*        world{nullptr};
    za::Vector<texture_t*> usable;
    char                   defaultName[16]{};
    auto                   members()
    {
        return mem::list(world, usable, defaultName);
    }
};
mem::AssetCache<TextureCache> textureCache{"brush textures", mem::MapChange};

mem::Process<MaterialView> materials{};
} // namespace

void attachMaterials(const MaterialView& view)
{
    materials = view;
}

const MaterialView* materialView()
{
    return materials.generated ? &materials : nullptr;
}

namespace detail
{
[[nodiscard]] int idFromName(const char* name)
{
    const za::SizeT n = ZA_STRLEN(modelPrefix);
    if (ZA_STRNCMP(name, modelPrefix, n) != 0)
    {
        return 0;
    }
    return Q_atoi(name + n);
}

// A brush's or a group's model name (the models' room counts them apart from the map's own).
[[nodiscard]] bool isBrushName(const char* name)
{
    return idFromName(name) > 0 || !ZA_STRNCMP(name, groupPrefix, ZA_STRLEN(groupPrefix));
}

} // namespace detail
bool isRuntime(const qmodel_t* model)
{
    return model && model->name[0] == '*' && detail::isBrushName(model->name);
}

bool usableTexture(const texture_t* t)
{
    // Dedicated hosts have the same BSP material metadata, without a GPU upload.
    if (!t || !t->name[0] || !t->width || !t->height)
    {
        return false;
    }
    if (t->type != TEXTYPE_DEFAULT && t->type != TEXTYPE_CUTOUT)
    {
        return false; // (sky, liquids)
    }
    if (t->name[0] == '+' && t->name[1] != '0' && t->name[1] != 'a' && t->name[1] != 'A')
    {
        return false; // (an animation's later frames: its first is the one)
    }
    return q_strncasecmp(t->name, "trigger", 7) != 0 && q_strncasecmp(t->name, "clip", 4) != 0 &&
           q_strncasecmp(t->name, "skip", 4) != 0 && q_strncasecmp(t->name, "hint", 4) != 0 &&
           q_strncasecmp(t->name, "notexture", 9) != 0;
}

namespace
{

// The world's usable textures and its default (textureCache), found for the world now (again after a map change).
[[nodiscard]] const TextureCache& textures()
{
    TextureCache&   c = textureCache;
    const qmodel_t* w = mapresources::brushWorld();
    if (c.world == w && !c.usable.empty())
    {
        return c;
    }
    c.world = w;
    c.usable.clear();
    c.defaultName[0] = 0;
    if (!w || !w->textures)
    {
        return c;
    }
    for (int i = 0; i < w->numtextures; i++)
    {
        if (usableTexture(w->textures[i]))
        {
            c.usable.pushBack(w->textures[i]);
        }
    }
    // The map's most used plain texture (its walls').
    const texture_t* best = c.usable.empty() ? nullptr : c.usable[0];
    if (w->surfaces)
    {
        za::Vector<int> uses(static_cast<za::SizeT>(w->numtextures), 0);
        for (int i = 0; i < w->numsurfaces; i++)
        {
            const mtexinfo_t* ti = w->surfaces[i].texinfo;
            if (ti && ti->texnum >= 0 && ti->texnum < w->numtextures)
            {
                uses[static_cast<za::SizeT>(ti->texnum)]++;
            }
        }
        int most = 0;
        for (int i = 0; i < w->numtextures; i++)
        {
            const texture_t* t = w->textures[i];
            // (a wall's texture: not a trim strip, a light's or a button's)
            if (usableTexture(t) && t->type == TEXTYPE_DEFAULT && t->name[0] != '+' && t->width >= 32 &&
                t->height >= 32 && uses[static_cast<za::SizeT>(i)] > most)
            {
                most = uses[static_cast<za::SizeT>(i)];
                best = t;
            }
        }
    }
    q_strlcpy(c.defaultName, best ? best->name : "base", sizeof(c.defaultName));
    return c;
}

} // namespace

int textureCount()
{
    return static_cast<int>(textures().usable.size());
}

texture_t* textureAt(int index)
{
    const TextureCache& c = textures();
    return index >= 0 && index < static_cast<int>(c.usable.size()) ? c.usable[static_cast<za::SizeT>(index)] : nullptr;
}


const char* defaultTexture()
{
    const auto& c = textures();
    return c.defaultName[0] ? c.defaultName : "base";
}

const char* TextureChoice::name() const
{
    return selected[0] && usableTexture(detail::worldTexture(selected)) ? selected : defaultTexture();
}
void TextureChoice::select(const char* texture)
{
    if (const auto* t = detail::worldTexture(texture); usableTexture(t))
        q_strlcpy(selected, t->name, sizeof(selected));
}
} // namespace qvr::brushes

namespace qvr::lightfixtures
{
bool lightTexture(const char* name)
{
    return name && name[0] != '*' && q_strncasecmp(name, "sky", 3) != 0 &&
           (q_strcasestr(name, "light") || q_strcasestr(name, "lite"));
}

bool onDark(const za::Vector<Dark>& dark, const glm::dvec3& p, const glm::dvec3& n)
{
    for (const Dark& d : dark)
    {
        if (glm::dot(d.normal, n) > 0.99 && za::abs(glm::dot(d.normal, p) - d.dist) < 1.0 &&
            glm::all(glm::greaterThan(p, d.lo - 1.0)) && glm::all(glm::lessThan(p, d.hi + 1.0)))
        {
            return true;
        }
    }
    return false;
}
} // namespace qvr::lightfixtures

extern "C" int VR_IsRuntimeBrushModel(const qmodel_t* mod)
{
    if (qvr::brushes::isRuntime(mod))
        return 1;
    const auto* view = qvr::brushes::materialView();
    return view && view->isFlood(mod);
}
