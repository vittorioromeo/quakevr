// probe_pipelines.cpp -- does each driver take every shader program of the game, and what does a pipeline cost?
//
// Its input is a pack of the game's shaders (pipelines_pack.py: run it after build_probe.py's first build, then
// once more only when the shaders change). It draws nothing. run_pipelines.py starts it as often as a whole set takes.
//
//     --set=quest_pack|pc_pack            which pack
//     --first=0 --count=0                 from this program on, so many (0: all)
//     --salt=N                            a number written into each module's header where it means nothing: a driver that
//                                         keeps a cache of its own (NVIDIA's is on the disk) hasn't seen these yet. Default:
//                                         another one in each run and section; give one to meet that cache, 0 for the
//                                         modules as they are
// Sections:
//     make      every program once: result, time, whether the cache had it. --threads=1, --cache-in=FILE, --cache-out=FILE,
//               --seconds=0 (starts no more after so long, and says where it stopped)
//     variants  the same program with another blend state, sample count, ...: what the second one costs, without a cache
//               and with one in memory. --every=8: every eighth program of the scene's
//     binary    VK_KHR_pipeline_binary: how many, how large, what they save against VkPipelineCache. --every too
//     faults    that all this notices what goes wrong
// A program that crashes the driver ends the run: the last "making" line without its "pipeline" line names it. In section
// make, --crash-at=N crashes on purpose at a program and --refuse-at=N makes one that must fail.

#include "probe_base.hpp"

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iterator>
#include <sstream>
#include <thread>

using namespace probe;


namespace
{
constexpr uint32_t tableSize = 4096; // the game's bindless texture table

struct Resource
{
    uint32_t    set     = 0;
    uint32_t    binding = 0;
    std::string type;
    uint32_t    count = 1;
};

struct Stage
{
    VkShaderStageFlagBits stage  = VK_SHADER_STAGE_VERTEX_BIT;
    size_t                offset = 0;
    size_t                bytes  = 0;
};

struct Interface
{
    uint32_t    location = 0;
    std::string type; // "float3"
};

struct Program
{
    uint32_t               index = 0;
    std::string            group; // which pass: scene, oit, post, shadow, ...
    std::string            blend;
    std::string            depth;
    bool                   sampleRate = false;
    uint32_t               views      = 1;
    bool                   drawn      = false; // the game drew with it while the dump was made
    uint32_t               pushBytes  = 0;
    std::string            name;
    std::vector<Stage>     stages;
    std::vector<Resource>  resources;
    std::vector<Interface> inputs;
    std::vector<Interface> outputs;

    // Made once, before any pipeline.
    std::vector<VkShaderModule> modules;
    VkPipelineLayout            layout = VK_NULL_HANDLE;
};

/// A change of the state a program is plausibly drawn with.
enum class Twist
{
    none,
    blend,
    samples,
    cull,
    depthWrite,
    depthCompare,
    colourFormat,
    dynamicDepth, // cull mode, depth test, write and compare set while recording (Vulkan 1.3)
    dynamicBlend, // and blending (VK_EXT_extended_dynamic_state3): one pipeline for all of its states
};

/// The changes this device can do.
[[nodiscard]] std::vector<Twist> twistsOf(const Base& base)
{
    std::vector<Twist> out{Twist::none,         Twist::blend,        Twist::samples,     Twist::cull, Twist::depthWrite,
                           Twist::depthCompare, Twist::colourFormat, Twist::dynamicDepth};

    if (base.has("extendedDynamicState3ColorBlendEnable") && base.has("extendedDynamicState3ColorBlendEquation"))
    {
        out.push_back(Twist::dynamicBlend);
    }

    return out;
}

[[nodiscard]] const char* nameOf(Twist twist)
{
    constexpr std::array names{"the same",            "other blend",         "other samples",         "other cull",               "depth write",
                               "other depth compare", "other colour format", "dynamic depth state", "dynamic depth and blend state"};
    return names[static_cast<size_t>(twist)];
}

/// What vkCreate...Pipelines gave.
struct Made
{
    VkPipeline pipeline = VK_NULL_HANDLE;
    VkResult   result   = VK_SUCCESS;
    double     ms       = 0.0;
    bool       cacheHit = false; // by the driver's own word (creation feedback)
};

struct MakeOptions
{
    Twist                  twist = Twist::none;
    VkPipelineCache        cache = VK_NULL_HANDLE;
    VkPipelineCreateFlags2 flags = 0;
    const void*            next  = nullptr;
};

[[nodiscard]] std::vector<char> readFile(const std::string& path)
{
    std::ifstream file{path, std::ios::binary};
    return {std::istreambuf_iterator<char>{file}, {}};
}

[[nodiscard]] double now()
{
    return std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now().time_since_epoch()).count();
}


////////////////////////////////////////////////////////////
/// The programs of a pack, and how to make a pipeline of each.
class Pack
{
public:
    Pack(Base& theBase, const std::string& set, uint32_t first, uint32_t count, uint32_t salt) :
        base{theBase},
        desktop{set.starts_with("pc")},
        feedbackThere{!base.device11 || base.has("VK_EXT_pipeline_creation_feedback")}
    {
        const std::string folder = base.textOption("shaders", "");
        readList(folder + "/" + set + ".txt", first, count);
        blob = readFile(folder + "/" + set + ".bin");
        prepare(salt);
    }

    /// Thread safe.
    [[nodiscard]] Made make(const Program& program, const MakeOptions& options = {}) const
    {
        VkPipelineCreationFeedback           feedback{};
        std::vector<VkPipelineCreationFeedback> stages(program.stages.size());
        const VkPipelineCreationFeedbackCreateInfo feedbackInfo{
            .sType                              = VK_STRUCTURE_TYPE_PIPELINE_CREATION_FEEDBACK_CREATE_INFO,
            .pNext                              = options.next,
            .pPipelineCreationFeedback          = &feedback,
            .pipelineStageCreationFeedbackCount = static_cast<uint32_t>(stages.size()),
            .pPipelineStageCreationFeedbacks    = stages.data()};
        const VkPipelineCreateFlags2CreateInfo flags2{.sType = VK_STRUCTURE_TYPE_PIPELINE_CREATE_FLAGS_2_CREATE_INFO,
                                                      .pNext = &feedbackInfo,
                                                      .flags = options.flags};
        // (The wide flags only where they are needed: they want maintenance5.)
        const bool  wide = options.flags >= 0x80000000ull;
        const void* next = wide       ? static_cast<const void*>(&flags2)
                           : feedbackThere ? static_cast<const void*>(&feedbackInfo)
                                           : options.next;

        std::vector<VkPipelineShaderStageCreateInfo> stageInfos;

        for (size_t i = 0; i < program.stages.size(); ++i)
        {
            stageInfos.push_back({.sType  = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,
                                  .stage  = program.stages[i].stage,
                                  .module = program.modules[i],
                                  .pName  = "main"});
        }

        const auto narrow = static_cast<VkPipelineCreateFlags>(wide ? 0 : options.flags);
        Made       made   = program.group == "compute" ? makeCompute(program, stageInfos[0], options, next, narrow)
                                                       : makeGraphics(program, stageInfos, options, next, narrow);
        const VkPipelineCreationFeedbackFlags hit = VK_PIPELINE_CREATION_FEEDBACK_VALID_BIT |
                                                    VK_PIPELINE_CREATION_FEEDBACK_APPLICATION_PIPELINE_CACHE_HIT_BIT;
        made.cacheHit                             = (feedback.flags & hit) == hit;
        return made;
    }

