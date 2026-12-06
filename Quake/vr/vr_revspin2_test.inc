// vr_revspin2_test.inc -- vr_revolver_twirl2_test (revspin2, 2026-12-05): included by vr_revspin.cpp inside its
// anonymous namespace, after vr_revolver_twirl_test (its press(), sentFingers()).
//
// In the scene revolver_spin (the heavy revolver in the main hand), the VR mock: the flick's classifier on synthetic
// flicks (spins and the cylinder's lateral close flicks, the old rule's count beside); the spin's fixed index bend and
// the fingers' dodge out of the spinning gun at its strength; the early stop under vr_revolver_twirl_stop_speed (home
// sooner than without it, pointing forward); a lateral (yaw) flick refused; the cylinder swung out and flicked shut:
// shut, no spin, and a pitch flick just after it refused; then the nail pistol and the flare gun spinning round their
// own pivots, and neither with vr_revolver_twirl_pistols 0. Prints "revolver_twirl2_test: N passed, M failed".

constexpr const char* test2Name = "revolver_twirl2_test";

enum class T2
{
    Off,
    Setup,
    Classify,  // synthetic flicks through the classifier
    Fingers,   // a spin: the index bend, the dodge, the early stop (frames home)
    Slow,      // the same spin without the early stop (frames home)
    Lateral,   // a yaw flick: refused
    CloseOpen, // the cylinder swung out by a roll
    CloseShut, // and flicked shut by a roll back: no spin; then a pitch flick inside the lockout: refused
    Pistol,    // the nail pistol given, flicked: spins round its pivot
    Flare,     // the flare gun
    PistolsOff,
    Done,
};

struct Test2
{
    T2             phase{T2::Off};
    int            frame{0};
    int            total{0};
    testkit::Tally tally;
    float          pitch{0.f}, yaw{0.f}, roll{0.f};
    int            count{0}, count2{0};
    int            homeEarly{0}, homeSlow{0}; // frames from the flick to home, with and without the early stop
    float          earlyStepMost{0.f};        // the largest step a frame of the early stop's return
    float          lastAngle{0.f};
    float          restIndex{0.f};
    char saved[4][32]{}; // tunables set for the test, put back: index bend, stop speed, open flick angle, pistols
};
Test2 test2; // seat-shared: the self-test (one at a time)

void pose2()
{
    Cbuf_AddText(
        va("vr_mock_hand main %.3f %.3f %.3f %.2f %.2f %.2f\n", handX, handY, handZ, test2.pitch, test2.yaw, test2.roll));
}

void next2(T2 phase)
{
    test2.phase = phase;
    test2.frame = 0;
    test2.count = test2.count2 = 0;
}

// `v` added to the mock's pitch (or yaw, roll) a frame for `frames` frames from the frame `at`; true while it does.
bool flick2(int at, int frames, float& v, float deg)
{
    if (test2.frame >= at && test2.frame < at + frames)
    {
        v += deg;
        pose2();
        return true;
    }
    return false;
}

// The wrist back level slowly from the frame `at` (under half the flick speed).
void comeBack2(int at)
{
    if (test2.frame < at || (test2.pitch == 0.f && test2.yaw == 0.f && test2.roll == 0.f))
    {
        return;
    }
    const auto toward = [](float& v) { v = v > 0.f ? za::max(v - 2.f, 0.f) : za::min(v + 2.f, 0.f); };
    toward(test2.pitch);
    toward(test2.yaw);
    toward(test2.roll);
    pose2();
}

void keep(int i, const char* name, const char* value)
{
    q_strlcpy(test2.saved[i], Cvar_VariableString(name), sizeof(test2.saved[i]));
    Cbuf_AddText(va("%s %s\n", name, value));
}

