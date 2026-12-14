#include <stdio.h>
#include <stdlib.h>
#include "q_types.h"
#include "vr_rubble.hpp"
#include "vr_geomoddoors_frac.hpp"
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/mat3x3.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>
#include "q_limits.h"
#include "common.h"
#include "bspfile.h"
#include "mathlib.h"
#include "protocol.h"
#include "pr_comp.h"
#include "progs.h"
#include "server.h"
#include "console.h"
#include "render.h"
#include "q_sound.h"
#include "client.h"
#include "modelgen.h"
#include "gl_model.h"
#include "gl_texmgr.h"
#include "glquake.h"
#include "host.h"
#include "vr_engine_render.hpp"
#include "vr_alloccount.h"
// vr_walltorch.cpp -- wall torches taken off their walls: the engine's side (see vr_walltorch.hpp; QC vr_walltorch.qc;
// docs/vr-port/archive/ROUND21.md, "Wall torches you can take").

#include "vr_agarmor.hpp"
#include "vr_adguns.hpp"
#include "vr_modelmetadata.hpp"
#include "vr_walltorch.hpp"
#include "vr_limbmodel.hpp"
#include "vr_admelee.hpp"
#include "vr_adguns.hpp"
#include "vr_adweapons.hpp"

extern "C" byte* VR_AdArmedModelFile(const char* name, unsigned int* path_id); // (vr_monstermods.cpp)

#include "cvars/vr_cvars_burn.hpp"
#include "cvars/vr_cvars_misc_w.hpp"
#include "tunables/vr_tunables_misc_f.hpp"
#include "tunables/vr_tunables_misc_w.hpp"
#include "vr_held.hpp"
#include "vr_hands.hpp"
#include "vr_main.hpp"
#include "vr_profile.hpp"
#include "vr_particles.hpp"
#include "vr_fireparticles.hpp"
#include "vr_flamewobble.hpp"
#include "Zancle/Math/Abs.hpp"
#include "vr_progs.hpp"
#include "vr_selfcollide.hpp"
#include "vr_geom.hpp"

#include "Zancle/Algorithm/AnyOf.hpp"
#include "Zancle/Container/AnkerlUnorderedDense.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Ceil.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Exp.hpp"
#include "Zancle/Math/Fmod.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Pow.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/String/String.hpp"
#include "Zancle/Base/Memcmp.hpp"
#include "Zancle/Base/Memcpy.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "vr_api_core.h"
#include "vr_api_fs.h"
#include "vr_api_proto.h"
#include "cmd.h"


using namespace qvr;

