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
#include "vr_geomodtex.hpp"
#include "vr_shared_world.hpp"
#include <stdlib.h>

namespace qvr::geomod
{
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
using Rules = za::Vector<InsideRule>;
seat::SharedWorld<Rules, seat::Replication::Authoritative> rules{"carved wall materials"};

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
    rules.get().clear();
    const char* force = vr_geomod_insides_force.string; // (a test aid: every wall's inside the one named, first)
    if (force && force[0])
    {
        InsideRule r;
        q_strlcpy(r.glob, "*", sizeof(r.glob));
        if (insideLook(force, r.look))
        {
            rules.get().pushBack(r);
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
            Con_Printf("\x02%s: no material \"%s\" (unknown metal stone brick rock wood dirt)\n", insidesPath, com_token);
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
            rules.get().pushBack(r);
        }
    }
    free(file);
}

} // namespace

const char* insideTexture(const char* wall)
{
    if (!wall || !wall[0] || vr_geomod_insides.value == 0.f)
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
    for (const InsideRule& r : rules.get())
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
    for (const InsideRule& r : rules.get())
    {
        if (!q_strcasecmp(r.look, name))
            return true;
    }
    return false;
}
} // namespace qvr::geomod
