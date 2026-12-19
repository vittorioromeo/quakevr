#include "vr_connection.hpp"
#include "vr_flatpress.hpp"
#include "vr_flatpress_internal.hpp"
#include "vr_hand.hpp"

#include "vr_api_host.h"
#include "vr_api_core.h" // (flatpressmp) PRFL_QUAKEVR: the server's protocol flag (serverFrame, VR_WriteFlatPress)
#include "common.h"
#include "cvars/vr_cvars_misc_f.hpp"
#include "tunables/vr_tunables_flat.hpp"
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/mat3x3.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/matrix.hpp>
#include <glm/trigonometric.hpp>
#include <glm/gtc/quaternion.hpp>
#include "cvar.h"
#include "cmd.h"
#include "host.h"
#include "progs.h"
#include "server.h"
#include "world.h"
#include "console.h"
#include "vr_geom.hpp"
#include "vr_mem.hpp"
#include "vr_move.hpp"
#include "vr_msgtokens.hpp"
#include "vr_progs.hpp"
#include "vr_protocol.hpp"
#include "vr_server.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strlen.hpp"
#include "Zancle/Base/Strncmp.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Acos.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/Math/Sqrt.hpp"

using namespace qvr;

using namespace qvr::flatpress::detail;

namespace
{

// Whether the eye sees `e`'s point `at` (the world and other brushes not in the way).
[[nodiscard]] bool seen(edict_t* e, const glm::vec3& eye, const glm::vec3& at, edict_t* player)
{
    vec3_t        s{eye.x, eye.y, eye.z}, t{at.x, at.y, at.z}, zero{0.f, 0.f, 0.f};
    const trace_t tr = SV_Move(s, zero, zero, t, MOVE_NOMONSTERS, player);
    return tr.fraction >= 0.999f || tr.ent == e;
}

// A headset's button (qvr::flatpress::refuses).
[[nodiscard]] bool vrOnly(edict_t* e)
{
    const int ofs = progs::fields().worldtext;
    return ofs >= 0 &&
           !ZA_STRNCMP(PR_GetString(progs::fieldInt(e, ofs)), msgtokens::vrOnlyToken, ZA_STRLEN(msgtokens::vrOnlyToken));
}

// The button looked at (0: none), on the server's VM. `keep`: the one reached for now (looser limits, and another must
// be vr_flat_press_switch_margin nearer the view's middle to take its place).
[[nodiscard]] int lookedAt(const glm::vec3& eye, const glm::vec3& dir, int keep, edict_t* player, Seen& seenOut)
{
    const float distMost = za::clamp(vr_flat_press_dist.value, 8.f, 256.f);
    const float coneMost = za::clamp(vr_flat_press_cone.value, 1.f, 120.f);
    const float keepDist = za::clamp(vr_flat_press_keep_dist.value, 0.f, 128.f);
    const float keepCone = za::clamp(vr_flat_press_keep_cone.value, 0.f, 90.f);
    const float margin   = za::clamp(vr_flat_press_switch_margin.value, 0.f, 45.f);
    int         best     = 0;
    float       bestOff  = 1e9f;
    for (int i = 1; i < qcvm->num_edicts; i++)
    {
        edict_t* e = EDICT_NUM(i);
        if (e->free || !progs::handButton(e) || vrOnly(e))
        {
            continue;
        }
        const glm::vec3 lo = geom::vec(e->v.absmin), hi = geom::vec(e->v.absmax);
        glm::vec3       point, normal;
        nearestFace(lo, hi, eye, point, normal);
        const float d      = glm::distance(eye, point);
        const float off    = degreesBetween(dir, (lo + hi) * 0.5f - eye);
        const bool  had    = i == keep;
        const float ranked = off - (had ? margin : 0.f); // (the one it has, ahead by the margin)
        // flathand3: while the hand is out (keep > 0), another button takes it over within the keep cone too
        // (vr_flat_press_switch_wide): between two buttons of a row the hand goes from one to the next, not back to
        // the chest because the next is not yet inside the narrower cone that starts a reach.
        const bool wide = had || (keep > 0 && vr_flat_press_switch_wide.value != 0.f);
        if (d > distMost + (had ? keepDist : 0.f) || off > coneMost + (wide ? keepCone : 0.f) || ranked >= bestOff)
        {
            continue;
        }
        if (!progs::buttonPressable(e) || !seen(e, eye, (lo + hi) * 0.5f, player))
        {
            continue;
        }
        best    = i;
        bestOff = ranked;
        seenOut = Seen{.lo = lo, .hi = hi, .dist = d, .angle = off};
    }
    return best;
}

// (flatpressmp) Per client slot: the button the server's detection has this flatscreen player's hand reaching for (its
// edict, 0 none) and how long it has been out of sight (the grace's clock, flathand3's as apply's for the host).
// serverFrame updates it. VR_WriteFlatPress sends active reaches, then a short burst of clears.
// serverReset clears the slot for a new connection.
struct ServerReach
{
    bool      flat{false}; // his move carries the flatscreen bit
    int       sent{0};
    int       clearLeft{0}; // unreliable clears left to send after sr.sent returns to 0
    float     lostFor{0.f};
    glm::vec3 lo{0.f}, hi{0.f}; // the button's box, sent to him with the edict (VR_WriteFlatPress): a func_button is
                                // a brush, never replicated to the client, so the message carries it
};

seat::PerConnection<ServerReach, seat::Replication::Replicated> reachStates{"remote button reach"};
// (flatpressmp) Forgotten with the server's world (a new server, a changelevel): the buttons' edict numbers are the
// old map's (on the new one a slot is another edict), as gemrev 8's for the client's state above.
void flatpressServerWorldReset()
{
    for (int i = 0; i < MAX_SCOREBOARD; ++i)
        reachStates.get(i) = {};
}
mem::Reset flatpressServerWorldReset_{"flatpress-server",
                                      mem::ResetEvent::ServerWorld,
                                      mem::ResetPhase::State,
                                      &flatpressServerWorldReset}; // seat-shared: a registration, not state

} // namespace


