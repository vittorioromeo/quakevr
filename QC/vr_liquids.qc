// ----------------------------------------------------------------------------
// VR: monsters hurt by slime and lava (vr_enemy_liquid_damage, the Gameplay menu's "Enemies Hurt by Liquids").
//
// In id's QuakeC only the player is hurt by liquids (WaterMove, client.qc): a monster walked or was shoved into
// slime or lava and stood there unharmed (a shove's landing burned it once, VR_Shove_Landed, and hipnotic's
// gremlins die in lava). Now a monster in slime or lava burns as the player does, by how deep it is in it (its
// waterlevel, measured as the engine measures the player's: 1 the feet, 2 the waist, 3 the eyes):
//
//   lava   10 x waterlevel every 0.2 s (50, 100, 150 a second)
//   slime   4 x waterlevel every second (4, 8, 12 a second)
//   water   12 seconds of breath, then escalating damage once a second; a ragdoll breathes at its physical head
//           (out of breath standing, a grunt, enforcer, knight, death knight, ogre or zombie first struggles as a
//           ragdoll, vr_ragdoll_active_drown: paddling for the surface, then up where it can stand)
//
// It is the liquid's damage (no attacker, as the player's): no quad, no Damage to Enemies multiplier, no hit push,
// no gore spray. The monster's own pain code runs (its pain sounds and flinches, at its own pace), and it dies by
// its own death code (a big monster in deep lava goes past its gib health and bursts, as usual). Its corpse is left
// alone (no gibs bursting out of a pool a while later). Lava sizzles as the monster goes in, and it smokes and throws
// embers while it burns; slime hisses as it goes in.
//
// Immune:
//   fish, eels (FL_SWIM)                 their liquid is their home, whatever it is
//   Chthon, Shub-Niggurath, Armagon,     bosses: scripted deaths, and Chthon and the lava lord live in lava
//   the dragon, the lava lord (Hephaestus)
//   the firing range's dummy             reports hits, never hurt (vr_dummy.qc)
// Special:
//   zombies                              lava burns them up at once (gibs: nothing less kills a zombie);
//                                        slime's small ticks are shrugged off as any small hit (zombie_pain)
// Everyone else burns: shamblers too.
//
// Scanned once a server frame (StartFrame): every monster is looked at each 0.1 s, and one in slime or lava at
// its liquid's pace.
// ----------------------------------------------------------------------------

.float vr_liquid_next; // when the monster is next looked at (in slime or lava: when it next burns)
.float vr_liquid_in;   // the liquid it was in when last looked at (CONTENT_*, 0 none), for the sound going in
.float vr_liquid_air;  // remaining breath deadline (0: has not been submerged)
.float vr_liquid_drown; // next drowning tick
.float vr_liquid_dmg; // escalating drowning damage, independent of monster attack fields

float VR_LIQUID_LOOK = 0.1; // seconds between looks at a monster out of slime and lava

float vr_liquid_type; // set by VR_Liquid_Level: the liquid at the feet

// ----------------------------------------------------------------------------
// The liquid tests, one place (DYNAMIC_SPAWNS.md, "Prerequisites available"; the systems audit's 1.1: lightning's,
// fire's and the shove's own copies merged here, each answer unchanged).

// A liquid's contents: water, slime or lava.
float(float xContents) VR_Liquid_Is = { return xContents <= CONTENT_WATER && xContents >= CONTENT_LAVA; };

// Water or slime (what douses fire, wets, carries lightning's shock as water): not lava.
float(float xContents) VR_Liquid_IsWet = { return xContents == CONTENT_WATER || xContents == CONTENT_SLIME; };

// Water or slime at `p` (fire put out: a flame, a lava nail; VR_Burn_*).
float(vector p) VR_Liquid_WetAt = { return VR_Liquid_IsWet(pointcontents(p)); };

// Whether `e` touches a liquid by its box (lightning's conduction, VR_LGWater_Spread): a player by its waterlevel (the
// feet in it), anything else by the middle of its box or just over its bottom.
float(entity e) VR_Liquid_Touches =
{
    if(e.flags & FL_CLIENT)
    {
        return e.waterlevel >= 1 && VR_Liquid_Is(e.watertype);
    }
    vector mid = (e.absmin + e.absmax) * 0.5;
    if(VR_Liquid_Is(pointcontents(mid)))
    {
        return TRUE;
    }
    mid_z = e.absmin_z + 2;
    return VR_Liquid_Is(pointcontents(mid));
};

// What is at `e`'s feet (a unit over its box's bottom, under its origin: the middle of its box is above shallow slime).
float(entity e) VR_Liquid_AtFeet = { return pointcontents(e.origin + '0 0 1' * (e.mins_z + 1)); };

