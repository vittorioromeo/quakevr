// vr_gatepicture.cpp -- see vr_gatepicture.hpp.

#include "vr_gatepicture.hpp"

#include "vr_alloccount.h"
#include "vr_ambient.hpp"
#include "vr_ao.hpp"
#include "vr_api_content.h"
#include "vr_api_fs.h"
#include "vr_api_render.h"
#include "vr_device.hpp"
#include "vr_diskcache.hpp"
#include "vr_geom.hpp"
#include "vr_gatetransition.hpp" // (archGlow)
#include "vr_gfx.hpp"            // (gfx::glProgram)
#include "vr_glutil.hpp"
#include "vr_jobs.hpp"
#include "vr_lighting.hpp"
#include "vr_main.hpp"
#include "vr_profile.hpp"
#include "vr_stereo.hpp"
#include "vr_svstatus.hpp"
#include "vr_trace_client.hpp"
#include "cvars/vr_cvars_misc_a.hpp"
#include "cvars/vr_cvars_misc_r.hpp"
#include "cvars/vr_cvars_relight.hpp"

#include "q_defs.h"
#include "cmd.h"
#include "common.h"
#include "client.h"
#include "console.h"
#include "gl_model.h"
#include "gl_texmgr.h"
#include "glquake.h"
#include "host.h"
#include "image.h"
#include "miniz.h"
#include "render.h"
#include "sys.h"

#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/gtc/packing.hpp>
#include <glm/vec3.hpp>

#include <stdio.h>
#include <stdlib.h>

#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Container/Array.hpp"
#include "Zancle/Base/Memcpy.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strlen.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Exp2.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/Log2.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sqrt.hpp"
#include "Zancle/String/String.hpp"
#include "Zancle/Vocabulary/UniquePtr.hpp"

namespace qvr::gatepicture
{
namespace
{

constexpr unsigned pictureVersion = 2;  // (bumped when the picture is made another way: taken again)
constexpr int      pictureSize  = 2048; // the picture's side: the half sphere in front, equal areas (LiquidGatePicture)
constexpr int      faceSize     = 1536; // each of its five views' side
constexpr float    standingEye  = 46.f; // a standing player's eye over the floor: the picture's, over both floors
constexpr float    arrivalReach = 64.f; // the player this near the start point: what is round it was sent
constexpr float    colourTop    = 4.f;  // the brightest colour a file holds (its square root in 8 bits)
constexpr double   fadeSeconds  = 0.5;  // the picture coming up over the shimmer
constexpr int      rowsAFrame   = 64;   // a picture's rows sent to the texture a frame (1 MB of the 32)
constexpr char     pictureMagic[5] = "QGPC";
constexpr unsigned preparedBit     = 1u << 31; // a file's second number: its size, and this: the preparation's
constexpr const char* pictureExt   = "gpc";

constexpr za::SizeT texels   = static_cast<za::SizeT>(pictureSize) * pictureSize;
constexpr za::SizeT rawBytes = texels * 4 * sizeof(za::U16); // (RGBA16F)
constexpr za::SizeT fileRaw  = texels * 5;                   // (planes: r, g, b, the distance's high and low bytes)

// One view into the picture: the texels whose direction lies in it. Its axes in the picture's space (x ahead, y right,
// z up); the distance is along the texel's ray, from the view's depth (reversed Z).
constexpr const char* gatherFs = R"(#version 430
layout(binding = 0) uniform sampler2D Colour;
layout(binding = 1) uniform sampler2D Depth;
layout(location = 0) uniform vec4 Ahead; // w: the picture's side
layout(location = 1) uniform vec4 Right; // w: the near plane
layout(location = 2) uniform vec4 Up;    // w: the far plane
layout(location = 0) out vec4 Out;
void main()
{
    vec2 p = gl_FragCoord.xy / Ahead.w * 2.0 - 1.0;
    float l = dot(p, p);
    if(l > 1.0) // (outside the half sphere: its edge drawn out, for the filtering)
    {
        p /= sqrt(l);
        l = 1.0;
    }
    vec3 d = vec3(1.0 - l, p * sqrt(2.0 - l));
    vec3 e = vec3(dot(d, Ahead.xyz), dot(d, Right.xyz), dot(d, Up.xyz));
    if(e.x <= 0.0 || any(greaterThan(abs(e.yz), vec2(e.x * 1.0005))))
        discard;
    vec2 uv = e.yz / e.x * 0.5 + 0.5;
    ivec2 size = textureSize(Colour, 0), last = size - 1;
    vec2 t = uv * vec2(size) - 0.5;
    ivec2 i = ivec2(floor(t));
    vec2 f = t - vec2(i);
    vec3 a = texelFetch(Colour, clamp(i, ivec2(0), last), 0).rgb;
    vec3 b = texelFetch(Colour, clamp(i + ivec2(1, 0), ivec2(0), last), 0).rgb;
    vec3 c = texelFetch(Colour, clamp(i + ivec2(0, 1), ivec2(0), last), 0).rgb;
    vec3 g = texelFetch(Colour, clamp(i + ivec2(1, 1), ivec2(0), last), 0).rgb;
    float z = texelFetch(Depth, clamp(ivec2(uv * vec2(size)), ivec2(0), last), 0).r;
    float ahead = Up.w * Right.w / ((Up.w - Right.w) * z + Right.w);
    Out = vec4(max(mix(mix(a, b, f.x), mix(c, g, f.x), f.y), vec3(0.0)), min(ahead / e.x, 60000.0));
}
)";

// Where a picture is kept: the campaign, its map, the kind of relighting (lookKind).
struct Place
{
    int                campaign = -1; // (-1: none)
    int                kind     = 0;
    unsigned long long key      = 0;
    char               name[96]{}; // "hipnotic/start, relit", for the console
    [[nodiscard]] bool operator==(const Place& o) const
    {
        return campaign == o.campaign && key == o.key;
    }
};

struct Spot // an info_player_start
{
    glm::vec3 origin{0.f};
    float     yaw = 0.f;
};

struct Gate // the hub's gate: its teleport faces' box, the picture's eye in its plane
{
    bool      found = false;
    glm::vec3 mins{0.f}, maxs{0.f}, eye{0.f};
};

enum class Shown
{
    None,    // no picture for the place chosen
    Loading, // its file being read
    Ready,   // in the texture
};

struct State
{
    // Taking
    int                   takeGeneration = -1; // the map looked at (once, its first frame)
    bool                  take           = false;
    bool                  forceTake      = false; // (vr_gate_picture take)
    Taking                taking         = Taking::Visit;
    Looked                looked         = Looked::None; // of takeGeneration's map
    Place                 takePlace;
    unsigned              takeLook = 0;
    Spot                  takeSpot;
    za::Vector<entity_t*> entities; // the frame's, before the hands and the body
    GLuint                program    = 0;
    bool                  failed     = false;
    GLuint                packBuffer = 0; // the picture read back, the GPU then the pool at it
    GLsync                packFence  = nullptr;
    Place                 packPlace;
    unsigned              packLook = 0;
    jobs::Future<int>     packing; // its file's bytes
    double                takenAt = 0.0;
    float                 takeMs  = 0.f;

