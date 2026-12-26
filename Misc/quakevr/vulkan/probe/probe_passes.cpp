// probe_passes.cpp -- what the shape of a render pass costs on a tiler (the Quest 3), beside a desktop card (MAP_FRAME.md
// section 13, DESIGN.md sections 3 and 12). Two eyes of the Quest preset's size, 8-bit colour, D24_S8 (--depth=32:
// D32F_S8), and a scene of 300 opaque draws in 2.25 layers (probe_passes_kit.hpp).
//
// The sections, each a question with its own twin, control and deliberate fault:
//   views      one multiview pass or two passes; VkRenderPass or dynamic rendering; few and many triangles
//   loads      attachments in the tile alone; loads and stores left wrong on purpose
//   breaks     a pass broken in the middle: by nothing, a dispatch, a copy of depth or colour; subpasses instead
//   steps      which kinds of two subpasses stay together in the tiles
//   finish     a last step that reads the drawn colour (and depth): in the tile, or from memory; float scenes
//   soft       blended draws that read the depth behind them: in the tile, or from memory
//   chain      the scene, smoke that reads its depth, and a finish that reads its colour, as DESIGN.md has the Quest's
//              eye: up to three steps, both eyes at once or one after the other, with and without a density map
//   follow     what a pass that reads its own depth does to the next one that does
//   density    a fragment density map: with which kinds of pass it works, and what it saves
//   rate       fragment shading rates instead (needs --with=VK_KHR_fragment_shading_rate on the Quest: a device has one)
//   lrz        what switches off the early depth rejection
//   msaa       2 and 4 samples, resolved in the tile, by the extension that hides them, and through memory
//   record     CPU time of recording 1000 draws, by what changes between them
//   table      textures from one bindless table, from a set a draw, pushed, from an array
//   precision  medium against full precision in a shader like the world's
//
// Beside times: how many fragments were shaded (a pipeline statistics query), how much memory an attachment that should
// stay in the tile has taken, and whether every way of drawing gives the same picture. --work, --grid: steps of
// arithmetic a fragment, squares along a patch's edge. --width, --height: an eye. --eyes=1: lrz in a pass of one view.
// --table-work: arithmetic beside table's textures.

#include "probe_passes_kit.hpp"

#include <cstdio>
#include <map>

#ifdef __linux__
    #include <sched.h>
#endif

using namespace passes;

namespace
{
constexpr uint32_t bothEyes = 0b11;

struct ImageOptions
{
    bool               transient = false; // attached only, in lazily allocated memory
    uint32_t           samples   = 1;
    VkFormat           format    = VK_FORMAT_UNDEFINED; // undefined: the usual one
    VkImageCreateFlags flags     = 0;
    uint32_t           layers    = 2;
    const char*        name      = nullptr;
};

/// What all sections use.
struct Rig
{
    explicit Rig(Base& theBase) :
        base{theBase},
        eye{static_cast<uint32_t>(base.option("width", 1512)), static_cast<uint32_t>(base.option("height", 1584))},
        depthFormat{base.option("depth", 24) == 32 ? VK_FORMAT_D32_SFLOAT_S8_UINT : VK_FORMAT_D24_UNORM_S8_UINT},
        grid{static_cast<uint32_t>(base.option("grid", 8))},
        work{static_cast<uint32_t>(base.option("work", 24))},
        counter{base}
    {
    }

    [[nodiscard]] const Scene& scene(uint32_t squares)
    {
        std::unique_ptr<Scene>& found = scenes[squares];

        if (found == nullptr)
        {
            found = std::make_unique<Scene>(base, squares);
        }

        return *found;
    }

    [[nodiscard]] const Scene& scene()
    {
        return scene(grid);
    }

    [[nodiscard]] Image image(const ImageOptions& options, VkFormat format, VkImageUsageFlags use) const
    {
        const VkImageUsageFlags kept = options.transient ? 0 : sampledImage | copySource | copyTarget;

        return base.makeImage(
            {.format    = options.format == VK_FORMAT_UNDEFINED ? format : options.format,
             .width     = eye.width,
             .height    = eye.height,
             .layers    = options.layers,
             .samples   = options.samples,
             .usage     = use | VK_IMAGE_USAGE_INPUT_ATTACHMENT_BIT | kept,
             .array     = true,
             .transient = options.transient,
             .flags     = options.flags,
             .name      = options.name});
    }

    [[nodiscard]] Image colour(const ImageOptions& options = {}) const
    {
        return image(options, VK_FORMAT_R8G8B8A8_UNORM, colourTarget);
    }

    [[nodiscard]] Image depth(const ImageOptions& options = {}) const
    {
        return image(options, depthFormat, depthTarget);
    }

    /// Both cleared; the colour stored, the depth not. (A pass by dynamic rendering, where there is none: an object that
    /// nothing uses, see withoutDynamic.)
    [[nodiscard]] PassDesc usual(const Image& colour, const Image& depth, Api api = Api::object) const
    {
        return {.api         = base.has("dynamicRendering") ? api : Api::object,
                .size        = eye,
                .viewMask    = bothEyes,
                .attachments = {{.image = &colour}, {.image = &depth, .store = VK_ATTACHMENT_STORE_OP_DONT_CARE}},
                .steps       = {{.colours = {0}, .depth = 1}}};
    }

    /// The scene's usual surface, with the arithmetic asked for.
    [[nodiscard]] Look look() const
    {
        return {.constants = {{0, work}, {1, 1}}};
    }

    Base&           base;
    VkExtent2D      eye;
    VkFormat        depthFormat;
    uint32_t        grid;
    uint32_t        work;
    FragmentCounter counter;

private:
    std::map<uint32_t, std::unique_ptr<Scene>> scenes;
};

/// The variants or kinds without those by dynamic rendering, on a device that has none (a Vulkan 1.1 device).
template <typename Named>
[[nodiscard]] std::vector<Named> withoutDynamic(const Base& base, std::vector<Named> list)
{
    if (!base.has("dynamicRendering"))
    {
        std::erase_if(list, [](const Named& one)
        { return std::string_view{one.name}.find("dynamic rendering") != std::string_view::npos; });
    }

    return list;
}

/// The opaque scene as the whole of a pass.
void drawPass(VkCommandBuffer cmd,
              const Pass&     pass,
              const Scene&    scene,
              VkPipeline      pipeline,
              Order           order   = Order::mixed,
              uint32_t        view    = 0,
              bool            flipped = false)
{
    pass.begin(cmd, flipped);
    vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, pipeline);
    scene.bind(cmd);
    scene.drawOpaque(cmd, order, view);
    pass.end(cmd);
}

/// Both eyes' pictures.
[[nodiscard]] std::array<Pixels, 2> picturesOf(Base& base, const Image& image, Use now = use::colour)
{
    return {base.readImage(image, now, {.layer = 0}), base.readImage(image, now, {.layer = 1})};
}

/// Texels that differ in the two eyes together.
[[nodiscard]] Difference differenceOf(const std::array<Pixels, 2>& a, const std::array<Pixels, 2>& b, uint32_t tolerance = 1)
{
    const Difference left  = passes::differenceOf(a[0], b[0], tolerance);
    const Difference right = passes::differenceOf(a[1], b[1], tolerance);
    return {left.count + right.count, std::max(left.most, right.most)};
}

void checkSame(const std::string& name, const std::array<Pixels, 2>& a, const std::array<Pixels, 2>& b, uint32_t allowed = 0)
{
    const Difference found = differenceOf(a, b);
    check(name,
          found.count <= allowed,
          "%u texels differ by more than 1/255, by %.0f at most",
          found.count,
          static_cast<double>(found.most));
}

/// Checks that a picture was drawn at all: not all of one colour.
[[nodiscard]] bool isPicture(const Pixels& pixels)
{
    const uint32_t some = pixels.count(pixels.at(pixels.width / 2, pixels.height / 2), 0.02f);
    return some < pixels.width * pixels.height / 2;
}

/// The memory an attachment has taken that should only exist in the tile.
void checkInTile(const Base& base, const std::string& name, const Image& image)
{
    const VkDeviceSize bytes = base.committed(image);

    if (image.lazy)
    {
        check("in the tile alone: " + name, bytes == 0, "%llu bytes taken", static_cast<unsigned long long>(bytes));
    }
    else
    {
        value("no lazily allocated memory: " + name, static_cast<double>(bytes) / 1048576.0, "MB");
    }
}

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
[[nodiscard]] Reader makeReader(Base& base, const Scene& scene, const std::vector<Read>& reads, VkSampler sampler, bool fixed = false)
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
[[nodiscard]] VkPipeline makeFull(Base&         base,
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

void drawFull(VkCommandBuffer cmd, const Scene& scene, const Reader& reader, VkPipeline pipeline, uint32_t layer = 0)
{
    const std::array<VkDescriptorSet, 2> sets{scene.viewSet, reader.set};
    const Push                           push{.view = layer};
    vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, pipeline);
    vkCmdBindDescriptorSets(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, reader.layout, 0, 2, sets.data(), 0, nullptr);
    vkCmdPushConstants(cmd, reader.layout, VK_SHADER_STAGE_ALL, 0, sizeof(push), &push);
    vkCmdDraw(cmd, 3, 1, 0, 0);
}

[[nodiscard]] VkImageView depthOf(Base& base, const Image& image)
{
    return base.makeView(image, {.aspect = VK_IMAGE_ASPECT_DEPTH_BIT});
}


////////////////////////////////////////////////////////////
// views

void testViews(Rig& rig)
{
    Base&       base   = rig.base;
    const Image colour = rig.colour({.name = "views, colour"});
    const Image depth  = rig.depth({.transient = true, .name = "views, depth"});

    // One eye's layer in a pass of its own.
    const auto eyePass = [&](Api api, uint32_t eye)
    {
        PassDesc desc             = rig.usual(colour, depth, api);
        desc.viewMask             = 0;
        desc.attachments[0].layer = eye;
        desc.attachments[1].layer = eye;
        return Pass{base, desc};
    };

    const Pass both{base, rig.usual(colour, depth)};
    const Pass bothDynamic{base, rig.usual(colour, depth, Api::dynamic)};
    const Pass left         = eyePass(Api::object, 0);
    const Pass right        = eyePass(Api::object, 1);
    const Pass leftDynamic  = eyePass(Api::dynamic, 0);
    const Pass rightDynamic = eyePass(Api::dynamic, 1);
    both.describe("both eyes in one pass");
    left.describe("one eye in a pass");

    for (const uint32_t squares : {4u, 8u, 12u, 16u, 24u})
    {
        const Scene& scene = rig.scene(squares);

        for (const uint32_t work : {0u, rig.work * 2})
        {
            if (work != 0 && squares != 4 && squares != 24)
            {
                continue;
            }

            Look look      = rig.look();
            look.constants = {{0, work}, {1, 1}};

            const VkPipeline two        = scene.pipeline(both, look);
            const VkPipeline one        = scene.pipeline(left, look);
            const VkPipeline twoDynamic = scene.pipeline(bothDynamic, look);
            const VkPipeline oneDynamic = scene.pipeline(leftDynamic, look);

            const auto together = [&](VkCommandBuffer cmd) { drawPass(cmd, both, scene, two); };
            const auto apart    = [&](VkCommandBuffer cmd)
            {
                drawPass(cmd, left, scene, one, Order::mixed, 0);
                drawPass(cmd, right, scene, one, Order::mixed, 1);
            };
            const auto togetherDynamic = [&](VkCommandBuffer cmd) { drawPass(cmd, bothDynamic, scene, twoDynamic); };
            const auto apartDynamic    = [&](VkCommandBuffer cmd)
            {
                drawPass(cmd, leftDynamic, scene, oneDynamic, Order::mixed, 0);
                drawPass(cmd, rightDynamic, scene, oneDynamic, Order::mixed, 1);
            };

            base.measure(textOf("views, %u triangles an eye, %s fragments",
                                Scene::opaqueDraws * 2 * squares * squares,
                                work == 0 ? "cheap" : "dear"),
                         withoutDynamic<Variant>(base,
                                                 {{"one pass of two views", together},
                                                  {"the same again", together},
                                                  {"two passes", apart},
                                                  {"one pass of two views, dynamic rendering", togetherDynamic},
                                                  {"two passes, dynamic rendering", apartDynamic}}));

            if (squares == 4 && work != 0)
            {
                base.run(together);
                const std::array<Pixels, 2> wanted = picturesOf(base, colour);
                base.savePng("passes_left", wanted[0]);
                base.savePng("passes_right", wanted[1]);
                check("views: a picture", isPicture(wanted[0]) && isPicture(wanted[1]));

                base.run(apart);
                checkSame("views: two passes give the same picture", wanted, picturesOf(base, colour));

                if (base.has("dynamicRendering"))
                {
                    base.run(togetherDynamic);
                    checkSame("views: dynamic rendering gives the same picture", wanted, picturesOf(base, colour));
                    base.run(apartDynamic);
                    checkSame("views: two dynamic passes give the same picture", wanted, picturesOf(base, colour));
                }

                // The eyes the wrong way round; a draw left out.
                base.run([&](VkCommandBuffer cmd)
                {
                    drawPass(cmd, left, scene, one, Order::mixed, 1);
                    drawPass(cmd, right, scene, one, Order::mixed, 0);
                });
                fault("views: exchanged eyes are noticed", differenceOf(wanted, picturesOf(base, colour)).count > 0);
                base.run([&](VkCommandBuffer cmd)
                {
                    both.begin(cmd);
                    vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, two);
                    scene.bind(cmd);
                    scene.drawOpaque(cmd, Order::farFirst, 0, 0, Scene::opaqueDraws - 1);
                    both.end(cmd);
                });
                const Difference missing = differenceOf(wanted, picturesOf(base, colour));
                fault("views: a missing draw is noticed", missing.count > 0, "%u texels", missing.count);

                // The counter that later sections use.
                const auto counted = [&](const Pass& pass, VkPipeline pipeline, uint32_t view)
                {
                    return rig.counter.count(pass,
                                             [&](VkCommandBuffer cmd)
                    {
                        vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, pipeline);
                        scene.bind(cmd);
                        scene.drawOpaque(cmd, Order::mixed, view);
                    });
                };
                const double inOne = counted(both, two, 0);
                const double inTwo = counted(left, one, 0) + counted(right, one, 1);
                check("views: a pass of two views counts the fragments of both",
                      std::abs(inOne - inTwo) < 0.3 * inTwo,
                      "%.0f and %.0f",
                      inOne,
                      inTwo);
            }
        }
    }

    checkInTile(base, "views, depth", depth);
}


////////////////////////////////////////////////////////////
// loads

void testLoads(Rig& rig)
{
    Base&        base  = rig.base;
    const Scene& scene = rig.scene();

    const Image colour    = rig.colour({.name = "loads, colour"});
    const Image lazyDepth = rig.depth({.transient = true, .name = "loads, depth in the tile"});
    const Image depth     = rig.depth({.name = "loads, depth in memory"});

    constexpr VkAttachmentLoadOp  load    = VK_ATTACHMENT_LOAD_OP_LOAD;
    constexpr VkAttachmentLoadOp  noLoad  = VK_ATTACHMENT_LOAD_OP_DONT_CARE;
    constexpr VkAttachmentLoadOp  clear   = VK_ATTACHMENT_LOAD_OP_CLEAR;
    constexpr VkAttachmentStoreOp store   = VK_ATTACHMENT_STORE_OP_STORE;
    constexpr VkAttachmentStoreOp noStore = VK_ATTACHMENT_STORE_OP_DONT_CARE;

    const auto pass =
        [&](const Image& depthImage, VkAttachmentLoadOp colourLoad, VkAttachmentLoadOp depthLoad, VkAttachmentStoreOp depthStore)
    {
        PassDesc desc             = rig.usual(colour, depthImage);
        desc.attachments[0].load  = colourLoad;
        desc.attachments[1].load  = depthLoad;
        desc.attachments[1].store = depthStore;
        return Pass{base, desc};
    };

    // A depth that is loaded: all far away, so that it hides nothing. (On a tiler. A desktop card draws into the image
    // whatever the store operation says: there the last run's depth hides much, and the time says nothing.)
    const Image farDepth    = rig.depth({.name = "loads, far depth"});
    const Pass  makeFar     = pass(farDepth, noLoad, clear, store);
    const Pass  loadedDepth = pass(farDepth, clear, load, VK_ATTACHMENT_STORE_OP_NONE);

    const Pass right        = pass(lazyDepth, clear, clear, noStore);
    const Pass inMemory     = pass(depth, clear, clear, noStore);
    const Pass storedDepth  = pass(depth, clear, clear, store);
    const Pass loadedColour = pass(lazyDepth, load, clear, noStore);
    const Pass noClear      = pass(lazyDepth, noLoad, clear, noStore);

    const VkPipeline pipeline = scene.pipeline(right, rig.look()); // (they are all compatible)

    const auto plain = [&](const Pass& which)
    { return [&](VkCommandBuffer cmd) { drawPass(cmd, which, scene, pipeline); }; };

    // The scene covers every pixel, so a clear by hand and no load at all give the same picture.
    const auto clearByHand = [&](VkCommandBuffer cmd)
    {
        noClear.begin(cmd);
        const std::array<VkClearAttachment, 2> what{
            {{.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT},
             {.aspectMask = VK_IMAGE_ASPECT_DEPTH_BIT | VK_IMAGE_ASPECT_STENCIL_BIT}}};
        const VkClearRect where{{{0, 0}, rig.eye}, 0, 1};
        vkCmdClearAttachments(cmd, 2, what.data(), 1, &where);
        vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, pipeline);
        scene.bind(cmd);
        scene.drawOpaque(cmd, Order::mixed);
        noClear.end(cmd);
    };

    // An empty pass: what clearing and storing the colour costs by itself.
    const auto nothing = [&](VkCommandBuffer cmd)
    {
        right.begin(cmd);
        right.end(cmd);
    };

    base.run([&](VkCommandBuffer cmd)
    {
        base.barrier(cmd, colour, use::nothing, use::colour);
        base.barrier(cmd, depth, use::nothing, use::depth);
        makeFar.begin(cmd);
        makeFar.end(cmd);
        drawPass(cmd, storedDepth, scene, pipeline);
    });
    const std::array<Pixels, 2> wanted = picturesOf(base, colour);

    base.measure("loads",
                 {{"right: cleared, depth in the tile", plain(right)},
                  {"the same again", plain(right)},
                  {"depth image in memory, not stored", plain(inMemory)},
                  {"wrong: depth stored", plain(storedDepth)},
                  {"wrong: colour loaded", plain(loadedColour)},
                  {"wrong: depth loaded", plain(loadedDepth)},
                  {"colour neither loaded nor cleared", plain(noClear)},
                  {"cleared by vkCmdClearAttachments", clearByHand},
                  {"nothing drawn", nothing}});

    for (const auto& [name, which] : {std::pair{"right", &right}, {"colour loaded", &loadedColour}, {"depth loaded", &loadedDepth}})
    {
        const double fragments = rig.counter.count(*which,
                                                   [&](VkCommandBuffer cmd)
        {
            vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, pipeline);
            scene.bind(cmd);
            scene.drawOpaque(cmd, Order::mixed);
        });
        value(textOf("loads, fragments shaded a pixel, %s", name), fragments / (2.0 * rig.eye.width * rig.eye.height));
    }

    base.run(plain(right));
    checkSame("loads: depth in the tile gives the same picture", wanted, picturesOf(base, colour));
    base.run(clearByHand);
    checkSame("loads: cleared by hand gives the same picture", wanted, picturesOf(base, colour));
    checkInTile(base, "loads, depth", lazyDepth);

    // An attachment that is stored must take its memory: else the check above says nothing.
    if (lazyDepth.lazy)
    {
        const Image stored    = rig.depth({.transient = true, .name = "loads, transient but stored"});
        const Pass  storeLazy = pass(stored, clear, clear, store);
        base.run([&](VkCommandBuffer cmd) { drawPass(cmd, storeLazy, scene, pipeline); });
        const VkDeviceSize bytes = base.committed(stored);
        fault("loads: a stored transient image takes memory", bytes > 0, "%llu bytes", static_cast<unsigned long long>(bytes));
    }
}


