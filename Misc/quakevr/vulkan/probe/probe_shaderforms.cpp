// probe_shaderforms.cpp -- does a driver make the same program when a shader's features are switched off by a
// specialization constant as when they are cut out by #if? And what does a branch over a uniform cost instead?
//
// Its input is made by shaderforms_pack.py, whose head says what the shaders and their forms are: three of the game's real
// fragment shaders, each in some twenty forms, drawn over the whole screen with dummy textures and buffers.
//
//     --shader=world|world_lights|model   only this one (default: all)
//     --width=1680 --height=1760          the target (the Quest's eye, about); --layers=1: how often it is covered
//     --compiles=5                        how often each form is compiled for its time
//     --forms=lite|half|full              only the forms with these features (default: all)
// Sections:
//     programs  what the driver's compiler says about each form (instructions, registers) and how long it took
//     pictures  each form's picture against the #if form's of the same features, texel by texel
//     draws     the GPU's time for each, interleaved, against the #if form
//     single    one feature after the other as a branch over a uniform, never taken, the rest off by the constant

#include "probe_base.hpp"
#include "probe_statistics.hpp"

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstring>
#include <fstream>
#include <iterator>
#include <random>
#include <sstream>

using namespace probe;


namespace
{
struct Piece
{
    size_t offset = 0;
    size_t bytes  = 0;
};

struct Resource
{
    uint32_t    set     = 0;
    uint32_t    binding = 0;
    std::string kind;     // ubo, ssbo, sampled, store
    std::string glslType; // sampler2D, usampler3D, ...
    std::string name;
    Piece       data[2]; // buffers: features off, on
};

struct Form
{
    std::string name;
    Piece       module;
    int64_t     constant = -1; // constant_id 1, or none
    uint32_t    pushed   = 0;  // the switches in the push constants
    std::string features;      // lite, half, full; any: made for the section "single"
};

struct Shader
{
    std::string           name;
    uint32_t              pushBytes = 0;
    uint32_t              switchAt  = 0; // where the switches lie in the push constants
    std::vector<std::string> switches; // the features' names, bit 0 first
    Piece                 vert;
    std::vector<Resource> resources;
    std::vector<Form>     forms;
    Form                  either; // any switch by the constant or by the push constant

    std::vector<VkDescriptorSetLayout> setLayouts;
    VkPipelineLayout                   layout = VK_NULL_HANDLE;
    std::vector<VkDescriptorSet>       sets[2]; // features off, on

    [[nodiscard]] const Form& form(std::string_view wanted) const
    {
        const auto at = std::ranges::find(forms, wanted, &Form::name);

        if (at == forms.end())
        {
            fatal("%s has no form %.*s", name.c_str(), static_cast<int>(wanted.size()), wanted.data());
        }

        return *at;
    }
};

constexpr const char* dataNames[2]{"off", "on"}; // whether the game's own uniforms ask for the features
constexpr VkFormat    targetFormat = VK_FORMAT_R8G8B8A8_UNORM;

[[nodiscard]] double now()
{
    return std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now().time_since_epoch()).count();
}


////////////////////////////////////////////////////////////
class Forms
{
public:
    explicit Forms(Base& theBase) : base{theBase}, noise(1u << 20)
    {
        const std::string folder = base.textOption("shaders", "");
        std::ifstream     binary{folder + "/forms.bin", std::ios::binary};
        blob.assign(std::istreambuf_iterator<char>{binary}, {});
        readList(folder + "/forms.txt", base.textOption("shader", ""));

        std::mt19937 random{4321};
        std::ranges::generate(noise, [&] { return static_cast<uint8_t>(random()); });

        for (Shader& shader : shaders)
        {
            prepare(shader);
        }
    }

