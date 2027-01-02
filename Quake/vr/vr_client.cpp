// vr_client.cpp -- client side of the Quake VR protocol extensions (see vr_protocol.hpp):
// VR input commands, building the VR move from tracking, and parsing VR server data.

#include "vr_setup_hosted.hpp"
#include "vr_flail_pose.hpp"
#include "vr_revspin.hpp"
#include "q_types.h"
#include "vr_hand.hpp"
#include "vr_agarmor.hpp"
#include "vr_mpavatar.hpp"
#include "vr_voicechat.hpp"
#include "vr_navfollow.hpp"
#include "vr_netmove_client.hpp"
#include "vr_predict_client.hpp"
#include "vr_netsnap_client.hpp"
#include "vr_netragdoll.hpp"
#include "vr_mpdownload.hpp"
#include "vr_mapcheck.hpp"
#include "vr_geomod_net.hpp"
#include "vr_portals.hpp"
#include "vr_ladders.hpp"
#include "vr_shootlights.hpp"
#include "vr_clientprefs.hpp"
#include "vr_playercolour.hpp"
#include "vr_playerscheme.hpp"
#include "vr_arenaxray.hpp"
#include "vr_attach.hpp"
#include "vr_humlook.hpp"
#include "vr_meleeshow.hpp"
#include "vr_coopmarkers.hpp"
#include "vr_climbrope.hpp"
#include "vr_modelmetadata.hpp"
#include "vr_client.hpp"
#include "vr_savefx.hpp"
#include "vr_armrun_hosted.hpp"
#include "vr_handsource.hpp"
#include "vr_adcrossbow.hpp"
#include "vr_adguns.hpp"
#include "vr_blood.hpp"
#include "vr_bttrails.hpp"
#include "vr_chainsaw.hpp"
#include "vr_collectfx.hpp"
#include "vr_held.hpp"
#include "vr_decals.hpp"
#include "vr_drawblend.hpp"
#include "vr_drillfx.hpp"
#include <glm/fwd.hpp>
#include <glm/geometric.hpp>
#include <glm/matrix.hpp>
#include "q_limits.h"
#include "common.h"
#include "bspfile.h"
#include "mathlib.h"
#include "protocol.h"
#include "net.h"
#include "cmd.h"
#include "console.h"
#include "render.h"
#include "q_sound.h"
#include "client.h"
#include "gl_model.h"
#include "glquake.h"
#include "host.h"
#include "Zancle/Base/Strlen.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "vr_engine_render.hpp"
#include "vr_agarms.hpp"
#include "vr_flashlight.hpp"
#include "vr_lighter.hpp"
#include "vr_gunfx.hpp"
#include "vr_weapon_ids.h"
#include "vr_flatplay.hpp"
#include "vr_flatkick.hpp"
#include "vr_flatpress.hpp"
#include "vr_flatprocreload.hpp"
#include "vr_flatsight.hpp"
#include "vr_flatxhair.hpp"
#include "vr_flycam.hpp"
#include "vr_particles.hpp"
#include "vr_fireparticles.hpp"
#include "vr_flamewobble.hpp"
#include "vr_brainjiggle.hpp"
#include "vr_hash.hpp"
#include "vr_particle_events.hpp"
#include "Zancle/Base/BitCast.hpp"
#include "Zancle/Base/Memcpy.hpp"
#include "vr_walltorch.hpp"
#include "cvars/vr_cvars_debug.hpp"
#include "cvars/vr_cvars_misc_c.hpp"
#include "cvars/vr_cvars_misc_d.hpp"
#include "cvars/vr_cvars_misc_e.hpp"
#include "cvars/vr_cvars_misc_f.hpp"
#include "cvars/vr_cvars_misc_g.hpp"
#include "cvars/vr_cvars_misc_s.hpp"
#include "cvars/vr_cvars_mp.hpp"
#include "tunables/vr_tunables_grapple.hpp"
#include "vr_flick.hpp"
#include "vr_gore.hpp"
#include "vr_handpose.hpp"
#include "vr_hands.hpp"
#include "vr_input.hpp"
#include "vr_lancecharge.hpp"
#include "vr_lighting.hpp"
#include "vr_main.hpp"
#include "vr_mem.hpp"
#include "vr_modelcollide.hpp"
#include "vr_selfcollide.hpp"
#include "vr_move.hpp"
#include "vr_body.hpp"
#include "vr_bodyaction_view.hpp"
#include "vr_posing.hpp"
#include "vr_rope.hpp"
#include "vr_protocol.hpp"
#include "vr_effect_order.hpp"
#include "vr_bloodstream.hpp"
#include "vr_client_scene.hpp"
#include "vr_testkit.hpp"
#include "vr_netquat.hpp"
#include "vr_ragdoll.hpp"
#include "vr_adtank.hpp"
#include "vr_adtank_hosted.hpp"
#include "vr_serverrules.hpp"
#include "vr_servertext.hpp"
#include "vr_ownvolume.hpp"
#include "vr_shells.hpp"
#include "vr_gunsfx.hpp"
#include "vr_explosiondebris.hpp"
#include "vr_shock.hpp"
#include "vr_stealth.hpp"
#include "vr_smoulder.hpp"
#include "vr_comfortfade.hpp"
#include "vr_lowceil.hpp"
#include "vr_deathview.hpp"
#include "vr_teleport.hpp"
#include "vr_tips.hpp"
#include "vr_throw.hpp"
#include "vr_trace_client.hpp"
#include "vr_twohand.hpp"
#include "vr_view.hpp"
#include "vr_slimelegs.hpp"
#include "vr_walljump.hpp"
#include "vr_weapons.hpp"
#include "vr_weaponfx.hpp"
#include "vr_weight.hpp"
#include "vr_worldtext.hpp"
#include "vr_wounds.hpp"
#include "vr_goresound.hpp"
#include "vr_hitreact.hpp"
#include "vr_rigseq.hpp"
#include "vr_melee_shared.h"
#include "vr_toolgun.hpp"
#include "vr_gatetransition.hpp"
#include "vr_geom.hpp"
#include "vr_slide.hpp"

#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strstr.hpp"
#include "Zancle/Container/InPlaceVector.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Fmod.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "vr_api_core.h"
#include "vr_api_runtime.h"
#include "vr_api_proto.h"

#include "vr_seat.hpp"
#include "vr_seat_dispatch.hpp"
#include "vr_gear_net.hpp"
#include "vr_entlists.hpp"

namespace qvr::gearNet
{
void captureLamp(const SeatCtx& ctx, VrMove& move)
{
    // Monster senses still need the flashlight beam in single player.
    move.lampLit = flashlight::beamNow(move.lampLens, move.lampDir, move.lampRange, move.lampCos);
    if (ctx.client().maxclients > 1)
    {
        if (!move.lampLit)
            move.lampLens = move.origin;
        flashlight::netLamp(move.lamp);
        if (move.lamp.flags & VrDrawnLamp::placedBit)
            move.lamp.origin += view::netDrawnShift(move.origin);
        else
            move.lamp.origin = move.origin;
    }
}

void captureLighter(const SeatCtx&, VrMove& move)
{
    // The local server also needs a lit wick. writeMove handles the loose pose.
    lighter::writeMove(move);
}
} // namespace qvr::gearNet

using namespace qvr;
using namespace qvr::protocol;


