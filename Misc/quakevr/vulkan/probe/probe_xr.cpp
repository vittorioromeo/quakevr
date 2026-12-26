// probe_xr.cpp -- what only the headset's OpenXR runtime can say (DESIGN.md section 12, Q5 and Q10): its extensions, the
// images it hands out and the density maps with them, and what a frame costs that is drawn into them. A small app of its
// own (com.quakevr.vkprobe, made, installed, run and uninstalled by run_xr.py), since a program of adb's gets no session.
//
// The sections:
//   runtime    the runtime's extensions and swapchain formats (all of them in runtime.txt), what it asks of Vulkan, and
//              whether it makes instance and device for Vulkan 1.1
//   map        a swapchain of two layers with foveation: its density map, one render pass of both layers with it, the tiles,
//              each eye's own centre; plain and subsampled images
//   centre     where the fine part lies: viewport upright and upside down (Q5), the pattern moved
//   steps      a chain of two and three steps that reads the runtime's image in the tile, and what the usage bit costs
//   srgb       an sRGB image drawn through a UNORM view: what is stored, what it costs
//   shown      what the compositor makes of a grey that is stored in each kind (run_xr.py takes the screen's picture)
//   frames     one pass of both layers against an eye a pass, with foveation off, medium and high
// Times are of frames that the compositor got: one variant a frame, the variants shuffled in each round (--repeats=20).
//
// The scene is probe_passes' (probe_passes_kit.hpp). --work, --grid as there; --scale=100: the eye's size in percent of
// what the runtime recommends. For the times: --upright: no negative viewport height; --unorm: swapchains of UNORM that
// aren't mutable, in place of sRGB drawn through a UNORM view; --chain (frames): three steps in place of the scene alone,
// once with the finish that reads the runtime's image and once with the scene in an image of ours.
//
// A runtime may refuse a swapchain: it is named, and what needs it is left out. --refuse=medium tries that with the
// swapchains that have the word in their name, --refuse=all with all of them.

#include "probe_passes_kit.hpp"

#include <android/asset_manager.h>
#include <android/log.h>
#include <android_native_app_glue.h>
#include <jni.h>
#include <sys/stat.h>

#define XR_USE_PLATFORM_ANDROID
#define XR_USE_GRAPHICS_API_VULKAN
#include <openxr/openxr.h>
#include <openxr/openxr_platform.h>

#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <thread>

using namespace passes;

namespace
{
constexpr uint32_t bothEyes = 0b11;

android_app* app = nullptr;

////////////////////////////////////////////////////////////
// What the runtime asks of Vulkan for instance and device: it gets their functions from us. (Its images it makes through
// the system's loader: only the validation layer sees those.)

struct Spy
{
    PFN_vkGetInstanceProcAddr ask        = nullptr;
    uint32_t                  apiVersion = 0;
    std::vector<std::string>  instanceExtensions;
    std::vector<std::string>  deviceExtensions;
};

Spy spy;

VKAPI_ATTR VkResult VKAPI_CALL spyCreateInstance(const VkInstanceCreateInfo*  info,
                                                 const VkAllocationCallbacks* allocator,
                                                 VkInstance*                  made)
{
    spy.apiVersion = info->pApplicationInfo != nullptr ? info->pApplicationInfo->apiVersion : 0;
    spy.instanceExtensions.assign(info->ppEnabledExtensionNames, info->ppEnabledExtensionNames + info->enabledExtensionCount);
    return reinterpret_cast<PFN_vkCreateInstance>(spy.ask(nullptr, "vkCreateInstance"))(info, allocator, made);
}

VKAPI_ATTR VkResult VKAPI_CALL spyCreateDevice(VkPhysicalDevice             gpu,
                                               const VkDeviceCreateInfo*    info,
                                               const VkAllocationCallbacks* allocator,
                                               VkDevice*                    made)
{
    spy.deviceExtensions.assign(info->ppEnabledExtensionNames, info->ppEnabledExtensionNames + info->enabledExtensionCount);
    return vkCreateDevice(gpu, info, allocator, made);
}

VKAPI_ATTR PFN_vkVoidFunction VKAPI_CALL spyAsk(VkInstance instance, const char* name)
{
    for (const auto& [mine, function] :
         {std::pair{"vkGetInstanceProcAddr", reinterpret_cast<PFN_vkVoidFunction>(&spyAsk)},
          std::pair{"vkCreateInstance", reinterpret_cast<PFN_vkVoidFunction>(&spyCreateInstance)},
          std::pair{"vkCreateDevice", reinterpret_cast<PFN_vkVoidFunction>(&spyCreateDevice)}})
    {
        if (std::strcmp(name, mine) == 0)
        {
            return function;
        }
    }

    return spy.ask(instance, name);
}


////////////////////////////////////////////////////////////
// The runtime.

XrInstance theInstance = XR_NULL_HANDLE; // (for the names of its errors)

[[nodiscard]] std::string xrName(XrResult result)
{
    char text[XR_MAX_RESULT_STRING_SIZE] = "";

    if (theInstance == XR_NULL_HANDLE || XR_FAILED(xrResultToString(theInstance, result, text)))
    {
        return textOf("XrResult %d", static_cast<int>(result));
    }

    return text;
}

void checkXr(XrResult result, const char* call, int line)
{
    if (XR_FAILED(result))
    {
        fatal("%s: %s (probe_xr.cpp:%d)", call, xrName(result).c_str(), line);
    }
}

#define PROBE_XR(call) checkXr((call), #call, __LINE__)

[[nodiscard]] const char* stateName(XrSessionState state)
{
    constexpr const char* names[] = {"unknown", "idle", "ready", "synchronized", "visible", "focused", "stopping", "loss pending", "exiting"};
    return static_cast<size_t>(state) < std::size(names) ? names[state] : "?";
}

/// How a swapchain is asked for. Always two layers.
struct ChainDesc
{
    std::string           name;
    VkFormat              format     = VK_FORMAT_R8G8B8A8_SRGB;
    VkFormat              viewFormat = VK_FORMAT_R8G8B8A8_UNORM; // the views'
    bool                  isMutable  = true; // (the runtime is told the two formats, where it can be)
    bool                  foveated   = false;
    bool                  subsampled = false;
    bool                  input      = false; // the input attachment bit
    bool                  readable   = false; // copied from (and sampled, when subsampled)
};

/// A swapchain and what its images are to the base. (Every frame waits for the GPU: nothing uses it when it goes.)
struct Chain
{
    Chain(Base& theBase, ChainDesc theDesc) : base{theBase}, desc{std::move(theDesc)}
    {
    }

    ~Chain()
    {
        std::ranges::for_each(images, [&](Image& image) { base.destroy(image); });

        for (Image& map : maps)
        {
            if (const VkImage theirs = map.image; theirs != VK_NULL_HANDLE) // (the images may share one)
            {
                base.destroy(map);
                std::ranges::replace_if(maps, [&](const Image& other) { return other.image == theirs; }, Image{});
            }
        }

        if (handle != XR_NULL_HANDLE)
        {
            xrDestroySwapchain(handle);
        }
    }

    Chain(const Chain&)            = delete;
    Chain& operator=(const Chain&) = delete;

    Base&              base;
    const ChainDesc    desc;
    XrSwapchain        handle = XR_NULL_HANDLE;
    std::vector<Image> images;
    std::vector<Image> maps; // one for each image, when it is foveated
};

class Runtime
{
public:
    Runtime()
    {
        PFN_xrInitializeLoaderKHR initialize = nullptr;
        xrGetInstanceProcAddr(XR_NULL_HANDLE, "xrInitializeLoaderKHR", reinterpret_cast<PFN_xrVoidFunction*>(&initialize));
        XrLoaderInitInfoAndroidKHR loader{XR_TYPE_LOADER_INIT_INFO_ANDROID_KHR};
        loader.applicationVM      = app->activity->vm;
        loader.applicationContext = app->activity->clazz;

        if (initialize == nullptr)
        {
            fatal("the OpenXR loader has no xrInitializeLoaderKHR");
        }

        PROBE_XR(initialize(reinterpret_cast<const XrLoaderInitInfoBaseHeaderKHR*>(&loader)));

        uint32_t count = 0;
        PROBE_XR(xrEnumerateInstanceExtensionProperties(nullptr, 0, &count, nullptr));
        offered.resize(count, {XR_TYPE_EXTENSION_PROPERTIES});
        PROBE_XR(xrEnumerateInstanceExtensionProperties(nullptr, count, &count, offered.data()));

        std::vector<const char*> names;

        for (const char* const name : {XR_KHR_ANDROID_CREATE_INSTANCE_EXTENSION_NAME,
                                       XR_KHR_VULKAN_ENABLE2_EXTENSION_NAME,
                                       XR_KHR_VULKAN_SWAPCHAIN_FORMAT_LIST_EXTENSION_NAME,
                                       XR_KHR_SWAPCHAIN_USAGE_INPUT_ATTACHMENT_BIT_EXTENSION_NAME,
                                       XR_MND_SWAPCHAIN_USAGE_INPUT_ATTACHMENT_BIT_EXTENSION_NAME,
                                       XR_FB_FOVEATION_EXTENSION_NAME,
                                       XR_FB_FOVEATION_CONFIGURATION_EXTENSION_NAME,
                                       XR_FB_FOVEATION_VULKAN_EXTENSION_NAME,
                                       XR_FB_SWAPCHAIN_UPDATE_STATE_EXTENSION_NAME,
                                       XR_META_VULKAN_SWAPCHAIN_CREATE_INFO_EXTENSION_NAME,
                                       XR_EXT_PERFORMANCE_SETTINGS_EXTENSION_NAME})
        {
            if (offers(name))
            {
                names.push_back(name);
                extensions.insert(name);
            }
        }

        if (!has(XR_KHR_VULKAN_ENABLE2_EXTENSION_NAME))
        {
            fatal("the runtime has no XR_KHR_vulkan_enable2");
        }

        // An extension that no runtime has: is a missing one refused at all?
        names.push_back("XR_QVR_no_such_extension");
        refusesUnknown = makeInstance(names) == XR_ERROR_EXTENSION_NOT_PRESENT;
        names.pop_back();
        PROBE_XR(makeInstance(names));
        theInstance = instance;

        const XrSystemGetInfo which{XR_TYPE_SYSTEM_GET_INFO, nullptr, XR_FORM_FACTOR_HEAD_MOUNTED_DISPLAY};
        PROBE_XR(xrGetSystem(instance, &which, &system));

        PFN_xrGetVulkanGraphicsRequirements2KHR requirementsOf = nullptr;
        find("xrGetVulkanGraphicsRequirements2KHR", requirementsOf);
        PROBE_XR(requirementsOf(instance, system, &requirements));

        count = 0;
        PROBE_XR(xrEnumerateViewConfigurationViews(instance, system, stereo, 0, &count, nullptr));
        std::vector<XrViewConfigurationView> views(count, {XR_TYPE_VIEW_CONFIGURATION_VIEW});
        PROBE_XR(xrEnumerateViewConfigurationViews(instance, system, stereo, count, &count, views.data()));
        recommended = {views[0].recommendedImageRectWidth, views[0].recommendedImageRectHeight};
    }

