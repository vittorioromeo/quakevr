// (review H2) Streamed action `a` submitted: the host's at once; a remote client's at most one each remoteStreamGap,
// the newest held back meanwhile (flushStream). Sent every frame, a remote physgun's moves emptied his commands' budget
// on the server (VR_ClientCommandBudget: 32 a second) in about a second, and the rest were dropped, his DragEnd among
// them (the prop pinned for good). False: served here and refused.
[[nodiscard]] bool stream(Stream& s, const toolact::Action& a)
{
    s.last = a;
    if (!toolact::hosting() && realtime - s.sentAt < remoteStreamGap)
    {
        s.pending = true;
        return true;
    }
    s.pending               = false;
    s.sentAt                = realtime;
    const toolact::Result r = toolact::submit(a);
    return r.ok || r.sent;
}

// The stream's held back action sent (`due`: only once its gap has passed).
void flushStream(Stream& s, bool due = false)
{
    if (!s.pending || (due && realtime - s.sentAt < remoteStreamGap))
    {
        return;
    }
    s.pending = false;
    s.sentAt  = realtime;
    (void)toolact::submit(s.last);
}

void dragStart(int num)
{
    if (toolact::hosting())
    {
        // (The host's seat resolves at once, as the server will: its previews right away. A remote client holds what
        // it aimed at until the DragStart's reply names what the server took: replied::dragStart.)
        num = resolved(num);
        if (!num)
        {
            return;
        }
    }
    EntityRead r;
    if (!readEntity(num, r))
    {
        return;
    }
    Drag& d              = tg().drag;
    d                    = {};
    d.num                = num;
    d.prop               = r.prop;
    d.ragdoll            = r.ragdoll;
    d.distance           = tg().aim.targetDistance;
    const glm::vec3 grab = tg().aim.from + tg().aim.dir * d.distance;
    d.offset             = r.origin - grab;
    d.angles             = r.angles;
    d.last               = d.ragdoll ? grab : r.origin;
    throwing::pointReset();
    d.brush    = r.brush;
    d.hand0    = held::axesFromAngles(&tg().handRot[0], true);
    d.handYaw  = tg().handRot.y;
    d.handTurn = 0.f;
    d.axes0    = held::axesFromAngles(&r.angles[0], d.brush);
    d.since    = toolact::hosting() ? hostedTime() : replicaTime();
    if (d.ragdoll)
    {
        d.part = partAt(num, grab);
    }
    tg().moveStream.pending = false; // (a lost hold's last move: not sent after this one's start)
    toolact::Action a;
    a.op        = toolact::Op::DragStart;
    a.num       = num;
    a.a         = tg().aim.from;
    a.b         = tg().aim.dir;
    a.distance  = d.distance;
    a.range     = tg().aim.worldDistance;
    tg().sentTo = tg().sentAngles = tg().sentPoint = glm::vec3{1e30f};
    const toolact::Result res                      = toolact::submit(a);
    if (!res.ok && !res.sent)
    {
        d = {}; // (served here and refused: nothing held)
        return;
    }
    // Served here: where the spring pulls (its part's point, past the beam's), for the throw's swing and the status.
    d.along = res.ok ? res.value : 0.f;
    d.last += tg().aim.dir * d.along;
}

void dragEnd(bool freeze)
{
    Drag& d = tg().drag;
    if (!d.num)
    {
        return;
    }
    toolact::Action a;
    flushStream(tg().moveStream); // (its last move first: let go where the beam had it)
    a.op   = toolact::Op::DragEnd;
    a.num  = d.num;
    a.kind = freeze ? 1 : 0;
    // Let go: with the beam's swing, sampled as a hand's (smoothed as a hand's throw: throwing::pointEstimate).
    a.a = throwing::capPhysgun(throwing::pointEstimate(d.clock).vel);
    d   = {};
    (void)toolact::submit(a);
}

