// vr_climbrope_touchtest.inc -- included by vr_climbrope.cpp, in its anonymous namespace (after vr_climbrope_cut.inc).
// ---------------------------------------------------------------------------------------------------------------------
// vr_rope_touch_test (ropephys, his VR notes 2026-12-04; vrropes, VR): one contact model against a rope, its drawn
// surface and touchSkin, at any speed. A made-up empty hand (the open hand's box, as Box3D's reach body gives it) held
// still just off a hanging rope doesn't move it; brought in slowly it pushes it once its face is at the rope's surface
// (within the skin), and swept fast it pushes it too (no least speed). The player's body: his capsule just off the rope
// doesn't push it, a unit into it does (not his 32-unit box). The rope cut (blades always cut: no switch): its loose
// piece, swept by a box along the floor, keeps its length (within looseLengthShare's bunching) and its braid's length
// (the client's: ClientRope::pieceMost); gripped by the mock's main hand, its point sits in the middle of the drawn
// fist (the grip channel; carrySeat), measured in the hand's frame.
struct TouchTest
{
    int                   stage{0}; // 0 off
    int                   frames{0};
    testkit::Tally        tally;
    int                   rope{0}, loose{0};
    int                   mid{0}; // the rope's point the hand meets
    glm::vec3             axis{0.f};
    za::Vector<glm::vec3> was;
    float                 contact{-1.f}; // the hand's face from the rope's axis when it first moved it
    glm::vec3             start{0.f};    // the player's origin before the body's cases
    float                 length0{0.f}, rest0{0.f}, shortest{0.f}, braid0{0.f};
    int                   base{0};        // the frame the rope came to rest (rested)
    float                 handsWas{-1.f}; // vr_rope_hands before the body's cases (-1: untouched)
    bool                  shot{false};    // (ropephys2) `vr_rope_touch_test shot`: the view on the fist, a screenshot
    // (ropevr2) The carried piece walked and turned with: per phase (still, walking, smooth turn, snap turn) the most
    // its drawn carried point was off the drawn fist and the most its drawn points near the fist were off the server's
    // of the tick its hand was there (units; frames measured); vr_snap_turn before (-1: untouched).
    float                 lag[4][2]{};
    int                   lagFrames[4]{};
    float                 lagSum[4]{};   // (the points' most off, summed over the frames)
    za::Vector<glm::vec3> srvHist[2];    // the server's points a tick and two ago
    float                 matchOff[4]{}; // the most the nearest tick's carried point was off the drawn fist
    float                 snapWas{-1.f};
    // (ropehand) Per phase as lag: the most the drawn carried point was off the axis the fingers wrapped (units), the
    // most a frame moved a finger's joint curl (index to little), the thumb's curl (curl frames) and its base turn
    // (degrees), over the frames measured in a row (gripWas: the frame before's grip).
    float           gripOff[4]{}, fingerJump[4]{}, thumbCurlJump[4]{}, thumbTurnJump[4]{};
    view::DrawnGrip gripWas;
    int             gripWasFrame{-1};
    int             flips[4]{}; // the frames the piece's way through the fist turned round
    float           wayWas{0.f};
    // (ropecut) Lifted and held: the most its first pieces bent off the fist's channel (degrees) and hung under the
    // fist (units); the most the drawn curve's first step out of the fist was off the drawn channel (degrees)
    float bendMost{0.f}, dropMost{0.f}, fistOff{0.f};
    int   fistFrames{0};
    float sleepWas{-1.f}; // vr_rope_sleep before the carried stages (-1: untouched)
};
TouchTest             touchTest; // seat-shared: a test's state
constexpr const char* touchTestName = "vr_rope_touch_test";
constexpr int         touchSettle   = 144; // frames a rope settles
constexpr int         touchHold     = 36;  // frames a still toucher is watched
// (ropephys2) A carried loose piece: through the fist this near its grip channel's way (degrees), wrapped as a climbed
// rope (the climbing plays' thumb 60; the middle finger round it at least this far, degrees)
constexpr float touchChannelSlant = 15.f;
constexpr float touchThumbLeast   = 60.f;
constexpr float touchFingersLeast = 180.f;
// (ropevr2) Walked and turned with: the carried point this near the drawn fist, the piece's points this near the
// server's shape about it (units; a frame's walk is 2.8)
constexpr float touchCarryLag   = 0.5f;
constexpr float touchCarryShape = 1.f;
// (ropehand) Walked and turned with: the drawn carried point this near the axis the fingers wrap (units), a frame's
// change of a joint's curl (curl frames) and the thumb's base turn (degrees) at most this (before: 0.83 / 2.21 / 19.0
// units off walking / turning / after a snap turn, the curls up to 0.59 a frame, the thumb's 0.88, its base 3.3)
constexpr float touchGripOff   = 0.25f;
constexpr float touchCurlJump  = 0.05f;
constexpr float touchThumbJump = 0.5f;
// (ropecut) Lifted and held: its first pieces bent at least this far off the fist's channel (degrees; before: laid on
// it, 0), the drawn curve out of the fist at most this far off it (degrees)
constexpr float touchBendLeast    = 15.f;
constexpr float touchFistStraight = 12.f;
constexpr float touchSlow         = 6.f;   // units/s: the slow hand's approach (a twelfth of a unit a frame)
constexpr float touchRest         = 0.05f; // units/s: a rope this slow is at rest (rested)