////////////////////////////////////////////////////////////
// breaks

void testBreaks(Rig& rig)
{
    Base&        base  = rig.base;
    const Scene& scene = rig.scene();

    const Image colour        = rig.colour({.name = "breaks, colour"});
    const Image lazyDepth     = rig.depth({.transient = true, .name = "breaks, depth in the tile"});
    const Image stepsDepth    = rig.depth({.transient = true, .name = "breaks, depth of two steps"});
    const Image carelessDepth = rig.depth({.transient = true, .name = "breaks, depth of two careless steps"});
    const Image depth         = rig.depth({.name = "breaks, depth in memory"});
    const Image copiedColour  = rig.colour({.name = "breaks, copy of the colour"});
    const Image copiedDepth   = rig.depth({.name = "breaks, copy of the depth"});

    const auto part = [&](Api api, bool isFirst, bool isLast)
    {
        PassDesc desc = rig.usual(colour, depth, api);

        for (Attachment& what : desc.attachments)
        {
            what.load = isFirst ? VK_ATTACHMENT_LOAD_OP_CLEAR : VK_ATTACHMENT_LOAD_OP_LOAD;
        }

        desc.attachments[1].store = isLast ? VK_ATTACHMENT_STORE_OP_DONT_CARE : VK_ATTACHMENT_STORE_OP_STORE;
        return Pass{base, desc};
    };

    const Pass whole{base, rig.usual(colour, lazyDepth)};
    const Pass first        = part(Api::object, true, false);
    const Pass middle       = part(Api::object, false, false);
    const Pass last         = part(Api::object, false, true);
    const Pass firstDynamic = part(Api::dynamic, true, false);
    const Pass lastDynamic  = part(Api::dynamic, false, true);

    PassDesc steps = rig.usual(colour, stepsDepth);
    steps.steps.push_back(steps.steps[0]);
    PassDesc careless             = steps;
    careless.attachments[1].image = &carelessDepth;
    careless.wholeDependency      = true;
    const Pass twoSteps{base, steps};
    const Pass twoCareless{base, careless};

    const Look                      look     = rig.look();
    const VkPipeline                pipeline = scene.pipeline(whole, look);
    const VkPipeline                dynamic  = scene.pipeline(firstDynamic, look);
    const std::array<VkPipeline, 2> stepped{scene.pipeline(twoSteps, look, 0), scene.pipeline(twoSteps, look, 1)};
    const std::array<VkPipeline, 2> careful{scene.pipeline(twoCareless, look, 0), scene.pipeline(twoCareless, look, 1)};

    // A dispatch as the game's cull has it: a few numbers for later draws.
    const VkDescriptorSetLayout numbersLayout = base.makeSetLayout({{.binding = 0}});
    const VkPipelineLayout      touchLayout   = base.makePipelineLayout({numbersLayout});
    const VkPipeline            touch = base.makeCompute({.layout = touchLayout, .shader = "probe_passes_touch.comp"});
    const VkDescriptorSet       numbers = base.makeSet(numbersLayout);
    base.bind(numbers, 0, VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, base.makeBuffer(4096, VK_BUFFER_USAGE_STORAGE_BUFFER_BIT));

    base.run([&](VkCommandBuffer cmd)
    {
        for (const Image* image : {&copiedColour, &copiedDepth})
        {
            base.barrier(cmd, *image, use::nothing, use::sampled);
        }
    });

    constexpr uint32_t half = Scene::opaqueDraws / 2;

    const auto drawPart = [&](VkCommandBuffer cmd, const Pass& pass, VkPipeline with, uint32_t from, uint32_t count)
    {
        pass.begin(cmd);
        vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, with);
        scene.bind(cmd);
        scene.drawOpaque(cmd, Order::mixed, 0, from, count);
        pass.end(cmd);
    };

    const auto split = [&](const std::function<void(VkCommandBuffer)>& between)
    {
        return [&, between](VkCommandBuffer cmd)
        {
            drawPart(cmd, first, pipeline, 0, half);
            between(cmd);
            drawPart(cmd, last, pipeline, half, half);
        };
    };

    const auto copy = [&](VkCommandBuffer cmd, const Image& from, const Image& to, Use attached, VkImageAspectFlags aspect)
    {
        const VkImageCopy region{.srcSubresource = {aspect, 0, 0, 2},
                                 .dstSubresource = {aspect, 0, 0, 2},
                                 .extent         = {rig.eye.width, rig.eye.height, 1}};
        base.barrier(cmd, from, attached, use::copyFrom);
        base.barrier(cmd, to, use::nothing, use::copyTo);
        vkCmdCopyImage(cmd,
                       from.image,
                       VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,
                       to.image,
                       VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
                       1,
                       &region);
        base.barrier(cmd, to, use::copyTo, use::sampledInFragment);
        base.barrier(cmd, from, use::copyFrom, attached);
    };

    const auto unbroken   = [&](VkCommandBuffer cmd) { drawPass(cmd, whole, scene, pipeline); };
    const auto broken     = split([](VkCommandBuffer) {});
    const auto dispatch   = split([&](VkCommandBuffer cmd)
    {
        vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_COMPUTE, touch);
        vkCmdBindDescriptorSets(cmd, VK_PIPELINE_BIND_POINT_COMPUTE, touchLayout, 0, 1, &numbers, 0, nullptr);
        vkCmdDispatch(cmd, 1, 1, 1);
        base.barrier(cmd, use::compute, use::geometry);
    });
    const auto copyDepth  = split([&](VkCommandBuffer cmd)
    { copy(cmd, depth, copiedDepth, use::depth, VK_IMAGE_ASPECT_DEPTH_BIT); });
    const auto copyColour = split([&](VkCommandBuffer cmd)
    { copy(cmd, colour, copiedColour, use::colour, VK_IMAGE_ASPECT_COLOR_BIT); });

    const auto brokenThrice = [&](VkCommandBuffer cmd)
    {
        drawPart(cmd, first, pipeline, 0, half / 2);
        drawPart(cmd, middle, pipeline, half / 2, half / 2);
        drawPart(cmd, middle, pipeline, half, half / 2);
        drawPart(cmd, last, pipeline, half + half / 2, half / 2);
    };

    const auto brokenDynamic = [&](VkCommandBuffer cmd)
    {
        drawPart(cmd, firstDynamic, dynamic, 0, half);
        drawPart(cmd, lastDynamic, dynamic, half, half);
    };

    const auto inSteps = [&](const Pass& pass, const std::array<VkPipeline, 2>& with)
    {
        return [&](VkCommandBuffer cmd)
        {
            pass.begin(cmd);
            vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, with[0]);
            scene.bind(cmd);
            scene.drawOpaque(cmd, Order::mixed, 0, 0, half);
            pass.next(cmd);
            vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, with[1]);
            scene.bind(cmd);
            scene.drawOpaque(cmd, Order::mixed, 0, half, half);
            pass.end(cmd);
        };
    };

    const std::vector<Variant> variants = withoutDynamic<Variant>(
        base,
        {{"one pass", unbroken},
                                        {"the same again", unbroken},
                                        {"two subpasses", inSteps(twoSteps, stepped)},
                                        {"two subpasses, dependency not by region", inSteps(twoCareless, careful)},
                                        {"broken once", broken},
                                        {"broken once, dynamic rendering", brokenDynamic},
                                        {"broken once, a dispatch between", dispatch},
                                        {"broken once, the depth copied", copyDepth},
                                        {"broken once, the colour copied", copyColour},
                                        {"broken three times", brokenThrice}});
    base.measure("breaks", variants);

    base.run(unbroken);
    const std::array<Pixels, 2> wanted = picturesOf(base, colour);

    for (size_t i = 2; i < variants.size(); ++i)
    {
        base.run(variants[i].record);
        checkSame("breaks: the same picture, " + variants[i].name, wanted, picturesOf(base, colour));
    }

    checkInTile(base, "breaks, depth of one pass", lazyDepth);

    // How much of the time is shading what the other half hides: the tiler knows a pass's nearest depths before it
    // shades, but only that pass's.
    const auto shaded = [&](const Pass& pass, uint32_t from, uint32_t count)
    {
        return 1e-6 * rig.counter.count(pass,
                                        [&](VkCommandBuffer cmd)
        {
            vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, pipeline);
            scene.bind(cmd);
            scene.drawOpaque(cmd, Order::mixed, 0, from, count);
        });
    };
    value("breaks, fragments shaded, one pass", shaded(whole, 0, 2 * half), "million");
    const double early = shaded(first, 0, half);
    value("breaks, fragments shaded, broken once", early + shaded(last, half, half), "million");

    if (stepsDepth.lazy)
    {
        value("breaks, memory taken by the depth of two subpasses", static_cast<double>(base.committed(stepsDepth)), "bytes");
        value("breaks, the same, dependency not by region", static_cast<double>(base.committed(carelessDepth)), "bytes");
    }

    // The second half drawn without the first's depth.
    const Pass forgets = [&]
    {
        PassDesc desc            = rig.usual(colour, depth);
        desc.attachments[0].load = VK_ATTACHMENT_LOAD_OP_LOAD;
        return Pass{base, desc};
    }();
    base.run([&](VkCommandBuffer cmd)
    {
        drawPart(cmd, first, pipeline, 0, half);
        drawPart(cmd, forgets, pipeline, half, half);
    });
    const Difference lost = differenceOf(wanted, picturesOf(base, colour));
    fault("breaks: a forgotten depth is noticed", lost.count > 0, "%u texels", lost.count);
}


////////////////////////////////////////////////////////////
// steps

/// Which kinds of two subpasses the driver draws in one go through the tiles. When it doesn't, the attachments go
/// through memory between them, and a depth that is lazily allocated takes its memory.
void testSteps(Rig& rig)
{
    Base&        base  = rig.base;
    const Scene& scene = rig.scene();

    enum class Second
    {
        same,       // depth tested and written, as in the first
        depthRead,  // depth tested
        depthInput, // depth tested and an input
        noDepth,    // no depth at all
        colourInput // depth tested and written, the colour an input too
    };

    struct Kind
    {
        const char* name;
        Second      second;
        uint32_t    views = 2;
        bool depthFirst   = false; // the first step draws depth alone, all of it, and the second tests for equality
        bool careless     = false; // a dependency that isn't by region
    };

    const std::array<Kind, 9> kinds{
        {{"depth written in both", Second::same},
         {"depth written in both, one view", Second::same, 1},
         {"depth only tested in the second", Second::depthRead},
         {"depth only tested in the second, dependency not by region", Second::depthRead, 2, false, true},
         {"depth tested and an input in the second", Second::depthInput},
         {"no depth in the second", Second::noDepth},
         {"depth written in both, the colour an input", Second::colourInput},
         {"depth alone first, then tested", Second::depthRead, 2, true},
         {"depth alone first, then tested, one view", Second::depthRead, 1, true}}};

    struct Made
    {
        Image                     depth;
        std::optional<Pass>       pass;
        std::array<VkPipeline, 2> pipelines{};
    };

    const Image colour    = rig.colour({.name = "steps, colour"});
    const Image lazyDepth = rig.depth({.transient = true, .name = "steps, depth of one step"});
    const Pass  whole{base, rig.usual(colour, lazyDepth)};
    PassDesc    leftOnly = rig.usual(colour, lazyDepth);
    leftOnly.viewMask    = 0;

    for (Attachment& what : leftOnly.attachments)
    {
        what.layer = 0;
    }

    const Pass       wholeLeft{base, leftOnly};
    const VkPipeline pipeline     = scene.pipeline(whole, rig.look());
    const VkPipeline pipelineLeft = scene.pipeline(wholeLeft, rig.look());

    std::vector<std::unique_ptr<Made>> made;
    std::vector<Variant> variants{{"one step", [&](VkCommandBuffer cmd) { drawPass(cmd, whole, scene, pipeline); }},
                                  {"the same again", [&](VkCommandBuffer cmd) { drawPass(cmd, whole, scene, pipeline); }},
                                  {"one step, one view",
                                   [&](VkCommandBuffer cmd) { drawPass(cmd, wholeLeft, scene, pipelineLeft); }}};

    for (const Kind& kind : kinds)
    {
        Made& mine = *made.emplace_back(std::make_unique<Made>());
        mine.depth = rig.depth({.transient = true, .name = "steps, depth"});

        PassDesc desc        = rig.usual(colour, mine.depth);
        desc.wholeDependency = kind.careless;
        desc.steps.push_back({.colours = {0}, .depth = 1});
        Step& second         = desc.steps[1];
        second.depthReadOnly = kind.second == Second::depthRead || kind.second == Second::depthInput;

        if (kind.second == Second::noDepth)
        {
            second.depth.reset();
        }

        if (kind.second == Second::depthInput || kind.second == Second::colourInput)
        {
            second.inputs = {kind.second == Second::depthInput ? 1u : 0u};
        }

        if (kind.views == 1)
        {
            desc.viewMask = 0;

            for (Attachment& what : desc.attachments)
            {
                what.layer = 0;
            }
        }

        Look before = rig.look();
        Look after  = rig.look();

        if (kind.depthFirst)
        {
            before.frag.clear();
            after.depthOp = VK_COMPARE_OP_EQUAL;
        }

        after.depthWrite = !second.depthReadOnly;
        after.depthTest  = second.depth.has_value();
        after.depthWrite = after.depthWrite && after.depthTest;

        mine.pass.emplace(base, desc);
        mine.pipelines = {scene.pipeline(*mine.pass, before, 0), scene.pipeline(*mine.pass, after, 1)};
        mine.pass->describe(textOf("steps, %s", kind.name));

        // (halves of the scene, or its depth and then all of it)
        const bool again = kind.depthFirst;
        variants.push_back({kind.name,
                            [&, again](VkCommandBuffer cmd)
        {
            constexpr uint32_t half = Scene::opaqueDraws / 2;
            mine.pass->begin(cmd);
            vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, mine.pipelines[0]);
            scene.bind(cmd);
            scene.drawOpaque(cmd, Order::mixed, 0, 0, again ? 2 * half : half);
            mine.pass->next(cmd);
            vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, mine.pipelines[1]);
            scene.bind(cmd);
            scene.drawOpaque(cmd, Order::mixed, 0, again ? 0 : half, again ? 2 * half : half);
            mine.pass->end(cmd);
        }});
    }

    base.run([&](VkCommandBuffer cmd) { base.barrier(cmd, colour, use::nothing, use::colour); });
    base.measure("steps", variants);

    for (size_t i = 0; i < kinds.size(); ++i)
    {
        if (made[i]->depth.lazy)
        {
            // The driver's own count of its passes, where it tells one: memory alone misses a step without depth.
            const VkDeviceSize bytes  = base.committed(made[i]->depth);
            const size_t       passes = made[i]->pass->tiles().size();
            Line{"value"}
                .add("name", textOf("steps, together in the tiles, %s", kinds[i].name))
                .add("value", bytes == 0 && passes <= 1 ? "yes" : "NO")
                .add("passes", passes)
                .add("depth_bytes", static_cast<uint64_t>(bytes));
        }
    }
}


////////////////////////////////////////////////////////////
// finish

/// A drawn scene and a step after it that reads its colour, and its depth when asked.
struct Finish
{
    Image      scene;
    Image      depth;
    Pass       pass; // both steps when the tile is read; else the first
    Pass       after;
    Reader     reader;
    VkPipeline draws = VK_NULL_HANDLE;
    VkPipeline full  = VK_NULL_HANDLE;
    bool       tile  = true;

    void record(VkCommandBuffer cmd, const Base& base, const Scene& what, const std::vector<VkOffset2D>& offsets = {}) const
    {
        pass.begin(cmd);
        vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, draws);
        what.bind(cmd);
        what.drawOpaque(cmd, Order::mixed);

        if (tile)
        {
            pass.next(cmd);
            drawFull(cmd, what, reader, full);
            pass.end(cmd, offsets);
            return;
        }

        pass.end(cmd);
        base.barrier(cmd, scene, use::colour, use::sampledInFragment);
        base.barrier(cmd, depth, use::depth, in(use::sampledInFragment, VK_IMAGE_LAYOUT_DEPTH_STENCIL_READ_ONLY_OPTIMAL));
        after.begin(cmd);
        drawFull(cmd, what, reader, full);
        after.end(cmd);
        base.barrier(cmd, scene, use::sampledInFragment, use::colour);
        base.barrier(cmd, depth, in(use::sampledInFragment, VK_IMAGE_LAYOUT_DEPTH_STENCIL_READ_ONLY_OPTIMAL), use::depth);
    }
};

