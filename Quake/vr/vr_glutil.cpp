// vr_glutil.cpp -- the offscreen targets every effect draws into (vr_glutil.hpp).

#include "vr_glutil.hpp"
#include "q_stdinc.h"
#include "console.h"
#include "cvar.h"
#include "r_passes.h"
#include "vr_testkit.hpp"

#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/String/String.hpp"
#include "Zancle/String/ToString.hpp"

#ifndef QVR_RELEASE
namespace
{
// A float cvar cannot hold all thirty flags. Parse the original decimal
// value once per change and disable experiments on malformed input.
constexpr int parseRendererMask(const char* p)
{
    unsigned mask = 0;
    for (; *p; ++p)
    {
        if (*p < '0' || *p > '9')
            return 0;
        mask = mask * 10u + static_cast<unsigned>(*p - '0');
        if (mask > 0x3FFFFFFFu)
            return 0;
    }
    return static_cast<int>(mask);
}

static_assert(parseRendererMask("536870913") == ((1 << 29) | 1));
static_assert(parseRendererMask("1073741824") == 0 && parseRendererMask("1.5") == 0);
} // namespace

extern "C" int  r_perf_mask = 0;
extern "C" void R_PerfMaskChanged(cvar_t* var)
{
    r_perf_mask = parseRendererMask(var->string);
}
#endif

