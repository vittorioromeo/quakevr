// vr_coopmarkers_test.inc -- vr_coop_markers_test (included by vr_coopmarkers.cpp, in its anonymous namespace).
//
// Flatscreen (Misc/quakevr/coopmarkers_test.sh, -flatscreenmode, coop e1m1, maxplayers 4): seat 2 joins by mock pad 0;
// the test puts seat 2's player in front of seat 1's view in sight (seat 1's marker for him: seen, in the view's upper
// middle, his distance), behind a wall in the view's field (hidden: dimmed where he is; with vr_coop_markers_hidden 0
// an edge arrow), and behind seat 1 (an edge arrow on the view's border); seat 1's client has his places from the
// server (QVR_SVC_PLAYERPOS, the place sent where he is); vr_coop_markers 0 none; the client's deathmatch gate none;
// the server's deathmatch gate sends none. Then seats 3 and 4 join: in a 4-seat grid every seat draws 3 markers. A
// screenshot at each state (seen, hidden, edge, the grid). `vr_coop_markers_test vr` (a headset, the mock): seat 2
// joins headless, the other player: seen, hidden, edge over the eye's image, a screenshot each. Verdict
// "coop_markers_test: N passed, M failed". nameicons: each marker's control scheme icon: seat 2 (a pad's seat) a
// gamepad's on seat 1's marker of him; seat 1 the keyboard and mouse's (flat; seat 2's marker of him) or the headset's
// (vr); the server's and each client's schemes; flat: seat 1 picks up a spare pad (its stick moved) and his icon turns
// to a gamepad's live, the pad gone the keyboard's again; vr_coop_markers_icons 0 none.

// seat-shared: vr_coop_markers_test's own state machine
struct CoopTest
{
    testkit::Tally tally;
    bool           on     = false;
    bool           vr     = false;
    int            stage  = 0;
    int            frames = 0;  // in this stage
    int            wait   = 0;  // frames left before the stage's next step
    int            other  = -1; // the other player's server slot (0-based)
    bool           pinned = false;
    glm::vec3      spot{0.f};
    int            extra[2]{-1, -1}; // seats 3 and 4's slots (the grid)
    glm::vec3      extraSpot[2]{};
    int            placeCount = 0; // seat 1's place messages at the deathmatch gate
    float          eyeDist    = 0.f;
    glm::vec3      far[2]{};        // clothhue: seat 1's place for the 20 m look, and the first of the two spots
    float          farYaw   = -1.f; // ... the yaw seat 1 looks along at them (-1: not found yet)
    int            farLight = 0;    // ... their light
    float          yawWas   = 0.f;  // ... and seat 1's yaw, place and seats 3 and 4's spots before (put back after)
    glm::vec3      meWas{0.f};
    glm::vec3      extraWas[2]{};
} coopTest;

void gridHues();                            // (splitmenu2: the grid's hues, below)
bool gridColoursIn(int& right, int& total); // (fxhsl: every marker in its player's colour)

// fxhsl: the seats' own Player Effects Saturation and Lightness in the grid (seat 1 as made; 2 paler; 3 lighter; 4
// darker), each sent with its hue and each seat's markers of the others in them; set back as made at the end.
constexpr float gridSat[MAX_SPLITSEATS]   = {1.f, 0.4f, 1.f, 1.5f};
constexpr float gridLight[MAX_SPLITSEATS] = {0.5f, 0.5f, 0.75f, 0.3f};

void setSeatColours(const bool grid)
{
    for (int s = 0; s < MAX_SPLITSEATS; s++)
    {
        if (CL_SeatNetIfMade(s))
        {
            const qvr::seat::Scope in(qvr::seat::at(s));
            Cvar_SetValueQuick(&vr_player_saturation, grid ? gridSat[s] : 1.f);
            Cvar_SetValueQuick(&vr_player_lightness, grid ? gridLight[s] : 0.5f);
        }
    }
}

constexpr const char* testName   = "coop_markers_test";
constexpr int         testGiveUp = 240; // frames a state may take to show (a FAIL "timed out" after)

bool tcheck(const bool ok, const char* what)
{
    if (coopTest.tally.check(ok, testName, what))
    {
        Con_Printf("%s: PASS %s\n", testName, what);
    }
    return ok;
}

void tnext(const int wait = 0)
{
    coopTest.stage++;
    coopTest.frames = 0;
    coopTest.wait   = wait;
}

void tfinish()
{
    coopTest.on = false;
    setSeatColours(false);
    Cvar_SetQuick(&vr_coop_markers_hidden, "1");
    Cvar_SetQuick(&vr_coop_markers, "1");
    Cvar_SetQuick(&vr_coop_markers_icons, "1");
    IN_MockPadAxes(1, 0.f, 0.f, 0.f, 0.f);
    coopTest.tally.verdict(testName);
}

[[nodiscard]] bool seatSignedOn(const int s)
{
    const clientseat_t* n = CL_SeatNetIfMade(s);
    return n && n->cstatic.state == ca_connected && n->cstatic.signon == SIGNONS;
}

[[nodiscard]] edict_t* slotEdict(const int slot)
{
    if (!sv.active || slot < 0 || slot >= svs.maxclients || !svs.clients[slot].active)
    {
        return nullptr;
    }
    return svs.clients[slot].edict;
}

