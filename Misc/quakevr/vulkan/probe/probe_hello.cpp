// probe_hello.cpp -- the probes' own test (probe_base.hpp): draws a triangle offscreen, reads it back and checks every
// pixel; copies, samples and clears each kind of image; times a workload whose answer is known; and, under the
// validation layer, makes mistakes on purpose to see that they are reported.
//
// What it settles beside that:
//   facing      which VkFrontFace is the game's glFrontFace(GL_CW), with a viewport that goes down and one that goes up
//               (docs/vr-port/archive/vulkan/MAP_GAPS.md 1.3)
//   validation  that this layer's synchronisation validation reports a missing barrier (archive/vulkan/MAP_TESTS.md 6.1), between
//               commands and between submissions, and through which ways of reaching a buffer or an image; and what
//               GPU-assisted validation adds (run_probe.py --gpu-assisted)
//   timestamps  which stage a GPU timestamp must name to be written after a dispatch

#include "probe_base.hpp"

#include <array>
#include <chrono>
#include <cstdlib>
#include <cstring>
#include <thread>

using namespace probe;

namespace
{
constexpr uint32_t   targetSize = 64;
constexpr VkExtent2D targetArea{targetSize, targetSize};

/// probe_hello.vert's.
struct Push
{
    float offset[2] = {0.f, 0.f};
    float size      = 1.9f; // the long edge runs between pixel centres, never through one
    float depth     = 0.5f;
};

struct Draw
{
    Push        push;
    VkFrontFace front   = VK_FRONT_FACE_COUNTER_CLOCKWISE;
    bool        flipped = false; // a viewport that goes up
};

class Triangle
{
public:
    explicit Triangle(Base& theBase) : base{theBase}
    {
        target   = base.makeImage({.width  = targetSize,
                                   .height = targetSize,
                                   .usage  = colourTarget | copySource | VK_IMAGE_USAGE_SAMPLED_BIT,
                                   .name   = "triangle"});
        layout   = base.makePipelineLayout({}, sizeof(Push));
        pipeline = base.makeGraphics(
            {.layout  = layout,
             .vert    = "probe_hello.vert",
             .frag    = "probe_hello.frag",
             .colours = {target.desc.format},
             .dynamic = {VK_DYNAMIC_STATE_FRONT_FACE}});
    }

    /// Clears to opaque black and draws, with the target in `use` before (its content dropped) and after.
    void record(VkCommandBuffer cmd, const Draw& draw, VkImageLayout imageLayout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL) const
    {
        base.beginRendering(cmd,
                            targetArea,
                            {{.view = target.view, .clear = {{{0.f, 0.f, 0.f, 1.f}}}, .layout = imageLayout}});
        Base::setViewport(cmd, targetArea, draw.flipped);
        vkCmdSetFrontFace(cmd, draw.front);
        vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, pipeline);
        vkCmdPushConstants(cmd, layout, VK_SHADER_STAGE_ALL, 0, sizeof(Push), &draw.push);
        vkCmdDraw(cmd, 3, 1, 0, 0);
        base.endRendering(cmd);
    }

    [[nodiscard]] Pixels draw(const Draw& draw) const
    {
        base.run([&](VkCommandBuffer cmd)
        {
            base.barrier(cmd, target, use::nothing, use::colour);
            record(cmd, draw);
        });

        return base.readImage(target, use::colour);
    }

    Image            target;
    VkPipelineLayout layout   = VK_NULL_HANDLE;
    VkPipeline       pipeline = VK_NULL_HANDLE;

private:
    Base& base;
};

/// How many pixels are not what the triangle of Push{}, drawn with a viewport that goes down, puts there.
[[nodiscard]] uint32_t wrongPixels(const Pixels& pixels, float front)
{
    uint32_t wrong = 0;

    for (uint32_t y = 0; y < pixels.height; ++y)
    {
        for (uint32_t x = 0; x < pixels.width; ++x)
        {
            const float px     = static_cast<float>(x) + 0.5f;
            const float py     = static_cast<float>(y) + 0.5f;
            const bool  inside = px + py < Push{}.size * targetSize * 0.5f;
            const Colour wanted = inside ? Colour{px / targetSize, py / targetSize, front, 1.f} : Colour{0.f, 0.f, 0.f, 1.f};
            wrong += pixels.is(x, y, wanted) ? 0 : 1;
        }
    }

    return wrong;
}

void testTriangle(Base& base, const Triangle& triangle)
{
    const Pixels   pixels = triangle.draw({});
    const float    front  = pixels.at(2, 2)[2]; // (which face it is: testFacing)
    const uint32_t wrong  = wrongPixels(pixels, front);
    check("triangle: every pixel",
          wrong == 0,
          "%u of %u wrong, the corner is %s",
          wrong,
          targetSize * targetSize,
          pixels.text(0, 0).c_str());
    base.savePng("hello_triangle", pixels);

    // One pixel to the right.
    Draw shifted;
    shifted.push.offset[0]      = 2.f / targetSize;
    const uint32_t wrongShifted = wrongPixels(triangle.draw(shifted), front);
    fault("triangle: one pixel off", wrongShifted > 0, "%u wrong", wrongShifted);
}

