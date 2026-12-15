// vr_toolgun_physgun.inc -- the toolgun's physgun (drag, freeze), the scale tool's gizmo, joints and the sticks' moves.
// Split from vr_toolgun.cpp (a move): included where it was, so it shares that file's (anonymous-namespace) state.

// ---------------------------------------------------------------------------------------------------------------------
// The physgun (toolsync: the seat holds, aims and moves; DragStart, DragMove and DragEnd change the game, served).

// What the seat reads of an entity it aims at: the server's own when it hosts, else its client's copy (a remote
// client: no props' or ragdolls' flags, so it holds anything as a monster is held, turned about up only).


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
    return replicaEntity(num, r);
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

namespace qvr::toolgun::local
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
    return replicaProp(num, r);
}

// The prop's scale now (1: unread).
[[nodiscard]] glm::vec3 propScale(int num)
{
    PropRead r;
    return readProp(num, r) ? r.scale : glm::vec3{1.f};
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

} // namespace qvr::toolgun::local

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

namespace qvr::toolgun::local
{
