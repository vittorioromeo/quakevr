// vr_climbrope_slamtest.inc -- included by vr_climbrope.cpp, in its anonymous namespace (after vr_climbrope_ridetest.inc).
// ---------------------------------------------------------------------------------------------------------------------
// vr_chain_slam_test [seed] [off] [trace] (chainbunch2, his VR note vrropesdemo_2026-12-05_16-47-48: "if I grab the chain
// and then I go forward very quickly, then I will hit basically the wall in front of me. The rope will push me back with a
// very high speed ... once I get off the chain, the chain links will all be bunched up again and there is no way that I
// can fix them"; map vrropesdemo, VR: the mock headset). His take: running at ~330 units/s he jumped at the first chain,
// took it ~120 over the floor, swung ahead into the shaft's far wall and was thrown back at ~800 units/s.
// Seeded: the mock hand put on Beat 1's chain (a share of its length down, seeded), his body a step behind it running at
// it (a seeded speed, a little sideways), the grip pressed: he takes it with that speed, swings into the wall ahead and
// holds on for a seeded time, then lets go. Measured all along: each piece against its rest (the shortest,
// and the free part's shortest while held), his body's speed away from the wall after he hit it (the push-back) against
// the speed he came in with. Then slamSettle seconds let go and slamWatch watched: its pieces slamShort .. slamLong of
// their rest, not knocking (jostle under slamJostle). `off`: the chain's spacing fixes left out (bunch2Off: as origin/next was, the before
// run). `trace`: a `slam_trace:` line a frame (time, phase, his body's y and speed, the bob's speed, the shortest piece:
// scratch graphs). Times are game seconds (any vr_fixed_frames_rate). Ends on `vr_chain_slam_test: N passed, M failed`.
const char*         slamName      = "vr_chain_slam_test"; // seat-shared: which slam test runs (vr_rope_slam_test)
constexpr float     slamShort     = 0.95f;                // a settled piece's length over its rest, at least
constexpr float     slamLong      = 1.05f;                // ... at most
constexpr float     slamJostle    = 20.f;
constexpr float     slamHeldShort = 0.85f; // the free part's pieces while he holds it, at least (after the first 0.1 s)
constexpr float     slamPushMost  = 1.0f;  // his speed back off the wall over the speed he came in with, at most
constexpr float     slamSettleTime   = 5.f;  // seconds let go before the watch
constexpr float     slamSettleMost   = 12.f; // ... at most (still swinging)
constexpr float     slamStill        = 20.f; // units/s its fastest point under, at rest
constexpr float     slamWatchTime    = 1.f;
constexpr float     slamDrawnLinkLo  = 0.9f;  // (chainbunch3) settled, a drawn link's middle to the next over the pitch
constexpr float     slamDrawnLinkHi  = 1.1f;  // ... at most
constexpr float     slamDrawnShareLo = 0.93f; // ... a piece's drawn length over its drawn material, at least
constexpr float     slamDrawnShareHi = 1.07f; // ... at most
constexpr float     slamPlaceMost    = 1.f;   // seconds the placing waits for the hold
constexpr glm::vec3 slamRopeTop{1056.f, -769.f, 403.f}; // (ropebunch) vrstart's tower rope
constexpr float     slamRopeReach = 160.f;              // units from the hand a tower part is run at, at most
constexpr float     slamFindAfter = 0.3f;               // seconds after the map's start the chain is looked for

enum class SlamStep
{
    Off,
    Find,
    Place, // the body running at it, the hand on it, the grip pressed
    Hold,  // swung into the wall, held
    Settle,
};

