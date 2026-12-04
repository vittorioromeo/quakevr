// vr_toolgun_physgun.inc -- the toolgun's physgun (drag, freeze), the scale tool's gizmo, joints and the sticks' moves.
// Split from vr_toolgun.cpp (a move): included where it was, so it shares that file's (anonymous-namespace) state.

// ---------------------------------------------------------------------------------------------------------------------
// The physgun (toolsync: the seat holds, aims and moves; DragStart, DragMove and DragEnd change the game, served).

// What the seat reads of an entity it aims at: the server's own when it hosts, else its client's copy (a remote
// client: no props' or ragdolls' flags, so it holds anything as a monster is held, turned about up only).
struct EntityRead
{
    glm::vec3 origin{0.f}, angles{0.f};
    bool      brush{false}, prop{false}, ragdoll{false};
};

[[nodiscard]] bool readEntity(int num, EntityRead& r)
{
    if (toolact::hosting())
    {
        const progs::ServerVm vm;
        if (num <= 0 || num >= qcvm->num_edicts || EDICT_NUM(num)->free)
        {
            return false;
        }
        edict_t* e   = EDICT_NUM(num);
        r.origin     = geom::vec(e->v.origin);
        r.angles     = geom::vec(e->v.angles);
        const int mi = static_cast<int>(e->v.modelindex);
        r.brush      = mi > 0 && mi < MAX_MODELS && sv.models[mi] && sv.models[mi]->type == mod_brush;
        r.prop       = isRigidProp(e);
        r.ragdoll    = !r.prop && box3d::isRagdoll(num);
        return true;
    }
    if (num <= 0 || num >= cl.num_entities || !cl_entities[num].model)
    {
        return false;
    }
    const entity_t& ce = cl_entities[num];
    r.origin           = geom::vec(ce.origin);
    r.angles           = geom::vec(ce.angles);
    r.brush            = ce.model->type == mod_brush;
    return true;
}

// The server's hold of each player's physgun (seat-shared: the server's, by client slot), and the actor's.
struct ServerDrag
{
    int num{0};
    int asked{0}; // (systool) the entity the seat aimed at (a ladder's rail: `num` the ladder; its DragEnd may name it)
    bool  prop{false};
    bool  ragdoll{false};
    bool  writes{false}; // (systool) its holder may write permanent entries (permanentWrites: the host's players)
    float along{0.f};    // a ragdoll's: its grab's distance past the aim's (the spring's target that much further out)
};
// seat-shared: the server's, by client slot
ServerDrag serverDrags[MAX_SCOREBOARD];

// (systool, sysaudit Toolgun 2) The server's one "who holds this": the player whose physgun holds entity `num`, else
// whose hand holds it (null: nobody). The first to take it keeps it: another player's tool action on it (a physgun's
// take, a scale, a remove, a joint) is refused while he holds it. The server's VM current.
[[nodiscard]] edict_t* holderOf(int num)
{
    if (num <= 0)
    {
        return nullptr;
    }
    for (int slot = 0; slot < svs.maxclients && slot < MAX_SCOREBOARD; slot++)
    {
        if (svs.clients[slot].active && svs.clients[slot].edict && serverDrags[slot].num == num)
        {
            return svs.clients[slot].edict;
        }
    }
    for (int slot = 0; slot < svs.maxclients; slot++)
    {
        edict_t* const p = svs.clients[slot].active ? svs.clients[slot].edict : nullptr;
        for (const int ofs : {fields().mainhand_held, fields().offhand_held})
        {
            const int held = p && ofs >= 0 ? fieldInt(p, ofs) : 0;
            if (held > 0 && NUM_FOR_EDICT(PROG_TO_EDICT(held)) == num)
            {
                return p;
            }
        }
    }
    return nullptr;
}

bool heldByOther(int num, const char* what)
{
    edict_t* const h = holderOf(num);
    if (!h || h == toolact::actor())
    {
        return false;
    }
    Con_Printf("toolgun: %d is held by player %d: not %s\n", num, NUM_FOR_EDICT(h), what);
    return true;
}

// (systool, sysaudit Toolgun 3) What the physgun takes when it is aimed at `num`, the server's for every client: a
// ladder's rail or rung, the ladder (its brushes made again where it is let go); a box of the Brush tool, nothing (0:
// it moves on its grid with the Brush tool). The server's VM current.
[[nodiscard]] int resolveTarget(int num)
{
    if (const int ladder = ladders::ofBrushEntity(num))
    {
        num = ladder;
    }
    if (brushes::ofEntity(num))
    {
        Con_Printf("toolgun: a box moves with the Brush tool (on its grid)\n");
        return 0;
    }
    return num;
}

