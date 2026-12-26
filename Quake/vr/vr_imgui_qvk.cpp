// vr_imgui_qvk.cpp -- Dear ImGui's renderer over qvk: see vr_imgui_qvk.hpp. In place of ImGui's own backends: its draws
// are the engine's, checked and timed as they are, and its pictures the engine's images.

#include "vr_imgui_qvk.hpp"

#include "qvk_programs.h"
#include "r_passes.h"
#include "vr_device.hpp"

#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/Memcpy.hpp"
#include "Zancle/Math/MinMax.hpp"

#include <stddef.h>
#include <stdint.h>

namespace
{

// An ImTextureID is where a qvk_image stands: a tool's own, or the one kept here for a texture that ImGui asked for
// (its glyphs).
[[nodiscard]] qvk_image* imageAt(const ImTextureID id)
{
    return reinterpret_cast<qvk_image*>(static_cast<uintptr_t>(id));
}

constexpr qvk_state blended{.program = QVK_IMGUI, .vertex = QVK_V_GUI, .blend = QVK_BLEND_CANVAS, .cull = QVK_CULL_NONE};
constexpr qvk_state replacing{.program = QVK_IMGUI, .vertex = QVK_V_GUI, .blend = QVK_BLEND_NONE, .cull = QVK_CULL_NONE};

static_assert(sizeof(ImDrawVert) == 20 && offsetof(ImDrawVert, pos) == 0 && offsetof(ImDrawVert, uv) == 8 &&
                  offsetof(ImDrawVert, col) == 16,
              "QVK_V_GUI is ImGui's vertex");

// What the callbacks in a list change for the draws after them. One renderer draws at a time.
struct Drawing
{
    const qvk_state* state{&blended};
    qvk_sampler      sampler{QVK_LINEAR};
    za::U64          frame{0}; // qvk_frame_number() of the last pass
};
qvr::mem::Device<Drawing> drawing;

void smooth(const ImDrawList*, const ImDrawCmd*)
{
    drawing.sampler = QVK_LINEAR;
}

void sharp(const ImDrawList*, const ImDrawCmd*)
{
    drawing.sampler = QVK_NEAREST;
}

void blend(const ImDrawList*, const ImDrawCmd*)
{
    drawing.state = &blended;
}

void replace(const ImDrawList*, const ImDrawCmd*)
{
    drawing.state = &replacing;
}

void reset(const ImDrawList* list, const ImDrawCmd* cmd)
{
    smooth(list, cmd);
    blend(list, cmd);
}

void destroy(ImTextureData& t)
{
    qvk_image* const image = static_cast<qvk_image*>(t.BackendUserData);
    if (image)
    {
        qvk_image_destroy(image);
        IM_DELETE(image);
    }
    t.BackendUserData = nullptr;
    t.SetTexID(ImTextureID_Invalid);
    t.SetStatus(ImTextureStatus_Destroyed);
}

void write(const qvk_image image, ImTextureData& t, const ImTextureRect& r)
{
    qvk_image_write(image, 0, 0, {r.x, r.y, r.w, r.h}, t.GetPixelsAt(r.x, r.y), t.GetPitch());
}

// What ImGui wants done with a texture of its own: made, written to (glyphs met for the first time), let go.
void update(ImTextureData& t)
{
    if (t.Status == ImTextureStatus_WantDestroy && t.UnusedFrames > 0)
    {
        destroy(t);
    }
    if (t.Status != ImTextureStatus_WantCreate && t.Status != ImTextureStatus_WantUpdates)
    {
        return;
    }
    qvk_image* image = static_cast<qvk_image*>(t.BackendUserData);
    if (!image)
    {
        image             = IM_NEW(qvk_image)();
        t.BackendUserData = image;
        t.SetTexID(qvr::imgui::texture(*image));
    }
    // (A write comes before all of the frame's passes. A second panel in a frame: the first keeps the image it was drawn with.)
    if (!image->id || t.Status == ImTextureStatus_WantCreate || drawing.frame == qvk_frame_number())
    {
        const qvk_image_desc desc{.name = "imgui glyphs", .format = QVK_RGBA8, .width = t.Width, .height = t.Height};
        qvk_image_destroy(image);
        *image = qvk_image_create(&desc);
        write(*image, t, {0, 0, static_cast<unsigned short>(t.Width), static_cast<unsigned short>(t.Height)});
    }
    else
    {
        for (const ImTextureRect& r : t.Updates)
        {
            write(*image, t, r);
        }
    }
    t.SetStatus(ImTextureStatus_OK);
}

// Every list's vertices and indices one after another, in the frame's memory.
struct Geometry
{
    qvk_range vertices{}, indices{};
};

[[nodiscard]] Geometry upload(const ImDrawData& data)
{
    za::U32 vertices = 0, indices = 0;
    for (const ImDrawList* const list : data.CmdLists)
    {
        vertices += static_cast<za::U32>(list->VtxBuffer.Size);
        indices += static_cast<za::U32>(list->IdxBuffer.Size);
    }
    if (!vertices || !indices)
    {
        return {};
    }
    const Geometry g{qvk_upload(nullptr, vertices * sizeof(ImDrawVert)), qvk_upload(nullptr, indices * sizeof(ImDrawIdx))};
    ImDrawVert* v = static_cast<ImDrawVert*>(qvk_ptr(g.vertices));
    ImDrawIdx*  i = static_cast<ImDrawIdx*>(qvk_ptr(g.indices));
    for (const ImDrawList* const list : data.CmdLists)
    {
        if (list->VtxBuffer.Size && list->IdxBuffer.Size) // (an empty one's Data is null)
        {
            ZA_MEMCPY(v, list->VtxBuffer.Data, list->VtxBuffer.Size * sizeof(ImDrawVert));
            ZA_MEMCPY(i, list->IdxBuffer.Data, list->IdxBuffer.Size * sizeof(ImDrawIdx));
        }
        v += list->VtxBuffer.Size;
        i += list->IdxBuffer.Size;
    }
    return g;
}

// A command's clip rectangle in the target's pixels, y up from the bottom, inside `area`. False: nothing of it is there
// (qvk takes a width of 0 for the whole area).
[[nodiscard]] bool scissorOf(const ImDrawData& data, const ImDrawCmd& cmd, const qvk_rect& area, const int height, qvk_rect& out)
{
    const ImVec2 at = data.DisplayPos, scale = data.FramebufferScale;
    const float  x0 = (cmd.ClipRect.x - at.x) * scale.x, y0 = (cmd.ClipRect.y - at.y) * scale.y,
                 x1 = (cmd.ClipRect.z - at.x) * scale.x, y1 = (cmd.ClipRect.w - at.y) * scale.y;
    if (x1 <= x0 || y1 <= y0)
    {
        return false;
    }
    const int left = static_cast<int>(x0), bottom = static_cast<int>(static_cast<float>(height) - y1);
    const int right = left + static_cast<int>(x1 - x0), top = bottom + static_cast<int>(y1 - y0);
    out.x = za::max(left, 0);
    out.y = za::max(bottom, 0);
    out.w = za::min(right, area.w) - out.x;
    out.h = za::min(top, area.h) - out.y;
    return out.w > 0 && out.h > 0;
}

// The display's points to clip space, y up.
void project(const ImDrawData& data, float out[16])
{
    const float l = data.DisplayPos.x, r = l + data.DisplaySize.x, t = data.DisplayPos.y, b = t + data.DisplaySize.y;
    const float m[16] =
        {2.f / (r - l), 0.f, 0.f, 0.f, 0.f, 2.f / (t - b), 0.f, 0.f, 0.f, 0.f, -1.f, 0.f, (r + l) / (l - r), (t + b) / (b - t), 0.f, 1.f};
    ZA_MEMCPY(out, m, sizeof(m));
}

} // namespace

