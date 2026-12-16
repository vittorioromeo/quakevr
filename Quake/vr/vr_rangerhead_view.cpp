// Local texture uploads, live view updates and renderer diagnostics for the shared head mesh.
#include "vr_rangerhead.hpp"
#include "vr_rangerhead_internal.hpp"
#include "q_defs.h"
#include "common.h"
#include "zone.h"
#include "cvar.h"
#include "cmd.h"
#include "console.h"
#include "gl_model.h"
#include "gl_texmgr.h"
#include "glquake.h"
#include "image.h"
#include "vr_engine_render.hpp"
#include "vr_api_render.h"
#include "vr_testkit.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Math/Clamp.hpp"

using namespace qvr;
using namespace qvr::rangerhead::detail;

namespace
{
constexpr const char* headTexName = "progs/vrrangerhead_00_00"; // his skin, the mesh's texture (VR_RangerHeadSkins)

} // namespace

extern "C" void VR_RangerHeadImage(const char* name, unsigned char* data, int width, int height, int format)
{
    if (format == SRC_RGBA)
        qvr::rangerhead::detail::paint(name, data, width, height, d_8to24table);
}

namespace
{

// The palette's index of an RGB texel among the skin's row (112 .. skinLast), else -1.
[[nodiscard]] int skinRowIndex(const unsigned char* px)
{
    for (int i = 112; i <= skinLast; i++)
    {
        const unsigned c = d_8to24table[i];
        if (px[0] == (c & 255u) && px[1] == ((c >> 8) & 255u) && px[2] == ((c >> 16) & 255u))
        {
            return i;
        }
    }
    return -1;
}

} // namespace