namespace
{

[[nodiscard]] float poseClockOf(double poseTime); // (below, by the seat's state it keeps)

// The game code's QVR_VRBITS0_*.
enum VrBits0 : int
{
    VRBITS0_TELEPORTING           = 1 << 0,
    VRBITS0_OFFHAND_GRABBING      = 1 << 1,
    VRBITS0_OFFHAND_PREVGRABBING  = 1 << 2,
    VRBITS0_MAINHAND_GRABBING     = 1 << 3,
    VRBITS0_MAINHAND_PREVGRABBING = 1 << 4,
    VRBITS0_2H_AIMING             = 1 << 5,
    // (1 << 6 .. 1 << 9: the hands' reload buttons held, and before; never sent since noreloadbtn, his words
    // 2026-12-03: "remove the reload buttons completely from VR".)
    VRBITS0_OFFHAND_RELOADFLICKING      = 1 << 10,
    VRBITS0_OFFHAND_PREVRELOADFLICKING  = 1 << 11,
    VRBITS0_MAINHAND_RELOADFLICKING     = 1 << 12,
    VRBITS0_MAINHAND_PREVRELOADFLICKING = 1 << 13,
    // (Not a QC bit: this client plays flatscreen, -flatscreenmode; the server takes it out of the bits and sets the
    // player's .vr_flatscreen: vr_server.cpp, protocol::moveFlatplayBit.)
    VRBITS0_FLATPLAY   = protocol::moveFlatplayBit,
    VRBITS0_FLATCROUCH = protocol::moveFlatCrouchBit,
    VRBITS0_FLATPRONE  = protocol::moveFlatProneBit,
};

// ----------------------------------------------------------------------------
// Input commands: +offhandattack and the per-hand +grab/+flickreload buttons.

struct HandButtons
{
    bool grab{false};
    bool flickReload{false};
};

struct SeatClientButtons // the seat's (seat::Part::ClientButtons; splitscreen phase 5)
{
    HandButtons leftButtons, rightButtons;
    bool        offhandAttack        = false;
    bool        offhandAttackImpulse = false; // pressed and released between two moves
    bool        moveLmb = false; // this move's +attack as cl_input.c read it (VR_MoveMainFire), for the off hand's bit
};
SeatClientButtons& seatButtons()
{
    return qvr::seat::part<SeatClientButtons>(qvr::seat::current(), qvr::seat::Part::ClientButtons);
}

// HAND_OFF is the left controller (vr_backend.hpp).
[[nodiscard]] HandButtons& handButtons(int hand)
{
    return hand == HAND_OFF ? seatButtons().leftButtons : seatButtons().rightButtons;
}

// Whether a hand grips: its controller's grip key, or a flatscreen hand, which is closed. -flatscreenmode has no grip
// to hold (its keys are E, 1 and 2, V) and its hands are drawn holding, so this is reported as held: every hold check
// in the game code asks for the gripping bit (QC weapons.qc VRWeaponLetGo, vr_carry.qc), and without it a flatscreen
// player lets go of a weapon or a carried thing on the frame it arrives in.
[[nodiscard]] bool gripping(int hand)
{
    return handButtons(hand).grab || flatplay::active();
}

// The hand a hand's button command acts on: its own, or with Swap Face Buttons (vr_button_swap) the other one when the
// key that ran it came from the other controller's button (a +flickreload or +grab key's
// command acts on the hand pressed; his words 2026-11-24 "Yes, follow the hand"). The key is the command's argument
// (Key_Event adds it to a +command and its -command); typed without one, its own hand.
[[nodiscard]] int commandHand(int hand)
{
    const int key = Cmd_Argc() > 1 ? Q_atoi(Cmd_Argv(1)) : 0;
    return input::mirroredKey(key) ? 1 - hand : hand;
}

#define QVR_BUTTON_COMMANDS(name, hand, member)        \
    void name##Down_f()                                \
    {                                                  \
        handButtons(commandHand(hand)).member = true;  \
    }                                                  \
    void name##Up_f()                                  \
    {                                                  \
        handButtons(commandHand(hand)).member = false; \
    }

QVR_BUTTON_COMMANDS(GrabLeft, HAND_OFF, grab)
QVR_BUTTON_COMMANDS(GrabRight, HAND_MAIN, grab)
QVR_BUTTON_COMMANDS(FlickReloadLeft, HAND_OFF, flickReload)
QVR_BUTTON_COMMANDS(FlickReloadRight, HAND_MAIN, flickReload)

// By role rather than side: what the controller keys are bound to (quakevr/default.cfg).
QVR_BUTTON_COMMANDS(GrabMain, HAND_MAIN, grab)
QVR_BUTTON_COMMANDS(GrabOff, HAND_OFF, grab)
// (No reload button commands in VR since noreloadbtn, his words 2026-12-03: "there should be no manual reload button
// whatsoever": +reloadmain/+reloadoff/+reloadleft/+reloadright are gone; a config's binds to them are cleared at
// bindings version 5, vr_input.cpp migrateReloadBinds. Flat play's reload is its own key, vr_flat_key_reload.)

#undef QVR_BUTTON_COMMANDS

void OffhandAttackDown_f()
{
    seatButtons().offhandAttack        = true;
    seatButtons().offhandAttackImpulse = true;
}

void OffhandAttackUp_f()
{
    seatButtons().offhandAttack = false;
}

// ----------------------------------------------------------------------------
// Move


// The throw estimate taken when each hand let go.
struct SeatClientThrown // the seat's (seat::Part::ClientThrown; splitscreen phase 5)
{
    bool               wasGrabbing[2]{false, false};
    bool               thrownValid[2]{false, false};
    throwing::Estimate thrown[2];
};
SeatClientThrown& seatThrown(qvr::seat::Seat& s)
{
    return qvr::seat::part<SeatClientThrown>(s, qvr::seat::Part::ClientThrown);
}
SeatClientThrown& seatThrown()
{
    return seatThrown(qvr::seat::current());
}

// A gun carried by its pump (the hand-off) has no aim, so the view gives it no muzzle; the melee and the parry
// (QC vr_melee.qc) need its line all the same. Each weapon's muzzle is kept in the frame of the hand holding it
// (forward, right, up; per slot, mirrored or not) while it is held normally, and put where the carried gun is drawn.
struct MuzzleOffset
{
    bool      valid = false;
    glm::vec3 local{0.f};
};
// seat-shared: the weapons' settings
za::Vector<MuzzleOffset> muzzleOffsets; // slot * 2 + mirrored

// The throw estimate hand `h`'s move carries (buildMove) and `latest`, its newest sample's time. Every move carries
// one: while grabbing, as if let go now (the helping hand of a two-handed throw); once let go, the one taken at the
// release, until the next grab (the server throws with the move that carries the release, or a later one).
[[nodiscard]] throwing::Estimate throwEstimateFor(int h, const hands::State& hs, double& latest)
{
    const bool grabbing = gripping(h);
    latest              = throwing::latestTime(h);
    if (seatThrown().wasGrabbing[h] && !grabbing)
    {
        const double at = throwing::releaseAt(h);
        if (!held::bothHandsThrow(h, at, true, seatThrown().thrown[h])) // a prop held in both hands: its own motion
        {
            seatThrown().thrown[h] = throwing::release(1 << h, at);
        }
        seatThrown().thrownValid[h] = true;

        if (vr_debug_throw.value)
        {
            const throwing::Estimate& e = seatThrown().thrown[h];
            Con_Printf("throw %s: %.2f m/s (%.2f %.2f %.2f), spin %.1f rad/s, hand now %.2f m/s\n",
                       h == HAND_MAIN ? "main" : "off",
                       glm::length(e.vel),
                       e.vel.x,
                       e.vel.y,
                       e.vel.z,
                       glm::length(e.angVel),
                       glm::length(hs.vel[h]));
            if (e.gain > 0.f) // slow motion, or the slowed hands catching up after it
            {
                Con_Printf(
                    "  slow motion: the stroke %.3f m in %.2f s, peak %.2f m/s real, tempo %.3f s: gain x%.2f "
                    "(windows x%.2f; the slowed hand %.1f deg off, %.2f m behind)\n",
                    e.travel,
                    e.strokeTime,
                    e.peak,
                    e.tempo,
                    e.gain,
                    e.rate,
                    e.aimTurn,
                    e.lag);
            }
            if (vr_debug_throw.value >= 2.f)
            {
                Con_Printf("  released %.0f ms after the peak, sent %.0f ms after the release\n",
                           (at - e.time) * 1000.0,
                           (latest - at) * 1000.0);
            }
        }
    }
    if (grabbing)
    {
        seatThrown().thrownValid[h] = false;
    }
    seatThrown().wasGrabbing[h] = grabbing;

    throwing::Estimate e;
    if (seatThrown().thrownValid[h])
    {
        e = seatThrown().thrown[h];
    }
    else if (!held::bothHandsThrow(h, latest, false, e))
    {
        e = throwing::estimate(h);
    }
    return e;
}

[[nodiscard]] glm::vec3 handMuzzle(const hands::State& hs, int h)
{
    const int slot = weapons::heldSlot(h);
    if (slot < 0)
    {
        return hs.pos[h] + hands::forward(hs.rot[h]) * 8.f;
    }
    if (muzzleOffsets.size() <= static_cast<za::SizeT>(slot * 2 + 1))
    {
        muzzleOffsets.resize(slot * 2 + 2);
    }
    // As drawn by the last render, carried along with the hand since (hands::State::placedFrom: after a map load, a
    // load or a teleport the last render's muzzle is where the hand was, and the server's line from the hand to it
    // crossed the map). And turned with the play space: a snap turn (or the stick's) since the render turned the hand
    // and the blade about the body, and the server's line from the hand to a muzzle left where the turn began put the
    // gibs on a blade a frame off it, 48 cm on a 45-degree snap (vr_embed_probe_skewj). Flatscreen play's muzzle is
    // already carried with the hand's turn (and aimed: vr_flatsight.cpp keepMuzzle sets it for this move).
    const glm::vec3 since = hs.pos[h] - hs.placedFrom[h];
    if (hs.muzzleValid[h])
    {
        const glm::vec3 muzzle = flatplay::active() ? hs.muzzle[h] + since : hands::carriedSincePlaced(hs, h, hs.muzzle[h]);
        glm::vec3 f, r, u;
        hands::angleVectors(hs.visualRot[h], f, r, u);
        const glm::vec3 d                                 = muzzle - hs.pos[h];
        muzzleOffsets[slot * 2 + (h == HAND_OFF ? 1 : 0)] = {true, {glm::dot(d, f), glm::dot(d, r), glm::dot(d, u)}};
        return muzzle;
    }
    // Carried off its handle: its tip as drawn (anywhere on it, it may never have been held by its handle).
    glm::vec3 carriedPos, carriedRot, carriedTip;
    bool      carriedMirrored = false;
    if (twohand::carrying(h) && view::carriedWeaponPose(h, carriedPos, carriedRot, carriedMirrored, carriedTip))
    {
        return carriedTip + since;
    }
    twohand::HeldAs held{hs.pos[h], hs.visualRot[h], h == HAND_OFF};
    if (twohand::carrying(h) && twohand::carriedWeapon(hs, h, held))
    {
        const MuzzleOffset& same  = muzzleOffsets[slot * 2 + (held.mirrored ? 1 : 0)];
        const MuzzleOffset& other = muzzleOffsets[slot * 2 + (held.mirrored ? 0 : 1)];
        if (same.valid || other.valid)
        {
            glm::vec3 local = same.valid ? same.local : other.local;
            if (!same.valid)
            {
                local.y = -local.y; // held in the other hand: mirrored
            }
            return held.pos + hands::redirect(local, held.rot);
        }
    }
    return hs.pos[h] + hands::forward(hs.rot[h]) * 8.f;
}

// The weapon posing mode's held move: the hands as they were when it began (buildMove, the client's frame).
struct SeatClientUnposed // the seat's (seat::Part::ClientUnposed; splitscreen phase 5)
{
    VrMove unposed;
};
SeatClientUnposed& seatUnposed()
{
    return qvr::seat::part<SeatClientUnposed>(qvr::seat::current(), qvr::seat::Part::ClientUnposed);
}

// buildMove's phases: a hand's part of the move.
void handMove(VrMove& move, const hands::State& hs, int h)
{
    VrHandMove& hand = move.hands[h];
    hand.pos         = hs.pos[h];
    hand.tracked     = hs.pos[h] - handpose::wallPush(h);
    hand.rot         = hs.rot[h];

    double                   latest = 0.0;
    const throwing::Estimate e      = throwEstimateFor(h, hs, latest);
    hand.vel                        = hs.vel[h];
    hand.ownVel                     = hs.ownVel[h];
    hand.velMag                     = glm::length(hs.vel[h]);
    hand.throwVel                   = e.vel;
    hand.angVel                     = e.angVel;
    hand.throwFlick                 = e.flick;
    hand.throwPos                   = e.pos;
    hand.throwAge                   = static_cast<float>(za::max(0.0, latest - e.time));
    // A hand whose motion this frame is synthesized (vr_handsource.hpp: the flat-screen look, a lean, the wall tilt)
    // sends none: the server's gestures that go by the velocities (a force grab's flick, the revolver's push, a
    // reload's toss, a crate burst by the hand) see a still hand, and the ones that go by the poses ask .handsynth (QC
    // VR_HandMotionTracked). Its throw's estimate stays: letting go is a button.
    if (!handsource::gestures(h))
    {
        hand.vel = hand.ownVel = hand.angVel = glm::vec3{0.f};
        hand.velMag                          = 0.f;
    }

    move.hotspots[h] = static_cast<za::U8>(hs.hotspot[h]);

    // Muzzles come from the weapon models (vr_view.cpp), as of the last rendered frame, moved with the hand since;
    // a carried gun's from where it is drawn (handMuzzle). The loading port as the muzzle.
    move.muzzlePos[h] = handMuzzle(hs, h);
    // The Crystal Lance shoots from its middle crystal's tip as drawn (lance3; the bolt is drawn from there:
    // lancebolt), whichever way it is held.
    glm::vec3 tip;
    if (hs.muzzleValid[h] && lancecharge::boltStart(cl.viewentity, h, hs.muzzle[h], tip))
    {
        move.muzzlePos[h] += tip - hs.muzzle[h];
    }
    move.loadPort[h] = hs.loadPortValid[h] ? hs.loadPort[h] + (hs.pos[h] - hs.placedFrom[h]) : hs.pos[h];
    // Flat-screen play's procedural reload: where its free hand aims the round (prlmove).
    (void)flatprocreload::portNow(hs, h, move.loadPort[h]);
    move.loadPortAxis[h] = hs.loadPortValid[h] ? hs.loadPortAxis[h] : glm::vec3{0.f};
    move.loadPortFace[h] = hs.loadPortValid[h] ? hs.loadPortFace[h] : glm::vec3{0.f};
    move.launchOfs[h]    = adcrossbow::launchOffset(h); // (the AD crossbow's bolt as drawn; zero: the muzzle)
    // Its magazine's box the same way (none: all zero).
    for (int i = 0; i < 4; i++)
    {
        move.magBox[h][i] = hs.magBoxValid[h] ? hs.magBox[h][i] : glm::vec3{0.f};
    }
    if (hs.magBoxValid[h])
    {
        move.magBox[h][0] += hs.pos[h] - hs.placedFrom[h];
    }

    // Where its shots go: the aim turned by the weapon's Shot Pitch and Yaw (the drawn weapon doesn't move).
    move.shotRot[h] = view::heldShotAngles(hs.rot[h], h); // (a flipped pole weapon: the way it is drawn, lance3)
    // Flatscreen play: a gun a wall turned shoots the way its muzzle points (vr_flat_wall_shot; its muzzle is the drawn
    // one: flatsight's keepMuzzle).
    move.shotRot[h] = flatsight::wallShotAngles(h, move.shotRot[h]);
}

// The VR bits (current state only).
void setVrBits(const SeatCtx& ctx, VrMove& move, const hands::State& hs)
{
    int        bits = 0;
    const auto set  = [&](bool on, int bit)
    {
        if (on)
        {
            bits |= bit;
        }
    };
    set(gripping(HAND_OFF), VRBITS0_OFFHAND_GRABBING);
    set(gripping(HAND_MAIN), VRBITS0_MAINHAND_GRABBING);
    // (Not with the other hand on its barrel or anywhere on it: flick::allowed.)
    // (The super shotgun pried open or lifted shut with both hands on it: the other hand's bit, the front one's, so
    // that the server tells it from a flick: flick::pried; QC vr_reload.qc VR_Reload_SsgFrame.)
    set(((handButtons(HAND_OFF).flickReload || flick::flicking(ctx, HAND_OFF)) && flick::allowed(HAND_OFF)) ||
            flick::pried(ctx, HAND_MAIN),
        VRBITS0_OFFHAND_RELOADFLICKING);
    set(((handButtons(HAND_MAIN).flickReload || flick::flicking(ctx, HAND_MAIN)) && flick::allowed(HAND_MAIN)) ||
            flick::pried(ctx, HAND_OFF),
        VRBITS0_MAINHAND_RELOADFLICKING);
    set(twohand::aiming(), VRBITS0_2H_AIMING);
    const teleport::Send teleports = teleport::update(ctx, hs, move.teleportTarget);
    set(teleports != teleport::Send::None, VRBITS0_TELEPORTING);
    set(teleports == teleport::Send::Through, protocol::moveTeleportThroughBit);
    set(flatplay::active(), VRBITS0_FLATPLAY);
    set(flatplay::crouchHeld(), VRBITS0_FLATCROUCH); // (the key: let go, the server tries standing at once)
    set(flatplay::proneHeld(), VRBITS0_FLATPRONE);   // (separate from crouch: never starts a slide)
    // (A headset: the same bit is its slide gesture, vr_slide: protocol::moveSlideBit; vr_input.cpp, vr_slide.cpp.)
    set(!flatplay::active() && vr_slide.value != 0.f && slide::gestureHeld(), VRBITS0_FLATCROUCH);
    move.vrBits0 = static_cast<za::U16>(bits);
    if (!flatplay::active() && armrun::hosted::runningArms(ctx.index()))
        move.armStroke = armrun::hosted::armsInTurn(ctx.index()) ? 2 : 1;
    else
        move.armStroke = 0;
}

// The buttons: the off hand's attack, the tracked hands, busy hands, the face buttons held.
void setButtons(VrMove& move)
{
    // Flatscreen play routes the mouse's buttons by what the hands hold (flatplay::routeFire: one weapon, the right
    // button is the ironsight's and fires nothing; a shot held while a procedural reload's end turns the gun:
    // flatprocreload::sendFire).
    const bool rmb = seatButtons().offhandAttack || seatButtons().offhandAttackImpulse;
    if ((flatplay::active() ? flatprocreload::sendFire(HAND_OFF, flatplay::moveFire(HAND_OFF, seatButtons().moveLmb, rmb))
                            : rmb) &&
        !revspin::holdsFire(HAND_OFF)) // (the revolver's spin has the trigger: vr_revspin.cpp)
    {
        move.buttons |= QVR_BUTTON_OFFHANDATTACK;
    }
    seatButtons().offhandAttackImpulse = false;

    if (vrActive() || flatplay::active())
    {
        // -flatscreenmode too: the game code runs its VR gameplay for a player whose hands the game poses itself
        // (QVR_VRBITS0_HANDSTRACKED; held weapons, the force grab, melee, the holsters).
        move.buttons |= QVR_BUTTON_HANDSTRACKED;
    }
    // A hand holding the flashlight (or a chainsaw's cord) does not force grab.
    move.sawCord   = chainsaw::moveBits();
    move.handDrop  = weight::dropBits();
    move.handSynth = handsource::moveBits();
    if (gearNet::held(HAND_OFF) || chainsaw::holds(HAND_OFF))
    {
        move.buttons |= QVR_BUTTON_OFFHANDBUSY;
    }
    if (gearNet::held(HAND_MAIN) || chainsaw::holds(HAND_MAIN))
    {
        move.buttons |= QVR_BUTTON_MAINHANDBUSY;
    }
    // The upper face buttons held (B/Y): the grappling hook reels in while its hand's is (QC vr_grapple.qc).
    if (input::secondaryHeld(HAND_OFF))
    {
        move.buttons |= QVR_BUTTON_OFFHANDSECONDARY;
    }
    if (input::secondaryHeld(HAND_MAIN))
    {
        move.buttons |= QVR_BUTTON_MAINHANDSECONDARY;
    }
    // The lower ones (A/X): the hook unreels while its hand's is, in the air (QC vr_grapple.qc).
    if (input::primaryHeld(HAND_OFF))
    {
        move.buttons |= QVR_BUTTON_OFFHANDPRIMARY;
    }
    if (input::primaryHeld(HAND_MAIN))
    {
        move.buttons |= QVR_BUTTON_MAINHANDPRIMARY;
    }
}

// The weapon posing mode's held move (or this move remembered as the unposed one). The flatscreen fly camera holds the
// same way (vr_flycam.cpp): his hands, their buttons and his crouch as the last move before it took off, no attack.
void poseMove(VrMove& move)
{
    const bool flying = flycam::on();
    if (posing::active() || flying)
    {
        const glm::vec3 walked = move.origin - seatUnposed().unposed.origin;
        for (int h = 0; h < HAND_COUNT; h++)
        {
            VrHandMove& hand = move.hands[h];
            hand             = seatUnposed().unposed.hands[h];
            hand.pos += walked;
            hand.tracked += walked;
            hand.throwPos += walked;
            hand.vel = hand.throwVel = hand.angVel = hand.throwFlick = hand.ownVel = glm::vec3{0.f};
            hand.velMag                                                            = 0.f;
            move.hotspots[h]                                                       = seatUnposed().unposed.hotspots[h];
            move.muzzlePos[h]    = seatUnposed().unposed.muzzlePos[h] + walked;
            move.loadPort[h]     = seatUnposed().unposed.loadPort[h] + walked;
            move.loadPortAxis[h] = seatUnposed().unposed.loadPortAxis[h];
            move.loadPortFace[h] = seatUnposed().unposed.loadPortFace[h];
            move.launchOfs[h]    = seatUnposed().unposed.launchOfs[h];
            for (int i = 0; i < 4; i++)
            {
                move.magBox[h][i] = seatUnposed().unposed.magBox[h][i];
            }
            if (seatUnposed().unposed.magBox[h][1] != glm::vec3{0.f})
            {
                move.magBox[h][0] += walked;
            }
            move.shotRot[h] = seatUnposed().unposed.shotRot[h];
        }
        // (Flying, also the state he stands in: two-handed aim, the flatscreen bits, the crouch/prone held.)
        const int kept = VRBITS0_OFFHAND_GRABBING | VRBITS0_MAINHAND_GRABBING |
                         (flying ? VRBITS0_2H_AIMING | VRBITS0_FLATPLAY | VRBITS0_FLATCROUCH | VRBITS0_FLATPRONE : 0);
        move.vrBits0   = static_cast<za::U16>(seatUnposed().unposed.vrBits0 & kept);
        move.buttons &= ~(QVR_BUTTON_OFFHANDATTACK | QVR_BUTTON_OFFHANDSECONDARY | QVR_BUTTON_MAINHANDSECONDARY |
                          QVR_BUTTON_OFFHANDPRIMARY | QVR_BUTTON_MAINHANDPRIMARY);
    }
    else
    {
        seatUnposed().unposed = move;
    }
}

[[nodiscard]] SeatCtx moveSeat()
{
    return seat::currentCtx();
}
[[nodiscard]] VrMove buildMove(const SeatCtx& ctx)
{
    VrMove move;

    // Flatscreen: the hands made again with this frame's mouse turn (they were made at the frame's start, before it):
    // the shots go where the crosshair is now, not a frame behind a turn.
    if (flatplay::active())
    {
        hands::relatch();
        if (vr_flatplay_debug.value >= 2.f)
        {
            flatplay::printMove(hands::current());
        }
    }
    const hands::State& hs = hands::current();
    if (!hs.valid)
    {
        return move;
    }

    move.headAngles = hs.headAngles;
    if (!vrActive())
    {
        // Flat screen: the server walks by these (VR_MoveAngles), so they are the view's as it is sent, as Quake's
        // .v_angle: the hands' state was taken at the frame's start, before this frame's mouse turned the view (the
        // first move after a turn went the old way, and the walk lined up with the view 80 ms late: vr_inputlag_test turn).
        move.headAngles = geom::vec(ctx.client().viewangles);
    }
    move.vrYaw     = hands::playSpaceYaw();
    move.origin    = hs.playerOrigin;
    move.headPos   = hs.head;
    move.poseClock = hs.poseTime >= 0.0 ? poseClockOf(hs.poseTime) : -1.f;
    // The monsters' senses (QC vr_stealth.qc): his lamp as lit and the light on him, as this client sees them.
    move.light = stealth::lightAt(move.origin);
    move.kick  = flatkick::sampleKick(ctx.index());
    // (The kick key's kick is its own blow, not a push.)
    if (ctx.index() == 0 && (!move.kick.flags || move.kick.tracked()) && vrActive())
    {
        slimelegs::contacts(move.legs, move.origin, view::netDrawnShift(move.origin));
        if (move.legs.shown)
            clientprefs::sendLegs(ctx, move.legs);
    }

    // The server walks the player by this over its frame (units per second).
    if (host_frametime > 0.0)
    {
        move.roomscaleMove = hands::takeRoomscaleMove() / static_cast<float>(host_frametime);
    }

    for (int h = 0; h < HAND_COUNT; h++)
    {
        handMove(move, hs, h);
    }
    // The hands and weapons as drawn (last frame's view): the other players draw them so (MP_PLAN.md, B2b). Multiplayer
    // only (the server passes them on to nobody in single player: 2 bytes).
    if (ctx.client().maxclients > 1)
    {
        // The beam and model capture below replace these offsets when present.
        move.lampLens = move.lamp.origin = move.origin;
        view::netHands(move.drawn.data());
        // (and how his body is posed under them: B2d)
        move.body.valid          = hs.valid;
        move.body.yaw            = hs.bodyYaw;
        move.body.headHeight     = hs.headHeight;
        move.body.standingHeight = hs.standingHeight;
        move.body.leanHold       = hs.leanHold;
        // (flatanimsync: his kick, stomp, sweep, wall kick; mpbodysync's red check: none sent under vr_mp_test_noaction)
        move.body.action = vr_mp_test_noaction.value != 0.f ? bodyaction::State{} : bodyaction::local();
        view::netHolsters(move.holsters); // (and his holsters: B6b)
        view::netGear(move.gear);         // (and his worn gear: syncfix)
        // (mpsmooth) All drawn last frame, from last frame's origin: moved onto this move's (view::netDrawnShift)
        const glm::vec3 shift = view::netDrawnShift(move.origin);
        for (VrDrawnHand& h : move.drawn)
        {
            // Missing models have no world position. Encode a zero offset
            // instead of moving the world origin past the player every tick.
            h.handOrigin   = h.flags & VrDrawnHand::handBit ? h.handOrigin + shift : move.origin;
            h.weaponOrigin = h.flags & VrDrawnHand::weaponBit ? h.weaponOrigin + shift : move.origin;
        }
        move.holsters.translate(shift);
        for (int i = 0; i < VrDrawnGear::count; i++)
        {
            move.gear.origin[i] += (move.gear.shown & (1 << i)) ? shift : glm::vec3{0.f};
        }
    }

    for (const auto& entry : gearNet::table)
    {
        if (ctx.mutableSeat().parts[static_cast<int>(entry.owner)])
            (flatplay::active() ? entry.flat : entry.vr)(ctx, move);
    }
    move.headVel = hs.headVel;
    // The ammo pouch's rounds as placed last frame (pouch reloading; all zero: no pouch). It goes with the body, not
    // the hands: no move since it was placed.
    if (!view::ammoPouchRounds(move.ammoPouch.elements))
    {
        for (glm::vec3& v : move.ammoPouch)
        {
            v = glm::vec3{0.f};
        }
    }

    // VR bits: current state only. The server fills in the "PREV" bits once per server
    // frame, so that press edges survive several moves arriving in one frame.
    setVrBits(ctx, move, hs);

    setButtons(move);

    // The weapon posing mode (vr_posing.cpp): the game sees the hands held still where they were when it began (with
    // the player, who may walk round the weapon), their buttons as they were, no two-handed aim, no teleport and no
    // attack: no shot, blow, grab, holster or throw while the hands pose.
    poseMove(move);
    flatxhair::noteMove(move); // (flatscreen play's crosshair traces each shot's line as sent: vr_flatxhair.cpp)
    move.pressButton = flatpress::reachedButton(); // (flatpressmp) the reach's truth -- the button this hand reaches
    move.pressHand = flatpress::reachedHand(); // for, 0 none: the server's body-touch claims on it (VR_FlatPressClaims)

    return move;
}

// ----------------------------------------------------------------------------
// Per-entity VR data


struct EffectHistory
{
    effects::Counter wounds, blade, rope, pose;
};

mem::ClientScene<za::Vector<EffectHistory>> effectHistory{"effect history"};

struct SeatClientEntities // the seat's (seat::Part::ClientEntities; splitscreen phase 5)
{
    za::Vector<client::EntityVr> entityData;
    // Brush models precached after the map loaded (parsePrecacheModel): not drawn (client::lateBrushModel).
    za::InPlaceVector<const qmodel_t*, 32> lateBrushModels;
    // The poses' clock's start on this map (poseClockOf): the first move's pose time since the state was cleared.
    double poseEpoch{0.0};
    bool   poseEpochSet{false};
};
SeatClientEntities& seatClientEnts(qvr::seat::Seat& s)
{
    return qvr::seat::part<SeatClientEntities>(s, qvr::seat::Part::ClientEntities);
}
SeatClientEntities& seatClientEnts()
{
    return seatClientEnts(qvr::seat::current());
}

// The poses' clock a move carries (VrMove::poseClock -> .vr_posetime): seconds since this map's first move (from 1),
// wrapped at VR_POSE_CLOCK_WRAP. Its readers take differences only (the melee's and the legs' sweep's speeds). Was the
// pose time itself (the process's clock): a float of a larger time rounds coarser, so the same moves gave other speeds
// by how long the game had run: a test case after another in one game (testdebt: agrunt 74, its player's ammo pouches
// and hand speeds already apart at the map's start).
[[nodiscard]] float poseClockOf(double poseTime)
{
    SeatClientEntities& s = seatClientEnts();
    if (!s.poseEpochSet)
    {
        s.poseEpoch    = poseTime;
        s.poseEpochSet = true;
    }
    return static_cast<float>(za::fmod(1.0 + za::max(poseTime - s.poseEpoch, 0.0), static_cast<double>(VR_POSE_CLOCK_WRAP)));
}

// This file's own state of the map (the entities' VR data, the late brush models, the thrown hands' samples),
// forgotten when the client's state is cleared (vr_mem.hpp's resets).
void forgetClientState(const SeatCtx& ctx)
{
    adtank::clearLinks(ctx);
    SeatClientEntities& ents = seatClientEnts(ctx.mutableSeat());
    ents.entityData.clear();
    ents.lateBrushModels.clear();
    ents.poseEpochSet        = false;
    SeatClientThrown& thrown = seatThrown(ctx.mutableSeat());
    thrown.thrownValid[0] = thrown.thrownValid[1] = false;
}
// seat-shared: the reset hook (it clears the current seat's)
mem::Reset clientClientStateReset{"client", mem::ResetEvent::ClientState, mem::ResetPhase::State, &forgetClientState};

[[nodiscard]] bool vrProtocol()
{
    return (cl.protocolflags & PRFL_QUAKEVR) != 0;
}

[[nodiscard]] glm::vec3 readFloats3()
{
    glm::vec3 v;
    for (int i = 0; i < 3; i++)
    {
        v[i] = MSG_ReadFloat();
    }
    return v;
}

[[nodiscard]] glm::vec3 readCoords3()
{
    glm::vec3 v;
    for (int i = 0; i < 3; i++)
    {
        v[i] = MSG_ReadCoord(cl.protocolflags);
    }
    return v;
}

void parseParticle2(const SeatCtx& ctx)
{
    const int first = msg_readcount;
    vec3_t    org, dir;
    for (int i = 0; i < 3; i++)
    {
        org[i] = MSG_ReadCoord(ctx.client().protocolflags);
    }
    for (int i = 0; i < 3; i++)
    {
        dir[i] = MSG_ReadChar() * (1.f / 16.f);
    }
    using particles::Preset;
    const auto preset = static_cast<Preset>(MSG_ReadByte());
    const int  count  = MSG_ReadShort();
    if (msg_badread)
        return;

    const glm::vec3 o{org[0], org[1], org[2]};
    const glm::vec3 d{dir[0], dir[1], dir[2]};
    static_assert(static_cast<int>(Preset::GlassShards) < boltSource);
    switch (static_cast<int>(preset))
    {
        case boltSource:
        case boltStrike:
            if (count == 1 || count == 3)
                particles::boltBurst(o,
                                     static_cast<int>(preset) == boltSource ? particles::Bolt::Source : particles::Bolt::Strike,
                                     particles::eventStamp(ctx),
                                     count);
            return;
        case plasmaLaunch:
            particles::boltBurst(o, particles::Bolt::Plasma, particles::eventStamp(ctx));
            return;
        case clawBite:
            drillfx::claw(o, d, static_cast<float>(count) * 0.01f);
            return;
    }
    if (preset == Preset::WallDust)
    {
        walljump::dustMessage(o, d, count); // (walljumpdust: its count packs the kicker; at his drawn foot's sole)
        return;
    }
    if (gore::event(o, d, static_cast<int>(preset), count) || decals::meleeEvent(o, d, static_cast<int>(preset), count))
    {
        return; // the gore's (vr_gore.cpp), a melee blow's mark (vr_decals.cpp): marks only
    }
    decals::fromEffect(o, d, preset, count);
    // A missed earlier puff or different local effects can't shift this event's random stream.
    const auto key = hashBytes(hashBytesSeed, net_message.data + first, static_cast<za::SizeT>(msg_readcount - first));
    particles::burst(o, d, preset, count, hashU32(static_cast<za::U32>(key) ^ particles::eventStamp(ctx)));
}

void parsePrecacheModel()
{
    const int   index = MSG_ReadIndex(2, MAX_MODELS, "svc_quakevr: model precache");
    const char* name  = MSG_ReadString();

    if (index == 0) // (none's)
    {
        Host_Error("svc_quakevr: bad model precache index %d", index);
    }
    if (!name[0]) // (Mod_FindName's Sys_Error would close the program)
    {
        Host_Error("svc_quakevr: model %d has no name", index);
    }

    if (cl.model_precache[index] && !ZA_STRCMP(cl.model_precache[index]->name, name))
    {
        return; // (a datagram's repeat of one known: VR_WriteRecentPrecaches)
    }
    qmodel_t* const model    = Mod_ForName(name, false);
    cl.model_precache[index] = model;
    if (model && model->type == mod_brush && name[0] != '*')
    {
        // A brush model's lightmaps and vertices are built with the map (R_NewMap): one loaded after is not drawn. The
        // toolgun's are precached with every map (QC VR_Toolgun_Precache).
        Con_DPrintf("late brush model %s: not drawn until the map loads again (precache it at the map's load)\n", name);
        if (seatClientEnts().lateBrushModels.size() < seatClientEnts().lateBrushModels.capacity())
        {
            seatClientEnts().lateBrushModels.pushBack(model);
        }
    }
}

void parsePrecacheSound()
{
    const int   index = MSG_ReadIndex(2, MAX_SOUNDS, "svc_quakevr: sound precache");
    const char* name  = MSG_ReadString();

    if (index == 0) // (none's)
    {
        Host_Error("svc_quakevr: bad sound precache index %d", index);
    }
    if (ZA_STRLEN(name) >= MAX_QPATH) // (S_FindName's Sys_Error would close the program)
    {
        Host_Error("svc_quakevr: sound name too long");
    }

    if (cl.sound_precache[index] && !ZA_STRCMP(cl.sound_precache[index]->name, name))
    {
        return; // (a datagram's repeat: VR_WriteRecentPrecaches)
    }
    cl.sound_precache[index] = S_PrecacheGameSound(name); // (the game's: forgotten at a game switch)
}

// vr_particle_test quake: Quake's own effects there instead (whatever vr_particles is): its explosion's particles
// (R_ParticleExplosion) and its explosion sprite (progs/s_explod.spr), held there two seconds, its frames running
// (VR_TestEffects). For seeing Quake's particles and sprites where Quake VR's are not drawn (behind a teleporter's
// see-through surface: teleporter_edges_test.sh particles).
struct TestSprite
{
    glm::vec3 at{0.f};
    double    start = 0.0, until = -1.0;
    qmodel_t* model = nullptr;
};
// seat-shared: a test's
TestSprite testSprite;

// vr_particle_test <preset> [count] [distance]: a particle2 preset `distance` units in front of the view (64; tuning,
// and bursts in your face for the near fade); a splash (14) where the view first meets a liquid's surface, if it does
// within 2048 units (going that way).
void particleTest_f()
{
    if (Cmd_Argc() < 2 || cls.state != ca_connected)
    {
        Con_Printf("usage: vr_particle_test <preset 0..11 | quake> [count] [distance]\n");
        return;
    }
    vec3_t fwd, right, up;
    AngleVectors(r_refdef.viewangles, fwd, right, up);
    const glm::vec3 eye{r_refdef.vieworg[0], r_refdef.vieworg[1], r_refdef.vieworg[2]};
    const glm::vec3 f{fwd[0], fwd[1], fwd[2]};
    glm::vec3       org = eye + f * (Cmd_Argc() > 3 ? Q_atof(Cmd_Argv(3)) : 64.f);
    if (!q_strcasecmp(Cmd_Argv(1), "quake"))
    {
        vec3_t o{org.x, org.y, org.z};
        R_ParticleExplosion(o);
        testSprite = {org, cl.time, cl.time + 2.0, Mod_ForName("progs/s_explod.spr", false)};
        Con_Printf("vr_particle_test: Quake's explosion particles and sprite at %.0f %.0f %.0f\n", org.x, org.y, org.z);
        return;
    }
    glm::vec3  dir{0.f};
    const auto preset = static_cast<particles::Preset>(Q_atoi(Cmd_Argv(1)));
    if (preset == particles::Preset::Splash && cl.worldmodel)
    {
        const auto contents = [](const glm::vec3& p)
        {
            vec3_t v{p.x, p.y, p.z};
            return Mod_PointInLeaf(v, cl.worldmodel)->contents;
        };
        const auto liquid   = [](int c) { return worldtrace::isLiquid(c); };
        const bool startWet = liquid(contents(eye));
        glm::vec3  last     = eye;
        // NOLINTNEXTLINE(bugprone-float-loop-counter,clang-analyzer-security.FloatLoopCounter): exact: k/16 start and step, no drift
        for (float d = 4.f; d <= 2048.f; d += 4.f)
        {
            const glm::vec3 q = eye + f * d;
            const int       c = contents(q);
            if (c == CONTENTS_SOLID || c == CONTENTS_SKY)
            {
                break;
            }
            if (liquid(c) != startWet)
            {
                glm::vec3 a = last, b = q; // a on the eye's side
                for (int i = 0; i < 12; i++)
                {
                    const glm::vec3 mid                         = (a + b) * 0.5f;
                    (liquid(contents(mid)) == startWet ? a : b) = mid;
                }
                org = (a + b) * 0.5f;
                dir = f;
                break;
            }
            last = q;
        }
    }
    const int count = Cmd_Argc() > 2 ? Q_atoi(Cmd_Argv(2)) : 8;
    if (!particles::spawn(org, dir, preset, count))
    {
        Con_Printf("vr_particle_test: Quake VR particles are off (vr_particles) or unavailable\n");
    }
}

} // namespace

