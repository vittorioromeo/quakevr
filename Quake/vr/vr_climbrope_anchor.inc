// vr_climbrope_anchor.inc -- included by vr_climbrope.cpp after vr_climbrope_cut.inc, in its first anonymous namespace.
// (geomodropes, his words 2026-12-10: "Ropes/chains that lose their all their attachment points due to destruction
// should fall down and become free unclimbable ropes. Two-point ropes/chains that only lose one of their attachment
// points should still be climbable, but should naturally fall down when one of the points is destroyed.")
//
// A rope's anchors are its top (its entity's origin) and, strung between two points, its pinned bottom. Once made, while
// the destructible world is on (vr_geomod), each is surveyed: held when solid (the world as carved, its pieces, a brush
// entity) is at it or a little past its thickness from it along an axis (anchorSolid). A rope hung in the air (the
// toolgun's with no ceiling over it) is held by nothing and never let go. A carve (vr_worldcells.hpp: the cells its boxes
// and its pieces changed) looks again at the held anchors it reaches; one with no solid left lets go of its rope:
//   - its bottom: the rope hangs from its top and swings down (a cut rope: climbable where it hangs, vr_climbrope_cut.inc
//     cutClimbable); its rider rides the swing (rehangRider);
//   - its top, its bottom still held: the rope is turned round and hangs from its old bottom (its entity's origin moved
//     there; a climber's holds turned round with it: climb::ropeSplit), swinging down from there;
//   - every anchor gone (a hung rope's top, a strung rope's second): loose, as a cut-off part (falls, lies on the floor,
//     never climbed; a VR hand on it carries it).
// The server decides; the clients get the points as ever (a turned rope: parse turns its last points round too). Its
// entity keeps it for a save (cutFields: hung from its origin, or loose with its shape: saveShapes). Ropes only: a
// pole is rigid, a modelled one is its model's.

constexpr float anchorProbeOut = 8.f;  // units past its thickness's half the anchor's solid is looked for
constexpr float looseNudge     = 30.f; // units/s a rope let loose is nudged sideways at each point (letGo)
// seat-shared: the server's ropes' view of the carve's changes (its margin: an anchor's probes)
cells::Subscriber anchorCells{"ropes", cells::KindBox | cells::KindBrush, 16.f};
cells::Taken      anchorTaken;     // seat-shared: anchorFrame's scratch
int               anchorsLost = 0; // seat-shared: the server's anchors let go, ever (tests count the new ones)

[[nodiscard]] float anchorReach(const Rope& r)
{
    return r.params.thickness * 0.5f + anchorProbeOut;
}

// Anchor `end` (0 its top, 1 its bottom) of rope entity `num`.
[[nodiscard]] glm::vec3 anchorAt(const Rope& r, int num, int end)
{
    return end ? r.p.back() : vecOf(EDICT_NUM(num)->v.origin);
}

// Whether solid (the world as carved and its pieces, a brush entity) is at `at` or `reach` units from it along an axis.
[[nodiscard]] bool anchorSolid(const glm::vec3& at, float reach, edict_t* self)
{
    static constexpr glm::vec3 ways[7] = {glm::vec3{0.f, 0.f, 0.f},
                                          glm::vec3{0.f, 0.f, 1.f},
                                          glm::vec3{0.f, 0.f, -1.f},
                                          glm::vec3{1.f, 0.f, 0.f},
                                          glm::vec3{-1.f, 0.f, 0.f},
                                          glm::vec3{0.f, 1.f, 0.f},
                                          glm::vec3{0.f, -1.f, 0.f}};
    for (const glm::vec3& w : ways)
    {
        const glm::vec3 p  = at + w * reach;
        const trace_t   tr = worldtrace::serverLine(p, p, self);
        if (tr.startsolid || tr.allsolid)
        {
            return true;
        }
    }
    return false;
}

// The ropes made since the last survey: their anchors held now.
void surveyAnchors()
{
    anchorsToSurvey = false;
    for (auto& kv : ropes)
    {
        Rope& r = kv.second;
        if (r.anchorSurveyed)
        {
            continue;
        }
        r.anchorSurveyed = true;
        r.anchorHeld     = 0;
        if (r.params.pole || r.params.modelled || r.loose || r.p.size() < 2)
        {
            continue;
        }
        edict_t*    e     = EDICT_NUM(kv.first);
        const float reach = anchorReach(r);
        r.anchorHeld |= anchorSolid(anchorAt(r, kv.first, 0), reach, e) ? 1 : 0;
        r.anchorHeld |= r.params.pinned && anchorSolid(anchorAt(r, kv.first, 1), reach, e) ? 2 : 0;
    }
}

