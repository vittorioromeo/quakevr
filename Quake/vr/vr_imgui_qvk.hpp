// vr_imgui_qvk.hpp -- Dear ImGui's renderer over qvk (vk/qvk.h), and what a tool puts into its windows by hand: the
// engine's pictures, drawn blended or not. The windows and the frame are vr_imgui.cpp's.

#pragma once

#include "vk/qvk.h"

#include "thirdparty/imgui/imgui.h"

namespace qvr::imgui
{

// A picture for ImGui::Image and AddImage: where its handle stands, read when the frame is drawn. So one that is
// destroyed after it went into a window is black there, one made again is the new one. `where` outlives the frame: a
// gltexture_t's image, a variable of the tool's own.
[[nodiscard]] ImTextureID texture(const qvk_image& where);
ImTextureID               texture(const qvk_image&& where) = delete;

// Whether what follows in `list` is blended (it is, until told) or replaces what is under it, its alpha included.
void blending(ImDrawList* list, bool on);

namespace renderer
{
// For the current ImGui context.
void start();
void stop();
// The frame's lists, the textures ImGui asked for first. Into `target`, over what it holds, or over `clear` (4 floats).
void draw(const ImDrawData& data, qvk_image target, const float* clear);
} // namespace renderer

void drawTest_f(); // vr_imgui_draw_test (vr_imgui_test.cpp)

} // namespace qvr::imgui
