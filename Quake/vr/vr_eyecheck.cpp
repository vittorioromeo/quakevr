// vr_eyecheck.cpp -- is there a picture in the headset's eyes? (quest2black, 2026-12-23.)
//
// A Quest 2 played on, sound and input, with a black view. Its GPU is not one we have, so the game looks for itself, on
// the Quest only:
//
// - The look (lookAt): from two seconds after a map is up, once a second, some rows of each eye's finished image are read
//   back until the answer is known; then nothing more until the next map. Rays from the eye into the level say whether it
//   should be black: only where most of them end at lit walls does a black image count (a dark corner, a head in a wall,
//   a fade, water or an intermission never do; the sky says nothing: a map's own may be black).
// - The ladder (feed): black three looks in a row, and the eyes are drawn the next simpler way (Way), looked at again.
//   A picture ends it. Black every way: back to the usual one, and the log says so.
// - The memory: crash/eye_way.txt keeps the way for this chip, driver and app version, so that later starts begin with
//   it; another version of the app or the driver starts anew.
// - A finished image that is not black, with a headset that shows nothing, is a fault past the game's drawing: the log's
//   line says there is a picture.
// - OpenGL gone: a context lost to a GPU fault answers nothing and draws nothing, while the game goes on. Asked once a
//   second (a number the driver knows by itself). Gone three times: the next way is remembered and the game ends with
//   the reason, instead of going on black.
// - GL errors (VR_EyeCheckPass) with the pass they came from, while the check looks; the start-up's by its steps
//   (vr_glsafe.cpp VR_GLStep).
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
#include "render.h"
#include "strl_fn.h"
#include "SDL_video.h"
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
extern "C" void VR_GLStep(const char* fmt, ...);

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
constexpr float errorsFor      = 15.f;  // s after a map is up: the GL errors asked for pass by pass

