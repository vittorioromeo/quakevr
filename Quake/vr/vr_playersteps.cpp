#include "vr_pose_hosts.hpp"
#include "vr_avatar_hosted.hpp"
#include "vr_svstatus.hpp"
// vr_playersteps.cpp -- the player's own footsteps on the drawn feet; see vr_playersteps.hpp and archive/ROUND23.md, "The player's
// walk".
//
// - The old trigger. QC's player_run (one think in 0.1 s while moving): every 95 units or so on the ground, one of
//   misc/foot1..7.wav at 0.5, ATTN_NORM, from the player, whatever the legs are doing.
// - On the feet. A touchdown of the drawn legs (avatar::Skeleton::steps) plays the same recordings at
//   the same volume from that foot's place, on the client, in the frame the foot is drawn down. fromLegs() is the one rule
//   for both sides, so that a step is either the foot's or the old trigger's, never both: the old one asks oldStepSilent.
// - The old trigger keeps: the setting off; no walking legs drawn (no legs, vr_body_walk 0, no VR); in the air (it
//   only sounds on the ground: the landing's step, as it always was); swimming and climbing (the legs aren't walking,
//   whatever the ground says); multiplayer (bots too): the server's sound goes to every client and can't leave one out, and
//   the others can't see your feet's phase, so everyone there hears the old trigger.
// - How loud: by the speed at the touchdown, vr_footstep_player_walk_vol at vr_footstep_player_walk_speed up to
//   vr_footstep_player_run_vol at vr_footstep_player_run_speed along a curve (vr_footstep_player_curve), all times
//   vr_footstep_player_volume. The old trigger keeps its own 0.5.
// - The body's small adjustments are silent by default: the standing steps (turning in the room or with the stick, small
//   room moves), and the walk's touchdowns when the stick isn't moving you and you're slower than
//   vr_footstep_player_room_speed (the room's moves make the walk step too: a turn swings the head, and the body after
//   it). For anyone who wants them: vr_footstep_player_adjust_vol, at most one in vr_footstep_player_adjust_gap s. The old
//   trigger had none of them: it only runs while you move, and stays silent here.
// - One step never twice: a landing's old step right before the first touchdown, or the other way round, within mergeGap,
//   is the one sound (the touchdown is still counted, and the footprints have it).

#include "vr_hand_seat_test.hpp"
#include "vr_playersteps_hosted.hpp"
#include "vr_seat_dispatch.hpp"
#include "vr_playersteps.hpp"
#include "vr_goresound.hpp"
#include "q_types.h"

#include "cvars/vr_cvars_body.hpp"
#include "tunables/vr_tunables_footstep.hpp"
#include "cmd.h"
#include "console.h"
#include "q_sound.h"
#include "client.h"
#include "vr_avatar.hpp"
#include "vr_mem.hpp"
#include "vr_physsound.hpp"
#include "vr_random.hpp"
#include "vr_testkit.hpp"

#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Exp.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Pow.hpp"
#include "vr_api_host.h"
#include "Zancle/Math/Fmod.hpp"

#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/geometric.hpp>

using namespace qvr;

