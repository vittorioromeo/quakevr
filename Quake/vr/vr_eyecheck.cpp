// vr_eyecheck.cpp -- is there a picture in the headset's eyes? (quest2black, 2026-12-23.)
//
// A Quest 2 played on, sound and input, with a black view. Its GPU is not one we have, so the game looks for itself, on
// the Quest only:
//
// - The look (lookAt): from two seconds after a map is up, once a second, strips of each eye's finished image are copied
//   with the frame and judged when they are there (frame), without a wait for the GPU, until the answer is known; then
//   nothing more until the next map. Rays from the eye into the level say whether it
//   should be black: only where most of them end at lit walls does a black image count (a dark corner, a head in a wall,
//   a fade, water or an intermission never do; the sky says nothing: a map's own may be black).
// - The ladder (feed): black three looks in a row, and the eyes are drawn the next simpler way (Way), looked at again.
//   A picture ends it. Black every way: back to the usual one, and the log says so.
// - The memory: crash/eye_way.txt keeps the way for this chip, driver and app version, so that later starts begin with
//   it; another version of the app or the driver starts anew.
// - A finished image that is not black, with a headset that shows nothing, is a fault past the game's drawing: the log's
//   line says there is a picture.
// - A lost device isn't its business: it answers nothing, the core says so and ends the game (vk/vk_device.c vk_must).
//
// vr_eyecheck: what is known now. vr_eyecheck_test: the ladder and its memory on made-up looks. vr_eyecheck_test live <n>:
// the check on this run's own eyes (the PC's too), each image painted black before it is looked at until way n is reached.

#include "vr_eyecheck.hpp"

#include "q_stdinc.h"
#include "sys.h"
#include "common.h"
#include "cmd.h"
#include "console.h"
#include "client.h"
#include "client_seat.h"
#include "host.h"
#include "glquake.h"
#include "r_passes.h"
#include "render.h"
#include "strl_fn.h"
#include "vr_api_fs.h"
#include "vr_api_runtime.h"
#include "vr_files.hpp"
#include "vr_gatetransition.hpp"
#include "vr_seat_ctx.hpp"
#include "vr_strings.hpp"
#include "vr_testkit.hpp"
#include "vr_trace_client.hpp"
#include "cvars/vr_cvars_xr.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strlen.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/String/String.hpp"

#include <glm/vec3.hpp>

#include <cstdlib>

extern "C" char com_gamedir[];
extern "C" void VR_GPUStep(const char* fmt, ...);

extern "C" void vk_window_runtimes(void (*draw)(qvk_image to), const byte* rows, int w, int h, int wrong[3]); // vk/vk_selftest_window.c

