// probe_mixed.cpp -- dispatches and draws in one command buffer, as a frame's stream has them, by what each of them binds.
// Written to find why lavapipe (Mesa 26.2.5) crashes when probe_passes puts several of its passes into one command buffer.
// None of these orders does it: the cause is still open (candidates: the table of textures, chains of subpasses).
// Each order is a section: run_probe.py mixed --on linux -- --only=gcg. The letters: Step.
//
// Every draw and dispatch adds a number that it reads from its own set and its own push constant; the sums say that each
// had the right ones. The deliberate fault: a sum with one dispatch left out.

#include "probe_base.hpp"

#include <algorithm>
#include <cstring>

using namespace probe;

namespace
{
constexpr uint32_t   edge = 16;
constexpr VkExtent2D size{edge, edge};

struct Push
{
    uint32_t add   = 0;
    uint32_t spare = 0;
};

struct Things
{
    Image            target;
    Image            eyes; // two layers, for the pass of two views
    Image            depth;
    Buffer           corners;
    Buffer           indices;
    VkQueryPool      times = VK_NULL_HANDLE;
    Buffer           drawn;    // what the draws read
    Buffer           computed; // what the dispatches add up
    VkPipelineLayout drawLayout     = VK_NULL_HANDLE;
    VkPipelineLayout computeLayout  = VK_NULL_HANDLE;
    VkDescriptorSet  drawSet        = VK_NULL_HANDLE;
    VkDescriptorSet  computeSet     = VK_NULL_HANDLE;
    VkPipeline       drawPipeline   = VK_NULL_HANDLE; // reads its set
    VkPipeline       barePipeline   = VK_NULL_HANDLE; // the same layout, reads no set
    VkPipeline       eyesPipeline    = VK_NULL_HANDLE; // reads its set, draws two views
    VkPipeline       indexedPipeline = VK_NULL_HANDLE; // the same, from a vertex and an index buffer
    VkPipeline       deepPipeline    = VK_NULL_HANDLE; // the same, with depth and stencil
    VkPipeline       computePipeline = VK_NULL_HANDLE;
};

/// What an order's letters stand for.
enum class Step : char
{
    draw     = 'g', // reads its set
    bare     = 'b', // reads none, and binds none
    eyes     = 'm', // a pass of two views
    indexed  = 'i', // the same with a vertex and an index buffer
    deep     = 'd', // the same with depth and stencil
    dispatch = 'c',
    time     = 't',
};

void draw(Base& base, VkCommandBuffer cmd, const Things& things, Step step)
{
    const bool   eyes   = step == Step::eyes || step == Step::indexed || step == Step::deep;
    const Target depth{.view = things.depth.view};
    const Image& target = eyes ? things.eyes : things.target;
    base.barrier(cmd, target, use::colour, use::colour); // (after the draw before)

    if (step == Step::deep)
    {
        base.barrier(cmd, things.depth, use::depth, use::depth);
    }

    base.beginRendering(cmd, size, {{.view = target.view}}, 
                        {.depth    = step == Step::deep ? &depth : nullptr,
                         .stencil  = step == Step::deep ? &depth : nullptr,
                         .viewMask = eyes ? 0b11u : 0u});
    vkCmdBindPipeline(cmd,
                      VK_PIPELINE_BIND_POINT_GRAPHICS,
                      step == Step::eyes      ? things.eyesPipeline
                      : step == Step::indexed ? things.indexedPipeline
                      : step == Step::deep    ? things.deepPipeline
                      : step == Step::draw    ? things.drawPipeline
                                              : things.barePipeline);

    if (step != Step::bare)
    {
        vkCmdBindDescriptorSets(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, things.drawLayout, 0, 1, &things.drawSet, 0, nullptr);
    }

    const Push push{.add = 10};
    vkCmdPushConstants(cmd, things.drawLayout, VK_SHADER_STAGE_ALL, 0, sizeof(push), &push);

    if (step == Step::indexed)
    {
        constexpr VkDeviceSize zero = 0;
        vkCmdBindVertexBuffers(cmd, 0, 1, &things.corners.buffer, &zero);
        vkCmdBindIndexBuffer(cmd, things.indices.buffer, 0, VK_INDEX_TYPE_UINT16);
        vkCmdDrawIndexed(cmd, 3, 1, 0, 0, 0);
    }
    else
    {
        vkCmdDraw(cmd, 3, 1, 0, 0);
    }

    base.endRendering(cmd);
}

void dispatch(VkCommandBuffer cmd, const Things& things)
{
    const VkMemoryBarrier2 order{.sType         = VK_STRUCTURE_TYPE_MEMORY_BARRIER_2,
                                 .srcStageMask  = VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT,
                                 .srcAccessMask = VK_ACCESS_2_MEMORY_WRITE_BIT,
                                 .dstStageMask  = VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT,
                                 .dstAccessMask = VK_ACCESS_2_MEMORY_READ_BIT | VK_ACCESS_2_MEMORY_WRITE_BIT};
    const VkDependencyInfo info{.sType = VK_STRUCTURE_TYPE_DEPENDENCY_INFO, .memoryBarrierCount = 1, .pMemoryBarriers = &order};
    vkCmdPipelineBarrier2(cmd, &info);

    const Push push{.add = 7};
    vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_COMPUTE, things.computePipeline);
    vkCmdBindDescriptorSets(cmd, VK_PIPELINE_BIND_POINT_COMPUTE, things.computeLayout, 0, 1, &things.computeSet, 0, nullptr);
    vkCmdPushConstants(cmd, things.computeLayout, VK_SHADER_STAGE_ALL, 0, sizeof(push), &push);
    vkCmdDispatch(cmd, 1, 1, 1);
    vkCmdPipelineBarrier2(cmd, &info);
}
} // namespace

