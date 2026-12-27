// vr_lines.cpp -- see vr_lines.hpp.

#include "vr_lines.hpp"
#include "vr_gfx.hpp"
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/mat4x4.hpp>
#include "vr_hash.hpp"
#include "vr_profile.hpp"
#include "vr_seat_dispatch.hpp"

#include "Zancle/Container/Vector.hpp"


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
struct LineBatch
{
    za::U32   counts[2]{}; // alpha, additive
    qvk_range records[2]{};
    za::U64   frame{};
    bool      ready{};
};

struct SeatLines
{
    za::Vector<Line>        queue;
    za::Vector<gfx::Vertex> surfaces[2];  // scene, xray
    LineBatch               batches[3]{}; // eye, scene, over the scene

    LineBatch& batch(bool scene, bool over)
    {
        return batches[over ? 2 : scene ? 1 : 0];
    }

    void add(const Line& line)
    {
        queue.pushBack(line);
        LineBatch& b = batch(line.scene, line.over);
        ++b.counts[line.additive];
        b.ready = false;
    }
};
// clear() empties every slot once per frame, keeping the allocated buffers.
seat::PerSeat<SeatLines, seat::Lifetime::Managed, seat::Replication::Local> seatLines;

[[nodiscard]] SeatLines& mine()
{
    return seatLines.get(seat::currentCtx());
}

} // namespace

void lineImpl(const glm::vec3& a, const glm::vec3& b, float width, const glm::vec4& colorA, const glm::vec4& colorB)
{
    mine().add({a, b, width, colorA, colorB, false});
}

void pointImpl(const glm::vec3& p, float size, const glm::vec4& color)
{
    mine().add({p, p, size, color, color, true});
}

// Premultiplied blending with no alpha adds the colour.
void glow(const glm::vec3& a, const glm::vec3& b, float width, const glm::vec4& colorA, const glm::vec4& colorB)
{
    mine().add({a, b, width, {glm::vec3{colorA}, 0.f}, {glm::vec3{colorB}, 0.f}, false, true});
}

void glowPoint(const glm::vec3& p, float size, const glm::vec4& color)
{
    mine().add({p, p, size, {glm::vec3{color}, 0.f}, {glm::vec3{color}, 0.f}, true, true});
}

void sceneLineImpl(const glm::vec3& a, const glm::vec3& b, float width, const glm::vec4& colorA, const glm::vec4& colorB)
{
    mine().add({a, b, width, colorA, colorB, false, false, true});
}

void sceneGlow(const glm::vec3& a, const glm::vec3& b, float width, const glm::vec4& colorA, const glm::vec4& colorB)
{
    mine().add({a, b, width, {glm::vec3{colorA}, 0.f}, {glm::vec3{colorB}, 0.f}, false, true, true});
}

void sceneOverLine(const glm::vec3& a, const glm::vec3& b, float width, const glm::vec4& colorA, const glm::vec4& colorB)
{
    mine().add({a, b, width, colorA, colorB, false, false, true, true});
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

void drawQueued(const glm::vec3& eye, bool scene, bool over = false)
{
    const auto& surface = mine().surfaces[!scene];
    if (!surface.empty() && !over)
    {
        gfx::draw(surface,
                  gfx::sceneViewProjection(),
                  {.shade = gfx::Shade::Color, .blend = gfx::Blend::Alpha, .depthTest = scene, .depthWrite = false});
    }
    // Each camera expands the same records. Reuse the upload for the other eye unless a line
    // was appended in between, or a load ended the frame that owns the upload.
    LineBatch& batch = mine().batch(scene, over);
    if (!batch.counts[0] && !batch.counts[1])
    {
        return;
    }
    const auto frame = qvk_frame_number();
    if (!batch.ready || batch.frame != frame)
    {
        gfx::SoftLine* dst[2]{};
        for (int i = 0; i < 2; ++i)
        {
            if (batch.counts[i])
            {
                dst[i] = gfx::beginSoftLines(batch.records[i], batch.counts[i]);
            }
        }
        for (const Line& l : mine().queue)
        {
            if (l.scene == scene && l.over == over)
            {
                *dst[l.additive]++ = {{l.a, l.width}, {l.b, l.point ? 1.f : 0.f}, l.colorA, l.colorB};
            }
        }
        batch.frame = frame;
        batch.ready = true;
    }
    gfx::drawSoftLines(batch.records[0], eye, scene && !over, false);
    gfx::drawSoftLines(batch.records[1], eye, scene && !over, true);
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
        for (LineBatch& b : l.batches)
        {
            b = {};
        }
        l.surfaces[0].clear();
        l.surfaces[1].clear();
    });
}

} // namespace qvr::lines