    // Showing
    int                 hubGeneration = -1;
    Gate                gate;
    int                 choice = -2; // the campaign chosen, as last looked at
    Place               wanted;
    Shown               shown    = Shown::None;
    double              nextLook = 0.0;
    GLuint              texture  = 0; // (kept from choice to choice in the hub: none made in play)
    za::Vector<za::U16> pixels;       // the file's picture on its way to the texture: the pool's while `loading`
    int                 rowsSent = 0; // ... its rows in the texture already
    Place               loadingPlace;
    jobs::Future<bool>  loading;
    double              readyAt = 0.0;
    bool                hidden  = false; // (vr_gate_picture off: a test aid)
};
mem::Device<State> st;

[[nodiscard]] za::String buildName()
{
    constexpr unsigned parts[] = {pictureVersion, static_cast<unsigned>(pictureSize)};
    return diskcache::buildOf(parts, 2);
}

// ---- The map's entities --------------------------------------------------------------------------------------------

struct MapEntity
{
    char      classname[64]{}, map[64]{};
    int       submodel = -1;
    glm::vec3 origin{0.f};
    float     yaw = 0.f;
};

template <class F>
void forEachMapEntity(const qmodel_t* world, F&& f)
{
    const char* data = world->entities;
    while (data)
    {
        data = COM_Parse(data);
        if (!data || com_token[0] != '{')
        {
            return;
        }
        MapEntity e;
        for (;;)
        {
            data = COM_Parse(data);
            if (!data)
            {
                return;
            }
            if (com_token[0] == '}')
            {
                break;
            }
            char key[64];
            q_strlcpy(key, com_token, sizeof(key));
            data = COM_Parse(data);
            if (!data)
            {
                return;
            }
            glm::vec3 v{0.f};
            if (!ZA_STRCMP(key, "classname"))
            {
                q_strlcpy(e.classname, com_token, sizeof(e.classname));
            }
            else if (!ZA_STRCMP(key, "map"))
            {
                q_strlcpy(e.map, com_token, sizeof(e.map));
            }
            else if (!ZA_STRCMP(key, "model") && com_token[0] == '*')
            {
                e.submodel = Q_atoi(com_token + 1);
            }
            else if (!ZA_STRCMP(key, "origin") && sscanf(com_token, "%f %f %f", &v.x, &v.y, &v.z) == 3)
            {
                e.origin = v;
            }
            else if (!ZA_STRCMP(key, "angle"))
            {
                e.yaw = Q_atof(com_token);
            }
            else if (!ZA_STRCMP(key, "angles") && sscanf(com_token, "%f %f %f", &v.x, &v.y, &v.z) == 3)
            {
                e.yaw = v.y;
            }
        }
        f(e);
    }
}

// ---- Where a picture is kept ---------------------------------------------------------------------------------------

// The kind of relighting `map` of the campaign in `folder` is played with (VR_ModelFile's choice, told from the hub
// too, where the campaign's own folder may not be searched): 2 relit in the game, 1 relight_maps.py's, 0 as it came.
[[nodiscard]] int lookKind(const char* folder, const char* map)
{
    if (vr_relit_maps.value == 0.f)
    {
        return 0;
    }
    if (vr_relight_use.value != 0.f && COM_FileExists(va("relit_custom/%s/maps/%s.bsp", folder, map), nullptr))
    {
        return 2;
    }
    return COM_FileExists(va("relit/%s/maps/%s.bsp", folder, map), nullptr) ? 1 : 0;
}

// The hub's choice the map in play belongs to.
[[nodiscard]] int choiceHere(const char* map)
{
    return !ZA_STRCMP(map, "vrarena") ? static_cast<int>(VR_HUB_ARENA) : VR_ActiveCampaign();
}

[[nodiscard]] Place placeOf(int campaign)
{
    const char* folder = VR_CampaignFolder(choiceCampaign(campaign));
    const char* map    = firstMap(campaign);
    Place       p;
    p.campaign = campaign;
    p.kind     = lookKind(folder, map);
    q_snprintf(p.name,
               sizeof(p.name),
               "%s/%s%s",
               folder,
               map,
               p.kind == 2   ? ", relit here"
               : p.kind == 1 ? ", relit"
                             : "");
    p.key = diskcache::fnv(diskcache::fnvStart, folder, ZA_STRLEN(folder) + 1);
    p.key = diskcache::fnv(p.key, map, ZA_STRLEN(map) + 1);
    p.key = diskcache::fnv(p.key, &p.kind, sizeof(p.kind));
    return p;
}

// What the map in play shows: its lightmaps, entities and textures' sizes (a texture pack's are others).
[[nodiscard]] unsigned lookHash(const qmodel_t* world)
{
    unsigned long long h = ambient::lightKey(world);
    h                    = diskcache::fnv(h, world->entities, world->entities ? ZA_STRLEN(world->entities) : 0);
    for (int i = 0; i < world->numtextures; i++)
    {
        const texture_t* t = world->textures[i];
        if (t && t->gltexture)
        {
            const unsigned size[2] = {t->gltexture->width, t->gltexture->height};
            h                      = diskcache::fnv(h, size, sizeof(size));
        }
    }
    return static_cast<unsigned>(h ^ (h >> 32));
}

// ---- Packing (on the pool) -----------------------------------------------------------------------------------------

// The distance in 16 bits, finer near: its logarithm over 1 to 65536 units.
[[nodiscard]] za::U16 packDistance(float d)
{
    return static_cast<za::U16>(za::log2(za::clamp(d, 1.f, 60000.f)) / 16.f * 65535.f + 0.5f);
}

// The half floats read back, as a file's bytes: planes (r, g, b as the root of the colour; the distance's two bytes),
// each texel less the one before it in its row, then zlib.
[[nodiscard]] za::Vector<char> packPicture(const za::U16* half)
{
    za::Vector<byte>    colour(65536, static_cast<byte>(0)); // by the half float
    za::Vector<za::U16> distance(65536, static_cast<za::U16>(0));
    for (unsigned i = 0; i < 0x7c00u; i++) // (finite, not negative)
    {
        const float v = glm::unpackHalf1x16(static_cast<za::U16>(i));
        colour[i]     = static_cast<byte>(za::sqrt(za::min(v, colourTop) / colourTop) * 255.f + 0.5f);
        distance[i]   = packDistance(v);
    }
    za::Vector<byte> raw(fileRaw, static_cast<byte>(0));
    byte* const      plane[5] =
        {raw.data(), raw.data() + texels, raw.data() + texels * 2, raw.data() + texels * 3, raw.data() + texels * 4};
    for (za::SizeT y = 0; y < static_cast<za::SizeT>(pictureSize); y++)
    {
        byte    last[3] = {0, 0, 0};
        za::U16 lastD   = 0;
        for (za::SizeT x = 0; x < static_cast<za::SizeT>(pictureSize); x++)
        {
            const za::SizeT i = y * pictureSize + x;
            for (int c = 0; c < 3; c++)
            {
                const byte v = colour[half[i * 4 + c]];
                plane[c][i]  = static_cast<byte>(v - last[c]);
                last[c]      = v;
            }
            const za::U16 d    = distance[half[i * 4 + 3]];
            const int     step = static_cast<short>(static_cast<za::U16>(d - lastD));
            const za::U16 coded = static_cast<za::U16>(step >= 0 ? step * 2 : -step * 2 - 1); // (small steps: high byte 0)
            plane[3][i] = static_cast<byte>(coded >> 8);
            plane[4][i] = static_cast<byte>(coded & 255);
            lastD       = d;
        }
    }
    za::SizeT        size   = 0;
    byte*            packed = Image_ZlibCompress(raw.data(), raw.size(), &size);
    za::Vector<char> out;
    if (packed)
    {
        out.resize(size);
        ZA_MEMCPY(out.data(), packed, size);
        VR_HeapFree(packed);
    }
    return out;
}

// A file's bytes back into RGBA16F; false: damaged.
[[nodiscard]] bool unpackPicture(const za::Vector<char>& packed, za::U16* half)
{
    za::Vector<byte> raw(fileRaw, static_cast<byte>(0));
    {
        const za::UniquePtr<tinfl_decompressor> r = za::makeUnique<tinfl_decompressor>();
        tinfl_init(r.get());
        size_t in = packed.size(), out = raw.size();
        if (tinfl_decompress(r.get(),
                             reinterpret_cast<const mz_uint8*>(packed.data()),
                             &in,
                             raw.data(),
                             raw.data(),
                             &out,
                             TINFL_FLAG_PARSE_ZLIB_HEADER | TINFL_FLAG_USING_NON_WRAPPING_OUTPUT_BUF) != TINFL_STATUS_DONE ||
            out != raw.size())
        {
            return false;
        }
    }
    za::U16             colour[256];
    za::Vector<za::U16> distance(65536, static_cast<za::U16>(0));
    for (int i = 0; i < 256; i++)
    {
        const float root = static_cast<float>(i) / 255.f;
        colour[i]        = glm::packHalf1x16(root * root * colourTop);
    }
    for (int i = 0; i < 65536; i++)
    {
        distance[i] = glm::packHalf1x16(za::exp2(static_cast<float>(i) / 65535.f * 16.f));
    }
    const byte* const plane[5] =
        {raw.data(), raw.data() + texels, raw.data() + texels * 2, raw.data() + texels * 3, raw.data() + texels * 4};
    for (za::SizeT y = 0; y < static_cast<za::SizeT>(pictureSize); y++)
    {
        byte    last[3] = {0, 0, 0};
        za::U16 lastD   = 0;
        for (za::SizeT x = 0; x < static_cast<za::SizeT>(pictureSize); x++)
        {
            const za::SizeT i = y * pictureSize + x;
            za::U16         texel[4];
            for (int c = 0; c < 3; c++)
            {
                last[c]  = static_cast<byte>(last[c] + plane[c][i]);
                texel[c] = colour[last[c]];
            }
            const int coded = plane[3][i] << 8 | plane[4][i];
            lastD           = static_cast<za::U16>(lastD + ((coded & 1) ? -((coded + 1) / 2) : coded / 2));
            texel[3]        = distance[lastD];
            ZA_MEMCPY(half + i * 4, texel, sizeof(texel));
        }
    }
    return true;
}

// ---- Taking --------------------------------------------------------------------------------------------------------

// The start point the player stands at, where he arrives from the hub (false: he came in elsewhere).
[[nodiscard]] bool arrivalSpot(const clientseat_t& net, Spot& out)
{
    const glm::vec3 player = geom::vec(net.entities[net.cstate.viewentity].origin);
    float           best   = arrivalReach;
    bool            found  = false;
    forEachMapEntity(net.cstate.worldmodel,
                     [&](const MapEntity& e)
    {
        const float away = glm::distance(e.origin, player);
        if (!ZA_STRCMP(e.classname, "info_player_start") && away < best)
        {
            best  = away;
            out   = Spot{e.origin, e.yaw};
            found = true;
        }
    });
    return found;
}

// In the preparation: every setting at its default (vr_prepare_pictures.cpp).
[[nodiscard]] bool preparing()
{
    return st.taking == Taking::Missing || st.taking == Taking::All;
}

// Whether the file of `place` is there and shows `look` (in the preparation: and it made it).
[[nodiscard]] bool isKept(const Place& place, unsigned look)
{
    unsigned a = 0, b = 0;
    return diskcache::peekAt(diskcache::folderOf(diskcache::Product::GatePictures, buildName().cStr()),
                             place.key,
                             pictureExt,
                             pictureMagic,
                             a,
                             b) &&
           a == look && (!preparing() || (b & preparedBit));
}

// Whether this frame, a map's first, is to be taken: a campaign's first map just begun, its picture not kept yet, or
// kept of another look.
[[nodiscard]] bool wantTake(const clientseat_t& net)
{
    if (st.taking == Taking::Held || VR_IsVrMap(net.cstate.mapname) || !svstatus::local().singlePlayer() ||
        net.cstatic.demoplayback || net.cstate.time > 4.0 || st.packing.valid() || st.packBuffer)
    {
        return false;
    }
    const int campaign = choiceHere(net.cstate.mapname);
    if (ZA_STRCMP(net.cstate.mapname, firstMap(campaign)) != 0 || !arrivalSpot(net, st.takeSpot))
    {
        return false;
    }
    st.takePlace = placeOf(campaign);
    st.takeLook  = lookHash(net.cstate.worldmodel);
    if (st.taking != Taking::All && isKept(st.takePlace, st.takeLook))
    {
        st.looked = Looked::Kept;
        Con_DPrintf("gate picture: %s is kept already\n", st.takePlace.name);
        return false;
    }
    return true;
}

// The five views (ahead, left, right, up, down) brought into `target`, its framebuffer bound.
void drawPicture(const gfx::RenderTarget& target, refdef_t& view, const glm::vec3& eye, float yaw)
{
    constexpr float turns[5][2] = {{0.f, 0.f}, {0.f, 90.f}, {0.f, -90.f}, {-90.f, 0.f}, {90.f, 0.f}}; // pitch, yaw
    vec3_t          front[3], ahead{0.f, yaw, 0.f};
    AngleVectors(ahead, front[0], front[1], front[2]);
    for (const auto& turn : turns)
    {
        const glm::vec3         angles{turn[0], yaw + turn[1], 0.f};
        const stereo::StillView still = stereo::renderStill(view, eye, angles);
        vec3_t                  a{angles.x, angles.y, angles.z}, axis[3];
        AngleVectors(a, axis[0], axis[1], axis[2]);
        GL_BindFramebufferFunc(GL_FRAMEBUFFER, target.fbo);
        glViewport(0, 0, pictureSize, pictureSize);
        GL_UseProgram(st.program);
        GL_SetState(GLS_BLEND_OPAQUE | GLS_NO_ZTEST | GLS_NO_ZWRITE | GLS_CULL_NONE | GLS_ATTRIBS(0));
        GL_BindNative(GL_TEXTURE0, GL_TEXTURE_2D, still.colour);
        GL_BindNative(GL_TEXTURE1, GL_TEXTURE_2D, still.depth);
        const float w[3] = {static_cast<float>(pictureSize), still.nearPlane, still.farPlane};
        for (int i = 0; i < 3; i++)
        {
            GL_Uniform4fFunc(i,
                             DotProduct(axis[i], front[0]),
                             DotProduct(axis[i], front[1]),
                             DotProduct(axis[i], front[2]),
                             w[i]);
        }
        glDrawArrays(GL_TRIANGLES, 0, 3);
    }
}

void takePicture(clientseat_t& net, refdef_t& view)
{
    QVR_GPU_PROFILE("gate picture");
    const double start = Sys_DoubleTime();
    precompilePrograms(); // (made at start-up already)
    if (st.failed)        // (looked(): not possible)
    {
        return;
    }
    const glm::vec3 spot  = st.takeSpot.origin;
    const glm::vec3 below = spot - glm::vec3{0.f, 0.f, 128.f};
    const float     fall  = worldtrace::line(spot, below);
    const float     floor = fall < 1.f ? spot.z - 128.f * fall : spot.z - 24.f;
    const glm::vec3 eye{spot.x, spot.y, floor + standingEye};
    const GLuint    bound = GL_BoundDrawFramebuffer();

    gfx::RenderTarget       target;
    gfx::RenderTargetFormat format;
    format.internalFormat = GL_RGBA16F;
    format.maxLevel0      = true;
    if (worldtrace::clientSolid(eye) || !target.ensure(pictureSize, pictureSize, format, "gate picture"))
    {
        target.destroy();
        GL_BindFramebufferFunc(GL_FRAMEBUFFER, bound);
        Con_DPrintf("gate picture: %s not taken\n", st.takePlace.name);
        st.looked = Looked::None;
        return;
    }
    // The frame's entities as they were before the hands and the body.
    za::Vector<entity_t*> drawn;
    drawn.resize(net.numvisedicts);
    ZA_MEMCPY(drawn.data(), net.visedicts, drawn.size() * sizeof(entity_t*));
    ZA_MEMCPY(net.visedicts, st.entities.data(), st.entities.size() * sizeof(entity_t*));
    net.numvisedicts = static_cast<int>(st.entities.size());

    // Nor the light of what he carries (the guns' screens, the wrist gadget's).
    za::Array<float, MAX_DLIGHTS> radii;
    for (int i = 0; i < MAX_DLIGHTS; i++)
    {
        radii[i] = net.dlights[i].radius;
        if (lighting::isRig(&net.dlights[i]))
        {
            net.dlights[i].radius = 0.f;
        }
    }

    stereo::beginStills(view, faceSize);
    drawPicture(target, view, eye, st.takeSpot.yaw);
    stereo::endStills(view);
    for (int i = 0; i < MAX_DLIGHTS; i++)
    {
        net.dlights[i].radius = radii[i];
    }

    ZA_MEMCPY(net.visedicts, drawn.data(), drawn.size() * sizeof(entity_t*));
    net.numvisedicts = static_cast<int>(drawn.size());

    st.packBuffer = GL_CreateBuffer(GL_PIXEL_PACK_BUFFER, GL_STREAM_READ, "gate picture read", rawBytes, nullptr);
    GL_BindFramebufferFunc(GL_FRAMEBUFFER, target.fbo);
    glPixelStorei(GL_PACK_ALIGNMENT, 1);
    glReadPixels(0, 0, pictureSize, pictureSize, GL_RGBA, GL_HALF_FLOAT, nullptr);
    GL_BindBuffer(GL_PIXEL_PACK_BUFFER, 0);
    st.packFence = GL_FenceSyncFunc(GL_SYNC_GPU_COMMANDS_COMPLETE, 0);
    GL_BindFramebufferFunc(GL_FRAMEBUFFER, bound);
    target.destroy(); // (freed once the GPU is done with it)
    st.packPlace = st.takePlace;
    st.packLook  = st.takeLook;
    st.takenAt   = Sys_DoubleTime();
    st.takeMs    = static_cast<float>((st.takenAt - start) * 1000.0);
    Con_DPrintf("gate picture: %s taken from (%.0f %.0f %.0f) yaw %.0f at %.4f, %.1f ms\n",
                st.packPlace.name,
                eye.x,
                eye.y,
                eye.z,
                st.takeSpot.yaw,
                net.cstate.time,
                st.takeMs);
}

// The picture read back: once the GPU is done, packed and written on the pool.
void pollPacking()
{
    if (st.packFence)
    {
        const GLenum done = GL_ClientWaitSyncFunc(st.packFence, 0, 0);
        if (done == GL_TIMEOUT_EXPIRED)
        {
            return;
        }
        GL_DeleteSyncFunc(st.packFence);
        st.packFence = nullptr;
        GL_BindBuffer(GL_PIXEL_PACK_BUFFER, st.packBuffer);
        const auto* half = static_cast<const za::U16*>(
            GL_MapBufferRangeFunc(GL_PIXEL_PACK_BUFFER, 0, static_cast<GLsizeiptr>(rawBytes), GL_MAP_READ_BIT));
        GL_BindBuffer(GL_PIXEL_PACK_BUFFER, 0);
        if (half)
        {
            st.packing = jobs::async(
                [half, key = st.packPlace.key, look = st.packLook, build = buildName(), prepared = preparing()]
            {
                const za::Vector<char> file = packPicture(half);
                if (!file.empty())
                {
                    // (the one before gone first: looked() waits for this one)
                    diskcache::forget(diskcache::Product::GatePictures, build.cStr(), key, pictureExt);
                    diskcache::write(diskcache::Product::GatePictures,
                                     build.cStr(),
                                     key,
                                     pictureExt,
                                     pictureMagic,
                                     look,
                                     static_cast<unsigned>(pictureSize) | (prepared ? preparedBit : 0u),
                                     file.data(),
                                     file.size());
                }
                return static_cast<int>(file.size());
            });
            return;
        }
    }
    else if (!st.packing.valid() || !st.packing.ready())
    {
        return;
    }
    const int bytes = st.packing.valid() ? st.packing.get() : 0;
    if (bytes <= 0)
    {
        st.looked = Looked::None;
    }
    GL_BindBuffer(GL_PIXEL_PACK_BUFFER, st.packBuffer);
    if (bytes > 0)
    {
        GL_UnmapBufferFunc(GL_PIXEL_PACK_BUFFER);
    }
    GL_BindBuffer(GL_PIXEL_PACK_BUFFER, 0);
    GL_DeleteBuffer(st.packBuffer);
    st.packBuffer = 0;
    Con_DPrintf("gate picture: %s packed, %.1f MB, %.0f ms after it was taken\n",
                st.packPlace.name,
                bytes / 1048576.0,
                (Sys_DoubleTime() - st.takenAt) * 1000.0);
}

// ---- The hub's gate ------------------------------------------------------------------------------------------------

[[nodiscard]] Gate findGate(const qmodel_t* world)
{
    Gate gate;
    // The trigger to the campaign's first map, then the teleport faces in it.
    glm::vec3 lo{0.f}, hi{0.f};
    bool      trigger = false;
    forEachMapEntity(world,
                     [&](const MapEntity& e)
    {
        if (!trigger && !ZA_STRCMP(e.classname, "trigger_changelevel") && !ZA_STRCMP(e.map, "start") && e.submodel > 0)
        {
            if (const qmodel_t* m = Mod_ForName(va("*%d", e.submodel), false))
            {
                lo      = geom::vec(m->mins);
                hi      = geom::vec(m->maxs);
                trigger = true;
            }
        }
    });
    if (!trigger)
    {
        return gate;
    }
    forEachMapEntity(world,
                     [&](const MapEntity& e)
    {
        const qmodel_t* m = !gate.found && e.submodel > 0 && !ZA_STRCMP(e.classname, "func_illusionary")
                                ? Mod_ForName(va("*%d", e.submodel), false)
                                : nullptr;
        if (!m)
        {
            return;
        }
        glm::vec3 mins{1e9f}, maxs{-1e9f};
        for (int i = 0; i < m->nummodelsurfaces; i++)
        {
            const msurface_t& s = m->surfaces[m->firstmodelsurface + i];
            const texture_t*  t = s.texinfo ? m->textures[s.texinfo->texnum] : nullptr;
            if (t && t->type == TEXTYPE_TELE)
            {
                mins = glm::min(mins, geom::vec(s.mins));
                maxs = glm::max(maxs, geom::vec(s.maxs));
            }
        }
        const glm::vec3 mid = (mins + maxs) * 0.5f;
        if (mins.x <= maxs.x && glm::all(glm::greaterThan(mid, lo)) && glm::all(glm::lessThan(mid, hi)))
        {
            gate.found = true;
            gate.mins  = mins;
            gate.maxs  = maxs;
            gate.eye   = glm::vec3{mid.x, mid.y, mins.z + standingEye};
        }
    });
    return gate;
}

// The campaign the gate leads to now (the lecterns' choice: VR_CanChangeCampaignMap), -1: one that can't be played.
[[nodiscard]] int chosenCampaign()
{
    const int chosen = static_cast<int>(vr_activestartpaknameidx.value);
    return choiceOffered(chosen) ? chosen : -1;
}

void dropTexture()
{
    if (st.texture)
    {
        GL_DeleteNativeTexture(st.texture);
        st.texture = 0;
    }
    st.shown = Shown::None;
}

void makeTexture()
{
    int levels = 1;
    while (pictureSize >> levels)
    {
        levels++;
    }
    st.texture = gfx::textureName();
    GL_BindNative(GL_TEXTURE0, GL_TEXTURE_2D, st.texture);
    gfx::labelLater(GL_TEXTURE, st.texture, "gate picture");
    GL_TexStorage2DFunc(GL_TEXTURE_2D, levels, GL_RGBA16F, pictureSize, pictureSize);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
}

// The file of st.wanted read and unpacked on the pool into st.pixels. (Into memory of our own, not a mapped buffer of
// the GL's: making and mapping one waits for all the driver has queued, 9-10 ms in the hub.)
void startLoading()
{
    st.loadingPlace = st.wanted;
    st.shown        = Shown::Loading;
    st.rowsSent     = 0;
    st.loading      = jobs::async([pixels = &st.pixels,
                                   key    = st.wanted.key,
                                   folder = diskcache::folderOf(diskcache::Product::GatePictures, buildName().cStr())]
    {
        unsigned         look = 0, size = 0;
        za::Vector<char> file;
        if (!diskcache::readAt(folder, key, pictureExt, pictureMagic, look, size, file) ||
            (size & ~preparedBit) != static_cast<unsigned>(pictureSize))
        {
            return false;
        }
        pixels->resize(texels * 4);
        return unpackPicture(file, pixels->data());
    });
}

// The picture read: its rows sent to the texture a few a frame through the frame's own buffer, then its mipmaps.
void pollLoading()
{
    if (st.loading.valid())
    {
        if (!st.loading.ready())
        {
            return;
        }
        if (!st.loading.get())
        {
            st.pixels = {}; // (the file is damaged: looked for again)
            if (st.shown == Shown::Loading)
            {
                st.shown = Shown::None;
            }
            return;
        }
    }
    if (st.pixels.empty())
    {
        return;
    }
    if (st.shown != Shown::Loading || !(st.loadingPlace == st.wanted))
    {
        st.pixels = {};
        st.shown  = Shown::None; // (another is wanted now: looked for)
        return;
    }
    if (!st.texture)
    {
        makeTexture();
    }
    GLuint          buffer  = 0;
    GLbyte*         offset  = nullptr;
    const int       rows    = za::min(rowsAFrame, pictureSize - st.rowsSent);
    const za::SizeT rowSize = static_cast<za::SizeT>(pictureSize) * 4;
    GL_Upload(GL_PIXEL_UNPACK_BUFFER,
              st.pixels.data() + static_cast<za::SizeT>(st.rowsSent) * rowSize,
              static_cast<za::SizeT>(rows) * rowSize * sizeof(za::U16),
              &buffer,
              &offset);
    GL_BindBuffer(GL_PIXEL_UNPACK_BUFFER, buffer);
    GL_BindNative(GL_TEXTURE0, GL_TEXTURE_2D, st.texture);
    glTexSubImage2D(GL_TEXTURE_2D, 0, 0, st.rowsSent, pictureSize, rows, GL_RGBA, GL_HALF_FLOAT, offset);
    GL_BindBuffer(GL_PIXEL_UNPACK_BUFFER, 0);
    st.rowsSent += rows;
    if (st.rowsSent == pictureSize)
    {
        GL_GenerateMipmapFunc(GL_TEXTURE_2D);
        st.pixels  = {};
        st.shown   = Shown::Ready;
        st.readyAt = realtime;
        Con_DPrintf("gate picture: %s shown\n", st.wanted.name);
    }
}

void hubFrame(const client_state_t& client)
{
    if (worldGeneration() != st.hubGeneration)
    {
        st.hubGeneration = worldGeneration();
        dropTexture();
        st.gate   = VR_IsVrMap(client.mapname) && svstatus::local().active ? findGate(client.worldmodel) : Gate{};
        st.choice = -2;
        st.wanted = Place{};
    }
    if (!possible()) // (the gate alone: its edge glows)
    {
        return;
    }
    if (st.gate.found)
    {
        const int choice = chosenCampaign();
        if (choice != st.choice)
        {
            st.choice   = choice;
            st.wanted   = choice >= 0 ? placeOf(choice) : Place{};
            st.nextLook = 0.0;
            st.shown    = Shown::None;
        }
        // (looked for now and then: one just taken may still be on its way to the disk)
        if (st.shown == Shown::None && st.wanted.campaign >= 0 && !st.loading.valid() && st.pixels.empty() &&
            realtime >= st.nextLook)
        {
            const bool first = st.nextLook == 0.0;
            st.nextLook      = realtime + 1.0;
            if (diskcache::has(diskcache::Product::GatePictures, buildName().cStr(), st.wanted.key, pictureExt))
            {
                startLoading();
            }
            else if (first)
            {
                Con_DPrintf("gate picture: none of %s yet\n", st.wanted.name);
            }
        }
    }
    pollLoading();
}

[[nodiscard]] const char* shownText()
{
    return st.shown == Shown::Ready ? "ready" : st.shown == Shown::Loading ? "loading" : "none";
}

// vr_gate_picture [take | on | off]
void command_f()
{
    const char* arg = Cmd_Argc() > 1 ? Cmd_Argv(1) : "";
    if (!ZA_STRCMP(arg, "take"))
    {
        st.forceTake = true;
        return;
    }
    if (!ZA_STRCMP(arg, "on") || !ZA_STRCMP(arg, "off"))
    {
        st.hidden = !ZA_STRCMP(arg, "off");
        return;
    }
    Con_Printf("gate picture: gate %s, wanted %s, shown %s%s\n",
               st.gate.found ? va("at %.0f %.0f %.0f", st.gate.eye.x, st.gate.eye.y, st.gate.eye.z) : "none",
               st.wanted.campaign >= 0 ? st.wanted.name : "nothing",
               shownText(),
               st.hidden ? " (off)" : "");
    if (st.takenAt > 0.0)
    {
        Con_Printf("gate picture: last taken %s, %.1f ms of the frame%s\n",
                   st.packPlace.name,
                   st.takeMs,
                   st.packBuffer ? ", being packed" : "");
    }
}

} // namespace