    [[nodiscard]] bool offers(std::string_view name) const
    {
        return std::ranges::any_of(offered, [&](const XrExtensionProperties& one) { return name == one.extensionName; });
    }

    /// Whether an extension is switched on.
    [[nodiscard]] bool has(const char* name) const
    {
        return extensions.contains(name);
    }

    /// Whether OpenXR's own usage bit makes an image an input attachment.
    [[nodiscard]] bool hasInputBit() const
    {
        return has(XR_KHR_SWAPCHAIN_USAGE_INPUT_ATTACHMENT_BIT_EXTENSION_NAME) ||
               has(XR_MND_SWAPCHAIN_USAGE_INPUT_ATTACHMENT_BIT_EXTENSION_NAME);
    }

    /// Or else Meta's extension, which takes Vulkan's bits.
    [[nodiscard]] bool canBeInput() const
    {
        return hasInputBit() || has(XR_META_VULKAN_SWAPCHAIN_CREATE_INFO_EXTENSION_NAME);
    }

    [[nodiscard]] bool canFoveate() const
    {
        return has(XR_FB_FOVEATION_EXTENSION_NAME) && has(XR_FB_FOVEATION_CONFIGURATION_EXTENSION_NAME) &&
               has(XR_FB_FOVEATION_VULKAN_EXTENSION_NAME) && has(XR_FB_SWAPCHAIN_UPDATE_STATE_EXTENSION_NAME);
    }

    /// The base's instance and device, made by the runtime.
    [[nodiscard]] Config::Maker maker()
    {
        return {.instance = [this](PFN_vkGetInstanceProcAddr ask, const VkInstanceCreateInfo& info, VkInstance* made)
        {
            // (The runtime's own choice of extensions, not ours to mend.)
            const ExpectMessages          theirs{"VUID-vkCreateInstance-ppEnabledExtensionNames-01388"};
            PFN_xrCreateVulkanInstanceKHR create = nullptr;
            find("xrCreateVulkanInstanceKHR", create);
            spy.ask = ask;
            const XrVulkanInstanceCreateInfoKHR mine{XR_TYPE_VULKAN_INSTANCE_CREATE_INFO_KHR, nullptr, system, 0, &spyAsk, &info, nullptr};
            VkResult result = VK_SUCCESS;
            PROBE_XR(create(instance, &mine, made, &result));
            return result;
        },
                .gpu =
                    [this](VkInstance vulkan)
        {
            PFN_xrGetVulkanGraphicsDevice2KHR get = nullptr;
            find("xrGetVulkanGraphicsDevice2KHR", get);
            const XrVulkanGraphicsDeviceGetInfoKHR which{XR_TYPE_VULKAN_GRAPHICS_DEVICE_GET_INFO_KHR, nullptr, system, vulkan};
            VkPhysicalDevice                       gpu = VK_NULL_HANDLE;
            PROBE_XR(get(instance, &which, &gpu));
            return gpu;
        },
                .device =
                    [this](PFN_vkGetInstanceProcAddr, VkPhysicalDevice gpu, const VkDeviceCreateInfo& info, VkDevice* made)
        {
            PFN_xrCreateVulkanDeviceKHR create = nullptr;
            find("xrCreateVulkanDeviceKHR", create);
            const XrVulkanDeviceCreateInfoKHR mine{
                XR_TYPE_VULKAN_DEVICE_CREATE_INFO_KHR, nullptr, system, 0, &spyAsk, gpu, &info, nullptr};
            VkResult result = VK_SUCCESS;
            PROBE_XR(create(instance, &mine, made, &result));
            return result;
        }};
    }

    /// The session, on the base's queue; ends when the base does.
    void start(Base& theBase)
    {
        base = &theBase;
        XrGraphicsBindingVulkan2KHR binding{XR_TYPE_GRAPHICS_BINDING_VULKAN2_KHR};
        binding.instance         = base->instance;
        binding.physicalDevice   = base->gpu;
        binding.device           = base->device;
        binding.queueFamilyIndex = base->queues[0].family;
        binding.queueIndex       = base->queues[0].index;
        const XrSessionCreateInfo info{XR_TYPE_SESSION_CREATE_INFO, &binding, 0, system};
        PROBE_XR(xrCreateSession(instance, &info, &session));
        base->atExit([this] { xrDestroySession(session); });

        XrReferenceSpaceCreateInfo where{XR_TYPE_REFERENCE_SPACE_CREATE_INFO};
        where.referenceSpaceType               = XR_REFERENCE_SPACE_TYPE_LOCAL;
        where.poseInReferenceSpace.orientation = {0.f, 0.f, 0.f, 1.f};
        PROBE_XR(xrCreateReferenceSpace(session, &where, &space));

        uint32_t count = 0;
        PROBE_XR(xrEnumerateSwapchainFormats(session, 0, &count, nullptr));
        formats.resize(count);
        PROBE_XR(xrEnumerateSwapchainFormats(session, count, &count, formats.data()));

        if (canFoveate())
        {
            find("xrCreateFoveationProfileFB", createProfile);
            find("xrDestroyFoveationProfileFB", destroyProfile);
            find("xrUpdateSwapchainFB", updateSwapchain);
        }
    }

    /// Android's and the runtime's events; `wait`: up to a tenth of a second for the next of Android's.
    void pump(bool wait = false)
    {
        android_poll_source* source = nullptr;
        int                  events = 0;

        while (ALooper_pollOnce(wait ? 100 : 0, nullptr, &events, reinterpret_cast<void**>(&source)) >= 0)
        {
            wait = false;

            if (source != nullptr)
            {
                source->process(app, source);
            }

            if (app->destroyRequested != 0)
            {
                fatal("the app was closed");
            }
        }

        XrEventDataBuffer event{XR_TYPE_EVENT_DATA_BUFFER};

        while (xrPollEvent(instance, &event) == XR_SUCCESS)
        {
            if (event.type == XR_TYPE_EVENT_DATA_SESSION_STATE_CHANGED)
            {
                follow(reinterpret_cast<const XrEventDataSessionStateChanged&>(event).state);
            }

            event = {XR_TYPE_EVENT_DATA_BUFFER};
        }
    }

    /// A frame for the compositor: `draw` records what goes into the swapchain's image of that number, `after` runs once
    /// the GPU is done with it and before the image is given back. Waits for a frame that will be shown.
    void frame(const Chain&                                              chain,
               const std::function<void(VkCommandBuffer, uint32_t image)>& draw,
               const std::function<void(uint32_t image)>&                 after = {})
    {
        const auto start = std::chrono::steady_clock::now();

        while (!tryFrame(chain, draw, after))
        {
            if (std::chrono::steady_clock::now() - start > std::chrono::seconds{25})
            {
                fatal("the runtime wants no frames: the session is %s (is the headset awake?)", stateName(state));
            }
        }
    }

    /// Null when the runtime refuses it, or has no density map for it: that is said, and what needs it has to do without.
    [[nodiscard]] std::unique_ptr<Chain> makeChain(const ChainDesc& desc, XrFoveationLevelFB level = XR_FOVEATION_LEVEL_NONE_FB)
    {
        XrSwapchainCreateInfo info{XR_TYPE_SWAPCHAIN_CREATE_INFO};
        info.usageFlags = XR_SWAPCHAIN_USAGE_COLOR_ATTACHMENT_BIT;
        info.usageFlags |= desc.isMutable ? XR_SWAPCHAIN_USAGE_MUTABLE_FORMAT_BIT : 0;
        info.usageFlags |= desc.input && hasInputBit() ? XR_SWAPCHAIN_USAGE_INPUT_ATTACHMENT_BIT_KHR : 0;
        info.usageFlags |= desc.readable ? XR_SWAPCHAIN_USAGE_TRANSFER_SRC_BIT | XR_SWAPCHAIN_USAGE_SAMPLED_BIT : 0;
        info.format      = desc.format;
        info.sampleCount = 1;
        info.width       = eye.width;
        info.height      = eye.height;
        info.faceCount   = 1;
        info.arraySize   = 2;
        info.mipCount    = 1;

        XrSwapchainCreateInfoFoveationFB foveation{XR_TYPE_SWAPCHAIN_CREATE_INFO_FOVEATION_FB};
        foveation.flags = XR_SWAPCHAIN_CREATE_FOVEATION_FRAGMENT_DENSITY_MAP_BIT_FB;
        XrVulkanSwapchainCreateInfoMETA more{XR_TYPE_VULKAN_SWAPCHAIN_CREATE_INFO_META};
        more.additionalCreateFlags = desc.subsampled ? VkFlags{VK_IMAGE_CREATE_SUBSAMPLED_BIT_EXT} : VkFlags{0};
        more.additionalUsageFlags = desc.input && !hasInputBit() ? VkFlags{VK_IMAGE_USAGE_INPUT_ATTACHMENT_BIT} : VkFlags{0};
        const std::array<VkFormat, 2>            both{desc.format, desc.viewFormat};
        XrVulkanSwapchainFormatListCreateInfoKHR list{XR_TYPE_VULKAN_SWAPCHAIN_FORMAT_LIST_CREATE_INFO_KHR};
        list.viewFormatCount = desc.format == desc.viewFormat ? 1 : 2;
        list.viewFormats     = both.data();

        const auto add = [&](auto& structure)
        {
            structure.next = const_cast<void*>(info.next);
            info.next      = &structure;
        };

        if (desc.foveated)
        {
            add(foveation);
        }

        if (more.additionalCreateFlags != 0 || more.additionalUsageFlags != 0)
        {
            add(more);
        }

        if (desc.isMutable && has(XR_KHR_VULKAN_SWAPCHAIN_FORMAT_LIST_EXTENSION_NAME))
        {
            add(list);
        }

        auto chain = std::make_unique<Chain>(*base, desc);

        const std::string refused = base->textOption("refuse", "");
        const bool        planted = refused == "all" || (!refused.empty() && desc.name.find(refused) != std::string::npos);

        if (const XrResult result = planted ? XR_ERROR_FEATURE_UNSUPPORTED : xrCreateSwapchain(session, &info, &chain->handle);
            XR_FAILED(result))
        {
            value("xr, a swapchain the runtime refuses: " + desc.name, xrName(result));
            return nullptr;
        }

        uint32_t count = 0;
        PROBE_XR(xrEnumerateSwapchainImages(chain->handle, 0, &count, nullptr));
        std::vector<XrSwapchainImageFoveationVulkanFB> maps(count, {XR_TYPE_SWAPCHAIN_IMAGE_FOVEATION_VULKAN_FB});
        std::vector<XrSwapchainImageVulkan2KHR>        images(count, {XR_TYPE_SWAPCHAIN_IMAGE_VULKAN2_KHR});

        for (uint32_t i = 0; i < count && desc.foveated; ++i)
        {
            images[i].next = &maps[i];
        }

        PROBE_XR(xrEnumerateSwapchainImages(
            chain->handle, count, &count, reinterpret_cast<XrSwapchainImageBaseHeader*>(images.data())));

        if (desc.foveated && std::ranges::any_of(maps, [](const auto& map) { return map.image == VK_NULL_HANDLE; }))
        {
            value("xr, a swapchain without a density map: " + desc.name, "left out");
            return nullptr;
        }

        for (uint32_t i = 0; i < count; ++i)
        {
            chain->images.push_back(base->adopt(images[i].image,
                                                {.format = desc.viewFormat,
                                                 .width  = eye.width,
                                                 .height = eye.height,
                                                 .layers = 2,
                                                 .usage  = colourTarget,
                                                 .array  = true,
                                                 .flags = desc.subsampled ? VkFlags{VK_IMAGE_CREATE_SUBSAMPLED_BIT_EXT} : VkFlags{0}}));

            if (desc.foveated)
            {
                const auto  same = std::ranges::find(chain->maps, maps[i].image, &Image::image);
                const Image map  = same != chain->maps.end() ? *same
                                                             : base->adopt(maps[i].image,
                                                                           {.format = VK_FORMAT_R8G8_UNORM,
                                                                            .width  = maps[i].width,
                                                                            .height = maps[i].height,
                                                                            .layers = 2,
                                                                            .usage = VK_IMAGE_USAGE_FRAGMENT_DENSITY_MAP_BIT_EXT,
                                                                            .array = true});
                chain->maps.push_back(map);
            }
        }

        if (desc.foveated)
        {
            setFoveation(*chain, level);
        }

        return chain;
    }