namespace
{

constexpr const char* stickModelName = "progs/vrtorch.mdl";      // a taken torch (make_walltorch.py)
constexpr const char* wallModelName  = "progs/flame.mdl";        // a torch on its wall (id's)
constexpr const char* fireModelName  = "progs/vrtorch_fire.mdl"; // id's torch's flame alone, made from its file
constexpr const char* crackleName    = "ambience/fire1.wav"; // the torches' crackle (misc.qc FireAmbient; QC plays it
constexpr float       crackleVolume  = 0.5f;                 // on a taken torch at this volume: vr_walltorch.qc)
constexpr int         fireLevels     = 16;                   // the stick's frames 1..16: its fire in sixteenths
constexpr int         wallFrame      = 17;                   // the stick's frame on its wall (a full fire)

// The stick's skin is laid out as the wall torch's Quake VR loads (quakevr/progs/flame.mdl, make_walltorch.py): its skin
// is copied in as the stick loads, but for our corner (the pit's embers, empty in it), and charred down to this row for
// the burnt-out skin (the head). Only a flame.mdl of that torch's shape (its vertices and triangles) gives its skin.
constexpr int ownS0 = 129, ownT0 = 2, ownS1 = 149, ownT1 = 30;
constexpr int charredTo = 72;
constexpr int wallVerts = 134, wallTris = 132;

// The stick's head (stickHeadX: vr_walltorch.hpp).
using walltorch::stickHeadX;
constexpr glm::vec3 stickHead{stickHeadX, 0.f, 0.f};
// Id's torch (flame.mdl, upright): its flame rises from z 1.28 (the cup), and its light is at z 20 (vr_emissive.cpp).
constexpr float fireBase  = 1.28f;
constexpr float fireLight = 20.f;

// The flame leans away from the way the head moves: this much (tangent) per unit/s, at most 40 degrees, the head's
// speed eased over 0.08 s.
constexpr float leanPerSpeed = 1.f / 500.f;
constexpr float leanMost     = 0.84f;

// The torch head: its lit end is fixed on the stick; burning drips use the head's rim.
constexpr float headHigh = 1.8f, headRadius = 2.2f;
// Swung fast, the flame flattens and stretches back over this speed of the head (units/s), and leans further.
constexpr float flattenFrom = 100.f, flattenTo = 450.f;
constexpr float flattenLean     = 0.5f;   // (tangent) more lean at most, flattened
constexpr float smokePerSecond  = 3.f;    // puffs a second at a full fire (vr_walltorch_smoke 1)
constexpr float smokeRange      = 1200.f; // units from the eye beyond which no torch smokes
constexpr float flameTopDefault = 22.f;   // id's torch's flame's top over its foot, if its model gives none

struct Taken
{
    glm::vec3               wall{0.f}; // where it hung (its crackle is there): last seen on its wall, else its baseline
    bool                    wallKnown = false;
    glm::vec3               head{0.f};   // the stick's head, last frame
    glm::vec3               player{0.f}; // separates locomotion from motion of the holding hand
    glm::vec3               vel{0.f};    // its velocity, eased
    double                  time = -1.0; // when the head was last placed (-1: not lit)
    glm::vec3               fire{0.f};   // its light's place (in the flame, over its middle)
    glm::vec3               foot{0.f};   // the flame's foot and its tip
    glm::vec3               tip{0.f};
    float                   level     = 0.f; // its fire, 0..1
    unsigned                stamp     = 0;   // the frame it was last seen taken
    float                   light     = 0.f; // its light's brightness (its fire; more upside down)
    float                   smokeOwed = 0.f; // smoke and drips due (fractions carried to the next frame)
    float                   dripOwed  = 0.f;
    selfcollide::FlameTouch touch;              // its flame against you (held by you, vr_burn_self or vr_burn_drop on)
    int                     touchFrame = -1000; // host_framecount it was worked out
};

// A flame, as drawn: its foot, the way up (leaning), its own frame (x: back along the swing or the stick, z: up), its
// size (as Ironwail's scale) and its own scale on top (flattened and stretched back), its height, how far the torch is
// upside down (0..1).
struct Flame
{
    glm::vec3 foot{0.f};
    glm::vec3 up{0.f, 0.f, 1.f};
    glm::mat3 m{1.f};
    float     s = 1.f;
    glm::vec3 k{1.f};
    float     height = 0.f;
    float     inv    = 0.f;
};

struct Stretch
{
    const entity_t* e;
    glm::vec3       k;
};
za::Vector<Stretch> stretches; // this frame's flames' own scales (walltorch::stretch)

// A taken torch's flame made this frame (VR_WallTorchFlames, on its stick where the game put it): carried onto the
// stick as finally drawn (walltorch::followDrawn), its fire's particles let out there.
struct Anchor
{
    entity_t* flame;  // this frame's temp entity
    int       stick;  // the stick's client entity
    glm::vec3 foot;   // the stick's head as the flame was made: its foot
    glm::vec3 sparks; // where its fire's particles go out, then
    float     size;   // its fire's
    bool      done;
};
za::Vector<Anchor> anchors; // seat-shared: the frame's flames, as `stretches` and `taken` (every seat's view draws them)

// vr_walltorch_flametrace's run (walltorch::flameTrace).
struct FlameTraceState
{
    int   left{0};
    int   frames{0};
    int   heldFrames{0};
    float gap{0.f};      // the most a held torch's flame was drawn off its drawn stick's head
    float drawnOff{0.f}; // the most a held stick's head was drawn off where the game put it
};
FlameTraceState flameTraceState; // seat-shared: a test's (the local player's torch)

// The particles of last frame's flames the view never carried (no view set up): where they were made.
void flushAnchors()
{
    for (const Anchor& a : anchors)
    {
        if (!a.done)
        {
            fireparticles::emitTorch(a.stick, a.sparks, a.size);
        }
    }
    anchors.clear();
}
ankerl::unordered_dense::map<int, float> staticSmoke; // id's static wall torches' (vr_walltorch 0) smoke due
double                                   lastFrame    = -1.0;
int                                      smokePuffs   = 0; // vr_walltorch_debug: the puffs made since the last print
double                                   smokePrinted = 0.0;

ankerl::unordered_dense::map<int, Taken> taken;
const qmodel_t*                          torchWorld      = nullptr;
int                                      torchGeneration = -1;
unsigned                                 frameStamp      = 0;
const qmodel_t*                          stickModel      = nullptr;
const qmodel_t*                          wallModel       = nullptr;
qmodel_t*                                fireModel       = nullptr;
bool                                     fireTried       = false;

void forget()
{
    taken.clear();
    stickModel      = nullptr;
    wallModel       = nullptr;
    fireModel       = nullptr;
    fireTried       = false;
    torchWorld      = nullptr;
    torchGeneration = -1;
}

// The models by name among the client's precached ones (once a map).
void findModels()
{
    stickModel = nullptr;
    wallModel  = nullptr;
    for (int i = 1; i < MAX_MODELS && cl.model_precache[i]; i++)
    {
        const qmodel_t* m = cl.model_precache[i];
        if (modelmeta::is(m, modelmeta::Id::Vrtorch))
        {
            stickModel = m;
        }
        else if (modelmeta::is(m, modelmeta::Id::Flame))
        {
            wallModel = m;
        }
    }
}

[[nodiscard]] qmodel_t* fire()
{
    if (!fireTried)
    {
        fireTried = true;
        fireModel = Mod_ForName(fireModelName, false);
        if (!fireModel)
        {
            Con_DPrintf("wall torch: no flame to draw (%s)\n", fireModelName);
        }
    }
    return fireModel;
}

// The flame of a stick at `origin` turned `axes` (its +x the head), its head going `vel`, `s` big (hung: on its wall),
// stirred by a hand passing it (`stir`: vr_flamewobble.cpp's lean, sideways units a unit up).
[[nodiscard]] Flame flameOf(const glm::vec3& origin,
                            const glm::mat3& axes,
                            const glm::vec3& vel,
                            float            s,
                            bool             hung,
                            const glm::vec2& stir = glm::vec2{0.f})
{
    Flame           f;
    const glm::vec3 along = axes[0];
    const float     a     = za::clamp(along.z, -1.f, 1.f);
    f.inv                 = hung ? 0.f : geom::smoothstep(0.f, 1.f, -a);
    // Keep the flame rooted at the torch end, including when inverted.
    f.foot = origin + along * stickHeadX;

    // Upright, leaning back from the way the head moves (vr_walltorch_lean); fast, flattened and stretched back
    // (vr_walltorch_flatten).
    const glm::vec3 vh{vel.x, vel.y, 0.f};
    const float     speed = glm::length(vh);
    const float flat = za::min(1.5f,
                               geom::smoothstep(flattenFrom, flattenTo, speed) * za::max(0.f, vr_walltorch_flatten.value));
    glm::vec3 lean = -vh * (leanPerSpeed * za::max(0.f, vr_walltorch_lean.value));
    if (const float l = glm::length(lean), most = leanMost + flattenLean * za::min(1.f, flat); l > most)
    {
        lean *= most / l;
    }
    const glm::vec3 baseUp{0.f, 0.f, 1.f}; // gravity, regardless of the stick's orientation
    const glm::vec3 leaned = baseUp + lean * (1.f - f.inv) + glm::vec3{stir, 0.f};
    f.up                   = glm::length(leaned) > 1e-4f ? glm::normalize(leaned) : baseUp;
    f.k                    = glm::vec3{1.f + 0.5f * flat, 1.f - 0.08f * flat, 1.f - 0.4f * flat};

    // Its x: back along the swing as it gets fast, else the stick's way.
    glm::vec3 xs = along - f.up * glm::dot(along, f.up);
    // A torch can now point along any axis, including sideways along world Y.
    const glm::vec3 reference = za::abs(f.up.y) > 0.9f ? glm::vec3{1.f, 0.f, 0.f} : glm::vec3{0.f, 1.f, 0.f};
    xs           = glm::length(xs) < 0.1f ? glm::normalize(glm::cross(reference, f.up)) : glm::normalize(xs);
    glm::vec3 x2 = xs;
    if (speed > 1.f)
    {
        const glm::vec3 back = -vh / speed;
        const glm::vec3 bp   = back - f.up * glm::dot(back, f.up);
        if (glm::length(bp) > 0.1f)
        {
            x2 = glm::mix(xs, glm::normalize(bp), geom::smoothstep(20.f, 150.f, speed));
        }
    }
    if (glm::length(x2) < 0.1f)
    {
        x2 = xs;
    }
    x2  = glm::normalize(x2);
    f.m = glm::mat3{x2, glm::cross(f.up, x2), f.up};

    f.s = s;
    // Legacy saved values over 1 described a larger three-flame ring: cap them to a short inverted flame.
    f.k.z *= glm::mix(1.f,
                      za::clamp(vr_walltorch_inv_size.value > 0.3f ? 0.15f : vr_walltorch_inv_size.value, 0.05f, 0.3f),
                      f.inv);
    const float top = fireModel && fireModel->maxs[2] > fireBase + 1.f ? fireModel->maxs[2] : fireBase + flameTopDefault;
    f.height = (top - fireBase) * f.s * f.k.z;

    return f;
}

// `owed` smoke puffs (fractions carried), `amount` seconds' worth of a full fire's, from `top`.
void smoke(float& owed, const glm::vec3& top, const glm::vec3& drift, float amount)
{
    const float rate = smokePerSecond * za::max(0.f, vr_walltorch_smoke.value);
    if (rate <= 0.f)
    {
        owed = 0.f;
        return;
    }
    owed += amount * rate;
    if (owed >= 1.f)
    {
        const int n = static_cast<int>(owed);
        owed -= static_cast<float>(n);
        particles::torchSmoke(top, drift, n, vr_walltorch_smoke_alpha.value);
        smokePuffs += n;
    }
}

// Id's wall torch (progs/flame.mdl, upright, its flame from its cup at its origin): its smoke.
void wallSmoke(float& owed, const glm::vec3& origin, float dt, const glm::vec3& eye)
{
    if (glm::distance(origin, eye) < smokeRange)
    {
        smoke(owed, origin + glm::vec3{0.f, 0.f, fireBase + flameTopDefault * 0.85f}, glm::vec3{0.f}, dt);
    }
}

// Its crackle: the wall's static one silenced once the torch has left it; the torch's own follows it, as loud as its
// fire (its origin is where it started, else).
// The crackle's sfx_t once a channel has played it: the sound's table (snd_dma.c known_sfx) keeps one entry per name for
// the whole run once pinned (S_PrecacheSound), so after that a pointer compare tells it, not a strcmp per channel each frame.
const sfx_t* crackleSfx = nullptr;

[[nodiscard]] bool isCrackle(const sfx_t* sfx)
{
    if (!sfx)
    {
        return false;
    }
    if (crackleSfx)
    {
        return sfx == crackleSfx;
    }
    if (ZA_STRCMP(sfx->name, crackleName) != 0)
    {
        return false;
    }
    // (S_PrecacheSound pins it, the same entry: a game's sound no code keeps is forgotten at a game switch, its entry
    // reused by another name, S_ForgetGameSounds)
    crackleSfx = S_PrecacheSound(crackleName);
    return true;
}

void crackles()
{
    S_MixJoin(); // (a read of the channels on the main thread: the pool's mix done first, S_MixKick)
    for (int i = NUM_AMBIENTS; i < total_channels; i++)
    {
        channel_t& ch = snd_channels[i];
        if (!isCrackle(ch.sfx))
        {
            continue;
        }
        if (i >= NUM_AMBIENTS + MAX_DYNAMIC_CHANNELS)
        {
            for (const auto& [ent, t] : taken)
            {
                if (t.stamp == frameStamp && t.wallKnown && glm::distance(geom::vec(ch.origin), t.wall) < 2.f)
                {
                    Con_DPrintf("wall torch: its wall's crackle at %.0f %.0f %.0f silenced\n",
                                t.wall.x,
                                t.wall.y,
                                t.wall.z);
                    ch.sfx = nullptr; // (static sounds are made again at the next sign-on: a load, a new map)
                    break;
                }
            }
            continue;
        }
        const auto it = taken.find(ch.entnum);
        if (it == taken.end() || it->second.stamp != frameStamp)
        {
            // A flame made live (the toolgun's Fire tab: QC VR_FlameProp_Setup): its crackle goes with it, carried.
            const entity_t* f = ch.entnum > 0 && ch.entnum < cl.num_entities ? &cl_entities[ch.entnum] : nullptr;
            if (f && f->model && f->msgtime == cl.mtime[0] && !ZA_STRCMP(f->model->name, "progs/flame2.mdl"))
            {
                VectorCopy(f->origin, ch.origin);
            }
            continue;
        }
        const entity_t& e = cl_entities[ch.entnum];
        VectorCopy(e.origin, ch.origin);
        ch.master_vol = static_cast<int>(255.f * crackleVolume * za::max(0.2f, it->second.level));
    }
}

} // namespace