[[nodiscard]] glm::vec3 vecOf(const float* v)
{
    return glm::vec3{v[0], v[1], v[2]};
}

// A player's box fits at p (the server's world).
[[nodiscard]] bool fits(const glm::vec3& p)
{
    vec3_t        a{p.x, p.y, p.z}, mins{-16.f, -16.f, -24.f}, maxs{16.f, 16.f, 32.f};
    const trace_t t = SV_Move(a, mins, maxs, a, MOVE_NOMONSTERS, nullptr);
    return !t.startsolid && !t.allsolid;
}

// The server's world's line of sight (hull 0), and how far along a..b it is clear.
[[nodiscard]] float sightFraction(const glm::vec3& a, const glm::vec3& b)
{
    trace_t trace;
    ZA_MEMSET(&trace, 0, sizeof trace);
    trace.fraction = 1.f;
    vec3_t from{a.x, a.y, a.z};
    vec3_t to{b.x, b.y, b.z};
    SV_RecursiveHullCheck(sv.worldmodel->hulls, 0, 0.f, 1.f, from, to, &trace);
    return trace.allsolid ? 0.f : trace.fraction;
}

[[nodiscard]] glm::vec3 yawDir(const glm::vec3& fwd, const float degrees)
{
    const glm::vec3 flat = glm::length(glm::vec2{fwd.x, fwd.y}) > 1e-3f ? glm::normalize(glm::vec3{fwd.x, fwd.y, 0.f})
                                                                        : glm::vec3{1.f, 0.f, 0.f};
    return hands::rotateYaw(flat, degrees);
}

// Seat 1's view as last drawn, and its player's origin.
[[nodiscard]] const View& seat1View()
{
    return drawn[0].view;
}

// A spot in sight in front of seat 1's view, `yawOff` degrees round (0 straight ahead).
[[nodiscard]] bool seenSpot(const float yawOff, glm::vec3& out)
{
    const edict_t* me = slotEdict(0);
    if (!me)
    {
        return false;
    }
    const View&     v   = seat1View();
    const glm::vec3 org = vecOf(me->v.origin);
    const float     dists[]{200.f, 160.f, 256.f, 128.f, 300.f, 96.f};
    const float     turns[]{0.f, 6.f, -6.f, 12.f, -12.f};
    for (const float turn : turns)
    {
        const glm::vec3 dir = yawDir(v.fwd, yawOff + turn);
        for (const float d : dists)
        {
            const glm::vec3 p = org + dir * d;
            if (fits(p) && sightFraction(v.org, p + glm::vec3{0.f, 0.f, eyeHeight}) >= 1.f &&
                sightFraction(v.org, p + glm::vec3{0.f, 0.f, overHead}) >= 1.f)
            {
                out = p;
                return true;
            }
        }
    }
    return false;
}

// A spot behind a wall in seat 1's view's field: past the first wall straight on (a little round), the lines of sight
// to his eyes and his middle blocked.
[[nodiscard]] bool hiddenSpot(const float spread, glm::vec3& out)
{
    const View& v = seat1View();
    const float turns[]{0.f, 0.25f, -0.25f, 0.5f, -0.5f, 0.75f, -0.75f, 1.f, -1.f};
    const float heights[]{0.f, 32.f, -32.f, 64.f};
    for (const float turn : turns)
    {
        const glm::vec3 dir  = yawDir(v.fwd, turn * spread);
        const glm::vec3 far  = v.org + dir * 2000.f;
        const float     wall = sightFraction(v.org, far) * 2000.f;
        if (wall >= 1990.f)
        {
            continue;
        }
        for (int k = 1; k <= 20; k++)
        {
            for (const float h : heights)
            {
                const glm::vec3 p = v.org + dir * (wall + 8.f + 24.f * static_cast<float>(k)) +
                                    glm::vec3{0.f, 0.f, h - eyeHeight};
                if (fits(p) && sightFraction(v.org, p + glm::vec3{0.f, 0.f, eyeHeight}) < 1.f &&
                    sightFraction(v.org, p) < 1.f)
                {
                    out = p;
                    return true;
                }
            }
        }
    }
    return false;
}

// A spot behind seat 1 (any place a player fits).
[[nodiscard]] bool behindSpot(glm::vec3& out)
{
    const edict_t* me = slotEdict(0);
    if (!me)
    {
        return false;
    }
    const glm::vec3 org = vecOf(me->v.origin);
    const float     turns[]{180.f, 165.f, 195.f, 150.f, 210.f, 135.f, 225.f};
    const float     dists[]{160.f, 128.f, 200.f, 96.f, 64.f};
    for (const float turn : turns)
    {
        for (const float d : dists)
        {
            const glm::vec3 p = org + yawDir(seat1View().fwd, turn) * d;
            if (fits(p))
            {
                out = p;
                return true;
            }
        }
    }
    return false;
}

// clothhue: a place for seat 1 and two spots side by side 20 m from it, each on the floor, his eyes seeing both (their
// eyes and middles), the yaw he looks along at them: of every such place in the map (a 64-unit grid, 15-degree turns),
// the one whose two spots have the least light, at least farLightMin (seen, not black). False: none.
constexpr float farUnits    = 20.f * 26.25f; // (20 m: the world's 26.25 units a metre)
constexpr int   farLightMin = 24;            // (R_LightPoint's level: 0 black, about 200 a lit room)

