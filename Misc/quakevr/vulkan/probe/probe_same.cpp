// probe_same.cpp -- runs single shader stages on given inputs and writes down what comes out: shader_run.py's other half.
//
// It reads jobs.txt and data.bin in the current folder (shader_run.py says what the lines mean) and writes out.bin: each
// job's colours, depth, captured vertices, written buffers and written images, one after the other. It judges nothing.

#include "probe_base.hpp"

#include <algorithm>
#include <cstdio>
#include <fstream>
#include <sstream>

using namespace probe;

namespace
{
constexpr uint32_t size = 16; // of the pictures (shader_run.py's SIZE)

struct Slot
{
    Binding  binding;
    uint32_t set = 0;
};

struct Item
{
    uint32_t set, binding, index, image;
};

struct BufferItem
{
    uint32_t set, binding;
    Buffer   buffer;
    bool     read;
};

struct Job
{
    std::string             vert, frag, comp;
    std::vector<Slot>       slots;
    std::vector<Item>       items;
    std::vector<BufferItem> buffers;
    std::vector<uint32_t>   readImages;
    std::vector<uint8_t>    push;
    std::vector<VkVertexInputAttributeDescription>   attributes;
    std::vector<std::pair<uint32_t, uint32_t>>       colours; // place, format
    Buffer                                           vertices{};
    uint32_t                                         stride = 0, capture = 0;
    bool                                             depth = false;
};

struct Texture
{
    Image    image;
    uint32_t bytes = 0;
};

[[nodiscard]] VkDescriptorType typeOf(const std::string& kind)
{
    return kind == "uniform"    ? VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER
           : kind == "buffer"   ? VK_DESCRIPTOR_TYPE_STORAGE_BUFFER
           : kind == "sampler"  ? VK_DESCRIPTOR_TYPE_SAMPLER
           : kind == "combined" ? VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER
           : kind == "sampled"  ? VK_DESCRIPTOR_TYPE_SAMPLED_IMAGE
                                : VK_DESCRIPTOR_TYPE_STORAGE_IMAGE;
}

class Runner
{
public:
    explicit Runner(Base& theBase) : base{theBase}, out{"out.bin", std::ios::binary}
    {
        std::ifstream file{"data.bin", std::ios::binary};
        data.assign(std::istreambuf_iterator<char>{file}, {});
        plain   = base.makeSampler({.filter = VK_FILTER_NEAREST, .mip = VK_SAMPLER_MIPMAP_MODE_NEAREST});
        compare = base.makeSampler({.filter = VK_FILTER_NEAREST, .mip = VK_SAMPLER_MIPMAP_MODE_NEAREST, .compare = VK_COMPARE_OP_GREATER_OR_EQUAL});
        first   = static_cast<uint32_t>(base.option("first", 0));
        xfb     = VK_BUFFER_USAGE_TRANSFORM_FEEDBACK_BUFFER_BIT_EXT;
    }

    void run()
    {
        std::ifstream file{"jobs.txt"};
        std::string   text;
        Job           job;
        while (std::getline(file, text))
        {
            std::istringstream line{text};
            std::string        word;
            line >> word;
            if (word == "job")
            {
                job   = {};
                quiet = number < first;
                std::ofstream{"now.txt"} << text << "\n"; // (what it was at when it broke off)
            }
            else if (word == "image")
            {
                makeTexture(line);
            }
            else if (word == "end")
            {
                if (number++ >= first)
                {
                    go(job);
                    jobs++;
                }
            }
            else if (!quiet)
            {
                read(job, word, line);
            }
        }
    }

