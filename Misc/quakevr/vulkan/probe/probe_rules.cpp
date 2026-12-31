// probe_rules.cpp -- the rules of Vulkan that the renderer's design rests on and that the maps took from memory
// (docs/vr-port/vulkan/: [S], [spec], [I], "derived, not run"), each checked by pixels or by a query on the device.
//
// Sections (--only=...), and what they settle:
//   rows        OpenGL's row order with a positive viewport height: texel addresses, gl_FragCoord, dFdy, scissor, front
//               face; the flipped pass of DESIGN.md section 6, a negative height, is its exact mirror image
//   depth       reversed depth with GREATER_OR_EQUAL and clear 0 in every depth format; depth ranges; depth clamp
//   bias        the depth bias: sign, unit and slope in D24 and D32F; the engine's decals win over their wall
//   clip        clip distances always count; the specialization constant that switches them
//   flat        whose vertex a flat varying takes, with and without VK_EXT_provoking_vertex
//   builtins    gl_InstanceIndex, gl_BaseInstance, gl_DrawID, gl_BaseVertex, gl_VertexIndex, gl_PrimitiveID in an indexed
//               multi-draw with a first instance and a vertex offset
//   attributes  a vertex attribute without an array, in three ways, against GL's (0, 0, 0, 1)
//   unbound     places of a set that hold nothing or a null descriptor
//   table       one binding holding every kind of view; writing into it while the GPU reads it; an index that differs
//               between the draws of a multi-draw, and inside one draw. All in the design's own pipeline layout
//   masks       a stencil clear with a mask is a draw; vkCmdClearAttachments ignores mask and scissor
//   viewports   gl_ViewportIndex from the vertex shader into the tiles of an atlas
//   timestamps  how many queries a timestamp takes inside and outside of a pass of two views
//   rates       what the numbers in a shading rate image mean, and what a pipeline needs to follow it or not to
//   srgb        display values through a UNORM view of an sRGB image
//   blits       vkCmdBlitImage between the game's formats, flipped, scaled, inside one image; vkCmdCopyImage
//   resolves    colour resolves in the game's formats; depth and stencil resolve modes
//   depthread   sampling the depth that is bound read-only while the stencil is written
//   prepass     equal positions from two programs: GREATER_OR_EQUAL after a depth pre-pass
//   samplers    depth comparison, a transparent border, cube faces
//   gl          the same drawn by OpenGL ES on the same machine, value by value (Quest, Linux: probe_rules_gles.hpp)
//   device      no window system needed; the features and limits that DESIGN.md section 8 requires
//   formats     what each format of the game can do, as a table
//
// Beside each kind of check stands a mistake made on purpose that has to be noticed.

#include "probe_base.hpp"
#include "probe_rules_gles.hpp"

#include <algorithm>
#include <bit>
#include <chrono>
#include <cmath>
#include <cstring>
#include <thread>

using namespace probe;

namespace
{
constexpr uint32_t   width  = 64;
constexpr uint32_t   height = 48;
constexpr VkExtent2D area{width, height};

constexpr VkImageUsageFlags drawnAndRead = colourTarget | copySource | copyTarget | sampledImage;

////////////////////////////////////////////////////////////
// Tools.

/// The push constants of probe_rules.vert and its fragment shaders.
struct Push
{
    std::array<std::array<float, 4>, 4> corners{}; // clip space
    std::array<float, 4>                colour{};
    std::array<uint32_t, 4>             more{};
};

/// A rectangle in clip space at one depth: counterclockwise with y up, as OpenGL sees it.
[[nodiscard]] Push quad(float x0, float y0, float x1, float y1, float z = 0.5f, const Colour& colour = {1.f, 1.f, 1.f, 1.f})
{
    return {.corners = {{{x0, y0, z, 1.f}, {x1, y0, z, 1.f}, {x1, y1, z, 1.f}, {x0, y1, z, 1.f}}}, .colour = colour};
}

/// The same running the other way: the front of the game's glFrontFace(GL_CW).
[[nodiscard]] Push clockwise(Push push)
{
    std::swap(push.corners[1], push.corners[3]);
    return push;
}

using Texel = std::array<uint32_t, 4>;

/// Four 32-bit numbers as they are (Pixels::at would make floats of them).
[[nodiscard]] Texel bitsAt(const Pixels& pixels, uint32_t x, uint32_t y)
{
    Texel texel{};
    std::memcpy(texel.data(), pixels.raw(x, y), std::min<size_t>(pixels.bytes, sizeof(texel)));
    return texel;
}

[[nodiscard]] std::string textOfTexel(const Texel& t)
{
    return textOf("(%d, %d, %d, %d)",
                  static_cast<int>(t[0]),
                  static_cast<int>(t[1]),
                  static_cast<int>(t[2]),
                  static_cast<int>(t[3]));
}

/// How many pixels are not what `wanted(x, y)` says, and the first of them.
struct Wrong
{
    uint32_t    count = 0;
    uint32_t    of    = 0;
    std::string first;

    [[nodiscard]] std::string text() const
    {
        return textOf("%u of %u pixels wrong%s", count, of, first.c_str());
    }
};

constexpr float eightBits = 1.01f / 255.f;

template <typename Wanted>
[[nodiscard]] Wrong compare(const Pixels& pixels, const Wanted& wanted, float tolerance = eightBits)
{
    Wrong wrong{.of = pixels.width * pixels.height};

    for (uint32_t y = 0; y < pixels.height; ++y)
    {
        for (uint32_t x = 0; x < pixels.width; ++x)
        {
            const Colour want = wanted(x, y);

            if (!pixels.is(x, y, want, tolerance) && wrong.count++ == 0)
            {
                wrong.first = textOf(", the first at (%u, %u): %s, wanted (%.6g, %.6g, %.6g, %.6g)",
                                     x,
                                     y,
                                     pixels.text(x, y).c_str(),
                                     static_cast<double>(want[0]),
                                     static_cast<double>(want[1]),
                                     static_cast<double>(want[2]),
                                     static_cast<double>(want[3]));
            }
        }
    }

    return wrong;
}

/// A check line: all pixels are as wanted.
template <typename Wanted>
bool checkPixels(std::string_view name, const Pixels& pixels, const Wanted& wanted, float tolerance = eightBits)
{
    const Wrong wrong = compare(pixels, wanted, tolerance);
    return check(name, wrong.count == 0, "%s", wrong.text().c_str());
}

/// A fault line: the same comparison has to find something wrong.
template <typename Wanted>
bool faultPixels(std::string_view name, const Pixels& pixels, const Wanted& wanted, float tolerance = eightBits)
{
    const Wrong wrong = compare(pixels, wanted, tolerance);
    return fault(name, wrong.count > 0, "%s", wrong.text().c_str());
}

[[nodiscard]] bool inside(const VkRect2D& rect, uint32_t x, uint32_t y)
{
    const auto px = static_cast<int32_t>(x);
    const auto py = static_cast<int32_t>(y);
    return px >= rect.offset.x && py >= rect.offset.y && px < rect.offset.x + static_cast<int32_t>(rect.extent.width) &&
           py < rect.offset.y + static_cast<int32_t>(rect.extent.height);
}

/// The rectangle in an image whose first row is the picture's top: what the design's flipped pass does with viewports,
/// scissors and clears.
[[nodiscard]] VkRect2D mirrored(VkRect2D rect, uint32_t rows)
{
    rect.offset.y = static_cast<int32_t>(rows) - rect.offset.y - static_cast<int32_t>(rect.extent.height);
    return rect;
}

/// The base and what most sections draw with.
struct Kit
{
    Base&            base;
    VkPipelineLayout pushes; // push constants, no sets

    explicit Kit(Base& itsBase) : base{itsBase}, pushes{itsBase.makePipelineLayout({}, 128)}
    {
    }

    [[nodiscard]] Image target(VkFormat          format,
                               VkExtent2D        size    = area,
                               uint32_t          samples = 1,
                               uint32_t          layers  = 1,
                               VkImageUsageFlags usage   = drawnAndRead) const
    {
        return base.makeImage(
            {.format = format, .width = size.width, .height = size.height, .layers = layers, .samples = samples, .usage = usage});
    }

    void draw(VkCommandBuffer cmd, VkPipeline pipeline, const Push& push, uint32_t vertices = 6) const
    {
        vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, pipeline);
        vkCmdPushConstants(cmd, pushes, VK_SHADER_STAGE_ALL, 0, sizeof(push), &push);
        vkCmdDraw(cmd, vertices, 1, 0, 0);
    }

    /// Clears `image`, calls `record` inside the rendering, and reads the image back.
    [[nodiscard]] Pixels render(const Image&                                image,
                                const std::function<void(VkCommandBuffer)>& record,
                                const VkClearValue&                         clear = {}) const
    {
        base.run([&](VkCommandBuffer cmd)
        {
            base.barrier(cmd, image, use::nothing, use::colour);
            base.beginRendering(cmd, {image.desc.width, image.desc.height}, {{.view = image.view, .clear = clear}});
            record(cmd);
            base.endRendering(cmd);
        });

        return base.readImage(image, use::colour);
    }
};

[[nodiscard]] bool canDraw(const Base& base, VkFormat depthFormat)
{
    return base.canMake(
        {.format = depthFormat, .width = width, .height = height, .usage = depthTarget | copySource | copyTarget | sampledImage});
}

/// D24S8 where there is one (the Quest's choice in the design), else D32F_S8.
[[nodiscard]] VkFormat depthStencilFormat(const Base& base)
{
    return canDraw(base, VK_FORMAT_D24_UNORM_S8_UINT) ? VK_FORMAT_D24_UNORM_S8_UINT : VK_FORMAT_D32_SFLOAT_S8_UINT;
}

[[nodiscard]] std::vector<VkFormat> depthStencilFormats(const Base& base)
{
    std::vector<VkFormat> formats;

    for (const VkFormat format : {VK_FORMAT_D24_UNORM_S8_UINT, VK_FORMAT_D32_SFLOAT_S8_UINT})
    {
        if (canDraw(base, format))
        {
            formats.push_back(format);
        }
        else
        {
            value(textOf("%s", formatName(format)), "not a depth target of this device");
        }
    }

    return formats;
}

/// A format's name without VK_FORMAT_ and _PACK32.
[[nodiscard]] std::string shortName(VkFormat format)
{
    std::string name = formatName(format);

    for (const char* const part : {"VK_FORMAT_", "_PACK32"})
    {
        if (const size_t at = name.find(part); at != std::string::npos)
        {
            name.erase(at, std::strlen(part));
        }
    }

    return name;
}


////////////////////////////////////////////////////////////
// rows

constexpr VkRect2D rowsView{{8, 4}, {40, 32}}; // in GL's rows: the lower left corner
constexpr VkRect2D rowsScissor{{12, 9}, {30, 20}};

struct RowsPicture
{
    Pixels prelude; // what the design's QVR_FRAGCOORD and QVR_DFDY give: x, y, the derivative, front or not
    Pixels builtIn; // what gl_FragCoord and dFdy give
};

/// A quad over a viewport and a scissor that don't fill the target. `flipped`: as the design draws into an image that a
/// runtime shows.
[[nodiscard]] RowsPicture drawRows(const Kit& kit, bool flipped, VkFrontFace front, bool isClockwise)
{
    Base&            base     = kit.base;
    const VkFormat   format   = VK_FORMAT_R32G32B32A32_SFLOAT;
    const Image      prelude  = kit.target(format);
    const Image      builtIn  = kit.target(format);
    const VkPipeline pipeline = base.makeGraphics(
        {.layout    = kit.pushes,
         .vert      = "probe_rules.vert",
         .frag      = "probe_rules_rows.frag",
         .constants = {{2, flipped ? 1u : 0u}},
         .cull      = VK_CULL_MODE_BACK_BIT,
         .front     = front,
         .colours   = {format, format}});

    Push push = quad(-1.f, -1.f, 1.f, 1.f);
    push.more = {height, rowsView.extent.height, 0, 0};

    if (isClockwise)
    {
        push = clockwise(push);
    }

    const VkRect2D     view    = flipped ? mirrored(rowsView, height) : rowsView;
    const VkRect2D     scissor = flipped ? mirrored(rowsScissor, height) : rowsScissor;
    const float        top     = static_cast<float>(view.offset.y);
    const float        rows    = static_cast<float>(view.extent.height);
    const VkViewport   viewport{static_cast<float>(view.offset.x),
                                flipped ? top + rows : top,
                                static_cast<float>(view.extent.width),
                                flipped ? -rows : rows,
                                0.f,
                                1.f};
    const VkClearValue empty{{{-1.f, -1.f, -1.f, -1.f}}};

    base.run([&](VkCommandBuffer cmd)
    {
        base.barrier(cmd, prelude, use::nothing, use::colour);
        base.barrier(cmd, builtIn, use::nothing, use::colour);
        base.beginRendering(cmd, area, {{.view = prelude.view, .clear = empty}, {.view = builtIn.view, .clear = empty}});
        vkCmdSetViewport(cmd, 0, 1, &viewport);
        vkCmdSetScissor(cmd, 0, 1, &scissor);
        kit.draw(cmd, pipeline, push);
        base.endRendering(cmd);
    });

    return {base.readImage(prelude, use::colour), base.readImage(builtIn, use::colour)};
}

/// What OpenGL's rules say for drawRows: gl_FragCoord counts from the first row, uv grows with it.
[[nodiscard]] Colour wantedRow(uint32_t x, uint32_t y)
{
    return inside(rowsScissor, x, y) ? Colour{static_cast<float>(x) + 0.5f, static_cast<float>(y) + 0.5f, 1.f, 1.f}
                                     : Colour{-1.f, -1.f, -1.f, -1.f};
}

/// The rows and columns that a rectangle covers whose edges run through pixel centres, 10.5 to 22.5 both ways.
[[nodiscard]] VkRect2D edgeCoverage(const Kit& kit, bool flipped)
{
    const Image      image    = kit.target(VK_FORMAT_R8G8B8A8_UNORM);
    const VkPipeline pipeline = kit.base.makeGraphics(
        {.layout = kit.pushes, .vert = "probe_rules.vert", .frag = "probe_rules_colour.frag", .colours = {image.desc.format}});
    const float  x0     = 10.5f / 32.f - 1.f;
    const float  x1     = 22.5f / 32.f - 1.f;
    const float  y0     = 10.5f / 24.f - 1.f;
    const float  y1     = 22.5f / 24.f - 1.f;
    const Pixels pixels = kit.render(image,
                                     [&](VkCommandBuffer cmd)
    {
        Base::setViewport(cmd, area, flipped);
        kit.draw(cmd, pipeline, quad(x0, y0, x1, y1));
    });

    uint32_t low[2]  = {width, height};
    uint32_t high[2] = {0, 0};

    for (uint32_t y = 0; y < height; ++y)
    {
        for (uint32_t x = 0; x < width; ++x)
        {
            const uint32_t row = flipped ? height - 1 - y : y; // (in GL's rows again)

            if (pixels.at(x, y)[0] > 0.5f)
            {
                low[0]  = std::min(low[0], x);
                low[1]  = std::min(low[1], row);
                high[0] = std::max(high[0], x);
                high[1] = std::max(high[1], row);
            }
        }
    }

    return {{static_cast<int32_t>(low[0]), static_cast<int32_t>(low[1])}, {high[0] - low[0] + 1, high[1] - low[1] + 1}};
}

[[nodiscard]] std::string textOfEdges(const VkRect2D& rect)
{
    return textOf("columns %d to %d, rows %d to %d",
                  rect.offset.x,
                  rect.offset.x + static_cast<int32_t>(rect.extent.width) - 1,
                  rect.offset.y,
                  rect.offset.y + static_cast<int32_t>(rect.extent.height) - 1);
}

void testRows(const Kit& kit)
{
    Base& base = kit.base;

    // 1. Positive height, clip space as GL has it: the same addresses and values as GL.
    const RowsPicture straight = drawRows(kit, false, VK_FRONT_FACE_COUNTER_CLOCKWISE, true);
    checkPixels("rows, positive height: gl_FragCoord, dFdy, viewport and scissor count from GL's first row",
                straight.builtIn,
                wantedRow,
                0.001f);
    faultPixels("rows: one row off", straight.builtIn, [](uint32_t x, uint32_t y) { return wantedRow(x, y + 1); }, 0.001f);

    // 2. The flipped pass: each row holds what its mirror image held, by the prelude's forms.
    const RowsPicture flipped      = drawRows(kit, true, VK_FRONT_FACE_CLOCKWISE, true);
    const auto        wantedMirror = [&](uint32_t x, uint32_t y) { return straight.prelude.at(x, height - 1 - y); };
    checkPixels("rows, negative height: the mirror image, with QVR_FRAGCOORD, QVR_DFDY and mirrored rectangles",
                flipped.prelude,
                wantedMirror,
                0.001f);
    faultPixels("rows, negative height: the built-ins instead", flipped.builtIn, wantedMirror, 0.001f);
    value("rows, negative height: dFdy of what grows upwards", static_cast<double>(flipped.builtIn.at(20, 24)[2]));

    // 3. Which face is the front.
    struct Case
    {
        bool        flipped;
        VkFrontFace front;
        const char* name;
    };

    for (const Case& c : {Case{false, VK_FRONT_FACE_COUNTER_CLOCKWISE, "positive height, COUNTER_CLOCKWISE"},
                          Case{true, VK_FRONT_FACE_CLOCKWISE, "negative height, CLOCKWISE"}})
    {
        const auto drawn = [&](VkFrontFace front, bool isClockwise)
        {
            const Pixels pixels = drawRows(kit, c.flipped, front, isClockwise).prelude;
            return pixels.width * pixels.height - pixels.count({-1.f, -1.f, -1.f, -1.f}, 0.001f);
        };
        const VkFrontFace other = c.front == VK_FRONT_FACE_CLOCKWISE ? VK_FRONT_FACE_COUNTER_CLOCKWISE : VK_FRONT_FACE_CLOCKWISE;
        const uint32_t all  = rowsScissor.extent.width * rowsScissor.extent.height;
        const uint32_t gl   = drawn(c.front, true);
        const uint32_t back = drawn(c.front, false);
        check(textOf("rows, %s is GL's CW: its front is drawn, its back culled", c.name),
              gl == all && back == 0,
              "%u and %u of %u pixels",
              gl,
              back,
              all);
        const uint32_t turned = drawn(other, true);
        fault(textOf("rows, %s: the other winding", c.name), turned == 0, "%u pixels", turned);
    }

    // 4. A full-screen pass that samples a picture of the same size by uv, with every texel different.
    std::vector<uint8_t> texels(static_cast<size_t>(width) * height * 4);

    for (uint32_t i = 0; i < width * height; ++i)
    {
        const uint8_t texel[4] = {static_cast<uint8_t>(i % width * 4), static_cast<uint8_t>(i / width * 5), 77, 255};
        std::memcpy(&texels[static_cast<size_t>(i) * 4], texel, 4);
    }

    const Image source = kit.target(VK_FORMAT_R8G8B8A8_UNORM);
    const Image result = kit.target(VK_FORMAT_R8G8B8A8_UNORM);
    base.writeImage(source, texels.data(), texels.size(), use::nothing, use::sampled);

    const VkDescriptorSetLayout setLayout = base.makeSetLayout({{0, VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER}});
    const VkPipelineLayout      layout    = base.makePipelineLayout({setLayout}, 128);
    const VkDescriptorSet       set       = base.makeSet(setLayout);
    const VkPipeline            copy      = base.makeGraphics(
        {.layout = layout, .vert = "probe_rules.vert", .frag = "probe_rules_texture.frag", .colours = {result.desc.format}});
    base.bind(set,
              0,
              VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER,
              source.view,
              VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL,
              base.makeSampler({.filter = VK_FILTER_NEAREST, .mip = VK_SAMPLER_MIPMAP_MODE_NEAREST}));

    const auto pass = [&](bool up)
    {
        return kit.render(result,
                          [&](VkCommandBuffer cmd)
        {
            Base::setViewport(cmd, area, up);
            vkCmdBindDescriptorSets(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, layout, 0, 1, &set, 0, nullptr);
            vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, copy);
            const Push push = quad(-1.f, -1.f, 1.f, 1.f);
            vkCmdPushConstants(cmd, layout, VK_SHADER_STAGE_ALL, 0, sizeof(push), &push);
            vkCmdDraw(cmd, 6, 1, 0, 0);
        });
    };
    const auto texelAt = [&](uint32_t x, uint32_t y)
    { return Colour{static_cast<float>(x * 4) / 255.f, static_cast<float>(y * 5) / 255.f, 77.f / 255.f, 1.f}; };
    const Pixels kept = pass(false);
    checkPixels("rows: a full-screen pass by uv keeps every texel at its address", kept, texelAt, 0.001f);
    const Pixels turned = pass(true);
    checkPixels("rows: the same in a flipped pass turns the picture over, texel by texel",
                turned,
                [&](uint32_t x, uint32_t y) { return texelAt(x, height - 1 - y); },
                0.001f);
    faultPixels("rows: a flipped picture taken for a straight one", turned, texelAt, 0.001f);

    // 5. Edges that run through pixel centres.
    value("rows: a rectangle from 10.5 to 22.5 both ways covers", textOfEdges(edgeCoverage(kit, false)));
    value("rows: the same in a flipped pass, in GL's rows", textOfEdges(edgeCoverage(kit, true)));
}


////////////////////////////////////////////////////////////
// depth

void testDepth(const Kit& kit)
{
    Base& base = kit.base;

    for (const VkFormat format :
         {VK_FORMAT_D16_UNORM, VK_FORMAT_D24_UNORM_S8_UINT, VK_FORMAT_D32_SFLOAT, VK_FORMAT_D32_SFLOAT_S8_UINT})
    {
        const std::string name = shortName(format);

        if (!canDraw(base, format))
        {
            value(textOf("depth, %s", name.c_str()), "not a depth target of this device");
            continue;
        }

        const Image  colour = kit.target(VK_FORMAT_R8G8B8A8_UNORM);
        const Image  depth  = kit.target(format, area, 1, 1, depthTarget | copySource);
        GraphicsDesc desc{.layout     = kit.pushes,
                          .vert       = "probe_rules.vert",
                          .frag       = "probe_rules_colour.frag",
                          .depthTest  = true,
                          .depthWrite = true,
                          .colours    = {colour.desc.format},
                          .depth      = format,
                          .dynamic    = {VK_DYNAMIC_STATE_DEPTH_COMPARE_OP}};

        if ((formatInfo(format).aspects & VK_IMAGE_ASPECT_STENCIL_BIT) != 0)
        {
            desc.stencil = format;
        }

        const VkPipeline plain   = base.makeGraphics(desc);
        desc.depthClamp          = true;
        const VkPipeline clamped = base.makeGraphics(desc);

        const Colour red{1.f, 0.f, 0.f, 1.f};
        const Colour green{0.f, 1.f, 0.f, 1.f};
        const Colour blue{0.f, 0.f, 1.f, 1.f};
        const Colour white{1.f, 1.f, 1.f, 1.f};

        // Columns: 0-15 far only, 16-31 near over far, 32-47 near alone, 48-63 at depth 0 exactly.
        const auto scene = [&](VkCompareOp compare_)
        {
            base.run([&](VkCommandBuffer cmd)
            {
                const Target target{.view = depth.view}; // (cleared to depth 0)
                base.barrier(cmd, colour, use::nothing, use::colour);
                base.barrier(cmd, depth, use::nothing, use::depth);
                base.beginRendering(cmd,
                                    area,
                                    {{.view = colour.view}},
                                    {.depth = &target, .stencil = desc.stencil != VK_FORMAT_UNDEFINED ? &target : nullptr});
                vkCmdSetDepthCompareOp(cmd, compare_);
                kit.draw(cmd, plain, quad(-1.f, -1.f, 0.f, 1.f, 0.25f, green));
                kit.draw(cmd, plain, quad(-0.5f, -1.f, 0.5f, 1.f, 0.75f, red));
                kit.draw(cmd, plain, quad(-1.f, -1.f, 0.5f, 1.f, 0.25f, blue)); // equal to green's, behind red's
                kit.draw(cmd, plain, quad(0.5f, -1.f, 1.f, 1.f, 0.f, white));
                base.endRendering(cmd);
            });

            return base.readImage(colour, use::colour);
        };
        const auto wanted = [&](uint32_t x, uint32_t) { return x < 16 ? blue : x < 48 ? red : white; };
        checkPixels(textOf("depth, %s: reversed, GREATER_OR_EQUAL, cleared to 0", name.c_str()),
                    scene(VK_COMPARE_OP_GREATER_OR_EQUAL),
                    wanted);

        const Pixels depths = base.readImage(depth, use::depth);
        checkPixels(textOf("depth, %s: the values as they were given", name.c_str()), depths, [](uint32_t x, uint32_t) {
            return Colour{x < 16 ? 0.25f : x < 48 ? 0.75f : 0.f, 0.f, 0.f, 1.f};
        }, format == VK_FORMAT_D16_UNORM ? 1.f / 65535.f : 1.f / 16777215.f);
        faultPixels(textOf("depth, %s: with LESS_OR_EQUAL", name.c_str()), scene(VK_COMPARE_OP_LESS_OR_EQUAL), wanted);

        // The game's depth ranges, and what lies before the near plane: gone, or with depth clamp pressed onto it.
        const auto depthOf = [&](float near, float far, float z, VkPipeline pipeline)
        {
            base.run([&](VkCommandBuffer cmd)
            {
                const Target     target{.view = depth.view};
                const VkViewport viewport{0.f, 0.f, width, height, near, far};
                base.barrier(cmd, colour, use::nothing, use::colour);
                base.barrier(cmd, depth, use::nothing, use::depth);
                base.beginRendering(cmd,
                                    area,
                                    {{.view = colour.view}},
                                    {.depth = &target, .stencil = desc.stencil != VK_FORMAT_UNDEFINED ? &target : nullptr});
                vkCmdSetViewport(cmd, 0, 1, &viewport);
                vkCmdSetDepthCompareOp(cmd, VK_COMPARE_OP_GREATER_OR_EQUAL);
                kit.draw(cmd, pipeline, quad(-1.f, -1.f, 1.f, 1.f, z));
                base.endRendering(cmd);
            });

            return base.readImage(depth, use::depth).at(width / 2, height / 2)[0];
        };
        const float model  = depthOf(0.7f, 1.f, 0.5f, plain);
        const float near   = depthOf(1.f, 1.f, 0.5f, plain);
        const float beyond = depthOf(0.f, 1.f, 1.5f, plain);
        const float held   = depthOf(0.f, 1.f, 1.5f, clamped);
        const float range  = depthOf(0.7f, 1.f, 1.5f, clamped);
        check(textOf("depth, %s: the ranges 0.7 to 1 and 1 to 1", name.c_str()),
              std::abs(model - 0.85f) < 0.0001f && near == 1.f,
              "z 0.5 becomes %.6f and %.6f",
              static_cast<double>(model),
              static_cast<double>(near));
        check(textOf("depth, %s: nearer than the near plane is cut; with depth clamp it stays, at the range's end",
                     name.c_str()),
              beyond == 0.f && held == 1.f && range == 1.f,
              "z 1.5 becomes %.6f without, %.6f and %.6f with",
              static_cast<double>(beyond),
              static_cast<double>(held),
              static_cast<double>(range));
    }
}