// Rope `r`'s points, pieces and ends turned round (its last point first).
void turnRound(Rope& r)
{
    const za::SizeT n    = r.p.size();
    const auto      flip = [n](za::Vector<glm::vec3>& v)
    {
        for (za::SizeT k = 0; v.size() == n && k < n / 2; k++)
        {
            za::genericSwap(v[k], v[n - 1 - k]);
        }
    };
    flip(r.p);
    flip(r.prev);
    flip(r.from);
    flip(r.kick);
    for (za::SizeT k = 0; r.rest.size() + 1 == n && k < (n - 1) / 2; k++)
    {
        za::genericSwap(r.rest[k], r.rest[n - 2 - k]);
    }
    za::genericSwap(r.face[0], r.face[1]);
    za::genericSwap(r.faceDir[0], r.faceDir[1]);
}

// Rope entity `num`'s anchors `lost` (bit 0 its top, bit 1 its bottom) let go of it.
void letGo(int num, Rope& r, za::U8 lost)
{
    const za::SizeT n = r.p.size();
    if (n < 2)
    {
        return;
    }
    const bool      topKept    = !(lost & 1); // (held still, or pinned in the air: never held by solid)
    const bool      bottomKept = r.params.pinned && !(lost & 2);
    const glm::vec3 where      = anchorAt(r, num, (lost & 1) ? 0 : 1);
    float           length     = 0.f;
    for (const float rest : r.rest)
    {
        length += rest;
    }
    r.anchorHeld    = static_cast<za::U8>(r.anchorHeld & ~lost);
    const char* how = "";
    if (topKept && bottomKept)
    {
        return;
    }
    r.params.pinned = false;
    r.monkey        = false;
    r.cut           = true; // (climbable only where it hangs: cutClimbable)
    if (topKept)
    {
        // Its bottom gone: it hangs from its top and swings down; its rider swings with it.
        r.pinned[n - 1] = 0;
        r.bottom        = r.p[n - 1];
        rehangRider(r, num, "geomodropes");
        how = "hangs from its top";
    }
    else if (bottomKept)
    {
        // Its top gone: turned round, it hangs from its old bottom (its entity's origin moved there: cutFields).
        turnRound(r);
        for (za::SizeT k = 0; k < n; k++)
        {
            r.pinned[k] = k == 0 ? 1 : 0;
        }
        r.top         = r.p[0];
        r.bottom      = r.p[n - 1];
        r.anchorHeld  = (r.anchorHeld & 2) ? 1 : 0;
        r.rider       = Rider{}; // (his holds turned round below: his swing starts afresh there)
        r.handsWas[0] = r.handsWas[1] = -1.f;
        climb::ropeSplit(num, -1e-3f, num, length, true, false, nullptr, nullptr);
        how = "hangs from its far end";
    }
    else
    {
        // Nothing holds it: loose (falls, lies where it lands, never climbed). A rope hanging straight falls straight
        // and would land as a standing column: its points nudged sideways (a zigzag, looseNudge units/s) so it folds
        // over as it lands.
        const float h = r.lastStep > 0.f ? r.lastStep : longestStep;
        for (za::SizeT k = 0; k < n; k++)
        {
            const float a = 2.4f * static_cast<float>(k);
            r.pinned[k]   = 0;
            r.prev[k]     = r.p[k] - glm::vec3{za::cos(a), za::sin(a), 0.f} * (looseNudge * h);
        }
        r.loose      = true;
        r.anchorHeld = 0;
        r.rider      = Rider{};
        int context  = num;
        climb::ropeSplit(num, -1e-3f, num, length, false, true, cutReleased, &context);
        how = "loose";
    }
    r.asleep   = false;
    r.stillFor = 0.f;
    r.sent.clear();
    r.sentAt = -1e9;
    r.restSent.clear(); // (chainbunch3: its rest lengths sent again, turned round)
    r.restSentAt = -1e9;
    cutFields(EDICT_NUM(num), r);
    physsound::ropeCut(num, where);
    anchorsLost++;
    if (vr_rope_debug.value > 0.f)
    {
        Con_Printf("geomodropes: rope %d's %s anchor (%.0f %.0f %.0f) blasted away: it %s\n",
                   num,
                   (lost & 1) ? ((lost & 2) ? "both" : "top") : "bottom",
                   where.x,
                   where.y,
                   where.z,
                   how);
    }
}

