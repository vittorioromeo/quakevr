// Shared first-pose reader. The client also supplies generated models as bytes.
#include "vr_mdl_rest.hpp"
#include "q_types.h"
#include "common.h"
#include "modelgen.h"
#include "vr_alloccount.h"
#include "Zancle/Base/Memcpy.hpp"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Math/Clamp.hpp"

namespace qvr::mdl
{
bool decodeRest(const unsigned char* data, int size, za::Vector<glm::vec3>& rest, za::Vector<Triangle>* tris)
{
    rest.clear();
    if (tris)
        tris->clear();
    const auto readInt = [&](int offset)
    {
        int v;
        ZA_MEMCPY(&v, data + offset, sizeof(v));
        return LittleLong(v);
    };
    const auto readFloat = [&](int offset)
    {
        float v;
        ZA_MEMCPY(&v, data + offset, sizeof(v));
        return LittleFloat(v);
    };

    // mdl_t: ident, version, scale[3], scale_origin[3], boundingradius, eyeposition[3],
    // numskins, skinwidth, skinheight, numverts, numtris, numframes, synctype, flags, size.
    constexpr int headerSize = 84;
    if (size < headerSize || readInt(0) != IDPOLYHEADER)
    {
        return false;
    }

    const glm::vec3 scale{readFloat(8), readFloat(12), readFloat(16)};
    const glm::vec3 origin{readFloat(20), readFloat(24), readFloat(28)};
    const int       numskins   = readInt(48);
    const int       skinwidth  = readInt(52);
    const int       skinheight = readInt(56);
    const int       numverts   = readInt(60);
    const int       numtris    = readInt(64);
    const int       numframes  = readInt(68);
    if (numskins < 0 || skinwidth < 0 || skinheight < 0 || numverts <= 0 || numtris <= 0 || numframes <= 0)
        return false;
    const auto pixels = static_cast<za::I64>(skinwidth) * skinheight;
    if (pixels > size)
        return false;
    // Keep the offset in range even for a truncated group or oversized counts.
    int        ofs  = headerSize;
    const auto skip = [&](za::I64 bytes)
    {
        if (bytes < 0 || bytes > size - ofs)
            return false;
        ofs += static_cast<int>(bytes);
        return true;
    };
    for (int i = 0; i < numskins; ++i)
    {
        if (!skip(4))
            return false;
        if (readInt(ofs - 4) == 0)
        {
            if (!skip(pixels))
                return false;
        }
        else
        {
            if (!skip(4))
                return false;
            const int count = readInt(ofs - 4);
            if (count <= 0 || !skip(count * (4 + pixels)))
                return false;
        }
    }
    if (!skip(12LL * numverts))
        return false;
    const int triangles = ofs;
    if (!skip(16LL * numtris) || !skip(4))
        return false;
    if (readInt(ofs - 4) != 0)
    {
        if (!skip(12))
            return false;
        const int count = readInt(ofs - 12);
        if (count <= 0 || !skip(4LL * count))
            return false;
    }
    if (!skip(24) || numverts > (size - ofs) / 4)
        return false;
    if (tris)
    {
        tris->resize(numtris);
        for (int i = 0; i < numtris; ++i)
            for (int k = 0; k < 3; ++k)
                (*tris)[i].vert[k] = za::clamp(readInt(triangles + i * 16 + 4 + k * 4), 0, numverts - 1);
    }
    rest.resize(numverts);
    for (int v = 0; v < numverts; ++v)
    {
        const auto* t = data + ofs + v * 4;
        rest[v]       = glm::vec3{t[0], t[1], t[2]} * scale + origin;
    }
    return true;
}

bool loadRest(const char* name, za::Vector<glm::vec3>& rest, za::Vector<Triangle>* tris)
{
    byte* data = COM_LoadMallocFile(name, nullptr);
    if (!data)
        return false;
    const bool ok = decodeRest(data, com_filesize, rest, tris);
    VR_HeapFree(data);
    return ok;
}
} // namespace qvr::mdl
