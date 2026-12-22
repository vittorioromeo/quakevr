#include "vr_ladder_pose.hpp"
#include "vr_map_resources.hpp"
#include "net.h"
#include "cvars/vr_cvars_mp.hpp"
#include "vr_ladder_material.hpp"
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
#include "glquake.h"
#include "gl_texmgr.h"
#include "vr_api_render.h"
#include "host.h"

#include "edict.h"
#include "cvars/vr_cvars_misc_l.hpp"
#include "vr_coil.hpp"
#include "vr_gfx.hpp"
#include "vr_mem.hpp"
#include "vr_profile.hpp"
#include "vr_units.hpp"

#include "Zancle/Algorithm/Erase.hpp"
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
texture_t* texture(const char* name)
{
    const char* glName = nullptr;
    auto*       tx     = material(name, &glName);
    if (!tx)
        return nullptr;
    gltexture_t* glt = TexMgr_FindTexture(nullptr, glName);
    if (!glt)
    {
        byte* texels = reinterpret_cast<byte*>(tx + 1);
        glt          = TexMgr_LoadImage(nullptr,
                                        glName,
                                        static_cast<int>(tx->width),
                                        static_cast<int>(tx->height),
                                        SRC_INDEXED,
                                        texels,
                                        "",
                                        reinterpret_cast<src_offset_t>(texels),
                                        TEXPREF_MIPMAP | TEXPREF_BINDLESS);
        if (!glt)
            return nullptr;
        VR_LoadNormalMap(glt, nullptr, nullptr, texels, SRC_INDEXED, static_cast<int>(tx->width), NORMALMAP_HEIGHTS);
    }
    tx->gltexture = glt;
    return tx;
}

void presentPreview(const SeatCtx& ctx, const Pose& pose)
{
    ghostBySeat.get(ctx) = {host_framecount, pose};
}

void parsePoses()
{
    if (msg_badread || net_message.cursize - msg_readcount < 5)
        Host_Error("Truncated ladder page");
    const int count = MSG_ReadShort(), first = MSG_ReadShort(), n = MSG_ReadByte();
    auto&     poses = tubePoses();
    if (!mapresources::isReplica(mapresources::world()) || count < 0 || count > MAX_EDICTS || first < 0 ||
        first > static_cast<int>(poses.size()) || n < 0 || n > pagePoses || first + n > count ||
        net_message.cursize - msg_readcount < n * poseBytes)
        Host_Error("Invalid ladder page");
    if (count < static_cast<int>(poses.size()))
        poses.resize(count);
    for (int i = first; i < first + n; ++i)
    {
        Pose s;
        for (float* v :
             {&s.foot.x, &s.foot.y, &s.foot.z, &s.yaw, &s.p.length, &s.p.width, &s.p.spacing, &s.p.rail, &s.p.rung})
        {
            *v = MSG_ReadFloat();
            if (!(*v >= -1e9f && *v <= 1e9f))
                Host_Error("Invalid ladder pose");
        }
        const int flags = MSG_ReadByte();
        s.p.metal       = (flags & 1) != 0;
        s.p.wall        = (flags & 2) != 0;
        if (flags > 3 || s.p.length < 32.f || s.p.length > 1024.f || s.p.width < 8.f || s.p.width > 96.f ||
            s.p.spacing < 12.f || s.p.spacing > 40.f || s.p.rail < 1.f || s.p.rail > 8.f || s.p.rung < 1.f || s.p.rung > 6.f)
            Host_Error("Invalid ladder dimensions");
        if (i == static_cast<int>(poses.size()))
            poses.pushBack(s);
        else
            poses[i] = s;
        if (vr_mp_watch.value)
            Con_Printf("mp_ladder: %d length %.1f metal %d\n", i, s.p.length, s.p.metal ? 1 : 0);
    }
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
