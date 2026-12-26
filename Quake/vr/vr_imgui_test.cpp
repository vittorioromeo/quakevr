// vr_imgui_test.cpp -- the command vr_imgui_draw_test: ImGui's lists drawn by vr_imgui_qvk.cpp into pictures of the test's
// own, by a context of its own, and read back: clip rectangles, blending, sampling, more vertices than 16 bits number, the
// glyphs' texture as it grows, pictures destroyed or made again while a list names them, two panels in a frame, a window
// minimised or resized in the middle of one. What the pictures of the real windows can't show for certain.

#include "vr_imgui_qvk.hpp"

#include "console.h"
#include "sys.h"
#include "vr_testkit.hpp"

#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/Memcmp.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Container/Vector.hpp"

namespace qvr::imgui
{
namespace
{

constexpr const char* testName = "vr_imgui_draw_test";
constexpr int         wide = 64, high = 48; // the small picture, a pixel each a display's point
constexpr int         large = 512;          // the glyphs' picture's side
constexpr float       black[4]{0.f, 0.f, 0.f, 1.f};
constexpr ImU32       red = IM_COL32(255, 0, 0, 255), green = IM_COL32(0, 255, 0, 255), blue = IM_COL32(0, 0, 255, 255),
                      white = IM_COL32_WHITE;

[[nodiscard]] qvk_image makeImage(const char* name, const int width, const int height, const qvk_format format = QVK_RGBA8)
{
    const qvk_image_desc desc{.name = name, .format = format, .width = width, .height = height, .use = QVK_DRAWN | QVK_COPIED};
    return qvk_image_create(&desc);
}

[[nodiscard]] qvk_image makePicture(const ImU32 left, const ImU32 right)
{
    const qvk_image i = makeImage("imgui test picture", 2, 1);
    const ImU32     texels[2]{left, right};
    qvk_image_write(i, 0, 0, {0, 0, 2, 1}, texels, 0);
    return i;
}

// A picture read back; pixels count from its top left, as ImGui's points do.
struct Shot
{
    int               width{0}, height{0};
    za::Vector<ImU32> texels;

