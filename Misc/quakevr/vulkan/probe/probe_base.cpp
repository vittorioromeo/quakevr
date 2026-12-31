// probe_base.cpp -- see probe_base.hpp.

#include "probe_base.hpp"

#include <vulkan/vk_enum_string_helper.h>

#include <algorithm>
#include <bit>
#include <chrono>
#include <cmath>
#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <numeric>

#if defined(_WIN32)
    #define WIN32_LEAN_AND_MEAN
    #define NOMINMAX
    #include <windows.h>
#else
    #include <csignal>
    #include <dlfcn.h>
#endif

#if defined(__ANDROID__)
    #include <vulkan/vk_layer.h>
#endif


namespace probe
{
////////////////////////////////////////////////////////////
#define PROBE_GLOBAL(name)   PFN_##name name;
#define PROBE_INSTANCE(name) PFN_##name name;
#define PROBE_DEVICE(name)   PFN_##name name;
#include "probe_functions.inc"
#undef PROBE_GLOBAL
#undef PROBE_INSTANCE
#undef PROBE_DEVICE


////////////////////////////////////////////////////////////
// Results.

namespace
{
/// Messages someone waits for (ExpectMessages).
struct Expectation
{
    std::string part;
    std::string first;
    uint32_t    count = 0;
    bool        open  = true;
};

struct SeenMessage
{
    uint32_t count = 0;
    bool     error = false;
};

/// The run's tally and where its lines go: one program, one run.
struct Report
{
    std::string probe = "unnamed";
    std::FILE*  copy  = nullptr;

    std::chrono::steady_clock::time_point start = std::chrono::steady_clock::now();

    uint32_t checks = 0;
    uint32_t failed = 0;