// The actor's client slot (0 the first; -1 none): its hold here, its ragdoll spring in box3d (one each).
[[nodiscard]] int actorSlot()
{
    edict_t* const p    = toolact::actor();
    const int      slot = p ? NUM_FOR_EDICT(p) - 1 : -1;
    return slot >= 0 && slot < MAX_SCOREBOARD ? slot : -1;
}

[[nodiscard]] ServerDrag* actorDrag()
{
    const int slot = actorSlot();
    return slot >= 0 ? &serverDrags[slot] : nullptr;
}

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
        const progs::ServerVm vm;
        num = resolveTarget(num);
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
    d.since    = toolact::hosting() ? qcvm->time : cl.time;
    if (d.ragdoll)
    {
        const progs::ServerVm vm;
        d.part = box3d::ragdollBone(num, grab); // (the part nearest, for vr_toolgun_status)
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
    a.a = throwing::kindCap(throwing::Kind::Physgun, throwing::pointEstimate(d.clock).vel);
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

// A server hold let go of without its DragEnd (a new DragStart over a lost one, its player left: clientDropped): what
// it held falls from where it is, still, as at a let-go (serve::dragEnd's), a ragdoll off client `slot`'s spring.
void releaseStrandedDrag(const ServerDrag& held, int slot)
{
    TOOLACT_HOST_ONLY("the server ends a hold itself: inside serve::dragStart's action, or its player left");
    if (held.ragdoll)
    {
        box3d::physgunRagdollRelease(slot, glm::vec3{0.f});
        return;
    }
    if (!held.num || held.num >= qcvm->num_edicts || EDICT_NUM(held.num)->free)
    {
        return;
    }
    edict_t* e = EDICT_NUM(held.num);
    e->v.flags = static_cast<float>(static_cast<int>(e->v.flags) & ~FL_ONGROUND);
    VectorCopy(vec3_origin, e->v.velocity);
    VR_FindRadius_MayMove(e); // (findradiusmoving's movers)
    if (held.prop)
    {
        box3d::setPinned(held.num, false);
        setFieldVec(e, fields().vr_spin, glm::vec3{0.f});
    }
    if (held.writes)
    {
        permanent::moved(held.num);
    }
}

// (systool) The DragStart's answer to the seat: what the server holds (0: refused) for the entity it asked (num2), its
// flags (1 a rigid prop, 2 a ragdoll on a spring, 4 a brush model), its origin from the grab's point and its angles,
// a ragdoll's spring past the beam (value). A remote client holds it as the host's seat does (sysaudit Toolgun 5).
void replyDrag(const toolact::Action& a, int num, const ServerDrag* sd)
{
    toolact::Action r;
    r.op   = toolact::Op::DragStart;
    r.num  = num;
    r.num2 = a.num;
    if (num && sd)
    {
        edict_t* const e     = EDICT_NUM(num);
        const int      mi    = static_cast<int>(e->v.modelindex);
        const bool     brush = mi > 0 && mi < MAX_MODELS && sv.models[mi] && sv.models[mi]->type == mod_brush;
        r.flags              = (sd->prop ? 1 : 0) | (sd->ragdoll ? 2 : 0) | (brush ? 4 : 0);
        r.a                  = geom::vec(e->v.origin) - (a.a + a.b * a.distance);
        r.c                  = geom::vec(e->v.angles);
        r.value              = sd->along;
    }
    toolact::reply(r);
}

} // namespace