namespace qvr::imgui
{

ImTextureID texture(const qvk_image& where)
{
    return static_cast<ImTextureID>(reinterpret_cast<uintptr_t>(&where));
}

void blending(ImDrawList* const list, const bool on)
{
    list->AddCallback(on ? blend : replace, nullptr);
}

namespace renderer
{

void start()
{
    ImGuiIO&         io       = ImGui::GetIO();
    ImGuiPlatformIO& platform = ImGui::GetPlatformIO();
    io.BackendRendererName    = "imgui_qvk";
    io.BackendFlags |= ImGuiBackendFlags_RendererHasVtxOffset | ImGuiBackendFlags_RendererHasTextures;
    platform.Renderer_TextureMaxWidth = platform.Renderer_TextureMaxHeight = qvk_device()->max_image;
    platform.DrawCallback_ResetRenderState                                 = reset;
    platform.DrawCallback_SetSamplerLinear                                 = smooth;
    platform.DrawCallback_SetSamplerNearest                                = sharp;
}

void stop()
{
    ImGuiIO&         io       = ImGui::GetIO();
    ImGuiPlatformIO& platform = ImGui::GetPlatformIO();
    for (ImTextureData* const t : platform.Textures)
    {
        if (t->RefCount == 1) // (no other context's too)
        {
            destroy(*t);
        }
    }
    io.BackendRendererName = nullptr;
    io.BackendFlags &= ~(ImGuiBackendFlags_RendererHasVtxOffset | ImGuiBackendFlags_RendererHasTextures);
    platform.ClearRendererHandlers();
}

void draw(const ImDrawData& data, const qvk_image target, const float* const clear)
{
    if (data.Textures)
    {
        for (ImTextureData* const t : *data.Textures)
        {
            update(*t);
        }
    }
    const int width  = static_cast<int>(data.DisplaySize.x * data.FramebufferScale.x);
    const int height = static_cast<int>(data.DisplaySize.y * data.FramebufferScale.y);
    if (!target.id || width <= 0 || height <= 0) // (minimised)
    {
        return;
    }
    const qvk_image_desc* const to = qvk_image_info(target);
    const qvk_rect              area{0, 0, to->width, to->height};
    const Geometry              geometry = upload(data);

    qvk_pass pass{};
    pass.name           = "imgui";
    pass.color[0].image = target;
    if (clear)
    {
        pass.color[0].load = QVK_CLEAR;
        ZA_MEMCPY(pass.color[0].clear, clear, sizeof(pass.color[0].clear));
    }
    qvk_cmd* const c = R_BeginPass(QVK_WINDOW, &pass, 1, nullptr);
    if (!c)
    {
        return;
    }
    const qvk_view none{};
    const qvk_rect viewport{0, 0, width, height}; // (the target's own size, but for a frame that was resized in the middle)
    qvk_set_view(c, &none);
    qvk_viewports(c, &viewport, 1);
    reset(nullptr, nullptr);
    drawing.frame = qvk_frame_number();

    qvk_block_imgui block{};
    project(data, block.ProjMtx);
    qvk_draw_desc draw{.block      = &block,
                       .blocksize  = sizeof(block),
                       .vertices   = {geometry.vertices},
                       .indices    = geometry.indices,
                       .indexbytes = sizeof(ImDrawIdx)};
    za::U32       vertices = 0, indices = 0; // of the lists before
    for (const ImDrawList* const list : data.CmdLists)
    {
        for (const ImDrawCmd& cmd : list->CmdBuffer)
        {
            if (cmd.UserCallback)
            {
                cmd.UserCallback(list, &cmd);
                continue;
            }
            if (!cmd.ElemCount || !scissorOf(data, cmd, area, height, draw.scissor))
            {
                continue;
            }
            const qvk_image* const image = imageAt(cmd.GetTexID());
            block.Texture_               = qvk_sample(image ? *image : qvk_image{}, drawing.sampler);
            draw.state                   = drawing.state;
            draw.count                   = cmd.ElemCount;
            draw.first                   = indices + cmd.IdxOffset;
            draw.base                    = static_cast<int32_t>(vertices + cmd.VtxOffset);
            qvk_draw(c, &draw);
        }
        vertices += static_cast<za::U32>(list->VtxBuffer.Size);
        indices += static_cast<za::U32>(list->IdxBuffer.Size);
    }
    R_EndPass(c);
}

} // namespace renderer

} // namespace qvr::imgui
