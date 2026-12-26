// probe_passes_kit.hpp -- what probe_passes.cpp measures with: render passes of any shape, and a scene to draw in them.

#pragma once

#include "probe_base.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstring>
#include <iterator>
#include <map>
#include <memory>
#include <optional>
#include <string>
#include <vector>

namespace passes
{
using namespace probe;

////////////////////////////////////////////////////////////
// Render passes.

/// How a pass is told to the driver: a VkRenderPass object, or vkCmdBeginRendering.
enum class Api
{
    object,
    dynamic,
};

/// An image in a pass. It is in the layout of its first use before (when it is loaded) and in that of its last use
/// after: use::colour, or for a depth that was only read in the last step, read-only.
struct Attachment
{
    const Image*            image = nullptr;
    VkAttachmentLoadOp      load  = VK_ATTACHMENT_LOAD_OP_CLEAR;
    VkAttachmentStoreOp     store = VK_ATTACHMENT_STORE_OP_STORE;
    std::optional<uint32_t> layer = {}; // this one alone; none: all
};

/// A subpass; the numbers are places in PassDesc::attachments.
struct Step
{
    std::vector<uint32_t>   colours;
    std::optional<uint32_t> depth;
    bool                    depthReadOnly = false;
    bool                    marks         = false; // with depthReadOnly: the stencil is written all the same
    std::vector<uint32_t>   inputs;                // read by the shader in the tile (of a depth image: the depth)
    std::vector<uint32_t>   resolves;              // one for each colour
    std::optional<uint32_t> depthResolve;          // depth and stencil, sample 0
};

struct PassDesc
{
    Api                     api      = Api::object;
    VkExtent2D              size     = {};
    uint32_t                viewMask = 0;
    std::vector<Attachment> attachments;
    std::vector<Step>       steps;

    std::optional<uint32_t> densityMap;      // a place in attachments
    bool                    offsets = false; // the density map can be moved: end() takes offsets
    std::optional<uint32_t> rateMap;
    VkExtent2D              rateTexel = {};

    uint32_t tileSamples = 1; // more: multisampled in the tile alone (VK_EXT_multisampled_render_to_single_sampled)

    bool alone = false; // nothing that still runs touches the pass's images: it waits for nothing

    // Mistakes to make on purpose.
    bool wholeDependency = false; // between the steps: neither by region nor by view
    bool noDependency    = false; // between the steps: none
};

class Pass
{
public:
    Pass(Base& theBase, PassDesc theDesc) : base{theBase}, desc{std::move(theDesc)}
    {
        clears.resize(desc.attachments.size()); // (0 everywhere: black, and the far end of the reversed depth)

        for (const Attachment& what : desc.attachments)
        {
            views.push_back(what.layer.has_value() ? base.makeView(*what.image, {.baseLayer = *what.layer, .layers = 1})
                                                   : what.image->view);
        }

        if (desc.api == Api::object)
        {
            makeObject();
        }
        else if (desc.steps.size() != 1 || !desc.steps[0].inputs.empty())
        {
            fatal("dynamic rendering has one step and no inputs");
        }
    }

    void begin(VkCommandBuffer cmd, bool flipped = false) const
    {
        if (desc.api == Api::object)
        {
            const VkRenderPassBeginInfo info{.sType           = VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO,
                                             .renderPass      = object,
                                             .framebuffer     = framebuffer,
                                             .renderArea      = {{0, 0}, desc.size},
                                             .clearValueCount = static_cast<uint32_t>(clears.size()),
                                             .pClearValues    = clears.data()};
            const VkSubpassBeginInfo    contents{.sType    = VK_STRUCTURE_TYPE_SUBPASS_BEGIN_INFO,
                                                 .contents = VK_SUBPASS_CONTENTS_INLINE};
            vkCmdBeginRenderPass2(cmd, &info, &contents);
        }
        else
        {
            beginDynamic(cmd);
        }

        Base::setViewport(cmd, desc.size, flipped);
    }

    /// The next step. With several views everything bound before is undefined after it (the specification's words, and
    /// the validation layer reports what isn't bound again); the viewport is set here.
    void next(VkCommandBuffer cmd, bool flipped = false) const
    {
        const VkSubpassBeginInfo contents{.sType    = VK_STRUCTURE_TYPE_SUBPASS_BEGIN_INFO,
                                          .contents = VK_SUBPASS_CONTENTS_INLINE};
        const VkSubpassEndInfo   end{.sType = VK_STRUCTURE_TYPE_SUBPASS_END_INFO};
        vkCmdNextSubpass2(cmd, &contents, &end);
        Base::setViewport(cmd, desc.size, flipped);
    }

    /// `offsets`: how far the density map is moved, one for each view.
    void end(VkCommandBuffer cmd, const std::vector<VkOffset2D>& offsets = {}) const
    {
        if (desc.api == Api::dynamic)
        {
            base.endRendering(cmd);
            return;
        }

        const VkSubpassFragmentDensityMapOffsetEndInfoQCOM
            moved{.sType                      = VK_STRUCTURE_TYPE_SUBPASS_FRAGMENT_DENSITY_MAP_OFFSET_END_INFO_QCOM,
                  .fragmentDensityOffsetCount = static_cast<uint32_t>(offsets.size()),
                  .pFragmentDensityOffsets    = offsets.data()};
        const VkSubpassEndInfo info{.sType = VK_STRUCTURE_TYPE_SUBPASS_END_INFO, .pNext = offsets.empty() ? nullptr : &moved};
        vkCmdEndRenderPass2(cmd, &info);
    }

    /// Makes `pipeline` one for this pass's step.
    void fill(GraphicsDesc& pipeline, uint32_t step = 0) const
    {
        const Step& where = desc.steps.at(step);
        pipeline.colours.clear();

        for (const uint32_t colour : where.colours)
        {
            pipeline.colours.push_back(formatOf(colour));
        }

        const std::optional<uint32_t> any = where.colours.empty() ? where.depth : std::optional{where.colours[0]};
        pipeline.samples = desc.tileSamples > 1 ? desc.tileSamples : desc.attachments[any.value()].image->desc.samples;

        if (desc.api == Api::object)
        {
            pipeline.renderPass = object;
            pipeline.subpass    = step;
            return;
        }

        if (where.depth.has_value())
        {
            pipeline.depth = pipeline.stencil = formatOf(*where.depth);
        }

        pipeline.viewMask = desc.viewMask;
        pipeline.flags |= desc.densityMap.has_value() ? VK_PIPELINE_CREATE_RENDERING_FRAGMENT_DENSITY_MAP_ATTACHMENT_BIT_EXT
                                                      : 0;
        pipeline.flags |= desc.rateMap.has_value() ? VK_PIPELINE_CREATE_RENDERING_FRAGMENT_SHADING_RATE_ATTACHMENT_BIT_KHR
                                                   : 0;
    }