    void setFoveation(const Chain& chain, XrFoveationLevelFB level, float degreesUp = 0.f)
    {
        XrFoveationLevelProfileCreateInfoFB how{XR_TYPE_FOVEATION_LEVEL_PROFILE_CREATE_INFO_FB};
        how.level          = level;
        how.verticalOffset = degreesUp;
        how.dynamic        = XR_FOVEATION_DYNAMIC_DISABLED_FB;
        const XrFoveationProfileCreateInfoFB info{XR_TYPE_FOVEATION_PROFILE_CREATE_INFO_FB, &how};
        XrFoveationProfileFB                 profile = XR_NULL_HANDLE;
        PROBE_XR(createProfile(session, &info, &profile));
        XrSwapchainStateFoveationFB state{XR_TYPE_SWAPCHAIN_STATE_FOVEATION_FB};
        state.profile = profile;
        PROBE_XR(updateSwapchain(chain.handle, reinterpret_cast<const XrSwapchainStateBaseHeaderFB*>(&state)));
        PROBE_XR(destroyProfile(profile));
    }

    XrInstance                                instance = XR_NULL_HANDLE;
    XrSystemId                                system   = XR_NULL_SYSTEM_ID;
    XrSession                                 session  = XR_NULL_HANDLE;
    XrSessionState                            state    = XR_SESSION_STATE_UNKNOWN;
    XrGraphicsRequirementsVulkan2KHR          requirements{XR_TYPE_GRAPHICS_REQUIREMENTS_VULKAN2_KHR};
    std::vector<XrExtensionProperties>        offered;
    std::set<std::string, std::less<>>        extensions; // switched on
    std::vector<int64_t>                      formats;
    std::array<XrView, 2>                     views{{{XR_TYPE_VIEW}, {XR_TYPE_VIEW}}}; // the last frame's
    XrDuration                                period = 0;                              // between two frames
    VkExtent2D                                recommended{};
    VkExtent2D                                eye{}; // of all swapchains
    bool                                      refusesUnknown = false;

private:
    static constexpr XrViewConfigurationType stereo = XR_VIEW_CONFIGURATION_TYPE_PRIMARY_STEREO;

    [[nodiscard]] XrResult makeInstance(const std::vector<const char*>& names)
    {
        XrInstanceCreateInfoAndroidKHR android{XR_TYPE_INSTANCE_CREATE_INFO_ANDROID_KHR};
        android.applicationVM       = app->activity->vm;
        android.applicationActivity = app->activity->clazz;
        XrInstanceCreateInfo info{XR_TYPE_INSTANCE_CREATE_INFO, &android};
        std::strcpy(info.applicationInfo.applicationName, "Vulkan probe");
        info.applicationInfo.apiVersion = XR_API_VERSION_1_0;
        info.enabledExtensionCount      = static_cast<uint32_t>(names.size());
        info.enabledExtensionNames      = names.data();
        return xrCreateInstance(&info, &instance);
    }

    template <typename Function>
    void find(const char* name, Function& function) const
    {
        PROBE_XR(xrGetInstanceProcAddr(instance, name, reinterpret_cast<PFN_xrVoidFunction*>(&function)));
    }

    void follow(XrSessionState next)
    {
        note("session: %s", stateName(next));
        state = next;

        if (next == XR_SESSION_STATE_READY)
        {
            const XrSessionBeginInfo info{XR_TYPE_SESSION_BEGIN_INFO, nullptr, stereo};
            PROBE_XR(xrBeginSession(session, &info));
            running = true;

            if (has(XR_EXT_PERFORMANCE_SETTINGS_EXTENSION_NAME))
            {
                PFN_xrPerfSettingsSetPerformanceLevelEXT setLevel = nullptr;
                find("xrPerfSettingsSetPerformanceLevelEXT", setLevel);
                setLevel(session, XR_PERF_SETTINGS_DOMAIN_CPU_EXT, XR_PERF_SETTINGS_LEVEL_SUSTAINED_HIGH_EXT);
                setLevel(session, XR_PERF_SETTINGS_DOMAIN_GPU_EXT, XR_PERF_SETTINGS_LEVEL_SUSTAINED_HIGH_EXT);
            }
        }
        else if (next == XR_SESSION_STATE_STOPPING)
        {
            PROBE_XR(xrEndSession(session));
            running = false;
        }
        else if (next == XR_SESSION_STATE_EXITING || next == XR_SESSION_STATE_LOSS_PENDING)
        {
            fatal("the runtime ended the session");
        }
    }

    /// One turn of the frame loop; whether something was drawn.
    [[nodiscard]] bool tryFrame(const Chain&                                              chain,
                                const std::function<void(VkCommandBuffer, uint32_t image)>& draw,
                                const std::function<void(uint32_t image)>&                 after)
    {
        pump(!running);

        if (!running)
        {
            return false;
        }

        XrFrameState timing{XR_TYPE_FRAME_STATE};
        PROBE_XR(xrWaitFrame(session, nullptr, &timing));
        PROBE_XR(xrBeginFrame(session, nullptr));
        period = timing.predictedDisplayPeriod;

        const XrViewLocateInfo where{XR_TYPE_VIEW_LOCATE_INFO, nullptr, stereo, timing.predictedDisplayTime, space};
        XrViewState            seen{XR_TYPE_VIEW_STATE};
        uint32_t               count = 0;
        PROBE_XR(xrLocateViews(session, &where, &seen, 2, &count, views.data()));

        std::array<XrCompositionLayerProjectionView, 2> eyes{};
        XrCompositionLayerProjection                    layer{XR_TYPE_COMPOSITION_LAYER_PROJECTION};
        const auto* const layers = reinterpret_cast<const XrCompositionLayerBaseHeader*>(&layer);
        XrFrameEndInfo    end{XR_TYPE_FRAME_END_INFO, nullptr, timing.predictedDisplayTime, XR_ENVIRONMENT_BLEND_MODE_OPAQUE};
        const bool        shown = timing.shouldRender == XR_TRUE;

        if (shown)
        {
            uint32_t                          image = 0;
            const XrSwapchainImageAcquireInfo acquire{XR_TYPE_SWAPCHAIN_IMAGE_ACQUIRE_INFO};
            const XrSwapchainImageWaitInfo    wait{XR_TYPE_SWAPCHAIN_IMAGE_WAIT_INFO, nullptr, XR_INFINITE_DURATION};
            const XrSwapchainImageReleaseInfo release{XR_TYPE_SWAPCHAIN_IMAGE_RELEASE_INFO};
            PROBE_XR(xrAcquireSwapchainImage(chain.handle, &acquire, &image));
            PROBE_XR(xrWaitSwapchainImage(chain.handle, &wait));
            base->run([&](VkCommandBuffer cmd) { draw(cmd, image); });

            if (after)
            {
                after(image);
            }

            PROBE_XR(xrReleaseSwapchainImage(chain.handle, &release));

            for (uint32_t i = 0; i < 2; ++i)
            {
                eyes[i]      = {XR_TYPE_COMPOSITION_LAYER_PROJECTION_VIEW};
                eyes[i].pose = views[i].pose;
                eyes[i].fov  = views[i].fov;

                if ((seen.viewStateFlags & XR_VIEW_STATE_ORIENTATION_VALID_BIT) == 0) // (nobody holds it: no tracking)
                {
                    eyes[i].pose.orientation = {0.f, 0.f, 0.f, 1.f};
                }

                eyes[i].subImage.swapchain        = chain.handle;
                eyes[i].subImage.imageRect.extent = {static_cast<int32_t>(eye.width), static_cast<int32_t>(eye.height)};
                eyes[i].subImage.imageArrayIndex  = i;
            }

            layer.space    = space;
            layer.viewCount = 2;
            layer.views    = eyes.data();
            end.layerCount = 1;
            end.layers     = &layers;
        }

        PROBE_XR(xrEndFrame(session, &end));
        return shown;
    }

    Base*                           base            = nullptr;
    XrSpace                         space           = XR_NULL_HANDLE;
    bool                            running         = false;
    PFN_xrCreateFoveationProfileFB  createProfile   = nullptr;
    PFN_xrDestroyFoveationProfileFB destroyProfile  = nullptr;
    PFN_xrUpdateSwapchainFB         updateSwapchain = nullptr;
};


////////////////////////////////////////////////////////////
// What is drawn.

/// A way to draw the frame.
struct Kind
{
    std::string  name;
    const Chain* chain      = nullptr;
    bool         map        = true;  // with the chain's density map, when it has one
    bool         smokeStep  = false; // smoke in a step of its own that reads the scene's depth; else none at all
    bool         finishStep = false; // a last step reads the scene's colour and writes the runtime's image
    bool         ownColour  = false; // with finishStep: the scene's colour is an image of the probe's own, in the tile alone
    bool         apart      = false; // an eye a pass
    bool         flipped    = true;  // a negative viewport height, as the runtime's images want it
    bool         sizes      = false; // the sizes of the fragments in place of the scene
    bool         wrongMap   = false; // with apart: the right eye takes the left one's layer of the map, on purpose
    uint32_t     extraWork  = 0;     // so many steps of arithmetic more a fragment
    uint32_t     ballast    = 0;     // so many large colours more (4 at most), that nothing writes: the tiles get smaller
    const Image* target     = nullptr; // an image of the probe's own in the runtime's place, which then gets nothing
};

/// What all sections use.
struct Rig
{
    Rig(Base& theBase, Runtime& theRuntime) :
        base{theBase},
        runtime{theRuntime},
        work{static_cast<uint32_t>(base.option("work", 24))},
        upright{base.flag("upright")},
        unorm{base.flag("unorm")},
        scene{base, static_cast<uint32_t>(base.option("grid", 8))}
    {
    }

    /// The swapchains that are timed: sRGB, mutable and drawn through a UNORM view, or with --unorm simply UNORM.
    [[nodiscard]] std::unique_ptr<Chain> timedChain(ChainDesc desc, XrFoveationLevelFB level = XR_FOVEATION_LEVEL_NONE_FB) const
    {
        if (unorm)
        {
            desc.format    = VK_FORMAT_R8G8B8A8_UNORM;
            desc.isMutable = false;
        }

        return runtime.makeChain(desc, level);
    }