// DragStart served: the player's physgun takes the entity (a prop pinned; a ragdoll on a spring at the beam's point).
qvr::toolact::Result qvr::toolact::serve::dragStart(const Action& a)
{
    TOOLACT_SERVES();
    ServerDrag* const sd = actorDrag();
    if (!sd || a.num <= svs.maxclients || a.num >= qcvm->num_edicts || EDICT_NUM(a.num)->free)
    {
        replyDrag(a, 0, nullptr);
        return {};
    }
    // (systool) The server's own target (a ladder's rail: the ladder; a box: refused) and its one holder.
    const int num = resolveTarget(a.num);
    if (!num || num <= svs.maxclients || heldByOther(num, "taken"))
    {
        replyDrag(a, 0, nullptr);
        return {};
    }
    edict_t* e = EDICT_NUM(num);
    // A hold this player never let go of (its DragEnd lost): released first, not forgotten pinned or on its spring.
    if (sd->num)
    {
        releaseStrandedDrag(*sd, actorSlot());
    }
    *sd        = {};
    sd->num    = num;
    sd->asked  = a.num;
    sd->writes = permanentWrites();
    sd->prop   = isRigidProp(e);
    if (sd->prop)
    {
        box3d::setPinned(num, true);
    }
    else if (box3d::isRagdoll(num))
    {
        const glm::vec3 grab  = a.a + a.b * a.distance;
        int             part  = box3d::ragdollBone(num, grab);
        float           along = 0.f;
        if (box3d::physgunRagdollGrab(actorSlot(), num, a.a, a.b, a.range, grab, part, along))
        {
            sd->ragdoll = true;
            sd->along   = za::max(along, 16.f) - za::max(a.distance, 16.f);
        }
        Con_Printf("toolgun: physgun holds %d %s's ragdoll by part %d %s at %.0f units\n",
                   num,
                   PR_GetString(e->v.classname),
                   part,
                   sd->ragdoll ? "on a spring" : "by its origin",
                   sd->ragdoll ? za::max(along, 16.f) : a.distance);
        replyDrag(a, num, sd);
        return {true, num, false, sd->along};
    }
    Con_Printf("toolgun: physgun holds %d %s at %.0f units\n", num, PR_GetString(e->v.classname), a.distance);
    replyDrag(a, num, sd);
    return {true, num};
}

// (systool) The seat's side of the DragStart: what the server took, held as the server holds it. A remote client's
// copy has no prop or ragdoll flags (before: every prop held as a monster is, turned about up only) and aimed at a
// ladder's rail it held the rail: now the ladder, as the host's seat does. Refused: let go.
void qvr::toolact::replied::dragStart(const Action& r)
{
    Drag& d = tg().drag;
    if (!d.num || d.num != r.num2)
    {
        return; // (let go meanwhile, or another taken since)
    }
    if (!r.num)
    {
        d = {};
        return;
    }
    d.num     = r.num;
    d.prop    = (r.flags & 1) != 0;
    d.ragdoll = (r.flags & 2) != 0;
    d.brush   = (r.flags & 4) != 0;
    d.offset  = r.a;
    d.angles  = r.c;
    d.axes0   = held::axesFromAngles(&d.angles[0], d.brush);
    d.along   = r.value;
}

// DragMove served: the held entity where the player's beam has it (a ragdoll: its spring's target).
qvr::toolact::Result qvr::toolact::serve::dragMove(const Action& a)
{
    TOOLACT_SERVES();
    ServerDrag* const sd = actorDrag();
    if (!sd || !sd->num || sd->num != a.num || a.num >= qcvm->num_edicts || EDICT_NUM(a.num)->free)
    {
        return {};
    }
    if (sd->ragdoll)
    {
        if (!box3d::physgunRagdollMove(actorSlot(), a.d + a.b * sd->along))
        {
            Con_Printf("toolgun: physgun lost %d (its ragdoll gone)\n", a.num);
            *sd = {};
            return {};
        }
        return {true, a.num};
    }
    edict_t* e = EDICT_NUM(a.num);
    for (int k = 0; k < 3; k++)
    {
        e->v.origin[k]   = a.a[k];
        e->v.angles[k]   = a.c[k];
        e->v.velocity[k] = 0.f;
    }
    if (!sd->prop)
    {
        e->v.flags = static_cast<float>(static_cast<int>(e->v.flags) | FL_ONGROUND); // (held up: no fall while held)
    }
    SV_LinkEdict(e, false);
    return {true, a.num};
}

