// vr_climbrope_ridetest.inc -- included by vr_climbrope.cpp, in its anonymous namespace (after vr_climbrope_touchtest.inc).
// ---------------------------------------------------------------------------------------------------------------------
// vr_chain_ride_test [seed] [seconds] [off] (ropecut2, his VR note vrropesdemo_2026-12-05_03-03-09: "many of the chain
// links became very bunched up together" playing with the chain back and forth; map vrropesdemo, VR: the mock headset).
// A seeded stress of vrropesdemo's two chains (Beat 1's in the shaft, Beat 2's over the lava: he is made god for the
// run): the mock hand put on a chain at a random height and its grip pressed; then, for `seconds` (90) of game time,
// random turns of: the swing pumped back and forth (the stick), pulls up and lets down with the holding hands (slow and
// fast), the other hand taking it higher or lower (on the part below him too, whipping about), one hand letting go,
// both letting go for a moment and taking it again as it swings, and the part below him whipped sideways (his legs).
// Every frame each chain's pieces are measured: the shortest against its rest, and the closest two points two or more
// apart on the part laid above his lowest hand (links into each other). Checks: the shortest piece never under
// rideShortLeast of its rest, the laid part's links never closer than that, and the run did ride (grabs, frames on it).
// The run sets vr_climb_stamina 0 (a minute's hanging would tire his grip off the chain) and gives it back at the end.
// (ridedrop) It loads vrropesdemo itself (the server's stream seeded, rideMapSeed) and starts a fixed count of frames
// into it, so a seed's run is the same whatever ran before (a `wait10` or `wait30` first, the Debug menu after play).
// (chaincap) A swing that came near the over-the-top cap is checked to have slowed smoothly (capTrace: no step in its
// vertical speed, the hard stop taking nothing); `captrace` prints each step there (angle, height under it, speed).
// `off`: a rider's holds kept where they were taken along a slack rope (rideSlackKept, before the fix). The verdict line
// `vr_chain_ride_test: N passed, M failed` ends it (-QuitOn).
constexpr const char* rideTestName    = "vr_chain_ride_test";
constexpr float       rideShortLeast  = 0.6f;    // a piece's length over its rest, at least, ever
constexpr int         rideReport      = 72 * 10; // frames between progress lines
constexpr int         rideLoadGiveUp  = 72 * 10; // (ridedrop) frames the fresh vrropesdemo may take to come up
constexpr za::U64     rideMapSeed     = 1u;      // (ridedrop) the server's random stream on that load (srvrandom)
constexpr int         rideGrabWait    = 24;      // frames a hand put on the chain waits for the hold
constexpr int         ridePlaceGiveUp = 72;      // frames a placing waits for the first hold
constexpr int         rideMissedMost  = 12;      // placings that took no hold, at most
constexpr float       rideCatchReach  = 36.f;    // (after a drop) units from his head the chain is caught within
constexpr float       rideCatchOver   = 44.f;    // units over his middle the catching hand reaches for the chain
constexpr int         rideCatchHold   = 4;    // frames a catch's pressed grip waits for the hold before it tries again
constexpr float       rideDropSlow    = 60.f; // units/s his swing is under before a drop lets go
constexpr int         rideDropWait    = 72 * 3; // frames a drop waits for that at most
constexpr float       rideDropBelow   = 120.f;  // units of chain under his lowest hand a drop needs
constexpr int         rideCatchWait   = 36;     // frames a catch tries for
constexpr int         rideDropClimbs  = 10;     // hands over before a drop, at most (rideDropBelow)
constexpr float rideCapStepMost = 40.f; // (chaincap) units/s a step's vertical speed changes near the top cap, at most
constexpr float rideCapStopMost = 10.f; // (chaincap) units/s the hard stop at the cap takes off, at most

enum class RideStep
{
    Off,
    Load,  // (ridedrop) vrropesdemo loaded afresh, waiting for its new world and the player in it
    Place, // put under a chain, a hand on it, the grip pressed
    Ride,  // on it: the turns
    Grab,  // the other hand (or after a drop, the first) put on it, waiting for the hold
    Drop,  // let go: falling a few frames
};

enum class RideTurn
{
    Pump,
    Pull,
    Other,
    LetOne,
    Drop,
    Whip,
    Count
};

