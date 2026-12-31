// vr_weaponfx.cpp -- see vr_weaponfx.hpp.

#include "vr_framestep.hpp"
#include "vr_revspin.hpp"
#include "q_types.h"
#include "vr_hand.hpp"
#include <stdlib.h>
#include "vr_animrec.hpp"
#include "vr_seat.hpp"
#include "vr_testkit.hpp"
#include "vr_kickcancel.hpp"
#include "vr_random.hpp"
#include "vr_flatxhair.hpp"
#include "vr_modelmetadata.hpp"
#include "vr_weaponfx.hpp"
#include "vr_grass.hpp"
#include "vr_amb_webs.hpp"
#include "vr_amb_moss.hpp"
#include "vr_grasscut.hpp"
#include "vr_mpavatar.hpp"
#include "vr_adcrossbow.hpp"
#include "vr_adweapons.hpp"
#include "vr_adguns.hpp"
#include "vr_armrun.hpp"
#include "vr_autopump.hpp"
#include "vr_bttrails.hpp"
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/geometric.hpp>
#include "common.h"
#include "cvar.h"
#include "protocol.h"
#include "cmd.h"
#include "console.h"
#include "vid.h"
#include "render.h"
#include "screen.h"
#include "client.h"
#include "gl_model.h"
#include "glquake.h"
#include "host.h"
#include "vr_view.hpp"
#include "vr_gunfx.hpp"
#include "vr_weapon_ids.h"
#include "vr_anchor.hpp"
#include "vr_backend.hpp"
#include "cvars/vr_cvars_debug.hpp"
#include "cvars/vr_cvars_misc_e.hpp"
#include "cvars/vr_cvars_misc_m.hpp"
#include "cvars/vr_cvars_misc_r.hpp"
#include "cvars/vr_cvars_misc_t.hpp"
#include "cvars/vr_cvars_weapon.hpp"
#include "tunables/vr_tunables_misc_m.hpp"
#include "tunables/vr_tunables_misc_t.hpp"
#include "vr_geom.hpp"
#include "vr_gfx.hpp"
#include "vr_gunsfx.hpp"
#include "vr_hands.hpp"
#include "vr_lancecharge.hpp"
#include "vr_mem.hpp"
#include "vr_particles.hpp"
#include "vr_particle_events.hpp"
#include "vr_protocol.hpp"
#include "vr_hash.hpp"
#include "vr_profile.hpp"
#include "vr_render.hpp"
#include "vr_trace_client.hpp"
#include "vr_units.hpp"
#include "vr_weapons.hpp"
#include "vr_twohand.hpp"
#include "vr_weight.hpp"

#include "Zancle/Base/GetArraySize.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/String/String.hpp"
#include "Zancle/Vocabulary/Span.hpp"
#include "vr_api_host.h"