void init()
{
    Cmd_AddCommand("vr_gate_picture", command_f);
}

bool possible()
{
    return !VR_GLESCompat() && !VR_Android() && gl_clipcontrol_able && !st.failed;
}

void setTaking(Taking taking)
{
    st.taking = taking;
}

int choiceCampaign(int choice)
{
    return choice == VR_HUB_ARENA ? 0 : choice;
}

bool choiceOffered(int choice)
{
    const int campaign = choiceCampaign(choice);
    return campaign >= 0 && campaign < VR_CampaignCount() && VR_CampaignInstalled(campaign);
}

int choiceAfter(int choice)
{
    if (choice == VR_HUB_ARENA)
    {
        return -1;
    }
    for (int c = choice + 1; c < VR_CampaignCount(); c++)
    {
        if (choiceOffered(c))
        {
            return c;
        }
    }
    return choiceOffered(VR_HUB_ARENA) ? static_cast<int>(VR_HUB_ARENA) : -1;
}

int choiceNamed(const char* name)
{
    return !q_strcasecmp(name, "arena") ? static_cast<int>(VR_HUB_ARENA) : VR_CampaignIndexOf(name);
}

const char* choiceName(int choice)
{
    return choice == VR_HUB_ARENA ? "arena" : VR_CampaignFolder(choice);
}

