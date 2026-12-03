// vr_climbrope_cut.inc -- included by vr_climbrope.cpp, at the end of its first anonymous namespace.
// (ropecut, his VR notes 2026-12-03 01:07-01:09) A rope cut where a blade met it (touchRope's cutAsks, vr_rope_cut): the
// part above the cut stays the rope it was (its entity, shorter, hung from its top); the part past it becomes a rope of
// its own: hung from the old rope's far end if that was held (a strung rope: it swings down from there), else loose
// (falls, carried by a hand that grips it). Both are `cut`: climbable only where they hang (cutClimbable). A climber's
// holds past the cut go with that part (climb::ropeSplit): on a hung part he swings with it (cut a strung rope behind
// you: a Tarzan swing), from a loose one his hand carries it as it falls. A rip and a puff of fibres where it parts.
// A saved game keeps each part as it hangs (its entity's rope_length, its origin; a loose one's rope_pinned -1).

constexpr int cutParticleColor = 20; // Quake's palette: the brown ramp (the rope's fibres)
constexpr int cutParticleCount = 24;
int           cutsDone         = 0; // seat-shared: the server's cuts since the map loaded (vr_rope_cut_test)

// Rope entity `e`'s fields set as rope `r` lies now (a saved game makes it again from them: hung from the entity's
// origin as long as it is, or loose).
void cutFields(edict_t* e, const Rope& r)
{
    const progs::FieldOffsets& f   = progs::fields();
    const auto                 set = [e](int ofs, float v)
    {
        if (ofs >= 0)
        {
            progs::fieldFloat(e, ofs) = v;
        }
    };
    set(f.rope_length, r.params.length);
    set(f.rope_thickness, r.params.thickness);
    set(f.rope_segments, static_cast<float>(r.params.pieces));
    set(f.rope_mass, r.params.mass);
    set(f.rope_stiffness, r.params.stiffness);
    set(f.rope_damping, r.params.damping);
    set(f.rope_pinned, r.loose ? -1.f : 0.f);
    set(f.rope_slack, 0.f);
    if (f.rope_end >= 0)
    {
        float* v = progs::fieldPtr(e, f.rope_end);
        v[0] = v[1] = v[2] = 0.f;
    }
    e->v.target = 0;
    for (int k = 0; k < 3; k++)
    {
        e->v.origin[k] = r.p.empty() ? e->v.origin[k] : r.p[0][k];
    }
    SV_LinkEdict(e, false);
}

// The point of `r` nearest `s` units along it from its first.
[[nodiscard]] int pointNearArc(const Rope& r, float s)
{
    float arc = 0.f;
    for (za::SizeT i = 0; i + 1 < r.p.size(); i++)
    {
        if (arc + r.rest[i] * 0.5f >= s)
        {
            return static_cast<int>(i);
        }
        arc += r.rest[i];
    }
    return static_cast<int>(r.p.size()) - 1;
}

// climb::ropeSplit's let-go of a hold on a loose part (`context`: its entity number): that hand carries it.
void cutReleased(int client, int hand, float s, void* context)
{
    Rope* r = ropeOf(*static_cast<const int*>(context));
    if (r && r->carryClient < 0)
    {
        r->carryClient = client;
        r->carryHand   = hand;
        r->carryPoint  = pointNearArc(*r, s);
    }
}

// Whether piece `j` of cut rope `r` can be climbed (his 01:08: "to be climbable, it always needs to be attached to
// something at at least one of the ends ... depending on its angle"): held (not loose), and hanging: within
// vr_rope_cut_climb_angle of upright, under its top. A rope never cut: as ever.
[[nodiscard]] bool cutClimbable(const Rope& r, za::SizeT j)
{
    if (r.loose || r.carryClient >= 0)
    {
        return false;
    }
    if (!r.cut)
    {
        return true;
    }
    const glm::vec3 ab   = r.p[j + 1] - r.p[j];
    const float     len  = glm::length(ab);
    const float     most = za::clamp(vr_rope_cut_climb_angle.value, 0.f, 90.f);
    return len > 1e-3f && za::fabs(ab.z) >= za::cos(glm::radians(most)) * len - 1e-4f && r.p[j].z < r.top.z;
}

