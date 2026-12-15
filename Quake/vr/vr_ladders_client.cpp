#include "vr_ladder_pose.hpp"
#include "vr_seat_dispatch.hpp"
#include "vr_ladders.hpp"
#include "q_types.h"
#include <stdio.h>

#include "q_stdinc.h"
#include "q_limits.h"
#include "cvar.h"
#include "cmd.h"
#include "common.h"
#include "mathlib.h"
#include "pr_comp.h"
#include "console.h"
#include "gl_model.h"
#include "world.h"
#include "client.h"
#include "glquake.h"
#include "gl_texmgr.h"
#include "vr_alloccount.h"
#include "vr_api_render.h"
#include "host.h"
#include "vr_api_progs.h"
#include "progs.h"
#include "strl_fn.h"
#include "cvars/vr_cvars_misc_l.hpp"
#include "vr_coil.hpp"
#include "vr_gfx.hpp"
#include "vr_mem.hpp"
#include "vr_profile.hpp"
#include "vr_protocol.hpp"
#include "vr_testkit.hpp"
#include "vr_units.hpp"

#include "Zancle/Algorithm/Erase.hpp"
#include "Zancle/Base/Memcpy.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/Floor.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"

#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>

namespace qvr::ladders
{

namespace
{

constexpr float railPiece  = 32.f;  // units: a drawn rail's points this far apart (its light along it, as a pole's)
constexpr float ghostAlpha = 0.45f; // the toolgun's ghost, see-through (as its models' ghost)

// The look: the climbing poles' (vr_climbrope.cpp styleOf: dark varnished wood, dark weathered blue-steel).
constexpr glm::vec3 woodAlbedo{0.33f, 0.2f, 0.1f};
constexpr glm::vec3 metalAlbedo{0.16f, 0.23f, 0.33f};
constexpr int       woodPattern  = 1; // gfx::drawTube's `pattern`: grain along it
constexpr int       metalPattern = 2; // brushed

// The look seen (laddertex; his words 2026-11-30: "it used one of the existing wooden textures ... darker and it has a
// very deeply ingrained wood relief", "a more grimy and realistic texture, which also had some reliefs and bump maps"):
// its brushes drawn as the world, with id1's own textures from start.bsp (pak0: every install has it), loaded whatever
// the map: wizwood1_3 (dark, deep grain running down it) and metal5_1 (rusted, grimy). Their normal maps carry the
// heights parallax mapping walks (as the ammo boxes': thin pieces), so the grain stands out as the walls' relief does.
constexpr const char* lookSource = "maps/start.bsp";
struct Look
{
    const char*        name;    // its brushes' faces' texture (one of no map's: worldTexture finds the map's first)
    const char*        source;  // ... loaded from lookSource's texture so named
    const char*        glName;  // the texture manager's
    za::Vector<za::U8> storage; // texture_t, then its texels (as Mod_LoadTextures lays them out)
    bool               failed{false}; // not found in lookSource (tried again at the next map)
};
struct Looks
{
    Look of[2]{{"qvrladder_wood", "wizwood1_3", "qvrladder:wizwood1_3", {}, false},
               {"qvrladder_metal", "metal5_1", "qvrladder:metal5_1", {}, false}};
};
Looks looks; // seat-shared: the textures (the renderer's, one for every seat)

[[nodiscard]] Look& lookOf(bool metal)
{
    return looks.of[metal ? 1 : 0];
}

// Its texels read from lookSource (once a game: they stay), false if not there.
[[nodiscard]] bool readLook(Look& look)
{
    unsigned int pathId = 0;
    byte*        file   = COM_LoadMallocFile(lookSource, &pathId);
    if (!file)
    {
        return false;
    }
    const za::SizeT size  = static_cast<za::SizeT>(com_filesize);
    const auto      i32At = [&](za::SizeT at)
    { return at + 4 <= size ? LittleLong(*reinterpret_cast<const int*>(file + at)) : -1; };
    // (dheader_t: version, then lumps of offset and length; LUMP_TEXTURES a dmiptexlump_t of miptex_t offsets.)
    const int lumpAt = i32At(4 + 8 * LUMP_TEXTURES), lumpSize = i32At(8 + 8 * LUMP_TEXTURES);
    const int count = lumpAt >= 0 && lumpSize > 4 ? i32At(static_cast<za::SizeT>(lumpAt)) : 0;
    bool      found = false;
    for (int i = 0; i < count && !found; i++)
    {
        const int ofs = i32At(static_cast<za::SizeT>(lumpAt + 4 + 4 * i));
        if (ofs < 0)
        {
            continue;
        }
        const za::SizeT at = static_cast<za::SizeT>(lumpAt + ofs);
        if (at + sizeof(miptex_t) > size)
        {
            continue;
        }
        const miptex_t* mt = reinterpret_cast<const miptex_t*>(file + at);
        char            name[17]{};
        ZA_MEMCPY(name, mt->name, 16);
        const za::SizeT w        = static_cast<za::SizeT>(LittleLong(static_cast<int>(mt->width)));
        const za::SizeT h        = static_cast<za::SizeT>(LittleLong(static_cast<int>(mt->height)));
        const za::SizeT pixelsAt = at + static_cast<za::SizeT>(LittleLong(static_cast<int>(mt->offsets[0])));
        if (q_strcasecmp(name, look.source) || w == 0 || h == 0 || w > 1024 || h > 1024 || pixelsAt + w * h > size)
        {
            continue;
        }
        look.storage.resize(sizeof(texture_t) + w * h);
        texture_t* tx = reinterpret_cast<texture_t*>(look.storage.data());
        *tx           = texture_t{};
        q_strlcpy(tx->name, look.name, sizeof(tx->name));
        tx->width  = static_cast<unsigned>(w);
        tx->height = static_cast<unsigned>(h);
        tx->type   = TEXTYPE_DEFAULT;
        ZA_MEMCPY(tx + 1, file + pixelsAt, w * h);
        found = true;
    }
    VR_HeapFree(file);
    return found;
}

// Its texture, uploaded (with its normal map and heights) if the texture manager has it no more (a new game frees it).
texture_t* lookTexture(Look& look)
{
    if (look.storage.empty())
    {
        if (look.failed || !readLook(look))
        {
            if (!look.failed)
            {
                Con_DPrintf("ladders: %s not found in %s (the ladders drawn as tubes)\n", look.source, lookSource);
            }
            look.failed = true;
            return nullptr;
        }
    }
    texture_t*   tx  = reinterpret_cast<texture_t*>(look.storage.data());
    gltexture_t* glt = TexMgr_FindTexture(nullptr, look.glName);
    if (!glt)
    {
        byte* texels = reinterpret_cast<byte*>(tx + 1);
        glt          = TexMgr_LoadImage(nullptr,
                                        look.glName,
                                        static_cast<int>(tx->width),
                                        static_cast<int>(tx->height),
                                        SRC_INDEXED,
                                        texels,
                                        "",
                                        reinterpret_cast<src_offset_t>(texels),
                                        TEXPREF_MIPMAP | TEXPREF_BINDLESS);
        VR_LoadNormalMap(glt, nullptr, nullptr, texels, SRC_INDEXED, static_cast<int>(tx->width), NORMALMAP_HEIGHTS);
    }
    tx->gltexture = glt;
    return glt ? tx : nullptr;
}

// The drawing: each piece's rings (made once a host frame), drawn in each eye.
struct Piece
{
    gfx::TubeBatch batch;
    int            sides{0};
    glm::vec3      albedo{0.f};
    bool           flat{false};
    int            pattern{0};
    float          alpha{1.f};
};
struct DrawScratch
{
    za::Vector<Piece>         pieces;
    za::Vector<gfx::TubeRing> rings;
    za::Vector<glm::vec3>     points;
    auto                      members()
    {
        return qvr::mem::list(pieces, rings, points);
    }
};
// seat-shared: scratch
mem::Scratch<DrawScratch> laddersScratch{"ladders"};
coil::Cord                cord; // seat-shared: the draw's (one piece at a time)

struct Ghost
{
    int  ghostFrame{-10};
    Pose ghostPose;
};
seat::PerSeat<Ghost, seat::Lifetime::Client, seat::Replication::Local> ghostBySeat{"ladder preview"};
struct BuiltFor
{
    int frame{-1};
    int seat{-1};
};
BuiltFor        builtFrame;
const glm::vec3 keyLight = glm::normalize(glm::vec3{0.3f, 0.2f, 1.f}); // (the climbing poles')

// ---------------------------------------------------------------------------------------------------------------------
// The drawing.

// One straight tube from `a` to `b` (points every `piece` units at most), `thick` across.
void laddersTube(const glm::vec3& a,
                 const glm::vec3& b,
                 float            thick,
                 float            piece,
                 const Pose&      s,
                 float            alpha,
                 bool             square,
                 const glm::vec3& eye)
{
    const float len = glm::length(b - a);
    const int   n   = za::max(1, static_cast<int>(za::floor(len / piece)) + 1);
    laddersScratch.points.clear();
    for (int i = 0; i <= n; i++)
    {
        laddersScratch.points.pushBack(glm::mix(a, b, static_cast<float>(i) / static_cast<float>(n)));
    }
    coil::Style style;
    style.wireRadius = 0.5f * thick / units::metresToUnits();
    style.albedo     = s.p.metal ? metalAlbedo : woodAlbedo;
    cord.shape(laddersScratch.points.data(), laddersScratch.points.size(), style);
    int sides = 0;
    if (!cord.build(eye, laddersScratch.rings, sides))
    {
        return;
    }
    if (square)
    {
        // (A wooden rail: a square bar, a face to the climber.)
        sides             = 4;
        const glm::vec3 f = forwardOf(s.yaw);
        for (gfx::TubeRing& r : laddersScratch.rings)
        {
            r.across = glm::vec4{f, 0.f};
        }
    }
    Piece pc;
    pc.batch   = gfx::uploadTube(laddersScratch.rings);
    pc.sides   = sides;
    pc.albedo  = cord.albedo();
    pc.flat    = square;
    pc.pattern = s.p.metal ? metalPattern : woodPattern;
    pc.alpha   = alpha;
    laddersScratch.pieces.pushBack(pc);
}

void pieces(const Pose& s, float alpha, const glm::vec3& eye)
{
    const Params&   p = s.p;
    const glm::vec3 f = forwardOf(s.yaw), l = leftOf(s.yaw), up{0.f, 0.f, 1.f};
    const auto      at   = [&](float x, float y, float z) { return s.foot + f * x + l * y + up * z; };
    const float     half = railHalf(p);
    for (const float y : {-half, half})
    {
        laddersTube(at(standoff, y, 0.f), at(standoff, y, p.length), p.rail, railPiece, s, alpha, !p.metal, eye);
        if (p.wall)
        {
            // Brackets to the wall, near its foot and its top.
            const float inset = za::min(12.f, 0.25f * p.length);
            for (const float z : {inset, p.length - inset})
            {
                laddersTube(at(standoff - 0.5f * p.rail, y, z), at(0.f, y, z), p.rail * bracketScale, railPiece, s, alpha, false, eye);
            }
        }
    }
    for (int k = 1; k <= rungCount(p); k++)
    {
        const float z = rungHeight(p, k);
        laddersTube(at(standoff, -half, z), at(standoff, half, z), p.rung, railPiece, s, alpha, false, eye);
    }
}


} // namespace
const char* textureName(bool metal)
{
    return lookOf(metal).name;
}
const char* sourceName(bool metal)
{
    return lookOf(metal).source;
}
bool texturedLook(bool metal)
{
    return lookTexture(lookOf(metal)) != nullptr;
}
int climbBits(int seat)
{
    const auto* n = CL_SeatNetIfMade(seat);
    return n ? n->cstate.stats[protocol::STAT_QVR_CLIMB] & 3 : 0;
}
void forgetLookFailures()
{
    for (Look& look : looks.of)
    {
        look.failed = false;
    }
}

texture_t* texture(const char* name)
{
    for (Look& look : looks.of)
    {
        if (!q_strcasecmp(name, look.name))
        {
            return lookTexture(look);
        }
    }
    return nullptr;
}

void setGhost(const glm::vec3& foot, float yaw, const Params& p)
{

    auto& preview      = ghostBySeat.get(seat::currentCtx({}));
    preview.ghostFrame = host_framecount;
    preview.ghostPose  = Pose{foot, yaw, p};
}

void drawOpaque()
{

    const auto  ctx     = seat::currentCtx();
    const auto& preview = ghostBySeat.get(ctx);
    const auto& tubes   = tubePoses();
    const bool  ghost   = host_framecount - preview.ghostFrame <= 1;
    if (tubes.empty() && !ghost)
    {
        return;
    }
    if (builtFrame.frame != host_framecount || builtFrame.seat != ctx.index())
    {
        QVR_PROFILE("ladders build");
        builtFrame = {host_framecount, ctx.index()};
        laddersScratch.pieces.clear();
        const glm::vec3 eye = ctx.eye();
        for (const Pose& s : tubes)
        {
            pieces(s, 1.f, eye);
        }
        if (ghost)
        {
            pieces(preview.ghostPose, ghostAlpha, eye);
        }
    }
    QVR_GPU_PROFILE("ladders draw");
    for (const Piece& pc : laddersScratch.pieces)
    {
        if (pc.batch.count)
        {
            gfx::drawTube(pc.batch, pc.sides, pc.albedo, keyLight, glm::vec3{0.f}, pc.flat, pc.alpha, pc.pattern);
        }
    }
}

} // namespace qvr::ladders