const char* choiceTitle(int choice)
{
    return choice == VR_HUB_ARENA ? "Arena Mode" : VR_CampaignTitle(choice);
}

// The map a hub's choice begins in (Arena Mode: the arena, in Quake's campaign).
const char* firstMap(int choice)
{
    return choice == VR_HUB_ARENA ? "vrarena" : VR_CampaignStartMap(choice);
}

void refresh(int campaign)
{
    if (st.gate.found && st.wanted.campaign == campaign)
    {
        st.wanted   = placeOf(campaign);
        st.nextLook = 0.0;
        st.shown    = Shown::None; // (one on its way from the disk: let go when it comes, then read again)
    }
}

bool gatePlace(glm::vec3& eye, glm::vec3& ahead)
{
    const glm::vec3 size = st.gate.maxs - st.gate.mins;
    eye                  = st.gate.eye;
    ahead                = size.x < size.y ? glm::vec3{1.f, 0.f, 0.f} : glm::vec3{0.f, 1.f, 0.f};
    return possible() && st.gate.found && st.hubGeneration == worldGeneration();
}

unsigned carry()
{
    const GLuint texture = st.shown == Shown::Ready && !st.hidden ? st.texture : 0;
    if (texture)
    {
        st.texture = 0;
        st.shown   = Shown::None;
    }
    return texture;
}

