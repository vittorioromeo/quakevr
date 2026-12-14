// vr_physsound.cpp -- the physics sounds; see vr_physsound.hpp and docs/vr-port/archive/ROUND21.md, "Physics sounds".
//
// - Impacts. Box3D reports each step's hits faster than its hit threshold (1 m/s; vr_box3d.cpp soundHits: a prop against
//   the level, a door, another prop, a hand or a held weapon; not a monster's or a player's body, whose touches have their
//   own sounds in QC). Each prop's hardest hit of the frame plays if it is at least vr_physsound_min_speed, unless the
//   prop knocked less than vr_physsound_interval ago (a hit twice as loud still plays) or less than bounceWindow
//   intervals ago and this one is under bounceShare of that knock (the small hop after a landing): a resting stack's
//   jitter and a bouncing box's rattle stay quiet. One of the recordings of its material (materialOf) and weight
//   (light under lightMass kg, heavy from heavyMass), never the one played last; louder the faster (from a tenth at the
//   least speed to all of it at vr_physsound_full_speed) and the heavier (massGain), at most maxImpactsAFrame a frame
//   (the loudest). From the prop's entity at the contact, so that each client hears it where it hit.
// - Scrapes. A prop sliding on what it rests on or leans against (its contact points' relative speed along the contact,
//   rolling taken off, pressed on with at least a fifth of its weight; vr_box3d.cpp noteSlide) scrapes: grains of 0.5 s
//   of recorded sliding played back to back on two channels of the prop, each starting as the last fades out (their
//   fades cross), each at the loudness of the slide as it starts (vr_physsound_scrape_min to vr_physsound_scrape_full
//   m/s, by weight and how hard it is pressed). It starts once the prop has slid scrapeDelay s at scrapeStartVolume or
//   louder (a bounce's graze, a faint shuffle in a pile don't); a frame not sliding stops it at once (both channels).
// - Grabs. A climbing hand taking a hold (vr_climb.cpp): a palm's slap and a quiet tap of the hold's material, the
//   texture under the hold (debris::materialOf's table: wood, metal, the rest stone), vr_physsound_grab loud.
//
// Everything goes through the server's datagram as Quake's sounds do (by precache index: nothing looked up by name as
// they play); the recordings are precached at each map's start with Quake VR's progs (precache).

#include "q_types.h"
#include <glm/vec3.hpp>
#include <glm/geometric.hpp>
#include "q_limits.h"
#include "common.h"
#include "mathlib.h"
#include "protocol.h"
#include "pr_comp.h"
#include "progdefs.h"
#include "progs.h"
#include "server.h"
#include "console.h"
#include "gl_model.h"
#include "Zancle/Base/IntTypes.hpp"
#include "vr_modelmetadata.hpp"
#include "vr_box3d.hpp"
#include "vr_geom.hpp"
#include "vr_physsound.hpp"
#include "cvars/vr_cvars_debug.hpp"
#include "cvars/vr_cvars_misc_a.hpp"
#include "cvars/vr_cvars_misc_p.hpp"
#include "cvars/vr_cvars_snd.hpp"
#include "cvars/vr_cvars_stealth.hpp"
#include "tunables/vr_tunables_misc_p.hpp"
#include "vr_debris.hpp"
#include "vr_blastkinds.hpp"
#include "vr_geomoddoors.hpp"
#include "q_sound.h"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "vr_mem.hpp"
#include "vr_physics.hpp"
#include "vr_progs.hpp"
#include "vr_profile.hpp"
#include "vr_random.hpp"

#include "Zancle/Algorithm/Sort.hpp"
#include "Zancle/Base/Memcpy.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strncmp.hpp"
#include "Zancle/Container/Array.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Log.hpp"
#include "Zancle/Math/Lround.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sqrt.hpp"
#include "vr_api_proto.h"

using namespace qvr;