    uint32_t jobs = 0;

private:
    void makeTexture(std::istringstream& line)
    {
        uint32_t dim, format, side, depth, layers, samples, array, stored;
        size_t   offset, bytes;
        line >> dim >> format >> side >> depth >> layers >> samples >> array >> stored >> offset >> bytes;
        const auto vk = static_cast<VkFormat>(format);
        Texture    made;
        made.bytes = formatInfo(vk).bytes;
        made.image = base.makeImage({.format  = vk,
                                     .width   = side,
                                     .height  = side,
                                     .depth   = depth,
                                     .layers  = layers,
                                     .samples = samples,
                                     .usage   = copySource | copyTarget | (stored != 0 ? storageImage : sampledImage),
                                     .cube    = dim == 3,
                                     .array   = array != 0});
        const VkImageAspectFlags aspect  = formatInfo(vk).aspects;
        const Buffer             staging = base.makeBuffer(bytes, VK_BUFFER_USAGE_TRANSFER_SRC_BIT, Mem::upload);
        base.write(staging, data.data() + offset, bytes);
        base.run([&](VkCommandBuffer cmd)
        {
            base.barrier(cmd, made.image, use::nothing, use::copyTo);
            if (samples > 1) // each layer one colour
            {
                for (uint32_t l = 0; l < layers; l++)
                {
                    VkClearColorValue             colour;
                    const VkImageSubresourceRange range{aspect, 0, 1, l, 1};
                    std::copy_n(data.data() + offset + l * sizeof(colour), sizeof(colour), reinterpret_cast<uint8_t*>(&colour));
                    vkCmdClearColorImage(cmd, made.image.image, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, &colour, 1, &range);
                }
            }
            else
            {
                const VkBufferImageCopy copy{.imageSubresource = {aspect, 0, 0, layers}, .imageExtent = {side, side, depth}};
                vkCmdCopyBufferToImage(cmd, staging.buffer, made.image.image, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 1, &copy);
            }
            base.barrier(cmd, made.image, use::copyTo, stored != 0 ? use::anything : in(use::anything, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL));
        });
        Buffer done = staging;
        base.destroy(done);
        textures.push_back(made);
    }

    void read(Job& job, const std::string& word, std::istringstream& line)
    {
        if (word == "table")
        {
            Slot        slot;
            std::string kind;
            line >> slot.set >> slot.binding.binding >> kind >> slot.binding.count;
            slot.binding.type  = typeOf(kind);
            slot.binding.flags = VK_DESCRIPTOR_BINDING_PARTIALLY_BOUND_BIT;
            job.slots.push_back(slot);
        }
        else if (word == "item")
        {
            Item item;
            line >> item.set >> item.binding >> item.index >> item.image;
            job.items.push_back(item);
        }
        else if (word == "buffer")
        {
            BufferItem item{};
            size_t     bytes, offset;
            line >> item.set >> item.binding >> bytes >> offset >> item.read;
            item.buffer = base.makeBuffer(bytes, VK_BUFFER_USAGE_STORAGE_BUFFER_BIT | VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT, Mem::readback);
            base.write(item.buffer, data.data() + offset, bytes);
            job.buffers.push_back(item);
        }
        else if (word == "push")
        {
            size_t offset, bytes;
            line >> offset >> bytes;
            job.push.assign(data.begin() + static_cast<ptrdiff_t>(offset), data.begin() + static_cast<ptrdiff_t>(offset + bytes));
        }
        else if (word == "attribute")
        {
            uint32_t location, format, offset;
            line >> location >> format >> offset;
            job.attributes.push_back({location, 0, static_cast<VkFormat>(format), offset});
        }
        else if (word == "vertices")
        {
            size_t offset, bytes;
            line >> job.stride >> offset >> bytes;
            job.vertices = base.makeBuffer(bytes, VK_BUFFER_USAGE_VERTEX_BUFFER_BIT, Mem::upload);
            base.write(job.vertices, data.data() + offset, bytes);
        }
        else if (word == "capture")
        {
            line >> job.capture;
        }
        else if (word == "colour")
        {
            uint32_t place, format;
            line >> place >> format;
            job.colours.emplace_back(place, format);
        }
        else if (word == "depth")
        {
            job.depth = true;
        }
        else if (word == "readimage")
        {
            uint32_t image;
            line >> image;
            job.readImages.push_back(image);
        }
        else if (word == "shader")
        {
            std::string stage, name;
            line >> stage >> name;
            name                                                                      = name.substr(0, name.rfind('.'));
            (stage == "vert" ? job.vert : stage == "frag" ? job.frag : job.comp) = name;
        }
        else
        {
            fatal("a line that means nothing: %s", word.c_str());
        }
    }

    void save(const void* bytes, size_t count)
    {
        out.write(static_cast<const char*>(bytes), static_cast<std::streamsize>(count));
        out.flush();
    }

    void save(const Buffer& buffer, size_t count)
    {
        const std::vector<uint8_t> bytes = base.read(buffer, count);
        save(bytes.data(), bytes.size());
    }

