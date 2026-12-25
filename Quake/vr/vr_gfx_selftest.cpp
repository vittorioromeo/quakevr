// vr_gfx_selftest.cpp -- see vr_gfx_selftest.hpp. The same file in the Vulkan port's tree and in its reference: it draws
// through vr_gfx.hpp alone, and nothing on the page depends on the time, the map or the player.
//
// The page: 8 x 8 cells of 128 pixels, the first at the bottom left (GL's first row). Each has a checkered ground, drawn
// opaque and deep, and a bar near the eye over its right quarter that hides what is tested against the depth.
//   0-29   each Shade (Color, SoftEdge, Texture, TextureCutout, Screen, Hologram) with each Blend (Opaque, Alpha,
//          Premultiplied, Modulate, Additive)
//   30     no depth test            31  the depth written, a second shape behind
//   32-34  State::once: SoftEdge blended and premultiplied, Color
//   35-39  Screen as rounded glass, tapered; its ink alone; its own colours, glitching; a 2D canvas on it; its levels
//   40     Hologram's beam          41  soft against the scene's distances
//   42     StaticTriangles, uploaded twice
//   43-50  tubes: plain, wood, metal, braided, braided without parallax, hose, chain, faceted
//   51     a tube half there, rusty and grimy
//   52-53  bent meshes: plain; scaled, with a fullbright texture and fog
//   54-59  particles: upright, streaked, flat on the ground, pulled and soft, the small ones, the large ones
//   60     the 2D canvas itself     61  the font, cut out     62  a texture with its levels, small     63  the ground alone
// Not here: retro textures and flatscreen play's model FOV (both take the engine's settings: the golden scenes show
// them), the particles drawn at half size or in reverse (they need the scene's own targets).

#include "vr_gfx_selftest.hpp"

#include "console.h"
#include "vr_device.hpp"
#include "vr_gfx.hpp"
#include "vr_glutil.hpp"

#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Sin.hpp"

#include <glm/geometric.hpp>

