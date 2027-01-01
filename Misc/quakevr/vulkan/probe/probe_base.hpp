// probe_base.hpp -- what every Vulkan probe shares (docs/vr-port/vulkan/CAPS.md, docs/vr-port/archive/vulkan/MAP_*.md).
//
// A probe is a small program without window, sound, engine or game. It turns a belief about the drivers into a number or
// a yes or no, on Windows, on the Quest 3 (a native executable, started by adb shell) and on Linux (WSL, lavapipe).
//
// WRITING ONE. `probe_<name>.cpp` beside this file, its shaders in `shaders/probe_<name>*.<stage>`:
//
//     #include "probe_base.hpp"
//     using namespace probe;
//
//     int main(int argc, char** argv)
//     {
//         Base base{argc, argv, {.name = "example", .require = {"multiview"}}};
//
//         if (base.section("clear")) // (--only=clear,other runs only these)
//         {
//             const Image      image  = base.makeImage({.width = 64, .height = 64, .usage = colourTarget | copySource});
//             const VkPipeline shade  = base.makeGraphics({.layout  = base.makePipelineLayout({}, 16),
//                                                          .vert    = "probe_example.vert",
//                                                          .frag    = "probe_example.frag",
//                                                          .colours = {image.desc.format}});
//             base.run([&](VkCommandBuffer cmd)
//             {
//                 base.barrier(cmd, image, use::nothing, use::colour);
//                 base.beginRendering(cmd, {64, 64}, {{.view = image.view}});
//                 vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, shade);
//                 vkCmdDraw(cmd, 3, 1, 0, 0);
//                 base.endRendering(cmd);
//             });
//
//             const Pixels pixels = base.readImage(image, use::colour);
//             check("the middle is red", pixels.is(32, 32, {1, 0, 0, 1}), "got %s", pixels.text(32, 32).c_str());
//         }
//
//         return base.finish(); // 0 all good, 1 a check failed or validation spoke, 2 broken off, 3 the device can't
//     }
//
// Every Vulkan function of the SDK's header is a pointer of this namespace under its own name (null when the device
// doesn't have it). Whatever the base makes, it destroys in finish(); what a probe makes with a raw vkCreate... goes to
// base.atExit(...). A failed call goes through PROBE_VK(call): it says which call and where, and ends the run. The base
// is for one thread; only makeBuffer, makeImage, destroy and submit may be called from several.
//
// BUILDING AND RUNNING (build_probe.py and run_probe.py; their --help says more):
//
//     python build_probe.py example                          all three platforms (or --on windows,quest,linux)
//     python run_probe.py example                            builds, then runs on Windows under the validation layer
//     python run_probe.py example --on windows,quest,linux   the Quest under its lock: push, run, pull
//     python run_probe.py example --no-validation            for times: a time taken under the layer says nothing
//     python run_probe.py example --on quest --validate-all  the layer on the headset too (and in WSL)
//     python run_probe.py example -- --only=clear --size=64  what follows -- goes to the probe
//
// Results, pictures and binaries go to scratch/probe/ (not in git).
//
// THE FLAGS every probe has:
//     --list                 the devices; ends there
//     --device=1 / =4090     by index or by a part of its name (default: the first discrete one, else the first)
//     --without=a,b          leaves features or extensions out, by Vulkan's own name (multiDrawIndirect,
//                            VK_EXT_fragment_density_map); --without=all: Vulkan 1.3's mandatory ones alone
//     --lacking=a,b          takes the device for one that doesn't offer these extensions: does a probe skip as it should?
//     --with=a,b             switches on what is off by default (robustBufferAccess, nullDescriptor, ...) or was left out
//     --device11             instance and device asked for as Vulkan 1.1, as a Quest Pro has it (below)
//     --only=a,b             only these sections
//     --repeats=40           measured rounds of measure()
//     --alone --in-flight=2  measure(): each variant in a submission of its own; how many submissions are queued at once
//     --raw                  every single time in the "time" and "clock" lines too ("all_us")
//     --shaders=DIR --out=DIR --json=FILE    where the .spv files are, where pictures go, a copy of the result lines
//     --verbose              the validation layer's informative messages too
// A probe's own: base.option("size", 1024), base.textOption("mode", "a"), base.flag("slow"). An unknown one fails the run.
//
// A VULKAN 1.1 DEVICE (DESIGN.md section 8; base.device11). The Adreno 650 of the Quest Pro and the Quest 2 has no more:
// there the base chooses it by itself, elsewhere --device11 does, so that the same path runs on a device that is at hand.
// What Vulkan 1.2 and 1.3 have made core then comes from 13 extensions by name (required) and some more (used when there),
// each feature from its extension's own structure; a function newer than 1.1 is looked up as its name + KHR, + EXT, and
// only then as it is ("plain_functions" of the device line names those). Whatever the Adreno 650 lacks counts as lacking on
// every device ("hidden"): no dynamic rendering, so beginRendering opens a render pass object of the same meaning, and
// makeGraphics makes its pipelines for one. A probe that makes pipelines itself takes renderPassFor(). has() answers under
// the same names as ever.
//
// THE RESULTS are JSON, one object a line, on standard output (text for people goes to standard error). Every line has
// "kind" and "probe":
//     device      what the run is on, what is enabled, what the device lacks, the limits a design leans on
//     check       "name", "ok", "detail"
//     fault       "name", "reported", "detail": a mistake made on purpose, and whether the check it is meant for spoke up
//     value       "name", "value", "unit"
//     time        measure()'s, see there
//     clock       how the GPU's speed moved during a measure()
//     validation  a message of the layer that no ExpectMessages waited for (each kind once)
//     picture     "name", "file": savePng()'s, in --out
//     skip        the device lacks something the probe requires
//     end         always the last; without it the run broke off. "checks", "failed", "validation_errors", ...
// More fields: Line{"value"}.add("name", "x").add("value", 3);
//
// CHECKS THAT CAN FAIL. A probe that can't fail proves nothing. Next to each kind of check goes its deliberate fault:
//     fault("a shifted triangle is noticed", !sameAsExpected(shifted));
//     ExpectMessages expect{base, "SYNC-HAZARD"}; ...draw without the barrier...; fault("missing barrier", expect.count());
//
// A silent layer isn't proof of right barriers. Synchronisation validation (SDK 1.4.370, probe_hello) follows
// attachments, copies and what shaders reach through a plain descriptor, the latter only with the setting that
// run_probe.py switches on. It never reports what shaders reach by index in a bindless array or by buffer address, nor a
// race with an earlier submission once the program has waited for it or only asked for its timeline value, as
// Base::begin does. To test a barrier, take a plain descriptor and one submission.
//
// TIMES. measure() runs the variants in turn, round after round, each round starting with another one, and compares
// inside the round: the GPU's clock moves (on the Quest between 285 and 690 MHz by itself), so only times of the same
// round can be compared. Name the first variant what the others are judged against, and give it a twin: the twin's ratio
// is the noise. Times from different runs or devices don't compare. On a PC where other programs draw, a dispatch may be
// interrupted for milliseconds (seen: 3 in 10 of a dispatch of 0.18 ms, no draw of the same length): trust the median and
// gpu_us_min, not the mean, and look at --raw when p90 is far off. For timestamps of your own use Timestamps, or name
// BOTTOM_OF_PIPE: at ALL_COMMANDS the Quest's driver doesn't wait for a dispatch, and the next thing timed gets its time.