namespace qvr::gfx
{

int targetsMade = 0;

namespace
{

struct TargetMade
{
    const char* name;
    int         count;
};
za::Vector<TargetMade> targetsMadeNamed; // by name, in the order first made (the main thread's)

void noteMade(const char* name, int w, int h, int wasW, int wasH)
{
    targetsMade++;
    TargetMade* named = nullptr;
    for (TargetMade& n : targetsMadeNamed)
    {
        if (ZA_STRCMP(n.name, name) == 0)
        {
            named = &n;
        }
    }
    if (!named)
    {
        targetsMadeNamed.pushBack({name, 0});
        named = &targetsMadeNamed.back();
    }
    named->count++;
    Con_DPrintf("VR: render target \"%s\" made at %dx%d (was %dx%d), %d times so far\n", name, w, h, wasW, wasH, named->count);
}

[[nodiscard]] bool isDepth(qvk_format format)
{
    return format == QVK_D16 || format == QVK_D32F || format == QVK_D32F_S8 || format == QVK_D24_S8;
}

} // namespace

za::String targetsMadeByName()
{
    za::String out;
    for (const TargetMade& n : targetsMadeNamed)
    {
        out += (out.empty() ? "" : " ") + za::String{n.name} + ":" + za::toString(n.count);
    }
    return out;
}

void RenderTarget::destroy()
{
    qvk_image_destroy(&image); // (freed once the frames that use it are done)
    *this = RenderTarget{};
}

bool RenderTarget::ensure(const int w, const int h, const RenderTargetFormat& format, const char* name)
{
    int wanted = 1;
    while (format.mipmaps && za::max(w, h) >> wanted)
    {
        wanted++;
    }
    const auto sampler = static_cast<qvk_sampler>(format.sampler | (wanted > 1 ? QVK_MIP_LINEAR : 0));
    const uint32_t use = QVK_DRAWN | QVK_COPIED | (format.stored ? QVK_STORED : 0u) | (format.inVertex ? QVK_IN_VERTEX : 0u);
    if (tex && width == w && height == h && levels == wanted && qvk_image_info(image)->format == format.format &&
        (qvk_image_info(image)->use & use) == use)
    {
        tex = qvk_sample(image, sampler); // (another sampler needs no other image)
        return true;
    }
    if (w < 1 || h < 1 || w > qvk_device()->max_image || h > qvk_device()->max_image)
    {
        return false; // (refused, the last image stays)
    }
    noteMade(name, w, h, width, height);
    destroy();
    const qvk_image_desc desc{.name = name, .format = format.format, .width = w, .height = h, .levels = wanted, .use = use};
    image  = qvk_image_create(&desc);
    tex    = qvk_sample(image, sampler);
    width  = w;
    height = h;
    levels = wanted;
    // Read or drawn over before its first own content, as some are (a board that is drawn a part at a time): black, not
    // whatever the memory held.
    const float nothing[4]{};
    qvk_image_clear(image, nothing);
    return true;
}

qvk_cmd* beginTarget(const RenderTarget& target, qvk_stream stream, const char* name, const float* clear)
{
    qvk_pass    pass{};
    const bool  depth = isDepth(qvk_image_info(target.image)->format);
    qvk_target& into  = depth ? pass.depth : pass.color[0];
    pass.name         = name;
    into.image        = target.image;
    into.load         = clear ? QVK_CLEAR : QVK_DISCARD;
    for (int i = 0; clear && i < (depth ? 1 : 4); i++)
    {
        into.clear[i] = clear[i];
    }
    qvk_cmd* const c = R_BeginPass(stream, &pass, 1, nullptr);
    if (c)
    {
        const qvk_view none{}; // (an effect that reads the view's gives its own)
        qvk_set_view(c, &none);
    }
    return c;
}

// vr_rendertarget_test (Debug > Tests): a target that can't be made is noticed and the last image stays; what is drawn
// into one is there; one made again is black; the levels, the format and the size are what was asked for.
void renderTargetTest()
{
    constexpr const char* const name = "vr_rendertarget_test";
    const int                   most = qvk_device()->max_image;
    testkit::Tally              t;
    RenderTarget                target;
    const auto                  pixelIs = [&target](int x, int y, int level, const za::U8(&want)[4])
    {
        za::U8 pixel[4]{};
        return qvk_read(target.image, level, 0, {x, y, 1, 1}, QVK_RGBA8, pixel) && pixel[0] == want[0] &&
               pixel[1] == want[1] && pixel[2] == want[2] && pixel[3] == want[3];
    };
    const auto fill = [&target](const float (&rgba)[4])
    { R_EndPass(beginTarget(target, QVK_BEFORE, "target test", rgba)); };

    (void)t.check(target.ensure(64, 64, {}, "target test") && target.tex != 0, name, "a first target");
    (void)t.check(pixelIs(5, 60, 0, {0, 0, 0, 0}), name, "a new target isn't black");
    fill({1.f, 0.f, 0.f, 1.f});
    (void)t.check(pixelIs(32, 32, 0, {255, 0, 0, 255}), name, "a pass into the target doesn't clear it");
    const qvk_tex   tex   = target.tex;
    const qvk_image image = target.image;
    (void)t.check(target.ensure(64, 64, {}, "target test") && target.image.id == image.id, name, "the same size is made again");
    (void)t.check(!target.ensure(most + 1, 64, {}, "target test"), name, "a target larger than the device's is not noticed");
    (void)t.check(!target.ensure(64, 0, {}, "target test"), name, "a target of no size is not noticed");
    (void)t.check(target.tex == tex && target.image.id == image.id && target.width == 64 && target.height == 64,
                  name,
                  "the last target is gone");
    (void)t.check(pixelIs(32, 32, 0, {255, 0, 0, 255}), name, "the last image is gone");
    (void)t.check(target.ensure(3072, 3072, {}, "target test") && target.image.id != image.id, name, "a large target");
    (void)t.check(pixelIs(3071, 0, 0, {0, 0, 0, 0}), name, "a target made again isn't black");

    const float half[4]{0.5f, 0.25f, 1.f, 1.f};
    (void)t.check(target.ensure(64, 32, {.format = QVK_RGBA16F, .mipmaps = true}, "target test") && target.levels == 7,
                  name,
                  "its levels");
    R_EndPass(beginTarget(target, QVK_BEFORE, "target test", half));
    qvk_mips(qvk_stream_cmd(QVK_BEFORE), target.image, -1);
    float      last[4]{};
    const bool read = qvk_read(target.image, 6, 0, {0, 0, 1, 1}, QVK_RGBA32F, last);
    (void)t.check(read && last[0] == half[0] && last[1] == half[1] && last[2] == half[2],
                  name,
                  "its last level isn't the first's mean");
    (void)t.check(target.ensure(64, 32, {.format = QVK_RGBA8, .mipmaps = true}, "target test") &&
                      qvk_image_info(target.image)->format == QVK_RGBA8,
                  name,
                  "another format of the same size is not made");

    const qvk_image last8 = target.image;
    (void)t.check(target.ensure(64, 32, {.sampler = QVK_NEAREST, .mipmaps = true}, "target test") &&
                      target.image.id == last8.id &&
                      target.tex == qvk_sample(last8, static_cast<qvk_sampler>(QVK_NEAREST | QVK_MIP_LINEAR)),
                  name,
                  "another sampler: the same image, read by it");
    (void)t.check(target.ensure(64, 32, {.mipmaps = true, .stored = true}, "target test") &&
                      target.image.id != last8.id && (qvk_image_info(target.image)->use & QVK_STORED),
                  name,
                  "an image for dispatches is not made");

    const qvk_image fragmentOnly = target.image;
    (void)t.check(target.ensure(64, 32, {.mipmaps = true, .stored = true, .inVertex = true}, "target test") &&
                      target.image.id != fragmentOnly.id && (qvk_image_info(target.image)->use & QVK_IN_VERTEX),
                  name,
                  "a new vertex reader needs vertex-stage barriers");

    const float far0 = 0.25f;
    float       z    = 0.f;
    (void)t.check(target.ensure(64, 64, {.format = QVK_D32F, .sampler = QVK_LINEAR | QVK_SHADOW}, "target test"),
                  name,
                  "a depth target");
    R_EndPass(beginTarget(target, QVK_BEFORE, "target test", &far0));
    (void)t.check(qvk_read(target.image, 0, 0, {9, 9, 1, 1}, QVK_R32F, &z) && z == far0, name, "a depth target's depth");
    target.destroy();
    (void)t.check(target.image.id == 0 && target.tex == 0 && target.width == 0, name, "a target destroyed");
    t.verdict(name);
}

} // namespace qvr::gfx
