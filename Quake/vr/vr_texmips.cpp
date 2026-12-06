#include "q_types.h"
#include "cvar_type.h"

// vr_texmips.cpp -- a texture's CPU mip levels made on the job pool (ROUND26 "skinmips"; vr_tex_mips_jobs).
//
// gl_texmgr.c's TexMgr_Upload32 makes a 2D texture's mip chain on the CPU, each level from the last, and uploads each
// as it is made (the skins: e1m1's md5 body's 33 1024^2 textures spent 15 ms there, the 320 .mdl skins their share of
// "their skins"). vr/iw/gl_texmgr_mipjobs.c makes each level out of place by bands of its rows, the bands on the job
// pool (this file), with the same arithmetic as the in-place reference (TexMgr_MipMapH, then TexMgr_MipMapW, and the
// odd sizes' TexMgr_MipMapOdd: the same functions per row), so the same bytes whatever the threads; the uploads stay on
// the main thread, in the same order. vr_tex_mips_jobs 2 also makes each level the old way and compares
// (vr_tex_mips_info counts; a difference is a warning).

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
    za::Vector<za::U8> odd;   // the odd levels (the even ones go back into the texture's own buffer)
    za::Vector<za::U8> rows;  // each band's row: its levels' rows halved down first, then across
    za::Vector<za::U8> check; // vr_tex_mips_jobs 2: the reference chain, made in place
    auto               members()
    {
        return mem::list(odd, rows, check);
    }
};
mem::Scratch<TexMipsScratch> texMipsScratch{"texture mips"}; // seat-shared: the texture manager's (one GL context)

jobs::Site bandsSite{"texture mip bands"}; // seat-shared: the bands' job site (vr_jobs_sites)

// This session's counts (the main thread): vr_tex_mips_info.
struct TexMipsCounts
{
    long long textures{0}, levels{0}, bands{0}; // made the new way
    long long same{0}, differed{0};             // vr_tex_mips_jobs 2: levels compared
    bool      hashing{false};                   // `vr_tex_mips_info hash`: every uploaded mip level hashed (either way)
    long long hashed{0};                        // ... levels
    za::U64   hashSum{0};                       // ... their hashes' sum (order-free)
};
TexMipsCounts texMipsCounts; // seat-shared: the session's texture uploads

void info_f()
{
    TexMipsCounts& c = texMipsCounts;
    if (Cmd_Argc() > 1 && !q_strcasecmp(Cmd_Argv(1), "hash"))
    {
        c.hashing = true;
        c.hashed  = 0;
        c.hashSum = 0;
        Con_Printf("vr_tex_mips_info: every mip level uploaded from now on hashed\n");
        return;
    }
    Con_Printf(
        "vr_tex_mips_info (vr_tex_mips_jobs %d): %lld textures' mips made by bands (%lld levels, %lld bands); "
        "checked %lld same %lld differed\n",
        static_cast<int>(vr_tex_mips_jobs.value),
        c.textures,
        c.levels,
        c.bands,
        c.same,
        c.differed);
    if (c.hashing)
    {
        Con_Printf("vr_tex_mips_info: %lld mip levels hashed, sum %016llx\n",
                   c.hashed,
                   static_cast<unsigned long long>(c.hashSum));
    }
}

} // namespace
} // namespace qvr

extern "C" int VR_TexMipsMode(void)
{
    return static_cast<int>(qvr::vr_tex_mips_jobs.value);
}

extern "C" int VR_TexUploadMode(void)
{
    return static_cast<int>(qvr::vr_tex_upload.value);
}

extern "C" unsigned char* VR_TexMipsBuffer(int which, size_t bytes)
{
    za::Vector<za::U8>& v = which == 0   ? qvr::texMipsScratch.odd
                            : which == 1 ? qvr::texMipsScratch.rows
                                         : qvr::texMipsScratch.check;
    if (v.size() < bytes) // (grown only: its contents are overwritten before they are read)
    {
        v.resize(bytes);
    }
    return v.data();
}

extern "C" void VR_TexMipsBands(int bands, void (*band)(void* ctx, int band), void* ctx)
{
    qvr::texMipsCounts.levels++;
    qvr::texMipsCounts.bands += bands;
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

extern "C" void VR_TexMipsNoteMade(void)
{
    qvr::texMipsCounts.textures++;
}

extern "C" void VR_TexMipsNoteChecked(const char* name, int level, int same)
{
    qvr::TexMipsCounts& c = qvr::texMipsCounts;
    (same ? c.same : c.differed)++;
    if (!same)
    {
        Con_Warning("texture mips check: %s level %d differs from the reference (%lld of %lld so far)\n",
                    name ? name : "",
                    level,
                    c.differed,
                    c.same + c.differed);
    }
}

extern "C" void VR_TexMipsHashLevel(int level, int width, int height, const unsigned char* texels)
{
    qvr::TexMipsCounts& c = qvr::texMipsCounts;
    if (!c.hashing)
    {
        return;
    }
    za::U64     h       = 14695981039346656037ull; // FNV-1a 64 over the level's size, then its bytes
    const int   head[3] = {level, width, height};
    const auto* p       = reinterpret_cast<const unsigned char*>(head);
    for (size_t i = 0; i < sizeof(head); ++i)
    {
        h = (h ^ p[i]) * 1099511628211ull;
    }
    const size_t bytes = static_cast<size_t>(width) * static_cast<size_t>(height) * 4u;
    for (size_t i = 0; i < bytes; ++i)
    {
        h = (h ^ texels[i]) * 1099511628211ull;
    }
    c.hashed++;
    c.hashSum += h;
}

extern "C" void VR_TexMipsInfo_f(void)
{
    qvr::info_f();
}