#pragma once

#ifndef VK_NO_PROTOTYPES
    #define VK_NO_PROTOTYPES
#endif
#include <vulkan/vulkan_core.h>

#include <array>
#include <cstddef>
#include <cstdint>
#include <deque>
#include <functional>
#include <map>
#include <memory>
#include <mutex>
#include <optional>
#include <set>
#include <string>
#include <string_view>
#include <type_traits>
#include <vector>


namespace probe
{
////////////////////////////////////////////////////////////
// Vulkan's functions, listed by build_probe.py from the SDK's header.

#define PROBE_GLOBAL(name)   extern PFN_##name name;
#define PROBE_INSTANCE(name) extern PFN_##name name;
#define PROBE_DEVICE(name)   extern PFN_##name name;
#include "probe_functions.inc"
#undef PROBE_GLOBAL
#undef PROBE_INSTANCE
#undef PROBE_DEVICE


////////////////////////////////////////////////////////////
// Results.

#if defined(__clang__) || defined(__GNUC__)
    #define PROBE_PRINTF(text, first) __attribute__((format(printf, text, first)))
#else
    #define PROBE_PRINTF(text, first)
#endif

/// One result line: the fields in the order they are added, printed when it goes out of scope.
class Line
{
public:
    explicit Line(std::string_view kind);
    ~Line();

    Line(const Line&)            = delete;
    Line& operator=(const Line&) = delete;

    Line& add(std::string_view key, std::string_view text);
    Line& add(std::string_view key, const char* text);
    Line& add(std::string_view key, const std::string& text);
    Line& add(std::string_view key, bool value);
    Line& add(std::string_view key, double value);
    Line& add(std::string_view key, const std::vector<std::string>& texts);
    Line& add(std::string_view key, const std::vector<double>& values);

    template <typename T>
        requires std::is_integral_v<T>
    Line& add(std::string_view key, T value)
    {
        return addNumber(key, std::to_string(value));
    }

private:
    Line& addNumber(std::string_view key, const std::string& digits);