// Each server frame (serverFrame, before the ropes are stepped), with the destructible world on: the new ropes'
// anchors surveyed, then those the carve's changed cells reach looked at again.
void anchorFrame()
{
    if (!geomod::enabled())
    {
        return;
    }
    if (anchorsToSurvey)
    {
        surveyAnchors();
    }
    if (!cells::take(anchorCells, anchorTaken))
    {
        return;
    }
    int looked = 0;
    for (auto& kv : ropes)
    {
        Rope& r = kv.second;
        if (!r.anchorHeld || r.loose || r.p.size() < 2)
        {
            continue;
        }
        edict_t*        e     = EDICT_NUM(kv.first);
        const float     reach = anchorReach(r);
        const glm::vec3 grow{reach, reach, reach};
        za::U8          lost = 0;
        for (int end = 0; end < 2; end++)
        {
            const glm::vec3 at = anchorAt(r, kv.first, end);
            if (!(r.anchorHeld & (1 << end)) || !anchorTaken.meets(at - grow, at + grow))
            {
                continue;
            }
            looked++;
            lost |= anchorSolid(at, reach, e) ? 0 : static_cast<za::U8>(1 << end);
        }
        if (lost)
        {
            letGo(kv.first, r, lost);
        }
    }
    cells::noteRebuilt(anchorCells, looked);
}

// ---------------------------------------------------------------------------------------------------------------------
// vr_rope_anchor_test [nosave|ride] (geomodropes; map vrmantle, vr_geomod 1): ropes strung and hung against its walls,
// ceiling and blocks, their anchors carved away one by one (deform::carveWorld, as an explosion's crater):
//   A, strung level from the west wall to the north wall: its top's wall carved -> it hangs from the north wall
//      (turned round), climbable;
//   B, strung from the east wall down to block 5's east face: its bottom carved -> it hangs from its top, climbable;
//      then its top -> loose, not climbable, lies on the floor;
//   C, hung from the ceiling: its top carved -> loose, not climbable, lies on the floor;
//   D, hung from the ceiling elsewhere: held, untouched.
// Then (not `nosave`) saved and loaded: each as it was (A hung from the north wall, B and C loose where they lay, D
// held), none let go again. `ride` (flat-screen play): a rope strung from the ceiling slanted down to the floor, the
// player walks into it and climbs it (flat auto-climb), its floor anchor carved: he still holds it and swings with it
// towards under its top. Verdict lines "vr_rope_anchor_test: N passed, M failed" / "vr_rope_anchor_ride: ...".
struct AnchorTest
{
    int                   stage{0}; // 0 off
    int                   frames{0};
    testkit::Tally        tally;
    const char*           name{"vr_rope_anchor_test"};
    bool                  save{true};
    int                   a{0}, b{0}, c{0}, d{0}, ride{0};
    int                   lostAt{0}, worlds{0};
    glm::vec3             aTop{0.f};
    za::Vector<glm::vec3> bWas, cWas;
    float                 startX{0.f}, mostX{0.f};
};
AnchorTest anchorTest; // seat-shared: a test's state

// The strung ropes' anchors, each 2 units off its wall's face (make_vrmantle_map.py: the west wall's at x -64, the
// north wall's at y 160, the east wall's at x 1024, block 5's east face at x 896), and the carves' middles on the
// faces. (ropeanchor, 2026-12-13: A's far end and B's top were on the south wall at y -160, which vrmantle's pools
// moved to y -704: both hung in the air, held by nothing. Stage 1 now says so when the map moves a wall again.)
constexpr glm::vec3 anchorA0 = {-62.f, 100.f, 240.f}, anchorA1 = {100.f, 158.f, 240.f};
constexpr glm::vec3 anchorB0 = {1022.f, -100.f, 220.f}, anchorB1 = {898.f, 20.f, 60.f};
constexpr glm::vec3 anchorA0Wall = {-64.f, 100.f, 240.f}, anchorB0Wall = {1024.f, -100.f, 220.f};
constexpr glm::vec3 anchorB1Wall = {896.f, 20.f, 60.f};
constexpr glm::vec3 anchorRide0 = {700.f, -100.f, 318.f}, anchorRide1 = {560.f, -100.f, 2.f};
constexpr int       anchorWaitMost = 600; // frames a wait on the ropes gives up after (a failure)