bool arrivalYaw(const clientseat_t& net, float& yaw)
{
    Spot spot;
    if (!arrivalSpot(net, spot))
    {
        return false;
    }
    yaw = spot.yaw;
    return true;
}

Looked looked()
{
    if (!possible())
    {
        return Looked::None;
    }
    if (worldGeneration() != st.takeGeneration)
    {
        return Looked::Pending;
    }
    // (packed: then the disk cache's own job writes it)
    if (st.looked == Looked::Pending && !st.take && !st.packBuffer && isKept(st.packPlace, st.packLook))
    {
        st.looked = Looked::Made;
    }
    return st.looked;
}

void precompilePrograms()
{
    if (!st.program && possible())
    {
        st.program = gfx::glProgram(gfx::fullscreenTriangleVs, gatherFs, "vr gate picture");
        st.failed  = !st.program;
        gfx::ownDeferred(st.program, &st.failed);
    }
}

void beforeViews(const clientseat_t& net)
{
    const bool inMap = net.cstatic.state == ca_connected && net.cstatic.signon == SIGNONS && net.cstate.worldmodel &&
                       possible();
    if (!inMap || (worldGeneration() == st.takeGeneration && !st.forceTake))
    {
        return;
    }
    const bool forced = st.forceTake && !st.packBuffer && arrivalSpot(net, st.takeSpot);
    if (forced)
    {
        st.takePlace = placeOf(choiceHere(net.cstate.mapname));
        st.takeLook  = lookHash(net.cstate.worldmodel);
    }
    st.looked         = Looked::None; // (wantTake: Kept)
    st.take           = forced || (worldGeneration() != st.takeGeneration && wantTake(net));
    st.forceTake      = false;
    st.takeGeneration = worldGeneration();
    if (st.take)
    {
        st.looked = Looked::Pending;
        if (preparing())
        {
            ao::finish(); // (a first load's models too with their shading, as at every later one)
        }
        st.entities.resize(net.numvisedicts);
        ZA_MEMCPY(st.entities.data(), net.visedicts, st.entities.size() * sizeof(entity_t*));
    }
}