    /// `salt` goes where a module's header means nothing: a driver that keeps programs by their bytes has none of these yet.
    [[nodiscard]] VkPipeline make(const Shader& shader, const Form& form, bool dataOn, uint32_t salt, VkPipelineCreateFlags flags, double* ms) const
    {
        const VkShaderModule vert = module(shader.vert, salt);
        const VkShaderModule frag = module(form.module, salt);

        const VkBool32                 on         = dataOn ? VK_TRUE : VK_FALSE;
        const VkSpecializationMapEntry vertEntry{.constantID = 100, .offset = 0, .size = 4};
        const VkSpecializationInfo     vertConstants{.mapEntryCount = 1, .pMapEntries = &vertEntry, .dataSize = 4, .pData = &on};
        const auto                     settings = static_cast<uint32_t>(std::max<int64_t>(form.constant, 0));
        const VkSpecializationMapEntry fragEntry{.constantID = 1, .offset = 0, .size = 4};
        const VkSpecializationInfo     fragConstants{.mapEntryCount = 1, .pMapEntries = &fragEntry, .dataSize = 4, .pData = &settings};

        const std::array stages{VkPipelineShaderStageCreateInfo{.sType  = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,
                                                                .stage  = VK_SHADER_STAGE_VERTEX_BIT,
                                                                .module = vert,
                                                                .pName  = "main",
                                                                .pSpecializationInfo = &vertConstants},
                                VkPipelineShaderStageCreateInfo{.sType  = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,
                                                                .stage  = VK_SHADER_STAGE_FRAGMENT_BIT,
                                                                .module = frag,
                                                                .pName  = "main",
                                                                .pSpecializationInfo = form.constant >= 0 ? &fragConstants : nullptr}};
        const VkPipelineVertexInputStateCreateInfo   vertexInput{.sType = VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO};
        const VkPipelineInputAssemblyStateCreateInfo assembly{.sType = VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO,
                                                              .topology = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST};
        const VkPipelineViewportStateCreateInfo      viewport{.sType = VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO,
                                                              .viewportCount = 1,
                                                              .scissorCount  = 1};
        const VkPipelineRasterizationStateCreateInfo rasterization{.sType = VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO,
                                                                   .polygonMode = VK_POLYGON_MODE_FILL,
                                                                   .lineWidth   = 1.f};
        const VkPipelineMultisampleStateCreateInfo   multisample{.sType = VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO,
                                                                 .rasterizationSamples = VK_SAMPLE_COUNT_1_BIT};
        const VkPipelineColorBlendAttachmentState    blend = opaque();
        const VkPipelineColorBlendStateCreateInfo    blending{.sType = VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO,
                                                              .attachmentCount = 1,
                                                              .pAttachments    = &blend};
        constexpr std::array                         dynamicStates{VK_DYNAMIC_STATE_VIEWPORT, VK_DYNAMIC_STATE_SCISSOR};
        const VkPipelineDynamicStateCreateInfo       dynamic{.sType             = VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO,
                                                             .dynamicStateCount = static_cast<uint32_t>(dynamicStates.size()),
                                                             .pDynamicStates    = dynamicStates.data()};
        const VkPipelineRenderingCreateInfo          rendering{.sType                = VK_STRUCTURE_TYPE_PIPELINE_RENDERING_CREATE_INFO,
                                                               .colorAttachmentCount = 1,
                                                               .pColorAttachmentFormats = &targetFormat};
        const VkGraphicsPipelineCreateInfo           info{.sType               = VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO,
                                                          .pNext               = base.device11 ? nullptr : &rendering,
                                                          .flags               = flags,
                                                          .stageCount          = static_cast<uint32_t>(stages.size()),
                                                          .pStages             = stages.data(),
                                                          .pVertexInputState   = &vertexInput,
                                                          .pInputAssemblyState = &assembly,
                                                          .pViewportState      = &viewport,
                                                          .pRasterizationState = &rasterization,
                                                          .pMultisampleState   = &multisample,
                                                          .pColorBlendState    = &blending,
                                                          .pDynamicState       = &dynamic,
                                                          .layout              = shader.layout,
                                                          .renderPass          = base.device11 ? base.renderPassFor({targetFormat}, {}, {})
                                                                                               : VK_NULL_HANDLE};
        VkPipeline                                   pipeline = VK_NULL_HANDLE;
        const double                                 start    = now();
        PROBE_VK(vkCreateGraphicsPipelines(base.device, VK_NULL_HANDLE, 1, &info, nullptr, &pipeline));

        if (ms != nullptr)
        {
            *ms = now() - start;
        }

        vkDestroyShaderModule(base.device, vert, nullptr);
        vkDestroyShaderModule(base.device, frag, nullptr);
        return pipeline;
    }

    /// The whole target covered `layers` times, inside a rendering.
    void draw(VkCommandBuffer cmd, const Shader& shader, const Form& form, bool dataOn, VkPipeline pipeline, uint32_t layers) const
    {
        const std::vector<VkDescriptorSet>& sets = shader.sets[dataOn ? 1 : 0];
        vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, pipeline);
        vkCmdBindDescriptorSets(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, shader.layout, 0, static_cast<uint32_t>(sets.size()), sets.data(), 0, nullptr);