    /// Whether the plain images of a swapchain can have a density map; says what is left out when not.
    [[nodiscard]] bool foveatesPlain(const char* section) const
    {
        const bool device = base.has("fragmentDensityMapNonSubsampledImages");

        if (!runtime.canFoveate() || !device)
        {
            value(textOf("xr, %s with foveation, left out", section),
                  device ? "the runtime has no foveation for Vulkan" : "the device lacks fragmentDensityMapNonSubsampledImages");
        }

        return runtime.canFoveate() && device;
    }

    [[nodiscard]] Image image(VkFormat format, VkImageUsageFlags usage, bool transient, bool subsampled, const char* name) const
    {
        return base.makeImage({.format    = format,
                               .width     = runtime.eye.width,
                               .height    = runtime.eye.height,
                               .layers    = 2,
                               .usage     = usage,
                               .array     = true,
                               .transient = transient,
                               .flags     = subsampled ? VkFlags{VK_IMAGE_CREATE_SUBSAMPLED_BIT_EXT} : VkFlags{0},
                               .name      = name});
    }

    /// The depth that all kinds share, in the tile alone.
    [[nodiscard]] const Image& depth(bool subsampled)
    {
        Image& found = depths[subsampled ? 1 : 0];

        if (found.image == VK_NULL_HANDLE)
        {
            found = image(VK_FORMAT_D24_UNORM_S8_UINT, depthTarget | VK_IMAGE_USAGE_INPUT_ATTACHMENT_BIT, true, subsampled, "depth");
        }

        return found;
    }

    /// The scene's colour of the kinds with ownColour.
    [[nodiscard]] const Image& tileColour(bool subsampled)
    {
        Image& found = tiles[subsampled ? 1 : 0];

        if (found.image == VK_NULL_HANDLE)
        {
            constexpr VkImageUsageFlags usage = colourTarget | VK_IMAGE_USAGE_INPUT_ATTACHMENT_BIT;
            found = image(VK_FORMAT_R8G8B8A8_UNORM, usage, true, subsampled, "colour in the tile");
        }

        return found;
    }

    /// The large colours of the kinds with ballast.
    [[nodiscard]] const std::array<Image, 4>& ballast(bool subsampled)
    {
        std::array<Image, 4>& found = ballasts[subsampled ? 1 : 0];

        for (Image& one : found)
        {
            if (one.image == VK_NULL_HANDLE)
            {
                one = image(VK_FORMAT_R32G32B32A32_SFLOAT, colourTarget, true, subsampled, "ballast");
            }
        }

        return found;
    }

    Base&          base;
    Runtime&       runtime;
    const uint32_t work;
    const bool     upright; // --upright
    const bool     unorm;   // --unorm
    Scene          scene;

private:
    std::array<Image, 2>                depths; // for plain images, for subsampled ones
    std::array<Image, 2>                tiles;
    std::array<std::array<Image, 4>, 2> ballasts;
};

/// A kind's passes, one set for each image of its swapchain.
class Drawn
{
public:
    Drawn(Rig& theRig, Kind theKind) : kind{std::move(theKind)}, rig{theRig}
    {
        for (uint32_t i = 0; i < kind.chain->images.size(); ++i)
        {
            Parts& parts = images.emplace_back(kind.apart ? 2 : 1);

            for (uint32_t eye = 0; eye < parts.size(); ++eye)
            {
                fill(parts[eye], i, eye);
            }
        }
    }

    void record(VkCommandBuffer cmd, uint32_t image) const
    {
        const Parts& parts = images[image];

        for (uint32_t eye = 0; eye < parts.size(); ++eye)
        {
            const Part& part = parts[eye];
            part.pass->begin(cmd, kind.flipped);
            vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, pipelines[eye].solid);
            rig.scene.bind(cmd);
            rig.scene.drawOpaque(cmd, Order::mixed, eye);

            if (kind.smokeStep)
            {
                const std::array<VkDescriptorSet, 2> sets{rig.scene.viewSet, part.smoke.set};
                part.pass->next(cmd, kind.flipped);
                rig.scene.bind(cmd);
                vkCmdBindDescriptorSets(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, part.smoke.layout, 0, 2, sets.data(), 0, nullptr);
                vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, pipelines[eye].smoke);
                rig.scene.drawBlended(cmd, eye);
            }

            if (kind.finishStep)
            {
                part.pass->next(cmd, kind.flipped);
                drawFull(cmd, rig.scene, part.finish, pipelines[eye].finish);
            }

            part.pass->end(cmd);
        }
    }

    [[nodiscard]] const Pass& pass(uint32_t image = 0, uint32_t eye = 0) const
    {
        return *images[image][eye].pass;
    }

    const Kind kind;

private:
    struct Part
    {
        std::optional<Pass> pass;
        Reader              smoke;
        Reader              finish;
    };
    using Parts = std::vector<Part>;

    struct Pipelines
    {
        VkPipeline solid  = VK_NULL_HANDLE;
        VkPipeline smoke  = VK_NULL_HANDLE;
        VkPipeline finish = VK_NULL_HANDLE;
    };

    void fill(Part& part, uint32_t image, uint32_t eye)
    {
        Base&         base  = rig.base;
        const Chain&  chain = *kind.chain;
        const Image&  depth = rig.depth(chain.desc.subsampled);
        const bool    map   = kind.map && chain.desc.foveated;
        PassDesc      desc{.size        = rig.runtime.eye,
                           .viewMask    = kind.apart ? 0 : bothEyes,
                           .attachments = {{.image = kind.target != nullptr ? kind.target : &chain.images[image]},
                                           {.image = &depth, .store = VK_ATTACHMENT_STORE_OP_DONT_CARE}}};
        uint32_t      scene = 0;

        if (map)
        {
            desc.densityMap = static_cast<uint32_t>(desc.attachments.size());
            desc.attachments.push_back({.image = &chain.maps[image]});
        }

        if (kind.ownColour)
        {
            scene                    = static_cast<uint32_t>(desc.attachments.size());
            desc.attachments[0].load = VK_ATTACHMENT_LOAD_OP_DONT_CARE;
            desc.attachments.push_back({.image = &rig.tileColour(chain.desc.subsampled), .store = VK_ATTACHMENT_STORE_OP_DONT_CARE});
        }

        desc.steps.push_back({.colours = {scene}, .depth = 1});

        for (uint32_t i = 0; i < kind.ballast; ++i)
        {
            desc.steps[0].colours.push_back(static_cast<uint32_t>(desc.attachments.size()));
            desc.attachments.push_back({.image = &rig.ballast(chain.desc.subsampled)[i], .store = VK_ATTACHMENT_STORE_OP_DONT_CARE});
        }

        if (kind.smokeStep)
        {
            desc.steps.push_back({.colours = {scene}, .depth = 1, .depthReadOnly = true, .inputs = {1}});
        }

        if (kind.finishStep)
        {
            desc.steps.push_back({.colours = {0}, .inputs = {scene}});
        }

        if (kind.apart)
        {
            for (Attachment& what : desc.attachments)
            {
                what.layer = eye;
            }

            if (map && kind.wrongMap)
            {
                desc.attachments[*desc.densityMap].layer = 0;
            }
        }

        part.pass.emplace(base, desc);
        const Pass& pass = *part.pass;

        if (kind.smokeStep)
        {
            const VkImageView view = base.makeView(depth,
                                                   {.aspect    = VK_IMAGE_ASPECT_DEPTH_BIT,
                                                    .baseLayer = eye,
                                                    .layers    = kind.apart ? 1u : 2u});
            part.smoke             = makeReader(base, rig.scene, {{view, pass.layoutIn(1, 1)}}, VK_NULL_HANDLE);
        }

        const uint32_t last = static_cast<uint32_t>(desc.steps.size()) - 1;

        if (kind.finishStep)
        {
            part.finish = makeReader(base, rig.scene, {{pass.viewOf(scene), pass.layoutIn(last, scene)}}, VK_NULL_HANDLE);
        }

        if (image > 0) // (the passes of all images are compatible: one set of pipelines)
        {
            return;
        }

        Look solid{.constants = {{0, rig.work + kind.extraWork}, {1, 1}}, .firstAlone = true};

        if (kind.sizes)
        {
            solid.frag = "probe_passes.frag.size";
        }

        pipelines[eye].solid = rig.scene.pipeline(pass, solid);

        if (kind.smokeStep)
        {
            const Look smoke{.frag       = "probe_passes_soft.frag.tile",
                             .layout     = part.smoke.layout,
                             .blend      = alphaBlend(),
                             .depthWrite = false};
            pipelines[eye].smoke = rig.scene.pipeline(pass, smoke, 1);
        }

        if (kind.finishStep)
        {
            pipelines[eye].finish = makeFull(base, pass, last, part.finish, "probe_passes_finish.frag");
        }
    }

    Rig&                     rig;
    std::vector<Parts>       images;
    std::array<Pipelines, 2> pipelines;
};

using Eyes = std::array<Pixels, 2>;

/// Copies a subsampled image, which only a sampler made for it can read, into a plain one, and that to the CPU.
class Unpacker
{
public:
    explicit Unpacker(Rig& theRig) :
        rig{theRig},
        shown{rig.image(VK_FORMAT_R8G8B8A8_UNORM, colourTarget | copySource, false, false, "unpacked")},
        sampler{rig.base.makeSampler({.filter  = VK_FILTER_NEAREST,
                                      .mip     = VK_SAMPLER_MIPMAP_MODE_NEAREST,
                                      .address = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE,
                                      .flags   = VK_SAMPLER_CREATE_SUBSAMPLED_BIT_EXT})}
    {
    }

    [[nodiscard]] Eyes read(const Image& image)
    {
        Base&        base   = rig.base;
        const Reader reader = makeReader(base, rig.scene, {{image.view}}, sampler, true);

        for (uint32_t layer = 0; layer < 2; ++layer)
        {
            const Pass pass{base,
                            {.size        = rig.runtime.eye,
                             .attachments = {{.image = &shown, .load = VK_ATTACHMENT_LOAD_OP_DONT_CARE, .layer = layer}},
                             .steps       = {{.colours = {0}}}}};
            const VkPipeline pipeline = makeFull(base, pass, 0, reader, "probe_passes_finish.frag.unpack");
            base.run([&](VkCommandBuffer cmd)
            {
                base.barrier(cmd, image, use::colour, use::sampledInFragment);
                pass.begin(cmd);
                drawFull(cmd, rig.scene, reader, pipeline, layer);
                pass.end(cmd);
                base.barrier(cmd, image, use::sampledInFragment, use::colour);
            });
        }

        return {base.readImage(shown, use::colour, {.layer = 0}), base.readImage(shown, use::colour, {.layer = 1})};
    }

private:
    Rig&            rig;
    const Image     shown;
    const VkSampler sampler;
};

