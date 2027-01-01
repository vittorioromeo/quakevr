// vr_view_body.cpp -- the view's body pieces (see vr_view.cpp): the skinned body, the wrist info, the blood dripping
// from the wounds, the pauldrons and the weapons' buttons.

#include "vr_framestep.hpp"
#include "vr_hand.hpp"
#include <glm/vec3.hpp>
#include <glm/mat3x3.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>
#include <glm/gtc/quaternion.hpp>
#include "q_limits.h"
#include "q_items.h"
#include "common.h"
#include "protocol.h"
#include "cmd.h"
#include "console.h"
#include "render.h"
#include "client.h"
#include "gl_model.h"
#include "host.h"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Sin.hpp"
#include "vr_avatar.hpp"
#include "vr_body.hpp"
#include "vr_bloodprints.hpp"
#include "vr_bodyblood.hpp"
#include "vr_gadget.hpp"
#include "vr_handrig.hpp"
#include "vr_hands.hpp"
#include "vr_modelmetadata.hpp"
#include "vr_twohand.hpp"
#include "vr_units.hpp"
#include "vr_view.hpp"
#include "vr_weapons.hpp"
#include "vr_view_internal.hpp"
#include "glm/fwd.hpp"
#include "vr_agarmor.hpp"
#include "vr_armourstudio.hpp"
#include "vr_mpavatar.hpp"
#include "vr_shoulderjoin.hpp"
#include "vr_flatplay.hpp"
#include "vr_geom.hpp"
#include "vr_testkit.hpp"
#include "cvars/vr_cvars_body.hpp"
#include "cvars/vr_cvars_misc_g.hpp"
#include "cvars/vr_cvars_player.hpp"
#include "cvars/vr_cvars_weapon.hpp"
#include "tunables/vr_tunables_grapple.hpp"
#include "vr_api_host.h"
#include "vr_api_render.h"
#include "vr_seat_ctx.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Math/Acos.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"