// Overtaken datagrams still carry their original svc_time (VR_StaleEventSpan).
[[nodiscard]] za::U32 qvr::particles::eventStamp(const SeatCtx& ctx)
{
    const auto* d = net_message.data;
    if (net_message.cursize >= 11 && d[0] == svc_quakevr && d[1] == QVR_SVC_EVENTS && d[6] == svc_time)
    {
        int stamp;
        ZA_MEMCPY(&stamp, d + 7, sizeof(stamp));
        return static_cast<za::U32>(LittleLong(stamp));
    }
    return ZA_BIT_CAST(za::U32, static_cast<float>(ctx.client().mtime[0]));
}

// Beams supply their own positions. Damage pulses between beam updates supply their own hit point.
// Go through the same decals and legacy fallback as standalone particle messages.
void qvr::particles::boltBurst(const glm::vec3& at, Bolt part, za::U32 stamp, int repeats)
{
    struct Recipe
    {
        const char* name;
        int         lightning, smoke, sparks;
    };
    constexpr Recipe recipes[]{{"source", 20, 1, 4}, {"strike", 60, 1, 12}, {"water", 60, 0, 24}, {"plasma", 25, 0, 3}};
    const auto&      recipe = recipes[static_cast<int>(part)];
    const float      xyz[]{at.x, at.y, at.z};
    // A plasma trail's entity and tick already identify it. Interpolation can shift its position
    // slightly across clients. Beam contacts instead use the same point on the wire for every viewer.
    auto seed = part == Bolt::Plasma ? stamp : static_cast<za::U32>(hashBytes(hashBytesSeed, xyz, sizeof(xyz))) ^ stamp;
    const auto emit = [&](Preset preset, int count)
    {
        decals::fromEffect(at, glm::vec3{0.f}, preset, count);
        burst(at, glm::vec3{0.f}, preset, count, hashU32(++seed));
    };
    if (vr_debug_impacts.value != 0.f)
    {
        Con_Printf("impfx bolt %s %d (%.1f %.1f %.1f)\n", recipe.name, repeats, at.x, at.y, at.z);
    }
    for (int i = 0; i < repeats; ++i)
    {
        emit(Preset::Lightning, recipe.lightning);
        if (recipe.smoke)
        {
            emit(Preset::Smoke, recipe.smoke);
        }
        emit(Preset::Sparks, recipe.sparks);
    }
}