struct FinishOptions
{
    bool               tile         = true;
    bool               withDepth    = false;
    bool               sameImage    = false; // the finished picture goes over the drawn one
    VkFormat           format       = VK_FORMAT_R8G8B8A8_UNORM;
    const Image*       map          = nullptr; // a density map
    bool               offsets      = false;
    VkImageCreateFlags flags        = 0; // of the images
    std::string        frag         = "probe_passes.frag";
    bool               noDependency = false;
};

/// (The images are kept behind pointers: the passes point at them.)
[[nodiscard]] std::unique_ptr<Finish> makeFinish(Rig& rig, const Image& target, const FinishOptions& options)
{
    Base&        base  = rig.base;
    const Scene& scene = rig.scene();
    const bool   tile  = options.tile;

    const auto kept = std::make_shared<std::array<Image, 2>>();
    (*kept)[0]      = options.sameImage
                          ? target
                          : rig.colour(
                                {.transient = tile, .format = options.format, .flags = options.flags, .name = "finish, scene"});
    (*kept)[1]      = rig.depth({.transient = tile, .flags = options.flags, .name = "finish, depth"});
    base.atExit([kept] {});
    const Image& drawn = (*kept)[0];
    const Image& depth = (*kept)[1];

    const VkAttachmentStoreOp store = tile ? VK_ATTACHMENT_STORE_OP_DONT_CARE : VK_ATTACHMENT_STORE_OP_STORE;

    PassDesc desc = rig.usual(drawn, depth);
    PassDesc over{.size        = rig.eye,
                  .viewMask    = bothEyes,
                  .attachments = {{.image = &target, .load = VK_ATTACHMENT_LOAD_OP_DONT_CARE}},
                  .steps       = {{.colours = {0}}}};
    desc.attachments[0].store = options.sameImage ? VK_ATTACHMENT_STORE_OP_STORE : store;
    desc.attachments[1].store = store;
    desc.noDependency         = options.noDependency;

    if (tile)
    {
        Step step{.colours = {0}, .inputs = {0}};

        if (!options.sameImage)
        {
            step.colours = {static_cast<uint32_t>(desc.attachments.size())};
            desc.attachments.push_back({.image = &target, .load = VK_ATTACHMENT_LOAD_OP_DONT_CARE});
        }

        if (options.withDepth)
        {
            step.inputs.push_back(1);
        }

        desc.steps.push_back(step);
    }

    if (options.map != nullptr)
    {
        desc.densityMap = static_cast<uint32_t>(desc.attachments.size());
        desc.offsets    = options.offsets;
        desc.attachments.push_back({.image = options.map});
    }

    const Pass pass{base, desc};
    const Pass after{base, over};

    const VkSampler sampler = tile ? VK_NULL_HANDLE
                                   : base.makeSampler({.filter  = VK_FILTER_NEAREST,
                                                       .mip     = VK_SAMPLER_MIPMAP_MODE_NEAREST,
                                                       .address = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE});

    std::vector<Read> reads{{drawn.view, tile ? pass.layoutIn(1, 0) : VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL}};

    if (options.withDepth)
    {
        reads.push_back({depthOf(base, depth), VK_IMAGE_LAYOUT_DEPTH_STENCIL_READ_ONLY_OPTIMAL});
    }

    const Reader reader = makeReader(base, scene, reads, sampler);
    Look         look   = rig.look();
    look.frag           = options.frag;

    const char* const frag = tile ? (options.withDepth ? "probe_passes_finish.frag.depth" : "probe_passes_finish.frag")
                                  : (options.withDepth ? "probe_passes_finish.frag.memorydepth"
                                                       : "probe_passes_finish.frag.memory");

    return std::make_unique<Finish>(
        Finish{.scene  = drawn,
               .depth  = depth,
               .pass   = pass,
               .after  = after,
               .reader = reader,
               .draws  = scene.pipeline(pass, look),
               .full   = makeFull(base, tile ? pass : after, tile ? 1 : 0, reader, frag),
               .tile   = tile});
}

void testFinish(Rig& rig)
{
    Base&        base  = rig.base;
    const Scene& scene = rig.scene();

    const Image target = rig.colour({.name = "finish, target"});
    const Image depth  = rig.depth({.transient = true, .name = "finish, depth without a finish"});

    const Pass       straight{base, rig.usual(target, depth)};
    const VkPipeline pipeline = scene.pipeline(straight, rig.look());
    const auto       without  = [&](VkCommandBuffer cmd) { drawPass(cmd, straight, scene, pipeline); };

    struct Kind
    {
        const char*   name;
        FinishOptions options;
    };

    constexpr VkFormat small = VK_FORMAT_B10G11R11_UFLOAT_PACK32;
    constexpr VkFormat large = VK_FORMAT_R16G16B16A16_SFLOAT;

    const std::vector<Kind> kinds{{"a step that reads the tile", {}},
                                  {"a step that reads the tile, over the same image", {.sameImage = true}},
                                  {"a step that reads colour and depth in the tile", {.withDepth = true}},
                                  {"a pass that reads memory", {.tile = false}},
                                  {"a pass that reads colour and depth from memory", {.tile = false, .withDepth = true}},
                                  {"a step, scene R11G11B10F", {.format = small}},
                                  {"a step, scene RGBA16F", {.format = large}},
                                  {"a pass, scene R11G11B10F", {.tile = false, .format = small}},
                                  {"a pass, scene RGBA16F", {.tile = false, .format = large}}};

    std::vector<std::unique_ptr<Finish>> finishes;
    std::vector<Variant>                 variants{{"no finish", without}, {"the same again", without}};

    base.run([&](VkCommandBuffer cmd) { base.barrier(cmd, target, use::nothing, use::colour); });

    for (const Kind& kind : kinds)
    {
        const Finish& made = *finishes.emplace_back(makeFinish(rig, target, kind.options));
        variants.push_back({kind.name, [&](VkCommandBuffer cmd) { made.record(cmd, base, scene); }});
    }

    base.measure("finish", variants);

    straight.describe("no finish");

    for (const size_t i : {0u, 5u, 6u})
    {
        finishes[i]->pass.describe(kinds[i].name);
    }

    const auto picture = [&](size_t kind)
    {
        base.run(variants[kind + 2].record);
        return picturesOf(base, target);
    };

    const std::array<Pixels, 2> fromTile = picture(0);
    const std::array<Pixels, 2> withFog  = picture(2);
    base.savePng("passes_finish", fromTile[0]);
    base.savePng("passes_finish_depth", withFog[0]);
    checkSame("finish: over the same image, the same picture", fromTile, picture(1));
    checkSame("finish: from memory, the same picture", fromTile, picture(3));
    checkSame("finish: with depth from memory, the same picture", withFog, picture(4));
    checkSame("finish: RGBA16F in the tile and from memory, the same picture", picture(6), picture(8));

    base.run(without);
    const Difference toneless = differenceOf(fromTile, picturesOf(base, target));
    fault("finish: a scene without its finish is noticed", toneless.count > 0, "%u texels", toneless.count);
    const Difference fogless = differenceOf(fromTile, withFog);
    fault("finish: a depth that isn't read is noticed", fogless.count > 0, "%u texels", fogless.count);

    for (const size_t i : {0u, 2u, 5u, 6u})
    {
        checkInTile(base, textOf("finish, colour of '%s'", kinds[i].name), finishes[i]->scene);
        checkInTile(base, textOf("finish, depth of '%s'", kinds[i].name), finishes[i]->depth);
    }

    // The layer follows attachments: a dependency left out between two steps has to show.
    if (base.validated)
    {
        const std::unique_ptr<Finish> hasty = makeFinish(rig, target, {.noDependency = true});
        ExpectMessages                expect{base, "SYNC-HAZARD"};
        base.run([&](VkCommandBuffer cmd) { hasty->record(cmd, base, scene); });
        fault("finish: a missing dependency between steps is reported", expect.count() > 0, "%s", expect.first().c_str());
    }
}


////////////////////////////////////////////////////////////
// soft

void testSoft(Rig& rig)
{
    Base&        base  = rig.base;
    const Scene& scene = rig.scene();

    const Image colour    = rig.colour({.name = "soft, colour"});
    const Image lazyDepth = rig.depth({.transient = true, .name = "soft, depth in the tile"});
    const Image depth     = rig.depth({.name = "soft, depth in memory"});

    // One step; two, the second reading the depth; two passes, the second sampling it.
    const Pass whole{base, rig.usual(colour, lazyDepth)};

    PassDesc steps = rig.usual(colour, lazyDepth);
    steps.steps.push_back({.colours = {0}, .depth = 1, .depthReadOnly = true, .inputs = {1}});
    const Pass stepped{base, steps};

    PassDesc before               = rig.usual(colour, depth);
    before.attachments[1].store   = VK_ATTACHMENT_STORE_OP_STORE;
    PassDesc behind               = rig.usual(colour, depth);
    behind.attachments[0].load    = VK_ATTACHMENT_LOAD_OP_LOAD;
    behind.attachments[1].load    = VK_ATTACHMENT_LOAD_OP_LOAD;
    behind.attachments[1].store   = VK_ATTACHMENT_STORE_OP_NONE; // ("don't care" would count as a write)
    behind.steps[0].depthReadOnly = true;
    const Pass first{base, before};
    const Pass second{base, behind};

    const VkSampler sampler = base.makeSampler(
        {.filter = VK_FILTER_NEAREST, .mip = VK_SAMPLER_MIPMAP_MODE_NEAREST, .address = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE});
    constexpr VkImageLayout readOnly = VK_IMAGE_LAYOUT_DEPTH_STENCIL_READ_ONLY_OPTIMAL;
    const Reader            tile     = makeReader(base, scene, {{depthOf(base, lazyDepth), readOnly}}, VK_NULL_HANDLE);
    const Reader            memory   = makeReader(base, scene, {{depthOf(base, depth), readOnly}}, sampler);

    const auto smoke = [&](const char* frag, VkPipelineLayout layout)
    {
        Look look       = rig.look();
        look.frag       = frag;
        look.constants  = {};
        look.layout     = layout;
        look.blend      = alphaBlend();
        look.depthWrite = false;
        return look;
    };

    const VkPipeline solid        = scene.pipeline(whole, rig.look());
    const VkPipeline solidStepped = scene.pipeline(stepped, rig.look(), 0);
    const VkPipeline hard         = scene.pipeline(whole, smoke("probe_passes_soft.frag", VK_NULL_HANDLE));
    const VkPipeline hardStepped  = scene.pipeline(stepped, smoke("probe_passes_soft.frag", VK_NULL_HANDLE), 1);
    const VkPipeline softTile     = scene.pipeline(stepped, smoke("probe_passes_soft.frag.tile", tile.layout), 1);
    const VkPipeline softMemory   = scene.pipeline(second, smoke("probe_passes_soft.frag.memory", memory.layout));
    const VkPipeline hardMemory   = scene.pipeline(second, smoke("probe_passes_soft.frag", VK_NULL_HANDLE));

    const auto blended = [&](VkCommandBuffer cmd, VkPipeline pipeline, const Reader* reader)
    {
        vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, pipeline);
        scene.bind(cmd);

        if (reader != nullptr)
        {
            const std::array<VkDescriptorSet, 2> sets{scene.viewSet, reader->set};
            vkCmdBindDescriptorSets(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, reader->layout, 0, 2, sets.data(), 0, nullptr);
        }

        scene.drawBlended(cmd);
    };

    const auto opaquePart = [&](VkCommandBuffer cmd, const Pass& pass, VkPipeline pipeline)
    {
        pass.begin(cmd);
        vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, pipeline);
        scene.bind(cmd);
        scene.drawOpaque(cmd, Order::mixed);
    };

    const auto none = [&](VkCommandBuffer cmd)
    {
        opaquePart(cmd, whole, solid);
        whole.end(cmd);
    };
    const auto noRead = [&](VkCommandBuffer cmd)
    {
        opaquePart(cmd, whole, solid);
        blended(cmd, hard, nullptr);
        whole.end(cmd);
    };
    const auto noReadStepped = [&](VkCommandBuffer cmd)
    {
        opaquePart(cmd, stepped, solidStepped);
        stepped.next(cmd);
        blended(cmd, hardStepped, nullptr);
        stepped.end(cmd);
    };
    const auto inTile = [&](VkCommandBuffer cmd)
    {
        opaquePart(cmd, stepped, solidStepped);
        stepped.next(cmd);
        blended(cmd, softTile, &tile);
        stepped.end(cmd);
    };
    const auto inTwoPasses = [&](VkCommandBuffer cmd, VkPipeline pipeline, const Reader* reader)
    {
        constexpr Use readAttached = in(use::depthRead, readOnly);
        opaquePart(cmd, first, solid);
        first.end(cmd);
        base.barrier(cmd, depth, use::depth, readAttached);
        second.begin(cmd);
        blended(cmd, pipeline, reader);
        second.end(cmd);
        base.barrier(cmd, depth, readAttached, use::depth);
    };
    const auto fromMemory = [&](VkCommandBuffer cmd) { inTwoPasses(cmd, softMemory, &memory); };
    const auto apart      = [&](VkCommandBuffer cmd) { inTwoPasses(cmd, hardMemory, nullptr); };

    base.measure("soft",
                 {{"smoke that reads no depth", noRead},
                  {"the same again", noRead},
                  {"no smoke", none},
                  {"in a second step, reads no depth", noReadStepped},
                  {"in a second step, reads the depth in the tile", inTile},
                  {"in a second pass, reads no depth", apart},
                  {"in a second pass, reads the depth from memory", fromMemory}});

    base.run(inTile);
    const std::array<Pixels, 2> wanted = picturesOf(base, colour);
    base.savePng("passes_soft", wanted[0]);
    checkInTile(base, "soft, the depth read by the second step", lazyDepth);
    base.run(fromMemory);
    checkSame("soft: depth from memory gives the same picture", wanted, picturesOf(base, colour));
    base.run(noRead);
    const Difference hardEdges = differenceOf(wanted, picturesOf(base, colour));
    fault("soft: smoke that didn't read the depth is noticed", hardEdges.count > 0, "%u texels", hardEdges.count);
}


////////////////////////////////////////////////////////////
// Foveation: density and rate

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

[[nodiscard]] Fovea foveaOf(const Pixels& pixels, bool toned)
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
[[nodiscard]] std::string fragmentSizes(const Pixels& pixels)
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

/// A map's circles: full in the middle, half out to `halfTo`, less beyond (1 is the distance from the middle of the
/// picture to an edge). The middles of the two eyes' circles are 15% of the width apart, and lie a little below the
/// picture's, so that a map used upside down shows.
struct Circles
{
    float   fullTo  = 0.45f;
    float   halfTo  = 0.75f;
    uint8_t outside = 64; // of 255: a quarter
    uint8_t half    = 128;
};

/// 0: full, 1: half, 2: outside.
[[nodiscard]] uint32_t ringAt(const Circles& circles, uint32_t eye, float u, float v)
{
    constexpr float sideways = 0.15f;
    constexpr float down     = 0.15f;
    const float     dx       = (u * 2.f - 1.f) - (eye == 0 ? sideways : -sideways);
    const float     dy       = v * 2.f - 1.f - down;
    const float     r        = std::sqrt(dx * dx + dy * dy);
    return r < circles.fullTo ? 0 : r < circles.halfTo ? 1 : 2;
}

constexpr Use densityUse{VK_PIPELINE_STAGE_2_FRAGMENT_DENSITY_PROCESS_BIT_EXT,
                         VK_ACCESS_2_FRAGMENT_DENSITY_MAP_READ_BIT_EXT,
                         VK_IMAGE_LAYOUT_FRAGMENT_DENSITY_MAP_OPTIMAL_EXT};

/// No circles: `outside` everywhere.
[[nodiscard]] Image makeDensityMap(Rig&                          rig,
                                   const std::optional<Circles>& circles,
                                   uint8_t                       outside = 255,
                                   VkImageCreateFlags            flags   = 0)
{
    constexpr uint32_t texel  = 32;
    const uint32_t     width  = (rig.eye.width + texel - 1) / texel;
    const uint32_t     height = (rig.eye.height + texel - 1) / texel;
    const Image        map    = rig.base.makeImage(
        {.format = VK_FORMAT_R8G8_UNORM,
         .width  = width,
         .height = height,
         .layers = 2,
         .usage  = VK_IMAGE_USAGE_FRAGMENT_DENSITY_MAP_BIT_EXT | copyTarget,
         .flags  = flags,
         .name   = "density map"});

    for (uint32_t eye = 0; eye < 2; ++eye)
    {
        std::vector<uint8_t> data;

        for (uint32_t y = 0; y < height; ++y)
        {
            for (uint32_t x = 0; x < width; ++x)
            {
                const uint32_t ring = circles.has_value()
                                          ? ringAt(*circles,
                                                   eye,
                                                   (static_cast<float>(x) + 0.5f) / static_cast<float>(width),
                                                   (static_cast<float>(y) + 0.5f) / static_cast<float>(height))
                                          : 2;
                data.insert(data.end(),
                            2,
                            ring == 0             ? uint8_t{255}
                            : ring == 1           ? circles->half
                            : circles.has_value() ? circles->outside
                                                  : outside);
            }
        }

        rig.base.writeImage(map, data.data(), data.size(), eye == 0 ? use::nothing : densityUse, densityUse, {.layer = eye});
    }

    return map;
}