void dragFrame(float dt)
{
    Drag&      d = tg().drag;
    EntityRead r;
    if (!d.num)
    {
        return;
    }
    if (!tg().aim.valid)
    {
        // (review H3) No aim this frame (the hand's tracking lost): the hold kept, where it is (no move sent), till the
        // aim is back or the trigger is let go (its DragEnd). Dropped here without one, the server kept it pinned.
        return;
    }
    if (!readEntity(d.num, r))
    {
        dragEnd(false); // (gone from this client's view: the server's hold ended too, not left pinned)
        return;
    }
    glm::vec3 fwd, right;
    levelAxes(tg().aim.dir, fwd, right);
    const glm::vec3 grab   = tg().aim.from + tg().aim.dir * za::max(d.distance, 16.f);
    const glm::vec3 point  = grab + right * d.slide.x + glm::vec3{0.f, 0.f, d.slide.y};
    const auto      follow = [dt](const glm::vec3& to)
    {
        Drag& d = tg().drag;
        if (dt > 0.f)
        {
            // Its swing, sampled as a hand's: the throw on letting go is smoothed as a hand's (throwing::pointEstimate).
            d.clock += static_cast<double>(dt);
            throwing::pointSample(d.clock, to, (to - d.last) / dt);
        }
        d.last = to;
    };
    // The move sent when it moved (a remote client's reliable stream carries no still frames).
    const auto move = [&point](const glm::vec3& to, const glm::vec3& angles)
    {
        constexpr float still = 0.01f;
        if (!toolact::hosting() && glm::length(to - tg().sentTo) < still &&
            glm::length(angles - tg().sentAngles) < still && glm::length(point - tg().sentPoint) < still)
        {
            return true;
        }
        tg().sentTo     = to;
        tg().sentAngles = angles;
        tg().sentPoint  = point;
        toolact::Action a;
        a.op  = toolact::Op::DragMove;
        a.num = tg().drag.num;
        a.a   = to;
        a.b   = tg().aim.dir;
        a.c   = angles;
        a.d   = point;
        return stream(tg().moveStream, a);
    };
    flushStream(tg().moveStream, true); // (a move held back, the beam still since: sent once its gap has passed)
    if (d.ragdoll)
    {
        // A ragdoll: its spring's target the beam's point (the sticks' moves on it); nothing turns it.
        if (!move(point, d.angles))
        {
            Con_Printf("toolgun: physgun lost %d (its ragdoll gone)\n", d.num);
            d = {};
            return;
        }
        follow(point + tg().aim.dir * d.along);
        return;
    }
    // X/A held: its angles snap to whole steps of vr_toolgun_snap degrees; let go, the snap is kept (baked into the turn).
    const float step = tg().adjust ? vr_toolgun_snap.value : 0.f;
    if (step <= 0.f && d.snapped)
    {
        d.stickTurn = d.snapFix * d.stickTurn;
        d.turn += d.snapDelta;
    }
    d.snapped       = step > 0.f;
    d.snapFix       = glm::mat3{1.f};
    d.snapDelta     = glm::vec3{0.f};
    const auto snap = [step](float& a)
    {
        if (step > 0.f)
        {
            a = za::round(a / step) * step;
        }
    };
    d.handTurn += za::remainder(tg().handRot.y - d.handYaw, 360.f) * handTurnWeight(tg().handRot.x);
    d.handYaw = tg().handRot.y;
    glm::vec3 to;
    float     angles[3];
    if (vr_toolgun_physgun_wrist.value != 0.f)
    {
        // Turned as the hand turns since it was taken (its offset from the beam's point too: as if on a skewer), the
        // sticks' turn on top; the body's turn turns the hand, so it turns with you.
        const glm::mat3 hand = held::axesFromAngles(&tg().handRot[0], true);
        glm::mat3       turn = d.stickTurn * hand * glm::transpose(d.hand0);
        held::anglesFromAxes(turn * d.axes0, angles, d.brush);
        if (!d.prop)
        {
            // A monster or a pickup only turns about the up axis (tilted, a monster would walk on so): as the hand's
            // way turns (not its twist), and the sticks' yaw.
            angles[0]             = d.angles.x;
            angles[1]             = d.angles.y + d.handTurn + d.turn.y;
            angles[2]             = d.angles.z;
            const float unsnapped = angles[1];
            snap(angles[1]);
            d.snapDelta.y = angles[1] - unsnapped;
            turn = glm::mat3_cast(glm::angleAxis(glm::radians(angles[1] - d.angles.y), glm::vec3{0.f, 0.f, 1.f}));
        }
        else if (step > 0.f)
        {
            for (float& a : angles)
            {
                snap(a);
            }
            const glm::mat3 unsnapped = turn;
            turn                      = held::axesFromAngles(angles, d.brush) * glm::transpose(d.axes0);
            d.snapFix                 = turn * glm::transpose(unsnapped);
        }
        to = grab + turn * d.offset;
    }
    else
    {
        const glm::quat spin = glm::angleAxis(glm::radians(d.turn.y), glm::vec3{0.f, 0.f, 1.f});
        to                   = grab + spin * d.offset;
        for (int k = 0; k < 3; k++)
        {
            angles[k] = d.angles[k] + d.turn[k];
            snap(angles[k]);
            d.snapDelta[k] = angles[k] - (d.angles[k] + d.turn[k]);
        }
    }
    to += right * d.slide.x + glm::vec3{0.f, 0.f, d.slide.y};
    if (!move(to, glm::vec3{angles[0], angles[1], angles[2]}))
    {
        d = {};
        return;
    }
    follow(to);
}