// Cut `c`: rope c.rope parted at its piece c.piece, c.t along it. False: not cut (too near an end, no entity left).
bool cutRope(const CutAsk& c)
{
    Rope* rp = ropeOf(c.rope);
    if (!rp || rp->p.size() < 2 || c.piece < 0 || static_cast<za::SizeT>(c.piece) + 1 >= rp->p.size())
    {
        return false;
    }
    const za::SizeT n = rp->p.size(), j = static_cast<za::SizeT>(c.piece);
    const float     t    = za::clamp(c.t, 0.05f, 0.95f);
    float           sCut = 0.f, total = 0.f;
    for (za::SizeT k = 0; k + 1 < n; k++)
    {
        sCut += k < j ? rp->rest[k] : 0.f;
        total += rp->rest[k];
    }
    sCut += rp->rest[j] * t;
    if (sCut < cutEndLeast || total - sCut < cutEndLeast)
    {
        return false;
    }
    const bool      anchored = !rp->loose && rp->params.pinned; // (its far end held: the part hangs from there)
    const glm::vec3 at = glm::mix(rp->p[j], rp->p[j + 1], t), atPrev = glm::mix(rp->prev[j], rp->prev[j + 1], t);

    // The part past the cut: from the cut to the far end (turned round when it hangs from that end).
    Rope part;
    part.params        = rp->params;
    part.params.pinned = false;
    part.params.length = total - sCut;
    part.params.pieces = static_cast<int>(n - 1 - j);
    part.params.mass   = rp->params.mass * (total - sCut) / total;
    part.cut           = true;
    part.loose         = !anchored;
    part.p.pushBack(at);
    part.prev.pushBack(atPrev);
    part.rest.pushBack(rp->rest[j] * (1.f - t));
    for (za::SizeT k = j + 1; k < n; k++)
    {
        part.p.pushBack(rp->p[k]);
        part.prev.pushBack(rp->prev[k]);
        if (k + 1 < n)
        {
            part.rest.pushBack(rp->rest[k]);
        }
    }
    const za::SizeT m = part.p.size();
    if (anchored)
    {
        for (za::SizeT k = 0; k < m / 2; k++)
        {
            za::genericSwap(part.p[k], part.p[m - 1 - k]);
            za::genericSwap(part.prev[k], part.prev[m - 1 - k]);
        }
        for (za::SizeT k = 0; k < (m - 1) / 2; k++)
        {
            za::genericSwap(part.rest[k], part.rest[m - 2 - k]);
        }
    }
    part.pinned.resize(m);
    part.kick.resize(m);
    for (za::SizeT k = 0; k < m; k++)
    {
        part.pinned[k] = anchored && k == 0 ? 1 : 0;
        part.kick[k]   = glm::vec3{0.f};
    }
    part.from   = part.p;
    part.top    = part.p[0];
    part.bottom = part.p[m - 1];
    part.sentAt = -1e9;
    if (rp->carryClient >= 0 && static_cast<za::SizeT>(rp->carryPoint) > j)
    {
        const int k      = rp->carryPoint - static_cast<int>(j); // (its index in the part, from the cut)
        part.carryClient = rp->carryClient;
        part.carryHand   = rp->carryHand;
        part.carryPoint  = anchored ? static_cast<int>(m) - 1 - k : k;
        rp->carryClient  = -1;
    }
    edict_t* e = box3d::spawnClass("vr_rope", part.top, glm::vec3{0.f});
    if (!e)
    {
        return false;
    }
    const int num = NUM_FOR_EDICT(e);
    part.self     = num;
    rp            = ropeOf(c.rope); // (spawning may have made ropes: found again)
    if (!rp)
    {
        return false;
    }

    // The rope cut: the part above the cut, from its top as before.
    Rope& r = *rp;
    r.p.resize(j + 2);
    r.prev.resize(j + 2);
    r.p[j + 1]    = at;
    r.prev[j + 1] = atPrev;
    r.rest.resize(j + 1);
    r.rest[j] *= t;
    r.pinned.resize(j + 2);
    r.kick.resize(j + 2);
    for (za::SizeT k = 0; k < j + 2; k++)
    {
        r.pinned[k] = k == 0 && !r.loose ? 1 : 0;
    }
    r.from = r.p;
    r.sent.clear();
    r.params.pinned = false;
    r.params.length = sCut;
    r.params.pieces = static_cast<int>(j + 1);
    r.params.mass   = r.params.mass * sCut / total;
    r.cut           = true;
    r.monkey        = false;
    r.bottom        = at;
    r.asleep        = false;
    r.stillFor      = 0.f;
    if (r.rider.client >= 0 && r.rider.sLow > sCut)
    {
        r.rider = Rider{}; // (his holds past the cut go with the part: his swing starts afresh there)
    }
    if (r.carryClient >= 0 && r.carryPoint > static_cast<int>(j + 1))
    {
        r.carryClient = -1;
    }
    cutFields(EDICT_NUM(c.rope), r);
    ropes[num] = static_cast<Rope&&>(part);
    Rope& made = ropes[num];
    cutFields(e, made);

    int partNum = num;
    climb::ropeSplit(c.rope, sCut, num, made.params.length, anchored, !anchored, cutReleased, &partNum);
    physsound::ropeCut(c.rope, at);
    float           org[3] = {at.x, at.y, at.z};
    const glm::vec3 way    = glm::length(c.vel) > 1.f ? glm::normalize(c.vel) * 4.f : glm::vec3{0.f};
    float           dir[3] = {way.x, way.y, way.z};
    SV_StartParticle(org, dir, cutParticleColor, cutParticleCount);
    cutsDone++;
    if (vr_rope_debug.value > 0.f)
    {
        Con_Printf("ropecut: rope %d cut %.0f along (of %.0f) by %d's %s hand: part %d, %.0f long, %s\n",
                   c.rope,
                   sCut,
                   total,
                   c.player,
                   c.hand ? "main" : "off",
                   num,
                   made.params.length,
                   anchored ? "hung from the far end" : "loose");
    }
    return true;
}