void finish2()
{
    static constexpr const char* names[4] = {"vr_revolver_twirl_index_bend",
                                             "vr_revolver_twirl_stop_speed",
                                             "vr_revolver_open_flick_angle",
                                             "vr_revolver_twirl_pistols"};
    for (int i = 0; i < 4; i++)
    {
        if (test2.saved[i][0])
        {
            Cbuf_AddText(va("%s \"%s\"\n", names[i], test2.saved[i]));
        }
    }
    Cbuf_AddText("vr_mock_button main trigger 0\nvr_mock_fingers main 0 0\nvr_test_give_wid 0\n");
    test2.tally.verdict(test2Name);
    test2.phase = T2::Off;
}

// A deterministic stream in 0..1 (the synthetic flicks).
[[nodiscard]] float unit(za::U32& seed)
{
    seed = seed * 1664525u + 1013904223u;
    return static_cast<float>(seed >> 8) / 16777216.f;
}

// The synthetic flicks: `n` spins (a sharp pitch, its sideways part within 18 degrees: an imprecise hand) and `n`
// cylinder closes (lateral: their sideways part 40 to 90 degrees off the pitch axis (revflick: 35 was up flicks'
// limit)), each at 900 to 2500 deg/s, the sideways part split between yaw and roll at random. Counted as the classifier
// takes them, and as the old rule (the 45-degree cone alone) took them.
void classify(int n)
{
    za::U32 seed       = 12345u;
    int     spinsTaken = 0, closesTaken = 0, closesOld = 0;
    for (int kind = 0; kind < 2; kind++)
    {
        for (int i = 0; i < n; i++)
        {
            const float speed = 900.f + 1600.f * unit(seed);
            const float off   = glm::radians(kind == 0 ? 18.f * unit(seed) : 40.f + 50.f * unit(seed));
            const float split = glm::radians(360.f * unit(seed));
            const float sign  = unit(seed) < 0.5f ? -1.f : 1.f;
            const float pitch = sign * speed * za::cos(off);
            const float side  = speed * za::sin(off);
            const float yaw = side * za::cos(split), roll = side * za::sin(split);
            const bool  taken = offPitch(pitch, yaw, roll) == nullptr;
            const bool  old   = za::abs(pitch) >= za::cos(glm::radians(45.f)) * speed;
            (kind == 0 ? spinsTaken : closesTaken) += taken ? 1 : 0;
            closesOld += kind == 1 && old ? 1 : 0;
        }
    }
    Con_Printf(
        "%s: %d synthetic spin flicks: %d taken as spins; %d lateral close flicks: %d taken as spins (the old "
        "45-degree cone alone: %d)\n",
        test2Name,
        n,
        spinsTaken,
        n,
        closesTaken,
        closesOld);
    test2.tally.check(spinsTaken == n, test2Name, "every synthetic spin flick (within 18 deg sideways) is a spin");
    test2.tally.check(closesTaken == 0, test2Name, "no synthetic lateral close flick (40-90 deg sideways) is a spin");
    // (gemrev2 2.2) One check of the axis: at the defaults a turn 35 deg sideways is a lateral flick, 50 deg a roll or
    // a wave (the cone names it); Flick Sideways at Most raised to 60 takes the 50-degree one (the cone had refused any
    // turn over 45 before the lateral limit was asked).
    const auto at = [](float deg)
    { return offPitch(1500.f * za::cos(glm::radians(deg)), 1500.f * za::sin(glm::radians(deg)), 0.f); };
    const char* at35 = at(35.f);
    const char* at50 = at(50.f);
    const int   id   = tunableIndex("vr_revolver_twirl_flick_lateral");
    char        lateral[32];
    q_strlcpy(lateral, vr_revolver_twirl_flick_lateral.string, sizeof(lateral));
    tunableSet(id, "60");
    const char* wide50 = at(50.f);
    tunableSet(id, lateral);
    Con_Printf("%s: axis: 35 deg off: %s; 50 deg off: %s; 50 deg off, sideways at most 60: %s\n",
               test2Name,
               at35 ? at35 : "taken",
               at50 ? at50 : "taken",
               wide50 ? wide50 : "taken");
    test2.tally.check(at35 && !ZA_STRCMP(at35, "not vertical enough (a lateral flick: the cylinder's close)"),
                      test2Name,
                      "35 deg sideways at the defaults: a lateral flick");
    test2.tally.check(at50 && !ZA_STRCMP(at50, "not about the gun's pitch (a roll or a wave)"),
                      test2Name,
                      "50 deg sideways at the defaults: a roll or a wave");
    test2.tally.check(!wide50, test2Name, "Flick Sideways at Most 60 takes a flick 50 deg sideways (over the cone)");
    // (gemrev2: Spin::early) An early return flicked on again spins free with no early stop noted; its settle neither.
    Spin&      sp    = st().hands[HAND_MAIN].spin;
    const Spin saved = sp;
    sp               = Spin{};
    sp.phase         = Phase::Free;
    sp.vel           = 200.f;
    sp.angle         = 100.f;
    returnHome(sp, sp.vel);
    observed.earlyStops--; // (not one of the test's own)
    const bool wasEarly = sp.early;
    start(HAND_MAIN, 1.f, "the early test");
    const bool reflicked = sp.early;
    settle(sp, speedOf(sp), false);
    test2.tally.check(wasEarly && !reflicked && !sp.early,
                      test2Name,
                      "an early return flicked on again: no early stop noted (spinning, then settling)");
    sp = saved;
}

