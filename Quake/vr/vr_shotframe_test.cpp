// vr_shotframe_test.cpp -- shotframe: a screenshot shows the frame just drawn (gl_vidsdl_loading.c VID_ReadLastFrame).
// vr_shotframe_test: every frame, once drawn and before its present, a small square of the window is stamped with a
// colour of that frame's own; it is read back there (as vr_screenshot_frames does) and between that frame and the next
// (as `screenshot` does), until enough frames were presented and, where presents are thinned (VR_SkipSwap: a test's
// unpaced frames), enough were not. Ends "shotframe_test: N passed, M failed" (Misc/quakevr/shotframe_test.sh).

#include "q_types.h"
#include "cmd.h"
#include "console.h"
#include "glquake.h"
#include "r_passes.h"
#include "vr_api_host.h"
#include "vr_device.hpp"
#include "vr_testkit.hpp"

using namespace qvr;

namespace
{

constexpr const char* testName  = "shotframe_test";
constexpr int         square    = 8;    // the stamp's side, pixels
constexpr int         wanted    = 8;    // presented frames, and unpresented ones, to see
constexpr int         settle    = 60;   // frames at least
constexpr int         giveUp    = 6000; // frames at most
constexpr int         tolerance = 2;    // levels of 255

struct ShotFrameTest
{
    bool           running{false};
    int            frame{0};              // frames stamped
    int            drawn{0};              // the last stamp not yet read between frames (0: read)
    int            seen[2]{}, wrong[2]{}; // read between frames: of the frames left unpresented, presented
    int            wrongInside{0};        // read inside the frame
    testkit::Tally tally;
};
mem::Device<ShotFrameTest> test;

// Frame n's colour: far from the frames' before it.
void colourOf(int n, int (&c)[3])
{
    c[0] = 20 + n * 53 % 211;
    c[1] = 20 + n * 89 % 211;
    c[2] = 20 + n * 137 % 211;
}

[[nodiscard]] bool shows(int n)
{
    unsigned char rgb[3]{};
    int           want[3];
    colourOf(n, want);
    VID_ReadLastFrame(glx + square / 2, gly + square / 2, 1, 1, rgb);
    for (int i = 0; i < 3; i++)
    {
        const int off = static_cast<int>(rgb[i]) - want[i];
        if (off > tolerance || off < -tolerance)
        {
            return false;
        }
    }
    return true;
}

void stamp(int n)
{
    int c[3];
    colourOf(n, c);
    // A pass of that square alone, which clears it.
    qvk_pass pass{};
    pass.name           = "shotframe stamp";
    pass.color[0].image = qvk_window_image();
    pass.color[0].load  = QVK_CLEAR;
    for (int i = 0; i < 3; i++)
    {
        pass.color[0].clear[i] = static_cast<float>(c[i]) / 255.f;
    }
    pass.color[0].clear[3] = 1.f;
    pass.area              = {glx, gly, square, square};
    if (qvk_cmd* const open = R_BeginPass(QVK_WINDOW, &pass, 1, nullptr))
    {
        R_EndPass(open);
    }
}

void finish(bool thinned)
{
    ShotFrameTest& t = test;
    t.running        = false;
    Con_Printf("%s: %d frames: %d presented, %d not; wrong between frames %d and %d, inside a frame %d\n",
               testName,
               t.frame,
               t.seen[1],
               t.seen[0],
               t.wrong[1],
               t.wrong[0],
               t.wrongInside);
    t.tally.check(t.seen[1] >= wanted, testName, "too few frames presented");
    t.tally.check(!thinned || t.seen[0] >= wanted, testName, "too few frames left unpresented");
    t.tally.check(t.wrong[1] == 0,
                  testName,
                  va("after a present the picture was another frame's, %d of %d times", t.wrong[1], t.seen[1]));
    t.tally.check(t.wrong[0] == 0,
                  testName,
                  va("with no present the picture was another frame's, %d of %d times", t.wrong[0], t.seen[0]));
    t.tally.check(t.wrongInside == 0,
                  testName,
                  va("inside the frame the picture was another frame's, %d times", t.wrongInside));
    t.tally.verdict(testName);
}

} // namespace

// (VR_FrameDrawn: the frame drawn, not yet presented)
extern "C" void VR_ShotFrameTestDrawn()
{
    ShotFrameTest& t = test;
    if (!t.running)
    {
        return;
    }
    t.frame++;
    t.drawn = t.frame;
    stamp(t.frame);
    t.wrongInside += shows(t.frame) ? 0 : 1;
    Cbuf_InsertText("vr_shotframe_test step\n"); // (run where a script's `screenshot` is)
}

extern "C" void VR_ShotFrameTest_f()
{
    ShotFrameTest& t = test;
    if (Cmd_Argc() < 2)
    {
        t         = ShotFrameTest{};
        t.running = true;
        return;
    }
    if (!t.running || t.drawn == 0)
    {
        return;
    }
    const int presented = VID_LastFrameInFront() ? 1 : 0;
    t.seen[presented]++;
    t.wrong[presented] += shows(t.drawn) ? 0 : 1;
    t.drawn = 0;

    const bool thinned = VR_Unpaced() != 0;
    if ((t.frame >= settle && t.seen[1] >= wanted && (!thinned || t.seen[0] >= wanted)) || t.frame >= giveUp)
    {
        finish(thinned);
    }
}
