// vr_toolgun_tworope.inc -- (included by vr_toolgun.cpp, in its anonymous namespace) the spawn tool's two-point tiles
// (tworope, his ask 2026-12-01: ropes and poles strung "by clicking on two points with the toolgun", "a different
// selectable tile"): Spawn > Props > Ropes' Two-Point Rope and Two-Point Pole (vr_toolgun_packs.inc). The first trigger
// marks a point on a surface (a wall, a floor, a ceiling, a door); from it a line follows the aim (a rope sagging as it
// will hang, a pole straight; red while too short); the second trigger, on another surface, strings it between the two
// (climbrope::toolgunStrung: the Rope Settings page's thickness, slack, pieces, mass, stiffness, damping, a pole's
// look), at any angle: level, slanted, upright. It is the strung rope of a map or of the hung tiles' Span (an entity
// with its top and rope_end): climbed, hung from and moved by the physgun as those, and kept by Permanent (its top and
// rope_end, vr_permanent.cpp keptFields). The toolgun's B/Y (its panel; flat-screen: its menu key), the game's menu or
// console, another tile or tool, or putting it down cancel a first point.
// Test: vr_toolgun_tworope_test (docs/vr-port/TOOLGUN.md, "Two-point ropes and poles").

constexpr float twoPointShortest = 16.f;   // units between the ends: a shorter one is refused (the first point kept)
constexpr float twoPointLongest  = 2048.f; // a rope's length at most (climbrope's make(): its slack included)
constexpr int   twoPointCurve    = 16;     // the preview's pieces (a rope's sag)

// Where the aim meets the world (a wall, a floor, a ceiling, a brush entity: a door, a func_wall, a Brush tool box):
// that point and its way out. A thing before it (a monster, a prop, a rope) is looked past: the ends go on the world.
[[nodiscard]] bool twoPointAim(const Aim& a, glm::vec3& at, glm::vec3& normal)
{
    if (!a.valid || a.normal == glm::vec3{0.f})
    {
        return false;
    }
    at     = a.end;
    normal = a.normal;
    return true;
}

[[nodiscard]] bool twoPointPole()
{
    return !ZA_STRCMP(tg().sel.classname, "vr_pole");
}

// Whether ends `a` and `b` make a rope or pole the toolgun strings (not too short, not longer than a rope can be).
[[nodiscard]] bool twoPointFits(const glm::vec3& a, const glm::vec3& b, bool pole)
{
    const float d = glm::distance(a, b);
    return d >= twoPointShortest &&
           d * (1.f + (pole ? 0.f : za::clamp(vr_rope_spawn_slack.value, 0.f, 2.f))) <= twoPointLongest;
}

// The preview from end `a` to end `b`: a pole straight, a rope sagging about as it will settle (a parabola as long as
// the rope: vr_rope_spawn_slack longer than the line); red when it doesn't fit.
void twoPointPreview(const glm::vec3& a, const glm::vec3& b, bool pole)
{
    const bool      ok = twoPointFits(a, b, pole);
    const glm::vec4 c  = !ok                                ? glm::vec4{1.f, 0.25f, 0.2f, 1.f}
                         : !pole                            ? glm::vec4{0.45f, 0.32f, 0.18f, 1.f}
                         : vr_rope_spawn_metal.value != 0.f ? glm::vec4{0.6f, 0.62f, 0.66f, 1.f}
                                                            : glm::vec4{0.55f, 0.4f, 0.24f, 1.f};
    if (pole)
    {
        lines::sceneLine(a, b, 1.5f, c, c);
        return;
    }
    const float sag  = glm::distance(a, b) * za::sqrt(3.f * za::clamp(vr_rope_spawn_slack.value, 0.f, 2.f) / 8.f);
    glm::vec3   last = a;
    for (int i = 1; i <= twoPointCurve; i++)
    {
        const float     t = static_cast<float>(i) / static_cast<float>(twoPointCurve);
        const glm::vec3 p = a + (b - a) * t - glm::vec3{0.f, 0.f, 4.f * sag * t * (1.f - t)};
        lines::sceneLine(last, p, 0.8f, c, c);
        last = p;
    }
}

// The test's (vr_toolgun_tworope_test) record of the last one strung: its entity.
struct TwoPointMade
{
    int num{0};
    int count{0};
};
// seat-shared: the server's
TwoPointMade twoPointMade;