    std::vector<Program> programs;
    uint32_t             inSet       = 0;   // programs of the whole pack
    double               modulesMs   = 0.0; // vkCreateShaderModule, all of them
    size_t               moduleCount = 0;

private:
    void readList(const std::string& path, uint32_t first, uint32_t count)
    {
        std::ifstream file{path};
        std::string   text;
        bool          wanted = false;

        while (std::getline(file, text))
        {
            std::istringstream words{text};
            std::string        kind;
            words >> kind;

            if (kind == "set")
            {
                std::string name;
                words >> name >> inSet;
            }
            else if (kind == "program")
            {
                Program program;
                words >> program.index >> program.group >> program.blend >> program.depth >> program.sampleRate >> program.views >>
                    program.drawn >> program.pushBytes >> std::ws;
                std::getline(words, program.name);
                wanted = program.index >= first && (count == 0 || program.index < first + count);

                if (wanted)
                {
                    programs.push_back(std::move(program));
                }
            }
            else if (!wanted)
            {
                continue;
            }
            else if (kind == "stage")
            {
                std::string name;
                Stage       stage;
                words >> name >> stage.offset >> stage.bytes;
                stage.stage = name == "vert"   ? VK_SHADER_STAGE_VERTEX_BIT
                              : name == "frag" ? VK_SHADER_STAGE_FRAGMENT_BIT
                                               : VK_SHADER_STAGE_COMPUTE_BIT;
                programs.back().stages.push_back(stage);
            }
            else if (kind == "binding")
            {
                Resource one;
                words >> one.set >> one.binding >> one.type >> one.count;
                programs.back().resources.push_back(one);
            }
            else if (kind == "input" || kind == "output")
            {
                Interface one;
                words >> one.location >> one.type;
                (kind == "input" ? programs.back().inputs : programs.back().outputs).push_back(one);
            }
        }

        if (programs.empty())
        {
            fatal("no programs in %s: run pipelines_pack.py", path.c_str());
        }
    }

    [[nodiscard]] static VkDescriptorType typeOf(const std::string& name)
    {
        static const std::map<std::string, VkDescriptorType> types{{"sampled", VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER},
                                                                   {"image", VK_DESCRIPTOR_TYPE_SAMPLED_IMAGE},
                                                                   {"sampler", VK_DESCRIPTOR_TYPE_SAMPLER},
                                                                   {"store", VK_DESCRIPTOR_TYPE_STORAGE_IMAGE},
                                                                   {"texel", VK_DESCRIPTOR_TYPE_UNIFORM_TEXEL_BUFFER},
                                                                   {"texelstore", VK_DESCRIPTOR_TYPE_STORAGE_TEXEL_BUFFER},
                                                                   {"tile", VK_DESCRIPTOR_TYPE_INPUT_ATTACHMENT},
                                                                   {"ubo", VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER},
                                                                   {"ssbo", VK_DESCRIPTOR_TYPE_STORAGE_BUFFER}};
        const auto found = types.find(name);

        if (found == types.end())
        {
            fatal("a descriptor type %s in the pack", name.c_str());
        }

        return found->second;
    }

public:
    /// A layout with exactly these resources.
    [[nodiscard]] VkPipelineLayout layoutOf(const std::vector<Resource>& resources, uint32_t pushBytes)
    {
        std::vector<std::vector<Binding>> sets;

        for (const Resource& one : resources)
        {
            sets.resize(std::max<size_t>(sets.size(), one.set + 1));
            const bool table = one.count == 0 || one.count == tableSize;
            sets[one.set].push_back({.binding = one.binding,
                                     .type    = typeOf(one.type),
                                     .count   = table ? tableSize : one.count,
                                     .flags   = table ? VkDescriptorBindingFlags{VK_DESCRIPTOR_BINDING_PARTIALLY_BOUND_BIT |
                                                                                 VK_DESCRIPTOR_BINDING_UPDATE_AFTER_BIND_BIT}
                                                      : VkDescriptorBindingFlags{0},
                                     .stages  = one.type == "tile" ? VkShaderStageFlags{VK_SHADER_STAGE_FRAGMENT_BIT} : VkShaderStageFlags{VK_SHADER_STAGE_ALL}});
        }

        std::vector<VkDescriptorSetLayout> layouts;

        for (const std::vector<Binding>& bindings : sets)
        {
            std::string key;

            for (const Binding& one : bindings)
            {
                key += textOf("%u %d %u;", one.binding, static_cast<int>(one.type), one.count);
            }

            const auto [at, isNew] = setLayouts.try_emplace(key, VK_NULL_HANDLE);

            if (isNew)
            {
                at->second = base.makeSetLayout(bindings);
            }

            layouts.push_back(at->second);
        }

        return base.makePipelineLayout(layouts, (pushBytes + 3) / 4 * 4);
    }

private:
    /// Modules and layouts.
    void prepare(uint32_t salt)
    {
        std::map<size_t, VkShaderModule> modules; // by offset

        for (Program& program : programs)
        {
            for (const Stage& stage : program.stages)
            {
                const auto [at, isNew] = modules.try_emplace(stage.offset, VK_NULL_HANDLE);

                if (isNew)
                {
                    if (stage.offset + stage.bytes > blob.size())
                    {
                        fatal("the pack's .bin is shorter than its .txt says");
                    }

                    std::vector<uint32_t> words(stage.bytes / 4);
                    std::memcpy(words.data(), blob.data() + stage.offset, stage.bytes);
                    words[2] += salt; // the generator's number: no part of the program

                    const VkShaderModuleCreateInfo info{.sType    = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO,
                                                        .codeSize = stage.bytes,
                                                        .pCode    = words.data()};
                    const double                   start = now();
                    PROBE_VK(vkCreateShaderModule(base.device, &info, nullptr, &at->second));
                    modulesMs += now() - start;
                    base.atExit([device = base.device, module = at->second] { vkDestroyShaderModule(device, module, nullptr); });
                }

                program.modules.push_back(at->second);
            }

            program.layout = layoutOf(program.resources, program.pushBytes);
        }

        moduleCount = modules.size();
    }

