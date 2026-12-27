// vr_gfx_eyes_test.cpp -- the command vr_gfx_eyes_test: one scene of everything gfx:: draws, for two eyes in one pass and for
// each eye in a pass of its own, compared a pixel at a time. The draws are the same calls: in the pass of both the second
// eye's transform is gfx::'s own work. vr_gfx_eyes_test time: what 1000 small draws cost the CPU.
// The pictures stay for vr_dump: "vr_gfx_eyes_test both" (two layers), "... left", "... right".

#include "vr_platform.h"
#include "vr_gfx_selftest.hpp"

#include "cmd.h"
#include "common.h"
#include "console.h"
#include "r_passes.h"
#include "sys.h"
#include "vr_device.hpp"
#include "vr_geom.hpp"
#include "vr_gfx.hpp"
#include "vr_glutil.hpp"
#include "vr_testkit.hpp"

#include "Zancle/Algorithm/Sort.hpp"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/Memcmp.hpp"
#include "Zancle/Base/Memcpy.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"

#include <glm/geometric.hpp>
#include <glm/gtc/matrix_transform.hpp>

// vk/vk_core.h includes the Vulkan headers.
extern "C" bool    vk_pipelines_patient(bool on);
extern "C" za::U32 vk_pipelines_missed();

namespace qvr::gfx::selftest
{
namespace
{

constexpr const char* testName = "vr_gfx_eyes_test";
constexpr int         side     = 512; // an eye's width and height
constexpr int         corner   = 64;  // the clip-space draws' square, at the bottom left

struct Eye
{
    glm::mat4 viewProjection{1.f};
    glm::vec3 origin{0.f}, forward{0.f}, right{0.f}, up{0.f};
};

struct Scene
{
    qvk_image       color[3]{}, depth[3]{}, distances[3]{}; // both eyes', the left one's, the right one's
    Texture         picture{0};
    StaticTriangles kept;
};
mem::Device<Scene> scene;

// Eye `e` of a headset: apart, turned outwards a little, their pictures wider on the outer side.
[[nodiscard]] Eye eyeAt(int e)
{
    const float     out = e ? 1.f : -1.f;
    const float     yaw = 0.35f - out * 0.06f;
    Eye             eye;
    const glm::vec3 straight = glm::normalize(glm::vec3{1.f, 0.35f, -0.3f});
    eye.forward              = glm::normalize(glm::vec3{1.f, yaw, -0.3f});
    eye.right                = glm::normalize(glm::cross(eye.forward, glm::vec3{0.f, 0.f, 1.f}));
    eye.up                   = glm::cross(eye.right, eye.forward);
    eye.origin               = straight * -90.f + eye.right * (out * 1.3f);
    constexpr float nearest = 4.f, zoom = 1.3f;
    const glm::vec3 x = eye.right * zoom - eye.forward * (out * 0.12f), y = eye.up * zoom;
    for (int i = 0; i < 3; i++)
    {
        eye.viewProjection[i] = {x[i], y[i], 0.f, eye.forward[i]};
    }
    eye.viewProjection[3] = {-glm::dot(x, eye.origin), -glm::dot(y, eye.origin), nearest, -glm::dot(eye.forward, eye.origin)};
    return eye;
}

[[nodiscard]] qvk_image makeImage(const char* name, qvk_format format, int size, int layers)
{
    const qvk_image_desc desc{.name   = name,
                              .format = format,
                              .kind   = QVK_2D_ARRAY,
                              .width  = size,
                              .height = size,
                              .layers = layers,
                              .use    = QVK_DRAWN | QVK_COPIED};
    return qvk_image_create(&desc);
}

// A view of eyes `first` .. first + eyes - 1, its targets image `i` of the scene's.
[[nodiscard]] r_view_t viewOf(int i, int first, int eyes)
{
    r_view_t v{};
    v.kind  = R_VIEW_EYE;
    v.eye   = first;
    v.eyes  = eyes;
    v.width = v.height = side;
    v.samples          = 1;
    v.area             = {0, 0, side, side};
    v.stream           = QVK_VIEWS;
    v.scene = v.composite = scene.color[i];
    v.zbuffer = v.depth1x         = scene.depth[i];
    v.distances                   = scene.distances[i];
    v.set.image[QVK_VI_DISTANCES] = qvk_sample(v.distances, QVK_NEAREST);
    glm::vec3 middle{0.f};
    for (int e = 0; e < eyes; e++)
    {
        const Eye eye = eyeAt(first + e);
        ZA_MEMCPY(v.viewproj[e], &eye.viewProjection[0][0], sizeof(v.viewproj[e]));
        geom::store(eye.origin, v.origin[e]);
        middle += eye.origin / static_cast<float>(eyes);
    }
    geom::store(middle, v.middle);
    // The first eye's axes in every pass (both eyes' sprites face the same way): else the pictures would differ by that.
    const Eye left = eyeAt(0);
    geom::store(left.forward, v.axes[0]);
    geom::store(left.right, v.axes[1]);
    geom::store(left.up, v.axes[2]);
    return v;
}

void quad(za::Vector<Vertex>& out,
          const glm::vec3&    a,
          const glm::vec3&    u,
          const glm::vec3&    v,
          const glm::vec4&    color,
          float               soft = 0.f)
{
    const Vertex p{a, {0.f, 0.f}, color, soft}, q{a + u, {1.f, 0.f}, color, soft},
        r{a + u + v, {1.f, 1.f}, color, soft}, s{a + v, {0.f, 1.f}, color, soft};
    for (const Vertex& t : {p, q, r, p, r, s})
    {
        out.pushBack(t);
    }
}

[[nodiscard]] TubeBatch cord()
{
    za::Vector<TubeRing> rings;
    for (int i = 0; i < 24; i++)
    {
        const float t = static_cast<float>(i) / 23.f;
        TubeRing    r;
        r.mid     = {6.f * ZA_MATH_SINF(t * 3.f), 30.f - 60.f * t, 14.f + 4.f * ZA_MATH_COSF(t * 6.f), 2.5f};
        r.across  = {0.f, 0.f, 1.f, 0.f};
        r.along   = {0.f, -1.f, 0.f, t * 60.f};
        r.ambient = {0.55f, 0.5f, 0.45f, 0.f};
        r.lamp    = {0.3f, 0.2f, 0.1f, 0.f};
        r.lampDir = {0.f, 0.6f, 0.8f, 0.f};
        rings.pushBack(r);
    }
    return uploadTube(rings);
}

[[nodiscard]] BentBatch chain(BentDraw& d)
{
    za::Vector<glm::vec4> data;
    for (const glm::vec3& p :
         {glm::vec3{0.f, -2.f, 2.f},
          glm::vec3{8.f, -2.f, 2.f},
          glm::vec3{4.f, 3.f, -2.f}, // both faces
          glm::vec3{0.f, -2.f, 2.f},
          glm::vec3{4.f, 3.f, -2.f},
          glm::vec3{8.f, -2.f, 2.f}})
    {
        data.pushBack({p, 0.f});
        data.pushBack({p.x / 8.f, 0.5f, 0.f, 0.f});
    }
    d = {.meshVertices = 6,
         .curveFirst   = static_cast<int>(data.size()),
         .samples      = 8,
         .copies       = 6,
         .period       = 9.f,
         .skin         = scene.picture};
    for (int i = 0; i < d.samples; i++)
    {
        const float t = static_cast<float>(i) / static_cast<float>(d.samples - 1);
        data.pushBack({-6.f, 28.f - 56.f * t, -14.f, 56.f * t});
        data.pushBack({1.f, 0.f, 0.f, 0.f});
        data.pushBack({0.f, 0.f, 1.f, 0.f});
    }
    return uploadBent(data);
}

[[nodiscard]] ParticleBatch puffs()
{
    za::Vector<ParticleInstance> all;
    for (int i = 0; i < 60; i++)
    {
        const float      t = static_cast<float>(i) / 60.f, turn = t * 25.f;
        ParticleInstance p{};
        p.org   = {16.f * ZA_MATH_COSF(turn), 60.f * t - 30.f, 14.f * ZA_MATH_SINF(turn)};
        p.half  = 1.5f + 6.f * t;
        p.color = glm::vec4{0.9f * t, 0.6f, 0.8f - 0.7f * t, 1.f} * (0.3f + 0.6f * t); // (premultiplied)
        p.cos   = 1.f;
        all.pushBack(p);
    }
    ParticleCells cells;
    cells.entries[0] = {{0.f, 0.f, 1.f, 1.f}, {0.f, 6.f, 6.f}, 0};
    return uploadParticles(all, true, cells);
}

// What prepareParticlesHalf and prepareParticlesUnder made is in the picture.
struct Drawn
{
    bool half{false}, under{false}, filtered{false};
};

// The scene, by the same calls for one eye and for two.
[[nodiscard]] Drawn drawScene(r_view_t& v)
{
    Drawn    drawn;
    qvk_pass pass{};
    pass.name           = testName;
    pass.color[0].image = v.scene;
    pass.color[0].load  = QVK_CLEAR;
    pass.depth.image    = v.zbuffer;
    pass.depth.load     = QVK_CLEAR;
    pass.views          = static_cast<uint8_t>(v.eyes);
    qvk_cmd* c          = R_BeginPass(v.stream, &pass, 1, &v);
    if (!c)
    {
        return drawn;
    }
    qvk_set_view(c, &v.set);

    // In world space: the floor and a wall, then every shade on boards, each with a transform of its own.
    za::Vector<Vertex> room;
    for (int i = 0; i < 64; i++)
    {
        const float x = static_cast<float>(i % 8) * 16.f - 48.f, y = static_cast<float>(i / 8) * 16.f - 64.f;
        const float t = (i + i / 8) % 2 ? 0.6f : 0.25f;
        quad(room, {x, y, -30.f}, {16.f, 0.f, 0.f}, {0.f, 16.f, 0.f}, {t, 0.4f * t, 0.2f, 1.f});
        quad(room, {60.f, y, x + 18.f}, {0.f, 16.f, 0.f}, {0.f, 0.f, 16.f}, {0.2f, t * 0.5f, t, 1.f});
    }
    draw(room, sceneViewProjection(), {.blend = Blend::Opaque, .depthWrite = true});
    for (int i = 0; i < 30; i++)
    {
        State s{.shade = static_cast<Shade>(i / 5), .blend = static_cast<Blend>(i % 5)};
        s.params                 = {3.25f, 0.8f, 0.f, 0.f};
        s.screen                 = {64.f, 64.f, 0.25f};
        s.sceneDistances         = i % 2 ? qvk_sample(v.distances, QVK_NEAREST) : 0;
        const glm::mat4    board = glm::rotate(glm::translate(glm::mat4{1.f},
                                                              glm::vec3{20.f,
                                                                        static_cast<float>(i % 6) * 14.f - 38.f,
                                                                        static_cast<float>(i / 6) * 13.f - 26.f}),
                                               static_cast<float>(i) * 0.3f,
                                               glm::vec3{0.f, 0.6f, 0.8f});
        za::Vector<Vertex> one;
        quad(one, {0.f, -5.f, -5.f}, {0.f, 10.f, 0.f}, {0.f, 0.f, 10.f}, {0.9f, 0.65f, 0.3f, 0.7f}, 5.f);
        draw(one, sceneViewProjection() * board, s, i / 5 >= 2 ? scene.picture : 0);
    }
    za::Vector<Vertex> cross;
    quad(cross, {-10.f, -30.f, -10.f}, {0.f, 30.f, 20.f}, {0.f, -4.f, 6.f}, {1.f, 0.4f, 0.2f, 0.6f});
    quad(cross, {-10.f, -30.f, 10.f}, {0.f, 30.f, -20.f}, {0.f, 4.f, 6.f}, {0.2f, 0.4f, 1.f, 0.6f});
    draw(cross, sceneViewProjection(), {.once = true});
    upload(scene.kept, cross);
    draw(scene.kept, sceneViewProjection() * glm::translate(glm::mat4{1.f}, glm::vec3{0.f, 30.f, 0.f}), {});
    drawTube(cord(), 10, {0.7f, 0.55f, 0.35f}, {0.f, 0.6f, 0.8f}, glm::vec3{0.f}, false, 1.f, 1);
    BentDraw        links;
    const BentBatch bent = chain(links);
    drawBent(bent, links);
    R_EndPass(c);

    // The particles: large ones at half size, small ones in reverse order, before the pass that shows both.
    const ParticleBatch batch = puffs();
    const ParticleSplit split{.pixelScale = 0.65f * side, .largePixels = 20.f, .viewWidth = side, .viewHeight = side};
    const State         state{.shade          = Shade::Texture,
                              .blend          = Blend::Premultiplied,
                              .sceneDistances = qvk_sample(v.distances, QVK_NEAREST)};
    drawn.half  = prepareParticlesHalf(v, batch, false, scene.picture, split, true, 0);
    drawn.under = prepareParticlesUnder(v, batch, false, state, scene.picture, ParticlePass::Small, split);

    pass.color[0].load  = QVK_LOAD;
    pass.depth.load     = QVK_LOAD;
    pass.depth_readonly = true; // (the half-size ones read the depth)
    c                   = R_BeginPass(v.stream, &pass, 1, &v);
    if (!c)
    {
        return {};
    }
    qvk_set_view(c, &v.set);
    drawn.half = drawParticlesHalf(true) && drawn.half;
    drawParticles(batch, false, state, scene.picture, ParticlePass::Small, split, drawn.under);
    drawn.filtered = drawParticlesHalf(false); // (over them once more, as where the depth can't be read)

    // In clip space: the same picture in both eyes, whatever the view. Then its left half's red alone.
    za::Vector<Vertex> flat;
    constexpr float    size = 2.f * corner / side;
    quad(flat, {-1.f, -1.f, 0.5f}, {size, 0.f, 0.f}, {0.f, size, 0.f}, {0.2f, 0.7f, 0.4f, 1.f});
    draw(flat, glm::mat4{1.f}, {.blend = Blend::Opaque, .depthTest = false, .clipSpace = true});
    flat.clear();
    quad(flat, {-1.f, -1.f, 0.5f}, {size * 0.5f, 0.f, 0.f}, {0.f, size, 0.f}, glm::vec4{1.f});
    draw(flat, glm::mat4{1.f}, {.blend = Blend::Opaque, .depthTest = false, .clipSpace = true, .mask = QVK_ONLY_R});
    R_EndPass(c);
    return drawn;
}

// ---- the comparison

struct Pixel
{
    za::U8 v[4];
};
using Picture = za::Vector<Pixel>;

[[nodiscard]] Picture read(qvk_image image, int layer)
{
    Picture p(static_cast<za::SizeT>(side) * side, Pixel{});
    if (!qvk_read(image, 0, layer, {0, 0, side, side}, QVK_RGBA8, p.data()))
    {
        p.clear();
    }
    return p;
}

struct Difference
{
    int    largest{0}, above{0}; // of a channel; pixels more than 2 off
    double mean{0.0};
};

[[nodiscard]] Difference compare(const Picture& a, const Picture& b)
{
    Difference d;
    for (za::SizeT i = 0; i < a.size() && i < b.size(); i++)
    {
        int most = 0;
        for (int k = 0; k < 4; k++)
        {
            const int off = a[i].v[k] > b[i].v[k] ? a[i].v[k] - b[i].v[k] : b[i].v[k] - a[i].v[k];
            most          = za::max(most, off);
            d.mean += off;
        }
        d.largest = za::max(d.largest, most);
        d.above += most > 2;
    }
    d.mean /= static_cast<double>(za::max(a.size(), za::SizeT{1}) * 4);
    return d;
}

void makeScene()
{
    constexpr const char* names[3]{"vr_gfx_eyes_test both", "vr_gfx_eyes_test left", "vr_gfx_eyes_test right"};
    za::Vector<float>     far1;
    za::Vector<Pixel>     dots;
    for (int i = 0; i < side / 2 * (side / 2); i++)
    {
        far1.pushBack(70.f + 60.f * static_cast<float>(i % (side / 2)) / (side / 2.f)); // (some of the boards fade into it)
    }
    for (int i = 0; i < 64 * 64; i++)
    {
        const float  x = (static_cast<float>(i % 64) - 31.5f) / 32.f, y = (static_cast<float>(i / 64) - 31.5f) / 32.f;
        const float  a = za::max(0.f, 1.f - (x * x + y * y));
        const za::U8 b = static_cast<za::U8>(a * 255.f);
        dots.pushBack({{b, static_cast<za::U8>(i / 8 % 2 ? b : b / 2), static_cast<za::U8>(b / 3), b}});
    }
    for (int i = 0; i < 3; i++)
    {
        const int layers = i ? 1 : 2;
        if (!scene.color[i].id)
        {
            scene.color[i]     = makeImage(names[i], QVK_RGBA8, side, layers);
            scene.depth[i]     = makeImage("vr_gfx_eyes_test depth", QVK_D32F_S8, side, layers);
            scene.distances[i] = makeImage("vr_gfx_eyes_test distances", QVK_R32F, side / 2, layers);
        }
        for (int l = 0; l < layers; l++)
        {
            qvk_image_write(scene.distances[i], 0, l, {0, 0, side / 2, side / 2}, far1.data(), side / 2 * 4);
        }
    }
    if (!scene.picture)
    {
        scene.picture = createTexture(64, 64, dots.data(), true, "vr_gfx_eyes_test picture");
    }
}

void onceAfterOnce(testkit::Tally& t);
void ownMotion(testkit::Tally& t);
void canvases(testkit::Tally& t);
void panelInTime(testkit::Tally& t);
void changedWhileRead(testkit::Tally& t);

void compareEyes()
{
    makeScene();
    r_view_t       both   = viewOf(0, 0, 2), one[2]{viewOf(1, 0, 1), viewOf(2, 1, 1)};
    const auto     missed = vk_pipelines_missed();
    const Drawn    drawn[3]{drawScene(both), drawScene(one[0]), drawScene(one[1])};
    testkit::Tally t;
    t.check(vk_pipelines_missed() == missed, testName, "each eye's pipelines are ready at first use");
    for (const Drawn& d : drawn)
    {
        t.check(d.half && d.filtered, testName, "the particles at half size are drawn");
        t.check(d.under, testName, "the particles in reverse order are drawn");
    }
    const Picture eyes[2]{read(scene.color[0], 0), read(scene.color[0], 1)},
        left = read(scene.color[1], 0), right = read(scene.color[2], 0);
    t.check(!eyes[0].empty() && !eyes[1].empty() && !left.empty() && !right.empty(), testName, "the pictures can be read");
    if (eyes[0].empty() || eyes[1].empty() || left.empty() || right.empty())
    {
        t.verdict(testName);
        return;
    }
    const Difference l = compare(eyes[0], left), r = compare(eyes[1], right), apart = compare(left, right);
    const auto       say = [](const char* what, const Difference& d)
    {
        Con_Printf("%s: %s: largest %d of 255, mean %.5f, %d pixels more than 2 off\n", testName, what, d.largest, d.mean, d.above);
    };
    say("the left eye, in one pass and in its own", l);
    say("the right eye, in one pass and in its own", r);
    say("(the left and the right eye)", apart);
    // (The second eye's transform is worked out, not given: an edge may fall on the other side of a pixel's middle.)
    t.check(l.above == 0, testName, "the left eye differs");
    t.check(r.above <= 8, testName, "the right eye differs");
    t.check(apart.above > side * side / 20, testName, "the two eyes' pictures are the same: nothing was compared");
    int flatOff = 0, green = 0;
    for (int y = 0; y < corner; y++)
    {
        for (int x = 0; x < corner; x++)
        {
            const za::SizeT i    = static_cast<za::SizeT>(y * side + x);
            const Pixel     want = {{static_cast<za::U8>(x < corner / 2 ? 255 : 51), 179, 102, 255}};
            for (const Picture* p : {&eyes[0], &eyes[1], &left, &right})
            {
                for (int k = 0; k < 4; k++)
                {
                    flatOff = za::max(flatOff, (*p)[i].v[k] - want.v[k], want.v[k] - (*p)[i].v[k]);
                }
            }
            green++;
        }
    }
    Con_Printf("%s: the clip-space draws, four pictures: largest %d of 255 off what was asked, %d pixels each\n",
               testName,
               flatOff,
               green);
    t.check(flatOff <= 1, testName, "a clip-space draw isn't the same in both eyes");
    onceAfterOnce(t);
    ownMotion(t);
    canvases(t);
    panelInTime(t);
    changedWhileRead(t);
    t.verdict(testName);
}

// State::once: a draw's own overlap is blended once, and its marks are gone after it: the next such draw covers it.
void onceAfterOnce(testkit::Tally& t)
{
    r_view_t v = viewOf(1, 0, 1);
    {
        qvk_pass pass{};
        pass.name           = testName;
        pass.color[0].image = v.scene;
        pass.color[0].load  = QVK_CLEAR;
        pass.depth.image    = v.zbuffer;
        pass.depth.load     = QVK_CLEAR;
        qvk_cmd* const c    = R_BeginPass(v.stream, &pass, 1, &v);
        if (!c)
        {
            t.check(false, testName, "open the stencil pass");
            return;
        }
        qvk_set_view(c, &v.set);
        za::Vector<Vertex> one;
        for (int i = 0; i < 2; i++)
        {
            quad(one, {-1.f, -1.f, 0.5f}, {1.5f, 0.f, 0.f}, {0.f, 2.f, 0.f}, {1.f, 0.f, 0.f, 0.5f});
        }
        draw(one, glm::mat4{1.f}, {.once = true, .clipSpace = true});
        one.clear();
        quad(one, {-0.5f, -1.f, 0.5f}, {1.5f, 0.f, 0.f}, {0.f, 2.f, 0.f}, {0.f, 1.f, 0.f, 1.f});
        draw(one, glm::mat4{1.f}, {.once = true, .clipSpace = true});
        R_EndPass(c);
    }
    za::U8     first[4]{}, both[4]{};
    const bool read = qvk_read(v.scene, 0, 0, {side / 8, side / 2, 1, 1}, QVK_RGBA8, first) &&
                      qvk_read(v.scene, 0, 0, {side / 2, side / 2, 1, 1}, QVK_RGBA8, both);
    t.check(read && first[0] >= 127 && first[0] <= 128 && first[1] == 0, testName, "a draw with `once` over itself");
    t.check(read && both[0] == 0 && both[1] == 255, testName, "a draw with `once` over another one");
}

// State::prevFromNow: a square that stood an eighth of the picture further right writes that into the view's motion target.
void ownMotion(testkit::Tally& t)
{
    r_view_t  v      = viewOf(1, 0, 1);
    qvk_image motion = makeImage("vr_gfx_eyes_test motion", QVK_RGBA32F, side, 1);
    v.motion         = motion;
    struct Temporal
    {
        glm::mat4 prevViewProj{1.f};
        glm::vec4 jitter{0.f, 0.f, 0.75f, 0.f}, size{1.f / side, 1.f / side, side, side};
    } const block; // (TemporalBlock, gfx/motion.frag)
    v.set.block[QVK_VB_TEMPORAL] = qvk_upload(&block, sizeof(block));
    za::Vector<Vertex> one;
    quad(one, {-0.5f, -0.5f, 0.5f}, {1.f, 0.f, 0.f}, {0.f, 1.f, 0.f}, {0.2f, 0.4f, 0.6f, 1.f});
    const glm::mat4 before = glm::translate(glm::mat4{1.f}, glm::vec3{0.25f, 0.f, 0.f});
    const State     state{.blend = Blend::Opaque, .depthWrite = true, .prevFromNow = &before, .clipSpace = true};
    bool            written = false;
    {
        qvk_pass pass{};
        pass.name           = testName;
        pass.color[0].image = v.scene;
        pass.color[0].load  = QVK_CLEAR;
        pass.color[1].image = motion;
        pass.color[1].load  = QVK_CLEAR;
        pass.depth.image    = v.zbuffer;
        pass.depth.load     = QVK_CLEAR;
        qvk_cmd* const c    = R_BeginPass(v.stream, &pass, 1, &v);
        if (!c)
        {
            t.check(false, testName, "open the motion pass");
            qvk_image_destroy(&motion);
            return;
        }
        qvk_set_view(c, &v.set);
        written = ownMotionWritten(state);
        draw(one, glm::mat4{1.f}, state);
        R_EndPass(c);
    }
    float      in[4]{}, out[4]{};
    za::U8     colour[4]{};
    const bool read = qvk_read(motion, 0, 0, {side / 2, side / 2, 1, 1}, QVK_RGBA32F, in) &&
                      qvk_read(motion, 0, 0, {4, 4, 1, 1}, QVK_RGBA32F, out) &&
                      qvk_read(v.scene, 0, 0, {side / 2, side / 2, 1, 1}, QVK_RGBA8, colour);
    Con_Printf("%s: own motion: %.7f %.7f, depth %.7f, %.4f\n", testName, in[0], in[1], in[2], in[3]);
    t.check(written && read, testName, "a draw's own motion is written");
    t.check(ZA_MATH_FABSF(in[0] - 0.125f) < 1e-5f && ZA_MATH_FABSF(in[1]) < 1e-5f &&
                ZA_MATH_FABSF(in[2] - 0.5f) < 1e-5f && in[3] == 0.75f,
            testName,
            "a draw's own motion");
    t.check(out[0] == 0.f && out[2] == 0.f, testName, "motion beside the draw");
    t.check(colour[0] == 51 && colour[1] == 102 && colour[2] == 153, testName, "the colour under its motion");
    qvk_image_destroy(&motion);
}

// A part of a canvas from (x0, y0) to (x1, y1), 0 .. 1 from its bottom left, in one colour.
void paint(float x0, float y0, float x1, float y1, const glm::vec3& rgb)
{
    za::Vector<Vertex> one;
    quad(one,
         {x0 * 2.f - 1.f, y0 * 2.f - 1.f, 0.5f},
         {(x1 - x0) * 2.f, 0.f, 0.f},
         {0.f, (y1 - y0) * 2.f, 0.f},
         glm::vec4{rgb, 1.f});
    draw(one, glm::mat4{1.f}, {.blend = Blend::Opaque, .depthTest = false, .clipSpace = true});
}

// begin2D, beginCanvas and copy: what is drawn into a canvas stays, its levels are its means, a runtime's image gets it
// with its first row at the top. (What the engine's own 2D functions draw into one is vr_gfx_selftest's.)
void canvases(testkit::Tally& t)
{
    const glm::vec3 dark{0.2f}, light{0.6f}, red{1.f, 0.f, 0.f};
    const auto      is = [](qvk_image image, int level, int x, int y, za::U8 r, za::U8 g)
    {
        za::U8 v[4]{};
        return qvk_read(image, level, 0, {x, y, 1, 1}, QVK_RGBA8, v) && v[0] == r && v[1] == g && v[3] == 255;
    };
    RenderTarget canvas, panel, inner;
    t.check(canvas.ensure(64, 32, {.mipmaps = true}, "vr_gfx_eyes_test canvas") && canvas.levels == 7 &&
                inner.ensure(16, 16, {}, "vr_gfx_eyes_test canvas in a pass"),
            testName,
            "the canvases are made");
    const qvk_image runtime = makeImage("vr_gfx_eyes_test runtime", QVK_RGBA8, 32, 1);
    {
        begin2D(canvas, 64, 32);
        paint(0.f, 0.f, 0.5f, 1.f, dark);
        paint(0.5f, 0.f, 1.f, 1.f, light);
        end2D();
    }
    t.check(is(canvas.image, 0, 5, 5, 51, 51) && is(canvas.image, 0, 60, 30, 153, 153),
            testName,
            "what begin2D's canvas shows");
    t.check(is(canvas.image, 1, 2, 2, 51, 51) && is(canvas.image, 6, 0, 0, 102, 102), testName, "a canvas's levels");
    begin2D(canvas, 64, 32);
    paint(0.f, 0.75f, 0.25f, 1.f, red);
    end2D();
    t.check(is(canvas.image, 0, 2, 31, 255, 0) && is(canvas.image, 0, 5, 5, 51, 51), testName, "a canvas keeps what it held");

    beginCanvas(panel, 32, 32, true, -0.5f);
    paint(0.f, 0.f, 1.f, 1.f, red);
    endCanvas();
    beginCanvas(panel, 32, 32, true, -0.5f);
    paint(0.f, 0.75f, 1.f, 1.f, light);
    endCanvas();
    za::U8     under[4]{1, 1, 1, 1};
    const bool read = qvk_read(panel.image, 0, 0, {16, 2, 1, 1}, QVK_RGBA8, under);
    t.check(is(panel.image, 0, 16, 30, 153, 153) && read && under[0] == 0 && under[3] == 0,
            testName,
            "the panel's canvas begins empty");
    copy(panel, runtime);
    t.check(is(runtime, 0, 16, 1, 153, 153) && !is(runtime, 0, 16, 30, 153, 153),
            testName,
            "a runtime's image has its first row at the top");

    // Asked for while a pass is open: drawn before it.
    r_view_t v = viewOf(1, 0, 1);
    qvk_pass pass{};
    pass.name           = testName;
    pass.color[0].image = v.scene;
    pass.color[0].load  = QVK_CLEAR;
    qvk_cmd* const c    = R_BeginPass(v.stream, &pass, 1, &v);
    begin2D(inner, 16, 16);
    paint(0.f, 0.f, 1.f, 1.f, light);
    end2D();
    t.check(c && R_OpenPass(nullptr) == c, testName, "the pass around a canvas is open again");
    qvk_set_view(c, &v.set);
    R_EndPass(c);
    t.check(is(inner.image, 0, 8, 8, 153, 153), testName, "a canvas drawn inside a pass");

    // Two in one another inside a pass of the views, the second showing the first (the maps' menu panels).
    pass.name = "vr_gfx_eyes_test around";
    za::Vector<Vertex> whole;
    quad(whole, {-1.f, -1.f, 0.5f}, {2.f, 0.f, 0.f}, {0.f, 2.f, 0.f}, glm::vec4{1.f});
    {
        qvk_cmd* const d = R_BeginPass(v.stream, &pass, 1, &v);
        beginCanvas(panel, 32, 32, true, -0.5f);
        paint(0.f, 0.f, 1.f, 1.f, red);
        endCanvas();
        begin2D(inner, 16, 16);
        draw(whole, glm::mat4{1.f}, {.shade = Shade::Texture, .blend = Blend::Opaque, .depthTest = false}, panel.tex);
        end2D();
        qvk_set_view(d, &v.set);
        R_EndPass(d);
    }
    t.check(is(inner.image, 0, 8, 8, 255, 0), testName, "a canvas shown by another one inside a pass");

    // One whose pass can't begin (its stream is taken): what is drawn for it isn't drawn into the pass that is open.
    const float    black[4]{0.f, 0.f, 0.f, 1.f};
    qvk_cmd* const e = beginTarget(canvas, QVK_BEFORE, testName, black);
    begin2D(inner, 16, 16);
    paint(0.f, 0.f, 1.f, 1.f, light);
    end2D();
    paint(0.f, 0.f, 0.5f, 1.f, red);
    R_EndPass(e);
    t.check(is(canvas.image, 0, 60, 5, 0, 0) && is(canvas.image, 0, 5, 5, 255, 0) && is(inner.image, 0, 8, 8, 255, 0),
            testName,
            "a refused canvas is drawn elsewhere");

    // A wide panel can have an odd number of columns. Its even height must still halve with no shift
    // between rows. These two-row stripes should be one row each at level 1, with no grey between them.
    beginCanvas(panel, 63, 32, true);
    for (int row = 0; row < 16; ++row)
    {
        paint(0.f, static_cast<float>(row) / 16.f, 1.f, static_cast<float>(row + 1) / 16.f, glm::vec3{(row & 1) ? 1.f : 0.f});
    }
    endCanvas();
    za::U8 stripes[16][31][4]{};
    bool   centred = qvk_read(panel.image, 1, 0, {0, 0, 31, 16}, QVK_RGBA8, stripes);
    for (int row = 0; row < 16; ++row)
    {
        const int expected = (row & 1) ? 255 : 0;
        for (const auto& pixel : stripes[row])
        {
            centred = centred && pixel[0] == expected && pixel[1] == expected && pixel[2] == expected && pixel[3] == 255;
        }
    }
    t.check(centred, testName, "an odd-width panel keeps its mip rows centred");
    // At 5 by 4 the first output texel covers 2.5 columns. The even axis
    // clamps both taps to row zero, giving a one-pixel stroke a weight of 2/5.
    t.check(canvas.ensure(5, 4, {.mipmaps = true, .stored = true}, "vr_gfx_eyes_test board"), testName, "a text board");
    begin2D(canvas, 5, 4);
    paint(0.f, 0.f, 1.f, 1.f, glm::vec3{0.f});
    paint(0.f, 0.f, 0.2f, 0.25f, red);
    end2D();
    t.check(is(canvas.image, 1, 0, 0, 102, 0) && is(canvas.image, 1, 1, 0, 0, 0) && is(canvas.image, 1, 0, 1, 0, 0),
            testName,
            "a stroke survives an odd text board reduction");

    canvas.destroy();
    panel.destroy();
    inner.destroy();
    qvk_image gone = runtime;
    qvk_image_destroy(&gone);
}

// As VR_Begin2D and VR_End2D without eyes: the runtime's image shows this frame's canvas, not the last one's. Nothing
// is read before the frame's end: that would submit the canvas first, whatever stream it is in.
void panelInTime(testkit::Tally& t)
{
    RenderTarget    panel;
    qvk_image       runtime = makeImage("vr_gfx_eyes_test runtime's panel", QVK_RGBA8, 32, 1);
    const glm::vec3 colours[3]{{1.f, 0.f, 0.f}, {0.f, 1.f, 0.f}, {0.f, 0.f, 1.f}};
    for (int frame = 0; frame < 3; frame++)
    {
        beginCanvas(panel, 32, 32, false, 0.f, QVK_BEFORE);
        paint(0.f, 0.f, 1.f, 1.f, colours[frame]);
        endCanvas();
        copy(panel, runtime);
        static_cast<void>(qvk_frame_end());
        za::U8     v[4]{};
        const bool read = qvk_read(runtime, 0, 0, {16, 16, 1, 1}, QVK_RGBA8, v);
        Con_Printf("%s: the runtime's panel, frame %d: %d %d %d\n", testName, frame, v[0], v[1], v[2]);
        t.check(read && v[0] == static_cast<int>(colours[frame].x) * 255 &&
                    v[1] == static_cast<int>(colours[frame].y) * 255 && v[2] == static_cast<int>(colours[frame].z) * 255,
                testName,
                "the runtime's panel shows another frame's canvas");
    }
    panel.destroy();
    qvk_image_destroy(&runtime);
}

// A storage buffer changed in part after it was given out in the same frame, over and over: right, and no larger.
void changedWhileRead(testkit::Tally& t)
{
    StorageBuffer b;
    za::U32       words[64]{};
    words[63] = 7;
    upload(b, words, sizeof(words));
    const za::SizeT first = b.capacity;
    bool            apart = true;
    for (za::U32 i = 1; i <= 100; i++)
    {
        const qvk_range was = range(b);
        words[5]            = i;
        update(b, words, 5 * sizeof(za::U32), sizeof(za::U32));
        apart    = apart && range(b).buf.id != was.buf.id;
        words[9] = i * 2;
        update(b, words, 9 * sizeof(za::U32), sizeof(za::U32));
        static_cast<void>(qvk_frame_end());
    }
    za::U32    back[64]{};
    const bool read = qvk_read_buffer(range(b), back);
    t.check(read && ZA_MEMCMP(back, words, sizeof(words)) == 0, testName, "a buffer changed in part");
    t.check(apart, testName, "a buffer that is read is written");
    t.check(b.capacity == first, testName, "a buffer changed while it is read grows");
    qvk_buffer_destroy(&b.buffer);
}

// 1000 draws of a small quad each, three states in turn: the CPU's time to record them, the middle one of 1500 rounds,
// and what a round takes of all the process's threads, the driver's too, the pass and the frame's end with it.
void timeDraws()
{
    makeScene();
    constexpr int      draws = 1000, rounds = 1500;
    za::Vector<double> took;
    za::Vector<Vertex> one;
    quad(one, {0.f, -5.f, -5.f}, {0.f, 10.f, 0.f}, {0.f, 0.f, 10.f}, {0.9f, 0.65f, 0.3f, 0.7f});
    for (int eyes = 1; eyes <= 2; eyes++)
    {
        r_view_t v = viewOf(eyes == 2 ? 0 : 1, 0, eyes);
        took.clear();
        const double cpu = plat::processCpuSeconds();
        for (int k = 0; k < rounds; k++)
        {
            qvk_pass pass{};
            pass.name           = testName;
            pass.color[0].image = v.scene;
            pass.color[0].load  = QVK_CLEAR;
            pass.depth.image    = v.zbuffer;
            pass.depth.load     = QVK_CLEAR;
            pass.views          = static_cast<uint8_t>(eyes);
            qvk_cmd* const c    = R_BeginPass(v.stream, &pass, 1, &v);
            if (!c)
            {
                return;
            }
            qvk_set_view(c, &v.set);
            const glm::mat4 vp    = sceneViewProjection();
            const double    began = Sys_DoubleTime();
            for (int i = 0; i < draws; i++)
            {
                const int kind = i / 100 % 3;
                draw(one,
                     vp * glm::translate(glm::mat4{1.f}, glm::vec3{0.f, static_cast<float>(i % 40) - 20.f, 0.f}),
                     {.shade = kind ? Shade::Texture : Shade::Color, .blend = kind == 2 ? Blend::Additive : Blend::Alpha},
                     kind ? scene.picture : 0);
            }
            took.pushBack((Sys_DoubleTime() - began) * 1000.0);
            R_EndPass(c);
            static_cast<void>(qvk_frame_end()); // (each round a frame of its own: the upload space is one frame's)
        }
        qvk_wait_idle();
        const double all = (plat::processCpuSeconds() - cpu) * 1000.0 / rounds;
        za::quickSort(took.begin(), took.end());
        Con_Printf("%s time: %d small draws, %d eye%s: %.3f ms (the quickest round %.3f); all threads, with the frame's end: %.3f ms\n",
                   testName,
                   draws,
                   eyes,
                   eyes > 1 ? "s in one pass" : "",
                   took[rounds / 2],
                   took[0],
                   all);
    }
}

} // namespace

void eyesTest_f()
{
    if (Cmd_Argc() > 1 && !q_strcasecmp(Cmd_Argv(1), "time"))
    {
        timeDraws();
        return;
    }
    // Compile the test's own pipelines on demand. Other maps can keep warming in the background.
    const bool patient = vk_pipelines_patient(true);
    compareEyes();
    vk_pipelines_patient(patient);
}

} // namespace qvr::gfx::selftest