void testDensity(Rig& rig)
{
    Base&        base  = rig.base;
    const Scene& scene = rig.scene();

    if (!base.has("fragmentDensityMap"))
    {
        value("density", "the device has no density maps switched on");
        return;
    }

    constexpr VkImageCreateFlags subsampled = VK_IMAGE_CREATE_SUBSAMPLED_BIT_EXT;
    constexpr VkImageCreateFlags movable    = VK_IMAGE_CREATE_FRAGMENT_DENSITY_MAP_OFFSET_BIT_QCOM;
    const bool                   whole      = base.has("fragmentDensityMapNonSubsampledImages");

    const Image ones   = makeDensityMap(rig, {});
    const Image strong = makeDensityMap(rig, Circles{});
    const Image coarse = makeDensityMap(rig, Circles{.outside = 32, .half = 100}); // (what the Quest's driver takes for 4x4 and 2x2)
    const Image tight = makeDensityMap(rig, Circles{.fullTo = 0.3f, .halfTo = 0.55f, .outside = 32});
    const Image shown = rig.colour({.name = "density, unpacked"}); // where a picture is looked at

    // The pictures of subsampled images can only be read by a sampler made for them, fixed in the set's layout.
    const VkSampler unpacker = base.makeSampler(
        {.filter  = VK_FILTER_NEAREST,
         .mip     = VK_SAMPLER_MIPMAP_MODE_NEAREST,
         .address = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE,
         .flags   = VK_SAMPLER_CREATE_SUBSAMPLED_BIT_EXT});

    const auto unpack = [&](const Image& image)
    {
        const Reader reader = makeReader(base, scene, {{image.view}}, unpacker, true);

        for (uint32_t layer = 0; layer < 2; ++layer)
        {
            const Pass pass{base,
                            {.size = rig.eye,
                             .attachments = {{.image = &shown, .load = VK_ATTACHMENT_LOAD_OP_DONT_CARE, .layer = layer}},
                             .steps = {{.colours = {0}}}}};
            const VkPipeline pipeline = makeFull(base, pass, 0, reader, "probe_passes_finish.frag.unpack");
            base.run([&](VkCommandBuffer cmd)
            {
                base.barrier(cmd, image, use::colour, use::sampledInFragment);
                pass.begin(cmd);
                drawFull(cmd, scene, reader, pipeline, layer);
                pass.end(cmd);
                base.barrier(cmd, image, use::sampledInFragment, use::colour);
            });
        }
    };

    /// A kind of plain pass: which map, which images, which way.
    struct Kind
    {
        std::string  name;
        const Image* map     = nullptr;
        bool         sub     = false;
        Api          api     = Api::object;
        bool         apart   = false; // an eye a pass
        bool         flipped = false; // the viewport upside down
    };

    std::vector<Kind> kinds{{"no map"},
                            {"the same again"},
                            {"no map, two passes", nullptr, false, Api::object, true},
                            {"a map of ones, subsampled", &ones, true},
                            {"circles, subsampled", &strong, true},
                            {"circles, subsampled, dynamic rendering", &strong, true, Api::dynamic},
                            {"circles, subsampled, two passes", &strong, true, Api::object, true}};

    if (whole)
    {
        kinds.push_back({"a map of ones, plain images", &ones});
        kinds.push_back({"circles, plain images", &strong});
        kinds.push_back({"circles, plain images, dynamic rendering", &strong, false, Api::dynamic});
        kinds.push_back({"circles, plain images, two passes", &strong, false, Api::object, true});
        kinds.push_back({"circles, plain images, viewport upside down", &strong, false, Api::object, false, true});
        kinds.push_back({"circles of 2x2 and 4x4, plain images", &coarse});
        kinds.push_back({"tight circles, plain images", &tight});
        kinds.push_back({"tight circles, plain images, two passes", &tight, false, Api::object, true});
    }

    kinds = withoutDynamic(base, std::move(kinds));

    const Image colour    = rig.colour({.name = "density, colour"});
    const Image depth     = rig.depth({.transient = true, .name = "density, depth"});
    const Image subColour = rig.colour({.flags = subsampled, .name = "density, subsampled colour"});
    const Image subDepth  = rig.depth({.transient = true, .flags = subsampled, .name = "density, subsampled depth"});

    /// A kind's passes and pipelines.
    struct Made
    {
        std::vector<Pass> passes;
        VkPipeline        pipeline = VK_NULL_HANDLE;
        VkPipeline        size     = VK_NULL_HANDLE;
    };

    std::vector<Made>    made;
    std::vector<Variant> variants;
    made.reserve(kinds.size());

    for (const Kind& kind : kinds)
    {
        Made& mine = made.emplace_back();

        for (uint32_t eye = 0; eye < (kind.apart ? 2u : 1u); ++eye)
        {
            PassDesc desc = rig.usual(kind.sub ? subColour : colour, kind.sub ? subDepth : depth, kind.api);

            if (kind.map != nullptr)
            {
                desc.densityMap = 2;
                desc.attachments.push_back({.image = kind.map});
            }

            if (kind.apart)
            {
                desc.viewMask = 0;

                for (Attachment& what : desc.attachments)
                {
                    what.layer = eye;
                }
            }

            mine.passes.emplace_back(base, desc);
        }

        Look size     = rig.look();
        size.frag     = "probe_passes.frag.size";
        mine.pipeline = scene.pipeline(mine.passes[0], rig.look());
        mine.size     = scene.pipeline(mine.passes[0], size);

        const auto record = [&mine, &scene, flipped = kind.flipped](VkCommandBuffer cmd, VkPipeline pipeline)
        {
            for (uint32_t view = 0; view < mine.passes.size(); ++view)
            {
                drawPass(cmd, mine.passes[view], scene, pipeline, Order::mixed, view, flipped);
            }
        };

        const Image& target = kind.sub ? subColour : colour;

        // What the fragments' sizes are, and whether each eye has its own circles.
        base.run([&](VkCommandBuffer cmd) { record(cmd, mine.size); });

        if (kind.sub)
        {
            unpack(target);
        }

        const std::array<Pixels, 2> sizes = picturesOf(base, kind.sub ? shown : target);
        const std::array<Fovea, 2>  seen{foveaOf(sizes[0], false), foveaOf(sizes[1], false)};
        const bool                  foveated = seen[0].fine < 0.9 && seen[1].fine < 0.9;
        const double                apart    = (seen[0].centreX - seen[1].centreX) / rig.eye.width;
        const std::string detail = textOf("left %s; right %s; the fine parts' middles %.3f of the width apart, at %.0f and %.0f of the height",
                                          fragmentSizes(sizes[0]).c_str(),
                                          fragmentSizes(sizes[1]).c_str(),
                                          apart,
                                          seen[0].centreY,
                                          seen[1].centreY);

        if (kind.map != nullptr && kind.map != &ones)
        {
            check("density: works, " + kind.name, foveated, "%s", detail.c_str());

            // (The Quest's driver gives each tile one density. A pass of one view has tiles so large, two by four, that
            // circles 15% of the width apart can come out the same.)
            if (kind.apart)
            {
                value("density, " + kind.name, detail);
            }
            else
            {
                check("density: a map for each eye, " + kind.name, apart > 0.05, "%s", detail.c_str());
            }

            base.savePng("passes_density_" + std::to_string(made.size()), sizes[0]);
        }
        else if (kind.map == &ones)
        {
            fault("density: a map that asks for nothing is noticed", !foveated, "%s: %s", kind.name.c_str(), detail.c_str());
        }

        variants.push_back({kind.name, [&mine, record](VkCommandBuffer cmd) { record(cmd, mine.pipeline); }});

        double fragments = 0.0;

        for (uint32_t view = 0; view < mine.passes.size(); ++view)
        {
            fragments += rig.counter.count(mine.passes[view],
                                           [&](VkCommandBuffer cmd)
            {
                vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, mine.pipeline);
                scene.bind(cmd);
                scene.drawOpaque(cmd, Order::mixed, view);
            });
        }

        value("density, fragments shaded, " + kind.name, fragments * 1e-6, "million");
        mine.passes[0].describe("density, " + kind.name);
    }

    base.measure("density", variants);

    // What the driver makes of a map's numbers: the same one everywhere.
    if (whole)
    {
        for (const uint8_t number :
             {uint8_t{255}, uint8_t{191}, uint8_t{128}, uint8_t{100}, uint8_t{64}, uint8_t{32}, uint8_t{16}, uint8_t{1}})
        {
            const Image even = makeDensityMap(rig, {}, number);
            PassDesc    desc = rig.usual(colour, depth);
            desc.densityMap  = 2;
            desc.attachments.push_back({.image = &even});
            const Pass pass{base, desc};
            Look       size           = rig.look();
            size.frag                 = "probe_passes.frag.size";
            const VkPipeline pipeline = scene.pipeline(pass, size);
            base.run([&](VkCommandBuffer cmd) { drawPass(cmd, pass, scene, pipeline); });
            value(textOf("density, fragments of a map of %.3f", number / 255.0),
                  fragmentSizes(base.readImage(colour, use::colour)));
        }
    }

    checkInTile(base, "density, depth", depth);
    checkInTile(base, "density, subsampled depth", subDepth);

    // With steps that read the tile, and moved.
    struct FinishKind
    {
        std::string             name;
        FinishOptions           options;
        std::vector<VkOffset2D> offsets;
    };

    const Image             movableMap = makeDensityMap(rig, Circles{}, 255, movable);
    std::vector<FinishKind> finishKinds{{"no map", {}, {}}, {"the same again", {}, {}}};

    for (const bool sub : {true, false})
    {
        if (!sub && !whole)
        {
            continue;
        }

        const VkImageCreateFlags flags = sub ? subsampled : 0;
        const std::string        which = sub ? ", subsampled" : ", plain images";
        finishKinds.push_back({"reads colour" + which, {.map = &strong, .flags = flags}, {}});
        finishKinds.push_back({"over the same image" + which, {.sameImage = true, .map = &strong, .flags = flags}, {}});
        finishKinds.push_back({"reads colour and depth" + which, {.withDepth = true, .map = &strong, .flags = flags}, {}});
        finishKinds.push_back({"reads colour, tight circles" + which, {.map = &tight, .flags = flags}, {}});

        if (base.has("fragmentDensityMapOffset"))
        {
            const FinishOptions options{.map = &movableMap, .offsets = true, .flags = flags | movable};
            finishKinds.push_back({"can be moved" + which, options, {}});
            finishKinds.push_back({"moved" + which, options, {{160, 0}, {-160, 80}}});
        }
    }

    std::map<VkImageCreateFlags, Image>  targets;
    std::vector<std::unique_ptr<Finish>> finishes;
    std::vector<Variant>                 finishVariants;

    for (const VkImageCreateFlags flags : {VkImageCreateFlags{0}, subsampled, movable, subsampled | movable})
    {
        if ((flags & movable) == 0 || base.has("fragmentDensityMapOffset"))
        {
            targets[flags] = rig.colour({.flags = flags, .name = "density, finished"});
        }
    }

    std::map<std::string, std::array<Fovea, 2>> still; // where the circles are when they aren't moved

    for (const FinishKind& kind : finishKinds)
    {
        const Image& target = targets.at(kind.options.flags);
        const bool   sub    = (kind.options.flags & subsampled) != 0;
        finishes.push_back(makeFinish(rig, target, kind.options));
        const Finish& mine = *finishes.back();
        finishVariants.push_back({kind.name, [&](VkCommandBuffer cmd) { mine.record(cmd, base, scene, kind.offsets); }});

        if (kind.options.map == nullptr)
        {
            continue;
        }

        FinishOptions sizeOptions           = kind.options;
        sizeOptions.frag                    = "probe_passes.frag.size";
        const std::unique_ptr<Finish> sized = makeFinish(rig, target, sizeOptions);
        base.run([&](VkCommandBuffer cmd) { sized->record(cmd, base, scene, kind.offsets); });

        if (sub)
        {
            unpack(target);
        }

        const std::array<Pixels, 2> sizes = picturesOf(base, sub ? shown : target);
        const std::array<Fovea, 2>  seen{foveaOf(sizes[0], true), foveaOf(sizes[1], true)};
        base.savePng("passes_density_finish_" + std::to_string(finishes.size()), sizes[0]);

        // (the fog of the kind that reads the depth changes the colours: its corner is judged alone)
        const bool foveated = seen[0].cornerCoarse && seen[1].cornerCoarse && seen[0].fine < 0.9 && seen[1].fine < 0.9;
        check("density: works with a step that " + kind.name,
              foveated && (kind.options.withDepth || seen[0].fine > 0.1),
              "fine %.3f and %.3f, middles at %.0f %.0f and %.0f %.0f",
              seen[0].fine,
              seen[1].fine,
              seen[0].centreX,
              seen[0].centreY,
              seen[1].centreX,
              seen[1].centreY);
        checkInTile(base, "density, the colour a step reads, " + kind.name, mine.scene);

        const std::string which = sub ? "subsampled" : "plain images";

        if (kind.options.offsets && kind.offsets.empty())
        {
            still[which] = seen;
        }
        else if (kind.options.offsets)
        {
            const std::array<Fovea, 2>& before = still.at(which);
            Line{"value"}
                .add("name", "density, moved by an offset, " + which)
                .add("value", seen[0].centreX - before[0].centreX)
                .add("unit", "pixels")
                .add("left_y", seen[0].centreY - before[0].centreY)
                .add("right_x", seen[1].centreX - before[1].centreX)
                .add("right_y", seen[1].centreY - before[1].centreY)
                .add("asked", "160 0 and -160 80");
        }
    }

    base.measure("density with a finishing step", finishVariants);
}

constexpr Use rateUse{VK_PIPELINE_STAGE_2_FRAGMENT_SHADING_RATE_ATTACHMENT_BIT_KHR,
                      VK_ACCESS_2_FRAGMENT_SHADING_RATE_ATTACHMENT_READ_BIT_KHR,
                      VK_IMAGE_LAYOUT_FRAGMENT_SHADING_RATE_ATTACHMENT_OPTIMAL_KHR};

/// A shading rate attachment with the density map's circles: 1x1, 2x2, 4x4 (a device without 4x4 takes less).
[[nodiscard]] Image makeRateMap(Rig& rig)
{
    const VkExtent2D texel  = rig.base.shadingRateProperties.maxFragmentShadingRateAttachmentTexelSize;
    const uint32_t   width  = (rig.eye.width + texel.width - 1) / texel.width;
    const uint32_t   height = (rig.eye.height + texel.height - 1) / texel.height;
    const Image      map    = rig.base.makeImage(
        {.format = VK_FORMAT_R8_UINT,
         .width  = width,
         .height = height,
         .layers = 2,
         .usage  = VK_IMAGE_USAGE_FRAGMENT_SHADING_RATE_ATTACHMENT_BIT_KHR | copyTarget,
         .name   = "rate map"});
    for (uint32_t eye = 0; eye < 2; ++eye)
    {
        std::vector<uint8_t> data;

        for (uint32_t y = 0; y < height; ++y)
        {
            for (uint32_t x = 0; x < width; ++x)
            {
                const uint32_t ring = std::min(ringAt(Circles{},
                                                      eye,
                                                      (static_cast<float>(x) + 0.5f) / static_cast<float>(width),
                                                      (static_cast<float>(y) + 0.5f) / static_cast<float>(height)),
                                               2u);
                data.push_back(static_cast<uint8_t>(ring << 2 | ring));
            }
        }

        rig.base.writeImage(map, data.data(), data.size(), eye == 0 ? use::nothing : rateUse, rateUse, {.layer = eye});
    }

    return map;
}

/// The pipeline's rate, and whether an attachment's takes its place.
[[nodiscard]] VkPipelineFragmentShadingRateStateCreateInfoKHR rateState(uint32_t size, bool attachment)
{
    return VkPipelineFragmentShadingRateStateCreateInfoKHR{.sType = VK_STRUCTURE_TYPE_PIPELINE_FRAGMENT_SHADING_RATE_STATE_CREATE_INFO_KHR,
                                                           .fragmentSize = {size, size},
                                                           .combinerOps = {VK_FRAGMENT_SHADING_RATE_COMBINER_OP_KEEP_KHR,
                                                                           attachment
                                                                               ? VK_FRAGMENT_SHADING_RATE_COMBINER_OP_REPLACE_KHR
                                                                               : VK_FRAGMENT_SHADING_RATE_COMBINER_OP_KEEP_KHR}};
}

/// What a chain's passes are made of.
struct ChainKind
{
    std::string name;
    bool        smokeStep  = false; // else the smoke is in the first step and reads nothing
    bool        finishStep = false; // over the same image
    bool        apart      = false; // an eye a pass
    bool        pushed     = false; // the finish's input is a pushed descriptor
    bool        marks      = false; // the smoke writes the stencil too
    bool        map        = false; // a density map
    bool        rate       = false; // a shading rate map; the finish is at full rate
    bool        ownDepth   = false; // with apart: each eye has a depth image of its own, not a layer of one
    bool        alone      = false; // with apart: the eyes are told to wait neither for each other nor for earlier passes
};

/// The scene, smoke over it that reads its depth, and a finish that reads its colour, as DESIGN.md has the Quest's eye.
class Chain
{
public:
    /// One pass; a kind has one, or one for each eye.
    struct Part
    {
        std::optional<Pass> pass;
        Reader              smokeReader;
        Reader              finishReader;
        VkPipeline          solid  = VK_NULL_HANDLE;
        VkPipeline          smoke  = VK_NULL_HANDLE;
        VkPipeline          finish = VK_NULL_HANDLE;
    };

    struct Made
    {
        ChainKind         kind;
        Image             depth;
        Image             secondDepth; // with ownDepth: the second eye's
        std::vector<Part> parts;
    };

    explicit Chain(Rig& theRig) :
        hasMap{theRig.base.has("fragmentDensityMapNonSubsampledImages")},
        hasRate{theRig.base.has("attachmentFragmentShadingRate")},
        target{theRig.colour({.name = "chain, colour"})},
        rig{theRig},
        map{hasMap    ? makeDensityMap(rig, Circles{})
            : hasRate ? makeRateMap(rig)
                      : Image{}}
    {
        if (rig.base.has("VK_KHR_push_descriptor"))
        {
            // The same set of the finish's, pushed.
            const VkDescriptorSetLayout set = rig.base.makeSetLayout({{.binding = 0,
                                                                       .type    = VK_DESCRIPTOR_TYPE_INPUT_ATTACHMENT,
                                                                       .stages  = VK_SHADER_STAGE_FRAGMENT_BIT}},
                                                                     VK_DESCRIPTOR_SET_LAYOUT_CREATE_PUSH_DESCRIPTOR_BIT_KHR);
            pushedLayout = rig.base.makePipelineLayout({rig.scene().viewLayout, set}, pushBytes);
        }
    }

