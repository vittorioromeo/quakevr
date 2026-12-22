// vr_splitbough_test.cpp -- splitbough (ChatGPT Astra's review of next, follow-up 1;
// docs/vr-port/archive/REVIEW_NEXT_A915.md): the trees' boughs (vr_treeboughs.cpp, one simulation for every local seat,
// stepped in the first view) pushed by a body only the second seat sees.
//
// vr_split_bough_test (Misc/quakevr/split_bough_test.sh): run right before `map vrstart` in a local coop game
// (maxplayers 2, -flatscreenmode). Seat 2 joins by a mock pad; both seats unseen and unhurt (notarget, god), seat 2
// flying (noclip). Seat 1 stays at the start; the full bough farthest from it is picked (past the boughs' reach from
// seat 1's eye), and seat 2 put a little to its side and over it, looking across it. Seat 2 drops a health box
// at arm's reach (vr_physics_spawn ... reach), meant to fall through the bough (its spawn puts it on the floor under
// it: the push is told, not checked). The box is a brush model: only its physics body pushes, and physics bodies are
// taken near a view's eye (on the open hub every seat's client has every entity: what differs between the views is
// that). Checks: seat 2 sees the box, the boughs were stepped with both seats' views. Then seat 1 is put beside seat 2
// and a second box dropped: both views see it, the bodies both views have are told once (and its push told). Each step
// waits on its condition; a give-up after stepFrames frames fails. Verdict "split_bough_test: N passed, M failed".

#include "q_types.h"
#include "client_seat.h"
#include "vr_seat.hpp"
#include "vr_seat_ctx.hpp"

#include "common.h"
#include "cmd.h"
#include "console.h"
#include "client.h"
#include "gl_model.h"
#include "input.h"
#include "vr_geom.hpp"
#include "vr_svstatus.hpp"
#include "vr_testkit.hpp"
#include "vr_device.hpp"
#include "vr_treeboughs.hpp"

#include "Zancle/Base/Strstr.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"

#include <glm/geometric.hpp>
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>

