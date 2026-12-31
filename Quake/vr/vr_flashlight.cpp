#include "vr_framestep.hpp"
#include "vr_seat_dispatch.hpp"
#include "vr_solo.hpp"
#include "q_types.h"
#include "keys_seat.h"
#include "vr_hand.hpp"
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/mat3x3.hpp>
#include <glm/mat4x4.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/matrix.hpp>
#include <glm/trigonometric.hpp>
#include <glm/ext/matrix_transform.hpp>
#include <glm/gtc/quaternion.hpp>
#include "q_items.h"
#include "sys.h"
#include "common.h"
#include "cvar.h"
#include "protocol.h"
#include "cmd.h"
#include "edict.h"
#include "console.h"
#include "vid.h"
#include "render.h"
#include "q_sound.h"
#include "client.h"
#include "modelgen.h"
#include "gl_model.h"
#include "world.h"
#include "keys.h"
#include "host.h"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/Round.hpp"
#include "vr_backend.hpp"
#include "vr_move.hpp"
#include "vr_alloccount.h"
// vr_flashlight.cpp -- see vr_flashlight.hpp.

#include "vr_flashlight.hpp"
#include "vr_player_fields.hpp"
#include "vr_player_state.hpp"
#include "cvars/vr_cvars_misc_e.hpp"
#include "vr_lighter.hpp"
#include "vr_flatplay.hpp"
#include "vr_flycam.hpp"
#include "vr_handsource.hpp"
#include "vr_avatar.hpp"
#include "vr_coil.hpp"
#include "vr_body.hpp"
#include "vr_testkit.hpp"
#include "vr_bodyclone.hpp"
#include "cvars/vr_cvars_ammo.hpp"
#include "cvars/vr_cvars_body.hpp"
#include "cvars/vr_cvars_flashlight.hpp"
#include "cvars/vr_cvars_misc_d.hpp"
#include "cvars/vr_cvars_misc_f.hpp"
#include "cvars/vr_cvars_misc_s.hpp"
#include "tunables/vr_tunables_flashlight.hpp"
#include "tunables/vr_tunables_flat.hpp"
#include "vr_gfx.hpp"
#include "vr_held.hpp"
#include "vr_hue.hpp"
#include "vr_lighting.hpp"
#include "vr_lines.hpp"
#include "vr_main.hpp"
#include "vr_menu.hpp"
#include "vr_mem.hpp"
#include "vr_modelmetadata.hpp"
#include "vr_profile.hpp"
#include "vr_seat.hpp"
#include "vr_protocol.hpp"
#include "vr_timescale.hpp"
#include "vr_trace_client.hpp"
#include "vr_magholster.hpp"
#include "vr_twohand.hpp"
#include "vr_units.hpp"
#include "vr_view.hpp"
#include "vr_weapons.hpp"
#include "vr_hands.hpp"

#include "Zancle/Algorithm/Fill.hpp"
#include "Zancle/Algorithm/MaxElement.hpp"
#include "Zancle/Base/Macros.hpp"
#include "Zancle/Base/Memcpy.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strncmp.hpp"
#include "Zancle/Container/AnkerlUnorderedDense.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Asin.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Ceil.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Exp.hpp"
#include "Zancle/Math/Floor.hpp"
#include "Zancle/Math/Fmax.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/Math/Tan.hpp"
#include "Zancle/String/String.hpp"
#include "Zancle/Vocabulary/Optional.hpp"
#include "vr_geom.hpp"
#include "vr_api_host.h"


namespace qvr::flashlight
{
namespace
{

// progs/vrflashlight.mdl (make_flashlight.py): a straight torch (round 21), model units at vr_world_scale 1: +x along
// the tube to the lens (the beam), +z the side its switch is on, +y left; the origin on the axis in the middle of the
// grip, where the fist holds it. Those are the conventions the poses are written in; the rest is read from the model
// as it is loaded (Shape), so that a torch edited in Blender (docs/vr-port/MODELS_IN_BLENDER.md) keeps its beam, its
// glow, its belt clip, its cord and its clearance on a gun: the add-on's export prints what this reads
// (Misc/quakevr/blender/addons/quakevr_models/checks.py, flashlight_shape: the same steps; keep the two the same).
constexpr const char* modelName = "progs/vrflashlight.mdl";

// What the torch's model says (model units, its first frame), or make_flashlight.py's torch where it says nothing.
struct Shape
{
    glm::vec3 lens{1.982f, 0.f, 0.f};        // the lens's centre: the beam, its glow and the light start there
    float     lensRadius{0.4147f};           // the lens's (1.58 cm): the beam's width at the lens, the glow's
    glm::vec3 cap{-1.365f, 0.f, 0.f};        // the tail's end: clipped to the belt there, the cord goes in there
    glm::vec3 switchAt{0.840f, 0.f, 0.373f}; // the switch (its clicks come from there)
    // The outline on the side away from the switch (the gun's side when it is clipped on one, the body's on the belt):
    // per bin of outlineBin units along x from outlineX0, the furthest it reaches from its axis (the model's x axis:
    // units). Empty: make_flashlight.py's torch (outlineStock).
    static constexpr float outlineBin = 0.05f;
    float                  outlineX0{0.f};
    za::Vector<float>      outline;
    float                  front{2.021f};    // its front (max x): the bezel stands a little proud of the lens
    bool                   fromModel{false}; // the lens found in the model
    bool                   read{false};      // read for the current game (stale after a game change or vr_model_reload)
};
Shape shape_;

// make_flashlight.py's outline, metres from the axis at `back` metres behind the lens: the head's, then the tube's
// (its grip rings, the tail cap), the tail's rubber button last.
[[nodiscard]] float outlineStock(float back)
{
    return back < 0.025f ? 0.0195f : back < 0.1245f ? 0.0142f : 0.0065f;
}

// Reads the torch's Shape from its model file (the loaded model keeps neither its skins' texels nor its triangles'
// skin coordinates). The lens is what lights up: the triangles whose skin texel (under their middle) is fullbright in
// skin 1, the "on" skin, and not the same in skin 0 (the engine draws skin 0 and the glow over the lens: skin 1 only
// marks it). Its centre is their middle weighted by their area seen along the axis, its radius the furthest of their
// corners across the axis. The torch's axis is the model's x axis (the origin, the grip's middle, is on it: a lens
// moved off it is lit from where it is). The tail is the rearmost point, on the axis. The outline and the switch come
// from points over every triangle no further than 0.03 units apart: the outline per bin along x is the furthest from
// the axis on the half away from the switch (z at most 0.02 over the axis); the switch is what stands up more than 0.03
// units (1.1 mm) out of the round torch (below: a round torch has none).
[[nodiscard]] bool readShape(Shape& out)
{
    byte* data = COM_LoadMallocFile(modelName, nullptr);
    if (!data)
    {
        return false;
    }
    const int  size    = com_filesize;
    bool       ok      = true;
    const auto readInt = [&](int ofs)
    {
        if (ofs < 0 || ofs + 4 > size)
        {
            ok = false;
            return 0;
        }
        int v;
        ZA_MEMCPY(&v, data + ofs, 4);
        return LittleLong(v);
    };
    const auto readFloat = [&](int ofs)
    {
        if (ofs < 0 || ofs + 4 > size)
        {
            ok = false;
            return 0.f;
        }
        float v;
        ZA_MEMCPY(&v, data + ofs, 4);
        return LittleFloat(v);
    };
    const auto fail = [&]()
    {
        VR_HeapFree(data);
        return false;
    };
    // mdl_t: ident, version, scale[3], scale_origin[3], boundingradius, eyeposition[3], numskins, skinwidth,
    // skinheight, numverts, numtris, numframes, synctype, flags, size.
    constexpr int headerSize = 84;
    if (size < headerSize || readInt(0) != IDPOLYHEADER || readInt(4) != ALIAS_VERSION)
    {
        return fail();
    }
    const glm::vec3 scale{readFloat(8), readFloat(12), readFloat(16)};
    const glm::vec3 origin{readFloat(20), readFloat(24), readFloat(28)};
    const int numSkins = readInt(48), w = readInt(52), h = readInt(56), numVerts = readInt(60), numTris = readInt(64);
    if (numSkins < 1 || w < 1 || h < 1 || w > 4096 || h > 4096 || numVerts < 3 || numVerts > 65536 || numTris < 1 ||
        numTris > 65536)
    {
        return fail();
    }
    int ofs = headerSize;
    int skinAt[2]{-1, -1}; // skins 0 and 1's (first) images
    for (int i = 0; i < numSkins && ok; i++)
    {
        const int group = readInt(ofs);
        ofs += 4;
        const int n = group ? readInt(ofs) : 1;
        if (n < 1 || n > 256)
        {
            return fail();
        }
        if (group)
        {
            ofs += 4 + 4 * n;
        }
        if (i < 2)
        {
            skinAt[i] = ofs;
        }
        ofs += n * w * h;
    }
    const int stAt   = ofs;
    const int trisAt = stAt + 12 * numVerts;
    ofs              = trisAt + 16 * numTris;
    if (readInt(ofs) != 0) // the first frame: a group's first
    {
        const int n = readInt(ofs + 4);
        ofs += 4 + 8 + 4 * za::clamp(n, 0, 1024);
    }
    const int vertsAt = ofs + 4 + 8 + 16; // its bounds and name, then its vertices
    if (!ok || vertsAt + 4 * numVerts > size)
    {
        return fail();
    }
    za::Vector<glm::vec3> pos(numVerts);
    for (int i = 0; i < numVerts; i++)
    {
        const byte* v = data + vertsAt + 4 * i;
        pos[i]        = origin + scale * glm::vec3{v[0], v[1], v[2]};
    }
    struct Tri
    {
        int v[3];
        int texel; // the skin texel under its middle
    };
    za::Vector<Tri> tris(numTris);
    for (int i = 0; i < numTris; i++)
    {
        const bool facesFront = readInt(trisAt + 16 * i) != 0;
        float      s = 0.f, t = 0.f;
        for (int k = 0; k < 3; k++)
        {
            const int v = readInt(trisAt + 16 * i + 4 + 4 * k);
            if (v < 0 || v >= numVerts)
            {
                return fail();
            }
            tris[i].v[k] = v;
            // A back-facing triangle reads an onseam vertex half a skin further right.
            s += static_cast<float>(readInt(stAt + 12 * v + 4) + (readInt(stAt + 12 * v) && !facesFront ? w / 2 : 0));
            t += static_cast<float>(readInt(stAt + 12 * v + 8));
        }
        tris[i].texel = za::clamp(static_cast<int>(t / 3.f), 0, h - 1) * w + za::clamp(static_cast<int>(s / 3.f), 0, w - 1);
    }

    Shape sh;
    // The lens.
    if (skinAt[1] >= 0)
    {
        const byte*     off    = data + skinAt[0];
        const byte*     on     = data + skinAt[1];
        double          weight = 0.0;
        glm::dvec3      middle{0.0};
        za::Vector<int> lit;
        for (int i = 0; i < numTris; i++)
        {
            const Tri& tr = tris[i];
            if (on[tr.texel] < 224 || on[tr.texel] == off[tr.texel])
            {
                continue;
            }
            const glm::vec3 a = pos[tr.v[0]], b = pos[tr.v[1]], c = pos[tr.v[2]];
            const float     along = za::abs(glm::cross(b - a, c - a).x); // twice its area seen along the axis
            middle += glm::dvec3{(a + b + c) / 3.f} * static_cast<double>(along);
            weight += along;
            lit.pushBack(i);
        }
        if (!lit.empty() && weight > 1e-9)
        {
            sh.lens       = glm::vec3{middle / weight};
            sh.lensRadius = 0.f;
            for (int i : lit)
            {
                for (int v : tris[i].v)
                {
                    sh.lensRadius = za::max(sh.lensRadius,
                                            glm::length(glm::vec2{pos[v].y - sh.lens.y, pos[v].z - sh.lens.z}));
                }
            }
            sh.fromModel = true;
        }
    }
    VR_HeapFree(data);

    // The tail, the outline and the switch.
    float x0 = 1e9f, x1 = -1e9f;
    for (const glm::vec3& p : pos)
    {
        x0 = za::min(x0, p.x);
        x1 = za::max(x1, p.x);
    }
    constexpr float cy = 0.f, cz = 0.f; // the axis
    sh.cap         = {x0, cy, cz};
    sh.front       = x1;
    sh.outlineX0   = x0;
    const int bins = static_cast<int>((x1 - x0) / Shape::outlineBin) + 1;
    sh.outline.clear();
    sh.outline.resize(bins, 0.f);
    za::Vector<glm::vec2> lo(bins, glm::vec2{1e9f}), hi(bins, glm::vec2{-1e9f}); // per bin, the least and greatest y, z
    const auto bin = [&](float x) { return za::clamp(static_cast<int>((x - x0) / Shape::outlineBin), 0, bins - 1); };
    const auto eachPoint = [&](auto&& f) { // points over each triangle no further than 0.03 units apart
        for(const Tri& tr : tris)
        {
            const glm::vec3 a = pos[tr.v[0]], b = pos[tr.v[1]], c = pos[tr.v[2]];
            const float span = za::max(glm::distance(a, b), glm::distance(b, c), glm::distance(c, a));
            const int n = za::clamp(static_cast<int>(za::ceil(span / 0.03f)), 1, 64);
            for(int u = 0; u <= n; u++)
            {
                for(int v = 0; u + v <= n; v++)
                {
                    f(a + (b - a) * (static_cast<float>(u) / n) + (c - a) * (static_cast<float>(v) / n));
                }
            }
        }
    };
    eachPoint([&](const glm::vec3& q)
    {
        const int       k = bin(q.x);
        const glm::vec2 d{q.y - cy, q.z - cz};
        if (d.y <= 0.02f)
        {
            sh.outline[k] = za::max(sh.outline[k], glm::length(d));
        }
        lo[k] = glm::min(lo[k], d);
        hi[k] = glm::max(hi[k], d);
    });
    // What stands up out of the round torch: a cut across it (a bin) taller than it is wide, and further up from the
    // axis than down (a round torch's cuts are as tall as they are wide, wherever its axis is: a head moved off it).
    // The switch is the middle of the points above the round part (as high over the cut's bottom as it is wide) where
    // the cut stands up by more than 0.03 units.
    const auto standsUp = [&](int k)
    { return hi[k].x >= lo[k].x && (hi[k].y - lo[k].y) - (hi[k].x - lo[k].x) > 0.03f && hi[k].y > -lo[k].y; };
    glm::dvec3 sum{0.0};
    int        n = 0;
    eachPoint([&](const glm::vec3& q)
    {
        const int k = bin(q.x);
        if (standsUp(k) && q.z - cz > lo[k].y + (hi[k].x - lo[k].x) + 0.01f)
        {
            sum += glm::dvec3{q};
            n++;
        }
    });
    if (n > 0)
    {
        sh.switchAt = glm::vec3{sum / static_cast<double>(n)};
    }
    sh.read = true;
    out     = ZA_MOVE(sh);
    return true;
}

[[nodiscard]] const Shape& shape()
{
    if (shape_.read)
    {
        return shape_;
    }
    if (!readShape(shape_))
    {
        shape_      = Shape{};
        shape_.read = true;
        Con_Warning("flashlight: %s can't be read: its beam and glow are placed for make_flashlight.py's torch\n",
                    modelName);
    }
    else if (!shape_.fromModel)
    {
        Con_Warning(
            "flashlight: %s has no lens (no triangle painted fullbright in skin 1 where skin 0 differs): its beam "
            "and glow start where make_flashlight.py's lens is\n",
            modelName);
    }
    return shape_;
}

// The torch's radius (metres) at `back` metres behind its lens, on the side away from its switch (the outline's bin
// there and its neighbours), and how far it goes back and forward of the lens.
[[nodiscard]] float torchRadius(float back)
{
    const Shape& sh = shape();
    if (sh.outline.empty())
    {
        return outlineStock(back);
    }
    const int k = static_cast<int>(za::floor((sh.lens.x - back * units::perMetre - sh.outlineX0) / Shape::outlineBin));
    float     r = 0.f;
    for (int j = za::max(k - 1, 0); j <= za::min(k + 1, static_cast<int>(sh.outline.size()) - 1); j++)
    {
        r = za::max(r, sh.outline[j]);
    }
    return r / units::perMetre;
}

[[nodiscard]] float torchBack()
{
    return (shape().lens.x - shape().cap.x) / units::perMetre;
}

[[nodiscard]] float torchFront()
{
    return (shape().front - shape().lens.x) / units::perMetre;
}

// Its greatest radius (metres) on the side away from its switch (the head's): how far in front of the belt clip its
// axis hangs.
[[nodiscard]] float torchThickness()
{
    const Shape& sh = shape();
    return sh.outline.empty() ? 0.0195f : *za::maxElement(sh.outline.begin(), sh.outline.end()) / units::perMetre;
}

// The beam: a spot light, full within innerAngle degrees of its axis and smoothly down to none at
// outerAngle; a faint spill round it out to spillAngle. The visible beam's cones are the same:
// spread the tangent of the outer half angle, coreSpread the inner's.
constexpr float innerAngle = 10.f;
constexpr float outerAngle = 22.f;
constexpr float spillAngle = 45.f;
const float     spread     = za::tan(glm::radians(outerAngle));
const float     coreSpread = za::tan(glm::radians(innerAngle));

constexpr float  reach    = 0.09f; // metres from the torch's axis (tail to lens) a hand reaches it at
constexpr float  gunReach = 0.12f; // metres from the other hand's weapon a hand holds it with both at (the intent gate)
constexpr float  handOverTime = 0.12f; // seconds the torch eases onto the new hand's grip (the fitted hands' own blend)
constexpr double catchWindow  = 0.4;   // seconds after a release the other hand's catch is still a hand-over
// Where the belt clip is from the pelvis joint (metres): its front, to the side, up.
constexpr float beltFront = 0.11f;
constexpr float beltSide  = 0.09f;
constexpr float beltUp    = 0.10f;
constexpr float headAim   = 4.f; // metres ahead of the eyes the head torch's beam crosses the line of sight


// The dynamic lights' keys (entities' keys are their numbers, never negative).
constexpr int keySpot     = -0x0F1A51;
constexpr int keySpill    = -0x0F1A52;
constexpr int keyLamp     = -0x0F1A53;
constexpr int soundEntity = -0x0F1A54; // its clicks' (heard from the lamp, not the head)
constexpr int keyOthers   = -0x0F1B00; // the other players' torches' (drawOther: three a player, down from here)

enum class Mode : za::U8
{
    Mounted,
    Held,
    Returning,
    OnGun, // clipped under the barrel of the gun in st().gunHand
    OnHead // round 21: clipped at a temple (st().headSide), a head torch
};

struct Pose
{
    glm::vec3 pos{0.f};
    glm::quat rot{1.f, 0.f, 0.f, 0.f}; // model axes to the world: x the beam, y left, z up
};

// Where the torch is clipped on a gun (findGunSpot): metres under the line the gun aims along, or beside it.
struct GunSpot
{
    float down{0.045f};
    float out{0.f};
};

struct LampPersistent
{
    bool               on{};
    Mode               mode{Mode::Mounted};
    int                holder{-1}, gunHand{-1}, gunSlot{-1};
    float              headSide{-1.f};
    za::Array<bool, 2> overhead{};
    int                releasedBy{-1};
};
struct LampTransient
{
    Pose pose; // as last placed
    bool placed{false};
    // The body it was placed with (setupView): the play space's pivot (the player's box and the lean) and turn. A press
    // between frames is judged on the hands moved since (the thumbsticks: the next frame's), with the lamp moved with
    // the body as far (lampFor): moving at 320 units a second, a frame's lag was 13 cm, the lamp 9 cm across.
    glm::vec3 placedPivot{0.f};
    float     placedYaw{0.f};

    magholster::Flight flight;

    // On a gun: the hand holding it and its model (the same gun with its other ammo keeps it), and where on it.
    const qmodel_t* gunModel{nullptr};
    bool            restorePending{false};
    GunSpot         gunSpot;
    bool            nearGun{false}; // held within reach of the other hand's gun (B/Y clips it on)

    // On the head (round 21): which temple, -1 left or 1 right; held within reach of one (B/Y clips it on there).
    bool  nearHead{false};
    float nearHeadSide{-1.f};

    // Round 21: each hand's grip, flipped with its B/Y while held away from a gun: the low grip (false: the beam out of
    // the thumb's side) or the overhead one (true: out of the little finger's side). Set as it is taken (chooseGrip).
    double flipAt[2]{-10.0, -10.0}; // vr_gametime each hand's last flip began (its spin: flipTime)
    // The wrist flick (flickFlip): each hand's forward and up on the body at the last frame (flickTime, realtime; <0:
    // none), whether a flick may count (re-armed once the wrist turns slower than half vr_flashlight_flick_speed), and
    // the realtime of the last flick that counted (vr_flashlight_flick_cooldown).
    glm::vec3 flickFwd[2]{glm::vec3{0.f}, glm::vec3{0.f}};
    glm::vec3 flickUp[2]{glm::vec3{0.f}, glm::vec3{0.f}};
    double    flickTime{-1.0};
    bool      flickArmed[2]{true, true};
    double    flickAt[2]{-10.0, -10.0};

    // Round 21, what a deliberate press is (intent): per hand, for the grip [0] and the trigger [1], since when the
    // analog value has been under openBelow (-1: it is not) and when it last was; and until when the hand counts as
    // moving fast (a punch, a swing). All in realtime, the player's own (not vr_gametime: slow motion stretched them).
    double openSince[2][2]{{-1.0, -1.0}, {-1.0, -1.0}};
    double openFrom[2][2]{}; // the last open stretch's start and end
    double openUntil[2][2]{};
    double fastUntil[2]{};
    double punchUntil[2]{}; // until when the hand counts as having just punched (lateGrips: no late grip)
    // Where the hands were on the body at the last frame (lastPosTime; bodyLocal: not moved by the thumbsticks).
    glm::vec3 lastPos[2]{glm::vec3{0.f}, glm::vec3{0.f}};
    double    lastPosTime{-1.0};
    float     lastTurnYaw{0.f};
    float     turnRate{0.f}; // degrees per second the play space turned at the last frame (vr_flashlight_probe)

    // The late grip (lateGrips): a grip pressed near the lamp that didn't take it yet (the hand not there yet, or still
    // moving), taken as the hand comes to rest at the lamp with the grip held. Until when it may (realtime; <0: none),
    // and the hand's nearest to the lamp since (units: moving away from it ends it).
    double lateUntil[2]{-1.0, -1.0};
    double latePressed[2]{};
    float  lateNearest[2]{};

