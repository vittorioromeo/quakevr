// The dynamic lights in the lightmap (vr_gl_world_dlmap; C5b, QUEST_OPTIMISATIONS.md 6zm): Quake's own way, for the ES
// profile (the Quest). Once a frame the texels of the world's surfaces (and the unturned brush entities') a dynamic
// light reaches get the light summed on the CPU, as GLQuake's R_AddDynamicLights did, and those blocks are uploaded
// into a texture laid out as the lightmap (C5g: its own, DlightTex; not the lightmap, whose light the shader curves:
// vr_light_contrast, the fill light, vr_light_cap); the next frame makes dark again where no light is any more. The
// world is then drawn with its form without the lights' loop (glprogs.world_unlit, VR_WorldUnlit), which adds that
// texture's light where the loop adds its own (dynamic_light: as bright, the same cap): the per-pixel loop that cost
// the Quest's fights most of their world pass (6z, 6zl) is gone, at the lightmap's 16-unit grid (the old look).
// The models, particles and everything else still take the lights per pixel (they read the lights' buffer).
// The falloffs are the shaders' (vr_dlight_falloff: DarkPlaces' or Quake's, vr_dlight_angle, a spot's cone), computed
// at each texel's place on the surface.

#include "vr_dlightmap.hpp"

#include "cvars/vr_cvars_misc_d.hpp"
#include "cvars/vr_cvars_misc_g.hpp"
#include "sys.h"
#include "common.h"
#include "cmd.h"
#include "console.h"
#include "render.h"
#include "client.h"
#include "gl_model.h"
#include "gl_texmgr.h"
#include "glquake.h"
#include "host.h"
#include "vr_engine_render.hpp"
#include "vr_jobs.hpp"
#include "vr_profile.h"
#include "vr_mem.hpp"
#include "vr_seat.hpp"
#include "vr_testkit.hpp"
#include "q_gltypes.h"
#include "vr_api_render.h"
#include "vr_api_fs.h"

#include "Zancle/Algorithm/Find.hpp"
#include "Zancle/Algorithm/Sort.hpp"
#include "Zancle/Base/Memcmp.hpp"
#include "Zancle/Base/Memcpy.hpp"
#include "Zancle/Base/Memset.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/Floor.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sqrt.hpp"

#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/mat3x3.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/matrix.hpp>


extern "C"
{
    extern unsigned* lightmap_data;   // r_brush.c: the map's lightmap texels (what lightmap_texture was made from)
    extern int       lightmap_width;  // r_brush.c
    extern int       lightmap_height; // r_brush.c
}