void testFacing(const Triangle& triangle)
{
    // The triangle runs counterclockwise with y up, as OpenGL sees it: the back of glFrontFace(GL_CW).
    const auto isFront = [&](VkFrontFace front, bool flipped)
    {
        const Pixels pixels = triangle.draw({.front = front, .flipped = flipped});
        return pixels.at(2, flipped ? targetSize - 3 : 2)[2] > 0.5f;
    };

    for (const bool flipped : {false, true})
    {
        const bool clockwise        = isFront(VK_FRONT_FACE_CLOCKWISE, flipped);
        const bool counterClockwise = isFront(VK_FRONT_FACE_COUNTER_CLOCKWISE, flipped);

        check(flipped ? "facing: one of the two, viewport up" : "facing: one of the two, viewport down",
              clockwise != counterClockwise,
              "clockwise %d, counterclockwise %d",
              clockwise,
              counterClockwise);

        // The front of GL_CW is the other winding, so the face that makes this triangle the back.
        value(flipped ? "GL_CW with a negative viewport height" : "GL_CW with a positive viewport height",
              clockwise ? "VK_FRONT_FACE_COUNTER_CLOCKWISE" : "VK_FRONT_FACE_CLOCKWISE");
    }
}

/// A texel that tells where it was written: mip, layer and slice.
[[nodiscard]] std::vector<uint8_t> marked(uint32_t texels, uint32_t mark)
{
    std::vector<uint8_t> data(static_cast<size_t>(texels) * 4);

    for (uint32_t i = 0; i < texels; ++i)
    {
        const uint8_t texel[4] = {static_cast<uint8_t>(20 * mark + 10), static_cast<uint8_t>(i & 0xFF), 77, 255};
        std::memcpy(&data[static_cast<size_t>(i) * 4], texel, 4);
    }

    return data;
}

[[nodiscard]] float markOf(uint32_t mark)
{
    return static_cast<float>(20 * mark + 10) / 255.f;
}

void testImages(Base& base)
{
    struct Kind
    {
        const char* name;
        ImageDesc   desc;
        uint32_t    sampled; // the mark probe_hello_sample.comp should see
    };

    constexpr VkImageUsageFlags usage = sampledImage | copySource | copyTarget;
    const std::array<Kind, 4>   kinds{
        {{"2D with mips", {.width = 16, .height = 16, .mips = 3, .usage = usage}, 1},
         {"2D array", {.width = 16, .height = 16, .layers = 4, .usage = usage}, 2},
         {"3D", {.width = 16, .height = 16, .depth = 4, .usage = usage}, 3},
         {"cube", {.width = 16, .height = 16, .layers = 6, .usage = usage, .cube = true}, 4}}};

    const VkSampler sampler = base.makeSampler(
        {.filter = VK_FILTER_NEAREST, .mip = VK_SAMPLER_MIPMAP_MODE_NEAREST, .address = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE});
    constexpr VkDescriptorType  texture   = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
    const VkDescriptorSetLayout setLayout = base.makeSetLayout(
        {{0, texture}, {1, texture}, {2, texture}, {3, texture}, {4, VK_DESCRIPTOR_TYPE_STORAGE_BUFFER}});
    const VkPipelineLayout layout   = base.makePipelineLayout({setLayout});
    const VkPipeline       pipeline = base.makeCompute({.layout = layout, .shader = "probe_hello_sample.comp"});
    const VkDescriptorSet  set      = base.makeSet(setLayout);
    const Buffer           result   = base.makeBuffer(4 * 16, VK_BUFFER_USAGE_STORAGE_BUFFER_BIT);
    base.bind(set, 4, VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, result);

    uint32_t binding = 0;

    for (const Kind& kind : kinds)
    {
        const Image image = base.makeImage(kind.desc);
        Use         last  = use::nothing;

        // Mips, layers and slices numbered on: each kind has more than one of only one of them.
        const uint32_t parts  = kind.desc.mips * kind.desc.layers * kind.desc.depth;
        const auto     region = [&](uint32_t part)
        {
            return Region{.mip   = kind.desc.mips > 1 ? part : 0,
                          .layer = kind.desc.layers > 1 ? part : 0,
                          .z     = kind.desc.depth > 1 ? part : 0};
        };

        for (uint32_t part = 0; part < parts; ++part)
        {
            const uint32_t             size = kind.desc.width >> region(part).mip;
            const std::vector<uint8_t> data = marked(size * size, part);
            base.writeImage(image, data.data(), data.size(), last, use::sampled, region(part));
            last = use::sampled;
        }

        uint32_t wrong = 0;

        for (uint32_t part = 0; part < parts; ++part)
        {
            const Pixels pixels = base.readImage(image, use::sampled, region(part));
            wrong += pixels.data == marked(pixels.width * pixels.height, part) ? 0 : 1;
        }

        check(textOf("image, %s: written and read", kind.name), wrong == 0, "%u of %u parts wrong", wrong, parts);

        const Pixels other = base.readImage(image, use::sampled, region(1));
        fault(textOf("image, %s: the wrong part", kind.name), other.data != marked(other.width * other.height, 0));

        base.bind(set, binding++, texture, image.view, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL, sampler);
    }

    base.run([&](VkCommandBuffer cmd)
    {
        vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_COMPUTE, pipeline);
        vkCmdBindDescriptorSets(cmd, VK_PIPELINE_BIND_POINT_COMPUTE, layout, 0, 1, &set, 0, nullptr);
        vkCmdDispatch(cmd, 1, 1, 1);
    });

    std::array<Colour, 4>      seen;
    const std::vector<uint8_t> bytes = base.read(result);
    std::memcpy(seen.data(), bytes.data(), sizeof(seen));

    for (size_t i = 0; i < kinds.size(); ++i)
    {
        const float wanted = markOf(kinds[i].sampled);
        check(textOf("image, %s: sampled", kinds[i].name),
              std::abs(seen[i][0] - wanted) < 0.002f,
              "%.4f, wanted %.4f",
              static_cast<double>(seen[i][0]),
              static_cast<double>(wanted));
    }
}