namespace
{

// A palette index this much darker (0..1), charred (a little browner than grey), of the ordinary colours (not the
// fullbright ones).
[[nodiscard]] byte charred(byte c, float k)
{
    const auto rgb = [](int i)
    {
        const unsigned v = d_8to24table[i & 255];
        return glm::vec3{static_cast<float>(v & 255u),
                         static_cast<float>((v >> 8) & 255u),
                         static_cast<float>((v >> 16) & 255u)};
    };
    const glm::vec3 want  = rgb(c) * k * glm::vec3{0.9f, 0.8f, 0.7f};
    int             best  = 0;
    float           bestD = 1e9f;
    for (int i = 0; i < 224; i++)
    {
        const glm::vec3 e  = rgb(i) - want;
        const float     dr = e.x, dg = e.y, db = e.z;
        const float     d = dr * dr + dg * dg + db * db;
        if (d < bestD)
        {
            bestD = d;
            best  = i;
        }
    }
    return static_cast<byte>(best);
}

// Our stick with the wall torch's skin: its skins' pixels from the game's progs/flame.mdl (the same layout), our corner
// kept; the burnt-out skin's head charred. The stick as shipped (its own paint) if that torch isn't the one it was laid
// out for.
[[nodiscard]] byte* stickWithWallSkin(unsigned int* path_id)
{
    byte* own = COM_LoadMallocFile(stickModelName, path_id);
    if (!own)
    {
        return nullptr;
    }
    const za::SizeT ownSize = static_cast<za::SizeT>(com_filesize);
    unsigned int    idPath  = 0;
    byte*           id      = COM_LoadMallocFile(wallModelName, &idPath);
    const za::SizeT idSize  = id ? static_cast<za::SizeT>(com_filesize) : 0;
    const auto      rd      = [](const byte* b, za::SizeT at) -> int
    {
        int v;
        ZA_MEMCPY(&v, b + at, 4);
        return LittleLong(v);
    };
    constexpr za::SizeT headerSize = 84;
    const auto          keep       = [&](const char* why) -> byte*
    {
        Con_DPrintf("wall torch: %s as shipped (%s)\n", stickModelName, why);
        VR_HeapFree(id);
        return own;
    };
    if (!id || idSize < headerSize + 4 || ownSize < headerSize || rd(id, 0) != IDPOLYHEADER || rd(own, 0) != IDPOLYHEADER)
    {
        return keep("no wall torch to take its skin from");
    }
    const int       w = rd(own, 52), h = rd(own, 56), skins = rd(own, 48);
    const za::SizeT bytes = static_cast<za::SizeT>(w) * static_cast<za::SizeT>(h);
    if (rd(id, 52) != w || rd(id, 56) != h || rd(id, 60) != wallVerts || rd(id, 64) != wallTris || rd(id, 48) < 1 ||
        rd(id, 84) != 0 || idSize < headerSize + 4 + bytes ||
        ownSize < headerSize + static_cast<za::SizeT>(skins) * (4 + bytes))
    {
        return keep("another wall torch model, its skin laid out otherwise");
    }
    const byte* idSkin = id + headerSize + 4;
    for (int k = 0; k < skins; k++)
    {
        const za::SizeT at = headerSize + static_cast<za::SizeT>(k) * (4 + bytes);
        if (rd(own, at) != 0)
        {
            return keep("a skin group");
        }
        byte* skin = own + at + 4;
        for (int t = 0; t < h; t++)
        {
            for (int s = 0; s < w; s++)
            {
                if (s >= ownS0 && s < ownS1 && t >= ownT0 && t < ownT1)
                {
                    continue;
                }
                byte c = idSkin[t * w + s];
                if (k == 1 && t < charredTo)
                {
                    // Burnt out: the head charred, darkest at its top.
                    c = charred(c, 0.22f + 0.33f * static_cast<float>(t) / static_cast<float>(charredTo));
                }
                skin[t * w + s] = c;
            }
        }
    }
    VR_HeapFree(id);
    Con_DPrintf("wall torch: %s: the wall torch's skin copied in (%d x %d)\n", stickModelName, w, h);
    return own;
}

} // namespace