struct FarPlace
{
    glm::vec3 me{0.f}, a{0.f}, b{0.f};
    float     yaw   = 0.f;
    int       light = -1; // the brighter spot's level (-1: none found)
};

[[nodiscard]] bool farPlace(FarPlace& out)
{
    if (!sv.worldmodel)
    {
        return false;
    }
    const glm::vec3 up{0.f, 0.f, eyeHeight};
    const glm::vec3 down{0.f, 0.f, -48.f};
    const glm::vec3 lo = vecOf(sv.worldmodel->mins), hi = vecOf(sv.worldmodel->maxs);
    out.light = -1;
    for (float x = lo.x + 32.f; x < hi.x; x += 64.f)
    {
        for (float y = lo.y + 32.f; y < hi.y; y += 64.f)
        {
            for (float z = lo.z + 32.f; z < hi.z; z += 32.f)
            {
                const glm::vec3 o{x, y, z};
                if (!fits(o) || sightFraction(o, o + down) >= 1.f)
                {
                    continue;
                }
                const glm::vec3 eye = o + up;
                for (int k = 0; k < 24; k++)
                {
                    const float     rad = glm::radians(15.f * static_cast<float>(k));
                    const glm::vec3 dir{za::cos(rad), za::sin(rad), 0.f};
                    const glm::vec3 p = o + dir * farUnits, q = p + glm::vec3{-dir.y, dir.x, 0.f} * 44.f;
                    if (!fits(p) || !fits(q) || sightFraction(p, p + down) >= 1.f ||
                        sightFraction(q, q + down) >= 1.f || sightFraction(eye, p + up) < 1.f ||
                        sightFraction(eye, q + up) < 1.f || sightFraction(eye, p) < 1.f || sightFraction(eye, q) < 1.f)
                    {
                        continue;
                    }
                    lightcache_t lc{}, lq{};
                    vec3_t       vp{p.x, p.y, p.z}, vq{q.x, q.y, q.z};
                    const int    lp = R_LightPoint(vp, 0.f, &lc), lb = R_LightPoint(vq, 0.f, &lq);
                    const int    l = lp > lb ? lp : lb;
                    if ((lp < lb ? lp : lb) >= farLightMin && (out.light < 0 || l < out.light))
                    {
                        out = FarPlace{o, p, q, 15.f * static_cast<float>(k), l};
                    }
                }
            }
        }
    }
    return out.light >= 0;
}

void pin(const int slot, const glm::vec3& p)
{
    edict_t* e = slotEdict(slot);
    if (!e)
    {
        return;
    }
    VectorCopy(&p.x, e->v.origin);
    e->v.velocity[0] = e->v.velocity[1] = e->v.velocity[2] = 0.f;
    SV_LinkEdict(e, false);
}

// Seat s's record's entry for a slot (null: none drawn).
[[nodiscard]] const Drawn::Entry* entryOf(const int s, const int slot)
{
    const Drawn& d = drawn[s];
    for (int i = 0; i < d.count; i++)
    {
        if (d.entries[i].slot == slot)
        {
            return &d.entries[i];
        }
    }
    return nullptr;
}

// The stage's state shown in seat 1's markers (or given up: FAIL "timed out").
[[nodiscard]] bool shows(const Kind kind, const char* what)
{
    const Drawn::Entry* e = entryOf(0, coopTest.other);
    if (coopTest.frames > 6 && e && e->kind == kind)
    {
        return true;
    }
    if (coopTest.frames > testGiveUp)
    {
        tcheck(false,
               va("%s: timed out (seat 1's marker for him: %s)", what, e ? kindNames[static_cast<int>(e->kind)] : "none"));
        report_f();
        tfinish();
    }
    return false;
}

// nameicons: seat s's client's control scheme for slot, from its server (what its icon of him shows; -1 no client)
[[nodiscard]] int seatSees(const int s, const int slot)
{
    const clientseat_t* n = CL_SeatNetIfMade(s);
    return n && slot >= 0 && slot < MAX_SCOREBOARD ? n->cstate.qvr_playerscheme[slot] : -1;
}

// Seat s's marker of slot shows the icon of `scheme` (and its client has it), else after the give-up a FAIL.
[[nodiscard]] bool iconShows(const int s, const int slot, const int scheme, const char* what)
{
    const Drawn::Entry* e = entryOf(s, slot);
    if (seatSees(s, slot) == scheme && e && e->scheme == scheme)
    {
        return true;
    }
    if (coopTest.frames > testGiveUp)
    {
        tcheck(false,
               va("%s: timed out (seat %d's client: %s, its marker's icon: %s)",
                  what,
                  s + 1,
                  playerscheme::name(seatSees(s, slot)),
                  e ? playerscheme::name(e->scheme) : "no marker"));
        tfinish();
    }
    return false;
}

void shot()
{
    Cbuf_AddText("screenshot\n");
}

// clothhue: the current seat draws player `slot`'s body with its clothes dyed (in `want`'s colour, when given: else
// in the colour it has for him).
[[nodiscard]] bool clothesIn(const int slot, const playercolour::Colour* want)
{
    const entity_t*      body = mpavatar::drawnBody(slot);
    float                rows[4][4]{};
    playercolour::Colour c;
    if (!body || !playercolour::clothesRows(body, rows) || !(want ? (c = *want, true) : playercolour::slotColour(slot, c)))
    {
        return false;
    }
    const glm::vec3 rgb = hue::shade(c.hue, 1.f, 1.f, za::clamp(c.saturation, 0.f, 2.f), c.lightness);
    return glm::length(rgb - glm::vec3{rows[0][0], rows[0][1], rows[0][2]}) < 1e-3f;
}