    /// The layout an attachment is in during a step: a descriptor for an input must name it.
    [[nodiscard]] VkImageLayout layoutIn(uint32_t step, uint32_t attachment) const
    {
        const Step& where   = desc.steps[step];
        const bool  isInput = holds(where.inputs, attachment);

        if (where.depth == attachment)
        {
            return where.depthReadOnly && where.marks ? VK_IMAGE_LAYOUT_DEPTH_READ_ONLY_STENCIL_ATTACHMENT_OPTIMAL
                   : where.depthReadOnly              ? VK_IMAGE_LAYOUT_DEPTH_STENCIL_READ_ONLY_OPTIMAL
                                                      : VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL;
        }

        if (where.depthResolve == attachment)
        {
            return VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL;
        }

        if (holds(where.colours, attachment))
        {
            return isInput ? VK_IMAGE_LAYOUT_GENERAL : VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;
        }

        if (holds(where.resolves, attachment))
        {
            return VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;
        }

        if (isInput)
        {
            return isDepth(attachment) ? VK_IMAGE_LAYOUT_DEPTH_STENCIL_READ_ONLY_OPTIMAL
                                       : VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
        }

        return VK_IMAGE_LAYOUT_UNDEFINED; // not in this step
    }

    /// The tiles the driver cuts the pass into; empty when it doesn't say.
    [[nodiscard]] std::vector<VkTilePropertiesQCOM> tiles() const
    {
        std::vector<VkTilePropertiesQCOM> list;

        if (desc.api != Api::object || !base.has("tileProperties"))
        {
            return list;
        }

        uint32_t count = 0;
        PROBE_VK(vkGetFramebufferTilePropertiesQCOM(base.device, framebuffer, &count, nullptr));
        list.resize(count, {.sType = VK_STRUCTURE_TYPE_TILE_PROPERTIES_QCOM});
        PROBE_VK(vkGetFramebufferTilePropertiesQCOM(base.device, framebuffer, &count, list.data()));
        return list;
    }

    /// A value line about the tiles.
    void describe(const std::string& name) const
    {
        const std::vector<VkTilePropertiesQCOM> list = tiles();

        if (!list.empty())
        {
            const VkExtent3D& size = list[0].tileSize;
            Line{"value"}
                .add("name", "tiles, " + name)
                .add("value", list.size())
                .add("tile", textOf("%ux%ux%u", size.width, size.height, size.depth))
                .add("apron", textOf("%ux%u", list[0].apronSize.width, list[0].apronSize.height));
        }
    }

    /// The view of an attachment, for an input's descriptor.
    [[nodiscard]] VkImageView viewOf(uint32_t attachment) const
    {
        return views[attachment];
    }

    [[nodiscard]] const PassDesc& what() const
    {
        return desc;
    }

private:
    [[nodiscard]] static bool holds(const std::vector<uint32_t>& list, uint32_t attachment)
    {
        return std::ranges::find(list, attachment) != list.end();
    }

    [[nodiscard]] VkFormat formatOf(uint32_t attachment) const
    {
        return desc.attachments.at(attachment).image->desc.format;
    }

    [[nodiscard]] bool isDepth(uint32_t attachment) const
    {
        return (formatInfo(formatOf(attachment)).aspects & VK_IMAGE_ASPECT_DEPTH_BIT) != 0;
    }

    [[nodiscard]] VkImageLayout mapLayout(uint32_t attachment) const
    {
        return desc.densityMap == attachment ? VK_IMAGE_LAYOUT_FRAGMENT_DENSITY_MAP_OPTIMAL_EXT
               : desc.rateMap == attachment  ? VK_IMAGE_LAYOUT_FRAGMENT_SHADING_RATE_ATTACHMENT_OPTIMAL_KHR
                                             : VK_IMAGE_LAYOUT_UNDEFINED;
    }

