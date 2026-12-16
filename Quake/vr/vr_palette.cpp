#include "q_types.h"
#include "common.h"
#include "sys.h"
#include "vr_palette.h"
#include "vr_process.hpp"
#include <stdio.h>

namespace qvr
{
namespace
{
struct BasePalette
{
    byte rgb[256 * 3]{};
};
mem::Process<BasePalette> basePalette;
} // namespace
} // namespace qvr

extern "C" void VR_LoadBasePalette()
{
    FILE* f = nullptr;
    COM_FOpenFile("gfx/palette.lmp", &f, nullptr);
    if (!f)
        Sys_Error("Couldn't load gfx/palette.lmp");
    auto&      rgb = qvr::basePalette.rgb;
    const bool ok  = fread(rgb, sizeof(rgb), 1, f) == 1;
    fclose(f);
    if (!ok)
        Sys_Error("Failed reading gfx/palette.lmp");
}

extern "C" const unsigned char* VR_BasePalette()
{
    return qvr::basePalette.rgb;
}
