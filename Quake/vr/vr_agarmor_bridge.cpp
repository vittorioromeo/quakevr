// vr_agarmor_bridge.cpp -- the elbows' and the knees' leather, made each frame the body is drawn
// (vr_agarmor_internal.hpp, Bridge; archive/ROUND24.md, "Leather bridge at elbows and knees"). vr_agarmor.cpp sets each
// joint's bridge up as a shell is made (bridgesOf: its two end rings, skinned as the plates' feet there or the skin's,
// and the skin between) and draws it as an entity of its own (relink, bonePoses); here it is posed: a tube along a
// Hermite curve from the upper part's last row to the lower part's first, each ring turned with the curve, its corners
// lerped from the one row's to the other's, its bellows standing on the inside of the bend and stretched flat on its
// outside, pushed out over the skin between wherever the skin would show through. Its vertices are each a bone of the
// entity's own: their matrices carry each frame's places to the skinned path (lighting, shadows, culling and the rest
// as the plates').

#include "q_types.h"
#include "vr_agarmor_internal.hpp"

#include "vr_armourdata.hpp"
#include "cvars/vr_cvars_agarmor.hpp"
#include "sys.h"
#include "strl_fn.h"
#include "common.h"
#include "zone.h"
#include "cmd.h"
#include "console.h"
#include "modelgen.h"
#include "gl_model.h"
#include "gl_texmgr.h"
#include "glquake.h"
#include "host.h"
#include "vr_geom_closest.hpp"
#include "vr_ragdoll.hpp"
#include "vr_rig2.hpp"
#include "vr_rigpose.hpp"
#include "vr_testkit.hpp"

#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/Memcpy.hpp"
#include "Zancle/Base/Memset.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Acos.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/Math/Sqrt.hpp"
#include "Zancle/Math/Tan.hpp"

#include <glm/fwd.hpp>
#include <glm/geometric.hpp>
#include <glm/matrix.hpp>
#include <glm/gtc/quaternion.hpp>