// A model's file read as Mod_LoadModel reads it: a model made as it loads (the armed death guard's progs/vrdguard.mdl
// is no file: its limbs are built from this, limbfix 2026-11-27), else the game's file.
extern "C" byte* VR_LoadModelFile(const char* name, unsigned int* path_id)
{
    if (byte* made = VR_DerivedModelFile(name, path_id))
    {
        return made;
    }
    return COM_LoadMallocFile(VR_ModelFile(name), path_id);
}

// Mod_LoadModel: the file of a model made from another's, or NULL. progs/vrtorch.mdl: ours with the wall torch's skin
// (stickWithWallSkin). progs/vrtorch_fire.mdl: id's wall torch
// (progs/flame.mdl) without its stick: the triangles whose corners all move in its animation (its flame; the stick
// stands still). Nothing of id's is written anywhere: it is made as the model loads, from the game's own file.
extern "C" byte* VR_DerivedModelFile(const char* name, unsigned int* path_id)
{
    if (byte* chunk = rubble::derivedFile(name, path_id))
    {
        return chunk;
    } // (a crater's rubble: vr_rubble.cpp)
    if (byte* bit = geomoddoors::frac::derivedFile(name, path_id))
    {
        return bit;
    } // (a broken door's piece: vr_geomoddoors_frac.cpp)
    if (byte* plate = agarmor::derivedFile(name, path_id))
    {
        return plate;
    } // (an armed humanoid's broken plate: vr_agarmor.cpp)
    if (byte* limb = limbmodel::derivedFile(name, path_id)) // (a monster's limb cut off: vr_limbmodel.cpp)
    {
        return limb;
    }
    if (byte* gun = adguns::derivedFile(name, path_id))
    {
        return gun;
    } // AD support: an AD soldier's gun (vr_adguns.cpp)
    if (byte* melee = admelee::derivedFile(name, path_id))
    {
        return melee;
    } // AD support: an AD melee weapon (vr_admelee.cpp)
    if (byte* body = VR_AdArmedModelFile(name, path_id))
    {
        return body;
    } // AD support: the armed death guard and crossbow knight (vr_monstermods.cpp)
    if (byte* weapon = adweapons::derivedFile(name, path_id))
    {
        return weapon;
    } // AD support: AD's upgraded weapons (vr_adweapons.cpp)
    const auto id = modelmeta::identifyPath(name);
    if (id == modelmeta::Id::Vrtorch)
    {
        return stickWithWallSkin(path_id);
    }
    if (id != modelmeta::Id::VrtorchFire)
    {
        return nullptr;
    }
    byte* src = COM_LoadMallocFile(wallModelName, path_id);
    if (!src)
    {
        return nullptr;
    }
    const za::SizeT size = static_cast<za::SizeT>(com_filesize);
    const auto      rd   = [&](za::SizeT at) -> int
    {
        int v;
        ZA_MEMCPY(&v, src + at, 4);
        return LittleLong(v);
    };
    constexpr za::SizeT headerSize = 84;
    const auto          fail       = [&](const char* why) -> byte*
    {
        Con_DPrintf("wall torch: %s: %s\n", wallModelName, why);
        VR_HeapFree(src);
        return nullptr;
    };
    if (size < headerSize || rd(0) != IDPOLYHEADER)
    {
        return fail("not an alias model");
    }
    const int numSkins = rd(48), skinW = rd(52), skinH = rd(56), numVerts = rd(60), numTris = rd(64), numFrames = rd(68);
    if (numSkins < 0 || skinW <= 0 || skinH <= 0 || numVerts <= 0 || numTris <= 0 || numFrames <= 0)
    {
        return fail("bad header");
    }
    za::SizeT       at        = headerSize;
    const za::SizeT skinBytes = static_cast<za::SizeT>(skinW) * static_cast<za::SizeT>(skinH);
    for (int s = 0; s < numSkins; s++)
    {
        if (at + 4 > size)
        {
            return fail("short");
        }
        if (rd(at) == 0)
        {
            at += 4 + skinBytes;
        }
        else
        {
            const int n = at + 8 <= size ? rd(at + 4) : 0;
            at += 8 + static_cast<za::SizeT>(za::max(n, 0)) * (4 + skinBytes);
        }
    }
    const za::SizeT trisAt   = at + static_cast<za::SizeT>(numVerts) * 12;
    const za::SizeT framesAt = trisAt + static_cast<za::SizeT>(numTris) * 16;
    if (framesAt + 4 > size)
    {
        return fail("short");
    }
    // Which vertices move: the first frame's poses against each other (a group), or the first two frames.
    const za::SizeT         vertsBytes = static_cast<za::SizeT>(numVerts) * 4;
    za::Vector<const byte*> poses;
    za::SizeT               f = framesAt;
    for (int k = 0; k < numFrames && poses.size() < 2; k++)
    {
        if (f + 4 > size)
        {
            break;
        }
        if (rd(f) == 0)
        {
            poses.pushBack(src + f + 4 + 24);
            f += 4 + 24 + vertsBytes;
        }
        else
        {
            const int       n     = f + 8 <= size ? rd(f + 4) : 0;
            const za::SizeT first = f + 4 + 12 + static_cast<za::SizeT>(n) * 4;
            for (int j = 0; j < n; j++)
            {
                poses.pushBack(src + first + static_cast<za::SizeT>(j) * (24 + vertsBytes) + 24);
            }
            f = first + static_cast<za::SizeT>(n) * (24 + vertsBytes);
        }
    }
    if (poses.size() < 2 || poses.back() + vertsBytes > src + size)
    {
        return fail("no animation to tell its flame by");
    }
    za::Vector<bool> moving(static_cast<za::SizeT>(numVerts), false);
    for (za::SizeT p = 1; p < poses.size(); p++)
    {
        for (int v = 0; v < numVerts; v++)
        {
            moving[static_cast<za::SizeT>(v)] = moving[static_cast<za::SizeT>(v)] ||
                                                ZA_MEMCMP(poses[0] + v * 4, poses[p] + v * 4, 3) != 0;
        }
    }
    za::Vector<byte> tris;
    int              kept = 0;
    for (int t = 0; t < numTris; t++)
    {
        const za::SizeT o   = trisAt + static_cast<za::SizeT>(t) * 16;
        bool            all = true;
        for (int c = 0; c < 3; c++)
        {
            const int v = rd(o + 4 + static_cast<za::SizeT>(c) * 4);
            all         = all && v >= 0 && v < numVerts && moving[static_cast<za::SizeT>(v)];
        }
        if (all)
        {
            tris.emplaceBackRange(src + o, 16);
            kept++;
        }
    }
    if (kept == 0)
    {
        return fail("no triangle of its flame");
    }
    const za::SizeT outSize = size - static_cast<za::SizeT>(numTris - kept) * 16;
    byte*           out     = static_cast<byte*>(VR_HeapMalloc(outSize + 1));
    ZA_MEMCPY(out, src, trisAt);
    const int keptLe = LittleLong(kept);
    ZA_MEMCPY(out + 64, &keptLe, 4);
    ZA_MEMCPY(out + trisAt, tris.data(), tris.size());
    ZA_MEMCPY(out + trisAt + tris.size(), src + framesAt, size - framesAt);
    out[outSize] = 0;
    VR_HeapFree(src);
    Con_DPrintf("wall torch: %s: %d of %d triangles (its flame)\n", fireModelName, kept, numTris);
    return out;
}