struct RideTest
{
    RideStep  step{RideStep::Off};
    za::U32   rng{1u};
    za::U32   seed{1u};
    int       settle{0}, length{0}, total{0}, stepFrames{0}; // (length: the run's frames)
    int       worldAt{0}, loadWait{0}; // (ridedrop) hopTest.worlds when the map was asked for; frames since
    int       chains[2]{0, 0};
    int       chain{0};     // the chain this turn
    int       hand{0};      // the hand being put on it (0 off, 1 main)
    glm::vec3 target{0.f};  // where on the chain that hand goes
    float     targetS{0.f}; // along it
    RideTurn  turn{RideTurn::Pump};
    int       turnLeft{0}; // frames left of this turn
    float     pumpWay{1.f};
    int       pumpEvery{36};
    float     pullSpeed{0.f}; // units/s the holding hands move down (up: negative)
    int       dropFor{0};
    bool      afterDrop{false};
    int       catchGrip{-1}; // (after a drop) the frame the catching hand's grip was pressed, -1 not yet
    int       catchTries{0};
    int       dropClimbs{0};   // a drop's climb up the chain so far (rideNextTurn)
    float     catchNear{1e9f}; // this catch's nearest the chain came to his head
    int       catchPresses{0}; // this catch's grip presses
    float     catchFar{0.f};   // the farthest a caught point was from his head
    // tallies
    int   riding{0}, grabs{0}, regrabs{0}, missed{0}, whips{0}, places{0}, turns[static_cast<int>(RideTurn::Count)]{};
    float shortest{1e9f}, laidClosest{1e9f}, scaleLeast{1e9f};
    int   shortestFrame{0}, shortestPiece{-1}, laidFrame{0};
    bool  shortestRidden{false};
    float windowShortest{1e9f}; // this report window's
    char  shortestWhy[256]{};   // the shortest's rope, rider and turn
    int   otherTries{0}, otherTaken{0};
    bool  dumped{false};
    char  staminaWas[32]{}; // vr_climb_stamina before the run (it runs with 0), given back at its end
    testkit::Tally tally;
};
RideTest rideTest; // seat-shared: a test's state

[[nodiscard]] float rideRand(RideTest& t, float lo, float hi)
{
    return lo + (hi - lo) * vrand::xorshift01(t.rng);
}

[[nodiscard]] int rideRandInt(RideTest& t, int lo, int hi) // [lo, hi]
{
    return lo + static_cast<int>(vrand::xorshift32(t.rng) % static_cast<za::U32>(hi - lo + 1));
}

[[nodiscard]] const char* rideHandName(int hand)
{
    return hand == 0 ? "off" : "main";
}

void rideSetGrip(int hand, bool on)
{
    sendNow(va("vr_mock_button %s grip %d\n%cgrab%s\n", rideHandName(hand), on ? 1 : 0, on ? '+' : '-', rideHandName(hand)));
}

[[nodiscard]] bool rideHolds(edict_t* pl, int hand)
{
    glm::vec3 at{0.f}, out{0.f};
    return climb::serverHold(pl, hand, at, out) && climb::ropeHands(pl) > 0;
}

[[nodiscard]] float rideLength(const Rope& r)
{
    float len = 0.f;
    for (const float piece : r.rest)
    {
        len += piece;
    }
    return len;
}

