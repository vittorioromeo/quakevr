// vr_chainsaw.cpp -- see vr_chainsaw.hpp.

#include "vr_framestep.hpp"
#include "vr_solo.hpp"
#include "vr_player_controls.hpp"
#include "vr_seat_dispatch.hpp"
#include "vr_svstatus.hpp"
#include "q_types.h"
#include "vr_hand.hpp"
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/mat3x3.hpp>
#include <glm/mat4x4.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/matrix.hpp>
#include <glm/trigonometric.hpp>
#include <glm/gtc/constants.hpp>
#include <glm/gtc/quaternion.hpp>
#include "q_limits.h"
#include "q_items.h"
#include "common.h"
#include "mathlib.h"
#include "protocol.h"
#include "cmd.h"
#include "edict.h"
#include "console.h"
#include "render.h"
#include "q_sound.h"
#include "client.h"
#include "modelgen.h"
#include "gl_model.h"
#include "glquake.h"
#include "host.h"
#include "vr_hands.hpp"
#include "vr_modelmetadata.hpp"
#include "vr_geom.hpp"
#include "vr_chainsaw.hpp"
#include "vr_handsource.hpp"
#include "vr_coil.hpp"
#include "cvars/vr_cvars_debug.hpp"
#include "cvars/vr_cvars_misc_c.hpp"
#include "tunables/vr_tunables_chainsaw.hpp"
#include "tunables/vr_tunables_drill.hpp"
#include "vr_drillfx.hpp"
#include "vr_flashlight.hpp"
#include "vr_lighter.hpp"
#include "vr_gfx.hpp"
#include "vr_grip.hpp"
#include "vr_held.hpp"
#include "vr_lines.hpp"
#include "vr_mem.hpp"
#include "vr_particles.hpp"
#include "vr_profile.hpp"
#include "vr_protocol.hpp"
#include "vr_twohand.hpp"
#include "vr_units.hpp"
#include "vr_view.hpp"
#include "vr_weapons.hpp"
#include "vr_audio.hpp"

#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/Memcmp.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Ceil.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/Fmax.hpp"
#include "Zancle/Math/Fmod.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"
#include "vr_api_host.h"