void afterViews(clientseat_t& net, refdef_t& view)
{
    if (net.cstatic.state != ca_connected || net.cstatic.signon != SIGNONS || !net.cstate.worldmodel)
    {
        return;
    }
    if (st.take)
    {
        st.take = false;
        takePicture(net, view);
        st.entities = {};
    }
    if (st.packBuffer)
    {
        pollPacking();
    }
    hubFrame(net.cstate);
}

void frameData(float picture[4][4])
{
    const bool show = st.shown == Shown::Ready && !st.hidden && !stereo::isStill();
    for (int i = 0; i < 3; i++)
    {
        picture[0][i] = st.gate.eye[i];
        picture[1][i] = st.gate.mins[i];
        picture[2][i] = st.gate.maxs[i];
        picture[3][i] = portalViolet[i];
    }
    picture[0][3] = show ? static_cast<float>(za::clamp((realtime - st.readyAt) / fadeSeconds, 0.0, 1.0)) : 0.f;
    picture[1][3] = picture[2][3] = 0.f;
    picture[3][3] = st.gate.found && st.hubGeneration == worldGeneration() ? gatetransition::archGlow() : 0.f;
}

} // namespace qvr::gatepicture

// R_DrawBrushModels_Water: the hub gate's picture for its teleport faces (unit 18, GatePictureTex; 0: none).
extern "C" unsigned VR_GatePictureTexture(void)
{
    return qvr::gatepicture::st.shown == qvr::gatepicture::Shown::Ready && !qvr::gatepicture::st.hidden
               ? qvr::gatepicture::st.texture
               : 0u;
}

extern "C" void VR_GatePictureBefore(void)
{
    qvr::gatepicture::beforeViews(*cl_seat);
}

extern "C" void VR_GatePictureAfter(void)
{
    qvr::gatepicture::afterViews(*cl_seat, r_refdef);
}