    [[nodiscard]] static Made created(double start, VkResult result, VkPipeline pipeline)
    {
        return {.pipeline = pipeline, .result = result, .ms = now() - start};
    }

    [[nodiscard]] Made makeCompute(const Program&                         program,
                                   const VkPipelineShaderStageCreateInfo& stage,
                                   const MakeOptions&                     options,
                                   const void*                            next,
                                   VkPipelineCreateFlags                  flags) const
    {
        const VkComputePipelineCreateInfo info{.sType  = VK_STRUCTURE_TYPE_COMPUTE_PIPELINE_CREATE_INFO,
                                               .pNext  = next,
                                               .flags  = flags,
                                               .stage  = stage,
                                               .layout = program.layout};
        VkPipeline                        pipeline = VK_NULL_HANDLE;
        const double                      start    = now();
        const VkResult result = vkCreateComputePipelines(base.device, options.cache, 1, &info, nullptr, &pipeline);
        return created(start, result, pipeline);
    }

    /// The targets of the pass a program draws in (archive/vulkan/MAP_FRAME.md section 2, the converted game's choices).
    struct Targets
    {
        std::vector<VkFormat> colours;
        VkFormat              depth   = VK_FORMAT_UNDEFINED;
        uint32_t              samples = 1;
    };

    [[nodiscard]] Targets targetsOf(const Program& program, Twist twist) const
    {
        const VkFormat scene      = desktop ? VK_FORMAT_B10G11R11_UFLOAT_PACK32 : VK_FORMAT_R8G8B8A8_UNORM;
        const VkFormat other      = desktop ? VK_FORMAT_R16G16B16A16_SFLOAT : VK_FORMAT_A2B10G10R10_UNORM_PACK32;
        const VkFormat sceneDepth = desktop ? VK_FORMAT_D32_SFLOAT_S8_UINT : VK_FORMAT_D24_UNORM_S8_UINT;
        const uint32_t samples    = desktop ? 4 : 1;
        Targets        targets;

        if (program.group == "scene")
        {
            targets = {{scene}, sceneDepth, samples};
        }
        else if (program.group == "oit")
        {
            targets = {{VK_FORMAT_R16G16B16A16_SFLOAT, VK_FORMAT_R8_UNORM}, sceneDepth, samples};
        }
        else if (program.group == "motion")
        {
            targets = {{scene, VK_FORMAT_R16G16B16A16_SFLOAT}, sceneDepth, samples};
        }
        else if (program.group == "shadow")
        {
            targets = {{}, VK_FORMAT_D32_SFLOAT, 1};
        }
        else if (program.group == "cube" || program.group == "half")
        {
            targets = {{program.group == "half" ? VK_FORMAT_R16G16B16A16_SFLOAT : VK_FORMAT_R8G8B8A8_UNORM}, sceneDepth, 1};
        }
        else if (program.group == "bloom")
        {
            targets = {{VK_FORMAT_B10G11R11_UFLOAT_PACK32}, VK_FORMAT_UNDEFINED, 1};
        }
        else if (program.group == "distance")
        {
            targets = {{VK_FORMAT_R32_SFLOAT}, VK_FORMAT_UNDEFINED, 1};
        }
        else // post, bake
        {
            targets = {{VK_FORMAT_R8G8B8A8_UNORM}, VK_FORMAT_UNDEFINED, 1};
        }

        if (twist == Twist::samples)
        {
            targets.samples = targets.samples == 1 ? 4 : 1;
        }

        if (twist == Twist::colourFormat && !targets.colours.empty())
        {
            targets.colours[0] = targets.colours[0] == other ? scene : other;
        }

        return targets;
    }

    /// A render pass of two steps: the second one draws into the picture whose colour (input 0) and depth (input 1) it reads.
    [[nodiscard]] VkRenderPass makeTilePass(const Targets& targets, uint32_t viewMask) const
    {
        const bool     hasStencil = targets.depth != VK_FORMAT_D32_SFLOAT;
        const VkFormat formats[]{targets.colours.at(0), targets.depth != VK_FORMAT_UNDEFINED ? targets.depth : VK_FORMAT_D24_UNORM_S8_UINT};
        const VkImageAspectFlags depthAspects = VK_IMAGE_ASPECT_DEPTH_BIT | (hasStencil ? VK_IMAGE_ASPECT_STENCIL_BIT : 0);
        std::array<VkAttachmentDescription2, 2> attachments{};
        std::array<VkAttachmentReference2, 2>   inputs{};

        for (uint32_t i = 0; i < 2; i++)
        {
            attachments[i] = {.sType          = VK_STRUCTURE_TYPE_ATTACHMENT_DESCRIPTION_2,
                              .format         = formats[i],
                              .samples        = static_cast<VkSampleCountFlagBits>(targets.samples),
                              .loadOp         = VK_ATTACHMENT_LOAD_OP_CLEAR,
                              .storeOp        = VK_ATTACHMENT_STORE_OP_STORE,
                              .stencilLoadOp  = VK_ATTACHMENT_LOAD_OP_DONT_CARE,
                              .stencilStoreOp = VK_ATTACHMENT_STORE_OP_DONT_CARE,
                              .initialLayout  = VK_IMAGE_LAYOUT_UNDEFINED,
                              .finalLayout    = VK_IMAGE_LAYOUT_GENERAL};
            inputs[i]      = {.sType      = VK_STRUCTURE_TYPE_ATTACHMENT_REFERENCE_2,
                              .attachment = i,
                              .layout     = VK_IMAGE_LAYOUT_GENERAL,
                              .aspectMask = i == 0 ? VkImageAspectFlags{VK_IMAGE_ASPECT_COLOR_BIT} : VkImageAspectFlags{VK_IMAGE_ASPECT_DEPTH_BIT}};
        }

        VkAttachmentReference2 depth = inputs[1];
        depth.aspectMask             = depthAspects;
        std::array<VkSubpassDescription2, 2> steps{};

        for (uint32_t i = 0; i < 2; i++)
        {
            steps[i] = {.sType                   = VK_STRUCTURE_TYPE_SUBPASS_DESCRIPTION_2,
                        .pipelineBindPoint       = VK_PIPELINE_BIND_POINT_GRAPHICS,
                        .viewMask                = viewMask,
                        .inputAttachmentCount    = i * 2,
                        .pInputAttachments       = inputs.data(),
                        .colorAttachmentCount    = 1,
                        .pColorAttachments       = inputs.data(),
                        .pDepthStencilAttachment = &depth};
        }

        const VkSubpassDependency2 between{.sType         = VK_STRUCTURE_TYPE_SUBPASS_DEPENDENCY_2,
                                           .srcSubpass    = 0,
                                           .dstSubpass    = 1,
                                           .srcStageMask  = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT | VK_PIPELINE_STAGE_LATE_FRAGMENT_TESTS_BIT,
                                           .dstStageMask  = VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT,
                                           .srcAccessMask = VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT | VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT,
                                           .dstAccessMask = VK_ACCESS_INPUT_ATTACHMENT_READ_BIT,
                                           .dependencyFlags = VK_DEPENDENCY_BY_REGION_BIT | (viewMask != 0 ? VkDependencyFlags{VK_DEPENDENCY_VIEW_LOCAL_BIT} : 0u)};
        const VkRenderPassCreateInfo2 info{.sType           = VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO_2,
                                           .attachmentCount = 2,
                                           .pAttachments    = attachments.data(),
                                           .subpassCount    = 2,
                                           .pSubpasses      = steps.data(),
                                           .dependencyCount = 1,
                                           .pDependencies   = &between};
        VkRenderPass                  pass = VK_NULL_HANDLE;
        PROBE_VK(vkCreateRenderPass2(base.device, &info, nullptr, &pass));
        base.atExit([device = base.device, pass] { vkDestroyRenderPass(device, pass, nullptr); });
        return pass;
    }

