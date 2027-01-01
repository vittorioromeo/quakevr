// Wall material decisions belong to the simulation. No image uploads or GL resources here.
#include "q_types.h"
#include "q_stdinc.h"
#include "common.h"
#include "console.h"
#include "strl_fn.h"
#include "Zancle/String/StringView.hpp"
#include "cvars/vr_cvars_misc_g.hpp"
#include "tunables/vr_tunables_geomod.hpp"
#include "vr_blastkinds.hpp"
#include "vr_brushes.hpp"
#include "vr_files.hpp"
#include "vr_geomod.hpp"
#include "vr_map_resources.hpp"
#include "Zancle/Math/Abs.hpp"
#include "vr_geomodtex.hpp"
#include "vr_asset_cache.hpp"
#include "vr_geomoddoors.hpp"
#include "cvars/vr_cvars_misc_b.hpp"
#include "Zancle/Math/MinMax.hpp"
#include <stdlib.h>

namespace qvr::geomod
{
bool verticalGrain(const char* texture)
{
    const auto* m = mapresources::world();
    if (!m || !texture[0])
        return false;
    for (int i = 0; i < m->numtextures; ++i)
    {
        const auto* t = m->textures[i];
        if (!t || q_strcasecmp(t->name, texture) || t->width < 4 || t->height < 4)
            continue;
        // The kit strips id's textures. mapgeom.Tex lays the grain of those planks along V.
        // A dedicated host has no replacement pixels. Never use a local copy for physics.
        if (t->stripped)
            return true;
        // Contrast changes fastest across the grain. Use the indexed BSP pixels, never a renderer's replacement
        // texture. Jitter the lattice so a repeating plank edge cannot fall between all samples.
        const auto* pixels = reinterpret_cast<const byte*>(t + 1);
        unsigned    across = 0, down = 0;
        for (unsigned j = 0; j < 256; ++j)
        {
            const auto  x = (j * 73 + j / 16) % (t->width - 3);
            const auto  y = (j * 31 + j / 11) % (t->height - 3);
            const auto* p = pixels + y * t->width + x;
            across += za::min(12, za::abs(int(p[0]) - int(p[3])));
            down += za::min(12, za::abs(int(p[0]) - int(p[3 * t->width])));
        }
        return across > down;
    }
    return false;
}

const char* bedrockTexture()
{
    const char* wanted = vr_geomod_bedrock_texture.string;
    if (wanted && wanted[0])
    {
        for (int i = 0; i < brushes::textureCount(); ++i)
        {
            const texture_t* t = brushes::textureAt(i);
            if (t && !q_strcasecmp(t->name, wanted) && brushes::usableTexture(t))
            {
                return t->name;
            }
        }
    }
    return rockName;
}

namespace
{

// geomodinsides: quakevr/data/geomod_insides.txt's rules in its order (loadInsides), the first a wall matches wins.
struct InsideRule
{
    char glob[32]{};   // a `texture` rule's glob of the wall's texture name ("": a `material` rule)
    int  material{-1}; // a `material` rule's blastcarve::Material
    char look[16]{};   // the inside's texture ("": the wall's own)
};
struct Rules
{
    za::Vector<InsideRule> entries;
};
mem::AssetCache<Rules> rules{"carved wall materials", mem::MapChange};

constexpr const char* insidesPath              = "data/geomod_insides.txt";
constexpr const char* insideWords[insideCount] = {"metal", "wood", "stone", "brick", "concrete", "dirt"};

// An inside's texture by its word in the file: one of insideWords, `rock` (the bedrock's), `wall` (the wall's own:
// ""), or a texture of the map's by its name. False: none of these.
[[nodiscard]] bool insideLook(const char* word, char (&out)[16])
{
    out[0] = '\0';
    if (!q_strcasecmp(word, "wall"))
    {
        return true;
    }
    if (!q_strcasecmp(word, "rock"))
    {
        q_strlcpy(out, bedrockTexture(), sizeof(out));
        return true;
    }
    for (int k = 0; k < insideCount; ++k)
    {
        if (!q_strcasecmp(word, insideWords[k]))
        {
            q_strlcpy(out, insideNames[k], sizeof(out));
            return true;
        }
    }
    for (int i = 0; i < brushes::textureCount(); ++i)
    {
        const texture_t* t = brushes::textureAt(i);
        if (t && !q_strcasecmp(t->name, word) && brushes::usableTexture(t))
        {
            q_strlcpy(out, t->name, sizeof(out));
            return true;
        }
    }
    return false;
}

void loadInsides()
{
    rules.entries.clear();
    const char* force = vr_geomod_insides_force.string; // (a test aid: every wall's inside the one named, first)
    if (force && force[0])
    {
        InsideRule r;
        q_strlcpy(r.glob, "*", sizeof(r.glob));
        if (insideLook(force, r.look))
        {
            rules.entries.pushBack(r);
        }
    }
    byte* file = COM_LoadMallocFile(insidesPath, nullptr);
    if (!file)
    {
        Con_DPrintf("geomod: no %s (every cut face the wall's texture)\n", insidesPath);
        return;
    }
    const char* data = reinterpret_cast<const char*>(file);
    while ((data = COM_Parse(data)) != nullptr)
    {
        InsideRule r;
        const bool byTexture = !q_strcasecmp(com_token, "texture");
        if (!byTexture && q_strcasecmp(com_token, "material") != 0)
        {
            Con_Printf("\x02%s: \"%s\": expected \"texture <glob> <inside>\" or \"material <name> <inside>\"\n",
                       insidesPath,
                       com_token);
            break;
        }
        if ((data = COM_Parse(data)) == nullptr)
        {
            break;
        }
        if (byTexture)
        {
            q_strlcpy(r.glob, com_token, sizeof(r.glob));
        }
        for (int m = 0; !byTexture && m < static_cast<int>(blastcarve::Material::Count); ++m)
        {
            if (!q_strcasecmp(com_token, blastcarve::materialName(static_cast<blastcarve::Material>(m))))
            {
                r.material = m;
            }
        }
        const bool known = byTexture || r.material >= 0;
        if (!known)
        {
            Con_Printf("\x02%s: no material \"%s\" (unknown metal stone brick rock wood dirt glass)\n", insidesPath, com_token);
        }
        if ((data = COM_Parse(data)) == nullptr)
        {
            break;
        }
        if (!insideLook(com_token, r.look))
        {
            Con_Printf(
                "\x02%s: \"%s\": not an inside (metal wood stone brick concrete dirt rock wall) nor a texture of "
                "this map's\n",
                insidesPath,
                com_token);
        }
        else if (known)
        {
            rules.entries.pushBack(r);
        }
    }
    free(file);
}

} // namespace

const char* insideTexture(const char* wall)
{
    return insideTexture(wall, vr_geomod_insides.value != 0.f);
}

const char* insideTexture(const char* wall, bool enabled)
{
    if (!wall || !wall[0] || !enabled)
    {
        return wall;
    }
    if (!q_strcasecmp(wall, rockName) || !q_strcasecmp(wall, coreName))
        return wall;
    for (const char* name : insideNames)
    {
        if (!q_strcasecmp(wall, name))
        {
            return wall; // (an inside's own, the bedrock's, the core's: cut again, the same)
        }
    }
    // texmarksmat: a texture marked with a material (vr_geomodtex.hpp) takes that material's inside, past the name rules.
    const auto marks    = geomodtex::marksOf(wall);
    const bool marked   = marks.material >= 0;
    const int  material = static_cast<int>(blastcarve::materialOf(wall, marks));
    for (const InsideRule& r : rules.entries)
    {
        if (r.glob[0] ? !marked && files::globMatch(za::StringView{r.glob}, za::StringView{wall}) : r.material == material)
        {
            return r.look[0] ? r.look : wall;
        }
    }
    return wall;
}

void loadMaterials()
{
    geomodtex::load();
    loadInsides();
}

bool usesInside(const char* name)
{
    for (const InsideRule& r : rules.entries)
    {
        if (!q_strcasecmp(r.look, name))
            return true;
    }
    return false;
}
} // namespace qvr::geomod