namespace qvr::dlightmap
{
namespace
{

// One light as the texels take it (in the model's space: the world's, or a brush entity's).
struct Light
{
    glm::vec3 pos{0.f};
    float     radius = 0.f;
    glm::vec3 color{0.f};
    float     minlight = 0.f; // Quake's minlight; DarkPlaces': the share the faces turned away still get
    glm::vec4 spot{0.f};      // as gpulight_t's (zero: a point light)
};

// A block of texels written this frame or before (its place in the lightmap), to put back when no light is there.
struct Block
{
    int surf = 0; // in cl.worldmodel->surfaces
    int x = 0, y = 0, w = 0, h = 0;
};

// What the lightmap holds now beyond the map's own texels (the main thread; forgotten at a map change: its blocks are
// the old map's, and the new lightmap is made clean).
struct Written
{
    za::Vector<Block> blocks;    // the blocks with light added, as uploaded
    za::Vector<int>   surfStamp; // per surface: the frame it was last lit (index: the surface's)
    // C5c: the texture's texels as the frame leaves them (the map's own and the light added),
    // the frame's writes gathered here and sent in one upload per band of bandRows rows, not one per surface: a tiler's
    // driver copies or waits for a texture a frame in flight still reads at every upload.
    za::Vector<unsigned> atlas;
    // questdefaults: what the last build was made from (its lights, the unturned brush entities it lit, the settings):
    // a frame with the same is not built again, the texture already holds its light.
    za::Vector<Light> builtLights;
    za::Vector<float> builtInputs;
    // The doors and lifts a light reaches: those the frame's first view draws (the first `ownBrushes`), then those only
    // a later view of the last frame drew (`laterBrushes`: the other eye sees past the first one's edge). A door new to
    // a later view is lit from the next frame on.
    za::Vector<const entity_t*> brushes;
    za::Vector<const entity_t*> laterBrushes;
    za::SizeT                   ownBrushes = 0;
    auto                        members()
    {
        return mem::list(blocks, surfStamp, atlas, builtLights, builtInputs, brushes, laterBrushes, ownBrushes);
    }
};
mem::Cache<Written> written{"dlightmap blocks", mem::MapChange};

// quest90: a surface to light: its pairs [first, last), its block in the lightmap and where its texels start in the
// scratch's sums and texels; then what came of it.
struct Work
{
    int  surf  = 0;
    int  first = 0, last = 0;
    int  x = 0, y = 0, w = 0, h = 0;
    int  texels  = 0;
    int  kept    = 0;     // the pairs whose light reaches it (vr_gl_world_dlmap_reach)
    bool checked = false; // summed although none does (... 2)
    bool any     = false; // it takes light: its texels are written
};

// A frame's work (contents meaningless from one frame to the next).
struct FrameScratch
{
    za::Vector<Work>       works;  // the surfaces to light (lightPairs)
    za::Vector<Light>      lights; // the frame's lights, in the world's space
    za::Vector<Light>      local;  // ... in a brush entity's
    za::Vector<glm::ivec2> pairs;  // (surface, light) to light
    za::Vector<Block>      keep;   // the blocks still lit
    za::Vector<glm::vec3>  sums;   // a surface's added light, texel by texel
    za::Vector<unsigned>   texels; // a block to upload
    za::Vector<glm::ivec2> reach;  // a surface's pairs whose light reaches its texels' box (vr_gl_world_dlmap_reach)
    za::Vector<Block>      dirty;  // the blocks written into the atlas this frame (uploadMerged; surf unused)
    za::Vector<unsigned>   packed; // a rectangle of the atlas packed tight for its upload (sendAtlasRect)
    za::Vector<float>      inputs; // the frame's other inputs (questdefaults: Written::builtInputs to compare with)
    za::Vector<Block>      rects;  // uploadMerged's rectangles, joined further (dlcoalesce; surf unused)
    auto                   members()
    {
        return mem::list(works, lights, local, pairs, keep, sums, texels, reach, dirty, packed, inputs, rects);
    }
};
mem::Scratch<FrameScratch> dlightmapScratch{"dlightmap"};

// questdefaults: Written::builtLights/builtInputs are what the texture holds now (false: build whatever the inputs);
// the frames since vr_gl_world_dlmap_info last printed them, built and reused, and the builds' CPU time.
bool   builtValid = false; // seat-shared: the renderer's lightmap state (one texture for every view)
double builtStep  = -1.0;  // seat-shared: ... the vr_gl_world_dlmap_rate step of the last build
struct ReuseStats
{
    long long built = 0, reused = 0,
              held  = 0; // (reused: the same inputs; held: changed, within vr_gl_world_dlmap_rate's step)
    double    sumMs = 0.0, maxMs = 0.0;
    long long whyFirst = 0, whyLights = 0, whyInputs = 0; // the builds': nothing to compare with, the lights, the rest
    int       lastChangedLight = -1;                      // the last build for its lights: the first that changed
    // vr_gl_world_dlmap_views: the frame's later views (the other eye, a portal's) looked through, and the doors and
    // lifts a light reaches that one of them draws without the texture holding their light
    bool      checkViews = false;
    long long laterViews = 0, unlitBrushes = 0;
    double    laterMs = 0.0; // (noteLaterView's time)
};
ReuseStats reuseStats;          // seat-shared: the renderer's stats
int        builtFrame  = -1;    // host_framecount of the last build
bool       frameActive = false; // this frame's lights are in the lightmap (the views draw the world without the loop)
int        frameStamp  = 0;     // counts the builds (surfStamp's values)
const gltexture_t* madeFor = nullptr; // the lightmap texture the blocks were written into
double             lastMs  = 0.0;     // the last build's CPU time (vr_gl_world_dlmap_info)
// vr_gl_world_dlmap_reach's counts since the map began (vr_gl_world_dlmap_info): (surface, light) pairs, those kept
struct ReachStats
{
    long long pairs = 0, kept = 0;
    long long checked = 0, differed = 0; // 2: surfaces it would skip, and those of them that took light
};
ReachStats reachStats; // seat-shared: the renderer's lit-world cache's stats


// Not in splitscreen: each seat has its own lights (cl_dlights), and one texture holds one seat's; the lights' loop then.
[[nodiscard]] bool wanted()
{
    return seat::inPlay() <= 1 && worldWanted() && glprogs.world_unlit[0][0] && cl.worldmodel && cl.worldmodel->nodes &&
           lightmap_texture && lightmap_data && !r_fullbright_cheatsafe;
}

// The batched uploads' bands: each band's dirty rectangle this frame (x1 <= x0: clean).
constexpr int bandRows = 16;
constexpr int maxBands = 256; // 4096 rows
struct Band
{
    int x0 = 0, y0 = 0, x1 = 0, y1 = 0;
};
Band bands[maxBands];
bool batching = false; // a build's uploads gathered into Written::atlas (from beginUploads until they are sent: endUploads)
bool atlasValid  = false; // Written::atlas mirrors the texture (false after an unbatched frame or a new map)
bool merging     = false; // seat-shared: this frame's batched uploads sent as merged blocks (uploadMerged), not bands
int  uploadsLast = 0;     // the last frame's glTexSubImage2D calls (vr_gl_world_dlmap_info)
int  uploadedTexels = 0;  // ... and their texels
int  writtenTexels  = 0;  // seat-shared: the renderer's stats; ... of which written this frame (the blocks lit and put
                          // back; the rest the bands' rectangles round them)
int unchangedTexels = 0;  // seat-shared: the renderer's stats; ... of which the texture held already (not sent)
bool atlasFresh = false; // seat-shared: the atlas made anew this frame (beginUploads): its blocks sent whatever they hold

// dlightprof: the uploads' CPU time (the driver's, inside glTexSubImage2D), the last frame's and over the frames since
// vr_gl_world_dlmap_info last printed them (a window: run it once to start one, again to read it).
struct UploadTimes
{
    double    lastMs = 0.0; // the last frame's
    double    sumMs = 0.0, maxMs = 0.0;
    long long frames = 0, calls = 0, texels = 0;
    double    lastFlushMs = 0.0, flushSumMs = 0.0; // dlcoalesce: uploadMerged whole (joining, packing and the calls)
};
UploadTimes uploadTimes; // seat-shared: the renderer's stats

// C5g: the light texture (dlTexture, as big as the lightmap, laid out as it): RGB10_A2, the light over lightScale in
// each 10-bit channel (a step of 1/256 of Quake's full light: finer than the lightmap's own; up to twice its brightest).
constexpr float lightScale = 4.f;
GLuint          dlTexture  = 0;
int             dlWidth = 0, dlHeight = 0;

[[nodiscard]] unsigned packLight(const glm::vec3& v)
{
    const auto ch = [](float c)
    { return static_cast<unsigned>(za::clamp(c * (1023.f / lightScale) + 0.5f, 0.f, 1023.f)); };
    return ch(v.r) | (ch(v.g) << 10) | (ch(v.b) << 20) | (3u << 30);
}

void bindLightmap()
{
    // (GL_BindNative skips a texture already bound there, unit and all: the null texture first makes it select unit 0)
    GL_BindNative(GL_TEXTURE0, GL_TEXTURE_2D, 0);
    GL_BindNative(GL_TEXTURE0, GL_TEXTURE_2D, dlTexture);
}

// The light texture for this lightmap: made dark (a new map's, or a new size).
void makeTexture()
{
    if (dlTexture)
    {
        GL_DeleteNativeTexture(dlTexture);
        dlTexture = 0;
    }
    dlWidth  = lightmap_width;
    dlHeight = lightmap_height;
    // (its own, freed after the upload: as big as the lightmap, 45 MB in ad_tears, for this one call a map)
    za::Vector<unsigned> dark;
    dark.assign(static_cast<za::SizeT>(dlWidth) * static_cast<za::SizeT>(dlHeight), 0u);
    glGenTextures(1, &dlTexture);
    bindLightmap();
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB10_A2, dlWidth, dlHeight, 0, GL_RGBA, GL_UNSIGNED_INT_2_10_10_10_REV, dark.data());
    GL_ObjectLabelFunc(GL_TEXTURE, dlTexture, -1, "dynamic lightmap"); // (vr_vram_report)
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
}

// One glTexSubImage2D of w x h texels, the light texture bound; timed (vr_gl_world_dlmap_info).
void sendRect(int x, int y, int w, int h, const unsigned* texels)
{
    const double t0 = Sys_DoubleTime();
    glTexSubImage2D(GL_TEXTURE_2D, 0, x, y, w, h, GL_RGBA, GL_UNSIGNED_INT_2_10_10_10_REV, texels);
    uploadTimes.lastMs += (Sys_DoubleTime() - t0) * 1000.0;
    uploadsLast++;
    uploadedTexels += w * h;
}

// A rectangle of the atlas sent, packed tight first (dlightprof 2026-12-05; as the grass bend map's, flatprof): sent
// straight from the atlas's rows with GL_UNPACK_ROW_LENGTH the NVIDIA driver took far longer a call for this packed
// format (ROUND26 "dlightprof" has the numbers). A rectangle as wide as the atlas is tight already. No ROW_LENGTH also
// keeps it to what GLES 2 has.
void sendAtlasRect(int x, int y, int w, int h)
{
    const unsigned* from = written.atlas.data() + static_cast<za::SizeT>(y) * lightmap_width + x;
    if (w == lightmap_width)
    {
        sendRect(x, y, w, h, from);
        return;
    }
    za::Vector<unsigned>& packed = dlightmapScratch.packed;
    const za::SizeT       rowLen = static_cast<za::SizeT>(w);
    packed.resize(rowLen * static_cast<za::SizeT>(h));
    for (int r = 0; r < h; r++)
    {
        ZA_MEMCPY(packed.data() + static_cast<za::SizeT>(r) * rowLen,
                  from + static_cast<za::SizeT>(r) * lightmap_width,
                  rowLen * sizeof(unsigned));
    }
    sendRect(x, y, w, h, packed.data());
}

void upload(int x, int y, int w, int h, const unsigned* texels)
{
    if (batching)
    {
        writtenTexels += w * h;
        unsigned* atlas   = written.atlas.data();
        bool      changed = atlasFresh;
        for (int r = 0; r < h; r++)
        {
            unsigned*       row   = atlas + static_cast<za::SizeT>(y + r) * lightmap_width + x;
            const unsigned* from  = texels + static_cast<za::SizeT>(r) * w;
            const za::SizeT bytes = static_cast<za::SizeT>(w) * sizeof(unsigned);
            if (changed || ZA_MEMCMP(row, from, bytes) != 0)
            {
                ZA_MEMCPY(row, from, bytes);
                changed = true;
            }
        }
        if (merging)
        {
            // (a block the texture holds as it is already, a surface lit the same as last frame: not sent again)
            if (changed || (static_cast<int>(r_perf_off.value) & 8))
            {
                dlightmapScratch.dirty.pushBack({0, x, y, w, h});
            }
            else
            {
                unchangedTexels += w * h;
            }
            return;
        }
        for (int b = y / bandRows; b <= (y + h - 1) / bandRows && b < maxBands; b++)
        {
            Band&     d   = bands[b];
            const int top = za::max(y, b * bandRows), bottom = za::min(y + h, (b + 1) * bandRows);
            if (d.x1 <= d.x0)
            {
                d = {x, top, x + w, bottom};
            }
            else
            {
                d = {za::min(d.x0, x), za::min(d.y0, top), za::max(d.x1, x + w), za::max(d.y1, bottom)};
            }
        }
        return;
    }
    bindLightmap();
    sendRect(x, y, w, h, texels);
}

// A frame's uploads begin: batched (the atlas fits the bands) into the atlas, its copy of the
// texture's texels made when it is not the texture's (a new map, or after unbatched frames).
void beginUploads()
{
    uploadsLast = uploadedTexels = writtenTexels = unchangedTexels = 0;
    atlasFresh                                                     = false;
    uploadTimes.lastMs                                             = 0.0;
    uploadTimes.lastFlushMs                                        = 0.0;
    const za::SizeT size = static_cast<za::SizeT>(lightmap_width) * static_cast<za::SizeT>(lightmap_height);
    batching             = lightmap_height <= bandRows * maxBands;
    if (!batching)
    {
        atlasValid = false;
        return;
    }
    if (!atlasValid || written.atlas.size() != size)
    {
        // (the texture is dark but for last frame's blocks; those are made dark or written again this frame)
        written.atlas.assign(size, 0u);
        atlasFresh = true; // (its zeros not the texture's: every block this frame sent)
        atlasValid = true;
    }
    merging = !(static_cast<int>(r_perf_off.value) & 2);
    dlightmapScratch.dirty.clear();
    for (Band& b : bands)
    {
        b = Band{};
    }
}

// questopt5-7: the frame's written blocks (scratch.dirty) uploaded from the atlas as rectangles round neighbours:
// sorted by band, then across; the next block joins the rectangle while that adds at most mergeTexels texels it did not
// write (a call's cost, about), else the rectangle is sent. ad_sepulcher: the bands' 58 calls sent 217,410 texels for
// the 3,117 written (a lit surface's block is a few texels; a band's rectangle spanned its blocks, 16 rows high).
constexpr int mergeTexels     = 1024;
constexpr int mergeTexelsWide = 4096; // questopt5-9: r_perf_off 2048 (the A/B)

// dlcoalesce (2026-12-08): the sorted merge above joins a block only to the rectangle just before it in band order, so
// rectangles in neighbouring bands, or far apart in one band, stay separate calls (AD: 55-64 a frame). Here (off by
// default: on the Quest the time grows with the texels as much as with the calls, ROUND26 "dlcoalesce") any two
// rectangles join while the joined one sends at most
// maxExtra texels more than the two did (overlaps count once: a joined pair of overlapping rectangles sends fewer);
// repeated until no pair joins. The ~60 rectangles make it a few thousand compares. A page's lit surfaces end as its
// bounding rectangle where few texels lie between them, or a few strips where many would.
void coalesce(za::Vector<Block>& rects, int maxExtra)
{
    const auto area   = [](const Block& r) { return static_cast<long long>(r.w) * static_cast<long long>(r.h); };
    bool       joined = true;
    while (joined)
    {
        joined = false;
        for (za::SizeT i = 0; i < rects.size(); i++)
        {
            for (za::SizeT j = i + 1; j < rects.size();)
            {
                const Block& a  = rects[i];
                const Block& b  = rects[j];
                const int    x0 = za::min(a.x, b.x), y0 = za::min(a.y, b.y);
                const int    x1 = za::max(a.x + a.w, b.x + b.w), y1 = za::max(a.y + a.h, b.y + b.h);
                const Block  u{0, x0, y0, x1 - x0, y1 - y0};
                if (area(u) - area(a) - area(b) > maxExtra)
                {
                    j++;
                    continue;
                }
                rects[i] = u;
                rects[j] = rects.back(); // (order does not matter: each is its own call)
                rects.popBack();
                joined = true;
                j      = i + 1; // (the larger rectangle may now take ones it could not)
            }
        }
    }
}

void uploadMerged()
{
    za::Vector<Block>& dirty = dlightmapScratch.dirty;
    if (dirty.empty())
    {
        return;
    }
    const double t0 = Sys_DoubleTime();
    za::quickSort(dirty.begin(),
                  dirty.end(),
                  [](const Block& a, const Block& b)
    {
        const int ba = a.y / bandRows, bb = b.y / bandRows;
        return ba != bb ? ba < bb : a.x != b.x ? a.x < b.x : a.y < b.y;
    });
    bindLightmap();
    // dlcoalesce (vr_gl_world_dlmap_coalesce > 0): the rectangles gathered and joined further (coalesce) before sending
    const int          coalesceTexels = za::max(0, static_cast<int>(vr_gl_world_dlmap_coalesce.value));
    za::Vector<Block>& rects          = dlightmapScratch.rects;
    rects.clear();
    const auto send = [&](const Block& r)
    {
        if (coalesceTexels > 0)
        {
            rects.pushBack(r);
            return;
        }
        sendAtlasRect(r.x, r.y, r.w, r.h);
    };
    Block cur = dirty[0];
    for (za::SizeT i = 1; i < dirty.size(); i++)
    {
        const Block& b  = dirty[i];
        const int    x0 = za::min(cur.x, b.x), y0 = za::min(cur.y, b.y);
        const int    x1 = za::max(cur.x + cur.w, b.x + b.w), y1 = za::max(cur.y + cur.h, b.y + b.h);
        if ((x1 - x0) * (y1 - y0) - cur.w * cur.h - b.w * b.h <=
            ((static_cast<int>(r_perf_off.value) & 2048) ? mergeTexelsWide : mergeTexels))
        {
            cur = {0, x0, y0, x1 - x0, y1 - y0};
            continue;
        }
        send(cur);
        cur = b;
    }
    send(cur);
    if (coalesceTexels > 0)
    {
        coalesce(rects, coalesceTexels);
        for (const Block& r : rects)
        {
            sendAtlasRect(r.x, r.y, r.w, r.h);
        }
    }
    const double ms = (Sys_DoubleTime() - t0) * 1000.0;
    uploadTimes.lastFlushMs += ms;
}

// The frame's bands uploaded, each its dirty rectangle in one call.
void endUploads()
{
    if (!batching)
    {
        return;
    }
    batching = false;
    if (merging)
    {
        uploadMerged();
        return;
    }
    bool bound = false;
    for (const Band& b : bands)
    {
        if (b.x1 <= b.x0)
        {
            continue;
        }
        if (!bound)
        {
            bindLightmap();
            bound = true;
        }
        sendAtlasRect(b.x0, b.y0, b.x1 - b.x0, b.y1 - b.y0);
    }
}

// The frame's upload counted (vr_gl_world_dlmap_info).
void noteUploads()
{
    uploadTimes.frames++;
    uploadTimes.calls += uploadsLast;
    uploadTimes.texels += uploadedTexels;
    uploadTimes.sumMs += uploadTimes.lastMs;
    uploadTimes.flushSumMs += uploadTimes.lastFlushMs;
    uploadTimes.maxMs = za::max(uploadTimes.maxMs, uploadTimes.lastMs);
}

// quest90: the last build's upload, put off to this frame (flickerOnly): sent now. Dropped when the texture or the
// atlas is another map's by now.
void sendPending()
{
    if (!batching)
    {
        return;
    }
    if (madeFor != lightmap_texture || !dlTexture || dlWidth != lightmap_width || dlHeight != lightmap_height ||
        written.atlas.size() != static_cast<za::SizeT>(lightmap_width) * static_cast<za::SizeT>(lightmap_height))
    {
        batching   = false;
        atlasValid = false;
        return;
    }
    VR_ProfileBegin("dlightmap gl upload");
    endUploads();
    VR_ProfileEnd();
    noteUploads();
}

// The block dark again in the light texture.
void restore(const Block& b)
{
    za::Vector<unsigned>& t = dlightmapScratch.texels;
    // Keep the worker buffer at its high-water size. Only this block needs clearing.
    const za::SizeT count = static_cast<za::SizeT>(b.w) * static_cast<za::SizeT>(b.h);
    if (t.size() < count)
    {
        t.resize(count);
    }
    ZA_MEMSET(t.data(), 0, count * sizeof(unsigned));
    upload(b.x, b.y, b.w, b.h, t.data());
}

void restoreAll()
{
    if (madeFor == lightmap_texture && lightmap_data)
    {
        beginUploads();
        for (const Block& b : written.blocks)
        {
            restore(b);
        }
        endUploads();
    }
    written.blocks.clear();
}

// The surfaces of the world's BSP the sphere's box touches (walked as Quake's R_MarkLights).
void collectWorld(const mnode_t* node, const glm::vec3& c, float r, int light, za::Vector<glm::ivec2>& pairs)
{
    while (node && node->contents >= 0)
    {
        const mplane_t* p = node->plane;
        const float d = (p->type < 3 ? c[p->type] : c.x * p->normal[0] + c.y * p->normal[1] + c.z * p->normal[2]) - p->dist;
        if (d > r)
        {
            node = node->children[0];
            continue;
        }
        if (d < -r)
        {
            node = node->children[1];
            continue;
        }
        const msurface_t* s = cl.worldmodel->surfaces + node->firstsurface;
        for (unsigned i = 0; i < node->numsurfaces; i++, s++)
        {
            if (c.x + r < s->mins[0] || c.x - r > s->maxs[0] || c.y + r < s->mins[1] || c.y - r > s->maxs[1] ||
                c.z + r < s->mins[2] || c.z - r > s->maxs[2])
            {
                continue;
            }
            pairs.pushBack({static_cast<int>(s - cl.worldmodel->surfaces), light});
        }
        collectWorld(node->children[0], c, r, light, pairs);
        node = node->children[1];
    }
}

[[nodiscard]] float darkplacesAtten(float d, float radius)
{
    const float k = d / za::max(radius, 1.f);
    return za::clamp((1.f - k) * 2.f / (1.f + k * k), 0.f, 1.f);
}

// The surface's block in the lightmap into `wk`; false: it takes no light.
[[nodiscard]] bool placeSurface(const msurface_t* s, Work& wk)
{
    // (questrender: a face without baked light, a dark room's, is lit too: it has black texels of its own in a lit map,
    // GL_PackLitSurfaces; it was skipped, and the flashlight lit only the faces some map light reached)
    if ((s->flags & (SURF_DRAWSKY | SURF_DRAWTURB | SURF_DRAWTILED)) || s->lightmaptexturenum < 0 ||
        !cl.worldmodel->lightdata)
    {
        return false;
    }
    const lightmap_t& lm = lightmaps[s->lightmaptexturenum];
    wk.w                 = (s->extents[0] >> 4) + 1;
    wk.h                 = (s->extents[1] >> 4) + 1;
    wk.x                 = lm.xofs + s->light_s;
    wk.y                 = lm.yofs + s->light_t;
    return wk.x >= 0 && wk.y >= 0 && wk.x + wk.w <= lightmap_width && wk.y + wk.h <= lightmap_height;
}

// A surface's light from its pairs' lights, packed into its own texels (quest90: run on the pool's threads: it writes
// only `wk` and its own parts of the scratch's `reach`, `sums` and `texels`).
void lightSurface(Work& wk, const msurface_t* s, const Light* lights, bool darkplaces, float angle, float reachMode)
{
    const glm::ivec2* first = dlightmapScratch.pairs.data() + wk.first;
    const glm::ivec2* last  = dlightmapScratch.pairs.data() + wk.last;
    const int         smax  = wk.w;
    const int         tmax  = wk.h;
    // The texel's place on the plane: the texture's axes and the plane solved for the point (the lightmap's (s, t) are
    // its texture coordinates at 16 units a texel, from texturemins).
    const mtexinfo_t* tex = s->texinfo;
    const glm::vec3   a{tex->vecs[0][0], tex->vecs[0][1], tex->vecs[0][2]};
    const glm::vec3   b{tex->vecs[1][0], tex->vecs[1][1], tex->vecs[1][2]};
    glm::vec3         n{s->plane->normal[0], s->plane->normal[1], s->plane->normal[2]};
    const float       dist = s->plane->dist;
    const glm::mat3   rows = glm::transpose(glm::mat3(a, b, n)); // rows a, b, n
    if (za::fabs(glm::determinant(rows)) < 1e-6f)
    {
        return;
    }
    const glm::mat3 inv = glm::inverse(rows);
    const glm::vec3 p0  = inv * glm::vec3(static_cast<float>(s->texturemins[0]) - tex->vecs[0][3],
                                          static_cast<float>(s->texturemins[1]) - tex->vecs[1][3],
                                          dist);
    const glm::vec3 ds  = inv * glm::vec3(16.f, 0.f, 0.f);
    const glm::vec3 dt  = inv * glm::vec3(0.f, 16.f, 0.f);
    if (s->flags & SURF_PLANEBACK)
    {
        n = -n;
    }
    // vr_gl_world_dlmap_reach (questopt): the lights whose sphere misses the box round the surface's texels (the corners
    // of their grid, 1 unit more) left out: no texel of it is within their radius, so they add nothing (collectWorld takes
    // every surface on a node's plane the sphere crosses, however far along the plane: in hip1m1 9 in 10 lit nothing)
    if (reachMode != 0.f)
    {
        const glm::vec3   cs = ds * static_cast<float>(smax - 1), ct = dt * static_cast<float>(tmax - 1);
        const glm::vec3   lo    = glm::min(glm::min(p0, p0 + cs), glm::min(p0 + ct, p0 + cs + ct)) - glm::vec3(1.f);
        const glm::vec3   hi    = glm::max(glm::max(p0, p0 + cs), glm::max(p0 + ct, p0 + cs + ct)) + glm::vec3(1.f);
        glm::ivec2* const reach = dlightmapScratch.reach.data() + wk.first; // (as many as its pairs at most)
        for (const glm::ivec2* pr = first; pr != last; pr++)
        {
            const Light&    l = lights[pr->y];
            const glm::vec3 q = glm::clamp(l.pos, lo, hi) - l.pos;
            // ... and those behind the face (half a unit or more: every texel's n.l is then below 0 for all the sums'
            // rounding) when the falloff gives the faces turned away nothing (vr_dlight_angle 1, no minlight)
            const float facing = darkplaces ? 1.f + angle * (l.minlight - 1.f) : 1.f - angle;
            const bool  behind = facing <= 0.f && glm::dot(n, l.pos - p0) < -0.5f;
            // ... and a spot's (the flashlight's: radius 1000, ~3,800 surfaces paired, ~430 in its cone) whose cone misses
            // the sphere round that box: the texels' spot factor is 0 there (k = w + s.v/d >= 1 with v = light - texel, i.e.
            // the angle from the cone's axis s past its edge, cos (w - 1)/|s|), with a little to spare for the rounding
            bool        outside = false;
            const float sl      = glm::length(glm::vec3(l.spot));
            if (sl > 1e-6f)
            {
                const glm::vec3 c  = (lo + hi) * 0.5f;
                const float     rr = glm::length(hi - c);
                const glm::vec3 dc = c - l.pos;
                const float     dd = glm::length(dc);
                if (dd > rr * 1.001f + 0.01f)
                {
                    const float cosA    = glm::dot(glm::vec3(l.spot) / sl, dc / dd);
                    const float sinB    = rr / dd;
                    const float cosB    = za::sqrt(za::max(1.f - sinB * sinB, 0.f));
                    const float sinA    = za::sqrt(za::max(1.f - cosA * cosA, 0.f));
                    const float cosEdge = (l.spot.w - 1.f) / sl;
                    // past the edge: the angle A - B (the box's nearest direction to the axis) beyond it
                    outside = cosA < cosB && cosA * cosB + sinA * sinB < cosEdge - 1e-3f;
                }
            }
            if (glm::dot(q, q) < l.radius * l.radius && !behind && !outside)
            {
                reach[wk.kept++] = *pr;
            }
        }
        if (wk.kept == 0 && reachMode != 2.f)
        {
            return;
        }
        wk.checked = wk.kept == 0; // (2: the check: such a surface summed all the same; it must add nothing)
        if (!wk.checked)
        {
            first = reach;
            last  = reach + wk.kept;
        }
    }

    const int        count = smax * tmax;
    glm::vec3* const sums  = dlightmapScratch.sums.data() + wk.texels;
    for (int i = 0; i < count; i++)
    {
        sums[i] = glm::vec3(0.f);
    }
    bool any = false;
    for (const glm::ivec2* pr = first; pr != last; pr++)
    {
        const Light& l  = lights[pr->y];
        const float  r2 = l.radius * l.radius;
        for (int t = 0; t < tmax; t++)
        {
            glm::vec3  p   = p0 + dt * static_cast<float>(t);
            glm::vec3* out = sums + t * smax;
            for (int si = 0; si < smax; si++, p += ds)
            {
                const glm::vec3 v  = l.pos - p;
                const float     d2 = glm::dot(v, v);
                if (d2 >= r2)
                {
                    continue;
                }
                const float d   = za::sqrt(za::max(d2, 1e-12f));
                const float ndl = glm::dot(n, v) / d;
                float       add;
                if (darkplaces)
                {
                    add = darkplacesAtten(d, l.radius) * 0.5f *
                          (1.f + angle * (l.minlight + (1.f - l.minlight) * za::max(ndl, 0.f) - 1.f));
                }
                else
                {
                    const float sd  = glm::dot(v, n);
                    const float rad = l.radius - za::fabs(sd);
                    if (rad < l.minlight)
                    {
                        continue;
                    }
                    const float planar = za::sqrt(za::max(d2 - sd * sd, 0.f));
                    add = za::clamp((rad - l.minlight - planar) / 16.f, 0.f, 1.f) * za::max(0.f, rad - planar) / 256.f *
                          (1.f + angle * (2.f * za::max(ndl, 0.f) - 1.f));
                }
                if (l.spot.x != 0.f || l.spot.y != 0.f || l.spot.z != 0.f)
                {
                    const float k = za::clamp(l.spot.w + glm::dot(glm::vec3(l.spot), v / d), 0.f, 1.f);
                    add *= 1.f - k * k * (3.f - 2.f * k);
                }
                if (add > 0.f)
                {
                    out[si] += add * l.color;
                    any = true;
                }
            }
        }
    }
    wk.any = any;
    if (!any)
    {
        return;
    }

    // C5g: the block in the light texture, at the surface's first style's place in the lightmap (the shader reads it
    // where it reads that style), the light as the per-pixel loop's dynamic_light, packed (packLight).
    unsigned* const texels = dlightmapScratch.texels.data() + wk.texels;
    for (int i = 0; i < count; i++)
    {
        texels[i] = packLight(sums[i]);
    }
}

jobs::Site lightSite{"dynamic lightmap surfaces"}; // seat-shared: a parallelFor site's counters (vr_jobs_sites)

// The pairs sorted by surface, each surface lit once with its lights (quest90: on the pool's threads, then written in
// their order here: the same texels as one after another).
void lightPairs(const Light* lights, bool darkplaces, float angle)
{
    za::Vector<glm::ivec2>& pairs    = dlightmapScratch.pairs;
    const msurface_t*       surfaces = cl.worldmodel->surfaces;
    za::Vector<Work>&       works    = dlightmapScratch.works;
    za::Vector<int>&        stamps   = written.surfStamp;
    const float             reach    = vr_gl_world_dlmap_reach.value;
    int                     texels   = 0;
    works.clear();
    za::quickSort(pairs.begin(), pairs.end(), [](const glm::ivec2& p, const glm::ivec2& q) {
        return p.x != q.x ? p.x < q.x : p.y < q.y;
    });
    for (za::SizeT i = 0; i < pairs.size();)
    {
        za::SizeT j = i + 1;
        while (j < pairs.size() && pairs[j].x == pairs[i].x)
        {
            j++;
        }
        const int surf = pairs[i].x;
        if (surf >= 0 && static_cast<za::SizeT>(surf) < stamps.size() && stamps[static_cast<za::SizeT>(surf)] != frameStamp)
        {
            Work wk;
            wk.surf   = surf;
            wk.first  = static_cast<int>(i);
            wk.last   = static_cast<int>(j);
            wk.texels = texels;
            if (placeSurface(surfaces + surf, wk))
            {
                texels += wk.w * wk.h;
                works.pushBack(wk);
            }
        }
        i = j;
    }
    if (dlightmapScratch.sums.size() < static_cast<za::SizeT>(texels))
    {
        dlightmapScratch.sums.resize(static_cast<za::SizeT>(texels));
    }
    if (dlightmapScratch.texels.size() < static_cast<za::SizeT>(texels))
    {
        dlightmapScratch.texels.resize(static_cast<za::SizeT>(texels));
    }
    if (dlightmapScratch.reach.size() < pairs.size())
    {
        dlightmapScratch.reach.resize(pairs.size());
    }

    constexpr za::SizeT chunk     = 64;  // surfaces
    constexpr za::SizeT splitFrom = 256; // ... fewer: on this thread alone (a helper's start costs as much)
    jobs::parallelFor(lightSite,
                      works.size(),
                      chunk,
                      [&](za::SizeT begin, za::SizeT end)
    {
        for (za::SizeT i = begin; i < end; i++)
        {
            lightSurface(works[i], surfaces + works[i].surf, lights, darkplaces, angle, reach);
        }
    },
                      works.size() >= splitFrom);

    for (const Work& wk : works)
    {
        if (reach != 0.f)
        {
            reachStats.pairs += wk.last - wk.first;
            reachStats.kept += wk.kept;
        }
        reachStats.checked += wk.checked ? 1 : 0;
        reachStats.differed += wk.checked && wk.any ? 1 : 0;
        if (wk.any)
        {
            upload(wk.x, wk.y, wk.w, wk.h, dlightmapScratch.texels.data() + wk.texels);
            dlightmapScratch.keep.pushBack({wk.surf, wk.x, wk.y, wk.w, wk.h});
            stamps[static_cast<za::SizeT>(wk.surf)] = frameStamp;
        }
    }
}

// A brush entity the build lights (a door, a lift: the map's own, unturned; its texels in the lightmap).
[[nodiscard]] bool litBrush(const entity_t* ent)
{
    return ent && Mod_IsBspSubmodel(ent->model) && ent->angles[0] == 0.f && ent->angles[1] == 0.f && ent->angles[2] == 0.f;
}

// Those of the view being drawn (what its frustum and PVS leave); none without lights.
template <class Fn>
void forEachLitBrush(const za::Vector<Light>& lights, Fn&& fn)
{
    for (int e = 0; e < cl_numvisedicts && !lights.empty(); e++)
    {
        const entity_t* ent = cl_visedicts[e];
        if (litBrush(ent))
        {
            fn(*ent);
        }
    }
}

// Whether the light's box touches the model's, or a surface's of it (`c`: the light in its space).
[[nodiscard]] bool boxReaches(const glm::vec3& c, const float r, const vec3_t mins, const vec3_t maxs)
{
    return c.x + r >= mins[0] && c.x - r <= maxs[0] && c.y + r >= mins[1] && c.y - r <= maxs[1] && c.z + r >= mins[2] &&
           c.z - r <= maxs[2];
}

[[nodiscard]] bool anyReaches(const za::Vector<Light>& lights, const entity_t& ent)
{
    const glm::vec3 o{ent.origin[0], ent.origin[1], ent.origin[2]};
    for (const Light& l : lights)
    {
        if (boxReaches(l.pos - o, l.radius, ent.model->mins, ent.model->maxs))
        {
            return true;
        }
    }
    return false;
}

[[nodiscard]] bool among(const za::Vector<const entity_t*>& v, const za::SizeT count, const entity_t* ent)
{
    return za::find(v.begin(), v.begin() + count, ent) != v.begin() + count;
}

// Written::brushes for this frame's first view (`lights`: the frame's).
void gatherBrushes(const za::Vector<Light>& lights)
{
    za::Vector<const entity_t*>& to = written.brushes;
    to.clear();
    forEachLitBrush(lights,
                    [&](const entity_t& ent)
    {
        if (anyReaches(lights, ent))
        {
            to.pushBack(&ent);
        }
    });
    written.ownBrushes = to.size();
    for (const entity_t* ent : written.laterBrushes)
    {
        if (litBrush(ent) && !VR_EntityModelStale(ent) && !among(to, to.size(), ent) && anyReaches(lights, *ent))
        {
            to.pushBack(ent);
        }
    }
    written.laterBrushes.clear();
}

// A later view of the frame: its doors the first view doesn't draw, for the next frame (Written::laterBrushes).
void noteLaterView()
{
    forEachLitBrush(written.builtLights,
                    [&](const entity_t& ent)
    {
        if (anyReaches(written.builtLights, ent) && !among(written.brushes, written.ownBrushes, &ent) &&
            !among(written.laterBrushes, written.laterBrushes.size(), &ent))
        {
            written.laterBrushes.pushBack(&ent);
        }
    });
}

// quest90: whether the lights are the last build's but for a torch's flicker (as many, each where it was within
// flickerMove, its cone the same, its radius and colour within flickerShare): the new texels may then be a frame late,
// and the upload, half of a build's time, is left for the next frame, so the two never fall in one. A light that moves
// (a rocket, a flashlight), comes or goes, or takes another's place (a flash for a glow): sent at once.
constexpr float flickerMove  = 4.f;  // units (a torch's light jitters by up to about 2)
constexpr float flickerShare = 0.4f; // of the brighter (a torch's changes by up to 0.3 from one step to the next)
constexpr float replacedMove = 64.f; // units: further in one step of vr_gl_world_dlmap_rate, another light
// Another light in the last build's place: too far from it, or too different in radius or colour.
[[nodiscard]] bool replaced(const Light& now, const Light& was)
{
    const glm::vec3 d      = now.pos - was.pos;
    const glm::vec3 c      = glm::abs(now.color - was.color);
    const glm::vec3 most   = glm::max(now.color, was.color);
    const float     bright = za::max(most.x, za::max(most.y, most.z));
    return glm::dot(d, d) > replacedMove * replacedMove ||
           za::fabs(now.radius - was.radius) > flickerShare * za::max(now.radius, was.radius) ||
           za::max(c.x, za::max(c.y, c.z)) > flickerShare * bright;
}
[[nodiscard]] bool anyReplaced()
{
    const za::Vector<Light>& now = dlightmapScratch.lights;
    const za::Vector<Light>& was = written.builtLights;
    for (za::SizeT i = 0; i < za::min(now.size(), was.size()); i++)
    {
        if (replaced(now[i], was[i]))
        {
            return true;
        }
    }
    return false;
}
[[nodiscard]] bool flickerOnly()
{
    const za::Vector<Light>& now = dlightmapScratch.lights;
    const za::Vector<Light>& was = written.builtLights;
    if (now.size() != was.size())
    {
        return false;
    }
    for (za::SizeT i = 0; i < now.size(); i++)
    {
        const glm::vec3 d = now[i].pos - was[i].pos;
        if (glm::dot(d, d) > flickerMove * flickerMove || now[i].spot != was[i].spot || replaced(now[i], was[i]))
        {
            return false;
        }
    }
    return true;
}

// `late`: the upload left for the next frame's start (sendPending).
void build(bool late)
{
    frameStamp++;
    if (madeFor != lightmap_texture || dlWidth != lightmap_width || dlHeight != lightmap_height || !dlTexture)
    {
        written.blocks.clear(); // a new map's lightmap: a new light texture, dark
        atlasValid = false;
        madeFor    = lightmap_texture;
        makeTexture();
    }
    beginUploads();
    za::Vector<int>& stamps = written.surfStamp;
    if (stamps.size() != static_cast<za::SizeT>(cl.worldmodel->numsurfaces))
    {
        stamps.assign(static_cast<za::SizeT>(cl.worldmodel->numsurfaces), 0);
    }
    const bool         darkplaces = vr_dlight_falloff.value != 0.f;
    const float        angle      = za::clamp(vr_dlight_angle.value, 0.f, 1.f);
    za::Vector<Light>& lights     = dlightmapScratch.lights; // (gathered by gatherInputs)

    dlightmapScratch.keep.clear();
    za::Vector<glm::ivec2>& pairs = dlightmapScratch.pairs;
    pairs.clear();
    VR_ProfileBegin("dlightmap world");
    for (za::SizeT i = 0; i < lights.size(); i++)
    {
        collectWorld(cl.worldmodel->nodes, lights[i].pos, lights[i].radius, static_cast<int>(i), pairs);
    }
    lightPairs(lights.data(), darkplaces, angle);
    VR_ProfileEnd();
    VR_ProfileBegin("dlightmap brush");

    // The brush entities (doors, lifts) unturned: the lights moved into their model's space
    const auto lightBrush = [&](const entity_t& ent)
    {
        const qmodel_t*    m     = ent.model;
        za::Vector<Light>& local = dlightmapScratch.local;
        local.clear();
        pairs.clear();
        const glm::vec3 o{ent.origin[0], ent.origin[1], ent.origin[2]};
        for (const Light& l : lights)
        {
            Light k = l;
            k.pos -= o;
            if (!boxReaches(k.pos, k.radius, m->mins, m->maxs))
            {
                continue;
            }
            const int li = static_cast<int>(local.size());
            local.pushBack(k);
            const msurface_t* s = m->surfaces + m->firstmodelsurface;
            for (int i = 0; i < m->nummodelsurfaces; i++, s++)
            {
                if (boxReaches(k.pos, k.radius, s->mins, s->maxs))
                {
                    pairs.pushBack({static_cast<int>(s - cl.worldmodel->surfaces), li});
                }
            }
        }
        if (!local.empty())
        {
            lightPairs(local.data(), darkplaces, angle);
        }
    };
    for (const entity_t* ent : written.brushes)
    {
        lightBrush(*ent);
    }

    VR_ProfileEnd();
    VR_ProfileBegin("dlightmap restore upload");
    // Last frame's blocks no light holds now: the map's texels back
    for (const Block& b : written.blocks)
    {
        if (b.surf >= 0 && static_cast<za::SizeT>(b.surf) < stamps.size() &&
            stamps[static_cast<za::SizeT>(b.surf)] != frameStamp)
        {
            restore(b);
        }
    }
    written.blocks.swap(dlightmapScratch.keep);
    if (!batching)
    {
        noteUploads(); // Oversized atlases upload each block directly.
    }
    else if (!late)
    {
        sendPending();
    }
    VR_ProfileEnd();
}

// The frame's lights (not one view's: both eyes read the same lightmap), as R_PushDlights sends them, into
// dlightmapScratch.lights; the rest a build reads that can change from frame to frame (the settings, the unturned brush
// entities in view and where they are) into dlightmapScratch.inputs (questdefaults: the same as the last build's, no
// build).
void gatherInputs()
{
    za::Vector<Light>& lights = dlightmapScratch.lights;
    lights.clear();
    if (r_dynamic.value)
    {
        const dlight_t* dl = cl_dlights;
        for (int i = 0; i < MAX_DLIGHTS; i++, dl++)
        {
            if (dl->spawn > cl.time || dl->die < cl.time || !dl->radius)
            {
                continue;
            }
            gpulight_t g{};
            g.pos[0]   = dl->origin[0];
            g.pos[1]   = dl->origin[1];
            g.pos[2]   = dl->origin[2];
            g.radius   = dl->radius;
            g.color[0] = dl->color[0];
            g.color[1] = dl->color[1];
            g.color[2] = dl->color[2];
            g.minlight = dl->minlight;
            VR_DlightShadow(i, &g);
            if (g.shadow2[3] < 0.f) // a rig light the walls don't take (vr_rig_lights_world 0)
            {
                continue;
            }
            Light l;
            l.pos      = {g.pos[0], g.pos[1], g.pos[2]};
            l.radius   = g.radius;
            l.color    = {g.color[0], g.color[1], g.color[2]};
            l.minlight = g.minlight;
            l.spot     = {g.spot[0], g.spot[1], g.spot[2], g.spot[3]};
            lights.pushBack(l);
        }
    }

    // The rest a build reads that can change (its texels are a function of these, the lights and the map).
    za::Vector<float>& in = dlightmapScratch.inputs;
    in.clear();
    in.pushBack(vr_dlight_falloff.value != 0.f ? 1.f : 0.f);
    in.pushBack(za::clamp(vr_dlight_angle.value, 0.f, 1.f));
    in.pushBack(vr_gl_world_dlmap_reach.value);
    gatherBrushes(lights);
    for (const entity_t* ent : written.brushes)
    {
        in.pushBack(static_cast<float>(ent->model->brush_id)); // (which: its "*N")
        in.pushBack(ent->origin[0]);
        in.pushBack(ent->origin[1]);
        in.pushBack(ent->origin[2]);
    }
}

// vr_gl_world_dlmap_views: this later view's doors and lifts the last build left out although a light reaches them.
void checkView()
{
    const za::Vector<float>& in = written.builtInputs;
    reuseStats.laterViews++;
    forEachLitBrush(written.builtLights,
                    [&](const entity_t& ent)
    {
        bool built = false;
        for (za::SizeT i = 3; i + 3 < in.size() && !built; i += 4)
        {
            built = in[i] == static_cast<float>(ent.model->brush_id);
        }
        reuseStats.unlitBrushes += !built && anyReaches(written.builtLights, ent) ? 1 : 0;
    });
}

} // namespace