// Each chain measured this frame: its shortest piece, and (ridden) its laid part's closest points two or more apart.
void rideMeasure(RideTest& t, int client)
{
    for (const int id : t.chains)
    {
        const Rope* r = ropeOf(id);
        if (!r)
        {
            continue;
        }
        const bool   ridden = r->rider.client == client && r->rider.started && !r->rider.monkey;
        const Rider& rd     = r->rider;
        float        arc    = 0.f;
        za::SizeT    laid   = 0;
        for (za::SizeT i = 1; ridden && i < r->p.size() && arc <= rd.sLow + 1e-3f; i++)
        {
            arc += r->rest[i - 1];
            laid = i;
        }
        for (za::SizeT j = 0; j + 1 < r->p.size(); j++)
        {
            const float share = glm::distance(r->p[j], r->p[j + 1]) / za::max(r->rest[j], 1e-3f);
            t.windowShortest  = za::min(t.windowShortest, share);
            if (share < t.shortest)
            {
                t.shortest       = share;
                t.shortestFrame  = t.total;
                t.shortestPiece  = static_cast<int>(j);
                t.shortestRidden = ridden;
                if (share < rideShortLeast && !t.dumped)
                {
                    // (the first piece under the limit: the chain's points and his line, once)
                    t.dumped = true;
                    Con_Printf("%s: f %d collapse: top (%.1f %.1f %.1f) anchor z %.1f bob (%.1f %.1f %.1f) radius %.1f pivot (%.1f %.1f %.1f)\n",
                               rideTestName,
                               t.total,
                               r->top.x,
                               r->top.y,
                               r->top.z,
                               r->anchor.z,
                               rd.bob.x,
                               rd.bob.y,
                               rd.bob.z,
                               rd.radius,
                               rd.pivot.x,
                               rd.pivot.y,
                               rd.pivot.z);
                    for (za::SizeT k = 0; k < r->p.size(); k++)
                    {
                        Con_Printf("%s:   p%d (%.1f %.1f %.1f)%s\n",
                                   rideTestName,
                                   static_cast<int>(k),
                                   r->p[k].x,
                                   r->p[k].y,
                                   r->p[k].z,
                                   r->pinned[k] ? " pinned" : "");
                    }
                }
                q_snprintf(t.shortestWhy,
                           sizeof(t.shortestWhy),
                           "rope %d of %d pieces, laid to point %d, holds s %.1f d %.1f / s %.1f d %.1f, turn %d step %d, wrapped %d at %.1f, its ends z %.1f %.1f, the floor under it %.1f",
                           id,
                           static_cast<int>(r->p.size()) - 1,
                           static_cast<int>(laid),
                           rd.sHigh,
                           rd.dHigh,
                           rd.sLow,
                           rd.dLow,
                           static_cast<int>(t.turn),
                           static_cast<int>(t.step),
                           rd.wrapped ? 1 : 0,
                           rd.pivotAt,
                           r->p[j].z,
                           r->p[j + 1].z,
                           worldtrace::serverLine(r->p[j], r->p[j] - glm::vec3{0.f, 0.f, 512.f}, nullptr).endpos[2]);
            }
        }
        if (!ridden)
        {
            continue;
        }
        t.scaleLeast = za::min(t.scaleLeast, rd.sLow > 1e-3f ? rd.dLow / rd.sLow : 1.f);
        for (za::SizeT i = 0; i <= laid; i++)
        {
            for (za::SizeT j = i + 2; j <= laid; j++)
            {
                const float share = glm::distance(r->p[i], r->p[j]) / za::max(r->rest[i], 1e-3f);
                if (share < t.laidClosest)
                {
                    t.laidClosest = share;
                    t.laidFrame   = t.total;
                }
            }
        }
    }
}

// The nearest point on chain `id` to `to` (kept off its top): where and how far along.
[[nodiscard]] bool rideNearest(int id, const glm::vec3& to, glm::vec3& at, float& s)
{
    const Rope* r = ropeOf(id);
    if (!r || r->p.size() < 2)
    {
        return false;
    }
    float best = 1e9f, arc = 0.f;
    for (za::SizeT j = 0; j + 1 < r->p.size(); arc += r->rest[j], j++)
    {
        const glm::vec3 a = r->p[j], ab = r->p[j + 1] - a;
        const float     len2 = glm::dot(ab, ab);
        const float     f    = len2 > 1e-6f ? za::clamp(glm::dot(to - a, ab) / len2, 0.f, 1.f) : 0.f;
        const float     d    = glm::distance(to, a + ab * f);
        if (d < best && arc + r->rest[j] * f > 16.f)
        {
            best = d;
            at   = a + ab * f;
            s    = arc + r->rest[j] * f;
        }
    }
    return best < 1e9f;
}