struct SlamTest
{
    SlamStep  step{SlamStep::Off};
    za::U32   rng{1u};
    za::U32   seed{1u};
    bool      trace{false};
    int       chain{0};
    int       placeFrames{0}; // (the placing's frames: the hand put on it every 4th, the grip pressed at the 8th)
    float     time{0.f}, stepTime{0.f};
    float     share{0.75f};                                 // where along it the hand goes
    float     speed{330.f};                                 // his run at it
    float     side{0.f};                                    // ... sideways
    float     holdFor{2.5f};                                // seconds held
    float     pumpEvery{0.f}, pumpNext{0.f}, pumpWay{-1.f}; // (a pumped seed: the stick turned every pumpEvery s)
    float     watchFrom{-1.f};                              // (settling: when the watch began)
    float     fastest{0.f};
    bool      rope{false};        // (ropebunch) vr_rope_slam_test: vrstart's tower rope, not the chain
    glm::vec3 dir{0.f, 1.f, 0.f}; // the way he runs at it (level, unit)
                                  // his body's fastest while held
    glm::vec3 target{0.f};
    glm::vec3 lastOrigin{0.f};
    float     ySeen{-1e9f};               // the farthest ahead he got
    float     pushBack{0.f}, pushAt{0.f}; // his fastest back off the wall (after the farthest), and when
    float     shortest{1e9f}, heldShortest{1e9f}, settleShortest{1e9f}, settleLongest{0.f}, jostle{0.f};
    float     shortestAt{0.f};
    int       shortestPiece{-1};
    // (chainbunch3) As the client draws it while watched: its links' middles one to the next over their pitch (a chain),
    // and each piece's drawn material (the links' or braid's rest coordinate, braidNodes) over its drawn length.
    float          drawnLinkLo{1e9f}, drawnLinkHi{0.f}, drawnShareLo{1e9f}, drawnShareHi{0.f};
    int            drawnFrames{0};
    char           staminaWas[32]{};
    testkit::Tally tally;
};
SlamTest slamTest; // seat-shared: a test's state

[[nodiscard]] float slamRand(SlamTest& t, float lo, float hi)
{
    return lo + (hi - lo) * vrand::xorshift01(t.rng);
}

void slamEnd(SlamTest& t, const char* timedOut)
{
    rideSetGrip(0, false);
    rideSetGrip(1, false);
    if (timedOut)
    {
        t.tally.check(false, slamName, va("timed out: %s", timedOut));
    }
    Cvar_Set("vr_climb_stamina", t.staminaWas);
    bunch2Off = false;
    t.step    = SlamStep::Off;
    t.tally.verdict(slamName);
}

// The chain's pieces this frame: the shortest of all (and while held, of the free part under his lowest hand).
void slamMeasure(SlamTest& t, const Rope& r, bool held)
{
    float arc = 0.f;
    for (za::SizeT j = 0; j + 1 < r.p.size(); j++)
    {
        const float share = glm::distance(r.p[j], r.p[j + 1]) / za::max(r.rest[j], 1e-3f);
        arc += r.rest[j];
        if (share < t.shortest)
        {
            t.shortest      = share;
            t.shortestAt    = t.time;
            t.shortestPiece = static_cast<int>(j);
        }
        if (held && t.stepTime > 0.1f && r.rider.started && arc > r.rider.sLow + 1e-3f)
        {
            t.heldShortest = za::min(t.heldShortest, share);
        }
        if (t.step == SlamStep::Settle && t.watchFrom >= 0.f)
        {
            t.settleShortest = za::min(t.settleShortest, share);
            t.settleLongest  = za::max(t.settleLongest, share);
        }
    }
}

// (chainbunch3, his VR note 2026-12-05 18:53: "the chain links still bunch together" with every server-side test
// passing) Rope `ent` as the client draws it this frame (drawOpaque's build: shownOf, smoothInto, braidNodes,
// Cord::build): the drawn links' middles one to the next over the link pitch (a chain only) and each piece's drawn
// length over the rest coordinate the drawing gives it (its links or braid squeezed: under 1). False: not drawn.
bool slamSampleDrawn(SlamTest& t, int ent)
{
    const auto it = clientRopes.find(ent);
    if (it == clientRopes.end() || it->second.p.size() < 2 || it->second.modelled)
    {
        return false;
    }
    ClientRope&                  c = it->second;
    const za::Vector<glm::vec3>& q = shownOf(c);
    za::Vector<glm::vec3>        sm;
    za::Vector<float>            along;
    za::Vector<gfx::TubeRing>    rings;
    smoothInto(q, sm);
    braidNodes(c, q, along);
    constexpr int cuts = 4; // (smoothInto's)
    for (za::SizeT j = 0; j + 1 < q.size() && (j + 1) * cuts < along.size(); j++)
    {
        const float mat   = along[(j + 1) * cuts] - along[j * cuts];
        const float share = glm::distance(q[j], q[j + 1]) / za::max(mat, 1e-3f);
        t.drawnShareLo    = za::min(t.drawnShareLo, share);
        t.drawnShareHi    = za::max(t.drawnShareHi, share);
    }
    if (c.chain)
    {
        const coil::Style st = styleOf(c);
        coil::Cord        cord;
        cord.shape(sm.data(), sm.size(), st);
        cord.alongNodes(along.data(), along.size());
        int sides = 0;
        if (!cord.build(vecOf(r_refdef.vieworg), rings, sides))
        {
            return false;
        }
        constexpr int ringsPerLink = 9; // (wallTestSampleLinks')
        const int     nLinks       = cord.links();
        const float   pitch        = st.linkLength * units::metresToUnits();
        if (nLinks < 2 || rings.size() != static_cast<za::SizeT>(nLinks * ringsPerLink) || pitch <= 0.f)
        {
            return false;
        }
        const auto mid = [&rings](int k)
        {
            const za::SizeT b = static_cast<za::SizeT>(k * ringsPerLink);
            return 0.5f * (glm::vec3{rings[b + 2].mid} + glm::vec3{rings[b + 5].mid});
        };
        // (the links over the rope's drawn length only: the last ones may hang past its end, extrapolated)
        float arc = 0.f;
        for (za::SizeT j = 0; j + 1 < q.size(); j++)
        {
            arc += glm::distance(q[j], q[j + 1]);
        }
        for (int k = 0; k + 1 < nLinks && (static_cast<float>(k) + 1.5f) * pitch < arc; k++)
        {
            const float gap = glm::distance(mid(k), mid(k + 1)) / pitch;
            t.drawnLinkLo   = za::min(t.drawnLinkLo, gap);
            t.drawnLinkHi   = za::max(t.drawnLinkHi, gap);
        }
    }
    t.drawnFrames++;
    return true;
}