bool frame()
{
    if (builtFrame == host_framecount)
    {
        if (frameActive)
        {
            const double t0 = reuseStats.checkViews ? Sys_DoubleTime() : 0.0;
            noteLaterView();
            if (reuseStats.checkViews)
            {
                reuseStats.laterMs += (Sys_DoubleTime() - t0) * 1000.0;
                checkView();
            }
        }
        return frameActive;
    }
    builtFrame = host_framecount;
    sendPending();
    if (!wanted())
    {
        if (!written.blocks.empty())
        {
            restoreAll();
        }
        frameActive = false;
        builtValid  = false;
        return false;
    }
    const double t0 = Sys_DoubleTime();
    VR_ProfileBegin("dlightmap build");
    gatherInputs();
    // (questdefaults) The same lights and inputs as the last build's (the torches' flicker held between its steps,
    // vr_torch_flicker_rate): the texture holds this frame's light already; the same texels a build would write.
    // (builtInputs is never empty after a build; the map change's cache clear empties it.)
    const za::Vector<Light>& lights = dlightmapScratch.lights;
    const za::Vector<float>& inputs = dlightmapScratch.inputs;
    const bool valid        = builtValid && !written.builtInputs.empty() && madeFor == lightmap_texture && dlTexture &&
                              dlWidth == lightmap_width && dlHeight == lightmap_height;
    int        changedLight = -1; // (the first light not as built: vr_gl_world_dlmap_info)
    if (valid && lights.size() == written.builtLights.size())
    {
        for (za::SizeT i = 0; i < lights.size() && changedLight < 0; i++)
        {
            changedLight = ZA_MEMCMP(&lights[i], &written.builtLights[i], sizeof(Light)) != 0 ? static_cast<int>(i) : -1;
        }
    }
    const bool sameLights = valid && lights.size() == written.builtLights.size() && changedLight < 0;
    const bool sameInputs = valid && inputs.size() == written.builtInputs.size() &&
                            ZA_MEMCMP(inputs.data(), written.builtInputs.data(), inputs.size() * sizeof(float)) == 0;
    // (questdefaults, his call 2026-12-07: "flickering at 36hz is acceptable") vr_gl_world_dlmap_rate: built at most at
    // each new step of 1/rate s (the torches' flicker steps, vr_torch_flicker_rate: the same clock), the light held
    // between while the same lights shine (one lit, gone or replaced: built now, a muzzle flash not a frame late).
    const double rate = static_cast<double>(vr_gl_world_dlmap_rate.value);
    const double step = rate > 0.0 ? za::floor(cl.time * rate + 1e-6) : -1.0;
    const bool   held = valid && rate > 0.0 && step == builtStep && lights.size() == written.builtLights.size() &&
                        inputs.size() == written.builtInputs.size() && !anyReplaced();
    if ((sameLights && sameInputs) || held)
    {
        VR_ProfileEnd();
        (sameLights && sameInputs ? reuseStats.reused : reuseStats.held)++;
        frameActive = true;
        lastMs      = (Sys_DoubleTime() - t0) * 1000.0;
        return true;
    }
    if (!valid)
    {
        reuseStats.whyFirst++;
    }
    else if (!sameLights)
    {
        reuseStats.whyLights++;
        reuseStats.lastChangedLight = changedLight;
    }
    else
    {
        reuseStats.whyInputs++;
    }
    build(valid && sameInputs && flickerOnly());
    written.builtLights = lights;
    written.builtInputs = inputs;
    builtValid          = true;
    builtStep           = step;
    VR_ProfileEnd();
    {
        const double ms = (Sys_DoubleTime() - t0) * 1000.0;
        reuseStats.built++;
        reuseStats.sumMs += ms;
        reuseStats.maxMs = za::max(reuseStats.maxMs, ms);
    }
    frameActive = true;
    lastMs      = (Sys_DoubleTime() - t0) * 1000.0;
    if (VR_PerfRecording())
    {
        VR_PerfEvent(VR_PERF_LIGHTMAP, lastMs, "dynamic lights");
    }
    return true;
}