        std::vector<uint8_t> pushed(shader.pushBytes);
        std::memcpy(pushed.data() + shader.switchAt, &form.pushed, sizeof(form.pushed));
        vkCmdPushConstants(cmd, shader.layout, VK_SHADER_STAGE_ALL, 0, shader.pushBytes, pushed.data());

        for (uint32_t i = 0; i < layers; ++i)
        {
            vkCmdDraw(cmd, 3, 1, 0, 0);
        }
    }

    std::vector<Shader> shaders;

private:
    void readList(const std::string& path, const std::string& only)
    {
        std::ifstream file{path};
        std::string   text;
        bool          wanted = false;

        while (std::getline(file, text))
        {
            std::istringstream words{text};
            std::string        kind;
            words >> kind;

            if (kind == "shader")
            {
                Shader   shader;
                uint32_t switches = 0;
                words >> shader.name >> switches >> shader.pushBytes >> shader.switchAt;
                shader.switches.assign(std::istream_iterator<std::string>{words}, {});
                shader.pushBytes = (std::max(shader.pushBytes, shader.switchAt + 4) + 3) / 4 * 4;
                wanted           = only.empty() || only == shader.name;

                if (wanted)
                {
                    shaders.push_back(std::move(shader));
                }
            }
            else if (!wanted)
            {
                continue;
            }
            else if (kind == "vert")
            {
                words >> shaders.back().vert.offset >> shaders.back().vert.bytes;
            }
            else if (kind == "binding")
            {
                Resource one;
                words >> one.set >> one.binding >> one.kind >> one.glslType >> one.name;
                shaders.back().resources.push_back(one);
            }
            else if (kind == "data")
            {
                uint32_t    set = 0, binding = 0;
                std::string state;
                Piece       piece;
                words >> set >> binding >> state >> piece.offset >> piece.bytes;

                for (Resource& one : shaders.back().resources)
                {
                    if (one.set == set && one.binding == binding)
                    {
                        one.data[state == "on" ? 1 : 0] = piece;
                    }
                }
            }
            else if (kind == "form")
            {
                Form form;
                words >> form.name >> form.module.offset >> form.module.bytes >> form.constant >> form.pushed >> form.features;

                if (form.features == "any")
                {
                    shaders.back().either = form;
                }
                else if (const std::string some = base.textOption("forms", ""); some.empty() || some == form.features)
                {
                    shaders.back().forms.push_back(form);
                }
            }
        }

        if (shaders.empty())
        {
            fatal("no shaders in %s: run shaderforms_pack.py", path.c_str());
        }
    }

    [[nodiscard]] VkShaderModule module(const Piece& piece, uint32_t salt) const
    {
        std::vector<uint32_t> words(piece.bytes / 4);
        std::memcpy(words.data(), blob.data() + piece.offset, piece.bytes);
        words[2] += salt;
        const VkShaderModuleCreateInfo info{.sType    = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO,
                                            .codeSize = piece.bytes,
                                            .pCode    = words.data()};
        VkShaderModule                 out = VK_NULL_HANDLE;
        PROBE_VK(vkCreateShaderModule(base.device, &info, nullptr, &out));
        return out;
    }

    [[nodiscard]] static VkDescriptorType typeOf(const Resource& one)
    {
        return one.kind == "ubo"       ? VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER
               : one.kind == "ssbo"    ? VK_DESCRIPTOR_TYPE_STORAGE_BUFFER
               : one.kind == "sampled" ? VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER
               : one.kind == "store"   ? VK_DESCRIPTOR_TYPE_STORAGE_IMAGE
                                       : VK_DESCRIPTOR_TYPE_MAX_ENUM;
    }

    void prepare(Shader& shader)
    {
        std::vector<std::vector<Binding>> bindings;

        for (const Resource& one : shader.resources)
        {
            bindings.resize(std::max<size_t>(bindings.size(), one.set + 1));
            bindings[one.set].push_back({.binding = one.binding, .type = typeOf(one)});
        }

        for (const std::vector<Binding>& set : bindings)
        {
            shader.setLayouts.push_back(base.makeSetLayout(set));
        }

        shader.layout = base.makePipelineLayout(shader.setLayouts, shader.pushBytes);

        for (int on = 0; on < 2; ++on)
        {
            for (const VkDescriptorSetLayout layout : shader.setLayouts)
            {
                shader.sets[on].push_back(base.makeSet(layout));
            }
        }

        for (const Resource& one : shader.resources)
        {
            for (int on = 0; on < 2; ++on)
            {
                const VkDescriptorSet set = shader.sets[on][one.set];

                if (one.kind == "ubo" || one.kind == "ssbo")
                {
                    const Piece&             piece = one.data[on];
                    const VkBufferUsageFlags usage = one.kind == "ubo" ? VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT : VK_BUFFER_USAGE_STORAGE_BUFFER_BIT;
                    const Buffer buffer = base.makeBuffer(piece.bytes, usage | VK_BUFFER_USAGE_TRANSFER_DST_BIT, Mem::gpu, one.name.c_str());
                    base.write(buffer, blob.data() + piece.offset, piece.bytes);
                    base.bind(set, one.binding, typeOf(one), buffer);
                }
                else
                {
                    // (Black where light would drown the rest, or where the data asks for no fullbrights.)
                    const bool  black = one.name == "DlightTex" || (one.name == "FullbrightTex" && on == 0);
                    const auto& [view, layout, sampler] = texture(one.glslType, black);
                    base.bind(set, one.binding, typeOf(one), view, layout, sampler);
                }
            }
        }
    }

    struct Texture
    {
        VkImageView   view    = VK_NULL_HANDLE;
        VkImageLayout layout  = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
        VkSampler     sampler = VK_NULL_HANDLE;
    };

    /// One dummy a GLSL type: noise with mips, a shadow map that shadows nothing, light clusters with six lights each.
    const Texture& texture(const std::string& type, bool black)
    {
        const auto [at, isNew] = textures.try_emplace(type + (black ? " black" : ""));
        Texture& out           = at->second;

        if (!isNew)
        {
            return out;
        }

        if (type == "sampler2DShadow")
        {
            const Image image = base.makeImage({.format = VK_FORMAT_D16_UNORM, .width = 512, .height = 512, .usage = sampledImage | copyTarget});
            base.run([&](VkCommandBuffer cmd)
            {
                base.barrier(cmd, image, use::nothing, use::copyTo);
                const VkClearDepthStencilValue far{};
                const VkImageSubresourceRange  all{VK_IMAGE_ASPECT_DEPTH_BIT, 0, 1, 0, 1};
                vkCmdClearDepthStencilImage(cmd, image.image, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, &far, 1, &all);
                base.barrier(cmd, image, use::copyTo, use::sampled);
            });
            out.view    = image.view;
            out.sampler = base.makeSampler({.address = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE, .compare = VK_COMPARE_OP_GREATER_OR_EQUAL});
            return out;
        }

        const bool integers = type[0] == 'u';
        const bool store    = type.find("image") != std::string::npos;
        const bool cube     = type.ends_with("Cube");
        const bool array    = type.ends_with("Array");
        const bool volume   = type.ends_with("3D");
        ImageDesc  desc{.format = store ? VK_FORMAT_R32G32B32A32_UINT : integers ? VK_FORMAT_R16_UINT : VK_FORMAT_R8G8B8A8_UNORM,
                        .width  = volume ? 32u : cube ? 64u : 512u,
                        .height = store ? 16u : volume ? 32u : cube ? 64u : 512u,
                        .depth  = volume ? 32u : 1u,
                        .layers = cube ? 6u : array ? 4u : 1u,
                        .mips   = integers || volume ? 1u : cube ? 6u : 8u,
                        .usage  = (store ? storageImage : sampledImage) | copyTarget,
                        .cube   = cube,
                        .array  = array};
        const Image image = base.makeImage(desc);
        const Use   to    = store ? in(use::sampledInFragment, VK_IMAGE_LAYOUT_GENERAL) : use::sampled;
        out.layout        = to.layout;
        out.view          = image.view;
        out.sampler       = base.makeSampler({.filter = integers ? VK_FILTER_NEAREST : VK_FILTER_LINEAR,
                                              .mip = integers ? VK_SAMPLER_MIPMAP_MODE_NEAREST : VK_SAMPLER_MIPMAP_MODE_LINEAR});
        bool first        = true;

        for (uint32_t layer = 0; layer < desc.layers; ++layer)
        {
            for (uint32_t mip = 0; mip < desc.mips; ++mip)
            {
                std::vector<uint8_t> texels = texelsOf(desc, mip, layer, store, integers);

                if (black)
                {
                    std::ranges::fill(texels, uint8_t{0});
                }

                const size_t slice = texels.size() / desc.depth;

                for (uint32_t z = 0; z < desc.depth; ++z)
                {
                    base.writeImage(image, texels.data() + z * slice, slice, first ? use::nothing : to, to, {.mip = mip, .layer = layer, .z = z});
                    first = false;
                }
            }
        }

        return out;
    }

    [[nodiscard]] std::vector<uint8_t> texelsOf(const ImageDesc& desc, uint32_t mip, uint32_t layer, bool store, bool integers) const
    {
        const uint32_t       width  = std::max(desc.width >> mip, 1u);
        const uint32_t       height = std::max(desc.height >> mip, 1u);
        const size_t         texels = static_cast<size_t>(width) * height * desc.depth;
        std::vector<uint8_t> out(texels * formatInfo(desc.format).bytes);

        if (store)
        {
            constexpr std::array<uint32_t, 4> lights{0x3F, 0, 0, 0};

            for (size_t i = 0; i < texels; ++i)
            {
                std::memcpy(out.data() + i * sizeof(lights), lights.data(), sizeof(lights));
            }
        }
        else if (!integers)
        {
            // Smooth noise: random values at every 16th texel, straight lines between them; so mips need no filtering.
            const uint32_t step = std::max(16u >> mip, 1u);

            for (size_t i = 0; i < texels; ++i)
            {
                const auto     x    = static_cast<uint32_t>(i % width), y = static_cast<uint32_t>(i / width % height);
                const auto     z    = static_cast<uint32_t>(i / width / height);
                const uint32_t x0   = x / step, y0 = y / step;
                const float    fx   = static_cast<float>(x % step) / static_cast<float>(step);
                const float    fy   = static_cast<float>(y % step) / static_cast<float>(step);
                const uint32_t wrap = std::max(width / step, 1u);

                for (uint32_t c = 0; c < 4; ++c)
                {
                    const auto at = [&](uint32_t u, uint32_t v)
                    { return static_cast<float>(noise[((u % wrap) * 4099u + (v % wrap) * 131101u + (z + layer) * 769u + c * 8209u) & 0xFFFFFu]); };
                    const float value = (at(x0, y0) * (1 - fx) + at(x0 + 1, y0) * fx) * (1 - fy) +
                                        (at(x0, y0 + 1) * (1 - fx) + at(x0 + 1, y0 + 1) * fx) * fy;
                    out[i * 4 + c] = static_cast<uint8_t>(64.f + value * 0.7f); // (alpha too: neither 0 nor all lit)
                }
            }
        }

        return out;
    }

    Base&                          base;
    std::vector<char>              blob;
    std::vector<uint8_t>           noise;
    std::map<std::string, Texture> textures;
};


