#include "vr_pose_hosts.hpp"
#include "vr_svstatus.hpp"
// vr_wounds.cpp -- see vr_wounds.hpp.

#include "vr_wound_hosted.hpp"
#include "q_types.h"
#include "client_seat.h"
#include "vr_random.hpp"
#include "vr_attach.hpp"
#include "vr_seat_ctx.hpp"
#include "vr_drips.hpp"
#include "vr_framestep.hpp"
#include "vr_modelmetadata.hpp"
#include "vr_trace_client.hpp"
#include "vr_wounds_internal.hpp"
#include "vr_bloodprints.hpp"
#include "vr_rangerhead.hpp"
#include "vr_dents.hpp"
#include "vr_bloodstream.hpp"
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/mat3x3.hpp>
#include <glm/mat4x4.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/matrix.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "q_limits.h"
#include "q_items.h"
#include "sys.h"
#include "common.h"
#include "bspfile.h"
#include "edict.h"
#include "console.h"
#include "render.h"
#include "client.h"
#include "gl_model.h"
#include "gl_texmgr.h"
#include "glquake.h"
#include "host.h"
#include "vr_engine_render.hpp"
#include "cvars/vr_cvars_gore.hpp"
#include "cvars/vr_cvars_misc_b.hpp"
#include "cvars/vr_cvars_misc_d.hpp"
#include "cvars/vr_cvars_misc_h.hpp"
#include "cvars/vr_cvars_test.hpp"
#include "cvars/vr_cvars_misc_w.hpp"
#include "tunables/vr_tunables_gore.hpp"
#include "tunables/vr_tunables_smallgibs.hpp"
#include "vr_modelcollide.hpp"
#include "vr_playergore.hpp"
#include "vr_profile.hpp"
#include "vr_protocol.hpp"
#include "vr_view.hpp"
#include "vr_avatar.hpp"
#include "vr_client.hpp"
#include "vr_held.hpp"
#include "vr_hand.hpp"
#include "vr_handrig.hpp"
#include "vr_water.hpp"
#include "vr_rainmap.hpp"
#include "vr_weather.hpp"
#include "vr_geom_closest.hpp"
#include "vr_mem.hpp"
#include "vr_selfshot.hpp"
#include "vr_mpavatar.hpp"
#include "vr_entlists.hpp"

#include "Zancle/Algorithm/Copy.hpp"
#include "Zancle/Algorithm/Remove.hpp"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strncmp.hpp"
#include "Zancle/Base/Strstr.hpp"
#include "Zancle/Container/AnkerlUnorderedDense.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Ceil.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/Floor.hpp"
#include "Zancle/Math/Fmod.hpp"
#include "Zancle/Math/Lround.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/Math/Sqrt.hpp"
#include "Zancle/Vocabulary/Span.hpp"
#include "vr_api_host.h"
#include "q_gltypes.h"
#include "vr_api_render.h"


extern "C" qboolean Image_WritePNG(const char* name, byte* data, int width, int height, int bpp, qboolean upsidedown); // image.c