/// Both layers of what a kind draws, from a frame that the compositor gets. A few frames go before it: a change of the
/// foveation need not be there in the next one.
[[nodiscard]] Eyes picturesOf(Rig& rig, const Drawn& drawn, Unpacker* unpacker = nullptr)
{
    const Chain& chain = *drawn.kind.chain;
    Eyes         eyes;

    for (uint32_t i = 0; i < 4; ++i)
    {
        rig.runtime.frame(chain, [&](VkCommandBuffer cmd, uint32_t image) { drawn.record(cmd, image); });
    }

    rig.runtime.frame(chain,
                      [&](VkCommandBuffer cmd, uint32_t image) { drawn.record(cmd, image); },
                      [&](uint32_t image)
    {
        if (chain.desc.subsampled)
        {
            eyes = unpacker->read(chain.images[image]);
            return;
        }

        eyes = {rig.base.readImage(chain.images[image], use::colour, {.layer = 0}),
                rig.base.readImage(chain.images[image], use::colour, {.layer = 1})};
    });

    return eyes;
}

/// Times the kinds in frames that the compositor gets, one kind a frame, the order shuffled in each round. Those whose
/// swapchain the runtime refused are left out. Two more are timed, which say what the times are worth: the first kind again,
/// and the first with a quarter more arithmetic, which has to come out dearer in nine rounds of ten, as its twin must not.
std::vector<Timing> timeKinds(Rig& rig, const std::string& what, std::vector<Kind> kinds)
{
    std::erase_if(kinds, [](const Kind& kind) { return kind.chain == nullptr; });

    if (kinds.empty())
    {
        value("xr, " + what, "not timed: no swapchain for it");
        return {};
    }

    Kind twin   = kinds[0];
    twin.name   = "the same again";
    Kind dearer = kinds[0];
    dearer.name = "a quarter more work a pixel";
    dearer.extraWork += std::max(rig.work / 4, 1u);
    kinds.insert(kinds.begin() + 1, {std::move(twin), std::move(dearer)});

    std::vector<std::unique_ptr<Drawn>> drawn;

    for (const Kind& kind : kinds)
    {
        drawn.push_back(std::make_unique<Drawn>(rig, kind));
        drawn.back()->pass().describe("xr, " + what + ", " + kind.name);
    }

    constexpr size_t warmUp = 3;
    const size_t     rounds = static_cast<size_t>(std::max(rig.base.option("repeats", 20), 1L));
    Timestamps       stamps{rig.base, static_cast<uint32_t>(drawn.size())};
    Shuffle          shuffle{drawn.size()};

    std::vector<Timing>              timings(drawn.size());
    std::vector<std::vector<double>> recording(drawn.size());
    std::vector<double>              megahertz;

    for (size_t round = 0; round < warmUp + rounds; ++round)
    {
        stamps.reset();

        for (const size_t i : shuffle.next())
        {
            const uint32_t pair = static_cast<uint32_t>(i);
            double         cpu  = 0.0;
            rig.runtime.frame(*drawn[i]->kind.chain,
                              [&](VkCommandBuffer cmd, uint32_t image)
            {
                stamps.begin(cmd, pair);
                const auto start = std::chrono::steady_clock::now();
                drawn[i]->record(cmd, image);
                cpu = std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now() - start).count();
                stamps.end(cmd, pair);
            });

            if (round >= warmUp)
            {
                timings[i].allUs.push_back(stamps.microseconds(pair));
                recording[i].push_back(cpu);
            }
        }

        if (const double now = gpuMegahertz(); now > 0.0 && round >= warmUp)
        {
            megahertz.push_back(now);
        }
    }

    for (size_t i = 0; i < drawn.size(); ++i)
    {
        timings[i].name  = drawn[i]->kind.name;
        timings[i].gpuUs = spreadOf(timings[i].allUs);
        timings[i].cpuUs = spreadOf(recording[i]);
    }

    rig.base.printTimes("xr, " + what, timings);

    if (!megahertz.empty())
    {
        const Spread mhz = spreadOf(megahertz);
        Line{"value"}
            .add("name", "xr, " + what + ", the GPU's clock")
            .add("value", mhz.median)
            .add("unit", "MHz")
            .add("min", mhz.min)
            .add("max", mhz.max);
    }

    if (!rig.base.validated && rounds >= 10) // (times under the layer say nothing, nor do a few)
    {
        const auto show = [](const Spread& ratio) { return textOf("x%.3f (%.3f to %.3f)", ratio.median, ratio.p10, ratio.p90); };
        const Spread& same = timings[1].ratio;
        const Spread& more = timings[2].ratio;
        check("xr, " + what + ": the same again costs the same",
              same.p10 <= 1.0 && same.p90 >= 1.0 && std::abs(same.median - 1.0) < 0.03,
              "%s",
              show(same).c_str());
        fault("xr, " + what + ": more work a pixel is noticed", more.p10 > 1.0, "%s", show(more).c_str());
    }

    return timings;
}

[[nodiscard]] Difference differenceOf(const Eyes& a, const Eyes& b, uint32_t tolerance = 1)
{
    const Difference left  = passes::differenceOf(a[0], b[0], tolerance);
    const Difference right = passes::differenceOf(a[1], b[1], tolerance);
    return {left.count + right.count, std::max(left.most, right.most)};
}

void checkSame(const std::string& name, const Eyes& a, const Eyes& b)
{
    const Difference found = differenceOf(a, b);
    check(name,
          found.count == 0,
          "%u texels differ by more than 1/255, by %.0f at most",
          found.count,
          static_cast<double>(found.most));
}

/// What the images of a swapchain are: their memory (a compressed image needs more), and with --layer what the validation
/// layer says of them, asked by views that they can't have.
void describeChain(Rig& rig, const Chain& chain, bool askLayer = false)
{
    Base& base = rig.base;

    const auto say = [&](const std::string& what, VkImage image, const std::string& handedOut)
    {
        const VkImageMemoryRequirementsInfo2 which{.sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_REQUIREMENTS_INFO_2, .image = image};
        VkMemoryRequirements2                needs{.sType = VK_STRUCTURE_TYPE_MEMORY_REQUIREMENTS_2};
        vkGetImageMemoryRequirements2(base.device, &which, &needs);
        Line{"value"}
            .add("name", "xr, " + chain.desc.name + ", " + what)
            .add("value", textOf("%s, %.0f KiB each", handedOut.c_str(), static_cast<double>(needs.memoryRequirements.size) / 1024.0));

        if (!askLayer || !base.validated)
        {
            return;
        }

        const auto refusal = [&](VkFormat format, uint32_t layers, VkImageUsageFlags usage)
        {
            const VkImageViewUsageCreateInfo narrowed{.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_USAGE_CREATE_INFO, .usage = usage};
            const VkImageViewCreateInfo      info{.sType            = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO,
                                                  .pNext            = usage != 0 ? &narrowed : nullptr,
                                                  .image            = image,
                                                  .viewType         = VK_IMAGE_VIEW_TYPE_2D_ARRAY,
                                                  .format           = format,
                                                  .subresourceRange = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, layers}};
            const ExpectMessages             extra{base, "VUID-VkImageViewCreateInfo-pNext-02662"};
            const ExpectMessages             other{base, "VkImageView"};
            VkImageView                      view = VK_NULL_HANDLE;

            if (vkCreateImageView(base.device, &info, nullptr, &view) == VK_SUCCESS)
            {
                vkDestroyImageView(base.device, view, nullptr);
            }

            return usage != 0 ? extra.first() : other.first();
        };

        const VkFormat    theirs = what == "a density map" ? VK_FORMAT_R8G8_UNORM : chain.desc.viewFormat;
        const std::string name   = "xr, " + chain.desc.name + ", " + what + ", by the layer: ";
        uint32_t          layers = 1;

        while (layers < 8 && refusal(theirs, layers + 1, 0).empty())
        {
            ++layers;
        }

        std::string usages;

        for (const auto& [bit, word] : {std::pair{VK_IMAGE_USAGE_TRANSFER_SRC_BIT, "copy-from "},
                                        std::pair{VK_IMAGE_USAGE_TRANSFER_DST_BIT, "copy-to "},
                                        std::pair{VK_IMAGE_USAGE_SAMPLED_BIT, "sampled "},
                                        std::pair{VK_IMAGE_USAGE_STORAGE_BIT, "storage "},
                                        std::pair{VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT, "colour "},
                                        std::pair{VK_IMAGE_USAGE_INPUT_ATTACHMENT_BIT, "input "},
                                        std::pair{VK_IMAGE_USAGE_FRAGMENT_DENSITY_MAP_BIT_EXT, "density-map "}})
        {
            usages += refusal(theirs, 1, bit).empty() ? word : "";
        }

        value(name + "layers", layers);
        value(name + "usage", usages);

        for (const VkFormat format : {VK_FORMAT_R8G8B8A8_UNORM, VK_FORMAT_R8G8B8A8_SRGB, VK_FORMAT_R8G8B8A8_UINT, VK_FORMAT_R8G8_UNORM})
        {
            const std::string words = refusal(format, 1, 0);
            value(name + "a view as " + formatName(format), words.empty() ? "taken" : words);
        }
    };

    say("an image", chain.images[0].image, textOf("%zu images", chain.images.size()));

    if (!chain.maps.empty())
    {
        say("a density map", chain.maps[0].image, textOf("%ux%u", chain.maps[0].desc.width, chain.maps[0].desc.height));
    }
}


////////////////////////////////////////////////////////////
// runtime

void testRuntime(Rig& rig, const std::string& folder)
{
    Runtime&             runtime = rig.runtime;
    XrInstanceProperties mine{XR_TYPE_INSTANCE_PROPERTIES};
    PROBE_XR(xrGetInstanceProperties(runtime.instance, &mine));
    XrSystemProperties system{XR_TYPE_SYSTEM_PROPERTIES};
    PROBE_XR(xrGetSystemProperties(runtime.instance, runtime.system, &system));

    const auto version = [](XrVersion number)
    {
        return textOf("%u.%u.%u",
                      static_cast<uint32_t>(XR_VERSION_MAJOR(number)),
                      static_cast<uint32_t>(XR_VERSION_MINOR(number)),
                      static_cast<uint32_t>(XR_VERSION_PATCH(number)));
    };

    const std::string name = textOf("%s %s, on %s", mine.runtimeName, version(mine.runtimeVersion).c_str(), system.systemName);
    value("xr, the runtime", name);
    value("xr, the Vulkan versions it takes",
          version(runtime.requirements.minApiVersionSupported) + " to " + version(runtime.requirements.maxApiVersionSupported));
    value("xr, the eye it recommends", textOf("%ux%u", runtime.recommended.width, runtime.recommended.height));

    std::FILE* const file = std::fopen((folder + "/runtime.txt").c_str(), "w");

    if (file == nullptr)
    {
        fatal("can't write runtime.txt");
    }

    std::fprintf(file, "%s\n\nExtensions, with their versions:\n", name.c_str());
    std::vector<std::string> all;

    for (const XrExtensionProperties& one : runtime.offered)
    {
        all.push_back(textOf("%s %u", one.extensionName, one.extensionVersion));
    }

    std::ranges::sort(all);

    for (const std::string& one : all)
    {
        std::fprintf(file, "  %s\n", one.c_str());
    }

    Line{"value"}.add("name", "xr, extensions").add("value", all.size()).add("list", all);
    std::fprintf(file, "\nFormats of swapchains, the runtime's favourite first:\n");
    std::vector<std::string> formats;

    for (const int64_t format : runtime.formats)
    {
        formats.push_back(formatName(static_cast<VkFormat>(format)));
        std::fprintf(file, "  %s\n", formats.back().c_str());
    }

    Line{"value"}.add("name", "xr, formats of swapchains").add("value", formats.size()).add("list", formats);

    for (const auto& [title, list] : {std::pair{"instance", &spy.instanceExtensions}, std::pair{"device", &spy.deviceExtensions}})
    {
        std::fprintf(file, "\nExtensions of the Vulkan %s, ours and the runtime's:\n", title);

        for (const std::string& one : *list)
        {
            const bool ours = rig.base.extensions.contains(one);
            std::fprintf(file, "  %s%s\n", one.c_str(), ours ? "" : "   (not asked for by the probe)");
        }
    }

    std::fclose(file);

    for (const char* const wanted : {"XR_KHR_swapchain_usage_input_attachment_bit",
                                     "XR_MND_swapchain_usage_input_attachment_bit",
                                     "XR_FB_foveation_vulkan",
                                     "XR_FB_swapchain_update_state",
                                     "XR_FB_swapchain_update_state_vulkan",
                                     "XR_KHR_vulkan_enable2",
                                     "XR_FB_composition_layer_image_layout",
                                     "XR_META_vulkan_swapchain_create_info",
                                     "XR_KHR_vulkan_swapchain_format_list",
                                     "XR_META_foveation_eye_tracked"})
    {
        value(textOf("xr, has %s", wanted), runtime.offers(wanted) ? "yes" : "no");
    }

    fault("xr: an extension that no runtime has is refused", runtime.refusesUnknown);
    const uint32_t made = spy.apiVersion;
    value("xr, the Vulkan version its instance was made for",
          textOf("%u.%u", VK_API_VERSION_MAJOR(made), VK_API_VERSION_MINOR(made)));

    if (rig.base.device11)
    {
        check("xr: the runtime makes instance and device for Vulkan 1.1",
              VK_API_VERSION_MAJOR(made) == 1 && VK_API_VERSION_MINOR(made) == 1);
    }

    for (const VkFormat format : {VK_FORMAT_R8G8B8A8_SRGB, VK_FORMAT_B8G8R8A8_SRGB, VK_FORMAT_R8G8B8A8_UNORM})
    {
        value(textOf("xr, swapchains of %s", formatName(format)),
              std::ranges::find(runtime.formats, int64_t{format}) != runtime.formats.end() ? "yes" : "no");
    }
}