    std::string json;
};

/// Text for people (standard error).
void note(const char* format, ...) PROBE_PRINTF(1, 2);

/// A check line. Returns `ok`.
bool check(std::string_view name, bool ok, const char* format = "", ...) PROBE_PRINTF(3, 4);

/// A deliberate mistake: `reported` says whether the check that is meant for it noticed. Returns `reported`.
bool fault(std::string_view name, bool reported, const char* format = "", ...) PROBE_PRINTF(3, 4);

/// A value line.
void value(std::string_view name, double number, std::string_view unit = "");
void value(std::string_view name, std::string_view text);

/// Says why, prints the end line and leaves with exit code 2.
[[noreturn]] void fatal(const char* format, ...) PROBE_PRINTF(1, 2);

/// Ends the run when a call failed. (A failure to be judged: look at the VkResult instead.)
void checkResult(VkResult result, const char* call, const char* file, int line);

#define PROBE_VK(call) ::probe::checkResult((call), #call, __FILE__, __LINE__)

[[nodiscard]] const char* resultName(VkResult result);
[[nodiscard]] const char* formatName(VkFormat format);

/// printf into a string.
[[nodiscard]] std::string textOf(const char* format, ...) PROBE_PRINTF(1, 2);


////////////////////////////////////////////////////////////
// Features. Which are switched on: the table in probe_base.cpp.

/// The feature structures the base knows. In Base::features: what is enabled (a structure whose extension isn't on is
/// all false and not in the device's chain); in Base::supported: what the device offers.
struct Features
{
    VkPhysicalDeviceFeatures2                   core{.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FEATURES_2};
    VkPhysicalDeviceVulkan11Features            v11{.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_1_FEATURES};
    VkPhysicalDeviceVulkan12Features            v12{.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_2_FEATURES};
    VkPhysicalDeviceVulkan13Features            v13{.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_3_FEATURES};
    VkPhysicalDeviceDepthClipControlFeaturesEXT depthClipControl{
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DEPTH_CLIP_CONTROL_FEATURES_EXT};
    VkPhysicalDeviceDepthClampZeroOneFeaturesEXT depthClampZeroOne{
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DEPTH_CLAMP_ZERO_ONE_FEATURES_EXT};
    VkPhysicalDeviceProvokingVertexFeaturesEXT provokingVertex{
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PROVOKING_VERTEX_FEATURES_EXT};
    VkPhysicalDeviceCustomBorderColorFeaturesEXT customBorderColor{
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_CUSTOM_BORDER_COLOR_FEATURES_EXT};
    VkPhysicalDeviceVertexInputDynamicStateFeaturesEXT vertexInputDynamicState{
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VERTEX_INPUT_DYNAMIC_STATE_FEATURES_EXT};
    VkPhysicalDeviceExtendedDynamicState3FeaturesEXT dynamicState3{
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_EXTENDED_DYNAMIC_STATE_3_FEATURES_EXT};
    VkPhysicalDeviceMaintenance5Features maintenance5{.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MAINTENANCE_5_FEATURES};
    VkPhysicalDevicePipelineBinaryFeaturesKHR pipelineBinary{
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PIPELINE_BINARY_FEATURES_KHR};
    VkPhysicalDevicePipelineExecutablePropertiesFeaturesKHR pipelineExecutable{
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PIPELINE_EXECUTABLE_PROPERTIES_FEATURES_KHR};
    VkPhysicalDeviceGraphicsPipelineLibraryFeaturesEXT graphicsPipelineLibrary{
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_GRAPHICS_PIPELINE_LIBRARY_FEATURES_EXT};
    VkPhysicalDeviceShaderObjectFeaturesEXT shaderObject{
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_OBJECT_FEATURES_EXT};
    VkPhysicalDeviceHostImageCopyFeatures hostImageCopy{.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_HOST_IMAGE_COPY_FEATURES};
    VkPhysicalDeviceFragmentDensityMapFeaturesEXT densityMap{
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FRAGMENT_DENSITY_MAP_FEATURES_EXT};
    VkPhysicalDeviceFragmentDensityMap2FeaturesEXT densityMap2{
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FRAGMENT_DENSITY_MAP_2_FEATURES_EXT};
    VkPhysicalDeviceFragmentDensityMapOffsetFeaturesQCOM densityMapOffset{
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FRAGMENT_DENSITY_MAP_OFFSET_FEATURES_QCOM};
    VkPhysicalDeviceFragmentShadingRateFeaturesKHR shadingRate{
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FRAGMENT_SHADING_RATE_FEATURES_KHR};
    VkPhysicalDeviceMultisampledRenderToSingleSampledFeaturesEXT renderToSingleSampled{
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MULTISAMPLED_RENDER_TO_SINGLE_SAMPLED_FEATURES_EXT};
    VkPhysicalDeviceDynamicRenderingLocalReadFeatures renderingLocalRead{
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DYNAMIC_RENDERING_LOCAL_READ_FEATURES};
    VkPhysicalDeviceRasterizationOrderAttachmentAccessFeaturesEXT rasterizationOrder{
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_RASTERIZATION_ORDER_ATTACHMENT_ACCESS_FEATURES_EXT};
    VkPhysicalDeviceMultiviewPerViewViewportsFeaturesQCOM perViewViewports{
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MULTIVIEW_PER_VIEW_VIEWPORTS_FEATURES_QCOM};
    VkPhysicalDeviceMultiviewPerViewRenderAreasFeaturesQCOM perViewRenderAreas{
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MULTIVIEW_PER_VIEW_RENDER_AREAS_FEATURES_QCOM};
    VkPhysicalDeviceTilePropertiesFeaturesQCOM tileProperties{
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_TILE_PROPERTIES_FEATURES_QCOM};
    VkPhysicalDeviceAccelerationStructureFeaturesKHR accelerationStructure{
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_ACCELERATION_STRUCTURE_FEATURES_KHR};
    VkPhysicalDeviceRayQueryFeaturesKHR rayQuery{.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_RAY_QUERY_FEATURES_KHR};
    VkPhysicalDeviceRobustness2FeaturesEXT robustness2{.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_ROBUSTNESS_2_FEATURES_EXT};
    VkPhysicalDeviceShaderClockFeaturesKHR shaderClock{.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_CLOCK_FEATURES_KHR};
    VkPhysicalDeviceFaultFeaturesEXT deviceFault{.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FAULT_FEATURES_EXT};
};


////////////////////////////////////////////////////////////
// Images, buffers, memory.

inline constexpr VkImageUsageFlags colourTarget = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT;
inline constexpr VkImageUsageFlags depthTarget  = VK_IMAGE_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT;
inline constexpr VkImageUsageFlags sampledImage = VK_IMAGE_USAGE_SAMPLED_BIT;
inline constexpr VkImageUsageFlags storageImage = VK_IMAGE_USAGE_STORAGE_BIT;
inline constexpr VkImageUsageFlags copySource   = VK_IMAGE_USAGE_TRANSFER_SRC_BIT;
inline constexpr VkImageUsageFlags copyTarget   = VK_IMAGE_USAGE_TRANSFER_DST_BIT;

/// Where a buffer lives.
enum class Mem
{
    gpu,     // device local; the CPU can't be sure to see it
    upload,  // the CPU writes, coherent; device local when the device has such memory (the Quest; a PC's resizable BAR)
    staging, // the CPU writes, coherent; not device local when there is a choice
    readback, // the CPU reads; cached when there is a choice
};

/// A piece of a memory block.
struct Memory
{
    VkDeviceMemory memory = VK_NULL_HANDLE;
    VkDeviceSize   offset = 0;
    VkDeviceSize   size   = 0;
    void*          mapped = nullptr;
    uint32_t       type   = 0;
};

/// `next`: chained into VkImageCreateInfo as it is.
struct ImageDesc
{
    VkFormat          format  = VK_FORMAT_R8G8B8A8_UNORM;
    uint32_t          width   = 1;
    uint32_t          height  = 1;
    uint32_t          depth   = 1; // more than 1: a 3D image
    uint32_t          layers  = 1; // more than 1: an array (a cube: 6, a cube array: a multiple of 6)
    uint32_t          mips    = 1;
    uint32_t          samples = 1;
    VkImageUsageFlags usage   = 0;
    bool              cube    = false;
    bool              array   = false; // an array view even of 1 layer
    bool transient = false; // lazily allocated memory when the device has it (attachments only, never stored)
    VkImageCreateFlags    flags  = 0;
    VkImageTiling         tiling = VK_IMAGE_TILING_OPTIMAL;
    std::vector<VkFormat> viewFormats; // other formats its views will have (makes it mutable)
    const void*           next = nullptr;
    const char*           name = nullptr;
};

struct Image
{
    VkImage image = VK_NULL_HANDLE;
    VkImageView view = VK_NULL_HANDLE; // the whole image; a depth-stencil image's has both aspects: attach it, don't sample it
    VkImageViewType viewType = VK_IMAGE_VIEW_TYPE_2D;
    ImageDesc       desc;
    Memory          memory;
    bool            lazy = false; // it got lazily allocated memory
};

struct ViewDesc
{
    VkImageAspectFlags             aspect    = 0; // 0: all the format has
    uint32_t                       baseMip   = 0;
    uint32_t                       mips      = VK_REMAINING_MIP_LEVELS;
    uint32_t                       baseLayer = 0;
    uint32_t                       layers    = VK_REMAINING_ARRAY_LAYERS;
    VkFormat                       format    = VK_FORMAT_UNDEFINED; // undefined: the image's
    std::optional<VkImageViewType> type; // none: the image's, or 2D when one layer of an array or cube is asked for
    const void*                    next = nullptr;
};

struct Buffer
{
    VkBuffer        buffer  = VK_NULL_HANDLE;
    VkDeviceSize    size    = 0;
    VkDeviceAddress address = 0;       // when bufferDeviceAddress is on
    void*           mapped  = nullptr; // not for Mem::gpu
    Memory          memory;
};

/// What a resource is used for before or after a barrier.
struct Use
{
    VkPipelineStageFlags2 stage;
    VkAccessFlags2        access;
    VkImageLayout         layout;
};

namespace use
{
inline constexpr VkPipelineStageFlags2 depthStages = VK_PIPELINE_STAGE_2_EARLY_FRAGMENT_TESTS_BIT |
                                                     VK_PIPELINE_STAGE_2_LATE_FRAGMENT_TESTS_BIT;

/// Never used, or its content isn't wanted any more.
inline constexpr Use nothing{VK_PIPELINE_STAGE_2_NONE, 0, VK_IMAGE_LAYOUT_UNDEFINED};
inline constexpr Use colour{VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT,
                            VK_ACCESS_2_COLOR_ATTACHMENT_READ_BIT | VK_ACCESS_2_COLOR_ATTACHMENT_WRITE_BIT,
                            VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL};
/// A multisampled resolve's target, depth included: resolves happen in the colour stage.
inline constexpr Use depth{depthStages | VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT,
                           VK_ACCESS_2_DEPTH_STENCIL_ATTACHMENT_READ_BIT | VK_ACCESS_2_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT |
                               VK_ACCESS_2_COLOR_ATTACHMENT_READ_BIT | VK_ACCESS_2_COLOR_ATTACHMENT_WRITE_BIT,
                           VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL};
inline constexpr Use depthRead{depthStages | VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT,
                               VK_ACCESS_2_DEPTH_STENCIL_ATTACHMENT_READ_BIT | VK_ACCESS_2_SHADER_SAMPLED_READ_BIT,
                               VK_IMAGE_LAYOUT_DEPTH_STENCIL_READ_ONLY_OPTIMAL};
/// Read by a shader of any stage.
inline constexpr Use sampled{VK_PIPELINE_STAGE_2_ALL_GRAPHICS_BIT | VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT,
                             VK_ACCESS_2_SHADER_SAMPLED_READ_BIT,
                             VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL};
inline constexpr Use sampledInFragment{VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT,
                                       VK_ACCESS_2_SHADER_SAMPLED_READ_BIT,
                                       VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL};
/// Read and written by a compute shader.
inline constexpr Use compute{VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT,
                             VK_ACCESS_2_SHADER_STORAGE_READ_BIT | VK_ACCESS_2_SHADER_STORAGE_WRITE_BIT,
                             VK_IMAGE_LAYOUT_GENERAL};
inline constexpr Use copyFrom{VK_PIPELINE_STAGE_2_ALL_TRANSFER_BIT,
                              VK_ACCESS_2_TRANSFER_READ_BIT,
                              VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL};
inline constexpr Use copyTo{VK_PIPELINE_STAGE_2_ALL_TRANSFER_BIT,
                            VK_ACCESS_2_TRANSFER_WRITE_BIT,
                            VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL};
/// Buffers only.
inline constexpr Use geometry{VK_PIPELINE_STAGE_2_VERTEX_INPUT_BIT | VK_PIPELINE_STAGE_2_VERTEX_SHADER_BIT |
                                  VK_PIPELINE_STAGE_2_DRAW_INDIRECT_BIT,
                              VK_ACCESS_2_VERTEX_ATTRIBUTE_READ_BIT | VK_ACCESS_2_INDEX_READ_BIT |
                                  VK_ACCESS_2_SHADER_READ_BIT | VK_ACCESS_2_INDIRECT_COMMAND_READ_BIT,
                              VK_IMAGE_LAYOUT_UNDEFINED};
inline constexpr Use host{VK_PIPELINE_STAGE_2_HOST_BIT, VK_ACCESS_2_HOST_READ_BIT, VK_IMAGE_LAYOUT_GENERAL};
/// Everything after everything, in the general layout: right, and as slow as it gets.
inline constexpr Use anything{VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT,
                              VK_ACCESS_2_MEMORY_READ_BIT | VK_ACCESS_2_MEMORY_WRITE_BIT,
                              VK_IMAGE_LAYOUT_GENERAL};
} // namespace use

/// The same use in another layout (a colour target kept in the general layout: `in(use::colour, VK_IMAGE_LAYOUT_GENERAL)`).
[[nodiscard]] constexpr Use in(Use what, VkImageLayout layout)
{
    what.layout = layout;
    return what;
}

/// Which part of an image to copy. Zero sizes: up to the edge of the mip level.
struct Region
{
    uint32_t           mip    = 0;
    uint32_t           layer  = 0;
    uint32_t           x      = 0;
    uint32_t           y      = 0;
    uint32_t           z      = 0;
    uint32_t           width  = 0;
    uint32_t           height = 0;
    VkImageAspectFlags aspect = 0; // 0: the format's (depth of a depth-stencil image)
};

using Colour = std::array<float, 4>;

/// Texels on the CPU, tightly packed, the first row first.
struct Pixels
{
    uint32_t             width  = 0;
    uint32_t             height = 0;
    VkFormat             format = VK_FORMAT_UNDEFINED; // a depth-stencil image's: that of the aspect read
    uint32_t             bytes  = 0;                   // of a texel
    std::vector<uint8_t> data;