    [[nodiscard]] std::unique_ptr<Made> make(const ChainKind& kind) const
    {
        std::unique_ptr<Made> made = std::make_unique<Made>();
        made->kind                 = kind;
        made->depth                = rig.depth({.transient = true, .name = "chain, depth"});
        made->parts.resize(kind.apart ? 2 : 1);

        if (kind.ownDepth)
        {
            made->secondDepth = rig.depth({.transient = true, .name = "chain, second depth"});
        }

        for (uint32_t eye = 0; eye < made->parts.size(); ++eye)
        {
            fill(*made, eye);
        }

        return made;
    }

    /// The first step's opaque draws, inside the pass.
    void drawScene(VkCommandBuffer cmd, const Made& made, uint32_t eye) const
    {
        vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, made.parts[eye].solid);
        rig.scene().bind(cmd);
        rig.scene().drawOpaque(cmd, Order::mixed, eye);
    }

    /// The smoke and the finish, in the pass's steps for them.
    void drawRest(VkCommandBuffer cmd, const Made& made, uint32_t eye) const
    {
        const Scene&     scene = rig.scene();
        const ChainKind& kind  = made.kind;
        const Part&      part  = made.parts[eye];

        if (kind.smokeStep)
        {
            const std::array<VkDescriptorSet, 2> sets{scene.viewSet, part.smokeReader.set};
            part.pass->next(cmd);
            scene.bind(cmd);
            vkCmdBindDescriptorSets(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, part.smokeReader.layout, 0, 2, sets.data(), 0, nullptr);
        }

        vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, part.smoke);
        scene.drawBlended(cmd, eye);

        if (kind.finishStep)
        {
            part.pass->next(cmd);
        }

        if (kind.finishStep && kind.pushed)
        {
            const VkDescriptorImageInfo info{.imageView = part.pass->viewOf(0), .imageLayout = part.pass->layoutIn(1, 0)};
            const VkWriteDescriptorSet write{.sType           = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,
                                             .descriptorCount = 1,
                                             .descriptorType  = VK_DESCRIPTOR_TYPE_INPUT_ATTACHMENT,
                                             .pImageInfo      = &info};
            const Push                 push{};
            vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, part.finish);
            vkCmdBindDescriptorSets(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, pushedLayout, 0, 1, &scene.viewSet, 0, nullptr);
            vkCmdPushDescriptorSetKHR(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, pushedLayout, 1, 1, &write);
            vkCmdPushConstants(cmd, pushedLayout, VK_SHADER_STAGE_ALL, 0, sizeof(push), &push);
            vkCmdDraw(cmd, 3, 1, 0, 0);
        }
        else if (kind.finishStep)
        {
            drawFull(cmd, scene, part.finishReader, part.finish);
        }
    }

    /// All of a kind's passes, with `between` recorded between two of them.
    void draw(VkCommandBuffer cmd, const Made& made, const std::function<void(VkCommandBuffer)>& between = {}) const
    {
        for (uint32_t eye = 0; eye < made.parts.size(); ++eye)
        {
            if (eye > 0 && between)
            {
                between(cmd);
            }

            made.parts[eye].pass->begin(cmd);
            drawScene(cmd, made, eye);
            drawRest(cmd, made, eye);
            made.parts[eye].pass->end(cmd);
        }
    }

    const bool  hasMap;
    const bool  hasRate; // (never both)
    const Image target;

private:
    void fill(Made& made, uint32_t eye) const
    {
        Base&            base       = rig.base;
        const Scene&     scene      = rig.scene();
        const ChainKind& kind       = made.kind;
        Part&            part       = made.parts[eye];
        const Image&     depthImage = made.kind.ownDepth && eye == 1 ? made.secondDepth : made.depth;
        PassDesc         desc       = rig.usual(target, depthImage);

        const VkPipelineFragmentShadingRateStateCreateInfoKHR byMap = rateState(1, true);
        const VkPipelineFragmentShadingRateStateCreateInfoKHR full  = rateState(1, false);

        if (kind.smokeStep)
        {
            desc.steps.push_back({.colours = {0}, .depth = 1, .depthReadOnly = true, .marks = kind.marks, .inputs = {1}});
        }

        if (kind.finishStep)
        {
            desc.steps.push_back({.colours = {0}, .inputs = {0}});
        }

        if (kind.map || kind.rate)
        {
            (kind.map ? desc.densityMap : desc.rateMap) = 2;
            desc.rateTexel = base.shadingRateProperties.maxFragmentShadingRateAttachmentTexelSize;
            desc.attachments.push_back({.image = &map});
        }

        if (kind.apart)
        {
            desc.viewMask = 0;
            desc.alone    = kind.alone;

            for (Attachment& what : desc.attachments)
            {
                what.layer = eye;
            }
        }

        part.pass.emplace(base, desc);
        Look solid = rig.look();
        solid.next = kind.rate ? &byMap : nullptr;
        part.solid = scene.pipeline(*part.pass, solid);

        Look smoke{.frag = "probe_passes_soft.frag", .blend = alphaBlend(), .depthWrite = false};
        smoke.next = solid.next;

        if (kind.smokeStep)
        {
            const VkImageView depth = base.makeView(depthImage,
                                                    {.aspect    = VK_IMAGE_ASPECT_DEPTH_BIT,
                                                     .baseLayer = eye,
                                                     .layers    = kind.apart ? 1u : 2u});
            part.smokeReader        = makeReader(base, scene, {{depth, part.pass->layoutIn(1, 1)}}, VK_NULL_HANDLE);
            smoke.frag              = "probe_passes_soft.frag.tile";
            smoke.layout            = part.smokeReader.layout;
            smoke.marks             = kind.marks;
        }

        part.smoke = scene.pipeline(*part.pass, smoke, kind.smokeStep ? 1 : 0);

        if (kind.finishStep)
        {
            const uint32_t step = kind.smokeStep ? 2 : 1;
            part.finishReader = kind.pushed
                                    ? Reader{pushedLayout}
                                    : makeReader(base, scene, {{part.pass->viewOf(0), part.pass->layoutIn(step, 0)}}, VK_NULL_HANDLE);
            part.finish = makeFull(base, *part.pass, step, part.finishReader, "probe_passes_finish.frag", kind.rate ? &full : nullptr);
        }
    }

    Rig&             rig;
    const Image      map;
    VkPipelineLayout pushedLayout = VK_NULL_HANDLE;
};

void testChain(Rig& rig)
{
    Base&       base = rig.base;
    const Chain chain{rig};
    const Chain earlier{rig}; // (with images of its own: a pass that is told to wait for nothing may start beside it)

    std::vector<ChainKind> kinds{{"one step"},
                                 {"the same again"},
                                 {"smoke in a second step", true},
                                 {"smoke in a second step, writes the stencil", true, false, false, false, true},
                                 {"finish in a second step", false, true},
                                 {"finish in a second step, its input pushed", false, true, false, true},
                                 {"smoke and finish: three steps", true, true},
                                 {"one step, two passes", false, false, true},
                                 {"smoke and finish: three steps, two passes", true, true, true},
                                 {.name = "one step, two passes that don't wait", .apart = true, .alone = true},
                                 {.name       = "smoke and finish: three steps, two passes that don't wait",
                                  .smokeStep  = true,
                                  .finishStep = true,
                                  .apart      = true,
                                  .alone      = true}};

    if (chain.hasMap || chain.hasRate)
    {
        const std::vector<ChainKind> plain = kinds;

        for (const size_t i : {0u, 2u, 4u, 6u, 7u, 8u, 9u, 10u})
        {
            kinds.push_back(plain[i]);
            kinds.back().name += chain.hasMap ? ", density map" : ", shading rate map";
            kinds.back().map  = chain.hasMap;
            kinds.back().rate = !chain.hasMap;
        }
    }

    // The smoke that writes the stencil while it reads the depth: the layer (1.4 series) calls the draw's read of the depth
    // a hazard with the draw before it. Those draws write the stencil alone (depth writes are off, the layout says so), and
    // the same step without the stencil is clean, so it takes a write of one aspect for one of both. Expected, and counted.
    const ExpectMessages stencilForDepth{base, "VK_IMAGE_LAYOUT_DEPTH_READ_ONLY_STENCIL_ATTACHMENT_OPTIMAL"};

    // Each kind has a one step pass before it, in its time too: a pass that reads its depth can cost the next one that
    // does its early depth rejection (section "follow"), and the order is shuffled.
    const std::unique_ptr<Chain::Made>        settle = earlier.make({"settle"});
    std::vector<std::unique_ptr<Chain::Made>> made;
    std::vector<Variant>                      variants;

    for (const ChainKind& kind : kinds)
    {
        const Chain::Made& mine = *made.emplace_back(chain.make(kind));
        mine.parts[0].pass->describe("chain, " + kind.name);
        variants.push_back({kind.name,
                            [&](VkCommandBuffer cmd)
        {
            earlier.draw(cmd, *settle);
            chain.draw(cmd, mine);
        }});
    }

    variants.push_back({"nothing after the pass before", [&](VkCommandBuffer cmd) { earlier.draw(cmd, *settle); }});
    const std::vector<Timing> timings = base.measure("chain and a pass before", variants);
    const double              before  = timings.back().gpuUs.median;
    const double              one     = timings[0].gpuUs.median - before;

    for (size_t i = 0; i < kinds.size() && one > 0.0; ++i)
    {
        const double own = timings[i].gpuUs.median - before;
        Line{"value"}.add("name", "chain, " + kinds[i].name).add("value", own).add("unit", "us").add("of_one_step", own / one);
    }

    const auto picture = [&](size_t kind)
    {
        base.run(variants[kind].record);
        return picturesOf(base, chain.target);
    };

    const std::array<Pixels, 2> soft  = picture(2);
    const std::array<Pixels, 2> three = picture(6);
    checkSame("chain: writing the stencil gives the same picture", soft, picture(3));
    checkSame("chain: a pushed input gives the same picture", picture(4), picture(5));
    checkSame("chain: three steps in two passes give the same picture", three, picture(8));
    checkSame("chain: two passes that don't wait give the same picture", three, picture(10));
    value("chain, messages of the layer about the stencil written while the depth is read",
          static_cast<double>(stencilForDepth.count()));
    const Difference unfinished = differenceOf(soft, three);
    fault("chain: a missing finish is noticed", unfinished.count > 0, "%u texels", unfinished.count);
    base.savePng("passes_chain", three[0]);

    for (size_t i = 0; i < kinds.size(); ++i)
    {
        checkInTile(base, "chain, depth, " + kinds[i].name, made[i]->depth);
    }
}


////////////////////////////////////////////////////////////
// follow

void testFollow(Rig& rig)
{
    Base&       base = rig.base;
    const Chain chain{rig};

    const auto                         make = [&](const ChainKind& kind) { return chain.make(kind); };
    const std::unique_ptr<Chain::Made> one  = make({"one step"});
    const std::array                   reads{make({"reads depth", true}), make({"reads depth", true})};
    const std::array                   marks{make({"writes the stencil", true, false, false, false, true}),
                                             make({"writes the stencil", true, false, false, false, true})};
    const std::unique_ptr<Chain::Made> oneApart   = make({"one step, two passes", false, false, true});
    const std::unique_ptr<Chain::Made> three      = make({"three steps", true, true});
    const std::unique_ptr<Chain::Made> threeApart = make({"three steps, two passes", true, true, true});
    const std::unique_ptr<Chain::Made> threeOwn   = make(
        {.name       = "three steps, two passes, a depth image each",
         .smokeStep  = true,
         .finishStep = true,
         .apart      = true,
         .ownDepth   = true});
    const std::unique_ptr<Chain::Made>
        mapped = chain.hasMap ? make({"three steps, density map", true, true, false, false, false, true}) : nullptr;
    const std::unique_ptr<Chain::Made>
        mappedApart = chain.hasMap ? make({"three steps, two passes, density map", true, true, true, false, false, true})
                                   : nullptr;

    // What may stand between two passes: a barrier over everything, or a pass of 64x64 pixels and one draw.
    const Image                        smallColour = rig.colour({.name = "follow, small colour"});
    const Image                        smallDepth  = rig.depth({.transient = true, .name = "follow, small depth"});
    std::array<std::optional<Pass>, 2> smallPasses;
    std::array<VkPipeline, 2>          smallPipelines{};

    for (const bool withDepth : {false, true})
    {
        PassDesc desc = rig.usual(smallColour, smallDepth);
        desc.size     = {64, 64};
        desc.viewMask = 0;

        if (!withDepth)
        {
            desc.attachments.pop_back();
            desc.steps[0].depth.reset();
        }

        smallPasses[withDepth].emplace(base, desc);
        Look look                 = rig.look();
        look.depthTest            = withDepth;
        look.depthWrite           = withDepth;
        smallPipelines[withDepth] = rig.scene().pipeline(*smallPasses[withDepth], look);
    }

    using Draws = std::function<void(VkCommandBuffer)>;

    const auto small = [&](bool withDepth) -> Draws
    {
        return [&, withDepth](VkCommandBuffer cmd)
        {
            smallPasses[withDepth]->begin(cmd);
            vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, smallPipelines[withDepth]);
            rig.scene().bind(cmd);
            rig.scene().drawOpaque(cmd, Order::mixed, 0, 0, 1);
            smallPasses[withDepth]->end(cmd);
        };
    };

    const Draws barrier = [](VkCommandBuffer cmd)
    {
        const VkMemoryBarrier2 all{.sType         = VK_STRUCTURE_TYPE_MEMORY_BARRIER_2,
                                   .srcStageMask  = VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT,
                                   .srcAccessMask = VK_ACCESS_2_MEMORY_WRITE_BIT,
                                   .dstStageMask  = VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT,
                                   .dstAccessMask = VK_ACCESS_2_MEMORY_READ_BIT | VK_ACCESS_2_MEMORY_WRITE_BIT};
        const VkDependencyInfo info{.sType              = VK_STRUCTURE_TYPE_DEPENDENCY_INFO,
                                    .memoryBarrierCount = 1,
                                    .pMemoryBarriers    = &all};
        vkCmdPipelineBarrier2(cmd, &info);
    };

    // Every variant starts with a one step pass, which leaves nothing behind for the next one: the order is shuffled.
    const auto of = [&](const Chain::Made& made, const Draws& between = {}) -> Draws
    { return [&chain, &made, between](VkCommandBuffer cmd) { chain.draw(cmd, made, between); }; };

    const auto row = [&](std::vector<Draws> what) -> Draws
    {
        return [&chain, first = one.get(), what = std::move(what)](VkCommandBuffer cmd)
        {
            chain.draw(cmd, *first);

            for (const Draws& draws : what)
            {
                draws(cmd);
            }
        };
    };

    std::vector<Variant>
        variants{{"reads its depth", row({of(*reads[0])})},
                 {"the same again", row({of(*reads[0])})},
                 {"only the pass before", row({})},
                 {"reads, reads", row({of(*reads[0]), of(*reads[1])})},
                 {"reads, one step, reads", row({of(*reads[0]), of(*one), of(*reads[1])})},
                 {"reads, reads, one step", row({of(*reads[0]), of(*reads[1]), of(*one)})},
                 {"reads, a barrier, reads", row({of(*reads[0]), barrier, of(*reads[1])})},
                 {"reads, a small pass, reads", row({of(*reads[0]), small(false), of(*reads[1])})},
                 {"reads, a small pass with depth, reads", row({of(*reads[0]), small(true), of(*reads[1])})},
                 {"reads and marks", row({of(*marks[0])})},
                 {"reads and marks, reads and marks", row({of(*marks[0]), of(*marks[1])})},
                 {"one step, an eye a pass", row({of(*oneApart)})},
                 {"three steps", row({of(*three)})},
                 {"three steps, an eye a pass", row({of(*threeApart)})},
                 {"three steps, an eye a pass, a depth image each", row({of(*threeOwn)})},
                 {"three steps, an eye a pass, a barrier between", row({of(*threeApart, barrier)})},
                 {"three steps, an eye a pass, a small pass between", row({of(*threeApart, small(false))})},
                 {"three steps, an eye a pass, a small pass with depth between", row({of(*threeApart, small(true))})}};

    if (chain.hasMap)
    {
        variants.push_back({"three steps, density map", row({of(*mapped)})});
        variants.push_back({"three steps, density map, an eye a pass", row({of(*mappedApart)})});
        variants.push_back({"three steps, density map, an eye a pass, a small pass with depth between",
                            row({of(*mappedApart, small(true))})});
    }

    const std::vector<Timing> timings = base.measure("follow", variants);
    const double              before  = timings[2].gpuUs.median;

    for (const Timing& timing : timings)
    {
        value("follow, without the pass before, " + timing.name, timing.gpuUs.median - before, "us");
    }

    // The scene's fragments in the second of two passes: more of them are shaded when the early rejection is lost.
    const auto shaded = [&](const Chain::Made& made, uint32_t eye, const Draws& earlier)
    {
        return rig.counter.count(*made.parts[eye].pass, [&](VkCommandBuffer cmd) {
            chain.drawScene(cmd, made, eye);
        }, false, earlier, [&](VkCommandBuffer cmd) { chain.drawRest(cmd, made, eye); });
    };

    const auto firstEyeOf = [&](const Chain::Made& made) -> Draws
    {
        return [&](VkCommandBuffer cmd)
        {
            chain.draw(cmd, *one);
            made.parts[0].pass->begin(cmd);
            chain.drawScene(cmd, made, 0);
            chain.drawRest(cmd, made, 0);
            made.parts[0].pass->end(cmd);
        };
    };

    const Draws firstEye = firstEyeOf(*threeApart);

    const auto tell = [&](const char* name, double fragments)
    { value(textOf("follow, the scene's fragments, %s", name), fragments / 1e6, "million"); };

    tell("a pass that reads its depth", shaded(*reads[1], 0, row({})));
    tell("a pass that reads its depth, after another", shaded(*reads[1], 0, row({of(*reads[0])})));
    tell("the first eye's pass", shaded(*threeApart, 0, row({})));
    tell("the second eye's pass", shaded(*threeApart, 1, firstEye));
    tell("the second eye's pass, a depth image each", shaded(*threeOwn, 1, firstEyeOf(*threeOwn)));
    tell("the second eye's pass, a small pass with depth between",
         shaded(*threeApart,
                1,
                [&](VkCommandBuffer cmd)
    {
        firstEye(cmd);
        small(true)(cmd);
    }));
}