////////////////////////////////////////////////////////////
// bias

/// glPolygonOffset's or vkCmdSetDepthBias's arguments.
struct Offset
{
    float factor; // times the polygon's steepest slope
    float units;  // times the format's smallest step
};

constexpr std::array<Offset, 12> offsets{
    {{0.f, 0.f}, // first: what the others are compared with
     {0.f, 1.f},
     {0.f, 2.f},
     {0.f, 16.f},
     {0.f, -1.f},
     {1.f, 0.f},
     {2.f, 0.f},
     {1.f, 1.f},   // GL_PolygonOffset(OFFSET_DECAL) under reversed depth
     {1.f, 2.f},   // OFFSET_FOG
     {1.f, 3.f},   // OFFSET_SHOWTRIS
     {-1.f, -1.f}, // OFFSET_BMODEL
     {1.f, 4.f}}}; // the game's own motion vectors

struct Slope
{
    const char* name;
    float       at;     // depth at the picture's first corner
    float       alongX; // a pixel
    float       alongY;
};

constexpr std::array<Slope, 4> slopes{
    {{"level, depth 0.3", 0.3f, 0.f, 0.f},
     {"level, depth 0.7", 0.7f, 0.f, 0.f},
     {"sloping by 1/1024 and 1/2048 a pixel", 0.25f, 1.f / 1024.f, 1.f / 2048.f},
     {"sloping by 1/80 a pixel, 0.1 to 0.9", 0.1f, 1.f / 80.f, 0.f}}};

[[nodiscard]] Push sloped(const Slope& slope)
{
    Push push = quad(-1.f, -1.f, 1.f, 1.f);

    for (std::array<float, 4>& corner : push.corners)
    {
        corner[2] = slope.at + (corner[0] > 0.f ? slope.alongX * width : 0.f) +
                    (corner[1] > 0.f ? slope.alongY * height : 0.f);
    }

    return push;
}

/// The pixels whose depths are looked at.
constexpr std::array<std::array<uint32_t, 2>, 2> biasPixels{{{5, 7}, {40, 30}}};

/// [slope][offset][pixel]: the depth as the format holds it, a count of 1/(2^24 - 1) or a float's bits.
using BiasBits = std::array<std::array<std::array<uint32_t, biasPixels.size()>, offsets.size()>, slopes.size()>;

[[nodiscard]] BiasBits biasByVulkan(const Kit& kit, VkFormat format)
{
    Base&        base  = kit.base;
    const Image  depth = kit.target(format, area, 1, 1, depthTarget | copySource);
    GraphicsDesc desc{.layout     = kit.pushes,
                      .vert       = "probe_rules.vert",
                      .depthTest  = true,
                      .depthWrite = true,
                      .depth      = format,
                      .dynamic    = {VK_DYNAMIC_STATE_DEPTH_BIAS, VK_DYNAMIC_STATE_DEPTH_BIAS_ENABLE}};
    const bool   stencil = (formatInfo(format).aspects & VK_IMAGE_ASPECT_STENCIL_BIT) != 0;
    desc.stencil         = stencil ? format : VK_FORMAT_UNDEFINED;

    const VkPipeline pipeline = base.makeGraphics(desc);
    BiasBits         bits{};

    for (size_t s = 0; s < slopes.size(); ++s)
    {
        for (size_t o = 0; o < offsets.size(); ++o)
        {
            base.run([&](VkCommandBuffer cmd)
            {
                const Target target{.view = depth.view};
                base.barrier(cmd, depth, use::nothing, use::depth);
                base.beginRendering(cmd, area, {}, {.depth = &target, .stencil = stencil ? &target : nullptr});
                vkCmdSetDepthBiasEnable(cmd, o > 0 ? VK_TRUE : VK_FALSE);
                vkCmdSetDepthBias(cmd, offsets[o].units, 0.f, offsets[o].factor);
                kit.draw(cmd, pipeline, sloped(slopes[s]));
                base.endRendering(cmd);
            });

            const Pixels pixels = base.readImage(depth, use::depth);

            for (size_t p = 0; p < biasPixels.size(); ++p)
            {
                const uint32_t raw = bitsAt(pixels, biasPixels[p][0], biasPixels[p][1])[0];
                bits[s][o][p]      = pixels.format == VK_FORMAT_X8_D24_UNORM_PACK32 ? raw & 0xFFFFFF : raw;
            }
        }
    }

    return bits;
}

[[nodiscard]] double depthOfBits(uint32_t bits, bool isFloat)
{
    return isFloat ? static_cast<double>(std::bit_cast<float>(bits)) : static_cast<double>(bits) / 16777215.0;
}

/// Checks the formula that OpenGL and Vulkan share: slope * factor + r * units, r 2^-24 for D24 and 2^(e - 23) for a
/// float, where e is the exponent of the polygon's largest depth.
void judgeBias(const char* who, const std::string& name, const BiasBits& bits, bool isFloat)
{
    for (size_t s = 0; s < slopes.size(); ++s)
    {
        const Slope& slope   = slopes[s];
        const double largest = static_cast<double>(slope.at + slope.alongX * width + slope.alongY * height);
        const double step    = isFloat ? std::ldexp(1.0, std::ilogb(largest) - 23) : std::ldexp(1.0, -24);
        const double steep   = static_cast<double>(std::max(slope.alongX, slope.alongY));
        const double longest = std::hypot(static_cast<double>(slope.alongX), static_cast<double>(slope.alongY));
        const auto   moved   = [&](size_t offset, size_t pixel)
        { return depthOfBits(bits[s][offset][pixel], isFloat) - depthOfBits(bits[s][0][pixel], isFloat); };

        const double unit   = moved(3, 0) / 16.0 / step; // (from 16 units: one alone may be lost in rounding)
        double       factor = 0.0;
        double       worst  = 0.0; // the largest distance from the formula, in steps
        double       turned = 0.0; // and from the formula with the opposite sign

        if (steep > 0.0)
        {
            factor = moved(5, 0) / steep;
        }

        for (size_t o = 1; o < offsets.size(); ++o)
        {
            for (size_t p = 0; p < biasPixels.size(); ++p)
            {
                const double wanted = static_cast<double>(offsets[o].factor) * factor * steep +
                                      static_cast<double>(offsets[o].units) * std::round(unit) * step;
                worst               = std::max(worst, std::abs(moved(o, p) - wanted) / step);
                turned              = std::max(turned, std::abs(moved(o, p) + wanted) / step);
            }
        }

        Line{"value"}
            .add("name", textOf("bias, %s, %s, %s", who, name.c_str(), slope.name))
            .add("value", unit)
            .add("unit", isFloat ? "x 2^(e-23) for one unit" : "x 2^-24 for one unit")
            .add("factor_1_in_steepest_slopes", factor)
            .add("sqrt_would_be", steep > 0.0 ? longest / steep : 0.0)
            .add("worst_from_formula_in_steps", worst);
        check(textOf("bias, %s, %s, %s: slope * factor + step * units", who, name.c_str(), slope.name),
              unit > 0.9 && unit < 2.1 && (steep == 0.0 || (factor > 0.99 && factor < longest / steep * 1.01)) &&
                  worst <= 2.01,
              "one unit %.3f steps, factor 1 is %.4f slopes, at most %.2f steps off",
              unit,
              factor,
              worst);

        if (s == 0)
        {
            fault(textOf("bias, %s, %s: the formula with the opposite sign", who, name.c_str()),
                  turned > 2.01,
                  "%.2f steps off",
                  turned);
        }
    }
}

[[nodiscard]] std::vector<VkFormat> biasFormats(const Base& base)
{
    std::vector<VkFormat> formats;

    for (const VkFormat format : {VK_FORMAT_D24_UNORM_S8_UINT, VK_FORMAT_D32_SFLOAT, VK_FORMAT_D32_SFLOAT_S8_UINT})
    {
        if (canDraw(base, format))
        {
            formats.push_back(format);
        }
    }

    return formats;
}

/// A decal on a wall that recedes, both in the wall's plane but with other corners: how many of its pixels are seen.
[[nodiscard]] uint32_t decalSeen(const Kit& kit, VkFormat format, const Offset& offset, uint32_t& covered)
{
    Base&        base   = kit.base;
    const Image  colour = kit.target(VK_FORMAT_R8G8B8A8_UNORM, {256, 192});
    const Image  depth  = kit.target(format, {256, 192}, 1, 1, depthTarget);
    GraphicsDesc desc{.layout     = kit.pushes,
                      .vert       = "probe_rules.vert",
                      .frag       = "probe_rules_colour.frag",
                      .depthTest  = true,
                      .depthWrite = true,
                      .colours    = {colour.desc.format},
                      .depth      = format,
                      .dynamic    = {VK_DYNAMIC_STATE_DEPTH_BIAS, VK_DYNAMIC_STATE_DEPTH_BIAS_ENABLE}};
    desc.stencil = (formatInfo(format).aspects & VK_IMAGE_ASPECT_STENCIL_BIT) != 0 ? format : VK_FORMAT_UNDEFINED;
    const VkPipeline pipeline = base.makeGraphics(desc);

    // The wall: x from -100 to 100 and y from -80 to 90, z from 60 to 400 to the right, seen with a near plane at 4 (as
    // GL_FrustumMatrix has it without the far plane: depth = near / distance).
    const auto point = [](float u, float v)
    {
        const float distance = 60.f + 340.f * u + 25.f * v;
        return std::array<float, 4>{(-100.f + 200.f * u) * 1.2f, (-80.f + 170.f * v) * 1.6f, 4.f, distance};
    };
    Push wall{.corners = {point(0.f, 0.f), point(1.f, 0.f), point(1.f, 1.f), point(0.f, 1.f)},
              .colour  = {1.f, 0.f, 0.f, 1.f}};
    Push decal{.corners = {point(0.13f, 0.31f), point(0.71f, 0.17f), point(0.83f, 0.77f), point(0.19f, 0.69f)},
               .colour  = {0.f, 1.f, 0.f, 1.f}};

    const auto picture = [&](bool withWall)
    {
        base.run([&](VkCommandBuffer cmd)
        {
            const Target target{.view = depth.view, .store = VK_ATTACHMENT_STORE_OP_DONT_CARE};
            base.barrier(cmd, colour, use::nothing, use::colour);
            base.barrier(cmd, depth, use::nothing, use::depth);
            base.beginRendering(cmd,
                                {256, 192},
                                {{.view = colour.view}},
                                {.depth = &target, .stencil = desc.stencil != VK_FORMAT_UNDEFINED ? &target : nullptr});
            vkCmdSetDepthBias(cmd, offset.units, 0.f, offset.factor);
            vkCmdSetDepthBiasEnable(cmd, VK_FALSE);

            if (withWall)
            {
                kit.draw(cmd, pipeline, wall);
            }

            vkCmdSetDepthBiasEnable(cmd, VK_TRUE);
            kit.draw(cmd, pipeline, decal);
            base.endRendering(cmd);
        });

        return base.readImage(colour, use::colour).count({0.f, 1.f, 0.f, 1.f});
    };
    covered = picture(false);
    return picture(true);
}

void testBias(const Kit& kit)
{
    for (const VkFormat format : biasFormats(kit.base))
    {
        const std::string name    = shortName(format);
        const bool        isFloat = format != VK_FORMAT_D24_UNORM_S8_UINT;
        judgeBias("Vulkan", name, biasByVulkan(kit, format), isFloat);

        uint32_t       covered = 0;
        const uint32_t toward  = decalSeen(kit, format, {1.f, 1.f}, covered);
        const uint32_t none    = decalSeen(kit, format, {0.f, 0.f}, covered);
        const uint32_t away    = decalSeen(kit, format, {-1.f, -1.f}, covered);
        check(textOf("bias, %s: (1, 1) puts all of a decal before its wall, (-1, -1) all of it behind", name.c_str()),
              toward == covered && away == 0,
              "%u and %u of %u pixels seen",
              toward,
              away,
              covered);
        fault(textOf("bias, %s: no offset", name.c_str()), none != covered, "%u of %u pixels seen", none, covered);
    }
}


////////////////////////////////////////////////////////////
// clip

void testClip(const Kit& kit)
{
    const Image image = kit.target(VK_FORMAT_R8G8B8A8_UNORM);

    const auto draw = [&](const char* vert, uint32_t planes, uint32_t always)
    {
        const VkPipeline pipeline = kit.base.makeGraphics(
            {.layout    = kit.pushes,
             .vert      = vert,
             .frag      = "probe_rules_colour.frag",
             .constants = {{0, planes}, {1, always}},
             .colours   = {image.desc.format}});
        // Crooked, so that a clip distance that moved an edge would show.
        Push push          = quad(-0.93f, -0.87f, 0.91f, 0.95f);
        push.corners[2][0] = 0.61f;
        return kit.render(image, [&](VkCommandBuffer cmd) { kit.draw(cmd, pipeline, push); });
    };
    const Pixels whole = draw("probe_rules.vert", 0, 0);
    const auto   part  = [&](bool right, bool upper)
    {
        return [&whole, right, upper](uint32_t x, uint32_t y)
        { return (right && x < width / 2) || (upper && y < height / 2) ? Colour{} : whole.at(x, y); };
    };
    const Pixels none = draw("probe_rules_clip.vert", 0, 0);
    check("clip: written 1 for planes that don't apply, the picture is the one without clip distances",
          none.data == whole.data && whole.count({}) < width * height,
          "%u pixels covered",
          width * height - whole.count({}));
    checkPixels("clip: plane 0 by the specialization constant", draw("probe_rules_clip.vert", 1, 0), part(true, false));
    checkPixels("clip: planes 0 and 1", draw("probe_rules_clip.vert", 3, 0), part(true, true));

    // Plane 2's distance is -1 everywhere: with the plane off, GL draws all of it.
    const uint32_t left = width * height - draw("probe_rules_clip.vert", 0, 1).count({});
    check("clip: a distance that is written always cuts, there is no plane to switch off", left == 0, "%u pixels left", left);
    faultPixels("clip: plane 0 taken for none", draw("probe_rules_clip.vert", 1, 0), part(false, false));
}


////////////////////////////////////////////////////////////
// flat

constexpr uint32_t flatTriangles = 7;

/// For a list and for a strip of 7 triangles: the vertex each one's flat varying came from, and its gl_PrimitiveID.
/// `pixels(strip)` draws and gives a function of x and y.
template <typename Draw>
[[nodiscard]] std::array<std::array<Texel, flatTriangles>, 2> flatVertices(const Draw& pixels)
{
    std::array<std::array<Texel, flatTriangles>, 2> seen{};

    for (const bool strip : {false, true})
    {
        const auto picture = pixels(strip);

        for (uint32_t i = 0; i < flatTriangles; ++i)
        {
            // The middle of the triangle that probe_rules_flat.vert draws.
            const float n          = static_cast<float>(flatTriangles);
            const float t          = static_cast<float>(i);
            const float x          = strip ? (t + 1.f) / (n + 1.f) : (t + 1.f / 3.f) / n;
            const float y          = strip && i % 2 == 1 ? 2.f / 3.f : 1.f / 3.f;
            seen[strip ? 1 : 0][i] = picture(static_cast<uint32_t>(x * width), static_cast<uint32_t>(y * height));
        }
    }

    return seen;
}

[[nodiscard]] std::string textOfVertices(const std::array<Texel, flatTriangles>& seen)
{
    std::string text;

    for (const Texel& texel : seen)
    {
        text += textOf("%s%d", text.empty() ? "" : " ", static_cast<int>(texel[0]));
    }

    return text;
}

[[nodiscard]] std::array<std::array<Texel, flatTriangles>, 2> flatByVulkan(const Kit& kit, bool last)
{
    const Image image = kit.target(VK_FORMAT_R32G32B32A32_UINT);

    return flatVertices([&](bool strip)
    {
        const VkPipelineRasterizationProvokingVertexStateCreateInfoEXT
            provoking{.sType = VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_PROVOKING_VERTEX_STATE_CREATE_INFO_EXT,
                      .provokingVertexMode = VK_PROVOKING_VERTEX_MODE_LAST_VERTEX_EXT};
        const VkPipeline pipeline = kit.base.makeGraphics(
            {.layout            = kit.pushes,
             .vert              = "probe_rules_flat.vert",
             .frag              = "probe_rules_flat.frag",
             .topology          = strip ? VK_PRIMITIVE_TOPOLOGY_TRIANGLE_STRIP : VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST,
             .colours           = {image.desc.format},
             .rasterizationNext = last ? &provoking : nullptr});
        const Push push{.more = {strip ? 1u : 0u, flatTriangles, 0, 0}};
        return [pixels = kit.render(image, [&](VkCommandBuffer cmd) {
            kit.draw(cmd, pipeline, push, strip ? flatTriangles + 2 : flatTriangles * 3);
        })](uint32_t x, uint32_t y) { return bitsAt(pixels, x, y); };
    });
}

/// How many of the triangles took another vertex than their first, or than their last.
[[nodiscard]] uint32_t flatWrong(const std::array<std::array<Texel, flatTriangles>, 2>& seen, bool last)
{
    uint32_t wrong = 0;

    for (uint32_t i = 0; i < flatTriangles; ++i)
    {
        wrong += seen[0][i][0] == i * 3 + (last ? 2 : 0) && seen[0][i][3] == 1 ? 0 : 1;
        wrong += seen[1][i][0] == i + (last ? 2 : 0) && seen[1][i][3] == 1 ? 0 : 1;
    }

    return wrong;
}

void testFlat(const Kit& kit)
{
    const auto usual = flatByVulkan(kit, false);
    check("flat: Vulkan's own way takes the first vertex",
          flatWrong(usual, false) == 0,
          "list %s, strip %s",
          textOfVertices(usual[0]).c_str(),
          textOfVertices(usual[1]).c_str());
    fault("flat: taken for the last", flatWrong(usual, true) > 0, "%u of 14 triangles", flatWrong(usual, true));

    uint32_t wrong = 0;

    for (uint32_t i = 0; i < flatTriangles; ++i)
    {
        wrong += usual[0][i][1] == i && usual[1][i][1] == i ? 0 : 1;
    }

    check("flat: gl_PrimitiveID in a fragment shader without a geometry stage counts the triangles",
          wrong == 0,
          "%u of 7 wrong",
          wrong);

    if (kit.base.has("provokingVertexLast"))
    {
        const auto last = flatByVulkan(kit, true);
        check("flat: with VK_EXT_provoking_vertex the last one, as OpenGL does",
              flatWrong(last, true) == 0,
              "list %s, strip %s",
              textOfVertices(last[0]).c_str(),
              textOfVertices(last[1]).c_str());

        VkPhysicalDeviceProvokingVertexPropertiesEXT mode{
            .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PROVOKING_VERTEX_PROPERTIES_EXT};
        VkPhysicalDeviceProperties2 all{.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PROPERTIES_2, .pNext = &mode};
        vkGetPhysicalDeviceProperties2(kit.base.gpu, &all);
        value("flat: pipelines of both ways in one pass",
              mode.provokingVertexModePerPipeline == VK_TRUE ? "allowed" : "not allowed");
    }
    else
    {
        value("flat: VK_EXT_provoking_vertex", "not there");
    }
}


////////////////////////////////////////////////////////////
// builtins