    std::mutex                         messageMutex;
    std::map<std::string, SeenMessage> messages; // unexpected ones, by name
    std::deque<Expectation>            expectations;
    bool                               verbose = false;
};

Report report;

using Clock = std::chrono::steady_clock;

[[nodiscard]] double microsecondsSince(Clock::time_point start)
{
    return std::chrono::duration<double, std::micro>(Clock::now() - start).count();
}

[[nodiscard]] std::string jsonText(std::string_view text)
{
    std::string out = "\"";

    for (const char c : text)
    {
        if (c == '"' || c == '\\')
        {
            out += '\\';
            out += c;
        }
        else if (c == '\n')
        {
            out += "\\n";
        }
        else if (static_cast<unsigned char>(c) < 0x20)
        {
            out += ' ';
        }
        else
        {
            out += c;
        }
    }

    return out + '"';
}

[[nodiscard]] std::string numberText(double value)
{
    if (!std::isfinite(value))
    {
        return "null"; // (JSON has no infinity)
    }

    char buffer[64];
    std::snprintf(buffer, sizeof(buffer), "%.6g", value);
    return buffer;
}

[[nodiscard]] std::string formatted(const char* format, std::va_list arguments)
{
    std::va_list again;
    va_copy(again, arguments);
    const int length = std::vsnprintf(nullptr, 0, format, again);
    va_end(again);

    std::string text(static_cast<size_t>(std::max(length, 0)), '\0');
    std::vsnprintf(text.data(), text.size() + 1, format, arguments);
    return text;
}

/// The last line. `brokenOff`: why the run stops early, or null.
void printEnd(const char* brokenOff)
{
    uint32_t                 errors   = 0;
    uint32_t                 warnings = 0;
    std::vector<std::string> names;

    {
        const std::lock_guard lock{report.messageMutex};

        for (const auto& [name, seen] : report.messages)
        {
            (seen.error ? errors : warnings) += seen.count;
            names.push_back(name + " x" + std::to_string(seen.count));
        }
    }

    Line line{"end"};
    line.add("ok", brokenOff == nullptr && report.failed == 0 && errors == 0)
        .add("checks", report.checks)
        .add("failed", report.failed)
        .add("validation_errors", errors)
        .add("validation_warnings", warnings)
        .add("messages", names)
        .add("seconds", microsecondsSince(report.start) * 1e-6);

    if (brokenOff != nullptr)
    {
        line.add("broken_off", brokenOff);
    }
}

[[noreturn]] void leave(int code)
{
    std::fflush(stdout);
    std::fflush(stderr);

    if (report.copy != nullptr)
    {
        std::fflush(report.copy);
    }

    std::_Exit(code); // (no destructors: the device may be lost)
}
} // namespace

Line::Line(std::string_view kind) : json{"{\"kind\":" + jsonText(kind) + ",\"probe\":" + jsonText(report.probe)}
{
}

Line::~Line()
{
    json += "}\n";
    std::fputs(json.c_str(), stdout);
    std::fflush(stdout);

    if (report.copy != nullptr)
    {
        std::fputs(json.c_str(), report.copy);
        std::fflush(report.copy);
    }
}

Line& Line::addNumber(std::string_view key, const std::string& digits)
{
    json += "," + jsonText(key) + ":" + digits;
    return *this;
}

Line& Line::add(std::string_view key, std::string_view text)
{
    return addNumber(key, jsonText(text));
}

Line& Line::add(std::string_view key, const char* text)
{
    return addNumber(key, jsonText(text));
}

Line& Line::add(std::string_view key, const std::string& text)
{
    return addNumber(key, jsonText(text));
}

Line& Line::add(std::string_view key, bool value)
{
    return addNumber(key, value ? "true" : "false");
}

Line& Line::add(std::string_view key, double value)
{
    return addNumber(key, numberText(value));
}

Line& Line::add(std::string_view key, const std::vector<std::string>& texts)
{
    std::string list = "[";

    for (const std::string& text : texts)
    {
        list += (list.size() > 1 ? "," : "") + jsonText(text);
    }

    return addNumber(key, list + "]");
}

Line& Line::add(std::string_view key, const std::vector<double>& values)
{
    std::string list = "[";

    for (const double value : values)
    {
        list += (list.size() > 1 ? "," : "") + numberText(value);
    }

    return addNumber(key, list + "]");
}

std::string textOf(const char* format, ...)
{
    std::va_list arguments;
    va_start(arguments, format);
    std::string text = formatted(format, arguments);
    va_end(arguments);
    return text;
}

void note(const char* format, ...)
{
    std::va_list arguments;
    va_start(arguments, format);
    std::fprintf(stderr, "%s\n", formatted(format, arguments).c_str());
    va_end(arguments);
}

bool check(std::string_view name, bool ok, const char* format, ...)
{
    std::va_list arguments;
    va_start(arguments, format);
    Line{"check"}.add("name", name).add("ok", ok).add("detail", formatted(format, arguments));
    va_end(arguments);

    ++report.checks;
    report.failed += ok ? 0 : 1;
    return ok;
}

bool fault(std::string_view name, bool reported, const char* format, ...)
{
    std::va_list arguments;
    va_start(arguments, format);
    Line{"fault"}.add("name", name).add("reported", reported).add("detail", formatted(format, arguments));
    va_end(arguments);

    ++report.checks;
    report.failed += reported ? 0 : 1;
    return reported;
}

void value(std::string_view name, double number, std::string_view unit)
{
    Line{"value"}.add("name", name).add("value", number).add("unit", unit);
}

void value(std::string_view name, std::string_view text)
{
    Line{"value"}.add("name", name).add("value", text);
}

void fatal(const char* format, ...)
{
    std::va_list arguments;
    va_start(arguments, format);
    const std::string text = formatted(format, arguments);
    va_end(arguments);

    note("probe: %s", text.c_str());
    printEnd(text.c_str());
    leave(2);
}

const char* resultName(VkResult result)
{
    return string_VkResult(result);
}

const char* formatName(VkFormat format)
{
    return string_VkFormat(format);
}

namespace
{
Base* theBase = nullptr; // for what VK_EXT_device_fault can say after a lost device
} // namespace

void checkResult(VkResult result, const char* call, const char* file, int line)
{
    if (result >= VK_SUCCESS)
    {
        return;
    }

    if (result == VK_ERROR_DEVICE_LOST && theBase != nullptr)
    {
        theBase->sayDeviceLost();
    }

    fatal("%s: %s (%s:%d)", resultName(result), call, std::filesystem::path{file}.filename().string().c_str(), line);
}


////////////////////////////////////////////////////////////
// The table of features and extensions.

namespace
{
enum FeatureKind : uint8_t
{
    byDefault, // on when the device has it
    core13,    // the same, and every Vulkan 1.3 device has it: stays on with --without=all
    onDemand,  // only by --with
};

/// All extensions the SDK's header knows.
constexpr std::string_view headerExtensions[] = {
#include "probe_extensions.inc"
};

struct FeatureRow
{
    const char* name;
    const char* extension; // null: core
    size_t      offset;    // into Features
    FeatureKind kind;
};

struct ExtensionRow
{
    const char* name;
    const char* needs; // another one of this table, or null
};

/// A structure of Features and the extension it belongs to (null: core).
struct StructRow
{
    const char* extension;
    size_t      offset;
    size_t      size;
};

// The names of extensions with features, once.
constexpr const char* extDepthClipControl  = "VK_EXT_depth_clip_control";
constexpr const char* extDepthClampZeroOne = "VK_EXT_depth_clamp_zero_one";
constexpr const char* extProvokingVertex   = "VK_EXT_provoking_vertex";
constexpr const char* extCustomBorder      = "VK_EXT_custom_border_color";
constexpr const char* extVertexInput       = "VK_EXT_vertex_input_dynamic_state";
constexpr const char* extDynamicState3     = "VK_EXT_extended_dynamic_state3";
constexpr const char* extMaintenance5      = "VK_KHR_maintenance5";
constexpr const char* extPipelineBinary    = "VK_KHR_pipeline_binary";
constexpr const char* extExecutable        = "VK_KHR_pipeline_executable_properties";
constexpr const char* extLibrary           = "VK_KHR_pipeline_library";
constexpr const char* extGraphicsLibrary   = "VK_EXT_graphics_pipeline_library";
constexpr const char* extShaderObject      = "VK_EXT_shader_object";
constexpr const char* extHostImageCopy     = "VK_EXT_host_image_copy";
constexpr const char* extDensityMap        = "VK_EXT_fragment_density_map";
constexpr const char* extDensityMap2       = "VK_EXT_fragment_density_map2";
constexpr const char* extDensityOffset     = "VK_QCOM_fragment_density_map_offset";
constexpr const char* extShadingRate       = "VK_KHR_fragment_shading_rate";
constexpr const char* extSingleSampled     = "VK_EXT_multisampled_render_to_single_sampled";
constexpr const char* extLocalRead         = "VK_KHR_dynamic_rendering_local_read";
constexpr const char* extRasterOrder       = "VK_EXT_rasterization_order_attachment_access";
constexpr const char* extPerViewViewports  = "VK_QCOM_multiview_per_view_viewports";
constexpr const char* extPerViewAreas      = "VK_QCOM_multiview_per_view_render_areas";
constexpr const char* extTileProperties    = "VK_QCOM_tile_properties";
constexpr const char* extDeferredHost      = "VK_KHR_deferred_host_operations";
constexpr const char* extAcceleration      = "VK_KHR_acceleration_structure";
constexpr const char* extRayQuery          = "VK_KHR_ray_query";
constexpr const char* extRobustness2       = "VK_EXT_robustness2";
constexpr const char* extShaderClock       = "VK_KHR_shader_clock";
constexpr const char* extDeviceFault       = "VK_EXT_device_fault";
constexpr const char* extMemoryBudget      = "VK_EXT_memory_budget";
constexpr const char* extStoreOpsQcom      = "VK_QCOM_render_pass_store_ops";
constexpr const char* extStoreOps          = "VK_EXT_load_store_op_none";
constexpr const char* extStoreOpsKhr       = "VK_KHR_load_store_op_none";

/// Each of them brings store operation NONE.
constexpr const char* storeOpsNone[] = {extStoreOpsQcom, extStoreOps, extStoreOpsKhr};

// Extensions, in an order that has each one after what it needs. One with features is on when one of them is.
constexpr ExtensionRow extensionRows[] = {
    {"VK_KHR_push_descriptor", nullptr},
    {extDepthClipControl, nullptr},
    {extDepthClampZeroOne, nullptr},
    {extProvokingVertex, nullptr},
    {extCustomBorder, nullptr},
    {extVertexInput, nullptr},
    {extDynamicState3, nullptr},
    {extMaintenance5, nullptr},
    {extPipelineBinary, extMaintenance5},
    {extExecutable, nullptr},
    {extLibrary, nullptr},
    {extGraphicsLibrary, extLibrary},
    {extShaderObject, nullptr},
    {extHostImageCopy, nullptr},
    {extMemoryBudget, nullptr},
    {"VK_EXT_calibrated_timestamps", nullptr},
    {"VK_EXT_shader_stencil_export", nullptr},
    {extDensityMap, nullptr},
    {extDensityMap2, extDensityMap},
    {extDensityOffset, extDensityMap},
    {extShadingRate, nullptr},
    {extSingleSampled, nullptr},
    {extStoreOps, nullptr},
    {extStoreOpsKhr, nullptr},
    {"VK_QCOM_render_pass_shader_resolve", nullptr},
    {extStoreOpsQcom, nullptr},
    {extPerViewViewports, nullptr},
    {extPerViewAreas, nullptr},
    {extTileProperties, nullptr},
    {extLocalRead, nullptr},
    {extRasterOrder, nullptr},
    {extDeferredHost, nullptr},
    {extAcceleration, extDeferredHost},
    {extRayQuery, extAcceleration},
    {extRobustness2, nullptr},
    {extShaderClock, nullptr},
    {extDeviceFault, nullptr},
};

#define PROBE_STRUCT(extension, member) {extension, offsetof(Features, member), sizeof(Features::member)}

constexpr StructRow structRows[] = {
    PROBE_STRUCT(nullptr, v11),
    PROBE_STRUCT(nullptr, v12),
    PROBE_STRUCT(nullptr, v13),
    PROBE_STRUCT(extDepthClipControl, depthClipControl),
    PROBE_STRUCT(extDepthClampZeroOne, depthClampZeroOne),
    PROBE_STRUCT(extProvokingVertex, provokingVertex),
    PROBE_STRUCT(extCustomBorder, customBorderColor),
    PROBE_STRUCT(extVertexInput, vertexInputDynamicState),
    PROBE_STRUCT(extDynamicState3, dynamicState3),
    PROBE_STRUCT(extMaintenance5, maintenance5),
    PROBE_STRUCT(extPipelineBinary, pipelineBinary),
    PROBE_STRUCT(extExecutable, pipelineExecutable),
    PROBE_STRUCT(extGraphicsLibrary, graphicsPipelineLibrary),
    PROBE_STRUCT(extShaderObject, shaderObject),
    PROBE_STRUCT(extHostImageCopy, hostImageCopy),
    PROBE_STRUCT(extDensityMap, densityMap),
    PROBE_STRUCT(extDensityMap2, densityMap2),
    PROBE_STRUCT(extDensityOffset, densityMapOffset),
    PROBE_STRUCT(extShadingRate, shadingRate),
    PROBE_STRUCT(extSingleSampled, renderToSingleSampled),
    PROBE_STRUCT(extLocalRead, renderingLocalRead),
    PROBE_STRUCT(extRasterOrder, rasterizationOrder),
    PROBE_STRUCT(extPerViewViewports, perViewViewports),
    PROBE_STRUCT(extPerViewAreas, perViewRenderAreas),
    PROBE_STRUCT(extTileProperties, tileProperties),
    PROBE_STRUCT(extAcceleration, accelerationStructure),
    PROBE_STRUCT(extRayQuery, rayQuery),
    PROBE_STRUCT(extRobustness2, robustness2),
    PROBE_STRUCT(extShaderClock, shaderClock),
    PROBE_STRUCT(extDeviceFault, deviceFault),
};

#undef PROBE_STRUCT

// The name is the Vulkan field's.
#define PROBE_CORE(field, kind)                 {#field, nullptr, offsetof(Features, core.features.field), kind}
#define PROBE_V11(field, kind)                  {#field, nullptr, offsetof(Features, v11.field), kind}
#define PROBE_V12(field, kind)                  {#field, nullptr, offsetof(Features, v12.field), kind}
#define PROBE_V13(field, kind)                  {#field, nullptr, offsetof(Features, v13.field), kind}
#define PROBE_EXT(extension, member, field)     {#field, extension, offsetof(Features, member.field), byDefault}
#define PROBE_EXT_ASK(extension, member, field) {#field, extension, offsetof(Features, member.field), onDemand}

// A table: clang-format would break its rows.
// clang-format off
constexpr FeatureRow featureRows[] = {
    // Costs speed, and hides reads outside a buffer that the validation layer would report.
    PROBE_CORE(robustBufferAccess, onDemand),
    PROBE_CORE(multiDrawIndirect, byDefault),
    PROBE_CORE(drawIndirectFirstInstance, byDefault),
    PROBE_CORE(fullDrawIndexUint32, byDefault),
    PROBE_CORE(shaderClipDistance, byDefault),
    PROBE_CORE(shaderCullDistance, byDefault),
    PROBE_CORE(depthClamp, byDefault),
    PROBE_CORE(depthBiasClamp, byDefault),
    PROBE_CORE(depthBounds, byDefault),
    PROBE_CORE(dualSrcBlend, byDefault),
    PROBE_CORE(independentBlend, byDefault),
    PROBE_CORE(logicOp, byDefault),
    PROBE_CORE(fillModeNonSolid, byDefault),
    PROBE_CORE(wideLines, byDefault),
    PROBE_CORE(largePoints, byDefault),
    PROBE_CORE(sampleRateShading, byDefault),
    PROBE_CORE(alphaToOne, byDefault),
    PROBE_CORE(multiViewport, byDefault),
    PROBE_CORE(geometryShader, byDefault),
    PROBE_CORE(tessellationShader, byDefault),
    PROBE_CORE(imageCubeArray, byDefault),
    PROBE_CORE(samplerAnisotropy, byDefault),
    PROBE_CORE(textureCompressionBC, byDefault),
    PROBE_CORE(textureCompressionASTC_LDR, byDefault),
    PROBE_CORE(textureCompressionETC2, byDefault),
    PROBE_CORE(occlusionQueryPrecise, byDefault),
    PROBE_CORE(pipelineStatisticsQuery, byDefault),
    PROBE_CORE(vertexPipelineStoresAndAtomics, byDefault),
    PROBE_CORE(fragmentStoresAndAtomics, byDefault),
    PROBE_CORE(shaderImageGatherExtended, byDefault),
    PROBE_CORE(shaderStorageImageExtendedFormats, byDefault),
    PROBE_CORE(shaderStorageImageMultisample, byDefault),
    PROBE_CORE(shaderStorageImageReadWithoutFormat, byDefault),
    PROBE_CORE(shaderStorageImageWriteWithoutFormat, byDefault),
    PROBE_CORE(shaderUniformBufferArrayDynamicIndexing, byDefault),
    PROBE_CORE(shaderSampledImageArrayDynamicIndexing, byDefault),
    PROBE_CORE(shaderStorageBufferArrayDynamicIndexing, byDefault),
    PROBE_CORE(shaderStorageImageArrayDynamicIndexing, byDefault),
    PROBE_CORE(shaderInt16, byDefault),
    PROBE_CORE(shaderInt64, byDefault),
    PROBE_CORE(shaderResourceMinLod, byDefault),

    PROBE_V11(multiview, core13),
    PROBE_V11(shaderDrawParameters, byDefault),
    PROBE_V11(storageBuffer16BitAccess, byDefault),
    PROBE_V11(uniformAndStorageBuffer16BitAccess, byDefault),
    PROBE_V11(storageInputOutput16, byDefault),

    PROBE_V12(drawIndirectCount, byDefault),
    PROBE_V12(samplerMirrorClampToEdge, byDefault),
    PROBE_V12(storageBuffer8BitAccess, byDefault),
    PROBE_V12(uniformAndStorageBuffer8BitAccess, byDefault),
    PROBE_V12(shaderFloat16, byDefault),
    PROBE_V12(shaderInt8, byDefault),
    PROBE_V12(descriptorIndexing, byDefault),
    PROBE_V12(shaderUniformBufferArrayNonUniformIndexing, byDefault),
    PROBE_V12(shaderSampledImageArrayNonUniformIndexing, byDefault),
    PROBE_V12(shaderStorageBufferArrayNonUniformIndexing, byDefault),
    PROBE_V12(shaderStorageImageArrayNonUniformIndexing, byDefault),
    PROBE_V12(shaderInputAttachmentArrayNonUniformIndexing, byDefault),
    PROBE_V12(descriptorBindingUniformBufferUpdateAfterBind, byDefault),
    PROBE_V12(descriptorBindingSampledImageUpdateAfterBind, byDefault),
    PROBE_V12(descriptorBindingStorageImageUpdateAfterBind, byDefault),
    PROBE_V12(descriptorBindingStorageBufferUpdateAfterBind, byDefault),
    PROBE_V12(descriptorBindingUpdateUnusedWhilePending, byDefault),
    PROBE_V12(descriptorBindingPartiallyBound, byDefault),
    PROBE_V12(descriptorBindingVariableDescriptorCount, byDefault),
    PROBE_V12(runtimeDescriptorArray, byDefault),
    PROBE_V12(samplerFilterMinmax, byDefault),
    PROBE_V12(scalarBlockLayout, byDefault),
    PROBE_V12(imagelessFramebuffer, core13),
    PROBE_V12(uniformBufferStandardLayout, core13),
    PROBE_V12(shaderSubgroupExtendedTypes, core13),
    PROBE_V12(separateDepthStencilLayouts, core13),
    PROBE_V12(hostQueryReset, core13),
    PROBE_V12(timelineSemaphore, core13),
    PROBE_V12(bufferDeviceAddress, core13),
    PROBE_V12(vulkanMemoryModel, core13),
    PROBE_V12(vulkanMemoryModelDeviceScope, core13),
    PROBE_V12(shaderOutputViewportIndex, byDefault),
    PROBE_V12(shaderOutputLayer, byDefault),
    PROBE_V12(subgroupBroadcastDynamicId, core13),

    PROBE_V13(robustImageAccess, onDemand),
    PROBE_V13(inlineUniformBlock, core13),
    PROBE_V13(pipelineCreationCacheControl, core13),
    PROBE_V13(shaderDemoteToHelperInvocation, core13),
    PROBE_V13(shaderTerminateInvocation, core13),
    PROBE_V13(subgroupSizeControl, core13),
    PROBE_V13(computeFullSubgroups, core13),
    PROBE_V13(synchronization2, core13),
    PROBE_V13(shaderZeroInitializeWorkgroupMemory, core13),
    PROBE_V13(dynamicRendering, core13),
    PROBE_V13(shaderIntegerDotProduct, core13),
    PROBE_V13(maintenance4, core13),

    PROBE_EXT(extDepthClipControl, depthClipControl, depthClipControl),
    PROBE_EXT(extDepthClampZeroOne, depthClampZeroOne, depthClampZeroOne),
    PROBE_EXT(extProvokingVertex, provokingVertex, provokingVertexLast),
    PROBE_EXT(extCustomBorder, customBorderColor, customBorderColors),
    PROBE_EXT(extCustomBorder, customBorderColor, customBorderColorWithoutFormat),
    PROBE_EXT(extVertexInput, vertexInputDynamicState, vertexInputDynamicState),
    PROBE_EXT(extDynamicState3, dynamicState3, extendedDynamicState3DepthClampEnable),
    PROBE_EXT(extDynamicState3, dynamicState3, extendedDynamicState3PolygonMode),
    PROBE_EXT(extDynamicState3, dynamicState3, extendedDynamicState3RasterizationSamples),
    PROBE_EXT(extDynamicState3, dynamicState3, extendedDynamicState3SampleMask),
    PROBE_EXT(extDynamicState3, dynamicState3, extendedDynamicState3AlphaToCoverageEnable),
    PROBE_EXT(extDynamicState3, dynamicState3, extendedDynamicState3AlphaToOneEnable),
    PROBE_EXT(extDynamicState3, dynamicState3, extendedDynamicState3LogicOpEnable),
    PROBE_EXT(extDynamicState3, dynamicState3, extendedDynamicState3ColorBlendEnable),
    PROBE_EXT(extDynamicState3, dynamicState3, extendedDynamicState3ColorBlendEquation),
    PROBE_EXT(extDynamicState3, dynamicState3, extendedDynamicState3ColorWriteMask),
    PROBE_EXT(extDynamicState3, dynamicState3, extendedDynamicState3DepthClipNegativeOneToOne),
    PROBE_EXT(extDynamicState3, dynamicState3, extendedDynamicState3ProvokingVertexMode),
    PROBE_EXT(extMaintenance5, maintenance5, maintenance5),
    PROBE_EXT(extPipelineBinary, pipelineBinary, pipelineBinaries),
    PROBE_EXT(extExecutable, pipelineExecutable, pipelineExecutableInfo),
    PROBE_EXT(extGraphicsLibrary, graphicsPipelineLibrary, graphicsPipelineLibrary),
    PROBE_EXT(extShaderObject, shaderObject, shaderObject),
    PROBE_EXT(extHostImageCopy, hostImageCopy, hostImageCopy),
    PROBE_EXT(extDensityMap, densityMap, fragmentDensityMap),
    PROBE_EXT(extDensityMap, densityMap, fragmentDensityMapDynamic),
    PROBE_EXT(extDensityMap, densityMap, fragmentDensityMapNonSubsampledImages),
    PROBE_EXT(extDensityMap2, densityMap2, fragmentDensityMapDeferred),
    PROBE_EXT(extDensityOffset, densityMapOffset, fragmentDensityMapOffset),
    PROBE_EXT(extShadingRate, shadingRate, pipelineFragmentShadingRate),
    PROBE_EXT(extShadingRate, shadingRate, primitiveFragmentShadingRate),
    PROBE_EXT(extShadingRate, shadingRate, attachmentFragmentShadingRate),
    PROBE_EXT(extSingleSampled, renderToSingleSampled, multisampledRenderToSingleSampled),
    PROBE_EXT(extLocalRead, renderingLocalRead, dynamicRenderingLocalRead),
    PROBE_EXT(extRasterOrder, rasterizationOrder, rasterizationOrderColorAttachmentAccess),
    PROBE_EXT(extRasterOrder, rasterizationOrder, rasterizationOrderDepthAttachmentAccess),
    PROBE_EXT(extRasterOrder, rasterizationOrder, rasterizationOrderStencilAttachmentAccess),
    // On, they change what a viewport and a scissor mean: a multiview pass then takes one for each view.
    PROBE_EXT_ASK(extPerViewViewports, perViewViewports, multiviewPerViewViewports),
    PROBE_EXT_ASK(extPerViewAreas, perViewRenderAreas, multiviewPerViewRenderAreas),
    PROBE_EXT(extTileProperties, tileProperties, tileProperties),
    PROBE_EXT(extAcceleration, accelerationStructure, accelerationStructure),
    PROBE_EXT(extAcceleration, accelerationStructure, descriptorBindingAccelerationStructureUpdateAfterBind),
    PROBE_EXT(extRayQuery, rayQuery, rayQuery),
    // The design may fill empty texture slots with real 1x1 images instead (archive/vulkan/MAP_GAPS.md 1.1), so not by itself.
    PROBE_EXT_ASK(extRobustness2, robustness2, nullDescriptor),
    PROBE_EXT_ASK(extRobustness2, robustness2, robustBufferAccess2),
    PROBE_EXT_ASK(extRobustness2, robustness2, robustImageAccess2),
    PROBE_EXT(extShaderClock, shaderClock, shaderSubgroupClock),
    PROBE_EXT(extShaderClock, shaderClock, shaderDeviceClock),
    PROBE_EXT(extDeviceFault, deviceFault, deviceFault),
};
// clang-format on

#undef PROBE_CORE
#undef PROBE_V11
#undef PROBE_V12
#undef PROBE_V13
#undef PROBE_EXT
#undef PROBE_EXT_ASK

// The base itself counts submissions on timelines, writes barriers of synchronization2 and resets queries on the CPU.
constexpr const char* baseNeeds[] = {"timelineSemaphore", "synchronization2", "hostQueryReset"};

[[nodiscard]] VkBool32& bitOf(Features& features, const FeatureRow& row)
{
    return *reinterpret_cast<VkBool32*>(reinterpret_cast<std::byte*>(&features) + row.offset);
}

////////////////////////////////////////////////////////////
// A device asked for as Vulkan 1.1 (DESIGN.md section 8).

/// What Vulkan 1.2 and 1.3 have made core, by the name a 1.1 device has it under.
constexpr std::string_view laterFunctions[] = {
#include "probe_later.inc"
};

/// The features that lie in Features::v11, v12 and v13, each in its own extension's structure (the first three are core 1.1).
struct Features11
{
    VkPhysicalDeviceMultiviewFeatures            multiview{.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MULTIVIEW_FEATURES};
    VkPhysicalDeviceShaderDrawParametersFeatures drawParameters{
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_DRAW_PARAMETERS_FEATURES};
    VkPhysicalDevice16BitStorageFeatures         storage16{.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_16BIT_STORAGE_FEATURES};
    VkPhysicalDeviceTimelineSemaphoreFeaturesKHR timeline{
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_TIMELINE_SEMAPHORE_FEATURES_KHR};
    VkPhysicalDeviceHostQueryResetFeaturesEXT hostQueryReset{
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_HOST_QUERY_RESET_FEATURES_EXT};
    VkPhysicalDeviceDescriptorIndexingFeaturesEXT indexing{
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DESCRIPTOR_INDEXING_FEATURES_EXT};
    VkPhysicalDeviceScalarBlockLayoutFeaturesEXT scalar{
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SCALAR_BLOCK_LAYOUT_FEATURES_EXT};
    VkPhysicalDeviceUniformBufferStandardLayoutFeaturesKHR standardLayout{
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_UNIFORM_BUFFER_STANDARD_LAYOUT_FEATURES_KHR};
    VkPhysicalDeviceSynchronization2FeaturesKHR synchronization2{
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SYNCHRONIZATION_2_FEATURES_KHR};
    VkPhysicalDeviceExtendedDynamicStateFeaturesEXT dynamicState{
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_EXTENDED_DYNAMIC_STATE_FEATURES_EXT};
    VkPhysicalDeviceExtendedDynamicState2FeaturesEXT dynamicState2{
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_EXTENDED_DYNAMIC_STATE_2_FEATURES_EXT};
    VkPhysicalDeviceShaderFloat16Int8FeaturesKHR small{
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_FLOAT16_INT8_FEATURES_KHR};
    VkPhysicalDeviceImagelessFramebufferFeaturesKHR imageless{
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_IMAGELESS_FRAMEBUFFER_FEATURES_KHR};
    VkPhysicalDeviceSeparateDepthStencilLayoutsFeaturesKHR separateLayouts{
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SEPARATE_DEPTH_STENCIL_LAYOUTS_FEATURES_KHR};
    VkPhysicalDeviceBufferDeviceAddressFeaturesKHR address{
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_BUFFER_DEVICE_ADDRESS_FEATURES_KHR};
    VkPhysicalDevicePipelineCreationCacheControlFeaturesEXT cacheControl{
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PIPELINE_CREATION_CACHE_CONTROL_FEATURES_EXT};
    VkPhysicalDeviceShaderDemoteToHelperInvocationFeaturesEXT demote{
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_DEMOTE_TO_HELPER_INVOCATION_FEATURES_EXT};
    VkPhysicalDeviceSubgroupSizeControlFeaturesEXT subgroupSize{
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SUBGROUP_SIZE_CONTROL_FEATURES_EXT};
};

struct Extension11
{
    const char* name;
    bool        required; // one of the 13 that the design asks a 1.1 device for
};

constexpr const char* extTimeline        = "VK_KHR_timeline_semaphore";
constexpr const char* extHostQueryReset  = "VK_EXT_host_query_reset";
constexpr const char* extIndexing        = "VK_EXT_descriptor_indexing";
constexpr const char* extScalar          = "VK_EXT_scalar_block_layout";
constexpr const char* extStandardLayout  = "VK_KHR_uniform_buffer_standard_layout";
constexpr const char* extSync2           = "VK_KHR_synchronization2";
constexpr const char* extDynamicState    = "VK_EXT_extended_dynamic_state";
constexpr const char* extDynamicState2   = "VK_EXT_extended_dynamic_state2";
constexpr const char* extDrawCount       = "VK_KHR_draw_indirect_count";
constexpr const char* extMirrorOnce      = "VK_KHR_sampler_mirror_clamp_to_edge";
constexpr const char* extSmall           = "VK_KHR_shader_float16_int8";
constexpr const char* extImageless       = "VK_KHR_imageless_framebuffer";
constexpr const char* extSeparateLayouts = "VK_KHR_separate_depth_stencil_layouts";
constexpr const char* extAddress         = "VK_KHR_buffer_device_address";
constexpr const char* extCacheControl    = "VK_EXT_pipeline_creation_cache_control";
constexpr const char* extDemote          = "VK_EXT_shader_demote_to_helper_invocation";
constexpr const char* extSubgroupSize    = "VK_EXT_subgroup_size_control";
constexpr const char* extToolingInfo     = "VK_EXT_tooling_info";
constexpr const char* extFormatList      = "VK_KHR_image_format_list";
constexpr const char* extDriver          = "VK_KHR_driver_properties";
constexpr const char* extDepthResolve    = "VK_KHR_depth_stencil_resolve";

constexpr Extension11 extensions11[] = {
    {extSync2, true},
    {extTimeline, true},
    {"VK_KHR_create_renderpass2", true},
    {extDepthResolve, true},
    {"VK_KHR_copy_commands2", true},
    {extStandardLayout, true},
    {"VK_KHR_push_descriptor", true},
    {extIndexing, true},
    {extScalar, true},
    {extHostQueryReset, true},
    {extDynamicState, true},
    {extDynamicState2, true},
    {extProvokingVertex, true},
    {extDrawCount, false},
    {extMirrorOnce, false},
    {extSmall, false},
    {extImageless, false},
    {extSeparateLayouts, false},
    {extAddress, false},
    {extCacheControl, false},
    {extDemote, false},
    {extSubgroupSize, false},
    {extToolingInfo, false},
    {extFormatList, false},
    {extDriver, false},
    {"VK_EXT_pipeline_creation_feedback", false},
};

/// What the Adreno 650 hasn't got (CAPS.md), or what needs more than Vulkan 1.1: never looked at on a 1.1 device, so that a
/// PC and a Quest 3 stand in for a Quest Pro. Tools for looking at a driver (executables, clocks) aren't hidden.
constexpr const char* hidden11[] = {
    "VK_KHR_dynamic_rendering",
    extLocalRead,
    "VK_KHR_maintenance4",
    extMaintenance5,
    "VK_EXT_shader_viewport_index_layer",
    "VK_KHR_8bit_storage",
    "VK_KHR_format_feature_flags2",
    "VK_EXT_inline_uniform_block",
    "VK_KHR_vulkan_memory_model",
    extDepthClipControl,
    extDepthClampZeroOne,
    extSingleSampled,
    extHostImageCopy,
    extDynamicState3,
    extLibrary,
    extGraphicsLibrary,
    extPipelineBinary,
    extShaderObject,
    extPerViewAreas,
    extDeferredHost,
    extAcceleration,
    extRayQuery,
};

struct StructRow11
{
    const char* extension; // null: core 1.1
    size_t      offset;    // into Features11
};

constexpr StructRow11 structRows11[] = {
    {nullptr, offsetof(Features11, multiview)},
    {nullptr, offsetof(Features11, drawParameters)},
    {nullptr, offsetof(Features11, storage16)},
    {extTimeline, offsetof(Features11, timeline)},
    {extHostQueryReset, offsetof(Features11, hostQueryReset)},
    {extIndexing, offsetof(Features11, indexing)},
    {extScalar, offsetof(Features11, scalar)},
    {extStandardLayout, offsetof(Features11, standardLayout)},
    {extSync2, offsetof(Features11, synchronization2)},
    {extDynamicState, offsetof(Features11, dynamicState)},
    {extDynamicState2, offsetof(Features11, dynamicState2)},
    {extSmall, offsetof(Features11, small)},
    {extImageless, offsetof(Features11, imageless)},
    {extSeparateLayouts, offsetof(Features11, separateLayouts)},
    {extAddress, offsetof(Features11, address)},
    {extCacheControl, offsetof(Features11, cacheControl)},
    {extDemote, offsetof(Features11, demote)},
    {extSubgroupSize, offsetof(Features11, subgroupSize)},
};

/// Where a feature of v11, v12 or v13 comes from on a 1.1 device. A feature without a row here counts as lacking.
struct FieldRow11
{
    const char* extension; // null: core 1.1
    size_t      own;       // into Features11; noField: the extension has no features, being there is enough
    size_t      feature;   // into Features
};

constexpr size_t noField = ~size_t{0};

#define PROBE_11(extension, member, group, field) {extension, offsetof(Features11, member.field), offsetof(Features, group.field)}

constexpr FieldRow11 fieldRows11[] = {
    PROBE_11(nullptr, multiview, v11, multiview),
    PROBE_11(nullptr, drawParameters, v11, shaderDrawParameters),
    PROBE_11(nullptr, storage16, v11, storageBuffer16BitAccess),
    PROBE_11(nullptr, storage16, v11, uniformAndStorageBuffer16BitAccess),
    PROBE_11(nullptr, storage16, v11, storageInputOutput16),
    {extDrawCount, noField, offsetof(Features, v12.drawIndirectCount)},
    {extMirrorOnce, noField, offsetof(Features, v12.samplerMirrorClampToEdge)},
    {extIndexing, noField, offsetof(Features, v12.descriptorIndexing)},
    PROBE_11(extSmall, small, v12, shaderFloat16),
    PROBE_11(extSmall, small, v12, shaderInt8),
    PROBE_11(extIndexing, indexing, v12, shaderUniformBufferArrayNonUniformIndexing),
    PROBE_11(extIndexing, indexing, v12, shaderSampledImageArrayNonUniformIndexing),
    PROBE_11(extIndexing, indexing, v12, shaderStorageBufferArrayNonUniformIndexing),
    PROBE_11(extIndexing, indexing, v12, shaderStorageImageArrayNonUniformIndexing),
    PROBE_11(extIndexing, indexing, v12, shaderInputAttachmentArrayNonUniformIndexing),
    PROBE_11(extIndexing, indexing, v12, descriptorBindingUniformBufferUpdateAfterBind),
    PROBE_11(extIndexing, indexing, v12, descriptorBindingSampledImageUpdateAfterBind),
    PROBE_11(extIndexing, indexing, v12, descriptorBindingStorageImageUpdateAfterBind),
    PROBE_11(extIndexing, indexing, v12, descriptorBindingStorageBufferUpdateAfterBind),
    PROBE_11(extIndexing, indexing, v12, descriptorBindingUpdateUnusedWhilePending),
    PROBE_11(extIndexing, indexing, v12, descriptorBindingPartiallyBound),
    PROBE_11(extIndexing, indexing, v12, descriptorBindingVariableDescriptorCount),
    PROBE_11(extIndexing, indexing, v12, runtimeDescriptorArray),
    PROBE_11(extScalar, scalar, v12, scalarBlockLayout),
    PROBE_11(extImageless, imageless, v12, imagelessFramebuffer),
    PROBE_11(extStandardLayout, standardLayout, v12, uniformBufferStandardLayout),
    PROBE_11(extSeparateLayouts, separateLayouts, v12, separateDepthStencilLayouts),
    PROBE_11(extHostQueryReset, hostQueryReset, v12, hostQueryReset),
    PROBE_11(extTimeline, timeline, v12, timelineSemaphore),
    PROBE_11(extAddress, address, v12, bufferDeviceAddress),
    PROBE_11(extCacheControl, cacheControl, v13, pipelineCreationCacheControl),
    PROBE_11(extDemote, demote, v13, shaderDemoteToHelperInvocation),
    PROBE_11(extSubgroupSize, subgroupSize, v13, subgroupSizeControl),
    PROBE_11(extSubgroupSize, subgroupSize, v13, computeFullSubgroups),
    PROBE_11(extSync2, synchronization2, v13, synchronization2),
};

#undef PROBE_11

[[nodiscard]] VkBool32& boolAt(void* structure, size_t offset)
{
    return *reinterpret_cast<VkBool32*>(static_cast<std::byte*>(structure) + offset);
}

/// Chains the core structures and those of the extensions `present` says yes to behind `core`; on a 1.1 device (`own`)
/// each extension's own structure in place of the core ones.
template <typename Present>
void chain(Features& features, Features11* own, Present&& present)
{
    VkBaseOutStructure* last = reinterpret_cast<VkBaseOutStructure*>(&features.core);

    const auto add = [&](void* structure)
    {
        last->pNext = static_cast<VkBaseOutStructure*>(structure);
        last        = last->pNext;
    };

    if (own != nullptr)
    {
        for (const StructRow11& row : structRows11)
        {
            if (row.extension == nullptr || present(row.extension))
            {
                add(reinterpret_cast<std::byte*>(own) + row.offset);
            }
        }
    }

    for (const StructRow& row : structRows)
    {
        if (row.extension == nullptr ? own == nullptr : present(row.extension))
        {
            add(reinterpret_cast<std::byte*>(&features) + row.offset);
        }
    }

    last->pNext = nullptr;
}

[[nodiscard]] std::set<std::string> namesIn(const std::string& list)
{
    std::set<std::string> names;
    size_t                from = 0;

    while (from <= list.size() && !list.empty())
    {
        const size_t comma = std::min(list.find(',', from), list.size());

        if (comma > from)
        {
            names.insert(list.substr(from, comma - from));
        }

        from = comma + 1;
    }

    return names;
}

////////////////////////////////////////////////////////////
VkBool32 VKAPI_PTR onMessage(VkDebugUtilsMessageSeverityFlagBitsEXT severity,
                             VkDebugUtilsMessageTypeFlagsEXT,
                             const VkDebugUtilsMessengerCallbackDataEXT* data,
                             void*)
{
    const std::string name  = data->pMessageIdName != nullptr ? data->pMessageIdName : "unnamed";
    const std::string text  = data->pMessage != nullptr ? data->pMessage : "";
    const bool        error = severity >= VK_DEBUG_UTILS_MESSAGE_SEVERITY_ERROR_BIT_EXT;

    // The loader talks about other programs' layers; not about us.
    if (name == "Loader Message" || severity < VK_DEBUG_UTILS_MESSAGE_SEVERITY_WARNING_BIT_EXT)
    {
        if (report.verbose)
        {
            note("vulkan: %s: %s", name.c_str(), text.c_str());
        }

        return VK_FALSE;
    }

    bool isNew = false;

    {
        const std::lock_guard lock{report.messageMutex};

        for (Expectation& expected : report.expectations)
        {
            if (expected.open &&
                (name.find(expected.part) != std::string::npos || text.find(expected.part) != std::string::npos))
            {
                if (expected.count++ == 0)
                {
                    expected.first = name + ": " + text.substr(0, 300);
                }

                return VK_FALSE;
            }
        }

        SeenMessage& seen = report.messages[name];
        isNew             = seen.count++ == 0;
        seen.error        = error;
    }

    if (isNew)
    {
        Line{"validation"}.add("severity", error ? "error" : "warning").add("name", name).add("text", text.substr(0, 1500));
    }

    return VK_FALSE;
}

[[nodiscard]] VkDebugUtilsMessengerCreateInfoEXT messengerInfo()
{
    return {.sType = VK_STRUCTURE_TYPE_DEBUG_UTILS_MESSENGER_CREATE_INFO_EXT,
            .messageSeverity = VK_DEBUG_UTILS_MESSAGE_SEVERITY_ERROR_BIT_EXT | VK_DEBUG_UTILS_MESSAGE_SEVERITY_WARNING_BIT_EXT |
                               (report.verbose ? VkFlags{VK_DEBUG_UTILS_MESSAGE_SEVERITY_INFO_BIT_EXT} : VkFlags{0}),
            .messageType = VK_DEBUG_UTILS_MESSAGE_TYPE_GENERAL_BIT_EXT | VK_DEBUG_UTILS_MESSAGE_TYPE_VALIDATION_BIT_EXT |
                           VK_DEBUG_UTILS_MESSAGE_TYPE_PERFORMANCE_BIT_EXT,
            .pfnUserCallback = &onMessage};
}

////////////////////////////////////////////////////////////
[[nodiscard]] PFN_vkGetInstanceProcAddr openLoader()
{
#if defined(_WIN32)
    const HMODULE library = LoadLibraryA("vulkan-1.dll");
    return library == nullptr ? nullptr
                              : reinterpret_cast<PFN_vkGetInstanceProcAddr>(
                                    reinterpret_cast<void*>(GetProcAddress(library, "vkGetInstanceProcAddr")));
#else
    #if defined(__ANDROID__)
    void* const library = dlopen("libvulkan.so", RTLD_NOW | RTLD_LOCAL);
    #else
    void* const library = dlopen("libvulkan.so.1", RTLD_NOW | RTLD_LOCAL);
    #endif
    return library == nullptr ? nullptr
                              : reinterpret_cast<PFN_vkGetInstanceProcAddr>(dlsym(library, "vkGetInstanceProcAddr"));
#endif
}

#if defined(__ANDROID__)
/// The validation layer on the headset. Android's loader takes layers from an app's package or from a folder that adb can't
/// make, so for a program of adb's the probe does the loader's part: a layer learns from a structure in front of the
/// create info whom it has to call, and is then asked for every function in the loader's place.
struct HeadsetLayer
{
    PFN_vkGetInstanceProcAddr ask        = nullptr; // the layer's; null: none was asked for
    PFN_vkGetInstanceProcAddr loader     = nullptr; // whom it calls
    PFN_vkGetDeviceProcAddr   loadDevice = nullptr;
    bool                      ownMessages = false; // VK_EXT_debug_utils is the layer's alone: the loader mustn't hear of it
};

HeadsetLayer headsetLayer;

/// vkCreateInstance as the layer calls it.
VKAPI_ATTR VkResult VKAPI_CALL createBelowLayer(const VkInstanceCreateInfo* info, const VkAllocationCallbacks* allocator, VkInstance* made)
{
    std::vector<const char*> names{info->ppEnabledExtensionNames, info->ppEnabledExtensionNames + info->enabledExtensionCount};

    if (headsetLayer.ownMessages)
    {
        std::erase_if(names, [](const char* name) { return std::strcmp(name, VK_EXT_DEBUG_UTILS_EXTENSION_NAME) == 0; });
    }

    VkInstanceCreateInfo mine    = *info;
    mine.enabledExtensionCount   = static_cast<uint32_t>(names.size());
    mine.ppEnabledExtensionNames = names.data();
    return reinterpret_cast<PFN_vkCreateInstance>(headsetLayer.loader(nullptr, "vkCreateInstance"))(&mine, allocator, made);
}

VKAPI_ATTR PFN_vkVoidFunction VKAPI_CALL askBelowLayer(VkInstance instance, const char* name)
{
    return std::strcmp(name, "vkCreateInstance") == 0 ? reinterpret_cast<PFN_vkVoidFunction>(&createBelowLayer)
                                                      : headsetLayer.loader(instance, name);
}

/// Opens the layer that run_probe.py has put beside the program. A layer that was asked for has to be there.
void openHeadsetLayer(PFN_vkGetInstanceProcAddr loader)
{
    const char* const path = std::getenv("QVR_PROBE_LAYER");

    if (path == nullptr)
    {
        return;
    }

    void* const library = dlopen(path, RTLD_NOW | RTLD_LOCAL);

    if (library == nullptr)
    {
        fatal("no layer %s: %s", path, dlerror());
    }

    headsetLayer.ask    = reinterpret_cast<PFN_vkGetInstanceProcAddr>(dlsym(library, "vkGetInstanceProcAddr"));
    headsetLayer.loader = loader;
}
#endif

/// Ends the run with a line that says so: a program that just vanishes tells nobody anything.
[[noreturn]] void crashed(uint64_t code, const void* at)
{
    const std::string text = textOf("crashed: 0x%llx at %p%s",
                                    static_cast<unsigned long long>(code),
                                    at,
                                    at == nullptr ? ", a call of a Vulkan function that this device hasn't got?" : "");
    note("probe: %s", text.c_str());
    printEnd(text.c_str());
    leave(2);
}

void catchCrashes()
{
#if defined(_WIN32)
    // No message box either: nobody may be there to close it.
    SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX | SEM_NOOPENFILEERRORBOX);
    _set_abort_behavior(0, _WRITE_ABORT_MSG | _CALL_REPORTFAULT);
    SetUnhandledExceptionFilter([](EXCEPTION_POINTERS* what) -> LONG
    { crashed(what->ExceptionRecord->ExceptionCode, what->ExceptionRecord->ExceptionAddress); });
#else
    struct sigaction action{};
    action.sa_flags     = SA_SIGINFO | SA_RESETHAND;
    action.sa_sigaction = [](int signal, siginfo_t* what, void*)
    { crashed(static_cast<uint64_t>(signal), what->si_addr); };