void testRate(Rig& rig)
{
    Base&        base  = rig.base;
    const Scene& scene = rig.scene();

    if (!base.has("attachmentFragmentShadingRate"))
    {
        value("rate", "the device has no shading rate attachments switched on (--with=VK_KHR_fragment_shading_rate)");
        return;
    }

    const VkPhysicalDeviceFragmentShadingRatePropertiesKHR& limits = base.shadingRateProperties;
    const VkExtent2D                                        texel  = limits.maxFragmentShadingRateAttachmentTexelSize;

    uint32_t count = 0;
    PROBE_VK(vkGetPhysicalDeviceFragmentShadingRatesKHR(base.gpu, &count, nullptr));
    std::vector<VkPhysicalDeviceFragmentShadingRateKHR>
        rates(count, {.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FRAGMENT_SHADING_RATE_KHR});
    PROBE_VK(vkGetPhysicalDeviceFragmentShadingRatesKHR(base.gpu, &count, rates.data()));
    std::string list;

    for (const VkPhysicalDeviceFragmentShadingRateKHR& rate : rates)
    {
        list += textOf("%ux%u ", rate.fragmentSize.width, rate.fragmentSize.height);
    }

    Line{"value"}
        .add("name", "shading rates")
        .add("value", list)
        .add("texel_min",
             textOf("%ux%u",
                    limits.minFragmentShadingRateAttachmentTexelSize.width,
                    limits.minFragmentShadingRateAttachmentTexelSize.height))
        .add("texel_max", textOf("%ux%u", texel.width, texel.height))
        .add("layered", limits.layeredShadingRateAttachments == VK_TRUE)
        .add("with_sample_mask", limits.fragmentShadingRateWithSampleMask == VK_TRUE)
        .add("non_trivial_combiners", limits.fragmentShadingRateNonTrivialCombinerOps == VK_TRUE);

    const Image colour = rig.colour({.name = "rate, colour"});
    const Image map    = makeRateMap(rig);
    const Image depth  = rig.depth({.transient = true, .name = "rate, depth"});

    const std::array<VkPipelineFragmentShadingRateStateCreateInfoKHR, 3>
        states{rateState(1, false), rateState(2, false), rateState(1, true)};

    struct Kind
    {
        const char* name;
        int         state = -1; // none
        bool        map   = false;
        Api         api   = Api::object;
        bool        apart = false;
    };

    const std::vector<Kind> kinds = withoutDynamic<Kind>(
        base,
        {{"no rates"},
         {"the same again"},
         {"no rates, two passes", -1, false, Api::object, true},
         {"rate 1x1 of the pipeline", 0},
         {"rate 2x2 of the pipeline", 1},
         {"circles", 2, true},
         {"circles, dynamic rendering", 2, true, Api::dynamic},
         {"circles, two passes", 2, true, Api::object, true}});

    struct Made
    {
        std::vector<Pass> passes;
        VkPipeline        pipeline = VK_NULL_HANDLE;
    };

    std::vector<Made>    made;
    std::vector<Variant> variants;
    made.reserve(kinds.size());

    for (const Kind& kind : kinds)
    {
        Made& mine = made.emplace_back();

        for (uint32_t eye = 0; eye < (kind.apart ? 2u : 1u); ++eye)
        {
            PassDesc desc = rig.usual(colour, depth, kind.api);

            if (kind.map)
            {
                desc.rateMap   = 2;
                desc.rateTexel = texel;
                desc.attachments.push_back({.image = &map});
            }

            if (kind.apart)
            {
                desc.viewMask = 0;

                for (Attachment& what : desc.attachments)
                {
                    what.layer = eye;
                }
            }

            mine.passes.emplace_back(base, desc);
        }

        Look look               = rig.look();
        look.next               = kind.state >= 0 ? &states[static_cast<size_t>(kind.state)] : nullptr;
        mine.pipeline           = scene.pipeline(mine.passes[0], look);
        look.frag               = "probe_passes.frag.rate";
        const VkPipeline size   = scene.pipeline(mine.passes[0], look);
        const auto       record = [&scene, &mine](VkCommandBuffer cmd, VkPipeline pipeline)
        {
            for (uint32_t view = 0; view < mine.passes.size(); ++view)
            {
                drawPass(cmd, mine.passes[view], scene, pipeline, Order::mixed, view);
            }
        };
        variants.push_back({kind.name, [&mine, record](VkCommandBuffer cmd) { record(cmd, mine.pipeline); }});

        base.run([&](VkCommandBuffer cmd) { record(cmd, size); });
        const std::array<Pixels, 2> sizes = picturesOf(base, colour);
        const std::array<Fovea, 2>  seen{foveaOf(sizes[0], false), foveaOf(sizes[1], false)};
        const double                apart = (seen[0].centreX - seen[1].centreX) / rig.eye.width;
        const bool foveated = seen[0].fine < 0.9 && seen[0].fine > 0.05 && seen[0].cornerCoarse && seen[1].cornerCoarse;

        if (kind.map)
        {
            check(textOf("rate: works, %s", kind.name),
                  foveated && apart > 0.05,
                  "fine %.3f and %.3f, 3 pixels and more %.3f, circles %.3f of the width apart",
                  seen[0].fine,
                  seen[1].fine,
                  seen[0].coarse,
                  apart);
        }
        else if (kind.state == 0)
        {
            fault("rate: a pass without circles is noticed", !foveated, "fine %.3f", seen[0].fine);
        }

        double fragments = 0.0;

        for (uint32_t view = 0; view < mine.passes.size(); ++view)
        {
            fragments += rig.counter.count(mine.passes[view],
                                           [&](VkCommandBuffer cmd)
            {
                vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, mine.pipeline);
                scene.bind(cmd);
                scene.drawOpaque(cmd, Order::mixed, view);
            });
        }

        value(textOf("rate, fragments shaded, %s", kind.name), fragments * 1e-6, "million");
    }

    base.measure("rate", variants);
}


////////////////////////////////////////////////////////////
// lrz

void testLrz(Rig& rig)
{
    Base&        base  = rig.base;
    const Scene& scene = rig.scene();

    const Image colour = rig.colour({.name = "lrz, colour"});
    const Image depth  = rig.depth({.transient = true, .name = "lrz, depth"});

    // --eyes=1: the left eye in a pass of one view, as the two passes of an eye each have it.
    const bool oneEye = base.option("eyes", 2) == 1;
    PassDesc   shape  = rig.usual(colour, depth);

    if (oneEye)
    {
        shape.viewMask             = 0;
        shape.attachments[0].layer = shape.attachments[1].layer = 0;
        base.run([&](VkCommandBuffer cmd) { base.barrier(cmd, colour, use::nothing, use::colour); }); // (both are looked at)
    }

    const Pass pass{base, shape};

    const auto with = [&](const std::function<void(Look&)>& change)
    {
        Look look = rig.look();
        change(look);
        return scene.pipeline(pass, look);
    };

    VkPipelineColorBlendAttachmentState oneZero = opaque();
    oneZero.blendEnable                         = VK_TRUE;
    oneZero.srcColorBlendFactor = oneZero.srcAlphaBlendFactor = VK_BLEND_FACTOR_ONE;
    VkPipelineColorBlendAttachmentState noAlpha               = opaque();
    noAlpha.colorWriteMask &= ~VkFlags{VK_COLOR_COMPONENT_A_BIT};

    const VkPipeline plain        = with([](Look&) {});
    const VkPipeline noTest       = with([](Look& look) { look.depthTest = look.depthWrite = false; });
    const VkPipeline depthOnly    = with([](Look& look) { look.frag.clear(); });
    const VkPipeline afterDepth   = with([](Look& look) { look.depthWrite = false; });
    const VkPipeline blendOne     = with([&](Look& look) { look.blend = oneZero; });
    const VkPipeline blendAlpha   = with([](Look& look) { look.blend = alphaBlend(); });
    const VkPipeline marks        = with([](Look& look) { look.marks = true; });
    const VkPipeline discards     = with([](Look& look) { look.frag = "probe_passes.frag.discard"; });
    const VkPipeline writesDepth  = with([](Look& look) { look.frag = "probe_passes.frag.depth"; });
    const VkPipeline onlyFarther  = with([](Look& look) { look.frag = "probe_passes.frag.depthless"; });
    const VkPipeline masked       = with([&](Look& look) { look.blend = noAlpha; });
    const VkPipeline always       = with([](Look& look) { look.depthOp = VK_COMPARE_OP_ALWAYS; });
    const VkPipeline backwards    = with([](Look& look) { look.depthOp = VK_COMPARE_OP_LESS_OR_EQUAL; });
    const VkPipeline marksNothing = with([](Look& look)
    {
        look.marks     = true;
        look.marksMask = 0;
    });
    const VkPipeline marksOther   = with([](Look& look)
    {
        look.marks      = true;
        look.marksValue = 2;
    });
    const VkPipeline marksAsTold  = with([](Look& look)
    {
        look.marks   = true;
        look.dynamic = {VK_DYNAMIC_STATE_STENCIL_REFERENCE};
    });
    const VkPipeline marksKeep    = with([](Look& look)
    {
        look.marks   = true;
        look.marksOp = VK_STENCIL_OP_KEEP;
    });
    const VkPipeline marksLow     = with([](Look& look)
    {
        look.marks     = true;
        look.marksMask = 0x7F;
    });
    const VkPipeline marksHigh    = with([](Look& look)
    {
        look.marks      = true;
        look.marksMask  = 0x80;
        look.marksValue = 0x80;
    });
    const VkPipeline untested     = with([](Look& look)
    {
        look.depthOp    = VK_COMPARE_OP_ALWAYS;
        look.depthWrite = false;
    });
    const VkPipeline marksOnly    = with([](Look& look)
    {
        look.marks      = true;
        look.depthWrite = false;
    });
    const VkPipeline blendNoDepth = with([](Look& look)
    {
        look.blend      = alphaBlend();
        look.depthWrite = false;
    });

    /// What is drawn inside the pass.
    using Draws = std::function<void(VkCommandBuffer)>;

    const auto all = [&](VkPipeline pipeline, Order order = Order::farFirst) -> Draws
    {
        return [&scene, pipeline, order](VkCommandBuffer cmd)
        {
            vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, pipeline);
            scene.bind(cmd);
            scene.drawOpaque(cmd, order);
        };
    };

    // The scene with one patch (number `from`) or every tenth drawn another way.
    const auto some = [&](VkPipeline pipeline, uint32_t every, uint32_t from = 0, VkPipeline others = VK_NULL_HANDLE) -> Draws
    {
        return [&scene, plain = others != VK_NULL_HANDLE ? others : plain, pipeline, every, from](VkCommandBuffer cmd)
        {
            vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, plain);
            scene.bind(cmd);

            for (uint32_t i = 0; i < Scene::opaqueDraws; ++i)
            {
                const bool other = i % every == from;

                if (other || i % every == (from + 1) % every)
                {
                    vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, other ? pipeline : plain);
                }

                scene.draw(cmd, i);
            }
        };
    };

    const Draws depthFirst = [&](VkCommandBuffer cmd)
    {
        all(depthOnly)(cmd);
        all(afterDepth)(cmd);
    };

    // One pipeline, the value from the command buffer: 1, and 2 for the first draw alone.
    const Draws toldFirst = [&](VkCommandBuffer cmd)
    {
        vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, marksAsTold);
        scene.bind(cmd);
        vkCmdSetStencilReference(cmd, VK_STENCIL_FACE_FRONT_AND_BACK, 2);
        scene.drawOpaque(cmd, Order::farFirst, 0, 0, 1);
        vkCmdSetStencilReference(cmd, VK_STENCIL_FACE_FRONT_AND_BACK, 1);
        scene.drawOpaque(cmd, Order::farFirst, 0, 1, Scene::opaqueDraws - 1);
    };

    constexpr uint32_t once = Scene::opaqueDraws;
    constexpr uint32_t last = Scene::opaqueDraws - 1;

    struct Kind
    {
        const char* name;
        Draws       draws;
        bool        flipped = false;
        bool        same    = true; // gives the same picture
    };

    const std::vector<Kind>
        kinds{{"opaque, the far first", all(plain)},
              {"the same again", all(plain)},
              {"the near first", all(plain, Order::nearFirst)},
              {"a depth pass before", depthFirst},
              {"no depth test", all(noTest)},
              {"viewport upside down", all(plain), true, false},
              {"blending on, one and zero", all(blendOne)},
              {"blending on, by alpha 1", all(blendAlpha)},
              {"alpha not written", all(masked), false, false},
              {"stencil written", all(marks)},
              {"discard in the shader", all(discards)},
              {"depth written by the shader", all(writesDepth)},
              {"depth written by the shader, only farther", all(onlyFarther)},
              {"first draw: blending with depth write", some(blendAlpha, once)},
              {"first draw: blending without depth write", some(blendNoDepth, once)},
              {"first draw: compare always", some(always, once)},
              {"first draw: compare the other way", some(backwards, once), false, false},
              {"first draw: stencil written", some(marks, once)},
              {"first draw: discard", some(discards, once)},
              {"first draw: depth by the shader", some(writesDepth, once)},
              {"first draw: compare always, no depth write", some(untested, once)},
              {"first draw: stencil written, no depth write", some(marksOnly, once)},
              {"first draw: stencil written, the test stays on", some(marks, once, 0, marksNothing)},
              {"first draw: stencil written, the others keep it", some(marks, once, 0, marksKeep)},
              {"first draw: stencil written, the others write another bit", some(marksLow, once, 0, marksHigh)},
              {"every tenth draw: stencil written, the others write another bit", some(marksLow, 10, 0, marksHigh)},
              {"stencil test in all, nothing written", all(marksNothing)},
              {"stencil written by all, by the first another value", some(marksOther, once, 0, marks)},
              {"stencil written by all, by the last another value", some(marksOther, once, last, marks)},
              {"stencil written by all, by every tenth another value", some(marksOther, 10, 0, marks)},
              {"stencil written by all, the first one's value told", toldFirst},
              {"stencil written by all but the first", some(plain, once, 0, marks)},
              {"first draw: stencil test, nothing written", some(marksNothing, once)},
              {"last draw: blending with depth write", some(blendAlpha, once, last)},
              {"last draw: compare always", some(always, once, last)},
              {"last draw: stencil written", some(marks, once, last)},
              {"every tenth draw: stencil written", some(marks, 10)},
              {"every tenth draw: discard", some(discards, 10)},
              {"every tenth draw: blending with depth write", some(blendAlpha, 10)}};

    std::vector<Variant>  variants;
    std::array<Pixels, 2> wanted;

    for (const Kind& kind : kinds)
    {
        variants.push_back({kind.name,
                            [&](VkCommandBuffer cmd)
        {
            pass.begin(cmd, kind.flipped);
            kind.draws(cmd);
            pass.end(cmd);
        }});

        base.run(variants.back().record);

        if (variants.size() == 1)
        {
            wanted = picturesOf(base, colour);
        }
        else if (kind.same)
        {
            // (two patches meet along an edge at equal depths: which one wins there depends on the order)
            checkSame(textOf("lrz: the same picture, %s", kind.name), wanted, picturesOf(base, colour), rig.eye.width * 40);
        }
    }

    double nearFirst = 0.0;

    for (const Kind& kind : kinds)
    {
        const double fragments = rig.counter.count(pass, kind.draws, kind.flipped) /
                                 ((oneEye ? 1.0 : 2.0) * rig.eye.width * rig.eye.height);
        nearFirst = std::string_view{kind.name} == "the near first" ? fragments : nearFirst;
        value(textOf("lrz, fragments shaded a pixel, %s", kind.name), fragments);

        if (std::string_view{kind.name} == "no depth test" && fragments > 0.0)
        {
            fault("lrz: shading that nothing saved is noticed",
                  fragments > 2.0 && fragments > nearFirst * 1.2,
                  "%.3f a pixel",
                  fragments);
        }
    }

    base.measure("lrz", variants);
}


////////////////////////////////////////////////////////////
// msaa

