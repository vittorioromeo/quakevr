// vr_toolgun_pick.inc -- the toolgun's spawn and pick (the ghost, the look probe, armed armour) and remove.
// Split from vr_toolgun.cpp (a move): included where it was, so it shares that file's (anonymous-namespace) state.

// ---------------------------------------------------------------------------------------------------------------------
// Spawn and pick.

// (toolsync3) The pick's read of entity `e` (the server's): its spawn choice into `sel`; false: it can't be made again
// (no spawn function). The seat's pick asks the server (the Pick action) and gets this back (replied::pick), so a
// remote player picks from the server's entities as the host does.
[[nodiscard]] bool pickRead(edict_t* e, Selection& sel)
{
    sel               = {};
    const char* klass = PR_GetString(e->v.classname);
    const int   wid   = static_cast<int>(e->v.weapon);
    if (!strcmp(klass, "thrown_weapon") || !strcmp(klass, "func_weapon_grabbable"))
    {
        // A weapon lying about: made again as a map's grabbable weapon of its id.
        copyText(sel.classname, sizeof(sel.classname), "func_weapon_grabbable");
        copyText(sel.key, sizeof(sel.key), "weapon");
        sel.value = static_cast<float>(wid);
        sel.lift  = 8.f;
        // AD support: an AD melee weapon's kind (QC vr_ad_guns_defs.qc: the sword's weapon flags, bits 8-11) kept;
        // the rest of its flags are the one picked's state (a new one is made, loaded).
        const int flagsOfs = progs::fields().weaponflags;
        if (flagsOfs >= 0)
        {
            // (the sword, id 13, also keeps QC QVR_WPNFLAG_USE_SECONDARY_AMMO: the death knight's)
            const int keep  = wid == 13 ? (swordKindBits | 1) : swordKindBits;
            sel.weaponFlags = static_cast<float>(static_cast<int>(fieldFloat(e, flagsOfs)) & keep);
        }
    }
    else if (!qvr::progs::findFunction(klass))
    {
        copyText(sel.classname, sizeof(sel.classname), klass);
        return false;
    }
    else
    {
        copyText(sel.classname, sizeof(sel.classname), klass);
        sel.lift = za::max(-e->v.mins[2], 0.f);
        // A rock's or a brick's model is its kind; a crate's large one is its spawnflag.
        sel.setModel = !strcmp(klass, "vr_debris_piece");
        // A wall torch (on its wall or taken): hung on a wall again.
        sel.wall = !strcmp(klass, "light_torch_small_walltorch") || !strcmp(klass, "light_torch_long_walltorch");
        // A crucified zombie (still on its wall): nailed to a wall again (vr_crucified.cpp).
        if (!strcmp(klass, "monster_zombie") && (static_cast<int>(e->v.spawnflags) & 1) &&
            static_cast<int>(e->v.movetype) == MOVETYPE_NONE)
        {
            sel.wall    = true;
            sel.wallOff = crucifiedWallOff;
        }
        if (e->v.spawnflags != 0.f)
        {
            copyText(sel.key, sizeof(sel.key), "spawnflags");
            sel.value = e->v.spawnflags;
        }
    }
    sel.valid = true;
    copyText(sel.model, sizeof(sel.model), PR_GetString(e->v.model));
    sel.skin  = static_cast<int>(e->v.skin);
    sel.frame = static_cast<int>(e->v.frame);
    if (!strcmp(klass, "light_torch_small_walltorch"))
    {
        copyText(sel.model, sizeof(sel.model), "progs/flame.mdl"); // (its ghost id's torch, upright: not our stick)
        sel.skin  = 0;
        sel.frame = 0;
    }
    return true;
}

// The seat's pick of entity `num` (its aim's): asked of the server, its answer the seat's choice (replied::pick).
void pick(int num)
{
    toolact::Action a;
    a.op  = toolact::Op::Pick;
    a.num = num;
    (void)toolact::submit(a);
}