    [[nodiscard]] const uint8_t* raw(uint32_t x, uint32_t y) const;

    /// A texel as floats: normalised formats 0..1 (sRGB ones as stored, not decoded), integers as they are, absent
    /// channels 0 and alpha 1. The formats of CAPS.md's table and their relatives; another one ends the run.
    [[nodiscard]] Colour at(uint32_t x, uint32_t y) const;

    /// Whether each channel is within `tolerance` of `wanted`.
    [[nodiscard]] bool is(uint32_t x, uint32_t y, const Colour& wanted, float tolerance = 1.01f / 255.f) const;

    /// How many texels are.
    [[nodiscard]] uint32_t count(const Colour& wanted, float tolerance = 1.01f / 255.f) const;

    /// "(1, 0, 0.5, 1)", for a check's detail.
    [[nodiscard]] std::string text(uint32_t x, uint32_t y) const;
};

struct FormatInfo
{
    uint32_t           bytes; // of a texel, or of a block
    uint32_t           block; // a block's width and height: 1, or 4 for the compressed ones
    VkImageAspectFlags aspects;
};

/// Ends the run for a format it doesn't know.
[[nodiscard]] FormatInfo formatInfo(VkFormat format);


////////////////////////////////////////////////////////////
// Shaders, descriptors, pipelines.

/// A specialization constant; a float goes in by std::bit_cast<uint32_t>.
struct Constant
{
    uint32_t id;
    uint32_t value;
};

struct Binding
{
    uint32_t                 binding  = 0;
    VkDescriptorType         type     = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER;
    uint32_t                 count    = 1;
    VkDescriptorBindingFlags flags    = 0; // update after bind here makes layout and pool such ones
    VkShaderStageFlags       stages   = VK_SHADER_STAGE_ALL;
    const VkSampler*         samplers = nullptr; // immutable ones
};

struct SamplerDesc
{
    VkFilter                   filter     = VK_FILTER_LINEAR;
    VkSamplerMipmapMode        mip        = VK_SAMPLER_MIPMAP_MODE_LINEAR;
    VkSamplerAddressMode       address    = VK_SAMPLER_ADDRESS_MODE_REPEAT;
    float                      anisotropy = 0.f; // 0: off
    std::optional<VkCompareOp> compare;
    VkSamplerCreateFlags       flags = 0;
    const void*                next  = nullptr;
};

[[nodiscard]] VkPipelineColorBlendAttachmentState opaque();
/// Source alpha over what is there; the alpha channel adds up coverage.
[[nodiscard]] VkPipelineColorBlendAttachmentState alphaBlend();

/// A graphics pipeline. Viewport and scissor are always dynamic (beginRendering sets them).
struct GraphicsDesc
{
    VkPipelineLayout      layout = VK_NULL_HANDLE;
    std::string           vert; // the shader files' names without .spv: "probe_hello.vert", "probe_hello.frag.variant"
    std::string           frag; // empty: none (depth only)
    std::vector<Constant> constants;