    void makeObject()
    {
        const uint32_t steps = static_cast<uint32_t>(desc.steps.size());

        std::vector<VkAttachmentDescription2> attachments;

        for (uint32_t i = 0; i < desc.attachments.size(); ++i)
        {
            VkImageLayout first = mapLayout(i);
            VkImageLayout last  = first;

            for (uint32_t step = 0; step < steps; ++step)
            {
                const VkImageLayout here = layoutIn(step, i);
                first                    = first == VK_IMAGE_LAYOUT_UNDEFINED ? here : first;
                last                     = here == VK_IMAGE_LAYOUT_UNDEFINED ? last : here;
            }

            const Attachment& what   = desc.attachments[i];
            const bool        isMap  = mapLayout(i) != VK_IMAGE_LAYOUT_UNDEFINED;
            const bool        loaded = what.load == VK_ATTACHMENT_LOAD_OP_LOAD || isMap;

            attachments.push_back(
                {.sType          = VK_STRUCTURE_TYPE_ATTACHMENT_DESCRIPTION_2,
                 .format         = formatOf(i),
                 .samples        = static_cast<VkSampleCountFlagBits>(what.image->desc.samples),
                 .loadOp         = isMap ? VK_ATTACHMENT_LOAD_OP_LOAD : what.load,
                 .storeOp        = isMap ? VK_ATTACHMENT_STORE_OP_DONT_CARE : what.store,
                 .stencilLoadOp  = what.load,
                 .stencilStoreOp = what.store,
                 .initialLayout  = loaded ? first : VK_IMAGE_LAYOUT_UNDEFINED,
                 .finalLayout    = last == VK_IMAGE_LAYOUT_GENERAL ? VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL : last});
        }

        /// What a VkSubpassDescription2 points at.
        struct Parts
        {
            std::vector<VkAttachmentReference2>        colours, inputs, resolves;
            VkAttachmentReference2                     depth{}, depthResolve{}, rate{};
            VkSubpassDescriptionDepthStencilResolve    depthMode{};
            VkMultisampledRenderToSingleSampledInfoEXT tileSamples{};
            VkFragmentShadingRateAttachmentInfoKHR     rates{};
        };

        std::vector<Parts>                 parts(steps);
        std::vector<VkSubpassDescription2> subpasses;

        for (uint32_t step = 0; step < steps; ++step)
        {
            const Step& from = desc.steps[step];
            Parts&      to   = parts[step];

            const auto reference = [&](uint32_t attachment)
            {
                return VkAttachmentReference2{.sType      = VK_STRUCTURE_TYPE_ATTACHMENT_REFERENCE_2,
                                              .attachment = attachment,
                                              .layout     = layoutIn(step, attachment),
                                              .aspectMask = isDepth(attachment) ? VkFlags{VK_IMAGE_ASPECT_DEPTH_BIT}
                                                                                : VkFlags{VK_IMAGE_ASPECT_COLOR_BIT}};
            };

            std::ranges::transform(from.colours, std::back_inserter(to.colours), reference);
            std::ranges::transform(from.inputs, std::back_inserter(to.inputs), reference);
            std::ranges::transform(from.resolves, std::back_inserter(to.resolves), reference);

            const void* chain = nullptr;

            if (from.depth.has_value())
            {
                to.depth = reference(*from.depth);

                if (from.depthResolve.has_value() || desc.tileSamples > 1)
                {
                    to.depthMode = {.sType              = VK_STRUCTURE_TYPE_SUBPASS_DESCRIPTION_DEPTH_STENCIL_RESOLVE,
                                    .pNext              = chain,
                                    .depthResolveMode   = VK_RESOLVE_MODE_SAMPLE_ZERO_BIT,
                                    .stencilResolveMode = VK_RESOLVE_MODE_SAMPLE_ZERO_BIT};

                    if (from.depthResolve.has_value())
                    {
                        to.depthResolve                             = reference(*from.depthResolve);
                        to.depthMode.pDepthStencilResolveAttachment = &to.depthResolve;
                    }

                    chain = &to.depthMode;
                }
            }

            if (desc.tileSamples > 1)
            {
                to.tileSamples = {.sType = VK_STRUCTURE_TYPE_MULTISAMPLED_RENDER_TO_SINGLE_SAMPLED_INFO_EXT,
                                  .pNext = chain,
                                  .multisampledRenderToSingleSampledEnable = VK_TRUE,
                                  .rasterizationSamples = static_cast<VkSampleCountFlagBits>(desc.tileSamples)};
                chain          = &to.tileSamples;
            }

            if (desc.rateMap.has_value())
            {
                to.rate  = {.sType      = VK_STRUCTURE_TYPE_ATTACHMENT_REFERENCE_2,
                            .attachment = *desc.rateMap,
                            .layout     = mapLayout(*desc.rateMap)};
                to.rates = {.sType = VK_STRUCTURE_TYPE_FRAGMENT_SHADING_RATE_ATTACHMENT_INFO_KHR,
                            .pNext = chain,
                            .pFragmentShadingRateAttachment = &to.rate,
                            .shadingRateAttachmentTexelSize = desc.rateTexel};
                chain    = &to.rates;
            }

            subpasses.push_back(
                {.sType                   = VK_STRUCTURE_TYPE_SUBPASS_DESCRIPTION_2,
                 .pNext                   = chain,
                 .pipelineBindPoint       = VK_PIPELINE_BIND_POINT_GRAPHICS,
                 .viewMask                = desc.viewMask,
                 .inputAttachmentCount    = static_cast<uint32_t>(to.inputs.size()),
                 .pInputAttachments       = to.inputs.data(),
                 .colorAttachmentCount    = static_cast<uint32_t>(to.colours.size()),
                 .pColorAttachments       = to.colours.data(),
                 .pResolveAttachments     = to.resolves.empty() ? nullptr : to.resolves.data(),
                 .pDepthStencilAttachment = from.depth.has_value() ? &to.depth : nullptr});
        }

        // The pass comes after whatever wrote its attachments; each step after the one before it, pixel by pixel.
        constexpr VkPipelineStageFlags attachmentStages = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT |
                                                          VK_PIPELINE_STAGE_EARLY_FRAGMENT_TESTS_BIT |
                                                          VK_PIPELINE_STAGE_LATE_FRAGMENT_TESTS_BIT;
        constexpr VkAccessFlags writes = VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT | VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT;
        constexpr VkAccessFlags all = writes | VK_ACCESS_COLOR_ATTACHMENT_READ_BIT |
                                      VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_READ_BIT;

        std::vector<VkSubpassDependency2> dependencies;

        if (!desc.alone)
        {
            dependencies.push_back(
                {.sType         = VK_STRUCTURE_TYPE_SUBPASS_DEPENDENCY_2,
                 .srcSubpass    = VK_SUBPASS_EXTERNAL,
                 .dstSubpass    = 0,
                 .srcStageMask  = attachmentStages,
                 .dstStageMask  = attachmentStages,
                 .srcAccessMask = writes,
                 .dstAccessMask = all});
        }

        for (uint32_t step = 1; step < steps && !desc.noDependency; ++step)
        {
            const VkDependencyFlags local = VK_DEPENDENCY_BY_REGION_BIT |
                                            (desc.viewMask != 0 ? VkFlags{VK_DEPENDENCY_VIEW_LOCAL_BIT} : VkFlags{0});
            dependencies.push_back(
                {.sType           = VK_STRUCTURE_TYPE_SUBPASS_DEPENDENCY_2,
                 .srcSubpass      = step - 1,
                 .dstSubpass      = step,
                 .srcStageMask    = attachmentStages,
                 .dstStageMask    = attachmentStages | VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT,
                 .srcAccessMask   = writes,
                 .dstAccessMask   = all | VK_ACCESS_INPUT_ATTACHMENT_READ_BIT,
                 .dependencyFlags = desc.wholeDependency ? VkFlags{0} : local});
        }

        const VkRenderPassFragmentDensityMapCreateInfoEXT
            density{.sType                        = VK_STRUCTURE_TYPE_RENDER_PASS_FRAGMENT_DENSITY_MAP_CREATE_INFO_EXT,
                    .fragmentDensityMapAttachment = {.attachment = desc.densityMap.value_or(0),
                                                     .layout     = VK_IMAGE_LAYOUT_FRAGMENT_DENSITY_MAP_OPTIMAL_EXT}};

        const VkRenderPassCreateInfo2 info{.sType                   = VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO_2,
                                           .pNext                   = desc.densityMap.has_value() ? &density : nullptr,
                                           .attachmentCount         = static_cast<uint32_t>(attachments.size()),
                                           .pAttachments            = attachments.data(),
                                           .subpassCount            = steps,
                                           .pSubpasses              = subpasses.data(),
                                           .dependencyCount         = static_cast<uint32_t>(dependencies.size()),
                                           .pDependencies           = dependencies.data(),
                                           .correlatedViewMaskCount = desc.viewMask != 0 ? 1u : 0u,
                                           .pCorrelatedViewMasks    = &desc.viewMask};
        PROBE_VK(vkCreateRenderPass2(base.device, &info, nullptr, &object));
        base.atExit([device = base.device, made = object] { vkDestroyRenderPass(device, made, nullptr); });

        const VkFramebufferCreateInfo frame{.sType           = VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO,
                                            .renderPass      = object,
                                            .attachmentCount = static_cast<uint32_t>(views.size()),
                                            .pAttachments    = views.data(),
                                            .width           = desc.size.width,
                                            .height          = desc.size.height,
                                            .layers          = 1};
        PROBE_VK(vkCreateFramebuffer(base.device, &frame, nullptr, &framebuffer));
        base.atExit([device = base.device, made = framebuffer] { vkDestroyFramebuffer(device, made, nullptr); });
    }