    bool swallowed[2][3]{}; // [hand][Button]: a press the flashlight took, whose release it takes too
    bool gripDown[2]{};
    bool tookGrip[2]{}; // see flashlight::tookGrip
    bool hovered[2]{};
    // At each hand's last press (any button): whether the lamp was lit up for it then (the last view's, which the press
    // is judged after), whether the game's grip won there (a holster nearer than the lamp on the body: a draw), and how
    // many presses (vr_flashlight_probe: a probe before the press reads the view before that one, a frame stale for a
    // lamp springing home; flash_grab_test.py judges the press by these).
    bool pressLit[2]{};
    bool pressGame[2]{};
    int  presses[2]{};
    bool drawnAt[2]{}; // the hand as drawn at the lamp (vr_flashlight_probe: the drawn hand agrees with the lit lamp)
    const qmodel_t* world{nullptr};

    // The hands as the game reads them (noteGameHands, this frame's view before it moves the drawn hands: out of the
    // body, vr_body_collide; out of models; knocked, shaken): what a press is judged on, so what lights the lamp too.
    hands::State            game;
    int                     gameFrame{-1};
    int                     viewGeneration{-1}; // the map's (worldGeneration) setupView last saw
    const view::ViewEntity* model{nullptr}; // the torch's drawn model (setupView): its lit lens goes with it (drawLens)
    int                     lensFrame{-100}; // the frame drawLens last drew the lit lens in (vr_flashlight_probe)

    float  beamLength{-1.f}; // the visible beam's length, eased towards where the beam lands (<0: none yet)
    double beamTime{0.0};