namespace qvr::gfx::selftest
{
namespace
{

constexpr int   cells    = 8;
constexpr int   pageSize = cells * 128;
constexpr float pi       = 3.14159265f;

// What a page is drawn with, made for it and freed after it.
struct Kit
{
    Texture      picture{0};   // 64 x 64, one level: ramps, a checker, its alpha falling off from the middle
    Texture      levels{0};    // the same with its mipmaps
    Texture      skin{0};      // opaque, half its rows alpha 0 (an ALPHABRIGHT skin's fullbright texels)
    Texture      distances{0}; // half the page's size: the scene's distances, red 0 .. 1 across each cell
    RenderTarget canvas;
};

struct Cell
{
    int       index{0};
    glm::vec2 middle{0.f}; // in clip space (w 1)
    glm::mat4 flat{1.f};   // the cell's -1 .. 1 across and up, and the depth as it is
};

[[nodiscard]] Cell cellAt(int index)
{
    Cell            c{.index = index};
    constexpr float half = 1.f / static_cast<float>(cells);
    c.middle             = {static_cast<float>(index % cells * 2 + 1) * half - 1.f,
                            static_cast<float>(index / cells * 2 + 1) * half - 1.f};
    c.flat[0][0]         = half;
    c.flat[1][1]         = half;
    c.flat[3]            = {c.middle.x, c.middle.y, 0.f, 1.f};
    return c;
}

void quad(za::Vector<Vertex>& out,
          const glm::vec2&    lo,
          const glm::vec2&    hi,
          float               depth,
          const glm::vec4&    color,
          const glm::vec4&    uv   = {0.f, 0.f, 1.f, 1.f},
          float               soft = 0.f)
{
    const Vertex a{{lo.x, lo.y, depth}, {uv.x, uv.y}, color, soft}, b{{hi.x, lo.y, depth}, {uv.z, uv.y}, color, soft},
        c{{hi.x, hi.y, depth}, {uv.z, uv.w}, color, soft}, d{{lo.x, hi.y, depth}, {uv.x, uv.w}, color, soft};
    for (const Vertex& v : {a, b, c, a, c, d})
    {
        out.pushBack(v);
    }
}

// The checkered ground at `deep`, the bar at `near`.
void ground(const Cell& cell, float deep, float near)
{
    za::Vector<Vertex> v;
    for (int y = 0; y < 4; y++)
    {
        for (int x = 0; x < 4; x++)
        {
            const float     t = static_cast<float>(x + y * 4) / 15.f;
            const glm::vec4 c = (x + y) % 2 ? glm::vec4{0.15f + 0.5f * t, 0.35f, 0.6f - 0.4f * t, 1.f}
                                            : glm::vec4{0.1f, 0.12f + 0.2f * t, 0.1f, 1.f};
            const glm::vec2 lo{static_cast<float>(x) * 0.5f - 1.f, static_cast<float>(y) * 0.5f - 1.f};
            quad(v, lo, lo + 0.5f, deep, c);
        }
    }
    quad(v, {0.62f, -0.9f}, {0.86f, 0.9f}, near, {0.75f, 0.7f, 0.65f, 1.f});
    draw(v, cell.flat, State{.blend = Blend::Opaque, .depthWrite = true});
}

// Two ribbons crossing, a third folding back over the first: State::once's case. uv.x across each, -1 .. 1.
[[nodiscard]] za::Vector<Vertex> ribbons(const glm::vec4& color)
{
    za::Vector<Vertex> v;
    const auto         ribbon = [&](const glm::vec2& from, const glm::vec2& to, float half, float shade)
    {
        const glm::vec2 along = glm::normalize(to - from), side = glm::vec2{-along.y, along.x} * half;
        const glm::vec4 c{color.r * shade, color.g, color.b * shade, color.a};
        const Vertex    a{{from - side, 0.5f}, {-1.f, 0.f}, c}, b{{from + side, 0.5f}, {1.f, 0.f}, c},
            d{{to - side, 0.5f}, {-1.f, 0.f}, c}, e{{to + side, 0.5f}, {1.f, 0.f}, c};
        for (const Vertex& p : {a, b, e, a, e, d})
        {
            v.pushBack(p);
        }
    };
    ribbon({-0.8f, -0.7f}, {0.8f, 0.6f}, 0.25f, 1.f);
    ribbon({-0.7f, 0.7f}, {0.8f, -0.6f}, 0.2f, 0.4f);
    ribbon({0.8f, 0.6f}, {-0.6f, -0.1f}, 0.25f, 0.7f);
    return v;
}

// ---- in the round

// A look at the origin from in front, to the right and above; `at` the distance. Quake's axes, reversed Z, no far plane.
[[nodiscard]] View lookAt(const Cell& cell, float at)
{
    View            v;
    const glm::vec3 forward = glm::normalize(glm::vec3{1.f, 0.35f, -0.4f});
    v.eye                   = forward * -at;
    v.right                 = glm::normalize(glm::cross(forward, glm::vec3{0.f, 0.f, 1.f}));
    v.up                    = glm::cross(v.right, forward);
    constexpr float zoom = 1.6f, nearest = 4.f, half = 1.f / static_cast<float>(cells);
    // Rows of the matrix: clip.x = zoom right, clip.y = zoom up (both into the cell), clip.z = nearest, clip.w = forward.
    const glm::vec3 x = v.right * (zoom * half) + forward * cell.middle.x,
                    y = v.up * (zoom * half) + forward * cell.middle.y;
    for (int i = 0; i < 3; i++)
    {
        v.viewProjection[i] = {x[i], y[i], 0.f, forward[i]};
    }
    v.viewProjection[3] = {-glm::dot(x, v.eye), -glm::dot(y, v.eye), nearest, -glm::dot(forward, v.eye)};
    return v;
}

// A cord hanging in a curve across the cell, turning as it goes.
[[nodiscard]] za::Vector<TubeRing> cord(float radius, bool worn)
{
    constexpr int        count = 28;
    za::Vector<TubeRing> rings;
    float                length = 0.f;
    glm::vec3            last{0.f};
    const auto           at = [](float t)
    { return glm::vec3{6.f * ZA_MATH_SINF(t * pi), 26.f - 52.f * t, 9.f * ZA_MATH_COSF(t * 2.f * pi)}; };
    for (int i = 0; i < count; i++)
    {
        const float     t      = static_cast<float>(i) / static_cast<float>(count - 1);
        const glm::vec3 mid    = at(t);
        const glm::vec3 along  = glm::normalize(at(t + 0.01f) - at(t - 0.01f));
        const glm::vec3 across = glm::normalize(glm::cross(along, glm::vec3{1.f, 0.f, 0.f}));
        length += i ? glm::length(mid - last) : 0.f;
        last = mid;
        TubeRing r;
        r.mid     = {mid, radius};
        r.across  = {across, 0.f};
        r.along   = {along, length};
        r.ambient = {0.55f, 0.5f, 0.45f, worn ? t : 0.f};
        r.lamp    = {0.5f * t, 0.35f * t, 0.1f, worn ? 0.6f * t : 0.f};
        r.lampDir = {glm::normalize(glm::vec3{-0.6f, 0.2f, 0.7f}), 0.f};
        rings.pushBack(r);
    }
    return rings;
}

void tube(const Cell& cell, float radius, bool worn, bool flat, float alpha, int pattern, const TubeBraid* braid)
{
    setView(lookAt(cell, 64.f));
    const za::Vector<TubeRing> rings = cord(radius, worn);
    drawTube(uploadTube(rings),
             flat ? 4 : 12,
             {0.7f, 0.55f, 0.35f},
             glm::normalize(glm::vec3{-0.5f, 0.3f, 0.8f}),
             {0.45f, 0.2f, 0.08f},
             flat,
             alpha,
             pattern,
             braid);
}

// A square rod with a waist, `length` long: BentDraw's mesh.
[[nodiscard]] za::Vector<glm::vec4> rod(float length)
{
    za::Vector<glm::vec4> v;
    constexpr int         steps  = 6;
    const auto            corner = [&](int step, int side)
    {
        const float half = step % 3 == 0 ? 3.f : 1.8f;
        const float x    = length * static_cast<float>(step) / static_cast<float>(steps);
        const int   s    = side % 4;
        v.pushBack({x, s == 0 || s == 3 ? half : -half, s < 2 ? half : -half, 0.f});
        v.pushBack({static_cast<float>(step) / static_cast<float>(steps), static_cast<float>(side) / 4.f, 0.f, 0.f});
    };
    for (int step = 0; step < steps; step++)
    {
        for (int side = 0; side < 4; side++)
        {
            corner(step, side);
            corner(step, side + 1);
            corner(step + 1, side + 1);
            corner(step, side);
            corner(step + 1, side + 1);
            corner(step + 1, side);
        }
    }
    return v;
}

void bent(const Cell& cell, const Kit& kit, bool second)
{
    View view = lookAt(cell, 64.f);
    view.fog  = second ? glm::vec4{0.5f, 0.45f, 0.4f, 0.0002f} : glm::vec4{0.f};
    view.tone = second ? 2.f : 1.f;
    setView(view);
    constexpr float       period = 15.f;
    za::Vector<glm::vec4> data   = rod(period);
    BentDraw              d{.meshVertices = static_cast<int>(data.size() / 2),
                            .curveFirst   = static_cast<int>(data.size()),
                            .samples      = 16,
                            .copies       = second ? 6 : 4,
                            .period       = period,
                            .scale        = second ? 0.6f : 1.f,
                            .skin         = kit.skin,
                            .fullbright   = second ? kit.picture : 0,
                            .light        = second ? glm::vec3{0.4f, 0.3f, 0.2f} : glm::vec3{0.9f, 0.7f, 0.6f}};
    float                 length = 0.f;
    glm::vec3             last{0.f};
    const auto            at = [](float t)
    { return glm::vec3{5.f * ZA_MATH_SINF(t * pi), 25.f - 50.f * t, 12.f - 40.f * t * (1.f - t)}; };
    for (int i = 0; i < d.samples; i++)
    {
        const float     t     = static_cast<float>(i) / static_cast<float>(d.samples - 1);
        const glm::vec3 pos   = at(t);
        const glm::vec3 along = glm::normalize(at(t + 0.01f) - at(t - 0.01f));
        const glm::vec3 side  = glm::normalize(glm::cross(glm::vec3{0.f, 0.f, 1.f}, along));
        length += i ? glm::length(pos - last) : 0.f;
        last = pos;
        data.pushBack({pos, length});
        data.pushBack({side, 0.f});
        data.pushBack({glm::cross(along, side), 0.f});
    }
    drawBent(uploadBent(data), d);
}

void particles(const Cell& cell, const Kit& kit, int kind)
{
    View view = lookAt(cell, 60.f);
    if (kind == 3)
    {
        view.viewProjection *= 0.005f; // (the same picture, 0.3 from the eye: the distances' 0 .. 1)
    }
    setView(view);
    za::Vector<ParticleInstance> all;
    for (int i = 0; i < 24; i++)
    {
        const float      t = static_cast<float>(i) / 24.f, turn = t * 6.f * pi;
        ParticleInstance p{};
        p.org = {12.f * ZA_MATH_COSF(turn), 30.f * t - 15.f + 6.f * ZA_MATH_SINF(turn * 0.7f), 14.f * ZA_MATH_SINF(turn)};
        p.half   = 2.f + 5.f * t;
        p.color  = glm::vec4{0.9f * t, 0.6f, 0.8f - 0.7f * t, 1.f} * (0.35f + 0.5f * t); // (premultiplied)
        p.vel    = {20.f * ZA_MATH_SINF(turn), 60.f, 40.f * ZA_MATH_COSF(turn)};
        p.streak = kind == 1 ? 0.08f : 0.f;
        p.cos    = ZA_MATH_COSF(turn);
        p.sin    = ZA_MATH_SINF(turn);
        p.soft   = kind == 3 ? 0.4f : 0.f;
        p.pull   = kind == 3 ? 10.f : 0.f;
        p.uv     = i % 2 ? glm::vec4{0.f, 0.f, 0.5f, 0.5f} : glm::vec4{0.f, 0.f, 1.f, 1.f};
        p.flat   = kind == 2 ? 1.f : 0.f;
        p.cell   = -1.f;
        all.pushBack(p);
    }
    // (the split's scale: the cell's pixels a unit at distance 1, lookAt's zoom)
    const ParticleSplit split{.pixelScale = 1.6f * 64.f, .largePixels = 8.f, .viewWidth = pageSize, .viewHeight = pageSize};
    drawParticles(uploadParticles(all, false),
                  kind == 3,
                  State{.shade = Shade::Texture, .blend = Blend::Premultiplied, .sceneDistances = kind == 3 ? kit.distances : 0},
                  kit.levels,
                  kind == 4   ? ParticlePass::Small
                  : kind == 5 ? ParticlePass::Large
                              : ParticlePass::All,
                  split);
}

// ---- the page

[[nodiscard]] za::U8 byte(float v)
{
    return static_cast<za::U8>(v <= 0.f ? 0.f : v >= 1.f ? 255.f : v * 255.f + 0.5f);
}

void makeKit(Kit& kit)
{
    constexpr int      size = 64;
    za::Vector<za::U8> picture, skin, distances;
    for (int y = 0; y < size; y++)
    {
        for (int x = 0; x < size; x++)
        {
            const float     u = (static_cast<float>(x) + 0.5f) / size, v = (static_cast<float>(y) + 0.5f) / size;
            const glm::vec2 c      = glm::vec2{u, v} * 2.f - 1.f;
            const bool      bright = (x / 8 + y / 8) % 2 != 0;
            for (const za::U8 b : {byte(u), za::U8(bright ? 220 : 60), byte(v), byte(1.35f - glm::length(c))})
            {
                picture.pushBack(b);
            }
            const bool lit = y / 8 % 2 == 0;
            for (const za::U8 b :
                 {za::U8(bright ? 200 : 90), byte(0.3f + 0.6f * u), byte(0.2f + 0.5f * v), za::U8(lit ? 255 : 0)})
            {
                skin.pushBack(b);
            }
        }
    }
    constexpr int half = pageSize / 2, cell = half / cells;
    for (int y = 0; y < half; y++)
    {
        for (int x = 0; x < half; x++)
        {
            distances.pushBack(byte(static_cast<float>(x % cell) / static_cast<float>(cell - 1)));
            distances.pushBack(0);
            distances.pushBack(0);
            distances.pushBack(255);
        }
    }
    kit.picture   = createTexture(size, size, picture.data(), false, "vr_gfx_selftest picture");
    kit.levels    = createTexture(size, size, picture.data(), true, "vr_gfx_selftest levels");
    kit.skin      = createTexture(size, size, skin.data(), false, "vr_gfx_selftest skin");
    kit.distances = createTexture(half, half, distances.data(), false, "vr_gfx_selftest distances");

    // The 2D canvas, before the page: begin2D is used from the window.
    static_cast<void>(kit.canvas.ensure(256, 160, RenderTargetFormat{.mipmaps = true}, "vr_gfx_selftest canvas"));
    begin2D(kit.canvas, 128, 80);
    draw2D::fill(0.f, 0.f, 128.f, 80.f, {0.04f, 0.08f, 0.05f});
    draw2D::fill(6.f, 50.f, 90.f, 8.f, {0.8f, 0.3f, 0.1f});
    draw2D::color({1.f, 0.9f, 0.5f, 0.75f});
    draw2D::text(6.f, 6.f, 16.f, "GFX 42");
    draw2D::color(glm::vec4{1.f});
    draw2D::text(6.f, 30.f, 8.f, "each shade");
    draw2D::fill(100.f, 10.f, 16.f, 60.f, {0.9f, 0.9f, 0.9f});
    end2D();
}

void freeKit(Kit& kit)
{
    for (const Texture t : {kit.picture, kit.levels, kit.skin, kit.distances})
    {
        destroyTexture(t);
    }
    kit.canvas.destroy();
}

mem::Device<StaticTriangles> kept; // (its buffer stays for the next page: gfx:: frees none)

// A shape of `shade`'s: the quad's texture coordinates are what the shade reads.
void shape(const Cell& cell, const State& state, const glm::vec4& color, Texture texture, float depth = 0.5f, float soft = 0.f)
{
    const bool centred    = state.shade == Shade::SoftEdge || (state.shade == Shade::Hologram && state.params.w > 0.5f);
    const glm::vec4    uv = state.shade == Shade::SoftEdge ? glm::vec4{-1.f, -1.f, 1.f, 1.f}
                            : centred                      ? glm::vec4{-1.f, 0.f, 1.f, 1.f}
                                                           : glm::vec4{0.f, 0.f, 1.f, 1.f};
    za::Vector<Vertex> v;
    quad(v, {-0.75f, -0.75f}, {0.75f, 0.75f}, depth, color, uv, soft);
    v[0].color *= 0.6f; // (two corners darker and thinner: the interpolation)
    v[3].color *= 0.6f;
    draw(v, cell.flat, state, texture);
}

// The screens' settings: a fixed time, some CRT, no glitch, some glow.
constexpr glm::vec4 screenParams{3.25f, 0.8f, 0.f, 0.7f};

void drawCell(const Cell& cell, Kit& kit)
{
    const int       i     = cell.index;
    const bool      round = (i >= 43 && i <= 59);
    const glm::vec4 color{0.9f, 0.65f, 0.3f, 0.7f};
    ground(cell, round ? 0.01f : 0.2f, round ? 0.5f : 0.8f);
    if (i < 30)
    {
        State s{.shade = static_cast<Shade>(i / 5), .blend = static_cast<Blend>(i % 5)};
        s.params              = s.shade == Shade::Hologram ? glm::vec4{3.25f, 0.8f, 0.f, 0.f} : screenParams;
        const bool textured   = s.shade != Shade::Color && s.shade != Shade::SoftEdge;
        const bool wantsLevel = s.shade == Shade::Screen || s.shade == Shade::Hologram;
        s.screen              = {64.f, 64.f, 0.25f};
        shape(cell, s, color, wantsLevel ? kit.levels : textured ? kit.picture : 0);
        return;
    }
    switch (i)
    {
        case 30:
            shape(cell, State{.depthTest = false}, color, 0);
            break;
        case 31:
            shape(cell, State{.depthWrite = true}, color, 0, 0.6f);
            shape(cell, State{.shade = Shade::Texture}, glm::vec4{1.f}, kit.picture, 0.5f); // (hidden)
            break;
        case 32:
            draw(ribbons(color), cell.flat, State{.shade = Shade::SoftEdge, .once = true});
            break;
        case 33:
            draw(ribbons(color), cell.flat, State{.shade = Shade::SoftEdge, .blend = Blend::Premultiplied, .once = true});
            break;
        case 34:
            draw(ribbons(color), cell.flat, State{.once = true});
            break;
        case 35:
            shape(cell,
                  State{.shade  = Shade::Screen,
                        .params = screenParams,
                        .screen = {44.f, 34.f, 1.f},
                        .frame  = {5.f, 3.f, 0.6f, 1.f},
                        .glass  = {0.05f, 0.09f, 0.06f, 0.6f},
                        .taper  = 0.8f},
                  {0.4f, 1.f, 0.5f, 1.f},
                  kit.canvas.tex);
            break;
        case 36:
            shape(cell,
                  State{.shade    = Shade::Screen,
                        .blend    = Blend::Premultiplied,
                        .params   = screenParams,
                        .screen   = {128.f, 80.f, 0.5f},
                        .inkAlpha = 0.9f},
                  {0.9f, 0.8f, 0.4f, 0.35f},
                  kit.canvas.tex);
            break;
        case 37:
            shape(cell,
                  State{.shade = Shade::Screen, .params = {7.5f, 1.f, 0.8f, 0.5f}, .screen = {128.f, 80.f, 0.5f}, .trueColor = true},
                  glm::vec4{1.f},
                  kit.canvas.tex);
            break;
        case 38:
            shape(cell,
                  State{.shade      = Shade::Screen,
                        .blend      = Blend::Opaque,
                        .depthWrite = true,
                        .params     = screenParams,
                        .screen     = {128.f, 80.f, 0.5f}},
                  {0.5f, 1.f, 0.6f, 1.f},
                  kit.canvas.tex);
            break;
        case 39:
            shape(cell,
                  State{.shade     = Shade::Screen,
                        .params    = {0.f, 0.f, 0.f, 0.f},
                        .screen    = {128.f, 80.f, 0.f},
                        .trueColor = true,
                        .lodBias   = 2.5f},
                  glm::vec4{1.f},
                  kit.levels);
            break;
        case 40:
            shape(cell,
                  State{.shade = Shade::Hologram, .blend = Blend::Premultiplied, .params = {3.25f, 0.8f, 0.f, 1.f}},
                  {0.3f, 0.8f, 1.f, 1.f},
                  kit.levels);
            break;
        case 41:
        {
            Cell nearer = cell;
            nearer.flat *= 0.4f; // (the same picture, 0.4 from the eye)
            shape(nearer,
                  State{.shade = Shade::Texture, .blend = Blend::Premultiplied, .sceneDistances = kit.distances},
                  glm::vec4{0.9f},
                  kit.picture,
                  0.5f,
                  0.45f);
            break;
        }
        case 42:
        {
            za::Vector<Vertex> v;
            quad(v, {-0.8f, -0.8f}, {-0.2f, 0.f}, 0.5f, {1.f, 0.2f, 0.2f, 1.f});
            upload(kept, v);
            draw(kept, cell.flat, State{});
            for (int k = 0; k < 40; k++)
            {
                const float t = static_cast<float>(k) / 40.f;
                quad(v, {t * 1.5f - 0.8f, t - 0.4f}, {t * 1.5f - 0.7f, t + 0.3f}, 0.5f, {t, 1.f - t, 0.4f, 0.5f});
            }
            upload(kept, v);
            draw(kept, cell.flat, State{});
            break;
        }
        case 43:
        case 44:
        case 45:
            tube(cell, 3.f, false, false, 1.f, i - 43, nullptr);
            break;
        case 46:
        case 47:
        {
            const TubeBraid braid{.strands = i == 46 ? 3 : 5, .lay = 3.2f, .relief = 0.8f, .colour = 0.5f, .parallax = i == 46};
            tube(cell, 4.f, false, false, 1.f, 3, &braid);
            break;
        }
        case 48:
        case 49:
            tube(cell, 4.f, i == 49, false, 1.f, i - 44, nullptr);
            break;
        case 50:
            tube(cell, 3.f, true, true, 1.f, 0, nullptr);
            break;
        case 51:
            tube(cell, 4.f, true, false, 0.5f, 0, nullptr);
            break;
        case 52:
        case 53:
            bent(cell, kit, i == 53);
            break;
        case 60:
            shape(cell, State{.shade = Shade::Texture, .blend = Blend::Opaque}, glm::vec4{1.f}, kit.canvas.tex);
            break;
        case 61:
        {
            za::Vector<Vertex> v;
            const char* const  text = "Ag0";
            for (int k = 0; k < 3; k++)
            {
                const glm::vec4 uv = fontGlyph(static_cast<unsigned char>(text[k]));
                const float     x  = static_cast<float>(k) * 0.5f - 0.8f;
                quad(v, {x, -0.3f}, {x + 0.5f, 0.3f}, 0.5f, {1.f, 0.9f, 0.6f, 1.f}, {uv.x, uv.w, uv.z, uv.y});
            }
            draw(v, cell.flat, State{.shade = Shade::TextureCutout}, fontTexture());
            break;
        }
        case 62:
        {
            za::Vector<Vertex> v;
            quad(v, {-0.8f, 0.1f}, {0.8f, 0.5f}, 0.5f, glm::vec4{1.f});
            quad(v, {-0.8f, -0.4f}, {-0.6f, -0.1f}, 0.5f, glm::vec4{1.f});
            draw(v, cell.flat, State{.shade = Shade::Texture}, kit.levels);
            break;
        }
        case 63:
            break;
        default:
            particles(cell, kit, i - 54);
            break;
    }
}

void drawPage()
{
    Kit kit;
    makeKit(kit);
    if (beginPage(pageSize, pageSize, {0.f, 0.f, 0.f, 1.f}))
    {
        for (int i = 0; i < cells * cells; i++)
        {
            drawCell(cellAt(i), kit);
        }
        endPage();
        Con_Printf("%s: %d cells drawn (%d x %d)\n", pageName, cells * cells, pageSize, pageSize);
    }
    freeKit(kit);
}

} // namespace

void command_f()
{
    whenDrawing(drawPage);
}

} // namespace qvr::gfx::selftest
