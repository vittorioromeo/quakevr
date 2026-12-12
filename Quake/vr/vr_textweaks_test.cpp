// vr_textweaks_test.cpp -- vr_textweaks_test: the looks' bake, file, families and textures checked (vr_textweaks.hpp),
// on whatever map is loaded, with a file of its own. All in one frame; the looks are put back.

#include "q_stdinc.h"
#include "q_types.h"
#include "q_defs.h"
#include "common.h"
#include "console.h"
#include "cmd.h"
#include "cvar.h"
#include "client.h"
#include "strl_fn.h"
#include "gl_model.h"
#include "gl_texmgr.h"
#include "glquake.h"
#include "cvars/vr_cvars_misc_t.hpp"
#include "vr_api_fs.h"
#include "vr_files.hpp"
#include "vr_testkit.hpp"
#include "vr_textweaks.hpp"

#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/String/String.hpp"

#include <string.h>

namespace qvr::textweaks
{
namespace
{

constexpr const char* testName = "textweaks";
constexpr const char* testFile = "data/texture_tweaks_test.txt";

struct Texels
{
    za::Vector<za::U8> level0;
    za::U64            hash{14695981039346656037ull}; // every level's
    GLuint             texnum{0};
};

// A texture's levels as the GL has them.
[[nodiscard]] Texels read(gltexture_t* glt)
{
    Texels out;
    if (!glt)
    {
        return out;
    }
    out.texnum = glt->texnum;
    GL_Bind(GL_TEXTURE0, glt);
    za::Vector<za::U8> level;
    for (int l = 0; l < 16; ++l)
    {
        const int w = static_cast<int>(glt->width) >> l, h = static_cast<int>(glt->height) >> l;
        if (w <= 0 && h <= 0)
        {
            break;
        }
        level.clear();
        level.resize(static_cast<za::SizeT>(za::max(w, 1)) * static_cast<za::SizeT>(za::max(h, 1)) * 4u,
                     static_cast<za::U8>(0));
        VR_GLGetTexImage(GL_TEXTURE_2D, l, GL_RGBA, GL_UNSIGNED_BYTE, level.data());
        for (const za::U8 b : level)
        {
            out.hash = (out.hash ^ b) * 1099511628211ull;
        }
        if (l == 0)
        {
            out.level0 = level;
        }
        if (!(glt->flags & TEXPREF_MIPMAP))
        {
            break;
        }
    }
    return out;
}

void bakeNow()
{
    for (int i = 0; i < 4096 && baking(); ++i)
    {
        frame();
    }
}

[[nodiscard]] bool near(const int a, const int b, const int by = 1)
{
    return za::abs(a - b) <= by;
}

void maths(testkit::Tally& t)
{
    const za::U8 src[] = {100, 60, 20, 255, 200, 200, 200, 255, 0, 0, 0, 255, 40, 80, 120, 0};
    za::U8       px[sizeof(src)];
    const auto   bake = [&](const Look& l, const float mean, const BakeKind& k = {})
    {
        memcpy(px, src, sizeof(px));
        bakeColours(px, 4, l, mean, k);
    };
    bake(Look{}, 0.5f);
    t.check(!memcmp(px, src, sizeof(px)), testName, "a default look changes a texel");
    bake(Look{.bright = 2.f}, 0.5f);
    t.check(px[0] == 200 && px[1] == 120 && px[2] == 40 && px[4] == 255 && px[8] == 0, testName, "brightness 2");
    bake(Look{.sat = 0.f}, 0.5f);
    t.check(px[0] == px[1] && px[1] == px[2] && near(px[0], 67) && px[4] == 200, testName, "saturation 0: grey");
    bake(Look{.contrast = 0.f}, 0.5f);
    t.check(near(px[0], 128) && near(px[4], 128) && near(px[8], 128), testName, "contrast 0: the mean everywhere");
    bake(Look{.contrast = 2.f}, 0.5f);
    t.check(near(px[0], 72) && near(px[1], 0) && px[4] == 255, testName, "contrast 2: spread about the mean");
    t.check(px[3] == 255 && px[15] == 0, testName, "alpha changed");
    bake(Look{.contrast = 0.f}, 0.5f, BakeKind{.lightMask = true});
    t.check(px[12] == 40 && px[14] == 120 && near(px[0], 128), testName, "a fullbright texel took the contrast");
    bake(Look{.contrast = 0.f}, 0.5f, BakeKind{.glow = true});
    t.check(px[8] == 0 && px[0] == 100, testName, "a glow image took the contrast");
    bake(Look{.contrast = 0.f}, 0.5f, BakeKind{.keepBlack = true});
    t.check(px[8] == 0 && near(px[0], 128), testName, "a black texel under a glow image lifted");
    t.check(near(static_cast<int>(meanOf(src, 4) * 255.f + 0.5f), (67 + 200 + 0) / 3), testName, "the mean (opaque texels)");

    const za::U8 nsrc[] = {128, 128, 255, 255, 200, 90, 230, 128, 128, 128, 255, 0};
    za::U8       nm[sizeof(nsrc)];
    const auto   relief = [&](const float by, const bool heights)
    {
        memcpy(nm, nsrc, sizeof(nm));
        bakeRelief(nm, 3, by, heights);
    };
    relief(0.f, true);
    t.check(nm[4] == 128 && nm[5] == 128 && nm[7] == 255 && nm[11] == 255, testName, "relief 0: flat");
    relief(1.f, true);
    t.check(near(nm[4], 200) && near(nm[5], 90) && nm[7] == 128, testName, "relief 1: as made");
    relief(2.f, true);
    t.check(nm[0] == 128 && nm[4] > 205 && nm[5] < 85 && nm[3] == 255 && nm[7] < 100 && nm[11] == 0,
            testName,
            va("relief 2: steeper and deeper, the surface kept (%d %d %d)", nm[4], nm[5], nm[7]));
    relief(2.f, false);
    t.check(nm[7] == 128, testName, "a map without heights: its alpha changed");
}

void families(testkit::Tally& t)
{
    char       s[nameSize];
    const auto stem = [&](const char* name, const Related how, const char* want)
    {
        stemOf(name, how, s);
        t.check(!strcmp(s, want), testName, va("%s's stem \"%s\" (want \"%s\")", name, s, want));
    };
    stem("city2_1", Related::Set, "city2");
    stem("CITY2_5", Related::Set, "city2");
    stem("city2_1", Related::Word, "city");
    stem("wizwood1_8", Related::Set, "wizwood1");
    stem("tlight11", Related::Set, "tlight");
    stem("+0slip", Related::Set, "slip");
    stem("+aslip", Related::Set, "slip");
    stem("*lava1", Related::Set, "lava");
    stem("{grate2", Related::Set, "grate");
    stem("door_red", Related::Set, "door_red");
    stem("1234", Related::Set, "1234");
    t.check(related("city2_1", "city2_2", Related::Set) && !related("city2_1", "city4_2", Related::Set) &&
                related("city2_1", "city4_2", Related::Word) && related("+0butn1", "+abutn1", Related::Set),
            testName,
            "families");
    t.check(!strcmp(keyOf("+0slip"), "slip") && !strcmp(keyOf("*lava1"), "*lava1"), testName, "the file's names");
}

void fileTrip(testkit::Tally& t)
{
    set("zz_test1", Look{.bright = 1.25f, .contrast = 0.8f, .sat = 0.5f, .relief = 2.f});
    set("+0zz_test2", Look{.relief = 0.f});
    set("*zz_test3", Look{.sat = 9.f});
    set("zz_test4", Look{.bright = 1.001f});
    t.check(unsaved() && count() == 3, testName, va("3 looks set (%d)", count()));
    t.check(save() && !unsaved(), testName, "the file written");
    char       path[MAX_OSPATH];
    za::String text;
    t.check(files::readText(files::quakevrWritePath(fileName(), path, sizeof(path)), text) &&
                strstr(text.cStr(), "\nzz_test1 brightness 1.25 contrast 0.80 saturation 0.50 relief 2.00\n") &&
                strstr(text.cStr(), "\nzz_test2 relief 0.00\n") && strstr(text.cStr(), "\n*zz_test3 saturation 4.00\n"),
            testName,
            "its lines");
    set("zz_test1", Look{});
    set("zz_test2", Look{.bright = 3.f});
    load();
    t.check(count() == 3 && lookOf("ZZ_TEST1").contrast == 0.8f && lookOf("+azz_test2").relief == 0.f &&
                lookOf("zz_test2").bright == 1.f && lookOf("*zz_test3").sat == 4.f,
            testName,
            "read back as written");
    set("zz_test1", Look{});
    set("zz_test2", Look{});
    set("*zz_test3", Look{});
    t.check(save() && count() == 0, testName, "all reset: no line left");
}

// The map's first plain texture that has a made or authored normal map (else any plain one).
[[nodiscard]] texture_t* plainTexture()
{
    texture_t* any = nullptr;
    for (int i = 0; cl.worldmodel && i < cl.worldmodel->numtextures - 2; ++i)
    {
        texture_t* tx = cl.worldmodel->textures[i];
        if (!tx || !tx->gltexture || tx->type != TEXTYPE_DEFAULT || !TexMgr_TweakOf(tx->gltexture) || tx->name[0] == '+')
        {
            continue;
        }
        any = any ? any : tx;
        if (TexMgr_NormalMap(tx->gltexture) != TexMgr_NormalMap(nullptr))
        {
            return tx;
        }
    }
    return any;
}

void textures(testkit::Tally& t)
{
    texture_t* tx = plainTexture();
    if (!t.check(tx != nullptr, testName, "a map with a plain texture first"))
    {
        return;
    }
    char name[nameSize]{};
    memcpy(name, tx->name, sizeof(tx->name));
    gltexture_t* nm    = TexMgr_NormalMap(tx->gltexture);
    const bool   bumpy = nm != TexMgr_NormalMap(nullptr);
    const Texels was = read(tx->gltexture), nwas = read(nm);

    set(name, Look{.bright = 0.5f});
    t.check(baking(), testName, "a look set: nothing to bake");
    bakeNow();
    const Texels half = read(tx->gltexture);
    bool         ok   = half.level0.size() == was.level0.size();
    for (za::SizeT i = 0; ok && i < half.level0.size(); ++i)
    {
        ok = (i & 3u) == 3u ? half.level0[i] == was.level0[i] : near(half.level0[i], was.level0[i] / 2);
    }
    t.check(ok, testName, va("%s: brightness 0.5 halves its texels", name));
    t.check(half.texnum == was.texnum || was.texnum == 0, testName, va("%s baked in place (the same texture)", name));
    t.check(read(TexMgr_NormalMap(tx->gltexture)).hash == nwas.hash, testName, "its normal map baked too");
    if (bumpy)
    {
        set(name, Look{.relief = 0.f});
        bakeNow();
        const Texels flat = read(TexMgr_NormalMap(tx->gltexture));
        ok                = !flat.level0.empty();
        for (za::SizeT i = 0; ok && i < flat.level0.size(); i += 4)
        {
            ok = near(flat.level0[i], 128) && near(flat.level0[i + 1], 128);
        }
        t.check(ok && flat.hash != nwas.hash, testName, "relief 0: its normal map flat");
        t.check(read(tx->gltexture).hash == was.hash, testName, "its colours back as made");
    }
    // As a map's load and vid_restart upload it: the same texels as the live bake's
    set(name, Look{.bright = 1.5f, .contrast = 1.3f, .sat = 0.6f, .relief = 1.7f});
    bakeNow();
    const Texels live = read(tx->gltexture), nlive = read(TexMgr_NormalMap(tx->gltexture));
    TexMgr_ReloadImage(tx->gltexture, -1, -1);
    t.check(read(tx->gltexture).hash == live.hash, testName, "a reload bakes the same texels");
    set(name, Look{});
    bakeNow();
    t.check(read(tx->gltexture).hash == was.hash && read(TexMgr_NormalMap(tx->gltexture)).hash == nwas.hash,
            testName,
            "reset: every texel as made");
    t.check(!bumpy || nlive.hash != nwas.hash, testName, "relief 1.7 left its normal map");
    Con_Printf("%s: %s (%s%s)\n", testName, name, tx->gltexture->name, bumpy ? ", with a normal map" : "");
}

void test_f()
{
    testkit::Tally   t;
    const za::String was{vr_textweaks_file.string};
    // (the looks of the real file out of the way: the test's own, emptied)
    char path[MAX_OSPATH];
    Cvar_Set("vr_textweaks_file", testFile);
    (void)files::writeBytes(files::quakevrWritePath(testFile, path, sizeof(path)), "", 0);
    load();
    bakeNow();
    maths(t);
    families(t);
    fileTrip(t);
    textures(t);
    Cvar_Set("vr_textweaks_file", was.cStr());
    load();
    bakeNow();
    t.verdict(testName);
}

} // namespace

void registerTestCommand()
{
    Cmd_AddCommand("vr_textweaks_test", test_f);
}

} // namespace qvr::textweaks