// The ghost is showing: the spawn tool in hand, something chosen, the aim known, not picking it from the world. Its
// hold (ghostHold) is only for this: A/X elsewhere is the sticks' as ever.
[[nodiscard]] bool ghostShowing()
{
    return tg().hand >= 0 && tg().aim.valid && tg().sel.valid && !tg().picking && currentTool() == Tool::Spawn;
}

// The aim meets a wall (the world's or a brush entity's, such as a func_wall: not a thing before it; not a floor or a
// ceiling) and the choice hangs on one (a wall torch).
[[nodiscard]] bool wallAim(const Aim& a)
{
    const bool thingFirst = a.target && a.target != a.hitEntity && a.targetDistance < a.worldDistance;
    return tg().sel.wall && !thingFirst && a.normal != glm::vec3{0.f} && za::fabs(a.normal.z) < 0.7f;
}

// The point the ghost stands on before its offsets: what the gun points at (lifted onto a floor; out from a wall or a
// ceiling; a wall torch hung on the wall).
[[nodiscard]] glm::vec3 ghostPoint(const Aim& a)
{
    if (wallAim(a))
    {
        return a.end + glm::normalize(glm::vec3{a.normal.x, a.normal.y, 0.f}) * tg().sel.wallOff;
    }
    const float     distance = a.target ? za::min(a.targetDistance, a.worldDistance) : a.worldDistance;
    glm::vec3       point    = a.from + a.dir * distance;
    const glm::vec3 normal   = a.target && a.targetDistance < a.worldDistance ? -a.dir : a.normal;
    if (normal.z > 0.7f)
    {
        point.z += tg().sel.lift + 1.f;
    }
    else if (normal != glm::vec3{0.f})
    {
        point += normal * 16.f; // (off a wall or a ceiling: its box out of it, near enough)
    }
    return point;
}

// The aim's way the ghost goes by: the aim's, or the one it had when the turn's hold fixed the ghost.
[[nodiscard]] const glm::vec3& ghostDir()
{
    return gh().ghostHold.fixed ? gh().ghostHold.dir : tg().aim.dir;
}

void probeLook();
void removeTarget(int num, bool quiet = false);
void hostRemove(int num, bool quiet = true); // (the host's own removal, through the one path: its tests, the ghost's probe)
void traceFrame();                           // (vr_toolgun_spawn_trace)

// Where the ghost stands: on ghostPoint (or where it was fixed), moved by the offsets along the gun's level way, facing
// you, turned by the turn.
void updateGhost()
{
    tg().ghost = false;
    if (!ghostShowing())
    {
        return;
    }
    const glm::vec3  point = gh().ghostHold.fixed ? gh().ghostHold.point : ghostPoint(tg().aim);
    const glm::vec3& dir   = ghostDir();
    glm::vec3        fwd, right;
    levelAxes(dir, fwd, right);
    tg().ghostOrigin = point + fwd * tg().offset.x + right * tg().offset.y + glm::vec3{0.f, 0.f, tg().offset.z};
    tg().ghostAngles = glm::vec3{tg().turn.x, yawOf(dir) + 180.f + tg().turn.y, tg().turn.z};
    if (!gh().ghostHold.fixed && wallAim(tg().aim))
    {
        tg().ghostAngles.y = yawOf(tg().aim.normal) + tg().turn.y; // a wall torch faces out of its wall
    }
    tg().ghostWall = false;
    if (ladders::isClass(tg().sel.classname))
    {
        // A ladder: against the wall aimed at (its foot on the floor under the aim, facing out of it; the offsets on
        // top), else standing where the ghost stands, facing you (vr_ladders.cpp placeAt).
        const Aim& a          = tg().aim;
        const bool thingFirst = a.target && a.target != a.hitEntity && a.targetDistance < a.worldDistance;
        if (toolact::hosting() && !gh().ghostHold.fixed && !thingFirst && a.normal != glm::vec3{0.f} &&
            za::fabs(a.normal.z) < 0.7f)
        {
            const progs::ServerVm vm;
            glm::vec3             foot{0.f};
            float                 yaw = 0.f;
            ladders::placeAt(a.end, a.normal, tg().ghostAngles.y, foot, yaw, tg().ghostWall);
            tg().ghostOrigin = foot + fwd * tg().offset.x + right * tg().offset.y + glm::vec3{0.f, 0.f, tg().offset.z};
            tg().ghostAngles = glm::vec3{0.f, yaw + tg().turn.y, 0.f};
        }
        ladders::Params p = ladders::fromCvars();
        p.wall            = tg().ghostWall;
        ladders::setGhost(tg().ghostOrigin, tg().ghostAngles.y, p);
    }
    else if (climbrope::isRopeClass(tg().sel.classname) && sv.active)
    {
        // (toolpreview) A rope, chain or pole: drawn as it will be made where it will be made (spawnHere's
        // toolgunPlaced: its length, thickness, hung, standing or strung).
        const progs::ServerVm vm;
        (void)climbrope::ghostPlaced(tg().sel.classname, tg().ghostOrigin, tg().ghostAngles.y);
    }
    tg().ghost = true;
    probeLook();
    if (tg().sel.armed)
    {
        armedRefresh();
        armedGhostRefresh();
    }
}

