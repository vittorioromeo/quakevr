// AD release and search path checks are shared by all hosts.
#include "vr_ad.hpp"
#include "vr_process.hpp"
#include "vr_strings.hpp"
#include "vr_sha256.hpp"
#include "common.h"
#include "console.h"
#include "cvar.h"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/Memcmp.hpp"
#include "Zancle/Base/Memcpy.hpp"
#include "Zancle/Base/Strchr.hpp"
#include "Zancle/Container/Vector.hpp"
#include <stdio.h>
namespace qvr::ad
{
namespace
{
struct Shadowed
{
    const char* name;
    int         owner; // 0 id1, 1 hipnotic, 2 rogue
};

#define VR_AD_SHADOWED(name, owner) {name, owner},
constexpr Shadowed shadowedFiles[] = {
#include "vr_ad_data.inc"
};
#undef VR_AD_SHADOWED

struct VersionNotice
{
    bool warned{};
};
mem::Process<VersionNotice> versionNotice;
} // namespace
int versionStatus(const char* folder)
{
    char path[MAX_OSPATH];
    q_snprintf(path, sizeof(path), "%s/pak2.pak", folder);
    int         status = 3;
    const char* why    = "it has no pak2.pak (patch 1): AD 1.80 or older";
    if (FILE* f = fopen(path, "rb"))
    {
        why = "its pak2.pak is not patch 1's";
        struct
        {
            char    id[4];
            za::I32 offset;
            za::I32 length;
        } header{};
        fseek(f, 0, SEEK_END);
        const long size = ftell(f);
        rewind(f);
        if (size == VR_AD_PAK2_SIZE && fread(&header, 1, sizeof(header), f) == sizeof(header) &&
            !ZA_MEMCMP(header.id, "PACK", 4))
        {
            const int offset = LittleLong(header.offset), length = LittleLong(header.length);
            if (offset >= 12 && length > 0 && length < (1 << 20) && offset <= size - length)
            {
                za::Vector<unsigned char> bytes;
                bytes.resize(static_cast<za::SizeT>(length) + sizeof(header));
                ZA_MEMCPY(bytes.data(), &header, sizeof(header));
                if (!fseek(f, offset, SEEK_SET) && fread(bytes.data() + sizeof(header), 1, length, f) == za::SizeT(length) &&
                    qvr::sha256::matches(qvr::sha256::of(bytes.data(), bytes.size()), VR_AD_PAK2_DIRSHA))
                {
                    status = 1;
                }
            }
        }
        fclose(f);
    }
    if (status != 1 && !versionNotice.warned)
    {
        versionNotice.warned = true;
        Con_Printf(
            "VR: Arcane Dimensions in %s is not the latest release (%s). Quake VR plays only AD 1.80 patch 1 "
            "(\"1.81\", ad_v1_80p1final.zip): install it over this one.\n",
            folder,
            why);
    }
    return status;
}

bool skipInFolder(const char* filename)
{
    if (!q_strcasecmp(filename, "quake.rc") || !q_strcasecmp(filename, "progs.dat") ||
        !q_strcasecmp(filename, "csprogs.dat"))
    {
        return true;
    }
    int lo = 0, hi = int(countof(shadowedFiles)) - 1;
    while (lo <= hi)
    {
        const int mid = (lo + hi) / 2;
        const int c   = q_strcasecmp(filename, shadowedFiles[mid].name);
        if (c == 0)
        {
            const int owner = shadowedFiles[mid].owner;
            return owner == 0 ||
                   Cvar_VariableValue(owner == 1 ? "vr_hipnotic_status" : "vr_rogue_status") == 1.f; // (1: valid)
        }
        if (c < 0)
        {
            hi = mid - 1;
        }
        else
        {
            lo = mid + 1;
        }
    }
    return false;
}

bool skipOutside(const char* filename)
{
    if (skipInFolder(filename))
    {
        return true;
    }
    // Its models, sprites and sounds, its HUD icons, its brush models (maps/<folder>/...); never its maps, skies,
    // textures, effect files or menu art, which could change another campaign's look.
    if (qvr::strings::startsWith(filename, "progs/") || qvr::strings::startsWith(filename, "sound/") ||
        qvr::strings::startsWith(filename, "gfx/ad"))
    {
        return false;
    }
    return !(qvr::strings::startsWith(filename, "maps/") && ZA_STRCHR(filename + 5, '/'));
}

} // namespace qvr::ad