namespace qvr::agarmor::detail
{

namespace
{

using geom::pi;

constexpr float bridgeRowsCrossed = 1.0f; // units: the rows closer than this along the joint (a corner of one behind the other's): crossed
// The cost (vr_agarmor_bridge_stats): since the last report.
struct Stats
{
    double seconds{0.0}, frameSeconds{0.0}, worstFrame{0.0};
    int    joints{0}, frames{0}, frame{-1};
};
Stats stats;

// The turn (degrees) taking a ring's frame (its x and its normal) to another's.
[[nodiscard]] float frameTurnDeg(const glm::vec3& xa, const glm::vec3& za, const glm::vec3& xb, const glm::vec3& zb)
{
    const glm::mat3 A{xa, glm::cross(za, xa), za}, B{xb, glm::cross(zb, xb), zb};
    const glm::mat3 R = B * glm::transpose(A);
    return za::acos(za::clamp((R[0][0] + R[1][1] + R[2][2] - 1.f) * 0.5f, -1.f, 1.f)) * (180.f / pi);
}

} // namespace

int bridgeBones(const Shell& s, int pieces, const float* bones, int have, float* out)
{
    const double start = Sys_DoubleTime();
    int          joints;
    const int verts = solveBridgeBones(s, pieces, bones, have, out, joints, (static_cast<int>(r_perf_off.value) & 524288) != 0);
    bridgeStatsAdd(Sys_DoubleTime() - start, joints);
    return verts;
}

bool makeBridgeModel(qmodel_t* mod, const Shell& s, const aliashdr_t* kh)
{
    const int numVerts = s.bridgeVerts, numIndexes = count(s.bridgeTris);
    if (numVerts <= 0 || numVerts > 256 || numIndexes <= 0 || !kh)
    {
        return false;
    }
    aliashdr_t skinHdr;
    ZA_MEMCPY(&skinHdr, kh, sizeof(aliashdr_t)); // (as makeModel: the hunk growing below may evict the skins' model)
    kh                = &skinHdr;
    const int start   = Hunk_LowMark();
    auto*     hdr     = static_cast<aliashdr_t*>(Hunk_Alloc(static_cast<int>(sizeof(aliashdr_t))));
    auto*     bones   = static_cast<boneinfo_t*>(Hunk_Alloc(static_cast<int>(sizeof(boneinfo_t)) * numVerts));
    auto*     bind    = static_cast<bonepose_t*>(Hunk_Alloc(static_cast<int>(sizeof(bonepose_t)) * numVerts));
    auto*     poses   = static_cast<bonepose_t*>(Hunk_Alloc(static_cast<int>(sizeof(bonepose_t)) * numVerts));
    auto*     verts   = static_cast<iqmvert_t*>(Hunk_Alloc(static_cast<int>(sizeof(iqmvert_t)) * numVerts));
    auto*     indexes = static_cast<unsigned short*>(Hunk_Alloc(static_cast<int>(sizeof(unsigned short)) * numIndexes));
    hdr->ident        = kh->ident;
    hdr->version      = kh->version;
    hdr->scale[0] = hdr->scale[1] = hdr->scale[2] = 1.f;
    hdr->boundingradius                           = 64.f;
    hdr->numskins                                 = kh->numskins;
    hdr->skinwidth                                = kh->skinwidth;
    hdr->skinheight                               = kh->skinheight;
    hdr->numverts                                 = numVerts;
    hdr->numverts_vbo                             = numVerts;
    hdr->numtris                                  = numIndexes / 3;
    hdr->numframes                                = 1;
    hdr->synctype                                 = ST_SYNC;
    hdr->numindexes                               = numIndexes;
    hdr->numposes                                 = 1;
    hdr->numbones                                 = numVerts;
    hdr->poseverttype                             = aliashdr_t::PV_IQM;
    hdr->nextsurface                              = 0;
    hdr->frames[0].firstpose                      = 0;
    hdr->frames[0].numposes                       = 1;
    hdr->frames[0].interval                       = 0.1f;
    q_strlcpy(hdr->frames[0].name, "bridge", sizeof(hdr->frames[0].name));
    ZA_MEMCPY(hdr->gltextures, kh->gltextures, sizeof(hdr->gltextures));
    ZA_MEMCPY(hdr->fbtextures, kh->fbtextures, sizeof(hdr->fbtextures));
    for (int i = 0; i < MAX_SKINS; i++) // the source's texels, as offsets from this header (they are other blocks)
        hdr->texels[i] = kh->texels[i]
                             ? reinterpret_cast<const byte*>(kh) + kh->texels[i] - reinterpret_cast<const byte*>(hdr)
                             : 0;
    for (int b = 0; b < numVerts; b++)
    {
        q_snprintf(bones[b].name, sizeof(bones[b].name), "bridge:%d", b);
        bones[b].parent = -1;
        for (int i = 0; i < 12; i++)
        {
            const float id          = i % 5 == 0 ? 1.f : 0.f;
            bones[b].inverse.mat[i] = id;
            bind[b].mat[i]          = id;
            poses[b].mat[i]         = id;
        }
    }
    // (the leather's place in the atlas, as the sleeves': round it u; along it v, a fold of geometry a fold of paint
    // (make_agarmor.py paints four down the block); no folds: the paint's eight, mirrored about the joint)
    constexpr float jx0 = 224.f, jy0 = 64.f, jx1 = 256.f, jy1 = 96.f; // (the atlas's joint block, make_agarmor.py)
    const float     padW = static_cast<float>(TexMgr_PadConditional(kh->skinwidth)),
                    padH = static_cast<float>(TexMgr_PadConditional(kh->skinheight));
    for (int j = 0; j < NumJoints; j++)
    {
        const Bridge& br = s.bridges[j];
        for (int i = 0; br.ok && i < br.rings; i++)
        {
            const float t = static_cast<float>(i) / static_cast<float>(br.rings - 1);
            const float v = br.folds > 0 ? t * static_cast<float>(br.folds) * 0.25f : 1.f - za::abs(2.f * t - 1.f);
            for (int c = 0; c <= bridgeCols; c++)
            {
                const int        k = br.first + i * ringVerts + c;
                const float      u = static_cast<float>(c) / static_cast<float>(bridgeCols);
                iqmvert_t&       o = verts[k];
                const glm::vec3& p = at(s.bridgeRestP, k);
                const glm::vec3& n = at(s.bridgeRestN, k);
                for (int a = 0; a < 3; a++)
                {
                    o.xyz[a]  = p[a];
                    o.norm[a] = static_cast<za::I8>(
                        za::clamp(static_cast<int>(n[a] * 127.f + (n[a] < 0.f ? -0.5f : 0.5f)), -127, 127));
                }
                o.norm[3] = 0;
                o.st[0]   = (jx0 + 0.5f + za::clamp(u, 0.f, 1.f) * (jx1 - jx0 - 1.f)) / padW;
                o.st[1]   = (jy0 + 0.5f + za::clamp(v, 0.f, 1.f) * (jy1 - jy0 - 1.f)) / padH;
                for (int q = 0; q < 4; q++)
                {
                    o.weight[q] = 0;
                    o.idx[q]    = 0;
                }
                o.weight[0] = 255;
                o.idx[0]    = static_cast<za::U8>(k);
            }
        }
    }
    for (int i = 0; i + 2 < numIndexes; i += 3)
    {
        indexes[i]     = static_cast<unsigned short>(at(s.bridgeTris, i));
        indexes[i + 1] = static_cast<unsigned short>(at(s.bridgeTris, s.body.nativeFlip ? i + 2 : i + 1));
        indexes[i + 2] = static_cast<unsigned short>(at(s.bridgeTris, s.body.nativeFlip ? i + 1 : i + 2));
    }
    hdr->boneinfo     = reinterpret_cast<byte*>(bones) - reinterpret_cast<byte*>(hdr);
    hdr->bindpose     = reinterpret_cast<byte*>(bind) - reinterpret_cast<byte*>(hdr);
    hdr->boneposedata = reinterpret_cast<byte*>(poses) - reinterpret_cast<byte*>(hdr);
    hdr->vertexes     = reinterpret_cast<byte*>(verts) - reinterpret_cast<byte*>(hdr);
    hdr->indexes      = reinterpret_cast<byte*>(indexes) - reinterpret_cast<byte*>(hdr);
    if (mod->meshvbo)
    {
        GLMesh_DeleteVertexBuffer(mod);
    }
    GLMesh_LoadVertexBuffer(mod, hdr);
    mod->type      = mod_alias;
    mod->needload  = false;
    mod->numframes = 1;
    mod->synctype  = ST_SYNC;
    mod->flags     = 0;
    for (int i = 0; i < 3; i++)
    {
        mod->mins[i] = mod->ymins[i] = mod->rmins[i] = -128.f;
        mod->maxs[i] = mod->ymaxs[i] = mod->rmaxs[i] = 128.f;
    }
    Hunk_MoveToCache(start, &mod->cache, hdr, mod->name); // its hunk blocks, without a copy (archive/ROUND25.md, "nohunk")
    Con_DPrintf("agarmor: %s made (%d vertices, %d triangles)\n", mod->name, numVerts, numIndexes / 3);
    return true;
}

void bridgeStatsAdd(double seconds, int joints)
{
    Stats& st = stats;
    if (st.frame != host_framecount)
    {
        st.worstFrame   = za::max(st.worstFrame, st.frameSeconds);
        st.frameSeconds = 0.0;
        st.frame        = host_framecount;
        st.frames++;
    }
    st.seconds += seconds;
    st.frameSeconds += seconds;
    st.joints += joints;
}

void bridgeStats_f()
{
    Stats& st           = stats;
    st.worstFrame       = za::max(st.worstFrame, st.frameSeconds);
    const double frames = static_cast<double>(za::max(st.frames, 1));
    Con_Printf("agarmor bridge stats: %d frames, %d joints made (%.1f a frame), %.1f us a frame (worst %.1f), %.2f us a joint\n",
               st.frames,
               st.joints,
               static_cast<double>(st.joints) / frames,
               st.seconds * 1e6 / frames,
               st.worstFrame * 1e6,
               st.joints > 0 ? st.seconds * 1e6 / static_cast<double>(st.joints) : 0.0);
    st = Stats{};
}

namespace
{
// vr_agarmor_bridge_trace's last frame, a few bodies' worth.
constexpr int traceBodies = 8;
struct TraceBody
{
    int       ent{-1}, frame{-1};
    bool      had[NumJoints]{};
    glm::vec3 P[NumJoints][bridgeMostRings * ringVerts]{};
    glm::vec3 X[NumJoints][bridgeMostRings]{}, Z[NumJoints][bridgeMostRings]{};
};
TraceBody traced[traceBodies];
} // namespace

void bridgeTrace(const Shell& s, int ent, const char* model, int pieces, const float* bones, int have)
{
    const int mask = static_cast<int>(vr_agarmor_bridge_trace.value);
    if (mask <= 0 || !bones)
    {
        return;
    }
    TraceBody* tb = nullptr;
    for (TraceBody& t : traced)
    {
        tb = !tb && t.ent == ent ? &t : tb;
    }
    for (TraceBody& t : traced)
    {
        tb = !tb && (t.ent < 0 || t.frame < host_framecount - 2) ? &t : tb;
    }
    if (!tb)
    {
        return;
    }
    const bool fresh = tb->ent != ent || tb->frame != host_framecount - 1;
    tb->ent          = ent;
    tb->frame        = host_framecount;
    for (int j = 0; j < NumJoints; j++)
    {
        const Bridge& br = s.bridges[j];
        glm::vec3     P[bridgeMostRings * ringVerts], N[bridgeMostRings * ringVerts];
        BridgeDiag    d;
        const bool    upperWorn = ((pieces >> br.upper) & 1) != 0, lowerWorn = ((pieces >> br.lower) & 1) != 0;
        if (!((mask >> j) & 1) || !br.ok || (!upperWorn && !lowerWorn) ||
            !evalBridge(s, j, bones, have, upperWorn, lowerWorn, P, N, &d))
        {
            tb->had[j] = false;
            continue;
        }
        const int n = br.rings * ringVerts, lastRing = (br.rings - 1) * ringVerts;
        if (tb->had[j] && !fresh)
        {
            float ref = 0.f, jump = 0.f, spin = 0.f, endSpin = 0.f;
            int   at = 0, spinAt = 0;
            for (int v = 0; v < n; v++)
            {
                const float m = glm::distance(P[v], tb->P[j][v]);
                ref           = v < ringVerts || v >= lastRing ? za::max(ref, m) : ref;
                at            = m > jump ? v / ringVerts : at;
                jump          = za::max(jump, m);
            }
            for (int i = 0; i < d.rings; i++)
            {
                const float a = frameTurnDeg(tb->X[j][i], tb->Z[j][i], d.ringX[i], d.ringZ[i]);
                endSpin       = i == 0 || i == d.rings - 1 ? za::max(endSpin, a) : endSpin;
                spinAt        = i > 0 && i < d.rings - 1 && a > spin ? i : spinAt;
                spin          = i > 0 && i < d.rings - 1 ? za::max(spin, a) : spin;
            }
            Con_Printf(
                "bridge trace: %d %s %s f%d move %.2f (ring %d) rows %.2f; turn %.1f (ring %d) rows %.1f; bend %.1f a %.2f %.2f "
                "chord %.2f back %.3f keep %.2f m %.2f %.2f push %.2f\n",
                ent,
                model,
                pieceNames[br.lower],
                host_framecount,
                static_cast<double>(jump),
                at,
                static_cast<double>(ref),
                static_cast<double>(spin),
                spinAt,
                static_cast<double>(endSpin),
                static_cast<double>(d.theta * 180.f / pi),
                static_cast<double>(d.a0),
                static_cast<double>(d.a1),
                static_cast<double>(d.chord),
                static_cast<double>(d.back),
                static_cast<double>(d.keep),
                static_cast<double>(d.m0),
                static_cast<double>(d.m1),
                static_cast<double>(d.pushMost));
        }
        tb->had[j] = true;
        ZA_MEMCPY(tb->P[j], P, sizeof(glm::vec3) * static_cast<za::SizeT>(n));
        for (int i = 0; i < d.rings; i++)
        {
            tb->X[j][i] = d.ringX[i];
            tb->Z[j][i] = d.ringZ[i];
        }
    }
}

namespace
{
void bonesOfPose(const rigpose::Rigid* F, int numBones, float* bones)
{
    for (int b = 0; b < numBones; b++)
    {
        const glm::mat3 r = glm::mat3_cast(F[b].rot);
        for (int row = 0; row < 3; row++)
        {
            bones[b * 12 + row * 4 + 0] = r[0][row];
            bones[b * 12 + row * 4 + 1] = r[1][row];
            bones[b * 12 + row * 4 + 2] = r[2][row];
            bones[b * 12 + row * 4 + 3] = F[b].pos[row];
        }
    }
}

// The leather through the model's animation frames as the game draws them (each frame's bones lerped to the next's in
// small steps): no vertex of it may jump much further in a step than its two rows do (the leather is a function of the
// bones: smooth bones, smooth leather; a jump is a choice in it flipping, the knight's right elbow's spazzing).
constexpr int   continuitySteps = 8;     // steps between one frame and the next
constexpr float continuityShare = 2.f;   // a vertex may move this many times its rows' furthest in a step (3 before)...
constexpr float continuitySlack = 0.25f; // ... and this much more (units; 0.5 before)
constexpr float turnShare = 2.f; // a middle ring may turn this many times its rows' furthest in a step, plus the bend's change...
constexpr float turnSlack       = 2.f;   // ... and this much more (degrees)
constexpr float sweepStep       = 1.f;   // the joint swept through its range in steps of this (degrees)
constexpr float sweepShare      = 2.5f;  // a vertex may move this many times its rows' furthest in a sweep's step...
constexpr float sweepSlack      = 0.1f;  // ... and this much more (units)
constexpr float bridgeRestSlack = 0.05f; // the skin at rest may be this far outside the leather (units)
constexpr float bridgeInFacing = 0.25f; // a cell turned in: its face this far (a cosine) against the way out (a fold's side, edge on: no)
constexpr const char* bridgeCheckModels[] =
    {"progs/vrgrunt.mdl", "progs/vrenforcer.mdl", "progs/vrknight.mdl", "progs/vrhknight.mdl", "progs/vrbody.mdl"};

// A step of the leather: its furthest vertex move against its end rings' (the rows', carried by the bones), its middle
// rings' furthest turn against its end rings'.
struct Step
{
    float jump{0.f}, ref{0.f}, turn{0.f}, endTurn{0.f}, bendTurn{0.f}; // (bendTurn: the rows' bend's change, degrees)
    int   at{0};
};

[[nodiscard]] Step stepOf(const glm::vec3* P, const glm::vec3* was, const BridgeDiag& d, const BridgeDiag& dWas)
{
    Step      st;
    const int n = d.rings * ringVerts, lastRing = (d.rings - 1) * ringVerts;
    for (int v = 0; v < n; v++)
    {
        const float m = glm::distance(P[v], was[v]);
        st.ref        = v < ringVerts || v >= lastRing ? za::max(st.ref, m) : st.ref;
        st.at         = m > st.jump ? v : st.at;
        st.jump       = za::max(st.jump, m);
    }
    for (int i = 0; i < d.rings; i++)
    {
        const float a = frameTurnDeg(dWas.ringX[i], dWas.ringZ[i], d.ringX[i], d.ringZ[i]);
        st.endTurn    = i == 0 || i == d.rings - 1 ? za::max(st.endTurn, a) : st.endTurn;
        st.turn       = i > 0 && i < d.rings - 1 ? za::max(st.turn, a) : st.turn;
    }
    st.bendTurn = za::abs(d.theta - dWas.theta) * (180.f / pi);
    return st;
}

void bonesOfRig(const rig2::Rig& rig, const rig2::Pose& pose, float* bones)
{
    rigpose::Rigid F[rig2::maxBones];
    rig2::forward(rig, pose, F);
    bonesOfPose(F, rig.numBones, bones);
}

// The columns whose rows cross: a corner of the lower row less than bridgeRowsCrossed ahead of the upper row's along the
// joint's mean axis. The plates' own rows, skinned across the joint, tilt against each other as it moves (the enforcer's and
// the knight's elbows straightened from their 65-76 degree bind pose: the forearm's row 1.3-1.6 units behind the upper arm's
// on the inside, his bracer_r start -1.13 further), so the leather's column there runs back whatever is laid between; its
// cells lie in the plates' lap and are drawn from both sides (VR_AliasTwoSided). Returns the closest the rows come.
float crossedColumns(const glm::vec3* P, const BridgeDiag& d, int rings, bool* crossed)
{
    const int       last    = rings - 1;
    const glm::vec3 axis    = geom::safeNormalize(d.ringZ[0] + d.ringZ[last], d.ringZ[0], 1e-8f);
    float           closest = 1e9f;
    for (int c = 0; c < bridgeCols; c++)
    {
        const float g = glm::dot(P[last * ringVerts + c] - P[c], axis);
        crossed[c]    = g < bridgeRowsCrossed;
        closest       = za::min(closest, g);
    }
    return closest;
}

// (a cell in the lap: either of its columns crossed)
bool inLap(const bool* crossed, int q)
{
    return crossed[q % bridgeCols] || crossed[(q % bridgeCols + 1) % bridgeCols];
}

// The leather at rest (the joints straight), each joint: its cells facing in (against the way out from its rings' middle by
// more than bridgeInFacing: drawn from behind, a hole) and the skin of its two limb bones between its end rings outside it
// (the arm cutting through), each ring's corners' reach and their turn round it, for the left and the right side alike.
template <typename Check>
void restCheck(const char* model, const Shell& s, const rig2::Rig& rig, const Check& check)
{
    constexpr int most = bridgeMostRings * ringVerts;
    glm::vec3     P[most], N[most];
    float         bones[rig2::maxBones * 12]{};
    char          what[512];
    // (twice: the bind pose, then the joint straight (its hinge at 0, or the nearest its range allows): his report, the enforcer's
    // right elbow and the grunt's left, holed with the arm straight; the enforcer's gun arm is bent at the bind pose)
    for (int jj = 0; jj < NumJoints * 2; jj++)
    {
        const int     j        = jj % NumJoints;
        const bool    straight = jj >= NumJoints;
        const Bridge& br       = s.bridges[j];
        const int     hinge    = br.ok ? br.plates[1].bone : -1;
        if (hinge < 0 || hinge >= rig.numBones)
        {
            continue;
        }
        rig2::Pose  pose    = rig2::restPose(rig);
        const float bindDeg = pose.a[hinge].x;
        pose.a[hinge].x     = straight ? za::clamp(0.f, rig.bones[hinge].range.x, rig.bones[hinge].range.y) : bindDeg;
        bonesOfRig(rig, pose, bones);
        BridgeDiag dg;
        if (!evalBridge(s, j, bones, rig.numBones, true, true, P, N, &dg))
        {
            continue;
        }
        const int last = br.rings - 1;
        if (developer.value >= 1.f)
        {
            // (the end rings' planes (Newell) against each other and against their frames' axes, the chord)
            glm::vec3 nrm[2]{glm::vec3{0.f}, glm::vec3{0.f}}, mids[2]{glm::vec3{0.f}, glm::vec3{0.f}};
            for (int e = 0; e < 2; e++)
            {
                const int r = e == 0 ? 0 : last;
                for (int c = 0; c < bridgeCols; c++)
                {
                    const glm::vec3& a = P[r * ringVerts + c];
                    const glm::vec3& b = P[r * ringVerts + (c + 1) % bridgeCols];
                    nrm[e] += glm::vec3{(a.y - b.y) * (a.z + b.z), (a.z - b.z) * (a.x + b.x), (a.x - b.x) * (a.y + b.y)};
                    mids[e] += a / static_cast<float>(bridgeCols);
                }
                nrm[e] = geom::safeNormalize(nrm[e], dg.ringZ[r], 1e-8f);
                nrm[e] = glm::dot(nrm[e], dg.ringZ[r]) < 0.f ? -nrm[e] : nrm[e];
            }
            const glm::vec3 ch  = geom::safeNormalize(mids[1] - mids[0], dg.ringZ[0], 1e-8f);
            const auto      deg = [](const glm::vec3& a, const glm::vec3& b)
            { return static_cast<double>(za::acos(za::clamp(glm::dot(a, b), -1.f, 1.f)) * (180.f / pi)); };
            Con_Printf("agarmor bridge rest: %s %s ends: axes %.0f deg apart, planes %.0f; upper plane %.0f off its axis, lower %.0f; chord %.2f, %.0f off the upper axis, %.0f off the lower\n",
                       model,
                       pieceNames[br.lower],
                       deg(dg.ringZ[0], dg.ringZ[last]),
                       deg(nrm[0], nrm[1]),
                       deg(nrm[0], dg.ringZ[0]),
                       deg(nrm[1], dg.ringZ[last]),
                       static_cast<double>(glm::distance(mids[0], mids[1])),
                       deg(ch, dg.ringZ[0]),
                       deg(ch, dg.ringZ[last]));
            Con_Printf("agarmor bridge rest: %s %s tangents: along %.2f, a0 %.2f a1 %.2f, m0 %.2f m1 %.2f, fit %.2f keep %.2f, push %.2f\n",
                       model,
                       pieceNames[br.lower],
                       static_cast<double>(glm::dot(mids[1] - mids[0], dg.ringZ[0])),
                       static_cast<double>(dg.a0),
                       static_cast<double>(dg.a1),
                       static_cast<double>(dg.m0),
                       static_cast<double>(dg.m1),
                       static_cast<double>(dg.fit),
                       static_cast<double>(dg.keep),
                       static_cast<double>(dg.pushMost));
        }
        glm::vec3 C[bridgeMostRings];
        for (int i = 0; i < br.rings; i++)
        {
            C[i] = glm::vec3{0.f};
            for (int c = 0; c < bridgeCols; c++)
            {
                C[i] += P[i * ringVerts + c] / static_cast<float>(bridgeCols);
            }
        }
        // (the drawn winding: bridgeRest's, the way most cells face at the bind pose)
        float facing = 0.f, signs[bridgeMostRings * bridgeCols]{};
        for (int i = 0; i < last; i++)
        {
            for (int c = 0; c < bridgeCols; c++)
            {
                const int       a   = i * ringVerts + c;
                const glm::vec3 mid = (P[a] + P[a + 1] + P[a + ringVerts] + P[a + ringVerts + 1]) * 0.25f;
                const glm::vec3 n   = glm::cross(P[a + 1] - P[a], P[a + ringVerts + 1] - P[a]) +
                                      glm::cross(P[a + ringVerts + 1] - P[a], P[a + ringVerts] - P[a]);
                signs[i * bridgeCols + c] = glm::dot(geom::safeNormalize(n, glm::vec3{0.f}, 1e-12f),
                                                     geom::safeNormalize(mid - (C[i] + C[i + 1]) * 0.5f, glm::vec3{0.f}, 1e-12f));
                facing += signs[i * bridgeCols + c];
            }
        }
        // (developer 1: the two parts' grids' radii at the rows the ends sit on, then each ring's corners round its
        // middle, angle and reach in the upper row's frame)
        for (int e = 0; e < 2 && developer.value >= 1.f; e++)
        {
            const PlateGrid& g    = s.tubes[e == 0 ? br.upper : br.lower].grid;
            const int        ring = e == 0 ? g.rows : 0;
            Con_Printf("agarmor bridge rest: %s %s grid %d ring %d of %d: %.2f %.2f %.2f %.2f %.2f %.2f axis %.2f %.2f, h %.2f\n",
                       model,
                       pieceNames[e == 0 ? br.upper : br.lower],
                       g.cols,
                       ring,
                       g.rows,
                       static_cast<double>(g.at2(ring, 0)),
                       static_cast<double>(g.at2(ring, 1)),
                       static_cast<double>(g.at2(ring, 2)),
                       static_cast<double>(g.at2(ring, 3)),
                       static_cast<double>(g.at2(ring, 4)),
                       static_cast<double>(g.at2(ring, 5)),
                       static_cast<double>(at(g.axis, ring).x),
                       static_cast<double>(at(g.axis, ring).y),
                       static_cast<double>(g.hAt(ring)));
            for (int r = 0; r <= g.rows && e == 1; r++)
            {
                Con_Printf("agarmor bridge rest: %s %s ring %d axis %.2f %.2f radii %.2f %.2f %.2f %.2f %.2f %.2f\n",
                           model,
                           pieceNames[br.lower],
                           r,
                           static_cast<double>(at(g.axis, r).x),
                           static_cast<double>(at(g.axis, r).y),
                           static_cast<double>(g.at2(r, 0)),
                           static_cast<double>(g.at2(r, 1)),
                           static_cast<double>(g.at2(r, 2)),
                           static_cast<double>(g.at2(r, 3)),
                           static_cast<double>(g.at2(r, 4)),
                           static_cast<double>(g.at2(r, 5)));
            }
        }
        for (int i = 0; i < br.rings && developer.value >= 1.f; i++)
        {
            const glm::vec3 x = geom::safeNormalize(P[0] - C[0], glm::vec3{1.f, 0.f, 0.f}, 1e-8f);
            const glm::vec3 z = geom::safeNormalize(C[last] - C[0], glm::vec3{0.f, 0.f, 1.f}, 1e-8f);
            const glm::vec3 y = glm::cross(z, x);
            char            line[256];
            int             at0 = q_snprintf(line, sizeof(line), "ring %d:", i);
            for (int c = 0; c < bridgeCols && at0 < static_cast<int>(sizeof(line)) - 24; c++)
            {
                const glm::vec3 q = P[i * ringVerts + c] - C[i];
                at0 += q_snprintf(line + at0,
                                  sizeof(line) - static_cast<za::SizeT>(at0),
                                  " %4.0f/%.2f/%.2f",
                                  static_cast<double>(za::atan2(glm::dot(q, y), glm::dot(q, x)) * (180.f / pi)),
                                  static_cast<double>(glm::length(q - z * glm::dot(q, z))),
                                  static_cast<double>(glm::dot(P[i * ringVerts + c] - C[0], z)));
            }
            Con_Printf("agarmor bridge rest: %s %s %s\n", model, pieceNames[br.lower], line);
        }
        // (the rows crossed: those cells ('c') are in the plates' lap, counted apart)
        bool        crossed[bridgeCols]{};
        const float rowGap = crossedColumns(P, dg, br.rings, crossed);
        int         in = 0, inCrossed = 0;
        char        map[96]{};
        int         w = 0;
        for (int q = 0; q < last * bridgeCols; q++)
        {
            const bool turned = facing > 0.f ? signs[q] < -bridgeInFacing : signs[q] > bridgeInFacing;
            const bool lap    = inLap(crossed, q);
            in += turned && !lap ? 1 : 0;
            inCrossed += turned && lap ? 1 : 0;
            map[w++] = turned ? (lap ? 'c' : 'x') : '.';
            if (q % bridgeCols == bridgeCols - 1 && w + 2 < static_cast<int>(sizeof(map)))
            {
                map[w++] = '/';
            }
        }
        map[w] = 0;
        // The skin between the end rings outside the leather: each vertex of the two limb bones (mostly), found on the rings'
        // centre line, against the polygon there in its direction (the two rings' polygons in the segment's plane, lerped).
        const int boneA = s.tubes[br.upper].bone, boneB = s.tubes[br.lower].bone;
        int       outside = 0, tested = 0, underRows = 0;
        float     worst = 0.f, worstAt = 0.f;
        for (int v = 0; v < count(s.body.p); v++)
        {
            const W&  wv = at(s.body.w, v);
            const int b  = heaviest(wv);
            if (b != boneA && b != boneB)
            {
                continue;
            }
            glm::vec3 p;
            if (!posedOf(skinnedOf(at(s.body.p, v), wv), bones, rig.numBones, p))
            {
                continue;
            }
            for (int i = 0; i < last; i++)
            {
                const glm::vec3 d    = C[i + 1] - C[i];
                const float     len2 = glm::dot(d, d);
                const float     t    = len2 > 1e-8f ? glm::dot(p - C[i], d) / len2 : -1.f;
                if (t < 0.f || t > 1.f)
                {
                    continue;
                }
                const glm::vec3 axis = d / ZA_MATH_SQRTF(len2);
                const glm::vec3 o    = C[i] + d * t;
                glm::vec3       rel  = p - o;
                rel -= axis * glm::dot(rel, axis);
                const float ru = glm::length(rel);
                // (the polygons' reach that way: each ring's corners in the plane, the edge it crosses)
                float reach[2] = {0.f, 0.f};
                for (int e = 0; e < 2; e++)
                {
                    glm::vec2 poly[bridgeCols];
                    const glm::vec3 u = geom::safeNormalize(rel,
                                                            geom::safeNormalize(glm::cross(axis, glm::vec3{0.f, 0.f, 1.f}),
                                                                                glm::vec3{1.f, 0.f, 0.f},
                                                                                1e-6f),
                                                            1e-6f);
                    const glm::vec3 vv = glm::cross(axis, u);
                    for (int c = 0; c < bridgeCols; c++)
                    {
                        const glm::vec3 q = P[(i + e) * ringVerts + c] - C[i + e];
                        poly[c]           = glm::vec2{glm::dot(q, u), glm::dot(q, vv)};
                    }
                    int   edge  = 0;
                    float along = 0.f;
                    reach[e]    = polygonReach(poly, glm::vec2{1.f, 0.f}, edge, along);
                }
                const float r = reach[0] + (reach[1] - reach[0]) * t;
                if (r <= 0.f || ru > 1.6f * r)
                {
                    break; // (not under this leather: the chest, the other limb)
                }
                tested++;
                // (within half a ring of either row: under the plates' own lapping rows, their fit's, not the leather's: apart)
                const float along = static_cast<float>(i) + t;
                if (ru > r + bridgeRestSlack && (along < 0.5f || along > static_cast<float>(last) - 0.5f))
                {
                    underRows++;
                }
                else if (ru > r + bridgeRestSlack)
                {
                    outside++;
                    worstAt = ru - r > worst ? static_cast<float>(i) + t : worstAt;
                    worst   = za::max(worst, ru - r);
                }
                break;
            }
        }
        // Each ring's corners' least reach over its mean, and the most a ring's corner turned round its middle against
        // the upper row's (the lerp crossing itself: a twist).
        float thin = 1e9f, twist = 0.f;
        for (int i = 0; i < br.rings; i++)
        {
            const glm::vec3 axis = geom::safeNormalize(i < last ? C[i + 1] - C[i] : C[i] - C[i - 1],
                                                       glm::vec3{0.f, 0.f, 1.f},
                                                       1e-8f);
            float           lo = 1e9f, mean = 0.f;
            for (int c = 0; c < bridgeCols; c++)
            {
                const float r = glm::distance(P[i * ringVerts + c], C[i]);
                lo            = za::min(lo, r);
                mean += r / static_cast<float>(bridgeCols);
                glm::vec3 a = P[c] - C[0], bq = P[i * ringVerts + c] - C[i];
                a -= axis * glm::dot(a, axis);
                bq -= axis * glm::dot(bq, axis);
                const float cosT = glm::dot(geom::safeNormalize(a, glm::vec3{1.f, 0.f, 0.f}, 1e-8f),
                                            geom::safeNormalize(bq, glm::vec3{1.f, 0.f, 0.f}, 1e-8f));
                twist            = za::max(twist, za::acos(za::clamp(cosT, -1.f, 1.f)) * (180.f / pi));
            }
            thin = za::min(thin, mean > 1e-6f ? lo / mean : 0.f);
        }
        q_snprintf(what,
                   sizeof(what),
                   "%s %s at rest (%s, %.0f deg): no cell turned in (%d of %d: %s; %d more where the rows cross, %.2f apart at the closest), the arm not through it (%d of %d skin vertices out, %d more under the rows, "
                   "furthest %.2f at ring %.1f of %d); thinnest ring %.2f, most twist %.0f deg",
                   model,
                   pieceNames[br.lower],
                   straight ? "straight" : "bind",
                   static_cast<double>(pose.a[hinge].x),
                   in,
                   last * bridgeCols,
                   map,
                   inCrossed,
                   static_cast<double>(rowGap),
                   outside,
                   tested,
                   underRows,
                   static_cast<double>(worst),
                   static_cast<double>(worstAt),
                   last,
                   static_cast<double>(thin),
                   static_cast<double>(twist));
        // (straight, his holes: a verdict on the cells (none turned in outside the rows' lap; the leather is drawn from
        // both sides, VR_AliasTwoSided, but a cell turned in shows its back); the skin and the bind pose a measure:
        // archive/ROUND24.md, "Elbow leather, part 3")
        if (straight)
        {
            check(in == 0, what);
        }
        else
        {
            Con_Printf("agarmor bridge check: (info) %s\n", what);
        }
    }
}

// The leather as each joint is swept through its range a degree at a time, the rest of the body at rest
// (vr_agarmor_bend's pose): no vertex may move much further in a step than its rows do (a lump pushed out and let go
// over a few degrees: the enforcer's elbows, the crease's push).
template <typename Check>
void sweepCheck(const char* model, const Shell& s, const rig2::Rig& rig, const Check& check)
{
    constexpr int most = bridgeMostRings * ringVerts;
    glm::vec3     P[most], N[most], was[most];
    float         bones[rig2::maxBones * 12]{};
    char          what[320];
    for (int j = 0; j < NumJoints; j++)
    {
        const Bridge& br    = s.bridges[j];
        const int     hinge = br.ok ? br.plates[1].bone : -1;
        if (hinge < 0 || hinge >= rig.numBones)
        {
            continue;
        }
        const glm::vec2 range = rig.bones[hinge].range;
        const int       steps = za::max(static_cast<int>((range.y - range.x) / sweepStep + 0.5f), 1);
        BridgeDiag      d, dWas, worstD, worstWas;
        Step            worst;
        float           worstExcess = -1e9f, worstDeg = 0.f;
        int             worstIn = -1, worstInOf = 0, worstLap = 0;
        char            worstMap[96]{};
        float           worstInDeg = 0.f, worstThin = 1e9f;
        bool            had = false;
        for (int k = 0; k <= steps; k++)
        {
            rig2::Pose pose = rig2::restPose(rig);
            pose.a[hinge].x = range.x + (range.y - range.x) * static_cast<float>(k) / static_cast<float>(steps);
            bonesOfRig(rig, pose, bones);
            if (!evalBridge(s, j, bones, rig.numBones, true, true, P, N, &d))
            {
                had = false;
                continue;
            }
            // (its cells turned in: a cell's face against the way out from its rings' middle, against the way most face
            // (the model's winding, bridgeRest): drawn from behind, a hole; and its thinnest ring, its corners' least
            // reach from its middle over its mean)
            {
                int   in = 0, total = 0;
                float facing = 0.f;
                float signs[bridgeMostRings * bridgeCols]{};
                for (int i = 0; i + 1 < br.rings; i++)
                {
                    glm::vec3 c0{0.f}, c1{0.f};
                    for (int c = 0; c < bridgeCols; c++)
                    {
                        c0 += P[i * ringVerts + c] / static_cast<float>(bridgeCols);
                        c1 += P[(i + 1) * ringVerts + c] / static_cast<float>(bridgeCols);
                    }
                    for (int c = 0; c < bridgeCols; c++)
                    {
                        const int       a   = i * ringVerts + c;
                        const glm::vec3 mid = (P[a] + P[a + 1] + P[a + ringVerts] + P[a + ringVerts + 1]) * 0.25f;
                        const glm::vec3 n   = glm::cross(P[a + 1] - P[a], P[a + ringVerts + 1] - P[a]) +
                                              glm::cross(P[a + ringVerts + 1] - P[a], P[a + ringVerts] - P[a]);
                        signs[i * bridgeCols + c] = glm::dot(geom::safeNormalize(n, glm::vec3{0.f}, 1e-12f),
                                                             geom::safeNormalize(mid - (c0 + c1) * 0.5f, glm::vec3{0.f}, 1e-12f));
                        facing += signs[i * bridgeCols + c];
                    }
                }
                bool crossed[bridgeCols]{};
                (void)crossedColumns(P, d, br.rings, crossed);
                int lapIn = 0;
                for (int q = 0; q < (br.rings - 1) * bridgeCols; q++)
                {
                    const bool turned = facing > 0.f ? signs[q] < -bridgeInFacing : signs[q] > bridgeInFacing;
                    in += turned && !inLap(crossed, q) ? 1 : 0;
                    lapIn += turned && inLap(crossed, q) ? 1 : 0;
                    total++;
                }
                worstLap   = za::max(worstLap, lapIn);
                float thin = 1e9f;
                for (int i = 0; i < br.rings; i++)
                {
                    glm::vec3 c0{0.f};
                    for (int c = 0; c < bridgeCols; c++)
                    {
                        c0 += P[i * ringVerts + c] / static_cast<float>(bridgeCols);
                    }
                    float lo = 1e9f, mean = 0.f;
                    for (int c = 0; c < bridgeCols; c++)
                    {
                        const float r = glm::distance(P[i * ringVerts + c], c0);
                        lo            = za::min(lo, r);
                        mean += r / static_cast<float>(bridgeCols);
                    }
                    thin = za::min(thin, mean > 1e-6f ? lo / mean : 0.f);
                }
                if (in > worstIn || (k == 0 && worstIn < 0))
                {
                    worstIn    = in;
                    worstInDeg = pose.a[hinge].x;
                    worstInOf  = total;
                    // (which: a ring's cells a character each, x turned in, / between rings)
                    int w = 0;
                    for (int q = 0; q < (br.rings - 1) * bridgeCols && w + 2 < static_cast<int>(sizeof(worstMap)); q++)
                    {
                        const bool turned = facing > 0.f ? signs[q] < -bridgeInFacing : signs[q] > bridgeInFacing;
                        worstMap[w++]     = turned ? (inLap(crossed, q) ? 'c' : 'x') : '.';
                        worstMap[w]       = q % bridgeCols == bridgeCols - 1 ? '/' : worstMap[w];
                        w += q % bridgeCols == bridgeCols - 1 ? 1 : 0;
                    }
                    worstMap[w] = 0;
                }
                worstThin = za::min(worstThin, thin);
            }
            if (had)
            {
                const Step  st     = stepOf(P, was, d, dWas);
                const float excess = st.jump - sweepShare * st.ref;
                if (developer.value >= 2.f)
                {
                    Con_Printf(
                        "agarmor bridge sweep: %s %s %.0f deg: move %.3f (ring %d) rows %.3f, turn %.2f rows %.2f; push %.2f, crease gave up %.2f, "
                        "most asked %.2f; first asked %.2f crease %.2f; bend %.1f; back %.3f keep %.2f m %.2f %.2f\n",
                        model,
                        pieceNames[br.lower],
                        static_cast<double>(pose.a[hinge].x),
                        static_cast<double>(st.jump),
                        st.at / ringVerts,
                        static_cast<double>(st.ref),
                        static_cast<double>(st.turn),
                        static_cast<double>(st.endTurn),
                        static_cast<double>(d.pushMost),
                        static_cast<double>(d.creaseCut),
                        static_cast<double>(d.needMost),
                        static_cast<double>(d.firstNeed),
                        static_cast<double>(d.firstCrease),
                        static_cast<double>(d.theta * 180.f / pi),
                        static_cast<double>(d.back),
                        static_cast<double>(d.keep),
                        static_cast<double>(d.m0),
                        static_cast<double>(d.m1));
                }
                if (excess > worstExcess)
                {
                    worstExcess = excess;
                    worst       = st;
                    worstDeg    = pose.a[hinge].x;
                    worstD      = d;
                    worstWas    = dWas;
                }
            }
            had = true;
            ZA_MEMCPY(was, P, sizeof(glm::vec3) * static_cast<za::SizeT>(br.rings * ringVerts));
            dWas = d;
        }
        Con_DPrintf("agarmor bridge check:   %s %s sweep's worst step at %.0f deg, ring %d: most pushed %.2f -> %.2f, crease gave up %.2f -> %.2f\n",
                    model,
                    pieceNames[br.lower],
                    static_cast<double>(worstDeg),
                    worst.at / ringVerts,
                    static_cast<double>(worstWas.pushMost),
                    static_cast<double>(worstD.pushMost),
                    static_cast<double>(worstWas.creaseCut),
                    static_cast<double>(worstD.creaseCut));
        q_snprintf(what,
                   sizeof(what),
                   "%s %s: swept %.0f..%.0f deg a degree at a time, no vertex jumps: worst %.3f moved against its rows' %.3f (at most %.1fx + %.2f), %.0f deg",
                   model,
                   pieceNames[br.lower],
                   static_cast<double>(range.x),
                   static_cast<double>(range.y),
                   static_cast<double>(worst.jump),
                   static_cast<double>(worst.ref),
                   static_cast<double>(sweepShare),
                   static_cast<double>(sweepSlack),
                   static_cast<double>(worstDeg));
        check(worstExcess <= sweepSlack, what);
        // (a measure, not a verdict yet: every joint of every kind has some, archive/ROUND24.md "Elbow leather patches")
        Con_Printf(
            "agarmor bridge check: (info) %s %s: swept, cells of the leather turned in: worst %d of %d at %.0f deg (rings / cells, x in, "
            "c in where the rows cross: %s); at most %d where the rows cross; its thinnest ring's least corner %.2f of its mean\n",
            model,
            pieceNames[br.lower],
            za::max(worstIn, 0),
            worstInOf,
            static_cast<double>(worstInDeg),
            worstMap,
            worstLap,
            static_cast<double>(worstThin));
    }
}

template <typename Check>
void continuityCheck(qmodel_t* src, const Shell& s, const rig2::Rig& rig, const Check& check)
{
    const ragdoll::Rig* rr = ragdoll::rigFor(src);
    if (!rr || !rr->authored || rr->numBones != rig.numBones || rr->numPoses < 2)
    {
        return;
    }
    constexpr int most = bridgeMostRings * ringVerts;
    glm::vec3     P[most], N[most], was[NumJoints][most];
    BridgeDiag    dWas[NumJoints], worstBefore[NumJoints], worstAfter[NumJoints];
    float         worstExcess[NumJoints], worstJump[NumJoints]{}, worstRef[NumJoints]{};
    int           worstPose[NumJoints]{}, worstStep[NumJoints]{}, worstVert[NumJoints]{}, steps = 0;
    float worstTurnExcess[NumJoints], worstTurn[NumJoints]{}, worstEndTurn[NumJoints]{}, worstBendTurn[NumJoints]{};
    int   worstTurnPose[NumJoints]{};
    for (int j = 0; j < NumJoints; j++)
    {
        worstExcess[j]     = -1e9f;
        worstTurnExcess[j] = -1e9f;
    }
    rigpose::Rigid F[rig2::maxBones];
    float          bones[rig2::maxBones * 12]{};
    for (int p = 0; p + 1 < rr->numPoses; p++)
    {
        for (int k = 0; k <= continuitySteps; k++)
        {
            rig2::posedBetween(*rr, p, p + 1, static_cast<float>(k) / static_cast<float>(continuitySteps), F);
            bonesOfPose(F, rig.numBones, bones);
            steps += k > 0 ? 1 : 0;
            for (int j = 0; j < NumJoints; j++)
            {
                const Bridge& br = s.bridges[j];
                BridgeDiag    d;
                if (!br.ok || !evalBridge(s, j, bones, rig.numBones, true, true, P, N, &d))
                {
                    continue;
                }
                const int n = br.rings * ringVerts;
                if (k > 0)
                {
                    // (the furthest any vertex moved against the furthest the end rings did: the rows, carried by the bones)
                    const Step  st     = stepOf(P, was[j], d, dWas[j]);
                    const float excess = st.jump - continuityShare * st.ref;
                    if (excess > worstExcess[j])
                    {
                        worstExcess[j] = excess;
                        worstJump[j]   = st.jump;
                        worstRef[j]    = st.ref;
                        worstPose[j]   = p;
                        worstStep[j]   = k;
                        worstVert[j]   = st.at;
                        worstBefore[j] = dWas[j];
                        worstAfter[j]  = d;
                    }
                    // (and the middle rings' turn against the rows': a ring spinning on its curve)
                    const float turnExcess = st.turn - turnShare * st.endTurn - st.bendTurn;
                    if (developer.value >= 2.f && (turnExcess > turnSlack || excess > continuitySlack))
                    {
                        const BridgeDiag& a = dWas[j];
                        Con_Printf(
                            "agarmor bridge step: %s %s frame %d step %d: move %.2f rows %.2f turn %.1f rows %.1f; bend %.1f->%.1f a %.2f %.2f->%.2f %.2f "
                            "chord %.2f back %.3f->%.3f keep %.2f->%.2f m %.2f %.2f->%.2f %.2f round %.2f->%.2f push %.2f->%.2f\n",
                            src->name,
                            pieceNames[br.lower],
                            p,
                            k,
                            static_cast<double>(st.jump),
                            static_cast<double>(st.ref),
                            static_cast<double>(st.turn),
                            static_cast<double>(st.endTurn),
                            static_cast<double>(a.theta * 180.f / pi),
                            static_cast<double>(d.theta * 180.f / pi),
                            static_cast<double>(a.a0),
                            static_cast<double>(a.a1),
                            static_cast<double>(d.a0),
                            static_cast<double>(d.a1),
                            static_cast<double>(d.chord),
                            static_cast<double>(a.back),
                            static_cast<double>(d.back),
                            static_cast<double>(a.keep),
                            static_cast<double>(d.keep),
                            static_cast<double>(a.m0),
                            static_cast<double>(a.m1),
                            static_cast<double>(d.m0),
                            static_cast<double>(d.m1),
                            static_cast<double>(a.fit),
                            static_cast<double>(d.fit),
                            static_cast<double>(a.pushMost),
                            static_cast<double>(d.pushMost));
                    }
                    if (turnExcess > worstTurnExcess[j])
                    {
                        worstTurnExcess[j] = turnExcess;
                        worstTurn[j]       = st.turn;
                        worstEndTurn[j]    = st.endTurn;
                        worstBendTurn[j]   = st.bendTurn;
                        worstTurnPose[j]   = p;
                    }
                }
                ZA_MEMCPY(was[j], P, sizeof(glm::vec3) * static_cast<za::SizeT>(n));
                dWas[j] = d;
            }
        }
    }
    char what[320];
    for (int j = 0; j < NumJoints; j++)
    {
        const Bridge& br = s.bridges[j];
        if (!br.ok)
        {
            continue;
        }
        const BridgeDiag& a = worstBefore[j];
        const BridgeDiag& b = worstAfter[j];
        Con_DPrintf(
            "agarmor bridge check:   %s %s worst step: frame %d step %d, ring %d; bend %.1f->%.1f deg, joint along the rows %.2f, %.2f "
            "-> %.2f, %.2f (chord %.2f), curve against its frames %.3f -> %.3f (tangents kept %.2f -> %.2f), most pushed %.2f -> %.2f\n",
            src->name,
            pieceNames[br.lower],
            worstPose[j],
            worstStep[j],
            worstVert[j] / ringVerts,
            static_cast<double>(a.theta * 180.f / pi),
            static_cast<double>(b.theta * 180.f / pi),
            static_cast<double>(a.a0),
            static_cast<double>(a.a1),
            static_cast<double>(b.a0),
            static_cast<double>(b.a1),
            static_cast<double>(b.chord),
            static_cast<double>(a.back),
            static_cast<double>(b.back),
            static_cast<double>(a.keep),
            static_cast<double>(b.keep),
            static_cast<double>(a.pushMost),
            static_cast<double>(b.pushMost));
        q_snprintf(what,
                   sizeof(what),
                   "%s %s: through %d frames (%d steps) no vertex jumps: worst %.2f moved against its rows' %.2f, %.2f over %.0fx theirs (at most %.2f), frame %d",
                   src->name,
                   pieceNames[br.lower],
                   rr->numPoses,
                   steps,
                   static_cast<double>(worstJump[j]),
                   static_cast<double>(worstRef[j]),
                   static_cast<double>(worstExcess[j]),
                   static_cast<double>(continuityShare),
                   static_cast<double>(continuitySlack),
                   worstPose[j]);
        check(worstExcess[j] <= continuitySlack, what);
        q_snprintf(what,
                   sizeof(what),
                   "%s %s: through %d frames no ring spins: worst %.1f deg turned against its rows' %.1f and the bend's %.1f, %.1f over %.0fx theirs + the bend (at most %.0f), frame %d",
                   src->name,
                   pieceNames[br.lower],
                   rr->numPoses,
                   static_cast<double>(worstTurn[j]),
                   static_cast<double>(worstEndTurn[j]),
                   static_cast<double>(worstBendTurn[j]),
                   static_cast<double>(worstTurnExcess[j]),
                   static_cast<double>(turnShare),
                   static_cast<double>(turnSlack),
                   worstTurnPose[j]);
        check(worstTurnExcess[j] <= turnSlack, what);
    }
}
} // namespace

QVR_DEBUG_CMD void bridgeCheck_f()
{
    const char*           only     = Cmd_Argc() > 1 ? Cmd_Argv(1) : nullptr;
    constexpr const char* testName = "agarmor bridge check";
    testkit::Tally        tally;
    const auto            check = [&](bool ok, const char* what)
    {
        if (tally.check(ok, testName, what))
        {
            Con_Printf("%s: PASS %s\n", testName, what);
        }
    };
    char what[320];
    for (const char* model : bridgeCheckModels)
    {
        if (only && ZA_STRCMP(only, model) != 0)
        {
            continue;
        }
        qmodel_t*        src = Mod_ForName(model, false);
        const Shell*     s   = src ? shellFor(src) : nullptr;
        const rig2::Rig* rig = src ? rigOfShell(src) : nullptr;
        if (!s || !rig)
        {
            q_snprintf(what, sizeof(what), "%s: no shell", model);
            check(false, what);
            continue;
        }
        int made = 0;
        for (const Bridge& br : s->bridges)
        {
            made += br.ok ? 1 : 0;
        }
        q_snprintf(what,
                   sizeof(what),
                   "%s: %d joints bridged (4 wanted), %d vertices (at most %d)",
                   model,
                   made,
                   s->bridgeVerts,
                   bridgeMostVerts);
        check(made == NumJoints && s->bridgeVerts <= bridgeMostVerts && count(s->bridgeRestP) == s->bridgeVerts, what);
        for (int j = 0; j < NumJoints; j++)
        {
            const Bridge& br    = s->bridges[j];
            const int     hinge = br.ok ? br.plates[1].bone : -1;
            if (hinge < 0 || hinge >= rig->numBones)
            {
                continue;
            }
            // The plates' own vertices nearest each end ring's corners (their feet), carried as they're drawn.
            Skinned feet[2][bridgeCols];
            float   restGap = 0.f;
            for (int e = 0; e < 2; e++)
            {
                const int piece = e == 0 ? br.upper : br.lower;
                for (int c = 0; c < bridgeCols; c++)
                {
                    float best = 1e9f;
                    for (const Vert& v : s->verts)
                    {
                        const float d = v.piece == piece ? glm::distance(v.p, br.plates[e].ring[c].p) : 1e9f;
                        if (d < best)
                        {
                            best       = d;
                            feet[e][c] = skinnedOf(v.p, v.w);
                        }
                    }
                    restGap = za::max(restGap, best);
                }
            }
            // The joint swept through its range (its bend from straight), the rest of the body at rest.
            const glm::vec2 range    = rig->bones[hinge].range;
            float           worstGap = 0.f, worstOut = 0.f, worstAlone = 0.f, worstAt = 0.f, worstDeg = 0.f;
            int             outside = 0, inner = 0, tested = 0, bad = 0, atRows = 0;
            constexpr int   steps = 9;
            for (int k = 0; k < steps; k++)
            {
                rig2::Pose pose = rig2::restPose(*rig);
                pose.a[hinge].x = range.x + (range.y - range.x) * static_cast<float>(k) / static_cast<float>(steps - 1);
                rigpose::Rigid F[rig2::maxBones];
                rig2::forward(*rig, pose, F);
                float bones[rig2::maxBones * 12]{};
                for (int b = 0; b < rig->numBones; b++)
                {
                    const glm::mat3 r = glm::mat3_cast(F[b].rot);
                    for (int row = 0; row < 3; row++)
                    {
                        bones[b * 12 + row * 4 + 0] = r[0][row];
                        bones[b * 12 + row * 4 + 1] = r[1][row];
                        bones[b * 12 + row * 4 + 2] = r[2][row];
                        bones[b * 12 + row * 4 + 3] = F[b].pos[row];
                    }
                }
                glm::vec3  P[bridgeMostRings * ringVerts], N[bridgeMostRings * ringVerts];
                BridgeDiag d;
                if (!evalBridge(*s, j, bones, rig->numBones, true, true, P, N, &d))
                {
                    bad++;
                    continue;
                }
                for (int e = 0; e < 2; e++)
                {
                    const int ring = e == 0 ? 0 : br.rings - 1;
                    for (int c = 0; c <= bridgeCols; c++)
                    {
                        glm::vec3 foot;
                        if (posedOf(feet[e][c % bridgeCols], bones, rig->numBones, foot))
                        {
                            worstGap = za::max(worstGap, glm::distance(foot, P[ring * ringVerts + c]));
                        }
                    }
                }
                for (int v = 0; v < br.rings * ringVerts; v++)
                {
                    bad += P[v] == P[v] && N[v] == N[v] ? 0 : 1; // (NaN)
                }
                Con_DPrintf("agarmor bridge check:   %s %s %.0f deg: %d of %d out (worst %.2f at %.2f), crease %d, rows %d\n",
                            model,
                            pieceNames[br.lower],
                            static_cast<double>(pose.a[hinge].x),
                            d.outside,
                            d.under,
                            static_cast<double>(d.worst),
                            static_cast<double>(d.worstAt),
                            d.outsideInner,
                            d.atRows);
                tested += d.under;
                outside += d.outside;
                atRows += d.atRows;
                inner += d.outsideInner;
                if (d.worst > worstOut)
                {
                    worstOut = d.worst;
                    worstAt  = d.worstAt;
                    worstDeg = pose.a[hinge].x;
                }
                // (a part worn alone: the other end on the skin; the worn row's ring still on its row)
                for (int alone = 0; alone < 2; alone++)
                {
                    if (!evalBridge(*s, j, bones, rig->numBones, alone == 0, alone == 1, P, N, nullptr))
                    {
                        bad++;
                        continue;
                    }
                    const int ring = alone == 0 ? 0 : br.rings - 1;
                    for (int c = 0; c < bridgeCols; c++)
                    {
                        glm::vec3 foot;
                        if (posedOf(feet[alone][c], bones, rig->numBones, foot))
                        {
                            worstAlone = za::max(worstAlone, glm::distance(foot, P[ring * ringVerts + c]));
                        }
                    }
                }
            }
            q_snprintf(what,
                       sizeof(what),
                       "%s %s: end rings on the plates' rows over %.0f..%.0f deg: furthest %.3f (rest %.3f; alone %.3f), %d bad",
                       model,
                       pieceNames[br.lower],
                       static_cast<double>(range.x),
                       static_cast<double>(range.y),
                       static_cast<double>(worstGap),
                       static_cast<double>(restGap),
                       static_cast<double>(worstAlone),
                       bad);
            check(bad == 0 && worstGap <= restGap + 0.02f && worstAlone <= restGap + 0.02f, what);
            q_snprintf(what,
                       sizeof(what),
                       "%s %s: skin under the leather: %d of %d samples out (furthest %.2f at ring %.2f of %d, %.0f deg), %d in the crease, %d at the rows (%d kept)",
                       model,
                       pieceNames[br.lower],
                       outside,
                       tested,
                       static_cast<double>(worstOut),
                       static_cast<double>(worstAt),
                       br.rings - 1,
                       static_cast<double>(worstDeg),
                       inner,
                       atRows,
                       br.numUnder);
            check(tested > 0 && outside == 0, what);
        }
        continuityCheck(src, *s, *rig, check);
        sweepCheck(model, *s, *rig, check);
        restCheck(model, *s, *rig, check);
    }
    // armour.txt's settings on the leather: the grunt's left knee's sleeve parts (the table's entries put back after).
    qmodel_t*    grunt = !only || !ZA_STRCMP(only, checked[0]) ? Mod_ForName(checked[0], false) : nullptr;
    const Shell* s     = grunt ? shellFor(grunt) : nullptr;
    if (s && s->bridges[KneeL].ok && s->bridges[KneeR].ok)
    {
        using namespace armourdata;
        (void)entry("grunt", PartThighSleeve, SideLeft, true);
        (void)entry("grunt", PartShinSleeve, SideLeft, true);
        Override*      tu   = entry("grunt", PartThighSleeve, SideLeft, false);
        Override*      tl   = entry("grunt", PartShinSleeve, SideLeft, false);
        const Override wasU = *tu, wasL = *tl;
        const za::U32  hashWas  = s->hash;
        const auto     ringMean = [](const Shell& sh, int j, int ring)
        {
            const Bridge& br = sh.bridges[j];
            glm::vec3     m{0.f};
            for (int c = 0; c < bridgeCols; c++)
            {
                m += at(sh.bridgeRestP, br.first + ring * ringVerts + c) / static_cast<float>(bridgeCols);
            }
            float r = 0.f;
            for (int c = 0; c < bridgeCols; c++)
            {
                r += glm::distance(at(sh.bridgeRestP, br.first + ring * ringVerts + c), m) / static_cast<float>(bridgeCols);
            }
            return r;
        };
        const int   midRing = s->bridges[KneeL].rings / 2, lastRing = s->bridges[KneeL].rings - 1;
        const float midWas[2] = {ringMean(*s, KneeL, midRing), ringMean(*s, KneeR, midRing)};
        const float endWas    = ringMean(*s, KneeL, 0) + ringMean(*s, KneeL, lastRing);
        // (leather "0" on the thigh's sleeve: that knee's leather gone, the other's kept)
        tu->v[Leather] = 0.f;
        tu->has |= 1u << Leather;
        changed();
        s = shellFor(grunt);
        q_snprintf(what,
                   sizeof(what),
                   "leather \"0\" on the left thigh's sleeve: the left knee's leather %s, the right's %s",
                   s && s->bridges[KneeL].ok ? "made" : "gone",
                   s && s->bridges[KneeR].ok ? "made" : "gone");
        check(s && !s->bridges[KneeL].ok && s->bridges[KneeR].ok, what);
        // (the taper: the thigh's sleeve 1 -> 1.4, the shin's 1.4 -> 0.7: the middle ring wider, the ends on their rows)
        *tu               = wasU;
        tu->v[TaperStart] = 1.f;
        tu->v[TaperEnd]   = 1.4f;
        tl->v[TaperStart] = 1.4f;
        tl->v[TaperEnd]   = 0.7f;
        tu->has |= (1u << TaperStart) | (1u << TaperEnd);
        tl->has |= (1u << TaperStart) | (1u << TaperEnd);
        changed();
        s                = shellFor(grunt);
        const float midL = s ? ringMean(*s, KneeL, midRing) / za::max(midWas[0], 1e-3f) : 0.f;
        const float midR = s ? ringMean(*s, KneeR, midRing) / za::max(midWas[1], 1e-3f) : 0.f;
        const float ends = s ? ringMean(*s, KneeL, 0) + ringMean(*s, KneeL, lastRing) - endWas : 1.f;
        q_snprintf(what,
                   sizeof(what),
                   "the left knee's leather taper: its middle ring %.3fx (about 1.4 wanted), the right's %.3fx (1), its ends moved %.4f (0)",
                   static_cast<double>(midL),
                   static_cast<double>(midR),
                   static_cast<double>(ends));
        check(s && midL > 1.25f && za::abs(midR - 1.f) < 0.01f && za::abs(ends) < 1e-3f, what);
        // (folds 1 on the shin's sleeve: the left knee's one fold, seven rings; the right's the global setting)
        *tu          = wasU;
        *tl          = wasL;
        tl->v[Folds] = 1.f;
        tl->has |= 1u << Folds;
        changed();
        s                = shellFor(grunt);
        const int global = za::clamp(static_cast<int>(vr_agarmor_folds.value + 0.5f), 0, bridgeMostFolds);
        q_snprintf(what,
                   sizeof(what),
                   "folds \"1\" on the left shin's sleeve: the left knee's folds %d in %d rings (1 in 7), the right's %d (%d)",
                   s ? s->bridges[KneeL].folds : -1,
                   s ? s->bridges[KneeL].rings : -1,
                   s ? s->bridges[KneeR].folds : -1,
                   global);
        check(s && s->bridges[KneeL].folds == 1 && s->bridges[KneeL].rings == 7 && s->bridges[KneeR].folds == global, what);
        // (the sleeve ends, archive/ROUND26.md "ogresleeves": the thigh's sleeve's start_offset up 2 moves the thigh's
        // end ring 2, the shin's not; its end_radius 1.5 the shin's end ring 1.5x (the shin's sleeve setting none); its
        // bulge 0 2 0 the middle ring; segments 4: five rings; the right knee as it was)
        const auto ringMid = [](const Shell& sh, int j, int ring)
        {
            glm::vec3 m{0.f};
            for (int c = 0; c < bridgeCols; c++)
            {
                m += at(sh.bridgeRestP, sh.bridges[j].first + ring * ringVerts + c) / static_cast<float>(bridgeCols);
            }
            return m;
        };
        *tu = wasU;
        *tl = wasL;
        changed();
        s                    = shellFor(grunt);
        const glm::vec3 top0 = s ? ringMid(*s, KneeL, 0) : glm::vec3{0.f},
                        low0 = s ? ringMid(*s, KneeL, lastRing) : glm::vec3{0.f};
        const glm::vec3 mid0 = s ? ringMid(*s, KneeL, midRing) : glm::vec3{0.f};
        const float lowR0 = s ? ringMean(*s, KneeL, lastRing) : 0.f, rightMid0 = s ? ringMean(*s, KneeR, midRing) : 0.f;
        tu->v[StartOffsetZ] = 2.f;
        tu->v[EndRadius]    = 1.5f;
        tu->has |= fieldBit(StartOffsetX) | fieldBit(StartOffsetY) | fieldBit(StartOffsetZ) | fieldBit(EndRadius);
        changed();
        s                    = shellFor(grunt);
        const float topMoved = s ? glm::distance(ringMid(*s, KneeL, 0), top0) : 0.f,
                    lowMoved = s ? glm::distance(ringMid(*s, KneeL, lastRing), low0) : 1.f;
        const float lowR     = s ? ringMean(*s, KneeL, lastRing) / za::max(lowR0, 1e-3f) : 0.f;
        q_snprintf(what,
                   sizeof(what),
                   "start_offset 0 0 2 and end_radius 1.5 on the left thigh's sleeve: the thigh's end moved %.3f (2), the shin's %.3f (0), "
                   "its ring %.3fx (1.5)",
                   static_cast<double>(topMoved),
                   static_cast<double>(lowMoved),
                   static_cast<double>(lowR));
        check(s && za::abs(topMoved - 2.f) < 0.01f && lowMoved < 0.01f && za::abs(lowR - 1.5f) < 0.01f, what);
        *tu             = wasU;
        tl->v[BulgeY]   = 2.f;
        tl->v[Segments] = 4.f;
        tl->has |= fieldBit(BulgeX) | fieldBit(BulgeY) | fieldBit(BulgeZ) | fieldBit(Segments);
        changed();
        s                    = shellFor(grunt);
        const int   rings    = s ? s->bridges[KneeL].rings : 0;
        const float bulged   = s ? glm::distance(ringMid(*s, KneeL, rings / 2), mid0) : 0.f;
        const float rightMid = s ? ringMean(*s, KneeR, midRing) / za::max(rightMid0, 1e-3f) : 0.f;
        q_snprintf(what,
                   sizeof(what),
                   "bulge 0 2 0 and segments 4 on the left shin's sleeve: %d rings (5), its middle ring moved %.3f (about 2), the right knee's %.4fx (1)",
                   rings,
                   static_cast<double>(bulged),
                   static_cast<double>(rightMid));
        check(s && rings == 5 && bulged > 1.5f && bulged < 2.5f && za::abs(rightMid - 1.f) < 1e-4f, what);
        *tu = wasU;
        *tl = wasL;
        changed();
        s = shellFor(grunt);
        check(s && s->hash == hashWas, "the leather's settings cleared: the same shell as before");
    }
    tally.verdict(testName);
}

} // namespace qvr::agarmor::detail