// Whether the choice is an item (the Items tab's, or a picked item_): its ghost is drawn from a probe (GhostLook).
[[nodiscard]] bool probedChoice(const Selection& sel)
{
    return sel.valid &&
           (sel.entry >= 0 ? !strcmp(spawnables[sel.entry].section, "Items") : !strncmp(sel.classname, "item_", 5));
}

// The ghost's look for the choice (GhostLook), probed once: the choice made where the ghost stands on a floor, aimed at
// directly (not held, no offsets: its drop is then the placed one's), read and removed at once.
void probeLook()
{
    const Selection& sel  = tg().sel;
    GhostLook&       look = gh().ghostLook;
    if (!probedChoice(sel) || !sv.active)
    {
        return;
    }
    if (look.entry != sel.entry || strcmp(look.classname, sel.classname) != 0)
    {
        look       = {};
        look.entry = sel.entry;
        copyText(look.classname, sizeof(look.classname), sel.classname);
    }
    const bool onFloor = !gh().ghostHold.fixed && tg().offset == glm::vec3{0.f} && tg().aim.normal.z > 0.7f &&
                         !(tg().aim.target && tg().aim.targetDistance < tg().aim.worldDistance);
    if (look.valid || look.tries >= 3 || !onFloor || (sel.entry >= 0 && !toolgun::spawnableAvailable(sel.entry)))
    {
        return;
    }
    look.tries++;
    TOOLACT_HOST_ONLY("the ghost's probe: made and removed at once, on the host (sv.active), never seen");
    const toolact::HostScope host;
    const progs::ToolSpawn   plain; // (the ghost the plain monster, as spawnChoice makes it)
    edict_t*                 e = box3d::spawnClass(sel.classname,
                                                   tg().ghostOrigin,
                                                   tg().ghostAngles,
                                                   sel.setModel ? sel.model : nullptr,
                                                   sel.key[0] ? sel.key : nullptr,
                                                   sel.value,
                                                   true,
                                                   sel.weaponFlags);
    if (!e)
    {
        return;
    }
    const progs::ServerVm vm;
    const char*           model = PR_GetString(e->v.model);
    if (model[0])
    {
        look.valid = true;
        copyText(look.model, sizeof(look.model), model);
        look.skin           = static_cast<int>(e->v.skin);
        look.frame          = static_cast<int>(e->v.frame);
        look.delta          = geom::vec(e->v.origin) - tg().ghostOrigin;
        look.turn           = geom::vec(e->v.angles) - tg().ghostAngles;
        look.vr.scale       = fieldVec(e, fields().model_scale);
        look.vr.scaleOrigin = fieldVec(e, fields().model_scale_origin);
        look.vr.offset      = fieldVec(e, fields().model_offset);
    }
    hostRemove(NUM_FOR_EDICT(e));
}