namespace
{

using physsound::Material;

constexpr int   materialCount    = static_cast<int>(Material::Count);
constexpr float lightMass        = 1.5f; // kg: lighter plays the light recordings
constexpr float heavyMass        = 10.f; // kg: this and heavier the heavy ones
constexpr int   maxImpactsAFrame = 6;
constexpr float bodyIntervals = 2.f; // a body (a ragdoll, a corpse) knocks at most every this many vr_physsound_interval
constexpr double bounceWindow = 3.0;   // intervals (vr_physsound_interval) after a knock: a hit this soon is a bounce's
constexpr float  bounceShare  = 0.35f; // tail, silent unless at least this share of the knock's volume
constexpr int    maxGrainsAFrame   = 8;
constexpr float  scrapeStartVolume = 0.05f;  // a scrape starts this loud at least (a faint shuffle in a pile is silent)
constexpr double scrapeDelay       = 0.08;   // s: a prop scrapes once it has slid this long (not a bounce's graze)
constexpr double grainLength       = 0.5;    // s (make_physics_sounds.py GRAIN)
constexpr double grainFade         = 0.08;   // s: the next grain starts this long before one ends (FADE)
constexpr int    scrapeChannels[2] = {5, 7}; // the prop's own channels for its scrape (QC's props use 0 to 4; a burning
                                             // body's crackle 6: QC CHAN_BURN)
constexpr float bodyScrapeGain = 0.7f; // a body's drag (soft flesh on the floor): under a prop's scrape of its weight
// A body's drag (its parts bump, roll and flop: their contacts come and go): it starts once it has slid this long, a
// slide this short apart still in a row, and it stops only after that long without one; never again this soon after it
// stopped (a falling ragdoll's limbs flopping: one shuffle, not a stutter).
constexpr double bodyScrapeDelay = 0.15;
constexpr double bodySlideGrace  = 0.2;
constexpr double bodyScrapeGap   = 0.6;

// The recordings: impacts by material and weight (light, medium, heavy), scrapes and grabs by material. The names are
// literals: they outlive the server's precache list that points at them.
struct Set
{
    const char* files[5];
    int         count;
};

// clang-format off
constexpr Set impactSets[materialCount][3] = {
    {{{}, 0}, {{}, 0}, {{}, 0}}, // None
    {{{"vr/phys/wood_l1.wav", "vr/phys/wood_l2.wav", "vr/phys/wood_l3.wav", "vr/phys/wood_l4.wav"}, 4},
     {{"vr/phys/wood_m1.wav", "vr/phys/wood_m2.wav", "vr/phys/wood_m3.wav", "vr/phys/wood_m4.wav"}, 4},
     {{"vr/phys/wood_h1.wav", "vr/phys/wood_h2.wav", "vr/phys/wood_h3.wav", "vr/phys/wood_h4.wav"}, 4}},
    {{{"vr/phys/metal_l1.wav", "vr/phys/metal_l2.wav", "vr/phys/metal_l3.wav", "vr/phys/metal_l4.wav"}, 4},
     {{"vr/phys/metal_m1.wav", "vr/phys/metal_m2.wav", "vr/phys/metal_m3.wav", "vr/phys/metal_m4.wav"}, 4},
     {{"vr/phys/metal_h1.wav", "vr/phys/metal_h2.wav", "vr/phys/metal_h3.wav", "vr/phys/metal_h4.wav"}, 4}},
    {{{"vr/rock1.wav", "vr/rock2.wav", "vr/rock3.wav"}, 3}, // (make_sounds.py's: QC vr_debris.qc played them before)
     {{"vr/rock1.wav", "vr/rock2.wav", "vr/rock3.wav"}, 3},
     {{"vr/rock1.wav", "vr/rock2.wav", "vr/rock3.wav"}, 3}},
    {{{"vr/brick1.wav", "vr/brick2.wav", "vr/brick3.wav"}, 3},
     {{"vr/brick1.wav", "vr/brick2.wav", "vr/brick3.wav"}, 3},
     {{"vr/brick1.wav", "vr/brick2.wav", "vr/brick3.wav"}, 3}},
    {{{"vr/phys/soft_m1.wav", "vr/phys/soft_m2.wav", "vr/phys/soft_m3.wav", "vr/phys/soft_m4.wav"}, 4},
     {{"vr/phys/soft_m1.wav", "vr/phys/soft_m2.wav", "vr/phys/soft_m3.wav", "vr/phys/soft_m4.wav"}, 4},
     {{"vr/phys/soft_h1.wav", "vr/phys/soft_h2.wav", "vr/phys/soft_h3.wav", "vr/phys/soft_h4.wav"}, 4}},
    // Flesh squishes (archive/ROUND21.md, "Small gibs": make_sounds.py's squish*.wav): a small gib's (light) only them, the gibs'
    // and heads' the punches' thuds and the squishes in turn.
    {{{"vr/squish_s1.wav", "vr/squish_s2.wav", "vr/squish_s3.wav", "vr/squish_s4.wav"}, 4},
     {{"vr/phys/flesh_m1.wav", "vr/squish1.wav", "vr/phys/flesh_m2.wav", "vr/squish2.wav", "zombie/z_miss.wav"}, 5},
     {{"vr/phys/flesh_h1.wav", "vr/squish3.wav", "vr/phys/flesh_h2.wav", "vr/squish4.wav", "zombie/z_miss.wav"}, 5}},
    // Dirt (yardmaps): a clod of earth lands as the soft things do
    {{{"vr/phys/soft_m1.wav", "vr/phys/soft_m2.wav", "vr/phys/soft_m3.wav", "vr/phys/soft_m4.wav"}, 4},
     {{"vr/phys/soft_m1.wav", "vr/phys/soft_m2.wav", "vr/phys/soft_m3.wav", "vr/phys/soft_m4.wav"}, 4},
     {{"vr/phys/soft_h1.wav", "vr/phys/soft_h2.wav", "vr/phys/soft_h3.wav", "vr/phys/soft_h4.wav"}, 4}},
};
constexpr Set scrapeSets[materialCount] = {
    {{}, 0},
    {{"vr/phys/scrape_wood1.wav", "vr/phys/scrape_wood2.wav", "vr/phys/scrape_wood3.wav", "vr/phys/scrape_wood4.wav"}, 4},
    {{"vr/phys/scrape_metal1.wav", "vr/phys/scrape_metal2.wav", "vr/phys/scrape_metal3.wav", "vr/phys/scrape_metal4.wav"}, 4},
    {{"vr/phys/scrape_stone1.wav", "vr/phys/scrape_stone2.wav", "vr/phys/scrape_stone3.wav", "vr/phys/scrape_stone4.wav"}, 4},
    {{"vr/phys/scrape_stone1.wav", "vr/phys/scrape_stone2.wav", "vr/phys/scrape_stone3.wav", "vr/phys/scrape_stone4.wav"}, 4},
    {{"vr/phys/scrape_soft1.wav", "vr/phys/scrape_soft2.wav", "vr/phys/scrape_soft3.wav", "vr/phys/scrape_soft4.wav"}, 4},
    {{"vr/phys/scrape_soft1.wav", "vr/phys/scrape_soft2.wav", "vr/phys/scrape_soft3.wav", "vr/phys/scrape_soft4.wav"}, 4},
    {{"vr/phys/scrape_soft1.wav", "vr/phys/scrape_soft2.wav", "vr/phys/scrape_soft3.wav", "vr/phys/scrape_soft4.wav"}, 4}, // Dirt
};
enum class GrabKind : int { Wood, Metal, Stone, Count };
constexpr Set grabSets[static_cast<int>(GrabKind::Count)] = {
    {{"vr/phys/grab_wood1.wav", "vr/phys/grab_wood2.wav", "vr/phys/grab_wood3.wav"}, 3},
    {{"vr/phys/grab_metal1.wav", "vr/phys/grab_metal2.wav", "vr/phys/grab_metal3.wav"}, 3},
    {{"vr/phys/grab_stone1.wav", "vr/phys/grab_stone2.wav", "vr/phys/grab_stone3.wav"}, 3},
};
// (walljump3) A wall kick's foot planted hard (a stomp's on the floor too): a boot's heavy step (vr_footsteps.cpp's
// recordings), always; over it the material's heavy knock, or on stone a heavy step's thud. Never the soft impacts (his
// words 2026-12-02: "a weird generic sound that sounds like a bouncing ball or trampoline": the stone kick's soft_h).
constexpr Set plantSet = {{"vr/step_boot1.wav", "vr/step_boot2.wav", "vr/step_boot3.wav", "vr/step_boot4.wav", "vr/step_boot5.wav"}, 5};
constexpr Set thudSet  = {{"vr/step_thud1.wav", "vr/step_thud2.wav", "vr/step_thud3.wav", "vr/step_thud4.wav", "vr/step_thud5.wav"}, 5};
// (impacts, his words 2026-12-04: the wall jump's "sounds like a heavy step, maybe like a heavy step of a shambler or an
// ogre ... a generic [...] concrete impact sound that is short and [...] normal dull impact against a wall") A wall
// kick's: a short dull impact of a sole on a hard wall (Misc/quakevr/make_wallkick_sounds.py), 0.13 s.
constexpr Set wallKickSet = {{"vr/wallkick1.wav", "vr/wallkick2.wav", "vr/wallkick3.wav", "vr/wallkick4.wav"}, 4};
// (ropecut) A rope cut by a blade: its fibres ripped (the worn backpack's rip).
constexpr Set ropeCutSet = {{"vr/pack_rip.wav"}, 1};
// clang-format on

// How loud each material's recordings play (their loudness is matched by weight in make_physics_sounds.py).
constexpr float materialGain[materialCount] = {0.f, 1.f, 0.85f, 1.f, 1.f, 0.9f, 0.9f, 0.9f};

// A set's recordings' precache indices (this server's; 0: not precached) and the one played last.
struct Indices
{
    za::Array<int, 5> index{};
    int               last{-1};
};

// A prop's sound state, by its edict number.
struct Body
{
    double      lastHit{-1e9}; // the server's time of its last impact sound
    float       lastVolume{0.f};
    za::U32     slideFrame{0};   // the last frame it slid (frameEnd's count)
    double      slideSince{0.0}; // the server's time it began to slide (in a row)
    bool        scraping{false};
    int         channel{0}; // the next grain's (scrapeChannels)
    double      nextGrain{0.0};
    double      lastSlide{-1e9};     // a body's (slide's `body`): the server's time it last slid
    double      scrapeStopped{-1e9}; // the server's time its last scrape stopped
    int         knocks{0};           // impact sounds played since the map began (the tests: info)
    double      ropeNext{0.0};       // a climbable chain's: the server's time its next clink may play (chainMoves)
    double      ropeGrabNext{0.0};   // a climbable rope's: the server's time its next grip's sound may play (ropeGrab)
    const char* ropeLast{""};        // its last one's recording (the tests: ropeSoundInfo)
    int         ropeClinks{0}; // (ropes8b) a climbable chain's clinks so far (chainMoves; the tests: ropeSoundInfo)
    int         ropeSounds{0};
};

struct Hit
{
    int       num;
    Material  material;
    float     mass, speed;
    glm::vec3 at;
    float     volume;
    bool      body; // a ragdoll's or a corpse's (hit)
};

struct Slide
{
    int       num;
    Material  material;
    float     mass, slip, press;
    glm::vec3 at;
    bool      body;
};

// The server's state (the main thread): the precache indices, the props' sound state, this frame's hits and slides.
struct PhyssoundState
{
    Indices           impacts[materialCount][3];
    Indices           scrapes[materialCount];
    Indices           grabs[static_cast<int>(GrabKind::Count)];
    Indices           plants; // (plantSet, thudSet)
    Indices           thuds;
    Indices           ropeCuts;  // (ropeCutSet)
    Indices           wallKicks; // (wallKickSet)
    za::Vector<Body>  bodies;    // by edict number
    za::Vector<int>   scraping;  // the props scraping now
    za::Vector<Hit>   hits;      // this frame's, the hardest per prop
    za::Vector<Slide> slides;    // this frame's
    za::U32           frames{1};
    int               played{0}, skipped{0}; // the frame's impacts (vr_debug_physsound 2)
};
PhyssoundState state;

// The client's own impacts (localImpact): each recording's sound (null: not found yet), and whose turn it is.
struct LocalSounds
{
    sfx_t* impacts[materialCount][3][5]{};
    int    turn{0};
};
LocalSounds localSounds; // seat-shared: the recordings are the one sound system's, whichever seat hears them

// The frame's buffers (the main thread).
struct PhysSoundScratch
{
    za::Vector<int> stillScraping; // (frameEnd)
    auto            members()
    {
        return qvr::mem::list(stillScraping);
    }
};
mem::Scratch<PhysSoundScratch> physsoundScratch{"physsound"};

[[nodiscard]] bool debug(int level = 1)
{
    return vr_debug_physsound.value >= static_cast<float>(level);
}

[[nodiscard]] float master()
{
    return za::clamp(vr_physsound.value, 0.f, 1.f);
}

// A body's (a ragdoll's, a pushable corpse's) knocks and drags: vr_physsound_bodies loud, and a living monster's down
// as a ragdoll (knocked down, thrown, falling: its slot a corpse's, vr_box3d_step.cpp soundHits) vr_physsound_living
// times that.
[[nodiscard]] float bodyGain(int num)
{
    const float          gain   = za::clamp(vr_physsound_bodies.value, 0.f, 2.f);
    const edict_t* const ent    = num > 0 && num < qcvm->num_edicts ? EDICT_NUM(num) : nullptr;
    const bool           living = ent && !ent->free && ent->v.health > 0.f && ent->v.deadflag == 0.f;
    return living ? gain * za::clamp(vr_physsound_living.value, 0.f, 2.f) : gain;
}

[[nodiscard]] Body& bodyOf(int num)
{
    if (num >= static_cast<int>(state.bodies.size()))
    {
        state.bodies.resize(static_cast<za::SizeT>(num) + 64);
    }
    return state.bodies[num];
}

// As PF_precache_sound, while the server loads (the names are literals: they outlive the server).
int precacheName(const char* name)
{
    for (int i = 1; i < MAX_SOUNDS; i++)
    {
        if (!sv.sound_precache[i])
        {
            sv.sound_precache[i] = name;
        }
        if (!ZA_STRCMP(sv.sound_precache[i], name))
        {
            return i;
        }
    }
    return 0;
}

void precacheSet(const Set& set, Indices& out)
{
    out = Indices{};
    for (int k = 0; k < set.count; k++)
    {
        out.index[k] = precacheName(set.files[k]);
    }
}

// One of a set's recordings at random, never the one played last: its precache index (0: none), its name in `name`.
// The recordings' and pitches' picks (audible only): a stream of their own, not the C library's rand().
za::U32 pickState = 0xC2B2AE35u;

[[nodiscard]] int pick(const Set& set, Indices& ind, const char** name = nullptr)
{
    if (set.count <= 0)
    {
        return 0;
    }
    int k = set.count > 1 ? static_cast<int>(vrand::xorshift32(pickState) %
                                             static_cast<za::U32>(ind.last >= 0 ? set.count - 1 : set.count))
                          : 0;
    if (ind.last >= 0 && set.count > 1 && k >= ind.last)
    {
        k++;
    }
    ind.last = k;
    if (name)
    {
        *name = set.files[k];
    }
    return ind.index[k];
}

// A sound from entity `ent` on `channel` (0: any free one) at `at`, as SV_StartSound sends it (by precache index), at
// playback rate `pitch` (1 as recorded).
bool emit(int ent, int channel, int index, float volume, float attenuation, const glm::vec3& at, float pitch = 1.f)
{
    const int vol = static_cast<int>(za::lround(za::clamp(volume, 0.f, 1.f) * 255.f));
    if (index <= 0 || vol <= 0)
    {
        return false;
    }
    const vec3_t origin{at.x, at.y, at.z};
    if (!SV_WriteSound(&sv.datagram, ent, channel, index, vol, attenuation, origin, pitch))
    {
        return false;
    }
    VR_BroadcastMessageEnd(); // a boundary (vr_server.cpp)
    return true;
}

// A random playback rate within vr_snd_pitch_jitter percent of 1 (the impacts: one recording less alike each time).
[[nodiscard]] float jitter()
{
    const float pct = za::clamp(vr_snd_pitch_jitter.value, 0.f, 25.f);
    return 1.f + (vrand::xorshift01(pickState) * 2.f - 1.f) * pct * 0.01f;
}

// What entity `ent` plays on `channel` stopped (svc_stopsound: an entity under 8192).
void stop(int ent, int channel)
{
    if (ent < 8192 && sv.datagram.cursize <= MAX_DATAGRAM - 8)
    {
        MSG_WriteByte(&sv.datagram, svc_stopsound);
        MSG_WriteShort(&sv.datagram, (ent << 3) | channel);
        VR_BroadcastMessageEnd(); // a boundary (vr_server.cpp)
    }
}

[[nodiscard]] int weightOf(float mass)
{
    return mass < lightMass ? 0 : mass < heavyMass ? 1 : 2;
}

// Heavier is louder: 0.5 at 0.1 kg and less, 0.7 at 1 kg, all of it from 20 kg.
[[nodiscard]] float massGain(float mass)
{
    return za::clamp(0.7f + 0.1f * za::log(za::max(mass, 0.01f)), 0.5f, 1.f);
}

// How far `v` is from `lo` to `hi` (0 .. 1).
[[nodiscard]] float ramp(float v, float lo, float hi)
{
    return za::clamp((v - lo) / za::max(hi - lo, 0.01f), 0.f, 1.f);
}

[[nodiscard]] float impactVolume(Material m, float mass, float speed)
{
    const float lo = za::max(vr_physsound_min_speed.value, 0.f);
    if (speed < lo)
    {
        return 0.f;
    }
    const float t = ramp(speed, lo, vr_physsound_full_speed.value);
    return master() * za::max(vr_physsound_impact.value, 0.f) * materialGain[static_cast<int>(m)] * massGain(mass) *
           (0.1f + 0.9f * t);
}

[[nodiscard]] float scrapeVolume(Material m, float mass, float slip, float press)
{
    const float lo = za::max(vr_physsound_scrape_min.value, 0.f);
    if (slip < lo || press < 0.2f)
    {
        return 0.f;
    }
    const float t = ramp(slip, lo, vr_physsound_scrape_full.value);
    return master() * za::max(vr_physsound_scrape.value, 0.f) * materialGain[static_cast<int>(m)] * massGain(mass) *
           za::sqrt(za::min(press, 1.f)) * (0.15f + 0.85f * t);
}

void stopScrape(int num, Body& b, const char* why)
{
    b.scraping      = false;
    b.scrapeStopped = qcvm->time;
    for (const int ch : scrapeChannels)
    {
        stop(num, ch);
    }
    if (debug())
    {
        Con_Printf("physsound: %.2f %d scrape stops (%s)\n", qcvm->time, num, why);
    }
}

// ---- The texture under a point (the grab's hold)

// The first surface of brush model `m` the segment from `start` to `end` (the model's space) crosses where its
// texture's extents hold the crossing (RecursiveLightPoint's walk, gl_rlight.c, without the lightmaps).
const msurface_t* surfaceAlong(const qmodel_t* m, const mnode_t* node, const glm::vec3& start, const glm::vec3& end, int depth)
{
    while (node && node->contents >= 0 && depth < 256)
    {
        const mplane_t* p = node->plane;
        const glm::vec3 n{p->normal[0], p->normal[1], p->normal[2]};
        const float     front = glm::dot(start, n) - p->dist;
        const float     back  = glm::dot(end, n) - p->dist;
        if ((back < 0.f) == (front < 0.f))
        {
            node = node->children[front < 0.f];
            continue;
        }
        const glm::vec3 mid = start + (end - start) * (front / (front - back));
        if (const msurface_t* s = surfaceAlong(m, node->children[front < 0.f], start, mid, depth + 1))
        {
            return s;
        }
        const msurface_t* surf = m->surfaces + node->firstsurface;
        for (unsigned int i = 0; i < node->numsurfaces; i++, surf++)
        {
            if (!surf->texinfo || surf->texinfo->texnum < 0 || surf->texinfo->texnum >= m->numtextures ||
                !m->textures[surf->texinfo->texnum])
            {
                continue;
            }
            const float* v0 = surf->texinfo->vecs[0];
            const float* v1 = surf->texinfo->vecs[1];
            const int ds = static_cast<int>(mid.x * v0[0] + mid.y * v0[1] + mid.z * v0[2] + v0[3]) - surf->texturemins[0];
            const int dt = static_cast<int>(mid.x * v1[0] + mid.y * v1[1] + mid.z * v1[2] + v1[3]) - surf->texturemins[1];
            if (ds >= 0 && dt >= 0 && ds <= surf->extents[0] && dt <= surf->extents[1])
            {
                return surf;
            }
        }
        node = node->children[front >= 0.f];
        return surfaceAlong(m, node, mid, end, depth + 1);
    }
    return nullptr;
}

// The texture's name under the hold at `at` (world) on `ent`'s brush model (nullptr: the world's), "" if none found.
[[nodiscard]] const char* textureUnder(const glm::vec3& at, edict_t* ent)
{
    const int       index = ent ? static_cast<int>(ent->v.modelindex) : 1;
    const qmodel_t* m     = index > 0 && index < MAX_MODELS ? sv.models[index] : nullptr;
    if (!m || m->type != mod_brush || !m->nodes || !m->surfaces)
    {
        return "";
    }
    const glm::vec3 local = ent ? at - geom::vec(ent->v.origin) : at;
    const mnode_t*  head  = m->nodes + m->hulls[0].firstclipnode;
    // Down onto the top (the hold is on it, a little in from the lip); else in towards the face under the lip.
    const msurface_t* s = surfaceAlong(m, head, local + glm::vec3{0.f, 0.f, 4.f}, local - glm::vec3{0.f, 0.f, 12.f}, 0);
    return s ? m->textures[s->texinfo->texnum]->name : "";
}

[[nodiscard]] GrabKind grabKindOf(const char* texture)
{
    switch (debris::materialOf(texture))
    {
        case debris::Material::Wood:
            return GrabKind::Wood;
        case debris::Material::Metal:
            return GrabKind::Metal;
        default:
            return GrabKind::Stone;
    }
}

} // namespace