    /// Dynamic rendering doesn't change layouts: a pass that clears does it here.
    void beginDynamic(VkCommandBuffer cmd) const
    {
        const Step& step = desc.steps[0];

        std::vector<VkImageMemoryBarrier2> barriers;

        for (uint32_t i = 0; i < desc.attachments.size(); ++i)
        {
            const Attachment& what  = desc.attachments[i];
            const Use         usual = isDepth(i) ? use::depth : use::colour;
            const bool        kept  = what.load == VK_ATTACHMENT_LOAD_OP_LOAD;

            if (mapLayout(i) == VK_IMAGE_LAYOUT_UNDEFINED)
            {
                barriers.push_back(
                    {.sType               = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER_2,
                     .srcStageMask        = usual.stage,
                     .srcAccessMask       = usual.access,
                     .dstStageMask        = usual.stage,
                     .dstAccessMask       = usual.access,
                     .oldLayout           = kept ? usual.layout : VK_IMAGE_LAYOUT_UNDEFINED,
                     .newLayout           = usual.layout,
                     .srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED,
                     .dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED,
                     .image               = what.image->image,
                     .subresourceRange    = {.aspectMask     = formatInfo(formatOf(i)).aspects,
                                             .levelCount     = 1,
                                             .baseArrayLayer = what.layer.value_or(0),
                                             .layerCount     = what.layer.has_value() ? 1 : VK_REMAINING_ARRAY_LAYERS}});
            }
        }

        const VkDependencyInfo order{.sType                   = VK_STRUCTURE_TYPE_DEPENDENCY_INFO,
                                     .imageMemoryBarrierCount = static_cast<uint32_t>(barriers.size()),
                                     .pImageMemoryBarriers    = barriers.data()};
        vkCmdPipelineBarrier2(cmd, &order);

        const auto target = [&](uint32_t attachment)
        {
            const Attachment& what = desc.attachments[attachment];
            return Target{
                .view = views[attachment], .load = what.load, .store = what.store, .hiddenSamples = desc.tileSamples > 1};
        };

        std::vector<Target> colours;

        for (size_t i = 0; i < step.colours.size(); ++i)
        {
            colours.push_back(target(step.colours[i]));

            if (!step.resolves.empty())
            {
                colours.back().resolve = views[step.resolves[i]];
            }
        }

        Target depth;

        if (step.depth.has_value())
        {
            depth             = target(*step.depth);
            depth.resolveMode = VK_RESOLVE_MODE_SAMPLE_ZERO_BIT;
            depth.resolve     = step.depthResolve.has_value() ? views[*step.depthResolve] : VK_NULL_HANDLE;
        }

        const void* chain = nullptr;

        const VkRenderingFragmentDensityMapAttachmentInfoEXT
            density{.sType       = VK_STRUCTURE_TYPE_RENDERING_FRAGMENT_DENSITY_MAP_ATTACHMENT_INFO_EXT,
                    .imageView   = desc.densityMap.has_value() ? views[*desc.densityMap] : VK_NULL_HANDLE,
                    .imageLayout = VK_IMAGE_LAYOUT_FRAGMENT_DENSITY_MAP_OPTIMAL_EXT};
        const VkRenderingFragmentShadingRateAttachmentInfoKHR
            rates{.sType       = VK_STRUCTURE_TYPE_RENDERING_FRAGMENT_SHADING_RATE_ATTACHMENT_INFO_KHR,
                  .imageView   = desc.rateMap.has_value() ? views[*desc.rateMap] : VK_NULL_HANDLE,
                  .imageLayout = VK_IMAGE_LAYOUT_FRAGMENT_SHADING_RATE_ATTACHMENT_OPTIMAL_KHR,
                  .shadingRateAttachmentTexelSize = desc.rateTexel};
        const VkMultisampledRenderToSingleSampledInfoEXT
            samples{.sType = VK_STRUCTURE_TYPE_MULTISAMPLED_RENDER_TO_SINGLE_SAMPLED_INFO_EXT,
                    .multisampledRenderToSingleSampledEnable = VK_TRUE,
                    .rasterizationSamples                    = static_cast<VkSampleCountFlagBits>(desc.tileSamples)};

        // (never two of them in one pass here)
        chain = desc.densityMap.has_value() ? static_cast<const void*>(&density)
                : desc.rateMap.has_value()  ? static_cast<const void*>(&rates)
                : desc.tileSamples > 1      ? static_cast<const void*>(&samples)
                                            : nullptr;

        base.beginRendering(cmd,
                            desc.size,
                            colours,
                            {.depth    = step.depth.has_value() ? &depth : nullptr,
                             .stencil  = step.depth.has_value() ? &depth : nullptr,
                             .viewMask = desc.viewMask,
                             .next     = chain});
    }

    Base&                     base;
    PassDesc                  desc;
    std::vector<VkClearValue> clears;
    std::vector<VkImageView>  views; // of the attachments
    VkRenderPass              object      = VK_NULL_HANDLE;
    VkFramebuffer             framebuffer = VK_NULL_HANDLE;
};


////////////////////////////////////////////////////////////
// The scene.

/// The shaders' push constants. (The pipeline layouts have 128 bytes, for the test of what those cost.)
struct Push
{
    uint32_t draw    = 0;
    uint32_t view    = 0;
    uint32_t texture = 0;
    uint32_t spare   = 0;
};

inline constexpr uint32_t pushBytes = 128;

/// How the opaque draws follow each other.
enum class Order
{
    farFirst, // each layer hidden by the next: the worst for a renderer that trusts the order
    nearFirst,
    mixed,
};

/// How a surface is shaded and tested.
struct Look
{
    std::string           frag = "probe_passes.frag"; // empty: depth alone
    std::vector<Constant> constants;                  // (0: steps of arithmetic, 1: textures read)
    VkPipelineLayout      layout = VK_NULL_HANDLE;    // null: the table of textures

    std::optional<VkPipelineColorBlendAttachmentState> blend; // none: blending off
    bool                                               depthTest  = true;
    bool                                               depthWrite = true;
    VkCompareOp                                        depthOp    = VK_COMPARE_OP_GREATER_OR_EQUAL;
    bool                                               marks      = false; // writes marksValue into the stencil
    uint32_t                                           marksValue = 1;
    uint32_t                                           marksMask = 0xFF; // 0: the stencil test is on and writes nothing
    VkStencilOp                                        marksOp   = VK_STENCIL_OP_REPLACE;
    std::vector<VkDynamicState>                        dynamic;
    VkPipelineCreateFlags                              flags = 0;
    const void*                                        next  = nullptr;
    bool                                               firstAlone = false; // writes nothing but the first of the colours
};

/// 300 opaque patches in three layers (the farthest covers all, the next three quarters, the nearest half of the view:
/// 2.25 layers), then 40 blended ones, seen from two eyes 6 cm apart. A patch is a grid of its own vertices, a draw of
/// its own, with textures of its own. Depth is reversed, as the game's.
class Scene
{
public:
    static constexpr uint32_t opaqueDraws  = 300;
    static constexpr uint32_t blendedDraws = 40;
    static constexpr uint32_t textures     = 64;
    static constexpr uint32_t textureSize  = 256;

    /// `grid`: squares along a patch's edge; a patch has 2 * grid * grid triangles.
    Scene(Base& theBase, uint32_t grid) : patchIndices{6 * grid * grid}, base{theBase}
    {
        makeGeometry(grid);
        makeViews();
        makeTextures();
        makeSets();
    }

    Scene(const Scene&)            = delete;
    Scene& operator=(const Scene&) = delete;