// The toolgun's armour on the monster just spawned (QC VR_AgArmor_Toolgun: `armour` 0 none, the skill's roll stripped
// too, 1-3 a type, 4 one at random; `pieces` 0 the core, 1 all, 2 random): the Armed Humanoid page's and the Monsters
// page's on a beast (a beast's slots of them: VR_AgArmor_Give).
void toolArmour(edict_t* e, float armour, float pieces)
{
    TOOLACT_HOST_ONLY("also the scenarios' armour on their own spawns (armArmedSpawn); else spawnChoice's, served");
    const func_t fn = qvr::progs::findFunction("VR_AgArmor_Toolgun");
    if (!fn || e->free)
    {
        return;
    }
    pr_global_struct->time = qcvm->time;
    pr_global_struct->self = EDICT_TO_PROG(actorPlayer());
    G_INT(OFS_PARM0)       = EDICT_TO_PROG(e);
    G_FLOAT(OFS_PARM1)     = static_cast<float>(za::clamp(static_cast<int>(armour), 0, 4));
    G_FLOAT(OFS_PARM2)     = static_cast<float>(za::clamp(static_cast<int>(pieces), 0, 2));
    PR_ExecuteProgram(fn);
}

// The Monsters page's armour on a beast (vr_toolgun_beast_armor 0-4, _pieces; 5 as the skill rolls: its own roll, not
// held): whether the choice is a beast kind's (vr_beastarmour.cpp) and the toolgun's armour, not the skill's.
[[nodiscard]] bool beastArmourChosen(const Selection& sel, const ArmourChoice& ac)
{
    return sel.valid && !sel.armed && static_cast<int>(ac.beastArmour) < 5 && beastarmour::kindNamed(sel.model);
}

// The Armed Humanoid page's armour (vr_toolgun_armed_armor, _pieces) on the armed monster just spawned (QC
// VR_AgArmor_Toolgun: None strips the skill's roll too).
void armedArmour(edict_t* e, const ArmourChoice& ac)
{
    TOOLACT_HOST_ONLY("also the scenarios' armour on their own spawns (armArmedSpawn); else spawnChoice's, served");
    if (!sv.active || !e)
    {
        return;
    }
    const progs::ServerVm vm;
    if (e->free)
    {
        return;
    }
    toolArmour(e, ac.armour, ac.pieces);
    // And what it is infected with (QC VR_Infect_Toolgun: its outcome precached now, the spawn tool's late precache).
    if (const func_t infect = qvr::progs::findFunction("VR_Infect_Toolgun"); infect && !e->free)
    {
        pr_global_struct->time = qcvm->time;
        pr_global_struct->self = EDICT_TO_PROG(actorPlayer());
        G_INT(OFS_PARM0)       = EDICT_TO_PROG(e);
        G_FLOAT(OFS_PARM1)     = ac.infected;
        PR_ExecuteProgram(infect);
    }
    // And whether it is an elite (QC vr_attrs.qc VR_Attr_Toolgun: the page's Elite; infected or not).
    if (const func_t elite = qvr::progs::findFunction("VR_Attr_Toolgun"); elite && !e->free)
    {
        pr_global_struct->time = qcvm->time;
        pr_global_struct->self = EDICT_TO_PROG(actorPlayer());
        G_INT(OFS_PARM0)       = EDICT_TO_PROG(e);
        G_FLOAT(OFS_PARM1)     = ac.elite;
        PR_ExecuteProgram(elite);
    }
}

