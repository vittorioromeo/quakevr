// vr_gfx_gl.cpp -- vr_gfx.hpp on the renderer's core (vk/qvk.h): what the module draws (triangles, particles, tubes,
// bent meshes) into the pass that is open, the canvases that the engine's 2D functions (Draw_*, glcanvas) are pointed
// at, and its textures. Every draw carries its whole state and its program's whole block; nothing is left set after it.

#include "vr_glutil.hpp"
#include "vr_gfx.hpp"

#include "console.h"
#include "draw.h"
#include "gl_texmgr.h"
#include "glquake.h"
#include "q_version.h"
#include "r_passes.h"
#include "screen.h"
#include "sys.h"
#include "vid.h"
#include "wad.h"

#include "cvars/vr_cvars_debug.hpp"
#include "cvars/vr_cvars_misc_n.hpp"
#include "cvars/vr_cvars_particle.hpp"
#include "qvk_programs.h"
#include "vr_alloccount.h"
#include "vr_api_client.h"
#include "vr_api_fs.h"
#include "vr_api_render.h"
#include "vr_device.hpp"
#include "vr_diskcache.hpp"
#include "vr_engine_draw.hpp"
#include "vr_engine_render.hpp"
#include "vr_flatplay.hpp"
#include "vr_fontstyle.hpp"
#include "vr_name_hash.hpp"
#include "vr_particles.hpp"
#include "vr_retro.hpp"

#include <glm/mat4x4.hpp>
#include <glm/matrix.hpp>
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>

#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/Memcmp.hpp"
#include "Zancle/Base/Memcpy.hpp"
#include "Zancle/Base/Memset.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strlen.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Pow.hpp"
#include "Zancle/String/String.hpp"
#include "Zancle/String/StringView.hpp"
#include "Zancle/Vocabulary/Span.hpp"