// The second end shot: the rope or pole made from the first (tg().twoAt) to `at`, strung, kept if Permanent is lit.
void twoPointPlace(const glm::vec3& at, const glm::vec3& normal)
{
    const Selection& sel = tg().sel;
    if (sel.entry >= 0 && !toolgun::spawnableAvailable(sel.entry))
    {
        return;
    }
    const bool      pole = twoPointPole();
    const glm::vec3 a    = climbrope::strungEnd(tg().twoAt, tg().twoNormal, pole);
    const glm::vec3 b    = climbrope::strungEnd(at, normal, pole);
    if (!twoPointFits(a, b, pole))
    {
        Con_Printf("toolgun: %s %.0f units long: shoot its other end %s (the first end kept)\n",
                   sel.label,
                   glm::distance(a, b),
                   glm::distance(a, b) < twoPointShortest ? "farther from it" : "nearer to it");
        return;
    }
    const progs::ServerVm vm;
    edict_t*              e = spawnChoice(sel, a, glm::vec3{0.f});
    if (!e || e->free)
    {
        return;
    }
    climbrope::toolgunStrung(e, a, b);
    tg().twoSet      = false;
    twoPointMade.num = NUM_FOR_EDICT(e);
    twoPointMade.count++;
    if (vr_toolgun_permanent.value != 0.f) // (its top and rope_end kept from the entity: keptFields)
    {
        permanent::Spawn p;
        p.classname = sel.classname;
        p.origin    = geom::vec(e->v.origin);
        (void)permanent::record(e, p);
    }
    Con_Printf("toolgun: spawned %d %s from %.1f %.1f %.1f to %.1f %.1f %.1f\n",
               NUM_FOR_EDICT(e),
               sel.classname,
               a.x,
               a.y,
               a.z,
               b.x,
               b.y,
               b.z);
}

// The spawn tool's frame with a two-point tile chosen (no ghost): the aimed point lit, the first end and the line to
// the aim drawn, the trigger taking the first end then the second.
void twoPointFrame(bool fire)
{
    glm::vec3       at{0.f}, normal{0.f};
    const bool      aimed = twoPointAim(tg().aim, at, normal);
    const bool      pole  = twoPointPole();
    const glm::vec4 mark{0.4f, 1.f, 0.4f, 1.f};
    if (aimed)
    {
        lines::glowPoint(at, 1.2f, mark);
    }
    if (tg().twoSet)
    {
        lines::glowPoint(tg().twoAt, 1.2f, mark);
        if (aimed)
        {
            twoPointPreview(climbrope::strungEnd(tg().twoAt, tg().twoNormal, pole),
                            climbrope::strungEnd(at, normal, pole),
                            pole);
        }
    }
    if (!fire)
    {
        return;
    }
    if (!aimed)
    {
        Con_Printf("toolgun: aim at a wall, a floor or a ceiling for the %s end\n", tg().twoSet ? "other" : "first");
        return;
    }
    if (!tg().twoSet)
    {
        tg().twoSet    = true;
        tg().twoAt     = at;
        tg().twoNormal = normal;
        Con_Printf("toolgun: %s's first end at %.1f %.1f %.1f: shoot its other end (the toolgun's menu button cancels)\n",
                   tg().sel.label,
                   at.x,
                   at.y,
                   at.z);
        return;
    }
    twoPointPlace(at, normal);
}

// A first end taken is dropped when the tool, the tile or the pick changes, or the panel, the menu or the console opens.
void twoPointCancels(Tool tool)
{
    if (tg().twoSet && (tool != Tool::Spawn || !tg().sel.valid || !tg().sel.twoPoint || tg().picking ||
                        toolgun::panel::shown() || key_dest != key_game))
    {
        tg().twoSet = false;
        Con_Printf("toolgun: two-point first end cancelled\n");
    }
}

// ---------------------------------------------------------------------------------------------------------------------
// vr_toolgun_tworope_test [flat] (map vrropes; the toolgun in the main hand, Spawn; flat-screen play or the mock
// headset): the trigger pressed as a player does (the mock's trigger, or +attack in flat-screen play), the aim pointed
// at each end (the gun's ray turned to it: twoPointTestAim). Each case's tile chosen, its first end shot (taken), its
// second shot: the entity strung between the two (its top and rope_end where the ends are, out of the surfaces by
// strungEnd's standoff), made and sent to the client, a pole or not, a level rope a monkey traverse, a hold found on it
// (findGrab: hung from, climbed), recorded by Permanent. Then a first end cancelled by the panel and by another tile;
// then the map loaded again: each one back from the companion file, strung as made; then removed (out of the file too).
// Verdict: "vr_toolgun_tworope_test: N passed, M failed".

