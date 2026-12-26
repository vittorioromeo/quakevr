// probe_pro.cpp -- the faults that others report of the Adreno 650 (Quest Pro, Quest 2), each as a small case that is
// right or wrong, and what its driver says of itself that `cmd gpu vkjson` leaves out (CAPS.md, "Adreno 650").
//
//   caps    features and properties of the extensions, subgroups, density map
//   samples sample shading with MSAA: many small overlapping cut-out quads, every colour between 0.3 and 0.6, on 0.45:
//           whatever is darker or brighter afterwards is a speckle (PPSSPP pull 23373)
//   uber    a large shader that declares eight textures and picks by branches: which texture came out (Godot 126410)
//   pushes  CPU time of 1000 draws, by how each gets its descriptors: pushed (textures, buffers, by a template), a ready
//           set, a set written on the spot, a set with other offsets. For probe_passes' `record`, where a draw with three
//           pushed textures takes 3.8 us on this chip and 0.57 us on the Quest 3
//
// The third reported fault, the crash with a density map that the program makes itself (Godot 102780), is what
// probe_passes' sections density, chain, follow and msaa do all the time.

#include "probe_base.hpp"

#include <cmath>
#include <cstdio>
#include <cstring>

#ifdef __linux__
    #include <sched.h>
#endif

using namespace probe;

