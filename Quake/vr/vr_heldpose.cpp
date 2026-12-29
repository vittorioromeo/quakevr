// vr_heldpose.cpp -- see vr_heldpose_wire.hpp.

#include "vr_local_pose.hpp"
#include "vr_local_motion.hpp"
#include "vr_heldpose_wire.hpp"
#include "q_types.h"
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/mat3x3.hpp>
#include <glm/mat4x4.hpp>
#include <glm/geometric.hpp>
#include <glm/matrix.hpp>
#include "q_limits.h"
#include "common.h"
#include "mathlib.h"
#include "protocol.h"
#include "cmd.h"
#include "edict.h"
#include "console.h"
#include "render.h"
#include "client.h"
#include "gl_model.h"
#include "glquake.h"
#include "host.h"
#include "vr_tunables_api.hpp"
#include "vr_seat_ctx.hpp"

#include "vr_client.hpp"

#include "vr_api_host.h"
#include "vr_body.hpp"
#include "vr_mpavatar_cal.hpp"
#include "vr_api_proto.h"
#include "cvars/vr_cvars_debug.hpp"
#include "cvars/vr_cvars_net.hpp"
#include "cvars/vr_cvars_weapon.hpp"
#include "vr_flatplay.hpp"
#include "vr_hands.hpp"
#include "vr_held.hpp"
#include "vr_magholster.hpp"
#include "vr_modelmetadata.hpp"
#include "tunables/vr_tunables_misc_r.hpp"
#include "vr_twohand.hpp"
#include "vr_view.hpp"
#include "vr_weapons.hpp"
#include "Zancle/Base/Memcpy.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"