void slamFrame()
{
    SlamTest& t  = slamTest;
    edict_t*  pl = firstPlayer();
    if (!pl)
    {
        slamEnd(t, "no player");
        return;
    }
    const float dt = za::max(static_cast<float>(host_frametime), 1e-4f);
    t.time += dt;
    t.stepTime += dt;
    pl->v.flags  = static_cast<float>(static_cast<int>(pl->v.flags) | FL_GODMODE);
    pl->v.health = za::max(pl->v.health, 100.f);
    if (t.step == SlamStep::Find)
    {
        if (t.time < slamFindAfter)
        {
            return;
        }
        for (const auto& kv : ropes)
        {
            const Rope&     r   = kv.second;
            const glm::vec3 top = t.rope ? slamRopeTop : glm::vec3{0.f, 136.f, 438.f};
            if (r.params.chain != t.rope && !r.loose && !r.params.pole && glm::distance(r.top, top) < 16.f)
            {
                t.chain = kv.first;
            }
        }
        if (!t.tally.check(t.chain > 0,
                           slamName,
                           t.rope ? "vrstart's tower rope found (top 1056 -769 403)"
                                  : "vrropesdemo's Beat 1 chain found (top 0 136 438)"))
        {
            slamEnd(t, nullptr);
            return;
        }
        const Rope* r = ropeOf(t.chain);
        t.target      = pointAtArc(*r, t.share * rideLength(*r));
        if (t.rope)
        {
            // (ropebunch: at the tower: seed 1 runs at the nearest of its legs and braces round the hand's height, the
            // others a seeded way among those within slamRopeReach)
            float     nearest = 2.f;
            glm::vec3 ways[16];
            int       hits = 0;
            for (int k = 0; k < 16; k++)
            {
                const float     a = glm::radians(22.5f * static_cast<float>(k));
                const glm::vec3 w{za::cos(a), za::sin(a), 0.f};
                const trace_t   tr = worldtrace::serverLine(t.target, t.target + w * slamRopeReach, nullptr);
                if (tr.fraction < 1.f && !tr.startsolid)
                {
                    ways[hits++] = w;
                    if (tr.fraction < nearest)
                    {
                        nearest = tr.fraction;
                        t.dir   = w;
                    }
                }
            }
            if (t.seed != 1u && hits > 0)
            {
                t.dir = ways[static_cast<int>(vrand::xorshift32(t.rng) % static_cast<za::U32>(hits))];
            }
        }
        Con_Printf(
            "%s: seed %u: chain %d, the hand %.0f%% down it (%.0f %.0f %.0f), running at it %.0f units/s (%.0f "
            "sideways, the way %.2f %.2f), held %.1f s, pumped every %.2f s (0: not)%s\n",
            slamName,
            t.seed,
            t.chain,
            t.share * 100.f,
            t.target.x,
            t.target.y,
            t.target.z,
            t.speed,
            t.side,
            t.dir.x,
            t.dir.y,
            t.holdFor,
            t.pumpEvery,
            bunch2Off ? " (fix off)" : "");
        t.step     = SlamStep::Place;
        t.stepTime = 0.f;
        return;
    }
    const Rope* r = ropeOf(t.chain);
    if (!r)
    {
        slamEnd(t, "the chain gone");
        return;
    }
    const bool      held   = climb::ropeHands(pl) > 0;
    const glm::vec3 origin = vecOf(pl->v.origin);
    const glm::vec3 vel    = (origin - t.lastOrigin) / dt;
    t.lastOrigin           = origin;
    slamMeasure(t, *r, held);
    if (t.trace)
    {
        const float h    = r->lastStep > 0.f ? r->lastStep : dt;
        const float bobV = r->rider.started ? glm::length(r->rider.bob - r->rider.bobPrev) / h : 0.f;
        float       lo = 1e9f, hi = 0.f;
        int         loAt = -1;
        for (za::SizeT j = 0; j + 1 < r->p.size(); j++)
        {
            const float share = glm::distance(r->p[j], r->p[j + 1]) / za::max(r->rest[j], 1e-3f);
            loAt              = share < lo ? static_cast<int>(j) : loAt;
            lo                = za::min(lo, share);
            hi                = za::max(hi, share);
        }
        Con_Printf("slam_trace: %.4f %d %d %.1f %.1f %.1f %.1f %.4f %.4f lo@%d sLow %.1f p %.1f %.1f %.1f speed %.1f rope %.1f jostle %.1f\n",
                   t.time,
                   static_cast<int>(t.step),
                   held ? 1 : 0,
                   glm::dot(origin, t.dir),
                   origin.z,
                   glm::dot(vel, t.dir),
                   bobV,
                   lo,
                   hi,
                   loAt,
                   r->rider.sLow,
                   loAt >= 0 ? r->p[static_cast<za::SizeT>(loAt)].x : 0.f,
                   loAt >= 0 ? r->p[static_cast<za::SizeT>(loAt)].y : 0.f,
                   loAt >= 0 ? r->p[static_cast<za::SizeT>(loAt)].z : 0.f,
                   glm::length(vel),
                   r->speed,
                   r->jostle);
    }
    switch (t.step)
    {
        case SlamStep::Place:
        {
            if (held)
            {
                // (held: no longer put back, his run carried into the swing; on once it rides)
                if (r->rider.started)
                {
                    t.step     = SlamStep::Hold;
                    t.stepTime = 0.f;
                }
                return;
            }
            if (t.stepTime > slamPlaceMost)
            {
                t.tally.check(false, slamName, "the running grab took hold");
                slamEnd(t, nullptr);
                return;
            }
            // (as vr_chain_ride_test: under the hand, a step behind it, 2 m under; running at it)
            const glm::vec3 across{t.dir.y, -t.dir.x, 0.f};
            const glm::vec3 run = t.dir * t.speed + across * t.side;
            const glm::vec3 at  = t.target - t.dir * 12.f - across * (t.side * 0.04f);
            pl->v.origin[0]     = at.x;
            pl->v.origin[1]     = at.y;
            pl->v.origin[2]     = t.target.z - 2.f * units::metresToUnits() - pl->v.mins[2];
            pl->v.velocity[0]   = run.x;
            pl->v.velocity[1]   = run.y;
            pl->v.velocity[2]   = 0.f;
            pl->v.flags         = static_cast<float>(static_cast<int>(pl->v.flags) & ~FL_ONGROUND);
            cl.viewangles[0]    = -20.f;
            cl.viewangles[1]    = glm::degrees(za::atan2(t.dir.y, t.dir.x));
            SV_LinkEdict(pl, false);
            t.lastOrigin = vecOf(pl->v.origin);
            if (++t.placeFrames % 4 == 2)
            {
                // (a frame's run short of it: the body, and the hand with it, run on that far before the grab looks)
                sendNow(va("vr_mock_hand_to main %.1f %.1f %.1f\n",
                           t.target.x - run.x * dt,
                           t.target.y - run.y * dt,
                           t.target.z));
            }
            if (t.placeFrames == 8)
            {
                rideSetGrip(1, true);
            }
            return;
        }
        case SlamStep::Hold:
        {
            // (the push-back: once past the farthest ahead he got, his speed back)
            if (glm::dot(origin, t.dir) > t.ySeen)
            {
                t.ySeen = glm::dot(origin, t.dir);
            }
            else if (-glm::dot(vel, t.dir) > t.pushBack && t.stepTime > 0.05f)
            {
                t.pushBack = -glm::dot(vel, t.dir);
                t.pushAt   = t.time;
            }
            if (t.stepTime > 0.05f)
            {
                t.fastest = za::max(t.fastest, glm::length(vel));
            }
            if (t.pumpEvery > 0.f && t.stepTime >= t.pumpNext)
            {
                // (swung back and forth hard against the wall: the stick ahead, then back)
                t.pumpWay = -t.pumpWay;
                t.pumpNext += t.pumpEvery;
                sendNow(va("vr_mock_stick off 0 %.0f\n", t.pumpWay));
            }
            if (t.stepTime >= t.holdFor || !held)
            {
                sendNow("vr_mock_stick off 0 0\n");
                Con_Printf("%s: let go after %.2f s (%s): the farthest ahead %.1f\n",
                           slamName,
                           t.stepTime,
                           held ? "on time" : "his hands off already",
                           t.ySeen);
                rideSetGrip(0, false);
                rideSetGrip(1, false);
                t.step     = SlamStep::Settle;
                t.stepTime = 0.f;
            }
            return;
        }
        case SlamStep::Settle:
        {
            // (watched once it has come to rest: slamSettleTime let go and swinging slower than slamStill, or
            // slamSettleMost at most; a swing still knocking off the wall is not a bunch)
            if (t.watchFrom < 0.f && t.stepTime >= slamSettleTime && (r->speed < slamStill || t.stepTime >= slamSettleMost))
            {
                t.watchFrom = t.stepTime;
            }
            t.jostle = t.watchFrom >= 0.f ? za::max(t.jostle, r->jostle) : t.jostle;
            if (t.watchFrom >= 0.f)
            {
                slamSampleDrawn(t, t.chain);
            }
            if (t.watchFrom < 0.f || t.stepTime < t.watchFrom + slamWatchTime)
            {
                return;
            }
            Con_Printf(
                "%s: shortest piece %.3f of its rest (piece %d at %.2f s); held, the free part's %.3f; the "
                "push-back %.0f units/s (at %.2f s), his fastest held %.0f, from %.0f coming in\n",
                slamName,
                t.shortest,
                t.shortestPiece,
                t.shortestAt,
                t.heldShortest < 1e8f ? t.heldShortest : -1.f,
                t.pushBack,
                t.pushAt,
                t.fastest,
                t.speed);
            t.tally.check(t.settleShortest >= slamShort && t.settleLongest <= slamLong && t.jostle < slamJostle,
                          slamName,
                          va("let go and settled: its pieces %.3f .. %.3f of their rest (%.2f .. %.2f), jostle %.2f "
                             "(under %.0f)",
                             t.settleShortest,
                             t.settleLongest,
                             slamShort,
                             slamLong,
                             t.jostle,
                             slamJostle));
            Con_Printf("%s: drawn: link gaps %.3f .. %.3f of the pitch, pieces' drawn share %.3f .. %.3f (%d frames)\n",
                       slamName,
                       t.drawnLinkLo < 1e8f ? t.drawnLinkLo : -1.f,
                       t.drawnLinkHi,
                       t.drawnShareLo < 1e8f ? t.drawnShareLo : -1.f,
                       t.drawnShareHi,
                       t.drawnFrames);
            const bool linksOk = t.rope || (t.drawnLinkLo >= slamDrawnLinkLo && t.drawnLinkHi <= slamDrawnLinkHi);
            t.tally.check(t.drawnFrames > 0 && linksOk && t.drawnShareLo >= slamDrawnShareLo &&
                              t.drawnShareHi <= slamDrawnShareHi,
                          slamName,
                          va("settled, as drawn: %s link gaps %.3f .. %.3f of their pitch (%.2f .. %.2f), the pieces' "
                             "drawn share of their material %.3f .. %.3f (%.2f .. %.2f)",
                             t.rope ? "(a rope: no links)" : "its",
                             t.drawnLinkLo < 1e8f ? t.drawnLinkLo : -1.f,
                             t.drawnLinkHi,
                             slamDrawnLinkLo,
                             slamDrawnLinkHi,
                             t.drawnShareLo < 1e8f ? t.drawnShareLo : -1.f,
                             t.drawnShareHi,
                             slamDrawnShareLo,
                             slamDrawnShareHi));
            t.tally.check(t.heldShortest >= slamHeldShort,
                          slamName,
                          va("held: the free part's pieces at least %.3f of their rest (%.2f)",
                             t.heldShortest < 1e8f ? t.heldShortest : -1.f,
                             slamHeldShort));
            t.tally.check(t.fastest <= slamPushMost * t.speed,
                          slamName,
                          va("held, his body no faster than he came in: the push-back off the wall %.0f units/s, "
                             "his fastest %.0f (%.0f at most)",
                             t.pushBack,
                             t.fastest,
                             slamPushMost * t.speed));
            slamEnd(t, nullptr);
            return;
        }
        case SlamStep::Find:
        case SlamStep::Off:
            break;
    }
}