void testBuiltins(const Kit& kit)
{
    Base&          base   = kit.base;
    const VkFormat format = VK_FORMAT_R32G32B32A32_UINT;
    const Image    first  = kit.target(format);
    const Image    second = kit.target(format);

    // Command d: indices from its own part of the index buffer, whose values are 10 * d above; a vertex offset; a first
    // instance. In a larger struct, as a renderer keeps its own data beside the command.
    struct Command
    {
        VkDrawIndexedIndirectCommand draw;
        uint32_t                     own[3];
    };

    constexpr uint32_t                    draws = 5;
    constexpr std::array<int32_t, draws>  vertexOffset{7, -5, 200, 0, 333};
    constexpr std::array<uint32_t, draws> firstInstance{2, 0, 31, 7, 100};
    constexpr std::array<uint32_t, draws> instances{1, 2, 3, 4, 1};
    std::vector<uint32_t>                 indices;
    std::vector<Command>                  commands;
    std::vector<uint32_t>                 vertexNumbers(1000);
    std::vector<uint32_t>                 instanceNumbers(1000);

    for (uint32_t i = 0; i < 1000; ++i)
    {
        vertexNumbers[i]   = i;
        instanceNumbers[i] = 5000 + i;
    }

    for (uint32_t d = 0; d < draws; ++d)
    {
        commands.push_back(
            {{6, instances[d], static_cast<uint32_t>(indices.size()), vertexOffset[d], firstInstance[d]}, {}});

        for (const uint32_t corner : {0u, 1u, 2u, 0u, 2u, 3u})
        {
            indices.push_back(10 * d + corner);
        }
    }

    // Behind them three more that would be seen, for the count that a buffer holds.
    for (uint32_t d = draws; d < draws + 3; ++d)
    {
        commands.push_back({{6, 4, 0, 0, 0}, {}});
    }

    const auto fill = [&](const auto& numbers, VkBufferUsageFlags usage)
    {
        const size_t bytes  = numbers.size() * sizeof(numbers[0]);
        const Buffer buffer = base.makeBuffer(bytes, usage);
        base.write(buffer, numbers.data(), bytes);
        return buffer;
    };
    const Buffer indexBuffer    = fill(indices, VK_BUFFER_USAGE_INDEX_BUFFER_BIT);
    const Buffer commandBuffer  = fill(commands, VK_BUFFER_USAGE_INDIRECT_BUFFER_BIT);
    const Buffer vertexBuffer   = fill(vertexNumbers, VK_BUFFER_USAGE_VERTEX_BUFFER_BIT);
    const Buffer instanceBuffer = fill(instanceNumbers, VK_BUFFER_USAGE_VERTEX_BUFFER_BIT);
    const Buffer countBuffer    = fill(std::vector<uint32_t>{draws}, VK_BUFFER_USAGE_INDIRECT_BUFFER_BIT);

    const VkPipeline pipeline = base.makeGraphics(
        {.layout           = kit.pushes,
         .vert             = "probe_rules_builtins.vert",
         .frag             = "probe_rules_builtins.frag",
         .vertexBindings   = {{0, 4, VK_VERTEX_INPUT_RATE_VERTEX}, {1, 4, VK_VERTEX_INPUT_RATE_INSTANCE}},
         .vertexAttributes = {{0, 0, VK_FORMAT_R32_UINT, 0}, {1, 1, VK_FORMAT_R32_UINT, 0}},
         .colours          = {format, format}});

    const auto picture = [&](const std::function<void(VkCommandBuffer)>& draw)
    {
        base.run([&](VkCommandBuffer cmd)
        {
            const VkClearValue empty{.color = {.uint32 = {999999, 0, 0, 0}}};
            const Push         push{.more = {width, height, 10, 0}};
            const VkBuffer     vertexBuffers[] = {vertexBuffer.buffer, instanceBuffer.buffer};
            const VkDeviceSize from[]          = {0, 0};
            base.barrier(cmd, first, use::nothing, use::colour);
            base.barrier(cmd, second, use::nothing, use::colour);
            base.beginRendering(cmd, area, {{.view = first.view, .clear = empty}, {.view = second.view, .clear = empty}});
            vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, pipeline);
            vkCmdPushConstants(cmd, kit.pushes, VK_SHADER_STAGE_ALL, 0, sizeof(push), &push);
            vkCmdBindVertexBuffers(cmd, 0, 2, vertexBuffers, from);
            vkCmdBindIndexBuffer(cmd, indexBuffer.buffer, 0, VK_INDEX_TYPE_UINT32);
            draw(cmd);
            base.endRendering(cmd);
        });

        return std::pair{base.readImage(first, use::colour), base.readImage(second, use::colour)};
    };

    // Every tile's two triangles against what the commands say. `drawId(d)`: what gl_DrawID should be, and the column.
    const auto wrongTiles =
        [&](const std::pair<Pixels, Pixels>& pixels, uint32_t from, uint32_t to, uint32_t instanceShift, std::string& text)
    {
        uint32_t wrong = 0;

        for (uint32_t column = 0; column < width / 8; ++column)
        {
            for (uint32_t row = 0; row < height / 8; ++row)
            {
                const uint32_t d     = from + column;
                const bool     drawn = d < to && row < instances[d];

                for (uint32_t triangle = 0; triangle < 2; ++triangle)
                {
                    const uint32_t x = column * 8 + (triangle == 0 ? 6 : 1);
                    const uint32_t y = row * 8 + (triangle == 0 ? 1 : 6);
                    Texel          one{999999, 0, 0, 0};
                    Texel          two = one;

                    if (drawn)
                    {
                        const uint32_t vertex   = static_cast<uint32_t>(static_cast<int32_t>(10 * d) + vertexOffset[d]);
                        const uint32_t instance = firstInstance[d] + row + instanceShift;
                        one = {instance, firstInstance[d], column, static_cast<uint32_t>(vertexOffset[d])};
                        two = {vertex, vertex, 5000 + instance, triangle};
                    }

                    if ((bitsAt(pixels.first, x, y) != one || bitsAt(pixels.second, x, y) != two) && wrong++ == 0)
                    {
                        text = textOf(", draw %u, instance %u: %s %s, wanted %s %s",
                                      d,
                                      row,
                                      textOfTexel(bitsAt(pixels.first, x, y)).c_str(),
                                      textOfTexel(bitsAt(pixels.second, x, y)).c_str(),
                                      textOfTexel(one).c_str(),
                                      textOfTexel(two).c_str());
                    }
                }
            }
        }

        return wrong;
    };

    const auto judge = [&](const char* name, const std::pair<Pixels, Pixels>& pixels, uint32_t from, uint32_t to)
    {
        std::string    text;
        const uint32_t wrong = wrongTiles(pixels, from, to, 0, text);
        check(textOf("builtins, %s: gl_InstanceIndex has the first instance in it, gl_VertexIndex the vertex offset; attributes "
                     "follow them; gl_DrawID and gl_PrimitiveID count from 0",
                     name),
              wrong == 0,
              "%u of 96 triangles wrong%s",
              wrong,
              text.c_str());
    };
    const auto multi = picture([&](VkCommandBuffer cmd)
    { vkCmdDrawIndexedIndirect(cmd, commandBuffer.buffer, 0, draws, sizeof(Command)); });
    judge("vkCmdDrawIndexedIndirect of 5", multi, 0, draws);

    std::string    text;
    const uint32_t shifted = wrongTiles(multi, 0, draws, 1, text);
    fault("builtins: one instance off", shifted > 0, "%u of 96 triangles", shifted);

    if (base.has("drawIndirectCount"))
    {
        judge("vkCmdDrawIndexedIndirectCount of up to 8, the buffer says 5",
              picture(
                  [&](VkCommandBuffer cmd)
        {
            vkCmdDrawIndexedIndirectCount(cmd, commandBuffer.buffer, 0, countBuffer.buffer, 0, draws + 3, sizeof(Command));
        }),
              0,
              draws);
    }

    // A draw of its own begins at gl_DrawID 0 again. (The shader finds its indices by gl_DrawID, so command 0 here.)
    judge("vkCmdDrawIndexed",
          picture([&](VkCommandBuffer cmd)
    { vkCmdDrawIndexed(cmd, 6, instances[0], 0, vertexOffset[0], firstInstance[0]); }),
          0,
          1);
}


////////////////////////////////////////////////////////////
// attributes

void testAttributes(const Kit& kit)
{
    Base& base = kit.base;

    struct Vertex
    {
        float   position[3];
        float   one;
        uint8_t bytes[4];
    };

    std::array<Vertex, 6> vertices{};

    for (size_t i = 0; i < vertices.size(); ++i)
    {
        constexpr uint32_t order[6] = {0, 1, 2, 0, 2, 3};
        const Push         whole    = quad(-1.f, -1.f, 1.f, 1.f);
        const auto&        corner   = whole.corners[order[i]];
        vertices[i]                 = {{corner[0], corner[1], corner[2]}, 9.f, {1, 128, 200, 255}};
    }

    const std::array<float, 4>  unset{0.f, 0.f, 0.f, 1.f};
    const std::array<float, 24> others{3.f, 4.f, 5.f, 6.f, 3.f, 4.f, 5.f, 6.f, 3.f, 4.f, 5.f, 6.f,
                                       3.f, 4.f, 5.f, 6.f, 3.f, 4.f, 5.f, 6.f, 3.f, 4.f, 5.f, 6.f};
    const Buffer                vertexBuffer = base.makeBuffer(sizeof(vertices), VK_BUFFER_USAGE_VERTEX_BUFFER_BIT);
    const Buffer unsetBuffer = base.makeBuffer(sizeof(unset), VK_BUFFER_USAGE_VERTEX_BUFFER_BIT); // 16 bytes, no more
    const Buffer realBuffer  = base.makeBuffer(sizeof(others), VK_BUFFER_USAGE_VERTEX_BUFFER_BIT);
    base.write(vertexBuffer, vertices.data(), sizeof(vertices));
    base.write(unsetBuffer, unset.data(), sizeof(unset));
    base.write(realBuffer, others.data(), sizeof(others));

    const VkFormat                                       format = VK_FORMAT_R32G32B32A32_SFLOAT;
    const std::vector<VkVertexInputAttributeDescription> attributes{{0, 0, VK_FORMAT_R32G32B32_SFLOAT, 0},
                                                                    {1, 1, VK_FORMAT_R32G32B32A32_SFLOAT, 0},
                                                                    {2, 0, VK_FORMAT_R32_SFLOAT, 12},
                                                                    {3, 0, VK_FORMAT_R8G8B8A8_UINT, 16}};

    struct Way
    {
        const char*       name;
        uint32_t          stride;
        VkVertexInputRate rate;
        bool              dynamic;
        VkBuffer          buffer;
    };

    const std::array<Image, 3> targets{kit.target(format), kit.target(format), kit.target(format)};

    const auto look = [&](const Way& way)
    {
        GraphicsDesc                                       desc{.layout  = kit.pushes,
                                                                .vert    = "probe_rules_attributes.vert",
                                                                .frag    = "probe_rules_attributes.frag",
                                                                .colours = {format, format, format}};
        const std::vector<VkVertexInputBindingDescription> bindings{{0, sizeof(Vertex), VK_VERTEX_INPUT_RATE_VERTEX},
                                                                    {1, way.stride, way.rate}};

        if (way.dynamic)
        {
            desc.dynamic = {VK_DYNAMIC_STATE_VERTEX_INPUT_EXT};
        }
        else
        {
            desc.vertexBindings   = bindings;
            desc.vertexAttributes = attributes;
        }

        const VkPipeline pipeline = base.makeGraphics(desc);

        base.run([&](VkCommandBuffer cmd)
        {
            const VkBuffer      buffers[] = {vertexBuffer.buffer, way.buffer};
            const VkDeviceSize  from[]    = {0, 0};
            std::vector<Target> list;

            for (const Image& target : targets)
            {
                base.barrier(cmd, target, use::nothing, use::colour);
                list.push_back({.view = target.view, .clear = {{{-1.f, -1.f, -1.f, -1.f}}}});
            }

            base.beginRendering(cmd, area, list);
            vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, pipeline);

            if (way.dynamic)
            {
                std::vector<VkVertexInputBindingDescription2EXT>   b;
                std::vector<VkVertexInputAttributeDescription2EXT> a;

                for (const VkVertexInputBindingDescription& binding : bindings)
                {
                    b.push_back({.sType     = VK_STRUCTURE_TYPE_VERTEX_INPUT_BINDING_DESCRIPTION_2_EXT,
                                 .binding   = binding.binding,
                                 .stride    = binding.stride,
                                 .inputRate = binding.inputRate,
                                 .divisor   = 1});
                }

                for (const VkVertexInputAttributeDescription& attribute : attributes)
                {
                    a.push_back({.sType    = VK_STRUCTURE_TYPE_VERTEX_INPUT_ATTRIBUTE_DESCRIPTION_2_EXT,
                                 .location = attribute.location,
                                 .binding  = attribute.binding,
                                 .format   = attribute.format,
                                 .offset   = attribute.offset});
                }

                vkCmdSetVertexInputEXT(cmd, static_cast<uint32_t>(b.size()), b.data(), static_cast<uint32_t>(a.size()), a.data());
            }

            vkCmdBindVertexBuffers(cmd, 0, 2, buffers, from);
            vkCmdDraw(cmd, 6, 1, 0, 0);
            base.endRendering(cmd);
        });

        return base.readImage(targets[0], use::colour);
    };
    const auto wanted = [&](uint32_t, uint32_t) { return Colour{0.f, 0.f, 0.f, 1.f}; };

    checkPixels("attributes: a buffer of 16 bytes with stride 0 is (0, 0, 0, 1) for all vertices",
                look({"", 0, VK_VERTEX_INPUT_RATE_VERTEX, false, unsetBuffer.buffer}),
                wanted,
                0.f);
    checkPixels("attributes: the same, once an instance",
                look({"", 0, VK_VERTEX_INPUT_RATE_INSTANCE, false, unsetBuffer.buffer}),
                wanted,
                0.f);

    // What formats of fewer than four numbers are filled up with, and bytes read as whole numbers.
    checkPixels("attributes: one float becomes (x, 0, 0, 1)", base.readImage(targets[1], use::colour), [](uint32_t, uint32_t) {
        return Colour{9.f, 0.f, 0.f, 1.f};
    }, 0.f);
    checkPixels("attributes: four bytes as a uvec4", base.readImage(targets[2], use::colour), [](uint32_t, uint32_t) {
        return Colour{1.f, 128.f, 200.f, 255.f};
    }, 0.f);

    if (base.has("vertexInputDynamicState"))
    {
        checkPixels("attributes: stride 0 by dynamic vertex input",
                    look({"", 0, VK_VERTEX_INPUT_RATE_VERTEX, true, unsetBuffer.buffer}),
                    wanted,
                    0.f);
    }
    else
    {
        value("attributes: dynamic vertex input", "not there");
    }

    if (base.has("nullDescriptor"))
    {
        const Pixels pixels = look({"", 16, VK_VERTEX_INPUT_RATE_VERTEX, false, VK_NULL_HANDLE});
        value("attributes: a null buffer reads as", pixels.text(width / 2, height / 2));
        const Colour   middle = pixels.at(width / 2, height / 2);
        const uint32_t same   = pixels.count(middle, 0.f);
        check("attributes: a null buffer reads the same for all vertices, 0 in x, y and z",
              middle[0] == 0.f && middle[1] == 0.f && middle[2] == 0.f && same == width * height,
              "%s in %u of %u pixels",
              pixels.text(width / 2, height / 2).c_str(),
              same,
              width * height);
    }

    faultPixels("attributes: with the array's real content",
                look({"", 16, VK_VERTEX_INPUT_RATE_VERTEX, false, realBuffer.buffer}),
                wanted,
                0.f);

    if (base.validated)
    {
        // An input that nothing feeds: the layer has to say so.
        const ExpectMessages expected{base, "VUID-VkGraphicsPipelineCreateInfo-Input-"};
        (void)base.makeGraphics(
            {.layout           = kit.pushes,
             .vert             = "probe_rules_attributes.vert",
             .frag             = "probe_rules_attributes.frag",
             .vertexBindings   = {{0, sizeof(Vertex), VK_VERTEX_INPUT_RATE_VERTEX}},
             .vertexAttributes = {attributes[0], attributes[2], attributes[3]},
             .colours          = {format, format, format}});
        fault("attributes: a shader input that nothing feeds is reported by the layer",
              expected.count() > 0,
              "%s",
              expected.first().c_str());
    }
}


////////////////////////////////////////////////////////////
// unbound

/// An image of one colour, readable by shaders.
[[nodiscard]] Image plainImage(const Kit& kit, ImageDesc desc, const Colour& colour)
{
    desc.usage |= copyTarget | sampledImage;
    const Image image = kit.base.makeImage(desc);

    kit.base.run([&](VkCommandBuffer cmd)
    {
        const VkClearColorValue value_{.float32 = {colour[0], colour[1], colour[2], colour[3]}};
        const VkImageSubresourceRange all{VK_IMAGE_ASPECT_COLOR_BIT, 0, VK_REMAINING_MIP_LEVELS, 0, VK_REMAINING_ARRAY_LAYERS};
        kit.base.barrier(cmd, image, use::nothing, use::copyTo);
        vkCmdClearColorImage(cmd, image.image, use::copyTo.layout, &value_, 1, &all);
        kit.base.barrier(cmd, image, use::copyTo, use::sampled);
    });

    return image;
}

/// The vec4 numbers in a buffer that a shader wrote.
[[nodiscard]] std::vector<Colour> resultsOf(Base& base, const Buffer& buffer)
{
    const std::vector<uint8_t> bytes = base.read(buffer);
    std::vector<Colour>        results(bytes.size() / sizeof(Colour));
    std::memcpy(results.data(), bytes.data(), results.size() * sizeof(Colour));
    return results;
}

[[nodiscard]] std::string textOfColour(const Colour& c)
{
    return textOf("(%.4g, %.4g, %.4g, %.4g)",
                  static_cast<double>(c[0]),
                  static_cast<double>(c[1]),
                  static_cast<double>(c[2]),
                  static_cast<double>(c[3]));
}

[[nodiscard]] bool near(const Colour& a, const Colour& b, float tolerance = 0.003f)
{
    return std::abs(a[0] - b[0]) <= tolerance && std::abs(a[1] - b[1]) <= tolerance &&
           std::abs(a[2] - b[2]) <= tolerance && std::abs(a[3] - b[3]) <= tolerance;
}

void testUnbound(const Kit& kit)
{
    Base& base = kit.base;

    constexpr VkDescriptorType         texture = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
    constexpr VkDescriptorType         storage = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER;
    constexpr VkDescriptorBindingFlags holes   = VK_DESCRIPTOR_BINDING_PARTIALLY_BOUND_BIT;
    constexpr VkImageLayout            reading = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;

    const Colour    orange{1.f, 0.4f, 0.2f, 0.6f};
    const Image     image   = plainImage(kit, {.width = 4, .height = 2}, orange);
    const VkSampler sampler = base.makeSampler({.filter = VK_FILTER_NEAREST, .mip = VK_SAMPLER_MIPMAP_MODE_NEAREST});
    const Buffer    out     = base.makeBuffer(8 * sizeof(Colour), VK_BUFFER_USAGE_STORAGE_BUFFER_BIT);
    const Buffer    numbers = base.makeBuffer(4 * sizeof(Colour), VK_BUFFER_USAGE_STORAGE_BUFFER_BIT);

    std::array<Colour, 4> content{};
    content.fill({5.f, 6.f, 7.f, 8.f});
    base.write(numbers, content.data(), sizeof(content));

    const VkDescriptorSetLayout setLayout = base.makeSetLayout(
        {{.binding = 0, .type = texture, .count = 4, .flags = holes},
         {.binding = 1, .type = storage},
         {.binding = 2, .type = storage, .count = 2, .flags = holes},
         {.binding = 3, .type = texture, .flags = holes},
         {.binding = 4, .type = texture, .flags = holes},
         {.binding = 5, .type = texture, .flags = holes},
         {.binding = 6, .type = texture, .flags = holes}});
    const VkPipelineLayout layout   = base.makePipelineLayout({setLayout}, 128);
    const VkPipeline       pipeline = base.makeCompute({.layout = layout, .shader = "probe_rules_unbound.comp"});
    const VkDescriptorSet  set      = base.makeSet(setLayout);
    base.bind(set, 0, texture, image.view, reading, sampler, 3); // places 0 to 2 stay empty
    base.bind(set, 1, storage, out);
    base.bind(set, 2, storage, numbers, 0);

    const auto look = [&](uint32_t place, uint32_t buffer, uint32_t others)
    {
        base.run([&](VkCommandBuffer cmd)
        {
            const uint32_t push[3] = {place, buffer, others};
            vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_COMPUTE, pipeline);
            vkCmdBindDescriptorSets(cmd, VK_PIPELINE_BIND_POINT_COMPUTE, layout, 0, 1, &set, 0, nullptr);
            vkCmdPushConstants(cmd, layout, VK_SHADER_STAGE_ALL, 0, sizeof(push), push);
            vkCmdFillBuffer(cmd, out.buffer, 0, VK_WHOLE_SIZE, 0x42F60000); // 123.0
            base.barrier(cmd, use::copyTo, use::compute);
            vkCmdDispatch(cmd, 1, 1, 1);
        });

        return resultsOf(base, out);
    };
    const std::vector<Colour> full = look(3, 0, 0);
    check("unbound: with 'partially bound' empty places don't matter as long as nobody reads them",
          near(full[0], orange) && near(full[1], {4.f, 2.f, 0.f, 0.f}) && near(full[2], {5.f, 6.f, 7.f, 8.f}),
          "%s, size %s, %s",
          textOfColour(full[0]).c_str(),
          textOfColour(full[1]).c_str(),
          textOfColour(full[2]).c_str());

    if (base.has("nullDescriptor"))
    {
        const VkDescriptorBufferInfo none{.range = VK_WHOLE_SIZE};
        const VkWriteDescriptorSet   noBuffer{.sType           = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,
                                              .dstSet          = set,
                                              .dstBinding      = 2,
                                              .dstArrayElement = 1,
                                              .descriptorCount = 1,
                                              .descriptorType  = storage,
                                              .pBufferInfo     = &none};
        vkUpdateDescriptorSets(base.device, 1, &noBuffer, 0, nullptr);
        base.bind(set, 0, texture, VK_NULL_HANDLE, reading, sampler, 1);
        const VkSampler comparing = base.makeSampler({.compare = VK_COMPARE_OP_GREATER_OR_EQUAL});

        for (const uint32_t binding : {3u, 4u, 5u, 6u})
        {
            base.bind(set, binding, texture, VK_NULL_HANDLE, reading, binding == 6 ? comparing : sampler);
        }

        const std::vector<Colour>   seen = look(1, 1, 1);
        constexpr const char* const names[] =
            {"2D image", "its size", "storage buffer", "its length", "2D array", "3D", "cube", "depth comparison"};
        bool zero = true;

        for (size_t i = 0; i < std::size(names); ++i)
        {
            value(textOf("unbound, a null descriptor: %s", names[i]), textOfColour(seen[i]));
            zero = zero && seen[i][0] == 0.f && seen[i][1] == 0.f && seen[i][2] == 0.f;
        }

        check("unbound: null descriptors read 0 in x, y and z, and sizes are 0", zero);
        // Whether the design needs dummies of its own: GL gives alpha 1 for an empty unit.
        value("unbound, a null 2D image: alpha", static_cast<double>(seen[0][3]));
        fault("unbound: a null descriptor taken for the image", !near(seen[0], orange), "%s", textOfColour(seen[0]).c_str());
    }
    else
    {
        value("unbound: nullDescriptor", "not there");
    }

    if (base.validated)
    {
        // Without 'partially bound' an image that the shader only names has to be there. Recorded, never submitted.
        const VkDescriptorSetLayout strictLayout = base.makeSetLayout({{0, texture}, {1, storage}});
        const VkPipelineLayout      strict       = base.makePipelineLayout({strictLayout}, 4);
        const VkPipeline            named = base.makeCompute({.layout = strict, .shader = "probe_rules_static.comp"});
        const VkDescriptorSet       empty = base.makeSet(strictLayout);
        base.bind(empty, 1, storage, out);

        VkCommandPool                 pool = VK_NULL_HANDLE;
        const VkCommandPoolCreateInfo poolInfo{.sType            = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO,
                                               .queueFamilyIndex = base.queues[0].family};
        PROBE_VK(vkCreateCommandPool(base.device, &poolInfo, nullptr, &pool));
        VkCommandBuffer                   cmd = VK_NULL_HANDLE;
        const VkCommandBufferAllocateInfo info{.sType              = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO,
                                               .commandPool        = pool,
                                               .level              = VK_COMMAND_BUFFER_LEVEL_PRIMARY,
                                               .commandBufferCount = 1};
        PROBE_VK(vkAllocateCommandBuffers(base.device, &info, &cmd));
        const VkCommandBufferBeginInfo beginInfo{.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO};

        const ExpectMessages expected{base, "VUID-vkCmdDispatch"};
        const uint32_t       wanted = 0;
        PROBE_VK(vkBeginCommandBuffer(cmd, &beginInfo));
        vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_COMPUTE, named);
        vkCmdBindDescriptorSets(cmd, VK_PIPELINE_BIND_POINT_COMPUTE, strict, 0, 1, &empty, 0, nullptr);
        vkCmdPushConstants(cmd, strict, VK_SHADER_STAGE_ALL, 0, 4, &wanted);
        vkCmdDispatch(cmd, 1, 1, 1);
        PROBE_VK(vkEndCommandBuffer(cmd));
        vkDestroyCommandPool(base.device, pool, nullptr);
        fault("unbound: an empty image that a uniform keeps the shader from reading is an error all the same",
              expected.count() > 0,
              "%s",
              expected.first().c_str());
    }
}


////////////////////////////////////////////////////////////
// table

/// The design's pipeline layout (DESIGN.md section 4), whole: set 0 the view, 1 the table, 2 pushed with the draw, 128
/// bytes of push constants.
class Table
{
public:
    static constexpr uint32_t places   = 65536;
    static constexpr uint32_t samplers = 64;

    explicit Table(Base& itsBase) : base{itsBase}
    {
        std::vector<Binding> view;
        std::vector<Binding> own;

        for (uint32_t i = 0; i < 8; ++i)
        {
            view.push_back({.binding = i, .type = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER_DYNAMIC});
        }

        for (uint32_t i = 0; i < 7; ++i)
        {
            view.push_back({.binding = 8 + i, .type = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER});
        }

        for (uint32_t i = 0; i < 23; ++i)
        {
            view.push_back({.binding = 16 + i, .type = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER});
        }

        for (uint32_t i = 0; i < 16; ++i)
        {
            own.push_back({.binding = i, .type = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER});
        }

        for (uint32_t i = 0; i < 8; ++i)
        {
            own.push_back({.binding = 16 + i, .type = VK_DESCRIPTOR_TYPE_STORAGE_IMAGE});
        }

        for (uint32_t i = 0; i < 2; ++i)
        {
            own.push_back(
                {.binding = 24 + i, .type = VK_DESCRIPTOR_TYPE_INPUT_ATTACHMENT, .stages = VK_SHADER_STAGE_FRAGMENT_BIT});
        }

        own.push_back({.binding = 31, .type = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER});

        constexpr VkDescriptorBindingFlags open        = VK_DESCRIPTOR_BINDING_UPDATE_AFTER_BIND_BIT |
                                                         VK_DESCRIPTOR_BINDING_PARTIALLY_BOUND_BIT |
                                                         VK_DESCRIPTOR_BINDING_UPDATE_UNUSED_WHILE_PENDING_BIT;
        const VkDescriptorSetLayout        tableLayout = base.makeSetLayout(
            {{.binding = 0, .type = VK_DESCRIPTOR_TYPE_SAMPLED_IMAGE, .count = places, .flags = open},
             {.binding = 1, .type = VK_DESCRIPTOR_TYPE_SAMPLER, .count = samplers, .flags = open}});

        layout = base.makePipelineLayout({base.makeSetLayout(view),
                                          tableLayout,
                                          base.makeSetLayout(own, VK_DESCRIPTOR_SET_LAYOUT_CREATE_PUSH_DESCRIPTOR_BIT)},
                                         128);
        set    = base.makeSet(tableLayout);

        const VkSampler nearest = base.makeSampler({.filter = VK_FILTER_NEAREST, .mip = VK_SAMPLER_MIPMAP_MODE_NEAREST});

        for (const uint32_t i : {0u, 5u, samplers - 1})
        {
            base.bind(set, 1, VK_DESCRIPTOR_TYPE_SAMPLER, VK_NULL_HANDLE, VK_IMAGE_LAYOUT_UNDEFINED, nearest, i);
        }
    }

    void put(uint32_t place, VkImageView view) const
    {
        base.bind(set, 0, VK_DESCRIPTOR_TYPE_SAMPLED_IMAGE, view, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL, VK_NULL_HANDLE, place);
    }