/// A multisampled transient target resolved into a plain one, and a depth-stencil target.
void testTargets(Base& base, const Triangle& triangle)
{
    const uint32_t samples = 4;
    const VkFormat colour  = VK_FORMAT_R8G8B8A8_UNORM;
    const Image    many    = base.makeImage(
        {.format    = colour,
         .width     = targetSize,
         .height    = targetSize,
         .samples   = samples,
         .usage     = colourTarget,
         .transient = true,
         .name      = "multisampled"});
    const Image one = base.makeImage(
        {.format = colour, .width = targetSize, .height = targetSize, .usage = colourTarget | copySource, .name = "resolved"});

    const VkPipeline pipeline = base.makeGraphics(
        {.layout  = triangle.layout,
         .vert    = "probe_hello.vert",
         .frag    = "probe_hello.frag",
         .samples = samples,
         .colours = {colour}});

    base.run([&](VkCommandBuffer cmd)
    {
        const Push push{};
        base.barrier(cmd, many, use::nothing, use::colour);
        base.barrier(cmd, one, use::nothing, use::colour);
        base.beginRendering(cmd,
                            targetArea,
                            {{.view    = many.view,
                              .store   = VK_ATTACHMENT_STORE_OP_DONT_CARE,
                              .clear   = {{{0.f, 0.f, 0.f, 1.f}}},
                              .resolve = one.view}});
        vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, pipeline);
        vkCmdPushConstants(cmd, triangle.layout, VK_SHADER_STAGE_ALL, 0, sizeof(push), &push);
        vkCmdDraw(cmd, 3, 1, 0, 0);
        base.endRendering(cmd);
    });

    // Along the long edge pixels are covered in part: their x is less than a covered pixel's, and not 0.
    const auto partly = [](const Pixels& pixels)
    {
        uint32_t count = 0;

        for (uint32_t y = 1; y < pixels.height; ++y)
        {
            for (uint32_t x = 1; x < pixels.width; ++x)
            {
                const float red = pixels.at(x, y)[0];
                count += red > 0.f && red < (static_cast<float>(x) + 0.5f) / targetSize - 0.01f ? 1 : 0;
            }
        }

        return count;
    };

    const uint32_t soft = partly(base.readImage(one, use::colour));
    const uint32_t hard = partly(triangle.draw({}));
    check("multisampled: resolved edge", soft >= 20, "%u pixels covered in part", soft);
    fault("multisampled: no samples, no soft edge", hard == 0, "%u pixels covered in part", hard);

    value("transient image: lazily allocated memory", many.lazy ? "yes" : "no");
    value("transient image: bytes needed", static_cast<double>(many.memory.size), "B");
    value("transient image: bytes committed after a frame", static_cast<double>(base.committed(many)), "B");

    // Depth and stencil: cleared, then the triangle written over the clear.
    ImageDesc depthDesc{.format = VK_FORMAT_D24_UNORM_S8_UINT,
                        .width  = targetSize,
                        .height = targetSize,
                        .usage  = depthTarget | copySource,
                        .name   = "depth"};

    if (!base.canMake(depthDesc)) // (AMD, lavapipe)
    {
        depthDesc.format = VK_FORMAT_D32_SFLOAT_S8_UINT;
    }

    const Image            depth = base.makeImage(depthDesc);
    const VkStencilOpState mark{.passOp      = VK_STENCIL_OP_REPLACE,
                                .compareOp   = VK_COMPARE_OP_ALWAYS,
                                .compareMask = 0xFF,
                                .writeMask   = 0xFF,
                                .reference   = 9};
    const VkPipeline       depthOnly = base.makeGraphics(
        {.layout       = triangle.layout,
         .vert         = "probe_hello.vert",
         .depthTest    = true,
         .depthWrite   = true,
         .stencilTest  = true,
         .stencilFront = mark,
         .stencilBack  = mark,
         .depth        = depthDesc.format,
         .stencil      = depthDesc.format});

    base.run([&](VkCommandBuffer cmd)
    {
        const Push   push{};
        const Target target{.view = depth.view, .clear = {.depthStencil = {0.25f, 3}}};
        base.barrier(cmd, depth, use::nothing, use::depth);
        base.beginRendering(cmd, targetArea, {}, {.depth = &target, .stencil = &target});
        vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, depthOnly);
        vkCmdPushConstants(cmd, triangle.layout, VK_SHADER_STAGE_ALL, 0, sizeof(push), &push);
        vkCmdDraw(cmd, 3, 1, 0, 0);
        base.endRendering(cmd);
    });

    const Pixels   depths   = base.readImage(depth, use::depth);
    const Pixels   stencils = base.readImage(depth, use::depth, {.aspect = VK_IMAGE_ASPECT_STENCIL_BIT});
    constexpr auto far      = targetSize - 1;
    check("depth: drawn and cleared",
          depths.is(2, 2, {0.5f, 0.f, 0.f, 1.f}) && depths.is(far, far, {0.25f, 0.f, 0.f, 1.f}),
          "%s and %s in %s",
          depths.text(2, 2).c_str(),
          depths.text(far, far).c_str(),
          formatName(depthDesc.format));
    check("stencil: drawn and cleared",
          *stencils.raw(2, 2) == 9 && *stencils.raw(far, far) == 3,
          "%u and %u",
          *stencils.raw(2, 2),
          *stencils.raw(far, far));
}