    [[nodiscard]] Made makeGraphics(const Program&                                      program,
                                    const std::vector<VkPipelineShaderStageCreateInfo>& stages,
                                    const MakeOptions&                                  options,
                                    const void*                                         next,
                                    VkPipelineCreateFlags                               flags) const
    {
        const Targets targets = targetsOf(program, options.twist);

        // The attributes in one buffer, each as wide as the shader has it.
        std::vector<VkVertexInputAttributeDescription> attributes;
        uint32_t                                       stride = 0;

        for (const Interface& input : program.inputs)
        {
            const uint32_t size = static_cast<uint32_t>(input.type.back() - '0');
            constexpr std::array floats{VK_FORMAT_R32_SFLOAT, VK_FORMAT_R32G32_SFLOAT, VK_FORMAT_R32G32B32_SFLOAT, VK_FORMAT_R32G32B32A32_SFLOAT};
            constexpr std::array uints{VK_FORMAT_R32_UINT, VK_FORMAT_R32G32_UINT, VK_FORMAT_R32G32B32_UINT, VK_FORMAT_R32G32B32A32_UINT};
            constexpr std::array ints{VK_FORMAT_R32_SINT, VK_FORMAT_R32G32_SINT, VK_FORMAT_R32G32B32_SINT, VK_FORMAT_R32G32B32A32_SINT};
            const auto& formats = input.type[0] == 'f' ? floats : input.type[0] == 'u' ? uints : ints;
            attributes.push_back({.location = input.location, .binding = 0, .format = formats[size - 1], .offset = stride});
            stride += size * 4;
        }

        const VkVertexInputBindingDescription      binding{.binding = 0, .stride = stride, .inputRate = VK_VERTEX_INPUT_RATE_VERTEX};
        const VkPipelineVertexInputStateCreateInfo vertexInput{
            .sType                           = VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO,
            .vertexBindingDescriptionCount   = attributes.empty() ? 0u : 1u,
            .pVertexBindingDescriptions      = &binding,
            .vertexAttributeDescriptionCount = static_cast<uint32_t>(attributes.size()),
            .pVertexAttributeDescriptions    = attributes.data()};
        const VkPipelineInputAssemblyStateCreateInfo assembly{.sType = VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO,
                                                              .topology = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST};
        const VkPipelineViewportStateCreateInfo      viewport{.sType = VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO,
                                                              .viewportCount = 1,
                                                              .scissorCount  = 1};
        const VkPipelineRasterizationStateCreateInfo rasterization{
            .sType       = VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO,
            .polygonMode = VK_POLYGON_MODE_FILL,
            .cullMode    = static_cast<VkCullModeFlags>(options.twist == Twist::cull ? VK_CULL_MODE_NONE : VK_CULL_MODE_BACK_BIT),
            .frontFace   = VK_FRONT_FACE_COUNTER_CLOCKWISE,
            .lineWidth   = 1.f};
        const VkPipelineMultisampleStateCreateInfo multisample{.sType = VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO,
                                                               .rasterizationSamples = static_cast<VkSampleCountFlagBits>(targets.samples),
                                                               .sampleShadingEnable = program.sampleRate ? VK_TRUE : VK_FALSE,
                                                               .minSampleShading    = 1.f};
        const bool                                  test = program.depth != "-";
        const VkPipelineDepthStencilStateCreateInfo depth{
            .sType            = VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO,
            .depthTestEnable  = test ? VK_TRUE : VK_FALSE,
            .depthWriteEnable = test && (program.depth == "rw") != (options.twist == Twist::depthWrite) ? VK_TRUE : VK_FALSE,
            .depthCompareOp   = options.twist == Twist::depthCompare ? VK_COMPARE_OP_EQUAL : VK_COMPARE_OP_GREATER_OR_EQUAL,
            .maxDepthBounds   = 1.f};

        // Order-independent transparency adds up colour and multiplies coverage; the rest is opaque or blended.
        std::vector<VkPipelineColorBlendAttachmentState> blend(targets.colours.size(),
                                                               (program.blend == "alpha") != (options.twist == Twist::blend) ? alphaBlend()
                                                                                                                             : opaque());

        if (program.blend == "oit" && blend.size() == 2)
        {
            blend[0] = blend[1]    = alphaBlend();
            blend[0].srcColorBlendFactor = blend[0].srcAlphaBlendFactor = VK_BLEND_FACTOR_ONE;
            blend[0].dstColorBlendFactor = blend[0].dstAlphaBlendFactor = VK_BLEND_FACTOR_ONE;
            blend[1].srcColorBlendFactor                                = VK_BLEND_FACTOR_ZERO;
            blend[1].dstColorBlendFactor = options.twist == Twist::blend ? VK_BLEND_FACTOR_ONE : VK_BLEND_FACTOR_ONE_MINUS_SRC_COLOR;
        }

        const VkPipelineColorBlendStateCreateInfo blending{.sType = VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO,
                                                           .attachmentCount = static_cast<uint32_t>(blend.size()),
                                                           .pAttachments    = blend.data()};
        std::vector                               dynamicStates{VK_DYNAMIC_STATE_VIEWPORT, VK_DYNAMIC_STATE_SCISSOR};

        if (options.twist == Twist::dynamicDepth || options.twist == Twist::dynamicBlend)
        {
            dynamicStates.insert(dynamicStates.end(), {VK_DYNAMIC_STATE_CULL_MODE, VK_DYNAMIC_STATE_DEPTH_TEST_ENABLE,
                                                       VK_DYNAMIC_STATE_DEPTH_WRITE_ENABLE, VK_DYNAMIC_STATE_DEPTH_COMPARE_OP});
        }

        if (options.twist == Twist::dynamicBlend)
        {
            dynamicStates.insert(dynamicStates.end(), {VK_DYNAMIC_STATE_COLOR_BLEND_ENABLE_EXT, VK_DYNAMIC_STATE_COLOR_BLEND_EQUATION_EXT});
        }

        const VkPipelineDynamicStateCreateInfo    dynamic{.sType             = VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO,
                                                          .dynamicStateCount = static_cast<uint32_t>(dynamicStates.size()),
                                                          .pDynamicStates    = dynamicStates.data()};
        const bool     hasStencil = targets.depth != VK_FORMAT_UNDEFINED && targets.depth != VK_FORMAT_D32_SFLOAT;
        // A program that reads the tile (the prelude's QvrTileColor and QvrTileDepth) belongs to a later step of a render pass.
        const bool         readsTile = std::any_of(program.resources.begin(), program.resources.end(), [](const Resource& one) { return one.type == "tile"; });
        const VkRenderPass tilePass = readsTile ? makeTilePass(targets, program.views == 2 ? 0b11u : 0u) : VK_NULL_HANDLE;
        const VkPipelineRenderingCreateInfo rendering{.sType                = VK_STRUCTURE_TYPE_PIPELINE_RENDERING_CREATE_INFO,
                                                      .pNext                = next,
                                                      .viewMask             = program.views == 2 ? 0b11u : 0u,
                                                      .colorAttachmentCount = static_cast<uint32_t>(targets.colours.size()),
                                                      .pColorAttachmentFormats = targets.colours.data(),
                                                      .depthAttachmentFormat   = targets.depth,
                                                      .stencilAttachmentFormat = hasStencil ? targets.depth : VK_FORMAT_UNDEFINED};
        const VkRenderPass                  pass = base.device11 ? base.renderPassFor(targets.colours,
                                                                                     targets.depth,
                                                                                     rendering.stencilAttachmentFormat,
                                                                                     targets.samples,
                                                                                     rendering.viewMask)
                                                                 : VK_NULL_HANDLE;
        const VkGraphicsPipelineCreateInfo  info{.sType               = VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO,
                                                 .pNext               = base.device11 || readsTile ? next : &rendering,
                                                 .flags               = flags,
                                                 .stageCount          = static_cast<uint32_t>(stages.size()),
                                                 .pStages             = stages.data(),
                                                 .pVertexInputState   = &vertexInput,
                                                 .pInputAssemblyState = &assembly,
                                                 .pViewportState      = &viewport,
                                                 .pRasterizationState = &rasterization,
                                                 .pMultisampleState   = &multisample,
                                                 .pDepthStencilState  = &depth,
                                                 .pColorBlendState    = &blending,
                                                 .pDynamicState       = &dynamic,
                                                 .layout              = program.layout,
                                                 .renderPass          = readsTile ? tilePass : pass,
                                                 .subpass             = readsTile ? 1u : 0u};
        VkPipeline                          pipeline = VK_NULL_HANDLE;
        const double                        start    = now();
        const VkResult result = vkCreateGraphicsPipelines(base.device, options.cache, 1, &info, nullptr, &pipeline);
        return created(start, result, pipeline);
    }