    /// Binds the table, and pushes `buffer` as the draw's own storage buffer 0.
    void bind(VkCommandBuffer cmd, VkPipelineBindPoint point, const Buffer& buffer) const
    {
        const VkDescriptorBufferInfo what{.buffer = buffer.buffer, .range = VK_WHOLE_SIZE};
        const VkWriteDescriptorSet   push{.sType           = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,
                                          .descriptorCount = 1,
                                          .descriptorType  = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER,
                                          .pBufferInfo     = &what};
        vkCmdBindDescriptorSets(cmd, point, layout, 1, 1, &set, 0, nullptr);
        vkCmdPushDescriptorSetKHR(cmd, point, layout, 2, 1, &push);
    }

    VkPipelineLayout layout = VK_NULL_HANDLE;
    VkDescriptorSet  set    = VK_NULL_HANDLE;

private:
    Base& base;
};

/// A table index as the design packs it: the place, and the sampler above 20 bits.
[[nodiscard]] constexpr uint32_t packed(uint32_t place, uint32_t sampler)
{
    return place | sampler << 20;
}

void testKindsOfView(const Kit& kit, const Table& table)
{
    Base& base = kit.base;

    // Every part of each image has a value of its own.
    const auto mark = [](uint32_t part) { return static_cast<uint8_t>(20 * part + 10); };
    const auto made = [&](ImageDesc desc, uint32_t parts)
    {
        desc.width           = 4;
        desc.height          = 4;
        desc.usage           = sampledImage | copyTarget;
        const Image    image = base.makeImage(desc);
        const uint32_t bytes = formatInfo(desc.format).bytes;

        for (uint32_t part = 0; part < parts; ++part)
        {
            std::vector<uint8_t> data(static_cast<size_t>(16) * bytes, mark(part));
            base.writeImage(image,
                            data.data(),
                            data.size(),
                            part == 0 ? use::nothing : use::sampled,
                            use::sampled,
                            {.layer = desc.layers > 1 ? part : 0, .z = desc.depth > 1 ? part : 0});
        }

        return image;
    };
    const Image flat   = made({}, 1);
    const Image layers = made({.layers = 4}, 4);
    const Image cube   = made({.layers = 6, .cube = true}, 6);
    const Image volume = made({.depth = 4}, 4);
    const Image bytes  = made({.format = VK_FORMAT_R8_UINT}, 1);
    const Image shorts = made({.format = VK_FORMAT_R16G16B16A16_SINT}, 1);
    const Image other  = plainImage(kit, {.width = 4, .height = 4}, {0.8f, 0.8f, 0.8f, 0.8f});

    const auto sampled = [&](uint32_t layerCount)
    {
        return base.makeImage(
            {.width   = 4,
             .height  = 4,
             .layers  = layerCount,
             .samples = 4,
             .usage   = sampledImage | copyTarget | colourTarget,
             .array   = layerCount > 1});
    };
    const Image    many        = sampled(1);
    const Image    manyArray   = sampled(2);
    const VkFormat depthFormat = depthStencilFormat(base);
    const Image    depth       = kit.target(depthFormat, {4, 4}, 1, 1, depthTarget | sampledImage | copyTarget);

    base.run([&](VkCommandBuffer cmd)
    {
        for (const Image* image : {&many, &manyArray})
        {
            base.barrier(cmd, *image, use::nothing, use::copyTo);

            for (uint32_t layer = 0; layer < image->desc.layers; ++layer)
            {
                const float                   grey = 0.3f + 0.2f * static_cast<float>(layer + image->desc.layers - 1);
                const VkClearColorValue       colour{.float32 = {grey, grey, grey, grey}};
                const VkImageSubresourceRange one{VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, layer, 1};
                vkCmdClearColorImage(cmd, image->image, use::copyTo.layout, &colour, 1, &one);
            }

            base.barrier(cmd, *image, use::copyTo, use::sampled);
        }

        const VkClearDepthStencilValue deep{0.625f, 77};
        const VkImageSubresourceRange  both{VK_IMAGE_ASPECT_DEPTH_BIT | VK_IMAGE_ASPECT_STENCIL_BIT, 0, 1, 0, 1};
        base.barrier(cmd, depth, use::nothing, use::copyTo);
        vkCmdClearDepthStencilImage(cmd, depth.image, use::copyTo.layout, &deep, 1, &both);
        base.barrier(cmd, depth, use::copyTo, use::sampled);
    });

    const auto unorm = [&](uint32_t part)
    {
        const float one = static_cast<float>(mark(part)) / 255.f;
        return Colour{one, one, one, one};
    };
    const float        ofShort = static_cast<float>(static_cast<int16_t>(mark(0) * 257));
    constexpr uint32_t end     = Table::places - 1;

    struct Entry
    {
        const char* name;
        VkImageView view;
        uint32_t    place;
        Colour      wanted;
    };

    const std::array<Entry, 10> entries{
        {{"texture2D", flat.view, 5, unorm(0)},
         {"texture2DArray", layers.view, 17, unorm(2)},
         {"textureCube", cube.view, 1000, unorm(4)},
         {"texture3D", volume.view, 4097, unorm(3)},
         {"texture2DMS", many.view, 20000, {0.3f, 0.3f, 0.3f, 0.3f}},
         {"texture2DMSArray", manyArray.view, 32768, {0.7f, 0.7f, 0.7f, 0.7f}},
         {"utexture2D", bytes.view, 40000, {10.f, 0.f, 0.f, 1.f}},
         {"itexture2D", shorts.view, 50000, {ofShort, ofShort, ofShort, ofShort}},
         {"a depth aspect", base.makeView(depth, {.aspect = VK_IMAGE_ASPECT_DEPTH_BIT}), end - 1, {0.625f, 0.f, 0.f, 1.f}},
         {"a stencil aspect", base.makeView(depth, {.aspect = VK_IMAGE_ASPECT_STENCIL_BIT}), end, {77.f, 0.f, 0.f, 1.f}}}};

    std::array<uint32_t, 10> at{};

    for (size_t i = 0; i < entries.size(); ++i)
    {
        table.put(entries[i].place, entries[i].view);
        at[i] = i < 6 || i == 8 ? packed(entries[i].place, i % 2 == 0 ? 0 : Table::samplers - 1) : entries[i].place;
    }

    table.put(6, other.view);

    const Buffer     out      = base.makeBuffer(entries.size() * sizeof(Colour), VK_BUFFER_USAGE_STORAGE_BUFFER_BIT);
    const VkPipeline pipeline = base.makeCompute({.layout = table.layout, .shader = "probe_rules_table.comp"});

    const auto look = [&]
    {
        base.run([&](VkCommandBuffer cmd)
        {
            vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_COMPUTE, pipeline);
            table.bind(cmd, VK_PIPELINE_BIND_POINT_COMPUTE, out);
            vkCmdPushConstants(cmd, table.layout, VK_SHADER_STAGE_ALL, 0, sizeof(at), at.data());
            vkCmdDispatch(cmd, 1, 1, 1);
        });

        return resultsOf(base, out);
    };
    const std::vector<Colour> seen = look();

    for (size_t i = 0; i < entries.size(); ++i)
    {
        check(textOf("table: %s at place %u of the one binding", entries[i].name, entries[i].place),
              near(seen[i], entries[i].wanted),
              "%s, wanted %s",
              textOfColour(seen[i]).c_str(),
              textOfColour(entries[i].wanted).c_str());
    }

    at[0] = packed(6, 0);
    fault("table: the neighbour's place", !near(look()[0], entries[0].wanted));
}

/// Writes other places of the table while a dispatch that reads it runs, and one place that a command buffer uses which
/// is recorded already.
void testUpdateAfterBind(const Kit& kit, const Table& table)
{
    Base&            base       = kit.base;
    const Image      dark       = plainImage(kit, {.width = 4, .height = 4}, {0.2f, 0.f, 0.f, 1.f});
    const Image      pale       = plainImage(kit, {.width = 4, .height = 4}, {0.8f, 0.f, 0.f, 1.f});
    const Buffer     counted[2] = {base.makeBuffer(8, VK_BUFFER_USAGE_STORAGE_BUFFER_BIT),
                                   base.makeBuffer(8, VK_BUFFER_USAGE_STORAGE_BUFFER_BIT)};
    const VkPipeline pipeline   = base.makeCompute({.layout = table.layout, .shader = "probe_rules_busy.comp"});

    struct Look
    {
        uint32_t at;
        uint32_t times;
        float    wanted;
    };

    const auto record = [&](VkCommandBuffer cmd, const Buffer& out, const Look& push)
    {
        vkCmdFillBuffer(cmd, out.buffer, 0, VK_WHOLE_SIZE, 0);
        base.barrier(cmd, use::copyTo, use::compute);
        vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_COMPUTE, pipeline);
        table.bind(cmd, VK_PIPELINE_BIND_POINT_COMPUTE, out);
        vkCmdPushConstants(cmd, table.layout, VK_SHADER_STAGE_ALL, 0, sizeof(push), &push);
        vkCmdDispatch(cmd, 1, 1, 1);
    };
    const auto counts = [&](const Buffer& out)
    {
        std::array<uint32_t, 2> numbers{};
        std::memcpy(numbers.data(), base.read(out).data(), sizeof(numbers));
        return numbers;
    };

    constexpr uint32_t used = 100;
    constexpr uint32_t late = 101;
    table.put(used, dark.view);
    table.put(late, dark.view);

    // Long enough: at least 40 ms.
    uint32_t times = 1u << 12;
    double   ms    = 0.0;

    while (ms < 40.0 && times < 1u << 28)
    {
        times *= 2;
        const auto start = std::chrono::steady_clock::now();
        base.run([&](VkCommandBuffer cmd) { record(cmd, counted[0], {used, times, 0.2f}); });
        ms = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - start).count();
    }

    const VkCommandBuffer running = base.begin();
    const VkCommandBuffer later   = base.begin();
    record(running, counted[0], {used, times, 0.2f});
    record(later, counted[1], {late, 64, 0.8f}); // the table is bound here, its place 101 still holds the dark image
    const uint64_t submission = base.submit(running);
    std::this_thread::sleep_for(std::chrono::milliseconds{5}); // (it is running by now)

    table.put(late, pale.view);

    for (uint32_t i = 0; i < 2000; ++i)
    {
        table.put(200 + i, i % 2 == 0 ? pale.view : dark.view);
    }

    uint64_t reached = 0;
    PROBE_VK(vkGetSemaphoreCounterValue(base.device, base.queues[0].timeline, &reached));
    const uint64_t second = base.submit(later);
    base.wait(second);

    const auto first = counts(counted[0]);
    const auto after = counts(counted[1]);
    check("table: 2001 other places written while a dispatch reads one: it never sees anything else",
          reached < submission && first[0] == 0 && first[1] == times * 64,
          "%s, %u of %u looks wrong, %.0f ms long",
          reached < submission ? "still running afterwards" : "VOID: it had ended",
          first[0],
          first[1],
          ms);
    check("table: a place written after the table was bound holds the new image when the commands run",
          after[0] == 0 && after[1] == 64 * 64,
          "%u of %u looks wrong",
          after[0],
          after[1]);

    base.run([&](VkCommandBuffer cmd) { record(cmd, counted[1], {used, 64, 0.8f}); });
    const auto wrong = counts(counted[1]);
    fault("table: the wrong image in a place is counted", wrong[0] == 64 * 64, "%u of %u looks wrong", wrong[0], wrong[1]);
}

/// 4096 tiles of 2x2 pixels, each with one of 256 textures and one of 3 samplers: as many draws of one multi-draw, or
/// as many instances of one draw.
void testMixedIndices(const Kit& kit, const Table& table)
{
    Base&              base   = kit.base;
    constexpr uint32_t across = 64;
    constexpr uint32_t tiles  = across * across;
    constexpr uint32_t kinds  = 256;
    constexpr uint32_t start  = 3000;

    const auto colourOf = [](uint32_t kind)
    {
        return std::array<uint8_t, 4>{static_cast<uint8_t>(kind),
                                      static_cast<uint8_t>(255 - kind),
                                      static_cast<uint8_t>(kind * 37),
                                      255};
    };
    const Image  layers = base.makeImage({.layers = kinds, .usage = sampledImage | copyTarget});
    const Buffer texels = base.makeBuffer(kinds * 4, 0, Mem::staging);

    for (uint32_t kind = 0; kind < kinds; ++kind)
    {
        std::memcpy(static_cast<uint8_t*>(texels.mapped) + kind * 4, colourOf(kind).data(), 4);
        table.put(start + kind, base.makeView(layers, {.baseLayer = kind, .layers = 1}));
    }

    base.run([&](VkCommandBuffer cmd)
    {
        const VkBufferImageCopy all{.imageSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, kinds}, .imageExtent = {1, 1, 1}};
        base.barrier(cmd, layers, use::nothing, use::copyTo);
        vkCmdCopyBufferToImage(cmd, texels.buffer, layers.image, use::copyTo.layout, 1, &all);
        base.barrier(cmd, layers, use::copyTo, use::sampled);
    });

    std::vector<uint32_t>              chosen(tiles);
    std::vector<VkDrawIndirectCommand> commands(tiles, {6, 1, 0, 0});
    constexpr uint32_t                 someSamplers[3] = {0, 5, Table::samplers - 1};

    for (uint32_t i = 0; i < tiles; ++i)
    {
        chosen[i] = packed(start + (i * 2654435761u >> 24), someSamplers[i % 3]);
    }

    const Buffer textures = base.makeBuffer(tiles * 4, VK_BUFFER_USAGE_STORAGE_BUFFER_BIT);
    const Buffer indirect = base.makeBuffer(tiles * sizeof(commands[0]), VK_BUFFER_USAGE_INDIRECT_BUFFER_BIT);
    base.write(textures, chosen.data(), tiles * 4);
    base.write(indirect, commands.data(), tiles * sizeof(commands[0]));

    const Image image = kit.target(VK_FORMAT_R8G8B8A8_UNORM, {across * 2, across * 2});
    const auto  make  = [&](const char* frag)
    {
        return base.makeGraphics(
            {.layout = table.layout, .vert = "probe_rules_tiles.vert", .frag = frag, .colours = {image.desc.format}});
    };
    const VkPipeline plain = make("probe_rules_tiles.frag");
    const VkPipeline mixed = make("probe_rules_tiles.frag.mixed");

    const auto wanted = [&](uint32_t x, uint32_t y)
    {
        const auto texel = colourOf((chosen[y / 2 * across + x / 2] & 0xFFFFF) - start);
        return Colour{static_cast<float>(texel[0]) / 255.f,
                      static_cast<float>(texel[1]) / 255.f,
                      static_cast<float>(texel[2]) / 255.f,
                      1.f};
    };
    const auto picture = [&](VkPipeline pipeline, bool multi)
    {
        return kit.render(image,
                          [&](VkCommandBuffer cmd)
        {
            vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, pipeline);
            table.bind(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, textures);
            vkCmdPushConstants(cmd, table.layout, VK_SHADER_STAGE_ALL, 0, sizeof(across), &across);

            if (multi)
            {
                vkCmdDrawIndirect(cmd, indirect.buffer, 0, tiles, sizeof(commands[0]));
            }
            else
            {
                vkCmdDraw(cmd, 6, tiles, 0, 0);
            }
        });
    };

    check("table: 4096 draws fit one multi-draw",
          base.properties.limits.maxDrawIndirectCount >= tiles,
          "maxDrawIndirectCount %u",
          base.properties.limits.maxDrawIndirectCount);
    checkPixels("table: an index of its own for each of 4096 draws of a multi-draw, plain", picture(plain, true), wanted, 0.002f);
    checkPixels("table: the same with nonuniformEXT", picture(mixed, true), wanted, 0.002f);
    checkPixels("table: an index of its own for each of 4096 instances of one draw, with nonuniformEXT",
                picture(mixed, false),
                wanted,
                0.002f);

    // Without nonuniformEXT this one is not allowed: what the device makes of it.
    const Wrong wrong = compare(picture(plain, false), wanted, 0.002f);
    Line{"value"}
        .add("name", "table: wrong pixels when one draw's instances mix indices without nonuniformEXT")
        .add("value", wrong.count)
        .add("of", wrong.of);
    faultPixels("table: textures one tile off", picture(mixed, true), [&](uint32_t x, uint32_t y) {
        return wanted((x + 2) % (across * 2), y);
    }, 0.002f);
}

void testTable(const Kit& kit)
{
    const Table table{kit.base};
    testKindsOfView(kit, table);
    testUpdateAfterBind(kit, table);
    testMixedIndices(kit, table);
}


////////////////////////////////////////////////////////////
// masks

void testMasks(const Kit& kit)
{
    Base& base = kit.base;

    for (const VkFormat format : depthStencilFormats(base))
    {
        const std::string                   name   = shortName(format);
        const Image                         colour = kit.target(VK_FORMAT_R8G8B8A8_UNORM);
        const Image                         depth  = kit.target(format, area, 1, 1, depthTarget | copySource);
        const VkStencilOpState              clearing{.failOp      = VK_STENCIL_OP_ZERO,
                                                     .passOp      = VK_STENCIL_OP_ZERO,
                                                     .depthFailOp = VK_STENCIL_OP_ZERO,
                                                     .compareOp   = VK_COMPARE_OP_ALWAYS,
                                                     .compareMask = 0xFF};
        VkPipelineColorBlendAttachmentState nothing   = opaque();
        nothing.colorWriteMask                        = 0;
        VkPipelineColorBlendAttachmentState alphaOnly = opaque();
        alphaOnly.colorWriteMask                      = VK_COLOR_COMPONENT_A_BIT;

        GraphicsDesc     desc{.layout       = kit.pushes,
                              .vert         = "probe_rules.vert",
                              .frag         = "probe_rules_colour.frag",
                              .stencilTest  = true,
                              .stencilFront = clearing,
                              .stencilBack  = clearing,
                              .blend        = {nothing},
                              .colours      = {colour.desc.format},
                              .depth        = format,
                              .stencil      = format,
                              .dynamic      = {VK_DYNAMIC_STATE_STENCIL_WRITE_MASK}};
        const VkPipeline bits  = base.makeGraphics(desc);
        desc.stencilTest       = false;
        desc.blend             = {alphaOnly};
        desc.dynamic           = {};
        const VkPipeline alpha = base.makeGraphics(desc);

        constexpr VkClearRect rect{{{20, 10}, {30, 8}}, 0, 1};
        constexpr VkClearRect other{{{4, 30}, {50, 9}}, 0, 1};

        base.run([&](VkCommandBuffer cmd)
        {
            const Target target{.view = depth.view, .clear = {.depthStencil = {0.5f, 0xFF}}};
            base.barrier(cmd, colour, use::nothing, use::colour);
            base.barrier(cmd, depth, use::nothing, use::depth);
            base.beginRendering(cmd,
                                area,
                                {{.view = colour.view, .clear = {{{0.2f, 0.4f, 0.6f, 0.8f}}}}},
                                {.depth = &target, .stencil = &target});

            // Bits 0x7c of the left half, by a draw; alpha alone of the lower half, by a draw.
            vkCmdSetStencilWriteMask(cmd, VK_STENCIL_FACE_FRONT_AND_BACK, 0x7c);
            kit.draw(cmd, bits, quad(-1.f, -1.f, 0.f, 1.f));
            kit.draw(cmd, alpha, quad(-1.f, -1.f, 1.f, 0.f, 0.5f, {0.f, 0.f, 0.f, 0.f}));

            // Rectangles by vkCmdClearAttachments, while a mask, a colour mask and a tiny scissor are set.
            const VkRect2D          tiny{{0, 0}, {1, 1}};
            const VkClearAttachment stencil{VK_IMAGE_ASPECT_STENCIL_BIT, 0, {.depthStencil = {0.f, 0}}};
            const VkClearAttachment paint{VK_IMAGE_ASPECT_COLOR_BIT, 0, {.color = {{1.f, 1.f, 0.f, 0.f}}}};
            const VkClearAttachment far{VK_IMAGE_ASPECT_DEPTH_BIT, 0, {.depthStencil = {0.25f, 0}}};
            vkCmdSetScissor(cmd, 0, 1, &tiny);
            vkCmdClearAttachments(cmd, 1, &stencil, 1, &rect);
            vkCmdClearAttachments(cmd, 1, &paint, 1, &rect);
            vkCmdClearAttachments(cmd, 1, &far, 1, &other);
            base.endRendering(cmd);
        });

        const Pixels stencils = base.readImage(depth, use::depth, {.aspect = VK_IMAGE_ASPECT_STENCIL_BIT});
        const auto   masked   = [&](uint32_t x, uint32_t y)
        {
            return Colour{inside(rect.rect, x, y) ? 0.f : x < width / 2 ? 131.f : 255.f, 0.f, 0.f, 1.f};
        }; // 0xFF & ~0x7c = 131
        checkPixels(textOf("masks, %s: a draw with write mask 0x7c clears these bits alone; vkCmdClearAttachments clears all of "
                           "them in its rectangle, whatever mask and scissor are set",
                           name.c_str()),
                    stencils,
                    masked);
        faultPixels(textOf("masks, %s: the rectangle thought to obey the mask", name.c_str()),
                    stencils,
                    [&](uint32_t x, uint32_t) { return Colour{x < width / 2 ? 131.f : 255.f, 0.f, 0.f, 1.f}; });
        checkPixels(textOf("masks, %s: a draw clears alpha alone; the rectangle all four channels", name.c_str()),
                    base.readImage(colour, use::colour),
                    [&](uint32_t x, uint32_t y)
        {
            return inside(rect.rect, x, y) ? Colour{1.f, 1.f, 0.f, 0.f}
                                           : Colour{0.2f, 0.4f, 0.6f, y < height / 2 ? 0.f : 0.8f};
        });
        checkPixels(textOf("masks, %s: depth cleared in a rectangle, the stencil beside it kept", name.c_str()),
                    base.readImage(depth, use::depth),
                    [&](uint32_t x, uint32_t y)
        { return Colour{inside(other.rect, x, y) ? 0.25f : 0.5f, 0.f, 0.f, 1.f}; });
    }

    // In a pass of two views one rectangle clears both.
    const Image both = kit.target(VK_FORMAT_R8G8B8A8_UNORM, area, 1, 2);
    base.run([&](VkCommandBuffer cmd)
    {
        const VkClearRect       rect{{{20, 10}, {30, 8}}, 0, 1};
        const VkClearAttachment paint{VK_IMAGE_ASPECT_COLOR_BIT, 0, {.color = {{1.f, 1.f, 0.f, 0.f}}}};
        base.barrier(cmd, both, use::nothing, use::colour);
        base.beginRendering(cmd, area, {{.view = both.view}}, {.viewMask = 3});
        vkCmdClearAttachments(cmd, 1, &paint, 1, &rect);
        base.endRendering(cmd);
    });
    const uint32_t left  = base.readImage(both, use::colour, {.layer = 0}).count({1.f, 1.f, 0.f, 0.f});
    const uint32_t right = base.readImage(both, use::colour, {.layer = 1}).count({1.f, 1.f, 0.f, 0.f});
    check("masks: in a pass of two views vkCmdClearAttachments clears the rectangle of both",
          left == 240 && right == 240,
          "%u and %u of 240 pixels",
          left,
          right);
}


////////////////////////////////////////////////////////////
// viewports

void testViewports(const Kit& kit)
{
    Base& base = kit.base;

    if (!base.has("shaderOutputViewportIndex") || !base.has("multiViewport"))
    {
        value("viewports: gl_ViewportIndex from a vertex shader", "not there");
        return;
    }

    constexpr uint32_t   faces = 6;
    constexpr uint32_t   tile  = 32;
    constexpr VkExtent2D size{tile * 4, tile * 2}; // the last two tiles stay empty
    const Image          atlas    = kit.target(VK_FORMAT_D32_SFLOAT, size, 1, 1, depthTarget | copySource);
    const VkPipeline     pipeline = base.makeGraphics(
        {.layout     = kit.pushes,
         .vert       = "probe_rules_viewport.vert",
         .viewports  = faces,
         .depthTest  = true,
         .depthWrite = true,
         .depth      = atlas.desc.format});

    const auto draw = [&](bool scissored)
    {
        base.run([&](VkCommandBuffer cmd)
        {
            std::array<VkViewport, faces> views{};
            std::array<VkRect2D, faces>   scissors{};

            for (uint32_t i = 0; i < faces; ++i)
            {
                const VkRect2D rect{{static_cast<int32_t>(i % 4 * tile), static_cast<int32_t>(i / 4 * tile)}, {tile, tile}};
                views[i] = {static_cast<float>(rect.offset.x), static_cast<float>(rect.offset.y), tile, tile, 0.f, 1.f};
                scissors[i] = scissored ? rect : VkRect2D{{0, 0}, size};
            }

            const Target target{.view = atlas.view};
            base.barrier(cmd, atlas, use::nothing, use::depth);
            base.beginRendering(cmd, size, {}, {.depth = &target});
            vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, pipeline);
            vkCmdSetViewport(cmd, 0, faces, views.data());
            vkCmdSetScissor(cmd, 0, faces, scissors.data());
            vkCmdDraw(cmd, 6, faces, 0, 0);
            base.endRendering(cmd);
        });

        return base.readImage(atlas, use::depth);
    };
    const auto wanted = [&](uint32_t x, uint32_t y)
    {
        const uint32_t i = y / tile * 4 + x / tile;
        return Colour{i < faces ? static_cast<float>(i + 1) / 8.f : 0.f, 0.f, 0.f, 1.f};
    };
    const Pixels pixels = draw(true);
    checkPixels("viewports: gl_ViewportIndex from the vertex shader sends 6 instances of one draw into 6 tiles",
                pixels,
                wanted,
                0.f);
    faultPixels("viewports: one tile off", pixels, [&](uint32_t x, uint32_t y) {
        return wanted((x + tile) % size.width, y);
    }, 0.f);

    // The quads are three times the viewport's size: does the viewport alone keep them in?
    const Wrong leaks = compare(draw(false), wanted, 0.f);
    value("viewports: without a scissor a triangle leaves its viewport",
          leaks.count == 0 ? "never" : textOf("yes, %u pixels", leaks.count));
}


