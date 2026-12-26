#include "vr_ladder_material.hpp"
#include "vr_process.hpp"
#include "q_types.h"
#include "common.h"
#include "bspfile.h"
#include "modelgen.h"
#include "gl_model.h"
#include "console.h"
#include "strl_fn.h"
#include "vr_alloccount.h"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/Memcpy.hpp"
#include "Zancle/Container/Vector.hpp"
namespace qvr::ladders
{
namespace
{
// The look seen (laddertex; his words 2026-11-30: "it used one of the existing wooden textures ... darker and it has a
// very deeply ingrained wood relief", "a more grimy and realistic texture, which also had some reliefs and bump maps"):
// its brushes drawn as the world, with id1's own textures from start.bsp (pak0: every install has it), loaded whatever
// the map: wizwood1_3 (dark, deep grain running down it) and metal5_1 (rusted, grimy). Their normal maps carry the
// heights parallax mapping walks (as the ammo boxes': thin pieces), so the grain stands out as the walls' relief does.
constexpr const char* lookSource = "maps/start.bsp";
struct Look
{
    const char*        name;    // its brushes' faces' texture (one of no map's: worldTexture finds the map's first)
    const char*        source;  // ... loaded from lookSource's texture so named
    const char*        glName;  // the texture manager's
    za::Vector<za::U8> storage; // texture_t, then its texels (as Mod_LoadTextures lays them out)
    bool               failed{false}; // not found in lookSource (tried again at the next map)
};
struct Looks
{
    Look of[2]{{"qvrladder_wood", "wizwood1_3", "qvrladder:wizwood1_3", {}, false},
               {"qvrladder_metal", "metal5_1", "qvrladder:metal5_1", {}, false}};
};
mem::Process<Looks> looks;

[[nodiscard]] Look& lookOf(bool metal)
{
    return looks.of[metal ? 1 : 0];
}

// Its texels read from lookSource (once a game: they stay), false if not there.
[[nodiscard]] bool readLook(Look& look)
{
    unsigned int pathId = 0;
    byte*        file   = COM_LoadMallocFile(lookSource, &pathId);
    if (!file)
    {
        return false;
    }
    const za::SizeT size  = static_cast<za::SizeT>(com_filesize);
    const auto      i32At = [&](za::SizeT at)
    {
        int v;
        if (at > size || size - at < sizeof(v))
            return -1;
        ZA_MEMCPY(&v, file + at, sizeof(v));
        return LittleLong(v);
    };
    // (dheader_t: version, then lumps of offset and length; LUMP_TEXTURES a dmiptexlump_t of miptex_t offsets.)
    const int lumpAt = i32At(4 + 8 * LUMP_TEXTURES), lumpSize = i32At(8 + 8 * LUMP_TEXTURES);
    const int count = lumpAt >= 0 && lumpSize > 4 ? i32At(static_cast<za::SizeT>(lumpAt)) : 0;
    bool      found = false;
    if (count <= 0 || count > (lumpSize - 4) / 4 || static_cast<za::SizeT>(lumpAt) > size ||
        static_cast<za::SizeT>(lumpSize) > size - lumpAt)
    {
        VR_HeapFree(file);
        return false;
    }
    for (int i = 0; i < count && !found; i++)
    {
        const int ofs = i32At(static_cast<za::SizeT>(lumpAt) + 4 + 4 * i);
        if (ofs < 0)
        {
            continue;
        }
        const za::SizeT at = static_cast<za::SizeT>(lumpAt) + ofs;
        if (at + sizeof(miptex_t) > size || ofs > lumpSize - static_cast<int>(sizeof(miptex_t)))
        {
            continue;
        }
        miptex_t mt;
        ZA_MEMCPY(&mt, file + at, sizeof(mt));
        char name[17]{};
        ZA_MEMCPY(name, mt.name, 16);
        const za::SizeT w      = static_cast<za::SizeT>(LittleLong(static_cast<int>(mt.width)));
        const za::SizeT h      = static_cast<za::SizeT>(LittleLong(static_cast<int>(mt.height)));
        const int       offset = LittleLong(static_cast<int>(mt.offsets[0]));
        if (offset < static_cast<int>(sizeof(mt)) || offset > lumpSize - ofs)
            continue;
        const za::SizeT pixelsAt = at + offset;
        if (q_strcasecmp(name, look.source) || w == 0 || h == 0 || w > 1024 || h > 1024 ||
            w * h > static_cast<za::SizeT>(lumpSize - ofs - offset))
        {
            continue;
        }
        look.storage.resize(sizeof(texture_t) + w * h);
        texture_t* tx = reinterpret_cast<texture_t*>(look.storage.data());
        *tx           = texture_t{};
        q_strlcpy(tx->name, look.name, sizeof(tx->name));
        tx->width  = static_cast<unsigned>(w);
        tx->height = static_cast<unsigned>(h);
        tx->type   = TEXTYPE_DEFAULT;
        ZA_MEMCPY(tx + 1, file + pixelsAt, w * h);
        found = true;
    }
    VR_HeapFree(file);
    return found;
}

texture_t* pixels(Look& look)
{
    if (look.storage.empty())
    {
        if (look.failed || !readLook(look))
        {
            if (!look.failed)
            {
                Con_DPrintf("ladders: %s not found in %s (the ladders drawn as tubes)\n", look.source, lookSource);
            }
            look.failed = true;
            return nullptr;
        }
    }
    return reinterpret_cast<texture_t*>(look.storage.data());
}
} // namespace
const char* textureName(bool metal)
{
    return lookOf(metal).name;
}
const char* sourceName(bool metal)
{
    return lookOf(metal).source;
}
const char* textureKey(bool metal)
{
    return lookOf(metal).glName;
}
bool texturedLook(bool metal)
{
    return pixels(lookOf(metal)) != nullptr;
}
void forgetLookFailures()
{
    for (Look& look : looks.of)
    {
        look.failed = false;
    }
}

texture_t* material(const char* name, const char** key)
{
    for (Look& look : looks.of)
    {
        if (!q_strcasecmp(name, look.name))
        {
            if (key)
                *key = look.glName;
            return pixels(look);
        }
    }
    return nullptr;
}
} // namespace qvr::ladders
