#include "vr_derived_models.hpp"
#include "q_limits.h"
#include "q_defs.h"
#include "common.h"
#include "console.h"
#include "modelgen.h"
#include "vr_palette.h"
#include "vr_alloccount.h"
#include "vr_model_file.h"
#include "vr_api_proto.h"
#include "vr_local_sink.hpp"
#include "vr_geomoddoors_frac.hpp"
#include "vr_agarmor_plate.hpp"
#include "vr_adguns.hpp"
#include "vr_admelee.hpp"
#include "vr_adweapons.hpp"
#include "vr_modelmetadata.hpp"

#include "Zancle/Base/Memcpy.hpp"
#include "Zancle/Base/Memcmp.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/MinMax.hpp"

#include <glm/vec3.hpp>

extern "C" byte* VR_AdArmedModelFile(const char* name, unsigned int* path_id); // (vr_monstermods.cpp)

namespace qvr::derivedModels
{
namespace
{
struct Hooks
{
    byte* (*rubbleDerivedFile)(const char* name, unsigned int* path_id) = nullptr;
    bool (*paletteOf)(const texture_s* tex, za::U8* out)                = nullptr;
    byte* (*limbDerivedFile)(const char* name, unsigned int* path_id)   = nullptr;
    bool (*limbPieceOf)(const char* name, limbmodel::Piece& out)        = nullptr;
};
seat::LocalSink<Hooks> hooks;

constexpr const char* stickModelName = "progs/vrtorch.mdl";
constexpr const char* wallModelName  = "progs/flame.mdl";
constexpr const char* fireModelName  = "progs/vrtorch_fire.mdl";
constexpr int         ownS0 = 129, ownT0 = 2, ownS1 = 149, ownT1 = 30;
constexpr int         charredTo = 72;
constexpr int         wallVerts = 134, wallTris = 132;

bool defaultDoorPalette(const texture_s* tex, za::U8* out)
{
    if (const Hooks* h = hooks.get(); h && h->paletteOf)
    {
        return h->paletteOf(tex, out);
    }
    return false;
}

// A palette index this much darker (0..1), charred (a little browner than grey), of the ordinary colours (not the
// fullbright ones).
[[nodiscard]] byte charred(byte c, float k)
{
    const unsigned char* pal = VR_BasePalette();
    const auto           rgb = [pal](int i)
    {
        const unsigned char* p = pal + (i & 255) * 3;
        return glm::vec3{static_cast<float>(p[0]), static_cast<float>(p[1]), static_cast<float>(p[2])};
    };
    const glm::vec3 want  = rgb(c) * k * glm::vec3{0.9f, 0.8f, 0.7f};
    int             best  = 0;
    float           bestD = 1e9f;
    for (int i = 0; i < 224; i++)
    {
        const glm::vec3 e  = rgb(i) - want;
        const float     dr = e.x, dg = e.y, db = e.z;
        const float     d = dr * dr + dg * dg + db * db;
        if (d < bestD)
        {
            bestD = d;
            best  = i;
        }
    }
    return static_cast<byte>(best);
}

// Our stick with the wall torch's skin: its skins' pixels from the game's progs/flame.mdl (the same layout), our corner
// kept; the burnt-out skin's head charred. The stick as shipped (its own paint) if that torch isn't the one it was laid
// out for.
[[nodiscard]] byte* stickWithWallSkin(unsigned int* path_id)
{
    byte* own = COM_LoadMallocFile(stickModelName, path_id);
    if (!own)
    {
        return nullptr;
    }
    const za::SizeT ownSize = static_cast<za::SizeT>(com_filesize);
    unsigned int    idPath  = 0;
    byte*           id      = COM_LoadMallocFile(wallModelName, &idPath);
    const za::SizeT idSize  = id ? static_cast<za::SizeT>(com_filesize) : 0;
    const auto      rd      = [](const byte* b, za::SizeT at) -> int
    {
        int v;
        ZA_MEMCPY(&v, b + at, 4);
        return LittleLong(v);
    };
    constexpr za::SizeT headerSize = 84;
    const auto          keep       = [&](const char* why) -> byte*
    {
        Con_DPrintf("wall torch: %s as shipped (%s)\n", stickModelName, why);
        VR_HeapFree(id);
        return own;
    };
    if (!id || idSize < headerSize + 4 || ownSize < headerSize || rd(id, 0) != IDPOLYHEADER || rd(own, 0) != IDPOLYHEADER)
    {
        return keep("no wall torch to take its skin from");
    }
    const int       w = rd(own, 52), h = rd(own, 56), skins = rd(own, 48);
    const za::SizeT bytes = static_cast<za::SizeT>(w) * static_cast<za::SizeT>(h);
    if (rd(id, 52) != w || rd(id, 56) != h || rd(id, 60) != wallVerts || rd(id, 64) != wallTris || rd(id, 48) < 1 ||
        rd(id, 84) != 0 || idSize < headerSize + 4 + bytes ||
        ownSize < headerSize + static_cast<za::SizeT>(skins) * (4 + bytes))
    {
        return keep("another wall torch model, its skin laid out otherwise");
    }
    const byte* idSkin = id + headerSize + 4;
    for (int k = 0; k < skins; k++)
    {
        const za::SizeT at = headerSize + static_cast<za::SizeT>(k) * (4 + bytes);
        if (rd(own, at) != 0)
        {
            return keep("a skin group");
        }
        byte* skin = own + at + 4;
        for (int t = 0; t < h; t++)
        {
            for (int s = 0; s < w; s++)
            {
                if (s >= ownS0 && s < ownS1 && t >= ownT0 && t < ownT1)
                {
                    continue;
                }
                byte c = idSkin[t * w + s];
                if (k == 1 && t < charredTo)
                {
                    // Burnt out: the head charred, darkest at its top.
                    c = charred(c, 0.22f + 0.33f * static_cast<float>(t) / static_cast<float>(charredTo));
                }
                skin[t * w + s] = c;
            }
        }
    }
    VR_HeapFree(id);
    Con_DPrintf("wall torch: %s: the wall torch's skin copied in (%d x %d)\n", stickModelName, w, h);
    return own;
}

[[nodiscard]] byte* buildWallTorchFire(unsigned int* path_id)
{
    byte* src = COM_LoadMallocFile(wallModelName, path_id);
    if (!src)
    {
        return nullptr;
    }
    const za::SizeT size = static_cast<za::SizeT>(com_filesize);
    const auto      rd   = [&](za::SizeT at) -> int
    {
        int v;
        ZA_MEMCPY(&v, src + at, 4);
        return LittleLong(v);
    };
    constexpr za::SizeT headerSize = 84;
    const auto          fail       = [&](const char* why) -> byte*
    {
        Con_DPrintf("wall torch: %s: %s\n", wallModelName, why);
        VR_HeapFree(src);
        return nullptr;
    };
    if (size < headerSize || rd(0) != IDPOLYHEADER)
    {
        return fail("not an alias model");
    }
    const int numSkins = rd(48), skinW = rd(52), skinH = rd(56), numVerts = rd(60), numTris = rd(64), numFrames = rd(68);
    if (numSkins < 0 || skinW <= 0 || skinH <= 0 || numVerts <= 0 || numTris <= 0 || numFrames <= 0)
    {
        return fail("bad header");
    }
    za::SizeT       at        = headerSize;
    const za::SizeT skinBytes = static_cast<za::SizeT>(skinW) * static_cast<za::SizeT>(skinH);
    for (int s = 0; s < numSkins; s++)
    {
        if (at + 4 > size)
        {
            return fail("short");
        }
        if (rd(at) == 0)
        {
            at += 4 + skinBytes;
        }
        else
        {
            const int n = at + 8 <= size ? rd(at + 4) : 0;
            at += 8 + static_cast<za::SizeT>(za::max(n, 0)) * (4 + skinBytes);
        }
    }
    const za::SizeT trisAt   = at + static_cast<za::SizeT>(numVerts) * 12;
    const za::SizeT framesAt = trisAt + static_cast<za::SizeT>(numTris) * 16;
    if (framesAt + 4 > size)
    {
        return fail("short");
    }
    const za::SizeT         vertsBytes = static_cast<za::SizeT>(numVerts) * 4;
    za::Vector<const byte*> poses;
    za::SizeT               f = framesAt;
    for (int k = 0; k < numFrames && poses.size() < 2; k++)
    {
        if (f + 4 > size)
        {
            break;
        }
        if (rd(f) == 0)
        {
            poses.pushBack(src + f + 4 + 24);
            f += 4 + 24 + vertsBytes;
        }
        else
        {
            const int       n     = f + 8 <= size ? rd(f + 4) : 0;
            const za::SizeT first = f + 4 + 12 + static_cast<za::SizeT>(n) * 4;
            for (int j = 0; j < n; j++)
            {
                poses.pushBack(src + first + static_cast<za::SizeT>(j) * (24 + vertsBytes) + 24);
            }
            f = first + static_cast<za::SizeT>(n) * (24 + vertsBytes);
        }
    }
    if (poses.size() < 2 || poses.back() + vertsBytes > src + size)
    {
        return fail("no animation to tell its flame by");
    }
    za::Vector<bool> moving(static_cast<za::SizeT>(numVerts), false);
    for (za::SizeT p = 1; p < poses.size(); p++)
    {
        for (int v = 0; v < numVerts; v++)
        {
            moving[static_cast<za::SizeT>(v)] = moving[static_cast<za::SizeT>(v)] ||
                                                ZA_MEMCMP(poses[0] + v * 4, poses[p] + v * 4, 3) != 0;
        }
    }
    za::Vector<byte> tris;
    int              kept = 0;
    for (int t = 0; t < numTris; t++)
    {
        const za::SizeT o   = trisAt + static_cast<za::SizeT>(t) * 16;
        bool            all = true;
        for (int c = 0; c < 3; c++)
        {
            const int v = rd(o + 4 + static_cast<za::SizeT>(c) * 4);
            all         = all && v >= 0 && v < numVerts && moving[static_cast<za::SizeT>(v)];
        }
        if (all)
        {
            tris.emplaceBackRange(src + o, 16);
            kept++;
        }
    }
    if (kept == 0)
    {
        return fail("no triangle of its flame");
    }
    const za::SizeT outSize = size - static_cast<za::SizeT>(numTris - kept) * 16;
    byte*           out     = static_cast<byte*>(VR_HeapMalloc(outSize + 1));
    ZA_MEMCPY(out, src, trisAt);
    const int keptLe = LittleLong(kept);
    ZA_MEMCPY(out + 64, &keptLe, 4);
    ZA_MEMCPY(out + trisAt, tris.data(), tris.size());
    ZA_MEMCPY(out + trisAt + tris.size(), src + framesAt, size - framesAt);
    out[outSize] = 0;
    VR_HeapFree(src);
    Con_DPrintf("wall torch: %s: %d of %d triangles (its flame)\n", fireModelName, kept, numTris);
    return out;
}
} // namespace

void attachClient(const ClientHooks& in)
{
    Hooks next             = hooks.get() ? *hooks.get() : Hooks{};
    next.rubbleDerivedFile = in.rubbleDerivedFile;
    next.paletteOf         = in.paletteOf;
    hooks.attach(next);
}

void attachServer(const ServerHooks& in)
{
    Hooks next           = hooks.get() ? *hooks.get() : Hooks{};
    next.limbDerivedFile = in.limbDerivedFile;
    next.limbPieceOf     = in.limbPieceOf;
    hooks.attach(next);
}

bool limbPiece(const char* name, limbmodel::Piece& out)
{
    const Hooks* h = hooks.get();
    return h && h->limbPieceOf && h->limbPieceOf(name, out);
}
} // namespace qvr::derivedModels