////////////////////////////////////////////////////////////
void sectionPrograms(Base& base, const Forms& forms)
{
    const auto compiles = static_cast<int>(base.option("compiles", 5));
    auto       salt     = static_cast<uint32_t>(std::chrono::system_clock::now().time_since_epoch().count() / 1000);

    for (const Shader& shader : forms.shaders)
    {
        // The times: every form once a round, new bytes each time, each round beginning with another.
        std::vector<std::vector<double>> times(shader.forms.size());

        for (int round = 0; round < compiles; ++round)
        {
            for (size_t k = 0; k < shader.forms.size(); ++k)
            {
                const size_t     i        = (k + static_cast<size_t>(round) * 3) % shader.forms.size();
                double           ms       = 0.0;
                const VkPipeline pipeline = forms.make(shader, shader.forms[i], true, ++salt, 0, &ms);
                times[i].push_back(ms);
                vkDestroyPipeline(base.device, pipeline, nullptr);
            }
        }

        for (size_t i = 0; i < shader.forms.size(); ++i)
        {
            const Form&  form   = shader.forms[i];
            const Spread spread = spreadOf(times[i]);
            Line         line{"value"};
            line.add("name", shader.name + " " + form.name)
                .add("value", spread.median)
                .add("unit", "ms to compile")
                .add("min", spread.min)
                .add("max", spread.max)
                .add("spirv_kb", static_cast<double>(form.module.bytes) / 1024.0);

            if (!base.has("pipelineExecutableInfo"))
            {
                continue;
            }

            const VkPipeline pipeline = forms.make(shader, form, true, 0, VK_PIPELINE_CREATE_CAPTURE_STATISTICS_BIT_KHR, nullptr);

            for (const Executable& one : executablesOf(base, pipeline))
            {
                if ((one.stages & VK_SHADER_STAGE_FRAGMENT_BIT) != 0u)
                {
                    line.add(one.name, one.text());
                }
            }

            vkDestroyPipeline(base.device, pipeline, nullptr);
        }
    }
}