// The prop's drawn box (its model's bounds scaled about model_scale_origin, turned with it) into `g`. False: not a
// prop with a model.
[[nodiscard]] bool gizmoBox(int num, Gizmo& g)
{
    PropRead p;
    if (!readProp(num, p))
    {
        return false;
    }
    const qmodel_t* m = p.model;
    const glm::vec3 k = p.scale, o = p.scaleOrigin;
    const glm::vec3 lo = o + (geom::vec(m->mins) - o) * k;
    const glm::vec3 hi = o + (geom::vec(m->maxs) - o) * k;
    g.num              = num;
    g.axes             = held::axesFromAngles(&p.angles[0], m->type == mod_brush);
    g.half             = (hi - lo) * 0.5f;
    g.centre           = p.origin + g.axes * ((lo + hi) * 0.5f);
    return true;
}

// Handle `h`'s way from the centre (unit, world) and its point.
[[nodiscard]] glm::vec3 handleLocal(int h)
{
    if (h < 6)
    {
        glm::vec3 v{0.f};
        v[h / 2] = (h & 1) ? 1.f : -1.f;
        return v;
    }
    const int c = h - 6;
    return glm::vec3{(c & 1) ? 1.f : -1.f, (c & 2) ? 1.f : -1.f, (c & 4) ? 1.f : -1.f};
}

[[nodiscard]] glm::vec3 handlePoint(const Gizmo& g, int h)
{
    return g.centre + g.axes * (handleLocal(h) * g.half);
}

// The handle nearest the aim's line, within reach of it (a few units, more far away); -1 none.
[[nodiscard]] int aimedHandle(const Gizmo& g)
{
    int   best    = -1;
    float bestOff = 1e30f;
    for (int h = 0; h < 14; h++)
    {
        const glm::vec3 p     = handlePoint(g, h);
        const float     along = glm::dot(p - tg().aim.from, tg().aim.dir);
        if (along <= 0.f)
        {
            continue;
        }
        const float off = glm::length(p - (tg().aim.from + tg().aim.dir * along));
        if (off < 2.5f + along * 0.03f && off < bestOff)
        {
            bestOff = off;
            best    = h;
        }
    }
    return best;
}

// The scale tool's new scale on `num` (toolsync: the Scale action; applyScale serves it).
void setScale(int num, const glm::vec3& k)
{
    Stream& s = tg().scaleStream;
    if (!toolact::hosting() && s.last.op == toolact::Op::Scale && s.last.num == num && s.last.a == k)
    {
        return; // (a remote client's: unchanged, not sent again)
    }
    toolact::Action a;
    a.op  = toolact::Op::Scale;
    a.num = num;
    a.a   = k;
    (void)stream(s, a);
}

void scaleFrame()
{
    Gizmo& g = tg().gizmo;
    // (review H2) A remote client's scale held back: sent once its gap has passed, or as the handle is let go.
    flushStream(tg().scaleStream, g.held >= 0);
    const int num = g.held >= 0 ? g.num : tg().aim.target;
    Gizmo     now = g;
    if (!gizmoBox(num, now))
    {
        g = {};
        return;
    }
    now.hover = now.held >= 0 ? now.held : aimedHandle(now);
    g         = now;
    if (g.held >= 0)
    {
        const float along = glm::dot(tg().aim.from + tg().aim.dir * g.reach0 - g.centre0, g.way0);
        if (za::fabs(g.along0) > 0.5f)
        {
            const float r = za::clamp(along / g.along0, 0.05f, 20.f);
            glm::vec3   k = g.scale0 * r;
            if (g.held < 6 && vr_toolgun_scale_uniform.value == 0.f)
            {
                k             = g.scale0;
                k[g.held / 2] = g.scale0[g.held / 2] * r; // (one face: along its axis alone)
            }
            setScale(num, k);
        }
    }
}