// DragEnd served: let go with the beam's swing (a prop's body dynamic again), or a prop frozen where it is.
qvr::toolact::Result qvr::toolact::serve::dragEnd(const Action& a)
{
    TOOLACT_SERVES();
    ServerDrag* const sd = actorDrag();
    // (systool: a remote client let go before the DragStart's reply came names what it aimed at, a ladder's rail)
    if (!sd || !sd->num || (sd->num != a.num && sd->asked != a.num))
    {
        return {};
    }
    const ServerDrag held = *sd;
    *sd                   = {};
    const int num         = held.num;
    if (num >= qcvm->num_edicts || EDICT_NUM(num)->free)
    {
        return {};
    }
    edict_t* e = EDICT_NUM(num);
    if (held.ragdoll)
    {
        // Let go: the spring gone, the held part keeps the beam's swing (its entity was never moved).
        box3d::physgunRagdollRelease(actorSlot(), a.a);
        Con_Printf("toolgun: physgun let go of %d %s's ragdoll at %.0f u/s\n",
                   num,
                   PR_GetString(e->v.classname),
                   glm::length(a.a));
        return {true, num};
    }
    e->v.flags = static_cast<float>(static_cast<int>(e->v.flags) & ~FL_ONGROUND);
    if (held.prop && a.kind)
    {
        VectorCopy(vec3_origin, e->v.velocity);
        Con_Printf("toolgun: froze %d %s\n", num, PR_GetString(e->v.classname));
    }
    else
    {
        // Let go: it falls, with the beam's swing (a prop: its body made dynamic again with it).
        for (int k = 0; k < 3; k++)
        {
            e->v.velocity[k] = a.a[k];
        }
        VR_FindRadius_MayMove(e); // (findradiusmoving's movers)
        if (held.prop)
        {
            box3d::setPinned(num, false);
            setFieldVec(e, fields().vr_spin, glm::vec3{0.f});
        }
        Con_Printf("toolgun: physgun let go of %d %s at %.0f u/s\n", num, PR_GetString(e->v.classname), glm::length(a.a));
    }
    if (held.writes)
    {
        permanent::moved(num); // (a permanent one: its entry where it comes to rest)
    }
    return {true, num};
}