    Base&                                        base;
    bool                                         desktop;
    bool                                         feedbackThere;
    std::vector<char>                            blob;
    std::map<std::string, VkDescriptorSetLayout> setLayouts;
};


////////////////////////////////////////////////////////////
[[nodiscard]] VkPipelineCache makeCache(const Base& base, const std::vector<char>& data = {})
{
    const VkPipelineCacheCreateInfo info{.sType           = VK_STRUCTURE_TYPE_PIPELINE_CACHE_CREATE_INFO,
                                         .initialDataSize = data.size(),
                                         .pInitialData    = data.empty() ? nullptr : data.data()};
    VkPipelineCache                 cache = VK_NULL_HANDLE;
    PROBE_VK(vkCreatePipelineCache(base.device, &info, nullptr, &cache));
    return cache;
}

[[nodiscard]] std::vector<char> dataOf(const Base& base, VkPipelineCache cache)
{
    size_t bytes = 0;
    PROBE_VK(vkGetPipelineCacheData(base.device, cache, &bytes, nullptr));
    std::vector<char> data(bytes);
    PROBE_VK(vkGetPipelineCacheData(base.device, cache, &bytes, data.data()));
    data.resize(bytes);
    return data;
}

/// Every eighth (or so) of the programs that draw the scene, compute left out.
[[nodiscard]] std::vector<const Program*> someOf(Base& base, const Pack& pack)
{
    const auto                  every = static_cast<size_t>(std::max(1l, base.option("every", 8)));
    std::vector<const Program*> scene;
    std::vector<const Program*> out;

    for (const Program& program : pack.programs)
    {
        if (program.group == "scene" && !program.sampleRate)
        {
            scene.push_back(&program);
        }
    }

    for (size_t i = 0; i < scene.size(); i += every)
    {
        out.push_back(scene[i]);
    }

    return out;
}

void sayMilliseconds(std::string_view name, const std::vector<double>& all)
{
    const Spread spread = spreadOf(all);
    double       total  = 0.0;

    for (const double one : all)
    {
        total += one;
    }

    Line{"value"}
        .add("name", name)
        .add("value", spread.median)
        .add("unit", "ms")
        .add("p10", spread.p10)
        .add("p90", spread.p90)
        .add("max", spread.max)
        .add("n", spread.n)
        .add("sum", total);
}