    std::vector<VkVertexInputBindingDescription>   vertexBindings;
    std::vector<VkVertexInputAttributeDescription> vertexAttributes;

    VkPrimitiveTopology topology = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST;
    VkPolygonMode       polygon  = VK_POLYGON_MODE_FILL;
    VkCullModeFlags     cull     = VK_CULL_MODE_NONE;
    VkFrontFace         front    = VK_FRONT_FACE_COUNTER_CLOCKWISE;

    uint32_t samples         = 1;
    bool     sampleShading   = false;
    bool     alphaToCoverage = false;
    bool     alphaToOne      = false;
    uint32_t viewports       = 1; // and as many scissors: set them all, beginRendering sets the first
    bool     depthClamp      = false;

    bool             depthTest   = false;
    bool             depthWrite  = false;
    VkCompareOp      depthOp     = VK_COMPARE_OP_GREATER_OR_EQUAL; // (reversed depth, as the game has it)
    bool             stencilTest = false;
    VkStencilOpState stencilFront{};
    VkStencilOpState stencilBack{};

    std::vector<VkPipelineColorBlendAttachmentState> blend; // empty: opaque() for each colour target

    // For dynamic rendering:
    std::vector<VkFormat> colours;
    VkFormat              depth    = VK_FORMAT_UNDEFINED;
    VkFormat              stencil  = VK_FORMAT_UNDEFINED;
    uint32_t              viewMask = 0;
    // For a render pass object instead (`colours` still says how many targets, unless `blend` does):
    VkRenderPass renderPass = VK_NULL_HANDLE;
    uint32_t     subpass    = 0;