// vr_body_skin_mask_check [skin]: what the skin colour (vr_skin_tone) tints on the body's skin (progs/vrbody_NN_00 and
// its _skinmask, as loaded: his head painted on): the neck's band (make_skin_masks.py; modellight, his note 2026-12-01:
// "Skin color customization does not seem to affect the player's neck") and, of his head, the texels amid his helmet's
// metal (under a quarter of the 7 x 7 round them his skin's light colours: none tinted) and his face's (some tinted).
// SKINMASK lines, then "skinmask_test: N passed, M failed".
void qvr::rangerhead::skinMaskCheck_f()
{
    auto&          ranger = qvr::rangerhead::detail::loaded();
    const int      skin   = Cmd_Argc() > 1 ? za::clamp(Q_atoi(Cmd_Argv(1)), 0, 15) : 0;
    char           name[MAX_QPATH];
    testkit::Tally tally;
    const auto     verdict = [&](bool ok, const char* what)
    {
        Con_Printf("SKINMASK %s %s\n", ok ? "PASS" : "FAIL", what);
        tally.check(ok);
    };
    const int      mark = Hunk_LowMark();
    int            w    = 0;
    int            h    = 0;
    int            mw   = 0;
    int            mh   = 0;
    enum srcformat fmt  = SRC_RGBA;
    enum srcformat mfmt = SRC_RGBA;
    q_snprintf(name, sizeof(name), "progs/vrbody_%02d_00", skin);
    const byte* tex = Image_LoadImage(name, &w, &h, &fmt);
    q_snprintf(name, sizeof(name), "progs/vrbody_%02d_00_skinmask", skin);
    const byte* mask = Image_LoadImage(name, &mw, &mh, &mfmt);
    if (!tex || !mask || fmt != SRC_RGBA || mfmt != SRC_RGBA || w != mw || h != mh)
    {
        verdict(false, "the body's skin and its mask loaded, the same size");
        Hunk_FreeToLowMark(mark);
        tally.verdict("skinmask_test");
        return;
    }
    const auto at = [&](const byte* img, int x, int y)
    { return img + (static_cast<za::SizeT>(y) * static_cast<za::SizeT>(w) + static_cast<za::SizeT>(x)) * 4; };
    // The neck: the head block's band below his head (v 0.424 .. 0.441), a texel in from its edges.
    int neck       = 0;
    int neckTinted = 0;
    for (int y = static_cast<int>(0.426f * static_cast<float>(h)); y < static_cast<int>(0.439f * static_cast<float>(h)); y++)
    {
        for (int x = static_cast<int>(0.02f * static_cast<float>(w)); x < static_cast<int>(0.48f * static_cast<float>(w));
             x++)
        {
            neck++;
            neckTinted += at(mask, x, y)[0] > 127 ? 1 : 0;
        }
    }
    Con_Printf("SKINMASK neck: %d of %d texels tinted\n", neckTinted, neck);
    verdict(neck > 0 && static_cast<float>(neckTinted) >= 0.9f * static_cast<float>(neck),
            "the neck tinted (90% of its band)");

    if (!ranger.on || !ranger.ok)
    {
        Con_Printf("SKINMASK no ranger head (%s): his face and helmet not checked\n", ranger.on ? "none found" : "off");
    }
    else
    {
        constexpr int r           = 3;
        int           face        = 0;
        int           metal       = 0;
        int           metalTinted = 0;
        int           metalRow    = 0;               // amid the metal, of the skin's row (the old mask: tinted)
        const bool    d           = ranger.detailed; // (his islands' place, else his two halves')
        const int     x0          = static_cast<int>((d ? detailU0 : destU0) * static_cast<float>(w)) + r;
        const int     x1          = static_cast<int>((d ? detailU1 : destU1) * static_cast<float>(w)) - r;
        const int     y0          = static_cast<int>((d ? detailV0 : destV0) * static_cast<float>(h)) + r;
        const int     y1          = static_cast<int>((d ? detailV1 : destV1) * static_cast<float>(h)) - r;
        for (int y = y0; y < y1; y++)
        {
            for (int x = x0; x < x1; x++)
            {
                const bool tinted = at(mask, x, y)[0] > 127;
                face += tinted ? 1 : 0;
                int light = 0;
                for (int dy = -r; dy <= r; dy++)
                {
                    for (int dx = -r; dx <= r; dx++)
                    {
                        light += skinRowIndex(at(tex, x + dx, y + dy)) >= faceFirst ? 1 : 0;
                    }
                }
                if (4 * light < (2 * r + 1) * (2 * r + 1))
                {
                    metal++;
                    metalTinted += tinted ? 1 : 0;
                    metalRow += skinRowIndex(at(tex, x, y)) >= 0 ? 1 : 0;
                }
            }
        }
        Con_Printf(
            "SKINMASK his head (%s): %d texels tinted; amid his helmet's metal %d texels, %d tinted (%d of the skin's "
            "colours: the old mask's)\n",
            ranger.detailed ? "detailed" : "Quake's",
            face,
            metal,
            metalTinted,
            metalRow);
        verdict(face > 0, "his face tinted");
        verdict(metal > 0 && metalTinted == 0, "his helmet's metal not tinted");
    }
    Hunk_FreeToLowMark(mark);
    tally.verdict("skinmask_test");
}

/*
===============
VR_RangerHeadSkins -- Mod_LoadMD5Skins: the detailed head's mesh (shader "vrrangerhead") given his own skin (the player
model's first, as its loader makes it: palette indices, padded, its fullbrights in the alpha), one texture for every
body and every skin number (kept for the session, read again from his texels when the textures are). 1 if it did.
===============
*/
extern "C" int VR_RangerHeadSkins(void* surfIn, const char* shader)
{
    auto& ranger = qvr::rangerhead::detail::loaded();
    if (!shader || q_strcasecmp(shader, detailShader) || !ranger.ok || !ranger.detailed || ranger.packed.empty())
    {
        return 0;
    }
    auto*        surf = static_cast<aliashdr_t*>(surfIn);
    gltexture_t* tex  = TexMgr_FindTexture(nullptr, headTexName);
    if (!tex)
    {
        // (his skin laid out as his texture coordinates on the body are: packDetailed)
        byte*     data = ranger.packed.data();
        const int size = ranger.packedW * ranger.packedH;
        const unsigned flags = TEXPREF_PAD | TEXPREF_PERSIST | (Mod_CheckFullbrights(data, size) ? TEXPREF_ALPHABRIGHT : 0u);
        tex = TexMgr_LoadImage(nullptr,
                               headTexName,
                               ranger.packedW,
                               ranger.packedH,
                               SRC_INDEXED,
                               data,
                               "",
                               reinterpret_cast<src_offset_t>(data),
                               flags);
    }
    for (int s = 0; s < MAX_SKINS; s++)
    {
        for (int f = 0; f < 4; f++)
        {
            surf->gltextures[s][f] = tex;
            surf->fbtextures[s][f] = nullptr;
        }
    }
    surf->numskins   = MAX_SKINS;
    surf->skinwidth  = tex ? static_cast<int>(tex->width) : 1;
    surf->skinheight = tex ? static_cast<int>(tex->height) : 1;
    return 1;
}