void rideEnd(RideTest& t)
{
    sendNow("vr_mock_stick off 0 0\n");
    rideSetGrip(0, false);
    rideSetGrip(1, false);
    Con_Printf(
        "%s: seed %u, %d frames (%d on a chain), %d placings (%d missed), %d holds taken (%d again after a drop), "
        "%d whips; turns pump %d pull %d other %d letone %d drop %d whip %d%s\n",
        rideTestName,
        t.seed,
        t.total,
        t.riding,
        t.places,
        t.missed,
        t.grabs,
        t.regrabs,
        t.whips,
        t.turns[0],
        t.turns[1],
        t.turns[2],
        t.turns[3],
        t.turns[4],
        t.turns[5],
        rideSlackKept ? " (fix off)" : "");
    Con_Printf(
        "%s: shortest piece %.3f of its rest (frame %d, piece %d, %s), laid links' closest %.3f (frame %d), the "
        "rider's d/s lowest %.3f\n",
        rideTestName,
        t.shortest,
        t.shortestFrame,
        t.shortestPiece,
        t.shortestRidden ? "ridden" : "free",
        t.laidClosest < 1e8f ? t.laidClosest : -1.f,
        t.laidFrame,
        t.scaleLeast < 1e8f ? t.scaleLeast : -1.f);
    Con_Printf(
        "%s: the shortest: %s; the other hand took it %d of %d tries; caught %d of %d drops (the farthest %.1f "
        "from his head)\n",
        rideTestName,
        t.shortestWhy,
        t.otherTaken,
        t.otherTries,
        t.regrabs,
        t.catchTries,
        t.catchFar);
    t.tally.check(t.riding >= t.total / 4,
                  rideTestName,
                  va("on a chain %d of %d frames (at least a quarter)", t.riding, t.total));
    t.tally.check(t.grabs >= 10 && t.regrabs >= 2,
                  rideTestName,
                  va("%d holds taken (at least 10), %d after a drop (at least 2)", t.grabs, t.regrabs));
    t.tally.check(t.missed <= rideMissedMost,
                  rideTestName,
                  va("%d placings took no hold (at most %d)", t.missed, rideMissedMost));
    t.tally.check(t.shortest >= rideShortLeast,
                  rideTestName,
                  va("the shortest piece %.3f of its rest (at least %.2f; frame %d, piece %d, %s)",
                     t.shortest,
                     rideShortLeast,
                     t.shortestFrame,
                     t.shortestPiece,
                     t.shortestRidden ? "ridden" : "free"));
    t.tally.check(t.laidClosest >= rideShortLeast,
                  rideTestName,
                  va("the laid links' closest two %.3f of a rest apart (at least %.2f; frame %d)",
                     t.laidClosest,
                     rideShortLeast,
                     t.laidFrame));
    // (chaincap) the over-the-top cap: a swing that came near it slowed smoothly, never stopped at once
    Con_Printf(
        "%s: the top cap: %d swings into its last %.0f degrees (%d steps), the closest %.2f under it, the "
        "largest speed step there %.1f units/s, the hard stop %d steps taking %.1f units/s at most (band %s, "
        "soft %s)\n",
        rideTestName,
        capTrace.entries,
        capTraceDeg,
        capTrace.steps,
        capTrace.nearest < 1e8f ? capTrace.nearest : -1.f,
        capTrace.stepMost,
        capTrace.stops,
        capTrace.stopMost,
        vr_rope_top_band.string,
        vr_rope_top_soft.string);
    if (!rideSlackKept && capTrace.entries > 0)
    {
        t.tally.check(capTrace.stopMost <= rideCapStopMost && capTrace.stepMost <= rideCapStepMost,
                      rideTestName,
                      va("near the top cap: the largest speed step %.1f (at most %.0f), the hard stop took %.1f "
                         "(at most %.0f) units/s",
                         capTrace.stepMost,
                         rideCapStepMost,
                         capTrace.stopMost,
                         rideCapStopMost));
    }
    capTrace.on    = false;
    capTrace.print = false;
    rideSlackKept  = false;
    t.step         = RideStep::Off;
    Cvar_Set("vr_climb_stamina", t.staminaWas);
    Con_Printf("%s: vr_climb_stamina given back: %s\n", rideTestName, vr_climb_stamina.string);
    t.tally.verdict(rideTestName);
}

void rideStartPlace(RideTest& t)
{
    t.step        = RideStep::Place;
    t.stepFrames  = 0;
    t.chain       = t.chains[rideRandInt(t, 0, 1)];
    t.hand        = rideRandInt(t, 0, 1);
    const Rope* r = ropeOf(t.chain);
    t.targetS     = r ? rideRand(t, 0.3f, 0.8f) * rideLength(*r) : 0.f;
    t.target      = r ? pointAtArc(*r, t.targetS) : glm::vec3{0.f};
    t.places++;
}