////////////////////////////////////////////////////////////
// timestamps

void testTimestamps(const Kit& kit)
{
    Base&              base    = kit.base;
    constexpr uint32_t queries = 12;
    value("timestamps: a tick", static_cast<double>(base.properties.limits.timestampPeriod), "ns");
    value("timestamps: bits", static_cast<double>(base.queues[0].timestampBits));

    VkQueryPool                 pool = VK_NULL_HANDLE;
    const VkQueryPoolCreateInfo info{.sType      = VK_STRUCTURE_TYPE_QUERY_POOL_CREATE_INFO,
                                     .queryType  = VK_QUERY_TYPE_TIMESTAMP,
                                     .queryCount = queries};
    PROBE_VK(vkCreateQueryPool(base.device, &info, nullptr, &pool));
    base.atExit([&base, pool] { vkDestroyQueryPool(base.device, pool, nullptr); });

    const Image      both     = kit.target(VK_FORMAT_R8G8B8A8_UNORM, area, 1, 2);
    const VkPipeline pipeline = base.makeGraphics(
        {.layout   = kit.pushes,
         .vert     = "probe_rules_view.vert",
         .frag     = "probe_rules_colour.frag",
         .colours  = {both.desc.format},
         .viewMask = 3});

    // Which queries have a time after one timestamp at query 4.
    struct Seen
    {
        std::array<bool, queries>     there{};
        std::array<uint64_t, queries> ticks{};
        [[nodiscard]] std::string     text() const
        {
            std::string list;

            for (uint32_t i = 0; i < queries; ++i)
            {
                if (there[i])
                {
                    list += textOf("%s%u", list.empty() ? "" : ", ", i);
                }
            }

            return list.empty() ? "none" : list;
        }
        [[nodiscard]] bool only(uint32_t from, uint32_t count) const
        {
            bool right = true;

            for (uint32_t i = 0; i < queries; ++i)
            {
                right = right && there[i] == (i >= from && i < from + count);
            }

            return right;
        }
    };

    const auto stamp = [&](uint32_t viewMask, bool insideOfPass)
    {
        vkResetQueryPool(base.device, pool, 0, queries);
        base.run([&](VkCommandBuffer cmd)
        {
            base.barrier(cmd, both, use::nothing, use::colour);

            if (viewMask == 3)
            {
                base.beginRendering(cmd, area, {{.view = both.view}}, {.viewMask = viewMask});
                kit.draw(cmd, pipeline, quad(-1.f, -1.f, 0.f, 1.f));
            }
            else
            {
                base.beginRendering(cmd, area, {{.view = both.view}}, {.viewMask = viewMask});
            }

            if (insideOfPass)
            {
                vkCmdWriteTimestamp2(cmd, VK_PIPELINE_STAGE_2_BOTTOM_OF_PIPE_BIT, pool, 4);
            }

            base.endRendering(cmd);

            if (!insideOfPass)
            {
                vkCmdWriteTimestamp2(cmd, VK_PIPELINE_STAGE_2_BOTTOM_OF_PIPE_BIT, pool, 4);
            }
        });

        std::array<uint64_t, queries * 2> data{};
        const VkResult result = vkGetQueryPoolResults(base.device,
                                                      pool,
                                                      0,
                                                      queries,
                                                      sizeof(data),
                                                      data.data(),
                                                      2 * sizeof(uint64_t),
                                                      VK_QUERY_RESULT_64_BIT | VK_QUERY_RESULT_WITH_AVAILABILITY_BIT);

        if (result != VK_NOT_READY)
        {
            PROBE_VK(result);
        }

        Seen seen;

        for (uint32_t i = 0; i < queries; ++i)
        {
            seen.there[i] = data[i * 2 + 1] != 0;
            seen.ticks[i] = data[i * 2];
        }

        return seen;
    };
    const Seen inBoth  = stamp(3, true);
    const Seen inOne   = stamp(1, true);
    const Seen outside = stamp(3, false);
    check("timestamps: inside a pass of two views one takes two queries",
          inBoth.only(4, 2),
          "query 4 written: %s have a time",
          inBoth.text().c_str());
    check("timestamps: inside a pass of view mask 1 it takes one", inOne.only(4, 1), "%s", inOne.text().c_str());
    check("timestamps: after a pass of two views it takes one", outside.only(4, 1), "%s", outside.text().c_str());
    fault("timestamps: two queries taken for one", !inBoth.only(4, 1), "%s", inBoth.text().c_str());
    value("timestamps: the second of the two queries holds",
          inBoth.ticks[5] == 0
              ? "0"
              : textOf("a time, %lld ticks after the first's",
                       static_cast<long long>(inBoth.ticks[5]) - static_cast<long long>(inBoth.ticks[4])));

    // The two views' pictures, to be sure that it was a pass of two views.
    const Colour white{1.f, 1.f, 1.f, 1.f};
    const Pixels left  = base.readImage(both, use::colour, {.layer = 0});
    const Pixels right = base.readImage(both, use::colour, {.layer = 1});
    check("timestamps: the pass drew both views, each its own",
          left.is(4, 4, white) && !left.is(40, 4, white) && !right.is(4, 4, white) && right.is(40, 4, white));
}


////////////////////////////////////////////////////////////
// rates

void testRates(const Kit& kit)
{
    Base& base = kit.base;

    if (!base.has("attachmentFragmentShadingRate"))
    {
        value("rates: a shading rate image", "not there");
        return;
    }

    const auto ratesOf = reinterpret_cast<PFN_vkGetPhysicalDeviceFragmentShadingRatesKHR>(
        vkGetInstanceProcAddr(base.instance, "vkGetPhysicalDeviceFragmentShadingRatesKHR"));
    const auto setRate = reinterpret_cast<PFN_vkCmdSetFragmentShadingRateKHR>(
        vkGetDeviceProcAddr(base.device, "vkCmdSetFragmentShadingRateKHR"));
    uint32_t count = 0;
    PROBE_VK(ratesOf(base.gpu, &count, nullptr));
    std::vector<VkPhysicalDeviceFragmentShadingRateKHR>
        offered(count, {.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FRAGMENT_SHADING_RATE_KHR});
    PROBE_VK(ratesOf(base.gpu, &count, offered.data()));
    std::string text;
    bool        four = false; // 4x4

    for (const VkPhysicalDeviceFragmentShadingRateKHR& rate : offered)
    {
        text += textOf("%s%ux%u", text.empty() ? "" : " ", rate.fragmentSize.width, rate.fragmentSize.height);
        four = four || (rate.fragmentSize.width == 4 && rate.fragmentSize.height == 4);
    }

    value("rates: offered with one sample", text);

    // The image: columns of 1x1, 2x2, 4x4, and 4x2.
    const VkExtent2D texel = base.shadingRateProperties.maxFragmentShadingRateAttachmentTexelSize;
    const VkExtent2D size{texel.width * 4, texel.height * 2};
    const VkFormat   format = VK_FORMAT_R32G32B32A32_SFLOAT;
    const Image      rates  = base.makeImage(
        {.format = VK_FORMAT_R8_UINT,
         .width  = 4,
         .height = 2,
         .usage  = VK_IMAGE_USAGE_FRAGMENT_SHADING_RATE_ATTACHMENT_BIT_KHR | copyTarget});
    const Image                      first  = kit.target(format, size);
    const Image                      second = kit.target(format, size);
    constexpr Use                    read{VK_PIPELINE_STAGE_2_FRAGMENT_SHADING_RATE_ATTACHMENT_BIT_KHR,
                                          VK_ACCESS_2_FRAGMENT_SHADING_RATE_ATTACHMENT_READ_BIT_KHR,
                                          VK_IMAGE_LAYOUT_FRAGMENT_SHADING_RATE_ATTACHMENT_OPTIMAL_KHR};
    constexpr std::array<uint8_t, 8> numbers{0, 5, 10, 9, 0, 5, 10, 9}; // log2(width) * 4 + log2(height)
    base.writeImage(rates, numbers.data(), numbers.size(), use::nothing, read);

    GraphicsDesc     desc{.layout    = kit.pushes,
                          .vert      = "probe_rules.vert",
                          .frag      = "probe_rules_rows.frag",
                          .constants = {{2, 0}},
                          .colours   = {format, format},
                          .dynamic   = {VK_DYNAMIC_STATE_FRAGMENT_SHADING_RATE_KHR},
                          .flags     = VK_PIPELINE_CREATE_RENDERING_FRAGMENT_SHADING_RATE_ATTACHMENT_BIT_KHR};
    const VkPipeline follows = base.makeGraphics(desc);

    const auto draw = [&](VkPipeline pipeline, VkFragmentShadingRateCombinerOpKHR ofImage)
    {
        base.run([&](VkCommandBuffer cmd)
        {
            const VkRenderingFragmentShadingRateAttachmentInfoKHR
                attachment{.sType       = VK_STRUCTURE_TYPE_RENDERING_FRAGMENT_SHADING_RATE_ATTACHMENT_INFO_KHR,
                           .imageView   = rates.view,
                           .imageLayout = read.layout,
                           .shadingRateAttachmentTexelSize = texel};
            constexpr VkExtent2D                     one{1, 1};
            const VkFragmentShadingRateCombinerOpKHR ops[2] = {VK_FRAGMENT_SHADING_RATE_COMBINER_OP_KEEP_KHR, ofImage};
            base.barrier(cmd, first, use::nothing, use::colour);
            base.barrier(cmd, second, use::nothing, use::colour);
            base.beginRendering(cmd, size, {{.view = first.view}, {.view = second.view}}, {.next = &attachment});
            vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, pipeline);
            setRate(cmd, &one, ops);
            kit.draw(cmd, pipeline, quad(-1.f, -1.f, 1.f, 1.f));
            base.endRendering(cmd);
        });

        return base.readImage(second, use::colour);
    };

    // What gl_FragCoord is in a fragment of w x h pixels: its middle.
    const auto wanted = [&](bool byImage)
    {
        return [texel, byImage, four](uint32_t x, uint32_t y)
        {
            const uint32_t column = byImage ? x / texel.width : 0;
            const uint32_t w      = column == 0 ? 1 : column == 1 || !four ? 2 : 4;
            const uint32_t h      = column == 0 ? 1 : column == 2 && four ? 4 : 2;
            return Colour{static_cast<float>(x / w * w) + static_cast<float>(w) / 2.f,
                          static_cast<float>(y / h * h) + static_cast<float>(h) / 2.f,
                          0.f,
                          0.f};
        };
    };
    const auto places = [](const Pixels& pixels, const auto& want) // (x and y alone: dFdy is another one there)
    {
        Wrong wrong{.of = pixels.width * pixels.height};

        for (uint32_t i = 0; i < wrong.of; ++i)
        {
            const uint32_t x    = i % pixels.width;
            const uint32_t y    = i / pixels.width;
            const Colour   seen = pixels.at(x, y);
            const Colour   must = want(x, y);

            if ((seen[0] != must[0] || seen[1] != must[1]) && wrong.count++ == 0)
            {
                wrong.first = textOf(", the first at (%u, %u): %s, wanted (%g, %g)",
                                     x,
                                     y,
                                     pixels.text(x, y).c_str(),
                                     static_cast<double>(must[0]),
                                     static_cast<double>(must[1]));
            }
        }

        return wrong;
    };
    const Pixels byImage = draw(follows, VK_FRAGMENT_SHADING_RATE_COMBINER_OP_REPLACE_KHR);
    const Wrong  right   = places(byImage, wanted(true));
    const Wrong  none    = places(byImage, wanted(false));
    const Wrong  own     = places(draw(follows, VK_FRAGMENT_SHADING_RATE_COMBINER_OP_KEEP_KHR), wanted(false));
    check(textOf("rates: 0, 5, 10 and 9 in a texel of %ux%u pixels mean 1x1, 2x2, %s and %s",
                 texel.width,
                 texel.height,
                 four ? "4x4" : "2x2 (no 4x4 here)",
                 four ? "4x2" : "2x2"),
          right.count == 0,
          "%s",
          right.text().c_str());
    fault("rates: the image taken for one of 1x1 alone", none.count > 0, "%s", none.text().c_str());
    check("rates: with the second combiner KEEP a pipeline stays at its own 1x1", own.count == 0, "%s", own.text().c_str());

    if (base.validated)
    {
        desc.flags                 = 0;
        const VkPipeline     lacks = base.makeGraphics(desc);
        const ExpectMessages expected{base, "VUID-vkCmdDraw"};
        (void)draw(lacks, VK_FRAGMENT_SHADING_RATE_COMBINER_OP_REPLACE_KHR);
        fault("rates: a pipeline without the rate image's flag is reported by the layer",
              expected.count() > 0,
              "%s",
              expected.first().c_str());
    }
}


////////////////////////////////////////////////////////////
// srgb

void testSrgb(const Kit& kit)
{
    Base& base = kit.base;

    for (const auto& [stored, seenAs] : {std::pair{VK_FORMAT_R8G8B8A8_SRGB, VK_FORMAT_R8G8B8A8_UNORM},
                                         std::pair{VK_FORMAT_B8G8R8A8_SRGB, VK_FORMAT_B8G8R8A8_UNORM}})
    {
        const std::string name  = shortName(stored);
        const Image       image = base.makeImage(
            {.format = stored, .width = width, .height = height, .usage = drawnAndRead, .viewFormats = {seenAs}});
        const VkImageView plain = base.makeView(image, {.format = seenAs});
        const Colour      under{0.6f, 0.2f, 0.4f, 1.f};
        const Colour      over{0.2f, 0.5f, 0.8f, 0.5f};

        // The right half blended over the clear: display values blended as they are, as today.
        const auto draw = [&](VkImageView view, VkFormat format)
        {
            const VkPipeline pipeline = base.makeGraphics(
                {.layout  = kit.pushes,
                 .vert    = "probe_rules.vert",
                 .frag    = "probe_rules_colour.frag",
                 .blend   = {alphaBlend()},
                 .colours = {format}});
            base.run([&](VkCommandBuffer cmd)
            {
                base.barrier(cmd, image, use::nothing, use::colour);
                base.beginRendering(cmd, area, {{.view = view, .clear = {{{under[0], under[1], under[2], under[3]}}}}});
                kit.draw(cmd, pipeline, quad(0.f, -1.f, 1.f, 1.f, 0.5f, over));
                base.endRendering(cmd);
            });

            return base.readImage(image, use::colour); // (Pixels: as stored, not decoded)
        };
        const auto wanted = [&](uint32_t x, uint32_t) { return x < width / 2 ? under : Colour{0.4f, 0.35f, 0.6f, 1.f}; };
        checkPixels(textOf("srgb, %s: drawn, cleared and blended through a UNORM view, the bytes are the shader's values",
                           name.c_str()),
                    draw(plain, seenAs),
                    wanted);

        // Read by the runtime as sRGB: decoded once.
        const VkDescriptorSetLayout setLayout = base.makeSetLayout({{0, VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER}});
        const VkPipelineLayout      layout    = base.makePipelineLayout({setLayout}, 128);
        const Image                 seen      = kit.target(VK_FORMAT_R32G32B32A32_SFLOAT);
        const VkPipeline            look      = base.makeGraphics(
            {.layout = layout, .vert = "probe_rules.vert", .frag = "probe_rules_texture.frag", .colours = {seen.desc.format}});
        const VkSampler sampler = base.makeSampler({.filter = VK_FILTER_NEAREST, .mip = VK_SAMPLER_MIPMAP_MODE_NEAREST});
        base.run([&](VkCommandBuffer cmd) { base.barrier(cmd, image, use::colour, use::sampled); });

        const auto through = [&](VkImageView view)
        {
            const VkDescriptorSet set = base.makeSet(setLayout);
            base.bind(set, 0, VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, view, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL, sampler);
            return kit.render(seen,
                              [&](VkCommandBuffer cmd)
            {
                const Push push = quad(-1.f, -1.f, 1.f, 1.f);
                vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, look);
                vkCmdBindDescriptorSets(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, layout, 0, 1, &set, 0, nullptr);
                vkCmdPushConstants(cmd, layout, VK_SHADER_STAGE_ALL, 0, sizeof(push), &push);
                vkCmdDraw(cmd, 6, 1, 0, 0);
            });
        };
        const auto decoded = [&](uint32_t x, uint32_t y)
        {
            Colour c = wanted(x, y);

            for (size_t i = 0; i < 3; ++i)
            {
                c[i] = c[i] <= 0.04045f ? c[i] / 12.92f : std::pow((c[i] + 0.055f) / 1.055f, 2.4f);
            }

            return c;
        };
        checkPixels(textOf("srgb, %s: sampled through the UNORM view they come back", name.c_str()),
                    through(plain),
                    wanted,
                    0.005f);
        checkPixels(textOf("srgb, %s: sampled through the sRGB view they are decoded", name.c_str()),
                    through(image.view),
                    decoded,
                    0.006f);
        faultPixels(textOf("srgb, %s: drawn through the sRGB view", name.c_str()), draw(image.view, stored), wanted);
    }
}


////////////////////////////////////////////////////////////
// blits

[[nodiscard]] VkFormatFeatureFlags featuresOf(const Base& base, VkFormat format)
{
    VkFormatProperties properties{};
    vkGetPhysicalDeviceFormatProperties(base.gpu, format, &properties);
    return properties.optimalTilingFeatures;
}

/// Columns of red-ish and blue-ish, one texel wide: a linear 2:1 blit gives their mean everywhere.
constexpr Colour columnEven{1.f, 0.25f, 0.5f, 1.f};
constexpr Colour columnOdd{0.f, 0.75f, 0.25f, 1.f};
constexpr Colour lowerHalf{1.f, 0.f, 0.f, 1.f};
constexpr Colour upperHalf{0.f, 0.f, 1.f, 1.f};

/// Fills a colour image of 16x16 by clears: the columns, or two halves of rows.
void paint(const Kit& kit, const Image& image, bool columns)
{
    kit.base.run([&](VkCommandBuffer cmd)
    {
        kit.base.barrier(cmd, image, use::nothing, use::colour);
        kit.base.beginRendering(cmd, {image.desc.width, image.desc.height}, {{.view = image.view}});

        const auto fill = [&](const VkRect2D& rect, const Colour& c)
        {
            const VkClearAttachment clear{VK_IMAGE_ASPECT_COLOR_BIT, 0, {.color = {{c[0], c[1], c[2], c[3]}}}};
            const VkClearRect       where{rect, 0, 1};
            vkCmdClearAttachments(cmd, 1, &clear, 1, &where);
        };

        for (uint32_t i = 0; columns && i < image.desc.width; ++i)
        {
            fill({{static_cast<int32_t>(i), 0}, {1, image.desc.height}}, i % 2 == 0 ? columnEven : columnOdd);
        }

        if (!columns)
        {
            const uint32_t half = image.desc.height / 2;
            fill({{0, 0}, {image.desc.width, half}}, lowerHalf);
            fill({{0, static_cast<int32_t>(half)}, {image.desc.width, half}}, upperHalf);
        }

        kit.base.endRendering(cmd);
    });
}

/// A colour as `format` can hold it.
[[nodiscard]] Colour held(VkFormat format, Colour c)
{
    const bool one = format == VK_FORMAT_R8_UNORM || format == VK_FORMAT_R32_SFLOAT || format == VK_FORMAT_R16_SFLOAT;

    if (one)
    {
        return {c[0], 0.f, 0.f, 1.f};
    }

    if (format == VK_FORMAT_R16G16_SFLOAT)
    {
        return {c[0], c[1], 0.f, 1.f};
    }

    if (format == VK_FORMAT_R8G8B8A8_SRGB || format == VK_FORMAT_B8G8R8A8_SRGB) // (Pixels gives the stored, encoded value)
    {
        for (size_t i = 0; i < 3; ++i)
        {
            c[i] = c[i] <= 0.0031308f ? c[i] * 12.92f : 1.055f * std::pow(c[i], 1.f / 2.4f) - 0.055f;
        }
    }

    return c;
}