// The frame's cuts (touchRope's asks), after every rope was stepped.
void cutRopes()
{
    for (za::SizeT i = 0; i < touchScratch.cuts.size(); i++)
    {
        (void)cutRope(touchScratch.cuts[i]);
    }
    touchScratch.cuts.clear();
}

// A grip pressed this frame by a free hand within reach of a loose rope's point: that hand carries it.
void takeLoose()
{
    for (int c = 0; c < svs.maxclients && c < MAX_SCOREBOARD; c++)
    {
        edict_t*      pl   = svs.clients[c].active ? svs.clients[c].edict : nullptr;
        const VrMove* move = pl && pl->v.health > 0.f ? server::clientMove(pl) : nullptr;
        for (int h = 0; h < 2; h++)
        {
            const bool pressed = move && (move->vrBits0 & carryGrabBit[h]);
            const bool was     = carryGripWas[c][h];
            carryGripWas[c][h] = pressed;
            const int ofs      = progs::handFields(h).pos;
            if (!pressed || was || ofs < 0 || !climb::handFree(pl, h))
            {
                continue;
            }
            const glm::vec3 hand      = progs::fieldVec(pl, ofs);
            Rope*           best      = nullptr;
            int             bestPoint = 0;
            float           bestDist  = 1e9f;
            for (auto& kv : ropes)
            {
                Rope& r = kv.second;
                if (!r.loose || r.carryClient >= 0)
                {
                    continue;
                }
                for (za::SizeT k = 0; k < r.p.size(); k++)
                {
                    const float d = glm::distance(hand, r.p[k]) - r.params.thickness * 0.5f;
                    if (d < bestDist && d <= carryReach)
                    {
                        best      = &r;
                        bestPoint = static_cast<int>(k);
                        bestDist  = d;
                    }
                }
            }
            if (best)
            {
                best->carryClient = c;
                best->carryHand   = h;
                best->carryPoint  = bestPoint;
                best->asleep      = false;
                best->stillFor    = 0.f;
            }
        }
    }
}