////////////////////////////////////////////////////////////
void sectionMake(Base& base, const Pack& pack)
{
    const auto        threads  = static_cast<unsigned>(std::clamp(base.option("threads", 1), 1l, 8l));
    const double      seconds  = static_cast<double>(base.option("seconds", 0));
    const long        crashAt  = base.option("crash-at", -1);
    const long        refuseAt = base.option("refuse-at", -1);
    const std::string cacheIn  = base.textOption("cache-in", "");
    const std::string cacheOut = base.textOption("cache-out", "");

    VkPipelineCache cache = VK_NULL_HANDLE;

    if (!cacheIn.empty() || !cacheOut.empty())
    {
        const std::vector<char> data = cacheIn.empty() ? std::vector<char>{} : readFile(cacheIn);
        const double            start = now();
        cache                         = makeCache(base, data);
        Line{"value"}.add("name", "cache read").add("value", data.size()).add("unit", "bytes").add("ms", now() - start);

        if (!cacheIn.empty())
        {
            check("the cache file is there", !data.empty(), "%s", cacheIn.c_str());
        }
    }

    std::vector<Made>   made(pack.programs.size());
    std::atomic<size_t> next{0};
    const double        start = now();

    const auto work = [&]
    {
        while (seconds == 0.0 || now() - start < seconds * 1000.0)
        {
            const size_t at = next.fetch_add(1);

            if (at >= pack.programs.size())
            {
                return;
            }

            const Program& program = pack.programs[at];
            Line{"making"}.add("index", program.index).add("name", program.name);

            if (static_cast<long>(program.index) == crashAt)
            {
                std::abort(); // (on purpose)
            }

            const VkPipelineCreateFlags2 flags = static_cast<long>(program.index) == refuseAt
                                                     ? VK_PIPELINE_CREATE_2_FAIL_ON_PIPELINE_COMPILE_REQUIRED_BIT
                                                     : VkPipelineCreateFlags2{0};
            made[at]                           = pack.make(program, {.cache = cache, .flags = flags});
            Line{"pipeline"}
                .add("index", program.index)
                .add("name", program.name)
                .add("group", program.group)
                .add("views", program.views)
                .add("drawn", program.drawn)
                .add("result", resultName(made[at].result))
                .add("ms", made[at].ms)
                .add("hit", made[at].cacheHit);
        }
    };

    std::vector<std::thread> workers;

    for (unsigned i = 1; i < threads; ++i)
    {
        workers.emplace_back(work);
    }

    work();

    for (std::thread& worker : workers)
    {
        worker.join();
    }

    const double wall = now() - start;
    const size_t done = std::min(next.load(), pack.programs.size());

    std::vector<double>      times;
    std::vector<std::string> refused;
    size_t                   hits = 0;

    for (size_t i = 0; i < done; ++i)
    {
        times.push_back(made[i].ms);
        hits += made[i].cacheHit ? 1 : 0;

        if (made[i].result != VK_SUCCESS || made[i].pipeline == VK_NULL_HANDLE)
        {
            refused.push_back(textOf("%u %s: %s", pack.programs[i].index, pack.programs[i].name.c_str(), resultName(made[i].result)));
        }
    }

    check("the driver takes every program", refused.empty(), "%zu of %zu refused%s%s", refused.size(), done,
          refused.empty() ? "" : "; the first: ", refused.empty() ? "" : refused[0].c_str());
    sayMilliseconds(textOf("a pipeline, %u threads", threads), times);
    Line{"value"}
        .add("name", "all of them")
        .add("value", wall)
        .add("unit", "ms")
        .add("threads", threads)
        .add("made", done)
        .add("cache_hits", hits)
        .add("next", pack.programs.front().index + done)
        .add("in_set", pack.inSet)
        .add("modules", pack.moduleCount)
        .add("modules_ms", pack.modulesMs);

    if (!cacheOut.empty())
    {
        const double            from = now();
        const std::vector<char> data = dataOf(base, cache);
        const double            took = now() - from;
        std::ofstream{cacheOut, std::ios::binary}.write(data.data(), static_cast<std::streamsize>(data.size()));
        Line{"value"}.add("name", "cache written").add("value", data.size()).add("unit", "bytes").add("ms", took);
    }

    for (const Made& one : made)
    {
        vkDestroyPipeline(base.device, one.pipeline, nullptr);
    }

    vkDestroyPipelineCache(base.device, cache, nullptr);
}


////////////////////////////////////////////////////////////
void sectionVariants(Base& base, const std::function<Pack()>& freshPack)
{
    const std::vector<Twist> twists = twistsOf(base);

    // For each program first the plain pipeline, then the changed ones, every program starting with another one. The
    // whole twice over: without a cache (what the driver keeps by itself counts, as it would in the game), and with one.
    for (const bool cached : {false, true})
    {
        const Pack                             pack = freshPack();
        const std::vector<const Program*>      some = someOf(base, pack);
        std::vector<double>                    first;
        std::map<Twist, std::vector<double>>   times;
        std::map<Twist, std::vector<double>>   shares; // of the first one's time
        std::map<Twist, size_t>                hits;

        for (size_t i = 0; i < some.size(); ++i)
        {
            const Program&          program = *some[i];
            VkPipelineCache         cache   = cached ? makeCache(base) : VK_NULL_HANDLE;
            std::vector<VkPipeline> pipelines;
            const Made              plain = pack.make(program, {.cache = cache});
            pipelines.push_back(plain.pipeline);
            first.push_back(plain.ms);

            for (size_t k = 0; k < twists.size(); ++k)
            {
                const Twist twist = twists[(k + i) % twists.size()];
                const Made  one   = pack.make(program, {.twist = twist, .cache = cache});
                pipelines.push_back(one.pipeline);
                times[twist].push_back(one.ms);
                shares[twist].push_back(one.ms / plain.ms);
                hits[twist] += one.cacheHit ? 1 : 0;
            }

            for (const VkPipeline pipeline : pipelines)
            {
                vkDestroyPipeline(base.device, pipeline, nullptr);
            }

            vkDestroyPipelineCache(base.device, cache, nullptr);
        }

        const char* how = cached ? "with a cache" : "no cache";
        sayMilliseconds(textOf("the first pipeline of a program, %s", how), first);

        for (const Twist twist : twists)
        {
            const Spread ms    = spreadOf(times[twist]);
            const Spread share = spreadOf(shares[twist]);
            Line{"value"}
                .add("name", textOf("then %s, %s", nameOf(twist), how))
                .add("value", ms.median)
                .add("unit", "ms")
                .add("p10", ms.p10)
                .add("p90", ms.p90)
                .add("share_of_first", share.median)
                .add("share_p10", share.p10)
                .add("share_p90", share.p90)
                .add("hits", hits[twist])
                .add("n", ms.n);
        }
    }
}