// clothhue: the server's team (trousers' row) of `slot`, as its "color" command sets it (Host_Color_f's server half).
void setTeamRow(const int slot, const int row)
{
    if (slot < 0 || slot >= svs.maxclients || !svs.clients[slot].edict)
    {
        return;
    }
    client_t& c     = svs.clients[slot];
    c.colors        = row * 16 + row;
    c.edict->v.team = static_cast<float>(row + 1);
    MSG_WriteByte(&sv.reliable_datagram, svc_updatecolors);
    MSG_WriteByte(&sv.reliable_datagram, slot);
    MSG_WriteByte(&sv.reliable_datagram, c.colors);
}

[[nodiscard]] bool sameColour(const playercolour::Colour& a, const playercolour::Colour& b)
{
    return za::abs(a.hue - b.hue) < 0.5f && za::abs(a.saturation - b.saturation) < 0.01f &&
           za::abs(a.lightness - b.lightness) < 0.01f;
}

// clothhue: the 2v2 team game as every seat has it: players `slots` on teams `rows`; each seat's own effects in its
// team's colour, every player's colour (his marker's, the scoreboards') his team's, seat 1's drawing of the three's
// clothes in their teams' colours. `report`: the checks made (else only whether all are right).
[[nodiscard]] bool teamRight(const int slots[4], const int rows[4], const bool report)
{
    int own = 0, others = 0, othersAll = 0, dyed = 0;
    for (int s = 0; s < MAX_SPLITSEATS; s++)
    {
        CL_SeatSet(s);
        const int me = cl.viewentity - 1;
        for (int i = 0; i < 4; i++)
        {
            const playercolour::Colour team = playercolour::teamColourOfRow(rows[i]);
            playercolour::Colour       c;
            if (slots[i] == me)
            {
                own += playercolour::teamGame() && sameColour(playercolour::ownDrawn(), team) &&
                               za::abs(hue::playerHue() - team.hue) < 0.5f
                           ? 1
                           : 0;
                continue;
            }
            othersAll++;
            others += playercolour::slotColour(slots[i], c) && sameColour(c, team) ? 1 : 0;
            if (s == 0)
            {
                dyed += clothesIn(slots[i], &team) ? 1 : 0;
            }
        }
    }
    CL_SeatSet(0);
    const bool all = own == 4 && others == othersAll && dyed == 3;
    if (report)
    {
        tcheck(own == 4,
               va("clothhue 2v2 (rows %d %d %d %d): every seat's own effects (HUD, crosshair...) its team's colour (%d of 4)",
                  rows[0],
                  rows[1],
                  rows[2],
                  rows[3],
                  own));
        tcheck(others == othersAll,
               va("clothhue 2v2: every seat has every other player in his team's colour (markers' and clothes' colour: %d "
                  "of %d)",
                  others,
                  othersAll));
        tcheck(dyed == 3, va("clothhue 2v2: seat 1 draws the three's clothes in their teams' colours (%d of 3)", dyed));
    }
    return all;
}

void testStep();

// The step with the server's VM current (its traces and links run outside the server's frame).
void testFrame()
{
    if (!coopTest.on || !sv.active)
    {
        return;
    }
    progs::ServerVm vm;
    testStep();
}