    for (const int signal : {SIGSEGV, SIGBUS, SIGILL, SIGFPE, SIGABRT})
    {
        sigaction(signal, &action, nullptr);
    }
#endif
}

[[nodiscard]] const char* platformName()
{
#if defined(_WIN32)
    return "windows";
#elif defined(__ANDROID__)
    return "quest";
#else
    return "linux";
#endif
}

[[nodiscard]] const char* deviceTypeName(VkPhysicalDeviceType type)
{
    switch (type)
    {
        case VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU:
            return "discrete";
        case VK_PHYSICAL_DEVICE_TYPE_INTEGRATED_GPU:
            return "integrated";
        case VK_PHYSICAL_DEVICE_TYPE_CPU:
            return "cpu";
        default:
            return "other";
    }
}

[[nodiscard]] std::string versionText(uint32_t version)
{
    return textOf("%u.%u.%u", VK_API_VERSION_MAJOR(version), VK_API_VERSION_MINOR(version), VK_API_VERSION_PATCH(version));
}

} // namespace

/// (The Adreno driver's file, open to everybody on the Quest.)
double gpuMegahertz()
{
#if defined(__ANDROID__)
    double     megahertz = 0.0;
    std::FILE* file      = std::fopen("/sys/class/kgsl/kgsl-3d0/clock_mhz", "r");

    if (file != nullptr)
    {
        if (std::fscanf(file, "%lf", &megahertz) != 1)
        {
            megahertz = 0.0;
        }

        std::fclose(file);
    }

    return megahertz;
#else
    return 0.0;
#endif
}


Shuffle::Shuffle(size_t count) : order(count)
{
    std::iota(order.begin(), order.end(), size_t{0});
}

const std::vector<size_t>& Shuffle::next()
{
    for (size_t i = order.size(); i > 1; --i)
    {
        state = state * 6364136223846793005u + 1442695040888963407u; // (Knuth's generator)
        std::swap(order[i - 1], order[(state >> 33) % i]);
    }

    return order;
}


////////////////////////////////////////////////////////////
// The base: start and end.

/// A device memory allocation that several resources share.
struct Base::Block
{
    VkDeviceMemory memory = VK_NULL_HANDLE;
    VkDeviceSize   size   = 0;
    VkDeviceSize   used   = 0;
    uint32_t       type   = 0;
    uint32_t       live   = 0;     // pieces in use; at 0 it is empty again
    bool           linear = false; // buffers and images don't share a block (bufferImageGranularity)
    bool           alone  = false;
    std::byte*     mapped = nullptr;
};

struct Base::Commands
{
    VkCommandPool   pool      = VK_NULL_HANDLE;
    VkCommandBuffer buffer    = VK_NULL_HANDLE;
    uint32_t        queue     = 0;
    uint64_t        value     = 0; // free again once the queue's timeline is there
    bool            recording = false;
};

/// A fixed amount of arithmetic, to see how fast the GPU runs at the moment.
struct Base::Canary
{
    VkPipelineLayout layout     = VK_NULL_HANDLE;
    VkPipeline       pipeline   = VK_NULL_HANDLE;
    VkDescriptorSet  set        = VK_NULL_HANDLE;
    uint32_t         iterations = 256;
};

Base::Base(int argc, char** argv, Config theConfig) : config{std::move(theConfig)}
{
    catchCrashes();
    report.probe = config.name;
    parse(argc, argv);
    makeInstance();
    pickDevice();
    chooseFeatures();
    makeDevice();
    theBase = this;
    describe();
}

Base::~Base()
{
    if (!finished)
    {
        note("probe: finish() was never called");
    }

    theBase = nullptr;
}

void Base::parse(int argc, char** argv)
{
    std::error_code             ignored;
    const std::filesystem::path program = std::filesystem::absolute(argc > 0 ? argv[0] : "", ignored);
    arguments["shaders"]                = (program.parent_path() / "shaders").string();
    arguments["out"]                    = ".";

    for (int i = 1; i < argc; ++i)
    {
        const std::string argument = argv[i];

        if (!argument.starts_with("--"))
        {
            fatal("arguments look like --name or --name=value: %s", argument.c_str());
        }

        const size_t equals                       = std::min(argument.find('='), argument.size());
        arguments[argument.substr(2, equals - 2)] = equals < argument.size() ? argument.substr(equals + 1) : "";
    }

    report.verbose = flag("verbose");
    device11       = flag("device11");

    if (const std::string json = textOption("json", ""); !json.empty())
    {
        report.copy = std::fopen(json.c_str(), "wb");

        if (report.copy == nullptr)
        {
            fatal("can't write %s", json.c_str());
        }
    }

    // These are looked at later, or perhaps never.
    askedFor.insert({"shaders", "out", "only", "repeats", "raw", "alone", "in-flight", "with", "without", "lacking", "device", "list"});
}

long Base::option(std::string_view name, long fallback)
{
    const std::string text = textOption(name, "");
    return text.empty() ? fallback : std::strtol(text.c_str(), nullptr, 0);
}

std::string Base::textOption(std::string_view name, std::string_view fallback)
{
    askedFor.emplace(name);
    const auto found = arguments.find(std::string{name});
    return found == arguments.end() ? std::string{fallback} : found->second;
}

bool Base::flag(std::string_view name)
{
    askedFor.emplace(name);
    return arguments.contains(std::string{name});
}

bool Base::section(std::string_view name)
{
    const std::set<std::string> only = namesIn(textOption("only", ""));

    if (!only.empty() && !only.contains(std::string{name}))
    {
        return false;
    }

    note("-- %.*s", static_cast<int>(name.size()), name.data());
    return true;
}

/// A function of the instance or the device; on a 1.1 device one that is newer under its extension's name first.
template <typename Function>
Function Base::load(const char* name, bool ofDevice)
{
    const auto ask = [&](const std::string& called)
    { return ofDevice ? vkGetDeviceProcAddr(device, called.c_str()) : vkGetInstanceProcAddr(instance, called.c_str()); };

    if (!device11 || std::ranges::find(laterFunctions, std::string_view{name}) == std::end(laterFunctions))
    {
        return reinterpret_cast<Function>(ask(name));
    }

    for (const char* const suffix : {"KHR", "EXT", ""})
    {
        if (const PFN_vkVoidFunction found = ask(name + std::string{suffix}); found != nullptr)
        {
            if (*suffix == '\0')
            {
                plain.emplace_back(name);
            }

            return reinterpret_cast<Function>(found);
        }
    }

    return nullptr;
}

void Base::makeInstance()
{
    const PFN_vkGetInstanceProcAddr ask = openLoader();

    if (ask == nullptr)
    {
        fatal("no Vulkan loader on this machine");
    }

#define PROBE_GLOBAL(name) name = reinterpret_cast<PFN_##name>(ask(nullptr, #name));
#define PROBE_INSTANCE(name)
#define PROBE_DEVICE(name)
#include "probe_functions.inc"
#undef PROBE_GLOBAL
#undef PROBE_INSTANCE
#undef PROBE_DEVICE
    vkGetInstanceProcAddr = ask; // (which a loader need not hand out itself)

    uint32_t loader = VK_API_VERSION_1_0;

    if (vkEnumerateInstanceVersion != nullptr)
    {
        PROBE_VK(vkEnumerateInstanceVersion(&loader));
    }

    if (loader < VK_API_VERSION_1_1)
    {
        fatal("the Vulkan loader is only %s", versionText(loader).c_str());
    }

    uint32_t count = 0;
    PROBE_VK(vkEnumerateInstanceExtensionProperties(nullptr, &count, nullptr));
    std::vector<VkExtensionProperties> offered(count);
    PROBE_VK(vkEnumerateInstanceExtensionProperties(nullptr, &count, offered.data()));

    std::vector<const char*> wanted;
    debugMessages = false; // (a second instance is made for a 1.1 device)

    for (const VkExtensionProperties& extension : offered)
    {
        if (std::strcmp(extension.extensionName, VK_EXT_DEBUG_UTILS_EXTENSION_NAME) == 0)
        {
            debugMessages = true;
            wanted.push_back(VK_EXT_DEBUG_UTILS_EXTENSION_NAME);
        }
    }

    // The layer, when it is wanted, comes from the environment (VK_INSTANCE_LAYERS: run_probe.py), on the headset by hand.
    const VkApplicationInfo application{.sType            = VK_STRUCTURE_TYPE_APPLICATION_INFO,
                                        .pApplicationName = "Quake VR Vulkan probe",
                                        .apiVersion = device11 ? VK_API_VERSION_1_1 : std::min(loader, VK_API_VERSION_1_3)};

    const VkDebugUtilsMessengerCreateInfoEXT messages = messengerInfo();
    const void*                              next     = &messages;

#if defined(__ANDROID__)
    // The layer reads its settings from the environment everywhere but on Android.
    const char* const                   layerName = "VK_LAYER_KHRONOS_validation";
    const VkBool32                      on        = VK_TRUE;
    const VkBool32 off = VK_FALSE;
    std::vector<VkLayerSettingEXT>      settings;
    VkLayerSettingsCreateInfoEXT        settingsInfo{.sType = VK_STRUCTURE_TYPE_LAYER_SETTINGS_CREATE_INFO_EXT};
    VkLayerInstanceLink                 link{.pfnNextGetInstanceProcAddr = &askBelowLayer};
    VkLayerInstanceCreateInfo           linkInfo{.sType = VK_STRUCTURE_TYPE_LOADER_INSTANCE_CREATE_INFO, .function = VK_LAYER_LINK_INFO};

    // An app names the layer in its package (probe_xr): the loader then puts it below everybody's calls, the OpenXR
    // runtime's own too, which never hears of a layer that the probe opens.
    const bool packaged = std::getenv("QVR_PROBE_LAYER_IN_PACKAGE") != nullptr;
    openHeadsetLayer(ask);

    if (headsetLayer.ask != nullptr || packaged)
    {
        for (const auto& [variable, setting] : {std::pair{"VK_LAYER_VALIDATE_SYNC", "validate_sync"},
                                                std::pair{"VK_LAYER_SYNCVAL_SHADER_ACCESSES_HEURISTIC",
                                                          "syncval_shader_accesses_heuristic"}})
        {
            if (const char* const asked = std::getenv(variable); asked != nullptr && std::strcmp(asked, "1") == 0)
            {
                settings.push_back({layerName, setting, VK_LAYER_SETTING_TYPE_BOOL32_EXT, 1, &on});
            }
        }

        if (packaged) // (who asks the layer on purpose, as probe_xr does, asks more than ten times)
        {
            settings.push_back({layerName, "enable_message_limit", VK_LAYER_SETTING_TYPE_BOOL32_EXT, 1, &off});
        }

        if (!debugMessages)
        {
            headsetLayer.ownMessages = !packaged;
            debugMessages            = true;
            wanted.push_back(VK_EXT_DEBUG_UTILS_EXTENSION_NAME);
        }

        settingsInfo.pNext        = next;
        settingsInfo.settingCount = static_cast<uint32_t>(settings.size());
        settingsInfo.pSettings    = settings.data();
        next                      = &settingsInfo;
    }

    if (headsetLayer.ask != nullptr)
    {
        linkInfo.pNext            = &settingsInfo;
        linkInfo.u.pLayerInfo     = &link;
        next                      = &linkInfo;
        vkGetInstanceProcAddr     = headsetLayer.ask;
        vkCreateInstance          = reinterpret_cast<PFN_vkCreateInstance>(headsetLayer.ask(nullptr, "vkCreateInstance"));
    }
#endif

    VkInstanceCreateInfo info{.sType                   = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO,
                              .pNext                   = debugMessages ? next : nullptr,
                              .pApplicationInfo        = &application,
                              .enabledExtensionCount   = static_cast<uint32_t>(wanted.size()),
                              .ppEnabledExtensionNames = wanted.data()};

#if defined(__ANDROID__)
    info.enabledLayerCount   = packaged ? 1 : 0;
    info.ppEnabledLayerNames = &layerName;
#endif

    PROBE_VK(config.maker.instance ? config.maker.instance(vkGetInstanceProcAddr, info, &instance)
                                   : vkCreateInstance(&info, nullptr, &instance));

#if defined(__ANDROID__)
    if (headsetLayer.ask != nullptr)
    {
        headsetLayer.loadDevice = reinterpret_cast<PFN_vkGetDeviceProcAddr>(headsetLayer.loader(instance, "vkGetDeviceProcAddr"));
    }
#endif

#define PROBE_GLOBAL(name)
#define PROBE_INSTANCE(name) name = load<PFN_##name>(#name, false);
#define PROBE_DEVICE(name)
#include "probe_functions.inc"
#undef PROBE_GLOBAL
#undef PROBE_INSTANCE
#undef PROBE_DEVICE

    if (debugMessages)
    {
        PROBE_VK(vkCreateDebugUtilsMessengerEXT(instance, &messages, nullptr, &messenger));
    }
}

void Base::pickDevice()
{
    uint32_t count = 0;
    PROBE_VK(vkEnumeratePhysicalDevices(instance, &count, nullptr));
    std::vector<VkPhysicalDevice> all(count);
    PROBE_VK(vkEnumeratePhysicalDevices(instance, &count, all.data()));

    std::vector<VkPhysicalDeviceProperties> each(count);

    for (uint32_t i = 0; i < count; ++i)
    {
        vkGetPhysicalDeviceProperties(all[i], &each[i]);
    }

    if (flag("list"))
    {
        for (uint32_t i = 0; i < count; ++i)
        {
            Line{"device"}
                .add("index", i)
                .add("device", each[i].deviceName)
                .add("type", deviceTypeName(each[i].deviceType))
                .add("api", versionText(each[i].apiVersion));
        }

        printEnd(nullptr);
        leave(0);
    }

    const std::string wanted = textOption("device", "");
    const auto        lower  = [](std::string text)
    {
        std::ranges::transform(text, text.begin(), [](char c) {
            return c >= 'A' && c <= 'Z' ? static_cast<char>(c + 32) : c;
        });
        return text;
    };

    int chosen = -1;

    if (!wanted.empty() && wanted.size() < 3 && wanted.find_first_not_of("0123456789") == std::string::npos)
    {
        const long index = std::strtol(wanted.c_str(), nullptr, 10);
        chosen           = index < static_cast<long>(count) ? static_cast<int>(index) : -1;
    }
    else if (!wanted.empty())
    {
        for (uint32_t i = 0; i < count && chosen < 0; ++i)
        {
            chosen = lower(each[i].deviceName).find(lower(wanted)) != std::string::npos ? static_cast<int>(i) : -1;
        }
    }
    else
    {
        for (uint32_t i = 0; i < count && chosen < 0; ++i)
        {
            chosen = each[i].deviceType == VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU ? static_cast<int>(i) : -1;
        }

        chosen = chosen < 0 && count > 0 ? 0 : chosen;
    }

    if (config.maker.gpu)
    {
        const VkPhysicalDevice theirs = config.maker.gpu(instance);
        const auto             found  = std::ranges::find(all, theirs);
        chosen                        = found == all.end() ? -1 : static_cast<int>(found - all.begin());
    }

    if (chosen < 0)
    {
        fatal("no Vulkan device '%s' among %u", wanted.c_str(), count);
    }

    gpu = all[static_cast<size_t>(chosen)];

    const uint32_t api = each[static_cast<size_t>(chosen)].apiVersion;

    if (api < VK_API_VERSION_1_1)
    {
        fatal("%s has only Vulkan %s", each[static_cast<size_t>(chosen)].deviceName, versionText(api).c_str());
    }

    if (api < VK_API_VERSION_1_3 && !device11)
    {
        note("probe: %s has only Vulkan %s: as --device11", each[static_cast<size_t>(chosen)].deviceName, versionText(api).c_str());

        if (messenger != VK_NULL_HANDLE)
        {
            vkDestroyDebugUtilsMessengerEXT(instance, messenger, nullptr);
            messenger = VK_NULL_HANDLE;
        }

        vkDestroyInstance(instance, nullptr);
        device11 = true;
        makeInstance();
        pickDevice();
    }
}

void Base::chooseFeatures()
{
    uint32_t count = 0;
    PROBE_VK(vkEnumerateDeviceExtensionProperties(gpu, nullptr, &count, nullptr));
    std::vector<VkExtensionProperties> listed(count);
    PROBE_VK(vkEnumerateDeviceExtensionProperties(gpu, nullptr, &count, listed.data()));

    std::set<std::string> offered;

    for (const VkExtensionProperties& extension : listed)
    {
        offered.insert(extension.extensionName);
    }

    for (const std::string& name : namesIn(textOption("lacking", "")))
    {
        if (offered.erase(name) == 0)
        {
            fatal("--lacking=%s: the device has no such extension anyway", name.c_str());
        }
    }

    const auto skip = [&](const std::vector<std::string>& missing)
    {
        VkPhysicalDeviceProperties mine;
        vkGetPhysicalDeviceProperties(gpu, &mine);
        Line{"skip"}.add("device", mine.deviceName).add("platform", platformName()).add("device11", device11).add("lacks", missing);
        printEnd(nullptr);
        leave(3);
    };

    if (device11)
    {
        for (const char* name : hidden11)
        {
            if (offered.erase(name) > 0)
            {
                hidden.emplace_back(name);
            }
        }

        // (Of the three extensions for store operation NONE the Adreno 650 has Qualcomm's alone.)
        for (const char* const name : {extStoreOps, extStoreOpsKhr})
        {
            if (offered.contains(extStoreOpsQcom) && offered.erase(name) > 0)
            {
                hidden.emplace_back(name);
            }
        }
    }

    Features11 own;
    chain(supported, device11 ? &own : nullptr, [&](const char* extension) { return offered.contains(extension); });
    vkGetPhysicalDeviceFeatures2(gpu, &supported.core);

    if (device11)
    {
        supported.core.pNext = nullptr; // (`own` goes)

        for (const FieldRow11& row : fieldRows11)
        {
            boolAt(&supported, row.feature) = row.own != noField ? boolAt(&own, row.own)
                                                                 : (offered.contains(row.extension) ? VK_TRUE : VK_FALSE);
        }

        std::vector<std::string> missing;

        for (const Extension11& extension : extensions11)
        {
            if (extension.required && !offered.contains(extension.name))
            {
                missing.emplace_back(extension.name);
            }
        }

        if (missing.empty() && (own.dynamicState.extendedDynamicState != VK_TRUE || own.dynamicState2.extendedDynamicState2 != VK_TRUE))
        {
            missing.emplace_back("extendedDynamicState and extendedDynamicState2");
        }

        if (!missing.empty())
        {
            skip(missing);
        }
    }

    // What was asked for, by name.
    std::set<std::string> with    = namesIn(textOption("with", ""));
    std::set<std::string> without = namesIn(textOption("without", ""));
    with.insert(config.with.begin(), config.with.end());
    with.insert(config.require.begin(), config.require.end());
    without.insert(config.without.begin(), config.without.end());
    const bool withoutAll = without.erase("all") > 0;

    std::set<std::string> known = offered;
    known.insert(hidden.begin(), hidden.end());

    for (const FeatureRow& row : featureRows)
    {
        known.insert(row.name);
    }

    for (const ExtensionRow& row : extensionRows)
    {
        known.insert(row.name);
    }

    for (const std::set<std::string>* names : {&with, &without})
    {
        for (const std::string& name : *names)
        {
            // (An extension that only other devices have is no typing mistake when a probe requires it: that is a
            // "skip". Any other unknown name must not pass for one.)
            const bool required = std::ranges::find(config.require, name) != config.require.end();

            if (!known.contains(name) &&
                !(required && std::ranges::find(headerExtensions, name) != std::end(headerExtensions)))
            {
                fatal("no feature or extension '%s' that the base or the device knows%s",
                      name.c_str(),
                      required ? " (a feature the base's table lacks: Config::extraFeatures, and require its extension)"
                               : "");
            }
        }
    }

    for (const char* name : baseNeeds)
    {
        if (without.contains(name))
        {
            fatal("the base itself needs %s", name);
        }
    }

    const auto wanted = [&](const char* name, const char* extension, FeatureKind kind)
    {
        const auto in = [&](const std::set<std::string>& names)
        { return names.contains(name) || (extension != nullptr && names.contains(extension)); };

        return in(with) || (!in(without) && (withoutAll ? kind == core13 : kind != onDemand));
    };

    const auto turnOff = [&](const FeatureRow& row)
    {
        bitOf(features, row) = VK_FALSE;
        enabled.erase(row.name);
        leftOut.emplace_back(row.name);
    };

    for (const FeatureRow& row : featureRows)
    {
        const bool there = bitOf(supported, row) == VK_TRUE;
        const bool use   = wanted(row.name, row.extension, row.kind);

        if (!there)
        {
            lacking.emplace_back(row.name);
        }
        else if (use)
        {
            bitOf(features, row) = VK_TRUE;
            enabled.insert(row.name);
        }
        else
        {
            leftOut.emplace_back(row.name);
        }
    }

    // Vulkan forbids a density map and shading rates on one device: the density map wins (it is the Quest runtime's
    // way) unless shading rates were asked for by name.
    if (features.densityMap.fragmentDensityMap == VK_TRUE &&
        (features.shadingRate.pipelineFragmentShadingRate == VK_TRUE ||
         features.shadingRate.primitiveFragmentShadingRate == VK_TRUE ||
         features.shadingRate.attachmentFragmentShadingRate == VK_TRUE))
    {
        bool ratesAsked = with.contains(extShadingRate);

        for (const FeatureRow& row : featureRows)
        {
            ratesAsked = ratesAsked || (row.extension == extShadingRate && with.contains(row.name));
        }

        for (const FeatureRow& row : featureRows)
        {
            const bool map  = row.extension == extDensityMap || row.extension == extDensityMap2 ||
                              row.extension == extDensityOffset;
            const bool rate = row.extension == extShadingRate;

            if ((ratesAsked ? map : rate) && bitOf(features, row) == VK_TRUE)
            {
                turnOff(row);
            }
        }
    }

    // What a 1.1 device has by an extension's name: the 13 always, the others when they are wanted.
    if (device11)
    {
        for (const Extension11& extension : extensions11)
        {
            if (offered.contains(extension.name) && (extension.required || wanted(extension.name, nullptr, byDefault)))
            {
                extensions.insert(extension.name);
            }
        }

        for (const FeatureRow& row : featureRows)
        {
            const FieldRow11* const from = std::ranges::find(fieldRows11, row.offset, &FieldRow11::feature);

            if (from != std::end(fieldRows11) && from->extension != nullptr && !extensions.contains(from->extension) &&
                bitOf(features, row) == VK_TRUE)
            {
                turnOff(row);
            }
        }
    }

    // Extensions: those with features when one of them is on, the others when they are wanted.
    for (const ExtensionRow& row : extensionRows)
    {
        bool hasFeatures = false;
        bool featureOn   = false;

        for (const FeatureRow& feature : featureRows)
        {
            if (feature.extension != nullptr && std::strcmp(feature.extension, row.name) == 0)
            {
                hasFeatures = true;
                featureOn   = featureOn || bitOf(features, feature) == VK_TRUE;
            }
        }

        const bool there = offered.contains(row.name);
        const bool use   = hasFeatures ? featureOn : wanted(row.name, nullptr, byDefault);
        const bool can   = row.needs == nullptr || extensions.contains(row.needs);

        if (there && use && can)
        {
            extensions.insert(row.name);
            continue;
        }

        if (!there)
        {
            lacking.emplace_back(row.name);
        }
        else if (!hasFeatures || featureOn)
        {
            leftOut.emplace_back(row.name);
        }

        for (const FeatureRow& feature : featureRows) // (features of an extension whose need was left out)
        {
            if (feature.extension != nullptr && std::strcmp(feature.extension, row.name) == 0 &&
                bitOf(features, feature) == VK_TRUE)
            {
                turnOff(feature);
            }
        }
    }

    for (const char* name : config.extraExtensions)
    {
        if (offered.contains(name))
        {
            extensions.insert(name);
        }
        else
        {
            lacking.emplace_back(name);
        }
    }

    for (const std::string& name : with) // (an extension the table lacks, asked for by name)
    {
        if (offered.contains(name) && name.starts_with("VK_"))
        {
            extensions.insert(name);
        }
    }

    enabled.insert(extensions.begin(), extensions.end());

    std::vector<std::string> missing;

    for (const std::string& name : config.require)
    {
        if (!enabled.contains(name))
        {
            missing.push_back(name);
        }
    }

    // Store operation NONE is core in Vulkan 1.3; before that one of three extensions has to bring it.
    if (device11 && std::ranges::none_of(storeOpsNone, [&](const char* name) { return extensions.contains(name); }))
    {
        missing.insert(missing.end(), std::begin(storeOpsNone), std::end(storeOpsNone));
    }

    if (!missing.empty())
    {
        skip(missing);
    }

    toolQuery = offered.contains(extToolingInfo);
}