[[nodiscard]] edict_t* spawnChoice(const Selection&    sel,
                                   const glm::vec3&    origin,
                                   const glm::vec3&    angles,
                                   const ArmourChoice& ac    = armourNow(),
                                   bool                asMap = false)
{
    TOOLACT_SERVES();
    // (the toolgun's Grunt, Enforcer, Knight plain ones; its armed ones are their own entries. A scene's: as a map's.)
    const progs::ToolSpawn plain(!asMap);
    // A beast with the Monsters page's armour: its own skill roll held (as the arena holds a wave foe's: QC
    // vr_ar_hold_roll), the page's armour on it after.
    const bool   beast = beastArmourChosen(sel, ac);
    float* const hold  = beast ? progs::bindings().arHoldRoll : nullptr;
    const float  held  = hold ? za::exchange(*hold, 1.f) : 0.f;
    // (altammo) An armed one: the page's Alt Ammo, read by QC as its spawn arms it (on: loaded with it; off: no roll).
    agaltammo::toolgunForce = sel.armed ? (ac.altAmmo ? 1 : 0) : -1;
    edict_t* e              = box3d::spawnClass(sel.classname,
                                                origin,
                                                angles,
                                                sel.setModel ? sel.model : nullptr,
                                                sel.key[0] ? sel.key : nullptr,
                                                sel.value,
                                                false,
                                                sel.weaponFlags,
                                                sel.key2[0] ? sel.key2 : nullptr,
                                                sel.value2);
    agaltammo::toolgunForce = -1;
    if (hold)
    {
        *hold = held;
    }
    if (e && sel.armed)
    {
        armedArmour(e, ac);
    }
    else if (e && beast && sv.active)
    {
        const progs::ServerVm vm;
        if (!e->free && beastarmour::wears(e))
        {
            toolArmour(e, ac.beastArmour, ac.beastPieces);
        }
    }
    return e;
}

// The Spawn action for the choice `sel` at `origin` turned to `angles` (toolsync: the seat's choice and the Armed
// Humanoid and Monsters pages' armour carried whole: the server reads none of the seat's state).
[[nodiscard]] toolact::Action spawnAction(const Selection& sel, const glm::vec3& origin, const glm::vec3& angles)
{
    toolact::Action a;
    a.op                  = toolact::Op::Spawn;
    a.num                 = sel.entry;
    a.kind                = sel.kind;
    a.a                   = origin;
    a.b                   = angles;
    a.c                   = origin;
    a.value               = sel.value;
    a.value2              = sel.value2;
    a.weaponFlags         = sel.weaponFlags;
    a.flags               = (sel.setModel ? toolact::spawnSetModel : 0) | (sel.armed ? toolact::spawnArmed : 0) |
                            (vr_toolgun_permanent.value != 0.f ? toolact::spawnPermanent : 0);
    const ArmourChoice ac = armourNow();
    a.armour[0]           = ac.armour;
    a.armour[1]           = ac.pieces;
    a.armour[2]           = ac.infected;
    a.armour[3]           = ac.elite;
    a.armour[4]           = ac.beastArmour;
    a.armour[5]           = ac.beastPieces;
    a.flags |= ac.altAmmo ? toolact::spawnAltAmmo : 0;
    copyText(a.classname, sizeof(a.classname), sel.classname);
    copyText(a.model, sizeof(a.model), sel.model);
    copyText(a.key, sizeof(a.key), sel.key);
    copyText(a.key2, sizeof(a.key2), sel.key2);
    // (toolsync3) A ladder or a rope: the creator's spawn panel's settings with it (a remote player's are his own).
    static_assert(ladders::paramCount <= toolact::settingsCount && climbrope::spawnSettingsCount <= toolact::settingsCount,
                  "a Spawn action carries a ladder's or a rope's settings whole");
    if (ladders::isClass(sel.classname))
    {
        ladders::toNumbers(ladders::fromCvars(), a.settings);
        a.flags |= toolact::spawnSettings;
    }
    else if (climbrope::isRopeClass(sel.classname))
    {
        climbrope::spawnSettingsToNumbers(climbrope::spawnSettingsFromCvars(), a.settings);
        a.flags |= toolact::spawnSettings;
    }
    return a;
}

// (systool, sysaudit Toolgun 7) Whether the acting player may write the host's permanent entities (quakevr/permanent/
// <map>.ent: a Permanent spawn, removing or moving one): the host's own players (his seats); a remote client's only
// with sv_toolgun_permanent_remote 1 (default 0). Refused, the entity is made, kept or moved in the game alone.
[[nodiscard]] bool permanentWrites()
{
    return toolact::actorIsHost() || sv_toolgun_permanent_remote.value != 0.f;
}