struct TwoPointCase
{
    const char* label;
    glm::vec3   a, b; // the surface points aimed at (vrropes: walls x +-768, floor z 0)
    glm::vec3   na, nb;
    bool        level;
};
constexpr TwoPointCase twoTestCases[] = {
    {"Two-Point Rope", {-768.f, -200.f, 200.f}, {768.f, -200.f, 200.f}, {1.f, 0.f, 0.f}, {-1.f, 0.f, 0.f}, true}, // wall to wall
    {"Two-Point Pole",
     {-600.f, -350.f, 0.f},
     {-768.f, -350.f, 400.f},
     {0.f, 0.f, 1.f},
     {1.f, 0.f, 0.f},
     false}, // floor to wall (23 degrees off upright: climbed)
};
constexpr int         twoTestCaseCount = static_cast<int>(sizeof(twoTestCases) / sizeof(twoTestCases[0]));
constexpr int         twoTestGiveUp    = 720; // frames a stage may wait (10 s at 72): then FAIL "timed out"
constexpr const char* twoTestName      = "vr_toolgun_tworope_test";
constexpr float twoTestWithin = 1.5f; // units an end may be off the point aimed at (the trace stops short along a grazing ray: 0.5 on the floor)

struct TwoPointTest
{
    int       stage{0};
    int       frames{0};
    bool      flat{false};
    bool      shots{false}; // `flat shots`: a screenshot of the two strung (flat-screen play: the view turned to them)
    bool      aiming{false};
    glm::vec3 aimAt{0.f};
    int       which{0};     // the case
    int       madeCount{0}; // twoPointMade.count before the second end
    int       worlds{0};    // server worlds since the test began (map loads)
    int       worldsAt{0};
    float     permanentWas{0.f};
    int       ent[twoTestCaseCount]{};
    glm::vec3 top[twoTestCaseCount]{}, end[twoTestCaseCount]{};
    testkit::Tally tally;
};
// seat-shared: a test's
TwoPointTest twoTest;

// (toolgun::reset, the server's world forgotten) A map loaded: counted for the test's reload.
void twoPointWorld()
{
    twoTest.worlds++;
}

// (updateAim) The test's aim: the gun's ray turned to its point.
void twoPointTestAim(Aim& a)
{
    if (twoTest.stage > 0 && twoTest.aiming && glm::length(twoTest.aimAt - a.from) > 1.f)
    {
        a.dir = glm::normalize(twoTest.aimAt - a.from);
    }
}

void twoTestTrigger(bool down)
{
    Cbuf_AddText(twoTest.flat ? (down ? "+attack\n" : "-attack\n")
                              : (down ? "vr_mock_button main trigger 1\n" : "vr_mock_button main trigger 0\n"));
}

void twoTestNext(int stage)
{
    twoTest.stage  = stage;
    twoTest.frames = 0;
}

void twoTestEnd()
{
    twoTest.aiming = false;
    Cvar_SetValueQuick(&vr_toolgun_permanent, twoTest.permanentWas);
    twoTest.tally.verdict(twoTestName);
    twoTest.stage = 0;
}

[[nodiscard]] bool twoTestSelect(const char* label)
{
    for (int i = 0; i < spawnableTotal; i++)
    {
        if (spawnables[i].twoPoint && !ZA_STRCMP(spawnables[i].label, label))
        {
            toolgun::selectSpawnable(i);
            return tg().sel.valid && tg().sel.twoPoint;
        }
    }
    return false;
}

[[nodiscard]] bool twoNear(const glm::vec3& p, const glm::vec3& q, float within)
{
    return glm::distance(p, q) <= within;
}