namespace
{
constexpr uint32_t edge = 1024;

struct Push
{
    uint32_t pick[4]  = {}; // uber: albedo's texture, the second one's, switches, the draw; samples: grid, instances, -, -
    float    place[4] = {}; // uber: the quad's corner and size
};

[[nodiscard]] uint32_t noise(uint32_t seed)
{
    seed = (seed ^ 61u) ^ (seed >> 16);
    seed *= 9u;
    seed ^= seed >> 4;
    seed *= 0x27d4eb2du;
    return seed ^ (seed >> 15);
}

////////////////////////////////////////////////////////////
void testCaps(Base& base)
{
    const auto yes = [](VkBool32 on) { return on != 0 ? "yes" : "no"; };
    const auto& map = base.supported.densityMap;
    const auto& two = base.supported.densityMap2;
    const auto& p   = base.densityMapProperties;
    const auto& p2  = base.densityMap2Properties;
    const auto& off = base.densityMapOffsetProperties;
    value("caps, fragmentDensityMap", yes(map.fragmentDensityMap));
    value("caps, fragmentDensityMapDynamic", yes(map.fragmentDensityMapDynamic));
    value("caps, fragmentDensityMapNonSubsampledImages", yes(map.fragmentDensityMapNonSubsampledImages));
    value("caps, fragmentDensityMapDeferred", yes(two.fragmentDensityMapDeferred));
    value("caps, fragmentDensityMapOffset", yes(base.supported.densityMapOffset.fragmentDensityMapOffset));
    value("caps, density texel sizes",
          textOf("%ux%u to %ux%u",
                 p.minFragmentDensityTexelSize.width,
                 p.minFragmentDensityTexelSize.height,
                 p.maxFragmentDensityTexelSize.width,
                 p.maxFragmentDensityTexelSize.height));
    value("caps, fragmentDensityInvocations", yes(p.fragmentDensityInvocations));
    value("caps, density map 2",
          textOf("subsampledLoads %s, subsampledCoarseReconstructionEarlyAccess %s, maxSubsampledArrayLayers %u, "
                 "maxDescriptorSetSubsampledSamplers %u",
                 yes(p2.subsampledLoads),
                 yes(p2.subsampledCoarseReconstructionEarlyAccess),
                 p2.maxSubsampledArrayLayers,
                 p2.maxDescriptorSetSubsampledSamplers));
    value("caps, density offset granularity",
          textOf("%ux%u", off.fragmentDensityOffsetGranularity.width, off.fragmentDensityOffsetGranularity.height));
    value("caps, shading rate",
          textOf("pipeline %s, primitive %s, attachment %s",
                 yes(base.supported.shadingRate.pipelineFragmentShadingRate),
                 yes(base.supported.shadingRate.primitiveFragmentShadingRate),
                 yes(base.supported.shadingRate.attachmentFragmentShadingRate)));

    std::string operations;
    const std::pair<VkSubgroupFeatureFlagBits, const char*> names[] = {{VK_SUBGROUP_FEATURE_BASIC_BIT, "basic"},
                                                                       {VK_SUBGROUP_FEATURE_VOTE_BIT, "vote"},
                                                                       {VK_SUBGROUP_FEATURE_ARITHMETIC_BIT, "arithmetic"},
                                                                       {VK_SUBGROUP_FEATURE_BALLOT_BIT, "ballot"},
                                                                       {VK_SUBGROUP_FEATURE_SHUFFLE_BIT, "shuffle"},
                                                                       {VK_SUBGROUP_FEATURE_SHUFFLE_RELATIVE_BIT, "shuffle_relative"},
                                                                       {VK_SUBGROUP_FEATURE_CLUSTERED_BIT, "clustered"},
                                                                       {VK_SUBGROUP_FEATURE_QUAD_BIT, "quad"}};

    for (const auto& [bit, name] : names)
    {
        operations += (base.properties11.subgroupSupportedOperations & bit) != 0 ? textOf("%s ", name) : "";
    }

    value("caps, subgroup", textOf("size %u, stages 0x%x, %s", base.properties11.subgroupSize,
                                   base.properties11.subgroupSupportedStages, operations.c_str()));

    VkPhysicalDeviceSubgroupSizeControlProperties sizes{.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SUBGROUP_SIZE_CONTROL_PROPERTIES};
    VkPhysicalDeviceDescriptorIndexingProperties  indexing{
         .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DESCRIPTOR_INDEXING_PROPERTIES,
         .pNext = &sizes};
    VkPhysicalDevicePushDescriptorProperties push{.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PUSH_DESCRIPTOR_PROPERTIES,
                                                  .pNext = &indexing};
    VkPhysicalDeviceTimelineSemaphoreProperties timeline{.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_TIMELINE_SEMAPHORE_PROPERTIES,
                                                         .pNext = &push};
    VkPhysicalDeviceProvokingVertexPropertiesEXT provoking{
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PROVOKING_VERTEX_PROPERTIES_EXT,
        .pNext = &timeline};
    VkPhysicalDeviceProperties2 all{.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PROPERTIES_2, .pNext = &provoking};
    vkGetPhysicalDeviceProperties2(base.gpu, &all);
    value("caps, subgroup sizes",
          textOf("%u to %u, required in stages 0x%x", sizes.minSubgroupSize, sizes.maxSubgroupSize, sizes.requiredSubgroupSizeStages));
    value("caps, non-uniform indexing is native",
          textOf("images %s, storage buffers %s, uniform buffers %s, storage images %s; quad divergent implicit lod %s, robust with "
                 "update after bind %s",
                 yes(indexing.shaderSampledImageArrayNonUniformIndexingNative),
                 yes(indexing.shaderStorageBufferArrayNonUniformIndexingNative),
                 yes(indexing.shaderUniformBufferArrayNonUniformIndexingNative),
                 yes(indexing.shaderStorageImageArrayNonUniformIndexingNative),
                 yes(indexing.quadDivergentImplicitLod),
                 yes(indexing.robustBufferAccessUpdateAfterBind)));
    value("caps, pushed descriptors", push.maxPushDescriptors);
    value("caps, timeline difference", textOf("%llu", static_cast<unsigned long long>(timeline.maxTimelineSemaphoreValueDifference)));
    value("caps, provoking vertex",
          textOf("a mode a pipeline %s, transform feedback keeps the order %s",
                 yes(provoking.provokingVertexModePerPipeline),
                 yes(provoking.transformFeedbackPreservesTriangleFanProvokingVertex)));
}

////////////////////////////////////////////////////////////
void testSamples(Base& base)
{
    constexpr VkDescriptorType both = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
    constexpr uint32_t         size = 128;

    // Leaves: noise between 0.3 and 0.6, holes of alpha 0 in between, with all mip levels alike (one level: the plainest case).
    const auto makeLeaves = [&](bool dots)
    {
        std::vector<uint8_t> data(size_t{size} * size * 4);

        for (uint32_t i = 0; i < size * size; ++i)
        {
            const uint32_t x = i % size;
            const uint32_t y = i / size;

            for (uint32_t c = 0; c < 3; ++c)
            {
                data[i * 4 + c] = static_cast<uint8_t>(77 + noise(i * 3 + c) % 77);
            }

            data[i * 4 + 3] = noise((x / 5) * 131 + (y / 5)) % 3 == 0 ? 0 : 255;

            if (dots && i % 977 == 0)
            {
                data[i * 4] = data[i * 4 + 1] = data[i * 4 + 2] = data[i * 4 + 3] = 255;
            }
        }

        const Image image = base.makeImage({.width = size, .height = size, .usage = sampledImage | copyTarget, .name = "leaves"});
        base.writeImage(image, data.data(), data.size(), use::nothing, use::sampled);
        return image;
    };

    const Image                 clean  = makeLeaves(false);
    const Image                 dotted = makeLeaves(true);
    const VkSampler             linear = base.makeSampler({});
    const VkDescriptorSetLayout sets   = base.makeSetLayout({{0, both}});
    const VkPipelineLayout      layout = base.makePipelineLayout({sets}, sizeof(Push));
    const VkDescriptorSet       good   = base.makeSet(sets);
    const VkDescriptorSet       bad    = base.makeSet(sets);
    base.bind(good, 0, both, clean.view, use::sampled.layout, linear);
    base.bind(bad, 0, both, dotted.view, use::sampled.layout, linear);

    struct Kind
    {
        std::string name;
        std::string frag;
        bool        shading  = true;
        bool        blend    = false;
        bool        coverage = false;
    };

    const std::vector<Kind> kinds{{"off, discard", "probe_pro.frag.leaves", false},
                                  {"on, discard", "probe_pro.frag.leaves"},
                                  {"on, discard, blended", "probe_pro.frag.leaves", true, true},
                                  {"on, alpha to coverage", "probe_pro.frag.covered", true, false, true},
                                  {"by a `sample` input, discard", "probe_pro.frag.leaves_sample", false},
                                  {"by gl_SampleID, discard", "probe_pro.frag.leaves_id", false},
                                  {"on, solid", "probe_pro.frag.solid"},
                                  {"on, discard, medium precision", "probe_pro.frag.leaves_medium"}};

    for (const uint32_t samples : {2u, 4u})
    {
        const Image colour = base.makeImage({.width = edge, .height = edge, .samples = samples, .usage = colourTarget, .transient = true, .name = "samples"});
        const Image depth  = base.makeImage({.format    = VK_FORMAT_D24_UNORM_S8_UINT,
                                             .width     = edge,
                                             .height    = edge,
                                             .samples   = samples,
                                             .usage     = depthTarget,
                                             .transient = true,
                                             .name      = "samples' depth"});
        const Image shown  = base.makeImage({.width = edge, .height = edge, .usage = colourTarget | copySource, .name = "resolved"});

        for (const Kind& kind : kinds)
        {
            const VkPipeline pipeline = base.makeGraphics({.layout          = layout,
                                                           .vert            = "probe_pro.vert.leaves",
                                                           .frag            = kind.frag,
                                                           .samples         = samples,
                                                           .sampleShading   = kind.shading,
                                                           .alphaToCoverage = kind.coverage,
                                                           .depthTest       = true,
                                                           .depthWrite      = true,
                                                           .blend = {kind.blend ? alphaBlend() : opaque()},
                                                           .colours         = {colour.desc.format},
                                                           .depth           = depth.desc.format,
                                                           .stencil         = depth.desc.format});

            const auto draw = [&](VkDescriptorSet set)
            {
                base.run([&](VkCommandBuffer cmd)
                {
                    base.barrier(cmd, colour, use::nothing, use::colour);
                    base.barrier(cmd, depth, use::nothing, use::depth);
                    base.barrier(cmd, shown, use::nothing, use::colour);
                    const Target far{.view = depth.view, .store = VK_ATTACHMENT_STORE_OP_DONT_CARE};
                    base.beginRendering(cmd,
                                        {edge, edge},
                                        {{.view    = colour.view,
                                          .store   = VK_ATTACHMENT_STORE_OP_DONT_CARE,
                                          .clear   = {.color = {{0.45f, 0.45f, 0.45f, 1.f}}},
                                          .resolve = shown.view}},
                                        {.depth = &far, .stencil = &far});
                    vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, pipeline);
                    vkCmdBindDescriptorSets(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, layout, 0, 1, &set, 0, nullptr);

                    for (uint32_t batch = 0; batch < 16; ++batch) // (several draws, 6000 quads in all)
                    {
                        const Push push{.pick = {batch, 375, 0, 0}};
                        vkCmdPushConstants(cmd, layout, VK_SHADER_STAGE_ALL, 0, sizeof(push), &push);
                        vkCmdDraw(cmd, 6, 375, 0, 0);
                    }

                    base.endRendering(cmd);
                });

                return base.readImage(shown, use::colour);
            };

            const auto speckles = [&](const Pixels& pixels, std::string& worst)
            {
                uint32_t dark = 0, bright = 0, touched = 0;
                int      low = 255, high = 0;

                for (uint32_t y = 0; y < edge; ++y)
                {
                    for (uint32_t x = 0; x < edge; ++x)
                    {
                        const uint8_t* texel = pixels.raw(x, y);
                        bool           down = false, up = false, moved = false;

                        for (uint32_t c = 0; c < 3; ++c)
                        {
                            low   = std::min(low, int{texel[c]});
                            high  = std::max(high, int{texel[c]});
                            down  = down || texel[c] < 77 - 2;
                            up    = up || texel[c] > 153 + 2;
                            moved = moved || std::abs(int{texel[c]} - 115) > 1;
                        }

                        dark += down ? 1 : 0;
                        bright += up ? 1 : 0;
                        touched += moved ? 1 : 0;
                    }
                }

                worst = textOf("%u brighter, %u darker than anything drawn, of %u drawn on; %d to %d of 77 to 153", bright, dark, touched, low, high);
                return touched < edge * edge / 4 ? 1u : dark + bright; // (an empty picture is no proof)
            };

            const std::string name = textOf("samples, %ux, sample shading %s", samples, kind.name.c_str());
            std::string       worst;
            const Pixels      pixels = draw(good);
            const uint32_t    count  = speckles(pixels, worst);
            check(name + ": no speckles", count == 0, "%s", worst.c_str());

            if (count != 0 || (samples == 4 && &kind == &kinds[1]))
            {
                base.savePng(textOf("samples_%ux_%u", samples, static_cast<uint32_t>(&kind - kinds.data())), pixels);
            }

            const uint32_t planted = speckles(draw(bad), worst);
            fault(name + ": white dots in the texture are noticed", planted > 0, "%s", worst.c_str());
        }

        // Does the shader run once a sample at all? A half, then 0.25 more a sample.
        const VkPipeline each = base.makeGraphics({.layout  = layout,
                                                   .vert    = "probe_pro.vert.full",
                                                   .frag    = "probe_pro.frag.each",
                                                   .samples = samples,
                                                   .colours = {colour.desc.format}});
        base.run([&](VkCommandBuffer cmd)
        {
            base.barrier(cmd, colour, use::nothing, use::colour);
            base.barrier(cmd, shown, use::nothing, use::colour);
            base.beginRendering(cmd, {edge, edge}, {{.view = colour.view, .store = VK_ATTACHMENT_STORE_OP_DONT_CARE, .resolve = shown.view}});
            vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, each);
            vkCmdDraw(cmd, 3, 1, 0, 0);
            base.endRendering(cmd);
        });
        const Pixels pixels = base.readImage(shown, use::colour);
        const float  mean   = 0.2f + 0.1f * static_cast<float>(samples - 1) / 2.f;
        const Colour wanted{mean, mean, mean, 1.f};
        check(textOf("samples, %ux: the shader runs once a sample", samples),
              pixels.count(wanted, 2.01f / 255.f) == edge * edge,
              "%s in the middle, wanted %.3f",
              pixels.text(edge / 2, edge / 2).c_str(),
              static_cast<double>(mean));
    }
}