    /// A pipeline that draws the scene's vertices in a step of a pass.
    [[nodiscard]] VkPipeline pipeline(const Pass& pass, const Look& look, uint32_t step = 0) const
    {
        GraphicsDesc desc{.layout    = look.layout != VK_NULL_HANDLE ? look.layout : tableLayout,
                          .vert      = pass.what().viewMask != 0 ? "probe_passes.vert" : "probe_passes.vert.single",
                          .frag      = look.frag,
                          .constants = look.constants,
                          .vertexBindings   = {{0, sizeof(Vertex), VK_VERTEX_INPUT_RATE_VERTEX}},
                          .vertexAttributes = {{0, 0, VK_FORMAT_R32G32B32_SFLOAT, offsetof(Vertex, position)},
                                               {1, 0, VK_FORMAT_R32G32_SFLOAT, offsetof(Vertex, uv)},
                                               {2, 0, VK_FORMAT_R32G32_SFLOAT, offsetof(Vertex, lightUv)}},
                          .depthTest        = look.depthTest,
                          .depthWrite       = look.depthWrite,
                          .depthOp          = look.depthOp,
                          .stencilTest      = look.marks,
                          .dynamic          = look.dynamic,
                          .flags            = look.flags,
                          .next             = look.next};
        desc.stencilFront = desc.stencilBack =
            {.failOp      = VK_STENCIL_OP_KEEP,
             .passOp      = look.marksOp,
             .depthFailOp = VK_STENCIL_OP_KEEP,
             .compareOp   = VK_COMPARE_OP_ALWAYS,
             .compareMask = 0xFF,
             .writeMask   = look.marksMask,
             .reference   = look.marksValue};
        pass.fill(desc, step);
        desc.blend.assign(desc.colours.size(), look.blend.value_or(opaque()));

        // (Depth alone may be in a pass with colour.)
        for (size_t i = look.frag.empty() ? 0 : 1; i < desc.blend.size() && (look.frag.empty() || look.firstAlone); ++i)
        {
            desc.blend[i].colorWriteMask = 0;
        }

        return base.makeGraphics(desc);
    }

    /// Vertices, indices, the view's set and the table's.
    void bind(VkCommandBuffer cmd) const
    {
        const VkDeviceSize                   zero = 0;
        const std::array<VkDescriptorSet, 2> sets{viewSet, tableSet};
        vkCmdBindVertexBuffers(cmd, 0, 1, &vertices.buffer, &zero);
        vkCmdBindIndexBuffer(cmd, indices.buffer, 0, VK_INDEX_TYPE_UINT16);
        vkCmdBindDescriptorSets(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, tableLayout, 0, 2, sets.data(), 0, nullptr);
    }

    void push(VkCommandBuffer cmd, uint32_t patch, uint32_t view = 0) const
    {
        const Push data{.draw = patch, .view = view, .texture = textureOf(patch)};
        vkCmdPushConstants(cmd, tableLayout, VK_SHADER_STAGE_ALL, 0, sizeof(data), &data);
    }

    /// One patch, its push constants set before.
    void drawPatch(VkCommandBuffer cmd, uint32_t patch) const
    {
        vkCmdDrawIndexed(cmd, patchIndices, 1, 0, static_cast<int32_t>(patch * patchVertices), 0);
    }

    void draw(VkCommandBuffer cmd, uint32_t patch, uint32_t view = 0) const
    {
        push(cmd, patch, view);
        drawPatch(cmd, patch);
    }

    /// The opaque patches number `first` to `first + count` of an order.
    void drawOpaque(VkCommandBuffer cmd, Order order, uint32_t view = 0, uint32_t first = 0, uint32_t count = opaqueDraws) const
    {
        for (uint32_t i = first; i < first + count; ++i)
        {
            draw(cmd, patchAt(order, i), view);
        }
    }

    void drawBlended(VkCommandBuffer cmd, uint32_t view = 0) const
    {
        for (uint32_t i = 0; i < blendedDraws; ++i)
        {
            draw(cmd, opaqueDraws + i, view);
        }
    }

    [[nodiscard]] static uint32_t patchAt(Order order, uint32_t place)
    {
        switch (order)
        {
            case Order::farFirst:
                return place;
            case Order::nearFirst:
                return opaqueDraws - 1 - place;
            case Order::mixed:
                return place * 157 % opaqueDraws; // (157 and 300 have no common factor: each once)
        }

        return place;
    }

    [[nodiscard]] static uint32_t textureOf(uint32_t patch)
    {
        return patch * 7 % (textures - 2); // (a draw reads up to three, one after the other)
    }

    /// The opaque patches in one indirect draw, in the order given.
    [[nodiscard]] Buffer indirect(Order order, uint32_t count) const
    {
        std::vector<VkDrawIndexedIndirectCommand> commands;

        for (uint32_t i = 0; i < count; ++i)
        {
            const uint32_t patch = patchAt(order, i % opaqueDraws);
            commands.push_back({patchIndices, 1, 0, static_cast<int32_t>(patch * patchVertices), patch});
        }

        const VkDeviceSize bytes  = commands.size() * sizeof(commands[0]);
        const Buffer       buffer = base.makeBuffer(bytes, VK_BUFFER_USAGE_INDIRECT_BUFFER_BIT, Mem::gpu, "indirect");
        base.write(buffer, commands.data(), bytes);
        return buffer;
    }

    uint32_t patchIndices  = 0;
    uint32_t patchVertices = 0;

    Buffer vertices;
    Buffer indices;
    Image  lightmap;
    Image  array; // all textures as the layers of one image

    std::vector<Image> images;
    VkSampler          sampler = VK_NULL_HANDLE;

    VkDescriptorSetLayout viewLayout     = VK_NULL_HANDLE; // set 0 of all
    VkDescriptorSetLayout tableSetLayout = VK_NULL_HANDLE;
    VkPipelineLayout      tableLayout    = VK_NULL_HANDLE;
    VkDescriptorSet       viewSet        = VK_NULL_HANDLE;
    VkDescriptorSet       tableSet       = VK_NULL_HANDLE;

private:
    struct Vertex
    {
        float position[3];
        float uv[2];
        float lightUv[2];
    };

    struct DrawData
    {
        float    tint[4];
        uint32_t texture;
        uint32_t spare[3];
    };

    struct Views
    {
        float viewProjection[2][16];
        float eye[2][4];
        float fog[4];
        float look[4];
    };

    /// The same numbers in every run.
    [[nodiscard]] static float noise(uint32_t seed)
    {
        seed = (seed ^ 61u) ^ (seed >> 16);
        seed *= 9u;
        seed ^= seed >> 4;
        seed *= 0x27d4eb2du;
        seed ^= seed >> 15;
        return static_cast<float>(seed % 10000) / 10000.f;
    }