namespace view_detail
{

// vr_body_wrist_info: per hand, how big the drawn hand is against the body (metres of the modelled body a hand unit,
// along the hand's x, y, z) and how far the body's posed wrist is from the hand's.
void wristInfo_f()
{
    const hands::State& s     = hands::current();
    const float         m2w   = units::metresToUnits() * units::bodyScale();
    const gadget::Pose& mount = gadget::pose();
    Con_Printf("wrist mount: bracers %d, valid %d, origin %.5f %.5f %.5f, straps %d\n",
               drawnBare() ? 0 : 1,
               mount.valid ? 1 : 0,
               mount.origin.x,
               mount.origin.y,
               mount.origin.z,
               static_cast<int>(entities().gadgetStrap[0].visible) + static_cast<int>(entities().gadgetStrap[1].visible));
    for (int hand = 0; hand < 2; hand++)
    {
        const view::ViewEntity& base = entities().hand[hand];
        if (!s.valid || !base.ent.model)
        {
            Con_Printf("wrist %d: no hand drawn\n", hand);
            continue;
        }
        const glm::vec3 w = rigHands()[hand].drawn ? vec3Of(handrig::data::wrist) : glm::vec3{-6.86f, -1.08f, 1.42f};
        const glm::vec3 o = view::modelPoint(base, w);
        const glm::vec3 k{glm::distance(view::modelPoint(base, w + glm::vec3{1.f, 0.f, 0.f}), o) / m2w,
                          glm::distance(view::modelPoint(base, w + glm::vec3{0.f, 1.f, 0.f}), o) / m2w,
                          glm::distance(view::modelPoint(base, w + glm::vec3{0.f, 0.f, 1.f}), o) / m2w};
        avatar::ForearmFrame f;
        const float          gap = entities().body.visible && avatar::forearmFrame(hand, 1.f, f)
                                       ? glm::distance(f.point, o) / m2w
                                       : -1.f;
        // The wrist from the controller in the play space's axes (as vr_mock_hand and vr_mock_camera take them: x
        // right, y up, -z forward), metres.
        const glm::vec3 d   = (o - s.gripPos[hand]) / units::metresToUnits();
        const float     yaw = glm::radians(s.turnYaw);
        const glm::vec3 fwd{za::cos(yaw), za::sin(yaw), 0.f}, right{za::sin(yaw), -za::cos(yaw), 0.f};
        // The forearm's direction there (play space) and the wrist's bend: the hand's forward against it, degrees.
        const glm::vec3 handFwd = glm::normalize(view::modelPoint(base, w + glm::vec3{1.f, 0.f, 0.f}) - o);
        const glm::vec3 fa      = gap >= 0.f ? f.axes[0] : handFwd;
        Con_Printf(
            "wrist %d: rig %d, body %s%s, m/unit %.5f %.5f %.5f, arm's wrist off the hand's %.2f mm; the wrist from "
            "the controller %.3f %.3f %.3f m, the forearm along %.3f %.3f %.3f (play space), the wrist bent %.0f deg\n",
            hand,
            rigHands()[hand].drawn ? 1 : 0,
            entities().body.visible && entities().body.ent.model ? entities().body.ent.model->name : "-",
            drawnBare() ? " (bare)" : "",
            k.x,
            k.y,
            k.z,
            gap * 1000.f,
            glm::dot(d, right),
            d.z,
            -glm::dot(d, fwd),
            glm::dot(fa, right),
            fa.z,
            -glm::dot(fa, fwd),
            glm::degrees(za::acos(CLAMP(-1.f, glm::dot(fa, handFwd), 1.f))));
    }
    Con_Printf(
        "wrist light: body %.3f %.3f %.3f, off hand %.3f %.3f %.3f, main hand %.3f %.3f %.3f (its own; drawn in the "
        "body's: %s)\n",
        bareLit().color.x,
        bareLit().color.y,
        bareLit().color.z,
        bareLit().hand[0].x,
        bareLit().hand[0].y,
        bareLit().hand[0].z,
        bareLit().hand[1].x,
        bareLit().hand[1].y,
        bareLit().hand[1].z,
        bareLitHand(&entities().hand[0].ent) >= 0 ? "yes" : "no");
}

// Blood dripping from the wounds (vr_body_blood, vr_bodyblood.cpp): from the hands where they are
// drawn, and the forearms while the body is posed.
void dripBlood(const SeatStep& own, const hands::State& s)
{
    avatar::HandPose        poses[2];
    const avatar::HandPose* drawn[2]{nullptr, nullptr};
    for (int hand = 0; hand < 2; hand++)
    {
        const view::ViewEntity& base = entities().hand[hand];
        if (base.visible && base.ent.model)
        {
            poses[hand] = drawnHand(s, hand);
            drawn[hand] = &poses[hand];
        }
    }
    const bool alive = cl.stats[STAT_HEALTH] > 0;
    bodyblood::update(own, s, drawn, alive ? damageLevel() : 0);
    // Bloody footprints and handprints (vr_bloodprints.cpp).
    bloodprints::frame(own.ctx(), drawn);
}

// ----------------------------------------------------------------------------
// The armour's plates on your body (vr_player_plates; archive/ROUND24.md, "The player's armour plates"). The server's
// word on them (QC vr_playerplates.qc, by QVR_SVC_ARMOR) says which pieces and what colour; here is how they come and
// go: a piece lost is gone at once (its debris flies from QC), a piece gained comes in over vr_player_plates_morph_time
// as a gun's other ammo's model does (the alias shader's dissolve, each entity its own morph: plate[0] the settled
// pieces, the others one change each), another colour dissolves out as the new one appears. The bones are the body's, a
// hidden piece's collapsed; the helmet is only ever drawn in a view that draws the head too (never from the eyes:
// plateBonePoses).
namespace
{

using PlateMorph = view::PlateMorphs::Morph;
static_assert(view::BodyPlates::maxMorphs == plateEntities - 1);

// Your plates: their morphs' state (view::morphPlates; resync: a new level or a load) and what the tests read.
struct PlayerPlates : view::PlateMorphs
{
    int entityPieces[plateEntities]{}; // each of entities.plate's pieces this frame
    int drawnFrame{-1};
    int fromEyes{0}, withHead{0}, fromEyesLast{0},
        withHeadLast{0}; // the pieces the views drew this frame, the last (the tests)
    int clone{0},
        cloneLast{0};    // the pieces the body's mirror image drew (PlatePass::Clone) this frame, the last (the tests)
    int bridgePieces{0}; // the pieces the joints' leather is over this frame (entities.plate[plateBridge])
    // A shadow light can include or hide the helmet. The posed-box cache distinguishes
    // these matrices by address, even when two lights draw the same plate in one pass.
    float plateBones[2][plateEntities][agarmor::playerPlatesMostBones * 12]{};
    // Eyes, mirrors and shadows share the limb pose of this body for the frame.
    int             jointFrame{-1}, jointPieces{}, jointCount{};
    const qmodel_t* jointModel{};
    float           jointBones[agarmor::playerBridgeMostBones * 12]{};
};
// Splitscreen (phase 7): each seat's own.
[[nodiscard]] PlayerPlates& ownPlates()
{
    return seat::part<PlayerPlates>(seat::current(), seat::Part::ViewPlates);
}

void beginPlateMorph(view::PlateMorphs& p, int pieces, int type, bool in, double now)
{
    if (!pieces)
    {
        return;
    }
    PlateMorph* slot = &p.morphs[0];
    for (PlateMorph& m : p.morphs)
    {
        slot = !slot->pieces                        ? slot
               : !m.pieces || m.start < slot->start ? &m
                                                    : slot; // (a free one, else the oldest ends now)
    }
    *slot = PlateMorph{pieces, type, now, in};
    p.begun++;
}

} // namespace

// An armour model (the plates, or the joints' leather) on `body` as it is drawn: its skin the armour's colour (`type`
// 1-3), its light and see-through the body's. Yours and the other players' (placeOtherPlates).
void placeOnBody(view::ViewEntity& ve, qmodel_t* model, const view::ViewEntity& body, int type, float morph)
{
    place(ve, model, {body.ent.origin[0], body.ent.origin[1], body.ent.origin[2]}, glm::vec3{0.f}, 0, false);
    ve.ent.skinnum   = type - 1;
    ve.ent.alpha     = body.ent.alpha;
    ve.lightMultiply = body.lightMultiply;
    ve.lightMod      = body.lightMod;
    ve.morph         = morph;
}

// The plates' bones (`numSlots` slots, each its body bone and piece) from a body's `src` (`have` bones), a piece not in
// `pieces` collapsed (its triangles gone), into `out`.
void fillPlateSlots(int numSlots, const int* slotBone, const int* slotPiece, const float* src, int have, int pieces, float* out)
{
    for (int slot = 0; slot < numSlots; slot++)
    {
        const int  b     = slotBone[slot];
        const bool shown = src && b < have && ((pieces >> slotPiece[slot]) & 1);
        for (int i = 0; i < 12; i++)
        {
            out[slot * 12 + i] = shown ? src[b * 12 + i] : 0.f;
        }
    }
}

// Your plates' morphs as the server's word on you changes (what drawBody draws on your body: `out`).
void platesNow(view::BodyPlates& out)
{
    PlayerPlates& p      = ownPlates();
    const bool    on     = vr_player_plates.ofThisSeat() != 0.f;
    int           type   = on ? za::max(agarmor::clientState(cl.viewentity, 0), 0) : 0;
    int           pieces = on && type > 0 ? za::max(agarmor::clientState(cl.viewentity, 1), 0) : 0;
    // (the Armour Studio on the player's kind: the armour it edits, whatever you wear; ARMOUR_STUDIO.md, "Your own body")
    int studioType = 0, studioPieces = 0;
    if (on && armourstudio::playerArmour(studioType, studioPieces))
    {
        type   = studioType;
        pieces = studioPieces;
    }
    view::morphPlates(p, on, type, pieces, vr_gametime, out);
}

// (the bodies whose pauldrons were drawn, a bit a side: their shoulder joins kept under them; shoulderBonePoses)
struct ShoulderUnder
{
    const entity_t* body{nullptr};
    int             frame{-1};
    unsigned        under{0};
};
constexpr int shoulderUnderCount = 64;
ShoulderUnder shoulderUnders[shoulderUnderCount]; // seat-shared: a body's own entry, the oldest taken for a new one

void noteUnder(const entity_t* body, unsigned under)
{
    ShoulderUnder* slot   = nullptr;
    ShoulderUnder* oldest = &shoulderUnders[0];
    for (ShoulderUnder& u : shoulderUnders) // (gemrev3 3.1: one scan, was two)
    {
        if (u.body == body)
        {
            slot = &u;
            break;
        }
        oldest = u.frame < oldest->frame ? &u : oldest;
    }
    slot        = slot ? slot : oldest;
    slot->body  = body;
    slot->frame = host_framecount;
    slot->under = under;
}

[[nodiscard]] unsigned underOf(const entity_t* body)
{
    for (const ShoulderUnder& u : shoulderUnders)
    {
        if (u.body == body)
        {
            return u.under;
        }
    }
    return 0u;
}

// Your skinned body (vr_body_mode 2 and 3; 1, the old floating torso, is 2), its arms reaching the drawn hands' wrists,
// the armour's plates on it (vr_player_plates) and the pauldrons (vr_body_pauldrons; after the Quake
// ranger's: a cap over each shoulder, carried by the clavicle and turning partly with the upper arm, and lames round the
// top of the upper arm, which they follow): view::drawBody, as every other player's copy is drawn, from the live rig.
void setupBody(const hands::State& s)
{
    const int mode = qvr::body::mode();
    avatar::hide();
    view::BodyDraw b;
    platesNow(b.plates);
    // Not while dead (the view lies on the floor) or at the end of a level.
    const bool alive                    = cl.stats[STAT_HEALTH] > 0 && !cl.intermission;
    b.shown                             = mode >= 1 && alive;
    b.player                            = cl.viewentity;
    b.s                                 = s;
    const avatar::HandPose handPoses[2] = {b.shown ? drawnHand(s, 0) : avatar::HandPose{},
                                           b.shown ? drawnHand(s, 1) : avatar::HandPose{}};
    b.poses                             = handPoses;
    // The build (vr_body_build): progs/vrbody_lean, vrbody (athletic), vrbody_brawny or vrbody_fem; their bare
    // forearms' (vr_body_bracers 0) if both hands are the jointed hand they are fitted round.
    b.build = avatar::bodyBuild();
    b.bare  = bareForearms() && rigHands()[0].drawn && rigHands()[1].drawn;
    b.legs  = mode >= 3;
    // Flatscreen play: the body rides the drawn view's own move off the pose's eye (the walk's bob, a step's easing) as
    // the drawn hands do (flatplay::drawnOffset), so the arms move with the hands. The whole body: its head height
    // stays (taking the bob in the legs changed the crouch's depth, and crouched the shoulders moved 2.5 on the screen
    // against 0.1), so the feet ride the step's easing too. (flatbob: not the walk's bob, view.c's or the forward one:
    // the body is posed off the eye without them, its feet on the floor, the hands and the camera bobbing.)
    b.ride                   = b.shown ? flatplay::bodyRide(s) : glm::vec3{0.f};
    b.shade                  = showPlayerState;
    view::PauldronLook& look = b.pauldrons;
    look.on                  = vr_body_pauldrons.value != 0.f;
    look.style               = static_cast<int>(vr_body_pauldron_style.value);
    look.size                = vr_body_pauldron_size.value;
    look.follow              = vr_body_pauldron_follow.value;
    look.offset              = {vr_body_pauldron_forward.value, vr_body_pauldron_out.value, vr_body_pauldron_up.value};
    look.build               = b.build;
    look.armour              = armorWorn();
    view::BodyEntities out;
    out.body        = &entities().body;
    out.plates      = entities().plate.data();
    out.numPlates   = plateEntities;
    out.platePieces = ownPlates().entityPieces;
    out.bridge      = &entities().plate[plateBridge];
    out.cap         = entities().pauldrons.cap.data();
    out.arm         = entities().pauldrons.arm.data();
    out.shoulder    = &entities().shoulder;
    qmodel_t* model = view::drawBody(b, out);
    drawnBuild()    = model && model != viewModel("progs/vrbody.mdl") ? b.build : 1;
    drawnBare()     = model && b.bare && model == viewModel(bodyModelName(b.build, true));
    if (entities().plate[plateBridge].visible)
    {
        ownPlates().bridgePieces = b.plates.pieces;
    }
}

// ----------------------------------------------------------------------------
// Weapon buttons

// The fingertip of `hand` that presses the other gun's buttons.
[[nodiscard]] glm::vec3 buttonFingertip(const hands::State& s, int hand)
{
    glm::vec3 fwd, right, up;
    hands::angleVectors(s.rot[hand], fwd, right, up);
    return s.pos[hand] + fwd * 2.f - up * 2.5f;
}

// The way a weapon button's face looks (the model's +z, as drawn).
[[nodiscard]] glm::vec3 buttonFace(const view::ViewEntity& button)
{
    const glm::vec3 d = view::modelPoint(button, {0.f, 0.f, 1.f}) - view::modelPoint(button, {0.f, 0.f, 0.f});
    return glm::length(d) > 1e-4f ? glm::normalize(d) : glm::vec3{0.f, 0.f, 1.f};
}

// The author: the ammo button pressed only from its front, never from behind it or its side. A fingertip coming within
// reach of it is a press only within vr_weapon_button_cone degrees of the button's face direction (180: from anywhere,
// as before), the cone's tip vr_weapon_button_depth units behind the button's middle (a fingertip coming in flat, just
// above the face, still counts). Its angle off the face in `angle`.
[[nodiscard]] bool buttonFromFront(const glm::vec3& fingertip, const glm::vec3& at, const glm::vec3& face, float& angle)
{
    const glm::vec3 d   = fingertip - (at - face * za::max(vr_weapon_button_depth.value, 0.f));
    const float     len = glm::length(d);
    angle               = len > 0.05f ? glm::degrees(za::acos(CLAMP(-1.f, glm::dot(d / len, face), 1.f))) : 0.f;
    return vr_weapon_button_cone.value >= 180.f || angle <= vr_weapon_button_cone.value;
}

void pressWeaponButtons(const hands::State& s)
{
    for (int k = 0; k < 4; k++)
    {
        const int               hand   = k & 1;
        const bool              front  = k >= 2;
        ButtonState&            st     = front ? frontButtonStates()[hand] : buttonStates()[hand];
        const view::ViewEntity& button = front ? entities().frontButton[hand] : entities().button[hand];
        if (!button.visible)
        {
            st.hover = false;
            continue;
        }
        const int       other     = 1 - hand;
        const glm::vec3 fingertip = buttonFingertip(s, other);
        const glm::vec3 buttonPos{button.ent.origin[0], button.ent.origin[1], button.ent.origin[2]};
        float           angle     = 0.f;
        const bool      fromFront = buttonFromFront(fingertip, buttonPos, buttonFace(button), angle);

        const float dist  = glm::distance(fingertip, buttonPos);
        const bool  hover = dist < buttonReach || (st.hover && dist < buttonReach + buttonLeave);
        if (developer.value >= 2 && glm::distance(fingertip, buttonPos) < 8.f) // (placing a button: how near the finger is)
        {
            Con_Printf("weapon button %d%s: the other fingertip %.1f from it (%.1f %.1f %.1f), %.0f deg off its face\n",
                       hand,
                       front ? " (front)" : "",
                       static_cast<double>(glm::distance(fingertip, buttonPos)),
                       static_cast<double>(fingertip.x),
                       static_cast<double>(fingertip.y),
                       static_cast<double>(fingertip.z),
                       static_cast<double>(angle));
        }
        if (hover && !st.hover && !fromFront)
        {
            if (developer.value)
            {
                Con_Printf("weapon button %d%s: not pressed, the fingertip came %.0f deg off its face (cone %g)\n",
                           hand,
                           front ? " (front)" : "",
                           static_cast<double>(angle),
                           static_cast<double>(vr_weapon_button_cone.value));
            }
        }
        else if (hover && !st.hover && !st.lastPress.within(buttonRepeat))
        {
            st.lastPress.mark();
            if (developer.value)
            {
                Con_Printf("weapon button %d%s: pressed, the fingertip came %.0f deg off its face\n",
                           hand,
                           front ? " (front)" : "",
                           static_cast<double>(angle));
            }
            // (Inserted: it runs next, before the rest of a mock script; a real game's buffer is empty then.)
            Cbuf_InsertText(front ? (hand == HAND_OFF ? "impulse 44\n" : "impulse 45\n")
                                  : (hand == HAND_OFF ? "impulse 42\n" : "impulse 43\n"));
        }
        st.hover = hover;
    }
}

void setupButton(int hand)
{
    view::ViewEntity&       ve     = entities().button[hand];
    const view::ViewEntity& weapon = entities().weapon[hand];
    const int               slot   = weapons::slotForModel(weapon.ent.model);

    if (!weapon.ent.model || slot < 0 || weapons::value(slot, Key::WpnButtonMode) == 0.f ||
        ammoButtonHidden(weapon.ent.model, nullptr)) // (ammomags: its ammo follows the rounds loaded)
    {
        ve.visible = false;
        return;
    }

    // On the weapon as it is drawn: mirrored as the weapon is, and turned with the pose it is drawn
    // from (a gun carried by its foregrip is drawn from the pose of the hand that let it go, not
    // from the carrying hand's: round 18).
    const twohand::HeldAs& held     = drawnAs()[hand];
    const bool             mirrored = held.mirrored;
    const glm::vec3 pos = view::anchorPosition(weapon,
                                               weapons::anchor(slot, Key::WpnButtonAnchor),
                                               weapons::vec(slot, Key::WpnButtonX, Key::WpnButtonY, Key::WpnButtonZ));

    glm::vec3 angles = weapons::vec(slot, Key::WpnButtonPitch, Key::WpnButtonYaw, Key::WpnButtonRoll);
    if (mirrored)
    {
        angles.z = -angles.z;
    }
    angles   = composeAngles(held.rot, angles);
    angles.x = -angles.x; // alias models' pitch is the other way

    place(ve, viewModel("progs/wpnbutton.mdl"), pos, angles, 0, mirrored);
}

// The grappling gun's front button (vr_grapple_front_button): the back button's place moved along the gun
// (vr_grapple_front_button_x/y/z, model units), turned as it is.
void setupFrontButton(int hand)
{
    view::ViewEntity&       ve     = entities().frontButton[hand];
    const view::ViewEntity& weapon = entities().weapon[hand];
    const int               slot   = weapon.ent.model ? weapons::slotForModel(weapon.ent.model) : -1;
    if (!vr_grapple_front_button.value || slot < 0 || !modelmeta::is(weapon.ent.model, modelmeta::Id::VGrpple) ||
        weapons::value(slot, Key::WpnButtonMode) == 0.f || !entities().button[hand].visible)
    {
        ve.visible = false;
        return;
    }
    const twohand::HeldAs& held     = drawnAs()[hand];
    const bool             mirrored = held.mirrored;
    const glm::vec3 pos = view::anchorPosition(weapon,
                                               weapons::anchor(slot, Key::WpnButtonAnchor),
                                               weapons::vec(slot, Key::WpnButtonX, Key::WpnButtonY, Key::WpnButtonZ) +
                                                   glm::vec3{vr_grapple_front_button_x.value,
                                                             vr_grapple_front_button_y.value,
                                                             vr_grapple_front_button_z.value});
    const view::ViewEntity& back = entities().button[hand];
    place(ve, viewModel("progs/wpnbutton.mdl"), pos, geom::vec(back.ent.angles), 0, mirrored);
    double& logAt = grappleDebug.frontLogAt;
    if (vr_grapple_debug.value >= 3 && developer.value && vr_gametime >= logAt)
    {
        logAt = vr_gametime + 0.5;
        Con_Printf("grapple: hand %d's gun: the back button at %.1f %.1f %.1f, the front one at %.1f %.1f %.1f\n",
                   hand,
                   static_cast<double>(back.ent.origin[0]),
                   static_cast<double>(back.ent.origin[1]),
                   static_cast<double>(back.ent.origin[2]),
                   static_cast<double>(pos.x),
                   static_cast<double>(pos.y),
                   static_cast<double>(pos.z));
    }
}

} // namespace view_detail