void testBuffers(Base& base)
{
    std::vector<uint32_t> numbers(1000);

    for (uint32_t i = 0; i < numbers.size(); ++i)
    {
        numbers[i] = i * 2654435761u;
    }

    const size_t bytes = numbers.size() * sizeof(uint32_t);

    for (const auto& [name, where] :
         {std::pair{"gpu", Mem::gpu},
          std::pair{"upload", Mem::upload},
          std::pair{"staging", Mem::staging},
          std::pair{"readback", Mem::readback}})
    {
        Buffer buffer = base.makeBuffer(bytes, VK_BUFFER_USAGE_STORAGE_BUFFER_BIT, where, name);
        base.write(buffer, numbers.data(), bytes);
        const std::vector<uint8_t> back = base.read(buffer);
        check(textOf("buffer, %s: written and read", name), std::memcmp(back.data(), numbers.data(), bytes) == 0);

        const std::vector<uint8_t> shifted = base.read(buffer, bytes - 4, 4);
        fault(textOf("buffer, %s: four bytes off", name), std::memcmp(shifted.data(), numbers.data(), bytes - 4) != 0);

        const uint32_t type = buffer.memory.type;
        value(textOf("buffer, %s: memory type", name), static_cast<double>(type));
        base.destroy(buffer);
    }
}

void testTimes(Base& base)
{
    const uint32_t size = static_cast<uint32_t>(
        base.option("size", base.properties.deviceType == VK_PHYSICAL_DEVICE_TYPE_CPU ? 256 : 1024));
    const uint32_t steps  = static_cast<uint32_t>(base.option("steps", 64));
    const Image    target = base.makeImage({.width = size, .height = size, .usage = colourTarget, .name = "timed"});
    const VkPipelineLayout layout = base.makePipelineLayout({}, sizeof(Push));
    const VkPipeline       heavy  = base.makeGraphics(
        {.layout    = layout,
         .vert      = "probe_hello.vert",
         .frag      = "probe_hello_heavy.frag",
         .constants = {{0, steps}},
         .blend     = {alphaBlend()},
         .colours   = {target.desc.format}});

    base.run([&](VkCommandBuffer cmd) { base.barrier(cmd, target, use::nothing, use::colour); });

    // The whole target, `layers` times over.
    const auto cover = [&](uint32_t layers)
    {
        return [&, layers](VkCommandBuffer cmd)
        {
            const Push push{.size = 4.f};
            base.beginRendering(cmd, {size, size}, {{.view = target.view}});
            vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, heavy);
            vkCmdPushConstants(cmd, layout, VK_SHADER_STAGE_ALL, 0, sizeof(push), &push);
            vkCmdDraw(cmd, 3, layers, 0, 0);
            base.endRendering(cmd);
        };
    };

    const std::vector<Timing>
        times = base.measure("cover", {{"4 layers", cover(4)}, {"4 layers again", cover(4)}, {"8 layers", cover(8)}});

    if (base.properties.deviceType == VK_PHYSICAL_DEVICE_TYPE_CPU)
    {
        value("times: judged", "no: a CPU's other work decides"); // (seen on lavapipe: the same work, 0.45 to 2.26 times)
        return;
    }

    // The same work must look the same, twice the work about twice as slow.
    check("times: the same work",
          times[1].ratio.median > 0.9 && times[1].ratio.median < 1.1,
          "ratio %.3f (%.3f to %.3f)",
          times[1].ratio.median,
          times[1].ratio.p10,
          times[1].ratio.p90);
    fault("times: twice the work",
          times[2].ratio.median > 1.6 && times[2].ratio.median < 2.4,
          "ratio %.3f (%.3f to %.3f)",
          times[2].ratio.median,
          times[2].ratio.p10,
          times[2].ratio.p90);
}