void Base::makeDevice()
{
    uint32_t count = 0;
    vkGetPhysicalDeviceQueueFamilyProperties(gpu, &count, nullptr);
    std::vector<VkQueueFamilyProperties> families(count);
    vkGetPhysicalDeviceQueueFamilyProperties(gpu, &count, families.data());

    std::vector<VkDeviceQueueCreateInfo> queueInfos;
    const std::vector<float>             priorities(16, 1.f);

    const auto addFamily = [&](uint32_t family, uint32_t wantedCount)
    {
        const uint32_t number = std::min(
            {wantedCount, families[family].queueCount, static_cast<uint32_t>(priorities.size())});

        queueInfos.push_back({.sType            = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO,
                              .queueFamilyIndex = family,
                              .queueCount       = number,
                              .pQueuePriorities = priorities.data()});

        for (uint32_t i = 0; i < number; ++i)
        {
            Queue& queue        = queues.emplace_back();
            queue.family        = family;
            queue.index         = i;
            queue.flags         = families[family].queueFlags;
            queue.timestampBits = families[family].timestampValidBits;
        }
    };

    uint32_t graphics = count;

    for (uint32_t i = count; i-- > 0;)
    {
        graphics = (families[i].queueFlags & VK_QUEUE_GRAPHICS_BIT) != 0 ? i : graphics;
    }

    if (graphics == count)
    {
        fatal("the device has no graphics queue");
    }

    addFamily(graphics, std::max(config.graphicsQueues, 1u));

    for (uint32_t i = 0; i < count; ++i)
    {
        // Only families for computing or copying; video queues can copy too.
        constexpr VkQueueFlags plain = VK_QUEUE_COMPUTE_BIT | VK_QUEUE_TRANSFER_BIT | VK_QUEUE_SPARSE_BINDING_BIT |
                                       VK_QUEUE_PROTECTED_BIT;
        const VkQueueFlags     flags = families[i].queueFlags;

        if ((flags & ~plain) == 0 && (flags & (VK_QUEUE_COMPUTE_BIT | VK_QUEUE_TRANSFER_BIT)) != 0)
        {
            addFamily(i, 1);
        }
    }

    Features11 own;

    if (device11)
    {
        for (const FieldRow11& row : fieldRows11)
        {
            if (row.own != noField)
            {
                boolAt(&own, row.own) = boolAt(&features, row.feature);
            }
        }

        own.dynamicState.extendedDynamicState   = VK_TRUE;
        own.dynamicState2.extendedDynamicState2 = VK_TRUE;
    }

    chain(features, device11 ? &own : nullptr, [&](const char* extension) { return extensions.contains(extension); });

    if (config.extraFeatures != nullptr)
    {
        VkBaseOutStructure* last = reinterpret_cast<VkBaseOutStructure*>(&features.core);

        while (last->pNext != nullptr)
        {
            last = last->pNext;
        }

        last->pNext = static_cast<VkBaseOutStructure*>(config.extraFeatures);
    }

    std::vector<const char*> names;

    for (const std::string& name : extensions)
    {
        names.push_back(name.c_str());
    }

    const void* next = &features.core;

#if defined(__ANDROID__)
    VkLayerDeviceLink       link{.pfnNextGetInstanceProcAddr = headsetLayer.loader, .pfnNextGetDeviceProcAddr = headsetLayer.loadDevice};
    VkLayerDeviceCreateInfo linkInfo{.sType = VK_STRUCTURE_TYPE_LOADER_DEVICE_CREATE_INFO, .pNext = next, .function = VK_LAYER_LINK_INFO};
    linkInfo.u.pLayerInfo = &link;

    if (headsetLayer.ask != nullptr)
    {
        next = &linkInfo;
    }
#endif

    const VkDeviceCreateInfo info{.sType                   = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO,
                                  .pNext                   = next,
                                  .queueCreateInfoCount    = static_cast<uint32_t>(queueInfos.size()),
                                  .pQueueCreateInfos       = queueInfos.data(),
                                  .enabledExtensionCount   = static_cast<uint32_t>(names.size()),
                                  .ppEnabledExtensionNames = names.data()};

    PROBE_VK(config.maker.device ? config.maker.device(vkGetInstanceProcAddr, gpu, info, &device)
                                 : vkCreateDevice(gpu, &info, nullptr, &device));
    features.core.pNext = nullptr; // (what is chained there doesn't outlive this)

#define PROBE_GLOBAL(name)
#define PROBE_INSTANCE(name)
#define PROBE_DEVICE(name) name = load<PFN_##name>(#name, true);
#include "probe_functions.inc"
#undef PROBE_GLOBAL
#undef PROBE_INSTANCE
#undef PROBE_DEVICE

    for (Queue& queue : queues)
    {
        vkGetDeviceQueue(device, queue.family, queue.index, &queue.queue);

        const VkSemaphoreTypeCreateInfo type{.sType         = VK_STRUCTURE_TYPE_SEMAPHORE_TYPE_CREATE_INFO,
                                             .semaphoreType = VK_SEMAPHORE_TYPE_TIMELINE};
        const VkSemaphoreCreateInfo     semaphore{.sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO, .pNext = &type};
        PROBE_VK(vkCreateSemaphore(device, &semaphore, nullptr, &queue.timeline));
    }

    vkGetPhysicalDeviceMemoryProperties(gpu, &memoryProperties);
}

void Base::describe()
{
    // The properties, those of the extensions only where they are on.
    VkPhysicalDeviceProperties2 all{.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PROPERTIES_2};
    void**                      last = &all.pNext;

    const auto add = [&](auto& structure, VkStructureType type, const char* extension)
    {
        structure.sType = type;

        if (extension == nullptr ? !device11 : extensions.contains(extension))
        {
            *last = &structure;
            last  = &structure.pNext;
        }
    };

    add(properties11, VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_1_PROPERTIES, nullptr);
    add(properties12, VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_2_PROPERTIES, nullptr);
    add(properties13, VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_3_PROPERTIES, nullptr);
    add(densityMapProperties, VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FRAGMENT_DENSITY_MAP_PROPERTIES_EXT, extDensityMap);
    add(densityMap2Properties, VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FRAGMENT_DENSITY_MAP_2_PROPERTIES_EXT, extDensityMap2);
    add(densityMapOffsetProperties,
        VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FRAGMENT_DENSITY_MAP_OFFSET_PROPERTIES_QCOM,
        extDensityOffset);
    add(shadingRateProperties, VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FRAGMENT_SHADING_RATE_PROPERTIES_KHR, extShadingRate);

    // On a 1.1 device each structure from where it comes there, and then into the ones that hold them for the probes.
    VkPhysicalDeviceSubgroupProperties            subgroup{.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SUBGROUP_PROPERTIES};
    VkPhysicalDeviceMultiviewProperties           multiview{.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MULTIVIEW_PROPERTIES};
    VkPhysicalDeviceDriverPropertiesKHR           driver{};
    VkPhysicalDeviceDepthStencilResolveProperties depthResolve{};
    VkPhysicalDeviceDescriptorIndexingProperties  indexing{};

    if (device11)
    {
        multiview.pNext = &subgroup;
        *last           = &multiview;
        last            = &subgroup.pNext;
        add(driver, VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DRIVER_PROPERTIES, extDriver);
        add(depthResolve, VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DEPTH_STENCIL_RESOLVE_PROPERTIES, extDepthResolve);
        add(indexing, VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DESCRIPTOR_INDEXING_PROPERTIES, extIndexing);
    }

    vkGetPhysicalDeviceProperties2(gpu, &all);
    properties = all.properties;

    if (device11)
    {
        properties11.subgroupSize                = subgroup.subgroupSize;
        properties11.subgroupSupportedStages     = subgroup.supportedStages;
        properties11.subgroupSupportedOperations = subgroup.supportedOperations;
        properties11.maxMultiviewViewCount       = multiview.maxMultiviewViewCount;
        properties11.maxMultiviewInstanceIndex   = multiview.maxMultiviewInstanceIndex;
        properties12.driverID                    = driver.driverID;
        std::ranges::copy(driver.driverName, properties12.driverName);
        std::ranges::copy(driver.driverInfo, properties12.driverInfo);
        properties12.supportedDepthResolveModes   = depthResolve.supportedDepthResolveModes;
        properties12.supportedStencilResolveModes = depthResolve.supportedStencilResolveModes;
        properties12.independentResolveNone       = depthResolve.independentResolveNone;
        properties12.independentResolve           = depthResolve.independentResolve;

#define PROBE_SAME(field) properties12.field = indexing.field;
        PROBE_SAME(maxUpdateAfterBindDescriptorsInAllPools)
        PROBE_SAME(maxPerStageDescriptorUpdateAfterBindSamplers)
        PROBE_SAME(maxPerStageDescriptorUpdateAfterBindUniformBuffers)
        PROBE_SAME(maxPerStageDescriptorUpdateAfterBindStorageBuffers)
        PROBE_SAME(maxPerStageDescriptorUpdateAfterBindSampledImages)
        PROBE_SAME(maxPerStageDescriptorUpdateAfterBindStorageImages)
        PROBE_SAME(maxPerStageDescriptorUpdateAfterBindInputAttachments)
        PROBE_SAME(maxPerStageUpdateAfterBindResources)
        PROBE_SAME(maxDescriptorSetUpdateAfterBindSamplers)
        PROBE_SAME(maxDescriptorSetUpdateAfterBindUniformBuffers)
        PROBE_SAME(maxDescriptorSetUpdateAfterBindUniformBuffersDynamic)
        PROBE_SAME(maxDescriptorSetUpdateAfterBindStorageBuffers)
        PROBE_SAME(maxDescriptorSetUpdateAfterBindStorageBuffersDynamic)
        PROBE_SAME(maxDescriptorSetUpdateAfterBindSampledImages)
        PROBE_SAME(maxDescriptorSetUpdateAfterBindStorageImages)
        PROBE_SAME(maxDescriptorSetUpdateAfterBindInputAttachments)
#undef PROBE_SAME
    }

    // Which layers are in the way of a call.
    uint32_t                                    count = 0;
    std::vector<VkPhysicalDeviceToolProperties> tools;
    bool                                        canAsk = !device11 || toolQuery;

#if defined(__ANDROID__)
    canAsk    = canAsk || headsetLayer.ask != nullptr; // (the layer answers for itself)
    // (A layer in the package was named at the instance's creation, which fails without it. An Adreno 650 has no
    // VK_EXT_tooling_info to ask, and gave "isn't there" for a layer that was.)
    validated = headsetLayer.ask != nullptr || std::getenv("QVR_PROBE_LAYER_IN_PACKAGE") != nullptr;
#endif

    if (canAsk && vkGetPhysicalDeviceToolProperties != nullptr)
    {
        PROBE_VK(vkGetPhysicalDeviceToolProperties(gpu, &count, nullptr));
        tools.resize(count, {.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_TOOL_PROPERTIES});
        PROBE_VK(vkGetPhysicalDeviceToolProperties(gpu, &count, tools.data()));
    }

    std::vector<std::string> toolNames;

    for (const VkPhysicalDeviceToolProperties& tool : tools)
    {
        toolNames.push_back(std::string{tool.name} + " " + tool.version);
        validated = validated || (tool.purposes & VK_TOOL_PURPOSE_VALIDATION_BIT) != 0;
    }

    // run_probe.py sets this beside the layer's own variables: a run without the layer must not pass for a clean one.
    if (std::getenv("QVR_PROBE_VALIDATED") != nullptr && !(validated && debugMessages))
    {
        fatal("the validation layer was asked for and isn't there");
    }

    std::vector<std::string> layerSettings;

    for (const char* name : {"VK_LAYER_VALIDATE_SYNC",
                             "VK_LAYER_SYNCVAL_SHADER_ACCESSES_HEURISTIC",
                             "VK_LAYER_GPUAV_ENABLE",
                             "VK_LAYER_VALIDATE_BEST_PRACTICES"})
    {
        if (const char* const setting = std::getenv(name); setting != nullptr)
        {
            layerSettings.push_back(std::string{name} + "=" + setting);
        }
    }

    std::vector<std::string> memoryTypes;

    for (uint32_t i = 0; i < memoryProperties.memoryTypeCount; ++i)
    {
        const VkMemoryType& type = memoryProperties.memoryTypes[i];
        std::string         text = textOf("heap%u", type.heapIndex);

        for (const auto& [bit, name] :
             {std::pair{VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT, " device"},
              std::pair{VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT, " visible"},
              std::pair{VK_MEMORY_PROPERTY_HOST_COHERENT_BIT, " coherent"},
              std::pair{VK_MEMORY_PROPERTY_HOST_CACHED_BIT, " cached"},
              std::pair{VK_MEMORY_PROPERTY_LAZILY_ALLOCATED_BIT, " lazy"}})
        {
            text += (type.propertyFlags & bit) != 0 ? name : "";
        }

        memoryTypes.push_back(text);
    }

    std::vector<double> heaps;

    for (uint32_t i = 0; i < memoryProperties.memoryHeapCount; ++i)
    {
        heaps.push_back(static_cast<double>(memoryProperties.memoryHeaps[i].size) / (1024.0 * 1024.0));
    }

    std::vector<std::string> queueNames;

    for (const Queue& queue : queues)
    {
        queueNames.push_back(
            textOf("family %u:%s%s%s, %u timestamp bits",
                   queue.family,
                   (queue.flags & VK_QUEUE_GRAPHICS_BIT) != 0 ? " graphics" : "",
                   (queue.flags & VK_QUEUE_COMPUTE_BIT) != 0 ? " compute" : "",
                   (queue.flags & VK_QUEUE_TRANSFER_BIT) != 0 ? " transfer" : "",
                   queue.timestampBits));
    }

    const VkPhysicalDeviceLimits& limits = properties.limits;

    Line line{"device"};
    line.add("device", properties.deviceName)
        .add("platform", platformName())
        .add("type", deviceTypeName(properties.deviceType))
        .add("api", versionText(properties.apiVersion))
        .add("device11", device11)
        .add("hidden", hidden)
        .add("plain_functions", plain)
        .add("driver", std::string{properties12.driverName} + " " + properties12.driverInfo)
        .add("driver_version", properties.driverVersion)
        .add("validated", validated)
        .add("tools", toolNames)
        .add("layer_settings", layerSettings)
        .add("on", std::vector<std::string>{enabled.begin(), enabled.end()})
        .add("lacks", lacking)
        .add("left_out", leftOut)
        .add("queues", queueNames)
        .add("memory_types", memoryTypes)
        .add("heaps_mb", heaps)
        .add("sets", limits.maxBoundDescriptorSets)
        .add("push_bytes", limits.maxPushConstantsSize)
        .add("timestamp_ns", static_cast<double>(limits.timestampPeriod))
        .add("samples_colour", limits.framebufferColorSampleCounts)
        .add("samples_depth", limits.framebufferDepthSampleCounts)
        .add("uniform_range", limits.maxUniformBufferRange)
        .add("uniform_alignment", limits.minUniformBufferOffsetAlignment)
        .add("storage_range", limits.maxStorageBufferRange)
        .add("storage_alignment", limits.minStorageBufferOffsetAlignment)
        .add("granularity", limits.bufferImageGranularity)
        .add("atom", limits.nonCoherentAtomSize)
        .add("anisotropy", static_cast<double>(limits.maxSamplerAnisotropy))
        .add("image_2d", limits.maxImageDimension2D)
        .add("image_layers", limits.maxImageArrayLayers)
        .add("subgroup", properties11.subgroupSize)
        .add("views", properties11.maxMultiviewViewCount)
        .add("bindless_images", properties12.maxDescriptorSetUpdateAfterBindSampledImages)
        .add("bindless_samplers", properties12.maxDescriptorSetUpdateAfterBindSamplers)
        .add("depth_resolve_modes", properties12.supportedDepthResolveModes)
        .add("stencil_resolve_modes", properties12.supportedStencilResolveModes)
        .add("independent_resolve", properties12.independentResolve == VK_TRUE)
        .add("independent_resolve_none", properties12.independentResolveNone == VK_TRUE);

    if (extensions.contains(extDensityMap))
    {
        const auto& p = densityMapProperties;
        line.add("density_texel_min",
                 textOf("%ux%u", p.minFragmentDensityTexelSize.width, p.minFragmentDensityTexelSize.height))
            .add("density_texel_max",
                 textOf("%ux%u", p.maxFragmentDensityTexelSize.width, p.maxFragmentDensityTexelSize.height))
            .add("density_invocations", p.fragmentDensityInvocations == VK_TRUE);
    }

    if (extensions.contains(extDensityMap2))
    {
        const auto& p = densityMap2Properties;
        line.add("subsampled_loads", p.subsampledLoads == VK_TRUE)
            .add("subsampled_coarse_reconstruction", p.subsampledCoarseReconstructionEarlyAccess == VK_TRUE)
            .add("subsampled_layers", p.maxSubsampledArrayLayers)
            .add("subsampled_samplers", p.maxDescriptorSetSubsampledSamplers);
    }

    if (extensions.contains(extDensityOffset))
    {
        const auto& granularity = densityMapOffsetProperties.fragmentDensityOffsetGranularity;
        line.add("density_offset_granularity", textOf("%ux%u", granularity.width, granularity.height));
    }

    if (extensions.contains(extShadingRate))
    {
        const auto& p = shadingRateProperties;
        line.add("rate_texel_min",
                 textOf("%ux%u",
                        p.minFragmentShadingRateAttachmentTexelSize.width,
                        p.minFragmentShadingRateAttachmentTexelSize.height))
            .add("rate_texel_max",
                 textOf("%ux%u",
                        p.maxFragmentShadingRateAttachmentTexelSize.width,
                        p.maxFragmentShadingRateAttachmentTexelSize.height))
            .add("rate_layered", p.layeredShadingRateAttachments == VK_TRUE);
    }
}

bool Base::has(std::string_view featureOrExtension) const
{
    return enabled.contains(std::string{featureOrExtension});
}

void Base::sayDeviceLost()
{
    if (!has("deviceFault") || vkGetDeviceFaultInfoEXT == nullptr)
    {
        return;
    }

    VkDeviceFaultCountsEXT counts{.sType = VK_STRUCTURE_TYPE_DEVICE_FAULT_COUNTS_EXT};

    if (vkGetDeviceFaultInfoEXT(device, &counts, nullptr) < VK_SUCCESS)
    {
        return;
    }

    std::vector<VkDeviceFaultAddressInfoEXT> addresses(counts.addressInfoCount);
    std::vector<VkDeviceFaultVendorInfoEXT>  vendor(counts.vendorInfoCount);
    counts.vendorBinarySize = 0;

    VkDeviceFaultInfoEXT info{.sType         = VK_STRUCTURE_TYPE_DEVICE_FAULT_INFO_EXT,
                              .pAddressInfos = addresses.data(),
                              .pVendorInfos  = vendor.data()};

    if (vkGetDeviceFaultInfoEXT(device, &counts, &info) >= VK_SUCCESS)
    {
        Line line{"value"};
        line.add("name", "device lost").add("value", info.description).add("addresses", counts.addressInfoCount);

        if (!vendor.empty())
        {
            line.add("vendor", vendor[0].description);
        }
    }
}

void Base::atExit(std::function<void()> destroy)
{
    exits.push_back(std::move(destroy));
}

void Base::setName(VkObjectType type, uint64_t handle, const char* name) const
{
    if (debugMessages && name != nullptr)
    {
        const VkDebugUtilsObjectNameInfoEXT info{.sType        = VK_STRUCTURE_TYPE_DEBUG_UTILS_OBJECT_NAME_INFO_EXT,
                                                 .objectType   = type,
                                                 .objectHandle = handle,
                                                 .pObjectName  = name};
        PROBE_VK(vkSetDebugUtilsObjectNameEXT(device, &info));
    }
}