// Mod_LoadAllSkins: the name a model's external skins/normal maps are found by (progs/ogre.mdl_0_norm.png).
extern "C" const char* VR_ModelSkinName(const char* name)
{
    if (modelmeta::identifyPath(name) == modelmeta::Id::VrtorchFire)
    {
        return wallModelName;
    }
    if (const char* adOwn = qvr::adguns::ownModelFile(name))
    {
        return adOwn;
    }
    return name;
}

extern "C" qmodel_t* VR_SharedSkinsSource(const char* name)
{
    return agarmor::skinSource(name); // (an armed humanoid's plate: vragarmor.mdl's skins, vr_agarmor.cpp)
}

// Each client frame, after the temp entities (CL_ReadFromServer, before VR_TorchLights): the taken torches' flames,
// their crackles.
extern "C" void VR_WallTorchFlames(void)
{
    QVR_PROFILE("wall torches");
    flushAnchors(); // (last frame's, if the view never carried them: their particles where they were made)
    if (cls.state != ca_connected || !cl.worldmodel)
    {
        return;
    }
    stretches.clear();
    if (cl.worldmodel != torchWorld || worldGeneration() != torchGeneration)
    {
        taken.clear();
        staticSmoke.clear();
        torchWorld      = cl.worldmodel;
        torchGeneration = worldGeneration();
        lastFrame       = -1.0;
        findModels();
    }
    if (!stickModel && !wallModel)
    {
        return; // (no torch on this map)
    }
    frameStamp++;
    bool        any  = false;
    const float size = za::max(0.f, vr_walltorch_flame.value);
    const float dt   = lastFrame >= 0.0 ? static_cast<float>(za::clamp(cl.time - lastFrame, 0.0, 0.1)) : 0.f;
    lastFrame        = cl.time;
    const glm::vec3 eye{r_refdef.vieworg[0], r_refdef.vieworg[1], r_refdef.vieworg[2]};
    const bool      onYou     = vr_burn_self.value != 0.f || vr_burn_drop.value != 0.f;
    const int       heldBy[2] = {held::heldEntity(0), held::heldEntity(1)};
    for (int i = 1; i < cl.num_entities; i++)
    {
        const entity_t& e = cl_entities[i];
        if (!e.model || e.msgtime != cl.mtime[0])
        {
            continue;
        }
        const glm::vec3 origin{e.origin[0], e.origin[1], e.origin[2]};
        if (e.model == wallModel)
        {
            Taken& t    = taken[i]; // (every torch on its wall: where it hangs)
            t.wall      = origin;
            t.wallKnown = true;
            t.time      = -1.0;
            wallSmoke(t.smokeOwed, origin, dt, eye);
            continue;
        }
        if (e.model != stickModel)
        {
            continue;
        }
        Taken& t        = taken[i];
        t.touch         = selfcollide::FlameTouch{};
        const bool hung = e.frame == wallFrame;
        if (hung)
        {
            // On its wall (drawn as our stick): where it hangs; its flame drawn, still (its light: vr_emissive.cpp,
            // walltorch::onWall).
            t.wall      = origin;
            t.wallKnown = true;
            t.time      = -1.0;
            t.vel       = glm::vec3{0.f};
        }
        else
        {
            any     = true;
            t.stamp = frameStamp;
            if (!t.wallKnown && e.baseline.modelindex > 0 && e.baseline.modelindex < MAX_MODELS &&
                (cl.model_precache[e.baseline.modelindex] == wallModel ||
                 (cl.model_precache[e.baseline.modelindex] == stickModel && e.baseline.frame == wallFrame)))
            {
                t.wall      = geom::vec(e.baseline.origin);
                t.wallKnown = true;
            }
        }
        const int frame = hung ? fireLevels : za::clamp(static_cast<int>(e.frame), 0, fireLevels);
        t.level         = static_cast<float>(frame) / static_cast<float>(fireLevels);
        t.light         = t.level;
        if (frame == 0)
        {
            t.time = -1.0;
            continue;
        }

        const glm::mat3 axes = held::axesFromAngles(e.angles, false);
        const glm::vec3 head = origin + axes * stickHead;
        const double    now  = cl.time;
        if (t.time >= 0.0 && now > t.time)
        {
            const float fdt = static_cast<float>(za::min(now - t.time, 0.1));
            glm::vec3   v   = (head - t.head) / fdt;
            if (glm::length(v) > 3000.f)
            {
                v = glm::vec3{0.f}; // a jump (taken into a hand, a teleport)
            }
            const glm::vec3 player = hands::current().playerOrigin;
            if (heldBy[0] == i || heldBy[1] == i)
            {
                glm::vec3 walk = (player - t.player) / fdt;
                if (glm::length(walk) > 3000.f)
                {
                    walk = glm::vec3{0.f}; // the player's jump too (a teleport, a teleporter): no lean from it
                    v    = glm::vec3{0.f};
                }
                v = walk + (v - walk) * za::clamp(vr_walltorch_hand_motion.value, 0.f, 4.f);
            }
            const float ease = za::clamp(vr_walltorch_motion_smooth.value, 0.01f, 0.5f);
            t.vel += (v - t.vel) * (1.f - za::exp(-fdt / ease));
        }
        else if (t.time < 0.0)
        {
            t.vel = glm::vec3{0.f};
        }
        t.head   = head;
        t.player = hands::current().playerOrigin;
        t.time   = hung ? -1.0 : now;

        const int   holdHand  = heldBy[1] == i ? 1 : heldBy[0] == i ? 0 : -1;
        const float flameSize = hung ? 1.f : size * za::pow(t.level, 0.6f);
        Flame       f         = flameOf(origin, axes, t.vel, flameSize, hung);
        // Stirred by a fast hand passing it (vr_flamewobble.cpp; not the hand holding it: its swing leans it already).
        if (const glm::vec2 stir = flamewobble::source(0x20000u + static_cast<unsigned>(i), f.foot, f.height, holdHand);
            stir != glm::vec2{0.f})
        {
            f = flameOf(origin, axes, t.vel, flameSize, hung, stir);
        }
        t.fire  = f.foot + f.up * ((fireLight - fireBase) * f.s * f.k.z);
        t.foot  = f.foot;
        t.tip   = f.foot + f.up * f.height;
        t.light = t.level * glm::mix(1.f, za::max(0.f, vr_walltorch_inv_light.value), f.inv);

        // Smoke off its flame's top; held upside down, more, and burning drips falling off its head.
        if (glm::distance(f.foot, eye) < smokeRange)
        {
            const float     more  = glm::mix(1.f, za::max(0.f, vr_walltorch_inv_smoke.value), f.inv);
            const glm::vec3 drift = glm::vec3{-t.vel.x, -t.vel.y, 0.f} * 0.15f;
            smoke(t.smokeOwed, f.foot + f.up * (f.height * 0.85f), drift, dt * t.level * more);
            if (f.inv > 0.3f && vr_walltorch_drips.value > 0.f)
            {
                t.dripOwed += dt * vr_walltorch_drips.value * f.inv * t.level;
                for (; t.dripOwed >= 1.f; t.dripOwed -= 1.f)
                {
                    const float     ang = za::fmod(static_cast<float>(cl.time) * 7.3f + t.dripOwed * 2.1f, 6.2831853f);
                    const glm::vec3 rim = origin + axes * glm::vec3{headHigh,
                                                                    za::cos(ang) * headRadius * 0.7f,
                                                                    za::sin(ang) * headRadius * 0.7f};
                    particles::torchDrip(rim, t.vel * 0.4f);
                }
            }
        }

        // Its flame on you (vr_burn_self, vr_burn_drop: QC reads it, torchflametouch).
        if (onYou && holdHand >= 0)
        {
            selfcollide::keepShapes();
            const float r = 2.2f * f.s;
            t.touch = selfcollide::flameTouch(f.foot + f.up, f.foot + f.up * za::max(1.5f, f.height * 0.8f), r, holdHand);
            t.touchFrame = host_framecount;
        }

        if (vr_walltorch_debug.value != 0.f && !hung &&
            (vr_walltorch_debug.value >= 2.f ||
             za::fmod(static_cast<float>(cl.time), 0.5f) <
                 za::fmod(static_cast<float>(cl.time - dt), 0.5f) + (dt > 0.f ? 0.f : 1.f)))
        {
            Con_Printf(
                "wtflame %d: along z %.2f, upside down %.2f, foot %.1f %.1f %.1f (head %.1f %.1f %.1f), speed %.0f, "
                "scale %.2f k %.2f %.2f %.2f, height %.1f, held by %d, on you %u (deepest %u) at %.1f %.1f %.1f\n",
                i,
                axes[0].z,
                f.inv,
                f.foot.x,
                f.foot.y,
                f.foot.z,
                head.x,
                head.y,
                head.z,
                glm::length(glm::vec2{t.vel.x, t.vel.y}),
                f.s,
                f.k.x,
                f.k.y,
                f.k.z,
                f.height,
                holdHand,
                t.touch.parts,
                t.touch.deepest,
                t.touch.at.x,
                t.touch.at.y,
                t.touch.at.z);
        }

        qmodel_t* model = f.s > 0.03f ? fire() : nullptr;
        if (!model)
        {
            continue;
        }
        // Keep one attached flame at every tilt; the particle tongues always rise in world space.
        const int n = 1;
        for (int k = 0; k < n; k++)
        {
            const float sk = f.s;
            if (sk <= 0.03f)
            {
                continue;
            }
            entity_t* ent = CL_NewTempEntity();
            if (!ent)
            {
                break;
            }
            const glm::vec3 at = f.foot;
            const glm::vec3 o  = at - f.up * (fireBase * sk * f.k.z);
            ent->origin[0]     = o.x;
            ent->origin[1]     = o.y;
            ent->origin[2]     = o.z;
            held::anglesFromAxes(f.m, ent->angles, false);
            ent->model             = model;
            const glm::vec3 sparks = f.foot + f.up * (f.height * za::clamp(vr_fire_particles_origin.value, 0.f, 1.f));
            if (hung)
            {
                fireparticles::emitTorch(i, sparks, f.s);
            }
            else
            {
                // (Taken: carried onto the stick as drawn, its particles let out there: walltorch::followDrawn.)
                anchors.pushBack({ent, i, f.foot, sparks, f.s, false});
            }
            // Its own scale (flattened, stretched back) in VR_AliasPreTransform (walltorch::stretch); Ironwail's, which
            // its culling box reads, covers it.
            const float most = za::max(f.k.x, za::max(f.k.y, f.k.z));
            const int   code = za::clamp(static_cast<int>(za::ceil(sk * most * ENTSCALE_DEFAULT)), 1, 255);
            ent->scale       = static_cast<byte>(code);
            stretches.pushBack({ent, f.k * (sk * ENTSCALE_DEFAULT / static_cast<float>(code))});
            ent->syncbase = za::fmod(static_cast<float>(i) * 0.618f + static_cast<float>(k) * 0.37f, 1.f); // (not in step)
        }
    }
    // Id's static wall torches (vr_walltorch 0) smoke too.
    if (wallModel)
    {
        for (int i = 0; i < cl.num_statics; i++)
        {
            const entity_t& e = cl_static_entities[i];
            if (e.model == wallModel)
            {
                wallSmoke(staticSmoke[i], geom::vec(e.origin), dt, eye);
            }
        }
    }
    if (vr_walltorch_debug.value != 0.f && cl.time - smokePrinted >= 1.0)
    {
        Con_Printf("wtsmoke: %d puffs in %.1f s\n", smokePuffs, cl.time - smokePrinted);
        smokePuffs   = 0;
        smokePrinted = cl.time;
    }
    if (any)
    {
        crackles();
    }
}