void testStep()
{
    CoopTest& t = coopTest;
    if (t.pinned)
    {
        pin(t.other, t.spot);
    }
    for (int i = 0; i < 2; i++)
    {
        if (t.extra[i] >= 0)
        {
            pin(t.extra[i], t.extraSpot[i]);
        }
    }
    if (t.wait > 0)
    {
        t.wait--;
        return;
    }
    t.frames++;
    const int was = CL_SeatSet(0);
    switch (t.stage)
    {
        case 0: // the game up, seat 1 drawn
            if (sv.active && seatSignedOn(0) && drawn[0].frame >= 0 && (!t.vr || hands::current().valid))
            {
                // (in a headset too: seat 2 then plays headless, a player in the server's game; a co-op bot is no
                // client, so no player)
                IN_MockPad(0, true);
                Cbuf_AddText("seat_join 0\n");
                tnext();
            }
            else if (t.frames > 2000)
            {
                tcheck(false, "the game started: timed out");
                tfinish();
            }
            break;
        case 1: // the other player in the game
            for (int i = 1; i < svs.maxclients && t.other < 0; i++)
            {
                if (inGame(svs.clients[i]) && seatSignedOn(1))
                {
                    t.other = i;
                }
            }
            if (t.other >= 0)
            {
                tcheck(cl.maxclients > 1 && cl.scores[t.other].name[0] != 0,
                       va("the other player in seat 1's scores (slot %d \"%s\")", t.other + 1, cl.scores[t.other].name));
                tnext(36); // (his spawn settles)
            }
            else if (t.frames > 1000)
            {
                tcheck(false, "seat 2 joined: timed out");
                tfinish();
            }
            break;
        case 2: // in sight in front of seat 1
            if (t.frames == 1)
            {
                if (!tcheck(seenSpot(0.f, t.spot), "a spot in sight in front of seat 1"))
                {
                    tfinish();
                    break;
                }
                t.pinned  = true;
                t.eyeDist = glm::length(t.spot - seat1View().org);
            }
            if (shows(Kind::Seen, "seen"))
            {
                const Drawn::Entry& e = *entryOf(0, t.other);
                tcheck(true, "seen: his marker over him");
                tcheck(e.screen.x > 0.3f && e.screen.x < 0.7f && e.screen.y > 0.05f && e.screen.y < 0.62f,
                       va("seen: in the view's upper middle (%.2f %.2f)", e.screen.x, e.screen.y));
                tcheck(za::abs(e.dist - t.eyeDist) < 48.f, va("seen: his distance %.0f (placed %.0f)", e.dist, t.eyeDist));
                tcheck(e.rgb.r + e.rgb.g + e.rgb.b > 0.5f, "seen: in his colour");
                tcheck(e.scheme == playerscheme::Gamepad,
                       va("seen: the gamepad icon by his name (a pad's seat; %s)", playerscheme::name(e.scheme)));
                shot();
                tnext(3);
            }
            break;
        case 3: // behind a wall in the view's field
            if (t.frames == 1)
            {
                Cvar_SetQuick(&vr_coop_markers_hidden, "1");
                if (!tcheck(hiddenSpot(t.vr ? 12.f : 24.f, t.spot), "a spot behind a wall in seat 1's view"))
                {
                    tfinish();
                    break;
                }
            }
            if (shows(Kind::Hidden, "behind a wall"))
            {
                const Drawn::Entry& e = *entryOf(0, t.other);
                tcheck(true, "behind a wall: his marker dimmed where he is");
                tcheck(e.screen.x > 0.f && e.screen.x < 1.f && e.screen.y > 0.f && e.screen.y < 1.f,
                       va("behind a wall: in the view (%.2f %.2f)", e.screen.x, e.screen.y));
                shot();
                tnext(3);
            }
            break;
        case 4: // the same with vr_coop_markers_hidden 0: an edge arrow
            if (t.frames == 1)
            {
                Cvar_SetQuick(&vr_coop_markers_hidden, "0");
            }
            if (shows(Kind::Edge, "behind a wall, hidden 0"))
            {
                tcheck(true, "behind a wall with vr_coop_markers_hidden 0: an edge arrow");
                Cvar_SetQuick(&vr_coop_markers_hidden, "1");
                tnext();
            }
            break;
        case 5: // behind seat 1: out of view
            if (t.frames == 1 && !tcheck(behindSpot(t.spot), "a spot behind seat 1"))
            {
                tfinish();
                break;
            }
            if (shows(Kind::Edge, "behind him"))
            {
                const Drawn::Entry& e = *entryOf(0, t.other);
                tcheck(true, "out of view: an edge arrow");
                const float border = za::min(za::min(e.screen.x, 1.f - e.screen.x), za::min(e.screen.y, 1.f - e.screen.y));
                tcheck(border < 0.2f, va("out of view: on the view's edge (%.2f %.2f)", e.screen.x, e.screen.y));
                shot();
                tnext(12);
            }
            break;
        case 6: // the server's places
        {
            const edict_t* o = slotEdict(t.other);
            tcheck(cl.qvr_playerpos_count > 0, va("seat 1 read the server's places (%d messages)", cl.qvr_playerpos_count));
            const glm::vec3 sent = vecOf(cl.qvr_playerpos[t.other]);
            tcheck(o && glm::length(sent - vecOf(o->v.origin)) < 4.f,
                   va("the place sent is where he is (%.0f %.0f %.0f)", sent.x, sent.y, sent.z));
            Cvar_SetQuick(&vr_coop_markers, "0");
            tnext(4);
            break;
        }
        case 7: // vr_coop_markers 0
            tcheck(drawn[0].count == 0, "vr_coop_markers 0: none drawn");
            Cvar_SetQuick(&vr_coop_markers, "1");
            cl.gametype = GAME_DEATHMATCH; // (the client's gate; the server's below)
            tnext(4);
            break;
        case 8:
            tcheck(drawn[0].count == 0, "a deathmatch game: none drawn");
            cl.gametype = GAME_COOP;
            Cvar_SetQuick(&deathmatch, "1");
            t.placeCount = cl.qvr_playerpos_count;
            tnext(36);
            break;
        case 9:
            tcheck(cl.qvr_playerpos_count == t.placeCount,
                   va("deathmatch: the server sends no places (%d new)", cl.qvr_playerpos_count - t.placeCount));
            Cvar_SetQuick(&deathmatch, "0");
            tnext(12);
            break;
        case 10: // nameicons: each player's control scheme, at the server and in each client
        {
            using namespace playerscheme;
            const int mine = t.vr ? Headset : KeyboardMouse;
            tcheck(schemeByte(0) == mine && schemeByte(t.other) == Gamepad,
                   va("the server has the players' schemes: seat 1 %s, seat 2 %s",
                      name(schemeByte(0)),
                      name(schemeByte(t.other))));
            tcheck(seatSees(0, t.other) == Gamepad && seatSees(1, 0) == mine,
                   va("each client has the other's: seat 1's of seat 2 %s, seat 2's of seat 1 %s",
                      name(seatSees(0, t.other)),
                      name(seatSees(1, 0))));
            if (t.vr)
            {
                tfinish(); // (seat 2 plays headless in a headset: no markers of its own drawn)
                break;
            }
            const Drawn::Entry* e = entryOf(1, 0);
            tcheck(e && e->scheme == KeyboardMouse,
                   va("seat 2's marker of seat 1: the keyboard and mouse icon (%s)", e ? name(e->scheme) : "no marker"));
            // (a spare pad: pad 1, the lowest no seat has, seat 1's; its left stick pushed: his device now a gamepad)
            IN_MockPad(1, true);
            IN_MockPadAxes(1, 0.f, -0.6f, 0.f, 0.f);
            tnext();
            break;
        }
        case 11: // seat 1 picks up his pad: his icon a gamepad's, live
            if (iconShows(1, 0, playerscheme::Gamepad, "seat 1 picks up a pad"))
            {
                tcheck(true, "seat 1 picks up a pad: seat 2's marker of him shows the gamepad icon");
                IN_MockPadAxes(1, 0.f, 0.f, 0.f, 0.f);
                IN_MockPad(1, false);
                tnext();
            }
            break;
        case 12: // the pad gone: the keyboard and mouse again
            if (iconShows(1, 0, playerscheme::KeyboardMouse, "seat 1's pad gone"))
            {
                tcheck(true, "seat 1's pad gone: seat 2's marker of him shows the keyboard and mouse icon again");
                Cvar_SetQuick(&vr_coop_markers_icons, "0");
                tnext(4);
            }
            break;
        case 13: // vr_coop_markers_icons 0
        {
            const Drawn::Entry* e = entryOf(0, t.other);
            tcheck(e && e->scheme == 0,
                   va("vr_coop_markers_icons 0: no icon (%s)", e ? playerscheme::name(e->scheme) : "no marker"));
            Cvar_SetQuick(&vr_coop_markers_icons, "1");
            IN_MockPad(1, true);
            IN_MockPad(2, true);
            Cbuf_AddText("seat_join 1\nseat_join 2\n");
            tnext();
            break;
        }
        case 14: // the 4-seat grid
            if (seatSignedOn(2) && seatSignedOn(3))
            {
                int found = 0;
                for (int i = 1; i < svs.maxclients && found < 2; i++)
                {
                    if (i != t.other && inGame(svs.clients[i]))
                    {
                        t.extra[found++] = i;
                    }
                }
                tcheck(found == 2, "seats 3 and 4 joined");
                const bool a = seenSpot(0.f, t.spot), b = seenSpot(-15.f, t.extraSpot[0]),
                           c = seenSpot(15.f, t.extraSpot[1]);
                tcheck(a && b && c, "spots in front of seat 1 for the three");
                setSeatColours(true); // (fxhsl: each seat its own saturation and lightness)
                tnext(36);
            }
            else if (t.frames > 1000)
            {
                tcheck(false, "seats 3 and 4 joined: timed out");
                tfinish();
            }
            break;
        case 15:
        {
            bool all = true;
            for (int s = 0; s < MAX_SPLITSEATS; s++)
            {
                all = all && drawn[s].count == 3;
            }
            int right = 0, total = 0; // (fxhsl: and their colours come: sent with the places, vr_coop_markers_sendhz)
            if ((all && gridColoursIn(right, total)) || t.frames > testGiveUp)
            {
                for (int s = 0; s < MAX_SPLITSEATS; s++)
                {
                    tcheck(drawn[s].count == 3, va("the grid: seat %d draws 3 markers (%d)", s + 1, drawn[s].count));
                }
                int seen = 0;
                for (int i = 0; i < drawn[0].count; i++)
                {
                    seen += drawn[0].entries[i].kind == Kind::Seen ? 1 : 0;
                }
                tcheck(seen == 3, va("the grid: seat 1 sees the three (%d seen)", seen));
                bool apart = drawn[0].count == 3;
                for (int i = 0; apart && i < 3; i++)
                {
                    apart = glm::length(drawn[0].entries[i].rgb - drawn[0].entries[(i + 1) % 3].rgb) > 0.1f;
                }
                tcheck(apart, "the grid: the three in colours of their own");
                gridHues();
                shot();
                tnext(3);
            }
            break;
        }
        case 16: // clothhue: seat 1 draws the three's clothes in their colours; then a 2v2 team game
        {
            int dyed = 0;
            for (const int k : {t.other, t.extra[0], t.extra[1]})
            {
                dyed += clothesIn(k, nullptr) ? 1 : 0;
            }
            if (dyed == 3 || t.frames > testGiveUp)
            {
                tcheck(dyed == 3, va("clothhue: seat 1 draws the three's clothes dyed their own colours (%d of 3)", dyed));
                // (the server's team game: seats 1 and 2 red, 3 and 4 blue, set as its "color" command sets them)
                Cvar_SetQuick(&deathmatch, "1");
                Cvar_SetQuick(&teamplay, "1");
                setTeamRow(0, 4);
                setTeamRow(t.other, 4);
                setTeamRow(t.extra[0], 13);
                setTeamRow(t.extra[1], 13);
                tnext();
            }
            break;
        }
        case 17:
        {
            const int rows[4]{4, 4, 13, 13};
            const int slots[4]{0, t.other, t.extra[0], t.extra[1]};
            if ((teamRight(slots, rows, false) && t.frames > 36) || t.frames > testGiveUp)
            {
                (void)teamRight(slots, rows, true);
                shot();
                tnext(3); // (the screenshot taken before anything changes)
            }
            break;
        }
        case 18:
            setTeamRow(t.other, 13); // (seat 2 changes team)
            tnext();
            break;
        case 19:
        {
            const int rows[4]{4, 13, 13, 13};
            const int slots[4]{0, t.other, t.extra[0], t.extra[1]};
            if ((teamRight(slots, rows, false) && t.frames > 36) || t.frames > testGiveUp)
            {
                (void)teamRight(slots, rows, true);
                shot();
                tnext(3);
            }
            break;
        }
        case 20: // (the team game over)
            Cvar_SetQuick(&teamplay, "0");
            Cvar_SetQuick(&deathmatch, "0");
            tnext();
            break;
        case 21:
        {
            int own = 0;
            for (int s = 0; s < MAX_SPLITSEATS; s++)
            {
                CL_SeatSet(s);
                const playercolour::Colour d = playercolour::ownDrawn(), o = playercolour::own();
                own += !playercolour::teamGame() && d.hue == o.hue && d.saturation == o.saturation ? 1 : 0;
            }
            CL_SeatSet(0);
            if (own == MAX_SPLITSEATS || t.frames > testGiveUp)
            {
                tcheck(own == MAX_SPLITSEATS,
                       va("clothhue: the team game over: every seat's own colour again, its settings kept (%d of 4)", own));
                setSeatColours(false); // (the far pair: seats 3 and 4 hue 0 and 120, as made: 120 degrees apart)
                for (int s = 2; s <= 3; s++)
                {
                    const qvr::seat::Scope in(qvr::seat::at(s));
                    Cvar_SetValueQuick(&vr_player_hue, s == 2 ? 0.f : 120.f);
                }
                t.farYaw      = -1.f;
                t.yawWas      = cl.viewangles[YAW];
                t.meWas       = slotEdict(0) ? vecOf(slotEdict(0)->v.origin) : glm::vec3{0.f};
                t.extraWas[0] = t.extraSpot[0];
                t.extraWas[1] = t.extraSpot[1];
                tnext();
            }
            break;
        }
        case 22: // clothhue: two players 120 degrees of hue apart, 20 m from seat 1 (in the map's light), told apart
        {
            if (t.farYaw < 0.f)
            {
                FarPlace f;
                if (!farPlace(f))
                {
                    tcheck(false, "clothhue: two spots 20 m from a place in the map, in its sight (none)");
                    tnext(3);
                    break;
                }
                t.far[0]       = f.me;
                t.far[1]       = f.a;
                t.farYaw       = f.yaw;
                t.farLight     = f.light;
                t.extraSpot[0] = f.a;
                t.extraSpot[1] = f.b;
            }
            pin(0, t.far[0]);                // (seat 1 there,
            cl.viewangles[YAW]   = t.farYaw; // looking at them)
            cl.viewangles[PITCH] = 0.f;
            const playercolour::Colour red{0.f, 1.f, 0.5f}, green{120.f, 1.f, 0.5f};
            if ((clothesIn(t.extra[0], &red) && clothesIn(t.extra[1], &green) && t.frames > 36) || t.frames > testGiveUp)
            {
                const float dist = glm::length(t.far[1] - t.far[0]) / 26.25f;
                tcheck(clothesIn(t.extra[0], &red) && clothesIn(t.extra[1], &green) && dist >= 19.5f,
                       va("clothhue: seat 1 draws seat 3 (hue 0) and seat 4 (hue 120) %.1f m away (light %d, the map's "
                          "darkest such place) in their own clothes colours (the screenshot: told apart)",
                          static_cast<double>(dist),
                          t.farLight));
                shot();
                tnext(3);
            }
            break;
        }
        case 23:
            pin(0, t.meWas);
            cl.viewangles[YAW] = t.yawWas; // (back to the three, seat 3 where he was)
            t.extraSpot[0]     = t.extraWas[0];
            t.extraSpot[1]     = t.extraWas[1];
            Cbuf_AddText(va("vr_hurt 110 %d\n", t.other)); // (seat 2 killed whole: his dead body)
            tnext(3);
            break;
        case 24: // clothhue: seat 2's dead body keeps his colour (seat 1 draws it so)
        {
            const edict_t* dead = slotEdict(t.other);
            const bool     down = dead && dead->v.health <= 0.f;
            if ((down && t.frames > 36 && clothesIn(t.other, nullptr)) || t.frames > testGiveUp)
            {
                tcheck(down && clothesIn(t.other, nullptr),
                       va("clothhue: seat 2 dead (health %.0f): seat 1 draws his body's clothes in his colour still",
                          dead ? static_cast<double>(dead->v.health) : 0.0));
                shot();
                tnext(3);
            }
            break;
        }
        default:
            tfinish();
            break;
    }
    CL_SeatSet(was);
}