void testBlits(const Kit& kit)
{
    Base&              base = kit.base;
    constexpr uint32_t size = 16;

    struct Pair
    {
        VkFormat    from;
        VkFormat    to;
        const char* what;
    };

    // archive/vulkan/MAP_GL_API.md section 11 and DESIGN.md's qvk_scale, qvk_mips.
    constexpr VkFormat rgb10  = VK_FORMAT_A2B10G10R10_UNORM_PACK32;
    constexpr VkFormat rgba8  = VK_FORMAT_R8G8B8A8_UNORM;
    constexpr VkFormat half4  = VK_FORMAT_R16G16B16A16_SFLOAT;
    constexpr VkFormat small3 = VK_FORMAT_B10G11R11_UFLOAT_PACK32;
    const std::array   pairs{Pair{rgba8, rgba8, "canvas mips, the upscaler's edges"},
                             Pair{rgb10, rgb10, "scene copies"},
                             Pair{half4, half4, "a gate picture's mips, the float scene"},
                             Pair{small3, small3, "the environment cube's mips"},
                             Pair{rgb10, rgba8, "the scene into a canvas"},
                             Pair{half4, rgba8, "the float scene into a canvas"},
                             Pair{half4, rgb10, "the float scene into the window's picture"},
                             Pair{rgb10, half4, "the scene into a float target"},
                             Pair{rgba8, rgb10, "a canvas into the scene"},
                             Pair{rgba8, VK_FORMAT_B8G8R8A8_UNORM, "into a window's image"},
                             Pair{rgb10, VK_FORMAT_B8G8R8A8_UNORM, "into a window's image"},
                             Pair{rgba8, VK_FORMAT_R8G8B8A8_SRGB, "into a runtime's image"},
                             Pair{half4, small3, "the scene into bloom"},
                             Pair{small3, rgba8, "bloom into a picture"},
                             Pair{VK_FORMAT_R8_UNORM, VK_FORMAT_R8_UNORM, "masks' mips"},
                             Pair{VK_FORMAT_R32_SFLOAT, VK_FORMAT_R32_SFLOAT, "distances"}};
    std::string        notOffered;

    const auto blit = [&](const Image& from, const Image& to, const VkImageBlit& region, VkFilter filter)
    {
        base.run([&](VkCommandBuffer cmd)
        {
            base.barrier(cmd, from, use::colour, use::copyFrom);
            base.barrier(cmd, to, use::nothing, use::copyTo);
            vkCmdBlitImage(cmd, from.image, use::copyFrom.layout, to.image, use::copyTo.layout, 1, &region, filter);
            base.barrier(cmd, to, use::copyTo, use::colour);
            base.barrier(cmd, from, use::copyFrom, use::colour);
        });

        return base.readImage(to, use::colour);
    };
    constexpr VkImageSubresourceLayers colourLayer{VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1};
    constexpr int32_t                  whole = size;

    for (const Pair& pair : pairs)
    {
        const std::string          name = textOf("blits, %s to %s (%s)",
                                                 shortName(pair.from).c_str(),
                                                 shortName(pair.to).c_str(),
                                                 pair.what);
        const VkFormatFeatureFlags from = featuresOf(base, pair.from);
        const VkFormatFeatureFlags to   = featuresOf(base, pair.to);
        const bool can    = (from & VK_FORMAT_FEATURE_BLIT_SRC_BIT) != 0 && (to & VK_FORMAT_FEATURE_BLIT_DST_BIT) != 0;
        const bool linear = (from & VK_FORMAT_FEATURE_SAMPLED_IMAGE_FILTER_LINEAR_BIT) != 0;

        if (!can)
        {
            value(name, "not offered");
            continue;
        }

        // Turned over, 1:1.
        const Image rows   = kit.target(pair.from, {size, size});
        const Image turned = kit.target(pair.to, {size, size});
        paint(kit, rows, false);
        const Pixels flipped = blit(rows,
                                    turned,
                                    {colourLayer, {{0, whole, 0}, {whole, 0, 1}}, colourLayer, {{0, 0, 0}, {whole, whole, 1}}},
                                    VK_FILTER_NEAREST);
        checkPixels(name + ": turned over", flipped, [&](uint32_t, uint32_t y) {
            return held(pair.to, held(pair.from, y < size / 2 ? upperHalf : lowerHalf));
        }, 0.005f);

        if (!linear)
        {
            value(name + ": halved", "no linear filter");
            continue;
        }

        const Image columns = kit.target(pair.from, {size, size});
        const Image small   = kit.target(pair.to, {size / 2, size / 2});
        paint(kit, columns, true);
        Colour mean{};

        for (size_t i = 0; i < 4; ++i)
        {
            mean[i] = (columnEven[i] + columnOdd[i]) / 2.f;
        }

        checkPixels(name + ": halved with a linear filter",
                    blit(columns,
                         small,
                         {colourLayer, {{0, 0, 0}, {whole, whole, 1}}, colourLayer, {{0, 0, 0}, {whole / 2, whole / 2, 1}}},
                         VK_FILTER_LINEAR),
                    [&](uint32_t, uint32_t) { return held(pair.to, held(pair.from, mean)); },
                    0.01f);
    }

    // The same check on a picture that wasn't turned over.
    {
        const Image rows  = kit.target(rgba8, {size, size});
        const Image other = kit.target(rgba8, {size, size});
        paint(kit, rows, false);
        faultPixels("blits: not turned over",
                    blit(rows,
                         other,
                         {colourLayer, {{0, 0, 0}, {whole, whole, 1}}, colourLayer, {{0, 0, 0}, {whole, whole, 1}}},
                         VK_FILTER_NEAREST),
                    [&](uint32_t, uint32_t y) { return y < size / 2 ? upperHalf : lowerHalf; });
    }

    // Inside one image, regions apart, the second blit reading what the first wrote (vr_upscale.cpp: the last column,
    // then the last row, repeated outwards).
    {
        const Image image = kit.target(rgba8, {size, size});
        paint(kit, image, true);
        base.run([&](VkCommandBuffer cmd)
        {
            constexpr VkImageLayout general = VK_IMAGE_LAYOUT_GENERAL;
            constexpr Use           both{VK_PIPELINE_STAGE_2_ALL_TRANSFER_BIT,
                                         VK_ACCESS_2_TRANSFER_READ_BIT | VK_ACCESS_2_TRANSFER_WRITE_BIT,
                                         general};
            const VkImageBlit column{colourLayer, {{8, 0, 0}, {9, 12, 1}}, colourLayer, {{12, 0, 0}, {16, 12, 1}}};
            const VkImageBlit row{colourLayer, {{0, 11, 0}, {16, 12, 1}}, colourLayer, {{0, 12, 0}, {16, 16, 1}}};
            base.barrier(cmd, image, use::colour, both);
            vkCmdBlitImage(cmd, image.image, general, image.image, general, 1, &column, VK_FILTER_NEAREST);
            base.barrier(cmd, image, both, both);
            vkCmdBlitImage(cmd, image.image, general, image.image, general, 1, &row, VK_FILTER_NEAREST);
            base.barrier(cmd, image, both, use::colour);
        });
        checkPixels("blits: inside one image in the general layout, a barrier between the two",
                    base.readImage(image, use::colour),
                    [](uint32_t x, uint32_t) { return x >= 12 || x % 2 == 0 ? columnEven : columnOdd; });
    }

    // Raw copies: sRGB to UNORM (the eye check), and depth with stencil.
    {
        const Image from = kit.target(VK_FORMAT_R8G8B8A8_SRGB, {size, size});
        const Image to   = kit.target(rgba8, {size, size});
        paint(kit, from, true);
        base.run([&](VkCommandBuffer cmd)
        {
            const VkImageCopy all{colourLayer, {}, colourLayer, {}, {size, size, 1}};
            base.barrier(cmd, from, use::colour, use::copyFrom);
            base.barrier(cmd, to, use::nothing, use::copyTo);
            vkCmdCopyImage(cmd, from.image, use::copyFrom.layout, to.image, use::copyTo.layout, 1, &all);
            base.barrier(cmd, from, use::copyFrom, use::colour);
            base.barrier(cmd, to, use::copyTo, use::colour);
        });
        check("blits: vkCmdCopyImage from sRGB to UNORM keeps the bytes",
              base.readImage(from, use::colour).data == base.readImage(to, use::colour).data);
    }

    for (const VkFormat format : depthStencilFormats(base))
    {
        const std::string name = shortName(format);
        const bool offered = (featuresOf(base, format) & (VK_FORMAT_FEATURE_BLIT_SRC_BIT | VK_FORMAT_FEATURE_BLIT_DST_BIT)) ==
                             (VK_FORMAT_FEATURE_BLIT_SRC_BIT | VK_FORMAT_FEATURE_BLIT_DST_BIT);
        const Image from    = kit.target(format, {size, size}, 1, 1, depthTarget | copySource);
        const Image to      = kit.target(format, {size, size}, 1, 1, copySource | copyTarget | depthTarget);
        const Image smaller = kit.target(format, {size / 2, size / 2}, 1, 1, copySource | copyTarget | depthTarget);
        constexpr VkImageAspectFlags   bothAspects = VK_IMAGE_ASPECT_DEPTH_BIT | VK_IMAGE_ASPECT_STENCIL_BIT;
        const VkImageSubresourceLayers layer{bothAspects, 0, 0, 1};
        base.run([&](VkCommandBuffer cmd)
        {
            const Target            target{.view = from.view, .clear = {.depthStencil = {0.75f, 200}}};
            const VkClearAttachment lower{bothAspects, 0, {.depthStencil = {0.125f, 9}}};
            const VkClearRect       rows{{{0, 0}, {size, size / 2}}, 0, 1};
            const VkImageCopy       all{layer, {}, layer, {}, {size, size, 1}};
            base.barrier(cmd, from, use::nothing, use::depth);
            base.beginRendering(cmd, {size, size}, {}, {.depth = &target, .stencil = &target});
            vkCmdClearAttachments(cmd, 1, &lower, 1, &rows);
            base.endRendering(cmd);
            base.barrier(cmd, from, use::depth, use::copyFrom);
            base.barrier(cmd, to, use::nothing, use::copyTo);
            vkCmdCopyImage(cmd, from.image, use::copyFrom.layout, to.image, use::copyTo.layout, 1, &all);
            base.barrier(cmd, to, use::copyTo, use::copyFrom);

            if (offered)
            {
                const VkImageBlit half{layer, {{0, 0, 0}, {whole, whole, 1}}, layer, {{0, 0, 0}, {whole / 2, whole / 2, 1}}};
                base.barrier(cmd, smaller, use::nothing, use::copyTo);
                vkCmdBlitImage(cmd, from.image, use::copyFrom.layout, smaller.image, use::copyTo.layout, 1, &half, VK_FILTER_NEAREST);
                base.barrier(cmd, smaller, use::copyTo, use::copyFrom);
            }
        });

        const auto judge = [&](const Image& image)
        {
            const uint32_t half   = image.desc.height / 2;
            const Wrong    depths = compare(base.readImage(image, use::copyFrom), [&](uint32_t, uint32_t y) {
                return Colour{y < half ? 0.125f : 0.75f, 0.f, 0.f, 1.f};
            }, 0.0001f);
            const Wrong stencils = compare(base.readImage(image, use::copyFrom, {.aspect = VK_IMAGE_ASPECT_STENCIL_BIT}),
                                           [&](uint32_t, uint32_t y)
            { return Colour{y < half ? 9.f : 200.f, 0.f, 0.f, 1.f}; });
            return std::pair{depths.count + stencils.count, "depth " + depths.text() + "; stencil " + stencils.text()};
        };
        const auto copied = judge(to);
        check(textOf("blits, %s: vkCmdCopyImage takes depth and stencil", name.c_str()),
              copied.first == 0,
              "%s",
              copied.second.c_str());

        if (offered)
        {
            const auto halved = judge(smaller);
            check(textOf("blits, %s: halved by vkCmdBlitImage, nearest", name.c_str()),
                  halved.first == 0,
                  "%s",
                  halved.second.c_str());
        }
        else
        {
            value(textOf("blits, %s: vkCmdBlitImage", name.c_str()), "not offered");
        }
    }
}


////////////////////////////////////////////////////////////
// resolves

void testColourResolves(const Kit& kit, uint32_t samples)
{
    Base&              base = kit.base;
    constexpr uint32_t size = 16;

    for (const VkFormat format :
         {VK_FORMAT_R8G8B8A8_UNORM,
          VK_FORMAT_A2B10G10R10_UNORM_PACK32,
          VK_FORMAT_R16G16B16A16_SFLOAT,
          VK_FORMAT_B10G11R11_UFLOAT_PACK32,
          VK_FORMAT_R8_UNORM})
    {
        const std::string name = textOf("%s, %u samples", shortName(format).c_str(), samples);

        if (!base.canMake(
                {.format = format, .width = size, .height = size, .samples = samples, .usage = colourTarget | copySource}))
        {
            value(textOf("resolves, %s", name.c_str()), "not a target of this device");
            continue;
        }

        const Image      many     = kit.target(format, {size, size}, samples, 1, colourTarget | copySource);
        const Image      one      = kit.target(format, {size, size});
        const Image      placed   = kit.target(format, {size * 2, size * 2});
        const VkPipeline pipeline = base.makeGraphics(
            {.layout  = kit.pushes,
             .vert    = "probe_rules.vert",
             .frag    = "probe_rules_samples.frag",
             .samples = samples,
             .colours = {format}});
        const Colour light{1.f, 0.5f, 0.25f, 1.f};

        base.run([&](VkCommandBuffer cmd)
        {
            Push push = quad(-1.f, -1.f, 1.f, 1.f, 0.5f, light);
            push.more = {samples == 4 ? 5u : 1u, 0, 0, 0}; // half of the samples: 0 and 2 of four, 0 of two
            base.barrier(cmd, many, use::nothing, use::colour);
            base.barrier(cmd, one, use::nothing, use::colour);
            base.beginRendering(cmd,
                                {size, size},
                                {{.view = many.view, .clear = {{{0.f, 0.f, 0.f, 1.f}}}, .resolve = one.view}});
            kit.draw(cmd, pipeline, push);
            base.endRendering(cmd);

            // And by a command, to another place (gl_rmain.c:2241: a tile of the window).
            constexpr VkImageSubresourceLayers layer{VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1};
            const VkImageResolve               part{layer, {4, 0, 0}, layer, {10, 20, 0}, {8, 8, 1}};
            const VkClearColorValue            black{};
            const VkImageSubresourceRange      all{VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 1};
            base.barrier(cmd, many, use::colour, use::copyFrom);
            base.barrier(cmd, placed, use::nothing, use::copyTo);
            vkCmdClearColorImage(cmd, placed.image, use::copyTo.layout, &black, 1, &all);
            base.barrier(cmd, placed, use::copyTo, use::copyTo);
            vkCmdResolveImage(cmd, many.image, use::copyFrom.layout, placed.image, use::copyTo.layout, 1, &part);
            base.barrier(cmd, placed, use::copyTo, use::colour);
        });

        const Colour mean = held(format, {0.5f, 0.25f, 0.125f, 1.f});
        checkPixels(textOf("resolves, %s: at the end of a pass, their mean", name.c_str()),
                    base.readImage(one, use::colour),
                    [&](uint32_t, uint32_t) { return mean; },
                    0.006f);
        const Pixels corner = base.readImage(placed, use::colour);
        checkPixels(textOf("resolves, %s: vkCmdResolveImage of a part, to another place", name.c_str()),
                    corner,
                    [&](uint32_t x, uint32_t y)
        {
            const bool in = inside({{10, 20}, {8, 8}}, x, y);
            return in ? mean : held(format, {0.f, 0.f, 0.f, format == VK_FORMAT_B10G11R11_UFLOAT_PACK32 ? 1.f : 0.f});
        },
                    0.006f);
        faultPixels(textOf("resolves, %s: one sample taken for the mean", name.c_str()),
                    base.readImage(one, use::colour),
                    [&](uint32_t, uint32_t) { return held(format, light); },
                    0.006f);
    }
}

void testDepthResolves(const Kit& kit, uint32_t samples)
{
    Base& base = kit.base;

    struct Mode
    {
        VkResolveModeFlagBits mode;
        const char*           name;
        float                 depth;
        float                 stencil;
    };

    // Sample by sample.
    constexpr std::array<float, 4>    depths{0.25f, 0.75f, 0.5f, 0.125f};
    constexpr std::array<uint32_t, 4> stencils{9, 3, 77, 200};
    const bool                        two = samples == 2;
    const std::array<Mode, 4>         modes{
        {{VK_RESOLVE_MODE_SAMPLE_ZERO_BIT, "SAMPLE_ZERO", 0.25f, 9.f},
         {VK_RESOLVE_MODE_AVERAGE_BIT, "AVERAGE", two ? 0.5f : 0.40625f, -1.f},
         {VK_RESOLVE_MODE_MIN_BIT, "MIN", two ? 0.25f : 0.125f, 3.f},
         {VK_RESOLVE_MODE_MAX_BIT, "MAX", 0.75f, two ? 9.f : 200.f}}};
    const auto& offered = base.properties12;
    const auto  list    = [&](VkResolveModeFlags bits)
    {
        std::string text;

        for (const Mode& mode : modes)
        {
            text += (bits & mode.mode) != 0 ? (text.empty() ? "" : ", ") + std::string{mode.name} : "";
        }

        return text;
    };

    if (two)
    {
        value("resolves, depth modes", list(offered.supportedDepthResolveModes));
        value("resolves, stencil modes", list(offered.supportedStencilResolveModes));
        value("resolves, depth and stencil may take different modes", offered.independentResolve == VK_TRUE ? "yes" : "no");
        value("resolves, one of the two may be left out", offered.independentResolveNone == VK_TRUE ? "yes" : "no");
    }

    for (const VkFormat format : depthStencilFormats(base))
    {
        const std::string name = textOf("%s, %u samples", shortName(format).c_str(), samples);

        if (!base.canMake({.format = format, .width = width, .height = height, .samples = samples, .usage = depthTarget}))
        {
            value(textOf("resolves, %s", name.c_str()), "not a target of this device");
            continue;
        }

        const Image            many   = kit.target(format, area, samples, 1, depthTarget);
        const Image            colour = kit.target(VK_FORMAT_R8G8B8A8_UNORM, area, samples, 1, colourTarget);
        const Image            one    = kit.target(format, area, 1, 1, depthTarget | copySource);
        const VkStencilOpState mark{.passOp      = VK_STENCIL_OP_REPLACE,
                                    .compareOp   = VK_COMPARE_OP_ALWAYS,
                                    .compareMask = 0xFF,
                                    .writeMask   = 0xFF};
        const VkPipeline       pipeline = base.makeGraphics(
            {.layout       = kit.pushes,
             .vert         = "probe_rules.vert",
             .frag         = "probe_rules_samples.frag",
             .samples      = samples,
             .depthTest    = true,
             .depthWrite   = true,
             .stencilTest  = true,
             .stencilFront = mark,
             .stencilBack  = mark,
             .colours      = {colour.desc.format},
             .depth        = format,
             .stencil      = format,
             .dynamic      = {VK_DYNAMIC_STATE_STENCIL_REFERENCE}});

        // `stencilMode` none: the stencil isn't resolved.
        const auto resolve = [&](VkResolveModeFlagBits depthMode, VkResolveModeFlagBits stencilMode)
        {
            base.run([&](VkCommandBuffer cmd)
            {
                const Target depthPart{.view        = many.view,
                                       .store       = VK_ATTACHMENT_STORE_OP_DONT_CARE,
                                       .resolve     = one.view,
                                       .resolveMode = depthMode};
                const Target stencilPart{.view        = many.view,
                                         .store       = VK_ATTACHMENT_STORE_OP_DONT_CARE,
                                         .resolve     = stencilMode == VK_RESOLVE_MODE_NONE ? VK_NULL_HANDLE : one.view,
                                         .resolveMode = stencilMode};
                base.barrier(cmd, many, use::nothing, use::depth);
                base.barrier(cmd, colour, use::nothing, use::colour);
                base.barrier(cmd, one, use::nothing, use::depth);
                base.beginRendering(cmd,
                                    area,
                                    {{.view = colour.view, .store = VK_ATTACHMENT_STORE_OP_DONT_CARE}},
                                    {.depth = &depthPart, .stencil = &stencilPart});

                for (uint32_t s = 0; s < samples; ++s)
                {
                    Push push = quad(-1.f, -1.f, 1.f, 1.f, depths[s]);
                    push.more = {1u << s, 0, 0, 0};
                    vkCmdSetStencilReference(cmd, VK_STENCIL_FACE_FRONT_AND_BACK, stencils[s]);
                    kit.draw(cmd, pipeline, push);
                }

                base.endRendering(cmd);
            });

            return std::pair{base.readImage(one, use::depth),
                             base.readImage(one, use::depth, {.aspect = VK_IMAGE_ASPECT_STENCIL_BIT})};
        };

        for (const Mode& mode : modes)
        {
            const bool depthCan   = (offered.supportedDepthResolveModes & mode.mode) != 0;
            const bool stencilCan = (offered.supportedStencilResolveModes & mode.mode) != 0;

            if (depthCan && stencilCan)
            {
                const auto  seen    = resolve(mode.mode, mode.mode);
                const Wrong depth   = compare(seen.first, [&](uint32_t, uint32_t) {
                    return Colour{mode.depth, 0.f, 0.f, 1.f};
                }, 0.0001f);
                const Wrong stencil = compare(seen.second, [&](uint32_t, uint32_t) {
                    return Colour{mode.stencil, 0.f, 0.f, 1.f};
                });
                check(textOf("resolves, %s: %s for depth and stencil together", name.c_str(), mode.name),
                      depth.count == 0 && stencil.count == 0,
                      "depth %s; stencil %s",
                      depth.text().c_str(),
                      stencil.text().c_str());

                if (mode.mode == VK_RESOLVE_MODE_SAMPLE_ZERO_BIT)
                {
                    faultPixels(textOf("resolves, %s: sample 0 taken for the nearest", name.c_str()),
                                seen.first,
                                [](uint32_t, uint32_t) { return Colour{0.75f, 0.f, 0.f, 1.f}; },
                                0.0001f);
                }
            }
            else if (depthCan && offered.independentResolveNone == VK_TRUE)
            {
                checkPixels(textOf("resolves, %s: %s for depth alone", name.c_str(), mode.name),
                            resolve(mode.mode, VK_RESOLVE_MODE_NONE).first,
                            [&](uint32_t, uint32_t) { return Colour{mode.depth, 0.f, 0.f, 1.f}; },
                            0.0001f);
            }
        }
    }
}


////////////////////////////////////////////////////////////
// depthread

void testDepthRead(const Kit& kit)
{
    Base&         base = kit.base;
    constexpr Use readOnly{use::depthStages | VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT,
                           VK_ACCESS_2_DEPTH_STENCIL_ATTACHMENT_READ_BIT |
                               VK_ACCESS_2_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT | VK_ACCESS_2_SHADER_SAMPLED_READ_BIT,
                           VK_IMAGE_LAYOUT_DEPTH_READ_ONLY_STENCIL_ATTACHMENT_OPTIMAL};

    for (const VkFormat format : depthStencilFormats(base))
    {
        const std::string name  = shortName(format);
        const Image       depth = kit.target(format, area, 1, 1, depthTarget | copySource | sampledImage);
        const Image       seen  = kit.target(VK_FORMAT_R32G32B32A32_SFLOAT);

        const VkDescriptorSetLayout setLayout = base.makeSetLayout({{0, VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER}});
        const VkPipelineLayout      layout    = base.makePipelineLayout({setLayout}, 128);
        const VkDescriptorSet       set       = base.makeSet(setLayout);
        base.bind(set,
                  0,
                  VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER,
                  base.makeView(depth, {.aspect = VK_IMAGE_ASPECT_DEPTH_BIT}),
                  readOnly.layout,
                  base.makeSampler({.filter = VK_FILTER_NEAREST, .mip = VK_SAMPLER_MIPMAP_MODE_NEAREST}));

        const VkPipeline solid = base.makeGraphics(
            {.layout     = kit.pushes,
             .vert       = "probe_rules.vert",
             .depthTest  = true,
             .depthWrite = true,
             .depth      = format,
             .stencil    = format});
        const VkStencilOpState touch{.passOp      = VK_STENCIL_OP_REPLACE,
                                     .compareOp   = VK_COMPARE_OP_ALWAYS,
                                     .compareMask = 0xFF,
                                     .writeMask   = 0x02,
                                     .reference   = 0x02};
        const VkPipeline       translucent = base.makeGraphics(
            {.layout       = layout,
             .vert         = "probe_rules.vert",
             .frag         = "probe_rules_depthread.frag",
             .depthTest    = true,
             .stencilTest  = true,
             .stencilFront = touch,
             .stencilBack  = touch,
             .colours      = {seen.desc.format},
             .depth        = format,
             .stencil      = format});

        // A near left half, a far right one; then a quad between the two that samples what it is tested against.
        const auto draw = [&](VkAttachmentStoreOp depthStore)
        {
            base.run([&](VkCommandBuffer cmd)
            {
                const Target first{.view = depth.view, .clear = {.depthStencil = {0.f, 0x81}}};
                base.barrier(cmd, depth, use::nothing, use::depth);
                base.beginRendering(cmd, area, {}, {.depth = &first, .stencil = &first});
                kit.draw(cmd, solid, quad(-1.f, -1.f, 0.f, 1.f, 0.75f));
                kit.draw(cmd, solid, quad(0.f, -1.f, 1.f, 1.f, 0.125f));
                base.endRendering(cmd);

                const Target depthPart{.view   = depth.view,
                                       .load   = VK_ATTACHMENT_LOAD_OP_LOAD,
                                       .store  = depthStore,
                                       .layout = readOnly.layout};
                const Target stencilPart{.view = depth.view, .load = VK_ATTACHMENT_LOAD_OP_LOAD, .layout = readOnly.layout};
                base.barrier(cmd, depth, use::depth, readOnly);
                base.barrier(cmd, seen, use::nothing, use::colour);
                base.beginRendering(cmd,
                                    area,
                                    {{.view = seen.view, .clear = {{{-1.f, -1.f, -1.f, -1.f}}}}},
                                    {.depth = &depthPart, .stencil = &stencilPart});
                vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, translucent);
                vkCmdBindDescriptorSets(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, layout, 0, 1, &set, 0, nullptr);

                // Twice: the second draw reads after the first has written the stencil, without a barrier.
                for (const float x0 : {-0.75f, 0.25f})
                {
                    const Push push = quad(x0, -1.f, x0 + 0.5f, 1.f, 0.5f);
                    vkCmdPushConstants(cmd, layout, VK_SHADER_STAGE_ALL, 0, sizeof(push), &push);
                    vkCmdDraw(cmd, 6, 1, 0, 0);
                }

                base.endRendering(cmd);
            });
        };
        const auto passed = [](uint32_t x) { return x >= 40 && x < 56; }; // (the left quad lies behind)
        draw(VK_ATTACHMENT_STORE_OP_NONE);
        checkPixels(textOf("depthread, %s: the pass's own depth sampled while it tests against it", name.c_str()),
                    base.readImage(seen, use::colour),
                    [&](uint32_t x, uint32_t)
        { return passed(x) ? Colour{0.125f, 0.5f, 0.f, 1.f} : Colour{-1.f, -1.f, -1.f, -1.f}; },
                    0.0001f);
        checkPixels(textOf("depthread, %s: the stencil written meanwhile, bit 2 alone", name.c_str()),
                    base.readImage(depth, readOnly, {.aspect = VK_IMAGE_ASPECT_STENCIL_BIT}),
                    [&](uint32_t x, uint32_t) { return Colour{passed(x) ? 131.f : 129.f, 0.f, 0.f, 1.f}; });
        checkPixels(textOf("depthread, %s: the depth is unchanged, with store operation NONE", name.c_str()),
                    base.readImage(depth, readOnly),
                    [](uint32_t x, uint32_t) { return Colour{x < width / 2 ? 0.75f : 0.125f, 0.f, 0.f, 1.f}; },
                    0.0001f);
        faultPixels(textOf("depthread, %s: the quad's own depth taken for the wall's", name.c_str()),
                    base.readImage(seen, use::colour),
                    [&](uint32_t x, uint32_t)
        { return passed(x) ? Colour{0.5f, 0.5f, 0.f, 1.f} : Colour{-1.f, -1.f, -1.f, -1.f}; },
                    0.0001f);

        if (base.validated)
        {
            const ExpectMessages expected{base, "SYNC-HAZARD"};
            draw(VK_ATTACHMENT_STORE_OP_STORE);
            value(textOf("depthread, %s: the layer's word on store operation STORE for the read-only depth", name.c_str()),
                  expected.count() > 0 ? expected.first() : "none");
        }
    }
}


////////////////////////////////////////////////////////////
// prepass

using Matrix = std::array<float, 16>; // by columns

[[nodiscard]] Matrix product(const Matrix& a, const Matrix& b)
{
    Matrix c{};

    for (size_t column = 0; column < 4; ++column)
    {
        for (size_t row = 0; row < 4; ++row)
        {
            for (size_t i = 0; i < 4; ++i)
            {
                c[column * 4 + row] += a[i * 4 + row] * b[column * 4 + i];
            }
        }
    }

    return c;
}