namespace qvr::heldpose
{
namespace
{
constexpr float  step = 0.05f; // (units, and the directions' parts as much: a change smaller goes up with the next one)
constexpr double spotHold = 0.25; // s: a ground spot lost goes up this late (send; twohand::groundSpot's grace)

// A seat's client: what went up last, each hand's (phase 4b).
struct Sent
{
    float  sent[2][valueCount]{};
    bool   wasSent[2]{};
    double nextSend[2]{};
    Spot   spotSent[2];   // (B3f)
    double spotSeen[2]{}; // when each hand last had a spot (realtime)
    int    magPending{0}; // the holster presses taken from magholster::poll, not sent yet
};

seat::PerSeat<Sent, seat::Lifetime::Client, seat::Replication::Local> sentPoses{"sent poses"};
// The same on this client: the weapon model drawn nearest `at` that is no view entity of its own (as the view's ground
// spots look for one: vr_view_hands.cpp updateGroundSpots).
[[nodiscard]] int nearestClientWeapon(const glm::vec3& at)
{
    int   best     = 0;
    float bestDist = 0.f;
    for (int i = 0; i < cl_numvisedicts; i++)
    {
        const entity_t* e = cl_visedicts[i];
        if (!e || e < cl_entities || e >= cl_entities + cl_max_edicts || !e->model || e->model->type != mod_alias ||
            view::find(e) || e == &cl_entities[cl.viewentity] || !modelmeta::has(e->model, modelmeta::Trait::ViewWeapon))
        {
            continue;
        }
        const float d = glm::distance(at, glm::vec3{e->origin[0], e->origin[1], e->origin[2]});
        if (!best || d < bestDist)
        {
            best     = static_cast<int>(e - cl_entities);
            bestDist = d;
        }
    }
    return best;
}

// The client's own `hand` as his view drew it last, in the hand's frame (vr_heldpose.hpp).
[[nodiscard]] Hand heldposeMeasure(int hand)
{
    Hand h;
    // The hand's pose the weapon was drawn on (its entity less its place in the hand): the hotspots and the carried
    // weapon were placed on it, so they go into its frame (the tracked pose of this frame may be a frame on).
    glm::mat4                handPoseDrawn{1.f};
    bool                     havePose = false;
    const view::DrawnWeapon& d        = view::drawnWeapon(hand);
    glm::vec3                origin, angles;
    if (d.model && vr_gametime - d.when <= 0.5)
    {
        h.drawn    = true;
        h.mirrored = d.mirrored;
        h.mag      = d.mag != nullptr;
        h.slot     = weapons::slotForModel(d.model);
        h.inHand   = d.inHand;
    }
    if (h.drawn && view::drawnWeaponPlace(hand, d.model, origin, angles))
    {
        float  m[16];
        vec3_t o, a;
        for (int i = 0; i < 3; i++)
        {
            o[i] = origin[i];
            a[i] = angles[i];
        }
        R_EntityMatrix(m, o, a, ENTSCALE_DEFAULT);
        glm::mat4 entity;
        for (int c = 0; c < 4; c++)
        {
            for (int row = 0; row < 4; row++)
            {
                entity[c][row] = m[c * 4 + row];
            }
        }
        handPoseDrawn = entity * glm::inverse(d.inHand);
        // (A weapon carried off its handle is placed again after its place in the hand was taken (the carry's pose):
        // its entity less that place is not the hand. Its hotspots go into the tracked hand's frame below, the frame
        // the carry places it in: B3f, the server's carried hotspots 1.4 units off before.)
        havePose = !twohand::carrying(hand);
    }
    const hands::State& s = hands::current();
    if (!havePose && s.valid)
    {
        handPoseDrawn    = glm::mat4{held::axesFromAngles(&s.rot[hand][0], true)};
        handPoseDrawn[3] = glm::vec4{s.pos[hand], 1.f};
        havePose         = true;
    }
    if (havePose)
    {
        const glm::mat4 toHand = glm::inverse(handPoseDrawn);
        for (int i = 0; i < maxSpots; i++)
        {
            const view::WeaponHotspot w = view::weaponHotspot(hand, i);
            if (w.type != 0)
            {
                h.spotType[i]  = w.type;
                h.spotPos[i]   = glm::vec3{toHand * glm::vec4{w.pos, 1.f}};
                h.spotBias[i]  = w.bias;
                h.spotShare[i] = w.share;
            }
        }
        glm::vec3 pos, rot, tip;
        bool      mirrored = false;
        if (twohand::carrying(hand) && view::carriedWeaponPose(hand, pos, rot, mirrored, tip) &&
            view::carriedWeaponInHand(hand, h.carriedHandle, h.carriedTip))
        {
            h.carrying    = true;
            h.carriedAxes = glm::mat3{toHand} * held::axesFromAngles(&rot[0], true);
        }
    }
    // (what is not placed on the hand: whatever the pose)
    h.helpKind      = twohand::helpKind(hand);
    h.axesKnown     = view::heldWeaponAxes(hand, h.axesForward, h.axesUp, h.flip);
    h.mayReverse    = view::heldMayReverse(hand);
    h.flippable     = view::heldGripFlippable(hand);
    h.flipBlocked   = h.flippable && view::gripFlipBlocked(hand);
    const int other = held::heldAlone(1 - hand);
    if (other > 0)
    {
        h.outOf    = view::heldOutOf(hand, other);
        h.outOfEnt = h.outOf != glm::vec3{0.f} ? other : 0;
    }
    h.carriedGrip = view::carriedGripChoice(hand, h.carriedGripCos);
    h.leaveFlip   = view::leavingFlip(hand);
    h.leaveSlot   = weapons::heldSlot(hand);
    return h;
}

void mpDrawn_f()
{
    if (cls.state == ca_connected && cl.viewentity > 0)
    {
        for (int hand = 0; hand < 2; hand++)
        {
            const Hand h = heldposeMeasure(hand);
            glm::vec3  spots[maxSpots];
            for (int i = 0; i < maxSpots; i++)
            {
                spots[i] = view::weaponHotspot(hand, i).pos;
            }
            printHand("mp_drawn_own", cl.viewentity, hand, h, spots);
            Spot spot;
            twohand::groundSpotNow(hand, spot.entity, spot.index);
            const glm::vec3 at      = hands::current().pos[hand];
            const int       nearest = nearestClientWeapon(at);
            float           cosine  = 1.f;
            const int       choice  = nearest > 0 ? view::reverseGripChoice(cl_entities[nearest], hand, cosine) : -1;
            printGround(spot, nearest, choice, cosine, at, hands::current().visualRot[hand]);
            Con_Printf("\n");
        }
    }
    clientprefs::localReceiver().printDrawn();
}
bool measureLocal(int own)
{
    Placement pose;
    for (int hand = 0; hand < 2; hand++)
    {
        pose.has[hand]    = cls.state == ca_connected;
        pose.ground[hand] = Spot{};
        if (!pose.has[hand])
        {
            pose.hands[hand] = Hand{};
            continue;
        }
        Hand h   = heldposeMeasure(hand);
        h.placed = true;
        for (int i = 0; i < maxSpots; i++)
        {
            const view::WeaponHotspot w = view::weaponHotspot(hand, i);
            h.spotType[i]               = w.type;
            h.spotWorld[i]              = w.pos;
            h.spotBias[i]               = w.bias;
            h.spotShare[i]              = w.share;
        }
        bool mirrored  = false;
        h.carriedKnown = twohand::carrying(hand) &&
                         view::carriedWeaponPose(hand, h.carriedPos, h.carriedRot, mirrored, h.carriedTipWorld);
        glm::vec3 handle{0.f}, tip{0.f};
        h.carrying      = h.carriedKnown && view::carriedWeaponInHand(hand, handle, tip);
        h.carriedHandle = handle;
        h.carriedTip    = tip;
        // (view::reverseGripChoice's: the hand's own turn, not its drawn one)
        h.gripRot        = hands::current().rot[hand];
        h.gripMayReverse = vr_revgrip.value != 0.f && !flatplay::active();
        glm::vec3 pos{0.f}, rot{0.f}, right{0.f};
        h.handKnown = view::drawnHandPose(hand, pos, rot);
        if (h.handKnown)
        {
            hands::angleVectors(rot, h.handForward, right, h.handUp);
        }
        h.leaveAnglesKnown = view::leavingAngles(hand, h.leaveAngles);
        pose.hands[hand]   = h;
        if (vr_weapon_grab_hotspots.value || vr_weapon_grab_anywhere.value)
        {
            twohand::groundSpotNow(hand, pose.ground[hand].entity, pose.ground[hand].index);
        }
    }
    if (cls.state == ca_connected)
    {
        pose.presses |= magholster::poll();
    }
    // Its holsters where its body has them now (QC holsterpos).
    Holsters& hs = pose.holsters;
    hs           = Holsters{};
    hs.placed    = cls.state == ca_connected;
    hs.valid     = hs.placed && hands::current().valid;
    static_assert(body::HolsterCount == sizeof(hs.at) / sizeof(hs.at[0]));
    if (hs.valid)
    {
        const body::HolsterPositions at = body::holsterPositions(hands::current()); // (one body solve for all)
        for (int i = 0; i < body::HolsterCount; i++)
        {
            hs.at[i] = at[i];
        }
    }

    return mpavatar::calibration::publishLocal(own, pose);
}
} // namespace
void publishOwn()
{
    seat::forEachLocalSeat([](const SeatCtx& ctx)
    {
        const int slot = qvr::localmotion::host().serverSlot(ctx.index());
        if (slot < 0 || slot >= MAX_SCOREBOARD)
            return;
        // View measurements still use the current seat. Restore it before iterating further.
        const seat::Scope scope{ctx.mutableSeat()};
        measureLocal(slot);
    });
}
bool sendLocalOnJoin(int slot)
{
    return measureLocal(slot);
}
void send(const SeatCtx& ctx)
{
    if (qvr::localmotion::host().serverSlot(ctx.index()) >= 0)
    {
        return; // (hosting: publishOwn puts this game's own into its slot)
    }
    Sent&        sent = sentPoses.get(ctx);
    const double now  = realtime;
    for (int hand = 0; hand < 2; hand++)
    {
        float v[valueCount];
        encode(heldposeMeasure(hand), v);
        // Discrete changes affect gameplay on the very next move. Only pace calibration drift.
        const float* old        = sent.sent[hand];
        const bool   transition = !sent.wasSent[hand] || v[0] != old[0] || v[1] != old[1] || v[2] != old[2] ||
                                  v[62] != old[62] || v[65] != old[65] || v[outOfEntityField] != old[outOfEntityField];
        if (!transition && now < sent.nextSend[hand])
            continue;
        int groups = sent.wasSent[hand] ? 0 : allGroups;
        for (int i = 0; i < valueCount; ++i)
        {
            const bool exact = i < 3 || i == 16 || i == 22 || i == 28 || i == 34 || i == outOfEntityField || i == 62 ||
                               i == 65;
            if (za::abs(v[i] - old[i]) > (exact ? 0.f : step))
                groups |= groupBit(i);
        }
        if (!groups)
            continue;
        char text[1024];
        int  n = q_snprintf(text, sizeof(text), "vr_heldpose %d %d %d", commandVersion, hand, groups);
        for (int i = 0; i < valueCount && n > 0 && n < static_cast<int>(sizeof(text)); i++)
        {
            if (!(groups & groupBit(i)))
                continue;
            n += q_snprintf(text + n, sizeof(text) - static_cast<za::SizeT>(n), za::abs(v[i]) < 5e-4f ? " 0" : " %.3f", v[i]);
        }
        if (n <= 0 || n >= static_cast<int>(sizeof(text)) || !qvr::client::roomForCommand(n))
        {
            return; // (no room: the next frame)
        }
        MSG_WriteByte(&cls.message, clc_stringcmd);
        MSG_WriteString(&cls.message, text);
        for (int i = 0; i < valueCount; ++i)
            if (groups & groupBit(i))
                sent.sent[hand][i] = v[i];
        sent.wasSent[hand]  = true;
        sent.nextSend[hand] = now + static_cast<double>(za::max(vr_net_avatarcal_interval.value, 0.f));
    }
    // B3f: the ground spot of each empty hand when it changed, the holster presses when there are some (only with room
    // in the reliable buffer: else the next frame).
    for (int hand = 0; hand < 2; hand++)
    {
        Spot now;
        twohand::groundSpotNow(hand, now.entity, now.index);
        if (now.entity > 0)
        {
            sent.spotSeen[hand] = realtime;
        }
        // A spot lost is sent a moment late (spotHold): the hand closing on the weapon leaves the spot as its move goes
        // up, and the server's touch in that move must still find it (this game's own server reads the view's spot of
        // the frame before: twohand::groundSpot).
        if ((now.entity == sent.spotSent[hand].entity && now.index == sent.spotSent[hand].index) ||
            (now.entity == 0 && realtime - sent.spotSeen[hand] < spotHold))
        {
            continue;
        }
        char      text[64];
        const int n = q_snprintf(text, sizeof(text), "vr_grabspot %d %d %d", hand, now.entity, now.index);
        if (n <= 0 || !qvr::client::roomForCommand(n))
        {
            return;
        }
        MSG_WriteByte(&cls.message, clc_stringcmd);
        MSG_WriteString(&cls.message, text);
        sent.spotSent[hand] = now;
    }
    sent.magPending |= magholster::poll();
    if (sent.magPending)
    {
        char      text[32];
        const int n = q_snprintf(text, sizeof(text), "vr_magpoll %d", sent.magPending);
        if (n > 0 && qvr::client::roomForCommand(n))
        {
            MSG_WriteByte(&cls.message, clc_stringcmd);
            MSG_WriteString(&cls.message, text);
            sent.magPending = 0;
        }
    }
}

void init()
{
    Cmd_AddCommand("vr_mp_drawn", mpDrawn_f);
}
} // namespace qvr::heldpose

extern "C" void VR_PublishLocalPoses()
{
    qvr::heldpose::publishOwn();
}