// splitmenu2 (his words 2026-11-30: markers in the player effects hue; "make every splitscreen seat have a different
// starting hue by default"): the four seats' hues are seat 1's and then a quarter of the wheel on each (their own, not
// seat 1's); each seat's marker of a player is in that player's hue (as sent with his place: 2 degrees a step); the
// server's slot has the colours made from it (shirt and trousers: the scoreboards, the team).
void gridHues()
{
    float hues[MAX_SPLITSEATS]{};
    for (int s = 0; s < MAX_SPLITSEATS; s++)
    {
        const qvr::seat::Scope in(qvr::seat::at(s));
        hues[s] = vr_player_hue.value;
    }
    bool spread = true;
    for (int s = 1; s < MAX_SPLITSEATS; s++)
    {
        const int want = (static_cast<int>(hues[0] + 0.5f) + 90 * s) % 360;
        spread         = spread && static_cast<int>(hues[s] + 0.5f) == want && qvr::seat::lookOwns(s, &vr_player_hue);
    }
    tcheck(spread,
           va("the seats' own starting hues, a quarter of the wheel apart: %.0f %.0f %.0f %.0f",
              hues[0],
              hues[1],
              hues[2],
              hues[3]));
    int right = 0, total = 0, coloured = 0, slots = 0;
    gridColoursIn(right, total);
    tcheck(total == 12 && right == total,
           va("the grid: every marker in its player's own colour, his hue, saturation and lightness (%d of %d)", right, total));
    for (int s = 0; s < MAX_SPLITSEATS; s++)
    {
        for (int slot = 0; slot < svs.maxclients; slot++)
        {
            const client_t& c = svs.clients[slot];
            if (c.active && c.netconnection && NET_QSocketLocalSeat(c.netconnection) == s)
            {
                slots++;
                coloured += c.colors == playercolour::coloursOf({hues[s], gridSat[s], gridLight[s]}) ? 1 : 0;
            }
        }
    }
    tcheck(slots == 4 && coloured == slots,
           va("the grid: each player's shirt and trousers made from his colour (%d of %d slots; rows %d %d %d %d)",
              coloured,
              slots,
              playercolour::rowOf({hues[0], gridSat[0], gridLight[0]}),
              playercolour::rowOf({hues[1], gridSat[1], gridLight[1]}),
              playercolour::rowOf({hues[2], gridSat[2], gridLight[2]}),
              playercolour::rowOf({hues[3], gridSat[3], gridLight[3]})));
    // (fxhsl: each seat's own colour reaches its own effects: the crosshair as hue::shade makes it of the seat's three)
    int own = 0;
    for (int s = 0; s < MAX_SPLITSEATS; s++)
    {
        const qvr::seat::Scope in(qvr::seat::at(s));
        const glm::vec3        want = hue::shade(hues[s], 1.f, 1.f, gridSat[s], gridLight[s]);
        own += hue::follows(vr_crosshair_hue) && glm::length(hue::color(vr_crosshair_hue, 1.f, 1.f) - want) < 1e-5f ? 1 : 0;
    }
    tcheck(own == MAX_SPLITSEATS, va("the grid: each seat's own effects in its own colour (%d of 4)", own));
}

