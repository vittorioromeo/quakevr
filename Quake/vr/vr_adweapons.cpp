// vr_adweapons.cpp -- see vr_adweapons.hpp. AD support.

#include "q_types.h"
#include "vr_clientstamp.hpp"
#include "vr_hand.hpp"
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>
#include "q_defs.h"
#include "q_limits.h"
#include "sys.h"
#include "strl_fn.h"
#include "common.h"
#include "bspfile.h"
#include "mathlib.h"
#include "protocol.h"
#include "cmd.h"
#include "console.h"
#include "q_sound.h"
#include "client.h"
#include "modelgen.h"
#include "gl_model.h"
#include "glquake.h"
#include "vr_view.hpp"
#include "vr_seat.hpp"
#include "vr_seat_ctx.hpp"
#include "vr_adweapons.hpp"

#include "vr_client.hpp"
#include "cvars/vr_cvars_debug.hpp"
#include "cvars/vr_cvars_misc_a.hpp"
#include "vr_gunvariants.hpp"
#include "vr_mem.hpp"
#include "tunables/vr_tunables_misc_a.hpp"
#include "tunables/vr_tunables_misc_s.hpp"
#include "vr_hands.hpp"
#include "vr_weapons.hpp"
#include "vr_testkit.hpp"

#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Fmod.hpp"
#include "Zancle/Math/Lround.hpp"
#include "Zancle/Math/MinMax.hpp"

#include <stdio.h>