constexpr const char* wayNames[wayCount] = {
    "as usual",
    "plain eye images (no foveation, no in-tile pass)",
    "plain eye images and the whole shaders, made again from their sources",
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

[[nodiscard]] bool uncovered(const SeatCtx& ctx)
{
    return ctx.signedOn() && !ctx.client().intermission && gatetransition::hudShare() >= 1.f &&
           V_SeatView()->blend[3] < 0.25f;
}

// The share of the pixels not black in 24 rows of the image (read as stored: no sRGB conversion); below 0: it could not
// be read, which says nothing about the picture.
[[nodiscard]] float sharePicture(unsigned fbo, int x, int y, int width, int height)
{
    constexpr int rows     = 24;
    GLint         previous = 0;
    glGetIntegerv(GL_READ_FRAMEBUFFER_BINDING, &previous);
    VR_GLErrorsSay(state().pass); // (what waits is not the read's)
    GL_BindFramebufferFunc(GL_READ_FRAMEBUFFER, fbo);
    const GLenum status = GL_CheckFramebufferStatusFunc(GL_READ_FRAMEBUFFER);
    if (status != GL_FRAMEBUFFER_COMPLETE)
    {
        GL_BindFramebufferFunc(GL_READ_FRAMEBUFFER, static_cast<GLuint>(previous));
        Con_Printf("VR: eyes check: the finished image can't be read (status 0x%x): no word on it\n", status);
        return -1.f;
    }
    glPixelStorei(GL_PACK_ALIGNMENT, 1);
    za::Vector<byte> row(static_cast<za::SizeT>(width) * 4);
    int              lit = 0;
    for (int r = 0; r < rows; r++)
    {
        for (byte& b : row)
        {
            b = 0;
        }
        glReadPixels(x, y + (2 * r + 1) * height / (2 * rows), width, 1, GL_RGBA, GL_UNSIGNED_BYTE, row.data());
        for (int i = 0; i < width; i++)
        {
            const byte* p = &row[static_cast<za::SizeT>(i) * 4];
            lit += p[0] >= blackBelow || p[1] >= blackBelow || p[2] >= blackBelow ? 1 : 0;
        }
    }
    const GLenum error = glGetError();
    GL_BindFramebufferFunc(GL_READ_FRAMEBUFFER, static_cast<GLuint>(previous));
    if (error != GL_NO_ERROR)
    {
        Con_Printf("VR: eyes check: the finished image can't be read (GL error 0x%x): no word on it\n", error);
        return -1.f;
    }
    return static_cast<float>(lit) / static_cast<float>(rows * width);
}

void paintBlack(unsigned fbo, int x, int y, int width, int height)
{
    GLint previous = 0;
    glGetIntegerv(GL_DRAW_FRAMEBUFFER_BINDING, &previous);
    GL_BindFramebufferFunc(GL_DRAW_FRAMEBUFFER, fbo);
    glEnable(GL_SCISSOR_TEST);
    glScissor(x, y, width, height);
    constexpr GLfloat black[4] = {0.f, 0.f, 0.f, 1.f};
    GL_ClearBufferfvFunc(GL_COLOR, 0, black);
    glDisable(GL_SCISSOR_TEST);
    GL_BindFramebufferFunc(GL_DRAW_FRAMEBUFFER, static_cast<GLuint>(previous));
}

// Whether OpenGL still answers: a limit the driver knows by itself. (A lost context leaves the value as it was.)
[[nodiscard]] bool glAnswers()
{
    GLint size = -1;
    glGetIntegerv(GL_MAX_TEXTURE_SIZE, &size);
    return size > 0;
}

void askGl()
{
    if (realtime < state().nextAsk && state().nextAsk - realtime <= 1.0) // (the clock may go back)
    {
        return;
    }
    state().nextAsk = realtime + 1.0;
    state().silent  = glAnswers() ? 0 : state().silent + 1;
    if (state().silent < 3)
    {
        return;
    }
    using StatusFn    = GLenum(APIENTRY*)();
    const auto status = reinterpret_cast<StatusFn>(SDL_GL_GetProcAddress("glGetGraphicsResetStatus"));
    const auto next   = static_cast<int>(state().ladder.way) + 1;
    VR_GLStep("eyes check: OpenGL answers no more (reset status 0x%x, error 0x%x), way %d",
              status ? status() : 0u,
              glGetError(),
              static_cast<int>(state().ladder.way));
    Con_Printf(
        "VR: eyes check: OpenGL answers no more (reset status 0x%x, error 0x%x; the last pass \"%s\"): the driver "
        "dropped the game's context, nothing is drawn any more\n",
        status ? status() : 0u,
        glGetError(),
        state().pass);
    state().ladder.triedAll = state().ladder.triedAll || next >= wayCount;
    state().ladder.way      = state().ladder.triedAll ? Way::Usual : static_cast<Way>(next);
    keepWay();
    Sys_Error("The graphics driver stopped drawing (OpenGL answers no more).\nStart the game again: it will draw %s.",
              wayNames[static_cast<int>(state().ladder.way)]);
}

void finishTest(Answer answer)
{
    testkit::Tally t;
    const bool     none = state().testUntil == Way::Count;
    t.check(answer == (none ? Answer::AllBlack : Answer::Picture), "vr_eyecheck_test", "the answer");
    t.check(state().ladder.way == (none ? Way::Usual : state().testUntil), "vr_eyecheck_test", "the way it ended on");
    Ladder     kept;
    za::String text;
    const bool read = files::readText(memoryPath().cStr(), text) &&
                      remember(kept, text.cStr(), state().chip, VR_BuildVersion());
    t.check(state().testUntil == Way::Usual || (read && kept.way == state().ladder.way && kept.triedAll == none),
            "vr_eyecheck_test",
            "the way remembered for the next start");
    state().test     = false;
    state().watching = false;
    state().ladder   = {}; // (the usual way again)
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
        VR_GLStep("eyes check: black, way %d now", static_cast<int>(state().ladder.way));
        keepWay();
        state().nextLook = realtime + firstLookAfter;
        if (state().ladder.way == Way::WholeShaders)
        {
            VR_ProgCacheSetAside("the eyes were black");
        }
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
        "the view should be lit; OpenGL %s\n",
        wayNames[static_cast<int>(l.way)],
        static_cast<int>(l.way),
        l.triedAll ? ", every way was black" : "",
        l.known        ? "this map's look is over"
        : VR_Android() ? "looking"
                       : "it looks on the Quest only",
        state().eyes[0] * 100.f,
        state().eyes[1] * 100.f,
        state().expected * 100.f,
        glAnswers() ? "answers" : "ANSWERS NO MORE");
}