void Base::destroyAll()
{
    PROBE_VK(vkDeviceWaitIdle(device));

    for (std::vector<std::function<void()>>* list : {&exits, &ownExits})
    {
        while (!list->empty())
        {
            list->back()();
            list->pop_back();
        }
    }

    for (const auto& [of, record] : framebuffers)
    {
        vkDestroyFramebuffer(device, record.framebuffer, nullptr);
    }

    for (const auto& [of, pass] : passes)
    {
        vkDestroyRenderPass(device, pass, nullptr);
    }

    for (const auto& [name, module] : shaders)
    {
        vkDestroyShaderModule(device, module, nullptr);
    }

    for (const auto& [image, record] : images)
    {
        for (const VkImageView view : record.views)
        {
            vkDestroyImageView(device, view, nullptr);
        }

        if (!record.adopted)
        {
            vkDestroyImage(device, image, nullptr);
        }
    }

    for (const auto& [buffer, memory] : buffers)
    {
        vkDestroyBuffer(device, buffer, nullptr);
    }

    for (const std::unique_ptr<Block>& block : blocks)
    {
        vkFreeMemory(device, block->memory, nullptr);
    }

    for (const std::unique_ptr<Commands>& entry : commands)
    {
        vkDestroyCommandPool(device, entry->pool, nullptr);
    }

    for (const Queue& queue : queues)
    {
        vkDestroySemaphore(device, queue.timeline, nullptr);
    }

    vkDestroyDevice(device, nullptr);

    if (messenger != VK_NULL_HANDLE)
    {
        vkDestroyDebugUtilsMessengerEXT(instance, messenger, nullptr);
    }

    vkDestroyInstance(instance, nullptr);
}

int Base::finish()
{
    for (const auto& [name, text] : arguments)
    {
        if (!askedFor.contains(name))
        {
            check("known arguments", false, "nobody asked for --%s", name.c_str());
        }
    }

    destroyAll();
    finished = true;
    printEnd(nullptr);

    const std::lock_guard lock{report.messageMutex};
    const bool errors = std::ranges::any_of(report.messages, [](const auto& entry) { return entry.second.error; });
    return report.failed == 0 && !errors ? 0 : 1;
}


////////////////////////////////////////////////////////////
// Memory.

uint32_t Base::memoryType(uint32_t allowed, VkMemoryPropertyFlags must, VkMemoryPropertyFlags wish) const
{
    int best      = -1;
    int bestScore = -1;

    for (uint32_t i = 0; i < memoryProperties.memoryTypeCount; ++i)
    {
        const VkMemoryPropertyFlags flags = memoryProperties.memoryTypes[i].propertyFlags;

        if ((allowed >> i & 1) == 0 || (flags & must) != must)
        {
            continue;
        }

        // The wishes first; among equals the one with the fewest other properties. Lazy memory only when it is asked for.
        const bool lazy  = (flags & ~(must | wish) & VK_MEMORY_PROPERTY_LAZILY_ALLOCATED_BIT) != 0;
        const int  score = lazy ? 0 : 1 + std::popcount(flags & wish) * 32 + 16 - std::popcount(flags & ~(must | wish));

        if (score > bestScore)
        {
            best      = static_cast<int>(i);
            bestScore = score;
        }
    }

    if (best < 0)
    {
        fatal("no memory type of 0x%x has the properties 0x%x", allowed, must);
    }

    return static_cast<uint32_t>(best);
}

Memory Base::allocateFrom(const VkMemoryRequirements& needs, uint32_t type, bool linear, bool alone, VkImage dedicated)
{
    constexpr VkDeviceSize blockSize = VkDeviceSize{64} * 1024 * 1024;
    const std::lock_guard  lock{mutex};

    Block*       block = nullptr;
    VkDeviceSize at    = 0;
    alone              = alone || needs.size > blockSize / 4;

    for (const std::unique_ptr<Block>& candidate : blocks)
    {
        const VkDeviceSize aligned = (candidate->used + needs.alignment - 1) / needs.alignment * needs.alignment;

        if (!alone && !candidate->alone && candidate->type == type && candidate->linear == linear &&
            aligned + needs.size <= candidate->size)
        {
            block = candidate.get();
            at    = aligned;
            break;
        }
    }

    if (block == nullptr)
    {
        auto fresh    = std::make_unique<Block>();
        fresh->size   = alone ? needs.size : blockSize;
        fresh->type   = type;
        fresh->linear = linear;
        fresh->alone  = alone;

        const VkMemoryDedicatedAllocateInfo dedicate{.sType = VK_STRUCTURE_TYPE_MEMORY_DEDICATED_ALLOCATE_INFO,
                                                     .image = dedicated};
        const VkMemoryAllocateFlagsInfo flags{.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_FLAGS_INFO,
                                              .pNext = dedicated != VK_NULL_HANDLE ? &dedicate : nullptr,
                                              .flags = linear && has("bufferDeviceAddress")
                                                           ? VkMemoryAllocateFlags{VK_MEMORY_ALLOCATE_DEVICE_ADDRESS_BIT}
                                                           : VkMemoryAllocateFlags{0}};
        const VkMemoryAllocateInfo info{.sType           = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO,
                                        .pNext           = &flags,
                                        .allocationSize  = fresh->size,
                                        .memoryTypeIndex = type};
        PROBE_VK(vkAllocateMemory(device, &info, nullptr, &fresh->memory));

        if (linear && (memoryProperties.memoryTypes[type].propertyFlags & VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT) != 0)
        {
            void* mapped = nullptr;
            PROBE_VK(vkMapMemory(device, fresh->memory, 0, VK_WHOLE_SIZE, 0, &mapped));
            fresh->mapped = static_cast<std::byte*>(mapped);
        }

        block = fresh.get();
        blocks.push_back(std::move(fresh));
    }

    block->used = at + needs.size;
    ++block->live;
    return {.memory = block->memory,
            .offset = at,
            .size   = needs.size,
            .mapped = block->mapped == nullptr ? nullptr : block->mapped + at,
            .type   = type};
}

Memory Base::allocate(const VkMemoryRequirements& needs, VkMemoryPropertyFlags must, VkMemoryPropertyFlags wish, bool linear)
{
    return allocateFrom(needs, memoryType(needs.memoryTypeBits, must, wish), linear, false, VK_NULL_HANDLE);
}

void Base::free(const Memory& memory)
{
    const std::lock_guard lock{mutex};

    for (size_t i = 0; i < blocks.size(); ++i)
    {
        Block& block = *blocks[i];

        if (block.memory != memory.memory)
        {
            continue;
        }

        if (--block.live == 0)
        {
            block.used = 0;

            if (block.alone)
            {
                vkFreeMemory(device, block.memory, nullptr);
                blocks.erase(blocks.begin() + static_cast<std::ptrdiff_t>(i));
            }
        }

        return;
    }
}

VkDeviceSize Base::allocated() const
{
    const std::lock_guard lock{mutex};
    VkDeviceSize          sum = 0;

    for (const std::unique_ptr<Block>& block : blocks)
    {
        sum += block->size;
    }

    return sum;
}

VkDeviceSize Base::committed(const Image& image) const
{
    if (!image.lazy)
    {
        return image.memory.size;
    }

    VkDeviceSize bytes = 0;
    vkGetDeviceMemoryCommitment(device, image.memory.memory, &bytes);
    return bytes;
}

namespace
{
/// What vkCreateImage gets. The format list has to outlive it.
struct ImageInfo
{
    std::vector<VkFormat>       formats;
    VkImageFormatListCreateInfo list{};
    VkImageCreateInfo           info{};
};

void fillImageInfo(ImageInfo& out, const ImageDesc& desc)
{
    out.formats = desc.viewFormats;
    out.formats.push_back(desc.format);
    out.list = {.sType           = VK_STRUCTURE_TYPE_IMAGE_FORMAT_LIST_CREATE_INFO,
                .pNext           = desc.next,
                .viewFormatCount = static_cast<uint32_t>(out.formats.size()),
                .pViewFormats    = out.formats.data()};

    const bool mutableFormat = !desc.viewFormats.empty();

    out.info = {.sType       = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO,
                .pNext       = mutableFormat ? &out.list : desc.next,
                .flags       = desc.flags | (desc.cube ? VkFlags{VK_IMAGE_CREATE_CUBE_COMPATIBLE_BIT} : VkFlags{0}) |
                               (mutableFormat ? VkFlags{VK_IMAGE_CREATE_MUTABLE_FORMAT_BIT} : VkFlags{0}),
                .imageType   = desc.depth > 1 ? VK_IMAGE_TYPE_3D : VK_IMAGE_TYPE_2D,
                .format      = desc.format,
                .extent      = {desc.width, desc.height, desc.depth},
                .mipLevels   = desc.mips,
                .arrayLayers = desc.layers,
                .samples     = static_cast<VkSampleCountFlagBits>(desc.samples),
                .tiling      = desc.tiling,
                .usage = desc.usage | (desc.transient ? VkFlags{VK_IMAGE_USAGE_TRANSIENT_ATTACHMENT_BIT} : VkFlags{0})};
}

[[nodiscard]] VkImageViewType viewTypeOf(const ImageDesc& desc)
{
    if (desc.depth > 1)
    {
        return VK_IMAGE_VIEW_TYPE_3D;
    }

    if (desc.cube)
    {
        return desc.layers > 6 ? VK_IMAGE_VIEW_TYPE_CUBE_ARRAY : VK_IMAGE_VIEW_TYPE_CUBE;
    }

    return desc.layers > 1 || desc.array ? VK_IMAGE_VIEW_TYPE_2D_ARRAY : VK_IMAGE_VIEW_TYPE_2D;
}
} // namespace

bool Base::canMake(const ImageDesc& desc) const
{
    ImageInfo built;
    fillImageInfo(built, desc);

    VkImageFormatProperties limits{};
    const VkResult          result = vkGetPhysicalDeviceImageFormatProperties(gpu,
                                                                              built.info.format,
                                                                              built.info.imageType,
                                                                              built.info.tiling,
                                                                              built.info.usage,
                                                                              built.info.flags,
                                                                              &limits);

    return result == VK_SUCCESS && (limits.sampleCounts & desc.samples) != 0 && desc.layers <= limits.maxArrayLayers &&
           desc.mips <= limits.maxMipLevels && desc.width <= limits.maxExtent.width &&
           desc.height <= limits.maxExtent.height && desc.depth <= limits.maxExtent.depth;
}

Image Base::makeImage(const ImageDesc& desc)
{
    if (!canMake(desc))
    {
        fatal("the device can't make the image %s: %s, %ux%ux%u, %u layers, %u mips, %u samples, usage 0x%x",
              desc.name != nullptr ? desc.name : "",
              formatName(desc.format),
              desc.width,
              desc.height,
              desc.depth,
              desc.layers,
              desc.mips,
              desc.samples,
              desc.usage);
    }

    ImageInfo built;
    fillImageInfo(built, desc);

    Image image;
    image.desc = desc;
    PROBE_VK(vkCreateImage(device, &built.info, nullptr, &image.image));
    setName(VK_OBJECT_TYPE_IMAGE, reinterpret_cast<uint64_t>(image.image), desc.name);

    VkMemoryDedicatedRequirements        dedicated{.sType = VK_STRUCTURE_TYPE_MEMORY_DEDICATED_REQUIREMENTS};
    VkMemoryRequirements2                needs{.sType = VK_STRUCTURE_TYPE_MEMORY_REQUIREMENTS_2, .pNext = &dedicated};
    const VkImageMemoryRequirementsInfo2 ask{.sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_REQUIREMENTS_INFO_2,
                                             .image = image.image};
    vkGetImageMemoryRequirements2(device, &ask, &needs);

    const bool wantsOwn = dedicated.prefersDedicatedAllocation == VK_TRUE || dedicated.requiresDedicatedAllocation == VK_TRUE;
    const bool                  linear = desc.tiling == VK_IMAGE_TILING_LINEAR;
    const VkMemoryPropertyFlags wish   = desc.transient ? VkFlags{VK_MEMORY_PROPERTY_LAZILY_ALLOCATED_BIT} : VkFlags{0};
    const uint32_t type = memoryType(needs.memoryRequirements.memoryTypeBits, VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT, wish);

    image.lazy = (memoryProperties.memoryTypes[type].propertyFlags & VK_MEMORY_PROPERTY_LAZILY_ALLOCATED_BIT) != 0;
    image.memory = allocateFrom(needs.memoryRequirements, type, linear, wantsOwn || image.lazy, wantsOwn ? image.image : VK_NULL_HANDLE);
    PROBE_VK(vkBindImageMemory(device, image.image, image.memory.memory, image.memory.offset));

    image.viewType = viewTypeOf(desc);

    {
        const std::lock_guard lock{mutex};
        images[image.image].memory = image.memory;
    }

    // Images that are only copied can't have a view.
    if ((built.info.usage & ~(copySource | copyTarget | VkFlags{VK_IMAGE_USAGE_HOST_TRANSFER_BIT_EXT})) != 0)
    {
        image.view = makeView(image, {});
    }

    return image;
}

Image Base::adopt(VkImage theirs, const ImageDesc& desc)
{
    Image image;
    image.image    = theirs;
    image.desc     = desc;
    image.viewType = viewTypeOf(desc);

    {
        const std::lock_guard lock{mutex};
        images[theirs].adopted = true;
    }

    image.view = makeView(image, {});
    return image;
}

VkImageView Base::makeView(const Image& image, const ViewDesc& desc)
{
    VkImageViewType type = image.viewType;

    if (desc.type.has_value())
    {
        type = *desc.type;
    }
    else if (desc.layers == 1 && type != VK_IMAGE_VIEW_TYPE_3D)
    {
        type = VK_IMAGE_VIEW_TYPE_2D;
    }

    const VkImageViewCreateInfo
        info{.sType            = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO,
             .pNext            = desc.next,
             .image            = image.image,
             .viewType         = type,
             .format           = desc.format == VK_FORMAT_UNDEFINED ? image.desc.format : desc.format,
             .subresourceRange = {.aspectMask = desc.aspect == 0 ? formatInfo(image.desc.format).aspects : desc.aspect,
                                  .baseMipLevel   = desc.baseMip,
                                  .levelCount     = desc.mips,
                                  .baseArrayLayer = desc.baseLayer,
                                  .layerCount     = desc.layers}};

    VkImageView view = VK_NULL_HANDLE;
    PROBE_VK(vkCreateImageView(device, &info, nullptr, &view));

    const std::lock_guard lock{mutex};
    images[image.image].views.push_back(view);
    views[view] = {.image = image.image, .format = info.format, .samples = image.desc.samples};
    return view;
}

Buffer Base::makeBuffer(VkDeviceSize size, VkBufferUsageFlags usage, Mem where, const char* name)
{
    const bool addresses = has("bufferDeviceAddress");

    const VkBufferCreateInfo info{.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO,
                                  .size  = size,
                                  .usage = usage |
                                           (addresses ? VkFlags{VK_BUFFER_USAGE_SHADER_DEVICE_ADDRESS_BIT} : VkFlags{0}) |
                                           // (write() and read() copy)
                                           VK_BUFFER_USAGE_TRANSFER_SRC_BIT | VK_BUFFER_USAGE_TRANSFER_DST_BIT};

    Buffer buffer;
    buffer.size = size;
    PROBE_VK(vkCreateBuffer(device, &info, nullptr, &buffer.buffer));
    setName(VK_OBJECT_TYPE_BUFFER, reinterpret_cast<uint64_t>(buffer.buffer), name);

    VkMemoryRequirements needs;
    vkGetBufferMemoryRequirements(device, buffer.buffer, &needs);

    constexpr VkMemoryPropertyFlags local    = VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT;
    constexpr VkMemoryPropertyFlags visible  = VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT;
    constexpr VkMemoryPropertyFlags coherent = visible | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

    switch (where)
    {
        case Mem::gpu:
            buffer.memory = allocate(needs, local, 0, true);
            break;
        case Mem::upload:
            buffer.memory = allocate(needs, coherent, local, true);
            break;
        case Mem::staging:
            buffer.memory = allocate(needs, coherent, 0, true);
            break;
        case Mem::readback:
            buffer.memory = allocate(needs, coherent, VK_MEMORY_PROPERTY_HOST_CACHED_BIT, true);
            break;
    }

    buffer.mapped = where == Mem::gpu ? nullptr : buffer.memory.mapped;
    PROBE_VK(vkBindBufferMemory(device, buffer.buffer, buffer.memory.memory, buffer.memory.offset));

    if (addresses)
    {
        const VkBufferDeviceAddressInfo ask{.sType = VK_STRUCTURE_TYPE_BUFFER_DEVICE_ADDRESS_INFO, .buffer = buffer.buffer};
        buffer.address = vkGetBufferDeviceAddress(device, &ask);
    }

    const std::lock_guard lock{mutex};
    buffers[buffer.buffer] = buffer.memory;
    return buffer;
}

void Base::destroy(Image& image)
{
    const std::lock_guard lock{mutex};
    const auto            found = images.find(image.image);

    if (found == images.end())
    {
        fatal("destroy: not an image of the base, or destroyed before");
    }

    for (const VkImageView view : found->second.views)
    {
        // (A later view may get the same handle.)
        for (auto at = framebuffers.begin(); at != framebuffers.end();)
        {
            if (std::ranges::find(at->second.views, view) == at->second.views.end())
            {
                ++at;
                continue;
            }

            vkDestroyFramebuffer(device, at->second.framebuffer, nullptr);
            at = framebuffers.erase(at);
        }

        views.erase(view);
        vkDestroyImageView(device, view, nullptr);
    }

    if (!found->second.adopted)
    {
        vkDestroyImage(device, image.image, nullptr);
        free(found->second.memory);
    }

    images.erase(found);
    image = {};
}

void Base::destroy(Buffer& buffer)
{
    const std::lock_guard lock{mutex};
    const auto            found = buffers.find(buffer.buffer);

    if (found == buffers.end())
    {
        fatal("destroy: not a buffer of the base, or destroyed before");
    }

    vkDestroyBuffer(device, buffer.buffer, nullptr);
    free(found->second);
    buffers.erase(found);
    buffer = {};
}


////////////////////////////////////////////////////////////
// Commands.

VkCommandBuffer Base::begin(uint32_t queue)
{
    const std::lock_guard lock{mutex};

    uint64_t done = 0;
    PROBE_VK(vkGetSemaphoreCounterValue(device, queues.at(queue).timeline, &done));

    Commands* entry = nullptr;

    for (const std::unique_ptr<Commands>& candidate : commands)
    {
        if (candidate->queue == queue && !candidate->recording && candidate->value <= done)
        {
            entry = candidate.get();
            break;
        }
    }

    if (entry == nullptr)
    {
        entry        = commands.emplace_back(std::make_unique<Commands>()).get();
        entry->queue = queue;

        const VkCommandPoolCreateInfo pool{.sType            = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO,
                                           .flags            = VK_COMMAND_POOL_CREATE_TRANSIENT_BIT,
                                           .queueFamilyIndex = queues[queue].family};
        PROBE_VK(vkCreateCommandPool(device, &pool, nullptr, &entry->pool));

        const VkCommandBufferAllocateInfo buffer{.sType              = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO,
                                                 .commandPool        = entry->pool,
                                                 .level              = VK_COMMAND_BUFFER_LEVEL_PRIMARY,
                                                 .commandBufferCount = 1};
        PROBE_VK(vkAllocateCommandBuffers(device, &buffer, &entry->buffer));
    }
    else
    {
        PROBE_VK(vkResetCommandPool(device, entry->pool, 0));
    }

    entry->recording = true;

    const VkCommandBufferBeginInfo info{.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO,
                                        .flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT};
    PROBE_VK(vkBeginCommandBuffer(entry->buffer, &info));
    return entry->buffer;
}

uint64_t Base::submit(VkCommandBuffer                           cmd,
                      const std::vector<VkSemaphoreSubmitInfo>& waits,
                      const std::vector<VkSemaphoreSubmitInfo>& signals)
{
    PROBE_VK(vkEndCommandBuffer(cmd));

    const std::lock_guard lock{mutex};
    const auto found = std::ranges::find_if(commands, [&](const auto& entry) { return entry->buffer == cmd; });

    if (found == commands.end())
    {
        fatal("submit: begin() never gave this command buffer");
    }

    Commands&             entry = **found;
    Queue&                queue = queues[entry.queue];
    const std::lock_guard queueLock{queue.mutex};

    entry.recording = false;
    entry.value     = ++queue.submitted;

    std::vector<VkSemaphoreSubmitInfo> all = signals;
    all.push_back({.sType     = VK_STRUCTURE_TYPE_SEMAPHORE_SUBMIT_INFO,
                   .semaphore = queue.timeline,
                   .value     = entry.value,
                   .stageMask = VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT});

    const VkCommandBufferSubmitInfo buffer{.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_SUBMIT_INFO, .commandBuffer = cmd};
    const VkSubmitInfo2             info{.sType                    = VK_STRUCTURE_TYPE_SUBMIT_INFO_2,
                                         .waitSemaphoreInfoCount   = static_cast<uint32_t>(waits.size()),
                                         .pWaitSemaphoreInfos      = waits.data(),
                                         .commandBufferInfoCount   = 1,
                                         .pCommandBufferInfos      = &buffer,
                                         .signalSemaphoreInfoCount = static_cast<uint32_t>(all.size()),
                                         .pSignalSemaphoreInfos    = all.data()};
    PROBE_VK(vkQueueSubmit2(queue.queue, 1, &info, VK_NULL_HANDLE));
    return entry.value;
}

void Base::wait(uint64_t submission, uint32_t queue)
{
    constexpr uint64_t        patience = 20'000'000'000;
    const VkSemaphoreWaitInfo info{.sType          = VK_STRUCTURE_TYPE_SEMAPHORE_WAIT_INFO,
                                   .semaphoreCount = 1,
                                   .pSemaphores    = &queues.at(queue).timeline,
                                   .pValues        = &submission};
    const VkResult            result = vkWaitSemaphores(device, &info, patience);

    if (result == VK_TIMEOUT)
    {
        fatal("the GPU has not finished submission %llu after 20 s", static_cast<unsigned long long>(submission));
    }

    PROBE_VK(result);
}

void Base::run(const std::function<void(VkCommandBuffer)>& record, uint32_t queue)
{
    const VkCommandBuffer cmd = begin(queue);
    record(cmd);
    wait(submit(cmd), queue);
}

void Base::barrier(VkCommandBuffer cmd, const Image& image, Use from, Use to) const
{
    const VkImageMemoryBarrier2
                           one{.sType               = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER_2,
                               .srcStageMask        = from.stage,
                               .srcAccessMask       = from.access,
                               .dstStageMask        = to.stage,
                               .dstAccessMask       = to.access,
                               .oldLayout           = from.layout,
                               .newLayout           = to.layout,
                               .srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED,
                               .dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED,
                               .image               = image.image,
                               .subresourceRange    = {.aspectMask = formatInfo(image.desc.format).aspects,
                                                       .levelCount = VK_REMAINING_MIP_LEVELS,
                                                       .layerCount = VK_REMAINING_ARRAY_LAYERS}};
    const VkDependencyInfo info{.sType                   = VK_STRUCTURE_TYPE_DEPENDENCY_INFO,
                                .imageMemoryBarrierCount = 1,
                                .pImageMemoryBarriers    = &one};
    vkCmdPipelineBarrier2(cmd, &info);
}