    /// An image's bytes, all of its layers.
    void save(const Image& image, uint32_t texel, Use now)
    {
        const size_t bytes = size_t{texel} * image.desc.width * image.desc.height * image.desc.depth * image.desc.layers;
        Buffer       back  = base.makeBuffer(bytes, VK_BUFFER_USAGE_TRANSFER_DST_BIT, Mem::readback);
        base.run([&](VkCommandBuffer cmd)
        {
            base.barrier(cmd, image, now, use::copyFrom);
            const VkBufferImageCopy copy{.imageSubresource = {formatInfo(image.desc.format).aspects, 0, 0, image.desc.layers},
                                         .imageExtent      = {image.desc.width, image.desc.height, image.desc.depth}};
            vkCmdCopyImageToBuffer(cmd, image.image, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, back.buffer, 1, &copy);
            base.barrier(cmd, image, use::copyFrom, now);
            base.barrier(cmd, use::copyTo, use::host);
        });
        save(back, bytes);
        base.destroy(back);
    }

    void go(Job& job)
    {
        uint32_t sets = 0;
        for (const Slot& slot : job.slots)
        {
            sets = std::max(sets, slot.set + 1);
        }
        std::vector<VkDescriptorSetLayout> layouts;
        std::vector<VkDescriptorSet>       bound;
        for (uint32_t s = 0; s < sets; s++)
        {
            std::vector<Binding> bindings;
            for (const Slot& slot : job.slots)
            {
                if (slot.set == s)
                {
                    bindings.push_back(slot.binding);
                }
            }
            layouts.push_back(base.makeSetLayout(bindings));
            bound.push_back(base.makeSet(layouts.back()));
        }
        for (const Slot& slot : job.slots)
        {
            if (slot.binding.type == VK_DESCRIPTOR_TYPE_SAMPLER)
            {
                for (uint32_t i = 0; i < slot.binding.count; i++) // (number 1 compares: shader_run.py's handles know)
                {
                    base.bind(bound[slot.set], slot.binding.binding, slot.binding.type, VK_NULL_HANDLE, VK_IMAGE_LAYOUT_UNDEFINED, i == 1 ? compare : plain, i);
                }
            }
        }
        for (const Item& item : job.items)
        {
            const Texture& texture = textures.at(item.image);
            for (const Slot& slot : job.slots)
            {
                if (slot.set == item.set && slot.binding.binding == item.binding)
                {
                    const bool stored = slot.binding.type == VK_DESCRIPTOR_TYPE_STORAGE_IMAGE;
                    base.bind(bound[slot.set],
                              item.binding,
                              slot.binding.type,
                              texture.image.view,
                              stored ? VK_IMAGE_LAYOUT_GENERAL : VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL,
                              slot.binding.type != VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER ? VK_NULL_HANDLE
                              : texture.image.desc.format == VK_FORMAT_D32_SFLOAT            ? compare
                                                                                             : plain,
                              item.index);
                }
            }
        }
        for (const BufferItem& item : job.buffers)
        {
            for (const Slot& slot : job.slots)
            {
                if (slot.set == item.set && slot.binding.binding == item.binding)
                {
                    base.bind(bound[slot.set], item.binding, slot.binding.type, item.buffer);
                }
            }
        }
        const VkPipelineLayout layout = base.makePipelineLayout(layouts, static_cast<uint32_t>(job.push.size()));
        const auto             start  = [&](VkCommandBuffer cmd, VkPipelineBindPoint point, VkPipeline pipeline)
        {
            vkCmdBindPipeline(cmd, point, pipeline);
            if (!bound.empty())
            {
                vkCmdBindDescriptorSets(cmd, point, layout, 0, static_cast<uint32_t>(bound.size()), bound.data(), 0, nullptr);
            }
            if (!job.push.empty())
            {
                vkCmdPushConstants(cmd, layout, VK_SHADER_STAGE_ALL, 0, static_cast<uint32_t>(job.push.size()), job.push.data());
            }
        };
        if (!job.comp.empty())
        {
            const VkPipeline pipeline = base.makeCompute({.layout = layout, .shader = job.comp});
            base.run([&](VkCommandBuffer cmd)
            {
                start(cmd, VK_PIPELINE_BIND_POINT_COMPUTE, pipeline);
                vkCmdDispatch(cmd, 2, 2, 1);
                base.barrier(cmd, use::compute, use::anything);
            });
        }
        else
        {
            draw(job, layout, start);
        }
        for (BufferItem& item : job.buffers)
        {
            if (item.read)
            {
                save(item.buffer, item.buffer.size);
            }
        }
        for (const uint32_t i : job.readImages)
        {
            save(textures.at(i).image, textures.at(i).bytes, use::anything);
        }
        for (BufferItem& item : job.buffers)
        {
            base.destroy(item.buffer);
        }
    }