////////////////////////////////////////////////////////////
// map, centre

/// Where a view looks straight ahead, as shares of the width from the left and of the height from the top.
struct Ahead
{
    double x, y;
};

[[nodiscard]] Ahead aheadOf(const XrFovf& fov)
{
    const double left  = std::tan(-fov.angleLeft);
    const double right = std::tan(fov.angleRight);
    const double up    = std::tan(fov.angleUp);
    const double down  = std::tan(-fov.angleDown);
    return {left / (left + right), up / (up + down)};
}

/// The middle of the fine part, as shares; and how much is fine.
struct Fine
{
    double x, y, share;
};

using Fines = std::array<Fine, 2>; // (an eye each)

[[nodiscard]] Fines finesOf(const Eyes& eyes)
{
    const auto of = [](const Pixels& pixels)
    {
        const Fovea seen = foveaOf(pixels, false);
        return Fine{seen.centreX / pixels.width, seen.centreY / pixels.height, seen.fine};
    };
    return {of(eyes[0]), of(eyes[1])};
}

[[nodiscard]] std::string wordsOf(const Fines& fine)
{
    return textOf("left (%.3f, %.3f), %.0f%% fine; right (%.3f, %.3f), %.0f%% fine",
                  fine[0].x,
                  fine[0].y,
                  fine[0].share * 100.0,
                  fine[1].x,
                  fine[1].y,
                  fine[1].share * 100.0);
}

/// Does each eye's fine part lie across where that eye looks straight ahead, and not where the other does?
[[nodiscard]] bool ownCentres(const Fines& fine, const std::array<Ahead, 2>& ahead)
{
    const double near = std::abs(ahead[0].x - ahead[1].x) / 3.0;
    return std::abs(fine[0].x - ahead[0].x) < near && std::abs(fine[1].x - ahead[1].x) < near;
}

void testMap(Rig& rig)
{
    Base&    base    = rig.base;
    Runtime& runtime = rig.runtime;

    if (!runtime.canFoveate())
    {
        value("xr, map", "the runtime has no foveation for Vulkan");
        return;
    }

    std::vector<std::unique_ptr<Chain>> chains;

    if (base.has("fragmentDensityMapNonSubsampledImages"))
    {
        chains.push_back(runtime.makeChain({.name = "plain images", .foveated = true, .readable = true}, XR_FOVEATION_LEVEL_HIGH_FB));
    }

    if (runtime.has(XR_META_VULKAN_SWAPCHAIN_CREATE_INFO_EXTENSION_NAME))
    {
        chains.push_back(runtime.makeChain({.name = "subsampled images", .foveated = true, .subsampled = true, .readable = true},
                                           XR_FOVEATION_LEVEL_HIGH_FB));
    }

    std::erase(chains, nullptr);
    check("xr: the runtime makes a foveated swapchain of two layers", !chains.empty());
    Unpacker unpacker{rig};

    for (const std::unique_ptr<Chain>& chain : chains)
    {
        const std::string images = chain->desc.name;
        describeChain(rig, *chain, true);

        // With tiles as they come, and with small ones, which show the map better: a tile has one density.
        for (const Kind& kind : {Kind{.name = "one pass"},
                                 Kind{.name = "an eye a pass", .apart = true},
                                 Kind{.name = "one pass, small tiles", .ballast = 4},
                                 Kind{.name = "an eye a pass, small tiles", .apart = true, .ballast = 4},
                                 Kind{.name = "small tiles, the left eye's map for both", .apart = true, .wrongMap = true, .ballast = 4}})
        {
            Kind mine  = kind;
            mine.chain = chain.get();
            mine.sizes = true;
            const Drawn sizes{rig, mine};
            const Eyes  eyes = picturesOf(rig, sizes, &unpacker);
            sizes.pass().describe("xr, " + images + ", " + kind.name);

            const std::array<Ahead, 2> ahead{aheadOf(runtime.views[0].fov), aheadOf(runtime.views[1].fov)};
            const Fines                fine = finesOf(eyes);
            Line{"value"}
                .add("name", "xr, " + images + ", " + kind.name + ", the fine parts' middles")
                .add("value", wordsOf(fine))
                .add("straight_ahead", textOf("left (%.3f, %.3f), right (%.3f, %.3f)", ahead[0].x, ahead[0].y, ahead[1].x, ahead[1].y))
                .add("sizes_left", fragmentSizes(eyes[0]))
                .add("sizes_right", fragmentSizes(eyes[1]));
            check("xr: the map works, " + images + ", " + kind.name,
                  fine[0].share > 0.0 && fine[0].share < 0.9 && fine[1].share > 0.0 && fine[1].share < 0.9,
                  "%s",
                  wordsOf(fine).c_str());

            if (kind.ballast == 0) // (large tiles have one density for both centres)
            {
                continue;
            }

            if (std::abs(ahead[0].x - ahead[1].x) < 0.06)
            {
                value("xr, each eye's own centre", "can't be told here: both eyes look ahead at the same place of their images");
            }
            else if (kind.wrongMap)
            {
                fault("xr: the other eye's map is noticed, " + images, !ownCentres(fine, ahead), "%s", wordsOf(fine).c_str());
            }
            else
            {
                check("xr: each eye has a centre of its own, " + images + ", " + kind.name,
                      ownCentres(fine, ahead),
                      "%s",
                      wordsOf(fine).c_str());
            }

            if (!kind.apart)
            {
                base.savePng(chain->desc.subsampled ? "xr_map_subsampled_left" : "xr_map_left", eyes[0]);
                base.savePng(chain->desc.subsampled ? "xr_map_subsampled_right" : "xr_map_right", eyes[1]);
            }
        }

        // The same swapchain without its map in the pass, and with foveation switched off.
        if (!chain->desc.subsampled)
        {
            const Drawn without{rig, {.name = "no map in the pass", .chain = chain.get(), .map = false, .sizes = true}};
            fault("xr: a pass without the map is noticed", finesOf(picturesOf(rig, without))[0].share > 0.9);
        }

        const Drawn sizes{rig, {.name = "level none", .chain = chain.get(), .sizes = true}};
        runtime.setFoveation(*chain, XR_FOVEATION_LEVEL_NONE_FB);
        const Fines off = finesOf(picturesOf(rig, sizes, &unpacker));
        fault("xr: foveation of level none is noticed, " + images, off[0].share > 0.9, "%s", wordsOf(off).c_str());
    }

    // What subsampled images save.
    if (chains.size() == 2)
    {
        const auto plain      = rig.timedChain({.name = "plain", .foveated = true}, XR_FOVEATION_LEVEL_HIGH_FB);
        const auto subsampled = rig.timedChain({.name = "subsampled", .foveated = true, .subsampled = true}, XR_FOVEATION_LEVEL_HIGH_FB);
        const std::vector<Kind> kinds{{.name = "plain images", .chain = plain.get()},
                                      {.name = "subsampled images", .chain = subsampled.get()},
                                      {.name = "plain images, an eye a pass", .chain = plain.get(), .apart = true},
                                      {.name = "subsampled images, an eye a pass", .chain = subsampled.get(), .apart = true},
                                      {.name = "plain images, smaller tiles", .chain = plain.get(), .ballast = 1},
                                      {.name = "plain images, still smaller tiles", .chain = plain.get(), .ballast = 2}};
        timeKinds(rig, "foveation high, kinds of images", kinds);
    }
}

