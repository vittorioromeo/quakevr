// vr_lines.cpp -- see vr_lines.hpp.

#include "vr_lines.hpp"
#include "vr_gfx.hpp"
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/mat4x4.hpp>
#include <glm/geometric.hpp>
#include "vr_hash.hpp"
#include "vr_profile.hpp"
#include "vr_seat_dispatch.hpp"

#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Fabs.hpp"


namespace qvr::lines
{
namespace
{

struct Line
{
    glm::vec3 a, b;
    float     width;
    glm::vec4 colorA, colorB;
    bool      point;
    bool      additive{false};
    bool      scene{false}; // depth-tested, in the scene's translucent pass (drawInScene)
    bool      over{false};  // of the scene's: not depth-tested (sceneOverLine)
};

// splitfix3: one queue a seat (each seat's pass queues its own and draws its own: one for all, seat 2's tile drew seat
// 1's lines again, his flatscreen Show Hit Zones round seat 2's own eye). What is queued outside the seats' passes is
// seat 1's (the frame's setup: a headset's, one seat).
struct SeatLines
{
    za::Vector<Line>        queue;
    za::Vector<gfx::Vertex> surfaces[2]; // scene, xray
};
// clear() empties every slot once per frame, keeping the allocated buffers.
seat::PerSeat<SeatLines, seat::Lifetime::Managed, seat::Replication::Local> seatLines;

[[nodiscard]] SeatLines& mine()
{
    return seatLines.get(seat::currentCtx());
}

// Blended over the scene [0], added onto it [1]; uv -1..1 across the width (and along a point):
// the soft edge.
za::Vector<gfx::Vertex> vertices[2];

void quad(za::Vector<gfx::Vertex>& out, const glm::vec3 (&p)[4], const glm::vec4 (&c)[4], const glm::vec2 (&uv)[4])
{
    for (int i : {0, 1, 2, 0, 2, 3})
    {
        out.pushBack({p[i], uv[i], c[i]});
    }
}

} // namespace

void lineImpl(const glm::vec3& a, const glm::vec3& b, float width, const glm::vec4& colorA, const glm::vec4& colorB)
{
    mine().queue.pushBack({a, b, width, colorA, colorB, false});
}

void pointImpl(const glm::vec3& p, float size, const glm::vec4& color)
{
    mine().queue.pushBack({p, p, size, color, color, true});
}

// Premultiplied blending with no alpha adds the colour.
void glow(const glm::vec3& a, const glm::vec3& b, float width, const glm::vec4& colorA, const glm::vec4& colorB)
{
    mine().queue.pushBack({a, b, width, {glm::vec3{colorA}, 0.f}, {glm::vec3{colorB}, 0.f}, false, true});
}

void glowPoint(const glm::vec3& p, float size, const glm::vec4& color)
{
    mine().queue.pushBack({p, p, size, {glm::vec3{color}, 0.f}, {glm::vec3{color}, 0.f}, true, true});
}

void sceneLineImpl(const glm::vec3& a, const glm::vec3& b, float width, const glm::vec4& colorA, const glm::vec4& colorB)
{
    mine().queue.pushBack({a, b, width, colorA, colorB, false, false, true});
}

void sceneGlow(const glm::vec3& a, const glm::vec3& b, float width, const glm::vec4& colorA, const glm::vec4& colorB)
{
    mine().queue.pushBack({a, b, width, {glm::vec3{colorA}, 0.f}, {glm::vec3{colorB}, 0.f}, false, true, true});
}

void sceneOverLine(const glm::vec3& a, const glm::vec3& b, float width, const glm::vec4& colorA, const glm::vec4& colorB)
{
    mine().queue.pushBack({a, b, width, colorA, colorB, false, false, true, true});
}

void triangleImpl(const glm::vec3& a, const glm::vec3& b, const glm::vec3& c, const glm::vec4& color, bool xray)
{
    auto& out = mine().surfaces[xray];
    out.pushBack({a, {}, color});
    out.pushBack({b, {}, color});
    out.pushBack({c, {}, color});
}

za::U64 digest(int& count)
{
    za::U64 h = hashBytesSeed;
    for (const Line& l : mine().queue)
    {
        const float f[] =
            {l.a.x,
             l.a.y,
             l.a.z,
             l.b.x,
             l.b.y,
             l.b.z,
             l.width,
             l.colorA.x,
             l.colorA.y,
             l.colorA.z,
             l.colorA.w,
             l.colorB.x,
             l.colorB.y,
             l.colorB.z,
             l.colorB.w,
             static_cast<float>((l.point ? 1 : 0) + (l.additive ? 2 : 0) + (l.scene ? 4 : 0) + (l.over ? 8 : 0))};
        h = hashBytes(h, f, sizeof(f));
    }
    count = static_cast<int>(mine().queue.size());
    return h;
}

namespace
{

// The queue's lines of the scene's (or not) into `vertices`, facing `eye`, and drawn: depth-tested in the scene, but
// those `over` it.
void drawQueued(const glm::vec3& eye, bool scene, bool over = false)
{
    const auto& surface = mine().surfaces[!scene];
    if (!surface.empty() && !over)
    {
        gfx::draw(surface,
                  gfx::sceneViewProjection(),
                  {.shade = gfx::Shade::Color, .blend = gfx::Blend::Alpha, .depthTest = scene, .depthWrite = false});
    }
    vertices[0].clear();
    vertices[1].clear();
    for (const Line& l : mine().queue)
    {
        if (l.scene != scene || l.over != over)
        {
            continue;
        }
        za::Vector<gfx::Vertex>& out = vertices[l.additive];
        if (l.point)
        {
            // A disc facing the eye.
            const glm::vec3 toEye = glm::normalize(eye - l.a);
            const glm::vec3 side  = glm::normalize(
                glm::cross(toEye, za::fabs(toEye.z) < 0.99f ? glm::vec3{0.f, 0.f, 1.f} : glm::vec3{1.f, 0.f, 0.f}));
            const glm::vec3 up = glm::cross(side, toEye);
            const float     r  = l.width * 0.5f;
            quad(out,
                 {l.a - side * r - up * r, l.a + side * r - up * r, l.a + side * r + up * r, l.a - side * r + up * r},
                 {l.colorA, l.colorA, l.colorA, l.colorA},
                 {{-1.f, -1.f}, {1.f, -1.f}, {1.f, 1.f}, {-1.f, 1.f}});
            continue;
        }

        // A ribbon along the line, turned to face the eye.
        const glm::vec3 dir  = l.b - l.a;
        glm::vec3       side = glm::cross(dir, eye - (l.a + l.b) * 0.5f);
        if (glm::length(side) < 1e-4f)
        {
            continue;
        }
        side = glm::normalize(side) * (l.width * 0.5f);
        quad(out,
             {l.a - side, l.b - side, l.b + side, l.a + side},
             {l.colorA, l.colorB, l.colorB, l.colorA},
             {{0.f, -1.f}, {0.f, -1.f}, {0.f, 1.f}, {0.f, 1.f}});
    }

    if (vertices[0].empty() && vertices[1].empty())
    {
        return;
    }
    const glm::mat4 viewProjection = gfx::sceneViewProjection();
    if (!vertices[0].empty())
    {
        gfx::draw(vertices[0],
                  viewProjection,
                  {.shade        = gfx::Shade::SoftEdge,
                   .blend        = gfx::Blend::Alpha,
                   .depthTest    = scene && !over,
                   .depthWrite   = false,
                   .flatModelFov = true}); // (the laser, a gun's arcs)
    }
    if (!vertices[1].empty())
    {
        gfx::draw(vertices[1],
                  viewProjection,
                  {.shade        = gfx::Shade::SoftEdge,
                   .blend        = gfx::Blend::Premultiplied,
                   .depthTest    = scene && !over,
                   .depthWrite   = false,
                   .flatModelFov = true});
    }
}

} // namespace

void drawInEye(const glm::vec3& eye)
{
    QVR_GPU_PROFILE("lines");
    if (mine().queue.empty() && mine().surfaces[1].empty())
    {
        return;
    }
    drawQueued(eye, false);
}

void drawInScene()
{
    if (mine().queue.empty() && mine().surfaces[0].empty())
    {
        return;
    }
    QVR_GPU_PROFILE("scene lines");
    glm::vec3 eye, right, up;
    gfx::sceneCamera(eye, right, up);
    drawQueued(eye, true);
    drawQueued(eye, true, true);
}

void clear()
{
    seatLines.forEachStored([](int, SeatLines& l)
    {
        l.queue.clear();
        l.surfaces[0].clear();
        l.surfaces[1].clear();
    });
}

} // namespace qvr::lines