[[nodiscard]] bool permanentRefused(const char* what)
{
    if (permanentWrites())
    {
        return false;
    }
    Con_Printf("toolgun: a remote player's %s: the host's permanent entities are the host's (sv_toolgun_permanent_remote 0)\n",
               what);
    return true;
}

// (systool) The server's "who holds this" (vr_toolgun_physgun.inc holderOf): another player holds `num` (said, with
// what was not done to it).
bool heldByOther(int num, const char* what);

void spawnHere()
{
    if (!tg().ghost)
    {
        Con_Printf("toolgun: nothing to spawn (choose it on the panel, or pick it)\n");
        return;
    }
    const Selection& sel = tg().sel;
    if (sel.entry >= 0 && !toolgun::spawnableAvailable(sel.entry))
    {
        return;
    } // AD support
    toolact::Action a = spawnAction(sel, tg().ghostOrigin, tg().ghostAngles);
    a.flags |= tg().ghostWall ? toolact::spawnWall : 0;
    (void)toolact::submit(a);
}

} // namespace

// The Spawn action served (the server's): the choice made where the seat's ghost stood, for the player who shot it.
qvr::toolact::Result qvr::toolact::serve::spawn(const Action& a)
{
    TOOLACT_SERVES();
    Selection sel;
    sel.valid       = true;
    sel.entry       = a.num >= 0 && a.num < spawnableTotal ? a.num : -1;
    sel.kind        = a.kind;
    sel.value       = a.value;
    sel.value2      = a.value2;
    sel.weaponFlags = a.weaponFlags;
    sel.setModel    = (a.flags & spawnSetModel) != 0;
    sel.armed       = (a.flags & spawnArmed) != 0;
    copyText(sel.classname, sizeof(sel.classname), a.classname);
    copyText(sel.model, sizeof(sel.model), a.model);
    copyText(sel.key, sizeof(sel.key), a.key);
    copyText(sel.key2, sizeof(sel.key2), a.key2);
    if (!sel.classname[0] || (sel.entry >= 0 && !toolgun::spawnableAvailable(sel.entry)))
    {
        return {};
    }
    const bool permanentToo = (a.flags & spawnPermanent) != 0 && !permanentRefused("Permanent spawn is made, not kept");
    const bool quiet        = (a.flags & spawnQuiet) != 0;
    const char* model       = sel.setModel ? sel.model : nullptr;
    const char* key         = sel.key[0] ? sel.key : nullptr;
    const char* key2        = sel.key2[0] ? sel.key2 : nullptr;
    if (ladders::isClass(sel.classname))
    {
        // A ladder (vr_ladders.cpp: no spawn function): where its ghost stands, the spawn panel's settings.
        ladders::Params p = (a.flags & spawnSettings) ? ladders::fromNumbers(a.settings) : ladders::fromCvars();
        p.wall            = (a.flags & spawnWall) != 0;
        edict_t* l        = ladders::make(a.a, a.b.y, p);
        if (l && permanentToo)
        {
            permanent::Spawn ps;
            ps.classname = sel.classname;
            ps.origin    = a.a;
            ps.angles    = a.b;
            (void)permanent::record(l, ps);
        }
        if (l && !quiet)
        {
            Con_Printf("toolgun: spawned %d %s at %.0f %.0f %.0f (%s, %s)\n",
                       NUM_FOR_EDICT(l),
                       sel.classname,
                       l->v.origin[0],
                       l->v.origin[1],
                       l->v.origin[2],
                       p.metal ? "metal" : "wood",
                       p.wall ? "on the wall" : "standing");
        }
        return {l != nullptr, l ? NUM_FOR_EDICT(l) : 0};
    }
    ArmourChoice ac;
    ac.armour        = a.armour[0];
    ac.pieces        = a.armour[1];
    ac.infected      = a.armour[2];
    ac.elite         = a.armour[3];
    ac.beastArmour   = a.armour[4];
    ac.beastPieces   = a.armour[5];
    ac.altAmmo       = (a.flags & spawnAltAmmo) != 0;
    const bool asMap = (a.flags & spawnAsMap) != 0 && toolact::actorIsHost();
    edict_t*   e     = spawnChoice(sel, a.a, a.b, ac, asMap);
    if (!e || e->free)
    {
        return {};
    }
    const bool strung = (a.flags & spawnStrung) != 0;
    // (toolsync3: the creator's rope settings, carried; the host's own console tests send none: its cvars)
    const climbrope::SpawnSettings rs = (a.flags & spawnSettings) ? climbrope::spawnSettingsFromNumbers(a.settings)
                                                                  : climbrope::spawnSettingsFromCvars();
    if (strung)
    {
        climbrope::toolgunStrung(e, a.a, a.c, rs); // (tworope: strung between the two points shot)
    }
    else if (climbrope::isRopeClass(sel.classname))
    {
        climbrope::toolgunPlaced(e, a.c, a.b.y, rs); // (hung from the ceiling above the ghost, or strung: vr_climbrope.cpp)
    }
    if (permanentToo) // (the panel's Permanent switch: kept in the map's companion file)
    {
        permanent::Spawn p;
        p.classname = sel.classname;
        p.origin    = strung ? geom::vec(e->v.origin) : a.a; // (a strung one: its top and rope_end kept from it)
        if (!strung)
        {
            p.angles      = a.b;
            p.model       = model;
            p.key         = key;
            p.value       = sel.value;
            p.key2        = key2;
            p.value2      = sel.value2;
            p.weaponFlags = sel.weaponFlags;
        }
        (void)permanent::record(e, p);
    }
    if (!quiet && strung)
    {
        Con_Printf("toolgun: spawned %d %s from %.1f %.1f %.1f to %.1f %.1f %.1f\n",
                   NUM_FOR_EDICT(e),
                   sel.classname,
                   a.a.x,
                   a.a.y,
                   a.a.z,
                   a.c.x,
                   a.c.y,
                   a.c.z);
    }
    else if (!quiet)
    {
        const glm::vec3 off = fieldVec(e, fields().model_offset);
        Con_Printf("toolgun: spawned %d %s at %.0f %.0f %.0f\n",
                   NUM_FOR_EDICT(e),
                   sel.classname,
                   e->v.origin[0],
                   e->v.origin[1],
                   e->v.origin[2]);
        Con_DPrintf("toolgun: placed %s at %.1f %.1f %.1f, scale %.3f, offset %.1f %.1f %.1f\n",
                    PR_GetString(e->v.model),
                    e->v.origin[0],
                    e->v.origin[1],
                    e->v.origin[2],
                    1.f + fieldVec(e, fields().model_scale).x,
                    off.x,
                    off.y,
                    off.z);
    }
    return {true, NUM_FOR_EDICT(e)};
}