namespace qvr::view
{

void morphPlates(PlateMorphs& p, bool on, int type, int pieces, double now, BodyPlates& out)
{
    using view_detail::beginPlateMorph;
    using view_detail::PlateMorph;
    const float time = vr_player_plates_morph_time.value;
    if (p.resync)
    {
        p.resync      = false;
        p.settleUntil = now + 1.0;
    }
    if (now < p.settleUntil || time <= 0.f || !on)
    {
        for (PlateMorph& m : p.morphs)
        {
            m.pieces = 0;
        }
    }
    else if (type != p.type && p.type > 0 && type > 0)
    {
        // Another armour: the old colour's pieces out where the new one's come in (their noise the same: nothing shows twice).
        for (PlateMorph& m : p.morphs)
        {
            m.pieces = 0;
        }
        beginPlateMorph(p, p.pieces, p.type, false, now);
        beginPlateMorph(p, pieces, type, true, now);
    }
    else
    {
        for (PlateMorph& m : p.morphs)
        {
            m.pieces &= m.in ? pieces : m.pieces; // (one lost while it came in: gone)
        }
        beginPlateMorph(p, pieces & ~p.pieces, type, true, now);
    }
    p.type   = type;
    p.pieces = pieces;

    int coming = 0;
    for (PlateMorph& m : p.morphs)
    {
        const double t = time > 0.f ? (now - m.start) / static_cast<double>(time) : 1.0;
        m.pieces       = t >= 1.0 || t < 0.0 ? 0 : m.pieces;
        coming |= m.in ? m.pieces : 0;
    }

    out.on     = on;
    out.type   = type;
    out.pieces = pieces;
    out.coming = coming;
    for (int i = 0; i < BodyPlates::maxMorphs; i++)
    {
        const PlateMorph& m = p.morphs[i];
        const float t = time > 0.f ? za::clamp(static_cast<float>((now - m.start) / static_cast<double>(time)), 1e-3f, 1.f)
                                   : 1.f;
        out.morphPieces[i] = m.pieces;
        out.morphType[i]   = m.type;
        out.morphValue[i]  = (m.in ? 1.f : -1.f) * (2.f + t); // (the shader's kind 1, the seam amber: morphValue)
    }
}

void placePauldrons(const ViewEntity& body, const PauldronLook& look, int player, ViewEntity cap[2], ViewEntity arm[2])
{
    for (int side = 0; side < 2; side++)
    {
        cap[side].visible = false;
        arm[side].visible = false;
    }
    if (!look.on || !body.visible)
    {
        return;
    }

    // Skins: 0 leather, 1-3 the armours' colours, 4 steel.
    // (the armour's plates on: its colour is theirs, the caps the ranger's own leather, and none under a plate: below)
    const int skin = look.style == 1 ? (look.plates ? 0 : look.armour) : look.style >= 2 ? 4 : 0;

    // Made for the athletic build.
    const float         size   = CLAMP(0.25f, look.size, 4.f) * avatar::buildShape(look.build).pauldron;
    const float         k      = avatar::modelScale(&body.ent); // world units per model unit
    const unsigned char scale  = static_cast<unsigned char>(CLAMP(1.f, k * size * ENTSCALE_DEFAULT + 0.5f, 255.f));
    const float         follow = CLAMP(0.f, look.follow, 1.f);

    for (int side = 0; side < 2; side++)
    {
        avatar::Shoulder sh;
        if (!(player > 0 ? avatar::otherShoulder(player, side, sh) : avatar::shoulder(side, sh)))
        {
            return;
        }

        // A plate on this shoulder takes the cap's and the lames' place (they'd show through it).
        if (look.plates && (look.platePieces >> (side == 0 ? agarmor::PauldronL : agarmor::PauldronR)) & 1)
        {
            continue;
        }

        const bool mirrored = side == 1;
        // Offsets in the body's bind space: forward, out (left for the left side), up.
        const glm::vec3 offset = glm::vec3{look.offset.x, look.offset.y * (mirrored ? -1.f : 1.f), look.offset.z} * sh.m2w;

        const glm::quat capRot = glm::slerp(sh.clavicle, sh.upperArm, follow);
        const auto      part   = [&](ViewEntity& ve, const char* model, const glm::quat& rot)
        {
            const glm::mat3 m = glm::mat3_cast(rot);
            const glm::vec3 a = hands::anglesFromVectors(m[0], m[2]);
            view_detail::place(ve, view_detail::viewModel(model), sh.joint + rot * offset, {-a.x, a.y, a.z}, 0, mirrored);
            ve.ent.skinnum   = skin;
            ve.ent.scale     = scale;
            ve.ent.alpha     = body.ent.alpha;
            ve.lightMultiply = body.lightMultiply;
            ve.lightMod      = body.lightMod;
        };
        part(cap[side], "progs/vrpauldron.mdl", capRot);
        part(arm[side], "progs/vrpauldron_arm.mdl", sh.upperArm);
    }
}

void printPauldrons(const char* what, int ent, const ViewEntity cap[2])
{
    for (int side = 0; side < 2; side++)
    {
        const ViewEntity& ve = cap[side];
        if (ve.visible && ve.ent.model)
        {
            Con_Printf("%s: ent=%d side=%d skin=%d scale=%d at=%.2f %.2f %.2f\n",
                       what,
                       ent,
                       side,
                       ve.ent.skinnum,
                       ve.ent.scale,
                       ve.ent.origin[0],
                       ve.ent.origin[1],
                       ve.ent.origin[2]);
        }
    }
}

void printOwnPauldrons(int ent)
{
    printPauldrons("mp_pauldron_own", ent, entities().pauldrons.cap.data());
}

int plateBonePoses(const entity_t* e, const float** matrices, PlatePass pass)
{
    if (e == &entities().plate[plateBridge].ent)
    {
        // The joints' leather: from the body's bones as the views draw it (the limbs are the same in every pass)
        const entity_t& body = entities().body.ent;
        PlayerPlates&   p    = ownPlates();
        if (!matrices)
            return agarmor::playerBridgePosesInto(body.model, p.bridgePieces, nullptr, 0, nullptr);
        if (p.jointFrame != host_framecount || p.jointPieces != p.bridgePieces || p.jointModel != body.model)
        {
            const float* src  = nullptr;
            const int    have = VR_AliasBonePoses(&body, &src);
            p.jointCount      = agarmor::playerBridgePosesInto(body.model, p.bridgePieces, src, have, p.jointBones);
            p.jointFrame      = host_framecount;
            p.jointPieces     = p.bridgePieces;
            p.jointModel      = body.model;
        }
        *matrices = p.jointCount ? p.jointBones : nullptr;
        return p.jointCount;
    }
    int index = -1;
    for (int i = 0; i < plateEntities; i++)
    {
        index = e == &entities().plate[i].ent ? i : index;
    }
    if (index < 0)
    {
        return 0;
    }
    const entity_t& body      = entities().body.ent;
    int             numSlots  = 0;
    const int*      slotBone  = nullptr;
    const int*      slotPiece = nullptr;
    if (!agarmor::playerSlots(body.model, numSlots, slotBone, slotPiece))
    {
        return 0;
    }
    if (!matrices)
    {
        return numSlots;
    }
    const float* withHead = avatar::skinWithHead();
    const float* src      = nullptr;
    const int    have     = VR_AliasBonePoses(&body, nullptr);
    if (pass == PlatePass::Clone)
    {
        src = withHead;
    }
    else if (pass == PlatePass::Shadow)
    {
        (void)VR_AliasShadowBonePoses(&body, &src);
    }
    else
    {
        (void)VR_AliasBonePoses(&body, &src);
    }
    // The helmet where the head is drawn: never from the eyes, VR or flat-screen (the body's own rule: VR_AliasBonePoses).
    const bool    head   = src && src == withHead;
    PlayerPlates& p      = ownPlates();
    const int     pieces = p.entityPieces[index] & (head ? agarmor::allPieces : ~(1 << agarmor::Helmet));
    if (pass == PlatePass::View || pass == PlatePass::Clone)
    {
        // (rolled over by whichever pass draws first in a frame: the renderer may draw the image before its source)
        if (p.drawnFrame != host_framecount)
        {
            p.drawnFrame   = host_framecount;
            p.fromEyesLast = p.fromEyes;
            p.withHeadLast = p.withHead;
            p.cloneLast    = p.clone;
            p.fromEyes = p.withHead = p.clone = 0;
        }
        (pass == PlatePass::Clone ? p.clone : head ? p.withHead : p.fromEyes) |= pieces;
    }
    float* out = p.plateBones[head ? 1 : 0][index];
    view_detail::fillPlateSlots(numSlots, slotBone, slotPiece, src, have, pieces, out);
    *matrices = out;
    return numSlots;
}

qmodel_t* drawBody(const BodyDraw& b, const BodyEntities& out)
{
    ViewEntity& body = *out.body;
    body.visible     = false;
    for (int i = 0; i < out.numPlates; i++)
    {
        out.plates[i].visible = false;
        out.plates[i].morph   = 0.f;
        if (out.platePieces)
        {
            out.platePieces[i] = 0;
        }
    }
    out.bridge->visible = false;
    if (out.shoulder)
    {
        out.shoulder->visible = false;
    }
    qmodel_t* model = b.shown ? bodyModel(b.build, b.bare) : nullptr;
    if (model)
    {
        hands::State moved = b.s;
        moved.head += b.ride;
        const glm::vec3 origin = b.who ? avatar::poseOther(b.player, *b.who, moved, model, &body.ent, b.poses)
                                       : avatar::pose(moved, model, &body.ent, b.poses, b.legs);
        // (another's body posed: his skeleton kept)
        if (avatar::Skeleton k; !b.who || avatar::otherSkeleton(b.player, k))
        {
            view_detail::place(body, model, origin, glm::vec3{0.f}, 0, false);
            if (b.shade)
            {
                b.shade(body, b.s);
            }
            else
            {
                body.ent.skinnum   = 0;
                body.lightMultiply = false;
                body.lightMod      = glm::vec3{1.f};
            }
        }
        else
        {
            model = nullptr;
        }
    }

    // The armour's plates (the shell made as the body first shows: a level's load, not a first pickup's hitch, armour
    // or not), the settled pieces, the joints' leather over the pieces worn (settled or coming), each morph.
    const BodyPlates& p     = b.plates;
    qmodel_t*         armor = p.on && body.visible ? agarmor::playerArmorModel(model) : nullptr;
    if (armor)
    {
        const auto show = [&](int i, int pieces, int type, float morph)
        {
            if (pieces && i < out.numPlates)
            {
                view_detail::placeOnBody(out.plates[i], armor, body, type, morph);
                if (out.platePieces)
                {
                    out.platePieces[i] = pieces;
                }
            }
        };
        show(0, p.pieces & ~p.coming, p.type, 0.f);
        if (qmodel_t* bridge = p.pieces ? agarmor::playerBridgeModel(model) : nullptr)
        {
            view_detail::placeOnBody(*out.bridge, bridge, body, p.type, 0.f);
        }
        for (int i = 0; i < BodyPlates::maxMorphs; i++)
        {
            show(i + 1, p.morphPieces[i], p.morphType[i], p.morphValue[i]);
        }
    }

    PauldronLook look = b.pauldrons;
    look.plates       = p.on;
    look.platePieces  = static_cast<unsigned>(p.pieces);
    placePauldrons(body, look, b.who ? b.player : 0, out.cap, out.arm);
    noteUnder(&body.ent, out.cap ? (out.cap[0].visible ? 1u : 0u) | (out.cap[1].visible ? 2u : 0u) : 0u);


    // The shoulder joins (vr_body_shoulders): the body's skin, light and see-through; posed from its bones as drawn
    // (shoulderBonePoses).
    if (qmodel_t* joins = out.shoulder && body.visible ? shoulderjoin::modelFor(model) : nullptr)
    {
        view_detail::place(*out.shoulder, joins, geom::vec(body.ent.origin), glm::vec3{0.f}, 0, false);
        out.shoulder->ent.skinnum   = body.ent.skinnum;
        out.shoulder->ent.alpha     = body.ent.alpha;
        out.shoulder->lightMultiply = body.lightMultiply;
        out.shoulder->lightMod      = body.lightMod;
    }
    return model;
}

// (the bodies' shoulder joins' matrices: a slot an entity, made as each is drawn)
struct ShoulderSlot
{
    const entity_t* e{nullptr};
    int             frame{-1};
    float           bones[shoulderjoin::mostBones * 12]{};
};
constexpr int shoulderSlotCount = 64;
ShoulderSlot  shoulderSlots[shoulderSlotCount]; // seat-shared: each entity's own slot, the oldest taken for a new one


const entity_t* shoulderBody(const entity_t* e)
{
    if (!e)
    {
        return nullptr;
    }
    if (const entity_t* source = cloneSource(e))
    {
        e = source; // (the body's mirror image)
    }
    if (e == &entities().shoulder.ent)
    {
        return &entities().body.ent;
    }
    return mpavatar::shoulderBody(e);
}

int shoulderBonePoses(const entity_t* e, const float** matrices)
{
    const entity_t* body = shoulderBody(e);
    if (!body || !body->model)
    {
        return 0;
    }
    const float* src  = nullptr;
    const int    have = VR_AliasBonePoses(body, matrices ? &src : nullptr);
    if (!matrices)
    {
        return shoulderjoin::bones(body->model, nullptr, 0, nullptr);
    }
    ShoulderSlot* slot   = nullptr;
    ShoulderSlot* oldest = &shoulderSlots[0];
    for (ShoulderSlot& s : shoulderSlots) // (gemrev3 3.1: one scan, was two)
    {
        if (s.e == e)
        {
            slot = &s;
            break;
        }
        oldest = s.frame < oldest->frame ? &s : oldest;
    }
    slot        = slot ? slot : oldest;
    slot->e     = e;
    slot->frame = host_framecount;
    *matrices   = slot->bones;
    return shoulderjoin::bones(body->model, src, have, slot->bones, underOf(body));
}

int otherPlateBonePoses(const entity_t& body, bool bridge, int pieces, float* out, const float** matrices)
{
    if (bridge)
    {
        if (!matrices)
        {
            return agarmor::playerBridgePosesInto(body.model, pieces, nullptr, 0, nullptr);
        }
        const float* src  = nullptr;
        const int    have = VR_AliasBonePoses(&body, &src);
        *matrices         = out;
        return agarmor::playerBridgePosesInto(body.model, pieces, src, have, out);
    }
    int        numSlots  = 0;
    const int* slotBone  = nullptr;
    const int* slotPiece = nullptr;
    if (!agarmor::playerSlots(body.model, numSlots, slotBone, slotPiece))
    {
        return 0;
    }
    if (matrices)
    {
        // (his body's bones as drawn: seen from outside, with its head, so his helmet too)
        const float* src  = nullptr;
        const int    have = VR_AliasBonePoses(&body, &src);
        view_detail::fillPlateSlots(numSlots, slotBone, slotPiece, src, have, pieces, out);
        *matrices = out;
    }
    return numSlots;
}

void printOwnPlates(int ent)
{
    // (the settled ones, else the first coming in)
    const view::ViewEntity* shown = &entities().plate[0];
    for (int i = plateEntities - 1; i >= 0; i--)
    {
        shown = entities().plate[i].visible ? &entities().plate[i] : shown;
    }
    const view::ViewEntity& plate  = *shown;
    int                     coming = 0;
    for (const PlateMorph& m : ownPlates().morphs)
    {
        coming |= m.in ? m.pieces : 0;
    }
    Con_Printf("mp_plates_own: ent=%d type=%d pieces=%d skin=%d begun=%d coming=%d model=%s\n",
               ent,
               ownPlates().type,
               ownPlates().pieces,
               plate.visible ? plate.ent.skinnum : -1,
               ownPlates().begun,
               coming,
               plate.visible && plate.ent.model ? plate.ent.model->name : "-");
}

void platesResync()
{
    for (int i = 0; i < seat::maxSeats; i++) // (every seat's: the level is theirs too)
    {
        if (auto* plates = seat::partIfMade<PlayerPlates>(seat::at(i), seat::Part::ViewPlates))
        {
            plates->resync     = true;
            plates->jointFrame = -1;
        }
    }
}

bool playerArmourShown()
{
    return vr_player_plates.ofThisSeat() != 0.f && ownPlates().type > 0 && ownPlates().pieces != 0 &&
           entities().body.visible;
}

void platesInfo_f()
{
    const PlayerPlates& p    = ownPlates();
    const entity_t&     body = entities().body.ent;
    Con_Printf("plates: on %d, colour %d, pieces %d, morphs begun %d, body %s (visible %d, scale %.3f)\n",
               vr_player_plates.ofThisSeat() != 0.f ? 1 : 0,
               p.type,
               p.pieces,
               p.begun,
               body.model ? body.model->name : "-",
               entities().body.visible ? 1 : 0,
               static_cast<double>(avatar::modelScale(&body)));
    for (int i = 0; i < plateEntities; i++)
    {
        const view::ViewEntity& ve = entities().plate[i];
        Con_Printf("plates: entity %d: visible %d, pieces %d, skin %d, morph %.3f, model %s, origin %.1f %.1f %.1f, alpha %d, scale %d\n",
                   i,
                   ve.visible ? 1 : 0,
                   p.entityPieces[i],
                   ve.ent.skinnum,
                   static_cast<double>(ve.morph),
                   ve.ent.model ? ve.ent.model->name : "-",
                   static_cast<double>(ve.ent.origin[0]),
                   static_cast<double>(ve.ent.origin[1]),
                   static_cast<double>(ve.ent.origin[2]),
                   static_cast<int>(ve.ent.alpha),
                   static_cast<int>(ve.ent.scale));
    }
    if (qmodel_t* mod = entities().plate[0].ent.model; mod && mod->type == mod_alias)
    {
        const auto* hdr = static_cast<const aliashdr_t*>(Mod_Extradata(mod));
        Con_Printf("plates: %s: %d verts, %d indexes, %d bones, vbo %u/%u, skins %d (%d x %d), texture %p, flags %d, mins %.0f\n",
                   mod->name,
                   hdr->numverts_vbo,
                   hdr->numindexes,
                   hdr->numbones,
                   mod->meshvbo.id,
                   mod->meshindexesvbo.id,
                   hdr->numskins,
                   hdr->skinwidth,
                   hdr->skinheight,
                   static_cast<const void*>(hdr->gltextures[za::clamp(entities().plate[0].ent.skinnum, 0, 3)][0]),
                   mod->flags,
                   static_cast<double>(mod->mins[0]));
    }
    const float* m  = nullptr;
    const int    n  = plateBonePoses(&entities().plate[0].ent, &m, PlatePass::View);
    const float* b  = nullptr;
    const int    nb = VR_AliasBonePoses(&body, &b);
    Con_Printf("plates: drawn from the eyes %d, with the head %d, in the mirror image %d; %d slots, slot 0 row 0 %.3f %.3f %.3f %.3f; %d body bones, bone 1 row 0 %.3f %.3f %.3f %.3f\n",
               p.fromEyesLast,
               p.withHeadLast,
               p.cloneLast,
               n,
               n ? static_cast<double>(m[0]) : 0.0,
               n ? static_cast<double>(m[1]) : 0.0,
               n ? static_cast<double>(m[2]) : 0.0,
               n ? static_cast<double>(m[3]) : 0.0,
               nb,
               nb ? static_cast<double>(b[12]) : 0.0,
               nb ? static_cast<double>(b[13]) : 0.0,
               nb ? static_cast<double>(b[14]) : 0.0,
               nb ? static_cast<double>(b[15]) : 0.0);
}

// vr_player_plates_model_check's tally (its `end` prints and clears it).
testkit::Tally platesModelTally;

void platesModelCheck_f()
{
    testkit::Tally& c = platesModelTally;
    if (Cmd_Argc() > 1 && !ZA_STRCMP(Cmd_Argv(1), "end"))
    {
        c.verdict("ppmodel");
        c.reset();
        return;
    }
    if (!ZA_STRCMP(Cmd_Argv(1), "buffers"))
    {
        const float* plate = nullptr;
        const float* joint = nullptr;
        const int    slots = plateBonePoses(&entities().plate[0].ent, &plate, PlatePass::View);
        const int    verts = plateBonePoses(&entities().plate[plateBridge].ent, &joint, PlatePass::View);
        c.check(slots > 0 && verts > 0 && plate && joint && ownPlates().bridgePieces != 0);
        Con_Printf("ppmodel buffers %d %d %p %p\n",
                   host_framecount,
                   ownPlates().bridgePieces,
                   static_cast<const void*>(plate),
                   static_cast<const void*>(joint));
        return;
    }
    // The settled plates drawn, as the armour made for the body drawn ("<body>#armor"), the body the build's own.
    const view::ViewEntity& body      = entities().body;
    const view::ViewEntity& plate     = entities().plate[0];
    const char*             bodyName  = body.visible && body.ent.model ? body.ent.model->name : "-";
    const char*             plateName = plate.visible && plate.ent.model ? plate.ent.model->name : "-";
    const int               build     = avatar::bodyBuild();
    char                    want[MAX_QPATH];
    q_snprintf(want, sizeof(want), "%s#armor", bodyName);
    const bool bodyOk  = !ZA_STRCMP(bodyName, bodyModelName(build, drawnBare()));
    const bool plateOk = plate.ent.model && plate.ent.model->type == mod_alias && !ZA_STRCMP(plateName, want);
    const bool ok      = c.check(bodyOk && plateOk && ownPlates().entityPieces[0] != 0);
    Con_Printf("ppmodel: %s build %d, body %s, plates %s (pieces %d)\n",
               ok ? "ok" : "FAIL",
               build,
               bodyName,
               plateName,
               ownPlates().entityPieces[0]);
}

namespace
{

// The light each view entity was last drawn in (R_AliasLightFinish's, after VR_AliasLightModifier: modellight's
// vr_body_light_check), and the host frame. One slot a ViewEntity of the run (view::find).
struct LitNote
{
    glm::vec3 color{0.f};
    int       frame{-1};
};
constexpr za::SizeT litSlots = sizeof(view_detail::Entities) / sizeof(ViewEntity);
LitNote litNotes[litSlots + 1]; // seat-shared: a debug read of the last frame drawn (+ litSlot's none: never lit)

[[nodiscard]] za::SizeT litSlot(const entity_t* e)
{
    const ViewEntity* ve    = find(e);
    const auto*       first = reinterpret_cast<const ViewEntity*>(&entities());
    if (!ve || ve < first || ve >= first + litSlots)
    {
        return litSlots;
    }
    return static_cast<za::SizeT>(ve - first);
}

// Whether a model's skin `skin` has fullbright texels (drawn at full light whatever the light: Quake's palette's last
// 32 colours).
[[nodiscard]] bool hasFullbrights(const entity_t& e)
{
    if (!e.model || e.model->type != mod_alias)
    {
        return false;
    }
    const auto* hdr  = static_cast<const aliashdr_t*>(Mod_Extradata(e.model));
    const int   skin = za::clamp(e.skinnum, 0, za::max(hdr->numskins - 1, 0));
    return hdr->fbtextures[skin][0] != nullptr;
}

} // namespace

void noteLit(const entity_t* e, const float lightcolor[3])
{
    const za::SizeT slot = litSlot(e);
    if (slot < litSlots)
    {
        litNotes[slot] = LitNote{glm::vec3{lightcolor[0], lightcolor[1], lightcolor[2]}, host_framecount};
    }
}

// vr_body_light_check: what is worn on the body (the pauldrons, the pouches and the rounds in the ammo pouch, the
// holstered weapons) lit as the body is (modellight, his note 2026-12-01: "some parts of the player model seem to be
// fullbright or lighted even in total darkness"): each drawn this frame or the last at most 1.25 times as bright as the
// body (+0.02), and none with fullbright texels. BODYLIGHT lines, then "bodylight_test: N
// passed, M failed".
void bodyLightCheck_f()
{
    testkit::Tally tally;
    const LitNote& body = litNotes[litSlot(&entities().body.ent)];
    if (!entities().body.visible || body.frame < host_framecount - 2)
    {
        Con_Printf("BODYLIGHT FAIL the body not drawn\n");
        tally.check(false);
        tally.verdict("bodylight_test");
        return;
    }
    const float bodySum = body.color.x + body.color.y + body.color.z;
    Con_Printf("BODYLIGHT body %.3f %.3f %.3f\n", body.color.x, body.color.y, body.color.z);
    constexpr float tolerance = 1.25f;
    int             parts     = 0;
    const auto      part      = [&](const ViewEntity& ve, const char* what)
    {
        const LitNote& n = litNotes[litSlot(&ve.ent)];
        if (!ve.visible || !ve.ent.model || n.frame < host_framecount - 2)
        {
            if (ve.visible && ve.ent.model)
            {
                Con_Printf("BODYLIGHT %s (%s): not drawn lately (frame %d, now %d)\n",
                           what,
                           ve.ent.model->name,
                           n.frame,
                           host_framecount);
            }
            return;
        }
        parts++;
        const float sum = n.color.x + n.color.y + n.color.z;
        const bool  fb  = hasFullbrights(ve.ent);
        const bool  ok  = sum <= bodySum * tolerance + 0.02f && !fb;
        Con_Printf("BODYLIGHT %s %s (%s): %.3f %.3f %.3f, %.2fx the body's%s\n",
                   ok ? "PASS" : "FAIL",
                   what,
                   ve.ent.model->name,
                   n.color.x,
                   n.color.y,
                   n.color.z,
                   bodySum > 0.f ? sum / bodySum : 0.f,
                   fb ? ", fullbright texels" : "");
        tally.check(ok);
    };
    for (int side = 0; side < 2; side++)
    {
        part(entities().pauldrons.cap[side], "pauldron");
        part(entities().pauldrons.arm[side], "pauldron lames");
    }
    part(entities().pouch, "grenade pouch");
    part(entities().ammoPouch, "ammo pouch");
    for (const ViewEntity& item : entities().ammoPouchItem)
    {
        part(item, "ammo pouch round");
    }
    for (const ViewEntity& h : entities().holster)
    {
        part(h, "holstered weapon");
    }
    Con_Printf("BODYLIGHT %d parts drawn\n", parts);
    tally.check(parts > 0);
    tally.verdict("bodylight_test");
}

int platesState(int what)
{
    const PlayerPlates& p      = ownPlates();
    int                 coming = 0, going = 0;
    const PlateMorph*   newest = nullptr;
    for (const PlateMorph& m : p.morphs)
    {
        coming |= m.in ? m.pieces : 0;
        going |= m.in ? 0 : m.pieces;
        newest = m.in && m.pieces && (!newest || m.start > newest->start) ? &m : newest;
    }
    int        slots = 0;
    const int* bone  = nullptr;
    const int* piece = nullptr;
    switch (what)
    {
        case 10:
            return p.entityPieces[0];
        case 11:
            return coming;
        case 12:
            return going;
        case 13:
        {
            const float time = vr_player_plates_morph_time.value;
            return newest && time > 0.f
                       ? static_cast<int>((vr_gametime - newest->start) / static_cast<double>(time) * 1000.0)
                       : 0;
        }
        case 14:
            return p.begun;
        case 15:
            return p.fromEyesLast;
        case 16:
            return p.withHeadLast;
        case 17:
            return agarmor::playerSlots(entities().body.ent.model, slots, bone, piece) ? slots : 0;
        case 18:
            return p.type;
        case 19:
            return p.cloneLast;
        default:
            return -1;
    }
}

} // namespace qvr::view