void touchTestEnd(TouchTest& t)
{
    testTouchers.list.clear();
    testTouchers.points.clear();
    if (t.handsWas >= 0.f)
    {
        Cvar_SetValueQuick(&vr_rope_hands, t.handsWas);
    }
    if (t.snapWas >= 0.f)
    {
        Cbuf_AddText(va("vr_snap_turn %g\nvr_mock_stick main 0 0\nvr_mock_stick off 0 0\n", t.snapWas));
    }
    if (t.sleepWas >= 0.f)
    {
        Cvar_SetValueQuick(&vr_rope_sleep, t.sleepWas);
    }
    t.tally.verdict(touchTestName);
    t.stage    = 0;
    carryRigid = false;
}

// A made-up box toucher: its middle `c`, half sizes `half`, moving at `vel`; a player's (main) empty hand or no one's.
void touchTestBox(const glm::vec3& c, const glm::vec3& half, const glm::vec3& vel, bool hand)
{
    testTouchers.list.clear();
    testTouchers.points.clear();
    for (int k = 0; k < 8; k++)
    {
        testTouchers.points.pushBack(
            c + glm::vec3{(k & 1) ? half.x : -half.x, (k & 2) ? half.y : -half.y, (k & 4) ? half.z : -half.z});
    }
    box3d::RopeToucher b;
    b.first     = 0;
    b.count     = 8;
    b.linear    = vel;
    b.origin    = c;
    edict_t* pl = firstPlayer();
    if (hand && pl)
    {
        b.player = NUM_FOR_EDICT(pl);
        b.hand   = 1;
    }
    testTouchers.list.pushBack(b);
}

// The most any point of `r` moved from `was`.
[[nodiscard]] float touchTestMoved(const Rope* r, const za::Vector<glm::vec3>& was)
{
    float most = 0.f;
    for (za::SizeT i = 0; r && i < r->p.size() && i < was.size(); i++)
    {
        most = za::max(most, glm::distance(r->p[i], was[i]));
    }
    return most;
}

[[nodiscard]] float touchTestLength(const Rope& r, float* rest)
{
    float len = 0.f, sum = 0.f;
    for (za::SizeT j = 0; j + 1 < r.p.size(); j++)
    {
        len += glm::distance(r.p[j], r.p[j + 1]);
        sum += j < r.rest.size() ? r.rest[j] : 0.f;
    }
    if (rest)
    {
        *rest = sum;
    }
    return len;
}

// The loose piece's braid length as the client draws it (braidNodes' last place); -1: not on the client.
[[nodiscard]] float touchTestBraid(int num)
{
    auto it = clientRopes.find(num);
    if (it == clientRopes.end() || it->second.p.size() < 2)
    {
        return -1.f;
    }
    braidNodes(it->second, it->second.p, scratch.braid);
    return scratch.braid.empty() ? -1.f : scratch.braid.back();
}

