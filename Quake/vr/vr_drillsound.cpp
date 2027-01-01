#include "vr_clientstamp.hpp"
#include "vr_framestep.hpp"
#include "vr_geomod_replay.hpp"
// vr_drillsound.cpp -- the drill's motor and its bit's grind on a wall (vr_drillsound.hpp).

#include "vr_drillsound.hpp"
#include "q_types.h"
#include <glm/vec3.hpp>
#include <glm/geometric.hpp>
#include "q_limits.h"
#include "common.h"
#include "mathlib.h"
#include "bspfile.h"
#include "host.h"
#include "q_sound.h"
#include "render.h"
#include "client.h"
#include "gl_model.h"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "vr_api_content.h"
#include "vr_blastkinds.hpp"
#include "vr_audio_loops.hpp"
#include "vr_drillfx.hpp"
#include "vr_geom.hpp"
#include "vr_geomod.hpp"
#include "vr_hand.hpp"
#include "vr_client_scene.hpp"
#include "vr_modelmetadata.hpp"
#include "vr_mpavatar.hpp"
#include "vr_protocol.hpp"
#include "vr_seat.hpp"
#include "vr_trace_client.hpp"
#include "vr_view.hpp"
#include "cvars/vr_cvars_misc_d.hpp"
#include "tunables/vr_tunables_drill.hpp"
#include "tunables/vr_tunables_misc_d.hpp"

#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Sin.hpp"