/// What a timestamp waits for. By the specification one at ALL_COMMANDS is written when all commands before it have
/// ended. Whether it is: eight times the work has to take longer, by about as much, between two of them.
void testTimestamps(Base& base)
{
    const uint32_t              size = 512;
    const VkDescriptorSetLayout set  = base.makeSetLayout({{.binding = 0, .type = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER}});
    const VkPipelineLayout      layout = base.makePipelineLayout({set}, sizeof(Push));
    const VkPipeline            loop   = base.makeCompute({.layout = layout, .shader = "base_canary.comp"});
    const VkDescriptorSet       bound  = base.makeSet(set);
    const Image target = base.makeImage({.width = size, .height = size, .usage = colourTarget, .name = "stamped"});
    base.bind(bound,
              0,
              VK_DESCRIPTOR_TYPE_STORAGE_BUFFER,
              base.makeBuffer(4096, VK_BUFFER_USAGE_STORAGE_BUFFER_BIT, Mem::gpu, "stamped"));
    const VkPipeline heavy = base.makeGraphics(
        {.layout    = layout,
         .vert      = "probe_hello.vert",
         .frag      = "probe_hello_heavy.frag",
         .constants = {{0, 64}},
         .blend     = {alphaBlend()},
         .colours   = {target.desc.format}});
    base.run([&](VkCommandBuffer cmd) { base.barrier(cmd, target, use::nothing, use::colour); });

    const auto dispatch = [&](VkCommandBuffer cmd, uint32_t times)
    {
        const uint32_t loops = 4096 * times;
        vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_COMPUTE, loop);
        vkCmdBindDescriptorSets(cmd, VK_PIPELINE_BIND_POINT_COMPUTE, layout, 0, 1, &bound, 0, nullptr);
        vkCmdPushConstants(cmd, layout, VK_SHADER_STAGE_ALL, 0, sizeof(loops), &loops);
        vkCmdDispatch(cmd, 1, 1, 1);
    };
    const auto draw = [&](VkCommandBuffer cmd, uint32_t times)
    {
        const Push push{.size = 4.f};
        base.beginRendering(cmd, {size, size}, {{.view = target.view}});
        vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, heavy);
        vkCmdPushConstants(cmd, layout, VK_SHADER_STAGE_ALL, 0, sizeof(push), &push);
        vkCmdDraw(cmd, 3, 2 * times, 0, 0);
        base.endRendering(cmd);
    };

    struct Way
    {
        const char*           name;
        VkPipelineStageFlags2 stage;
        bool                  waits; // behind a barrier from everything to everything
    };
    const auto look = [&](const char* what, const auto& work, VkPipelineStageFlags2 ownStage)
    {
        const std::array<Way, 5>
            ways{Way{"at BOTTOM_OF_PIPE behind a barrier", VK_PIPELINE_STAGE_2_BOTTOM_OF_PIPE_BIT, true}, // (Timestamps' own)
                 Way{"at BOTTOM_OF_PIPE", VK_PIPELINE_STAGE_2_BOTTOM_OF_PIPE_BIT, false},
                 Way{"at ALL_COMMANDS behind a barrier", VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT, true},
                 Way{"at ALL_COMMANDS", VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT, false},
                 Way{"at the work's own stage", ownStage, false}};
        const uint32_t                                    sizes[] = {1, 8};
        std::array<std::array<std::vector<double>, 2>, 5> gpu;
        std::array<std::array<std::vector<double>, 2>, 5> wall;
        Timestamps                                        stamps{base, 1};

        for (int again = 0; again < 9; ++again)
        {
            for (size_t size8 = 0; size8 < 2; ++size8)
            {
                for (size_t w = 0; w < ways.size(); ++w)
                {
                    stamps.reset();
                    const auto start = std::chrono::steady_clock::now();
                    base.run([&](VkCommandBuffer cmd)
                    {
                        stamps.begin(cmd, 0);
                        work(cmd, sizes[size8]);

                        if (ways[w].waits)
                        {
                            base.barrier(cmd, use::anything, use::anything);
                        }

                        stamps.bare(cmd, 0, true, ways[w].stage);
                    });
                    wall[w][size8].push_back(
                        std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now() - start).count());
                    gpu[w][size8].push_back(stamps.microseconds(0));
                }
            }
        }

        for (size_t w = 0; w < ways.size(); ++w)
        {
            const Spread one   = spreadOf(gpu[w][0]);
            const Spread eight = spreadOf(gpu[w][1]);
            const double grows = eight.median / std::max(one.median, 0.001);
            const bool   sees  = grows > 2.5; // (1 when it doesn't, 8 less the fixed costs when it does)
            Line{"value"}
                .add("name", textOf("a timestamp %s sees the end of a %s", ways[w].name, what))
                .add("value", sees ? "yes" : "no")
                .add("us", one.median)
                .add("us_8_times_the_work", eight.median)
                .add("p10", eight.p10)
                .add("p90", eight.p90)
                .add("wall_us_8_times_the_work", spreadOf(wall[w][1]).median)
                .add("runs", 9);

            if (w == 0)
            {
                check(textOf("timestamps: a %s, as Timestamps does it", what),
                      sees,
                      "8 times the work, %.2f times the time",
                      grows);
            }
        }
    };
    look("dispatch", dispatch, VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT);
    look("rendering", draw, VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT);
}

