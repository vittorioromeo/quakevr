// Vulkan handles and image layouts for the optional NGX module.
#ifdef _WIN32
#include "vk_ngx.hpp"
#include "vk_native.h"
#include <cstring>

namespace qvr::ngx
{
const char* unavailable()
{
    const auto& vk = *qvk_native_device();
    if (!vk.device)
        return "Vulkan is starting.";
    if (!qvk_native_extension(true, VK_NVX_BINARY_IMPORT_EXTENSION_NAME) ||
        !qvk_native_extension(true, VK_NVX_IMAGE_VIEW_HANDLE_EXTENSION_NAME))
        return "Not an NVIDIA GPU with Vulkan DLSS support.";
    if (!qvk_native_extension(true, VK_KHR_BUFFER_DEVICE_ADDRESS_EXTENSION_NAME))
        return "VK_KHR_buffer_device_address unavailable.";
    return nullptr;
}

namespace
{
// NGX 310.9.16 transitions its private DLSSG image to GENERAL with a shader
// write dependency, then clears it via transfer. Supply the missing clear
// dependency through NGX's own Vulkan dispatch. No change to game commands.
PFN_vkGetDeviceProcAddr deviceProc;
PFN_vkCmdClearColorImage clearColor;
PFN_vkCmdPipelineBarrier barrier;

VKAPI_ATTR void VKAPI_CALL clear(VkCommandBuffer cmd, VkImage image, VkImageLayout layout,
                                 const VkClearColorValue* color, uint32_t count, const VkImageSubresourceRange* ranges)
{
    if (layout == VK_IMAGE_LAYOUT_GENERAL)
    {
        const VkMemoryBarrier dependency{VK_STRUCTURE_TYPE_MEMORY_BARRIER, nullptr, VK_ACCESS_MEMORY_WRITE_BIT, VK_ACCESS_TRANSFER_WRITE_BIT};
        barrier(cmd, VK_PIPELINE_STAGE_ALL_COMMANDS_BIT, VK_PIPELINE_STAGE_TRANSFER_BIT, 0, 1, &dependency, 0, nullptr, 0, nullptr);
    }
    clearColor(cmd, image, layout, color, count, ranges);
}

VKAPI_ATTR PFN_vkVoidFunction VKAPI_CALL deviceFunction(VkDevice device, const char* name)
{
    if (!strcmp(name, "vkCmdClearColorImage"))
        return reinterpret_cast<PFN_vkVoidFunction>(clear);
    return deviceProc(device, name);
}

VKAPI_ATTR PFN_vkVoidFunction VKAPI_CALL instanceFunction(VkInstance instance, const char* name)
{
    if (!strcmp(name, "vkGetDeviceProcAddr"))
        return reinterpret_cast<PFN_vkVoidFunction>(deviceFunction);
    if (!strcmp(name, "vkCmdClearColorImage"))
        return reinterpret_cast<PFN_vkVoidFunction>(clear);
    return qvk_native_device()->getproc(instance, name);
}
}

QvrDlssDevice device()
{
    const auto& vk = *qvk_native_device();
    deviceProc = reinterpret_cast<PFN_vkGetDeviceProcAddr>(vk.getproc(vk.instance, "vkGetDeviceProcAddr"));
    clearColor = reinterpret_cast<PFN_vkCmdClearColorImage>(deviceProc(vk.device, "vkCmdClearColorImage"));
    barrier = reinterpret_cast<PFN_vkCmdPipelineBarrier>(deviceProc(vk.device, "vkCmdPipelineBarrier"));
    return {vk.instance, vk.gpu, vk.device, reinterpret_cast<void*>(instanceFunction), reinterpret_cast<void*>(deviceFunction)};
}

namespace
{
QvrDlssImage describe(qvk_image id)
{
    if (!id.id)
        return {};
    const auto& desc = *qvk_image_info(id);
    const bool depth = desc.format >= QVK_D16;
    const qvk_view_of single{.levels = 1, .layers = 1, .aspect = depth ? QVK_ASPECT_DEPTH : QVK_ASPECT_ALL};
    VkFormat format{};
    VkImage image = qvk_native_image(id, &format);
    return {qvk_native_view(id, &single), image, static_cast<unsigned>(depth ? VK_IMAGE_ASPECT_DEPTH_BIT : VK_IMAGE_ASPECT_COLOR_BIT),
            0, 1, 0, 1, static_cast<unsigned>(format), static_cast<unsigned>(desc.width), static_cast<unsigned>(desc.height)};
}
}

bool evaluate(const QvrDlssApi& api, QvrDlssEval& params, qvk_cmd* cmd,
              qvk_image color, qvk_image depth, qvk_image motion, qvk_image mask,
              qvk_image output, char* why, int len)
{
    const qvk_image inputs[] = {color, depth, motion, mask};
    params.color  = describe(color);
    params.depth  = describe(depth);
    params.motion = describe(motion);
    params.mask   = describe(mask);
    params.output = describe(output);
    params.commandList = qvk_native_begin(cmd, inputs, mask.id ? 4 : 3, &output, 1);
    if (!params.commandList)
        return false;
    qvk_queue_lock();
    const bool success = api.evaluate(&params, why, len) == 0;
    qvk_queue_unlock();
    qvk_native_end(cmd);
    return success;
}

bool generate(const QvrDlssApi& api, QvrDlssFgEval& params, qvk_cmd* cmd,
              qvk_image color, qvk_image hudless, qvk_image depth, qvk_image motion,
              qvk_image output, char* why, int len)
{
    const qvk_image inputs[] = {color, depth, motion, hudless};
    params.backbuffer = describe(color);
    params.hudless = describe(hudless);
    params.depth = describe(depth);
    params.motion = describe(motion);
    params.output = describe(output);
    params.commandList = qvk_native_begin(cmd, inputs, hudless.id ? 4 : 3, &output, 1);
    if (!params.commandList)
        return false;
    qvk_queue_lock();
    const bool success = api.fgEvaluate(&params, why, len) == 0;
    qvk_queue_unlock();
    qvk_native_end(cmd);
    return success;
}
}
#endif