namespace qvr::gfx
{
namespace
{

// ----------------------------------------------------------------------------------------------------------------
// The open pass, and the view it draws.

struct Open
{
    qvk_cmd*        c{nullptr};
    const r_view_t* view{nullptr}; // null: no view's (a canvas)
};

// A canvas's pass, from its beginning to its end.
struct CanvasPass
{
    bool       active{false};
    qvk_cmd*   c{nullptr};
    qvk_stream stream{QVK_WINDOW};
    qvk_image  mipmapped{};  // its image, if its mipmaps are to be made again
    za::U64    refusedIn{0}; // the frame in which its pass couldn't begin
};

struct Canvases
{
    CanvasPass drawn2D; // begin2D() to end2D()
    glcanvas_t before{};
    CanvasPass panel; // beginCanvas() to endCanvas()
};
mem::Device<Canvases> canvases;

int drawsOutside = 0; // seat-shared: draws made with no pass open, so far

// Where a draw goes. None: nothing is drawn; said the first time, then now and then, not each frame.
[[nodiscard]] Open openPass(const char* what)
{
    const auto refused = [](const CanvasPass& p) { return p.refusedIn && p.refusedIn == qvk_frame_number(); };
    if (refused(canvases.drawn2D) || refused(canvases.panel))
    {
        return {}; // (a canvas whose pass couldn't begin, said then: not into the pass around it)
    }
    Open open;
    open.c = R_OpenPass(&open.view);
    if (!open.c && drawsOutside++ % 100000 == 0)
    {
        Con_Warning("gfx: %s drawn with no pass open: not drawn (%d such draws so far)\n", what, drawsOutside);
    }
    return open;
}

// The first eye's clip space to the second's, kept while the two eyes' matrices stay the same (every draw of a view).
struct EyeToEye
{
    float      viewproj[2][16]{};
    glm::dmat4 matrix{1.0};
};
mem::Device<EyeToEye> eyeToEye;

[[nodiscard]] glm::dmat4 toDouble(const float (&m)[16])
{
    glm::dmat4 out;
    for (int i = 0; i < 16; i++)
    {
        out[i / 4][i % 4] = static_cast<double>(m[i]);
    }
    return out;
}

// A draw's transform for each eye. `mvp` is the first one's; the second's is viewproj[1] * inverse(viewproj[0]) * mvp, in
// doubles (in floats what lies on a wall would flicker against it), or viewproj[1] itself for what is in world space.
void setMvps(float (&mvps)[2][16], const glm::mat4& mvp, bool clipSpace, const r_view_t* view)
{
    static_assert(sizeof(glm::mat4) == sizeof(mvps[0]));
    ZA_MEMCPY(mvps[0], &mvp[0][0], sizeof(mvps[0]));
    if (!view || view->eyes != 2 || clipSpace)
    {
        ZA_MEMCPY(mvps[1], &mvp[0][0], sizeof(mvps[1])); // (never read with one eye)
        return;
    }
    if (ZA_MEMCMP(mvps[0], view->viewproj[0], sizeof(mvps[0])) == 0)
    {
        ZA_MEMCPY(mvps[1], view->viewproj[1], sizeof(mvps[1]));
        return;
    }
    if (ZA_MEMCMP(eyeToEye.viewproj, view->viewproj, sizeof(eyeToEye.viewproj)) != 0)
    {
        ZA_MEMCPY(eyeToEye.viewproj, view->viewproj, sizeof(eyeToEye.viewproj));
        eyeToEye.matrix = toDouble(view->viewproj[1]) * glm::inverse(toDouble(view->viewproj[0]));
    }
    const glm::mat4 second{eyeToEye.matrix * glm::dmat4{mvp}};
    ZA_MEMCPY(mvps[1], &second[0][0], sizeof(mvps[1]));
}

void setEyes(float (&eyes)[2][4], const r_view_t* view)
{
    for (int e = 0; e < 2; e++)
    {
        const float* const from = view ? view->origin[view->eyes == 2 ? e : 0] : r_refdef.vieworg;
        ZA_MEMCPY(eyes[e], from, sizeof(float) * 3);
    }
}

template <za::SizeT N>
void store3(float (&out)[N], const glm::vec3& v)
{
    out[0] = v.x;
    out[1] = v.y;
    out[2] = v.z;
}

void store4(float (&out)[4], const glm::vec4& v)
{
    ZA_MEMCPY(out, &v[0], sizeof(out));
}

// Flatscreen play's model FOV (gfx/flatfov.glsl); outside it the block's zeros: off.
template <typename Block>
void setFlatFov(Block& b, bool on)
{
    if (!flatplay::active())
    {
        return;
    }
    const flatplay::ModelFov f = flatplay::modelFov();
    store3(b.FlatFovEye, f.eye);
    store3(b.FlatFovAxis, f.axis);
    store3(b.FlatFovNumbers, {on ? f.numbers.x : 0.f, f.numbers.y, f.numbers.z});
}

// The scene's distances that a draw names itself in place of the open view's, until the end of the scope.
class OwnDistances
{
public:
    OwnDistances(const Open& open, Texture distances)
    {
        if (!distances || (open.view && open.view->set.image[QVK_VI_DISTANCES] == distances))
        {
            return;
        }
        m_open                      = open;
        qvk_view own                = open.view ? open.view->set : qvk_view{};
        own.image[QVK_VI_DISTANCES] = distances;
        qvk_set_view(open.c, &own);
    }
    ~OwnDistances()
    {
        if (m_open.c)
        {
            const qvk_view none{};
            qvk_set_view(m_open.c, m_open.view ? &m_open.view->set : &none);
        }
    }
    OwnDistances(const OwnDistances&)            = delete;
    OwnDistances& operator=(const OwnDistances&) = delete;

private:
    Open m_open;
};

// Retro textures' palettes are in the view's own block: without it they are drawn as they are.
[[nodiscard]] bool retroIn(const r_view_t* view, int set)
{
    return set > 0 && view && view->set.block[QVK_VB_RETRO].size > 0;
}

// ----------------------------------------------------------------------------------------------------------------
// Triangles.

static_assert(sizeof(Vertex) == 40); // (QVK_V_GFX)
static_assert(static_cast<int>(Shade::Screen) == QVK_VR_TRIANGLES_MODE_SCREEN &&
              static_cast<int>(Shade::Hologram) == QVK_VR_TRIANGLES_MODE_HOLOGRAM);

[[nodiscard]] qvk_blend blendOf(Blend blend)
{
    switch (blend)
    {
        case Blend::Opaque:
            return QVK_BLEND_NONE;
        case Blend::Alpha:
            return QVK_BLEND_ALPHA;
        case Blend::Premultiplied:
            return QVK_BLEND_PREMUL;
        case Blend::Modulate:
            return QVK_BLEND_MOD;
        case Blend::Additive:
            return QVK_BLEND_ALPHA_ADD;
    }
    return QVK_BLEND_NONE;
}

[[nodiscard]] qvk_state stateOf(int program, qvk_vertex vertex, qvk_blend blend, qvk_cull cull, qvk_ztest z, int flags = 0)
{
    qvk_state s{};
    s.program  = static_cast<uint16_t>(program);
    s.vertex   = static_cast<uint8_t>(vertex);
    s.blend    = static_cast<uint8_t>(blend);
    s.cull     = static_cast<uint8_t>(cull);
    s.z        = static_cast<uint8_t>(z);
    s.topology = QVK_TRIANGLES;
    s.flags    = static_cast<uint16_t>(flags);
    return s;
}

template <typename Block>
[[nodiscard]] qvk_draw_desc drawOf(const qvk_state& state, const Block& block, za::SizeT count)
{
    return {.state = &state, .block = &block, .blocksize = sizeof(Block), .count = static_cast<uint32_t>(count)};
}

// State::once: the bands of Shade::SoftEdge's falloff drawn one after another, the strongest first.
constexpr int onceBands = 4;

// Each pixel drawn by one of the vertices' fragments only (QVK_ST_ONCE: the first), then the marks cleared by the same
// vertices again: the same fragments, the same depth test, nothing else drawn.
void drawOnce(const Open& open, qvk_draw_desc d, qvk_state s, qvk_block_vr_triangles& b, bool softEdge)
{
    const int bands = softEdge ? onceBands : 1;
    d.state         = &s;
    d.block         = &b;
    s.stencil       = QVK_ST_ONCE;
    for (int i = 0; i < bands; i++)
    {
        if (bands > 1)
        {
            b.Band[0] = i + 1 < bands ? 1.f - static_cast<float>(i + 1) / static_cast<float>(bands) : -1.f;
            b.Band[1] = i == 0 ? 2.f : 1.f - static_cast<float>(i) / static_cast<float>(bands);
        }
        qvk_draw(open.c, &d);
    }
    b.Band[0] = -1.f;
    b.Band[1] = 2.f;
    s.stencil = QVK_ST_ONCE_CLEAR;
    s.flags   = QVK_NO_COLOR;
    qvk_draw(open.c, &d);
}

// After a draw with State::prevFromNow: its vertices again, writing their own motion where they were drawn (the same
// depth, pulled a little towards the eye so the second program's rounding never loses a pixel).
template <class Block>
void drawOwnMotion(const Open&          open,
                   const qvk_draw_desc& geometry,
                   const State&         state,
                   const Block&         drawn,
                   const glm::mat4*     model = nullptr)
{
    if (!state.prevFromNow || !ownMotionWritten(state))
    {
        return;
    }
    qvk_block_vr_triangles_motion b{};
    ZA_MEMCPY(b.Mvps, drawn.Mvps, sizeof(b.Mvps));
    ZA_MEMCPY(b.PrevFromNow, &(*state.prevFromNow)[0][0], sizeof(b.PrevFromNow));
    if (model)
    {
        ZA_MEMCPY(b.Model, &(*model)[0][0], sizeof(b.Model));
    }
    // (QVK_MOTION alone: the shader writes no colour 0; with QVK_NO_COLOR nothing at all would be written)
    const qvk_state s = stateOf(QVK_VR_TRIANGLES_MOTION, QVK_V_GFX, QVK_BLEND_NONE, QVK_CULL_NONE, QVK_Z_TEST, QVK_MOTION);
    qvk_draw_desc d = geometry;
    d.state         = &s;
    d.block         = &b;
    d.blocksize     = sizeof(b);
    // The fragment shader records its biased depth. The D24 projection clamps the
    // near plane to one unit (vr_stereo.cpp), increasing depth slopes by the same
    // ratio. Undo that increase here so SpaceWarp still recognises the surface.
    // Even four constant D24 steps alone would exceed its depth tolerance.
    const bool fixedDepth = R_DepthFormat() == QVK_D24_S8;
    d.offset              = fixedDepth ? 0.f : -4.f;
    d.slope               = fixedDepth ? -za::clamp(vr_nearclip.value, 0.02f, 1.f) : -1.f;
    qvk_draw(open.c, &d);
}

void drawVertices(const Open&      open,
                  qvk_range        vertices,
                  za::SizeT        count,
                  const glm::mat4& mvp,
                  const State&     state,
                  Texture          texture,
                  qvk_range        indices = {})
{
    const bool blended = state.blend != Blend::Opaque && !state.depthWrite;
    const bool retro   = state.shade == Shade::Texture && retroIn(open.view, state.retro);

    qvk_block_vr_triangles b{};
    setMvps(b.Mvps, mvp, state.clipSpace, open.view);
    setEyes(b.Eyes, open.view);
    setFlatFov(b, state.flatModelFov);
    b.Band[0] = -1.f; // (every falloff: State::once's bands narrow it)
    b.Band[1] = 2.f;
    if (state.shade == Shade::Screen || state.shade == Shade::Hologram)
    {
        store4(b.Params, state.params);
        store3(b.Size, state.screen);
        b.TrueColor = state.trueColor ? 1.f : 0.f;
    }
    if (state.shade == Shade::Screen)
    {
        store4(b.Frame, state.frame);
        store4(b.Glass, state.glass);
        b.Taper    = state.taper;
        b.InkAlpha = state.inkAlpha;
        b.LodBias  = state.lodBias;
    }
    b.SoftOn   = state.sceneDistances ? 1 : 0;
    b.RetroSet = retro ? state.retro : 0;
    b.Tex_     = texture;

    const qvk_ztest z = !state.depthTest ? QVK_Z_OFF : state.depthWrite ? QVK_Z_WRITE : QVK_Z_TEST;
    const qvk_state s = stateOf(QVK_VR_TRIANGLES_AT(static_cast<int>(state.shade), blended ? 1 : 0, retro ? 1 : 0),
                                QVK_V_GFX,
                                blendOf(state.blend),
                                QVK_CULL_NONE,
                                z,
                                state.mask);
    qvk_draw_desc   d = drawOf(s, b, count);
    d.vertices[0]     = vertices;
    d.indices         = indices;
    d.indexbytes      = indices.size ? 2 : 0;

    const OwnDistances own{open, state.sceneDistances};
    if (state.once)
    {
        drawOnce(open, d, s, b, state.shade == Shade::SoftEdge);
    }
    else
    {
        qvk_draw(open.c, &d);
    }
    drawOwnMotion(open, d, state, b);
}

// ----------------------------------------------------------------------------------------------------------------
// Uploads.

// New contents for a buffer kept over frames. Written in place, before this frame's passes; into a new buffer when it
// is too small, or when this frame has draws of the old contents (`usedIn`: they keep the old one).
void put(const char* name, qvk_buffer& buffer, za::SizeT& capacity, za::U64& usedIn, const void* data, za::SizeT bytes)
{
    if (bytes > capacity || (buffer.id && usedIn == qvk_frame_number()))
    {
        qvk_buffer_destroy(&buffer);
        capacity = bytes > capacity ? bytes + bytes / 2 : capacity; // room to grow
        buffer   = qvk_buffer_create(name, static_cast<uint32_t>(capacity), nullptr);
        usedIn   = 0;
    }
    qvk_buffer_write(buffer, 0, data, static_cast<uint32_t>(bytes));
}

[[nodiscard]] unsigned frameSerial()
{
    return static_cast<unsigned>(qvk_frame_number());
}

// A batch drawn from an upload of an earlier frame: the upload space is the frame's own (two frames later it holds
// other data, drawn as garbage; a once-a-frame cache keyed by host_framecount, drawn again by a frame of
// SCR_ModalMessage's, did). Not drawn, and said once a frame.
unsigned staleUploadPrinted = 0;

[[nodiscard]] bool staleUpload(const char* what, unsigned serial)
{
    const unsigned now = frameSerial();
    if (serial == now)
    {
        return false;
    }
    if (staleUploadPrinted != now)
    {
        staleUploadPrinted = now;
        Con_Printf("glstate: %s of an earlier frame's upload not drawn (frame %u, now %u)\n", what, serial, now);
    }
    return true;
}

} // namespace

bool ownMotionWritten(const State& state)
{
    const r_view_t* view = nullptr;
    return state.blend == Blend::Opaque && state.depthWrite && !flatplay::active() && R_OpenPass(&view) && view &&
           view->motion.id && view->set.block[QVK_VB_TEMPORAL].size > 0;
}

void draw(za::Span<const Vertex> triangles, const glm::mat4& mvp, const State& state, Texture texture)
{
    if (triangles.empty())
    {
        return;
    }
    if (const Open open = openPass("triangles"); open.c)
    {
        const qvk_range vertices = qvk_upload(triangles.data(), static_cast<uint32_t>(triangles.sizeBytes()));
        drawVertices(open, vertices, triangles.size(), mvp, state, texture);
    }
}

// A large display can need more quads than the shared 16-bit index buffer holds.
template <class Draw>
static void quadBatches(qvk_range vertices, za::SizeT count, const Draw& draw)
{
    const qvk_range indices = R_QuadIndices();
    const za::SizeT limit   = indices.size / (6 * sizeof(za::U16));
    if (!limit || count % 4)
    {
        Sys_Error("Invalid quad batch");
    }
    while (count != 0)
    {
        const za::SizeT n = za::min(limit, count / 4);
        vertices.size     = static_cast<uint32_t>(4 * n * sizeof(Vertex));
        draw(vertices, indices, 6 * n);
        vertices.ofs += vertices.size;
        count -= 4 * n;
    }
}

void drawQuads(za::Span<const Vertex> quads, const glm::mat4& mvp, const State& state)
{
    if (quads.empty())
    {
        return;
    }
    if (const Open open = openPass("quads"); open.c)
    {
        const qvk_range range = qvk_upload(quads.data(), static_cast<uint32_t>(quads.sizeBytes()));
        quadBatches(range, quads.size(), [&](qvk_range vertices, qvk_range indices, za::SizeT count) {
            drawVertices(open, vertices, count, mvp, state, 0, indices);
        });
    }
}

void drawBezel(QuadUpload&            cache,
               za::Span<const Vertex> mesh,
               const glm::mat4&       mvp,
               const glm::mat4&       model,
               const glm::vec3&       light,
               const State&           state)
{
    const Open open = openPass("bezel");
    if (!open.c || mesh.empty())
        return;

    if (!cache.vertices.size || cache.frame != frameSerial())
    {
        cache.vertices = qvk_upload(mesh.data(), static_cast<uint32_t>(mesh.sizeBytes()));
        cache.frame    = frameSerial();
    }
    qvk_block_vr_bezel b{};
    setMvps(b.Mvps, mvp, false, open.view);
    setFlatFov(b, state.flatModelFov);
    ZA_MEMCPY(b.Model, &model[0][0], sizeof(b.Model));
    store3(b.Light, light);
    b.Band[0]         = -1.f;
    b.Band[1]         = 2.f;
    const qvk_state s = stateOf(QVK_VR_BEZEL, QVK_V_GFX, QVK_BLEND_NONE, QVK_CULL_NONE, QVK_Z_WRITE);
    quadBatches(cache.vertices,
                mesh.size(),
                [&](qvk_range vertices, qvk_range indices, za::SizeT count)
    {
        qvk_draw_desc d = drawOf(s, b, count);
        d.vertices[0]   = vertices;
        d.indices       = indices;
        d.indexbytes    = sizeof(za::U16);
        qvk_draw(open.c, &d);
        drawOwnMotion(open, d, state, b, &model);
    });
}

SoftLine* beginSoftLines(qvk_range& range, za::U32 count)
{
    static_assert(sizeof(SoftLine) == 64);
    if (count > UINT32_MAX / sizeof(SoftLine))
    {
        Sys_Error("Too many lines for one upload (%u)", count);
    }
    range = qvk_upload(nullptr, count * sizeof(SoftLine));
    return static_cast<SoftLine*>(qvk_ptr(range));
}

void drawSoftLines(qvk_range lines, const glm::vec3& eye, bool depthTest, bool additive)
{
    if (lines.size == 0)
    {
        return;
    }
    if (const Open open = openPass("lines"); open.c)
    {
        qvk_block_vr_lines block{};
        setMvps(block.Mvps, sceneViewProjection(), false, open.view);
        setFlatFov(block, true);
        store4(block.Params, glm::vec4{eye, 0.f});
        block.Band[0] = -1.f;
        block.Band[1] = 2.f;

        qvk_state state = stateOf(QVK_VR_LINES,
                                  QVK_V_NONE,
                                  additive ? QVK_BLEND_PREMUL : QVK_BLEND_ALPHA,
                                  QVK_CULL_NONE,
                                  depthTest ? QVK_Z_TEST : QVK_Z_OFF);
        state.topology  = QVK_TRIANGLE_STRIP;
        const qvk_bind records{0, lines};
        qvk_draw_desc  d = drawOf(state, block, 4);
        d.storage        = &records;
        d.numstorage     = 1;
        d.instances      = lines.size / sizeof(SoftLine);
        qvk_draw(open.c, &d);
    }
}

void upload(StaticTriangles& t, za::Span<const Vertex> triangles)
{
    t.count = triangles.size();
    t.uploads++;
    if (!triangles.empty())
    {
        put("vr static triangles", t.buffer, t.capacity, t.drawnIn, triangles.data(), triangles.sizeBytes());
    }
}

void draw(const StaticTriangles& t, const glm::mat4& mvp, const State& state, Texture texture)
{
    if (!t.buffer.id || t.count == 0)
    {
        return;
    }
    if (const Open open = openPass("static triangles"); open.c)
    {
        t.drawnIn = qvk_frame_number();
        drawVertices(open, {t.buffer, 0, static_cast<uint32_t>(t.count * sizeof(Vertex))}, t.count, mvp, state, texture);
    }
}

void upload(StorageBuffer& b, const void* data, za::SizeT bytes)
{
    b.size = bytes;
    if (bytes > 0)
    {
        put("vr storage", b.buffer, b.capacity, b.readIn, data, bytes);
    }
}

void uploadExact(StorageBuffer& b, const void* data, za::SizeT bytes)
{
    if (b.capacity != bytes)
    {
        destroy(b);
        if (bytes > 0)
        {
            b.buffer   = qvk_buffer_create("vr storage", static_cast<uint32_t>(bytes), nullptr);
            b.capacity = bytes;
        }
    }
    upload(b, data, bytes);
}

void destroy(StorageBuffer& b)
{
    qvk_buffer_destroy(&b.buffer);
    b = {};
}

void update(StorageBuffer& b, const void* contents, za::SizeT offset, za::SizeT bytes)
{
    if (!b.buffer.id || bytes == 0 || offset + bytes > b.size)
    {
        return;
    }
    if (b.readIn == qvk_frame_number())
    {
        put("vr storage", b.buffer, b.capacity, b.readIn, contents, b.size); // (draws of this frame read the old contents)
        return;
    }
    qvk_buffer_write(b.buffer,
                     static_cast<uint32_t>(offset),
                     static_cast<const unsigned char*>(contents) + offset,
                     static_cast<uint32_t>(bytes));
}

qvk_range range(const StorageBuffer& b)
{
    if (!b.buffer.id || b.size == 0)
    {
        return {};
    }
    b.readIn = qvk_frame_number();
    return {b.buffer, 0, static_cast<uint32_t>(b.size)};
}

// ----------------------------------------------------------------------------------------------------------------
// Particles.

namespace
{

// Cache the common particle target sizes independently for each pass.
constexpr int particleTargetCount = 4; // eyes, portals and window tiles can need different shapes in one frame
struct ParticleTargets
{
    qvk_image image[particleTargetCount]{};
    za::U64   used[particleTargetCount]{}; // the frame each was last drawn in
    int       next{0};
    int       made{0}; // so far (made again each frame, they would thrash)
};

struct ParticleState
{
    glm::vec4       support[16]{};
    glm::vec2       atlasSize{1.f};
    qvk_buffer      waste{};             // vr_debug_particle_waste's counts, made on its first draw
    bool            wasteCounted{false}; // drawn into since the last readParticleWaste
    ParticleTargets half, under;
    // What prepareParticlesUnder drew last: for this view, in this frame.
    const r_view_t* underView{nullptr};
    za::U64         underFrame{0};
    qvk_image       underImage{};
};
mem::Device<ParticleState> particle;

constexpr float halfDepthTolerance = 0.1f; // a texel is at a pixel's distance within this much of it (and 8 units) of the nearest
constexpr za::U8 underMark = 0x7c; // the reverse-order marks: these bits of the stencil, clear before and after

[[nodiscard]] qvk_image targetFor(ParticleTargets& t, const char* name, int width, int height, int layers)
{
    const auto frame = qvk_frame_number();
    int        empty = -1, oldest = t.next;
    for (int n = 0; n < particleTargetCount; n++)
    {
        const int       k = (t.next + n) % particleTargetCount;
        const qvk_image i = t.image[k];
        if (!i.id)
        {
            empty = k;
            continue;
        }
        const qvk_image_desc* const is = qvk_image_info(i);
        if (is->width == width && is->height == height && is->layers == layers)
        {
            t.used[k] = frame;
            return i;
        }
        if (!t.image[oldest].id || t.used[k] < t.used[oldest])
        {
            oldest = k;
        }
    }
    // Recycle a stale shape on resize before growing the cache.
    const int  slot = empty >= 0 && (!t.image[oldest].id || t.used[oldest] == frame) ? empty : oldest;
    qvk_image& i    = t.image[slot];
    t.used[slot]    = frame;
    t.next          = (slot + 1) % particleTargetCount;
    t.made++;
    qvk_image_destroy(&i);
    const qvk_image_desc desc{.name   = name,
                              .format = QVK_RGBA16F,
                              .kind   = QVK_2D_ARRAY,
                              .width  = width,
                              .height = height,
                              .layers = layers,
                              .use    = QVK_DRAWN | QVK_COPIED};
    i = qvk_image_create(&desc);
    return i;
}

struct ParticleDraw
{
    bool          pull, depthTest, soft, half;
    int           retro;
    Texture       texture;
    ParticlePass  pass;
    ParticleSplit split;
};

// With MSAA the particles are shaded once a pixel, not once a sample (vid_fsaamode 1): their textures are soft, and
// their edges are their alpha. (Without it the flag would only make another pipeline of the same.)
[[nodiscard]] int oncePerPixel(const r_view_t* view)
{
    return view && view->samples > 1 ? QVK_NOT_PER_SAMPLE : 0;
}

// A particle draw's program and block, for `view` (null: none), in a target whose drawn part is `width` x `height`.
struct ParticleSetup
{
    qvk_block_vr_particles block;
    qvk_state              state;
    qvk_bind               storage[2];
    uint32_t               storages;
};

[[nodiscard]] ParticleSetup setUpParticles(const r_view_t* view, const ParticleBatch& batch, const ParticleDraw& p, int width, int height)
{
    ParticleSetup out{};
    // Retro textures: the centre's nearest texel, or the general fast form. Trimmed to what a sprite shows of its cell,
    // which the general one can't be.
    const bool retro   = retroIn(view, p.retro);
    const int  form    = !retro                               ? QVK_VR_PARTICLES_PARTICLE_FORM_MODERN
                         : retro::particleCentreNear(p.retro) ? QVK_VR_PARTICLES_PARTICLE_FORM_NEAR
                                                              : QVK_VR_PARTICLES_PARTICLE_FORM_FAST;
    const bool trimmed = vr_particle_trim.value != 0.f && batch.trim && form != QVK_VR_PARTICLES_PARTICLE_FORM_FAST;
    const bool waste   = vr_debug_particle_waste.value != 0.f;

    qvk_block_vr_particles& b = out.block;
    setMvps(b.Mvps, sceneViewProjection(), false, view);
    setEyes(b.Eyes, view);
    setFlatFov(b, true); // (by distance: near the eye they are the guns')
    glm::vec3 eye, right, up;
    sceneCamera(eye, right, up);
    store3(b.Right, right);
    store3(b.Up, up);
    b.SoftOn      = p.soft ? 1 : 0;
    b.Pull        = p.pull ? 1 : 0;
    b.Pass        = static_cast<int>(p.pass);
    b.PixelScale  = p.split.pixelScale;
    b.LargePixels = p.split.largePixels;
    b.ViewSize[0] = p.split.viewWidth;
    b.ViewSize[1] = p.split.viewHeight;
    b.RetroSet    = retro ? p.retro : 0;
    b.MinBlocks   = retro ? za::clamp(vr_particle_retro_min_blocks.value, 0.f, 64.f) : 0.f;
    b.Tex_        = p.texture;

    // Near the eye: faded from vr_particle_near_fade cm to vr_particle_near_cull, none nearer; vr_particle_max_screen.
    const auto [cull, fade] = particles::nearLimits();
    store3(b.NearFade, {fade, cull, za::clamp(vr_particle_max_screen.value, 0.f, 4.f)});
    const particles::Flicker flicker = particles::flicker();
    b.Flicker[0]                     = flicker.clock;
    b.Flicker[1]                     = flicker.depth;

    // The teleporters shown in this view: what is behind one, through its aperture, is hidden (the fragment shader).
    VR_PortalFrameData(b.PortalPlanes, b.PortalLo, b.PortalHi);
    while (b.PortalCount < 8 && b.PortalLo[b.PortalCount][3] > 0.f)
    {
        ++b.PortalCount;
    }
    if (trimmed)
    {
        store4(b.TrimView,
               {static_cast<float>(width), static_cast<float>(height), particle.atlasSize.x, particle.atlasSize.y});
        const float block = retro ? retro::particleTrimBlock(p.retro) : 0.f;
        b.Trim[0]         = block >= 0.f ? 1.f : 0.f;
        b.Trim[1]         = block;
        static_assert(sizeof(particle.support) == sizeof(b.Support));
        ZA_MEMCPY(b.Support, particle.support, sizeof(b.Support));
    }
    out.storage[0] = {0, batch.range};
    out.storages   = 1;
    if (waste)
    {
        if (!particle.waste.id)
        {
            constexpr za::U32 zero[particleWasteSlots * 3]{};
            particle.waste = qvk_buffer_create("vr particle waste", sizeof(zero), zero);
        }
        b.WasteBig            = za::max(0.f, vr_debug_particle_waste_big.value);
        b.WasteFaint          = za::max(0.f, vr_debug_particle_waste_alpha.value);
        out.storage[1]        = {13, qvk_all(particle.waste)};
        out.storages          = 2;
        particle.wasteCounted = true;
    }
    out.state = stateOf(QVK_VR_PARTICLES_AT(form, p.half ? 1 : 0, trimmed ? 1 : 0, waste ? 1 : 0),
                        QVK_V_NONE,
                        QVK_BLEND_PREMUL,
                        QVK_CULL_NONE,
                        p.depthTest ? QVK_Z_TEST : QVK_Z_OFF,
                        oncePerPixel(view));
    return out;
}

[[nodiscard]] qvk_draw_desc drawOf(const ParticleSetup& p, za::SizeT particles, za::SizeT first = 0)
{
    qvk_draw_desc d = drawOf(p.state, p.block, particles * 6);
    d.first         = static_cast<uint32_t>(first * 6);
    d.storage       = p.storage;
    d.numstorage    = p.storages;
    return d;
}

[[nodiscard]] qvk_tex arrayOf(qvk_image image, qvk_sampler sampler, qvk_aspect aspect = QVK_ASPECT_ALL)
{
    const qvk_view_of all{.aspect = aspect};
    return qvk_sample_part(image, sampler, &all);
}

// The reverse-order particles' colour and the view's depth, tested alone: the batches' pass. Without colour: the marks'.
[[nodiscard]] Open beginUnder(const r_view_t& v, qvk_image colour, qvk_load load)
{
    qvk_pass pass{};
    pass.name           = colour.id ? "particles (reverse order)" : "particles (reverse order, marks)";
    pass.color[0].image = colour;
    pass.color[0].load  = load;
    pass.depth.image    = v.zbuffer;
    pass.depth_readonly = true;
    pass.views          = static_cast<uint8_t>(v.eyes);
    pass.area           = v.area;
    if (colour.id)
    {
        pass.rate = v.rate; // (its pixels are the scene's: shaded as the scene would shade them. The marks: a mark a pixel)
    }
    const Open open{R_BeginPass(v.stream, &pass, 1, &v), &v};
    if (open.c)
    {
        qvk_set_view(open.c, &v.set);
    }
    return open;
}

// The pixels at least as opaque as `opaque` marked, or every pixel's marks cleared.
bool markOpaque(const r_view_t& v, qvk_image colour, float opaque, qvk_stencil how)
{
    const Open open = beginUnder(v, {}, QVK_LOAD);
    if (!open.c)
    {
        return false;
    }
    const qvk_block_vr_particles_under_mark b{opaque, arrayOf(colour, QVK_NEAREST)};
    qvk_state s = stateOf(QVK_VR_PARTICLES_UNDER_MARK, QVK_V_NONE, QVK_BLEND_NONE, QVK_CULL_NONE, QVK_Z_OFF, QVK_NO_COLOR);
    s.stencil       = static_cast<uint8_t>(how);
    qvk_draw_desc d = drawOf(s, b, 3);
    d.stencilref    = underMark;
    qvk_draw(open.c, &d);
    R_EndPass(open.c);
    return true;
}

} // namespace

void particleSupportBounds(za::Span<const glm::vec4> bounds, int width, int height)
{
    particle.atlasSize = {static_cast<float>(width), static_cast<float>(height)};
    for (za::SizeT i = 0; i < bounds.size() && i < 16; i++)
        particle.support[i] = bounds[i];
}

ParticleInstance* beginParticles(qvk_range& range, const ParticleCells& cells, za::SizeT count)
{
    range       = qvk_upload(nullptr, particleBytes(count));
    auto* bytes = static_cast<za::U8*>(qvk_ptr(range));
    ZA_MEMCPY(bytes, &cells, sizeof(cells));
    return reinterpret_cast<ParticleInstance*>(bytes + sizeof(cells));
}

ParticleBatch uploadParticles(za::Span<const ParticleInstance> particles, bool trim, const ParticleCells& cells)
{
    if (particles.empty())
    {
        return {};
    }
    qvk_range range;
    auto*     upload = beginParticles(range, cells, particles.size());
    ZA_MEMCPY(upload, particles.data(), particles.sizeBytes());
    return {range, particles.size(), trim, frameSerial()};
}

bool readParticleWaste(za::Span<za::U32> counts)
{
    constexpr za::U32 zero[particleWasteSlots * 3]{};
    if (!particle.wasteCounted || counts.size() * sizeof(za::U32) < sizeof(zero) ||
        !qvk_read_buffer(qvk_all(particle.waste), counts.data()))
    {
        return false;
    }
    qvk_buffer_write(particle.waste, 0, zero, sizeof(zero));
    particle.wasteCounted = false;
    return true;
}

void drawParticles(const ParticleBatch& batch,
                   bool                 pull,
                   const State&         state,
                   Texture              texture,
                   ParticlePass         pass,
                   const ParticleSplit& split,
                   bool                 reverse)
{
    if (batch.count == 0 || staleUpload("particles", batch.serial))
    {
        return;
    }
    const Open open = openPass("particles");
    if (!open.c)
    {
        return;
    }
    if (reverse && open.view && particle.underView == open.view && particle.underFrame == qvk_frame_number())
    {
        const qvk_block_vr_particles_under b{arrayOf(particle.underImage, QVK_NEAREST)};
        fullscreen(open.c,
                   stateOf(QVK_VR_PARTICLES_UNDER,
                           QVK_V_NONE,
                           QVK_BLEND_PREMUL,
                           QVK_CULL_NONE,
                           QVK_Z_OFF,
                           QVK_FULL_RATE), // (a copy of its pixels)
                   b);
        particle.underView = nullptr;
        return;
    }
    const ParticleDraw p{.pull      = pull,
                         .depthTest = state.depthTest,
                         .soft      = state.sceneDistances != 0,
                         .half      = false,
                         .retro     = state.retro,
                         .texture   = texture,
                         .pass      = pass,
                         .split     = split};
    const ParticleSetup
        setup = setUpParticles(open.view, batch, p, open.view ? open.view->area.w : 0, open.view ? open.view->area.h : 0);
    const OwnDistances  own{open, state.sceneDistances};
    const qvk_draw_desc d = drawOf(setup, batch.count);
    qvk_draw(open.c, &d);
}

bool prepareParticlesUnder(const r_view_t&      view,
                           const ParticleBatch& batch,
                           bool                 pull,
                           const State&         state,
                           Texture              texture,
                           ParticlePass         pass,
                           const ParticleSplit& split)
{
    particle.underView = nullptr;
    if (batch.count == 0 || view.direct || view.samples > 1 || !view.zbuffer.id || staleUpload("particles", batch.serial))
    {
        return false;
    }
    const qvk_image_desc depth = *qvk_image_info(view.zbuffer);
    const qvk_image colour = targetFor(particle.under, "vr particles (reverse order)", depth.width, depth.height, view.eyes);

    Open open = beginUnder(view, colour, QVK_CLEAR); // nothing over them yet
    if (!open.c)
    {
        return false;
    }

    // Batches in reverse order, each blended under what is over it, each skipping the pixels that the ones before made
    // opaque. The first batches are the ones drawn last (on top).
    const ParticleDraw p{.pull      = pull,
                         .depthTest = state.depthTest,
                         .soft      = state.sceneDistances != 0,
                         .half      = false,
                         .retro     = state.retro,
                         .texture   = texture,
                         .pass      = pass,
                         .split     = split};
    ParticleSetup      setup = setUpParticles(&view, batch, p, view.area.w, view.area.h);
    const int          count = static_cast<int>(batch.count);
    setup.state.blend        = QVK_BLEND_UNDER;
    setup.state.stencil      = QVK_ST_UNDER_SKIP;
    setup.block.Reverse      = count;
    const float opaque       = za::clamp(vr_particle_saturate_opacity.value, 0.5f, 1.f);
    // Each batch `growth` times the one before (1: all the same size).
    const float growth = za::clamp(vr_particle_saturate_growth.value, 1.f, 4.f);
    int         left   = za::clamp(static_cast<int>(vr_particle_saturate_batches.value), 1, 64);
    bool        marked = false;
    for (int first = 0, n = 0; first < count && open.c; first += n, --left)
    {
        const float share = left <= 1       ? 1.f
                            : growth <= 1.f ? 1.f / static_cast<float>(left)
                                            : (growth - 1.f) / (za::pow(growth, static_cast<float>(left)) - 1.f);
        n = za::clamp(static_cast<int>(static_cast<float>(count - first) * share + 0.5f), 1, count - first);
        qvk_draw_desc d = drawOf(setup, static_cast<za::SizeT>(n), static_cast<za::SizeT>(first));
        d.stencilref    = underMark;
        qvk_draw(open.c, &d);
        if (first + n < count && opaque < 1.f)
        {
            R_EndPass(open.c);
            marked = markOpaque(view, colour, opaque, QVK_ST_UNDER_MARK);
            open   = marked ? beginUnder(view, colour, QVK_LOAD) : Open{};
        }
    }
    if (!open.c)
    {
        return false;
    }
    R_EndPass(open.c);
    if (marked && view.motion.id) // (the reactive marks are one of these bits; else the view's next clear takes them)
    {
        markOpaque(view, colour, 0.f, QVK_ST_UNDER_CLEAR);
    }
    particle.underView  = &view;
    particle.underFrame = qvk_frame_number();
    particle.underImage = colour;
    return true;
}

bool prepareParticlesHalf(r_view_t&            view,
                          const ParticleBatch& batch,
                          bool                 pull,
                          Texture              texture,
                          const ParticleSplit& split,
                          bool                 soft,
                          int                  retro)
{
    if (batch.count == 0 || view.direct || !view.distances.id || staleUpload("particles", batch.serial))
    {
        return false;
    }
    // Its target: the distances' size (a texel each).
    const qvk_image_desc distances = *qvk_image_info(view.distances);
    const qvk_image image = targetFor(particle.half, "vr particles (half size)", distances.width, distances.height, view.eyes);
    const qvk_rect& a = view.area;
    qvk_pass        pass{};
    pass.name           = "particles (half size)";
    pass.color[0].image = image;
    pass.color[0].load  = QVK_CLEAR;
    pass.views          = static_cast<uint8_t>(view.eyes);
    pass.area           = {a.x / 2, a.y / 2, (a.x + a.w + 1) / 2 - a.x / 2, (a.y + a.h + 1) / 2 - a.y / 2};
    const Open open{R_BeginPass(view.stream, &pass, 1, &view), &view};
    if (!open.c)
    {
        return false;
    }
    qvk_set_view(open.c, &view.set);
    const ParticleDraw  p{.pull      = pull,
                          .depthTest = false, // (the shader's, against the distances)
                          .soft      = soft,
                          .half      = true,
                          .retro     = retro,
                          .texture   = texture,
                          .pass      = ParticlePass::Large,
                          .split     = split};
    const ParticleSetup setup = setUpParticles(&view, batch, p, pass.area.w, pass.area.h);
    const qvk_draw_desc d     = drawOf(setup, batch.count);
    qvk_draw(open.c, &d);
    R_EndPass(open.c);
    view.halfparticles = image;
    return true;
}

bool drawParticlesHalf(bool depthReadable)
{
    const r_view_t* view = nullptr;
    qvk_cmd* const  c    = R_OpenPass(&view);
    if (!c || !view || !view->halfparticles.id)
    {
        return false;
    }
    // The part drawn (its texels from the corner): the whole image but under dynamic resolution (made at its ceiling, a
    // part of it drawn: stereo::ViewSize); its edge read as clamp-to-edge read the whole.
    const qvk_image_desc* const is     = qvk_image_info(view->halfparticles);
    const int                   drawnW = za::min(is->width, (view->area.x + view->area.w + 1) / 2);
    const int                   drawnH = za::min(is->height, (view->area.y + view->area.h + 1) / 2);
    const float                 w = static_cast<float>(is->width), h = static_cast<float>(is->height);
    if (depthReadable && view->samples <= 1 && view->zbuffer.id && view->set.image[QVK_VI_DISTANCES])
    {
        const qvk_block_vr_particles_half_depth b{{r_matproj[0 * 4 + 2], r_matproj[3 * 4 + 2], 1.f, halfDepthTolerance},
                                                  {static_cast<float>(drawnW - 1), static_cast<float>(drawnH - 1)},
                                                  vr_particle_halfres_upsample.value >= 2.f ? 1 : 0,
                                                  arrayOf(view->halfparticles, QVK_NEAREST),
                                                  arrayOf(view->zbuffer, QVK_NEAREST, QVK_ASPECT_DEPTH)};
        fullscreen(c,
                   stateOf(QVK_VR_PARTICLES_HALF_DEPTH, QVK_V_NONE, QVK_BLEND_PREMUL, QVK_CULL_NONE, QVK_Z_OFF, oncePerPixel(view)),
                   b);
        return true;
    }
    const qvk_block_vr_particles_half
        b{{0.5f / w, 0.5f / h, (static_cast<float>(drawnW) - 0.5f) / w, (static_cast<float>(drawnH) - 0.5f) / h},
          {0.5f / w, 0.5f / h},
          arrayOf(view->halfparticles, QVK_LINEAR)};
    fullscreen(c,
               stateOf(QVK_VR_PARTICLES_HALF, QVK_V_NONE, QVK_BLEND_PREMUL, QVK_CULL_NONE, QVK_Z_OFF, oncePerPixel(view)),
               b);
    return true;
}

int halfTargetsMade()
{
    return particle.half.made;
}

int underTargetsMade()
{
    return particle.under.made;
}

void releaseSceneTargets()
{
    for (int i = 0; i < particleTargetCount; i++)
    {
        qvk_image_destroy(&particle.half.image[i]);
        qvk_image_destroy(&particle.under.image[i]);
    }
    particle.underView = nullptr;
}

void trimSceneTargets(unsigned idle)
{
    for (ParticleTargets* const t : {&particle.half, &particle.under})
    {
        for (int i = 0; i < particleTargetCount; i++)
        {
            if (t->image[i].id && t->used[i] + idle < qvk_frame_number())
            {
                qvk_image_destroy(&t->image[i]);
            }
        }
    }
}

// ----------------------------------------------------------------------------------------------------------------
// Tubes and bent meshes.

TubeBatch uploadTube(za::Span<const TubeRing> rings)
{
    if (rings.size() < 2)
    {
        return {};
    }
    return {qvk_upload(rings.data(), static_cast<uint32_t>(rings.sizeBytes())), rings.size(), frameSerial()};
}

void drawTube(const TubeBatch& batch,
              int              sides,
              const glm::vec3& albedo,
              const glm::vec3& key,
              const glm::vec3& rust,
              bool             flat,
              float            alpha,
              int              pattern,
              const TubeBraid* braid)
{
    if (batch.count < 2 || sides < 3 || staleUpload("tube", batch.serial))
    {
        return;
    }
    const Open open = openPass("tube");
    if (!open.c)
    {
        return;
    }
    qvk_block_tube b{};
    setMvps(b.Mvps, sceneViewProjection(), false, open.view);
    setEyes(b.Eyes, open.view);
    setFlatFov(b, true); // (the cords and hoses on him and his guns)
    store3(b.Albedo, albedo);
    store3(b.Rust, rust);
    store3(b.Key, key);
    b.Flat    = flat ? 1 : 0;
    b.Pattern = pattern == 3 && !braid ? 0 : pattern; // (a braid without its numbers: plain)
    b.Sides   = sides;
    b.Alpha   = za::clamp(alpha, 0.f, 1.f);
    if (b.Pattern == 3)
    {
        // (ropetex) the braid's numbers (the fragment's braidShade).
        const float lay = za::max(braid->lay, 0.25f);
        store4(b.Braid,
               {static_cast<float>(za::clamp(braid->strands, 2, 8)),
                braid->parallax ? lay : -lay,
                za::clamp(braid->relief, 0.f, 1.5f),
                za::clamp(braid->colour, 0.f, 2.f)});
    }
    const bool      blended = alpha < 1.f;
    const qvk_state s       = stateOf(QVK_TUBE,
                                      QVK_V_NONE,
                                      blended ? QVK_BLEND_ALPHA : QVK_BLEND_NONE,
                                      QVK_CULL_NONE,
                                      blended ? QVK_Z_TEST : QVK_Z_WRITE);
    const qvk_bind  rings{0, batch.range};
    qvk_draw_desc   d = drawOf(s, b, (batch.count - 1) * static_cast<za::SizeT>(sides) * 6);
    d.storage         = &rings;
    d.numstorage      = 1;
    qvk_draw(open.c, &d);
}

BentBatch uploadBent(za::Span<const glm::vec4> data)
{
    if (data.empty())
    {
        return {};
    }
    return {qvk_upload(data.data(), static_cast<uint32_t>(data.sizeBytes())), data.size(), frameSerial()};
}

void drawBent(const BentBatch& batch, const BentDraw& bent)
{
    if (batch.count == 0 || bent.samples < 2 || bent.meshVertices < 3 || bent.copies < 1 || !bent.skin ||
        staleUpload("bent mesh", batch.serial))
    {
        return;
    }
    const Open open = openPass("bent mesh");
    if (!open.c)
    {
        return;
    }
    qvk_block_bent b{};
    setMvps(b.Mvps, sceneViewProjection(), false, open.view);
    setEyes(b.Eyes, open.view);
    ZA_MEMCPY(b.Fog, r_framedata.fogdata, sizeof(b.Fog));
    store4(b.Counts,
           {static_cast<float>(bent.meshFirst),
            static_cast<float>(bent.meshVertices),
            static_cast<float>(bent.curveFirst),
            static_cast<float>(bent.samples)});
    store3(b.Light, bent.light);
    b.Along[0]      = bent.period;
    b.Along[1]      = bent.scale;
    b.Tone          = r_framedata.scenetone[0] > 0.f ? r_framedata.scenetone[0] : 1.f;
    b.HasFullbright = bent.fullbright ? 1 : 0;
    b.Skin_         = bent.skin;
    b.Fullbright_   = bent.fullbright;

    const qvk_state s = stateOf(QVK_BENT, QVK_V_NONE, QVK_BLEND_NONE, QVK_CULL_BACK, QVK_Z_WRITE);
    const qvk_bind  data{0, batch.range};
    qvk_draw_desc   d = drawOf(s, b, static_cast<za::SizeT>(bent.copies) * static_cast<za::SizeT>(bent.meshVertices));
    d.storage         = &data;
    d.numstorage      = 1;
    qvk_draw(open.c, &d);
}

// (With no pass open, or in one that is no view's: the engine's own of the view being set up, for what is gathered.)
glm::mat4 sceneViewProjection()
{
    const r_view_t* view = nullptr;
    R_OpenPass(&view);
    glm::mat4 viewProj;
    ZA_MEMCPY(&viewProj[0][0], view ? view->viewproj[0] : r_matviewproj, sizeof(viewProj));
    return viewProj;
}

void sceneCamera(glm::vec3& origin, glm::vec3& right, glm::vec3& up)
{
    const r_view_t* view = nullptr;
    R_OpenPass(&view);
    const float* const o = view ? view->middle : r_refdef.vieworg;
    const float* const r = view ? view->axes[1] : vright;
    const float* const u = view ? view->axes[2] : vup;
    origin               = {o[0], o[1], o[2]};
    right                = {r[0], r[1], r[2]};
    up                   = {u[0], u[1], u[2]};
}

// ----------------------------------------------------------------------------------------------------------------
// The 2D functions, and the canvases they draw into.

Texture picTexture(const void* pic, glm::vec4& uv)
{
    float         st[4] = {0.f, 0.f, 1.f, 1.f};
    const Texture t     = pic ? Draw_PicTexnum(static_cast<qpic_t*>(const_cast<void*>(pic)), st) : 0;
    uv                  = {st[0], st[1], st[2], st[3]};
    return t;
}

Texture fontTexture()
{
    gltexture_t* const styled = VR_FontStyle_Chars(char_texture); // (Menu > Fonts: vr_fontstyle.cpp)
    gltexture_t* const font   = styled ? styled : char_texture;
    return font ? font->texnum : 0;
}

// Ironwail's console font atlas: 16 x 16 cells of 10 x 10 texels, each an 8 x 8 glyph with a
// one-texel border; or the restyled one's cell (vr_fontstyle.cpp: bigger round a letter with an outline or shadow).
glm::vec4 fontGlyph(unsigned char c, float* grow)
{
    if (gltexture_t* const styled = VR_FontStyle_Chars(char_texture))
    {
        float s, t, size, g;
        VR_FontStyle_CharCell(styled, c, &s, &t, &size, &g);
        if (grow)
        {
            *grow = g;
        }
        return {s, t, s + size, t + size};
    }
    if (grow)
    {
        *grow = 0.f;
    }
    constexpr float atlas = 160.f;
    const float     u0    = ((c & 15) * 10 + 1) / atlas;
    const float     v0    = ((c >> 4) * 10 + 1) / atlas;
    return {u0, v0, u0 + 8.f / atlas, v0 + 8.f / atlas};
}
namespace
{

void beginPass(CanvasPass& p, const RenderTarget& target, qvk_stream stream, const char* name, qvk_load load)
{
    if (R_OpenPass(nullptr))
    {
        stream = QVK_BEFORE; // (one stream has one pass open: from inside another pass it goes before all of them)
    }
    p.active    = true;
    p.stream    = stream;
    p.mipmapped = target.levels > 1 ? target.image : qvk_image{};
    qvk_pass pass{};
    pass.name           = name;
    pass.color[0].image = target.image;
    pass.color[0].load  = load; // (cleared: to transparent black)
    p.c                 = R_BeginPass(stream, &pass, 1, nullptr);
    p.refusedIn         = p.c ? 0 : qvk_frame_number();
    if (p.c)
    {
        const qvk_view none{};
        qvk_set_view(p.c, &none);
    }
}

// Text boards opt into storage so their odd levels can use the area filter.
// Keep the large even reductions on the blitter, and ordinary canvases on the single mip chain.
void canvasMips(qvk_cmd* c, qvk_image image)
{
    const qvk_image_desc& d = *qvk_image_info(image);
    if (!(d.use & QVK_STORED) || d.format != QVK_RGBA8)
    {
        qvk_mips(c, image, -1);
        return;
    }
    int w = d.width;
    int h = d.height;
    for (int level = 1; level < d.levels; ++level)
    {
        const int dw = za::max(1, w / 2);
        const int dh = za::max(1, h / 2);
        if ((w > 1 && (w & 1)) || (h > 1 && (h & 1)))
        {
            const qvk_bind_image    images[]{{0, image, level - 1}, {1, image, level}};
            const qvk_dispatch_desc reduce{
                .program   = QVK_BOARD_MIP,
                .images    = images,
                .numimages = 2,
                .x         = static_cast<uint32_t>((dw + 7) / 8),
                .y         = static_cast<uint32_t>((dh + 7) / 8),
                .z         = 1,
            };
            qvk_dispatch(c, &reduce);
        }
        else
        {
            qvk_scale(c, image, level, 0, {0, 0, dw, dh}, image, level - 1, 0, {0, 0, w, h}, true);
        }
        w = dw;
        h = dh;
    }
}

void endPass(CanvasPass& p)
{
    R_EndPass(p.c);
    if (p.c && p.mipmapped.id)
    {
        qvk_cmd* const c = qvk_stream_cmd(p.stream);
        VR_ProfileWorkBegin(c, "canvas mips");
        canvasMips(c, p.mipmapped);
        VR_ProfileWorkEnd(c);
    }
    p = {};
}

// By name; looked up by a const char* without making a za::String of it (a transparent hash).
ankerl::unordered_dense::map<za::String, qpic_t*, qza::NameHash, qza::NameEqual> pics;

[[nodiscard]] qpic_t* picNamed(const char* name)
{
    const auto it = pics.find(za::StringView{name});
    if (it != pics.end())
    {
        return it->second;
    }
    qpic_t* p = Draw_PicFromWad(name);
    pics.emplace(name, p);
    return p;
}
} // namespace

void onGameDirChanged()
{
    pics.clear();
}

void begin2D(const RenderTarget& target, int virtualWidth, int virtualHeight, qvk_stream stream)
{
    Draw_Flush();
    beginPass(canvases.drawn2D, target, stream, "vr canvas", QVK_LOAD);
    canvases.before = glcanvas;

    // A canvas of its own: the virtual screen over the whole target, y down.
    glcanvas.type                = CANVAS_INVALID;
    glcanvas.transform.scale[0]  = 2.f / virtualWidth;
    glcanvas.transform.scale[1]  = -2.f / virtualHeight;
    glcanvas.transform.offset[0] = -1.f;
    glcanvas.transform.offset[1] = 1.f;
    Draw_GetTransformBounds(&glcanvas.transform, &glcanvas.left, &glcanvas.top, &glcanvas.right, &glcanvas.bottom);
    glcanvas.blendmode = QVK_BLEND_ALPHA;
    Draw_SetCanvasColor(1.f, 1.f, 1.f, 1.f);
}

void end2D()
{
    if (!canvases.drawn2D.active)
    {
        return;
    }
    Draw_Flush();
    glcanvas = canvases.before;
    endPass(canvases.drawn2D);
}

namespace draw2D
{

// The dry run's signature (beginSignature): on, and the hash so far.
struct Signature
{
    bool               on{false};
    unsigned long long hash{diskcache::fnvStart};
};
Signature signature;

void beginSignature()
{
    signature = Signature{.on = true};
}

unsigned long long endSignature()
{
    signature.on = false;
    return signature.hash;
}

bool signing()
{
    return signature.on;
}

void sign(const void* bytes, za::SizeT size)
{
    signature.hash = diskcache::fnv(signature.hash, bytes, size);
}

void color(const glm::vec4& rgba)
{
    if (signature.on)
    {
        sign(&rgba, sizeof(rgba));
        return;
    }
    Draw_SetCanvasColor(rgba.r, rgba.g, rgba.b, rgba.a);
}

void fill(float x, float y, float w, float h, const glm::vec3& rgb)
{
    const float c[3] = {rgb.r, rgb.g, rgb.b};
    if (signature.on)
    {
        const float all[8] = {1.f, x, y, w, h, c[0], c[1], c[2]};
        sign(all, sizeof(all));
        return;
    }
    Draw_FillEx(x, y, w, h, c, 1.f);
}

void pic(float x, float y, const char* wadName, float scale)
{
    if (qpic_t* p = picNamed(wadName))
    {
        if (signature.on)
        {
            const float all[4] = {2.f, x, y, scale};
            sign(all, sizeof(all));
            // NOLINTNEXTLINE(bugprone-sizeof-expression): signs the pointer's value
            sign(&p, sizeof(p));
            return;
        }
        Draw_SubPic(x, y, p->width * scale, p->height * scale, p, 0.f, 0.f, 1.f, 1.f, rgb_white, 1.f);
    }
}

void text(float x, float y, float size, const char* str)
{
    if (signature.on)
    {
        const float all[4] = {3.f, x, y, size};
        sign(all, sizeof(all));
        // NOLINTNEXTLINE(bugprone-sizeof-expression): signs the pointer's value
        sign(&char_texture, sizeof(char_texture)); // (the font: useBrightFont's, Menu > Fonts)
        const int style = fontstyle::generation(); // (its atlas made again can get the same address back)
        sign(&style, sizeof(style));
        sign(str, ZA_STRLEN(str) + 1);
        return;
    }
    Draw_StringEx(x, y, size, str);
}

void picture(const Picture& p, float x, float y, float w, float h)
{
    if (signature.on)
    {
        const float all[5] = {4.f, x, y, w, h};
        sign(all, sizeof(all));
        sign(&p.texture, sizeof(p.texture));
        return;
    }
    Draw_TextureRect(x, y, w, h, static_cast<gltexture_t*>(p.texture), 1.f);
}

} // namespace draw2D

void beginCanvas(RenderTarget& canvas, int width, int height, bool mipmaps, float lodBias, qvk_stream stream)
{
    if (!canvas.ensure(width, height, RenderTargetFormat{.mipmaps = mipmaps}, "panel canvas"))
    {
        Con_Warning("VR: a panel canvas can't be made (%d x %d)\n", width, height);
    }
    if (canvas.levels > 1)
    {
        // Seen smaller than its pixels in the headset (vr_menu_resolution): trilinear, anisotropic where the panel is
        // seen at an angle, sharpened by a negative bias (vr_menu_sharpen).
        canvas.tex = qvk_sample(canvas.image,
                                static_cast<qvk_sampler>(
                                    QVK_LINEAR | QVK_MIP_LINEAR | QVK_ANISO8 | (lodBias != 0.f ? QVK_CANVAS_BIAS : 0)));
        if (lodBias != 0.f)
        {
            TexMgr_SetCanvasBias(lodBias);
        }
    }
    beginPass(canvases.panel, canvas, stream, "vr panel canvas", QVK_CLEAR);
}

void endCanvas()
{
    if (canvases.panel.active)
    {
        endPass(canvases.panel);
    }
}

void copy(const RenderTarget& target, qvk_image image)
{
    qvk_pass pass{};
    pass.name           = "vr copy to the runtime";
    pass.color[0].image = image;
    pass.color[0].load  = QVK_DISCARD;
    pass.flipped        = true; // (a runtime's image: its first row is the top)
    qvk_cmd* const c    = R_BeginPass(QVK_EYES, &pass, 1, nullptr);
    if (!c)
    {
        return;
    }
    const qvk_view none{};
    qvk_set_view(c, &none);
    const Vertex corners[3]{{.pos = {-1.f, -1.f, 0.f}, .uv = {0.f, 0.f}},
                            {.pos = {3.f, -1.f, 0.f}, .uv = {2.f, 0.f}},
                            {.pos = {-1.f, 3.f, 0.f}, .uv = {0.f, 2.f}}};
    draw(corners,
         glm::mat4{1.f},
         State{.shade = Shade::Texture, .blend = Blend::Opaque, .depthTest = false, .clipSpace = true},
         qvk_sample(target.image, QVK_NEAREST));
    R_EndPass(c);
}

// ----------------------------------------------------------------------------------------------------------------
// Pictures and textures.

void ensurePicture(Picture& p, int width, int height, const char* name)
{
    if (p.texture)
    {
        return;
    }
    p.width  = width;
    p.height = height;
    p.pixels = static_cast<unsigned char*>(VR_HeapMalloc(static_cast<za::SizeT>(width) * height * 4));
    ZA_MEMSET(p.pixels, 0, static_cast<za::SizeT>(width) * height * 4);
    p.texture = TexMgr_LoadImage(nullptr,
                                 name,
                                 width,
                                 height,
                                 SRC_RGBA,
                                 p.pixels,
                                 "",
                                 reinterpret_cast<src_offset_t>(p.pixels),
                                 TEXPREF_NEAREST | TEXPREF_PERSIST | TEXPREF_NOPICMIP | TEXPREF_UNCOMPRESSED);
}

void updatePicture(Picture& p, const void* rgba)
{
    if (!p.texture)
    {
        return;
    }
    ZA_MEMCPY(p.pixels, rgba, static_cast<za::SizeT>(p.width) * p.height * 4);
    TexMgr_ReloadImage(static_cast<gltexture_t*>(p.texture), -1, -1); // (from p.pixels, its source)
}

namespace
{

// The images behind the textures made here (a texture says how it is read, not whose it is).
struct OwnTexture
{
    Texture   texture;
    qvk_image image;
};
struct OwnTextures
{
    za::Vector<OwnTexture> all;
};
mem::Device<OwnTextures> ownTextures;

} // namespace

Texture adoptImage(qvk_image image, qvk_sampler sampler)
{
    const Texture texture = qvk_sample(image, sampler);
    ownTextures.all.pushBack({texture, image});
    return texture;
}

Texture createTexture(int width, int height, const void* rgba, bool mipmaps, const char* label)
{
    mipmaps    = mipmaps && rgba;
    int levels = 1;
    while (mipmaps && za::max(width, height) >> levels)
    {
        levels++;
    }
    const qvk_image_desc desc{.name   = label ? label : "vr texture",
                              .format = QVK_RGBA8,
                              .width  = width,
                              .height = height,
                              .levels = levels,
                              .use    = static_cast<uint32_t>(rgba ? QVK_COPIED : QVK_DRAWN | QVK_COPIED)};
    const qvk_image      image = qvk_image_create(&desc);
    if (rgba)
    {
        qvk_image_write(image, 0, 0, {0, 0, width, height}, rgba, width * 4);
    }
    if (levels > 1)
    {
        qvk_mips(qvk_stream_cmd(QVK_BEFORE), image, -1);
    }
    return adoptImage(image, static_cast<qvk_sampler>(levels > 1 ? QVK_LINEAR | QVK_MIP_LINEAR | QVK_ANISO16 : QVK_LINEAR));
}

void destroyTexture(Texture texture)
{
    for (za::SizeT i = 0; i < ownTextures.all.size(); i++)
    {
        if (ownTextures.all[i].texture == texture)
        {
            qvk_image_destroy(&ownTextures.all[i].image); // (freed once the frames that use it are done)
            ownTextures.all[i] = ownTextures.all.back();
            ownTextures.all.popBack();
            return;
        }
    }
}

} // namespace qvr::gfx