void rideNextTurn(RideTest& t, edict_t* pl)
{
    t.step = RideStep::Ride;
    t.turn = static_cast<RideTurn>(rideRandInt(t, 0, static_cast<int>(RideTurn::Count) - 1));
    // (a drop only with rideDropBelow of chain under his hands, to be caught on as he falls: else he climbs up it
    // first, a hand over the other at most rideDropClimbs times, then drops)
    if (t.turn == RideTurn::Drop || t.dropClimbs > 0)
    {
        const Rope* r   = ropeOf(t.chain);
        const bool  low = r && rideLength(*r) - r->rider.sLow < rideDropBelow;
        t.turn          = low && t.dropClimbs < rideDropClimbs ? RideTurn::Other : RideTurn::Drop;
        t.dropClimbs    = t.turn == RideTurn::Other ? t.dropClimbs + 1 : 0;
    }
    t.turns[static_cast<int>(t.turn)]++;
    switch (t.turn)
    {
        case RideTurn::Pump:
            t.turnLeft  = rideRandInt(t, 72, 72 * 4);
            t.pumpEvery = rideRandInt(t, 24, 90);
            break;
        case RideTurn::Pull:
            t.turnLeft  = rideRandInt(t, 18, 72);
            t.pullSpeed = rideRand(t, 20.f, 140.f) * (rideRandInt(t, 0, 1) ? 1.f : -1.f);
            break;
        case RideTurn::Other:
        {
            // the free hand (if both hold: let one go first) put on the chain above or below the lowest hold
            const bool off = rideHolds(pl, 0), main = rideHolds(pl, 1);
            if (off && main)
            {
                const int letGo = rideRandInt(t, 0, 1);
                rideSetGrip(letGo, false);
                t.hand = letGo;
            }
            else
            {
                t.hand = off ? 1 : 0;
            }
            const Rope* r = ropeOf(t.chain);
            if (!r)
            {
                t.turnLeft = 1;
                break;
            }
            const float len = rideLength(*r);
            t.targetS       = t.dropClimbs > 0 ? za::clamp(r->rider.sHigh - rideRand(t, 10.f, 20.f), 24.f, len - 8.f)
                                               : za::clamp(r->rider.sLow + rideRand(t, -24.f, 20.f), 24.f, len - 8.f);
            t.target        = pointAtArc(*r, t.targetS);
            t.step          = RideStep::Grab;
            t.stepFrames    = 0;
            t.afterDrop     = false;
            t.otherTries++;
            break;
        }
        case RideTurn::LetOne:
            if (rideHolds(pl, 0) && rideHolds(pl, 1))
            {
                rideSetGrip(rideRandInt(t, 0, 1), false);
            }
            t.turnLeft = rideRandInt(t, 12, 48);
            break;
        case RideTurn::Drop:
            // (let go once his swing is slow, rideDropSlow: let go at speed he flies off and the chain swings away
            // before the regrab delay is over; dropFor -1 until then)
            sendNow("vr_mock_stick off 0 0\n");
            t.step       = RideStep::Drop;
            t.dropFor    = -1;
            t.stepFrames = 0;
            break;
        case RideTurn::Whip:
        {
            // the part below his lowest hand knocked sideways (his legs): its points given 100-300 units/s
            if (Rope* r = ropeOf(t.chain); r && r->rider.client >= 0)
            {
                const float     yaw = rideRand(t, 0.f, 6.2831853f);
                const glm::vec3 v   = glm::vec3{za::cos(yaw), za::sin(yaw), 0.f} * rideRand(t, 100.f, 300.f);
                const float     h   = r->lastStep > 0.f ? r->lastStep : 1.f / 72.f;
                float           arc = 0.f;
                for (za::SizeT i = 1; i < r->p.size(); i++)
                {
                    arc += r->rest[i - 1];
                    if (arc > r->rider.sLow + 1e-3f && !r->pinned[i])
                    {
                        r->prev[i] -= v * h * za::min(1.f, (arc - r->rider.sLow) / 48.f);
                    }
                }
                r->asleep   = false;
                r->stillFor = 0.f;
                t.whips++;
            }
            t.turnLeft = rideRandInt(t, 12, 48);
            break;
        }
        case RideTurn::Count:
            break;
    }
}