    explicit Shot(const qvk_image image)
    {
        width  = qvk_image_info(image)->width;
        height = qvk_image_info(image)->height;
        texels.resize(static_cast<za::SizeT>(width) * static_cast<za::SizeT>(height));
        static_cast<void>(qvk_read(image, 0, 0, {0, 0, width, height}, QVK_RGBA8, texels.data()));
    }
    [[nodiscard]] ImU32 at(const int x, const int y) const
    {
        return texels[static_cast<za::SizeT>((height - 1 - y) * width + x)];
    }
    // Whether the rectangle holds `inside` everywhere, and (but for that) a pixel round it nowhere.
    [[nodiscard]] bool isRect(const int x0, const int y0, const int x1, const int y1, const ImU32 inside) const
    {
        for (int y = y0 - 1; y <= y1; y++)
        {
            for (int x = x0 - 1; x <= x1; x++)
            {
                const bool in = x >= x0 && x < x1 && y >= y0 && y < y1;
                if (x >= 0 && y >= 0 && x < width && y < height && (at(x, y) == inside) != in)
                {
                    return false;
                }
            }
        }
        return true;
    }
    [[nodiscard]] int count(const ImU32 colour) const
    {
        int n = 0;
        for (const ImU32 t : texels)
        {
            n += t == colour ? 1 : 0;
        }
        return n;
    }
    [[nodiscard]] bool same(const Shot& o) const
    {
        return texels.size() == o.texels.size() &&
               ZA_MEMCMP(texels.data(), o.texels.data(), texels.size() * sizeof(ImU32)) == 0;
    }
};

// A frame of the display given; what is drawn into the list it gives goes into `target` with end().
ImDrawList* begin(const float width, const float height, const float scale = 1.f)
{
    ImGuiIO& io                = ImGui::GetIO();
    io.DisplaySize             = ImVec2{width, height};
    io.DisplayFramebufferScale = ImVec2{scale, scale};
    io.DeltaTime               = 1.f / 60.f;
    ImGui::NewFrame();
    return ImGui::GetBackgroundDrawList();
}

void end(const qvk_image target, const float* const clear = black)
{
    ImGui::Render();
    renderer::draw(*ImGui::GetDrawData(), target, clear);
}

// The first draw with a pipeline leaves the draw out: each state once, then waited for.
void warmUp(const qvk_image target)
{
    ImDrawList* const list = begin(wide, high);
    list->AddRectFilled({0.f, 0.f}, {1.f, 1.f}, red);
    blending(list, false);
    list->AddRectFilled({0.f, 0.f}, {1.f, 1.f}, red);
    end(target);
    const double until = Sys_DoubleTime() + 20.0;
    while (qvk_pipelines_left() > 0 && Sys_DoubleTime() < until)
    {
        Sys_Sleep(1);
    }
}

void clipping(testkit::Tally& t, const qvk_image target)
{
    ImDrawList* const list = begin(wide, high);
    const auto        fill = [list](const ImVec2 a, const ImVec2 b, const ImU32 colour)
    {
        list->PushClipRect(a, b);
        list->AddRectFilled({-10.f, -10.f}, {wide + 10.f, high + 10.f}, colour);
        list->PopClipRect();
    };
    list->AddRectFilled({8.f, 4.f}, {24.f, 12.f}, red);
    fill({30.f, 6.f}, {40.f, 20.f}, green);
    fill({50.f, 10.f}, {50.f, 30.f}, white); // (no width)
    fill({44.f, 40.f}, {60.f, 40.f}, white); // (no height)
    fill({-5.f, -5.f}, {3.f, 2.f}, blue);
    fill({60.f, 44.f}, {90.f, 90.f}, blue);
    fill({70.f, 0.f}, {90.f, 10.f}, white); // (beside the window)
    fill({-20.f, 0.f}, {-4.f, 10.f}, white);
    end(target);
    const Shot s{target};
    t.check(s.isRect(8, 4, 24, 12, red), testName, "a rectangle");
    t.check(s.isRect(30, 6, 40, 20, green), testName, "a clip rectangle");
    t.check(s.isRect(0, 0, 3, 2, blue) && s.isRect(60, 44, 64, 48, blue), testName, "clip rectangles over the window's edges");
    t.check(s.count(white) == 0, testName, "an empty clip rectangle or one beside the window draws nothing");

    // Two pixels a point, as a panel's.
    ImDrawList* const two = begin(wide / 2, high / 2, 2.f);
    two->PushClipRect({5.f, 3.f}, {10.f, 9.f});
    two->AddRectFilled({0.f, 0.f}, {wide, high}, green);
    end(target);
    t.check(Shot{target}.isRect(10, 6, 20, 18, green), testName, "a clip rectangle at two pixels a point");
}

void states(testkit::Tally& t, const qvk_image target, const char* const on)
{
    qvk_image         picture = makePicture(IM_COL32_BLACK, white);
    ImDrawList* const list    = begin(wide, high);
    const ImU32       half    = IM_COL32(255, 255, 255, 128);
    list->AddRectFilled({0.f, 0.f}, {8.f, 8.f}, half);
    blending(list, false);
    list->AddRectFilled({10.f, 0.f}, {18.f, 8.f}, half);
    blending(list, true);
    list->AddRectFilled({20.f, 0.f}, {28.f, 8.f}, half);
    list->AddImage(texture(picture), {0.f, 10.f}, {64.f, 20.f});
    list->AddCallback(ImGui::GetPlatformIO().DrawCallback_SetSamplerNearest);
    list->AddImage(texture(picture), {0.f, 20.f}, {64.f, 30.f});
    blending(list, false);
    list->AddCallback(ImGui::GetPlatformIO().DrawCallback_ResetRenderState);
    list->AddImage(texture(picture), {0.f, 30.f}, {64.f, 40.f});
    list->AddRectFilled({30.f, 0.f}, {38.f, 8.f}, half);
    end(target);
    const Shot  s{target};
    const ImU32 mixed = IM_COL32(128, 128, 128, 255);
    t.check(s.isRect(0, 0, 8, 8, mixed) && s.isRect(20, 0, 28, 8, mixed), on, "blended, its alpha kept whole");
    t.check(s.isRect(10, 0, 18, 8, half), on, "not blended: the alpha too");
    const auto smoothed = [&s](const int y)
    {
        const ImU32 v = s.at(32, y) & 255;
        return v > 110 && v < 145 && s.at(4, y) == IM_COL32_BLACK && s.at(60, y) == white;
    };
    t.check(smoothed(15) && smoothed(35), on, "a picture smoothed");
    t.check(s.at(31, 25) == IM_COL32_BLACK && s.at(32, 25) == white, on, "a picture's sharp texels");
    t.check(s.isRect(30, 0, 38, 8, mixed), on, "the state reset");
    qvk_image_destroy(&picture);
}

void manyVertices(testkit::Tally& t, const qvk_image target)
{
    ImDrawList* const list = begin(wide, high);
    for (int i = 0; i < 40000; i++)
    {
        const float x = static_cast<float>(i % 32), y = static_cast<float>(i / 32 % 32);
        list->AddRectFilled({x, y}, {x + 1.f, y + 1.f}, i < 40000 - 1024 ? red : green);
    }
    list->AddRectFilled({40.f, 8.f}, {48.f, 16.f}, blue);
    ImDrawList* const front = ImGui::GetForegroundDrawList(); // (a list of its own)
    front->AddRectFilled({50.f, 8.f}, {58.f, 16.f}, white);
    unsigned offset = 0;
    end(target);
    for (const ImDrawCmd& cmd : list->CmdBuffer)
    {
        offset = cmd.VtxOffset;
    }
    const Shot s{target};
    t.check(offset >= 65535, testName, "the list has a command behind the first 65536 vertices");
    t.check(s.isRect(0, 0, 32, 32, green) && s.isRect(40, 8, 48, 16, blue), testName, "vertices that 16 bits don't number");
    t.check(s.isRect(50, 8, 58, 16, white), testName, "the second list");
}

void lines(ImDrawList* const list, const float size)
{
    list->AddText(ImGui::GetFont(),
                  size,
                  {4.f, 4.f},
                  white,
                  "ABCDEFGHIJKLMNOPQRSTUVWXYZ abcdefghijklmnopqrstuvwxyz 0123456789 ()[]{}<>#&%$",
                  nullptr,
                  large - 8.f);
}

[[nodiscard]] bool atlasIsWritten()
{
    const ImTextureData& tex   = *ImGui::GetIO().Fonts->TexData;
    const qvk_image      image = *static_cast<const qvk_image*>(tex.BackendUserData);
    const Shot           s{image};
    return s.width == tex.Width && s.height == tex.Height &&
           ZA_MEMCMP(s.texels.data(), tex.Pixels, static_cast<za::SizeT>(tex.GetSizeInBytes())) == 0;
}

void glyphs(testkit::Tally& t, const qvk_image target)
{
    int  updates = 0, made = 0, id = -1;
    bool right = true;
    for (int size = 12; size <= 96; size += 6)
    {
        lines(begin(large, large), static_cast<float>(size));
        ImGui::Render();
        const ImTextureData& tex = *ImGui::GetIO().Fonts->TexData;
        updates += tex.Status == ImTextureStatus_WantUpdates ? 1 : 0;
        made += tex.UniqueID != id ? 1 : 0;
        id = tex.UniqueID;
        renderer::draw(*ImGui::GetDrawData(), target, black);
        const bool done = tex.Status == ImTextureStatus_OK, written = atlasIsWritten();
        const int  lit = large * large - Shot{target}.count(IM_COL32_BLACK);
        if (!done || !written || lit < 300)
        {
            Con_Printf("%s: at size %d: done %d, written %d, %d pixels of text\n", testName, size, done, written, lit);
            right = false;
        }
        static_cast<void>(qvk_frame_end());
    }
    int kept = 0;
    for (const ImTextureData* const tex : ImGui::GetPlatformIO().Textures)
    {
        kept += tex->BackendUserData ? 1 : 0;
    }
    Con_Printf("%s: the glyphs' texture was written to %d times, made %d times, %d kept\n", testName, updates, made, kept);
    t.check(right, testName, "the glyphs' texture holds what ImGui made");
    t.check(updates >= 2 && made >= 2, testName, "the glyphs' texture was written to and grew");
    t.check(kept <= 2, testName, "the glyphs' smaller textures are let go");
}

// The second panel's glyphs are new: the texture that the first one was drawn with is not written to under it.
void twoPanels(testkit::Tally& t, const qvk_image target)
{
    qvk_image other = makeImage("imgui test second panel", large, large);
    static_cast<void>(qvk_frame_end());
    lines(begin(large, large), 21.f);
    end(target);
    lines(begin(large, large), 45.f);
    ImGui::Render();
    const bool wanted = ImGui::GetIO().Fonts->TexData->Status != ImTextureStatus_OK;
    renderer::draw(*ImGui::GetDrawData(), other, black);
    static_cast<void>(qvk_frame_end());
    const Shot first{target}, second{other};
    t.check(wanted, testName, "the second panel has new glyphs");
    lines(begin(large, large), 21.f);
    end(target);
    t.check(first.same(Shot{target}) && first.count(white) > 100, testName, "the first of two panels in a frame");
    static_cast<void>(qvk_frame_end());
    lines(begin(large, large), 45.f);
    end(target);
    t.check(second.same(Shot{target}) && second.count(white) > 100, testName, "the second of two panels in a frame");
    qvk_image_destroy(&other);
}

void changedPictures(testkit::Tally& t, const qvk_image target)
{
    qvk_image         gone = makePicture(red, red), again = makePicture(red, red), none{};
    ImDrawList* const list = begin(wide, high);
    list->AddRectFilled({0.f, 0.f}, {64.f, 10.f}, white);
    list->AddImage(texture(gone), {0.f, 0.f}, {8.f, 8.f});
    list->AddImage(texture(again), {10.f, 0.f}, {18.f, 8.f});
    list->AddImage(texture(none), {20.f, 0.f}, {28.f, 8.f});
    qvk_image_destroy(&gone);
    qvk_image_destroy(&again);
    again = makePicture(green, green);
    end(target);
    const Shot s{target};
    t.check(s.isRect(0, 0, 8, 8, IM_COL32_BLACK) && s.isRect(20, 0, 28, 8, IM_COL32_BLACK),
            testName,
            "a picture destroyed, or never made, is black");
    t.check(s.isRect(10, 0, 18, 8, green), testName, "a picture made again is the new one");
    qvk_image_destroy(&again);
}

void sizes(testkit::Tally& t, const qvk_image target)
{
    begin(wide, high)->AddRectFilled({0.f, 0.f}, {64.f, 48.f}, red);
    end(target);
    begin(0.f, 0.f)->AddRectFilled({0.f, 0.f}, {64.f, 48.f}, green); // (minimised)
    end(target);
    begin(wide, high)->AddRectFilled({0.f, 0.f}, {64.f, 48.f}, green); // (a panel that has no picture yet)
    end({});
    t.check(Shot{target}.count(red) == wide * high, testName, "a window without a size, or without a picture, draws nothing");

    // The display of the frame's start, the picture of its end: anchored at the bottom left, as OpenGL's was.
    ImDrawList* list = begin(wide * 2.f, high * 2.f);
    list->AddRectFilled({0.f, 0.f}, {128.f, 96.f}, blue);
    list->AddRectFilled({10.f, 60.f}, {200.f, 70.f}, green);
    end(target);
    const Shot larger{target};
    t.check(larger.isRect(10, 60 - high, wide, 70 - high, green), testName, "a window that became smaller in its frame");
    list = begin(wide / 2.f, high / 2.f);
    list->AddRectFilled({0.f, 0.f}, {32.f, 24.f}, green);
    end(target, nullptr);
    const Shot smaller{target};
    t.check(smaller.isRect(0, high / 2, wide / 2, high, green) && smaller.at(40, 5) == blue,
            testName,
            "a window that became larger in its frame, over what it held");
}

} // namespace

QVR_DEBUG_CMD void drawTest_f()
{
    ImGuiContext* const before  = ImGui::GetCurrentContext();
    ImGuiContext* const context = ImGui::CreateContext();
    ImGui::SetCurrentContext(context);
    ImGui::GetIO().IniFilename = nullptr;
    renderer::start();
    qvk_image small = makeImage("imgui test window", wide, high), page = makeImage("imgui test page", large, large);
    qvk_image deep = makeImage("imgui test HDR window", wide, high, QVK_RGBA16F); // (as the window's is with HDR)
    testkit::Tally t;
    warmUp(small);
    warmUp(deep);
    clipping(t, small);
    states(t, small, testName);
    states(t, deep, "vr_imgui_draw_test, HDR");
    manyVertices(t, small);
    glyphs(t, page);
    twoPanels(t, page);
    changedPictures(t, small);
    sizes(t, small);
    renderer::stop();
    ImGui::DestroyContext(context);
    ImGui::SetCurrentContext(before);
    qvk_image_destroy(&small);
    qvk_image_destroy(&page);
    qvk_image_destroy(&deep);
    t.verdict(testName);
}

} // namespace qvr::imgui
