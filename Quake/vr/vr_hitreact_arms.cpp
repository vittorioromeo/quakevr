// vr_hitreact_arms.cpp -- the armed monsters' arm poses (QVR_SVC_ARMPOSE) placed on their drawn bodies: the slots,
// the drawn poses, the targets and the weapon's turn, the strike's body turn, the fit of a rigid motion, an armed rig's
// spec for vr_agarms. Moved out of vr_hitreact.cpp (see vr_hitreact.hpp); what they share is vr_hitreact_internal.hpp.

#include "q_types.h"
#include <glm/vec3.hpp>
#include <glm/mat3x3.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/matrix.hpp>
#include <glm/gtc/quaternion.hpp>
#include "q_limits.h"
#include "mathlib.h"
#include "protocol.h"
#include "console.h"
#include "render.h"
#include "client.h"
#include "gl_model.h"
#include "host.h"
#include "Zancle/Base/GetArraySize.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Exp.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/Math/Sqrt.hpp"
#include "vr_engine_render.hpp"
#include "vr_agarms.hpp"
#include "vr_animsmooth.hpp"
#include "vr_client.hpp"
#include "vr_geom.hpp"
#include "vr_mdldequant.hpp"
#include "vr_ragdoll.hpp"
#include "vr_rigpose.hpp"
#include "vr_hitreact_internal.hpp"
#include "vr_mem.hpp"
#include "glm/fwd.hpp"
#include "tunables/vr_tunables_agrunt.hpp"
#include "cvars/vr_cvars_agrunt.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Remainder.hpp"

namespace hitreact_detail
{

constexpr float lookEase = 0.1f, lookFollow = 0.05f; // s: a head's look taken up or let go, its way followed (headLook)

ArmPoses      armPoses;
ArmSeen       armSeen[maxArmPoses];   // seat-shared: a report's record by arm pose slot, like armPoses
ArmShared     armShared[maxArmPoses]; // seat-shared: the frame's pose shared by the seats, like armPoses
ArmShareCount armShareCount;          // seat-shared: ... its counts (vr_agarms_seat_test)

// The client's state cleared (a map, a load, a disconnect: cl_entities and cl.mtime start over): the armed humanoids'
// arm poses forgotten. Kept by entity number, the next map's entity of that number found the old one's slot (its
// matching ent first, whatever its time) and eased from the old pose (testdebt: agrunt 74 in a batch). Their weapons as
// drawn too: with a full list of the last map's later times, each one noted was the stalest to the next, which took it.
void forgetArmPoses()
{
    armPoses = ArmPoses{};
    for (int i = 0; i < maxArmPoses; i++)
    {
        armSeen[i]   = ArmSeen{};
        armShared[i] = ArmShared{};
    }
    forgetDrawnTurns();
}
qvr::mem::Reset armPosesClientStateReset{"hitreact arm poses", // seat-shared: a registration
                                         qvr::mem::ResetEvent::ClientWorld,
                                         qvr::mem::ResetPhase::State,
                                         &forgetArmPoses};

} // namespace hitreact_detail

namespace hitreact_detail
{

[[nodiscard]] ArmPose* armPoseOf(int ent, bool make)
{
    ArmPose* free = nullptr;
    // (vr_agrunt_armpose_slots: the test's cap on the slots used, 0 all)
    const int cap = static_cast<int>(vr_agrunt_armpose_slots.value);
    const int n   = cap > 0 && cap < maxArmPoses ? cap : maxArmPoses;
    for (int i = 0; i < n; i++)
    {
        ArmPose& s = armPoses.slots[i];
        if (s.ent == ent)
        {
            return &s;
        }
        if (!free && (s.ent == 0 || s.cur.t < cl.mtime[0] - armPoseStale || s.cur.t > cl.mtime[0] + 1.0))
        {
            free = &s;
        }
    }
    // Every slot taken (a map with more armed humanoids than slots, all posed every few frames: ad_crucial's ~100, none
    // ever stale): one drawn now (sent in this message's packet: the entities come before the broadcast datagram) takes
    // the slot of one not drawn, the longest posed ago; never one drawn now. (Before, the first 64 in the server's
    // order kept the slots and the rest were drawn with their arms as the frames have them, their weapons placed
    // without them: his notes of 2026-11-23, an enforcer's arms stuck in one pose after a load.)
    const auto drawn = [](int n) { return n > 0 && n < cl.num_entities && cl_entities[n].msgtime == cl.mtime[0]; };
    if (make && !free && drawn(ent))
    {
        for (int i = 0; i < n; i++)
        {
            ArmPose& s = armPoses.slots[i];
            if (!drawn(s.ent) && (!free || s.cur.t < free->cur.t))
            {
                free = &s;
            }
        }
        armPoses.evicted += free ? 1 : 0;
    }
    if (make && !free && drawn(ent))
    {
        armPoses.dropped++; // (a drawn one unposed: vr_agrunt_armpose_check fails on it)
    }
    if (!make || !free)
    {
        return nullptr;
    }
    *free     = ArmPose{};
    free->ent = ent;
    return free;
}
} // namespace hitreact_detail