void scaleGrab()
{
    Gizmo& g = tg().gizmo;
    if (g.num <= 0 || g.hover < 0)
    {
        return;
    }
    g.held                 = g.hover;
    g.scale0               = propScale(g.num);
    const glm::vec3 handle = handlePoint(g, g.held);
    g.centre0              = g.centre;
    g.way0   = glm::length(handle - g.centre) > 1e-3f ? glm::normalize(handle - g.centre) : glm::vec3{0.f, 0.f, 1.f};
    g.along0 = glm::dot(handle - g.centre, g.way0);
    g.reach0 = glm::length(handle - tg().aim.from);
}

void drawGizmo(const Gizmo& g)
{
    if (g.num <= 0)
    {
        return;
    }
    // Its edges orange, its handles squares: the faces' cyan, the corners' white, the one aimed at (or held) large and
    // orange, glowing.
    const glm::vec4 edge{1.f, 0.55f, 0.1f, 1.f};
    for (int a = 0; a < 8; a++)
    {
        for (int bit = 1; bit < 8; bit <<= 1)
        {
            const int b = a | bit;
            if (b != a)
            {
                lines::line(handlePoint(g, 6 + a), handlePoint(g, 6 + b), 0.3f, edge, edge);
            }
        }
    }
    for (int h = 0; h < 14; h++)
    {
        const glm::vec3 p = handlePoint(g, h);
        if (h == g.hover)
        {
            lines::point(p, 3.f, glm::vec4{1.f, 0.4f, 0.1f, 1.f});
            lines::glowPoint(p, 5.f, glm::vec4{1.f, 0.5f, 0.1f, 0.8f});
            continue;
        }
        lines::point(p, 1.6f, h < 6 ? glm::vec4{0.3f, 0.9f, 1.f, 1.f} : glm::vec4{1.f, 1.f, 1.f, 1.f});
    }
}

// ---------------------------------------------------------------------------------------------------------------------
// Joints.

void jointShot(int num, const glm::vec3& at, const glm::vec3& normal)
{
    EntityRead r;
    if (!readEntity(num, r))
    {
        return;
    }
    const char* name = "";
    if (toolact::hosting())
    {
        name = entityName(num);
        if (!r.prop)
        {
            Con_Printf("toolgun: %s is not a physics prop\n", name);
            return;
        }
    }
    toolact::Action a;
    a.num = num;
    if (jointChoice() == static_cast<int>(box3d::ToolJoint::Count))
    {
        a.op            = toolact::Op::Unjoin;
        tg().jointFirst = 0;
        (void)toolact::submit(a);
        return;
    }
    EntityRead first;
    if (!tg().jointFirst || tg().jointFirst == num || !readEntity(tg().jointFirst, first))
    {
        tg().jointFirst = num;
        tg().jointLocal = glm::transpose(held::axesFromAngles(&r.angles[0], false)) * (at - r.origin);
        Con_Printf("toolgun: joint from %d %s\n", num, name);
        return;
    }
    a.op            = toolact::Op::Joint;
    a.num2          = tg().jointFirst;
    a.kind          = jointChoice();
    a.a             = first.origin + held::axesFromAngles(&first.angles[0], false) * tg().jointLocal;
    a.b             = at;
    a.c             = normal;
    tg().jointFirst = 0;
    (void)toolact::submit(a);
}

// ---------------------------------------------------------------------------------------------------------------------
// The sticks: always while the physgun holds something, else with X/A held.

// (vr_deadzone's, as the menus' and turning's: past it rescaled from 0; round 23, his decision D5: was a fixed 0.15,
// the push kept as it was past it.)
[[nodiscard]] float deadzone(float v)
{
    return qvr::input::stickAxis(v);
}

// The physgun holds something: both sticks are its (no X/A needed), and stick presses do nothing.