// (ropecut3) After a drop: the hand kept on the chain's point nearest over his head as he falls and it swings, the
// grip pressed once that point is in reach (rideCatchReach) and the hand has had a frame to get there, let go and
// pressed again if no hold came (rideCatchHold frames); given up after rideGrabWait frames (placed again). (The aid
// before pressed the grip at a set frame wherever the chain was: it was out of reach then, 0-1 catches a run.)
void rideCatch(RideTest& t, edict_t* pl)
{
    const glm::vec3 overhead = vecOf(pl->v.origin) +
                               glm::vec3{0.f, 0.f, rideCatchOver}; // (over his head, not at his shoulders: their holsters win the grip)
    if (rideHolds(pl, t.hand))
    {
        t.grabs++;
        t.regrabs++;
        t.catchFar = za::max(t.catchFar, glm::distance(t.target, overhead));
        rideNextTurn(t, pl);
        return;
    }
    glm::vec3 at{0.f};
    float     s = 0.f;
    if (!rideNearest(t.chain, overhead, at, s) || t.stepFrames > rideCatchWait)
    {
        Con_Printf(
            "%s: f %d the %s hand missed the chain after a drop (%.1f from his head, the nearest %.1f; %d "
            "presses)\n",
            rideTestName,
            t.total,
            rideHandName(t.hand),
            glm::distance(at, overhead),
            t.catchNear,
            t.catchPresses);
        rideSetGrip(t.hand, false);
        rideStartPlace(t);
        return;
    }
    t.catchNear = za::min(t.catchNear, glm::distance(at, overhead));
    t.targetS   = s;
    t.target    = at;
    sendNow(va("vr_mock_hand_to %s %.1f %.1f %.1f\n", rideHandName(t.hand), at.x, at.y, at.z));
    if (t.catchGrip >= 0 && t.stepFrames - t.catchGrip >= rideCatchHold)
    {
        rideSetGrip(t.hand, false);
        t.catchGrip = -1;
    }
    else if (t.catchGrip < 0 && t.stepFrames >= 2 && glm::distance(at, overhead) <= rideCatchReach)
    {
        rideSetGrip(t.hand, true);
        t.catchGrip = t.stepFrames;
        t.catchPresses++;
    }
}