// CL_ReadFromServer, after the temp entities: vr_particle_test quake's sprite.
extern "C" void VR_TestEffects(void)
{
    qvr::toolgun::tempEntities(); // the toolgun's ghost (vr_toolgun.cpp)
    TestSprite& s = testSprite;
    if (!s.model || cl.time > s.until || cl.time < s.start)
    {
        return;
    }
    entity_t* ent = CL_NewTempEntity();
    if (!ent)
    {
        return;
    }
    ent->origin[0] = s.at.x;
    ent->origin[1] = s.at.y;
    ent->origin[2] = s.at.z;
    ent->model     = s.model;
    ent->frame     = static_cast<int>((cl.time - s.start) * 10.0) % za::max(s.model->numframes, 1);
}

namespace
{
void effectOrderTest_f();
}
namespace qvr::client
{

void init()
{
    teleport::init();
    Cmd_AddCommand("vr_effect_order_test", effectOrderTest_f);
    Cmd_AddCommand("vr_particle_test", particleTest_f);
    shells::registerCommands();
    gunsfx::registerCommands();
    explosiondebris::registerCommands();
    serverrules::registerCommands();
    servertext::registerCommands();
    ownvolume::registerCommands();
    fireparticles::registerCommands();
    flamewobble::registerCommands();
    brainjiggle::registerCommands();
    Cmd_AddCommand("vr_walltorch_tilt_test", walltorch::tiltTest);
    Cmd_AddCommand("vr_walltorch_flametrace", walltorch::flameTrace);
    shock::registerCommands();
    humlook::registerCommands();
    smoulder::registerCommands();
    comfortfade::registerCommands();
    lowceil::registerCommands();
    blood::registerCommands();
    deathview::registerCommands();
    weaponfx::registerCommands();
    bttrails::registerCommands();
    Cmd_AddCommand("+offhandattack", OffhandAttackDown_f);
    Cmd_AddCommand("-offhandattack", OffhandAttackUp_f);
    Cmd_AddCommand("+grableft", GrabLeftDown_f);
    Cmd_AddCommand("-grableft", GrabLeftUp_f);
    Cmd_AddCommand("+grabright", GrabRightDown_f);
    Cmd_AddCommand("-grabright", GrabRightUp_f);
    Cmd_AddCommand("+flickreloadleft", FlickReloadLeftDown_f);
    Cmd_AddCommand("-flickreloadleft", FlickReloadLeftUp_f);
    Cmd_AddCommand("+flickreloadright", FlickReloadRightDown_f);
    Cmd_AddCommand("-flickreloadright", FlickReloadRightUp_f);
    Cmd_AddCommand("+grabmain", GrabMainDown_f);
    Cmd_AddCommand("-grabmain", GrabMainUp_f);
    Cmd_AddCommand("+graboff", GrabOffDown_f);
    Cmd_AddCommand("-graboff", GrabOffUp_f);
}

bool grabbing(int hand)
{
    return gripping(hand);
}

bool offhandButton()
{
    return seatButtons().offhandAttack;
}

bool mainButton()
{
    return (CL_SeatInput()->attack.state & 1) != 0;
}

bool flickReloadHeld(int hand)
{
    return hand >= 0 && hand < HAND_COUNT && handButtons(hand).flickReload;
}

bool attacking(int hand)
{
    if (flycam::on())
    {
        return false; // (the fly camera has the mouse: vr_flycam.cpp)
    }
    const bool lmb = (seat::current().input.attack.state & 1) != 0;
    if (flatplay::active()) // (the mouse's buttons as flatscreen play routes them)
    {
        return flatplay::routeFire(lmb, seatButtons().offhandAttack).fire[hand];
    }
    return hand == HAND_MAIN ? lmb : seatButtons().offhandAttack;
}

const EntityVr* entityVr(int num)
{
    if (!vrProtocol() || num < 0 || num >= static_cast<int>(seatClientEnts().entityData.size()))
    {
        return nullptr;
    }

    return &seatClientEnts().entityData[num];
}

// (mpoverflow) Commands that did not fit on cls.message (it goes to the server only once the server has acknowledged
// the last: a Wi-Fi stall holds it for a while), held in order for the next frames instead of overflowing it (a
// Host_Error: "SZ_GetSpace: overflow without allowoverflow set", the game gone).
namespace
{
constexpr int heldMost = 64 * 1024; // past this a command is dropped, said (minutes of typing or binds)

struct HeldCommands
{
    za::Vector<char> text; // each command NUL-terminated, oldest first
    int              count{0};
    // vr_net_stats
    int peakOut{0};  // cls.message's most
    int peakHeld{0}; // the most held
    int held{0};     // commands held, ever
    int dropped{0};
};
// split20: each seat's (seat::Part::HeldCommands): each seat's client has its own cls.message
[[nodiscard]] HeldCommands& heldCommands()
{
    return qvr::seat::part<HeldCommands>(qvr::seat::current(), qvr::seat::Part::HeldCommands);
}

bool fitsNow(int n)
{
    // (signon 0: connected, the server's serverinfo not yet read; reading it clears cls.message (CL_ClearState), so a command
    // written now was lost: a script's "map x; god" never reached the server; archive/ROUND26.md "alwaysfail2". Held until then.)
    return cls.signon > 0 && cls.message.cursize + n + 2 <= cls.message.maxsize; // (clc_stringcmd, the text, its NUL)
}

void writeCommand(const char* text)
{
    MSG_WriteByte(&cls.message, clc_stringcmd);
    MSG_WriteString(&cls.message, text);
    heldCommands().peakOut = za::max(heldCommands().peakOut, cls.message.cursize);
}
} // namespace

bool roomForCommand(int n)
{
    constexpr int typedReserve = 512; // (bytes kept for the typed commands)
    return n > 0 && heldCommands().count == 0 && cls.message.cursize + n + 2 + typedReserve <= cls.message.maxsize;
}

void forwardCommand(const char* text)
{
    const int n = static_cast<int>(ZA_STRLEN(text));
    if (heldCommands().count == 0 && fitsNow(n))
    {
        writeCommand(text);
        return;
    }
    if (static_cast<int>(heldCommands().text.size()) + n + 1 > heldMost || n + 2 > cls.message.maxsize)
    {
        heldCommands().dropped++;
        Con_Printf(
            "\x02"
            "\"%.40s\" not sent: the messages to the server are held up (%d commands waiting)\n",
            text,
            heldCommands().count);
        return;
    }
    heldCommands().text.insert(heldCommands().text.data() + heldCommands().text.size(), text, text + n + 1);
    heldCommands().count++;
    heldCommands().held++;
    heldCommands().peakHeld = za::max(heldCommands().peakHeld, static_cast<int>(heldCommands().text.size()));
}

void flushHeldCommands()
{
    if (cls.state != ca_connected || cls.demoplayback)
    {
        heldCommands().text.clear(); // (a new connection starts with none)
        heldCommands().count = 0;
        return;
    }
    int taken = 0;
    int count = 0;
    while (taken < static_cast<int>(heldCommands().text.size()))
    {
        const char* const text = heldCommands().text.data() + taken;
        const int         n    = static_cast<int>(ZA_STRLEN(text));
        if (!fitsNow(n))
        {
            break;
        }
        writeCommand(text);
        taken += n + 1;
        count++;
    }
    if (taken > 0)
    {
        heldCommands().text.erase(heldCommands().text.data(), heldCommands().text.data() + taken);
        heldCommands().count -= count;
    }
    heldCommands().peakOut = za::max(heldCommands().peakOut, cls.message.cursize);
}

void reliableStats()
{
    if (cls.state != ca_connected)
    {
        return;
    }
    Con_Printf(
        "vr_net_stats: client: reliable out peak %d B of %d, %d commands held now (%d B), at most %d B, %d held "
        "ever, %d dropped; moves peak %d B (of %d)\n",
        heldCommands().peakOut,
        cls.message.maxsize,
        heldCommands().count,
        static_cast<int>(heldCommands().text.size()),
        heldCommands().peakHeld,
        heldCommands().held,
        heldCommands().dropped,
        netmove::clientPeakBytes(),
        QVR_MOVE_BUFFER);
}

int entityNumber(const entity_t* e, int limit)
{
    if (!e || !cl_entities || e <= cl_entities || e >= cl_entities + (limit < 0 ? cl.num_entities : limit))
    {
        return -1;
    }
    return static_cast<int>(e - cl_entities);
}

bool lateBrushModel(const qmodel_t* model)
{
    for (const qmodel_t* m : seatClientEnts().lateBrushModels)
    {
        if (m == model)
        {
            return true;
        }
    }
    return false;
}

} // namespace qvr::client