void anchorTestEnd(AnchorTest& t)
{
    Cbuf_AddText("-forward\n");
    t.tally.verdict(t.name);
    t.stage = 0;
}

void anchorTestNext(AnchorTest& t, int stage)
{
    t.stage  = stage;
    t.frames = 0;
}

// A sphere of `radius` carved at `at` (as an explosion's crater, at once).
bool anchorCarve(AnchorTest& t, const glm::vec3& at, double radius, const char* what)
{
    deform::Carve s;
    s.kind   = deform::ShapeKind::Sphere;
    s.a      = glm::dvec3{at};
    s.b      = s.a;
    s.radius = radius;
    deform::WorldCarveStats st;
    const bool              ok = deform::carveWorld(s, 2, st) && st.made > 0;
    Con_Printf("geomodropes: carved %s: %d promoted, %d pieces, %d made\n", what, st.promoted, st.pieces, st.made);
    t.tally.check(ok, t.name, va("carved %s", what));
    return ok;
}

// Rope entity `num` made: strung from `a` to `b` (taut by `slack`), or (`hang`) hung from the ceiling over `a`.
int anchorRope(const glm::vec3& a, const glm::vec3& b, float slack, bool hang, float length)
{
    edict_t* e = box3d::spawnClass("vr_rope", a, glm::vec3{0.f});
    if (!e)
    {
        return 0;
    }
    if (hang)
    {
        placeWith(e, a, length, 1.5f, 0, 0.f, 1.f, 0.5f, false);
    }
    else
    {
        stringBetween(e, a, b, slack);
    }
    return NUM_FOR_EDICT(e);
}

// Whether a hand at point `k` of rope `num` (a unit off it) takes it.
[[nodiscard]] bool anchorGrabbable(int num, za::SizeT k)
{
    const Rope* r = ropeOf(num);
    if (!r || k >= r->p.size())
    {
        return false;
    }
    climbrope::Grab g;
    return climbrope::findGrab(r->p[k] + glm::vec3{1.f, 0.f, 0.f}, 6.f, g, num) && g.ent == num;
}

[[nodiscard]] int anchorPinnedCount(const Rope& r)
{
    int n = 0;
    for (const char p : r.pinned)
    {
        n += p ? 1 : 0;
    }
    return n;
}

[[nodiscard]] float anchorHighest(const Rope& r)
{
    float z = -1e9f;
    for (const glm::vec3& q : r.p)
    {
        z = za::max(z, q.z);
    }
    return z;
}

[[nodiscard]] float anchorLowest(const Rope& r)
{
    float z = 1e9f;
    for (const glm::vec3& q : r.p)
    {
        z = za::min(z, q.z);
    }
    return z;
}

// Whether rope `num` is still enough (its fastest point under `speed` units/s) or the wait is over (a failure).
[[nodiscard]] bool anchorSettled(AnchorTest& t, int num, float speed, const char* what)
{
    const Rope* r = ropeOf(num);
    if (r && r->speed < speed && t.frames > 36)
    {
        return true;
    }
    if (t.frames >= anchorWaitMost)
    {
        t.tally.check(false, t.name, va("timed out: %s", what));
        return true;
    }
    return false;
}

// The test's wait for rope `num` to lose an anchor (anchorsLost past t.lostAt): true once it did, or the wait is over.
[[nodiscard]] bool anchorLetGo(AnchorTest& t, const char* what)
{
    if (anchorsLost > t.lostAt)
    {
        t.lostAt = anchorsLost;
        return true;
    }
    if (t.frames >= 60)
    {
        t.tally.check(false, t.name, va("timed out: %s", what));
        return true;
    }
    return false;
}