namespace qvr::wounds
{
namespace
{
using namespace detail;

constexpr int ownSlots = 4; // the fine masks (vr_wounds_own_res): your body and two hands, the body's right side (the last)
constexpr int   maxSplats = 16;   // per draw (the shader's uniform array)
constexpr float tick      = 0.1f; // seconds between the drying, cooling and healing steps
// Seconds a soaked model takes to dry (vr_wounds_wet_time; 1/255 a step): the coat full for the first quarter (wetCoat).
[[nodiscard]] float dryTime()
{
    return za::clamp(vr_wounds_wet_time.value, 2.f, 600.f);
}
constexpr float coolTime = 4.f;   // seconds a fresh burn's embers take to go out
constexpr float healRate = 0.08f; // of the blood a step while healing (all of it in about 1.3 s)

static_assert(sizeof(Splat) == 20 * sizeof(float));

ankerl::unordered_dense::map<const entity_t*, int> maskOf;
GLuint fineArray = 0; // your own body's and hands' finer masks (vr_wounds_own_res): masks layers .. layers + ownSlots - 1
GLuint bloodArray = 0; // ... and the blood on them that isn't theirs (spatter, gibs: one channel): healing leaves it
                       // (chunky: your masks in the pool, a layer each, the last your body's right side's)
bool foreign         = false;                     // painting blood that isn't yours (paintOnYou's): into bloodArray
int  allocatedOwnRes = -1, allocatedBodyRes = -1; // routing changes also clear masks, even with the same array size
GLuint washStencil = 0; // a depth-stencil texture as big as the largest mask: a wash takes its blood off each texel once
int     washStencilSize = 0;
double  lastTick        = -1.0;
int     playerHealth    = -1000;
za::U32 rng             = 0x9e3779b9u;
bool    painting        = false;
bool    chanOn[3]{true, true, true}; // vr_wounds, vr_wounds_burns, vr_wounds_wet as last seen
bool    bloodOnly    = false;        // re-opening the player's wounds (reopen): their blood only, no char, no heat
float   bloodShare   = 1.f;          // ... and how much of it (a wound bleeding back in: vr_gore_reopen_fade)
bool    reopenSpread = true; // ... and its blood runs over the arms and onto what lies near (once, as it is half back)

// Blood on your weapons (vr_gore_gear) goes with the weapon: its id (QC vr_weaponinst.qc; a hand's STAT_QVR_WEAPONUID*,
// a weapon prop's U_QVR_WEAPONUID) keys its mask, put each frame on whatever shows that id (gearFrame), kept (parked,
// under a key of its own) while nothing drawn does (holstered, its prop just taken), freed when the server says the
// weapon is gone (QVR_SVC_WEAPONGONE).
ankerl::unordered_dense::map<int, int> maskOfWeapon; // weapon id -> its mask
constexpr int                          maxParked = 16;
entity_t parkKeys[maxParked]{};    // the parked masks' keys (maskOf's): their model, where they were last shown
double   parkedSince[maxParked]{}; // cl.time each was parked
struct GibSeen
{
    glm::vec3 at{0.f};
    double    seen{-1e9};   // cl.time
    double    struck{-1e9}; // cl.time it last bloodied you
};
// sysseat (part A top 9, Damage 9): each seat's own player's: this frame's spatters' centres onto him (a blast's
// pellets: one) and the gibs flying round him (vr_gore_spatter_gibs).
struct SeatBlood
{
    za::Vector<glm::vec3>                      spattered;
    ankerl::unordered_dense::map<int, GibSeen> gibsSeen;
    int   spatters{0}, gibHits{0}; // (the tests': spatters and gib strikes painted onto him, all told)
    float rainOwed{0.f};       // the blood the rain has yet to take off: less than a step the masks can show (rainStep)
    bool  washedByRain{false}; // his last wash was the rain's: his wounds wait until he is dry (reopen)
    // Seconds each hand's weapon may still be drying: the hand was under the liquid's surface (the weapons have no
    // wetness of their own in a mask: wetCoat).
    PerHand<float> handWetLeft;
};
[[nodiscard]] SeatBlood& seatBlood(seat::Seat& s)
{
    return seat::part<SeatBlood>(s, seat::Part::WoundsSeat);
}
[[nodiscard]] SeatBlood& seatBlood()
{
    return seatBlood(seat::current());
}
// Every seat's made so far (a seat whose code never ran: none).
template <class Fn>
void forEachSeatBlood(Fn&& fn)
{
    for (int i = 0; i < seat::maxSeats; i++)
    {
        if (SeatBlood* const b = seat::partIfMade<SeatBlood>(seat::at(i), seat::Part::WoundsSeat))
        {
            fn(*b);
        }
    }
}
// Every seat's: this frame's spatters forgotten (each frame), and with `gibs` the gibs seen round him too (a new map:
// resetGear). (rvrag H1: the gibs seen are kept from frame to frame: their speed and their last strike's cooldown are
// read from them; forgotten each frame, a gib lying still against him struck him every frame.)
void clearSeatBlood(const bool gibs)
{
    forEachSeatBlood([gibs](SeatBlood& b)
    {
        b.spattered.clear();
        if (gibs)
        {
            b.gibsSeen.clear();
        }
    });
}
bool otherSeatNow = false; // seat-shared: painting for a seat 2-4's own player (otherSeats): its own body's pooled masks

// A frame's paints of one mask, one thing, one kind of blood, drawn together (flushPaints): each paint's draw is the
// whole model into its mask's layers, so a burning player's three flames a step were three times each mask's draws
// (astraquest: up to +11 ms of the Quest's GPU every half second). The same marks: the shader keeps the most of the
// splats it is given, the blending the most of what is there.
struct PendingPaint
{
    int               layer{-1};
    entity_t*         e{nullptr};
    bool              other{false}; // (into the blood that isn't its own)
    SplatList splats;
};

// A paint of burns alone on one layer of your own body or hand, drawn on one of the next frames (ownFrame): where its
// thing was as it was struck, its splats moved on with it.
struct LaterPaint
{
    PendingPaint paint;
    int          in{-1}; // its layer, and the side it takes (layersOf)
    int          side{-1};
    glm::vec3    at{0.f};
};

struct WoundScratch
{
    SplatList splats; // a wound's, a bloodied head's, a smear's, a splash's (each made and painted at once)
    SplatList blown;  // a blow's spatter put on the side of what struck (facingBlow)
    za::Vector<PendingPaint> pending; // the frame's paints not drawn yet (flushPaints), and those being drawn
    za::Vector<PendingPaint> drawing;
    za::Vector<LaterPaint>   later;
    int                      nextOwn{0};
    bool                     burnLast{false};
    auto                     members()
    {
        return mem::list(splats, blown, pending, drawing, later, nextOwn, burnLast);
    }
};
mem::Scratch<WoundScratch> woundsScratch{"wounds"};

// Blood thrown about near things lying round (vr_gore_gear_nearby): a bleeding hit's, a gibbing's, a gib's burst. For a
// while (a gibbed monster's gun and backpack come a moment after its burst) what lies within its reach takes it, once.
constexpr int maxSplashes = 32;

// A blow that leaves its blade in the body (QC VR_Embed_Try; his note 2026-11-10: "Embedded blades don't seem to get
// bloody in the place that we're embedded in"): the hand lets go of the weapon in the frame its wound comes, so its blow's
// blood found no blade in the hand, and the blade's part that went in took only what splashed onto it round the wound.
// The blood is owed to the weapon (the hand's last weapon id) for a moment: once it shows as a world entity (the stuck
// blade), the part that went in is painted, from the wound in along the blow (payOwedBlood), its weapon's wherever it goes.
struct OwedBlood
{
    glm::vec3 at{0.f};      // the wound
    glm::vec3 dir{0.f};     // the blow's way in (unit)
    float     k      = 0.f; // the blow's spatter strength
    int       weapon = 0;   // the weapon id (0: none owed)
    int       hand   = 0;
    double    until  = -1e9; // cl.time it is given up by (the blade never stayed in)
};
constexpr int    maxOwed    = 4;
constexpr double owedFor    = 0.5;  // seconds the blood waits for the blade to show stuck
constexpr float  owedDepth  = 10.f; // units in from the wound that are painted (a stab's tip, an axe's edge)
constexpr float  owedStep   = 2.5f;
constexpr float  owedRadius = 3.5f;
OwedBlood        owedBlood[maxOwed]{};
int         lastHandWeapon[2]{}; // each hand's last weapon id (gearFrame), kept a moment after the hand lets it go:
ClientStamp lastHandSeen[2];     // the blow that put the blade in may come in after the hand is empty
constexpr double handWeaponKept = 0.5;
void             payOwedBlood();

} // namespace
namespace detail
{
[[nodiscard]] int parkIndex(const entity_t* e)
{
    return e >= parkKeys && e < parkKeys + maxParked ? static_cast<int>(e - parkKeys) : -1;
}
} // namespace detail
namespace
{

void resetGear()
{
    maskOfWeapon.clear();
    clearSeatBlood(true);
    splashes.clear();
    for (OwedBlood& o : owedBlood)
    {
        o = OwedBlood{};
    }
    lastHandWeapon[0] = lastHandWeapon[1] = 0;
}

} // namespace

namespace detail
{

[[nodiscard]] bool enabled()
{
    return vr_wounds.value != 0.f || vr_wounds_burns.value != 0.f || vr_wounds_wet.value != 0.f;
}

} // namespace detail

namespace
{

// What the options let a splat paint.
[[nodiscard]] glm::vec4 allowed(glm::vec4 paint)
{
    if (!vr_wounds.value)
    {
        paint.r = 0.f;
    }
    if (!vr_wounds_burns.value)
    {
        paint.g = paint.a = 0.f;
    }
    if (!vr_wounds_wet.value)
    {
        paint.b = 0.f;
    }
    return paint;
}

[[nodiscard]] int poolSize()
{
    return za::clamp(static_cast<int>(vr_wounds_pool.value), 8, 256);
}

// vr_wounds_own_res: 0, or a power of two from 512 to 2048.
[[nodiscard]] int detailRes(float value)
{
    const int want = static_cast<int>(value);
    if (want <= 0)
    {
        return 0;
    }
    int res = 512;
    while (res < want && res < 2048)
    {
        res *= 2;
    }
    return res;
}

} // namespace
namespace detail
{
[[nodiscard]] int ownRes()
{
    return detailRes(vr_wounds_own_res.value);
}
[[nodiscard]] int bodyRes()
{
    return za::max(ownRes(), detailRes(vr_wounds_body_res.value));
}
} // namespace detail
namespace
{

} // namespace
namespace detail
{
[[nodiscard]] int maskCount()
{
    return static_cast<int>(masks.size());
}
} // namespace detail
namespace
{

// Where mask `layer` lives: the pool's array or the fine one, its layer there, its side.
} // namespace
namespace detail
{
[[nodiscard]] bool isFine(int layer)
{
    return layer >= layers;
}
} // namespace detail
namespace
{

[[nodiscard]] GLuint textureOf(int layer)
{
    return isFine(layer) ? fineArray : array;
}

[[nodiscard]] int layerIn(int layer)
{
    return isFine(layer) ? layer - layers : layer;
}

[[nodiscard]] int sideOf(int layer)
{
    return isFine(layer) ? fineSize : layerSize;
}

// Your body's right side's layer: the last fine one, or with your body in the pool (vr_wounds_own_res 0, chunky) the
// pool's last, an extra one (-1: none). Never another model's.
[[nodiscard]] int twinLayer()
{
    return fineSize > 0 ? layers + ownSlots - 1 : layers - 1;
}

[[nodiscard]] bool isSided(int layer)
{
    const Mask& m = masks[static_cast<za::SizeT>(layer)];
    return layer != twinLayer() && m.sides[0] + m.sides[1] > 0.f;
}

// The layer of bloodArray holding the blood not its own on mask layer `in` (one of layersOf's): a fine mask's its own
// layer there; chunky, your body's and hands' (in the pool) one each, your body's right side the last. -1: none (the
// rest: monsters, gear).
} // namespace
namespace detail
{
[[nodiscard]] int bloodLayerOf(int in)
{
    if (!bloodArray)
    {
        return -1;
    }
    if (isFine(in))
    {
        return layerIn(in);
    }
    return in == twinLayer() ? ownSlots - 1 : masks[static_cast<za::SizeT>(in)].otherSlot;
}
} // namespace detail
namespace
{

// Mask `layer` keeps the blood on it that isn't its own apart (your body's and hands'): healing leaves that.
} // namespace
namespace detail
{
[[nodiscard]] bool hasOther(int layer)
{
    return bloodLayerOf(layer) >= 0;
}
} // namespace detail
namespace
{

// Chunky: a free layer of bloodArray for one of your masks in the pool (-1 none; the last is your body's right side's).
[[nodiscard]] int freeOtherSlot()
{
    for (int slot = 0; slot < ownSlots - 1; slot++)
    {
        bool taken = fineSize > 0 && masks[static_cast<za::SizeT>(layers + slot)].ent;
        for (const Mask& m : masks)
        {
            taken = taken || (m.ent && m.otherSlot == slot);
        }
        if (!taken)
        {
            return slot;
        }
    }
    return -1;
}

// The layers mask `layer` is drawn in and the side each takes (-1 all of it): two for your body's, one for the rest.
} // namespace
namespace detail
{
int layersOf(int layer, int out[2], int side[2])
{
    if (isSided(layer))
    {
        out[0]  = layer;
        side[0] = 0;
        out[1]  = twinLayer();
        side[1] = 1;
        return 2;
    }
    out[0]  = layer;
    side[0] = -1;
    return 1;
}
} // namespace detail
namespace
{

// The bones of a body's right side (names ending in _r: make_vrbody.py's), as two whole numbers of 24 bits: your body's
// mask is one a side. None for any other model.
void rightBones(const qmodel_t* model, float out[2])
{
    modelmeta::rightBones(model, out);
}

} // namespace
namespace detail
{
void attach(GLenum target, int layer)
{
    flushPaints();    // (what is queued drawn first: a subtract, a wash, a read back after it)
    drawLater(layer); // (and what waits for a later frame, on this layer)
    GL_FramebufferTextureLayerFunc(target, GL_COLOR_ATTACHMENT0, textureOf(layer), 0, layerIn(layer));
}
} // namespace detail
namespace
{

// Your mask's other blood (bloodArray: not yours), for mask layer `in` (one of layersOf's).
} // namespace
namespace detail
{
void attachBlood(GLenum target, int in)
{
    flushPaints();
    GL_FramebufferTextureLayerFunc(target, GL_COLOR_ATTACHMENT0, bloodArray, 0, bloodLayerOf(in));
}
} // namespace detail
namespace
{

// (GL_DeleteNativeTexture: out of the engine's bound-texture cache too, as the names come back at once in ensureTexture.)
void releaseTexture()
{
    woundsScratch.pending.clear(); // (their layers gone)
    woundsScratch.later.clear();
    woundsScratch.nextOwn  = 0;
    woundsScratch.burnLast = false;
    if (array)
    {
        GL_DeleteNativeTexture(array);
        array = 0;
    }
    if (fineArray)
    {
        GL_DeleteNativeTexture(fineArray);
        fineArray = 0;
    }
    if (bloodArray)
    {
        GL_DeleteNativeTexture(bloodArray);
        bloodArray = 0;
    }
    fineSize = 0;
    if (washStencil)
    {
        GL_DeleteNativeTexture(washStencil);
        washStencil     = 0;
        washStencilSize = 0;
    }
    if (fbo)
    {
        GL_DeleteFramebuffersFunc(1, &fbo);
        fbo = 0;
    }
    layers = 0;
    masks.clear();
    maskOf.clear();
    resetGear();
}

// The texture array and its framebuffer, `poolSize()` layers, and the fine masks (made again, empty, when either changes).
} // namespace
namespace detail
{
bool ensureTexture()
{
    const int wantOwn = ownRes(), wantBody = bodyRes();
    const int wantFine = za::max(wantOwn, wantBody);
    const int want     = poolSize() + (wantFine > 0 ? 0 : 1); // (chunky: your body's right side, an extra layer)
    if (array && layers == want && fineSize == wantFine && allocatedOwnRes == wantOwn && allocatedBodyRes == wantBody)
    {
        return true;
    }
    releaseTexture();
    glGenTextures(1, &array);
    GL_BindNative(GL_TEXTURE0, GL_TEXTURE_2D_ARRAY, array);
    GL_TexStorage3DFunc(GL_TEXTURE_2D_ARRAY, 1, GL_RGBA8, layerSize, layerSize, want);
    GL_ObjectLabelFunc(GL_TEXTURE, array, -1, "wound slots"); // (vr_vram_report)
    glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    if (wantFine > 0)
    {
        // Read smoothly (bilinear) on their own finer grid, not the skin's: soft edges, and a relief from their slopes.
        glGenTextures(1, &fineArray);
        GL_BindNative(GL_TEXTURE0, GL_TEXTURE_2D_ARRAY, fineArray);
        GL_TexStorage3DFunc(GL_TEXTURE_2D_ARRAY, 1, GL_RGBA8, wantFine, wantFine, ownSlots);
        GL_ObjectLabelFunc(GL_TEXTURE, fineArray, -1, "wound fine slots"); // (vr_vram_report)
        glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    }
    // The blood on you that isn't yours, one channel: healing takes your wounds' off, not it (water does). Fine: as the
    // fine masks, read smoothly; chunky (your masks in the pool): a pool layer's size, one each (the shader's texelFetch).
    const int otherSide = wantFine > 0 ? wantFine : layerSize;
    glGenTextures(1, &bloodArray);
    GL_BindNative(GL_TEXTURE0, GL_TEXTURE_2D_ARRAY, bloodArray);
    GL_TexStorage3DFunc(GL_TEXTURE_2D_ARRAY, 1, GL_R8, otherSide, otherSide, ownSlots);
    GL_ObjectLabelFunc(GL_TEXTURE, bloodArray, -1, "wound blood slots"); // (vr_vram_report)
    glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_MIN_FILTER, wantFine > 0 ? GL_LINEAR : GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_MAG_FILTER, wantFine > 0 ? GL_LINEAR : GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    GL_BindNative(GL_TEXTURE0, GL_TEXTURE_2D_ARRAY, 0);
    GL_GenFramebuffersFunc(1, &fbo);
    GL_LabelNewFramebuffer(fbo, "wound slots");
    layers           = want;
    fineSize         = wantFine;
    allocatedOwnRes  = wantOwn;
    allocatedBodyRes = wantBody;
    masks.clear();
    masks.resize(static_cast<za::SizeT>(want + (wantFine > 0 ? ownSlots : 0)), Mask{});
    maskOf.clear();
    resetGear();
    Con_DPrintf("wounds: %d masks of %dx%d (%.1f MB), yours %dx%d (%.1f MB), the blood not yours %dx%d (%.1f MB)\n",
                want,
                layerSize,
                layerSize,
                static_cast<double>(want) * layerSize * layerSize * 4.0 / (1024.0 * 1024.0),
                wantFine,
                wantFine,
                static_cast<double>(wantFine > 0 ? ownSlots : 0) * wantFine * wantFine * 4.0 / (1024.0 * 1024.0),
                otherSide,
                otherSide,
                static_cast<double>(ownSlots) * otherSide * otherSide / (1024.0 * 1024.0));
    return true;
}
} // namespace detail
namespace
{

// ----------------------------------------------------------------------------
// Drawing into the masks: begun once for a frame's paints, in the view's setup (VR_SetupViewEntities, before R_RenderView).
// Nothing reads back what was bound (a glGet waits for the driver's thread): at the end the window's framebuffer is
// bound, as after the shadow maps; R_RenderScene binds the scene's target and sets its viewport before it draws.

void begin()
{
    if (painting)
    {
        return;
    }
    painting = true;
    GL_BindFramebufferFunc(GL_DRAW_FRAMEBUFFER, fbo);
}

} // namespace
namespace detail
{
void end()
{
    if (!painting)
    {
        return;
    }
    flushPaints();
    painting = false;
    GL_BlendEquationFunc(GL_FUNC_ADD);
    GL_SetState(GLS_BLEND_OPAQUE | GLS_CULL_BACK | GLS_ATTRIBS(0));
    glBlendFunc(GL_ONE, GL_ZERO); // what GLS_BLEND_OPAQUE sets (the cache believes it)
    GL_BindFramebufferFunc(GL_DRAW_FRAMEBUFFER, 0);
}
} // namespace detail
namespace
{

void target(int layer, const Mask& m)
{
    attach(GL_DRAW_FRAMEBUFFER, layer);
    glViewport(0, 0, m.w, m.h);
}

// Takes `amount` (0..1 each: r g b a) off every texel of mask `layer` (all of its layer: 1 clears it; your body's: both
// sides), and its blood off the blood on it that isn't its own (a fine mask's), unless `ownOnly` (healing).
// `only`: that one of its layers (layersOf) alone.
void subtract(int layer, const glm::vec4& amount, bool ownOnly = false, int only = -1)
{
    begin();
    const Mask& m = masks[static_cast<za::SizeT>(layer)];
    if (vr_wounds_debug.value >= 3)
    {
        Con_Printf("wounds: mask %d (%s) less %.2f %.2f %.2f %.2f\n",
                   layer,
                   m.model ? m.model->name : "-",
                   amount.r,
                   amount.g,
                   amount.b,
                   amount.a);
    }
    int        in[2], side[2];
    const int  n     = layersOf(layer, in, side);
    const bool other = !ownOnly && amount.r > 0.f && hasOther(layer);
    for (int k = 0; k < n * (other ? 2 : 1); k++)
    {
        if (only >= 0 && k != only)
        {
            continue;
        }
        if (k < n)
        {
            attach(GL_DRAW_FRAMEBUFFER, in[k]);
        }
        else
        {
            attachBlood(GL_DRAW_FRAMEBUFFER, in[k - n]);
        }
        glViewport(0, 0, amount == glm::vec4{1.f} ? sideOf(layer) : m.w, amount == glm::vec4{1.f} ? sideOf(layer) : m.h);
        GL_UseProgram(glprogs.viewblend);
        GL_SetState(GLS_BLEND_OPAQUE | GLS_NO_ZTEST | GLS_NO_ZWRITE | GLS_CULL_NONE | GLS_ATTRIBS(0));
        glBlendFunc(GL_ONE, GL_ONE);
        GL_BlendEquationFunc(GL_FUNC_REVERSE_SUBTRACT);
        GL_Uniform4fvFunc(0, 1, &amount.x);
        // The view blend's blood (uniforms 2 and 4, vr_blood.h) off: the program keeps what V_PolyBlend's
        // VR_BloodBind last set, and its blood-mixed colour would be subtracted instead of `amount`.
        GL_Uniform4fFunc(2, 0.f, 0.f, 0.f, 0.f);
        GL_Uniform4fFunc(4, 0.f, 0.f, 0.f, 0.f);
        glDrawArrays(GL_TRIANGLES, 0, 3);
        glBlendFunc(GL_ONE, GL_ZERO);
    }
}

} // namespace
namespace detail
{
void clearMask(int layer)
{
    subtract(layer, glm::vec4{1.f});
}
} // namespace detail
namespace
{

// `n` splats painted on `e` into the bound layer (the blending set): an alias model by its skin, a held brush model (a
// box) by its box (r_world.c's R_PaintBrushWounds).
void paintModel(entity_t* e, int n, const float* splats, int side)
{
    if (e->model && e->model->type == mod_brush)
    {
        R_PaintBrushWounds(e, n, splats);
    }
    else
    {
        R_PaintAliasWounds(e, n, splats, side);
    }
}

// A skin's height in texels as its texture was made (0: none).
[[nodiscard]] int skinRows(const qmodel_t* model)
{
    if (!model || model->type != mod_alias)
    {
        return 0;
    }
    auto* hdr = static_cast<aliashdr_t*>(Mod_Extradata(const_cast<qmodel_t*>(model)));
    if (!hdr || hdr->numskins <= 0)
    {
        return 0;
    }
    const gltexture_t* t = hdr->gltextures[0][0];
    return t ? static_cast<int>(t->source_height) : hdr->skinheight;
}

// ... and its width.
[[nodiscard]] int skinCols(const qmodel_t* model)
{
    if (!model || model->type != mod_alias)
    {
        return 0;
    }
    auto* hdr = static_cast<aliashdr_t*>(Mod_Extradata(const_cast<qmodel_t*>(model)));
    if (!hdr || hdr->numskins <= 0)
    {
        return 0;
    }
    const gltexture_t* t = hdr->gltextures[0][0];
    return t ? static_cast<int>(t->source_width) : hdr->skinwidth;
}

// Whether part `part` of gun `gun` reads the gun's mask (view::gunPartsOf): its skin as wide, as tall or taller (rows
// added under it).
[[nodiscard]] bool readsAsGun(const entity_t* part, const entity_t* gun)
{
    const int w = skinCols(gun->model);
    // NOLINTNEXTLINE(clang-analyzer-core.NullDereference): callers pass live entities
    return w > 0 && skinCols(part->model) == w && skinRows(part->model) >= skinRows(gun->model);
}

// A gun's part `part` reads (and takes) the blood of the gun `gun` it stands for (view::gunPartsOf): the open super
// shotgun's skin the gun's with rows added under it, so its mask's height read as this much more (1: the same, the auto
// pump's).
[[nodiscard]] float partRows(const entity_t* part, const entity_t* gun)
{
    const int a = skinRows(part ? part->model : nullptr);
    const int b = skinRows(gun ? gun->model : nullptr);
    return a > b && b > 0 ? static_cast<float>(a) / static_cast<float>(b) : 1.f;
}

// What `e` is drawn as this frame: itself, or its parts (the open super shotgun's, the auto pump's: painted, washed
// through them).
[[nodiscard]] int drawnAs(entity_t* e, entity_t* out[2])
{
    const int n = view::gunPartsOf(e, out);
    if (n > 0)
    {
        return n;
    }
    out[0] = e;
    return 1;
}

// The bound layer's region for `e` drawn as `as` (one of its parts: its rows read further).
void targetAs(const Mask& m, const entity_t* e, const entity_t* as)
{
    glViewport(0, 0, m.w, as == e ? m.h : static_cast<int>(za::lround(static_cast<float>(m.h) * partRows(as, e))));
}

// One layer's draw of a mask's queued paints (`in`, `side`: layersOf's).
void drawPaint(const PendingPaint& p, const int in, const int side)
{
    const Mask& m = masks[static_cast<za::SizeT>(p.layer)];
    entity_t*   as[2];
    const int   drawn = drawnAs(p.e, as);
    target(in, m);
    if (p.other) // (blood that isn't yours: its own channel, healing leaves it)
    {
        attachBlood(GL_DRAW_FRAMEBUFFER, in);
    }
    for (int d = 0; d < drawn; d++)
    {
        targetAs(m, p.e, as[d]);
        for (za::SizeT i = 0; i < p.splats.size(); i += maxSplats)
        {
            const int n = static_cast<int>(za::min<za::SizeT>(maxSplats, p.splats.size() - i));
            GL_BlendEquationFunc(GL_MAX);
            paintModel(as[d], n, &p.splats[i].v[0].x, side);
        }
    }
}

// The control of the tests and the measures: every paint and step in its own frame, on every mask, as it was.
[[nodiscard]] bool allAtOnce()
{
    return vr_wounds_debug.value < 0.f;
}

// Whether `p` may wait a few frames: burns alone, on your own body or hands. A draw into a mask loads and stores its
// whole layer on the Quest, and a flame's burns took one of each of your body's two and your hands' in the same frame.
[[nodiscard]] bool mayWait(const PendingPaint& p)
{
    if (allAtOnce() || p.other || !masks[static_cast<za::SizeT>(p.layer)].view)
    {
        return false;
    }
    for (const Splat& s : p.splats)
    {
        if (static_cast<int>(s.v[1].w + 0.5f) != 1)
        {
            return false;
        }
    }
    return true;
}

// Waiting paint `i` drawn, where its thing is now.
void drawLaterAt(const za::SizeT i)
{
    LaterPaint l = ZA_MOVE(woundsScratch.later[i]);
    woundsScratch.later.erase(woundsScratch.later.begin() + i); // (first: attach asks for its layer's)
    const glm::vec3 moved = geom::vec(l.paint.e->origin) - l.at;
    for (Splat& s : l.paint.splats)
    {
        s.v[0] += glm::vec4{moved, 0.f};
        s.v[3] += glm::vec4{moved, 0.f}; // (its noise with it: PaintBurn)
    }
    const bool alone = !painting; // (a read back between two frames)
    begin();
    drawPaint(l.paint, l.in, l.side);
    GL_BlendEquationFunc(GL_FUNC_ADD);
    if (alone)
    {
        end();
    }
}

} // namespace
namespace detail
{
// The paints waiting on layer `in` drawn (before anything else reads it or takes off it).
void drawLater(const int in)
{
    for (za::SizeT i = 0; i < woundsScratch.later.size();)
    {
        if (woundsScratch.later[i].in == in)
        {
            drawLaterAt(i);
            i = 0;
        }
        else
        {
            i++;
        }
    }
}

// The frame's paints drawn (paint's PendingPaint): before anything else binds a mask (attach: a subtract, a wash, a
// read back), a mask is freed or the frame's painting ends.
void flushPaints()
{
    za::Vector<PendingPaint>& drawing = woundsScratch.drawing;
    if (woundsScratch.pending.empty())
    {
        return;
    }
    drawing.swap(woundsScratch.pending); // (attach, called here: nothing left to draw first)
    woundsScratch.pending.clear();
    for (PendingPaint& p : drawing)
    {
        int        in[2], side[2];
        const int  count = layersOf(p.layer, in, side);
        const bool wait  = mayWait(p);
        for (int k = 0; k < count;
             k++) // (your body's: its left side and middle into its layer, its right side into the last)
        {
            if (wait)
            {
                const auto at = geom::vec(p.e->origin);
                // Only a second layer needs a copy. Transfer the final owner's buffer.
                woundsScratch.later.pushBack(LaterPaint{k + 1 == count ? ZA_MOVE(p) : p, in[k], side[k], at});
            }
            else
            {
                drawPaint(p, in[k], side[k]);
            }
        }
    }
    GL_BlendEquationFunc(GL_FUNC_ADD);
    drawing.clear();
}
} // namespace detail
namespace
{
} // namespace
namespace detail
{
void paint(int layer, entity_t* e, const SplatList& splats)
{
    if (splats.empty())
    {
        return;
    }
    begin();
    const bool                other   = foreign && hasOther(layer);
    za::Vector<PendingPaint>& pending = woundsScratch.pending;
    PendingPaint*             to      = nullptr;
    for (PendingPaint& p : pending)
    {
        if (p.layer == layer && p.e == e && p.other == other)
        {
            to = &p;
            break;
        }
    }
    if (!to)
    {
        pending.emplaceBack();
        to        = &pending.back();
        to->layer = layer;
        to->e     = e;
        to->other = other;
        to->splats.clear();
    }
    for (const Splat& s : splats)
    {
        // (your body's and hands' wounds are each painted on all three, bridgeOwnWound: the same splat comes thrice)
        bool have = false;
        for (za::SizeT i = 0; i < to->splats.size() && !have && !allAtOnce(); i++)
        {
            const Splat& o = to->splats[i];
            have = o.v[0] == s.v[0] && o.v[1] == s.v[1] && o.v[2] == s.v[2] && o.v[3] == s.v[3] && o.v[4] == s.v[4];
        }
        if (!have)
        {
            to->splats.pushBack(s);
        }
    }
    masks[static_cast<za::SizeT>(layer)].painted = vr_gametime;
    for (const Splat& s : splats)
    {
        if (s.v[2].x > 0.f)
        {
            masks[static_cast<za::SizeT>(layer)].rainLeft = 1.f; // (blood for the rain to wash off)
        }
        if (s.v[2].x > 0.f && s.v[1].w != 3.f) // blood, not a liquid's line (bloodInWater)
        {
            masks[static_cast<za::SizeT>(layer)].bled = cl.time;
            break;
        }
    }
    paintsTotal++;
}
} // namespace detail
namespace
{

// ----------------------------------------------------------------------------
// The masks.

// A brush model's box mask (a held prop's, `box`: an ammo or health box, an explosive box; vr_glsl.h's BoxWounds): six
// cells, 3 x 2, a side of its box each, its largest side boxTexels texels across a cell (at most a third of a layer).
constexpr float boxTexels = 2.5f; // a unit (the monsters' skins' about 2)

// Its skin's shape: the region of a layer its mask takes (the skin's size up to 256 on its longer side; a fine mask's:
// its longer side `fine`, finer than the skin; a held brush model's, `box`: its box's six cells). False for a model its
// mask can't be for (not an alias model nor such a brush model, several surfaces: several skins over one layout).
[[nodiscard]] bool regionOf(const qmodel_t* model, int& w, int& h, int fine, bool box = false)
{
    if (model && model->type == mod_brush && box && fine <= 0)
    {
        const float side = za::max(model->maxs[0] - model->mins[0],
                                   za::max(model->maxs[1] - model->mins[1], model->maxs[2] - model->mins[2]));
        if (side <= 0.f)
        {
            return false;
        }
        const int cell = za::clamp(static_cast<int>(za::lround(side * boxTexels)), 8, layerSize / 3);
        w              = cell * 3;
        h              = cell * 2;
        return true;
    }
    if (!model || model->type != mod_alias)
    {
        return false;
    }
    auto* hdr = static_cast<aliashdr_t*>(Mod_Extradata(const_cast<qmodel_t*>(model)));
    // One surface, or the jointed hand's and bare forearms' glove shells after it (vr_handrig.cpp gloveShells: the
    // skin's layout, u + 2; only the first surface is painted, the shells read its mask), or a body's detailed head
    // after them (vr_rangerhead.cpp: its texels its own skin's, the mask read there all the same).
    if (!hdr ||
        (Mod_NextSurface(hdr) && !handrig::gloveShellSurfaces(model->name) && !rangerhead::hasOwnMesh(model->name)) ||
        hdr->numskins <= 0)
    {
        return false;
    }
    const gltexture_t* t  = hdr->gltextures[0][0];
    const int          sw = t ? static_cast<int>(t->source_width) : hdr->skinwidth;
    const int          sh = t ? static_cast<int>(t->source_height) : hdr->skinheight;
    if (sw <= 0 || sh <= 0)
    {
        return false;
    }
    const int   side = fine > 0 ? fine : layerSize;
    const float k    = fine > 0 ? static_cast<float>(fine) / static_cast<float>(za::max(sw, sh))
                                : za::min(1.f, static_cast<float>(layerSize) / static_cast<float>(za::max(sw, sh)));
    w                = za::clamp(static_cast<int>(za::lround(sw * k)), 4, side);
    h                = za::clamp(static_cast<int>(za::lround(sh * k)), 4, side);
    return true;
}

// The player's body builds share their skin's layout: a mask stays across them.
[[nodiscard]] bool sameLayout(const qmodel_t* a, const qmodel_t* b)
{
    if (a == b)
    {
        return true;
    }
    if (!a || !b)
    {
        return false;
    }
    // A ragdoll's skinned model and its own (vr_ragdoll.cpp: "<model>#rag", its skins), the authored rig's (vr_rig2.cpp:
    // "<model>#rig2"): the mask stays across the swap (modelmeta::skinnedCopy, sourceName).
    const qmodel_t* copy = modelmeta::skinnedCopy(a) ? a : modelmeta::skinnedCopy(b) ? b : nullptr;
    char            base[MAX_QPATH];
    if (copy && modelmeta::sourceName(copy->name, base, sizeof(base)) && ZA_STRCMP(base, (copy == a ? b : a)->name) == 0)
    {
        return true;
    }
    // A gun and its other ammo's (view::sameGun: the lava nailguns, the multi-rocket launchers, the plasma gun: the
    // mission packs' reskins of id's, their skins laid out alike): one gun, its blood kept across an ammo switch.
    if (view::sameGun(a, b) && skinCols(a) == skinCols(b) && skinRows(a) == skinRows(b) && skinCols(a) > 0)
    {
        return true;
    }
    return modelmeta::has(a, modelmeta::Trait::Body) && modelmeta::has(b, modelmeta::Trait::Body);
}

void freeMask(int layer)
{
    flushPaints(); // (a queued paint reads its mask's size and model)
    woundsScratch.later.erase(za::removeIf(woundsScratch.later.begin(),
                                           woundsScratch.later.end(),
                                           [layer](const LaterPaint& l) { return l.paint.layer == layer; }),
                              woundsScratch.later.end());
    Mask& m = masks[static_cast<za::SizeT>(layer)];
    if (m.ent)
    {
        maskOf.erase(m.ent); // (a parked one's key free again)
    }
    if (m.weapon)
    {
        if (const auto it = maskOfWeapon.find(m.weapon); it != maskOfWeapon.end() && it->second == layer)
        {
            maskOfWeapon.erase(it);
        }
    }
    m = Mask{};
}

// The mask of `e` (made, empty, when `create`), or -1. `box`: a brush model too (a held prop: its box mask).
} // namespace
namespace detail
{
int acquire(const entity_t* e, bool view, bool create, bool box)
{
    if (!ensureTexture())
    {
        return -1;
    }
    const auto it = maskOf.find(e);
    if (it != maskOf.end())
    {
        Mask& m = masks[static_cast<za::SizeT>(it->second)];
        if (sameLayout(m.model, e->model))
        {
            if (m.model != e->model && m.sides[0] + m.sides[1] > 0.f)
            {
                rightBones(e->model, m.sides); // another build: its bones' order may differ
            }
            m.model = e->model;
            return it->second;
        }
        freeMask(it->second); // another model now
    }
    if (!create)
    {
        return -1;
    }
    // The tall body atlas needs finer blood than the hands to give their arms comparable texels per metre.
    // Preserve vr_wounds_own_res (including chunky hands); a body-only minimum selects its fine mask.
    const int  resolution = modelmeta::has(e->model, modelmeta::Trait::Body) ? bodyRes() : ownRes();
    const bool fine       = view && fineSize > 0 && resolution > 0;
    int        w = 0, h = 0;
    if (!regionOf(e->model, w, h, fine ? resolution : 0, box))
    {
        return -1;
    }

    // A free layer, else the one least worth keeping: drawn longest ago (and farther), never the player's own (in the
    // fine masks: the one drawn longest ago, a body or hand no longer drawn).
    int             best      = -1;
    float           bestScore = -1.f;
    const glm::vec3 eye{r_refdef.vieworg[0], r_refdef.vieworg[1], r_refdef.vieworg[2]};
    const int       end = fine || fineSize == 0 ? twinLayer() : layers; // (not your body's right side's layer)
    for (int i = fine ? layers : 0; i < end; i++)
    {
        const Mask& m = masks[static_cast<za::SizeT>(i)];
        if (fine)
        {
            bool shared = false;
            for (int p = 0; p < layers; p++)
            {
                const Mask& pooled = masks[static_cast<za::SizeT>(p)];
                shared             = shared || (pooled.ent && pooled.otherSlot == i - layers);
            }
            if (shared)
            {
                continue;
            }
        }
        if (!m.ent)
        {
            best = i;
            break;
        }
        if ((m.view && !fine) || m.painted == vr_gametime)
        {
            continue;
        }
        const glm::vec3 at{m.ent->origin[0], m.ent->origin[1], m.ent->origin[2]};
        const float score = static_cast<float>(vr_gametime - m.lastDrawn) + (fine ? 0.f : glm::distance(at, eye) / 300.f);
        if (score > bestScore)
        {
            bestScore = score;
            best      = i;
        }
    }
    if (best < 0)
    {
        return -1;
    }
    freeMask(best);
    Mask& m     = masks[static_cast<za::SizeT>(best)];
    m.ent       = e;
    m.model     = e->model;
    m.w         = w;
    m.h         = h;
    m.view      = view;
    m.lastDrawn = vr_gametime;
    if (view)
    {
        rightBones(e->model, m.sides); // (your body's: one layer a side, fine or chunky)
        if (!fine)
        {
            m.otherSlot = freeOtherSlot(); // (chunky: the blood on it not yours kept apart too, as the fine masks')
        }
    }
    maskOf[e] = best;
    subtract(best, glm::vec4{1.f}); // empty
    return best;
}
} // namespace detail
namespace
{

// ----------------------------------------------------------------------------
// Splats.

} // namespace
namespace detail
{
[[nodiscard]] Splat woundSplat(
    const glm::vec3& c,
    float            r,
    const glm::vec3& axis,
    const glm::vec3& along,
    float            stretch,
    float            depth,
    float            facing,
    float            run,
    const glm::vec4& what)
{
    Splat s;
    s.v[0] = glm::vec4{c, r};
    s.v[1] = glm::vec4{axis, 0.f};
    s.v[2] = allowed(what);
    s.v[3] = glm::vec4{along, vrand::xorshiftRange(rng, 0.f, 97.f)};
    s.v[4] = glm::vec4{depth, facing, stretch, run};
    return s;
}
} // namespace detail
namespace
{

// Charred fully within `inner` of `c`, raggedly out to `r`.
[[nodiscard]] Splat burnSplat(const glm::vec3& c,
                              float            r,
                              float            inner,
                              const glm::vec3& axis,
                              bool             blast,
                              float            facing,
                              const glm::vec4& what)
{
    Splat s;
    s.v[0] = glm::vec4{c, r};
    s.v[1] = glm::vec4{axis, blast ? 2.f : 1.f};
    s.v[2] = allowed(what);
    s.v[3] = glm::vec4{0.f, 0.f, 0.f, vrand::xorshiftRange(rng, 0.f, 97.f)};
    s.v[4] = glm::vec4{inner, facing, 0.55f, 0.f};
    return s;
}

// Everything under `surface` (world height), fully `soak` units under it; `patch` > 0: only in patches.
[[nodiscard]] Splat liquidSplat(float surface, float soak, float patch, const glm::vec4& what)
{
    Splat s;
    s.v[0] = glm::vec4{0.f, 0.f, surface, soak};
    s.v[1] = glm::vec4{0.f, 0.f, 1.f, 3.f};
    s.v[2] = allowed(what);
    s.v[3] = glm::vec4{0.f, 0.f, 0.f, vrand::xorshiftRange(rng, 0.f, 97.f)};
    s.v[4] = glm::vec4{0.f, 0.f, patch, 0.f};
    return s;
}

[[nodiscard]] bool paintsAnything(const Splat& s)
{
    return s.v[2] != glm::vec4{0.f};
}

// How big a blow's wound is (world units), how far it runs down.
struct WoundSize
{
    float r{2.f};
    float stretch{1.f};
    float run{0.f};
};

// `blunt`: a melee blow by a blunt thing (the event's extra 1: a pommel, a fist, a brick): rounder.
[[nodiscard]] WoundSize woundSize(int kind, int amount, bool blunt = false)
{
    WoundSize   s;
    const float a = static_cast<float>(amount);
    switch (kind)
    {
        case KindShot:
            s.r = za::min(1.6f + 0.1f * a, 3.f);
            break;
        case KindMelee:
            s.r       = za::min(2.4f + 0.05f * a, 5.f);
            s.stretch = blunt ? vrand::xorshiftRange(rng, 1.f, 1.4f) : vrand::xorshiftRange(rng, 1.8f, 2.6f);
            break;
        default:
            s.r = za::min(2.f + 0.07f * a, 3.8f);
            break;
    }
    s.r *= vrand::xorshiftRange(rng, 0.85f, 1.15f);
    const float runChance = kind == KindShot ? 0.45f : kind == KindMelee ? 1.f : 0.75f;
    if (vrand::xorshift01(rng) < runChance)
    {
        s.run = s.r * vrand::xorshiftRange(rng, 1.5f, kind == KindMelee ? 4.f : 3.f);
    }
    return s;
}

// ----------------------------------------------------------------------------
// Where a blow meets a model: its triangles as drawn (vr_modelcollide.cpp; Quake's alias models), wound clockwise
// seen from outside.

struct Surface
{
    za::Vector<glm::vec3> tris; // three corners each
    glm::vec3             lo{0.f}, hi{0.f};
};

[[nodiscard]] glm::vec3 outward(const glm::vec3& a, const glm::vec3& b, const glm::vec3& c)
{
    const glm::vec3 n = glm::cross(b - a, c - a);
    const float     l = glm::length(n);
    return l > 1e-8f ? -n / l : glm::vec3{0.f, 0.f, 1.f};
}

bool surfaceOf(const entity_t& e, int num, Surface& out)
{
    if (!modelcollide::drawnTriangles(e, num, out.tris) || out.tris.empty())
    {
        return false;
    }
    out.lo = glm::vec3{1e30f};
    out.hi = glm::vec3{-1e30f};
    for (const glm::vec3& p : out.tris)
    {
        out.lo = glm::min(out.lo, p);
        out.hi = glm::max(out.hi, p);
    }
    return true;
}

// The point on the model a blow at `org` going `dir` struck: the front face the line through it meets nearest to it
// (64 units either side), else the front-facing triangle nearest the line. Its outward normal too.
// (strikeTriangles: the struck triangle's first corner too.)
bool strikeTris(za::Span<const glm::vec3> tris, const glm::vec3& org, const glm::vec3& dir, glm::vec3& at, glm::vec3& normal, int& tri)
{
    tri                   = -1;
    const glm::vec3 a0    = org - dir * 64.f;
    const glm::vec3 d     = dir * 128.f;
    float           bestT = 1e30f;
    for (za::SizeT i = 0; i + 2 < tris.size(); i += 3)
    {
        const glm::vec3& a  = tris[i];
        const glm::vec3  e1 = tris[i + 1] - a, e2 = tris[i + 2] - a;
        const glm::vec3  pv  = glm::cross(d, e2);
        const float      det = glm::dot(e1, pv);
        if (det >= -1e-9f) // not going into its front
        {
            continue;
        }
        const float     inv = 1.f / det;
        const glm::vec3 tv  = a0 - a;
        const float     u   = glm::dot(tv, pv) * inv;
        if (u < 0.f || u > 1.f)
        {
            continue;
        }
        const glm::vec3 qv = glm::cross(tv, e1);
        const float     v  = glm::dot(d, qv) * inv;
        if (v < 0.f || u + v > 1.f)
        {
            continue;
        }
        const float t = glm::dot(e2, qv) * inv;
        if (t < 0.f || t > 1.f)
        {
            continue;
        }
        if (za::fabs(t - 0.5f) < za::fabs(bestT - 0.5f))
        {
            bestT  = t;
            at     = a0 + d * t;
            normal = outward(a, tris[i + 1], tris[i + 2]);
            tri    = static_cast<int>(i);
        }
    }
    if (bestT < 1e29f)
    {
        return true;
    }
    // Missed (the box was struck, not the model): the facing triangle nearest the line.
    float best = 1e30f;
    for (za::SizeT i = 0; i + 2 < tris.size(); i += 3)
    {
        const glm::vec3 n = outward(tris[i], tris[i + 1], tris[i + 2]);
        if (glm::dot(n, dir) > -0.2f)
        {
            continue;
        }
        const glm::vec3 c     = (tris[i] + tris[i + 1] + tris[i + 2]) / 3.f;
        const glm::vec3 rel   = c - org;
        const float     along = glm::dot(rel, dir);
        const float     off   = glm::length(rel - dir * along) + za::fabs(along) * 0.25f;
        if (off < best)
        {
            best   = off;
            at     = c;
            normal = n;
            tri    = static_cast<int>(i);
        }
    }
    if (best >= 24.f)
    {
        tri = -1;
    }
    return best < 24.f;
}

bool strike(const Surface& s, const glm::vec3& org, const glm::vec3& dir, glm::vec3& at, glm::vec3& normal)
{
    int tri;
    return strikeTris(s.tris, org, dir, at, normal, tri);
}

// A point on a model's surface and the surface's outward normal there.
struct SurfacePoint
{
    glm::vec3 p;
    glm::vec3 n;
};

// Up to `count` points of the model facing `from` (a blast's centre), nearer ones likelier.
void facingPoints(const Surface& s, const glm::vec3& from, int count, za::Vector<SurfacePoint>& out)
{
    const za::SizeT n = s.tris.size() / 3;
    if (!n)
    {
        return;
    }
    for (int tries = 0; tries < count * 12 && static_cast<int>(out.size()) < count; tries++)
    {
        const za::SizeT i = za::min(n - 1, static_cast<za::SizeT>(vrand::xorshift01(rng) * static_cast<float>(n))) * 3;
        const glm::vec3 c = (s.tris[i] + s.tris[i + 1] + s.tris[i + 2]) / 3.f;
        const glm::vec3 nrm = outward(s.tris[i], s.tris[i + 1], s.tris[i + 2]);
        const glm::vec3 to  = from - c;
        const float     d   = glm::length(to);
        if (d < 1e-3f || glm::dot(nrm, to / d) < 0.25f)
        {
            continue;
        }
        out.pushBack({c, nrm});
    }
}

// ----------------------------------------------------------------------------
// Where a blow meets the player's own body and hands (jointed models, skinned on the GPU: no triangles here): capsules
// round them as they are posed -- the torso and the legs round the pelvis, each forearm from the elbow to the wrist,
// each hand past the wrist (vr_selfshot.cpp: the same your own shots meet) -- and the first one the blow's line goes into.

using Capsule        = selfshot::Capsule;
using PlayerCapsules = selfshot::Capsules;

PlayerCapsules playerCapsules(entity_t* const own[3])
{
    return selfshot::build(own);
}

// Another player's copy's (syncfix5): selfshot::buildCopy, shared with his gore (vr_playergore.cpp).
PlayerCapsules copyCapsules(entity_t* const copy[3])
{
    return selfshot::buildCopy(copy);
}

// Each other player's copy's wounds (syncfix5): kept on him and on his dead body, forgotten when he lives again (his
// copy drawn living after his dead body) or leaves; there is no health of his here to heal them by.
struct CopyWounds
{
    entity_t* ents[3]{};
    bool      painted{false};
    bool      doll{false};
};
// (splitsync: by seat, each seat's copies of the others and, seats 2-4, its own body and hands: copyOf)
CopyWounds copyWounds[MAX_SPLITSEATS][MAX_SCOREBOARD + 1]; // seat-shared: every seat's, indexed by seat (the effects: phase 7)
int seatHealth[MAX_SPLITSEATS]{}; // seat-shared: by seat, seats 2-4's player's health last frame (its own wounds gone on respawn)

[[nodiscard]] CopyWounds& copyOf(const int player)
{
    return copyWounds[za::clamp(CL_SeatIndex(), 0, MAX_SPLITSEATS - 1)][za::clamp(player, 0, MAX_SCOREBOARD)];
}

// Seat `s` (1-3) in play, its client in the game (splitsync: the seats whose own entities take the wounds too).
[[nodiscard]] bool seatDrawn(const int s)
{
    const clientseat_t* n = s > 0 && seat::plays(s) ? CL_SeatNetIfMade(s) : nullptr;
    return n && n->cstatic.state == ca_connected && n->cstatic.signon == SIGNONS;
}

// sysseat: player `num` is a seat 2-4's own, that seat drawn (otherSeats runs his own blood there).
[[nodiscard]] bool ownSeatDrawn(const int num)
{
    for (int s = 1; s < MAX_SPLITSEATS; s++)
    {
        if (seatDrawn(s) && CL_SeatNetIfMade(s)->cstate.viewentity == num)
        {
            return true;
        }
    }
    return false;
}

using geom::closestOnSegment;

// The first capsule the line through `org` going `dir` goes into (`from` to `to` units along it, `step` apart): where,
// its normal there, and its part (selfshot::Part).
bool strikeCapsules(za::Span<const Capsule> caps,
                    const glm::vec3&        org,
                    const glm::vec3&        dir,
                    glm::vec3&              at,
                    glm::vec3&              normal,
                    float                   from = -48.f,
                    float                   to   = 48.f,
                    float                   step = 0.4f,
                    int*                    part = nullptr)
{
    // NOLINTNEXTLINE(bugprone-float-loop-counter,clang-analyzer-security.FloatLoopCounter): sampling by a tuned step: a last-sample drift is harmless
    for (float s = from; s <= to; s += step)
    {
        const glm::vec3 p = org + dir * s;
        for (const Capsule& c : caps)
        {
            const glm::vec3 q = closestOnSegment(p, c.a, c.b);
            const glm::vec3 d = p - q;
            const float     l = glm::length(d);
            if (l < c.r)
            {
                at     = p;
                normal = l > 1e-4f ? d / l : -dir;
                if (part)
                {
                    *part = c.part;
                }
                return true;
            }
        }
    }
    return false;
}

// A self-hit's wound (Event::precise: your own shot, vr_selfshot): at its point exactly, on the part it struck -- the
// line from just before the point to a little past it, finely, no spread nor jitter nor the body's room-scale shift.
// False when nothing drawn is there now (painted as any other hit then).
bool strikePrecise(za::Span<const Capsule> caps,
                   const glm::vec3&        org,
                   const glm::vec3&        dir,
                   glm::vec3&              at,
                   glm::vec3&              normal,
                   int*                    partOut = nullptr)
{
    int             part   = -1;
    constexpr float before = 2.f;
    if (!strikeCapsules(caps, org, dir, at, normal, -before, 4.f, 0.05f, &part))
    {
        return false;
    }
    if (glm::distance(at, org - dir * before) < 1e-3f)
    {
        at = org; // (already inside where the line starts: it started inside, a muzzle pressed into you)
    }
    if (qvr::svstatus::local().active)
        qvr::localpose::host().wounds.notePrecise(glm::distance(at, org), part);
    if (partOut)
    {
        *partOut = part;
    }
    return true;
}

// The first point a wound on you struck (wound(): your body's target), for your own gore (vr_playergore.cpp: its
// stream, drips and splash from where it is painted); handed over once its event is painted (apply).
struct OwnStruck
{
    bool      have{false};
    glm::vec3 at{0.f}, normal{0.f}, way{0.f};
    int       part{-1};
};
OwnStruck ownStruck;

// ----------------------------------------------------------------------------
// A wound on one model.

struct Target
{
    entity_t* ent{nullptr};
    int       num{-1}; // its entity number (cl_entities), -1: the player's own body or hand
    bool      view{false};
    bool copy{false}; // another player's copy's body or hand (syncfix5): placed by capsules as yours, in a pooled mask
    const PlayerCapsules* capsules{nullptr}; // the player's (or the copy's): where blows meet it
    glm::vec3 shift{0.f}; // the player's: where the body is drawn off the player's box (room-scale), added to the blow
    entity_t* pose{nullptr}; // same animated world model in the primary seat, for projection only
};

// A body or a thing standing in water or slime (`surface` on its waterline) that blood was painted on lately (Mask::bled,
// within 15 s): that blood in the water, a cloud there once a second (vr_water_blood), less the longer since.
void bloodInWater(Mask& m, const glm::vec3& surface)
{
    if (cl.time - m.bloodCloud < 1.0 && cl.time >= m.bloodCloud)
    {
        return;
    }
    const float since = static_cast<float>(cl.time - m.bled);
    if (since < 0.f || since >= 15.f)
    {
        return;
    }
    m.bloodCloud = cl.time;
    water::addBloodAt(surface, 0.3f * (1.f - since / 15.f));
}

void onLiquid(Mask& m, const Event& ev)
{
    m.waterline = ev.org.z;
    m.liquid    = ev.extra == 1 ? 1 : 0;
}

// How far from its centre a splat can paint (vr_glsl_alias.h QVR_WOUND_PAINT_FS): a burn's and a blast's radius; a
// wound's drops (2.22 radii, drawn out along it), its depth and its run. The other shapes' (liquids, rain): no end.
[[nodiscard]] float splatReach(const Splat& s)
{
    const int shape = static_cast<int>(s.v[1].w + 0.5f);
    if (shape == 1 || shape == 2)
    {
        return s.v[0].w;
    }
    return shape == 0 ? s.v[0].w * 2.3f * za::max(s.v[4].z, 1.f) + s.v[4].x + s.v[4].w * 2.f : 1e30f;
}

// Whether any of `splats` can paint on `e`, a player's hand (its arm's and hand's capsules in `caps`, those of the hand
// drawn nearest; handMargin: how far its mesh may stand out of them). True for the body, or with none of them known.
// A paint is a draw of the whole model into its whole mask, which the Quest loads and stores whole: a burning player's
// flames, three a half second, were each painted into both hands' masks too, mostly far from them.
constexpr float    handMargin = 6.f;
[[nodiscard]] bool splatsReach(const entity_t* e, const PlayerCapsules* caps, const SplatList& splats)
{
    if (!caps || !modelmeta::has(e->model, modelmeta::Trait::Hand) || allAtOnce())
    {
        return true;
    }
    int   hand = -1;
    float best = 1e30f;
    for (const Capsule& c : *caps)
    {
        const glm::vec3 at = geom::vec(e->origin);
        const float     d  = glm::distance(at, closestOnSegment(at, c.a, c.b));
        if ((c.part == selfshot::PartOffHand || c.part == selfshot::PartMainHand) && d < best)
        {
            best = d;
            hand = c.part;
        }
    }
    for (const Capsule& c : *caps)
    {
        for (za::SizeT i = 0; (c.part == hand || c.part == hand - 1) && i < splats.size(); i++)
        {
            const glm::vec3 at{splats[i].v[0]};
            if (glm::distance(at, closestOnSegment(at, c.a, c.b)) < c.r + handMargin + splatReach(splats[i]))
            {
                return true;
            }
        }
    }
    return hand < 0;
}

// The body and its hands are distinct models but one skin surface. Paint the very same world-space splats on
// the neighbour models, so a wound at their shared wrist has the same noise and edges on each side of the seam.
} // namespace
namespace detail
{
void bridgeOwnWound(entity_t* source, const SplatList& splats, const selfshot::Capsules* caps)
{
    entity_t* own[3]{};
    view::woundTargets(own);
    for (entity_t* e : own)
    {
        if (!e || e == source || !splatsReach(e, caps, splats))
        {
            continue;
        }
        const int layer = acquire(e, true, true);
        if (layer >= 0)
        {
            paint(layer, e, splats);
        }
    }
}
} // namespace detail
namespace
{

// A blast's crater: bigger where a rocket or a grenade went off on the body itself (extra 1: QC VR_Wound_Hit).
[[nodiscard]] float craterScale(const Event& ev)
{
    return ev.extra == 1 ? za::clamp(vr_gore_direct_dents.value, 0.25f, 4.f) : 1.f;
}

// A clean training dummy's wound (vr_dummy_gore off): nothing painted; dented where it struck with vr_dummy_dents.
void dentOnly(const Target& t, const Event& ev)
{
    Surface surf;
    if (!vr_dummy_dents.value || t.view || !surfaceOf(*t.ent, t.num, surf))
    {
        return;
    }
    const glm::vec3 dir = glm::length(ev.dir) > 0.1f ? glm::normalize(ev.dir) : glm::vec3{0.f, 0.f, -1.f};
    if (ev.kind == KindBlast)
    {
        dents::struck(t.ent, surf.tris, ev.org, glm::vec3{0.f}, dir, dents::kindBlast, static_cast<float>(ev.amount), craterScale(ev));
        return;
    }
    if (ev.kind != KindShot && ev.kind != KindNail && ev.kind != KindMelee)
    {
        return;
    }
    glm::vec3 at, n;
    if (strike(surf, ev.org, dir, at, n))
    {
        const bool blunt = ev.kind == KindMelee && ev.extra == 1;
        dents::struck(t.ent,
                      surf.tris,
                      at,
                      n,
                      dir,
                      blunt ? dents::kindBlunt : ev.kind,
                      static_cast<float>(ev.amount) / static_cast<float>(ev.kind == KindShot ? za::max(1, ev.extra) : 1));
    }
}

void wound(const Target& t, const Event& ev)
{
    if (ev.clean)
    {
        dentOnly(t, ev);
        return;
    }
    const int layer = acquire(t.ent, t.view, true);
    if (layer < 0)
    {
        return;
    }
    Mask&              m         = masks[static_cast<za::SizeT>(layer)];
    const float        hotBefore = m.hotLeft;
    SplatList& splats    = woundsScratch.splats;
    splats.clear();
    const glm::vec3 dir = glm::length(ev.dir) > 0.1f ? glm::normalize(ev.dir) : glm::vec3{0.f, 0.f, -1.f};

    Surface    surf;
    const bool jointed = t.view || t.copy; // (a player's body and hands, yours or another's copy: no triangles here)
    // Project the same strike onto the same animation frame for all local views.
    // Keep ownership, dents, lifetime and the paint destination local to each copy.
    entity_t* const pose = t.pose ? t.pose : t.ent;
    const bool      mesh = !jointed && surfaceOf(*pose, t.num, surf);

    // A blow at a point: where it meets the model (its triangles), else (the player's jointed body and hands) as it
    // goes, over what faces it within its radius of its line.
    // The player's own are seen close: smaller wounds; the hands' smaller still (a hand is a few units across).
    const float own  = !jointed ? 1.f : modelmeta::has(t.ent->model, modelmeta::Trait::Hand) ? 0.65f : 0.75f;
    const auto  blow = [&](const glm::vec3& org, const glm::vec3& way, int kind, const glm::vec4& what, float scale)
    {
        const bool blunt = kind == KindMelee && ev.kind == KindMelee && ev.extra == 1; // (QC vr_wounds.qc VR_Wound_Hit)
        WoundSize  ws    = woundSize(kind, ev.amount, blunt);
        ws.run *= own;
        const float r = ws.r * scale * own;
        glm::vec3   at, n;
        if (mesh)
        {
            if (!strike(surf, org, way, at, n))
            {
                return;
            }
            splats.pushBack(woundSplat(at, r, n, way, ws.stretch, r * 0.9f + 1.f, -0.25f, ws.run, what));
            if (ev.kind == KindShot || ev.kind == KindNail || ev.kind == KindMelee) // the flesh dented (vr_dents.cpp)
            {
                dents::struck(t.ent,
                              surf.tris,
                              at,
                              n,
                              way,
                              blunt ? dents::kindBlunt : kind,
                              static_cast<float>(ev.amount) /
                                  static_cast<float>(ev.kind == KindShot ? za::max(1, ev.extra) : 1));
            }
        }
        else if (jointed && t.capsules)
        {
            // Your own shot: where it struck (strikePrecise). Else not struck where the jitter put it: a little nearer
            // the line's middle, a few times.
            int  part   = -1;
            bool struck = ev.precise && strikePrecise(*t.capsules, org, way, at, n, &part);
            for (int i = 0; i < 6 && !struck; i++)
            {
                struck = strikeCapsules(*t.capsules,
                                        org + t.shift +
                                            (i ? glm::vec3{vrand::xorshiftRange(rng, -6.f, 6.f),
                                                           vrand::xorshiftRange(rng, -6.f, 6.f),
                                                           vrand::xorshiftRange(rng, -8.f, 8.f)}
                                               : glm::vec3{0.f}),
                                        way,
                                        at,
                                        n,
                                        -48.f,
                                        48.f,
                                        0.4f,
                                        &part);
            }
            if (!struck)
            {
                return;
            }
            if (!ownStruck.have && (t.view || t.copy))
            {
                ownStruck = OwnStruck{true, at, n, way, part};
            }
            // (the capsules are round, the body flatter: reach in to its surface under the point, facing it)
            splats.pushBack(woundSplat(at, r, n, way, ws.stretch, r * 0.9f + 6.f, 0.f, ws.run, what));
        }
        if (vr_wounds_debug.value)
        {
            // NOLINTNEXTLINE(clang-analyzer-core.CallAndMessage): analyzer: an out-parameter the code fills (it does not follow it)
            Con_Printf("wounds: kind %d on %s (layer %d): %s at %.1f %.1f %.1f r %.1f\n",
                       kind,
                       t.ent->model->name,
                       layer,
                       "struck",
                       at.x,
                       at.y,
                       at.z,
                       r);
        }
    };
    // The player's: spread over the body (the server's point is the box's middle, not where it struck).
    const auto spread = [&](const glm::vec3& org, const glm::vec3& way)
    {
        if (!jointed || ev.precise) // (your own shot's point is where it struck)
        {
            return org;
        }
        glm::vec3 side     = glm::cross(way, glm::vec3{0.f, 0.f, 1.f});
        side               = glm::length(side) > 0.1f ? glm::normalize(side) : glm::vec3{1.f, 0.f, 0.f};
        const glm::vec3 up = glm::normalize(glm::cross(side, way));
        return org + side * vrand::xorshiftRange(rng, -7.f, 7.f) +
               up * vrand::xorshiftRange(rng, -6.f, 20.f); // the box's middle is the pelvis: more on the chest
    };

    switch (ev.kind)
    {
        case KindShot:
        {
            const int pellets = za::max(1, ev.extra);
            for (int i = 0; i < pellets; i++)
            {
                blow(spread(ev.org, dir), dir, KindShot, paintBlood, 1.f);
            }
            break;
        }
        case KindNail:
        case KindMelee:
            blow(spread(ev.org, dir), dir, ev.kind, paintBlood, 1.f);
            break;
        case KindZap:
        case KindBurn:
        {
            const bool      zap = ev.kind == KindZap;
            const float     r   = ((zap ? 3.f : 4.f) + za::min(static_cast<float>(ev.amount), 60.f) * 0.08f) * own;
            const glm::vec3 org = spread(ev.org, dir);
            glm::vec3       at, n;
            const bool struck = mesh ? strike(surf, org, dir, at, n)
                                     : (t.capsules && ((ev.precise && strikePrecise(*t.capsules, org, dir, at, n)) ||
                                                       strikeCapsules(*t.capsules, org + t.shift, dir, at, n)));
            if (vr_wounds_debug.value)
            {
                Con_Printf("wounds: burn kind %d on %s: %s\n", ev.kind, t.ent->model->name, struck ? "struck" : "missed");
            }
            if (!struck)
            {
                break;
            }
            splats.pushBack(
                burnSplat(at, r, r * 0.25f, n, false, 0.1f, glm::vec4{0.f, zap ? 0.8f : 0.9f, 0.f, zap ? 0.6f : 0.9f}));
            if (!zap && ev.extra != 1) // a small wound under it (extra 1: a fire's flame, a burn alone: QC vr_burning.qc)
            {
                blow(org, dir, KindNail, paintBlood, 0.6f);
            }
            m.hotLeft = coolTime;
            break;
        }
        case KindBlast:
        {
            const glm::vec3 centre = ev.org + t.shift;
            // Scorched on the side facing it: fully a little past the nearest of it, fading a hand's width on.
            float nearest = 1e30f;
            if (mesh)
            {
                for (const glm::vec3& p : surf.tris)
                {
                    nearest = za::min(nearest, glm::distance(centre, p));
                }
            }
            else
            {
                nearest = za::max(0.f, glm::distance(centre, geom::vec(t.ent->origin)) - 10.f);
            }
            const float a     = za::min(static_cast<float>(ev.amount), 120.f);
            const float char_ = za::clamp(a / 120.f, 0.3f, 0.75f);
            splats.pushBack(burnSplat(centre,
                                      nearest + 14.f + a * 0.12f,
                                      nearest + 3.f + a * 0.05f,
                                      glm::vec3{0.f},
                                      true,
                                      0.05f,
                                      glm::vec4{0.f, char_, 0.f, char_ * 0.8f}));
            m.hotLeft        = coolTime;
            const int bleeds = za::clamp(ev.amount / 14, 1, 7);
            if (mesh)
            {
                za::Vector<SurfacePoint> pts;
                facingPoints(surf, centre, bleeds, pts);
                const float amount = static_cast<float>(ev.amount);
                dents::struck(t.ent, surf.tris, centre, glm::vec3{0.f}, dir, dents::kindBlast, amount, craterScale(ev)); // its crater
                int bleedDents = 0;
                for (const auto& [p, n] : pts)
                {
                    const WoundSize ws = woundSize(KindNail, ev.amount / 3);
                    splats.pushBack(
                        woundSplat(p, ws.r, n, glm::normalize(p - centre), 1.f, ws.r + 1.f, -0.25f, ws.run, paintBlood));
                    if (bleedDents++ < 2) // and a couple of lesser ones round it
                    {
                        dents::struck(t.ent,
                                      surf.tris,
                                      p,
                                      n,
                                      glm::normalize(p - centre),
                                      dents::kindBlastBleed,
                                      static_cast<float>(ev.amount) / 3.f);
                    }
                }
            }
            else
            {
                for (int i = 0; i < bleeds; i++)
                {
                    blow(spread(ev.org, dir), dir, KindNail, paintBlood, 1.f);
                }
            }
            break;
        }
        case KindLava:
            splats.pushBack(liquidSplat(ev.org.z, 14.f, 0.4f, glm::vec4{0.f, 0.9f, 0.f, 0.9f}));
            m.hotLeft = coolTime;
            break;
        case KindSlime:
            splats.pushBack(liquidSplat(ev.org.z, 20.f, 0.5f, glm::vec4{0.f, 0.6f, 0.f, 0.f}));
            break;
        case KindLiquid:
            if (ev.extra == 2) // lava: nothing wet (its burns come with its damage)
            {
                break;
            }
            splats.pushBack(liquidSplat(ev.org.z, 30.f, 0.f, glm::vec4{0.f, 0.f, 1.f, 0.f}));
            bloodInWater(m, ev.org);
            if (vr_wounds_wet.value)
            {
                m.wetLeft = dryTime();
                onLiquid(m, ev);
            }
            break;
        default:
            break;
    }

    if (bloodOnly)
    {
        for (Splat& s : splats)
        {
            s.v[2] = glm::vec4{s.v[2].r * bloodShare, 0.f, 0.f, 0.f};
        }
    }
    splats.erase(za::removeIf(splats.begin(), splats.end(), [](const Splat& s) { return !paintsAnything(s); }),
                 splats.end());
    if (splatsReach(pose, t.capsules, splats))
    {
        paint(layer, pose, splats);
    }
    else
    {
        m.hotLeft = hotBefore; // (no ember on it: nothing to cool)
    }
    if (t.view)
    {
        bridgeOwnWound(t.ent, splats, t.capsules);
    }
}

void logPlayerWound(const Event& ev); // (below: the player's wounds, to re-open after a wash)
void park(int layer);                 // (below: blood on you and your gear)
void splashFrom(const Event& ev);
void hurtSpread(const Event& ev);

} // namespace

namespace detail
{

// splitsync (his items 9, 10): seats 2-4 draw their own client's entities (their copies of the other players, their own
// body and hands, the monsters as each has them), so each event is painted on those too, in masks of their own, with
// the draws seat 1's take (`rng` as it is now: the same wound). The paint alone: the gore, the blood thrown onto you,
// healing and re-opening stay seat 1's (shared memories, or its own body's); a seat 2-4's own body takes its wounds as
// a copy does (a pooled mask: the fine masks are seat 1's body's), forgotten when its player lives again (copyLives).
// splitfix3 (his item 1, 2026-11-30: "they do not match positions and shapes"): another seat's player is drawn in this
// seat as a copy, which had a mask of its own, painted on the copy as posed here (its capsules, its pose, the pool's
// chunky mask, no side of its own: a leg's wound on both legs) while his own seat painted his own body (its fine mask,
// one a side). Every seat now draws a local player with his own seat's masks: the copy's body and hands read the masks
// of that seat's own body and hands (aliasMask), the same texels in every tile. The copy is still painted (its gore,
// and drawn by its own mask while his own seat draws no body).
struct SharedMask
{
    const entity_t* own{nullptr}; // his seat's own body or hand
    int             num{0};       // his entity
    int             seat{-1};     // his seat
};
ankerl::unordered_dense::map<const entity_t*, SharedMask> sharedMasks; // seat-shared: keyed by each seat's own copy entities

// Seat `s`'s copies `copy` of player `num`: their masks those of his own seat's body and hands, when he is a local player.
void shareCopy(const int s, const int num, entity_t* const copy[3])
{
    const int owner = seat::seatOfPlayer(num);
    if (owner < 0 || owner == s)
    {
        return;
    }
    entity_t* own[3]{};
    {
        const seat::Scope in(seat::at(owner));
        view::woundTargets(own);
    }
    for (int i = 0; i < 3; i++)
    {
        if (copy[i] && own[i] && sameLayout(copy[i]->model, own[i]->model))
        {
            sharedMasks[copy[i]] = SharedMask{own[i], num, owner};
        }
    }
}

// The mask `key` (a copy of a local player) is drawn with: his own seat's (shareCopy), -1 none.
[[nodiscard]] int sharedMask(const entity_t* key)
{
    if (sharedMasks.empty())
    {
        return -1;
    }
    const auto it = sharedMasks.find(key);
    if (it == sharedMasks.end() || seat::seatOfPlayer(it->second.num) != it->second.seat)
    {
        return -1;
    }
    const auto own = maskOf.find(it->second.own);
    return own != maskOf.end() && sameLayout(masks[static_cast<za::SizeT>(own->second)].model, key->model)
               ? own->second
               : -1;
}

// The current seat's own player (`own`: its body and hands, as drawn) in a liquid: a hand under its surface wets what
// it holds too.
void wetHands(const Event& ev, entity_t* const (&own)[3])
{
    if (ev.kind != KindLiquid || ev.extra == 2 || !vr_wounds_wet.value)
    {
        return;
    }
    for (const Hand hand : bothHands)
    {
        if (own[1 + hand] && own[1 + hand]->origin[2] < ev.org.z)
        {
            seatBlood().handWetLeft[hand] = dryTime();
        }
    }
}

void otherSeats(const Event& ev)
{
    if (bloodOnly || ev.kind == KindWeaponGone)
    {
        return;
    }
    const za::U32   seed = rng;
    const OwnStruck keep = ownStruck;
    for (int s = 1; s < MAX_SPLITSEATS; s++)
    {
        if (!seatDrawn(s))
        {
            continue;
        }
        const seat::Scope in(seat::at(s));
        if (ev.kind == KindClear)
        {
            const auto it = ev.num > 0 && ev.num < cl_max_edicts ? maskOf.find(&cl_entities[ev.num]) : maskOf.end();
            if (it != maskOf.end() && !masks[static_cast<za::SizeT>(it->second)].view &&
                !masks[static_cast<za::SizeT>(it->second)].weapon)
            {
                freeMask(it->second);
            }
            continue;
        }
        if (ev.num <= 0 || ev.num >= cl.num_entities)
        {
            continue;
        }
        entity_t*  ents[3]{};
        bool       doll = false;
        const bool own  = ev.num == cl.viewentity;
        if (own)
        {
            view::woundTargets(ents);
            wetHands(ev, ents);
        }
        const bool     player = own ? (ents[0] || ents[1] || ents[2])
                                    : mpavatar::woundTargets(ev.num, ents, doll) && (ents[0] || ents[1] || ents[2]);
        Target         targets[3];
        int            count = 0;
        PlayerCapsules caps;
        if (player)
        {
            caps               = own ? playerCapsules(ents) : copyCapsules(ents);
            const entity_t& pl = cl_entities[ev.num];
            CopyWounds&     cw = copyOf(ev.num);
            for (int i = 0; i < 3; i++)
            {
                if (entity_t* e = ents[i])
                {
                    Target& t  = targets[count++];
                    t.ent      = e;
                    t.num      = ev.num;
                    t.copy     = true;
                    t.capsules = &caps;
                    if (ents[0])
                    {
                        t.shift = glm::vec3{ents[0]->origin[0] - pl.origin[0], ents[0]->origin[1] - pl.origin[1], 0.f};
                    }
                    cw.ents[i] = e;
                }
            }
            cw.painted = true;
            if (!own)
            {
                shareCopy(s, ev.num, ents);
            }
        }
        else
        {
            entity_t& e = cl_entities[ev.num];
            if (e.model && e.model->type == mod_alias && e.msgtime >= cl.mtime[1] - 0.2)
            {
                // Local clients can interpolate different poses of a moving monster.
                // Use the first view's pose only if it sees the same model this tick.
                const clientseat_t* first = CL_SeatNetIfMade(0);
                entity_t* primary = first && ev.num > first->cstate.maxclients && ev.num < first->cstate.num_entities
                                        ? &first->entities[ev.num]
                                        : nullptr;
                if (primary && primary->msgtime != first->cstate.mtime[0])
                    primary = nullptr;
                targets[count++] = Target{&e,
                                          ev.num,
                                          false,
                                          false,
                                          nullptr,
                                          glm::vec3{0.f},
                                          primary && primary->model == e.model ? primary : nullptr};
            }
        }
        ownStruck.have = false;
        for (int i = 0; i < count; i++)
        {
            rng = seed;
            wound(targets[i], ev);
        }
        // sysseat (part A top 9, Damage 9): the blood on this seat's own player, as seat 1's has it: his own wound's
        // drips and splash from his own body (his stream stays on his copy in seat 1: the streams' memories are
        // shared), or a hit's blood near him thrown onto his body and gear (his pooled masks).
        if (own && ownStruck.have)
        {
            playergore::onWound(ownStruck.at,
                                ownStruck.normal,
                                ownStruck.way,
                                ownStruck.part,
                                ev.kind,
                                ev.amount,
                                0,
                                (1u << static_cast<int>(playergore::Effect::Drips)) |
                                    (1u << static_cast<int>(playergore::Effect::Splash)));
        }
        else if (!own)
        {
            otherSeatNow = true;
            spatterFrom(ev, -1);
            otherSeatNow = false;
        }
    }
    rng       = seed;
    ownStruck = keep;
}

void apply(const Event& ev)
{
    if (ev.seed != 0u)
    {
        rng = ev.seed; // (splitfix3: the message's own draws: the same wound on every seat and client, re-opened too)
    }
    otherSeats(ev); // (splitsync: seats 2-4's own entities; seat 1's below, its draws the same)
    if (ev.kind == KindClear)
    {
        // Removed on the server: its mask freed (a new entity in the slot, with the same model, starts clean).
        if (ev.num > 0 && ev.num < cl_max_edicts)
        {
            dents::forget(&cl_entities[ev.num]); // its flesh dents too (vr_dents.cpp)
            drips::forget(&cl_entities[ev.num]); // and its wetness (the wet coat's shine: wetCoat)
            if (const auto it = maskOf.find(&cl_entities[ev.num]);
                it != maskOf.end() && !masks[static_cast<za::SizeT>(it->second)].view)
            {
                const bool weapon = masks[static_cast<za::SizeT>(it->second)].weapon != 0;
                if (vr_wounds_debug.value)
                {
                    Con_Printf("wounds: entity %d removed, its mask %s\n", ev.num, weapon ? "kept for its weapon" : "freed");
                }
                if (weapon) // a bloody weapon taken into a hand: its blood goes with it (gearFrame)
                {
                    park(it->second);
                }
                else
                {
                    freeMask(it->second);
                }
            }
        }
        return;
    }
    if (ev.kind == KindWeaponGone) // the weapon is gone (nothing has it on the server): its blood with it
    {
        if (const auto it = maskOfWeapon.find(ev.num); it != maskOfWeapon.end())
        {
            if (vr_wounds_debug.value)
            {
                Con_Printf("wounds: weapon #%d gone, its mask freed\n", ev.num);
            }
            freeMask(it->second);
        }
        return;
    }
    if (vr_wounds_debug.value)
    {
        Con_Printf("wounds: event kind %d on entity %d%s, amount %d, extra %d, at %.1f %.1f %.1f going %.2f %.2f %.2f\n",
                   ev.kind,
                   ev.num,
                   ev.num == cl.viewentity ? " (you)" : "",
                   ev.amount,
                   ev.extra,
                   ev.org.x,
                   ev.org.y,
                   ev.org.z,
                   ev.dir.x,
                   ev.dir.y,
                   ev.dir.z);
    }
    PlayerCapsules caps;
    Target         targets[3];
    int            count = 0;
    entity_t*      copy[3]{};
    bool           copyDoll = false;
    const bool     onCopy   = ev.num != cl.viewentity && mpavatar::woundTargets(ev.num, copy, copyDoll) &&
                              (copy[0] || copy[1] || copy[2]);
    if (ev.num == cl.viewentity)
    {
        logPlayerWound(ev);
        // The player: its own body and jointed hands, as drawn.
        entity_t* own[3]{};
        view::woundTargets(own);
        caps = playerCapsules(own);
        wetHands(ev, own);
        if (vr_wounds_debug.value >= 2)
        {
            for (const Capsule& c : caps)
            {
                Con_Printf("wounds: capsule %.1f %.1f %.1f - %.1f %.1f %.1f r %.1f\n",
                           c.a.x,
                           c.a.y,
                           c.a.z,
                           c.b.x,
                           c.b.y,
                           c.b.z,
                           c.r);
            }
        }
        const entity_t& pl = cl_entities[cl.viewentity];
        for (entity_t* e : own)
        {
            if (e)
            {
                Target& t  = targets[count++];
                t.ent      = e;
                t.view     = true;
                t.capsules = &caps;
                if (own[0])
                {
                    t.shift = glm::vec3{own[0]->origin[0] - pl.origin[0], own[0]->origin[1] - pl.origin[1], 0.f};
                }
            }
        }
    }
    else if (onCopy)
    {
        // Another player (syncfix5): his copy's body and jointed hands, as drawn (his own entity is not drawn), placed as
        // yours are (capsules round them), in the pool's masks (his copy's, not yours: no healing, no gore of yours).
        caps               = copyCapsules(copy);
        const entity_t& pl = cl_entities[ev.num];
        CopyWounds&     cw = copyOf(ev.num);
        for (int i = 0; i < 3; i++)
        {
            if (entity_t* e = copy[i])
            {
                Target& t  = targets[count++];
                t.ent      = e;
                t.num      = ev.num;
                t.copy     = true;
                t.capsules = &caps;
                if (copy[0])
                {
                    t.shift = glm::vec3{copy[0]->origin[0] - pl.origin[0], copy[0]->origin[1] - pl.origin[1], 0.f};
                }
                cw.ents[i] = e;
            }
        }
        cw.painted = true;
        shareCopy(0, ev.num, copy);
    }
    else if (ev.num > 0 && ev.num < cl.num_entities)
    {
        entity_t& e = cl_entities[ev.num];
        if (e.model && e.model->type == mod_alias && e.msgtime >= cl.mtime[1] - 0.2)
        {
            targets[count++] = Target{&e, ev.num, false, false, nullptr, glm::vec3{0.f}};
        }
    }
    // The same draws for each (the player's body and hands: the same point, the same wound).
    const za::U32 seed = rng;
    ownStruck.have     = false;
    for (int i = 0; i < count; i++)
    {
        rng = seed;
        wound(targets[i], ev);
    }
    if ((ev.num == cl.viewentity || onCopy) && ownStruck.have && !bloodOnly)
    {
        // Your own gore from where it was painted (vr_player_gore; a re-opened wound's paint is not a new hit); another
        // player's on his copy the same (mpopen: his stream, its pour heard, his splash and drips).
        playergore::onWound(ownStruck.at,
                            ownStruck.normal,
                            ownStruck.way,
                            ownStruck.part,
                            ev.kind,
                            ev.amount,
                            ev.num == cl.viewentity ? 0 : ev.num,
                            onCopy && ownSeatDrawn(ev.num)
                                ? 1u << static_cast<int>(playergore::Effect::Streams)
                                : playergore::allEffects); // (sysseat: his drips, his own seat's)
    }
    static_cast<void>(vrand::xorshift01(rng));
    if (bloodOnly && !reopenSpread)
    {
        return; // (a re-opened wound painted again, more of its blood: what runs from it ran already)
    }
    if (ev.num == cl.viewentity)
    {
        hurtSpread(ev); // blood running over your arms too
    }
    else
    {
        spatterFrom(ev, -1); // its blood thrown onto you, if you are near
    }
    splashFrom(ev); // and onto what lies near (vr_gore_gear_nearby)
}

} // namespace detail

namespace
{

// A monster's head flying off (its model now its head's, progs/h_*.mdl): the neck and the face bloodied.
void bloodyHead(entity_t& e, int num)
{
    const int layer = acquire(&e, false, true);
    Surface   surf;
    if (layer < 0 || !surfaceOf(e, num, surf))
    {
        return;
    }
    SplatList& splats = woundsScratch.splats;
    splats.clear();
    const float lowZ = surf.lo.z + (surf.hi.z - surf.lo.z) * 0.3f;
    for (int tries = 0; tries < 60 && splats.size() < 6; tries++)
    {
        const za::SizeT n = surf.tris.size() / 3;
        const za::SizeT i = za::min(n - 1, static_cast<za::SizeT>(vrand::xorshift01(rng) * static_cast<float>(n))) * 3;
        const glm::vec3 c = (surf.tris[i] + surf.tris[i + 1] + surf.tris[i + 2]) / 3.f;
        if (splats.size() < 3 && c.z > lowZ)
        {
            continue; // the neck first
        }
        const glm::vec3 nrm = outward(surf.tris[i], surf.tris[i + 1], surf.tris[i + 2]);
        const WoundSize ws  = woundSize(KindNail, 20);
        splats.pushBack(woundSplat(c, ws.r * 1.2f, nrm, -nrm, 1.f, ws.r + 1.f, -0.25f, ws.run, paintBlood));
    }
    paint(layer, &e, splats);
}

// ----------------------------------------------------------------------------
// Gore: bloody hands, washing, wounds re-opening (vr_gore_hands, vr_gore_wash*, vr_gore_reopen*; archive/ROUND21.md,
// "Gore: bloody hands, washing, dying bodies, blood mist").
//
// A hand that takes a gib or a head (what it carries: STAT_QVR_CARRYMAIN/OFF, a gib's or a head's model) is smeared
// with its blood: patches over the hand (blood in its mask, as its wounds), more the longer it holds it. Water washes
// the blood (wounds' and gibs') off the body and the hands where they are under it, in vr_gore_wash_time. The rain does
// too, on whatever it falls on, all over it and slower (vr_gore_wash_rain times as long at rain 1), in streaks running
// down; after it the delay below counts from when you are dry (vr_drips). Hurt (wounds
// taken and not healed), the wounds re-open vr_gore_reopen_delay seconds after the last wash, one after another over
// vr_gore_reopen_time: the player's wounds are kept (where they were struck, from the player's origin) until healing
// takes them off, and painted again, their blood only, each bleeding back in over vr_gore_reopen_fade (more of it each
// time), and their blood runs onto both hands (a few patches, in two goes). A gib's
// blood washed off does not come back.

constexpr za::SizeT maxLogged       = 48;
constexpr float     gibBlotEvery    = 1.f; // seconds a held gib smears its hand again
constexpr int       gibBlotsMore    = 4;   // and how many more times at most, a hold
constexpr float     reopenHandBlood = 1.f; // the hands' blood (as vr_gore_hands) when the wounds re-open
constexpr float reopenFadeStep = 0.5f; // seconds between a re-opening wound's paintings, at most (vr_gore_reopen_fade)
constexpr int   reopenFadeLevels = 16; // and how many of them, at most

int       heldGib[2]{0, 0};         // the gib each hand held at the last look (0: none)
double    heldGibNext[2]{0.0, 0.0}; // when it smears the hand again
int       heldGibBlots[2]{0, 0};    // the times it did, this hold
za::SizeT reopened = 0;             // how many of them have

[[nodiscard]] bool isBlood(int kind)
{
    return kind == KindShot || kind == KindNail || kind == KindMelee || kind == KindBlast || kind == KindBurn;
}

// Entity `num` (client side) is a gib or a head: by its model (progs/gib*, progs/h_*, and the mission packs' and the
// zombies' gibs).
} // namespace
namespace detail
{
[[nodiscard]] bool isGib(int num)
{
    if (num <= 0 || num >= cl.num_entities || !cl_entities[num].model)
    {
        return false;
    }
    return modelmeta::has(cl_entities[num].model, modelmeta::Trait::Head) ||
           modelmeta::has(cl_entities[num].model, modelmeta::Trait::ContainsGib) ||
           modelmeta::has(cl_entities[num].model, modelmeta::Trait::Limb);
}
} // namespace detail
namespace
{

[[nodiscard]] bool inWater(const glm::vec3& p)
{
    if (!cl.worldmodel)
    {
        return false;
    }
    return worldtrace::compiledLiquid(cl.worldmodel, p) == CONTENTS_WATER; // (a current too)
}

// The water's surface over `p`, looked for `reach` units under and over it: false if none of that is under water. Under
// water all the way up: a surface well over it.
bool waterSurface(const glm::vec3& p, float reach, float& surface)
{
    constexpr float step = 3.f;
    float           top  = 0.f;
    bool            any  = false;
    // NOLINTNEXTLINE(bugprone-float-loop-counter,clang-analyzer-security.FloatLoopCounter): sampling by a tuned step: a last-sample drift is harmless
    for (float z = -reach; z <= reach; z += step)
    {
        if (inWater(p + glm::vec3{0.f, 0.f, z}))
        {
            any = true;
            top = z;
        }
    }
    if (!any)
    {
        return false;
    }
    float lo = top, hi = top + step;
    if (inWater(p + glm::vec3{0.f, 0.f, hi}))
    {
        surface = p.z + hi + 64.f;
        return true;
    }
    for (int i = 0; i < 4; i++)
    {
        const float mid                                   = (lo + hi) * 0.5f;
        (inWater(p + glm::vec3{0.f, 0.f, mid}) ? lo : hi) = mid;
    }
    surface = p.z + (lo + hi) * 0.5f;
    return true;
}

// The wash's stencil (washUnder), as big as the largest mask (made again when the fine masks' size changes).
bool ensureWashStencil()
{
    const int size = za::max(layerSize, fineSize);
    if (washStencil && washStencilSize == size)
    {
        return true;
    }
    if (washStencil)
    {
        GL_DeleteNativeTexture(washStencil);
    }
    glGenTextures(1, &washStencil);
    GL_BindNative(GL_TEXTURE0, GL_TEXTURE_2D, washStencil);
    GL_TexStorage2DFunc(GL_TEXTURE_2D, 1, GL_DEPTH24_STENCIL8, size, size);
    GL_ObjectLabelFunc(GL_TEXTURE, washStencil, -1, "gore wash stencil"); // (vr_vram_report)
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    GL_BindNative(GL_TEXTURE0, GL_TEXTURE_2D, 0);
    washStencilSize = size;
    return true;
}

void washOff(int layer, entity_t* e, const Splat& s);

// `amount` of the blood taken off mask `layer` (entity `e`, as drawn) under `surface`. Each texel once: the model is
// drawn as its triangles, then their edges as lines (R_PaintAliasWounds), which covers the texels on the edges two or
// three times; painting (the most of the two) doesn't mind, but a subtraction took two or three times as much off
// there, and the triangles' edges showed as lines through a partly washed hand. The stencil passes a texel's first.
} // namespace
namespace detail
{
void washUnder(int layer, entity_t* e, float surface, float amount)
{
    washOff(layer, e, liquidSplat(surface, 1.f, 0.f, glm::vec4{amount, 0.f, 0.f, 0.f}));
}
} // namespace detail
namespace
{

void washOff(int layer, entity_t* e, const Splat& s)
{
    if (!paintsAnything(s))
    {
        return;
    }
    begin();
    const bool once = ensureWashStencil(); // (no stencil: as many times as drawn)
    if (once)
    {
        GL_FramebufferTexture2DFunc(GL_DRAW_FRAMEBUFFER, GL_DEPTH_STENCIL_ATTACHMENT, GL_TEXTURE_2D, washStencil, 0);
        glEnable(GL_STENCIL_TEST);
        glStencilMask(0xFF);
        glStencilFunc(GL_EQUAL, 0, 0xFF);
        glStencilOp(GL_KEEP, GL_KEEP, GL_INCR);
        glClearStencil(0);
    }
    int        in[2], side[2];
    const int  n     = layersOf(layer, in, side);
    const bool other = hasOther(layer);
    for (int k = 0; k < n * (other ? 2 : 1); k++) // (your masks': the blood on them that isn't yours too)
    {
        target(in[k % n], masks[static_cast<za::SizeT>(layer)]);
        if (k >= n)
        {
            attachBlood(GL_DRAW_FRAMEBUFFER, in[k - n]);
        }
        if (once)
        {
            glClear(GL_STENCIL_BUFFER_BIT);
        }
        // (the state's blending set first: R_PaintAliasWounds sets the same, leaving the function as it is)
        GL_SetState(GLS_BLEND_OPAQUE | GLS_NO_ZTEST | GLS_NO_ZWRITE | GLS_CULL_NONE | GLS_ATTRIBS(0));
        glBlendFunc(GL_ONE, GL_ONE);
        GL_BlendEquationFunc(GL_FUNC_REVERSE_SUBTRACT);
        entity_t* as[2];
        const int drawn = drawnAs(e, as); // (the open super shotgun's parts: their texels apart, the stencil holds)
        for (int d = 0; d < drawn; d++)
        {
            targetAs(masks[static_cast<za::SizeT>(layer)], e, as[d]);
            paintModel(as[d], 1, &s.v[0].x, side[k % n]);
        }
        GL_BlendEquationFunc(GL_FUNC_ADD);
        glBlendFunc(GL_ONE, GL_ZERO);
    }
    if (once)
    {
        glDisable(GL_STENCIL_TEST);
        GL_FramebufferTexture2DFunc(GL_DRAW_FRAMEBUFFER, GL_DEPTH_STENCIL_ATTACHMENT, GL_TEXTURE_2D, 0, 0);
    }
}

// `amount` of the blood on mask `layer` (entity `e`, as drawn) washed off by the rain: all over it, up to three times
// as fast in the streaks it runs down in (PaintRain). Nothing once it is clean, until blood is painted on it again.
void washRain(int layer, entity_t* e, float amount)
{
    Mask& m = masks[static_cast<za::SizeT>(layer)];
    if (amount <= 0.f || m.rainLeft <= 0.f)
    {
        return;
    }
    m.rainLeft = m.rainLeft - amount < 0.5f / 255.f ? 0.f : m.rainLeft - amount;
    Splat s;
    s.v[0] = glm::vec4{originOf(*e), 0.f};
    s.v[1] = glm::vec4{0.f, 0.f, 1.f, 5.f};
    s.v[2] = allowed(glm::vec4{amount, 0.f, 0.f, 0.f});
    s.v[3] = glm::vec4{0.f, 0.f, 0.f, 17.f}; // (the streaks stay where they are on it)
    s.v[4] = glm::vec4{0.f};
    washOff(layer, e, s);
}

// What the rain takes off this tick (`n` steps): whole 1/255s (the masks' own), a few at a time; 0 none yet.
[[nodiscard]] float rainStep(int n)
{
    constexpr float least = 4.f / 255.f;
    const float light = za::max(0.05f, vr_gore_wash_time.value) * za::max(1.f, vr_gore_wash_rain.value); // s, at rain 1
    float&      rainOwed = seatBlood().rainOwed;
    rainOwed += static_cast<float>(n) * tick * za::sqrt(za::clamp(weather::now().rain, 0.f, 3.f)) / light;
    if (rainOwed < least)
    {
        return 0.f;
    }
    const float step = za::min(1.f, za::floor(rainOwed * 255.f) / 255.f);
    rainOwed         = za::max(0.f, rainOwed - step);
    return step;
}

// A gib's blood smeared over `hand` (0 off, 1 main): `blots` ragged patches of blood over all of it (the liquids'
// paint, in patches: where its noise is over a threshold), `amount` (vr_gore_hands) how much of the hand each covers.
} // namespace
namespace detail
{
void smearHand(int hand, int blots, float amount, bool theirs)
{
    if (theirs && blots > 0 && amount > 0.f && cl.stats[STAT_HEALTH] > 0)
    {
        // (its handprints: vr_bloodprints.cpp)
        seat::withLocalSeat(CL_SeatIndex(), [&](const SeatCtx& ctx) {
            bloodprints::bloodyHand(ctx, hand, static_cast<float>(blots) * amount);
        });
    }
    entity_t* own[3]{};
    view::woundTargets(own);
    entity_t* e = own[1 + hand];
    if (!e || amount <= 0.f || blots <= 0)
    {
        return;
    }
    const int layer = acquire(e, true, true);
    if (layer < 0)
    {
        return;
    }
    SplatList& splats = woundsScratch.splats;
    splats.clear();
    const float k = za::clamp(amount, 0.f, 3.f);
    for (int i = 0; i < blots; i++)
    {
        // a patch threshold of the noise (0..1, about 0.5 on average): 0.6 covers about a fifth, 0.5 half
        const float patch = za::clamp(0.68f - 0.06f * k + vrand::xorshiftRange(rng, -0.03f, 0.03f), 0.4f, 0.9f);
        splats.pushBack(
            liquidSplat(e->origin[2] + 64.f, 1.f, patch, glm::vec4{vrand::xorshiftRange(rng, 0.85f, 1.f), 0.f, 0.f, 0.f}));
    }
    splats.erase(za::removeIf(splats.begin(), splats.end(), [](const Splat& s) { return !paintsAnything(s); }),
                 splats.end());
    if (vr_wounds_debug.value)
    {
        Con_Printf("wounds: blood smeared on the %s hand, %d patches\n",
                   hand ? "main" : "off",
                   static_cast<int>(splats.size()));
    }
    foreign = theirs; // (a gib's, a blow's: not yours, healing leaves it; your wounds re-opening: yours)
    paint(layer, e, splats);
    if (own[0])
    {
        avatar::Skeleton sk;
        const int        bodyLayer = acquire(own[0], true, true);
        if (bodyLayer >= 0 && avatar::skeleton(sk))
        {
            // Reuse the hand's patch noise on the wrist, fading a few centimetres up the arm. A whole-body liquid
            // smear would paint every surface below the hand; this spherical bound keeps it local to this wrist.
            for (Splat& s : splats)
            {
                s.v[3]   = glm::vec4{sk.wrist[hand], s.v[3].w};
                s.v[4].x = 0.12f * sk.m2w;
            }
            paint(bodyLayer, own[0], splats);
        }
    }
    foreign = false;
}
} // namespace detail
namespace
{

// Each frame: a gib taken into a hand smears it, and again now and then while it is held.
void gibHands(double now)
{
    for (int hand = 0; hand < 2; hand++)
    {
        const int  ent = cl.stats[hand == 1 ? protocol::STAT_QVR_CARRYMAIN : protocol::STAT_QVR_CARRYOFF];
        const bool gib = vr_gore_hands.value > 0.f && cl.stats[STAT_HEALTH] > 0 && isGib(ent);
        if (!gib)
        {
            heldGib[hand] = 0;
            continue;
        }
        if (heldGib[hand] != ent)
        {
            heldGib[hand]      = ent;
            heldGibBlots[hand] = 0;
            heldGibNext[hand]  = now + gibBlotEvery;
            smearHand(hand, za::max(1, static_cast<int>(vr_gore_hands.value * 4.f + 0.5f)), vr_gore_hands.value);
            armMarks(hand, static_cast<int>(vr_gore_spread.value * 2.f + 0.5f), 0.8f, 0.f, true); // and up its wrist
        }
        else if (now >= heldGibNext[hand] && heldGibBlots[hand] < gibBlotsMore)
        {
            heldGibBlots[hand]++;
            heldGibNext[hand] = now + gibBlotEvery;
            smearHand(hand, 1, vr_gore_hands.value);
        }
    }
}

void logPlayerWound(const Event& ev)
{
    if (bloodOnly || !isBlood(ev.kind))
    {
        return;
    }
    const entity_t& pl = cl_entities[cl.viewentity];
    if (playerWounds.size() >= maxLogged)
    {
        playerWounds.erase(playerWounds.begin());
    }
    playerWounds.pushBack({ev, ev.org - geom::vec(pl.origin), rng});
}

// Healing takes a share of the wounds off (`share` of them, the oldest first): they won't re-open.
void forgetPlayerWounds(float share)
{
    const auto n = static_cast<za::SizeT>(za::ceil(share * static_cast<float>(playerWounds.size()) - 1e-4f));
    if (n >= playerWounds.size())
    {
        playerWounds.clear();
    }
    else if (n > 0)
    {
        playerWounds.erase(playerWounds.begin(), playerWounds.begin() + n);
    }
    reopened = za::min(reopened, playerWounds.size());
}

// Every tick (`n` steps of it): the player's body and hands washed where they are under water, or in the rain.
void washGear(float amount, bool raining, float rain); // (below: blood on you and your gear)

void wash(int n)
{
    if (!vr_gore_wash.value || !vr_wounds.value || cl.stats[STAT_HEALTH] <= 0)
    {
        return;
    }
    entity_t* own[3]{};
    view::woundTargets(own);
    bool        inWaterNow = false, inRain = false;
    const float amount  = static_cast<float>(n) * tick / za::max(0.05f, vr_gore_wash_time.value);
    const bool  raining = weather::raining() && rainmap::ready();
    const float rain    = raining ? rainStep(n) : 0.f;
    washGear(amount, raining, rain); // your weapons and props, held or lying about
    for (int k = 0; k < 3; k++)
    {
        if (!own[k])
        {
            continue;
        }
        const glm::vec3 at{own[k]->origin[0], own[k]->origin[1], own[k]->origin[2]};
        float           surface;
        const bool      under  = waterSurface(at, k == 0 ? 40.f : 9.f, surface);
        const bool      rained = raining && rainmap::rainsAt(at + glm::vec3{0.f, 0.f, k == 0 ? 30.f : 2.f});
        if (!under && !rained)
        {
            continue;
        }
        inWaterNow      = inWaterNow || under;
        inRain          = inRain || rained;
        const int layer = acquire(own[k], true, false);
        if (layer >= 0 && under)
        {
            washUnder(layer, own[k], surface, amount);
        }
        if (layer >= 0 && rained)
        {
            washRain(layer, own[k], rain);
        }
        if (rained && k > 0)
        {
            // (its handprints, and the blood on what it grips)
            seat::withLocalSeat(CL_SeatIndex(), [&](const SeatCtx& ctx) { bloodprints::rainOnHand(ctx, k - 1, rain); });
        }
    }
    if (inWaterNow || inRain)
    {
        detail::markWashed();
        seatBlood().washedByRain = !inWaterNow;
    }
}

} // namespace
namespace detail
{
// Being washed now (wash, vr_gore_wash_test): the wounds re-open once clean long enough, their blood from nothing.
void markWashed()
{
    if (vr_wounds_debug.value && !lastWash.within(1.0))
    {
        Con_Printf("wounds: washing (%d wounds to re-open)\n", static_cast<int>(playerWounds.size()));
    }
    lastWash.mark();
    reopenStart  = -1.0;
    reopened     = 0;
    reopenSmears = 0;
    for (LoggedWound& w : playerWounds)
    {
        w.bled = 0.f; // (washed again: their blood comes back from nothing)
    }
    if (!vr_gore_reopen.value)
    {
        playerWounds.clear(); // washed for good
    }
    reopenPending = !playerWounds.empty();
}
} // namespace detail
namespace
{

// How wet your body and hands are (vr_drips: 0 dry).
[[nodiscard]] float ownWetness()
{
    entity_t* own[3]{};
    view::woundTargets(own);
    float wet = 0.f;
    for (const entity_t* e : own)
    {
        wet = za::max(wet, e ? drips::wetOf(e) : 0.f);
    }
    return wet;
}

// Each frame: washed while hurt, the wounds re-open (their blood only) once clean long enough, one after another.
void reopen(double now)
{
    if (reopenPending && reopenStart < 0.0 && seatBlood().washedByRain && ownWetness() > 0.f)
    {
        lastWash.mark(); // (the rain's: clean until dry, then the delay)
    }
    if (!reopenPending || !vr_gore_reopen.value || lastWash.within(vr_gore_reopen_delay.value))
    {
        return;
    }
    if (playerWounds.empty() || cl.stats[STAT_HEALTH] <= 0)
    {
        reopenPending = false;
        return;
    }
    if (reopenStart < 0.0)
    {
        reopenStart  = now;
        reopened     = 0;
        reopenSmears = 0;
        if (vr_wounds_debug.value)
        {
            Con_Printf("wounds: %d wounds re-open\n", static_cast<int>(playerWounds.size()));
        }
    }
    // Each wound starts in turn over vr_gore_reopen_time, and its blood comes back over vr_gore_reopen_fade (painted
    // again, more of it each time: the mask keeps the most). Its blood runs over the arms once it is half back; the
    // hands get theirs in two smears, at a third and two thirds of the whole (wherever the wounds land again).
    const float spread = za::max(0.f, vr_gore_reopen_time.value);
    const float fade   = za::max(0.f, vr_gore_reopen_fade.value);
    const int levels = fade <= 0.f ? 1 : za::clamp(static_cast<int>(za::ceil(fade / reopenFadeStep)), 1, reopenFadeLevels);
    const float elapsed = static_cast<float>(now - reopenStart);
    const float whole   = spread + fade;
    const int   blots   = za::clamp(static_cast<int>(playerWounds.size() / 2), 2, 4);
    for (; reopenSmears < 2 && elapsed >= whole * (reopenSmears == 0 ? 0.33f : 0.67f); reopenSmears++)
    {
        const int n = reopenSmears == 0 ? (blots + 1) / 2 : blots / 2;
        smearHand(0, n, reopenHandBlood, false);
        smearHand(1, n, reopenHandBlood, false);
        armMarks(-1, static_cast<int>(static_cast<float>(n) * vr_gore_spread.value + 0.5f), 1.f, 0.25f, false); // and over the arms
    }
    const za::SizeT total = playerWounds.size();
    const entity_t& pl    = cl_entities[cl.viewentity];
    const glm::vec3 origin{pl.origin[0], pl.origin[1], pl.origin[2]};
    const za::U32   draws = rng; // (the replays' draws are theirs: the sequence goes on after them as it was)
    bloodOnly             = true;
    bool all              = true;
    reopened              = 0;
    for (za::SizeT i = 0; i < total; i++)
    {
        LoggedWound& w = playerWounds[i];
        const float  t = elapsed - spread * static_cast<float>(i) / static_cast<float>(total);
        if (t < 0.f)
        {
            all = false;
            continue;
        }
        const float f     = fade <= 0.f ? 1.f : za::min(1.f, t / fade);
        const float share = za::min(1.f, za::ceil(f * static_cast<float>(levels) - 1e-3f) / static_cast<float>(levels));
        const float level = za::max(share, 1.f / static_cast<float>(levels));
        if (level > w.bled + 1e-4f)
        {
            Event ev     = w.ev;
            rng          = w.seed;
            ev.org       = origin + w.rel;
            ev.num       = cl.viewentity;
            bloodShare   = level;
            reopenSpread = w.bled < 0.5f && level >= 0.5f; // (once)
            apply(ev);
            w.bled = level;
        }
        reopened++;
        all = all && w.bled >= 1.f;
    }
    bloodOnly    = false;
    bloodShare   = 1.f;
    reopenSpread = true;
    rng          = draws;
    if (all && reopenSmears >= 2)
    {
        reopenPending = false;
        reopenStart   = -1.0;
    }
}

// ----------------------------------------------------------------------------
// Blood on you and your gear (vr_gore_spatter*, vr_gore_gear, vr_gore_spread; archive/ROUND21.md, "Blood on you, your
// weapons and props").
//
// A hit that bleeds near you (a monster's or a corpse's wound) throws its blood onto what of you faces it: your body,
// your hands and what they hold (a weapon, a prop), as drops (a spatter: all of it covered right at the hit, fewer
// farther out): your blows near your hands some (vr_gore_spatter_melee), a chainsaw's cuts a lot (vr_gore_spatter_saw),
// shots that hit close to you a few (vr_gore_spatter_shots, within vr_gore_spatter_range). A gib flying into you
// bloodies you where it strikes. A weapon's or a prop's blood stays on it: a prop is the world's entity (its mask its
// own); a weapon's goes with the weapon, by its id (QC vr_weaponinst.qc): a hand's, a holster's, the prop it lies as;
// thrown, taken, holstered, drawn, handed over (gearFrame). Water washes it all off. Hurt, holding a gib, or as your
// wounds re-open, blood runs over your arms (and a little your legs) too: bleeding marks along them (vr_gore_spread).

} // namespace
namespace detail
{
[[nodiscard]] glm::vec3 originOf(const entity_t& e)
{
    return geom::vec(e.origin);
}
} // namespace detail
namespace
{

// Half a model's bounds' diagonal: about how far it reaches from its origin.
} // namespace
namespace detail
{
[[nodiscard]] float modelRadius(const qmodel_t* m)
{
    return m ? 0.5f * glm::length(glm::vec3{m->maxs[0] - m->mins[0], m->maxs[1] - m->mins[1], m->maxs[2] - m->mins[2]})
             : 0.f;
}
} // namespace detail
namespace
{

// What `hand` holds that takes blood: its weapon (the drawn one), else a prop it carries (not a gib: that bleeds its
// own; a brush model, an ammo or health box, an explosive box: its box mask). Null: nothing.
} // namespace
namespace detail
{
[[nodiscard]] entity_t* gearOf(int hand)
{
    if (const view::ViewEntity* ve = view::heldWeapon(hand))
    {
        return const_cast<entity_t*>(&ve->ent);
    }
    const int       n     = cl.stats[hand == 1 ? protocol::STAT_QVR_CARRYMAIN : protocol::STAT_QVR_CARRYOFF];
    const qmodel_t* model = n > 0 && n < cl.num_entities ? cl_entities[n].model : nullptr;
    if (model && n != cl.viewentity && (model->type == mod_alias || model->type == mod_brush) && !isGib(n))
    {
        return &cl_entities[n];
    }
    return nullptr;
}
} // namespace detail
namespace
{

// The weapon id of what `hand` holds (0: none).
[[nodiscard]] int handWeapon(int hand)
{
    return cl.stats[hand == 1 ? protocol::STAT_QVR_WEAPONUID : protocol::STAT_QVR_WEAPONUID2];
}

// The weapon id of entity `num` as last sent (a weapon prop's; 0: none).
[[nodiscard]] int entityWeapon(int num)
{
    const client::EntityVr* d = client::entityVr(num);
    return d ? d->weaponUid : 0;
}

} // namespace
namespace detail
{
[[nodiscard]] bool inWorld(const entity_t* e)
{
    return e >= cl_entities && e < cl_entities + cl_max_edicts;
}
} // namespace detail
namespace
{

// The weapon drawn in each holster (its stat slot's; null: none) and the weapon id it holds (0: none).
} // namespace
namespace detail
{
void holstered(entity_t* out[protocol::numHolsters], int weapon[protocol::numHolsters])
{
    for (int stat = 0; stat < protocol::numHolsters; stat++)
    {
        weapon[stat] = cl.stats[protocol::STAT_QVR_HOLSTERWEAPONUID0 + stat];
        out[stat]    = weapon[stat] ? view::holsteredWeapon(stat) : nullptr;
    }
}
} // namespace detail
namespace
{

// Where `e`'s middle is drawn (a brush model's origin is its corner).
} // namespace
namespace detail
{
[[nodiscard]] glm::vec3 thingCentre(const entity_t& e)
{
    if (e.model && e.model->type == mod_brush)
    {
        float c[3];
        R_BModelCentre(const_cast<entity_t*>(&e), c);
        return geom::vec(c);
    }
    return originOf(e);
}
} // namespace detail
namespace
{

// Weapon mask `layer` shown by nothing drawn: kept under a key of its own (the one parked longest gives its up).
void park(int layer)
{
    Mask& m = masks[static_cast<za::SizeT>(layer)];
    if (parkIndex(m.ent) >= 0)
    {
        return;
    }
    int slot = -1;
    for (int i = 0; i < maxParked; i++)
    {
        if (maskOf.find(&parkKeys[i]) == maskOf.end())
        {
            slot = i;
            break;
        }
        if (slot < 0 || parkedSince[i] < parkedSince[slot])
        {
            slot = i;
        }
    }
    if (const auto it = maskOf.find(&parkKeys[slot]); it != maskOf.end())
    {
        freeMask(it->second);
    }
    entity_t& key = parkKeys[slot];
    key.model     = const_cast<qmodel_t*>(m.model);
    if (m.ent)
    {
        key.origin[0] = m.ent->origin[0];
        key.origin[1] = m.ent->origin[1];
        key.origin[2] = m.ent->origin[2];
        maskOf.erase(m.ent);
    }
    m.ent             = &key;
    maskOf[&key]      = layer;
    parkedSince[slot] = cl.time;
    if (vr_wounds_debug.value)
    {
        Con_Printf("wounds: weapon #%d's blood kept (%s)\n", m.weapon, m.model ? m.model->name : "?");
    }
}

// Weapon mask `layer` onto `e`, which shows its weapon now (a hand's drawn weapon, a weapon prop); what `e` showed
// before kept for its own weapon, or freed.
void show(int layer, entity_t* e)
{
    Mask& m = masks[static_cast<za::SizeT>(layer)];
    if (m.ent == e)
    {
        return;
    }
    if (const auto it = maskOf.find(e); it != maskOf.end())
    {
        if (masks[static_cast<za::SizeT>(it->second)].weapon)
        {
            park(it->second);
        }
        else
        {
            freeMask(it->second);
        }
    }
    if (m.ent)
    {
        maskOf.erase(m.ent);
    }
    m.ent       = e;
    m.view      = false;
    m.gear      = true;
    m.lastDrawn = vr_gametime;
    maskOf[e]   = layer;
    if (vr_wounds_debug.value)
    {
        Con_Printf("wounds: weapon #%d's blood on %s\n", m.weapon, inWorld(e) ? "its prop" : "a hand or a holster");
    }
}

// Weapon `weapon`'s blood put on `e` before `e` is painted (its mask, if it has one, before gearFrame would put it there):
// a weapon just come into the hand (a stuck blade pulled out, spurting as it comes; a bloody hand's grip print on it) got a
// new mask of its own, which took the id and freed the one with what it carried (bindWeapon: the newer wins).
void wearWeaponMask(entity_t* e, int weapon)
{
    if (const auto it = maskOfWeapon.find(weapon); weapon && it != maskOfWeapon.end())
    {
        show(it->second, e);
    }
}

// The weapon id of what `hand` holds as drawn: its stat's, else (a weapon just taken, its stat not in yet) its last.
[[nodiscard]] int heldWeaponId(int hand)
{
    return handWeapon(hand) ? handWeapon(hand) : lastHandWeapon[hand];
}

// Mask `layer` (a hand's weapon's, just painted) is weapon `weapon`'s.
void bindWeapon(int layer, int weapon)
{
    Mask& m = masks[static_cast<za::SizeT>(layer)];
    if (weapon == 0 || m.weapon == weapon)
    {
        return;
    }
    if (const auto it = maskOfWeapon.find(weapon); it != maskOfWeapon.end() && it->second != layer)
    {
        freeMask(it->second); // (kept elsewhere a frame too long: this one's newer)
    }
    if (m.weapon)
    {
        maskOfWeapon.erase(m.weapon);
    }
    m.weapon             = weapon;
    maskOfWeapon[weapon] = layer;
}

// Each frame: every weapon mask on whatever shows its weapon (a hand's, a holster's, a prop), else kept.
void gearFrame()
{
    // What no longer shows its mask's weapon (a hand that let it go or holds another, a holster emptied, a prop's slot
    // taken by another entity): kept.
    entity_t* held[2]{};
    for (int hand = 0; hand < 2; hand++)
    {
        if (const view::ViewEntity* ve = view::heldWeapon(hand))
        {
            held[hand] = const_cast<entity_t*>(&ve->ent);
        }
    }
    for (int hand = 0; hand < 2; hand++)
    {
        if (handWeapon(hand)) // (for the blows that come after: payOwedBlood)
        {
            lastHandWeapon[hand] = handWeapon(hand);
            lastHandSeen[hand].mark();
        }
    }
    entity_t* inHolster[protocol::numHolsters];
    int       holsterWeapon[protocol::numHolsters];
    holstered(inHolster, holsterWeapon);
    // wpnany (his VR note vrtesthall_2026-12-03_01-25-56: a bloody dagger "attached as a bayonet ... will basically be
    // clean"): an attachment that is a weapon of its own (a dagger on a gun: its record kept on the gun's,
    // .wi_attach_inst) shows that weapon's id, so its blood (whatever its id keys) is drawn on it, and comes back off it.
    constexpr int maxShown = 2 + protocol::numHolsters + 32;
    entity_t*     attached[maxShown];
    int           attachedWeapon[maxShown];
    const int     attachedCount = view::attachmentsDrawn(attached, attachedWeapon, maxShown);
    for (int a = 0; a < attachedCount; a++)
    {
        attachedWeapon[a] = attach::attachedUidOf(attachedWeapon[a]);
    }
    for (int i = 0; i < maskCount(); i++)
    {
        Mask& m = masks[static_cast<za::SizeT>(i)];
        if (!m.weapon || !m.ent || parkIndex(m.ent) >= 0)
        {
            continue;
        }
        const int hand  = m.ent == held[0] ? 0 : m.ent == held[1] ? 1 : -1;
        int       shows = hand >= 0        ? handWeapon(hand)
                          : inWorld(m.ent) ? entityWeapon(static_cast<int>(m.ent - cl_entities))
                                           : 0;
        for (int stat = 0; stat < protocol::numHolsters && hand < 0; stat++)
        {
            shows = m.ent == inHolster[stat] ? holsterWeapon[stat] : shows;
        }
        for (int a = 0; a < attachedCount && hand < 0; a++)
        {
            shows = m.ent == attached[a] ? attachedWeapon[a] : shows;
        }
        if (shows != m.weapon)
        {
            park(i);
        }
    }
    if (maskOfWeapon.empty())
    {
        const float drawn = held[1] ? 0.f : -1.f; // (-1: the main hand draws no weapon)
        if (vr_test_attachblood.value != 0.f || vr_test_handblood.value != drawn)
        {
            Cvar_SetValueQuick(&vr_test_attachblood, 0.f);
            Cvar_SetValueQuick(&vr_test_handblood, drawn);
        }
        return;
    }
    int attachShown = 0;
    for (int a = 0; a < attachedCount; a++)
    {
        if (const auto it = maskOfWeapon.find(attachedWeapon[a]); attachedWeapon[a] && it != maskOfWeapon.end())
        {
            show(it->second, attached[a]);
            attachShown = attachedWeapon[a];
        }
    }
    if (vr_test_attachblood.value != static_cast<float>(attachShown))
    {
        Cvar_SetValueQuick(&vr_test_attachblood, static_cast<float>(attachShown));
    }
    // What shows a weapon with a mask: it gets it.
    int mainShown = held[1] ? 0 : -1; // (-1: the main hand draws no weapon)
    for (int hand = 0; hand < 2; hand++)
    {
        const int weapon = handWeapon(hand);
        if (const auto it = maskOfWeapon.find(weapon); weapon && held[hand] && it != maskOfWeapon.end())
        {
            show(it->second, held[hand]);
            mainShown = hand == 1 ? weapon : mainShown;
        }
    }
    if (vr_test_handblood.value != static_cast<float>(mainShown))
    {
        Cvar_SetValueQuick(&vr_test_handblood, static_cast<float>(mainShown));
    }
    // Holstered: the same weapon, the same blood (vr_gore_gear_holstered or not: it only says whether it takes more).
    for (int stat = 0; stat < protocol::numHolsters; stat++)
    {
        if (const auto it = maskOfWeapon.find(holsterWeapon[stat]); inHolster[stat] && it != maskOfWeapon.end())
        {
            show(it->second, inHolster[stat]);
        }
    }
    for (const int num : entlists::here(ENTLIST_MODEL))
    {
        const int weapon = entityWeapon(num);
        entity_t& e      = cl_entities[num];
        if (!weapon || !e.model || e.msgtime < cl.mtime[0] - 0.001)
        {
            continue; // (not a weapon, or not here this frame)
        }
        if (const auto it = maskOfWeapon.find(weapon); it != maskOfWeapon.end())
        {
            show(it->second, &e);
        }
    }
}

// Where a line from `c` going along `d` (unit) leaves `g`'s box (its model's bounds as drawn, grown by `pad`): false if
// `c` isn't in it.
[[nodiscard]] bool leavesBox(const entity_t& g, const glm::vec3& c, const glm::vec3& d, float pad, glm::vec3& out)
{
    if (!g.model)
    {
        return false;
    }
    const glm::mat3 axes = held::axesFromAngles(g.angles, g.model->type == mod_brush);
    const float     k    = za::max(VR_EntityScale(&g), 0.01f);
    const glm::vec3 p    = glm::transpose(axes) * (c - originOf(g)) / k;
    const glm::vec3 v    = glm::transpose(axes) * d;
    float           t    = 1e30f;
    for (int i = 0; i < 3; i++)
    {
        const float lo = g.model->mins[i] - pad / k, hi = g.model->maxs[i] + pad / k;
        if (p[i] < lo || p[i] > hi)
        {
            return false;
        }
        if (za::fabs(v[i]) > 1e-4f)
        {
            t = za::min(t, ((v[i] > 0.f ? hi : lo) - p[i]) / v[i]);
        }
    }
    if (t > 1e29f)
    {
        return false;
    }
    out = c + d * (t * k);
    return true;
}

// A blow's spatter for what struck (`g`, a held weapon or prop, going along `dir`): a centre inside `g`'s box (the blow's
// contact as the server finds it: inside what struck, often on your side of its middle) faces none of its sides, or the
// one facing you; it is put just past where the blow's line leaves the box, so the side that struck takes the blood.
void facingBlow(const SplatList& splats, const entity_t& g, const glm::vec3& dir, SplatList& out)
{
    out             = splats;
    const float len = glm::length(dir);
    if (len < 1e-3f)
    {
        return;
    }
    const glm::vec3 d = dir / len;
    for (Splat& s : out)
    {
        const glm::vec3 c{s.v[0].x, s.v[0].y, s.v[0].z};
        const glm::mat3 axes   = held::axesFromAngles(g.angles, g.model->type == mod_brush);
        const float     k      = za::max(VR_EntityScale(&g), 0.01f);
        glm::vec3       local  = glm::transpose(axes) * (c - originOf(g)) / k;
        local                  = glm::clamp(local, geom::vec(g.model->mins), geom::vec(g.model->maxs));
        const glm::vec3 inside = originOf(g) + axes * local * k;
        glm::vec3       exit;
        if (leavesBox(g, inside, d, 1.f, exit))
        {
            const glm::vec3 to = exit + d * 2.f;
            s.v[0]             = glm::vec4{to, s.v[0].w + glm::distance(c, to)}; // (reaching as far past it as before)
            if (vr_wounds_debug.value >= 2)
            {
                Con_Printf("wounds: a blow's blood inside what struck: from %.0f %.0f %.0f instead\n", to.x, to.y, to.z);
            }
        }
    }
}

// `splats` painted on what of you is within `reach` of `at` (your body, your hands) and, with `gear`, what they hold and
// your holstered weapons (vr_gore_gear_holstered). `blow`: a blow's way (what struck takes it on the side that struck).
} // namespace
namespace detail
{
void paintOnYou(const SplatList& splats, const glm::vec3& at, float reach, bool gear, const glm::vec3* blow)
{
    if (splats.empty())
    {
        return;
    }
    entity_t* own[3]{};
    view::woundTargets(own);
    for (int k = 0; k < 3; k++)
    {
        if (vr_wounds_debug.value >= 2)
        {
            Con_Printf("wounds: onto you: %s %s, %.0f units (reach %.0f)\n",
                       k == 0   ? "body"
                       : k == 1 ? "off hand"
                                : "main hand",
                       own[k] ? "drawn" : "not drawn",
                       own[k] ? static_cast<double>(glm::distance(originOf(*own[k]), at)) : 0.0,
                       static_cast<double>(reach));
        }
        if (!own[k] || glm::distance(originOf(*own[k]), at) > reach + (k == 0 ? 64.f : 10.f))
        {
            continue;
        }
        const int layer = acquire(own[k], !otherSeatNow, true); // (a seat 2-4's own body: its pooled mask, as its wounds')
        if (layer >= 0)
        {
            foreign = gear; // (a spatter's, a gib's: not your blood; your arms' marks are)
            paint(layer, own[k], splats);
            foreign = false;
        }
    }
    if (!gear || !vr_gore_gear.value)
    {
        return;
    }
    for (int hand = 0; hand < 2; hand++)
    {
        entity_t* g = gearOf(hand);
        if (!g || glm::distance(originOf(*g), at) > reach + za::max(modelRadius(g->model), 8.f))
        {
            continue;
        }
        if (const view::ViewEntity* ve = view::heldWeapon(hand); ve && &ve->ent == g)
        {
            wearWeaponMask(g, heldWeaponId(hand));
        }
        const int layer = acquire(g, false, true, true);
        if (layer < 0)
        {
            continue;
        }
        masks[static_cast<za::SizeT>(layer)].gear = true;
        if (const view::ViewEntity* ve = view::heldWeapon(hand); ve && &ve->ent == g)
        {
            bindWeapon(layer, handWeapon(hand)); // (its blood goes with the weapon)
        }
        if (blow)
        {
            facingBlow(splats, *g, *blow, woundsScratch.blown);
        }
        paint(layer, g, blow ? woundsScratch.blown : splats);
    }
    if (!vr_gore_gear_holstered.value)
    {
        return;
    }
    // Your holstered weapons, near enough (as your body and hands are: the splats reach only so far).
    entity_t* inHolster[protocol::numHolsters];
    int       holsterWeapon[protocol::numHolsters];
    holstered(inHolster, holsterWeapon);
    for (int stat = 0; stat < protocol::numHolsters; stat++)
    {
        entity_t* g = inHolster[stat];
        if (!g || glm::distance(originOf(*g), at) > reach + za::max(modelRadius(g->model), 8.f))
        {
            continue;
        }
        const int layer = acquire(g, false, true);
        if (layer < 0)
        {
            continue;
        }
        masks[static_cast<za::SizeT>(layer)].gear = true;
        bindWeapon(layer, holsterWeapon[stat]);
        paint(layer, g, splats);
        if (vr_wounds_debug.value >= 2)
        {
            Con_Printf("wounds: onto holster %d's weapon #%d, %.0f units\n",
                       stat,
                       holsterWeapon[stat],
                       static_cast<double>(glm::distance(originOf(*g), at)));
        }
    }
}
} // namespace detail
namespace
{

// Drops of blood thrown from `c` out to `radius`: all covered within `core`, `share` of the surface covered `ref` units
// out (falling off with the square of the distance), in cells `drop` units across (the drops about a third of that).
} // namespace
namespace detail
{
[[nodiscard]] Splat spatterSplat(const glm::vec3& c, float radius, float core, float ref, float share, float drop)
{
    Splat       s;
    const float q = za::max(ref, core) / za::max(core, 0.1f);
    s.v[0]        = glm::vec4{c, radius};
    s.v[1]        = glm::vec4{0.f, 0.f, 0.f, 4.f};
    s.v[2]        = allowed(paintBlood);
    s.v[3]        = glm::vec4{0.f, 0.f, 0.f, vrand::xorshiftRange(rng, 0.f, 97.f)};
    s.v[4]        = glm::vec4{core, -0.05f, 1.f / za::max(drop, 0.1f), share * q * q};
    return s;
}
} // namespace detail
namespace
{

// Entity `num` lies about and takes blood near it (vr_gore_gear_nearby): a weapon, a prop, an item; not a monster, a
// player, a gib (it bleeds its own), a door or a lift (the map's own brush models), nor what you carry (yours:
// paintOnYou). A weapon prop (its id), a rigid body (U_QVR_NOROTATE), a pickup (its model spins: EF_ROTATE, or
// U_QVR_SPIN), a box (a brush model of its own: maps/b_*.bsp).
[[nodiscard]] bool liesAbout(int num)
{
    if (num <= cl.maxclients || num >= cl.num_entities || num == cl.viewentity ||
        num == cl.stats[protocol::STAT_QVR_CARRYMAIN] || num == cl.stats[protocol::STAT_QVR_CARRYOFF])
    {
        return false;
    }
    const entity_t& e = cl_entities[num];
    if (!e.model || e.msgtime < cl.mtime[0] - 0.001 || isGib(num))
    {
        return false; // (not here this frame)
    }
    if (e.model->type == mod_brush)
    {
        return !modelmeta::has(e.model, modelmeta::Trait::Submodel);
    }
    if (e.model->type != mod_alias)
    {
        return false;
    }
    const client::EntityVr* d = client::entityVr(num);
    return entityWeapon(num) != 0 || (d && (d->noRotate || d->spin)) || (e.model->flags & EF_ROTATE) != 0;
}

// Splash `s` onto entity `num` lying about, if it reaches it: drops on its side facing the blood, or, right at a
// gibbing (its drops), soaked all over. False: not reached (yet).
bool splashOnto(int num, const Splash& s)
{
    entity_t&       e   = cl_entities[num];
    const glm::vec3 mid = thingCentre(e);
    const float     r   = za::max(modelRadius(e.model), 4.f);
    const float     d   = glm::distance(mid, s.at);
    if (d > s.reach + r)
    {
        return false;
    }
    const int layer = acquire(&e, false, true, true);
    if (layer < 0)
    {
        return true;
    }
    Mask& m = masks[static_cast<za::SizeT>(layer)];
    m.gear  = true; // (washed; kept taken and dropped)
    if (const int weapon = entityWeapon(num))
    {
        bindWeapon(layer, weapon); // (its blood goes with the weapon)
    }
    SplatList& splats = woundsScratch.splats;
    splats.clear();
    const bool soaked = s.soak > 0.f && d < s.core + r * 0.5f;
    if (soaked)
    {
        // From all round and above: covered over most of it.
        const glm::vec3 from[5]{{1.f, 0.f, 0.3f}, {-1.f, 0.f, 0.3f}, {0.f, 1.f, 0.3f}, {0.f, -1.f, 0.3f}, {0.f, 0.f, 1.f}};
        for (const glm::vec3& f : from)
        {
            const glm::vec3 c = mid + glm::normalize(f) * (r + 3.f);
            splats.pushBack(
                spatterSplat(c, 2.f * r + 6.f, za::min(r * 0.45f * s.soak, r * 1.2f), r + 3.f, za::min(0.5f * s.soak, 0.95f), 1.f));
        }
    }
    else
    {
        splats.pushBack(spatterSplat(s.at, d + r + 8.f, 1.5f, za::max(d - r * 0.5f, 2.f), za::min(s.share, 0.9f), 1.f));
    }
    paint(layer, &e, splats);
    if (vr_wounds_debug.value)
    {
        Con_Printf("wounds: blood near %.0f %.0f %.0f onto entity %d (%s, weapon #%d), %.0f units%s\n",
                   s.at.x,
                   s.at.y,
                   s.at.z,
                   num,
                   e.model->name,
                   m.weapon,
                   static_cast<double>(d),
                   soaked ? ", soaked" : "");
    }
    return true;
}

// Blood thrown about at `at` (a bleeding hit's, a gibbing's), reaching `reach` units past what lies near, `share` of
// their side facing it, what lies within `core` soaked (`soak`), for `linger` seconds (what comes there meanwhile).
void splashAt(const glm::vec3& at, float reach, float share, float soak, float core, double linger)
{
    if (vr_gore_gear_nearby.value <= 0.f || !vr_gore_gear.value || !vr_wounds.value || share <= 0.f)
    {
        return;
    }
    const glm::vec3 eye{r_refdef.vieworg[0], r_refdef.vieworg[1], r_refdef.vieworg[2]};
    if (glm::distance(eye, at) > 1500.f)
    {
        return; // (far off: not worth a mask)
    }
    for (Splash& s : splashes)
    {
        if (glm::distance(s.at, at) < 6.f && cl.time < s.until && s.soak <= 0.f && soak <= 0.f)
        {
            s.reach = za::max(s.reach, reach); // (a blast's pellets, a cut's several hits: one)
            s.share = za::max(s.share, share);
            return;
        }
    }
    if (static_cast<int>(splashes.size()) >= maxSplashes)
    {
        splashes.erase(splashes.begin());
    }
    Splash s;
    s.at    = at;
    s.reach = reach;
    s.share = share * vr_gore_gear_nearby.value;
    s.soak  = soak;
    s.core  = core;
    s.until = cl.time + linger;
    splashes.pushBack(s);
}

// A bleeding hit's blood onto what lies near (a monster's, a corpse's, yours): a few drops, more for a harder hit.
void splashFrom(const Event& ev)
{
    if (!isBlood(ev.kind) || ev.kind == KindBurn || ev.num <= 0 || ev.num >= cl.num_entities)
    {
        return;
    }
    glm::vec3 at = ev.org;
    if (ev.kind == KindBlast) // (its centre: the blast's; the blood comes from the one it struck)
    {
        const entity_t& e = cl_entities[ev.num];
        at                = originOf(e);
    }
    const float hit   = za::clamp(static_cast<float>(ev.amount) / 20.f, 0.5f, 3.f);
    const float reach = ev.kind == KindBlast ? 56.f : ev.kind == KindMelee ? 40.f : 32.f;
    splashAt(at, reach * za::sqrt(hit), 0.08f * hit, 0.f, 0.f, 0.1);
}

// Each frame: the splashes onto what lies within their reach (once each), dropped when done.
void splashFrame()
{
    if (splashes.empty())
    {
        return;
    }
    // questspikes2: a frame's splashes painted for at most vr_wounds_splash_budget ms (a crowd gibbed at once: 13-17 ms
    // of the Quest's frame); the splashes not reached keep their turn (their `until` put off, at most splashHoldMax)
    // and are painted the next frames, in order.
    const double budgetMs = za::max(vr_wounds_splash_budget.value, 0.f);
    const double t0       = Sys_DoubleTime();
    bool         over     = false;
    int          painted  = 0;
    for (Splash& s : splashes)
    {
        if (over)
        {
            const double put = za::min(splashHoldMax - s.held, za::max(0.0, cl.time + splashHoldStep - s.until));
            if (put > 0.0)
            {
                s.until += put;
                s.held += put;
            }
            continue;
        }
        for (int num = cl.maxclients + 1; num < cl.num_entities && s.doneCount < splashThings; num++)
        {
            if (budgetMs > 0.0 && painted > 0 && (Sys_DoubleTime() - t0) * 1000.0 >= budgetMs)
            {
                over = true;
                splashesHeld++;
                const double put = za::min(splashHoldMax - s.held, za::max(0.0, cl.time + splashHoldStep - s.until));
                if (put > 0.0)
                {
                    s.until += put;
                    s.held += put;
                }
                break;
            }
            bool done = false;
            for (int k = 0; k < s.doneCount; k++)
            {
                done = done || s.done[k] == num;
            }
            const entity_t& e = cl_entities[num];
            // (the cheap tests first)
            if (done || !e.model || glm::distance(originOf(e), s.at) > s.reach + 2.f * modelRadius(e.model) + 64.f ||
                !liesAbout(num))
            {
                continue;
            }
            painted++; // (tried: the budget's first one always goes)
            if (splashOnto(num, s))
            {
                s.done[s.doneCount++] = num;
            }
        }
    }
    splashes.erase(za::removeIf(splashes.begin(),
                                splashes.end(),
                                [](const Splash& s) { return cl.time >= s.until || s.doneCount >= splashThings; }),
                   splashes.end());
}

// The nearest of your hands to `at` (its fist or what it holds), and how near: -1 none drawn.
int nearestHand(const glm::vec3& at, float& dist)
{
    entity_t* own[3]{};
    view::woundTargets(own);
    int best = -1;
    dist     = 1e30f;
    for (int hand = 0; hand < 2; hand++)
    {
        float d = own[1 + hand] ? glm::distance(originOf(*own[1 + hand]), at) : 1e30f;
        if (const entity_t* g = gearOf(hand))
        {
            d = za::min(d, za::max(0.f, glm::distance(originOf(*g), at) - modelRadius(g->model) * 0.5f));
        }
        if (d < dist)
        {
            dist = d;
            best = hand;
        }
    }
    return best;
}

[[nodiscard]] bool holdsSaw(int hand)
{
    const view::ViewEntity* ve = view::heldWeapon(hand);
    return ve && ve->ent.model && modelmeta::is(ve->ent.model, modelmeta::Id::VChainsaw);
}

// A wound on a monster or a corpse (or a test's: `saw` 0 or 1 forces a blow's kind, -1 by what the hand holds): its
// blood thrown onto you, if near.
} // namespace
namespace detail
{
void clearSpattered()
{
    seatBlood().spattered.clear();
}

void spatterFrom(const Event& ev, int saw)
{
    if (!vr_gore_spatter.value || !vr_wounds.value || bloodOnly || cl.stats[STAT_HEALTH] <= 0 ||
        (ev.kind != KindShot && ev.kind != KindNail && ev.kind != KindMelee))
    {
        return;
    }
    const glm::vec3 at = ev.org;
    for (const glm::vec3& p : seatBlood().spattered)
    {
        if (glm::distance(p, at) < 6.f)
        {
            return; // (a blast's pellets, a cut's several hits: one spatter a frame)
        }
    }
    float             dHand;
    const int         hand = nearestHand(at, dHand);
    const glm::vec3   eye{r_refdef.vieworg[0], r_refdef.vieworg[1], r_refdef.vieworg[2]};
    const float       dEye = glm::distance(eye, at);
    const float       hit  = za::clamp(static_cast<float>(ev.amount) / 20.f, 0.5f, 2.f);
    SplatList splats;
    float             reach;
    if (ev.kind == KindMelee && hand >= 0 && dHand < 40.f)
    {
        // A blow by your hand, or what it holds: the blade or fist in it bloodied, drops round it; a chainsaw's spray
        // over the hands and arms.
        // (A chainsaw's cuts are many small ones, a few a second: their spray by the cut, not by its damage.)
        const bool  cut = saw >= 0 ? saw == 1 : holdsSaw(hand);
        const float k   = vr_gore_spatter.value * (cut ? vr_gore_spatter_saw.value : vr_gore_spatter_melee.value * hit);
        if (k <= 0.f)
        {
            return;
        }
        // Thrown out to past the hand (a blade's tip may be far from it), what it reaches there by the blow's kind.
        entity_t* own[3]{};
        view::woundTargets(own);
        const float fist = own[1 + hand] ? glm::distance(originOf(*own[1 + hand]), at) : dHand;
        reach            = za::max(fist + (cut ? 24.f : 12.f), cut ? 40.f : 24.f);
        splats.pushBack(
            spatterSplat(at, reach, cut ? 3.f : 1.5f, za::max(fist, 6.f), za::min((cut ? 0.06f : 0.03f) * k, 0.9f), cut ? 1.2f : 1.f));
        paintOnYou(splats, at, reach, true, &ev.dir);
        // The hands too: blood running down the blade, the fist in it (a blow's some; the saw's spray, the other hand
        // on its handle too, a lot over a few seconds' cutting).
        for (int h = 0; h < 2 && !otherSeatNow; h++) // (seat 1's hands' fine masks and its gear's memories)
        {
            const float d = own[1 + h] ? glm::distance(originOf(*own[1 + h]), at) : 1e30f;
            if (h != hand && !(cut && d < 32.f))
            {
                continue;
            }
            if (vrand::xorshift01(rng) < za::min(1.f, (cut ? 0.12f : 0.35f) * k))
            {
                smearHand(h, 1, za::min(0.3f * k, 3.f));
            }
            if (cut && vrand::xorshift01(rng) < za::min(1.f, 0.1f * k * vr_gore_spread.value))
            {
                armMarks(h, 1, 0.9f, 0.f, true);
            }
        }
        // A blade that may have stayed in: its blood owed to it (payOwedBlood).
        const bool owes = !otherSeatNow && !cut && vr_gore_gear.value && lastHandWeapon[hand] &&
                          lastHandSeen[hand].within(handWeaponKept) && glm::length(ev.dir) > 0.5f;
        if (vr_wounds_debug.value)
        {
            Con_Printf("wounds: blow by hand %d (weapon #%d, now #%d): blood owed %s\n",
                       hand,
                       lastHandWeapon[hand],
                       handWeapon(hand),
                       owes ? "yes" : "no");
        }
        if (owes)
        {
            OwedBlood* slot = &owedBlood[0];
            for (OwedBlood& o : owedBlood)
            {
                slot = !o.weapon || o.until < slot->until ? &o : slot;
            }
            *slot = OwedBlood{at, glm::normalize(ev.dir), k, lastHandWeapon[hand], hand, cl.time + owedFor};
        }
    }
    else
    {
        // A shot (or another's blow) hitting near you: a few drops reach you.
        const float range = za::max(vr_gore_spatter_range.value, 1.f);
        const float d     = za::min(dHand, za::max(0.f, dEye - 6.f));
        if (d > range)
        {
            return;
        }
        const float f = 1.f - d / range;
        const float k = vr_gore_spatter.value * vr_gore_spatter_shots.value * f * (ev.kind == KindMelee ? 2.f : 1.f) *
                        za::sqrt(hit);
        if (k <= 0.f)
        {
            return;
        }
        reach = d + 18.f;
        splats.pushBack(spatterSplat(at, reach, 1.5f, za::max(d, 2.f), za::min(0.12f * k, 0.6f), 0.8f));
        paintOnYou(splats, at, reach, true);
    }
    seatBlood().spattered.pushBack(at);
    seatBlood().spatters++;
    if (vr_wounds_debug.value)
    {
        Con_Printf("wounds: spatter from kind %d (%d) at %.0f %.0f %.0f: hand %d %.0f units, eyes %.0f\n",
                   ev.kind,
                   ev.amount,
                   at.x,
                   at.y,
                   at.z,
                   hand,
                   static_cast<double>(dHand),
                   static_cast<double>(dEye));
    }
}
} // namespace detail
namespace
{

// A gib flying into you at `at` (`r` its size): its blood where it struck.
} // namespace
namespace detail
{
void gibStrike(const glm::vec3& at, float r, float amount)
{
    SplatList splats;
    splats.pushBack(spatterSplat(at, r + 9.f, r * 0.7f, r + 4.f, za::min(0.15f * amount, 0.9f), 1.f));
    paintOnYou(splats, at, r + 9.f, true);
}
} // namespace detail
namespace
{

// Each frame: the gibs flying round you that strike you (by the capsules round your body and hands, as drawn).
void gibContacts(double now)
{
    if (!vr_gore_spatter_gibs.value || !vr_wounds.value || cl.stats[STAT_HEALTH] <= 0 || cl.viewentity <= 0)
    {
        seatBlood().gibsSeen.clear();
        return;
    }
    entity_t* own[3]{};
    view::woundTargets(own);
    const PlayerCapsules caps = playerCapsules(own);
    const glm::vec3      me   = originOf(cl_entities[cl.viewentity]);
    const int            carried[2]{cl.stats[protocol::STAT_QVR_CARRYOFF], cl.stats[protocol::STAT_QVR_CARRYMAIN]};
    for (const int i : entlists::here(ENTLIST_MODEL))
    {
        if (caps.empty())
        {
            break;
        }
        entity_t& e = cl_entities[i];
        if (!e.model || e.model->type != mod_alias || e.msgtime < cl.mtime[1] - 0.2 || i == carried[0] || i == carried[1])
        {
            continue;
        }
        const glm::vec3 at = originOf(e);
        if (glm::distance(at, me) > 96.f || !isGib(i))
        {
            continue;
        }
        auto&       seen  = seatBlood().gibsSeen;
        const auto  it    = seen.find(i);
        const bool  first = it == seen.end() || now - it->second.seen > 0.5;
        GibSeen&    g     = seen[i];
        const float speed = first ? 1e9f : glm::distance(at, g.at) / static_cast<float>(za::max(now - g.seen, 1e-3));
        g.at              = at;
        g.seen            = now;
        if (now - g.struck < 0.75 || speed < 40.f)
        {
            continue;
        }
        const float r = za::clamp(modelRadius(e.model) * VR_EntityScale(&e) * 0.5f, 1.f, 8.f);
        for (const Capsule& c : caps)
        {
            if (glm::distance(at, closestOnSegment(at, c.a, c.b)) < c.r + r)
            {
                g.struck = now;
                seatBlood().gibHits++;
                gibStrike(at, r, vr_gore_spatter_gibs.value * za::clamp(r / 3.f, 0.5f, 1.5f));
                if (vr_wounds_debug.value)
                {
                    Con_Printf("wounds: gib %d (%s, %.1f across) struck you at %.0f %.0f %.0f\n",
                               i,
                               e.model->name,
                               static_cast<double>(r * 2.f),
                               at.x,
                               at.y,
                               at.z);
                }
                break;
            }
        }
    }
    auto& seen = seatBlood().gibsSeen;
    for (auto it = seen.begin(); it != seen.end();)
    {
        if (now - it->second.seen > 2.0)
        {
            it = seen.erase(it);
        }
        else
        {
            ++it;
        }
    }
}

// `count` bleeding marks along an arm (`hand`'s, -1 either: its upper arm and forearm, `lower` the forearm's wrist
// half alone), each one a leg's instead by chance `legs`: on its top and outside mostly (what you see of your arms),
// some running down. Painted onto your body (and your hands where they reach them).
} // namespace
namespace detail
{
void armMarks(int hand, int count, float size, float legs, bool lower)
{
    avatar::Skeleton sk;
    if (count <= 0 || size <= 0.f || !vr_wounds.value || !avatar::skeleton(sk))
    {
        return;
    }
    const glm::vec3   up{0.f, 0.f, 1.f};
    SplatList splats;
    glm::vec3         mid{0.f};
    for (int i = 0; i < count; i++)
    {
        glm::vec3 a, b;
        float     rad, u;
        if (sk.legs && vrand::xorshift01(rng) < legs)
        {
            const int  side  = vrand::xorshift01(rng) < 0.5f ? 0 : 1;
            const bool thigh = vrand::xorshift01(rng) < 0.6f;
            a                = thigh ? sk.hip[side] : sk.knee[side];
            b                = thigh ? sk.knee[side] : sk.ankle[side];
            rad              = (thigh ? 0.085f : 0.06f) * sk.m2w;
            u                = vrand::xorshiftRange(rng, 0.15f, 0.85f);
        }
        else
        {
            const int  h     = hand >= 0 ? hand : (vrand::xorshift01(rng) < 0.5f ? 0 : 1);
            const bool upper = !lower && vrand::xorshift01(rng) < 0.4f;
            a                = upper ? sk.shoulder[h] : sk.elbow[h];
            b                = upper ? sk.elbow[h] : sk.wrist[h];
            rad              = (upper ? 0.058f : 0.046f) * sk.m2w;
            u                = lower ? vrand::xorshiftRange(rng, 0.5f, 0.92f) : vrand::xorshiftRange(rng, 0.12f, 0.92f);
        }
        glm::vec3   axis = b - a;
        const float len  = glm::length(axis);
        if (len < 1.f)
        {
            continue;
        }
        axis /= len;
        const glm::vec3 p   = a + axis * (len * u);
        glm::vec3       top = up - axis * glm::dot(up, axis);
        top = glm::length(top) > 0.2f ? glm::normalize(top) : glm::normalize(glm::cross(axis, glm::vec3{1.f, 0.f, 0.f}));
        const float     ang = vrand::xorshiftRange(rng, -2.f, 2.f); // round from its top, either way
        const glm::vec3 dir = top * za::cos(ang) + glm::cross(axis, top) * za::sin(ang);
        const float     r   = vrand::xorshiftRange(rng, 0.6f, 1.2f) * size;
        const glm::vec3 c   = p + dir * rad;
        splats.pushBack(
            woundSplat(c,
                       r,
                       dir,
                       axis,
                       vrand::xorshiftRange(rng, 1.3f, 2.2f),
                       rad * 0.9f + 0.5f,
                       0.1f,
                       vrand::xorshift01(rng) < 0.7f ? r * vrand::xorshiftRange(rng, 1.5f, 4.f) : 0.f,
                       paintBlood));
        mid += c;
    }
    if (splats.empty())
    {
        return;
    }
    if (vr_wounds_debug.value)
    {
        Con_Printf("wounds: %d bleeding marks on your %s\n",
                   static_cast<int>(splats.size()),
                   hand < 0 ? "arms"
                   : hand   ? "main arm"
                            : "off arm");
    }
    paintOnYou(splats, mid / static_cast<float>(splats.size()), 48.f, false);
}
} // namespace detail
namespace
{

// A wound of yours that bleeds: blood running over your arms too (and now and then a leg), more for a harder hit.
void hurtSpread(const Event& ev)
{
    if (!isBlood(ev.kind) || ev.kind == KindBurn || vr_gore_spread.value <= 0.f)
    {
        return;
    }
    const float want  = vr_gore_spread.value * za::clamp(static_cast<float>(ev.amount) / 15.f, 0.3f, 3.f) *
                        (ev.kind == KindShot ? 0.6f : 1.f);
    const int   whole = static_cast<int>(want);
    const int   n     = za::min(4, whole + (vrand::xorshift01(rng) < want - static_cast<float>(whole) ? 1 : 0));
    armMarks(-1, n, 1.f, 0.2f, false);
}

// Each tick (`amount` of it off): your gear under water washed, held or lying about (vr_gore_wash); in the rain, `rain`
// of it off.
void washGear(float amount, bool raining, float rain)
{
    for (int i = 0; i < maskCount(); i++)
    {
        Mask& m = masks[static_cast<za::SizeT>(i)];
        if (!m.gear || !m.ent || parkIndex(m.ent) >= 0 || vr_gametime - m.lastDrawn > 1.0)
        {
            continue;
        }
        glm::vec3 at = originOf(*m.ent);
        if (m.ent->model && m.ent->model->type == mod_brush) // (a box's origin is its corner: its middle)
        {
            float c[3];
            R_BModelCentre(const_cast<entity_t*>(m.ent), c);
            at = geom::vec(c);
        }
        float surface;
        if (waterSurface(at, 16.f, surface))
        {
            washUnder(i, const_cast<entity_t*>(m.ent), surface, amount);
            if (surface <= at.z + 16.f) // (not under more of it)
            {
                bloodInWater(m, glm::vec3{at.x, at.y, surface}); // (a bloody prop afloat, a weapon dropped in)
            }
        }
        if (raining && rain > 0.f && m.rainLeft > 0.f && rainmap::rainsAt(at + glm::vec3{0.f, 0.f, 4.f}))
        {
            washRain(i, const_cast<entity_t*>(m.ent), rain);
        }
    }
}

// Mask `layer`'s blood: texels with any, and their blood summed.
} // namespace
namespace detail
{
void maskBlood(int layer, int& count, double& sum, int region)
{
    const Mask&      m = masks[static_cast<za::SizeT>(region >= 0 ? region : layer)];
    za::Vector<byte> rgba(static_cast<za::SizeT>(m.w) * static_cast<za::SizeT>(m.h) * 4);
    GLint            previous = 0;
    glGetIntegerv(GL_READ_FRAMEBUFFER_BINDING, &previous);
    GL_BindFramebufferFunc(GL_READ_FRAMEBUFFER, fbo);
    attach(GL_READ_FRAMEBUFFER, layer);
    glReadPixels(0, 0, m.w, m.h, GL_RGBA, GL_UNSIGNED_BYTE, rgba.data());
    GL_BindFramebufferFunc(GL_READ_FRAMEBUFFER, static_cast<GLuint>(previous));
    count = 0;
    sum   = 0.0;
    for (za::SizeT p = 0; p < rgba.size(); p += 4)
    {
        count += rgba[p] > 0 ? 1 : 0;
        sum += rgba[p] / 255.0;
    }
}
} // namespace detail
namespace
{

// ----------------------------------------------------------------------------
// Over time: drying, cooling, healing; the masks of entities gone freed.

void steps(float dt)
{
    // Drying: 1/255 of the wetness a step (dryTime from soaked); embers cooling; the player's heal.
    const int n = za::max(1, static_cast<int>(dt / tick + 0.5f));
    forEachSeatBlood([dt](SeatBlood& b)
    {
        for (float& left : b.handWetLeft)
        {
            left = za::max(0.f, left - dt);
        }
    });
    for (int i = 0; i < maskCount(); i++)
    {
        Mask& m = masks[static_cast<za::SizeT>(i)];
        if (!m.ent)
        {
            continue;
        }
        glm::vec4 take{0.f};
        if (m.wetLeft > 0.f)
        {
            take.b = static_cast<float>(n) * tick / dryTime();
            m.wetLeft -= dt;
        }
        if (m.hotLeft > 0.f)
        {
            take.a = static_cast<float>(n) * tick / coolTime;
            m.hotLeft -= dt;
        }
        if (m.heal > 0.f)
        {
            const float h = za::min(m.heal, healRate * static_cast<float>(n));
            take.r = take.g = h;
            m.heal -= h;
        }
        if (take != glm::vec4{0.f} && m.view && !allAtOnce())
        {
            m.owed[0] += take;
            if (isSided(i))
                m.owed[1] += take;
        }
        else if (take != glm::vec4{0.f})
        {
            subtract(i, take, true); // (healing: your own wounds', not the blood on you that isn't yours)
        }
    }
}

// Your own body's and hands' masks, one layer a frame: a waiting burn's paint, else what drying, cooling and healing
// owe one (steps). All four layers in the step's frame were a spike of the Quest's GPU, ten times a second while burning.
void ownFrame()
{
    flushPaints();
    // Alternate burns with decay under sustained load. Keep the existing backlog bound.
    auto& w = woundsScratch;
    if (w.later.empty() || w.burnLast)
    {
        const int count = 2 * maskCount();
        for (int step = 0; step < count; ++step)
        {
            const int pos = (w.nextOwn + step) % count;
            const int i = pos / 2, k = pos % 2;
            Mask&     m = masks[static_cast<za::SizeT>(i)];
            if (!m.ent || !m.view || m.owed[k] == glm::vec4{0.f})
                continue;
            int in[2], side[2];
            if (k >= layersOf(i, in, side))
                continue;
            const glm::vec4 take = m.owed[k];
            m.owed[k]            = glm::vec4{0.f};
            w.nextOwn            = (pos + 1) % count;
            w.burnLast           = false;
            subtract(i, take, true, k);
            while (w.later.size() > 12)
                drawLaterAt(0);
            return;
        }
    }
    if (!w.later.empty())
    {
        do
        {
            drawLaterAt(0);
        } while (w.later.size() > 12);
        w.burnLast = true;
    }
}

void checkEntities()
{
    for (int i = 0; i < maskCount(); i++)
    {
        Mask& m = masks[static_cast<za::SizeT>(i)];
        if (!m.ent || m.view || m.weapon)
        {
            continue; // (a weapon's: on what shows its weapon, gearFrame; drawn where its model is)
        }
        const auto* e = const_cast<entity_t*>(m.ent);
        if (sameLayout(m.model, e->model) || (m.gear && !e->model))
        {
            continue; // (your gear not drawn this frame: out of sight, or removed and taken: its clear says)
        }
        // Another model: its head flying off (the monster is its head now), or the slot taken by something else.
        const bool head = e->model && modelmeta::has(e->model, modelmeta::Trait::Head);
        const bool bled = vr_wounds.value && m.painted > -1e8;
        freeMask(i);
        // (splitsync: the seat whose client's entity it is, seats 2-4's too: its head bloodied in that seat's masks)
        for (int s = 0; s < MAX_SPLITSEATS && head && bled; s++)
        {
            const clientseat_t* n = s == 0 || seatDrawn(s) ? CL_SeatNetIfMade(s) : nullptr;
            if (n && n->entities && e >= n->entities && e < n->entities + n->max_edicts)
            {
                const seat::Scope in(seat::at(s));
                const int         num = static_cast<int>(e - cl_entities);
                if (num > 0 && num < cl.num_entities)
                {
                    bloodyHead(cl_entities[num], num);
                }
                break;
            }
        }
    }
}

// The player: healing takes the blood (and char) off; a respawn, all of it.
void playerState()
{
    const int  health    = cl.stats[STAT_HEALTH];
    const bool respawned = playerHealth <= 0 && playerHealth > -1000 && health > 0;
    const bool healed    = playerHealth > 0 && health > playerHealth;
    const float heal = health >= 100
                           ? 1.f
                           : static_cast<float>(health - playerHealth) / static_cast<float>(za::max(1, 100 - playerHealth));
    playerHealth = health;
    if (!respawned && !healed)
    {
        return;
    }
    forgetPlayerWounds(respawned ? 1.f : za::clamp(heal, 0.f, 1.f));
    if (respawned)
    {
        seatBlood().handWetLeft = {};
    }
    for (int i = 0; i < maskCount(); i++)
    {
        Mask& m = masks[static_cast<za::SizeT>(i)];
        if (!m.ent || !m.view)
        {
            continue;
        }
        if (respawned)
        {
            subtract(i, glm::vec4{1.f});
            m.wetLeft = m.hotLeft = m.heal = 0.f;
            m.owed[0] = m.owed[1] = glm::vec4{0.f};
        }
        else
        {
            m.heal = za::min(1.f, m.heal + heal);
        }
    }
}

// An option turned off: what it painted comes off every mask (turned on again, marks start afresh).
void optionsChanged()
{
    const bool on[3]{vr_wounds.value != 0.f, vr_wounds_burns.value != 0.f, vr_wounds_wet.value != 0.f};
    glm::vec4  take{0.f};
    if (chanOn[0] && !on[0])
    {
        take.r = 1.f;
    }
    if (chanOn[1] && !on[1])
    {
        take.g = take.a = 1.f;
    }
    if (chanOn[2] && !on[2])
    {
        take.b = 1.f;
    }
    za::copy(on, on + 3, chanOn);
    if (take == glm::vec4{0.f})
    {
        return;
    }
    for (int i = 0; i < maskCount(); i++)
    {
        if (masks[static_cast<za::SizeT>(i)].ent)
        {
            subtract(i, take);
        }
    }
}

} // namespace

int strikeTriangles(za::Span<const glm::vec3> tris, const glm::vec3& org, const glm::vec3& dir, glm::vec3& at, glm::vec3& normal)
{
    int tri = -1;
    return strikeTris(tris, org, dir, at, normal, tri) ? tri : -1;
}

bool dripPoint(const entity_t& e, int num, float below, glm::vec3& at, float& lowZ)
{
    Surface surf;
    if (num <= 0 || num >= cl.num_entities || !surfaceOf(e, num, surf))
    {
        return false;
    }
    const za::SizeT n = surf.tris.size() / 3;
    for (int tries = 0; tries < 10; tries++)
    {
        const za::SizeT k = za::min(n - 1, static_cast<za::SizeT>(vrand::xorshift01(rng) * static_cast<float>(n))) * 3;
        const glm::vec3 c = (surf.tris[k] + surf.tris[k + 1] + surf.tris[k + 2]) / 3.f;
        const glm::vec3 nrm = outward(surf.tris[k], surf.tris[k + 1], surf.tris[k + 2]);
        if (c.z < below && nrm.z < 0.3f)
        {
            at   = c + nrm * 0.6f;
            lowZ = surf.lo.z;
            return true;
        }
    }
    return false;
}

void dummyReset_f()
{
    const int found = qvr::localpose::host().wounds.visitDummies(cl_max_edicts,
                                                                 [](int i)
    {
        dents::forget(&cl_entities[i]);
        bloodstream::forget(i, true);
        if (enabled() && events.size() < 512) // its painted wounds too (as if removed)
        {
            Event ev;
            ev.num  = i;
            ev.kind = KindClear;
            events.pushBack(ev);
        }
    });
    if (found < 0)
    {
        Con_Printf("vr_dummy_gore_reset: not hosting a game\n");
        return;
    }
    Con_Printf("vr_dummy_gore_reset: %d training %s cleared (dents, blood streams, wounds)\n",
               found,
               found == 1 ? "dummy" : "dummies");
}

void burst(const float org[3], float size)
{
    if (!enabled() || size <= 0.f)
    {
        return;
    }
    // A gibbed monster (2), a gib (1 or more), a small gib's puff (0.35): farther and more for a bigger one; what lies
    // right at a big one soaked (its drops: they come a moment later, so it lingers a second).
    const float soak = size >= 1.5f ? 1.5f : size >= 1.f ? 0.75f : 0.f;
    splashAt(geom::vec(org),
             32.f + 28.f * za::min(size, 3.f),
             za::min(0.3f * size, 0.9f),
             soak * vr_gore_gear_drops.value,
             20.f + 8.f * za::min(size, 3.f),
             size >= 1.f ? 1.0 : 0.2);
}

void parseWeaponGone()
{
    Event ev;
    ev.num = MSG_ReadLong();
    attach::forgetUid(ev.num); // (its attachment too: vr_attach.cpp)
    ev.kind = KindWeaponGone;
    if (vr_wounds_debug.value >= 2)
    {
        Con_Printf("wounds: received weapon #%d gone\n", ev.num);
    }
    if (enabled() && events.size() < 1024) // (past a full frame's wounds: never lost to them)
    {
        events.pushBack(ev);
    }
}

namespace
{
// The other players' copies' wounds forgotten (syncfix5) when he lives again (his copy drawn living after his dead
// body) or his place on the scoreboard is empty (he left).
void copyLivesIn()
{
    for (int p = 1; p <= MAX_SCOREBOARD; p++)
    {
        CopyWounds& cw = copyOf(p);
        if (!cw.painted)
        {
            continue;
        }
        entity_t*  now[3]{};
        bool       doll     = false;
        const bool drawnNow = mpavatar::woundTargets(p, now, doll);
        const bool left     = p > cl.maxclients || !cl.scores[p - 1].name[0];
        // (splitsync: a seat 2-4's own body, painted as a copy is: its wounds gone as its player lives again)
        const int  s        = za::clamp(CL_SeatIndex(), 0, MAX_SPLITSEATS - 1);
        const bool ownAgain = s > 0 && p == cl.viewentity && seatHealth[s] <= 0 && cl.stats[STAT_HEALTH] > 0;
        if (left || ownAgain || (drawnNow && cw.doll && !doll))
        {
            for (entity_t* e : cw.ents)
            {
                if (const auto it = e ? maskOf.find(e) : maskOf.end(); it != maskOf.end())
                {
                    freeMask(it->second);
                }
            }
            if (vr_wounds_debug.value)
            {
                Con_Printf("wounds: player %d's copy's wounds forgotten (%s)\n", p, left ? "he left" : "he lives again");
            }
            if (s == 0)
            {
                playergore::forgetOther(p); // (his drips too: seat 1's, the gore's memories are shared)
            }
            cw = CopyWounds{};
            continue;
        }
        cw.doll = drawnNow ? doll : cw.doll;
    }
}

// Each drawn seat's (splitsync): seat 1's here, the others' in their own client.
void copyLives()
{
    copyLivesIn();
    for (int s = 1; s < MAX_SPLITSEATS; s++)
    {
        if (seatDrawn(s))
        {
            const seat::Scope in(seat::at(s));
            copyLivesIn();
            // The other local bodies use CopyWounds. Heal their own masks by
            // the same share as the primary player's, leaving other players alone.
            const auto& player = CL_SeatNetIfMade(s)->cstate;
            const int   hp     = player.stats[STAT_HEALTH];
            if (seatHealth[s] <= 0 && hp > 0) // (respawned: dry, as seat 1's player: playerState)
            {
                seatBlood().handWetLeft = {};
            }
            if (seatHealth[s] > 0 && hp > seatHealth[s] && player.viewentity > 0 && player.viewentity <= MAX_SCOREBOARD)
            {
                const float heal = hp >= 100
                                       ? 1.f
                                       : static_cast<float>(hp - seatHealth[s]) / static_cast<float>(100 - seatHealth[s]);
                for (auto* e : copyOf(player.viewentity).ents)
                    if (const auto it = e ? maskOf.find(e) : maskOf.end(); it != maskOf.end())
                    {
                        auto& m = masks[static_cast<za::SizeT>(it->second)];
                        m.heal  = za::min(1.f, m.heal + heal);
                    }
            }
            seatHealth[s] = hp;
        }
    }
}
} // namespace

void frame(const WorldStep&)
{
    if (!enabled() || !glprogs.woundpaint[0])
    {
        if (array)
        {
            releaseTexture();
        }
        events.clear();
        clearQueue();
        chanOn[0]    = vr_wounds.value != 0.f;
        chanOn[1]    = vr_wounds_burns.value != 0.f;
        chanOn[2]    = vr_wounds_wet.value != 0.f;
        playerHealth = cl.stats[STAT_HEALTH];
        return;
    }
    QVR_GPU_PROFILE("wounds");
    const auto t0 = Sys_DoubleTime();
    if (!ensureTexture())
    {
        return;
    }
    optionsChanged();
    clearSeatBlood(false);
    {
        QVR_PROFILE("wounds entities"); // (questspikes: the parts timed apart, for the hitch log)
        gearFrame();                    // (before checkEntities: a hand's weapon let go keeps its blood)
        payOwedBlood();                 // (a blade that stayed in: the blood of the blow that put it there)
        checkEntities();
    }
    {
        QVR_PROFILE("wounds copies");
        copyLives();
        playerState();
    }
    const auto t1       = Sys_DoubleTime();
    int        received = 0;
    {
        QVR_PROFILE("wounds paint");
        enqueue(); // (vr_wounds_budget: a burst's spread over the next frames, each in its body's frame)
        received = paintQueue();
    }
    const double now = cl.time;
    {
        QVR_PROFILE("wounds splashes");
        splashFrame();
        gibHands(now);
        gibContacts(now);
        for (int s = 1; s < MAX_SPLITSEATS; s++)
        {
            if (seatDrawn(s)) // (sysseat: the gibs flying into each seat's own player, in his masks)
            {
                const seat::Scope in(seat::at(s));
                otherSeatNow = true;
                gibContacts(cl.time);
                otherSeatNow = false;
            }
        }
        reopen(now);
    }
    const auto t2 = Sys_DoubleTime();

    if (lastTick < 0.0 || now < lastTick || now - lastTick > 5.0)
    {
        lastTick = now;
    }
    QVR_PROFILE("wounds steps");
    if (now - lastTick >= tick)
    {
        const float dt = static_cast<float>(now - lastTick);
        steps(dt);
        wash(za::max(1, static_cast<int>(dt / tick + 0.5f)));
        lastTick = now;
    }
    detail::rainTestFrame();
    ownFrame();
    end(); // (the water dripping off what is wet: vr_drips.cpp, its own frame)
    lastPaintMs = static_cast<float>((Sys_DoubleTime() - t0) * 1000.0);
    if (lastPaintMs > 4.f)
    {
        Con_DPrintf("wounds: a slow frame, %.1f ms (%.1f before the %d wounds, %.1f painting them)%c",
                    static_cast<double>(lastPaintMs),
                    (t1 - t0) * 1000.0,
                    static_cast<int>(received),
                    (t2 - t1) * 1000.0,
                    10);
    }
}

void seatBloodCounts(const int s, int& spatters, int& gibHits)
{
    spatters = gibHits = 0;
    if (s >= 0 && s < seat::maxSeats && seat::at(s).parts[static_cast<int>(seat::Part::WoundsSeat)])
    {
        const SeatBlood& b = seat::part<SeatBlood>(seat::at(s), seat::Part::WoundsSeat);
        spatters           = b.spatters;
        gibHits            = b.gibHits;
    }
}

void clear()
{
    for (auto& bySeat : copyWounds)
    {
        for (CopyWounds& cw : bySeat)
        {
            cw = CopyWounds{};
        }
    }
    for (int& h : seatHealth)
    {
        h = 0;
    }
    dents::clear(); // the flesh dents too (vr_dents.cpp)
    for (int i = 0; i < maskCount(); i++)
    {
        masks[static_cast<za::SizeT>(i)] = Mask{};
    }
    maskOf.clear();
    woundsScratch.later.clear();
    woundsScratch.nextOwn  = 0;
    woundsScratch.burnLast = false;
    resetGear();
    events.clear();
    clearQueue();
    lastTick     = -1.0;
    playerHealth = -1000;
    playerWounds.clear();
    heldGib[0] = heldGib[1] = 0;
    forEachSeatBlood([](SeatBlood& b) { b.handWetLeft = {}; });
    lastWash.forget();
    reopenPending            = false;
    seatBlood().washedByRain = false;
    reopenStart              = -1.0;
    reopened                 = 0;
    reopenSmears             = 0;
}

namespace
{
// Forgotten when the client's state is cleared (vr_mem.hpp's resets): the wounds, with the dents.
mem::Reset woundsClientStateReset{"wounds", mem::ResetEvent::ClientWorld, mem::ResetPhase::State, &clear};
// Reset just the signing-on view. The shared effect pools survive a pad joining.
static mem::Reset woundsViewReset{"wounds view",
                                  mem::ResetEvent::ClientState,
                                  mem::ResetPhase::State,
                                  [](const SeatCtx& ctx)
{
    const int i = ctx.index();
    for (CopyWounds& cw : copyWounds[i])
        cw = CopyWounds{};
    seatHealth[i]                = 0;
    seatBlood(ctx.mutableSeat()) = SeatBlood{};
}}; // seat-shared: registration

} // namespace

int liveCount()
{
    return static_cast<int>(maskOf.size());
}

bool bloody(const entity_t* e)
{
    return e && maskOf.find(e) != maskOf.end();
}

namespace
{
Surface palmSurface; // (palmTouch's: a thing's triangles as drawn)

// The line `from` + `dir` * t, t in `lo`..`hi`, into brush entity `e`'s box (its model's bounds, as drawn: turned and
// moved with it): t and the outward normal of the face it enters by.
[[nodiscard]] bool lineIntoBox(entity_t& e, const glm::vec3& from, const glm::vec3& dir, float lo, float hi, float& t, glm::vec3& normal)
{
    float mat[16];
    VR_BModelMatrix(&e, mat);
    const glm::mat4 toWorld = glm::make_mat4(mat);
    const glm::mat4 toModel = glm::inverse(toWorld);
    const glm::vec3 a{toModel * glm::vec4{from, 1.f}};
    const glm::vec3 d{toModel * glm::vec4{dir, 0.f}};
    const glm::vec3 mins{e.model->mins[0], e.model->mins[1], e.model->mins[2]};
    const glm::vec3 maxs{e.model->maxs[0], e.model->maxs[1], e.model->maxs[2]};
    float           enter = lo, leave = hi;
    int             axis = -1;
    float           side = 0.f;
    for (int i = 0; i < 3; i++)
    {
        if (za::fabs(d[i]) < 1e-6f)
        {
            if (a[i] < mins[i] - 0.01f || a[i] > maxs[i] + 0.01f)
            {
                return false;
            }
            continue;
        }
        float t0 = (mins[i] - a[i]) / d[i], t1 = (maxs[i] - a[i]) / d[i];
        float s = -1.f; // (entering by the min face: its normal -axis)
        if (t0 > t1)
        {
            const float k = t0;
            t0            = t1;
            t1            = k;
            s             = 1.f;
        }
        if (t0 > enter)
        {
            enter = t0;
            axis  = i;
            side  = s;
        }
        leave = za::min(leave, t1);
        if (enter > leave)
        {
            return false;
        }
    }
    if (axis < 0)
    {
        return false; // (from inside it)
    }
    glm::vec3 n{0.f};
    n[axis] = side;
    normal  = glm::normalize(glm::vec3{toWorld * glm::vec4{n, 0.f}});
    t       = enter;
    return true;
}

// Blood painted on `e` (its mask, made if need be: a thing's, kept as gear is) at `at`, a palm's print `radius` units
// round, `strength` 0..1; its weapon's (`weapon`, 0 none) wherever it goes.
bool paintPalm(entity_t* e, int weapon, const glm::vec3& at, float radius, float strength)
{
    wearWeaponMask(e, weapon);
    const int layer = acquire(e, false, true, true);
    if (layer < 0)
    {
        return false;
    }
    masks[static_cast<za::SizeT>(layer)].gear = true;
    if (weapon)
    {
        bindWeapon(layer, weapon);
    }
    const float       s = za::clamp(strength, 0.f, 1.f);
    SplatList splats;
    splats.pushBack(spatterSplat(at, radius * 1.4f, radius * (0.35f + 0.4f * s), radius, 0.35f + 0.5f * s, 0.8f));
    paint(layer, e, splats);
    return true;
}

// The blood a blow owes the blade that stayed in (spatterFrom's OwedBlood): its weapon shown as a world entity (the
// stuck blade, its id the hand's before) while the hand no longer holds it takes it on the part that went in, from the
// wound along the blow, owedDepth units. Given up after owedFor seconds (the blade came back out, or never stayed in).
void payOwedBlood()
{
    for (OwedBlood& o : owedBlood)
    {
        if (!o.weapon)
        {
            continue;
        }
        if (cl.time > o.until)
        {
            if (vr_wounds_debug.value)
            {
                Con_Printf("wounds: weapon #%d's blow blood: no blade stayed in\n", o.weapon);
            }
            o.weapon = 0;
            continue;
        }
        for (int num = cl.maxclients + 1; num < cl.num_entities; num++)
        {
            entity_t& e = cl_entities[num];
            if (entityWeapon(num) != o.weapon || !e.model || e.model->type != mod_alias || e.msgtime < cl.mtime[0] - 0.001)
            {
                continue;
            }
            const float strength = za::clamp(0.3f + 0.25f * o.k, 0.3f, 1.f);
            int         painted  = 0;
            // NOLINTNEXTLINE(bugprone-float-loop-counter,clang-analyzer-security.FloatLoopCounter): sampling by a tuned step: a last-sample drift is harmless
            for (float s = 0.f; s <= owedDepth; s += owedStep)
            {
                painted += paintPalm(&e, o.weapon, o.at + o.dir * s, owedRadius, strength) ? 1 : 0;
            }
            if (vr_wounds_debug.value)
            {
                Con_Printf("wounds: weapon #%d's blow blood on the part that went in (entity %d, %s): %d of %d spots\n",
                           o.weapon,
                           num,
                           e.model->name,
                           painted,
                           static_cast<int>(owedDepth / owedStep) + 1);
            }
            o.weapon = 0;
            break;
        }
    }
}
} // namespace

int palmTouch(const glm::vec3& from, const glm::vec3& dir, float reach, glm::vec3& at, glm::vec3& normal)
{
    if (!enabled() || !vr_gore_gear.value || !vr_handprint_props.value)
    {
        return 0;
    }
    int   best      = 0;
    float bestAlong = reach;
    for (int num = cl.maxclients + 1; num < cl.num_entities; num++)
    {
        if (!liesAbout(num)) // (not what a hand carries: gripPrint's)
        {
            continue;
        }
        entity_t& e = cl_entities[num];
        if (!e.model || entityWeapon(num) != 0 || isGib(num))
        {
            continue;
        }
        const float r = za::max(modelRadius(e.model), 4.f);
        if (glm::distance(thingCentre(e), from) > r + reach + 4.f)
        {
            continue;
        }
        if (vr_bloodprints_debug.value >= 2.f)
        {
            Con_Printf("wounds: palm near entity %d (%s), %.1f units\n",
                       num,
                       e.model->name,
                       static_cast<double>(glm::distance(thingCentre(e), from)));
        }
        constexpr float lo = 0.f;
        glm::vec3       p, n;
        float           along;
        if (e.model->type == mod_brush)
        {
            if (!lineIntoBox(e, from, dir, lo, bestAlong, along, n))
            {
                continue;
            }
            p = from + dir * along;
        }
        else
        {
            if (e.model->type != mod_alias || !surfaceOf(e, num, palmSurface) || !strike(palmSurface, from, dir, p, n))
            {
                if (vr_bloodprints_debug.value >= 2.f)
                {
                    Con_Printf("wounds: palm on %d: no triangles struck (%d drawn)\n",
                               num,
                               static_cast<int>(palmSurface.tris.size() / 3));
                }
                continue;
            }
            along               = glm::dot(p - from, dir);
            const glm::vec3 off = p - from - dir * along;
            if (vr_bloodprints_debug.value >= 2.f)
            {
                Con_Printf("wounds: palm on %d: struck at %.1f along, %.1f off the line, facing %.2f\n",
                           num,
                           static_cast<double>(along),
                           static_cast<double>(glm::length(off)),
                           static_cast<double>(glm::dot(n, dir)));
            }
            if (along < lo || along > bestAlong || glm::dot(off, off) > 16.f)
            {
                continue;
            }
        }
        if (glm::dot(n, dir) > -0.3f)
        {
            continue; // (not facing the palm)
        }
        best      = num;
        bestAlong = along;
        at        = p;
        normal    = n;
    }
    return best;
}

bool handprintOn(int num, const glm::vec3& at, float radius, float strength)
{
    if (num <= 0 || num >= cl.num_entities || !cl_entities[num].model)
    {
        return false;
    }
    const bool painted = paintPalm(&cl_entities[num], 0, at, radius, strength);
    if (vr_wounds_debug.value || vr_bloodprints_debug.value)
    {
        Con_Printf("wounds: a bloody palm on entity %d (%s) at %.1f %.1f %.1f, %.1f units, strength %.2f: %s\n",
                   num,
                   cl_entities[num].model->name,
                   at.x,
                   at.y,
                   at.z,
                   static_cast<double>(radius),
                   static_cast<double>(strength),
                   painted ? "painted" : "no mask");
    }
    return painted;
}

bool gripPrint(int hand, const glm::vec3& at, float radius, float strength)
{
    if (hand < 0 || hand > 1 || !enabled() || !vr_gore_gear.value || !vr_handprint_gear.value)
    {
        return false;
    }
    entity_t* g = gearOf(hand);
    if (!g || !g->model)
    {
        return false;
    }
    const view::ViewEntity* ve      = view::heldWeapon(hand);
    const int               weapon  = ve && &ve->ent == g ? heldWeaponId(hand) : 0;
    const bool              painted = paintPalm(g, weapon, at, radius, strength);
    if (vr_bloodprints_debug.value)
    {
        Con_Printf("wounds: hand %d's grip on %s (weapon #%d) at %.1f %.1f %.1f, %.1f units, strength %.2f: %s\n",
                   hand,
                   g->model->name,
                   weapon,
                   at.x,
                   at.y,
                   at.z,
                   static_cast<double>(radius),
                   static_cast<double>(strength),
                   painted ? "painted" : "no mask");
    }
    return painted;
}

} // namespace qvr::wounds

