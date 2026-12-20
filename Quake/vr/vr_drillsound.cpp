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
#include "vr_blastkinds.hpp"
#include "vr_drillfx.hpp"
#include "vr_geom.hpp"
#include "vr_geomod.hpp"
#include "vr_hand.hpp"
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
    channel_t* ch[LayerCount]{};
    float      level[LayerCount]{};
    float      weight[3]{1.f, 0.f, 0.f}; // the wall's materials' share (stone, metal, wood), crossfaded
    float      motor{0.f};
    float      spin{0.f};
    float      load{0.f};
    float      strain{0.f}; // drillburn: the spot about to give (drillfx::strainOf), eased
    float      contact{0.f};
    float      depth{0.f};   // units the tip is past the wall's face, last looked
    float      advance{0.f}; // units a second the tip went on along the bit into the wall, last looked (eased)
    glm::vec3  lastTip{0.f};
    double     lastLook{-1e9}; // when the wall was last looked at while boring (the advance from there)
    int        surface{Stone};
    bool       wasRunning{false};
    double     runningSince{-1e9};
    double     traced{-1e9};
    double     lastTime{-1.0}; // (cl.time as last driven)
    int        frame{-1};      // (host_framecount as last driven)
};

struct DrillsoundState
{
    sfx_t* sfx[LayerCount]{};
    int    frame{-1}; // the last frame the drills were heard (frame)
    float  peakLevel[LayerCount]{};
    float  peakLoad{0.f};
    int    remoteFrames{0};
    int    remoteGrind{0};
};

DrillsoundState st;                            // seat-shared: the layers' sounds and the tests' peaks (one mixer)
Voice           voices[MAX_SCOREBOARD + 1][2]; // seat-shared: every player's drills, by player and hand (one mixer)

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

[[nodiscard]] channel_t* playing(const Voice& v, int ent, int hand, int layer)
{
    channel_t* ch = v.ch[layer];
    return ch && ch->sfx == st.sfx[layer] && ch->entnum == ent && ch->entchannel == channelOf(hand, layer) ? ch : nullptr;
}

void stopLayer(Voice& v, int ent, int hand, int layer)
{
    if (v.ch[layer])
    {
        S_MixJoin(); // (a read of the channels on the main thread: the pool's mix done first, S_MixKick)
        if (channel_t* ch = playing(v, ent, hand, layer))
        {
            ch->sfx = nullptr;
        }
    }
    v.ch[layer] = nullptr;
}