void ladderTest(testkit::Tally& t)
{
    constexpr const char* name = "vr_eyecheck_test";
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
        t.check(feed(l, good) == Answer::Picture && l.way == Way::Usual && l.known, name, "a good image ends it at once");
        t.check(feedAll(l, black, 9) == Answer::Wait && l.way == Way::Usual, name, "nothing more on that map");
    }
    {
        Ladder l;
        t.check(feedAll(l, darkRoom, 50) == Answer::Wait && l.way == Way::Usual && !l.known, name, "a dark room never counts");
        Ladder lamp;
        t.check(feed(lamp, Look{true, 0.3f, 0.2f}) == Answer::Picture && lamp.known, name, "a picture in one ends it");
        t.check(feedAll(l, fade, 50) == Answer::Wait && l.way == Way::Usual && !l.known, name, "a covered view never counts");
    }
    {
        Ladder l;
        t.check(feedAll(l, black, blackLooks - 1) == Answer::Black && l.way == Way::Usual,
                name,
                "two black looks change nothing");
        t.check(feed(l, black) == Answer::Next && l.way == Way::PlainImages, name, "the third: plain images");
        t.check(feedAll(l, black, blackLooks) == Answer::Next && l.way == Way::WholeShaders,
                name,
                "still black: the whole shaders");
        Ladder second = l;
        t.check(feed(second, good) == Answer::Picture && second.way == Way::WholeShaders, name, "a picture there: kept");
        t.check(feedAll(l, black, blackLooks) == Answer::AllBlack && l.way == Way::Usual && l.triedAll,
                name,
                "none: the usual way");
        l.known = false; // (the next map)
        t.check(feedAll(l, black, blackLooks) == Answer::AllBlack && l.way == Way::Usual, name, "and no second climb");
    }
    {
        Ladder           l{Way::PlainImages, 0, false, true};
        const za::String text = memoryText(l, "Adreno (TM) 650 | OpenGL ES 3.2 V@0819.0", "1.2.0 abc");
        Ladder           r;
        t.check(remember(r, text.cStr(), "Adreno (TM) 650 | OpenGL ES 3.2 V@0819.0", "1.2.0 abc") &&
                    r.way == Way::PlainImages && !r.known && !r.triedAll,
                name,
                "the way remembered, and looked at again");
        Ladder other;
        t.check(!remember(other, text.cStr(), "Adreno (TM) 740 | OpenGL ES 3.2 V@0837.0", "1.2.0 abc") &&
                    other.way == Way::Usual,
                name,
                "another chip's not taken");
        t.check(!remember(other, text.cStr(), "Adreno (TM) 650 | OpenGL ES 3.2 V@0819.0", "1.2.1 def") &&
                    other.way == Way::Usual,
                name,
                "another version's not taken");
        t.check(!remember(other, "way 7\nchip a\napp b\n", "a", "b") && !remember(other, "", "a", "b") &&
                    other.way == Way::Usual,
                name,
                "a damaged file not taken");
        Ladder none{Way::Usual, 0, true, true};
        t.check(remember(r, memoryText(none, "a", "b").cStr(), "a", "b") && r.triedAll && r.way == Way::Usual,
                name,
                "\"none\" remembered");
    }
    {
        GLuint empty = 0;
        GL_GenFramebuffersFunc(1, &empty);
        t.check(sharePicture(empty, 0, 0, 16, 16) < 0.f, name, "an image that can't be read is no black one");
        GL_DeleteFramebuffersFunc(1, &empty);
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

void lookAt(int eye, unsigned fbo, int x, int y, int width, int height)
{
    if (!VR_Android() && !state().test)
    {
        return;
    }
    if (eye == 0)
    {
        askGl();
        const qmodel_t* world = nullptr;
        seat::withLocalSeat(0, [&](const SeatCtx& ctx) { world = ctx.client().worldmodel; });
        if (world != state().world) // (a map just up)
        {
            state().world        = world;
            state().ladder.known = false;
            state().ladder.black = 0;
            state().nextLook     = realtime + firstLookAfter;
            state().watchUntil   = realtime + errorsFor;
            state().read         = false;
        }
        state().watching = !state().ladder.known && realtime < state().watchUntil;
        state().looking  = state().world && !state().ladder.known &&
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
        paintBlack(fbo, x, y, width, height);
    }
    state().eyes[eye & 1] = sharePicture(fbo, x, y, width, height);
    if (eye == 1)
    {
        state().looking = false;
        if (state().eyes[0] < 0.f || state().eyes[1] < 0.f)
        {
            state().ladder.known = true; // (not asked again on this map)
            return;
        }
        takeAnswer(feed(state().ladder, Look{state().usable, za::max(state().eyes[0], state().eyes[1]), state().expected}));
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
    VR_GLStep("eyes check: %s: way %d",
              mine ? "remembered" : "another chip's, driver's or version's memory left",
              static_cast<int>(state().ladder.way));
    if (mine)
    {
        Con_SafePrintf("VR: eyes check: on this headset an earlier start had black eyes: %s%s\n",
                       state().ladder.triedAll ? "no way of drawing helped, so drawn " : "drawn ",
                       wayNames[static_cast<int>(state().ladder.way)]);
    }
}

extern "C" void VR_GLErrorsSay(const char* where)
{
    for (int i = 0; i < 8; i++)
    {
        const GLenum error = glGetError();
        if (error == GL_NO_ERROR)
        {
            return;
        }
        bool known = state().saidCount >= static_cast<int>(sizeof(state().said) / sizeof(state().said[0]));
        for (int k = 0; k < state().saidCount && !known; k++)
        {
            known = state().said[k].error == error && !ZA_STRCMP(state().said[k].where, where);
        }
        if (known)
        {
            continue;
        }
        SaidError& s = state().said[state().saidCount++];
        q_strlcpy(s.where, where, sizeof(s.where));
        s.error = error;
        Con_SafePrintf("VR: GL error 0x%x from \"%s\"\n", error, s.where);
    }
}

extern "C" void VR_EyeCheckPass(const char* name)
{
    if (!state().watching)
    {
        return;
    }
    VR_GLErrorsSay(state().pass);
    if (name)
    {
        q_strlcpy(state().pass, name, sizeof(state().pass));
    }
    else if (!strings::startsWith(state().pass, "after "))
    {
        char last[sizeof(state().pass)];
        q_strlcpy(last, state().pass, sizeof(last));
        q_snprintf(state().pass, sizeof(state().pass), "after %s", last);
    }
}

extern "C" void VR_EyeCheckInit(void)
{
    Cmd_AddCommand("vr_eyecheck", status_f);
    Cmd_AddCommand("vr_eyecheck_test", test_f);
}

} // namespace qvr::eyecheck