extern "C" void VR_OnSetAngle(float yaw)
{
    float spaceYaw = 0.f;
    if (gatetransition::arrivalSpace(yaw, spaceYaw)) // (through the hub's portal: as its picture stands in the room)
    {
        hands::setPlaySpaceYaw(spaceYaw);
        return;
    }
    hands::setServerYaw(yaw);
}

// The old engine drew the lightning gun's beam at half size and the grappling hook's at a
// quarter, which suits VR's scale better.
extern "C" float VR_BeamScale(qmodel_t* model)
{
    if (!vrProtocol() || !model)
    {
        return 1.f;
    }
    if (modelmeta::is(model, modelmeta::Id::Bolt2))
    {
        return 0.5f;
    }
    if (modelmeta::is(model, modelmeta::Id::Beam))
    {
        return 0.25f;
    }
    return 1.f;
}

// CL_Record_f, recording mid-game: the demo needs the VR state received so far.
extern "C" void VR_WriteDemoState(sizebuf_t* msg)
{
    netsnap::clientWantWhole(); // (a remote server's snapshots: a whole one soon, the demo's to start from; B7b)
    if (vrProtocol())
    {
        worldtext::clientWriteAll(msg);
        tips::clientWriteAll(msg);
    }
}

// CL_ParseServerInfo after CL_ClearState, and VR_OnClearMemory: every system's client state of the old map forgotten
// (cl_entities and cl.time start over). A system with such state registers its reset next to it (mem::Reset,
// ResetEvent::ClientState: vr_mem.hpp).
extern "C" void VR_OnClientClearState()
{
    if (CL_SeatIndex() == 0)
        mem::resetAll(mem::ResetEvent::ClientWorld);
    mem::resetSeat(moveSeat());
}

extern "C" int VR_MoveMainFire(int lmb)
{
    seatButtons().moveLmb = lmb != 0 && !flycam::on(); // (the fly camera has the mouse: vr_flycam.cpp)
    if (revspin::holdsFire(HAND_MAIN))
    {
        return 0; // (the revolver's spin has the trigger: vr_revspin.cpp)
    }
    if (!flatplay::active())
    {
        return seatButtons().moveLmb ? 1 : 0;
    }
    // (A shot held while a procedural reload's end turns the gun: flatprocreload::sendFire.)
    return flatprocreload::sendFire(HAND_MAIN,
                                    flatplay::moveFire(HAND_MAIN,
                                                       seatButtons().moveLmb,
                                                       seatButtons().offhandAttack || seatButtons().offhandAttackImpulse))
               ? 1
               : 0;
}

extern "C" int VR_MoveJump(int state)
{
    return flatplay::jumpBit(navfollow::jumpNow() ? state | 3 : state); // (vr_nav_follow's hop: a fresh press)
}

extern "C" void VR_RagdollSwap(void)
{
    netrag::swapFrame(moveSeat());
}

extern "C" void VR_RelinkWornTanks(void)
{
    adtank::relinkWorn();
    netrag::logArmed(moveSeat()); // (vr_mp_armlog)
}

extern "C" void VR_PlayerColourSignon()
{
    playercolour::signon(moveSeat());
}
namespace
{
// Only the multiplayer harness requests synthetic out-of-bounds inputs.
void cheatForTest(int bits, VrMove& m, float& time, float& viewBack)
{
    const glm::vec3 ahead{2000.f, 0.f, 0.f};
    if (bits & 1)
    {
        m.hands[1].pos     = m.origin + ahead;
        m.hands[1].tracked = m.hands[1].pos;
        m.muzzlePos[1]     = m.origin + ahead;
        m.loadPort[1]      = m.origin + ahead;
    }
    if (bits & 2)
    {
        for (VrHandMove& h : m.hands)
        {
            h.vel = h.throwVel = glm::vec3{500.f, 0.f, 0.f};
            h.velMag           = 500.f;
        }
    }
    if (bits & 4)
    {
        m.roomscaleMove = glm::vec3{20000.f, 0.f, 0.f};
    }
    if (bits & 8)
    {
        viewBack = 1.f;
        time -= 2.f;
    }
}

} // namespace

extern "C" int VR_UsesDeltaMoves(void)
{
    return vrProtocol() && netmove::clientUses();
}

extern "C" int VR_ImpulseRoom(void)
{
    return netmove::clientPressRoom() ? 1 : 0;
}

extern "C" void VR_WriteMoveExtras(sizebuf_t* buf, int forward, int side, int up, int buttons, int impulse)
{
    if (vrProtocol())
    {
        const auto ctx = moveSeat();
        if (netmove::clientUses())
        {
            savefx::sendPlayer(ctx, seat::netOf(ctx.mutableSeat()).cstatic.message);
            // A remote client: the whole move as QVR_CLC_MOVES
            // instead, with the moves the server has not acknowledged (MP_PLAN.md, B7).
            netmove::WireMove m;
            m.time      = static_cast<float>(cl.mtime[0]);
            m.frameTime = static_cast<float>(
                host_frametime); // (this tick's: the server walks him for it, as his prediction does)
            // (the others drawn this far behind the newest message: his shots are judged there, B8b)
            m.viewBack   = netsnap::interpActive()
                               ? za::clamp(static_cast<float>(cl.mtime[0] - netsnap::interpTime()), 0.f, 1.f)
                               : 0.f;
            m.viewAngles = glm::vec3{cl.viewangles[0], cl.viewangles[1], cl.viewangles[2]};
            m.forward    = forward;
            m.side       = side;
            m.up         = up;
            m.buttons    = buttons;
            m.impulse    = impulse;
            if (vr_mp_lockstep_ahead.value >= 1.f && netmove::clientSent() == 0)
            {
                // (the harness's lockstep, B19: the hands' throw history from the first move on. The frames before it,
                // loading and joining, are as many as the machine's timing makes them, and the history's samples from
                // them (the hands before he was put) gave the first eight moves' throw estimate (.throwPos, .throwAge)
                // apart between two runs: mp_lockstep_throw's "8 moves differ")
                throwing::reset(ctx);
                seatThrown().thrownValid[0] = seatThrown().thrownValid[1] = false;
            }
            m.vr = buildMove(ctx);
            if (vr_mp_test_cheat.value != 0.f)
            {
                cheatForTest(static_cast<int>(vr_mp_test_cheat.value), m.vr, m.time, m.viewBack);
            }
            netmove::writeMoves(buf, m, !cls.demoplayback && cl.movemessages >= 2); // (CL_SendMove dumps the first two)
        }
        else
        {
            writeVrMove(buf, buildMove(ctx));
        }
        mpavatar::sendCalibration(ctx); // (multiplayer: this player's calibration, when it changed; reliable)
        clientprefs::send(ctx);         // (and his per-player preferences)
        playercolour::send(ctx);        // (and his hue, his colours made from it: splitmenu2)
        playerscheme::send(ctx);        // (and his control scheme, for his marker's icon: nameicons)
    }
}

extern "C" void VR_ParseEntityUpdate(int num, int bits)
{
    if (!vrProtocol())
    {
        return;
    }

    if (num >= static_cast<int>(seatClientEnts().entityData.size()))
    {
        seatClientEnts().entityData.resize(num + 1);
    }

    // Absent bits mean "zero": the server never puts these in baselines.
    client::EntityVr& data = seatClientEnts().entityData[num];
    if ((bits & U_QVR_HOSE) || data.hose)
    {
        adtank::Link      link{num};
        adtank::WornThing on{num};
        data.hose = (bits & U_QVR_HOSE) != 0;
        if (data.hose)
        {
            link.gun = MSG_ReadShort(); // (-1: a worn backpack)
            if (link.gun)
            {
                link.wearer = MSG_ReadShort();
                if (link.wearer < 0) // (its place on its wearer's chest bone follows)
                {
                    link.wearer = on.wearer = ~link.wearer;
                    on.chest                = MSG_ReadByte();
                    for (int i = 0; i < 3; i++)
                    {
                        on.rest.pos[i] = static_cast<float>(MSG_ReadShort()) / 128.f;
                    }
                    on.rest.rot = netquat::unpack(static_cast<za::U32>(MSG_ReadLong()));
                }
                else if (!link.wearer)
                    link.length = static_cast<float>(MSG_ReadShort()) * 0.125f;
            }
        }
        adtank::receiveLink(link, data.hose, on.chest >= 0 && on.chest < ragdoll::maxBones && !msg_badread ? &on : nullptr);
    }
    data.scale        = (bits & U_QVR_SCALE) ? readFloats3() : glm::vec3{0.f};
    data.scaleOrigin  = (bits & U_QVR_SCALEORIGIN) ? readCoords3() : glm::vec3{0.f};
    data.offset       = (bits & U_QVR_OFFSET) ? readCoords3() : glm::vec3{0.f};
    data.noRotate     = (bits & U_QVR_NOROTATE) != 0;
    data.spin         = (bits & U_QVR_SPIN) != 0;
    const int uidBits = (bits & U_QVR_WEAPONUID) ? MSG_ReadLong() : 0;
    data.weaponUid    = uidBits & 0xFFFFFF;
    data.hotGlow      = static_cast<float>((uidBits >> 24) & 127) / 127.f; // an incandescent blade's (vr_hotblade.cpp)
    data.depleted = data.weaponUid != 0 && (static_cast<za::U32>(uidBits) & 0x80000000u) != 0u; // (vr_lootbeams.cpp)
    const int clipByte = (bits & U_QVR_WEAPONUID) ? MSG_ReadByte() : -1;
    // Weapon id 0: not a weapon prop, the byte its loot beam's (a magazine's fullness, carried: vr_server.cpp lootByte).
    data.clip      = data.weaponUid != 0 ? clipByte : -1;
    data.clipSize  = data.weaponUid != 0 ? MSG_ReadByte() : 0;
    data.loot      = data.weaponUid == 0 ? clipByte : -1;
    data.noMag     = (bits & U_QVR_NOMAG) != 0;
    data.ssgOpen   = (bits & U_QVR_SSGOPEN) != 0;
    data.ssgLoaded = data.ssgOpen ? MSG_ReadByte() : 0;
    // A stepping monster in the air: its move drawn over the time between messages (R_SetupEntityTransform).
    if (num > 0 && num < cl_max_edicts)
    {
        entity_t& e = cl_entities[num];
        e.lerpflags = static_cast<byte>(
            (bits & U_QVR_MOVEFRAME) ? (e.lerpflags | LERP_MOVEFRAME) : (e.lerpflags & ~LERP_MOVEFRAME));
    }
}

extern "C" int VR_SuppressModelRotate(int num)
{
    return vrProtocol() && num >= 0 && num < static_cast<int>(seatClientEnts().entityData.size()) &&
           seatClientEnts().entityData[num].noRotate;
}

