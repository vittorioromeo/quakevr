#pragma once
#include "vr_bytes.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Base/Memcmp.hpp"
namespace qvr::bspx
{
struct Bsp : bytes::View
{
    [[nodiscard]] double f32(za::SizeT at) const
    {
        return static_cast<double>(View::f32(at));
    }
    [[nodiscard]] int lumpOffset(int index) const
    {
        return i32(4 + static_cast<za::SizeT>(index) * 8);
    }
    [[nodiscard]] int lumpLength(int index) const
    {
        return i32(8 + static_cast<za::SizeT>(index) * 8);
    }
    // A Quake .bsp whose 15 lumps all lie in the file.
    [[nodiscard]] bool valid() const
    {
        if (size < 124 || !(i32(0) == 29 || !ZA_MEMCMP(data, "BSP2", 4) || !ZA_MEMCMP(data, "2PSB", 4)))
        {
            return false;
        }
        for (int i = 0; i < 15; i++)
        {
            const int o = lumpOffset(i), l = lumpLength(i);
            if (o < 0 || l < 0 || static_cast<za::SizeT>(o) + static_cast<za::SizeT>(l) > size)
            {
                return false;
            }
        }
        return true;
    }
    [[nodiscard]] bool bsp29() const
    {
        return i32(0) == 29;
    }
};

// The .bsp's BSPX lumps (vis_maps.bspx_lumps): engines look for them right after the last of the 15 lumps.
struct BspxLump
{
    char name[24]{};
    int  offset{0};
    int  length{0};
};

[[nodiscard]] za::Vector<BspxLump> bspxLumps(const Bsp& b);
// The BSPX lump `name` of the map file `path` (as the game finds it): its bytes, none if there's no file or no such lump.
[[nodiscard]] za::Vector<unsigned char> mapBspxLump(const char* path, const char* name);

} // namespace qvr::bspx
