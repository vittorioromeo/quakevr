// vr_view.cpp -- see vr_view.hpp. Ported from the old engine's view.cpp (V_RenderView_*).

#include <stddef.h>
#include "q_types.h"
#include "client_seat.h"
#include "vr_hand.hpp"
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/mat3x3.hpp>
#include <glm/mat4x4.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/matrix.hpp>
#include <glm/trigonometric.hpp>
#include <glm/gtc/quaternion.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "q_limits.h"
#include "q_items.h"
#include "common.h"
#include "zone.h"
#include "mathlib.h"
#include "cvar.h"
#include "protocol.h"
#include "server.h"
#include "console.h"
#include "render.h"
#include "client.h"
#include "gl_model.h"
#include "world.h"
#include "glquake.h"
#include "host.h"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/UIntPtrT.hpp"
#include "Zancle/Math/Asin.hpp"
#include "Zancle/Math/Atan.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Exp.hpp"
#include "Zancle/Math/Fmax.hpp"
#include "Zancle/Math/Fmin.hpp"
#include "Zancle/Math/Remainder.hpp"
#include "vr_adtank.hpp"
#include "vr_anchor.hpp"
#include "vr_autopump.hpp"
#include "vr_avatar.hpp"
#include "vr_backend.hpp"
#include "vr_bloodstream.hpp"
#include "vr_body.hpp"
#include "vr_bodyblood.hpp"
#include "vr_bodycal.hpp"
#include "vr_bodyclone.hpp"
#include "vr_bodycontact.hpp"
#include "vr_box3d.hpp"
#include "vr_bullettime.hpp"
#include "vr_cellcord.hpp"
#include "vr_chainsaw.hpp"
#include "vr_drill.hpp"
#include "vr_drillsound.hpp"
#include "vr_drillspin.hpp"
#include "vr_client.hpp"
#include "vr_climb.hpp"
#include "vr_collectfx.hpp"
#include "vr_color.hpp"
#include "vr_comfortfade.hpp"
#include "vr_deathview.hpp"
#include "vr_drawblend.hpp"
#include "vr_emissive.hpp"
#include "vr_explosiondebris.hpp"
#include "vr_rubble.hpp"
#include "vr_geomod_net.hpp"
#include "vr_geomod_water.hpp"
#include "vr_fatigue.hpp"
#include "vr_fireparticles.hpp"
#include "vr_flamewobble.hpp"
#include "vr_flashlight.hpp"
#include "vr_lighter.hpp"
#include "vr_lighter_pose.hpp"
#include "vr_foegrab.hpp"
#include "vr_gadget.hpp"
#include "vr_gearlights.hpp"
#include "vr_grasp.hpp"
#include "vr_handpose.hpp"
#include "vr_handrig.hpp"
#include "vr_hands.hpp"
#include "vr_held.hpp"
#include "vr_hitmodel.hpp"
#include "vr_ledges.hpp"
#include "vr_lines.hpp"
#include "vr_lowceil.hpp"
#include "vr_magholster.hpp"
#include "vr_main.hpp"
#include "vr_modelcollide.hpp"
#include "vr_modelmetadata.hpp"
#include "vr_move.hpp"
#include "vr_painknock.hpp"
#include "vr_portals.hpp"
#include "vr_posing.hpp"
#include "vr_pouchitems.hpp"
#include "vr_profile.hpp"
#include "vr_protocol.hpp"
#include "vr_render.hpp"
#include "vr_rope.hpp"
#include "vr_screenstyle.hpp"
#include "vr_selfcollide.hpp"
#include "vr_shells.hpp"
#include "vr_shock.hpp"
#include "vr_sightalign.hpp"
#include "vr_smoulder.hpp"
#include "vr_amb_fx.hpp"
#include "vr_stereo.hpp"
#include "vr_text3d.hpp"
#include "vr_touch.hpp"
#include "vr_trace.hpp"
#include "vr_twohand.hpp"
#include "vr_units.hpp"
#include "vr_view.hpp"
#include "vr_playercolour.hpp"
#include "vr_humlook.hpp"
#include "vr_weaponfx.hpp"
#include "vr_walltorch.hpp"
#include "vr_weapons.hpp"
#include "vr_worldui.hpp"
#include "vr_window.hpp"
#include "vr_wounds.hpp"
#include "vr_drips.hpp"
#include "vr_mem.hpp"
#include "vr_playergore.hpp"
#include "vr_view_internal.hpp"
#include "glm/fwd.hpp"
#include "vr_weaponstudio.hpp" // (vr_weaponstudio_viewFrame: its view-side markers, over this view)
#include "vr_agarmor.hpp"
#include "vr_blender.hpp" // (blender::addPreview: vr_model_show's model)
#include "vr_ambient.hpp"
#include "vr_axestick.hpp"
#include "vr_attach.hpp"
#include "vr_menu.hpp"
#include "vr_kickcancel.hpp"
#include "vr_holsterzones.hpp"
#include "vr_dirparryviz.hpp"
#include "vr_disarmviz.hpp"
#include "vr_flatkick.hpp"
#include "vr_ledgeshow.hpp"
#include "vr_nav.hpp"
#include "vr_navfollow.hpp"
#include "vr_hull.hpp"
#include "vr_gunsfx.hpp"
#include "vr_holstersetup.hpp"
#include "vr_hotblade.hpp"
#include "vr_goresound.hpp"
#include "vr_grasssound.hpp"
#include "vr_grasshands.hpp"
#include "vr_grasscut.hpp"
#include "vr_amb_webs.hpp"
#include "vr_adcrossbow.hpp"
#include "vr_fgfx.hpp"
#include "vr_meleehud.hpp"
#include "vr_flail.hpp"
#include "vr_dynamite_fx.hpp"
#include "vr_adweapons.hpp"
#include "vr_mdldequant.hpp"
#include "vr_meleeshow.hpp"
#include "vr_nailslide.hpp"
#include "vr_mpavatar.hpp"
#include "vr_caldemo.hpp"
#include "vr_seat.hpp"
#include "vr_players_iter.hpp"
#include "vr_seat_dispatch.hpp"
#include "vr_seated.hpp"
#include "vr_ragtool.hpp"
#include "vr_deathstudio.hpp"
#include "vr_flatattach.hpp"
#include "vr_flatpress.hpp"
#include "vr_flatgrenade.hpp"
#include "vr_flatplay.hpp"
#include "vr_flatprocreload.hpp"
#include "vr_flathit.hpp"
#include "vr_flatsight.hpp"
#include "vr_flatswim.hpp"
#include "vr_flattp.hpp"
#include "vr_geom.hpp"
#include "cvars/vr_cvars_ammo.hpp"
#include "cvars/vr_cvars_attach.hpp"
#include "cvars/vr_cvars_body.hpp"
#include "cvars/vr_cvars_debug.hpp"
#include "cvars/vr_cvars_flat.hpp"
#include "cvars/vr_cvars_gadget.hpp"
#include "cvars/vr_cvars_holster.hpp"
#include "cvars/vr_cvars_misc_f.hpp"
#include "cvars/vr_cvars_misc_g.hpp"
#include "cvars/vr_cvars_misc_h.hpp"
#include "cvars/vr_cvars_misc_l.hpp"
#include "cvars/vr_cvars_misc_n.hpp"
#include "cvars/vr_cvars_misc_p.hpp"
#include "cvars/vr_cvars_misc_q.hpp"
#include "cvars/vr_cvars_misc_s.hpp"
#include "cvars/vr_cvars_misc_u.hpp"
#include "cvars/vr_cvars_misc_w.hpp"
#include "cvars/vr_cvars_player.hpp"
#include "cvars/vr_cvars_reload.hpp"
#include "cvars/vr_cvars_test.hpp"
#include "cvars/vr_cvars_weapon.hpp"
#include "tunables/vr_tunables_flat.hpp"
#include "tunables/vr_tunables_grapple.hpp"
#include "tunables/vr_tunables_misc_a.hpp"
#include "tunables/vr_tunables_misc_f.hpp"
#include "tunables/vr_tunables_misc_g.hpp"
#include "tunables/vr_tunables_misc_h.hpp"
#include "tunables/vr_tunables_misc_n.hpp"
#include "tunables/vr_tunables_misc_p.hpp"
#include "tunables/vr_tunables_misc_q.hpp"
#include "tunables/vr_tunables_misc_r.hpp"
#include "tunables/vr_tunables_misc_s.hpp"
#include "tunables/vr_tunables_misc_u.hpp"
#include "tunables/vr_tunables_reload.hpp"
#include "vr_weaponvalues.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strncmp.hpp"
#include "Zancle/Base/Strstr.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/Floor.hpp"
#include "Zancle/Math/Fmod.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/Math/Sqrt.hpp"
#include "Zancle/String/String.hpp"
#include "vr_api_host.h"
#include "vr_api_client.h"
#include "vr_api_render.h"

// (out of line, not inlined: buildtu, BUILD_SPEED.md)
[[gnu::noinline]] qvr::view::ViewEntity::ViewEntity() = default;

namespace view_detail
{
namespace
{
} // namespace

SeatView& seatView()
{
    return qvr::seat::part<SeatView>(qvr::seat::current(), qvr::seat::Part::View);
}

SeatView& seatViewOf(const int s)
{
    return s < 0 ? seatView() : qvr::seat::part<SeatView>(qvr::seat::at(s), qvr::seat::Part::View);
}

// `indexWithGrip`: the index finger closes with the grip too (a hand holding something that is not its own gun: a
// foregrip, a blade, a box: its trigger does not fire, and the controller's has no sensor for a finger resting on it).
[[nodiscard]] float targetCurl(const HandInput& in, int finger, bool indexWithGrip)
{
    const auto curl = [](float v) { return CLAMP(0.f, v + vr_finger_grip_bias.value, 1.f); };

    switch (finger)
    {
        case FingerBase:
            return 0.f;
        case FingerThumb:
        {
            if (!vrActive())
            {
                return 1.f; // flat screen: a closed thumb, as the old engine
            }
            const bool othersCurled = (curl(in.triggerValue) + 3.f * curl(in.gripValue)) / 4.f > 0.5f;
            return in.thumbTouch || (vr_finger_auto_close_thumb.value && othersCurled) ? 1.f : 0.f;
        }
        case FingerIndex:
        {
            // Resting on the trigger (its touch sensor): curled half way, onto the trigger (its grasp's stop).
            const float trigger = in.triggerTouch ? za::fmax(in.triggerValue, 0.5f) : in.triggerValue;
            return curl(indexWithGrip && vr_hand_fit.value ? za::fmax(trigger, in.gripValue) : trigger);
        }
        default:
            return curl(in.gripValue);
    }
}

namespace
{
[[nodiscard]] float biasFor(int hand, int finger)
{
    // Posing (vr_posing.cpp): the weapon hand holds the posed weapon; the other hand, posing a hotspot, helps.
    // In a holster (Target::Holster) both hands are drawn empty.
    const bool posed = posing::active() && posing::session().target != posing::Target::Holster &&
                       hand == posing::session().weaponHand;
    if (posing::active() && posing::session().target == posing::Target::Holster)
    {
        return 0.f;
    }
    const bool posingHelper = posing::active() && !posed && posing::session().target == posing::Target::Hotspot;
    // Posing the weapon unsolved (posing::showSolved): the controller's plain curls, no tweaks.
    const bool posingPlain = posed && posing::session().target == posing::Target::Weapon && !posing::showSolved();
    if (finger == FingerBase || posingHelper || posingPlain || (!posed && twohand::drawnHelping(hand)))
    {
        return 0.f;
    }
    // The held torch's (its grip's finger tweaks: vr_flashlight_low_bias_*, _high_bias_*).
    if (flashlight::Fingers torch; !posed && (lighterpose::fingers(hand, torch) || flashlight::fingers(hand, torch)))
    {
        return CLAMP(-1.f, torch.bias[finger - FingerThumb], 1.f);
    }
    const int slot = posed ? posing::session().slot : weapons::heldSlot(hand);
    if (slot < 0 || slot == weapons::fistSlot())
    {
        return 0.f;
    }
    constexpr Key keys[FingerCount] = {Key::FingerThumbBias,
                                       Key::FingerThumbBias,
                                       Key::FingerIndexBias,
                                       Key::FingerMiddleBias,
                                       Key::FingerRingBias,
                                       Key::FingerPinkyBias};
    float         bias              = weapons::value(slot, keys[finger]);
    if (finger == FingerThumb && !posed)
    {
        bias += weapons::value(slot, Key::RevThumbBias) * gripFlip(hand); // (held reversed: the thumb over the pommel)
    }
    return CLAMP(-1.f, bias, 1.f);
}

[[gnu::noinline]] void updateFingerFrames()
{
    const float dt = fingerFramesTime() >= 0.0 ? static_cast<float>(CLAMP(0.0, cl.time - fingerFramesTime(), 0.1)) : 0.f;
    fingerFramesTime() = cl.time;

    const InputState& input    = tracking().input;
    const float       step     = dt * vr_finger_blending_speed.value;
    const auto        approach = [&](float& value, float target)
    {
        if (vr_finger_blending_speed.value <= 0.f) // instant
        {
            value = target;
            return;
        }
        value = value < target ? za::fmin(value + step, target) : za::fmax(value - step, target);
    };
    // Posing a hotspot (vr_posing.cpp): the weapon hand, drawn holding the floating weapon, holds it closed whatever
    // its controller does (it confirms); the posing hand closes its index finger with its grip, as a helping hand does.
    const bool posingHotspot = posing::active() && posing::session().target == posing::Target::Hotspot;
    HandInput  holding;
    holding.gripValue  = 1.f;
    holding.thumbTouch = holding.triggerTouch = true;
    for (int hand = 0; hand < 2; hand++)
    {
        const bool holder = posingHotspot && hand == posing::session().weaponHand;
        // Flatscreen play has no controller to squeeze: a hand holding a weapon (one or two hands), or drawn on its
        // two-handed hotspot (the stance's and the ironsight's look hand), grips as a headset's does with its grip
        // pressed and the index finger resting on the trigger (on the fore-end, the helper's index closes with the grip).
        const int flatSlot = flatplay::active() ? weapons::heldSlot(hand) : -1;
        // (polepose, his flat note 2026-11-25: and a hand pinned on the other hand's pole weapon, held as a spear:
        // closed round its shaft, not open.)
        const bool flatGrips = flatplay::active() &&
                               (lighter::held(hand) || (flatSlot >= 0 && flatSlot != weapons::fistSlot()) ||
                                twohand::drawnHelping(hand) || view::onFlatPole(hand));
        // (An empty hand in flatscreen play closes into a fist by its share of the guard, and while it punches:
        // flatplay::fistShare.)
        // (ropes3, his flat note 2026-12-03: "the hand is open, so it's not really closed as a fist anymore") And a
        // hand on a climbing hold, by its drawn share on it: closed as a headset's hand climbs with its grip held,
        // whatever its rest's guard (the other hand holding a weapon: the relaxed rest's open hand; flatspear's pin let
        // go of the pole for the rope, where its grip had kept it closed).
        HandInput fist = input.hands[hand];
        // (vrmantle, his VR note 2026-12-12: "the hand model stays open ... close the hand around the ledge") A headset's
        // empty hand holding a ledge by Automatic Mantling's push, its grip not pressed: closed round the lip as a grab.
        const bool ownGrip = !holder && !flatGrips;
        const float climbGrip = ownGrip && (flatplay::active() || climb::pushHolding(hand)) ? climb::drawnShare(hand) : 0.f;
        const float fistShare = ownGrip ? za::fmax(flatplay::active() ? flatplay::fistShare(hand) : 0.f, climbGrip) : 0.f;
        fist.gripValue    = za::fmax(fist.gripValue, fistShare);
        fist.triggerValue = za::fmax(fist.triggerValue, fistShare);
        // (Flat-screen play's procedural reload, prlmove: its free hand holding the round grips it as a headset's hand does,
        // the grip squeezed (blended in by its share), the index closing with it: vr_flatprocreload.cpp gripShare.)
        const float roundShare = flatplay::active() && !holder && !flatGrips ? flatprocreload::gripShare(hand) : 0.f;
        // (reloadstudio2: never the guard's fist under it: a real reload's hand holds the round as a prop, which opens
        // the guard's fist (flatplay::fistShare: carryShare), while the Reload Studio's lock's hand holds none and kept
        // the fist, so its fingers' solve started from another pose and wrapped the same item differently.)
        HandInput onRound       = input.hands[hand];
        onRound.gripValue       = za::fmax(onRound.gripValue, roundShare);
        const HandInput& chosen = holder || flatGrips ? holding
                                  : roundShare > 0.f  ? onRound
                                  : fistShare > 0.f   ? fist
                                                      : input.hands[hand];
        // (Flat-screen play at a world menu panel, both hands empty: the main hand points at its cursor, its index out
        // and the rest closed, as a headset's grip held with the trigger untouched; vr_worldui.cpp flatPose.)
        const float pointShare = flatplay::active() && !holder && !flatGrips ? worldui::flatPointShare(hand) : 0.f;
        HandInput   pointed    = chosen;
        pointed.gripValue      = za::fmax(pointed.gripValue, pointShare);
        pointed.triggerValue *= 1.f - pointShare;
        pointed.triggerTouch = pointed.triggerTouch && pointShare <= 0.f;
        // (flathandpress: the hand reaching for a wall button, its palm open to it: vr_flatpress.cpp.)
        const float pressOpen = flatplay::active() && !holder && !(flatSlot >= 0 && flatSlot != weapons::fistSlot())
                                    ? flatpress::openShare(hand)
                                    : 0.f;
        HandInput   opened    = pointShare > 0.f ? pointed : chosen;
        opened.gripValue *= 1.f - pressOpen;
        opened.triggerValue *= 1.f - pressOpen;
        opened.thumbTouch   = opened.thumbTouch && pressOpen < 0.5f;
        opened.triggerTouch = opened.triggerTouch && pressOpen < 0.5f;
        const HandInput& in = pressOpen > 0.f ? opened : pointShare > 0.f ? pointed : chosen;
        // Holding something (the index finger closes with the grip, the trigger or not): the other hand's weapon, a
        // prop, the torch, a body (an enemy, a limb, a tug's weapon: holdsBody).
        const bool holdsOther = posingHotspot ? !holder
                                              : (twohand::drawnHelping(hand) && pressOpen < 0.5f) ||
                                                    held::heldEntity(hand) != 0 || lighter::held(hand) ||
                                                    flashlight::holds(hand) || holdsBody(hand) || roundShare > 0.f;
        // (Flatscreen swimming, an empty hand: open for the stroke, its fingers together and the palm cupped, the thumb
        // along the index: vr_flat_swim_cup's curl, its share of the stroke; vr_flatswim.cpp.)
        const float swimOpen = flatplay::active() && !holder && !flatGrips ? flatswim::openShare(hand) : 0.f;
        const float cup      = za::clamp(vr_flat_swim_cup.value, 0.f, 1.f);
        // (A free hand guiding the other hand's flat throw: its fingers open by vr_flat_throw_guide_open, its share of
        // the guide; vr_flatgrenade.cpp.)
        const float guide     = flatplay::active() && !holder && !flatGrips ? flatgrenade::guideShare(hand) : 0.f;
        const float guideCurl = 1.f - za::clamp(vr_flat_throw_guide_open.value, 0.f, 1.f);
        // (ropes12, his ask 2026-11-23) On a climbable rope or pole the thumb closes round it whatever the controller's
        // thumb rest says (VR; flat play's thumb is always closed): it wraps it, stopped on its surface (ropeHeld).
        glm::vec3  ropeAt, ropeUp;
        float      ropeThick = 0.f, ropeWeight = 0.f;
        const bool onRope = climb::gripLine(hand, ropeAt, ropeUp, ropeThick, ropeWeight) && ropeWeight >= 0.5f;
        for (int finger = 0; finger < FingerCount; finger++)
        {
            const float curl   = finger == FingerThumb && onRope ? 1.f : targetCurl(in, finger, holdsOther);
            float       shaped = finger == FingerBase || swimOpen <= 0.f ? curl : curl + (cup - curl) * swimOpen;
            if (finger != FingerBase && guide > 0.f)
            {
                shaped += (za::fmin(shaped, guideCurl) - shaped) * guide; // (opened, never closed further)
            }
            approach(fingerFrames()[hand][finger], shaped * 5.f);
            approach(fingerBias()[hand][finger], biasFor(hand, finger));
        }
    }
}
} // namespace

namespace
{
// The magazines' reference points (QC vr_reload.qc VR_Reload_MagRef): each prop's top, its feed end (make_mags.py: up
// its +z from its middle), moved by vr_reload_mag_<kind>_x/y/z (its model units), with its own radius: it seats when it
// comes within the gun's radius plus its own of the gun's point.
struct MagProp
{
    const char* model;
    float       top;
    cvar_t*     offset[3];
    cvar_t*     radius;
};
constexpr MagProp magProps[] = {
    {"progs/vr_mag_nail.mdl", 3.3f, {&vr_reload_mag_nail_x, &vr_reload_mag_nail_y, &vr_reload_mag_nail_z}, &vr_reload_mag_nail_radius},
    {"progs/vr_mag_snail.mdl",
     4.7f,
     {&vr_reload_mag_snail_x, &vr_reload_mag_snail_y, &vr_reload_mag_snail_z},
     &vr_reload_mag_snail_radius},
    {"progs/vr_mag_light.mdl",
     3.6f,
     {&vr_reload_mag_light_x, &vr_reload_mag_light_y, &vr_reload_mag_light_z},
     &vr_reload_mag_light_radius},
    // The nail pistol's (make_nailpistol_mags.py): its body's top (the nails peek 0.3 over it).
    {"progs/vr_mag_npistol.mdl",
     2.76f,
     {&vr_reload_mag_npistol_x, &vr_reload_mag_npistol_y, &vr_reload_mag_npistol_z},
     &vr_reload_mag_npistol_radius},
};
#define QVR_WELL_OFFSETS(k)       \
    {&vr_reload_well_##k##_x,     \
     &vr_reload_well_##k##_y,     \
     &vr_reload_well_##k##_z,     \
     &vr_reload_well_##k##_pitch, \
     &vr_reload_well_##k##_yaw,   \
     &vr_reload_well_##k##_roll}
constexpr MagMount magMounts[] = {
    // clang-format off
    {modelmeta::Id::VNail, "progs/vr_mag_on_v_nail.mdl", "8.8071 1.7302 -0.3806", "progs/vr_magwell_on_v_nail.mdl", {6.9f, 0.f, -1.45f},
        {7.36f, 0.f, -4.72f}, QVR_WELL_OFFSETS(nail), 0},
    {modelmeta::Id::VLava, "progs/vr_mag_on_v_lava.mdl", "8.8071 1.7302 -0.3806", "progs/vr_magwell_on_v_lava.mdl", {6.9f, 0.f, -1.45f},
        {7.36f, 0.f, -4.72f}, QVR_WELL_OFFSETS(nail), 0},
    {modelmeta::Id::VNail2, "progs/vr_mag_on_v_nail2.mdl", "4.7417 4.8402 0.2747", "progs/vr_magwell_on_v_nail2.mdl", {7.2f, 5.17f, 1.76f},
        {7.2f, 9.56f, 3.45f}, QVR_WELL_OFFSETS(snail), 1},
    {modelmeta::Id::VLava2, "progs/vr_mag_on_v_lava2.mdl", "4.7417 4.8402 0.2747", "progs/vr_magwell_on_v_lava2.mdl", {7.2f, 5.17f, 1.76f},
        {7.2f, 9.56f, 3.45f}, QVR_WELL_OFFSETS(snail), 1},
    {modelmeta::Id::VLight, "progs/vr_mag_on_v_light.mdl", "7.0097 0.5622 3.9392", "progs/vr_magwell_on_v_light.mdl", {11.6f, 0.f, 3.f},
        {11.6f, 0.f, -0.6f}, QVR_WELL_OFFSETS(light), 2},
    {modelmeta::Id::VPlasma, "progs/vr_mag_on_v_light_plasma.mdl", "7.0097 0.5622 3.9392", "progs/vr_magwell_on_v_light_plasma.mdl", {11.6f, 0.f, 3.f},
        {11.6f, 0.f, -0.6f}, QVR_WELL_OFFSETS(light), 2},
    // clang-format on
    // AD support: AD's Plasma Gun (vr_adweapons.cpp): the lightning gun's cell and well turned out of its inner side (+y),
    // into the receiver made there; it pops out sideways (QC VR_Reload_MagOutWay: the way the well faces). Seated 0.6 further
    // out than the lightning gun's would be (his VR notes 2026-10-18: it shows a little more; vr_adweapons.cpp plasmaSeat).
    {modelmeta::Id::AdVrPlasma,
     "progs/vr_mag_on_v_plasma.mdl#vr",
     "11.6 1.5 4.5",
     "progs/vr_magwell_on_v_plasma.mdl#vr",
     {11.6f, 2.1f, 4.5f},
     {11.6f, 5.7f, 4.5f},
     QVR_WELL_OFFSETS(adplasma),
     2},
    // The nail pistol's, up its grip (make_nailpistol_mags.py: its top 0.468 0 2.201 in the Body's frame, out along the
    // grip's lean, 12 degrees back): no receiver drawn (the grip is its well: `well` none).
    {modelmeta::Id::VNailPistol,
     "progs/vr_mag_on_v_nailpistol.mdl",
     "0.4678 0 2.2008",
     nullptr,
     {0.4678f, 0.f, 2.2008f},
     {-0.0669f, 0.f, -0.5072f},
     QVR_WELL_OFFSETS(npistol),
     3},
    // (Its lava nails' look, nplava: the same gun in its lava skin, its seated magazine the lava one.)
    {modelmeta::Id::VNailPistolLava,
     "progs/vr_mag_on_v_nailpistol_lava.mdl",
     "0.4678 0 2.2008",
     nullptr,
     {0.4678f, 0.f, 2.2008f},
     {-0.0669f, 0.f, -0.5072f},
     QVR_WELL_OFFSETS(npistol),
     3},
};
#undef QVR_WELL_OFFSETS
} // namespace

// The distance from `p` to the box `box` (its middle, its three half-axes: hands::State::magBox); 0 inside it.
[[nodiscard]] float boxDistance(const glm::vec3 (&box)[4], const glm::vec3& p)
{
    const glm::vec3 d       = p - box[0];
    glm::vec3       nearest = box[0];
    for (int i = 1; i < 4; i++)
    {
        const float len2 = glm::dot(box[i], box[i]);
        if (len2 > 0.f)
        {
            nearest += box[i] * za::clamp(glm::dot(d, box[i]) / len2, -1.f, 1.f);
        }
    }
    return glm::distance(p, nearest);
}
// The way out of a gun's well (along the magazine's length; the nail pistol's, the grip's lean: from home to its load point).
[[nodiscard]] glm::vec3 magOutAxis(const MagMount& mount)
{
    if (mount.kind == 3)
    {
        for (const LoadPort& port : loadPorts)
        {
            if (port.model == mount.gun)
            {
                return glm::normalize(port.point - mount.seat);
            }
        }
    }
    return glm::normalize(mount.centre - mount.seat);
}

[[nodiscard]] float magSlideTravel(int hand, const MagMount& mount)
{
    return magSlideTravel(magSlides()[hand], mount);
}

[[nodiscard]] float magSlideTravel(const MagSlide& st, const MagMount& mount)
{
    if (st.mode == MagSlide::Mode::None)
    {
        return 0.f;
    }
    const bool  pistol  = mount.kind == 3;
    const float travel  = za::max(pistol ? vr_nailpistol_mag_travel.value : vr_reload_mag_seat_travel.value, 0.f);
    const float elapsed = static_cast<float>(vr_gametime - st.start);
    if (st.mode == MagSlide::Mode::Seat)
    {
        // Pushed in: at its fastest as it starts, easing to a stop at home.
        const float span = pistol ? vr_nailpistol_mag_seat_time.value : vr_reload_mag_seat_time.value;
        const float left = 1.f - za::clamp(elapsed / za::max(span, 0.001f), 0.f, 1.f);
        return travel * left * left;
    }
    // Out from rest, gathering speed: the pop goes on from it. Full a frame before the server lets it go (its box, last
    // frame's, is where the loose one starts: magazineBox), and it waits there if the server is later.
    const float eject = vr_nailpistol_mag_eject_time.value;
    const float span  = za::max(eject - st.dt, eject * 0.25f);
    const float gone  = za::clamp(elapsed / za::max(span, 0.001f), 0.f, 1.f);
    return travel * gone * gone;
}

void magSlideStep(int hand, const qmodel_t* gun)
{
    magSlideStep(magSlides()[hand],
                 gun,
                 view::ownGunLook(hand),
                 cl.stats[hand == HAND_MAIN ? protocol::STAT_QVR_WEAPONUID : protocol::STAT_QVR_WEAPONUID2]);
}

void magSlideStep(MagSlide& st, const qmodel_t* gun, const VrGunLook& look, int uid)
{
    if (st.frame == host_framecount)
    {
        return;
    }
    st.frame                      = host_framecount;
    st.dt                         = st.time >= 0.0 ? static_cast<float>(CLAMP(0.0, vr_gametime - st.time, 0.1)) : 0.f;
    st.time                       = vr_gametime;
    const bool            noMag   = (look.flags & weaponFlagNoMag) != 0;
    const bool            out     = look.has(VrGunLook::magOutBit);
    const MagMount* const mount   = look.has(VrGunLook::magsShownBit) ? magMountFor(gun) : nullptr;
    const bool            sameGun = st.uid == uid && st.gun == gun;
    const float           seat    = !mount             ? 0.f
                                    : mount->kind == 3 ? vr_nailpistol_mag_seat_time.value
                                                       : vr_reload_mag_seat_time.value;
    if (out && mount)
    {
        if (st.mode != MagSlide::Mode::Out)
        {
            st.mode  = MagSlide::Mode::Out;
            st.start = vr_gametime;
        }
    }
    else if (st.mode == MagSlide::Mode::Out)
    {
        st.mode = MagSlide::Mode::None; // (loose now, or the gun gone)
    }
    if (!out && mount && sameGun && st.noMag && !noMag && seat > 0.f)
    {
        st.mode  = MagSlide::Mode::Seat;
        st.start = vr_gametime;
    }
    else if (st.mode == MagSlide::Mode::Seat && (noMag || !sameGun || !mount || vr_gametime - st.start >= seat))
    {
        st.mode = MagSlide::Mode::None;
    }
    if (!noMag)
    {
        st.rounds = look.clip;
    }
    st.noMag = noMag;
    st.uid   = uid;
    st.gun   = gun;
}

[[nodiscard]] const MagMount* magMountFor(const qmodel_t* gun)
{
    if (!gun || gun->type != mod_alias)
    {
        return nullptr;
    }
    const auto& info = modelmeta::get(gun);
    for (const MagMount& m : magMounts)
    {
        if (info.is(m.gun))
        {
            return &m;
        }
    }
    return nullptr;
}

bool magazinesShown()
{
    return cl.stats[protocol::STAT_QVR_RELOADMODE] == 3 || flatplay::active();
}

namespace
{
// ammomags: the guns whose button switches their ammo (QC weapons.qc ToggleSecondaryAmmo), in either look.
enum class AmmoGun
{
    None,
    Nail,
    SuperNail,
    Grenade,
    Rocket,
    Light,
    NailPistol
};

[[nodiscard]] AmmoGun ammoGunOf(const qmodel_t* model)
{
    using modelmeta::Id;
    const modelmeta::ModelMetadata& m = modelmeta::get(model);
    if (m.is(Id::VNail) || m.is(Id::VLava))
    {
        return AmmoGun::Nail;
    }
    if (m.is(Id::VNail2) || m.is(Id::VLava2))
    {
        return AmmoGun::SuperNail;
    }
    if (m.is(Id::VRock) || m.is(Id::VMulti))
    {
        return AmmoGun::Grenade;
    }
    if (m.is(Id::VRock2) || m.is(Id::VMulti2))
    {
        return AmmoGun::Rocket;
    }
    if (m.is(Id::VLight) || m.is(Id::VPlasma))
    {
        return AmmoGun::Light;
    }
    if (m.is(Id::VNailPistol) || m.is(Id::VNailPistolLava))
    {
        return AmmoGun::NailPistol;
    }
    return AmmoGun::None;
}
} // namespace

bool ammoFollowsRoundsHere(const qmodel_t* model)
{
    const AmmoGun gun = model ? ammoGunOf(model) : AmmoGun::None;
    if (gun == AmmoGun::None)
    {
        return false;
    }
    const bool launcher = gun == AmmoGun::Grenade || gun == AmmoGun::Rocket;
    if (launcher && vr_reload_front.value == 0.f)
    {
        return false; // (the launchers loaded at the muzzle only with vr_reload_front: else they reload at the hips)
    }
    if (flatplay::active())
    {
        // (Flat-screen play's procedural reload on, the server's: STAT_QVR_FLATRELOAD's 64, QC VR_FLATRL_PROC_ON. N
        // still switches the ammo there: the button alone goes.)
        return cl.stats[protocol::STAT_QVR_RELOADMODE] != 0 && (cl.stats[protocol::STAT_QVR_FLATRELOAD] & 64) != 0;
    }
    const cvar_t& own  = gun == AmmoGun::Nail        ? vr_reload_mode_nail
                         : gun == AmmoGun::SuperNail ? vr_reload_mode_snail
                         : gun == AmmoGun::Grenade   ? vr_reload_mode_gl
                         : gun == AmmoGun::Rocket    ? vr_reload_mode_rl
                         : gun == AmmoGun::Light     ? vr_reload_mode_light
                                                     : vr_reload_mode_npistol;
    const float   mode = own.value >= 0.f ? own.value : vr_reload_mode.value;
    return static_cast<int>(mode) == 3;
}

bool ammoButtonHidden(const qmodel_t* model, const VrGunLook* look)
{
    if (!model || ammoGunOf(model) == AmmoGun::None)
    {
        return false;
    }
    return look ? look->has(VrGunLook::ammoByMagBit) : ammoFollowsRoundsHere(model);
}

namespace
{
// The shotgun's auto pump (vr_autopump.cpp; polish_weapons.py auto_pump, split_auto_pump): its moving fore-end and the
// gun without it, made in v_shot.mdl's model space with its header (scale, origin) and frames (setupPumps).
constexpr const char* pumpModelName     = "progs/vr_pump_on_v_shot.mdl";
constexpr const char* pumpBodyModelName = "progs/vr_pumpbody_on_v_shot.mdl";

// The super shotgun broken open (immersive reloading's phase 2b; QC vr_reload.qc, QVR_WPNFLAG_SSG_OPEN): drawn as
// make_ssg_open.py's two parts of v_shot2.mdl (made in its model space: +x forward, +y left, +z up), the frame where
// the gun is and the barrels turned down about the hinge by vr_reload_ssg_open_angle, dropping open and snapping shut
// over a few frames (ssgStep: smooth at any frame rate); the barrels' skin shows its loaded chambers (0, 1, 2). Closed,
// the gun is drawn as itself. Its load point turns with the barrels (setupWeapon), as its casings do (vr_shells.cpp).
constexpr const char* ssgFrameModel   = "progs/vr_ssg_frame_on_v_shot2.mdl";
constexpr const char* ssgBarrelsModel = "progs/vr_ssg_barrels_on_v_shot2.mdl";
constexpr glm::vec3   ssgHinge{12.6f, 0.f, 3.2f}; // the hinge pin, under the barrels at the receiver's front
constexpr int         weaponFlagSsgOpen = 32;     // QC's QVR_WPNFLAG_SSG_OPEN (vr_defs.qc)
constexpr float       ssgOpenSpeed      = 450.f;  // degrees a second the barrels drop open,
constexpr float       ssgCloseSpeed     = 900.f;  // and snap shut
double                worldSsgPrinted   = -1.0;   // (setupWorldSsgs' debug print: once a second)
double                worldMagPrinted = -1.0; // (setupMagazines' debug print of a lying gun's magazine: once a second)
double worldScreenPrinted = -1.0; // (setupWorldWeapons' debug print of a lying gun's ammo screen: once a second)

// The heavy revolver (QC vr_revolver.qc; Misc/quakevr/models_src/revolver/README.md: the parts, their origins): drawn in
// the hands in its parts (setupRevolverParts): the frame with the hammer and trigger (frames 0 rest, 1 cocked, 2 the
// trigger pulled: the gun's own), the crane about its pivot (+x), the cylinder on it (spun about its +x), a shell in each
// loaded chamber (skins 1 a live blue slug, 3 a spent one). Elsewhere (holstered, lying, a grunt's) as v_revolver.mdl.
constexpr const char* rvFrameModel = "progs/v_revolver_frame.mdl";
constexpr const char* rvCraneModel = "progs/v_revolver_crane.mdl";
constexpr const char* rvCylModel   = "progs/v_revolver_cyl.mdl";
constexpr const char* rvShellModel = "progs/v_revolver_shell.mdl";
constexpr glm::vec3   rvPivot{8.214f, 0.7f, 2.558f};    // the crane's pivot, in the Body's frame
constexpr glm::vec3 rvCylInCrane{-4.45f, -0.7f, 3.05f}; // the cylinder's origin (its back face's middle) in the crane's
constexpr float     rvSwingOut       = 95.f;   // degrees the crane swings out (the README's swing: -95 about +x)
constexpr float     rvChamberPitch   = 1.45f;  // the chambers' radius about the cylinder's axis
constexpr float     rvShellProud     = -0.1f;  // a chambered shell's rim back from the cylinder's face
constexpr float     rvSwingOutSpeed  = 700.f;  // degrees a second it swings out,
constexpr float     rvSwingHomeSpeed = 900.f;  // and home
constexpr float     rvTurnSpeed      = 1440.f; // degrees a second at least the cylinder is drawn turning (a shot's 60)
constexpr int       rvOpenBit        = 4096;   // QC .vr_rv_hud: swung out,
constexpr int       rvRodBit         = 8192;   // its ejector rod pushed,
constexpr int       rvHeldBit        = 131072; // a revolver in that hand
double              rvPrinted        = -1.0;   // (setupRevolverParts' debug print: once a second)

// A point (or a direction) turned `deg` degrees about +x (+y towards +z).
[[nodiscard]] glm::vec3 rvTurnX(const glm::vec3& p, float deg)
{
    const float a = glm::radians(deg);
    const float c = za::cos(a);
    const float s = za::sin(a);
    return {p.x, p.y * c - p.z * s, p.y * s + p.z * c};
}

// Chamber `i`'s axis off the cylinder's (rvChamberPitch round it, `back` along it from the back face), the cylinder
// turned `turn` (the crane's swing and its own: setupRevolverParts). QC's VR_Revolver_ChamberFor counts them alike.
[[nodiscard]] glm::vec3 rvChamberOff(int i, float turn, float back)
{
    const float a = glm::radians(90.f + 60.f * static_cast<float>(i));
    return rvTurnX({back, rvChamberPitch * za::cos(a), rvChamberPitch * za::sin(a)}, turn);
}

// A revolver not in a hand swung out, as the hand's .vr_rv_hud bits: `chambers` the networked byte's low six bits (a
// shell in, from the one under the hammer), the first `clip` of them live, the rest spent (setupHolsterRevolvers,
// setupWorldRevolvers).
[[nodiscard]] int rvOpenBits(int chambers, int clip)
{
    int live = za::max(clip, 0);
    int bits = rvHeldBit | rvOpenBit;
    for (int k = 0; k < 6; k++)
    {
        if (chambers & (1 << k))
        {
            bits |= (live-- > 0 ? 1 : 2) << (2 * k);
        }
    }
    return bits;
}

[[nodiscard]] bool ssgBreaks()
{
    // (Flat-screen play: vr_flatreload.qc breaks it open after its shot, vr_flat_ssg_break.)
    return (cl.stats[protocol::STAT_QVR_RELOADMODE] == 3 && vr_reload_ssg_break.value != 0.f) || flatplay::active();
}

// How far a super shotgun in the world (lying, thrown, carried as a prop) is drawn broken open, by its networked state:
// its barrels' angle (setupWorldSsgs), the one its bayonet and the bayonet's mount ride on (0 shut). propguns3: a super
// shotgun's only: U_QVR_SSGOPEN also says a heavy revolver is swung out (its chambers' byte), and a revolver's points
// turned down about the super shotgun's hinge put its mount 3.09 units off its barrel in vr_attach_report's gap (and
// its load path as propGun gives it).
[[nodiscard]] float worldSsgOpen(const client::EntityVr* net, const qmodel_t* model)
{
    return net && net->ssgOpen && ssgBreaks() && model && modelmeta::is(model, modelmeta::Id::VShot2)
               ? CLAMP(0.f, vr_reload_ssg_open_angle.value, 80.f)
               : 0.f;
}

// A point (or a direction) of the super shotgun's model turned down `deg` degrees about its hinge, as its barrels are.
[[nodiscard]] glm::vec3 ssgTurn(const glm::vec3& p, float deg, bool point = true)
{
    const float     a = glm::radians(deg);
    const float     c = za::cos(a);
    const float     s = za::sin(a);
    const glm::vec3 d = point ? p - ssgHinge : p;
    const glm::vec3 r{d.x * c + d.z * s, d.y, -d.x * s + d.z * c};
    return point ? ssgHinge + r : r;
}
} // namespace

glm::vec3 revolverCraneTurn(const glm::vec3& p, float swing)
{
    return rvPivot + rvTurnX(p - rvPivot, -swing);
}

// The heavy revolver `gun` in `hand` as drawn now: its crane stepped towards out or home, its cylinder the shortest way
// towards its turn (fast enough for a hand's spin). Its swing.
float revolverStep(RevolverDrawn& st, const qmodel_t* gun, int hand)
{
    const bool main = hand == HAND_MAIN;
    // (reloadstudio3: the Reload Studio's lock draws it swung out on the keys a real reload has it out.)
    const int bits = flatprocreload::lockRevolverBits(hand,
                                                      cl.stats[main ? protocol::STAT_QVR_REVOLVER : protocol::STAT_QVR_REVOLVER2]);
    return revolverStep(st, gun, bits, cl.statsf[main ? protocol::STAT_QVR_REVOLVERCYL : protocol::STAT_QVR_REVOLVERCYL2]);
}

float revolverStep(RevolverDrawn& st, const qmodel_t* gun, int bits, float turn)
{
    const bool  rv     = gun && modelmeta::is(gun, modelmeta::Id::VRevolver);
    const float target = rv && (bits & rvHeldBit) && (bits & rvOpenBit) ? rvSwingOut : 0.f;
    const float dt     = st.time >= 0.0 ? static_cast<float>(CLAMP(0.0, vr_gametime - st.time, 0.1)) : 0.f;
    st.time            = vr_gametime;
    if (gun != st.gun)
    {
        st.gun   = gun;
        st.swing = target; // (a gun come to the hand: as it is)
        st.cyl   = turn;
        return st.swing;
    }
    st.swing         = st.swing < target ? za::min(target, st.swing + rvSwingOutSpeed * dt)
                                         : za::max(target, st.swing - rvSwingHomeSpeed * dt);
    const float d    = za::fmod(za::fmod(turn - st.cyl, 360.f) + 540.f, 360.f) - 180.f;
    const float step = za::max(rvTurnSpeed * dt, za::abs(d) * za::min(1.f, 25.f * dt));
    st.cyl           = za::fmod(st.cyl + CLAMP(-step, d, step), 360.f);
    return st.swing;
}

// The angle the super shotgun `gun` (flags `flags`) is drawn open at now, stepped towards open or shut.
float ssgHandStep(SsgDrawn& st, const qmodel_t* gun, int hand)
{
    const int flags = cl.stats[hand == HAND_MAIN ? protocol::STAT_QVR_WEAPONFLAGS : protocol::STAT_QVR_WEAPONFLAGS2];
    return ssgStep(st, gun, flatprocreload::lockWeaponFlags(hand, flags), ssgBreaks());
}

float ssgStep(SsgDrawn& st, const qmodel_t* gun, int flags, bool breaks)
{
    const bool ssg = gun && modelmeta::is(gun, modelmeta::Id::VShot2);
    const float target = ssg && breaks && (flags & weaponFlagSsgOpen) ? CLAMP(0.f, vr_reload_ssg_open_angle.value, 80.f) : 0.f;
    const float dt = st.time >= 0.0 ? static_cast<float>(CLAMP(0.0, vr_gametime - st.time, 0.1)) : 0.f;
    st.time        = vr_gametime;
    if (gun != st.gun)
    {
        st.gun   = gun;
        st.angle = target; // (a gun come to the hand, or holstered: as it is)
    }
    else if (st.angle < target)
    {
        st.angle = za::min(target, st.angle + ssgOpenSpeed * dt);
    }
    else if (st.angle > target)
    {
        st.angle = za::max(target, st.angle - ssgCloseSpeed * dt);
    }
    return st.angle;
}

// A world point on the super shotgun `gun` (as drawn closed) turned with its barrels `deg` degrees down about the
// hinge if it is on them (in front of the hinge): through the gun's model space (its drawn transform, mirrored or not,
// inverted from four of its points).
[[nodiscard]] glm::vec3 ssgTurnWorld(const view::ViewEntity& gun, const glm::vec3& w, float deg)
{
    const glm::vec3 o = view::modelPoint(gun, glm::vec3{0.f});
    const glm::mat3 m{view::modelPoint(gun, {1.f, 0.f, 0.f}) - o,
                      view::modelPoint(gun, {0.f, 1.f, 0.f}) - o,
                      view::modelPoint(gun, {0.f, 0.f, 1.f}) - o};
    if (za::abs(glm::determinant(m)) < 1e-9f)
    {
        return w;
    }
    const glm::vec3 local = glm::inverse(m) * (w - o);
    return local.x > ssgHinge.x ? view::modelPoint(gun, ssgTurn(local, deg)) : w; // (behind the hinge: the frame's)
}

// The barrels' turn `deg` degrees down about the hinge as a turn in the world (the gun as drawn, mirrored or not): what
// turns a hand holding them (setupHand).
[[nodiscard]] glm::mat3 ssgWorldTurn(const view::ViewEntity& gun, float deg)
{
    const glm::vec3 o = view::modelPoint(gun, glm::vec3{0.f});
    const glm::mat3 m{view::modelPoint(gun, {1.f, 0.f, 0.f}) - o,
                      view::modelPoint(gun, {0.f, 1.f, 0.f}) - o,
                      view::modelPoint(gun, {0.f, 0.f, 1.f}) - o};
    if (za::abs(glm::determinant(m)) < 1e-9f)
    {
        return glm::mat3{1.f};
    }
    const glm::mat3 r{ssgTurn({1.f, 0.f, 0.f}, deg, false),
                      ssgTurn({0.f, 1.f, 0.f}, deg, false),
                      ssgTurn({0.f, 0.f, 1.f}, deg, false)};
    return m * r * glm::inverse(m);
}

namespace
{
// The body's mirror image while a menu page tweaks it (vr_bodyclone.cpp, addClones): each view entity worn or held
// drawn again reflected, by the one at its own index in Entities (one run of ViewEntity: find()).
constexpr int    viewEntityCount = static_cast<int>(sizeof(Entities) / sizeof(view::ViewEntity));
view::ViewEntity clones[viewEntityCount];
int lastAddedFrame[MAX_SPLITSEATS] = {-1, -1, -1, -1}; // seat-shared: by seat, the frame each seat's view entities went in
int lastSharedFxFrame = -1; // seat-shared: the frame the shared memories' effects were stepped (once, by the first seat drawn)
int ownAdded[MAX_SPLITSEATS] = {}; // seat-shared: by seat, its view entities added when last drawn (ownEntitiesAdded)

// Hidden for a clean shot (vr_shot_hide; Debug > Cheats and Recording): 1 the wrist gadget (setupGadget hides it whole,
// its screen and messages with it), 2 the hands and what they hold, 4 the body and the holsters. Drawn only: they
// work on as ever.
[[nodiscard]] bool hiddenForShot(const view::ViewEntity& ve)
{
    const int hide = static_cast<int>(vr_shot_hide.value);
    if (hide == 0)
    {
        return false;
    }
    const auto among = [&ve](const auto& list)
    {
        for (const view::ViewEntity& e : list)
        {
            if (&e == &ve)
            {
                return true;
            }
        }
        return false;
    };
    if ((hide & 8) && among(entities().hand))
    {
        return true; // (the hands alone: what they hold still drawn)
    }
    if ((hide & 2) &&
        (among(entities().weapon) || among(entities().weaponMorph) || among(entities().hand) ||
         among(entities().button) || among(entities().frontButton) || among(entities().muzzleFlash) ||
         &ve == &entities().lighter || &ve == &entities().flashlight || &ve == &entities().sawHandle ||
         among(entities().mag) || among(entities().magOut) || among(entities().well) || among(entities().pumpBody) ||
         among(entities().pump) || among(entities().ssgFrame) || among(entities().ssgBarrels)))
    {
        return true;
    }
    return (hide & 4) &&
           (&ve == &entities().body || &ve == &entities().shoulder || among(entities().plate) ||
            among(entities().fuelTank) || among(entities().pauldron) || among(entities().pauldronArm) ||
            among(entities().holster) || among(entities().holsterSlot) || among(entities().holsterButton) ||
            &ve == &entities().pouch || &ve == &entities().ammoPouch || among(entities().ammoPouchItem) ||
            among(entities().holsterMag) || among(entities().holsterWell) || among(entities().holsterSsgFrame) ||
            among(entities().holsterSsgBarrels) || among(entities().rvHolsterFrame) ||
            among(entities().rvHolsterCrane) || among(entities().rvHolsterCyl) ||
            (&ve >= &entities().rvHolsterShell[0][0] && &ve < &entities().rvHolsterShell[0][0] + HolsterCount * 6));
}

// Drawn in the body's mirror image (addClones): what is worn or held, not the guns lying about (their buttons,
// magazines and wells, the open super shotguns), the motion review's ghosts or the enemies' muzzle flashes.
[[nodiscard]] bool worn(const view::ViewEntity& ve)
{
    const auto among = [&ve](const auto& list)
    { return &ve >= &list[0] && &ve < &list[0] + sizeof(list) / sizeof(list[0]); };
    return !among(entities().worldButton) && !among(entities().worldFrontButton) && !among(entities().worldMag) &&
           !among(entities().worldWell) && !among(entities().worldSsgFrame) && !among(entities().worldSsgBarrels) &&
           !among(entities().rvWorldFrame) && !among(entities().rvWorldCrane) && !among(entities().rvWorldCyl) &&
           !(&ve >= &entities().rvWorldShell[0][0] && &ve < &entities().rvWorldShell[0][0] + maxWorldRevolvers * 6) &&
           !among(entities().ghost) && !among(entities().ghostHand) && !among(entities().enemyFlash) &&
           !among(entities().worldAttach); // (holsterattach: a lying gun's attachment is not his: not faded nor mirrored)
}

// The copy of `ve` in the body's mirror image (vr_bodyclone.cpp), `mirror` the world to it: its place reflected and its
// turn the reflected one (a reflection is a turn and a flip: the model flipped across its Y, as the off hand's, so
// mirrored the other way). The renderer's hooks give it its source's bones (VR_AliasBonePoses: the body's with its
// head) and scale (avatar::modelScale).
view::ViewEntity& addClone(const view::ViewEntity& ve, const glm::mat4& mirror)
{
    view::ViewEntity& c = clones[&ve - reinterpret_cast<const view::ViewEntity*>(&entities())];
    c                   = ve;
    const glm::mat3 h{mirror};
    const glm::vec3 o = glm::vec3{mirror * glm::vec4{ve.ent.origin[0], ve.ent.origin[1], ve.ent.origin[2], 1.f}};
    float           r[16];
    vec3_t          zero{0.f, 0.f, 0.f}, angles{ve.ent.angles[0], ve.ent.angles[1], ve.ent.angles[2]};
    R_EntityMatrix(r, zero, angles, ENTSCALE_DEFAULT);
    // R_EntityMatrix's columns: forward (cy cp, sy cp, sp), left (.., .., cp sr), up (.., .., cr cp).
    const glm::vec3 f = h * geom::vec(r);
    const glm::vec3 l = -(h * glm::vec3{r[4], r[5], r[6]});
    const glm::vec3 u = h * glm::vec3{r[8], r[9], r[10]};
    const glm::vec3 a{glm::degrees(za::asin(za::clamp(f.z, -1.f, 1.f))),
                      glm::degrees(za::atan2(f.y, f.x)),
                      glm::degrees(za::atan2(l.z, u.z))};
    for (int i = 0; i < 3; i++)
    {
        c.ent.origin[i] = o[i];
        c.ent.angles[i] = a[i];
    }
    c.mirrored   = !ve.mirrored;
    c.lightShift = h * ve.lightShift;
    return c;
}
} // namespace

[[nodiscard]] bool isHandModel(const qmodel_t* model)
{
    if (!model)
    {
        return false;
    }

    const auto& info = modelmeta::get(model);
    return info.is(modelmeta::Id::Hand) || info.is(modelmeta::Id::HandRig) || info.is(modelmeta::Id::HandRigF);
}
[[nodiscard]] qmodel_t* precachedModel(int index)
{
    return index > 0 && index < MAX_MODELS ? cl.model_precache[index] : nullptr;
}

} // namespace view_detail

qmodel_t* view::viewModel(const char* name)
{
    using Entry                = ViewModelEntry;
    Entry* const       entries = viewModels;
    const za::UIntPtrT slot    = (reinterpret_cast<za::UIntPtrT>(name) * 0x9E3779B97F4A7C15ull) >> 56;
    Entry*             pick    = &entries[slot];
    if (pick->name != name && (entries[slot ^ 1].name == name || (pick->name && !entries[slot ^ 1].name)))
    {
        pick = &entries[slot ^ 1]; // (found in the other way, or that way still free)
    }
    Entry& e = *pick;
    if (e.name == name)
    {
        qmodel_t* m = e.model;
        if (!m && e.generation == worldGeneration())
        {
            return nullptr;
        }
        if (m && !m->needload && (m->type != mod_alias || Cache_Check(&m->cache)) && !ZA_STRCMP(m->name, name))
        {
            return m;
        }
    }
    qmodel_t* m = Mod_ForName(name, false);
    e           = {name, m, worldGeneration()};
    return m;
}

qmodel_t* view::magazineModelOf(const qmodel_t* gun)
{
    const MagMount* mount = magMountFor(gun);
    return mount ? viewModel(mount->model) : nullptr;
}

namespace view_detail
{
// The body's model for a build (0 lean, 1 athletic, 2 brawny, 3 feminine: avatar::buildShape), with the bracers or bare
// forearms (vr_body_bracers 0: progs/vrbody*_bare, make_vrbody.py; fitted round the jointed hand).
[[nodiscard]] const char* bodyModelName(int build, bool bare)
{
    const avatar::BuildShape& b = avatar::buildShape(build);
    return bare ? b.bareModel : b.model;
}

[[nodiscard]] bool bareForearms()
{
    return !vr_body_bracers.value;
}

} // namespace view_detail

void view::prepareWorldWeapons()
{
    // As setupWorldWeapons' idleAttachments asks for them: each precached gun's button and screen anchors.
    for (int i = 1; i < MAX_MODELS && cl.model_precache[i]; i++)
    {
        const qmodel_t* model = cl.model_precache[i];
        if (model->type != mod_alias || !modelmeta::has(model, modelmeta::Trait::ViewWeapon))
        {
            continue;
        }
        const int slot = weapons::slotForModel(model);
        if (slot < 0)
        {
            continue;
        }
        anchor::prepare(model, weapons::anchor(slot, Key::WpnButtonAnchor));
        anchor::prepare(model, weapons::anchor(slot, Key::WpnTextAnchor));
        kickcancel::prepare(model); // (its firing frames' kick fitted now, not as it is first drawn)
        if (modelmeta::is(model, modelmeta::Id::VShot)) // (and its auto pump's pieces: setupPumps)
        {
            kickcancel::preparePart(viewModel(pumpBodyModelName), model);
            kickcancel::preparePart(viewModel(pumpModelName), model);
        }
    }
}

void view::prepareModels()
{
    // VR or not: the view's own entities are set up and drawn whenever the map is Quake VR's (hands::update, and
    // VR_SetupViewEntities), flat mode (vr_enabled 0) too; it skipped them, and its first frame loaded them (90 ms, their
    // md5 replacements too). As the view setup asks for them (setupBody and its pauldrons, setupHolsters, setupGadget, the hands, the buttons).
    za::Vector<const char*> names{handrig::modelName(), "progs/vrgadget.mdl", "progs/vrgadget_strap.mdl", "progs/wpnbutton.mdl"};
    if (qvr::body::mode() >= 1)
    {
        const int build = avatar::bodyBuild();
        if (bareForearms())
        {
            names.pushBack(bodyModelName(build, true));
        }
        names.pushBack(bodyModelName(build, false));
        names.pushBack("progs/vrbody.mdl");
        if (vr_body_pauldrons.value)
        {
            names.pushBack("progs/vrpauldron.mdl");
            names.pushBack("progs/vrpauldron_arm.mdl");
        }
    }
    if (vr_leg_holster_model_enabled.value)
    {
        names.pushBack("progs/legholster.mdl");
    }
    if (body::pouchEnabled())
    {
        names.pushBack("progs/vrpouch.mdl"); // (setupPouch)
    }
    // (Whatever the mode: the server's, STAT_QVR_RELOADMODE, comes after the precache.)
    names.pushBack("progs/vrpouch_ammo.mdl"); // (setupAmmoPouch)
    for (const MagMount& m : magMounts)
    {
        names.pushBack(m.model); // (setupMagazines)
        if (m.well)
        {
            names.pushBack(m.well);
        }
    }
    names.pushBack(pumpModelName); // (setupPumps)
    names.pushBack(pumpBodyModelName);
    // (setupSsgParts: else the super shotgun's first draw loads them, a 15 ms hitch with their normal maps.)
    names.pushBack(ssgFrameModel);
    names.pushBack(ssgBarrelsModel);
    names.pushBack(rvFrameModel); // (setupRevolverParts)
    names.pushBack(rvCraneModel);
    names.pushBack(rvCylModel);
    names.pushBack(rvShellModel);
    for (const char* name : names)
    {
        (void)Mod_ForName(name, false);
    }
    // The body's armour shells ("<body>#armor", agarmor::playerArmorModel): view::drawBody makes them as the body first
    // shows, armour or not, and that was the first frame's `view body` (40-70 ms). The body setupBody draws: the bare
    // forearms' with the jointed hands, as vr_body_bracers 0 asks.
    if (qvr::body::mode() >= 1 && vr_player_plates.value != 0.f)
    {
        const int build = avatar::bodyBuild();
        qmodel_t* body  = bareForearms() ? viewModel(bodyModelName(build, true)) : nullptr;
        body            = avatar::usable(body) ? body : viewModel(bodyModelName(build, false));
        body            = avatar::usable(body) ? body : viewModel("progs/vrbody.mdl");
        if (avatar::usable(body))
        {
            (void)agarmor::playerArmorModel(body);
        }
    }
}

bool view::carriedWeaponPose(int hand, glm::vec3& pos, glm::vec3& rot, bool& mirrored, glm::vec3& tip)
{
    if (hand < 0 || hand > 1 || !weaponCarried()[hand] || !carriedTipValid()[hand])
    {
        return false;
    }
    pos      = drawnAs()[hand].pos;
    rot      = carriedAngles()[hand];
    mirrored = drawnAs()[hand].mirrored;
    tip      = carriedTip()[hand];
    return true;
}

bool view::carriedWeaponInHand(int hand, glm::vec3& handle, glm::vec3& tip)
{
    if (hand < 0 || hand > 1 || !weaponCarried()[hand] || !carriedTipValid()[hand])
    {
        return false;
    }
    handle = carriedInHand()[hand][0];
    tip    = carriedInHand()[hand][1];
    return true;
}

int view::reverseGripChoice(const entity_t& e, int hand, float& cosine)
{
    cosine = 1.f;
    if (hand < 0 || hand > 1)
    {
        return -1;
    }
    // (The hand's own turn, not its drawn one: an empty hand on the other hand's carried weapon is drawn on it.)
    return reverseGripChoiceAt(e, hand, hands::current().rot[hand], vr_revgrip.value != 0.f && !flatplay::active(), cosine);
}

int view::reverseGripChoiceAt(const entity_t& e, int hand, const glm::vec3& handRot, bool mayReverse, float& cosine)
{
    cosine         = 1.f;
    const int slot = e.model && e.model->type == mod_alias ? weapons::slotForModel(e.model) : -1;
    // (reverseGripAllowed's, with his vr_revgrip as `mayReverse`)
    if (hand < 0 || hand > 1 || !mayReverse || slot < 0 || slot == weapons::fistSlot() ||
        weapons::value(slot, Key::RevGrip) < 0.5f)
    {
        return -1;
    }
    // Its blade's way (the handle at its origin, to its tip) and where the normal grip at the hand's turn now would put it.
    const glm::vec3 origin{e.origin[0], e.origin[1], e.origin[2]};
    const glm::vec3 tip = view::anchorPosition(e,
                                               false,
                                               1.f,
                                               weapons::anchor(slot, Key::MuzzleAnchor),
                                               weapons::vec(slot, Key::MuzzleOffsetX, Key::MuzzleOffsetY, Key::MuzzleOffsetZ));
    const glm::mat3 lying   = anglesBasis(glm::vec3{-e.angles[0], e.angles[1], e.angles[2]});
    const glm::mat3 upright = anglesBasis(weaponTurn(handRot, slot, hand == HAND_OFF));
    const glm::vec3 blade   = tip - origin;
    const glm::vec3 thumb   = upright * (glm::transpose(lying) * blade);
    const float     len     = glm::length(blade) * glm::length(thumb);
    cosine                  = len > 1e-4f ? glm::dot(blade, thumb) / len : 1.f;
    return cosine < 0.f ? 1 : 0;
}

bool view::heldGripFlippable(int hand)
{
    return hand >= 0 && hand <= 1 && reverseGripAllowed(weapons::heldSlot(hand));
}

bool view::gripFlipBlocked(int hand)
{
    return vr_revgrip_2h_gate.value != 0.f && heldGripFlippable(hand) && twohand::heldOffHandle(hand);
}

bool view::heldMayReverse(int hand)
{
    return !flatplay::active() && heldGripFlippable(hand);
}

bool view::heldWeaponAxes(int hand, glm::vec3& forward, glm::vec3& up, float& flip)
{
    if (hand < 0 || hand > 1 || !drawnWeapons()[hand].model)
    {
        return false;
    }
    const glm::mat4& m = drawnWeapons()[hand].inHand;
    forward            = glm::normalize(glm::vec3{m[0]});
    up                 = glm::normalize(glm::vec3{m[2]});
    flip               = gripFlip(hand);
    return true;
}

glm::mat3 view::heldReverseTurn(int slot, int hand)
{
    return hand >= 0 && hand <= 1 ? reverseTurn(slot, hand == HAND_OFF, drawnFlip(hand)) : glm::mat3{1.f};
}

glm::vec3 view::heldShotAngles(const glm::vec3& rot, int hand)
{
    const int       slot = weapons::heldSlot(hand);
    const glm::vec3 shot = weapons::shotAngles(rot, slot, hand == HAND_OFF);
    // (Flatscreen play: the flipped pole weapon drawn turned about the fist into view (vr_flatplay.cpp
    // revGripDrawnTurn), its beam still to the crosshair, from its head as drawn: flipgrip, 2026-11-24.)
    if (!twohand::poleWeapon(slot) || flatplay::active())
    {
        return shot;
    }
    const glm::mat3 g = heldReverseTurn(slot, hand);
    if (g == glm::mat3{1.f})
    {
        return shot;
    }
    const glm::mat3 b = hands::basisOf(rot);
    const glm::mat3 t = b * g * glm::transpose(b) * hands::basisOf(shot);
    return hands::anglesFromVectors(glm::normalize(t[0]), glm::normalize(t[2]));
}

glm::mat3 view::twoHandTurn(int slot, int hand)
{
    const glm::mat3 g = heldReverseTurn(slot, hand);
    if (hand < 0 || hand > 1 || !flipMirrored(slot, drawnFlip(hand)) || !flipHolds()[hand].valid)
    {
        return g;
    }
    // The upright hold's line from the hand to its grip (`up`), half turned with the weapon, onto the line to where the grip is now.
    const FlipHold& f = flipHolds()[hand];
    if (glm::length(f.up) < 0.5f || glm::length(f.now) < 0.5f)
    {
        return g; // (the grip at the hand itself: no line)
    }
    const glm::vec3 from = glm::normalize(g * f.up), to = glm::normalize(f.now);
    const float     c = glm::dot(from, to);
    if (c < -0.999f)
    {
        return g;
    }
    const glm::vec3 axis = glm::cross(from, to);
    return glm::mat3_cast(glm::normalize(glm::quat{1.f + c, axis.x, axis.y, axis.z})) * g;
}

int view::carriedGripChoice(int hand, float& cosine)
{
    cosine          = 1.f;
    const int other = 1 - hand;
    if (hand < 0 || hand > 1 || !weaponCarried()[other] || !entities().weapon[other].visible)
    {
        return -1;
    }
    return reverseGripChoice(entities().weapon[other].ent, hand, cosine);
}

bool view::looseReversedHandPoint(const entity_t& e, glm::vec3& point)
{
    const int slot = e.model && e.model->type == mod_alias ? weapons::slotForModel(e.model) : -1;
    return slot >= 0 &&
           reversedHandPoint(e.model,
                             slot,
                             false,
                             glm::vec3{e.origin[0], e.origin[1], e.origin[2]},
                             glm::vec3{-e.angles[0], e.angles[1], e.angles[2]},
                             point);
}

bool view::carriedReversedHandPoint(int hand, glm::vec3& point)
{
    if (hand < 0 || hand > 1 || !weaponCarried()[hand] || !entities().weapon[hand].visible ||
        !entities().weapon[hand].ent.model)
    {
        return false;
    }
    const entity_t& e        = entities().weapon[hand].ent;
    const int       slot     = weapons::slotForModel(e.model);
    const bool      mirrored = drawnAs()[hand].mirrored;
    return slot >= 0 &&
           reversedHandPoint(e.model,
                             slot,
                             mirrored,
                             glm::vec3{e.origin[0], e.origin[1], e.origin[2]},
                             handTurnOfWeapon(glm::vec3{-e.angles[0], e.angles[1], e.angles[2]}, slot, mirrored),
                             point);
}

float view::leavingFlip(int hand)
{
    return drawnFlip(hand);
}

bool view::leavingAngles(int hand, glm::vec3& rot)
{
    if (hand < 0 || hand > 1 || weaponCarried()[hand] || !entities().weapon[hand].visible ||
        !entities().weapon[hand].ent.model || drawnFlip(hand) <= 0.f)
    {
        return false;
    }
    const entity_t& e = entities().weapon[hand].ent;
    rot               = glm::vec3{-e.angles[0], e.angles[1], e.angles[2]};
    return true;
}

glm::vec3 view::leavingTurn(int slot, bool mirrored, float flip, const glm::vec3& handRot, glm::vec3& shift)
{
    flip  = slot >= 0 ? flip : 0.f;
    shift = glm::vec3{0.f};
    if (flip <= 0.f)
    {
        return handRot;
    }
    shift = reverseShift(slot, mirrored, flip, handRot);
    return weaponTurn(handRot, slot, mirrored, flip);
}

bool view::heldWeaponLine(int hand, glm::vec3& handle, glm::vec3& tip)
{
    if (hand < 0 || hand > 1)
    {
        return false;
    }
    const view::ViewEntity& w    = entities().weapon[hand];
    const int               slot = weapons::slotForModel(w.ent.model);
    if (!w.visible || !w.ent.model || w.ent.model->type != mod_alias || slot < 0 || slot == weapons::fistSlot())
    {
        return false;
    }
    handle = drawnAs()[hand].pos;
    tip    = view::anchorPosition(w,
                                  weapons::anchor(slot, Key::MuzzleAnchor),
                                  weapons::vec(slot, Key::MuzzleOffsetX, Key::MuzzleOffsetY, Key::MuzzleOffsetZ));
    return true;
}

bool view::heldWeaponPoint(int hand, float fraction, float cm, glm::vec3& out)
{
    const view::ViewEntity& w    = entities().weapon[hand];
    const int               slot = weapons::slotForModel(w.ent.model);
    if (hand < 0 || hand > 1 || !w.ent.model || w.ent.model->type != mod_alias || slot < 0 || slot == weapons::fistSlot())
    {
        return false;
    }
    const glm::vec3 handle = drawnAs()[hand].pos;
    const glm::vec3 tip = view::anchorPosition(w,
                                               weapons::anchor(slot, Key::MuzzleAnchor),
                                               weapons::vec(slot, Key::MuzzleOffsetX, Key::MuzzleOffsetY, Key::MuzzleOffsetZ));
    const glm::vec3 at   = glm::mix(handle, tip, fraction);
    const glm::vec3 axis = glm::normalize(tip - handle + glm::vec3{0.f, 0.f, 1e-6f});
    // Its drawn triangles' corners within a unit and a half of that point along it: their middle (where a hand holding
    // it there is: inside it, as a handle is in the hand).
    const grasp::Shape* shape = grasp::shapeOf(w.ent, -1);
    if (!shape)
    {
        return false;
    }
    const glm::mat4 m = grasp::shapeToWorld(w.ent, w.mirrored);
    glm::vec3       mid{0.f};
    int             n = 0;
    for (const grasp::Triangle& t : shape->tris)
    {
        for (const glm::vec3& p : t.p)
        {
            const glm::vec3 v{m * glm::vec4{p, 1.f}};
            if (za::fabs(glm::dot(v - at, axis)) <= 1.5f)
            {
                mid += v;
                n++;
            }
        }
    }
    out = n ? mid / static_cast<float>(n) : at;
    out.z += cm * 0.01f * units::metresToUnits();
    return true;
}

bool view::heldWeaponButtRegion(int hand, float depth, za::Vector<glm::vec3>& out)
{
    out.clear();
    if (hand < 0 || hand > 1)
    {
        return false;
    }
    const view::ViewEntity& w    = entities().weapon[hand];
    const int               slot = weapons::slotForModel(w.ent.model);
    if (!w.ent.model || w.ent.model->type != mod_alias || slot < 0 || slot == weapons::fistSlot())
    {
        return false;
    }
    const glm::vec3 handle = drawnAs()[hand].pos;
    const glm::vec3 tip = view::anchorPosition(w,
                                               weapons::anchor(slot, Key::MuzzleAnchor),
                                               weapons::vec(slot, Key::MuzzleOffsetX, Key::MuzzleOffsetY, Key::MuzzleOffsetZ));
    const glm::vec3     axis  = glm::normalize(tip - handle + glm::vec3{0.f, 0.f, 1e-6f});
    const grasp::Shape* shape = grasp::shapeOf(w.ent, -1);
    if (!shape)
    {
        return false;
    }
    // Its rearmost drawn point along the line, then those within `depth` of it.
    const glm::mat4 m    = grasp::shapeToWorld(w.ent, w.mirrored);
    float           rear = 1e30f;
    for (const grasp::Triangle& t : shape->tris)
    {
        for (const glm::vec3& p : t.p)
        {
            rear = za::min(rear, glm::dot(glm::vec3{m * glm::vec4{p, 1.f}} - handle, axis));
        }
    }
    for (const grasp::Triangle& t : shape->tris)
    {
        for (const glm::vec3& p : t.p)
        {
            const glm::vec3 v{m * glm::vec4{p, 1.f}};
            if (glm::dot(v - handle, axis) <= rear + depth)
            {
                out.pushBack(v);
            }
        }
    }
    return !out.empty();
}

bool view::heldPropSurface(int hand, za::Vector<glm::vec3>& out)
{
    out.clear();
    const int num = hand == 0 || hand == 1 ? held::heldEntity(hand) : 0;
    if (num <= 0 || num >= cl_max_edicts)
    {
        return false;
    }
    const entity_t&     e     = cl_entities[num];
    const grasp::Shape* shape = grasp::shapeOf(e, -1);
    if (!shape)
    {
        return false;
    }
    const glm::mat4 m = grasp::shapeToWorld(e, false);
    for (const grasp::Triangle& t : shape->tris)
    {
        for (const glm::vec3& p : t.p)
        {
            out.pushBack(glm::vec3{m * glm::vec4{p, 1.f}});
        }
    }
    return !out.empty();
}

bool view::heldWeaponButt(int hand, glm::vec3& out)
{
    // The middle of its points within a unit of its rearmost end.
    za::Vector<glm::vec3>& region = scratch.buttMiddle;
    if (!heldWeaponButtRegion(hand, 1.f, region))
    {
        return false;
    }
    glm::vec3 mid{0.f};
    for (const glm::vec3& v : region)
    {
        mid += v;
    }
    out = mid / static_cast<float>(region.size());
    return true;
}

bool view::groundHotspotPoint(int entity, int index, glm::vec3& out)
{
    if (entity <= 0 || entity >= cl_max_edicts || index < 0 || index >= weapons::maxHotspots)
    {
        return false;
    }
    const entity_t& e    = cl_entities[entity];
    const int       slot = e.model && e.model->type == mod_alias ? weapons::slotForModel(e.model) : -1;
    glm::vec3       a, b;
    if (slot < 0 || !groundHotspotZone(e, slot, weapons::hotspot(slot, index), a, b))
    {
        return false;
    }
    out = (a + b) * 0.5f;
    return true;
}

namespace
{
// A Two-Handed Hand Anchor this far ahead of the handle (along the weapon's forward, units) is a
// handle of its own (the Widowmaker's front handle: 11.7); the pistols' anchors sit at their grips (-2.4..0).
constexpr float cupHandleAhead = 8.f;
} // namespace

bool view::secondGrip(qmodel_t* model, glm::vec3& second, int& type)
{
    return secondGripAt(model, 1, second, type, nullptr);
}

bool view::secondGripAt(qmodel_t* model, int nth, glm::vec3& second, int& type, int* hotspot)
{
    second = glm::vec3{0.f};
    type   = 0;
    if (nth <= 0)
    {
        return false;
    }
    const int slot = model && model->type == mod_alias ? weapons::slotForModel(model) : -1;
    if (slot < 0 || slot == weapons::fistSlot())
    {
        return false;
    }
    entity_t e{};
    e.model  = model;
    e.scale  = ENTSCALE_DEFAULT;
    int seen = 0; // (the two-handed hotspots before this one: the first is Auto's)
    for (int i = 0; i < weapons::maxHotspots && type == 0; i++)
    {
        const weapons::Hotspot h = weapons::hotspot(slot, i);
        glm::vec3              a, b, at{0.f};
        int                    t = 0;
        if (h.type == weapons::HotspotType::Grip && groundHotspotZone(e, slot, h, a, b))
        {
            at = (a + b) * 0.5f;
            t  = 1;
        }
        else if (h.type == weapons::HotspotType::Cup)
        {
            t                  = 2;
            const char* anchor = weapons::anchor(slot, Key::TwoHHandAnchor);
            if (anchor && anchor[0])
            {
                const glm::vec3 front = anchorPosition(e, false, 1.f, anchor, glm::vec3{0.f});
                if (front.x >= cupHandleAhead)
                {
                    at = front; // (a front handle: the off hand there, not cupping the hand on the rear one)
                    t  = 1;
                }
            }
        }
        if (t != 0 && ++seen == nth)
        {
            second = at;
            type   = t;
            if (hotspot)
            {
                *hotspot = i;
            }
        }
    }
    return type != 0;
}

int view::secondGripCount(qmodel_t* model)
{
    const int slot = model && model->type == mod_alias ? weapons::slotForModel(model) : -1;
    if (slot < 0 || slot == weapons::fistSlot())
    {
        return 0;
    }
    entity_t e{};
    e.model = model;
    e.scale = ENTSCALE_DEFAULT;
    int n   = 0;
    for (int i = 0; i < weapons::maxHotspots; i++)
    {
        const weapons::Hotspot h = weapons::hotspot(slot, i);
        glm::vec3              a, b;
        if (h.type == weapons::HotspotType::Cup ||
            (h.type == weapons::HotspotType::Grip && groundHotspotZone(e, slot, h, a, b)))
        {
            n++;
        }
    }
    return n;
}

bool view::weaponLocalGeometry(qmodel_t* model, glm::vec3& muzzle, glm::vec3& butt, glm::vec3& second, int& secondType)
{
    const int slot = model && model->type == mod_alias ? weapons::slotForModel(model) : -1;
    if (slot < 0 || slot == weapons::fistSlot())
    {
        return false;
    }
    // Drawn as a weapon lying (or held by a monster) is, at the origin unturned: its own frame (x forward, y left, z up).
    entity_t e{};
    e.model = model;
    e.scale = ENTSCALE_DEFAULT;
    muzzle  = anchorPosition(e,
                             false,
                             1.f,
                             weapons::anchor(slot, Key::MuzzleAnchor),
                             weapons::vec(slot, Key::MuzzleOffsetX, Key::MuzzleOffsetY, Key::MuzzleOffsetZ));
    // Its butt: the middle of its points within a unit of its rearmost along the line from its handle to the muzzle.
    butt                 = glm::vec3{0.f};
    const glm::vec3 axis = glm::normalize(muzzle + glm::vec3{0.f, 0.f, 1e-6f});
    if (const grasp::Shape* shape = grasp::shapeOf(e, -1))
    {
        const glm::mat4 m    = grasp::shapeToWorld(e, false);
        float           rear = 1e30f;
        for (const grasp::Triangle& t : shape->tris)
        {
            for (const glm::vec3& p : t.p)
            {
                rear = za::min(rear, glm::dot(glm::vec3{m * glm::vec4{p, 1.f}}, axis));
            }
        }
        glm::vec3 sum{0.f};
        int       n = 0;
        for (const grasp::Triangle& t : shape->tris)
        {
            for (const glm::vec3& p : t.p)
            {
                const glm::vec3 v{m * glm::vec4{p, 1.f}};
                if (glm::dot(v, axis) <= rear + 1.f)
                {
                    sum += v;
                    n++;
                }
            }
        }
        butt = n > 0 ? sum / static_cast<float>(n) : glm::vec3{0.f};
    }
    (void)secondGrip(model, second, secondType); // (1 a point; 2 a Cup's under the handle; 0 none)
    return true;
}

namespace view_detail
{
namespace
{
// The posing hand (`hand`, its controller at `pos`, `rot`: the hands' pose, less the held weapon's Hand and Weapon
// Together offset, plus the posed one's for the weapon hand) holding the floating weapon, and the settings that put the
// weapon there from it (the candidate): the weapon's place relative to the hand as tracked (a hotspot's point and turn:
// the hand as tracked there). It is drawn where it will be held: there, moved by its tuning offset (the weapon's Hand
// Only; a hotspot's Held Hand) if it has one; unsolved (its fingers the controller's), or, for a moment after a set,
// wrapping the weapon as the settings will.
void setupPosingHand(int hand, const glm::vec3& pos, const glm::vec3& rot)
{
    const posing::Session& ps            = posing::session();
    posing::Candidate&     c             = posing::candidate();
    c.valid                              = false;
    const int               wh           = ps.weaponHand;
    const bool              weaponTarget = ps.target == posing::Target::Weapon;
    const bool              mirrored = hand == HAND_OFF, wMirrored = wh == HAND_OFF;
    const int               slot   = ps.slot;
    const bool              reset  = posing::resetOffsets();
    const view::ViewEntity& weapon = entities().weapon[wh];
    const glm::mat3         F = anglesBasis(weaponAngleOffsets(weapons::fistSlot(), mirrored)); // the hand's own turn
    const glm::vec3         handRot = basisAngles(anglesBasis(rot) * F); // as an empty hand is drawn
    const glm::mat3         H       = anglesBasis(handRot);
    const glm::mat3 W       = anglesBasis(glm::vec3{-weapon.ent.angles[0], weapon.ent.angles[1], weapon.ent.angles[2]});
    const glm::mat4 hsFrame = hotspotFrame(weapon.ent, wMirrored);

    // The hand as the settings put it (`baseRot`: the same turn as `handRot`, worked out as setupHand does), and as it
    // is drawn, moved by its offset.
    glm::vec3  baseRot = handRot;
    glm::vec3  drawPos = pos, drawRot = handRot;
    bool       offset = false;
    Held       held{&weapon.ent, wMirrored, 0, true};
    const auto normalized = [](glm::vec3 a)
    {
        for (int k = 0; k < 3; k++)
        {
            a[k] = za::remainder(a[k], 360.f);
        }
        return a;
    };
    if (weaponTarget)
    {
        // Held, the hand's turn is the weapon's times w0^T times F (attachedTurn: w0 the weapon's turn at the hand's
        // angles 0, from its angle offsets): H = W w0^T F, so w0 = F H^T W.
        const glm::vec3 wt0 = basisAngles(F * glm::transpose(H) * W);
        // weaponTurn(0) is (-o.x, o.y, o.z), o the angle offsets (weapons::gunModelPitchBase added to the pitch; yaw
        // and roll the other way for the off hand).
        glm::vec3 o{-wt0.x, wt0.y, wt0.z};
        if (mirrored)
        {
            o.y = -o.y;
            o.z = -o.z;
        }
        o.x -= weapons::gunModelPitchBase;
        c.angles = normalized(o);
        // The frame the hand is carried in with those (Hand Only's), and the hand in it.
        glm::vec3 oo = c.angles;
        oo.x += weapons::gunModelPitchBase;
        if (mirrored)
        {
            oo.y = -oo.y;
            oo.z = -oo.z;
        }
        const glm::mat3 frame = W * glm::transpose(anglesBasis({-oo.x, oo.y, oo.z}));
        baseRot               = basisAngles(frame * F);
        // The offset: the model's origin from the hand's point, in the weapon's (mirrored) frame, before its scale.
        const weapons::ModelTransform t = weapons::modelTransform(weapon.ent.model);
        glm::vec3 local = glm::transpose(entityTurn(weapon.ent)) * (glm::vec3{hsFrame[3]} - pos) / (t.active ? t.k : 1.f);
        if (wMirrored)
        {
            local.y = -local.y;
        }
        c.offset = local - glm::vec3{0.f, 0.f, vr_gunmodely.value};
        // Hand Only.
        const glm::vec3 p = reset ? glm::vec3{0.f} : weapons::vec(slot, Key::HandOnlyX, Key::HandOnlyY, Key::HandOnlyZ);
        const glm::vec3 a = reset ? glm::vec3{0.f}
                                  : weapons::vec(slot, Key::HandOnlyPitch, Key::HandOnlyYaw, Key::HandOnlyRoll);
        offset            = p != glm::vec3{0.f} || a != glm::vec3{0.f};
        drawRot           = baseRot;
        moveDrawnHand(hand, mirrored, basisAngles(frame), p, a, mirrored, drawPos, drawRot);

        held.trigger = true;
        weaponFingers(held, slot);
    }
    else
    {
        weapons::Hotspot h = weapons::hotspot(slot, ps.hotspot);
        h.type             = ps.type;
        const bool cup     = h.type == weapons::HotspotType::Cup;
        if (h.type == weapons::HotspotType::Blade)
        {
            // The share of the way from the hand to the tip where the hand's point is.
            const glm::vec3 hilt{weapon.ent.origin[0], weapon.ent.origin[1], weapon.ent.origin[2]};
            const glm::vec3 tip     = hands::current().muzzleValid[wh] ? hands::current().muzzle[wh] : hilt;
            const glm::vec3 along   = tip - hilt;
            const float     length2 = glm::dot(along, along);
            // (Y, where its grip ends, kept.)
            h.pos = {length2 > 0.f ? CLAMP(0.f, glm::dot(pos - hilt, along) / length2, 1.f) : 0.f, h.pos.y, 0.f};
        }
        else
        {
            // Held, the hand's turn is W w0^T times the hotspot's angles (helpingTurn): undone, they are the weapon's
            // fixed-hand angles (a grip) plus the hotspot's, mirrored for the main hand, plus the hand's own (a cup).
            const glm::mat3 w0    = anglesBasis(weaponTurn(glm::vec3{0.f}, slot, wMirrored));
            const glm::mat3 frame = W * glm::transpose(w0);
            glm::vec3       a     = basisAngles(w0 * glm::transpose(W) * H);
            if (cup)
            {
                a -= weaponAngleOffsets(weapons::fistSlot(), mirrored);
            }
            a = normalized(a);
            if (!mirrored)
            {
                a.y = -a.y;
                a.z = -a.z;
            }
            if (!cup)
            {
                a -= weapons::vec(slot, Key::TwoHFixedHandPitch, Key::TwoHFixedHandYaw, Key::TwoHFixedHandRoll);
            }
            h.angles = normalized(a);
            baseRot  = helpingTurn(hands::current().rot[wh], wh, hand, slot, cup, h.angles);
            // A grip is the hand's point; a cup, its palm's middle.
            const glm::vec3 point = cup ? palmAt(hand, pos, baseRot, mirrored) : pos;
            h.pos                 = glm::vec3{glm::inverse(hsFrame) * glm::vec4{point, 1.f}};
            // Held Hand.
            if (reset)
            {
                h.visualPos = h.visualAngles = glm::vec3{0.f};
            }
            offset  = h.visualPos != glm::vec3{0.f} || h.visualAngles != glm::vec3{0.f};
            drawRot = baseRot;
            moveDrawnHand(hand, mirrored, basisAngles(frame), h.visualPos, h.visualAngles, wMirrored, drawPos, drawRot);
        }
        held.cup      = cup;
        held.thumbTop = h.style == weapons::HotspotStyle::ThumbTop;
        held.overlap  = CLAMP(0.f, h.overlap, 1.f) * weapons::maxOverlapCm;
        setManualFingers(held, h.manual, h.curl, h.thumbAcross);
        c.spot = h;
    }

    // Posing, the hand passes through the weapon: drawn at its controller (moved by its tuning offset), unsolved, its
    // fingers the controller's curls (drawHand with nothing held), so that it can be put where it should hold it. For a
    // moment after a set (posing::showSolved) it wraps the weapon as play will: the grasp solved at the hand's place on
    // the weapon as the candidate settings put it (as the weapon, held, is: Held::canonical; the palm fitted without
    // the offset), worked out round the hand (small numbers, as the canonical places are).
    const bool solved = posing::showSolved();
    const bool blade  = !weaponTarget && ps.type == weapons::HotspotType::Blade;
    if (solved && !blade && handrig::usable(viewModel(handrig::modelName())))
    {
        const auto inRig = [&](const glm::vec3& at, const glm::vec3& turn)
        {
            entity_t e = weapon.ent;
            for (int i = 0; i < 3; i++)
            {
                e.origin[i] -= pos[i];
            }
            return glm::inverse(rigPlacement(hand, at - pos, turn, mirrored, nullptr)) * grasp::shapeToWorld(e, wMirrored);
        };
        held.canonical      = true;
        held.canonicalInRig = inRig(drawPos, drawRot);
        held.offset         = offset;
        if (offset)
        {
            held.fitInRig = inRig(pos, baseRot);
        }
    }
    drawHand(hand, drawPos, drawRot, mirrored, false, solved ? held : Held{}, glm::mat4{1.f});

    const RigHand&  rh       = rigHands()[hand];
    const glm::mat4 toWeapon = glm::inverse(hsFrame);
    const glm::mat4 rig      = rigPlacement(hand, drawPos, drawRot, mirrored, nullptr);
    c.rigInWeapon            = toWeapon * rig;
    c.rigWorld               = rig;
    c.palmInWeapon = glm::vec3{toWeapon * (rh.drawn ? rh.rigToWorld * glm::vec4{drawnInRig(rh, grasp::palmCentre()), 1.f}
                                                    : rig * glm::vec4{grasp::palmCentre(), 1.f})};
    c.palmFitted = solved && rh.drawn;
    c.valid      = true;
    if (solved)
    {
        posing::solvedPalm(c); // the palm the set pose gives (vr_pose_check)
    }
}

// What the posing shows on the floating weapon: its hotspots; posing one, where it would go (white); posing the weapon,
// its muzzle, its barrel (green) and where the posing hand's shots would go from it (red): turn the hand until they
// run together.
void posingMarks(const hands::State& s, const glm::vec3& aimRot)
{
    const posing::Session&   ps     = posing::session();
    const posing::Candidate& c      = posing::candidate();
    const int                wh     = ps.weaponHand;
    const view::ViewEntity&  weapon = entities().weapon[wh];
    drawHotspots(wh, -1);
    const glm::mat4 hsFrame = hotspotFrame(weapon.ent, wh == HAND_OFF);
    const glm::vec4 white{1.f, 1.f, 1.f, 1.f};
    if (ps.target == posing::Target::Hotspot)
    {
        if (!c.valid)
        {
            return;
        }
        if (c.spot.type == weapons::HotspotType::Blade)
        {
            const glm::vec3 hilt{weapon.ent.origin[0], weapon.ent.origin[1], weapon.ent.origin[2]};
            if (s.muzzleValid[wh])
            {
                const glm::vec3 at = glm::mix(hilt, s.muzzle[wh], c.spot.pos.x);
                lines::line(hilt, s.muzzle[wh], 0.15f, glm::vec4{1.f, 0.6f, 0.1f, 0.5f}, glm::vec4{1.f, 0.6f, 0.1f, 0.5f});
                lines::point(at, 1.6f, white);
            }
            return;
        }
        const glm::vec3 at{hsFrame * glm::vec4{c.spot.pos, 1.f}};
        lines::point(at, 1.6f, white);
        lines::point(at, 3.f, glm::vec4{1.f, 1.f, 1.f, 0.2f});
        return;
    }
    if (!s.muzzleValid[wh])
    {
        return;
    }
    const float     length = 2.f * units::metresToUnits();
    const glm::vec3 m      = s.muzzle[wh];
    lines::point(m, 1.f, glm::vec4{1.f, 0.9f, 0.3f, 1.f});
    const glm::vec4 green{0.3f, 1.f, 0.35f, 0.8f}, red{1.f, 0.25f, 0.2f, 0.8f};
    lines::line(m, m + glm::normalize(glm::vec3{hsFrame[0]}) * length, 0.1f, green, glm::vec4{glm::vec3{green}, 0.f});
    const glm::vec3 shot = hands::forward(weapons::shotAngles(aimRot, ps.slot, wh == HAND_OFF)); // Shot Pitch and Yaw
    lines::line(m, m + shot * length, 0.12f, red, glm::vec4{glm::vec3{red}, 0.f});
}

// Posing the weapon in a holster (posing::HolsterSession): both hands drawn empty at their controllers; the hand whose
// grip took the weapon carries it (its place in that hand taken on the first frame after the grip). The floating
// holster and the weapon in it are drawn by setupHolsters (floatingHolster), which places them on their first frame.
void setupHolsterPosing(hands::State& s)
{
    posing::HolsterSession& h = posing::session().holster;
    setupWeapon(s, HAND_MAIN, viewModel("progs/hand.mdl"), 0);
    setupWeapon(s, HAND_OFF, viewModel("progs/hand.mdl"), 0);
    s.grip2HValid[HAND_OFF] = s.grip2HValid[HAND_MAIN] = false;
    setupHand(s, HAND_MAIN);
    setupHand(s, HAND_OFF);
    if (h.grabHand < 0 || !h.placed)
    {
        return;
    }
    const glm::vec3 p = s.pos[h.grabHand];
    const glm::mat3 r = anglesBasis(s.rot[h.grabHand]);
    if (!h.grabTaken)
    {
        h.grabPos   = glm::transpose(r) * (h.weaponPos - p);
        h.grabTurn  = glm::transpose(r) * h.weaponTurn;
        h.grabTaken = true;
        return;
    }
    const glm::vec3 pos  = p + r * h.grabPos;
    const glm::mat3 turn = r * h.grabTurn;
    h.moved              = h.moved || pos != h.weaponPos || turn != h.weaponTurn;
    h.weaponPos          = pos;
    h.weaponTurn         = turn;
}

// Posing: the floating weapon (in the weapon hand's view entity), the hands (the posing one at its controller; the
// other confirming, or, posing a hotspot, drawn holding the weapon), and the marks. `s` is changed for the view only
// (VR_SetupViewEntities puts it back).
[[gnu::noinline]] void setupPosing(hands::State& s)
{
    posing::Session& ps = posing::session();
    if (ps.target == posing::Target::Holster)
    {
        setupHolsterPosing(s);
        return;
    }
    const int  wh = ps.weaponHand, oh = 1 - wh;
    const bool weaponTarget = ps.target == posing::Target::Weapon;
    const int  poser        = weaponTarget ? wh : oh;

    // The posing hand as an empty hand is (the held weapon's Hand and Weapon Together offset taken off), the weapon
    // hand with the posed weapon's (hand and weapon move together by it: the pose between them doesn't change).
    glm::vec3 pos = s.pos[poser], rot = s.rot[poser];
    hands::undoWholeOffset(s, poser, pos, rot);
    if (weaponTarget && !posing::resetOffsets())
    {
        glm::mat3 turn;
        (void)hands::wholeOffset(ps.slot, poser, pos, rot, turn);
    }

    if (!ps.placed)
    {
        placeFloating(s, ps);
    }
    holdFloating(s, ps);
    setupWeapon(s, wh, ps.model, 0, true);
    if (weaponTarget)
    {
        setupWeapon(s,
                    oh,
                    precachedModel(cl.stats[oh == HAND_MAIN ? int{STAT_WEAPON} : int{STAT_QVR_WEAPONMODEL2}]),
                    cl.stats[oh == HAND_MAIN ? int{STAT_WEAPONFRAME} : int{STAT_QVR_WEAPONFRAME2}]);
    }
    else
    {
        setupWeapon(s, oh, viewModel("progs/hand.mdl"), 0); // the posing hand holds nothing of its own
    }
    // No two-handed grip on either (the posing hand isn't taking one).
    s.grip2HValid[HAND_OFF] = s.grip2HValid[HAND_MAIN] = false;

    if (weaponTarget)
    {
        s.pos[wh] = pos; // what follows the hands (the arm, the gadget) follows the posing hand
        s.rot[wh] = s.visualRot[wh] = rot;
        setupPosingHand(wh, pos, rot);
        setupHand(s, oh);
    }
    else
    {
        setupHand(s, wh); // first: a cup wraps it too
        s.pos[oh] = pos;
        s.rot[oh] = s.visualRot[oh] = rot;
        setupPosingHand(oh, pos, rot);
    }
    posingMarks(s, rot);
}

// ----------------------------------------------------------------------------
// Body: holsters, holster slots, torso

// The drawn holsters in vr_body's terms, which are also their stat slots (0 and 1 the shoulders, 2..5 the hips and
// the upper holsters).
constexpr body::Holster bodyHolster[HolsterCount] =
    {body::LeftHip, body::RightHip, body::LeftUpper, body::RightUpper, body::LeftShoulder, body::RightShoulder};
} // namespace

// A drawn holster's stat (`first`: its STAT_QVR_HOLSTERWEAPON*0), at its slot in vr_body's order (bodyHolster): the
// drawn ones' order is another (the open super shotguns' and the magazines' read the shoulders' and hips' flags and
// clips crossed, before round 22).
[[nodiscard]] int holsterStat(int h, int first)
{
    return cl.stats[first + static_cast<int>(bodyHolster[h])];
}

namespace
{
[[nodiscard]] bool hovered(const hands::State& s, body::Holster holster)
{
    const int hotspot = body::holsterHotspot(holster);
    return s.hotspot[HAND_OFF] == hotspot || s.hotspot[HAND_MAIN] == hotspot;
}

void highlight(view::ViewEntity& ve, bool on)
{
    ve.lightMultiply = on;
    ve.lightMod      = glm::vec3{on ? 6.f : 1.f};
}
} // namespace

// Alias model angles (their pitch inverted) that turn a model's +x to `fwd` and +z to `up`.
[[nodiscard]] glm::vec3 aliasAngles(const glm::vec3& fwd, const glm::vec3& up)
{
    const glm::vec3 a = hands::anglesFromVectors(fwd, up);
    return {-a.x, a.y, a.z};
}

namespace
{
// A holster on the drawn body (body::HolsterPlate) lies against it: legholster.mdl's plate
// (make_holster.py: +x forward, +z up with the belt loop, +y towards the body, where the plate is
// concave; the left holsters are drawn mirrored) faces the way the body's surface does there, its
// +x along the body towards its middle, and its back rests on the surface (the position, a hand's
// reach target, stands a little out of it). The weapon hangs in the loops, muzzle down along the
// plate and tipped out a little (more on the chest, as a chest rig carries it), its top towards
// the body's middle, the grip out towards the hand.
struct HolsterPose
{
    glm::vec3 slotPos, slotAngles, weaponPos, weaponAngles;
};

[[nodiscard]] HolsterPose holsterOnBody(const glm::vec3& pos, const body::HolsterPlate& plate, bool mirrored, bool upper, qmodel_t* slotModel)
{
    const glm::vec3 up          = plate.up;
    const glm::vec3 fwd         = mirrored ? glm::cross(plate.out, up) : glm::cross(up, plate.out);
    const glm::vec3 towardsBody = -plate.out;

    // The plate's back (make_holster.py: PLATE_Y + PLATE_T / 2 from the weapon) as the holster
    // model is drawn (vr_leg_holster_model_*: scaled, then moved in its axes).
    constexpr float               plateBack = 2.95f;
    const weapons::ModelTransform t         = weapons::modelTransform(slotModel);
    const glm::vec3               offset    = t.active ? t.k * t.offset : glm::vec3{0.f};
    const float                   back      = t.active ? t.k * (t.offset.y + t.scale.y * plateBack) : plateBack;
    const glm::vec3               slotPos   = pos + plate.out * CLAMP(-4.f, back - plate.clearance, 4.f);

    // The model's origin (the loops round it) in the world: the weapon's grip goes there.
    const glm::vec3 loops = slotPos + fwd * offset.x + towardsBody * offset.y + up * offset.z;

    const float     tip    = glm::radians(upper ? 25.f : 10.f);
    const glm::vec3 muzzle = -up * za::cos(tip) - fwd * za::sin(tip);
    const glm::vec3 top    = fwd * za::cos(tip) - up * za::sin(tip);

    return {slotPos, aliasAngles(fwd, up), loops, aliasAngles(muzzle, top)};
}

// The shoulder holsters (reached over the shoulder, vr_shoulder_holster_*): the gun hangs down the back from behind
// the shoulder, its top away from the back, tipped out a little; its grip where the hand reaches for it.
[[nodiscard]] HolsterPose holsterOnBack(const glm::vec3& pos, float yaw, bool left)
{
    glm::vec3 fwd, right, up;
    hands::angleVectors({0.f, yaw, 0.f}, fwd, right, up);
    const float     tip    = glm::radians(12.f);
    const glm::vec3 muzzle = -up * za::cos(tip) + (left ? -right : right) * za::sin(tip);
    const glm::vec3 at     = pos - fwd * 3.f;
    return {at, glm::vec3{0.f}, at, aliasAngles(muzzle, -fwd)};
}

// Each pair's turn (the Hotspots menu, vr_*_holster_pitch/yaw/roll): degrees, {pitch, yaw, roll}; and crouched, the
// share `crouched` of its crouched turn on top (vr_*_holster_crouch_pitch/yaw/roll; avatar::crouchPoseWeight).
// Seated (vr_seated.hpp), the seated layout's turn on top (vr_*_holster_seated_pitch/yaw/roll).
[[nodiscard]] glm::vec3 holsterTurn(int h, float crouched)
{
    const float sit = qvr::seated::active() ? 1.f : 0.f;
    switch (h)
    {
        case LeftHip:
        case RightHip:
            return glm::vec3{vr_hip_holster_pitch.value, vr_hip_holster_yaw.value, vr_hip_holster_roll.value} +
                   glm::vec3{vr_hip_holster_crouch_pitch.value,
                             vr_hip_holster_crouch_yaw.value,
                             vr_hip_holster_crouch_roll.value} *
                       crouched +
                   glm::vec3{vr_hip_holster_seated_pitch.value,
                             vr_hip_holster_seated_yaw.value,
                             vr_hip_holster_seated_roll.value} *
                       sit;
        case LeftUpper:
        case RightUpper:
            return glm::vec3{vr_upper_holster_pitch.value, vr_upper_holster_yaw.value, vr_upper_holster_roll.value} +
                   glm::vec3{vr_upper_holster_crouch_pitch.value,
                             vr_upper_holster_crouch_yaw.value,
                             vr_upper_holster_crouch_roll.value} *
                       crouched +
                   glm::vec3{vr_upper_holster_seated_pitch.value,
                             vr_upper_holster_seated_yaw.value,
                             vr_upper_holster_seated_roll.value} *
                       sit;
        default:
            return glm::vec3{vr_shoulder_holster_pitch.value, vr_shoulder_holster_yaw.value, vr_shoulder_holster_roll.value} +
                   glm::vec3{vr_shoulder_holster_crouch_pitch.value,
                             vr_shoulder_holster_crouch_yaw.value,
                             vr_shoulder_holster_crouch_roll.value} *
                       crouched +
                   glm::vec3{vr_shoulder_holster_seated_pitch.value,
                             vr_shoulder_holster_seated_yaw.value,
                             vr_shoulder_holster_seated_roll.value} *
                       sit;
    }
}

// holsterTurn standing, as a body stands up (another's: a bot's, which no client of its own turned; the turns are
// tuning constants, vr_tunables.inc, not a player's settings).
[[nodiscard]] glm::vec3 holsterTurnStanding(int h)
{
    switch (h)
    {
        case LeftHip:
        case RightHip:
            return {vr_hip_holster_pitch.value, vr_hip_holster_yaw.value, vr_hip_holster_roll.value};
        case LeftUpper:
        case RightUpper:
            return {vr_upper_holster_pitch.value, vr_upper_holster_yaw.value, vr_upper_holster_roll.value};
        default:
            return {vr_shoulder_holster_pitch.value, vr_shoulder_holster_yaw.value, vr_shoulder_holster_roll.value};
    }
}

[[nodiscard]] HolsterFrame holsterFrame(const glm::vec3& out, const glm::vec3& up, const glm::vec3& outwards)
{
    const glm::vec3 o = glm::normalize(out);
    const glm::vec3 u = glm::normalize(up - o * glm::dot(up, o));
    return {o, u, glm::normalize(outwards - o * glm::dot(outwards, o) - u * glm::dot(outwards, u))};
}

// A turn in a holster's frame: pitch tips the top towards `out`, yaw turns `out` towards `side`, roll tips the top
// towards `side`: yaw then pitch then roll, as Quake's angles. A left holster's frame is the right one's mirror image,
// so yaw and roll mirror and pitch does not.
[[nodiscard]] glm::quat holsterRotation(const HolsterFrame& f, const glm::vec3& turn)
{
    return glm::angleAxis(glm::radians(turn.y), glm::cross(f.out, f.side)) *
           glm::angleAxis(glm::radians(turn.x), glm::cross(f.up, f.out)) *
           glm::angleAxis(glm::radians(turn.z), glm::cross(f.up, f.side));
}

// Alias model angles turned by `q` in the world.
[[nodiscard]] glm::vec3 turnAliasAngles(const glm::quat& q, const glm::vec3& drawn)
{
    glm::vec3 f, r, t;
    hands::angleVectors({-drawn.x, drawn.y, drawn.z}, f, r, t); // alias models' pitch is the other way
    return aliasAngles(q * f, q * t);
}

// Turns a holster and the gun in it by `turn` about `pivot` (the holster's position: where the hand reaches for it
// stays), in the body's frame there (holsterFrame: `outwards` the body's right for the right holsters, its left for the
// left ones, so that the pairs mirror as their offsets' Y does; holsterRotation). `frame` becomes the turned frame.
void turnHolster(HolsterPose& pose, const glm::vec3& pivot, HolsterFrame& frame, const glm::vec3& turn)
{
    if (turn == glm::vec3{0.f})
    {
        return; // exactly as before
    }

    const glm::quat q = holsterRotation(frame, turn);
    pose.slotPos      = pivot + q * (pose.slotPos - pivot);
    pose.weaponPos    = pivot + q * (pose.weaponPos - pivot);
    pose.slotAngles   = turnAliasAngles(q, pose.slotAngles);
    pose.weaponAngles = turnAliasAngles(q, pose.weaponAngles);
    frame             = {q * frame.out, q * frame.up, q * frame.side};
}

// The weapon alone in its holster, by its own Holstered pose (weapons::holsteredPose): moved in the holster's (turned)
// frame, x off the body, y outwards (mirrored with the frame), z up, and turned about its own place (its grip, the
// model's origin once in the hand's transform) as the holster is turned.
void poseHolstered(HolsterPose& pose, const HolsterFrame& frame, const weapons::HolsteredPose& p)
{
    if (p.offset == glm::vec3{0.f} && p.angles == glm::vec3{0.f})
    {
        return; // exactly as before
    }
    pose.weaponPos += frame.out * p.offset.x + frame.side * p.offset.y + frame.up * p.offset.z;
    if (p.angles != glm::vec3{0.f})
    {
        pose.weaponAngles = turnAliasAngles(holsterRotation(frame, p.angles), pose.weaponAngles);
    }
}

// Alias model angles as a turn (columns: forward, left, up), and a vector in a holster's frame (out, side, up).
[[nodiscard]] glm::mat3 aliasBasis(const glm::vec3& drawn)
{
    return anglesBasis({-drawn.x, drawn.y, drawn.z}); // alias models' pitch is the other way
}
} // namespace

[[nodiscard]] glm::vec3 inHolsterFrame(const HolsterFrame& f, const glm::vec3& v)
{
    return {glm::dot(v, f.out), glm::dot(v, f.side), glm::dot(v, f.up)};
}

namespace
{
// poseHolstered undone: the Holstered settings that move the weapon from `basePos`, `baseTurn` (as the holster alone
// places it) to `pos`, `turn`. In the frame's axes (out, side, up), holsterRotation(f, {pitch, yaw, roll}) is
// Rz(yaw) Ry(pitch) Rx(-roll) whichever way the frame is handed (a mirrored frame turns both its axes and the sense of
// its turns), so the angles are that product's.
[[nodiscard]] weapons::HolsteredPose holsteredFrom(
    const HolsterFrame& f,
    const glm::vec3&    basePos,
    const glm::mat3&    baseTurn,
    const glm::vec3&    pos,
    const glm::mat3&    turn)
{
    weapons::HolsteredPose p;
    p.offset = inHolsterFrame(f, pos - basePos);
    const glm::mat3 axes{f.out, f.side, f.up};
    const glm::mat3 q     = glm::transpose(axes) * turn * glm::transpose(baseTurn) * axes;
    const float     pitch = za::asin(CLAMP(-1.f, -q[0][2], 1.f));
    const float     yaw   = za::atan2(q[0][1], q[0][0]);
    const float     roll  = -za::atan2(q[1][2], q[2][2]);
    p.angles              = glm::degrees(glm::vec3{pitch, yaw, roll});
    return p;
}

// The holster being posed (posing::HolsterSession). On its first frame it is placed in front of the player from where
// the body has it (`pose`, `frame`, `pivot`: the right holster of its kind, the weapon as the holster alone places it),
// turned about the vertical so that its outside faces the player, its point 45 cm ahead of the head and 35 cm below it,
// and the weapon put where its settings place it. Then `pose`, `frame` and `pivot` become the floating ones, the weapon
// where it was left; the candidate is the Holstered settings that put it there. Marks: the holster's point (white) and
// its axes (red off the body, green outwards, blue up).
void floatingHolster(const hands::State& s, HolsterPose& pose, HolsterFrame& frame, glm::vec3& pivot, bool slotDrawn)
{
    posing::Session&        ps  = posing::session();
    posing::HolsterSession& h   = ps.holster;
    const float             m2u = units::metresToUnits();
    if (!h.placed)
    {
        const glm::vec3 fwd = hands::forward(glm::vec3{0.f, s.headAngles.y, 0.f});
        glm::vec3       outFlat{frame.out.x, frame.out.y, 0.f};
        float           yaw = 0.f;
        if (glm::length(outFlat) > 0.1f)
        {
            outFlat = glm::normalize(outFlat);
            yaw     = za::atan2(glm::cross(outFlat, -fwd).z, glm::dot(outFlat, -fwd));
        }
        const glm::mat3 m  = glm::mat3_cast(glm::angleAxis(yaw, glm::vec3{0.f, 0.f, 1.f}));
        const glm::vec3 at = s.head + fwd * (0.45f * m2u) - glm::vec3{0.f, 0.f, 0.35f * m2u};
        h.out              = m * frame.out;
        h.up               = m * frame.up;
        h.side             = m * frame.side;
        h.pivot            = at;
        h.basePos          = at + m * (pose.weaponPos - pivot);
        h.baseTurn         = m * aliasBasis(pose.weaponAngles);
        h.slotPos          = at + m * (pose.slotPos - pivot);
        h.slotTurn         = m * aliasBasis(pose.slotAngles);
        h.slotDrawn        = slotDrawn;
        h.tiltAxis         = glm::vec3{-fwd.y, fwd.x, 0.f}; // across the view, to the left
        h.placed           = true;
        h.fromSettings     = true;
        h.moved            = false;
    }
    frame = {h.out, h.up, h.side};
    if (h.fromSettings)
    {
        const weapons::HolsteredPose p = weapons::holsteredPose(ps.slot, h.kind);
        h.weaponPos    = h.basePos + frame.out * p.offset.x + frame.side * p.offset.y + frame.up * p.offset.z;
        h.weaponTurn   = glm::mat3_cast(holsterRotation(frame, p.angles)) * h.baseTurn;
        h.fromSettings = false;
        h.grabTaken    = false; // carried: taken again from where it is now
    }
    pivot = h.pivot;
    pose = {h.slotPos, aliasAngles(h.slotTurn[0], h.slotTurn[2]), h.weaponPos, aliasAngles(h.weaponTurn[0], h.weaponTurn[2])};

    posing::Candidate& c = posing::candidate();
    c.holstered          = holsteredFrom(frame, h.basePos, h.baseTurn, h.weaponPos, h.weaponTurn);
    c.inHolsterPos       = inHolsterFrame(frame, h.weaponPos - h.pivot);
    c.inHolsterFwd       = inHolsterFrame(frame, h.weaponTurn[0]);
    c.inHolsterUp        = inHolsterFrame(frame, h.weaponTurn[2]);
    c.valid              = true;

    const float axis = 0.12f * m2u;
    lines::point(h.pivot, 1.2f, glm::vec4{1.f});
    lines::line(h.pivot, h.pivot + frame.out * axis, 0.12f, glm::vec4{1.f, 0.25f, 0.2f, 0.9f}, glm::vec4{1.f, 0.25f, 0.2f, 0.f});
    lines::line(h.pivot, h.pivot + frame.side * axis, 0.12f, glm::vec4{0.3f, 1.f, 0.35f, 0.9f}, glm::vec4{0.3f, 1.f, 0.35f, 0.f});
    lines::line(h.pivot, h.pivot + frame.up * axis, 0.12f, glm::vec4{0.3f, 0.5f, 1.f, 0.9f}, glm::vec4{0.3f, 0.5f, 1.f, 0.f});
    // Where the body would be (behind the holster): a faint line into it.
    lines::line(h.pivot,
                h.pivot - frame.out * (2.f * axis),
                0.25f,
                glm::vec4{1.f, 1.f, 1.f, 0.25f},
                glm::vec4{1.f, 1.f, 1.f, 0.f});
}
// Each holster drew the weapon it holds last frame (not empty, not a stand-in: the Weapon Offsets preview, a posing
// session): its blood is drawn on it (view::holsteredWeapon, vr_wounds.cpp).

// A holstered grappling gun (`model`, drawn at `at`) whose hook is out: a rope starts at it (the hook's own beam, from
// the server's holster place). Drawn empty then (frame 2; 0 is the hook in it).
[[nodiscard]] bool holsteredGrappleOut(const qmodel_t* model, const glm::vec3& at)
{
    if (!model || !modelmeta::is(model, modelmeta::Id::VGrpple))
    {
        return false;
    }
    bool out = false;
    for (const beam_t& b : cl_beams)
    {
        out = out || (b.model && b.starttime <= cl.time && b.endtime >= cl.time &&
                      (b.entity & 0xFFFF) != cl.viewentity && glm::distance(geom::vec(b.start), at) < 24.f);
    }
    bool& was = grappleDebug.holsteredOut;
    if (out != was && vr_grapple_debug.value && developer.value)
    {
        Con_Printf("grapple: the holstered gun drawn %s\n", out ? "empty (its hook out)" : "with its hook");
    }
    was = out;
    return out;
}

// A gun not in a hand (holstered, lying in the world) carries its button and ammo screen as a held one does
// (vr_weapon_screen_idle), so that they do not pop up as it is taken: `button` placed (or hidden), and a grappling
// gun's front button, `front` (setupFrontButton); the screen queued when `queueText` (once a frame). `clip`: its clip
// if known (a holstered gun's), else -1. (ammomags: the look of the gun drawGunParts draws, another player's: its
// button by his settings, VrGunLook::ammoByMagBit; null: yours, a lying gun's, by this client's: ammoButtonHidden.)
const VrGunLook* idleLook = nullptr; // seat-shared: set and cleared around one call, in one seat's pass

void idleAttachments(
    const entity_t&   e,
    bool              mirrored,
    int               slot,
    view::ViewEntity& button,
    view::ViewEntity& front,
    int               clip,
    int               clipSize,
    bool              queueText,
    bool              total       = true,
    const char*       seenCvar    = nullptr,
    int               lightPlayer = 0,
    int               lightSide   = 0)
{
    const bool      on = vr_weapon_screen_idle.value != 0.f && slot >= 0 && e.model && !isHandModel(e.model) &&
                         slot != weapons::fistSlot();
    const glm::vec3 drawn{e.angles[0], e.angles[1], e.angles[2]};
    if (on && weapons::value(slot, Key::WpnButtonMode) != 0.f && !ammoButtonHidden(e.model, idleLook))
    {
        const glm::vec3 pos = view::anchorPosition(e,
                                                   mirrored,
                                                   0.f,
                                                   weapons::anchor(slot, Key::WpnButtonAnchor),
                                                   weapons::vec(slot, Key::WpnButtonX, Key::WpnButtonY, Key::WpnButtonZ));
        glm::vec3 angles = weapons::vec(slot, Key::WpnButtonPitch, Key::WpnButtonYaw, Key::WpnButtonRoll);
        if (mirrored)
        {
            angles.z = -angles.z;
        }
        angles   = idleAttachmentAngles(drawn, slot, mirrored, angles);
        angles.x = -angles.x; // alias models' pitch is the other way
        place(button, viewModel("progs/wpnbutton.mdl"), pos, angles, 0, mirrored);
        button.ent.alpha = e.alpha;
    }
    else
    {
        button.visible = false;
    }
    if (button.visible && vr_grapple_front_button.value && modelmeta::is(e.model, modelmeta::Id::VGrpple))
    {
        const glm::vec3 pos = view::anchorPosition(e,
                                                   mirrored,
                                                   0.f,
                                                   weapons::anchor(slot, Key::WpnButtonAnchor),
                                                   weapons::vec(slot, Key::WpnButtonX, Key::WpnButtonY, Key::WpnButtonZ) +
                                                       glm::vec3{vr_grapple_front_button_x.value,
                                                                 vr_grapple_front_button_y.value,
                                                                 vr_grapple_front_button_z.value});
        place(front, viewModel("progs/wpnbutton.mdl"), pos, geom::vec(button.ent.angles), 0, mirrored);
        front.ent.alpha = e.alpha;
        double& logAt   = grappleDebug.idleLogAt;
        if (vr_grapple_debug.value >= 3 && developer.value && vr_gametime >= logAt)
        {
            logAt = vr_gametime + 0.5;
            Con_Printf("grapple: a gun not in a hand: its back button at %.1f %.1f %.1f, the front one at %.1f %.1f %.1f\n",
                       static_cast<double>(button.ent.origin[0]),
                       static_cast<double>(button.ent.origin[1]),
                       static_cast<double>(button.ent.origin[2]),
                       static_cast<double>(pos.x),
                       static_cast<double>(pos.y),
                       static_cast<double>(pos.z));
        }
    }
    else
    {
        front.visible = false;
    }

    if (on && queueText && vr_show_weapon_text.value && weapons::value(slot, Key::WpnTextMode) != 0.f)
    {
        const glm::vec3 pos    = view::screenPosition(e,
                                                      mirrored,
                                                      0.f,
                                                      weapons::anchor(slot, Key::WpnTextAnchor),
                                                      weapons::vec(slot, Key::WpnTextX, Key::WpnTextY, Key::WpnTextZ));
        glm::vec3       angles = weapons::vec(slot, Key::WpnTextPitch, Key::WpnTextYaw, Key::WpnTextRoll);
        if (mirrored)
        {
            angles.y = -angles.y; // (mirrored as the gun's own angle offsets are: weaponAngleOffsets)
            angles.z = -angles.z;
        }
        glm::vec3 tint{};
        const bool warn = idleAmmoWarning(e.model, clip, clipSize, tint, seenCvar); // (low or empty: vr_ammo_color_warn)
        if (lightPlayer > 0 && vr_weapon_screen.value != 0.f)
        {
            // Another player's held gun (syncfix5): its faint glow as your held gun's (vr_weapon_screen_light).
            emissive::otherWeaponScreenLight(lightPlayer, lightSide, pos, idleAttachmentAngles(drawn, slot, mirrored, angles));
        }
        text3d::queue(idleWeaponText(e.model, clip, clipSize, total),
                      pos,
                      idleAttachmentAngles(drawn, slot, mirrored, angles),
                      text3d::Align::Centre,
                      0.1f * weapons::value(slot, Key::WpnTextScale),
                      vr_weapon_screen.value != 0.f,
                      warn ? &tint : nullptr,
                      &screenstyle::forModel(e.model ? e.model->name : nullptr, mirrored),
                      screenGlyphs(slot, clip, clipSize, -1));
    }
}

// The body's preview (vr_body_debug 2 and 3): in front of the player, turned to face them or seen from its left. Its
// turn, and where a point of the body is drawn in it.
[[nodiscard]] glm::mat3 bodyPreviewTurn()
{
    return glm::mat3_cast(
        glm::angleAxis(glm::radians(vr_body_debug.value >= 3.f ? -90.f : 180.f), glm::vec3{0.f, 0.f, 1.f}));
}

[[nodiscard]] glm::vec3 bodyPreviewPoint(const hands::State& s, const glm::vec3& pos)
{
    const glm::vec3 root{s.head.x, s.head.y, 0.f};
    const glm::vec3 centre = root + hands::forward({0.f, s.bodyYaw, 0.f}) *
                                        (1.8f * units::metresToUnits() * units::bodyScale());
    return centre + bodyPreviewTurn() * (pos - root);
}

[[gnu::noinline]] void setupHolsters(const hands::State& s, bool queueTexts)
{
    const float yaw = body::gearYaw(s); // (Equipment Anchor Headset: the gear's yaw)

    // The hips and upper holsters without a body to lie on, turned with the body's yaw.
    const glm::vec3 angles[LeftShoulder] =
        {{-90.f, 0.f, -yaw + 10.f}, {-90.f, 0.f, -yaw - 10.f}, {-20.f, yaw + 180.f, 0.f}, {-20.f, yaw + 180.f, 0.f}};

    const glm::vec3 slotAngles[LeftShoulder] =
        {{0.f, yaw - 10.f, 0.f}, {0.f, yaw + 10.f, 0.f}, {-30.f, yaw - 10.f, 0.f}, {-30.f, yaw + 10.f, 0.f}};

    // Posing the weapon in a holster (vr_posing.cpp): the right holster of that kind floats in front of the player, the
    // posed weapon in it (floatingHolster).
    const bool                 holsterPosing = posing::active() && posing::session().target == posing::Target::Holster;
    const weapons::HolsterKind posedKind     = posing::session().holster.kind;
    const int                  posedHolster  = !holsterPosing                                ? -1
                                               : posedKind == weapons::HolsterKind::Shoulder ? int{RightShoulder}
                                               : posedKind == weapons::HolsterKind::Upper    ? int{RightUpper}
                                                                                             : int{RightHip};

    // Weapon Offsets > Holstered, a setting chosen: the page's weapon (the one its hand holds) previewed in the holsters.
    int        previewHand = 0, previewKind = 0;
    qmodel_t*  previewModel = nullptr;
    const bool preview      = menu::holsterPreview(previewHand, previewKind) &&
                              (previewModel = weapons::heldModel(previewHand)) != nullptr;

    body::HolsterPlates          plates;
    const body::HolsterPositions positions = body::holsterPositions(s, &plates); // one body solve for all
    const float                  crouched  = avatar::crouchPoseShare(s);         // (their crouched turns)
    // (flatholsterleg) Flat-screen play's hip holsters on the thighs: the thigh turns them, the crouched turn gives way.
    const float hipCrouched = crouched * (1.f - body::flatHolsterOnThigh());
    // Dead: none drawn, the guns nor the sleeves (body::gearHiddenForDeath).
    const bool deadHidden = body::gearHiddenForDeath();
    qmodel_t* const slotModel = vr_leg_holster_model_enabled.value && !deadHidden ? viewModel("progs/legholster.mdl") : nullptr;
    for (int h = 0; h < HolsterCount; h++)
    {
        const bool shoulder = h == LeftShoulder || h == RightShoulder;
        const bool mirrored = h == LeftHip || h == LeftUpper || h == LeftShoulder;
        // (Flat-screen play: the hips' on the drawn belt by the holster bob sliders, the chest's on the drawn chest by
        // the chest holster bob sliders, body::drawnHolsterRide.)
        const glm::vec3 pos = positions[static_cast<za::SizeT>(bodyHolster[h])] + body::drawnHolsterRide(s, bodyHolster[h]);
        const bool posedHere = h == posedHolster;
        const bool hover     = hovered(s, bodyHolster[h]) && !posedHere;

        // The shoulders' guns (round 20): drawn too, on the back; a gun let go there was nowhere to be seen.
        HolsterPose pose = shoulder ? holsterOnBack(pos, yaw, mirrored) : HolsterPose{pos, slotAngles[h], pos, angles[h]};
        // The body's frame at the holster, for its turn (turnHolster): off the body, the body's yaw (the shoulders'
        // out is behind, down the back).
        glm::vec3 bodyFwd, bodyRight, bodyUp;
        hands::angleVectors({0.f, yaw, 0.f}, bodyFwd, bodyRight, bodyUp);
        glm::vec3 pivot    = pos;
        glm::vec3 out      = shoulder ? -bodyFwd : bodyFwd;
        glm::vec3 up       = bodyUp;
        glm::vec3 outwards = mirrored ? -bodyRight : bodyRight;
        if (body::HolsterPlate plate = plates[static_cast<za::SizeT>(bodyHolster[h])];
            !shoulder && plate.out != glm::vec3{0.f})
        {
            glm::vec3 at = pos;
            if (vr_body_debug.value >= 2.f)
            {
                // The body's preview carries them too.
                const glm::mat3 turn = bodyPreviewTurn();
                at                   = bodyPreviewPoint(s, pos);
                plate.out            = turn * plate.out;
                plate.up             = turn * plate.up;
                outwards             = turn * outwards;
            }
            pose  = holsterOnBody(at, plate, mirrored, h == LeftUpper || h == RightUpper, slotModel);
            pivot = at;
            out   = plate.out;
            up    = plate.up;
        }
        HolsterFrame frame = holsterFrame(out, up, outwards);
        turnHolster(pose, pivot, frame, holsterTurn(h, h == LeftHip || h == RightHip ? hipCrouched : crouched));
        if (posedHere)
        {
            floatingHolster(s, pose, frame, pivot, slotModel && !shoulder);
        }

        const int                  stat        = static_cast<int>(bodyHolster[h]);
        qmodel_t*                  model       = precachedModel(cl.stats[STAT_QVR_HOLSTERWEAPONMODEL0 + stat]);
        const bool                 occupied    = model != nullptr && !isHandModel(model);
        int                        clip        = cl.stats[STAT_QVR_HOLSTERWEAPONCLIP0 + stat];
        const weapons::HolsterKind kind        = shoulder                            ? weapons::HolsterKind::Shoulder
                                                 : h == LeftUpper || h == RightUpper ? weapons::HolsterKind::Upper
                                                                                     : weapons::HolsterKind::Hip;
        const bool                 previewHere = preview && kind == static_cast<weapons::HolsterKind>(previewKind);
        if (previewHere)
        {
            model = previewModel; // Weapon Offsets > Holstered: the page's weapon, in both holsters of the kind edited
            clip  = -1;
        }
        if (posedHere)
        {
            model = posing::session().model; // where it was left (floatingHolster)
            clip  = -1;
        }
        // The pair's guns not drawn by choice (vr_holster_weapons_draw_*): as dead, none of it, though they are taken
        // and put away there as ever. A gun drawn from it appears in the hand (no draw blend from an unseen pose).
        const cvar_t& drawPair   = kind == weapons::HolsterKind::Shoulder ? vr_holster_weapons_draw_shoulder
                                   : kind == weapons::HolsterKind::Upper  ? vr_holster_weapons_draw_upper
                                                                          : vr_holster_weapons_draw_hip;
        const bool    pairHidden = drawPair.value == 0.f;
        if (isHandModel(model) || ((deadHidden || pairHidden) && !previewHere && !posedHere))
        {
            model = nullptr;
        }
        const glm::vec3 loops = pose.weaponPos; // (the holster itself, before its gun's own offset)
        if (!posedHere && vr_body_debug.value < 2.f)
        {
            // Its zone (vr_holsterzones.hpp) where it is drawn: the turned frame, the loops.
            zones::publish(stat, pos, frame.out, frame.side, frame.up, loops, occupied);
        }
        if (!posedHere)
        {
            poseHolstered(pose, frame, weapons::holsteredPose(weapons::slotForModel(model), kind));
        }

        view::ViewEntity& ve = entities().holster[h];
        // (a nail pistol put away empty: its slide locked back as in the hand, frame 1: vr_nailslide.cpp)
        const int holsteredFrame = holsteredGrappleOut(model, pose.weaponPos) ? 2
                                   : nailslide::holsterLocked(model, clip, holsterStat(h, protocol::STAT_QVR_HOLSTERWEAPONFLAGS0))
                                       ? 1
                                       : 0;
        // Placed as every player's holstered weapon is (view::drawGear); the flare gun's barrels fired.
        view::GearDraw g;
        g.model    = model;
        g.origin   = pose.weaponPos;
        g.angles   = pose.weaponAngles;
        g.frame    = holsteredFrame;
        g.skin     = weapons::drawnSkin(model, clip);
        g.mirrored = mirrored;
        view::drawGear(g, ve);
        highlight(ve, hover || holstersetup::highlighted(static_cast<int>(bodyHolster[h])));
        // Just holstered: eased from the hand into the holster (vr_drawblend.cpp).
        drawblend::holster(s, stat, model ? &ve.ent : nullptr, !previewHere && !posedHere);
        holsterLive()[h] = model != nullptr && !previewHere && !posedHere;
        holsterSeen()[h] = {model != nullptr,
                            posedHere,
                            kind,
                            weapons::slotForModel(model),
                            pivot,
                            frame,
                            pose.weaponPos,
                            aliasBasis(pose.weaponAngles),
                            loops,
                            host_framecount};

        if (slotModel && !shoulder)
        {
            place(entities().holsterSlot[h], slotModel, pose.slotPos, pose.slotAngles, 0, mirrored);
            entities().holsterSlot[h].scale = glm::vec3{zones::size(stat)}; // (Holster Setup's size: vr_holster_size_*)
            highlight(entities().holsterSlot[h], hover || holstersetup::highlighted(stat));
        }
        else
        {
            entities().holsterSlot[h].visible = false;
        }

        // Its ammo screen and button, and a lava gun's glow, as in a hand.
        const int slot = weapons::slotForModel(model);
        idleAttachments(ve.ent,
                        mirrored,
                        slot,
                        entities().holsterButton[h],
                        entities().holsterFrontButton[h],
                        clip,
                        cl.stats[STAT_QVR_HOLSTERCLIPSIZE0 + stat],
                        queueTexts && model != nullptr,
                        true,
                        stat == static_cast<int>(vr_ammo_color_probe.value) ? "vr_ammo_color_seen3" : nullptr);
        if (model && slot >= 0 && slot != weapons::fistSlot() && occupied && !posedHere && !previewHere &&
            vr_body_debug.value < 2.f)
        {
            // Its grip as drawn (where the hand holding it is drawn on it: Hand Anchor and Offset) is the zone's too
            // (its handle sphere, vr_holster_zone_handle_radius).
            zones::publishGrip(stat,
                               view::anchorPosition(ve,
                                                    weapons::anchor(slot, Key::HandAnchor),
                                                    weapons::vec(slot, Key::HandOffsetX, Key::HandOffsetY, Key::HandOffsetZ)));
        }
        highlight(entities().holsterButton[h], hover);
        highlight(entities().holsterFrontButton[h], hover);
        if (model && slot >= 0 && emissive::isLavaGun(model))
        {
            emissive::lavaGunLight(2 + h, lavaGlowPosition(ve.ent, mirrored, 0.f, slot), vr_lavagun_light_idle.value);
        }
    }
}

// The grenade pouch (vr_handgrenade; archive/ROUND21.md, "Hand grenades from the back pouch"): vrpouch.mdl
// (make_pouch.py: +x out of the body, +z up, its back against the body at the origin) on the belt at the small of the
// back, facing the body's surface there (straight back without the body), turned by vr_grenade_pouch_pitch/yaw/roll
// about where the hand reaches for it (the holsters' axes: out, up, and the body's right as "outwards"). Frame 0 full
// (you have rockets), 1 empty (flat); lit up while a hand is at it, as a holster is.
void setupPouch(const hands::State& s)
{
    view::ViewEntity& ve = entities().pouch;
    // Dead: not drawn, as the holsters and the ammo pouch (body::gearHiddenForDeath).
    qmodel_t* const model = body::pouchEnabled() && !body::gearHiddenForDeath() ? viewModel("progs/vrpouch.mdl") : nullptr;
    if (!model)
    {
        ve.visible = false;
        return;
    }
    body::HolsterPlate plate;
    const glm::vec3    pos = body::pouchPosition(s, &plate);
    glm::vec3          fwd, right, up;
    hands::angleVectors({0.f, body::gearYaw(s), 0.f}, fwd, right, up);
    glm::vec3 out       = plate.out != glm::vec3{0.f} ? plate.out : -fwd;
    glm::vec3 surfaceUp = plate.out != glm::vec3{0.f} ? plate.up : up;
    glm::vec3 outwards  = right;
    glm::vec3 at = pos + body::drawnGearRide(s); // (flat-screen play: on the drawn belt by the holster bob sliders)
    if (vr_body_debug.value >= 2.f)
    {
        const glm::mat3 turn = bodyPreviewTurn();
        at                   = bodyPreviewPoint(s, pos);
        out                  = turn * out;
        surfaceUp            = turn * surfaceUp;
        outwards             = turn * outwards;
    }
    HolsterFrame frame     = holsterFrame(out, surfaceUp, outwards);
    const float  clearance = plate.out != glm::vec3{0.f} ? CLAMP(0.f, plate.clearance, 4.f) : 0.f;
    HolsterPose  pose{at - frame.out * clearance, aliasAngles(frame.out, frame.up), at, glm::vec3{0.f}};
    turnHolster(pose, at, frame, {vr_grenade_pouch_pitch.value, vr_grenade_pouch_yaw.value, vr_grenade_pouch_roll.value});
    if (vr_body_debug.value < 2.f)
    {
        zones::publish(zones::ZoneGrenadePouch, pos, frame.out, frame.side, frame.up, pose.slotPos, false);
    }
    place(ve, model, pose.slotPos, pose.slotAngles, cl.stats[STAT_ROCKETS] >= 1 ? 0 : 1, false);
    ve.scale = glm::vec3{zones::size(zones::ZoneGrenadePouch)}; // (Holster Setup's size: vr_holster_size_grenadepouch)
    highlight(ve,
              s.hotspot[HAND_OFF] == body::HS_GRENADE_POUCH || s.hotspot[HAND_MAIN] == body::HS_GRENADE_POUCH ||
                  holstersetup::highlighted(zones::ZoneGrenadePouch));
}

// A nail magazine's frame by the rounds in it (QC VR_Reload_MagNailFrame; make_mags.py emptied_frames): 0 its top two
// nails, 1 the upper one alone, 2 none; a model with fewer frames (the cell, a well) its last.
[[nodiscard]] int magFrame(qmodel_t* model, int rounds)
{
    const int frame = rounds >= 2 ? 0 : rounds == 1 ? 1 : 2;
    const auto* hdr = model && model->type == mod_alias ? static_cast<const aliashdr_t*>(Mod_Extradata(model)) : nullptr;
    return hdr ? za::clamp(frame, 0, hdr->numframes - 1) : 0;
}

// The magazine in the gun `gun` (`show`: the server's mode Immersive and the gun's magazine in; `rounds`: what it holds,
// for its top nails: magFrame; a lying gun's unknown, full): its attached model, the gun's place, turn, mirroring, scale
// and light, moved with the gun's body by the firing animation (magMounts). `slide`: this far out along its well's line
// (model units; MagSlide), through the gun as drawn: right however the gun moves or tilts, the frame it does.
void setMagazine(view::ViewEntity& mag, const view::ViewEntity& gun, bool show, bool well = false, int rounds = 2, float slide = 0.f)
{
    const MagMount*   mount = show && gun.visible ? magMountFor(gun.ent.model) : nullptr;
    const char* const name = mount ? (well ? mount->well : mount->model) : nullptr; // (a well: none, the nail pistol's)
    qmodel_t* const   model = name ? viewModel(name) : nullptr;
    if (!model)
    {
        mag.visible = false;
        return;
    }
    const qmodel_t* last = mag.lastModel;
    mag                  = gun;
    mag.ent.model        = model;
    mag.ent.frame        = magFrame(model, rounds);
    mag.ent.lerpflags |= LERP_RESETANIM; // (one frame: never blended with the gun's)
    mag.zeroBlend              = 0.f;
    mag.morph                  = 0.f;
    mag.lastModel              = last;
    const auto*            hdr = static_cast<const aliashdr_t*>(Mod_Extradata(gun.ent.model));
    const glm::vec3        k{hdr->scale[0], hdr->scale[1], hdr->scale[2]};
    const glm::vec3        o{hdr->scale_origin[0], hdr->scale_origin[1], hdr->scale_origin[2]};
    const glm::vec3        now  = anchor::posedAnchor(gun.ent, mount->anchor, gun.zeroBlend) * k + o;
    const glm::vec3        rest = gun.zeroBlend == 1.f ? now : anchor::posedAnchor(gun.ent, mount->anchor, 1.f) * k + o;
    const view::ModelSpace gunSpace{gun}; // (the gun's points below: its matrix made once)
    const glm::vec3        kick = gunSpace.point(now) - gunSpace.point(rest);
    // The weapon's Scale applies about each model's own bounds' corner (its header's origin: vr_render.cpp applyPost),
    // which the magazine's model doesn't share with the gun's: the point that is the gun's model-space origin drawn
    // where the gun draws it (the rest follows: the two differ by a move only).
    const glm::vec3 corner = gunSpace.point(glm::vec3{0.f}) - view::modelPoint(mag, glm::vec3{0.f});
    const glm::vec3 slid = slide != 0.f
                               ? gunSpace.point(mount->seat + magOutAxis(*mount) * slide) - gunSpace.point(mount->seat)
                               : glm::vec3{0.f};
    for (int i = 0; i < 3; i++)
    {
        mag.ent.origin[i] += kick[i] + corner[i] + slid[i];
    }
    if (!well)
    {
        return;
    }
    // The well's own offsets (vr_reload_well_<gun>_*, visual only): turned in the gun's frame about its seat, then its
    // seat moved (model units).
    const glm::vec3 move{mount->wellOffset[0]->value, mount->wellOffset[1]->value, mount->wellOffset[2]->value};
    glm::vec3       turn{mount->wellOffset[3]->value, mount->wellOffset[4]->value, mount->wellOffset[5]->value};
    if (turn != glm::vec3{0.f})
    {
        if (gun.mirrored)
        {
            turn.y = -turn.y;
            turn.z = -turn.z;
        }
        const glm::vec3 view{-mag.ent.angles[0], mag.ent.angles[1], mag.ent.angles[2]};
        const glm::vec3 turned = composeAngles(view, turn);
        mag.ent.angles[0]      = -turned.x;
        mag.ent.angles[1]      = turned.y;
        mag.ent.angles[2]      = turned.z;
    }
    const glm::vec3 to = gunSpace.point(mount->seat + move) + kick - view::modelPoint(mag, mount->seat);
    for (int i = 0; i < 3; i++)
    {
        mag.ent.origin[i] += to[i];
    }
    if (vr_reload_show_ports.value)
    {
        lines::point(view::modelPoint(mag, mount->seat), 0.4f, glm::vec4{0.2f, 0.9f, 1.f, 0.9f}); // (cyan: its seat)
    }
}

// One of the open super shotgun's parts (`model`) where the gun `gun` is drawn (its frame, its lerp, its kick: a copy),
// turned down `deg` degrees about the hinge (the barrels; 0 the frame), with the skin `skin`.
void setSsgPart(view::ViewEntity& part, const view::ViewEntity& gun, const char* model, float deg, int skin)
{
    qmodel_t* const m = viewModel(model);
    if (!m)
    {
        part.visible = false;
        return;
    }
    const qmodel_t* last = part.lastModel;
    part                 = gun;
    part.ent.model       = m;
    part.ent.skinnum     = skin;
    // At rest (open, it can't fire): never the gun's firing frames, whose blending, frozen while the gun itself isn't
    // drawn, would hold its muzzle flash (the author's note, vrfiringrange_2026-10-07_22-07-20). The barrels' frame is
    // their skin's (make_ssg_open.py loaded_frames: a loaded chamber's shell head flush with the breech face, his words
    // 2026-11-12; an empty one's bore open behind it).
    part.ent.frame = skin < m->numframes ? skin : 0;
    part.ent.lerpflags |= LERP_RESETANIM;
    part.zeroBlend = 0.f;
    part.lastModel = last;
    // (The parts share the gun's model header, but its Scale applies about each model's own corner: as setMagazine.)
    const glm::vec3 corner = view::modelPoint(gun, glm::vec3{0.f}) - view::modelPoint(part, glm::vec3{0.f});
    for (int i = 0; i < 3; i++)
    {
        part.ent.origin[i] += corner[i];
    }
    if (deg == 0.f)
    {
        return;
    }
    // Turned in the gun's frame about its +y (pitch: the muzzle down, unchanged by the mirroring), then moved so the
    // hinge stays where the gun has it.
    const glm::vec3 view{-part.ent.angles[0], part.ent.angles[1], part.ent.angles[2]};
    const glm::vec3 turned = composeAngles(view, glm::vec3{deg, 0.f, 0.f});
    part.ent.angles[0]     = -turned.x;
    part.ent.angles[1]     = turned.y;
    part.ent.angles[2]     = turned.z;
    const glm::vec3 to     = view::modelPoint(gun, ssgHinge) - view::modelPoint(part, ssgHinge);
    for (int i = 0; i < 3; i++)
    {
        part.ent.origin[i] += to[i];
    }
}

// Every frame, after the guns are placed: the super shotguns broken open (immersive reloading, phase 2b), in the hands
// (their drawn angle stepped by setupWeapon) and the holsters (as they are), in their two parts; the gun itself is then
// not drawn (drawnInParts). The barrels' skin: how many chambers are loaded.
// A super shotgun `gun` in a hand, its barrels stepped (ssgStep), drawn in its parts `frame` and `barrels` while open
// (the barrels' skin: `clip`, its loaded chambers); whether it is.
bool ssgHeldParts(const view::ViewEntity& gun, SsgDrawn& st, int clip, view::ViewEntity& frame, view::ViewEntity& barrels)
{
    st.parts = gun.visible && st.gun == gun.ent.model && st.angle > 0.f;
    if (!st.parts)
    {
        frame.visible = barrels.visible = false;
        return false;
    }
    setSsgPart(frame, gun, ssgFrameModel, 0.f, 0);
    setSsgPart(barrels, gun, ssgBarrelsModel, st.angle, CLAMP(0, clip, 2));
    return true;
}

// A holstered super shotgun `gun` (its flags `flags`, `clip` loaded): stepped and drawn in its parts while open.
bool ssgHolsterParts(const view::ViewEntity& gun,
                     SsgDrawn&               st,
                     int                     flags,
                     int                     clip,
                     bool                    breaks,
                     view::ViewEntity&       frame,
                     view::ViewEntity&       barrels)
{
    const float deg = ssgStep(st, gun.visible ? gun.ent.model : nullptr, flags, breaks);
    st.parts        = gun.visible && deg > 0.f;
    if (!st.parts)
    {
        frame.visible = barrels.visible = false;
        return false;
    }
    setSsgPart(frame, gun, ssgFrameModel, 0.f, 0);
    setSsgPart(barrels, gun, ssgBarrelsModel, deg, CLAMP(0, clip, 2));
    return true;
}

void setupSsgParts()
{
    for (int hand = 0; hand < 2; hand++)
    {
        const view::ViewEntity& gun = entities().weapon[hand];
        SsgDrawn&               st  = ssgHands()[hand];
        const int clip = cl.stats[hand == HAND_MAIN ? protocol::STAT_QVR_WEAPONCLIP : protocol::STAT_QVR_WEAPONCLIP2];
        if (!ssgHeldParts(gun, st, clip, entities().ssgFrame[hand], entities().ssgBarrels[hand]))
        {
            continue;
        }
        if (vr_reload_debug.value >= 2 && developer.value)
        {
            // (The barrels as drawn against the gun's turned model space: the breech's middle, both ways.)
            const glm::vec3 breech{12.7f, 0.f, 7.f};
            const glm::vec3 a = view::modelPoint(entities().ssgBarrels[hand], breech);
            const glm::vec3 b = view::modelPoint(gun, ssgTurn(breech, st.angle));
            Con_Printf("ssg: hand %d open %.1f deg, its breech %.2f %.2f %.2f (turned %.2f off), barrels frame %d skin %d\n",
                       hand,
                       static_cast<double>(st.angle),
                       static_cast<double>(a.x),
                       static_cast<double>(a.y),
                       static_cast<double>(a.z),
                       static_cast<double>(glm::distance(a, b)),
                       entities().ssgBarrels[hand].ent.frame,
                       entities().ssgBarrels[hand].ent.skinnum);
        }
    }
    for (int h = 0; h < HolsterCount; h++)
    {
        (void)ssgHolsterParts(entities().holster[h],
                              ssgHolsters()[h],
                              holsterStat(h, protocol::STAT_QVR_HOLSTERWEAPONFLAGS0),
                              holsterStat(h, protocol::STAT_QVR_HOLSTERWEAPONCLIP0),
                              ssgBreaks(),
                              entities().holsterSsgFrame[h],
                              entities().holsterSsgBarrels[h]);
    }
}

// The super shotguns lying about broken open (a prop's U_QVR_SSGOPEN; the author's note vrfiringrange_2026-10-07_22-08-37:
// a dropped gun shows its state): drawn open as in the hands, at the open angle, the barrels' skin its loaded chambers,
// in place of their own entities (taken out of this frame's list; the first maxWorldSsgs of them).
void setupWorldSsgs()
{
    int        n    = 0;
    const bool on   = ssgBreaks();
    int        kept = 0;
    for (int i = 0; i < cl_numvisedicts; i++)
    {
        entity_t* const         e        = cl_visedicts[i];
        const bool              numbered = on && e && e >= cl_entities && e < cl_entities + cl_max_edicts;
        const client::EntityVr* net      = numbered ? client::entityVr(static_cast<int>(e - cl_entities)) : nullptr;
        if (n < maxWorldSsgs && net && net->ssgOpen && e->model && e->model->type == mod_alias &&
            modelmeta::is(e->model, modelmeta::Id::VShot2) && viewModel(ssgFrameModel) && viewModel(ssgBarrelsModel))
        {
            view::ViewEntity gun;
            gun.ent       = *e;
            gun.ent.frame = 0;
            gun.visible   = true;
            gun.netEntity = static_cast<int>(e - cl_entities); // (drawn with its networked scale and offset, as it is)
            setSsgPart(entities().worldSsgFrame[n], gun, ssgFrameModel, 0.f, 0);
            setSsgPart(entities().worldSsgBarrels[n],
                       gun,
                       ssgBarrelsModel,
                       CLAMP(0.f, vr_reload_ssg_open_angle.value, 80.f),
                       CLAMP(0, net->ssgLoaded, 2));
            worldSsgSource()[n] = e;
            if (vr_reload_debug.value >= 1 && developer.value && cl.time >= worldSsgPrinted + 1.0)
            {
                worldSsgPrinted = cl.time;
                Con_Printf("ssg: a super shotgun lying open (entity %d), %d loaded, drawn in its parts\n",
                           static_cast<int>(e - cl_entities),
                           net->ssgLoaded);
            }
            n++;
            continue; // (not drawn itself)
        }
        cl_visedicts[kept++] = e;
    }
    cl_numvisedicts = kept;
    for (int i = n; i < maxWorldSsgs; i++)
    {
        entities().worldSsgFrame[i].visible = entities().worldSsgBarrels[i].visible = false;
        worldSsgSource()[i]                                                         = nullptr;
    }
}

// A part of the heavy revolver `gun` (its model `model`, frame `frame`, skin `skin`): its origin at the gun's point
// `at` (its Body's frame), turned `roll` degrees about the gun's +x (+y towards +z). The roll's sign in the angles as
// the gun is drawn (mirrored or not): the one that puts the part's +y where the gun's turned +y is. `keepFrame`: the
// gun's frame and its blending (the frame part: the hammer's frames). The error left, world units.
float setRevolverPart(view::ViewEntity&       part,
                      const view::ViewEntity& gun,
                      const char*             model,
                      const glm::vec3&        at,
                      float                   roll,
                      int                     frame,
                      int                     skin,
                      bool                    keepFrame)
{
    qmodel_t* const m = viewModel(model);
    if (!m)
    {
        part.visible = false;
        return 0.f;
    }
    const qmodel_t* last = part.lastModel;
    const entity_t  was  = part.ent; // (its own frame blending, last frame's)
    part                 = gun;
    part.ent.model       = m;
    part.ent.skinnum     = skin;
    if (!keepFrame || gun.ent.frame > 2)
    {
        part.ent.frame = keepFrame ? 0 : frame;
        part.ent.lerpflags |= LERP_RESETANIM;
        part.zeroBlend = 0.f;
    }
    else if (was.model == m)
    {
        // The hammer's frames blended by the part itself, from its own last frame: the gun drawn in its parts isn't
        // drawn itself, so its blending never moves on, and copied each frame it put the hammer straight onto each new
        // frame (his note 2026-11-10: "the hammer goes down instantly"). The renderer blends from here as for any
        // model. (Its frame blending only: its place is the gun's this frame.)
        part.ent.lerpstart      = was.lerpstart;
        part.ent.lerptime       = was.lerptime;
        part.ent.animlerpfinish = was.animlerpfinish;
        part.ent.previouspose   = was.previouspose;
        part.ent.currentpose    = was.currentpose;
        part.ent.lerpflags &= ~LERP_RESETANIM;
    }
    part.lastModel = last;
    const glm::vec3 base{gun.ent.angles[0], gun.ent.angles[1], gun.ent.angles[2]};
    const glm::vec3 want       = view::modelPoint(gun, at);
    const glm::vec3 wantY      = view::modelPoint(gun, at + rvTurnX({0.f, 1.f, 0.f}, roll));
    float           bestErr    = 1e9f;
    glm::vec3       bestAngles = base;
    glm::vec3       bestOrigin{gun.ent.origin[0], gun.ent.origin[1], gun.ent.origin[2]};
    for (int k = 0; k < (roll != 0.f ? 2 : 1); k++)
    {
        glm::vec3 angles = base;
        if (roll != 0.f)
        {
            const glm::vec3 turned = composeAngles(glm::vec3{-base.x, base.y, base.z}, glm::vec3{0.f, 0.f, k ? -roll : roll});
            angles = {-turned.x, turned.y, turned.z};
        }
        for (int i = 0; i < 3; i++)
        {
            part.ent.angles[i] = angles[i];
            part.ent.origin[i] = gun.ent.origin[i];
        }
        const glm::vec3 to = want - view::modelPoint(part, glm::vec3{0.f});
        for (int i = 0; i < 3; i++)
        {
            part.ent.origin[i] += to[i];
        }
        const float err = glm::distance(view::modelPoint(part, glm::vec3{0.f, 1.f, 0.f}), wantY);
        if (err < bestErr)
        {
            bestErr    = err;
            bestAngles = angles;
            bestOrigin = {part.ent.origin[0], part.ent.origin[1], part.ent.origin[2]};
        }
    }
    for (int i = 0; i < 3; i++)
    {
        part.ent.angles[i] = bestAngles[i];
        part.ent.origin[i] = bestOrigin[i];
    }
    return bestErr;
}

// Every frame, after the guns are placed: the heavy revolvers in the hands (their swing and turn stepped by
// setupWeapon), in their parts; the gun itself is then not drawn (drawnInParts). The shells: their chambers' states.
// The heavy revolver `gun` in hand `hand` (-1: another player's), its crane and cylinder stepped (revolverStep), its
// state `bits` (QC .vr_rv_hud), drawn in its parts: `frame`, `crane`, `cyl` and the six `shells`. Whether it is.
bool revolverParts(const view::ViewEntity& gun,
                   RevolverDrawn&          st,
                   int                     bits,
                   view::ViewEntity&       frame,
                   view::ViewEntity&       crane,
                   view::ViewEntity&       cyl,
                   view::ViewEntity*       shells,
                   int                     hand)
{
    {
        st.parts = gun.visible && gun.ent.model && st.gun == gun.ent.model &&
                   modelmeta::is(gun.ent.model, modelmeta::Id::VRevolver) && (bits & rvHeldBit) &&
                   viewModel(rvFrameModel) && viewModel(rvCraneModel) && viewModel(rvCylModel) && viewModel(rvShellModel);
        if (!st.parts)
        {
            frame.visible = crane.visible = cyl.visible = false;
            for (int i = 0; i < 6; i++)
            {
                shells[i].visible = false;
            }
            return false;
        }
        const float     swing = -st.swing;
        const glm::vec3 cylAt = rvPivot + rvTurnX(rvCylInCrane, swing);
        const float     turn  = swing + st.cyl;
        setRevolverPart(frame, gun, rvFrameModel, glm::vec3{0.f}, 0.f, 0, 0, true);
        if (vr_reload_debug.value >= 3 && developer.value && frame.ent.model && hand >= 0)
        {
            // (Each frame: the hammer's frames as drawn, the two poses blended and how far, against the gun's own frame.)
            const view::ViewEntity&  fr  = frame;
            const auto*              hdr = static_cast<const aliashdr_t*>(Mod_Extradata(fr.ent.model));
            const anchor::DrawnPoses d   = anchor::drawnPoses(fr.ent, hdr);
            Con_Printf("revolver frames: t %.4f hand %d frame %d gun %d poses %d %d blend %.3f\n",
                       vr_gametime,
                       hand,
                       fr.ent.frame,
                       gun.ent.frame,
                       d.a,
                       d.b,
                       static_cast<double>(d.blend));
        }
        float err = setRevolverPart(crane, gun, rvCraneModel, rvPivot, swing, 0, 0, false);
        err = za::max(err, setRevolverPart(cyl, gun, rvCylModel, cylAt, turn, (bits & rvRodBit) ? 1 : 0, 0, false));
        int loaded = 0;
        for (int i = 0; i < 6; i++)
        {
            view::ViewEntity& sh = shells[i];
            const int         c  = (bits >> (2 * i)) & 3;
            if (c == 0 ||
                (hand >= 0 && collectfx::chamberFilling(hand, i))) // (a shell going in: its own copy until it is in)
            {
                sh.visible = false;
                continue;
            }
            const glm::vec3 at = cylAt + rvChamberOff(i, turn, rvShellProud);
            err = za::max(err, setRevolverPart(sh, gun, rvShellModel, at, turn, 0, c == 2 ? 3 : 1, false));
            loaded++;
        }
        if (vr_reload_debug.value >= 2 && developer.value && cl.time >= rvPrinted + 1.0)
        {
            rvPrinted = cl.time;
            Con_Printf("revolver: hand %d swung %.1f deg, cylinder %.1f deg, %d shells drawn, parts placed %.4f units off\n",
                       hand,
                       static_cast<double>(st.swing),
                       static_cast<double>(st.cyl),
                       loaded,
                       static_cast<double>(err));
        }
    }
    return true;
}

// embedghost (his VR notes vrtesthall_2026-11-30_17-36-25, 17-43-51: "visually the cylinder will not open"): a heavy
// revolver stuck in a body by its bayonet and held (STAT_QVR_EMBED*) is a world entity, never the hand's weapon; its
// frame runs on the hand (QC vr_propfire.qc), so the hand's revolver state (STAT_QVR_REVOLVER*, .vr_rv_hud) is the
// stuck gun's. Drawn in its parts where it is (swung out, its chambers, the cylinder's turn) in place of its own
// entity, as the hand's own revolver is (the world's open super shotguns: setupWorldSsgs). Whether it is.
bool embeddedRevolverParts(int hand, int bits)
{
    RevolverDrawn& st        = rvEmbedded()[hand];
    rvEmbeddedSource()[hand] = nullptr;
    const int stat           = cl.stats[hand == HAND_MAIN ? protocol::STAT_QVR_EMBEDMAIN : protocol::STAT_QVR_EMBEDOFF];
    const int num            = stat > 0 ? embedStatEnt(stat) : 0;
    int       at             = -1;
    for (int i = 0; num > 0 && num < cl_max_edicts && i < cl_numvisedicts; i++)
    {
        if (cl_visedicts[i] == cl_entities + num)
        {
            at = i;
            break;
        }
    }
    entity_t* const e = at >= 0 ? cl_visedicts[at] : nullptr;
    const bool rv = e && e->model && e->model->type == mod_alias && modelmeta::is(e->model, modelmeta::Id::VRevolver);
    view::ViewEntity gun;
    if (rv)
    {
        gun.ent       = *e;
        gun.visible   = true;
        gun.netEntity = num; // (drawn with its networked scale and offset, as it is)
    }
    (void)revolverStep(st,
                       rv ? e->model : nullptr,
                       bits,
                       cl.statsf[hand == HAND_MAIN ? protocol::STAT_QVR_REVOLVERCYL : protocol::STAT_QVR_REVOLVERCYL2]);
    if (!rv || !revolverParts(gun,
                              st,
                              bits,
                              entities().rvFrame[hand],
                              entities().rvCrane[hand],
                              entities().rvCyl[hand],
                              entities().rvShell[hand],
                              hand))
    {
        return false;
    }
    for (int i = at; i + 1 < cl_numvisedicts; i++) // (not drawn itself)
    {
        cl_visedicts[i] = cl_visedicts[i + 1];
    }
    cl_numvisedicts--;
    rvEmbeddedSource()[hand] = e;
    return true;
}

void setupHolsterRevolvers();

void setupRevolverParts()
{
    for (int hand = 0; hand < 2; hand++)
    {
        // (reloadstudio3: the Reload Studio's lock swung out as a real reload: its spent shells out, flat play's eject.)
        const int bits = flatprocreload::lockRevolverBits(hand,
                                                          cl.stats[hand == HAND_MAIN ? protocol::STAT_QVR_REVOLVER
                                                                                     : protocol::STAT_QVR_REVOLVER2]);
        if (revolverParts(entities().weapon[hand],
                          rvHands()[hand],
                          bits,
                          entities().rvFrame[hand],
                          entities().rvCrane[hand],
                          entities().rvCyl[hand],
                          entities().rvShell[hand],
                          hand))
        {
            rvEmbeddedSource()[hand] = nullptr;
            rvEmbedded()[hand].parts = false;
            continue;
        }
        (void)embeddedRevolverParts(hand, bits);
    }
    setupHolsterRevolvers();
}

// wpnstate3 (brief wpnstate3; docs/vr-port/WEAPON_STATE.md, "Open": "Holstered revolvers are drawn shut whatever their
// record"): a holstered heavy revolver whose record has its cylinder swung out (STAT_QVR_HOLSTERRV0 + its stat slot:
// vr_server.cpp revolverRecordByte) drawn swung out in its parts where it is holstered, its shells in their chambers
// (the live ones first, as many as its clip), as the hands and the world draw it; the holster's own entity not drawn
// (drawnInParts). Shut, it is drawn whole as before.
void setupHolsterRevolvers()
{
    for (int h = 0; h < HolsterCount; h++)
    {
        const view::ViewEntity& gun  = entities().holster[h];
        const int               byte = holsterStat(h, protocol::STAT_QVR_HOLSTERRV0);
        const bool open = (byte & 0x80) && gun.visible && gun.ent.model && gun.ent.model->type == mod_alias &&
                          modelmeta::is(gun.ent.model, modelmeta::Id::VRevolver);
        const int  bits = open ? rvOpenBits(byte, holsterStat(h, protocol::STAT_QVR_HOLSTERWEAPONCLIP0)) : 0;
        (void)revolverStep(rvHolsters()[h], open ? gun.ent.model : nullptr, bits, 0.f);
        (void)revolverParts(gun,
                            rvHolsters()[h],
                            bits,
                            entities().rvHolsterFrame[h],
                            entities().rvHolsterCrane[h],
                            entities().rvHolsterCyl[h],
                            entities().rvHolsterShell[h],
                            -1);
    }
}

// wpnstate (his VR note vrtesthall_2026-12-02_17-38-46: an embedded revolver opened, let go: "the cylinder will
// automatically and suddenly reset to this closed position so it doesn't retain its state"): the heavy revolvers lying
// about, in flight or stuck in a body and not held, whose cylinder is swung out (their record's .wi_rv_open, sent as
// U_QVR_SSGOPEN's byte 0x80 | the chambers with a shell in from the one under the hammer: vr_server.cpp
// revolverOpenByte; the live ones first, as many as its clip) drawn swung out in their parts, as in the hand, in place
// of their own entities (the first maxWorldRevolvers of them). The state is the gun's wherever it is
// (docs/vr-port/WEAPON_STATE.md).
void setupWorldRevolvers()
{
    int n    = 0;
    int kept = 0;
    for (int i = 0; i < cl_numvisedicts; i++)
    {
        entity_t* const         e        = cl_visedicts[i];
        const bool              numbered = e && e >= cl_entities && e < cl_entities + cl_max_edicts;
        const client::EntityVr* net      = numbered ? client::entityVr(static_cast<int>(e - cl_entities)) : nullptr;
        if (n < maxWorldRevolvers && net && net->ssgOpen && (net->ssgLoaded & 0x80) && e->model &&
            e->model->type == mod_alias && modelmeta::is(e->model, modelmeta::Id::VRevolver))
        {
            const int        bits = rvOpenBits(net->ssgLoaded, net->clip);
            view::ViewEntity gun;
            gun.ent       = *e;
            gun.visible   = true;
            gun.netEntity = static_cast<int>(e - cl_entities); // (drawn with its networked scale and offset, as it is)
            (void)revolverStep(rvWorld()[n], e->model, bits, 0.f);
            if (revolverParts(gun,
                              rvWorld()[n],
                              bits,
                              entities().rvWorldFrame[n],
                              entities().rvWorldCrane[n],
                              entities().rvWorldCyl[n],
                              entities().rvWorldShell[n],
                              -1))
            {
                rvWorldSource()[n] = e;
                if (vr_reload_debug.value >= 1 && developer.value && cl.time >= rvPrinted + 1.0)
                {
                    rvPrinted = cl.time;
                    Con_Printf("revolver: a heavy revolver not in a hand swung out (entity %d), chambers %d, drawn in its parts\n",
                               static_cast<int>(e - cl_entities),
                               net->ssgLoaded & 63);
                }
                n++;
                continue; // (not drawn itself)
            }
        }
        cl_visedicts[kept++] = e;
    }
    cl_numvisedicts = kept;
    for (int i = n; i < maxWorldRevolvers; i++)
    {
        entities().rvWorldFrame[i].visible = entities().rvWorldCrane[i].visible = entities().rvWorldCyl[i].visible = false;
        for (view::ViewEntity& sh : entities().rvWorldShell[i])
        {
            sh.visible = false;
        }
        rvWorldSource()[i] = nullptr;
    }
}

// wpnstate (his VR note vrtesthall_2026-12-02_17-38-07: "If I try to put shells into the embedded revolver's open
// cylinder, even if there are empty spots, it just doesn't work"): a hand holding a gun stuck in a body by its handle
// (STAT_QVR_EMBED*) has that gun's loading port, as a gun in the hand has its own (placeLoadPort): the server loads a
// round brought to it into that gun (QC vr_reload.qc VR_Reload_HeldFrame, through VR_PropFire's bracket). The revolver's
// port swings out with its crane as drawn (embeddedRevolverParts), a super shotgun's with its barrels lying open.
void embeddedLoadPorts()
{
    hands::State& s = hands::current();
    for (int hand = 0; hand < 2; hand++)
    {
        const int stat = cl.stats[hand == HAND_MAIN ? protocol::STAT_QVR_EMBEDMAIN : protocol::STAT_QVR_EMBEDOFF];
        const int num  = stat > 0 ? embedStatEnt(stat) : 0;
        if (s.loadPortValid[hand] || !embedStatHandle(stat) || num <= 0 || num >= cl_max_edicts)
        {
            continue;
        }
        const entity_t& e = cl_entities[num];
        if (!e.model || e.model->type != mod_alias)
        {
            continue;
        }
        float open = 0.f;
        if (modelmeta::is(e.model, modelmeta::Id::VRevolver))
        {
            open = rvEmbeddedSource()[hand] == &e ? rvEmbedded()[hand].swing : 0.f;
        }
        else if (const client::EntityVr* net = client::entityVr(num); net && net->ssgOpen)
        {
            open = CLAMP(0.f, vr_reload_ssg_open_angle.value, 80.f);
        }
        glm::vec3 at, axis, face;
        if (!view::modelLoadPort(e.model, open, at, axis, face))
        {
            continue;
        }
        view::ViewEntity gun;
        gun.ent               = e;
        gun.visible           = true;
        gun.netEntity         = num;
        s.loadPort[hand]      = view::modelPoint(gun, at);
        const glm::vec3 way   = view::modelPoint(gun, at + axis) - s.loadPort[hand];
        s.loadPortAxis[hand]  = glm::length(way) > 1e-4f ? glm::normalize(way) : glm::vec3{0.f};
        const glm::vec3 out   = view::modelPoint(gun, at + face) - s.loadPort[hand];
        s.loadPortFace[hand]  = glm::length(out) > 1e-4f ? glm::normalize(out) : glm::vec3{0.f};
        s.loadPortValid[hand] = true;
    }
}

// Whether `ve` is a super shotgun or a heavy revolver drawn in its parts this frame (setupSsgParts,
// setupRevolverParts): not drawn itself.
[[nodiscard]] bool drawnInParts(const view::ViewEntity& ve)
{
    for (int hand = 0; hand < 2; hand++)
    {
        if (&ve == &entities().weapon[hand])
        {
            return ssgHands()[hand].parts || rvHands()[hand].parts;
        }
    }
    for (int h = 0; h < HolsterCount; h++)
    {
        if (&ve == &entities().holster[h])
        {
            return ssgHolsters()[h].parts || rvHolsters()[h].parts;
        }
    }
    return false;
}

// vr_test_magslide: the slide of the magazine in the gun in that hand as drawn now, in the gun's own frame.
MagSlide::Mode magProbeMode = MagSlide::Mode::None;
float          magProbeLast = 0.f;
void           magSlideProbe()
{
    const int               hand  = vr_test_magslide.value == 2.f ? HAND_OFF : HAND_MAIN;
    const view::ViewEntity& gun   = entities().weapon[hand];
    const MagMount* const   mount = magMountFor(gun.ent.model);
    const MagSlide::Mode    mode  = magSlides()[hand].mode;
    Cvar_SetValueQuick(&vr_test_magslide_mode,
                       mode == MagSlide::Mode::Seat  ? 1.f
                       : mode == MagSlide::Mode::Out ? 2.f
                                                     : 0.f);
    if (!mount || !gun.visible)
    {
        magProbeMode = MagSlide::Mode::None;
        return;
    }
    // (A seat's last frame is the one drawn home with the slide over; out, its last one still sliding.)
    const bool              measuring = mode != MagSlide::Mode::None || magProbeMode == MagSlide::Mode::Seat;
    const view::ViewEntity& mag       = mode == MagSlide::Mode::Out ? entities().magOut[hand] : entities().mag[hand];
    if (!measuring || !mag.visible)
    {
        magProbeMode = mode;
        return;
    }
    const view::ModelSpace gunSpace{gun};
    const glm::vec3        home  = gunSpace.point(mount->seat);
    const glm::vec3        way   = gunSpace.point(mount->seat + magOutAxis(*mount)) - home;
    const float            unit  = glm::length(way);
    const glm::vec3        axis  = way / unit;
    const glm::vec3        from  = view::modelPoint(mag, mount->seat) - home;
    const float            along = glm::dot(from, axis);
    const float            off   = glm::length(from - axis * along);
    if (mode != MagSlide::Mode::None && magProbeMode != mode)
    {
        const bool pistol = mount->kind == 3;
        Cvar_SetValueQuick(&vr_test_magslide_frames, 0.f);
        Cvar_SetValueQuick(&vr_test_magslide_first, along);
        Cvar_SetValueQuick(&vr_test_magslide_off, 0.f);
        Cvar_SetValueQuick(&vr_test_magslide_step, 0.f);
        Cvar_SetValueQuick(&vr_test_magslide_full,
                           unit * (pistol ? vr_nailpistol_mag_travel.value : vr_reload_mag_seat_travel.value));
        magProbeLast = along;
    }
    Cvar_SetValueQuick(&vr_test_magslide_frames, vr_test_magslide_frames.value + 1.f);
    Cvar_SetValueQuick(&vr_test_magslide_last, along);
    Cvar_SetValueQuick(&vr_test_magslide_off, za::max(vr_test_magslide_off.value, off));
    Cvar_SetValueQuick(&vr_test_magslide_step, za::max(vr_test_magslide_step.value, glm::abs(along - magProbeLast)));
    const glm::vec3 middle = view::modelPoint(mag, magShapeCentre(*mount));
    Cvar_SetValueQuick(&vr_test_magslide_x, middle.x);
    Cvar_SetValueQuick(&vr_test_magslide_y, middle.y);
    Cvar_SetValueQuick(&vr_test_magslide_z, middle.z);
    magProbeLast = along;
    magProbeMode = mode;
}

// The magazines in the guns in the hands (as setupMagazines): placed right after the guns (a hand holding one wraps
// it), and again with the rest. A held gun's magazine as `look` has it (in, sliding home or out: its slide `st`
// stepped), the one sliding out and its well, in `mag`, `magOut`, `well`.
void heldMagazines(const view::ViewEntity& gun,
                   const VrGunLook&        look,
                   MagSlide&               st,
                   view::ViewEntity&       mag,
                   view::ViewEntity&       magOut,
                   view::ViewEntity&       well)
{
    const bool on = look.has(VrGunLook::magsShownBit);
    // (No clips at all, flat-screen play's Reloading off: drawn full.)
    const int             clip  = look.has(VrGunLook::clipFullBit) ? 2 : look.clip;
    const MagMount* const mount = magMountFor(gun.ent.model);
    const float           slide = mount ? magSlideTravel(st, *mount) : 0.f;
    const bool            out   = st.mode == MagSlide::Mode::Out;
    setMagazine(mag, gun, on && !(look.flags & weaponFlagNoMag), false, clip, out ? 0.f : slide);
    setMagazine(magOut, gun, on && out, false, st.rounds, out ? slide : 0.f);
    setMagazine(well, gun, on, true);
}

struct HeldMagDebug
{
    bool            valid[2]{false, false};
    const qmodel_t* gun[2]{nullptr, nullptr};
    const qmodel_t* mag[2]{nullptr, nullptr};
    bool            magVis[2]{false, false};
    bool            noMag[2]{false, false};
};
HeldMagDebug heldMagDebug; // seat-shared: a debug print's latch (vr_flat_reload_debug)

void setupHeldMagazines()
{
    for (int hand = 0; hand < 2; hand++)
    {
        const view::ViewEntity& gun  = entities().weapon[hand];
        const VrGunLook         look = view::ownGunLook(hand);
        magSlideStep(hand, gun.ent.model);
        heldMagazines(gun, look, magSlides()[hand], entities().mag[hand], entities().magOut[hand], entities().well[hand]);
        if (vr_flat_reload_debug.value != 0.f && developer.value)
        {
            const qmodel_t* const gModel = gun.visible ? gun.ent.model : nullptr;
            const qmodel_t* const mModel = entities().mag[hand].visible ? entities().mag[hand].ent.model : nullptr;
            const bool            mVis   = entities().mag[hand].visible;
            const bool            noMag  = (look.flags & weaponFlagNoMag) != 0;
            if (!heldMagDebug.valid[hand] || heldMagDebug.gun[hand] != gModel || heldMagDebug.mag[hand] != mModel ||
                heldMagDebug.magVis[hand] != mVis || heldMagDebug.noMag[hand] != noMag)
            {
                heldMagDebug.valid[hand]  = true;
                heldMagDebug.gun[hand]    = gModel;
                heldMagDebug.mag[hand]    = mModel;
                heldMagDebug.magVis[hand] = mVis;
                heldMagDebug.noMag[hand]  = noMag;
                Con_Printf("flatmag: hand %d weapon %s mag %s (visible %d, nomag %d)\n",
                           hand,
                           gModel ? gModel->name : "none",
                           mModel ? mModel->name : "none",
                           mVis ? 1 : 0,
                           noMag ? 1 : 0);
            }
        }
        else
        {
            heldMagDebug.valid[hand] = false;
        }
    }
}

// The hands' attachments as drawn last frame (view::drawnAttachment).
struct AttachDrawn
{
    bool      valid{false};
    glm::vec3 mount{0.f};
    glm::vec3 tip{0.f};
};
struct AttachDrawnPair
{
    AttachDrawn hand[2];
};
// split17: the seat's (seat::Part::AttachDrawn): its hands as it drew them
[[nodiscard]] AttachDrawn (&attachDrawn())[2]
{
    return qvr::seat::part<AttachDrawnPair>(qvr::seat::current(), qvr::seat::Part::AttachDrawn).hand;
}

// Every attachment drawn last frame (vr_attach_report: the multiplayer test's, mp_test.py attach): where (yours in a hand
// or holster, a lying gun's, another player's held or holstered), whose (his entity; a lying gun's own), which kind.
struct AttachSeen
{
    const char*     where{""};
    int             ent{0};
    int             kind{0};
    const qmodel_t* gun{nullptr};
    glm::vec3       at{0.f};
    // (holsterattach) Units between its drawn mount and the gun's mount as the gun is drawn: on its open barrels' part,
    // else on the gun (a lying super shotgun's turned down `deg` with its barrels); -1 none measured.
    float gap{-1.f};
    int   frame{0}; // (propguns3) the gun's entity frame as drawn
};
struct AttachSeenList
{
    AttachSeen list[96]; // (bayomounts: the mounts' too)
    int        count{0};
    int        frame{-1};
};
// split21: the seat's (seat::Part::AttachSeen): with two seats drawn in one frame, seat 2's hands were listed as
// "yours" in seat 1's report; vr_attach_report prints the seat it runs as's
[[nodiscard]] AttachSeenList& attachSeen()
{
    return qvr::seat::part<AttachSeenList>(qvr::seat::current(), qvr::seat::Part::AttachSeen);
}

void noteAttachSeen(const char*                  where,
                    int                          ent,
                    int                          kind,
                    const qvr::view::ViewEntity& out,
                    const qvr::view::ViewEntity& gun,
                    const qvr::view::ViewEntity* barrels = nullptr,
                    float                        deg     = 0.f)
{
    if (!out.visible)
    {
        return;
    }
    if (attachSeen().frame != host_framecount)
    {
        attachSeen().count = 0;
        attachSeen().frame = host_framecount;
    }
    if (attachSeen().count < static_cast<int>(sizeof(attachSeen().list) / sizeof(attachSeen().list[0])))
    {
        AttachSeen& a = attachSeen().list[attachSeen().count++];
        a = AttachSeen{where, ent, kind, gun.ent.model, glm::vec3{out.ent.origin[0], out.ent.origin[1], out.ent.origin[2]}};
        a.frame                 = gun.ent.frame;
        const int          slot = gun.ent.model ? qvr::weapons::slotForModel(gun.ent.model) : -1;
        qvr::attach::Mount m    = qvr::attach::mount(slot, kind);
        if (where && !ZA_STRNCMP(where, "rail", 4))
        {
            (void)qvr::attach::railMount(gun.ent.model, m); // (propguns2: the bayonet's mount, on its own point)
        }
        if (m.fits)
        {
            glm::vec3 want = qvr::view::modelPoint(barrels && barrels->visible ? *barrels : gun, m.pos);
            if (!barrels && deg > 0.f)
            {
                want = ssgTurnWorld(gun, want, deg);
            }
            a.gap = glm::distance(qvr::view::modelPoint(out, glm::vec3{0.f}), want);
        }
    }
}

// (bayomounts) The bayonet's mount on every other gun drawn in the world that a bayonet fits: lying (dropped, thrown, stuck),
// held by an armed monster, a map's pickup (attach::railMount: g_shot0, g_shot, ...): the nearest maxWorldRails within
// vr_attach_mount_dist of the view. Yours and another player's are placed with their guns (setupAttachments, drawGunParts).
void setupWorldRails()
{
    struct Near
    {
        const entity_t* e;
        float           dist;
    };
    Near            nearest[maxWorldRails]{};
    int             count = 0;
    const glm::vec3 eye   = geom::vec(r_refdef.vieworg);
    const float     reach = vr_attach_mount_dist.value;
    attach::Mount   m;
    for (int i = 0; i < cl_numvisedicts; i++)
    {
        const entity_t* e = cl_visedicts[i];
        if (!e || !e->model || e->model->type != mod_alias || view::find(e) || e == &cl_entities[cl.viewentity] ||
            !attach::railMount(e->model, m))
        {
            continue;
        }
        const float d = glm::distance(geom::vec(e->origin), eye);
        if (d > reach || (count == maxWorldRails && d >= nearest[maxWorldRails - 1].dist))
        {
            continue;
        }
        int at = count < maxWorldRails ? count++ : maxWorldRails - 1;
        while (at > 0 && nearest[at - 1].dist > d)
        {
            nearest[at] = nearest[at - 1];
            at--;
        }
        nearest[at] = {e, d};
    }
    for (int i = 0; i < maxWorldRails; i++)
    {
        view::ViewEntity& out = entities().worldRail[i];
        out.visible           = false;
        if (i >= count)
        {
            continue;
        }
        const entity_t*         e        = nearest[i].e;
        const bool              numbered = e >= cl_entities && e < cl_entities + cl_max_edicts;
        const client::EntityVr* net      = numbered ? client::entityVr(static_cast<int>(e - cl_entities)) : nullptr;
        view::ViewEntity        gun;
        gun.ent       = *e;
        gun.visible   = true;
        gun.netEntity = numbered ? static_cast<int>(e - cl_entities) : 0;
        // (propguns2: a super shotgun lying open carries its mount down with its barrels, as its bayonet)
        const float open = worldSsgOpen(net, e->model);
        (void)view::placeRail(out, gun, net ? attach::kindOfUid(net->weaponUid) : attach::None, -1, open);
        noteAttachSeen("rail_world", gun.netEntity, 0, out, gun, nullptr, open);
    }
}

// Every frame, after the guns are placed: their magazines (immersive reloading: the server's mode, the guns' flags; a
// lying gun's U_QVR_NOMAG); with Show Load Points, a held magazine's reference point and radius (orange).
// Every frame, after the guns are placed (before the open super shotgun hides its gun for its parts): the guns'
// attachments (vr_attach.hpp): your hands' (by their ids' kinds; Weapon Offsets > Attachments shows the edited one's),
// your holsters', the lying guns' (dropped, thrown, stuck in a body). Another player's: drawGunParts.
[[gnu::noinline]] void setupAttachments()
{
    for (int hand = 0; hand < 2; hand++)
    {
        const int                     preview = menu::attachPreview(hand);
        const int                     kind    = preview != attach::None ? preview : view::ownGunLook(hand).attach;
        const attach::KindInfo* const info    = attach::info(kind);
        AttachDrawn&                  d       = attachDrawn()[hand];
        d.valid = view::placeAttachment(entities().attach[hand], entities().weapon[hand], kind, hand) && info;
        (void)view::placeRail(entities().rail[hand], entities().weapon[hand], kind, hand);
        noteAttachSeen(hand == HAND_MAIN ? "rail_hand_main" : "rail_hand_off",
                       cl.viewentity,
                       0,
                       entities().rail[hand],
                       entities().weapon[hand]);
        if (d.valid)
        {
            d.mount = modelPoint(entities().attach[hand], glm::vec3{0.f});
            d.tip   = modelPoint(entities().attach[hand], info->tip);
            noteAttachSeen(hand == HAND_MAIN ? "hand_main" : "hand_off",
                           cl.viewentity,
                           kind,
                           entities().attach[hand],
                           entities().weapon[hand],
                           ssgHands()[hand].parts ? &entities().ssgBarrels[hand] : nullptr);
        }
        if (hand == HAND_MAIN && vr_attach_probe.value)
        {
            // (the tests: the drawn bayonet's tip beside the server's, QC vr_attach_test.qc)
            Cvar_SetValueQuick(&vr_attach_probe_drawn, d.valid ? 1.f : 0.f);
            Cvar_SetValueQuick(&vr_attach_probe_x, d.tip.x);
            Cvar_SetValueQuick(&vr_attach_probe_y, d.tip.y);
            Cvar_SetValueQuick(&vr_attach_probe_z, d.tip.z);
        }
        // (flatattachanim: an attachment just put on by the flat Attach key drawn sliding along its blade into its
        // mount; attachDrawn above keeps the mount itself)
        if (const float along = d.valid ? flatattach::slideAlong(hand) : 0.f;
            along > 0.f && glm::length(d.tip - d.mount) > 1e-3f)
        {
            const glm::vec3 slide = glm::normalize(d.tip - d.mount) * along;
            for (int i = 0; i < 3; i++)
            {
                entities().attach[hand].ent.origin[i] += slide[i];
            }
        }
    }
    for (int h = 0; h < HolsterCount; h++)
    {
        // (holsterattach: an open super shotgun's, carried down with its barrels as setupSsgParts drew them, just before)
        const int  kind = attach::kindOfUid(holsterStat(h, protocol::STAT_QVR_HOLSTERWEAPONUID0));
        const bool open = ssgHolsters()[h].parts && entities().holsterSsgBarrels[h].visible;
        (void)view::placeAttachment(entities().holsterAttach[h],
                                    entities().holster[h],
                                    kind,
                                    -1,
                                    open ? ssgHolsters()[h].angle : 0.f);
        noteAttachSeen("holster",
                       cl.viewentity,
                       kind,
                       entities().holsterAttach[h],
                       entities().holster[h],
                       open ? &entities().holsterSsgBarrels[h] : nullptr);
        (void)view::placeRail(entities().holsterRail[h], entities().holster[h], kind, -1, open ? ssgHolsters()[h].angle : 0.f);
        noteAttachSeen("rail_holster",
                       cl.viewentity,
                       0,
                       entities().holsterRail[h],
                       entities().holster[h],
                       open ? &entities().holsterSsgBarrels[h] : nullptr);
    }
    setupWorldRails();
    for (int i = 0; i < maxWorldWeapons; i++)
    {
        const entity_t*         e         = worldWeaponsNear()[i];
        const bool              numbered  = e && e >= cl_entities && e < cl_entities + cl_max_edicts;
        const client::EntityVr* net       = numbered ? client::entityVr(static_cast<int>(e - cl_entities)) : nullptr;
        const int               kind      = net ? attach::kindOfUid(net->weaponUid) : attach::None;
        entities().worldAttach[i].visible = false;
        if (kind == attach::None)
        {
            continue;
        }
        view::ViewEntity gun;
        gun.ent       = *e;
        gun.visible   = true;
        gun.netEntity = static_cast<int>(e - cl_entities);
        // (holsterattach: a super shotgun lying open, drawn so by setupWorldSsgs: carried down with its barrels)
        const float open = worldSsgOpen(net, e->model);
        (void)view::placeAttachment(entities().worldAttach[i], gun, kind, -1, open);
        noteAttachSeen("lying", gun.netEntity, kind, entities().worldAttach[i], gun, nullptr, open);
    }
}

[[gnu::noinline]] void setupMagazines()
{
    const bool on = magazinesShown();
    if (on && vr_reload_show_ports.value)
    {
        for (int hand = 0; hand < 2; hand++)
        {
            glm::vec3 ref;
            float     radius = 0.f;
            if (view::heldRoundRef(hand, ref, &radius) && radius >= 0.f)
            {
                lines::point(ref, 0.5f, glm::vec4{1.f, 0.6f, 0.1f, 0.9f});
                lines::point(ref, 2.f * radius, glm::vec4{1.f, 0.5f, 0.1f, 0.3f});
            }
        }
    }
    setupHeldMagazines();
    if (vr_test_magslide.value != 0.f)
    {
        magSlideProbe();
    }
    for (int h = 0; h < HolsterCount; h++)
    {
        const int flags = holsterStat(h, protocol::STAT_QVR_HOLSTERWEAPONFLAGS0);
        setMagazine(entities().holsterMag[h],
                    entities().holster[h],
                    on && !(flags & weaponFlagNoMag),
                    false,
                    holsterStat(h, protocol::STAT_QVR_HOLSTERWEAPONCLIP0));
        setMagazine(entities().holsterWell[h], entities().holster[h], on, true);
    }
    // (and at once when cl.time went back, a new map: the last map's later time held the print off for that long, so a
    // batched run of worldparts_test.sh read "34 screens and 0 magazines"; the screens' print already did this)
    const bool printMags = vr_reload_debug.value >= 1 && developer.value &&
                           (cl.time >= worldMagPrinted + 1.0 || cl.time < worldMagPrinted);
    if (printMags)
    {
        worldMagPrinted = cl.time;
    }
    for (int i = 0; i < maxWorldWeapons; i++)
    {
        const entity_t*         e        = worldWeaponsNear()[i];
        const bool              numbered = e && e >= cl_entities && e < cl_entities + cl_max_edicts;
        const client::EntityVr* net      = numbered ? client::entityVr(static_cast<int>(e - cl_entities)) : nullptr;
        if (!e || !on)
        {
            entities().worldMag[i].visible = entities().worldWell[i].visible = false;
            continue;
        }
        view::ViewEntity gun;
        gun.ent     = *e;
        gun.visible = true;
        gun.netEntity = static_cast<int>(e - cl_entities); // (its model_offset: a map's spinning pickup; the magazine too)
        setMagazine(entities().worldMag[i], gun, !(net && net->noMag));
        setMagazine(entities().worldWell[i], gun, true, true);
        const MagMount* mount = magMountFor(e->model);
        if (mount && entities().worldMag[i].visible && printMags)
        {
            // Its magazine's seat as the renderer draws it (the magazine's entity) against the gun's own (the world
            // entity: its networked offset; the author's note e1m1_2026-10-07_22-39-10, a spinning pickup's came off).
            const glm::vec3 zero{0.f};
            const auto      drawn = [&](const entity_t& ent)
            {
                float m[16];
                render::entityMatrix(ent, false, ENTSCALE_DEFAULT, zero, m);
                const auto*     hdr = static_cast<const aliashdr_t*>(Mod_Extradata(ent.model));
                const glm::vec3 v{(mount->seat.x - hdr->scale_origin[0]) / hdr->scale[0],
                                  (mount->seat.y - hdr->scale_origin[1]) / hdr->scale[1],
                                  (mount->seat.z - hdr->scale_origin[2]) / hdr->scale[2]};
                return glm::vec3{m[0] * v.x + m[4] * v.y + m[8] * v.z + m[12],
                                 m[1] * v.x + m[5] * v.y + m[9] * v.z + m[13],
                                 m[2] * v.x + m[6] * v.y + m[10] * v.z + m[14]};
            };
            Con_Printf("reload: a lying %s's magazine (entity %d%s): its seat drawn %.2f units off the gun's\n",
                       e->model->name,
                       gun.netEntity,
                       net && net->spin ? ", spinning" : "",
                       glm::distance(drawn(entities().worldMag[i].ent), drawn(*e)));
        }
    }
}

// The renderer's frame blending of an alias entity (the firing animation's), from one entity to another.
void copyLerp(entity_t& to, const entity_t& from)
{
    to.lerpflags      = from.lerpflags;
    to.lerpstart      = from.lerpstart;
    to.lerptime       = from.lerptime;
    to.lerpfinish     = from.lerpfinish;
    to.animlerpfinish = from.animlerpfinish;
    to.previouspose   = from.previouspose;
    to.currentpose    = from.currentpose;
    to.movelerpstart  = from.movelerpstart;
    to.movelerpfinish = from.movelerpfinish;
    for (int i = 0; i < 3; i++)
    {
        to.previousorigin[i] = from.previousorigin[i];
        to.currentorigin[i]  = from.currentorigin[i];
        to.previousangles[i] = from.previousangles[i];
        to.currentangles[i]  = from.currentangles[i];
    }
}

// A part of the gun `gun` drawn as the gun (made in its model space): a copy of its entity (place, turn, mirroring,
// frame, blending, light, Scale and offsets: vr_weapons.cpp makeModelTransform) with `model`, moved `back` model units
// along the gun's -x. lastModel: the gun's model, whose copy it is (setupPumps).
void setGunPart(view::ViewEntity& part, const view::ViewEntity& gun, qmodel_t* model, float back)
{
    // Drawn at the gun's firing frames: their baked kick taken out as the gun's is (else the gun lurched in the hand
    // mid-stroke, against the programmatic recoil: archive/ROUND23.md, "Starter shotgun: the auto pump's pieces kicked").
    kickcancel::preparePart(model, gun.ent.model);
    part           = gun;
    part.ent.model = model;
    part.lastModel = gun.ent.model;
    // (The Scale applies about each model's own header origin: the same here, but as setMagazine does.)
    const view::ModelSpace gunSpace{gun};
    const glm::vec3        gunOrigin = gunSpace.point(glm::vec3{0.f});
    const glm::vec3        corner    = gunOrigin - view::modelPoint(part, glm::vec3{0.f});
    const glm::vec3 slide = back != 0.f ? gunSpace.point(glm::vec3{-back, 0.f, 0.f}) - gunOrigin : glm::vec3{0.f};
    for (int i = 0; i < 3; i++)
    {
        part.ent.origin[i] += corner[i] + slide[i];
    }
}

// Every frame, after the guns are placed: the shotgun's auto pump (vr_autopump.cpp). While a hand's shotgun's fore-end
// is off its rest (a stroke after a shot; vr_autopump_hold), the gun is drawn as the gun without it
// (progs/vr_pumpbody_on_v_shot.mdl, in its place) and the fore-end (progs/vr_pump_on_v_shot.mdl) slid back; the gun's
// own entity is not drawn then (drawnAsPump). The renderer moves an entity's frame blending on as it draws it: the
// body's, copied from the gun's, is copied back to the gun's each frame (the anchors read it: the hands, the muzzle).
// Not for a shotgun model other than Quake VR's (a mod's: other frames or header).
// The shotgun `gun` drawn as its auto pump's two parts, its fore-end `back` model units back (setupPumps: yours; drawGunParts:
// another player's, mpopen): `body` and `pump` placed (and the gun's frame blending kept from the body's last frame: the
// renderer moves the body's on, not the hidden gun's); false (both hidden) if it is not stroking or not Quake VR's shotgun.
[[nodiscard]] bool posePump(view::ViewEntity& gun, float back, view::ViewEntity& body, view::ViewEntity& pump)
{
    const bool shotgun = gun.visible && gun.ent.model && gun.ent.model->type == mod_alias &&
                         modelmeta::get(gun.ent.model).is(modelmeta::Id::VShot);
    if (body.visible && body.lastModel == gun.ent.model)
    {
        copyLerp(gun.ent, body.ent);
    }
    qmodel_t* const bodyModel = shotgun && back > 0.f ? viewModel(pumpBodyModelName) : nullptr;
    qmodel_t* const pumpModel = bodyModel ? viewModel(pumpModelName) : nullptr;
    bool            fits      = bodyModel && pumpModel && bodyModel->type == mod_alias && pumpModel->type == mod_alias;
    if (fits)
    {
        const auto* g = static_cast<const aliashdr_t*>(Mod_Extradata(gun.ent.model));
        for (qmodel_t* m : {bodyModel, pumpModel})
        {
            const auto* h = static_cast<const aliashdr_t*>(Mod_Extradata(m));
            fits          = fits && h->numframes == g->numframes && h->numposes == g->numposes &&
                            VectorCompare(h->scale, g->scale) && VectorCompare(h->scale_origin, g->scale_origin);
        }
    }
    if (!fits)
    {
        body.visible = pump.visible = false;
        return false;
    }
    setGunPart(body, gun, bodyModel, 0.f);
    setGunPart(pump, gun, pumpModel, back);
    return true;
}

void setupPumps()
{
    bool  isShotgun[2]{};
    float where[2][3]{};
    for (int hand = 0; hand < 2; hand++)
    {
        view::ViewEntity& gun     = entities().weapon[hand];
        view::ViewEntity& body    = entities().pumpBody[hand];
        view::ViewEntity& pump    = entities().pump[hand];
        const bool        shotgun = gun.visible && gun.ent.model && gun.ent.model->type == mod_alias &&
                                    modelmeta::get(gun.ent.model).is(modelmeta::Id::VShot);
        isShotgun[hand]           = shotgun;
        if (shotgun)
        {
            const glm::vec3 p = view::modelPoint(gun, glm::vec3{24.f, 0.f, 3.f}); // (the fore-end's middle)
            where[hand][0]    = p.x;
            where[hand][1]    = p.y;
            where[hand][2]    = p.z;
        }
        const float back = shotgun ? autopump::travel(hand) : 0.f;
        if (!posePump(gun, back, body, pump))
        {
            continue;
        }
        if (vr_debug_weaponfx.value >= 2.f)
        {
            Con_Printf("autopump hand %d t %.3f travel %.3f\n", hand, cl.time, back);
        }
        // vr_debug_weaponfx 4: what is drawn in the gun's place, as weaponfx's "recoiltrack" line has the gun (its body
        // as drawn against its rest pose, cm).
        glm::vec3 now, rest;
        float     worst = 0.f;
        if (vr_debug_weaponfx.value == 4.f && hand == HAND_MAIN && kickcancel::drawnBody(body.ent, now, rest, worst))
        {
            const view::ModelSpace space{body};
            Con_Printf("recoiltrack part t %.5f frame %d resid %.3f cm worst %.3f u\n",
                       cl.time,
                       body.ent.frame,
                       glm::distance(space.point(now), space.point(rest)) * 100.f / units::metresToUnits(),
                       worst);
        }
    }
    autopump::frame(isShotgun, where);
}

// The gun entity of a hand whose shotgun is drawn as its auto pump's two parts (setupPumps).
[[nodiscard]] bool drawnAsPump(const view::ViewEntity& ve)
{
    for (int hand = 0; hand < 2; hand++)
    {
        if (&ve == &entities().weapon[hand] && entities().pumpBody[hand].visible)
        {
            return true;
        }
    }
    return false;
}

// The ammo pouch (immersive reloading, vr_reload_mode 3; docs/vr-port/RELOAD.md): vrpouch_ammo.mdl (make_ammo_pouch.py:
// as vrpouch.mdl, +x out of the body, its back at the origin) on the front of the belt between the hip holsters, facing
// the belly's surface there (straight forward without the body), turned by vr_ammo_pouch_pitch/yaw/roll about where the
// hand reaches for it, scaled by vr_ammo_pouch_scale about its back. Its frame is its leather's shape for what it gives
// (ammoPouchFrame); what it holds is drawn on its own (setupAmmoPouchItems); lit up while a hand is at it.
[[nodiscard]] int ammoPouchFrame()
{
    // (ammomags: a pouch in halves stretched by both halves' rounds)
    return pouchitems::frameFor(cl.stats[protocol::STAT_QVR_POUCHKIND] & 7,
                                cl.stats[protocol::STAT_QVR_POUCHCOUNT] +
                                    (cl.stats[protocol::STAT_QVR_POUCHKIND2] != 0 ? cl.stats[protocol::STAT_QVR_POUCHCOUNT2]
                                                                                  : 0));
}

// What the ammo pouch holds (vr_pouchitems.cpp: what it gives, STAT_QVR_POUCHKIND, its 8 the lava nails', plasma, the
// multi-rockets' or multi-grenades' skin; how much is left, STAT_QVR_POUCHCOUNT): each round its own entity, its held
// model at its held size times the pouch's scale, swayed by the pouch's wobble, lit as the pouch. Placed whenever the
// pouch is (pouch reloading finds the magazines drawn: ammoPouchMags), drawn when it is.
void setupAmmoPouchItems(const view::ViewEntity& pouch, bool placed)
{
    ammoPouchItems() = posePouchItemsIn(pouch,
                                        placed,
                                        cl.stats[protocol::STAT_QVR_POUCHKIND],
                                        cl.stats[protocol::STAT_QVR_POUCHCOUNT],
                                        cl.stats[protocol::STAT_QVR_POUCHKIND2],
                                        cl.stats[protocol::STAT_QVR_POUCHCOUNT2],
                                        entities().ammoPouchItem);
}

} // namespace

// The rounds in an ammo pouch (yours: setupAmmoPouchItems; another player's on his copy, syncfix2: view::posePouchItems)
// -> how many placed.
int posePouchItemsIn(const view::ViewEntity& pouch,
                     bool                    placed,
                     int                     kind,
                     int                     count,
                     int                     kind2,
                     int                     count2,
                     view::ViewEntity (&out)[pouchitems::most])
{
    pouchitems::Item items[pouchitems::most];
    // (ammomags: `kind2` nonzero, the pouch in halves: `kind` on its right, `kind2` on its left.)
    const int n = placed && pouch.ent.model
                      ? pouchitems::posed(kind & 23, (kind & 8) != 0, count, items, kind2 & 23, (kind2 & 8) != 0, kind2 != 0 ? count2 : -1)
                      : 0;
    for (int j = 0; j < pouchitems::most; j++)
    {
        view::ViewEntity& ve = out[j];
        if (j >= n)
        {
            ve.visible = false;
            continue;
        }
        const pouchitems::Item& it = items[j];
        const glm::vec3         o  = modelPoint(pouch, it.at);
        const glm::vec3         ax = modelPoint(pouch, it.at + it.axes[0]) - o;
        const glm::vec3         az = modelPoint(pouch, it.at + it.axes[2]) - o;
        const float             k  = glm::length(az); // world units a pouch unit
        place(ve,
              it.model,
              o,
              aliasAngles(glm::normalize(ax), glm::normalize(az)),
              it.rounds >= 0 ? magFrame(it.model, it.rounds) : 0,
              false);
        ve.visible       = pouch.visible;
        ve.ent.skinnum   = it.skin;
        ve.scale         = glm::vec3{k * it.share}; // (its held size on top: vr_props.cpp drawnSize)
        ve.lightMultiply = pouch.lightMultiply;
        ve.lightMod      = pouch.lightMod;
    }
    return n;
}

namespace
{

// Flat play's procedural reload locked at a key pose with a pair in the free hand (vr_flat_prl_lock: prlfix): the pair
// drawn in it as a real take's sat (the server gives none: nothing is taken or loaded).
// seat-shared: by seat, the host_framecount each seat's lock item was last placed on its hand (placePrlItem)
int prlItemFrame[MAX_SPLITSEATS] = {-1, -1, -1, -1};

// (reloadstudio2: placed on the hand as drawn by setupHand, before the hand's grasp, placePrlItem; hidden here otherwise.)
void setupPrlPair(const hands::State& s)
{
    (void)s;
    view::ViewEntity& ve   = entities().prlPair;
    int               hand = HAND_OFF;
    float             size = 1.f;
    if (!flatprocreload::lockPair(hand, size) ||
        prlItemFrame[CLAMP(0, CL_SeatIndex(), MAX_SPLITSEATS - 1)] != host_framecount)
    {
        ve.visible = false;
    }
}

} // namespace

// The lock's item placed on `hand` as drawn (setupHand, before the hand's grasp, so it wraps it as a real reload's hand
// wraps the item the server gave it; reloadstudio2): as a real take's sat in the hand (the server gives none: nothing
// is taken or loaded). False: no item in that hand.
bool placePrlItem(int hand, const glm::vec3& pos, const glm::vec3& rot)
{
    view::ViewEntity& ve       = entities().prlPair;
    int               lockHand = HAND_OFF;
    float             size     = 1.f;
    qmodel_t* const   model    = flatprocreload::lockPair(lockHand, size) && lockHand == hand
                                     ? view::viewModel(flatprocreload::lockItemModel())
                                     : nullptr;
    if (!model)
    {
        return false;
    }
    glm::mat3       axes;
    const glm::vec3 at = flatprocreload::lockPairPlace(pos, rot, axes);
    place(ve, model, at, aliasAngles(axes[0], axes[2]), 0, false);
    ve.ent.skinnum = flatprocreload::lockItemSkin(); // (reloadmuzzle: the revolver's blue slugs)
    ve.ent.frame   = 0;
    ve.scale       = glm::vec3{CLAMP(0.25f, size, 4.f)};
    ve.visible     = true;
    prlItemFrame[CLAMP(0, CL_SeatIndex(), MAX_SPLITSEATS - 1)] = host_framecount;
    return true;
}

namespace
{

[[gnu::noinline]] void setupAmmoPouch(const hands::State& s)
{
    view::ViewEntity& ve = entities().ammoPouch;
    // (Placed even when not drawn, vr_ammo_pouch_show 0: it still works where it is, pouch reloading too.)
    qmodel_t* const model = body::ammoPouchEnabled() && !body::gearHiddenForDeath()
                                ? viewModel("progs/vrpouch_ammo.mdl")
                                : nullptr;
    ammoPouchPlaced()     = false;
    if (!model)
    {
        ve.visible = false;
        setupAmmoPouchItems(ve, false);
        return;
    }
    body::HolsterPlate plate;
    const glm::vec3    pos = body::ammoPouchPosition(s, &plate);
    glm::vec3          fwd, right, up;
    hands::angleVectors({0.f, body::gearYaw(s), 0.f}, fwd, right, up);
    glm::vec3 out       = plate.out != glm::vec3{0.f} ? plate.out : fwd;
    glm::vec3 surfaceUp = plate.out != glm::vec3{0.f} ? plate.up : up;
    glm::vec3 outwards  = right;
    glm::vec3 at = pos + body::drawnGearRide(s); // (flat-screen play: on the drawn belt by the holster bob sliders)
    if (vr_body_debug.value >= 2.f)
    {
        const glm::mat3 turn = bodyPreviewTurn();
        at                   = bodyPreviewPoint(s, pos);
        out                  = turn * out;
        surfaceUp            = turn * surfaceUp;
        outwards             = turn * outwards;
    }
    HolsterFrame frame     = holsterFrame(out, surfaceUp, outwards);
    const float  clearance = plate.out != glm::vec3{0.f} ? CLAMP(0.f, plate.clearance, 4.f) : 0.f;
    HolsterPose  pose{at - frame.out * clearance, aliasAngles(frame.out, frame.up), at, glm::vec3{0.f}};
    turnHolster(pose,
                at,
                frame,
                glm::vec3{vr_ammo_pouch_pitch.value, vr_ammo_pouch_yaw.value, vr_ammo_pouch_roll.value} +
                    glm::vec3{vr_ammo_pouch_crouch_pitch.value,
                              vr_ammo_pouch_crouch_yaw.value,
                              vr_ammo_pouch_crouch_roll.value} *
                        avatar::crouchPoseShare(s) + // (crouched: its crouched turn on top; seated, the seated layout's)
                    (qvr::seated::active() ? glm::vec3{vr_ammo_pouch_seated_pitch.value,
                                                       vr_ammo_pouch_seated_yaw.value,
                                                       vr_ammo_pouch_seated_roll.value}
                                           : glm::vec3{0.f}) +
                    flatprocreload::pouchTurn()); // (flat-screen play's own: vr_flat_ammo_pouch_pitch/yaw/roll; 0 otherwise)
    if (vr_body_debug.value < 2.f)
    {
        zones::publish(zones::ZoneAmmoPouch, pos, frame.out, frame.side, frame.up, pose.slotPos, false);
    }
    place(ve, model, pose.slotPos, pose.slotAngles, ammoPouchFrame(), false);
    ve.ent.skinnum = 0;
    ve.scale       = glm::vec3{
        CLAMP(0.25f, flatprocreload::pouchScale(vr_ammo_pouch_scale.value), 4.f) * zones::size(zones::ZoneAmmoPouch)};
    ammoPouchPlaced() = true;
    {
        // Its wobble's spring, driven by how it moves (its back's middle, its axes, world units a pouch unit).
        const glm::vec3 o  = modelPoint(ve, glm::vec3{0.f});
        const glm::vec3 ax = modelPoint(ve, glm::vec3{1.f, 0.f, 0.f}) - o;
        const glm::vec3 ay = modelPoint(ve, glm::vec3{0.f, 1.f, 0.f}) - o;
        const glm::vec3 az = modelPoint(ve, glm::vec3{0.f, 0.f, 1.f}) - o;
        // (Flat-screen play: driven as the pouch moves in the world, its ride on the drawn view's bob left out: with
        // the holster bob sliders at 0 the rounds don't shake with the bob either. body::drawnGearRide)
        pouchitems::wobbleStep(o - body::drawnGearRide(s),
                               glm::mat3{glm::normalize(ax), glm::normalize(ay), glm::normalize(az)},
                               glm::length(az));
    }
    const bool shown = vr_ammo_pouch_show.value != 0.f;
    if (shown)
    {
        highlight(ve,
                  s.hotspot[HAND_OFF] == body::HS_AMMO_POUCH || s.hotspot[HAND_MAIN] == body::HS_AMMO_POUCH ||
                      holstersetup::highlighted(zones::ZoneAmmoPouch));
    }
    else
    {
        ve.visible = false;
    }
    setupAmmoPouchItems(ve, true);
    if (vr_reload_show_ports.value && cl.stats[protocol::STAT_QVR_RELOADMODE] == 3)
    {
        // Pouch reloading's magazines (vr_reload_pouch_mag_slots): each one's top as drawn (white), where the reload
        // finds it (cyan) and the well's load point's reach about it (vr_reload_pouch_mag_contact, green).
        glm::vec3   drawn[pouchitems::magsMost], found[pouchitems::magsMost], up;
        const int   n     = view::ammoPouchMags(drawn, up);
        const int   m     = view::ammoPouchMagSlots(found, up);
        const float reach = za::max(vr_reload_pouch_mag_contact.value, 0.f) * 0.01f * units::metresToUnits();
        for (int j = 0; j < n; j++)
        {
            lines::point(drawn[j], 0.5f, glm::vec4{1.f, 1.f, 1.f, 0.9f});
        }
        for (int j = 0; j < m; j++)
        {
            lines::point(found[j], 0.8f, glm::vec4{0.2f, 1.f, 1.f, 0.9f});
            lines::point(found[j], 2.f * reach, glm::vec4{0.2f, 1.f, 0.3f, 0.3f});
        }
    }
    if (!shown)
    {
        return;
    }

    // Its counter (vr_ammo_pouch_counter): how many of what it gives are left, on a small screen as the guns' ammo
    // counters, at vr_ammo_pouch_counter_x/y/z off the pouch (out of the body, to the right, up; x off its front: as
    // far out again as its frame is deeper than 2.5) facing the eyes as they look down at it, turned by
    // vr_ammo_pouch_counter_pitch/yaw/roll. Queued once a frame.
    if (vr_ammo_pouch_counter.value && cl.stats[protocol::STAT_QVR_POUCHKIND] > 0 && pouchCounterFrame() != host_framecount)
    {
        pouchCounterFrame()    = host_framecount;
        const float     k      = CLAMP(0.25f, flatprocreload::pouchScale(vr_ammo_pouch_scale.value), 4.f);
        const float     deeper = pouchitems::shapeOf(ammoPouchFrame()).depth - 2.5f;
        const glm::vec3 side   = glm::normalize(glm::cross(frame.up, frame.out)); // (the body's right, looking out)
        const glm::vec3 pos = at + (frame.out * (vr_ammo_pouch_counter_x.value + deeper) +
                                    side * vr_ammo_pouch_counter_y.value + frame.up * vr_ammo_pouch_counter_z.value) *
                                       k;
        // Turned with the pouch alone (the author: it turned with the view): the way the eyes look down at it and its
        // top towards the pouch's front, both in the pouch's own frame, then the offsets in that frame.
        const glm::vec3 look   = glm::normalize(frame.out * 0.35f - frame.up);
        const glm::vec3 top    = glm::normalize(frame.out - look * glm::dot(frame.out, look));
        const glm::vec3 angles = composeAngles(hands::anglesFromVectors(look, top),
                                               {vr_ammo_pouch_counter_pitch.value,
                                                vr_ammo_pouch_counter_yaw.value,
                                                vr_ammo_pouch_counter_roll.value});
        char            buf[16];
        q_snprintf(buf, sizeof(buf), "%d", cl.stats[protocol::STAT_QVR_POUCHCOUNT]);
        if (cl.stats[protocol::STAT_QVR_POUCHKIND2] != 0)
        {
            // (ammomags: a pouch in halves: its left half's count, then its right's, as they lie)
            q_snprintf(buf,
                       sizeof(buf),
                       "%d | %d",
                       cl.stats[protocol::STAT_QVR_POUCHCOUNT2],
                       cl.stats[protocol::STAT_QVR_POUCHCOUNT]);
        }
        text3d::queue(buf,
                      pos,
                      angles,
                      text3d::Align::Centre,
                      0.1f * vr_ammo_pouch_counter_scale.value * k,
                      vr_weapon_screen.value != 0.f);
    }
}

// The rounds' box in the ammo pouch (view::ammoPouchRounds), in its model units (make_ammo_pouch.py: +x out of the
// body, +y left, +z up): its inside out of the body (0.2 to 3.4: the frames' but the grenades'), across the magazines'
// rows and the shells' pile (within 3.6 of its middle), from its rim (Z_TOP 1.5) up to the magazines' tops
// (pouchitems::magTop 2.9). QC vr_reload.qc VR_Reload_PouchMagTop has these.
constexpr glm::vec3 pouchRoundsMid{1.8f, 0.f, 2.2f};
constexpr glm::vec3 pouchRoundsHalf{1.6f, 3.6f, 0.7f};

// The chainsaw's cord's handle in a fist (or flying back to its seat): the chainsaw's model, its frame of the handle
// alone, placed by vr_chainsaw.cpp, mirrored, scaled and lit as the chainsaw.
void setupSawHandle()
{
    view::ViewEntity&       ve  = entities().sawHandle;
    const view::ViewEntity* saw = nullptr;
    glm::vec3               origin, angles;
    int                     frame = 0;
    if (!chainsaw::handleEntity(saw, origin, angles, frame))
    {
        ve.visible = false;
        return;
    }
    place(ve, saw->ent.model, origin, angles, frame, saw->mirrored);
    ve.ent.lerpflags |= LERP_RESETANIM; // (never blended with the whole saw's frames)
    ve.scale         = saw->scale;
    ve.lightMultiply = saw->lightMultiply;
    ve.lightMod      = saw->lightMod;
    // Lit as the chainsaw (sampled where its light is): no change of shade as it leaves its seat.
    ve.lightShift = geom::vec(saw->ent.origin) + saw->lightShift - origin;
}

// The weapons lying in the world (map pickups are the guns themselves in Quake VR: thrown weapons,
// func_weapon_grabbable) near the player carry their ammo screen and button too (vr_weapon_screen_idle): the nearest
// vr_weapon_world_attach_max (up to maxWorldWeapons) within vr_weapon_world_attach_range (the author's note
// vrfiringrange_2026-10-09_12-35-45: the magazines and screens popped in and out a few metres off, at 320 units and 6
// guns); a lava gun among them glows (dimmer, vr_lavagun_light_idle).
[[gnu::noinline]] void setupWorldWeapons(const hands::State& s, bool queueTexts)
{
    const float reach = za::max(vr_weapon_world_attach_range.value, 0.f);
    const int   most  = CLAMP(0, static_cast<int>(vr_weapon_world_attach_max.value), maxWorldWeapons);
    struct Near
    {
        const entity_t* e;
        float           dist;
    };
    Near nearest[maxWorldWeapons]{};
    int  count = 0;
    for (int i = 0; i < cl_numvisedicts; i++)
    {
        const entity_t* e = cl_visedicts[i];
        if (!e || !e->model || e->model->type != mod_alias || view::find(e) || e == &cl_entities[cl.viewentity] ||
            !modelmeta::has(e->model, modelmeta::Trait::ViewWeapon) || weapons::slotForModel(e->model) < 0)
        {
            continue;
        }
        const float d = glm::distance(geom::vec(e->origin), s.head);
        if (most == 0 || d > reach || (count == most && d >= nearest[most - 1].dist))
        {
            continue;
        }
        // Kept sorted, nearest first.
        int at = count < most ? count++ : most - 1;
        // NOLINTNEXTLINE(clang-analyzer-security.ArrayBound): most >= 1, count <= most
        while (at > 0 && nearest[at - 1].dist > d)
        {
            nearest[at] = nearest[at - 1];
            at--;
        }
        // NOLINTNEXTLINE(clang-analyzer-security.ArrayBound): most >= 1, count <= most
        nearest[at] = {e, d};
    }

    int lights = 0;
    // (cl.time behind the last print: a new map, or the next run of a test batch in the same process; print at once)
    const bool printScreens = queueTexts && vr_reload_debug.value >= 1 && developer.value &&
                              (cl.time >= worldScreenPrinted + 1.0 || cl.time < worldScreenPrinted);
    if (printScreens)
    {
        worldScreenPrinted = cl.time;
    }
    for (int i = 0; i < maxWorldWeapons; i++)
    {
        view::ViewEntity& button = entities().worldButton[i];
        worldWeaponsNear()[i]    = nullptr;
        if (i >= count)
        {
            button.visible                         = false;
            entities().worldFrontButton[i].visible = false;
            continue;
        }
        const entity_t& e     = *nearest[i].e;
        worldWeaponsNear()[i] = &e;
        const int slot        = weapons::slotForModel(e.model);
        // Its clip (a weapon prop's, networked: U_QVR_WEAPONUID), as a held gun shows it; its reserve only once in a hand.
        const bool              numbered = &e >= cl_entities && &e < cl_entities + cl_max_edicts;
        const client::EntityVr* net      = numbered ? client::entityVr(static_cast<int>(&e - cl_entities)) : nullptr;
        const int               clip     = net && net->weaponUid != 0 ? net->clip : -1;
        idleAttachments(e,
                        false,
                        slot,
                        button,
                        entities().worldFrontButton[i],
                        clip,
                        net && net->weaponUid != 0 ? net->clipSize : 0,
                        queueTexts,
                        clip < 0,
                        i == 0 ? "vr_ammo_color_seen4" : nullptr);
        if (printScreens)
        {
            za::String text = idleWeaponText(e.model, clip, net && net->weaponUid != 0 ? net->clipSize : 0, clip < 0);
            for (char& c : text)
            {
                c = c == '\n' ? '|' : c;
            }
            Con_Printf("world gun %d (%s): its screen \"%s\", %.0f units off\n",
                       static_cast<int>(&e - cl_entities),
                       e.model->name,
                       text.data(),
                       static_cast<double>(nearest[i].dist));
        }
        if (emissive::isLavaGun(e.model) && 2 + HolsterCount + lights < emissive::lavaGunLights)
        {
            emissive::lavaGunLight(2 + HolsterCount + lights++,
                                   lavaGlowPosition(e, false, 0.f, slot),
                                   vr_lavagun_light_idle.value);
        }
    }
}
} // namespace

// A drawn hand entity's wrist and orientation (`rig`: the jointed hand, else hand_base.mdl): drawnHand's, and another
// player's drawn hand (vr_mpavatar.cpp, his body's arms).
[[nodiscard]] avatar::HandPose handPoseOf(const view::ViewEntity& base, bool rig)
{
    // The centre of the wrist in hand_base.mdl (frame 0), or the jointed hand's (its palm is shorter: make_hand_rig.py).
    const glm::vec3        handWrist = rig ? vec3Of(handrig::data::wrist) : glm::vec3{-6.86f, -1.08f, 1.42f};
    avatar::HandPose       hp;
    const view::ModelSpace space{base}; // (its matrix made once for the points)
    hp.wrist = space.point(handWrist);
    // hand_base.mdl: +x towards the fingers, +z the index finger's side, +y the palm's.
    const glm::vec3 alongX = space.point(handWrist + glm::vec3{1.f, 0.f, 0.f});
    const glm::vec3 alongZ = space.point(handWrist + glm::vec3{0.f, 0.f, 1.f});
    hp.up                  = glm::normalize(alongZ - hp.wrist);
    hp.back                = glm::normalize(space.point(handWrist + glm::vec3{0.f, -1.f, 0.f}) - hp.wrist);
    hp.forward             = glm::normalize(alongX - hp.wrist);
    if (rig) // (its size: the bare forearms' ends fit round it, avatar.cpp)
    {
        hp.unit = {glm::distance(alongX, hp.wrist),
                   glm::distance(space.point(handWrist + glm::vec3{0.f, 1.f, 0.f}), hp.wrist),
                   glm::distance(alongZ, hp.wrist)};
    }
    return hp;
}

// The drawn hands' wrists and orientations, for the body's arms and the wrist gadget.
[[nodiscard]] avatar::HandPose drawnHand(const hands::State& s, int hand)
{
    avatar::HandPose        hp;
    const view::ViewEntity& base = entities().hand[hand];
    if (entities().weapon[hand].ent.model && base.ent.model)
    {
        hp = handPoseOf(base, rigHands()[hand].drawn);
    }
    else
    {
        glm::vec3 fwd, right, up;
        hands::angleVectors(s.rot[hand], fwd, right, up);
        hp.wrist   = s.pos[hand] - fwd * 4.f;
        hp.up      = up;
        hp.back    = right * (hand == HAND_OFF ? -1.f : 1.f); // palms facing in
        hp.forward = fwd;
    }
    return hp;
}

namespace
{
// Body Calibration (vr_bodycal.cpp): the empty hand on the calibrated controller (vr_view.hpp).
bool emptyHandImpl(const hands::State& s, int hand, view::EmptyHand& out)
{
    if (!s.valid || hand < 0 || hand > 1)
    {
        return false;
    }
    if (!handrig::usable(viewModel(handrig::modelName())))
    {
        const avatar::HandPose hp = drawnHand(s, hand); // (the hand as drawn)
        out                       = {hp.wrist, hp.forward, hp.up, hp.back, false};
        return true;
    }
    // As previewGripMove places it: the fist's own Hand and Weapon Together offset and angles, whatever the hand holds.
    const bool mirrored = hand == HAND_OFF;
    const int  fist     = weapons::fistSlot();
    glm::vec3  pos = s.calibratedPos[hand], rot = s.calibratedRot[hand];
    glm::mat3  turn{1.f};
    hands::wholeOffset(fist, hand, pos, rot, turn);
    const glm::vec3 handRot = basisAngles(anglesBasis(rot) * anglesBasis(weaponAngleOffsets(fist, mirrored)));
    const glm::mat4 m       = rigPlacement(hand, pos, handRot, mirrored, nullptr);
    const glm::vec3 w       = vec3Of(handrig::data::wrist);
    const auto      at      = [&](const glm::vec3& p) { return glm::vec3{m * glm::vec4{p, 1.f}}; };
    out.wrist               = at(w);
    // (drawnHand's axes: +x towards the fingers, +z the index finger's side, +y the palm's.)
    out.forward = glm::normalize(at(w + glm::vec3{1.f, 0.f, 0.f}) - out.wrist);
    out.up      = glm::normalize(at(w + glm::vec3{0.f, 0.f, 1.f}) - out.wrist);
    out.back    = glm::normalize(at(w + glm::vec3{0.f, -1.f, 0.f}) - out.wrist);
    out.jointed = true;
    return true;
}

} // namespace

// A hand drawn in the body's light (bare forearms, the body's light kept this frame or the last): its hand, else -1.
[[nodiscard]] int bareLitHand(const entity_t* e)
{
    if (!drawnBare() || bareLit().frame < host_framecount - 1)
    {
        return -1;
    }
    for (int hand = 0; hand < 2; hand++)
    {
        if (e == &entities().hand[hand].ent && rigHands()[hand].drawn)
        {
            return hand;
        }
    }
    return -1;
}

namespace
{

// The wrist gadget (vr_hud_mode 1): over the back of the off hand's forearm, just behind the
// wrist, its screen facing out of the back of the hand like a watch's. It reads like one: with
// the forearm raised across the chest, its right is towards the fingers (the left arm's; the
// right arm's, towards the elbow) and its up away from the player.
//
// It is strapped to the forearm, not the hand: along the forearm's axis (the elbow to the wrist), turned about it
// with the forearm's own twist where it sits (the body's twist joints: a share of the hand's roll growing from the
// elbow to the wrist, as the bracer under it turns). Bending the wrist (up, down or to the sides) doesn't move it;
// rolling the hand turns the forearm and the gadget with it. Without the body drawn, the arms are solved all the same
// (avatar::solveArms, the same IK) for their forearms.
//
// Two straps (vrgadget_strap.mdl) hold it round the forearm under its lugs: in the forearm's own frame there (the
// twist joints' turn), sized to the bracer's ring of the body's build (avatar::forearmGirth; the athletic one without
// a body) a millimetre and a half out, as a cone as the bracer narrows (frame 1 blended towards frame 0's cylinder).
// They follow the forearm, not the player's offsets and turns of the gadget, which rests on them.
[[gnu::noinline]] void setupGadget(const hands::State& s)
{
    view::ViewEntity& ve              = entities().gadget;
    entities().gadgetStrap[0].visible = entities().gadgetStrap[1].visible = false;
    if (!gadget::active() || (static_cast<int>(vr_shot_hide.value) & 1)) // (hidden for a clean shot: hiddenForShot)
    {
        ve.visible = false;
        gadget::setPose({});
        return;
    }

    const int              hand    = hands::gadgetHand();
    const bool             leftArm = hand == HAND_OFF; // (the left controller)
    const avatar::HandPose hp      = drawnHand(s, hand);
    const float            body    = units::bodyScale();
    const float            m2w     = units::metresToUnits() * body;

    // Where along the forearm it sits: 8.5 cm behind the wrist, and the player's Along the Arm (towards the fingers
    // on the left arm).
    const float          behind = 0.085f * m2w - vr_gadget_x.value * 0.01f * m2w * (leftArm ? 1.f : -1.f);
    avatar::ForearmFrame fa;
    bool                 onForearm = avatar::forearmFrame(hand, 0.f, fa);
    const int            build     = onForearm ? drawnBuild() : 1; // (the body's, if it was posed)
    glm::vec3            elbow     = fa.point;
    if (!onForearm)
    {
        const avatar::HandPose handPoses[2] = {drawnHand(s, 0), drawnHand(s, 1)};
        avatar::solveArms(s, handPoses);
        onForearm = avatar::forearmFrame(hand, 0.f, fa);
        elbow     = fa.point;
    }
    glm::vec3 wrist = hp.wrist;
    glm::vec3 dir   = hp.forward;
    glm::vec3 back  = hp.back;
    if (onForearm && fa.length > 1e-3f && avatar::forearmFrame(hand, 1.f - behind / fa.length, fa))
    {
        dir   = fa.axes[0];
        wrist = fa.point + dir * behind;
        back  = fa.axes * (glm::transpose(fa.hand) * hp.back); // the back of the hand, carried by the forearm there
    }

    glm::vec3 out = back - dir * glm::dot(back, dir);
    if (glm::length(out) < 1e-4f)
    {
        ve.visible = false;
        gadget::setPose({});
        return;
    }
    out                      = glm::normalize(out);
    const glm::vec3 right    = dir * (leftArm ? 1.f : -1.f);
    const glm::vec3 screenUp = glm::cross(out, right);

    // Sized with the body (make_gadget.py's units are at vr_world_scale 1.25, eyes at 1.646 m).
    const float scale = vr_world_scale.value / 1.25f * body * CLAMP(0.25f, vr_gadget_scale.value, 3.f);

    // The player's own placement: offsets in cm and turns in degrees, in the device's axes.
    const glm::mat3 axes{right, screenUp, out};
    const glm::vec3 offset{vr_gadget_x.value, vr_gadget_y.value, vr_gadget_z.value};
    const glm::mat3 turn = glm::mat3_cast(
        glm::quat{glm::radians(glm::vec3{vr_gadget_pitch.value, vr_gadget_yaw.value, vr_gadget_roll.value})});

    // The casing stays at the same mount when bracers are toggled. The bands below it fit the forearm separately.
    constexpr float rest = 0.045f;

    gadget::Pose pose;
    pose.valid  = true;
    pose.origin = wrist - dir * (0.085f * m2w) + out * (rest * m2w + 0.35f * scale) + axes * offset * (0.01f * m2w);
    pose.axes   = axes * turn;
    pose.scale  = scale;
    gadget::setPose(pose);

    if (vr_body_debug.value)
    {
        lines::line(pose.origin, pose.origin + right * 4.f, 0.2f, {1.f, 0.2f, 0.2f, 1.f}, {1.f, 0.2f, 0.2f, 1.f});
        lines::line(pose.origin, pose.origin + screenUp * 4.f, 0.2f, {0.2f, 1.f, 0.2f, 1.f}, {0.2f, 1.f, 0.2f, 1.f});
        lines::line(pose.origin, pose.origin + out * 4.f, 0.2f, {0.2f, 0.4f, 1.f, 1.f}, {0.2f, 0.4f, 1.f, 1.f});
    }

    const glm::vec3 a = hands::anglesFromVectors(pose.axes[0], pose.axes[2]);
    place(ve, viewModel("progs/vrgadget.mdl"), pose.origin, {-a.x, a.y, a.z}, 0, false);
    ve.scale = glm::vec3{scale}; // exact: the screen's image is drawn at this scale over it

    // The casing's tint: its lighting times a colour.
    const float tint = CLAMP(0.f, vr_gadget_tint.value, 1.f);
    ve.lightMultiply = tint > 0.f;
    ve.lightMod      = glm::mix(glm::vec3{1.f}, hsv(vr_gadget_tint_hue.value, 1.f, 1.f) * 1.4f, tint);

    // The straps, under the lugs (make_gadget.py: x -+1.25, the band 0.3 either side of it), round the skin or bracer.
    if (!onForearm || fa.length <= 1e-3f)
    {
        return;
    }
    constexpr float strapTaper = 0.6f;    // make_gadget.py's STRAP_TAPER
    constexpr float margin     = 0.0015f; // metres off the bracer
    qmodel_t*       strapModel = viewModel("progs/vrgadget_strap.mdl");
    const float     halfWidth  = 0.3f * scale;
    for (int i = 0; i < 2; i++)
    {
        const glm::vec3      lug = pose.origin + pose.axes * (glm::vec3{i == 0 ? -1.25f : 1.25f, 0.f, -0.47f} * scale);
        const float          along = CLAMP(0.f, glm::dot(lug - elbow, dir) / fa.length, 1.f);
        avatar::ForearmFrame sf;
        if (!avatar::forearmFrame(hand, along, sf))
        {
            continue;
        }
        const float edge = halfWidth / fa.length;
        float       wu, wv, eu, ev; // the bracer's semi-axes at the band's wrist edge and elbow edge
        avatar::forearmGirth(build, CLAMP(0.f, along + edge, 1.f), wu, wv, drawnBare());
        avatar::forearmGirth(build, CLAMP(0.f, along - edge, 1.f), eu, ev, drawnBare());
        wu += margin, wv += margin, eu += margin, ev += margin;
        const float       taper = CLAMP(0.f, za::max(eu / wu, ev / wv) - 1.f, strapTaper);
        view::ViewEntity& strap = entities().gadgetStrap[i];
        const glm::vec3   sa    = hands::anglesFromVectors(sf.axes[0], sf.axes[2]);
        place(strap, strapModel, sf.point, {-sa.x, sa.y, sa.z}, 1, false);
        strap.scale = {halfWidth, wv * m2w, wu * m2w}; // model y: the frame's y (the ring's other axis), z: its hint
        strap.zeroBlend = 1.f - taper / strapTaper;    // frame 1 (the cone) towards frame 0 (the cylinder)
    }
}
} // namespace

// The wrist gadget's screen tap (bullet time) and side button (the gear lights), once a frame, tested right after the
// gadget is placed: against the gadget and the hands as drawn this frame (the player's move and turn applied, on lifts
// alike), never a frame behind or ahead of what is seen (NOTES.md vrfiringrange_2026-10-09_11-01-21). Not while posing
// (the hands are moved for the view only). Then the debug drawing (vr_debug_gadget_button), as tested; with 3, each
// frame, how far the zone is from the drawn gadget's screen and how far off the tap's old test at the frame's start was.
[[gnu::noinline]] void gadgetTouches(const hands::State& s, bool posingNow)
{
    if (oncePerFrame().gadgetTouches != host_framecount && !posingNow)
    {
        oncePerFrame().gadgetTouches = host_framecount;
        touch::viewFrame(s); // the touchscreen (an app on the gadget: Doom), before the screen tap it overrides
        bullettime::viewFrame(s);
        gearlights::viewFrame(s);
        bullettime::Screen      sc;
        const view::ViewEntity& ve = entities().gadget;
        if (vr_debug_gadget_button.value >= 3.f && s.valid && ve.visible && bullettime::screen(sc))
        {
            // The screen's middle on the drawn model (its entity: origin, angles, scale), against the zone's.
            glm::vec3 fwd, right, up, corner;
            glm::vec2 size;
            hands::angleVectors(glm::vec3{-ve.ent.angles[0], ve.ent.angles[1], ve.ent.angles[2]}, fwd, right, up);
            gadget::screenRect(corner, size);
            const glm::vec3 mid    = glm::vec3{corner.x + size.x * 0.5f, corner.y + size.y * 0.5f, corner.z} * ve.scale;
            const glm::vec3 drawn  = geom::vec(ve.ent.origin) + fwd * mid.x - right * mid.y + up * mid.z;
            const int       tapper = 1 - hands::gadgetHand();
            const float     cm     = 0.01f * units::metresToUnits();
            glm::vec3       start;
            const bool      hadStart = bullettime::frameStartOffset(start);
            Con_Printf(
                "gadget sync: %d yaw %.1f zone %.4f cm, start %.2f cm; at "
                "%.0f %.0f %.0f\n",
                host_framecount,
                cl.viewangles[YAW],
                glm::distance(drawn, sc.centre) / cm,
                hadStart ? glm::distance(start, sc.centre - s.pos[tapper]) / cm : -1.f,
                s.playerOrigin.x,
                s.playerOrigin.y,
                s.playerOrigin.z);
        }
    }
    gearlights::debugDraw(s);
}

// Quad damage: electric arcs crawling over the hands and forearms, reshaped every frame (the same
// in both eyes); now and then a longer one jumps between the fingers and the elbow (vr_shock.cpp).
void quadArcs(const hands::State& s)
{
    int& lastFrame = oncePerFrame().quadArcs;
    if (host_framecount == lastFrame)
    {
        return; // once per frame, however often the view is set up
    }
    lastFrame = host_framecount;
    shock::armArcs(s, static_cast<unsigned>(host_framecount) * 2654435761u, 5, 0.2f);
}

// The player's state on the body (vr_body_state, vr_body_powerups): the armour worn and the
// damage taken are skins (make_vrbody.py: armour * 4 + damage); powerups tint, fade or spark.
// The armour worn: 0 none, 1 green, 2 yellow, 3 red.
[[nodiscard]] int armorWorn()
{
    return cl.stats[STAT_ARMOR] <= 0 ? 0
           : (cl.items & IT_ARMOR3)  ? 3
           : (cl.items & IT_ARMOR2)  ? 2
           : (cl.items & IT_ARMOR1)  ? 1
                                     : 0;
}

namespace
{
qvr::view::PowerupLook viewLookOf(int items); // (below)
} // namespace

void showPlayerState(view::ViewEntity& ve, const hands::State& s)
{
    if (vr_body_state.value)
    {
        // wounds painted instead (vr_wounds.cpp); the wound skins washed (wounds::skinLevel)
        ve.ent.skinnum = armorWorn() * 4 +
                         (wounds::replacesSkins() ? 0 : wounds::skinLevel(2, damageLevel(), ve.ent.origin));
    }
    else
    {
        ve.ent.skinnum = 0;
    }

    ve.lightMultiply = false;
    ve.lightMod      = glm::vec3{1.f};
    if (!vr_body_powerups.value)
    {
        return;
    }

    // The pentagram's and the biosuit's old tints, only where their glows are off (powerupGlow)
    const float pulse = 0.5f + 0.5f * static_cast<float>(za::sin(vr_gametime * 6.0));
    if ((cl.items & IT_INVULNERABILITY) && vr_pent_glow.value <= 0.f)
    {
        ve.lightMultiply = true;
        ve.lightMod      = glm::vec3{1.6f + 0.6f * pulse, 0.7f, 0.7f};
    }
    else if ((cl.items & IT_SUIT) && vr_suit_glow.value <= 0.f)
    {
        ve.lightMultiply = true;
        ve.lightMod      = glm::vec3{0.8f, 1.25f, 0.8f};
    }
    const qvr::view::PowerupLook look = viewLookOf(cl.items & (IT_INVISIBILITY | IT_QUAD)); // (the ring's fade, Quad's arcs)
    if (look.alpha < 1.f)
    {
        ve.ent.alpha = ENTALPHA_ENCODE(look.alpha);
    }
    if (look.arcs)
    {
        quadArcs(s);
    }
}

namespace
{

// A power-up's glow on you, so that each is known at a glance: Quad Damage's blue (vr_quad_look 1, 2; vr_quad_glow,
// vr_quad_glow_light), the pentagram's red (vr_pent_glow, vr_pent_glow_light), the biosuit's green (vr_suit_glow,
// vr_suit_glow_light). The alias shader's rim glow on the hands and less on the body (view::powerupGlow, VR_EntityGlow)
// and light from the hands on the world round you, gently pulsing. With more than one, they take turns, crossfading.
struct PowerupGlowLook
{
    int         item;
    float       shade[3]; // on the hands and body
    float       light[3]; // the light they cast
    float       gain;     // the glow's strength at 1x
    const char* name;
};
const PowerupGlowLook powerupGlowLooks[] = {
    {IT_QUAD, {0.12f, 0.35f, 1.f}, {0.3f, 0.5f, 1.f}, 1.f, "quad"}, // Quake's quad blue, a little towards cyan
    // The pentagram's red, deep and stronger: Quake's yellow pentagram flash over the view would wash a lighter one out
    {IT_INVULNERABILITY, {1.f, 0.05f, 0.08f}, {1.f, 0.25f, 0.2f}, 1.5f, "pent"},
    {IT_SUIT, {0.25f, 1.f, 0.18f}, {0.4f, 1.f, 0.3f}, 1.f, "suit"}, // the biosuit's green (its view blend)
};
constexpr int    powerupGlowKinds = 3;
constexpr double powerupGlowTurn  = 1.6; // seconds each glow shows when more than one take turns

float powerupGlowStrength(int kind)
{
    switch (kind)
    {
        case 0:
            return static_cast<int>(vr_quad_look.value) >= 1 ? vr_quad_glow.value : 0.f;
        case 1:
            return vr_pent_glow.value;
        default:
            return vr_suit_glow.value;
    }
}

float powerupGlowLight(int kind)
{
    switch (kind)
    {
        case 0:
            return vr_quad_glow_light.value;
        case 1:
            return vr_pent_glow_light.value;
        default:
            return vr_suit_glow_light.value;
    }
}

// The look of power-ups `items` (view::powerupLookOf: yours and another player's copy alike).
qvr::view::PowerupLook viewLookOf(int items)
{
    qvr::view::PowerupLook g;
    if (vr_body_powerups.value == 0.f)
    {
        return g;
    }
    g.alpha = (items & IT_INVISIBILITY) ? 0.3f : 1.f;
    g.arcs  = (items & IT_QUAD) && static_cast<int>(vr_quad_look.value) != 1; // 1: the blue glow only
    int shown[powerupGlowKinds];
    for (int k = 0; k < powerupGlowKinds; k++)
    {
        if ((items & powerupGlowLooks[k].item) && (powerupGlowStrength(k) > 0.f || powerupGlowLight(k) > 0.f))
        {
            shown[g.shown++] = k;
        }
    }
    if (g.shown == 0)
    {
        return g;
    }
    // Taking turns: each shows for powerupGlowTurn seconds, crossfading into the next over its last third.
    const double t     = cl.time;
    const double phase = za::fmod(t / powerupGlowTurn, static_cast<double>(g.shown));
    const int    turn  = za::min(static_cast<int>(phase), g.shown - 1);
    const int    a     = shown[turn];
    const int    b     = shown[(turn + 1) % g.shown];
    const float  f     = static_cast<float>(phase - turn);
    const float  w     = g.shown > 1 ? glm::smoothstep(0.67f, 1.f, f) : 0.f;
    g.kind             = w < 0.5f ? a : b;
    // A slow breath (about 0.8 Hz) and a slower swell under it: 0.64 .. 1.
    const float pulse = 0.82f + 0.12f * static_cast<float>(za::sin(t * 5.0)) +
                        0.06f * static_cast<float>(za::sin(t * 1.9 + 1.3));
    const auto  mixed = [&](const float (&ca)[3], const float (&cb)[3])
    { return glm::mix(geom::vec(ca), geom::vec(cb), w); };
    const glm::vec3 shade = mixed(powerupGlowLooks[a].shade, powerupGlowLooks[b].shade);
    g.lightColor          = mixed(powerupGlowLooks[a].light, powerupGlowLooks[b].light);
    const float strengthA = za::clamp(powerupGlowStrength(a), 0.f, 2.f) * powerupGlowLooks[a].gain;
    const float strengthB = za::clamp(powerupGlowStrength(b), 0.f, 2.f) * powerupGlowLooks[b].gain;
    g.level               = glm::mix(strengthA, strengthB, w) * pulse;
    const auto level16 = [](float c) { return static_cast<float>(za::clamp(static_cast<int>(c * 15.f + 0.5f), 0, 15)); };
    g.code  = level16(shade.r) + 16.f * level16(shade.g) + 256.f * level16(shade.b);
    g.light = za::clamp(glm::mix(powerupGlowLight(a), powerupGlowLight(b), w), 0.f, 2.f) * pulse;
    return g;
}


void powerupGlow(const hands::State& s)
{
    const bool              can = cl.stats[STAT_HEALTH] > 0 && !cl.intermission && s.valid && !deathview::immersive();
    qvr::view::PowerupLook& g   = powerupGlowState();
    g                           = can ? viewLookOf(cl.items) : qvr::view::PowerupLook{};
    for (int hand = 0; hand < 2; hand++) // (the body's own: Quake's blue quad and red pentagram lights round you, cl_main.c)
    {
        // (inside the hand: lights the world, not it)
        emissive::powerupLight(hand, s.pos[hand], g.shown > 0 ? g.light * 0.8f : 0.f, 110.f, g.lightColor);
    }
}
} // namespace

// vr_powerup_info: the power-ups' look on you as drawn last frame: the quad's look and arcs, the glow (which, how many
// take turns), its strength on the hands and the body, and its lights.
void powerupInfo_f()
{
    const qvr::view::PowerupLook& g = powerupGlowState();
    Con_Printf("powerups: quad %d pent %d suit %d look %d arcsframe %d\n",
               (cl.items & IT_QUAD) ? 1 : 0,
               (cl.items & IT_INVULNERABILITY) ? 1 : 0,
               (cl.items & IT_SUIT) ? 1 : 0,
               static_cast<int>(vr_quad_look.value),
               oncePerFrame().quadArcs);
    const float hand = view::powerupGlow(&entities().hand[0].ent);
    const float body = view::powerupGlow(&entities().body.ent);
    Con_Printf("glow: %s shown %d level %.2f code %.0f hand %.3f body %.3f\n",
               g.kind >= 0 ? powerupGlowLooks[g.kind].name : "none",
               g.shown,
               g.level,
               g.code,
               hand,
               body);
    for (int i = 0; i < emissive::powerupLights; i++)
    {
        for (const dlight_t& dl : cl_dlights)
        {
            if (dl.key == emissive::powerupLightKey - i && dl.die > cl.time)
            {
                Con_Printf("glow light %d: radius %.0f colour %.2f %.2f %.2f\n",
                           i,
                           dl.radius,
                           dl.color[0],
                           dl.color[1],
                           dl.color[2]);
            }
        }
    }
}

} // namespace view_detail

// deeppc2: the signon's prewarm (VR_SignonPrewarm: the stats in): your body's clothes mask (clothhue) for the skin
// showPlayerState gives it (its armour; its damage before any washing), read and uploaded before the first frame drawn
// (5-9 ms of it, playerRows's first use). Only where clothesRows would recolour it (your colour on the clothes, or a
// team game). Another skin by the first frame (a wound washed): made then, as before.
void qvr::view::prepareBodySkin()
{
    if (vr_player_clothes_colour.value == 0.f && !playercolour::teamGame())
    {
        return;
    }
    const int skin = vr_body_state.value != 0.f
                         ? view_detail::armorWorn() * 4 + (wounds::replacesSkins() ? 0 : view_detail::damageLevel())
                         : 0;
    humlook::preparePlayerSkin(skin);
}

namespace qvr::view
{
int ownEntitiesAdded(const int seat, int& frame)
{
    const int s = CLAMP(0, seat, MAX_SPLITSEATS - 1);
    frame       = lastAddedFrame[s];
    return ownAdded[s];
}

SeatPass seatPass()
{
    SeatPass  p;
    Entities& own = entities();
    for (int h = 0; h < 2; h++)
    {
        const ViewEntity& he = own.hand[h];
        const ViewEntity& we = own.weapon[h];
        p.hand[h]            = he.visible && he.ent.model;
        p.handAt[h]          = vec3Of(he.ent.origin);
        p.gun[h]             = we.visible && we.ent.model && !isHandModel(we.ent.model);
        p.gunAt[h]           = vec3Of(we.ent.origin);
    }
    const auto within = [](const entity_t* e, const Entities& set)
    {
        const auto* b = reinterpret_cast<const unsigned char*>(&set);
        const auto* q = reinterpret_cast<const unsigned char*>(e);
        return q >= b && q < b + sizeof(Entities);
    };
    for (int i = 0; i < cl_numvisedicts; i++)
    {
        const entity_t* e = cl_visedicts[i];
        for (int h = 0; h < 2; h++)
        {
            p.ownHands += e == &own.hand[h].ent ? 1 : 0;
            p.ownGuns += e == &own.weapon[h].ent && p.gun[h] ? 1 : 0;
        }
        for (int o = 0; o < MAX_SPLITSEATS; o++)
        {
            seat::Seat& other = seat::at(o);
            if (&other != &seat::current() && other.parts[static_cast<int>(seat::Part::View)] &&
                within(e, seat::part<SeatView>(other, seat::Part::View).entities))
            {
                p.foreign++;
            }
        }
        if (within(e, own) || !e->model)
        {
            continue;
        }
        for (int h = 0; h < 2; h++)
        {
            if (p.gun[h] && e->model == own.weapon[h].ent.model && glm::distance(vec3Of(e->origin), p.gunAt[h]) < 8.f)
            {
                p.ghosts++;
            }
        }
    }
    return p;
}

int ownGunHand(const entity_t* e)
{
    for (int h = 0; h < 2; h++)
    {
        if (e == &entities().weapon[h].ent)
        {
            return h;
        }
    }
    return -1;
}

VrGunLook ownGunLook(int hand)
{
    const bool main = hand == HAND_MAIN;
    VrGunLook  l;
    const int  rv = cl.stats[main ? protocol::STAT_QVR_REVOLVER : protocol::STAT_QVR_REVOLVER2];
    l.bits        = VrGunLook::gunBit | (magazinesShown() ? VrGunLook::magsShownBit : 0) |
                    (cl.stats[protocol::STAT_QVR_RELOADMODE] == 0 ? VrGunLook::clipFullBit : 0) |
                    ((cl.stats[protocol::STAT_QVR_MAGOUT] & (main ? 2 : 1)) ? VrGunLook::magOutBit : 0) |
                    (ssgBreaks() ? VrGunLook::ssgBreaksBit : 0) | (rv ? VrGunLook::revolverBit : 0) |
                    (ammoFollowsRoundsHere(entities().weapon[hand].ent.model) ? VrGunLook::ammoByMagBit : 0);
    // (reloadstudio3: the Reload Studio's lock draws the gun as a real reload has it on the locked key: open, magazine out.)
    l.flags = static_cast<za::U16>(
        flatprocreload::lockWeaponFlags(hand,
                                        cl.stats[main ? protocol::STAT_QVR_WEAPONFLAGS : protocol::STAT_QVR_WEAPONFLAGS2]) &
        0xFFFF);
    l.clip = static_cast<za::U8>(
        CLAMP(0, cl.stats[main ? protocol::STAT_QVR_WEAPONCLIP : protocol::STAT_QVR_WEAPONCLIP2], 255));
    l.clipSize = static_cast<za::U8>(
        CLAMP(0, cl.stats[main ? protocol::STAT_QVR_WEAPONCLIPSIZE : protocol::STAT_QVR_WEAPONCLIPSIZE2], 255));
    l.revolver = rv;
    l.cylinder = cl.statsf[main ? protocol::STAT_QVR_REVOLVERCYL : protocol::STAT_QVR_REVOLVERCYL2];
    l.attach   = static_cast<za::U8>(
        attach::kindOfUid(cl.stats[main ? protocol::STAT_QVR_WEAPONUID : protocol::STAT_QVR_WEAPONUID2]));
    return l;
}

glm::mat3 mountBasis(const glm::vec3& angles)
{
    return anglesBasis(angles);
}

bool drawnAttachment(int hand, glm::vec3& mount, glm::vec3& tip)
{
    if (hand < 0 || hand > 1 || !view_detail::attachDrawn()[hand].valid)
    {
        return false;
    }
    mount = view_detail::attachDrawn()[hand].mount;
    tip   = view_detail::attachDrawn()[hand].tip;
    return true;
}

bool attachSpot(int hand, int kind, glm::vec3& mount, glm::vec3& tip)
{
    const attach::KindInfo* const info = attach::info(kind);
    if (hand < 0 || hand > 1 || !info)
    {
        return false;
    }
    ViewEntity at;
    if (!placeAttachment(at, view_detail::entities().weapon[hand], kind, hand))
    {
        return false;
    }
    mount = modelPoint(at, glm::vec3{0.f});
    tip   = modelPoint(at, info->tip);
    return true;
}

bool drawnWeaponOrigin(int hand, glm::vec3& out)
{
    if (hand < 0 || hand > 1)
    {
        return false;
    }
    const ViewEntity& w = view_detail::entities().weapon[hand];
    if (!w.visible || !w.ent.model)
    {
        return false;
    }
    out = modelPoint(w, glm::vec3{0.f});
    return true;
}

glm::mat3 weaponTurnInHand(int slot)
{
    const glm::vec3 o = view_detail::weaponAngleOffsets(slot, false);
    return anglesBasis(glm::vec3{-o.x, o.y, o.z}); // (as weaponTurn composes it with the hand)
}

namespace
{
bool placeOnMount(ViewEntity& out, const ViewEntity& gun, int slot, const attach::Mount& m, qmodel_t* model, int ssgHand, float ssgOpen);
} // namespace

bool placeAttachment(ViewEntity& out, const ViewEntity& gun, int kind, int ssgHand, float ssgOpen)
{
    out.visible                     = false;
    const attach::KindInfo* const k = attach::info(kind);
    if (!k || !gun.visible || !gun.ent.model || gun.ent.model->type != mod_alias)
    {
        return false;
    }
    const int           slot  = weapons::slotForModel(gun.ent.model);
    const attach::Mount m     = attach::mount(slot, kind);
    qmodel_t* const     model = m.fits ? viewModel(k->model) : nullptr;
    return model && placeOnMount(out, gun, slot, m, model, ssgHand, ssgOpen);
}

bool placeRail(ViewEntity& out, const ViewEntity& gun, int kind, int ssgHand, float ssgOpen)
{
    out.visible = false;
    attach::Mount m;
    if (!gun.visible || !gun.ent.model || gun.ent.model->type != mod_alias ||
        (vr_attach_mount_show.value == 2.f && kind != attach::None) || !attach::railMount(gun.ent.model, m))
    {
        return false;
    }
    qmodel_t* const model = viewModel(attach::railModel);
    return model && placeOnMount(out, gun, attach::railSlot(gun.ent.model), m, model, ssgHand, ssgOpen);
}

namespace
{
// An attachment's model (or the bayonet's mount, placeRail) placed on `gun` by the mount `m` (in the gun model's space).
bool placeOnMount(ViewEntity& out, const ViewEntity& gun, int slot, const attach::Mount& m, qmodel_t* model, int ssgHand, float ssgOpen)
{
    // Its axes as the gun's model is drawn (its place, turn, Scale, mirroring; a lying gun's networked scale).
    const ModelSpace space{gun};
    const glm::mat3  r    = m.basis; // (its model's axes in the gun's: its frame turned by the mount's angles)
    glm::vec3        o    = space.point(m.pos);
    const glm::vec3  ax   = space.point(m.pos + r[0]) - o;
    glm::vec3        ay   = space.point(m.pos + r[1]) - o;
    const glm::vec3  az   = space.point(m.pos + r[2]) - o;
    const float      size = glm::length(ax);
    if (size < 1e-5f || glm::length(ay) < 1e-5f || glm::length(az) < 1e-5f)
    {
        return false;
    }
    // The mounts are frame 0's; the guns' firing frames move their fronts (ATTACHMENTS.md: up to 17 units): moved as
    // the muzzle's anchor is drawn now against frame 0.
    if (const char* const a = weapons::anchor(slot, weapons::Key::MuzzleAnchor); a && *a)
    {
        o += anchorPosition(gun.ent, gun.mirrored, gun.zeroBlend, a, glm::vec3{0.f}) -
             anchorPosition(gun.ent, gun.mirrored, 1.f, a, glm::vec3{0.f});
    }
    if (gun.mirrored)
    {
        ay = -ay; // (drawn mirrored as the gun: the renderer mirrors it back)
    }
    glm::mat3 b{ax / size, glm::normalize(ay), glm::normalize(az)};
    glm::vec3 hinge;
    glm::mat3 turn;
    if (ssgHand >= 0 ? ssgBarrelsCarry(ssgHand, o, hinge, turn) : ssgCarry(gun, ssgOpen, o, hinge, turn))
    {
        o = hinge + turn * (o - hinge); // (under the barrels: it drops open with them)
        b = turn * b;
    }
    out             = gun;
    out.ent.model   = model;
    out.ent.frame   = 0;
    out.ent.skinnum = 0;
    out.ent.lerpflags |= LERP_RESETANIM;
    out.lastModel    = nullptr;
    out.zeroBlend    = 0.f;
    out.morph        = 0.f;
    out.poseFrame[0] = out.poseFrame[1] = -1;
    out.poseBlend                       = 0.f;
    out.netEntity                       = 0;
    // (a weapon model as the attachment, the dagger: the renderer draws it with its own transform, its Scale and the
    // models' world size k too; k is in `size` already (the gun's), so taken out here: its Scale is Mount::own)
    const weapons::ModelTransform ownT = weapons::modelTransform(model);
    out.scale                          = glm::vec3{size * m.scale / (ownT.active && ownT.k > 1e-5f ? ownT.k : 1.f)};
    glm::vec3 ang                      = basisAngles(b);
    ang.x                              = -ang.x; // (an entity's pitch)
    for (int i = 0; i < 3; i++)
    {
        out.ent.angles[i] = ang[i];
        out.ent.origin[i] = o[i];
    }
    // (its origin where the mount is: its model's header origin moved onto it, as setGunPart's corner)
    const glm::vec3 corner = o - modelPoint(out, glm::vec3{0.f});
    for (int i = 0; i < 3; i++)
    {
        out.ent.origin[i] += corner[i];
    }
    out.visible = true;
    return true;
}
} // namespace

void drawGunParts(ViewEntity& gun, const VrGunLook& look, GunParts& g, bool held, bool screen, int player, int side)
{
    ViewEntity* const     p      = g.part;
    const qmodel_t* const model  = gun.visible && look.has(VrGunLook::gunBit) ? gun.ent.model : nullptr;
    const bool            breaks = look.has(VrGunLook::ssgBreaksBit);
    bool                  parts  = false;
    if (held)
    {
        // As your own hands' guns, in the same order: the steps (setupWeapon), the magazines, the open super shotgun,
        // the revolver (setupMagazines, setupSsgParts, setupRevolverParts).
        (void)ssgStep(g.ssg, model, look.flags, breaks);
        (void)revolverStep(g.rv, model, look.revolver, look.cylinder);
        magSlideStep(g.mag, model, look, 0); // (his gun's id: not sent, its model tells a new one)
        heldMagazines(gun, look, g.mag, p[GunParts::MagIn], p[GunParts::MagOut], p[GunParts::Well]);
        parts = ssgHeldParts(gun, g.ssg, look.clip, p[GunParts::SsgFrame], p[GunParts::SsgBarrels]);
        parts = revolverParts(gun,
                              g.rv,
                              look.revolver,
                              p[GunParts::RvFrame],
                              p[GunParts::RvCrane],
                              p[GunParts::RvCyl],
                              &p[GunParts::RvShell],
                              -1) ||
                parts;
        // (mpopen) his shotgun's auto pump stroking after his shot, as yours (setupPumps)
        const float back   = player > 0 ? autopump::otherTravel(player, side) : 0.f;
        const bool  pumped = posePump(gun, back, p[GunParts::PumpBody], p[GunParts::Pump]);
        if (pumped && vr_debug_weaponfx.value >= 2.f)
        {
            Con_Printf("autopump player %d hand %d drawn t %.3f travel %.3f\n", player, side, cl.time, back);
        }
        parts = pumped || parts;
    }
    else
    {
        p[GunParts::PumpBody].visible = p[GunParts::Pump].visible = false;
        // As your own holsters' (setupSsgParts): an open super shotgun in its parts.
        parts = ssgHolsterParts(gun, g.ssg, look.flags, look.clip, breaks, p[GunParts::SsgFrame], p[GunParts::SsgBarrels]);
    }
    // (before the gun is hidden for its parts; holsterattach: carried down with an open super shotgun's barrels)
    (void)placeAttachment(p[GunParts::Attach], gun, look.attach, -1, g.ssg.parts ? g.ssg.angle : 0.f);
    (void)placeRail(p[GunParts::Rail], gun, look.attach, -1, g.ssg.parts ? g.ssg.angle : 0.f); // (bayomounts: always)
    if (player > 0)
    {
        noteAttachSeen(held ? "other_held" : "other_holster",
                       player,
                       look.attach,
                       p[GunParts::Attach],
                       gun,
                       g.ssg.parts ? &p[GunParts::SsgBarrels] : nullptr);
        noteAttachSeen(held ? "rail_other_held" : "rail_other_holster",
                       player,
                       0,
                       p[GunParts::Rail],
                       gun,
                       g.ssg.parts ? &p[GunParts::SsgBarrels] : nullptr);
    }
    if (!held)
    {
        // As your own holsters' (setupMagazines): no revolver in parts, no magazine sliding.
        setMagazine(p[GunParts::MagIn],
                    gun,
                    look.has(VrGunLook::magsShownBit) && !(look.flags & weaponFlagNoMag),
                    false,
                    look.clip);
        setMagazine(p[GunParts::Well], gun, look.has(VrGunLook::magsShownBit), true);
        for (const int i : {GunParts::RvFrame, GunParts::RvCrane, GunParts::RvCyl, GunParts::MagOut})
        {
            p[i].visible = false;
        }
        for (int i = 0; i < 6; i++)
        {
            p[GunParts::RvShell + i].visible = false;
        }
    }
    // Its button and ammo screen (its clip), as a gun not in your hands carries them (idleAttachments; ammomags: no
    // button with its ammo following its rounds, his look's bit).
    const int slot = model && screen ? weapons::slotForModel(model) : -1;
    idleLook       = &look;
    idleAttachments(gun.ent,
                    gun.mirrored,
                    slot,
                    p[GunParts::Button],
                    p[GunParts::Front],
                    look.clip,
                    look.clipSize,
                    slot >= 0,
                    false,
                    nullptr,
                    held ? player : 0,
                    side);
    idleLook  = nullptr;
    g.inParts = parts;
    if (parts)
    {
        gun.visible = false; // (its parts are copies of it, made above)
    }
}

bool gunToWorld(int hand, const glm::vec3& p, glm::vec3& out)
{
    if (hand < 0 || hand > 1 || !entities().weapon[hand].visible || !entities().weapon[hand].ent.model)
    {
        return false;
    }
    out = modelPoint(entities().weapon[hand], p);
    return true;
}

bool gunFromWorld(int hand, const glm::vec3& w, glm::vec3& out)
{
    glm::vec3 o, x, y, z;
    if (!gunToWorld(hand, glm::vec3{0.f}, o) || !gunToWorld(hand, {1.f, 0.f, 0.f}, x) ||
        !gunToWorld(hand, {0.f, 1.f, 0.f}, y) || !gunToWorld(hand, {0.f, 0.f, 1.f}, z))
    {
        return false;
    }
    const glm::mat3 m{x - o, y - o, z - o};
    if (za::abs(glm::determinant(m)) < 1e-9f)
    {
        return false;
    }
    out = glm::inverse(m) * (w - o);
    return true;
}

bool gunAxes(int hand, glm::mat3& out)
{
    if (hand < 0 || hand > 1 || !entities().weapon[hand].visible || !entities().weapon[hand].ent.model)
    {
        return false;
    }
    out = held::axesFromAngles(entities().weapon[hand].ent.angles, false);
    return true;
}

bool loadPath(int hand, glm::vec3& port, glm::vec3& deep, glm::vec3& end)
{
    if (hand < 0 || hand > 1 || !entities().weapon[hand].visible || !entities().weapon[hand].ent.model)
    {
        return false;
    }
    const qmodel_t* m = entities().weapon[hand].ent.model;
    return modelLoadPath(m, modelmeta::is(m, modelmeta::Id::VRevolver) ? revolverSwing(hand) : ssgOpenAngle(hand), port, deep, end);
}

bool revolverChamberPath(int hand, int chamber, glm::vec3& port, glm::vec3& deep, glm::vec3& end)
{
    if (chamber < 0 || chamber > 5 || !loadPath(hand, port, deep, end) ||
        !modelmeta::is(entities().weapon[hand].ent.model, modelmeta::Id::VRevolver))
    {
        return false;
    }
    // (loadPath's way runs along the bore (+x) past the load point, which its Load Point offsets may move off the
    // cylinder's axis: kept along the bore, put on the chamber's axis as drawn: the crane swung, the cylinder turned.)
    const RevolverDrawn& st    = rvHands()[hand];
    const float          swing = -st.swing;
    const glm::vec3      c     = rvPivot + rvTurnX(rvCylInCrane, swing) + rvChamberOff(chamber, swing + st.cyl, 0.f);
    port                       = {port.x, c.y, c.z};
    deep                       = {deep.x, c.y, c.z};
    end                        = {end.x, c.y, c.z};
    return true;
}

bool revolverShellDrawn(int hand, int chamber, glm::vec3& at, glm::vec3& bore)
{
    if (hand < 0 || hand > 1 || chamber < 0 || chamber > 5 || !rvHands()[hand].parts)
    {
        return false;
    }
    const view::ViewEntity& sh = entities().rvShell[hand][chamber];
    glm::vec3               o, x;
    if (!sh.visible || !gunToWorld(hand, glm::vec3{0.f}, o) || !gunToWorld(hand, {1.f, 0.f, 0.f}, x) ||
        glm::length(x - o) < 1e-6f)
    {
        return false;
    }
    at = modelPoint(sh, glm::vec3{0.f}); // (its model's origin as drawn: setRevolverPart puts it on the chamber's axis)
    bore = glm::normalize(x - o);
    return true;
}

bool propGun(int num, ViewEntity& out, float& ssgOpen)
{
    if (num <= 0 || num >= cl.num_entities || num == cl.viewentity)
    {
        return false;
    }
    const entity_t& e = cl_entities[num];
    glm::vec3       port, deep, end;
    if (!e.model || e.model->type != mod_alias || !modelLoadPath(e.model, 0.f, port, deep, end))
    {
        return false;
    }
    const client::EntityVr* net = client::entityVr(num);
    out                         = ViewEntity{};
    out.ent                     = e;
    out.visible                 = true;
    out.netEntity               = num; // (drawn with its networked scale and offset: setupMagazines' guns lying about)
    ssgOpen                     = worldSsgOpen(net, e.model);
    return true;
}

bool modelLoadPath(const qmodel_t* model, float ssgOpen, glm::vec3& port, glm::vec3& deep, glm::vec3& end)
{
    if (!model)
    {
        return false;
    }
    const auto& info = modelmeta::get(model);
    for (const LoadPort& lp : loadPorts)
    {
        if (!info.is(lp.model) || lp.magazine)
        {
            continue;
        }
        const glm::vec3 at = lp.point + glm::vec3{lp.offset[0]->value, lp.offset[1]->value, lp.offset[2]->value};
        if (lp.model == modelmeta::Id::VRevolver)
        {
            // The heavy revolver swung out (`ssgOpen` its swing): into a chamber from the cylinder's back face; shut, none.
            if (ssgOpen <= 0.f)
            {
                return false;
            }
            port = revolverCraneTurn(at, ssgOpen);
            deep = port + glm::vec3{1.f, 0.f, 0.f};
            end  = port + glm::vec3{2.2f, 0.f, 0.f};
            return true;
        }
        if (lp.model == modelmeta::Id::VShot2)
        {
            // Into the chambers, along the barrels as they are drawn open.
            const float     open  = ssgOpen;
            const glm::vec3 along = ssgTurn({1.f, 0.f, 0.f}, open, false);
            port                  = ssgTurn(at, open);
            deep                  = port + along * 1.f;
            end                   = port + along * 2.2f;
            return true;
        }
        if (lp.side)
        {
            // A side port (AD's Widowmaker): in through its gate, then forward into the tube.
            port = at;
            deep = at - glm::vec3{0.f, 1.4f, 0.f};
            end  = deep + glm::vec3{2.5f, 0.f, 0.f};
            return true;
        }
        if (lp.front)
        {
            // A launcher: back into the barrel from its muzzle, the round's middle the round's half length and more in.
            port = at;
            deep = at - glm::vec3{lp.depth * 0.5f, 0.f, 0.f};
            end  = at - glm::vec3{lp.depth, 0.f, 0.f};
            return true;
        }
        // The shotgun: up through the port's well (polish_weapons.py loading_port: its ceiling 1 unit up), then forward
        // into the magazine tube.
        port = at;
        deep = at + glm::vec3{0.f, 0.f, 1.6f};
        end  = deep + glm::vec3{2.5f, 0.f, 0.4f};
        return true;
    }
    return false;
}

bool modelLoadTurn(const qmodel_t* model, float ssgOpen, glm::mat3& out)
{
    glm::vec3 port, deep, end;
    if (!modelLoadPath(model, ssgOpen, port, deep, end))
    {
        return false;
    }
    // (modelLoadPort's way: forward along the tube, the barrels or the bore; the open super shotgun's turned down with
    // its barrels, about its hinge's y.)
    out = modelmeta::is(model, modelmeta::Id::VShot2)
              ? glm::mat3{ssgTurn({1.f, 0.f, 0.f}, ssgOpen, false),
                          glm::vec3{0.f, 1.f, 0.f},
                          ssgTurn({0.f, 0.f, 1.f}, ssgOpen, false)}
              : glm::mat3{1.f};
    return true;
}

bool loadTurn(int hand, glm::mat3& out)
{
    if (hand < 0 || hand > 1 || !entities().weapon[hand].visible || !entities().weapon[hand].ent.model)
    {
        return false;
    }
    const qmodel_t* m = entities().weapon[hand].ent.model;
    return modelLoadTurn(m, modelmeta::is(m, modelmeta::Id::VRevolver) ? revolverSwing(hand) : ssgOpenAngle(hand), out);
}

float revolverSwing(int hand)
{
    return hand >= 0 && hand < 2 && entities().weapon[hand].visible &&
                   rvHands()[hand].gun == entities().weapon[hand].ent.model
               ? rvHands()[hand].swing
               : 0.f;
}

bool embeddedRevolverProbe(int hand, float& swing, int& ent, bool& gunInHand)
{
    if (hand < 0 || hand > 1)
    {
        return false;
    }
    const entity_t* src = rvEmbeddedSource()[hand];
    swing               = src && rvEmbedded()[hand].parts ? rvEmbedded()[hand].swing : 0.f;
    ent                 = src ? static_cast<int>(src - cl_entities) : 0;
    const ViewEntity& w = entities().weapon[hand];
    const int slot = w.visible && w.ent.model && w.ent.model->type == mod_alias ? weapons::slotForModel(w.ent.model) : -1;
    gunInHand = slot >= 0 && slot != weapons::fistSlot();
    return true;
}

bool worldRevolverProbe(int ent, float& swing, int& shells)
{
    for (int i = 0; i < maxWorldRevolvers; i++)
    {
        const entity_t* src = rvWorldSource()[i];
        if (src && static_cast<int>(src - cl_entities) == ent && rvWorld()[i].parts)
        {
            swing  = rvWorld()[i].swing;
            shells = 0;
            for (const ViewEntity& sh : entities().rvWorldShell[i])
            {
                shells += sh.visible ? 1 : 0;
            }
            return true;
        }
    }
    return false;
}

bool holsterRevolverProbe(int slot, float& swing, int& shells)
{
    for (int h = 0; h < HolsterCount; h++)
    {
        if (static_cast<int>(bodyHolster[h]) != slot)
        {
            continue;
        }
        if (!rvHolsters()[h].parts)
        {
            return false;
        }
        swing  = rvHolsters()[h].swing;
        shells = 0;
        for (const ViewEntity& sh : entities().rvHolsterShell[h])
        {
            shells += sh.visible ? 1 : 0;
        }
        return true;
    }
    return false;
}

float ssgOpenAngle(int hand)
{
    return hand >= 0 && hand < 2 && entities().weapon[hand].visible &&
                   ssgHands()[hand].gun == entities().weapon[hand].ent.model
               ? ssgHands()[hand].angle
               : 0.f;
}

bool ssgBarrelsDrawn(int hand, const glm::vec3& p, glm::vec3& out)
{
    if (hand < 0 || hand > 1 || !ssgHands()[hand].parts || !entities().ssgBarrels[hand].visible)
    {
        return false;
    }
    out = view::modelPoint(entities().ssgBarrels[hand], p);
    return true;
}

bool ssgBarrelsCarry(int hand, const glm::vec3& on, glm::vec3& hinge, glm::mat3& turn)
{
    const float deg = ssgOpenAngle(hand);
    return deg > 0.f && ssgCarry(entities().weapon[hand], deg, on, hinge, turn);
}

bool ssgCarry(const ViewEntity& gun, float deg, const glm::vec3& on, glm::vec3& hinge, glm::mat3& turn)
{
    if (deg <= 0.f || !gun.ent.model || !modelmeta::is(gun.ent.model, modelmeta::Id::VShot2))
    {
        return false;
    }
    if (ssgTurnWorld(gun, on, deg) == on) // (behind the hinge: the frame's, left where it is)
    {
        return false;
    }
    hinge = view::modelPoint(gun, ssgHinge);
    turn  = ssgWorldTurn(gun, deg);
    return true;
}

glm::vec3 revolverChamber(int hand, int chamber, float back)
{
    const RevolverDrawn& st    = rvHands()[hand < 0 || hand > 1 ? 0 : hand];
    const float          swing = -revolverSwing(hand);
    return rvPivot + rvTurnX(rvCylInCrane, swing) + rvChamberOff(chamber, swing + st.cyl, back);
}

bool worldRevolverChamber(int ent, int chamber, float back, ViewEntity& gun, float& swing, glm::vec3& at)
{
    for (int i = 0; i < maxWorldRevolvers; i++)
    {
        const entity_t*      src = rvWorldSource()[i];
        const RevolverDrawn& st  = rvWorld()[i];
        if (!src || static_cast<int>(src - cl_entities) != ent || !st.parts)
        {
            continue;
        }
        gun           = ViewEntity{};
        gun.ent       = *src;
        gun.visible   = true;
        gun.netEntity = ent; // (its networked scale and offset, as setupWorldRevolvers draws it)
        swing         = st.swing;
        at            = rvPivot + rvTurnX(rvCylInCrane, -st.swing) + rvChamberOff(chamber, -st.swing + st.cyl, back);
        return true;
    }
    return false;
}

glm::vec3 revolverOutward(float swing)
{
    // (From the bore's axis to the cylinder's as drawn: the cylinder's middle's turn off home, along the bore none.)
    const glm::vec3 d   = rvTurnX(rvCylInCrane, -swing) - rvCylInCrane;
    const float     len = za::sqrt(d.y * d.y + d.z * d.z);
    return len > 1e-4f ? glm::vec3{0.f, d.y / len, d.z / len} : glm::vec3{0.f, 1.f, 0.f};
}

glm::vec3 ssgTurned(const glm::vec3& p, float deg, bool point)
{
    return ssgTurn(p, deg, point);
}

bool modelLoadPort(const qmodel_t* model, float ssgOpen, glm::vec3& at, glm::vec3& axis, glm::vec3& face)
{
    if (!model || model->type != mod_alias)
    {
        return false;
    }
    const auto& info = modelmeta::get(model);
    for (const LoadPort& port : loadPorts)
    {
        if (!info.is(port.model))
        {
            continue;
        }
        const bool ssg = port.model == modelmeta::Id::VShot2;
        const glm::vec3 point = port.point + glm::vec3{port.offset[0]->value, port.offset[1]->value, port.offset[2]->value};
        // The way a round lies going in: the tube's or the barrels' forward (+x), a well's seated magazine's feed end
        // (its middle to its seat: magazineShape's first axis, whether one is in or not). Its opening's outward way: a
        // well's and the breech's back along the axis, the shotgun's port down, a launcher's muzzle forward (a round
        // goes in butt first: its nose along the axis).
        glm::vec3 way{1.f, 0.f, 0.f};
        if (const MagMount* mount = port.magazine ? magMountFor(model) : nullptr)
        {
            way = glm::normalize(mount->seat - mount->centre);
        }
        const glm::vec3 out = port.side              ? glm::vec3{0.f, 1.f, 0.f}
                              : port.front           ? way
                              : port.magazine || ssg ? -way
                                                     : glm::vec3{0.f, 0.f, -1.f};
        if (port.model == modelmeta::Id::VRevolver)
        {
            // The heavy revolver's cylinder's back face, on the crane swung out `ssgOpen` degrees (about +x: its axis stays).
            at   = revolverCraneTurn(point, ssgOpen);
            axis = way;
            face = -way;
            return true;
        }
        at   = ssg ? ssgTurn(point, ssgOpen) : point;
        axis = ssg ? ssgTurn(way, ssgOpen, false) : way;
        face = ssg ? ssgTurn(out, ssgOpen, false) : out;
        return true;
    }
    return false;
}

float gunOpenAngle(const qmodel_t* gun)
{
    if (!gun || gun->type != mod_alias)
    {
        return 0.f;
    }
    if (modelmeta::is(gun, modelmeta::Id::VShot2))
    {
        return CLAMP(0.f, vr_reload_ssg_open_angle.value, 80.f); // (setupWorldSsgs' and the hands' angle)
    }
    return modelmeta::is(gun, modelmeta::Id::VRevolver) ? rvSwingOut : 0.f;
}

int gunParts(const qmodel_t* gun, float open, GunPart (&out)[maxGunParts])
{
    if (!gun || gun->type != mod_alias || open <= 0.f)
    {
        return 0;
    }
    // (As drawn: ssgTurn's turn about the hinge; setRevolverPart's, a part's origin at its point turned about +x.)
    const auto aboutX = [](float deg)
    {
        const float a = glm::radians(deg);
        return glm::mat3{{1.f, 0.f, 0.f}, {0.f, za::cos(a), za::sin(a)}, {0.f, -za::sin(a), za::cos(a)}};
    };
    if (modelmeta::is(gun, modelmeta::Id::VShot2))
    {
        const glm::mat3 turn{ssgTurn({1.f, 0.f, 0.f}, open, false),
                             ssgTurn({0.f, 1.f, 0.f}, open, false),
                             ssgTurn({0.f, 0.f, 1.f}, open, false)};
        out[0] = GunPart{ssgFrameModel, glm::mat3{1.f}, glm::vec3{0.f}, false};
        out[1] = GunPart{ssgBarrelsModel, turn, ssgHinge - turn * ssgHinge, true};
        return 2;
    }
    if (modelmeta::is(gun, modelmeta::Id::VRevolver))
    {
        const float swing = -open; // (setupRevolverParts' roll)
        out[0]            = GunPart{rvFrameModel, glm::mat3{1.f}, glm::vec3{0.f}, false};
        out[1]            = GunPart{rvCraneModel, aboutX(swing), rvPivot, false};
        out[2]            = GunPart{rvCylModel, aboutX(swing), rvPivot + rvTurnX(rvCylInCrane, swing), false};
        return 3;
    }
    return 0;
}

bool weaponButtonHandTarget(int hand, float angle, float azimuth, float units, glm::vec3& out)
{
    const hands::State&     s      = hands::current();
    const view::ViewEntity& button = entities().button[1 - hand];
    if (!s.valid || !button.visible)
    {
        return false;
    }
    const glm::vec3 at{button.ent.origin[0], button.ent.origin[1], button.ent.origin[2]};
    const glm::vec3 face   = buttonFace(button);
    glm::vec3       across = glm::cross(face, glm::vec3{0.f, 0.f, 1.f});
    across                 = glm::length(across) > 1e-3f ? glm::normalize(across) : glm::vec3{1.f, 0.f, 0.f};
    const float a = glm::radians(angle), z = glm::radians(azimuth);
    const glm::vec3 dir = face * za::cos(a) + (across * za::cos(z) + glm::cross(face, across) * za::sin(z)) * za::sin(a);
    out = at + dir * units - (buttonFingertip(s, hand) - s.pos[hand]);
    return true;
}

bool emptyHandPose(const hands::State& s, int hand, EmptyHand& out)
{
    return emptyHandImpl(s, hand, out);
}

bool drawn(const ViewEntity& ve)
{
    return ve.visible && ve.ent.model && !hiddenForShot(ve);
}

const ViewEntity* find(const entity_t* e)
{
    const auto* first = reinterpret_cast<const unsigned char*>(&entities());
    const auto* p     = reinterpret_cast<const unsigned char*>(e);
    if (p < first || p >= first + sizeof(entities()))
    {
        // The body's mirror image (addClones): its own copy, mirrored the other way.
        const auto* clone = reinterpret_cast<const unsigned char*>(clones);
        if (p >= clone && p < clone + sizeof(clones))
        {
            // NOLINTNEXTLINE(bugprone-sizeof-expression): a byte offset into ViewEntity units
            const ViewEntity* c = clones + (p - clone) / sizeof(ViewEntity);
            return &c->ent == e ? c : nullptr;
        }
        return nullptr;
    }

    // The view entities are one run of ViewEntity (Entities holds nothing else): the one it falls in.
    static_assert(sizeof(Entities) % sizeof(ViewEntity) == 0 && alignof(Entities) == alignof(ViewEntity));
    // NOLINTNEXTLINE(bugprone-sizeof-expression): a byte offset into ViewEntity units
    const auto* ve = reinterpret_cast<const ViewEntity*>(&entities()) + (p - first) / sizeof(ViewEntity);
    return &ve->ent == e ? ve : nullptr;
}

int drawGroup(const entity_t* e)
{
    const auto* first = reinterpret_cast<const unsigned char*>(&entities());
    const auto* p     = reinterpret_cast<const unsigned char*>(e);
    if (p < first || p >= first + sizeof(entities()))
    {
        return find(e) ? VR_DRAW_MIRROR : -1; // the body's mirror image, or not a view entity
    }
    struct Range
    {
        za::SizeT first, count;
        int       group;
    };
#define QVR_DRAW_RANGE(member, group)                                                                         \
    Range                                                                                                     \
    {                                                                                                         \
        offsetof(Entities, member) / sizeof(ViewEntity), sizeof(Entities::member) / sizeof(ViewEntity), group \
    }
    // NOLINTBEGIN(bugprone-sizeof-expression): members' offsets and sizes in ViewEntity units
    static constexpr Range ranges[] =
        {QVR_DRAW_RANGE(weapon, VR_DRAW_HELD),
         QVR_DRAW_RANGE(weaponMorph, VR_DRAW_HELD),
         // clang-format off
        QVR_DRAW_RANGE(hand, VR_DRAW_HANDS), QVR_DRAW_RANGE(holster, VR_DRAW_HOLSTERED), QVR_DRAW_RANGE(holsterSlot, VR_DRAW_HOLSTERED),
        QVR_DRAW_RANGE(holsterButton, VR_DRAW_HOLSTERED), QVR_DRAW_RANGE(worldButton, VR_DRAW_LYING),
        QVR_DRAW_RANGE(holsterFrontButton, VR_DRAW_HOLSTERED), QVR_DRAW_RANGE(worldFrontButton, VR_DRAW_LYING),
        QVR_DRAW_RANGE(body, VR_DRAW_BODY), QVR_DRAW_RANGE(plate, VR_DRAW_BODY), QVR_DRAW_RANGE(pauldron, VR_DRAW_BODY), QVR_DRAW_RANGE(pauldronArm, VR_DRAW_BODY), QVR_DRAW_RANGE(shoulder, VR_DRAW_BODY),
        QVR_DRAW_RANGE(gadget, VR_DRAW_WORN), QVR_DRAW_RANGE(gadgetStrap, VR_DRAW_WORN), QVR_DRAW_RANGE(flashlight, VR_DRAW_WORN),
        QVR_DRAW_RANGE(lighter, VR_DRAW_WORN),
        QVR_DRAW_RANGE(fuelTank, VR_DRAW_WORN),
        QVR_DRAW_RANGE(pouch, VR_DRAW_WORN), QVR_DRAW_RANGE(ammoPouch, VR_DRAW_WORN), QVR_DRAW_RANGE(ammoPouchItem, VR_DRAW_WORN),
        QVR_DRAW_RANGE(prlPair, VR_DRAW_HELD),
        QVR_DRAW_RANGE(mag, VR_DRAW_HELD), QVR_DRAW_RANGE(magOut, VR_DRAW_HELD), QVR_DRAW_RANGE(holsterMag, VR_DRAW_HOLSTERED), QVR_DRAW_RANGE(worldMag, VR_DRAW_LYING),
        QVR_DRAW_RANGE(well, VR_DRAW_HELD), QVR_DRAW_RANGE(holsterWell, VR_DRAW_HOLSTERED), QVR_DRAW_RANGE(worldWell, VR_DRAW_LYING),
        QVR_DRAW_RANGE(pumpBody, VR_DRAW_HELD), QVR_DRAW_RANGE(pump, VR_DRAW_HELD), QVR_DRAW_RANGE(ssgFrame, VR_DRAW_HELD),
        QVR_DRAW_RANGE(ssgBarrels, VR_DRAW_HELD), QVR_DRAW_RANGE(holsterSsgFrame, VR_DRAW_HOLSTERED),
        QVR_DRAW_RANGE(holsterSsgBarrels, VR_DRAW_HOLSTERED), QVR_DRAW_RANGE(worldSsgFrame, VR_DRAW_LYING),
        QVR_DRAW_RANGE(worldSsgBarrels, VR_DRAW_LYING), QVR_DRAW_RANGE(rvFrame, VR_DRAW_HELD), QVR_DRAW_RANGE(rvCrane, VR_DRAW_HELD),
        QVR_DRAW_RANGE(rvCyl, VR_DRAW_HELD), QVR_DRAW_RANGE(rvShell, VR_DRAW_HELD),
        QVR_DRAW_RANGE(rvWorldFrame, VR_DRAW_LYING), QVR_DRAW_RANGE(rvWorldCrane, VR_DRAW_LYING), QVR_DRAW_RANGE(rvWorldCyl, VR_DRAW_LYING),
        QVR_DRAW_RANGE(rvWorldShell, VR_DRAW_LYING), QVR_DRAW_RANGE(rvHolsterFrame, VR_DRAW_HOLSTERED),
        QVR_DRAW_RANGE(rvHolsterCrane, VR_DRAW_HOLSTERED), QVR_DRAW_RANGE(rvHolsterCyl, VR_DRAW_HOLSTERED),
        QVR_DRAW_RANGE(rvHolsterShell, VR_DRAW_HOLSTERED), QVR_DRAW_RANGE(sawHandle, VR_DRAW_HELD), QVR_DRAW_RANGE(button, VR_DRAW_HELD),
        QVR_DRAW_RANGE(frontButton, VR_DRAW_HELD), QVR_DRAW_RANGE(ghost, VR_DRAW_OTHER), QVR_DRAW_RANGE(ghostHand, VR_DRAW_OTHER), QVR_DRAW_RANGE(muzzleFlash, VR_DRAW_HELD),
        QVR_DRAW_RANGE(enemyFlash, VR_DRAW_OTHER), QVR_DRAW_RANGE(adBolt, VR_DRAW_HELD), QVR_DRAW_RANGE(attach, VR_DRAW_HELD),
        QVR_DRAW_RANGE(holsterAttach, VR_DRAW_HOLSTERED), QVR_DRAW_RANGE(worldAttach, VR_DRAW_LYING),
        QVR_DRAW_RANGE(rail, VR_DRAW_HELD), QVR_DRAW_RANGE(holsterRail, VR_DRAW_HOLSTERED), QVR_DRAW_RANGE(worldRail, VR_DRAW_LYING)};
    // clang-format on
    // NOLINTEND(bugprone-sizeof-expression)
#undef QVR_DRAW_RANGE
    // Every member in a range (the heavy revolver's parts were not: drawn as OTHER, flatscreen play's model FOV missed them).
    static_assert(
        []
    {
        za::SizeT total = 0;
        for (const Range& r : ranges)
        {
            total += r.count;
        }
        return total;
    }() == sizeof(Entities) / sizeof(ViewEntity),
        "drawGroup: a member of Entities has no draw group");
    const za::SizeT index = static_cast<za::SizeT>(p - first) / sizeof(ViewEntity);
    for (const Range& r : ranges)
    {
        if (index >= r.first && index < r.first + r.count)
        {
            return r.group;
        }
    }
    return VR_DRAW_OTHER;
}

const entity_t* cloneSource(const entity_t* e)
{
    const auto* clone = reinterpret_cast<const unsigned char*>(clones);
    const auto* p     = reinterpret_cast<const unsigned char*>(e);
    if (p < clone || p >= clone + sizeof(clones))
    {
        return nullptr;
    }
    const auto i = static_cast<int>((p - clone) / sizeof(ViewEntity));
    return &clones[i].ent == e ? &reinterpret_cast<const ViewEntity*>(&entities())[i].ent : nullptr;
}

float powerupGlow(const entity_t* e)
{
    const PowerupLook& g = view_detail::powerupGlowState();
    if (!e)
    {
        return 0.f;
    }
    if (const float other = mpavatar::powerupGlow(e); other != 0.f)
    {
        return other; // (another player's copy: his own power-ups)
    }
    if (g.level <= 0.f)
    {
        return 0.f;
    }
    if (const entity_t* source = cloneSource(e))
    {
        e = source;
    }
    bool weapon = false;
    if (e == &entities().body.ent)
    {
        return powerupGlowCode(g, true);
    }
    return handOf(e, weapon) >= 0 && (!weapon || isHandModel(e->model)) ? powerupGlowCode(g, false) : 0.f;
}

float powerupGlowCode(const PowerupLook& look, bool body)
{
    // (the body less: seen from inside, its edges are all round the view)
    const float strength = look.level > 0.f ? za::min(look.level * (body ? 0.3f : 0.6f), 1.f) : 0.f;
    return strength > 0.f ? -2.f - 2.f * look.code - strength : 0.f; // (vr_glsl.h QVR_ALIAS_FS_GLOW decodes it)
}

PowerupLook powerupLookOf(int items)
{
    return view_detail::viewLookOf(items);
}

void otherQuadArcs(int player, const glm::vec3 wrist[2], const glm::vec3 along[2])
{
    shock::otherArmArcs(wrist,
                        along,
                        static_cast<unsigned>(host_framecount) * 2654435761u + static_cast<unsigned>(player) * 40503u,
                        5,
                        0.2f);
}

void bareLight(const entity_t* e, float lightcolor[3])
{
    if (e == &entities().body.ent)
    {
        bareLit().color = {lightcolor[0], lightcolor[1], lightcolor[2]};
        return;
    }
    for (int hand = 0; hand < 2; hand++)
    {
        if (e == &entities().hand[hand].ent)
        {
            bareLit().hand[hand] = {lightcolor[0], lightcolor[1], lightcolor[2]};
        }
    }
    if (bareLitHand(e) >= 0)
    {
        geom::store(bareLit().color, lightcolor);
    }
}

bool keepsBareLight(const entity_t* e)
{
    return drawnBare() && e == &entities().body.ent;
}

bool isJointedHand(const entity_t* e)
{
    return e == &entities().hand[0].ent || e == &entities().hand[1].ent;
}

void bareShade(const entity_t* e, float lightdir[4], float ambient[6][4])
{
    if (e == &entities().body.ent)
    {
        bareLit().frame = host_framecount;
        for (int k = 0; k < 4; k++)
        {
            bareLit().dir[k] = lightdir[k];
        }
        for (int f = 0; f < 6; f++)
        {
            for (int k = 0; k < 4; k++)
            {
                bareLit().ambient[f][k] = ambient[f][k];
            }
        }
        return;
    }
    if (bareLitHand(e) < 0)
    {
        return;
    }
    for (int k = 0; k < 4; k++)
    {
        lightdir[k] = bareLit().dir[k];
    }
    for (int f = 0; f < 6; f++)
    {
        for (int k = 0; k < 3; k++)
        {
            ambient[f][k] = bareLit().ambient[f][k];
        }
    }
    ambient[0][3] = bareLit().ambient[0][3]; // how much it applies, how much of the directional shading stays (the rest
    ambient[1][3] = bareLit().ambient[1][3]; // of the .w are a morph's: the hand's own)
}

bool skinTint(const entity_t* e, float tint[4], float range[4])
{
    if (!drawnBare())
    {
        return false;
    }
    for (int hand = 0; hand < 2; hand++)
    {
        const entity_t* he = &entities().hand[hand].ent;
        if ((e == he || cloneSource(e) == he) && rigHands()[hand].drawn)
        {
            // The jointed hand's end inside the arm (behind its wrist ring: make_hand_rig.py's first palm ring and the
            // thumb's base) folded onto the wrist's middle line (the alias shader's QVR_ALIAS_VS_HANDFOLD): the bare
            // forearm fits the hand's wrist closely, and that end would come out through its skin as the wrist bends.
            // Its skin also fades out of the wrist's shared look (wristSkin, as the arm's lip has it over the hand: the
            // two the same wherever either shows, no edge where the lip ends) by how far past the wrist each point is
            // in its rest pose (make_vrbody.py HAND_SEAM_*: rig x, the thumb's base with the palm round it: armseams2):
            // tint.w -(1 + the fade's length); range.w where it starts (the shader's QVR_ALIAS_FS_SKINTINT).
            constexpr float foldBehind = 0.2f; // hand units behind the wrist
            tint[0]                    = wristSkin[0];
            tint[1]                    = wristSkin[1];
            tint[2]                    = wristSkin[2];
            tint[3]                    = -1.f - (bodybare::handSeamX1 - bodybare::handSeamX0);
            range[0]                   = handrig::data::wrist[0] - foldBehind;
            range[1]                   = handrig::data::wrist[1];
            range[2]                   = handrig::data::wrist[2];
            range[3]                   = bodybare::handSeamX0;
            return true;
        }
    }
    if (e != &entities().body.ent && cloneSource(e) != &entities().body.ent)
    {
        return false;
    }
    // make_vrbody.py (bare): the arms' skin block (u 0 .. 0.5, v 0 .. 0.4 less its 4-texel pad), the forearm's rings 1/9
    // of its height apart; the skin turns from the ring at 0.19 m (8/9) to the wrist's ring into the wrist's shared look
    // (wristSkin: the jointed hand's clean skin round its wrist, its painted detail and relief faded out) and is all of
    // it over the base of the hand, where the hand under the lip has the same look (armseams: no edge where it ends).
    constexpr float pad = bodybare::skinPad, blockV = bodybare::skinBlockV - 2.f * pad;
    constexpr float lipVpos = bodybare::lipVpos; // the wrist's ring
    tint[0]                 = wristSkin[0];
    tint[1]                 = wristSkin[1];
    tint[2]                 = wristSkin[2];
    tint[3]                 = 1.f;
    range[0]                = bodybare::skinBlockU;
    range[1]                = pad + blockV * (8.f / 9.f);
    range[2]                = pad + blockV * lipVpos;
    range[3]                = bodybare::skinBlockV;
    return true;
}

SkinLook ownLook()
{
    SkinLook l;
    l.tone      = vr_skin_tone.value;
    l.gloves    = static_cast<int>(CLAMP(0.f, vr_gloves.value, 2.f));
    l.glove     = glm::vec3{vr_glove_hue.value, vr_glove_saturation.value, vr_glove_lightness.value};
    l.nails     = vr_nails.value > 0.f;
    l.nail      = glm::vec3{vr_nail_hue.value, vr_nail_saturation.value, vr_nail_lightness.value};
    l.nailGloss = vr_nail_gloss.value;
    l.bare      = drawnBare();
    return l;
}

int viewLookOf(const entity_t* e, SkinLook& look)
{
    if (const entity_t* body = shoulderBody(e))
    {
        e = body; // (a body's shoulder joins: its look, its clothes' colour)
    }
    int kind = 0;
    if (e == &entities().body.ent || cloneSource(e) == &entities().body.ent)
    {
        kind = 2;
    }
    for (int hand = 0; hand < 2 && !kind; hand++)
    {
        const entity_t* he = &entities().hand[hand].ent;
        if ((e == he || cloneSource(e) == he) && rigHands()[hand].drawn)
        {
            kind = 1;
        }
    }
    if (kind)
    {
        look = ownLook();
        return kind;
    }
    if (const int demo = caldemo::lookKind(e))
    {
        look = ownLook(); // (the calibration figure: your own body)
        return demo;
    }
    return mpavatar::lookOf(e, look); // (another player's hands and body: his own look)
}

int lookOf(const entity_t* e, SkinLook& look)
{
    return viewLookOf(e, look);
}

int skinTone(const entity_t* e, float tone[4])
{
    SkinLook        look;
    const int       kind   = viewLookOf(e, look);
    const float     amount = CLAMP(-1.f, look.tone, 1.f);
    const glm::vec3 colour = amount < 0.f ? glm::mix(glm::vec3{1.f}, glm::vec3{0.22f, 0.15f, 0.12f}, -amount)
                                          : glm::mix(glm::vec3{1.f}, glm::vec3{1.4f, 1.35f, 1.3f}, amount);
    geom::store(colour, tone);
    tone[3] = kind && amount != 0.f ? 1.f : 0.f;
    return kind;
}

int gloveLook(const entity_t* e, float glove[4], float cuff[4])
{
    SkinLook  look;
    const int kind = viewLookOf(e, look);
    const int mode = za::clamp(look.gloves, 0, 2);
    glove[0] = glove[1] = glove[2] = glove[3] = 0.f;
    cuff[0] = cuff[1] = cuff[2] = cuff[3] = 0.f;
    if (!kind || !mode)
    {
        return 0;
    }
    const glm::vec3 colour = hsl(look.glove.x, CLAMP(0.f, look.glove.y, 1.f), CLAMP(0.f, look.glove.z, 1.f));
    geom::store(colour, glove);
    glove[3] = static_cast<float>(mode); // the skin mask's channel: G fingerless, B full (make_skin_masks.py)
    if (kind == 2)
    {
        if (!look.bare)
        {
            glove[3] = 0.f; // the bracers cover the wrist: nothing of the glove on the body
            return 0;
        }
        gloveCuffRange(cuff);
    }
    return kind;
}

void gloveCuffRange(float cuff[4])
{
    // The cuff over a bare forearm's end: the arms' skin block (make_vrbody.py: its rings 1/9 of the block's height
    // apart, the forearm's last 0.14 m over 2 of them, the wrist at lipVpos and the lip over the hand at 1) from
    // cuffBack metres behind the wrist to the lip, a hem cuffHem wide along its edge.
    constexpr float cuffBack = 0.045f, cuffHem = 0.006f;
    constexpr float pad = bodybare::skinPad, blockV = bodybare::skinBlockV - 2.f * pad;
    constexpr float perMetre = 2.f / 0.14f / 9.f; // the block's v (0..1) a metre along the forearm's end
    const float     start    = bodybare::lipVpos - cuffBack * perMetre;
    cuff[0]                  = bodybare::skinBlockU;
    cuff[1]                  = pad + blockV * start;
    cuff[2]                  = pad + blockV * (start + cuffHem * perMetre);
    cuff[3]                  = bodybare::skinBlockV;
}

bool nailLook(const entity_t* e, float nails[4])
{
    nails[0] = nails[1] = nails[2] = nails[3] = 0.f;
    SkinLook look;
    if (viewLookOf(e, look) != 1 || !look.nails)
    {
        return false;
    }
    const glm::vec3 colour = hsl(look.nail.x, CLAMP(0.f, look.nail.y, 1.f), CLAMP(0.f, look.nail.z, 1.f));
    geom::store(colour, nails);
    nails[3] = 1.f + CLAMP(0.f, look.nailGloss, 1.f);
    return true;
}

void printLook(const char* what, int ent, int part, const entity_t* e)
{
    float     tone[4], glove[4], cuff[4], nails[4];
    const int kind = skinTone(e, tone);
    (void)gloveLook(e, glove, cuff);
    (void)nailLook(e, nails);
    // (clothhue: his body's clothes as drawn: their colour and 1 dyed, 0 as before)
    float      rows[4][4]{};
    const bool clothes = playercolour::clothesRows(e, rows);
    Con_Printf(
        "%s: ent=%d part=%d kind=%d tone=%.4f %.4f %.4f %.4f glove=%.4f %.4f %.4f %.4f nails=%.4f %.4f %.4f %.4f "
        "clothes=%.4f %.4f %.4f %d\n",
        what,
        ent,
        part,
        kind,
        tone[0],
        tone[1],
        tone[2],
        tone[3],
        glove[0],
        glove[1],
        glove[2],
        glove[3],
        nails[0],
        nails[1],
        nails[2],
        nails[3],
        rows[0][0],
        rows[0][1],
        rows[0][2],
        clothes ? 1 : 0);
}

void printOwnLooks(int ent)
{
    printLook("mp_look_own", ent, 0, &entities().hand[HAND_OFF].ent);
    printLook("mp_look_own", ent, 1, &entities().hand[HAND_MAIN].ent);
    printLook("mp_look_own", ent, 2, &entities().body.ent);
}

int skinMaskWanted(const entity_t* e)
{
    float     tone[4], glove[4], cuff[4], nails[4];
    const int kind = skinTone(e, tone);
    return kind && (tone[3] != 0.f || gloveLook(e, glove, cuff) || nailLook(e, nails)) ? kind : 0;
}

bool heldRoundRef(int hand, glm::vec3& out, float* radius)
{
    const int num = hand == 0 || hand == 1 ? held::heldEntity(hand) : 0;
    if (num <= 0 || num >= cl_max_edicts || !cl_entities[num].model)
    {
        return false;
    }
    const entity_t& e = cl_entities[num];
    out               = geom::vec(e.origin);
    if (radius)
    {
        *radius = -1.f; // (a shell: its middle, no radius of its own)
    }
    for (const MagProp& m : magProps)
    {
        if (!ZA_STRCMP(e.model->name, m.model))
        {
            ViewEntity tmp;
            tmp.ent     = e;
            tmp.visible = true;
            out = modelPoint(tmp, glm::vec3{m.offset[0]->value, m.offset[1]->value, m.top + m.offset[2]->value});
            if (radius)
            {
                *radius = za::max(m.radius->value, 0.f);
            }
        }
    }
    if ((modelmeta::has(e.model, modelmeta::Trait::LiveRound) || modelmeta::isQuakeGrenade(e.model)) &&
        !ZA_STRSTR(e.model->name, "prox"))
    {
        // A launcher's rocket or grenade (QC VR_Reload_RoundRef): its butt, its model's back end along its axis (its
        // +x; the multi-grenade's progs/mervup.mdl stands along its z: its bottom).
        ViewEntity tmp;
        tmp.ent     = e;
        tmp.visible = true;
        out         = modelPoint(tmp,
                                 modelmeta::is(e.model, modelmeta::Id::Mervup) ? glm::vec3{0.f, 0.f, e.model->mins[2]}
                                                                               : glm::vec3{e.model->mins[0], 0.f, 0.f});
    }
    return true;
}

ModelSpace::ModelSpace(const ViewEntity& ve) : origin_{ve.ent.origin[0], ve.ent.origin[1], ve.ent.origin[2]}
{
    const entity_t& e = ve.ent;
    alias_            = e.model && e.model->type == mod_alias;
    if (!alias_)
    {
        return;
    }
    render::anchorMatrix(ve, glm::vec3{0.f}, m_);
    // anchorMatrix ends with the model's own scale and origin: undone for a point in model space (point).
    const auto* hdr = static_cast<const aliashdr_t*>(Mod_Extradata(e.model));
    scaleOrigin_    = {hdr->scale_origin[0], hdr->scale_origin[1], hdr->scale_origin[2]};
    scale_          = {hdr->scale[0], hdr->scale[1], hdr->scale[2]};
}

glm::vec3 ModelSpace::point(const glm::vec3& p) const
{
    if (!alias_)
    {
        return origin_;
    }
    const float*    m = m_;
    const glm::vec3 v{(p.x - scaleOrigin_.x) / scale_.x,
                      (p.y - scaleOrigin_.y) / scale_.y,
                      (p.z - scaleOrigin_.z) / scale_.z};
    return {m[0] * v.x + m[4] * v.y + m[8] * v.z + m[12],
            m[1] * v.x + m[5] * v.y + m[9] * v.z + m[13],
            m[2] * v.x + m[6] * v.y + m[10] * v.z + m[14]};
}

glm::vec3 modelPoint(const ViewEntity& ve, const glm::vec3& point)
{
    return ModelSpace{ve}.point(point);
}

namespace
{
// A point of an entity's model's byte space (anchor::posedAnchor's) through its matrix (render::anchorMatrix's).
[[nodiscard]] glm::vec3 bytePoint(const float m[16], const glm::vec3& v)
{
    return {m[0] * v.x + m[4] * v.y + m[8] * v.z + m[12],
            m[1] * v.x + m[5] * v.y + m[9] * v.z + m[13],
            m[2] * v.x + m[6] * v.y + m[10] * v.z + m[14]};
}

// anchorPosition's, the anchor moved `shift` in the model's byte space.
[[nodiscard]] glm::vec3 shiftedAnchor(const ViewEntity& ve, const char* anchor, const glm::vec3& extra, const glm::vec3& shift)
{
    const entity_t& e = ve.ent;
    if (!e.model || e.model->type != mod_alias)
    {
        return {e.origin[0], e.origin[1], e.origin[2]};
    }
    float m[16];
    render::anchorMatrix(ve, extra, m);
    return bytePoint(m, anchor::posedAnchor(e, anchor, ve.zeroBlend) + shift);
}

[[nodiscard]] glm::vec3 shiftedAnchor(
    const entity_t&  e,
    bool             mirrored,
    float            zeroBlend,
    const char*      anchor,
    const glm::vec3& extra,
    const glm::vec3& shift)
{
    if (const ViewEntity* ve = find(&e))
    {
        return shiftedAnchor(*ve, anchor, extra, shift);
    }
    if (!e.model || e.model->type != mod_alias)
    {
        return {e.origin[0], e.origin[1], e.origin[2]};
    }
    float m[16];
    render::entityMatrix(e, mirrored, e.scale ? e.scale : ENTSCALE_DEFAULT, extra, m);
    return bytePoint(m, anchor::posedAnchor(e, anchor, zeroBlend) + shift);
}

} // namespace

glm::vec3 anchorPosition(const ViewEntity& ve, const char* anchor, const glm::vec3& extra)
{
    return shiftedAnchor(ve, anchor, extra, glm::vec3{0.f});
}

glm::vec3 anchorPosition(const entity_t& e, bool mirrored, float zeroBlend, const char* anchor, const glm::vec3& extra)
{
    return shiftedAnchor(e, mirrored, zeroBlend, anchor, extra, glm::vec3{0.f});
}

glm::vec3 screenPosition(const ViewEntity& ve, const char* anchor, const glm::vec3& extra)
{
    return shiftedAnchor(ve, anchor, extra, nailslide::screenShift(ve.ent, anchor, ve.zeroBlend));
}

glm::vec3 screenPosition(const entity_t& e, bool mirrored, float zeroBlend, const char* anchor, const glm::vec3& extra)
{
    return shiftedAnchor(e, mirrored, zeroBlend, anchor, extra, nailslide::screenShift(e, anchor, zeroBlend));
}

glm::vec3 vertexPosition(const ViewEntity& ve, int vertex)
{
    const entity_t& e = ve.ent;
    if (!e.model || e.model->type != mod_alias)
    {
        return {e.origin[0], e.origin[1], e.origin[2]};
    }
    float m[16];
    render::anchorMatrix(ve, glm::vec3{0.f}, m);
    return bytePoint(m, anchor::posedVertex(e, vertex, ve.zeroBlend));
}

// QVR flashlight on guns (round 20).
bool weaponMount(int hand, WeaponMount& out)
{
    const ViewEntity& ve   = entities().weapon[hand];
    const int         slot = weapons::slotForModel(ve.ent.model);
    if (!ve.visible || !ve.ent.model || slot < 0 || isHandModel(ve.ent.model))
    {
        return false;
    }
    out.model    = ve.ent.model;
    out.pos      = drawnAs()[hand].pos;
    out.rot      = drawnAs()[hand].rot;
    out.mirrored = drawnAs()[hand].mirrored;
    out.slot     = slot;
    out.hand     = hand;
    out.muzzle   = anchorPosition(ve,
                                  weapons::anchor(slot, Key::MuzzleAnchor),
                                  weapons::vec(slot, Key::MuzzleOffsetX, Key::MuzzleOffsetY, Key::MuzzleOffsetZ));
    return true;
}

bool muzzleWithOffset(int hand, const glm::vec3& offset, glm::vec3& out)
{
    const ViewEntity& ve   = entities().weapon[hand];
    const int         slot = weapons::slotForModel(ve.ent.model);
    if (!ve.visible || !ve.ent.model || slot < 0 || isHandModel(ve.ent.model))
    {
        return false;
    }
    out = anchorPosition(ve, weapons::anchor(slot, Key::MuzzleAnchor), offset);
    return true;
}

int ammoPouchCells()
{
    return ammoPouchPlaced() && entities().ammoPouch.ent.model && (cl.stats[protocol::STAT_QVR_POUCHKIND] & 7) == 4 &&
                   cl.stats[protocol::STAT_QVR_POUCHCOUNT] > 0
               ? ammoPouchItems()
               : 0;
}

int ammoPouchItemCount()
{
    return ammoPouchPlaced() ? ammoPouchItems() : 0;
}

bool ammoPouchCentre(glm::vec3& at)
{
    const ViewEntity& pouch = entities().ammoPouch;
    if (!pouch.visible || !pouch.ent.model)
    {
        return false;
    }
    // make_ammo_pouch.py/make_pouch.py: the leather's outline middle is BACK_X + depth * 0.45, z -2.3..1.5; its depth
    // the frame's (pouchitems::shapeOf).
    at = modelPoint(pouch, {0.1f + pouchitems::shapeOf(pouch.ent.frame).depth * 0.45f, 0.f, -0.4f});
    return true;
}

namespace
{
// Round `j` drawn in the ammo pouch: its top's middle (its model's highest, along its +z) and its up (world).
void pouchItemTop(int j, glm::vec3& top, glm::vec3& up)
{
    const ViewEntity& ve = entities().ammoPouchItem[j];
    const float       h  = ve.ent.model ? ve.ent.model->maxs[2] : 0.f;
    top                  = modelPoint(ve, {0.f, 0.f, h});
    const glm::vec3 d    = modelPoint(ve, {0.f, 0.f, h + 1.f}) - top;
    up                   = glm::length(d) > 1e-6f ? glm::normalize(d) : glm::vec3{0.f, 0.f, 1.f};
}
} // namespace

bool ammoPouchCell(int index, glm::vec3& at, glm::vec3& up)
{
    if (!entities().ammoPouch.visible || index < 0 || index >= ammoPouchCells())
    {
        return false;
    }
    pouchItemTop(index, at, up); // (its copper contact)
    return true;
}

bool ammoPouchRounds(glm::vec3 (&box)[4])
{
    const ViewEntity& pouch = entities().ammoPouch;
    if (!ammoPouchPlaced() || !pouch.ent.model)
    {
        return false;
    }
    const glm::vec3& mid  = pouchRoundsMid;
    const glm::vec3& half = pouchRoundsHalf;
    const ModelSpace m{pouch};
    box[0] = m.point(mid);
    box[1] = m.point(mid + glm::vec3{half.x, 0.f, 0.f}) - box[0];
    box[2] = m.point(mid + glm::vec3{0.f, half.y, 0.f}) - box[0];
    box[3] = m.point(mid + glm::vec3{0.f, 0.f, half.z}) - box[0];
    return true;
}

int ammoPouchMagSlots(glm::vec3 (&top)[pouchitems::magsMost], glm::vec3& up)
{
    glm::vec3 box[4];
    const int kind = cl.stats[protocol::STAT_QVR_POUCHKIND] & 23; // (its 16: the nail pistol's magazines)
    if ((kind & 7) < 2 || (kind & 7) > 4 || !ammoPouchRounds(box))
    {
        return 0;
    }
    // (QC vr_reload.qc VR_Reload_PouchMagTop, the same way: through the rounds' box.)
    const int n = pouchitems::magsShown(kind, cl.stats[protocol::STAT_QVR_POUCHCOUNT]);
    up          = glm::length(box[3]) > 1e-6f ? glm::normalize(box[3]) : glm::vec3{0.f, 0.f, 1.f};
    for (int j = 0; j < n; j++)
    {
        const glm::vec2 at = pouchitems::magSlot(kind, j, n);
        top[j]             = box[0] + box[1] * ((at.x - pouchRoundsMid.x) / pouchRoundsHalf.x) +
                             box[2] * ((at.y - pouchRoundsMid.y) / pouchRoundsHalf.y) +
                             box[3] * ((pouchitems::magTop - pouchRoundsMid.z) / pouchRoundsHalf.z);
    }
    return n;
}

int ammoPouchMags(glm::vec3 (&top)[pouchitems::magsMost], glm::vec3& up)
{
    const int kind = cl.stats[protocol::STAT_QVR_POUCHKIND] & 7;
    if (!ammoPouchPlaced() || !entities().ammoPouch.ent.model || kind < 2 || kind > 4) // (the nail pistol's: 2)
    {
        return 0;
    }
    // (As drawn: each magazine's own model, wobbling.)
    const int n = za::min(ammoPouchItems(), pouchitems::magsMost);
    for (int j = 0; j < n; j++)
    {
        pouchItemTop(j, top[j], up);
    }
    return n;
}

const ViewEntity* heldWeapon(int hand)
{
    if (hand < 0 || hand > 1)
    {
        return nullptr;
    }
    const ViewEntity& ve     = entities().weapon[hand];
    const bool        weapon = ve.visible && ve.ent.model && ve.ent.model->type == mod_alias &&
                               weapons::slotForModel(ve.ent.model) >= 0 && !isHandModel(ve.ent.model);
    return weapon ? &ve : nullptr;
}

bool holsterPoint(int stat, glm::vec3& at)
{
    for (int h = 0; h < HolsterCount; h++)
    {
        if (static_cast<int>(bodyHolster[h]) == stat && holsterSeen()[h].placed >= host_framecount - 1)
        {
            at = holsterSeen()[h].loops;
            return true;
        }
    }
    return false;
}

entity_t* holsteredWeapon(int stat)
{
    for (int h = 0; h < HolsterCount; h++)
    {
        ViewEntity& ve = entities().holster[h];
        if (static_cast<int>(bodyHolster[h]) == stat && holsterLive()[h] && ve.visible && ve.ent.model &&
            ve.ent.model->type == mod_alias)
        {
            return &ve.ent;
        }
    }
    return nullptr;
}

namespace
{
// The worn gear's models (VrDrawnGear::model: 1 + the index here).
const char* const gearModelNames[] =
    {"progs/legholster.mdl", "progs/vrgadget.mdl", "progs/vrgadget_strap.mdl", "progs/vrpouch.mdl", "progs/vrpouch_ammo.mdl"};
constexpr int gearModelCount = static_cast<int>(sizeof(gearModelNames) / sizeof(gearModelNames[0]));
} // namespace

bool handModel(const qmodel_t* model)
{
    return isHandModel(model);
}

qmodel_t* gearModel(int index)
{
    return index >= 1 && index <= gearModelCount ? viewModel(gearModelNames[index - 1]) : nullptr;
}

qmodel_t* holsterOnOther(
    int              holster,
    const glm::vec3& pos,
    const glm::vec3& out,
    const glm::vec3& surfaceUp,
    float            clearance,
    float            yaw,
    const qmodel_t*  weapon,
    GearDraw&        sheath,
    GearDraw&        gun)
{
    const bool shoulder = holster == body::LeftShoulder || holster == body::RightShoulder;
    const bool mirrored = holster == body::LeftHip || holster == body::LeftUpper || holster == body::LeftShoulder;
    const bool upper    = holster == body::LeftUpper || holster == body::RightUpper;
    qmodel_t* const slotModel = vr_leg_holster_model_enabled.value && !shoulder ? viewModel("progs/legholster.mdl") : nullptr;
    body::HolsterPlate plate;
    plate.out       = out;
    plate.up        = surfaceUp;
    plate.clearance = clearance; // (fbmisc1123: as yours, the sheath's back on the surface)
    HolsterPose pose = shoulder ? holsterOnBack(pos, yaw, mirrored) : holsterOnBody(pos, plate, mirrored, upper, slotModel);
    // (mpbothands) The weapon in it by its own Holstered pose, as yours (poseHolstered, in the holster's frame: off the
    // body, up, outwards); turned as yours stand (holsterTurnStanding). (vrnotes1122a) The frame as yours
    // (drawHolsters): the plate's out and up, outwards the body's side; the shoulders' out down the back.
    glm::vec3 fwd, right, up;
    hands::angleVectors({0.f, yaw, 0.f}, fwd, right, up);
    HolsterFrame frame = holsterFrame(shoulder ? -fwd : out, shoulder ? up : surfaceUp, mirrored ? -right : right);
    // (the turns yours take standing, as a player drew his) (fbmisc1123) holsterTurnStanding takes a drawn holster's index
    // (bodyHolster's order), not body::Holster's: given this, the hips took the uppers' turns (pitch 40, yaw 20, roll -60),
    // the uppers the shoulders' and the shoulders the hips': every copy's guns and sheaths turned 65-85 degrees off yours.
    int drawnIndex = 0;
    for (int h = 0; h < HolsterCount; h++)
    {
        drawnIndex = static_cast<int>(bodyHolster[h]) == holster ? h : drawnIndex;
    }
    turnHolster(pose, pos, frame, holsterTurnStanding(drawnIndex));
    const weapons::HolsterKind kind = shoulder ? weapons::HolsterKind::Shoulder
                                      : upper  ? weapons::HolsterKind::Upper
                                               : weapons::HolsterKind::Hip;
    poseHolstered(pose, frame, weapons::holsteredPose(weapons::slotForModel(weapon), kind));
    sheath.model    = slotModel;
    sheath.origin   = pose.slotPos;
    sheath.angles   = pose.slotAngles;
    sheath.mirrored = mirrored;
    gun.origin      = pose.weaponPos;
    gun.angles      = pose.weaponAngles;
    gun.mirrored    = mirrored;
    return slotModel;
}

int posePouchItems(const ViewEntity& pouch, bool placed, int kind, int count, int kind2, int count2, ViewEntity (&out)[pouchitems::most])
{
    return view_detail::posePouchItemsIn(pouch, placed, kind, count, kind2, count2, out);
}

void netGear(VrDrawnGear& out)
{
    out              = VrDrawnGear{};
    const auto piece = [&](int i, const ViewEntity& ve)
    {
        if (!ve.visible || !ve.ent.model || ve.ent.model->type != mod_alias || ENTALPHA_DECODE(ve.ent.alpha) <= 0.f)
        {
            return;
        }
        int index = 0; // (the view's own models, never the server's: by gearModelNames)
        for (int k = 0; k < gearModelCount && !index; k++)
        {
            index = !ZA_STRCMP(ve.ent.model->name, gearModelNames[k]) ? k + 1 : 0;
        }
        if (index <= 0)
        {
            return;
        }
        out.shown     = static_cast<za::U16>(out.shown | (1 << i));
        out.mirrored  = static_cast<za::U16>(out.mirrored | (ve.mirrored ? 1 << i : 0));
        out.model[i]  = static_cast<za::U16>(index);
        out.frame[i]  = static_cast<za::U8>(za::clamp(ve.ent.frame, 0, 255));
        out.skin[i]   = static_cast<za::U8>(za::clamp(ve.ent.skinnum, 0, 255));
        out.scale[i]  = static_cast<za::U8>(za::clamp(static_cast<int>(ve.scale.x * 32.f + 0.5f), 1, 255));
        out.origin[i] = glm::vec3{ve.ent.origin[0], ve.ent.origin[1], ve.ent.origin[2]};
        out.angles[i] = glm::vec3{ve.ent.angles[0], ve.ent.angles[1], ve.ent.angles[2]};
    };
    for (int h = 0; h < HolsterCount; h++)
    {
        piece(static_cast<int>(bodyHolster[h]), entities().holsterSlot[h]);
    }
    piece(VrDrawnGear::gadget, entities().gadget);
    piece(VrDrawnGear::strap, entities().gadgetStrap[0]);
    piece(VrDrawnGear::strap + 1, entities().gadgetStrap[1]);
    piece(VrDrawnGear::pouch, entities().pouch);
    piece(VrDrawnGear::ammoPouch, entities().ammoPouch);
    out.wrist = static_cast<za::U8>(hands::gadgetHand() == HAND_MAIN ? 1 : 0); // (the move sends its pieces from it)
}

void netHolsters(VrDrawnHolsters& out)
{
    out = VrDrawnHolsters{};
    for (int h = 0; h < HolsterCount; h++)
    {
        const HolsterSeen& seen = holsterSeen()[h];
        if (seen.placed < host_framecount - 1)
        {
            continue; // (not drawn lately: no body, dead)
        }
        out.valid            = true;
        const int stat       = static_cast<int>(bodyHolster[h]);
        out.at[stat]         = seen.pivot;
        const ViewEntity& ve = entities().holster[h];
        if (!holsterLive()[h] || !ve.visible || !ve.ent.model || ve.ent.model->type != mod_alias)
        {
            continue;
        }
        int index = 0;
        for (int i = 1; i < MAX_MODELS && cl.model_precache[i] && !index; i++)
        {
            index = cl.model_precache[i] == ve.ent.model ? i : 0;
        }
        if (index > 0) // (a model the server has not precached: others can't name it)
        {
            out.weapons      = static_cast<za::U8>(out.weapons | (1 << stat));
            out.mirrored     = static_cast<za::U8>(out.mirrored | (ve.mirrored ? 1 << stat : 0));
            out.model[stat]  = static_cast<za::U16>(index);
            out.frame[stat]  = static_cast<za::U8>(za::clamp(ve.ent.frame, 0, 255));
            out.skin[stat]   = static_cast<za::U8>(za::clamp(ve.ent.skinnum, 0, 255));
            out.origin[stat] = glm::vec3{ve.ent.origin[0], ve.ent.origin[1], ve.ent.origin[2]};
            out.angles[stat] = glm::vec3{ve.ent.angles[0], ve.ent.angles[1], ve.ent.angles[2]};
        }
    }
}

const ViewEntity* holsterGun(int index)
{
    if (index < 0 || index >= HolsterCount)
    {
        return nullptr;
    }
    const ViewEntity& ve = entities().holster[index];
    return holsterLive()[index] && ve.visible && ve.ent.model && ve.ent.model->type == mod_alias ? &ve : nullptr;
}

int holsterFlags(int index)
{
    return index < 0 || index >= HolsterCount ? 0 : holsterStat(index, protocol::STAT_QVR_HOLSTERWEAPONFLAGS0);
}

int gunPartsOf(const entity_t* gun, entity_t* out[2])
{
    if (!gun)
    {
        return 0;
    }
    const auto both = [&](ViewEntity& frame, ViewEntity& barrels)
    {
        int n = 0;
        if (frame.visible)
        {
            out[n++] = &frame.ent;
        }
        if (barrels.visible)
        {
            out[n++] = &barrels.ent;
        }
        return n;
    };
    for (int hand = 0; hand < 2; hand++)
    {
        if (gun == &entities().weapon[hand].ent)
        {
            if (entities().pumpBody[hand].visible) // (the shotgun's auto pump stroking: setupPumps)
            {
                return both(entities().pumpBody[hand], entities().pump[hand]);
            }
            if (rvHands()[hand].parts) // (the heavy revolver: its frame and cylinder, the gun's skin)
            {
                return both(entities().rvFrame[hand], entities().rvCyl[hand]);
            }
            return ssgHands()[hand].parts ? both(entities().ssgFrame[hand], entities().ssgBarrels[hand]) : 0;
        }
    }
    for (int h = 0; h < HolsterCount; h++)
    {
        if (gun == &entities().holster[h].ent)
        {
            return ssgHolsters()[h].parts ? both(entities().holsterSsgFrame[h], entities().holsterSsgBarrels[h]) : 0;
        }
    }
    for (int i = 0; i < maxWorldSsgs; i++)
    {
        if (gun == worldSsgSource()[i])
        {
            return both(entities().worldSsgFrame[i], entities().worldSsgBarrels[i]);
        }
    }
    for (int hand = 0; hand < 2; hand++)
    {
        if (gun == rvEmbeddedSource()[hand]) // (embedghost: a stuck revolver held, drawn in the hand's revolver parts)
        {
            return both(entities().rvFrame[hand], entities().rvCyl[hand]);
        }
    }
    return 0;
}

const entity_t* gunPartSource(const entity_t* part)
{
    if (!part)
    {
        return nullptr;
    }
    for (int hand = 0; hand < 2; hand++)
    {
        if (part == &entities().rvFrame[hand].ent || part == &entities().rvCrane[hand].ent ||
            part == &entities().rvCyl[hand].ent)
        {
            return rvEmbeddedSource()[hand] ? rvEmbeddedSource()[hand] : &entities().weapon[hand].ent;
        }
        if (part == &entities().ssgFrame[hand].ent || part == &entities().ssgBarrels[hand].ent ||
            part == &entities().pumpBody[hand].ent || part == &entities().pump[hand].ent ||
            part == &entities().weaponMorph[hand].ent)
        {
            return &entities().weapon[hand].ent;
        }
    }
    for (int h = 0; h < HolsterCount; h++)
    {
        if (part == &entities().holsterSsgFrame[h].ent || part == &entities().holsterSsgBarrels[h].ent)
        {
            return &entities().holster[h].ent;
        }
    }
    for (int i = 0; i < maxWorldSsgs; i++)
    {
        if (part == &entities().worldSsgFrame[i].ent || part == &entities().worldSsgBarrels[i].ent)
        {
            return worldSsgSource()[i];
        }
    }
    return nullptr;
}

int handOf(const entity_t* e, bool& weapon)
{
    for (int hand = 0; hand < 2; hand++)
    {
        if (e == &entities().weapon[hand].ent || e == &entities().weaponMorph[hand].ent)
        {
            weapon = true;
            return hand;
        }
        if (e == &entities().hand[hand].ent)
        {
            weapon = false;
            return hand;
        }
    }
    return -1;
}

const entity_t* attachmentGun(const entity_t* e)
{
    for (int hand = 0; e && hand < 2; hand++)
    {
        if (e == &entities().attach[hand].ent)
        {
            return &entities().weapon[hand].ent;
        }
    }
    for (int h = 0; e && h < HolsterCount; h++)
    {
        if (e == &entities().holsterAttach[h].ent)
        {
            return &entities().holster[h].ent;
        }
    }
    for (int i = 0; e && i < maxWorldWeapons; i++)
    {
        if (e == &entities().worldAttach[i].ent)
        {
            return worldWeaponsNear()[i];
        }
    }
    return nullptr;
}

const entity_t* drawnAttachment(const entity_t* gun)
{
    const auto drawn = [](const ViewEntity& a) { return a.visible && a.ent.model ? &a.ent : nullptr; };
    for (int hand = 0; gun && hand < 2; hand++)
    {
        if (gun == &entities().weapon[hand].ent || gun == &entities().weaponMorph[hand].ent)
        {
            return drawn(entities().attach[hand]);
        }
    }
    for (int h = 0; gun && h < HolsterCount; h++)
    {
        if (gun == &entities().holster[h].ent)
        {
            return drawn(entities().holsterAttach[h]);
        }
    }
    for (int i = 0; gun && i < maxWorldWeapons; i++)
    {
        if (gun == worldWeaponsNear()[i])
        {
            return drawn(entities().worldAttach[i]);
        }
    }
    return nullptr;
}

int gunPartHand(const entity_t* e)
{
    for (int hand = 0; e && hand < 2; hand++)
    {
        for (const ViewEntity* ve :
             {&entities().weapon[hand],
              &entities().weaponMorph[hand],
              &entities().pumpBody[hand],
              &entities().pump[hand],
              &entities().ssgFrame[hand],
              &entities().ssgBarrels[hand],
              &entities().rvFrame[hand],
              &entities().rvCrane[hand],
              &entities().rvCyl[hand]})
        {
            if (e == &ve->ent)
            {
                return hand;
            }
        }
    }
    return -1;
}

bool weaponFrame(const hands::State& s, int hand, WeaponFrame& out)
{
    const ViewEntity& ve   = entities().weapon[hand];
    const int         slot = weapons::slotForModel(ve.ent.model);
    if (!ve.visible || !ve.ent.model || ve.ent.model->type != mod_alias || slot < 0 || isHandModel(ve.ent.model))
    {
        return false;
    }
    out.model         = ve.ent.model;
    const glm::vec3 o = modelPoint(ve, glm::vec3{0.f});
    out.modelToWorld  = glm::mat4{glm::vec4{modelPoint(ve, {1.f, 0.f, 0.f}) - o, 0.f},
                                  glm::vec4{modelPoint(ve, {0.f, 1.f, 0.f}) - o, 0.f},
                                  glm::vec4{modelPoint(ve, {0.f, 0.f, 1.f}) - o, 0.f},
                                  glm::vec4{o, 1.f}};
    glm::vec3         cp, cd;
    float             radius;
    const RigHand&    rh = rigHands()[hand];
    const ViewEntity& he = entities().hand[hand];
    out.fistFromRig      = rh.drawn && he.ent.model && grasp::gripChannel(rh.pose, cp, cd, radius);
    if (out.fistFromRig)
    {
        float m[16];
        render::entityMatrix(he.ent, he.mirrored, ENTSCALE_DEFAULT, glm::vec3{0.f}, m); // the rig as drawn
        out.fist = glm::vec3{glm::make_mat4(m) * glm::vec4{cp, 1.f}};
    }
    else
    {
        out.fist = hands::palmPoint(s, hand);
    }
    return true;
}

bool sameGun(const qmodel_t* a, const qmodel_t* b)
{
    return a == b || morphKind(a, b) >= 0;
}

} // namespace qvr::view

extern "C" int VR_HideViewModel()
{
    return hands::current().valid;
}

// A Ghost Hands hand (setupGhostHands): drawn as one solid translucent object, its nearest surface only (r_alias.c).
extern "C" int VR_AliasSolidGhost(const entity_t* e)
{
    return vr_ghost_hands_solid.value != 0.f && (e == &entities().ghostHand[0].ent || e == &entities().ghostHand[1].ent);
}

// Moves the view to the eye being rendered (see vr_stereo.cpp).
static void applyEyeView(const hands::State& s)
{
    if (stereo::isSpectator())
    {
        // The desktop window's spectator camera (vr_window.cpp): its projection is its own too (VR_OverrideProjection).
        const window::Camera& c = window::spectatorCamera();
        for (int i = 0; i < 3; i++)
        {
            r_refdef.vieworg[i]    = c.origin[i];
            r_refdef.viewangles[i] = c.angles[i];
        }
        r_refdef.fov_x = glm::degrees(2.f * za::atan(c.tanX));
        r_refdef.fov_y = glm::degrees(2.f * za::atan(c.tanY));
        return;
    }
    const int eye = stereo::eye();
    // An eye already through a teleporter the body has not crossed yet (or not yet through one it has): seen from the room
    // it is in (vr_portals_walk), not from behind the gate's surface -- that frame or two showed the gate's hidden back.
    glm::vec3 origin = s.eyeOrigin[eye], angles = s.eyeAngles[eye];
    portals::eyeThrough(glm::vec3{s.playerOrigin.x, s.playerOrigin.y, origin.z}, origin, angles);
    deathview::eyeView(s, eye, origin, angles); // dead, Immersive: in the ragdoll's head (vr_death_view)
    for (int i = 0; i < 3; i++)
    {
        r_refdef.vieworg[i]    = origin[i];
        r_refdef.viewangles[i] = angles[i];
    }

    // Only used for the near plane distance; the projection comes from the eye's FOV.
    const Fov& fov = frameState().eyes[eye].fov;
    r_refdef.fov_x = glm::degrees(fov.right - fov.left);
    r_refdef.fov_y = glm::degrees(fov.up - fov.down);
}

namespace view_detail
{
namespace
{
// Quake VR's grenade and proximity bomb models lack the smoke trail flag the old engine gave
// them when they loaded. Some of its heads (the dog's, the fiend's, the shambler's, the zombie's)
// lack the gib flag, so they left no blood trail: a head with no trail bleeds like a gib (the
// zombie's like a zombie's gibs). Dwell's bullet-hell shot has no flag at all: it gets the hell knight's flame trail, so
// it glows and streaks as an enemy shot does (vr_emissive.cpp, vr_bttrails.cpp).
// The world and the map load patchModelFlags last ran for: a new map can get the old one's qmodel_t (and its models
// reloaded, their flags reset), so the world pointer alone is not enough.
struct FlagsPatched
{
    const qmodel_t* world{nullptr};
    int             generation{-1};
};
FlagsPatched flagsPatchedFor;
} // namespace

} // namespace view_detail

static void patchModelFlags()
{
    FlagsPatched& done = flagsPatchedFor;
    if (cl.worldmodel == done.world && worldGeneration() == done.generation)
    {
        return;
    }
    done = {cl.worldmodel, worldGeneration()};
    for (int i = 1; i < MAX_MODELS && cl.model_precache[i]; i++)
    {
        qmodel_t* m = cl.model_precache[i];
        if (modelmeta::is(m, modelmeta::Id::Grenade) || modelmeta::is(m, modelmeta::Id::Proxbomb))
        {
            m->flags |= EF_GRENADE;
        }
        if (modelmeta::is(m, modelmeta::Id::DwHellBullet))
        {
            m->flags |= EF_TRACER2;
        }
        constexpr int trails = EF_ROCKET | EF_GRENADE | EF_GIB | EF_TRACER | EF_ZOMGIB | EF_TRACER2 | EF_TRACER3;
        if (m->type == mod_alias && modelmeta::has(m, modelmeta::Trait::Head) && !(m->flags & trails))
        {
            m->flags |= modelmeta::is(m, modelmeta::Id::HZombie) ? EF_ZOMGIB : EF_GIB;
        }
    }
}

namespace view_detail
{
namespace
{
// Knocks on the drawn hands (parried blows): the hand, and with it the weapon and the arm, is
// pushed along the blow and springs back, shaking (vr_parry_wobble scales it).
struct HandImpact
{
    double    time     = -1.0;
    float     strength = 0.f;
    glm::vec3 dir{0.f};
};
// seatlocal: the knocks on the current seat's own hands (seat::Part::HandImpact; the server's QVR_SVC_HANDIMPACT goes to
// the player who parried, read by his seat's client). One array for all seats shook Player 2's fists at Player 1's parry.
struct HandImpacts
{
    HandImpact hand[2];
};
[[nodiscard]] HandImpacts& handImpacts()
{
    return seat::part<HandImpacts>(seat::current(), seat::Part::HandImpact);
}

} // namespace

} // namespace view_detail

// A new map (VR_OnClientClearState). The client's time starts over with each map, so what is timed by it would
// act again when the new map's time reaches the old times (a parried blow's knock replaying its wobble on the
// drawn hand and its weapon, moving the weapon's far end and the melee's striking points); and what is eased
// from frame to frame (or solved from the last frame's solution, the grasp) starts from nothing, as on the first
// map: the same start on every map.
void view::resetClientState()
{
    drawblend::reset();
    embedPinsReset();
    for (HandImpact& h : handImpacts().hand)
    {
        h = HandImpact{};
    }
    for (ButtonState& b : buttonStates())
    {
        b = ButtonState{};
    }
    for (Morph& m : morphs())
    {
        m = Morph{};
    }
    for (RigHand& rh : rigHands())
    {
        rh.grasp = Grasp{};
        rh.held  = Held{}; // (a pointer into cl_entities, which the new map's client state replaces)
        for (auto& finger : rh.joints)
        {
            for (float& j : finger)
            {
                j = 0.f;
            }
        }
        rh.palm       = glm::vec3{0.f};
        rh.turn       = glm::quat{1.f, 0.f, 0.f, 0.f};
        rh.thumb      = glm::quat{1.f, 0.f, 0.f, 0.f};
        rh.jointsTime = -1.0;
        rh.pushed     = glm::vec3{0.f};
        rh.pushedTime = -1.0;
    }
    for (int h = 0; h < 2; h++)
    {
        for (int f = 0; f < FingerCount; f++)
        {
            fingerFrames()[h][f] = 0.f;
            fingerBias()[h][f]   = 0.f;
        }
        chosenGrip()[h]     = -1;
        chosenGripSlot()[h] = -1;
    }
    fingerFramesTime() = -1.0;
    forEachEntity([](view::ViewEntity& ve)
    {
        ve.lastModel = nullptr; // (its animation's lerp starts over: LERP_RESETANIM)
        ve.morph     = 0.f;
    });
}

namespace
{
// Forgotten when the client's state is cleared (vr_mem.hpp's resets): the view's per-hand states and the view entities'
// (a pointer into cl_entities).
mem::Reset viewClientStateReset{"view", mem::ResetEvent::ClientState, mem::ResetPhase::State, &view::resetClientState};
} // namespace

namespace view_detail
{
namespace
{
// The knock now: a position offset and an angle offset (degrees).
void impactOffset(int hand, glm::vec3& pos, glm::vec3& angles)
{
    pos                 = glm::vec3{0.f};
    angles              = glm::vec3{0.f};
    const HandImpact& h = handImpacts().hand[hand];
    const float       t = static_cast<float>(cl.time - h.time);
    if (h.time < 0.0 || t < 0.f || t > 0.6f)
    {
        return;
    }
    const float k     = h.strength * za::max(0.f, vr_parry_wobble.value);
    const float decay = za::exp(-t * 9.f);
    pos               = h.dir * (k * decay * za::sin(t * 38.f + 0.9f));
    angles            = glm::vec3{za::sin(t * 41.f), za::cos(t * 33.f), za::sin(t * 29.f)} * (k * 2.5f * decay);
}

} // namespace

} // namespace view_detail

bool view::handKnocked(int hand)
{
    glm::vec3 pos, angles;
    view_detail::impactOffset(za::clamp(hand, 0, 1), pos, angles);
    return glm::length(pos) > 0.f || glm::length(angles) > 0.f;
}

void view::parseHandImpact()
{
    const int   hand     = MSG_ReadByte();
    const float strength = MSG_ReadFloat();
    glm::vec3   dir;
    dir.x = MSG_ReadFloat();
    dir.y = MSG_ReadFloat();
    dir.z = MSG_ReadFloat();
    if (hand == HAND_OFF || hand == HAND_MAIN)
    {
        handImpacts().hand[hand] = {cl.time, strength, glm::length(dir) > 0.f ? glm::normalize(dir) : glm::vec3{0.f}};
    }
}

// Where each hand's palm is, as the empty jointed hand is drawn (hands::State::palmLocal: a cup hotspot is taken by the
// palm).
void updatePalmPoints(hands::State& s)
{
    for (int hand = 0; hand < 2; hand++)
    {
        s.palmValid[hand] = handrig::usable(viewModel(handrig::modelName()));
        if (!s.palmValid[hand])
        {
            continue;
        }
        const bool      mirrored = hand == HAND_OFF;
        const glm::vec3 freeRot  = basisAngles(
            anglesBasis(s.rot[hand]) * anglesBasis(weaponAngleOffsets(weapons::fistSlot(), mirrored)));
        const glm::vec3 d = palmAt(hand, s.pos[hand], freeRot, mirrored) - s.pos[hand];
        glm::vec3       f, r, u;
        hands::angleVectors(s.rot[hand], f, r, u);
        s.palmLocal[hand] = {glm::dot(d, f), glm::dot(d, r), glm::dot(d, u)};
    }
}

// Show Controller's preview of one controller: a Quest 3 (Touch Plus) controller, drawn translucent at the runtime's
// grip pose (OpenXR's grip/pose: the middle of the handle, x along it towards the thumb, y left, z towards the back of
// the hand), moved and turned by the preview's offsets (vr_show_controller_x .. _roll; the off hand's mirrored, or its
// own) to match the real one; its axes (red x, green y, blue z) at its point. Its shape, in centimetres of that frame:
// the handle (8 x 3.2 x 3.6), the head over its top (an oval face, level when the controller points ahead, 6.6 x 5.2,
// 1.4 thick) with the thumbstick on the thumb's side, and the trigger in front under the head. And, where the hand's
// own point differs from the pose the game tracks (the held weapon's Hand and Weapon Together), a yellow point joined
// to it. The preview's place: its point `c` (the middle of the handle) and its axes `b` (world).
void controllerPreviewPose(const hands::State& s, int hand, glm::vec3& c, glm::mat3& b)
{
    const bool  off    = hand == HAND_OFF;
    const bool  own    = off && vr_show_controller_off_own.value != 0.f;
    const float mirror = off && !own ? -1.f : 1.f;
    const glm::vec3
        move = own ? glm::vec3{vr_show_controller_off_x.value, vr_show_controller_off_y.value, vr_show_controller_off_z.value}
                   : glm::vec3{vr_show_controller_x.value, vr_show_controller_y.value * mirror, vr_show_controller_z.value};
    const glm::vec3 turn = own ? glm::vec3{vr_show_controller_off_pitch.value,
                                           vr_show_controller_off_yaw.value,
                                           vr_show_controller_off_roll.value}
                               : glm::vec3{vr_show_controller_pitch.value,
                                           vr_show_controller_yaw.value * mirror,
                                           vr_show_controller_roll.value * mirror};
    const float     cm   = 0.01f * units::metresToUnits();
    const glm::mat3 grip = anglesBasis(s.gripRot[hand]);
    c                    = s.gripPos[hand] + grip * move * cm;
    b                    = grip * anglesBasis({-turn.x, turn.y, turn.z}); // pitch up
}

void drawControllerPreview(const hands::State& s, int hand)
{
    const bool  off = hand == HAND_OFF;
    const float cm  = 0.01f * units::metresToUnits();
    glm::vec3   c;
    glm::mat3   b;
    controllerPreviewPose(s, hand, c, b);
    const auto      at = [&](float x, float y, float z) { return c + b * glm::vec3{x, y, z} * cm; };
    const glm::vec4 shell{0.85f, 0.9f, 1.f, 0.35f};
    const auto      line = [&](const glm::vec3& p, const glm::vec3& q) { lines::line(p, q, 0.12f, shell, shell); };

    // The handle: a box along x.
    glm::vec3 corner[8];
    for (int i = 0; i < 8; i++)
    {
        corner[i] = at((i & 1) ? 3.2f : -4.8f, (i & 2) ? 1.6f : -1.6f, (i & 4) ? 1.7f : -1.9f);
    }
    constexpr int edges[12][2] =
        {{0, 1}, {2, 3}, {4, 5}, {6, 7}, {0, 2}, {1, 3}, {4, 6}, {5, 7}, {0, 4}, {1, 5}, {2, 6}, {3, 7}};
    for (const auto& e : edges)
    {
        line(corner[e[0]], corner[e[1]]);
    }
    // The head: its face level when the controller points ahead (the handle leans 30 degrees forward then): the face's
    // normal n and its forward a, in the grip frame.
    const glm::vec3 n = glm::normalize(glm::vec3{0.87f, 0.f, 0.5f}), a = glm::normalize(glm::vec3{0.5f, 0.f, -0.87f});
    const glm::vec3 left{0.f, 1.f, 0.f};
    const glm::vec3 face    = glm::vec3{3.2f, 0.f, 0.f} + n * 1.0f + a * 1.2f;
    constexpr int   sides   = 20;
    const auto      ellipse = [&](const glm::vec3& centre, float ra, float rl)
    {
        for (int i = 0; i < sides; i++)
        {
            const float     a0 = 6.2831853f * i / sides, a1 = 6.2831853f * (i + 1) / sides;
            const glm::vec3 p = centre + a * (ra * za::cos(a0)) + left * (rl * za::sin(a0));
            const glm::vec3 q = centre + a * (ra * za::cos(a1)) + left * (rl * za::sin(a1));
            line(at(p.x, p.y, p.z), at(q.x, q.y, q.z));
        }
    };
    ellipse(face, 3.3f, 2.6f);
    ellipse(face - n * 1.4f, 3.3f, 2.6f);
    for (int i = 0; i < 4; i++)
    {
        const float     ang = 6.2831853f * i / 4;
        const glm::vec3 p   = face + a * (3.3f * za::cos(ang)) + left * (2.6f * za::sin(ang));
        const glm::vec3 q   = p - n * 1.4f;
        line(at(p.x, p.y, p.z), at(q.x, q.y, q.z));
    }
    // The thumbstick, on the thumb's side (the right hand's left); the trigger, in front under the head.
    const glm::vec3 stick = face + n * 0.3f - a * 0.6f + left * (off ? -0.9f : 0.9f);
    ellipse(stick, 0.8f, 0.8f);
    const glm::vec3 trigger[3] = {glm::vec3{3.0f, 0.f, -2.0f}, glm::vec3{2.2f, 0.f, -3.2f}, glm::vec3{1.0f, 0.f, -3.0f}};
    line(at(trigger[0].x, 0.f, trigger[0].z), at(trigger[1].x, 0.f, trigger[1].z));
    line(at(trigger[1].x, 0.f, trigger[1].z), at(trigger[2].x, 0.f, trigger[2].z));

    const float axis = 6.f * cm;
    lines::line(c, c + b[0] * axis, 0.18f, {1.f, 0.2f, 0.2f, 0.8f}, {1.f, 0.2f, 0.2f, 0.8f});
    lines::line(c, c + b[1] * axis, 0.18f, {0.2f, 1.f, 0.2f, 0.8f}, {0.2f, 1.f, 0.2f, 0.8f});
    lines::line(c, c + b[2] * axis, 0.18f, {0.3f, 0.5f, 1.f, 0.8f}, {0.3f, 0.5f, 1.f, 0.8f});
    lines::point(c, 0.6f, {1.f, 1.f, 1.f, 0.8f});
    // The hand's own point (moved by the weapon's Hand and Weapon Together offset), joined to the tracked one's.
    if (glm::distance(s.pos[hand], s.controllerPos[hand]) > 0.05f)
    {
        lines::line(s.controllerPos[hand], s.pos[hand], 0.08f, {1.f, 0.9f, 0.3f, 0.6f}, {1.f, 0.9f, 0.3f, 0.6f});
        lines::point(s.pos[hand], 0.5f, {1.f, 0.9f, 0.3f, 0.8f});
    }
}

// Round 21, third pass, the Weapon Offsets page's tuning aids. vr_show_controller: each controller as tracked
// (drawControllerPreview). vr_show_controller_laser: for a held weapon, the controller's aim (white,
// from the controller along its calibrated aim: Gun Angle and the rest, before the weapon's offsets), the weapon's aim
// (red, from the muzzle where its shots go: the controller's aim with the weapon's Hand and Weapon Together turn, the
// two-handed aim, and its Shot Pitch and Yaw) and its barrel (green, from the muzzle along the drawn model's forward
// axis): the gun is turned right when green runs along red (or red turned onto the sights by Shot Pitch and Yaw).
// `lasers`: Show Controller Laser's lines (not while posing, which draws its own).
// vr_debug_hand_bones: each jointed hand as drawn this frame -- its bones (the palm's middle to each knuckle, then
// each finger's joints to its tip; thumb red, index orange, middle yellow, ring green, little finger blue), its joints
// (white), the spheres the grasp tests it as (vr_grasp.cpp) against what it holds (green touching, within a quarter
// of a unit; yellow near; red sunk in; grey nothing near), each touching or sunk one's nearest point on the held
// thing, and the palm's fit: its middle where the hand is (white) and where the grasp moved it (cyan), the way the
// palm faces (cyan), the grip channel (magenta: where a handle lies in the curled fingers).
[[gnu::noinline]] void drawHandBones()
{
    za::Vector<glm::vec4>& spheres = scratch.boneSpheres;
    constexpr glm::vec4    fingerColour[handrig::FingerCount] =
        {{1.f, 0.25f, 0.25f, 1.f},
         {1.f, 0.6f, 0.15f, 1.f},
         {1.f, 1.f, 0.2f, 1.f},
         {0.3f, 1.f, 0.3f, 1.f},
         {0.3f, 0.6f, 1.f, 1.f}};
    const glm::vec4 white{1.f, 1.f, 1.f, 1.f}, cyan{0.2f, 1.f, 1.f, 1.f};
    for (int hand = 0; hand < 2; hand++)
    {
        const RigHand& rh = rigHands()[hand];
        if (!rh.drawn)
        {
            continue;
        }
        const glm::mat4& m     = rh.drawnToWorld;
        const auto       world = [&](const glm::vec3& p) { return glm::vec3{m * glm::vec4{p, 1.f}}; };
        const float      unit  = glm::length(glm::vec3{m[0]}); // world units a rig unit
        const float      width = 0.1f;

        // The bones and joints.
        const glm::vec3 palm = grasp::palmCentre();
        for (int f = 0; f < handrig::FingerCount; f++)
        {
            glm::vec3 p[4];
            grasp::fingerPoints(rh.pose, f, rh.pose.curl[f], p);
            lines::line(world(palm), world(p[0]), width * 0.6f, glm::vec4{0.8f, 0.8f, 0.8f, 0.7f}, fingerColour[f]);
            for (int j = 0; j < 3; j++)
            {
                lines::line(world(p[j]), world(p[j + 1]), width, fingerColour[f], fingerColour[f]);
            }
            for (int j = 0; j < 4; j++)
            {
                lines::point(world(p[j]), j == 3 ? 0.35f : 0.3f, j == 3 ? fingerColour[f] : white);
            }
        }

        // The palm's fit: where it is without the grasp's move and turn, where the grasp put it, the way it faces.
        const glm::vec3 unfitted{rh.rigToWorld * glm::vec4{palm, 1.f}};
        lines::point(unfitted, 0.5f, white);
        lines::point(world(palm), 0.5f, cyan);
        lines::line(unfitted, world(palm), width, white, cyan);
        lines::line(world(palm), world(palm + glm::vec3{0.f, 3.f, 0.f}), width, cyan, glm::vec4{0.2f, 1.f, 1.f, 0.f});
        glm::vec3 cp, cd;
        float     radius;
        if (grasp::gripChannel(rh.pose, cp, cd, radius))
        {
            const glm::vec4 magenta{1.f, 0.3f, 1.f, 0.8f};
            lines::line(world(cp - cd * 4.f), world(cp + cd * 4.f), width, magenta, magenta);
        }

        // The spheres against what it holds.
        const grasp::Shape* shape        = rh.held.ent ? heldShape(rh.held, rh.held.frame) : nullptr;
        const glm::mat4     shapeToWorld = shape ? heldToWorld(rh.held) : glm::mat4{1.f};
        grasp::posedSpheres(rh.pose, spheres);
        for (const glm::vec4& s : spheres)
        {
            const glm::vec3 c = world(glm::vec3{s});
            const float     r = s.w * unit;
            glm::vec4       colour{0.6f, 0.6f, 0.6f, 0.3f};
            if (shape)
            {
                glm::vec3   at;
                bool        in = false;
                const float d  = grasp::surfaceDistance(*shape, shapeToWorld, c, r + 1.f, at, in);
                if (d >= 0.f)
                {
                    const float gap = in ? -d - r : d - r; // from the sphere's surface to the held thing's
                    colour          = gap < -0.25f   ? glm::vec4{1.f, 0.15f, 0.15f, 0.8f}
                                      : gap <= 0.25f ? glm::vec4{0.2f, 1.f, 0.3f, 0.8f}
                                                     : glm::vec4{1.f, 0.9f, 0.2f, 0.6f};
                    if (gap <= 0.25f)
                    {
                        lines::line(c, at, width * 0.5f, colour, colour);
                        lines::point(at, 0.25f, colour);
                    }
                }
            }
            lines::point(c, 2.f * r, glm::vec4{glm::vec3{colour}, colour.a * 0.3f});
        }
    }
}

[[gnu::noinline]] void drawTuningAids(const hands::State& s, bool lasers)
{
    if (vr_show_controller.value)
    {
        for (int hand = 0; hand < 2; hand++)
        {
            drawControllerPreview(s, hand);
        }
    }
    if (lasers && vr_show_controller_laser.value)
    {
        const auto laser = [](const glm::vec3& from, const glm::vec3& dir, const glm::vec4& colour, float width)
        {
            const glm::vec3 farEnd = from + dir * 4096.f;
            const trace_t   tr     = worldtrace::world(from, farEnd);
            const glm::vec3 end    = tr.fraction < 1.f ? worldtrace::endPos(tr) : from + dir * 1024.f;
            lines::line(from, end, width, colour, glm::vec4{glm::vec3{colour}, colour.a * 0.5f});
            if (tr.fraction < 1.f)
            {
                lines::point(end, za::fmax(1.f, glm::distance(from, end) * 0.006f), colour);
            }
        };
        for (int hand = 0; hand < 2; hand++)
        {
            const int slot = weapons::heldSlot(hand);
            if (slot < 0 || slot == weapons::fistSlot())
            {
                continue;
            }
            laser(s.controllerPos[hand], hands::forward(s.aimRot[hand]), {1.f, 1.f, 1.f, 0.55f}, 0.12f);
            if (s.muzzleValid[hand])
            {
                laser(s.muzzle[hand],
                      hands::forward(weapons::shotAngles(s.rot[hand], slot, hand == HAND_OFF)),
                      {1.f, 0.25f, 0.2f, 0.7f},
                      0.12f);
                const entity_t& e = entities().weapon[hand].ent;
                const glm::mat4 m = hotspotFrame(e, hand == HAND_OFF);
                laser(s.muzzle[hand], glm::normalize(glm::vec3{m[0]}), {0.3f, 1.f, 0.35f, 0.7f}, 0.08f);
            }
        }
    }
}

const za::Vector<glm::vec4>& qvr::view::drawnHandSpheres(int hand)
{
    return scratch.collideSpheres[hand];
}

// What vr_body_collide's proxies are made from (vr_selfcollide.hpp): each hand as drawn (the jointed hand's grasp
// spheres; the six old models' as three spheres along the hand), and the weapon in it.
[[gnu::noinline]] static selfcollide::Drawn selfCollideDrawn(const hands::State& s)
{
    za::Vector<glm::vec4>(&spheres)[2] = scratch.collideSpheres;
    za::Vector<glm::vec4>& rig         = scratch.collideRig;
    selfcollide::Drawn     d;
    for (int hand = 0; hand < 2; hand++)
    {
        const RigHand& rh = rigHands()[hand];
        if (rh.drawn)
        {
            grasp::posedSpheres(rh.pose, rig);
            const view::ViewEntity& he = entities().hand[hand];
            float                   mm[16];
            render::entityMatrix(he.ent, he.mirrored, ENTSCALE_DEFAULT, glm::vec3{0.f}, mm); // the rig as drawn
            const glm::mat4 m    = glm::make_mat4(mm);
            const float     unit = glm::length(glm::vec3{m[0]});
            for (const glm::vec4& sp : rig)
            {
                spheres[hand].pushBack(glm::vec4{glm::vec3{m * glm::vec4{glm::vec3{sp}, 1.f}}, sp.w * unit});
            }
            d.hand[hand] = &spheres[hand];
        }
        else if (entities().hand[hand].visible && entities().hand[hand].ent.model)
        {
            const avatar::HandPose hp = drawnHand(s, hand);
            const float            k  = units::metresToUnits() * units::bodyScale();
            for (const float along : {0.035f, 0.065f, 0.095f})
            {
                spheres[hand].pushBack(glm::vec4{hp.wrist + hp.forward * (along * k), 0.032f * k});
            }
            d.hand[hand] = &spheres[hand];
        }
        const view::ViewEntity& we   = entities().weapon[hand];
        const int               slot = weapons::slotForModel(we.ent.model);
        if (we.visible && we.ent.model && slot >= 0 && slot != weapons::fistSlot() && !isHandModel(we.ent.model))
        {
            d.weapon[hand]              = &we.ent;
            d.mirrored[hand]            = we.mirrored;
            const view::ViewEntity& mag = entities().mag[hand]; // (its seated magazine: vr_reload_mag_collide)
            if (vr_reload_mag_collide.value && mag.visible && mag.ent.model)
            {
                d.magazine[hand]    = &mag.ent;
                d.magMirrored[hand] = mag.mirrored;
            }
        }
    }
    return d;
}

// vr_debug_hand_offset: each hand as drawn (`s`, after the view's pushes) against where it is tracked, and the parts:
// the walls (handpose: the hand and what it holds), the rest of the game's (the two-handed grip, the weight's spring),
// a knock or a tired shake, the models (and a prop in the other hand pressing its weapon), the body, a held prop's meet
// or wall push, and a free hand held out of the other hand's weapon or prop (vr_hand_collide, last frame's).
static void debugHandOffsets(const hands::State& s, const glm::vec3 knock[2], const glm::vec3 shake[2])
{
    for (int hand = 0; hand < 2; hand++)
    {
        glm::vec3       heldOff{0.f};
        const int       prop  = held::heldAlone(hand, &heldOff);
        const glm::vec3 other = rigHands()[hand].pushed;
        const glm::vec3 total = s.pos[hand] + heldOff + other - s.unresolvedPos[hand];
        if (vr_debug_hand_offset.value < 2.f && glm::length(total) < 0.01f)
        {
            continue;
        }
        const glm::vec3 walls  = handpose::wallPush(hand);
        const glm::vec3 models = modelcollide::drawnOffset(hand);
        const glm::vec3 body   = selfcollide::drawnOffset(hand);
        const glm::vec3 look   = knock[hand] + shake[hand];
        const glm::vec3 game   = s.pos[hand] - s.unresolvedPos[hand] - models - body - look - walls;
        Con_Printf(
            "handoffset %s: t %.3f total %.3f; walls %.3f, grip/weight %.3f, knock %.3f, models %.3f, body %.3f, "
            "held %.3f, other hand's %.3f; holding %d (hand %.1f %.1f %.1f)\n",
            hand == HAND_MAIN ? "main" : "off",
            cl.time,
            glm::length(total),
            glm::length(walls),
            glm::length(game),
            glm::length(look),
            glm::length(models),
            glm::length(body),
            glm::length(heldOff),
            glm::length(other),
            prop ? prop : held::heldEntity(hand),
            s.pos[hand].x,
            s.pos[hand].y,
            s.pos[hand].z);
    }
}

namespace view_detail
{
namespace
{
hands::State unposedHands; // (VR_SetupViewEntities: the game's hands, put back after the posing mode's)
} // namespace

} // namespace view_detail

// (Its big one-caller steps above are [[gnu::noinline]]: inlined, they made one ~1 s function to compile; called once
// a frame, the calls cost nothing. BUILD_SPEED.md, "The heaviest TUs' backend".)
extern "C" void VR_SetupViewEntities()
{
    QVR_PROFILE("view entities");
    if (flatplay::active() && !stereo::isRenderingEye())
    {
        // Flatscreen: the hands made again from the view drawn now (the origin the client has just moved the player to),
        // locked to it (vr_flatplay.cpp drawnOffset, below, adds only the looks: the sway, the bob and the turn's lag).
        hands::relatch();
    }
    hands::State& s = hands::current();
    if (stereo::isRenderingEye())
    {
        if (s.valid)
        {
            QVR_PROFILE("view eye");
            applyEyeView(s);
        }
        // Both eyes see the same entities: the second eye keeps what the first one set up.
        if (!stereo::isFirstEye())
        {
            return;
        }
    }
    // No stale spheres in a view with no hands, or one skipping selfCollideDrawn (posing).
    for (auto& spheres : scratch.collideSpheres)
    {
        spheres.clear();
    }
    if (!s.valid || cl.intermission || hands::demoViewOnly()) // (an id demo's view: not the player's models, C4u)
    {
        forEachEntity([](view::ViewEntity& ve) { ve.visible = false; });
        for (RigHand& rh : rigHands())
        {
            rh.drawn       = false; // and what they held (an entity of a map that may be gone) forgotten
            rh.held        = Held{};
            rh.grasp.valid = false;
        }
        s.muzzleValid[HAND_OFF] = s.muzzleValid[HAND_MAIN] = false;
        s.loadPortValid[HAND_OFF] = s.loadPortValid[HAND_MAIN] = false;
        if (lighter::heldHand() >= 0 || lighter::loose() || lighter::flatChanging())
            lighter::reset();
        qvr::dynamite::frame(); // world props even with no local hands
        bodyblood::clear();
        seatView().drawnFromValid = false;
        return;
    }
    seatView().drawnFrom      = s.playerOrigin; // (mpsmooth: netDrawnShift)
    seatView().drawnFromValid = true;

    // (The steps' zones, "view ...": docs/vr-port/archive/ROUND22.md, "View entities: zones and trims".)
    {
        QVR_PROFILE("view finger frames");
        updateFingerFrames();
    }

    // The hands as the game reads them, before the view moves the drawn ones (below): what lights the flashlight up.
    flashlight::noteGameHands(s);

    // The weapon posing mode (vr_posing.cpp) moves the hands for the view only: the game's put back after it.
    const bool    posingNow = posing::active();
    hands::State& unposed   = unposedHands;
    if (posingNow)
    {
        unposed = s;
    }

    // Parried blows knock the drawn hands (not the tracked ones the game uses): offset for the
    // view's setup, restored after it. Tired arms shake (vr_fatigue.cpp) and hits knock them (vr_painknock.cpp) the
    // same way, looks only (their muzzles put back below: the shots and the aim don't move).
    glm::vec3 knockPos[2], knockAngles[2], shakePos[2], shakeAngles[2];
    glm::vec3 pressPos[2]{glm::vec3{0.f}, glm::vec3{0.f}}; // (vr_box3d_press_back: drawn held back on a prop, restored after)
    for (int hand = 0; hand < 2; hand++)
    {
        QVR_PROFILE("view shakes");
        impactOffset(hand, knockPos[hand], knockAngles[hand]);
        fatigue::shake(hand, shakePos[hand], shakeAngles[hand]);
        // (Flatscreen play's ironsight: the sights stay on the crosshair's ray, tired or not.)
        shakePos[hand] *= 1.f - flatsight::drawnShare(hand);
        shakeAngles[hand] *= 1.f - flatsight::drawnShare(hand);
        glm::vec3 painPos, painAngles;
        painknock::offset(hand, painPos, painAngles);
        // (Flatscreen play's ironsight keeps vr_flat_ads_hitreact of it, by how far the gun has come up to the eye.)
        flathit::keepHitReact(hand, painPos, painAngles);
        shakePos[hand] += painPos;
        shakeAngles[hand] += painAngles;
        // A shot's programmatic recoil (vr_weaponfx.cpp), the same way.
        glm::vec3 recoilPos, recoilAngles;
        weaponfx::recoilOffset(hand, s.visualRot[hand], recoilPos, recoilAngles);
        // (Flatscreen play's ironsight keeps vr_flat_ads_recoil of it, by how far the gun has come up to the eye.)
        flatsight::keepRecoil(recoilPos, recoilAngles);
        shakePos[hand] += recoilPos;
        shakeAngles[hand] += recoilAngles;
        // A running chainsaw's engine (vr_chainsaw.cpp), the same way.
        glm::vec3 sawPos, sawAngles;
        chainsaw::shake(hand, sawPos, sawAngles);
        shakePos[hand] += sawPos;
        shakeAngles[hand] += sawAngles;
        // Flatscreen play's looks (vr_flatplay.cpp): the hands kept on the drawn view (its bob, roll and kick), their
        // sway, bob and the turn's lag, the same way (the shots go from the steady hands, along the crosshair).
        glm::vec3 flatPos, flatAngles;
        flatplay::drawnOffset(s, hand, flatPos, flatAngles);
        shakePos[hand] += flatPos;
        shakeAngles[hand] += flatAngles;
        s.pos[hand] += knockPos[hand] + shakePos[hand];
        s.rot[hand] += knockAngles[hand] + shakeAngles[hand];
        s.visualRot[hand] += knockAngles[hand] + shakeAngles[hand];
    }
    // Flatscreen play, the free hand pinned on the other hand's pole weapon held as a spear (any pole weapon): drawn
    // moved with the holding hand by its offsets above (the looks' sway, bob and turn's lag, a kick, a knock), the two
    // hands and the pole one piece, rather than by its own, which put it off the pole as he walked, strafed and turned
    // (lanceoffhand, his flat note 2026-11-24). Its own share of the pin; restored with the rest below.
    for (int hand = 0; hand < 2 && flatplay::active() && !posingNow; hand++)
    {
        const int   holder = 1 - hand;
        const float share  = flatsight::pinShare(hand);
        if (share <= 0.f || !twohand::poleWeapon(flatplay::heldIn(holder)))
        {
            continue;
        }
        const glm::vec3 holderPos = s.pos[holder] - knockPos[holder] - shakePos[holder];
        const glm::mat3 moved  = anglesBasis(s.rot[holder]) *
                                 glm::transpose(anglesBasis(s.rot[holder] - knockAngles[holder] - shakeAngles[holder]));
        const glm::vec3 ownPos = s.pos[hand] - knockPos[hand] - shakePos[hand];
        const glm::vec3 ownRot = s.rot[hand] - knockAngles[hand] - shakeAngles[hand];
        const glm::vec3 pos    = glm::mix(s.pos[hand], s.pos[holder] + moved * (ownPos - holderPos), share);
        const glm::quat drawnTurn = glm::quat_cast(anglesBasis(s.rot[hand]));
        const glm::vec3 rot       = basisAngles(
            glm::mat3_cast(glm::slerp(drawnTurn, glm::quat_cast(moved * anglesBasis(ownRot)), share)));
        glm::vec3 turned;
        for (int i = 0; i < 3; i++)
        {
            turned[i] = za::remainder(rot[i] - s.rot[hand][i], 360.f);
        }
        shakePos[hand] += pos - s.pos[hand];
        shakeAngles[hand] += turned;
        s.pos[hand] = pos;
        s.rot[hand] += turned;
        s.visualRot[hand] += turned;
    }
    // Flatscreen play: a prop held in one hand drawn in that hand as drawn here (made again from this view, its sway,
    // bob and turn's lag in it), not where the frame's start placed it (vr_held.cpp followDrawnHands).
    if (flatplay::active() && !stereo::isRenderingEye() && !posingNow)
    {
        held::followDrawnHands(s);
    }

    // Held out of the models they are pushed into (vr_model_collide): the weapons, hands and arms drawn moved (not
    // while posing: the floating weapon stays where it floats).
    if (!posingNow)
    {
        // Held back on a prop they press into that has nowhere to go (vr_box3d_press_back): drawn where the physics has
        // the hands' bodies (your own, hosting), before the models' push (which then finds them out already).
        if (sv.active && s.valid)
        {
            for (int hand = 0; hand < 2; hand++)
            {
                pressPos[hand] = box3d::pressOffset(cl.viewentity, hand);
                s.pos[hand] += pressPos[hand];
            }
        }
        {
            QVR_PROFILE("view model collide");
            modelcollide::beginView(s);
        }
        // And out of each other, the arms, the gadget and the body (vr_body_collide): drawn only, as above.
        QVR_PROFILE("view self collide");
        selfcollide::beginView(s);
    }

    // vr_debug_hand_offset: each hand drawn away from where it is tracked, and by what (tests: a held prop never pushes
    // its own hand).
    if (vr_debug_hand_offset.value && s.valid && !posingNow)
    {
        debugHandOffsets(s, knockPos, shakePos);
    }

    updatePalmPoints(s);
    wholeTurn()[HAND_OFF]  = s.wholeTurn[HAND_OFF] * s.calTurn[HAND_OFF];
    wholeTurn()[HAND_MAIN] = s.wholeTurn[HAND_MAIN] * s.calTurn[HAND_MAIN];
    if (posingNow)
    {
        setupPosing(s);
        entities().ghostHand[0].visible = entities().ghostHand[1].visible = false;
    }
    else
    {
        {
            QVR_PROFILE("view ground spots");
            updateGroundSpots(s); // (before the weapons: a carry taken by a hotspot now is drawn so this frame)
        }
        {
            QVR_PROFILE("view weapons");
            embedSmoothStep();          // (the held blade's drawn place, smoothed, before anything is drawn on it)
            embedPinStep(s, HAND_MAIN); // (a blade just out of a body: the weapon eased into the hand with the hand)
            embedPinStep(s, HAND_OFF);
            setupWeapon(s, HAND_MAIN, precachedModel(cl.stats[STAT_WEAPON]), cl.stats[STAT_WEAPONFRAME]);
            setupWeapon(s, HAND_OFF, precachedModel(cl.stats[STAT_QVR_WEAPONMODEL2]), cl.stats[STAT_QVR_WEAPONFRAME2]);
        }
        {
            QVR_PROFILE("view held mags");
            setupHeldMagazines(); // (before the hands: a hand holding one wraps it)
            setupGhosts();
        }
        {
            QVR_PROFILE("view free spots");
            updateFreeSpots(s); // (after the weapons: where an empty hand is on the other's, for the next frame's grip)
        }

        setupHand(s, HAND_MAIN);
        setupHand(s, HAND_OFF);
        setupGhostHands(s);
        QVR_PROFILE("view hotspots");
        showHotspots();
    }
    {
        QVR_PROFILE("view fists");
        for (int hand = 0; hand < 2; hand++)
        {
            updateFist(s, hand);
            updateGripFrame(s, hand);
        }
    }
    {
        QVR_PROFILE("view debug draws");
        drawTuningAids(s, !posingNow);
        if (!posingNow)
        {
            sightalign::viewFrame(s);   // Align Sights to My Aim: its samples, Show Sight Line
            weaponstudio::viewFrame(s); // vr_weaponstudio: the muzzle, sight, shot and grip markers and their readouts
        }
        bodycal::viewFrame(s); // Body Calibration: its samples
        held::drawCarryProbes();
        if (vr_debug_physics_shapes.value)
        {
            box3d::debugDraw();
        }
        else
        {
            box3d::activeRagdollDraw(); // vr_ragdoll_active_debug
        }
        ragtool::draw();        // the ragdoll tool's subject: its skeleton, limits, targets, contacts, balance
        deathstudio::draw();    // the Death Studio's subject: its targets (and bones), the blow's arrow
        ledges::debugDraw();    // vr_debug_ledges
        nav::debugDraw(s.head); // vr_nav_debug
        navfollow::debugDraw(); // vr_nav_debug: vr_nav_follow's path
        hull::holesDebugDraw(s.head, s.headAngles[YAW]); // vr_hull_holes_show
        hitmodel::debugDraw();                           // vr_debug_hits
        ambient::gridDebugDraw(s.head);                  // vr_model_light_grid_show
        hitmodel::zonesDraw();                           // vr_debug_hitzones
        agarmor::debugDraw();                            // vr_agarmor_debug
        disarmviz::draw(s.head);                         // vr_debug_disarm
        ledgeshow::draw(s.headAngles[YAW]);              // vr_knockdown_ledge_show
        dirparryviz::draw(s.head);                       // vr_dirparry_debug
        rope::debugDraw();                               // vr_debug_rope
        axestick::debugDraw(s.head, s.headAngles);       // vr_debug_embed
        foegrab::neckDebugDraw(s.head);                  // vr_foegrab_necksnap_debug
        foegrab::grabDebugDraw(s.head);                  // vr_foegrab_lift_debug, vr_foegrab_throw_debug
        box3d::struggleDraw(s.head);                     // vr_struggle_debug
        bodycontact::meleeArcDraw(s.head);               // vr_enemy_melee_arc_show
        bodycontact::aimConeDraw(s.head);                // vr_enemy_aim_show
        meleeshow::draw(s.head);                         // vr_debug_melee_blades
        flatkick::spotDraw();                            // vr_flat_kick_debug (kickspot)
        if (vr_debug_hand_bones.value)
        {
            drawHandBones();
        }
    }
    // The guns not in a hand (holstered, lying round) show their screens (queued once a frame).
    int&       idleTextFrame = oncePerFrame().idleTexts;
    const bool idleTexts     = idleTextFrame != host_framecount;
    idleTextFrame            = host_framecount;
    {
        QVR_PROFILE("view holsters");
        setupHolsters(s, idleTexts);
    }
    {
        QVR_PROFILE("view world weapons");
        setupWorldWeapons(s, idleTexts);
    }
    if (idleTexts && vr_np_probe.value != 0.f)
    {
        nailslide::probe(); // (the nail pistol's test: what is drawn, vr_np_seen_*)
    }
    {
        QVR_PROFILE("view body");
        setupBody(s); // (the armour's plates on it, vr_player_plates, and the pauldrons: view::drawBody)
    }
    {
        QVR_PROFILE("view powerups");
        powerupGlow(s); // the power-ups' glows and lights (Quad, pentagram, biosuit)
    }
    {
        QVR_PROFILE("view gadget");
        setupGadget(s);
    }
    {
        QVR_PROFILE("view skin masks");
        VR_PrecacheSkinMasks();
    }
    {
        QVR_PROFILE("view gadget touches");
        gadgetTouches(s, posingNow); // the screen tap and the side button, against the gadget and hands just drawn
    }
    {
        QVR_PROFILE("view gear");
        flashlight::setupView(s, entities().flashlight);
        lighter::update(s);
        lighterpose::setupView(s, entities().lighter);
        chainsaw::setupView(s); // the chainsaw's starter cord (vr_chainsaw.cpp)
        drill::viewFrame();     // the drill grinding a wall: its debris (vr_drill.cpp)
        drillsound::frame();    // its motor and its grind (vr_drillsound.cpp)
        setupSawHandle();
        for (int hand = 0; hand < 2; hand++)
        {
            // Its seated handle dangling (the cord's hint): the chainsaw drawn without it.
            if (int frame = 0; chainsaw::handleOff(hand, frame))
            {
                entities().weapon[hand].ent.frame = frame;
                entities().weapon[hand].ent.lerpflags |= LERP_RESETANIM;
            }
        }
        setupPouch(s);
        setupAmmoPouch(s);
        setupPrlPair(s);
    }
    {
        QVR_PROFILE("view blood shock smoke");
        dripBlood(s);
        shock::frame(s);      // the lightning gun in water's arcs and flash (vr_lg_water)
        smoulder::frame();    // smoke off the bodies the lightning struck or fire burnt (vr_smoulder)
        lowceil::frame(s);    // standing up under a low ceiling: the view dark, the message (vr_lowceil)
        comfortfade::frame(); // the view back from black after a scripted teleport (vr_comfortfade)
    }
    {
        QVR_PROFILE("view buttons");
        setupButton(HAND_MAIN);
        setupButton(HAND_OFF);
        setupFrontButton(HAND_MAIN);
        setupFrontButton(HAND_OFF);
    }
    if (deathview::immersive() || flattp::followingBody()) // (or the flat third-person camera following it: vr_flat_tp_death)
    {
        // Dead, the view in the ragdoll's head (vr_death_view 2): the hands and the gear not drawn (they stay where you
        // stand, far from the body).
        forEachEntity([](view::ViewEntity& ve) { ve.visible = false; });
    }
    {
        QVR_PROFILE("view cords chains");
        cellcord::setupView(s); // the cell cords, from the laser cannon and the hammers to the pouch (vr_cellcord.cpp)
        adtank::TankPose tanks[2]{};
        adtank::setupView(s, tanks);
        for (int i = 0; i < 2; i++)
        {
            place(entities().fuelTank[i], tanks[i].model, tanks[i].origin, tanks[i].angles, 0, false);
        }
        magholster::setupView(s); // the magnetic holsters' chains (vr_magholster.cpp)
    }
    // Flatscreen play: the force grab's glow, beam, tendril and trail, as in the headset (vr_fgfx.cpp), from the palms
    // of the hands as drawn (their sway, bob and turn's lag in them: his note 2026-11-10, the effect began above the
    // hand), before they are put back on the game's steady ones below.
    if (flatplay::active() && !stereo::isRenderingEye())
    {
        fgfx::queue(s, true);
        // And the counter's glow and embers on the weapon after a parry (vr_counter_glow; his notes 2026-11-10: it
        // never showed on the flat screen, queued only by the headset's frame, vr_stereo.cpp).
        meleehud::queue(s);
    }
    if (!posingNow)
    {
        {
            QVR_PROFILE("view self collide end");
            selfcollide::endView(s, selfCollideDrawn(s));
        }
        QVR_PROFILE("view model collide end");
        const entity_t* const drawnWeapons[2]{&entities().weapon[HAND_OFF].ent, &entities().weapon[HAND_MAIN].ent};
        const bool drawnMirrored[2]{entities().weapon[HAND_OFF].mirrored, entities().weapon[HAND_MAIN].mirrored};
        flatsight::noteDrawn(s); // (flatscreen play: the sight lines as the hands hold them; the hands still as drawn)
        modelcollide::endView(s, drawnWeapons, drawnMirrored); // the game reads the tracked hands and muzzles
    }
    walltorch::followDrawn(); // (the taken torches' flames onto their sticks as drawn now, every move of the held props done)
    for (int hand = 0; hand < 2; hand++)
    {
        const glm::vec3 shakenPos = s.pos[hand], shakenRot = s.visualRot[hand];
        if (s.grip2HValid[hand] && flatsight::wallTilt(hand) != 0.f)
        {
            // (Flatscreen play's muzzle tilt at a wall is drawn only: the hotspot the game's grip goes by is the untilted gun's.)
            glm::vec3       shift;
            const glm::mat3 turn = flatplay::drawnWallTurn(hand, shift);
            s.grip2H[hand]       = shakenPos - shift + glm::transpose(turn) * (s.grip2H[hand] - shakenPos);
        }
        s.pos[hand] -= knockPos[hand] + shakePos[hand] + pressPos[hand];
        s.rot[hand] -= knockAngles[hand] + shakeAngles[hand];
        s.visualRot[hand] -= knockAngles[hand] + shakeAngles[hand];
        if (s.muzzleValid[hand] && (shakePos[hand] != glm::vec3{0.f} || shakeAngles[hand] != glm::vec3{0.f}))
        {
            // The muzzle, placed on the shaking (or hit) weapon, put back on the steady one (the shots and the aim
            // don't shake).
            const auto axes = [](const glm::vec3& angles)
            {
                glm::vec3 f, r, u;
                hands::angleVectors(angles, f, r, u);
                return glm::mat3{f, r, u};
            };
            const glm::mat3 shaken = axes(shakenRot), steady = axes(s.visualRot[hand] + knockAngles[hand]);
            s.muzzle[hand] = s.pos[hand] + knockPos[hand] +
                             steady * (glm::transpose(shaken) * (s.muzzle[hand] - shakenPos));
        }
        if (flatplay::active() && (shakePos[hand] != glm::vec3{0.f} || shakeAngles[hand] != glm::vec3{0.f}))
        {
            // (reloadstudio2) Flat play: the loading port and the seated magazine's place too, as the muzzle: put back on the
            // steady gun. Measured on the breathing, swaying gun against the steady hand (flatprocreload's measurePort), the
            // procedural reload's hand was solved to a port that breathed with the looks' sway, and then carried on the drawn
            // gun once more (attachDrawn): it drifted 0.2-0.3 units about the drawn port as the gun breathed.
            const auto axes = [](const glm::vec3& angles)
            {
                glm::vec3 f, r, u;
                hands::angleVectors(angles, f, r, u);
                return glm::mat3{f, r, u};
            };
            const glm::mat3 back      = axes(s.visualRot[hand] + knockAngles[hand]) * glm::transpose(axes(shakenRot));
            const glm::vec3 steadyPos = s.pos[hand] + knockPos[hand];
            if (s.loadPortValid[hand])
            {
                s.loadPort[hand]     = steadyPos + back * (s.loadPort[hand] - shakenPos);
                s.loadPortAxis[hand] = back * s.loadPortAxis[hand];
                s.loadPortFace[hand] = back * s.loadPortFace[hand];
            }
            if (s.magSeatValid[hand])
            {
                s.magSeat[hand][0] = steadyPos + back * (s.magSeat[hand][0] - shakenPos);
                for (int i = 1; i < 4; i++)
                {
                    s.magSeat[hand][i] = back * s.magSeat[hand][i];
                }
            }
        }
        if (s.muzzleValid[hand] && shakePos[hand] == glm::vec3{0.f} && shakeAngles[hand] == glm::vec3{0.f})
        {
            // Nor held back on a prop (vr_box3d_press_back): the game's muzzle is the far end of a melee weapon's line
            // (QC VR_Blow_Points). Held back, it lagged the hand and then caught up at once as the press let go: a blow
            // at two or three times the hand's speed, a crate broken by one (archive/ROUND22.md, "Crates break from fewer blows").
            s.muzzle[hand] -= pressPos[hand];
        }
    }
    if (vr_flatplay_debug.value >= 2.f && flatplay::active() && !stereo::isRenderingEye())
    {
        // Tests (flatplay_test.sh): the drawn main weapon in the camera's own frame, each frame: locked to the view, it
        // stays put while he walks and turns (vr_flat_sway, vr_flat_bob and vr_flat_turnlag 0).
        flatplay::printDrawn(entities().weapon[HAND_MAIN].ent.origin, entities().weapon[HAND_MAIN].ent.angles);
    }
    if (vr_debug_fatigue.value >= 2)
    {
        // Tests: the aim and the muzzle the game uses against the drawn weapon (the shake moves only the latter).
        const entity_t& we = entities().weapon[HAND_MAIN].ent;
        Con_Printf("fatigueaim %.4f aim %.5f %.5f %.5f muzzle %.4f %.4f %.4f drawn %.4f %.4f %.4f ang %.4f %.4f %.4f\n",
                   vr_gametime,
                   cl.viewangles[0],
                   cl.viewangles[1],
                   cl.viewangles[2],
                   s.muzzle[HAND_MAIN].x,
                   s.muzzle[HAND_MAIN].y,
                   s.muzzle[HAND_MAIN].z,
                   we.origin[0],
                   we.origin[1],
                   we.origin[2],
                   we.angles[0],
                   we.angles[1],
                   we.angles[2]);
    }
    if (vr_debug_pain.value >= 2.f)
    {
        // Tests (Misc/quakevr/painknock): where the hand and the weapon in it are drawn this frame, against the tracked hand.
        for (int hand = 0; hand < 2; hand++)
        {
            const entity_t& we = entities().weapon[hand].ent;
            const entity_t& he = entities().hand[hand].ent;
            Con_Printf("painview %.3f %s weapon %d %.2f %.2f %.2f hand %d %.2f %.2f %.2f eye %.2f %.2f %.2f\n",
                       cl.time,
                       hand == HAND_MAIN ? "main" : "off",
                       entities().weapon[hand].visible ? 1 : 0,
                       we.origin[0],
                       we.origin[1],
                       we.origin[2],
                       entities().hand[hand].visible ? 1 : 0,
                       he.origin[0],
                       he.origin[1],
                       he.origin[2],
                       s.eyeOrigin[0].x,
                       s.eyeOrigin[0].y,
                       s.eyeOrigin[0].z);
        }
    }
    if (posingNow)
    {
        drawnWeapons()[0] = drawnWeapons()[1] = view::DrawnWeapon{};
    }
    if (posingNow)
    {
        // The game's hands as they were; no muzzle (nothing is aimed or fired while posing) and no two-handed grip.
        s = unposed;
        for (int hand = 0; hand < 2; hand++)
        {
            s.muzzleValid[hand] = s.grip2HValid[hand] = s.loadPortValid[hand] = s.magBoxValid[hand] = s.magSeatValid[hand] = false;
            s.onMagazine[hand] = false;
        }
    }
    else if (vrActive())
    {
        QVR_PROFILE("view weapon buttons");
        pressWeaponButtons(s);
    }
    for (int hand = 0; hand < 2; hand++)
    {
        s.placedFrom[hand] = s.pos[hand]; // the hands the muzzles and ports were placed on (hands::State::placedFrom)
    }
    s.placedTurnYaw = s.turnYaw;
    flatsight::notePlaced(s); // (flatscreen play: the muzzles in their hands' frames)

    // The ring of shadows fades the hands and weapons too (as the old engine did); the gadget
    // stays readable.
    if (vr_body_powerups.value && (cl.items & IT_INVISIBILITY))
    {
        forEachEntity([](view::ViewEntity& ve)
        {
            // (his own only, worn: not the weapons lying round, their idle screens and buttons set up above)
            if (worn(ve) && &ve != &entities().gadget && &ve != &entities().gadgetStrap[0] &&
                &ve != &entities().gadgetStrap[1])
            {
                ve.ent.alpha = ENTALPHA_ENCODE(0.3f);
            }
        });
    }

    // Flatscreen play's third-person camera near his head (a wall pulled it in): the body, hands and weapons fade, so
    // the view is not filled by the back of his head (vr_flat_tp_fade; vr_flattp.cpp). 1 otherwise: nothing is touched.
    // His own only (worn): not the weapons lying round (their idle screens and buttons, set up above).
    if (const float fade = flattp::bodyAlpha(); fade < 1.f)
    {
        forEachEntity([fade](view::ViewEntity& ve)
        {
            if (worn(ve))
            {
                ve.ent.alpha = ENTALPHA_ENCODE(ENTALPHA_DECODE(ve.ent.alpha) * fade);
            }
        });
    }

    {
        QVR_PROFILE("view weapon parts");
        setupMagazines();
        setupSsgParts(); // (before the attachments: a holstered open super shotgun's carry its barrels' bayonet down)
        setupAttachments();
        setupPumps();
        adcrossbow::frame(entities().weapon, entities().adBolt); // AD support: the crossbow's string and bolt
        adweapons::spinFrame(entities().weapon);                 // AD support: the Widowmaker's barrels turning
        for (int hand = 0; hand < 2; hand++)                     // the drill's spiral bit turning (drillfeel)
        {
            const int stat = hand == HAND_MAIN ? protocol::STAT_QVR_WEAPONFLAGS : protocol::STAT_QVR_WEAPONFLAGS2;
            drillspin::pose(cl.viewentity, hand, cl.stats[stat], entities().weapon[hand]);
        }
        setupRevolverParts();
        setupWorldRevolvers(); // (after the hands': a stuck revolver held is drawn in the hand's parts)
        embeddedLoadPorts();
        embeddedMagazines(); // (holdpoint: a stuck gun's magazine, held by its handle)
        setupWorldSsgs();
        patchModelFlags();
    }

    // The screen may be redrawn more than once per frame (a modal dialog); add the entities only once. Splitscreen
    // (split11): once a seat: each seat's pass adds its own hands, weapons and body to its view (seats 2-4 had none
    // drawn); the shared memories' effects below stay once a frame (sharedOnce).
    const SeatCtx ctx        = seat::currentCtx(s.head);
    int&          addedFrame = lastAddedFrame[ctx.index()];
    if (addedFrame == host_framecount)
    {
        return;
    }
    addedFrame = host_framecount;
    lighter::flame();
    qvr::dynamite::frame(); // after carried props follow the drawn hands, once per seat
    const bool sharedOnce = lastSharedFxFrame != host_framecount;
    lastSharedFxFrame     = host_framecount;

    // The muzzle flashes on the weapons as drawn now (vr_weaponfx.cpp).
    {
        QVR_PROFILE("view muzzle flashes");
        weaponfx::frame(entities().weapon, entities().muzzleFlash, entities().enemyFlash);
        gunsfx::frame(); // the shots' haptic punches' tails
        // Incandescent blades and hot barrels: their light, embers and trails from the weapons as drawn now (not before
        // the view entities are set up: a frame behind, they trailed the gun turning or moving with the stick).
        hotblade::queue(s);
    }

    {
        QVR_PROFILE("view add entities");
        glm::mat4  mirror;
        const bool cloned      = bodyclone::mirror(mirror);
        int        clonesDrawn = 0;
        int&       added       = ownAdded[CL_SeatIndex()];
        added                  = 0;
        forEachEntity([&](view::ViewEntity& ve)
        {
            if (ve.visible && ve.ent.model && !hiddenForShot(ve) && !drawnAsPump(ve) && !drawnInParts(ve) &&
                cl_numvisedicts < MAX_VISEDICTS)
            {
                cl_visedicts[cl_numvisedicts++] = &ve.ent;
                added++;
                if (cloned && worn(ve) && cl_numvisedicts < MAX_VISEDICTS)
                {
                    cl_visedicts[cl_numvisedicts++] = &addClone(ve, mirror).ent;
                    clonesDrawn++;
                }
            }
        });
        if (cloned)
        {
            const view::ViewEntity& body = clones[&entities().body - reinterpret_cast<view::ViewEntity*>(&entities())];
            bodyclone::noteDrawn(clonesDrawn,
                                 entities().body.visible,
                                 {body.ent.origin[0], body.ent.origin[1], body.ent.origin[2]});
        }
    }

    // A seat always poses its hands and sweeps its own blades. Only the first
    // advances shared projectiles and clippings, also in stereo and portals.
    recordPlayerHands(ctx, flatplay::active(), s.valid, s.pos[0], s.pos[1]);
    ambwebs::requestBlades();
    grass::grasshands::frame(ctx, s, entities().weapon);
    grass::cut::frame(ctx, sharedOnce);
    if (!sharedOnce)
    {
        return;
    }

    {
        QVR_PROFILE("view effects");
        // Spent casings thrown out of the weapons (vr_shells.cpp).
        shells::frame(entities().weapon);
        collectfx::frame(s);   // things put away, going into their holster or pouch (vr_collectfx.cpp)
        blender::addPreview(); // the model vr_model_show shows (vr_blender.cpp)
        flail::frame(s);       // AD support: the death sergeant's flail's head and chain (vr_flail.cpp)
        explosiondebris::frame();
        {
            QVR_PROFILE("rubble");
            rubble::frame(); // a crater's rubble: thrown, settling, fading (vr_rubble.cpp)
        }
        geomodnet::addToScene();   // a remote client's own carved world's pieces (vr_geomod_net.cpp)
        geomodwater::addToScene(); // the floods' surfaces (vr_geomod_water.cpp)
        fireparticles::frame();
        flamewobble::frame(); // flames stirred by a fast hand (vr_flamewobble.cpp)
        bloodstream::frame(); // blood pouring from bullet holes (vr_bloodstream.cpp), the monsters and ragdolls posed
        goresound::frame();   // the streams' splatter, wet steps, gibs taken (vr_goresound.cpp)
        grasssound::frame();  // rustles moving through grass, a crush landing on it (vr_grasssound.cpp)
        ambfx::frame(s.head); // embers, steam and drips round you (vr_amb_fx.cpp)
    }

    // vr_flat_crouch_trace's gun sample (adscrouch): the main hand's weapon as drawn, in the drawn view's frame.
    if (flatplay::active() && vr_flat_crouch_trace.value > 0.f)
    {
        view::WeaponFrame wf;
        if (view::weaponFrame(s, HAND_MAIN, wf))
        {
            glm::vec3 f, r, u;
            hands::angleVectors(geom::vec(r_refdef.viewangles), f, r, u);
            const glm::mat3 toView = glm::transpose(glm::mat3{f, r, u});
            flatplay::traceCrouchGun(toView * (glm::vec3{wf.modelToWorld[3]} - geom::vec(r_refdef.vieworg)),
                                     toView * glm::vec3{wf.modelToWorld[0]});
        }
    }

    // Wounds painted on the models (vr_wounds.cpp), the body and the hands posed.
    QVR_PROFILE("view wounds");
    wounds::frame();
    drips::frame(s.head); // water off the wet, blood off the wounded (vr_drips.cpp)
    playergore::frame();  // your own wounds' drips (vr_player_gore; vr_playergore.cpp)
}

// vr_attach_report (vr_view_diag.cpp): every attachment drawn last frame, a line each, then the count (mp_test.py attach).
void qvr::view::printDrawnAttachments()
{
    const int n = attachSeen().frame >= host_framecount - 1 ? attachSeen().count : 0;
    for (int i = 0; i < n; i++)
    {
        const AttachSeen& a = attachSeen().list[i];
        // (holsterattach: gap, its mount's distance from the gun's as drawn: AttachSeen::gap)
        Con_Printf("attach_drawn: where=%s ent=%d kind=%d gun=%s at=%.1f %.1f %.1f gap=%.2f frame=%d\n",
                   a.where,
                   a.ent,
                   a.kind,
                   a.gun ? a.gun->name : "-",
                   a.at.x,
                   a.at.y,
                   a.at.z,
                   a.gap,
                   a.frame);
    }
    Con_Printf("attach_report: %d drawn\n", n);
}

float qvr::view::drawnAttachGap(const char* where, int ent)
{
    const int n = attachSeen().frame >= host_framecount - 1 ? attachSeen().count : 0;
    for (int i = 0; i < n; i++)
    {
        const AttachSeen& a = attachSeen().list[i];
        if (a.ent == ent && !ZA_STRCMP(a.where, where))
        {
            return a.gap;
        }
    }
    return -2.f;
}