    void makeGeometry(uint32_t grid)
    {
        struct Layer
        {
            float    distance;
            uint32_t columns, rows;
            bool (*there)(uint32_t column, uint32_t row);
        };

        // 144 + 90 + 66 patches; the blended ones are the last layer's 40.
        const std::array<Layer, 4> layers{
            {{20.f, 12, 12, [](uint32_t, uint32_t) { return true; }},
             {10.f, 12, 10, [](uint32_t column, uint32_t row) { return (column + row * 2) % 4 != 0; }},
             {5.f, 12, 11, [](uint32_t column, uint32_t row) { return (column + row) % 2 == 0; }},
             {3.f, 10, 8, [](uint32_t column, uint32_t row) { return (column + row) % 2 == 1; }}}};

        std::vector<Vertex>   vertexData;
        std::vector<uint16_t> indexData;
        uint32_t              patches = 0;

        patchVertices = (grid + 1) * (grid + 1);

        // On the screen the patches lie side by side and reach a little beyond the edge. How far a point is, is a wave
        // over the whole layer: neighbours meet, and no layer cuts through the next.
        for (const Layer& layer : layers)
        {
            for (uint32_t row = 0; row < layer.rows; ++row)
            {
                for (uint32_t column = 0; column < layer.columns; ++column)
                {
                    if (!layer.there(column, row))
                    {
                        continue;
                    }

                    for (uint32_t j = 0; j <= grid; ++j)
                    {
                        for (uint32_t i = 0; i <= grid; ++i)
                        {
                            const float u = static_cast<float>(i) / static_cast<float>(grid);
                            const float v = static_cast<float>(j) / static_cast<float>(grid);
                            const float x = ((static_cast<float>(column) + u) / static_cast<float>(layer.columns) * 2.f -
                                             1.f) *
                                            1.05f;
                            const float y = ((static_cast<float>(row) + v) / static_cast<float>(layer.rows) * 2.f - 1.f) *
                                            1.05f;
                            const float depth = layer.distance * (1.f + 0.05f * std::sin(x * 9.f) * std::cos(y * 7.f));

                            vertexData.push_back({{x * depth, y * depth, -depth},
                                                  {u * 2.f, v * 2.f},
                                                  {(static_cast<float>(patches % 16) + 0.1f + u * 0.8f) / 16.f,
                                                   (static_cast<float>(patches / 16) + 0.1f + v * 0.8f) / 32.f}});
                        }
                    }

                    ++patches;
                }
            }
        }

        if (patches != opaqueDraws + blendedDraws || patchVertices > 65535)
        {
            fatal("the scene has %u patches of %u vertices", patches, patchVertices);
        }

        for (uint32_t j = 0; j < grid; ++j)
        {
            for (uint32_t i = 0; i < grid; ++i)
            {
                const uint32_t corner = j * (grid + 1) + i;

                for (const uint32_t add : {0u, 1u, grid + 1, grid + 1, 1u, grid + 2})
                {
                    indexData.push_back(static_cast<uint16_t>(corner + add));
                }
            }
        }

        std::vector<DrawData> drawData;

        for (uint32_t i = 0; i < patches; ++i)
        {
            const float alpha = i < opaqueDraws ? 1.f : 0.5f;
            drawData.push_back(
                {{0.6f + 0.4f * noise(3 * i), 0.6f + 0.4f * noise(3 * i + 1), 0.6f + 0.4f * noise(3 * i + 2), alpha},
                 textureOf(i),
                 {}});
        }

        // Decals and lights of the world's shader: about, on the layers.
        std::vector<std::array<float, 4>> thingData;

        for (uint32_t i = 0; i < 32; ++i)
        {
            const float distance = i % 2 == 0 ? 10.f : 5.f;
            const bool  light    = i >= 6;
            thingData.push_back({(noise(i + 900) * 2.f - 1.f) * distance,
                                 (noise(i + 950) * 2.f - 1.f) * distance,
                                 light ? 1.f - distance : -distance,
                                 light ? 6.f : 2.f});
            thingData.push_back({noise(i + 400), noise(i + 450), noise(i + 500), light ? 1.f : 0.8f});
        }

        const auto fill = [&](const auto& data, VkBufferUsageFlags usage, const char* name)
        {
            const VkDeviceSize bytes  = data.size() * sizeof(data[0]);
            const Buffer       buffer = base.makeBuffer(bytes, usage, Mem::gpu, name);
            base.write(buffer, data.data(), bytes);
            return buffer;
        };

        vertices = fill(vertexData, VK_BUFFER_USAGE_VERTEX_BUFFER_BIT, "vertices");
        indices  = fill(indexData, VK_BUFFER_USAGE_INDEX_BUFFER_BIT, "indices");
        draws    = fill(drawData, VK_BUFFER_USAGE_STORAGE_BUFFER_BIT, "draws");
        things   = fill(thingData, VK_BUFFER_USAGE_STORAGE_BUFFER_BIT, "things");
    }

    void makeViews()
    {
        // Straight ahead, 90 degrees high and wide whatever the target's shape, y down as Vulkan has it, depth = 0.1 / distance.
        Views data{.fog = {0.2f, 0.25f, 0.3f, 0.03f}, .look = {1.3f, 0.02f, 1.6f, 0.4f}};

        for (int view = 0; view < 2; ++view)
        {
            const float across = view == 0 ? -0.03f : 0.03f;
            float*      m      = data.viewProjection[view]; // columns
            m[0]               = 1.f;
            m[5]               = 1.f;
            m[11]              = -1.f;
            m[12]              = -across;
            m[14]              = 0.1f;
            data.eye[view][0]  = across;
        }

        views = base.makeBuffer(sizeof(data), VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT, Mem::gpu, "views");
        base.write(views, &data, sizeof(data));
    }

    void makeTextures()
    {
        constexpr uint32_t levels = 9;
        static_assert(textureSize >> (levels - 1) == 1);

        // Every texture its own colour and pattern, so that a wrong one shows.
        std::vector<uint8_t>           data;
        std::vector<VkBufferImageCopy> regions; // (one texture's)

        for (uint32_t which = 0; which < textures; ++which)
        {
            for (uint32_t level = 0; level < levels; ++level)
            {
                const uint32_t edge = textureSize >> level;

                if (which == 0)
                {
                    regions.push_back({.bufferOffset     = data.size(),
                                       .imageSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, level, 0, 1},
                                       .imageExtent      = {edge, edge, 1}});
                }

                for (uint32_t y = 0; y < edge; ++y)
                {
                    for (uint32_t x = 0; x < edge; ++x)
                    {
                        const uint32_t tile  = ((x << level) >> 5) + ((y << level) >> 5) * 8;
                        const uint32_t grain = level < 2 ? ((x * 31 + y * 17 + which * 13) ^ (x * y)) & 31 : 16;

                        for (uint32_t channel = 0; channel < 4; ++channel)
                        {
                            const float shade = 0.4f + 0.3f * noise(which * 4 + channel) + 0.17f * noise(tile + which * 64);
                            data.push_back(static_cast<uint8_t>(shade * 255.f) + static_cast<uint8_t>(grain));
                        }
                    }
                }
            }
        }

        const VkDeviceSize one = data.size() / textures;
        Buffer source          = base.makeBuffer(data.size(), VK_BUFFER_USAGE_TRANSFER_SRC_BIT, Mem::staging, "texels");
        base.write(source, data.data(), data.size());