void Base::barrier(VkCommandBuffer cmd, Use from, Use to) const
{
    const VkMemoryBarrier2 one{.sType         = VK_STRUCTURE_TYPE_MEMORY_BARRIER_2,
                               .srcStageMask  = from.stage,
                               .srcAccessMask = from.access,
                               .dstStageMask  = to.stage,
                               .dstAccessMask = to.access};
    const VkDependencyInfo info{.sType = VK_STRUCTURE_TYPE_DEPENDENCY_INFO, .memoryBarrierCount = 1, .pMemoryBarriers = &one};
    vkCmdPipelineBarrier2(cmd, &info);
}


////////////////////////////////////////////////////////////
// Data in and out.

void Base::write(const Buffer& buffer, const void* data, VkDeviceSize bytes, VkDeviceSize offset)
{
    if (offset + bytes > buffer.size)
    {
        fatal("write: %llu bytes at %llu in a buffer of %llu",
              static_cast<unsigned long long>(bytes),
              static_cast<unsigned long long>(offset),
              static_cast<unsigned long long>(buffer.size));
    }

    if (buffer.mapped != nullptr)
    {
        std::memcpy(static_cast<std::byte*>(buffer.mapped) + offset, data, bytes);
        return;
    }

    Buffer staging = makeBuffer(bytes, 0, Mem::staging, "staging");
    std::memcpy(staging.mapped, data, bytes);

    run([&](VkCommandBuffer cmd)
    {
        const VkBufferCopy region{.dstOffset = offset, .size = bytes};
        barrier(cmd, use::anything, use::copyTo);
        vkCmdCopyBuffer(cmd, staging.buffer, buffer.buffer, 1, &region);
        barrier(cmd, use::copyTo, use::anything);
    });

    destroy(staging);
}

std::vector<uint8_t> Base::read(const Buffer& buffer, VkDeviceSize bytes, VkDeviceSize offset)
{
    bytes = bytes == VK_WHOLE_SIZE ? buffer.size - offset : bytes;

    if (offset + bytes > buffer.size)
    {
        fatal("read: outside the buffer");
    }

    std::vector<uint8_t> data(bytes);

    if (buffer.mapped != nullptr)
    {
        run([&](VkCommandBuffer cmd) { barrier(cmd, use::anything, use::host); });
        std::memcpy(data.data(), static_cast<const std::byte*>(buffer.mapped) + offset, bytes);
        return data;
    }

    Buffer copy = makeBuffer(bytes, 0, Mem::readback, "readback");

    run([&](VkCommandBuffer cmd)
    {
        const VkBufferCopy region{.srcOffset = offset, .size = bytes};
        barrier(cmd, use::anything, use::copyFrom);
        vkCmdCopyBuffer(cmd, buffer.buffer, copy.buffer, 1, &region);
        barrier(cmd, use::copyTo, use::host);
    });

    std::memcpy(data.data(), copy.mapped, bytes);
    destroy(copy);
    return data;
}

namespace
{
/// The format in which a copy sees one aspect of an image.
[[nodiscard]] VkFormat aspectFormat(VkFormat format, VkImageAspectFlags aspect)
{
    if (aspect == VK_IMAGE_ASPECT_STENCIL_BIT)
    {
        return VK_FORMAT_S8_UINT;
    }

    switch (format)
    {
        case VK_FORMAT_D16_UNORM_S8_UINT:
            return VK_FORMAT_D16_UNORM;
        case VK_FORMAT_D24_UNORM_S8_UINT:
            return VK_FORMAT_X8_D24_UNORM_PACK32;
        case VK_FORMAT_D32_SFLOAT_S8_UINT:
            return VK_FORMAT_D32_SFLOAT;
        default:
            return format;
    }
}

/// A region with its sizes and its aspect filled in, and what it takes in a buffer.
struct Copy
{
    VkBufferImageCopy region{};
    VkFormat          format = VK_FORMAT_UNDEFINED;
    uint32_t          width  = 0;
    uint32_t          height = 0;
    uint32_t          bytes  = 0; // of a texel or block
    size_t            size   = 0;
};

[[nodiscard]] Copy copyOf(const Image& image, const Region& region)
{
    const VkImageAspectFlags all    = formatInfo(image.desc.format).aspects;
    const VkImageAspectFlags aspect = region.aspect != 0                       ? region.aspect
                                      : (all & VK_IMAGE_ASPECT_DEPTH_BIT) != 0 ? VkFlags{VK_IMAGE_ASPECT_DEPTH_BIT}
                                                                               : all;

    Copy copy;
    copy.format = aspectFormat(image.desc.format, aspect);
    copy.width  = region.width != 0 ? region.width : std::max(image.desc.width >> region.mip, 1u) - region.x;
    copy.height = region.height != 0 ? region.height : std::max(image.desc.height >> region.mip, 1u) - region.y;

    const FormatInfo info = formatInfo(copy.format);
    copy.bytes            = info.bytes;
    copy.size             = static_cast<size_t>((copy.width + info.block - 1) / info.block) *
                            ((copy.height + info.block - 1) / info.block) * info.bytes;
    copy.region =
        {.imageSubresource = {.aspectMask = aspect, .mipLevel = region.mip, .baseArrayLayer = region.layer, .layerCount = 1},
         .imageOffset = {static_cast<int32_t>(region.x), static_cast<int32_t>(region.y), static_cast<int32_t>(region.z)},
         .imageExtent = {copy.width, copy.height, 1}};
    return copy;
}
} // namespace

void Base::writeImage(const Image& image, const void* data, size_t bytes, Use from, Use to, const Region& region)
{
    const Copy copy = copyOf(image, region);

    if (bytes != copy.size)
    {
        fatal("writeImage: %zu bytes given, the region takes %zu", bytes, copy.size);
    }

    Buffer staging = makeBuffer(bytes, 0, Mem::staging, "staging");
    std::memcpy(staging.mapped, data, bytes);

    run([&](VkCommandBuffer cmd)
    {
        barrier(cmd, image, from, use::copyTo);
        vkCmdCopyBufferToImage(cmd, staging.buffer, image.image, use::copyTo.layout, 1, &copy.region);
        barrier(cmd, image, use::copyTo, to);
    });

    destroy(staging);
}

Pixels Base::readImage(const Image& image, Use now, const Region& region)
{
    if (image.desc.samples != 1 || image.desc.transient || now.layout == VK_IMAGE_LAYOUT_UNDEFINED)
    {
        fatal("readImage: a multisampled image has to be resolved first, a transient or undefined one has no content");
    }

    const Copy copy   = copyOf(image, region);
    Buffer     buffer = makeBuffer(copy.size, 0, Mem::readback, "readback");

    run([&](VkCommandBuffer cmd)
    {
        barrier(cmd, image, now, use::copyFrom);
        vkCmdCopyImageToBuffer(cmd, image.image, use::copyFrom.layout, buffer.buffer, 1, &copy.region);
        barrier(cmd, image, use::copyFrom, now);
        barrier(cmd, use::copyTo, use::host);
    });

    Pixels pixels{.width = copy.width, .height = copy.height, .format = copy.format, .bytes = copy.bytes};
    pixels.data.resize(copy.size);
    std::memcpy(pixels.data.data(), buffer.mapped, copy.size);
    destroy(buffer);
    return pixels;
}


////////////////////////////////////////////////////////////
// Formats and pixels.

FormatInfo formatInfo(VkFormat format)
{
    constexpr VkImageAspectFlags colour  = VK_IMAGE_ASPECT_COLOR_BIT;
    constexpr VkImageAspectFlags depth   = VK_IMAGE_ASPECT_DEPTH_BIT;
    constexpr VkImageAspectFlags stencil = VK_IMAGE_ASPECT_STENCIL_BIT;

    switch (format)
    {
        case VK_FORMAT_R8_UNORM:
        case VK_FORMAT_R8_UINT:
        case VK_FORMAT_R8_SRGB:
            return {1, 1, colour};
        case VK_FORMAT_R8G8_UNORM:
        case VK_FORMAT_R8G8_SNORM:
        case VK_FORMAT_R8G8_UINT:
        case VK_FORMAT_R16_UNORM:
        case VK_FORMAT_R16_UINT:
        case VK_FORMAT_R16_SFLOAT:
        case VK_FORMAT_R5G6B5_UNORM_PACK16:
            return {2, 1, colour};
        case VK_FORMAT_R8G8B8_UNORM:
        case VK_FORMAT_R8G8B8_SRGB:
            return {3, 1, colour};
        case VK_FORMAT_R8G8B8A8_UNORM:
        case VK_FORMAT_R8G8B8A8_SNORM:
        case VK_FORMAT_R8G8B8A8_UINT:
        case VK_FORMAT_R8G8B8A8_SRGB:
        case VK_FORMAT_B8G8R8A8_UNORM:
        case VK_FORMAT_B8G8R8A8_SRGB:
        case VK_FORMAT_A2B10G10R10_UNORM_PACK32:
        case VK_FORMAT_A2R10G10B10_UNORM_PACK32:
        case VK_FORMAT_B10G11R11_UFLOAT_PACK32:
        case VK_FORMAT_E5B9G9R9_UFLOAT_PACK32:
        case VK_FORMAT_R16G16_UNORM:
        case VK_FORMAT_R16G16_UINT:
        case VK_FORMAT_R16G16_SFLOAT:
        case VK_FORMAT_R32_UINT:
        case VK_FORMAT_R32_SINT:
        case VK_FORMAT_R32_SFLOAT:
            return {4, 1, colour};
        case VK_FORMAT_R16G16B16A16_UNORM:
        case VK_FORMAT_R16G16B16A16_UINT:
        case VK_FORMAT_R16G16B16A16_SINT:
        case VK_FORMAT_R16G16B16A16_SFLOAT:
        case VK_FORMAT_R32G32_UINT:
        case VK_FORMAT_R32G32_SFLOAT:
            return {8, 1, colour};
        case VK_FORMAT_R32G32B32A32_UINT:
        case VK_FORMAT_R32G32B32A32_SINT:
        case VK_FORMAT_R32G32B32A32_SFLOAT:
            return {16, 1, colour};
        case VK_FORMAT_BC1_RGB_UNORM_BLOCK:
        case VK_FORMAT_BC1_RGB_SRGB_BLOCK:
        case VK_FORMAT_BC1_RGBA_UNORM_BLOCK:
        case VK_FORMAT_BC1_RGBA_SRGB_BLOCK:
        case VK_FORMAT_BC4_UNORM_BLOCK:
        case VK_FORMAT_ETC2_R8G8B8_UNORM_BLOCK:
        case VK_FORMAT_ETC2_R8G8B8_SRGB_BLOCK:
            return {8, 4, colour};
        case VK_FORMAT_BC3_UNORM_BLOCK:
        case VK_FORMAT_BC3_SRGB_BLOCK:
        case VK_FORMAT_BC5_UNORM_BLOCK:
        case VK_FORMAT_BC6H_UFLOAT_BLOCK:
        case VK_FORMAT_BC7_UNORM_BLOCK:
        case VK_FORMAT_BC7_SRGB_BLOCK:
        case VK_FORMAT_ASTC_4x4_UNORM_BLOCK:
        case VK_FORMAT_ASTC_4x4_SRGB_BLOCK:
            return {16, 4, colour};
        case VK_FORMAT_D16_UNORM:
            return {2, 1, depth};
        case VK_FORMAT_X8_D24_UNORM_PACK32:
        case VK_FORMAT_D32_SFLOAT:
            return {4, 1, depth};
        case VK_FORMAT_S8_UINT:
            return {1, 1, stencil};
        case VK_FORMAT_D16_UNORM_S8_UINT: // (the bytes: the depth aspect's)
            return {2, 1, depth | stencil};
        case VK_FORMAT_D24_UNORM_S8_UINT:
        case VK_FORMAT_D32_SFLOAT_S8_UINT:
            return {4, 1, depth | stencil};
        default:
            fatal("formatInfo: %s is not in the base's list, add it", formatName(format));
    }
}

namespace
{
/// An unsigned or signed float of few bits (5 of exponent) as a float.
[[nodiscard]] float smallFloat(uint32_t bits, uint32_t mantissaBits, bool isSigned)
{
    const uint32_t mantissa = bits & ((1u << mantissaBits) - 1);
    const uint32_t exponent = bits >> mantissaBits & 31;
    const float    sign     = isSigned && (bits >> (mantissaBits + 5) & 1) != 0 ? -1.f : 1.f;
    const float    fraction = static_cast<float>(mantissa) / static_cast<float>(1u << mantissaBits);

    if (exponent == 31)
    {
        return mantissa != 0 ? std::nanf("") : sign * HUGE_VALF;
    }

    return sign * (exponent == 0 ? std::ldexp(fraction, -14) : std::ldexp(1.f + fraction, static_cast<int>(exponent) - 15));
}

template <typename T>
[[nodiscard]] T loadAs(const uint8_t* from, size_t index)
{
    T loaded;
    std::memcpy(&loaded, from + index * sizeof(T), sizeof(T));
    return loaded;
}
} // namespace

const uint8_t* Pixels::raw(uint32_t x, uint32_t y) const
{
    if (x >= width || y >= height)
    {
        fatal("Pixels: (%u, %u) is outside %u x %u", x, y, width, height);
    }

    return data.data() + (static_cast<size_t>(y) * width + x) * bytes;
}

Colour Pixels::at(uint32_t x, uint32_t y) const
{
    const uint8_t* const p = raw(x, y);
    Colour               c = {0.f, 0.f, 0.f, 1.f};

    const auto each = [&](uint32_t channels, auto&& load)
    {
        for (uint32_t i = 0; i < channels; ++i)
        {
            c[i] = load(i);
        }
    };

    const auto unorm8  = [&](uint32_t i) { return static_cast<float>(p[i]) / 255.f; };
    const auto snorm8  = [&](uint32_t i) { return std::max(static_cast<float>(loadAs<int8_t>(p, i)) / 127.f, -1.f); };
    const auto uint8   = [&](uint32_t i) { return static_cast<float>(p[i]); };
    const auto unorm16 = [&](uint32_t i) { return static_cast<float>(loadAs<uint16_t>(p, i)) / 65535.f; };
    const auto uint16  = [&](uint32_t i) { return static_cast<float>(loadAs<uint16_t>(p, i)); };
    const auto half    = [&](uint32_t i) { return smallFloat(loadAs<uint16_t>(p, i), 10, true); };
    const auto uint32  = [&](uint32_t i) { return static_cast<float>(loadAs<uint32_t>(p, i)); };
    const auto full    = [&](uint32_t i) { return loadAs<float>(p, i); };

    switch (format)
    {
        case VK_FORMAT_R8_UNORM:
        case VK_FORMAT_R8_SRGB:
            each(1, unorm8);
            break;
        case VK_FORMAT_R8G8_UNORM:
            each(2, unorm8);
            break;
        case VK_FORMAT_R8G8B8A8_UNORM:
        case VK_FORMAT_R8G8B8A8_SRGB:
            each(4, unorm8);
            break;
        case VK_FORMAT_B8G8R8A8_UNORM:
        case VK_FORMAT_B8G8R8A8_SRGB:
            each(4, unorm8);
            std::swap(c[0], c[2]);
            break;
        case VK_FORMAT_R8G8_SNORM:
            each(2, snorm8);
            break;
        case VK_FORMAT_R8G8B8A8_SNORM:
            each(4, snorm8);
            break;
        case VK_FORMAT_R8_UINT:
        case VK_FORMAT_S8_UINT:
            each(1, uint8);
            break;
        case VK_FORMAT_R8G8_UINT:
            each(2, uint8);
            break;
        case VK_FORMAT_R8G8B8A8_UINT:
            each(4, uint8);
            break;
        case VK_FORMAT_R16_UNORM:
        case VK_FORMAT_D16_UNORM:
            each(1, unorm16);
            break;
        case VK_FORMAT_R16G16_UNORM:
            each(2, unorm16);
            break;
        case VK_FORMAT_R16G16B16A16_UNORM:
            each(4, unorm16);
            break;
        case VK_FORMAT_R16_UINT:
            each(1, uint16);
            break;
        case VK_FORMAT_R16G16_UINT:
            each(2, uint16);
            break;
        case VK_FORMAT_R16G16B16A16_UINT:
            each(4, uint16);
            break;
        case VK_FORMAT_R16_SFLOAT:
            each(1, half);
            break;
        case VK_FORMAT_R16G16_SFLOAT:
            each(2, half);
            break;
        case VK_FORMAT_R16G16B16A16_SFLOAT:
            each(4, half);
            break;
        case VK_FORMAT_R32_UINT:
            each(1, uint32);
            break;
        case VK_FORMAT_R32G32_UINT:
            each(2, uint32);
            break;
        case VK_FORMAT_R32G32B32A32_UINT:
            each(4, uint32);
            break;
        case VK_FORMAT_R32_SFLOAT:
        case VK_FORMAT_D32_SFLOAT:
            each(1, full);
            break;
        case VK_FORMAT_R32G32_SFLOAT:
            each(2, full);
            break;
        case VK_FORMAT_R32G32B32A32_SFLOAT:
            each(4, full);
            break;
        case VK_FORMAT_X8_D24_UNORM_PACK32:
            c[0] = static_cast<float>(loadAs<uint32_t>(p, 0) & 0xFFFFFF) / 16777215.f;
            break;
        case VK_FORMAT_A2B10G10R10_UNORM_PACK32:
        case VK_FORMAT_A2R10G10B10_UNORM_PACK32:
        {
            const uint32_t bits = loadAs<uint32_t>(p, 0);
            each(3, [&](uint32_t i) { return static_cast<float>(bits >> (10 * i) & 1023) / 1023.f; });
            c[3] = static_cast<float>(bits >> 30) / 3.f;

            if (format == VK_FORMAT_A2R10G10B10_UNORM_PACK32)
            {
                std::swap(c[0], c[2]);
            }

            break;
        }
        case VK_FORMAT_B10G11R11_UFLOAT_PACK32:
        {
            const uint32_t bits = loadAs<uint32_t>(p, 0);
            c                   = {smallFloat(bits & 2047, 6, false),
                                   smallFloat(bits >> 11 & 2047, 6, false),
                                   smallFloat(bits >> 22, 5, false),
                                   1.f};
            break;
        }
        default:
            fatal("Pixels: can't read %s as numbers, add it", formatName(format));
    }

    return c;
}

bool Pixels::is(uint32_t x, uint32_t y, const Colour& wanted, float tolerance) const
{
    const Colour got = at(x, y);
    return std::abs(got[0] - wanted[0]) <= tolerance && std::abs(got[1] - wanted[1]) <= tolerance &&
           std::abs(got[2] - wanted[2]) <= tolerance && std::abs(got[3] - wanted[3]) <= tolerance;
}

uint32_t Pixels::count(const Colour& wanted, float tolerance) const
{
    uint32_t sum = 0;

    for (uint32_t y = 0; y < height; ++y)
    {
        for (uint32_t x = 0; x < width; ++x)
        {
            sum += is(x, y, wanted, tolerance) ? 1 : 0;
        }
    }

    return sum;
}

std::string Pixels::text(uint32_t x, uint32_t y) const
{
    const Colour c = at(x, y);
    return textOf("(%.4g, %.4g, %.4g, %.4g)",
                  static_cast<double>(c[0]),
                  static_cast<double>(c[1]),
                  static_cast<double>(c[2]),
                  static_cast<double>(c[3]));
}

void Base::savePng(const std::string& name, const Pixels& pixels)
{
    std::vector<uint8_t> rows; // each with its filter byte in front (0: none)
    rows.reserve(static_cast<size_t>(pixels.height) * (pixels.width * 4 + 1));

    for (uint32_t y = 0; y < pixels.height; ++y)
    {
        rows.push_back(0);

        for (uint32_t x = 0; x < pixels.width; ++x)
        {
            for (const float channel : pixels.at(x, y))
            {
                rows.push_back(static_cast<uint8_t>(std::lround(std::clamp(channel, 0.f, 1.f) * 255.f)));
            }
        }
    }

    const auto big = [](std::vector<uint8_t>& out, uint32_t number)
    {
        for (int shift = 24; shift >= 0; shift -= 8)
        {
            out.push_back(static_cast<uint8_t>(number >> shift));
        }
    };

    std::vector<uint8_t> file = {0x89, 'P', 'N', 'G', '\r', '\n', 0x1A, '\n'};

    const auto chunk = [&](const char* type, const std::vector<uint8_t>& content)
    {
        big(file, static_cast<uint32_t>(content.size()));
        const size_t from = file.size();
        file.insert(file.end(), type, type + 4);
        file.insert(file.end(), content.begin(), content.end());

        uint32_t crc = ~0u;

        for (size_t i = from; i < file.size(); ++i)
        {
            crc ^= file[i];

            for (int bit = 0; bit < 8; ++bit)
            {
                crc = crc >> 1 ^ ((crc & 1) != 0 ? 0xEDB88320u : 0u);
            }
        }

        big(file, ~crc);
    };

    std::vector<uint8_t> header;
    big(header, pixels.width);
    big(header, pixels.height);
    header.insert(header.end(), {8, 6, 0, 0, 0}); // 8 bits, RGBA
    chunk("IHDR", header);

    // zlib's format with stored blocks: no compression, no library.
    std::vector<uint8_t> stream = {0x78, 0x01};
    uint32_t             a      = 1;
    uint32_t             b      = 0;

    for (size_t at = 0; at < rows.size(); at += 65535)
    {
        const size_t size = std::min<size_t>(rows.size() - at, 65535);
        stream.push_back(at + size == rows.size() ? 1 : 0);
        stream.push_back(static_cast<uint8_t>(size));
        stream.push_back(static_cast<uint8_t>(size >> 8));
        stream.push_back(static_cast<uint8_t>(~size));
        stream.push_back(static_cast<uint8_t>(~size >> 8));
        stream.insert(stream.end(),
                      rows.begin() + static_cast<std::ptrdiff_t>(at),
                      rows.begin() + static_cast<std::ptrdiff_t>(at + size));
    }

    for (const uint8_t byte : rows)
    {
        a = (a + byte) % 65521;
        b = (b + a) % 65521;
    }

    big(stream, b << 16 | a);
    chunk("IDAT", stream);
    chunk("IEND", {});

    const std::string path = textOption("out", ".") + "/" + name + ".png";
    std::FILE* const  out  = std::fopen(path.c_str(), "wb");

    if (out == nullptr || std::fwrite(file.data(), 1, file.size(), out) != file.size())
    {
        fatal("can't write %s", path.c_str());
    }

    std::fclose(out);
    Line{"picture"}.add("name", name).add("file", name + ".png");
}


////////////////////////////////////////////////////////////
// Shaders, descriptors, pipelines.

VkShaderModule Base::shader(const std::string& name)
{
    if (const auto found = shaders.find(name); found != shaders.end())
    {
        return found->second;
    }

    const std::string path = textOption("shaders", "") + "/" + name + ".spv";
    std::FILE* const  file = std::fopen(path.c_str(), "rb");

    if (file == nullptr)
    {
        fatal("no shader %s", path.c_str());
    }

    std::vector<uint32_t> code;
    uint32_t              word = 0;

    while (std::fread(&word, sizeof(word), 1, file) == 1)
    {
        code.push_back(word);
    }

    std::fclose(file);

    const VkShaderModuleCreateInfo info{.sType    = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO,
                                        .codeSize = code.size() * sizeof(uint32_t),
                                        .pCode    = code.data()};
    VkShaderModule                 module = VK_NULL_HANDLE;
    PROBE_VK(vkCreateShaderModule(device, &info, nullptr, &module));
    setName(VK_OBJECT_TYPE_SHADER_MODULE, reinterpret_cast<uint64_t>(module), name.c_str());
    shaders.emplace(name, module);
    return module;
}