namespace qvr::blastcarve
{
namespace
{
// clang-format off
// The walls' materials by their textures' names (globs, any case; the first match wins, so the more particular first).
// id1's names and the common ones of custom maps' sets; extend freely.
struct MaterialPattern
{
    const char* glob;
    Material    m;
};
constexpr MaterialPattern materialPatterns[] = {
    {"*glass*", Material::Glass}, {"*window*", Material::Glass},
    {"*wood*", Material::Wood},   {"*crate*", Material::Wood},   {"*plank*", Material::Wood},  {"*bark*", Material::Wood},
    {"*dirt*", Material::Dirt},   {"*ground*", Material::Dirt},  {"*grass*", Material::Dirt},  {"*mud*", Material::Dirt},
    {"*sand*", Material::Dirt},   {"*swamp*", Material::Dirt},   {"*earth*", Material::Dirt},  {"*soil*", Material::Dirt},
    {"*gravel*", Material::Dirt},
    {"*rock*", Material::Rock},   {"*cliff*", Material::Rock},   {"*cave*", Material::Rock},
    {"*brick*", Material::Brick}, {"city*", Material::Brick},
    {"*stone*", Material::Stone}, {"*marb*", Material::Stone},   {"church*", Material::Stone}, {"altar*", Material::Stone},
    {"*tile*", Material::Stone},  {"grave*", Material::Stone},   {"*cobble*", Material::Stone},{"*concrete*", Material::Stone},
    {"*cement*", Material::Stone},{"*block*", Material::Stone},  {"wizwall*", Material::Stone},
    {"*metal*", Material::Metal}, {"met*", Material::Metal},     {"wizmet*", Material::Metal}, {"tech*", Material::Metal},
    {"comp*", Material::Metal},   {"plat*", Material::Metal},    {"*rivet*", Material::Metal}, {"*steel*", Material::Metal},
    {"*iron*", Material::Metal},  {"*grate*", Material::Metal},  {"door*", Material::Metal},   {"dr0*", Material::Metal},
    {"slip*", Material::Metal},   {"*pipe*", Material::Metal},   {"twall*", Material::Metal},  // (id1's tech walls)
};
// clang-format on

constexpr const char* materialNames[] = {"unknown", "metal", "stone", "brick", "rock", "wood", "dirt", "glass"};
static_assert(sizeof(materialNames) / sizeof(materialNames[0]) == static_cast<int>(Material::Count));

} // namespace
const char* materialName(Material m)
{
    const int i = static_cast<int>(m);
    return i >= 0 && i < static_cast<int>(Material::Count) ? materialNames[i] : "?";
}

Material materialOf(const char* texture)
{
    return materialOf(texture, geomodtex::marksOf(texture));
}

Material materialOf(const char* texture, const geomodtex::Marks& marks)
{
    const int marked = marks.material;
    return marked >= 0 && marked < static_cast<int>(Material::Count) ? static_cast<Material>(marked) : namedMaterial(texture);
}

Material namedMaterial(const char* texture)
{
    if (!texture || !*texture)
    {
        return Material::Unknown;
    }
    // An animation's frames ("+0slip", "+atech") and the alternate set ("-0..."): the name after the prefix.
    if ((texture[0] == '+' || texture[0] == '-') && texture[1])
    {
        texture += 2;
    }
    const za::StringView name{texture};
    for (const MaterialPattern& p : materialPatterns)
    {
        if (files::globMatch(za::StringView{p.glob}, name))
        {
            return p.m;
        }
    }
    return Material::Unknown;
}

float materialScale(Material m)
{
    if (vr_blastmat.value == 0.f)
    {
        return 1.f;
    }
    switch (m)
    {
        case Material::Metal:
            return za::max(0.f, vr_blastmat_metal.value);
        case Material::Stone:
            return za::max(0.f, vr_blastmat_stone.value);
        case Material::Brick:
            return za::max(0.f, vr_blastmat_brick.value);
        case Material::Rock:
            return za::max(0.f, vr_blastmat_rock.value);
        case Material::Wood:
            return za::max(0.f, vr_blastmat_wood.value);
        case Material::Dirt:
            return za::max(0.f, vr_blastmat_dirt.value);
        case Material::Glass:
            return za::max(0.f, vr_blastmat_glass.value);
        case Material::Unknown:
        case Material::Count:
            break;
    }
    return 1.f;
}

} // namespace qvr::blastcarve

namespace qvr::geomoddoors
{
namespace
{
// The density of a door's material (its main texture's: vr_blastkinds.hpp), wood's multiple (bodyDensity's).
[[nodiscard]] float materialDensity(blastcarve::Material m)
{
    switch (m)
    {
        case blastcarve::Material::Wood:
            return 1.f;
        case blastcarve::Material::Metal:
            return 2.f; // (a metal door: a thick panel, not solid steel)
        case blastcarve::Material::Stone:
        case blastcarve::Material::Brick:
        case blastcarve::Material::Rock:
            return 2.5f;
        case blastcarve::Material::Dirt:
            return 1.75f;
        case blastcarve::Material::Glass:
            return 1.2f;
        case blastcarve::Material::Unknown:
        case blastcarve::Material::Count:
            break;
    }
    return unknownDensity; // (most of id's doors: "door02_1" and kin)
}

} // namespace
float textureDensity(const char* texture)
{
    const auto marks = geomodtex::marksOf(texture);
    return materialDensity(blastcarve::materialOf(texture, marks)) * za::max(marks.weight, 0.05f);
}

} // namespace qvr::geomoddoors
