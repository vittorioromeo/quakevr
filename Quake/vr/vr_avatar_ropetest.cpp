// vr_avatar_ropetest.cpp -- vr_ropetrunk_test (torchrope t2): flat-screen play climbs a rope hand over hand (map
// vrropes, the rope seat_sync_test's part "rope" hangs) and the drawn body is measured each frame against the player:
// the trunk (pelvis, chest, the shoulders' middle) must rise as evenly as he does, with no snap at a hand change, and
// the hands stay on their holds. Before the fix the pelvis went a unit down under the lower hand and was back in two
// frames each time that hand let go (docs/vr-port/archive/ROUND28.md "seatsync", "torchrope t2"). `vr_ropetrunk_test
// log` prints every frame. Verdict ropetrunk.
#include "vr_avatar.hpp"
#include "vr_avatar_internal.hpp"
#include "common.h"
#include "cmd.h"
#include "console.h"
#include "cvar.h"
#include "cvars/vr_cvars_climb.hpp"
#include "client.h"
#include "render.h"
#include "host.h"
#include "vr_testkit.hpp"
#include "vr_flatplay.hpp"
#include "vr_hands.hpp"
#include "vr_climb.hpp"

#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/MinMax.hpp"

#include <glm/vec3.hpp>
#include <glm/geometric.hpp>

#include <cstdarg>