// ---------------------------------------------------------------------------------------------------------------------
// vr_rope_cut_test (ropepush, ropecut; vrropes, VR or flat): made-up blades swept through made ropes (testTouchers, as
// Box3D's held weapons are given), counted frames each: a thin blade at 600 units/s pushes a hanging rope ahead of it
// (faster than the rope is thick: caught by the sweep) and doesn't cut it (no player's); a gun swept as fast pushes it
// and doesn't cut it (blunt); the axe at 100 units/s pushes it and doesn't cut it (too slow); at 600 it cuts it where
// its head meets it: the part below falls loose (not climbable), the rope above hangs on (climbable). A rope strung
// level, cut near its start: the part past the cut hangs from the far end and swings down (climbable once it hangs);
// one strung just over the floor, cut: the part lying on the floor is not climbable.
struct CutTest
{
    int                   stage{0}; // 0 off
    int                   frames{0};
    testkit::Tally        tally;
    int                   rope{0};
    int                   cutsAt{0};
    glm::vec3             spot{0.f};
    float                 z0{0.f}, lowest{0.f};
    za::Vector<glm::vec3> was;
};
CutTest               cutTest; // seat-shared: a test's state
constexpr const char* cutTestName   = "vr_rope_cut_test";
constexpr glm::vec3   cutTestSpot   = {-620.f, 180.f, 0.f}; // (vrropes: the west wall's open floor, north of the ledge)
constexpr glm::vec3   cutStrungA    = {-700.f, 260.f, 300.f}; // a level rope strung over it
constexpr glm::vec3   cutStrungB    = {-470.f, 260.f, 300.f};
constexpr glm::vec3   cutLowA       = {-700.f, 330.f, 30.f}; // and one just over the floor
constexpr glm::vec3   cutLowB       = {-470.f, 330.f, 30.f};
constexpr int         cutSettle     = 72;  // frames a made rope settles
constexpr int         cutSweep      = 12;  // frames a sweep lasts (600 units/s: 100 units, past the rope)
constexpr int         cutSlowSweep  = 60;  // ... at 100 units/s
constexpr int         cutSwingWatch = 144; // frames the cut strung rope's swing is watched
constexpr int         cutHangWait   = 432; // frames it then hangs still (its damping) before it is climbed

void cutTestEnd(CutTest& t)
{
    testTouchers.list.clear();
    testTouchers.points.clear();
    t.tally.verdict(cutTestName);
    t.stage = 0;
}

// This frame's blade, swept `speed` units/s along +x across the rope at `spot` (height `z`), `f` frames into the sweep,
// `from` units before it at the start: its line across the rope (along y, the rope 75% of the way from its grip), as
// the player's main hand's (handpos, muzzlepos) holding `model` (null: no player's).
void cutTestBlade(const glm::vec3& spot, float z, float speed, int f, float from, const char* model)
{
    testTouchers.list.clear();
    testTouchers.points.clear();
    const float     x    = spot.x - from + speed * static_cast<float>(f) / 72.f;
    const glm::vec3 grip = {x, spot.y - 30.f, z}, tip = {x, spot.y + 10.f, z};
    testTouchers.points.pushBack(grip);
    testTouchers.points.pushBack(tip);
    box3d::RopeToucher b;
    b.first     = 0;
    b.count     = 2;
    b.radius    = 1.f;
    b.linear    = glm::vec3{speed, 0.f, 0.f};
    b.origin    = grip;
    edict_t* pl = firstPlayer();
    if (model && pl)
    {
        b.player                    = NUM_FOR_EDICT(pl);
        b.hand                      = 1;
        b.weapon                    = true;
        b.model                     = Mod_ForName(model, false);
        const progs::HandFields& hf = progs::handFields(1);
        if (hf.pos >= 0 && hf.muzzle >= 0)
        {
            float* p = progs::fieldPtr(pl, hf.pos);
            float* m = progs::fieldPtr(pl, hf.muzzle);
            for (int k = 0; k < 3; k++)
            {
                p[k] = grip[k];
                m[k] = tip[k];
            }
        }
    }
    testTouchers.list.pushBack(b);
}

[[nodiscard]] float cutTestPushed(const CutTest& t)
{
    const Rope* r    = ropeOf(t.rope);
    float       most = 0.f;
    for (za::SizeT i = 0; r && i < r->p.size() && i < t.was.size(); i++)
    {
        most = za::max(most, r->p[i].x - t.was[i].x);
    }
    return most;
}