        const ImageDesc desc{.width  = textureSize,
                             .height = textureSize,
                             .mips   = levels,
                             .usage  = sampledImage | copyTarget,
                             .name   = "texture"};
        ImageDesc       arrayDesc = desc;
        arrayDesc.layers          = textures;
        array                     = base.makeImage(arrayDesc);

        for (uint32_t which = 0; which < textures; ++which)
        {
            images.push_back(base.makeImage(desc));
        }

        base.run([&](VkCommandBuffer cmd)
        {
            base.barrier(cmd, array, use::nothing, use::copyTo);

            for (uint32_t which = 0; which < textures; ++which)
            {
                std::vector<VkBufferImageCopy> mine = regions;

                for (VkBufferImageCopy& region : mine)
                {
                    region.bufferOffset += which * one;
                }

                base.barrier(cmd, images[which], use::nothing, use::copyTo);
                vkCmdCopyBufferToImage(cmd,
                                       source.buffer,
                                       images[which].image,
                                       VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
                                       static_cast<uint32_t>(mine.size()),
                                       mine.data());
                base.barrier(cmd, images[which], use::copyTo, use::sampled);

                for (VkBufferImageCopy& region : mine)
                {
                    region.imageSubresource.baseArrayLayer = which;
                }

                vkCmdCopyBufferToImage(cmd,
                                       source.buffer,
                                       array.image,
                                       VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
                                       static_cast<uint32_t>(mine.size()),
                                       mine.data());
            }

            base.barrier(cmd, array, use::copyTo, use::sampled);
        });
        base.destroy(source);

        constexpr uint32_t   edge = 512;
        std::vector<uint8_t> light;

        for (uint32_t i = 0; i < edge * edge; ++i)
        {
            const uint32_t block = i % edge / 8 + i / edge / 8 * 64;

            for (uint32_t channel = 0; channel < 4; ++channel)
            {
                light.push_back(static_cast<uint8_t>(130.f + 120.f * noise(block * 4 + channel)));
            }
        }

        lightmap = base.makeImage({.width = edge, .height = edge, .usage = sampledImage | copyTarget, .name = "lightmap"});
        base.writeImage(lightmap, light.data(), light.size(), use::nothing, use::sampled);
        sampler = base.makeSampler({});
    }

    void makeSets()
    {
        constexpr VkDescriptorType both = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
        viewLayout                      = base.makeSetLayout(
            {{.binding = 0, .type = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER},
             {.binding = 1, .type = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER},
             {.binding = 2, .type = both},
             {.binding = 3, .type = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER}});
        viewSet = base.makeSet(viewLayout);
        base.bind(viewSet, 0, VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER, views);
        base.bind(viewSet, 1, VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, draws);
        base.bind(viewSet, 2, both, lightmap.view, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL, sampler);
        base.bind(viewSet, 3, VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, things);

        // As large as the game's table, most of it empty.
        tableSetLayout = base.makeSetLayout(
            {{.binding = 0, .type = VK_DESCRIPTOR_TYPE_SAMPLER},
             {.binding = 1,
              .type    = VK_DESCRIPTOR_TYPE_SAMPLED_IMAGE,
              .count   = 65536,
              .flags   = VK_DESCRIPTOR_BINDING_UPDATE_AFTER_BIND_BIT | VK_DESCRIPTOR_BINDING_PARTIALLY_BOUND_BIT}});
        tableLayout = base.makePipelineLayout({viewLayout, tableSetLayout}, pushBytes);
        tableSet    = base.makeSet(tableSetLayout);
        base.bind(tableSet, 0, VK_DESCRIPTOR_TYPE_SAMPLER, VK_NULL_HANDLE, VK_IMAGE_LAYOUT_UNDEFINED, sampler);

        for (uint32_t i = 0; i < textures; ++i)
        {
            base.bind(tableSet,
                      1,
                      VK_DESCRIPTOR_TYPE_SAMPLED_IMAGE,
                      images[i].view,
                      VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL,
                      VK_NULL_HANDLE,
                      i);
        }
    }

    Base&  base;
    Buffer draws;
    Buffer things;
    Buffer views;
};


////////////////////////////////////////////////////////////
// Looking at what was drawn.

/// How many texels differ by more than `tolerance` in a channel, and by how much at most.
struct Difference
{
    uint32_t count = 0;
    float    most  = 0.f;
};

[[nodiscard]] inline Difference differenceOf(const Pixels& a, const Pixels& b, uint32_t tolerance = 1)
{
    Difference found;

    if (a.data.size() != b.data.size() || a.bytes != 4)
    {
        fatal("two pictures that can't be compared");
    }

    for (size_t texel = 0; texel < a.data.size(); texel += 4)
    {
        int most = 0;

        for (size_t channel = 0; channel < 4; ++channel)
        {
            most = std::max(most, std::abs(int{a.data[texel + channel]} - int{b.data[texel + channel]}));
        }

        found.count += static_cast<uint32_t>(most) > tolerance ? 1 : 0;
        found.most = std::max(found.most, static_cast<float>(most));
    }

    return found;
}

/// Counts the runs of the fragment shader in a pass: the tests that throw a fragment away before it is shaded show
/// here, whatever the clock does.
class FragmentCounter
{
public:
    explicit FragmentCounter(Base& theBase) : base{theBase}
    {
        if (base.has("pipelineStatisticsQuery"))
        {
            // (a pass of several views uses as many queries, one after the other)
            const VkQueryPoolCreateInfo info{.sType      = VK_STRUCTURE_TYPE_QUERY_POOL_CREATE_INFO,
                                             .queryType  = VK_QUERY_TYPE_PIPELINE_STATISTICS,
                                             .queryCount = views,
                                             .pipelineStatistics = VK_QUERY_PIPELINE_STATISTIC_FRAGMENT_SHADER_INVOCATIONS_BIT};
            PROBE_VK(vkCreateQueryPool(base.device, &info, nullptr, &pool));
            base.atExit([device = base.device, made = pool] { vkDestroyQueryPool(device, made, nullptr); });
        }
    }

