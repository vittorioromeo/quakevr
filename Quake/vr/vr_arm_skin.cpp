#include "q_types.h"
#include "q_defs.h"
#include "gl_model.h"
#include "console.h"
#include "vr_arm_skin.hpp"
#include <glm/vec2.hpp>
#include "Zancle/Base/Strncmp.hpp"
#include "vr_arm_models.hpp"
#include "vr_asset_cache.hpp"
#include "vr_mdldequant.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sqrt.hpp"

namespace qvr::armskin
{
namespace
{
struct ArmSkins
{
    za::Vector<za::UniquePtr<Skin>> models;
    auto                            members()
    {
        return mem::list(models);
    }
};
mem::AssetCache<ArmSkins> cache{"arm skins", mem::ModelReload};
constexpr float wristBack = 0.34f; // the wrist: this share of the forearm bone's length back from its end (its hand)
constexpr float wristBand = 0.16f; // the wrist's: this share of the forearm's, mostly on the forearm's side
constexpr float jointIn  = 0.3f; // the shoulder's blend into the body: from this share of the upper arm above the joint
constexpr float jointOut = 0.3f; // ... to this share below it
constexpr float clavicleAt = 0.2f; // vr_agarms_clavicle: its pivot this share of the way from between the shoulders to its own
constexpr float handReach = 1.5f; // the hand's segment (wrist to the forearm bone's end) taken this far on (its fingers)
constexpr float armRadius = 0.7f; // an arm's vertex: within this share of its upper arm's length of its bones' lines
// vr_agarms_shoulder_skin: a vertex nearest an upper arm's bone that its frames move with the chest (the frames never
// raise the arms) is the arm's all the same if it is the top of the upper arm: from a little above its shoulder's joint
// to its middle (`along`: its share of the upper arm's length), not inside the joint towards the body (`out`: units out
// from the joint, away from the body; the chest's front and the flank under the armpit are further in).
[[nodiscard]] bool shoulderOwns(float along, float out, float Lu)
{
    return along >= -0.45f && along <= 0.45f && out >= -0.1f * Lu;
}
[[nodiscard]] float octPack(const glm::vec3& n0)
{
    glm::vec3 n = n0 / za::max(za::abs(n0.x) + za::abs(n0.y) + za::abs(n0.z), 1e-6f);
    glm::vec2 e{n.x, n.y};
    if (n.z < 0.f)
    {
        e = glm::vec2{(1.f - za::abs(n.y)) * (n.x >= 0.f ? 1.f : -1.f), (1.f - za::abs(n.x)) * (n.y >= 0.f ? 1.f : -1.f)};
    }
    const float a = za::floor((za::clamp(e.x, -1.f, 1.f) * 0.5f + 0.5f) * 4095.f + 0.5f);
    const float b = za::floor((za::clamp(e.y, -1.f, 1.f) * 0.5f + 0.5f) * 4095.f + 0.5f);
    return a * 4096.f + b;
}

[[nodiscard]] glm::vec3 restNormal(const aliashdr_t* hdr, int v)
{
    const auto* base = reinterpret_cast<const trivertx_t*>(reinterpret_cast<const byte*>(hdr) + hdr->vertexes);
    const int   n    = base[static_cast<za::SizeT>(v)].lightnormalindex;
    return n < NUMVERTEXNORMALS ? geom::vec(r_avertexnormals[n]) : glm::vec3{0.f, 0.f, 1.f};
}

} // namespace
za::Span<const za::UniquePtr<Skin>> skins()
{
    return {cache.models.data(), cache.models.size()};
}
// `model`'s skin, made once a model (null: none).
const Skin* skinOf(const qmodel_t* model, const aliashdr_t* hdr, const ragdoll::Rig& rig, const agarms::Spec& spec)
{
    for (const auto& existing : cache.models)
        if (existing->model == model)
            return existing->ok ? existing.get() : nullptr;
    // Keep addresses stable for queued pose jobs even when another model is encountered.
    cache.models.pushBack(za::makeUnique<Skin>());
    auto& m = *cache.models.back();
    m.model = model;
    m.kind  = spec.kind;
    mdldequant::prepare(model); // (its rest places as drawn: dequantised, whether or not it was uploaded yet)
    const int nv = hdr->numverts;
    if (rig.numVerts != nv || rig.numPoses != hdr->numposes || spec.chest < 0)
    {
        return nullptr;
    }
    for (int s = 0; s < 2; s++)
    {
        if (spec.upper[s] < 0 || spec.fore[s] < 0)
        {
            return nullptr;
        }
    }
    m.rest.resize(static_cast<za::SizeT>(nv));
    m.row.resize(static_cast<za::SizeT>(nv), glm::vec4{0.f});
    for (int v = 0; v < nv; v++)
    {
        m.rest[static_cast<za::SizeT>(v)] = mdldequant::modelVertex(hdr, 0, 0, 0.f, v);
    }
    const auto at0 = [&](int b, const glm::vec3& p) { return rigpose::apply(rigpose::key(rig, 0, b), p); };
    m.chest        = spec.chest;
    for (int s = 0; s < 2; s++)
    {
        m.foreBone[s] = spec.fore[s];
    }
    m.torsoSides = spec.torsoSides;
    m.torsoWide  = spec.torsoWide;
    m.twistShare = spec.twistShare;
    m.wristMore  = spec.wristMore;
    m.gunRear    = spec.gunRear;
    m.gunMuzzle  = spec.gunMuzzle;
    m.gunRot     = spec.gunRot;
    m.c0         = at0(m.chest, rig.bones[m.chest].pivot);
    m.c1         = at0(m.chest, rig.bones[m.chest].end);
    for (int s = 0; s < 2; s++)
    {
        Side& sd    = m.side[s];
        sd.S        = at0(spec.upper[s], rig.bones[spec.upper[s]].pivot);
        sd.E        = at0(spec.fore[s], rig.bones[spec.fore[s]].pivot);
        glm::vec3 H = at0(spec.fore[s], rig.bones[spec.fore[s]].end);
        sd.W        = sd.E + (H - sd.E) * (1.f - wristBack);
        // (the authored rig: its forearm ends at the wrist, its hand a bone of its own: the hand's end its end)
        for (int h = 0; rig.authored && h < rig.numBones; h++)
        {
            if (rig.bones[h].parent == spec.fore[s] && !ZA_STRNCMP(rig.bones[h].name, "hand", 4))
            {
                sd.W = H;
                H    = at0(h, rig.bones[h].end);
            }
        }
        sd.end = H;
        sd.Lu  = glm::length(sd.E - sd.S);
        sd.Lf  = glm::length(sd.W - sd.E);
        if (sd.Lu < 1.f || sd.Lf < 1.f)
        {
            return nullptr;
        }
        sd.hinge = norm(glm::cross(sd.E - sd.S, sd.W - sd.E), glm::vec3{0.f, s == 0 ? -1.f : 1.f, 0.f});
        m.torso += 0.5f * 0.75f * segmentDistance(sd.S, m.c0, m.c1);
    }
    // How far vertex v strays from bone b's rigid motion over the frames (root mean square, units).
    za::Vector<rigpose::Rigid> fromRest(static_cast<za::SizeT>(rig.numPoses * rig.numBones));
    for (int p = 0; p < rig.numPoses; p++)
    {
        for (int b = 0; b < rig.numBones; b++)
        {
            fromRest[static_cast<za::SizeT>(p * rig.numBones + b)] = compose(rigpose::key(rig, p, b),
                                                                             inverse(rigpose::key(rig, 0, b)));
        }
    }
    const auto motionMiss = [&](int v, int b)
    {
        float sum = 0.f;
        for (int p = 0; p < rig.numPoses; p++)
        {
            const glm::vec3 d = rigpose::apply(fromRest[static_cast<za::SizeT>(p * rig.numBones + b)],
                                               m.rest[static_cast<za::SizeT>(v)]) -
                                mdldequant::modelVertex(hdr, p, p, 0.f, v);
            sum += glm::dot(d, d);
        }
        return za::sqrt(sum / static_cast<float>(za::max(rig.numPoses, 1)));
    };
    // Each vertex: the nearest of the rig's bones' lines (rest); an arm's if its upper arm's or forearm's (its hand's
    // line taken on past the forearm bone's end, its fingers) within reach of it and moving with it.
    za::Vector<za::I8> sideOf(static_cast<za::SizeT>(nv), static_cast<za::I8>(-1));
    m.why.resize(static_cast<za::SizeT>(nv), glm::vec4{-1.f, -9.f, 0.f, 0.f});
    for (int v = 0; v < nv; v++)
    {
        if (spec.isGun && spec.isGun(spec.row, v))
        {
            continue;
        }
        const glm::vec3& p        = m.rest[static_cast<za::SizeT>(v)];
        float            best     = 1e30f;
        int              bestBone = -1;
        for (int b = 0; b < rig.numBones; b++)
        {
            if (rig.bones[b].joint == ragdoll::Joint::Loose)
            {
                continue;
            }
            glm::vec3 a = at0(b, rig.bones[b].pivot), e = at0(b, rig.bones[b].end);
            for (int s = 0; s < 2; s++)
            {
                if (b == spec.fore[s] && !rig.authored) // (the authored rig's hand: a bone of its own)
                {
                    e = a + (e - a) * (1.f + wristBack * (handReach - 1.f));
                }
            }
            const float d = segmentDistance(p, a, e);
            if (d < best)
            {
                best     = d;
                bestBone = b;
                // (the authored rig's hand: its forearm's here, as the derived rigs' hands are on their forearms)
                const int par = rig.bones[b].parent;
                if (rig.authored && par >= 0 && (par == spec.fore[0] || par == spec.fore[1]) &&
                    !ZA_STRNCMP(rig.bones[b].name, "hand", 4))
                {
                    bestBone = par;
                }
            }
        }
        for (int s = 0; s < 2; s++)
        {
            // Nearest to that arm's lines and close to them, and moving with that arm through the frames clearly more
            // than with the chest (the rest pose's arms touch the body: the chest's front by a hanging upper arm, the
            // flank by a bent elbow lie as near them, but stay with the chest).
            const bool nearest = bestBone == spec.upper[s] || bestBone == spec.fore[s];
            glm::vec4& why     = m.why[static_cast<za::SizeT>(v)];
            why.x              = static_cast<float>(bestBone);
            if (!nearest || best > 1.4f * armRadius * m.side[s].Lu)
            {
                continue;
            }
            const Side& sd    = m.side[s];
            const float along = glm::dot(p - sd.S, sd.E - sd.S) / (sd.Lu * sd.Lu);
            const float out   = (p.y - sd.S.y) * (s == 0 ? -1.f : 1.f);
            float       onArm = za::min(motionMiss(v, spec.upper[s]), motionMiss(v, spec.fore[s]));
            // (the authored rig's hand a bone of its own: its fist moves with it, not its forearm; the enforcer's long
            // gauntlet past its short forearm was the body's, its grip 5 units back in the fist)
            for (int h = 0; rig.authored && h < rig.numBones; h++)
            {
                if (rig.bones[h].parent == spec.fore[s] && !ZA_STRNCMP(rig.bones[h].name, "hand", 4))
                {
                    onArm = za::min(onArm, motionMiss(v, h));
                }
            }
            const float onChest = motionMiss(v, spec.chest);
            why.y               = along;
            why.z               = out;
            why.w               = onArm / za::max(onChest, 1e-4f);
            if (onArm < 0.7f * onChest)
            {
                sideOf[static_cast<za::SizeT>(v)] = static_cast<za::I8>(s);
            }
            else if (bestBone == spec.upper[s] && shoulderOwns(along, out, sd.Lu))
            {
                // (vr_agarms_shoulder_skin: the top of the upper arm, its deltoid or pauldron, the arm's though its
                // frames move it with the chest: the frames never raise the arm, the posed arm does)
                sideOf[static_cast<za::SizeT>(v)] = static_cast<za::I8>(s);
            }
        }
    }
    // An arm's vertex none of whose neighbours is its arm's (a stray), or a body's all of whose are: the other's.
    {
        const auto* desc0 = reinterpret_cast<const aliasmesh_t*>(reinterpret_cast<const byte*>(hdr) + hdr->meshdesc);
        const auto* idx0  = reinterpret_cast<const unsigned short*>(reinterpret_cast<const byte*>(hdr) + hdr->indexes);
        za::Vector<int>    same(static_cast<za::SizeT>(nv), 0), other(static_cast<za::SizeT>(nv), 0);
        za::Vector<za::I8> otherSide(static_cast<za::SizeT>(nv), static_cast<za::I8>(-1));
        for (int i = 0; i + 2 < hdr->numindexes; i += 3)
        {
            int c[3];
            for (int k = 0; k < 3; k++)
            {
                c[k] = za::clamp(static_cast<int>(desc0[idx0[i + k]].vertindex), 0, nv - 1);
            }
            for (int k = 0; k < 3; k++)
            {
                for (int j = 1; j < 3; j++)
                {
                    const int a = c[k], b = c[(k + j) % 3];
                    if (sideOf[static_cast<za::SizeT>(a)] == sideOf[static_cast<za::SizeT>(b)])
                    {
                        same[static_cast<za::SizeT>(a)]++;
                    }
                    else
                    {
                        other[static_cast<za::SizeT>(a)]++;
                        otherSide[static_cast<za::SizeT>(a)] = sideOf[static_cast<za::SizeT>(b)];
                    }
                }
            }
        }
        for (int v = 0; v < nv; v++)
        {
            if (same[static_cast<za::SizeT>(v)] == 0 && other[static_cast<za::SizeT>(v)] > 0 &&
                !(spec.isGun && spec.isGun(spec.row, v)))
            {
                sideOf[static_cast<za::SizeT>(v)] = otherSide[static_cast<za::SizeT>(v)];
            }
        }
    }
    // Each arm vertex's place along its chain (shoulder 0 .. the hand's end), its bones' weights.
    int       handCount[2][ragdoll::maxBones] = {};
    glm::vec3 handMid[2]                      = {glm::vec3{0.f}, glm::vec3{0.f}};
    for (int v = 0; v < nv; v++)
    {
        const int  s   = sideOf[static_cast<za::SizeT>(v)];
        glm::vec4& row = m.row[static_cast<za::SizeT>(v)];
        row.z          = agarms::packedNormal(hdr, v);
        if (s < 0)
        {
            row.x = 0.f;
            row.y = 1.f;
            continue;
        }
        Side&            sd      = m.side[s];
        const glm::vec3& p       = m.rest[static_cast<za::SizeT>(v)];
        const glm::vec3  handEnd = sd.W + (sd.end - sd.W) * handReach;
        float            tU = 0.f, tF = 0.f, tH = 0.f;
        const float      dU    = segmentDistance(p, sd.S, sd.E, &tU);
        const float      dF    = segmentDistance(p, sd.E, sd.W, &tF);
        const float      dH    = segmentDistance(p, sd.W, handEnd, &tH);
        const float      Lh    = glm::length(handEnd - sd.W);
        float            along = 0.f; // along the chain (units from the shoulder)
        if (dU <= dF && dU <= dH)
        {
            along = glm::dot(p - sd.S, sd.E - sd.S) / sd.Lu; // (unclamped at the shoulder: the body's blend)
            along = za::min(along, sd.Lu);
        }
        else if (dF <= dH)
        {
            along = sd.Lu + tF * sd.Lf;
        }
        else
        {
            along = sd.Lu + sd.Lf + tH * Lh;
        }
        // The elbow: by how near the vertex is to each bone's line (the inside of the rest pose's bent elbow, a web
        // from the forearm to the upper arm, halfway: it opens out evenly as the arm straightens).
        const float bW = wristBand * sd.Lf;
        const float u4 = za::max(dU, 0.2f) * za::max(dU, 0.2f), f4 = za::max(dF, 0.2f) * za::max(dF, 0.2f);
        const float wF = (u4 * u4) / (u4 * u4 + f4 * f4);
        const float wH = geom::smoothstep(sd.Lu + sd.Lf - 1.4f * bW, sd.Lu + sd.Lf + 0.4f * bW, along, 1e-4f);
        // (vr_agarms_shoulder_skin: none of the forearm's turn on the upper arm's top half: a vertex with any is drawn by
        // the elbow's blend, its share of the body moved straight towards the chest, and an arm raised folded the
        // shoulder's skin flat; the shoulder's blend turns it about the joint)
        const float c = wH > 0.f ? 1.f + wH : wF * geom::smoothstep(0.45f * sd.Lu, 0.75f * sd.Lu, along, 1e-4f);
        row.x         = 1.f + static_cast<float>(s) * 4.f + za::min(c, 2.f);
        // (vr_agarms_shoulder_skin: blended into the body about the joint itself, not over the upper arm's top half)
        row.y = 1.f - geom::smoothstep(-jointIn * sd.Lu, jointOut * sd.Lu, along, 1e-4f);
        sd.verts.pushBack(v);
        if (wH >= 1.f)
        {
            sd.hand.pushBack(v);
            handMid[s] += p;
            handCount[s][za::clamp(static_cast<int>(rig.vertBone[static_cast<za::SizeT>(v)]), 0, ragdoll::maxBones - 1)]++;
        }
    }
    // The shoulder's seam with the body smoothed: an upper arm's vertex takes a share of the body from its neighbours
    // (three rounds), so the skin between the arm and the chest stretches over a few edges, not one.
    {
        const auto* desc1 = reinterpret_cast<const aliasmesh_t*>(reinterpret_cast<const byte*>(hdr) + hdr->meshdesc);
        const auto* idx1  = reinterpret_cast<const unsigned short*>(reinterpret_cast<const byte*>(hdr) + hdr->indexes);
        za::Vector<float> sum(static_cast<za::SizeT>(nv)), next(static_cast<za::SizeT>(nv));
        za::Vector<int>   count(static_cast<za::SizeT>(nv));
        for (int round = 0; round < 3; round++)
        {
            for (int v = 0; v < nv; v++)
            {
                sum[static_cast<za::SizeT>(v)]   = 0.f;
                count[static_cast<za::SizeT>(v)] = 0;
            }
            for (int i = 0; i + 2 < hdr->numindexes; i += 3)
            {
                int c[3];
                for (int k = 0; k < 3; k++)
                {
                    c[k] = za::clamp(static_cast<int>(desc1[idx1[i + k]].vertindex), 0, nv - 1);
                }
                for (int k = 0; k < 3; k++)
                {
                    for (int j = 1; j < 3; j++)
                    {
                        sum[static_cast<za::SizeT>(c[k])] += m.row[static_cast<za::SizeT>(c[(k + j) % 3])].y;
                        count[static_cast<za::SizeT>(c[k])]++;
                    }
                }
            }
            for (int v = 0; v < nv; v++)
            {
                const glm::vec4& row      = m.row[static_cast<za::SizeT>(v)];
                const float      c        = row.x - 1.f - 4.f * za::floor((row.x - 1.f) * 0.25f);
                const bool       shoulder = row.x > 0.5f && c < 0.5f;
                next[static_cast<za::SizeT>(v)] = shoulder && count[static_cast<za::SizeT>(v)] > 0
                                                      ? za::max(row.y,
                                                                0.5f * row.y + 0.5f * sum[static_cast<za::SizeT>(v)] /
                                                                                   static_cast<float>(
                                                                                       count[static_cast<za::SizeT>(v)]))
                                                      : row.y;
            }
            for (int v = 0; v < nv; v++)
            {
                m.row[static_cast<za::SizeT>(v)].y = next[static_cast<za::SizeT>(v)];
            }
        }
    }
    // The body about the arms off its frames: the frames move the shoulders and the chest's sides with the animation's
    // arms (a run's swing, a pain's flail), which the posed arms no longer follow. The arms' vertices and the body's
    // within three rings of them take the chest's motion instead (all of it next to the arm, fading out), the rest the
    // frames'. Packed in the row's y with the body's share: 2 * round(frame share * 1000) + body share.
    {
        const auto* desc2 = reinterpret_cast<const aliasmesh_t*>(reinterpret_cast<const byte*>(hdr) + hdr->meshdesc);
        const auto* idx2  = reinterpret_cast<const unsigned short*>(reinterpret_cast<const byte*>(hdr) + hdr->indexes);
        za::Vector<za::I8> ring(static_cast<za::SizeT>(nv), static_cast<za::I8>(99));
        za::Vector<za::I8> ringSide(static_cast<za::SizeT>(nv), static_cast<za::I8>(-1));
        za::Vector<float>  contact(static_cast<za::SizeT>(nv), 0.f), contactCode(static_cast<za::SizeT>(nv), 0.f);
        for (int v = 0; v < nv; v++)
        {
            if (sideOf[static_cast<za::SizeT>(v)] >= 0)
            {
                ring[static_cast<za::SizeT>(v)]     = 0;
                ringSide[static_cast<za::SizeT>(v)] = sideOf[static_cast<za::SizeT>(v)];
            }
        }
        for (int r = 1; r <= 3; r++)
        {
            for (int i = 0; i + 2 < hdr->numindexes; i += 3)
            {
                int c[3];
                for (int k = 0; k < 3; k++)
                {
                    c[k] = za::clamp(static_cast<int>(desc2[idx2[i + k]].vertindex), 0, nv - 1);
                }
                for (int k = 0; k < 3; k++)
                {
                    for (int j = 1; j < 3; j++)
                    {
                        const za::SizeT a = static_cast<za::SizeT>(c[k]), b = static_cast<za::SizeT>(c[(k + j) % 3]);
                        if (ring[b] == r - 1 && ring[a] > r && !(spec.isGun && spec.isGun(spec.row, c[k])))
                        {
                            ring[a]     = static_cast<za::I8>(r);
                            ringSide[a] = ringSide[b];
                        }
                        // (a body's vertex the rest pose's elbow or forearm touches: half on that arm's place there,
                        // the web from the arm to the body stretched over two edges, not one)
                        const glm::vec4& rb = m.row[b];
                        const float      cb = rb.x - 1.f - 4.f * za::floor((rb.x - 1.f) * 0.25f);
                        if (r == 1 && ring[a] == 1 && ring[b] == 0 && rb.x > 0.5f && cb >= 0.3f && cb > contact[a])
                        {
                            contact[a]     = cb;
                            contactCode[a] = rb.x;
                        }
                    }
                }
            }
        }
        constexpr float ringFrame[4] = {0.f, 0.f, 0.35f, 0.7f};
        for (int v = 0; v < nv; v++)
        {
            glm::vec4& row = m.row[static_cast<za::SizeT>(v)];
            const int  r   = ring[static_cast<za::SizeT>(v)];
            if (r > 3)
            {
                continue;
            }
            if (r > 0)
            {
                row.x = 1.f + static_cast<float>(ringSide[static_cast<za::SizeT>(v)]) *
                                  4.f; // (its side's upper arm: all body)
                row.y = 1.f;
                if (contact[static_cast<za::SizeT>(v)] > 0.f)
                {
                    row.x = contactCode[static_cast<za::SizeT>(v)];
                    row.y = 0.5f;
                }
            }
            row.y = 2.f * za::floor(ringFrame[r] * 1000.f + 0.5f) + row.y;
        }
    }
    // The clavicles (vr_agarms_clavicle): each pivots near the neck, a little way from between the shoulders towards
    // its own; the shoulder's top (the arm's vertices about the joint and the body's next to them, above the armpit) is
    // carried by it by a share (packed in restRows' w), all of it at the joint, none an upper arm's length off.
    m.clav.resize(static_cast<za::SizeT>(nv), 0.f);
    const glm::vec3 between = (m.side[0].S + m.side[1].S) * 0.5f;
    for (int s = 0; s < 2; s++)
    {
        Side& sd   = m.side[s];
        sd.K       = between + (sd.S - between) * clavicleAt;
        float rSum = 0.f;
        int   rN   = 0;
        for (const int v : sd.verts)
        {
            const glm::vec3& p = m.rest[static_cast<za::SizeT>(v)];
            float            t = 0.f;
            const float      d = segmentDistance(p, sd.S, sd.E, &t);
            // (xbowelbow: the upper arm's own skin, not a forearm or hand folded back beside it: a rest arm bent
            // sharply, AD's crossbow knight's right, had its forearm's vertices measured as the upper arm's,
            // radius 10.3 units for 2.6, and the natural solve's skin cost held its elbow far up whatever its pole)
            if (t > 0.5f && t < 0.9f && d <= segmentDistance(p, sd.E, sd.W))
            {
                rSum += d;
                rN++;
            }
            if (t > 0.25f && bodyShare(m.row[static_cast<za::SizeT>(v)]) < 0.5f &&
                m.row[static_cast<za::SizeT>(v)].x - 1.f - 4.f * static_cast<float>(s) < 1.f)
            {
                sd.upper.pushBack(v);
            }
        }
        sd.armR = rN > 0 ? rSum / static_cast<float>(rN) : 0.3f * sd.Lu;
        // (the inner side: the upper arm's vertices nearest the chest's line, at most 8)
        za::Vector<int> byIn = sd.upper;
        for (za::SizeT i = 0; i < byIn.size(); i++)
        {
            for (za::SizeT j = i + 1; j < byIn.size(); j++)
            {
                if (segmentDistance(m.rest[static_cast<za::SizeT>(byIn[j])], m.c0, m.c1) <
                    segmentDistance(m.rest[static_cast<za::SizeT>(byIn[i])], m.c0, m.c1))
                {
                    const int t = byIn[i];
                    byIn[i]     = byIn[j];
                    byIn[j]     = t;
                }
            }
        }
        for (za::SizeT i = 0; i < byIn.size() && i < 8; i++)
        {
            sd.upperIn.pushBack(byIn[i]);
        }
    }
    {
        for (int v = 0; v < nv; v++)
        {
            const glm::vec4& row = m.row[static_cast<za::SizeT>(v)];
            if (row.x < 0.5f || row.x > 8.5f)
            {
                continue;
            }
            const int   s = za::clamp(static_cast<int>(za::floor((row.x - 1.f) * 0.25f)), 0, 1);
            const float c = row.x - 1.f - 4.f * static_cast<float>(s);
            if (c >= 1.f) // (the forearm's and the hand's: on the arm)
            {
                continue;
            }
            const Side&      sd = m.side[s];
            const glm::vec3& p  = m.rest[static_cast<za::SizeT>(v)];
            const glm::vec3  ks = sd.S - sd.K;
            const float      t  = glm::dot(p - sd.K, ks) / za::max(glm::dot(ks, ks), 1e-4f);
            m.clav[static_cast<za::SizeT>(v)] = (1.f -
                                                 geom::smoothstep(0.5f * sd.Lu, 1.f * sd.Lu, glm::length(p - sd.S), 1e-4f)) *
                                                geom::smoothstep(-0.2f, 0.6f, t, 1e-4f) *
                                                geom::smoothstep(sd.S.z - 0.6f * sd.Lu, sd.S.z - 0.2f * sd.Lu, p.z, 1e-4f);
        }
    }
    for (int s = 0; s < 2; s++)
    {
        Side& sd = m.side[s];
        if (sd.hand.size() < 3 || sd.verts.size() < 12)
        {
            Con_Printf("agarms: %s: its %s arm not found (%d vertices, hand %d)\n",
                       model->name,
                       s == 0 ? "right" : "left",
                       static_cast<int>(sd.verts.size()),
                       static_cast<int>(sd.hand.size()));
            return nullptr;
        }
        sd.grip.pos = handMid[s] / static_cast<float>(sd.hand.size());
        sd.grip.rot = spec.gripRot[s];
        sd.handBone = 0;
        for (int b = 1; b < ragdoll::maxBones; b++)
        {
            sd.handBone = handCount[s][b] > handCount[s][sd.handBone] ? b : sd.handBone;
        }
        // Its parts by the chain its skin weighs each vertex on (row.x's c: 0 the upper arm, 1 the forearm, 2 the
        // hand), not by the ragdoll rig's bones: a rig with no hand bone has its hand on its forearm's bone, whose
        // parent is the upper arm (the cyan hull took the biceps: his note 2026-11-01 18:02).
        for (const int v : sd.verts)
        {
            const float c = m.row[static_cast<za::SizeT>(v)].x - 1.f - 4.f * static_cast<float>(s);
            if (c >= 1.5f)
            {
                sd.part[0].pushBack(v);
            }
            if (c > 0.5f && c < 2.f)
            {
                sd.part[1].pushBack(v);
            }
            else if (c >= 0.f && c < 0.25f)
            {
                sd.part[2].pushBack(v);
            }
        }
    }
    // The arms' edges (the stretch measured), the anchor.
    const auto* desc   = reinterpret_cast<const aliasmesh_t*>(reinterpret_cast<const byte*>(hdr) + hdr->meshdesc);
    const auto* idx    = reinterpret_cast<const unsigned short*>(reinterpret_cast<const byte*>(hdr) + hdr->indexes);
    const auto  corner = [&](int i) { return za::clamp(static_cast<int>(desc[idx[i]].vertindex), 0, nv - 1); };
    for (int i = 0; i + 2 < hdr->numindexes; i += 3)
    {
        for (int k = 0; k < 3; k++)
        {
            const int u = corner(i + k), w = corner(i + (k + 1) % 3);
            const int su = sideOf[static_cast<za::SizeT>(u)], sw = sideOf[static_cast<za::SizeT>(w)];
            // (an arm's edges, and those from it to the body: a flap pulled off the body shows there)
            const int es = su >= 0 ? su : sw;
            if (u < w && es >= 0 && (su == es || su < 0) && (sw == es || sw < 0))
            {
                m.side[es].edges.pushBack(u);
                m.side[es].edges.pushBack(w);
            }
        }
    }
    // (the shoulder's edges: those within an upper arm's length of its joint, both ends on its arm's skin or the body
    // carried by the chest by it, where the CPU's copy is RigArm's)
    const auto sideCode = [&](int v)
    {
        const glm::vec4& r = m.row[static_cast<za::SizeT>(v)];
        return r.x > 0.5f && r.x < 8.5f && r.y < 1.5f
                   ? za::clamp(static_cast<int>(za::floor((r.x - 1.f) * 0.25f)), 0, 1)
                   : -1;
    };
    for (int i = 0; i + 2 < hdr->numindexes; i += 3)
    {
        for (int k = 0; k < 3; k++)
        {
            const int u = corner(i + k), w = corner(i + (k + 1) % 3);
            const int s = sideCode(u) == sideCode(w) ? sideCode(u) : -1;
            if (u >= w || s < 0)
            {
                continue;
            }
            // (its cap: above the armpit and out from the joint; the armpit's web stretches as an arm rises, as it should)
            const Side& sd  = m.side[s];
            const auto  cap = [&](int v)
            {
                const glm::vec3& p = m.rest[static_cast<za::SizeT>(v)];
                return glm::length(p - sd.S) < sd.Lu && p.z > sd.S.z - 0.35f * sd.Lu &&
                       (p.y - sd.S.y) * (s == 0 ? -1.f : 1.f) > -0.1f * sd.Lu;
            };
            if (cap(u) && cap(w))
            {
                m.side[s].shEdges.pushBack(u);
                m.side[s].shEdges.pushBack(w);
            }
        }
    }
    const glm::vec3 mid   = (m.side[0].S + m.side[1].S) * 0.5f;
    float           bestA = 1e30f;
    for (int v = 0; v < nv; v++)
    {
        if (sideOf[static_cast<za::SizeT>(v)] >= 0 || (spec.isGun && spec.isGun(spec.row, v)) ||
            rig.vertBone[static_cast<za::SizeT>(v)] != m.chest)
        {
            continue;
        }
        const float d = glm::length(m.rest[static_cast<za::SizeT>(v)] - mid);
        if (d < bestA)
        {
            bestA    = d;
            m.anchor = v;
        }
    }
    m.ok = true;
    return &m;
}


// On a dedicated host there may never be a render upload to prepare this model.
static const Skin* bindings(const qmodel_t* model, const aliashdr_t* hdr = nullptr, const ragdoll::Rig* rig = nullptr)
{
    if (!model || model->needload)
        return nullptr;
    for (const auto& item : cache.models)
        if (item->model == model)
            return item->ok ? item.get() : nullptr;
    const auto* row = hitreact_detail::armedRigOf(model);
    if (!row)
        return nullptr;
    auto* src = const_cast<qmodel_t*>(model);
    if (!rig)
        rig = ragdoll::rigFor(src);
    if (!rig)
        return nullptr;
    if (!hdr)
    {
        mdldequant::prepare(model);
        hdr = static_cast<const aliashdr_t*>(Mod_Extradata(src));
    }
    agarms::Spec spec{};
    if (!hdr || hdr->poseverttype != aliashdr_t::PV_QUAKE1 || !hitreact_detail::specOf(*row, *rig, hdr, spec))
        return nullptr;
    return skinOf(model, hdr, *rig, spec);
}
} // namespace qvr::armskin
namespace qvr::agarms
{
float packedNormal(const aliashdr_t* hdr, int v)
{
    return armskin::octPack(armskin::restNormal(hdr, v));
}
RestRows restRows(const qmodel_t* model, const aliashdr_t* hdr, const ragdoll::Rig& rig)
{
    const auto* skin = armskin::bindings(model, hdr, &rig);
    if (!skin)
        return {};
    return {{skin->row.data(), skin->row.size()}, {skin->clav.data(), skin->clav.size()}};
}

bool ragdollGrip(const qmodel_t* model, int side, rigpose::Rigid& grip, int& bone)
{
    const auto* skin = armskin::bindings(model);
    if (!skin || side < 0 || side > 1)
        return false;
    grip = skin->side[side].grip;
    bone = skin->side[side].handBone;
    return true;
}
bool armPart(const qmodel_t* model, int side, int part, const za::Vector<int>*& verts)
{
    const auto* skin = armskin::bindings(model);
    if (!skin || side < 0 || side > 1 || part < 0 || part >= 3)
        return false;
    verts = &skin->side[side].part[part];
    return true;
}
bool handSkin(const qmodel_t*               model,
              int                           side,
              const za::Vector<int>*&       verts,
              const za::Vector<glm::vec3>*& rest,
              rigpose::Rigid&               grip)
{
    const auto* skin = armskin::bindings(model);
    if (!skin || side < 0 || side > 1)
        return false;
    verts = &skin->side[side].hand;
    rest  = &skin->rest;
    grip  = skin->side[side].grip;
    return true;
}
} // namespace qvr::agarms