namespace qvr::eyecheck
{
namespace
{

constexpr int   wayCount       = static_cast<int>(Way::Count);
constexpr float pictureShare   = 0.02f; // of the pixels read not black: a picture
constexpr float expectedShare  = 0.6f;  // of the rays at something lit: the image should not be black
constexpr int   litLevel       = 40;    // a lit wall's light (0..255)
constexpr int   blackLooks     = 3;     // in a row
constexpr float firstLookAfter = 2.f;   // s after a map is up, or a new way
constexpr int   blackBelow     = 4;     // of 255, each channel: black (the dither's and the grade's floor)

constexpr const char* wayNames[wayCount] = {
    "as usual",
    "plain eye images (no foveation, no in-tile pass)",
    "plain eye images and full world and model shaders",
};

struct Look
{
    bool  usable;   // nothing covers the view
    float picture;  // the share of the pixels not black (the better eye's)
    float expected; // the share of the rays that end at something lit
};

enum class Answer
{
    Wait,     // no word on this look
    Black,    // black though it should not be: looked at again
    Next,     // the next way from now on
    AllBlack, // no way gave a picture
    Picture
};

[[nodiscard]] Answer feed(Ladder& l, const Look& look)
{
    if (l.known || !look.usable)
    {
        return Answer::Wait;
    }
    if (look.picture >= pictureShare)
    {
        l.black = 0;
        l.known = true;
        return Answer::Picture; // (in a dark room too)
    }
    if (look.expected < expectedShare)
    {
        return Answer::Wait;
    }
    if (++l.black < blackLooks)
    {
        return Answer::Black;
    }
    l.black        = 0;
    const int next = static_cast<int>(l.way) + 1;
    if (!l.triedAll && next < wayCount)
    {
        l.way = static_cast<Way>(next);
        return Answer::Next;
    }
    l.way      = Way::Usual;
    l.triedAll = true;
    l.known    = true;
    return Answer::AllBlack;
}

// crash/eye_way.txt: the way, and whose it is.
[[nodiscard]] za::String memoryText(const Ladder& l, const char* chip, const char* app)
{
    return za::String{va("way %d%s\nchip %s\napp %s\n", static_cast<int>(l.way), l.triedAll ? " none" : "", chip, app)};
}

// The ladder as `text` remembers it for this chip and app; false (and l as it was): another's, or no such file's text.
[[nodiscard]] bool remember(Ladder& l, const char* text, const char* chip, const char* app)
{
    int way = -1;
    if (sscanf(text, "way %d", &way) != 1 || way < 0 || way >= wayCount)
    {
        return false;
    }
    Ladder kept{static_cast<Way>(way), 0, false, false};
    kept.triedAll = strings::startsWith(text, va("way %d none\n", way));
    if (memoryText(kept, chip, app) != text)
    {
        return false;
    }
    l = kept;
    return true;
}

[[nodiscard]] za::String memoryPath()
{
    return za::String{com_gamedir} + (state().test ? "/crash/eye_way_test.txt" : "/crash/eye_way.txt");
}

void keepWay()
{
    const za::String path = memoryPath();
    COM_CreatePath(za::String{path}.data());
    if (!files::writeText(path.cStr(), memoryText(state().ladder, state().chip, VR_BuildVersion())))
    {
        Con_Warning("VR: eyes check: %s could not be written: the next start tries the ways again\n", path.cStr());
    }
}

// Of 25 rays over the middle of the view, the share of those that end at a wall whose wall is lit (0: too few do; the
// sky's do not count, it may be a black one).
[[nodiscard]] float expectedLight(const SeatCtx& ctx)
{
    qmodel_t* const world = ctx.client().worldmodel;
    if (world->type != mod_brush)
    {
        return 0.f;
    }
    const glm::vec3 eye = ctx.eye();
    vec3_t          at{eye.x, eye.y, eye.z};
    if (const mleaf_t* leaf = Mod_PointInLeaf(at, world); !leaf || leaf->contents != CONTENTS_EMPTY)
    {
        return 0.f;
    }
    int lit = 0, walls = 0;
    for (int i = 0; i < 25; i++)
    {
        const float x = static_cast<float>(i % 5 - 2) * 0.3f, y = static_cast<float>(i / 5 - 2) * 0.3f;
        glm::vec3   ray;
        for (int c = 0; c < 3; c++)
        {
            ray[c] = vpn[c] + vright[c] * x + vup[c] * y;
        }
        const trace_t hit = worldtrace::worldOnly(eye, eye + ray * 4096.f);
        vec3_t        p;
        for (int c = 0; c < 3; c++)
        {
            p[c] = hit.endpos[c] - ray[c] * 4.f;
        }
        const mleaf_t* leaf = Mod_PointInLeaf(p, world);
        if (leaf && leaf->contents == CONTENTS_SKY)
        {
            continue;
        }
        walls++;
        lightcache_t cache{};
        vec3_t       colour;
        lit += R_LightPointColor(p, 0.f, &cache, colour) >= litLevel ? 1 : 0;
    }
    return lit >= 8 ? static_cast<float>(lit) / static_cast<float>(walls) : 0.f;
}

[[nodiscard]] const qmodel_t* currentWorld()
{
    const qmodel_t* world = nullptr;
    seat::withLocalSeat(0, [&](const SeatCtx& ctx) { world = ctx.client().worldmodel; });
    return world;
}

[[nodiscard]] bool uncovered(const SeatCtx& ctx)
{
    return ctx.signedOn() && !ctx.client().intermission && gatetransition::hudShare() >= 1.f &&
           V_SeatView()->blend[3] < 0.25f;
}

[[nodiscard]] qvk_format formatOf(qvk_image image)
{
    return image.id ? qvk_image_info(image)->format : QVK_FMT_NONE;
}

[[nodiscard]] bool readable(qvk_format format) // (read as stored: no sRGB conversion)
{
    return format == QVK_RGBA8 || format == QVK_RGBA8_SRGB || format == QVK_BGRA8;
}

[[nodiscard]] int countLit(const byte* p, int pixels)
{
    int lit = 0;
    for (int i = 0; i < pixels; i++, p += 4)
    {
        lit += p[0] >= blackBelow || p[1] >= blackBelow || p[2] >= blackBelow ? 1 : 0;
    }
    return lit;
}

void drop(Strips& s)
{
    for (uint32_t& ticket : s.tickets)
    {
        if (ticket)
        {
            qvk_read_free(ticket);
        }
        ticket = 0;
    }
}

[[nodiscard]] bool underWay()
{
    return state().strips[0].tickets[0] != 0;
}

void dropLook()
{
    drop(state().strips[0]);
    drop(state().strips[1]);
}

// Copies of the image's strips recorded into the eyes' stream; false (and none kept): it can't be read, which says
// nothing about the picture. The rectangle's rows are GL's, as paintBlack's: a runtime's image is turned by the core.
[[nodiscard]] bool copyStrips(Strips& s, qvk_image image, int layer, int x, int y, int width, int height)
{
    const qvk_format format = formatOf(image);
    const int        rows   = za::min(Strips::rows, height);
    s.pixels                = width * rows;
    for (int i = 0; i < Strips::count; i++)
    {
        const int at = za::max(0, za::min((2 * i + 1) * height / (2 * Strips::count) - rows / 2, height - rows));
        s.tickets[i] = readable(format)
                           ? qvk_read_later(qvk_stream_cmd(QVK_EYES), image, 0, layer, qvk_rect{x, y + at, width, rows}, format)
                           : 0;
        if (!s.tickets[i])
        {
            drop(s);
            return false;
        }
    }
    return true;
}

[[nodiscard]] bool arrived(const Strips& s)
{
    for (const uint32_t ticket : s.tickets)
    {
        if (!ticket || !qvk_read_map(ticket))
        {
            return false;
        }
    }
    return true;
}

// The share of the pixels not black in strips that have arrived.
[[nodiscard]] float sharePicture(const Strips& s)
{
    int lit = 0;
    for (const uint32_t ticket : s.tickets)
    {
        lit += countLit(static_cast<const byte*>(qvk_read_map(ticket)), s.pixels);
    }
    return static_cast<float>(lit) / static_cast<float>(Strips::count * s.pixels);
}

// The tests': the share in the whole rectangle, at once (it waits for the GPU); below 0: it can't be read.
[[nodiscard]] float readShare(qvk_image image, int layer, int x, int y, int width, int height)
{
    const qvk_format format = formatOf(image);
    za::Vector<byte> picture(static_cast<za::SizeT>(width) * static_cast<za::SizeT>(height) * 4);
    if (!readable(format) || !qvk_read(image, 0, layer, qvk_rect{x, y, width, height}, format, picture.data()))
    {
        return -1.f;
    }
    return static_cast<float>(countLit(picture.data(), width * height)) / static_cast<float>(width * height);
}

// Match the reads' rectangle. They flip the runtime's images and take the mock's own images as they lie.
// At reduced render scales the unused part of the image must stay outside the painted rectangle.
void paintBlack(qvk_image image, int layer, int x, int y, int width, int height, bool runtime)
{
    qvk_pass pass{.name = "eyes check: black", .flipped = runtime};
    pass.color[0]            = {.image = image, .layer = layer, .load = QVK_LOAD};
    qvk_cmd* const  c        = R_BeginPass(QVK_EYES, &pass, 1, nullptr);
    constexpr float black[4] = {0.f, 0.f, 0.f, 1.f};
    qvk_clear_rect(c, 0, qvk_rect{x, y, width, height}, black);
    R_EndPass(c);
}

void finishTest(Answer answer)
{
    testkit::Tally t;
    const bool     none = state().testUntil == Way::Count;
    t.check(answer == (none ? Answer::AllBlack : Answer::Picture), "vr_eyecheck_test", "the answer");
    t.check(state().ladder.way == (none ? Way::Usual : state().testUntil), "vr_eyecheck_test", "the way it ended on");
    if (!none && state().ladder.way != Way::Usual)
    {
        t.check(foveation() == 0.f, "vr_eyecheck_test", "the runtime's foveation off");
        if (qvk_device()->tiler && state().ladder.way == Way::WholeShaders)
        {
            t.check(VR_ShaderSettings() == 0, "vr_eyecheck_test", "the full shader settings");
        }
    }
    Ladder     kept;
    za::String text;
    const bool read = files::readText(memoryPath().cStr(), text) &&
                      remember(kept, text.cStr(), state().chip, VR_BuildVersion());
    t.check(state().testUntil == Way::Usual || (read && kept.way == state().ladder.way && kept.triedAll == none),
            "vr_eyecheck_test",
            "the way remembered for the next start");
    state().test   = false;
    state().ladder = {}; // (the usual way again)
    t.verdict("vr_eyecheck_test");
}

void takeAnswer(Answer answer)
{
    if (answer == Answer::Wait)
    {
        return;
    }
    const auto shares = []
    { return va("%.1f%% and %.1f%% of the eyes' pixels", state().eyes[0] * 100.f, state().eyes[1] * 100.f); };
    if (answer == Answer::Picture)
    {
        Con_Printf(
            "VR: eyes check: the finished images have a picture (%s not black), drawn %s. If the headset shows "
            "nothing, the fault is after the game's drawing\n",
            shares(),
            wayNames[static_cast<int>(state().ladder.way)]);
    }
    else
    {
        Con_Printf("VR: eyes check: the finished images are BLACK (%s not black, %.0f%% of the view should be lit)%s%s\n",
                   shares(),
                   state().expected * 100.f,
                   answer == Answer::Next       ? ": from now on drawn "
                   : answer == Answer::AllBlack ? ": no way of drawing gave a picture, back to the usual one"
                                                : "",
                   answer == Answer::Next ? wayNames[static_cast<int>(state().ladder.way)] : "");
    }
    if (answer == Answer::Next || answer == Answer::AllBlack)
    {
        VR_GPUStep("eyes check: black, way %d now", static_cast<int>(state().ladder.way));
        keepWay();
        state().nextLook = realtime + firstLookAfter;
    }
    if (state().test && state().ladder.known)
    {
        finishTest(answer);
    }
}

void status_f()
{
    const Ladder& l = state().ladder;
    Con_Printf(
        "vr_eyecheck: the eyes are drawn %s (way %d)%s; %s; the last look: %.1f%% and %.1f%% not black, %.0f%% of "
        "the view should be lit\n",
        wayNames[static_cast<int>(l.way)],
        static_cast<int>(l.way),
        l.triedAll ? ", every way was black" : "",
        l.known        ? "this map's look is over"
        : VR_Android() ? "looking"
                       : "it looks on the Quest only",
        state().eyes[0] * 100.f,
        state().eyes[1] * 100.f,
        state().expected * 100.f);
}

void ladderTest(testkit::Tally& t)
{
    constexpr const char* name  = "vr_eyecheck_test";
    const auto            check = t.named(name);
    constexpr Look        good{true, 0.9f, 1.f}, black{true, 0.f, 1.f};
    constexpr Look        darkRoom{true, 0.f, 0.2f}, fade{false, 0.f, 1.f};
    const auto            feedAll = [](Ladder& l, const Look& look, int times)
    {
        Answer a = Answer::Wait;
        for (int i = 0; i < times; i++)
        {
            a = feed(l, look);
        }
        return a;
    };
    {
        Ladder l;
        check(feed(l, good) == Answer::Picture && l.way == Way::Usual && l.known, "a good image ends it at once");
        check(feedAll(l, black, 9) == Answer::Wait && l.way == Way::Usual, "nothing more on that map");
    }
    {
        Ladder l;
        check(feedAll(l, darkRoom, 50) == Answer::Wait && l.way == Way::Usual && !l.known, "a dark room never counts");
        Ladder loading;
        check(feedAll(loading, fade, 50) == Answer::Wait && loading.black == 0 && feed(loading, black) == Answer::Black &&
                  feed(loading, good) == Answer::Picture && loading.way == Way::Usual && loading.black == 0,
              "a black loading frame before a picture keeps the usual path");
        Ladder lamp;
        check(feed(lamp, Look{true, 0.3f, 0.2f}) == Answer::Picture && lamp.known, "a picture in one ends it");
        check(feedAll(l, fade, 50) == Answer::Wait && l.way == Way::Usual && !l.known, "a covered view never counts");
    }
    {
        Ladder l;
        check(feedAll(l, black, blackLooks - 1) == Answer::Black && l.way == Way::Usual, "two black looks change nothing");
        check(feed(l, black) == Answer::Next && l.way == Way::PlainImages, "the third: plain images");
        check(feedAll(l, black, blackLooks) == Answer::Next && l.way == Way::WholeShaders, "still black: the whole shaders");
        Ladder second = l;
        check(feed(second, good) == Answer::Picture && second.way == Way::WholeShaders, "a picture there: kept");
        check(feedAll(l, black, blackLooks) == Answer::AllBlack && l.way == Way::Usual && l.triedAll, "none: the usual way");
        l.known = false; // (the next map)
        check(feedAll(l, black, blackLooks) == Answer::AllBlack && l.way == Way::Usual, "and no second climb");
    }
    {
        Ladder           l{Way::PlainImages, 0, false, true};
        const za::String text = memoryText(l, "Adreno (TM) 650 | 819.0.0", "1.2.0 abc");
        Ladder           r;
        check(remember(r, text.cStr(), "Adreno (TM) 650 | 819.0.0", "1.2.0 abc") && r.way == Way::PlainImages &&
                  !r.known && !r.triedAll,
              "the way remembered, and looked at again");
        Ladder other;
        check(!remember(other, text.cStr(), "Adreno (TM) 740 | 819.0.0", "1.2.0 abc") && other.way == Way::Usual,
              "another chip's not taken");
        check(!remember(other, text.cStr(), "Adreno (TM) 650 | 837.0.0", "1.2.0 abc") && other.way == Way::Usual,
              "a driver update starts again");
        check(!remember(other, text.cStr(), "Adreno (TM) 650 | 819.0.0", "1.2.1 def") && other.way == Way::Usual,
              "another version's not taken");
        check(!remember(other, "way 7\nchip a\napp b\n", "a", "b") && !remember(other, "", "a", "b") &&
                  other.way == Way::Usual,
              "a damaged file not taken");
        Ladder none{Way::Usual, 0, true, true};
        check(remember(r, memoryText(none, "a", "b").cStr(), "a", "b") && r.triedAll && r.way == Way::Usual,
              "\"none\" remembered");
    }
    Strips strips;
    check(readShare(qvk_image{}, 0, 0, 0, 16, 16) < 0.f && !copyStrips(strips, qvk_image{}, 0, 0, 0, 16, 16) &&
              !strips.tickets[0],
          "an image that can't be read is no black one");
    {
        const qvk_image_desc desc{.name   = "eyes check: a test",
                                  .format = QVK_RGBA8,
                                  .width  = 64,
                                  .height = 48,
                                  .use    = QVK_DRAWN | QVK_COPIED};
        constexpr float      grey[4] = {0.5f, 0.5f, 0.5f, 1.f};
        qvk_image            image   = qvk_image_create(&desc);
        qvk_image_clear(image, grey);
        check(readShare(image, 0, 0, 0, 64, 48) == 1.f, "a grey image is a picture");
        paintBlack(image, 0, 0, 0, 32, 48, false);
        check(readShare(image, 0, 0, 0, 64, 48) == 0.5f, "painted black on its left half: half of one");
        check(readShare(image, 0, 0, 0, 32, 48) == 0.f, "... and that half alone is black");
        paintBlack(image, 0, 0, 0, 64, 24, false);
        // The strips are copied with what is recorded, before the read that submits it.
        Strips     first;
        Strips     tiny;
        const bool copied = copyStrips(first, image, 0, 0, 0, 64, 24) && copyStrips(strips, image, 0, 0, 24, 64, 24) &&
                            copyStrips(tiny, image, 0, 32, 40, 32, 3);
        check(copied && !arrived(first) && !arrived(strips), "strips copied with the frame are not there at once");
        check(readShare(image, 0, 0, 0, 64, 24) == 0.f && readShare(image, 0, 0, 24, 64, 24) == 0.5f,
              "a partial-height mock eye uses its first rows");
        check(arrived(first) && arrived(strips) && arrived(tiny) && sharePicture(first) == 0.f &&
                  sharePicture(strips) == 0.5f && sharePicture(tiny) == 1.f,
              "... and so do its strips, once the GPU is done");
        drop(first);
        drop(strips);
        drop(tiny);
        qvk_image_destroy(&image);
    }
    {
        constexpr int w = 64, h = 48;
        int           wrong[3]{};
        za::Vector<byte> rows(static_cast<za::SizeT>(w * h * 4)); // vk_window_runtimes' grey, its lower left quarter black
        for (int i = 0; i < w * h; i++)
        {
            const bool  black = i % w < w / 2 && i / w < h / 2;
            byte* const p     = &rows[static_cast<za::SizeT>(i * 4)];
            p[0] = p[1] = p[2] = black ? 0 : 51;
            p[3]               = 255;
        }
        dropLook(); // (the callback has no other place for its strips)
        vk_window_runtimes(
            [](qvk_image image)
        {
            paintBlack(image, 0, 0, 0, w / 2, h / 2, true);
            (void)(copyStrips(state().strips[0], image, 0, 0, 0, w / 2, h / 2) &&
                   copyStrips(state().strips[1], image, 0, 0, h / 2, w / 2, h / 2));
        },
            rows.data(),
            w,
            h,
            wrong);
        check(!wrong[2] || (!wrong[0] && !wrong[1]), // (without the core's tests there is nothing to compare)
              va("a runtime's image painted black at its lower left: %d and %d pixels wrong", wrong[0], wrong[1]));
        check(!wrong[2] || (arrived(state().strips[0]) && arrived(state().strips[1]) &&
                            sharePicture(state().strips[0]) == 0.f && sharePicture(state().strips[1]) == 1.f),
              "... its strips there are black, those above them are not");
        dropLook();
    }
}

void test_f()
{
    if (Cmd_Argc() > 2 && !ZA_STRCMP(Cmd_Argv(1), "live"))
    {
        state().ladder    = {};
        state().test      = true;
        state().testUntil = static_cast<Way>(za::max(0, za::min(Q_atoi(Cmd_Argv(2)), wayCount)));
        state().world     = nullptr; // (as a map just up)
        return;
    }
    testkit::Tally t;
    ladderTest(t);
    t.verdict("vr_eyecheck_test");
}

} // namespace

Way way()
{
    return state().ladder.way;
}

float foveation()
{
    return state().ladder.way == Way::Usual ? vr_xr_foveation.value : 0.f;
}

void frame()
{
    if (!underWay())
    {
        return;
    }
    if (currentWorld() != state().world) // (another map: this look says nothing about it)
    {
        dropLook();
        return;
    }
    if (!arrived(state().strips[0]) || !arrived(state().strips[1]))
    {
        return;
    }
    for (int eye = 0; eye < 2; eye++)
    {
        state().eyes[eye] = sharePicture(state().strips[eye]);
    }
    dropLook();
    takeAnswer(feed(state().ladder, Look{state().usable, za::max(state().eyes[0], state().eyes[1]), state().expected}));
}

void lookAt(int eye, qvk_image image, int layer, int x, int y, int width, int height, bool runtime)
{
    if (!VR_Android() && !state().test)
    {
        return;
    }
    if (eye == 0)
    {
        if (underWay()) // (usable and expected are that look's until it is judged)
        {
            state().looking = false;
            return;
        }
        const qmodel_t* const world = currentWorld();
        if (world != state().world) // (a map just up)
        {
            state().world        = world;
            state().ladder.known = false;
            state().ladder.black = 0;
            state().nextLook     = realtime + firstLookAfter;
            state().read         = false;
        }
        state().looking = state().world && !state().ladder.known &&
                          (realtime >= state().nextLook || state().nextLook - realtime > 10.0);
        if (state().looking)
        {
            state().nextLook = realtime + 1.0;
            seat::withLocalSeat(0,
                                [](const SeatCtx& ctx)
            {
                state().usable   = uncovered(ctx);
                state().expected = state().usable ? expectedLight(ctx) : 0.f;
            });
            // (the map's first look read back whatever the light: a picture ends it; then only where black would count)
            state().looking = state().usable && (!state().read || state().expected >= expectedShare);
            state().read    = state().read || state().usable;
        }
    }
    if (!state().looking || width <= 0 || height <= 0)
    {
        return;
    }
    if (state().test && state().ladder.way < state().testUntil)
    {
        paintBlack(image, layer, x, y, width, height, runtime);
    }
    if (!copyStrips(state().strips[eye & 1], image, layer, x, y, width, height))
    {
        Con_Printf("VR: eyes check: the finished image can't be read (format %d): no word on it\n",
                   static_cast<int>(formatOf(image)));
        dropLook();
        state().looking      = false;
        state().ladder.known = true; // (not asked again on this map)
    }
}

extern "C" void VR_EyeCheckStart(const char* renderer, const char* version)
{
    q_snprintf(state().chip, sizeof(state().chip), "%s | %s", renderer ? renderer : "?", version ? version : "?");
    za::String text;
    if (!VR_Android() || !files::readText(memoryPath().cStr(), text))
    {
        return;
    }
    const bool mine = remember(state().ladder, text.cStr(), state().chip, VR_BuildVersion());
    VR_GPUStep("eyes check: %s: way %d",
               mine ? "remembered" : "another chip's, driver's or version's memory left",
               static_cast<int>(state().ladder.way));
    if (mine)
    {
        Con_SafePrintf("VR: eyes check: on this headset an earlier start had black eyes: %s%s\n",
                       state().ladder.triedAll ? "no way of drawing helped, so drawn " : "drawn ",
                       wayNames[static_cast<int>(state().ladder.way)]);
    }
}

extern "C" void VR_EyeCheckInit(void)
{
    Cmd_AddCommand("vr_eyecheck", status_f);
    Cmd_AddCommand("vr_eyecheck_test", test_f);
}

} // namespace qvr::eyecheck