////////////////////////////////////////////////////////////
/// The target and what it takes to draw into it.
struct Canvas
{
    explicit Canvas(Base& theBase) :
        base{theBase},
        image{theBase.makeImage({.format = targetFormat,
                                 .width  = static_cast<uint32_t>(theBase.option("width", 1680)),
                                 .height = static_cast<uint32_t>(theBase.option("height", 1760)),
                                 .usage  = colourTarget | copySource})}
    {
    }

    void record(VkCommandBuffer cmd, const std::function<void()>& draws) const
    {
        base.barrier(cmd, image, in(use::colour, VK_IMAGE_LAYOUT_UNDEFINED), use::colour);
        base.beginRendering(cmd, {image.desc.width, image.desc.height}, {{.view = image.view, .load = VK_ATTACHMENT_LOAD_OP_DONT_CARE}});
        draws();
        base.endRendering(cmd);
    }

    Base& base;
    Image image;
};

/// How far two pictures are apart: texels that differ at all, those that do by more than 3 of 255 in a channel, and the
/// largest difference. Two programs of the same arithmetic round differently, and where a shader branches on such a number
/// (parallax mapping's hit, an occluder's edge) single texels jump: on the Quest 583 of 3 million by up to 11, after
/// spirv-opt. A switch the wrong way moves a third of the picture.
struct Difference
{
    size_t texels  = 0;
    size_t visible = 0;
    int    largest = 0;