namespace
{

constexpr const char* stepSounds[] =
    {"misc/foot1.wav", "misc/foot2.wav", "misc/foot3.wav", "misc/foot4.wav", "misc/foot5.wav", "misc/foot6.wav", "misc/foot7.wav"};
constexpr int    stepSoundCount = static_cast<int>(sizeof(stepSounds) / sizeof(stepSounds[0]));
constexpr float  stepAtten      = 1.f; // ATTN_NORM
constexpr float  soleLift = 6.f; // units: the sound this far over the floor (as the enemies': not in it, for occlusion)
constexpr double mergeGap = 0.12; // s: two steps closer than this, from the two sources, are one
constexpr float  roomEase = 0.3f; // s: the pace a room move is judged by, smoothed (a head's quick move isn't a walk)
// crawl2: the crawl's slides (our own soft scrapes, as vr_physsound.cpp's soft surfaces').
constexpr const char* slideSounds[] =
    {"vr/phys/scrape_soft1.wav", "vr/phys/scrape_soft2.wav", "vr/phys/scrape_soft3.wav", "vr/phys/scrape_soft4.wav"};
constexpr int   slideSoundCount = static_cast<int>(sizeof(slideSounds) / sizeof(slideSounds[0]));
constexpr float halfTurn        = 3.14159265f;
constexpr float fullTurn        = 2.f * halfTurn;

// Cached sfx_t* lookups for player footsteps and crawl scrapes (cleared on ClientWorld reset).
struct SfxCache
{
    sfx_t* step[stepSoundCount]{};
    sfx_t* slide[slideSoundCount]{};
};
SfxCache sfxCache;

void resetSfxCache()
{
    sfxCache = SfxCache{};
}
mem::Reset playerstepsSfxReset{"playersteps_sfx", mem::ResetEvent::ClientWorld, mem::ResetPhase::State, &resetSfxCache};

[[nodiscard]] sfx_t* cachedStepSfx(int idx)
{
    if (!sfxCache.step[idx])
    {
        sfxCache.step[idx] = S_PrecacheSound(stepSounds[idx]);
    }
    return sfxCache.step[idx];
}

[[nodiscard]] sfx_t* cachedSlideSfx(int idx)
{
    if (!sfxCache.slide[idx])
    {
        sfxCache.slide[idx] = S_PrecacheSound(slideSounds[idx]);
    }
    return sfxCache.slide[idx];
}

// vr_body_step_report's numbers since its last call.
struct Report
{
    double time{0.0};
    double distance{0.0};
    double strideSum{0.0};
    double apartSum{0.0}; // the feet's distance across the walk, world units
    int    frames{0};
    int    touchdowns[2]{0, 0};
    int    standing{0}; // of those, an adjustment's (a standing step, a room move)
    int    sounds{0};   // played from a foot
    double volumeSum{0.0};
    float  volumeLeast{1e9f};
    float  volumeMost{0.f};
    int    merged{0}; // a touchdown heard as the old step just before it
    int    oldPlayed{0};
    int    oldSilent{0};
    double errSum{0.0}; // s, a sound from the frame its foot is drawn down
    double errMost{0.0};
    int    errCount{0};
    float  lowest[2]{1e9f, 1e9f}; // the ankle's height, each foot
    float  plantedMost{0.f};      // ... the most a planted foot stood over its lowest
    int    slides[2]{0, 0};       // crawl2: the crawl's slides heard, each side's push
    double crawlTurns{0.0};       // ... the crawl's cycle travelled, in half turns (a push each)
    float  slideLate{0.f};        // ... degrees: the most a slide came past its phase
};

struct PlayerstepsState
{
    unsigned heard[2]{0u, 0u};
    za::U32  pick{0x51ed2701u};
    double   lastFoot{-1.0};      // vr_gametime: the last sound from a foot
    double   lastOld{-1.0};       // ... of the old trigger's
    double   lastAdjust{-1000.0}; // ... of a small adjustment's
    double   lastPace{-1.0};      // when roomPace was last eased
    float    roomPace{0.f};       // units a second, smoothed
    double   lastVolume{0.0};     // the report's last phase: its mean volume
    bool     armed{false};        // vr_body_step_report has been called: the frames are measured
    double   lastFrame{-1.0};
    double   soundAt[2]{-1.0, -1.0};  // each foot's last sound, until its contact is seen
    float    lastAlong[2]{0.f, 0.f};  // the drawn foot along the walk, from its hip
    bool     coming[2]{false, false}; // ... and it is swinging forward
    int crawlHalf{-1}; // crawl2: the crawl's half (its push) last frame, past vr_footstep_crawl_phase; -1 not crawling
    float          crawlPhase{0.f}; // ... and its cycle
    unsigned       played{0u};      // flatfeel: every step heard (a foot's and the old trigger's), for the tests
    int            slidSilent{0};   // ... touchdowns kept silent mid-slide
    Report         report;
    testkit::Tally tally;
};

seat::PerSeat<PlayerstepsState, seat::Lifetime::Client, seat::Replication::Local> stepsBySeat{"player footsteps"};

[[nodiscard]] bool fromLegs(const SeatCtx& ctx, bool deep)
{
    if (vr_body_walk.value == 0.f || ctx.client().maxclients > 1 || deep)
        return false;
    avatar::Skeleton k;
    return avatar::skeleton(k) && k.legs && avatar::walkState().onFeet;
}

// flatfeel (his note 2026-12-07: "footstep sounds seem to continue playing while sliding"): the slide (vr_slide.hpp:
// flat and headset alike) moves him along the floor fast, and the drawn gait kept stepping under it (its touchdowns are
// counted by speed). Sliding, no step is heard: his slide on the server, or his drawn body in the slide's pose (a
// client of another server, and the pose's ease out of it). The slide's own scrape (vr_slidesound.cpp) and a landing's
// sounds are not steps: unchanged.
[[nodiscard]] bool slidingNow(bool hostedSlide)
{
    if (hostedSlide)
        return true;
    float angle = 0.f, lying = 0.f, sliding = 0.f;
    return avatar::ownPitch(angle, lying, sliding) && sliding > 0.5f;
}

// A walking step's volume at a speed (units a second).
[[nodiscard]] float walkVolume(float pace)
{
    const float span   = za::max(vr_footstep_player_run_speed.value - vr_footstep_player_walk_speed.value, 1.f);
    const float along  = za::clamp((pace - vr_footstep_player_walk_speed.value) / span, 0.f, 1.f);
    const float curved = za::pow(along, za::max(vr_footstep_player_curve.value, 0.1f));
    const float volume = vr_footstep_player_walk_vol.value +
                         (vr_footstep_player_run_vol.value - vr_footstep_player_walk_vol.value) * curved;
    return za::clamp(volume * vr_footstep_player_volume.value, 0.f, 1.f);
}

// A touchdown that is only the body adjusting: a standing step, or the walk's in a slow room move.
[[nodiscard]] bool adjusting(const PlayerstepsState& state, const SeatCtx& ctx, const avatar::WalkState& walk)
{
    const bool stick = za::abs(ctx.client().cmd.forwardmove) > 1.f || za::abs(ctx.client().cmd.sidemove) > 1.f;
    return !walk.walking || (!stick && state.roomPace < vr_footstep_player_room_speed.value);
}

void playStep(const SeatCtx& ctx, PlayerstepsState& state, const avatar::Skeleton& k, int side, float volume)
{
    const float     t   = vrand::xorshift01(state.pick);
    sfx_t*          sfx = cachedStepSfx(za::min(stepSoundCount - 1, static_cast<int>(t * stepSoundCount)));
    const glm::vec3 at  = k.ankle[side] + glm::vec3{0.f, 0.f, soleLift - k.sole[side]};
    vec3_t          org{at.x, at.y, at.z};
    // (World, not the player: the view entity's sounds aren't placed. Any free channel, as the old one's.)
    S_StartSoundPitch(0, 0, sfx, org, volume, stepAtten, physsound::jitterPitch(state.pick));
    goresound::onFootstep(ctx, at);
}

// crawl2 (his words 2026-12-01: "crawling shouldn't make footstep sounds, but sliding sounds synchronized with the
// animation. Also check that VR doesn't make footstep sounds while crawling"): lying down and moving, no steps (none are
// counted lying down: vr_avatar_legs.cpp; the old trigger is silent: oldStepSilent) but a soft slide as each side pushes:
// the crawl's cycle (avatar::GaitNow, VR's too) draws up the left leg (the right hand reaching) at 0, the right at pi; a
// slide vr_footstep_crawl_phase degrees into each half, from that leg, at vr_footstep_crawl_vol (times the steps' volume).
void crawlSlides(PlayerstepsState& state, bool deep, const avatar::Skeleton& k)
{
    const avatar::GaitNow g = avatar::ownGait();
    if (g.crawling < 0.5f || deep)
    {
        state.crawlHalf = -1;
        return;
    }
    const float delay   = za::clamp(vr_footstep_crawl_phase.value, 0.f, 180.f) * (halfTurn / 180.f);
    const float shifted = za::fmod(g.crawlPhase - delay + 2.f * fullTurn, fullTurn);
    const int   half    = shifted < halfTurn ? 0 : 1;
    Report&     r       = state.report;
    if (state.crawlHalf >= 0)
    {
        r.crawlTurns += za::fmod(g.crawlPhase - state.crawlPhase + fullTurn, fullTurn) / halfTurn;
    }
    if (state.crawlHalf >= 0 && half != state.crawlHalf)
    {
        const float volume = za::clamp(vr_footstep_crawl_vol.value * vr_footstep_player_volume.value, 0.f, 1.f);
        if (volume > 0.f)
        {
            const float     t   = vrand::xorshift01(state.pick);
            sfx_t*          sfx = cachedSlideSfx(za::min(slideSoundCount - 1, static_cast<int>(t * slideSoundCount)));
            const glm::vec3 at  = 0.5f * (k.hip[half] + k.ankle[half]);
            vec3_t          org{at.x, at.y, za::min(at.z, k.ankle[half].z + soleLift - k.sole[half])};
            S_StartSoundPitch(0, 0, sfx, org, volume, stepAtten, physsound::jitterPitch(state.pick));
            r.slides[half]++;
            r.slideLate = za::max(r.slideLate, (shifted - static_cast<float>(half) * halfTurn) * (180.f / halfTurn));
        }
    }
    state.crawlHalf  = half;
    state.crawlPhase = g.crawlPhase;
}

// What the report wants of each pose: the time, the ground covered, and when each drawn foot actually comes down (the
// forward end of its swing, seen from where it is drawn against its hip: as vr_footsteps.cpp reads an enemy's), against
// its sound; and how far a foot that should be planted stands off the floor (the stride's ends past the leg's reach).
void playerstepsMeasure(PlayerstepsState& state, float pace, const avatar::Skeleton& k, const avatar::WalkState& walk, double now)
{
    Report&      r  = state.report;
    const double dt = state.lastFrame >= 0.0 ? now - state.lastFrame : 0.0;
    if (dt <= 0.0 && state.lastFrame >= 0.0)
    {
        return;
    }
    state.lastFrame = now;
    r.time += dt;
    r.distance += dt * pace;
    r.strideSum += walk.stride;
    const glm::vec2 across = glm::vec2{-walk.dir.y, walk.dir.x};
    r.apartSum += za::abs(glm::dot(glm::vec2{k.ankle[0] - k.ankle[1]}, across));
    r.frames++;
    for (int side = 0; side < 2; side++)
    {
        const float h       = k.ankle[side].z;
        const float along   = glm::dot(k.ankle[side] - k.hip[side], walk.dir);
        const bool  forward = along > state.lastAlong[side];
        if (state.coming[side] && !forward)
        {
            // The last frame was the foot's last going forward: its contact.
            if (state.soundAt[side] >= 0.0)
            {
                const double err = za::abs(state.soundAt[side] - (now - dt));
                r.errSum += err;
                r.errMost = za::max(r.errMost, err);
                r.errCount++;
                state.soundAt[side] = -1.0;
            }
        }
        state.coming[side]    = forward;
        state.lastAlong[side] = along;
        r.lowest[side]        = za::min(r.lowest[side], h);
        if (walk.walking && walk.planted[side])
        {
            r.plantedMost = za::max(r.plantedMost, (h - r.lowest[side]) / k.m2w);
        }
    }
}

// vr_body_step_report [<label> [legs|louder|quiet|spaced|old]]: the walk since the last call: its rate (counted
// touchdowns, not the formula), stride, how the planted foot slides, each source's sounds, their volumes and how far
// they were from the drawn contact. legs: every touchdown was heard once from its foot, none from the old trigger.
// louder: that, at over twice the last phase's mean volume. quiet: adjustments, none heard. spaced: adjustments heard,
// no closer than their gap. old: the old trigger's alone. `reset`: forgets them, unprinted. `done`: the verdict line,
// `playersteps_test: N passed, M failed`.
void playerstepsReport_f()
{
    auto& state       = stepsBySeat.get(seat::currentCtx({}));
    state.armed       = true;
    const char* label = Cmd_Argc() > 1 ? Cmd_Argv(1) : "";
    if (!ZA_STRCMP(label, "done"))
    {
        state.tally.verdict("playersteps_test");
        return;
    }
    const Report r = state.report;
    state.report   = Report{};
    if (!ZA_STRCMP(label, "reset"))
    {
        return;
    }
    const int    steps  = r.touchdowns[0] + r.touchdowns[1];
    const int    walked = steps - r.standing;
    const double uPerS  = r.time > 0.0 ? r.distance / r.time : 0.0;
    const double m2w    = avatar::legsMetreUnits();
    const double rate   = r.time > 0.0 ? static_cast<double>(walked) / r.time : 0.0;
    const double stride = r.frames > 0 ? r.strideSum / r.frames : 0.0;
    const double volume = r.sounds > 0 ? r.volumeSum / r.sounds : 0.0;
    const double slide  = uPerS > 1.0 ? 100.0 * (1.0 - stride * rate / (uPerS / m2w)) : 0.0;
    Con_Printf(
        "playersteps %s: %.2f s at %.0f u/s (%.2f m/s): L %d R %d, %.2f steps/s, stride %.2f m, planted foot slides "
        "%.0f%%, off the floor %.1f cm, feet apart %.2f m; sounds %d merged %d adjustments %d, volume mean %.3f least %.3f most %.3f, "
        "old played %d silent %d; sound error mean %.1f ms most %.1f ms (%d)\n",
        label,
        r.time,
        uPerS,
        uPerS / m2w,
        r.touchdowns[0],
        r.touchdowns[1],
        rate,
        stride,
        slide,
        r.plantedMost * 100.f,
        r.frames > 0 ? r.apartSum / r.frames / m2w : 0.0,
        r.sounds,
        r.merged,
        r.standing,
        volume,
        r.sounds > 0 ? r.volumeLeast : 0.f,
        r.volumeMost,
        r.oldPlayed,
        r.oldSilent,
        r.errCount > 0 ? 1000.0 * r.errSum / r.errCount : 0.0,
        1000.0 * r.errMost,
        r.errCount);
    const int slides = r.slides[0] + r.slides[1];
    if (slides > 0 || r.crawlTurns > 0.0)
    {
        Con_Printf("playersteps %s: crawl: slides L %d R %d over %.2f pushes of the cycle, the latest %.1f deg past its phase\n",
                   label,
                   r.slides[0],
                   r.slides[1],
                   r.crawlTurns,
                   r.slideLate);
    }
    if (Cmd_Argc() > 2)
    {
        const char* expect = Cmd_Argv(2);
        const bool  heard  = walked >= 4 && r.sounds + r.merged == steps && r.oldPlayed == 0 && r.errCount > 0 &&
                             r.errMost < 0.03;
        // clang-format off
        const bool ok = !ZA_STRCMP(expect, "legs")     ? heard
                        : !ZA_STRCMP(expect, "louder") ? heard && volume > 2.0 * state.lastVolume
                        : !ZA_STRCMP(expect, "quiet")  ? r.standing >= 1 && r.sounds == 0 && r.oldPlayed == 0
                        : !ZA_STRCMP(expect, "silent") ? r.sounds == 0 && r.oldPlayed == 0
                        // crawl2: crawling: no step counted or heard, a slide on every push of the cycle (one either way
                        // for where the window cut it), each side's, within 15 degrees of its phase
                        : !ZA_STRCMP(expect, "crawl") ? steps == 0 && r.sounds == 0 && r.oldPlayed == 0 && slides >= 1 &&
                                                            (r.crawlTurns < 2.0 || (r.slides[0] >= 1 && r.slides[1] >= 1)) &&
                                                            za::abs(slides - r.crawlTurns) <= 1.0 && r.slideLate < 15.f
                        : !ZA_STRCMP(expect, "spaced") ? r.sounds >= 1 && r.sounds * vr_footstep_player_adjust_gap.value <= r.time + vr_footstep_player_adjust_gap.value && r.oldPlayed == 0
                                                    : r.sounds == 0 && r.oldPlayed > 0;
        // clang-format on
        state.tally.check(ok, "playersteps_test", label);
        state.lastVolume = volume;
    }
}

} // namespace