namespace qvr::chainsaw
{
namespace
{

constexpr int         pulledFrame = 9;     // the model's frame without the handle (QC VR_SAW_PULLED_FRAME)
constexpr int         soloFrame   = 10;    // and the handle alone (make_chainsaw.py HANDLE_ONLY): drawn in the fist
constexpr double      grabBlend   = 0.1;   // seconds the handle takes from its seat into the fist's turn as it is taken
constexpr float       reach       = 0.09f; // metres from the handle's middle a fist takes it within
constexpr float       cordLength  = 0.4f;  // metres the cord goes out past the pull's distance: then the hand lets go
constexpr float       rearm     = 0.35f; // the next pull once the hand is back within this share of the pull's distance
constexpr double      pullLatch = 0.15;  // seconds the move says "pulled" (QC reads its edge once a server frame)
constexpr const char* weakPullSound     = "vr/saw_pull_weak.wav"; // (QC precaches it too: loaded with the map)
constexpr double      retractTime       = 0.12;                   // seconds the handle flies back into its seat
constexpr float       handleHalf        = 0.045f;                 // metres, half the T-handle's length (in the fist)
constexpr float       handleRadius      = 0.012f;                 // metres
constexpr int         wpnFlagSawRunning = 4;                      // QC QVR_WPNFLAG_SAW_RUNNING: the engine runs
constexpr int         wpnFlagSawChain   = 8;                      // QC QVR_WPNFLAG_SAW_CHAIN: the chain runs
// The engine's exhaust (model space: the right side of the engine block, ahead of the cord's handle; QC VR_SAW_EXHAUST)
// and the way its smoke leaves it (out to the right, a little up).
constexpr glm::vec3 exhaustPoint{25.f, -9.f, 2.f};
constexpr glm::vec3 exhaustOut{0.f, -1.f, 0.4f};
// The drill's (progs/v_drill.mdl, Misc/quakevr/models_src/drill/README.md): its bent pipe's outlet on the rear block's
// top, smoke going back and up.
constexpr glm::vec3 drillExhaustPoint{8.3f, -2.6f, 14.2f};
constexpr glm::vec3 drillExhaustOut{-1.f, 0.f, 0.3f};
constexpr int       wpnFlagDrillBore = 16384; // vr_drill.cpp: its bit grinds a wall
constexpr float     shakeDegPerMm    = 0.2f;  // the hand's turn as it shakes, degrees a mm of vr_chainsaw_shake
constexpr float     shakeChain       = 1.6f;  // harder with the chain running
constexpr float     weakPullShare    = 0.5f;  // a weak pull's feedback (shake, smoke, sparks) against a good one's
constexpr za::U8    bitOffHolds      = 1; // QC VR_SAWCORD_OFF_HOLDS: the off hand holds the main hand's chainsaw's cord
constexpr za::U8    bitMainHolds     = 2; // VR_SAWCORD_MAIN_HOLDS
constexpr za::U8    bitOffPulled     = 4; // VR_SAWCORD_OFF_PULLED: that cord pulled
constexpr za::U8    bitMainPulled    = 8;

// The handle, read from the model (model space).
struct Handle
{
    const qmodel_t* model{nullptr};
    const void*     data{nullptr}; // its alias header (read again after vr_model_reload)
    bool            valid{false};
    bool            solo{false};   // the model has soloFrame (else the handle in the fist is a plain tube)
    glm::vec3       seat{0.f};     // the handle's middle, seated
    glm::vec3       hole{0.f};     // the cord's hole
    float           barStart{0.f}; // x from which the model's vertices are its bar
};

struct ChainsawState
{
    int       holder{-1};        // the hand holding a cord (the chainsaw is in the other), -1 none
    bool      armed{true};       // a pull may come (the hand came back since the last)
    double    pulledUntil{-1.0}; // the move says "pulled" until then (vr_gametime)
    int       pulledBy{-1};      // which hand pulled
    float     peakSpeed{0.f};    // m/s along the cord, the most in the last frames (a crossing between frames)
    double    retractFrom{-1.0}; // the handle flying back since then (vr_gametime; -1 not)
    int       retractHand{-1};   // the chainsaw's hand it flies back to
    glm::vec3 retractStart{0.f};
    glm::vec3 handlePos{0.f}, handleAxis{0.f, 0.f, 1.f}; // drawn this frame (world)
    bool      drawHandle{false};
    glm::mat3 handleTurn{1.f}; // drawn this frame: the world turn from the handle seated to as drawn
    glm::mat3 heldTurn{1.f};   // the last in the fist (flying back from it)
    double    heldFrom{-1.0};  // the hold began then (vr_gametime): the handle eases from its seat into the fist
    float     handleSign{0.f}; // the handle's x along (+1) or against (-1) the fist's channel (0: not chosen yet)
    glm::vec3 seatWorld[2]{glm::vec3{0.f}, glm::vec3{0.f}}; // each hand's chainsaw's handle seat, as drawn last frame
    bool      sawDrawn[2]{false, false};
    bool      gripTaken[2]{false, false}; // a grip press the cord took (its release is taken too)
    double    smokeTime{-1.0};            // cl.time the exhaust's smoke was last made at (-1: not yet)
    float     smokeDue[2]{0.f, 0.f};      // each hand's chainsaw's puffs due (a share of one carried on)
    double    shakePrinted{-1.0};         // vr_debug_chainsaw's last shake line (vr_gametime)
    double pullKickAt[2]{-1.0, -1.0}; // each hand's chainsaw's last pull's kick (vr_gametime; -1 none): it shakes after it
    float     pullKick[2]{0.f, 0.f}; // how hard (1 a good pull, weakPullShare a weak one)
    glm::vec3 takenAt{0.f};          // the handle as a fist took it (world): a dry cord's where it hung
    glm::mat3 takenTurn{1.f};        // and its turn then
    bool      takenDry{false};       // taken off a dry chainsaw (where it hung, not from its seat)
};

// The cord's hint (vr_chainsaw_cord_hint; Vittorio, 2026-10-19: a player never found that the chainsaw starts by its
// cord): the seated handle of a chainsaw in a hand dangles about its seat, drawn on its own (the saw without it), a
// damped spring the saw's motion swings (the handle lagging behind its seat's changes of speed), swaying a little at rest.
// Until a cord is first pulled (mode 1: the game's player remembers it, QC .vr_saw_cord_pulled), or always (mode 2).
constexpr float dangleOmega   = 2.2f * glm::two_pi<float>(); // the spring's own frequency (2.2 Hz)
constexpr float dangleDamping = 0.15f;                       // its damping ratio: a few swings before it settles
constexpr float dangleCarry   = 0.25f;  // the share of the seat's change of speed the handle lags by (1: a free mass)
constexpr float dangleMost    = 0.02f;  // metres: the most it moves off its seat
constexpr float dangleIdle    = 0.004f; // metres: its sway at rest
constexpr float dangleTilt    = 12.f;   // degrees it rocks at dangleMost (its top the way it moved)
constexpr float dangleJump    = 0.5f;   // metres the seat moved in a frame: a jump (a teleport), no swing
struct Dangle
{
    int       hand{-1};  // the chainsaw's hand its handle dangles on this frame (-1 none)
    glm::vec3 off{0.f};  // the handle's offset from its seat by the swing (world units, across the saw's up)
    glm::vec3 rate{0.f}; // ... its rate (units/s)
    glm::vec3 lastSeat{0.f}, lastSeatVel{0.f};
    double    time{-1.0}; // vr_gametime of the last step (-1: start afresh)
    float     now{0.f};   // cm off its seat this frame (the swing and the sway)
    float     peak{0.f};  // cm, the most since vr_chainsaw_cord_info
};
// A dry chainsaw's cord (oneusecues, ROUND28; his words 2026-12-17: "make the ripcord stay in a fully extended position
// so that it can be grabbed but not pulled, as a further suggestion that there's nothing the player can do"): out of
// fuel and not running, its handle hangs on the cord pulled all the way out (as far as a pull draws it: the seat's
// distance from the hole and vr_chainsaw_pull_distance), a pendulum the saw's motion swings. A fist takes it where it
// hangs; held, a tug past the cord's length is a dry pull (no start: the server plays the one-use weapons' spent tell,
// the game's VR_OneUse_Spent); further, the hand lets go and it hangs again. Fuelled again, it flies back to its seat.
constexpr float dryTug      = 0.05f; // metres past the cord's length the fist goes: a dry pull
constexpr float dryRearm    = 0.02f; // back within this of it: the next dry pull may come
constexpr float dryLetGo    = 0.2f;  // metres past it: the hand lets go
constexpr float hangDamping = 1.2f;  // 1/s, the swing's damping
struct Hang
{
    int       hand{-1}; // the dry chainsaw's hand its handle hangs from (-1 none)
    glm::vec3 pos{0.f}, vel{0.f};
    glm::vec3 lastHole{0.f};
    double    time{-1.0};    // vr_gametime of the last step (-1: start afresh)
    bool      placed{false}; // pos is where a hand let it go (start from there, not from its seat)
    float     length{0.f};   // world units: the cord's length out this frame
};
struct CordDraw
{
    gfx::TubeBatch cord, handle;
    int            sides{0};
    int            builtFrame{-1};
};
struct SawTransient
{
    Handle        handles[2]; // the chainsaw's, the drill's (one in each hand: both used in a frame)
    ChainsawState st;
    Dangle        dangle;
    Hang          hang;
    coil::Cord    cord;
    CordDraw      cordDraw;
};
using Saw = player::State<SawCordState, SawTransient>;
// Managed because the session hint survives the seat's client reset.
seat::PerSeat<Saw, seat::Lifetime::Managed, seat::Replication::Local> saws;
Saw&                                                                  currentSaw()
{
    return saws.get(seat::currentCtx({}));
}


struct Scratch
{
    za::Vector<gfx::TubeRing> rings;
    za::Vector<gfx::TubeRing> handleRings;
    auto                      members()
    {
        return qvr::mem::list(rings, handleRings);
    }
};
mem::Scratch<Scratch> chainsawScratch{"chainsaw"};

[[nodiscard]] bool isChainsaw(const qmodel_t* m)
{
    return m && (modelmeta::is(m, modelmeta::Id::VChainsaw) || modelmeta::is(m, modelmeta::Id::VDrill));
}

[[nodiscard]] bool isDrill(const qmodel_t* m)
{
    return m && modelmeta::is(m, modelmeta::Id::VDrill);
}

// The handle from the model: its vertices moving between frames 0 and 9.
const Handle& handleOf(const qmodel_t* model)
{
    auto&       handle = currentSaw().handles[isDrill(model) ? 1 : 0];
    const auto* hdr    = model && model->type == mod_alias
                             ? static_cast<const aliashdr_t*>(Mod_Extradata(const_cast<qmodel_t*>(model)))
                             : nullptr;
    if (handle.model == model && handle.data == hdr)
    {
        return handle;
    }
    handle       = Handle{};
    handle.model = model;
    handle.data  = hdr;
    if (!hdr || hdr->poseverttype != aliashdr_t::PV_QUAKE1 || hdr->numframes <= pulledFrame)
    {
        Con_DPrintf("chainsaw: %s has no pulled frame: no cord\n", model ? model->name : "(none)");
        return handle;
    }
    const auto*       base   = reinterpret_cast<const trivertx_t*>(reinterpret_cast<const byte*>(hdr) + hdr->vertexes);
    const trivertx_t* seated = base + static_cast<za::SizeT>(hdr->frames[0].firstpose) * hdr->numverts;
    const trivertx_t* pulled = base + static_cast<za::SizeT>(hdr->frames[pulledFrame].firstpose) * hdr->numverts;
    const auto        at     = [&](const trivertx_t& t)
    {
        return glm::vec3{t.v[0] * hdr->scale[0] + hdr->scale_origin[0],
                         t.v[1] * hdr->scale[1] + hdr->scale_origin[1],
                         t.v[2] * hdr->scale[2] + hdr->scale_origin[2]};
    };
    glm::vec3 seat{0.f}, hole{0.f};
    int       n  = 0;
    float     lo = 1e9f, hi = -1e9f;
    for (int v = 0; v < hdr->numverts; v++)
    {
        const glm::vec3 a = at(seated[v]);
        lo                = za::min(lo, a.x);
        hi                = za::max(hi, a.x);
        if (ZA_MEMCMP(seated[v].v, pulled[v].v, 3) != 0)
        {
            seat += a;
            hole += at(pulled[v]);
            n++;
        }
    }
    if (n == 0)
    {
        return handle;
    }
    handle.valid    = true;
    handle.solo     = hdr->numframes > soloFrame;
    handle.seat     = seat / static_cast<float>(n);
    handle.hole     = hole / static_cast<float>(n);
    handle.barStart = lo + (hi - lo) * 0.58f; // (make_chainsaw.py: the bar out of the engine block)
    Con_DPrintf("chainsaw: %s: the cord's handle (%d vertices) at %.2f %.2f %.2f, its hole at %.2f %.2f %.2f\n",
                model->name,
                n,
                handle.seat.x,
                handle.seat.y,
                handle.seat.z,
                handle.hole.x,
                handle.hole.y,
                handle.hole.z);
    return handle;
}

// The chainsaw drawn in `hand` this frame, or null.
[[nodiscard]] const view::ViewEntity* sawIn(int hand)
{
    const view::ViewEntity* ve = view::heldWeapon(hand);
    return ve && isChainsaw(ve->ent.model) ? ve : nullptr;
}

// The server's weapon flags of `hand`'s weapon (QVR_WPNFLAG_*).
[[nodiscard]] int flagsOf(int hand)
{
    return cl.stats[hand == HAND_MAIN ? protocol::STAT_QVR_WEAPONFLAGS : protocol::STAT_QVR_WEAPONFLAGS2];
}

// The fuel in `hand`'s chainsaw (QC keeps it in the weapon's clip, a fraction of a percent too).
[[nodiscard]] float fuelOf(int hand)
{
    const int stat = hand == HAND_MAIN ? protocol::STAT_QVR_WEAPONCLIP : protocol::STAT_QVR_WEAPONCLIP2;
    return za::max(cl.statsf[stat], static_cast<float>(cl.stats[stat]));
}

// `hand`'s chainsaw out of fuel and not running: its cord hangs out, nothing to pull (Hang).
[[nodiscard]] bool dry(int hand)
{
    return !(flagsOf(hand) & wpnFlagSawRunning) && fuelOf(hand) <= 0.f;
}

// The exhaust of the chainsaw drawn as `ve` (world) and the way its smoke leaves it (a unit vector).
void exhaustOf(const view::ViewEntity& ve, glm::vec3& at, glm::vec3& dir)
{
    const bool      drill = isDrill(ve.ent.model);
    const glm::vec3 point = drill ? drillExhaustPoint : exhaustPoint;
    at                    = view::modelPoint(ve, point);
    const glm::vec3 out   = view::modelPoint(ve, point + (drill ? drillExhaustOut : exhaustOut)) - at;
    const float     len   = glm::length(out);
    dir                   = len > 1e-4f ? out / len : glm::vec3{0.f, 0.f, 1.f};
}

// An engine's buzz on one axis (-1..1): three fast sines, out of step on each axis and hand (a running engine's
// vibration, not a tired arm's slow tremor: vr_fatigue.cpp).
[[nodiscard]] float buzz(float t, int hand, int axis)
{
    constexpr float freq[3]{19.f, 29.f, 43.f};
    constexpr float share[3]{0.5f, 0.3f, 0.2f};
    float           n = 0.f;
    for (int k = 0; k < 3; k++)
    {
        const float f     = freq[k] * (1.f + 0.047f * static_cast<float>(axis) + 0.089f * static_cast<float>(hand));
        const float phase = 1.7f * static_cast<float>(hand) + 2.3f * static_cast<float>(axis) +
                            0.9f * static_cast<float>(k);
        n += share[k] * za::sin(glm::two_pi<float>() * f * t + phase);
    }
    return n;
}

// The running chainsaws' exhaust smoke in the hands (vr_chainsaw_smoke puffs a second), once a frame; the one lying
// running is the server's (QC VR_Saw_PropThink: Preset::ChainsawSmoke).
void smokeFrame()
{
    auto&        st  = currentSaw().st;
    const double now = cl.time;
    const float  dt  = st.smokeTime < 0.0 ? 0.f : static_cast<float>(za::clamp(now - st.smokeTime, 0.0, 0.1));
    st.smokeTime     = now;
    const float rate = za::max(0.f, vr_chainsaw_smoke.value);
    for (int h = 0; h < 2; h++)
    {
        const view::ViewEntity* ve = st.sawDrawn[h] && (flagsOf(h) & wpnFlagSawRunning) ? sawIn(h) : nullptr;
        if (!ve || rate <= 0.f)
        {
            st.smokeDue[h] = 0.f;
            continue;
        }
        st.smokeDue[h] += rate * dt;
        const int n = static_cast<int>(st.smokeDue[h]);
        if (n <= 0)
        {
            continue;
        }
        st.smokeDue[h] -= static_cast<float>(n);
        glm::vec3 at, dir;
        exhaustOf(*ve, at, dir);
        particles::chainsawSmoke(at, dir, n);
        if (vr_debug_chainsaw.value)
        {
            Con_Printf("chainsaw: %s hand's exhaust: %d puff(s) at %.1f %.1f %.1f\n",
                       h == HAND_MAIN ? "main" : "off",
                       n,
                       at.x,
                       at.y,
                       at.z);
        }
    }
}

// A pull of the cord of `sawHand`'s chainsaw (`share` 1 a good pull, weakPullShare a weak one; NOTES.md
// vrfiringrange_2026-10-01_22-54-54): not running, with fuel, the engine turns over: the hand shakes a moment
// (vr_chainsaw_pull_shake, in shake), a puff of exhaust smoke (vr_chainsaw_pull_smoke) and a few sparks
// (vr_chainsaw_pull_sparks, a casing's: particles::shellEject). Running or with an empty tank, nothing (the sound only).
void pullFeedback(int sawHand, float share)
{
    auto&                   st   = currentSaw().st;
    const view::ViewEntity* ve   = sawIn(sawHand);
    const float             fuel = fuelOf(sawHand);
    if (!ve || (flagsOf(sawHand) & wpnFlagSawRunning) || fuel <= 0.f)
    {
        if (vr_debug_chainsaw.value)
        {
            Con_Printf("chainsaw: %s hand's pull: no feedback (%s)\n",
                       sawHand == HAND_MAIN ? "main" : "off",
                       !ve           ? "not drawn"
                       : fuel <= 0.f ? "no fuel"
                                     : "running");
        }
        return;
    }
    st.pullKickAt[sawHand] = vr_gametime;
    st.pullKick[sawHand]   = share;
    glm::vec3 at, dir;
    exhaustOf(*ve, at, dir);
    const int puffs  = static_cast<int>(za::ceil(za::max(0.f, vr_chainsaw_pull_smoke.value) * share));
    const int sparks = static_cast<int>(za::ceil(za::max(0.f, vr_chainsaw_pull_sparks.value) * share));
    particles::chainsawSmoke(at, dir, puffs);
    if (sparks > 0)
    {
        particles::shellEject(at, dir, 0.f, sparks); // no smoke of its own: only its sparks
    }
    if (vr_debug_chainsaw.value)
    {
        Con_Printf("chainsaw: %s hand's pull feedback: %.2f, fuel %.1f, %d puff(s), %d spark(s)\n",
                   sawHand == HAND_MAIN ? "main" : "off",
                   share,
                   fuel,
                   puffs,
                   sparks);
    }
}

// The shake left of `hand`'s chainsaw's last pull (mm, dying out over vr_chainsaw_pull_shake_time), 0 none.
[[nodiscard]] float pullShakeMm(int hand)
{
    auto&       st    = currentSaw().st;
    const float time  = vr_chainsaw_pull_shake_time.value;
    const float since = static_cast<float>(vr_gametime - st.pullKickAt[hand]);
    if (st.pullKickAt[hand] < 0.0 || time <= 0.f || since < 0.f || since >= time)
    {
        return 0.f;
    }
    const float left = 1.f - since / time;
    return za::max(0.f, vr_chainsaw_pull_shake.value) * st.pullKick[hand] * left * left;
}

// Where a fist closes (its grip channel's middle, world) and the channel's direction.
void fistOf(const hands::State& s, int hand, glm::vec3& point, glm::vec3& dir)
{
    const grip::HandFrame f    = grip::handFrame(hand, hand == HAND_OFF, true);
    const glm::mat3       axes = held::axesFromAngles(&s.rot[hand][0], true);
    point                      = s.pos[hand] + axes * f.channelPoint;
    dir                        = glm::normalize(axes * f.channelDir);
}

// A right-handed frame from its x and (roughly) its z.
[[nodiscard]] glm::mat3 frameOf(const glm::vec3& x, const glm::vec3& zHint)
{
    glm::vec3 z = zHint - x * glm::dot(zHint, x);
    if (glm::length(z) < 1e-4f)
    {
        z = za::fabs(x.z) < 0.9f ? glm::vec3{0.f, 0.f, 1.f} : glm::vec3{1.f, 0.f, 0.f};
        z = z - x * glm::dot(z, x);
    }
    z = glm::normalize(z);
    return glm::mat3{x, glm::cross(z, x), z};
}

[[nodiscard]] glm::mat3 slerpTurn(const glm::mat3& a, const glm::mat3& b, float t)
{
    return glm::mat3_cast(glm::slerp(glm::quat_cast(a), glm::quat_cast(b), t));
}

[[nodiscard]] float metres(float m)
{
    return m * units::metresToUnits();
}

void letGo(int sawHand, const glm::vec3& from)
{
    auto& ownerSaw = currentSaw();
    auto& st       = ownerSaw.st;
    st.holder      = -1;
    st.armed       = true;
    st.peakSpeed   = 0.f;
    if (st.sawDrawn[sawHand] && dry(sawHand))
    {
        // A dry cord: it hangs on from where the hand let it go (Hang).
        auto& hang  = ownerSaw.hang;
        hang.hand   = sawHand;
        hang.pos    = from;
        hang.vel    = glm::vec3{0.f};
        hang.time   = -1.0;
        hang.placed = true;
        return;
    }
    st.retractFrom  = vr_gametime;
    st.retractHand  = sawHand;
    st.retractStart = from;
}

void debugLog(const char* what, int hand, float ext, float speed)
{
    if (vr_debug_chainsaw.value)
    {
        Con_Printf("chainsaw cord (%s hand): %s, out %.1f cm, %.2f m/s along it\n",
                   hand == HAND_MAIN ? "main" : "off",
                   what,
                   ext / units::metresToUnits() * 100.f,
                   speed);
    }
}

// The player snapshot includes the hint in every mode. Solo also carries it across levels in parm50.
bool pulledOnce()
{
    const auto ctx = seat::currentCtx({});
    unsigned   pulled;
    return solo::session().read(ctx.index(), solo::Gear::SawCord, pulled) ? pulled != 0 : saws.get(ctx).pulledHere;
}
void setPulled(bool pulled)
{
    const auto ctx           = seat::currentCtx({});
    saws.get(ctx).pulledHere = pulled;
    solo::session().write(ctx.index(), solo::Gear::SawCord, pulled);
}

// A dry cord's length out (world units): the handle's seat from the hole and a whole pull's distance.
[[nodiscard]] float dryLength(int sawHand, const glm::vec3& hole)
{
    const auto& st = currentSaw().st;
    return glm::distance(st.seatWorld[sawHand], hole) + metres(za::fmax(1.f, vr_chainsaw_pull_distance.value) * 0.01f);
}

// The handle's turn from seated to drawn with its underside to the hole (its top away along `up`), its x as near its
// seated x as that allows.
[[nodiscard]] glm::mat3 hangTurn(const view::ViewEntity& ve, const Handle& handle, const glm::vec3& seat, const glm::vec3& up)
{
    const glm::vec3 xs = glm::normalize(view::modelPoint(ve, handle.seat + glm::vec3{1.f, 0.f, 0.f}) - seat);
    const glm::vec3 zs = view::modelPoint(ve, handle.seat + glm::vec3{0.f, 0.f, 1.f}) - seat;
    glm::vec3       x  = xs - up * glm::dot(xs, up);
    x = glm::length(x) > 1e-4f ? glm::normalize(x) : glm::normalize(glm::cross(up, glm::vec3{0.f, 1.f, 0.f}));
    return frameOf(x, up) * glm::transpose(frameOf(xs, zs));
}

// The dry cord this frame (Hang): no cord held nor flying back, a chainsaw drawn dry: the hand whose chainsaw's handle
// hangs (-1 none), its handle placed (st.handlePos, st.handleTurn, st.drawHandle). Fuelled again, the handle starts
// flying back to its seat from where it hung.
int hangStep()
{
    auto& ownerSaw = currentSaw();
    auto& st       = ownerSaw.st;
    auto& hang     = ownerSaw.hang;
    if (st.holder >= 0 || st.retractHand >= 0)
    {
        return -1;
    }
    int hand = -1;
    if (hang.hand >= 0 && st.sawDrawn[hang.hand] && dry(hang.hand))
    {
        hand = hang.hand;
    }
    else if (st.sawDrawn[HAND_MAIN] && dry(HAND_MAIN))
    {
        hand = HAND_MAIN;
    }
    else if (st.sawDrawn[HAND_OFF] && dry(HAND_OFF))
    {
        hand = HAND_OFF;
    }
    if (hand < 0)
    {
        if (hang.hand >= 0 && st.sawDrawn[hang.hand] && hang.time >= 0.0)
        {
            st.retractFrom  = vr_gametime; // (fuelled again)
            st.retractHand  = hang.hand;
            st.retractStart = hang.pos;
        }
        hang.hand   = -1;
        hang.time   = -1.0;
        hang.placed = false;
        return st.retractHand;
    }
    const view::ViewEntity* ve     = sawIn(hand);
    const Handle&           handle = handleOf(ve->ent.model);
    const glm::vec3         hole   = view::modelPoint(*ve, handle.hole);
    const float             len    = dryLength(hand, hole);
    const double            now    = vr_gametime;
    const glm::vec3         down{0.f, 0.f, -1.f};
    const bool jumped = hang.hand == hand && hang.time >= 0.0 && glm::distance(hole, hang.lastHole) > metres(dangleJump);
    if (hang.hand != hand || hang.time < 0.0 || now < hang.time || jumped)
    {
        if (jumped || (!hang.placed && hang.hand == hand))
        {
            hang.pos = hole + down * len;
        }
        else if (!hang.placed)
        {
            hang.pos = st.seatWorld[hand]; // (it falls out of its seat to the cord's length)
        }
        hang.vel    = glm::vec3{0.f};
        hang.placed = false;
    }
    else if (const float dt = static_cast<float>(za::min(now - hang.time, 0.05)); dt > 0.f)
    {
        const glm::vec3 gravity = down * metres(9.81f);
        const int       n       = za::clamp(static_cast<int>(za::ceil(dt * 240.f)), 1, 12);
        const float     h       = dt / static_cast<float>(n);
        for (int i = 0; i < n; i++)
        {
            hang.vel += gravity * h;
            hang.vel *= za::max(0.f, 1.f - hangDamping * h);
            hang.pos += hang.vel * h;
            // The cord: no farther from the hole than its length (the hole moving through the frame).
            const glm::vec3 at  = glm::mix(hang.lastHole, hole, static_cast<float>(i + 1) / static_cast<float>(n));
            const glm::vec3 off = hang.pos - at;
            if (const float l = glm::length(off); l > len)
            {
                const glm::vec3 out = off / l;
                hang.pos            = at + out * len;
                hang.vel -= out * za::max(0.f, glm::dot(hang.vel, out));
            }
        }
    }
    hang.hand           = hand;
    hang.time           = now;
    hang.lastHole       = hole;
    hang.length         = len;
    const glm::vec3 off = hang.pos - hole;
    const glm::vec3 up  = glm::length(off) > 1e-3f ? off / glm::length(off) : down;
    st.handlePos        = hang.pos;
    st.handleAxis = glm::normalize(view::modelPoint(*ve, handle.seat + glm::vec3{1.f, 0.f, 0.f}) - st.seatWorld[hand]);
    st.handleTurn = st.heldTurn = hangTurn(*ve, handle, st.seatWorld[hand], up);
    st.drawHandle               = true;
    return hand;
}

// The cord's hint this frame (no cord held nor flying back): the hand whose chainsaw's handle dangles (-1 none), its
// handle placed (st.handlePos, st.handleTurn, st.drawHandle).
int dangleStep()
{
    auto&       ownerSaw = currentSaw();
    auto&       st       = ownerSaw.st;
    auto&       dangle   = ownerSaw.dangle;
    const float mode     = vr_chainsaw_cord_hint.value;
    int         hand     = -1;
    if (mode >= 1.f && vr_chainsaw_model_handle.value)
    {
        hand = st.sawDrawn[HAND_MAIN] ? HAND_MAIN : st.sawDrawn[HAND_OFF] ? HAND_OFF : -1;
    }
    const view::ViewEntity* ve = hand >= 0 ? sawIn(hand) : nullptr;
    // (the motor running, nothing to pull: the handle sits in its seat; drillfeel: started by its key, never by a pull,
    // as flat play does, the dangling handle's frame kept the drill's bit from ever turning)
    if (!ve || !handleOf(ve->ent.model).solo || (flagsOf(hand) & wpnFlagSawRunning) || (mode < 2.f && pulledOnce()))
    {
        dangle.hand = -1;
        dangle.time = -1.0;
        dangle.now  = 0.f;
        return -1;
    }
    const Handle&   handle = handleOf(ve->ent.model);
    const glm::vec3 seat   = st.seatWorld[hand];
    const glm::vec3 xs     = glm::normalize(view::modelPoint(*ve, handle.seat + glm::vec3{1.f, 0.f, 0.f}) - seat);
    const glm::vec3 up     = glm::normalize(view::modelPoint(*ve, handle.seat + glm::vec3{0.f, 0.f, 1.f}) - seat);
    const double    now    = vr_gametime;
    const float     most   = metres(dangleMost);
    const auto      flat   = [&up](const glm::vec3& v) { return v - up * glm::dot(v, up); };
    if (dangle.time < 0.0 || hand != dangle.hand || now < dangle.time ||
        glm::distance(seat, dangle.lastSeat) > metres(dangleJump))
    {
        dangle.off = dangle.rate = dangle.lastSeatVel = glm::vec3{0.f};
        dangle.lastSeat                               = seat;
    }
    else if (const float dt = static_cast<float>(za::min(now - dangle.time, 0.05)); dt > 0.f)
    {
        const glm::vec3 seatVel = (seat - dangle.lastSeat) / dt;
        dangle.rate -= flat(seatVel - dangle.lastSeatVel) * dangleCarry; // (the handle lags behind)
        const int   n = za::clamp(static_cast<int>(za::ceil(dt * 240.f)), 1, 12);
        const float h = dt / static_cast<float>(n);
        for (int i = 0; i < n; i++)
        {
            const glm::vec3 acc = -(dangleOmega * dangleOmega) * dangle.off -
                                  (2.f * dangleDamping * dangleOmega) * dangle.rate;
            dangle.rate += acc * h;
            dangle.off += dangle.rate * h;
        }
        dangle.off  = flat(dangle.off);
        dangle.rate = flat(dangle.rate);
        if (const float l = glm::length(dangle.off); l > most)
        {
            const glm::vec3 out = dangle.off / l;
            dangle.off          = out * most;
            dangle.rate -= out * za::max(0.f, glm::dot(dangle.rate, out));
        }
        dangle.lastSeat    = seat;
        dangle.lastSeatVel = seatVel;
    }
    dangle.time = now;
    dangle.hand = hand;

    // At rest, a slow sway (two out-of-step sines across the saw's up).
    const float     t      = static_cast<float>(za::fmod(now, 1000.0));
    const glm::vec3 across = glm::normalize(glm::cross(up, xs));
    glm::vec3       total  = dangle.off +
                             metres(dangleIdle) * (xs * za::sin(glm::two_pi<float>() * 0.9f * t) +
                                                   across * (0.6f * za::sin(glm::two_pi<float>() * 0.63f * t + 1.1f)));
    if (const float l = glm::length(total); l > most)
    {
        total *= most / l;
    }
    const float l        = glm::length(total);
    dangle.now           = l / units::metresToUnits() * 100.f;
    dangle.peak          = za::max(dangle.peak, dangle.now);
    st.handlePos         = seat + total;
    st.handleAxis        = xs;
    const glm::vec3 axis = glm::cross(up, total);
    st.handleTurn = glm::length(axis) > 1e-6f
                        ? glm::mat3_cast(glm::angleAxis(glm::radians(dangleTilt * l / most), glm::normalize(axis)))
                        : glm::mat3{1.f};
    st.drawHandle = true;
    return hand;
}

// vr_chainsaw_cord_info: the cord's hint's state.
void cordInfo_f()
{
    auto& dangle = currentSaw().dangle;
    Con_Printf(
        "chainsaw cord hint: %s; a cord %s pulled yet (%s); dangling on %s, %.2f cm off its seat now, the most %.2f cm "
        "since the last\n",
        vr_chainsaw_cord_hint.value >= 2.f   ? "always"
        : vr_chainsaw_cord_hint.value >= 1.f ? "until the first pull"
                                             : "off",
        pulledOnce() ? "was" : "was not",
        svstatus::local().singlePlayer() ? "the game's" : "this session's",
        dangle.hand < 0            ? "no hand"
        : dangle.hand == HAND_MAIN ? "the main hand"
                                   : "the off hand",
        dangle.now,
        dangle.peak);
    dangle.peak = 0.f;
    // The dry cord (Hang): its handle's distance from the cord's hole against the cord's length (the test reads it).
    const auto& ownerSaw = currentSaw();
    const auto& hang     = ownerSaw.hang;
    const auto& st       = ownerSaw.st;
    if (hang.hand >= 0 && hang.time >= 0.0 && st.sawDrawn[hang.hand])
    {
        const view::ViewEntity& ve   = *sawIn(hang.hand);
        const glm::vec3         hole = view::modelPoint(ve, handleOf(ve.ent.model).hole);
        const glm::vec3         at   = st.holder >= 0 ? st.handlePos : hang.pos; // (held: in the fist)
        Con_Printf(
            "chainsaw dry cord: hangs on the %s hand's chainsaw, %.1f cm from the hole, its length %.1f cm, %.1f cm "
            "under it%s\n",
            hang.hand == HAND_MAIN ? "main" : "off",
            glm::distance(at, hole) / units::metresToUnits() * 100.f,
            hang.length / units::metresToUnits() * 100.f,
            (hole.z - at.z) / units::metresToUnits() * 100.f,
            st.holder >= 0 ? " (held)" : "");
    }
    else
    {
        Con_Printf("chainsaw dry cord: none hanging%s\n", st.holder >= 0 ? " (a cord held)" : "");
    }
}

// vr_chainsaw_cord_pulled 0|1: as if a cord had been pulled (1) or never (0).
void cordPulled_f()
{
    if (Cmd_Argc() < 2)
    {
        Con_Printf("vr_chainsaw_cord_pulled 0|1: %d\n", pulledOnce() ? 1 : 0);
        return;
    }
    setPulled(Q_atoi(Cmd_Argv(1)) != 0);
    Con_Printf("vr_chainsaw_cord_pulled: %d\n", pulledOnce() ? 1 : 0);
}

// vr_chainsaw_fit: where the main hand's fist is in the chainsaw's model space (placing the model's grip there).
void fit_f()
{
    auto&               st = currentSaw().st;
    const hands::State& s  = hands::current();
    view::WeaponFrame   wf;
    if (!s.valid || !view::weaponFrame(s, HAND_MAIN, wf) || !isChainsaw(wf.model))
    {
        Con_Printf("vr_chainsaw_fit: hold the chainsaw in the main hand\n");
        return;
    }
    glm::vec3 p, d;
    fistOf(s, HAND_MAIN, p, d);
    const glm::mat4 inv = glm::inverse(wf.modelToWorld);
    const glm::vec3 pm{inv * glm::vec4{p, 1.f}};
    const glm::vec3 dm = glm::normalize(glm::vec3{inv * glm::vec4{d, 0.f}});
    const glm::vec3 fm{inv * glm::vec4{wf.fist, 1.f}};
    glm::vec3       fwd, right, up;
    hands::angleVectors(s.rot[HAND_MAIN], fwd, right, up);
    const glm::vec3 am = glm::normalize(glm::vec3{inv * glm::vec4{fwd, 0.f}});
    Con_Printf(
        "vr_chainsaw_fit: fist channel at %.2f %.2f %.2f along %.3f %.3f %.3f (model); drawn fist %.2f %.2f %.2f; aim "
        "%.3f %.3f %.3f\n",
        pm.x,
        pm.y,
        pm.z,
        dm.x,
        dm.y,
        dm.z,
        fm.x,
        fm.y,
        fm.z,
        am.x,
        am.y,
        am.z);
    // Where the off hand's fist must go to take the cord (the mock's vr_mock_hand: metres right, up, back of the view's yaw).
    if (st.sawDrawn[HAND_MAIN])
    {
        glm::vec3 op, od;
        fistOf(s, HAND_OFF, op, od);
        hands::angleVectors(glm::vec3{0.f, cl.viewangles[YAW], 0.f}, fwd, right, up);
        const auto&     hang = currentSaw().hang; // (a dry cord: where it hangs)
        const glm::vec3 at   = hang.hand == HAND_MAIN && hang.time >= 0.0 ? hang.pos : st.seatWorld[HAND_MAIN];
        const glm::vec3 d    = (at - op) / units::metresToUnits();
        Con_Printf("vr_chainsaw_fit: the cord's handle from the off hand's fist: right %.3f up %.3f back %.3f m\n",
                   glm::dot(d, right),
                   glm::dot(d, up),
                   -glm::dot(d, fwd));
        // Its hotspots (two, on the front handle's loop).
        int count = 0;
        for (int i = 0; i < weapons::maxHotspots; i++)
        {
            if (const view::WeaponHotspot h = view::weaponHotspot(HAND_MAIN, i); h.type)
            {
                count++;
                const glm::vec3 e = (h.pos - op) / units::metresToUnits();
                Con_Printf("vr_chainsaw_fit: hotspot %d (type %d) from the off hand's fist: right %.3f up %.3f back %.3f m\n",
                           i + 1,
                           h.type,
                           glm::dot(e, right),
                           glm::dot(e, up),
                           -glm::dot(e, fwd));
            }
        }
        Con_Printf("vr_chainsaw_fit: %d hotspots\n", count);
    }
}

} // namespace

SawCordState SawCordState::capture()
{
    auto saved       = currentSaw().persistent();
    saved.pulledHere = pulledOnce();
    return saved;
}

void SawCordState::apply() const
{
    currentSaw().persistent() = *this;
    setPulled(pulledHere);
}

void init()
{
    Cmd_AddCommand("vr_chainsaw_fit", fit_f);
    Cmd_AddCommand("vr_chainsaw_cord_info", cordInfo_f);
    Cmd_AddCommand("vr_chainsaw_cord_pulled", cordPulled_f);
}

static void reset(const SeatCtx& ctx)
{
    auto& ownerSaw      = saws.get(ctx);
    auto& st            = ownerSaw.st;
    auto& dangle        = ownerSaw.dangle;
    auto& cord          = ownerSaw.cord;
    auto& cordDraw      = ownerSaw.cordDraw;
    st                  = ChainsawState{};
    dangle              = Dangle{};
    ownerSaw.hang       = Hang{};
    ownerSaw.handles[0] = ownerSaw.handles[1] = Handle{}; // (keyed by a model: a new map may load it elsewhere)
    cord.hide();
    cordDraw = {};
}

namespace
{
// Forgotten when the client's state is cleared (vr_mem.hpp's resets): the chainsaw (its handle keyed by a model a new
// map may load elsewhere).
mem::Reset chainsawClientStateReset{"chainsaw", mem::ResetEvent::ClientState, mem::ResetPhase::State, &reset};
} // namespace

bool holds(int hand)
{
    auto& st = currentSaw().st;
    return st.holder == hand;
}

za::U8 moveBits()
{
    auto&     st     = currentSaw().st;
    za::U8    bits   = 0;
    const int holder = st.holder >= 0 ? st.holder : st.retractFrom >= 0.0 ? 1 - st.retractHand : -1;
    if (holder == HAND_OFF)
    {
        bits |= bitOffHolds;
    }
    else if (holder == HAND_MAIN)
    {
        bits |= bitMainHolds;
    }
    if (vr_gametime < st.pulledUntil)
    {
        bits |= st.pulledBy == HAND_OFF ? bitOffPulled : bitMainPulled;
    }
    return bits;
}

float sinkDepth(int hand, const qmodel_t* model)
{
    if (!isChainsaw(model) || hand < 0 || hand > 1)
    {
        return 0.f;
    }
    const int flags = cl.stats[hand == HAND_MAIN ? protocol::STAT_QVR_WEAPONFLAGS : protocol::STAT_QVR_WEAPONFLAGS2];
    return (flags & wpnFlagSawChain) ? za::fmax(0.f, vr_chainsaw_overlap.value) * 0.01f * units::metresToUnits() : 0.f;
}

float barStart(const qmodel_t* model)
{
    return isChainsaw(model) ? handleOf(model).barStart : 1e9f;
}

bool grip(int hand, bool pressed)
{
    auto& st = currentSaw().st;
    if (hand < 0 || hand > 1)
    {
        return false;
    }
    if (!pressed)
    {
        const bool taken   = st.gripTaken[hand];
        st.gripTaken[hand] = false;
        if (st.holder == hand)
        {
            letGo(1 - hand, st.handlePos);
            debugLog("let go", hand, 0.f, 0.f);
        }
        return taken;
    }
    // An empty hand at the handle of the chainsaw in the other.
    const int           sawHand = 1 - hand;
    const hands::State& s       = hands::current();
    if (!s.valid || st.holder >= 0 || !st.sawDrawn[sawHand] || !held::handEmpty(hand) || flashlight::holds(hand) ||
        lighter::held(hand) || held::heldEntity(hand) != 0 || cl.stats[STAT_HEALTH] <= 0)
    {
        return false;
    }
    glm::vec3 p, d;
    fistOf(s, hand, p, d);
    const auto&     hang    = currentSaw().hang;
    const bool      hanging = hang.hand == sawHand && hang.time >= 0.0 && st.drawHandle; // (a dry cord: where it hangs)
    const glm::vec3 at      = hanging ? hang.pos : st.seatWorld[sawHand];
    const float     dist    = glm::distance(p, at);
    if (vr_debug_chainsaw.value)
    {
        Con_Printf("chainsaw cord (%s hand): grip %.1f cm from the handle (reach %.0f)\n",
                   hand == HAND_MAIN ? "main" : "off",
                   dist / units::metresToUnits() * 100.f,
                   reach * 100.f);
    }
    if (dist > metres(reach))
    {
        return false;
    }
    st.holder          = hand;
    st.armed           = true;
    st.peakSpeed       = 0.f;
    st.retractFrom     = -1.0;
    st.heldFrom        = vr_gametime;
    st.handleSign      = 0.f;
    st.gripTaken[hand] = true;
    st.takenDry        = hanging;
    st.takenAt         = at;
    st.takenTurn       = hanging ? st.handleTurn : glm::mat3{1.f};
    debugLog(hanging ? "taken where it hangs (dry)" : "taken", hand, 0.f, 0.f);
    return true;
}

void shake(int hand, glm::vec3& pos, glm::vec3& angles)
{
    auto& st = currentSaw().st;
    pos      = glm::vec3{0.f};
    angles   = glm::vec3{0.f};
    if (hand < 0 || hand > 1 || !sawIn(hand) || cl.stats[STAT_HEALTH] <= 0)
    {
        return;
    }
    // Steadied by the other hand, less (not still).
    const float two = za::clamp(twohand::transition(hand), 0.f, 1.f);
    float       mm  = 0.f;
    if (flagsOf(hand) & wpnFlagSawRunning)
    {
        mm = za::max(0.f, vr_chainsaw_shake.value) * (1.f - two) + za::max(0.f, vr_chainsaw_shake_2h.value) * two;
        if (flagsOf(hand) & wpnFlagSawChain)
        {
            mm *= shakeChain;
        }
        if ((flagsOf(hand) & wpnFlagDrillBore) && isDrill(sawIn(hand)->ent.model))
        {
            mm *= za::max(0.f, vr_drill_bore_shake.value); // its bit grinding a wall
        }
    }
    // A pull's kick (it may just have caught: the stronger).
    mm = za::max(mm, pullShakeMm(hand));
    // The drill's bit biting a wall: its grinding shake on top (vr_drillfx.cpp: ramped, by the material and the push).
    glm::vec3 grindPos{0.f}, grindAngles{0.f};
    if (isDrill(sawIn(hand)->ent.model))
    {
        drillfx::handShake(hand, two, grindPos, grindAngles);
    }
    if (mm <= 0.f)
    {
        pos    = grindPos;
        angles = grindAngles;
        return;
    }
    const float t      = static_cast<float>(za::fmod(vr_gametime, 1000.0));
    const float amount = mm * 0.001f * units::metresToUnits();
    pos                = glm::vec3{buzz(t, hand, 0), buzz(t, hand, 1), buzz(t, hand, 2)} * amount + grindPos;
    angles = glm::vec3{buzz(t, hand, 3), buzz(t, hand, 4), buzz(t, hand, 5)} * (mm * shakeDegPerMm) + grindAngles;
    if (vr_debug_chainsaw.value && vr_gametime - st.shakePrinted >= 0.5)
    {
        st.shakePrinted = vr_gametime;
        Con_Printf("chainsaw: %s hand shakes %.2f mm (two-handed %.2f), now %.3f mm %.3f deg\n",
                   hand == HAND_MAIN ? "main" : "off",
                   mm,
                   two,
                   glm::length(pos) / units::metresToUnits() * 1000.f,
                   glm::length(angles));
    }
}

void setupView(const SeatStep&, const hands::State& s)
{
    auto&      ownerSaw = currentSaw();
    auto&      st       = ownerSaw.st;
    auto&      dangle   = ownerSaw.dangle;
    auto&      cord     = ownerSaw.cord;
    const bool alive    = cl.stats[STAT_HEALTH] > 0 && !cl.intermission;
    for (int h = 0; h < 2; h++)
    {
        const view::ViewEntity* ve = alive && s.valid ? sawIn(h) : nullptr;
        st.sawDrawn[h]             = ve && handleOf(ve->ent.model).valid;
        if (st.sawDrawn[h])
        {
            st.seatWorld[h] = view::modelPoint(*ve, handleOf(ve->ent.model).seat);
        }
    }
    smokeFrame();
    st.drawHandle = false;

    // The chainsaw left the other hand, or the holder took something: the handle goes (nothing to fly back to).
    if (st.holder >= 0 && (!st.sawDrawn[1 - st.holder] || !held::handEmpty(st.holder)))
    {
        st.holder = -1;
        st.armed  = true;
        cord.hide();
    }
    if (st.retractFrom >= 0.0 && (!st.sawDrawn[st.retractHand] || vr_gametime - st.retractFrom > retractTime))
    {
        st.retractFrom = -1.0;
        st.retractHand = -1;
    }

    const int hangHand = hangStep(); // (a dry chainsaw's cord hanging out, or flying back as it is fuelled)
    const int sawHand  = st.holder >= 0        ? 1 - st.holder
                         : st.retractHand >= 0 ? st.retractHand
                         : hangHand >= 0       ? hangHand
                                               : dangleStep();
    if (st.holder >= 0 || st.retractHand >= 0 || hangHand >= 0)
    {
        dangle.hand = -1;
        dangle.time = -1.0;
    }
    if (sawHand < 0)
    {
        cord.hide();
        return;
    }
    const view::ViewEntity* ve     = sawIn(sawHand);
    const Handle&           handle = handleOf(ve->ent.model);
    const glm::vec3         hole   = view::modelPoint(*ve, handle.hole);
    const glm::vec3 sawUp = glm::normalize(view::modelPoint(*ve, handle.hole + glm::vec3{0.f, 0.f, 1.f}) - hole);

    if (st.holder >= 0)
    {
        const int h = st.holder;
        glm::vec3 p, axis;
        fistOf(s, h, p, axis);
        const glm::vec3 out   = p - hole;
        const float     ext   = glm::length(out) - glm::distance(st.seatWorld[sawHand], hole);
        const glm::vec3 dir   = glm::length(out) > 1e-3f ? out / glm::length(out) : sawUp;
        const float     speed = handsource::gestures(h) ? glm::dot(s.vel[h], dir)
                                                        : 0.f; // m/s away from the hole (vr_handsource.hpp)
        st.peakSpeed          = za::max(st.peakSpeed * 0.5f, speed);
        const float need      = metres(za::fmax(1.f, vr_chainsaw_pull_distance.value) * 0.01f);
        bool        gone      = false;
        if (dry(sawHand))
        {
            // A dry cord (Hang): out all the way already. A tug past its length tells the server (a pull with no
            // fuel: the one-use weapons' spent tell); further, the hand lets go.
            const float len = dryLength(sawHand, hole);
            const float far = glm::length(out);
            if (st.armed && far >= len + metres(dryTug))
            {
                st.armed       = false;
                st.pulledUntil = vr_gametime + pullLatch;
                st.pulledBy    = h;
                debugLog("tugged dry: no fuel, nothing to pull", h, ext, st.peakSpeed);
            }
            else if (!st.armed && far < len + metres(dryRearm))
            {
                st.armed = true;
            }
            gone = far > len + metres(dryLetGo);
        }
        else if (st.armed && ext >= need)
        {
            st.armed = false;
            if (st.peakSpeed >= vr_chainsaw_pull_speed.value)
            {
                st.pulledUntil = vr_gametime + pullLatch;
                st.pulledBy    = h;
                debugLog("pulled", h, ext, st.peakSpeed);
                pullFeedback(sawHand, 1.f);
                setPulled(true); // (the cord's hint stops)
            }
            else
            {
                debugLog("pulled too slowly (a weak pull)", h, ext, st.peakSpeed);
                // The server never hears of it: its sound here (the cord's zip, the engine turned over, not firing).
                audio::playLocal(S_PrecacheSound(weakPullSound), 0.7f);
                pullFeedback(sawHand, weakPullShare);
                setPulled(true);
            }
        }
        else if (!st.armed && ext < need * rearm)
        {
            st.armed = true;
            debugLog("back: ready for the next pull", h, ext, speed);
        }
        if (gone || ext > need + metres(cordLength))
        {
            debugLog("out past its length: let go", h, ext, speed);
            // (a dry cord's handle slips out of the fist at the cord's end, and hangs from there)
            st.handlePos = gone ? hole + dir * dryLength(sawHand, hole) : p;
            letGo(sawHand, st.handlePos);
        }
        else
        {
            // The handle seated (the model's x and z there, world) turned into the fist: its x along the fist's
            // channel (whichever way is nearer its seated one as it is taken), its underside towards the cord's hole.
            // Eased from its seat over grabBlend.
            const glm::vec3 seatW = st.seatWorld[sawHand];
            const glm::vec3 xs = glm::normalize(view::modelPoint(*ve, handle.seat + glm::vec3{1.f, 0.f, 0.f}) - seatW);
            const glm::vec3 zs = view::modelPoint(*ve, handle.seat + glm::vec3{0.f, 0.f, 1.f}) - seatW;
            if (st.handleSign == 0.f)
            {
                st.handleSign = glm::dot(axis, xs) >= 0.f ? 1.f : -1.f;
            }
            const glm::vec3 up    = glm::length(p - hole) > 1e-3f ? glm::normalize(p - hole) : sawUp;
            const glm::mat3 turn  = frameOf(axis * st.handleSign, up) * glm::transpose(frameOf(xs, zs));
            const float     b     = static_cast<float>(za::clamp((vr_gametime - st.heldFrom) / grabBlend, 0.0, 1.0));
            const float     eased = b * b * (3.f - 2.f * b);
            st.handlePos          = glm::mix(st.takenDry ? st.takenAt : seatW, p, eased);
            st.handleAxis         = axis;
            st.handleTurn = st.heldTurn = slerpTurn(st.takenDry ? st.takenTurn : glm::mat3{1.f}, turn, eased);
            st.drawHandle               = true;
        }
    }
    if (st.holder < 0 && st.retractFrom >= 0.0)
    {
        // Flying back: along the cord into its seat, turning back to its seated turn.
        const float t = static_cast<float>(za::clamp((vr_gametime - st.retractFrom) / retractTime, 0.0, 1.0));
        st.handlePos  = glm::mix(st.retractStart, st.seatWorld[sawHand], t * t);
        st.handleTurn = slerpTurn(st.heldTurn, glm::mat3{1.f}, t * t);
        st.drawHandle = t < 1.f;
    }
    if (!st.drawHandle)
    {
        cord.hide();
        return;
    }
    coil::Style style; // a plain cable
    style.wireRadius         = 0.0022f;
    style.albedo             = glm::vec3{0.2f, 0.18f, 0.14f};
    const glm::vec3 toHandle = st.handlePos - hole;
    const glm::vec3 inDir    = glm::length(toHandle) > 1e-3f ? -toHandle / glm::length(toHandle) : -sawUp;
    cord.update(hole, sawUp, st.handlePos, inDir, style);

    if (vr_debug_chainsaw.value >= 2.f)
    {
        lines::line(st.seatWorld[sawHand], hole, 0.2f, glm::vec4{1.f, 1.f, 0.f, 1.f}, glm::vec4{1.f, 0.5f, 0.f, 1.f});
    }
}

bool handleOff(int hand, int& frame)
{
    auto& ownerSaw = currentSaw();
    auto& st       = ownerSaw.st;
    auto& dangle   = ownerSaw.dangle;
    if ((dangle.hand != hand && ownerSaw.hang.hand != hand) || !st.drawHandle || st.holder >= 0 || st.retractHand >= 0)
    {
        return false;
    }
    frame = pulledFrame;
    return true;
}

bool handleEntity(const view::ViewEntity*& saw, glm::vec3& origin, glm::vec3& angles, int& frame)
{
    auto&     ownerSaw = currentSaw();
    auto&     st       = ownerSaw.st;
    auto&     dangle   = ownerSaw.dangle;
    const int sawHand  = st.holder >= 0            ? 1 - st.holder
                         : st.retractHand >= 0     ? st.retractHand
                         : ownerSaw.hang.hand >= 0 ? ownerSaw.hang.hand
                                                   : dangle.hand;
    if (!st.drawHandle || sawHand < 0 || !st.sawDrawn[sawHand] || !vr_chainsaw_model_handle.value)
    {
        return false;
    }
    saw = sawIn(sawHand);
    if (!saw || !handleOf(saw->ent.model).solo)
    {
        return false;
    }
    // The saw's own placing turned about the handle's seat by handleTurn, the seat moved to handlePos.
    const entity_t& e = saw->ent;
    float           m[16];
    vec3_t          zero{0.f, 0.f, 0.f}, a;
    VectorCopy(e.angles, a);
    R_EntityMatrix(m, zero, a, ENTSCALE_DEFAULT);
    const glm::mat3 rot{geom::vec(m), glm::vec3{m[4], m[5], m[6]}, glm::vec3{m[8], m[9], m[10]}};
    const glm::mat3 r  = st.handleTurn * rot;
    const glm::vec3 fa = hands::anglesFromVectors(glm::normalize(r[0]), glm::normalize(r[2]));
    angles             = glm::vec3{-fa.x, fa.y, fa.z}; // (an alias model's pitch: view's aliasAngles)
    origin             = st.handlePos - st.handleTurn * (st.seatWorld[sawHand] - geom::vec(e.origin));
    frame              = soloFrame;
    if (vr_debug_chainsaw.value >= 2.f)
    {
        // The angles back through the renderer's matrix: they must give the turn asked for.
        float  m2[16];
        vec3_t a2{angles.x, angles.y, angles.z};
        R_EntityMatrix(m2, zero, a2, ENTSCALE_DEFAULT);
        float err = 0.f;
        for (int c = 0; c < 3; c++)
        {
            err = za::max(err, glm::length(glm::vec3{m2[c * 4], m2[c * 4 + 1], m2[c * 4 + 2]} - glm::normalize(r[c])));
        }
        const float turned = glm::degrees(glm::angle(glm::quat_cast(st.handleTurn)));
        Con_Printf("chainsaw handle: drawn %.1f cm from its seat, turned %.0f deg, angles error %.4f\n",
                   glm::distance(st.handlePos, st.seatWorld[sawHand]) / units::metresToUnits() * 100.f,
                   turned,
                   err);
    }
    return true;
}

void drawOpaque()
{
    auto& ownerSaw = currentSaw();
    auto& st       = ownerSaw.st;
    auto& cord     = ownerSaw.cord;
    auto& cordDraw = ownerSaw.cordDraw;
    if (!st.drawHandle || !cord.visible())
    {
        return;
    }
    CordDraw& d = cordDraw;
    if (d.builtFrame != host_framecount)
    {
        d.builtFrame = host_framecount;
        QVR_PROFILE("chainsaw cord");
        const hands::State& s = hands::current();
        d.cord                = cord.build(0.5f * (s.eyeOrigin[0] + s.eyeOrigin[1]), chainsawScratch.rings, d.sides)
                                    ? gfx::uploadTube(chainsawScratch.rings)
                                    : gfx::TubeBatch{};
        // The T-handle across the fist: a short thick tube, closed at its ends.
        za::Vector<gfx::TubeRing>& rings = chainsawScratch.handleRings;
        rings.clear();
        const glm::vec3 axis   = glm::normalize(st.handleAxis);
        const glm::vec3 ref    = za::fabs(axis.z) < 0.9f ? glm::vec3{0.f, 0.f, 1.f} : glm::vec3{1.f, 0.f, 0.f};
        const glm::vec3 across = glm::normalize(glm::cross(ref, axis));
        const glm::vec3 light  = coil::lightAt(st.handlePos);
        const float     half = metres(handleHalf), r = metres(handleRadius);
        const float     at[4][2] = {{-1.f, 0.05f}, {-0.97f, 1.f}, {0.97f, 1.f}, {1.f, 0.05f}};
        for (const auto& a : at)
        {
            gfx::TubeRing ring{};
            ring.mid     = glm::vec4{st.handlePos + axis * (half * a[0]), r * a[1]};
            ring.across  = glm::vec4{across, 0.f};
            ring.along   = glm::vec4{axis, 0.f};
            ring.ambient = glm::vec4{light, 0.f};
            ring.lamp    = glm::vec4{0.f};
            ring.lampDir = glm::vec4{0.f, 0.f, 1.f, 0.f};
            rings.pushBack(ring);
        }
        d.handle = gfx::uploadTube(rings);
    }
    QVR_GPU_PROFILE("chainsaw cord draw");
    if (d.cord.count)
    {
        gfx::drawTube(d.cord, d.sides, cord.albedo(), glm::normalize(glm::vec3{0.3f, 0.2f, 1.f}));
    }
    const view::ViewEntity* saw = nullptr;
    glm::vec3               origin, angles;
    int                     frame = 0;
    if (!handleEntity(saw, origin, angles, frame)) // (else the model's own handle: the view draws it)
    {
        gfx::drawTube(d.handle, 12, glm::vec3{0.55f, 0.36f, 0.08f}, glm::normalize(glm::vec3{0.3f, 0.2f, 1.f}));
    }
}

} // namespace qvr::chainsaw