void testCentre(Rig& rig)
{
    Runtime& runtime = rig.runtime;

    if (!runtime.canFoveate())
    {
        value("xr, centre, left out", "the runtime has no foveation for Vulkan");
        return;
    }

    const bool  plain = rig.base.has("fragmentDensityMapNonSubsampledImages");
    const auto  chain = runtime.makeChain({.name = "centre", .foveated = true, .subsampled = !plain, .readable = true},
                                         XR_FOVEATION_LEVEL_HIGH_FB);

    if (chain == nullptr)
    {
        return;
    }

    Unpacker    unpacker{rig};
    const Drawn down{rig, {.name = "upside down", .chain = chain.get(), .sizes = true, .ballast = 4}};
    const Drawn up{rig, {.name = "upright", .chain = chain.get(), .flipped = false, .sizes = true, .ballast = 4}};
    const auto  see = [&](const Drawn& drawn) { return finesOf(picturesOf(rig, drawn, &unpacker)); };

    // Rows of the image: 0 is the first in memory, which the compositor shows at the top.
    constexpr float degrees = 15.f; // the pattern moved up
    const Fines     flipped = see(down);
    const Fines     upright = see(up);
    runtime.setFoveation(*chain, XR_FOVEATION_LEVEL_HIGH_FB, degrees);
    const Fines flippedUp = see(down);
    const Fines uprightUp = see(up);
    runtime.setFoveation(*chain, XR_FOVEATION_LEVEL_HIGH_FB, -degrees);
    const Fines flippedDown = see(down);

    for (uint32_t eye = 0; eye < 2; ++eye)
    {
        const Ahead ahead = aheadOf(runtime.views[eye].fov);
        value(textOf("xr, straight ahead, the %s eye", eye == 0 ? "left" : "right"), textOf("(%.3f, %.3f)", ahead.x, ahead.y));
    }

    for (const auto& [name, fine] : {std::pair{"negative viewport height", &flipped},
                                     std::pair{"positive viewport height", &upright},
                                     std::pair{"negative, the pattern moved 15 degrees up", &flippedUp},
                                     std::pair{"positive, the pattern moved 15 degrees up", &uprightUp},
                                     std::pair{"negative, the pattern moved 15 degrees down", &flippedDown}})
    {
        value(textOf("xr, centre, %s", name), wordsOf(*fine));
    }

    constexpr double near     = 0.02;
    const auto       sameRows = [](const Fines& a, const Fines& b)
    { return std::abs(a[0].y - b[0].y) < near && std::abs(a[1].y - b[1].y) < near; };
    const auto earlier = [](const Fines& a, const Fines& b) { return a[0].y < b[0].y - near && a[1].y < b[1].y - near; };
    const auto rows    = [](const Fines& fine) { return textOf("(%.3f, %.3f)", fine[0].y, fine[1].y); };

    check("xr: the map lies in the image's rows, whatever the viewport",
          sameRows(flipped, upright) && sameRows(flippedUp, uprightUp),
          "%s, %s; moved up %s, %s",
          rows(flipped).c_str(),
          rows(upright).c_str(),
          rows(flippedUp).c_str(),
          rows(uprightUp).c_str());
    check("xr: a pattern moved up lies in earlier rows, which are the upper ones",
          earlier(flippedUp, flipped) && earlier(flipped, flippedDown),
          "%s up, %s, %s down",
          rows(flippedUp).c_str(),
          rows(flipped).c_str(),
          rows(flippedDown).c_str());
    // What a runtime would draw that took the image to be the other way up.
    fault("xr: a pattern on the wrong side is noticed", !earlier(flippedDown, flipped) && !sameRows(flippedDown, flippedUp));
}


////////////////////////////////////////////////////////////
// steps, srgb, frames

void testSteps(Rig& rig)
{
    Runtime&   runtime  = rig.runtime;
    const bool canInput = runtime.canBeInput();
    const bool map      = rig.foveatesPlain("steps");
    value("xr, a swapchain's images as input attachments",
          runtime.hasInputBit() ? "by OpenXR's own usage bit"
          : canInput            ? "by XR_META_vulkan_swapchain_create_info's additionalUsageFlags"
                                : "no: the runtime has no extension for it");

    // Is the picture right that a chain in the runtime's image gives? Against a chain that only writes that image.
    if (const auto readable = runtime.makeChain({.name = "steps", .input = canInput, .readable = true}); readable != nullptr)
    {
        const Drawn soft{rig, {.name = "two steps", .chain = readable.get(), .smokeStep = true}};
        const Drawn own{rig, {.name = "own", .chain = readable.get(), .smokeStep = true, .finishStep = true, .ownColour = true}};
        const Eyes  softPicture = picturesOf(rig, soft);
        const Eyes  ownPicture  = picturesOf(rig, own);
        describeChain(rig, *readable, true);
        fault("xr: a missing finish is noticed", differenceOf(softPicture, ownPicture).count > 0);
        rig.base.savePng("xr_steps", ownPicture[0]);
        own.pass().describe("xr, three steps, the scene in an image of ours");

        if (canInput)
        {
            const Drawn read{rig, {.name = "read", .chain = readable.get(), .smokeStep = true, .finishStep = true}};
            const Drawn apart{rig, {.name = "read", .chain = readable.get(), .smokeStep = true, .finishStep = true, .apart = true}};
            checkSame("xr: a chain that reads the runtime's image in the tile gives the same picture", ownPicture, picturesOf(rig, read));
            checkSame("xr: the same, an eye a pass", ownPicture, picturesOf(rig, apart));
            read.pass().describe("xr, three steps in the runtime's image");
        }
    }

    for (const auto& [where, level] : {std::pair{"no foveation", XR_FOVEATION_LEVEL_NONE_FB},
                                       std::pair{"foveation medium", XR_FOVEATION_LEVEL_MEDIUM_FB},
                                       std::pair{"foveation high", XR_FOVEATION_LEVEL_HIGH_FB}})
    {
        const bool foveated = level != XR_FOVEATION_LEVEL_NONE_FB;

        if (foveated && !map)
        {
            continue;
        }

        const std::string name  = textOf("steps, %s", where);
        const auto        plain = rig.timedChain({.name = name, .foveated = foveated}, level);
        const auto        input = canInput ? rig.timedChain({.name = name + ", with the usage bit", .foveated = foveated, .input = true}, level)
                                           : nullptr;
        std::vector<Kind> kinds;
        const auto        add = [&](Kind kind, const std::unique_ptr<Chain>& chain)
        {
            kind.chain   = chain.get();
            kind.flipped = !rig.upright;
            kinds.push_back(std::move(kind));
        };

        for (const Chain* const chain : {plain.get(), input.get()})
        {
            if (chain != nullptr)
            {
                describeChain(rig, *chain);
            }
        }

        add({.name = "one step"}, plain);
        add({.name = "two steps (smoke reads the depth)", .smokeStep = true}, plain);
        add({.name = "finish, the scene in an image of ours", .finishStep = true, .ownColour = true}, plain);
        add({.name = "three steps, the scene in an image of ours", .smokeStep = true, .finishStep = true, .ownColour = true}, plain);
        add({.name = "one step, the image has the usage bit"}, input);
        add({.name = "two steps, the image has the usage bit", .smokeStep = true}, input);
        add({.name = "finish reads the runtime's image", .finishStep = true}, input);
        add({.name = "three steps, the finish reads the runtime's image", .smokeStep = true, .finishStep = true}, input);
        timeKinds(rig, name, std::move(kinds));
    }
}

/// Fills the images of a swapchain with 0.5, through their views.
class Halves
{
public:
    Halves(Rig& rig, const Chain& chain) : size{rig.runtime.eye}
    {
        for (const Image& image : chain.images)
        {
            passes.push_back(std::make_unique<Pass>(
                rig.base,
                PassDesc{.size = size, .viewMask = bothEyes, .attachments = {{.image = &image}}, .steps = {{.colours = {0}}}}));
        }
    }

    void record(VkCommandBuffer cmd, uint32_t image) const
    {
        const VkClearAttachment half{.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT,
                                     .clearValue = {.color = {.float32 = {0.5f, 0.5f, 0.5f, 1.f}}}};
        const VkClearRect       all{.rect = {{0, 0}, size}, .layerCount = 1}; // (of each view)
        passes[image]->begin(cmd);
        vkCmdClearAttachments(cmd, 1, &half, 1, &all);
        passes[image]->end(cmd);
    }

private:
    VkExtent2D                         size;
    std::vector<std::unique_ptr<Pass>> passes;
};

[[nodiscard]] int storedHalf(Rig& rig, const Chain& chain)
{
    const Halves halves{rig, chain};
    int          stored = 0;
    rig.runtime.frame(chain,
                      [&](VkCommandBuffer cmd, uint32_t image) { halves.record(cmd, image); },
                      [&](uint32_t image)
    {
        const Pixels pixels = rig.base.readImage(chain.images[image], use::colour, {.layer = 1});
        stored              = pixels.raw(pixels.width / 2, pixels.height / 2)[0];
    });
    return stored;
}

void testSrgb(Rig& rig)
{
    Base&    base    = rig.base;
    Runtime& runtime = rig.runtime;

    // 0.5 drawn through a UNORM view stays 128; an sRGB view makes 188 of it.
    const auto stores = [&](const char* name, ChainDesc desc, int expected)
    {
        desc.readable    = true;
        const auto chain = runtime.makeChain(desc);

        if (chain == nullptr)
        {
            return -1;
        }

        const int stored = storedHalf(rig, *chain);
        check(textOf("xr: 0.5 is stored as it should be: %s", name),
              std::abs(stored - expected) <= 1,
              "stored as %d, expected %d",
              stored,
              expected);
        return stored;
    };

    const ChainDesc viewed{.name = "sRGB, mutable, UNORM view"};
    const ChainDesc encoded{.name = "sRGB, sRGB view", .viewFormat = VK_FORMAT_R8G8B8A8_SRGB, .isMutable = false};
    const ChainDesc both{.name = "sRGB, mutable, sRGB view", .viewFormat = VK_FORMAT_R8G8B8A8_SRGB};
    const ChainDesc unorm{.name = "UNORM", .format = VK_FORMAT_R8G8B8A8_UNORM, .isMutable = false};
    stores("sRGB, mutable, UNORM view", viewed, 128);
    stores("UNORM", unorm, 128);

    if (const int wrong = stores("sRGB view", encoded, 188); wrong >= 0)
    {
        fault("xr: an sRGB view in the UNORM view's place is noticed", std::abs(wrong - 128) > 1, "stored as %d", wrong);
    }

    // Images of the probe's own in the same frames: would a list of the formats that the views have help?
    const auto own = [&](VkImageCreateFlags flags, std::vector<VkFormat> formats, const char* name)
    {
        return base.makeImage({.width       = runtime.eye.width,
                               .height      = runtime.eye.height,
                               .layers      = 2,
                               .usage       = colourTarget | VK_IMAGE_USAGE_SAMPLED_BIT,
                               .array       = true,
                               .flags       = flags,
                               .viewFormats = std::move(formats),
                               .name        = name});
    };
    const Image ownPlain    = own(0, {}, "own");
    const Image ownListed   = own(0, {VK_FORMAT_R8G8B8A8_SRGB}, "own, mutable, formats named");
    const Image ownUnlisted = own(VK_IMAGE_CREATE_MUTABLE_FORMAT_BIT, {}, "own, mutable");

    for (const Image* const image : {&ownPlain, &ownListed, &ownUnlisted})
    {
        const VkImageMemoryRequirementsInfo2 which{.sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_REQUIREMENTS_INFO_2, .image = image->image};
        VkMemoryRequirements2                needs{.sType = VK_STRUCTURE_TYPE_MEMORY_REQUIREMENTS_2};
        vkGetImageMemoryRequirements2(base.device, &which, &needs);
        value(textOf("xr, memory of an image: %s", image->desc.name), static_cast<double>(needs.memoryRequirements.size) / 1024.0, "KiB");
    }

    const bool map = rig.foveatesPlain("srgb");

    for (const bool foveated : {false, true})
    {
        if (foveated && !map)
        {
            continue;
        }

        const auto with = [&](ChainDesc desc)
        {
            desc.foveated = foveated;
            auto chain    = runtime.makeChain(desc, XR_FOVEATION_LEVEL_MEDIUM_FB);

            if (chain != nullptr)
            {
                describeChain(rig, *chain, !foveated);
            }

            return chain;
        };
        const auto viewedChain  = with(viewed);
        const auto encodedChain = with(encoded);
        const auto bothChain    = with(both);
        const auto unormChain   = with(unorm);
        const auto copiedChain  = with({.name = "UNORM, asked for copying from", .format = VK_FORMAT_R8G8B8A8_UNORM, .isMutable = false, .readable = true});
        std::vector<Kind> kinds;
        const auto        add = [&](Kind kind)
        {
            kind.flipped = !rig.upright;
            kinds.push_back(std::move(kind));
        };
        add({.name = "UNORM", .chain = unormChain.get()});
        add({.name = "UNORM, asked for copying from", .chain = copiedChain.get()});
        add({.name = "sRGB, sRGB view", .chain = encodedChain.get()});
        add({.name = "sRGB, mutable, sRGB view", .chain = bothChain.get()});
        add({.name = "sRGB, mutable, UNORM view", .chain = viewedChain.get()});
        add({.name = "sRGB, sRGB view, written by a finish, the scene in an image of ours", .chain = encodedChain.get(), .finishStep = true, .ownColour = true});
        add({.name = "sRGB, mutable, UNORM view, written by a finish, the scene in an image of ours", .chain = viewedChain.get(), .finishStep = true, .ownColour = true});
        add({.name = "an image of ours", .chain = unormChain.get(), .target = &ownPlain});
        add({.name = "an image of ours, mutable, formats named", .chain = unormChain.get(), .target = &ownListed});
        add({.name = "an image of ours, mutable", .chain = unormChain.get(), .target = &ownUnlisted});
        timeKinds(rig, foveated ? "formats and views, foveation medium" : "formats and views", std::move(kinds));
    }
}