namespace qvr::flatpress::detail
{
void reportMap()
{
    if (!sv.active)
    {
        return;
    }
    // The map's buttons: those a hand presses (pressable now or not) and those shot.
    const progs::ServerVm vm;
    int                   hand = 0, ready = 0, shot = 0;
    for (int i = 1; i < qcvm->num_edicts; i++)
    {
        edict_t* e = EDICT_NUM(i);
        if (e->free || ZA_STRCMP(PR_GetString(e->v.classname), "func_button"))
        {
            continue;
        }
        const bool byHand = progs::handButton(e);
        hand += byHand ? 1 : 0;
        ready += byHand && progs::buttonPressable(e) ? 1 : 0;
        shot += !byHand && e->v.health > 0.f ? 1 : 0;
        if (!byHand && e->v.health > 0.f)
        {
            Con_Printf("flatpress: shot button %d at %.0f %.0f %.0f\n", i, e->v.absmin[0], e->v.absmin[1], e->v.absmin[2]);
        }
    }
    Con_Printf("flatpress: %s: %d hand buttons (%d pressable now), %d shot buttons\n", sv.name, hand, ready, shot);
}

Detection detect(int seat, const glm::vec3& eye, const glm::vec3& dir, const Reach& rs)
{
    Detection result{};
    auto*     player = progs::loopbackPlayer(seat);
    if (!player || !progs::bindings().Button_Handtouch)
        return {.lostWhy = 4};
    const progs::ServerVm vm;
    result.player  = NUM_FOR_EDICT(player);
    result.ent     = lookedAt(eye, dir, rs.share > 0.f ? rs.ent : 0, player, result.candidate);
    result.lo      = rs.lo;
    result.hi      = rs.hi;
    result.lostWhy = rs.ent >= qcvm->num_edicts ? 4 : 0;
    // The box of the button reached for, read each frame (it moves in as it is pressed).
    if (rs.ent > 0 && rs.ent < qcvm->num_edicts && !EDICT_NUM(rs.ent)->free)
    {
        result.lo = geom::vec(EDICT_NUM(rs.ent)->v.absmin);
        result.hi = geom::vec(EDICT_NUM(rs.ent)->v.absmax);
    }
    // flathand3 (his flat note 2026-12-05: strafing along vrstart's campaign row, the hand back near the chest
    // between two buttons): the button reached for, no longer looked at and none other instead, keeps the hand out
    // for vr_flat_press_grace while it is still pressable (pressed, it lets go at once as before); another button
    // looked at meanwhile takes over (the switch's blend and the glide carry the hand across).
    if (result.ent == 0 && rs.ent > 0 && rs.share > 0.f && rs.want && rs.ent < qcvm->num_edicts)
    {
        edict_t* const  e = EDICT_NUM(rs.ent);
        const glm::vec3 m = (result.lo + result.hi) * 0.5f;
        glm::vec3       point, normal;
        nearestFace(result.lo, result.hi, eye, point, normal);
        result.lostWhy = (glm::distance(eye, point) > vr_flat_press_dist.value + vr_flat_press_keep_dist.value ? 1 : 0) |
                         (degreesBetween(dir, m - eye) > vr_flat_press_cone.value + vr_flat_press_keep_cone.value ? 2 : 0) |
                         (e->free || !progs::buttonPressable(e) ? 4 : 0) |
                         (player && !e->free && !seen(e, eye, m, player) ? 8 : 0);
    }
    return result;
}
} // namespace qvr::flatpress::detail
namespace qvr::flatpress
{

void serverFrame()
{
    // (flatpressmp) Multiplayer only, and only where someone joins: the host's own reach is found in apply (its client
    // is this machine, the buttons read off its server VM); a joining client has no server VM to read the buttons on,
    // so the server finds his reach here and sends it to him alone (QVR_SVC_FLATPRESS, VR_WriteFlatPress). Unreliable,
    // refreshed every frame until his reach ends. His client also times out a stale reach.
    if (!sv.active || svs.maxclients <= 1 || !(sv.protocolflags & PRFL_QUAKEVR))
    {
        return;
    }
    const progs::ServerVm vm;
    const float           dt = za::clamp(host_frametime, 0.0, 0.1);

    for (int i = 0; i < svs.maxclients; i++)
    {
        const client_t& c  = svs.clients[i];
        ServerReach&    sr = reachStates.get(i);
        const VrMove* const m = !c.active || !c.spawned || !c.edict || server::isBot(i) || progs::loopbackSeat(c.edict) >= 0
                                    ? nullptr
                                    : server::clientMove(c.edict);
        if (!m || (m->vrBits0 & protocol::moveFlatplayBit) == 0)
        {
            sr = {}; // (the host's own slot, a bot's, or one not in flatscreen play: nothing of his to tell)
            continue;
        }
        sr.flat = true;
        // His eye and his view's direction: the origin the server walks him by and its view offset, the angles his move
        // sent (v_angle, as the avatar draws him). (The host's own detection reads the crosshair ray off the drawn
        // hands: a joining client's hands are not here to read, so the view's direction stands in for it.)
        const glm::vec3 eye = geom::vec(c.edict->v.origin) + geom::vec(c.edict->v.view_ofs);
        glm::vec3       fwd, right, up;
        hands::angleVectors(geom::vec(c.edict->v.v_angle), fwd, right, up);
        Seen      seenNow;
        const int found = lookedAt(eye, fwd, sr.sent, c.edict, seenNow);
        if (found > 0)
        {
            sr.sent    = found;
            sr.lo      = seenNow.lo;
            sr.hi      = seenNow.hi;
            sr.lostFor = 0.f;
            continue;
        }
        // flathand3's grace, as apply's for the host: the button he had, no longer looked at, stays his while it is
        // still pressable and within the keep limits; pressed, hidden or out of reach, it lets go at once.
        if (sr.sent > 0 && sr.sent < qcvm->num_edicts)
        {
            edict_t* const  e  = EDICT_NUM(sr.sent);
            const glm::vec3 lo = geom::vec(e->v.absmin), hi = geom::vec(e->v.absmax);
            const glm::vec3 m0 = (lo + hi) * 0.5f;
            glm::vec3       point, normal;
            nearestFace(lo, hi, eye, point, normal);
            const int lostWhy = (glm::distance(eye, point) > vr_flat_press_dist.value + vr_flat_press_keep_dist.value ? 1 : 0) |
                                (degreesBetween(fwd, m0 - eye) > vr_flat_press_cone.value + vr_flat_press_keep_cone.value
                                     ? 2
                                     : 0) |
                                (e->free || !progs::buttonPressable(e) ? 4 : 0) | (!seen(e, eye, m0, c.edict) ? 8 : 0);
            sr.lostFor += dt;
            if (sr.lostFor <= za::clamp(vr_flat_press_grace.value, 0.f, 2.f) && (lostWhy & 4) == 0)
            {
                sr.lo = lo; // (kept: the same button again next frame, its box current as it moves in)
                sr.hi = hi;
                continue;
            }
        }
        // (flatpressmp) The reach's end: he keeps the flatscreen bit (he is still in flatscreen play), so the 0 is sent
        // to him too -- his hand eases back off it (a lost message is found again next frame, as the button's is).
        sr.sent    = 0;
        sr.lostFor = 0.f;
        sr.lo      = {};
        sr.hi      = {};
    }
}
bool watched(int buttonNum)
{
    if (buttonNum > 0 && (detail::localWatch(buttonNum) || detail::testWatches(buttonNum)))
    {
        return true;
    }
    // (flatpressmp) A joining client's button (the server's detection, reachStates): watched too, so a touch of his
    // hand on it is counted and told of as the host's is (his reach is found on the server's VM, vr_flatpress.cpp
    // serverFrame; this machine's rs holds only this seat's).
    for (int i = 0; i < svs.maxclients; ++i)
    {
        const auto& sr = reachStates.get(i);
        if (sr.flat && sr.sent == buttonNum)
        {
            return true;
        }
    }
    return false;
}

void fired(int buttonNum, int hand)
{

    detail::localFired(buttonNum, hand);
    detail::testFired(buttonNum, hand);
    if (vr_flatplay_debug.value != 0.f)
    {
        Con_Printf("flatpress: button %d fired by %s\n",
                   buttonNum,
                   hand == 3           ? "a weapon's poke"
                   : hand == 2         ? "the body"
                   : hand == HAND_MAIN ? "the main hand"
                                       : "the off hand");
    }
}

} // namespace qvr::flatpress