// The case's rope entity in this world: its class, its top and rope_end where the case made them (0: none).
[[nodiscard]] int twoTestFind(int k)
{
    const progs::FieldOffsets& f     = progs::fields();
    const char*                klass = !ZA_STRCMP(twoTestCases[k].label, "Two-Point Pole") ? "vr_pole" : "vr_rope";
    for (int i = svs.maxclients + 1; i < sv.qcvm.num_edicts && f.rope_end >= 0; i++)
    {
        edict_t* e = EDICT_NUM(i);
        if (!e->free && !ZA_STRCMP(PR_GetString(e->v.classname), klass) &&
            twoNear(geom::vec(e->v.origin), twoTest.top[k], 0.1f) &&
            twoNear(progs::fieldVec(e, f.rope_end), twoTest.end[k], 0.1f))
        {
            return i;
        }
    }
    return 0;
}

// The case's one just made: where its ends are, what it is, a hold on it.
void twoTestCheckMade(int k, int num)
{
    const TwoPointCase&   c = twoTestCases[k];
    TwoPointTest&         t = twoTest;
    const progs::ServerVm vm;
    edict_t*              e    = EDICT_NUM(num);
    const bool            pole = !ZA_STRCMP(PR_GetString(e->v.classname), "vr_pole");
    const glm::vec3       a = climbrope::strungEnd(c.a, c.na, pole), b = climbrope::strungEnd(c.b, c.nb, pole);
    t.top[k]                = a.z >= b.z ? a : b;
    t.end[k]                = a.z >= b.z ? b : a;
    const glm::vec3 origin  = geom::vec(e->v.origin);
    const glm::vec3 ropeEnd = progs::fieldVec(e, progs::fields().rope_end);
    const bool      ends    = twoNear(origin, t.top[k], twoTestWithin) && twoNear(ropeEnd, t.end[k], twoTestWithin);
    t.tally.check(ends,
                  twoTestName,
                  va("%s %d: ends %.1f %.1f %.1f, %.1f %.1f %.1f; wanted %.1f %.1f %.1f, %.1f %.1f %.1f",
                     c.label,
                     num,
                     origin.x,
                     origin.y,
                     origin.z,
                     ropeEnd.x,
                     ropeEnd.y,
                     ropeEnd.z,
                     t.top[k].x,
                     t.top[k].y,
                     t.top[k].z,
                     t.end[k].x,
                     t.end[k].y,
                     t.end[k].z));
    // Its ends exact from here (the reload's find), as made.
    t.top[k]        = origin;
    t.end[k]        = ropeEnd;
    const bool kind = climbrope::pole(num) == pole && climbrope::monkey(num) == c.level;
    t.tally.check(kind,
                  twoTestName,
                  va("%s %d: pole %d (wanted %d), monkey traverse %d (wanted %d)",
                     c.label,
                     num,
                     climbrope::pole(num) ? 1 : 0,
                     pole ? 1 : 0,
                     climbrope::monkey(num) ? 1 : 0,
                     c.level ? 1 : 0));
    climbrope::Grab g;
    const glm::vec3 quarter = t.top[k] + (t.end[k] - t.top[k]) * 0.25f;
    const bool      hold    = climbrope::findGrab(quarter, 96.f, g, num) && g.ent == num;
    t.tally.check(hold, twoTestName, va("%s %d: no hold found on it a quarter along", c.label, num));
    const bool kept = permanent::entryOf(num) > 0;
    t.tally.check(kept, twoTestName, va("%s %d: not kept by Permanent", c.label, num));
    if (ends && kind && hold && kept)
    {
        Con_Printf("%s: PASS %s %d strung %.1f %.1f %.1f to %.1f %.1f %.1f (%s), a hold on it, permanent entry %d\n",
                   twoTestName,
                   c.label,
                   num,
                   t.top[k].x,
                   t.top[k].y,
                   t.top[k].z,
                   t.end[k].x,
                   t.end[k].y,
                   t.end[k].z,
                   c.level ? "level: a monkey traverse"
                   : pole  ? "a slanted pole"
                           : "slanted",
                   permanent::entryOf(num));
    }
}

[[nodiscard]] bool twoTestIn()
{
    return sv.active && svs.maxclients >= 1 && svs.clients[0].active && svs.clients[0].spawned && cls.signon == SIGNONS;
}