namespace
{

// ---------------------------------------------------------------------------------------------------------------------
// The scale tool's gizmo.

[[nodiscard]] glm::vec3 scaleOf(edict_t* e)
{
    return glm::vec3{1.f} + fieldVec(e, fields().model_scale);
}

// What the scale tool reads of a prop (toolsync3): the server's own when it hosts, else its client's copy -- the
// entity's model, origin and angles as this client has them, its model_scale and model_scale_origin as the server
// sends them (U_QVR_SCALE, U_QVR_SCALEORIGIN), a rigid body by U_QVR_NOROTATE -- so a remote player's gizmo is the prop
// as the server has it, a snapshot behind. False: not a physics prop with a model.
struct PropRead
{
    const qmodel_t* model{nullptr};
    glm::vec3       origin{0.f}, angles{0.f};
    glm::vec3       scale{1.f}; // 1 + model_scale
    glm::vec3       scaleOrigin{0.f};
};

[[nodiscard]] bool readProp(int num, PropRead& r)
{
    if (toolact::hosting())
    {
        const progs::ServerVm vm;
        if (num <= 0 || num >= qcvm->num_edicts || EDICT_NUM(num)->free)
        {
            return false;
        }
        edict_t*  e  = EDICT_NUM(num);
        const int mi = static_cast<int>(e->v.modelindex);
        if (!isRigidProp(e) || mi <= 0 || mi >= MAX_MODELS || !sv.models[mi])
        {
            return false;
        }
        r.model       = sv.models[mi];
        r.origin      = geom::vec(e->v.origin);
        r.angles      = geom::vec(e->v.angles);
        r.scale       = scaleOf(e);
        r.scaleOrigin = fieldVec(e, fields().model_scale_origin);
        return true;
    }
    const client::EntityVr* net = num > 0 && num < cl.num_entities ? client::entityVr(num) : nullptr;
    if (!net || !net->noRotate || !cl_entities[num].model)
    {
        return false;
    }
    const entity_t& ce = cl_entities[num];
    r.model            = ce.model;
    r.origin           = geom::vec(ce.origin);
    r.angles           = geom::vec(ce.angles);
    r.scale            = glm::vec3{1.f} + net->scale;
    r.scaleOrigin      = net->scaleOrigin;
    return true;
}

// The prop's scale now (1: unread).
[[nodiscard]] glm::vec3 propScale(int num)
{
    PropRead r;
    return readProp(num, r) ? r.scale : glm::vec3{1.f};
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

void applyScale(int num, const glm::vec3& k)
{
    TOOLACT_SERVES();
    edict_t*        e       = EDICT_NUM(num);
    const glm::vec3 clamped = glm::clamp(k, glm::vec3{0.1f}, glm::vec3{10.f});
    const glm::vec3 old     = scaleOf(e);
    const int       mi      = static_cast<int>(e->v.modelindex);
    if (old == glm::vec3{1.f} && mi > 0 && mi < MAX_MODELS && sv.models[mi])
    {
        // Scaled about its middle (its first scaling: as it is drawn now nothing moves).
        const qmodel_t* m = sv.models[mi];
        setFieldVec(e, fields().model_scale_origin, (geom::vec(m->mins) + geom::vec(m->maxs)) * 0.5f);
    }
    setFieldVec(e, fields().model_scale, clamped - glm::vec3{1.f});
    e->v.flags = static_cast<float>(static_cast<int>(e->v.flags) & ~FL_ONGROUND); // (awake: it settles at its new size)
    // Its Quake box grown with it (its touches, the toolgun's aim), about its origin (its body is made again from the
    // drawn box: box3d's stale).
    Gizmo g;
    if (gizmoBox(num, g))
    {
        glm::vec3 lo{1e30f}, hi{-1e30f};
        for (int c = 0; c < 8; c++)
        {
            const glm::vec3 p = handlePoint(g, 6 + c) - geom::vec(e->v.origin);
            lo                = glm::min(lo, p);
            hi                = glm::max(hi, p);
        }
        for (int k3 = 0; k3 < 3; k3++)
        {
            e->v.mins[k3] = lo[k3];
            e->v.maxs[k3] = hi[k3];
            e->v.size[k3] = hi[k3] - lo[k3];
        }
        SV_LinkEdict(e, false);
    }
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
        const progs::ServerVm vm;
        name = PR_GetString(EDICT_NUM(num)->v.classname);
        if (!r.prop)
        {
            Con_Printf("toolgun: %s is not a physics prop\n", name);
            return;
        }
    }
    toolact::Action a;
    a.num = num;
    if (jointKind() == unjoin)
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
    a.kind          = jointKind();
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
[[nodiscard]] bool physgunHolds()
{
    return tg().drag.num != 0 && currentTool() == Tool::Physgun;
}

// A/X held on the gun's hand gives it the sticks, except with the spawn tool (its ghost takes none: ghostHoldFrame).
[[nodiscard]] bool adjustTakesSticks()
{
    return tg().adjust && currentTool() != Tool::Spawn;
}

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

} // namespace

// Scale served: the entity's new scale (its box grown with it).
qvr::toolact::Result qvr::toolact::serve::scale(const Action& a)
{
    TOOLACT_SERVES();
    if (a.num <= svs.maxclients || a.num >= qcvm->num_edicts || EDICT_NUM(a.num)->free || !isRigidProp(EDICT_NUM(a.num)))
    {
        return {}; // (toolsync3: a physics prop only, as the gizmo shows: a remote seat's gizmo is its client's copy)
    }
    if (heldByOther(a.num, "scaled"))
    {
        return {};
    }
    applyScale(a.num, a.a);
    return {true, a.num};
}

// Joint served: two physics props joined, at the points the player shot.
qvr::toolact::Result qvr::toolact::serve::joint(const Action& a)
{
    TOOLACT_SERVES();
    for (const int n : {a.num, a.num2})
    {
        if (n <= svs.maxclients || n >= qcvm->num_edicts || EDICT_NUM(n)->free || !isRigidProp(EDICT_NUM(n)) ||
            heldByOther(n, "joined"))
        {
            return {};
        }
    }
    const int  kind = za::clamp(a.kind, 0, static_cast<int>(box3d::ToolJoint::Count) - 1);
    const bool made = box3d::addToolJoint(a.num2, a.num, static_cast<box3d::ToolJoint>(kind), a.a, a.b, a.c);
    Con_Printf("toolgun: %s %d to %d: %s\n", jointNames[kind], a.num2, a.num, made ? "joined" : "not joined (no body)");
    return {made, a.num};
}

// Unjoin served: a prop's joints removed.
qvr::toolact::Result qvr::toolact::serve::unjoin(const Action& a)
{
    TOOLACT_SERVES();
    if (a.num < 0 || a.num >= qcvm->num_edicts || (a.num > 0 && EDICT_NUM(a.num)->free))
    {
        return {};
    }
    Con_Printf("toolgun: removed %d joints of %d\n", box3d::removeToolJoints(a.num), a.num);
    return {true, a.num};
}

// (systool, sysaudit Toolgun 4) UnfreezeAll served: every frozen (pinned) prop let go, but those a player holds (a
// physgun's pin, a hand's): the panel's Unfreeze Everything, from any seat or remote client. Its result: how many.
qvr::toolact::Result qvr::toolact::serve::unfreezeAll(const Action&)
{
    TOOLACT_SERVES();
    int freed = 0, kept = 0;
    for (int n = svs.maxclients + 1; n < qcvm->num_edicts; n++)
    {
        if (EDICT_NUM(n)->free || !box3d::isPinned(n))
        {
            continue;
        }
        if (holderOf(n))
        {
            kept++;
            continue;
        }
        box3d::setPinned(n, false);
        freed++;
    }
    Con_Printf("toolgun: unfroze %d props (%d held kept)\n", freed, kept);
    return {true, freed};
}

namespace
{