extern "C" int VR_ModelSpins(int num)
{
    return vrProtocol() && num >= 0 && num < static_cast<int>(seatClientEnts().entityData.size()) &&
           seatClientEnts().entityData[num].spin;
}

namespace
{
// A scoped event precedes the unchanged message. The entire rope, including its
// carry and rest records, must be discarded together when overtaken.
struct EffectSpan
{
    int     end{}, payload{}, kind{}, num{}, body{};
    za::U16 generation{}, revision{}, bodyGeneration{};

    [[nodiscard]] bool read()
    {
        const int length = -MSG_ReadShort();
        generation       = static_cast<za::U16>(MSG_ReadShort());
        if (msg_badread || length < 4 || length > net_message.cursize - msg_readcount)
            return false;
        end       = msg_readcount + length;
        auto next = [&]
        {
            if (MSG_ReadByte() != svc_quakevr)
                return false;
            payload = msg_readcount;
            kind    = MSG_ReadByte();
            return !msg_badread;
        };
        if (!next())
            return false;
        int counters = 0;
        while (kind == QVR_SVC_EVENTS)
        {
            if (++counters > 2 || MSG_ReadShort() != -1)
                return false;
            (counters == 1 ? revision : bodyGeneration) = static_cast<za::U16>(MSG_ReadShort());
            if (!next())
                return false;
        }
        if (!MSG_TryIndex(2, MAX_EDICTS, &num) || (kind == QVR_SVC_BLADEWOUND && !MSG_TryIndex(2, MAX_EDICTS, &body)) ||
            msg_badread || msg_readcount > end)
            return false;
        switch (kind)
        {
            case QVR_SVC_WOUNDCLEAR:
                return counters == 0 && msg_readcount == end;
            case QVR_SVC_WOUND:
                return counters == 0 && end - msg_readcount >= 12;
            case QVR_SVC_CLIMBROPE:
                return counters == 1 && end - msg_readcount >= 3;
            case QVR_SVC_BLADEWOUND:
                return counters == 2 && end - msg_readcount >= 10;
            default:
                return false;
        }
    }

    [[nodiscard]] bool apply(za::Vector<EffectHistory>& history, auto clearWounds, auto clearRope, auto stopBlade) const
    {
        const auto count = static_cast<za::SizeT>(za::max(num, body)) + 1;
        if (history.size() < count)
            history.resize(count);
        auto& slot = history[num];
        if (kind == QVR_SVC_CLIMBROPE)
        {
            if (slot.rope.older(generation))
                return false;
            if (slot.rope.advance(generation))
            {
                slot.pose = {};
                clearRope(num);
            }
            return slot.pose.advance(revision);
        }

        const auto acceptOwner = [&](int ent, za::U16 life)
        {
            auto& owner = history[ent];
            if (owner.wounds.older(life))
                return false;
            const bool known = owner.wounds.known;
            if (owner.wounds.advance(life))
            {
                owner.blade = {};
                if (known || kind == QVR_SVC_WOUNDCLEAR)
                    clearWounds(ent);
            }
            return true;
        };
        if (!acceptOwner(num, generation) || kind == QVR_SVC_WOUNDCLEAR)
            return false;
        if (kind != QVR_SVC_BLADEWOUND)
            return true;
        // Even a target already gone supersedes the blade's earlier target.
        if (!slot.blade.advance(revision))
            return false;
        if (acceptOwner(body, bodyGeneration))
            return true;
        stopBlade(num);
        return false;
    }
};

QVR_DEBUG_CMD void effectOrderTest_f()
{
    testkit::Tally            tally;
    const auto                check = tally.named("vr_effect_order_test");
    za::Vector<EffectHistory> history;
    int                       cleared = 0, removed = 0, stopped = 0;
    const auto                accept = [&](const EffectSpan& e)
    { return e.apply(history, [&](int) { ++cleared; }, [&](int) { ++removed; }, [&](int) { ++stopped; }); };
    EffectSpan hit{};
    hit.kind = QVR_SVC_WOUND;
    hit.num  = 42;
    check(accept(hit) && accept(hit) && !cleared, "two hits in one lifetime both paint");
    auto clear             = hit;
    clear.kind             = QVR_SVC_WOUNDCLEAR;
    clear.generation       = 1;
    auto replacement       = hit;
    replacement.generation = 1;
    check(accept(replacement) && cleared == 1, "same-model reuse before reliable clear");
    check(!accept(clear) && cleared == 1, "late clear cannot erase the new wound");
    check(!accept(hit) && accept(replacement), "overtaken old datagram cannot resurrect the last wound");
    clear.generation = 2;
    check(!accept(clear) && !accept(clear) && cleared == 2 && !accept(replacement), "clear before update, then duplicate");
    auto blade     = hit;
    blade.kind     = QVR_SVC_BLADEWOUND;
    blade.num      = 9;
    blade.body     = 42;
    blade.revision = 8;
    check(!accept(blade) && stopped == 1, "blade refers to a recycled body");
    auto previous     = blade;
    previous.body     = 43;
    previous.revision = 7;
    check(!accept(previous) && stopped == 1, "earlier target cannot restart after the newer target was freed");
    blade.revision       = 9;
    blade.bodyGeneration = 2;
    check(accept(blade), "blade starts");
    blade.revision = 10;
    check(accept(blade), "blade stops");
    blade.revision = 9;
    check(!accept(blade), "late stream cannot reopen the blade");
    blade.revision = 11;
    check(accept(blade), "blade resumes immediately");
    blade.revision = 10;
    check(!accept(blade), "late stop cannot shut down the resumed stream");
    auto bladeClear       = clear;
    bladeClear.num        = blade.num;
    bladeClear.generation = 1;
    blade.revision        = 12;
    check(!accept(bladeClear) && !accept(blade), "blade slot freed while stream in flight");
    blade.generation = 1;
    blade.revision   = 0;
    check(accept(blade), "reused blade starts fresh");
    auto rope     = hit;
    rope.kind     = QVR_SVC_CLIMBROPE;
    rope.revision = 65535;
    check(accept(rope) && !accept(rope), "rope independent of wound at the same slot");
    rope.revision = 0;
    check(accept(rope), "rope serial wraps");
    auto gone        = rope;
    gone.generation  = 1;
    gone.revision    = 1;
    auto newRope     = gone;
    newRope.revision = 2;
    check(accept(newRope) && !accept(gone) && !accept(rope) && removed == 2, "new rope precedes old removal");
    gone.generation = 2;
    check(accept(gone) && !accept(gone) && !accept(newRope), "removal first blocks the last pose");
    newRope.generation = 2;
    check(accept(newRope), "first replacement pose after removal");
    history.clear();
    check(accept(rope) && accept(hit), "map reset accepts the first generation again");
    history.clear();
    hit.generation   = 65535;
    clear.generation = 0;
    check(accept(hit) && !accept(clear) && !accept(hit) && accept(replacement), "wound lifetime wraps with a late hit");
    auto high       = rope;
    high.num        = MAX_EDICTS - 1;
    high.generation = 65535;
    check(accept(rope) && accept(high) && !accept(rope), "growing to the last legal slot preserves earlier history");
    high.generation = 0;
    high.revision   = 0;
    check(accept(high), "rope lifetime and pose wrap together");
    high.revision = 32768;
    check(!accept(high), "ambiguous half-range update cannot displace the current pose");
    high.revision = 1;
    check(accept(high), "next adjacent update still arrives immediately");

    const auto saved = net_message;
    const int  read  = msg_readcount;
    const auto bad   = msg_badread;
    byte       data[64]{};
    net_message         = {};
    net_message.data    = data;
    net_message.maxsize = sizeof(data);
    effects::Span group{net_message, 65535};
    group.counter(17);
    MSG_WriteByte(&net_message, svc_quakevr);
    MSG_WriteByte(&net_message, QVR_SVC_CLIMBROPE);
    MSG_WriteShort(&net_message, 42);
    MSG_WriteByte(&net_message, 2);
    MSG_WriteByte(&net_message, 0);
    MSG_WriteByte(&net_message, 0);
    group.finish();
    const int end = net_message.cursize;
    MSG_WriteByte(&net_message, 0x5a);
    MSG_BeginReading();
    msg_readcount = 2;
    EffectSpan parsed{};
    check(parsed.read() && parsed.num == 42 && parsed.revision == 17 && parsed.generation == 65535 &&
              parsed.end == end && data[parsed.end] == 0x5a,
          "inline span ends before following service");
    bool rejects = true;
    for (int n = 2; n < end; ++n)
    {
        net_message.cursize = n;
        MSG_BeginReading();
        msg_readcount = 2;
        EffectSpan partial{};
        rejects &= !partial.read();
    }
    check(rejects, "every truncated header or grouped removal rejected");
    net_message.cursize      = end;
    const auto rejectsHeader = [&](int pos, byte replacementByte)
    {
        MSG_BeginReading();
        msg_readcount       = 2;
        const byte original = data[pos];
        data[pos]           = replacementByte;
        EffectSpan invalid{};
        const bool rejected = !invalid.read();
        data[pos]           = original;
        return rejected;
    };
    check(rejectsHeader(8, 0), "unmarked continuation");
    check(rejectsHeader(13, QVR_SVC_WOUND), "wrong counter count");
    check(rejectsHeader(15, 255), "negative entity");
    net_message   = saved;
    msg_readcount = read;
    msg_badread   = bad;
    bloodstream::testBladeTransitions(tally);
    tally.verdict("vr_effect_order_test");
}

// The Quake VR messages whose handlers write only shared memories (gore, wounds and their streams and drips, hit
// reactions, gore sounds, the floating numbers): a repeat (splitscreen: another drawn seat's client read the same event
// this frame, CL_SeatFxRepeat) is skipped whole. The others parse a repeat, keeping their seat's own part (tracers,
// shocks, the gun effects, casings: their handlers ask CL_SeatFxRepeat).
[[nodiscard]] bool repeatSkipped(const int subcmd)
{
    switch (subcmd)
    {
        case QVR_SVC_PARTICLE2:
        case QVR_SVC_WOUND:
        case QVR_SVC_WOUNDCLEAR:
        case QVR_SVC_BLADEWOUND:
        case QVR_SVC_WEAPONGONE:
        case QVR_SVC_HITREACT:
        case QVR_SVC_GORESOUND:
        case QVR_SVC_FLOATTEXT:
            return true;
        default:
            return false;
    }
}
} // namespace