void sticksFrame(float dt)
{
    // (Flatscreen play's mouse with the adjust key held, gathered since the last frame: flatNudge.)
    const float     flatPush = za::exchange(tg().flatPush, 0.f), flatTurn = za::exchange(tg().flatTurn, 0.f);
    const glm::vec2 flatSlide = za::exchange(tg().flatSlide, glm::vec2{0.f});
    if (!(adjustTakesSticks() || physgunHolds()) || tg().hand < 0 || key_dest != key_game)
    {
        return;
    }
    const glm::vec2 gun = tg().stick[tg().hand], other = tg().stick[1 - tg().hand];
    const float     move = vr_toolgun_move_speed.value * dt, spin = vr_toolgun_turn_speed.value * dt;
    const int       axis = za::clamp(static_cast<int>(vr_toolgun_turn_axis.value), 0, 2);
    const float     push = deadzone(gun.y) * move + flatPush, turn = -deadzone(gun.x) * spin + flatTurn;
    const float     side = deadzone(other.x) * move + flatSlide.x, lift = deadzone(other.y) * move + flatSlide.y;
    // (The scale tool's rate: the stick's share a second; the flat mouse's push as 1% a unit.)
    const float scaleBy = deadzone(gun.y) * dt + flatPush * 0.01f;
    switch (currentTool())
    {
        case Tool::Physgun:
            if (tg().drag.num)
            {
                tg().drag.distance = za::max(tg().drag.distance + push, 16.f);
                tg().drag.slide += glm::vec3{side, lift, 0.f};
                tg().drag.turn[axis] += turn;
                if (turn != 0.f)
                {
                    // (the wrist's way: about the world's up, or the gun's level right or forward)
                    glm::vec3 fwd, right;
                    levelAxes(tg().aim.dir, fwd, right);
                    const glm::vec3 about = axis == 1 ? glm::vec3{0.f, 0.f, 1.f} : axis == 0 ? right : fwd;
                    tg().drag.stickTurn = glm::mat3_cast(glm::angleAxis(glm::radians(turn), about)) * tg().drag.stickTurn;
                }
            }
            break;
        case Tool::Scale:
        {
            const int num = tg().gizmo.num;
            if (num > 0 && scaleBy != 0.f && tg().gizmo.held < 0)
            {
                setScale(num, propScale(num) * (1.f + scaleBy));
            }
            break;
        }
        case Tool::Brush:
            toolgun::brushtool::push(push);
            break;
        default:
            // The spawn tool's ghost takes no stick (its hold: ghostHoldFrame); Remove and Joint have none.
            break;
    }
}

// The ghost held by a hand: its offsets follow that hand's translation (1:1, along the gun's level forward, right and
// up, so walking carries it with the aim), its yaw follows the gun hand's way (ghostTurnRate times over, the ghost fixed
// where it stood meanwhile: GhostHold). Only the hand's movement counts, from
// the moment its A/X was pressed: its place then, and its rotation, move the ghost nothing.
// The turn is the gun hand's A/X held (tg.adjust, as for the other tools) while the ghost shows, decided each frame: a
// tool change with A/X still held hands it to the next tool's sticks (and the stick press keeps going back), and a
// ghost that shows up under a held A/X starts turning from the hand's way then.
void ghostHoldFrame(const hands::State& s, float dt)
{
    const bool  turning    = tg().adjust && tg().hand >= 0 && key_dest == key_game && ghostShowing();
    const bool  wasTurning = turning && gh().ghostHold.turn == tg().hand;
    const float before     = gh().ghostHold.yaw;
    gh().ghostHold.turn    = turning ? tg().hand : -1;
    // Turning fixes the ghost where it stands at the press (updateGhost); let go, it follows the aim again.
    if (!turning)
    {
        gh().ghostHold.fixed = false;
    }
    else if (!gh().ghostHold.fixed)
    {
        gh().ghostHold.fixed = true;
        gh().ghostHold.point = ghostPoint(tg().aim);
        gh().ghostHold.dir   = tg().aim.dir;
    }
    // The hand's yaw in the play space: the player's own turn (the stick's, still the player's) turns the ghost
    // nothing. (Kept current while not turning, so the turn does not jump when it starts.)
    gh().ghostHold.yaw = tg().handRot.y - s.turnYaw;
    if (dt <= 0.f || key_dest != key_game || !ghostShowing())
    {
        return;
    }
    if (gh().ghostHold.move >= 0 && s.valid)
    {
        glm::vec3 fwd, right;
        levelAxes(ghostDir(), fwd, right);
        const glm::vec3 gone = s.vel[gh().ghostHold.move] * dt * units::metresToUnits(); // metres a second in Quake axes,
        // without the player's own (hands::State::vel is metres: the offsets are units)
        // The offsets are components along the gun's level way, not a world vector: add the components.
        tg().offset += glm::vec3{glm::dot(gone, fwd), glm::dot(gone, right), gone.z};
        gh().ghostHold.seen += gone;
    }
    if (wasTurning)
    {
        const float turned = za::remainder(gh().ghostHold.yaw - before, 360.f) * handTurnWeight(tg().handRot.x) *
                             ghostTurnRate;
        tg().turn.y += turned;
    }
}