void cutTestFrame()
{
    CutTest& t = cutTest;
    t.frames++;
    edict_t* player = firstPlayer();
    if (!player)
    {
        return;
    }
    const auto next = [&](int stage)
    {
        t.stage  = stage;
        t.frames = 0;
    };
    const auto hang = [&]()
    {
        edict_t* e = box3d::spawnClass("vr_rope", t.spot, glm::vec3{0.f});
        if (e)
        {
            placeWith(e, t.spot, 320.f, 1.5f, 0, 0.f, 1.f, 0.5f, false);
        }
        t.rope = e ? NUM_FOR_EDICT(e) : 0;
    };
    const auto keep = [&]()
    {
        const Rope* r = ropeOf(t.rope);
        t.was         = r ? r->p : za::Vector<glm::vec3>{};
        t.cutsAt      = cutsDone;
        t.lowest      = r && !r->p.empty() ? r->p[r->p.size() / 2].z : 0.f; // (the sweeps' height: its middle)
    };
    const float midZ = t.lowest;
    switch (t.stage)
    {
        case 1: // a hanging rope made
            t.spot = cutTestSpot;
            hang();
            next(t.rope ? 2 : 99);
            break;
        case 2: // settled: a thin blade (no player's) swept through it at 600
            if (t.frames == cutSettle)
            {
                keep();
            }
            if (t.frames > cutSettle)
            {
                cutTestBlade(t.spot, midZ, 600.f, t.frames - cutSettle, 40.f, nullptr);
            }
            if (t.frames == cutSettle + cutSweep)
            {
                testTouchers.list.clear();
                t.tally.check(cutTestPushed(t) > 8.f,
                              cutTestName,
                              va("a fast thin blade pushed the rope %.1f ahead (more than 8)", cutTestPushed(t)));
                t.tally.check(cutsDone == t.cutsAt, cutTestName, "no player's blade cut it");
                next(3);
            }
            break;
        case 3: // a gun swept as fast: pushed, not cut
            if (t.frames == cutSettle)
            {
                keep();
            }
            if (t.frames > cutSettle)
            {
                cutTestBlade(t.spot, midZ, 600.f, t.frames - cutSettle, 40.f, "progs/v_shot.mdl");
            }
            if (t.frames == cutSettle + cutSweep)
            {
                testTouchers.list.clear();
                t.tally.check(cutTestPushed(t) > 8.f,
                              cutTestName,
                              va("the gun pushed the rope %.1f ahead", cutTestPushed(t)));
                t.tally.check(cutsDone == t.cutsAt, cutTestName, "a gun (blunt) didn't cut it");
                next(4);
            }
            break;
        case 4: // the axe at 100: pushed, not cut
            if (t.frames == cutSettle)
            {
                keep();
            }
            if (t.frames > cutSettle)
            {
                cutTestBlade(t.spot, midZ, 100.f, t.frames - cutSettle, 20.f, "progs/v_axe.mdl");
            }
            if (t.frames == cutSettle + cutSlowSweep)
            {
                testTouchers.list.clear();
                t.tally.check(cutTestPushed(t) > 4.f,
                              cutTestName,
                              va("a slow axe pushed the rope %.1f ahead", cutTestPushed(t)));
                t.tally.check(cutsDone == t.cutsAt, cutTestName, "a slow axe didn't cut it");
                next(5);
            }
            break;
        case 5: // the axe at 600: cut
            if (t.frames == cutSettle)
            {
                keep();
            }
            if (t.frames > cutSettle && cutsDone == t.cutsAt)
            {
                cutTestBlade(t.spot, midZ, 600.f, t.frames - cutSettle, 40.f, "progs/v_axe.mdl");
            }
            if (t.frames == cutSettle + cutSweep)
            {
                testTouchers.list.clear();
                const Rope* r = ropeOf(t.rope);
                t.tally.check(cutsDone == t.cutsAt + 1, cutTestName, "a fast axe cut the rope");
                t.tally.check(r && r->params.length > 120.f && r->params.length < 200.f,
                              cutTestName,
                              va("the rope cut where the axe met it (%.0f of 320 left)", r ? r->params.length : 0.f));
                next(6);
            }
            break;
        case 6: // the loose part fell; it isn't climbed, the rope above is
        {
            Rope* loose = nullptr;
            for (auto& kv : ropes)
            {
                loose = kv.second.loose && kv.first > t.rope ? &kv.second : loose;
            }
            if (t.frames == 1)
            {
                t.z0 = loose ? loose->p[0].z : 0.f;
            }
            if (t.frames == cutSettle)
            {
                t.tally.check(loose && t.z0 - loose->p[0].z > 60.f,
                              cutTestName,
                              va("the cut part fell loose (%.0f down)", loose ? t.z0 - loose->p[0].z : 0.f));
                climbrope::Grab g;
                t.tally.check(!loose || !climbrope::findGrab(loose->p[loose->p.size() / 2], 6.f, g, loose->self),
                              cutTestName,
                              "the loose part can't be climbed");
                const Rope* r = ropeOf(t.rope);
                t.tally.check(r && climbrope::findGrab(r->p[r->p.size() / 2], 6.f, g, t.rope),
                              cutTestName,
                              "the rope still hung can be climbed");
                // A rope strung level, cut near its start.
                edict_t* e = box3d::spawnClass("vr_rope", cutStrungA, glm::vec3{0.f});
                if (e)
                {
                    stringBetween(e, cutStrungA, cutStrungB, 0.02f);
                }
                t.rope = e ? NUM_FOR_EDICT(e) : 0;
                next(t.rope ? 7 : 99);
            }
            break;
        }
        case 7: // the strung rope settled, cut 20% along: the part past it hangs from the far end and swings down
            if (t.frames == cutSettle)
            {
                const Rope* r = ropeOf(t.rope);
                t.cutsAt      = cutsDone;
                const bool ok = r && r->p.size() > 4 &&
                                cutRope(
                                    CutAsk{t.rope, static_cast<int>(r->p.size() / 5), 0.5f, glm::vec3{0.f}, glm::vec3{0.f}, 0, 1});
                t.tally.check(ok, cutTestName, "the strung rope cut");
                t.rope = 0;
                for (auto& kv : ropes)
                {
                    t.rope = kv.second.cut && !kv.second.loose && glm::distance(kv.second.top, cutStrungB) < 4.f
                                 ? kv.first
                                 : t.rope;
                }
                t.tally.check(t.rope != 0, cutTestName, "its part past the cut hangs from the far end (not loose)");
                const Rope* part = ropeOf(t.rope);
                t.z0             = part ? part->p.back().z : 0.f;
                t.lowest         = t.z0;
                next(t.rope ? 8 : 99);
            }
            break;
        case 8:
        {
            const Rope* part = ropeOf(t.rope);
            t.lowest         = part ? za::min(t.lowest, part->p.back().z) : t.lowest;
            if (t.frames == cutSwingWatch)
            {
                t.tally.check(t.z0 - t.lowest > 100.f,
                              cutTestName,
                              va("the part swung down from the far end (%.0f down)", t.z0 - t.lowest));
            }
            if (t.frames == cutSwingWatch + cutHangWait)
            {
                climbrope::Grab g;
                t.tally.check(part && climbrope::findGrab(part->p[part->p.size() * 2 / 3], 6.f, g, t.rope),
                              cutTestName,
                              "the swung part, hanging, can be climbed");
                edict_t* e = box3d::spawnClass("vr_rope", cutLowA, glm::vec3{0.f});
                if (e)
                {
                    stringBetween(e, cutLowA, cutLowB, 0.02f);
                }
                t.rope = e ? NUM_FOR_EDICT(e) : 0;
                next(t.rope ? 9 : 99);
            }
            break;
        }
        case 9: // strung just over the floor, cut near its far end: the part left from its start lies on the floor
            if (t.frames == cutSettle)
            {
                const Rope* r = ropeOf(t.rope);
                const bool
                    ok = r && r->p.size() > 4 &&
                         cutRope(
                             CutAsk{t.rope, static_cast<int>(r->p.size() * 4 / 5), 0.5f, glm::vec3{0.f}, glm::vec3{0.f}, 0, 1});
                t.tally.check(ok, cutTestName, "the low rope cut");
            }
            if (t.frames == cutSettle * 3)
            {
                const Rope*     r = ropeOf(t.rope);
                climbrope::Grab g;
                t.tally.check(r && r->p.size() > 3 &&
                                  !climbrope::findGrab(r->p[r->p.size() - 2] + glm::vec3{0.f, 0.f, 2.f}, 4.f, g, t.rope),
                              cutTestName,
                              "the low rope's part lying on the floor can't be climbed");
                cutTestEnd(t);
            }
            break;
        default:
            t.tally.check(false, cutTestName, "a rope not made");
            cutTestEnd(t);
            break;
    }
    if (t.stage != 0 && t.frames > 72 * 30)
    {
        t.tally.check(false, cutTestName, "timed out");
        cutTestEnd(t);
    }
}

void cutTest_f()
{
    if (!sv.active || !progs::bindings().isVrProgs || progs::fields().rope_length < 0)
    {
        Con_Printf("%s: FAIL usage: vr_rope_cut_test in map vrropes\n", cutTestName);
        testkit::verdict(cutTestName, 0, 1);
        return;
    }
    cutTest       = CutTest{};
    cutTest.stage = 1;
}