// fxhsl: each seat's marker of a player is in that player's colour as sent with his place (hue 2 degrees a step,
// saturation and lightness as their bytes); `right` of `total` markers.
bool gridColoursIn(int& right, int& total)
{
    float hues[MAX_SPLITSEATS]{};
    for (int s = 0; s < MAX_SPLITSEATS; s++)
    {
        const qvr::seat::Scope in(qvr::seat::at(s));
        hues[s] = vr_player_hue.value;
    }
    right = total = 0;
    for (int s = 0; s < MAX_SPLITSEATS; s++)
    {
        for (int i = 0; i < drawn[s].count; i++)
        {
            const int       slot = drawn[s].entries[i].slot;
            const client_t& c    = svs.clients[slot];
            const int       seat = c.netconnection ? NET_QSocketLocalSeat(c.netconnection) : -1;
            if (seat < 0 || seat >= MAX_SPLITSEATS)
            {
                continue;
            }
            const playercolour::Colour sent{playercolour::hueOfByte(static_cast<int>(za::lround(hues[seat] * 0.5f)) % 180),
                                            playercolour::satOfByte(playercolour::satByteOf(gridSat[seat])),
                                            playercolour::lightOfByte(playercolour::lightByteOf(gridLight[seat]))};
            const glm::vec3 want = playercolour::markerRgb(sent);
            const float     d    = glm::length(drawn[s].entries[i].rgb - want);
            right += d < 0.02f ? 1 : 0;
            total++;
            if (d >= 0.02f && coopTest.frames > testGiveUp)
            {
                Con_Printf("%s: seat %d's marker of seat %d: %.2f %.2f %.2f, his colour's %.2f %.2f %.2f\n",
                           testName,
                           s + 1,
                           seat + 1,
                           drawn[s].entries[i].rgb.r,
                           drawn[s].entries[i].rgb.g,
                           drawn[s].entries[i].rgb.b,
                           want.r,
                           want.g,
                           want.b);
            }
        }
    }
    return total == 12 && right == total;
}

void test_f()
{
    coopTest    = CoopTest{};
    coopTest.on = true;
    coopTest.vr = Cmd_Argc() > 1 && !ZA_STRCMP(Cmd_Argv(1), "vr");
    Cvar_SetQuick(&vr_coop_markers, "1");
    Cvar_SetQuick(&vr_coop_markers_hidden, "1");
    Con_Printf("%s: started (%s)\n", testName, coopTest.vr ? "headset" : "flatscreen");
}