void walltorch::followDrawn()
{
    const bool follow    = vr_walltorch_flame_follow.value != 0.f;
    const int  heldBy[2] = {held::heldEntity(0), held::heldEntity(1)};
    bool       sawHeld   = false;
    for (Anchor& a : anchors)
    {
        if (a.done)
        {
            continue; // (a frame drawn twice: carried once)
        }
        a.done = true;
        glm::vec3 shift{0.f};
        if (a.stick > 0 && a.stick < cl.num_entities)
        {
            const entity_t& e   = cl_entities[a.stick];
            const glm::vec3 tip = geom::vec(e.origin) + held::axesFromAngles(e.angles, false)[0] * stickHeadX;
            shift               = follow ? tip - a.foot : glm::vec3{0.f};
            if (flameTraceState.left > 0 && (a.stick == heldBy[0] || a.stick == heldBy[1]))
            {
                sawHeld                  = true;
                flameTraceState.gap      = za::max(flameTraceState.gap, glm::distance(a.foot + shift, tip));
                flameTraceState.drawnOff = za::max(flameTraceState.drawnOff, glm::distance(a.foot, tip));
            }
        }
        // (Moved, not turned: it rises from the head as ever, leaning from the head's own motion.)
        for (int k = 0; k < 3; k++)
        {
            a.flame->origin[k] += shift[k];
        }
        fireparticles::emitTorch(a.stick, a.sparks + shift, a.size);
    }
    FlameTraceState& t = flameTraceState;
    if (t.left <= 0)
    {
        return;
    }
    t.frames++;
    t.heldFrames += sawHeld ? 1 : 0;
    if (--t.left > 0)
    {
        return;
    }
    // (Short: the console wraps a long line. gap: the flame off the drawn head; drawn: the drawn head off the game's.)
    Con_Printf("walltorch flametrace: follow %g frames %d held %d gap %.3f drawn %.3f\n",
               vr_walltorch_flame_follow.value,
               t.frames,
               t.heldFrames,
               t.gap,
               t.drawnOff);
}