namespace qvr::wounds
{
namespace
{

// vr_wounds_debug 4: each alias entity drawn that shows a bloody weapon (a hand's, a holster's, a prop's, or a part drawn
// in its place), once a frame, with its blood or without: "wounds: drawn <model> frame F: weapon #W blood L|none".
int                         drawnLogFrame = -1;
za::Vector<const entity_t*> drawnLogged;

void logDrawn(const entity_t* e, const entity_t* key, int layer)
{
    if (vr_wounds_debug.value < 4.f || !e->model || maskOfWeapon.empty())
    {
        return;
    }
    int       weapon   = layer >= 0 ? masks[static_cast<za::SizeT>(layer)].weapon : 0;
    bool      isWeapon = false;
    const int hand     = weapon ? -1 : view::handOf(key, isWeapon);
    weapon             = hand >= 0 && isWeapon ? handWeapon(hand) : weapon;
    if (!weapon && inWorld(key))
    {
        weapon = entityWeapon(static_cast<int>(key - cl_entities));
    }
    for (int stat = 0; stat < protocol::numHolsters && !weapon; stat++)
    {
        weapon = key == view::holsteredWeapon(stat) ? cl.stats[protocol::STAT_QVR_HOLSTERWEAPONUID0 + stat] : 0;
    }
    // (A part drawn in a gun's place not taken for its gun: "progs/vr_<part>_on_<gun>.mdl", polish_weapons.py
    // SPLIT_OUTPUTS: listed too; not the magazines and their wells, drawn with the gun, their skins their own.)
    const bool part = !weapon && ZA_STRSTR(e->model->name, "_on_v_") != nullptr && !ZA_STRSTR(e->model->name, "/vr_mag");
    if (!part && (!weapon || maskOfWeapon.find(weapon) == maskOfWeapon.end()))
    {
        return; // (not a weapon with blood on it)
    }
    if (drawnLogFrame != host_framecount)
    {
        drawnLogFrame = host_framecount;
        drawnLogged.clear();
    }
    for (const entity_t* x : drawnLogged)
    {
        if (x == e)
        {
            return;
        }
    }
    drawnLogged.pushBack(e);
    if (layer >= 0)
    {
        Con_Printf("wounds: drawn %s frame %d: weapon #%d blood %d\n", e->model->name, e->frame, weapon, layer);
    }
    else
    {
        Con_Printf("wounds: drawn %s frame %d: weapon #%d blood none\n", e->model->name, e->frame, weapon);
    }
}

// The mask entity `e` draws (its own, or the gun's it is a part of: `key`), or -1.
int aliasMask(const entity_t* e, const entity_t*& key, const entity_t*& gun)
{
    // A part drawn in a gun's place (the open super shotgun's, the auto pump's, the gun it morphs out of): the gun's blood.
    gun = maskOf.empty() ? nullptr : view::gunPartSource(e);
    key = gun ? gun : e;
    if (const int shared = gun ? -1 : sharedMask(key); shared >= 0)
    {
        return shared; // (splitfix3: a local player's copy, drawn with his own seat's masks)
    }
    const auto it = maskOf.find(key);
    if (it == maskOf.end())
    {
        return -1;
    }
    const Mask& m = masks[static_cast<za::SizeT>(it->second)];
    return sameLayout(m.model, key->model) && (!gun || readsAsGun(e, gun)) ? it->second : -1;
}

// How wet the rain has the player whose drawn copy (body, hands, held weapon) `e` is: drips looks at his entity.
float copyWet(const entity_t* e)
{
    int side = 0;
    if (const int owner = mpavatar::weaponOwner(e, side); owner > 0)
    {
        return drips::wetOf(&cl_entities[owner]);
    }
    for (int i = 1; i <= cl.maxclients; i++)
    {
        entity_t* copy[3]{};
        bool      doll = false;
        if (i != cl.viewentity && mpavatar::woundTargets(i, copy, doll) && (e == copy[0] || e == copy[1] || e == copy[2]))
        {
            return drips::wetOf(&cl_entities[i]);
        }
    }
    return 0.f;
}

// The wet coat on `e` (vr_wounds_wet_coat; the alias shader's GloveShell.zw): its strength, from soaked (1, times the
// cvar) to dry (0), lingering a while before it fades; `whole` when it covers all of `e` (a weapon in a hand that went
// under the surface), else only where its mask is wet (under the waterline it was in).
float wetCoat(const entity_t* e, bool& whole)
{
    whole                = false;
    const float strength = vr_wounds_wet.value ? za::clamp(vr_wounds_wet_coat.value, 0.f, 2.f) : 0.f;
    if (strength <= 0.f)
    {
        return 0.f;
    }
    const auto curve = [&](float left)
    { return strength * glm::smoothstep(0.f, 0.75f, za::clamp(left / dryTime(), 0.f, 1.f)); };
    const entity_t* part   = view::gunPartSource(e);
    bool            weapon = false;
    const int       hand   = view::handOf(part ? part : e, weapon);
    // The shine follows the wetness drips keeps (a load restores that: no state of its own): the seconds of drying it stands for.
    const float wetE   = drips::wetOf(e); // (a scan of drips' wet things: once)
    float       wetNow = wetE > 0.f ? wetE : drips::wetOf(part);
    if (wetNow <= 0.f && cl.maxclients > 1 && weather::raining())
    {
        wetNow = copyWet(e); // (another player's copy: as wet as he is)
    }
    const float dripLeft = wetNow * dryTime();
    if (hand >= 0 && weapon)
    {
        whole = true;
        return curve(za::max(seatBlood().handWetLeft[toHand(hand)], dripLeft));
    }
    for (const Hand h : bothHands) // a prop carried in a wet hand
    {
        if (const float left = seatBlood().handWetLeft[h]; e == gearOf(h) && (left > 0.f || dripLeft > 0.f))
        {
            whole = true;
            return curve(za::max(left, dripLeft));
        }
    }
    const entity_t* key      = e;
    const entity_t* gun      = nullptr;
    const int       layer    = maskOf.empty() ? -1 : aliasMask(e, key, gun);
    const float     maskLeft = layer >= 0 ? masks[static_cast<za::SizeT>(layer)].wetLeft : 0.f;
    if (maskLeft > 0.f)
    {
        return curve(za::max(maskLeft, dripLeft)); // (where its mask is wet)
    }
    whole = dripLeft > 0.f; // wet by drips alone (no wet mask: a loaded game's): all of it
    return curve(dripLeft);
}

} // namespace

void detail::wetInfo()
{
    entity_t* own[3]{};
    view::woundTargets(own);
    bool       whole  = false;
    const auto coatOf = [&](const entity_t* e) { return e ? wetCoat(e, whole) : -1.f; };
    Con_Printf("wet: coat body %.3f hands %.3f %.3f, their weapons %.3f %.3f (%.1f %.1f s left)\n",
               coatOf(own[0]),
               coatOf(own[1]),
               coatOf(own[2]),
               coatOf(gearOf(0)),
               coatOf(gearOf(1)),
               static_cast<double>(seatBlood().handWetLeft[HAND_OFF]),
               static_cast<double>(seatBlood().handWetLeft[HAND_MAIN]));
}

int shownMask(const entity_t* e)
{
    const entity_t* key = e;
    const entity_t* gun = nullptr;
    return e && array && !maskOf.empty() ? aliasMask(e, key, gun) : -1;
}

bool shownBlood(const entity_t* e, za::Vector<unsigned char>& out, int& w, int& h, int& layer)
{
    layer = shownMask(e);
    if (layer < 0)
    {
        return false;
    }
    const Mask& m = masks[static_cast<za::SizeT>(layer)];
    w             = m.w;
    h             = m.h;
    out.clear();
    out.resize(static_cast<za::SizeT>(w) * static_cast<za::SizeT>(h), 0);
    za::Vector<unsigned char> rgba(out.size() * 4, 0);
    int                       in[2], side[2];
    const int                 n        = layersOf(layer, in, side);
    GLint                     previous = 0;
    glGetIntegerv(GL_READ_FRAMEBUFFER_BINDING, &previous);
    GL_BindFramebufferFunc(GL_READ_FRAMEBUFFER, fbo);
    for (int k = 0; k < n; k++)
    {
        attach(GL_READ_FRAMEBUFFER, in[k]);
        glReadPixels(0, 0, w, h, GL_RGBA, GL_UNSIGNED_BYTE, rgba.data());
        for (za::SizeT p = 0; p < out.size(); p++)
        {
            out[p] = za::max(out[p], za::max(rgba[p * 4], rgba[p * 4 + 1]));
        }
    }
    GL_BindFramebufferFunc(GL_READ_FRAMEBUFFER, static_cast<GLuint>(previous));
    return true;
}

namespace
{
// seat-shared: a test's probe of every seat's own drawn body and hands, indexed by seat
struct OwnDrawn
{
    int  layer[MAX_SPLITSEATS][3];
    bool on; // noted at all: since a test cleared it (clearOwnDrawn), not for every model drawn in play
} ownDrawnProbe = {{{-2, -2, -2}, {-2, -2, -2}, {-2, -2, -2}, {-2, -2, -2}}, false};

void noteOwnDrawn(const entity_t* e, int layer)
{
    if (!ownDrawnProbe.on)
    {
        return;
    }
    entity_t* own[3]{};
    view::woundTargets(own);
    const int s = za::clamp(CL_SeatIndex(), 0, MAX_SPLITSEATS - 1);
    for (int i = 0; i < 3; i++)
    {
        if (own[i] == e)
        {
            ownDrawnProbe.layer[s][i] = za::max(ownDrawnProbe.layer[s][i], layer);
        }
    }
}
} // namespace

void clearOwnDrawn()
{
    ownDrawnProbe.on = true;
    for (auto& seatLayers : ownDrawnProbe.layer)
    {
        for (int& l : seatLayers)
        {
            l = -2;
        }
    }
}

int ownDrawn(int seat, int part)
{
    return ownDrawnProbe.layer[za::clamp(seat, 0, MAX_SPLITSEATS - 1)][za::clamp(part, 0, 2)];
}

} // namespace qvr::wounds