    std::vector<VkDynamicState> dynamic; // beside viewport and scissor
    VkPipelineCreateFlags       flags             = 0;
    const void*                 next              = nullptr; // chained into VkGraphicsPipelineCreateInfo
    const void*                 rasterizationNext = nullptr; // into the rasterization state (provoking vertex, ...)
    const void*                 viewportNext      = nullptr; // into the viewport state (depth clip control)
    VkPipelineCache             cache             = VK_NULL_HANDLE;
};

struct ComputeDesc
{
    VkPipelineLayout      layout = VK_NULL_HANDLE;
    std::string           shader;
    std::vector<Constant> constants;
    VkPipelineCreateFlags flags = 0;
    const void*           next  = nullptr;
    VkPipelineCache       cache = VK_NULL_HANDLE;
};

/// An attachment of beginRendering.
struct Target
{
    VkImageView         view    = VK_NULL_HANDLE;
    VkAttachmentLoadOp  load    = VK_ATTACHMENT_LOAD_OP_CLEAR;
    VkAttachmentStoreOp store   = VK_ATTACHMENT_STORE_OP_STORE;
    VkClearValue        clear   = {}; // colour (0, 0, 0, 0); depth 0, the far end of the game's reversed depth
    VkImageView         resolve = VK_NULL_HANDLE;
    VkResolveModeFlagBits resolveMode = VK_RESOLVE_MODE_AVERAGE_BIT; // (depth: sample zero is the only one sure to exist)
    VkImageLayout layout = VK_IMAGE_LAYOUT_UNDEFINED;                // undefined: the attachment's own optimal one
    bool hiddenSamples   = false; // VK_EXT_multisampled_render_to_single_sampled: resolved into the view itself
};

struct RenderingDesc
{
    const Target*    depth    = nullptr;
    const Target*    stencil  = nullptr; // (the same view as depth's for a combined format)
    uint32_t         viewMask = 0;
    uint32_t         layers   = 1;
    VkRenderingFlags flags    = 0;
    const void*      next     = nullptr;
};


////////////////////////////////////////////////////////////
// Queues and times.

/// A queue and the timeline its submissions count on.
struct Queue
{
    VkQueue      queue         = VK_NULL_HANDLE;
    uint32_t     family        = 0;
    uint32_t     index         = 0;
    VkQueueFlags flags         = 0;
    uint32_t     timestampBits = 0;
    VkSemaphore  timeline      = VK_NULL_HANDLE;
    uint64_t     submitted     = 0; // the last submission's value
    std::mutex   mutex;
};

/// The middle and the spread of some numbers.
struct Spread
{
    double median = 0.0;
    double p10    = 0.0;
    double p90    = 0.0;
    double min    = 0.0;
    double max    = 0.0;
    size_t n      = 0;
};

[[nodiscard]] Spread spreadOf(std::vector<double> values);

/// The GPU's clock in MHz now, 0 where it can't be read.
[[nodiscard]] double gpuMegahertz();

/// Something to be timed: `record` writes its commands (GPU), `run` does it on the CPU (measureCpu).
struct Variant
{
    std::string                          name;
    std::function<void(VkCommandBuffer)> record;
};

struct CpuVariant
{
    std::string           name;
    std::function<void()> run;
};

/// The order in which a round runs its variants: a new one each round, the same in every run.
class Shuffle
{
public:
    explicit Shuffle(size_t count);

    const std::vector<size_t>& next();

private:
    std::vector<size_t> order;
    uint64_t            state = 12345;
};

struct MeasureOptions
{
    int  rounds   = 0;     // 0: --repeats, else 40
    int  warmUp   = 4;     // rounds run and not counted, before
    int  inFlight = 2;     // submissions queued at once, so that the GPU never waits and keeps its clock up
    bool alone    = false; // each variant in a submission of its own, waited for (the GPU idles in between)
};

struct Timing
{
    std::string         name;
    Spread              gpuUs; // microseconds (0 for measureCpu)
    Spread              cpuUs; // measure: the recording; measureCpu: the call
    Spread              ratio; // to the first variant, taken inside each round
    std::vector<double> allUs; // round by round
};

/// Pairs of GPU timestamps, for a probe that measures its own way.
class Base;
class Timestamps
{
public:
    Timestamps(Base& base, uint32_t pairs, uint32_t queue = 0);

    void reset(); // before a pair is used again (nothing on the GPU may be using it)

    /// A barrier that waits for everything before, then the time; the same at the end. Outside of a rendering. The
    /// stage is BOTTOM_OF_PIPE: on the Quest a timestamp at ALL_COMMANDS is written while a dispatch before it still
    /// runs, even behind a barrier (probe_hello, section timestamps).
    void begin(VkCommandBuffer cmd, uint32_t pair) const;
    void end(VkCommandBuffer cmd, uint32_t pair) const;

    /// The time at `stage`, and no barrier.
    void bare(VkCommandBuffer cmd, uint32_t pair, bool ends, VkPipelineStageFlags2 stage) const;

    /// Once the submission has ended: ends the run if the pair was never written.
    [[nodiscard]] double microseconds(uint32_t pair) const;

private:
    Base&       base;
    VkQueryPool pool;
    uint32_t    pairs;
    uint64_t    mask;
};


////////////////////////////////////////////////////////////
// The base.

struct Config
{
    const char* name = "unnamed";
    std::vector<std::string> require; // features or extensions it can't do without: a device that lacks one: "skip", exit code 3;
                                      // a name that neither the base's tables nor the SDK's header know ends the run
    std::vector<std::string> with;            // like --with, by the probe itself
    std::vector<std::string> without;         // like --without
    std::vector<const char*> extraExtensions; // device extensions the base's table lacks, switched on when present
    void*                    extraFeatures  = nullptr; // chained into VkDeviceCreateInfo, as it is
    uint32_t                 graphicsQueues = 1;       // how many of the graphics family (fewer when it has fewer)

    /// Instance and device made by somebody else, from what the base has filled in: an OpenXR runtime's
    /// XR_KHR_vulkan_enable2. `ask` hands out Vulkan's functions, the validation layer's when it is on.
    struct Maker
    {
        std::function<VkResult(PFN_vkGetInstanceProcAddr ask, const VkInstanceCreateInfo& info, VkInstance* made)> instance;
        std::function<VkPhysicalDevice(VkInstance)>                                                                gpu;
        std::function<VkResult(PFN_vkGetInstanceProcAddr ask, VkPhysicalDevice, const VkDeviceCreateInfo& info, VkDevice* made)> device;
    };
    Maker maker = {};
};

class Base
{
public:
    Base(int argc, char** argv, Config config);
    ~Base();

    Base(const Base&)            = delete;
    Base& operator=(const Base&) = delete;

    /// Destroys everything (the layer reports what the probe left behind), prints the end line, returns the exit code.
    [[nodiscard]] int finish();

    /// Whether to run this section (--only); says its name on standard error.
    [[nodiscard]] bool section(std::string_view name);

    // The probe's own flags.
    [[nodiscard]] long        option(std::string_view name, long fallback);
    [[nodiscard]] std::string textOption(std::string_view name, std::string_view fallback);
    [[nodiscard]] bool        flag(std::string_view name);

    /// Whether a feature or an extension is switched on, by Vulkan's name.
    [[nodiscard]] bool has(std::string_view featureOrExtension) const;

    // Raw objects a probe made: destroyed in finish(), the last one first, before the base's own.
    void atExit(std::function<void()> destroy);
    void setName(VkObjectType type, uint64_t handle, const char* name) const;