// revflick (his note vrtesthall 18-49-20): his own recorded flicks (Misc/quakevr/revflick_takes.py: the main hand's
// angles every frame of his 18:49 and 16:49 replays) through the flick's measure and verdict as they run in the game
// (measureTurn, judgeFlick), the drawn revolver's frame in the hand: his up and his down spin flicks, and his cylinder
// closes with the cylinder out until each close (and the stat's frame of lag), so its lockout as in the game.
struct RecFrame
{
    int pitch, yaw, roll, dt, out; // hundredths of a degree; 10 us; the cylinder out
};
struct RecFlick
{
    const char* take;
    char        kind; // 'u' up, 'd' down, 'c' a cylinder close
    int         at, first, count;
};
#include "vr_revflick_takes.inc"

// How a recorded close's cylinder is taken: shut all along (the classifier alone), out as recorded (until the close
// roll has turned his close angle, a frame of lag), or shut at the close roll's first frame (a close seen sooner).
enum class Cyl
{
    Shut,
    AsRecorded,
    ShutEarly,
};

// Whether the recorded flick spins the gun.
[[nodiscard]] bool recordedSpins(const RecFlick& f, Cyl cyl)
{
    HandState h;
    h.gunInHand = st().hands[HAND_MAIN].gunInHand;
    double    now{100.0};
    glm::vec3 lastFwd{0.f}, lastUp{0.f};
    bool      spins = false;
    for (int k = 0; k < f.count; k++)
    {
        const RecFrame& fr = recFrames[f.first + k];
        glm::vec3       fwd, right, up;
        hands::angleVectors({fr.pitch * 0.01f, fr.yaw * 0.01f, fr.roll * 0.01f}, fwd, right, up);
        const float dt = static_cast<float>(fr.dt) * 1e-5f;
        now += dt;
        // (A close's frames start 5 before its roll: revflick_takes.py.)
        const bool out = fr.out != 0 && (cyl == Cyl::AsRecorded || (cyl == Cyl::ShutEarly && k < 5));
        if (out)
        {
            h.openAt = now;
        }
        if (k > 0 && dt > 1e-4f)
        {
            const FlickTurn t = measureTurn(lastFwd, lastUp, fwd, up, h.gunInHand, dt);
            const char*     refused{nullptr};
            const bool      taken = judgeFlick(h, t, 0.f, now, true, !out, "its cylinder out", refused) && !refused;
            if (taken && f.kind == 'c' && cyl == Cyl::AsRecorded)
            {
                Con_Printf(
                    "%s: his close %s frame %d spins it %.2f s after the roll's start (%+.0f deg/s; yaw %+.0f, "
                    "roll %+.0f)\n",
                    test2Name,
                    f.take,
                    f.at,
                    now - 100.0 - 5.0 * dt,
                    t.rate,
                    t.yaw,
                    t.roll);
            }
            spins = taken || spins;
        }
        lastFwd = fwd;
        lastUp  = up;
    }
    return spins;
}