namespace qvr::physsound
{

const msurface_t* surfaceOnSegment(const qmodel_t* m, const glm::vec3& start, const glm::vec3& end)
{
    if (!m || m->type != mod_brush || !m->nodes || !m->surfaces)
    {
        return nullptr;
    }
    return surfaceAlong(m, m->nodes + m->hulls[0].firstclipnode, start, end, 0);
}

Material materialOfTexture(const char* texture)
{
    switch (blastcarve::materialOf(texture))
    {
        case blastcarve::Material::Wood:
            return Material::Wood;
        case blastcarve::Material::Metal:
            return Material::Metal;
        case blastcarve::Material::Brick:
            return Material::Brick;
        case blastcarve::Material::Dirt:
            return Material::Dirt;
        case blastcarve::Material::Stone:
        case blastcarve::Material::Rock:
            return Material::Stone;
        case blastcarve::Material::Unknown:
        case blastcarve::Material::Count:
            break;
    }
    switch (debris::materialOf(texture))
    {
        case debris::Material::Wood:
            return Material::Wood;
        case debris::Material::Metal:
            return Material::Metal;
        case debris::Material::Brick:
            return Material::Brick;
        case debris::Material::Natural:
            return Material::Dirt;
        default:
            return Material::Stone;
    }
}

const char* breakSound(Material material, const glm::vec3& at, float volume)
{
    const int m = static_cast<int>(material);
    volume *= master() * materialGain[m];
    if (material == Material::None || volume <= 0.f || !sv.active)
    {
        return "";
    }
    const char* name = "";
    return emit(0, 0, pick(impactSets[m][2], state.impacts[m][2], &name), volume, 1.f, at, jitter()) ? name : "";
}

void localPrecache()
{
    for (int m = 0; m < materialCount; m++)
    {
        for (int w = 0; w < 3; w++)
        {
            for (int i = 0; i < impactSets[m][w].count; i++)
            {
                localSounds.impacts[m][w][i] = S_PrecacheSound(impactSets[m][w].files[i]);
            }
        }
    }
}

void localImpact(Material material, int weight, const glm::vec3& at, float volume, float pitch)
{
    const int  m   = static_cast<int>(material);
    const int  w   = za::clamp(weight, 0, 2);
    const Set& set = impactSets[m][w];
    volume *= master() * materialGain[m];
    if (set.count <= 0 || volume <= 0.f)
    {
        return;
    }
    const int k   = localSounds.turn++ % set.count;
    sfx_t*&   sfx = localSounds.impacts[m][w][k];
    if (!sfx)
    {
        sfx = S_PrecacheSound(set.files[k]); // (no localPrecache yet: a client that joined in the middle of a map)
    }
    if (sfx)
    {
        vec3_t org{at.x, at.y, at.z};
        S_StartSoundPitch(0, 0, sfx, org, za::min(volume, 1.f), 1.5f, pitch);
    }
}

Material materialOf(edict_t* ent, const qmodel_t* model)
{
    if (!model)
    {
        return Material::None;
    }
    // A door blown off its hinges and its pieces (vr_geomoddoors.hpp) sound as what the door is made of. (yardmaps, his
    // note vrdestruct_2026-12-12_20-58-26: a wooden door's "debris colliding is very kind of like glass": the pieces,
    // alias models of no kind known here, fell through to the pickups' metal and played its light knocks; a whole
    // door's body, a brush model, was a crate's wood whatever it was made of.)
    char doorTexture[16];
    if (geomoddoors::bodyTexture(ent, doorTexture))
    {
        return materialOfTexture(doorTexture);
    }
    const auto& info = modelmeta::get(model);
    if (model->type == mod_brush)
    {
        // The ammo boxes (shells, nails, rockets, cells), the health boxes (b_bh10, b_bh25, b_bh100) and the explosive
        // boxes (b_explob, b_exbox2: metal drums, QC VR_Prop_Metal) are metal; any other box a map carries (a crate) wood.
        if (info.has(modelmeta::Trait::ShellBox) || info.has(modelmeta::Trait::NailBox) ||
            info.has(modelmeta::Trait::RocketBox) || info.has(modelmeta::Trait::BatteryBox) ||
            info.has(modelmeta::Trait::HealthBox) || info.has(modelmeta::Trait::ExplosiveBox) ||
            info.has(modelmeta::Trait::ExplosiveCrate))
        {
            return Material::Metal;
        }
        return Material::Wood;
    }
    if (info.is(modelmeta::Id::Grenade) || info.is(modelmeta::Id::Mervup) || info.is(modelmeta::Id::Proxbomb))
    {
        return Material::None; // (QC vr_grenade.qc's bounce: weapons/bounce.wav)
    }
    if (info.has(modelmeta::Trait::LiveShell))
    {
        return Material::None; // (QC vr_reload.qc's tink: the spent shells' vr/shell_tink*.wav)
    }
    if (info.is(modelmeta::Id::VrExplosionDebris))
    {
        return Material::None; // an explosion's chunks land silently (vr_explosiondebris.cpp)
    }
    if (info.has(modelmeta::Trait::Magazine) || info.has(modelmeta::Trait::LiveRound))
    {
        return Material::Metal; // a magazine: a steel box (a cell: a steel can)
    }
    if (info.is(modelmeta::Id::VrTooth))
    {
        return Material::Stone; // a knocked-out tooth (QC vr_smallgibs.qc): a small hard click
    }
    if (info.has(modelmeta::Trait::Rock))
    {
        return Material::Stone;
    }
    if (info.has(modelmeta::Trait::Brick))
    {
        return Material::Brick;
    }
    if (info.is(modelmeta::Id::Vrtorch) || info.has(modelmeta::Trait::Crate) || info.has(modelmeta::Trait::Plank))
    {
        return Material::Wood; // (a wall torch; the crates and what they break into: make_crates.py)
    }
    if (info.has(modelmeta::Trait::ContainsBackpack) || info.is(modelmeta::Id::VrDynamite) ||
        info.is(modelmeta::Id::VrDynbundle))
    {
        return Material::Soft;
    }
    if (info.has(modelmeta::Trait::Gib) || info.has(modelmeta::Trait::Head) || info.has(modelmeta::Trait::ZombieGib) ||
        info.has(modelmeta::Trait::Limb))
    {
        return Material::Flesh;
    }
    const char* klass  = ent ? PR_GetString(ent->v.classname) : "";
    const bool  gib    = ent && (static_cast<int>(ent->v.flags) & physics::FL_FORCEGRABBABLE) &&
                         !(static_cast<int>(ent->v.flags) & FL_ITEM);
    const bool  weapon = !ZA_STRCMP(klass, "thrown_weapon") || !ZA_STRNCMP(klass, "weapon_", 7) ||
                         !ZA_STRNCMP(klass, "item_key", 8) || info.has(modelmeta::Trait::WorldWeapon) ||
                         info.has(modelmeta::Trait::WeaponItem) || info.has(modelmeta::Trait::ViewWeapon) ||
                         !ZA_STRCMP(model->name, "progs/bayonet.mdl"); // (wpnany: a loose bayonet, a blade: his
    // note vrtesthall_2026-12-03_01-24-15, "flashy sounds when it hits walls ... should make a metallic sound")
    if (weapon || !gib)
    {
        return Material::Metal; // guns and blades, keys, armour, the flashlight, the other pickups
    }
    return Material::Flesh; // gibs and heads
}

const char* materialName(Material m)
{
    switch (m)
    {
        case Material::Wood:
            return "wood";
        case Material::Metal:
            return "metal";
        case Material::Stone:
            return "stone";
        case Material::Brick:
            return "brick";
        case Material::Soft:
            return "soft";
        case Material::Flesh:
            return "flesh";
        case Material::Dirt:
            return "dirt";
        default:
            return "none";
    }
}

void precache()
{
    state.bodies.clear();
    state.scraping.clear();
    state.hits.clear();
    state.slides.clear();
    for (int m = 0; m < materialCount; m++)
    {
        for (auto& w : state.impacts[m])
        {
            w = Indices{};
        }
        state.scrapes[m] = Indices{};
    }
    for (auto& g : state.grabs)
    {
        g = Indices{};
    }
    state.plants   = Indices{};
    state.thuds    = Indices{};
    state.ropeCuts = Indices{};
    if (!progs::bindings().isVrProgs || sv.state != ss_loading)
    {
        return;
    }
    for (int m = 0; m < materialCount; m++)
    {
        for (int w = 0; w < 3; w++)
        {
            precacheSet(impactSets[m][w], state.impacts[m][w]);
        }
        precacheSet(scrapeSets[m], state.scrapes[m]);
    }
    for (int g = 0; g < static_cast<int>(GrabKind::Count); g++)
    {
        precacheSet(grabSets[g], state.grabs[g]);
    }
    precacheSet(plantSet, state.plants);
    precacheSet(thudSet, state.thuds);
    precacheSet(ropeCutSet, state.ropeCuts);
    precacheSet(wallKickSet, state.wallKicks);
}

int precacheOne(const char* name)
{
    return progs::bindings().isVrProgs && sv.state == ss_loading ? precacheName(name) : 0;
}

bool emitSound(int ent, int channel, int index, float volume, float attenuation, const glm::vec3& at, float pitch)
{
    return emit(ent, channel, index, volume, attenuation, at, pitch);
}

float jitterPitch()
{
    return jitter();
}

void hit(int num, Material material, float mass, float speed, const glm::vec3& at, bool body)
{
    if (material == Material::None || master() <= 0.f || speed < vr_physsound_min_speed.value ||
        (body && (vr_physsound_bodies.value <= 0.f || speed < vr_physsound_body_min_speed.value)))
    {
        return;
    }
    for (Hit& h : state.hits)
    {
        if (h.num == num)
        {
            // The loudest (a ragdoll's: of its parts, the heavier part's at a like speed; a prop's: the hardest).
            if (impactVolume(material, mass, speed) > impactVolume(h.material, h.mass, h.speed))
            {
                h.speed = speed;
                h.mass  = mass;
                h.at    = at;
            }
            return;
        }
    }
    state.hits.pushBack({num, material, mass, speed, at, 0.f, body});
}

float info(int num, int what)
{
    if (num <= 0 || num >= static_cast<int>(state.bodies.size()) || state.bodies[num].knocks == 0)
    {
        return what == 1 ? -1.f : 0.f;
    }
    const Body& b = state.bodies[num];
    return what == 0 ? static_cast<float>(b.knocks) : what == 1 ? static_cast<float>(b.lastHit) : b.lastVolume;
}

bool scrapesWanted()
{
    return master() > 0.f && vr_physsound_scrape.value > 0.f;
}

void slide(int num, Material material, float mass, float slip, float press, const glm::vec3& at, bool body)
{
    if (material != Material::None)
    {
        state.slides.pushBack({num, material, mass, slip, press, at, body});
    }
}

// The QC's VR_Stealth_PropNoise, looked up once per progs loaded.
const dprograms_t* stealthFnProgs = nullptr;
func_t             stealthFn      = 0;

// A played knock is a noise the monsters may hear (QC vr_stealth.qc VR_Stealth_PropNoise; the stealth AI): the QC
// globals it may clobber put back after (as vr_box3d.cpp's QcCallGuard).
void stealthNoise(int num, float volume)
{
    if (stealthFnProgs != qcvm->progs)
    {
        stealthFnProgs = qcvm->progs;
        stealthFn      = progs::findFunction("VR_Stealth_PropNoise");
    }
    const func_t fn = stealthFn;
    if (!fn || vr_ai_enhanced.value == 0.f || vr_stealth_noise.value == 0.f)
    {
        return;
    }
    globalvars_t saved;
    ZA_MEMCPY(&saved, pr_global_struct, sizeof saved);
    pr_global_struct->time = qcvm->time;
    G_INT(OFS_PARM0)       = EDICT_TO_PROG(EDICT_NUM(num));
    G_FLOAT(OFS_PARM1)     = volume;
    PR_ExecuteProgram(fn);
    globalvars_t& g = *pr_global_struct;
    ZA_MEMCPY(g.pad, saved.pad, sizeof g.pad);
    g.self             = saved.self;
    g.other            = saved.other;
    g.msg_entity       = saved.msg_entity;
    g.trace_allsolid   = saved.trace_allsolid;
    g.trace_startsolid = saved.trace_startsolid;
    g.trace_fraction   = saved.trace_fraction;
    VectorCopy(saved.trace_endpos, g.trace_endpos);
    VectorCopy(saved.trace_plane_normal, g.trace_plane_normal);
    g.trace_plane_dist = saved.trace_plane_dist;
    g.trace_ent        = saved.trace_ent;
    g.trace_inopen     = saved.trace_inopen;
    g.trace_inwater    = saved.trace_inwater;
}

void frameEnd()
{
    QVR_PROFILE("physics sounds");
    const double  now   = qcvm->time;
    const za::U32 frame = state.frames;

    // The hits, the loudest first.
    za::Vector<Hit>& hits = state.hits;
    for (Hit& h : hits)
    {
        h.volume = impactVolume(h.material, h.mass, h.speed) * (h.body ? bodyGain(h.num) : 1.f);
    }
    za::quickSort(hits.begin(), hits.end(), [](const Hit& a, const Hit& b) {
        return a.volume > b.volume || (a.volume == b.volume && a.num < b.num);
    });
    int played = 0;
    for (const Hit& h : hits)
    {
        if (h.volume <= 0.005f || h.num >= qcvm->num_edicts || EDICT_NUM(h.num)->free)
        {
            continue;
        }
        Body& b = bodyOf(h.num);
        // A living one down as a ragdoll whose strike smashed (QC VR_RagSmash: its flesh hit and a thud, this frame or
        // within its cooldown): the smash is its sound, not a knock too. (A corpse's knock plays as before.)
        edict_t* const ent = EDICT_NUM(h.num);
        if (h.body && ent->v.health > 0.f &&
            progs::fieldFloatOr(ent, progs::fields().vr_rsmash_next, 0.f) > static_cast<float>(now))
        {
            state.skipped++;
            if (debug(2))
            {
                Con_Printf("physsound: %.2f %d flesh hit at %.1f m/s skipped (its smash sounds it)\n",
                           qcvm->time,
                           h.num,
                           h.speed);
            }
            continue;
        }
        // Too soon after its last knock (unless twice as loud); or, a little later, a bounce's tail (a small hop after
        // a landing: far quieter than the knock).
        const double since = now - b.lastHit;
        // (A body: longer, for all its parts: a pile settling, a ragdoll's limbs flopping, knock once.)
        const float interval = za::max(vr_physsound_interval.value, 0.f) * (h.body ? bodyIntervals : 1.f);
        const bool  soon     = since < interval && h.volume < 2.f * b.lastVolume;
        const bool  bounce   = since < bounceWindow * interval && h.volume < bounceShare * b.lastVolume;
        if (played >= maxImpactsAFrame || soon || bounce)
        {
            state.skipped++;
            if (debug(2))
            {
                Con_Printf("physsound: %.2f %d %s hit at %.1f m/s skipped (%s)\n",
                           qcvm->time,
                           h.num,
                           materialName(h.material),
                           h.speed,
                           played >= maxImpactsAFrame ? "a frame's most"
                           : soon                     ? "too soon after its last"
                                                      : "a bounce after its knock");
            }
            continue;
        }
        const int   m           = static_cast<int>(h.material);
        const int   w           = weightOf(h.mass);
        const char* name        = "";
        const int   index       = pick(impactSets[m][w], state.impacts[m][w], &name);
        const float attenuation = h.volume > 0.35f ? 1.f : 1.5f;
        if (!emit(h.num, 0, index, h.volume, attenuation, h.at, jitter()))
        {
            continue;
        }
        played++;
        state.played++;
        b.lastHit    = now;
        b.lastVolume = h.volume;
        b.knocks++;
        stealthNoise(h.num, h.volume);
        if (debug())
        {
            Con_Printf("physsound: %.2f %d %s impact %s%s (%.1f kg, %s) at %.2f m/s: volume %.2f\n",
                       qcvm->time,
                       h.num,
                       PR_GetString(EDICT_NUM(h.num)->v.classname),
                       materialName(h.material),
                       h.body ? " body" : "",
                       h.mass,
                       w == 0   ? "light"
                       : w == 1 ? "medium"
                                : "heavy",
                       h.speed,
                       h.volume);
        }
    }
    hits.clear();

    // The slides: scrapes started and carried on.
    int grains = 0;
    for (const Slide& s : state.slides)
    {
        Body& b = bodyOf(s.num);
        if (b.slideFrame + 1 != frame && !(s.body && now - b.lastSlide <= bodySlideGrace))
        {
            b.slideSince = now;
        }
        b.slideFrame = frame;
        if (s.body)
        {
            b.lastSlide = now;
        }
        const float volume = scrapeVolume(s.material, s.mass, s.slip, s.press) *
                             (s.body ? bodyGain(s.num) * bodyScrapeGain : 1.f);
        if (volume <= 0.01f)
        {
            b.slideFrame = 0; // (not sliding enough: as if it didn't)
            continue;
        }
        if (!b.scraping)
        {
            if (now - b.slideSince < (s.body ? bodyScrapeDelay : scrapeDelay) - 1e-4 || volume < scrapeStartVolume ||
                (s.body && now - b.scrapeStopped < bodyScrapeGap))
            {
                continue;
            }
            b.scraping  = true;
            b.nextGrain = now;
            b.channel   = 0;
            state.scraping.pushBack(s.num);
            if (debug())
            {
                Con_Printf("physsound: %.2f %d %s scrape starts, %s at %.2f m/s (pressed %.2f): volume %.2f\n",
                           qcvm->time,
                           s.num,
                           PR_GetString(EDICT_NUM(s.num)->v.classname),
                           materialName(s.material),
                           s.slip,
                           s.press,
                           volume);
            }
        }
        if (now + 1e-4 >= b.nextGrain && grains < maxGrainsAFrame)
        {
            const int m = static_cast<int>(s.material);
            if (emit(s.num, scrapeChannels[b.channel], pick(scrapeSets[m], state.scrapes[m]), volume, 1.f, s.at))
            {
                grains++;
                b.channel ^= 1;
                b.nextGrain = now + grainLength - grainFade;
                if (debug(2))
                {
                    Con_Printf("physsound: %.2f %d scrape grain at %.2f m/s: volume %.2f\n", qcvm->time, s.num, s.slip, volume);
                }
            }
        }
    }
    state.slides.clear();

    // The scrapes whose prop didn't slide this frame stop.
    za::Vector<int>& still = physsoundScratch.stillScraping;
    still.clear();
    for (const int num : state.scraping)
    {
        Body& b = bodyOf(num);
        if (!b.scraping)
        {
            continue;
        }
        const bool gone = num >= qcvm->num_edicts || EDICT_NUM(num)->free || master() <= 0.f;
        if (!gone && b.slideFrame != frame && qcvm->time - b.lastSlide <= bodySlideGrace)
        {
            still.pushBack(num); // (a body: its parts' contacts come and go)
            continue;
        }
        if (b.slideFrame != frame || gone)
        {
            stopScrape(num, b, b.slideFrame != frame ? "not sliding" : "gone");
            continue;
        }
        still.pushBack(num);
    }
    state.scraping.swap(still);
    state.frames++;
}

void grab(edict_t* player, const glm::vec3& at, edict_t* holdEnt)
{
    const float volume = master() * za::max(vr_physsound_grab.value, 0.f);
    if (volume <= 0.f || !sv.active)
    {
        return;
    }
    const char*    texture = textureUnder(at, holdEnt);
    const GrabKind kind    = grabKindOf(texture);
    const int      k       = static_cast<int>(kind);
    // From the world, at the hold: heard there (the player's own entity is heard in both ears alike).
    emit(0, 0, pick(grabSets[k], state.grabs[k]), volume, 2.f, at);
    if (debug())
    {
        Con_Printf("physsound: %.2f %d grabs a hold on %s (%s): %s, volume %.2f\n",
                   qcvm->time,
                   player ? NUM_FOR_EDICT(player) : 0,
                   texture[0] ? texture : "?",
                   holdEnt ? PR_GetString(holdEnt->v.classname) : "the world",
                   kind == GrabKind::Wood    ? "wood"
                   : kind == GrabKind::Metal ? "metal"
                                             : "stone",
                   volume);
    }
}

namespace
{
// A foot meeting the world or a brush entity at `at`: a wall jump's (`wall`: wallKick) or a stomp's on the floor.
const char* footKnock(edict_t* player, const glm::vec3& at, const glm::vec3& normal, edict_t* wallEnt, float volume, int& played, bool wall)
{
    played = 0;
    volume *= master();
    if (volume <= 0.f || !sv.active)
    {
        return "";
    }
    // The texture under the foot: into the wall's face from just off it (grab's walk, along the facing).
    const int         index   = wallEnt ? static_cast<int>(wallEnt->v.modelindex) : 1;
    const qmodel_t*   m       = index > 0 && index < MAX_MODELS ? sv.models[index] : nullptr;
    const glm::vec3   local   = wallEnt ? at - geom::vec(wallEnt->v.origin) : at;
    const msurface_t* s       = surfaceOnSegment(m, local + normal * 4.f, local - normal * 12.f);
    const char*       texture = s && s->texinfo && s->texinfo->texnum >= 0 && s->texinfo->texnum < m->numtextures &&
                                        m->textures[s->texinfo->texnum]
                                    ? m->textures[s->texinfo->texnum]->name
                                    : "";
    const GrabKind    kind    = grabKindOf(texture);
    if (wall)
    {
        // (impacts) A wall jump's: the sole's short dull impact on a hard wall; on wood or metal its knock, lighter.
        played += emit(0, 0, pick(wallKickSet, state.wallKicks), volume, 1.f, at, jitter()) ? 1 : 0;
        if (kind != GrabKind::Stone)
        {
            const int mat = static_cast<int>(kind == GrabKind::Wood ? Material::Wood : Material::Metal);
            played += emit(0, 0, pick(impactSets[mat][1], state.impacts[mat][1]), volume * 0.5f, 1.f, at, jitter()) ? 1 : 0;
        }
    }
    else
    {
        // (walljump3) A stomp's: the boot planted hard, and under it the material's heavy knock (wood, metal) or a
        // heavy step's thud (stone), from the world at the contact: always solid.
        played += emit(0, 0, pick(plantSet, state.plants), volume, 1.f, at, jitter()) ? 1 : 0;
        if (kind == GrabKind::Stone)
        {
            played += emit(0, 0, pick(thudSet, state.thuds), volume * 0.8f, 1.f, at, jitter()) ? 1 : 0;
        }
        else
        {
            const int mat = static_cast<int>(kind == GrabKind::Wood ? Material::Wood : Material::Metal);
            played += emit(0, 0, pick(impactSets[mat][2], state.impacts[mat][2]), volume * 0.8f, 1.f, at, jitter()) ? 1 : 0;
        }
    }
    const char* name = kind == GrabKind::Wood ? "wood" : kind == GrabKind::Metal ? "metal" : "stone";
    if (debug())
    {
        Con_Printf("physsound: %.2f %d %s %s (%s): %s, volume %.2f, %d sounds\n",
                   qcvm->time,
                   player ? NUM_FOR_EDICT(player) : 0,
                   wall ? "kicks off a wall of" : "stomps on a floor of",
                   texture[0] ? texture : "?",
                   wallEnt ? PR_GetString(wallEnt->v.classname) : "the world",
                   name,
                   volume,
                   played);
    }
    return name;
}
} // namespace

const char* wallKick(edict_t* player, const glm::vec3& at, const glm::vec3& normal, edict_t* wallEnt, float volume, int& played)
{
    return footKnock(player, at, normal, wallEnt, volume, played, true);
}

const char* wallKickOff(edict_t* player, const glm::vec3& at, edict_t* target, float volume, int& played)
{
    played = 0;
    volume *= master();
    if (volume <= 0.f || !sv.active || !target)
    {
        return "";
    }
    // (impacts) Off a big solid thing: the same short dull impact, softer, and under it a body's soft thud or a prop's
    // own material's knock.
    const int       index = static_cast<int>(target->v.modelindex);
    const qmodel_t* m     = index > 0 && index < MAX_MODELS ? sv.models[index] : nullptr;
    const bool      prop  = box3d::isBox3DProp(NUM_FOR_EDICT(target));
    const Material  mat   = prop ? materialOf(target, m) : Material::Soft;
    played += emit(0, 0, pick(wallKickSet, state.wallKicks), volume * (prop ? 0.8f : 0.6f), 1.f, at, jitter()) ? 1 : 0;
    if (mat != Material::None)
    {
        const int k = static_cast<int>(mat);
        played += emit(0, 0, pick(impactSets[k][1], state.impacts[k][1]), volume * 0.6f, 1.f, at, jitter()) ? 1 : 0;
    }
    const char* name = prop ? materialName(mat) : "body";
    if (debug())
    {
        Con_Printf("physsound: %.2f %d kicks off %d (%s): %s, volume %.2f, %d sounds\n",
                   qcvm->time,
                   player ? NUM_FOR_EDICT(player) : 0,
                   NUM_FOR_EDICT(target),
                   PR_GetString(target->v.classname),
                   name,
                   volume,
                   played);
    }
    return name;
}

bool wallKickSets(const char* material, const char*& plant, const char*& knock)
{
    // (impacts) The sole's dull impact always; on wood or metal its medium knock over it; on stone the impact alone.
    plant = wallKickSet.files[0];
    if (!Q_strcmp(material, "stone"))
    {
        knock = wallKickSet.files[0];
        return true;
    }
    const bool wood = !Q_strcmp(material, "wood");
    if (!wood && Q_strcmp(material, "metal"))
    {
        return false;
    }
    knock = impactSets[static_cast<int>(wood ? Material::Wood : Material::Metal)][1].files[0];
    return true;
}

const char* stomp(edict_t* player, const glm::vec3& at, edict_t* target, edict_t* floorEnt, float volume, int& played)
{
    played = 0;
    if (!target)
    {
        // (The floor: the boot's knock of the texture under the foot, wall jump's lookup with the floor's normal up.)
        return footKnock(player, at, glm::vec3{0.f, 0.f, 1.f}, floorEnt, volume, played, false);
    }
    volume *= master();
    if (volume <= 0.f || !sv.active)
    {
        return "";
    }
    // A body (a monster, a corpse, a ragdoll): flesh, heavy; a loose prop: its own material, heavy (a stomp is no tap).
    const int       index = static_cast<int>(target->v.modelindex);
    const qmodel_t* m     = index > 0 && index < MAX_MODELS ? sv.models[index] : nullptr;
    const Material  mat   = box3d::isBox3DProp(NUM_FOR_EDICT(target)) ? materialOf(target, m) : Material::Flesh;
    const int       k     = static_cast<int>(mat);
    if (mat == Material::None)
    {
        return "";
    }
    played += emit(0, 0, pick(impactSets[k][2], state.impacts[k][2]), volume, 1.f, at, jitter()) ? 1 : 0;
    if (debug())
    {
        Con_Printf("physsound: %.2f %d stomps on %d (%s): %s, volume %.2f, %d sounds\n",
                   qcvm->time,
                   player ? NUM_FOR_EDICT(player) : 0,
                   NUM_FOR_EDICT(target),
                   PR_GetString(target->v.classname),
                   materialName(mat),
                   volume,
                   played);
    }
    return materialName(mat);
}

namespace
{

constexpr double ropeGap = 0.15; // a rope's grips' sounds: one at most in this long (seconds; both hands at once: one)
constexpr float  ropeSlideGain    = 0.6f; // (ropes13) a slide down a rope's scrape (before vr_physsound)
constexpr int    ropeSlideChannel = 5;    // (ropes13) the player's own channel for it (QC's are 0 to 4)

// A climbable rope's sound: one of `set`'s recordings from the world at `at` (heard there, quiet: ATTN_IDLE),
// remembered for the tests.
bool ropeEmit(int rope, const Set& set, Indices& ind, float volume, const glm::vec3& at, float pitch)
{
    const char* name = "";
    if (!emit(0, 0, pick(set, ind, &name), volume, 2.f, at, pitch))
    {
        return false;
    }
    Body& b    = bodyOf(rope);
    b.ropeLast = name;
    b.ropeSounds++;
    return true;
}

[[nodiscard]] float chainVolume()
{
    return master() * za::clamp(vr_physsound_chain.value, 0.f, 1.f);
}

} // namespace

void ropeCut(int rope, const glm::vec3& at)
{
    const float volume = master();
    if (volume <= 0.f || !sv.active || rope <= 0)
    {
        return;
    }
    (void)ropeEmit(rope, ropeCutSet, state.ropeCuts, za::min(volume, 1.f), at, jitter());
}

void ropeGrab(edict_t* player, const glm::vec3& at, int rope, RopeMaterial material)
{
    const bool  chain  = material == RopeMaterial::Chain;
    const float volume = chain ? chainVolume() : master() * za::max(vr_physsound_grab.value, 0.f);
    if (volume <= 0.f || !sv.active || rope <= 0)
    {
        return;
    }
    Body& b = bodyOf(rope);
    if (qcvm->time < b.ropeGrabNext)
    {
        return;
    }
    // A chain: the metal hold's grip (its links in the fist); a rope (ropes6): the soft material's thud (the fibres in the
    // fist: a backpack's, not the stone slap it once made), a headset's grip or flat-screen play's alike.
    // (ropes7) A climbing pole: its material's grip, a metal one's or a wooden one's.
    const int     k      = static_cast<int>(material == RopeMaterial::WoodPole ? GrabKind::Wood : GrabKind::Metal);
    const int     soft   = static_cast<int>(Material::Soft);
    constexpr int medium = 1;
    const bool made = material != RopeMaterial::Rope
                          ? ropeEmit(rope, grabSets[k], state.grabs[k], volume, at, jitter())
                          : ropeEmit(rope, impactSets[soft][medium], state.impacts[soft][medium], volume, at, jitter());
    if (made)
    {
        b.ropeGrabNext = qcvm->time + ropeGap;
        // (ropeleft: no push on ropeNext, as there was over the grip: a chain climbed is knocked by the very regrabs that
        // sound, every 0.16 s, so a clink held off 0.15 s after each never played. Held still: no regrab, no clink.)
    }
    if (debug())
    {
        Con_Printf("physsound: %.2f %d grabs %s %d: %s, volume %.2f\n",
                   qcvm->time,
                   player ? NUM_FOR_EDICT(player) : 0,
                   chain                            ? "chain"
                   : material == RopeMaterial::Rope ? "rope"
                                                    : "pole",
                   rope,
                   bodyOf(rope).ropeLast,
                   volume);
    }
}

bool ropeSlideGrain(edict_t* player, int rope, RopeMaterial material)
{
    const float volume = master() * ropeSlideGain;
    if (volume <= 0.f || !sv.active || !player || rope <= 0)
    {
        return false;
    }
    const Material  m    = material == RopeMaterial::Rope       ? Material::Soft
                           : material == RopeMaterial::WoodPole ? Material::Wood
                                                                : Material::Metal;
    const int       k    = static_cast<int>(m);
    const char*     name = "";
    const glm::vec3 at{player->v.origin[0], player->v.origin[1], player->v.origin[2]};
    if (!emit(NUM_FOR_EDICT(player), ropeSlideChannel, pick(scrapeSets[k], state.scrapes[k], &name), volume, 1.f, at, jitter()))
    {
        return false;
    }
    Body& b    = bodyOf(rope);
    b.ropeLast = name;
    b.ropeSounds++;
    if (debug())
    {
        Con_Printf("physsound: %.2f %d slides down %d: %s, volume %.2f\n", qcvm->time, NUM_FOR_EDICT(player), rope, name, volume);
    }
    return true;
}

void ropeSlideStop(edict_t* player)
{
    if (player && sv.active)
    {
        stop(NUM_FOR_EDICT(player), ropeSlideChannel);
    }
}

void chainMoves(int rope, const glm::vec3& at, float speed, float jostle)
{
    // (ropes8b, his flat note 2026-11-23: a constant clink, held still on one) Its links clink as they knock: moved
    // against each other (`jostle`, vr_physsound_chain_knock), not as it swings or carries a rider round.
    const float from = za::max(vr_physsound_chain_speed.value, 1.f), knock = za::max(vr_physsound_chain_knock.value, 1.f);
    const float volume = chainVolume();
    if (volume <= 0.f || !sv.active || rope <= 0 || speed < from || jostle < knock)
    {
        return;
    }
    Body& b = bodyOf(rope);
    if (qcvm->time < b.ropeNext)
    {
        return;
    }
    // Harder: louder (a third at the threshold, all of it at four times it) and more often.
    const float   fast  = za::clamp((jostle - knock) / (3.f * knock), 0.f, 1.f);
    constexpr int light = 0; // (the light knocks: a link's)
    const int     m     = static_cast<int>(Material::Metal);
    if (ropeEmit(rope, impactSets[m][light], state.impacts[m][light], volume * (0.33f + 0.67f * fast), at, jitter()))
    {
        b.ropeNext = qcvm->time + 0.6 - 0.35 * fast;
        b.ropeClinks++;
        if (debug())
        {
            Con_Printf("physsound: %.2f chain %d clinks at %.0f u/s, its links %.0f: %s\n",
                       qcvm->time,
                       rope,
                       speed,
                       jostle,
                       b.ropeLast);
        }
    }
}

const char* ropeSoundInfo(int num, int& count, int* clinks)
{
    if (num <= 0 || num >= static_cast<int>(state.bodies.size()))
    {
        count = 0;
        if (clinks)
        {
            *clinks = 0;
        }
        return "";
    }
    count = state.bodies[num].ropeSounds;
    if (clinks)
    {
        *clinks = state.bodies[num].ropeClinks;
    }
    return state.bodies[num].ropeLast;
}

} // namespace qvr::physsound