namespace qvr::avatar::detail
{

namespace
{

constexpr int   settleFrames = 36;   // in the map before the rope is hung, and again before the climb
constexpr int   sampleFrames = 160;  // frames of the climb measured (over two seconds: about ten hand changes)
constexpr int   giveUp       = 1500; // frames a stage may take
constexpr float risenFirst   = 24.f; // units up the rope before the samples (on it and climbing)
// The bounds. What moves a frame is measured against the player himself (his entity: the server's even climb), so the
// climb's own speed is not in it. (Before the fix: the pelvis 0.58 a frame and 1.42 within a cycle, the chest 0.19.)
constexpr float trunkStepMost    = 0.25f; // units a frame the pelvis or the chest may move against him
constexpr float shoulderStepMost = 0.6f;  // ... the shoulders' middle (a shoulder goes up with its reaching arm: 0.47)
constexpr int   cycleFrames      = 16;    // frames from one hand's change to the other's at this climb's speed
constexpr float trunkCycleMost   = 0.8f;  // units from lowest to highest against him within any such stretch
constexpr float shoulderCycleMost = 1.2f; // ... the shoulders' middle (down with the stretched lower arm, up with the reach: 1.0)
constexpr float retakeJump  = 8.f;  // units a hold moves in a frame when its hand lets go and takes higher up
constexpr int   reachFrames = 8;    // frames a hand may take from there on to its new hold (measured: 6)
constexpr float onHold      = 4.f;  // units from its hold a wrist rests at (the palm round the rope: 2.7 to 3.7)
constexpr float handOffMost = 1.5f; // units a resting wrist may move against its hold until it lets go

struct Sample
{
    float org{0.f}, eye{0.f}, pelvis{0.f}, chest{0.f}, shoulders{0.f};
    bool  held[2]{false, false};
    float wristOff[2]{0.f, 0.f}; // the wrist's distance from its hold
};

struct RopeTest
{
    int            stage{0}; // 0 off
    int            frame{0};
    int            hostFrame{-1};
    int            n{0};
    float          startZ{0.f};
    bool           log{false};
    float          stamina{1.f}; // vr_climb_stamina as it was (off for the climb)
    Sample         s[sampleFrames];
    testkit::Tally tally;
};
RopeTest rt; // seat-shared: a test's own (one at a time, the local body)

void rtCheck(bool ok, const char* fmt, ...)
{
    char    line[360];
    va_list args;
    va_start(args, fmt);
    q_vsnprintf(line, sizeof(line), fmt, args);
    va_end(args);
    if (ok)
    {
        Con_Printf("ropetrunk: PASS %s\n", line);
    }
    rt.tally.check(ok, "ropetrunk", line);
}

void go(const int stage)
{
    rt.stage = stage;
    rt.frame = 0;
}

void verdicts()
{
    // The hands: flat hand over hand, a hand "lets go" by its hold moving up the rope past the other's in one frame;
    // the wrist is then off it by that jump and reaches it over the next frames.
    int   retakes = 0, slowest = 0, resting = 0;
    float worst = 0.f;
    for (int h = 0; h < 2; h++)
    {
        int   since = 0;                            // frames since this hand's hold moved
        bool  timed = false;                        // ... counted from a move seen (not one before the samples)
        bool  there = rt.s[0].wristOff[h] < onHold; // its wrist is on the hold
        float lo = 1e9f, hi = -1e9f;
        for (int i = 1; i < rt.n; i++)
        {
            const float off = rt.s[i].wristOff[h];
            if (off - rt.s[i - 1].wristOff[h] > retakeJump)
            {
                retakes++;
                worst = hi >= lo ? za::max(worst, hi - lo) : worst;
                lo    = 1e9f;
                hi    = -1e9f;
                since = 0;
                timed = true;
                there = false;
                continue;
            }
            since++;
            there = there || off < onHold;
            if (timed && (!there || off < onHold) && since <= reachFrames + 1)
            {
                slowest = za::max(slowest, since); // (still reaching, or just there)
            }
            if (!there)
            {
                continue;
            }
            timed = false;
            if (rt.s[i].held[h])
            {
                lo = za::min(lo, off);
                hi = za::max(hi, off);
                resting++;
            }
        }
        worst = hi >= lo ? za::max(worst, hi - lo) : worst;
    }
    const float rise = (rt.s[rt.n - 1].org - rt.s[0].org) / static_cast<float>(rt.n - 1);
    rtCheck(rise > 0.3f && retakes >= 6,
            "he climbs hand over hand: %.2f units a frame, %d times a hand lets go and takes higher up in %d frames",
            static_cast<double>(rise),
            retakes,
            rt.n);
    // Each part of the trunk against the player: its most uneven frame, and how far it goes within a hand's cycle.
    struct Part
    {
        const char* name;
        float Sample::* z;
        float           stepMost, cycleMost;
    };
    static constexpr Part parts[] = {
        {"pelvis", &Sample::pelvis, trunkStepMost, trunkCycleMost},
        {"chest", &Sample::chest, trunkStepMost, trunkCycleMost},
        {"shoulders' middle", &Sample::shoulders, shoulderStepMost, shoulderCycleMost},
    };
    for (const Part& p : parts)
    {
        float step = 0.f, cycle = 0.f;
        int   at = 0;
        for (int i = 1; i < rt.n; i++)
        {
            const float rel = rt.s[i].*p.z - rt.s[i].org;
            const float d   = za::abs(rel - (rt.s[i - 1].*p.z - rt.s[i - 1].org));
            if (d > step)
            {
                step = d;
                at   = i;
            }
            float lo = rel, hi = rel;
            for (int k = za::max(0, i - cycleFrames); k < i; k++)
            {
                lo = za::min(lo, rt.s[k].*p.z - rt.s[k].org);
                hi = za::max(hi, rt.s[k].*p.z - rt.s[k].org);
            }
            cycle = za::max(cycle, hi - lo);
        }
        rtCheck(step <= p.stepMost && cycle <= p.cycleMost,
                "the %s rises with him, no snap at a hand's change: at most %.2f units a frame against him (frame %d; %.2f "
                "allowed), %.2f from lowest to highest within %d frames (%.2f allowed)",
                p.name,
                static_cast<double>(step),
                at,
                static_cast<double>(p.stepMost),
                static_cast<double>(cycle),
                cycleFrames,
                static_cast<double>(p.cycleMost));
    }
    rtCheck(retakes > 0 && slowest <= reachFrames,
            "no lag in the hands: a hand that lets go is on its new hold within %d frames (%d allowed)",
            slowest,
            reachFrames);
    rtCheck(resting > rt.n / 2 && worst <= handOffMost,
            "the holding hands stay by their holds: a resting wrist moves at most %.2f units against its hold (%.2f allowed; %d "
            "hand-frames)",
            static_cast<double>(worst),
            static_cast<double>(handOffMost),
            resting);
    Cbuf_InsertText(va("-forward\n-lookup\nvr_climb_stamina %g\n", static_cast<double>(rt.stamina)));
    rt.tally.verdict("ropetrunk");
}

void rtFrame(const hands::State& st)
{
    auto& climbing = qvr::avatar::detail::activeMotion().climbing;
    if (rt.stage == 0 || rt.hostFrame == host_framecount)
    {
        return;
    }
    rt.hostFrame = host_framecount;
    if (++rt.frame > giveUp)
    {
        rtCheck(false, "stage %d timed out", rt.stage);
        Cbuf_InsertText(va("-forward\n-lookup\nvr_climb_stamina %g\n", static_cast<double>(rt.stamina)));
        rt.tally.verdict("ropetrunk");
        go(0);
        return;
    }
    const entity_t& ent = cl_entities[cl.viewentity];
    switch (rt.stage)
    {
        case 1:
            if (rt.frame >= settleFrames)
            {
                Cbuf_InsertText("vr_rope_spawn 0 480\n");
                go(2);
            }
            return;
        case 2:
            if (rt.frame >= settleFrames)
            {
                rt.startZ = ent.origin[2];
                Cbuf_InsertText("+forward\n+lookup\n");
                go(3);
            }
            return;
        case 3:
        {
            if (ent.origin[2] - rt.startZ < risenFirst)
            {
                return;
            }
            Skeleton k;
            if (!flatplay::drawnSkeleton(st, k))
            {
                return;
            }
            Sample& s   = rt.s[rt.n];
            s.org       = ent.origin[2];
            s.eye       = r_refdef.vieworg[2];
            s.pelvis    = k.pelvis.z;
            s.chest     = k.chestFrame.pos.z;
            s.shoulders = 0.5f * (k.shoulder[0].z + k.shoulder[1].z);
            for (int h = 0; h < 2; h++)
            {
                glm::vec3 at{0.f}, out{0.f};
                s.held[h]     = climb::heldAt(h, at, out);
                s.wristOff[h] = s.held[h] ? glm::distance(k.wrist[h], at) : 0.f;
            }
            if (rt.log)
            {
                Con_Printf(
                    "ropetrunk: %3d org %.2f | eye %+.2f pelvis %+.2f chest %+.2f shoulders %+.2f | holds %d %d wrists off %.2f "
                    "%.2f\n",
                    rt.n,
                    static_cast<double>(s.org),
                    static_cast<double>(s.eye - s.org),
                    static_cast<double>(s.pelvis - s.org),
                    static_cast<double>(s.chest - s.org),
                    static_cast<double>(s.shoulders - s.org),
                    s.held[0] ? 1 : 0,
                    s.held[1] ? 1 : 0,
                    static_cast<double>(s.wristOff[0]),
                    static_cast<double>(s.wristOff[1]));
                // (what the trunk is posed from: the pelvis ahead of him, the holds' middle, the hips' way in to the rope)
                Con_Printf(
                    "ropetrunk:     pelvis ahead %+.2f side %+.2f | holds' middle %+.2f up, hang %.2f, the hips' way in to "
                    "the rope %.2f measured, %.2f eased\n",
                    static_cast<double>(k.pelvis.y - ent.origin[1]),
                    static_cast<double>(k.pelvis.x - ent.origin[0]),
                    static_cast<double>(climbing.holdMid.z - s.org),
                    static_cast<double>(ropeHang()),
                    static_cast<double>(climbing.hipsGapRaw),
                    static_cast<double>(climbing.hipsGap));
            }
            if (++rt.n >= sampleFrames)
            {
                verdicts();
                go(0);
            }
            return;
        }
        default:
            return;
    }
}

void test_f()
{
    rt = RopeTest{};
    if (!cl.worldmodel || !q_strcasestr(cl.worldmodel->name, "vrropes") || !flatplay::active())
    {
        Con_Printf("ropetrunk: FAIL needs flat-screen play (-flatscreenmode) on map vrropes\n");
        testkit::verdict("ropetrunk", 0, 1);
        return;
    }
    rt.stamina = vr_climb_stamina.value;
    rt.log     = Cmd_Argc() > 1 && !q_strcasecmp(Cmd_Argv(1), "log");
    // (seat_sync_test's place on vrropes: the climber facing north, the rope hung ahead of him)
    Cbuf_InsertText("-forward\n-back\n-lookup\nvr_climb_stamina 0\nsetpos 200 -300 24 0 90 0\nnoclip\n");
    go(1);
}

} // namespace

void ropeTestFrame(const hands::State& s)
{
    if (!posingOther())
    {
        rtFrame(s);
    }
}

void initRopeTest()
{
    Cmd_AddCommand("vr_ropetrunk_test", test_f);
}

} // namespace qvr::avatar::detail