////////////////////////////////////////////////////////////
// Mistakes on purpose, for the validation layer.

/// Mistakes of the API's use: a call's arguments, and an image that isn't in the layout a command says.
void testCoreValidation(Base& base, const Triangle& triangle)
{
    {
        const ExpectMessages      expected{base, "VUID-VkSamplerCreateInfo-maxLod-01973"};
        const VkSamplerCreateInfo info{.sType = VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO, .minLod = 2.f, .maxLod = 1.f};
        VkSampler                 sampler = VK_NULL_HANDLE;
        PROBE_VK(vkCreateSampler(base.device, &info, nullptr, &sampler));
        vkDestroySampler(base.device, sampler, nullptr);
        fault("validation: a sampler whose lod range is empty", expected.count() > 0, "%s", expected.first().c_str());
    }

    (void)triangle.draw({}); // leaves the target in the colour layout

    {
        const ExpectMessages expected{base, "oldLayout"};
        const ExpectMessages older{base, "to be in layout"}; // (how the layer 1.4.363 says it, at the next draw)
        base.run([&](VkCommandBuffer cmd) { base.barrier(cmd, triangle.target, use::copyFrom, use::colour); });
        fault("validation: a barrier from a layout the image isn't in",
              expected.count() + older.count() > 0,
              "%s%s",
              expected.first().c_str(),
              older.first().c_str());
    }
}

