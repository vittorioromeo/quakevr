// vr_toolgun_pick.inc -- the toolgun's spawn and pick (the ghost, the look probe, armed armour) and remove.
// Split from vr_toolgun.cpp (a move): included where it was, so it shares that file's (anonymous-namespace) state.

// ---------------------------------------------------------------------------------------------------------------------
// Spawn and pick.

// Whether `e` is an armed ogre (by the model only that kind has).
[[nodiscard]] bool armedOgre(const edict_t* e)
{
    const char* model = toolgun::armed::kindModel(agpose::ogre);
    return model[0] && !ZA_STRCMP(PR_GetString(e->v.model), model);
}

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
        if (armedOgre(e))
        {
            // An armed ogre (its class id's: made by that, a plain one): by its own spawn function, its right hand's
            // weapon kept; its own pair (0: that function's default) when it holds the saw and a grenade launcher.
            const progs::FieldOffsets& f    = progs::fields();
            const int                  left = f.vr_ag_prop2 >= 0 ? progs::fieldInt(e, f.vr_ag_prop2) : 0;
            const float                code = progs::fieldFloatOr(e, f.vr_ag_code, 0.f);
            const bool own = code == WID_CHAINSAW && left && PROG_TO_EDICT(left)->v.weapon == WID_GRENADE_LAUNCHER;
            copyText(sel.classname, sizeof(sel.classname), toolgun::armed::kindSpawn(agpose::ogre));
            copyText(sel.key, sizeof(sel.key), "weapon");
            sel.value = own ? 0.f : code;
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

void removeTarget(int num, bool quiet = false);
void hostRemove(edict_t* player,
                int      num,
                bool     quiet = true); // (the host's own removal, through the one path: its tests, the ghost's probe)

void hostedLadder(const glm::vec3& at, const glm::vec3& normal, float facing, glm::vec3& foot, float& yaw, bool& wall)
{
    const progs::ServerVm vm;
    ladders::placeAt(at, normal, facing, foot, yaw, wall);
}
void hostedLook(int seat, const Selection& sel, const glm::vec3& origin, const glm::vec3& angles, GhostLook& look)
{
    const progs::ServerVm vm;
    if (!probedChoice(sel))
        return;
    TOOLACT_HOST_ONLY("the ghost's probe: made and removed at once, on the host (sv.active), never seen");
    const toolact::HostScope host{seat};
    const progs::ToolSpawn   plain; // (the ghost the plain monster, as spawnChoice makes it)
    edict_t*                 e = box3d::spawnClass(sel.classname,
                                                   origin,
                                                   angles,
                                                   sel.setModel ? sel.model : nullptr,
                                                   sel.key[0] ? sel.key : nullptr,
                                                   sel.value,
                                                   true,
                                                   sel.weaponFlags);
    if (!e)
    {
        return;
    }
    const char* model = PR_GetString(e->v.model);
    if (model[0])
    {
        look.valid = true;
        copyText(look.model, sizeof(look.model), model);
        look.skin           = static_cast<int>(e->v.skin);
        look.frame          = static_cast<int>(e->v.frame);
        look.delta          = geom::vec(e->v.origin) - origin;
        look.turn           = geom::vec(e->v.angles) - angles;
        look.vr.scale       = fieldVec(e, fields().model_scale);
        look.vr.scaleOrigin = fieldVec(e, fields().model_scale_origin);
        look.vr.offset      = fieldVec(e, fields().model_offset);
    }
    hostRemove(toolact::actor(), NUM_FOR_EDICT(e));
}

// The toolgun's armour on the monster just spawned (QC VR_AgArmor_Toolgun: `armour` 0 none, the skill's roll stripped
// too, 1-3 a type, 4 one at random; `pieces` 0 the core, 1 all, 2 random): the Armed Humanoid page's and the Monsters
// page's on a beast (a beast's slots of them: VR_AgArmor_Give).
void toolArmour(edict_t* player, edict_t* e, float armour, float pieces)
{
    TOOLACT_HOST_ONLY("also the scenarios' armour on their own spawns (armArmedSpawn); else spawnChoice's, served");
    const func_t fn = qvr::progs::findFunction("VR_AgArmor_Toolgun");
    if (!player || !fn || e->free)
    {
        return;
    }
    pr_global_struct->time = qcvm->time;
    pr_global_struct->self = EDICT_TO_PROG(player);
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
void armedArmour(edict_t* player, edict_t* e, const ArmourChoice& ac, bool loading = false)
{
    TOOLACT_HOST_ONLY("also the scenarios' armour on their own spawns (armArmedSpawn); else spawnChoice's, served");
    if ((!loading && !sv.active) || !player || !e)
    {
        return;
    }
    const progs::ServerVm vm;
    if (e->free)
    {
        return;
    }
    toolArmour(player, e, ac.armour, ac.pieces);
    // And what it is infected with (QC VR_Infect_Toolgun: its outcome precached now, the spawn tool's late precache).
    if (const func_t infect = qvr::progs::findFunction("VR_Infect_Toolgun"); infect && !e->free)
    {
        pr_global_struct->time = qcvm->time;
        pr_global_struct->self = EDICT_TO_PROG(player);
        G_INT(OFS_PARM0)       = EDICT_TO_PROG(e);
        G_FLOAT(OFS_PARM1)     = ac.infected;
        PR_ExecuteProgram(infect);
    }
    // And whether it is an elite (QC vr_attrs.qc VR_Attr_Toolgun: the page's Elite; infected or not).
    if (const func_t elite = qvr::progs::findFunction("VR_Attr_Toolgun"); elite && !e->free)
    {
        pr_global_struct->time = qcvm->time;
        pr_global_struct->self = EDICT_TO_PROG(player);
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
    agaltammo::toolgunForce() = sel.armed ? (ac.altAmmo ? 1 : 0) : -1;
    edict_t* e                = box3d::spawnClass(sel.classname,
                                                  origin,
                                                  angles,
                                                  sel.setModel ? sel.model : nullptr,
                                                  sel.key[0] ? sel.key : nullptr,
                                                  sel.value,
                                                  false,
                                                  sel.weaponFlags,
                                                  sel.key2[0] ? sel.key2 : nullptr,
                                                  sel.value2);
    agaltammo::toolgunForce() = -1;
    if (hold)
    {
        *hold = held;
    }
    if (e && sel.armed)
    {
        armedArmour(toolact::actor(), e, ac);
    }
    else if (e && beast && sv.active)
    {
        const progs::ServerVm vm;
        if (!e->free && beastarmour::wears(e))
        {
            toolArmour(toolact::actor(), e, ac.beastArmour, ac.beastPieces);
        }
    }
    return e;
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

// Whether the Spawn action `a` names a choice's class, field, values and (where one is set on it) model.
[[nodiscard]] bool names(const toolact::Action& a,
                         const char*            classname,
                         const char*            key,
                         float                  value,
                         float                  weaponFlags,
                         bool                   setModel,
                         const char*            model)
{
    return !ZA_STRCMP(a.classname, classname) && !ZA_STRCMP(a.key, key ? key : "") && a.value == value &&
           a.weaponFlags == weaponFlags && !a.key2[0] && ((a.flags & toolact::spawnSetModel) != 0) == setModel &&
           (!setModel || !ZA_STRCMP(a.model, model));
}

// (review1222) A remote player's Spawn action `a`: the choice it names, made from the server's own spawn list or read
// from its entities, never taken as sent (a class is a function to run, a key any field of the entity: a function too).
// False: the panel offers no such choice.
[[nodiscard]] bool remoteChoice(const toolact::Action& a, Selection& sel)
{
    const auto listed = [&a](int i)
    {
        const Spawnable& s = spawnables[i];
        return names(a, s.classname, s.key, s.value, s.weaponFlags, s.setModel, s.model) && entryAvailable(s);
    };
    if (a.num >= 0 && a.num < spawnableTotal && listed(a.num))
    {
        buildChoice(a.num, sel);
        return true;
    }
    for (int i = 0; i < spawnableTotal; i++) // (picked, or another build's list: its numbers are not ours)
    {
        if (listed(i))
        {
            buildChoice(i, sel);
            return true;
        }
    }
    // Picked: a thing in the game, as the picker reads it.
    const bool weapon = !ZA_STRCMP(a.classname, "func_weapon_grabbable");
    bool       found  = false;
    progs::forEachEdict(svs.maxclients + 1,
                        [&](edict_t* e)
    {
        const char* const klass = PR_GetString(e->v.classname);
        Selection         p;
        if (!found && (!ZA_STRCMP(klass, a.classname) || (weapon && !ZA_STRCMP(klass, "thrown_weapon")) || armedOgre(e)) &&
            pickRead(e, p) && names(a, p.classname, p.key, p.value, p.weaponFlags, p.setModel, p.model))
        {
            sel   = p;
            found = true;
        }
    });
    if (found)
    {
        return true;
    }
    // Picked, and gone since: a class on the list, with the spawnflags it had (the one field a picked one keeps).
    const bool flagged = !ZA_STRCMP(a.key, "spawnflags") && a.value >= 0.f && a.value <= 16777215.f;
    for (int i = 0; i < spawnableTotal; i++)
    {
        const Spawnable& s = spawnables[i];
        if ((flagged || (!a.key[0] && a.value == 0.f)) && (!s.key || !ZA_STRCMP(s.key, "spawnflags")) &&
            names(a, s.classname, a.key, a.value, 0.f, s.setModel, s.model) && entryAvailable(s))
        {
            buildChoice(i, sel);
            sel.entry = -1;
            copyText(sel.key, sizeof(sel.key), flagged ? "spawnflags" : "");
            sel.value       = a.value;
            sel.weaponFlags = 0.f;
            return true;
        }
    }
    return false;
}

// (vr_toolgun_spawn_test every) Whether the entry's Spawn action, its numbers as the wire carries them, is served to a
// remote player as the same choice.
[[nodiscard]] bool remoteMayAsk(int entry)
{
    Selection sel, got;
    buildChoice(entry, sel);
    toolact::Action a = spawnAction(sel, glm::vec3{0.f}, glm::vec3{0.f});
    a.value           = strtof(va("%.7g", static_cast<double>(a.value)), nullptr);
    a.weaponFlags     = strtof(va("%.7g", static_cast<double>(a.weaponFlags)), nullptr);
    return remoteChoice(a, got) && got.entry == entry && !ZA_STRCMP(got.classname, sel.classname) &&
           !ZA_STRCMP(got.model, sel.model) && !ZA_STRCMP(got.key, sel.key) && got.value == sel.value &&
           got.weaponFlags == sel.weaponFlags && got.setModel == sel.setModel;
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
    if (sel.armed)
    {
        // The creator chooses the row and hands. Only the server chooses
        // their class, models and spawn fields from its current catalogue.
        armedRefresh();
        const int right = a.value >= -1.f && a.value < armedCodeTop ? static_cast<int>(a.value) : -2;
        const int left  = a.value2 >= 0.f && a.value2 < armedCodeTop ? static_cast<int>(a.value2) : -1;
        if (!toolgun::armed::listed(sel.kind) || right < -1 || left < 0 || static_cast<float>(right) != a.value ||
            static_cast<float>(left) != a.value2 || (right > 0 && !toolgun::armed::fits(sel.kind, right)) ||
            (left && !toolgun::armed::pairs(sel.kind, right, left)) ||
            ZA_STRCMP(sel.classname, toolgun::armed::kindSpawn(sel.kind)))
            return {};
        sel.entry       = -1;
        sel.setModel    = false;
        sel.weaponFlags = 0.f;
        copyText(sel.model, sizeof(sel.model), toolgun::armed::kindModel(sel.kind));
        copyText(sel.key, sizeof(sel.key), "weapon");
        copyText(sel.key2, sizeof(sel.key2), "weapon2");
    }
    else if (!toolact::actorIsHost() && !remoteChoice(a, sel))
    {
        Con_DPrintf("toolgun: a remote player's Spawn of %s refused: not on the spawn list, nor in the game\n", a.classname);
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
    const bool strung = (a.flags & spawnStrung) != 0 && climbrope::isRopeClass(sel.classname);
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
            p.armed       = sel.armed;
            p.altAmmo     = ac.altAmmo;
            p.beast       = beastArmourChosen(sel, ac);
            p.asMap       = asMap;
            for (int i = 0; i < 6; ++i)
                p.armour[i] = a.armour[i];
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

namespace qvr::toolgun::local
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
    pr_global_struct->self = EDICT_TO_PROG(toolact::actor()); // (the player who fired, not player 1)
    G_INT(OFS_PARM0)       = EDICT_TO_PROG(e);
    PR_ExecuteProgram(fn);
    if (!quiet)
    {
        Con_Printf("toolgun: removed %d %s\n", num, name);
    }
}

} // namespace qvr::toolgun::local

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

namespace qvr::toolgun::local
{

// The host's own removal (its tests, the ghost's probe): through the one path, trusted.
void hostRemove(edict_t* player, int num, bool quiet)
{
    toolact::Action a;
    a.op    = toolact::Op::Remove;
    a.num   = num;
    a.flags = quiet ? toolact::spawnQuiet : 0;
    (void)toolact::submitFor(player, a);
}