void testMsaa(Rig& rig)
{
    Base&        base  = rig.base;
    const Scene& scene = rig.scene();

    if ((base.properties.limits.framebufferColorSampleCounts & VK_SAMPLE_COUNT_2_BIT) == 0)
    {
        value("msaa", "left out: this device has no 2 samples"); // (lavapipe: 1, 4, 8)
        return;
    }

    const Image one       = rig.colour({.name = "msaa, picture"});
    const Image oneDepth  = rig.depth({.transient = true, .name = "msaa, depth of one sample"});
    const Image keptDepth = rig.depth({.name = "msaa, resolved depth"});

    const Pass       plainPass{base, rig.usual(one, oneDepth)};
    const VkPipeline plain  = scene.pipeline(plainPass, rig.look());
    const auto       single = [&](VkCommandBuffer cmd) { drawPass(cmd, plainPass, scene, plain); };

    std::vector<Variant> variants{{"1 sample", single}, {"the same again", single}};

    /// A pass, its pipeline, the images it points at.
    struct Made
    {
        Image               many;
        Image               depth;
        std::optional<Pass> pass;
        VkPipeline          pipeline = VK_NULL_HANDLE;
    };

    std::vector<std::unique_ptr<Made>> made;

    const bool  mapped = base.has("fragmentDensityMapNonSubsampledImages");
    const Image map    = mapped ? makeDensityMap(rig, Circles{}) : Image{};

    enum class Way
    {
        tile,      // resolved at the pass's end
        tileDepth, // the depth and stencil too, kept
        memory,    // stored with all samples and resolved by a command: wrong on purpose
    };

    const auto add =
        [&](const std::string& name, uint32_t samples, Way way, Api api = Api::object, const Image* density = nullptr)
    {
        Made& mine = *made.emplace_back(std::make_unique<Made>());
        mine.many  = rig.colour({.transient = way != Way::memory, .samples = samples, .name = "msaa, colour"});
        mine.depth = rig.depth({.transient = true, .samples = samples, .name = "msaa, depth"});

        PassDesc desc = rig.usual(mine.many, mine.depth, api);

        if (way != Way::memory)
        {
            desc.attachments[0].store = VK_ATTACHMENT_STORE_OP_DONT_CARE;
            desc.attachments.push_back({.image = &one, .load = VK_ATTACHMENT_LOAD_OP_DONT_CARE});
            desc.steps[0].resolves = {2};
        }

        if (way == Way::tileDepth)
        {
            desc.attachments.push_back({.image = &keptDepth, .load = VK_ATTACHMENT_LOAD_OP_DONT_CARE});
            desc.steps[0].depthResolve = 3;
        }

        if (density != nullptr)
        {
            desc.densityMap = static_cast<uint32_t>(desc.attachments.size());
            desc.attachments.push_back({.image = density});
        }

        mine.pass.emplace(base, desc);
        mine.pipeline = scene.pipeline(*mine.pass, rig.look());
        mine.pass->describe("msaa, " + name);

        variants.push_back({name,
                            [&, way](VkCommandBuffer cmd)
        {
            drawPass(cmd, *mine.pass, scene, mine.pipeline);

            if (way == Way::memory)
            {
                const VkImageResolve region{.srcSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 2},
                                            .dstSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 2},
                                            .extent         = {rig.eye.width, rig.eye.height, 1}};
                base.barrier(cmd, mine.many, use::colour, use::copyFrom);
                base.barrier(cmd, one, use::nothing, use::copyTo);
                vkCmdResolveImage(cmd,
                                  mine.many.image,
                                  VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,
                                  one.image,
                                  VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
                                  1,
                                  &region);
                base.barrier(cmd, one, use::copyTo, use::colour);
                base.barrier(cmd, mine.many, use::copyFrom, use::colour);
            }
        }});
    };

    plainPass.describe("msaa, 1 sample");
    add("2 samples, resolved in the tile", 2, Way::tile);
    add("4 samples, resolved in the tile", 4, Way::tile);

    if (base.has("dynamicRendering"))
    {
        add("4 samples, in the tile, dynamic rendering", 4, Way::tile, Api::dynamic);
    }

    const size_t depthToo = made.size();
    add("4 samples, in the tile, the depth resolved too", 4, Way::tileDepth);
    add("wrong: 2 samples through memory", 2, Way::memory);
    add("wrong: 4 samples through memory", 4, Way::memory);

    // One-sampled images, multisampled only in the tile.
    const auto addHidden = [&](const std::string& name, uint32_t samples, Api api)
    {
        constexpr VkImageCreateFlags hidden = VK_IMAGE_CREATE_MULTISAMPLED_RENDER_TO_SINGLE_SAMPLED_BIT_EXT;
        Made&                        mine   = *made.emplace_back(std::make_unique<Made>());
        mine.many                           = rig.colour({.flags = hidden, .name = "msaa, hidden samples"});
        mine.depth       = rig.depth({.transient = true, .flags = hidden, .name = "msaa, hidden samples' depth"});
        PassDesc desc    = rig.usual(mine.many, mine.depth, api);
        desc.tileSamples = samples;
        mine.pass.emplace(base, desc);

        mine.pipeline = scene.pipeline(*mine.pass, rig.look());
        mine.pass->describe("msaa, " + name);
        variants.push_back({name, [&](VkCommandBuffer cmd) { drawPass(cmd, *mine.pass, scene, mine.pipeline); }});
    };

    const size_t firstHidden = made.size();

    if (base.has("multisampledRenderToSingleSampled"))
    {
        addHidden("2 samples, the extension's", 2, Api::object);
        addHidden("4 samples, the extension's", 4, Api::object);
        addHidden("4 samples, the extension's, dynamic rendering", 4, Api::dynamic);
    }

    const size_t firstMapped = made.size();

    if (mapped)
    {
        // (compare with "circles, plain images": 1 sample)
        PassDesc desc   = rig.usual(one, oneDepth);
        desc.densityMap = 2;
        desc.attachments.push_back({.image = &map});
        Made& mine = *made.emplace_back(std::make_unique<Made>());
        mine.pass.emplace(base, desc);
        mine.pipeline = scene.pipeline(*mine.pass, rig.look());
        variants.push_back(
            {"density map, 1 sample", [&](VkCommandBuffer cmd) { drawPass(cmd, *mine.pass, scene, mine.pipeline); }});
        add("density map, 2 samples in the tile", 2, Way::tile, Api::object, &map);
        add("density map, 4 samples in the tile", 4, Way::tile, Api::object, &map);
    }

    base.run([&](VkCommandBuffer cmd)
    {
        base.barrier(cmd, one, use::nothing, use::colour);
        base.barrier(cmd, keptDepth, use::nothing, use::depth);
    });
    base.measure("msaa", variants);

    // Pictures: 4 samples soften edges, and all ways to resolve them agree.
    const auto picture = [&](const std::string& name) -> std::array<Pixels, 2>
    {
        for (size_t i = 0; i < variants.size(); ++i)
        {
            if (variants[i].name == name)
            {
                const bool isHidden = i >= firstHidden + 2 && i < firstMapped + 2;
                base.run(variants[i].record);
                return picturesOf(base, isHidden ? made[i - 2]->many : one);
            }
        }

        fatal("no variant %s", name.c_str());
    };

    const std::array<Pixels, 2> hard = picture("1 sample");
    const std::array<Pixels, 2> two  = picture("2 samples, resolved in the tile");
    const std::array<Pixels, 2> four = picture("4 samples, resolved in the tile");
    base.savePng("passes_msaa4", four[0]);
    const Difference edges = differenceOf(hard, four, 8);
    check("msaa: 4 samples change edges",
          edges.count > 5000 && edges.count < rig.eye.width * rig.eye.height,
          "%u texels",
          edges.count);
    fault("msaa: 2 samples instead of 4 are noticed",
          differenceOf(two, four).count > 1000,
          "%u texels",
          differenceOf(two, four).count);

    if (base.has("dynamicRendering"))
    {
        checkSame("msaa: dynamic rendering, the same picture", four, picture("4 samples, in the tile, dynamic rendering"));
    }

    checkSame("msaa: with the depth resolved, the same picture",
              four,
              picture("4 samples, in the tile, the depth resolved too"));
    checkSame("msaa: through memory, the same picture", four, picture("wrong: 4 samples through memory"));

    if (firstMapped > firstHidden)
    {
        checkSame("msaa: the extension's 2 samples, the same picture", two, picture("2 samples, the extension's"));
        checkSame("msaa: the extension's 4 samples, the same picture", four, picture("4 samples, the extension's"));
        checkSame("msaa: the extension's, dynamic rendering, the same picture",
                  four,
                  picture("4 samples, the extension's, dynamic rendering"));
    }

    checkInTile(base, "msaa, colour of 2 samples", made[0]->many);
    checkInTile(base, "msaa, colour of 4 samples", made[1]->many);
    checkInTile(base, "msaa, depth of 4 samples", made[1]->depth);
    checkInTile(base, "msaa, depth of 4 samples, resolved", made[depthToo]->depth);
}


////////////////////////////////////////////////////////////
// record

/// Puts this thread on the fastest core it may use, as the game's main thread is there, and says which.
void useFastCore()
{
#ifdef __linux__
    int  best  = -1;
    long speed = 0;

    for (int core = 0; core < 64; ++core)
    {
        std::FILE* const file = std::fopen(textOf("/sys/devices/system/cpu/cpu%d/cpufreq/cpuinfo_max_freq", core).c_str(),
                                           "r");

        if (file == nullptr)
        {
            continue;
        }

        long      khz  = 0;
        const int read = std::fscanf(file, "%ld", &khz);
        std::fclose(file);

        cpu_set_t only;
        CPU_ZERO(&only);
        CPU_SET(core, &only);

        if (read == 1 && khz > speed && sched_setaffinity(0, sizeof(only), &only) == 0)
        {
            best  = core;
            speed = khz;
        }
    }

    if (best >= 0)
    {
        Line{"value"}.add("name", "record, on core").add("value", best).add("max_mhz", static_cast<double>(speed) / 1000.0);
    }
#endif
}

/// One texture's descriptors for each draw: a set of three, or the same pushed; and one array of all.
struct OwnTextures
{
    OwnTextures(Base& base, const Scene& scene)
    {
        constexpr VkDescriptorType  type = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
        const Binding               three{.binding = 0, .type = type, .count = 3};
        const VkDescriptorSetLayout setLayout   = base.makeSetLayout({three});
        const VkDescriptorSetLayout arrayLayout = base.makeSetLayout({{.binding = 0, .type = type}});
        layout                                  = base.makePipelineLayout({scene.viewLayout, setLayout}, pushBytes);
        layoutOfArray                           = base.makePipelineLayout({scene.viewLayout, arrayLayout}, pushBytes);

        if (base.has("VK_KHR_push_descriptor"))
        {
            layoutOfPushed = base.makePipelineLayout({scene.viewLayout,
                                                      base.makeSetLayout({three},
                                                                         VK_DESCRIPTOR_SET_LAYOUT_CREATE_PUSH_DESCRIPTOR_BIT_KHR)},
                                                     pushBytes);
        }

        for (uint32_t first = 0; first < Scene::textures - 2; ++first)
        {
            sets.push_back(base.makeSet(setLayout));
            std::array<VkDescriptorImageInfo, 3>& mine = infos.emplace_back();

            for (uint32_t i = 0; i < 3; ++i)
            {
                mine[i] = {scene.sampler, scene.images[first + i].view, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL};
                base.bind(sets.back(), 0, type, mine[i].imageView, mine[i].imageLayout, scene.sampler, i);
            }
        }

        array = base.makeSet(arrayLayout);
        base.bind(array, 0, type, scene.array.view, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL, scene.sampler);
    }

    void bindSet(VkCommandBuffer cmd, uint32_t texture) const
    {
        vkCmdBindDescriptorSets(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, layout, 1, 1, &sets[texture], 0, nullptr);
    }

    void pushSet(VkCommandBuffer cmd, uint32_t texture) const
    {
        const VkWriteDescriptorSet write{.sType           = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,
                                         .descriptorCount = 3,
                                         .descriptorType  = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER,
                                         .pImageInfo      = infos[texture].data()};
        vkCmdPushDescriptorSetKHR(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, layoutOfPushed, 1, 1, &write);
    }

    VkPipelineLayout                                  layout         = VK_NULL_HANDLE;
    VkPipelineLayout                                  layoutOfPushed = VK_NULL_HANDLE; // none: no push descriptors
    VkPipelineLayout                                  layoutOfArray  = VK_NULL_HANDLE;
    VkDescriptorSet                                   array          = VK_NULL_HANDLE;
    std::vector<VkDescriptorSet>                      sets; // by the first texture's place
    std::vector<std::array<VkDescriptorImageInfo, 3>> infos;
};

void testRecord(Rig& rig)
{
    Base&        base  = rig.base;
    const Scene& scene = rig.scene();
    useFastCore();

    constexpr uint32_t drawCount = 1000;

    const Image       colour = rig.colour({.name = "record, colour"});
    const Image       depth  = rig.depth({.transient = true, .name = "record, depth"});
    const Pass        pass{base, rig.usual(colour, depth)};
    const Pass        dynamicPass{base, rig.usual(colour, depth, Api::dynamic)};
    const OwnTextures own{base, scene};

    // Eight pipelines, half with a step of arithmetic more; one each for the other ways to the texture.
    std::vector<VkPipeline> pipelines;

    for (uint32_t i = 0; i < 8; ++i)
    {
        Look look      = rig.look();
        look.constants = {{0, 4 + i % 2}, {1, 1}};
        pipelines.push_back(scene.pipeline(pass, look));
    }

    const std::vector<Constant> little{{0, 4}, {1, 1}};
    Look                        ownLook = rig.look();
    ownLook.constants                   = little;
    ownLook.frag                        = "probe_passes.frag.set";
    ownLook.layout                      = own.layout;
    const VkPipeline withSet            = scene.pipeline(pass, ownLook);
    ownLook.layout                      = own.layoutOfPushed;
    const VkPipeline withPushed = own.layoutOfPushed != VK_NULL_HANDLE ? scene.pipeline(pass, ownLook) : VK_NULL_HANDLE;

    Look dynamicLook            = rig.look();
    dynamicLook.constants       = little;
    dynamicLook.dynamic         = {VK_DYNAMIC_STATE_CULL_MODE,
                                   VK_DYNAMIC_STATE_DEPTH_TEST_ENABLE,
                                   VK_DYNAMIC_STATE_DEPTH_WRITE_ENABLE,
                                   VK_DYNAMIC_STATE_DEPTH_COMPARE_OP};
    const VkPipeline withStates = scene.pipeline(pass, dynamicLook);

    Look fromVertex           = rig.look();
    fromVertex.constants      = little;
    fromVertex.frag           = "probe_passes.frag.flat";
    const VkPipeline inTable  = scene.pipeline(pass, fromVertex);
    const Buffer     indirect = scene.indirect(Order::mixed, drawCount);

    // A command buffer that is recorded again and again and never submitted.
    const VkCommandPoolCreateInfo poolInfo{.sType            = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO,
                                           .flags            = VK_COMMAND_POOL_CREATE_TRANSIENT_BIT,
                                           .queueFamilyIndex = base.queues[0].family};
    VkCommandPool                 pool = VK_NULL_HANDLE;
    PROBE_VK(vkCreateCommandPool(base.device, &poolInfo, nullptr, &pool));
    base.atExit([device = base.device, pool] { vkDestroyCommandPool(device, pool, nullptr); });
    const VkCommandBufferAllocateInfo bufferInfo{.sType              = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO,
                                                 .commandPool        = pool,
                                                 .level              = VK_COMMAND_BUFFER_LEVEL_PRIMARY,
                                                 .commandBufferCount = 1};
    VkCommandBuffer                   cmd = VK_NULL_HANDLE;
    PROBE_VK(vkAllocateCommandBuffers(base.device, &bufferInfo, &cmd));

    /// What is recorded before a draw.
    using Before = std::function<void(VkCommandBuffer, uint32_t patch, uint32_t place)>;

    // (The loop and the call through std::function are in every variant, "nothing changes" included.)
    const auto draws = [&](VkPipeline pipeline, const Before& before)
    {
        return [&, pipeline, before](VkCommandBuffer into)
        {
            pass.begin(into);
            vkCmdBindPipeline(into, VK_PIPELINE_BIND_POINT_GRAPHICS, pipeline);
            scene.bind(into);
            scene.push(into, 0);

            for (uint32_t i = 0; i < drawCount; ++i)
            {
                const uint32_t patch = Scene::patchAt(Order::mixed, i % Scene::opaqueDraws);
                before(into, patch, i);
                scene.drawPatch(into, patch);
            }

            pass.end(into);
        };
    };

    struct Kind
    {
        std::string                          name;
        std::function<void(VkCommandBuffer)> record;
        uint32_t                             calls = drawCount; // what the time is divided by
    };

    const std::array<uint8_t, pushBytes> much{};

    std::vector<Kind>
        kinds{{"nothing changes", draws(pipelines[0], [](VkCommandBuffer, uint32_t, uint32_t) {})},
              {"the same again", draws(pipelines[0], [](VkCommandBuffer, uint32_t, uint32_t) {})},
              {"16 bytes of push constants",
               draws(pipelines[0], [&](VkCommandBuffer into, uint32_t patch, uint32_t) { scene.push(into, patch); })},
              {"128 bytes of push constants",
               draws(pipelines[0],
                     [&](VkCommandBuffer into, uint32_t patch, uint32_t)
    {
        std::array<uint8_t, pushBytes> data = much;
        const Push                     push{.draw = patch, .texture = Scene::textureOf(patch)};
        std::memcpy(data.data(), &push, sizeof(push));
        vkCmdPushConstants(into, scene.tableLayout, VK_SHADER_STAGE_ALL, 0, pushBytes, data.data());
    })},
              {"push constants and a set",
               draws(withSet,
                     [&](VkCommandBuffer into, uint32_t patch, uint32_t)
    {
        scene.push(into, patch);
        own.bindSet(into, Scene::textureOf(patch));
    })},
              {"push constants and a pipeline",
               draws(pipelines[0],
                     [&](VkCommandBuffer into, uint32_t patch, uint32_t place)
    {
        scene.push(into, patch);
        vkCmdBindPipeline(into, VK_PIPELINE_BIND_POINT_GRAPHICS, pipelines[place % pipelines.size()]);
    })},
              {"push constants and a pipeline every tenth draw",
               draws(pipelines[0],
                     [&](VkCommandBuffer into, uint32_t patch, uint32_t place)
    {
        scene.push(into, patch);

        if (place % 10 == 0)
        {
            vkCmdBindPipeline(into, VK_PIPELINE_BIND_POINT_GRAPHICS, pipelines[place / 10 % pipelines.size()]);
        }
    })},
              {"push constants and vertex and index buffers",
               draws(pipelines[0],
                     [&](VkCommandBuffer into, uint32_t patch, uint32_t)
    {
        const VkDeviceSize zero = 0;
        scene.push(into, patch);
        vkCmdBindVertexBuffers(into, 0, 1, &scene.vertices.buffer, &zero);
        vkCmdBindIndexBuffer(into, scene.indices.buffer, 0, VK_INDEX_TYPE_UINT16);
    })},
              {"push constants and four dynamic states",
               draws(withStates,
                     [&](VkCommandBuffer into, uint32_t patch, uint32_t place)
    {
        scene.push(into, patch);
        vkCmdSetCullMode(into, place % 2 == 0 ? VK_CULL_MODE_NONE : VK_CULL_MODE_FRONT_AND_BACK);
        vkCmdSetDepthTestEnable(into, VK_TRUE);
        vkCmdSetDepthWriteEnable(into, place % 3 == 0 ? VK_TRUE : VK_FALSE);
        vkCmdSetDepthCompareOp(into, VK_COMPARE_OP_GREATER_OR_EQUAL);
    })},
              {"one indirect call for all",
               [&](VkCommandBuffer into)
    {
        pass.begin(into);
        vkCmdBindPipeline(into, VK_PIPELINE_BIND_POINT_GRAPHICS, inTable);
        scene.bind(into);
        const Push none{};
        vkCmdPushConstants(into, scene.tableLayout, VK_SHADER_STAGE_ALL, 0, sizeof(none), &none);
        vkCmdDrawIndexedIndirect(into, indirect.buffer, 0, drawCount, sizeof(VkDrawIndexedIndirectCommand));
        pass.end(into);
    }},
              {"an empty pass",
               [&](VkCommandBuffer into)
    {
        pass.begin(into);
        pass.end(into);
    }},
              {"an empty pass, dynamic rendering",
               [&](VkCommandBuffer into)
    {
        dynamicPass.begin(into);
        dynamicPass.end(into);
    }}};

    kinds = withoutDynamic(base, std::move(kinds));

    if (withPushed != VK_NULL_HANDLE)
    {
        kinds.insert(kinds.begin() + 5,
                     {"push constants and pushed descriptors",
                      draws(withPushed,
                            [&](VkCommandBuffer into, uint32_t patch, uint32_t)
        {
            scene.push(into, patch);
            own.pushSet(into, Scene::textureOf(patch));
        })});
    }

    std::vector<CpuVariant> variants;

    for (const Kind& kind : kinds)
    {
        variants.push_back({kind.name,
                            [&]
        {
            const VkCommandBufferBeginInfo info{.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO,
                                                .flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT};
            PROBE_VK(vkResetCommandPool(base.device, pool, 0));
            PROBE_VK(vkBeginCommandBuffer(cmd, &info));
            kind.record(cmd);
            PROBE_VK(vkEndCommandBuffer(cmd));
        }});
    }

    const std::vector<Timing> timings = base.measureCpu("record, 1000 draws", variants, {.warmUp = 20});

    // What a draw costs with each: the empty pass taken away.
    double empty = 0.0;

    for (const Timing& timing : timings)
    {
        empty = timing.name == "an empty pass" ? timing.cpuUs.median : empty;
    }

    for (const Timing& timing : timings)
    {
        if (!timing.name.starts_with("an empty"))
        {
            value("record, a draw, " + timing.name, (timing.cpuUs.median - empty) * 1000.0 / drawCount, "ns");
        }
    }

    fault("record: 1000 draws and an empty pass aren't the same", timings[0].cpuUs.median > empty * 2.0);

    // Drivers may leave work for the submission, and for the GPU's front end.
    std::vector<Variant> gpuVariants;

    for (const Kind& kind : kinds)
    {
        if (!kind.name.starts_with("an empty") && kind.name.find("dynamic states") == std::string::npos)
        {
            gpuVariants.push_back({kind.name, kind.record});
        }
    }

    base.measure("record, the same draws on the GPU", gpuVariants);

    for (const Kind& kind : kinds)
    {
        std::vector<double> times;

        for (int round = 0; round < 24; ++round)
        {
            const VkCommandBuffer one = base.begin();
            kind.record(one);
            const auto     start      = std::chrono::steady_clock::now();
            const uint64_t submission = base.submit(one);
            const auto     end        = std::chrono::steady_clock::now();
            base.wait(submission);

            if (round >= 4)
            {
                times.push_back(std::chrono::duration<double, std::micro>(end - start).count());
            }
        }

        const Spread spread = spreadOf(times);
        Line{"value"}
            .add("name", "record, ending and submitting, " + kind.name)
            .add("value", spread.median)
            .add("unit", "us")
            .add("p10", spread.p10)
            .add("p90", spread.p90);
    }
}