/// Races. All layouts are right and named rightly, so only synchronisation validation can object.
void testSyncValidation(Base& base, const Triangle& triangle)
{
    constexpr const char* hazard  = "SYNC-HAZARD";
    constexpr Use         writing = in(use::colour, VK_IMAGE_LAYOUT_GENERAL);
    constexpr Use         reading = in(use::copyFrom, VK_IMAGE_LAYOUT_GENERAL);
    const Buffer          copy    = base.makeBuffer(targetSize * targetSize * 4, 0, Mem::readback, "copy");

    const auto draw = [&](VkCommandBuffer cmd)
    {
        base.barrier(cmd, triangle.target, use::nothing, writing);
        triangle.record(cmd, {}, VK_IMAGE_LAYOUT_GENERAL);
    };

    const auto read = [&](VkCommandBuffer cmd)
    {
        const VkBufferImageCopy region{.imageSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1},
                                       .imageExtent      = {targetSize, targetSize, 1}};
        vkCmdCopyImageToBuffer(cmd, triangle.target.image, VK_IMAGE_LAYOUT_GENERAL, copy.buffer, 1, &region);
        base.barrier(cmd, use::copyTo, use::host);
    };

    const auto hazards = [&](const std::function<void()>& work, std::string& text)
    {
        const ExpectMessages expected{base, hazard};
        work();
        text = expected.first();
        return expected.count();
    };

    std::string text;

    // Between two commands of one command buffer.
    const uint32_t with = hazards(
        [&]
    {
        base.run([&](VkCommandBuffer cmd)
        {
            draw(cmd);
            base.barrier(cmd, triangle.target, writing, reading);
            read(cmd);
        });
    },
        text);
    check("sync validation: silent with the barrier", with == 0, "%s", text.c_str());

    const uint32_t without = hazards(
        [&]
    {
        base.run([&](VkCommandBuffer cmd)
        {
            draw(cmd);
            read(cmd);
        });
    },
        text);
    fault("sync validation: drawn, then copied without a barrier", without > 0, "%s", text.c_str());

    // Between two submissions, nobody waiting for the first: once while it runs, once when it has long ended, once when
    // it has long ended and the program has asked its timeline semaphore (as a renderer does to reuse command buffers,
    // and Base::begin with it). The layer takes that answer for a synchronisation, and is silent from then on.
    const VkDescriptorSetLayout busySet = base.makeSetLayout({{.binding = 0, .type = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER}});
    const VkPipelineLayout busyLayout   = base.makePipelineLayout({busySet}, sizeof(uint32_t));
    const VkPipeline       busyPipeline = base.makeCompute({.layout = busyLayout, .shader = "base_canary.comp"});
    const VkDescriptorSet  busyBound    = base.makeSet(busySet);
    base.bind(busyBound,
              0,
              VK_DESCRIPTOR_TYPE_STORAGE_BUFFER,
              base.makeBuffer(4096, VK_BUFFER_USAGE_STORAGE_BUFFER_BIT, Mem::gpu, "busy"));

    const auto apart = [&](uint32_t steps, int pauseMs, bool ask)
    {
        return hazards(
            [&]
        {
            const VkCommandBuffer first = base.begin();
            draw(first);
            vkCmdBindPipeline(first, VK_PIPELINE_BIND_POINT_COMPUTE, busyPipeline);
            vkCmdBindDescriptorSets(first, VK_PIPELINE_BIND_POINT_COMPUTE, busyLayout, 0, 1, &busyBound, 0, nullptr);
            vkCmdPushConstants(first, busyLayout, VK_SHADER_STAGE_ALL, 0, sizeof(steps), &steps);
            vkCmdDispatch(first, 1, 1, 1);
            const VkCommandBuffer second = base.begin();
            read(second);
            (void)base.submit(first);
            std::this_thread::sleep_for(std::chrono::milliseconds{pauseMs});

            if (ask)
            {
                uint64_t value = 0;
                PROBE_VK(vkGetSemaphoreCounterValue(base.device, base.queues[0].timeline, &value));
            }

            base.wait(base.submit(second));
        },
            text);
    };
    const uint32_t running = apart(1u << 21, 0, false);
    fault("sync validation: the same across two submissions, the first still running", running > 0, "%s", text.c_str());

    constexpr int tries = 5;

    for (const bool ask : {false, true})
    {
        int found = 0;

        for (int again = 0; again < tries; ++again)
        {
            found += apart(1, 100, ask) > 0 ? 1 : 0;
        }

        Line{"value"}
            .add("name",
                 textOf("sync validation: the same, the first ended 100 ms ago, %s: reported",
                        ask ? "its semaphore asked" : "nobody asked"))
            .add("value", found)
            .add("of", tries);
    }

    const uint32_t waited = hazards(
        [&]
    {
        base.run(draw);
        base.run(read);
    },
        text);
    value("sync validation: messages when the CPU waited in between, still no barrier", static_cast<double>(waited));

    // Two dispatches that write one buffer, by three ways to reach it.
    constexpr VkDescriptorType storage = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER;
    constexpr uint32_t         slots   = 8;
    const Buffer numbers = base.makeBuffer(64 * 4, VK_BUFFER_USAGE_STORAGE_BUFFER_BIT, Mem::gpu, "numbers");

    struct TouchPush
    {
        VkDeviceAddress numbers;
        uint32_t        index;
        uint32_t        padding;
    };

    const auto touch = [&](const char* name, const char* shader, const Binding& binding)
    {
        const VkDescriptorSetLayout setLayout = base.makeSetLayout({binding});
        const VkPipelineLayout      layout    = base.makePipelineLayout({setLayout}, sizeof(TouchPush));
        const VkPipeline            pipeline  = base.makeCompute({.layout = layout, .shader = shader});
        const VkDescriptorSet       set       = base.makeSet(setLayout);
        const TouchPush             push{.numbers = numbers.address, .index = binding.count - 1, .padding = 0};
        base.bind(set, 0, storage, numbers, push.index);

        const auto twice = [&](bool barrier)
        {
            return hazards(
                [&]
            {
                base.run([&](VkCommandBuffer cmd)
                {
                    vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_COMPUTE, pipeline);
                    vkCmdBindDescriptorSets(cmd, VK_PIPELINE_BIND_POINT_COMPUTE, layout, 0, 1, &set, 0, nullptr);
                    vkCmdPushConstants(cmd, layout, VK_SHADER_STAGE_ALL, 0, sizeof(push), &push);
                    vkCmdDispatch(cmd, 1, 1, 1);

                    if (barrier)
                    {
                        base.barrier(cmd, use::compute, use::compute);
                    }

                    vkCmdDispatch(cmd, 1, 1, 1);
                });
            },
                text);
        };

        const uint32_t with = twice(true);
        check(textOf("sync validation: silent with the barrier, %s", name), with == 0, "%s", text.c_str());
        const bool seen = twice(false) > 0;
        value(textOf("sync validation follows a buffer reached %s", name), seen ? "yes" : "no");
        return seen;
    };

    const bool touched = touch("as a plain descriptor", "probe_hello_touch.comp", {.binding = 0, .type = storage});
    fault("sync validation: two dispatches, one storage buffer", touched, "%s", text.c_str());

    if (base.has("descriptorBindingStorageBufferUpdateAfterBind") && base.has("descriptorBindingPartiallyBound"))
    {
        const VkDescriptorBindingFlags bindless = VK_DESCRIPTOR_BINDING_UPDATE_AFTER_BIND_BIT |
                                                  VK_DESCRIPTOR_BINDING_PARTIALLY_BOUND_BIT;
        (void)touch("by index in a bindless array",
                    "probe_hello_touch.comp.array",
                    {.binding = 0, .type = storage, .count = slots, .flags = bindless});
    }

    (void)touch("by its address", "probe_hello_touch.comp.address", {.binding = 0, .type = storage});

    // Drawn, then sampled by a dispatch: the renderer's own case.
    constexpr VkDescriptorType texture = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
    const VkSampler            sampler = base.makeSampler({});

    const auto look = [&](const char* name, const char* shader, const Binding& binding)
    {
        const VkDescriptorSetLayout setLayout = base.makeSetLayout({{.binding = 0, .type = storage}, binding});
        const VkPipelineLayout      layout    = base.makePipelineLayout({setLayout}, sizeof(uint32_t));
        const VkPipeline            pipeline  = base.makeCompute({.layout = layout, .shader = shader});
        const VkDescriptorSet       set       = base.makeSet(setLayout);
        const uint32_t              index     = binding.count - 1;
        base.bind(set, 0, storage, numbers);
        base.bind(set, 1, texture, triangle.target.view, VK_IMAGE_LAYOUT_GENERAL, sampler, index);

        const auto sample = [&](bool barrier)
        {
            return hazards(
                [&]
            {
                base.run([&](VkCommandBuffer cmd)
                {
                    draw(cmd);

                    if (barrier)
                    {
                        base.barrier(cmd, triangle.target, writing, in(use::sampled, VK_IMAGE_LAYOUT_GENERAL));
                    }

                    vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_COMPUTE, pipeline);
                    vkCmdBindDescriptorSets(cmd, VK_PIPELINE_BIND_POINT_COMPUTE, layout, 0, 1, &set, 0, nullptr);
                    vkCmdPushConstants(cmd, layout, VK_SHADER_STAGE_ALL, 0, sizeof(index), &index);
                    vkCmdDispatch(cmd, 1, 1, 1);
                });
            },
                text);
        };

        const uint32_t with = sample(true);
        check(textOf("sync validation: silent with the barrier, an image %s", name), with == 0, "%s", text.c_str());
        const bool seen = sample(false) > 0;
        value(textOf("sync validation follows an image sampled %s", name), seen ? "yes" : "no");
        return seen;
    };

    const bool looked = look("through a plain descriptor", "probe_hello_look.comp", {.binding = 1, .type = texture});
    fault("sync validation: drawn, then sampled without a barrier", looked, "%s", text.c_str());

    if (base.has("descriptorBindingSampledImageUpdateAfterBind") && base.has("descriptorBindingPartiallyBound"))
    {
        const VkDescriptorBindingFlags bindless = VK_DESCRIPTOR_BINDING_UPDATE_AFTER_BIND_BIT |
                                                  VK_DESCRIPTOR_BINDING_PARTIALLY_BOUND_BIT;
        (void)look("by index in a bindless array",
                   "probe_hello_look.comp.array",
                   {.binding = 1, .type = texture, .count = slots, .flags = bindless});
    }
}