extern "C" void VR_AliasWound(const entity_t* e, float out[4], float side[4])
{
    using namespace qvr::wounds;
    out[0] = out[1] = out[2] = out[3] = 0.f;
    side[0] = side[1] = side[2] = 0.f;
    side[3]                     = za::clamp(qvr::vr_wounds_blood_alpha.value, 0.f, 1.f);
    if (!array)
    {
        return;
    }
    const entity_t* key   = e;
    const entity_t* gun   = nullptr;
    const int       layer = aliasMask(e, key, gun);
    logDrawn(e, key, layer);
    noteOwnDrawn(e, layer);
    if (layer < 0)
    {
        return;
    }
    Mask& m     = masks[static_cast<za::SizeT>(layer)];
    m.lastDrawn = vr_gametime;
    out[0]      = isFine(layer) ? -static_cast<float>(layerIn(layer) + 1) : static_cast<float>(layer + 1);
    out[1]      = static_cast<float>(m.w);
    out[2] = gun ? static_cast<float>(za::lround(static_cast<float>(m.h) * partRows(e, gun))) : static_cast<float>(m.h);
    out[3] = static_cast<float>(za::fmod(cl.time, 1000.0));
    if (isSided(layer))
    {
        side[0] = m.sides[0];
        side[1] = m.sides[1];
    }
    if (!isFine(layer) && m.otherSlot >= 0 && bloodArray)
    {
        side[2] = -static_cast<float>(m.otherSlot + 1); // (chunky, yours: the blood on it not yours, its bloodArray layer)
    }
}