////////////////////////////////////////////////////////////
// table

/// Whether a fragment shader may use subgroupBroadcastFirst.
[[nodiscard]] bool canBroadcast(const Base& base)
{
    VkPhysicalDeviceSubgroupProperties groups{.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SUBGROUP_PROPERTIES};
    VkPhysicalDeviceProperties2        all{.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PROPERTIES_2, .pNext = &groups};
    vkGetPhysicalDeviceProperties2(base.gpu, &all);
    return (groups.supportedOperations & VK_SUBGROUP_FEATURE_BALLOT_BIT) != 0 &&
           (groups.supportedStages & VK_SHADER_STAGE_FRAGMENT_BIT) != 0;
}

void testTable(Rig& rig)
{
    Base&        base  = rig.base;
    const Scene& scene = rig.scene();

    const Image       colour = rig.colour({.name = "table, colour"});
    const Image       depth  = rig.depth({.transient = true, .name = "table, depth"});
    const Pass        pass{base, rig.usual(colour, depth)};
    const OwnTextures own{base, scene};
    const uint32_t    taps = static_cast<uint32_t>(base.option("taps", 3)); // textures a draw
    const uint32_t    work = static_cast<uint32_t>(base.option("table-work", 0)); // arithmetic beside them: none, the worst case

    const auto with = [&](const char* frag, VkPipelineLayout layout = VK_NULL_HANDLE)
    {
        Look look      = rig.look();
        look.frag      = frag;
        look.constants = {{0, work}, {1, taps}};
        look.layout    = layout;
        return scene.pipeline(pass, look);
    };

    using Before = std::function<void(VkCommandBuffer, uint32_t patch)>;

    const auto draws = [&](VkPipeline pipeline, const Before& before = {})
    {
        return [&, pipeline, before](VkCommandBuffer cmd)
        {
            pass.begin(cmd);
            vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, pipeline);
            scene.bind(cmd);

            for (uint32_t i = 0; i < Scene::opaqueDraws; ++i)
            {
                const uint32_t patch = Scene::patchAt(Order::mixed, i);

                if (before)
                {
                    before(cmd, patch);
                }

                scene.draw(cmd, patch);
            }

            pass.end(cmd);
        };
    };

    const Buffer indirect     = scene.indirect(Order::mixed, Scene::opaqueDraws);
    const auto   drawIndirect = [&](VkPipeline pipeline)
    {
        return [&, pipeline](VkCommandBuffer cmd)
        {
            const Push none{};
            pass.begin(cmd);
            vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, pipeline);
            scene.bind(cmd);
            vkCmdPushConstants(cmd, scene.tableLayout, VK_SHADER_STAGE_ALL, 0, sizeof(none), &none);
            vkCmdDrawIndexedIndirect(cmd, indirect.buffer, 0, Scene::opaqueDraws, sizeof(VkDrawIndexedIndirectCommand));
            pass.end(cmd);
        };
    };

    const VkPipeline pushed     = with("probe_passes.frag");
    const VkPipeline flat       = with("probe_passes.frag.flat");
    const VkPipeline nonuniform = with("probe_passes.frag.nonuniform");
    const VkPipeline ownSet     = with("probe_passes.frag.set", own.layout);
    const VkPipeline inArray    = with("probe_passes.frag.array", own.layoutOfArray);
    const VkPipeline inBuffer   = with("probe_passes.frag.buffer");

    // Two other tables: one no larger than it must be, written before it is bound; one of images with their samplers.
    const auto makeTable = [&](uint32_t size, bool combined, VkDescriptorBindingFlags flags)
    {
        const VkDescriptorType type = combined ? VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER : VK_DESCRIPTOR_TYPE_SAMPLED_IMAGE;
        const uint32_t       at = combined ? 0 : 1;
        std::vector<Binding> bindings{{.binding = at, .type = type, .count = size, .flags = flags}};

        if (!combined)
        {
            bindings.push_back({.binding = 0, .type = VK_DESCRIPTOR_TYPE_SAMPLER});
        }

        const VkDescriptorSetLayout setLayout = base.makeSetLayout(bindings);
        const Reader table{base.makePipelineLayout({scene.viewLayout, setLayout}, pushBytes), base.makeSet(setLayout)};

        if (!combined)
        {
            base.bind(table.set, 0, VK_DESCRIPTOR_TYPE_SAMPLER, VK_NULL_HANDLE, VK_IMAGE_LAYOUT_UNDEFINED, scene.sampler);
        }

        for (uint32_t i = 0; i < Scene::textures; ++i)
        {
            base.bind(table.set,
                      at,
                      type,
                      scene.images[i].view,
                      VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL,
                      combined ? scene.sampler : VK_NULL_HANDLE,
                      i);
        }

        return table;
    };

    const Reader small = makeTable(Scene::textures, false, 0);
    const Reader combined = makeTable(4096,
                                      true,
                                      VK_DESCRIPTOR_BINDING_UPDATE_AFTER_BIND_BIT | VK_DESCRIPTOR_BINDING_PARTIALLY_BOUND_BIT);
    const VkPipeline inSmall    = with("probe_passes.frag.flat", small.layout);
    const VkPipeline inCombined = with("probe_passes.frag.combined", combined.layout);

    const auto drawFrom = [&](VkPipeline pipeline, VkPipelineLayout layout, VkDescriptorSet set, bool oneCall)
    {
        return [&, pipeline, layout, set, oneCall](VkCommandBuffer cmd)
        {
            pass.begin(cmd);
            vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, pipeline);
            scene.bind(cmd);
            vkCmdBindDescriptorSets(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, layout, 1, 1, &set, 0, nullptr);

            if (oneCall)
            {
                const Push none{};
                vkCmdPushConstants(cmd, scene.tableLayout, VK_SHADER_STAGE_ALL, 0, sizeof(none), &none);
                vkCmdDrawIndexedIndirect(cmd, indirect.buffer, 0, Scene::opaqueDraws, sizeof(VkDrawIndexedIndirectCommand));
            }
            else
            {
                scene.drawOpaque(cmd, Order::mixed);
            }

            pass.end(cmd);
        };
    };

    const auto bindOwn = [&](VkCommandBuffer cmd, uint32_t patch) { own.bindSet(cmd, Scene::textureOf(patch)); };

    std::vector<Variant>
        variants{{"a set a draw", draws(ownSet, bindOwn)},
                 {"the same again", draws(ownSet, bindOwn)},
                 {"table, place in a push constant", draws(pushed)},
                 {"table, place from the vertex shader", draws(flat)},
                 {"table, place marked non-uniform", draws(nonuniform)},
                 {"table, place read from a buffer by a push constant", draws(inBuffer)},
                 {"small table, place from the vertex shader", drawFrom(inSmall, small.layout, small.set, false)},
                 {"table with samplers, place from the vertex shader",
                  drawFrom(inCombined, combined.layout, combined.set, false)},
                 {"layers of one array", drawFrom(inArray, own.layoutOfArray, own.array, false)},
                 {"one indirect call, layers of one array", drawFrom(inArray, own.layoutOfArray, own.array, true)},
                 {"one indirect call, table", drawIndirect(flat)},
                 {"one indirect call, table, non-uniform", drawIndirect(nonuniform)}};

    if (own.layoutOfPushed != VK_NULL_HANDLE)
    {
        variants.push_back(
            {"pushed descriptors a draw",
             draws(with("probe_passes.frag.set", own.layoutOfPushed),
                   [&](VkCommandBuffer cmd, uint32_t patch) { own.pushSet(cmd, Scene::textureOf(patch)); })});
    }

    if (canBroadcast(base))
    {
        variants.push_back(
            {"table, place from the vertex shader, one for a subgroup", draws(with("probe_passes.frag.first"))});
        variants.push_back(
            {"table, place from the vertex shader, a loop over the subgroup", draws(with("probe_passes.frag.loop"))});
        variants.push_back({"one indirect call, table, one for a subgroup", drawIndirect(with("probe_passes.frag.first"))});
        variants.push_back(
            {"one indirect call, table, a loop over the subgroup", drawIndirect(with("probe_passes.frag.loop"))});
    }

    base.measure("table", variants);

    base.run(variants[0].record);
    const std::array<Pixels, 2> wanted = picturesOf(base, colour);

    for (size_t i = 2; i < variants.size(); ++i)
    {
        base.run(variants[i].record);
        checkSame("table: the same picture, " + variants[i].name, wanted, picturesOf(base, colour));
    }

    base.run(draws(ownSet, [&](VkCommandBuffer cmd, uint32_t patch) { own.bindSet(cmd, Scene::textureOf(patch + 1)); }));
    const Difference wrong = differenceOf(wanted, picturesOf(base, colour));
    fault("table: a wrong texture is noticed", wrong.count > 0, "%u texels", wrong.count);
}


////////////////////////////////////////////////////////////
// precision

/// What the driver's compiler says about a pipeline's fragment shader.
void describeShader(const Base& base, const std::string& name, VkPipeline pipeline)
{
    const VkPipelineInfoKHR info{.sType = VK_STRUCTURE_TYPE_PIPELINE_INFO_KHR, .pipeline = pipeline};
    uint32_t                count = 0;
    PROBE_VK(vkGetPipelineExecutablePropertiesKHR(base.device, &info, &count, nullptr));
    std::vector<VkPipelineExecutablePropertiesKHR> parts(count,
                                                         {.sType = VK_STRUCTURE_TYPE_PIPELINE_EXECUTABLE_PROPERTIES_KHR});
    PROBE_VK(vkGetPipelineExecutablePropertiesKHR(base.device, &info, &count, parts.data()));

    for (uint32_t i = 0; i < count; ++i)
    {
        if ((parts[i].stages & VK_SHADER_STAGE_FRAGMENT_BIT) == 0)
        {
            continue;
        }

        const VkPipelineExecutableInfoKHR which{.sType           = VK_STRUCTURE_TYPE_PIPELINE_EXECUTABLE_INFO_KHR,
                                                .pipeline        = pipeline,
                                                .executableIndex = i};
        uint32_t                          facts = 0;
        PROBE_VK(vkGetPipelineExecutableStatisticsKHR(base.device, &which, &facts, nullptr));
        std::vector<VkPipelineExecutableStatisticKHR> list(facts,
                                                           {.sType = VK_STRUCTURE_TYPE_PIPELINE_EXECUTABLE_STATISTIC_KHR});
        PROBE_VK(vkGetPipelineExecutableStatisticsKHR(base.device, &which, &facts, list.data()));

        Line line{"value"};
        line.add("name", "compiled, " + name).add("value", parts[i].name); // (the Quest's driver calls it "Mesh Shader")

        for (const VkPipelineExecutableStatisticKHR& fact : list)
        {
            switch (fact.format)
            {
                case VK_PIPELINE_EXECUTABLE_STATISTIC_FORMAT_BOOL32_KHR:
                    line.add(fact.name, fact.value.b32 == VK_TRUE);
                    break;
                case VK_PIPELINE_EXECUTABLE_STATISTIC_FORMAT_INT64_KHR:
                    line.add(fact.name, fact.value.i64);
                    break;
                case VK_PIPELINE_EXECUTABLE_STATISTIC_FORMAT_UINT64_KHR:
                    line.add(fact.name, fact.value.u64);
                    break;
                default:
                    line.add(fact.name, fact.value.f64);
                    break;
            }
        }
    }
}

void testPrecision(Rig& rig)
{
    Base&        base  = rig.base;
    const Scene& scene = rig.scene();

    const Image colour = rig.colour({.name = "precision, colour"});
    const Image depth  = rig.depth({.transient = true, .name = "precision, depth"});
    const Pass  pass{base, rig.usual(colour, depth)};

    struct Kind
    {
        const char* name;
        const char* frag;
    };

    const std::array<std::array<Kind, 3>, 2> groups{
        {{{{"full precision", "probe_passes_world.frag"},
           {"colours and light at medium precision", "probe_passes_world.frag.medium"},
           {"all but positions at medium precision", "probe_passes_world.frag.low"}}},
         {{{"full precision, 4 lights", "probe_passes_world.frag.lights"},
           {"colours and light at medium precision, 4 lights", "probe_passes_world.frag.lightsmedium"},
           {"all but positions at medium precision, 4 lights", "probe_passes_world.frag.lightslow"}}}}};

    for (size_t group = 0; group < groups.size(); ++group)
    {
        std::vector<Variant>               variants;
        std::vector<std::array<Pixels, 2>> pictures;

        for (const Kind& kind : groups[group])
        {
            Look look                 = rig.look();
            look.frag                 = kind.frag;
            look.constants            = {{0, 6}, {1, 4}};
            const VkPipeline pipeline = scene.pipeline(pass, look);
            const auto       record   = [&, pipeline](VkCommandBuffer cmd) { drawPass(cmd, pass, scene, pipeline); };

            if (variants.empty())
            {
                variants.push_back({kind.name, record});
                variants.push_back({"the same again", record});
            }
            else
            {
                variants.push_back({kind.name, record});
            }

            base.run(record);
            pictures.push_back(picturesOf(base, colour));

            if (base.has("pipelineExecutableInfo"))
            {
                look.flags = VK_PIPELINE_CREATE_CAPTURE_STATISTICS_BIT_KHR;
                describeShader(base, kind.name, scene.pipeline(pass, look));
            }
        }

        base.savePng(textOf("passes_world_%zu", group), pictures[0][0]);

        // A driver that takes the hint gives slightly other pictures.
        for (size_t i = 1; i < pictures.size(); ++i)
        {
            const Difference any  = differenceOf(pictures[0], pictures[i], 0);
            const Difference seen = differenceOf(pictures[0], pictures[i], 2);
            Line{"value"}
                .add("name", textOf("precision, texels that differ, %s", groups[group][i].name))
                .add("value", static_cast<double>(any.count) / (2.0 * rig.eye.width * rig.eye.height))
                .add("by_more_than_2", static_cast<double>(seen.count) / (2.0 * rig.eye.width * rig.eye.height))
                .add("by_at_most", static_cast<double>(any.most));
        }

        base.measure(group == 0 ? "precision" : "precision, with 4 lights", variants);
    }
}
} // namespace

int main(int argc, char** argv)
{
    Base base{argc,
              argv,
              {.name    = "passes",
               .require = {"multiview",
                           "multiDrawIndirect",
                           "drawIndirectFirstInstance",
                           "runtimeDescriptorArray",
                           "descriptorBindingPartiallyBound",
                           "descriptorBindingSampledImageUpdateAfterBind",
                           "shaderSampledImageArrayNonUniformIndexing"}}};
    Rig  rig{base};

    Line{"value"}
        .add("name", "eye")
        .add("value", textOf("%ux%u", rig.eye.width, rig.eye.height))
        .add("depth", formatName(rig.depthFormat))
        .add("work", rig.work)
        .add("grid", rig.grid);

    const std::vector<std::pair<const char*, void (*)(Rig&)>>
        sections{{"views", testViews},
                 {"loads", testLoads},
                 {"breaks", testBreaks},
                 {"steps", testSteps},
                 {"finish", testFinish},
                 {"soft", testSoft},
                 {"chain", testChain},
                 {"follow", testFollow},
                 {"density", testDensity},
                 {"rate", testRate},
                 {"lrz", testLrz},
                 {"msaa", testMsaa},
                 {"record", testRecord},
                 {"table", testTable},
                 {"precision", testPrecision}};

    for (const auto& [name, test] : sections)
    {
        if (base.section(name))
        {
            test(rig);
        }
    }

    return base.finish();
}