extern "C" int VR_ParseServerMessage(int cmd)
{
    if (cmd != svc_quakevr)
    {
        return 0;
    }
    // The server's campaign and map package come before its svc_serverinfo (vr_mpdownload.cpp): read whatever protocol
    // the last server had (a Quake VR server takes Quake VR clients of its own network version only: net_dgrm.c).
    const bool package = msg_readcount < net_message.cursize && (net_message.data[msg_readcount] == QVR_SVC_PACKAGE ||
                                                                 net_message.data[msg_readcount] == QVR_SVC_CAMPAIGN);
    if (!vrProtocol() && !package)
    {
        return 0;
    }

    if (msg_readcount + 3 <= net_message.cursize && net_message.data[msg_readcount] == QVR_SVC_EVENTS &&
        (net_message.data[msg_readcount + 2] & 128))
    {
        ++msg_readcount;
        EffectSpan span;
        if (!span.read())
        {
            msg_badread = true;
            return 1;
        }
        if (!span.apply(effectHistory.get(), wounds::clearEntity, climbrope::forgetClient, bloodstream::stopBladeWound))
        {
            msg_readcount = span.end;
            return 1;
        }
        msg_readcount = span.payload;
    }
    seatfxmark_t fxmark; // splitscreen: a later seat's same event: its particles taken back (CL_SeatFxEnd)
    CL_SeatFxBegin(&fxmark, msg_readcount);
    if (fxmark.repeat > 0 && repeatSkipped(net_message.data[msg_readcount]))
    {
        msg_readcount += fxmark.repeat; // (splitscreen: another drawn seat fed it this frame; its memories are all shared)
        CL_SeatFxEnd(&fxmark);
        return 1;
    }
    const int subcmd = MSG_ReadByte();
    switch (subcmd)
    {
        case QVR_SVC_PLAYER_SAVE:
            savefx::readPlayer(moveSeat());
            break;
        case QVR_SVC_PARTICLE2:
            parseParticle2(moveSeat());
            break;
        case QVR_SVC_PRECACHE_MODEL:
            parsePrecacheModel();
            break;
        case QVR_SVC_PRECACHE_SOUND:
            parsePrecacheSound();
            break;
        case QVR_SVC_HAPTIC:
            input::parseHaptic();
            break;
        case QVR_SVC_HANDIMPACT:
            view::parseHandImpact();
            break;
        case QVR_SVC_DAMAGEFROM:
            blood::parseDamageFrom();
            break; // the next svc_damage's blood point (vr_blood.cpp)
        case QVR_SVC_WALLKICK:
            walljump::parseKick();
            break; // our wall jump: the drawn foot's kick (vr_walljump.cpp)
        case QVR_SVC_WORLDTEXT_MAKE:
        case QVR_SVC_WORLDTEXT_TEXT:
        case QVR_SVC_WORLDTEXT_POS:
        case QVR_SVC_WORLDTEXT_ANGLES:
        case QVR_SVC_WORLDTEXT_HALIGN:
        case QVR_SVC_WORLDTEXT_SCALE:
        case QVR_SVC_WORLDTEXT_LOOK:
            worldtext::clientParse(subcmd);
            break;
        case QVR_SVC_FLOATTEXT:
            worldtext::clientParseFloatText();
            break;
        case QVR_SVC_VIEWMESSAGE:
            worldtext::clientParseViewMessage(false);
            break;
        case QVR_SVC_ARENAMESSAGE:
            worldtext::clientParseViewMessage(true);
            break;
        case QVR_SVC_AVATAR:
            mpavatar::parse();
            break; // another player's head and hands (vr_mpavatar.cpp)
        case QVR_SVC_MOVEACK:
            netmove::parseAck();
            break; // the newest of our moves the server read (vr_netmove.cpp)
        case QVR_SVC_LADDERS:
            ladders::parsePoses();
            break;
        case QVR_SVC_PORTALS:
            portals::parseScene();
            break;
        case QVR_SVC_PORTALTURN:
        {
            const float turn = MSG_ReadFloat();
            if (msg_badread || !(turn >= -180.f && turn <= 180.f) || msg_readcount >= net_message.cursize ||
                net_message.data[msg_readcount] != svc_setangle)
                Host_Error("svc_quakevr: invalid portal turn");
            hands::portalCrossing(moveSeat(), turn);
            Con_DPrintf("VR portal: received turn %.2f\n", turn);
            break;
        }
        case QVR_SVC_FLATPRESS:
            flatpress::parseReach();
            break; // (flatpressmp) the button the server's detection has our hand reaching for (vr_flatpress.cpp)
        case QVR_SVC_PREDICT:
            predict::parseState();
            break; // our state after the newest of our moves the server ran (vr_predict.cpp)
        case QVR_SVC_NAVFOLLOW:
            navfollow::parse();
            break; // our vr_nav_follow path (vr_navfollow.cpp)
        case QVR_SVC_BOTPATH:
            navfollow::parseBotPath();
            break; // a bot's navmesh path, for vr_nav_debug (vr_navfollow.cpp)
        case QVR_SVC_BOARDS:
        case QVR_SVC_PERMANENT:
            mapui::parse(moveSeat(), subcmd == QVR_SVC_BOARDS);
            break;
        case QVR_SVC_FLAIL:
            flail::parseHead(moveSeat());
            break;
        case QVR_SVC_SKEWER_LOAD:
            held::parseSkewerLoad();
            break;
        case QVR_SVC_HELDPLACE:
            held::parsePlaces(moveSeat());
            break; // where the server has what our hands hold (vr_held.cpp, B27)
        case QVR_SVC_SNAPSHOT:
            netsnap::parse(moveSeat());
            break; // our state, the entities and avatars, delta-coded (vr_netsnap.cpp)
        case QVR_SVC_PACKAGE:
            mpdownload::parsePackage();
            break; // the server's map package (vr_mpdownload.cpp)
        case QVR_SVC_CAMPAIGN:
            mpdownload::parseCampaign();
            break; // the server's campaign (vr_mpdownload.cpp, mpcampaign)
        case QVR_SVC_AVATARCAL:
            mpavatar::parseCalibration();
            break; // a player's height, arms, gloves, body (vr_mpavatar.cpp)
        case QVR_SVC_VOICE:
            voicechat::parse();
            break; // another player's voice frames (vr_voicechat.cpp, B10v)
        case QVR_SVC_TIP_MAKE:
        case QVR_SVC_TIP_NAME:
        case QVR_SVC_TIP_TEXT:
        case QVR_SVC_TIP_POS:
        case QVR_SVC_TIP_ENT:
        case QVR_SVC_TIP_DISTANCE:
        case QVR_SVC_TIP_SIZE:
        case QVR_SVC_TIP_DELAY:
        case QVR_SVC_TIP_FLAGS:
            tips::clientParse(subcmd);
            break;
        case QVR_SVC_EJECT:
            shells::parseEject(moveSeat());
            break;
        case QVR_SVC_EJECTOTHER:
            shells::parseEjectOther(moveSeat());
            break; // (another player's: syncfix2)
        case QVR_SVC_WOUND:
            wounds::parseEvent();
            break;
        case QVR_SVC_WOUNDCLEAR:
            wounds::parseClear();
            break;
        case QVR_SVC_BLADEWOUND:
            wounds::parseBladeWound();
            break;
        case QVR_SVC_HITREACT:
            hitreact::parseEvent();
            break;
        case QVR_SVC_ARMPOSE:
        {
            const int at = msg_readcount;
            hitreact::parseArmPose();
            agarms::hashMessage(net_message.data + at, msg_readcount - at); // (vr_agarms_hash)
            break;
        }
        case QVR_SVC_RIGSEQ:
            rigseq::parseMessage();
            break;
        case QVR_SVC_RAGPOSE:
            netrag::clientParse(moveSeat());
            break;
        case QVR_SVC_ARMOR:
            agarmor::parseEvent();
            break;
        case QVR_SVC_XRAY:
            arenaxray::parseEvent();
            break;
        case QVR_SVC_WEAPONATTACH:
            attach::parseEvent();
            break;
        case QVR_SVC_HUMLOOK:
            humlook::parseEvent();
            break;
        case QVR_SVC_MELEEARC:
            meleeshow::parseFoes();
            break; // Show Melee Arcs' armed swings (vr_meleeshow.cpp)
        case QVR_SVC_PLAYERPOS:
        case QVR_SVC_PLAYERPOS2:
        case QVR_SVC_PLAYERPOS3:
            coopmarkers::parse(cl, subcmd);
            break;
        case QVR_SVC_PLAYERCOLOURS:
            playercolour::parseColours(cl);
            break; // every player's colour and clothes flag, the team game's (clothhue)
        case QVR_SVC_CLIMBROPE:
            climbrope::parse();
            break;
        case QVR_SVC_ROPECARRY:
            climbrope::parseCarry(); // (ropephys2: who carries a loose rope)
            break;
        case QVR_SVC_ROPEREST:
            climbrope::parseRest(); // (chainbunch3: its pieces' rest lengths: the links drawn by them)
            break;
        case QVR_SVC_LANCECHARGE:
            lancecharge::parse();
            break; // Dwell's Crystal Lance's charge (vr_lancecharge.cpp)
        case QVR_SVC_GORESOUND:
            goresound::parseEvent();
            break;
        case QVR_SVC_WEAPONGONE:
            wounds::parseWeaponGone();
            break;
        case QVR_SVC_CATCHBLEND:
            drawblend::parseCatch();
            break;
        case QVR_SVC_ROPE:
            rope::parseCorners();
            break;
        case QVR_SVC_SHOCK:
            shock::parse(moveSeat());
            break;
        case QVR_SVC_FIRED:
            weaponfx::parseFired(moveSeat());
            break;
        case QVR_SVC_TRACER:
        case QVR_SVC_TRACER_BATCH:
            weaponfx::parseTracer(subcmd == QVR_SVC_TRACER_BATCH);
            break;
        case QVR_SVC_TOOLCATALOG:
            toolgun::armed::parseCatalogue();
            break;
        case QVR_SVC_RULES:
            serverrules::clientParse();
            break;
        case QVR_SVC_COLLECT:
            collectfx::parse();
            break;
        case QVR_SVC_MAPCHECK:
            mapcheck::parse();
            break; // the server's map files' hashes (vr_mapcheck.cpp)
        case QVR_SVC_GEOMOD:
            geomodnet::parse();
            break; // the carved world's edits, made again here (vr_geomod_net.cpp)
        case QVR_SVC_EVENTS:
            (void)MSG_ReadShort();
            (void)MSG_ReadShort();
            break; // (mpjitter) a datagram read in order: all of it (VR_StaleEventSpan's)
        case QVR_SVC_SHOOTLIGHT:
            shootlights::parse();
            break; // a lamp of a light texture hit or broken (vr_shootlights_client.cpp)
        default:
            Host_Error("svc_quakevr: unknown command %d", subcmd);
    }
    CL_SeatFxEnd(&fxmark);

    return 1;
}

// (mpjitter) A datagram overtaken on the way (cl_stalemessage): its QVR_SVC_EVENTS span, the one-shot events in it, if
// its time is behind the newest read by this much at most (a datagram of the map before a level change: none).
inline constexpr double staleEventsMaxAge = 1.0;
namespace
{
// seat-shared: a test's count (vr_mp_status's stale_events: the overtaken datagrams whose events were read)
int staleEventSpans = 0;
} // namespace

extern "C" int VR_StaleEventSpansRead(void)
{
    return staleEventSpans;
}

extern "C" int VR_StaleEventSpan(int* end)
{
    const byte* const d = net_message.data;
    if (!vrProtocol() || net_message.cursize < 11 || d[0] != svc_quakevr || d[1] != QVR_SVC_EVENTS)
    {
        return 0;
    }
    MSG_BeginReading();
    msg_readcount  = 2;
    const int from = MSG_ReadShort();
    const int to   = MSG_ReadShort();
    if (MSG_ReadByte() != svc_time)
    {
        return 0;
    }
    const double t = MSG_ReadFloat();
    if (msg_badread || !(t <= cl.mtime[0] && t >= cl.mtime[0] - staleEventsMaxAge) || from < msg_readcount ||
        to <= from || to > net_message.cursize)
    {
        return 0;
    }
    msg_readcount = from;
    *end          = to;
    staleEventSpans++;
    return 1;
}

extern "C" void VR_BeamSparks(int arc, const float* from, const float* to)
{
    if (msg_badread)
    {
        return;
    }
    const auto stamp = particles::eventStamp(moveSeat());
    if (arc == hipArc)
    {
        particles::boltBurst(geom::vec(from), particles::Bolt::Source, stamp);
        particles::boltBurst(geom::vec(to), particles::Bolt::Strike, stamp);
    }
    else if (arc == plasmaArc)
    {
        // Rogue draws its beam from the target back to the projectile. The side ray sends the strikes.
        particles::boltBurst(geom::vec(to), particles::Bolt::Source, stamp, 3);
    }
}

extern "C" int VR_ParseBeamEntity(int ent, int* arc)
{
    if (!vrProtocol())
    {
        return ent;
    }
    if (!(cl.protocolflags & PRFL_QUAKEVR_PROGS))
    {
        // No beam id sent (a demo of an older build's compatibility mode); still keep Ironwail from snapping the
        // player's beam to the view: the main hand's (beam id 1).
        return ent | (2 << 16);
    }

    // The QC sends a beam id so that one entity (dual-wielded lightning guns, grapple and
    // weapon) can own several beams. Folding it into the key also stops Ironwail snapping
    // the beam start to the player origin: VR beams start at the weapon muzzle.
    int beamId = MSG_ReadByte();
    if (arc != nullptr && (beamId == hipArc || beamId == plasmaArc))
    {
        *arc   = beamId;
        beamId = 0;
    }
    // A grappling hook's slack rope (QC vr_grapple.qc GrappleTrail): ids 4 .. 255 are the rope of hand `id & 1` (id 2
    // or 3) with (id - 4) / 2 / 125 of its length slack; 2 and 3 a taut one.
    float slack = 0.f;
    if (beamId >= 4)
    {
        slack  = static_cast<float>((beamId - 4) >> 1) / 125.f;
        beamId = 2 + (beamId & 1);
    }
    const int key = ent | ((beamId + 1) << 16);
    if (beamId == 2 || beamId == 3)
    {
        rope::setSlack(key, slack); // (vr_rope.cpp draws it)
    }
    return key;
}