VkSampler Base::makeSampler(const SamplerDesc& desc)
{
    const VkSamplerCreateInfo
              info{.sType            = VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO,
                   .pNext            = desc.next,
                   .flags            = desc.flags,
                   .magFilter        = desc.filter,
                   .minFilter        = desc.filter,
                   .mipmapMode       = desc.mip,
                   .addressModeU     = desc.address,
                   .addressModeV     = desc.address,
                   .addressModeW     = desc.address,
                   .anisotropyEnable = desc.anisotropy > 0.f ? VK_TRUE : VK_FALSE,
                   .maxAnisotropy    = desc.anisotropy > 0.f ? desc.anisotropy : 1.f,
                   .compareEnable    = desc.compare.has_value() ? VK_TRUE : VK_FALSE,
                   .compareOp        = desc.compare.value_or(VK_COMPARE_OP_NEVER),
                   // (a subsampled sampler has no mips)
                   .maxLod = (desc.flags & VK_SAMPLER_CREATE_SUBSAMPLED_BIT_EXT) != 0 ? 0.f : VK_LOD_CLAMP_NONE};
    VkSampler sampler = VK_NULL_HANDLE;
    PROBE_VK(vkCreateSampler(device, &info, nullptr, &sampler));
    ownExits.push_back([this, sampler] { vkDestroySampler(device, sampler, nullptr); });
    return sampler;
}

VkDescriptorSetLayout Base::makeSetLayout(const std::vector<Binding>& bindings, VkDescriptorSetLayoutCreateFlags flags)
{
    std::vector<VkDescriptorSetLayoutBinding> list;
    std::vector<VkDescriptorBindingFlags>     bindingFlags;

    for (const Binding& binding : bindings)
    {
        list.push_back({.binding            = binding.binding,
                        .descriptorType     = binding.type,
                        .descriptorCount    = binding.count,
                        .stageFlags         = binding.stages,
                        .pImmutableSamplers = binding.samplers});
        bindingFlags.push_back(binding.flags);

        if ((binding.flags & VK_DESCRIPTOR_BINDING_UPDATE_AFTER_BIND_BIT) != 0)
        {
            flags |= VK_DESCRIPTOR_SET_LAYOUT_CREATE_UPDATE_AFTER_BIND_POOL_BIT;
        }
    }

    const VkDescriptorSetLayoutBindingFlagsCreateInfo more{.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_BINDING_FLAGS_CREATE_INFO,
                                                           .bindingCount  = static_cast<uint32_t>(bindingFlags.size()),
                                                           .pBindingFlags = bindingFlags.data()};
    const VkDescriptorSetLayoutCreateInfo info{.sType        = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO,
                                               .pNext        = &more,
                                               .flags        = flags,
                                               .bindingCount = static_cast<uint32_t>(list.size()),
                                               .pBindings    = list.data()};
    VkDescriptorSetLayout                 layout = VK_NULL_HANDLE;
    PROBE_VK(vkCreateDescriptorSetLayout(device, &info, nullptr, &layout));
    setLayouts.emplace(layout, bindings);
    ownExits.push_back([this, layout] { vkDestroyDescriptorSetLayout(device, layout, nullptr); });
    return layout;
}

VkPipelineLayout Base::makePipelineLayout(const std::vector<VkDescriptorSetLayout>& sets, uint32_t pushBytes)
{
    const VkPushConstantRange        push{.stageFlags = VK_SHADER_STAGE_ALL, .size = pushBytes};
    const VkPipelineLayoutCreateInfo info{.sType                  = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO,
                                          .setLayoutCount         = static_cast<uint32_t>(sets.size()),
                                          .pSetLayouts            = sets.data(),
                                          .pushConstantRangeCount = pushBytes > 0 ? 1u : 0u,
                                          .pPushConstantRanges    = &push};
    VkPipelineLayout                 layout = VK_NULL_HANDLE;
    PROBE_VK(vkCreatePipelineLayout(device, &info, nullptr, &layout));
    ownExits.push_back([this, layout] { vkDestroyPipelineLayout(device, layout, nullptr); });
    return layout;
}

VkDescriptorSet Base::makeSet(VkDescriptorSetLayout layout, uint32_t variableCount)
{
    const auto found = setLayouts.find(layout);

    if (found == setLayouts.end())
    {
        fatal("makeSet: the layout has to come from makeSetLayout");
    }

    // Each set has a pool of its own, just large enough: slow, simple, never full.
    std::vector<VkDescriptorPoolSize> sizes;
    uint32_t                          inlineBlocks    = 0;
    bool                              updateAfterBind = false;
    bool                              variable        = false;

    for (const Binding& binding : found->second)
    {
        const bool     isVariable = (binding.flags & VK_DESCRIPTOR_BINDING_VARIABLE_DESCRIPTOR_COUNT_BIT) != 0;
        const uint32_t count      = isVariable ? variableCount : binding.count;

        sizes.push_back({binding.type, std::max(count, 1u)});
        inlineBlocks += binding.type == VK_DESCRIPTOR_TYPE_INLINE_UNIFORM_BLOCK ? 1 : 0;
        updateAfterBind = updateAfterBind || (binding.flags & VK_DESCRIPTOR_BINDING_UPDATE_AFTER_BIND_BIT) != 0;
        variable        = variable || isVariable;
    }

    const VkDescriptorPoolInlineUniformBlockCreateInfo
        blocksInfo{.sType                         = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_INLINE_UNIFORM_BLOCK_CREATE_INFO,
                   .maxInlineUniformBlockBindings = inlineBlocks};
    const VkDescriptorPoolCreateInfo
        poolInfo{.sType   = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO,
                 .pNext   = inlineBlocks > 0 ? &blocksInfo : nullptr,
                 .flags   = updateAfterBind ? VkFlags{VK_DESCRIPTOR_POOL_CREATE_UPDATE_AFTER_BIND_BIT} : VkFlags{0},
                 .maxSets = 1,
                 .poolSizeCount = static_cast<uint32_t>(sizes.size()),
                 .pPoolSizes    = sizes.data()};
    VkDescriptorPool pool = VK_NULL_HANDLE;
    PROBE_VK(vkCreateDescriptorPool(device, &poolInfo, nullptr, &pool));
    ownExits.push_back([this, pool] { vkDestroyDescriptorPool(device, pool, nullptr); });

    const VkDescriptorSetVariableDescriptorCountAllocateInfo
        counts{.sType              = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_VARIABLE_DESCRIPTOR_COUNT_ALLOCATE_INFO,
               .descriptorSetCount = 1,
               .pDescriptorCounts  = &variableCount};
    const VkDescriptorSetAllocateInfo info{.sType              = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO,
                                           .pNext              = variable ? &counts : nullptr,
                                           .descriptorPool     = pool,
                                           .descriptorSetCount = 1,
                                           .pSetLayouts        = &layout};
    VkDescriptorSet                   set = VK_NULL_HANDLE;
    PROBE_VK(vkAllocateDescriptorSets(device, &info, &set));
    return set;
}

void Base::bind(VkDescriptorSet set, uint32_t binding, VkDescriptorType type, const Buffer& buffer, uint32_t index) const
{
    const VkDescriptorBufferInfo what{.buffer = buffer.buffer, .range = VK_WHOLE_SIZE};
    const VkWriteDescriptorSet   info{.sType           = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,
                                      .dstSet          = set,
                                      .dstBinding      = binding,
                                      .dstArrayElement = index,
                                      .descriptorCount = 1,
                                      .descriptorType  = type,
                                      .pBufferInfo     = &what};
    vkUpdateDescriptorSets(device, 1, &info, 0, nullptr);
}

void Base::bind(VkDescriptorSet  set,
                uint32_t         binding,
                VkDescriptorType type,
                VkImageView      view,
                VkImageLayout    layout,
                VkSampler        sampler,
                uint32_t         index) const
{
    const VkDescriptorImageInfo what{.sampler = sampler, .imageView = view, .imageLayout = layout};
    const VkWriteDescriptorSet  info{.sType           = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,
                                     .dstSet          = set,
                                     .dstBinding      = binding,
                                     .dstArrayElement = index,
                                     .descriptorCount = 1,
                                     .descriptorType  = type,
                                     .pImageInfo      = &what};
    vkUpdateDescriptorSets(device, 1, &info, 0, nullptr);
}

VkPipelineColorBlendAttachmentState opaque()
{
    return {.colorWriteMask = VK_COLOR_COMPONENT_R_BIT | VK_COLOR_COMPONENT_G_BIT | VK_COLOR_COMPONENT_B_BIT |
                              VK_COLOR_COMPONENT_A_BIT};
}

VkPipelineColorBlendAttachmentState alphaBlend()
{
    VkPipelineColorBlendAttachmentState state = opaque();
    state.blendEnable                         = VK_TRUE;
    state.srcColorBlendFactor                 = VK_BLEND_FACTOR_SRC_ALPHA;
    state.dstColorBlendFactor                 = VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;
    state.srcAlphaBlendFactor                 = VK_BLEND_FACTOR_ONE;
    state.dstAlphaBlendFactor                 = VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;
    return state;
}

namespace
{
/// VkSpecializationInfo and what it points at.
struct Constants
{
    std::vector<uint32_t>                 values;
    std::vector<VkSpecializationMapEntry> entries;
    VkSpecializationInfo                  info{};

    explicit Constants(const std::vector<Constant>& constants)
    {
        for (const Constant& constant : constants)
        {
            entries.push_back({constant.id, static_cast<uint32_t>(values.size() * sizeof(uint32_t)), sizeof(uint32_t)});
            values.push_back(constant.value);
        }

        info = {static_cast<uint32_t>(entries.size()), entries.data(), values.size() * sizeof(uint32_t), values.data()};
    }
};
} // namespace

VkPipeline Base::makeGraphics(const GraphicsDesc& desc)
{
    const Constants                              constants{desc.constants};
    std::vector<VkPipelineShaderStageCreateInfo> stages;

    const auto addStage = [&](const std::string& name, VkShaderStageFlagBits stage)
    {
        if (!name.empty())
        {
            stages.push_back({.sType               = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,
                              .stage               = stage,
                              .module              = shader(name),
                              .pName               = "main",
                              .pSpecializationInfo = &constants.info});
        }
    };

    addStage(desc.vert, VK_SHADER_STAGE_VERTEX_BIT);
    addStage(desc.frag, VK_SHADER_STAGE_FRAGMENT_BIT);

    const VkPipelineVertexInputStateCreateInfo
        vertexInput{.sType                           = VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO,
                    .vertexBindingDescriptionCount   = static_cast<uint32_t>(desc.vertexBindings.size()),
                    .pVertexBindingDescriptions      = desc.vertexBindings.data(),
                    .vertexAttributeDescriptionCount = static_cast<uint32_t>(desc.vertexAttributes.size()),
                    .pVertexAttributeDescriptions    = desc.vertexAttributes.data()};
    const VkPipelineInputAssemblyStateCreateInfo assembly{.sType = VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO,
                                                          .topology = desc.topology};
    const VkPipelineViewportStateCreateInfo viewport{.sType = VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO,
                                                     .pNext = desc.viewportNext,
                                                     .viewportCount = desc.viewports,
                                                     .scissorCount  = desc.viewports};
    const VkPipelineRasterizationStateCreateInfo
        rasterization{.sType = VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO,
                      .pNext = desc.rasterizationNext,
                      .depthClampEnable = desc.depthClamp ? VK_TRUE : VK_FALSE,
                      .polygonMode      = desc.polygon,
                      .cullMode    = desc.cull,
                      .frontFace   = desc.front,
                      .lineWidth   = 1.f};
    const VkPipelineMultisampleStateCreateInfo
        multisample{.sType                 = VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO,
                    .rasterizationSamples  = static_cast<VkSampleCountFlagBits>(desc.samples),
                    .sampleShadingEnable   = desc.sampleShading ? VK_TRUE : VK_FALSE,
                    .minSampleShading      = 1.f,
                    .alphaToCoverageEnable = desc.alphaToCoverage ? VK_TRUE : VK_FALSE,
                    .alphaToOneEnable      = desc.alphaToOne ? VK_TRUE : VK_FALSE};
    const VkPipelineDepthStencilStateCreateInfo
        depthStencil{.sType             = VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO,
                     .depthTestEnable   = desc.depthTest ? VK_TRUE : VK_FALSE,
                     .depthWriteEnable  = desc.depthWrite ? VK_TRUE : VK_FALSE,
                     .depthCompareOp    = desc.depthOp,
                     .stencilTestEnable = desc.stencilTest ? VK_TRUE : VK_FALSE,
                     .front             = desc.stencilFront,
                     .back              = desc.stencilBack};

    std::vector<VkPipelineColorBlendAttachmentState> blend = desc.blend;

    if (blend.empty())
    {
        blend.assign(desc.colours.size(), opaque());
    }

    const VkPipelineColorBlendStateCreateInfo blending{.sType = VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO,
                                                       .attachmentCount = static_cast<uint32_t>(blend.size()),
                                                       .pAttachments    = blend.data()};

    std::vector<VkDynamicState> dynamicStates = desc.dynamic;
    dynamicStates.insert(dynamicStates.end(), {VK_DYNAMIC_STATE_VIEWPORT, VK_DYNAMIC_STATE_SCISSOR});
    const VkPipelineDynamicStateCreateInfo dynamic{.sType = VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO,
                                                   .dynamicStateCount = static_cast<uint32_t>(dynamicStates.size()),
                                                   .pDynamicStates    = dynamicStates.data()};

    const VkPipelineRenderingCreateInfo rendering{.sType    = VK_STRUCTURE_TYPE_PIPELINE_RENDERING_CREATE_INFO,
                                                  .pNext    = desc.next,
                                                  .viewMask = desc.viewMask,
                                                  .colorAttachmentCount    = static_cast<uint32_t>(desc.colours.size()),
                                                  .pColorAttachmentFormats = desc.colours.data(),
                                                  .depthAttachmentFormat   = desc.depth,
                                                  .stencilAttachmentFormat = desc.stencil};

    // A 1.1 device has render pass objects alone.
    constexpr VkPipelineCreateFlags byRate = VK_PIPELINE_CREATE_RENDERING_FRAGMENT_SHADING_RATE_ATTACHMENT_BIT_KHR;
    const bool                      translated = device11 && desc.renderPass == VK_NULL_HANDLE;
    const VkRenderPass              pass       = translated ? renderPassFor(desc.colours,
                                                                    desc.depth,
                                                                    desc.stencil,
                                                                    desc.samples,
                                                                    desc.viewMask,
                                                                    (desc.flags & byRate) != 0)
                                                            : desc.renderPass;

    const VkGraphicsPipelineCreateInfo
        info{.sType               = VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO,
             .pNext               = pass == VK_NULL_HANDLE ? &rendering : desc.next,
             .flags               = translated ? desc.flags & ~byRate : desc.flags,
             .stageCount          = static_cast<uint32_t>(stages.size()),
             .pStages             = stages.data(),
             .pVertexInputState   = &vertexInput,
             .pInputAssemblyState = &assembly,
             .pViewportState      = &viewport,
             .pRasterizationState = &rasterization,
             .pMultisampleState   = &multisample,
             .pDepthStencilState  = &depthStencil,
             .pColorBlendState    = &blending,
             .pDynamicState       = &dynamic,
             .layout              = desc.layout,
             .renderPass          = pass,
             .subpass             = desc.subpass};

    VkPipeline pipeline = VK_NULL_HANDLE;
    PROBE_VK(vkCreateGraphicsPipelines(device, desc.cache, 1, &info, nullptr, &pipeline));
    ownExits.push_back([this, pipeline] { vkDestroyPipeline(device, pipeline, nullptr); });
    return pipeline;
}

VkPipeline Base::makeCompute(const ComputeDesc& desc)
{
    const Constants constants{desc.constants};
    const VkComputePipelineCreateInfo
        info{.sType  = VK_STRUCTURE_TYPE_COMPUTE_PIPELINE_CREATE_INFO,
             .pNext  = desc.next,
             .flags  = desc.flags,
             .stage  = {.sType               = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,
                        .stage               = VK_SHADER_STAGE_COMPUTE_BIT,
                        .module              = shader(desc.shader),
                        .pName               = "main",
                        .pSpecializationInfo = &constants.info},
             .layout = desc.layout};

    VkPipeline pipeline = VK_NULL_HANDLE;
    PROBE_VK(vkCreateComputePipelines(device, desc.cache, 1, &info, nullptr, &pipeline));
    ownExits.push_back([this, pipeline] { vkDestroyPipeline(device, pipeline, nullptr); });
    return pipeline;
}

void Base::setViewport(VkCommandBuffer cmd, VkExtent2D size, bool flipped)
{
    const float      width  = static_cast<float>(size.width);
    const float      height = static_cast<float>(size.height);
    const VkViewport viewport{0.f, flipped ? height : 0.f, width, flipped ? -height : height, 0.f, 1.f};
    const VkRect2D   scissor{{0, 0}, size};
    vkCmdSetViewport(cmd, 0, 1, &viewport);
    vkCmdSetScissor(cmd, 0, 1, &scissor);
}


////////////////////////////////////////////////////////////
// Render pass objects for a device without dynamic rendering.

/// Everything a render pass object depends on: its attachments as beginRendering was given them, one subpass.
struct Base::PassKey
{
    struct Part
    {
        VkFormat            format       = VK_FORMAT_UNDEFINED;
        uint32_t            samples      = 1;
        VkAttachmentLoadOp  load         = VK_ATTACHMENT_LOAD_OP_LOAD;
        VkAttachmentStoreOp store        = VK_ATTACHMENT_STORE_OP_STORE;
        VkAttachmentLoadOp  stencilLoad  = VK_ATTACHMENT_LOAD_OP_LOAD;
        VkAttachmentStoreOp stencilStore = VK_ATTACHMENT_STORE_OP_STORE;
        VkImageLayout       layout       = VK_IMAGE_LAYOUT_GENERAL; // before, in and after the pass: it changes none
    };

    std::vector<Part>     parts;
    std::vector<uint32_t> colours;  // places in `parts`, or VK_ATTACHMENT_UNUSED
    std::vector<uint32_t> resolves; // as many
    uint32_t              depth        = VK_ATTACHMENT_UNUSED;
    uint32_t              depthResolve = VK_ATTACHMENT_UNUSED;
    VkResolveModeFlagBits depthMode    = VK_RESOLVE_MODE_NONE;
    VkResolveModeFlagBits stencilMode  = VK_RESOLVE_MODE_NONE;
    uint32_t              rate         = VK_ATTACHMENT_UNUSED;
    VkExtent2D            rateTexel{};
    uint32_t              viewMask = 0;

    uint32_t add(const Part& part)
    {
        parts.push_back(part);
        return static_cast<uint32_t>(parts.size() - 1);
    }

    [[nodiscard]] std::vector<uint32_t> words() const
    {
        std::vector<uint32_t> out{static_cast<uint32_t>(parts.size()),
                                  static_cast<uint32_t>(colours.size()),
                                  depth,
                                  depthResolve,
                                  static_cast<uint32_t>(depthMode),
                                  static_cast<uint32_t>(stencilMode),
                                  rate,
                                  rateTexel.width,
                                  rateTexel.height,
                                  viewMask};

        for (const Part& part : parts)
        {
            out.insert(out.end(),
                       {static_cast<uint32_t>(part.format),
                        part.samples,
                        static_cast<uint32_t>(part.load),
                        static_cast<uint32_t>(part.store),
                        static_cast<uint32_t>(part.stencilLoad),
                        static_cast<uint32_t>(part.stencilStore),
                        static_cast<uint32_t>(part.layout)});
        }

        out.insert(out.end(), colours.begin(), colours.end());
        out.insert(out.end(), resolves.begin(), resolves.end());
        return out;
    }
};

VkRenderPass Base::renderPass(const PassKey& key) const
{
    const std::lock_guard lock{mutex};
    const auto [found, isNew] = passes.try_emplace(key.words(), VK_NULL_HANDLE);

    if (!isNew)
    {
        return found->second;
    }

    std::vector<VkAttachmentDescription2> attachments;

    for (const PassKey::Part& part : key.parts)
    {
        attachments.push_back({.sType          = VK_STRUCTURE_TYPE_ATTACHMENT_DESCRIPTION_2,
                               .format         = part.format,
                               .samples        = static_cast<VkSampleCountFlagBits>(part.samples),
                               .loadOp         = part.load,
                               .storeOp        = part.store,
                               .stencilLoadOp  = part.stencilLoad,
                               .stencilStoreOp = part.stencilStore,
                               .initialLayout  = part.layout,
                               .finalLayout    = part.layout});
    }

    const auto refer = [&](uint32_t part)
    {
        return VkAttachmentReference2{.sType      = VK_STRUCTURE_TYPE_ATTACHMENT_REFERENCE_2,
                                      .attachment = part,
                                      .layout     = part == VK_ATTACHMENT_UNUSED ? VK_IMAGE_LAYOUT_UNDEFINED
                                                                                 : key.parts[part].layout};
    };
    std::vector<VkAttachmentReference2> colours;
    std::vector<VkAttachmentReference2> resolves;

    for (size_t i = 0; i < key.colours.size(); ++i)
    {
        colours.push_back(refer(key.colours[i]));
        resolves.push_back(refer(key.resolves[i]));
    }

    const VkAttachmentReference2                 depth        = refer(key.depth);
    const VkAttachmentReference2                 depthResolve = refer(key.depthResolve);
    const VkAttachmentReference2                 rate         = refer(key.rate);
    const VkFragmentShadingRateAttachmentInfoKHR rateInfo{
        .sType                          = VK_STRUCTURE_TYPE_FRAGMENT_SHADING_RATE_ATTACHMENT_INFO_KHR,
        .pFragmentShadingRateAttachment = &rate,
        .shadingRateAttachmentTexelSize = key.rateTexel};
    const VkSubpassDescriptionDepthStencilResolve resolveInfo{
        .sType                          = VK_STRUCTURE_TYPE_SUBPASS_DESCRIPTION_DEPTH_STENCIL_RESOLVE,
        .pNext                          = key.rate != VK_ATTACHMENT_UNUSED ? &rateInfo : nullptr,
        .depthResolveMode               = key.depthMode,
        .stencilResolveMode             = key.stencilMode,
        .pDepthStencilResolveAttachment = &depthResolve};
    const bool resolvesColour = std::ranges::any_of(key.resolves, [](uint32_t part) { return part != VK_ATTACHMENT_UNUSED; });
    const VkSubpassDescription2 subpass{.sType                   = VK_STRUCTURE_TYPE_SUBPASS_DESCRIPTION_2,
                                        .pNext                   = key.depthResolve != VK_ATTACHMENT_UNUSED ? &resolveInfo
                                                                                                            : resolveInfo.pNext,
                                        .pipelineBindPoint       = VK_PIPELINE_BIND_POINT_GRAPHICS,
                                        .viewMask                = key.viewMask,
                                        .colorAttachmentCount    = static_cast<uint32_t>(colours.size()),
                                        .pColorAttachments       = colours.data(),
                                        .pResolveAttachments     = resolvesColour ? resolves.data() : nullptr,
                                        .pDepthStencilAttachment = key.depth != VK_ATTACHMENT_UNUSED ? &depth : nullptr};
    // (No dependencies: like dynamic rendering it changes no layout and waits for nothing; the probe's barriers do.)
    const VkRenderPassCreateInfo2 info{.sType           = VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO_2,
                                       .attachmentCount = static_cast<uint32_t>(attachments.size()),
                                       .pAttachments    = attachments.data(),
                                       .subpassCount    = 1,
                                       .pSubpasses      = &subpass};
    PROBE_VK(vkCreateRenderPass2(device, &info, nullptr, &found->second));
    return found->second;
}