    // Memory.
    /// Whether the device can make it.
    [[nodiscard]] bool        canMake(const ImageDesc& desc) const;
    [[nodiscard]] Image       makeImage(const ImageDesc& desc);
    [[nodiscard]] VkImageView makeView(const Image& image, const ViewDesc& desc); // lives as long as the image
    /// With bufferDeviceAddress on, every buffer has an address.
    [[nodiscard]] Buffer makeBuffer(VkDeviceSize size, VkBufferUsageFlags usage, Mem where = Mem::gpu, const char* name = nullptr);
    /// An image that somebody else made and will destroy, as `desc` says it is; its views are the base's, made as desc.format.
    [[nodiscard]] Image adopt(VkImage image, const ImageDesc& desc);
    void destroy(Image& image); // early; the GPU must be done with it (an adopted one: its views alone)
    void destroy(Buffer& buffer);
    /// Memory for something the probe made itself (not freed before finish()).
    [[nodiscard]] Memory allocate(const VkMemoryRequirements& needs,
                                  VkMemoryPropertyFlags       must,
                                  VkMemoryPropertyFlags       wish,
                                  bool                        linear);
    /// What a transient image's memory really takes now.
    [[nodiscard]] VkDeviceSize committed(const Image& image) const;
    /// Bytes allocated by the base and not freed.
    [[nodiscard]] VkDeviceSize allocated() const;

    // Commands. `queue` is an index into `queues`: 0 graphics, compute and transfer.
    [[nodiscard]] VkCommandBuffer begin(uint32_t queue = 0);
    /// Ends and submits what begin() gave; returns its value on the queue's timeline.
    uint64_t submit(VkCommandBuffer                           cmd,
                    const std::vector<VkSemaphoreSubmitInfo>& waits   = {},
                    const std::vector<VkSemaphoreSubmitInfo>& signals = {});
    /// Ends the run if it takes more than 20 seconds.
    void wait(uint64_t submission, uint32_t queue = 0);
    /// begin, `record`, submit, wait.
    void run(const std::function<void(VkCommandBuffer)>& record, uint32_t queue = 0);

    // Barriers: the whole image, all of memory.
    void barrier(VkCommandBuffer cmd, const Image& image, Use from, Use to) const;
    void barrier(VkCommandBuffer cmd, Use from, Use to) const;

    // Data in and out, all of them blocking.
    void                 write(const Buffer& buffer, const void* data, VkDeviceSize bytes, VkDeviceSize offset = 0);
    std::vector<uint8_t> read(const Buffer& buffer, VkDeviceSize bytes = VK_WHOLE_SIZE, VkDeviceSize offset = 0);
    /// `from`: what the image was used for before; with use::nothing the rest of the image is lost.
    void writeImage(const Image& image, const void* data, size_t bytes, Use from, Use to, const Region& region = {});
    /// The image is given back as it was (`now`: its last use). It needs copySource.
    [[nodiscard]] Pixels readImage(const Image& image, Use now, const Region& region = {});
    /// As <out>/<name>.png, 8 bits a channel, values clamped.
    void savePng(const std::string& name, const Pixels& pixels);

    // Shaders, descriptors, pipelines.
    [[nodiscard]] VkShaderModule        shader(const std::string& name); // "probe_hello.vert"
    [[nodiscard]] VkSampler             makeSampler(const SamplerDesc& desc);
    [[nodiscard]] VkDescriptorSetLayout makeSetLayout(const std::vector<Binding>&      bindings,
                                                      VkDescriptorSetLayoutCreateFlags flags = 0);
    /// Push constants, when there are any, for all stages.
    [[nodiscard]] VkPipelineLayout makePipelineLayout(const std::vector<VkDescriptorSetLayout>& sets, uint32_t pushBytes = 0);
    /// `variableCount`: the size of a last binding with a variable descriptor count.
    [[nodiscard]] VkDescriptorSet makeSet(VkDescriptorSetLayout layout, uint32_t variableCount = 0);
    void bind(VkDescriptorSet set, uint32_t binding, VkDescriptorType type, const Buffer& buffer, uint32_t index = 0) const;
    void                     bind(VkDescriptorSet  set,
                                  uint32_t         binding,
                                  VkDescriptorType type,
                                  VkImageView      view,
                                  VkImageLayout    layout,
                                  VkSampler        sampler = VK_NULL_HANDLE,
                                  uint32_t         index   = 0) const;
    [[nodiscard]] VkPipeline makeGraphics(const GraphicsDesc& desc);
    [[nodiscard]] VkPipeline makeCompute(const ComputeDesc& desc);

    /// What a pipeline's create info needs in place of VkPipelineRenderingCreateInfo on a 1.1 device: a render pass that
    /// beginRendering's with such targets is compatible with. `rate`: with a shading rate image, of the largest texel.
    [[nodiscard]] VkRenderPass renderPassFor(const std::vector<VkFormat>& colours,
                                             VkFormat                     depth,
                                             VkFormat                     stencil,
                                             uint32_t                     samples  = 1,
                                             uint32_t                     viewMask = 0,
                                             bool                         rate     = false) const;

    /// vkCmdBeginRendering over all of `size`, with viewport and scissor (a 1.1 device: a render pass object of the same
    /// meaning, for views that the base made). End it with endRendering.
    void beginRendering(VkCommandBuffer            cmd,
                        VkExtent2D                 size,
                        const std::vector<Target>& colours,
                        const RenderingDesc&       more = {}) const;
    void endRendering(VkCommandBuffer cmd) const;
    /// `flipped`: a negative height, y up.
    static void setViewport(VkCommandBuffer cmd, VkExtent2D size, bool flipped = false);