struct RecCounts
{
    int n[3]{}, spun[3]{}; // up, down, close
    int closesAlone{0};    // closes the classifier alone takes (no cylinder, no lockout)
    int closesEarly{0};    // closes that spin it with the cylinder seen shut at the close roll's start
};

[[nodiscard]] RecCounts recordedCounts()
{
    RecCounts c;
    for (const RecFlick& f : recFlicks)
    {
        const int i = f.kind == 'u' ? 0 : f.kind == 'd' ? 1 : 2;
        c.n[i]++;
        c.spun[i] += recordedSpins(f, Cyl::AsRecorded) ? 1 : 0;
        c.closesAlone += i == 2 && recordedSpins(f, Cyl::Shut) ? 1 : 0;
        c.closesEarly += i == 2 && recordedSpins(f, Cyl::ShutEarly) ? 1 : 0;
    }
    return c;
}

void recorded()
{
    // next's rule for the comparison (the up flick as the down: 1300 deg/s, 25 deg sideways), then the current one.
    // (Tunables: set and put back through their table, at once.)
    const int speedId = tunableIndex("vr_revolver_twirl_flick_speed_up");
    const int sideId  = tunableIndex("vr_revolver_twirl_flick_lateral_up");
    char      speedUp[32], lateralUp[32], speed[32], lateral[32];
    q_strlcpy(speedUp, vr_revolver_twirl_flick_speed_up.string, sizeof(speedUp));
    q_strlcpy(lateralUp, vr_revolver_twirl_flick_lateral_up.string, sizeof(lateralUp));
    q_strlcpy(speed, vr_revolver_twirl_flick_speed.string, sizeof(speed));
    q_strlcpy(lateral, vr_revolver_twirl_flick_lateral.string, sizeof(lateral));
    tunableSet(speedId, speed);
    tunableSet(sideId, lateral);
    const RecCounts old = recordedCounts();
    tunableSet(speedId, speedUp);
    tunableSet(sideId, lateralUp);
    const RecCounts c = recordedCounts();
    Con_Printf(
        "%s: his recorded flicks: up %d/%d spin (the down's rule: %d), down %d/%d (%d), closes %d/%d (%d; seen shut at "
        "the roll's start, a flick 0.55 s on or later: %d, %d; the classifier alone, no lockout: %d, %d)\n",
        test2Name,
        c.spun[0],
        c.n[0],
        old.spun[0],
        c.spun[1],
        c.n[1],
        old.spun[1],
        c.spun[2],
        c.n[2],
        old.spun[2],
        c.closesEarly,
        old.closesEarly,
        c.closesAlone,
        old.closesAlone);
    const auto share = [](int k, int n) { return n > 0 ? static_cast<float>(k) / static_cast<float>(n) : 0.f; };
    test2.tally.check(c.n[0] >= 10 && c.n[1] >= 3 && c.n[2] >= 10, test2Name, "his recorded up, down and close flicks");
    test2.tally.check(share(c.spun[0], c.n[0]) >= 0.85f, test2Name, "his up flicks spin it (85% at least)");
    test2.tally.check(share(c.spun[1], c.n[1]) >= 0.85f, test2Name, "his down flicks spin it (85% at least)");
    test2.tally.check(za::abs(share(c.spun[0], c.n[0]) - share(c.spun[1], c.n[1])) <= 0.15f,
                      test2Name,
                      "up flicks as easy as down flicks (within 15%)");
    test2.tally.check(c.spun[2] == 0, test2Name, "none of his cylinder closes spins it");
}