void rideTestFrame()
{
    RideTest& t = rideTest;
    if (t.step == RideStep::Load)
    {
        // (ridedrop) the new world, the client signed on and in it, before the settle's frames are counted
        const bool signedOn = sv.active && cls.state == ca_connected && cls.signon == SIGNONS;
        if (hopTest.worlds == t.worldAt || !signedOn || !firstPlayer())
        {
            if (++t.loadWait > rideLoadGiveUp)
            {
                t.tally.check(false, rideTestName, "vrropesdemo loaded afresh (timed out)");
                rideEnd(t);
            }
            return;
        }
        if (!t.tally.check(progs::bindings().isVrProgs && !hull::isFlat(firstPlayer()),
                           rideTestName,
                           "in VR (the mock headset) on vrropesdemo"))
        {
            rideEnd(t);
            return;
        }
        t.step = RideStep::Place;
    }
    edict_t* pl = firstPlayer();
    if (!pl)
    {
        return;
    }
    const int client = NUM_FOR_EDICT(pl) - 1;
    pl->v.flags      = static_cast<float>(static_cast<int>(pl->v.flags) | FL_GODMODE); // (Beat 2's lava)
    pl->v.health     = za::max(pl->v.health, 100.f);
    if (t.chains[0] == 0)
    {
        // the map settled: its two chains (Beat 1's top 0 136 438, Beat 2's 0 408 494)
        if (++t.settle < 20)
        {
            return;
        }
        for (const auto& kv : ropes)
        {
            const Rope& r = kv.second;
            if (r.params.chain && !r.loose && !r.params.pole && glm::distance(r.top, glm::vec3{0.f, 136.f, 438.f}) < 16.f)
            {
                t.chains[0] = kv.first;
            }
            if (r.params.chain && !r.loose && !r.params.pole && glm::distance(r.top, glm::vec3{0.f, 408.f, 494.f}) < 16.f)
            {
                t.chains[1] = kv.first;
            }
        }
        if (!t.tally.check(t.chains[0] > 0 && t.chains[1] > 0,
                           rideTestName,
                           va("vrropesdemo's two chains found (%d, %d)", t.chains[0], t.chains[1])))
        {
            t.chains[0] = 0;
            rideEnd(t);
            return;
        }
        Con_Printf("%s: chains %d and %d, seed %u, %d frames%s\n",
                   rideTestName,
                   t.chains[0],
                   t.chains[1],
                   t.seed,
                   t.length,
                   rideSlackKept ? " (fix off)" : "");
        rideStartPlace(t);
        return;
    }
    t.total++;
    capTrace.frame = t.total;
    t.stepFrames++;
    const bool holding = climb::ropeHands(pl) > 0;
    if (holding)
    {
        t.riding++;
    }
    rideMeasure(t, client);
    if (t.total % rideReport == 0)
    {
        Con_Printf("%s: f %d shortest %.3f (window %.3f) laid %.3f, on it %d, holds %d\n",
                   rideTestName,
                   t.total,
                   t.shortest,
                   t.windowShortest,
                   t.laidClosest < 1e8f ? t.laidClosest : -1.f,
                   t.riding,
                   t.grabs);
        t.windowShortest = 1e9f;
    }
    if (t.total >= t.length)
    {
        rideEnd(t);
        return;
    }
    switch (t.step)
    {
        case RideStep::Place:
        {
            if (holding)
            {
                // (the turns once he rides it: they go from his holds)
                if (const Rope* r = ropeOf(t.chain); r && r->rider.client == client && r->rider.started)
                {
                    t.grabs++;
                    rideNextTurn(t, pl);
                }
                return;
            }
            // (as vr_rope_wall_test vrropesdemo_swing: the chain 2 m over his feet, a step back from it, the hand on it)
            pl->v.origin[0] = t.target.x;
            pl->v.origin[1] = t.target.y - 12.f;
            pl->v.origin[2] = t.target.z - 2.f * units::metresToUnits() - pl->v.mins[2];
            VectorCopy(vec3_origin, pl->v.velocity);
            pl->v.flags      = static_cast<float>(static_cast<int>(pl->v.flags) & ~FL_ONGROUND);
            cl.viewangles[0] = -20.f;
            cl.viewangles[1] = 90.f;
            SV_LinkEdict(pl, false);
            if (t.stepFrames % 4 == 2)
            {
                sendNow(va("vr_mock_hand_to %s %.1f %.1f %.1f\n", rideHandName(t.hand), t.target.x, t.target.y, t.target.z));
            }
            if (t.stepFrames == 8)
            {
                rideSetGrip(t.hand, true);
            }
            if (t.stepFrames > ridePlaceGiveUp)
            {
                t.missed++;
                rideSetGrip(t.hand, false);
                if (t.missed > rideMissedMost * 2)
                {
                    rideEnd(t);
                    return;
                }
                rideStartPlace(t);
            }
            return;
        }
        case RideStep::Grab:
        {
            if (t.afterDrop)
            {
                rideCatch(t, pl);
                return;
            }
            if (!rideHolds(pl, t.hand))
            {
                // (followed while it moves: the hand put on its point as it is now)
                if (const Rope* r = ropeOf(t.chain))
                {
                    t.target = pointAtArc(*r, t.targetS);
                }
                sendNow(va("vr_mock_hand_to %s %.1f %.1f %.1f\n", rideHandName(t.hand), t.target.x, t.target.y, t.target.z));
            }
            if (t.stepFrames == 6)
            {
                rideSetGrip(t.hand, true);
            }
            if (t.stepFrames > 6 && rideHolds(pl, t.hand))
            {
                t.grabs++;
                t.otherTaken++;
                rideNextTurn(t, pl);
                return;
            }
            if (t.stepFrames > rideGrabWait)
            {
                const Rope* r = ropeOf(t.chain);
                Con_Printf(
                    "%s: f %d the %s hand missed the chain at s %.1f (the lowest hold %.1f), %.1f from the body's "
                    "middle, %.1f over its feet\n",
                    rideTestName,
                    t.total,
                    rideHandName(t.hand),
                    t.targetS,
                    r ? r->rider.sLow : -1.f,
                    glm::distance(t.target, vecOf(pl->v.origin)),
                    t.target.z - pl->v.origin[2] - pl->v.mins[2]);
                rideSetGrip(t.hand, false);
                if (holding)
                {
                    rideNextTurn(t, pl);
                }
                else
                {
                    t.missed++;
                    rideStartPlace(t);
                }
            }
            return;
        }
        case RideStep::Drop:
        {
            if (t.dropFor < 0)
            {
                const Rope* r    = ropeOf(t.chain);
                const float h    = r && r->lastStep > 0.f ? r->lastStep : 1.f / 72.f;
                const float fast = r ? glm::length(r->rider.bob - r->rider.bobPrev) / h : 0.f;
                if (fast > rideDropSlow && t.stepFrames < rideDropWait)
                {
                    return;
                }
                rideSetGrip(0, false);
                rideSetGrip(1, false);
                // (past the climb's regrab delay: no hold is taken before it)
                t.dropFor    = static_cast<int>(za::ceil(climb::regrabDelay * 72.f)) + rideRandInt(t, 1, 8);
                t.stepFrames = 0;
                return;
            }
            if (t.stepFrames < t.dropFor)
            {
                return;
            }
            // taken again as it swings (rideCatch: the hand on the chain's nearest point, the grip pressed in reach)
            t.hand       = rideRandInt(t, 0, 1);
            t.step       = RideStep::Grab;
            t.stepFrames = 0;
            t.afterDrop  = true;
            t.catchGrip  = -1;
            t.catchTries++;
            t.catchNear    = 1e9f;
            t.catchPresses = 0;
            return;
        }
        case RideStep::Ride:
        {
            if (!holding)
            {
                rideStartPlace(t); // (let go: both hands off)
                return;
            }
            if (t.turn == RideTurn::Pump && t.stepFrames % t.pumpEvery == 0)
            {
                t.pumpWay = -t.pumpWay;
                sendNow(va("vr_mock_stick off 0 %.0f\n", t.pumpWay));
            }
            if (t.turn == RideTurn::Pull)
            {
                const float dt = za::max(static_cast<float>(host_frametime), 1e-4f);
                for (int h = 0; h < 2; h++)
                {
                    glm::vec3 at{0.f}, out{0.f};
                    if (climb::serverHold(pl, h, at, out))
                    {
                        // (the hand moved from its hold: down pulls him up, up lets him down)
                        sendNow(
                            va("vr_mock_hand_to %s %.1f %.1f %.1f\n", rideHandName(h), at.x, at.y, at.z - t.pullSpeed * dt));
                    }
                }
            }
            if (--t.turnLeft <= 0)
            {
                sendNow("vr_mock_stick off 0 0\n");
                t.stepFrames = 0;
                rideNextTurn(t, pl);
            }
            return;
        }
        case RideStep::Off:
        case RideStep::Load: // (handled above)
            break;
    }
}

