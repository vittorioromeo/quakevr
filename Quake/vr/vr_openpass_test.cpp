// vr_openpass_test.cpp -- the command vr_openpass_test: R_BeginPass, R_EndPass and R_OpenPass (r_openpass.c) as r_passes.h says
// it: helpers draw into the pass begun last, passes nest when their streams differ, a stream has one open pass at most.
// vr_openpass_test error: a Host_Error inside two open passes; vr_openpass_test after it passes only if both are gone.
// It needs a core that answers qvk_image_create and qvk_pass_begin: the stub (vk_stub.c), or a device once there is one.

#include "r_passes.h"
#include "vr_testkit.hpp"
#include "cmd.h"
#include "common.h"
#include "host.h"

namespace qvr::openpass
{
namespace
{

constexpr const char* testName = "vr_openpass_test";

void test()
{
    const bool     raises = Cmd_Argc() > 1 && !q_strcasecmp(Cmd_Argv(1), "error");
    testkit::Tally t;
    const auto     check = [&t](bool ok, const char* what) { t.check(ok, testName, what); };

    const r_view_t* view = nullptr;
    if (R_OpenPass(&view))
    {
        check(false, "a pass is open before the test: commands run between passes");
        t.verdict(testName);
        return;
    }

    const qvk_image_desc desc{.name = "openpass test", .format = QVK_RGBA8, .width = 64, .height = 64, .use = QVK_DRAWN};
    qvk_image  image = qvk_image_create(&desc);
    const auto pass  = [image](const char* name, qvk_load load = QVK_CLEAR)
    {
        qvk_pass p{};
        p.name           = name;
        p.color[0].image = image;
        p.color[0].load  = load;
        return p;
    };
    const qvk_pass scene = pass("test scene"), shadows = pass("test shadows"), eye = pass("test eye"),
                   window   = pass("test window");
    const qvk_pass chain[2] = {pass("test step 1"), pass("test step 2", QVK_LOAD)}; // (a later step can't clear)
    r_view_t       left{}, right{};

    if (raises)
    {
        R_BeginPass(QVK_VIEWS, chain, 2, &left);
        R_BeginPass(QVK_BEFORE, &shadows, 1, nullptr);
        Host_Error("%s: raised inside two open passes", testName);
    }

    // one pass, and what the helpers ask for
    qvk_cmd* const a = R_BeginPass(QVK_VIEWS, &scene, 1, &left);
    check(a && R_OpenPass(&view) == a && view == &left, "the open pass and its view are the ones begun");
    check(R_OpenPass(nullptr) == a, "R_OpenPass without asking for the view");

    // another stream's pass inside it: drawn into till it ends, then the outer one again
    qvk_cmd* const b = R_BeginPass(QVK_BEFORE, &shadows, 1, nullptr);
    check(b && b != a && R_OpenPass(&view) == b && view == nullptr,
          "a pass of another stream nests, with its own view (none)");
    qvk_cmd* const c = R_BeginPass(QVK_EYES, chain, 2, &right);
    check(c && c != b && c != a && R_OpenPass(&view) == c && view == &right, "a third one nests in the second");
    if (c)
    {
        qvk_pass_next(c);
    }
    check(R_OpenPass(nullptr) == c, "a chain's next step is the same open pass");
    qvk_cmd* const d = R_BeginPass(QVK_WINDOW, &window, 1, nullptr);
    check(d && R_OpenPass(nullptr) == d, "all four streams have one open");

    // the same stream again is refused, and changes nothing
    check(R_BeginPass(QVK_VIEWS, &eye, 1, &right) == nullptr, "a second pass of a stream is refused");
    check(R_OpenPass(&view) == d && view == nullptr, "the refused one left the open pass alone");
    R_EndPass(nullptr); // (what the refused one's caller does)
    check(R_OpenPass(nullptr) == d, "R_EndPass of none does nothing");

    R_EndPass(d);
    check(R_OpenPass(&view) == c && view == &right, "after the fourth, the third again");
    R_EndPass(c);
    check(R_OpenPass(&view) == b && view == nullptr, "after the third, the second again");
    R_EndPass(b);
    check(R_OpenPass(&view) == a && view == &left, "after the second, the first again");

    // a stream whose pass has ended takes the next one, still inside the first
    qvk_cmd* const e = R_BeginPass(QVK_BEFORE, &shadows, 1, nullptr);
    check(e && R_OpenPass(nullptr) == e, "a stream takes another pass once its own has ended");
    R_EndPass(a); // out of turn: said, and the inner one stays open
    check(R_OpenPass(nullptr) == e, "the outer one ended first: the inner one is still open");
    R_EndPass(e);
    check(R_OpenPass(&view) == nullptr && view == nullptr, "none is open at the end");

    // what a Host_Error leaves behind it: passes open at any step, nobody to end them
    R_BeginPass(QVK_VIEWS, chain, 2, &left);
    R_BeginPass(QVK_BEFORE, &shadows, 1, nullptr);
    R_AbortPasses();
    check(R_OpenPass(&view) == nullptr && view == nullptr, "R_AbortPasses leaves none open");
    qvk_cmd* const f = R_BeginPass(QVK_VIEWS, &scene, 1, &left);
    qvk_cmd* const g = R_BeginPass(QVK_BEFORE, &shadows, 1, nullptr);
    check(f && g && R_OpenPass(nullptr) == g, "after it the same streams take passes again");
    R_EndPass(g);
    R_EndPass(f);
    R_AbortPasses();
    check(R_OpenPass(nullptr) == nullptr, "R_AbortPasses with none open does nothing");

    qvk_image_destroy(&image);
    t.verdict(testName);
}

} // namespace
} // namespace qvr::openpass

extern "C" void VR_OpenPassTestCommand(void)
{
    Cmd_AddCommand("vr_openpass_test", qvr::openpass::test);
}