// Frames counted from a pitch flick down at frame 2 until it is home; true once home (the count in `out`).
bool spinHome(int& out)
{
    if (flick2(2, 4, test2.pitch, -20.f))
    {
        return false;
    }
    comeBack2(8);
    const Spin& sp = st().hands[HAND_MAIN].spin;
    if (test2.frame > 6 && sp.phase == Phase::Settle && sp.early)
    {
        test2.earlyStepMost = za::max(test2.earlyStepMost, za::abs(sp.angle - test2.lastAngle));
    }
    test2.lastAngle = sp.angle;
    if (test2.frame > 6 && !spinning(HAND_MAIN))
    {
        out = test2.frame - 2;
        return true;
    }
    return false;
}

void test2Frame()
{
    if (test2.phase == T2::Off)
    {
        return;
    }
    test2.frame++;
    test2.total++;
    const auto check = [](bool ok, const char* what) { test2.tally.check(ok, test2Name, what); };
    if (test2.total > 72 * 90)
    {
        check(false, "timed out");
        finish2();
        return;
    }
    const int bits = revolverBits(HAND_MAIN);
    switch (test2.phase)
    {
        case T2::Setup:
            if (test2.frame % 72 == 1)
            {
                pose2();
            }
            else if (test2.frame > 90 && (bits & rvHeldBit) && !(bits & rvOpenBit))
            {
                (void)sentFingers(test2.restIndex);
                next2(T2::Classify);
            }
            else if (test2.frame > 600)
            {
                check(false, "no heavy revolver in the main hand");
                finish2();
            }
            break;

        case T2::Classify:
            classify(200);
            recorded();
            observed = Observed{};
            next2(T2::Fingers);
            break;

        case T2::Fingers:
            if (spinHome(test2.homeEarly))
            {
                Con_Printf(
                    "%s: early stop (under %.0f deg/s, from %.0f): home %d frames after the flick, its largest "
                    "step a frame %.1f deg\n",
                    test2Name,
                    vr_revolver_twirl_stop_speed.value,
                    observed.earlyFrom,
                    test2.homeEarly,
                    test2.earlyStepMost);
                check(observed.earlyStops > 0 && observed.earlyFrom <= vr_revolver_twirl_stop_speed.value + 1.f,
                      "a slowing spin stops early under the threshold");
                check(angle(HAND_MAIN) == 0.f &&
                          test2.earlyStepMost < 1.5f * vr_revolver_twirl_return_speed.value / 72.f + 5.f,
                      "the early stop comes home pointing forward, at about its return speed");
                Con_Printf(
                    "%s: the fingers' dodge: %d frames, at most %.2f a joint off the open pose, drawn %.2f of it "
                    "(strength %.2f)\n",
                    test2Name,
                    observed.dodgeFrames,
                    observed.dodgeMost,
                    observed.dodgeDrawnAtMost,
                    vr_revolver_twirl_finger_ik_strength.value);
                check(observed.dodgeFrames > 0 && observed.dodgeMost > 0.1f,
                      "the fingers move out of the spinning gun's way");
                check(za::abs(observed.dodgeDrawnAtMost -
                              za::clamp(vr_revolver_twirl_finger_ik_strength.value, 0.f, 1.f)) < 0.1f,
                      "the dodge is drawn at its strength over the open pose");
                keep(1, "vr_revolver_twirl_stop_speed", "0");
                next2(T2::Slow);
                break;
            }
            if (test2.frame == 16)
            {
                float       index = 0.f;
                const float rest  = sentFingers(index);
                (void)rest;
                Con_Printf("%s: mid-spin the index's curl %.2f (rest %.2f, bend %.2f)\n",
                           test2Name,
                           index,
                           test2.restIndex,
                           vr_revolver_twirl_index_bend.value);
                check(spinning(HAND_MAIN) && za::abs(index - vr_revolver_twirl_index_bend.value) < 0.25f,
                      "mid-spin the index takes its fixed bend (drawn and sent)");
            }
            if (test2.frame > 72 * 8)
            {
                check(false, "the spin came home");
                next2(T2::Slow);
            }
            break;

        case T2::Slow:
            if (test2.count2 == 0)
            {
                if (test2.frame >= 30) // (the stop speed's 0 in)
                {
                    test2.count2 = 1;
                    test2.frame  = 1;
                }
                break;
            }
            if (spinHome(test2.homeSlow))
            {
                Con_Printf("%s: without the early stop home %d frames after the flick (with it %d)\n",
                           test2Name,
                           test2.homeSlow,
                           test2.homeEarly);
                check(test2.homeEarly < test2.homeSlow, "the early stop ends the spin sooner");
                Cbuf_AddText(va("vr_revolver_twirl_stop_speed \"%s\"\n", test2.saved[1]));
                test2.saved[1][0] = 0;
                next2(T2::Lateral);
                break;
            }
            if (test2.frame > 72 * 12)
            {
                check(false, "the slow spin came home");
                next2(T2::Lateral);
            }
            break;

        case T2::Lateral:
            if (test2.frame == 1)
            {
                test2.count = observed.refusals;
            }
            if (test2.frame == 30)
            {
                float index = 0.f;
                (void)sentFingers(index);
                Con_Printf("%s: home: the index's curl %.2f (rest %.2f)\n", test2Name, index, test2.restIndex);
                check(za::abs(index - test2.restIndex) < 0.2f, "home: the index back on the trigger");
            }
            // A pitch flick with a yaw part about as large (inside the old 45-degree cone, as the gun measures it).
            if (test2.frame > 30 && flick2(31, 4, test2.yaw, 18.f))
            {
                test2.pitch -= 20.f;
                pose2();
                break;
            }
            comeBack2(36);
            if (test2.frame == 40)
            {
                check(!spinning(HAND_MAIN) && observed.refusals > test2.count &&
                          !ZA_STRCMP(observed.lastRefusal, "not vertical enough (a lateral flick: the cylinder's close)"),
                      "a lateral (yaw) flick is refused: not vertical");
            }
            if (test2.frame == 80)
            {
                keep(2,
                     "vr_revolver_open_flick_angle",
                     "60"); // (as vr_revolver_twirl_test: the server sees under half the mock's roll)
                next2(T2::CloseOpen);
            }
            break;

        case T2::CloseOpen:
            if (flick2(2, 8, test2.roll, 30.f))
            {
                break;
            }
            comeBack2(12);
            if (bits & rvOpenBit)
            {
                test2.count = 1;
            }
            if (test2.frame == 150)
            {
                check(test2.count == 1, "a roll swings the cylinder out");
                next2(T2::CloseShut);
            }
            break;

        case T2::CloseShut:
            // The close flick: the roll back the other way, sharply, with a sloppy pitch part of two thirds of it (fast
            // enough to have spun it alone).
            if (flick2(2, 8, test2.roll, -30.f))
            {
                test2.pitch -= 20.f;
                pose2();
                break;
            }
            comeBack2(12);
            if (spinning(HAND_MAIN))
            {
                test2.count = 1;
            }
            if (!(bits & rvOpenBit) && test2.frame >= 12 && test2.count2 == 0)
            {
                test2.count2 = test2.frame; // (the frame it was seen shut)
            }
            // A pitch flick down right after it shut (inside the close lockout).
            if (test2.count2 > 0 && test2.frame >= test2.count2 + 20 && test2.frame < test2.count2 + 24)
            {
                test2.pitch -= 20.f;
                pose2();
            }
            if (test2.frame == 200)
            {
                check(!(bits & rvOpenBit), "the close flick shuts the cylinder");
                check(test2.count == 0, "the close flick and a flick just after it spin nothing");
                check(!ZA_STRCMP(observed.lastRefusal, "the cylinder just shut") ||
                          !ZA_STRCMP(observed.lastRefusal, "not vertical enough (a lateral flick: the cylinder's close)"),
                      "the flicks after the close are refused (lateral, or inside the lockout)");
                Con_Printf("%s: after the close: the last refusal \"%s\"\n", test2Name, observed.lastRefusal);
                Cbuf_AddText("vr_test_give_wid 29\nimpulse 149\n");
                next2(T2::Pistol);
            }
            break;

        case T2::Pistol:
        case T2::Flare:
        {
            const Kind want = test2.phase == T2::Pistol ? Kind::NailPistol : Kind::FlareGun;
            if (test2.count == 0)
            {
                if (heldKind(HAND_MAIN) == want)
                {
                    test2.count = test2.frame;
                    Con_Printf("%s: the %s in the main hand; its index fingertip at %.2f %.2f %.2f in its frame\n",
                               test2Name,
                               kindName(want),
                               observed.indexTip[HAND_MAIN].x,
                               observed.indexTip[HAND_MAIN].y,
                               observed.indexTip[HAND_MAIN].z);
                }
                else if (test2.frame > 400)
                {
                    check(false,
                          want == Kind::NailPistol ? "the nail pistol in the main hand" : "the flare gun in the main hand");
                    next2(test2.phase == T2::Pistol ? T2::Flare : T2::PistolsOff);
                }
                break;
            }
            const int at = test2.frame - test2.count; // frames since it was in the hand
            if (at >= 60 && at < 64)
            {
                test2.pitch -= 20.f;
                pose2();
                break;
            }
            if (at >= 68)
            {
                comeBack2(0);
            }
            if (at == 80)
            {
                const glm::vec3 p = pivotOf(want);
                check(spinning(HAND_MAIN) && observed.turnedKind == want && observed.turnedPivot[0] == p.x &&
                          observed.turnedPivot[1] == p.y && observed.turnedPivot[2] == p.z,
                      want == Kind::NailPistol ? "the nail pistol spins round its own pivot"
                                               : "the flare gun spins round its own pivot");
            }
            if (at > 80 && !spinning(HAND_MAIN))
            {
                if (test2.phase == T2::Pistol)
                {
                    Cbuf_AddText("vr_test_give_wid 30\nimpulse 149\n");
                    next2(T2::Flare);
                }
                else
                {
                    keep(3, "vr_revolver_twirl_pistols", "0");
                    next2(T2::PistolsOff);
                }
            }
            break;
        }

        case T2::PistolsOff:
            if (test2.frame == 1)
            {
                test2.count = observed.refusals;
            }
            if (test2.frame > 20 && flick2(21, 4, test2.pitch, -20.f))
            {
                break;
            }
            comeBack2(26);
            if (test2.frame == 40)
            {
                check(!spinning(HAND_MAIN) && observed.refusals > test2.count &&
                          !ZA_STRCMP(observed.lastRefusal, "no gun that spins in the hand"),
                      "with vr_revolver_twirl_pistols 0 the flare gun doesn't spin");
                next2(T2::Done);
            }
            break;

        case T2::Done:
        case T2::Off:
            finish2();
            break;
    }
}

void test2_f()
{
    test2       = Test2{};
    observed    = Observed{};
    test2.phase = T2::Setup;
    // The hand closed round the grip (as vr_revolver_twirl_test); the index bend set apart from its rest on the trigger
    // (put back at the end) so the check sees it taken.
    Cbuf_AddText("vr_mock_fingers main 0 1 1 1\n");
    keep(0, "vr_revolver_twirl_index_bend", "2");
    Con_Printf("%s: starting\n", test2Name);
}