extern "C" byte* VR_LoadModelFile(const char* name, unsigned int* path_id)
{
    if (byte* made = VR_DerivedModelFile(name, path_id))
    {
        return made;
    }
    char relit[MAX_QPATH * 2];
    return COM_LoadMallocFile(VR_ModelFile(name, relit), path_id);
}

extern "C" byte* VR_DerivedModelFile(const char* name, unsigned int* path_id)
{
    if (const auto* h = qvr::derivedModels::hooks.get(); h && h->rubbleDerivedFile)
    {
        if (byte* chunk = h->rubbleDerivedFile(name, path_id))
        {
            return chunk;
        }
    }
    if (byte* bit = qvr::geomoddoors::frac::derivedFile(name, path_id, qvr::derivedModels::defaultDoorPalette))
    {
        return bit;
    }
    if (byte* plate = qvr::agarmor::derivedFile(name, path_id))
    {
        return plate;
    }
    if (const auto* h = qvr::derivedModels::hooks.get(); h && h->limbDerivedFile)
    {
        if (byte* limb = h->limbDerivedFile(name, path_id))
        {
            return limb;
        }
    }
    if (byte* gun = qvr::adguns::derivedFile(name, path_id))
    {
        return gun;
    }
    if (byte* melee = qvr::admelee::derivedFile(name, path_id))
    {
        return melee;
    }
    if (byte* body = VR_AdArmedModelFile(name, path_id))
    {
        return body;
    }
    if (byte* weapon = qvr::adweapons::derivedFile(name, path_id))
    {
        return weapon;
    }
    const auto id = qvr::modelmeta::identifyPath(name);
    if (id == qvr::modelmeta::Id::Vrtorch)
    {
        return qvr::derivedModels::stickWithWallSkin(path_id);
    }
    if (id == qvr::modelmeta::Id::VrtorchFire)
    {
        return qvr::derivedModels::buildWallTorchFire(path_id);
    }
    return nullptr;
}