/// Shows a grey of 128 in each kind of swapchain, long enough for run_xr.py to take the screen's picture.
void testShown(Rig& rig)
{
    Runtime& runtime = rig.runtime;
    const ChainDesc viewed{.name = "sRGB, mutable, UNORM view"};
    const ChainDesc encoded{.name = "sRGB, sRGB view", .viewFormat = VK_FORMAT_R8G8B8A8_SRGB, .isMutable = false};
    const ChainDesc unorm{.name = "UNORM", .format = VK_FORMAT_R8G8B8A8_UNORM, .isMutable = false};

    // (The brighter one lies between the others: a picture that came late would show it. The first may still be black.)
    for (const ChainDesc& desc : {viewed, encoded, unorm, encoded, viewed})
    {
        const auto chain = runtime.makeChain(desc);

        if (chain == nullptr)
        {
            continue;
        }

        const Halves halves{rig, *chain};
        const auto  start = std::chrono::steady_clock::now();
        const char* const stored = desc.viewFormat == VK_FORMAT_R8G8B8A8_SRGB ? "188" : "128";
        value("xr, shown now", desc.name + ", " + stored + " stored");

        while (std::chrono::steady_clock::now() - start < std::chrono::seconds{9})
        {
            runtime.frame(*chain, [&](VkCommandBuffer cmd, uint32_t image) { halves.record(cmd, image); });
        }
    }
}

void testFrames(Rig& rig)
{
    Runtime&   runtime = rig.runtime;
    const bool map     = rig.foveatesPlain("frames");
    const bool steps   = rig.base.flag("chain"); // the whole chain of three steps in place of the scene alone

    /// Where the scene's colour is: a chain's finish reads it there.
    struct Form
    {
        const char* name;
        bool        ownColour;
        bool        input;
    };
    std::vector<Form> forms;

    if (steps && runtime.canBeInput())
    {
        forms.push_back({", the finish reads the runtime's image", false, true});
    }

    forms.push_back({steps ? ", the scene in an image of ours" : "", steps, false});

    std::vector<std::pair<const char*, XrFoveationLevelFB>> levels{{"foveation off", XR_FOVEATION_LEVEL_NONE_FB}};

    if (map)
    {
        levels.push_back({"medium", XR_FOVEATION_LEVEL_MEDIUM_FB});
        levels.push_back({"high", XR_FOVEATION_LEVEL_HIGH_FB});
    }

    std::vector<std::unique_ptr<Chain>> chains;
    std::vector<Kind>                   kinds;

    for (const auto& [level, foveation] : levels)
    {
        for (const Form& form : forms)
        {
            const std::string where    = std::string{level} + form.name;
            const bool        foveated = foveation != XR_FOVEATION_LEVEL_NONE_FB;
            chains.push_back(rig.timedChain({.name = "frames, " + where, .foveated = foveated, .input = form.input}, foveation));

            if (chains.back() == nullptr)
            {
                continue;
            }

            for (const char* const way : {"one pass, ", "one pass again, ", "an eye a pass, "})
            {
                kinds.push_back({.name       = way + where,
                                 .chain      = chains.back().get(),
                                 .smokeStep  = steps,
                                 .finishStep = steps,
                                 .ownColour  = form.ownColour,
                                 .apart      = std::string_view{way} == "an eye a pass, ",
                                 .flipped    = !rig.upright});
            }
        }
    }

    const std::string         title   = steps ? "frames, three steps" : "frames";
    const std::vector<Timing> timings = timeKinds(rig, title, std::move(kinds));
    value("xr, the time between two frames", static_cast<double>(runtime.period) / 1000.0, "us");

    // Against another kind than the first, inside each round.
    const auto compare = [&](const std::string& name, const std::string& against)
    {
        const auto one   = std::ranges::find(timings, name, &Timing::name);
        const auto other = std::ranges::find(timings, against, &Timing::name);

        if (one == timings.end() || other == timings.end())
        {
            return;
        }

        std::vector<double> ratios;

        for (size_t round = 0; round < other->allUs.size(); ++round)
        {
            ratios.push_back(one->allUs[round] / other->allUs[round]);
        }

        const Spread ratio = spreadOf(ratios);
        Line{"value"}
            .add("name", textOf("xr, %s: %s against %s", title.c_str(), name.c_str(), against.c_str()))
            .add("value", ratio.median)
            .add("p10", ratio.p10)
            .add("p90", ratio.p90);
    };

    for (const auto& [level, foveation] : levels)
    {
        for (const Form& form : forms)
        {
            const std::string where = std::string{level} + form.name;
            compare("one pass again, " + where, "one pass, " + where);
            compare("an eye a pass, " + where, "one pass, " + where);

            if (foveation != XR_FOVEATION_LEVEL_NONE_FB)
            {
                compare("one pass, " + where, std::string{"one pass, foveation off"} + form.name);
            }
        }

        if (forms.size() == 2)
        {
            compare(std::string{"one pass, "} + level + forms[0].name, std::string{"one pass, "} + level + forms[1].name);
        }
    }
}


////////////////////////////////////////////////////////////
// The app.

/// The activity's extra `args`: the probe's arguments (am start ... --es args '--only=map --repeats=10').
[[nodiscard]] std::vector<std::string> argumentsOf()
{
    JNIEnv* env = nullptr;
    app->activity->vm->AttachCurrentThread(&env, nullptr);
    const jobject   activity = app->activity->clazz;
    const jclass    type     = env->GetObjectClass(activity);
    const jobject   intent   = env->CallObjectMethod(activity, env->GetMethodID(type, "getIntent", "()Landroid/content/Intent;"));
    const jmethodID get = env->GetMethodID(env->GetObjectClass(intent), "getStringExtra", "(Ljava/lang/String;)Ljava/lang/String;");
    const auto      text = static_cast<jstring>(env->CallObjectMethod(intent, get, env->NewStringUTF("args")));

    std::vector<std::string> words{"probe_xr"};

    if (text != nullptr)
    {
        const char* const  all = env->GetStringUTFChars(text, nullptr);
        const std::string  line{all};
        env->ReleaseStringUTFChars(text, all);

        for (size_t at = 0; at < line.size();)
        {
            const size_t end = std::min(line.find(' ', at), line.size());

            if (end > at)
            {
                words.push_back(line.substr(at, end - at));
            }

            at = end + 1;
        }
    }

    return words;
}

/// The shaders out of the package, where the base reads files.
void unpackShaders(const std::string& folder)
{
    mkdir(folder.c_str(), 0700);
    AAssetManager* const assets = app->activity->assetManager;
    AAssetDir* const     list   = AAssetManager_openDir(assets, "shaders");

    while (const char* const name = AAssetDir_getNextFileName(list))
    {
        AAsset* const    asset = AAssetManager_open(assets, (std::string{"shaders/"} + name).c_str(), AASSET_MODE_BUFFER);
        std::FILE* const file  = std::fopen((folder + "/" + name).c_str(), "wb");

        if (asset == nullptr || file == nullptr)
        {
            fatal("can't unpack the shader %s", name);
        }

        std::fwrite(AAsset_getBuffer(asset), 1, static_cast<size_t>(AAsset_getLength(asset)), file);
        std::fclose(file);
        AAsset_close(asset);
    }

    AAssetDir_close(list);
}

/// --layer: the validation layer that lies in the package, set up as run_probe.py does it for the other probes.
void askForLayer()
{
    setenv("QVR_PROBE_LAYER_IN_PACKAGE", "1", 1);
    setenv("QVR_PROBE_VALIDATED", "1", 1);
    setenv("VK_LAYER_VALIDATE_SYNC", "1", 1);
    setenv("VK_LAYER_SYNCVAL_SHADER_ACCESSES_HEURISTIC", "1", 1);
}

int run(std::vector<std::string> words, const std::string& folder)
{
    if (std::erase(words, "--layer") > 0)
    {
        askForLayer();
    }

    words.push_back("--shaders=" + folder + "/shaders");
    words.push_back("--out=" + folder);
    std::vector<char*> arguments;

    for (std::string& word : words)
    {
        arguments.push_back(word.data());
    }

    Runtime runtime;
    Base    base{static_cast<int>(arguments.size()),
              arguments.data(),
                 {.name    = "xr",
                  .require = {"multiview",
                              "multiDrawIndirect",
                              "drawIndirectFirstInstance",
                              "runtimeDescriptorArray",
                              "descriptorBindingPartiallyBound",
                              "descriptorBindingSampledImageUpdateAfterBind",
                              "shaderSampledImageArrayNonUniformIndexing"},
                  .maker   = runtime.maker()}};
    runtime.start(base);
    const auto percent = static_cast<uint32_t>(base.option("scale", 100));
    runtime.eye        = {runtime.recommended.width * percent / 100, runtime.recommended.height * percent / 100};
    Rig rig{base, runtime};
    static_cast<void>(base.flag("chain")); // (known, whichever sections run)
    static_cast<void>(base.textOption("refuse", ""));

    if (base.section("runtime"))
    {
        testRuntime(rig, folder);
    }

    for (const auto& [name, test] : {std::pair{"map", &testMap},
                                     std::pair{"centre", &testCentre},
                                     std::pair{"steps", &testSteps},
                                     std::pair{"srgb", &testSrgb},
                                     std::pair{"shown", &testShown},
                                     std::pair{"frames", &testFrames}})
    {
        if (base.section(name))
        {
            test(rig);
        }
    }

    const int code = base.finish();
    xrDestroyInstance(runtime.instance);
    return code;
}
} // namespace

/// The app's thread, from the NDK's glue. Results go to its own files folder: results.jsonl, notes.txt, runtime.txt, pictures.
void android_main(android_app* theApp)
{
    app                      = theApp;
    const std::string folder = app->activity->internalDataPath;
    std::freopen((folder + "/results.jsonl").c_str(), "w", stdout);
    std::freopen((folder + "/notes.txt").c_str(), "w", stderr);
    unpackShaders(folder + "/shaders");
    const int code = run(argumentsOf(), folder);
    __android_log_print(ANDROID_LOG_INFO, "vkprobe", "ended with %d", code);
    std::fflush(stdout);
    std::fflush(stderr);
    std::_Exit(code);
}