////////////////////////////////////////////////////////////
/// The binaries a pipeline is made of, with their data.
struct Binaries
{
    std::vector<VkPipelineBinaryKHR>    handles;
    std::vector<VkPipelineBinaryKeyKHR> keys;
    std::vector<std::vector<uint8_t>>   data;

    [[nodiscard]] size_t bytes() const
    {
        size_t sum = 0;

        for (const std::vector<uint8_t>& one : data)
        {
            sum += one.size();
        }

        return sum;
    }
};

[[nodiscard]] Binaries captureBinaries(const Base& base, VkPipeline pipeline)
{
    const VkPipelineBinaryCreateInfoKHR info{.sType = VK_STRUCTURE_TYPE_PIPELINE_BINARY_CREATE_INFO_KHR, .pipeline = pipeline};
    VkPipelineBinaryHandlesInfoKHR      handles{.sType = VK_STRUCTURE_TYPE_PIPELINE_BINARY_HANDLES_INFO_KHR};
    PROBE_VK(vkCreatePipelineBinariesKHR(base.device, &info, nullptr, &handles));

    Binaries out;
    out.handles.resize(handles.pipelineBinaryCount);
    handles.pPipelineBinaries = out.handles.data();
    PROBE_VK(vkCreatePipelineBinariesKHR(base.device, &info, nullptr, &handles));

    for (const VkPipelineBinaryKHR handle : out.handles)
    {
        const VkPipelineBinaryDataInfoKHR which{.sType = VK_STRUCTURE_TYPE_PIPELINE_BINARY_DATA_INFO_KHR, .pipelineBinary = handle};
        VkPipelineBinaryKeyKHR&           key = out.keys.emplace_back();
        key                                   = {.sType = VK_STRUCTURE_TYPE_PIPELINE_BINARY_KEY_KHR};
        size_t bytes                          = 0;
        PROBE_VK(vkGetPipelineBinaryDataKHR(base.device, &which, &key, &bytes, nullptr));
        std::vector<uint8_t>& data = out.data.emplace_back(bytes);
        PROBE_VK(vkGetPipelineBinaryDataKHR(base.device, &which, &key, &bytes, data.data()));
    }

    return out;
}

void destroyBinaries(const Base& base, const std::vector<VkPipelineBinaryKHR>& handles)
{
    for (const VkPipelineBinaryKHR handle : handles)
    {
        vkDestroyPipelineBinaryKHR(base.device, handle, nullptr);
    }
}

[[nodiscard]] std::string keyText(const VkPipelineBinaryKeyKHR& key)
{
    return {reinterpret_cast<const char*>(key.key), key.keySize};
}

void sectionBinary(Base& base, const Pack& pack)
{
    const std::vector<Twist> twists = twistsOf(base);

    if (!base.has("pipelineBinaries"))
    {
        value("pipeline binaries", "not on this device");
        return;
    }

    VkPhysicalDevicePipelineBinaryPropertiesKHR binaryProperties{
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PIPELINE_BINARY_PROPERTIES_KHR};
    VkPhysicalDeviceProperties2 properties{.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PROPERTIES_2, .pNext = &binaryProperties};
    vkGetPhysicalDeviceProperties2(base.gpu, &properties);
    Line{"value"}
        .add("name", "pipeline binaries' properties")
        .add("value", "")
        .add("internal_cache", binaryProperties.pipelineBinaryInternalCache == VK_TRUE)
        .add("internal_cache_control", binaryProperties.pipelineBinaryInternalCacheControl == VK_TRUE)
        .add("prefers_internal_cache", binaryProperties.pipelineBinaryPrefersInternalCache == VK_TRUE)
        .add("compressed", binaryProperties.pipelineBinaryCompressedData == VK_TRUE);

    std::vector<double> compileMs, captureMs, fromBinaryMs, fromCacheMs, counts, sizes, cacheSizes;
    std::map<Twist, std::array<size_t, 2>> shared; // binaries a changed pipeline has in common with the plain one, of all
    size_t                                 wrong = 0;

    for (const Program* program : someOf(base, pack))
    {
        const Made plain = pack.make(*program, {.flags = VK_PIPELINE_CREATE_2_CAPTURE_DATA_BIT_KHR}); // (no cache allowed)

        if (plain.pipeline == VK_NULL_HANDLE)
        {
            ++wrong;
            continue;
        }

        compileMs.push_back(plain.ms);
        double         start    = now();
        const Binaries binaries = captureBinaries(base, plain.pipeline);
        captureMs.push_back(now() - start);
        counts.push_back(static_cast<double>(binaries.handles.size()));
        sizes.push_back(static_cast<double>(binaries.bytes()));

        std::set<std::string> keys;

        for (const VkPipelineBinaryKeyKHR& key : binaries.keys)
        {
            keys.insert(keyText(key));
        }

        // From the data, as the next start of the game would have it: binaries out of bytes, then the pipeline.
        std::vector<VkPipelineBinaryDataKHR> data;

        for (const std::vector<uint8_t>& one : binaries.data)
        {
            data.push_back({.dataSize = one.size(), .pData = const_cast<uint8_t*>(one.data())});
        }

        const VkPipelineBinaryKeysAndDataKHR keysAndData{.binaryCount            = static_cast<uint32_t>(data.size()),
                                                         .pPipelineBinaryKeys    = binaries.keys.data(),
                                                         .pPipelineBinaryData    = data.data()};
        const VkPipelineBinaryCreateInfoKHR  info{.sType = VK_STRUCTURE_TYPE_PIPELINE_BINARY_CREATE_INFO_KHR,
                                                  .pKeysAndDataInfo = &keysAndData};
        std::vector<VkPipelineBinaryKHR>     again(data.size());
        VkPipelineBinaryHandlesInfoKHR       handles{.sType               = VK_STRUCTURE_TYPE_PIPELINE_BINARY_HANDLES_INFO_KHR,
                                                     .pipelineBinaryCount = static_cast<uint32_t>(again.size()),
                                                     .pPipelineBinaries   = again.data()};
        start                         = now();
        const VkResult             ok = vkCreatePipelineBinariesKHR(base.device, &info, nullptr, &handles);
        const VkPipelineBinaryInfoKHR use{.sType            = VK_STRUCTURE_TYPE_PIPELINE_BINARY_INFO_KHR,
                                          .binaryCount      = static_cast<uint32_t>(again.size()),
                                          .pPipelineBinaries = again.data()};
        const Made                 second = ok == VK_SUCCESS ? pack.make(*program, {.next = &use}) : Made{.result = ok};
        fromBinaryMs.push_back(now() - start);
        wrong += second.pipeline == VK_NULL_HANDLE ? 1 : 0;

        // Against it: a cache's bytes, read into a new cache.
        VkPipelineCache         cache = makeCache(base);
        const Made              into  = pack.make(*program, {.cache = cache});
        const std::vector<char> bytes = dataOf(base, cache);
        cacheSizes.push_back(static_cast<double>(bytes.size()));
        start                           = now();
        VkPipelineCache newCache        = makeCache(base, bytes);
        const Made      third           = pack.make(*program, {.cache = newCache});
        fromCacheMs.push_back(now() - start);

        for (const Twist twist : twists)
        {
            const Made one = pack.make(*program, {.twist = twist, .flags = VK_PIPELINE_CREATE_2_CAPTURE_DATA_BIT_KHR});

            if (one.pipeline != VK_NULL_HANDLE)
            {
                const Binaries its = captureBinaries(base, one.pipeline);

                for (const VkPipelineBinaryKeyKHR& key : its.keys)
                {
                    shared[twist][0] += keys.contains(keyText(key)) ? 1 : 0;
                    ++shared[twist][1];
                }

                destroyBinaries(base, its.handles);
            }

            vkDestroyPipeline(base.device, one.pipeline, nullptr);
        }

        destroyBinaries(base, binaries.handles);
        destroyBinaries(base, again);

        for (const VkPipeline pipeline : {plain.pipeline, second.pipeline, into.pipeline, third.pipeline})
        {
            vkDestroyPipeline(base.device, pipeline, nullptr);
        }

        vkDestroyPipelineCache(base.device, cache, nullptr);
        vkDestroyPipelineCache(base.device, newCache, nullptr);
    }

    check("pipelines are made from binaries", wrong == 0 && !compileMs.empty(), "%zu failed of %zu", wrong, compileMs.size());
    sayMilliseconds("compiled, its binaries kept", compileMs);
    sayMilliseconds("its binaries fetched", captureMs);
    sayMilliseconds("made from its binaries' bytes", fromBinaryMs);
    sayMilliseconds("made from a cache's bytes", fromCacheMs);
    value("binaries of a pipeline", spreadOf(counts).median);
    value("bytes of a pipeline's binaries", spreadOf(sizes).median, "bytes");
    value("bytes of a cache with that pipeline", spreadOf(cacheSizes).median, "bytes");

    for (const Twist twist : twists)
    {
        Line{"value"}
            .add("name", textOf("binaries in common with the plain pipeline: %s", nameOf(twist)))
            .add("value", shared[twist][0])
            .add("of", shared[twist][1]);
    }
}