    template <typename Start>
    void draw(Job& job, VkPipelineLayout layout, const Start& start)
    {
        GraphicsDesc        desc{.layout = layout, .vert = job.vert, .frag = job.frag};
        std::vector<Image>  images;
        std::vector<Target> targets;
        for (const auto& [place, format] : job.colours)
        {
            desc.colours.resize(place + 1, VK_FORMAT_UNDEFINED);
            targets.resize(place + 1);
            desc.colours[place] = static_cast<VkFormat>(format);
            images.push_back(base.makeImage({.format = desc.colours[place], .width = size, .height = size, .usage = colourTarget | copySource}));
            targets[place].view = images.back().view;
            for (uint32_t i = 0; i < 4; i++)
            {
                targets[place].clear.color.float32[i] = 12345.f;
            }
        }
        const Image  depth = base.makeImage({.format = VK_FORMAT_D32_SFLOAT, .width = size, .height = size, .usage = depthTarget | copySource});
        const Target depthTo{.view = depth.view};
        desc.depth      = VK_FORMAT_D32_SFLOAT;
        desc.depthTest  = true;
        desc.depthWrite = true;
        desc.depthOp    = VK_COMPARE_OP_ALWAYS;
        Buffer caught{};
        if (job.capture != 0)
        {
            desc.topology = VK_PRIMITIVE_TOPOLOGY_POINT_LIST;
            caught        = base.makeBuffer(size_t{job.capture} * vertexCount, xfb, Mem::readback);
            if (!job.attributes.empty())
            {
                desc.vertexBindings   = {{0, job.stride, VK_VERTEX_INPUT_RATE_VERTEX}};
                desc.vertexAttributes = job.attributes;
            }
        }
        const VkPipeline pipeline = base.makeGraphics(desc);
        base.run([&](VkCommandBuffer cmd)
        {
            for (const Image& image : images)
            {
                base.barrier(cmd, image, use::nothing, use::colour);
            }
            base.barrier(cmd, depth, use::nothing, use::depth);
            base.beginRendering(cmd, {size, size}, targets, {.depth = &depthTo});
            start(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, pipeline);
            if (job.capture != 0)
            {
                const VkDeviceSize zero = 0;
                if (!job.attributes.empty())
                {
                    vkCmdBindVertexBuffers(cmd, 0, 1, &job.vertices.buffer, &zero);
                }
                vkCmdBindTransformFeedbackBuffersEXT(cmd, 0, 1, &caught.buffer, &zero, &caught.size);
                vkCmdBeginTransformFeedbackEXT(cmd, 0, 0, nullptr, nullptr);
                vkCmdDraw(cmd, vertexCount, 1, 0, 0);
                vkCmdEndTransformFeedbackEXT(cmd, 0, 0, nullptr, nullptr);
            }
            else
            {
                vkCmdDraw(cmd, 3, 1, 0, 0);
            }
            vkCmdEndRendering(cmd);
            base.barrier(cmd, use::anything, use::anything);
        });
        for (const Image& image : images)
        {
            save(image, formatInfo(image.desc.format).bytes, use::colour);
        }
        if (job.depth)
        {
            save(depth, 4, use::depth);
        }
        if (job.capture != 0)
        {
            save(caught, caught.size);
            base.destroy(caught);
        }
        if (job.vertices.buffer != VK_NULL_HANDLE)
        {
            base.destroy(job.vertices);
        }
        for (Image& image : images)
        {
            base.destroy(image);
        }
        Image done = depth;
        base.destroy(done);
    }

    static constexpr uint32_t vertexCount = 48; // (shader_run.py's VERTICES)

    Base&                base;
    std::ofstream        out;
    std::vector<uint8_t> data;
    std::vector<Texture> textures;
    VkSampler            plain = VK_NULL_HANDLE, compare = VK_NULL_HANDLE;
    VkBufferUsageFlags   xfb   = 0;
    uint32_t             first = 0, number = 0; // the first job that runs, and the one that is read
    bool                 quiet = false;
};
} // namespace

int main(int argc, char** argv)
{
    VkPhysicalDeviceTransformFeedbackFeaturesEXT feedback{.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_TRANSFORM_FEEDBACK_FEATURES_EXT,
                                                          .transformFeedback = VK_TRUE};

    Base base{argc, argv, {.name = "same", .extraExtensions = {"VK_EXT_transform_feedback"}, .extraFeatures = &feedback}};
    Runner runner{base};
    runner.run();
    value("jobs", runner.jobs);
    return base.finish();
}