    // Passed from hand to hand (handOver; the author's note: as a weapon is passed): where the torch was, relative to
    // the new hand's grip, eased onto it over handOverTime from handOverAt; and the last release (letGo), so that the
    // other hand catching it on its way home straight after is a hand-over too.
    Pose   handOverFrom;
    double handOverAt{-10.0};
    // Clipped on (a gun or the head; NOTES.md vrfiringrange_2026-10-02_19-23-18: it jumped there from the hand, turning up
    // to 100 degrees at once): on at once, but drawn eased from where it was onto its place over vr_flashlight_clip_time
    // from clipAt, relative to that place (so it follows the gun or the head as it eases in). Where it was is taken at the
    // next view (clipPending), from the lamp as last placed moved with the body (lampFor), against that view's place.
    Pose   clipFrom;
    double clipAt{-10.0};
    bool   clipPending{false};
    float clipLeftCm{0.f}, clipLeftDeg{0.f}; // how far the drawn torch still was from its place at the last view (probe)
    double releasedAt{-10.0};
};
using FlashlightState = player::State<LampPersistent, LampTransient>;


// The visible beam (vr_flashlight_beam): an open cone of light in the air from the lens, and a
// narrower one inside it for its brighter core, added onto each eye's scene. Shaped once a frame:
// rings along the axis, each ring's points pulled in where a wall or the floor cuts the cone (and
// dark there, so it fades out where it meets them rather than showing a hard line); each eye then
// shades it by the angle it sees each point at.
constexpr int   beamSides    = 16;
constexpr int   beamRings    = 10;
constexpr float beamLookPast = 1.3f;  // how far out walls are looked for, of the radius
constexpr float beamGain     = 0.35f; // the light the air adds at vr_flashlight_beam 1, near the lens

struct Beam
{
    bool      visible{false};
    glm::vec3 dir{1.f, 0.f, 0.f};
    glm::vec3 color{0.f};
    glm::vec3 around[beamSides];             // unit directions round the axis
    glm::vec3 axis[beamRings];               // each ring's middle
    float     radius[beamRings]{};           // the outer cone's radius there
    float     glow[beamRings]{};             // how bright the air is there (the light spreading, the end)
    float     reach[beamRings][beamSides]{}; // how far out a wall lets it reach, of the radius (up to beamLookPast)
};


// How closely the beam's cone finds the walls that cut it (vr_flashlight_beam_quality). Each ring's sides are traced
// (a short line out from the axis) every `sideStep`, and the rings every `ringStep` (the last ring always); the ones in
// between take the mean of their traced neighbours'. With `reuse`, a trace is kept while its line has moved less than
// 1% of its length (at least a tenth of a unit) and for at most `reuseSeconds`: a torch held still, or on the chest
// of a player standing still, traces little; a moving one, all of them. High is the beam as it always was.
struct BeamQuality
{
    int  sideStep;
    int  ringStep;
    bool reuse;
};
constexpr BeamQuality beamQualities[] = {
    {2, 2, true},  // low: 8 sides of 5 rings, 40 traces at most
    {2, 1, true},  // medium: 8 sides of 9 rings, 72 at most
    {1, 1, false}, // high: 16 sides of 9 rings, 144 every frame
};
constexpr double reuseSeconds = 0.1; // (a door moving through a still beam is seen within this)

// The traces kept for reuse: each one's line and result.
struct BeamTrace
{
    glm::vec3 from{0.f}, to{0.f};
    float     reach{0.f};
    double    time{-1.0}; // vr_gametime it was traced (-1: never)
};
// The beam as last lit (lightBeam), for the monsters' eyes (beamNow).
struct BeamNow
{
    bool      lit{false};
    glm::vec3 lens{0.f};
    glm::vec3 dir{1.f, 0.f, 0.f};
    float     range{0.f};
    double    at{0.0};
};

// The cord's rings, made once a frame (drawOpaque's first eye), uploaded once and drawn in both eyes.
struct CordDraw
{
    gfx::TubeBatch batch; // in the frame's upload buffer
    int            sides{0};
    int            builtFrame{-1};
};

// flashbeam (his item 13, 2026-11-28): another player's lit torch's visible beam (vr_flashlight_beams 2), so that you
// see whose torch is on and where its light comes from: shaped as yours is (drawOther, once a frame, at the low beam
// quality: 40 traces at most, kept while it is still), drawn with yours (drawTranslucent). One slot a lit torch, at
// most maxOtherBeams of them (the rest unshaped); a slot is its player's while he is drawn (shaped in that frame).
constexpr int maxOtherBeams = 8;
struct OtherBeam
{
    int       player{-1};
    int       frame{-1};    // host_framecount it was shaped in (drawn only in that frame)
    float     length{-1.f}; // as State::beamLength: eased towards where it lands
    double    time{0.0};
    Beam      beam;
    BeamTrace traces[beamRings][beamSides];
};

// split18: each seat's torch (seat::Part::Flashlight): its state, its visible beam and the traces kept for it, the beam
// as last lit, the cord and its rings. Splitscreen seats each wear their own, switched by their own F or pad button
// (the command runs as the seat that queued it); one seat: seat 0's, as before. flashbeam: the other players' torches'
// beams as this seat's view sees them (a splitscreen seat's view draws the other seats' players as other players).
struct SeatLamp
{
    FlashlightState st;
    Beam            beam;
    BeamTrace       beamTraces[beamRings][beamSides];
    BeamNow         beamNow;
    coil::Cord      cord;
    CordDraw        cordDraw;
    OtherBeam       others[maxOtherBeams];
};

[[nodiscard]] SeatLamp& seatLamp(seat::Seat& owner)
{
    return seat::part<SeatLamp>(owner, seat::Part::Flashlight);
}
[[nodiscard]] SeatLamp& seatLamp()
{
    return seatLamp(seat::currentCtx({}).mutableSeat());
}
[[nodiscard]] FlashlightState& st()
{
    return seatLamp().st;
}
[[nodiscard]] Beam& beam()
{
    return seatLamp().beam;
}
[[nodiscard]] coil::Cord& cord()
{
    return seatLamp().cord;
}

[[nodiscard]] bool flashlightEnabled()
{
    // -flatscreenmode too: the lamp is the flatscreen player's, worn on the head (headMode), out at the start, F switches it.
    return vr_flashlight.value != 0.f && (vrActive() || flatplay::active());
}

// vr_flashlight 2, Always on Head (patch 1.0.1): no torch on the belt; it is worn at a temple (Mode::OnHead, on the
// side vr_flashlight_side names) and stays there: the trigger at it switches it, nothing takes it off (wearOnHead).
// Flatscreen play (-flatscreenmode) is worn the same way: there is no belt to reach for it on the screen.
[[nodiscard]] bool headMode()
{
    return static_cast<int>(vr_flashlight.value) == 2 || flatplay::active();
}
bool headModeWas = false; // vr_flashlight was 2 when last set (onModeChanged)

// Whether the torch is on the belt or on its way back there: a holster slot (round 26, "flashgrab"), taken as any
// holster's weapon is, no deliberate press needed.
[[nodiscard]] bool onBelt()
{
    return st().mode == Mode::Mounted || st().mode == Mode::Returning;
}

// Metres from the torch's axis a hand reaches it at (lit, taken by a press): `reach` times vr_flashlight_grab_range
// (the author's notes: more leniency).
[[nodiscard]] float grabReach()
{
    return reach * za::clamp(vr_flashlight_grab_range.value, 0.25f, 4.f);
}

// Metres to world units for things sized with the body.
[[nodiscard]] float bodyUnits()
{
    return units::metresToUnits() * units::bodyScale();
}

[[nodiscard]] glm::vec3 modelPointAt(const Pose& p, const glm::vec3& point)
{
    return p.pos + p.rot * (point * units::worldScale());
}

[[nodiscard]] Pose poseFromAxes(const glm::vec3& pos, const glm::vec3& fwd, const glm::vec3& left, const glm::vec3& up)
{
    return {pos, glm::normalize(glm::quat_cast(glm::mat3{fwd, left, up}))};
}

// The belt torch's turn in the pelvis's frame (x forward, y left, z up) from hanging lens down with its switch forward:
// leant about the side axis by vr_flashlight_tilt (the lens out from the body), turned about the upright by
// vr_flashlight_yaw (the switch towards its side) and leant about the forward axis by vr_flashlight_roll (the lens out
// sideways, away from your middle): Rz(yaw) Ry(-tilt) Rx(roll). `side` -1 (the right hip) mirrors it: yaw and roll negated.
[[nodiscard]] glm::mat3 beltTurn(float side)
{
    const float yaw = glm::radians(vr_flashlight_yaw.value) * side, roll = glm::radians(vr_flashlight_roll.value) * side;
    const float pitch = -glm::radians(za::clamp(vr_flashlight_tilt.value, -90.f, 90.f));
    return glm::mat3_cast(glm::angleAxis(yaw, glm::vec3{0.f, 0.f, 1.f}) * glm::angleAxis(pitch, glm::vec3{0.f, 1.f, 0.f}) *
                          glm::angleAxis(roll, glm::vec3{1.f, 0.f, 0.f}));
}

// Stored on the belt (round 21: hanging; on the chest at first, where a boxing guard's fist closed on it): clipped by
// its tail to the belt on the left (vr_flashlight_side 1: the right) side, between the buckle and the hip holster,
// hanging straight down over the hip, the lens at the bottom, the switch out, leaning its lens out from the body by
// vr_flashlight_tilt (vr_flashlight_forward, _up and _out move it). Switched on there, it lights the floor at your
// feet: of no use but to find it, so that it is taken in a hand, clipped on a gun or put on the head.
//
// Why the belt: in your 474 recorded takes no hand pressed its grip or trigger within reach of it (at the chest, 7
// takes did: the guard, the pommel's draw back), and it is out of the way of the guard, the gadget and the upper
// holsters; the hip holster's slot is 12 cm further out, beyond the torch's reach, so a draw from it takes the gun.
[[nodiscard]] Pose mountPose(const hands::State& s)
{
    const avatar::Torso torso = avatar::drawnTorso(s);
    const glm::vec3     up    = torso.pelvis.rot[0];
    const glm::vec3     fwd   = torso.pelvis.rot[2];
    const glm::vec3     left  = glm::cross(up, fwd);
    const float side = vr_flashlight_side.value != 0.f ? -1.f : 1.f; // the left hip, or (vr_flashlight_side 1) the right

    // The clip on the belt's front (make_vrbody.py's torso rings: the belt 10-20% up from the hips), beltUp above the
    // pelvis joint and beltSide to the side, deeper for the brawnier builds; the tube's axis the torch's greatest
    // radius and 2.5 mm in front of it (2.2 cm: the head's). The torch hangs from there by its tail, over the hip.
    const float     depth = avatar::buildShape(avatar::bodyBuild()).belt;
    const float     m2w   = bodyUnits();
    const glm::vec3 clip  = torso.pelvis.pos +
                            (fwd * (beltFront * depth + torchThickness() + 0.0025f + vr_flashlight_forward.value +
                                    (view::playerArmourShown() ? vr_flashlight_armor_forward.value : 0.f)) +
                             left * (side * (beltSide + vr_flashlight_out.value)) +
                             up * (beltUp + vr_flashlight_up.value + vr_body_belt_up.value)) *
                                m2w;

    // Down, the lens leaning out (vr_flashlight_tilt), turned and leant sideways (_yaw, _roll; round 26: Holster Setup
    // turns it); the switch's side out.
    const glm::mat3 frame{fwd, left, up};
    const glm::mat3 turn = beltTurn(side);
    const glm::vec3 beam = frame * (turn * glm::vec3{0.f, 0.f, -1.f});
    const glm::vec3 out  = frame * (turn * glm::vec3{1.f, 0.f, 0.f});
    return poseFromAxes(clip + beam * (-shape().cap.x * units::worldScale()), beam, glm::cross(out, beam), out); // the tail at the clip
}

// In the hand, held like a torch (round 21; before, like a pistol's grip): the tube through the curled fingers, along
// the fist's axis (the hand's up, as a pistol's grip is), the switch towards the knuckles. In the low grip the head is
// out past the thumb and the index finger and the beam goes that way: the hand is pitched forward a quarter turn from
// a pistol's aim to light ahead. In the overhead grip (B/Y flips it) the torch is the other way round in the same
// fist, the beam out of the little finger's side: the fist raised by the head, the thumb towards the face, lights
// ahead. The tracked hand is ahead of and above the drawn fist: vr_flashlight_hand_forward and _up move the grip's
// middle back and down into it; the drawn hand's grasp (vr_grasp.cpp) then fits the palm and fingers round the tube
// (the palm moves 1.2-1.5 cm at the defaults, either grip, either hand).
//
// Round 21, the author's notes: each grip has its own place in the hand (vr_flashlight_low_* and _high_*: cm forward,
// towards the palm and up in the hand, degrees of pitch, yaw and roll about the grip's middle), the off hand's
// mirrored; and B/Y spins the torch over (flipTime), eased, about the knuckles' way across the fist.
constexpr float flipTime = 0.25f;

struct GripAdjust
{
    glm::vec3 pos{0.f}; // cm: forward, towards the palm, up (the hand's)
    glm::vec3 ang{
        0.f}; // degrees: pitch (about the hand's right), yaw (about its up, towards the palm), roll (about its forward)
};

[[nodiscard]] GripAdjust gripAdjust(bool overhead)
{
    GripAdjust a;
    if (overhead)
    {
        a.pos = {vr_flashlight_high_x.value, vr_flashlight_high_y.value, vr_flashlight_high_z.value};
        a.ang = {vr_flashlight_high_pitch.value, vr_flashlight_high_yaw.value, vr_flashlight_high_roll.value};
    }
    else
    {
        a.pos = {vr_flashlight_low_x.value, vr_flashlight_low_y.value, vr_flashlight_low_z.value};
        a.ang = {vr_flashlight_low_pitch.value, vr_flashlight_low_yaw.value, vr_flashlight_low_roll.value};
    }
    return a;
}

// How far `hand`'s torch has turned over at `when`: 0 the low grip, 1 the overhead one, eased through a flip.
[[nodiscard]] float turnedAt(int hand, double when)
{
    const float k = za::clamp(static_cast<float>(when - st().flipAt[hand]) / flipTime, 0.f, 1.f);
    const float t = st().overhead[hand] ? k : 1.f - k;
    return t * t * (3.f - 2.f * t);
}

// The torch in `hand` turned `turned` of the way from the low grip (0) to the overhead one (1).
[[nodiscard]] Pose handPoseTurned(const hands::State& s, int hand, float turned)
{
    glm::vec3 fwd, right, up;
    hands::angleVectors(s.rot[hand], fwd, right, up);
    const float     m2u    = units::metresToUnits();
    const float     mirror = hand == HAND_OFF ? -1.f : 1.f;
    const glm::vec3 palm   = -right * mirror; // the main hand's palm faces its left, the off hand's its right

    const GripAdjust lo = gripAdjust(false), hi = gripAdjust(true);
    const glm::vec3  cm     = glm::mix(lo.pos, hi.pos, turned);
    const glm::vec3  deg    = glm::mix(lo.ang, hi.ang, turned);
    const glm::vec3  offset = fwd * (vr_flashlight_hand_forward.value + 0.01f * cm.x) + palm * (0.01f * cm.y) +
                              up * (vr_flashlight_hand_up.value + 0.01f * cm.z);
    Pose             p      = poseFromAxes(s.pos[hand] + offset * m2u, up, right, fwd);

    // Overhead: half a turn about the knuckles' way (the switch stays towards them), spun through while flipping.
    p.rot = glm::normalize(p.rot * glm::angleAxis(3.14159265f * turned, glm::vec3{0.f, 0.f, 1.f}));
    // The grip's own turn in the hand, about its middle.
    const glm::quat adjust = glm::angleAxis(glm::radians(deg.y * mirror), up) * glm::angleAxis(glm::radians(deg.x), right) *
                             glm::angleAxis(glm::radians(deg.z * mirror), fwd);
    p.rot = glm::normalize(adjust * p.rot);
    return p;
}

[[nodiscard]] Pose handPose(const hands::State& s, int hand)
{
    return handPoseTurned(s, hand, turnedAt(hand, vr_gametime));
}

// Round 21, the author's tuning notes: a grip's fingers on the torch (vr_flashlight_low_* or _high_*), as a weapon's.
[[nodiscard]] Fingers gripFingers(bool overhead)
{
    const auto v = [&](const cvar_t& low, const cvar_t& high) { return overhead ? high.value : low.value; };
    Fingers    f;
    f.manual      = v(vr_flashlight_low_fingers, vr_flashlight_high_fingers) >= 0.5f;
    f.overlap     = CLAMP(0.f, v(vr_flashlight_low_overlap, vr_flashlight_high_overlap), 1.f);
    f.curl[0]     = v(vr_flashlight_low_curl_thumb, vr_flashlight_high_curl_thumb);
    f.curl[1]     = v(vr_flashlight_low_curl_index, vr_flashlight_high_curl_index);
    f.curl[2]     = v(vr_flashlight_low_curl_middle, vr_flashlight_high_curl_middle);
    f.curl[3]     = v(vr_flashlight_low_curl_ring, vr_flashlight_high_curl_ring);
    f.curl[4]     = v(vr_flashlight_low_curl_pinky, vr_flashlight_high_curl_pinky);
    f.thumbAcross = v(vr_flashlight_low_thumb_across, vr_flashlight_high_thumb_across);
    f.bias[0]     = v(vr_flashlight_low_bias_thumb, vr_flashlight_high_bias_thumb);
    f.bias[1]     = v(vr_flashlight_low_bias_index, vr_flashlight_high_bias_index);
    f.bias[2]     = v(vr_flashlight_low_bias_middle, vr_flashlight_high_bias_middle);
    f.bias[3]     = v(vr_flashlight_low_bias_ring, vr_flashlight_high_bias_ring);
    f.bias[4]     = v(vr_flashlight_low_bias_pinky, vr_flashlight_high_bias_pinky);
    f.thumb       = {v(vr_flashlight_low_thumb_x, vr_flashlight_high_thumb_x),
                     v(vr_flashlight_low_thumb_y, vr_flashlight_high_thumb_y),
                     v(vr_flashlight_low_thumb_z, vr_flashlight_high_thumb_z)};
    return f;
}

// The beam's colour (vr_flashlight_hue, _saturation: white at the default saturation 0; the hue -1: the player's).
[[nodiscard]] glm::vec3 beamColor()
{
    return hue::color(vr_flashlight_hue, CLAMP(0.f, vr_flashlight_saturation.value, 1.f), 1.f);
}

constexpr float lensBack = 0.01f; // metres the lens is behind a gun's muzzle

// Each gun's spot for the torch (findGunSpot), by model name and size, at the weapon settings of `generation`.
struct GunSpots
{
    ankerl::unordered_dense::map<za::String, GunSpot> spots;
    unsigned                                          generation{0}; // weapons::settingsGeneration
};
GunSpots gunSpots;

// Where the torch goes on a gun (metres from the line the gun aims along to the torch's axis): under it (`down`) or,
// when the gun's underside there goes too deep (a super nailgun's drum), beside it on the side away from the body
// (`out`). Found from the drawn gun's surface at rest (its first frame: points over each triangle, 5 mm apart or
// closer) over the torch's length, the lens 1 cm behind the muzzle: under, the lowest of those within its reach
// sideways; beside, the outermost within its reach up and down; each with the torch's radius there and 3 mm. Under
// at least 4.5 cm, beside at least 3.5; under unless beside is nearer by 2 cm. Once per gun model and size (the
// weapons' scale), cached: at the map's load (prepareGunSpots), or here for a gun or a setting new since.
[[nodiscard]] GunSpot spotOn(const view::WeaponMount& m, const view::ViewEntity& gun);

[[nodiscard]] GunSpot findGunSpot(const view::WeaponMount& m)
{
    // The gun's own view entity: the one drawing its model, mirrored as it is, nearest the hand.
    const view::ViewEntity* gun     = nullptr;
    float                   nearest = 1e9f;
    for (int i = 0; i < cl_numvisedicts; i++)
    {
        const view::ViewEntity* ve = view::find(cl_visedicts[i]);
        if (ve && ve->ent.model == m.model && ve->mirrored == m.mirrored)
        {
            const float d = glm::distance(geom::vec(ve->ent.origin), m.pos);
            if (d < nearest)
            {
                nearest = d;
                gun     = ve;
            }
        }
    }
    if (!gun || m.model->type != mod_alias)
    {
        return {}; // (not cached: it is drawn from the next frame)
    }
    return spotOn(m, *gun);
}

GunSpot spotOn(const view::WeaponMount& m, const view::ViewEntity& gun)
{
    if (const unsigned now = weapons::settingsGeneration(); gunSpots.generation != now)
    {
        gunSpots.spots.clear(); // (its muzzle or its turn in the hand may have been moved)
        gunSpots.generation = now;
    }
    ankerl::unordered_dense::map<za::String, GunSpot>& cache = gunSpots.spots;
    // (Its size in thousandths: far from the world's origin the two points' distance is good to a few ten-thousandths,
    // and a finer key missed the gun's own spot from place to place.)
    const view::ModelSpace space{gun};
    const float            size = glm::distance(space.point(glm::vec3{0.f}), space.point(glm::vec3{1.f, 0.f, 0.f}));
    const za::String key = za::String{m.model->name} + va("/%d", static_cast<int>(za::floor(size * 1000.f + 0.5f)));
    if (const auto it = cache.find(key); it != cache.end())
    {
        return it->second;
    }
    const double started = Sys_DoubleTime();
    glm::vec3    fwd, right, up;
    hands::angleVectors(m.rot, fwd, right, up);
    const glm::vec3 outward = right * (m.mirrored ? -1.f : 1.f);
    const float     u2m     = 1.f / units::metresToUnits();
    const auto*     hdr     = static_cast<const aliashdr_t*>(Mod_Extradata(gun.ent.model));
    if (hdr->poseverttype != aliashdr_t::PV_QUAKE1 || hdr->numposes < 1)
    {
        return {};
    }
    const auto* base = reinterpret_cast<const byte*>(hdr);
    const auto* verts = reinterpret_cast<const trivertx_t*>(base + hdr->vertexes) + hdr->frames[0].firstpose * hdr->numverts;
    const auto* mesh    = reinterpret_cast<const aliasmesh_t*>(base + hdr->meshdesc);
    const auto* indexes = reinterpret_cast<const unsigned short*>(base + hdr->indexes);
    const auto corner = [&](int i) { // a triangle's corner: metres from the muzzle, in the gun's axes (back, out, up)
        const trivertx_t& t = verts[mesh[indexes[i]].vertindex];
        const glm::vec3 p{t.v[0] * hdr->scale[0] + hdr->scale_origin[0], t.v[1] * hdr->scale[1] + hdr->scale_origin[1],
            t.v[2] * hdr->scale[2] + hdr->scale_origin[2]};
        const glm::vec3 d = (space.point(p) - m.muzzle) * u2m;
        return glm::vec3{-glm::dot(d, fwd) - lensBack, glm::dot(d, outward), glm::dot(d, up)};
    };
    float       down = 0.045f, side = 0.035f;
    const float front = torchFront() + 0.003f, length = torchBack();
    // The torch's axis from its lens (a lens off the axis), in these axes: gunPose turns its +z outward and its +y up
    // (down when mirrored).
    const float y0 = -shape().lens.z / units::perMetre, z0 = -shape().lens.y * (m.mirrored ? -1.f : 1.f) / units::perMetre;
    for (int i = 0; i + 2 < hdr->numindexes; i += 3)
    {
        const glm::vec3 a = corner(i), b = corner(i + 1), c = corner(i + 2);
        const float     span = za::max(glm::distance(a, b), glm::distance(b, c), glm::distance(c, a));
        const int       n    = za::clamp(static_cast<int>(za::ceil(span / 0.005f)), 1, 64);
        for (int u = 0; u <= n; u++)
        {
            for (int v = 0; u + v <= n; v++)
            {
                const glm::vec3 q = a + (b - a) * (static_cast<float>(u) / n) + (c - a) * (static_cast<float>(v) / n);
                if (q.x < -front || q.x > length)
                {
                    continue;
                }
                const float r = torchRadius(q.x) + 0.003f;
                if (za::abs(q.y - y0) < r)
                {
                    down = za::max(down, r - q.z + z0);
                }
                if (za::abs(q.z - z0) < r)
                {
                    side = za::max(side, q.y + r - y0);
                }
            }
        }
    }
    GunSpot spot;
    if (side + 0.02f < down)
    {
        spot = {0.f, side};
    }
    else
    {
        spot = {down, 0.f};
    }
    Con_DPrintf("flashlight: %s: under it %.1f cm, beside it %.1f cm: %s (%.1f ms)\n",
                m.model->name,
                down * 100.f,
                side * 100.f,
                spot.out > 0.f ? "beside" : "under",
                (Sys_DoubleTime() - started) * 1000.0);
    cache.emplace(key, spot);
    return spot;
}

// The weapon's own place for the torch (Weapon Offsets > Flashlight; vr_weapons.inc Torch*, inherited as the other
// keys), on top of the global vr_flashlight_gun_*: metres forward, up and out (`move`), degrees of pitch up, yaw out
// and roll out (`turn`).
struct GunMountOwn
{
    glm::vec3 move{0.f};
    glm::vec3 turn{0.f};
};

[[nodiscard]] GunMountOwn gunMountOwn(const view::WeaponMount& m)
{
    using weapons::Key;
    if (m.slot < 0)
    {
        return {};
    }
    return {weapons::vec(m.slot, Key::TorchForward, Key::TorchUp, Key::TorchOut),
            weapons::vec(m.slot, Key::TorchPitch, Key::TorchYaw, Key::TorchRoll)};
}

// Whether the torch may clip on this weapon (Weapon Offsets > Flashlight, Flashlight Can Clip On; vr_weapons.inc
// TorchClip, off for the melee weapons): its zone, B/Y and Clip on Gun When Let Go.
[[nodiscard]] bool canClipOn(const view::WeaponMount& m)
{
    return m.slot < 0 || weapons::value(m.slot, weapons::Key::TorchClip) != 0.f;
}

// The weapon in `hand` the torch may clip on (view::weaponMount, canClipOn).
[[nodiscard]] bool clipMount(int hand, view::WeaponMount& m)
{
    return view::weaponMount(hand, m) && canClipOn(m);
}

// Clipped on the gun, parallel to its barrel (round 21; before, hanging below like a foregrip): the lens a little behind
// the muzzle, the tube's axis just under the gun or beside it (findGunSpot; vr_flashlight_gun_forward, _up and _out move
// it, and the weapon's own Torch Forward, Up and Out), running back along the gun, its switch out to the side (away from
// the body), the beam where the gun aims; turned about its middle by the weapon's own Torch Pitch, Yaw and Roll.
[[nodiscard]] Pose gunPose(const view::WeaponMount& m, const GunSpot& spot)
{
    glm::vec3 fwd, right, up;
    hands::angleVectors(m.rot, fwd, right, up);
    const float       out  = m.mirrored ? -1.f : 1.f; // away from the body: right for the main hand
    const GunMountOwn own  = gunMountOwn(m);
    const glm::vec3   lens = m.muzzle + (fwd * (-lensBack + vr_flashlight_gun_forward.value + own.move.x) +
                                         up * (vr_flashlight_gun_up.value + own.move.y - spot.down) +
                                         right * (out * (spot.out + vr_flashlight_gun_out.value + own.move.z))) *
                                            units::metresToUnits();
    Pose              p    = poseFromAxes(glm::vec3{0.f}, fwd, up * out, right * out);
    p.pos                  = lens - p.rot * (shape().lens * units::worldScale());
    // Turned about its middle (the pose's origin): about the gun's up (yaw; +left), its right (pitch; +up) and the beam
    // (roll; +the top to the right), the yaw and roll mirrored to go out from the body.
    const glm::quat turn = glm::angleAxis(glm::radians(-own.turn.y * out), up) *
                           glm::angleAxis(glm::radians(own.turn.x), right) *
                           glm::angleAxis(glm::radians(own.turn.z * out), fwd);
    p.rot                = glm::normalize(turn * p.rot);
    // On the super shotgun's barrels broken open (his words 2026-11-12: it "seems like it goes through the barrel"):
    // carried down with them about the hinge, as they are drawn (decided by its lens: on the barrels, in front of the
    // hinge, or on the frame).
    glm::vec3 hinge;
    glm::mat3 down;
    if (view::ssgBarrelsCarry(m.hand, modelPointAt(p, shape().lens), hinge, down))
    {
        p.pos = hinge + down * (p.pos - hinge);
        p.rot = glm::normalize(glm::quat_cast(down) * p.rot);
    }
    return p;
}

// On the head (round 21): at a temple (side -1 left, 1 right), the lens level with the eyes and 3.5 cm over them, 8.5
// cm out to the side (vr_flashlight_head_forward, _up and _out move it), the tube running back along the side of the
// head, the switch out. The beam goes where the head looks, crossing the line of sight headAim ahead: lit from beside
// the eyes, not from them, the shadows read. Nothing of it is in view: behind the eyes, out at the side.
// Flatscreen play (his words 2026-12-01: the beam "annoyingly bobs up and down extremely in flatscreen first-person when the
// player is running ... By default it should be 2% of what it is now"): worn at the eyes, it rides the drawn view's own move
// and turn (the walk's bob, a step's easing, the bob's roll, a kick: flatplay::viewMove) but vr_flat_flashlight_bob of it.
// Before, it rode none: it stood on the pose's still eye while the view bobbed past it, the beam swinging across the screen.
[[nodiscard]] Pose headPose(const hands::State& s, float side)
{
    glm::vec3 head = s.head, angles = s.headAngles;
    if (glm::vec3 move, turn; flatplay::viewMove(s, move, turn))
    {
        const float ride = 1.f - za::clamp(vr_flat_flashlight_bob.value, 0.f, 1.f);
        head += move * ride;
        angles += turn * ride;
    }
    glm::vec3 fwd, right, up;
    hands::angleVectors(angles, fwd, right, up);
    const float     m2w  = bodyUnits();
    const glm::vec3 lens = head + (fwd * vr_flashlight_head_forward.value +
                                   right * (side * (0.085f + vr_flashlight_head_out.value)) +
                                   up * (0.035f + vr_flashlight_head_up.value)) *
                                      m2w;
    const glm::vec3 beam = glm::normalize(head + fwd * (headAim * units::metresToUnits()) - lens);
    glm::vec3       out  = right * side - beam * glm::dot(right * side, beam);
    out                  = glm::normalize(out);
    Pose p               = poseFromAxes(glm::vec3{0.f}, beam, glm::cross(out, beam), out);
    p.pos                = lens - p.rot * (shape().lens * units::worldScale());
    return p;
}

// The head's reach zone (round 21; the author's tuning notes: vr_flashlight_head_zone_*): where a held torch's middle
// clips it on the head, and where a hand takes it off. A ball at each temple and one at the forehead, moved forward, up
// and out (away from the head: to the side at the temples, ahead at the forehead), apart from the torch's own place
// there (headPose).
struct HeadZone
{
    glm::vec3 temple[2]; // the left's, the right's
    glm::vec3 forehead;
    float     radius; // world units
};

[[nodiscard]] HeadZone headZone(const hands::State& s)
{
    glm::vec3 fwd, right, up;
    hands::angleVectors(s.headAngles, fwd, right, up);
    const float m2w     = bodyUnits();
    const float forward = vr_flashlight_head_zone_forward.value, lift = vr_flashlight_head_zone_up.value,
                out = vr_flashlight_head_zone_out.value;
    HeadZone    z{};
    for (int i = 0; i < 2; i++)
    {
        const float side = i == 0 ? -1.f : 1.f;
        z.temple[i] = s.head + (right * (side * (0.085f + out)) + up * (0.035f + lift) + fwd * (forward - 0.03f)) * m2w;
    }
    z.forehead = s.head + (fwd * (0.07f + forward + out) + up * (0.06f + lift)) * m2w;
    z.radius   = za::fmax(vr_flashlight_head_zone_radius.value, 0.f) *
                 za::clamp(vr_flashlight_head_range.value, 0.25f, 4.f) * m2w;
    return z;
}

// Where on the head a held torch would clip on (the temple on its side) and how far its middle is from the zone there
// (world units); the forehead counts as the nearer temple.
[[nodiscard]] float headDistance(const hands::State& s, const Pose& lamp, float& side)
{
    glm::vec3 fwd, right, up;
    hands::angleVectors(s.headAngles, fwd, right, up);
    const glm::vec3 middle = modelPointAt(lamp, glm::vec3{0.f});
    side                   = glm::dot(middle - s.head, right) >= 0.f ? 1.f : -1.f;
    const HeadZone z       = headZone(s);
    return za::min(glm::distance(middle, z.temple[side > 0.f ? 1 : 0]), glm::distance(middle, z.forehead));
}

// The gun's reach zone (round 21; the author's tuning notes: vr_flashlight_gun_zone_*): where a held torch's middle
// clips it on the gun. A ball round the middle of the torch as it would sit there (gunPose: the muzzle, the fitted spot
// under or beside the gun, vr_flashlight_gun_forward/_up/_out and the weapon's own Torch Forward, Up and Out), moved
// along the gun, up and out (away from the body) by these metres, `radius` world units across
// (vr_flashlight_gun_zone_radius times vr_flashlight_gun_range). Before (NOTES.md vrfiringrange_2026-10-02_15-46-47) a
// capsule round the whole gun, from the hand to past the muzzle: the torch clipped on from a shotgun's butt.
struct GunZone
{
    glm::vec3 a, b; // the ends of its line (one point: a ball)
    float     radius;
    glm::vec3 along; // the gun's forward (the drawn ball's axis)
};

[[nodiscard]] GunZone gunZone(const view::WeaponMount& m, const GunSpot& spot)
{
    glm::vec3 fwd, right, up;
    hands::angleVectors(m.rot, fwd, right, up);
    const float     out   = m.mirrored ? -1.f : 1.f;
    const glm::vec3 shift = (fwd * vr_flashlight_gun_zone_forward.value + up * vr_flashlight_gun_zone_up.value +
                             right * (out * vr_flashlight_gun_zone_out.value)) *
                            units::metresToUnits();
    GunZone         z{};
    z.a = z.b = modelPointAt(gunPose(m, spot), glm::vec3{0.f}) + shift;
    z.radius  = za::fmax(vr_flashlight_gun_zone_radius.value, 0.f) *
                za::clamp(vr_flashlight_gun_range.value, 0.25f, 4.f) * units::metresToUnits();
    z.along   = fwd;
    return z;
}

// How far (world units) the lamp's middle is from the gun's zone's line (inside the zone: under its radius).
[[nodiscard]] float gunDistance(const Pose& lamp, const GunZone& z)
{
    const glm::vec3 middle = modelPointAt(lamp, glm::vec3{0.f});
    const glm::vec3 ab     = z.b - z.a;
    const float     len2   = glm::dot(ab, ab);
    const float     t      = len2 > 1e-4f ? za::clamp(glm::dot(middle - z.a, ab) / len2, 0.f, 1.f) : 0.f;
    return glm::distance(middle, z.a + ab * t);
}

// Intent (round 21). A fist clenched in a guard next to the stored lamp once switched it on and took it mid-fight (the
// author's recorded punches): a press takes, switches or unclips the lamp only when it is deliberate. The grip or
// trigger pressed from an open hand (under openBelow for at least openFor, the squeeze begun within squeezeWithin: a
// slow squeeze counts), and the hand about still at the lamp (under slowSpeed, and so for the last fastHold seconds).
constexpr float  openBelow     = 0.3f;
constexpr double openFor       = 0.15;
constexpr double squeezeWithin = 0.6;
constexpr float  slowSpeed     = 1.f; // metres per second (a punch is 2.75 and up)
constexpr double fastHold      = 0.15;

// The late grip (lateGrips): how long after the press the hand may still come to rest at the lamp (longer while a
// slowed hand catches up with its controller), how near the lamp the press must be (metres, plus that lag), how far
// back out from its nearest the hand may go, and the speed that is a punch, not a reach (none just before the press).
constexpr double lateFor    = 0.39; // (his note 2026-11-02: 0.6 less 35%)
constexpr float  lateReach  = 0.25f;
constexpr float  lateBack   = 0.1f;
constexpr float  punchSpeed = 2.5f;
constexpr double punchHold  = 0.3;
constexpr float  lateLag    = 0.02f; // metres a slowed hand is behind its controller that count as still catching up

// A point relative to the body: from the play space's pivot (the player's box and the lean), turned back by its turn
// (the thumbsticks' walk and turn do not move it).
[[nodiscard]] glm::vec3 bodyLocal(const hands::State& s, const glm::vec3& p)
{
    return hands::rotateYaw(p - (s.playerOrigin + s.lean), -s.turnYaw);
}

// Where the lamp is for the hands `s`: as last placed, moved with the body since (the play space's pivot and turn).
// The view places it once a frame; the buttons and the late grip run before the next frame's view, on the hands of that
// frame: the thumbsticks have moved the body (and the hands) since (round 21, "grabbing on the move").
[[nodiscard]] Pose lampFor(const hands::State& s)
{
    if (!st().placed || !s.valid || st().mode == Mode::Returning)
    {
        return st().pose;
    }
    const glm::quat turn = glm::angleAxis(glm::radians(s.turnYaw - st().placedYaw), glm::vec3{0.f, 0.f, 1.f});
    return {s.playerOrigin + s.lean + turn * (st().pose.pos - st().placedPivot), glm::normalize(turn * st().pose.rot)};
}

// A hand's speed in the player's real metres per second: in slow motion the hands' velocities are the game's
// (timescale::filterHands: sped up by 1 over the scale; timescale::handScale).
[[nodiscard]] float realSpeed(const hands::State& s, int hand)
{
    return s.valid ? glm::length(s.vel[hand]) * timescale::handScale() : 0.f;
}

// Once a frame: the hands' analog grip and trigger and their speed, for deliberate(). In the player's real time and
// speeds (realtime, realSpeed): in slow motion a hand at 0.3 m/s was "moving" at a scale of 0.3, and vr_gametime
// stretched the holds 3 times (round 21, "Flashlight: lit, gripped, nothing").
void noteIntent(const hands::State& s)
{
    const InputState& in = tracking().input;
    for (int hand = 0; hand < 2; hand++)
    {
        const float values[2] = {in.hands[hand].gripValue, in.hands[hand].triggerValue};
        for (int k = 0; k < 2; k++)
        {
            if (values[k] < openBelow)
            {
                if (st().openSince[hand][k] < 0.0)
                {
                    st().openSince[hand][k] = realtime;
                }
                st().openFrom[hand][k]  = st().openSince[hand][k];
                st().openUntil[hand][k] = realtime;
            }
            else
            {
                st().openSince[hand][k] = -1.0;
            }
        }
        // Fast by the runtime's velocity, or by where it is drawn from frame to frame (a jump: the tracking regained,
        // a recorded take starting with the hand already somewhere). On the body, as the velocity is: the player's
        // own movement (the thumbsticks' walk and turn, a teleport) moves the lamp with the hand (round 21, "grabbing
        // on the move": in the world, a walk was a hand always moving, and no press took the lamp).
        const glm::vec3 local  = bodyLocal(s, s.pos[hand]);
        const float     dt     = static_cast<float>(realtime - st().lastPosTime);
        const bool      jumped = st().lastPosTime >= 0.0 && dt > 0.f && dt < 0.25f &&
                                 glm::distance(local, st().lastPos[hand]) / units::metresToUnits() >=
                                     slowSpeed * za::max(dt, 1.f / 90.f);
        const float     speed  = realSpeed(s, hand);
        if (s.valid && (speed >= slowSpeed || jumped))
        {
            st().fastUntil[hand] = realtime + fastHold;
        }
        if (speed >= punchSpeed)
        {
            st().punchUntil[hand] = realtime + punchHold;
        }
        st().lastPos[hand] = local;
    }
    const float dtTurn  = static_cast<float>(realtime - st().lastPosTime);
    const float turned  = s.turnYaw - st().lastTurnYaw;
    const float wrapped = turned > 180.f ? turned - 360.f : turned < -180.f ? turned + 360.f : turned;
    st().turnRate       = st().lastPosTime >= 0.0 && dtTurn > 0.f ? wrapped / dtTurn : 0.f;
    st().lastTurnYaw    = s.turnYaw;
    st().lastPosTime    = s.valid ? realtime : -1.0;
}

// Whether `hand` is still on the hands `s` (see noteIntent).
[[nodiscard]] bool still(const hands::State& s, int hand)
{
    return realtime >= st().fastUntil[hand] && realSpeed(s, hand) < slowSpeed;
}

// Whether `hand`'s grip (k 0) or trigger (k 1), pressed now, was pressed from an open hand (see noteIntent).
[[nodiscard]] bool pressedOpen(int hand, int k)
{
    return st().openUntil[hand][k] - st().openFrom[hand][k] >= openFor &&
           realtime - st().openUntil[hand][k] <= squeezeWithin;
}

// Whether a press of `b` by `hand` is deliberate (see noteIntent): the hand still, and for the grip and the trigger,
// pressed from an open hand. Why not, for developer 1.
[[nodiscard]] bool deliberate(int hand, Button b)
{
    if (!still(hands::current(), hand))
    {
        Con_DPrintf("torch press ignored: the %s hand moving\n", hand == HAND_MAIN ? "main" : "off");
        return false;
    }
    if (b == Button::Secondary)
    {
        return true;
    }
    const int  k      = b == Button::Grip ? 0 : 1;
    const bool opened = pressedOpen(hand, k);
    if (!opened)
    {
        Con_DPrintf("torch press ignored: the %s hand's %s not from an open hand\n",
                    hand == HAND_MAIN ? "main" : "off",
                    k == 0 ? "grip" : "trigger");
    }
    return opened;
}

// Whether a hand holds no weapon (the "fist" or no weapon at all); it may carry a box.
[[nodiscard]] bool weaponless(int hand)
{
    const int slot = weapons::heldSlot(hand);
    return slot < 0 || slot == weapons::fistSlot();
}

// Whether a hand holds nothing: no weapon, and carrying nothing (held::handEmpty's box, gib or torch either).
[[nodiscard]] bool handEmpty(int hand)
{
    return weaponless(hand) && held::handEmpty(hand) && !lighter::held(hand);
}

// Whether a hand is at the lamp: near its axis, anywhere from the tail to the lens (a long torch is taken by its
// tube or by its head).
// How far a hand is from the lamp's axis, from the tail to the lens (units).
[[nodiscard]] float lampDistance(const hands::State& s, int hand)
{
    const Pose      lamp = lampFor(s);
    const glm::vec3 a    = modelPointAt(lamp, shape().cap);
    const glm::vec3 ab   = modelPointAt(lamp, shape().lens) - a;
    const float     t    = za::clamp(glm::dot(s.pos[hand] - a, ab) / za::max(glm::dot(ab, ab), 1e-4f), 0.f, 1.f);
    return glm::distance(s.pos[hand], a + ab * t);
}

[[nodiscard]] bool handNear(const hands::State& s, int hand)
{
    if (!st().placed || !s.valid)
    {
        return false;
    }
    return lampDistance(s, hand) < grabReach() * units::metresToUnits();
}

// Whether a hand is at the head torch, to take it off: at the lamp, or its fist (where the torch's middle is when that
// hand holds it) in the head's zone on the torch's side (vr_flashlight_head_zone_*: the zone that clips it on).
[[nodiscard]] bool handAtHeadTorch(const hands::State& s, int hand)
{
    if (!st().placed || !s.valid || st().mode != Mode::OnHead)
    {
        return false;
    }
    const HeadZone  z    = headZone(s);
    const glm::vec3 fist = modelPointAt(handPose(s, hand), glm::vec3{0.f});
    return handNear(s, hand) || glm::distance(fist, z.temple[st().headSide > 0.f ? 1 : 0]) < z.radius;
}

// Whether a hand is at the lamp where it is (on the head: handAtHeadTorch).
[[nodiscard]] bool handAt(const hands::State& s, int hand)
{
    return st().mode == Mode::OnHead ? handAtHeadTorch(s, hand) : handNear(s, hand);
}

// Whether `hand` can take the torch from the other hand holding it: empty, holding nothing in the game either, and at
// the torch or with the hands together (the weapons' hand switch spot, vr_body.cpp).
[[nodiscard]] bool canTakeOver(const hands::State& s, int hand)
{
    if (!handEmpty(hand) || held::heldEntity(hand) != 0 || !s.valid)
    {
        return false;
    }
    return handNear(s, hand) || glm::distance(s.pos[HAND_OFF], s.pos[HAND_MAIN]) < 5.f;
}

// Whether a hand is at the other hand's weapon where the game would take it in both hands (vr_twohand.cpp's own rules),
// and nearer it than the lamp's axis (the nearest wins): on its surface where gripping holds it anywhere
// (vr_weapon_grab_anywhere: the view's candidate, the fist touching it); at its fitted two-handed grip (s.grip2H,
// within 8 units less its bias); with no fitted grip (a gun held anywhere along it) or a sword (its blade), within
// gunReach of its line from the hand to the muzzle or the tip. A weapon the other hand may not hold (Two-Handed: Not
// Allowed: the dagger by default) is taken by its surface only. Before 2026-11-15 the line ran from 30 cm behind the
// hand whatever the weapon (a gun held one-handed at the chest kept the hand from the torch 30 cm away), and a weapon
// with no fitted grip won anywhere 5-25 units from its hand, even one never held in two (the dagger: the torso's torch
// could not be taken at all; his notes start_2026-11-14_23-38-09, vrtesthall_2026-11-15_00-10-19).
[[nodiscard]] bool otherWeaponNear(const hands::State& s, int hand)
{
    const int other = 1 - hand;
    if (weaponless(other))
    {
        return false;
    }
    if (twohand::onOtherWeapon(hand))
    {
        return true;
    }
    if (twohand::forbidden(other))
    {
        return false;
    }
    const float lamp = st().placed ? lampDistance(s, hand) : 1e9f;
    if (s.grip2HValid[other])
    {
        // (vr_twohand.cpp: within 5.5 units of the grip, less its bias; here with a margin.)
        const glm::vec3 from = s.grip2HPalm[other] ? hands::palmPoint(s, hand) : s.pos[hand];
        const float     d    = glm::distance(from, s.grip2H[other]) - s.grip2HBias[other];
        if (d < 8.f && d < lamp)
        {
            return true;
        }
        if (!twohand::swordHeld(other))
        {
            return false;
        }
    }
    view::WeaponMount m;
    if (!view::weaponMount(other, m))
    {
        return false;
    }
    const glm::vec3 ab = m.muzzle - m.pos;
    if (glm::dot(ab, ab) < 1e-6f)
    {
        return false;
    }
    const float t = za::clamp(glm::dot(s.pos[hand] - m.pos, ab) / glm::dot(ab, ab), 0.f, 1.f);
    const float d = glm::distance(s.pos[hand], m.pos + ab * t);
    return d < gunReach * units::metresToUnits() && d < lamp;
}

// Whether the game's grip wins over the stored lamp's for a hand at it: at the other hand's weapon (holding it with
// both: a two-handed sword held low reaches the belt), or at a hotspot (s.hotspot): the other weapon's two-handed grip,
// passing a weapon between the hands, the handle of a gun carried by its foregrip; or nearer a holster whose reach
// it is in (a draw).
[[nodiscard]] bool gameGripWins(const hands::State& s, int hand)
{
    if (otherWeaponNear(s, hand))
    {
        return true;
    }
    body::Holster holster;
    bool          ammoPouch = false;
    switch (s.hotspot[hand])
    {
        case body::HS_NONE:
            return false;
        // The two-handed grip's hotspot is anywhere 5-25 units from the other hand: where on the other weapon the game
        // takes it is otherWeaponNear's (above), by the weapon's own grips; the hotspot alone never wins (round 21: a
        // gun held at the ready kept the other hand from the belt's torch; 2026-11-15: a weapon with no fitted grip,
        // the dagger, kept it from the torch at all).
        case body::HS_OFFHAND_2H_GRAB:
        case body::HS_MAINHAND_2H_GRAB:
            return false;
        case body::HS_HAND_SWITCH:
        case body::HS_MAGAZINE: // (the other gun's magazine: held)
        case body::HS_CARRIED_GRIP:
            return !weaponless(1 - hand); // (with nothing in the other hand, nothing to take)
        case body::HS_LEFT_SHOULDER_HOLSTER:
            holster = body::LeftShoulder;
            break;
        case body::HS_RIGHT_SHOULDER_HOLSTER:
            holster = body::RightShoulder;
            break;
        case body::HS_LEFT_HIP_HOLSTER:
            holster = body::LeftHip;
            break;
        case body::HS_RIGHT_HIP_HOLSTER:
            holster = body::RightHip;
            break;
        case body::HS_LEFT_UPPER_HOLSTER:
            holster = body::LeftUpper;
            break;
        case body::HS_RIGHT_UPPER_HOLSTER:
            holster = body::RightUpper;
            break;
        case body::HS_GRENADE_POUCH:
            holster = body::HolsterCount;
            break; // (the pouch: nearer than the torch, a grenade)
        case body::HS_AMMO_POUCH:
            holster   = body::HolsterCount;
            ammoPouch = true;
            break; // (the ammo pouch: a round)
        default:
            return false;
    }
    const Pose      lamp = lampFor(s);
    const glm::vec3 a    = modelPointAt(lamp, shape().cap);
    const glm::vec3 ab   = modelPointAt(lamp, shape().lens) - a;
    const float     t    = za::clamp(glm::dot(s.pos[hand] - a, ab) / za::max(glm::dot(ab, ab), 1e-4f), 0.f, 1.f);
    const glm::vec3 spot = ammoPouch                       ? body::ammoPouchPosition(s)
                           : holster == body::HolsterCount ? body::pouchPosition(s)
                                                           : body::holsterPosition(s, holster);
    return glm::distance(s.pos[hand], spot) < glm::distance(s.pos[hand], a + ab * t);
}

// Whether a press of `hand` reaches the lamp where it is, not held (on the body, on its way home, on the head; on a
// gun, the free hand): at it, and not where the game's grip wins (Mounted, Returning: a holster, the other hand's
// weapon). What lights it up for that hand, and what the press checks: on the hands the game reads (hands::current()
// between frames, st().game in the view), so that a lamp lit is always a lamp taken.
[[nodiscard]] bool reachesLamp(const hands::State& s, int hand)
{
    if (st().mode == Mode::Held || hand == st().gunHand || !handAt(s, hand))
    {
        return false;
    }
    return (st().mode != Mode::Mounted && st().mode != Mode::Returning) || !gameGripWins(s, hand);
}

// One of its sounds at a point of it (the switch's clicks at the switch, the clamp's at its middle): heard from the
// lamp, wherever it is (from the head before it has been placed).
void sound(const char* name, const glm::vec3& point)
{
    if (!st().placed)
    {
        S_LocalSound(name);
        return;
    }
    if (sfx_t* sfx = S_PrecacheSound(name))
    {
        const glm::vec3 p = modelPointAt(st().pose, point);
        vec3_t          org{p.x, p.y, p.z};
        S_StartSound(soundEntity, 1, sfx, org, 1.f, 1.f);
    }
}

void toggle(int hand)
{
    st().on = !st().on;
    Con_DPrintf("flashlight: %s\n", st().on ? "on" : "off");
    sound(st().on ? "vr/flashlight_on.wav" : "vr/flashlight_off.wav", shape().switchAt);
    if (hand >= 0)
    {
        haptics::pulse(hand, 0.03f, 0.55f);
    }
}

// The grip a hand takes the torch in (no spin: it is taken so):
// - from the belt, always the overhead one: the torch hangs there lens down, and a hand coming down on it from above
//   closes round it that way (the author's note);
// - off the head or a gun, whichever keeps its beam nearer where it points now (the torch goes on shining ahead from
//   the temple, or along the barrel, rather than turning over as it comes into the hand).
void chooseGrip(int hand)
{
    bool        overhead = true;
    const char* why      = "from the belt";
    const bool  passed   = st().mode == Mode::Held || (st().mode == Mode::Returning && st().releasedBy == 1 - hand &&
                                                       vr_gametime - st().releasedAt < catchWindow);
    if (st().mode == Mode::OnHead || st().mode == Mode::OnGun || passed)
    {
        const hands::State& s    = hands::current();
        const glm::vec3     beam = st().pose.rot * glm::vec3{1.f, 0.f, 0.f};
        const float         low  = glm::dot(beam, handPoseTurned(s, hand, 0.f).rot * glm::vec3{1.f, 0.f, 0.f});
        const float         high = glm::dot(beam, handPoseTurned(s, hand, 1.f).rot * glm::vec3{1.f, 0.f, 0.f});
        overhead                 = high > low;
        why                      = passed                      ? "from the other hand, nearer its beam"
                                   : st().mode == Mode::OnHead ? "off the head, nearer its beam"
                                                               : "off the gun, nearer its beam";
    }
    st().overhead[hand] = overhead;
    st().flipAt[hand]   = -10.0;
    Con_DPrintf("flashlight: %s grip (%s)\n", overhead ? "overhead" : "low", why);
}

// Taken from the belt or on its way home: a soft knock of the hand closing round it (NOTES.md vrfiringrange_2026-10-02_
// 15-42-04: a cue that it was grabbed; none on hover). Off the head or a gun, the clamp's own sound plays instead.
void take(int hand)
{
    Con_DPrintf("flashlight: taken in the %s hand\n", hand == HAND_MAIN ? "main" : "off");
    if (st().mode == Mode::Mounted || st().mode == Mode::Returning)
    {
        sound("vr/flashlight_grab.wav", glm::vec3{0.f});
    }
    chooseGrip(hand);
    st().mode   = Mode::Held;
    st().holder = hand;
    haptics::pulse(hand, 0.05f, 0.45f);
}

// Into the other hand, from the hand holding it (or just let go of): switched as it was, in the grip nearer its beam
// (chooseGrip), eased from where it was onto the new grip over handOverTime; no trip to the belt.
// `p` eased from `from` (where it was, relative to `p`) onto `p`, over `seconds` since `at` (smoothstep).
void easeFrom(Pose& p, const Pose& from, double at, float seconds)
{
    const float k = seconds > 0.f ? static_cast<float>(vr_gametime - at) / seconds : 1.f;
    if (k >= 1.f)
    {
        return;
    }
    const float e = k <= 0.f ? 0.f : k * k * (3.f - 2.f * k);
    p.pos += p.rot * (from.pos * (1.f - e));
    p.rot = glm::normalize(p.rot * glm::slerp(from.rot, glm::quat{1.f, 0.f, 0.f, 0.f}, e));
}

// Clipped on (clipOn, clipOnHead): the drawn torch eases onto its place from where it was (State::clipFrom).
void startClipEase()
{
    st().clipAt      = vr_gametime;
    st().clipPending = st().placed;
}

void handOver(const hands::State& s, int hand)
{
    const Pose from = lampFor(s);
    Con_DPrintf("flashlight: passed to the %s hand (%s)\n", hand == HAND_MAIN ? "main" : "off", st().on ? "on" : "off");
    if (st().mode == Mode::Held)
    {
        haptics::pulse(st().holder, 0.03f, 0.3f);
    }
    sound("vr/flashlight_grab.wav", glm::vec3{0.f}); // (taken by the other hand: the same cue)
    chooseGrip(hand);
    st().mode           = Mode::Held;
    st().holder         = hand;
    const Pose      to  = handPose(s, hand);
    const glm::quat inv = glm::inverse(to.rot);
    st().handOverFrom   = {inv * (from.pos - to.pos), glm::normalize(inv * from.rot)};
    st().handOverAt     = vr_gametime;
    haptics::pulse(hand, 0.05f, 0.45f);
}

void letGo(const hands::State& s, const Pose& mount, bool thrown = false)
{
    const int hand  = st().holder;
    st().mode       = Mode::Returning;
    st().holder     = -1;
    st().releasedBy = hand;
    st().releasedAt = vr_gametime;
    const Pose from = lampFor(s);
    BeltSlot   belt{};
    const bool docking = thrown && hand >= 0 && beltSlot(s, belt) &&
                         magholster::returningToBelt(beltRatio(belt, s.pos[hand]));
    st().flight.release(hand, from.pos, from.rot, thrown && s.valid && !docking);
    // Far away (a teleport, a respawn): straight home.
    if (glm::distance(from.pos, mount.pos) > 2.5f * units::metresToUnits())
    {
        st().mode = Mode::Mounted;
    }
}

// B/Y with the torch in the hand, away from a gun: the other grip (see handPose), with a click and a light buzz.
void flip(int hand)
{
    // A flip during a flip turns back from where the spin is.
    const float was       = turnedAt(hand, vr_gametime);
    st().overhead[hand]   = !st().overhead[hand];
    const float remaining = st().overhead[hand] ? 1.f - was : was; // of the way still to go, eased
    st().flipAt[hand]     = vr_gametime - flipTime * (1.f - remaining);
    Con_DPrintf("flashlight: %s grip in the %s hand\n",
                st().overhead[hand] ? "overhead" : "low",
                hand == HAND_MAIN ? "main" : "off");
    sound("vr/flashlight_flip.wav", glm::vec3{0.f});
    haptics::pulse(hand, 0.025f, 0.3f);
}

// Once a frame (voice note vrfiringrange 17:28): a sharp flick of the wrist up or down turns the torch held in a hand
// over, as its B/Y does (flip), where B/Y would (away from the other hand's gun and the head). The wrist's turn is
// measured from frame to frame on the body (the play space's turn taken out, as bodyLocal), in the player's real time:
// a flick is the hand turning about its own right (pitch: up or down) at vr_flashlight_flick_speed or more, that turn
// most of the hand's whole turn (a twist of the wrist or a wave to the side doesn't count), the hand itself slower than
// vr_flashlight_flick_max_move (a swing or a punch never flicks). One flick per vr_flashlight_flick_cooldown, and the
// wrist must slow below half the speed before the next (the wrist coming back is not a second flick).
void flickFlip(const hands::State& s)
{
    const double now   = realtime;
    const float  dt    = static_cast<float>(now - st().flickTime);
    const bool   have  = s.valid && st().flickTime >= 0.0 && dt > 1e-4f && dt <= 0.1f;
    const float  speed = za::max(1.f, vr_flashlight_flick_speed.value);
    for (int hand = 0; hand < 2; hand++)
    {
        glm::vec3 fwd, right, up;
        hands::angleVectors(s.rot[hand], fwd, right, up);
        fwd                     = hands::rotateYaw(fwd, -s.turnYaw);
        right                   = hands::rotateYaw(right, -s.turnYaw);
        up                      = hands::rotateYaw(up, -s.turnYaw);
        const glm::vec3 lastFwd = st().flickFwd[hand], lastUp = st().flickUp[hand];
        st().flickFwd[hand] = fwd;
        st().flickUp[hand]  = up;
        if (!have)
        {
            continue;
        }
        // The turn since the last frame: its axis times its angle (radians), on the body.
        const glm::mat3 before{lastFwd, glm::cross(lastUp, lastFwd), lastUp};
        const glm::mat3 after{fwd, glm::cross(up, fwd), up};
        glm::quat       q = glm::quat_cast(after * glm::transpose(before));
        if (q.w < 0.f)
        {
            q = -q;
        }
        const float     angle = 2.f * glm::acos(za::clamp(q.w, -1.f, 1.f));
        const glm::vec3 axis{q.x, q.y, q.z};
        const float     axisLen = glm::length(axis);
        const glm::vec3 turn    = axisLen > 1e-6f ? axis * (angle / axisLen) : glm::vec3{0.f};
        const float pitchRate = glm::degrees(glm::dot(turn, right)) / dt; // degrees a second about the hand's right (<0: up)
        const float totalRate = glm::degrees(glm::length(turn)) / dt;
        const float rate      = za::fabs(pitchRate);
        const bool  holding   = st().mode == Mode::Held && st().holder == hand;
        if (holding && vr_flashlight_flick_debug.value >= 2.f)
        {
            Con_Printf("flashlight flick: %s hand pitch %+.0f deg/s of %.0f, moving %.2f m/s\n",
                       hand == HAND_MAIN ? "main" : "off",
                       pitchRate,
                       totalRate,
                       realSpeed(s, hand));
        }
        if (rate < 0.5f * speed)
        {
            st().flickArmed[hand] = true;
        }
        if (rate < speed || !st().flickArmed[hand] || !holding || vr_flashlight_flick.value == 0.f ||
            !handsource::gestures(hand))
        {
            continue;
        }
        st().flickArmed[hand] = false; // this turn is judged once, whatever comes of it
        const char* refused = angle > glm::radians(120.f) ? "a jump (tracking)"
                              : rate < 0.7f * totalRate   ? "not up or down (a twist or a wave)"
                              : realSpeed(s, hand) > vr_flashlight_flick_max_move.value ? "the hand moving (a swing)"
                              : now - st().flickAt[hand] < vr_flashlight_flick_cooldown.value ? "too soon after the last"
                              : st().nearGun || st().nearHead ? "at a gun or the head"
                                                              : nullptr;
        if (vr_flashlight_flick_debug.value)
        {
            Con_Printf("flashlight flick: %s hand %s at %+.0f deg/s (of %.0f), moving %.2f m/s: %s\n",
                       hand == HAND_MAIN ? "main" : "off",
                       pitchRate < 0.f ? "up" : "down",
                       pitchRate,
                       totalRate,
                       realSpeed(s, hand),
                       refused ? refused : "flipped");
        }
        if (!refused)
        {
            st().flickAt[hand] = now;
            flip(hand);
        }
    }
    st().flickTime = s.valid ? now : -1.0;
}

void clipOn(int gunHand, const view::WeaponMount& m)
{
    const int hand = st().holder;
    st().mode      = Mode::OnGun;
    st().holder    = -1;
    st().gunHand   = gunHand;
    st().gunModel  = m.model;
    st().gunSlot   = m.slot;
    st().gunSpot   = findGunSpot(m);
    st().nearGun   = false;
    startClipEase();
    Con_DPrintf("flashlight: clipped on the %s hand's gun\n", gunHand == HAND_MAIN ? "main" : "off");
    sound("vr/flashlight_attach.wav", glm::vec3{0.f});
    haptics::pulse(gunHand, 0.04f, 0.6f);
    if (hand >= 0)
    {
        haptics::pulse(hand, 0.04f, 0.6f);
    }
}

// Round 21: held at the head, B/Y clips it at the temple there: the gun's clamp's click and buzz.
void clipOnHead(float side)
{
    const int hand = st().holder;
    st().mode      = Mode::OnHead;
    st().holder    = -1;
    st().headSide  = side;
    st().nearHead  = false;
    startClipEase();
    Con_DPrintf("flashlight: on the head, the %s temple\n", side < 0.f ? "left" : "right");
    sound("vr/flashlight_attach.wav", glm::vec3{0.f});
    if (hand >= 0)
    {
        haptics::pulse(hand, 0.04f, 0.6f);
    }
}

// Off the head: into `hand` (its grip held at the lamp), or else back to the belt on its cord.
void clipOffHead(const hands::State& s, int hand)
{
    Con_DPrintf("flashlight: off the head, %s\n", hand >= 0 ? "into the hand" : "back to the belt");
    sound("vr/flashlight_detach.wav", glm::vec3{0.f});
    if (hand >= 0)
    {
        take(hand);
        return;
    }
    st().holder = -1;
    letGo(s, mountPose(s));
}

// An empty hand's grip at the lamp, not held (on the body, on its way home, on the head): into that hand.
void gripTake(const hands::State& s, int hand)
{
    if (st().mode == Mode::OnHead)
    {
        clipOffHead(s, hand);
        return;
    }
    // Caught on its way home just after the other hand let it go: passed over, not taken afresh.
    if (st().mode == Mode::Returning && st().releasedBy == 1 - hand && vr_gametime - st().releasedAt < catchWindow)
    {
        handOver(s, hand);
        return;
    }
    take(hand);
}

// A grip press the lamp didn't take (button): a late grip (lateGrips) if it may yet. On the head only: the empty hand
// pressed from open, not just punching, within lateReach of the lamp (plus a slowed hand's lag behind its controller:
// where the player's hand already is). On the belt a hand arriving closed takes nothing (round 26, his call).
void startLate(const hands::State& s, int hand)
{
    st().lateUntil[hand] = -1.0;
    if (st().mode == Mode::Held || st().mode == Mode::OnGun || hand == st().gunHand || !s.valid || !handEmpty(hand) ||
        held::heldEntity(hand) != 0)
    {
        return;
    }
    const float m2u = units::metresToUnits();
    const float d   = lampDistance(s, hand);
    if (onBelt())
    {
        return;
    }
    if (realtime < st().punchUntil[hand] || !pressedOpen(hand, 0))
    {
        return;
    }
    if (d > (lateReach * grabReach() / reach + timescale::handLag(CL_SeatIndex(), hand)) * m2u &&
        !(st().mode == Mode::OnHead && handAt(s, hand)))
    {
        return;
    }
    st().lateUntil[hand]   = realtime + lateFor;
    st().latePressed[hand] = realtime;
    st().lateNearest[hand] = d;
    Con_DPrintf("flashlight: the %s hand's grip may take it late (%.0f cm off)\n",
                hand == HAND_MAIN ? "main" : "off",
                d / m2u * 100.f);
}

// Off the gun: into `hand` (its grip held at the lamp), or else back to the belt on its cord.
void clipOff(const hands::State& s, int hand)
{
    const int gunHand = st().gunHand;
    st().gunHand      = -1;
    st().gunModel     = nullptr;
    Con_DPrintf("flashlight: off the gun, %s\n", hand >= 0 ? "into the other hand" : "back to the belt");
    sound("vr/flashlight_detach.wav", glm::vec3{0.f});
    if (gunHand >= 0)
    {
        haptics::pulse(gunHand, 0.03f, 0.4f);
    }
    if (hand >= 0)
    {
        take(hand);
        return;
    }
    st().holder = -1; // letGo flies it home from where it is, with no throw
    letGo(s, mountPose(s));
}

void killLight(int key)
{
    for (dlight_t& dl : cl_dlights)
    {
        if (dl.key == key)
        {
            dl.die    = 0.f;
            dl.radius = 0.f;
        }
    }
}


void killLights()
{
    for (int key : {keySpot, keySpill, keyLamp})
    {
        killLight(key);
    }
    seatLamp().beamNow.lit = false;
    beam().visible         = false;
    st().beamLength        = -1.f;
}

// Only the spot light may cast shadows, with vr_flashlight_shadows.
dlight_t* light(int key, const glm::vec3& at, float radius, const glm::vec3& color)
{
    dlight_t* dl  = CL_AllocDlight(key);
    dl->origin[0] = at.x;
    dl->origin[1] = at.y;
    dl->origin[2] = at.z;
    dl->radius    = radius;
    dl->minlight  = 0.f;
    dl->die       = static_cast<float>(cl.time) + 0.1f;
    // Quake's falloff (vr_dlight_falloff 0) gives (radius - distance) / 256 of the colour: scaled to
    // about as bright as DarkPlaces' close by, whatever the radius.
    const float k = vr_dlight_falloff.value != 0.f ? 1.f : 200.f / za::max(radius, 1.f);
    dl->color[0]  = color.x * k;
    dl->color[1]  = color.y * k;
    dl->color[2]  = color.z * k;
    // No DarkPlaces boost. The spot light's angle term is softened (a quarter of its light whatever the
    // angle, in its cone): floors and walls the beam grazes are not much darker than what faces it.
    lighting::dlightLook(dl, key == keySpot ? 0.25f : 0.f, 0.f);
    if (key != keySpot || !vr_flashlight_shadows.value)
    {
        lighting::dlightNoShadow(dl);
    }
    return dl;
}

// flashbeam: what shaping the visible beams costs the CPU, since the last vr_flashlight_beam_cost (yours, and the
// other players'): how many were shaped, their time and their fresh traces. A debug report's.
struct BeamCost
{
    int    shapes[2]{};
    int    traces[2]{};
    double seconds[2]{};
} beamCost; // seat-shared: vr_flashlight_beam_cost's tally, every seat's beams together

// Shapes the visible beam for this frame (see Beam): from the lens to where the beam lands, `dist`
// away, fading out before it (or in the air, when it lands nowhere near). Into `b`, with the traces kept in `traces`
// (yours: lightBeam, `who` 0; another player's: drawOther, `who` 1), as strong as `strength` (0..1).
void shapeBeam(int   who,
               Beam& b,
               BeamTrace (&traces)[beamRings][beamSides],
               const BeamQuality& quality,
               float              strength,
               const Pose&        p,
               const glm::vec3&   lens,
               const glm::vec3&   dir,
               float              dist,
               const glm::vec3&   color)
{
    QVR_PROFILE("flashlight beam");
    const float m2u = units::metresToUnits();
    // Past 10 m or so the light in the air is too thin to see.
    const float length = za::min(dist - 1.f, 10.f * m2u);
    b.visible          = strength > 0.f && length > 0.1f * m2u;
    if (!b.visible)
    {
        return;
    }
    const double started = Sys_DoubleTime();
    beamCost.shapes[who]++;

    b.dir                = dir;
    b.color              = color * (strength * beamGain);
    const glm::vec3 left = p.rot * glm::vec3{0.f, 1.f, 0.f};
    const glm::vec3 up   = p.rot * glm::vec3{0.f, 0.f, 1.f};
    for (int j = 0; j < beamSides; j++)
    {
        const float a = 6.2831853f * static_cast<float>(j) / beamSides;
        b.around[j]   = left * za::cos(a) + up * za::sin(a);
    }

    const auto  tracedSide = [&](int j) { return j % quality.sideStep == 0; };
    const auto  tracedRing = [&](int i) { return i >= 1 && ((i - 1) % quality.ringStep == 0 || i == beamRings - 1); };
    const float lensR      = shape().lensRadius * units::worldScale();
    for (int i = 0; i < beamRings; i++)
    {
        // The rings closer together near the lens, where the most changes.
        const float t = static_cast<float>(i) / (beamRings - 1);
        const float d = length * t * t;
        b.axis[i]     = lens + dir * d;
        b.radius[i]   = lensR + d * spread;

        // The light thins as it spreads (less of it on each bit of air); the last third fades out.
        const float thin = 1.f / (1.f + d / (0.5f * m2u));
        const float end  = glm::smoothstep(0.f, 1.f, za::min(1.f, (1.f - t * t) / 0.35f));
        b.glow[i]        = thin * end;

        // Where a wall cuts the cone, looked for a little past it (to fade out before a wall just
        // beyond the cone, too): on the traced rings and sides (the quality's), the other sides in between.
        if (i == 0)
        {
            za::fill(b.reach[i], beamLookPast);
            continue;
        }
        if (!tracedRing(i))
        {
            continue; // (below, once the next ring is done)
        }
        for (int j = 0; j < beamSides; j += quality.sideStep)
        {
            const glm::vec3 from  = b.axis[i];
            const glm::vec3 to    = from + b.around[j] * (b.radius[i] * beamLookPast);
            BeamTrace&      t     = traces[i][j];
            const float     still = za::max(0.1f, 0.01f * glm::distance(from, to));
            if (!quality.reuse || t.time < 0.0 || vr_gametime - t.time > reuseSeconds || vr_gametime < t.time ||
                glm::distance(from, t.from) > still || glm::distance(to, t.to) > still)
            {
                t = {from, to, beamLookPast * worldtrace::line(from, to), vr_gametime};
                beamCost.traces[who]++;
            }
            b.reach[i][j] = t.reach;
        }
        for (int j = 0; j < beamSides; j++)
        {
            if (!tracedSide(j))
            {
                const int before = j - j % quality.sideStep, after = (before + quality.sideStep) % beamSides;
                b.reach[i][j] = 0.5f * (b.reach[i][before] + b.reach[i][after]);
            }
        }
    }
    // The rings in between: the mean of the traced ones either side.
    for (int i = 1; i < beamRings; i++)
    {
        if (!tracedRing(i))
        {
            for (int j = 0; j < beamSides; j++)
            {
                b.reach[i][j] = 0.5f * (b.reach[i - 1][j] + b.reach[i + 1][j]);
            }
        }
    }
    beamCost.seconds[who] += Sys_DoubleTime() - started;
}

// The beam: a spot light at the lens, lighting everything in its cone per pixel (the world, doors,
// monsters, pickups, hands), shadowed by its own perspective shadow map (vr_flashlight_shadows); a
// faint unshadowed spill cone round it, as a real torch's reflector gives; a faint glow at the lamp.
// No trace places the light, so nothing pops as the beam crosses an edge: the one trace left only
// sets how far the visible beam reaches, eased over time.
// The beam's three lights (the spot, its spill, the glow at the lamp) of a torch at `p` reaching `range`, under the
// keys `keys` (spot, spill, lamp): yours (lightBeam) and another player's (drawOther: never shadowed, `others`).
void beamLights(const Pose& p, float range, const int (&keys)[3], bool others)
{
    const glm::vec3 lens = modelPointAt(p, shape().lens);
    const glm::vec3 dir  = p.rot * glm::vec3{1.f, 0.f, 0.f};
    const glm::vec3 at   = lens + dir * 0.25f; // just out of the lens
    const float     base = za::max(0.f, vr_flashlight_brightness.value) * 1.5f;
    const glm::vec3 warm = beamColor(); // (named for the warm white it was)
    dlight_t*       spot = light(keys[0], at, range, warm * base);
    if (others)
    {
        lighting::dlightNoShadow(spot); // (one shadowed torch: yours)
    }
    lighting::dlightSpot(spot, dir, innerAngle, outerAngle);
    lighting::dlightSpot(light(keys[1], at, range * 0.5f, warm * (base * 0.1f)), dir, outerAngle * 0.8f, spillAngle);
    light(keys[2], lens + dir * (0.2f * units::metresToUnits()), 0.5f * units::metresToUnits(), warm * (base * 0.15f));
}

// The visible beam's length: to where the beam from `lens` along `dir` lands within `range` (the world, doors and lifts;
// monsters too when hosting), eased so that it does not jump as the beam crosses an edge (a stair's, a doorway's); the
// beam's own traces cut it at the walls in the meantime. `length` (<0: none yet) and `time` are the torch's.
void easeBeamLength(const glm::vec3& lens, const glm::vec3& dir, float range, float& length, double& time)
{
    const glm::vec3       start = lens + dir * 0.5f;
    za::Optional<trace_t> tr = worldtrace::move(start, glm::vec3{0.f}, glm::vec3{0.f}, lens + dir * range, MOVE_NORMAL);
    if (!tr)
    {
        tr.emplace(worldtrace::world(start, lens + dir * range));
    }
    const float target = 0.5f + (range - 0.5f) * tr->fraction;
    const float dt     = static_cast<float>(za::clamp(vr_gametime - time, 0.0, 0.1));
    time               = vr_gametime;
    length             = length < 0.f ? target : length + (target - length) * (1.f - za::exp(-dt * 8.f));
}

// The visible beam's colour: the light's, as bright as vr_flashlight_brightness.
[[nodiscard]] glm::vec3 litColor()
{
    return beamColor() * za::max(0.f, vr_flashlight_brightness.value);
}

void lightBeam(const Pose& p)
{
    const glm::vec3 lens  = modelPointAt(p, shape().lens);
    const glm::vec3 dir   = p.rot * glm::vec3{1.f, 0.f, 0.f};
    const float     range = za::max(64.f, vr_flashlight_range.value);
    seatLamp().beamNow    = {true, lens, dir, range, cl.time};
    beamLights(p, range, {keySpot, keySpill, keyLamp}, false);
    easeBeamLength(lens, dir, range, st().beamLength, st().beamTime);
    const float        strength = vr_flashlight_beams.value >= 1.f ? CLAMP(0.f, vr_flashlight_beam.value, 1.f) : 0.f;
    const BeamQuality& quality  = beamQualities[CLAMP(0, static_cast<int>(vr_flashlight_beam_quality.value), 2)];
    shapeBeam(0, beam(), seatLamp().beamTraces, quality, strength, p, lens, dir, st().beamLength, litColor());
}

// The retracting cord from the clip on the belt to the lamp's tail, while it is off the belt (vr_flashlight_cord 1): a
// rusty low-poly iron chain (vr_coil.cpp; round 21, NOTES.md start_2026-10-03_02-19-12: Quake's look), its links paid
// out of the clip (2: a coiled cord, as an old telephone's, its turns opening out as it stretches; the same line,
// springs and relaxed length), springy and sagging, swinging as the hand moves; drawn lit in the opaque scene
// (drawOpaque), depth-tested. It leaves the clip where the torch hung (down along the stored torch) and goes into the tail cap.

void updateCord(const SeatStep& own, const Pose& mount, const Pose& lamp)
{
    if (vr_flashlight_cord.value != 2.f)
    {
        cord().hide();
        magholster::gearChain(own,
                              magholster::Gear::Lamp,
                              hands::current(),
                              modelPointAt(mount, shape().cap),
                              modelPointAt(lamp, shape().cap),
                              st().mode == Mode::Returning);
        return;
    }
    magholster::gearCord(magholster::Gear::Lamp).hide();
    const auto style = coil::coiled();
    cord().update(modelPointAt(mount, shape().cap),
                  glm::normalize(mount.rot * glm::vec3{1.f, 0.f, 0.f}),
                  modelPointAt(lamp, shape().cap),
                  glm::normalize(lamp.rot * glm::vec3{-1.f, 0.f, 0.f}),
                  style);
}

// vr_show_flashlight_zones (round 21, the author's tuning notes): the reach zones drawn, green while in reach. A ball
// as three rings, filled faintly; not round the eyes themselves (the head's, from your own view: rings a few
// centimetres from the eye would be bands across it): those are seen in the body's preview (vr_body_debug 2, 3).
void zoneBall(const glm::vec3& centre,
              float            radius,
              const glm::vec3& x,
              const glm::vec3& y,
              const glm::vec3& z,
              const glm::vec3& eye,
              const glm::vec4& color)
{
    if (glm::distance(eye, centre) < radius + 0.05f * units::metresToUnits())
    {
        return;
    }
    const float     width      = 0.003f * units::metresToUnits();
    constexpr int   segments   = 32;
    const glm::vec3 axes[3][2] = {{x, y}, {y, z}, {z, x}};
    for (const auto& ab : axes)
    {
        glm::vec3 prev = centre + ab[0] * radius;
        for (int i = 1; i <= segments; i++)
        {
            const float     t = 6.2831853f * static_cast<float>(i) / segments;
            const glm::vec3 p = centre + (ab[0] * za::cos(t) + ab[1] * za::sin(t)) * radius;
            lines::line(prev, p, width, color, color);
            prev = p;
        }
    }
    lines::point(centre, 0.01f * units::metresToUnits(), color);
    lines::point(centre, 2.f * radius, glm::vec4{glm::vec3{color}, 0.12f});
}

// A capsule: its line, rings round both ends and the middle, four lines along it, and its ends' half rings (a and b one
// point: a ball about `axis`).
void zoneCapsule(const glm::vec3& a,
                 const glm::vec3& b,
                 float            radius,
                 const glm::vec3& up,
                 const glm::vec4& color,
                 const glm::vec3& axis = glm::vec3{1.f, 0.f, 0.f})
{
    const float     width = 0.003f * units::metresToUnits();
    const glm::vec3 along = glm::length(b - a) > 1e-3f ? glm::normalize(b - a) : axis;
    glm::vec3       u     = up - along * glm::dot(up, along);
    u                 = glm::length(u) > 1e-3f
                            ? glm::normalize(u)
                            : glm::normalize(glm::cross(along, glm::vec3{0.f, 0.f, 1.f}) + glm::vec3{1e-3f, 0.f, 0.f});
    const glm::vec3 v = glm::cross(along, u);
    constexpr int   segments = 32;
    const auto      arc      = [&](const glm::vec3& c, const glm::vec3& p, const glm::vec3& q, float from, float to)
    {
        glm::vec3 prev = c + (p * za::cos(from) + q * za::sin(from)) * radius;
        for (int i = 1; i <= segments; i++)
        {
            const float     t  = from + (to - from) * static_cast<float>(i) / segments;
            const glm::vec3 pt = c + (p * za::cos(t) + q * za::sin(t)) * radius;
            lines::line(prev, pt, width, color, color);
            prev = pt;
        }
    };
    using geom::pi;
    for (const glm::vec3& c : {a, 0.5f * (a + b), b})
    {
        arc(c, u, v, 0.f, 2.f * pi);
    }
    for (const glm::vec3& side : {u, v, -u, -v})
    {
        lines::line(a + side * radius, b + side * radius, width, color, color);
    }
    arc(b, u, along, -0.5f * pi, 0.5f * pi); // the far end's cap
    arc(b, v, along, -0.5f * pi, 0.5f * pi);
    arc(a, u, -along, -0.5f * pi, 0.5f * pi); // the near end's
    arc(a, v, -along, -0.5f * pi, 0.5f * pi);
    lines::line(a, b, width, color, color);
}

// Weapon Offsets > Flashlight's preview (menu::flashlightMountPreview, while the page is shown): where the torch sits
// on the page's weapon (its outline and its beam's first half metre, cyan) and the zone that clips it on (orange).
void drawMountPreview()
{
    int               hand = -1;
    view::WeaponMount m;
    if (!menu::flashlightMountPreview(hand) || !view::weaponMount(hand, m))
    {
        return;
    }
    const float     m2u  = units::metresToUnits();
    const GunSpot   spot = st().mode == Mode::OnGun && st().gunHand == hand && st().gunModel == m.model
                               ? st().gunSpot
                               : findGunSpot(m);
    const Pose      p    = gunPose(m, spot);
    const glm::vec4 cyan{0.2f, 0.9f, 1.f, 1.f};
    const glm::vec3 lens = modelPointAt(p, shape().lens), beam = p.rot * glm::vec3{1.f, 0.f, 0.f};
    zoneCapsule(modelPointAt(p, shape().cap), lens, torchRadius(0.f) * m2u, p.rot * glm::vec3{0.f, 0.f, 1.f}, cyan);
    lines::line(lens, lens + beam * (0.5f * m2u), 0.004f * m2u, cyan, glm::vec4{cyan.r, cyan.g, cyan.b, 0.f});
    glm::vec3 gf, gr, gu;
    hands::angleVectors(m.rot, gf, gr, gu);
    if (canClipOn(m)) // (Flashlight Can Clip On off: no zone)
    {
        const GunZone z = gunZone(m, spot);
        zoneCapsule(z.a, z.b, z.radius, gu, glm::vec4{1.f, 0.55f, 0.15f, 0.9f}, z.along);
    }
}

// The head's zones and the held torch's middle, placed by `to` (the world, or the body's preview) and seen from `eye`;
// the guns' only in the world (the preview has no guns).
void drawZones(const hands::State& s, const glm::mat4& to, const glm::vec3& eye, bool guns)
{
    const glm::vec4 idle{1.f, 0.85f, 0.2f, 0.9f}, inReach{0.2f, 1.f, 0.3f, 1.f};
    const auto      at = [&](const glm::vec3& p) { return glm::vec3{to * glm::vec4{p, 1.f}}; };
    const glm::mat3 turn{to};

    // The head's: the temples and the forehead (on the head: the temple on its side, where a hand takes it off).
    glm::vec3 fwd, right, up;
    hands::angleVectors(s.headAngles, fwd, right, up);
    fwd                       = turn * fwd;
    right                     = turn * right;
    up                        = turn * up;
    const HeadZone hz         = headZone(s);
    const bool     handAtHead = st().mode == Mode::OnHead && (st().hovered[0] || st().hovered[1]);
    for (int i = 0; i < 2; i++)
    {
        const float side = i == 0 ? -1.f : 1.f;
        if (st().mode == Mode::OnHead && side != st().headSide)
        {
            continue;
        }
        const bool lit = (st().nearHead && st().nearHeadSide == side) || handAtHead;
        zoneBall(at(hz.temple[i]), hz.radius, fwd, right, up, eye, lit ? inReach : idle);
    }
    if (st().mode != Mode::OnHead)
    {
        zoneBall(at(hz.forehead), hz.radius, fwd, right, up, eye, st().nearHead ? inReach : idle);
    }

    // The guns': at the torch's place on each gun in a hand, while the torch is off it (the one the held torch would clip on green).
    for (int hand = 0; guns && hand < 2; hand++)
    {
        view::WeaponMount m;
        if (st().mode == Mode::OnGun || !clipMount(hand, m))
        {
            continue;
        }
        glm::vec3 gf, gr, gu;
        hands::angleVectors(m.rot, gf, gr, gu);
        const GunZone z   = gunZone(m, findGunSpot(m));
        const bool    lit = st().mode == Mode::Held && st().nearGun && hand == 1 - st().holder;
        zoneCapsule(z.a, z.b, z.radius, gu, lit ? inReach : glm::vec4{1.f, 0.55f, 0.15f, 0.9f}, z.along);
    }

    // The lamp's own reach, not held (on the body, on its way home, on a gun, on the head): what lights it up for a hand,
    // green while it does; and, near it, where the game reads each hand (a dot, green for the hand it is lit for): the
    // drawn hand may be elsewhere (held out of the body or of models, knocked, shaken), the dot is what counts.
    if (guns && st().mode != Mode::Held)
    {
        const float m2u = units::metresToUnits();
        zoneCapsule(modelPointAt(st().pose, shape().cap),
                    modelPointAt(st().pose, shape().lens),
                    grabReach() * m2u,
                    st().pose.rot * glm::vec3{0.f, 0.f, 1.f},
                    st().hovered[0] || st().hovered[1] ? inReach : idle);
        for (int hand = 0; st().gameFrame == host_framecount && hand < 2; hand++)
        {
            if (reachRatio(st().game, hand) < 2.f)
            {
                lines::point(st().game.pos[hand], 0.012f * m2u, st().hovered[hand] ? inReach : glm::vec4{1.f, 1.f, 1.f, 1.f});
            }
        }
    }

    // The held torch's middle: what the zones measure (green in reach of one).
    if (st().mode == Mode::Held)
    {
        lines::point(at(modelPointAt(st().pose, glm::vec3{0.f})),
                     0.015f * units::metresToUnits(),
                     st().nearGun || st().nearHead ? inReach : glm::vec4{1.f, 1.f, 1.f, 1.f});
    }
}

void flashlightPlace(view::ViewEntity& ve, const Pose& p, bool hover)
{
    entity_t& e     = ve.ent;
    qmodel_t* model = view::viewModel(modelName);
    if (model != ve.lastModel)
    {
        e.lerpflags |= LERP_RESETANIM;
        ve.lastModel = model;
    }
    e.model    = model;
    e.frame    = 0;
    e.skinnum  = 0; // (the lens's glow: drawLens, in the beam's colour)
    e.colormap = vid.colormap;
    e.alpha    = ENTALPHA_DEFAULT;
    e.scale    = static_cast<unsigned char>(CLAMP(1.f, units::worldScale() * ENTSCALE_DEFAULT + 0.5f, 255.f));

    const glm::mat3 m = glm::mat3_cast(p.rot);
    const glm::vec3 a = hands::anglesFromVectors(m[0], m[2]);
    const glm::vec3 angles{-a.x, a.y, a.z};
    for (int i = 0; i < 3; i++)
    {
        e.origin[i] = p.pos[i];
        e.angles[i] = angles[i];
    }
    ve.mirrored  = false;
    ve.zeroBlend = 0.f;
    ve.visible   = model != nullptr;
    magholster::highlight(ve, hover);
}

void toggle_f()
{
    if (vr_flashlight.value != 0.f)
    {
        toggle(-1);
    }
}

// vr_flashlight_give <left|right>: the torch into that controller's hand (left is HAND_OFF), as
// if gripped there; that hand's grip lets go of it. A test aid (Misc/quakevr/flashbuttons).
void give_f()
{
    const char* which = Cmd_Argc() > 1 ? Cmd_Argv(1) : "";
    const int   hand  = !q_strcasecmp(which, "left") ? HAND_OFF : !q_strcasecmp(which, "right") ? HAND_MAIN : -1;
    if (hand < 0 || !flashlightEnabled())
    {
        Con_Printf("vr_flashlight_give <left|right> (the chest flashlight on: vr_flashlight 1)\n");
        return;
    }
    if (st().mode == Mode::Held && st().holder != hand)
    {
        handOver(hands::current(), hand);
        return;
    }
    take(hand);
}

// vr_flashlight_clip_gun <left|right>: clips the torch on the gun in that hand, from wherever it is (Weapon Offsets >
// Flashlight's Clip the Torch on It; the per-weapon mount's test, flash_grab_test.py pergun).
void clipGun_f()
{
    const char*       which = Cmd_Argc() > 1 ? Cmd_Argv(1) : "";
    const int         hand  = !q_strcasecmp(which, "left") ? HAND_OFF : !q_strcasecmp(which, "right") ? HAND_MAIN : -1;
    view::WeaponMount m;
    if (hand < 0 || !flashlightEnabled() || !view::weaponMount(hand, m))
    {
        Con_Printf("vr_flashlight_clip_gun <left|right> (a gun in that hand, the flashlight on: vr_flashlight 1)\n");
        return;
    }
    if (!canClipOn(m))
    {
        Con_Printf(
            "vr_flashlight_clip_gun: the flashlight doesn't clip on this weapon (Weapon Offsets > Flashlight, "
            "Flashlight Can Clip On)\n");
        return;
    }
    clipOn(hand, m);
}

// vr_flashlight_clip_head <left|right>: clips the torch at that temple, from wherever it is (a test aid: eye images of
// it there, Debug > Tools).
void clipHead_f()
{
    const char* which = Cmd_Argc() > 1 ? Cmd_Argv(1) : "";
    const float side  = !q_strcasecmp(which, "left") ? -1.f : !q_strcasecmp(which, "right") ? 1.f : 0.f;
    if (side == 0.f || !flashlightEnabled())
    {
        Con_Printf("vr_flashlight_clip_head <left|right> (the flashlight on: vr_flashlight 1)\n");
        return;
    }
    clipOnHead(side);
}

// vr_flashlight_home: the torch back on the belt at once, from a hand, a gun or the head (no flight home); the light
// stays as it was. Turning the flashlight off and on (vr_flashlight 0, 1) keeps where it is since its attachment is
// saved (a236bb0d); a test aid (flash_grab_test.py, between trials; Debug > Views).
void home_f()
{
    st().mode         = Mode::Mounted;
    st().holder       = -1;
    st().gunHand      = -1;
    st().gunModel     = nullptr;
    st().gunSlot      = -1;
    st().nearGun      = false;
    st().nearHead     = false;
    st().clipPending  = false;
    st().lateUntil[0] = st().lateUntil[1] = -1.0;
    st().placed                           = false;
}

// Always on Head (vr_flashlight 2), each view: at the temple on vr_flashlight_side's side; from anywhere else (the
// belt after a fresh start, a save made in another mode, a test aid) straight there, at once (no ease, no sound).
void wearOnHead()
{
    st().headSide = vr_flashlight_side.value != 0.f ? 1.f : -1.f;
    if (st().mode == Mode::OnHead)
    {
        return;
    }
    if (st().mode == Mode::Held)
    {
        // (a holding hand's grip was the torch's, restored from a save so: its next press and release are the game's)
        st().swallowed[0][static_cast<int>(Button::Grip)] = st().swallowed[1][static_cast<int>(Button::Grip)] = false;
    }
    home_f();
    st().mode   = Mode::OnHead;
    st().clipAt = -10.0;
}

// vr_flashlight set: to 2 (Always on Head), the light switched on (it is worn at once: wearOnHead); from 2 to
// anything else, the torch back on the belt at once (as it was, on or off).
void onModeChanged(cvar_t* var)
{
    const bool head = static_cast<int>(var->value) == 2;
    if (head && !headModeWas)
    {
        st().on = true;
    }
    else if (!head && headModeWas)
    {
        home_f();
    }
    headModeWas = head;
}

// vr_flashlight_probe [tag]: per hand, whether the lamp is lit up for it (the last view) and what a press there would
// see on the hands the game reads (at the lamp, the game's grip winning and its hotspot, empty, still): "highlighted
// implies grabbable" (Misc/quakevr/flashgrab); and whether it was lit at the hand's last press (presslit) and how many
// presses (a probe after a press tells what the press saw: the view just before it). With developer 1, also the torso's yaw, the lamp's middle and the hands.
void probe_f()
{
    const hands::State&          s       = hands::current();
    const char*                  tag     = Cmd_Argc() > 1 ? Cmd_Argv(1) : "-";
    static constexpr const char* modes[] = {"mounted", "held", "returning", "ongun", "onhead"};
    Con_Printf("torchprobe %s mode %s holder %d placed %d on %d overhead %d %d\n",
               tag,
               modes[static_cast<int>(st().mode)],
               st().holder,
               st().placed ? 1 : 0,
               st().on ? 1 : 0,
               st().overhead[HAND_OFF] ? 1 : 0,
               st().overhead[HAND_MAIN] ? 1 : 0);
    // The player's own movement (the thumbsticks): units a second across the floor, the play space's turn in degrees a
    // second (the moving test, flash_grab_test.py).
    Con_Printf("torchprobe %s near head %d gun %d\n", tag, st().nearHead ? 1 : 0, st().nearGun ? 1 : 0); // (B/Y clips it on there)
    Con_Printf("torchprobe %s move %.0f %.0f\n", tag, glm::length(glm::vec2{cl.velocity[0], cl.velocity[1]}), st().turnRate);
    // On a gun: the torch's middle from the muzzle (metres forward, up, out from the body) and its turn on the gun
    // (degrees: the beam's pitch up and yaw out, its roll out), the weapon's slot (Weapon Offsets > Flashlight).
    // Clipped on: how far the drawn torch still was from its place at the last view (easing in: vr_flashlight_clip_time).
    if (st().mode == Mode::OnGun || st().mode == Mode::OnHead)
    {
        Con_Printf("torchprobe %s clipease %.2f cm %.1f deg\n", tag, st().clipLeftCm, st().clipLeftDeg);
    }
    // The lit lens's disc (drawLens) drawn in the last frame or the one before, and the torch's model drawn.
    Con_Printf("torchprobe %s lens drawn %d model %d\n",
               tag,
               st().lensFrame >= host_framecount - 2 ? 1 : 0,
               st().model && view::drawn(*st().model) ? 1 : 0);
    // The belt slot (Holster Setup's; round 26): its middle in the world, its reach (units), its beam's direction.
    if (BeltSlot slot; beltSlot(s, slot))
    {
        const glm::vec3 beam = slot.rot * glm::vec3{1.f, 0.f, 0.f};
        Con_Printf("torchprobe %s slot %.2f %.2f %.2f reach %.2f beam %.3f %.3f %.3f len %.2f\n",
                   tag,
                   slot.middle.x,
                   slot.middle.y,
                   slot.middle.z,
                   slot.reach,
                   beam.x,
                   beam.y,
                   beam.z,
                   glm::distance(slot.tail, slot.lens));
    }
    view::WeaponMount gm;
    if (st().mode == Mode::OnGun && st().gunHand >= 0 && view::weaponMount(st().gunHand, gm))
    {
        glm::vec3 fwd, right, up;
        hands::angleVectors(gm.rot, fwd, right, up);
        const glm::vec3 outward = right * (gm.mirrored ? -1.f : 1.f);
        const glm::vec3 d       = (st().pose.pos - gm.muzzle) / units::metresToUnits();
        const glm::vec3 beam = st().pose.rot * glm::vec3{1.f, 0.f, 0.f}, sw = st().pose.rot * glm::vec3{0.f, 0.f, 1.f};
        Con_Printf("torchprobe %s gunmount slot %d at %.3f %.3f %.3f turn %.1f %.1f %.1f\n",
                   tag,
                   gm.slot,
                   glm::dot(d, fwd),
                   glm::dot(d, up),
                   glm::dot(d, outward),
                   glm::degrees(za::asin(za::clamp(glm::dot(beam, up), -1.f, 1.f))),
                   glm::degrees(za::atan2(glm::dot(beam, outward), glm::dot(beam, fwd))),
                   glm::degrees(za::atan2(-glm::dot(sw, up), glm::dot(sw, outward))));
        // The super shotgun: its barrels' open angle and the lens's distance (metres) from two points of the barrels as
        // drawn (the breech's middle, a point 30 units along: its own part's when open, the gun's shut): the same open
        // and shut when the torch rides the barrels down.
        if (modelmeta::is(gm.model, modelmeta::Id::VShot2))
        {
            const glm::vec3 lens    = modelPointAt(st().pose, shape().lens);
            float           dist[2] = {-1.f, -1.f};
            const glm::vec3 pts[2]  = {{12.7f, 0.f, 7.f}, {30.f, 0.f, 7.f}};
            for (int i = 0; i < 2; i++)
            {
                glm::vec3 w;
                if (view::ssgBarrelsDrawn(st().gunHand, pts[i], w) || view::gunToWorld(st().gunHand, pts[i], w))
                {
                    dist[i] = glm::distance(lens, w) / units::metresToUnits();
                }
            }
            Con_Printf("torchprobe %s ssg open %.1f lens to breech %.4f to barrel %.4f\n",
                       tag,
                       view::ssgOpenAngle(st().gunHand),
                       dist[0],
                       dist[1]);
        }
    }
    // Held, a gun in the other hand: the held torch's middle from the middle of the gun's zone (metres along the gun,
    // up, out from the body), the zone's radius, and the muzzle and the gun's hand from that middle along the gun
    // (metres; flash_grab_test.py gunzone).
    if (st().mode == Mode::Held && view::weaponMount(1 - st().holder, gm))
    {
        glm::vec3 fwd, right, up;
        hands::angleVectors(gm.rot, fwd, right, up);
        const glm::vec3 outward = right * (gm.mirrored ? -1.f : 1.f);
        const float     u2m     = 1.f / units::metresToUnits();
        const GunZone   z       = gunZone(gm, findGunSpot(gm));
        const glm::vec3 d       = (modelPointAt(lampFor(s), glm::vec3{0.f}) - z.a) * u2m;
        Con_Printf("torchprobe %s gunzone at %.3f %.3f %.3f radius %.3f muzzle %.3f grip %.3f\n",
                   tag,
                   glm::dot(d, fwd),
                   glm::dot(d, up),
                   glm::dot(d, outward),
                   z.radius * u2m,
                   glm::dot(gm.muzzle - z.a, fwd) * u2m,
                   glm::dot(gm.pos - z.a, fwd) * u2m);
    }
    for (int hand = 0; hand < 2; hand++)
    {
        const bool at = st().mode != Mode::Held && hand != st().gunHand && handAt(s, hand);
        // (helping: the hand holds the other hand's weapon too, by a grip or anywhere: flash_grab_test.py otherweapon.)
        Con_Printf(
            "torchprobe %s %s lit %d drawn %d at %d game %d hotspot %d empty %d still %d presslit %d pressgame %d presses %d "
            "helping %d\n",
            tag,
            hand == HAND_MAIN ? "main" : "off",
            st().hovered[hand] ? 1 : 0,
            st().drawnAt[hand] ? 1 : 0,
            at ? 1 : 0,
            at && !reachesLamp(s, hand) ? 1 : 0,
            static_cast<int>(s.hotspot[hand]),
            handEmpty(hand) ? 1 : 0,
            still(s, hand) ? 1 : 0,
            st().pressLit[hand] ? 1 : 0,
            st().pressGame[hand] ? 1 : 0,
            st().presses[hand],
            twohand::helping(hand) || twohand::freeHelping(hand) ? 1 : 0);
    }
    // The main hand's weapon: its fitted two-handed grip and its muzzle (or tip), in the world (otherweapon's targets).
    if (view::WeaponMount wm; view::weaponMount(HAND_MAIN, wm))
    {
        Con_Printf("torchprobe %s mainweapon grip %d %.2f %.2f %.2f muzzle %.2f %.2f %.2f\n",
                   tag,
                   s.grip2HValid[HAND_MAIN] ? 1 : 0,
                   s.grip2H[HAND_MAIN].x,
                   s.grip2H[HAND_MAIN].y,
                   s.grip2H[HAND_MAIN].z,
                   wm.muzzle.x,
                   wm.muzzle.y,
                   wm.muzzle.z);
    }
    if (developer.value)
    {
        const glm::vec3 mid = modelPointAt(lampFor(s), 0.5f * (shape().cap + shape().lens));
        Con_Printf("torchprobe %s torso %.1f lamp %.2f %.2f %.2f off %.2f %.2f %.2f main %.2f %.2f %.2f\n",
                   tag,
                   s.bodyYaw,
                   mid.x,
                   mid.y,
                   mid.z,
                   s.pos[HAND_OFF].x,
                   s.pos[HAND_OFF].y,
                   s.pos[HAND_OFF].z,
                   s.pos[HAND_MAIN].x,
                   s.pos[HAND_MAIN].y,
                   s.pos[HAND_MAIN].z);
        for (int hand = 0; hand < 2; hand++)
        {
            const qmodel_t* m = weapons::heldModel(hand);
            Con_Printf("torchprobe %s %s weapon %s slot %d\n",
                       tag,
                       hand == HAND_MAIN ? "mainw" : "offw",
                       m ? m->name : "-",
                       weapons::heldSlot(hand));
        }
    }
}


// vr_flashlight_cord_info: the cord's last build (vr_flashlight_cord): its line's length, its rings (each drawn with
// `sides` quads round it) and a chain's links: what it costs.
void cordInfo_f()
{
    const auto& shown = vr_flashlight_cord.value == 2.f ? cord() : magholster::gearCord(magholster::Gear::Lamp);
    const int   sides = vr_flashlight_cord.value == 2.f ? seatLamp().cordDraw.sides : 4;
    Con_Printf("flashlight cord: style %d, %s, line %.2f m, %d rings x %d sides (%d triangles), %d links\n",
               static_cast<int>(vr_flashlight_cord.value),
               shown.visible() ? "drawn" : "not drawn",
               shown.length(),
               shown.rings(),
               sides,
               za::max(shown.rings() - 1, 0) * sides * 2,
               shown.links());
}

// vr_flashlight_beam_cost (flashbeam; Debug menu): what shaping the visible beams cost the CPU since the last call
// (yours and the other players', every seat's): how many, the mean microseconds and fresh traces each; the triangles a
// beam draws; then the tally starts again.
void beamCost_f()
{
    const char* names[2] = {"own", "others"};
    for (int who = 0; who < 2; who++)
    {
        const int n = beamCost.shapes[who];
        Con_Printf("flashlight_beam_cost: %s %d shaped, %.1f us each, %.1f traces each\n",
                   names[who],
                   n,
                   n > 0 ? 1e6 * beamCost.seconds[who] / n : 0.0,
                   n > 0 ? static_cast<double>(beamCost.traces[who]) / n : 0.0);
    }
    Con_Printf("flashlight_beam_cost: %d triangles a beam (2 cones of %d rings x %d sides), beams %d, others shown %d\n",
               2 * (beamRings - 1) * beamSides * 2,
               beamRings,
               beamSides,
               static_cast<int>(vr_flashlight_beams.value),
               otherBeams());
    beamCost = BeamCost{};
}

// vr_flashlight_bobtrace N (flatfix 2026-12-01; Debug > Reports > Flatscreen Play; Misc/quakevr/flatbeambob_test.sh):
// the next N frames' lamp as placed, in the drawn view's frame (its forward, right and up: flycam's eye): how far its
// lens moved each way (the range, units) and its beam turned (the range of its direction's up and right parts): its bob
// on the screen. Ends with `flashlight bobtrace: ...`.
struct BobTrace
{
    int       left{0};
    int       frames{0};
    glm::vec3 lo{0.f}, hi{0.f};       // the lens in the view's frame
    glm::vec2 dirLo{0.f}, dirHi{0.f}; // the beam's up and right parts
};
BobTrace bobTrace; // seat-shared: a test's (the local player's lamp)

void bobTraceSample(const Pose& p)
{
    BobTrace& t = bobTrace;
    if (t.left <= 0)
    {
        return;
    }
    glm::vec3 f, r, u;
    hands::angleVectors(flycam::eyeAngles(), f, r, u);
    const glm::vec3 d = modelPointAt(p, shape().lens) - flycam::eyeOrg();
    const glm::vec3 local{glm::dot(d, f), glm::dot(d, r), glm::dot(d, u)};
    const glm::vec3 dir = p.rot * glm::vec3{1.f, 0.f, 0.f};
    const glm::vec2 dirLocal{glm::dot(dir, u), glm::dot(dir, r)};
    t.lo    = t.frames == 0 ? local : glm::min(t.lo, local);
    t.hi    = t.frames == 0 ? local : glm::max(t.hi, local);
    t.dirLo = t.frames == 0 ? dirLocal : glm::min(t.dirLo, dirLocal);
    t.dirHi = t.frames == 0 ? dirLocal : glm::max(t.dirHi, dirLocal);
    t.frames++;
    if (--t.left > 0)
    {
        return;
    }
    const glm::vec3 range = t.hi - t.lo;
    const glm::vec2 turn  = t.dirHi - t.dirLo;
    // (Short: the console wraps a long line. The lens's range forward, right, up and its largest; the beam's up, right.)
    Con_Printf("flashlight bobtrace: bob %g frames %d lens %.3f %.3f %.3f max %.3f beam %.4f %.4f\n",
               vr_flat_flashlight_bob.value,
               t.frames,
               range.x,
               range.y,
               range.z,
               za::max(range.x, za::max(range.y, range.z)),
               turn.x,
               turn.y);
}

void bobTrace_f()
{
    bobTrace      = BobTrace{};
    bobTrace.left = Cmd_Argc() > 1 ? za::max(1, Q_atoi(Cmd_Argv(1))) : 144;
}

// The draws' buffers (the main thread).
struct FlashlightScratch
{
    za::Vector<gfx::TubeRing> rings;     // the cord's (drawOpaque)
    za::Vector<gfx::Vertex>   fan;       // the lens's disc (drawLens)
    za::Vector<gfx::Vertex>   triangles; // the beam's cones (drawTranslucent)
    auto                      members()
    {
        return qvr::mem::list(rings, fan, triangles);
    }
};
mem::Scratch<FlashlightScratch> flashlightScratch{"flashlight"};

// vr_armorgear_check [end]: the ammo pouch and the belt torch with the armour's plates shown against not
// (vr_player_plates 1 then 0, the cvars set), each call a sample; `end` checks the shown one is forward of the other by
// the cvars' amounts. Misc/quakevr/armorgear_test.sh. Ends `armorgear: N passed, M failed`.
struct ArmorGearSample
{
    bool      have[2]{};
    glm::vec3 pouch[2]{}, torch[2]{}, fwd{};
};
ArmorGearSample armorGearSample;
testkit::Tally  armorGearTally;

void armorGearCheck_f()
{
    testkit::Tally&  c = armorGearTally;
    ArmorGearSample& a = armorGearSample;
    if (Cmd_Argc() > 1 && !ZA_STRCMP(Cmd_Argv(1), "end"))
    {
        if (a.have[0] && a.have[1])
        {
            const float pouch = glm::dot(a.pouch[1] - a.pouch[0], a.fwd);
            const float torch = glm::dot(a.torch[1] - a.torch[0], a.fwd) / bodyUnits();
            Con_Printf("armorgear: pouch %.3f units (cvar %.3f), torch %.4f m (cvar %.4f)\n",
                       pouch,
                       vr_ammo_pouch_armor_x.value,
                       torch,
                       vr_flashlight_armor_forward.value);
            c.check(za::abs(pouch - vr_ammo_pouch_armor_x.value) < 0.01f, "armorgear", "pouch");
            c.check(za::abs(torch - vr_flashlight_armor_forward.value) < 0.0005f, "armorgear", "torch");
        }
        else
        {
            c.check(false, "armorgear", "a sample missing");
        }
        c.verdict("armorgear");
        c.reset();
        a = ArmorGearSample{};
        return;
    }
    const bool          shown = view::playerArmourShown();
    const hands::State& s     = hands::current();
    glm::vec3           up, right;
    hands::angleVectors({0.f, s.bodyYaw, 0.f}, a.fwd, right, up);
    a.have[shown]  = true;
    a.pouch[shown] = body::ammoPouchPosition(s);
    a.torch[shown] = mountPose(s).pos;
    Con_Printf("armorgear: sample, armour shown %d\n", shown ? 1 : 0);
}

} // namespace

void init()
{
    Cmd_AddCommand("vr_flashlight_toggle", toggle_f);
    Cmd_AddCommand("vr_armorgear_check", armorGearCheck_f);
    Cmd_AddCommand("vr_flashlight_probe", probe_f);
    Cmd_AddCommand("vr_flashlight_clip_gun", clipGun_f);
    Cmd_AddCommand("vr_flashlight_give", give_f);
    Cmd_AddCommand("vr_flashlight_clip_head", clipHead_f);
    Cmd_AddCommand("vr_flashlight_home", home_f);
    Cmd_AddCommand("vr_flashlight_cord_info", cordInfo_f);
    Cmd_AddCommand("vr_flashlight_beam_cost", beamCost_f);
    Cmd_AddCommand("vr_flashlight_bobtrace", bobTrace_f);
    headModeWas = headMode();
    Cvar_SetCallback(&vr_flashlight, onModeChanged);
}

void prepare()
{
    (void)view::viewModel(modelName);
    (void)shape();
}

void prepareGunSpots()
{
    if (vr_flashlight.value == 0.f || vr_enabled.value == 0.f || headMode())
    {
        return; // (it is not clipped on a gun)
    }
    view::forEachPrecachedGun([](qmodel_t* model, int slot)
    {
        view::ViewEntity        ve;
        const view::WeaponMount m = view::restMount(model, slot, ve);
        if (canClipOn(m))
        {
            (void)spotOn(m, ve);
        }
    });
}

void noteGameHands(const hands::State& s)
{
    st().game      = s;
    st().gameFrame = host_framecount;
}

void setupView(const SeatStep& own, const hands::State& s, view::ViewEntity& ve)
{
    st().model = &ve;
    // The hands the game reads (the drawn `s` may be pushed out of the body, round the lamp on it): what lights the
    // lamp and what a press is judged on; their speed too (a drawn hand let go by the body jumps).
    const hands::State& game = st().gameFrame == host_framecount ? st().game : s;
    noteIntent(game);

    // Rebuild poses and model bindings, preserving the player's attachment.
    int&        generation = st().viewGeneration;
    auto* const model      = cl.worldmodel;
    if (model != st().world || worldGeneration() != generation)
    {
        st().world          = model;
        generation          = worldGeneration();
        st().gunModel       = nullptr;
        st().restorePending = true;
        st().placed         = false;
    }

    const bool alive = cl.stats[STAT_HEALTH] > 0 && !cl.intermission;
    if (!flashlightEnabled() || !s.valid || !alive)
    {
        ve.visible      = false;
        st().placed     = false;
        st().nearGun    = false;
        st().nearHead   = false;
        st().hovered[0] = st().hovered[1] = false;
        st().drawnAt[0] = st().drawnAt[1] = false;
        cord().hide();
        magholster::gearCord(magholster::Gear::Lamp).hide();
        lighter::updateHover(game);
        killLights();
        return;
    }

    const Pose mount = mountPose(s);
    if (st().restorePending && cls.signon == SIGNONS)
    {
        restoreState();
        st().restorePending = false;
    }
    if (headMode())
    {
        wearOnHead(); // (also while a restore waits: never a frame on the belt)
    }

    // The holding hand took a weapon (a pickup): the lamp goes home.
    if (st().mode == Mode::Held && (st().holder < 0 || !handEmpty(st().holder)))
    {
        letGo(s, mount);
    }

    // On a gun that left the hand (holstered, dropped, thrown, switched for another; not its other
    // ammo): back to the belt.
    view::WeaponMount gun;
    if (st().mode == Mode::OnGun &&
        (st().gunHand < 0 || !clipMount(st().gunHand, gun) ||
         (st().gunModel ? !view::sameGun(gun.model, st().gunModel) : gun.slot != st().gunSlot)))
    {
        clipOff(s, -1);
    }

    Pose p = mount;
    if (st().mode == Mode::Held)
    {
        p = handPose(s, st().holder);
        // Just passed over: from where it was in the other hand, onto this one's grip (relative to it, so it follows
        // the hand as it eases in).
        easeFrom(p, st().handOverFrom, st().handOverAt, handOverTime);

        // Held near the gun in the other hand: a tap, the lamp lit up; B/Y clips it on.
        view::WeaponMount other;
        bool              inReach = false;
        if (key_dest == key_game && clipMount(1 - st().holder, other))
        {
            const GunZone z = gunZone(other, findGunSpot(other));
            inReach         = gunDistance(p, z) < z.radius;
        }
        if (inReach && !st().nearGun)
        {
            haptics::pulse(st().holder, 0.015f, 0.25f);
        }
        st().nearGun = inReach;

        // Held at the head (not by a gun): a tap, the lamp lit up; B/Y clips it on there.
        float      side   = -1.f;
        const bool atHead = key_dest == key_game && !inReach && headDistance(s, p, side) < headZone(s).radius;
        if (atHead && !st().nearHead)
        {
            haptics::pulse(st().holder, 0.015f, 0.25f);
        }
        st().nearHead     = atHead;
        st().nearHeadSide = side;
    }
    else
    {
        st().nearGun  = false;
        st().nearHead = false;
    }
    if (st().mode == Mode::OnGun)
    {
        st().gunSlot = gun.slot; // alternate ammunition may select another model slot
        if (gun.model != st().gunModel)
        {
            st().gunModel = gun.model; // the other ammo's model, after its button
            st().gunSpot  = findGunSpot(gun);
        }
        p = gunPose(gun, st().gunSpot);
    }
    else if (st().mode == Mode::OnHead)
    {
        p = headPose(s, st().headSide);
    }
    if (st().mode == Mode::OnGun || st().mode == Mode::OnHead)
    {
        // Just clipped on: eased in from where it was (on at once: only the drawn pose).
        if (st().clipPending)
        {
            st().clipPending     = false;
            const Pose      from = lampFor(s); // (st().pose: still the last frame's)
            const glm::quat inv  = glm::inverse(p.rot);
            st().clipFrom        = {inv * (from.pos - p.pos), glm::normalize(inv * from.rot)};
            if (glm::length(from.pos - p.pos) > 2.5f * units::metresToUnits())
            {
                st().clipAt = -10.0; // far away (a teleport): straight there
            }
        }
        const Pose target = p;
        easeFrom(p, st().clipFrom, st().clipAt, za::clamp(vr_flashlight_clip_time.value, 0.f, 1.f));
        st().clipLeftCm  = glm::distance(p.pos, target.pos) / units::metresToUnits() * 100.f;
        st().clipLeftDeg = glm::degrees(2.f * glm::acos(za::clamp(za::fabs(glm::dot(p.rot, target.rot)), 0.f, 1.f)));
    }
    else if (st().mode == Mode::Returning)
    {
        if (st().flight.step(mount.pos, mount.rot, za::max(0.35f, torchThickness() * units::metresToUnits()), true))
            p = {st().flight.at, st().flight.rot};
        else
            st().mode = Mode::Mounted;
    }
    st().pose = p;
    bobTraceSample(p); // (vr_flashlight_bobtrace)
    st().placed      = true;
    st().placedPivot = s.playerOrigin + s.lean;
    st().placedYaw   = s.turnYaw;

    // A hand whose press reaches the lamp lights it up (and taps, once); on a gun, only the free hand. Judged as the
    // press is (reachesLamp), on the game's hands: a hand drawn at the lamp on the body but tracked inside the torso
    // (vr_body_collide holds the drawn one at its surface) lit it and then couldn't take it (round 21 notes, "lit
    // but not taken": twisting the torso, straightening the arms took the hand out of the torso and it worked again).
    lighter::updateHover(game);
    bool hover = st().nearGun || st().nearHead;
    for (int hand = 0; hand < 2; hand++)
    {
        const bool atLamp = key_dest == key_game && !lighter::hovered(hand) && reachesLamp(game, hand);
        magholster::gearHover(hand, atLamp && handEmpty(hand), st().hovered[hand]);
        st().drawnAt[hand] = st().mode != Mode::Held && hand != st().gunHand && handAt(s, hand); // (vr_flashlight_probe)
        hover = hover || atLamp;
    }

    const glm::vec3 eyes = 0.5f * (s.eyeOrigin[0] + s.eyeOrigin[1]); // where the zones are seen from (the mock's camera too)

    // The body's preview (vr_body_debug 2 and 3: in front of the player, turned) carries it too.
    Pose drawn      = p;
    Pose drawnMount = mount;
    if (vr_body_debug.value >= 2.f)
    {
        const glm::vec3 root{s.head.x, s.head.y, 0.f};
        const glm::vec3 centre = root + hands::forward({0.f, s.bodyYaw, 0.f}) * (1.8f * bodyUnits());
        const glm::quat turn   = glm::angleAxis(glm::radians(vr_body_debug.value >= 3.f ? -90.f : 180.f),
                                                glm::vec3{0.f, 0.f, 1.f});
        for (Pose* q : {&drawn, &drawnMount})
        {
            q->pos = centre + turn * (q->pos - root);
            q->rot = turn * q->rot;
        }
        if (vr_show_flashlight_zones.value)
        {
            // The head's zones round the preview's head too (from your own view they are round your eyes).
            const glm::mat4 preview = glm::translate(glm::mat4{1.f}, centre) * glm::mat4_cast(turn) *
                                      glm::translate(glm::mat4{1.f}, -root);
            drawZones(s, preview, eyes, false);
        }
    }
    flashlightPlace(ve, drawn, hover);
    magholster::gearMount(magholster::Gear::Lamp,
                          modelPointAt(drawnMount, shape().cap),
                          drawnMount.rot * glm::vec3{0, 0, 1},
                          drawnMount.rot * glm::vec3{1, 0, 0},
                          units::worldScale());
    if (flatplay::active() && vr_flat_flashlight_hide.value != 0.f)
    {
        ve.visible = false; // (flatscreen play: worn at the eyes, its model only got in the way; the beam and light
                            // stay, its lit lens goes with it: drawLens)
    }
    if (vr_show_flashlight_zones.value)
    {
        drawZones(s, glm::mat4{1.f}, eyes, true);
    }
    // The body's mirror image while a menu page tweaks the body (vr_bodyclone.cpp): the head's zones round its head
    // (from your own view they are round your eyes), with the zones shown or while a row of the head's is chosen.
    if (glm::mat4 mirror; bodyclone::mirror(mirror))
    {
        const cvar_t* chosen = menu::selectedSetting();
        if (vr_show_flashlight_zones.value || (chosen && !ZA_STRNCMP(chosen->name, "vr_flashlight_head", 18)))
        {
            drawZones(s, mirror, eyes, false);
        }
    }
    drawMountPreview();
    if (st().mode != Mode::Mounted && st().mode != Mode::OnHead &&
        vr_flashlight_cord.value != 0.f) // (on the head, the cord runs behind the neck)
    {
        updateCord(own, drawnMount, drawn);
    }
    else
    {
        cord().hide();
        magholster::gearCord(magholster::Gear::Lamp).hide();
    }

    if (st().on)
    {
        lightBeam(p);
    }
    else
    {
        killLights();
    }
    saveState();
}

void netLamp(VrDrawnLamp& out)
{
    out = VrDrawnLamp{};
    if (!st().placed || !flashlightEnabled() || cls.state != ca_connected)
    {
        return;
    }
    out.flags  = VrDrawnLamp::placedBit | (st().model && st().model->visible ? VrDrawnLamp::shownBit : 0) |
                 (st().on ? VrDrawnLamp::litBit : 0);
    out.origin = st().pose.pos;
    out.rot    = st().pose.rot;
    out.range  = za::max(64.f, vr_flashlight_range.value);
}

// flashbeam: another player's lit torch at `p` (reaching `range`): its visible beam shaped for this frame in his slot
// (OtherBeam), at the low beam quality, as strong as yours times vr_flashlight_beam_others; none with
// vr_flashlight_beams below 2, or with every slot another lit torch's this frame.
void shapeOther(int player, const Pose& p, float range)
{
    if (vr_flashlight_beams.value < 2.f)
    {
        return;
    }
    OtherBeam* slot = nullptr;
    for (OtherBeam& o : seatLamp().others)
    {
        if (o.player == player)
        {
            slot = &o;
            break;
        }
        if (!slot && host_framecount - o.frame > 1)
        {
            slot = &o; // (free: not shaped last frame; kept looking for his own)
        }
    }
    if (!slot)
    {
        return;
    }
    if (slot->player != player || host_framecount - slot->frame > 1)
    {
        // A new torch (or his, lit again): no length yet, no traces kept.
        slot->player = player;
        slot->length = -1.f;
        for (auto& ring : slot->traces)
        {
            for (BeamTrace& t : ring)
            {
                t.time = -1.0;
            }
        }
    }
    slot->frame          = host_framecount;
    const glm::vec3 lens = modelPointAt(p, shape().lens);
    const glm::vec3 dir  = p.rot * glm::vec3{1.f, 0.f, 0.f};
    easeBeamLength(lens, dir, range, slot->length, slot->time);
    const float strength = CLAMP(0.f, vr_flashlight_beam.value, 1.f) * CLAMP(0.f, vr_flashlight_beam_others.value, 2.f);
    shapeBeam(1, slot->beam, slot->traces, beamQualities[0], za::min(strength, 1.f), p, lens, dir, slot->length, litColor());
}

void drawOther(int player, const VrDrawnLamp& lamp, const glm::vec3& origin, view::ViewEntity& ve)
{
    if (!(lamp.flags & VrDrawnLamp::placedBit))
    {
        ve.visible = false;
        return;
    }
    const Pose p{origin + lamp.origin, lamp.rot};
    flashlightPlace(ve, p, false);
    ve.visible = ve.visible && (lamp.flags & VrDrawnLamp::shownBit) != 0;
    if (lamp.flags & VrDrawnLamp::litBit)
    {
        // (keys below yours, three a player)
        const int base = keyOthers - 3 * player;
        beamLights(p, za::max(64.f, lamp.range), {base, base - 1, base - 2}, true);
        shapeOther(player, p, za::max(64.f, lamp.range));
    }
}

int otherBeam(int player)
{
    for (const OtherBeam& o : seatLamp().others)
    {
        if (o.player == player && host_framecount - o.frame <= 1)
        {
            return o.beam.visible ? 1 : 0;
        }
    }
    return 0;
}

int otherBeams()
{
    int n = 0;
    for (const OtherBeam& o : seatLamp().others)
    {
        n += (o.player >= 0 && host_framecount - o.frame <= 1 && o.beam.visible) ? 1 : 0;
    }
    return n;
}

int otherLights(int player)
{
    const int base = keyOthers - 3 * player;
    int       n    = 0;
    for (const dlight_t& dl : cl_dlights)
    {
        n += (dl.key <= base && dl.key > base - 3 && dl.die >= cl.time && dl.radius > 0.f) ? 1 : 0;
    }
    return n;
}

void drawOpaque()
{
    if (!cord().visible() || !flashlightEnabled())
    {
        return;
    }
    // Its rings made once a frame, uploaded once and drawn in both eyes; the GPU makes the wire round them.
    CordDraw& d = seatLamp().cordDraw;
    if (d.builtFrame != host_framecount)
    {
        d.builtFrame = host_framecount;
        QVR_PROFILE("flashlight cord");
        const hands::State& s = hands::current();
        d.batch               = cord().build(0.5f * (s.eyeOrigin[0] + s.eyeOrigin[1]), flashlightScratch.rings, d.sides)
                                    ? gfx::uploadTube(flashlightScratch.rings)
                                    : gfx::TubeBatch{};
    }
    QVR_GPU_PROFILE("flashlight cord draw");
    gfx::drawTube(d.batch, d.sides, cord().albedo(), glm::normalize(glm::vec3{0.3f, 0.2f, 1.f}), cord().rust(), cord().flat());
}

bool cordDrawn()
{
    return flashlightEnabled() &&
           (vr_flashlight_cord.value == 2.f
                ? cord().visible()
                : vr_flashlight_cord.value != 0.f && magholster::gearCord(magholster::Gear::Lamp).visible());
}

// The lens lit, in the beam's colour: a disc over it, bright in the middle, added onto the scene (the skin's own
// fullbright lens was one colour). Drawn only with the torch's model (view::drawn): hidden (vr_flat_flashlight_hide,
// vr_shot_hide), its lens isn't left floating where it was (the beam and the light are the air's and the world's: they stay).
void drawLens()
{
    if (!st().on || !st().placed || !flashlightEnabled() || !st().model || !view::drawn(*st().model))
    {
        return;
    }
    const Pose&              p      = st().pose;
    const glm::vec3          dir    = p.rot * glm::vec3{1.f, 0.f, 0.f};
    const glm::vec3          a      = p.rot * glm::vec3{0.f, 1.f, 0.f};
    const glm::vec3          b      = p.rot * glm::vec3{0.f, 0.f, 1.f};
    const glm::vec3          centre = modelPointAt(p, shape().lens) + dir * (0.02f * units::worldScale());
    const float              r      = shape().lensRadius * units::worldScale();
    const glm::vec3          c      = beamColor() * (0.6f + 0.4f * CLAMP(0.f, vr_flashlight_brightness.value, 2.f));
    constexpr int            sides  = 16;
    za::Vector<gfx::Vertex>& fan    = flashlightScratch.fan;
    fan.clear();
    for (int i = 0; i < sides; i++)
    {
        const float t0 = 6.2831853f * static_cast<float>(i) / sides, t1 = 6.2831853f * static_cast<float>(i + 1) / sides;
        const gfx::Vertex m{centre, glm::vec2{0.f}, glm::vec4{c * 0.9f, 0.f}};
        const gfx::Vertex e0{centre + (a * za::cos(t0) + b * za::sin(t0)) * r, glm::vec2{0.f}, glm::vec4{c * 0.35f, 0.f}};
        const gfx::Vertex e1{centre + (a * za::cos(t1) + b * za::sin(t1)) * r, glm::vec2{0.f}, glm::vec4{c * 0.35f, 0.f}};
        fan.pushBackMultiple(m, e0, e1, m, e1, e0); // both faces (drawn either way round)
    }
    gfx::State state;
    state.shade        = gfx::Shade::Color;
    state.blend        = gfx::Blend::Premultiplied;
    state.depthTest    = true;
    state.depthWrite   = false;
    state.flatModelFov = true;
    gfx::draw(fan, gfx::sceneViewProjection(), state);
    st().lensFrame = host_framecount;
}

// One visible beam's cones (see Beam), as the eye at `eye` sees them, onto `triangles`.
void addBeam(const Beam& b, const glm::vec3& eye, za::Vector<gfx::Vertex>& triangles)
{
    const float m2u = units::metresToUnits();

    // The outer cone, and the core: its size of the outer's, its slope, its share of the light.
    struct Shell
    {
        float scale;
        float slope;
        float weight;
    };
    const Shell shells[] = {{1.f, spread, 0.5f}, {coreSpread / spread, coreSpread, 1.f}};

    gfx::Vertex grid[beamRings][beamSides];
    for (const Shell& shell : shells)
    {
        for (int i = 0; i < beamRings; i++)
        {
            for (int j = 0; j < beamSides; j++)
            {
                const float     reach = b.reach[i][j];
                const glm::vec3 pos   = b.axis[i] + b.around[j] * (b.radius[i] * za::min(shell.scale, reach));

                // Dark where a wall cuts it, fading in away from the wall.
                const float open = CLAMP(0.f, (reach - shell.scale) / (beamLookPast - 1.f), 1.f);

                // The cone seen face-on stands for a long way through the lit air, bright; seen
                // edge-on, for none: a soft volume rather than a shell with edges (squared, for a
                // beam brighter in its middle and soft at its edges).
                const glm::vec3 normal  = glm::normalize(b.around[j] - b.dir * shell.slope);
                const glm::vec3 toPoint = pos - eye;
                const float     away    = glm::length(toPoint);
                const float     cosine  = away > 0.01f ? za::abs(glm::dot(normal, toPoint)) / away : 0.f;
                const float     facing  = cosine * cosine;

                // None right at the eye (the lamp held up to the face).
                const float atEye = glm::smoothstep(0.1f * m2u, 0.4f * m2u, away);

                const float k = shell.weight * b.glow[i] * open * facing * atEye;
                // Added onto the scene (premultiplied, no alpha): the colour is the light added.
                grid[i][j] = {pos, glm::vec2{0.f}, glm::vec4{b.color * k, 0.f}};
            }
        }
        for (int i = 0; i + 1 < beamRings; i++)
        {
            for (int j = 0; j < beamSides; j++)
            {
                const int          jn = (j + 1) % beamSides;
                const gfx::Vertex& a  = grid[i][j];
                const gfx::Vertex& b  = grid[i][jn];
                const gfx::Vertex& c  = grid[i + 1][jn];
                const gfx::Vertex& d  = grid[i + 1][j];
                triangles.pushBackMultiple(a, b, c, a, c, d);
            }
        }
    }
}


void drawTranslucent()
{
    drawLens();
    glm::vec3 eye, right, up;
    gfx::sceneCamera(eye, right, up);
    za::Vector<gfx::Vertex>& triangles = flashlightScratch.triangles;
    triangles.clear();
    if (beam().visible && st().on && flashlightEnabled())
    {
        addBeam(beam(), eye, triangles);
    }
    // flashbeam: the other players' lit torches' beams shaped this frame (drawOther).
    if (vr_flashlight_beams.value >= 2.f)
    {
        for (const OtherBeam& o : seatLamp().others)
        {
            if (o.player >= 0 && o.frame == host_framecount && o.beam.visible)
            {
                addBeam(o.beam, eye, triangles);
            }
        }
    }
    if (triangles.empty())
    {
        return;
    }
    QVR_GPU_PROFILE("flashlight beams draw");
    gfx::State state;
    state.shade        = gfx::Shade::Color;
    state.blend        = gfx::Blend::Premultiplied;
    state.depthTest    = true;
    state.depthWrite   = false;
    state.flatModelFov = true;
    gfx::draw(triangles, gfx::sceneViewProjection(), state);
}

void notePress(int hand)
{
    if (hand < 0 || hand > 1)
    {
        return;
    }
    st().pressLit[hand]  = st().hovered[hand];
    st().pressGame[hand] = st().placed && (st().mode == Mode::Mounted || st().mode == Mode::Returning) &&
                           gameGripWins(hands::current(), hand);
    st().presses[hand]++;
}

bool button(int hand, Button b, bool pressed)
{
    if (hand < 0 || hand > 1)
    {
        return false;
    }
    const bool grip = b == Button::Grip;
    if (grip)
    {
        st().gripDown[hand] = pressed;
    }
    bool& swallowed = st().swallowed[hand][static_cast<int>(b)];

    if (!pressed)
    {
        if (!swallowed)
        {
            return false;
        }
        swallowed = false;
        if (grip && st().mode == Mode::Held && st().holder == hand)
        {
            const hands::State& s = hands::current();
            // Let go with the other hand gripping at it (or with the hands together, as a weapon is passed at the
            // hand switch spot): that hand keeps it. If the game saw that hand's grip, it must see it let go.
            const int         other = 1 - hand;
            view::WeaponMount gun;
            if (st().gripDown[other] && canTakeOver(s, other))
            {
                bool& otherGrip      = st().swallowed[other][static_cast<int>(Button::Grip)];
                st().tookGrip[other] = !otherGrip;
                otherGrip            = true;
                handOver(s, other);
            }
            // Let go where B/Y would clip it on (lit up): with vr_flashlight_auto_gun / _auto_head, it clips on there
            // (the author's notes: no button press).
            else if (vr_flashlight_auto_gun.value != 0.f && st().nearGun && clipMount(other, gun))
            {
                clipOn(other, gun);
            }
            else if (vr_flashlight_auto_head.value != 0.f && st().nearHead)
            {
                clipOnHead(st().nearHeadSide);
            }
            else
            {
                letGo(s, mountPose(s), true);
            }
        }
        return true;
    }

    if (!flashlightEnabled() || key_dest != key_game || !st().placed)
    {
        return false;
    }

    const hands::State& s       = hands::current();
    const bool          holding = st().mode == Mode::Held && st().holder == hand;
    // (What lit the lamp for this hand: reachesLamp.)
    const bool atLamp = reachesLamp(s, hand);
    if (!atLamp && st().mode != Mode::Held && hand != st().gunHand && handAt(s, hand))
    {
        // A two-handed grip, a draw from the holster next to it.
        Con_DPrintf("torch press ignored: the %s hand's is the game's (hotspot %d%s)\n",
                    hand == HAND_MAIN ? "main" : "off",
                    static_cast<int>(s.hotspot[hand]),
                    otherWeaponNear(s, hand) ? ", at the other hand's weapon" : "");
    }

    // The trigger at the lamp switches it only from an empty hand: a hand holding a weapon (a gun, a melee weapon)
    // fires or swings it there, as anywhere (his note vrtesthall_2026-11-08_17-29-05: the shotgun over the chest lamp
    // switched it instead of firing).
    const bool triggerAtLamp = atLamp && handEmpty(hand);
    // Always on Head: only the trigger at it, switching it; nothing takes it off (the grip and B/Y are the game's).
    if (headMode())
    {
        if (b == Button::Trigger && triggerAtLamp && deliberate(hand, b))
        {
            toggle(hand);
            swallowed = true;
            return true;
        }
        return false;
    }

    if (b == Button::Secondary)
    {
        // Held near the other hand's gun: either hand's B/Y clips it on.
        view::WeaponMount gun;
        if (st().mode == Mode::Held && st().nearGun && clipMount(1 - st().holder, gun))
        {
            clipOn(1 - st().holder, gun);
            swallowed = true;
            return true;
        }
        // Held at the head: either hand's B/Y clips it on there (a head torch).
        if (st().mode == Mode::Held && st().nearHead)
        {
            clipOnHead(st().nearHeadSide);
            swallowed = true;
            return true;
        }
        // Held elsewhere: the holding hand's B/Y flips the grip (low / overhead).
        if (holding)
        {
            flip(hand);
            swallowed = true;
            return true;
        }
        // On a gun: the free hand at the lamp takes it off with its B/Y (or with the gun hand's while
        // it grips the lamp). Gripping, the lamp goes into it; otherwise back to the belt.
        if (st().mode == Mode::OnGun && st().gunHand >= 0)
        {
            const int freeHand = 1 - st().gunHand;
            if (handNear(s, freeHand) && (hand == freeHand || st().gripDown[freeHand]) && deliberate(hand, b))
            {
                const bool into = st().gripDown[freeHand] && handEmpty(freeHand);
                clipOff(s, into ? freeHand : -1);
                if (into)
                {
                    // The lamp has the grip now: its release sends it home. If the game saw the press
                    // (a hand on the gun's foregrip), it must see the grip let go.
                    bool& gripSwallowed     = st().swallowed[freeHand][static_cast<int>(Button::Grip)];
                    st().tookGrip[freeHand] = !gripSwallowed;
                    gripSwallowed           = true;
                }
                swallowed = true;
                return true;
            }
        }
        // On the head: a hand at the lamp takes it off with its B/Y, as from a gun: gripping, into that hand;
        // otherwise back to the belt.
        if (st().mode == Mode::OnHead && atLamp && deliberate(hand, b))
        {
            const bool into = st().gripDown[hand] && handEmpty(hand);
            clipOffHead(s, into ? hand : -1);
            if (into)
            {
                bool& gripSwallowed = st().swallowed[hand][static_cast<int>(Button::Grip)];
                st().tookGrip[hand] = !gripSwallowed;
                gripSwallowed       = true;
            }
            swallowed = true;
            return true;
        }
        return false;
    }

    // A grip pressed by the hand already holding it (given without one: vr_flashlight_give) is the torch's: its
    // release lets go.
    if (grip && holding)
    {
        swallowed = true;
        return true;
    }
    if (!grip && (holding || (triggerAtLamp && deliberate(hand, b))))
    {
        toggle(hand);
        swallowed = true;
        return true;
    }
    // The other hand's grip at the torch in a hand: it takes it (the hand-over; the first hand's release then does
    // nothing). Not while it is the game's (a holster there).
    if (grip && st().mode == Mode::Held && st().holder == 1 - hand && canTakeOver(s, hand) && !gameGripWins(s, hand) &&
        deliberate(hand, b))
    {
        handOver(s, hand);
        swallowed = true;
        return true;
    }
    // (On a gun, a grip at the lamp is the game's: the foregrip is near. B/Y takes it off.) On the head, a deliberate
    // grip at it takes it off into the hand. On the belt (or on its way home) it is a holster slot like the others
    // (round 26, "flashgrab"; his note 2026-11-26 19:58: a quick grab often missed it, the hand had to stop half a
    // second): any grip in its grab zone takes it, the hand moving or not, open before or not.
    if (grip && atLamp && st().mode != Mode::OnGun && handEmpty(hand) && (onBelt() || deliberate(hand, b)))
    {
        gripTake(s, hand);
        swallowed = true;
        return true;
    }
    // Not taken now: pressed on the way to the lamp, or at it still moving, it may take it as the hand comes to rest
    // there with the grip held (lateGrips). The game sees the press meanwhile.
    if (grip)
    {
        startLate(s, hand);
    }
    return false;
}

void flicks()
{
    if (flashlightEnabled() && key_dest == key_game && cl.stats[STAT_HEALTH] > 0 && !cl.intermission)
    {
        flickFlip(hands::current());
    }
}

void lateGrips()
{
    const hands::State& s   = hands::current();
    const InputState&   in  = tracking().input;
    const float         m2u = units::metresToUnits();
    for (int hand = 0; hand < 2; hand++)
    {
        if (st().lateUntil[hand] < 0.0)
        {
            continue;
        }
        const auto end = [&](const char* why)
        {
            Con_DPrintf("flashlight: the %s hand's late grip ended: %s\n", hand == HAND_MAIN ? "main" : "off", why);
            st().lateUntil[hand] = -1.0;
        };
        if (!flashlightEnabled() || headMode() || key_dest != key_game || !st().placed || !s.valid || !in.hands[hand].grip)
        {
            end("let go");
            continue;
        }
        // A slowed hand still catching up with its controller (slow motion) may take longer.
        if (timescale::handLag(CL_SeatIndex(), hand) > lateLag)
        {
            st().lateUntil[hand] = za::max(st().lateUntil[hand], realtime + lateFor);
        }
        if (realtime > st().lateUntil[hand])
        {
            end("too late");
            continue;
        }
        const int fg = cl.stats[hand == HAND_MAIN ? protocol::STAT_QVR_FGMAIN : protocol::STAT_QVR_FGOFF] & 3;
        if (st().mode == Mode::Held || st().mode == Mode::OnGun || hand == st().gunHand || !handEmpty(hand) ||
            held::heldEntity(hand) != 0 || (cl.stats[protocol::STAT_QVR_CLIMB] & (1 << hand)) != 0 ||
            fg >= (vr_forcegrab_button.ofThisSeat() != 0.f ? 3 : 2)) // (a grip's own lock: the torch at the hand wins)
        {
            end("the game's (a weapon, a hold, a force grab) or the torch taken");
            continue;
        }
        if (onBelt())
        {
            end("the torch is on the belt: no closed-hand grab");
            continue;
        }
        if (realtime < st().punchUntil[hand])
        {
            end("a punch");
            continue;
        }
        const float d          = lampDistance(s, hand);
        st().lateNearest[hand] = za::min(st().lateNearest[hand], d);
        if (d > st().lateNearest[hand] + lateBack * m2u)
        {
            end("moved away");
            continue;
        }
        // What lights the lamp (reachesLamp, on the same hands), the hand come to rest at it.
        if (!reachesLamp(s, hand) || !still(s, hand))
        {
            continue;
        }
        st().lateUntil[hand] = -1.0;
        Con_DPrintf("flashlight: late grip, %.2f s after the press\n", realtime - st().latePressed[hand]);
        gripTake(s, hand);
        // The game saw the press: it must see the grip let go (vr_input.cpp); the release is the torch's.
        bool& swallowed     = st().swallowed[hand][static_cast<int>(Button::Grip)];
        st().tookGrip[hand] = !swallowed;
        swallowed           = true;
    }
}

bool tookGrip(int hand)
{
    if (hand < 0 || hand > 1 || !st().tookGrip[hand])
    {
        return false;
    }
    st().tookGrip[hand] = false;
    return true;
}

void reset()
{
    Con_DPrintf("flashlight: reset (a fresh start)\n");
    // (Always on Head: on at a fresh start. Flatscreen play: off, F lights it; his note 2026-11-13: lit at the start
    // was only a test aid from before F was bound.)
    st().on             = headMode() && !flatplay::active();
    st().mode           = Mode::Mounted;
    st().holder         = -1;
    st().gunHand        = -1;
    st().gunModel       = nullptr;
    st().gunSlot        = -1;
    st().restorePending = false;
    st().nearGun        = false;
    st().nearHead       = false;
    st().placed         = false;
    killLights();
}

namespace
{
// Out for the next level, left where it is worn.
void putOut(FlashlightState& lamp)
{
    lamp.on = false;
    if (headMode())
    {
        lamp.mode = Mode::OnHead; // worn but off: restoreState lights a head lamp only when restored off the head
    }
}
} // namespace

void remoteLevelChange()
{
    putOut(st());
    Con_DPrintf("flashlight: put out for the server's next level\n");
}

namespace
{
unsigned packLamp(const FlashlightState& lamp)
{
    const Mode mode = lamp.mode == Mode::Returning ? Mode::Mounted : lamp.mode;
    return unsigned(lamp.on) | (unsigned(mode) << 1) | (unsigned(lamp.holder + 1) << 4) |
           (unsigned(lamp.gunHand + 1) << 6) | (unsigned(lamp.headSide > 0.f) << 8) | (unsigned(lamp.overhead[0]) << 9) |
           (unsigned(lamp.overhead[1]) << 10) | (unsigned(za::clamp(lamp.gunSlot + 1, 0, 255)) << 11);
}
} // namespace

void saveState(bool levelChange)
{
    const auto ctx  = seat::currentCtx({});
    auto&      lamp = seatLamp(ctx.mutableSeat()).st;
    if (levelChange)
    {
        // Off in the client too: splitscreen and coop save no parm (saveState: one player only), so the seat's own
        // state is what the next level starts from; and a frame run before the new world is seen saves this.
        putOut(lamp);
    }
    unsigned packed{};
    if (lamp.restorePending || ctx.client().intermission)
    {
        // Waited out (the state saved as the intermission began stays); an intermission's exit: that state, put out.
        if (!levelChange || !solo::session().read(ctx.index(), solo::Gear::Lamp, packed))
            return;
        packed &= ~1u;
        if (headMode())
            packed = (packed & ~(7u << 1)) | (unsigned(Mode::OnHead) << 1);
        Con_DPrintf("flashlight: put out for the level change (%s)\n", lamp.restorePending ? "restoring" : "intermission");
    }
    else
    {
        packed = packLamp(lamp);
    }
    solo::session().write(ctx.index(), solo::Gear::Lamp, packed);
}

namespace
{
LampPersistent unpackLamp(unsigned packed)
{
    LampPersistent lamp;
    const unsigned mode = (packed >> 1) & 7;
    lamp.on             = (packed & 1) != 0;
    lamp.mode           = mode <= unsigned(Mode::OnHead) ? Mode(mode) : Mode::Mounted;
    lamp.holder         = za::clamp(int((packed >> 4) & 3) - 1, -1, 1);
    lamp.gunHand        = za::clamp(int((packed >> 6) & 3) - 1, -1, 1);
    lamp.headSide       = (packed & 256) ? 1.f : -1.f;
    lamp.overhead[0]    = (packed & 512) != 0;
    lamp.overhead[1]    = (packed & 1024) != 0;
    lamp.gunSlot        = int((packed >> 11) & 255) - 1;
    return lamp;
}

void applyLamp(FlashlightState& lamp, const LampPersistent& saved)
{
    lamp.persistent() = saved;
    // Flatscreen play (-flatscreenmode) excepted: F switches the torch there (vr_flatplay.cpp reads the key and sends
    // the engine's own vr_flashlight_toggle), and a save keeps his choice. A level change puts it out in every mode
    // (saveState(true), 2026-12-17). A new game has nothing saved yet: out, and F lights it (2026-11-13).
    if (headMode() && lamp.mode != Mode::OnHead && !flatplay::active())
    {
        lamp.on = true; // Always on Head, a save made in another mode (or a new game's empty state): worn at once, on
    }
    lamp.swallowed[0][static_cast<int>(Button::Grip)] = lamp.mode == Mode::Held && lamp.holder == 0;
    lamp.swallowed[1][static_cast<int>(Button::Grip)] = lamp.mode == Mode::Held && lamp.holder == 1;
    lamp.gunModel                                     = nullptr;
    lamp.placed                                       = false;
    lamp.clipPending                                  = false;
    lamp.clipAt = lamp.flipAt[0] = lamp.flipAt[1] = -10.0;
    Con_DPrintf("flashlight: restored state %u (mode %u, on %d)\n", packLamp(lamp), unsigned(lamp.mode), lamp.on);
}

} // namespace

void restoreState()
{
    const auto ctx = seat::currentCtx({});
    unsigned   packed{};
    if (solo::session().read(ctx.index(), solo::Gear::Lamp, packed))
        applyLamp(seatLamp(ctx.mutableSeat()).st, unpackLamp(packed));
}

void savePlayer(savefx::Writer& w)
{
    const auto& lamp  = st();
    auto        saved = lamp.persistent();
    w.u8(3);
    player::fields(w, saved);
    if (saved.mode == Mode::Returning)
        lamp.flight.save(w);
}

void restorePlayer(savefx::Reader& r)
{
    const auto     version = r.u8();
    LampPersistent saved;
    if (version == 3)
        player::fields(r, saved);
    else if (version == 1 || version == 2)
    {
        // Version 1 stored only flight. Version 2 used the solo transition bits.
        const unsigned packed = version == 2 ? r.u32() : packLamp(st());
        const auto     mode   = (packed >> 1) & 7;
        if (mode > unsigned(Mode::OnHead) || mode == unsigned(Mode::Returning) || ((packed >> 4) & 3) == 3 ||
            ((packed >> 6) & 3) == 3)
            return;
        saved = unpackLamp(packed);
        if (version == 1 || r.u8())
        {
            saved.mode       = Mode::Returning;
            saved.releasedBy = r.u8() - 1;
        }
    }
    else
        return;
    const bool         loose = saved.mode == Mode::Returning;
    magholster::Flight flight;
    if (!r.ok || saved.mode > Mode::OnHead || saved.holder < -1 || saved.holder > 1 || saved.gunHand < -1 ||
        saved.gunHand > 1 || saved.gunSlot < -1 || saved.gunSlot > 254 || saved.releasedBy < -1 || saved.releasedBy > 1 ||
        (saved.headSide != 1.f && saved.headSide != -1.f) || (saved.mode == Mode::Held && saved.holder < 0) ||
        (saved.mode == Mode::OnGun && saved.gunHand < 0) || (loose && !flight.restore(r)) || r.p != r.end)
        return;
    if (loose && headMode())
        saved.mode = Mode::Mounted;
    auto& lamp = st();
    applyLamp(lamp, saved);
    lamp.world          = cl.worldmodel;
    lamp.viewGeneration = worldGeneration();
    lamp.restorePending = false;
    if (loose && !headMode())
    {
        lamp.flight     = flight;
        lamp.releasedAt = flight.released;
    }
}

void onGameDirChanged()
{
    gunSpots.spots.clear(); // keyed by model name: another game's model of the same name may differ
    shape_.read = false;
}

void onModelsReloaded(bool torch)
{
    gunSpots.spots.clear(); // a gun's shape may have changed
    if (!torch)
    {
        return;
    }
    shape_.read        = false;
    const Shape& sh    = shape();
    const float  thick = sh.outline.empty() ? 0.039f : torchThickness() * 2.f;
    Con_Printf(
        "vr_model_reload: %s: lens at (%.3f %.3f %.3f), radius %.3f%s; tail at x %.3f, switch at (%.3f %.3f "
        "%.3f); %.1f cm long, %.1f cm thick at most\n",
        modelName,
        sh.lens.x,
        sh.lens.y,
        sh.lens.z,
        sh.lensRadius,
        sh.fromModel ? "" : " (NOT from the model: the default)",
        sh.cap.x,
        sh.switchAt.x,
        sh.switchAt.y,
        sh.switchAt.z,
        (sh.front - sh.cap.x) / units::perMetre * 100.f,
        thick * 100.f);
}

bool holds(int hand)
{
    return flashlightEnabled() && st().mode == Mode::Held && st().holder == hand;
}

bool litFor(int hand)
{
    return flashlightEnabled() && hand >= 0 && hand < 2 && st().hovered[hand];
}

float reachRatio(const hands::State& s, int hand)
{
    if (!flashlightEnabled() || !st().placed || !s.valid || hand < 0 || hand > 1 || st().mode == Mode::Held ||
        hand == st().gunHand)
    {
        return 1e9f;
    }
    // As handNear: from the lamp's axis, tail to lens.
    const Pose      lamp  = lampFor(s);
    const glm::vec3 a     = modelPointAt(lamp, shape().cap);
    const glm::vec3 ab    = modelPointAt(lamp, shape().lens) - a;
    const float     t     = za::clamp(glm::dot(s.pos[hand] - a, ab) / za::max(glm::dot(ab, ab), 1e-4f), 0.f, 1.f);
    float           ratio = glm::distance(s.pos[hand], a + ab * t) / (grabReach() * units::metresToUnits());
    if (st().mode == Mode::OnHead)
    {
        // As handAtHeadTorch: or the fist in the head's zone on the torch's side.
        const HeadZone  z    = headZone(s);
        const glm::vec3 fist = modelPointAt(handPose(s, hand), glm::vec3{0.f});
        ratio = za::min(ratio, glm::distance(fist, z.temple[st().headSide > 0.f ? 1 : 0]) / za::max(z.radius, 1e-3f));
    }
    return ratio;
}

bool beltSlot(const hands::State& s, BeltSlot& out)
{
    if (!flashlightEnabled() || headMode() || !s.valid)
    {
        return false;
    }
    const Pose p = mountPose(s);
    out.tail     = modelPointAt(p, shape().cap);
    out.lens     = modelPointAt(p, shape().lens);
    out.middle   = 0.5f * (out.tail + out.lens);
    out.rot      = p.rot;
    out.reach    = grabReach() * units::metresToUnits();
    return true;
}

float beltRatio(const BeltSlot& slot, const glm::vec3& p)
{
    // As lampDistance: from the axis, tail to lens.
    const glm::vec3 ab = slot.lens - slot.tail;
    const float     t  = za::clamp(glm::dot(p - slot.tail, ab) / za::max(glm::dot(ab, ab), 1e-4f), 0.f, 1.f);
    return glm::distance(p, slot.tail + ab * t) / za::max(slot.reach, 1e-3f);
}

void setBeltTurn(const hands::State& s, const glm::quat& rot)
{
    if (!s.valid)
    {
        return;
    }
    // The turn in the pelvis's frame (mountPose's): rot's axes (the beam, its left, the switch's side) from hanging lens
    // down, switch forward (base: the beam -z, its left y, the switch x), then Rz(a) Ry(b) Rx(c) read back (beltTurn).
    const avatar::Torso torso = avatar::drawnTorso(s);
    const glm::vec3     up = torso.pelvis.rot[0], fwd = torso.pelvis.rot[2];
    const glm::mat3     frame{fwd, glm::cross(up, fwd), up};
    const glm::mat3     base{glm::vec3{0.f, 0.f, -1.f}, glm::vec3{0.f, 1.f, 0.f}, glm::vec3{1.f, 0.f, 0.f}};
    const glm::mat3     m    = glm::transpose(frame) * glm::mat3_cast(rot) * glm::transpose(base);
    const float         a    = za::atan2(m[0][1], m[0][0]);
    const float         b    = za::asin(za::clamp(-m[0][2], -1.f, 1.f));
    const float         c    = za::atan2(m[1][2], m[2][2]);
    const float         side = vr_flashlight_side.value != 0.f ? -1.f : 1.f;
    const auto          set  = [](cvar_t& var, float degrees)
    {
        const float v = ZA_MATH_ROUNDF(degrees * 2.f) * 0.5f;
        if (za::fabs(var.value - v) > 1e-4f)
        {
            Cvar_SetValueQuick(&var, v);
        }
    };
    set(vr_flashlight_tilt, -glm::degrees(b));
    set(vr_flashlight_yaw, glm::degrees(a) * side);
    set(vr_flashlight_roll, glm::degrees(c) * side);
}

bool heldPlace(const hands::State& s, int hand, glm::vec3& origin, glm::vec3& angles)
{
    if (!holds(hand))
    {
        return false;
    }
    // While it spins over, the grasp holds the grip it had (solved once, not chased through the turn); at the end
    // it is solved for the new one and blends to it (vr_hand_fit_blend).
    const bool      spinning = vr_gametime - st().flipAt[hand] < flipTime;
    const Pose      p        = spinning ? handPoseTurned(s, hand, st().overhead[hand] ? 0.f : 1.f) : handPose(s, hand);
    const glm::mat3 m        = glm::mat3_cast(p.rot);
    const glm::vec3 a        = hands::anglesFromVectors(m[0], m[2]);
    origin                   = p.pos;
    angles                   = glm::vec3{-a.x, a.y, a.z};
    return true;
}

bool fingers(int hand, Fingers& out)
{
    if (!holds(hand))
    {
        return false;
    }
    // The grip the grasp is solved for (heldPlace: while it spins over, the one it had) sets the fingers; the tweaks and
    // the thumb's place go from one grip's to the other's as it turns, as the curls ease (vr_finger_blending_speed).
    const bool spinning  = vr_gametime - st().flipAt[hand] < flipTime;
    const bool overhead  = spinning ? !st().overhead[hand] : st().overhead[hand];
    out                  = gripFingers(overhead);
    const float   turned = turnedAt(hand, vr_gametime);
    const Fingers lo = gripFingers(false), hi = gripFingers(true);
    for (int f = 0; f < 5; f++)
    {
        out.bias[f] = glm::mix(lo.bias[f], hi.bias[f], turned);
    }
    out.thumb = glm::mix(lo.thumb, hi.thumb, turned);
    return true;
}

bool wantsSecondary(int hand)
{
    return holds(hand) || (flashlightEnabled() && !headMode() && handAtHeadTorch(hands::current(), hand));
}


bool beamNow(glm::vec3& lens, glm::vec3& dir, float& range, float& cosOuter)
{
    // Lit this frame or the last few (lightBeam runs as the view is set up; a server frame may come between).
    if (!seatLamp().beamNow.lit || cl.time - seatLamp().beamNow.at > 0.25 || cl.time < seatLamp().beamNow.at)
    {
        return false;
    }
    lens     = seatLamp().beamNow.lens;
    dir      = seatLamp().beamNow.dir;
    range    = seatLamp().beamNow.range;
    cosOuter = za::cos(glm::radians(outerAngle));
    return true;
}

bool ownsLight(int key)
{
    return key == keySpot || key == keySpill || key == keyLamp;
}

} // namespace qvr::flashlight

extern "C" void VR_OnRemoteLevelChange()
{
    qvr::flashlight::remoteLevelChange();
}