namespace qvr::weaponfx
{
namespace
{

using weapons::Key;

constexpr const char* flashModelName   = "progs/vr_muzzleflash.mdl"; // (one pointer: view::viewModel's key)
constexpr float       flashModelLength = 7.6f;                       // the flash's length in its model

// A shot's kick: when, how hard back and up (of the weapon's own Kick Back and of its Muzzle Rise: 1, but an AD gun
// variant's feel; held in both hands, their two-handed shares), how long it lasts (its kick up and its Return Time:
// weapons::recoilKickSeconds) and a little sideways (of the rise).
struct Kick
{
    double time{-1.0};
    float  back{0.f};
    float  rise{0.f};
    float  duration{0.f};
    float  sideways{0.f};
};

constexpr int maxKicks = 8; // a burst's rounds overlapping
struct HandFx
{
    int    slot{-1}; // the weapon slot that fired: another in the hand, and its effects are gone
    Kick   kicks[maxKicks];
    int    nextKick{0};
    double flashAt{-1.0}; // the flash shown since (cl.time); -1 none
    float  flashRoll{0.f};
    float  flashJitter{1.f};
    int    variant{-1};       // an AD gun variant's (vr_adguns.hpp FireFeel), else -1
    bool   burst{false};      // its shot's particles still to leave its muzzle (frame: where the gun is drawn)
    double streamStart{-1.0}; // a stream weapon firing since (cl.time; streamed); -1 none
    double streamLast{-1.0};  // its last flame
};

// A stream's flames come every 0.1 s (vr_adgun_pyro_rate, _fumigator_rate): it is still firing this long after one.
constexpr float streamHold = 0.16f;
// The stream shake at Stream Shake 1 (a share of a shot's kick: times the weapon's Kick Back and Muzzle Rise): a steady
// lean (at 1.5 cm and 4 degrees: 0.15 cm back, 0.4 degrees up) and a tremble around it, up and down and sideways.
constexpr float streamLean     = 0.1f;
constexpr float streamTremble  = 0.06f;
constexpr float streamSideways = 1.2f;
// Its rumble at Stream Rumble 1: the light buzz each flame had (the QC's VRGunHaptic(hand, 0.1, 40, 0.4)), a flame's
// time and a little more so the buzz is unbroken.
constexpr float streamHapticAmplitude = 0.4f;
constexpr float streamHapticHz        = 40.f;
constexpr float streamHapticSeconds   = 0.12f;
// Equipping and shooting in one move can deliver the shot before the remote
// gun has a drawn muzzle. Keep these events with the view that read them.
struct PendingShot
{
    double       at;
    int          ent;
    int          hand;
    bool         repeat;
    gunfx::Puffs smoke;
};

struct WeaponFxSeat
{
    HandFx      handFx[2];
    PendingShot pending[2 * MAX_SCOREBOARD];
    int         numPending{0};
};
[[nodiscard]] WeaponFxSeat& fxSeat(seat::Seat& s)
{
    return seat::part<WeaponFxSeat>(s, seat::Part::WeaponFx);
}
[[nodiscard]] WeaponFxSeat& fxSeat()
{
    return fxSeat(seat::current());
}

// The AD gun variant `hand` holds (vr_adgunart.cpp), else -1.
[[nodiscard]] int heldVariant(int hand)
{
    const qmodel_t* m = weapons::heldModel(hand);
    return m ? adguns::variantOf(m->name) : -1;
}

// A monster's flash (a grunt's or an enforcer's): its entity, since when, turned how.
struct EnemyFlash
{
    int    ent{0};
    double at{-1.0};
    float  roll{0.f};
    // A weapon a monster holds (QC vr_armedgrunt.qc: an armed grunt's, drawn as a lying weapon): its slot's own flash
    // at its Muzzle anchor, as yours (-1: a monster's own gun, monsterGuns).
    int  slot{-1};
    int  variant{-1};
    bool told{false}; // (vr_debug_weaponfx: its place printed)
    int  hand{-1}; // another player's shot (syncfix2): his copy's weapon in this hand (mpavatar::drawnWeapon), as yours
    int  seat{-1}; // splitscreen: ... in this seat's view, whose client read it (-1, a monster's: in every seat's)
    int  frame{-1}; // the host frame it was fed in
};
EnemyFlash enemyFlashes[maxEnemyFlashes];

struct Tracer
{
    glm::vec3 from{0.f};
    glm::vec3 dir{0.f};
    float     distance{0.f}; // to what it hit
    float     speed{0.f};    // units a second
    float     length{0.f};   // units
    float     width{0.f};    // units
    glm::vec3 colour{0.f};
    double    start{-1.0}; // cl.time; -1 none
};
constexpr int maxTracers = 128; // two hands of super shotgun pellets and a room of grunts
Tracer        tracers[maxTracers];
int           nextTracer  = 0;
int           liveTracers = 0;

// Visual randomness (no sequence that matters): 0..1.
unsigned seed = 0x2545F491u;
// The draws' buffers (the main thread).
struct WeaponFxScratch
{
    za::Vector<gfx::Vertex> ribbons; // the tracers (drawTranslucent)
};
mem::Scratch<WeaponFxScratch> weaponfxScratch{"weaponfx"};

// The monsters' guns (Quake VR's models: each gun a separate piece of its model, vr_monstermods.cpp), rigid: the middle
// of the muzzle's ring or face and of its rear on the barrel's line give its muzzle and which way it points in any frame,
// its recoil animation's too. Anchors (vr_anchor.hpp) at those vertices, each once, with how many of the vertices it
// stands for (a UV seam's twins share a point: the middle is the vertices' mean, as when they were picked; none: one
// each); the model's vertex count says it is the model they were picked on.
// - soldier.mdl (vertices 463..548): found in its first fire frame, shoot5, where it points along +x; the gun's length
//   stays 28.4..28.6 model units in shoot1..9.
// - enforcer.mdl (vertices 22, 23, 100, 400..430, 455..478: the rifle make_enemyguns.py cuts out): its muzzle face (the 7
//   vertices furthest along the rifle) and 5 at its back whose middle lies on the rifle's long axis (0.02 degrees off it
//   in attack6, the fire frame; 0.3 at most in the others); 29.9..30.3 model units apart in every frame.
struct MonsterGun
{
    modelmeta::Id               model{};
    int                         verts{};
    za::Span<const char* const> muzzle;
    za::Span<const char* const> rear;
    za::Span<const float>       muzzleTwins; // per muzzle anchor, the vertices it stands for (empty: 1 each)
    za::Span<const float>       rearTwins;
};
constexpr const char* soldierMuzzle[]      = {"13.8246 14.6358 5.0417",
                                              "12.9522 14.3738 2.6583",
                                              "15.5694 13.8499 5.3065",
                                              "14.4062 13.3259 1.8638",
                                              "16.7327 12.8019 4.2472",
                                              "15.8603 12.5399 1.8638"};
constexpr float       soldierMuzzleTwins[] = {2.f, 2.f, 3.f, 3.f, 2.f, 2.f}; // (14 vertices)
constexpr const char* soldierRear[] =
    {"2.1924 -10.5148 12.1918", "3.3556 -11.3008 11.927", "2.4832 -11.3008 9.014", "4.5188 -11.8248 11.3974"};
constexpr float       soldierRearTwins[] = {1.f, 2.f, 2.f, 1.f}; // (6 vertices)
constexpr const char* enforcerMuzzle[] =
    {"4.8719 21.5425 14.2786",
     "4.8719 21.5425 18.402",
     "7.3325 21.5425 17.5184",
     "7.0249 21.5425 15.7512",
     "4.8719 21.5425 16.3403",
     "2.719 21.868 15.4567",
     "3.0266 21.868 17.2238"};
constexpr const char* enforcerRear[] = {"3.6417 -8.3993 16.6348",
                                        "2.719 -7.7484 17.5184",
                                        "3.3341 -11.9793 11.9224",
                                        "4.8719 -7.0975 11.3333",
                                        "4.2568 -11.9793 11.9224"};
static_assert(za::getArraySize(soldierMuzzle) == za::getArraySize(soldierMuzzleTwins) &&
              za::getArraySize(soldierRear) == za::getArraySize(soldierRearTwins));
// AD support: AD's soldier (progs/mon_soldier.mdl, AD's pak0) is soldier.mdl's mesh, its vertices numbered alike (the
// gun 463..548), its frame 0 placed 0.07..0.12 further along x: the same vertices' places in its own file (found in
// shoot5 as soldier.mdl's; its rocket soldier fires in shoot6, the gun 29.1 units long there). Its rocket soldier's
// shots (QC ad_army_fire_rocket: weaponfired QVR_FIRED_ROCKET) come out of the gun as a rocket tube's (vr_gunfx.cpp).
constexpr const char* adSoldierMuzzle[] = {"13.8953 14.6358 5.0417",
                                           "13.0263 14.3738 2.6583",
                                           "15.6333 13.8498 5.3065",
                                           "14.4747 13.3259 1.8638",
                                           "16.7920 12.8019 4.2472",
                                           "15.9230 12.5399 1.8638"};
constexpr const char* adSoldierRear[] =
    {"2.3087 -10.5149 12.1918", "3.4674 -11.3008 11.9270", "2.5984 -11.3008 9.0140", "4.6260 -11.8248 11.3974"};
static_assert(za::getArraySize(adSoldierMuzzle) == za::getArraySize(soldierMuzzleTwins) &&
              za::getArraySize(adSoldierRear) == za::getArraySize(soldierRearTwins));
const MonsterGun monsterGuns[] = {
    {modelmeta::Id::Soldier, 555, soldierMuzzle, soldierRear, soldierMuzzleTwins, soldierRearTwins},
    {modelmeta::Id::AdSoldier, 555, adSoldierMuzzle, adSoldierRear, soldierMuzzleTwins, soldierRearTwins}, // AD support
    {modelmeta::Id::Enforcer, 479, enforcerMuzzle, enforcerRear, {}, {}},
};
constexpr float flashOfGun = 0.3f; // a monster's flash, as long as this share of its gun

// The monster gun `e` is drawn with (one of monsterGuns, its model's vertex count checked), or none.
[[nodiscard]] const MonsterGun* monsterGun(const entity_t& e)
{
    if (!e.model || e.model->type != mod_alias)
    {
        return nullptr;
    }
    const auto& info = modelmeta::get(e.model);
    for (const MonsterGun& g : monsterGuns)
    {
        if (info.is(g.model))
        {
            const auto* hdr = static_cast<const aliashdr_t*>(Mod_Extradata(e.model));
            return hdr->numverts == g.verts ? &g : nullptr;
        }
    }
    return nullptr;
}

// A monster's gun's muzzle and where it points (unit), as drawn; its length in the world. False when it has none.
[[nodiscard]] bool monsterMuzzle(const entity_t& e, glm::vec3& muzzle, glm::vec3& dir, float& gunLength)
{
    const MonsterGun* gun = monsterGun(e);
    if (!gun)
    {
        return false;
    }
    const auto middle = [&](za::Span<const char* const> anchors, za::Span<const float> twins)
    {
        glm::vec3 sum{0.f};
        float     count = 0.f;
        for (za::SizeT i = 0; i < anchors.size(); i++)
        {
            const float w = twins.empty() ? 1.f : twins[i];
            sum += anchor::posedAnchor(e, anchors[i], 0.f) * w;
            count += w;
        }
        return sum / count;
    };
    float m[16];
    render::entityMatrix(e, false, e.scale ? e.scale : ENTSCALE_DEFAULT, glm::vec3{0.f}, m);
    const auto world = [&](const glm::vec3& v)
    {
        return glm::vec3{m[0] * v.x + m[4] * v.y + m[8] * v.z + m[12],
                         m[1] * v.x + m[5] * v.y + m[9] * v.z + m[13],
                         m[2] * v.x + m[6] * v.y + m[10] * v.z + m[14]};
    };
    muzzle               = world(middle(gun->muzzle, gun->muzzleTwins));
    const glm::vec3 back = muzzle - world(middle(gun->rear, gun->rearTwins));
    gunLength            = glm::length(back);
    if (gunLength < 1e-3f)
    {
        return false;
    }
    dir = back / gunLength;
    return true;
}

// A kick's share now: up quickly (min(35 ms, 0.3 of it): weapons::recoilKickSeconds's kick up), then smoothly back to 0
// at `duration`.
[[nodiscard]] float envelope(float t, float duration)
{
    if (t < 0.f)
    {
        return 0.f;
    }
    const float rise = za::min(0.035f, 0.3f * duration);
    if (t < rise)
    {
        const float x = 1.f - t / rise;
        return 1.f - x * x;
    }
    const float x = (t - rise) / (duration - rise);
    if (x >= 1.f)
    {
        return 0.f;
    }
    return 1.f - x * x * (3.f - 2.f * x);
}

// Slot `slot`'s weapon's kick, s in all: its Return Time (kept off 0; times `share`: twoHandRecoil) and the kick up
// before it.
[[nodiscard]] float kickSeconds(int slot, float share = 1.f)
{
    return weapons::recoilKickSeconds(za::max(weapons::value(slot, Key::RecoilReturn) * share, 0.014f));
}

// twoHandRecoil's, held `support` (0..1) two-handed: each of Weapon Effects' Two-Handed shares times the weapon's own
// (vr_recoil_2h_kick x Key::Recoil2hKick, and so on), blended in by the grip's transition.
[[nodiscard]] TwoHandShares twoHandShare(int slot, float support)
{
    const float s     = za::clamp(support, 0.f, 1.f);
    const auto  share = [&](const cvar_t& global, Key own)
    {
        const float both = za::max(global.value, 0.f) * za::max(weapons::value(slot, own), 0.f);
        return 1.f + (both - 1.f) * s;
    };
    return {share(vr_recoil_2h_kick, Key::Recoil2hKick),
            share(vr_recoil_2h_rise, Key::Recoil2hRise),
            share(vr_recoil_2h_time, Key::Recoil2hTime),
            share(vr_recoil_2h_haptic, Key::Recoil2hHaptic)};
}

// A shot's kick now from slot `slot`'s weapon (its AD variant's `feel`), `share` (twoHandRecoil) as hard back, as far
// up and as long back to rest.
[[nodiscard]] Kick shotKick(int slot, const adguns::FireFeel& feel, const TwoHandShares& share)
{
    Kick k;
    k.time     = cl.time;
    k.back     = za::max(feel.recoil, 0.f) * share.kick;
    k.rise     = za::max(feel.recoil, 0.f) * share.rise;
    k.duration = za::max(kickSeconds(slot, share.time) * feel.recoilTime, 0.02f);
    k.sideways = vrand::lcg01(seed) * 2.f - 1.f;
    return k;
}

// The recoil of a kick `back` and `rise` (its shots' strengths at their envelopes, summed and capped) and `sideways` of
// slot `slot`'s weapon: cm kicked back, degrees tipped up (pitch, negative) and turned (yaw, a quarter of the rise):
// its Kick Back and Muzzle Rise times Weapon Effects' Recoil Amount.
struct RecoilAmount
{
    float backCm{0.f};
    float pitch{0.f};
    float yaw{0.f};
};

[[nodiscard]] RecoilAmount recoilAmount(int slot, float back, float rise, float sideways)
{
    const float amount = za::max(vr_recoil_amount.value, 0.f);
    const float cm     = za::max(weapons::value(slot, Key::RecoilKick), 0.f) * amount;
    const float deg    = za::max(weapons::value(slot, Key::RecoilRise), 0.f) * amount;
    return {cm * back, -deg * rise, 0.25f * deg * sideways};
}

void forget(int hand)
{
    HandFx& h = fxSeat().handFx[hand];
    h         = HandFx{};
}

// `hand`'s weapon fired (the QC's, or vr_weaponfx_test).
void localFired(int hand, gunfx::Puffs smoke = {})
{
    const int slot = weapons::heldSlot(hand);
    if (slot < 0 || slot == weapons::fistSlot())
    {
        return;
    }
    revspin::fired(hand);             // (no revolver spin's flick for a moment: its recoil lockout)
    animrec::event("fire", hand, ""); // (recorded while the animation recorder runs: the detail its model)
    if (slot == weapons::slotForName("progs/v_shot.mdl"))
    {
        autopump::fired(hand); // (the shotgun's auto pump: vr_autopump.cpp)
    }
    adcrossbow::fired(hand);         // AD support: the crossbow's string and bolt (vr_adcrossbow.cpp: if it is one)
    adweapons::fired(hand);          // AD support: the Widowmaker's barrels (vr_adweapons.cpp: if it is one)
    weight::heavyKick(hand);         // heavy handling: a heavy weapon fired in one hand kicks up (the aim with it)
    gunsfx::fired(hand);             // its haptic punch (vr_gunsfx.cpp)
    gunfx::playerFired(hand, smoke); // its sparks and smoke at its drawn muzzle (vr_gunfx.cpp: at frame)
    HandFx& h = fxSeat().handFx[hand];
    if (h.slot != slot)
    {
        forget(hand);
        h.slot = slot;
    }
    // An AD gun variant's own feel over its slot's (the burst rifle's) settings.
    h.variant                   = heldVariant(hand);
    const adguns::FireFeel feel = h.variant >= 0 ? adguns::fireFeel(h.variant) : adguns::FireFeel{};
    h.burst                     = h.variant >= 0 && feel.burst != adguns::FireFeel::None;
    const bool recoil = vr_weapon_recoil.value != 0.f &&
                        (weapons::value(slot, Key::RecoilKick) > 0.f || weapons::value(slot, Key::RecoilRise) > 0.f);
    const TwoHandShares share = twoHandRecoil(hand, slot); // (held in both hands: less, and back sooner)
    if (recoil)
    {
        h.kicks[h.nextKick] = shotKick(slot, feel, share);
        h.nextKick          = (h.nextKick + 1) % maxKicks;
    }
    const bool flash = vr_muzzle_flash.value != 0.f && weapons::value(slot, Key::Flash) != 0.f && feel.flash > 0.f;
    if (flash)
    {
        h.flashAt     = cl.time;
        h.flashRoll   = vrand::lcg01(seed) * 360.f;
        h.flashJitter = 0.85f + 0.3f * vrand::lcg01(seed);
    }
    if (vr_debug_weaponfx.value)
    {
        Con_Printf(
            "weaponfx fired t %.3f hand %d slot %d recoil %d (%.2f cm, %.2f deg, %.3f s; two-handed %.2f %.2f %.2f "
            "%.2f) flash %d (%.2f, %.3f s) adgun %d burst %d\n",
            cl.time,
            hand,
            slot,
            recoil ? 1 : 0,
            weapons::value(slot, Key::RecoilKick) * feel.recoil * share.kick,
            weapons::value(slot, Key::RecoilRise) * feel.recoil * share.rise,
            kickSeconds(slot, share.time) * feel.recoilTime,
            share.kick,
            share.rise,
            share.time,
            share.haptic,
            flash ? 1 : 0,
            weapons::value(slot, Key::FlashSize) * feel.flash,
            weapons::value(slot, Key::FlashTime) * feel.flashTime,
            h.variant,
            static_cast<int>(feel.burst));
    }
}

// `hand`'s stream weapon put out a flame (the QC's weaponfired hand + 2: the AD flamethrower's, the poison sprayer's):
// it trembles while the flames come (streamShake) and the hand buzzes lightly.
void streamed(int hand)
{
    const int slot = weapons::heldSlot(hand);
    if (slot < 0 || slot == weapons::fistSlot())
    {
        return;
    }
    HandFx& h = fxSeat().handFx[hand];
    if (h.slot != slot)
    {
        forget(hand);
        h.slot = slot;
    }
    if (h.streamStart < 0.0 || cl.time - h.streamLast > static_cast<double>(streamHold))
    {
        h.streamStart = cl.time;
    }
    h.streamLast       = cl.time;
    const float rumble = za::max(weapons::value(slot, Key::StreamHaptic), 0.f);
    if (rumble > 0.f)
    {
        haptics::pulse(hand, streamHapticSeconds, za::min(streamHapticAmplitude * rumble, 1.f), streamHapticHz);
    }
    if (vr_debug_weaponfx.value)
    {
        Con_Printf("weaponfx stream t %.3f hand %d slot %d shake %.2f rumble %.2f (since %.3f)\n",
                   cl.time,
                   hand,
                   slot,
                   weapons::value(slot, Key::StreamShake),
                   rumble,
                   h.streamStart);
    }
}

// `h`'s stream shake now, a kick and its sideways share as recoilOffset sums a shot's: nothing without a stream or at
// its weapon's Stream Shake 0 (Weapon Effects' Weapon Recoil off: recoilOffset draws none); while the flames come it
// leans (in over 50 ms) and trembles (three waves of the clock, the same each run), and after the last it settles over
// a shot's kick's time (kickSeconds).
void streamShake(HandFx& h, float& kick, float& sideways)
{
    if (h.streamStart < 0.0)
    {
        return;
    }
    const float shake  = za::max(weapons::value(h.slot, Key::StreamShake), 0.f);
    const float since  = static_cast<float>(cl.time - h.streamStart);
    const float after  = static_cast<float>(cl.time - h.streamLast) - streamHold;
    const float settle = kickSeconds(h.slot);
    if (after >= settle || since < 0.f)
    {
        if (after >= settle)
        {
            h.streamStart = h.streamLast = -1.0;
        }
        return;
    }
    float level = za::min(since / 0.05f, 1.f);
    if (after > 0.f)
    {
        const float x = after / settle;
        level *= 1.f - x * x * (3.f - 2.f * x);
    }
    const float     t    = static_cast<float>(cl.time);
    constexpr float tau  = 6.2831853f;
    const float     up   = 0.55f * za::sin(tau * 11.3f * t) + 0.3f * za::sin(tau * 17.9f * t + 1.3f) +
                           0.15f * za::sin(tau * 27.1f * t + 2.1f);
    const float     side = 0.6f * za::sin(tau * 8.7f * t + 0.4f) + 0.4f * za::sin(tau * 14.3f * t + 2.6f);
    const float     k    = shake * level * (streamLean + streamTremble * up);
    kick += k;
    sideways += shake * level * streamSideways * streamLean * side;
}

// An enforcer's rifle or a grunt's gun fired: a puff of gun smoke out of its muzzle (as your guns' make, QC particle2
// GUNSMOKE; vr_muzzle_smoke_enemies; the grunts' since NOTES.md vrfiringrange_2026-10-02_15-52-01). Each of a burst's
// rounds is a shot (weapons.qc), and a puff.
void monsterSmoke(int ent)
{
    if (!vr_muzzle_smoke_enemies.value || ent <= 0 || ent >= cl.num_entities)
    {
        return;
    }
    const entity_t& e = cl_entities[ent];
    if (!e.model || (!modelmeta::is(e.model, modelmeta::Id::Enforcer) && !modelmeta::is(e.model, modelmeta::Id::Soldier)))
    {
        return;
    }
    glm::vec3 muzzle, dir;
    float     gunLength = 0.f;
    if (!monsterMuzzle(e, muzzle, dir, gunLength))
    {
        return;
    }
    if (worldtrace::isLiquid(worldtrace::clientLiquidContents(muzzle)))
    {
        (void)particles::muzzleBubbles(muzzle, dir, 6, 80.f, 0.45f);
        return;
    }
    if (!particles::spawn(muzzle, glm::vec3{0.f}, particles::Preset::GunSmoke, 1))
    {
        vec3_t org{muzzle.x, muzzle.y, muzzle.z}, still{0.f, 0.f, 0.f};
        R_RunParticleEffect(org, still, 4, 1); // (vr_particles 0: Quake's, as the QC's GUNSMOKE then)
    }
    if (vr_debug_weaponfx.value)
    {
        Con_Printf("weaponfx monster smoke ent %d at %.1f %.1f %.1f\n", ent, muzzle.x, muzzle.y, muzzle.z);
    }
}

// The weapon slot of a weapon held by a monster (an armed grunt's: a weapon model, not the empty hand's), else -1.
[[nodiscard]] int heldPropSlot(const entity_t& e)
{
    if (!e.model || e.model->type != mod_alias)
    {
        return -1;
    }
    const int slot = weapons::slotForModel(e.model);
    return slot == weapons::fistSlot() ? -1 : slot;
}

// A monster's gun fired: its gunfire particles (vr_gunfx.cpp) at its muzzle, a held weapon's (`propSlot`) or its own gun's
// (`rocket`: a rocket tube, AD's rocket soldier's: weaponfired QVR_FIRED_ROCKET).
void monsterGunfx(int ent, int propSlot, bool rocket)
{
    if (ent <= 0 || ent >= cl.num_entities)
    {
        return;
    }
    const entity_t& e = cl_entities[ent];
    gunfx::Muzzle   m;
    if (propSlot >= 0)
    {
        const char*     anchor = weapons::anchor(propSlot, Key::MuzzleAnchor);
        const glm::vec3 off    = weapons::vec(propSlot, Key::MuzzleOffsetX, Key::MuzzleOffsetY, Key::MuzzleOffsetZ);
        m.at                   = view::anchorPosition(e, false, 1.f, anchor, off);
        const glm::vec3 ax     = view::anchorPosition(e, false, 1.f, anchor, off + glm::vec3{1.f, 0.f, 0.f}) - m.at;
        const glm::vec3 az     = view::anchorPosition(e, false, 1.f, anchor, off + glm::vec3{0.f, 0.f, 1.f}) - m.at;
        if (glm::length(ax) < 1e-5f || glm::length(az) < 1e-5f)
        {
            return;
        }
        m.fwd = glm::normalize(ax);
        m.up  = glm::normalize(az);
        m.gun = &e; // (its model's points: a rocket launcher's exhaust, the nail pistol's vents)
        gunfx::enemyFired(ent, e.model, -1, m);
        return;
    }
    float gunLength = 0.f;
    if (!e.model || !monsterMuzzle(e, m.at, m.fwd, gunLength))
    {
        return;
    }
    m.gunLength   = gunLength;
    const int wid = rocket ? WID_ROCKET_LAUNCHER
                    : modelmeta::is(e.model, modelmeta::Id::Enforcer)
                        ? WID_ENFRIFLE
                        : WID_GRUNTGUN;
    gunfx::enemyFired(ent, nullptr, wid, m);
}

// heldPropSlot of entity `ent` (-1: not one of this client's).
[[nodiscard]] int monsterPropSlot(int ent)
{
    return ent > 0 && ent < cl.num_entities ? heldPropSlot(cl_entities[ent]) : -1;
}

// Its muzzle flash alone (`propSlot`: the weapon it holds, monsterPropSlot).
void monsterFlash(int ent, int propSlot)
{
    if (!vr_muzzle_flash.value || !vr_muzzle_flash_enemies.value || ent <= 0 || ent >= cl.num_entities ||
        (propSlot < 0 && !monsterGun(cl_entities[ent])))
    {
        return;
    }
    // Its own flash again, else the oldest.
    EnemyFlash* slot = &enemyFlashes[0];
    for (EnemyFlash& f : enemyFlashes)
    {
        if (f.at >= 0.0 && f.ent == ent)
        {
            slot = &f;
            break;
        }
        if (f.at < slot->at)
        {
            slot = &f;
        }
    }
    *slot         = EnemyFlash{}; // (it may have been another player's: his hand and seat)
    slot->ent     = ent;
    slot->at      = cl.time;
    slot->frame   = host_framecount;
    slot->roll    = vrand::lcg01(seed) * 360.f;
    slot->slot    = propSlot;
    slot->variant = propSlot >= 0 ? adguns::variantOf(cl_entities[ent].model->name) : -1;
    if (vr_debug_weaponfx.value)
    {
        Con_Printf("weaponfx monster fired t %.3f ent %d (%s) slot %d\n", cl.time, ent, cl_entities[ent].model->name, propSlot);
    }
    if (vr_debug_weaponfx.value == 3.f)
    {
        // Tests (Misc/quakevr/weaponfx/shots_test.sh): the eyes' view of this flash (the next frame's), once.
        Cvar_SetQuick(&vr_eyeshot, "1");
        Cvar_SetQuick(&vr_debug_weaponfx, "1");
    }
}

void monsterFired(int ent, bool rocket)
{
    const int propSlot = monsterPropSlot(ent);
    if (propSlot < 0)
    {
        monsterSmoke(ent); // (a held weapon's: the QC's, at its muzzle)
    }
    monsterGunfx(ent, propSlot, rocket);
    monsterFlash(ent, propSlot);
}

// splitscreen: another seat's client read the same shot this frame: its flash alone, if the monster was not among the
// first one's entities and so got none.
void monsterFiredAgain(int ent)
{
    for (const EnemyFlash& f : enemyFlashes)
    {
        if (f.at >= 0.0 && f.ent == ent && f.frame == host_framecount)
        {
            return;
        }
    }
    monsterFlash(ent, monsterPropSlot(ent));
}

enum class ShotResult
{
    Consumed,
    WaitingForGun,
    Expired
};

[[nodiscard]] constexpr ShotResult tryShot(double now, double at, auto fire)
{
    if (at > now || now - at > 0.1)
        return ShotResult::Expired;
    return fire() ? ShotResult::Consumed : ShotResult::WaitingForGun;
}

static_assert([]
{
    int        attempts = 0;
    const auto fire     = [&] { return ++attempts == 2; };
    return tryShot(0., 0., fire) == ShotResult::WaitingForGun && tryShot(0.1, 0., fire) == ShotResult::Consumed &&
           tryShot(0.101, 0., fire) == ShotResult::Expired && tryShot(0., 1., fire) == ShotResult::Expired &&
           attempts == 2;
}());

// Another player's shot from his `hand` (QVR_SVC_FIRED, syncfix2): at his copy's weapon (mpavatar::drawnWeapon) its
// flash as yours (its size, time, an AD gun's colour) and its sparks and smoke. False until the gun is drawn.
[[nodiscard]] bool otherPlayerFired(const SeatCtx& ctx, int ent, int hand, bool repeat, gunfx::Puffs smoke)
{
    const view::ViewEntity* w    = mpavatar::drawnWeapon(ent, hand);
    const int               slot = w ? weapons::slotForModel(w->ent.model) : -1;
    if (slot < 0 || slot == weapons::fistSlot())
    {
        return false;
    }
    gunfx::otherFired(ent, *w, slot, hand, repeat, smoke);
    if (slot == weapons::slotForName("progs/v_shot.mdl"))
    {
        autopump::otherFired(ent, hand); // (his shotgun's auto pump's clacks, as yours: syncfix5)
    }
    const int              variant = adguns::variantOf(w->ent.model->name);
    const adguns::FireFeel feel    = variant >= 0 ? adguns::fireFeel(variant) : adguns::FireFeel{};
    if (!vr_muzzle_flash.value || weapons::value(slot, Key::Flash) == 0.f || feel.flash <= 0.f)
    {
        return true;
    }
    EnemyFlash* f = &enemyFlashes[0]; // (the oldest, as a monster's)
    for (EnemyFlash& o : enemyFlashes)
    {
        f = o.at < f->at ? &o : f;
    }
    *f         = EnemyFlash{};
    f->ent     = ent;
    f->hand    = hand;
    f->seat    = ctx.index();
    f->at      = ctx.client().time;
    f->roll    = vrand::lcg01(seed) * 360.f;
    f->slot    = slot;
    f->variant = variant;
    return true;
}

void retryShots(const SeatCtx& ctx)
{
    WeaponFxSeat& fx  = fxSeat(ctx.mutableSeat());
    const double  now = ctx.client().time;
    // One snapshot plus interpolation is typical. Never attach an old shot
    // to a gun drawn much later, after rejoining sight or changing maps.
    int keep = 0;
    for (int i = 0; i < fx.numPending; i++)
    {
        const PendingShot& p = fx.pending[i];
        if (tryShot(now, p.at, [&] { return otherPlayerFired(ctx, p.ent, p.hand, p.repeat, p.smoke); }) ==
            ShotResult::WaitingForGun)
        {
            fx.pending[keep++] = p;
        }
    }
    fx.numPending = keep;
}

// The tracers' speed (units a second) for the weapon in `slot` (-1: a monster's, the settings' own).
[[nodiscard]] float tracerSpeed(int slot)
{
    const float mult = slot >= 0 ? za::max(weapons::value(slot, Key::TracerSpeed), 0.f) : 1.f;
    return za::max(vr_tracer_speed.value * mult, 1.f) * units::metresToUnits();
}

void addTracer(const glm::vec3& from, const glm::vec3& to, int slot)
{
    const glm::vec3 line     = to - from;
    const float     distance = glm::length(line);
    if (distance < 8.f) // (a pellet that hit what the muzzle was inside)
    {
        return;
    }
    const auto mult = [&](Key key) { return slot >= 0 ? za::max(weapons::value(slot, key), 0.f) : 1.f; };
    Tracer&    t    = tracers[nextTracer];
    nextTracer      = (nextTracer + 1) % maxTracers;
    t.from          = from;
    t.dir           = line / distance;
    t.distance      = distance;
    const float m2u = units::metresToUnits();
    t.speed         = tracerSpeed(slot);
    t.length        = za::max(vr_tracer_length.value * mult(Key::TracerLength), 0.01f) * m2u;
    t.width         = za::max(vr_tracer_width.value * mult(Key::TracerWidth), 0.05f) * 0.01f * m2u;
    const bool own  = slot >= 0 && weapons::value(slot, Key::TracerOwnColour) != 0.f;
    t.colour        = (own ? weapons::vec(slot, Key::TracerRed, Key::TracerGreen, Key::TracerBlue)
                           : glm::vec3{vr_tracer_r.value, vr_tracer_g.value, vr_tracer_b.value}) *
                      za::max(vr_tracer_brightness.value, 0.f);
    t.start         = cl.time;
    liveTracers++;
}

// The weapon in `hand`'s tracer settings: whether it draws them (its Tracers: 0 as vr_tracers, 1 off, 2 on).
[[nodiscard]] bool tracersOn(int slot)
{
    const int mode = slot >= 0 ? static_cast<int>(weapons::value(slot, Key::Tracers)) : 0;
    return mode == 2 || (mode == 0 && vr_tracers.value != 0.f);
}

// vr_weaponfx_test [hand] [tracers]: the held weapon's effects as if it fired (no shot), and `tracers` tracers (its
// settings' chance aside) from its drawn muzzle straight ahead, 1000 units.
void weaponfxTest_f()
{
    const int hand  = Cmd_Argc() > 1 ? (atoi(Cmd_Argv(1)) == 0 ? HAND_OFF : HAND_MAIN) : HAND_MAIN;
    const int count = Cmd_Argc() > 2 ? za::clamp(atoi(Cmd_Argv(2)), 0, 32) : 1;
    localFired(hand);
    view::WeaponMount m;
    if (count > 0 && view::weaponMount(hand, m))
    {
        const int       slot = weapons::heldSlot(hand);
        const glm::vec3 fwd  = hands::forward(hands::current().rot[hand]);
        for (int i = 0; i < count; i++)
        {
            const glm::vec3 spread{vrand::lcg01(seed) - 0.5f, vrand::lcg01(seed) - 0.5f, vrand::lcg01(seed) - 0.5f};
            const glm::vec3 to = m.muzzle + glm::normalize(fwd + spread * (count > 1 ? 0.06f : 0.f)) * 1000.f;
            addTracer(m.muzzle, to, slot);
            bttrails::hitscan(m.muzzle, to, tracerSpeed(slot), false);
        }
    }
    Con_Printf("vr_weaponfx_test: hand %d slot %d, %d tracers\n", hand, weapons::heldSlot(hand), count);
}

struct LastPelletBurst
{
    int    ent{-1};
    int    hand{-1};
    double time{-1.0};
    int    count{0};
};
LastPelletBurst lastPelletBurst; // seat-shared: tracers are shared across seats (parseTracer skips CL_SeatFxRepeat)

[[nodiscard]] bool isMultiPelletShot(int ent, int hand, bool own)
{
    if (own)
    {
        const int wid = gunfx::weaponIdOf(weapons::heldModel(hand));
        if (wid == WID_SHOTGUN || wid == WID_SUPER_SHOTGUN || wid == WID_ADDEFENDER)
        {
            return true;
        }
    }
    if (lastPelletBurst.ent == ent && lastPelletBurst.hand == hand && za::fabs(cl.time - lastPelletBurst.time) < 0.002)
    {
        lastPelletBurst.count++;
    }
    else
    {
        lastPelletBurst.ent   = ent;
        lastPelletBurst.hand  = hand;
        lastPelletBurst.time  = cl.time;
        lastPelletBurst.count = 1;
    }
    return lastPelletBurst.count >= 2;
}

} // namespace

void parseFired(const SeatCtx& ctx)
{
    const int ent = MSG_ReadShort();
    const int tag = MSG_ReadByte();
    if (msg_badread)
    {
        return;
    }
    const auto puffs = protocol::firedSmoke(tag);
    const int  hand  = puffs.count ? tag & 1 : tag;
    if (hand <= 3)
    {
        gunfx::Puffs smoke;
        if (puffs.count)
        {
            smoke.count     = puffs.count;
            smoke.nailFrame = puffs.nailFrame;
            smoke.seed      = hashU32(particles::eventStamp(ctx) ^ hashU32(static_cast<za::U32>(ent * 2 + hand)));
        }
        if (ent == ctx.client().viewentity)
        {
            armrun::fired(hand & 1); // (a real shot or flame, not the trigger: vr_armrun_firestop)
            if (hand <= 1)
            {
                localFired(hand, smoke);
            }
            else
            {
                streamed(hand - 2);
            }
        }
        else if (hand <= 1 && ent > 0 && ent <= MAX_SCOREBOARD)
        {
            const bool   repeat = CL_SeatFxRepeat() != 0;
            const double now    = ctx.client().time;
            if (tryShot(now, now, [&] { return otherPlayerFired(ctx, ent, hand, repeat, smoke); }) ==
                ShotResult::WaitingForGun)
            {
                WeaponFxSeat& fx = fxSeat(ctx.mutableSeat());
                if (fx.numPending < 2 * MAX_SCOREBOARD)
                {
                    fx.pending[fx.numPending++] = {ctx.client().time, ent, hand, repeat, smoke};
                }
            }
        }
        return;
    }
    if (CL_SeatFxRepeat() == 0) // (splitscreen: a monster's flash fed once, by the first drawn seat's client to read it)
    {
        monsterFired(ent, hand == 4); // (4: its own rocket tube, QC QVR_FIRED_ROCKET)
    }
    else
    {
        monsterFiredAgain(ent);
    }
}

void applyTracer(int ent, int hand, bool own, int slot, const glm::vec3& path, const glm::vec3& from, const glm::vec3& to)
{
    if (own)
    {
        flatxhair::noteTracer(hand, to); // (vr_flat_xhair_probe: where his pellets land against the crosshair)
    }
    if (CL_SeatFxRepeat() != 0)
    {
        return; // (splitscreen: another drawn seat's client drew this tracer this frame: the tracers are shared)
    }
    grass::shotImpact(to);
    // (cutburn: the cobwebs the pellet's line goes through torn; the moss it passes flicked; a few grass blades nicked)
    (void)ambwebs::shotLine(path, to);
    (void)ambmoss::shotLine(path, to);
    (void)grass::cut::shotLine(path, to);
    // Underwater cavitation bubble trail along any submerged portion of the shot (player & enemy, tracer or not).
    (void)particles::hitscanBubbleTrail(from, to, isMultiPelletShot(ent, hand, own));
    bool tracer = tracersOn(slot) && !(hand > 1 && !vr_tracers_enemies.value);
    if (tracer)
    {
        const float chance = vr_tracer_chance.value *
                             (slot >= 0 ? za::max(weapons::value(slot, Key::TracerChance), 0.f) : 1.f);
        tracer             = vrand::lcg01(seed) < chance;
    }
    const bool trail = bttrails::wanted(hand > 1); // bullet time's distortion trail, tracer or not (vr_bttrails.cpp)
    if (!tracer && !trail)
    {
        return;
    }
    if (trail)
    {
        bttrails::hitscan(from, to, tracerSpeed(slot), hand > 1);
    }
    if (!tracer)
    {
        return;
    }
    addTracer(from, to, slot);
    if (vr_debug_weaponfx.value)
    {
        Con_Printf("weaponfx tracer t %.3f ent %d hand %d slot %d from %.1f %.1f %.1f to %.1f %.1f %.1f\n",
                   cl.time,
                   ent,
                   hand,
                   slot,
                   from.x,
                   from.y,
                   from.z,
                   to.x,
                   to.y,
                   to.z);
    }
}

void parseTracer(bool batch)
{
    const int ent  = MSG_ReadShort();
    const int hand = MSG_ReadByte();
    glm::vec3 from;
    for (int i = 0; i < 3; i++)
        from[i] = MSG_ReadCoord(cl.protocolflags);
    const int count = batch ? MSG_ReadByte() : 1;
    if (batch && vr_debug_weaponfx.value)
        Con_Printf("weaponfx batch ent %d hand %d count %d\n", ent, hand, count);
    const bool own  = hand <= 1 && ent == cl.viewentity;
    const int  slot = own ? weapons::heldSlot(hand) : -1;
    // A grunt's from its gun's muzzle (the game's from its middle), resolved once per batch.
    const glm::vec3 path = from; // vegetation follows the gameplay trace, effects start at the drawn muzzle
    glm::vec3       muzzle, dir;
    float           gunLength;
    if (hand > 1 && ent > 0 && ent < cl.num_entities && monsterMuzzle(cl_entities[ent], muzzle, dir, gunLength))
    {
        from = muzzle;
    }
    for (int k = 0; k < count && !msg_badread; k++)
    {
        glm::vec3 to;
        for (int i = 0; i < 3; i++)
            to[i] = MSG_ReadCoord(cl.protocolflags);
        if (!msg_badread)
        {
            if (k == 0 && !CL_SeatFxRepeat()) // one small muzzle puff for the entire spread
                grass::addImpulse(path, 24.f, 0.2f);
            applyTracer(ent, hand, own, slot, path, from, to);
        }
    }
}

namespace
{
// The Euler change that turns a hand at `handAngles` (its axes `fwd`, `right`, `up`) by `kick` (pitch, yaw) about its
// own axes, not the world's: pitch about the gun's right axis, yaw about its up (its pivot the hand's, as before).
// Added to the hand's angles (vr_view.cpp's shakes) the muzzle rises along the gun's own up, so a rolled hand's rises
// sideways in the world. An unrolled hand's rise is the same as adding the pitch (round 23: it was always added).
[[nodiscard]] glm::vec3 gunLocalTurn(const glm::vec3& handAngles,
                                     const glm::vec3& fwd,
                                     const glm::vec3& right,
                                     const glm::vec3& up,
                                     const glm::vec3& kick)
{
    if (handAngles == glm::vec3{0.f})
    {
        return kick; // (the hand's axes are the world's: the same, exactly)
    }
    glm::vec3 kf, kr, ku;
    hands::angleVectors(kick, kf, kr, ku);
    // The kick's axes (Quake's: x forward, y left, z up) in the hand's.
    const auto      inHand = [&](const glm::vec3& v) { return fwd * v.x - right * v.y + up * v.z; };
    const glm::vec3 turned = hands::anglesFromVectors(inHand(kf), inHand(ku));
    return {geom::wrap180(turned.x - handAngles.x),
            geom::wrap180(turned.y - handAngles.y),
            geom::wrap180(turned.z - handAngles.z)};
}
} // namespace

TwoHandShares twoHandRecoil(int hand, int slot)
{
    return slot < 0 ? TwoHandShares{} : twoHandShare(slot, twohand::support(hand));
}

void recoilOffset(int hand, const glm::vec3& handAngles, glm::vec3& pos, glm::vec3& angles)
{
    pos               = glm::vec3{0.f};
    angles            = glm::vec3{0.f};
    HandFx& h         = fxSeat().handFx[hand];
    float   lanceKick = 0.f, lanceSideways = 0.f;
    lancecharge::shake(hand, lanceKick, lanceSideways); // (the Crystal Lance charging, and as it fires: lance3)
    if (lanceKick > 0.f && weapons::heldSlot(hand) >= 0 && h.slot != weapons::heldSlot(hand))
    {
        forget(hand); // (charging before its first shot: its kicks' weapon now)
        h.slot = weapons::heldSlot(hand);
    }
    if (h.slot < 0)
    {
        return;
    }
    if (!vr_weapon_recoil.value || weapons::heldSlot(hand) != h.slot)
    {
        // Gone from the hand (or recoil turned off): its kicks with it.
        for (Kick& k : h.kicks)
        {
            k = Kick{};
        }
        return;
    }
    // Back and up apart (held in both hands, each its own share); the sideways turn goes with the rise.
    float back = 0.f, rise = 0.f, sideways = 0.f;
    for (const Kick& k : h.kicks)
    {
        if (k.time >= 0.0)
        {
            const float e = envelope(static_cast<float>(cl.time - k.time), k.duration);
            back += e * k.back;
            rise += e * k.rise;
            sideways += e * k.rise * k.sideways;
        }
    }
    float shake = 0.f, shakeSideways = 0.f;
    streamShake(h, shake, shakeSideways); // (a stream weapon firing: vr_weapons.inc StreamShake)
    shake += lanceKick;
    shakeSideways += lanceSideways;
    back += shake;
    rise += shake;
    sideways += shakeSideways;
    // A burst's kicks adding up go no further than two and a half of the weapon's own.
    back = za::min(back, 2.5f);
    if (rise > 2.5f)
    {
        sideways *= 2.5f / rise;
        rise = 2.5f;
    }
    back     = za::max(back, 0.f);
    rise     = za::max(rise, 0.f);
    sideways = rise > 0.f ? sideways : 0.f;
    if (back <= 0.f && rise <= 0.f)
    {
        return;
    }
    glm::vec3 fwd, right, up;
    hands::angleVectors(handAngles, fwd, right, up);
    const RecoilAmount a = recoilAmount(h.slot, back, rise, sideways);
    pos                  = -fwd * (a.backCm * 0.01f * units::metresToUnits());
    angles               = gunLocalTurn(handAngles, fwd, right, up, glm::vec3{a.pitch, a.yaw, 0.f});
    if (vr_debug_weaponfx.value >= 2)
    {
        Con_Printf("weaponfx recoil t %.3f hand %d kick %.3f rise %.3f back %.3f cm pitch %.3f yaw %.3f\n",
                   cl.time,
                   hand,
                   back,
                   rise,
                   a.backCm,
                   angles.x,
                   angles.y);
    }
}

namespace
{
// vr_debug_weaponfx 4: the main hand's weapon `w` as drawn this frame, one line: its frame and drawn poses, its body's
// centre in the world (as drawn, and where its rest pose would be drawn: the kick cancel's residual between them, cm),
// the programmatic recoil now, and the entity's place.
void trackDrawn(const view::ViewEntity& w)
{
    glm::vec3 now, rest;
    float     worst = 0.f;
    if (!w.visible || !w.ent.model || !kickcancel::drawnBody(w.ent, now, rest, worst))
    {
        return;
    }
    const aliashdr_t*        hdr = static_cast<const aliashdr_t*>(Mod_Extradata(w.ent.model));
    const anchor::DrawnPoses d   = anchor::drawnPoses(w.ent, hdr);
    const view::ModelSpace   space{w};
    const glm::vec3          at = space.point(now), atRest = space.point(rest);
    glm::vec3                pos, angles;
    recoilOffset(HAND_MAIN, glm::vec3{0.f}, pos, angles);
    const float cm = 100.f / units::metresToUnits();
    Con_Printf(
        "recoiltrack gt %.5f t %.5f frame %d poses %d %d %.3f body %.3f %.3f %.3f rest %.3f %.3f %.3f resid %.3f cm worst %.3f "
        "u recoil %.3f cm %.3f deg org %.3f %.3f %.3f ang %.3f %.3f %.3f\n",
        vr_gametime,
        cl.time,
        w.ent.frame,
        d.a,
        d.b,
        d.blend,
        at.x,
        at.y,
        at.z,
        atRest.x,
        atRest.y,
        atRest.z,
        glm::distance(at, atRest) * cm,
        worst,
        glm::length(pos) * cm,
        angles.x,
        w.ent.origin[0],
        w.ent.origin[1],
        w.ent.origin[2],
        w.ent.angles[0],
        w.ent.angles[1],
        w.ent.angles[2]);
}
} // namespace

// An AD gun variant's shot leaving `w` (drawn; its slot `slot`): sparks and smoke out of its muzzle as it fires (a
// launcher's a cloud and a shower, the shotgun's burning powder, the plasma guns' sparks in their colour), the rocket's
// back-blast out of its exhaust (flames, sparks, smoke). Nothing with vr_particles 0.
namespace
{
void adGunBurst(const view::ViewEntity& w, int slot, const adguns::FireFeel& feel)
{
    const glm::vec3 muzzle = view::anchorPosition(w,
                                                  weapons::anchor(slot, Key::MuzzleAnchor),
                                                  weapons::vec(slot, Key::MuzzleOffsetX, Key::MuzzleOffsetY, Key::MuzzleOffsetZ));
    const glm::vec3 o  = view::modelPoint(w, glm::vec3{0.f});
    const glm::vec3 ax = view::modelPoint(w, glm::vec3{1.f, 0.f, 0.f}) - o;
    if (glm::length(ax) < 1e-5f)
    {
        return;
    }
    const glm::vec3 fwd    = glm::normalize(ax);
    const auto      jitter = [](float k)
    { return glm::vec3{vrand::lcg01(seed) - 0.5f, vrand::lcg01(seed) - 0.5f, vrand::lcg01(seed) - 0.5f} * (2.f * k); };
    // `n` sparks from `at` along `dir`, `speed` units a second, spread `spread` of it.
    const auto sparks = [&](const glm::vec3& at, const glm::vec3& dir, int n, float speed, float spread, const glm::vec3& c)
    {
        for (int i = 0; i < n; i++)
        {
            const float s = speed * (0.5f + vrand::lcg01(seed));
            particles::hotTrail(at, dir * s + jitter(s * spread), c, 1.f, 0.25f + 0.25f * vrand::lcg01(seed), true);
        }
    };
    const bool muzzleUnder = worldtrace::isLiquid(worldtrace::clientLiquidContents(muzzle));
    switch (feel.burst)
    {
        case adguns::FireFeel::Rocket:
            if (muzzleUnder)
            {
                (void)particles::muzzleBubbles(muzzle, fwd, 10, 110.f, 0.45f);
            }
            else
            {
                (void)particles::spawn(muzzle, fwd * 0.5f, particles::Preset::GunSmoke, 5);
            }
            sparks(muzzle, fwd, 10, 180.f, 0.35f, feel.colour);
            break;
        case adguns::FireFeel::Grenade:
            if (muzzleUnder)
            {
                (void)particles::muzzleBubbles(muzzle, fwd, 8, 100.f, 0.45f);
            }
            else
            {
                (void)particles::spawn(muzzle, fwd * 0.4f, particles::Preset::GunSmoke, 4);
            }
            sparks(muzzle, fwd, 5, 120.f, 0.4f, feel.colour);
            break;
        case adguns::FireFeel::Shotgun:
            sparks(muzzle, fwd, 8, 220.f, 0.3f, feel.colour);
            break;
        case adguns::FireFeel::Electric:
            sparks(muzzle, fwd, 8, 140.f, 0.6f, feel.colour);
            sparks(muzzle, fwd, 3, 90.f, 0.8f, glm::vec3{0.9f, 0.95f, 1.f});
            break;
        default:
            break;
    }
    if (feel.backBlast)
    {
        const glm::vec3 at = view::modelPoint(w, feel.exhaust);
        const glm::vec3 back = glm::normalize(view::modelPoint(w, feel.exhaust + feel.exhaustDir) - at + glm::vec3{1e-6f});
        if (worldtrace::isLiquid(worldtrace::clientLiquidContents(at)))
        {
            (void)particles::muzzleBubbles(at, back, 10, 100.f, 0.5f);
        }
        else
        {
            (void)particles::spawn(at, back * 0.8f, particles::Preset::AdFlame, 2);
            (void)particles::spawn(at, back * 0.6f, particles::Preset::GunSmoke, 6);
        }
        sparks(at, back, 8, 150.f, 0.45f, feel.colour);
        for (int i = 0; i < 4; i++)
        {
            particles::hotTrail(at,
                                back * (60.f + 60.f * vrand::lcg01(seed)) + jitter(15.f),
                                feel.colour,
                                1.f,
                                0.2f + 0.15f * vrand::lcg01(seed),
                                false);
        }
    }
    if (vr_debug_weaponfx.value)
    {
        Con_Printf("weaponfx adgun burst %d at %.1f %.1f %.1f%s\n",
                   static_cast<int>(feel.burst),
                   muzzle.x,
                   muzzle.y,
                   muzzle.z,
                   feel.backBlast ? ", back-blast" : "");
    }
}
} // namespace

void frame(const SeatStep&  own,
           const WorldStep* world,
           const view::ViewEntity (&weapons)[2],
           view::ViewEntity (&flashes)[2],
           view::ViewEntity (&enemies)[maxEnemyFlashes])
{
    const int seat = own.ctx().index();
    // Splitscreen: each seat has its own flashes and its own guns' smoke, sparks and heat (vr_gunfx.cpp); what is
    // shared runs with the world's step.
    const bool runs = world != nullptr;
    QVR_PROFILE("weapon fx");
    retryShots(own.ctx());

    // The held guns' poses with their models' own kick out (a model read again: cut again).
    for (const view::ViewEntity& w : weapons)
    {
        if (w.visible && w.ent.model)
        {
            kickcancel::prepare(w.ent.model);
        }
    }
    if (runs && vr_debug_weaponfx.value == 4.f)
    {
        trackDrawn(weapons[HAND_MAIN]);
    }

    qmodel_t*  model = view::viewModel(flashModelName);
    const auto place =
        [&](view::ViewEntity& ve, const glm::vec3& origin, const glm::vec3& fwd, const glm::vec3& upIn, float roll, float scale)
    {
        // The flash's +x along the gun, turned about it by `roll`.
        const glm::vec3 up0 = glm::normalize(upIn - fwd * glm::dot(upIn, fwd));
        const float     r   = roll * (3.14159265f / 180.f);
        const glm::vec3 up  = up0 * za::cos(r) + glm::cross(fwd, up0) * za::sin(r);
        const glm::vec3 a   = hands::anglesFromVectors(fwd, up);
        entity_t&       e   = ve.ent;
        if (model != ve.lastModel)
        {
            e.lerpflags |= LERP_RESETANIM;
            ve.lastModel = model;
        }
        e.model          = model;
        e.frame          = 0;
        e.skinnum        = 0;
        e.colormap       = vid.colormap;
        e.alpha          = ENTALPHA_DEFAULT;
        e.scale          = ENTSCALE_DEFAULT;
        e.origin[0]      = origin.x;
        e.origin[1]      = origin.y;
        e.origin[2]      = origin.z;
        e.angles[0]      = -a.x;
        e.angles[1]      = a.y;
        e.angles[2]      = a.z;
        ve.scale         = glm::vec3{scale};
        ve.mirrored      = false;
        ve.zeroBlend     = 0.f;
        ve.lightMultiply = false;
        ve.visible       = model != nullptr;
    };

    // The hands' weapons.
    for (int hand = 0; hand < 2; hand++)
    {
        HandFx&           h          = fxSeat().handFx[hand];
        view::ViewEntity& fve        = flashes[hand];
        fve.visible                  = false;
        const view::ViewEntity& w    = weapons[hand];
        const int               slot = w.visible && w.ent.model ? weapons::slotForModel(w.ent.model) : -1;
        const adguns::FireFeel  feel = h.variant >= 0 ? adguns::fireFeel(h.variant) : adguns::FireFeel{};
        gunfx::handFrame(own.ctx(), hand, w, slot); // (its shot's sparks and smoke, its barrel's heat: vr_gunfx.cpp)
        if (h.burst)
        {
            h.burst = false;
            if (slot == h.slot && slot >= 0)
            {
                adGunBurst(w, slot, feel);
            }
        }
        if (h.flashAt < 0.0)
        {
            continue;
        }
        const float age = static_cast<float>(cl.time - h.flashAt);
        // Gone with the weapon (dropped, holstered, thrown, in the other hand now: this hand draws another, or nothing).
        if (!vr_muzzle_flash.value || slot != h.slot || slot < 0 || age < 0.f ||
            age >= za::max(weapons::value(slot, Key::FlashTime) * feel.flashTime, 0.01f))
        {
            if (vr_debug_weaponfx.value)
            {
                Con_Printf("weaponfx flash gone t %.3f hand %d after %.3f s: %s\n",
                           cl.time,
                           hand,
                           age,
                           slot != h.slot ? "the weapon left the hand" : "its time");
            }
            h.flashAt = -1.0;
            continue;
        }
        glm::vec3 muzzle = view::anchorPosition(w,
                                                weapons::anchor(slot, Key::MuzzleAnchor),
                                                weapons::vec(slot, Key::MuzzleOffsetX, Key::MuzzleOffsetY, Key::MuzzleOffsetZ));
        // (a spinning nailgun's: out of the barrel that fires, as its sparks: vr_gunfx.cpp firingBarrels)
        glm::vec3 bore{0.f};
        const int barrel = gunfx::firingBarrelOf(w, bore);
        if (barrel >= 0)
        {
            muzzle = bore;
        }
        if (vr_debug_weaponfx.value && age == 0.f)
        {
            Con_Printf("weaponfx flash hand %d slot %d frame %d barrel %d at %.1f %.1f %.1f\n",
                       hand,
                       slot,
                       w.ent.frame,
                       barrel,
                       muzzle.x,
                       muzzle.y,
                       muzzle.z);
        }
        const glm::vec3 o  = view::modelPoint(w, glm::vec3{0.f});
        const glm::vec3 ax = view::modelPoint(w, glm::vec3{1.f, 0.f, 0.f}) - o;
        const glm::vec3 az = view::modelPoint(w, glm::vec3{0.f, 0.f, 1.f}) - o;
        const float perUnit = glm::length(ax); // the weapon's world units a model unit: its Scale times the models' scale
        const float weaponScale = weapons::value(slot, Key::Scale);
        if (perUnit < 1e-5f || weaponScale <= 0.f)
        {
            continue;
        }
        // (an AD plasma gun's flash in its colour: vr_adgunart.cpp flashFile)
        qmodel_t* own = feel.flashModel ? view::viewModel(feel.flashModel) : nullptr;
        model         = own ? own : view::viewModel(flashModelName);
        place(fve,
              muzzle,
              ax / perUnit,
              az,
              h.flashRoll,
              perUnit / weaponScale * za::max(weapons::value(slot, Key::FlashSize), 0.f) * feel.flash * h.flashJitter);
    }
    gunfx::looseFrame(own.ctx(), world); // (guns that left a hand smoking: their wisps on the prop or in the holster)
    lancecharge::frame(weapons);         // (Dwell's Crystal Lance charging: yours and the other players')
    model = view::viewModel(flashModelName);

    // The grunts'.
    const float enemyTime = 0.06f;
    for (int i = 0; i < maxEnemyFlashes; i++)
    {
        EnemyFlash&       f   = enemyFlashes[i];
        view::ViewEntity& fve = enemies[i];
        fve.visible           = false;
        if (f.at < 0.0 || (f.seat >= 0 && f.seat != seat))
        {
            continue;
        }
        const float age = static_cast<float>(cl.time - f.at);
        // (A monster not in this seat's view can be in another's: its flash is then not over, only not drawn here.)
        const bool elsewhere = f.seat < 0 && SCR_ViewsDrawn() > 1;
        glm::vec3  muzzle, dir;
        float      gunLength;
        if (f.hand >= 0)
        {
            // Another player's (syncfix2): at his copy's weapon as your hand's flash is placed.
            const view::ViewEntity* w    = mpavatar::drawnWeapon(f.ent, f.hand);
            const adguns::FireFeel  feel = f.variant >= 0 ? adguns::fireFeel(f.variant) : adguns::FireFeel{};
            if (!w || !vr_muzzle_flash.value || weapons::slotForModel(w->ent.model) != f.slot || age < 0.f ||
                age >= za::max(weapons::value(f.slot, Key::FlashTime) * feel.flashTime, 0.01f))
            {
                f.at = -1.0;
                continue;
            }
            muzzle = view::anchorPosition(*w,
                                          weapons::anchor(f.slot, Key::MuzzleAnchor),
                                          weapons::vec(f.slot, Key::MuzzleOffsetX, Key::MuzzleOffsetY, Key::MuzzleOffsetZ));
            const glm::vec3 o           = view::modelPoint(*w, glm::vec3{0.f});
            const glm::vec3 ax          = view::modelPoint(*w, glm::vec3{1.f, 0.f, 0.f}) - o;
            const glm::vec3 az          = view::modelPoint(*w, glm::vec3{0.f, 0.f, 1.f}) - o;
            const float     perUnit     = glm::length(ax);
            const float     weaponScale = weapons::value(f.slot, Key::Scale);
            if (perUnit < 1e-5f || weaponScale <= 0.f)
            {
                continue;
            }
            qmodel_t* own = feel.flashModel ? view::viewModel(feel.flashModel) : nullptr;
            model         = own ? own : view::viewModel(flashModelName);
            place(fve,
                  muzzle,
                  ax / perUnit,
                  az,
                  f.roll,
                  perUnit / weaponScale * za::max(weapons::value(f.slot, Key::FlashSize), 0.f) * feel.flash);
            model = view::viewModel(flashModelName);
            continue;
        }
        if (f.slot >= 0)
        {
            // A held weapon's: its own flash (size, time, an AD gun's colour and feel) at its Muzzle anchor, as yours.
            const entity_t*        e    = f.ent > 0 && f.ent < cl.num_entities ? &cl_entities[f.ent] : nullptr;
            const adguns::FireFeel feel = f.variant >= 0 ? adguns::fireFeel(f.variant) : adguns::FireFeel{};
            if (!e || !vr_muzzle_flash.value || !vr_muzzle_flash_enemies.value || heldPropSlot(*e) != f.slot ||
                age < 0.f || age >= za::max(weapons::value(f.slot, Key::FlashTime) * feel.flashTime, 0.01f))
            {
                f.at = elsewhere && age < 1.f ? f.at : -1.0;
                continue;
            }
            const char*     anchor = weapons::anchor(f.slot, Key::MuzzleAnchor);
            const glm::vec3 off    = weapons::vec(f.slot, Key::MuzzleOffsetX, Key::MuzzleOffsetY, Key::MuzzleOffsetZ);
            muzzle                 = view::anchorPosition(*e, false, 1.f, anchor, off);
            const glm::vec3 ax = view::anchorPosition(*e, false, 1.f, anchor, off + glm::vec3{1.f, 0.f, 0.f}) - muzzle;
            const glm::vec3 az = view::anchorPosition(*e, false, 1.f, anchor, off + glm::vec3{0.f, 0.f, 1.f}) - muzzle;
            const float     perUnit     = glm::length(ax);
            const float     weaponScale = weapons::value(f.slot, Key::Scale);
            if (perUnit < 1e-5f || weaponScale <= 0.f)
            {
                continue;
            }
            qmodel_t* own = feel.flashModel ? view::viewModel(feel.flashModel) : nullptr;
            model         = own ? own : view::viewModel(flashModelName);
            place(fve,
                  muzzle,
                  ax / perUnit,
                  az,
                  f.roll,
                  perUnit / weaponScale * za::max(weapons::value(f.slot, Key::FlashSize), 0.f) * feel.flash);
            model = view::viewModel(flashModelName);
            if (vr_debug_weaponfx.value && !f.told)
            {
                f.told = true;
                Con_Printf("weaponfx prop flash ent %d slot %d at %.1f %.1f %.1f\n",
                           f.ent,
                           f.slot,
                           muzzle.x,
                           muzzle.y,
                           muzzle.z);
            }
            continue;
        }
        if (!vr_muzzle_flash.value || !vr_muzzle_flash_enemies.value || age < 0.f || age >= enemyTime || f.ent <= 0 ||
            f.ent >= cl.num_entities || !monsterMuzzle(cl_entities[f.ent], muzzle, dir, gunLength))
        {
            f.at = elsewhere && age < 1.f ? f.at : -1.0;
            continue;
        }
        place(fve,
              muzzle,
              dir,
              glm::vec3{0.f, 0.f, 1.f},
              f.roll,
              flashOfGun * gunLength / flashModelLength * za::max(vr_muzzle_flash_enemy_size.value, 0.f));
    }

    if (!runs)
    {
        return;
    }

    // The tracers that ended.
    liveTracers = 0;
    for (Tracer& t : tracers)
    {
        if (t.start < 0.0)
        {
            continue;
        }
        const float flown = static_cast<float>(cl.time - t.start) * t.speed;
        if (flown - t.length >= t.distance || cl.time < t.start)
        {
            t.start = -1.0;
            continue;
        }
        liveTracers++;
    }
}

void drawTranslucent()
{
    if (liveTracers == 0)
    {
        return;
    }
    QVR_PROFILE("tracers");
    glm::vec3 eye, right, up;
    gfx::sceneCamera(eye, right, up);
    za::Vector<gfx::Vertex>& out = weaponfxScratch.ribbons;
    out.clear();
    for (const Tracer& t : tracers)
    {
        if (t.start < 0.0)
        {
            continue;
        }
        const float flown = static_cast<float>(cl.time - t.start) * t.speed;
        const float head  = za::min(flown, t.distance);
        const float tail  = za::clamp(flown - t.length, 0.f, t.distance);
        if (head - tail < 0.5f)
        {
            continue;
        }
        const glm::vec3 a = t.from + t.dir * tail;
        const glm::vec3 b = t.from + t.dir * head;
        // A ribbon along it, turned to face the eye; faint at its tail, full at its head (added onto the scene).
        glm::vec3 side = glm::cross(b - a, eye - (a + b) * 0.5f);
        if (glm::length(side) < 1e-4f)
        {
            continue;
        }
        side = glm::normalize(side) * (t.width * 0.5f);
        // The streak's tail end fades in from where the full length would start.
        const float     tailShare = t.length > 0.f ? za::clamp(1.f - (head - tail) / t.length, 0.f, 1.f) : 0.f;
        const glm::vec4 cb{t.colour, 0.f};
        const glm::vec4 ca{t.colour * (0.1f + 0.5f * tailShare), 0.f};
        const glm::vec3 p[4]{a - side, b - side, b + side, a + side};
        const glm::vec4 c[4]{ca, cb, cb, ca};
        const glm::vec2 uv[4]{{0.f, -1.f}, {0.f, -1.f}, {0.f, 1.f}, {0.f, 1.f}};
        for (const int i : {0, 1, 2, 0, 2, 3})
        {
            out.pushBack({p[i], uv[i], c[i]});
        }
    }
    if (out.empty())
    {
        return;
    }
    gfx::State state;
    state.shade        = gfx::Shade::SoftEdge;
    state.blend        = gfx::Blend::Premultiplied;
    state.depthTest    = true;
    state.depthWrite   = false;
    state.flatModelFov = true; // (its start on the drawn muzzle, its far end where it hits)
    gfx::draw(out, gfx::sceneViewProjection(), state);
}

void prepare()
{
    weaponfxScratch.ribbons.reserve(6 * maxTracers); // Two triangles per live streak.
    (void)view::viewModel(flashModelName);
}

void clear()
{
    for (int i = 0; i < seat::maxSeats; i++) // (every seat's: split19)
    {
        seat::resetPart<WeaponFxSeat>(seat::at(i), seat::Part::WeaponFx);
    }
    for (EnemyFlash& f : enemyFlashes)
    {
        f = EnemyFlash{};
    }
    for (Tracer& t : tracers)
    {
        t.start = -1.0;
    }
    nextTracer  = 0;
    liveTracers = 0;
    gunfx::clear();
}

namespace
{
// Forgotten when the client's state is cleared (vr_mem.hpp's resets): the weapons' effects and tracers.
mem::Reset weaponfxClientStateReset{"weaponfx", mem::ResetEvent::ClientWorld, mem::ResetPhase::State, &clear};
// Reset just the signing-on view. The shared effect pools survive a pad joining.
static mem::Reset weaponfxViewReset{"weaponfx view",
                                    mem::ResetEvent::ClientState,
                                    mem::ResetPhase::State,
                                    [](const SeatCtx& ctx)
{ fxSeat(ctx.mutableSeat()) = WeaponFxSeat{}; }}; // seat-shared: registration

} // namespace

namespace
{

// The drawn kick before vr_wofs_version 74 (the code of then): a slot's old values (weapons::OldRecoil) and the global
// cm and degrees, `t` s after the shot: cm back, degrees up.
void oldCurve(float t, const weapons::OldRecoil& o, const weapons::OldRecoilGlobals& g, float& cm, float& deg)
{
    cm = deg = 0.f;
    if (o.on == 0.f || t < 0.f)
    {
        return;
    }
    const float duration = za::max(o.time, 0.02f);
    const float recovery = za::max(o.recovery, 0.05f);
    const float rise     = za::min(0.035f, 0.3f * duration);
    float       e        = 0.f;
    if (t < rise)
    {
        const float x = 1.f - t / rise;
        e             = 1.f - x * x;
    }
    else
    {
        const float x = (t - rise) / ((duration - rise) * recovery);
        e             = x >= 1.f ? 0.f : 1.f - x * x * (3.f - 2.f * x);
    }
    e *= za::max(o.strength, 0.f);
    cm  = g.kickCm * za::max(o.kick, 0.f) * e;
    deg = g.riseDeg * za::max(o.rise, 0.f) * e;
}

// Whether the old curve and the new one (`cm0`, `deg0` and Return Time `back`, drawn as recoilOffset draws a shot's
// kick) are the same, sampled every ms over a second (within float rounding: 1e-4 of the peak).
[[nodiscard]] bool sameCurve(const weapons::OldRecoil& o, const weapons::OldRecoilGlobals& g, float cm0, float deg0, float back)
{
    const float duration = weapons::recoilKickSeconds(za::max(back, 0.014f));
    const float tolCm = 1e-4f * za::max(1.f, cm0), tolDeg = 1e-4f * za::max(1.f, deg0);
    for (int i = 0; i <= 1000; i++)
    {
        const float t  = static_cast<float>(i) * 0.001f;
        float       cm = 0.f, deg = 0.f;
        oldCurve(t, o, g, cm, deg);
        const float e = envelope(t, duration);
        if (ZA_MATH_FABSF(cm0 * e - cm) > tolCm || ZA_MATH_FABSF(deg0 * e - deg) > tolDeg)
        {
            return false;
        }
    }
    return true;
}

// vr_recoil_test's part on the conversion to cm, degrees and seconds (vr_wofs_version 74, weapons::convertRecoil):
// every slot's old shipped values converted are its shipped defaults now, and draw the same kick as before (the old
// code's curve, oldCurve); its kick lasts as long as before (the haptic punch's tail, vr_gunsfx.cpp tailOf). Where this
// start converted a config from before 74 (the author's, copied in), every slot's kick drawn now (recoilAmount,
// kickSeconds: the cvars) is the one its old values drew; the slots off the defaults are printed.
template <typename Check>
void conversionTest(const Check& check)
{
    const weapons::OldRecoilGlobals shipped{};
    int                             asShipped = 0, same = 0, asLong = 0;
    for (int s = 0; s < weapons::numSlots; s++)
    {
        const weapons::OldRecoil o = weapons::oldRecoilDefault(s);
        const weapons::NewRecoil n = weapons::convertRecoil(o, shipped);
        const auto def = [&](Key key) { return static_cast<float>(Q_atof(weapons::cvar(s, key)->default_string)); };
        const auto near = [](float a, float b) { return ZA_MATH_FABSF(a - b) <= 1e-5f * za::max(1.f, ZA_MATH_FABSF(b)); };
        asShipped += near(n.kickCm, def(Key::RecoilKick)) && near(n.riseDeg, def(Key::RecoilRise)) &&
                             near(n.returnTime, def(Key::RecoilReturn))
                         ? 1
                         : 0;
        same += sameCurve(o, shipped, n.kickCm, n.riseDeg, n.returnTime) ? 1 : 0;
        asLong += ZA_MATH_FABSF(weapons::recoilKickSeconds(n.returnTime) - za::max(o.time, 0.02f) * o.recovery) < 1e-5f;
    }
    const float slots = static_cast<float>(weapons::numSlots);
    // (27 slots took his recoil of 2026-10-30 as their defaults: archive/ROUND23.md, "His tweaks of 2026-10-30 as
    // defaults"; 4 more slots' shipped recoil in weapons.txt has moved off their old defaults since: 31 in all, as of
    // 2026-11-25; slots 58 and 59, the AD rocket and grenade launchers' own models (rocketmodel, grenademodel,
    // vr_wofs_version 84), never had old values and ship their own recoil: 33, as of 2026-12-06)
    constexpr int slotsOffOldDefaults = 33;
    check(asShipped == weapons::numSlots - slotsOffOldDefaults,
          "every slot's old defaults converted are its shipped ones, but his 31 and the 2 new launchers (slots)",
          static_cast<float>(asShipped),
          slots - static_cast<float>(slotsOffOldDefaults));
    check(same == weapons::numSlots, "and draw the old kick, every ms of a second (slots)", static_cast<float>(same), slots);
    check(asLong == weapons::numSlots,
          "its kick as long as the old Return Time (the haptic tail; slots)",
          static_cast<float>(asLong),
          slots);

    weapons::OldRecoil        o;
    weapons::OldRecoilGlobals g;
    if (!weapons::recoilMigrated(0, o, g))
    {
        Con_Printf(
            "vr_recoil_test: this start's config was converted before (vr_wofs_version 74): no old values to compare\n");
        return;
    }
    const float amount = vr_recoil_amount.value;
    Cvar_SetValueQuick(&vr_recoil_amount, 1.f);
    int drawnSame = 0, printed = 0;
    for (int s = 0; s < weapons::numSlots; s++)
    {
        if (!weapons::recoilMigrated(s, o, g))
        {
            continue;
        }
        const RecoilAmount a       = recoilAmount(s, 1.f, 1.f, 0.f);
        const float        back    = weapons::value(s, Key::RecoilReturn);
        const auto         changed = [&](Key key)
        { return ZA_STRCMP(weapons::cvar(s, key)->string, weapons::cvar(s, key)->default_string); };
        // (a slot at the shipped recoil of then takes today's defaults: takeRecoilUnits74)
        const weapons::NewRecoil n = weapons::convertRecoil(o, g);
        const weapons::NewRecoil then = weapons::convertRecoil(weapons::oldRecoilDefault(s), weapons::OldRecoilGlobals{});
        const auto near = [](float x, float y) { return ZA_MATH_FABSF(x - y) <= 1e-5f * za::max(1.f, ZA_MATH_FABSF(y)); };
        const bool leftAlone = near(n.kickCm, then.kickCm) && near(n.riseDeg, then.riseDeg) &&
                               near(n.returnTime, then.returnTime);
        const bool ok = leftAlone
                            ? !changed(Key::RecoilKick) && !changed(Key::RecoilRise) && !changed(Key::RecoilReturn)
                            : sameCurve(o, g, a.backCm, -a.pitch, back) &&
                                  ZA_MATH_FABSF(kickSeconds(s) - weapons::recoilKickSeconds(za::max(back, 0.014f))) == 0.f;
        drawnSame += ok ? 1 : 0;
        if (!ok || changed(Key::RecoilKick) || changed(Key::RecoilRise) || changed(Key::RecoilReturn) ||
            changed(Key::HapticPunch))
        {
            printed++;
            Con_Printf(
                "vr_recoil_test: converted slot %d (vr_wofs_*_%02d): %.4g cm, %.4g deg, %.4g s (from on %g, strength "
                "%g, kick %g x %g cm, rise %g x %g deg, time %g s, recovery %g), haptic punch %s%s\n",
                s,
                s + 1,
                a.backCm,
                -a.pitch,
                back,
                o.on,
                o.strength,
                o.kick,
                g.kickCm,
                o.rise,
                g.riseDeg,
                o.time,
                o.recovery,
                weapons::cvar(s, Key::HapticPunch)->string,
                ok ? "" : " NOT THE SAME KICK");
        }
    }
    Cvar_SetValueQuick(&vr_recoil_amount, amount);
    check(drawnSame == weapons::numSlots,
          "this start's config converted: every slot draws its old kick, or the defaults where it was the shipped one (slots)",
          static_cast<float>(drawnSame),
          slots);
    Con_Printf("vr_recoil_test: %d slots off the shipped recoil, globals then %g cm, %g deg\n", printed, g.kickCm, g.riseDeg);
}

// vr_recoil_test's part on the held weapon's (the main hand's) Recoil Return Time (Key::RecoilReturn): at 2x the drawn
// kick (recoilOffset) takes twice as long back to rest from its peak, at 0.5x half as long, its peak the same. Puts the
// value back.
template <typename Check>
void returnTest(const Check& check)
{
    const int hand = HAND_MAIN;
    const int held = weapons::heldSlot(hand);
    // Degrees the held weapon is tipped up `t` s after a kick (its Return Time read as playerFired reads it).
    const auto tipAt = [&](float t)
    {
        forget(hand);
        HandFx& h  = fxSeat().handFx[hand];
        h.slot     = held;
        h.kicks[0] = Kick{cl.time - static_cast<double>(t), 1.f, 1.f, kickSeconds(held), 0.5f};
        glm::vec3 pos, angles;
        recoilOffset(hand, glm::vec3{0.f}, pos, angles);
        forget(hand);
        return -angles.x;
    };
    const auto riseNow = [&]() { return za::min(0.035f, 0.3f * kickSeconds(held)); };
    // Seconds from the kick's peak until it is back at rest (in 0.5 ms steps).
    const auto backTime = [&]()
    {
        const float rise = riseNow();
        for (int i = 1; i < 8000; i++)
        {
            const float t = rise + static_cast<float>(i) * 0.0005f;
            if (tipAt(t) <= 0.f)
            {
                return t - rise;
            }
        }
        return -1.f;
    };
    cvar_t*          backVar = weapons::cvar(held, Key::RecoilReturn);
    const za::String oldBack{backVar->string};
    const float      back0 = weapons::value(held, Key::RecoilReturn);
    const float      peak1 = tipAt(riseNow()), back1 = backTime();
    check(ZA_MATH_FABSF(back1 - back0) <= 0.001f, "the kick is back at rest at its Return Time (s from peak)", back1, back0);
    Cvar_SetValueQuick(backVar, 2.f * back0);
    const float peak2 = tipAt(riseNow()), back2 = backTime();
    check(ZA_MATH_FABSF(back2 / back1 - 2.f) <= 0.02f, "Return Time 2x: twice as long back to rest (ratio)", back2 / back1, 2.f);
    check(peak2 == peak1, "and the same peak (deg)", peak2, peak1);
    Cvar_SetValueQuick(backVar, 0.5f * back0);
    const float peakHalf = tipAt(riseNow()), backHalf = backTime();
    check(ZA_MATH_FABSF(backHalf / back1 - 0.5f) <= 0.02f,
          "Return Time 0.5x: half as long back to rest (ratio)",
          backHalf / back1,
          0.5f);
    check(peakHalf == peak1, "and the same peak (deg)", peakHalf, peak1);
    Con_Printf("vr_recoil_test: back to rest from the peak %.4f s at 1x, %.4f s at 2x, %.4f s at 0.5x\n", back1, back2, backHalf);
    Cvar_SetQuick(backVar, oldBack.cStr());
    check(tipAt(riseNow()) == peak1 && ZA_MATH_FABSF(backTime() - back1) == 0.f,
          "value put back: the held weapon's as before",
          weapons::value(held, Key::RecoilReturn),
          back0);
}

// vr_recoil_test's part on the drawn kick's smoothness: the held weapon's kick (recoilOffset) drawn at 72 and 90 frames
// a second rises to its peak and comes back without a step back or forth (each drawn frame on its curve: the envelope
// at that frame's time, within 1e-4 of the peak; up, then down, never the other way).
template <typename Check>
void smoothTest(const Check& check)
{
    const int          hand      = HAND_MAIN;
    const int          held      = weapons::heldSlot(hand);
    const float        duration  = kickSeconds(held);
    const RecoilAmount full      = recoilAmount(held, 1.f, 1.f, 0.f);
    float              off       = 0.f;
    int                reversals = 0, frames = 0;
    for (const float rate : {72.f, 90.f})
    {
        float previous = 0.f;
        bool  falling  = false;
        for (int k = 0; static_cast<float>(k) / rate <= duration + 2.f / rate; k++)
        {
            const float t = static_cast<float>(k) / rate;
            forget(hand);
            HandFx& h  = fxSeat().handFx[hand];
            h.slot     = held;
            h.kicks[0] = Kick{cl.time - static_cast<double>(t), 1.f, 1.f, duration, 0.f};
            glm::vec3 pos, angles;
            recoilOffset(hand, glm::vec3{0.f}, pos, angles);
            forget(hand);
            const float tip = -angles.x;
            off = za::max(off, ZA_MATH_FABSF(tip + full.pitch * envelope(t, duration)) / za::max(-full.pitch, 1e-6f));
            if (tip < previous)
            {
                falling = true;
            }
            else if (tip > previous && falling)
            {
                reversals++;
            }
            previous = tip;
            frames++;
        }
    }
    check(off <= 1e-4f, "the drawn kick at 72 and 90 Hz is on its smooth curve (worst share of the peak off it)", off, 0.f);
    check(reversals == 0, "and rises once, then comes back once (reversals)", static_cast<float>(reversals), 0.f);
    Con_Printf("vr_recoil_test: smooth kick: %d frames drawn at 72 and 90 Hz over %.3f s\n", frames, duration);
}

// vr_recoil_test's part on the two-handed recoil (vr_recoil_2h_*, Key::Recoil2h*; twoHandRecoil): the held
// weapon's shot as playerFired makes it (shotKick) held in both hands peaks at the share of the one-handed peak (its
// kick back and tip up) and is back at rest in the share of the one-handed time; the share is the global times the
// weapon's own, 1 in one hand, between them halfway into the grip. Puts the values back.
template <typename Check>
void twoHandTest(const Check& check)
{
    const int hand = HAND_MAIN;
    const int held = weapons::heldSlot(hand);
    // The kick drawn `t` s after a shot held `support` two-handed: degrees tipped up (`back`: cm kicked back).
    const auto drawnAt = [&](float support, float t, float& back)
    {
        forget(hand);
        HandFx& h           = fxSeat().handFx[hand];
        h.slot              = held;
        h.kicks[0]          = shotKick(held, adguns::FireFeel{}, twoHandShare(held, support));
        h.kicks[0].time     = cl.time - static_cast<double>(t);
        h.kicks[0].sideways = 0.f;
        glm::vec3 pos, angles;
        recoilOffset(hand, glm::vec3{0.f}, pos, angles);
        forget(hand);
        back = glm::length(pos) * 100.f / units::metresToUnits();
        return -angles.x;
    };
    // Its kick up (s), held `support` two-handed.
    const auto riseOf = [&](float support)
    { return za::min(0.035f, 0.3f * kickSeconds(held, twoHandShare(held, support).time)); };
    // From the peak back to rest (0.5 ms steps).
    const auto backTime = [&](float support)
    {
        const float rise = riseOf(support);
        float       cm   = 0.f;
        for (int i = 1; i < 8000; i++)
        {
            const float t = rise + static_cast<float>(i) * 0.0005f;
            if (drawnAt(support, t, cm) <= 0.f)
            {
                return t - rise;
            }
        }
        return -1.f;
    };
    // ... as the kick is made (shotKick): its length (kickSeconds of the time share, its floors: 0.014 s of Return Time,
    // 0.02 s a kick) less its rise. Not the one-handed time times the share: the floors and the rise's 35 ms cap make
    // that only nearly so, a weapon's own Return Time deciding how nearly (the burst rifle's was a step past the margin).
    const auto backWant = [&](float support)
    { return za::max(kickSeconds(held, twoHandShare(held, support).time), 0.02f) - riseOf(support); };
    constexpr float backSlack = 0.0011f; // backTime's 0.5 ms steps, twice, and a little
    // Every slider (kick back, muzzle rise, return time, haptic punch: Weapon Effects' and the weapon's own) set alike:
    // as the one share they were before vr_recoil_2h_* (2026-10-31).
    cvar_t* const globals[4] = {&vr_recoil_2h_kick, &vr_recoil_2h_rise, &vr_recoil_2h_time, &vr_recoil_2h_haptic};
    cvar_t* const owns[4]    = {weapons::cvar(held, Key::Recoil2hKick),
                                weapons::cvar(held, Key::Recoil2hRise),
                                weapons::cvar(held, Key::Recoil2hTime),
                                weapons::cvar(held, Key::Recoil2hHaptic)};
    za::String    oldValues[8];
    for (int i = 0; i < 4; i++)
    {
        oldValues[i]     = globals[i]->string;
        oldValues[4 + i] = owns[i]->string;
    }
    const auto setAll = [&]()
    {
        for (int i = 0; i < 4; i++)
        {
            Cvar_SetValueQuick(globals[i], 0.6f);
            Cvar_SetValueQuick(owns[i], 0.5f);
        }
    };
    setAll();
    const auto sharesOf = [&](float support)
    {
        const TwoHandShares s = twoHandShare(held, support);
        return glm::vec4{s.kick, s.rise, s.time, s.haptic};
    };
    const auto alike = [](const glm::vec4& v, float want)
    {
        return ZA_MATH_FABSF(v.x - want) < 1e-5f && ZA_MATH_FABSF(v.y - want) < 1e-5f &&
               ZA_MATH_FABSF(v.z - want) < 1e-5f && ZA_MATH_FABSF(v.w - want) < 1e-5f;
    };
    const float share = twoHandShare(held, 1.f).kick;
    check(alike(sharesOf(1.f), 0.3f), "two hands: the global 0.6 times the weapon's own 0.5", share, 0.3f);
    check(alike(sharesOf(0.f), 1.f) && alike(sharesOf(0.5f), 0.65f),
          "one hand: 1; halfway into the two-handed grip: halfway",
          twoHandShare(held, 0.5f).kick,
          0.65f);
    float       back1 = 0.f, back2 = 0.f;
    const float tip1 = drawnAt(0.f, riseOf(0.f), back1), tip2 = drawnAt(1.f, riseOf(1.f), back2);
    check(ZA_MATH_FABSF(tip2 / tip1 - share) < 1e-3f,
          "two-handed: its muzzle rise at the peak is the share of one-handed's (ratio)",
          tip2 / tip1,
          share);
    check(ZA_MATH_FABSF(back2 / back1 - share) < 1e-3f, "and its kick back (ratio)", back2 / back1, share);
    const float time1 = backTime(0.f), time2 = backTime(1.f);
    check(time2 < time1 && ZA_MATH_FABSF(time1 - backWant(0.f)) <= backSlack &&
              ZA_MATH_FABSF(time2 - backWant(1.f)) <= backSlack,
          "and back to rest from the peak sooner, in the share of the time (its kick's, s)",
          time2,
          backWant(1.f));
    Con_Printf("vr_recoil_test: two-handed share %.2f: peak %.3f / %.3f deg, %.3f / %.3f cm, back in %.4f / %.4f s\n",
               share,
               tip2,
               tip1,
               back2,
               back1,
               time2,
               time1);

    // Each slider alone (Weapon Effects' at 0.15, then the weapon's own at 0.25, the rest as above) moves its value
    // only: its share, and what is drawn (kick back, muzzle rise, the time back to rest) or felt (the punch's share).
    constexpr const char* names[4] = {"kick back", "muzzle rise", "return time", "haptic punch"};
    for (int own = 0; own < 2; own++)
    {
        for (int i = 0; i < 4; i++)
        {
            setAll();
            Cvar_SetValueQuick(own ? owns[i] : globals[i], own ? 0.25f : 0.15f);
            const float     want = own ? 0.6f * 0.25f : 0.15f * 0.5f;
            const glm::vec4 got  = sharesOf(1.f);
            bool            only = true;
            for (int j = 0; j < 4; j++)
            {
                only = only && ZA_MATH_FABSF(got[j] - (j == i ? want : 0.3f)) < 1e-5f;
            }
            float       b       = 0.f;
            const float tip     = drawnAt(1.f, riseOf(1.f), b);
            const float time    = backTime(1.f);
            const float tipWant = tip2 * (i == 1 ? want / 0.3f : 1.f), kickWant = back2 * (i == 0 ? want / 0.3f : 1.f);
            const float timeWant = backWant(1.f); // (its kick's, as made with these shares: see backWant)
            only                 = only && ZA_MATH_FABSF(tip - tipWant) <= 1e-3f * za::max(tipWant, 1.f) &&
                                   ZA_MATH_FABSF(b - kickWant) <= 1e-3f * za::max(kickWant, 1.f) &&
                                   ZA_MATH_FABSF(time - timeWant) <= backSlack && (i != 2 || time < time2);
            check(only,
                  va("two-handed %s (%s) moves its own value only (share; peak deg, cm; s back)",
                     names[i],
                     own ? "the weapon's own" : "Weapon Effects'"),
                  got[i],
                  want);
            Con_Printf(
                "vr_recoil_test: two-handed %s %s %.3f: shares %.3f %.3f %.3f %.3f, peak %.3f deg %.3f cm, back in "
                "%.4f s\n",
                own ? "own" : "global",
                names[i],
                own ? 0.25f : 0.15f,
                got.x,
                got.y,
                got.z,
                got.w,
                tip,
                b,
                time);
        }
    }
    for (int i = 0; i < 4; i++)
    {
        Cvar_SetQuick(globals[i], oldValues[i].cStr());
        Cvar_SetQuick(owns[i], oldValues[4 + i].cStr());
    }
}

// vr_recoil_test's part on the kick's axes (gunLocalTurn): the held weapon's kick drawn (recoilOffset) in hands turned
// every way moves the muzzle the same in the hand's own axes as in an unturned hand's: its rise along the gun's up (a
// hand rolled 90 degrees: sideways in the world, not up; 45 degrees: the same), its turn about the gun's up, its kick
// back along the barrel; an unrolled hand's rise is its pitch's, as before.
template <typename Check>
void axisTest(const Check& check)
{
    const int  hand  = HAND_MAIN;
    const int  held  = weapons::heldSlot(hand);
    const auto drawn = [&](const glm::vec3& at, float sideways, glm::vec3& pos, glm::vec3& angles)
    {
        forget(hand);
        fxSeat().handFx[hand].slot     = held;
        fxSeat().handFx[hand].kicks[0] = Kick{cl.time - 0.05, 1.f, 1.f, 0.15f, sideways};
        recoilOffset(hand, at, pos, angles);
        forget(hand);
    };
    // The muzzle's move (its forward's) and the kick back, in the hand's own axes (forward, right, up); and in the
    // world, off the barrel (the move's part across it: the rise's direction).
    struct Moved
    {
        glm::vec3 muzzle, back, worldMuzzle;
    };
    const auto moved = [&](const glm::vec3& at, float sideways)
    {
        glm::vec3 pos, angles, f, r, u, f2, r2, u2;
        drawn(at, sideways, pos, angles);
        hands::angleVectors(at, f, r, u);
        hands::angleVectors(at + angles, f2, r2, u2);
        const glm::vec3 d = f2 - f;
        return Moved{{glm::dot(d, f), glm::dot(d, r), glm::dot(d, u)},
                     {glm::dot(pos, f), glm::dot(pos, r), glm::dot(pos, u)},
                     d - f * glm::dot(d, f)};
    };
    const glm::vec3 turns[]{{0.f, 0.f, 90.f},
                            {0.f, 0.f, 45.f},
                            {-20.f, 30.f, 90.f},
                            {25.f, -60.f, -45.f},
                            {-30.f, 10.f, 0.f},
                            {60.f, 170.f, 120.f}};
    for (const float sideways : {0.f, 0.5f})
    {
        const Moved ref   = moved(glm::vec3{0.f}, sideways);
        float       worst = 0.f, worstBack = 0.f;
        for (const glm::vec3& t : turns)
        {
            const Moved m = moved(t, sideways);
            worst     = za::max(worst, glm::length(m.muzzle - ref.muzzle) / za::max(glm::length(ref.muzzle), 1e-6f));
            worstBack = za::max(worstBack, glm::length(m.back - ref.back) / za::max(glm::length(ref.back), 1e-6f));
        }
        check(worst < 2e-3f && glm::length(ref.muzzle) > 0.f,
              sideways > 0.f ? "rise and turn about the gun's own axes, the hand turned every way (worst share off)"
                             : "rise about the gun's own axes, the hand turned every way (worst share off)",
              worst,
              2e-3f);
        check(worstBack < 1e-4f, "kick back along the barrel, the hand turned every way (worst share off)", worstBack, 1e-4f);
    }
    // Rolled 90 and 45 degrees: the muzzle goes along the gun's up, not the world's.
    const Moved r90 = moved({0.f, 0.f, 90.f}, 0.f);
    const Moved r45 = moved({0.f, 0.f, 45.f}, 0.f);
    glm::vec3   f, r, u;
    hands::angleVectors({0.f, 0.f, 90.f}, f, r, u);
    const glm::vec3 dir90 = glm::normalize(r90.worldMuzzle);
    check(glm::dot(dir90, u) > 0.999f && ZA_MATH_FABSF(dir90.z) < 0.02f,
          "rolled 90 degrees: the muzzle rises along the gun's up, sideways in the world (world up share)",
          ZA_MATH_FABSF(dir90.z),
          0.f);
    hands::angleVectors({0.f, 0.f, 45.f}, f, r, u);
    const glm::vec3 dir45 = glm::normalize(r45.worldMuzzle);
    check(glm::dot(dir45, u) > 0.999f && ZA_MATH_FABSF(dir45.z - 0.7071f) < 0.02f,
          "rolled 45 degrees: along the gun's up, half sideways (world up share)",
          dir45.z,
          0.7071f);
    Con_Printf("vr_recoil_test: rolled 90: muzzle moves %.4f %.4f %.4f (world), rolled 45: %.4f %.4f %.4f\n",
               r90.worldMuzzle.x,
               r90.worldMuzzle.y,
               r90.worldMuzzle.z,
               r45.worldMuzzle.x,
               r45.worldMuzzle.y,
               r45.worldMuzzle.z);
    // An unrolled hand (pitched, turned): the same as adding the kick's pitch, as before.
    glm::vec3 pos0, ang0, pos1, ang1;
    drawn(glm::vec3{0.f}, 0.f, pos0, ang0);
    drawn({-30.f, 10.f, 0.f}, 0.f, pos1, ang1);
    check(ZA_MATH_FABSF(ang1.x - ang0.x) < 1e-3f && ZA_MATH_FABSF(ang1.y) < 1e-3f && ZA_MATH_FABSF(ang1.z) < 1e-3f,
          "unrolled hand: the rise is its pitch, as before (pitch)",
          ang1.x,
          ang0.x);
}

// vr_recoil_test's part on the stream shake (Key::StreamShake, StreamHaptic; streamed, streamShake): only the AD
// flamethrower's and poison sprayer's slots (30, 31) have it by default; the held weapon at Stream Shake 1, a flame
// just come (streamed), trembles each frame of a second of flames (the clock stepped as frames do), subtly (under a
// degree up, a few mm back); it is gone once the last flame's settling is over, and at Stream Shake 0 there is none.
// Puts the value and the clock back.
template <typename Check>
void streamTest(const Check& check)
{
    int with = 0;
    for (int s = 0; s < weapons::numSlots; s++)
    {
        with += weapons::value(s, Key::StreamShake) > 0.f || weapons::value(s, Key::StreamHaptic) > 0.f ? 1 : 0;
    }
    // (slot 30's are his 1.25 rumble and 1.75 shake since 2026-10-30; 31's 1)
    const bool fuelled = weapons::value(30, Key::StreamShake) > 0.f && weapons::value(31, Key::StreamShake) > 0.f &&
                         weapons::value(30, Key::StreamHaptic) > 0.f && weapons::value(31, Key::StreamHaptic) > 0.f;
    check(fuelled && with == 2,
          "only the flamethrower and the poison sprayer shake and rumble by default (slots)",
          static_cast<float>(with),
          2.f);

    const int        hand     = HAND_MAIN;
    const int        held     = weapons::heldSlot(hand);
    cvar_t*          shakeVar = weapons::cvar(held, Key::StreamShake);
    const za::String oldShake{shakeVar->string};
    Cvar_SetValueQuick(shakeVar, 1.f);
    // (The shake is times the weapon's own Kick Back and Muzzle Rise: measured at 1.5 cm and 4 degrees, the burst
    // rifle's and the AD stream guns', whatever the held gun's; Recoil Amount 1.)
    cvar_t*          kickVar = weapons::cvar(held, Key::RecoilKick);
    cvar_t*          riseVar = weapons::cvar(held, Key::RecoilRise);
    const za::String oldKick{kickVar->string}, oldRise{riseVar->string};
    const float      amount = vr_recoil_amount.value;
    Cvar_SetValueQuick(kickVar, 1.5f);
    Cvar_SetValueQuick(riseVar, 4.f);
    Cvar_SetValueQuick(&vr_recoil_amount, 1.f);
    const double clock = cl.time;
    forget(hand);
    streamed(hand);
    check(fxSeat().handFx[hand].slot == held && fxSeat().handFx[hand].streamStart == clock,
          "a flame starts the held weapon's stream (s)",
          static_cast<float>(fxSeat().handFx[hand].streamStart - clock),
          0.f);
    // A second of flames every 0.1 s, a frame at a time (1/72 s).
    float         tipMin = 1e9f, tipMax = -1e9f, backMax = 0.f, turnMax = 0.f;
    int           shaken = 0;
    constexpr int frames = 72;
    for (int i = 0; i < frames; i++)
    {
        cl.time = clock + static_cast<double>(i) / 72.0;
        if (i % 7 == 0)
        {
            streamed(hand);
        }
        glm::vec3 pos, angles;
        recoilOffset(hand, glm::vec3{0.f}, pos, angles);
        shaken += angles.x < 0.f ? 1 : 0;
        tipMin  = za::min(tipMin, -angles.x);
        tipMax  = za::max(tipMax, -angles.x);
        backMax = za::max(backMax, glm::length(pos) / units::metresToUnits() * 100.f);
        turnMax = za::max(turnMax, ZA_MATH_FABSF(angles.y));
    }
    check(shaken >= frames - 1,
          "it shakes every frame the flames come (frames)",
          static_cast<float>(shaken),
          static_cast<float>(frames - 1));
    check(tipMax - tipMin > 0.1f && turnMax > 0.f, "it trembles (degrees up, most less least)", tipMax - tipMin, 0.1f);
    check(tipMax < 1.f && backMax < 0.5f && turnMax < 0.5f,
          "subtly (most degrees up; cm back, degrees turned under 0.5)",
          tipMax,
          1.f);
    Con_Printf("vr_recoil_test: stream shake: %.2f..%.2f degrees up, %.2f cm back, %.2f degrees turned at most\n",
               tipMin,
               tipMax,
               backMax,
               turnMax);
    const float settle = kickSeconds(held);
    cl.time            = fxSeat().handFx[hand].streamLast + static_cast<double>(streamHold + settle) + 0.01;
    glm::vec3 posEnd, angEnd;
    recoilOffset(hand, glm::vec3{0.f}, posEnd, angEnd);
    check(glm::length(posEnd) == 0.f && angEnd.x == 0.f && fxSeat().handFx[hand].streamStart < 0.0,
          "settled after the last flame (a kick's time)",
          -angEnd.x,
          0.f);
    cl.time = clock;
    Cvar_SetValueQuick(shakeVar, 0.f);
    streamed(hand);
    glm::vec3 posOff, angOff;
    recoilOffset(hand, glm::vec3{0.f}, posOff, angOff);
    check(glm::length(posOff) == 0.f && angOff.x == 0.f, "Stream Shake 0: none", -angOff.x, 0.f);
    forget(hand);
    Cvar_SetQuick(shakeVar, oldShake.cStr());
    Cvar_SetQuick(kickVar, oldKick.cStr());
    Cvar_SetQuick(riseVar, oldRise.cStr());
    Cvar_SetValueQuick(&vr_recoil_amount, amount);
}

// vr_recoil_test: each weapon's own recoil kick and rise (Key::RecoilKick, RecoilRise: cm and degrees) move its recoil
// only. The held weapon's (the main hand's) Kick Back 2x and Muzzle Rise 0.5x double its drawn kick back and halve its
// tip up and turn (recoilOffset, a kick put in its hand), and no other slot's recoil moves; another slot's own 3x
// leaves the held weapon's as it was; Recoil Amount 2 doubles the held weapon's; then its Return Time (returnTest), the
// stream shake (streamTest), the conversion from the old multipliers (conversionTest) and the kick cancel. Every value
// it changes it puts back. Ends with "vr_recoil_test: N passed, M failed".
void recoilTest_f()
{
    int        passed = 0, failed = 0;
    const auto check = [&](bool ok, const char* what, float got, float want)
    {
        (ok ? passed : failed)++;
        Con_Printf("vr_recoil_test: %s %s (%.4f, want %.4f)\n", ok ? "PASS" : "FAIL", what, got, want);
    };
    const auto approx = [](float a, float b) { return ZA_MATH_FABSF(a - b) <= 1e-4f * za::max(1.f, ZA_MATH_FABSF(b)); };

    const int hand = HAND_MAIN;
    const int held = weapons::heldSlot(hand);
    if (held < 0 || held == weapons::fistSlot() || !vr_weapon_recoil.value)
    {
        Con_Printf("vr_recoil_test: FAIL no weapon held (or vr_weapon_recoil 0): load a map first\n");
        Con_Printf("vr_recoil_test: 0 passed, 1 failed\n");
        return;
    }
    // Another slot, whose values are its own (it inherits none).
    int other = -1;
    for (int s = 0; s < weapons::numSlots && other < 0; s++)
    {
        if (s != held && s != weapons::fistSlot() && weapons::ownerSlot(s, Key::RecoilKick) == s &&
            weapons::value(s, Key::RecoilKick) > 0.f)
        {
            other = s;
        }
    }

    // Every slot's recoil at a kick of 1 (sideways 1), before.
    RecoilAmount before[weapons::numSlots];
    for (int s = 0; s < weapons::numSlots; s++)
    {
        before[s] = recoilAmount(s, 1.f, 1.f, 1.f);
    }

    // A kick in the held weapon's hand, drawn (recoilOffset).
    const auto drawn = [&](glm::vec3& pos, glm::vec3& angles)
    {
        forget(hand);
        HandFx& h  = fxSeat().handFx[hand];
        h.slot     = held;
        h.kicks[0] = Kick{cl.time - 0.05, 1.f, 1.f, 0.15f, 0.5f};
        recoilOffset(hand, glm::vec3{0.f}, pos, angles);
        forget(hand);
    };
    glm::vec3 pos0, ang0;
    drawn(pos0, ang0);
    check(glm::length(pos0) > 0.f && ang0.x < 0.f, "the held weapon's kick is drawn (back, units)", glm::length(pos0), 0.f);

    cvar_t*          kickVar = weapons::cvar(held, Key::RecoilKick);
    cvar_t*          riseVar = weapons::cvar(held, Key::RecoilRise);
    const za::String oldKick{kickVar->string};
    const za::String oldRise{riseVar->string};
    Cvar_SetValueQuick(kickVar, 2.f * weapons::value(held, Key::RecoilKick));
    Cvar_SetValueQuick(riseVar, 0.5f * weapons::value(held, Key::RecoilRise));

    glm::vec3 pos1, ang1;
    drawn(pos1, ang1);
    check(approx(glm::length(pos1), 2.f * glm::length(pos0)),
          "held weapon's Kick Back 2x doubles its kick back",
          glm::length(pos1),
          2.f * glm::length(pos0));
    check(approx(ang1.x, 0.5f * ang0.x), "its Muzzle Rise 0.5x halves its tip up", ang1.x, 0.5f * ang0.x);
    check(approx(ang1.y, 0.5f * ang0.y), "and halves its turn", ang1.y, 0.5f * ang0.y);

    int othersMoved = 0, inheritors = 0;
    for (int s = 0; s < weapons::numSlots; s++)
    {
        const RecoilAmount a = recoilAmount(s, 1.f, 1.f, 1.f);
        if (s == held || weapons::ownerSlot(s, Key::RecoilKick) == held)
        {
            inheritors += s != held ? 1 : 0;
            continue;
        }
        if (a.backCm != before[s].backCm || a.pitch != before[s].pitch || a.yaw != before[s].yaw)
        {
            othersMoved++;
        }
    }
    check(othersMoved == 0, "no other slot's recoil moved (slots moved)", static_cast<float>(othersMoved), 0.f);
    Con_Printf("vr_recoil_test: held slot %d, other slot %d, %d slots inheriting the held one's\n", held, other, inheritors);
    Cvar_SetQuick(kickVar, oldKick.cStr());
    Cvar_SetQuick(riseVar, oldRise.cStr());

    if (other >= 0)
    {
        cvar_t*          otherKick = weapons::cvar(other, Key::RecoilKick);
        cvar_t*          otherRise = weapons::cvar(other, Key::RecoilRise);
        const za::String oldOtherKick{otherKick->string};
        const za::String oldOtherRise{otherRise->string};
        Cvar_SetValueQuick(otherKick, 3.f * otherKick->value);
        Cvar_SetValueQuick(otherRise, 3.f * otherRise->value);
        glm::vec3 pos2, ang2;
        drawn(pos2, ang2);
        check(glm::length(pos2) == glm::length(pos0) && ang2.x == ang0.x && ang2.y == ang0.y,
              "another slot's own 3x leaves the held weapon's kick back",
              glm::length(pos2),
              glm::length(pos0));
        check(approx(recoilAmount(other, 1.f, 1.f, 1.f).backCm, 3.f * before[other].backCm),
              "and moves that slot's own",
              recoilAmount(other, 1.f, 1.f, 1.f).backCm,
              3.f * before[other].backCm);
        Cvar_SetQuick(otherKick, oldOtherKick.cStr());
        Cvar_SetQuick(otherRise, oldOtherRise.cStr());
    }
    else
    {
        check(false, "another slot to tune", -1.f, 0.f);
    }
    glm::vec3 pos3, ang3;
    drawn(pos3, ang3);
    check(glm::length(pos3) == glm::length(pos0) && ang3.x == ang0.x,
          "values put back: the held weapon's kick as before",
          glm::length(pos3),
          glm::length(pos0));
    const float amount = vr_recoil_amount.value;
    Cvar_SetValueQuick(&vr_recoil_amount, 2.f * amount);
    glm::vec3 pos4, ang4;
    drawn(pos4, ang4);
    check(approx(glm::length(pos4), 2.f * glm::length(pos0)) && approx(ang4.x, 2.f * ang0.x),
          "Recoil Amount 2x doubles the held weapon's kick back and tip up",
          glm::length(pos4),
          2.f * glm::length(pos0));
    Cvar_SetValueQuick(&vr_recoil_amount, amount);
    returnTest(check);
    smoothTest(check);
    twoHandTest(check);
    axisTest(check);
    streamTest(check);
    conversionTest(check);
    // The models' own kick taken out (vr_kickcancel.cpp): every kicking gun's body at rest on each of its frames.
    testkit::Tally kick;
    kickcancel::check(kick);
    passed += kick.passed;
    failed += kick.failed;
    qvr::testkit::verdict("vr_recoil_test", passed, failed);
}

// vr_gunfx_monster_test [rocket]: the nearest monster with a gun of its own (a grunt, an enforcer, AD's soldiers) fires
// it as the QC's weaponfired would (`rocket` 1: as a rocket tube, AD's rocket soldier's QVR_FIRED_ROCKET): its flash,
// smoke and gunfire particles (vr_debug_gunfx prints them). Nothing in the game happens.
void monsterTest_f()
{
    const bool      rocket = Cmd_Argc() > 1 && atoi(Cmd_Argv(1)) != 0;
    const glm::vec3 eye{r_refdef.vieworg[0], r_refdef.vieworg[1], r_refdef.vieworg[2]};
    int             best         = 0;
    float           bestDistance = 1e30f;
    for (int i = 1; i < cl.num_entities; i++)
    {
        const entity_t& e = cl_entities[i];
        if (i == cl.viewentity || !e.model || !monsterGun(e))
        {
            continue;
        }
        const float d = glm::distance(eye, glm::vec3{e.origin[0], e.origin[1], e.origin[2]});
        if (d < bestDistance)
        {
            best         = i;
            bestDistance = d;
        }
    }
    if (!best)
    {
        Con_Printf("vr_gunfx_monster_test: no monster with a gun of its own about\n");
        return;
    }
    Con_Printf("vr_gunfx_monster_test: ent %d (%s)%s\n", best, cl_entities[best].model->name, rocket ? " as a rocket tube" : "");
    monsterFired(best, rocket);
}

// vr_recoil_2h_print: each hand's held weapon's two-handed recoil now (twoHandRecoil, what its next shot takes): how
// much it is held in both hands (twohand::support), the hotspot grip's share of that, how the other hand helps (0 not,
// 1 a hotspot, 2 anywhere: twohand::helpKind) and the four shares. One "recoil2h:" line per hand.
void recoil2hPrint_f()
{
    for (int hand = 0; hand < HAND_COUNT; hand++)
    {
        const int           slot = weapons::heldSlot(hand);
        const TwoHandShares s    = twoHandRecoil(hand, slot);
        Con_Printf("recoil2h: %s slot %d support %.3f hotspot %.3f help %d shares %.3f %.3f %.3f %.3f\n",
                   hand == HAND_MAIN ? "main" : "off",
                   slot,
                   twohand::support(hand),
                   twohand::transition(hand),
                   twohand::helpKind(1 - hand),
                   s.kick,
                   s.rise,
                   s.time,
                   s.haptic);
    }
}

} // namespace

void registerCommands()
{
    Cmd_AddCommand("vr_recoil_2h_print", recoil2hPrint_f);
    Cmd_AddCommand("vr_weaponfx_test", weaponfxTest_f);
    Cmd_AddCommand("vr_gunfx_monster_test", monsterTest_f);
    Cmd_AddCommand("vr_recoil_test", recoilTest_f);
    gunfx::registerCommands();
}

} // namespace qvr::weaponfx