namespace qvr::splitbough
{

namespace
{

constexpr const char* TEST       = "split_bough_test";
constexpr int         stepFrames = 72 * 40; // a step's give-up (fixed frames: 40 s of game time)
constexpr int         settle     = 72;      // frames after a move (the views drawn there, the boughs at rest)
constexpr int         watch      = 72 * 3;  // frames a box is watched: landed by `settle`, then tossed
constexpr float       aside      = 30.f;    // seat 2's eye from the bough's middle, across it
constexpr float       over       = 60.f;    // ... and over it (its body clear of the needles)
constexpr float       eyeHeight  = 22.f;    // over the player's origin
constexpr float       farEnough  = 1200.f;  // the bough from seat 1's eye (past the boughs' reach, 700)

enum class Step
{
    Off,
    WaitGame,
    WaitJoined,
    Placed,
    Drop,
    Beside,
    DropBoth,
    WaitLeft,
};

// vr_split_bough_test's own state machine
struct BoughTest
{
    testkit::Tally tally;
    Step           step   = Step::Off;
    int            frames = 0;
    int            bough  = -1;
    glm::vec3      spot{0.f}; // the bough's middle
    glm::vec3      eye2{0.f}; // seat 2's eye
    float          yaw2 = 0.f;
    int            box  = 0; // its entity (0: not found yet)
    float          most = 0.f;
    float          top  = 0.f; // the box's origin's highest z since the toss
    bool           seen[2]{};
    int            views = 0, shared = 0;
};
mem::Device<BoughTest>   theTest; // one test at a time
[[nodiscard]] BoughTest& test()
{
    return theTest;
}

bool check(const bool ok, const char* what)
{
    if (test().tally.check(ok, TEST, what))
    {
        Con_Printf("%s: PASS %s\n", TEST, what);
    }
    return ok;
}

void go(const Step s)
{
    test().step   = s;
    test().frames = 0;
}

[[nodiscard]] bool signedOn(const int s)
{
    const clientseat_t* n = CL_SeatNetIfMade(s);
    return n && n->cstatic.state == ca_connected && n->cstatic.signon == SIGNONS;
}

[[nodiscard]] glm::vec3 eyeOf(const int s)
{
    glm::vec3 eye{0.f};
    seat::withLocalSeat(s, [&](const SeatCtx& ctx) { eye = ctx.eye(); });
    return eye;
}

// The full bough farthest from `from` (-1: none), as vr_tree_test picks a full one.
[[nodiscard]] int farthest(const glm::vec3& from)
{
    int   best = -1;
    float dist = 0.f;
    for (int i = 0; i < treeboughs::count(); ++i)
    {
        const treeboughs::BoughInfo b = treeboughs::info(i);
        const float                 d = glm::length(b.middle - from);
        if (b.tree >= 0 && b.opaque > 90 && glm::length(b.tip - b.root) > 50.f && d > dist)
        {
            best = i;
            dist = d;
        }
    }
    return best;
}

// The health box (its model maps/b_bh*) nearest `at` across the floor that seat `s`'s last view drew, within 64
// units: its number, 0 none.
[[nodiscard]] int boxNear(const int s, const glm::vec3& at)
{
    int   found = 0;
    float dist  = 64.f;
    seat::withLocalSeat(s,
                        [&](const SeatCtx& ctx)
    {
        for (int i = 0; i < ctx.visibleCount(); ++i)
        {
            const entity_t* e = ctx.visible(i);
            const int       n = e ? static_cast<int>(e - ctx.entities()) : 0;
            const float     d = e ? glm::length(glm::vec2{geom::vec(e->origin) - at}) : dist;
            if (n > ctx.client().maxclients && n < ctx.client().num_entities && e->model &&
                ZA_STRSTR(e->model->name, "maps/b_bh") && d < dist)
            {
                found = n;
                dist  = d;
            }
        }
    });
    return found;
}

// The game is up on vrstart, in seat 1's client.
[[nodiscard]] bool onHub()
{
    bool in = false;
    seat::withLocalSeat(0, [&](const SeatCtx& ctx) {
        in = ctx.client().worldmodel && ZA_STRSTR(ctx.client().worldmodel->name, "/vrstart.bsp");
    });
    return in;
}

// Whether seat `s`'s last view drew entity `n`.
[[nodiscard]] bool sees(const int s, const int n)
{
    bool in = false;
    seat::withLocalSeat(s,
                        [&](const SeatCtx& ctx)
    {
        for (int i = 0; i < ctx.visibleCount() && n > 0; ++i)
        {
            in = in || ctx.visible(i) == &ctx.entities()[n];
        }
    });
    return in;
}

void drop()
{
    test().box     = 0;
    test().most    = 0.f;
    test().top     = -1e9f;
    test().seen[0] = test().seen[1] = false;
    test().views = test().shared = 0;
    treeboughs::fresh();
    Cbuf_AddText("seat 2 vr_physics_spawn item_health reach\n");
}

// A box watched: found, who sees it, tossed once landed, the bough's most push after, the bodies' visits.
void watchBox()
{
    BoughTest& t = test();
    if (!t.box && t.frames > 2)
    {
        t.box = boxNear(1, t.spot);
    }
    t.seen[0] = t.seen[0] || sees(0, t.box);
    t.seen[1] = t.seen[1] || sees(1, t.box);
    t.most    = za::max(t.most, treeboughs::info(t.bough).push);
    if (t.box)
    {
        seat::withLocalSeat(1, [&](const SeatCtx& ctx) { t.top = za::max(t.top, ctx.entities()[t.box].origin[2]); });
    }
    const treeboughs::Stats& st = treeboughs::stats();
    test().views                = za::max(test().views, st.bodyViews);
    test().shared               = za::max(test().shared, st.bodiesShared);
}

void finish()
{
    if (seat::plays(1))
    {
        seat::leaveSeat(1);
    }
    IN_MockPad(0, false);
    go(Step::WaitLeft);
}

void testFrame()
{
    BoughTest& t = test();
    t.frames++;
    if (t.frames > stepFrames && t.step != Step::WaitLeft)
    {
        check(false, va("timed out (step %d)", static_cast<int>(t.step)));
        finish();
        return;
    }
    switch (t.step)
    {
        case Step::Off:
            return;
        case Step::WaitGame:
            if (!(qvr::svstatus::local().supports(2) && signedOn(0) && onHub() && treeboughs::count() > 0))
            {
                return;
            }
            IN_MockPad(0, true);
            check(seat::joinPad(0) == 1, "seat 2 joins by a pad");
            go(Step::WaitJoined);
            return;
        case Step::WaitJoined:
        {
            if (!signedOn(1) || !seat::plays(1) || t.frames < settle)
            {
                return;
            }
            const glm::vec3 eye1 = eyeOf(0);
            t.bough              = farthest(eye1);
            if (!check(t.bough >= 0, "a full bough to try"))
            {
                finish();
                return;
            }
            const treeboughs::BoughInfo b = treeboughs::info(t.bough);
            check(glm::length(b.middle - eye1) > farEnough,
                  va("the bough far from seat 1 (%.0f units)", glm::length(b.middle - eye1)));
            // Seat 2 out from the bough's middle along its root-to-tip way, level, looking back at it.
            glm::vec2 way{b.tip - b.root};
            way = glm::length(way) > 1.f ? glm::normalize(way) : glm::vec2{1.f, 0.f};
            const glm::vec2 across{-way.y, way.x};
            t.eye2 = b.middle + glm::vec3{across * aside, over};
            t.yaw2 = za::atan2(-across.y, -across.x) / geom::deg;
            t.spot = b.middle - glm::vec3{0.f, 0.f, eyeHeight};
            Con_Printf("%s: bough %d of tree %d at %.0f %.0f %.0f; seat 1's eye %.0f %.0f %.0f\n",
                       TEST,
                       t.bough,
                       b.tree,
                       b.middle.x,
                       b.middle.y,
                       b.middle.z,
                       eye1.x,
                       eye1.y,
                       eye1.z);
            Cbuf_AddText("seat 1 notarget\nseat 2 notarget\nseat 1 god\nseat 2 god\nseat 2 noclip\n");
            Cbuf_AddText(va("seat 2 setpos %.1f %.1f %.1f 0 %.1f 0\n", t.eye2.x, t.eye2.y, t.eye2.z - eyeHeight, t.yaw2));
            go(Step::Placed);
            return;
        }
        case Step::Placed:
            if (t.frames < settle)
            {
                return;
            }
            check(treeboughs::info(t.bough).push == 0.f, "nothing pushes the bough before the drop");
            drop();
            go(Step::Drop);
            return;
        case Step::Drop:
            watchBox();
            if (t.frames < watch)
            {
                return;
            }
            check(t.box > 0 && t.seen[1], va("seat 2 sees the box it dropped (%d; seat 1: %d)", t.box, t.seen[0]));
            check(t.views >= 2, va("the boughs took both seats' views (%d)", t.views));
            Con_Printf(
                "%s: (not checked) the box near seat 2 alone: the bough's push %.2f; the box up to z %.0f, the "
                "bough's middle %.0f\n",
                TEST,
                t.most,
                t.top,
                t.spot.z);
            // Seat 1 beside seat 2: both views near the next box.
            Cbuf_AddText("seat 1 noclip\n");
            Cbuf_AddText(va("seat 1 setpos %.1f %.1f %.1f 0 %.1f 0\n",
                            t.eye2.x + 2.f * aside * za::cos(geom::deg * t.yaw2),
                            t.eye2.y + 2.f * aside * za::sin(geom::deg * t.yaw2),
                            t.eye2.z - eyeHeight,
                            t.yaw2));
            go(Step::Beside);
            return;
        case Step::Beside:
            if (t.frames < settle)
            {
                return;
            }
            drop();
            go(Step::DropBoth);
            return;
        case Step::DropBoth:
            watchBox();
            if (t.frames < watch)
            {
                return;
            }
            check(t.seen[0] && t.seen[1], va("seat 1 beside: both see the second box (%d, %d)", t.seen[0], t.seen[1]));
            check(t.shared > 0, va("what both seats see is told once (%d skipped as told)", t.shared));
            Con_Printf("%s: (not checked) the second box: the bough's push %.2f; up to z %.0f\n", TEST, t.most, t.top);
            finish();
            return;
        case Step::WaitLeft:
            if (seat::plays(1) && t.frames <= stepFrames)
            {
                return;
            }
            check(!seat::plays(1), "seat 2 left: one seat plays");
            t.step = Step::Off;
            t.tally.verdict(TEST);
            return;
    }
}

void boughTest_f()
{
    test() = BoughTest{};
    go(Step::WaitGame);
    Con_Printf("%s: started\n", TEST);
}

} // namespace

} // namespace qvr::splitbough

namespace qvr::seat
{

void registerSplitBoughTest()
{
    Cmd_AddCommand("vr_split_bough_test", splitbough::boughTest_f);
}

void splitBoughTestFrame()
{
    if (splitbough::test().step != splitbough::Step::Off)
    {
        splitbough::testFrame();
    }
}

} // namespace qvr::seat