void walltorch::flameTrace()
{
    flameTraceState      = FlameTraceState{};
    flameTraceState.left = Cmd_Argc() > 1 ? za::max(1, Q_atoi(Cmd_Argv(1))) : 144;
}

bool walltorch::fire(int ent, glm::vec3& at, float& level)
{
    const auto it = taken.find(ent);
    if (it == taken.end() || it->second.stamp != frameStamp || it->second.time < 0.0 || it->second.level <= 0.f)
    {
        return false;
    }
    at    = it->second.fire;
    level = it->second.light;
    return true;
}

bool walltorch::flame(int ent, glm::vec3& foot, glm::vec3& tip)
{
    const auto it = taken.find(ent);
    if (it == taken.end() || it->second.stamp != frameStamp || it->second.time < 0.0 || it->second.level <= 0.f)
    {
        return false;
    }
    foot = it->second.foot;
    tip  = it->second.tip;
    return true;
}

void walltorch::miniature(const glm::vec3& wick, const glm::vec3& tip, float phase)
{
    qmodel_t*   model  = ::fire();
    const float height = glm::distance(tip, wick);
    if (!model || height < 0.001f)
    {
        return;
    }
    entity_t* ent = CL_NewTempEntity();
    if (!ent)
    {
        return;
    }
    const float     top   = model->maxs[2] > fireBase + 1.f ? model->maxs[2] : fireBase + flameTopDefault;
    const float     scale = height / (top - fireBase);
    const glm::vec3 up    = (tip - wick) / height;
    const glm::vec3 ref   = za::fabs(up.x) > 0.9f ? glm::vec3{0.f, 1.f, 0.f} : glm::vec3{1.f, 0.f, 0.f};
    const glm::vec3 side  = glm::normalize(glm::cross(up, ref));
    held::anglesFromAxes(glm::mat3{glm::cross(side, up), side, up}, ent->angles, false);
    geom::store(wick - up * (fireBase * scale), ent->origin);
    ent->model    = model;
    ent->syncbase = phase;
    // The byte scale alone cannot go below 1/16. Use the same exact transform as the full-sized
    // flames and register the anchor already placed, so hot::sources skips this visual copy too.
    const int code = za::clamp(static_cast<int>(za::ceil(scale * ENTSCALE_DEFAULT)), 1, 255);
    ent->scale     = static_cast<byte>(code);
    stretches.pushBack({ent, glm::vec3{0.78f, 0.78f, 1.f} * (scale * ENTSCALE_DEFAULT / static_cast<float>(code))});
    anchors.pushBack({ent, 0, wick, wick, scale, true});
}