namespace qvr::drillsound
{

namespace
{

// The weapon's flags (QC QVR_WPNFLAG_*; vr_drill.cpp's): the chainsaw's id is the drill with flagDrill.
constexpr int flagDrill   = 1;     // QVR_WPNFLAG_USE_SECONDARY_AMMO
constexpr int flagRunning = 4;     // QVR_WPNFLAG_SAW_RUNNING: its motor runs
constexpr int flagChain   = 8;     // QVR_WPNFLAG_SAW_CHAIN: the trigger spins the bit
constexpr int flagBore    = 16384; // QVR_WPNFLAG_DRILL_BORE: the bit grinds a wall
constexpr int flagMetal   = 32768; // QVR_WPNFLAG_DRILL_METAL: ... a metal one

// The bit along progs/v_drill.mdl (vr_drill.cpp's modelBitRoot, modelBitTip: drill_measure.py --check holds them).
constexpr glm::vec3 modelBitRoot{40.4f, 0.f, -3.f};
constexpr glm::vec3 modelBitTip{69.4f, 0.f, -3.f};

constexpr const char* layerNames[LayerCount] =
    {"vr/drill/idle.wav", "vr/drill/run.wav", "vr/drill/grind_stone.wav", "vr/drill/grind_metal.wav", "vr/drill/grind_wood.wav"};
constexpr float  motorIn       = 0.6f;  // s: the motor's loops coming in after the start
constexpr float  motorOut      = 0.12f; // s: ... going as it stops (the game's stop sound over it)
constexpr float  loadIn        = 0.15f; // s: the load rising, falling
constexpr float  loadOut       = 0.4f;
constexpr double traceInterval = 0.05; // s between two looks at the wall under the bit
constexpr float  silent        = 0.004f;

// One drill's voice: its layers' channels and where its state is.
struct Voice
{
    audio::LoopHandle ch[LayerCount]{};
    float             level[LayerCount]{};
    float             weight[3]{1.f, 0.f, 0.f}; // the wall's materials' share (stone, metal, wood), crossfaded
    float             motor{0.f};
    float             spin{0.f};
    float             load{0.f};
    float             strain{0.f}; // drillburn: the spot about to give (drillfx::strainOf), eased
    float             contact{0.f};
    float             depth{0.f};   // units the tip is past the wall's face, last looked
    float             advance{0.f}; // units a second the tip went on along the bit into the wall, last looked (eased)
    glm::vec3         lastTip{0.f};
    ClientStamp       lastLook; // when the wall was last looked at while boring (the advance from there)
    int               surface{Stone};
    bool              wasRunning{false};
    ClientStamp       runningSince;
    ClientStamp       traced;
    double            lastTime{-1.0}; // (cl.time as last driven)
    bool              live{false};    // driven since it last fell silent
    bool              driven{false};  // ... and in this frame
    // What the channels are to play, set on them once the frame's mix is done (soundFrame)
    float     volume[LayerCount]{};
    float     pitch[LayerCount]{};
    glm::vec3 org{0.f};
    float     attn{1.f};
    int       seat{0}; // the local player's view it was driven in
    bool      due{false};
};

struct DrillsoundState
{
    sfx_t* sfx[LayerCount]{};
    float  peakLevel[LayerCount]{};
    float  peakLoad{0.f};
    int    remoteFrames{0};
    int    remoteGrind{0};
};

DrillsoundState st; // seat-shared: the layers' sounds and the tests' peaks (one mixer)
struct Drills
{
    Voice voices[MAX_SCOREBOARD + 1][2];
};
mem::ClientScene<Drills> drills{"drillsound"};

[[nodiscard]] int channelOf(int hand, int layer)
{
    return channelBase + hand * LayerCount + layer;
}

void approach(float& v, float want, float upSeconds, float downSeconds, float dt)
{
    const float s    = want > v ? upSeconds : downSeconds;
    const float step = s > 0.f ? dt / s : 1.f;
    v += za::clamp(want - v, -step, step);
}

void stopLayer(Voice& v, int ent, int hand, int layer)
{
    v.ch[layer].stop(st.sfx[layer], ent, channelOf(hand, layer));
}

// One layer at `volume` (0..1) and rate `pitch`, from `org`: started (looping: its cue point) or kept up to date. The
// mix is done (soundFrame).
void setLayer(Voice& v, int ent, int hand, int layer, float volume, float pitch, const glm::vec3& org, float attn)
{
    if (volume < silent || !st.sfx[layer] || ent <= 0)
    {
        stopLayer(v, ent, hand, layer);
        return;
    }
    const float o[3] = {org.x, org.y, org.z};
    (void)v.ch[layer].drive(st.sfx[layer], ent, channelOf(hand, layer), volume, attn, pitch, o);
}

// The wall under a boring bit (`ve` the drill as drawn): its layer, how far the tip is past its face and how fast it
// goes on into it (the bore's sphere is carved round the tip, so the face is soon ahead of it again: pushing the bit
// on is the load as much as pressing it in).
void lookAtWall(Voice& v, const view::ViewEntity& ve, int flags)
{
    const glm::vec3 root = view::modelPoint(ve, modelBitRoot);
    const glm::vec3 tip  = view::modelPoint(ve, modelBitTip);
    const float     len  = glm::length(tip - root);
    if (len < 0.01f)
    {
        return;
    }
    const glm::vec3 dir  = (tip - root) / len;
    const double    gone = v.lastLook.age();
    const float     on   = gone > 0.0 && gone < 0.3 ? glm::dot(tip - v.lastTip, dir) / static_cast<float>(gone) : 0.f;
    v.advance            = 0.5f * v.advance + 0.5f * za::max(0.f, on);
    v.lastTip            = tip;
    v.lastLook.mark();
    const float   reach = za::max(0.f, vr_drill_reach.value) + 1.f;
    const trace_t tr    = worldtrace::world(root, tip + dir * reach);
    if (tr.startsolid || tr.allsolid)
    {
        v.depth = len; // (the whole bit in the wall)
    }
    else if (tr.fraction < 1.f)
    {
        v.depth = za::max(0.f, len - tr.fraction * (len + reach));
    }
    else
    {
        v.depth = 0.f;
    }
    int surface = Stone;
    if (flags & flagMetal)
    {
        surface = Metal;
    }
    else if (tr.fraction < 1.f)
    {
        char tex[16];
        if (geomodnet::runtime().textureAt(glm::dvec3{geom::vec(tr.endpos)}, glm::dvec3{geom::vec(tr.plane.normal)}, tex))
        {
            const blastcarve::Material m = blastcarve::materialOf(tex);
            surface = m == blastcarve::Material::Metal  ? Metal
                      : m == blastcarve::Material::Wood ? Wood
                                                        : Stone; // (stone, brick, rock, dirt, plain)
        }
    }
    v.surface = surface;
}

// Drill voice `v` (entity `ent`'s `hand`) this frame: what it is to play. `ve`: the drill as drawn (nullptr: none in
// that hand, or not a drill); `flags` its weapon's flags; `on` false: silent. Yours plays from the hand in VR
// (vr_audio.cpp), another player's at his drill. `seatIndex`: the local player whose view drives it.
void drive(Voice& v, int ent, int hand, const view::ViewEntity* ve, int flags, bool on, int seatIndex)
{
    const float dt = v.lastTime >= 0.0 ? za::clamp(static_cast<float>(cl.time - v.lastTime), 0.f, 0.1f) : 0.f;
    v.lastTime     = cl.time;
    v.live = v.driven  = true;
    const bool drill   = on && ve && (flags & flagDrill);
    const bool running = drill && (flags & flagRunning);
    const bool chain   = running && (flags & flagChain);
    const bool bore    = chain && (flags & flagBore);
    if (running && (!v.wasRunning || !v.runningSince.set()))
    {
        v.runningSince.mark();
    }
    v.wasRunning = running;
    // The motor's loops come in as the start's sound settles into its idle (or at once, the trigger pulled).
    const bool gate = running && (chain || !v.runningSince.within(static_cast<double>(vr_drillsnd_start_delay.value)));
    approach(v.motor, gate ? 1.f : 0.f, motorIn, motorOut, dt);
    approach(v.spin, chain ? 1.f : 0.f, vr_drillsnd_spinup.value, vr_drillsnd_spindown.value, dt);
    if (bore && ve && !v.traced.within(traceInterval))
    {
        v.traced.mark();
        lookAtWall(v, *ve, flags);
    }
    if (!bore)
    {
        v.advance = 0.f;
        v.lastLook.forget();
    }
    const float loadDepth = za::max(0.1f, vr_drillsnd_load_depth.value);
    const float loadSpeed = za::max(0.1f, vr_drillsnd_load_speed.value);
    const float pushed    = za::max(v.depth / loadDepth, v.advance / loadSpeed);
    approach(v.load, bore ? za::clamp(pushed, 0.f, 1.f) : 0.f, loadIn, loadOut, dt);
    approach(v.contact, bore ? 1.f : 0.f, vr_drillsnd_attack.value, vr_drillsnd_release.value, dt);
    // drillburn s2: the strain rising as the spot is about to give: the motor bogs further, the grind rises.
    approach(v.strain, bore ? drillfx::strainOf(ent == cl.viewentity ? 0 : ent, hand) : 0.f, 0.05f, 0.2f, dt);
    for (int m = 0; m < 3; m++)
    {
        approach(v.weight[m], v.surface == Stone + m ? 1.f : 0.f, vr_drillsnd_attack.value, vr_drillsnd_attack.value, dt);
    }
    if (!drill)
    {
        v.motor = v.spin = v.contact = v.load = v.strain = 0.f; // (the weapon gone from the hand: silent at once)
    }

    // The layers: the motor's idle into its flat-out loop as the bit spins (equal power), each rising in rate; the load
    // bogs it down and ducks it under the grind; the grind by the wall's material, harder with the load.
    const float quarter  = 1.57079633f;
    const float duck     = 1.f - za::clamp(vr_drillsnd_duck.value, 0.f, 1.f) * v.contact;
    const float motorV   = v.motor * za::max(0.f, vr_drillsnd_motor.value) * duck;
    const float bog      = za::max(0.1f,
                                   1.f - za::clamp(vr_drillsnd_bog.value, 0.f, 0.9f) * v.load -
                                       za::clamp(vr_drillsnd_strain_bog.value, 0.f, 0.8f) * v.strain);
    const float strainUp = 1.f + za::max(0.f, vr_drillsnd_strain_pitch.value) * v.strain;
    const float grindV   = v.contact * za::max(0.f, vr_drillsnd_grind.value) * (0.75f + 0.25f * v.load) * v.motor;
    const float master   = za::max(0.f, vr_drillsnd_volume.value);
    float       want[LayerCount]{};
    float       rate[LayerCount]{};
    want[Idle] = motorV * za::max(0.f, za::cos(v.spin * quarter));
    rate[Idle] = (1.f + (vr_drillsnd_idle_top.value - 1.f) * v.spin) * bog;
    want[Run]  = motorV * za::sin(v.spin * quarter) * (1.f + 0.2f * v.load);
    rate[Run]  = (vr_drillsnd_run_low.value + (1.f - vr_drillsnd_run_low.value) * v.spin) * bog;
    for (int m = 0; m < 3; m++)
    {
        want[Stone + m] = grindV * v.weight[m] * (1.f + 0.2f * v.strain);
        rate[Stone + m] = (0.8f + 0.2f * v.spin) * (1.f - 0.5f * (1.f - bog)) * strainUp;
    }
    const auto* entities = cl_entities;
    v.org                = ve ? geom::vec(ve->ent.origin)
                           : entities && ent > 0 && ent < cl.num_entities
                               ? geom::vec(entities[ent].origin)
                               : glm::vec3{0.f};
    // (yours, the one player here: Quake's own; with another local player, he hears it as another's)
    v.attn = ent == cl.viewentity && seat::inPlay() == 1 ? 1.f : za::max(0.f, vr_drillsnd_attn.value);
    for (int l = 0; l < LayerCount; l++)
    {
        v.level[l]  = want[l];
        v.volume[l] = want[l] * master;
        v.pitch[l]  = za::clamp(rate[l], 0.25f, 4.f);
    }
    v.seat = seatIndex;
    v.due  = true;
}

} // namespace

int channelHand(int entchannel)
{
    const int c = entchannel - channelBase;
    return c >= 0 && c < 2 * LayerCount ? c / LayerCount : -1;
}

void prepare()
{
    for (int l = 0; l < LayerCount; l++)
    {
        st.sfx[l] = S_PrecacheSound(layerNames[l]);
    }
}

// Each local player's view drives his own two drills, and any other player's (a remote one's, a bot's) that it draws
// and no other view has driven this frame: a drill has one voice, stepped once a frame, however many views hear it.
void step(const WorldStep&)
{
    // A drill nobody drove last time (its player gone, out of sight) falls silent.
    for (int p = 1; p <= MAX_SCOREBOARD; p++)
    {
        for (int h = 0; h < 2; h++)
        {
            Voice& v = drills.get().voices[p][h];
            if (v.live && !v.driven)
            {
                Voice gone{};
                for (int l = 0; l < LayerCount; l++)
                {
                    gone.ch[l] = v.ch[l]; // (at volume 0: stopped by soundFrame)
                }
                gone.seat = v.seat;
                gone.due  = true;
                v         = gone;
            }
            v.driven = false;
        }
    }
}

void frame(const SeatStep& own)
{
    const bool on = cls.signon == SIGNONS && cl.viewentity > 0; // (paused: held, VR_SndHold)
    if (cl.viewentity <= 0 || cl.viewentity > MAX_SCOREBOARD)
    {
        return;
    }
    for (int h = 0; h < 2; h++)
    {
        Voice&                  v     = drills.get().voices[cl.viewentity][h];
        const view::ViewEntity* ve    = on ? view::heldWeapon(h) : nullptr;
        const bool              drawn = ve && ve->ent.model && modelmeta::is(ve->ent.model, modelmeta::Id::VDrill);
        const int flags = cl.stats[h == HAND_MAIN ? protocol::STAT_QVR_WEAPONFLAGS : protocol::STAT_QVR_WEAPONFLAGS2];
        drive(v, cl.viewentity, h, drawn ? ve : nullptr, flags, on, own.ctx().index());
        for (int l = 0; l < LayerCount; l++)
        {
            st.peakLevel[l] = za::max(st.peakLevel[l], v.level[l]);
        }
        st.peakLoad = za::max(st.peakLoad, v.load);
    }
    // The other players' drills (multiplayer): their copies' drills and flags (his avatar's guns' looks), heard there.
    for (int p = 1; on && p <= cl.maxclients && p <= MAX_SCOREBOARD; p++)
    {
        const mpavatar::Avatar* av = p != cl.viewentity && seat::localSeatOf(p) < 0 ? mpavatar::of(p) : nullptr;
        for (int h = 0; h < 2; h++)
        {
            Voice& v = drills.get().voices[p][h];
            const view::ViewEntity* ve = av && av->valid && mpavatar::drawnNow(p) ? mpavatar::drawnWeapon(p, h) : nullptr;
            const bool drawn = ve && ve->ent.model && modelmeta::is(ve->ent.model, modelmeta::Id::VDrill) &&
                               av->look[h].has(VrGunLook::gunBit);
            if (!drawn || v.driven)
            {
                continue;
            }
            drive(v, p, h, ve, static_cast<int>(av->look[h].flags), on, own.ctx().index());
            st.remoteFrames += v.level[Idle] + v.level[Run] > silent;
            st.remoteGrind += v.level[Stone] + v.level[Metal] + v.level[Wood] > silent;
        }
    }
}

void soundFrame()
{
    for (int p = 1; p <= MAX_SCOREBOARD; p++)
    {
        for (int h = 0; h < 2; h++)
        {
            Voice& v = drills.get().voices[p][h];
            if (!v.due)
            {
                continue;
            }
            v.due = false;
            S_MixJoin();                   // (done: the music's update joined it)
            const seat::Scope his{v.seat}; // (a start is made in the view it was asked in)
            // (the game left since the view was drawn, its sounds stopped: none started again)
            bool on = false;
            seat::withLocalSeat(v.seat, [&on](const SeatCtx&) { on = true; }); // (only of a player in the level)
            for (int l = 0; l < LayerCount; l++)
            {
                setLayer(v, p, h, l, on ? v.volume[l] : 0.f, v.pitch[l], v.org, v.attn);
            }
        }
    }
}

float loadOf(int ent, int hand)
{
    if (ent <= 0 || ent > MAX_SCOREBOARD || hand < 0 || hand > 1)
    {
        return 0.f;
    }
    return drills.get().voices[ent][hand].load;
}

Probe probe(int hand)
{
    Probe        p;
    const Voice& v = drills.get().voices[za::clamp(cl.viewentity, 0, MAX_SCOREBOARD)][hand & 1];
    for (int l = 0; l < LayerCount; l++)
    {
        p.level[l]     = v.level[l];
        p.peakLevel[l] = st.peakLevel[l];
        p.playing += v.ch[l].ch != nullptr;
    }
    p.mixer        = shm != nullptr;
    p.motor        = v.motor;
    p.spin         = v.spin;
    p.load         = v.load;
    p.surface      = v.surface;
    p.peakLoad     = st.peakLoad;
    p.remoteFrames = st.remoteFrames;
    p.remoteGrind  = st.remoteGrind;
    return p;
}

void resetProbe()
{
    for (float& l : st.peakLevel)
    {
        l = 0.f;
    }
    st.peakLoad = 0.f;
}

} // namespace qvr::drillsound

extern "C" void VR_LoopSounds(void)
{
    qvr::drillsound::soundFrame();
}