////////////////////////////////////////////////////////////
void testUber(Base& base)
{
    constexpr VkDescriptorType both     = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
    constexpr VkDescriptorType image    = VK_DESCRIPTOR_TYPE_SAMPLED_IMAGE;
    constexpr VkDescriptorType sampler  = VK_DESCRIPTOR_TYPE_SAMPLER;
    constexpr uint32_t         textures = 8;
    constexpr uint32_t         size     = 64;
    constexpr uint32_t         grid     = 16; // draws along an edge
    constexpr uint32_t         perSet   = 8;  // sets, each with the textures in another order

    // Texture k is (20 + 25 k) of 255 everywhere, in all its levels.
    std::vector<Image> images;

    for (uint32_t k = 0; k < textures; ++k)
    {
        const Image made = base.makeImage({.width = size, .height = size, .mips = 7, .usage = sampledImage | copyTarget, .name = "one colour"});

        for (uint32_t mip = 0; mip < 7; ++mip)
        {
            const uint32_t       side = size >> mip;
            std::vector<uint8_t> data(size_t{side} * side * 4, static_cast<uint8_t>(20 + 25 * k));
            base.writeImage(made, data.data(), data.size(), mip == 0 ? use::nothing : use::sampled, use::sampled, {.mip = mip});
        }

        images.push_back(made);
    }

    const VkSampler      linear = base.makeSampler({});
    std::vector<Binding> joined, apart;

    for (uint32_t k = 0; k < textures; ++k)
    {
        joined.push_back({k, both});
        apart.push_back({k, image});
    }

    apart.push_back({textures, sampler});

    const Image  shown = base.makeImage({.width = edge, .height = edge, .layers = 2, .usage = colourTarget | copySource, .name = "uber"});

    struct Kind
    {
        std::string name;
        std::string frag;
        bool        separate = false;
        uint32_t    fixed    = 0;     // specialization constant 0: the switches are constants, which leaves a small shader
        uint32_t    viewMask = 0;
    };

    const std::vector<Kind> kinds{{"branches", "probe_pro.frag.uber"},
                                  {"branches, both eyes at once", "probe_pro.frag.uber", false, 0, 0b11},
                                  {"branches, separate samplers", "probe_pro.frag.uber_apart", true},
                                  {"branches, separate samplers, both eyes at once", "probe_pro.frag.uber_apart", true, 0, 0b11},
                                  {"branches, medium precision", "probe_pro.frag.uber_medium"},
                                  {"branches, medium precision, separate samplers", "probe_pro.frag.uber_apart_medium", true},
                                  {"constants", "probe_pro.frag.uber", false, 1},
                                  {"constants, separate samplers, medium precision", "probe_pro.frag.uber_apart_medium", true, 1}};

    for (const Kind& kind : kinds)
    {
        const VkDescriptorSetLayout  setLayout = base.makeSetLayout(kind.separate ? apart : joined);
        const VkPipelineLayout       layout    = base.makePipelineLayout({setLayout}, sizeof(Push));
        std::vector<VkDescriptorSet> sets;

        for (uint32_t s = 0; s < perSet; ++s)
        {
            const VkDescriptorSet set = base.makeSet(setLayout);

            for (uint32_t k = 0; k < textures; ++k)
            {
                base.bind(set, k, kind.separate ? image : both, images[(k + s) % textures].view, use::sampled.layout,
                          kind.separate ? VkSampler{VK_NULL_HANDLE} : linear);
            }

            if (kind.separate)
            {
                base.bind(set, textures, sampler, VK_NULL_HANDLE, VK_IMAGE_LAYOUT_UNDEFINED, linear);
            }

            sets.push_back(set);
        }

        // The switches: which of 12 further features run. Those that sample a texture multiply what they found by 0.
        const uint32_t switches[] = {0, 0b1, 0b101, 0xFFF, 0x800, 0x555};
        uint32_t       wrong = 0, looked = 0, frames = 0, noticed = 0;
        std::string    first;

        for (const uint32_t on : switches)
        {
            const VkPipeline pipeline = base.makeGraphics({.layout    = layout,
                                                           .vert      = kind.viewMask != 0 ? "probe_pro.vert.uber_views" : "probe_pro.vert.uber",
                                                           .frag      = kind.frag,
                                                           .constants = {{0, kind.fixed}, {1, on}},
                                                           .colours   = {shown.desc.format},
                                                           .viewMask  = kind.viewMask});
            const VkImageView one = base.makeView(shown, {.baseLayer = 0, .layers = 1});

            // (The last frame of the last switches is the control: draw 100 takes the next set, whose textures are one on.)
            for (uint32_t frame = 0; frame < (on == 0x555 ? 7u : 6u); ++frame)
            {
                const bool     planted = frame == 6;
                const uint32_t before  = wrong;
                const auto     pickOf = [&](uint32_t draw, uint32_t which) { return noise(draw * 7 + frame * 1009 + which * 31 + on) % textures; };
                base.run([&](VkCommandBuffer cmd)
                {
                    base.barrier(cmd, shown, use::nothing, use::colour);
                    base.beginRendering(cmd, {edge, edge}, {{.view = kind.viewMask != 0 ? shown.view : one}}, {.viewMask = kind.viewMask});
                    vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, pipeline);

                    for (uint32_t draw = 0; draw < grid * grid; ++draw)
                    {
                        const float step = 2.f / grid;
                        const Push  push{.pick  = {pickOf(draw, 0), pickOf(draw, 1), on, draw},
                                         .place = {-1.f + step * static_cast<float>(draw % grid),
                                                   -1.f + step * static_cast<float>(draw / grid),
                                                   step,
                                                   0.f}};
                        vkCmdBindDescriptorSets(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, layout, 0, 1, &sets[(draw + (planted && draw == 100 ? 1 : 0)) % perSet], 0, nullptr);
                        vkCmdPushConstants(cmd, layout, VK_SHADER_STAGE_ALL, 0, sizeof(push), &push);
                        vkCmdDraw(cmd, 6, 1, 0, 0);
                    }

                    base.endRendering(cmd);
                });

                for (uint32_t layer = 0; layer < (kind.viewMask != 0 ? 2u : 1u); ++layer)
                {
                    const Pixels pixels = base.readImage(shown, use::colour, {.layer = layer});
                    frames += planted ? 0 : 1;

                    for (uint32_t y = 0; y < edge; ++y)
                    {
                        for (uint32_t x = 0; x < edge; ++x)
                        {
                            const uint32_t draw  = (y / (edge / grid)) * grid + x / (edge / grid);
                            const int      red   = static_cast<int>(20 + 25 * ((pickOf(draw, 0) + draw % perSet) % textures));
                            const int      green = static_cast<int>(20 + 25 * ((pickOf(draw, 1) + draw % perSet) % textures));
                            const uint8_t* texel = pixels.raw(x, y);
                            looked += planted ? 0 : 1;

                            if (std::abs(texel[0] - red) > 2 || std::abs(texel[1] - green) > 2 || texel[2] > 2)
                            {
                                if (wrong++ == 0 && !planted)
                                {
                                    first = textOf("first: frame %u, layer %u, switches 0x%x, (%u, %u) is %s, wanted %d %d 0 of 255",
                                                   frame, layer, on, x, y, pixels.text(x, y).c_str(), red, green);
                                }
                            }
                        }
                    }
                }

                if (planted)
                {
                    noticed = wrong - before;
                    wrong   = before;
                }
            }
        }

        check("uber, " + kind.name + ": every draw shows the textures it picked",
              wrong == 0,
              "%u of %u pixels wrong in %u pictures; %s",
              wrong,
              looked,
              frames,
              first.c_str());

        fault("uber, " + kind.name + ": a draw with the wrong set is noticed", noticed > 0, "%u pixels", noticed);
    }
}