// One layer at `volume` (0..1) and rate `pitch`, from `org`: started (looping: its cue point) or kept up to date.
void setLayer(Voice& v, int ent, int hand, int layer, float volume, float pitch, const glm::vec3& org, float attn)
{
    if (volume < silent || !st.sfx[layer] || ent <= 0)
    {
        stopLayer(v, ent, hand, layer);
        return;
    }
    S_MixJoin(); // (a read of the channels on the main thread: the pool's mix done first, S_MixKick)
    channel_t* ch = playing(v, ent, hand, layer);
    if (!ch)
    {
        vec3_t o{org.x, org.y, org.z};
        S_StartSoundPitch(ent, channelOf(hand, layer), st.sfx[layer], o, za::min(volume, 1.f), attn, pitch);
        v.ch[layer] = nullptr;
        for (int i = 0; i < NUM_AMBIENTS + MAX_DYNAMIC_CHANNELS; i++)
        {
            channel_t& c = snd_channels[i];
            if (c.sfx == st.sfx[layer] && c.entnum == ent && c.entchannel == channelOf(hand, layer))
            {
                v.ch[layer] = &c;
                break;
            }
        }
        ch = v.ch[layer];
        if (!ch)
        {
            return; // (no sound system, or not heard: tried again next frame)
        }
    }
    ch->master_vol = static_cast<int>(za::min(volume, 1.f) * 255.f);
    ch->pitch      = pitch;
    ch->resampled  = 1;           // (its end reckoned again at the new rate: snd_mix.c)
    geom::store(org, ch->origin); // (another player's: it goes with him)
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
    const double    gone = cl.time - v.lastLook;
    const float     on   = gone > 0.0 && gone < 0.3 ? glm::dot(tip - v.lastTip, dir) / static_cast<float>(gone) : 0.f;
    v.advance            = 0.5f * v.advance + 0.5f * za::max(0.f, on);
    v.lastTip            = tip;
    v.lastLook           = cl.time;
    const float   reach  = za::max(0.f, vr_drill_reach.value) + 1.f;
    const trace_t tr     = worldtrace::world(root, tip + dir * reach);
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

// Drill voice `v` (entity `ent`'s `hand`) this frame. `ve`: the drill as drawn (nullptr: none in that hand, or not a
// drill); `flags` its weapon's flags; `on` false: silent. Yours plays from the hand in VR (vr_audio.cpp), another
// player's at his drill.
void drive(Voice& v, int ent, int hand, const view::ViewEntity* ve, int flags, bool on)
{
    const float dt     = v.lastTime >= 0.0 ? za::clamp(static_cast<float>(cl.time - v.lastTime), 0.f, 0.1f) : 0.f;
    v.lastTime         = cl.time;
    v.frame            = host_framecount;
    const bool drill   = on && ve && (flags & flagDrill);
    const bool running = drill && (flags & flagRunning);
    const bool chain   = running && (flags & flagChain);
    const bool bore    = chain && (flags & flagBore);
    if (running && (!v.wasRunning || cl.time < v.runningSince))
    {
        v.runningSince = cl.time;
    }
    v.wasRunning = running;
    // The motor's loops come in as the start's sound settles into its idle (or at once, the trigger pulled).
    const bool gate = running && (chain || cl.time - v.runningSince >= static_cast<double>(vr_drillsnd_start_delay.value));
    approach(v.motor, gate ? 1.f : 0.f, motorIn, motorOut, dt);
    approach(v.spin, chain ? 1.f : 0.f, vr_drillsnd_spinup.value, vr_drillsnd_spindown.value, dt);
    if (bore && ve && (cl.time < v.traced || cl.time - v.traced >= traceInterval))
    {
        v.traced = cl.time;
        lookAtWall(v, *ve, flags);
    }
    if (!bore)
    {
        v.advance  = 0.f;
        v.lastLook = -1e9;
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
    const glm::vec3 org = ve ? geom::vec(ve->ent.origin) : geom::vec(cl_entities[ent].origin);
    // (yours, the one player here: Quake's own; with another local player, he hears it as another's)
    const float attn = ent == cl.viewentity && seat::inPlay() == 1 ? 1.f : za::max(0.f, vr_drillsnd_attn.value);
    for (int l = 0; l < LayerCount; l++)
    {
        v.level[l] = want[l];
        setLayer(v, ent, hand, l, want[l] * master, za::clamp(rate[l], 0.25f, 4.f), org, attn);
    }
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
void frame()
{
    if (st.frame != host_framecount)
    {
        // The frame's first view: a drill nobody drove last time (its player gone, out of sight) falls silent.
        for (int p = 1; p <= MAX_SCOREBOARD; p++)
        {
            for (int h = 0; h < 2; h++)
            {
                if (Voice& v = voices[p][h]; v.frame >= 0 && v.frame != st.frame)
                {
                    for (int l = 0; l < LayerCount; l++)
                    {
                        stopLayer(v, p, h, l);
                    }
                    v = Voice{};
                }
            }
        }
        st.frame = host_framecount;
    }
    const bool on = vr_drill_sound_old.value == 0.f && cls.signon == SIGNONS && !cl.paused && cl.viewentity > 0;
    if (cl.viewentity <= 0 || cl.viewentity > MAX_SCOREBOARD)
    {
        return;
    }
    for (int h = 0; h < 2; h++)
    {
        Voice&                  v     = voices[cl.viewentity][h];
        const view::ViewEntity* ve    = on ? view::heldWeapon(h) : nullptr;
        const bool              drawn = ve && ve->ent.model && modelmeta::is(ve->ent.model, modelmeta::Id::VDrill);
        const int flags = cl.stats[h == HAND_MAIN ? protocol::STAT_QVR_WEAPONFLAGS : protocol::STAT_QVR_WEAPONFLAGS2];
        drive(v, cl.viewentity, h, drawn ? ve : nullptr, flags, on);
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
            Voice& v = voices[p][h];
            const view::ViewEntity* ve = av && av->valid && mpavatar::drawnNow(p) ? mpavatar::drawnWeapon(p, h) : nullptr;
            const bool drawn = ve && ve->ent.model && modelmeta::is(ve->ent.model, modelmeta::Id::VDrill) &&
                               av->look[h].has(VrGunLook::gunBit);
            if (!drawn || v.frame == host_framecount)
            {
                continue;
            }
            drive(v, p, h, ve, static_cast<int>(av->look[h].flags), on);
            st.remoteFrames += v.level[Idle] + v.level[Run] > silent;
            st.remoteGrind += v.level[Stone] + v.level[Metal] + v.level[Wood] > silent;
        }
    }
}

float loadOf(int ent, int hand)
{
    if (ent <= 0 || ent > MAX_SCOREBOARD || hand < 0 || hand > 1)
    {
        return 0.f;
    }
    return voices[ent][hand].load;
}

Probe probe(int hand)
{
    Probe        p;
    const Voice& v = voices[za::clamp(cl.viewentity, 0, MAX_SCOREBOARD)][hand & 1];
    for (int l = 0; l < LayerCount; l++)
    {
        p.level[l]     = v.level[l];
        p.peakLevel[l] = st.peakLevel[l];
        p.playing += v.ch[l] != nullptr;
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