void slamStart(bool rope)
{
    slamName = rope ? "vr_rope_slam_test" : "vr_chain_slam_test";
    if (!sv.active || !progs::bindings().isVrProgs || !firstPlayer() || hull::isFlat(firstPlayer()))
    {
        Con_Printf("%s: FAIL usage: %s [seed] [off] [trace] in VR (the mock headset), map %s\n",
                   slamName,
                   slamName,
                   rope ? "vrstart" : "vrropesdemo");
        testkit::verdict(slamName, 0, 1);
        return;
    }
    slamTest      = SlamTest{};
    slamTest.rope = rope;
    slamTest.seed = Cmd_Argc() >= 2 ? static_cast<za::U32>(za::max(1, Q_atoi(Cmd_Argv(1)))) : 1u;
    slamTest.rng  = slamTest.seed * 2654435761u + 7u;
    bunch2Off     = false;
    for (int i = 1; i < Cmd_Argc(); i++)
    {
        bunch2Off      = bunch2Off || !q_strcasecmp(Cmd_Argv(i), "off");
        slamTest.trace = slamTest.trace || !q_strcasecmp(Cmd_Argv(i), "trace");
    }
    // (seed 1: his take's grab: the hand ~90 over the floor (86% down it), ~380 units/s straight at it, no pumping;
    // the others: lower or higher, slower or faster, a little sideways, half of them pumped back and forth)
    const bool his     = slamTest.seed == 1u;
    slamTest.share     = his ? 0.86f : slamRand(slamTest, 0.75f, 0.9f);
    slamTest.speed     = his ? 380.f : slamRand(slamTest, 300.f, 400.f);
    slamTest.side      = his ? 0.f : slamRand(slamTest, -30.f, 30.f);
    slamTest.holdFor   = his ? 2.5f : slamRand(slamTest, 1.5f, 4.f);
    slamTest.pumpEvery = his || slamRand(slamTest, 0.f, 1.f) < 0.5f ? 0.f : slamRand(slamTest, 0.4f, 0.8f);
    for (int i = 1; i + 1 < Cmd_Argc(); i++)
    {
        if (!q_strcasecmp(Cmd_Argv(i), "speed")) // (`speed <units/s>`: the run at it, the seed's replaced)
        {
            slamTest.speed = za::clamp(static_cast<float>(Q_atof(Cmd_Argv(i + 1))), 0.f, 600.f);
        }
        if (!q_strcasecmp(Cmd_Argv(i), "hold")) // (`hold <s>`: held that long; `pump <s>`: pumped every that often)
        {
            slamTest.holdFor = za::clamp(static_cast<float>(Q_atof(Cmd_Argv(i + 1))), 0.5f, 60.f);
        }
        if (!q_strcasecmp(Cmd_Argv(i), "pump"))
        {
            slamTest.pumpEvery = za::clamp(static_cast<float>(Q_atof(Cmd_Argv(i + 1))), 0.f, 5.f);
        }
        if (!q_strcasecmp(Cmd_Argv(i), "share")) // (`share <0..1>`: how far down it the hand goes)
        {
            slamTest.share = za::clamp(static_cast<float>(Q_atof(Cmd_Argv(i + 1))), 0.3f, 0.95f);
        }
    }
    q_strlcpy(slamTest.staminaWas, Cvar_VariableString("vr_climb_stamina"), sizeof(slamTest.staminaWas));
    Cvar_Set("vr_climb_stamina", "0");
    slamTest.step = SlamStep::Find;
}

void slamTest_f()
{
    slamStart(false);
}

// vr_rope_slam_test [seed] [off] [trace] (ropebunch, his note 2026-12-05: "Ropes now bunch up as well... as soon as I
// grabbed the rope in vrstart and bounced off the tower"): the same run, hold and let go on vrstart's tower rope, run
// at the tower's legs and braces.
void ropeSlamTest_f()
{
    slamStart(true);
}