namespace qvr::playersteps
{

void frame(const avatar::Skeleton& k)
{
    const auto ctx               = seat::currentCtx({});
    auto&      state             = stepsBySeat.get(ctx);
    const auto contact           = svstatus::local().active ? localpose::host().avatar.contact(ctx.index()) : Contact{};
    const bool deep              = ctx.client().inwater || contact.deep;
    const bool feet              = fromLegs(ctx, deep);
    const avatar::WalkState walk = avatar::walkState();
    const double            now  = vr_gametime;
    const float             pace = glm::length(glm::vec2{ctx.client().velocity[0], ctx.client().velocity[1]});
    if (now > state.lastPace)
    {
        const float dt = state.lastPace >= 0.0 ? za::min(static_cast<float>(now - state.lastPace), 0.1f) : 0.f;
        state.roomPace += (pace - state.roomPace) * (1.f - za::exp(-dt / roomEase));
        state.lastPace = now;
    }
    const bool adjust = adjusting(state, ctx, walk);
    const bool slid   = slidingNow(contact.sliding);
    for (int side = 0; side < 2; side++)
    {
        if (state.heard[side] == k.steps[side])
        {
            continue;
        }
        state.heard[side] = k.steps[side];
        Report& r         = state.report;
        r.touchdowns[side]++;
        r.standing += adjust ? 1 : 0;
        if (!feet)
        {
            continue;
        }
        if (slid)
        {
            state.slidSilent++;
            continue;
        }
        if (state.lastOld >= 0.0 && now >= state.lastOld && now - state.lastOld < mergeGap)
        {
            r.merged++;
            continue;
        }
        const float volume = adjust
                                 ? za::clamp(vr_footstep_player_adjust_vol.value * vr_footstep_player_volume.value, 0.f, 1.f)
                                 : walkVolume(pace);
        if (volume <= 0.f || (adjust && now - state.lastAdjust < vr_footstep_player_adjust_gap.value))
        {
            continue;
        }
        state.lastAdjust = adjust ? now : state.lastAdjust;
        playStep(ctx, state, k, side, volume);
        r.volumeSum += volume;
        r.volumeLeast       = za::min(r.volumeLeast, volume);
        r.volumeMost        = za::max(r.volumeMost, volume);
        state.lastFoot      = now;
        state.soundAt[side] = now;
        state.played++;
        r.sounds++;
    }
    crawlSlides(state, deep, k);
    if (state.armed)
    {
        playerstepsMeasure(state, pace, k, walk, now);
    }
}

namespace
{
bool recentFoot(const SeatCtx& ctx, double now)
{
    const double at = stepsBySeat.get(ctx).lastFoot;
    return at >= 0.0 && now >= at && now - at < mergeGap;
}
} // namespace
#ifndef QVR_NO_TESTS
bool checkSeatSteps(const SeatCtx& first, const SeatCtx& second)
{
    auto&        a    = stepsBySeat.get(first).lastFoot;
    auto&        b    = stepsBySeat.get(second).lastFoot;
    const double oldA = a, oldB = b;
    a             = 1.;
    b             = -1.;
    const bool ok = recentFoot(first, 1.05) && !recentFoot(second, 1.05) && !recentFoot(first, 1.2) &&
                    !recentFoot(first, 0.5);
    a             = oldA;
    b             = oldB;
    return ok;
}
#endif
// The server owns water, prone and slide suppression. Only merge the local
// foot sound for the matching loopback connection. Remote steps stay independent.
bool localStepImpl(int seatIndex, int ent, bool suppressed)
{
    bool silent = suppressed;
    seat::withLocalSeat(seatIndex,
                        [&](const SeatCtx& ctx)
    {
        if (ctx.viewEntity() != ent)
            return;
        auto&        state = stepsBySeat.get(ctx);
        const double now   = vr_gametime;
        if (suppressed || ctx.client().inwater || fromLegs(ctx, false) || recentFoot(ctx, now))
        {
            ++state.report.oldSilent;
            silent = true;
            return;
        }
        state.lastOld = now;
        ++state.played;
        ++state.report.oldPlayed;
        if (cl_entities && ent > 0 && ent < cl.num_entities)
        {
            const entity_t& pl = cl_entities[ent];
            goresound::onFootstep(ctx, glm::vec3{pl.origin[0], pl.origin[1], pl.origin[2] - 22.f});
        }
    });
    return silent;
}

unsigned heard()
{
    return stepsBySeat.get(seat::currentCtx({})).played;
}

int slidSilent()
{
    return stepsBySeat.get(seat::currentCtx({})).slidSilent;
}

void registerCommands()
{
    Cmd_AddCommand("vr_body_step_report", playerstepsReport_f);
}

} // namespace qvr::playersteps
