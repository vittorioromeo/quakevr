// Included by vr_scenario.cpp. Host-side deliveries use exactly the same catalogue as a scenario.
// Retakes deliberately reload the BSP, including cut ropes, ambient effects and carved terrain.
struct SpillwayCast
{
    int enemy[32][2]{};
};
static seat::SharedWorld<SpillwayCast, seat::Replication::Authoritative> spillwayCast{"Spillway cast"};

static void spillwayCommand()
{
    if (Cmd_Argc() != 3)
    {
        Con_Printf("vr_spill <1..32> <kit | clear | reset | station action>\n");
        return;
    }
    const int bay = Q_atoi(Cmd_Argv(1));
    if (bay < 1 || bay > 32 || !sv.active || q_strcasecmp(sv.name, "vrspillway") || isDedicated)
        return;
    const char* action = Cmd_Argv(2);
    const int   lane   = (bay - 1) / 8;
    const float s      = lane % 2 == 0 ? 1.f : -1.f;
    const float x      = -1056.f + lane * 704.f;
    const float y      = (-2384.f + ((bay - 1) % 8) * 624.f) * s;
    const float yaw    = s > 0 ? 270.f : 90.f;
    if (!q_strcasecmp(action, "reset"))
    {
        if (svs.maxclients > 1)
        {
            Con_Printf("Spillway: full retakes are single-player only.\n");
            return;
        }
        if (launch("spillway", ""))
        {
            state.run.hasStart = state.run.hasStartYaw = true;
            state.run.start[0]                         = x;
            state.run.start[1]                         = y;
            state.run.start[2]                         = 26.f;
            state.run.startYaw                         = s > 0 ? 90.f : 270.f;
        }
        return;
    }

    const progs::ServerVm vm;
    edict_t*              p = progs::loopbackPlayer(0);
    if (!p)
        return;
    auto& opponents = spillwayCast.get().enemy[bay - 1];
    auto  removeOne = [&](int& opponent)
    {
        edict_t* old = opponent > 0 && opponent < sv.qcvm.num_edicts ? progs::edictAt(opponent) : nullptr;
        if (old && !old->free && !q_strncasecmp(PR_GetString(old->v.classname), "monster_", 8))
        {
            toolact::Action remove;
            remove.op  = toolact::Op::Remove;
            remove.num = opponent;
            if (!toolact::submitFor(p, remove).ok)
            {
                Con_Printf("Spillway: release the opponent before replacing it\n");
                return false;
            }
        }
        opponent = 0;
        return true;
    };
    auto clear = [&] { return removeOne(opponents[0]) && removeOne(opponents[1]); };
    auto put   = [&](const char* label, float across, float along, float height = 0.f)
    {
        const int       entry = findEntry(label);
        const glm::vec3 at{x + across * s, y + along * s, height};
        edict_t*        spawned = entry < 0 ? nullptr : toolgun::spawnEntryAt(p, entry, at, yaw, false, true);
        if (!spawned)
            Con_Printf("Spillway: could not place %s\n", label);
        else
            Con_Printf("Spillway %d: %s\n", bay, label);
        return spawned;
    };
    auto tray = [&](const char* a, const char* b, const char* c = nullptr, const char* d = nullptr)
    {
        const char* kit[] = {a, b, c, d};
        const int   slots = d ? 4 : c ? 3 : 2;
        for (int i = 0; i < slots; ++i)
        {
            if (edict_t* e = put(kit[i], -170.f + 120.f * i / (slots - 1), 146, 34); e && bay == 8)
            {
                const auto& f    = progs::fields();
                edict_t*    w    = spawnedWeapon(p, e, {});
                const int   inst = !w || f.weaponinst < 0 ? 0 : progs::fieldInt(w, f.weaponinst);
                if (inst > 0 && f.wi_clip >= 0 && !PROG_TO_EDICT(inst)->free)
                {
                    progs::setFieldFloat(PROG_TO_EDICT(inst), f.wi_clip, 3.f);
                    Con_Printf("Spillway: three rounds loaded\n");
                }
            }
        }
        Cbuf_AddText("give s 100\ngive r 100\ngive n 200\ngive c 100\n");
    };
    auto is = [&](const char* key) { return !q_strcasecmp(action, key); };
    if (is("status"))
    {
        const auto& f = progs::fields();
        Con_Printf("Spillway %d: starting holsters %.0f %.0f\n",
                   bay,
                   progs::fieldFloatOr(p, f.holsterweapon2, 0.f),
                   progs::fieldFloatOr(p, f.holsterweapon3, 0.f));
        for (int num : opponents)
        {
            if (num > 0 && num < sv.qcvm.num_edicts && !progs::edictAt(num)->free)
            {
                const auto& v = progs::edictAt(num)->v;
                Con_Printf("Spillway %d: %s health %.0f at %.0f %.0f %.0f\n",
                           bay,
                           PR_GetString(v.classname),
                           v.health,
                           v.origin[0],
                           v.origin[1],
                           v.origin[2]);
            }
        }
    }
    else if (is("kit"))
    {
        switch (bay)
        {
            case 4:
                tray("Super Nailgun", "Super Nailgun");
                break;
            case 5:
            case 18:
            case 21:
            case 22:
                put("Rocket Launcher", -160, 146, 34);
                put("Rockets", -62, 146, 34);
                Cbuf_AddText("give r 100\n");
                break;
            case 8:
                tray("Nail Pistol", "Nail Pistol");
                break;
            case 9:
                put("Wooden Crate", 64, 154);
                put("Wooden Crate", 148, 178);
                break;
            case 13:
            case 23:
            case 25:
                tray("Shotgun", "Nailgun");
                break;
            case 14:
                tray("Shotgun", "Bayonet", "Dagger", "Super Shotgun");
                break;
            case 15:
                tray("Heavy Revolver", "Heavy Revolver");
                break;
            case 16:
                tray("Nailgun", "Nail Pistol");
                break;
            case 24:
                tray("Axe", "Dagger", "Spear");
                break;
            case 17:
                tray("Axe", "Dagger");
                break;
            case 19:
                tray("Drill", "Drill");
                break;
            case 20:
                tray("Dynamite Stick", "Dynamite Bundle");
                break;
            case 27:
                tray("Knight's Sword", "Axe", "Chainsaw");
                break;
            case 30:
            case 31:
                tray("Drill", "Rocket Launcher");
                break;
        }
    }
    else if (is("lava"))
        tray("DoE Lava Nails", "Nail Pistol");
    else if (is("guns"))
        tray("Shotgun", "Nailgun");
    else if (is("props"))
    {
        put("Barrel", 18, 123);
        put("Wooden Crate", 110, 125);
    }
    else if (is("quad"))
        put("Quad Damage", 50, 80);
    else if (is("press") && bay == 12)
    {
        progs::forEachEdict(svs.maxclients + 1,
                            [&](edict_t* e)
        {
            if (!e->v.use || q_strcasecmp(PR_GetString(e->v.targetname), "spillpress"))
                return;
            const int oldSelf = pr_global_struct->self, oldOther = pr_global_struct->other;
            pr_global_struct->time  = qcvm->time;
            pr_global_struct->self  = EDICT_TO_PROG(e);
            pr_global_struct->other = EDICT_TO_PROG(p);
            PR_ExecuteProgram(e->v.use);
            pr_global_struct->self  = oldSelf;
            pr_global_struct->other = oldOther;
            Con_Printf("Spillway 12: press cycled\n");
        });
    }
    else if (is("clear"))
    {
        if (clear())
            Con_Printf("Spillway %d: cleared\n", bay);
    }
    else if (is("ogre") || is("driller"))
    {
        if (!clear())
            return;
        const bool drill = is("driller");
        if (edict_t* e = box3d::spawnClass("monster_vr_ogre",
                                           {x, y + s * 330, 25.f},
                                           {0.f, yaw, 0.f},
                                           nullptr,
                                           "weapon",
                                           drill ? 107 : 14,
                                           false,
                                           0.f,
                                           "weapon2",
                                           drill ? 6 : 8))
        {
            opponents[0] = NUM_FOR_EDICT(e);
            Con_Printf("Spillway %d: armed ogre\n", bay);
        }
        else
            Con_Printf("Spillway: could not place armed ogre\n");
    }
    else
    {
        struct Target
        {
            const char* key;
            const char* label;
        };
        constexpr Target targets[] =
            {{"grunt", "Armed Grunt: Shotgun"},
             {"sword", "Armed Enforcer: Sword"},
             {"axe", "Armed Grunt: Axe"},
             {"zombie", "Zombie"},
             {"wall", "Crucified Zombie"},
             {"hammer", "Armed Grunt: Hunter Ogre's Hammer"},
             {"dog", "Armed Grunt: Shotgun"},
             {"scavenge", "Armed Grunt: Fists"},
             {"pair", "Armed Grunt: Axe"},
             {"elite", "Armed Grunt: Super Shotgun"},
             {"fiend", "Fiend"},
             {"scrag", "Scrag"}};
        for (const Target& t : targets)
        {
            if (!is(t.key))
                continue;
            if (!clear())
                return;
            const bool  pair     = is("scavenge") || is("pair") || is("elite");
            const float distance = is("wall") ? 355.f : bay == 23 ? 157.f : pair ? 310.f : 282.f;
            const float height   = is("wall") ? 28.f : is("pair") ? -24.f : is("scrag") ? 66.f : 0.f;
            for (int j = 0; j < (pair ? 2 : 1); ++j)
            {
                const char* label = j && is("scavenge") ? "Armed Grunt: Shotgun" : t.label;
                edict_t*    e     = put(label, pair ? (j ? 60.f : -60.f) : 0.f, distance, height);
                if (!e)
                    continue;
                opponents[j] = NUM_FOR_EDICT(e);
                if (is("scavenge"))
                    e->v.ammo_nails = 0;
                if (is("scrag") && agarmor::giveFor(p, opponents[j], 3, agarmor::allMaskBits))
                    Con_Printf("Spillway 25: plate mask %.0f\n", progs::fieldFloatOr(e, progs::fields().vr_ar_mask, 0.f));
                // Use the same attributes as the toolgun, applied to this spawn only.
                auto attribute = [&](func_t fn, int value)
                {
                    const int oldSelf      = pr_global_struct->self;
                    pr_global_struct->time = qcvm->time;
                    pr_global_struct->self = EDICT_TO_PROG(p);
                    G_INT(OFS_PARM0)       = EDICT_TO_PROG(e);
                    G_FLOAT(OFS_PARM1)     = static_cast<float>(value);
                    PR_ExecuteProgram(fn);
                    pr_global_struct->self = oldSelf;
                };
                if (is("elite"))
                {
                    if (const func_t fn = progs::findFunction("VR_Attr_Toolgun"))
                        attribute(fn, j);
                }
                if (is("dog"))
                {
                    const func_t infect = progs::findFunction("VR_Infect_Toolgun");
                    const func_t name   = progs::findFunction("VR_Infect_UiName");
                    const int    count  = static_cast<int>(progs::qcFloat(progs::findFunction("VR_Infect_UiCount")));
                    for (int row = 1; infect && name && row < count; ++row)
                    {
                        char species[64]{};
                        progs::qcText(species, sizeof(species), name, static_cast<float>(row));
                        if (q_strcasecmp(species, "Dog") && q_strcasecmp(species, "Rottweiler"))
                            continue;
                        attribute(infect, row);
                        Con_Printf("Spillway 13: dog infection\n");
                        break;
                    }
                }
            }
            break;
        }
    }
}