void anchorTestFrame()
{
    AnchorTest& t = anchorTest;
    t.frames++;
    const Rope* a = ropeOf(t.a);
    const Rope* b = ropeOf(t.b);
    const Rope* c = ropeOf(t.c);
    const Rope* d = ropeOf(t.d);
    switch (t.stage)
    {
        case 1: // the map's walls where the ropes are strung (or the map changed under the test); the ropes made
        {
            static constexpr glm::vec3 strung[4] = {anchorA0, anchorA1, anchorB0, anchorB1};
            bool                       walls     = true;
            for (const glm::vec3& at : strung)
            {
                walls = walls && anchorSolid(at, anchorProbeOut, nullptr) && !anchorSolid(at, 0.f, nullptr);
            }
            t.tally.check(walls, t.name, "the map has a wall at each strung rope's anchor (make_vrmantle_map.py)");
            if (!walls)
            {
                anchorTestNext(t, 99);
                break;
            }
            t.a = anchorRope(anchorA0, anchorA1, 0.05f, false, 0.f);
            t.b = anchorRope(anchorB0, anchorB1, 0.05f, false, 0.f);
            t.c = anchorRope(glm::vec3{300.f, -80.f, 200.f}, glm::vec3{0.f}, 0.f, true, 150.f);
            t.d = anchorRope(glm::vec3{600.f, -80.f, 200.f}, glm::vec3{0.f}, 0.f, true, 150.f);
            t.tally.check(t.a && t.b && t.c && t.d, t.name, "the four ropes made");
            t.lostAt = anchorsLost;
            anchorTestNext(t, t.a && t.b && t.c && t.d ? 2 : 99);
            break;
        }
        case 2: // settled: their anchors held; A's top carved
            if (t.frames < 72)
            {
                break;
            }
            t.tally.check(a && b && c && d, t.name, "the four ropes are ropes");
            if (!a || !b || !c || !d)
            {
                anchorTestNext(t, 99);
                break;
            }
            Con_Printf("geomodropes: held A %d B %d C %d D %d\n", a->anchorHeld, b->anchorHeld, c->anchorHeld, d->anchorHeld);
            t.tally.check(a->anchorHeld == 3 && b->anchorHeld == 3, t.name, "the strung ropes' two anchors held");
            t.tally.check(c->anchorHeld == 1 && d->anchorHeld == 1, t.name, "the hung ropes' tops held");
            t.tally.check(anchorGrabbable(t.b, b->p.size() / 4), t.name, "B climbable before");
            anchorCarve(t, anchorA0Wall, 24.0, "A's top's wall");
            anchorTestNext(t, 3);
            break;
        case 3: // A hangs from the north wall, turned round
            if (!anchorLetGo(t, "A let go"))
            {
                break;
            }
            t.tally.check(a && !a->loose && !a->params.pinned && anchorPinnedCount(*a) == 1 && a->pinned[0],
                          t.name,
                          "A held at one end only");
            t.tally.check(a && glm::distance(vecOf(EDICT_NUM(t.a)->v.origin), anchorA1) < 4.f,
                          t.name,
                          "A hangs from its far end (the north wall)");
            t.tally.check(a && a->anchorHeld == 1, t.name, "A's far end held");
            anchorTestNext(t, 4);
            break;
        case 4: // ... swung down and still: climbable where it hangs; B's bottom carved
            if (!anchorSettled(t, t.a, 20.f, "A swung down"))
            {
                break;
            }
            if (a)
            {
                Con_Printf("geomodropes: A hangs %.0f .. %.0f\n", anchorLowest(*a), anchorHighest(*a));
                t.tally.check(anchorLowest(*a) < anchorA1.z - 120.f, t.name, "A swung down under its far end");
                t.tally.check(anchorGrabbable(t.a, a->p.size() / 3), t.name, "A climbable where it hangs");
            }
            anchorCarve(t, anchorB1Wall, 20.0, "B's bottom's block face");
            anchorTestNext(t, 5);
            break;
        case 5:
            if (!anchorLetGo(t, "B's bottom let go"))
            {
                break;
            }
            t.tally.check(b && !b->loose && !b->params.pinned && anchorPinnedCount(*b) == 1 && b->pinned[0],
                          t.name,
                          "B held at its top only");
            t.tally.check(b && glm::distance(vecOf(EDICT_NUM(t.b)->v.origin), anchorB0) < 4.f, t.name, "B hangs from its top");
            anchorTestNext(t, 6);
            break;
        case 6: // B swung down: climbable; its top carved
            if (!anchorSettled(t, t.b, 20.f, "B swung down"))
            {
                break;
            }
            t.tally.check(b && anchorGrabbable(t.b, b->p.size() / 4), t.name, "B climbable where it hangs");
            anchorCarve(t, anchorB0Wall, 24.0, "B's top's wall");
            anchorTestNext(t, 7);
            break;
        case 7:
            if (!anchorLetGo(t, "B's top let go"))
            {
                break;
            }
            t.tally.check(b && b->loose && anchorPinnedCount(*b) == 0, t.name, "B loose (nothing holds it)");
            t.tally.check(b && !anchorGrabbable(t.b, b->p.size() / 4), t.name, "B not climbable");
            anchorCarve(t, glm::vec3{300.f, -80.f, 320.f}, 24.0, "C's top's ceiling");
            anchorTestNext(t, 8);
            break;
        case 8:
            if (!anchorLetGo(t, "C let go"))
            {
                break;
            }
            t.tally.check(c && c->loose && anchorPinnedCount(*c) == 0, t.name, "C loose (its one anchor gone)");
            anchorTestNext(t, 9);
            break;
        case 9: // B and C fell and lie on the floor
            if (t.frames < 432 && !(t.frames > 144 && b && c && b->speed < 2.f && c->speed < 2.f))
            {
                break;
            }
            if (b && c && a && d)
            {
                Con_Printf("geomodropes: B lies %.0f .. %.0f, C %.0f .. %.0f\n",
                           anchorLowest(*b),
                           anchorHighest(*b),
                           anchorLowest(*c),
                           anchorHighest(*c));
                t.tally.check(anchorHighest(*b) < 40.f, t.name, "B fell and lies on the floor");
                t.tally.check(anchorHighest(*c) < 40.f, t.name, "C fell and lies on the floor");
                t.tally.check(!anchorGrabbable(t.c, c->p.size() / 2), t.name, "C not climbable");
                t.tally.check(d->anchorHeld == 1 && !d->loose && d->pinned[0], t.name, "D (not carved) still held");
                t.tally.check(a->anchorHeld == 1 && !a->loose, t.name, "A still hangs from its far end");
                t.bWas = b->p;
                t.cWas = c->p;
                t.aTop = a->p[0];
            }
            t.tally.check(anchorsLost == t.lostAt, t.name, "no other anchor let go");
            if (!t.save)
            {
                anchorTestEnd(t);
                break;
            }
            t.worlds = hopTest.worlds;
            Cbuf_AddText("save vr_rope_anchor_test\nload vr_rope_anchor_test\n");
            anchorTestNext(t, 10);
            break;
        case 10: // loaded, the ropes made again and surveyed: each as it was
            if (hopTest.worlds == t.worlds || !a || !b || !c || !d || a->p.empty())
            {
                if (t.frames > anchorWaitMost)
                {
                    t.tally.check(false, t.name, "timed out: the loaded ropes");
                    anchorTestEnd(t);
                }
                break;
            }
            if (t.frames < 30)
            {
                break;
            }
            {
                float bMost = 0.f, cMost = 0.f;
                for (za::SizeT k = 0; k < b->p.size() && k < t.bWas.size(); k++)
                {
                    bMost = za::max(bMost, glm::distance(b->p[k], t.bWas[k]));
                }
                for (za::SizeT k = 0; k < c->p.size() && k < t.cWas.size(); k++)
                {
                    cMost = za::max(cMost, glm::distance(c->p[k], t.cWas[k]));
                }
                Con_Printf("geomodropes: loaded: B within %.1f, C within %.1f of where they lay\n", bMost, cMost);
                t.tally.check(!a->loose && !a->params.pinned && glm::distance(a->p[0], t.aTop) < 2.f && a->anchorHeld == 1,
                              t.name,
                              "loaded: A hangs from its far end, held there");
                t.tally.check(b->loose && c->loose, t.name, "loaded: B and C loose");
                t.tally.check(bMost < 4.f && cMost < 4.f, t.name, "loaded: B and C lie where they lay");
                t.tally.check(!anchorGrabbable(t.b, b->p.size() / 2) && !anchorGrabbable(t.c, c->p.size() / 2),
                              t.name,
                              "loaded: B and C not climbable");
                t.tally.check(d->anchorHeld == 1, t.name, "loaded: D held");
                t.tally.check(anchorsLost == t.lostAt, t.name, "loaded: no anchor let go again");
            }
            anchorTestEnd(t);
            break;
        // `ride` (flat-screen play): the player climbs a slanted two-point rope, its floor anchor is carved.
        case 20:
        {
            edict_t* pl = firstPlayer();
            t.ride      = anchorRope(anchorRide0, anchorRide1, 0.f, false, 0.f);
            t.tally.check(t.ride && pl, t.name, "the rope made, the player there");
            if (!t.ride || !pl)
            {
                anchorTestEnd(t);
                break;
            }
            flatTestPlace(pl, glm::vec3{470.f, -100.f, -pl->v.mins[2] + 1.f}, 0.f);
            t.lostAt = anchorsLost;
            anchorTestNext(t, 21);
            break;
        }
        case 21: // settled: forward into it
            cl.viewangles[PITCH] = 0.f;
            cl.viewangles[YAW]   = 0.f;
            if (t.frames == 72)
            {
                Cbuf_AddText("+forward\n");
                anchorTestNext(t, 22);
            }
            break;
        case 22: // climbing it: forward let go
        {
            cl.viewangles[YAW] = 0.f;
            edict_t* pl        = firstPlayer();
            bool     climbing  = false;
            if (pl)
            {
                (void)climb::flatRopes(pl, climbing);
            }
            const Rope* r = ropeOf(t.ride);
            if (climbing && r && r->rider.client >= 0 && t.frames > 30)
            {
                Cbuf_AddText("-forward\n");
                anchorTestNext(t, 23);
            }
            else if (t.frames > 400)
            {
                t.tally.check(false, t.name, "timed out: climbing the rope");
                anchorTestEnd(t);
            }
            break;
        }
        case 23: // hanging on it: its floor anchor carved
            cl.viewangles[YAW] = 0.f;
            if (t.frames < 60)
            {
                break;
            }
            if (const Rope* r = ropeOf(t.ride))
            {
                t.tally.check(r->anchorHeld == 3, t.name, "its two anchors held");
            }
            if (edict_t* pl = firstPlayer())
            {
                t.startX = t.mostX = pl->v.origin[0];
            }
            anchorCarve(t, glm::vec3{anchorRide1.x, anchorRide1.y, 0.f}, 20.0, "its floor anchor");
            anchorTestNext(t, 24);
            break;
        case 24: // he swings with it towards under its top
        {
            cl.viewangles[YAW] = 0.f;
            edict_t* pl        = firstPlayer();
            bool     climbing  = false;
            if (pl)
            {
                (void)climb::flatRopes(pl, climbing);
                t.mostX = za::max(t.mostX, pl->v.origin[0]);
            }
            if (t.frames == 1)
            {
                const Rope* r = ropeOf(t.ride);
                t.tally.check(anchorsLost > t.lostAt && r && !r->params.pinned && !r->loose,
                              t.name,
                              "its floor anchor let go: it hangs from its top");
            }
            if (t.frames < 90)
            {
                break;
            }
            const Rope* r = ropeOf(t.ride);
            Con_Printf("geomodropes: ride: x %.0f -> most %.0f, climbing %d, rider %d\n",
                       t.startX,
                       t.mostX,
                       climbing ? 1 : 0,
                       r ? r->rider.client : -2);
            t.tally.check(climbing && r && r->rider.client >= 0, t.name, "he still holds it");
            t.tally.check(t.mostX - t.startX > 16.f, t.name, "he swung with it towards under its top");
            anchorTestEnd(t);
            break;
        }
        default:
            anchorTestEnd(t);
            break;
    }
}

QVR_DEBUG_CMD void anchorTest_f()
{
    const char* mode = Cmd_Argc() > 1 ? Cmd_Argv(1) : "";
    const bool  ride = !ZA_STRCMP(mode, "ride");
    anchorTest       = AnchorTest{};
    anchorTest.name  = ride ? "vr_rope_anchor_ride" : "vr_rope_anchor_test";
    anchorTest.save  = ZA_STRCMP(mode, "nosave") != 0;
    if (!sv.active || !progs::bindings().isVrProgs || progs::fields().rope_length < 0 ||
        ZA_STRCMP(sv.name, "vrmantle") || !geomod::enabled())
    {
        Con_Printf("vr_rope_anchor_test [nosave|ride]: a game you host on map vrmantle, vr_geomod 1\n");
        anchorTest.tally.check(false, anchorTest.name, "not on vrmantle with vr_geomod 1");
        anchorTest.tally.verdict(anchorTest.name);
        return;
    }
    anchorTest.stage = ride ? 20 : 1;
}