void touchTestFrame()
{
    TouchTest& t = touchTest;
    t.frames++;
    edict_t* pl = firstPlayer();
    if (!pl)
    {
        return;
    }
    const auto next = [&](int stage)
    {
        t.stage  = stage;
        t.frames = 0;
        t.base   = 0;
    };
    Rope*           r      = ropeOf(t.rope);
    const float     rad    = r ? r->params.thickness * 0.5f : 0.f;
    const glm::vec3 hand   = {0.5f, 2.75f, 1.85f}; // (the open hand's box, units: thin across the push)
    const float     bodyR  = za::max(vr_box3d_player_radius.value, 1.f) * 0.01f * units::metresToUnits();
    const auto      settle = [&]()
    {
        t.was = r ? r->p : za::Vector<glm::vec3>{};
        if (r && !r->p.empty())
        {
            t.mid  = static_cast<int>(r->p.size() / 2);
            t.axis = r->p[static_cast<za::SizeT>(t.mid)];
        }
    };
    // Whether the rope came to rest (its points slower than touchRest, a half second on; then kept: settle).
    const auto rested = [&]() -> bool
    {
        if (t.base > 0)
        {
            return true;
        }
        if (r && t.frames > 36 && r->speed < touchRest)
        {
            t.base = t.frames;
            settle();
        }
        return false;
    };
    // The player's body with its capsule's axis `d` units behind the rope's axis (the rope behind him: clear of his
    // hands), at his own height, the rope's point nearest his middle.
    const auto placeBody = [&](float d)
    {
        glm::vec3 f, rr, u;
        hands::angleVectors(glm::vec3{0.f, pl->v.v_angle[1], 0.f}, f, rr, u);
        const glm::vec3 at = t.axis + f * d;
        pl->v.origin[0]    = at.x;
        pl->v.origin[1]    = at.y;
        pl->v.origin[2]    = t.start.z;
        pl->v.velocity[0] = pl->v.velocity[1] = pl->v.velocity[2] = 0.f;
        SV_LinkEdict(pl, false);
    };
    switch (t.stage)
    {
        case 1: // a hanging rope made, once he stands
        {
            // (ropetouchreg: run straight after `map`, he spawned in the air and t.start was 0.8 above his standing
            // height: the body case's window of his capsule's height (stage 5) then took in a point over his head
            // drifting 0.21 as the rope wakes: 19/1, at ropevr2 as since. His height is taken on the ground.)
            if ((static_cast<int>(pl->v.flags) & FL_ONGROUND) == 0)
            {
                if (t.frames >= 72 * 2)
                {
                    t.tally.check(false, touchTestName, "he never landed (2 s)");
                    next(99);
                }
                break;
            }
            t.tally.check(!Cvar_FindVar("vr_rope_cut") && !Cvar_FindVar("vr_rope_hand_push_speed"),
                          touchTestName,
                          "no switch for cutting nor a least hand speed (retired)");
            edict_t* e = box3d::spawnClass("vr_rope", cutTestSpot, glm::vec3{0.f});
            if (e)
            {
                placeWith(e, cutTestSpot, 320.f, 1.5f, 0, 0.f, 1.f, 0.5f, false);
            }
            t.rope  = e ? NUM_FOR_EDICT(e) : 0;
            t.start = vecOf(pl->v.origin);
            next(t.rope ? 2 : 99);
            break;
        }
        case 2: // settled: the hand held still, its face a unit past the skin
            if (!rested())
            {
                break;
            }
            if (t.frames > t.base)
            {
                const float face = t.axis.x - rad - touchSkin - 1.f;
                touchTestBox(glm::vec3{face - hand.x, t.axis.y, t.axis.z}, hand, glm::vec3{0.f}, true);
            }
            if (t.frames == t.base + touchHold)
            {
                const float moved = touchTestMoved(r, t.was);
                t.tally.check(moved < 0.05f,
                              touchTestName,
                              va("a still hand a unit off the rope's skin doesn't move it (%.3f)", moved));
                next(3);
            }
            break;
        case 3: // the hand brought in slowly: it pushes it once its face is at the rope's surface
        {
            if (t.frames == 1)
            {
                settle();
                t.contact = -1.f;
            }
            const float face = t.axis.x - rad - 1.5f + touchSlow * static_cast<float>(t.frames) / 72.f;
            touchTestBox(glm::vec3{face - hand.x, t.axis.y, t.axis.z}, hand, glm::vec3{touchSlow, 0.f, 0.f}, true);
            if (t.contact < 0.f && touchTestMoved(r, t.was) > 0.02f)
            {
                t.contact = t.axis.x - face;
            }
            if (t.contact >= 0.f || t.frames > 72 * 2)
            {
                t.tally.check(t.contact >= rad - 0.35f && t.contact <= rad + touchSkin + 0.2f,
                              touchTestName,
                              va("a slow hand (%.0f units/s) first moved it %.2f off its axis (its surface %.2f, the "
                                 "skin %.2f)",
                                 touchSlow,
                                 t.contact,
                                 rad,
                                 touchSkin));
                testTouchers.list.clear();
                next(4);
            }
            break;
        }
        case 4: // settled again: the hand swept fast through where it hangs pushes it (no least speed, no pass)
            if (!rested())
            {
                break;
            }
            if (t.frames > t.base)
            {
                const float face = t.axis.x - 20.f + 300.f * static_cast<float>(t.frames - t.base) / 72.f;
                touchTestBox(glm::vec3{face - hand.x, t.axis.y, t.axis.z}, hand, glm::vec3{300.f, 0.f, 0.f}, true);
            }
            if (t.frames == t.base + 12)
            {
                testTouchers.list.clear();
                const float moved = touchTestMoved(r, t.was);
                t.tally.check(moved > 4.f, touchTestName, va("a fast hand (300 units/s) pushed it %.1f", moved));
                next(5);
            }
            break;
        case 5: // settled: the player's capsule a unit and a half off the rope: no push; then a unit into it: a push
            if (t.frames == 1)
            {
                // (his body alone: his own hands, by his sides, would touch a rope this near him: their cases above)
                t.handsWas = vr_rope_hands.value;
                Cvar_SetValueQuick(&vr_rope_hands, 0.f);
            }
            if (!rested())
            {
                break;
            }
            if (t.frames == t.base + 1 && r)
            {
                // (the rope's point at his middle's height: it may hang to the floor and lie there)
                float best = 1e9f;
                for (const glm::vec3& q : r->p)
                {
                    if (za::fabs(q.z - t.start.z) < best)
                    {
                        best   = za::fabs(q.z - t.start.z);
                        t.axis = q;
                    }
                }
            }
            if (t.frames <= t.base + touchHold)
            {
                placeBody(bodyR + rad + touchSkin + 1.5f);
            }
            if (t.frames == t.base + touchHold)
            {
                // (its points by his body only: the rest of it may still settle on the floor)
                float moved = 0.f;
                for (za::SizeT i = 0; r && i < r->p.size() && i < t.was.size(); i++)
                {
                    const glm::vec3& q = t.was[i];
                    if (q.z > t.start.z - 24.f && q.z < t.start.z + 32.f &&
                        glm::length(glm::vec2{q.x - t.axis.x, q.y - t.axis.y}) < 16.f)
                    {
                        moved = za::max(moved, glm::distance(r->p[i], q));
                    }
                }
                t.tally.check(moved < 0.15f, // (a settling rope's drift: a push moves it units)
                              touchTestName,
                              va("his body doesn't push it from %.1f off its axis (moved %.3f; his capsule %.1f + its "
                                 "surface + 1.5; his box reached 16)",
                                 bodyR + rad + touchSkin + 1.5f,
                                 moved,
                                 bodyR));
            }
            if (t.frames > t.base + touchHold)
            {
                placeBody(bodyR + rad - 1.f);
            }
            if (t.frames == t.base + 2 * touchHold)
            {
                const float moved = touchTestMoved(r, t.was);
                t.tally.check(moved > 0.5f, touchTestName, va("his body a unit into it pushes it (%.2f)", moved));
                pl->v.origin[0] = t.start.x;
                pl->v.origin[1] = t.start.y;
                pl->v.origin[2] = t.start.z;
                SV_LinkEdict(pl, false);
                Cvar_SetValueQuick(&vr_rope_hands, t.handsWas);
                t.handsWas = -1.f;
                next(6);
            }
            break;
        case 6: // cut at its middle (no switch): the loose piece falls and settles on the floor
            if (t.frames == 1 && r)
            {
                const int before = static_cast<int>(ropes.size());
                CutAsk    c;
                c.rope  = t.rope;
                c.piece = za::max(static_cast<int>(r->p.size() / 2) - 1, 0);
                c.t     = 0.5f;
                c.at = glm::mix(r->p[static_cast<za::SizeT>(c.piece)], r->p[static_cast<za::SizeT>(c.piece) + 1], 0.5f);
                c.vel = glm::vec3{0.f, 600.f, 0.f};
                t.tally.check(cutRope(c) && static_cast<int>(ropes.size()) == before + 1, touchTestName, "the rope cut");
                for (const auto& kv : ropes)
                {
                    if (kv.second.loose && kv.second.self != t.rope)
                    {
                        t.loose = kv.second.self;
                    }
                }
            }
            if (t.frames == touchSettle * 2)
            {
                const Rope* lr = ropeOf(t.loose);
                if (!lr)
                {
                    t.tally.check(false, touchTestName, "the loose piece");
                    next(99);
                    break;
                }
                t.length0  = touchTestLength(*lr, &t.rest0);
                t.shortest = t.length0;
                t.braid0   = touchTestBraid(t.loose);
                t.was      = lr->p;
                next(7);
            }
            break;
        case 7: // a box swept along the floor across its middle at 120 units/s: its length and braid stay
        {
            Rope* lr = ropeOf(t.loose);
            if (!lr || lr->p.size() < 2)
            {
                next(99);
                break;
            }
            const glm::vec3 m = lr->p[lr->p.size() / 2];
            if (t.frames == 1)
            {
                t.axis = m;
            }
            const float x = t.axis.x - 30.f + 120.f * static_cast<float>(t.frames) / 72.f;
            touchTestBox(glm::vec3{x, t.axis.y, t.axis.z + 3.f}, glm::vec3{1.f, 12.f, 4.f}, glm::vec3{120.f, 0.f, 0.f}, false);
            t.shortest = za::min(t.shortest, touchTestLength(*lr, nullptr));
            if (t.frames == 72)
            {
                testTouchers.list.clear();
                const float moved = touchTestMoved(lr, t.was), braid = touchTestBraid(t.loose);
                t.tally.check(moved > 2.f, touchTestName, va("the loose piece pushed (%.1f)", moved));
                t.tally.check((t.length0 - t.shortest) / za::max(t.rest0, 1.f) < 0.03f,
                              touchTestName,
                              va("its length kept: %.1f at least, %.1f at rest (its pieces' rest %.1f)",
                                 t.shortest,
                                 t.length0,
                                 t.rest0));
                t.tally.check(braid > 0.f && za::fabs(braid - t.braid0) / za::max(t.rest0, 1.f) < 0.01f &&
                                  za::fabs(braid - t.rest0) / za::max(t.rest0, 1.f) < 0.03f,
                              touchTestName,
                              va("its braid's length kept: %.1f (%.1f before; the rest %.1f)", braid, t.braid0, t.rest0));
                next(8);
            }
            break;
        }
        case 8: // the main hand's fist put on its middle point, the grip pressed: it carries it, in the fist's middle
        {
            Rope* lr = ropeOf(t.loose);
            if (!lr || lr->p.size() < 2)
            {
                next(99);
                break;
            }
            if (t.frames == 1)
            {
                // (ropecut) Every rope built from here on, in view or not: the piece lies (and now hangs) at his feet,
                // under the mock's view, and the checks read it as built (culled: never built, nothing measured)
                t.sleepWas = vr_rope_sleep.value;
                Cvar_SetValueQuick(&vr_rope_sleep, 0.f);
                // (him beside it first: his hand's reach)
                t.axis    = lr->p[lr->p.size() / 2];
                t.start.z = t.axis.z + 24.f; // (his origin over the floor it lies on)
                placeBody(-30.f);
            }
            if (t.frames == 4)
            {
                const glm::vec3 seatOff = carrySeatAt(pl, 1) - progs::fieldVec(pl, progs::handFields(1).pos);
                const glm::vec3 to      = lr->p[lr->p.size() / 2] - seatOff;
                Cbuf_AddText(va("vr_mock_hand_to main %.2f %.2f %.2f\n", to.x, to.y, to.z));
                if (t.shot)
                {
                    // (ropephys2) Looking at the fist from his eyes (the strip: the piece in it); the mock's yaw is
                    // the tracking space's, off his view's as it is (the mock head not turned yet)
                    const glm::vec3 eye = geom::vec(pl->v.origin) + geom::vec(pl->v.view_ofs);
                    const glm::vec3 d   = lr->p[lr->p.size() / 2] - eye;
                    const float     lvl = glm::length(glm::vec2{d.x, d.y});
                    Cbuf_AddText(va("vr_mock_look %.1f %.1f\n",
                                    glm::degrees(za::atan2(-d.z, lvl)),
                                    geom::wrap180(glm::degrees(za::atan2(d.y, d.x)) - pl->v.v_angle[YAW])));
                }
            }
            if (t.frames == 16)
            {
                Cbuf_AddText("vr_mock_button main grip 1\n"); // (once the hand is there: a press takes what is in reach)
            }
            if (t.frames == 16 + touchHold)
            {
                glm::vec3  centre, dir;
                const bool drawn   = view::drawnGripChannel(1, centre, dir);
                const bool carried = lr->carryClient >= 0 && lr->carryHand == 1 && lr->carryPoint >= 0;
                t.tally.check(carried,
                              touchTestName,
                              va("the grip took the loose piece (the fist's middle %.1f from its nearest point)",
                                 [&]()
                {
                    float best = 1e9f;
                    for (const glm::vec3& q : lr->p)
                    {
                        best = za::min(best, glm::distance(q, carrySeatAt(pl, 1)));
                    }
                    return best;
                }()));
                if (carried && drawn)
                {
                    const glm::vec3 held = lr->p[static_cast<za::SizeT>(lr->carryPoint)];
                    const glm::vec3 hp   = progs::fieldVec(pl, progs::handFields(1).pos),
                                    hr   = progs::fieldVec(pl, progs::handFields(1).rot);
                    glm::vec3       f, rr, u;
                    hands::angleVectors(hr, f, rr, u);
                    const glm::vec3 d = (centre - hp) / units::metresToUnits();
                    Con_Printf(
                        "%s: the drawn fist's middle off the hand's point (m, forward right up): %.4f %.4f %.4f, "
                        "its way %.2f %.2f %.2f\n",
                        touchTestName,
                        glm::dot(d, f),
                        glm::dot(d, rr),
                        glm::dot(d, u),
                        glm::dot(dir, f),
                        glm::dot(dir, rr),
                        glm::dot(dir, u));
                    const float off = glm::distance(held, centre);
                    t.tally.check(off < 1.f,
                                  touchTestName,
                                  va("the carried point sits in the drawn fist's middle (%.2f units off it)", off));
                    // (ropephys2) Through the fist along its grip channel, and the fingers round it as on a climbed
                    // rope (ropeWraps, thumbHolds: the climbing plays' checks). (ropecut: the drawn curve's steps either
                    // side of the carried point against the drawn channel; the points either side now hang off it)
                    const za::SizeT              cp  = static_cast<za::SizeT>(lr->carryPoint);
                    auto                         cit = clientRopes.find(t.loose);
                    const za::Vector<glm::vec3>& sm  = cit != clientRopes.end() ? cit->second.builtSmooth : lr->p;
                    const za::SizeT              at  = cit != clientRopes.end() ? cp * 4 : cp;
                    const glm::vec3 way = at < sm.size() ? sm[at + 1 < sm.size() ? at + 1 : at] - sm[at > 0 ? at - 1 : at]
                                                         : glm::vec3{0.f};
                    const float slant = glm::length(way) > 1e-3f
                                            ? glm::degrees(
                                                  za::acos(za::min(1.f, za::fabs(glm::dot(glm::normalize(way), dir)))))
                                            : 90.f;
                    t.tally.check(slant < touchChannelSlant,
                                  touchTestName,
                                  va("the piece runs through the fist along its grip channel (%.1f degrees off it, at "
                                     "most %.0f)",
                                     slant,
                                     touchChannelSlant));
                    RopeWrap    wrap;
                    const int   wrapped = ropeWraps(wrap);
                    const char* thumb   = "";
                    const bool  round   = thumbHolds(wrap, wrapped, touchThumbLeast, thumb);
                    t.tally.check(wrapped >= 1 && wrap.fingers >= touchFingersLeast && round,
                                  touchTestName,
                                  va("the fingers wrap it as a climbed rope: the middle finger %.0f degrees round (at "
                                     "least %.0f); %s",
                                     wrapped ? wrap.fingers : 0.f,
                                     touchFingersLeast,
                                     thumb));
                    Con_Printf(
                        "%s: the loose piece in the fist: %.2f units off its middle, %.1f degrees off its "
                        "channel, the middle finger %.0f degrees round it, the thumb %.0f\n",
                        touchTestName,
                        off,
                        slant,
                        wrapped ? wrap.fingers : 0.f,
                        wrapped ? wrap.thumb : 0.f);
                }
                else
                {
                    t.tally.check(drawn, touchTestName, "the drawn hand's grip channel");
                }
                if (t.shot)
                {
                    Cbuf_AddText("screenshot\n");
                }
                next(carried && drawn ? 9 : 99); // (still carried: walked and turned with, ropevr2)
                if (t.stage == 99)
                {
                    Cbuf_AddText("vr_mock_button main grip 0\n");
                }
            }
            break;
        }
        case 9: // (ropevr2) carried while he walks (the stick) and turns (smooth, then snap): drawn with the fist
        {
            Rope* lr = ropeOf(t.loose);
            if (!lr || lr->carryPoint < 0)
            {
                t.tally.check(false, touchTestName, "the piece still carried while he walks and turns");
                Cbuf_AddText("vr_mock_button main grip 0\n");
                next(99);
                break;
            }
            // Phases by frame: still (1-48), walking (49-120), stopped (121-168), turning smoothly (169-240), stopped,
            // one snap turn (289) and after it (289-312).
            constexpr int walkFrom = 49, walkTo = 120, turnFrom = 169, turnTo = 240, snapAt = 289, snapTo = 312;
            if (t.frames == 1)
            {
                t.snapWas = vr_snap_turn.value;
                Cbuf_AddText("vr_snap_turn 0\n");
            }
            if (t.frames == walkFrom)
            {
                Cbuf_AddText("vr_mock_stick off 0 1\n");
            }
            if (t.frames == walkTo)
            {
                Cbuf_AddText("vr_mock_stick off 0 0\n");
            }
            if (t.frames == turnFrom)
            {
                Cbuf_AddText("vr_mock_stick main 1 0\n");
            }
            if (t.frames == turnTo)
            {
                Cbuf_AddText("vr_mock_stick main 0 0\nvr_snap_turn 45\n");
            }
            if (t.frames == snapAt - 1)
            {
                Cbuf_AddText("vr_mock_stick main 1 0\n");
            }
            if (t.frames == snapAt + 2)
            {
                Cbuf_AddText("vr_mock_stick main 0 0\n");
            }
            if (t.shot && (t.frames == walkFrom + 36 || t.frames == turnFrom + 36 || t.frames == snapAt + 4))
            {
                Cbuf_AddText("screenshot\n"); // (ropehand: the fist walking, mid-turn, after the snap)
            }
            const int phase = t.frames > 24 && t.frames < walkFrom            ? 0
                              : t.frames > walkFrom + 8 && t.frames <= walkTo ? 1
                              : t.frames > turnFrom + 8 && t.frames <= turnTo ? 2
                              : t.frames > snapAt && t.frames <= snapTo       ? 3
                                                                              : -1;
            auto      it    = clientRopes.find(t.loose);
            glm::vec3 centre, dir;
            if (phase >= 0 && it != clientRopes.end() && view::drawnGripChannel(1, centre, dir))
            {
                // The client's points as built for drawing last frame against the server's of the tick whose hand was
                // where the drawn fist is (the piece where the server had it when its hand was there): the points 3
                // to 6 either side of the carried one (the nearer ones are laid along the fist's channel). Drawn a
                // tick behind or ahead of the fist, they are off by the tick's move.
                const za::Vector<glm::vec3>& q = it->second.builtCarried;
                const za::SizeT              k = static_cast<za::SizeT>(lr->carryPoint);
                // The server's tick whose carried point was nearest the drawn fist (this one or the last two)
                const za::Vector<glm::vec3>* match = nullptr;
                float                        near  = 1e9f;
                for (const za::Vector<glm::vec3>* s : {&lr->p, &t.srvHist[0], &t.srvHist[1]})
                {
                    if (s->size() == q.size() && k < s->size() && glm::distance((*s)[k], centre) < near)
                    {
                        near  = glm::distance((*s)[k], centre);
                        match = s;
                    }
                }
                if (match && k < q.size() && it->second.builtTime == cl.time) // (built for the fist read)
                {
                    float shape = 0.f;
                    for (int o = -6; o <= 6; o++)
                    {
                        const za::SizeT i = k + static_cast<za::SizeT>(o); // (wraps past q.size() below 0)
                        if (i < q.size() && (o <= -3 || o >= 3))
                        {
                            shape = za::max(shape, glm::distance(q[i], (*match)[i]));
                        }
                    }
                    t.lagFrames[phase]++;
                    t.lagSum[phase] += shape;
                    t.lag[phase][0]   = za::max(t.lag[phase][0], glm::distance(q[k], centre));
                    t.lag[phase][1]   = za::max(t.lag[phase][1], shape);
                    t.matchOff[phase] = za::max(t.matchOff[phase], near);
                }
                // (ropehand) The rope through what the fingers wrap, and the grip steady frame to frame
                view::DrawnGrip g;
                if (k < q.size() && it->second.builtTime == cl.time && view::drawnGrip(1, g) && g.held)
                {
                    const glm::vec3 d = q[k] - g.heldAt;
                    t.gripOff[phase]  = za::max(t.gripOff[phase], glm::length(d - g.heldUp * glm::dot(d, g.heldUp)));
                    if (t.gripWasFrame == t.frames - 1)
                    {
                        for (int f = 0; f < 5; f++)
                        {
                            for (int j = 0; j < 3; j++)
                            {
                                const float jump = za::fabs(g.curl[f][j] - t.gripWas.curl[f][j]);
                                float&      most = f == 0 ? t.thumbCurlJump[phase] : t.fingerJump[phase];
                                most             = za::max(most, jump);
                            }
                        }
                        const float dq         = za::clamp(za::fabs(glm::dot(g.thumb, t.gripWas.thumb)), 0.f, 1.f);
                        t.thumbTurnJump[phase] = za::max(t.thumbTurnJump[phase], glm::degrees(2.f * za::acos(dq)));
                    }
                    t.gripWas       = g;
                    t.gripWasFrame  = t.frames;
                    const float way = k + 1 < q.size() && glm::dot(q[k + 1] - q[k], dir) < 0.f ? -1.f : 1.f;
                    t.flips[phase] += t.wayWas != 0.f && way != t.wayWas ? 1 : 0;
                    t.wayWas = way;
                }
            }
            t.srvHist[1] = t.srvHist[0];
            t.srvHist[0] = lr->p;
            if (t.frames == snapTo)
            {
                const char* names[4] = {"still", "walking", "turning smoothly", "after a snap turn"};
                const auto  mean     = [&](int p) { return t.lagFrames[p] ? t.lagSum[p] / t.lagFrames[p] : 0.f; };
                for (int p = 0; p < 4; p++)
                {
                    Con_Printf(
                        "%s: carried piece %s: its point %.2f units off the drawn fist, its points %.2f off the "
                        "server's with its hand there on average, %.2f at most (that tick's hand %.2f off; %d "
                        "frames)\n",
                        touchTestName,
                        names[p],
                        t.lag[p][0],
                        mean(p),
                        t.lag[p][1],
                        t.matchOff[p],
                        t.lagFrames[p]);
                    Con_Printf(
                        "%s: carried piece %s: its point %.2f units off the axis the fingers wrap; a frame moved "
                        "a finger's curl %.3f at most, the thumb's %.3f, its base %.2f degrees; its way "
                        "through the fist turned round %d times\n",
                        touchTestName,
                        names[p],
                        t.gripOff[p],
                        t.fingerJump[p],
                        t.thumbCurlJump[p],
                        t.thumbTurnJump[p],
                        t.flips[p]);
                    t.tally.check(t.gripWasFrame > 0 && t.gripOff[p] < touchGripOff &&
                                      t.fingerJump[p] < touchCurlJump && t.thumbCurlJump[p] < touchCurlJump &&
                                      t.thumbTurnJump[p] < touchThumbJump && t.flips[p] == 0,
                                  touchTestName,
                                  va("carried, %s: held in the middle of the fist, the grip steady (the rope %.2f off "
                                     "the axis the fingers wrap, at most %.2f; a frame's curl change %.3f, the thumb's "
                                     "%.3f, at most %.2f; the thumb's base %.2f degrees, at most %.1f; turned round "
                                     "%d times)",
                                     names[p],
                                     t.gripOff[p],
                                     touchGripOff,
                                     t.fingerJump[p],
                                     t.thumbCurlJump[p],
                                     touchCurlJump,
                                     t.thumbTurnJump[p],
                                     touchThumbJump,
                                     t.flips[p]));
                    t.tally.check(t.lagFrames[p] > 0 && t.lag[p][0] < touchCarryLag,
                                  touchTestName,
                                  va("carried, %s: its point in the drawn fist (%.2f units off it, at most %.1f)",
                                     names[p],
                                     t.lag[p][0],
                                     touchCarryLag));
                    if (p == 1 || p == 2)
                    {
                        t.tally.check(mean(p) < touchCarryShape,
                                      touchTestName,
                                      va("carried, %s: the piece drawn with the fist, not a tick off it (%.2f units "
                                         "off the server's with its hand there on average, at most %.1f)",
                                         names[p],
                                         mean(p),
                                         touchCarryShape));
                    }
                }
                next(10);
            }
            break;
        }
        case 10: // (ropecut) lifted, held still: the piece past the fist hangs from it (a rope, not a stick)
        {
            Rope* lr = ropeOf(t.loose);
            if (!lr || lr->carryPoint < 0)
            {
                t.tally.check(false, touchTestName, "the piece still carried when lifted");
                Cbuf_AddText("vr_mock_button main grip 0\n");
                next(99);
                break;
            }
            const glm::vec3 hp = progs::fieldVec(pl, progs::handFields(1).pos);
            if (t.frames == 1)
            {
                Cbuf_AddText(va("vr_mock_hand_to main %.2f %.2f %.2f\n", hp.x, hp.y, hp.z + 40.f));
            }
            if (t.shot && t.frames == 180)
            {
                // (ropecut) Looking at the lifted fist from his eyes, a screenshot: the piece hanging from it
                const glm::vec3 eye = geom::vec(pl->v.origin) + geom::vec(pl->v.view_ofs);
                const glm::vec3 d   = lr->p[static_cast<za::SizeT>(lr->carryPoint)] - eye;
                const float     lvl = glm::length(glm::vec2{d.x, d.y});
                Cbuf_AddText(va("vr_mock_look %.1f %.1f\n",
                                glm::degrees(za::atan2(-d.z, lvl)) + 20.f,
                                geom::wrap180(glm::degrees(za::atan2(d.y, d.x)) - pl->v.v_angle[YAW])));
            }
            if (t.shot && t.frames == 200)
            {
                Cbuf_AddText("screenshot\n");
            }
            // Watched once it hung a second: each first piece's bend off the fist's channel (server), the drawn curve's
            // first steps out of the fist off the drawn channel (client, fistCurve)
            const za::SizeT k = static_cast<za::SizeT>(lr->carryPoint);
            const za::SizeT n = lr->p.size();
            if (t.frames > 72 && k < n)
            {
                const glm::vec3 ch   = carryChannelAt(pl, 1);
                const glm::vec3 next = k + 1 < n ? lr->p[k + 1] - lr->p[k] : lr->p[k] - lr->p[k - 1];
                const float     way  = glm::dot(next, ch) >= 0.f ? 1.f : -1.f;
                for (int side = -1; side <= 1; side += 2)
                {
                    const za::SizeT j = side < 0 ? k - 1 : k + 1; // (wraps past n at 0)
                    if (j < n)
                    {
                        const glm::vec3 d = glm::normalize(lr->p[j] - lr->p[k]);
                        const float bend = glm::degrees(za::acos(za::clamp(glm::dot(d, ch * (way * side)), -1.f, 1.f)));
                        t.bendMost       = za::max(t.bendMost, bend);
                        t.dropMost       = za::max(t.dropMost, lr->p[k].z - lr->p[j].z);
                    }
                }
                auto      it = clientRopes.find(t.loose);
                glm::vec3 centre, dir;
                if (it != clientRopes.end() && it->second.builtTime == cl.time && view::drawnGripChannel(1, centre, dir))
                {
                    const za::Vector<glm::vec3>& sm = it->second.builtSmooth;
                    const za::SizeT              at = k * 4;
                    for (int side = -1; side <= 1; side += 2)
                    {
                        const za::SizeT s = at + static_cast<za::SizeT>(side); // (wraps past the end below 0)
                        if (at < sm.size() && s < sm.size() && glm::distance(sm[s], sm[at]) > 1e-3f)
                        {
                            const float off = glm::degrees(
                                za::acos(za::min(1.f, za::fabs(glm::dot(glm::normalize(sm[s] - sm[at]), dir)))));
                            t.fistOff = za::max(t.fistOff, off);
                            t.fistFrames++;
                        }
                    }
                }
            }
            if (t.frames == 216)
            {
                Con_Printf(
                    "%s: lifted: the first pieces either side bend %.1f degrees off the fist's channel at most "
                    "(up to %.0f), hang %.1f units under it; the drawn curve leaves the fist %.1f degrees off "
                    "its channel at most (%d samples)\n",
                    touchTestName,
                    t.bendMost,
                    carryBendMost,
                    t.dropMost,
                    t.fistOff,
                    t.fistFrames);
                t.tally.check(t.bendMost > touchBendLeast && t.bendMost <= carryBendMost + 1.f,
                              touchTestName,
                              va("lifted: the piece hangs from the fist, not a stick: its first pieces bend %.1f degrees "
                                 "off the channel (at least %.0f, at most %.0f)",
                                 t.bendMost,
                                 touchBendLeast,
                                 carryBendMost));
                t.tally.check(t.fistFrames > 0 && t.fistOff < touchFistStraight,
                              touchTestName,
                              va("lifted: drawn straight in the fist (%.1f degrees off its channel, at most %.0f)",
                                 t.fistOff,
                                 touchFistStraight));
                Cbuf_AddText("vr_mock_button main grip 0\n");
                next(99);
            }
            break;
        }
        default:
            touchTestEnd(t);
            break;
    }
    if (t.stage != 0 && t.frames > 72 * 30)
    {
        t.tally.check(false, touchTestName, "timed out");
        touchTestEnd(t);
    }
}

void touchTest_f()
{
    if (!sv.active || !progs::bindings().isVrProgs || progs::fields().rope_length < 0)
    {
        Con_Printf("%s: FAIL usage: vr_rope_touch_test in map vrropes\n", touchTestName);
        testkit::verdict(touchTestName, 0, 1);
        return;
    }
    touchTest       = TouchTest{};
    touchTest.stage = 1;
    touchTest.shot  = false;
    carryRigid      = false;
    for (int a = 1; a < Cmd_Argc(); a++)
    {
        touchTest.shot = touchTest.shot || !q_strcasecmp(Cmd_Argv(a), "shot");
        carryRigid     = carryRigid || !q_strcasecmp(Cmd_Argv(a), "off"); // (ropecut: the "before" run)
    }
}