/// What only GPU-assisted validation can see: reads behind a buffer's end. (A descriptor that was never written isn't
/// tried: a GPU may answer that with a lost device.)
void testGpuAssisted(Base& base)
{
    constexpr VkDescriptorType  storage   = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER;
    const VkDescriptorSetLayout setLayout = base.makeSetLayout({{.binding = 0, .type = storage}});
    const VkPipelineLayout      layout    = base.makePipelineLayout({setLayout}, 16);
    const VkDescriptorSet       set       = base.makeSet(setLayout);
    const Buffer numbers = base.makeBuffer(64 * 4, VK_BUFFER_USAGE_STORAGE_BUFFER_BIT, Mem::gpu, "short");
    base.bind(set, 0, storage, numbers);

    const auto messages = [&](const char* shader, std::string& text)
    {
        const VkPipeline      pipeline = base.makeCompute({.layout = layout, .shader = shader});
        const ExpectMessages  expected{base, "VUID-"};
        const VkDeviceAddress push[2] = {numbers.address, 0};
        base.run([&](VkCommandBuffer cmd)
        {
            vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_COMPUTE, pipeline);
            vkCmdBindDescriptorSets(cmd, VK_PIPELINE_BIND_POINT_COMPUTE, layout, 0, 1, &set, 0, nullptr);
            vkCmdPushConstants(cmd, layout, VK_SHADER_STAGE_ALL, 0, sizeof(push), push);
            vkCmdDispatch(cmd, 1, 1, 1);
        });
        text = expected.first();
        return expected.count();
    };

    std::string text;
    const auto  silent = [&](const char* name, const char* shader)
    {
        const uint32_t count = messages(shader, text);
        check(name, count == 0, "%s", text.c_str());
    };
    const auto spoken = [&](const char* name, const char* shader)
    {
        const uint32_t count = messages(shader, text);
        fault(name, count > 0, "%s", text.c_str());
    };
    silent("gpu-assisted: silent inside the buffer", "probe_hello_touch.comp");
    spoken("gpu-assisted: behind a storage buffer's end", "probe_hello_touch.comp.beyond");
    silent("gpu-assisted: silent inside, by address", "probe_hello_touch.comp.address");
    spoken("gpu-assisted: behind the end, by address", "probe_hello_touch.comp.address_beyond");
}
} // namespace

int main(int argc, char** argv)
{
    Base           base{argc, argv, {.name = "hello"}};
    const Triangle triangle{base};

    if (base.section("triangle"))
    {
        testTriangle(base, triangle);
    }

    if (base.section("facing"))
    {
        testFacing(triangle);
    }

    if (base.section("images"))
    {
        testImages(base);
    }

    if (base.section("targets"))
    {
        testTargets(base, triangle);
    }

    if (base.section("buffers"))
    {
        testBuffers(base);
    }

    if (base.section("timestamps"))
    {
        testTimestamps(base);
    }

    if (base.section("times"))
    {
        testTimes(base);
    }

    if (base.section("validation"))
    {
        if (base.validated)
        {
            testCoreValidation(base, triangle);
            testSyncValidation(base, triangle);

            if (const char* const gpu = std::getenv("VK_LAYER_GPUAV_ENABLE"); gpu != nullptr && std::strcmp(gpu, "1") == 0)
            {
                testGpuAssisted(base);
            }
        }
        else
        {
            value("validation layer", "not there");
        }
    }

    return base.finish();
}
