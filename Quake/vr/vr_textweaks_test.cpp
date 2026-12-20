#include "vr_seat_observations.hpp"
#include "vr_world_probes.hpp"
// vr_textweaks_test.cpp -- vr_textweaks_test: the looks' bake, file, families and textures checked (vr_textweaks.hpp),
// on whatever map is loaded, with a file of its own. All in one frame; the looks are put back.
// vr_textweaks_reach_test: a look given, changed and taken back on the map played reaches what the game makes from the
// textures' texels (the grass, the rubble, the door pieces, the debris). Over frames: a map with grass and a door.

#include "vr_svstatus.hpp"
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
#include "vr_ambient.hpp"
#include "vr_api_fs.h"
#include "cvars/vr_cvars_misc_g.hpp"
#include "vr_debris.hpp"
#include "vr_files.hpp"
#include "vr_geomoddoors_frac.hpp"
#include "vr_grass.hpp"
#include "vr_grassmarks.hpp"
#include "vr_rubble.hpp"
#include "vr_testkit.hpp"
#include "vr_textweaks.hpp"

#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/String/String.hpp"

#include <glm/glm.hpp>

#include <stdio.h>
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
    set("+0zz_test2", Look{.relief = 0.f, .puddles = 1.4f});
    set("*zz_test3", Look{.sat = 9.f});
    set("zz_test4", Look{.bright = 1.001f});
    t.check(unsaved() && count() == 3, testName, va("3 looks set (%d)", count()));
    t.check(save() && !unsaved(), testName, "the file written");
    char       path[MAX_OSPATH];
    za::String text;
    t.check(files::readText(files::quakevrWritePath(fileName(), path, sizeof(path)), text) &&
                strstr(text.cStr(), "\nzz_test1 brightness 1.25 contrast 0.80 saturation 0.50 relief 2.00\n") &&
                strstr(text.cStr(), "\nzz_test2 relief 0.00 puddles 1.40\n") &&
                strstr(text.cStr(), "\n*zz_test3 saturation 4.00\n"),
            testName,
            "its lines");
    set("zz_test1", Look{});
    set("zz_test2", Look{.bright = 3.f});
    load();
    t.check(count() == 3 && lookOf("ZZ_TEST1").contrast == 0.8f && lookOf("+azz_test2").relief == 0.f &&
                lookOf("zz_test2").puddles == 1.4f && lookOf("zz_test2").bright == 1.f && lookOf("*zz_test3").sat == 4.f,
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
        const bool bumpy = TexMgr_NormalMap(tx->gltexture) != TexMgr_NormalMap(nullptr);
        if (bumpy && !tx->gltexture->source_file[0]) // Prefer a stripped texture when the map has one.
        {
            return tx;
        }
        if (!any || (bumpy && TexMgr_NormalMap(any->gltexture) == TexMgr_NormalMap(nullptr)))
        {
            any = tx;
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

// A reload (vid_restart, gamma, a bake) must find the original texels, in the BSP or the model's filled-in copy.
void sources(testkit::Tally& t)
{
    int                wrong = 0, n = 0;
    char               first[128]{};
    za::Vector<za::U8> texels;
    for (int i = 0; cl.worldmodel && i < cl.worldmodel->numtextures - 2; ++i)
    {
        const texture_t*   tx = cl.worldmodel->textures[i];
        const gltexture_t* g  = tx ? tx->gltexture : nullptr;
        if (!g || !g->source_offset || g->source_format != SRC_INDEXED || tx->type == TEXTYPE_SKY)
        {
            continue;
        }
        ++n;
        if (!g->source_file[0])
        {
            if (g->source_offset != reinterpret_cast<src_offset_t>(tx + 1) && wrong++ == 0)
            {
                q_snprintf(first, sizeof(first), "%.16s in memory", tx->name);
            }
            continue;
        }
        const za::SizeT size = static_cast<za::SizeT>(tx->width) * static_cast<za::SizeT>(tx->height);
        texels.clear();
        texels.resize(size, static_cast<za::U8>(0));
        FILE* f = nullptr;
        (void)COM_FOpenFile(g->source_file, &f, nullptr);
        const bool same = f && !fseek(f, static_cast<long>(g->source_offset), SEEK_CUR) &&
                          fread(texels.data(), 1, size, f) == size && !memcmp(texels.data(), tx + 1, size);
        if (f)
        {
            fclose(f);
        }
        if (!same && wrong++ == 0)
        {
            q_snprintf(first, sizeof(first), "%.16s in %s", tx->name, g->source_file);
        }
    }
    t.check(wrong == 0, testName, va("%d of %d textures would be read again as other bytes (%s)", wrong, n, first));
    Con_Printf("%s: %d textures' reload sources checked\n", testName, n);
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
    sources(t);
    Cvar_Set("vr_textweaks_file", was.cStr());
    load();
    bakeNow();
    t.verdict(testName);
}

// ---- vr_textweaks_reach_test -----------------------------------------------------------------------------------------

constexpr const char* reachName    = "textweaks_reach";
constexpr int         reachGiveUp  = 2000; // frames a step may take
constexpr int         reachSettled = 3;

struct Seen // what is made from the textures' texels now
{
    glm::vec3 grass{0.f}, dust{0.f}, chunk{0.f}, piece{0.f}, debris{0.f};
    int       blades{0};
    za::U64   chunkTexels{0}, pieceTexels{0}, plan{0};
};

struct Reach
{
    int                step{0}, frames{0}, settled{0}, buildsBefore{0};
    za::U32            lookBefore{0};
    unsigned long long gridKey{0}; // the models' light grid's (vr_ambient.hpp)
    za::String         lookFile, grass;
    char               ground[nameSize]{}, wall[nameSize]{};
    qmodel_t *         chunk{nullptr}, *piece{nullptr};
    Seen               made{};
    testkit::Tally     tally;
};
Reach reach; // seat-shared: one test at a time, the local game's

// A model's skin as the GL has it: its mean colour and its hash.
[[nodiscard]] glm::vec3 skinOf(qmodel_t* m, za::U64& hash)
{
    const aliashdr_t* hdr = m && m->type == mod_alias ? static_cast<const aliashdr_t*>(Mod_Extradata(m)) : nullptr;
    const Texels      px  = read(hdr ? hdr->gltextures[0][0] : nullptr);
    glm::dvec3        sum{0.0};
    for (za::SizeT i = 0; i + 3 < px.level0.size(); i += 4)
    {
        sum += glm::dvec3{px.level0[i], px.level0[i + 1], px.level0[i + 2]};
    }
    hash = px.hash;
    return px.level0.empty() ? glm::vec3{0.f} : glm::vec3{sum / (255.0 * static_cast<double>(px.level0.size() / 4))};
}

[[nodiscard]] Seen look()
{
    Seen s;
    s.blades = grass::bladeColour(reach.ground, s.grass);
    (void)rubble::colourOf(reach.wall, s.dust);
    s.chunk  = skinOf(reach.chunk, s.chunkTexels);
    s.piece  = skinOf(reach.piece, s.pieceTexels);
    s.debris = debris::colourOf(plainTexture());
    s.plan   = qvr::seatobs::fixture().world.carve.planHash();
    return s;
}

// The first piece of the map's first door (or other brush model) that breaks.
[[nodiscard]] qmodel_t* anyPiece()
{
    using namespace geomoddoors;
    for (int sub = 1; sub < cl.worldmodel->numsubmodels; ++sub)
    {
        const frac::Recipe whole{.sub = sub, .seed = frac::seedFor(svstatus::local().mapName, sub)};
        frac::Info         info[frac::maxCount];
        bool               ok[frac::maxCount]{};
        constexpr int      pieces = 6;
        if (!frac::children(whole, pieces, info, ok))
        {
            continue;
        }
        for (int i = 0; i < pieces; ++i)
        {
            char nm[MAX_QPATH];
            if (ok[i] && frac::name(frac::child(whole, i, pieces), nm))
            {
                qmodel_t* m = Mod_ForName(nm, false);
                if (m && m->type == mod_alias)
                {
                    return m;
                }
            }
        }
    }
    return nullptr;
}

// Every texture of the map given `l`, as the window's save does; the next step waits for what follows.
void lookAll(const Look& l)
{
    for (int i = 0; i < cl.worldmodel->numtextures - 2; ++i)
    {
        if (const texture_t* tx = cl.worldmodel->textures[i])
        {
            char name[nameSize]{};
            memcpy(name, tx->name, sizeof(tx->name));
            set(name, l);
        }
    }
    reach.buildsBefore = grass::builds();
    reach.lookBefore   = settledGeneration();
    reach.frames = reach.settled = 0;
    reach.tally.check(save(), reachName, "the looks' file not written");
    ++reach.step;
}

[[nodiscard]] bool ratio(const glm::vec3& now, const glm::vec3& was, const float want, const float by)
{
    const float a = now.r + now.g + now.b, b = was.r + was.g + was.b;
    return b > 0.f && za::abs(a / b - want) <= by;
}

// Whether any kind of lit liquid here lights the models in another colour than its own.
[[nodiscard]] bool glowTinted()
{
    for (int k = 0; k < 3; ++k)
    {
        if ((ambient::glowKinds() & (1 << k)) && ambient::glowTint(k) != glm::vec3{1.f})
        {
            return true;
        }
    }
    return false;
}

[[nodiscard]] bool isGrey(const glm::vec3& c)
{
    return za::max(c.r, za::max(c.g, c.b)) - za::min(c.r, za::min(c.g, c.b)) <= 0.04f;
}

void reachEnd()
{
    Cvar_Set("vr_textweaks_file", reach.lookFile.cStr());
    load();
    Cvar_Set("vr_grass", reach.grass.cStr());
    grass::keepBlades(false);
    reach.step = 0;
    reach.tally.verdict(reachName);
}

void reachStep()
{
    testkit::Tally& t = reach.tally;
    if (reach.step == 1) // the grass grown with its blades kept
    {
        for (int i = 0, most = 0; i < cl.worldmodel->numtextures - 2; ++i)
        {
            const texture_t* tx = cl.worldmodel->textures[i];
            glm::vec3        c{0.f};
            const int        n = tx ? grass::bladeColour(tx->name, c) : 0;
            if (n > most)
            {
                most = n;
                q_strlcpy(reach.ground, tx->name, sizeof(reach.ground));
            }
        }
        const texture_t* wall = plainTexture();
        reach.piece           = anyPiece();
        if (wall)
        {
            q_strlcpy(reach.wall, wall->name, sizeof(reach.wall));
            reach.chunk = Mod_ForName(va("progs/vr_rubble.mdl#%s", reach.wall), false);
        }
        if (!t.check(reach.ground[0] && reach.chunk && reach.piece, reachName, "a map with grass, a wall and a door first"))
        {
            reachEnd();
            return;
        }
        reach.made    = look();
        reach.gridKey = ambient::gridKey();
        Con_Printf("%s: %d blades on %s, rubble of %s, %s, lit liquids' kinds %d\n",
                   reachName,
                   reach.made.blades,
                   reach.ground,
                   reach.wall,
                   reach.piece->name,
                   ambient::glowKinds());
        lookAll(Look{.bright = 0.5f});
        return;
    }
    const Seen& was = reach.made;
    const Seen  s   = look();
    if (reach.step == 2)
    {
        t.check(s.blades > 0 && ratio(s.grass, was.grass, 0.5f, 0.08f),
                reachName,
                va("grass: half as bright (%.3f of %.3f)", s.grass.g, was.grass.g));
        t.check(ratio(s.dust, was.dust, 0.5f, 0.01f),
                reachName,
                va("a crater's crumbs: half as bright (%.3f of %.3f)", s.dust.g, was.dust.g));
        t.check(ratio(s.chunk, was.chunk, 0.5f, 0.08f),
                reachName,
                va("a crater's chunks: half as bright (%.3f of %.3f)", s.chunk.g, was.chunk.g));
        t.check(ratio(s.piece, was.piece, 0.5f, 0.08f),
                reachName,
                va("a door's piece: half as bright (%.3f of %.3f)", s.piece.g, was.piece.g));
        t.check(s.debris.x < was.debris.x * 0.9f, reachName, va("debris: darker (%.3f of %.3f)", s.debris.x, was.debris.x));
        t.check(s.plan != was.plan, reachName, "debris: the plan kept for the map's restart is the old looks'");
        lookAll(Look{.contrast = 0.5f, .sat = 0.f});
        return;
    }
    if (reach.step == 3) // (a second change, on what the first made)
    {
        t.check(isGrey(s.grass) && ratio(s.grass, was.grass, 1.f, 0.35f), reachName, "grass: grey");
        t.check(isGrey(s.dust) && isGrey(s.chunk), reachName, "rubble: grey");
        t.check(isGrey(s.piece), reachName, "a door's piece: grey");
        t.check(za::abs(s.debris.y) < 0.01f && za::abs(s.debris.z) < 0.01f, reachName, "debris: grey");
        t.check(ambient::glowKinds() == 0 || glowTinted(), reachName, "lit liquids: their light on the models grey");
        t.check(ambient::gridKey() == reach.gridKey, reachName, "lit liquids: the models' light grid built again");
        lookAll(Look{});
        return;
    }
    t.check(!glowTinted(), reachName, "reset: the liquids' light as made");
    t.check(s.blades == was.blades && s.grass == was.grass, reachName, "reset: the grass as made");
    t.check(s.dust == was.dust && s.chunkTexels == was.chunkTexels, reachName, "reset: the rubble as made");
    t.check(s.pieceTexels == was.pieceTexels, reachName, "reset: the door's piece as made");
    t.check(s.debris == was.debris, reachName, "reset: the debris as made");
    reachEnd();
}

void reach_f()
{
    if (reach.step != 0)
    {
        Con_Printf("%s: already running\n", reachName);
        return;
    }
    if (!cl.worldmodel || !svstatus::local().active)
    {
        Con_Printf("%s: a map first\n", reachName);
        return;
    }
    reach          = Reach{};
    reach.lookFile = za::String{vr_textweaks_file.string};
    reach.grass    = za::String{vr_grass.string};
    char path[MAX_OSPATH];
    Cvar_Set("vr_textweaks_file", testFile);
    (void)files::writeBytes(files::quakevrWritePath(testFile, path, sizeof(path)), "", 0);
    load();
    Cvar_Set("vr_grass", "1");
    grass::keepBlades(true);
    reach.buildsBefore = grass::builds();
    reach.lookBefore   = settledGeneration() - 1u; // (none to wait for yet)
    grass::reloadMarks();
    reach.step = 1;
}

} // namespace

void testFrame()
{
    if (reach.step == 0)
    {
        return;
    }
    if (++reach.frames > reachGiveUp || !cl.worldmodel || !svstatus::local().active)
    {
        reach.tally.check(false, reachName, va("step %d timed out", reach.step));
        reachEnd();
        return;
    }
    const bool done = !baking() && grass::builds() > reach.buildsBefore && settledGeneration() != reach.lookBefore;
    reach.settled   = done ? reach.settled + 1 : 0;
    if (reach.settled >= reachSettled)
    {
        reach.frames = reach.settled = 0;
        reachStep();
    }
}

void registerTestCommand()
{
    Cmd_AddCommand("vr_textweaks_test", test_f);
    Cmd_AddCommand("vr_textweaks_reach_test", reach_f);
}

} // namespace qvr::textweaks