// The Pick action served (a query: nothing changed): entity `num`'s spawn choice as the pick reads it, the answer to
// the player's seat (toolsync3). Its fields: the texts; value, weaponFlags; distance the lift, range the wall's
// standoff; a.x the skin, a.y the frame; flags spawnSetModel, spawnWall; kind 1 (0: it can't be made again).
qvr::toolact::Result qvr::toolact::serve::pick(const Action& a)
{
    if (a.num <= 0 || a.num >= qcvm->num_edicts || EDICT_NUM(a.num)->free)
    {
        return {};
    }
    Selection  sel;
    const bool ok = pickRead(EDICT_NUM(a.num), sel);
    Action     r;
    r.op          = Op::Pick;
    r.num         = a.num;
    r.kind        = ok ? 1 : 0;
    r.value       = sel.value;
    r.weaponFlags = sel.weaponFlags;
    r.distance    = sel.lift;
    r.range       = sel.wallOff;
    r.a           = glm::vec3{static_cast<float>(sel.skin), static_cast<float>(sel.frame), 0.f};
    r.flags       = (sel.setModel ? spawnSetModel : 0) | (sel.wall ? spawnWall : 0);
    copyText(r.classname, sizeof(r.classname), sel.classname);
    copyText(r.model, sizeof(r.model), sel.model);
    copyText(r.key, sizeof(r.key), sel.key);
    reply(r);
    return {true, a.num};
}