#include "vr_adspin.hpp"
namespace qvr::adweapons
{
namespace
{
// A hand's Widowmaker barrels (spinFrame): their turn (degrees, 0..360: 0 the model's own, a barrel on top each 120),
// speed (degrees a second), and, coasting down, the ease from where they were (p0, at speed v0, at t0) to a barrel on
// top (p1) in `ease` seconds (a cubic: v0 at its start, still at its end).
struct Spin
{
    float       phase{0.f}, speed{0.f};
    bool        coasting{false};
    float       p0{0.f}, p1{0.f}, v0{0.f}, ease{0.f};
    double      t0{0.0};
    ClientStamp lastShot;
    double      lastTime{-1.0};
    bool        held{false};
    glm::vec3 topFront{0.f}, axisFront{0.f}; // as drawn last: the top barrel's front middle, the spin axis's front (info)
};

// The Widowmaker drawn (its spin frames), checked once a model (and again when it is read anew: vr_model_reload keeps
// the model's slot). Its barrels: three ("spin0".. frames: the made one and the hand-made one, its export_mdl.py), a
// third of a turn a shot, at rest a barrel on top; a model with "twin0".. frames has two (a half turn a shot).
struct SpinModel
{
    const qmodel_t* model{nullptr};
    const void*     hdr{nullptr};
    bool            spins{false};
    int             barrels{3};
    bool            dwell{false}; // Dwell's Rotary Shotgun (its own rate of fire: dwRotaryRefire)
    bool ownFrames{false}; // the super nailgun: its own firing frames are the turn (ownFramesStep a frame), its own
                           // spin-up (vr_sng_spinup), the motor at vr_sng_motor's share
};

// Each hand's weapon as spinFrame saw it last (vr_ad_widowmaker_spin_info, when not held).
struct Drawn
{
    SpinModel       spin;
    bool            visible{false};
    const qmodel_t* model{nullptr};
};
// split19: each seat's (seat::Part::AdSpins): the Widowmaker's barrels' spins in your hands, as drawn.
struct AdSpinsSeat
{
    Spin  spins[2];
    Drawn drawn[2];
};
[[nodiscard]] AdSpinsSeat& spinSeat(seat::Seat& s)
{
    return seat::part<AdSpinsSeat>(s, seat::Part::AdSpins);
}
[[nodiscard]] AdSpinsSeat& spinSeat()
{
    return spinSeat(seat::current());
}


// Dwell support: the Rotary Shotgun (its four barrels turned as the Widowmaker's three, the same code in flat and VR
// play: spinFrame), a shot each 0.2 s (QC dw_items.qc DW_FireVariant).
constexpr const char* rotaryName         = "progs/dw_shot3.mdl#vr";
constexpr const char* rotaryGauntletName = "progs/dw_rotary.mdl#vr"; // (dwellwpn3: held as a gauntlet)
constexpr float       dwRotaryRefire     = 0.2f;
// The super nailgun (his note 2026-11-23: its barrels snapped back to their start when the trigger was let go): Quake's
// firing frames 1..8 turn its barrels an eighth of a turn each (their baked kick taken out in memory: vr_kickcancel.hpp;
// frame 8 the rest pose's turn), a frame each 0.1 s (QC player_nail_BaseImpl). Driven by the Widowmaker's spin: up while
// the trigger is held, coasting down after to the nearest frame, never back to frame 0 (spinFrame).
constexpr const char* superNailgunName = "progs/v_nail2.mdl"; // (and its variants: the lava one, gunvariants::resolve)
constexpr int         ownFramesTurn    = 8;                   // frames 1..8: a whole turn
constexpr float       ownFramesStep    = 360.f / static_cast<float>(ownFramesTurn);
constexpr float       superNailgunRefire = 0.1f; // s a frame (QC: a frame each think)

// (Each hand's weapon is asked about just before its spin is advanced: spinFrame; cache it for that hand only.)
[[nodiscard]] bool spinsBarrels(const qmodel_t* m, SpinModel& spinModel)
{
    if (!m || m->type != mod_alias)
    {
        return false;
    }
    const bool sng = !q_strcasecmp(gunvariants::resolve(m->name), superNailgunName);
    if (!sng && q_strcasecmp(m->name, widowmakerName) && q_strcasecmp(m->name, rotaryName) &&
        q_strcasecmp(m->name, rotaryGauntletName))
    {
        return false;
    }
    const auto* hdr = static_cast<const aliashdr_t*>(Mod_Extradata(const_cast<qmodel_t*>(m)));
    if (sng)
    {
        if (m != spinModel.model || hdr != spinModel.hdr)
        {
            spinModel           = SpinModel{};
            spinModel.model     = m;
            spinModel.hdr       = hdr;
            spinModel.spins     = hdr && hdr->numframes > ownFramesTurn;
            spinModel.barrels   = ownFramesTurn;
            spinModel.ownFrames = true;
        }
        return spinModel.spins;
    }
    if (m != spinModel.model || hdr != spinModel.hdr)
    {
        spinModel.model     = m;
        spinModel.hdr       = hdr;
        spinModel.ownFrames = false;
        const bool framesOk = hdr && hdr->numframes == frameCount + spinPoses;
        const bool three    = framesOk && !ZA_STRCMP(hdr->frames[frameCount].name, "spin0");
        const bool two      = framesOk && !ZA_STRCMP(hdr->frames[frameCount].name, "twin0");
        const bool four     = framesOk && !ZA_STRCMP(hdr->frames[frameCount].name, "quad0");
        spinModel.spins     = three || two || four;
        spinModel.barrels   = four ? 4 : two ? 2 : 3;
        spinModel.dwell     = !q_strcasecmp(m->name, rotaryName) || !q_strcasecmp(m->name, rotaryGauntletName);
    }
    return spinModel.spins;
}

// The turn from a barrel to the next (degrees).
[[nodiscard]] float barrelStep(const SpinModel& spinModel)
{
    return 360.f / static_cast<float>(spinModel.barrels);
}

// Seconds between its shots (the Widowmaker's vr_ad_widowmaker_refire; Dwell's Rotary Shotgun's own).
[[nodiscard]] float spinRefire(const SpinModel& spinModel)
{
    return spinModel.ownFrames ? superNailgunRefire
           : spinModel.dwell   ? dwRotaryRefire
                               : za::max(vr_ad_widowmaker_refire.value, 0.05f);
}

// The barrels' fastest: a barrel a shot.
[[nodiscard]] float spinTop(const SpinModel& spinModel)
{
    return barrelStep(spinModel) / spinRefire(spinModel) * za::max(vr_ad_widowmaker_spin.value, 0.f);
}

void advance(const SpinModel& spinModel, Spin& s, int hand, float dt)
{
    const float top    = spinTop(spinModel);
    const float refire = spinRefire(spinModel);
    const bool  driven = top > 0.f && (client::attacking(hand) || s.lastShot.within(refire * 1.25));
    if (driven)
    {
        s.coasting = false;
        // (the super nailgun fires at once: its own, quicker spin-up, vr_sng_spinup)
        const float spinup = spinModel.ownFrames ? vr_sng_spinup.value : vr_ad_widowmaker_spinup.value;
        s.speed            = za::min(top, s.speed + top / za::max(spinup, 0.01f) * dt);
        s.phase += s.speed * dt;
    }
    else if (s.speed > 0.f || s.coasting)
    {
        if (!s.coasting)
        {
            // The stop planned: the next barrel on top past the coast at the nominal rate (top over _spindown s), eased
            // there from this speed (as long as a steady slowing would take; at least a short settle).
            const float step  = barrelStep(spinModel);
            const float rate  = za::max(top, step) / za::max(vr_ad_widowmaker_spindown.value, 0.05f);
            const float coast = s.speed * s.speed / (2.f * rate);
            s.p0              = s.phase;
            s.p1              = step * static_cast<float>(static_cast<int>((s.phase + coast) / step + 0.999f));
            s.p1              = za::max(s.p1, s.p0);
            s.v0              = s.speed;
            const float d     = s.p1 - s.p0;
            s.ease = d <= 1e-3f ? 0.f
                                : za::min(2.f * d / za::max(s.v0, 1e-3f), za::max(vr_ad_widowmaker_spindown.value, 0.3f));
            s.ease     = za::max(s.ease, d > 1e-3f ? 0.15f : 0.f);
            s.ease     = za::min(s.ease, d > 1e-3f ? 3.f * d / za::max(s.v0, 1e-3f) : 0.f); // (never past it)
            s.t0       = cl.time;
            s.coasting = true;
        }
        const float u = s.ease > 0.f ? za::min(1.f, static_cast<float>(cl.time - s.t0) / s.ease) : 1.f;
        const float d = s.p1 - s.p0, m = s.v0 * s.ease;
        s.phase = s.p0 + d * (3.f * u * u - 2.f * u * u * u) + m * (u - 2.f * u * u + u * u * u);
        s.speed = s.ease > 0.f ? (d * (6.f * u - 6.f * u * u) + m * (1.f - 4.f * u + 3.f * u * u)) / s.ease : 0.f;
        if (u >= 1.f)
        {
            s.phase    = s.p1;
            s.speed    = 0.f;
            s.coasting = false;
        }
    }
    if (s.phase >= 360.f)
    {
        s.phase -= 360.f;
        s.p0 -= 360.f;
        s.p1 -= 360.f;
    }
}

// The barrels' motor (his notes 2026-10-19: a motor noise ramping up and down with the spin): a looped whine
// (vr/widowmaker_motor.wav, synthesized: Misc/quakevr/make_adweapon_sounds.py) on the hand's own sound channel (QC
// CHAN_HAND, CHAN_HAND2: from the hand, a channel of its own: the shot on the gun's channel never cut off), its pitch
// and volume set each frame from the spin's share of the top speed; it fades out in motorRelease s when the gun goes
// (dropped, holstered) and stops when the barrels rest.
constexpr const char* motorSoundName = "vr/widowmaker_motor.wav";
constexpr float       motorPitchLow  = 0.45f;  // at a crawl; 1 (as made) at the top speed
constexpr float       motorRelease   = 0.12f;  // s the motor takes to fade to nothing when its gun is gone at once
constexpr float       motorRest      = 0.005f; // a volume under this: stopped

struct Motor
{
    sfx_t*     sfx{nullptr};
    channel_t* ch[2]{nullptr, nullptr};
    float      volume[2]{0.f, 0.f}, pitch[2]{1.f, 1.f}; // as last set
    float      wanted[2]{0.f, 0.f}; // the volume the spin asked for last (heard or not: the tests run without sound)
    double     lastTime[2]{-1.0, -1.0};
};
// split19: each seat's (seat::Part::AdMotor): the Widowmaker's motor sound.
struct AdMotorSeat
{
    Motor motor;
};
[[nodiscard]] AdMotorSeat& motorSeat(seat::Seat& s)
{
    return seat::part<AdMotorSeat>(s, seat::Part::AdMotor);
}
[[nodiscard]] AdMotorSeat& motorSeat()
{
    return motorSeat(seat::current());
}

[[nodiscard]] int motorChannel(int hand)
{
    return hand == HAND_OFF ? SND_CHAN_HAND2 : SND_CHAN_HAND;
}

// The channel still playing `hand`'s motor (another sound may have taken it since), or null. The mix done (S_MixJoin).
[[nodiscard]] channel_t* motorPlaying(const Motor& motor, int hand)
{
    channel_t* ch = motor.ch[hand];
    return ch && motor.sfx && ch->sfx == motor.sfx && ch->entnum == cl.viewentity && ch->entchannel == motorChannel(hand)
               ? ch
               : nullptr;
}

void motorStop(Motor& motor, int hand)
{
    if (motor.ch[hand])
    {
        S_MixJoin(); // (a read of the channels on the main thread: the pool's mix done first, S_MixKick)
        if (channel_t* ch = motorPlaying(motor, hand))
        {
            ch->sfx = nullptr;
        }
    }
    motor.ch[hand]     = nullptr;
    motor.volume[hand] = 0.f;
}

// Every frame: `hand`'s motor as its barrels spin (`s`; not held: at rest), at `share` of Motor Volume (the super
// nailgun's vr_sng_motor).
void motorFrame(int hand, const Spin& s, const SpinModel& spinModel, float share = 1.f)
{
    const float dt = motorSeat().motor.lastTime[hand] >= 0.0
                         ? za::clamp(static_cast<float>(cl.time - motorSeat().motor.lastTime[hand]), 0.f, 0.1f)
                         : 0.f;
    motorSeat().motor.lastTime[hand] = cl.time;
    const float top                  = spinTop(spinModel);
    const float u                    = s.held && top > 0.f ? za::clamp(s.speed / top, 0.f, 1.f) : 0.f;
    const float full                 = za::clamp(vr_ad_widowmaker_motor.value * za::max(share, 0.f), 0.f, 1.f);
    float       volume               = full * za::min(1.f, u * 1.25f); // (paused: held, VR_SndHold)
    if (volume < motorSeat().motor.volume[hand] && !s.held)            // (gone at once: a short fade, not a cut)
    {
        volume = za::max(volume, motorSeat().motor.volume[hand] - full * dt / motorRelease);
    }
    motorSeat().motor.wanted[hand] = volume;
    if (!motorSeat().motor.sfx || volume < motorRest || cl.viewentity <= 0)
    {
        motorStop(motorSeat().motor, hand);
        return;
    }
    if (s.held)
    {
        motorSeat().motor.pitch[hand] = motorPitchLow + (1.f - motorPitchLow) * u;
    }
    S_MixJoin(); // (a read of the channels on the main thread: the pool's mix done first, S_MixKick)
    channel_t* ch = motorPlaying(motorSeat().motor, hand);
    if (!ch)
    {
        vec3_t org;
        VectorCopy(cl_entities[cl.viewentity].origin, org);
        S_StartSoundPitch(cl.viewentity,
                          motorChannel(hand),
                          motorSeat().motor.sfx,
                          org,
                          volume,
                          1.f,
                          motorSeat().motor.pitch[hand]); // (ATTN_NORM)
        motorSeat().motor.ch[hand] = nullptr;
        for (int i = 0; i < NUM_AMBIENTS + MAX_DYNAMIC_CHANNELS; i++)
        {
            channel_t& c = snd_channels[i];
            if (c.sfx == motorSeat().motor.sfx && c.entnum == cl.viewentity && c.entchannel == motorChannel(hand))
            {
                motorSeat().motor.ch[hand] = &c;
                break;
            }
        }
        ch = motorSeat().motor.ch[hand];
        if (!ch)
        {
            motorSeat().motor.volume[hand] = 0.f; // (no sound system, or not heard: tried again next frame)
            return;
        }
    }
    ch->master_vol                 = static_cast<int>(volume * 255.f);
    ch->pitch                      = motorSeat().motor.pitch[hand];
    ch->resampled                  = 1; // (its end reckoned again at the new rate: snd_mix.c)
    motorSeat().motor.volume[hand] = volume;
}

} // namespace

void fired(int hand)
{
    if (hand == HAND_MAIN || hand == HAND_OFF)
    {
        spinSeat().spins[hand].lastShot.mark();
    }
}

void spinFrame(view::ViewEntity (&weapons)[2])
{
    for (int hand = 0; hand < 2; hand++)
    {
        view::ViewEntity& w            = weapons[hand];
        Spin&             s            = spinSeat().spins[hand];
        spinSeat().drawn[hand].visible = w.visible;
        spinSeat().drawn[hand].model   = w.ent.model;
        SpinModel& spinModel           = spinSeat().drawn[hand].spin;
        if (!w.visible || !spinsBarrels(w.ent.model, spinModel))
        {
            s = Spin{};
            motorFrame(hand, s, spinModel);
            continue;
        }
        const float dt = s.held && s.lastTime >= 0.0 ? za::clamp(static_cast<float>(cl.time - s.lastTime), 0.f, 0.1f) : 0.f;
        s.held     = true;
        s.lastTime = cl.time;
        advance(spinModel, s, hand, dt);
        float at = vr_ad_widowmaker_spin_at.value >= 0.f ? vr_ad_widowmaker_spin_at.value : s.phase;
        at -= 360.f * static_cast<float>(static_cast<int>(at / 360.f));
        if (spinModel.ownFrames)
        {
            motorFrame(hand, s, spinModel, vr_sng_motor.value); // (the Widowmaker's whirr, quieter: his note 2026-11-23)
            // The turn's two frames (k eighths of a turn: frame k; a whole turn frame 8 while turning, so the gun's
            // firing barrel is known, vr_gunfx.cpp firingBarrel; frame 0 at rest), its drawn frame the nearer.
            const float k       = at / ownFramesStep;
            const int   i       = static_cast<int>(k);
            const bool  still   = s.speed <= 0.f && !s.coasting;
            const auto  frameOf = [still](int j)
            {
                j %= ownFramesTurn;
                return j == 0 ? (still ? 0 : ownFramesTurn) : j;
            };
            w.poseFrame[0] = frameOf(i);
            w.poseFrame[1] = frameOf(i + 1);
            w.poseBlend    = k - static_cast<float>(i);
            w.ent.frame    = w.poseBlend < 0.5f ? w.poseFrame[0] : w.poseFrame[1];
            w.zeroBlend    = 0.f;
            continue;
        }
        motorFrame(hand, s, spinModel);
        const float k  = at / spinStep;
        const int   i  = static_cast<int>(k);
        w.poseFrame[0] = frameCount + i % spinPoses;
        w.poseFrame[1] = frameCount + (i + 1) % spinPoses;
        w.poseBlend    = k - static_cast<float>(i);
        w.zeroBlend    = 0.f; // (the slot's blend towards frame 0 would pull the barrels back)
        if (vr_debug_weaponfx.value && !spinModel.dwell)
        {
            // (the hand-made model's: its outer barrel's front and its axis, 8.8 up: build_widowmaker.py)
            const bool two = spinModel.barrels == 2;
            s.topFront = view::modelPoint(w, two ? glm::vec3{44.f, -1.72f, 8.8f} : glm::vec3{44.f, 0.f, spinZ + spinR});
            s.axisFront = view::modelPoint(w, glm::vec3{44.f, 0.f, two ? 8.8f : spinZ});
        }
    }
}

static void clear(const SeatCtx& ctx)
{
    spinSeat(ctx.mutableSeat()) = AdSpinsSeat{};
    Motor& motor                = motorSeat(ctx.mutableSeat()).motor;
    for (int hand = 0; hand < 2; hand++)
    {
        motorStop(motor, hand);
        motor.lastTime[hand] = -1.0;
    }
}

namespace
{
// Forgotten when the client's state is cleared (vr_mem.hpp's resets): the spins and the motors (AD support).
mem::Reset adweaponsClientStateReset{"adweapons", mem::ResetEvent::ClientState, mem::ResetPhase::State, &clear};
// dwslots: Dwell's Rotary Shotgun and Crystal Lance read their own weapon records (weapons.txt slots 52 and 53), never the
// super shotgun's (2) or the lightning gun's (7) that their first-fit values were copied from. For each pair, each
// numeric key: one record's value changed leaves the other's as it was (what the game reads: weapons::value), both ways.
struct SlotPair
{
    const char* dwell;
    int         dwellSlot;
    const char* base;
    int         baseSlot;
};
constexpr SlotPair dwellPairs[] = {{"progs/dw_shot3.mdl#vr", 52, "progs/v_shot2.mdl", 2},
                                   {"progs/dw_rail.mdl#vr", 53, "progs/v_light.mdl", 7}};

// Sets slot `a`'s `key` one step away, and checks slot `b` (still read as it was) and `a` (read as set); restores `a`.
// Returns 1 passed, 0 failed, -1 untested (no stand-in, or the value would not move).
int dwellKeyCheck(int a, int b, qvr::weapons::Key key)
{
    char name[64];
    q_snprintf(name, sizeof(name), "vr_wofs_%s_%02d", qvr::weapons::keyName(key), a + 1);
    cvar_t* var = qvr::weapons::findStandIn(name);
    if (!var)
    {
        return -1;
    }
    char old[128];
    q_strlcpy(old, var->string, sizeof(old));
    const float before      = qvr::weapons::value(a, key);
    const float otherBefore = qvr::weapons::value(b, key);
    char        text[32];
    q_snprintf(text, sizeof(text), "%g", before + 1.f);
    qvr::weapons::setStandIn(var, text);
    const float moved = qvr::weapons::value(a, key);
    const float other = qvr::weapons::value(b, key);
    qvr::weapons::setStandIn(var, old);
    if (za::abs(moved - before) < 1e-4f)
    {
        return -1;
    }
    return za::abs(other - otherBefore) < 1e-6f && za::abs(qvr::weapons::value(a, key) - before) < 1e-6f ? 1 : 0;
}

void dwellSlotsCheck_f()
{
    int        passed = 0, failed = 0, untested = 0;
    const auto count = [&](int r, const char* what, int a, int b, const char* key)
    {
        if (r == 1)
        {
            passed++;
        }
        else if (r == 0)
        {
            failed++;
            Con_Printf("dwslots: FAIL %s: slot %d's %s change moved slot %d\n", what, a, key, b);
        }
        else
        {
            untested++;
        }
    };
    for (const SlotPair& pair : dwellPairs)
    {
        const int dwell = qvr::weapons::slotForName(pair.dwell);
        const int base  = qvr::weapons::slotForName(pair.base);
        if (dwell != pair.dwellSlot || base != pair.baseSlot || qvr::weapons::inheritsFrom(dwell) >= 0)
        {
            failed++;
            Con_Printf("dwslots: FAIL %s is slot %d (want %d), %s slot %d (want %d), inherits %d\n",
                       pair.dwell,
                       dwell,
                       pair.dwellSlot,
                       pair.base,
                       base,
                       pair.baseSlot,
                       qvr::weapons::inheritsFrom(dwell));
            continue;
        }
        for (int k = 0; k < static_cast<int>(qvr::weapons::Key::Count); k++)
        {
            const auto key = static_cast<qvr::weapons::Key>(k);
            if (key == qvr::weapons::Key::ID || key == qvr::weapons::Key::InheritFrom)
            {
                continue;
            }
            count(dwellKeyCheck(dwell, base, key), "dwell->base", dwell, base, qvr::weapons::keyName(key));
            count(dwellKeyCheck(base, dwell, key), "base->dwell", base, dwell, qvr::weapons::keyName(key));
        }
    }
    Con_Printf("dwslots: %d keys not testable (no stand-in, or the value would not move)\n", untested);
    qvr::testkit::verdict("dwslots", passed, failed);
}

} // namespace

void prepare()
{
    motorSeat().motor.sfx = S_PrecacheSound(motorSoundName);
}

void spinInfo_f()
{
    hands::State& hs = hands::current();
    for (int hand = 0; hand < 2; hand++)
    {
        const Spin& s = spinSeat().spins[hand];
        if (!s.held)
        {
            const qmodel_t* m   = spinSeat().drawn[hand].model;
            const auto*     hdr = m && m->type == mod_alias
                                      ? static_cast<const aliashdr_t*>(Mod_Extradata(const_cast<qmodel_t*>(m)))
                                      : nullptr;
            Con_Printf("widowmaker spin hand %d: not held (or no spin frames): drawn %s, visible %d, %d frames%s%s\n",
                       hand,
                       m ? m->name : "nothing",
                       spinSeat().drawn[hand].visible ? 1 : 0,
                       hdr ? hdr->numframes : 0,
                       hdr && hdr->numframes > frameCount ? ", frame 9 " : "",
                       hdr && hdr->numframes > frameCount ? hdr->frames[frameCount].name : "");
            continue;
        }
        const SpinModel& spinModel = spinSeat().drawn[hand].spin;
        if (spinModel.ownFrames)
        {
            const float k = s.phase / ownFramesStep;
            Con_Printf(
                "widowmaker spin hand %d: turn %.1f deg, speed %.0f deg/s (top %.0f)%s, own frames %d %d blend %.2f, "
                "trigger %d\n",
                hand,
                s.phase,
                s.speed,
                spinTop(spinModel),
                s.coasting ? ", coasting" : "",
                static_cast<int>(k) % ownFramesTurn,
                (static_cast<int>(k) + 1) % ownFramesTurn,
                k - static_cast<float>(static_cast<int>(k)),
                client::attacking(hand) ? 1 : 0);
            Con_Printf("  motor: %s, volume %.2f (wanted %.2f), pitch %.2f\n",
                       !motorSeat().motor.sfx       ? "no sound"
                       : motorSeat().motor.ch[hand] ? "playing"
                                                    : "stopped",
                       motorSeat().motor.volume[hand],
                       motorSeat().motor.wanted[hand],
                       motorSeat().motor.pitch[hand]);
            Con_Printf("  model: the super nailgun (its own firing frames), %d barrels (%.0f deg a shot), at rest %s\n",
                       spinModel.barrels,
                       barrelStep(spinModel),
                       !s.coasting && s.speed <= 0.f && ZA_MATH_FMODF(s.phase, barrelStep(spinModel)) < 0.01f ? "yes" : "no");
            continue;
        }
        const float k = s.phase / spinStep;
        Con_Printf(
            "widowmaker spin hand %d: turn %.1f deg, speed %.0f deg/s (top %.0f)%s, frames %d %d blend %.2f, trigger %d, "
            "last shot %.2f s ago\n",
            hand,
            s.phase,
            s.speed,
            spinTop(spinModel),
            s.coasting ? ", coasting" : "",
            frameCount + static_cast<int>(k) % spinPoses,
            frameCount + (static_cast<int>(k) + 1) % spinPoses,
            k - static_cast<float>(static_cast<int>(k)),
            client::attacking(hand) ? 1 : 0,
            s.lastShot.set() ? s.lastShot.age() : -1.0);
        Con_Printf("  motor: %s, volume %.2f, pitch %.2f\n",
                   !motorSeat().motor.sfx       ? "no sound"
                   : motorSeat().motor.ch[hand] ? "playing"
                                                : "stopped",
                   motorSeat().motor.volume[hand],
                   motorSeat().motor.pitch[hand]);
        Con_Printf("  model: %s, %d barrels (%.0f deg a shot), at rest %s\n",
                   spinModel.dwell       ? "Dwell's Rotary Shotgun (made from Dwell's)"
                   : usesWidowmakerArt() ? "hand-made (progs/v_widowmaker.mdl)"
                                         : "made from AD's",
                   spinModel.barrels,
                   barrelStep(spinModel),
                   !s.coasting && s.speed <= 0.f && ZA_MATH_FMODF(s.phase, barrelStep(spinModel)) < 0.01f ? "yes" : "no");
        if (hs.muzzleValid[hand])
        {
            Con_Printf("  muzzle %.2f %.2f %.2f\n", hs.muzzle[hand].x, hs.muzzle[hand].y, hs.muzzle[hand].z);
        }
        if (vr_debug_weaponfx.value)
        {
            Con_Printf(
                "  drawn: the top barrel's front %.2f %.2f %.2f (from the muzzle %.2f), the barrels' middle %.2f %.2f %.2f "
                "(%.2f)\n",
                s.topFront.x,
                s.topFront.y,
                s.topFront.z,
                glm::distance(s.topFront, hs.muzzle[hand]),
                s.axisFront.x,
                s.axisFront.y,
                s.axisFront.z,
                glm::distance(s.axisFront, hs.muzzle[hand]));
        }
    }
}

void registerCommands()
{
    Cmd_AddCommand("vr_dwell_slots_check", dwellSlotsCheck_f);
    Cmd_AddCommand("vr_ad_widowmaker_spin_info", spinInfo_f);
}

} // namespace qvr::adweapons