    /// `all`: the picture's texels.
    [[nodiscard]] bool same(double all) const
    {
        return static_cast<double>(visible) <= all * 1e-3;
    }
};

[[nodiscard]] Difference differenceOf(const Pixels& a, const Pixels& b)
{
    Difference out;

    for (size_t i = 0; i + 4 <= a.data.size(); i += 4)
    {
        int most = 0;

        for (size_t c = 0; c < 4; ++c)
        {
            most = std::max(most, std::abs(static_cast<int>(a.data[i + c]) - static_cast<int>(b.data[i + c])));
        }

        out.texels += most > 0 ? 1 : 0;
        out.visible += most > 3 ? 1 : 0;
        out.largest = std::max(out.largest, most);
    }

    return out;
}

void sectionPictures(Base& base, const Forms& forms, const Canvas& canvas)
{
    const double texels = static_cast<double>(canvas.image.desc.width) * canvas.image.desc.height;

    for (const Shader& shader : forms.shaders)
    {
        const auto drawn = [&](const Form& form, bool on)
        {
            const VkPipeline pipeline = forms.make(shader, form, on, 0, 0, nullptr);
            base.run([&](VkCommandBuffer cmd) { canvas.record(cmd, [&] { forms.draw(cmd, shader, form, on, pipeline, 1); }); });
            vkDestroyPipeline(base.device, pipeline, nullptr);
            return base.readImage(canvas.image, use::colour);
        };

        for (const bool on : {false, true})
        {
            std::map<std::string, Pixels> right; // the #if form's picture, by features

            for (const std::string features : {"lite", "half", "full"})
            {
                if (std::ranges::find(shader.forms, "if_" + features, &Form::name) == shader.forms.end())
                {
                    fatal("the pictures need all forms: no --forms with them");
                }

                right[features] = drawn(shader.form("if_" + features), on);
                base.savePng(textOf("%s_%s_%s", shader.name.c_str(), features.c_str(), dataNames[on ? 1 : 0]), right[features]);
            }

            for (const Form& form : shader.forms)
            {
                const Difference one = differenceOf(drawn(form, on), right[form.features]);
                check(textOf("%s, data %s: %s gives the #if form's picture", shader.name.c_str(), dataNames[on ? 1 : 0], form.name.c_str()),
                      one.same(texels), "%.3f %% of the texels differ, %zu by more than 3, by at most %d of 255",
                      100.0 * static_cast<double>(one.texels) / texels, one.visible, one.largest);
            }

            const Difference most = differenceOf(right["full"], right["lite"]);
            Line{"value"}
                .add("name", textOf("%s, data %s: full against lite", shader.name.c_str(), dataNames[on ? 1 : 0]))
                .add("value", 100.0 * static_cast<double>(most.texels) / texels)
                .add("unit", "% of the texels differ")
                .add("largest", most.largest);

            if (on)
            {
                // The comparison must be able to fail: a form with one switch the wrong way, and the shader with all features.
                Form wrong = shader.form("spec_lite");
                wrong.constant ^= 1; // the first switch: parallax mapping back on
                const Difference one = differenceOf(drawn(wrong, on), right["lite"]);
                fault(textOf("%s: one switch the wrong way is seen", shader.name.c_str()), !one.same(texels),
                      "%.1f %% of the texels, by at most %d", 100.0 * static_cast<double>(one.texels) / texels, one.largest);
                fault(textOf("%s: all switches the wrong way are seen", shader.name.c_str()), !most.same(texels), "at most %d", most.largest);
            }
        }
    }
}