extern "C" int VR_FlatPressClaims(edict_t* player, edict_t* button)
{
    return player && button && !player->free && !button->free &&
                   qvr::flatpress::claims(NUM_FOR_EDICT(player), NUM_FOR_EDICT(button))
               ? 1
               : 0;
}

namespace qvr::flatpress
{

bool refuses(int playerNum, int buttonNum)
{
    // (both from QC's own entities: the world for none)
    if (playerNum <= 0 || buttonNum <= 0 || !vrOnly(EDICT_NUM(buttonNum)))
    {
        return false;
    }
    // (hands tracked and no flat play: a headset's session, vr_client.cpp)
    const VrMove* const m = server::clientMove(EDICT_NUM(playerNum));
    return !m || (m->buttons & protocol::QVR_BUTTON_HANDSTRACKED) == 0 || (m->vrBits0 & protocol::moveFlatplayBit) != 0;
}

bool claims(int playerNum, int buttonNum)
{
    if (vr_flat_press_hand_only.value == 0.f || buttonNum <= 0)
    {
        return false;
    }
    if (detail::localClaim(playerNum, buttonNum))
        return true;
    const VrMove* const m = playerNum > 0 && playerNum < qcvm->num_edicts ? server::clientMove(EDICT_NUM(playerNum)) : nullptr;
    return m && m->pressButton == buttonNum && m->pressHand >= 0;
}

} // namespace qvr::flatpress