namespace
{

[[nodiscard]] glm::vec3 nlerp(const glm::vec3& a, const glm::vec3& b, float t)
{
    const glm::vec3 m = a + (b - a) * t;
    return glm::length(m) > 1e-4f ? glm::normalize(m) : b;
}
} // namespace

namespace hitreact_detail
{

// The poses it is drawn between now: R_SetupAliasFrame's lerp read without changing it (a frame begun this frame: the
// pose it leaves, as it will be drawn).
void drawnPoses(const entity_t* e, const aliashdr_t* hdr, int& pose1, int& pose2, float& blend)
{
    const int frame   = (e->frame >= 0 && e->frame < hdr->numframes) ? e->frame : 0;
    int       posenum = hdr->frames[frame].firstpose;
    if (hdr->frames[frame].numposes > 1)
    {
        posenum += static_cast<int>(cl.time / hdr->frames[frame].interval) % hdr->frames[frame].numposes;
    }
    const bool valid = e->currentpose >= 0 && e->currentpose < hdr->numposes && e->previouspose >= 0 &&
                       e->previouspose < hdr->numposes;
    if (!valid || e->currentpose != posenum || !r_lerpmodels.value)
    {
        pose1 = pose2 = valid ? e->currentpose : posenum;
        blend         = 0.f;
        return;
    }
    pose1 = e->previouspose;
    pose2 = e->currentpose;
    blend = za::clamp(static_cast<float>(cl.time - e->lerpstart) / za::max(e->lerptime, 1e-3f), 0.f, 1.f);
}

// The entity angles (a model's pitch) that turn a weapon model's forward to `fw` and its up to `up` (QC VR_AxeStick_Angles).
[[nodiscard]] glm::vec3 weaponAngles(const glm::vec3& fw, const glm::vec3& up)
{
    vec3_t a, f, r, u;
    a[YAW]   = za::atan2(fw.y, fw.x) * (180.f / 3.14159265f);
    a[PITCH] = -za::atan2(fw.z, za::sqrt(fw.x * fw.x + fw.y * fw.y)) * (180.f / 3.14159265f);
    a[ROLL]  = 0.f;
    AngleVectors(a, f, r, u);
    const glm::vec3 u0{u[0], u[1], u[2]};
    const float     roll = za::atan2(glm::dot(glm::cross(u0, up), fw), glm::dot(u0, up)) * (180.f / 3.14159265f);
    a[ROLL]              = roll;
    AngleVectors(a, f, r, u);
    if (glm::dot(geom::vec(u), up) < 0.999f)
    {
        a[ROLL] = -roll;
    }
    return {-a[PITCH], a[YAW], a[ROLL]};
}

[[nodiscard]] glm::vec3 turnYaw(float yawDeg, const glm::vec3& d)
{
    const float yaw = yawDeg * (3.14159265f / 180.f);
    const float c = za::cos(yaw), s = za::sin(yaw);
    return {c * d.x - s * d.y, s * d.x + c * d.y, d.z};
}

// The turn `corr` laid on every bone on rig's `chest` (the chest too; its loose pieces not), on the left (rest -> now).
void layOnChest(const ragdoll::Rig& rig, int chest, const rigpose::Rigid& corr, rigpose::Rigid* bones)
{
    for (int b = 0; b < rig.numBones; b++)
    {
        bool onChest = b == chest;
        for (int p = rig.bones[b].parent, n = 0; p >= 0 && n < ragdoll::maxBones && !onChest; p = rig.bones[p].parent, n++)
        {
            onChest = p == chest;
        }
        if (onChest && rig.bones[b].joint != ragdoll::Joint::Loose)
        {
            bones[b] = composeRigid(corr, bones[b]);
        }
    }
}

// Its arm pose's targets now (`s` fresh), on the poses drawn: s.right, s.left, s.fw, s.up. False: none now.
bool placeArmPose(const entity_t* e, const aliashdr_t* hdr, int pose1, int pose2, float blend, ArmPose& s)
{
    const ArmedRig* a = armedRigOf(e->model);
    if (!a || hdr->numverts != a->numVerts || s.cur.t < cl.mtime[0] - armPoseStale)
    {
        return false;
    }
    // Between the last two messages, as the entities' origins are (CL_RelinkEntities' lerp).
    ArmPoseMsg  m   = s.cur;
    const bool  two = s.prev.t > 0.0 && s.cur.t > s.prev.t;
    const float f   = two ? za::clamp(static_cast<float>((cl.time - s.prev.t) / (s.cur.t - s.prev.t)), 0.f, 1.f) : 1.f;
    m.stance        = agstance::between(s.prev.stance, m.stance, f); // (it goes on over a change of weapon or hold)
    if (two && s.prev.prop == s.cur.prop && (s.prev.flags == s.cur.flags))
    {
        const ArmPoseMsg& p = s.prev;
        m.wr                = p.wr + (m.wr - p.wr) * f;
        m.v                 = p.v + (m.v - p.v) * f;
        m.fwB               = nlerp(p.fwB, m.fwB, f);
        m.upB               = nlerp(p.upB, m.upB, f);
        m.fwG               = nlerp(p.fwG, m.fwG, f);
        m.upG               = nlerp(p.upG, m.upG, f);
        m.wo                = p.wo + (m.wo - p.wo) * f;
        m.wl                = p.wl + (m.wl - p.wl) * f;
        m.vl                = p.vl + (m.vl - p.vl) * f;
        if (p.propL == m.propL)
        {
            m.fwL = nlerp(p.fwL, m.fwL, f);
            m.upL = nlerp(p.upL, m.upL, f);
        }
        m.torso    = p.torso + (m.torso - p.torso) * f;
        m.elbowR   = p.elbowR + (m.elbowR - p.elbowR) * f;
        m.elbowL   = p.elbowL + (m.elbowL - p.elbowL) * f;
        m.take     = p.take + (m.take - p.take) * f;
        m.gripPos  = p.gripPos + (m.gripPos - p.gripPos) * f; // (zero in a message with none)
        m.gripTurn = p.gripTurn + (m.gripTurn - p.gripTurn) * f;
        m.freePos  = p.freePos + (m.freePos - p.freePos) * f;
        m.freeTurn = p.freeTurn + (m.freeTurn - p.freeTurn) * f;
        m.offKeyed = m.offKeyed || p.offKeyed;
        m.stretch  = p.stretch + (m.stretch - p.stretch) * f;
        if (m.look && p.look)
        {
            m.lookYaw   = p.lookYaw + (m.lookYaw - p.lookYaw) * f;
            m.lookPitch = p.lookPitch + (m.lookPitch - p.lookPitch) * f;
        }
    }
    const float scale = za::max(ENTSCALE_DECODE(e->scale), 0.01f);
    glm::vec3   hr{0.f};
    for (const int v : a->rightHand)
    {
        hr += mdldequant::modelVertex(hdr, pose1, pose2, blend, v) / static_cast<float>(za::getArraySize(a->rightHand));
    }
    // Its drawn rifle's line: the carry's turn.
    const glm::vec3 rear   = (mdldequant::modelVertex(hdr, pose1, pose2, blend, a->gunRear[0]) +
                              mdldequant::modelVertex(hdr, pose1, pose2, blend, a->gunRear[1])) *
                             0.5f;
    const glm::vec3 muzzle = (mdldequant::modelVertex(hdr, pose1, pose2, blend, a->gunMuzzle[0]) +
                              mdldequant::modelVertex(hdr, pose1, pose2, blend, a->gunMuzzle[1])) *
                             0.5f;
    glm::vec3       gx     = muzzle - rear;
    gx                     = glm::length(gx) > 1e-4f ? glm::normalize(gx) : glm::vec3{1.f, 0.f, 0.f};
    glm::vec3 gz           = mdldequant::modelVertex(hdr, pose1, pose2, blend, a->gunTop) -
                             mdldequant::modelVertex(hdr, pose1, pose2, blend, a->gunBottom);
    gz -= gx * glm::dot(gz, gx);
    gz                  = glm::length(gz) > 1e-4f ? glm::normalize(gz) : glm::vec3{0.f, 0.f, 1.f};
    const glm::vec3 gy  = glm::cross(gz, gx);
    const glm::vec3 fwG = gx * m.fwG.x + gy * m.fwG.y + gz * m.fwG.z;
    const glm::vec3 upG = gx * m.upG.x + gy * m.upG.y + gz * m.upG.z;
    glm::vec3       fw  = nlerp(m.fwB, fwG, m.wo);
    glm::vec3       up  = nlerp(m.upB, upG, m.wo);
    up -= fw * glm::dot(up, fw);
    up = glm::length(up) > 1e-4f ? glm::normalize(up) : glm::vec3{0.f, 0.f, 1.f};
    // The animation's hand eased (a frame drawn unlerped, the shot's, moved it 7 units at once): the weapon and both
    // hands follow it without the jolt.
    const float dt = static_cast<float>(cl.time - s.handTime);
    s.hand = (s.handTime <= 0.0 || dt < 0.f || dt > 0.2f) ? hr : s.hand + (hr - s.hand) * (1.f - za::exp(-dt / handEase));
    s.handTime = cl.time;
    // Its head's look: taken up and let go over a tenth of a second, its way followed faster.
    const bool fresh = dt < 0.f || dt > 0.2f;
    if (m.look)
    {
        const float k = fresh || s.lookW < 0.01f ? 1.f : 1.f - za::exp(-dt / lookFollow);
        s.lookYaw += (m.lookYaw - s.lookYaw) * k;
        s.lookPitch += (m.lookPitch - s.lookPitch) * k;
    }
    s.lookW += ((m.look ? 1.f : 0.f) - s.lookW) * (fresh ? 1.f : 1.f - za::exp(-dt / lookEase));
    hr = s.hand;
    // vr_agarms: placed from its chest's anchor as drawn (the server placed them from it as it had it).
    const bool anchored = (m.flags & apAnchor) && a->anchor >= 0;
    glm::vec3  anchorAt = anchored ? mdldequant::modelVertex(hdr, pose1, pose2, blend, a->anchor) : glm::vec3{0.f};
    if (glm::vec3 drawn{0.f}; anchored && !(agarms::oldWays() & 4) &&
                              animsmooth::drawnPoints(e, pose1, pose2, blend, &a->anchor, 1, &drawn, true))
    {
        // (meleesmooth: the anchor as the body is drawn, along r_lerpmodels 3's spline: between the lerp's two poses
        // the hands went straight from frame to frame, a change of speed ten times a second, beside a chest that
        // curved)
        anchorAt = drawn * glm::vec3{hdr->scale[0], hdr->scale[1], hdr->scale[2]} +
                   glm::vec3{hdr->scale_origin[0], hdr->scale_origin[1], hdr->scale_origin[2]};
    }
    if (anchored)
    {
        hr = anchorAt;
    }
    s.right    = hr * m.wr + m.v / scale;
    s.fw       = fw;
    s.up       = up;
    s.prop     = m.prop;
    s.flags    = m.flags;
    s.propL    = (m.flags & apLeftWeapon) ? m.propL : 0;
    s.fwL      = m.fwL;
    s.upL      = m.upL;
    s.left     = m.vl / scale;
    s.torso    = m.torso;
    s.elbowR   = m.elbowR;
    s.elbowL   = m.elbowL;
    s.waist    = m.waist / scale;
    s.anchorAt = anchorAt;
    s.wr       = anchored ? m.wr : 0.f;
    s.wl       = anchored ? m.wl : 0.f;
    s.take     = (m.flags & apFixed) ? m.take : 0.f;
    s.takeSide = m.takeSide;
    s.offKeyed = m.offKeyed;
    s.gripPos  = m.gripPos;
    s.gripTurn = m.gripTurn;
    s.freePos  = m.freePos / scale;
    s.freeTurn = m.freeTurn;
    s.stretch  = m.stretch;
    s.keyGun   = m.keyGun;
    s.gripNth  = m.gripNth;
    s.stance   = s.take > 0.002f ? agstance::Stance{} : m.stance; // (a pickup's kneel: its own)
    if (anchored)
    {
        s.left += anchorAt * m.wl;
    }
    s.frame = host_framecount;
    return true;
}

// The arm pose of `e` placed this frame (relinkArms'), or none.
[[nodiscard]] const ArmPose* armPoseNow(const entity_t* e)
{
    const ArmPose* s = armPoseOf(client::entityNumber(e), false);
    return (s && s->frame == host_framecount) ? s : nullptr;
}

// A strike's body (QC vr_armedgrunt_pose.qc VR_AGP_TorsoNow; archive/ROUND22.md, "Armed monsters: the body in their
// strikes"): its chest turned about its waist (its joint with the pelvis) by s.torso (yaw about z, pitch about y, roll
// about x: as QC turned the hands' targets and the weapons), its pelvis by vr_agrunt_strike_hips of the yaw (the legs
// left planted), its head turned back by vr_agrunt_strike_head (its eyes kept on its target), every other bone on the
// chest (the arms) carried. Out: every bone's turn on `posed` (none: unturned). False: no turn now.
bool bodyTurn(const ragdoll::Rig& rig, const rigpose::Rigid* posed, const ArmPose& s, rigpose::Rigid* out)
{
    for (int b = 0; b < rig.numBones; b++)
    {
        out[b] = rigpose::Rigid{};
    }
    const glm::vec3 t = s.torso * (3.14159265f / 180.f);
    if (glm::dot(t, t) < 1e-8f)
    {
        return false;
    }
    const int chest = chestOf(rig);
    // (the derived rigs' chest on the pelvis; the authored rig's on its spine on the pelvis: the turn at the
    // waist, the spine's joint, carrying the chest)
    int waist = chest;
    while (rig.authored && waist >= 0 && rig.bones[waist].parent >= 0 && rig.bones[rig.bones[waist].parent].parent >= 0)
    {
        waist = rig.bones[waist].parent;
    }
    const int pelvis = waist >= 0 ? rig.bones[waist].parent : -1;
    if (pelvis < 0 || rig.bones[pelvis].parent >= 0)
    {
        return false;
    }
    const glm::vec3 X{1.f, 0.f, 0.f}, Y{0.f, 1.f, 0.f}, Z{0.f, 0.f, 1.f};
    const auto      about = [](const glm::quat& r, const glm::vec3& j)
    {
        rigpose::Rigid k;
        k.rot = r;
        k.pos = j - r * j;
        return k;
    };
    const glm::quat q  = glm::angleAxis(t.x, Z) * glm::angleAxis(t.y, Y) * glm::angleAxis(t.z, X);
    const glm::quat qp = glm::angleAxis(za::clamp(vr_agrunt_strike_hips.value, 0.f, 1.f) * t.x, Z);
    out[pelvis]        = about(qp, rigpose::apply(posed[pelvis], rig.bones[pelvis].pivot));
    out[waist]       = composeRigid(out[pelvis],
                                    about(glm::inverse(qp) * q, rigpose::apply(posed[waist], rig.bones[waist].pivot)));
    out[chest]       = out[waist];
    const int   head = rig.head >= 0 ? rig.head : boneNamed(rig, "head");
    const float hs   = za::clamp(vr_agrunt_strike_head.value, 0.f, 1.f);
    for (int b = 0; b < rig.numBones; b++)
    {
        if (b == chest || b == pelvis || b == waist || rig.bones[b].joint == ragdoll::Joint::Loose)
        {
            continue;
        }
        bool onChest = false;
        for (int p = rig.bones[b].parent, n = 0; p >= 0 && n < ragdoll::maxBones; p = rig.bones[p].parent, n++)
        {
            onChest = onChest || p == chest;
        }
        if (!onChest)
        {
            continue; // (the legs: planted)
        }
        out[b] = out[chest];
        if (b == head && hs > 0.f)
        {
            const glm::quat back = glm::angleAxis(-hs * t.x, Z) * glm::angleAxis(-hs * t.y, Y);
            out[b]               = composeRigid(out[chest], about(back, rigpose::apply(posed[b], rig.bones[b].pivot)));
        }
    }
    return true;
}

// Its head on its enemy (agpose; s.lookW, lookYaw, lookPitch): turned about its neck from where its frames, its twist and
// its lean have it to where its eyes meet the enemy's, level, as far as a neck turns from its chest
// (vr_agrunt_head_look_most); the neck half the way. Out: every bone's turn on `posed` (none: unturned). False: no look.
bool headLook(const ragdoll::Rig& rig, const rigpose::Rigid* posed, const ArmPose& s, rigpose::Rigid* out)
{
    for (int b = 0; b < rig.numBones; b++)
    {
        out[b] = rigpose::Rigid{};
    }
    const int head  = rig.head >= 0 ? rig.head : boneNamed(rig, "head");
    const int chest = chestOf(rig);
    if (s.lookW < 0.002f || head < 0 || chest < 0)
    {
        return false;
    }
    const auto  about = [](const glm::quat& r, const glm::vec3& j) { return rigpose::Rigid{r, j - r * j}; };
    const float most  = za::max(vr_agrunt_head_look_most.value, 0.f);
    const float front = geom::yawOf(posed[chest].rot * glm::vec3{1.f, 0.f, 0.f});
    const float yaw   = front + za::clamp(za::remainder(s.lookYaw - front, 360.f), -most, most);
    const float pitch = za::clamp(s.lookPitch, -most * 0.7f, most * 0.7f);
    glm::quat   want  = glm::angleAxis(glm::radians(yaw), glm::vec3{0.f, 0.f, 1.f}) *
                        glm::angleAxis(glm::radians(-pitch), glm::vec3{0.f, 1.f, 0.f});
    want              = glm::slerp(posed[head].rot, want, s.lookW);
    const int neck    = rig.bones[head].parent;
    if (neck >= 0 && neck != chest)
    {
        const glm::quat all = want * glm::inverse(posed[head].rot);
        out[neck]           = about(glm::slerp(glm::quat{1.f, 0.f, 0.f, 0.f}, all, 0.5f),
                                    rigpose::apply(posed[neck], rig.bones[neck].pivot));
    }
    const rigpose::Rigid carried = neck >= 0 ? composeRigid(out[neck], posed[head]) : posed[head];
    out[head] = composeRigid(about(want * glm::inverse(carried.rot), rigpose::apply(carried, rig.bones[head].pivot)),
                             neck >= 0 ? out[neck] : rigpose::Rigid{});
    for (int b = 0; b < rig.numBones; b++)
    {
        // (what is on them: a helmet, a jaw; a loose bone keeps its own way)
        if (b == head || b == neck || rig.bones[b].joint == ragdoll::Joint::Loose)
        {
            continue;
        }
        for (int p = rig.bones[b].parent, n = 0; p >= 0 && n < ragdoll::maxBones; p = rig.bones[p].parent, n++)
        {
            if (p == head || (p == neck && neck != chest))
            {
                out[b] = out[p];
                break;
            }
        }
    }
    return true;
}

[[nodiscard]] rigpose::Rigid inverseRigid(const rigpose::Rigid& a)
{
    rigpose::Rigid r;
    r.rot = glm::inverse(a.rot);
    r.pos = -(r.rot * a.pos);
    return r;
}

namespace
{
// The rotation r with b - cb ~ r (a - ca) over matched points (the polar factor of their cross-covariance, by Higham's
// iteration: no SVD at hand); rms its fit's.
[[nodiscard]] glm::quat rigidTurn(const glm::vec3* a, const glm::vec3* b, int n, float& rms)
{
    glm::vec3 ca{0.f}, cb{0.f};
    for (int i = 0; i < n; i++)
    {
        ca += a[i];
        cb += b[i];
    }
    ca /= static_cast<float>(za::max(n, 1));
    cb /= static_cast<float>(za::max(n, 1));
    glm::mat3 m{0.f};
    for (int i = 0; i < n; i++)
    {
        m += glm::outerProduct(b[i] - cb, a[i] - ca);
    }
    for (int k = 0; k < 60 && glm::abs(glm::determinant(m)) > 1e-9f; k++)
    {
        m = 0.5f * (m + glm::inverse(glm::transpose(m)));
    }
    const glm::quat r   = glm::normalize(glm::quat_cast(m));
    float           sum = 0.f;
    for (int i = 0; i < n; i++)
    {
        const glm::vec3 d = r * (a[i] - ca) + cb - b[i];
        sum += glm::dot(d, d);
    }
    rms = za::sqrt(sum / static_cast<float>(za::max(n, 1)));
    return r;
}
} // namespace

// vr_agarms_handframes (adrigs): each row's hand frames carried from another row's model (ArmedRig::handFrom), measured
// with both models in the map: that model's rest gun's turn (its Spec::gunRot) carried by the rigid fit of this hand's
// vertices (its rig's hand bone's, the same vertices on both: one body) from that model's rest to this one's; prints
// the handTurn numbers to paste into armedRigs and the fit's rms.
void handFrames_f()
{
    const auto modelOfRow = [](int row) -> qmodel_t*
    {
        for (int i = 1; i < MAX_MODELS && cl.model_precache[i]; i++)
        {
            if (armedRigOf(cl.model_precache[i]) == &armedRigs[row])
            {
                return cl.model_precache[i];
            }
        }
        return nullptr;
    };
    for (const ArmedRig& a : armedRigs)
    {
        const int row = static_cast<int>(&a - armedRigs);
        for (int side = 0; side < 2; side++)
        {
            if (a.handFrom[side] < 0)
            {
                continue;
            }
            qmodel_t*           to      = modelOfRow(row);
            qmodel_t*           from    = modelOfRow(a.handFrom[side]);
            const ragdoll::Rig* rigTo   = to ? ragdoll::rigFor(to) : nullptr;
            const ragdoll::Rig* rigFrom = from ? ragdoll::rigFor(from) : nullptr;
            const auto* hTo = to ? static_cast<const aliashdr_t*>(Mod_Extradata(const_cast<qmodel_t*>(to))) : nullptr;
            const auto* hFrom = from ? static_cast<const aliashdr_t*>(Mod_Extradata(const_cast<qmodel_t*>(from))) : nullptr;
            agarms::Spec sFrom;
            if (!rigTo || !rigFrom || !hTo || !hFrom || !specOf(armedRigs[a.handFrom[side]], *rigFrom, hFrom, sFrom))
            {
                Con_Printf("agarms handframes: row %d %s hand: its model or row %d's not in this map\n",
                           row,
                           side ? "left" : "right",
                           a.handFrom[side]);
                continue;
            }
            mdldequant::prepare(to);
            mdldequant::prepare(from);
            const int     hand   = boneNamed(*rigTo, side ? "hand_l" : "hand_r");
            constexpr int maxPts = 256;
            glm::vec3     pa[maxPts], pb[maxPts];
            int           n = 0;
            for (int v = 0; v < rigTo->numVerts && v < hFrom->numverts && n < maxPts; v++)
            {
                if (hand >= 0 && rigTo->vertBone[static_cast<za::SizeT>(v)] == hand)
                {
                    pa[n] = mdldequant::modelVertex(hFrom, 0, 0, 0.f, v);
                    pb[n] = mdldequant::modelVertex(hTo, 0, 0, 0.f, v);
                    n++;
                }
            }
            if (n < 4)
            {
                Con_Printf("agarms handframes: row %d %s hand: %d vertices on its hand bone\n", row, side ? "left" : "right", n);
                continue;
            }
            float           rms = 0.f;
            const glm::quat r   = rigidTurn(pa, pb, n, rms);
            const glm::quat q   = glm::normalize(r * sFrom.gripRot[side]);
            Con_Printf("agarms handframes: row %d %s hand from row %d (%d vertices, rms %.2f): {%.4ff, %.4ff, %.4ff, %.4ff}\n",
                       row,
                       side ? "left" : "right",
                       a.handFrom[side],
                       n,
                       rms,
                       q.w,
                       q.x,
                       q.y,
                       q.z);
        }
    }
}

} // namespace hitreact_detail
