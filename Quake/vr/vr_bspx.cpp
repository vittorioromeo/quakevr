// Shared by the map lighting tools and the simulation's ledge builder.
#include "vr_bspx.hpp"
#include "vr_alloccount.h"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Base/Memcpy.hpp"
namespace qvr::bspx
{
[[nodiscard]] za::Vector<BspxLump> bspxLumps(const Bsp& b)
{
    za::Vector<BspxLump> out;
    if (b.size < 124)
        return out;
    za::SizeT end = 0;
    for (int i = 0; i < 15; i++)
    {
        end = za::max(end, static_cast<za::SizeT>(b.lumpOffset(i)) + static_cast<za::SizeT>(b.lumpLength(i)));
    }
    end = (end + 3) & ~static_cast<za::SizeT>(3);
    if (end + 8 > b.size || ZA_MEMCMP(b.data + end, "BSPX", 4) != 0)
    {
        return out;
    }
    const int count = b.i32(end + 4);
    for (int i = 0; i < count; i++)
    {
        const za::SizeT at = end + 8 + static_cast<za::SizeT>(i) * 32;
        if (at + 32 > b.size)
        {
            break;
        }
        BspxLump l;
        ZA_MEMCPY(l.name, b.data + at, 24);
        l.offset = b.i32(at + 24);
        l.length = b.i32(at + 28);
        if (l.offset < 0 || l.length < 0 || static_cast<za::SizeT>(l.offset) + static_cast<za::SizeT>(l.length) > b.size)
        {
            continue;
        }
        out.pushBack(l);
    }
    return out;
}

za::Vector<unsigned char> mapBspxLump(const char* path, const char* name)
{
    za::Vector<unsigned char> out;
    byte*                     bytes = COM_LoadMallocFile(path, nullptr);
    if (!bytes)
    {
        return out;
    }
    Bsp b;
    b.data = bytes;
    b.size = static_cast<za::SizeT>(com_filesize);
    for (const BspxLump& l : bspxLumps(b))
    {
        if (!q_strncasecmp(l.name, name, sizeof(l.name)))
        {
            out.resize(static_cast<za::SizeT>(l.length));
            ZA_MEMCPY(out.data(), b.data + l.offset, out.size());
            break;
        }
    }
    VR_HeapFree(bytes);
    return out;
}
} // namespace qvr::bspx