extern "C" void VR_WriteFlatPress(sizebuf_t* msg, client_t* client)
{
    // (flatpressmp) QVR_SVC_FLATPRESS, the button this player's hand reaches for, to his own client alone (sv_main.c's
    // SV_SendClientDatagram): unreliable while he reaches and for three clears afterwards.
    // The host's own (loopback: his client is this machine, apply finds his
    // reach) and anyone the server tells nothing of: nothing sent.
    if (!sv.active || !(sv.protocolflags & PRFL_QUAKEVR) || !client)
    {
        return;
    }
    const int slot = static_cast<int>(client - svs.clients);
    if (slot < 0 || slot >= svs.maxclients || !reachStates.get(slot).flat)
    {
        return;
    }
    ServerReach& sr = reachStates.get(slot);
    if (sr.sent != 0)
    {
        sr.clearLeft = 3;
    }
    else if (sr.clearLeft <= 0)
    {
        return; // (idle: no button reached and clears already sent)
    }
    if (msg->cursize + 30 > msg->maxsize)
    {
        return; // (no room this frame: the next one tells again)
    }
    if (sr.sent == 0)
    {
        sr.clearLeft--;
    }
    MSG_WriteByte(msg, protocol::svc_quakevr);
    MSG_WriteByte(msg, protocol::QVR_SVC_FLATPRESS);
    MSG_WriteShort(msg, slot + 1); // (the player's edict, as QVR_SVC_AVATAR's)
    MSG_WriteShort(msg, sr.sent);
    // (flatpressmp) The button's box with it: a func_button is a brush, never replicated to the client, so the message
    // carries the box his hand is posed towards (parseReach reads them back; 0 button: they are 0, unused).
    MSG_WriteFloat(msg, sr.lo.x);
    MSG_WriteFloat(msg, sr.lo.y);
    MSG_WriteFloat(msg, sr.lo.z);
    MSG_WriteFloat(msg, sr.hi.x);
    MSG_WriteFloat(msg, sr.hi.y);
    MSG_WriteFloat(msg, sr.hi.z);
}