////////////////////////////////////////////////////////////
void sectionFaults(Base& base, Pack pack)
{
    // A pipeline that may not be compiled and isn't in a cache has to come back as refused.
    const Program& program = pack.programs.front();

    if (base.has("pipelineCreationCacheControl"))
    {
        const Made refused = pack.make(program, {.flags = VK_PIPELINE_CREATE_2_FAIL_ON_PIPELINE_COMPILE_REQUIRED_BIT});
        fault("a refused pipeline is noticed", refused.pipeline == VK_NULL_HANDLE && refused.result != VK_SUCCESS, "%s",
              resultName(refused.result));
        vkDestroyPipeline(base.device, refused.pipeline, nullptr);
    }

    // A cache from another driver (its identity in the header changed) must not help; the right one must.
    VkPipelineCache cache = makeCache(base);
    const Made      first = pack.make(program, {.cache = cache});
    std::vector<char> data = dataOf(base, cache);
    VkPipelineCache right = makeCache(base, data);
    const Made      warm  = pack.make(program, {.cache = right});
    check("a pipeline is found in the cache's bytes", warm.cacheHit, "first %g ms, then %g ms, %zu bytes", first.ms, warm.ms, data.size());

    for (size_t i = 16; i < 32 && i < data.size(); ++i)
    {
        data[i] = static_cast<char>(~data[i]); // pipelineCacheUUID
    }

    VkPipelineCache foreign = makeCache(base, data);
    const Made      cold    = pack.make(program, {.cache = foreign});
    fault("another driver's cache is noticed", !cold.cacheHit, "%g ms", cold.ms);

    for (const VkPipeline pipeline : {first.pipeline, warm.pipeline, cold.pipeline})
    {
        vkDestroyPipeline(base.device, pipeline, nullptr);
    }

    for (const VkPipelineCache one : {cache, right, foreign})
    {
        vkDestroyPipelineCache(base.device, one, nullptr);
    }

    // A layout without one of the resources a shader reaches: the layer must say so. (Not without it: a driver may crash.)
    if (base.validated)
    {
        const auto at = std::ranges::find_if(pack.programs, [](const Program& one) { return !one.resources.empty(); });

        if (at != pack.programs.end())
        {
            Program broken = *at;
            broken.resources.pop_back();
            broken.layout = pack.layoutOf(broken.resources, broken.pushBytes);

            const ExpectMessages expect{base, "07988"}; // VUID-VkGraphicsPipelineCreateInfo-layout-07988
            const Made           made = pack.make(broken);
            fault("a binding left out of the layout is reported", expect.count() > 0, "%s", expect.first().c_str());
            vkDestroyPipeline(base.device, made.pipeline, nullptr);
        }
    }
}
} // namespace


int main(int argc, char** argv)
{
    Base base{argc, argv, {.name = "pipelines", .require = {"multiview"}, .with = {"pipelineCreationCacheControl"}}};

    const std::string set   = base.textOption("set", "quest_pack");
    const auto        first = static_cast<uint32_t>(base.option("first", 0));
    const auto        count = static_cast<uint32_t>(base.option("count", 0));
    const long        given = base.option("salt", -1);
    uint32_t          fresh = static_cast<uint32_t>(std::chrono::system_clock::now().time_since_epoch().count() / 1000);

    const auto freshPack = [&]
    {
        const uint32_t salt = given >= 0 ? static_cast<uint32_t>(given) : ++fresh;
        Pack           pack{base, set, first, count, salt};
        Line{"value"}.add("name", "set").add("value", set).add("programs", pack.programs.size()).add("in_set", pack.inSet).add("salt", salt);
        return pack;
    };

    if (base.section("make"))
    {
        sectionMake(base, freshPack());
    }

    if (base.section("variants"))
    {
        sectionVariants(base, freshPack);
    }

    if (base.section("binary"))
    {
        sectionBinary(base, freshPack());
    }

    if (base.section("faults"))
    {
        sectionFaults(base, freshPack());
    }

    return base.finish();
}