void rideTest_f()
{
    rideTest        = RideTest{};
    rideTest.seed   = Cmd_Argc() >= 2 ? static_cast<za::U32>(za::max(1, Q_atoi(Cmd_Argv(1)))) : 1u;
    rideTest.rng    = rideTest.seed * 2654435761u + 1u;
    const int sec   = Cmd_Argc() >= 3 ? za::clamp(Q_atoi(Cmd_Argv(2)), 5, 600) : 90;
    rideTest.length = sec * 72; // (vr_fixed_frames' 72 a second)
    rideSlackKept   = false;
    for (int i = 1; i < Cmd_Argc(); i++)
    {
        rideSlackKept = rideSlackKept || !q_strcasecmp(Cmd_Argv(i), "off");
    }
    // (stamina off for the run: 60 s hanging over the shaft and the lava drains it and his hands let go, so placings
    // and catches took no hold and the checks measured stamina, not the chain; ropecut4)
    q_strlcpy(rideTest.staminaWas, Cvar_VariableString("vr_climb_stamina"), sizeof(rideTest.staminaWas));
    Cvar_Set("vr_climb_stamina", "0");
    // (chaincap) the over-the-top cap traced; `captrace` prints each step in its band
    capTrace    = CapTrace{};
    capTrace.on = true;
    for (int i = 1; i < Cmd_Argc(); i++)
    {
        capTrace.print = capTrace.print || !q_strcasecmp(Cmd_Argv(i), "captrace");
    }
    // (ridedrop) every run starts from vrropesdemo loaded afresh (its server stream seeded): the chains' swing grows
    // apart chaotically, so seed 1 started after `wait10` failed a catch (6/1) where after `wait30` it passed (7/0),
    // and from the Debug menu it depended on how long he had played there.
    rideTest.worldAt = hopTest.worlds;
    srvrandom::seedNextMap(rideMapSeed);
    Cbuf_InsertText("map vrropesdemo\n");
    rideTest.step = RideStep::Load;
}
