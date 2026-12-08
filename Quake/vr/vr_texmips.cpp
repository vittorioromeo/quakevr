#include "q_types.h"
#include "cvar_type.h"

// vr_texmips.cpp -- a texture's CPU mip levels made on the job pool (ROUND26 "skinmips"; vr_tex_mips_jobs).
//
// gl_texmgr.c's TexMgr_Upload32 makes a 2D texture's mip chain on the CPU, each level from the last, and uploads each
// as it is made (the skins: e1m1's md5 body's 33 1024^2 textures spent 15 ms there, the 320 .mdl skins their share of
// "their skins"). vr/iw/gl_texmgr_mipjobs.c makes each level out of place by bands of its rows, the bands on the job
// pool (this file), with the same arithmetic as the in-place reference (TexMgr_MipMapH, then TexMgr_MipMapW, and the
// odd sizes' TexMgr_MipMapOdd: the same functions per row), so the same bytes whatever the threads; the uploads stay on
// the main thread, in the same order.

#include "q_defs.h"
#include "common.h"
#include "cmd.h"
#include "console.h"
#include "cvars/vr_cvars_misc_t.hpp"
#include "vr_api_render.h"
#include "vr_jobs.hpp"
#include "vr_mem.hpp"

#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Container/Vector.hpp"

namespace qvr
{
namespace
{

// The chain's buffers (TexMgr_Upload32: the main thread): VR_TexMipsBuffer's.
struct TexMipsScratch
{
    za::Vector<za::U8> odd;  // the odd levels (the even ones go back into the texture's own buffer)
    za::Vector<za::U8> rows; // each band's row: its levels' rows halved down first, then across
    auto               members()
    {
        return mem::list(odd, rows);
    }
};
mem::Scratch<TexMipsScratch> texMipsScratch{"texture mips"}; // seat-shared: the texture manager's (one GL context)

jobs::Site bandsSite{"texture mip bands"}; // seat-shared: the bands' job site (vr_jobs_sites)

} // namespace
} // namespace qvr

extern "C" int VR_TexMipsMode(void)
{
    return qvr::vr_tex_mips_jobs.value != 0.f ? 1 : 0;
}

extern "C" unsigned char* VR_TexMipsBuffer(int which, size_t bytes)
{
    za::Vector<za::U8>& v = which == 0 ? qvr::texMipsScratch.odd : qvr::texMipsScratch.rows;
    if (v.size() < bytes) // (grown only: its contents are overwritten before they are read)
    {
        v.resize(bytes);
    }
    return v.data();
}

extern "C" void VR_TexMipsBands(int bands, void (*band)(void* ctx, int band), void* ctx)
{
    if (bands <= 1)
    {
        band(ctx, 0);
        return;
    }
    qvr::jobs::parallelFor(qvr::bandsSite,
                           static_cast<za::SizeT>(bands),
                           1,
                           [&](const za::SizeT b0, const za::SizeT b1)
    {
        for (za::SizeT b = b0; b < b1; ++b)
        {
            band(ctx, static_cast<int>(b));
        }
    });
}