////////////////////////////////////////////////////////////
void sectionDraws(Base& base, const Forms& forms, const Canvas& canvas)
{
    const auto layers = static_cast<uint32_t>(base.option("layers", 1));

    for (const Shader& shader : forms.shaders)
    {
        for (const bool on : {false, true})
        {
            std::vector<VkPipeline> pipelines;
            std::vector<Variant>    variants;

            for (const Form& form : shader.forms)
            {
                const VkPipeline pipeline = pipelines.emplace_back(forms.make(shader, form, on, 0, 0, nullptr));
                variants.push_back({form.name, [&, pipeline, on](VkCommandBuffer cmd)
                                    { canvas.record(cmd, [&] { forms.draw(cmd, shader, form, on, pipeline, layers); }); }});
            }

            (void)base.measure(textOf("%s, data %s", shader.name.c_str(), dataNames[on ? 1 : 0]), variants);

            for (const VkPipeline pipeline : pipelines)
            {
                vkDestroyPipeline(base.device, pipeline, nullptr);
            }
        }
    }
}

////////////////////////////////////////////////////////////
void sectionSingle(Base& base, const Forms& forms, const Canvas& canvas)
{
    const auto layers = static_cast<uint32_t>(base.option("layers", 1));

    for (const Shader& shader : forms.shaders)
    {
        std::vector<Form> made;
        const uint32_t    every = (1u << shader.switches.size()) - 1;
        const auto        add   = [&](std::string name, uint32_t branches)
        {
            Form& one    = made.emplace_back(shader.either);
            one.name     = std::move(name);
            one.constant = every & ~branches;
            one.pushed   = branches;
        };
        add("all off", 0);
        add("all off, twin", 0);

        for (size_t i = 0; i < shader.switches.size(); ++i)
        {
            add(shader.switches[i], 1u << i);
        }

        add("all branches", every);

        std::vector<VkPipeline> pipelines;
        std::vector<Variant>    variants;

        for (const Form& form : made)
        {
            const VkPipeline pipeline = pipelines.emplace_back(forms.make(shader, form, false, 0, 0, nullptr));
            variants.push_back({form.name, [&, pipeline](VkCommandBuffer cmd)
                                { canvas.record(cmd, [&] { forms.draw(cmd, shader, form, false, pipeline, layers); }); }});
        }

        (void)base.measure(shader.name + ", one branch", variants);

        for (const VkPipeline pipeline : pipelines)
        {
            vkDestroyPipeline(base.device, pipeline, nullptr);
        }
    }
}
} // namespace


int main(int argc, char** argv)
{
    Base         base{argc, argv, {.name = "shaderforms"}};
    const Forms  forms{base};
    const Canvas canvas{base};

    if (base.section("programs"))
    {
        sectionPrograms(base, forms);
    }

    if (base.section("pictures"))
    {
        sectionPictures(base, forms, canvas);
    }

    if (base.section("draws"))
    {
        sectionDraws(base, forms, canvas);
    }

    if (base.section("single"))
    {
        sectionSingle(base, forms, canvas);
    }

    return base.finish();
}