void twoPointTestFrame()
{
    TwoPointTest& t = twoTest;
    if (t.stage <= 0)
    {
        return;
    }
    t.frames++;
    if (t.frames > twoTestGiveUp)
    {
        t.tally.check(false,
                      twoTestName,
                      va("timed out at stage %d (case %d; in the game %d, signon %d, the toolgun's hand %d, "
                         "trigger %d, first end %d)",
                         t.stage,
                         t.which,
                         twoTestIn() ? 1 : 0,
                         cls.signon,
                         toolgun::heldHand(),
                         tg().trigger ? 1 : 0,
                         tg().twoSet ? 1 : 0));
        twoTestTrigger(false);
        twoTestEnd();
        return;
    }
    const TwoPointCase& c = twoTestCases[za::min(t.which, twoTestCaseCount - 1)];
    switch (t.stage)
    {
        case 1: // in the game: the toolgun given (in the main hand; the mock's open hand keeps it)
            if (twoTestIn())
            {
                Cbuf_AddText(t.flat ? "impulse 169\n" : "vr_weapon_grip_mode 1\nimpulse 169\n");
                twoTestNext(2);
            }
            break;
        case 2: // in hand: Spawn
            if (toolgun::heldHand() >= 0)
            {
                toolgun::setTool(static_cast<int>(Tool::Spawn));
                twoTestNext(10);
            }
            break;
        case 10: // the case's tile, aimed at its first end
            if (!twoTestSelect(c.label))
            {
                t.tally.check(false, twoTestName, va("%s: no such tile", c.label));
                twoTestEnd();
                return;
            }
            t.aiming = true;
            t.aimAt  = c.a;
            twoTestNext(11);
            break;
        case 11: // (the aim turned this frame: the trigger the next)
            if (t.frames >= 2)
            {
                twoTestTrigger(true);
                twoTestNext(12);
            }
            break;
        case 12: // the first end taken
            if (tg().twoSet)
            {
                const bool at = twoNear(tg().twoAt, c.a, twoTestWithin);
                t.tally.check(at,
                              twoTestName,
                              va("%s: first end at %.1f %.1f %.1f, aimed at %.1f %.1f %.1f",
                                 c.label,
                                 tg().twoAt.x,
                                 tg().twoAt.y,
                                 tg().twoAt.z,
                                 c.a.x,
                                 c.a.y,
                                 c.a.z));
                twoTestTrigger(false);
                twoTestNext(13);
            }
            break;
        case 13: // let go: the second end aimed at
            if (!tg().trigger)
            {
                t.aimAt = c.b;
                twoTestNext(14);
            }
            break;
        case 14:
            if (t.frames >= 2)
            {
                t.madeCount = twoPointMade.count;
                twoTestTrigger(true);
                twoTestNext(15);
            }
            break;
        case 15: // made
            if (twoPointMade.count != t.madeCount)
            {
                t.ent[t.which] = twoPointMade.num;
                t.tally.check(!tg().twoSet, twoTestName, va("%s: the first end still set after it was made", c.label));
                twoTestTrigger(false);
                twoTestNext(16);
            }
            break;
        case 16: // let go, the rope made and sent to the client: checked
        {
            glm::vec3 top{0.f};
            if (!tg().trigger && climbrope::clientPoints(t.ent[t.which], top) >= 2)
            {
                twoTestCheckMade(t.which, t.ent[t.which]);
                t.which++;
                twoTestNext(t.which < twoTestCaseCount ? 10 : t.shots ? 20 : 30);
            }
            break;
        }
        case 20: // (shots) the view turned to them (west, a little down), the aim off them: a screenshot
            t.aiming             = false;
            cl.viewangles[PITCH] = 8.f;
            cl.viewangles[YAW]   = 150.f;
            cl.viewangles[ROLL]  = 0.f;
            if (t.frames >= 144) // (2 s: the rope settled into its sag)
            {
                Cbuf_AddText("screenshot\n");
                twoTestNext(21);
            }
            break;
        case 21:
            if (t.frames >= 3)
            {
                twoTestNext(30);
            }
            break;
        case 30: // cancelling: a first end taken, then the panel opened
            t.which = 0;
            (void)twoTestSelect("Two-Point Rope");
            t.aimAt = twoTestCases[0].a;
            twoTestNext(31);
            break;
        case 31:
        case 35:
            if (t.frames >= 2)
            {
                twoTestTrigger(true);
                twoTestNext(t.stage + 1);
            }
            break;
        case 32:
        case 36:
            if (tg().twoSet)
            {
                twoTestTrigger(false);
                twoTestNext(t.stage + 1);
            }
            break;
        case 33: // let go: the panel opened (its button)
            if (!tg().trigger)
            {
                toolgun::panel::toggle();
                twoTestNext(34);
            }
            break;
        case 34: // cancelled; the panel closed again; the first end taken again
            if (t.frames >= 2)
            {
                t.tally.check(!tg().twoSet, twoTestName, "the panel opened: the first end not cancelled");
                if (!tg().twoSet)
                {
                    Con_Printf("%s: PASS the panel cancels a first end\n", twoTestName);
                }
                // The panel open, the gun's screen says why the trigger places nothing (the menu closed to place).
                const bool hint = ZA_STRCMP(toolgun::screenText(), "CLOSE MENU TO PLACE") == 0;
                t.tally.check(hint, twoTestName, "the panel open: the gun's screen says to close the menu to place");
                if (hint)
                {
                    Con_Printf("%s: PASS the screen asks to close the menu\n", twoTestName);
                }
                toolgun::panel::toggle();
                twoTestNext(35);
            }
            break;
        case 37: // let go: another tile chosen
            if (!tg().trigger && t.frames >= 2)
            {
                (void)twoTestSelect("Two-Point Pole");
                t.tally.check(!tg().twoSet, twoTestName, "another tile: the first end not cancelled");
                if (!tg().twoSet)
                {
                    Con_Printf("%s: PASS another tile cancels a first end\n", twoTestName);
                }
                t.aiming   = false;
                t.worldsAt = t.worlds;
                Cbuf_AddText(va("map %s\n", sv.name));
                twoTestNext(40);
            }
            break;
        case 40: // the map loaded again: each one back from the companion file, as it was strung
            if (t.worlds > t.worldsAt && twoTestIn() && t.frames >= 2)
            {
                bool all = true;
                for (int k = 0; k < twoTestCaseCount; k++)
                {
                    glm::vec3 top{0.f};
                    const int num = twoTestFind(k);
                    all           = all && num && climbrope::clientPoints(num, top) >= 2;
                }
                if (all || t.frames >= 216)
                {
                    twoTestNext(41);
                }
            }
            break;
        case 41:
            for (int k = 0; k < twoTestCaseCount; k++)
            {
                const int  num  = twoTestFind(k);
                const bool back = num && permanent::entryOf(num) > 0;
                t.tally.check(back,
                              twoTestName,
                              va("%s: not back after the map's reload (its top %.1f %.1f %.1f)",
                                 twoTestCases[k].label,
                                 t.top[k].x,
                                 t.top[k].y,
                                 t.top[k].z));
                if (back)
                {
                    Con_Printf("%s: PASS %s back after the reload as %d (permanent entry %d)\n",
                               twoTestName,
                               twoTestCases[k].label,
                               num,
                               permanent::entryOf(num));
                    removeTarget(num, true); // (out of the companion file too)
                }
            }
            twoTestEnd();
            break;
        default:
            break;
    }
}