// The liquids' burns, the player's (WaterMove) and the monsters' (VR_Liquid_Monster): `xLevel` deep (1..3) in `xKind`,
// a tick's damage (lava 10 a level, slime 4; 0 else) and how often (lava 0.2 s, slime 1 s).
float(float xKind, float xLevel) VR_Liquid_BurnDamage =
{
    if(xKind == CONTENT_LAVA) return 10 * xLevel;
    if(xKind == CONTENT_SLIME) return 4 * xLevel;
    return 0;
};
float(float xKind) VR_Liquid_BurnEvery = { return xKind == CONTENT_LAVA ? 0.2 : 1; };

// Landing in one (a shove's slide over a ledge, VR_Shove_Landed): lava 100, slime 30, else 0.
float(float xKind) VR_Liquid_LandDamage =
{
    if(xKind == CONTENT_LAVA) return 100;
    if(xKind == CONTENT_SLIME) return 30;
    return 0;
};

float(entity e) VR_Knockdown_Drown; // (vr_knockdown.qc: a drowning monster struggles as a ragdoll)

// How deep `e` is in liquid, as the engine measures the player's waterlevel: 0 out of it, 1 the feet, 2 the waist,
// 3 the eyes. vr_liquid_type: the liquid (CONTENT_WATER, CONTENT_SLIME, CONTENT_LAVA; else CONTENT_EMPTY).
float(entity e) VR_Liquid_Level =
{
    // A knockdown's bounding box surrounds the whole body. Its animated head,
    // rather than its old standing view offset, determines whether it can breathe.
    if(isragdoll(e))
    {
        vector head = ragdollcut(e, 6);
        float headContents = pointcontents(head);
        if(headContents <= CONTENT_WATER && headContents >= CONTENT_LAVA)
        {
            vr_liquid_type = headContents;
            return 3;
        }
    }
    vector p = e.origin;
    p_z = e.origin_z + e.mins_z + 1;
    float c = pointcontents(p);
    if(c != CONTENT_WATER && c != CONTENT_SLIME && c != CONTENT_LAVA)
    {
        vr_liquid_type = CONTENT_EMPTY;
        return 0;
    }
    vr_liquid_type = c;

    p_z = e.origin_z + (e.mins_z + e.maxs_z) * 0.5;
    c = pointcontents(p);
    if(c > CONTENT_WATER || c < CONTENT_LAVA)
    {
        return 1;
    }

    // The eyes (walkmonster_start_go's view_ofs), else three quarters of the way up.
    if(isragdoll(e))
    {
        p = ragdollcut(e, 6);
    }
    else if(e.view_ofs_z > 0)
    {
        p_z = e.origin_z + e.view_ofs_z;
    }
    else
    {
        p_z = e.origin_z + e.mins_z + (e.maxs_z - e.mins_z) * 0.75;
    }
    c = pointcontents(p);
    if(c > CONTENT_WATER || c < CONTENT_LAVA)
    {
        return 2;
    }
    return 3;
};

float(entity e) VR_Liquid_Immune =
{
    if(e.flags & FL_SWIM)
    {
        return TRUE;
    }
    if(e.classname == "monster_boss" || e.classname == "monster_oldone" || e.classname == "monster_oldone_new" || e.classname == "monster_armagon" ||
       e.classname == "monster_dragon" || e.classname == "monster_lava_man" || VR_IsDummy(e))
    {
        return TRUE;
    }
    // Dawn of the Machine (upstream SPAWNFLAG_NO_CONTENTS_DAMAGE): a monster flagged 16384 stands in lava unharmed (the boss
    // map's knights waiting in the lava behind the arena's doors).
    if(MG3_Campaign() && (e.spawnflags & 16384) && (e.flags & FL_MONSTER))
    {
        return TRUE;
    }
    return FALSE;
};

// Smoke and embers where the burning monster meets the lava's surface.
void(entity e) VR_Liquid_BurnEffect =
{
    vector top = e.origin + '0 0 1' * (e.maxs_z + 8);
    vector at = liquidentry(top, e.origin + '0 0 1' * e.mins_z);
    if(at == top)
    {
        at = e.origin;
    }
    vector r = '1 0 0' * crandom() * e.maxs_x * 0.6 + '0 1 0' * crandom() * e.maxs_y * 0.6;
    particle2(at + r, '0 0 1', QVR_PARTICLE_PRESET_LAVASPIKE, 6); // embers (the lava nails' sparkles)
    particle2(at + r, '0 0 1', QVR_PARTICLE_PRESET_SMOKE, 4);
};