int main(int argc, char** argv)
{
    Base   base{argc, argv, {.name = "mixed"}};
    Things things;
    things.target = base.makeImage({.width = edge, .height = edge, .usage = colourTarget | copySource, .name = "target"});
    things.eyes   = base.makeImage(
        {.width = edge, .height = edge, .layers = 2, .usage = colourTarget | copySource, .array = true, .name = "eyes"});

    things.depth  = base.makeImage({.format = VK_FORMAT_D32_SFLOAT_S8_UINT,
                                    .width  = edge,
                                    .height = edge,
                                    .layers = 2,
                                    .usage  = depthTarget,
                                    .array  = true,
                                    .name   = "depth"});

    constexpr std::array<float, 6>    corners{-1, -1, 3, -1, -1, 3};
    constexpr std::array<uint16_t, 4> indices{0, 1, 2, 0};
    things.corners = base.makeBuffer(sizeof(corners), VK_BUFFER_USAGE_VERTEX_BUFFER_BIT, Mem::gpu, "corners");
    things.indices = base.makeBuffer(sizeof(indices), VK_BUFFER_USAGE_INDEX_BUFFER_BIT, Mem::gpu, "indices");
    base.write(things.corners, corners.data(), sizeof(corners));
    base.write(things.indices, indices.data(), sizeof(indices));

    constexpr uint32_t          mostTimes = 64;
    const VkQueryPoolCreateInfo poolInfo{.sType      = VK_STRUCTURE_TYPE_QUERY_POOL_CREATE_INFO,
                                         .queryType  = VK_QUERY_TYPE_TIMESTAMP,
                                         .queryCount = mostTimes};
    PROBE_VK(vkCreateQueryPool(base.device, &poolInfo, nullptr, &things.times));
    base.atExit([&base, pool = things.times] { vkDestroyQueryPool(base.device, pool, nullptr); });

    constexpr uint32_t    three = 3;
    const VkDeviceSize    bytes = 256;
    std::vector<uint32_t> zeros(bytes / 4, 0);
    things.drawn    = base.makeBuffer(bytes, VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT, Mem::gpu, "drawn");
    things.computed = base.makeBuffer(bytes, VK_BUFFER_USAGE_STORAGE_BUFFER_BIT, Mem::gpu, "computed");
    base.write(things.drawn, &three, sizeof(three));

    const VkDescriptorSetLayout drawSet    = base.makeSetLayout({{.binding = 0, .type = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER}});
    const VkDescriptorSetLayout computeSet = base.makeSetLayout({{.binding = 0, .type = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER}});
    things.drawLayout                      = base.makePipelineLayout({drawSet}, sizeof(Push));
    things.computeLayout                   = base.makePipelineLayout({computeSet}, sizeof(Push));
    things.drawSet                         = base.makeSet(drawSet);
    things.computeSet                      = base.makeSet(computeSet);
    base.bind(things.drawSet, 0, VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER, things.drawn);
    base.bind(things.computeSet, 0, VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, things.computed);
    things.drawPipeline    = base.makeGraphics({.layout  = things.drawLayout,
                                                .vert    = "probe_mixed.vert",
                                                .frag    = "probe_mixed.frag",
                                                .colours = {things.target.desc.format}});
    things.barePipeline    = base.makeGraphics({.layout  = things.drawLayout,
                                                .vert    = "probe_mixed.vert",
                                                .frag    = "probe_mixed.frag.bare",
                                                .colours = {things.target.desc.format}});
    things.eyesPipeline    = base.makeGraphics({.layout   = things.drawLayout,
                                                .vert     = "probe_mixed.vert",
                                                .frag     = "probe_mixed.frag",
                                                .colours  = {things.eyes.desc.format},
                                                .viewMask = 0b11});
    GraphicsDesc desc{.layout   = things.drawLayout,
                      .vert     = "probe_mixed.vert",
                      .frag     = "probe_mixed.frag",
                      .colours  = {things.eyes.desc.format},
                      .viewMask = 0b11};
    desc.depth = desc.stencil = things.depth.desc.format;
    desc.depthTest = desc.depthWrite = true;
    things.deepPipeline              = base.makeGraphics(desc);
    desc.depth = desc.stencil = VK_FORMAT_UNDEFINED;
    desc.depthTest = desc.depthWrite = false;
    desc.vert                        = "probe_mixed.vert.fed";
    desc.vertexBindings              = {{.binding = 0, .stride = 8}};
    desc.vertexAttributes            = {{.location = 0, .binding = 0, .format = VK_FORMAT_R32G32_SFLOAT}};
    things.indexedPipeline           = base.makeGraphics(desc);
    things.computePipeline = base.makeCompute({.layout = things.computeLayout, .shader = "probe_mixed.comp"});

    base.run([&](VkCommandBuffer cmd)
    {
        base.barrier(cmd, things.target, use::nothing, use::colour);
        base.barrier(cmd, things.eyes, use::nothing, use::colour);
        base.barrier(cmd, things.depth, use::nothing, use::depth);
    });

    for (const char* order : {"c",   "g",    "b",   "cc",  "gg",  "cb", "bc", "bcb", "cbc", "cg",   "gc",   "gcg",  "cgc",
                              "gcgcgc", "m", "mm", "mg", "gm", "mc", "cm", "mcm", "cmc", "tgt", "tct", "tmt", "tmtct", "tctmt",
                              "i", "ii", "ic", "ci", "ici", "cic", "tctit", "d", "dd", "dc", "cd", "dcd", "cdc", "tctdt", "id", "di"})
    {
        if (!base.section(order))
        {
            continue;
        }

        const auto run = [&](const std::string& what)
        {
            base.write(things.computed, zeros.data(), bytes);
            base.run([&](VkCommandBuffer cmd)
            {
                uint32_t time = 0;
                vkCmdResetQueryPool(cmd, things.times, 0, mostTimes);

                for (const char letter : what)
                {
                    switch (const Step step{letter})
                    {
                        case Step::dispatch: dispatch(cmd, things); break;
                        case Step::time:
                            vkCmdWriteTimestamp2(cmd, VK_PIPELINE_STAGE_2_BOTTOM_OF_PIPE_BIT, things.times, time++);
                            break;
                        default: draw(base, cmd, things, step);
                    }
                }
            });

            uint32_t sum = 0;
            std::memcpy(&sum, base.read(things.computed, sizeof(sum), 0).data(), sizeof(sum));
            return sum;
        };

        const std::string what  = order;
        const uint32_t    sum   = run(what);
        const uint32_t    count = static_cast<uint32_t>(std::count(what.begin(), what.end(), 'c'));
        check("mixed: the dispatches' sum, " + what, sum == count * 7, "%u, not %u", sum, count * 7);

        if (what.find_first_of("mid") != std::string::npos)
        {
            const Pixels right = base.readImage(things.eyes, use::colour, {.layer = 1});
            check("mixed: the second view's colour, " + what,
                  right.is(3, 5, {13.f / 255.f, 0, 0, 1}, 0.4f / 255.f),
                  "%s",
                  right.text(3, 5).c_str());
        }

        if (what.find_first_of("gb") != std::string::npos)
        {
            const Pixels pixels = base.readImage(things.target, use::colour);
            const float  wanted = (what[what.find_last_of("gb")] == 'g' ? 13.f : 10.f) / 255.f;
            check("mixed: the last draw's colour, " + what, pixels.is(3, 5, {wanted, 0, 0, 1}, 0.4f / 255.f), "%s", pixels.text(3, 5).c_str());
        }

        if (what == "cc")
        {
            fault("mixed: a missing dispatch is noticed", run("c") != count * 7);
        }
    }

    return base.finish();
}