// The seat's side of the Pick: the server's answer its choice to spawn.
void qvr::toolact::replied::pick(const Action& r)
{
    if (!r.kind)
    {
        Con_Printf("toolgun: %s can't be made again (no spawn function)\n", r.classname);
        return;
    }
    Selection& sel  = tg().sel;
    sel             = {};
    sel.valid       = true;
    sel.value       = r.value;
    sel.weaponFlags = r.weaponFlags;
    sel.lift        = r.distance;
    sel.wallOff     = r.range;
    sel.skin        = static_cast<int>(r.a.x);
    sel.frame       = static_cast<int>(r.a.y);
    sel.setModel    = (r.flags & spawnSetModel) != 0;
    sel.wall        = (r.flags & spawnWall) != 0;
    copyText(sel.classname, sizeof(sel.classname), r.classname);
    copyText(sel.model, sizeof(sel.model), r.model);
    copyText(sel.key, sizeof(sel.key), r.key);
    q_snprintf(sel.label, sizeof(sel.label), "%s (picked)", sel.classname);
    Con_Printf("toolgun: picked %s (%s)\n", sel.classname, sel.model);
}

namespace
{

// ---------------------------------------------------------------------------------------------------------------------
// Remove.

void removeTarget(int num, bool quiet)
{
    TOOLACT_SERVES();
    const func_t fn = qvr::progs::findFunction("VR_Toolgun_Remove");
    if (!fn || num <= svs.maxclients)
    {
        return;
    }
    if (const int ladder = ladders::ofBrushEntity(num))
    {
        num = ladder; // (a ladder's rail or rung: the whole ladder)
    }
    edict_t* e = EDICT_NUM(num);
    char     name[64];
    copyText(name, sizeof(name), PR_GetString(e->v.classname));
    (void)permanent::removing(num); // (a permanent one taken out of the map's companion file too)
    box3d::toolForget(num);
    pr_global_struct->time = qcvm->time;
    pr_global_struct->self = EDICT_TO_PROG(actorPlayer()); // (the player who fired, not player 1)
    G_INT(OFS_PARM0)       = EDICT_TO_PROG(e);
    PR_ExecuteProgram(fn);
    if (!quiet)
    {
        Con_Printf("toolgun: removed %d %s\n", num, name);
    }
}

} // namespace

// The Remove action served: the entity (a ladder's rail or rung: the whole ladder) removed for the player who shot it.
qvr::toolact::Result qvr::toolact::serve::remove(const Action& a)
{
    TOOLACT_SERVES();
    if (a.num <= svs.maxclients || a.num >= qcvm->num_edicts || EDICT_NUM(a.num)->free)
    {
        return {};
    }
    // (systool) Not what another player holds (sysaudit Toolgun 2); a permanent one only by the host's players (7).
    const int ladder = ladders::ofBrushEntity(a.num);
    const int target = ladder ? ladder : a.num;
    if (heldByOther(target, "removed") ||
        (permanent::entryOf(target) > 0 && permanentRefused("Remove of a permanent entity is refused")))
    {
        return {};
    }
    removeTarget(a.num, (a.flags & spawnQuiet) != 0);
    return {true, a.num};
}

namespace
{

// The host's own removal (its tests, the ghost's probe): through the one path, trusted.
void hostRemove(int num, bool quiet)
{
    toolact::Action a;
    a.op    = toolact::Op::Remove;
    a.num   = num;
    a.flags = quiet ? toolact::spawnQuiet : 0;
    (void)toolact::submitHost(a);
}