// `hurt`: vr_enemy_liquid_damage (without, only vr_debug_shots' log: a monster in slime or lava unharmed).
void(entity e, float hurt) VR_Liquid_Monster =
{
    e.vr_liquid_next = time + VR_LIQUID_LOOK;

    // Alive (not a corpse, vr_corpse_gib, nor a dying one, whose takedamage is off).
    if(e.health <= 0)
    {
        return;
    }
    if(VR_Liquid_Immune(e))
    {
        return;
    }

    float level = VR_Liquid_Level(e);
    if(VR_Liquid_IsWet(vr_liquid_type))
    {
        VR_Status_Soak(e, level); // (wet: the status component, vr_status.qc)
    }
    float kind = vr_liquid_type;
    if(kind == CONTENT_WATER && level == 3 && hurt)
    {
        if(!e.vr_liquid_air)
        {
            e.vr_liquid_air = time + 12;
            e.vr_liquid_dmg = 2;
        }
        if(time >= e.vr_liquid_air && time >= e.vr_liquid_drown)
        {
            e.vr_liquid_drown = time + 1;
            // Out of breath, standing: a grunt, an enforcer, a knight ... struggles as a ragdoll (vr_knockdown.qc,
            // VR_Knockdown_Drown): paddling for the surface and where it can stand; this tick spared.
            if(VR_Knockdown_Drown(e))
            {
                e.vr_liquid_in = kind;
                return;
            }
            e.vr_liquid_dmg = min(15, e.vr_liquid_dmg + 2);
            float drownDamage = e.classname == "monster_zombie" ? e.health + 40 : e.vr_liquid_dmg;
            T_Damage(e, world, world, drownDamage);
            dprint(sprintf("liquid: %s drowned for %g, health %g\n", e.classname, e.vr_liquid_dmg, e.health));
        }
        e.vr_liquid_in = kind;
        return;
    }
    // Surfacing renews breath; standing up below the surface does not.
    e.vr_liquid_air = 0;
    e.vr_liquid_dmg = 0;
    if(kind != CONTENT_SLIME && kind != CONTENT_LAVA)
    {
        e.vr_liquid_in = kind;
        return;
    }

    if(!hurt)
    {
        e.vr_liquid_in = 0;
        e.vr_liquid_next = time + 1;
        dprint(sprintf("liquid: %s in %s (level %g) not burnt (vr_enemy_liquid_damage 0) at %g s, health %g\n",
            e.classname, kind == CONTENT_LAVA ? "lava" : "slime", level, time, e.health));
        return;
    }

    if(e.vr_liquid_in != kind)
    {
        e.vr_liquid_in = kind;
        if(kind == CONTENT_LAVA)
        {
            sound(e, CHAN_BODY, "player/inlava.wav", 1, ATTN_NORM);
        }
        else
        {
            sound(e, CHAN_BODY, "player/slimbrn2.wav", 1, ATTN_NORM);
        }
    }

    float dmg;
    if(kind == CONTENT_LAVA)
    {
        e.vr_liquid_next = time + VR_Liquid_BurnEvery(kind);
        dmg = VR_Liquid_BurnDamage(kind, level);
        if(e.health > 0 && e.classname == "monster_zombie")
        {
            dmg = e.health + 40; // burnt up: a zombie only dies of a hit its size (zombie_pain)
        }
        VR_Liquid_BurnEffect(e);
    }
    else
    {
        e.vr_liquid_next = time + VR_Liquid_BurnEvery(kind);
        dmg = VR_Liquid_BurnDamage(kind, level);
    }

    T_Damage(e, world, world, dmg);
    if(cvar_hget(cvarh_vr_debug_shots))
    {
        dprint(sprintf("liquid: %s in %s (level %g) burnt for %g at %g s, health %g\n", e.classname,
            kind == CONTENT_LAVA ? "lava" : "slime", level, dmg, time, e.health));
    }
};

// StartFrame: monsters burn in slime/lava and drown with their heads underwater.
void() VR_Liquids_Frame =
{
    float hurt = cvar_hget(cvarh_vr_enemy_liquid_damage);
    if(!hurt && !cvar_hget(cvarh_vr_debug_shots))
    {
        return;
    }

    entity e = findflagsdue(world, flags, FL_MONSTER, vr_liquid_next, time, takedamage); // live order, interval/eligibility gates in the engine (vr_builtins.cpp)
    while(e)
    {
        VR_Liquid_Monster(e, hurt);
        e = findflagsdue(e, flags, FL_MONSTER, vr_liquid_next, time, takedamage);
    }
};

// ----------------------------------------------------------------------------
// VR: the player's breath under water (vr_air_supply, the Swimming menu's "Air Supply"): id's 12 seconds before
// drowning starts, times the setting (1 to 4). Swimming with your arms is slower than with a key, so the same
// underwater passage takes longer (archive/ROUND21.md, "Swimming: air supply"). Used wherever WaterMove and the suits fill
// the lungs (client.qc); the drowning damage, once it starts, and the suits' own time are id's.
float() VR_AirSupply =
{
    local float scale = cvar_hget(cvarh_vr_air_supply);
    if(scale < 1)
        scale = 1;
    if(scale > 4)
        scale = 4;
    return 12 * scale;
};