/*
===============
VR_RangerHeadPaints -- R_PaintAliasWounds: whether a body's surface after its first is the detailed head's mesh (its
wounds painted into the body's mask too: his texture coordinates are the body's head block's, packDetailed).
===============
*/
extern "C" int VR_RangerHeadPaints(const void* surfIn)
{
    const auto*        surf = static_cast<const aliashdr_t*>(surfIn);
    const gltexture_t* tex  = surf && surf->numskins > 0 ? surf->gltextures[0][0] : nullptr;
    return tex && !ZA_STRCMP(tex->name, headTexName) ? 1 : 0;
}

// vr_body_head_check <detailed | classic | off>: the head the bodies loaded have, against the one expected (the tests:
// the detailed head found and drawn as a mesh of its own with his skin; Quake's painted on; or none).
void qvr::rangerhead::check_f()
{
    auto&          ranger       = qvr::rangerhead::detail::loaded();
    const char*    want         = Cmd_Argc() > 1 ? Cmd_Argv(1) : "detailed";
    const bool     wantDetailed = !q_strcasecmp(want, "detailed");
    const bool     wantClassic  = !q_strcasecmp(want, "classic");
    testkit::Tally tally;
    const auto     expect = [&](bool ok, const char* what) { tally.check(ok, "rangerhead_check", what); };
    expect(ranger.looked, "the head looked for (a body loaded)");
    expect(ranger.on && ranger.ok ? (ranger.detailed ? wantDetailed : wantClassic) : !wantDetailed && !wantClassic, want);
    int bodies     = 0;
    int headMeshes = 0;
    int skinned    = 0;
    for (const Placed& p : ranger.placed)
    {
        auto* hdr = p.mod && p.mod->type == mod_alias && !ZA_STRCMP(p.mod->name, p.name)
                        ? static_cast<aliashdr_t*>(Cache_Check(&p.mod->cache))
                        : nullptr;
        if (!hdr)
        {
            continue;
        }
        bodies++;
        aliashdr_t* last = hdr;
        for (aliashdr_t* s = hdr; s; s = Mod_NextSurface(s))
        {
            last = s;
        }
        const bool own = last != hdr && last->numverts == static_cast<int>(ranger.pos.size()) &&
                         last->numindexes == static_cast<int>(ranger.tris.size());
        headMeshes += own ? 1 : 0;
        skinned += own && last->gltextures[0][0] && !ZA_STRCMP(last->gltextures[0][0]->name, headTexName) ? 1 : 0;
    }
    Con_Printf("rangerhead_check: %d bodies placed, %d with the detailed head's mesh, %d with his skin\n",
               bodies,
               headMeshes,
               skinned);
    if (wantDetailed)
    {
        expect(bodies > 0 && headMeshes == bodies && skinned == bodies, "every body has the detailed head's mesh and skin");
    }
    else if (wantClassic)
    {
        expect(bodies > 0 && headMeshes == 0, "the bodies have Quake's head painted on, no mesh of its own");
    }
    tally.verdict("rangerhead_check");
}