    /// `draw` records what is counted, inside the pass's first step; `before` what runs before the pass, `rest` the
    /// pass's other steps. 0: the device can't count.
    [[nodiscard]] double count(const Pass&                                 pass,
                               const std::function<void(VkCommandBuffer)>& draw,
                               bool                                        flipped = false,
                               const std::function<void(VkCommandBuffer)>& before  = {},
                               const std::function<void(VkCommandBuffer)>& rest    = {}) const
    {
        if (pool == VK_NULL_HANDLE)
        {
            return 0.0;
        }

        vkResetQueryPool(base.device, pool, 0, views);
        base.run([&](VkCommandBuffer cmd)
        {
            if (before)
            {
                before(cmd);
            }

            pass.begin(cmd, flipped);
            vkCmdBeginQuery(cmd, pool, 0, 0);
            draw(cmd);
            vkCmdEndQuery(cmd, pool, 0);

            if (rest)
            {
                rest(cmd);
            }

            pass.end(cmd);
        });

        // Never waited for: the Quest's driver doesn't write the second view's query, and a wait would last forever.
        // (The submission is over. The first query has both views' counts there: twice what a pass of one view gives.)
        struct Result
        {
            uint64_t count, available;
        };

        std::array<Result, views> results{};
        const uint32_t            used = pass.what().viewMask != 0 ? views : 1;
        const VkResult read = vkGetQueryPoolResults(base.device,
                                                    pool,
                                                    0,
                                                    used,
                                                    sizeof(results),
                                                    results.data(),
                                                    sizeof(Result),
                                                    VK_QUERY_RESULT_64_BIT | VK_QUERY_RESULT_WITH_AVAILABILITY_BIT);

        PROBE_VK(read == VK_NOT_READY ? VK_SUCCESS : read);

        if (!said && used == views)
        {
            said = true;
            Line{"value"}
                .add("name", "fragment counts of a pass of two views")
                .add("value",
                     textOf("%llu %llu",
                            static_cast<unsigned long long>(results[0].count),
                            static_cast<unsigned long long>(results[1].count)))
                .add("available",
                     textOf("%llu %llu",
                            static_cast<unsigned long long>(results[0].available),
                            static_cast<unsigned long long>(results[1].available)));
        }

        return static_cast<double>(results[0].count + results[1].count);
    }

private:
    static constexpr uint32_t views = 2;

    Base&        base;
    VkQueryPool  pool = VK_NULL_HANDLE;
    mutable bool said = false;
};


////////////////////////////////////////////////////////////
// Steps that read what was drawn, and how finely a density map let a picture be shaded.

/// Set 1 of a step that reads what was drawn.
struct Reader
{
    VkPipelineLayout layout = VK_NULL_HANDLE;
    VkDescriptorSet  set    = VK_NULL_HANDLE;
};

struct Read
{
    VkImageView   view   = VK_NULL_HANDLE;
    VkImageLayout layout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
};

/// `sampler`: none: as input attachments, in the tile. `fixed`: the sampler is part of the layout, as a subsampled one has to be.
[[nodiscard]] inline Reader makeReader(Base& base, const Scene& scene, const std::vector<Read>& reads, VkSampler sampler, bool fixed = false)
{
    const VkDescriptorType type = sampler == VK_NULL_HANDLE ? VK_DESCRIPTOR_TYPE_INPUT_ATTACHMENT
                                                            : VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
    std::vector<Binding>   bindings;

    for (uint32_t i = 0; i < reads.size(); ++i)
    {
        bindings.push_back(
            {.binding = i, .type = type, .stages = VK_SHADER_STAGE_FRAGMENT_BIT, .samplers = fixed ? &sampler : nullptr});
    }

    const VkDescriptorSetLayout setLayout = base.makeSetLayout(bindings);
    const Reader reader{base.makePipelineLayout({scene.viewLayout, setLayout}, pushBytes), base.makeSet(setLayout)};

    for (uint32_t i = 0; i < reads.size(); ++i)
    {
        base.bind(reader.set, i, type, reads[i].view, reads[i].layout, sampler);
    }

    return reader;
}

/// A pipeline that fills the target of a step.
[[nodiscard]] inline VkPipeline makeFull(Base&         base,
                                  const Pass&   pass,
                                  uint32_t      step,
                                  const Reader& reader,
                                  const char*   frag,
                                  const void*   next = nullptr)
{
    GraphicsDesc desc{.layout = reader.layout, .vert = "probe_passes_full.vert", .frag = frag};
    pass.fill(desc, step);
    desc.next = next;
    return base.makeGraphics(desc);
}

inline void drawFull(VkCommandBuffer cmd, const Scene& scene, const Reader& reader, VkPipeline pipeline, uint32_t layer = 0)
{
    const std::array<VkDescriptorSet, 2> sets{scene.viewSet, reader.set};
    const Push                           push{.view = layer};
    vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, pipeline);
    vkCmdBindDescriptorSets(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, reader.layout, 0, 2, sets.data(), 0, nullptr);
    vkCmdPushConstants(cmd, reader.layout, VK_SHADER_STAGE_ALL, 0, sizeof(push), &push);
    vkCmdDraw(cmd, 3, 1, 0, 0);
}

[[nodiscard]] inline VkImageView depthOf(Base& base, const Image& image)
{
    return base.makeView(image, {.aspect = VK_IMAGE_ASPECT_DEPTH_BIT});
}

/// How much of a picture was shaded finely, and where. The picture holds 1 / the fragment's width in red, or that after
/// a finish's tone curve.
struct Fovea
{
    double fine         = 0.0; // the share of the pixels with the finest fragments
    double coarse       = 0.0; // of those with fragments of 3 pixels and more in width
    double centreX      = 0.0; // the middle of the fine part, in pixels
    double centreY      = 0.0;
    bool   cornerCoarse = false;
};

[[nodiscard]] inline Fovea foveaOf(const Pixels& pixels, bool toned)
{
    const int fine   = toned ? 190 : 242;
    const int coarse = toned ? 120 : 100;
    Fovea     found;
    double    count = 0.0;

    for (uint32_t y = 0; y < pixels.height; ++y)
    {
        for (uint32_t x = 0; x < pixels.width; ++x)
        {
            const int red = pixels.raw(x, y)[0];

            if (red >= fine)
            {
                found.centreX += x;
                found.centreY += y;
                count += 1.0;
            }

            found.coarse += red < coarse ? 1.0 : 0.0;
        }
    }

    const double all = static_cast<double>(pixels.width) * pixels.height;
    found.fine       = count / all;
    found.coarse /= all;
    found.centreX /= std::max(count, 1.0);
    found.centreY /= std::max(count, 1.0);
    found.cornerCoarse = pixels.raw(20, 20)[0] < fine && pixels.raw(pixels.width - 20, pixels.height - 20)[0] < fine;
    return found;
}

/// Which sizes of fragments a picture of the shader variants "size" and "rate" was drawn with, and their shares.
[[nodiscard]] inline std::string fragmentSizes(const Pixels& pixels)
{
    std::map<std::pair<int, int>, uint32_t> counts;

    for (uint32_t y = 0; y < pixels.height; ++y)
    {
        for (uint32_t x = 0; x < pixels.width; ++x)
        {
            const uint8_t* const texel = pixels.raw(x, y);
            const auto           edge  = [](uint8_t value)
            { return static_cast<int>(std::lround(255.0 / std::max<int>(value, 1))); };
            ++counts[{edge(texel[0]), edge(texel[1])}];
        }
    }

    std::string list;

    for (const auto& [size, count] : counts)
    {
        const double share = static_cast<double>(count) / pixels.width / pixels.height;

        if (share >= 0.005)
        {
            list += textOf("%s%dx%d %.0f%%", list.empty() ? "" : ", ", size.first, size.second, share * 100.0);
        }
    }

    return list;
}

} // namespace passes