void testPrepass(const Kit& kit)
{
    Base&              base      = kit.base;
    constexpr uint32_t triangles = 700;
    const VkExtent2D   size{256, 192};
    const VkFormat     format = depthStencilFormat(base);
    const Image        colour = kit.target(VK_FORMAT_R8G8B8A8_UNORM, size);
    const Image        depth  = kit.target(format, size, 1, 1, depthTarget);

    // GL_FrustumMatrix without a far plane, times a turned and shifted view.
    const float  c = std::cos(0.7f);
    const float  s = std::sin(0.7f);
    const Matrix projection{1.1f, 0.f, 0.f, 0.f, 0.f, 1.4f, 0.f, 0.f, 0.f, 0.f, 0.f, -1.f, 0.f, 0.f, 0.5f, 0.f};
    const Matrix view{c, 0.f, -s, 0.f, 0.f, 1.f, 0.f, 0.f, s, 0.f, c, 0.f, 0.13f, -0.21f, -6.3f, 1.f};
    const Matrix matrix = product(projection, view);

    GraphicsDesc                        desc{.layout     = kit.pushes,
                                             .vert       = "probe_rules_prepass.vert",
                                             .constants  = {{0, 1}},
                                             .depthTest  = true,
                                             .depthWrite = true,
                                             .colours    = {colour.desc.format},
                                             .depth      = format,
                                             .stencil    = format};
    VkPipelineColorBlendAttachmentState nothing = opaque();
    nothing.colorWriteMask                      = 0;
    desc.blend                                  = {nothing};
    const VkPipeline before                     = base.makeGraphics(desc); // no fragment shader
    desc.vert                                   = "probe_rules_prepass.vert.marks";
    desc.frag                                   = "probe_rules_prepass.frag";
    desc.blend                                  = {};
    const VkPipeline alone                      = base.makeGraphics(desc);
    desc.depthWrite                             = false;
    const VkPipeline after                      = base.makeGraphics(desc);
    desc.vert                                   = "probe_rules_prepass.vert.loose";
    const VkPipeline loose                      = base.makeGraphics(desc);

    // Without the pre-pass each pixel keeps the nearest triangle; with it, the draw that is as near has to pass.
    const auto picture = [&](VkPipeline pre, VkPipeline main, const Matrix& preMatrix)
    {
        base.run([&](VkCommandBuffer cmd)
        {
            const Target target{.view = depth.view, .store = VK_ATTACHMENT_STORE_OP_DONT_CARE};
            base.barrier(cmd, colour, use::nothing, use::colour);
            base.barrier(cmd, depth, use::nothing, use::depth);
            base.beginRendering(cmd, size, {{.view = colour.view}}, {.depth = &target, .stencil = &target});

            for (const auto& [pipeline, m] : {std::pair{pre, &preMatrix}, std::pair{main, &matrix}})
            {
                if (pipeline != VK_NULL_HANDLE)
                {
                    vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, pipeline);
                    vkCmdPushConstants(cmd, kit.pushes, VK_SHADER_STAGE_ALL, 0, sizeof(*m), m->data());
                    vkCmdDraw(cmd, triangles * 3, 1, 0, 0);
                }
            }

            base.endRendering(cmd);
        });

        return base.readImage(colour, use::colour);
    };
    const Pixels   whole   = picture(VK_NULL_HANDLE, alone, matrix);
    const auto     wanted  = [&](uint32_t x, uint32_t y) { return whole.at(x, y); };
    const Wrong    same    = compare(picture(before, after, matrix), wanted, 0.f);
    const uint32_t covered = size.width * size.height - whole.count({});
    check("prepass: with `invariant gl_Position` in both programs GREATER_OR_EQUAL finds every pixel again",
          same.count == 0 && covered > 5000,
          "%s; %u covered",
          same.text().c_str(),
          covered);
    value("prepass: pixels lost when the main program leaves `invariant` out",
          static_cast<double>(compare(picture(before, loose, matrix), wanted, 0.f).count));

    Matrix shifted = matrix;
    shifted[14] *= 1.0001f;
    faultPixels("prepass: a pre-pass that lies a ten-thousandth nearer", picture(before, after, shifted), wanted, 0.f);
}


////////////////////////////////////////////////////////////
// samplers

[[nodiscard]] std::array<uint8_t, 4> cubeTexel(uint32_t face, uint32_t x, uint32_t y)
{
    return {static_cast<uint8_t>(face * 40 + 10), static_cast<uint8_t>(x * 30 + 5), static_cast<uint8_t>(y * 30 + 5), 255};
}

constexpr uint32_t cubeSize = 8;

/// probe_rules_cube.frag's direction for a pixel.
[[nodiscard]] std::array<float, 3> cubeDirection(uint32_t px, uint32_t py)
{
    const auto x = static_cast<int32_t>(px);
    const auto y = static_cast<int32_t>(py);
    return {static_cast<float>(x * 7 % 17 - 8) + 0.3f,
            static_cast<float>(y * 5 % 19 - 9) + 0.2f,
            static_cast<float>((x + y * 3) % 13 - 6) + 0.1f};
}

/// Where the table of OpenGL's specification (Vulkan's has the same rows) puts a direction.
struct CubePlace
{
    uint32_t face;
    float    s; // in texels
    float    t;

    /// Too near to the edge between two texels: rounding decides.
    [[nodiscard]] bool unsure() const
    {
        return std::abs(s - std::round(s)) < 0.05f || std::abs(t - std::round(t)) < 0.05f;
    }

    [[nodiscard]] Colour texel() const
    {
        const auto whole = [](float along) { return std::min(static_cast<uint32_t>(along), cubeSize - 1); };
        const auto c     = cubeTexel(face, whole(s), whole(t));
        return {static_cast<float>(c[0]) / 255.f, static_cast<float>(c[1]) / 255.f, static_cast<float>(c[2]) / 255.f, 1.f};
    }
};

[[nodiscard]] CubePlace cubePlace(uint32_t px, uint32_t py)
{
    const auto  d  = cubeDirection(px, py);
    const float ax = std::abs(d[0]);
    const float ay = std::abs(d[1]);
    const float az = std::abs(d[2]);
    uint32_t    face;
    float       sc;
    float       tc;
    float       ma;

    if (az >= ax && az >= ay)
    {
        face = d[2] >= 0.f ? 4 : 5;
        sc   = d[2] >= 0.f ? d[0] : -d[0];
        tc   = -d[1];
        ma   = az;
    }
    else if (ay >= ax)
    {
        face = d[1] >= 0.f ? 2 : 3;
        sc   = d[0];
        tc   = d[1] >= 0.f ? d[2] : -d[2];
        ma   = ay;
    }
    else
    {
        face = d[0] >= 0.f ? 0 : 1;
        sc   = d[0] >= 0.f ? -d[2] : d[2];
        tc   = -d[1];
        ma   = ax;
    }

    constexpr float half = cubeSize / 2.f;
    return {face, (sc / ma + 1.f) * half, (tc / ma + 1.f) * half};
}

[[nodiscard]] std::vector<uint8_t> cubeFace(uint32_t face)
{
    std::vector<uint8_t> data;

    for (uint32_t i = 0; i < cubeSize * cubeSize; ++i)
    {
        const auto texel = cubeTexel(face, i % cubeSize, i / cubeSize);
        data.insert(data.end(), texel.begin(), texel.end());
    }

    return data;
}

[[nodiscard]] Pixels cubeByVulkan(const Kit& kit)
{
    Base&       base = kit.base;
    const Image cube = base.makeImage(
        {.width = cubeSize, .height = cubeSize, .layers = 6, .usage = sampledImage | copyTarget, .cube = true});

    for (uint32_t face = 0; face < 6; ++face)
    {
        const std::vector<uint8_t> data = cubeFace(face);
        base.writeImage(cube, data.data(), data.size(), face == 0 ? use::nothing : use::sampled, use::sampled, {.layer = face});
    }

    const VkDescriptorSetLayout setLayout = base.makeSetLayout({{0, VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER}});
    const VkPipelineLayout      layout    = base.makePipelineLayout({setLayout}, 128);
    const VkDescriptorSet       set       = base.makeSet(setLayout);
    const Image                 image     = kit.target(VK_FORMAT_R8G8B8A8_UNORM);
    const VkPipeline            pipeline  = base.makeGraphics(
        {.layout = layout, .vert = "probe_rules.vert", .frag = "probe_rules_cube.frag", .colours = {image.desc.format}});
    base.bind(set,
              0,
              VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER,
              cube.view,
              VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL,
              base.makeSampler({.filter  = VK_FILTER_NEAREST,
                                .mip     = VK_SAMPLER_MIPMAP_MODE_NEAREST,
                                .address = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE}));

    return kit.render(image,
                      [&](VkCommandBuffer cmd)
    {
        const Push push = quad(-1.f, -1.f, 1.f, 1.f);
        vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, pipeline);
        vkCmdBindDescriptorSets(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, layout, 0, 1, &set, 0, nullptr);
        vkCmdPushConstants(cmd, layout, VK_SHADER_STAGE_ALL, 0, sizeof(push), &push);
        vkCmdDraw(cmd, 6, 1, 0, 0);
    });
}

void testSamplers(const Kit& kit)
{
    Base& base = kit.base;

    constexpr VkDescriptorType  texture   = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
    const VkDescriptorSetLayout setLayout = base.makeSetLayout(
        {{0, texture}, {1, texture}, {2, VK_DESCRIPTOR_TYPE_STORAGE_BUFFER}});
    const VkPipelineLayout layout   = base.makePipelineLayout({setLayout}, 128);
    const VkPipeline       pipeline = base.makeCompute({.layout = layout, .shader = "probe_rules_samplers.comp"});
    const Buffer           out      = base.makeBuffer(4 * sizeof(Colour), VK_BUFFER_USAGE_STORAGE_BUFFER_BIT);
    const Image            volume   = plainImage(kit, {.width = 4, .height = 4, .depth = 4}, {1.f, 0.4f, 0.2f, 0.6f});

    for (const VkFormat format :
         {VK_FORMAT_D32_SFLOAT, VK_FORMAT_D16_UNORM, VK_FORMAT_D24_UNORM_S8_UINT, VK_FORMAT_D32_SFLOAT_S8_UINT})
    {
        const std::string name = shortName(format);

        if (!canDraw(base, format))
        {
            continue;
        }

        const bool linear = (featuresOf(base, format) & VK_FORMAT_FEATURE_SAMPLED_IMAGE_FILTER_LINEAR_BIT) != 0;

        if (!linear)
        {
            value(textOf("samplers, %s: comparison with a linear filter", name.c_str()), "not offered");
            continue;
        }

        const Image           depth = kit.target(format, {2, 1}, 1, 1, depthTarget | sampledImage);
        const VkDescriptorSet set   = base.makeSet(setLayout);
        base.run([&](VkCommandBuffer cmd)
        {
            const Target            target{.view = depth.view, .clear = {.depthStencil = {0.25f, 0}}};
            const VkClearAttachment near_{VK_IMAGE_ASPECT_DEPTH_BIT, 0, {.depthStencil = {0.75f, 0}}};
            const VkClearRect       right{{{1, 0}, {1, 1}}, 0, 1};
            const bool              stencil = (formatInfo(format).aspects & VK_IMAGE_ASPECT_STENCIL_BIT) != 0;
            base.barrier(cmd, depth, use::nothing, use::depth);
            base.beginRendering(cmd, {2, 1}, {}, {.depth = &target, .stencil = stencil ? &target : nullptr});
            vkCmdClearAttachments(cmd, 1, &near_, 1, &right);
            base.endRendering(cmd);
            base.barrier(cmd, depth, use::depth, use::sampled);
        });
        constexpr VkImageLayout reading = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
        base.bind(set,
                  0,
                  texture,
                  base.makeView(depth, {.aspect = VK_IMAGE_ASPECT_DEPTH_BIT}),
                  reading,
                  base.makeSampler({.mip     = VK_SAMPLER_MIPMAP_MODE_NEAREST,
                                    .address = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE,
                                    .compare = VK_COMPARE_OP_GREATER_OR_EQUAL}));
        base.bind(set, 1, texture, volume.view, reading, base.makeSampler({.address = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_BORDER}));
        base.bind(set, 2, VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, out);
        base.run([&](VkCommandBuffer cmd)
        {
            vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_COMPUTE, pipeline);
            vkCmdBindDescriptorSets(cmd, VK_PIPELINE_BIND_POINT_COMPUTE, layout, 0, 1, &set, 0, nullptr);
            vkCmdDispatch(cmd, 1, 1, 1);
        });
        std::vector<Colour> seen = resultsOf(base, out);

        if (format != VK_FORMAT_D32_SFLOAT && format != VK_FORMAT_D32_SFLOAT_S8_UINT)
        {
            // 0.25 isn't a number of these formats: the texel is a little more or less.
            value(textOf("samplers, %s: a reference of 0.25 compared with a texel written as 0.25", name.c_str()),
                  static_cast<double>(seen[0][3]));
            seen[0][3] = 1.f;
        }

        check(textOf("samplers, %s: GREATER_OR_EQUAL gives 1 where the reference is at least the texel, linear between",
                     name.c_str()),
              near(seen[0], {1.f, 0.f, 0.5f, 1.f}, 0.01f),
              "before, behind, between, equal: %s",
              textOfColour(seen[0]).c_str());
        fault(textOf("samplers, %s: the comparison the other way round", name.c_str()),
              !near(seen[0], {0.f, 1.f, 0.5f, 1.f}, 0.01f));

        if (format == VK_FORMAT_D32_SFLOAT)
        {
            check("samplers: a volume's border is (0, 0, 0, 0), and half of it at the edge",
                  near(seen[1], {1.f, 0.4f, 0.2f, 0.6f}) && near(seen[2], {}) &&
                      near(seen[3], {0.5f, 0.2f, 0.1f, 0.3f}, 0.01f),
                  "inside %s, outside %s, on the edge %s",
                  textOfColour(seen[1]).c_str(),
                  textOfColour(seen[2]).c_str(),
                  textOfColour(seen[3]).c_str());
        }
    }

    const Pixels cube   = cubeByVulkan(kit);
    uint32_t     unsure = 0;

    for (uint32_t i = 0; i < width * height; ++i)
    {
        unsure += cubePlace(i % width, i / width).unsure() ? 1 : 0;
    }

    const auto wanted = [&](bool turned)
    {
        return [&cube, turned](uint32_t x, uint32_t y)
        {
            CubePlace place = cubePlace(x, y);

            if (place.unsure())
            {
                return cube.at(x, y);
            }

            place.t = turned ? static_cast<float>(cubeSize) - place.t : place.t;
            return place.texel();
        };
    };
    const Wrong right = compare(cube, wanted(false));
    check("samplers: a cube map's faces and rows are those of OpenGL's table",
          right.count == 0 && unsure < width * height / 3,
          "%s, %u left out: too near to a texel's edge",
          right.text().c_str(),
          unsure);
    faultPixels("samplers: a cube map with its rows turned over", cube, wanted(true));
}


////////////////////////////////////////////////////////////
// gl
} // namespace

namespace gles // (whose gl... pointers have the names of the header's functions)
{
#if PROBE_HAS_GLES
/// How many numbers differ by more than `tolerance`, and the first of them.
template <typename T, typename At>
[[nodiscard]] Wrong compareRows(const std::vector<T>& gl, const At& vulkan, float tolerance)
{
    Wrong wrong{.of = width * height};

    for (uint32_t i = 0; i < width * height; ++i)
    {
        const auto mine   = vulkan(i % width, i / width);
        bool       differ = false;

        for (size_t c = 0; c < 4; ++c)
        {
            differ = differ || std::abs(static_cast<float>(gl[i * 4 + c]) - static_cast<float>(mine[c])) > tolerance;
        }

        if (differ && wrong.count++ == 0)
        {
            wrong.first = textOf(", the first at (%u, %u): GL (%g, %g, %g, %g), Vulkan (%g, %g, %g, %g)",
                                 i % width,
                                 i / width,
                                 static_cast<double>(gl[i * 4]),
                                 static_cast<double>(gl[i * 4 + 1]),
                                 static_cast<double>(gl[i * 4 + 2]),
                                 static_cast<double>(gl[i * 4 + 3]),
                                 static_cast<double>(mine[0]),
                                 static_cast<double>(mine[1]),
                                 static_cast<double>(mine[2]),
                                 static_cast<double>(mine[3]));
        }
    }

    return wrong;
}

[[nodiscard]] static BiasBits biasByGl(GLenum format, GLenum attachment)
{
    const GLuint depth = texture(format, width, height);
    const GLuint seen  = texture(GL_RGBA32UI, width, height);
    const GLuint draw  = framebuffer({}, depth, attachment);
    const GLuint look  = framebuffer({seen});
    const GLuint solid = program(quadVertex, colourFragment);
    const GLuint peek  = program(quadVertex, depthFragment);
    BiasBits     bits{};

    glViewport(0, 0, width, height);
    glDisable(GL_SCISSOR_TEST);
    glDisable(GL_CULL_FACE);
    glActiveTexture(GL_TEXTURE0);

    for (size_t s = 0; s < slopes.size(); ++s)
    {
        for (size_t o = 0; o < offsets.size(); ++o)
        {
            const Push push = sloped(slopes[s]);
            glBindTexture(GL_TEXTURE_2D, 0);
            glBindFramebuffer(GL_FRAMEBUFFER, draw);
            glEnable(GL_DEPTH_TEST);
            glDepthMask(GL_TRUE);
            glClear(GL_DEPTH_BUFFER_BIT);
            glUseProgram(solid);
            glUniform4fv(0, 4, push.corners[0].data());

            if (o > 0)
            {
                glEnable(GL_POLYGON_OFFSET_FILL);
                glPolygonOffset(offsets[o].factor, offsets[o].units);
            }

            glDrawArrays(GL_TRIANGLES, 0, 6);
            glDisable(GL_POLYGON_OFFSET_FILL);

            const Push whole = quad(-1.f, -1.f, 1.f, 1.f);
            glBindFramebuffer(GL_FRAMEBUFFER, look);
            glDisable(GL_DEPTH_TEST);
            glBindTexture(GL_TEXTURE_2D, depth);
            glUseProgram(peek);
            glUniform4fv(0, 4, whole.corners[0].data());
            glDrawArrays(GL_TRIANGLES, 0, 6);
            const std::vector<uint32_t> read = pixels<uint32_t>(0, width, height);

            for (size_t p = 0; p < biasPixels.size(); ++p)
            {
                const uint32_t raw = read[(biasPixels[p][1] * width + biasPixels[p][0]) * 4];
                bits[s][o][p]      = format == GL_DEPTH24_STENCIL8
                                         ? static_cast<uint32_t>(
                                               std::lround(static_cast<double>(std::bit_cast<float>(raw)) * 16777215.0))
                                         : raw;
            }
        }
    }

    return bits;
}

static void testGl(const Kit& kit)
{
    const Context context;

    if (!context.why.empty())
    {
        value("gl: no reference on this machine", context.why);
        return;
    }

    value("gl: the reference", context.renderer);

    // The quad of drawRows: the same viewport, scissor, winding and culling, and GL's own meaning of all of them.
    {
        const GLuint seen = texture(GL_RGBA32F, width, height);
        (void)framebuffer({seen});
        const float empty[4] = {-1.f, -1.f, -1.f, -1.f};
        const Push  push     = clockwise(quad(-1.f, -1.f, 1.f, 1.f));
        glDisable(GL_DEPTH_TEST);
        glClearBufferfv(GL_COLOR, 0, empty);
        glViewport(rowsView.offset.x, rowsView.offset.y, rowsView.extent.width, rowsView.extent.height);
        glEnable(GL_SCISSOR_TEST);
        glScissor(rowsScissor.offset.x, rowsScissor.offset.y, rowsScissor.extent.width, rowsScissor.extent.height);
        glEnable(GL_CULL_FACE);
        glCullFace(GL_BACK);
        glUseProgram(program(quadVertex, rowsFragment));
        glUniform4fv(0, 4, push.corners[0].data());
        glUniform4f(4, static_cast<float>(rowsView.extent.height), 0.f, 0.f, 0.f);
        glDrawArrays(GL_TRIANGLES, 0, 6);
        glDisable(GL_SCISSOR_TEST);
        glDisable(GL_CULL_FACE);
        const std::vector<float> gl = pixels<float>(0, width, height);

        const RowsPicture vulkan  = drawRows(kit, false, VK_FRONT_FACE_COUNTER_CLOCKWISE, true);
        const RowsPicture flipped = drawRows(kit, true, VK_FRONT_FACE_CLOCKWISE, true);
        const Wrong same  = compareRows(gl, [&](uint32_t x, uint32_t y) { return vulkan.builtIn.at(x, y); }, 0.001f);
        const Wrong other = compareRows(gl, [&](uint32_t x, uint32_t y) { return flipped.builtIn.at(x, y); }, 0.001f);
        check("gl: gl_FragCoord, dFdy, gl_FrontFacing, viewport, scissor and culling, the same rows and values as Vulkan's",
              same.count == 0,
              "%s",
              same.text().c_str());
        fault("gl: against the picture of a negative viewport", other.count > 0, "%s", other.text().c_str());
    }

    // Edges through pixel centres.
    {
        const GLuint seen = texture(GL_RGBA32F, width, height);
        (void)framebuffer({seen});
        const float empty[4] = {};
        const Push  push     = quad(10.5f / 32.f - 1.f, 10.5f / 24.f - 1.f, 22.5f / 32.f - 1.f, 22.5f / 24.f - 1.f);
        glClearBufferfv(GL_COLOR, 0, empty);
        glViewport(0, 0, width, height);
        glUseProgram(program(quadVertex, colourFragment));
        glUniform4fv(0, 4, push.corners[0].data());
        glUniform4f(4, 1.f, 1.f, 1.f, 1.f);
        glDrawArrays(GL_TRIANGLES, 0, 6);
        const std::vector<float> gl      = pixels<float>(0, width, height);
        uint32_t                 low[2]  = {width, height};
        uint32_t                 high[2] = {0, 0};

        for (uint32_t i = 0; i < width * height; ++i)
        {
            if (gl[i * 4] > 0.5f)
            {
                low[0]  = std::min(low[0], i % width);
                low[1]  = std::min(low[1], i / width);
                high[0] = std::max(high[0], i % width);
                high[1] = std::max(high[1], i / width);
            }
        }

        const VkRect2D mine{{static_cast<int32_t>(low[0]), static_cast<int32_t>(low[1])},
                            {high[0] - low[0] + 1, high[1] - low[1] + 1}};
        value("gl: a rectangle from 10.5 to 22.5 both ways covers", textOfEdges(mine));
        value("gl: Vulkan's covers the same", textOfEdges(mine) == textOfEdges(edgeCoverage(kit, false)) ? "yes" : "no");
    }

    // Flat varyings.
    {
        const GLuint flatProgram = program(flatVertex, flatFragment);
        const GLuint seen        = texture(GL_RGBA32UI, width, height);
        (void)framebuffer({seen});
        const auto gl      = flatVertices([&](bool strip)
        {
            const GLuint empty[4] = {};
            glClearBufferuiv(GL_COLOR, 0, empty);
            glUseProgram(flatProgram);
            glUniform4f(4, strip ? 1.f : 0.f, static_cast<float>(flatTriangles), 0.f, 0.f);
            glDrawArrays(strip ? GL_TRIANGLE_STRIP : GL_TRIANGLES, 0, strip ? flatTriangles + 2 : flatTriangles * 3);
            return [read = pixels<uint32_t>(0, width, height)](uint32_t x, uint32_t y)
            {
                const size_t at = (static_cast<size_t>(y) * width + x) * 4;
                return Texel{read[at], read[at + 1], read[at + 2], read[at + 3]};
            };
        });
        const bool canLast = kit.base.has("provokingVertexLast");
        check("gl: a flat varying and gl_PrimitiveID, the same as Vulkan's with the last vertex",
              canLast && gl == flatByVulkan(kit, true),
              "GL's list %s, strip %s",
              textOfVertices(gl[0]).c_str(),
              textOfVertices(gl[1]).c_str());
        fault("gl: against Vulkan's first vertex", gl != flatByVulkan(kit, false));
    }

    // glPolygonOffset.
    for (const auto& [glFormat, attachment, format] :
         {std::tuple{GL_DEPTH24_STENCIL8, GL_DEPTH_STENCIL_ATTACHMENT, VK_FORMAT_D24_UNORM_S8_UINT},
          std::tuple{GL_DEPTH_COMPONENT32F, GL_DEPTH_ATTACHMENT, VK_FORMAT_D32_SFLOAT},
          std::tuple{GL_DEPTH32F_STENCIL8, GL_DEPTH_STENCIL_ATTACHMENT, VK_FORMAT_D32_SFLOAT_S8_UINT}})
    {
        const std::string name    = shortName(format);
        const bool        isFloat = format != VK_FORMAT_D24_UNORM_S8_UINT;
        const BiasBits    gl      = biasByGl(static_cast<GLenum>(glFormat), static_cast<GLenum>(attachment));
        judgeBias("GL", name, gl, isFloat);

        if (!canDraw(kit.base, format))
        {
            continue;
        }

        const BiasBits vulkan = biasByVulkan(kit, format);
        uint32_t       same   = 0;
        uint32_t       all    = 0;
        int64_t        worst  = 0; // between the depths
        int64_t        moved  = 0; // between what the offset adds to each

        for (size_t s = 0; s < slopes.size(); ++s)
        {
            for (size_t o = 0; o < offsets.size(); ++o)
            {
                for (size_t p = 0; p < biasPixels.size(); ++p)
                {
                    const int64_t apart = static_cast<int64_t>(gl[s][o][p]) - static_cast<int64_t>(vulkan[s][o][p]);
                    const int64_t plain = static_cast<int64_t>(gl[s][0][p]) - static_cast<int64_t>(vulkan[s][0][p]);
                    worst               = std::max(worst, std::abs(apart));
                    moved               = std::max(moved, std::abs(apart - plain));
                    same += apart == 0 ? 1 : 0;
                    ++all;
                }
            }
        }

        check(textOf("gl, %s: glPolygonOffset and vkCmdSetDepthBias add the same", name.c_str()),
              moved <= 2,
              "at most %lld steps apart; the depths themselves %u of %u bit for bit, at most %lld steps apart",
              static_cast<long long>(moved),
              same,
              all,
              static_cast<long long>(worst));
        fault(textOf("gl, %s: another number of units", name.c_str()), gl[0][3] != vulkan[0][2]);
    }

    // Cube maps.
    {
        GLuint cube = 0;
        glGenTextures(1, &cube);
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, 0);
        glBindTexture(GL_TEXTURE_CUBE_MAP, cube);

        for (uint32_t face = 0; face < 6; ++face)
        {
            const std::vector<uint8_t> data = cubeFace(face);
            glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X + face,
                         0,
                         GL_RGBA8,
                         cubeSize,
                         cubeSize,
                         0,
                         GL_RGBA,
                         GL_UNSIGNED_BYTE,
                         data.data());
        }

        glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
        const GLuint seen = texture(GL_RGBA32F, width, height);
        glBindTexture(GL_TEXTURE_2D, 0);
        (void)framebuffer({seen});
        const Push push = quad(-1.f, -1.f, 1.f, 1.f);
        glUseProgram(program(quadVertex, cubeFragment));
        glUniform4fv(0, 4, push.corners[0].data());
        glDrawArrays(GL_TRIANGLES, 0, 6);
        const std::vector<float> gl     = pixels<float>(0, width, height);
        const Pixels             vulkan = cubeByVulkan(kit);
        const auto               mine   = [&](uint32_t x, uint32_t y)
        {
            const size_t at = (static_cast<size_t>(y) * width + x) * 4;
            return cubePlace(x, y).unsure() ? Colour{gl[at], gl[at + 1], gl[at + 2], gl[at + 3]} : vulkan.at(x, y);
        };
        const Wrong same = compareRows(gl, mine, 0.002f);
        check("gl: a cube map loaded and looked up, the same texels as Vulkan's", same.count == 0, "%s", same.text().c_str());
    }

    // A disabled array, and a clip distance whose plane is off.
    {
        const GLuint seen = texture(GL_RGBA32F, width, height);
        (void)framebuffer({seen});
        const float empty[4] = {-1.f, -1.f, -1.f, -1.f};
        const Push  push     = quad(-1.f, -1.f, 1.f, 1.f);
        const auto  draw     = [&](GLuint which)
        {
            glClearBufferfv(GL_COLOR, 0, empty);
            glUseProgram(which);
            glUniform4fv(0, 4, push.corners[0].data());
            glDrawArrays(GL_TRIANGLES, 0, 6);
            const std::vector<float> read = pixels<float>(0, width, height);
            const size_t             at   = (height / 2 * width + width / 2) * 4;
            return Colour{read[at], read[at + 1], read[at + 2], read[at + 3]};
        };
        const Colour unset = draw(program(unsetVertex, unsetFragment));
        check("gl: a disabled attribute array reads (0, 0, 0, 1)",
              unset == Colour{0.f, 0.f, 0.f, 1.f},
              "%s",
              textOfColour(unset).c_str());

        if (context.has("GL_EXT_clip_cull_distance"))
        {
            const GLuint clipped = program(clipVertex, colourFragment);
            glUseProgram(clipped);
            glUniform4f(4, 1.f, 1.f, 1.f, 1.f);
            const auto seen = [&](float distance, std::initializer_list<GLenum> planes)
            {
                glUseProgram(clipped);
                glUniform1f(8, distance);

                for (const GLenum plane : planes)
                {
                    glEnable(plane);
                }

                const bool drawn = draw(clipped)[0] == 1.f;

                for (const GLenum plane : planes)
                {
                    glDisable(plane);
                }

                return drawn;
            };
            const auto word = [](bool drawn) { return drawn ? "drawn" : "cut"; };

            // The second distance is 1. First, before any plane was ever on:
            value("gl: a clip distance of -1, no plane on", word(seen(-1.f, {})));
            value("gl: a clip distance of -1, only the other plane on", word(seen(-1.f, {GL_CLIP_DISTANCE1_EXT})));
            const bool kept = seen(1.f, {GL_CLIP_DISTANCE0_EXT});
            const bool cut  = !seen(-1.f, {GL_CLIP_DISTANCE0_EXT});
            check("gl: a clip distance cuts while its plane is on",
                  kept && cut,
                  "distance 1: %s, -1: %s",
                  word(kept),
                  word(!cut));
            value("gl: a clip distance of -1, both planes off again", word(seen(-1.f, {})));
        }
        else
        {
            value("gl: GL_EXT_clip_cull_distance", "not there");
        }
    }

    // Where the samples of a multisampled target lie: Vulkan's standard places, from its first row.
    {
        GLuint many = 0;
        glGenTextures(1, &many);
        glBindTexture(GL_TEXTURE_2D_MULTISAMPLE, many);
        glTexStorage2DMultisample(GL_TEXTURE_2D_MULTISAMPLE, 4, GL_RGBA8, 16, 16, GL_TRUE);
        GLuint frame = 0;
        glGenFramebuffers(1, &frame);
        glBindFramebuffer(GL_FRAMEBUFFER, frame);
        glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D_MULTISAMPLE, many, 0);
        constexpr std::array<std::array<float, 2>, 4> standard{
            {{0.375f, 0.125f}, {0.875f, 0.375f}, {0.125f, 0.625f}, {0.625f, 0.875f}}};
        std::string text;
        bool        same = true;

        for (GLuint i = 0; i < 4; ++i)
        {
            std::array<float, 2> place{};
            glGetMultisamplefv(GL_SAMPLE_POSITION, i, place.data());
            same = same && std::abs(place[0] - standard[i][0]) < 0.01f && std::abs(place[1] - standard[i][1]) < 0.01f;
            text += textOf("%s(%.3f, %.3f)",
                           text.empty() ? "" : " ",
                           static_cast<double>(place[0]),
                           static_cast<double>(place[1]));
        }

        value("gl: 4 samples lie at", text);
        value("gl: these are Vulkan's standard places",
              textOf("%s; the device's own standardSampleLocations: %s",
                     same ? "yes" : "no",
                     kit.base.properties.limits.standardSampleLocations == VK_TRUE ? "yes" : "no"));
    }
}
#else
static void testGl(const Kit&)
{
    value("gl: no reference on this machine", "Windows gives a GL context only for a window");
}
#endif
} // namespace gles

namespace
{


////////////////////////////////////////////////////////////
// device

void testDevice(const Kit& kit)
{
    Base& base = kit.base;

    // Everything in this probe was drawn by such a device, so this only says what it was.
    std::string window;

    for (const std::string& name : base.extensions)
    {
        window += name.find("swapchain") != std::string::npos || name.find("surface") != std::string::npos ? name + " " : "";
    }

    check("device: made and used without a surface, a swapchain or their extensions",
          // (the layer gives the instance's function also when it isn't enabled, where no loader stands before it)
          window.empty() && vkCreateSwapchainKHR == nullptr && vkQueuePresentKHR == nullptr &&
              (vkDestroySurfaceKHR == nullptr || base.validated),
          "%s",
          window.empty() ? "none enabled" : window.c_str());
    fault("device: a function of an extension that isn't enabled has no pointer; an enabled one's has",
          vkCreateSwapchainKHR == nullptr &&
              (!base.extensions.contains("VK_KHR_push_descriptor") || vkCmdPushDescriptorSetKHR != nullptr));

    // DESIGN.md section 8, "Device".
    std::string missing;

    if (base.device11) // (the design does without it there)
    {
        value("device: gl_ViewportIndex from a vertex shader", base.has("shaderOutputViewportIndex") ? "yes" : "no");
    }

    for (const char* const name :
         {"synchronization2",
          "timelineSemaphore",
          "descriptorBindingSampledImageUpdateAfterBind",
          "descriptorBindingPartiallyBound",
          "descriptorBindingUpdateUnusedWhilePending",
          "shaderSampledImageArrayNonUniformIndexing",
          "runtimeDescriptorArray",
          "multiDrawIndirect",
          "drawIndirectFirstInstance",
          "shaderDrawParameters",
          "multiview",
          "multiViewport",
          "shaderOutputViewportIndex",
          "independentBlend",
          "depthClamp",
          "fillModeNonSolid",
          "sampleRateShading",
          "samplerAnisotropy",
          "shaderClipDistance",
          "alphaToOne",
          "geometryShader",
          "fragmentStoresAndAtomics",
          "vertexPipelineStoresAndAtomics",
          "shaderStorageImageExtendedFormats",
          "scalarBlockLayout",
          "uniformBufferStandardLayout",
          "VK_KHR_push_descriptor",
          "provokingVertexLast"})
    {
        const bool spared = base.device11 && std::string_view{name} == "shaderOutputViewportIndex";
        missing += spared || base.has(name) ? "" : std::string{name} + " ";
    }

    check("device: every feature that DESIGN.md requires",
          missing.empty(),
          "missing: %s",
          missing.empty() ? "none" : missing.c_str());

    VkPhysicalDevicePushDescriptorPropertiesKHR push{
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PUSH_DESCRIPTOR_PROPERTIES_KHR};
    VkPhysicalDeviceProperties2 all{.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PROPERTIES_2, .pNext = &push};
    vkGetPhysicalDeviceProperties2(base.gpu, &all);
    const VkPhysicalDeviceLimits&             limits = base.properties.limits;
    const VkPhysicalDeviceVulkan12Properties& later  = base.properties12;

    struct Need
    {
        const char* name;
        uint64_t    has;
        uint64_t    needs;
    };

    // One pipeline layout: 8 + 1 uniform blocks, 7 + 16 storage buffers, 23 images with samplers, 8 storage images, 2
    // tile inputs, the table's 65536 images and 64 samplers. The table is updated after bind, so the limits for that
    // count it, while the others count what is outside of it.
    const std::array<Need, 23> needs{
        {{"maxBoundDescriptorSets", limits.maxBoundDescriptorSets, 3},
         {"maxPushConstantsSize", limits.maxPushConstantsSize, 128},
         {"maxPushDescriptors", push.maxPushDescriptors, 27},
         {"maxPerStageDescriptorUniformBuffers", limits.maxPerStageDescriptorUniformBuffers, 9},
         {"maxPerStageDescriptorStorageBuffers", limits.maxPerStageDescriptorStorageBuffers, 23},
         {"maxPerStageDescriptorSampledImages", limits.maxPerStageDescriptorSampledImages, 23},
         {"maxPerStageDescriptorSamplers", limits.maxPerStageDescriptorSamplers, 23},
         {"maxPerStageDescriptorStorageImages", limits.maxPerStageDescriptorStorageImages, 8},
         {"maxPerStageResources", limits.maxPerStageResources, 9 + 23 + 23 + 8 + 2 + 4},
         {"maxDescriptorSetUniformBuffersDynamic", limits.maxDescriptorSetUniformBuffersDynamic, 8},
         {"maxDescriptorSetStorageBuffers", limits.maxDescriptorSetStorageBuffers, 23},
         {"maxPerStageDescriptorUpdateAfterBindSampledImages",
          later.maxPerStageDescriptorUpdateAfterBindSampledImages,
          Table::places + 23},
         {"maxPerStageDescriptorUpdateAfterBindSamplers",
          later.maxPerStageDescriptorUpdateAfterBindSamplers,
          Table::samplers + 23},
         {"maxPerStageDescriptorUpdateAfterBindStorageBuffers", later.maxPerStageDescriptorUpdateAfterBindStorageBuffers, 23},
         {"maxPerStageUpdateAfterBindResources",
          later.maxPerStageUpdateAfterBindResources,
          Table::places + 9 + 23 + 23 + 8 + 2 + 4},
         {"maxDescriptorSetUpdateAfterBindSampledImages", later.maxDescriptorSetUpdateAfterBindSampledImages, Table::places + 23},
         {"maxDescriptorSetUpdateAfterBindSamplers", later.maxDescriptorSetUpdateAfterBindSamplers, Table::samplers + 23},
         {"maxViewports", limits.maxViewports, 6},
         {"maxClipDistances", limits.maxClipDistances, 3},
         {"maxDrawIndirectCount", limits.maxDrawIndirectCount, 4096},
         {"maxVertexInputAttributes", limits.maxVertexInputAttributes, 7},
         {"maxColorAttachments", limits.maxColorAttachments, 4},
         {"maxUniformBufferRange", limits.maxUniformBufferRange, 32768}}};
    std::string small;

    for (const Need& need : needs)
    {
        Line{"value"}.add("name", textOf("device: %s", need.name)).add("value", need.has).add("needed", need.needs);
        small += need.has >= need.needs
                     ? ""
                     : textOf("%s %llu, needed %llu; ",
                              need.name,
                              static_cast<unsigned long long>(need.has),
                              static_cast<unsigned long long>(need.needs));
    }

    check("device: every limit that DESIGN.md's descriptor layout needs",
          small.empty(),
          "too small: %s",
          small.empty() ? "none" : small.c_str());
}


////////////////////////////////////////////////////////////
// formats

/// What the game does with a format, in the words of the features that Vulkan lists.
constexpr VkFormatFeatureFlags readBySampler = VK_FORMAT_FEATURE_SAMPLED_IMAGE_BIT;
constexpr VkFormatFeatureFlags smooth        = readBySampler | VK_FORMAT_FEATURE_SAMPLED_IMAGE_FILTER_LINEAR_BIT;
constexpr VkFormatFeatureFlags drawnInto     = VK_FORMAT_FEATURE_COLOR_ATTACHMENT_BIT;
constexpr VkFormatFeatureFlags blended       = drawnInto | VK_FORMAT_FEATURE_COLOR_ATTACHMENT_BLEND_BIT;
constexpr VkFormatFeatureFlags stored        = VK_FORMAT_FEATURE_STORAGE_IMAGE_BIT;
constexpr VkFormatFeatureFlags testedAgainst = VK_FORMAT_FEATURE_DEPTH_STENCIL_ATTACHMENT_BIT;
constexpr VkFormatFeatureFlags scaled        = VK_FORMAT_FEATURE_BLIT_SRC_BIT | VK_FORMAT_FEATURE_BLIT_DST_BIT;

struct FormatUse
{
    VkFormat             format;
    const char*          use;
    VkFormatFeatureFlags needs;
    uint32_t             samples = 1; // drawn into with as many
};

/// archive/vulkan/MAP_GL_API.md 5.1 and 9.
constexpr std::array formatUses{
    FormatUse{VK_FORMAT_R8G8B8A8_UNORM, "textures, canvases, lightmaps; upscaler", smooth | blended | stored | scaled, 4},
    FormatUse{VK_FORMAT_R8G8B8A8_SRGB, "the runtime's images", readBySampler | drawnInto},
    FormatUse{VK_FORMAT_B8G8R8A8_UNORM, "the window's images", readBySampler | blended | VK_FORMAT_FEATURE_BLIT_DST_BIT},
    FormatUse{VK_FORMAT_R8G8_UNORM, "normal maps", smooth},
    FormatUse{VK_FORMAT_A2B10G10R10_UNORM_PACK32,
              "scene and composite colour, dynamic lightmap, decals",
              smooth | blended | scaled,
              4},
    FormatUse{VK_FORMAT_R16G16B16A16_SFLOAT, "float scene, OIT accumulation, histories", smooth | blended | stored | scaled, 4},
    FormatUse{VK_FORMAT_B10G11R11_UFLOAT_PACK32, "bloom, environment cube", smooth | blended | scaled},
    FormatUse{VK_FORMAT_R32G32B32A32_SFLOAT, "motion target, tables", readBySampler | drawnInto | stored, 4},
    FormatUse{VK_FORMAT_R32_SFLOAT, "scene distances", readBySampler | drawnInto},
    FormatUse{VK_FORMAT_R16_SFLOAT, "exposure, masks", smooth | drawnInto},
    FormatUse{VK_FORMAT_R16G16_SFLOAT, "DLSS motion", readBySampler | drawnInto | stored},
    FormatUse{VK_FORMAT_R8_UNORM, "OIT revealage, volumes, wound blood, TAA mask", smooth | blended | stored, 4},
    FormatUse{VK_FORMAT_R8_UINT, "palette table, shading rates", readBySampler | stored},
    FormatUse{VK_FORMAT_R32G32_UINT, "light clusters", readBySampler | stored},
    FormatUse{VK_FORMAT_R32_UINT, "a reading helper", readBySampler | stored},
    FormatUse{VK_FORMAT_R16G16B16A16_SINT, "rain map", readBySampler},
    FormatUse{VK_FORMAT_R32G32B32A32_UINT, "grass bend map", readBySampler},
    FormatUse{VK_FORMAT_D24_UNORM_S8_UINT, "depth on the Quest", readBySampler | testedAgainst, 4},
    FormatUse{VK_FORMAT_D32_SFLOAT_S8_UINT, "depth on the PC", readBySampler | testedAgainst, 4},
    FormatUse{VK_FORMAT_D32_SFLOAT, "shadow atlases, compared with a linear filter", smooth | testedAgainst},
    FormatUse{VK_FORMAT_D16_UNORM, "a smaller shadow atlas", smooth | testedAgainst},
    FormatUse{VK_FORMAT_BC7_UNORM_BLOCK, "compressed textures (PC)", smooth},
    FormatUse{VK_FORMAT_ASTC_4x4_UNORM_BLOCK, "compressed textures (Quest)", smooth}};

struct VertexUse
{
    VkFormat    format;
    const char* use;
};

constexpr std::array vertexUses{VertexUse{VK_FORMAT_R32_SFLOAT, "f1"},
                                VertexUse{VK_FORMAT_R32G32_SFLOAT, "f2"},
                                VertexUse{VK_FORMAT_R32G32B32_SFLOAT, "f3"},
                                VertexUse{VK_FORMAT_R32G32B32A32_SFLOAT, "f4"},
                                VertexUse{VK_FORMAT_R8G8B8A8_UNORM, "n4"},
                                VertexUse{VK_FORMAT_R8G8B8A8_SNORM, "s4"},
                                VertexUse{VK_FORMAT_R8G8B8A8_UINT, "b4"},
                                VertexUse{VK_FORMAT_R16G16B16A16_UINT, "h4"},
                                VertexUse{VK_FORMAT_R32_UINT, "u1"}};

[[nodiscard]] std::string textOfFeatures(VkFormatFeatureFlags features)
{
    std::string text;

    for (const auto& [bit, name] :
         {std::pair{VK_FORMAT_FEATURE_SAMPLED_IMAGE_BIT, "sampled"},
          std::pair{VK_FORMAT_FEATURE_SAMPLED_IMAGE_FILTER_LINEAR_BIT, "linear"},
          std::pair{VK_FORMAT_FEATURE_COLOR_ATTACHMENT_BIT, "target"},
          std::pair{VK_FORMAT_FEATURE_COLOR_ATTACHMENT_BLEND_BIT, "blend"},
          std::pair{VK_FORMAT_FEATURE_DEPTH_STENCIL_ATTACHMENT_BIT, "depth"},
          std::pair{VK_FORMAT_FEATURE_STORAGE_IMAGE_BIT, "storage"},
          std::pair{VK_FORMAT_FEATURE_BLIT_SRC_BIT, "blit-from"},
          std::pair{VK_FORMAT_FEATURE_BLIT_DST_BIT, "blit-to"}})
    {
        text += (features & bit) != 0 ? (text.empty() ? "" : " ") + std::string{name} : "";
    }

    return text.empty() ? "nothing" : text;
}

void testFormats(const Kit& kit)
{
    const Base& base = kit.base;

    for (const FormatUse& entry : formatUses)
    {
        const VkFormatFeatureFlags has     = featuresOf(base, entry.format);
        const VkFormatFeatureFlags missing = entry.needs & ~has;
        const bool                 depth   = (entry.needs & testedAgainst) != 0;
        VkImageFormatProperties    limits{};
        const bool                 isTarget = (has & (depth ? testedAgainst : drawnInto)) != 0;
        const VkResult asked  = !isTarget ? VK_ERROR_FORMAT_NOT_SUPPORTED
                                          : vkGetPhysicalDeviceImageFormatProperties(base.gpu,
                                                                                     entry.format,
                                                                                     VK_IMAGE_TYPE_2D,
                                                                                     VK_IMAGE_TILING_OPTIMAL,
                                                                                     depth ? depthTarget : colourTarget,
                                                                                     0,
                                                                                     &limits);
        const uint32_t counts = asked == VK_SUCCESS ? limits.sampleCounts : 0;
        const bool     enough = entry.samples == 1 || (counts & entry.samples) != 0;
        std::string    samples;

        for (uint32_t count = 1; count <= 64; count *= 2)
        {
            samples += (counts & count) != 0 ? textOf("%s%u", samples.empty() ? "" : " ", count) : "";
        }

        Line{"value"}
            .add("name", textOf("formats, %s", shortName(entry.format).c_str()))
            .add("value", textOfFeatures(has))
            .add("samples", samples.empty() ? "-" : samples)
            .add("use", entry.use)
            .add("missing",
                 missing == 0 && enough ? "nothing"
                                        : (missing != 0 ? textOfFeatures(missing) : "") + (enough ? "" : " 4 samples"));
    }

    std::string lacking;

    for (const VertexUse& entry : vertexUses)
    {
        VkFormatProperties properties{};
        vkGetPhysicalDeviceFormatProperties(base.gpu, entry.format, &properties);
        lacking += (properties.bufferFeatures & VK_FORMAT_FEATURE_VERTEX_BUFFER_BIT) != 0 ? "" : shortName(entry.format) + " ";
    }

    check("formats: every vertex format of qvk_vertex.inc",
          lacking.empty(),
          "missing: %s",
          lacking.empty() ? "none" : lacking.c_str());

    VkFormatProperties scaledShorts{};
    vkGetPhysicalDeviceFormatProperties(base.gpu, VK_FORMAT_R16G16B16A16_USCALED, &scaledShorts);
    value("formats: ushorts read as floats, not normalised (R16G16B16A16_USCALED), as a vertex format",
          (scaledShorts.bufferFeatures & VK_FORMAT_FEATURE_VERTEX_BUFFER_BIT) != 0 ? "yes" : "no");
    value("formats: 24-bit textures (R8G8B8_UNORM)", textOfFeatures(featuresOf(base, VK_FORMAT_R8G8B8_UNORM)));

    // The formats that no device may lack, for the design has nothing to put in their place.
    std::string needed;

    for (const FormatUse& entry : formatUses)
    {
        const bool replaceable = entry.format == VK_FORMAT_D24_UNORM_S8_UINT || entry.format == VK_FORMAT_BC7_UNORM_BLOCK ||
                                 entry.format == VK_FORMAT_ASTC_4x4_UNORM_BLOCK;
        const VkFormatFeatureFlags missing = entry.needs & ~featuresOf(base, entry.format);

        if (!replaceable && missing != 0)
        {
            needed += shortName(entry.format) + " (" + textOfFeatures(missing) + ") ";
        }
    }

    check("formats: all that the game does with them",
          needed.empty(),
          "missing: %s",
          needed.empty() ? "nothing" : needed.c_str());
    fault("formats: a use that no device offers is noticed",
          ((smooth | blended) & ~featuresOf(base, VK_FORMAT_R8G8B8A8_UINT)) != 0,
          "blending and filtering R8G8B8A8_UINT: missing %s",
          textOfFeatures((smooth | blended) & ~featuresOf(base, VK_FORMAT_R8G8B8A8_UINT)).c_str());
}
} // namespace

int main(int argc, char** argv)
{
    // (Shading rates by name: else a device that has both would get the density map, which nothing here uses.)
    Base      base{argc, argv, {.name = "rules", .with = {"nullDescriptor", "attachmentFragmentShadingRate"}}};
    const Kit kit{base};

    struct Section
    {
        const char* name;
        void (*test)(const Kit&);
    };

    const auto resolves = [](const Kit& k)
    {
        for (const uint32_t samples : {2u, 4u})
        {
            testColourResolves(k, samples);
            testDepthResolves(k, samples);
        }
    };

    for (const Section& section :
         {Section{"rows", testRows},
          Section{"depth", testDepth},
          Section{"bias", testBias},
          Section{"clip", testClip},
          Section{"flat", testFlat},
          Section{"builtins", testBuiltins},
          Section{"attributes", testAttributes},
          Section{"unbound", testUnbound},
          Section{"table", testTable},
          Section{"masks", testMasks},
          Section{"viewports", testViewports},
          Section{"timestamps", testTimestamps},
          Section{"rates", testRates},
          Section{"srgb", testSrgb},
          Section{"blits", testBlits},
          Section{"resolves", resolves},
          Section{"depthread", testDepthRead},
          Section{"prepass", testPrepass},
          Section{"samplers", testSamplers},
          Section{"gl", gles::testGl},
          Section{"device", testDevice},
          Section{"formats", testFormats}})
    {
        if (base.section(section.name))
        {
            section.test(kit);
        }
    }

    return base.finish();
}