extern "C" void VR_AliasWetCoat(const entity_t* e, float out[2])
{
    bool whole = false;
    out[0]     = qvr::wounds::wetCoat(e, whole);
    out[1]     = whole && out[0] > 0.f ? 1.f : 0.f;
    // A brain chunk (make_brains.py) is wet of its own, all over (vr_smallgibs_brains_gloss): w 2, the sheen without
    // the coat's darkening or its film over the bumps (the folds' relief stays), and a warm rim (the light through it).
    const float gloss = za::clamp(qvr::vr_smallgibs_brains_gloss.value, 0.f, 2.f);
    if (gloss > 0.f && e && e->model && ZA_STRNCMP(e->model->name, "progs/gib_brain", 15) == 0)
    {
        out[0] = za::max(out[0], gloss);
        out[1] = 2.f;
    }
}

extern "C" void VR_BrushWound(const entity_t* e, float wound[4], float box[4])
{
    using namespace qvr::wounds;
    wound[0] = wound[1] = wound[2] = wound[3] = 0.f;
    box[0] = box[1] = box[2] = box[3] = 0.f;
    if (!array || maskOf.empty())
    {
        return;
    }
    const auto it = maskOf.find(e);
    if (it == maskOf.end() || isFine(it->second))
    {
        return;
    }
    Mask&           m     = masks[static_cast<za::SizeT>(it->second)];
    const qmodel_t* model = e->model;
    if (m.model != model || !model || model->type != mod_brush)
    {
        return;
    }
    m.lastDrawn = vr_gametime;
    float side  = 0.f;
    for (int i = 0; i < 3; i++)
    {
        box[i] = 0.5f * (model->mins[i] + model->maxs[i]);
        side   = za::max(side, model->maxs[i] - model->mins[i]);
    }
    box[3]   = side > 0.f ? 1.f / side : 0.f;
    wound[0] = static_cast<float>(it->second + 1);
    wound[1] = static_cast<float>(m.w);
    wound[2] = static_cast<float>(m.h);
    wound[3] = za::clamp(qvr::vr_wounds_blood_alpha.value, 0.f, 1.f);
}

extern "C" void VR_AliasWoundPaintSide(const entity_t* e, int side, float out[4])
{
    using namespace qvr::wounds;
    out[0] = out[1] = 0.f;
    out[2]          = side >= 0 ? static_cast<float>(side + 1) : 0.f;
    out[3]          = 1.f;
    const auto it   = maskOf.find(e);
    if (side >= 0 && it != maskOf.end() && isSided(it->second))
    {
        out[0] = masks[static_cast<za::SizeT>(it->second)].sides[0];
        out[1] = masks[static_cast<za::SizeT>(it->second)].sides[1];
    }
}

extern "C" unsigned VR_WoundTexture(void)
{
    return qvr::wounds::array;
}

extern "C" unsigned VR_WoundFineTexture(void)
{
    return qvr::wounds::fineArray;
}

extern "C" unsigned VR_WoundBloodTexture(void)
{
    return qvr::wounds::bloodArray;
}

extern "C" void VR_WoundFrameData(float out[2])
{
    out[0] = za::clamp(qvr::vr_wounds_bump_burns.value, 0.f, 4.f);
    out[1] = za::clamp(qvr::vr_wounds_bump_blood.value, 0.f, 4.f);
}