namespace
{
// vr_gl_world_dlmap_info (Debug > Profiling and Memory): what the last build did.
void info_f()
{
    Con_Printf("vr_gl_world_dlmap %g: %s; %d lights, %d texel blocks with light added, last build %.3f ms (CPU)%s\n",
               vr_gl_world_dlmap.value,
               frameActive ? "active" : "off",
               static_cast<int>(dlightmapScratch.lights.size()),
               static_cast<int>(written.blocks.size()),
               lastMs,
               glprogs.world_unlit[0][0] ? "" : " (no unlit world form: the ES profile only)");
    Con_Printf("vr_gl_world_dlmap: %d uploads, %d texels, %d of them written (coalesce %g)\n",
               uploadsLast,
               uploadedTexels,
               writtenTexels,
               vr_gl_world_dlmap_coalesce.value);
    Con_Printf("vr_gl_world_dlmap: %d written texels the texture held already (not sent)\n", unchangedTexels);
    {
        // (questdefaults) since the last info: frames built and frames reused (the same lights)
        ReuseStats&  r = reuseStats;
        const double n = static_cast<double>(r.built + r.reused + r.held);
        Con_Printf(
            "vr_gl_world_dlmap reuse rate %g: %lld built, %lld reused, %lld held; builds %.4f ms each (max %.4f), "
            "%.4f ms a frame\n",
            vr_gl_world_dlmap_rate.value,
            r.built,
            r.reused,
            r.held,
            r.built > 0 ? r.sumMs / static_cast<double>(r.built) : 0.0,
            r.maxMs,
            n > 0.0 ? r.sumMs / n : 0.0);
        Con_Printf(
            "vr_gl_world_dlmap reuse: built for nothing to compare with %lld, the lights %lld (last: light %d), the "
            "doors or settings %lld\n",
            r.whyFirst,
            r.whyLights,
            r.lastChangedLight,
            r.whyInputs);
        if (r.checkViews)
        {
            Con_Printf("vr_gl_world_dlmap views: %lld later views, %lld doors a light reaches drawn without it, %.5f ms a view\n",
                       r.laterViews,
                       r.unlitBrushes,
                       r.laterViews > 0 ? r.laterMs / static_cast<double>(r.laterViews) : 0.0);
        }
        const bool checkViews = r.checkViews;
        r                     = ReuseStats{};
        r.checkViews          = checkViews;
    }
    {
        const UploadTimes& u = uploadTimes;
        const double       f = u.frames > 0 ? static_cast<double>(u.frames) : 1.0;
        Con_Printf("vr_gl_world_dlmap uploads: last frame %.4f ms (CPU); %lld frames since the last info\n",
                   u.lastMs,
                   u.frames);
        Con_Printf("vr_gl_world_dlmap uploads: %.2f calls, %.0f texels a frame\n",
                   static_cast<double>(u.calls) / f,
                   static_cast<double>(u.texels) / f);
        Con_Printf("vr_gl_world_dlmap uploads: %.4f ms a frame (max %.4f), %.4f ms a call\n",
                   u.sumMs / f,
                   u.maxMs,
                   u.calls > 0 ? u.sumMs / static_cast<double>(u.calls) : 0.0);
        // (dlcoalesce: the merged flush whole, its joining and packing with the calls)
        Con_Printf("vr_gl_world_dlmap uploads: flush %.4f ms a frame (joining, packing and calls)\n", u.flushSumMs / f);
        const double last  = u.lastMs;
        uploadTimes        = UploadTimes{};
        uploadTimes.lastMs = last;
    }
    Con_Printf(
        "vr_gl_world_dlmap_reach %g: %lld of %lld surface-light pairs reach the texels; check: %lld skipped surfaces "
        "summed, %lld took light\n",
        vr_gl_world_dlmap_reach.value,
        reachStats.kept,
        reachStats.pairs,
        reachStats.checked,
        reachStats.differed);
    for (const Light& l : dlightmapScratch.lights)
    {
        Con_Printf("  light at %.1f %.1f %.1f radius %.1f colour %.3f %.3f %.3f minlight %.2f spot %.2f %.2f %.2f %.2f\n",
                   l.pos.x,
                   l.pos.y,
                   l.pos.z,
                   l.radius,
                   l.color.x,
                   l.color.y,
                   l.color.z,
                   l.minlight,
                   l.spot.x,
                   l.spot.y,
                   l.spot.z,
                   l.spot.w);
    }
}

// vr_gl_world_dlmap_probe x y z [min] | end (questrender; Misc/quakevr/darkflash_test.sh): the light the last build
// added at a point on the world's faces, read from the texture's copy, and whether the face
// has baked light of its own; with `min`, a check that it is at least that (in Quake's full light: 1); `end`: the
// verdict line "dlmap_probe: N passed, M failed".
testkit::Tally probeTally; // seat-shared: a test's tally

[[nodiscard]] glm::vec3 unpackLight(const unsigned v)
{
    return glm::vec3{static_cast<float>(v & 1023u),
                     static_cast<float>((v >> 10) & 1023u),
                     static_cast<float>((v >> 20) & 1023u)} *
           (lightScale / 1023.f);
}

// vr_gl_world_dlmap_views 0 | 1 (tests: Misc/quakevr/dlmapviews_test.sh): count the doors a later view draws unlit
// (vr_gl_world_dlmap_info prints them).
void views_f()
{
    reuseStats.checkViews = Cmd_Argc() < 2 || Q_atof(Cmd_Argv(1)) != 0.f;
}

// vr_gl_world_dlmap_testlight x y z radius r g b (tests): one lasting light there; given again, it is that light that
// changes; radius 0: gone.
void testLight_f()
{
    if (Cmd_Argc() < 5)
    {
        Con_Printf("vr_gl_world_dlmap_testlight x y z radius [r g b]\n");
        return;
    }
    constexpr int key = -0x5E10;
    dlight_t*     dl  = CL_AllocDlight(key);
    for (int k = 0; k < 3; k++)
    {
        dl->origin[k] = Q_atof(Cmd_Argv(1 + k));
        dl->color[k]  = Cmd_Argc() > 5 + k ? Q_atof(Cmd_Argv(5 + k)) : 1.f;
    }
    dl->radius = Q_atof(Cmd_Argv(4));
    dl->die    = dl->radius > 0.f ? 1e9f : 0.f;
}

void probe_f()
{
    constexpr const char* name = "dlmap_probe";
    if (Cmd_Argc() >= 2 && !ZA_STRCMP(Cmd_Argv(1), "end"))
    {
        probeTally.verdict(name);
        probeTally.reset();
        return;
    }
    if (Cmd_Argc() < 4 || !cl.worldmodel)
    {
        Con_Printf("vr_gl_world_dlmap_probe x y z [min] | end\n");
        return;
    }
    const glm::vec3   p{Q_atof(Cmd_Argv(1)), Q_atof(Cmd_Argv(2)), Q_atof(Cmd_Argv(3))};
    const bool        checking = Cmd_Argc() >= 5;
    const float       least    = checking ? Q_atof(Cmd_Argv(4)) : 0.f;
    const qmodel_t*   m        = cl.worldmodel;
    const msurface_t* found    = nullptr;
    int               si = 0, ti = 0;
    for (int i = 0; i < m->nummodelsurfaces && !found; i++)
    {
        const msurface_t* s = m->surfaces + m->firstmodelsurface + i;
        if ((s->flags & (SURF_DRAWSKY | SURF_DRAWTURB | SURF_DRAWTILED)) || s->lightmaptexturenum < 0)
        {
            continue;
        }
        const mplane_t* pl = s->plane;
        if (za::fabs(p.x * pl->normal[0] + p.y * pl->normal[1] + p.z * pl->normal[2] - pl->dist) > 1.f ||
            p.x < s->mins[0] - 1.f || p.x > s->maxs[0] + 1.f || p.y < s->mins[1] - 1.f || p.y > s->maxs[1] + 1.f ||
            p.z < s->mins[2] - 1.f || p.z > s->maxs[2] + 1.f)
        {
            continue;
        }
        const float* va = s->texinfo->vecs[0];
        const float* vb = s->texinfo->vecs[1];
        const float  ts = p.x * va[0] + p.y * va[1] + p.z * va[2] + va[3] - static_cast<float>(s->texturemins[0]);
        const float  tt = p.x * vb[0] + p.y * vb[1] + p.z * vb[2] + vb[3] - static_cast<float>(s->texturemins[1]);
        if (ts < -1.f || tt < -1.f || ts > s->extents[0] + 1.f || tt > s->extents[1] + 1.f)
        {
            continue;
        }
        found = s;
        si    = za::clamp(static_cast<int>(ts / 16.f + 0.5f), 0, s->extents[0] >> 4);
        ti    = za::clamp(static_cast<int>(tt / 16.f + 0.5f), 0, s->extents[1] >> 4);
    }
    if (!found)
    {
        Con_Printf("%s: %.0f %.0f %.0f: no world face there\n", name, p.x, p.y, p.z);
        probeTally.check(!checking, name, "no world face at the point");
        return;
    }
    const lightmap_t& lm = lightmaps[found->lightmaptexturenum];
    const int         x = lm.xofs + found->light_s + si, y = lm.yofs + found->light_t + ti;
    const za::SizeT at = static_cast<za::SizeT>(y) * static_cast<za::SizeT>(lightmap_width) + static_cast<za::SizeT>(x);
    const bool      copy  = atlasValid && at < written.atlas.size();
    const unsigned  v     = copy ? written.atlas[at] : 0u;
    const glm::vec3 light = unpackLight(v);
    // what the texture itself holds: behind the copy while an upload waits (flickerOnly)
    glm::vec3 drawn{0.f};
    if (copy && dlTexture && dlWidth == lightmap_width && dlHeight == lightmap_height)
    {
        za::Vector<unsigned>& read = dlightmapScratch.texels;
        read.assign(written.atlas.size(), 0u);
        bindLightmap();
        VR_GLGetTexImage(GL_TEXTURE_2D, 0, GL_RGBA, GL_UNSIGNED_INT_2_10_10_10_REV, read.data());
        drawn = unpackLight(read[at]);
    }
    Con_Printf("%s: %.0f %.0f %.0f: face %d (baked light %s, texel %d %d), added light %.3f %.3f %.3f, the texture's %.3f %.3f %.3f%s\n",
               name,
               p.x,
               p.y,
               p.z,
               static_cast<int>(found - m->surfaces),
               found->samples ? "yes" : "none",
               x,
               y,
               light.x,
               light.y,
               light.z,
               drawn.x,
               drawn.y,
               drawn.z,
               copy ? "" : " (no copy of the texture: not active)");
    if (checking)
    {
        probeTally.check(copy && za::max(light.x, za::max(light.y, light.z)) >= least,
                         name,
                         va("the light at %.0f %.0f %.0f under %g", p.x, p.y, p.z, static_cast<double>(least)));
    }
}

// vr_gl_world_dlmap_verify (dlcoalesce, Debug > Profiling and Memory): the light texture read back and compared texel
// by texel with the atlas copy the uploads send from (the batched uploads). Whatever way the
// uploads were cut (bands, merged blocks, coalesced), the texture must equal the copy.
void verify_f()
{
    sendPending(); // (the copy is ahead of the texture until then)
    if (!dlTexture || !atlasValid || dlWidth != lightmap_width || dlHeight != lightmap_height ||
        written.atlas.size() != static_cast<za::SizeT>(dlWidth) * static_cast<za::SizeT>(dlHeight))
    {
        Con_Printf(
            "vr_gl_world_dlmap_verify: nothing to compare (no light texture, or no atlas copy: "
            "not active)\n");
        return;
    }
    za::Vector<unsigned>& read = dlightmapScratch.texels;
    read.assign(written.atlas.size(), 0u);
    bindLightmap();
    VR_GLGetTexImage(GL_TEXTURE_2D, 0, GL_RGBA, GL_UNSIGNED_INT_2_10_10_10_REV, read.data());
    long long differ = 0;
    za::SizeT first  = 0;
    for (za::SizeT i = 0; i < read.size(); i++)
    {
        if (read[i] != written.atlas[i])
        {
            first = differ == 0 ? i : first;
            differ++;
        }
    }
    if (differ == 0)
    {
        Con_Printf("vr_gl_world_dlmap_verify: same (%dx%d texels, coalesce %g)\n",
                   dlWidth,
                   dlHeight,
                   vr_gl_world_dlmap_coalesce.value);
        return;
    }
    Con_Printf("vr_gl_world_dlmap_verify: %lld texels differ (first at %d %d: texture %08x, copy %08x; coalesce %g)\n",
               differ,
               static_cast<int>(first % static_cast<za::SizeT>(dlWidth)),
               static_cast<int>(first / static_cast<za::SizeT>(dlWidth)),
               read[first],
               written.atlas[first],
               vr_gl_world_dlmap_coalesce.value);
}
} // namespace

void registerCommands()
{
    Cmd_AddCommand("vr_gl_world_dlmap_info", info_f);
    Cmd_AddCommand("vr_gl_world_dlmap_probe", probe_f);
    Cmd_AddCommand("vr_gl_world_dlmap_verify", verify_f);
    Cmd_AddCommand("vr_gl_world_dlmap_views", views_f);
    Cmd_AddCommand("vr_gl_world_dlmap_testlight", testLight_f);
}

} // namespace qvr::dlightmap

extern "C" unsigned VR_DlightmapTexture(void)
{
    return qvr::dlightmap::frameActive ? qvr::dlightmap::dlTexture : 0u;
}