// Dynamic lights that make shooting light up a room (vr_flash_scale, vr_explosion_light_scale,
// vr_colored_lights): muzzle flashes bigger, fading out rather than blinking off, coloured by the
// weapon (the lightning gun's blue, the nailguns' orange, ...); rockets and explosions warm. The
// local player's muzzle flash lights up the gun (the main hand's, or the off hand's when the main
// hand has none), not a point in front of the player's origin.
// With DarkPlaces' falloff (vr_dlight_falloff) they are DarkPlaces' lights: brighter than 1 (the
// shaders' falloff keeps them full out to about 40% of the radius), smaller; an explosion lights
// what faces away from it a little, and shrinks at 700 units a second; a muzzle flash is white and
// fades out in a twentieth of a second (vr_colored_lights keeps the colours, as bright).
extern "C" void VR_TuneDlight(int kind, int ent, void* dlight)
{
    dlight_t*  dl         = static_cast<dlight_t*>(dlight);
    const bool colored    = vr_colored_lights.value != 0.f;
    const bool darkplaces = vr_dlight_falloff.value != 0.f;
    float      brightness = 1.f; // a muzzle flash is dimmer than an explosion: it reaches far, not glaring
    const auto color      = [&](float r, float g, float b)
    {
        if (colored)
        {
            dl->color[0] = r * brightness;
            dl->color[1] = g * brightness;
            dl->color[2] = b * brightness;
        }
    };
    // DarkPlaces' colour; without colours, as bright in white.
    const auto dpColor = [&](float r, float g, float b)
    {
        const float grey = (r + g + b) / 3.f;
        dl->color[0]     = colored ? r : grey;
        dl->color[1]     = colored ? g : grey;
        dl->color[2]     = colored ? b : grey;
    };

    if (kind == QVR_DLIGHT_ROCKET)
    {
        if (darkplaces)
        {
            dl->radius = 200.f * za::max(0.f, vr_explosion_light_scale.value);
            dpColor(3.f, 1.5f, 0.5f);
            lighting::dlightLook(dl, 0.f, 0.f);
            return;
        }
        dl->radius *= za::max(0.f, vr_explosion_light_scale.value) * 0.85f;
        color(1.f, 0.65f, 0.35f);
        return;
    }
    if (kind == QVR_DLIGHT_EXPLOSION)
    {
        const float k = za::max(0.f, vr_explosion_light_scale.value);
        if (darkplaces)
        {
            dl->radius = 350.f * k;
            dl->decay  = 700.f * k;
            dl->die    = static_cast<float>(cl.time + 0.5);
            dpColor(4.f, 2.f, 0.5f);
            lighting::dlightLook(dl, 0.25f, 0.f);
            return;
        }
        dl->radius *= k;
        dl->decay *= k;
        color(1.f, 0.72f, 0.42f);
        return;
    }

    if (darkplaces)
    {
        // DarkPlaces' muzzle flash: white, four times full light, gone in a twentieth of a second.
        dl->radius   = 150.f * za::max(0.f, vr_flash_scale.value);
        dl->die      = static_cast<float>(cl.time + 0.05);
        dl->decay    = 0.f;
        brightness   = 4.f;
        dl->color[0] = dl->color[1] = dl->color[2] = brightness;
        lighting::dlightLook(dl, 0.f, 0.05f);
    }
    else
    {
        // A muzzle flash: bright at once, gone in about a tenth of a second.
        dl->radius *= za::max(0.f, vr_flash_scale.value);
        dl->die    = cl.time + 0.12;
        dl->decay  = dl->radius * 6.f;
        brightness = 0.75f;
    }
    color(1.f, 0.85f, 0.6f);

    if (!vrProtocol() || ent != cl.viewentity)
    {
        return;
    }
    const hands::State& s    = hands::current();
    const int           hand = s.muzzleValid[1] ? 1 : s.muzzleValid[0] ? 0 : -1;
    if (hand < 0)
    {
        return;
    }
    // A little back from the muzzle, so that it is not inside the wall the gun touches; where the gun is drawn (held
    // out of a monster: vr_model_collide).
    const glm::vec3 p = s.muzzle[hand] + modelcollide::drawnOffset(hand) + selfcollide::drawnOffset(hand) -
                        hands::forward(s.rot[hand]) * 4.f;
    dl->origin[0]     = p.x;
    dl->origin[1]     = p.y;
    dl->origin[2]     = p.z;

    // The weapon's colour.
    const qmodel_t* model = weapons::heldModel(hand);
    const char*     n     = model ? model->name : "";
    // (the plasma ones first: our Thunderbolt's plasma variant is v_light_plasma.mdl; AD's Plasma Gun v_plasma.mdl#vr)
    if (ZA_STRSTR(n, "v_light_plasma") || ZA_STRSTR(n, "v_plasma"))
    {
        color(0.6f, 0.8f, 1.f);
    }
    else if (ZA_STRSTR(n, "dw_rail") || ZA_STRSTR(n, "dw_lance")) // (Dwell's Crystal Lance: its crystals' violet)
    {
        color(0.8f, 0.55f, 1.f);
    }
    else if (ZA_STRSTR(n, "v_light"))
    {
        color(0.55f, 0.7f, 1.f);
    }
    else if (ZA_STRSTR(n, "v_laserg"))
    {
        color(1.f, 0.35f, 0.3f);
    }
    else if (ZA_STRSTR(n, "v_nail") || ZA_STRSTR(n, "v_lava"))
    {
        color(1.f, 0.65f, 0.35f);
    }
    else if (ZA_STRSTR(n, "v_rock") || ZA_STRSTR(n, "v_prox") || ZA_STRSTR(n, "v_multi"))
    {
        color(1.f, 0.55f, 0.3f);
    }
    else if (const int v = adguns::variantOf(n); v >= 0) // AD support: an AD soldier's gun's own (vr_adguns.hpp FireFeel)
    {
        const adguns::FireFeel& feel = adguns::fireFeel(v);
        color(feel.light.r, feel.light.g, feel.light.b);
        dl->radius *= feel.lightRadius;
        dl->decay *= feel.lightRadius;
    }
}

// The rope of a grappling gun lying about (its hook's own beam: the server sends the gun's place as it has it): from the
// muzzle of the gun as drawn, vr_grapple_rope_depth inside it. The gun: the grappling gun drawn nearest the beam's start
// (`key`: the beam's), unless another gun's rope starts nearer it: that gun is the other rope's. (A gun just taken or
// gone, its rope still drawn a moment, went from the gun lying nearest: a phantom rope from another gun to this hook,
// NOTES.md vrfiringrange_2026-09-30_02-56-42.) Your own holstered guns too, the beam starting at one: its hook's rope.
namespace
{
// thrownGunRopeStart's memory (the client's frame).
struct RopeStartState
{
    glm::vec3 lastOut{0.f}; // the start we put: the server's sent again only with its next beam
    double    logAt = 0.0;  // vr_grapple_debug 2's next print
};
// seat-shared: a drawn effect's memory (the effects: phase 7)
RopeStartState ropeStart;
} // namespace

void thrownGunRopeStart(int key, float* start)
{
    const glm::vec3 s{start[0], start[1], start[2]};
    const entity_t* gun            = nullptr;
    bool            mirrored       = false;
    float           best           = 96.f;
    const int       viewer         = cl.viewentity;
    const auto      claimedByOther = [&](const glm::vec3& at, float d)
    {
        for (int k = 0; k < MAX_BEAMS; k++)
        {
            const beam_t& b = cl_beams[k];
            if (b.entity != key && b.model && b.starttime <= cl.time && b.endtime >= cl.time &&
                (b.entity >> 16) - 1 == 2 && (b.entity & 0xFFFF) != viewer && glm::distance(at, geom::vec(b.start)) < d)
            {
                return true;
            }
        }
        return false;
    };
    // (as near as vr_view.cpp's holsteredGrappleOut has it: the server's holster place is a rough one)
    float holstered = 24.f;
    for (int i = 0; i < body::HolsterCount; i++)
    {
        const int               owner = key & 0xFFFF;
        const view::ViewEntity* ve    = owner == viewer ? view::holsterGun(i) : mpavatar::drawnHolster(owner, i);
        if (!ve || !modelmeta::is(ve->ent.model, modelmeta::Id::VGrpple))
        {
            continue;
        }
        const glm::vec3 at = geom::vec(ve->ent.origin);
        const float     d  = glm::distance(at, s);
        if (d < holstered)
        {
            best = holstered = d;
            gun              = &ve->ent;
            mirrored         = ve->mirrored;
        }
    }
    for (const int i : entlists::here(ENTLIST_MODEL))
    {
        const entity_t& e = cl_entities[i];
        if (!e.model || e.model->type != mod_alias || e.msgtime != cl.mtime[0] ||
            !modelmeta::is(e.model, modelmeta::Id::VGrpple))
        {
            continue;
        }
        const glm::vec3 at{e.origin[0], e.origin[1], e.origin[2]};
        const float     d = glm::distance(at, s);
        if (d >= best)
        {
            continue;
        }
        if (!claimedByOther(at, d))
        {
            best     = d;
            gun      = &e;
            mirrored = false;
        }
    }
    const int slot = gun ? weapons::slotForModel(gun->model) : -1;
    if (slot < 0)
    {
        return;
    }
    const glm::vec3 handle{gun->origin[0], gun->origin[1], gun->origin[2]};
    const glm::vec3 muzzle  = view::anchorPosition(*gun,
                                                   mirrored,
                                                   0.f,
                                                   weapons::anchor(slot, weapons::Key::MuzzleAnchor),
                                                   weapons::vec(slot,
                                                                weapons::Key::MuzzleOffsetX,
                                                                weapons::Key::MuzzleOffsetY,
                                                                weapons::Key::MuzzleOffsetZ));
    const glm::vec3 along   = muzzle - handle;
    const float     len     = glm::length(along);
    const glm::vec3 at      = len > 1e-3f ? muzzle - along * (za::max(0.f, vr_grapple_rope_depth.value) / len) : muzzle;
    glm::vec3&      lastOut = ropeStart.lastOut;
    const bool      fromServer = glm::distance(s, lastOut) > 0.01f;
    lastOut                    = at;
    if (vr_grapple_debug.value >= 2 && developer.value && fromServer)
    {
        double& logAt = ropeStart.logAt;
        if (realtime >= logAt)
        {
            logAt                 = realtime + 0.5;
            const glm::vec3 local = glm::transpose(held::axesFromAngles(gun->angles, false)) * (muzzle - handle);
            Con_Printf("grapple: the gun lying about: its muzzle at %.2f %.2f %.2f on it (modelpoint's axes)\n",
                       static_cast<double>(local.x),
                       static_cast<double>(local.y),
                       static_cast<double>(local.z));
            Con_Printf(
                "grapple: the gun lying about: its rope from %.1f %.1f %.1f (the server's %.1f %.1f %.1f, %.1f away); the "
                "gun at %.1f %.1f %.1f, angles %.1f %.1f %.1f\n",
                static_cast<double>(at.x),
                static_cast<double>(at.y),
                static_cast<double>(at.z),
                static_cast<double>(s.x),
                static_cast<double>(s.y),
                static_cast<double>(s.z),
                static_cast<double>(glm::distance(at, s)),
                static_cast<double>(handle.x),
                static_cast<double>(handle.y),
                static_cast<double>(handle.z),
                static_cast<double>(gun->angles[0]),
                static_cast<double>(gun->angles[1]),
                static_cast<double>(gun->angles[2]));
        }
    }
    start[0] = at.x;
    start[1] = at.y;
    start[2] = at.z;
}

// A hand's lightning (beam id 0: the off hand's, 1: the main hand's) lasts 0.2 s after the server last sent it: thrown,
// dropped or holstered while firing, its gun left the hand and the beam went on from the empty hand (NOTES.md
// vrfiringrange_2026-10-01_11-41-09). It ends as soon as the hand no longer holds the lightning gun.
extern "C" int VR_BeamGone(int ent)
{
    const int id = (ent >> 16) - 1;
    if (!vrProtocol() || !(cl.protocolflags & PRFL_QUAKEVR_PROGS) || id < 0 || id > 1 || (ent & 0xFFFF) != cl.viewentity)
    {
        return 0;
    }
    // (any lightning-kind model: our Thunderbolt's, Dwell's Crystal Lance's: its beam ended the frame it began, only
    // its impact's smoke shown; NOTES.md vrtesthall_2026-11-22_15-57-29)
    const qmodel_t* const held = weapons::heldModel(id);
    if (held && (modelmeta::is(held, modelmeta::Id::VLight) || gunfx::weaponIdOf(held) == WID_LIGHTNING))
    {
        return 0;
    }
    Con_DPrintf("beam: the %s hand's lightning ended: its gun left the hand\n", id == HAND_MAIN ? "main" : "off");
    return 1;
}

extern "C" float VR_BeamLife(int ent)
{
    return lancecharge::beamLife(ent);
}

// The player's own beams follow the gun as drawn, every frame, rather than where the server last
// saw it (a few frames late, and stepping at the server's rate). Beam ids 0 and 1 (the off and
// main hands' lightning) start at that hand's muzzle and aim along the hand, keeping their length;
// 2 and 3 (the grappling hook's rope) start vr_grapple_rope_depth inside it and end at the hook, where it is drawn. A
// grappling gun lying about: its rope from its muzzle as drawn (thrownGunRopeStart).
extern "C" int VR_UpdateBeam(int ent, float* start, float* end, int* drawnHand)
{
    *drawnHand   = -1;
    const int id = (ent >> 16) - 1;
    if (!vrProtocol() || id < 0 || id > 3)
    {
        return 0;
    }
    if ((ent & 0xFFFF) != cl.viewentity)
    {
        glm::vec3 tip;
        if (id == 2)
        {
            thrownGunRopeStart(ent, start);
        }
        else if (id < 2 && lancecharge::boltStart(ent & 0xFFFF, id, geom::vec(start), tip))
        {
            geom::store(tip, start); // (another player's Crystal Lance: its bolt from its middle crystal's tip as drawn)
        }
        return 0;
    }

    const int           hand = id & 1;
    const hands::State& s    = hands::current();
    if (s.muzzleValid[hand])
    {
        const glm::vec3 muzzle = s.muzzle[hand] + modelcollide::drawnOffset(hand) +
                                 selfcollide::drawnOffset(hand); // as drawn (vr_model_collide, vr_body_collide)
        if (id < 2)
        {
            const float     len = glm::distance(geom::vec(start), geom::vec(end));
            const glm::vec3 e   = muzzle + hands::forward(view::heldShotAngles(s.rot[hand], hand)) * len;
            end[0]              = e.x;
            end[1]              = e.y;
            end[2]              = e.z;
        }
        glm::vec3 from = muzzle;
        if (id >= 2)
        {
            // The rope: a little inside the barrel (it comes out of the gun, not off its end).
            from -= hands::forward(weapons::shotAngles(s.rot[hand], weapons::heldSlot(hand), hand == HAND_OFF)) *
                    za::max(0.f, vr_grapple_rope_depth.value);
        }
        glm::vec3 tip;
        if (id < 2 && lancecharge::boltStart(cl.viewentity, hand, from, tip))
        {
            from = tip; // (the Crystal Lance: its bolt from its middle crystal's tip as drawn; its end kept on the aim)
        }
        else if (id < 2 && flatplay::active())
        {
            *drawnHand = hand; // shock::frame places this end once the gun has its sway, bob and turn lag.
        }
        start[0] = from.x;
        start[1] = from.y;
        start[2] = from.z;
    }
    if (id < 2)
    {
        return 0;
    }

    // The rope's end: the hook as drawn (interpolated) rather than as last sent, the nearest hook
    // to where the server put the end.
    const entity_t* hook = nullptr;
    float           best = 48.f;
    for (const int i : entlists::here(ENTLIST_MODEL))
    {
        const entity_t& e = cl_entities[i];
        if (!e.model || e.msgtime != cl.mtime[0] || !modelmeta::is(e.model, modelmeta::Id::Hook))
        {
            continue;
        }
        const float d = glm::distance(geom::vec(e.msg_origins[0]), geom::vec(end));
        if (d < best)
        {
            best = d;
            hook = &e;
        }
    }
    if (hook)
    {
        for (int k = 0; k < 3; k++)
        {
            end[k] += hook->origin[k] - hook->msg_origins[0][k];
        }
    }
    return 1;
}

// (mpoverflow) the client's own reliable commands (qvr::client::forwardCommand)
extern "C" void VR_ForwardToServer(const char* text)
{
    qvr::client::forwardCommand(text);
}

extern "C" void VR_FlushHeldCommands()
{
    qvr::client::flushHeldCommands();
}

extern "C" void VR_ClientReliableStats()
{
    qvr::client::reliableStats();
}