VkRenderPass Base::renderPassFor(const std::vector<VkFormat>& colours,
                                 VkFormat                     depth,
                                 VkFormat                     stencil,
                                 uint32_t                     samples,
                                 uint32_t                     viewMask,
                                 bool                         rate) const
{
    PassKey key{.viewMask = viewMask};

    for (const VkFormat format : colours)
    {
        key.colours.push_back(format == VK_FORMAT_UNDEFINED
                                  ? VK_ATTACHMENT_UNUSED
                                  : key.add({.format = format, .samples = samples, .layout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL}));
        key.resolves.push_back(VK_ATTACHMENT_UNUSED);
    }

    if (const VkFormat format = depth != VK_FORMAT_UNDEFINED ? depth : stencil; format != VK_FORMAT_UNDEFINED)
    {
        key.depth = key.add({.format = format, .samples = samples, .layout = VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL});
    }

    if (rate)
    {
        key.rate      = key.add({.format = VK_FORMAT_R8_UINT, .layout = VK_IMAGE_LAYOUT_FRAGMENT_SHADING_RATE_ATTACHMENT_OPTIMAL_KHR});
        key.rateTexel = shadingRateProperties.maxFragmentShadingRateAttachmentTexelSize;
    }

    return renderPass(key);
}

/// beginRendering on a device without it.
void Base::beginPass(VkCommandBuffer cmd, VkExtent2D size, const std::vector<Target>& colours, const RenderingDesc& more) const
{
    const std::lock_guard lock{mutex};

    PassKey                   key{.viewMask = more.viewMask};
    std::vector<VkImageView>  attached;
    std::vector<VkClearValue> clears;

    const auto recordOf = [&](VkImageView view) -> const ViewRecord&
    {
        const auto found = views.find(view);

        if (found == views.end())
        {
            fatal("beginRendering on a 1.1 device: a view that the base didn't make");
        }

        return found->second;
    };
    const auto attach = [&](VkImageView view, PassKey::Part part, const VkClearValue& clear)
    {
        const ViewRecord& record = recordOf(view);
        part.format              = record.format;
        part.samples             = record.samples;
        attached.push_back(view);
        clears.push_back(clear);
        return key.add(part);
    };
    const auto layoutOf = [](const Target& target, VkImageLayout usual)
    { return target.layout == VK_IMAGE_LAYOUT_UNDEFINED ? usual : target.layout; };

    for (const Target& target : colours)
    {
        if (target.hiddenSamples)
        {
            fatal("beginRendering on a 1.1 device: no multisampled rendering to a single sampled image");
        }

        const VkImageLayout layout = layoutOf(target, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL);
        key.colours.push_back(target.view == VK_NULL_HANDLE
                                  ? VK_ATTACHMENT_UNUSED
                                  : attach(target.view, {.load = target.load, .store = target.store, .layout = layout}, target.clear));
        key.resolves.push_back(target.resolve == VK_NULL_HANDLE
                                   ? VK_ATTACHMENT_UNUSED
                                   : attach(target.resolve, {.load = VK_ATTACHMENT_LOAD_OP_DONT_CARE, .layout = layout}, {}));
    }

    if (const Target* const either = more.depth != nullptr ? more.depth : more.stencil; either != nullptr)
    {
        // An aspect that isn't drawn into stays as it is: loaded and stored.
        const Target    kept{.view    = either->view,
                             .load    = VK_ATTACHMENT_LOAD_OP_LOAD,
                             .resolve = VK_NULL_HANDLE,
                             .layout  = either->layout};
        const Target&   depth   = more.depth != nullptr ? *more.depth : kept;
        const Target&   stencil = more.stencil != nullptr ? *more.stencil : kept;
        constexpr auto  usual   = VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL;

        if (depth.view != stencil.view || layoutOf(depth, usual) != layoutOf(stencil, usual))
        {
            fatal("beginRendering on a 1.1 device: depth and stencil in one view and one layout, please");
        }

        key.depth = attach(depth.view,
                           {.load         = depth.load,
                            .store        = depth.store,
                            .stencilLoad  = stencil.load,
                            .stencilStore = stencil.store,
                            .layout       = layoutOf(depth, usual)},
                           {.depthStencil = {depth.clear.depthStencil.depth, stencil.clear.depthStencil.stencil}});

        if (depth.resolve != VK_NULL_HANDLE || stencil.resolve != VK_NULL_HANDLE)
        {
            const bool ofDepth   = depth.resolve != VK_NULL_HANDLE;
            const bool ofStencil = stencil.resolve != VK_NULL_HANDLE;
            key.depthMode        = ofDepth ? depth.resolveMode : VK_RESOLVE_MODE_NONE;
            key.stencilMode      = ofStencil ? stencil.resolveMode : VK_RESOLVE_MODE_NONE;
            key.depthResolve     = attach(ofDepth ? depth.resolve : stencil.resolve,
                                          {.load        = ofDepth ? VK_ATTACHMENT_LOAD_OP_DONT_CARE : VK_ATTACHMENT_LOAD_OP_LOAD,
                                           .stencilLoad = ofStencil ? VK_ATTACHMENT_LOAD_OP_DONT_CARE : VK_ATTACHMENT_LOAD_OP_LOAD,
                                           .layout      = layoutOf(depth, usual)},
                                          {});
        }
    }

    for (const auto* next = static_cast<const VkBaseInStructure*>(more.next); next != nullptr; next = next->pNext)
    {
        if (next->sType != VK_STRUCTURE_TYPE_RENDERING_FRAGMENT_SHADING_RATE_ATTACHMENT_INFO_KHR)
        {
            fatal("beginRendering on a 1.1 device: a structure %s that it can't translate", string_VkStructureType(next->sType));
        }

        const auto& rate = *reinterpret_cast<const VkRenderingFragmentShadingRateAttachmentInfoKHR*>(next);
        const bool  none = extensions.contains(extStoreOpsQcom) || extensions.contains(extStoreOps);
        key.rate         = attach(rate.imageView,
                                  {.store = none ? VK_ATTACHMENT_STORE_OP_NONE : VK_ATTACHMENT_STORE_OP_STORE, .layout = rate.imageLayout},
                                  {});
        key.rateTexel    = rate.shadingRateAttachmentTexelSize;
    }

    if ((more.flags & ~VkFlags{VK_RENDERING_CONTENTS_SECONDARY_COMMAND_BUFFERS_BIT}) != 0)
    {
        fatal("beginRendering on a 1.1 device: flags 0x%x", more.flags);
    }

    const VkRenderPass    pass   = renderPass(key);
    const uint32_t        layers = more.viewMask != 0 ? 1 : more.layers;
    std::vector<uint64_t> of{reinterpret_cast<uint64_t>(pass), size.width, size.height, layers};

    for (const VkImageView view : attached)
    {
        of.push_back(reinterpret_cast<uint64_t>(view));
    }

    const auto [found, isNew] = framebuffers.try_emplace(of);

    if (isNew)
    {
        const VkFramebufferCreateInfo info{.sType           = VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO,
                                           .renderPass      = pass,
                                           .attachmentCount = static_cast<uint32_t>(attached.size()),
                                           .pAttachments    = attached.data(),
                                           .width           = size.width,
                                           .height          = size.height,
                                           .layers          = layers};
        PROBE_VK(vkCreateFramebuffer(device, &info, nullptr, &found->second.framebuffer));
        found->second.views = attached;
    }

    const VkRenderPassBeginInfo begins{.sType           = VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO,
                                       .renderPass      = pass,
                                       .framebuffer     = found->second.framebuffer,
                                       .renderArea      = {{0, 0}, size},
                                       .clearValueCount = static_cast<uint32_t>(clears.size()),
                                       .pClearValues    = clears.data()};
    const VkSubpassBeginInfo    subpass{.sType    = VK_STRUCTURE_TYPE_SUBPASS_BEGIN_INFO,
                                        .contents = more.flags != 0 ? VK_SUBPASS_CONTENTS_SECONDARY_COMMAND_BUFFERS
                                                                    : VK_SUBPASS_CONTENTS_INLINE};
    vkCmdBeginRenderPass2(cmd, &begins, &subpass);
}

void Base::endRendering(VkCommandBuffer cmd) const
{
    if (device11)
    {
        constexpr VkSubpassEndInfo end{.sType = VK_STRUCTURE_TYPE_SUBPASS_END_INFO};
        vkCmdEndRenderPass2(cmd, &end);
        return;
    }

    vkCmdEndRendering(cmd);
}

void Base::beginRendering(VkCommandBuffer cmd, VkExtent2D size, const std::vector<Target>& colours, const RenderingDesc& more) const
{
    if (device11)
    {
        beginPass(cmd, size, colours, more);
        setViewport(cmd, size);
        return;
    }

    const auto attachment = [](const Target& target, VkImageLayout usual)
    {
        const VkImageLayout layout  = target.layout == VK_IMAGE_LAYOUT_UNDEFINED ? usual : target.layout;
        const bool          resolve = target.resolve != VK_NULL_HANDLE;

        return VkRenderingAttachmentInfo{.sType              = VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO,
                                         .imageView          = target.view,
                                         .imageLayout        = layout,
                                         .resolveMode        = resolve || target.hiddenSamples ? target.resolveMode
                                                                                               : VK_RESOLVE_MODE_NONE,
                                         .resolveImageView   = target.resolve,
                                         .resolveImageLayout = resolve ? layout : VK_IMAGE_LAYOUT_UNDEFINED,
                                         .loadOp             = target.load,
                                         .storeOp            = target.store,
                                         .clearValue         = target.clear};
    };

    std::vector<VkRenderingAttachmentInfo> list;

    for (const Target& target : colours)
    {
        list.push_back(attachment(target, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL));
    }

    constexpr VkImageLayout         depthLayout = VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL;
    const VkRenderingAttachmentInfo depth = attachment(more.depth != nullptr ? *more.depth : Target{}, depthLayout);
    const VkRenderingAttachmentInfo stencil = attachment(more.stencil != nullptr ? *more.stencil : Target{}, depthLayout);

    const VkRenderingInfo info{.sType                = VK_STRUCTURE_TYPE_RENDERING_INFO,
                               .pNext                = more.next,
                               .flags                = more.flags,
                               .renderArea           = {{0, 0}, size},
                               .layerCount           = more.layers,
                               .viewMask             = more.viewMask,
                               .colorAttachmentCount = static_cast<uint32_t>(list.size()),
                               .pColorAttachments    = list.data(),
                               .pDepthAttachment     = more.depth != nullptr ? &depth : nullptr,
                               .pStencilAttachment   = more.stencil != nullptr ? &stencil : nullptr};
    vkCmdBeginRendering(cmd, &info);
    setViewport(cmd, size);
}


////////////////////////////////////////////////////////////
// Times.

Spread spreadOf(std::vector<double> values)
{
    if (values.empty())
    {
        return {};
    }

    std::ranges::sort(values);

    // The value a share of the way through, between two neighbours when it falls there.
    const auto at = [&](double share)
    {
        const double place = share * static_cast<double>(values.size() - 1);
        const size_t low   = static_cast<size_t>(place);
        const size_t high  = std::min(low + 1, values.size() - 1);
        return std::lerp(values[low], values[high], place - static_cast<double>(low));
    };

    return {.median = at(0.5), .p10 = at(0.1), .p90 = at(0.9), .min = values.front(), .max = values.back(), .n = values.size()};
}

Timestamps::Timestamps(Base& itsBase, uint32_t thePairs, uint32_t queue) :
    base{itsBase},
    pool{VK_NULL_HANDLE},
    pairs{thePairs},
    mask{0}
{
    const uint32_t bits = base.queues.at(queue).timestampBits;

    if (bits == 0)
    {
        fatal("the queue has no timestamps");
    }

    mask = bits >= 64 ? ~uint64_t{0} : (uint64_t{1} << bits) - 1;

    const VkQueryPoolCreateInfo info{.sType      = VK_STRUCTURE_TYPE_QUERY_POOL_CREATE_INFO,
                                     .queryType  = VK_QUERY_TYPE_TIMESTAMP,
                                     .queryCount = pairs * 2};
    PROBE_VK(vkCreateQueryPool(base.device, &info, nullptr, &pool));
    base.ownExits.push_back([device = base.device, made = pool] { vkDestroyQueryPool(device, made, nullptr); });
    reset();
}

void Timestamps::reset()
{
    vkResetQueryPool(base.device, pool, 0, pairs * 2);
}

void Timestamps::begin(VkCommandBuffer cmd, uint32_t pair) const
{
    base.barrier(cmd, use::anything, use::anything);
    bare(cmd, pair, false, VK_PIPELINE_STAGE_2_BOTTOM_OF_PIPE_BIT);
}

void Timestamps::end(VkCommandBuffer cmd, uint32_t pair) const
{
    base.barrier(cmd, use::anything, use::anything);
    bare(cmd, pair, true, VK_PIPELINE_STAGE_2_BOTTOM_OF_PIPE_BIT);
}

void Timestamps::bare(VkCommandBuffer cmd, uint32_t pair, bool ends, VkPipelineStageFlags2 stage) const
{
    vkCmdWriteTimestamp2(cmd, stage, pool, pair * 2 + (ends ? 1 : 0));
}

double Timestamps::microseconds(uint32_t pair) const
{
    uint64_t ticks[2] = {};
    const VkResult result = vkGetQueryPoolResults(base.device, pool, pair * 2, 2, sizeof(ticks), ticks, sizeof(uint64_t), VK_QUERY_RESULT_64_BIT);

    if (result == VK_NOT_READY)
    {
        fatal("timestamp pair %u was never written", pair);
    }

    PROBE_VK(result);
    return static_cast<double>((ticks[1] - ticks[0]) & mask) *
           static_cast<double>(base.properties.limits.timestampPeriod) * 1e-3;
}

void Base::makeCanary()
{
    canary                             = std::make_unique<Canary>();
    const VkDescriptorSetLayout layout = makeSetLayout({{.binding = 0, .type = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER}});
    canary->layout                     = makePipelineLayout({layout}, sizeof(uint32_t));
    canary->pipeline                   = makeCompute({.layout = canary->layout, .shader = "base_canary.comp"});
    canary->set                        = makeSet(layout);
    bind(canary->set,
         0,
         VK_DESCRIPTOR_TYPE_STORAGE_BUFFER,
         makeBuffer(4096, VK_BUFFER_USAGE_STORAGE_BUFFER_BIT, Mem::gpu, "canary"));

    // Long enough to be timed well, short enough to be seldom interrupted by another program's work.
    Timestamps stamps{*this, 1};
    double     us = 0.0;

    while (us < 30.0 && canary->iterations < 1u << 24)
    {
        canary->iterations *= 2;
        us = HUGE_VAL;

        for (int again = 0; again < 3; ++again) // (the shortest: one of them may have been interrupted)
        {
            stamps.reset();
            run([&](VkCommandBuffer cmd)
            {
                stamps.begin(cmd, 0);
                recordCanary(cmd);
                stamps.end(cmd, 0);
            });
            us = std::min(us, stamps.microseconds(0));
        }
    }

    if (us < 30.0)
    {
        fatal("%u steps of arithmetic in %.1f us: this device's timestamps don't see the work", canary->iterations, us);
    }
}

void Base::recordCanary(VkCommandBuffer cmd) const
{
    vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_COMPUTE, canary->pipeline);
    vkCmdBindDescriptorSets(cmd, VK_PIPELINE_BIND_POINT_COMPUTE, canary->layout, 0, 1, &canary->set, 0, nullptr);
    vkCmdPushConstants(cmd, canary->layout, VK_SHADER_STAGE_ALL, 0, sizeof(uint32_t), &canary->iterations);
    vkCmdDispatch(cmd, 1, 1, 1);
}

namespace
{
/// Fills the ratios to the first variant and prints the "time" lines.
void printTimings(std::string_view what, std::vector<Timing>& timings, bool gpu, bool validated, bool raw)
{
    for (Timing& timing : timings)
    {
        std::vector<double> ratios;
        size_t              slower = 0;

        for (size_t round = 0; round < timing.allUs.size(); ++round)
        {
            const double first = timings[0].allUs[round];

            if (first > 0.0)
            {
                ratios.push_back(timing.allUs[round] / first);
                slower += timing.allUs[round] > first ? 1 : 0;
            }
        }

        timing.ratio          = spreadOf(ratios);
        const Spread&     s   = gpu ? timing.gpuUs : timing.cpuUs;
        const std::string key = gpu ? "gpu_us" : "cpu_us";

        Line line{"time"};
        line.add("what", what)
            .add("variant", timing.name)
            .add(key, s.median)
            .add(key + "_p10", s.p10)
            .add(key + "_p90", s.p90)
            .add(key + "_min", s.min)
            .add(key + "_max", s.max);

        if (gpu)
        {
            line.add("record_us", timing.cpuUs.median);
        }

        line.add("against", timings[0].name)
            .add("ratio", timing.ratio.median)
            .add("ratio_p10", timing.ratio.p10)
            .add("ratio_p90", timing.ratio.p90)
            .add("slower_share", ratios.empty() ? 0.0 : static_cast<double>(slower) / static_cast<double>(ratios.size()))
            .add("rounds", s.n)
            .add("validated", validated);

        if (raw)
        {
            line.add("all_us", timing.allUs);
        }
    }
}
} // namespace

std::vector<Timing> Base::measure(std::string_view what, const std::vector<Variant>& variants, const MeasureOptions& options)
{
    if (canary == nullptr)
    {
        makeCanary();
    }

    const size_t rounds = static_cast<size_t>(
        std::max(options.rounds > 0 ? long{options.rounds} : option("repeats", 40), 1L));
    const size_t warmUp = static_cast<size_t>(std::max(options.warmUp, 0));
    const size_t total  = warmUp + rounds;
    const size_t slots  = variants.size() + 1; // the last one: the canary
    const bool   alone  = options.alone || flag("alone");
    const size_t queued = static_cast<size_t>(std::max(option("in-flight", options.inFlight), 1L));

    Timestamps                       stamps{*this, static_cast<uint32_t>(total * slots)};
    Shuffle                          shuffle{slots};
    std::vector<std::vector<double>> recording(variants.size());
    std::vector<double>              megahertz;
    std::vector<uint64_t>            submissions;

    for (size_t round = 0; round < total; ++round)
    {
        VkCommandBuffer cmd = VK_NULL_HANDLE;

        for (const size_t slot : shuffle.next())
        {
            const uint32_t pair = static_cast<uint32_t>(round * slots + slot);

            if (cmd == VK_NULL_HANDLE)
            {
                cmd = begin();
            }

            stamps.begin(cmd, pair);

            if (slot == variants.size())
            {
                recordCanary(cmd);
            }
            else
            {
                const Clock::time_point start = Clock::now();
                variants[slot].record(cmd);
                const double us = microsecondsSince(start);

                if (round >= warmUp)
                {
                    recording[slot].push_back(us);
                }
            }

            stamps.end(cmd, pair);

            if (alone)
            {
                wait(submit(cmd));
                cmd = VK_NULL_HANDLE;
            }
        }

        if (cmd != VK_NULL_HANDLE)
        {
            submissions.push_back(submit(cmd));
        }

        if (const double now = gpuMegahertz(); now > 0.0 && round >= warmUp)
        {
            megahertz.push_back(now);
        }

        if (submissions.size() >= queued)
        {
            wait(submissions[submissions.size() - queued]);
        }
    }

    if (!submissions.empty())
    {
        wait(submissions.back());
    }

    const auto timesOf = [&](size_t slot)
    {
        std::vector<double> times;

        for (size_t round = warmUp; round < total; ++round)
        {
            times.push_back(stamps.microseconds(static_cast<uint32_t>(round * slots + slot)));
        }

        return times;
    };

    std::vector<Timing> timings;

    for (size_t i = 0; i < variants.size(); ++i)
    {
        Timing& timing = timings.emplace_back();
        timing.name    = variants[i].name;
        timing.allUs   = timesOf(i);
        timing.gpuUs   = spreadOf(timing.allUs);
        timing.cpuUs   = spreadOf(recording[i]);
    }

    printTimings(what, timings, true, validated, flag("raw"));

    const std::vector<double> canaryTimes = timesOf(variants.size());
    const Spread              speed       = spreadOf(canaryTimes);
    Line                      line{"clock"};
    line.add("what", what)
        .add("canary_us", speed.median)
        .add("canary_p10", speed.p10)
        .add("canary_p90", speed.p90)
        .add("canary_ns_per_step", speed.median * 1000.0 / canary->iterations);

    if (!megahertz.empty())
    {
        const Spread mhz = spreadOf(megahertz);
        line.add("mhz", mhz.median).add("mhz_min", mhz.min).add("mhz_max", mhz.max);
    }

    if (flag("raw"))
    {
        line.add("all_us", canaryTimes);
    }

    return timings;
}

void Base::printTimes(std::string_view what, std::vector<Timing>& timings)
{
    printTimings(what, timings, true, validated, flag("raw"));
}

std::vector<Timing> Base::measureCpu(std::string_view what, const std::vector<CpuVariant>& variants, const MeasureOptions& options)
{
    const size_t rounds = static_cast<size_t>(
        std::max(options.rounds > 0 ? long{options.rounds} : option("repeats", 40), 1L));
    const size_t warmUp = static_cast<size_t>(std::max(options.warmUp, 0));

    Shuffle             shuffle{variants.size()};
    std::vector<Timing> timings(variants.size());

    for (size_t round = 0; round < warmUp + rounds; ++round)
    {
        for (const size_t slot : shuffle.next())
        {
            const Clock::time_point start = Clock::now();
            variants[slot].run();
            const double us = microsecondsSince(start);

            if (round >= warmUp)
            {
                timings[slot].allUs.push_back(us);
            }
        }
    }

    for (size_t i = 0; i < variants.size(); ++i)
    {
        timings[i].name  = variants[i].name;
        timings[i].cpuUs = spreadOf(timings[i].allUs);
    }

    printTimings(what, timings, false, validated, flag("raw"));
    return timings;
}


////////////////////////////////////////////////////////////
// Expected messages.

ExpectMessages::ExpectMessages(Base&, std::string part) : ExpectMessages{std::move(part)}
{
}

ExpectMessages::ExpectMessages(std::string part)
{
    const std::lock_guard lock{report.messageMutex};
    slot = report.expectations.size();
    report.expectations.push_back({.part = std::move(part)});
}

ExpectMessages::~ExpectMessages()
{
    const std::lock_guard lock{report.messageMutex};
    report.expectations[slot].open = false;
}

uint32_t ExpectMessages::count() const
{
    const std::lock_guard lock{report.messageMutex};
    return report.expectations[slot].count;
}

std::string ExpectMessages::first() const
{
    const std::lock_guard lock{report.messageMutex};
    return report.expectations[slot].first;
}

} // namespace probe