void twoPointTest_f()
{
    if (!sv.active || progs::fields().rope_end < 0)
    {
        Con_Printf("%s: FAIL usage: vr_toolgun_tworope_test [flat] in map vrropes, the toolgun in the main hand\n",
                   twoTestName);
        testkit::verdict(twoTestName, 0, 1);
        return;
    }
    if (ZA_STRCMP(vr_toolgun_permanent_dir.string, "permanent_test") != 0)
    {
        // (never the shipped files: the test's own folder, git-ignored; the map again so its file is that one)
        Cvar_Set("vr_toolgun_permanent_dir", "permanent_test");
        Cbuf_InsertText(va("map %s\n%s %s\n", sv.name, twoTestName, Cmd_Argc() > 1 ? Cmd_Argv(1) : ""));
        return;
    }
    const int worlds     = twoTest.worlds;
    twoTest              = TwoPointTest{};
    twoTest.worlds       = worlds;
    twoTest.flat         = Cmd_Argc() > 1 && !ZA_STRCMP(Cmd_Argv(1), "flat");
    twoTest.shots        = twoTest.flat && Cmd_Argc() > 2 && !ZA_STRCMP(Cmd_Argv(2), "shots");
    twoTest.permanentWas = vr_toolgun_permanent.value;
    Cvar_SetValueQuick(&vr_toolgun_permanent, 1.f); // (its dir the test's: the script sets vr_toolgun_permanent_dir)
    twoTest.stage = 1;
}