bool walltorch::isTakenFlame(const entity_t* e)
{
    if (!fireModel || !e || e->model != fireModel)
    {
        return false;
    }
    for (const Anchor& a : anchors)
    {
        if (a.flame == e)
        {
            return true;
        }
    }
    return false;
}

bool walltorch::stretch(const entity_t* e, glm::vec3& k)
{
    if (stretches.empty() || !e || e->model != fireModel)
    {
        return false;
    }
    for (const Stretch& st : stretches)
    {
        if (st.e == e)
        {
            k = st.k;
            return true;
        }
    }
    return false;
}

unsigned walltorch::flameOnYou(int ent, glm::vec3& at, glm::vec3& out)
{
    const auto it = taken.find(ent);
    if (it == taken.end() || host_framecount - it->second.touchFrame > 3)
    {
        return 0;
    }
    at  = it->second.touch.at;
    out = it->second.touch.out;
    return it->second.touch.parts | (it->second.touch.deepest << 8);
}

bool walltorch::onWall(const entity_t& e)
{
    return e.model && e.model == stickModel && e.frame == wallFrame;
}

bool walltorch::isStick(const entity_t& e)
{
    return e.model && e.model == stickModel;
}

void walltorch::tiltTest()
{
    for (int degrees : {0, 90, 180})
    {
        const float     angle = glm::radians(static_cast<float>(degrees));
        const glm::vec3 along{za::sin(angle), 0.f, za::cos(angle)};
        const glm::vec3 side{0.f, 1.f, 0.f};
        const Flame f = flameOf(glm::vec3{0.f}, glm::mat3{along, side, glm::cross(along, side)}, glm::vec3{0.f}, 1.f, false);
        Con_Printf("tilttest: angle=%d height=%.3f axisZ=%.3f invert=%.3f foot=%.3f %.3f %.3f flames=1\n",
                   degrees,
                   f.height,
                   f.up.z,
                   f.inv,
                   f.foot.x,
                   f.foot.y,
                   f.foot.z);
    }
}

void walltorch::prepare()
{
    if (cl.protocolflags & PRFL_QUAKEVR)
    {
        (void)::fire(); // A lighter can be drawn even on a map without torches.
        return;
    }
    for (int i = 1; i < MAX_MODELS && cl.model_precache[i]; i++)
    {
        const auto& info = modelmeta::get(cl.model_precache[i]);
        if (info.is(modelmeta::Id::Vrtorch) || info.is(modelmeta::Id::Flame))
        {
            (void)::fire(); // (the flame model, not walltorch::fire)
            return;
        }
    }
}

void walltorch::onGameDirChanged()
{
    forget();
}

void walltorch::restoreAfterLoad()
{
    if (vr_walltorch.value == 0.f || !sv.worldmodel || !sv.worldmodel->entities)
    {
        return;
    }
    const func_t spawn = progs::findFunction("light_torch_small_walltorch");
    if (!spawn)
    {
        return;
    }
    // The torches the save has: where they hung.
    za::Vector<glm::vec3> have;
    progs::forEachEdict(1,
                        [&](edict_t* e)
    {
        if (ZA_STRCMP(PR_GetString(e->v.classname), "light_torch_small_walltorch") != 0)
        {
            return;
        }
        const eval_t* home = GetEdictFieldValueByName(e, "wt_home");
        have.pushBack(home ? geom::vec(home->vector) : geom::vec(e->v.origin));
    });
    // The map's (its entities as they were spawned, the skill's and deathmatch's taken out as ED_LoadFromFile does).
    int         restored = 0;
    const char* data     = sv.worldmodel->entities;
    while ((data = COM_Parse(data)) != nullptr && com_token[0] == '{')
    {
        const char* block = data;
        za::String  classname;
        glm::vec3   origin{0.f};
        int         spawnflags = 0;
        while ((data = COM_Parse(data)) != nullptr && com_token[0] != '}')
        {
            const za::String key = com_token;
            data                 = COM_Parse(data);
            if (!data)
            {
                break;
            }
            if (key == "classname")
            {
                classname = com_token;
            }
            else if (key == "origin")
            {
                sscanf(com_token, "%f %f %f", &origin.x, &origin.y, &origin.z);
            }
            else if (key == "spawnflags")
            {
                spawnflags = atoi(com_token);
            }
        }
        if (!data)
        {
            break;
        }
        if (classname != "light_torch_small_walltorch")
        {
            continue;
        }
        if (deathmatch.value ? (spawnflags & SPAWNFLAG_NOT_DEATHMATCH)
                             : (current_skill == 0 && (spawnflags & SPAWNFLAG_NOT_EASY)) ||
                                   (current_skill == 1 && (spawnflags & SPAWNFLAG_NOT_MEDIUM)) ||
                                   (current_skill >= 2 && (spawnflags & SPAWNFLAG_NOT_HARD)))
        {
            continue;
        }
        const bool found = za::anyOf(have.begin(), have.end(), [&](const glm::vec3& h) {
            return glm::distance(h, origin) < 0.5f;
        });
        if (found)
        {
            continue;
        }
        edict_t* ent = ED_Alloc();
        ED_ParseEdict(block, ent);
        pr_global_struct->self = EDICT_TO_PROG(ent);
        pr_global_struct->time = qcvm->time;
        PR_ExecuteProgram(spawn);
        restored++;
    }
    if (restored > 0)
    {
        Con_DPrintf("wall torch: %d put back on their walls (a save without them)\n", restored);
    }
}