    /// Times the variants on the GPU, interleaved, and prints
    ///   a "time" line each: what, variant, gpu_us (median), gpu_us_p10/_p90/_min/_max, record_us, against, ratio (the
    ///     median over the rounds of this variant's time over the first one's in the same round), ratio_p10/_p90,
    ///     slower_share (the share of rounds in which it was slower than the first), rounds, validated (true: worthless)
    ///   a "clock" line: canary_us, a fixed amount of arithmetic timed in every round, and its spread: how much the GPU's
    ///     speed (or other users of it) moved; mhz_*, the clock itself, where it can be read (Quest)
    /// A variant is recorded anew each round, outside of any rendering, with everything before it finished. It has to
    /// leave the images as it found them, and must not write from the CPU what a round in flight still reads.
    std::vector<Timing> measure(std::string_view            what,
                                const std::vector<Variant>& variants,
                                const MeasureOptions&       options = {});
    /// The "time" lines alone, for a probe that has measured gpuUs, cpuUs and allUs its own way; fills the ratios.
    void printTimes(std::string_view what, std::vector<Timing>& timings);
    /// The same for work on the CPU: "time" lines with cpu_us.
    std::vector<Timing> measureCpu(std::string_view               what,
                                   const std::vector<CpuVariant>& variants,
                                   const MeasureOptions&          options = {});

    // What the run is on.
    VkInstance        instance = VK_NULL_HANDLE;
    VkPhysicalDevice  gpu      = VK_NULL_HANDLE;
    VkDevice          device   = VK_NULL_HANDLE;
    std::deque<Queue> queues; // 0..: the graphics family's; then one of each other family that can compute or copy

    VkPhysicalDeviceProperties         properties{};
    VkPhysicalDeviceVulkan11Properties properties11{};
    VkPhysicalDeviceVulkan12Properties properties12{};
    VkPhysicalDeviceVulkan13Properties properties13{};
    VkPhysicalDeviceMemoryProperties   memoryProperties{};
    /// Filled when the extension is there, else zero.
    VkPhysicalDeviceFragmentDensityMapPropertiesEXT        densityMapProperties{};
    VkPhysicalDeviceFragmentDensityMap2PropertiesEXT       densityMap2Properties{};
    VkPhysicalDeviceFragmentDensityMapOffsetPropertiesQCOM densityMapOffsetProperties{};
    VkPhysicalDeviceFragmentShadingRatePropertiesKHR       shadingRateProperties{};

    Features              features;   // switched on
    Features              supported;  // offered
    std::set<std::string> extensions; // the device's switched-on ones

    bool device11      = false; // asked for as Vulkan 1.1: --device11, or the device has no more
    bool validated     = false; // the validation layer is in the call chain
    bool debugMessages = false; // VK_EXT_debug_utils is there

private:
    friend class Timestamps;
    friend void checkResult(VkResult, const char*, const char*, int);

    struct Block;
    struct Commands;
    struct Canary;
    struct PassKey;

    void parse(int argc, char** argv);
    void makeInstance();
    void pickDevice();
    void chooseFeatures();
    void makeDevice();
    void describe();
    void destroyAll();
    void sayDeviceLost();
    template <typename Function>
    [[nodiscard]] Function load(const char* name, bool ofDevice);

    [[nodiscard]] VkRenderPass renderPass(const PassKey& key) const;
    void                       beginPass(VkCommandBuffer            cmd,
                                         VkExtent2D                 size,
                                         const std::vector<Target>& colours,
                                         const RenderingDesc&       more) const;

    [[nodiscard]] uint32_t memoryType(uint32_t allowed, VkMemoryPropertyFlags must, VkMemoryPropertyFlags wish) const;
    Memory allocateFrom(const VkMemoryRequirements& needs, uint32_t type, bool linear, bool alone, VkImage dedicated);
    void   free(const Memory& memory);
    void   makeCanary();
    void   recordCanary(VkCommandBuffer cmd) const;

    Config                             config;
    std::map<std::string, std::string> arguments;
    std::set<std::string>              askedFor; // the flags the base or the probe has looked at
    std::set<std::string>              enabled;  // features and extensions
    std::vector<std::string>           lacking;
    std::vector<std::string>           leftOut;
    std::vector<std::string>           hidden; // offered, and not looked at because a 1.1 device hasn't got it
    std::vector<std::string>           plain;  // functions newer than 1.1 that a 1.1 device has only without a suffix
    bool                               toolQuery = false;

    VkDebugUtilsMessengerEXT messenger = VK_NULL_HANDLE;

    std::vector<std::unique_ptr<Block>>    blocks;
    std::vector<std::unique_ptr<Commands>> commands;
    std::unique_ptr<Canary>                canary;
    mutable std::recursive_mutex           mutex; // blocks, commands, images, buffers

    struct ImageRecord
    {
        Memory                   memory;
        std::vector<VkImageView> views;
        bool                     adopted = false;
    };
    std::map<VkImage, ImageRecord>                        images;
    /// What a render pass needs to know of a view.
    struct ViewRecord
    {
        VkImage  image   = VK_NULL_HANDLE;
        VkFormat format  = VK_FORMAT_UNDEFINED;
        uint32_t samples = 1;
    };
    std::map<VkImageView, ViewRecord>                     views;
    struct FramebufferRecord
    {
        VkFramebuffer            framebuffer = VK_NULL_HANDLE;
        std::vector<VkImageView> views;
    };
    // Of a 1.1 device's beginRendering, made when they are first needed.
    mutable std::map<std::vector<uint32_t>, VkRenderPass>      passes;
    mutable std::map<std::vector<uint64_t>, FramebufferRecord> framebuffers;
    std::map<VkBuffer, Memory>                            buffers;
    std::map<std::string, VkShaderModule>                 shaders;
    std::map<VkDescriptorSetLayout, std::vector<Binding>> setLayouts;
    std::vector<std::function<void()>>                    exits;
    std::vector<std::function<void()>>                    ownExits;
    bool                                                  finished = false;
};

/// While it lives, validation messages whose name or text contains `part` are expected: they are counted here and don't
/// fail the run.
class ExpectMessages
{
public:
    ExpectMessages(Base& base, std::string part);
    explicit ExpectMessages(std::string part); // while the base is still being made
    ~ExpectMessages();

    ExpectMessages(const ExpectMessages&)            = delete;
    ExpectMessages& operator=(const ExpectMessages&) = delete;

    [[nodiscard]] uint32_t    count() const;
    [[nodiscard]] std::string first() const; // the first one's text, cut short

private:
    size_t slot;
};

} // namespace probe