////////////////////////////////////////////////////////////
/// The thread on the fastest core it may use (as probe_passes' record does it).
void useFastCore()
{
#ifdef __linux__
    int  best  = -1;
    long speed = 0;

    for (int core = 0; core < 64; ++core)
    {
        std::FILE* const file = std::fopen(textOf("/sys/devices/system/cpu/cpu%d/cpufreq/cpuinfo_max_freq", core).c_str(), "r");

        if (file == nullptr)
        {
            continue;
        }

        long      khz  = 0;
        const int read = std::fscanf(file, "%ld", &khz);
        std::fclose(file);

        cpu_set_t only;
        CPU_ZERO(&only);
        CPU_SET(core, &only);

        if (read == 1 && khz > speed && sched_setaffinity(0, sizeof(only), &only) == 0)
        {
            best  = core;
            speed = khz;
        }
    }

    Line{"value"}.add("name", "pushes, on core").add("value", best).add("max_mhz", static_cast<double>(speed) / 1000.0);
#endif
}

void testPushes(Base& base)
{
    useFastCore();

    constexpr uint32_t         drawCount = 1000;
    constexpr VkDescriptorType texture   = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
    constexpr VkDescriptorType storage   = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER;
    constexpr VkDescriptorType moving    = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER_DYNAMIC;
    constexpr VkDescriptorType uniform   = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;

    const Image     shown  = base.makeImage({.width = 64, .height = 64, .usage = colourTarget, .name = "pushes"});
    const VkSampler linear = base.makeSampler({});
    std::vector<Image> images;

    for (uint32_t i = 0; i < 64; ++i)
    {
        const std::array<uint8_t, 4> one{200, 100, 50, 255};
        images.push_back(base.makeImage({.usage = sampledImage | copyTarget, .name = "one texel"}));
        base.writeImage(images.back(), one.data(), one.size(), use::nothing, use::sampled);
    }

    const Buffer buffer = base.makeBuffer(64 * 256,
                                          VK_BUFFER_USAGE_STORAGE_BUFFER_BIT | VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT,
                                          Mem::upload,
                                          "blocks");

    // The descriptors of draw i: eight textures or eight blocks, all of them others than the last draw's.
    std::vector<std::array<VkDescriptorImageInfo, 8>>  textures(drawCount);
    std::vector<std::array<VkDescriptorBufferInfo, 8>> blocks(drawCount);

    for (uint32_t i = 0; i < drawCount; ++i)
    {
        for (uint32_t k = 0; k < 8; ++k)
        {
            textures[i][k] = {linear, images[(i * 8 + k) % 64].view, use::sampled.layout};
            blocks[i][k]   = {buffer.buffer, VkDeviceSize{(i * 8 + k) % 64} * 256, 256};
        }
    }

    struct Way
    {
        std::string                                              name;
        VkPipelineLayout                                         layout   = VK_NULL_HANDLE;
        VkPipeline                                               pipeline = VK_NULL_HANDLE;
        std::function<void(VkCommandBuffer, uint32_t draw)>      give;
    };

    std::vector<Way> ways;
    const auto       layoutOf = [&](VkDescriptorType type, uint32_t count, VkDescriptorSetLayoutCreateFlags flags)
    {
        std::vector<Binding> bindings;

        for (uint32_t k = 0; k < count; ++k)
        {
            bindings.push_back({k, type});
        }

        return base.makeSetLayout(bindings, flags);
    };
    const auto pipelineOf = [&](VkPipelineLayout layout, const std::string& frag)
    { return base.makeGraphics({.layout = layout, .vert = "probe_pro.vert.full", .frag = frag, .colours = {shown.desc.format}}); };
    const auto fragOf = [](VkDescriptorType type, uint32_t count)
    { return textOf("probe_pro.frag.%s%u", type == VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER ? "images" : type == VK_DESCRIPTOR_TYPE_STORAGE_BUFFER ? "buffers" : "uniforms", count); };

    // The writes of one draw.
    const auto writesOf = [&](std::array<VkWriteDescriptorSet, 8>& writes, VkDescriptorSet set, VkDescriptorType type, uint32_t count, uint32_t draw)
    {
        for (uint32_t k = 0; k < count; ++k)
        {
            writes[k] = {.sType           = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,
                         .dstSet          = set,
                         .dstBinding      = k,
                         .descriptorCount = 1,
                         .descriptorType  = type,
                         .pImageInfo      = &textures[draw][k],
                         .pBufferInfo     = &blocks[draw][k]};
        }
    };

    const auto templateOf = [&](VkDescriptorType type, uint32_t count, VkDescriptorSetLayout setLayout, VkPipelineLayout layout, bool pushed)
    {
        std::vector<VkDescriptorUpdateTemplateEntry> entries;

        for (uint32_t k = 0; k < count; ++k)
        {
            const size_t stride = type == texture ? sizeof(VkDescriptorImageInfo) : sizeof(VkDescriptorBufferInfo);
            entries.push_back({k, 0, 1, type, k * stride, stride});
        }

        const VkDescriptorUpdateTemplateCreateInfo info{
            .sType                      = VK_STRUCTURE_TYPE_DESCRIPTOR_UPDATE_TEMPLATE_CREATE_INFO,
            .descriptorUpdateEntryCount = count,
            .pDescriptorUpdateEntries   = entries.data(),
            .templateType               = pushed ? VK_DESCRIPTOR_UPDATE_TEMPLATE_TYPE_PUSH_DESCRIPTORS_KHR
                                                 : VK_DESCRIPTOR_UPDATE_TEMPLATE_TYPE_DESCRIPTOR_SET,
            .descriptorSetLayout        = setLayout,
            .pipelineBindPoint          = VK_PIPELINE_BIND_POINT_GRAPHICS,
            .pipelineLayout             = layout,
            .set                        = 0};
        VkDescriptorUpdateTemplate made = VK_NULL_HANDLE;
        PROBE_VK(vkCreateDescriptorUpdateTemplate(base.device, &info, nullptr, &made));
        base.atExit([device = base.device, made] { vkDestroyDescriptorUpdateTemplate(device, made, nullptr); });
        return made;
    };

    // Nothing at all, twice.
    {
        const VkPipelineLayout none = base.makePipelineLayout({}, 16);
        const VkPipeline       flat = pipelineOf(none, "probe_pro.frag");
        ways.push_back({"nothing", none, flat, [](VkCommandBuffer, uint32_t) {}});
        ways.push_back({"nothing, again", none, flat, [](VkCommandBuffer, uint32_t) {}});
    }

    for (const auto& [type, count] : {std::pair{texture, 1u}, std::pair{texture, 3u}, std::pair{texture, 8u}, std::pair{storage, 3u},
                                      std::pair{storage, 8u}, std::pair{uniform, 3u}})
    {
        const std::string what = textOf("%u %s", count, type == texture ? "textures" : type == storage ? "storage buffers" : "uniform buffers");
        const VkDescriptorSetLayout pushSet    = layoutOf(type, count, VK_DESCRIPTOR_SET_LAYOUT_CREATE_PUSH_DESCRIPTOR_BIT_KHR);
        const VkPipelineLayout      pushLayout = base.makePipelineLayout({pushSet}, 16);
        const VkPipeline            pushed     = pipelineOf(pushLayout, fragOf(type, count));
        ways.push_back({what + ", pushed", pushLayout, pushed, [&, type, count, pushLayout](VkCommandBuffer cmd, uint32_t draw)
        {
            std::array<VkWriteDescriptorSet, 8> writes;
            writesOf(writes, VK_NULL_HANDLE, type, count, draw);
            vkCmdPushDescriptorSetKHR(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, pushLayout, 0, count, writes.data());
        }});
        const VkDescriptorUpdateTemplate byTemplate = templateOf(type, count, pushSet, pushLayout, true);
        ways.push_back({what + ", pushed by a template", pushLayout, pushed, [&, type, byTemplate, pushLayout](VkCommandBuffer cmd, uint32_t draw)
        {
            vkCmdPushDescriptorSetWithTemplateKHR(cmd, byTemplate, pushLayout, 0,
                                                  type == texture ? static_cast<const void*>(textures[draw].data()) : blocks[draw].data());
        }});

        if (count == 1)
        {
            continue;
        }

        const VkDescriptorSetLayout setLayout = layoutOf(type, count, 0);
        const VkPipelineLayout      layout    = base.makePipelineLayout({setLayout}, 16);
        const VkPipeline            pipeline  = pipelineOf(layout, fragOf(type, count));
        std::vector<VkDescriptorSet> sets; // one for each draw, written before

        for (uint32_t i = 0; i < drawCount; ++i)
        {
            sets.push_back(base.makeSet(setLayout));
            std::array<VkWriteDescriptorSet, 8> writes;
            writesOf(writes, sets.back(), type, count, i);
            vkUpdateDescriptorSets(base.device, count, writes.data(), 0, nullptr);
        }

        ways.push_back({what + ", a ready set", layout, pipeline, [layout, sets](VkCommandBuffer cmd, uint32_t draw)
        { vkCmdBindDescriptorSets(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, layout, 0, 1, &sets[draw], 0, nullptr); }});
        ways.push_back({what + ", a set written on the spot", layout, pipeline,
                        [&, type, count, layout, sets](VkCommandBuffer cmd, uint32_t draw)
        {
            std::array<VkWriteDescriptorSet, 8> writes;
            writesOf(writes, sets[draw], type, count, draw);
            vkUpdateDescriptorSets(base.device, count, writes.data(), 0, nullptr);
            vkCmdBindDescriptorSets(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, layout, 0, 1, &sets[draw], 0, nullptr);
        }});
        const VkDescriptorUpdateTemplate fill = templateOf(type, count, setLayout, VK_NULL_HANDLE, false);
        ways.push_back({what + ", a set written by a template", layout, pipeline,
                        [&, type, fill, layout, sets](VkCommandBuffer cmd, uint32_t draw)
        {
            vkUpdateDescriptorSetWithTemplate(base.device, sets[draw], fill,
                                              type == texture ? static_cast<const void*>(textures[draw].data()) : blocks[draw].data());
            vkCmdBindDescriptorSets(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, layout, 0, 1, &sets[draw], 0, nullptr);
        }});
    }

    {
        const VkDescriptorSetLayout setLayout = layoutOf(moving, 3, 0);
        const VkPipelineLayout      layout    = base.makePipelineLayout({setLayout}, 16);
        const VkPipeline            pipeline  = pipelineOf(layout, "probe_pro.frag.uniforms3");
        const VkDescriptorSet       set       = base.makeSet(setLayout);

        for (uint32_t k = 0; k < 3; ++k)
        {
            const VkDescriptorBufferInfo info{buffer.buffer, 0, 256};
            const VkWriteDescriptorSet   write{.sType           = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,
                                               .dstSet          = set,
                                               .dstBinding      = k,
                                               .descriptorCount = 1,
                                               .descriptorType  = moving,
                                               .pBufferInfo     = &info};
            vkUpdateDescriptorSets(base.device, 1, &write, 0, nullptr);
        }

        ways.push_back({"3 uniform buffers, one set with other offsets", layout, pipeline, [layout, set](VkCommandBuffer cmd, uint32_t draw)
        {
            const std::array<uint32_t, 3> offsets{(draw % 64) * 256, (draw * 3 % 64) * 256, (draw * 5 % 64) * 256};
            vkCmdBindDescriptorSets(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, layout, 0, 1, &set, 3, offsets.data());
        }});
    }

    // The game's own set 2 (DESIGN.md, section 4): one layout of 27 for every program, of which a draw uses a few.
    {
        std::vector<Binding> all;

        for (uint32_t k = 0; k < 16; ++k)
        {
            all.push_back({k, storage});
        }

        for (uint32_t k = 16; k < 24; ++k)
        {
            all.push_back({k, VK_DESCRIPTOR_TYPE_STORAGE_IMAGE});
        }

        all.push_back({.binding = 24, .type = VK_DESCRIPTOR_TYPE_INPUT_ATTACHMENT, .stages = VK_SHADER_STAGE_FRAGMENT_BIT});
        all.push_back({.binding = 25, .type = VK_DESCRIPTOR_TYPE_INPUT_ATTACHMENT, .stages = VK_SHADER_STAGE_FRAGMENT_BIT});
        all.push_back({31, uniform});

        const VkDescriptorSetLayout pushSet    = base.makeSetLayout(all, VK_DESCRIPTOR_SET_LAYOUT_CREATE_PUSH_DESCRIPTOR_BIT_KHR);
        const VkPipelineLayout      pushLayout = base.makePipelineLayout({pushSet}, 16);
        const VkPipeline            pushed     = pipelineOf(pushLayout, "probe_pro.frag.buffers3");
        ways.push_back({"3 storage buffers of a layout of 27, pushed", pushLayout, pushed, [&, pushLayout](VkCommandBuffer cmd, uint32_t draw)
        {
            std::array<VkWriteDescriptorSet, 8> writes;
            writesOf(writes, VK_NULL_HANDLE, storage, 3, draw);
            vkCmdPushDescriptorSetKHR(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, pushLayout, 0, 3, writes.data());
        }});
        ways.push_back({"1 storage buffer of a layout of 27, pushed, two stay", pushLayout, pushed, [&, pushLayout](VkCommandBuffer cmd, uint32_t draw)
        {
            std::array<VkWriteDescriptorSet, 8> writes;
            writesOf(writes, VK_NULL_HANDLE, storage, 3, draw);
            vkCmdPushDescriptorSetKHR(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, pushLayout, 0, draw == 0 ? 3 : 1, writes.data());
        }});

        const VkDescriptorSetLayout  setLayout = base.makeSetLayout(all, 0);
        const VkPipelineLayout       layout    = base.makePipelineLayout({setLayout}, 16);
        const VkPipeline             pipeline  = pipelineOf(layout, "probe_pro.frag.buffers3");
        std::vector<VkDescriptorSet> sets;

        for (uint32_t i = 0; i < drawCount; ++i)
        {
            sets.push_back(base.makeSet(setLayout));
        }

        // (one that changed or all three: a set of the draw's own needs every descriptor that the program uses)
        ways.push_back({"3 storage buffers of a layout of 27, a set written on the spot", layout, pipeline,
                        [&, layout, sets](VkCommandBuffer cmd, uint32_t draw)
        {
            std::array<VkWriteDescriptorSet, 8> writes;
            writesOf(writes, sets[draw], storage, 3, draw);
            vkUpdateDescriptorSets(base.device, 3, writes.data(), 0, nullptr);
            vkCmdBindDescriptorSets(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, layout, 0, 1, &sets[draw], 0, nullptr);
        }});

        const std::array<VkDescriptorPoolSize, 4> sizes{{{storage, 16 * drawCount},
                                                         {VK_DESCRIPTOR_TYPE_STORAGE_IMAGE, 8 * drawCount},
                                                         {VK_DESCRIPTOR_TYPE_INPUT_ATTACHMENT, 2 * drawCount},
                                                         {uniform, drawCount}}};
        const VkDescriptorPoolCreateInfo          setsInfo{.sType         = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO,
                                                           .maxSets       = drawCount,
                                                           .poolSizeCount = static_cast<uint32_t>(sizes.size()),
                                                           .pPoolSizes    = sizes.data()};
        VkDescriptorPool                          setPool = VK_NULL_HANDLE;
        PROBE_VK(vkCreateDescriptorPool(base.device, &setsInfo, nullptr, &setPool));
        base.atExit([device = base.device, setPool] { vkDestroyDescriptorPool(device, setPool, nullptr); });
        ways.push_back({"3 storage buffers of a layout of 27, a set allocated and written", layout, pipeline,
                        [&, layout, setLayout, setPool](VkCommandBuffer cmd, uint32_t draw)
        {
            if (draw == 0)
            {
                PROBE_VK(vkResetDescriptorPool(base.device, setPool, 0));
            }

            const VkDescriptorSetAllocateInfo one{.sType              = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO,
                                                  .descriptorPool     = setPool,
                                                  .descriptorSetCount = 1,
                                                  .pSetLayouts        = &setLayout};
            VkDescriptorSet                   set = VK_NULL_HANDLE;
            PROBE_VK(vkAllocateDescriptorSets(base.device, &one, &set));
            std::array<VkWriteDescriptorSet, 8> writes;
            writesOf(writes, set, storage, 3, draw);
            vkUpdateDescriptorSets(base.device, 3, writes.data(), 0, nullptr);
            vkCmdBindDescriptorSets(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, layout, 0, 1, &set, 0, nullptr);
        }});
    }

    const VkCommandPoolCreateInfo poolInfo{.sType            = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO,
                                           .flags            = VK_COMMAND_POOL_CREATE_TRANSIENT_BIT,
                                           .queueFamilyIndex = base.queues[0].family};
    VkCommandPool                 pool = VK_NULL_HANDLE;
    PROBE_VK(vkCreateCommandPool(base.device, &poolInfo, nullptr, &pool));
    base.atExit([device = base.device, pool] { vkDestroyCommandPool(device, pool, nullptr); });
    const VkCommandBufferAllocateInfo bufferInfo{.sType              = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO,
                                                 .commandPool        = pool,
                                                 .level              = VK_COMMAND_BUFFER_LEVEL_PRIMARY,
                                                 .commandBufferCount = 1};
    VkCommandBuffer                   cmd = VK_NULL_HANDLE;
    PROBE_VK(vkAllocateCommandBuffers(base.device, &bufferInfo, &cmd));

    const auto record = [&](VkCommandBuffer into, const Way& way)
    {
        base.barrier(into, shown, use::nothing, use::colour);
        base.beginRendering(into, {64, 64}, {{.view = shown.view}});
        vkCmdBindPipeline(into, VK_PIPELINE_BIND_POINT_GRAPHICS, way.pipeline);

        for (uint32_t draw = 0; draw < drawCount; ++draw)
        {
            const std::array<uint32_t, 4> push{draw, 0, 0, 0};
            vkCmdPushConstants(into, way.layout, VK_SHADER_STAGE_ALL, 0, sizeof(push), push.data());
            way.give(into, draw);
            vkCmdDraw(into, 3, 1, 0, 0);
        }

        base.endRendering(into);
    };

    std::vector<CpuVariant> variants;

    for (const Way& way : ways)
    {
        base.run([&](VkCommandBuffer once) { record(once, way); }); // (once for real: is it right, says the layer)
        variants.push_back({way.name, [&]
        {
            PROBE_VK(vkResetCommandPool(base.device, pool, 0));
            const VkCommandBufferBeginInfo begin{.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO,
                                                 .flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT};
            PROBE_VK(vkBeginCommandBuffer(cmd, &begin));
            record(cmd, way);
            PROBE_VK(vkEndCommandBuffer(cmd));
        }});
    }

    base.measureCpu("pushes, 1000 draws", variants);
    check("pushes: all ways recorded and drawn", true, "%zu ways", ways.size());
}

} // namespace

int main(int argc, char** argv)
{
    Base base{argc, argv, {.name = "pro", .require = {"multiview", "sampleRateShading"}}};

    if (base.section("caps"))
    {
        testCaps(base);
    }

    if (base.section("samples"))
    {
        testSamples(base);
    }

    if (base.section("uber"))
    {
        testUber(base);
    }

    if (base.section("pushes"))
    {
        testPushes(base);
    }

    return base.finish();
}
