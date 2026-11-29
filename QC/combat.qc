// combat.qc

float IsExplosionDamage;

// VR: what kind of blow the next T_Damage is, for the firing range's training dummy (vr_dummy.qc),
// which reports every hit. Attacks that their inflictor alone does not tell apart set these just
// before their T_Damage (VR_Hit_Begin) and clear them after (VR_Hit_End); the rest (missiles,
// thrown things, deflected projectiles) the dummy works out from the inflictor.
float QVR_HITKIND_NONE     = 0; // worked out from the inflictor
float QVR_HITKIND_MELEE    = 1; // a swing of a hand (hit_hand): fist, weapon or a gun used as a club
float vr_melee_slap; // the blow being struck is a slap (vr_melee.qc VR_MKIND_SLAP; set around the weapons' melee by
                     // PlayerVRMeleeImpl, client.qc): its own sound, no blood, gore or overkill (T_DamageImpl)
float QVR_HITKIND_HEADBUTT = 2;
float QVR_HITKIND_BASH     = 3; // a weapon's guard driven forward (vr_bash)
float QVR_HITKIND_SHOVE    = 4; // both empty hands driven forward (vr_bash)
float QVR_HITKIND_SHOT     = 5; // a hitscan weapon (hit_hand's, or hit_weapon): shotguns, lightning
float QVR_HITKIND_SPLASH   = 6; // an explosion's (or a discharge's) radius damage
float QVR_HITKIND_BLEED    = 7; // a thrown axe stuck in it bleeding it (vr_axestick.qc): no new wound

float hit_kind;     // QVR_HITKIND_*

// The blow being dealt draws no blood (archive/ROUND22.md, "Shoves, slaps and bashes draw no blood"): a shove, a weapon's bash
// (a parry bash) or a slap keep their damage, knockback and stagger, but spray no blood, paint no wound, send no gore
// and tear no small gibs (VR_Gore_Hit, VR_Wound_Hit, VR_SmallGib_Hit, VR_Bash_Hit).
// hit_nobleed: set around a flame's, a poison's or a fire's T_Damage (the AD flamethrower's and poison sprayer's
// streams, the poison they leave, burning: vr_ad_enemyguns.qc, vr_burning.qc): it burns or poisons, it does not bleed.
float hit_nobleed;
float() VR_Hit_Bloodless =
{
    return hit_nobleed || hit_kind == QVR_HITKIND_BASH || hit_kind == QVR_HITKIND_SHOVE ||
           (hit_kind == QVR_HITKIND_MELEE && vr_melee_slap);
};
float hit_hand;     // the hand that struck or fired (-1: unknown)
string hit_weapon;  // what fired, when not the weapon in hit_hand ("": that one)
float hit_proj;     // a QVR_HITKIND_SHOT that is a projectile's hit (VR_Proj_Begin, a laser's bounce), not a hitscan's
vector hit_pos;     // where it struck ('0 0 0': unknown)
vector hit_dir;     // and going which way

// A melee blow's positional damage (weapons.qc): its damage times the zone the blow landed on.
float(entity xTarget, vector xTo, vector xDir) VR_Melee_Positional;

// The hit record (design review 6; archive/ROUND23.md, "One hit record"): where the hit being dealt struck, written once by
// its source and read by T_DamageDeal's consumers, in one vocabulary: the part positional damage has always used
// (PositionalRegion: a VR_REGION_*, Quake/vr/vr_region_shared.h, the engine hit reaction regions too; -1 none).
// A shot's or a blow's zone (VR_Hit_SetZone: PositionalDamage, VR_Melee_Positional): good for `hit_targ` this frame.
entity hit_targ;     // whom it struck (world: none)
float hit_time;      // and when
float hit_zone;      // its part
vector hit_at;       // and the point it was found at
// A shotgun blast's pellets on one target (AddMultiDamage gathers them, TraceAttack their points on its flesh;
// ApplyMultiDamage deals them, with hit_blast set around that damage only).
float hit_blast;     // inside a blast's damage: the pellets below are its
float hit_pellets;   // how many struck
vector hit_pelparts; // of those, at the head (x), a limb (y), the legs (z)
float hit_pelhits;   // the ones on its flesh (VR_HitReact_Pellet): how many,
vector hit_pelsum;   // their points summed
vector hit_peldir;   // and their directions summed

void(entity xTarg, float xZone, vector xAt) VR_Hit_SetZone =
{
    hit_targ = xTarg;
    hit_time = time;
    hit_zone = xZone;
    hit_at = xAt;
};

// Whether the record's zone is `xTarg`'s, this frame.
float(entity xTarg) VR_Hit_On =
{
    return hit_targ == xTarg && hit_time == time;
};

// The zone a shot or a blow found on `xTarg` this frame (-1: none).
float(entity xTarg) VR_Hit_Zone =
{
    return VR_Hit_On(xTarg) ? hit_zone : -1;
};

// The blast's pellets (0: not inside a blast's damage).
float() VR_Hit_Pellets =
{
    return hit_blast ? hit_pellets : 0;
};

// The part most of a blast's pellets struck: the head if half of them, else the legs if most, else a limb if most
// (with `xLimbs`), else the body.
float(float xLimbs) VR_Hit_PelletPart =
{
    if(hit_pelparts_x * 2 >= hit_pellets)
    {
        return 1;
    }
    if(hit_pelparts_z * 2 > hit_pellets)
    {
        return 3;
    }
    if(xLimbs && hit_pelparts_y * 2 > hit_pellets)
    {
        return 2;
    }
    return 0;
};

// The hit being dealt is the lightning gun's discharge under water (a splash its own attacker's, a player's): a shock
// everywhere (the corpses, the small gibs, the wounds, the gore, the gib speed; his call 2026-11-01), not a blast.
float(entity xInflictor, entity xAttacker) VR_Hit_Discharge =
{
    return hit_kind == QVR_HITKIND_SPLASH && xInflictor == xAttacker && (xAttacker.flags & FL_CLIENT);
};

// The hit being dealt is a blast's: its splash or an explosion's own damage (IsExplosionDamage), not the discharge.
float(entity xInflictor, entity xAttacker) VR_Hit_Blast =
{
    return (hit_kind == QVR_HITKIND_SPLASH || IsExplosionDamage) && !VR_Hit_Discharge(xInflictor, xAttacker);
};

// Where the hit being dealt struck `xTarg` and which way it went: one rule for the wounds, the gore and the flinch (his
// call 2026-11-01; ROUND23 "One hit record, part 5"). Into hit_where and hit_whereway ('0 0 0': no way known).
// - A blast: the point of xTarg's box nearest the blast, going away from it.
// - Else the point: this target's record (VR_Hit_On: its zone's point, else the record's) within HIT_NEAR of its
//   middle, else a missile's origin (where it touched) within HIT_NEAR, else the middle. The way: `xDir` (the record's
//   or the consumer's own) when known, else a missile's flight, else from the attacker's middle (else the inflictor's).
float HIT_NEAR = 96;
vector hit_where;
vector hit_whereway;
void(entity xTarg, entity xInflictor, entity xAttacker, vector xDir) VR_Hit_Where =
{
    vector mid = (xTarg.absmin + xTarg.absmax) * 0.5;
    if(VR_Hit_Blast(xInflictor, xAttacker))
    {
        vector at = xInflictor.origin;
        at_x = min(max(at_x, xTarg.absmin_x), xTarg.absmax_x);
        at_y = min(max(at_y, xTarg.absmin_y), xTarg.absmax_y);
        at_z = min(max(at_z, xTarg.absmin_z), xTarg.absmax_z);
        hit_where = at;
        hit_whereway = mid - xInflictor.origin;
        return;
    }
    float missile = xInflictor != xTarg && xInflictor != world && !(xInflictor.flags & (FL_MONSTER | FL_CLIENT));
    vector p = '0 0 0';
    if(VR_Hit_On(xTarg))
    {
        p = hit_at != '0 0 0' ? hit_at : hit_pos;
    }
    hit_where = mid;
    if(p != '0 0 0' && vlen(p - mid) < HIT_NEAR)
    {
        hit_where = p;
    }
    else if(missile && vlen(xInflictor.origin - mid) < HIT_NEAR)
    {
        hit_where = xInflictor.origin;
    }
    hit_whereway = xDir;
    if(hit_whereway != '0 0 0')
    {
        return;
    }
    if(missile && xInflictor.velocity != '0 0 0')
    {
        hit_whereway = xInflictor.velocity; // a missile's flight
    }
    else if(xAttacker != xTarg && xAttacker != world)
    {
        hit_whereway = mid - (xAttacker.absmin + xAttacker.absmax) * 0.5;
    }
    else if(xInflictor != xTarg && xInflictor != world)
    {
        hit_whereway = mid - (xInflictor.absmin + xInflictor.absmax) * 0.5;
    }
};

// The blow VRMeleeDmg last priced, inside a hand's VR_Hit_Begin .. VR_Hit_End: its strength from speed alone
// (mh_core; 0: none, as a test's or a headbutt's damage) and its hand.
float vr_mdmg_core;
float vr_mdmg_hand;

// The record's kind, hand, point and direction are written by VR_Hit_Begin (or its variants below) just before the
// source's T_Damage and taken back by VR_Hit_End just after. A Begin inside another one (a blow kills a barrel whose
// blast hurts the next foe; radius damage inside a shot) saves the outer record and its End puts it back, so the outer
// hit's later consumers read their own hit again. A record begun in an earlier frame and never ended does not count as
// an outer one (a source that returned early): the next Begin starts afresh.
float HIT_STACK = 8;
float hit_depth;           // records begun and not yet ended
float hit_begun;           // the frame the innermost was begun in
float hit_s_kind[8];       // the outer records: kind,
float hit_s_hand[8];       // hand,
string hit_s_weapon[8];    // what fired,
float hit_s_proj[8];       // projectile,
vector hit_s_pos[8];       // point,
vector hit_s_dir[8];       // direction,
float hit_s_nobleed[8];    // bloodless,
float hit_s_core[8];       // and its priced blow's strength

void() VR_Hit_Push =
{
    if(hit_depth > 0 && hit_begun != time)
    {
        hit_depth = 0;
    }
    if(hit_depth > 0 && hit_depth <= HIT_STACK)
    {
        float i = hit_depth - 1;
        hit_s_kind[i] = hit_kind;
        hit_s_hand[i] = hit_hand;
        hit_s_weapon[i] = hit_weapon;
        hit_s_proj[i] = hit_proj;
        hit_s_pos[i] = hit_pos;
        hit_s_dir[i] = hit_dir;
        hit_s_nobleed[i] = hit_nobleed;
        hit_s_core[i] = vr_mdmg_core;
    }
    hit_depth = hit_depth + 1;
    hit_begun = time;
};

// A hit of kind `xKind` (QVR_HITKIND_*) by hand `xHand` (-1: none) at `xPos` going `xDir` ('0 0 0': unknown). What
// fired (hit_weapon), whether it bleeds and the priced blow's strength stay the outer record's until set.
void(float xKind, float xHand, vector xPos, vector xDir) VR_Hit_Begin =
{
    VR_Hit_Push();
    hit_kind = xKind;
    hit_hand = xHand;
    hit_pos = xPos;
    hit_dir = xDir;
    hit_proj = FALSE;
};

// A projectile's hit (a nail, a laser bolt, a lava ball: VR_Proj_Begin), tagged a shot where it struck.
void(vector xPos, vector xDir) VR_Hit_BeginProjectile =
{
    VR_Hit_Begin(QVR_HITKIND_SHOT, -1, xPos, xDir);
    hit_proj = TRUE;
};

// A flame's, a poison's or a fire's hit (burning, the AD flamethrower's and poison sprayer's streams): no blood.
void(vector xPos, vector xDir) VR_Hit_BeginBloodless =
{
    VR_Hit_Begin(QVR_HITKIND_NONE, -1, xPos, xDir);
    hit_nobleed = TRUE;
};

// A hit inside the current record that is the same hit but of kind `xKind` (-1: the same kind) and, with
// `xBloodless`, bloodless: radius damage's splash, a ragdoll's strike (no kind), a poison's tick.
void(float xKind, float xBloodless) VR_Hit_BeginAs =
{
    VR_Hit_Push();
    if(xKind >= 0)
    {
        hit_kind = xKind;
    }
    if(xBloodless)
    {
        hit_nobleed = TRUE;
    }
};

// Where the current record's hit struck, found after its Begin (a swing's last trace: VRMeleeHitAt).
void(vector xPos, vector xDir) VR_Hit_At =
{
    hit_pos = xPos;
    hit_dir = xDir;
};

// The hit being dealt is a hitscan shot's (the shotguns', the guns', lightning), not a projectile's: a projectile's
// kind is its inflictor's (a nail's wound dents and bleeds as a bullet's; the hitscan's "other" is lightning).
float() VR_Hit_Hitscan =
{
    return hit_kind == QVR_HITKIND_SHOT && !hit_proj;
};

// Hard damage caps per blow (the author, round 22): a weapon's blow deals between vr_melee_dmg_min and
// vr_melee_dmg_max times its own base damage, whatever its speed and zone: its strength from speed (mh_core) times the
// zone's multiplier `xZone` is bounded, then the rest stays multiplied in (a pommel's or the hook's share, the punch and
// slap multipliers, a counter, stamina, the weapon's Melee Damage x and weight, vr_melee_dmg_multiplier, Quad).
// `xDamage`: the blow's damage with its zone's multiplier. Only a hand's blow VRMeleeDmg priced; else as it is.
float(float xDamage, float xZone) VR_Melee_CapDamage =
{
    float c = vr_mdmg_core * xZone;
    if(hit_kind != QVR_HITKIND_MELEE || hit_hand != vr_mdmg_hand || c <= 0)
    {
        return xDamage;
    }
    float lo = max(0, cvar_hget(cvarh_vr_melee_dmg_min));
    float hi = max(lo, cvar_hget(cvarh_vr_melee_dmg_max));
    float capped = min(hi, max(lo, c));
    if(capped != c && cvar_hget(cvarh_developer) >= 2)
    {
        dprint(sprintf("melee debug: strength x zone %.2f capped to %.2f (vr_melee_dmg_min/max)\n", c, capped));
    }
    return xDamage * capped / c;
};

// The hit dealt: the outer record back, or none (also a reset outside any record).
void() VR_Hit_End =
{
    if(hit_depth > 1 && hit_begun == time)
    {
        hit_depth = hit_depth - 1;
        if(hit_depth <= HIT_STACK)
        {
            float i = hit_depth - 1;
            hit_kind = hit_s_kind[i];
            hit_hand = hit_s_hand[i];
            hit_weapon = hit_s_weapon[i];
            hit_proj = hit_s_proj[i];
            hit_pos = hit_s_pos[i];
            hit_dir = hit_s_dir[i];
            hit_nobleed = hit_s_nobleed[i];
            vr_mdmg_core = hit_s_core[i];
            return;
        }
    }
    hit_depth = 0;
    vr_mdmg_core = 0;
    hit_kind = QVR_HITKIND_NONE;
    hit_hand = -1;
    hit_weapon = "";
    hit_proj = FALSE;
    hit_pos = '0 0 0';
    hit_dir = '0 0 0';
    hit_nobleed = FALSE;
};

//============================================================================

/*
============
CanDamage

Returns true if the inflictor can directly damage the target.  Used for
explosions and melee attacks.
============
*/
float(entity targ, entity inflictor) CanDamage =
{
// bmodels need special checking because their origin is 0,0,0
    if(targ.movetype == MOVETYPE_PUSH)
    {
        traceline(inflictor.origin, 0.5 * (targ.absmin + targ.absmax), TRUE, self);
        if(trace_fraction == 1)
            return TRUE;
        if(trace_ent == targ)
            return TRUE;
        return FALSE;
    }

    traceline(inflictor.origin, targ.origin, TRUE, self);
    if(trace_fraction == 1)
        return TRUE;
    traceline(inflictor.origin, targ.origin + '15 15 0', TRUE, self);
    if(trace_fraction == 1)
        return TRUE;
    traceline(inflictor.origin, targ.origin + '-15 -15 0', TRUE, self);
    if(trace_fraction == 1)
        return TRUE;
    traceline(inflictor.origin, targ.origin + '-15 15 0', TRUE, self);
    if(trace_fraction == 1)
        return TRUE;
    traceline(inflictor.origin, targ.origin + '15 -15 0', TRUE, self);
    if(trace_fraction == 1)
        return TRUE;

    return FALSE;
};


// The firing range's training dummy that died as the grunt it stands for (vr_dummy.qc, vr_dummy_gib): not counted, no loot.
.float vr_dummy_dead;
// QVR: Dawn of the Machine's infected (vr_mg3_infected.qc): what his first death turns him into (0: none, or turned).
.float vr_mg3_infected;
// QVR: Dawn of the Machine's own monsters drawn and fought as a stock one (vr_mg3_ogre.qc MG3_MON_*: the rocket ogre an
// ogre, the demo dog a rottweiler): which it is (0: the stock monster).
.float vr_mg3_mon;

/*
============
Killed
============
*/
void(entity m) VR_Parry_Unsway;

// QVR: Survival Arena's perks read a foe's fall, with its killer at hand (vr_arena_perks.qc, compiled late).
void(entity e, entity by) VR_ARK_Kill;

void(entity targ, entity attacker) Killed =
{
    entity oself;

    if(targ.th_survive) // (a monster's own refusal to die: a Dwell boss's phase ends instead, dw_bosses.qc)
    {
        oself = self;
        self = targ;
        float kept = self.th_survive();
        self = oself;
        if(kept) { return; }
    }
    VR_Stealth_Died(targ); // QVR: its body may be noticed (vr_stealth.qc)
    AD_MonsterKilled(targ, attacker); // AD support: AD's keys on our monsters (deathtarget) in an AD map
    oself = self;
    self = targ;
    // VR: the firing range's training dummy killed by what passed by its own report (VR_Dummy_Hit; a zombie it stands as
    // beheaded: vr_decap.qc): it dies as its enemy with Dummy Dies, else it stands, unhurt (vr_dummy.qc).
    if(VR_IsDummy(self) && !VR_Dummy_Killed(self))
    {
        self = oself;
        return;
    }
    VR_Stealth_Killed(targ, attacker); // QVR: killed unawares: the others near it turn on him, its cry heard (vr_stealth.qc)
    targ.vr_ai_gate = 0; // (a dead monster's, its head's or its gibs': no gate route left for portal tosses)
    VR_Parry_Unsway(targ); // (killed staggered: it dies upright)

    if(self.health < -99)
    {
        self.health = -99;        // don't let sbar look bad if a player
    }

//MED
    if(self.charmed)
    {
        self.effects = self.effects - (self.effects & EF_DIMLIGHT);
    }

    if(self.movetype == MOVETYPE_PUSH || self.movetype == MOVETYPE_NONE)
    {    // doors, triggers, etc
        // Native brush explosions fire authored target chains with the attacker as activator.
        if(MG_WorldCampaign() && self.classname == "func_explode") self.enemy = attacker;
        self.th_die();
        self = oself;
        return;
    }

    self.enemy = attacker;

    // QVR: Dawn of the Machine's infected (vr_mg3_infected.qc): his first death bursts him into a zombie or a fiend, not
    // counted (upstream's .infected), before any of Quake VR's dying (beheading, ragdoll, corpse, gore).
    if(self.vr_mg3_infected && (self.flags & FL_MONSTER))
    {
        MG3_Infected_Turn(attacker);
        self = oself;
        return;
    }

// bump the monster counter
    if((self.flags & FL_MONSTER) && !self.vr_dummy_dead && (!MGH_Active() || self.classname != "monster_zombie"))
    {
        killed_monsters = killed_monsters + 1;
        WriteByte(MSG_ALL, SVC_KILLEDMONSTER);
    }

// PGM - guarantee gib if killed by buzzsaw.
    if(attacker.classname == "buzzsaw" ||
        attacker.classname == "Vengeance" ||
        attacker.classname == "pendulum")
        self.health = -99;

// PGM - gravity fix!
    self.gravity = 1.0;
    ClientObituary(self, attacker);

    self.takedamage = DAMAGE_NO;
    MGH_Kill(attacker);
    VR_ARENA_MonsterDie(); // QVR: Survival Arena: one of its wave's monsters fell, and what that is worth (vr_arena.qc)
    VR_ARK_Kill(self, attacker); // QVR: Survival Arena's perks: a foe's fall, by whom (vr_arena_perks.qc)
    self.touch = SUB_Null;

    monster_death_use();
    VR_Corpse_DieWhole(self); // VR: never gibbed (vr_corpse_nogib 2: testing ragdolls with explosions)
    VR_Decap_Killed(self); // VR: beheaded by the blow (vr_decap.qc): its ragdoll headless at once, its head flying; dies whole
    VR_Shock_Killed(self); // VR: a living one's lasting shock (shorter) carried on as a body's (vr_shock.qc)
    float kdDown = self.vr_knockdown == 1; // VR: knocked down (vr_knockdown.qc): already a ragdoll
    float kdModel = self.modelindex;
    self.vr_knockdown = 0;
    self.th_die();
    if(kdDown && self.modelindex == kdModel && !self.vr_gib)
    {
        VR_Knockdown_FastForwardDeath(); // its death code at once: its scream, its drops; its ragdoll stays as it lies
    }

    // VR: a head thrown by the death code (the monster itself) stays grabbable, whatever the
    // death code did after (a soldier's drop makes it SOLID_NOT).
    if(self.vr_gib)
    {
        self.solid = SOLID_NOT_BUT_TOUCHABLE;
    }

    // VR: a monster that died whole becomes a corpse that can be gibbed (vr_corpse_gib).
    VR_Corpse_Watch(self);

    // VR: gore: a pool of blood spreads under the corpse (vr_gore, vr_carry.qc).
    VR_Gore_Killed(self);

    self = oself;
};

// ----------------------------------------------------------------------------
// VR: gibbing corpses (vr_corpse_gib). A monster that died whole, once its death animation is over
// and it lies still, is a corpse that takes damage: shots (shotguns, nails, lightning, missiles),
// explosions, and blows of a hand or of what it holds (VR_Corpse_StrikeFrame). Enough of it
// (its monster's vr_corpse_health_<monster>, times vr_corpse_health_mult; each blow's damage times its kind's
// vr_corpse_dmg_<kind>: VR_Corpse_DamageKind) gibs it as its own death code
// would have: its head, its gibs, the gib sound, and a mist of blood (VR_BloodMist, vr_carry.qc). Its damage never
// reaches Quake's death code (T_Damage hands it to VR_Corpse_Damage): nothing is counted, killed or
// triggered again. Only the monsters VR_Corpse_Parts knows (the ones whose death code can gib
// them) are gibbed: no bosses (Chthon, Shub-Niggurath, the dragon, Armagon), nothing that always
// gibs (zombies, mummies) or blows up.
//
// The corpse is not solid: shots and missiles stop at it as at gibs (the engine's MOVE_HITGIBS:
// touchable non-solids that take damage). Its box is made to lie on the floor (VR_Corpse_Arm): low,
// and wider than the standing monster's (a lying body is longer). The engine makes it a physics body
// (vr_corpse_collide, vr_box3d.cpp: props rest on it, held things push it) and, as set, an obstacle
// to players and monsters (vr_corpse_collide_player, _monsters).

.float vr_corpse;         // 1 dying (watched: VR_Corpse_Think2), 2 a corpse that can be gibbed
.float vr_corpse_placed;  // a mapper's corpse (misc_corpse, vr_mg_corpses.qc): 1 lying as placed (no ragdoll), 2 woken (a
                          // player came near, vr_box3d.cpp): a ragdoll as a killed monster's body
.float vr_corpse_hp;      // what damage it takes yet
.float vr_corpse_frame;   // its frame at the last look: the death animation is over when it stops changing
.float vr_corpse_since;   // when it died
// VR: player ragdolls (vr_death_view, vr_deathdoll.qc; the engine's vr_deathview.cpp): a dead player's body lies as a
// ragdoll of its own, a corpse as a monster's (gibbed as one: VR_Corpse_Parts).
.entity vr_deathdoll;          // the body's: its player (the engine: the death view follows its head)
.entity vr_deathdoll_body;     // the player's: his body while he is dead (the engine keeps him from the others then)
.vector vr_deathdoll_push;     // the player's: the last blow's push (T_Damage), at vr_deathdoll_pushtime
.float vr_deathdoll_pushtime;
.float vr_deathdoll_next;      // the body's: its death animation's next frame and last (the players not drawing ragdolls see it)
.float vr_deathdoll_last;
.float vr_corpse_model;   // its modelindex when it died (the death code gibbing it changes it)
.float vr_corpse_struck;  // when a hand last struck it (a swing strikes once)
// VR: dying bodies (vr_corpse_dying): from the frame its death code makes it not solid (what it drops is dropped by
// then) to lying still, a dying monster takes a corpse's damage (VR_Corpse_Damage: gibbed by enough of it, never killed
// again), so a chainsaw or a blow cuts it as it falls. Touchable, not solid, as a corpse; its standing box kept (it is
// still falling: the precise hits test its model as drawn).
.float vr_corpse_dying;   // 1: dying, and taking damage as a corpse

// Decapitation (vr_decap.qc): its head cut off (its ragdoll headless; gibbed, no head thrown); the blows that cut it.
.float vr_headless;
.float vr_necksnapped; // its ragdoll's neck snapped (the engine sets it, vr_box3d_knockdown.cpp): a saved game's made loose again
.float vr_limbcut; // its ragdoll's bones cut off (bits; the engine sets it, vr_box3d.cpp cutLimb): a saved game's made so again (vr_limbs.qc)
void(entity e) VR_Decap_Killed;
// The trailer scene (vr_trailer.qc, after the monsters' files): T_Damage's, DecodeLevelParms's and StartFrame's.
float(entity targ, entity attacker, float take) VR_Trailer_Take;
void() VR_Trailer_StripParms;
void() VR_Trailer_Frame;
// Limb gore (vr_limbs.qc).
float vr_decap_limb;
vector vr_limb_blast_at;
entity vr_limb_blast_by;
float vr_limb_blast_time;
float(entity e, entity by, vector xVel, float xHow, float xBone, float xLive) VR_Limb_Cut;
float(entity e, float xLive) VR_Limb_BlastPops;
void(float dm) VR_Limb_GibAll;
float() VR_Limb_GibsWanted;
float(entity targ, entity attacker, float xDamage) VR_Decap_Blow;
void(entity targ, entity attacker, float xDamage) VR_Teeth_Blow; // (vr_teeth.qc)
void(entity targ, entity attacker, float xDamage) VR_GoreSnd_FaceBlow; // (vr_teeth.qc)
void() VR_Teeth_Test;
void(entity c, float xHand, vector xAt, vector xDir, float xSpeed, float xDamage) VR_Teeth_CorpseBlow;
void(entity targ) VR_Decap_After;

// Knockdowns (vr_knockdown.qc): a shove knocked it down, a ragdoll while alive (the engine's vr_box3d.cpp, "Knockdowns").
.float vr_knockdown;         // 1 down (a ragdoll), 2 getting up; 0 neither (the engine reads it)
.float vr_kd_since;          // when it went down
.float vr_kd_until;          // when it next tries to get up
.vector vr_kd_mins;          // its standing box, for getting up
.vector vr_kd_maxs;
.float vr_kd_movetype;       // its movetype before
.float vr_kd_chance_h;       // its class's chance (a cvar handle; 0: never knocked down)
.float vr_kd_frame;          // the get-up's first frame: its own fall-and-rise's lowest, or a death's last (backwards)
.float vr_kd_frame2;         // another to choose from (a second death's last; -1 none)
.void() vr_kd_getup;         // its own get-up's frame function from vr_kd_frame on; none: the death backwards
.float vr_kd_rev_end;        // backwards: where the death vr_kd_frame ends starts (its first frame),
.float vr_kd_rev_end2;       // and vr_kd_frame2's
.float vr_kd_rev_to;         // backwards: the frame it stops at
.void() vr_kd_next;          // its own get-up: the frame function due next (VR_Knockdown_Step)
void(float xChanceH, float xFrame, void() xGetup) VR_Knockdown_SetupOwn;
void(float xChanceH, float xLastA, float xFirstA, float xLastB, float xFirstB) VR_Knockdown_SetupReverse;
float(entity e, vector xForward, float xKind, float xHand, float xPush) VR_Knockdown_Try;
float(entity e, vector xForward, float xPush) VR_Knockdown_GetUpShove; // (a shove on one getting up: back down)
void() VR_Knockdown_FastForwardDeath;
float(entity e, entity xBy) VR_Knockdown_ZombieFall; // (a zombie's own fall as a ragdoll: zombie_pain, VR_AD_ZombiePain)
// Hits that unbalance (vr_hitstagger.qc): a melee blow's (T_Damage_VRMelee), a thrown thing's (vr_carry.qc VR_Prop_Flung).
.float vr_hst_next; // when a hit may unbalance it again (vr_hit_stagger_cooldown)
float(entity e, entity xBy, vector xDir, float xDamage, float xHead) VR_HitStagger_Melee;
float(entity e, vector xAt) VR_HitStagger_Head;
float(entity e, entity xBy, vector xDir, float xMass, float xSpeed, float xDamage) VR_HitStagger_Throw;
#ifdef QVR_TESTS
void(float xMode) VR_HitStagger_Test;
#endif
// Situational knockdowns (vr_kdtrig.qc): a hit on a living humanoid by stairs, a ledge, on a slope, a close shotgun
// blast, a wounded one: it may go down as an active ragdoll.
float(entity targ, entity inflictor, entity attacker, float take) VR_KdTrig_Hit;
void() VR_KdTrig_Frame;
// Impacts and manhandling (vr_ragimpact.qc): when it was last staggered (a shove, an unbalancing hit, a stagger
// recovered from: a hand's hold knocks it down, VR_FoeGrab_Manhandle); your landing's crush; the tests.
.float vr_kd_shaken;
void(entity e) VR_Manhandle_Shaken;
float(entity p, float xSpeed, float xOnGround) VR_RagImpact_Crush;
#ifdef QVR_TESTS
void(float xMode) VR_RagImpact_Test;
#endif
void(entity m, float xFor, string xWhat) VR_Knockdown_Keep; // (vr_knockdown.qc: a hit, a stomp, a hand keeps one down)
float(entity c, float xHand, vector xAt) VR_Decap_CorpseBlow;
float(entity e, float xHand, vector xAt) VR_Decap_Saw;
// Head pops (vr_decap.qc, "Head pops"): the player's shot being fired (W_FireShotgun, W_FireSuperShotgun,
// W_FireLightning): QVR_DECAP_SHOTGUN, _SSG or _LIGHTNING (the blows' kinds: vr_decap.qc's QVR_DECAP_SWING ..); 0 none.
float QVR_DECAP_SHOTGUN = 4;   // a shotgun blast
float QVR_DECAP_SSG = 5;       // a super shotgun blast
float QVR_DECAP_LIGHTNING = 6; // a lightning gun bolt
float vr_decap_weapon;
float vr_decap_pellets; // the blast's pellets fired (FireBulletsImpl; Head pop chance: the share at the head)
vector vr_decap_src;    // and where from
void(entity e, float xDamage, vector xAt, vector xDir) VR_Decap_Pellet;
float(entity targ) VR_Decap_BlastArm;
float(entity targ, vector xAt, vector xDir, float xDamage) VR_Decap_BoltArm;
float(entity m, entity xAxe) VR_Dismember_Thrown;
float(entity targ, entity xThing, entity by, float xDamage) VR_Dismember_ThrownArm;
float(entity targ, entity inflictor, entity attacker, float xDamage) VR_Decap_QuadArm;
float(entity e) VR_Decap_Roll;
#ifdef QVR_TESTS
void() VR_Decap_TestFrame;
void() VR_Limb_TestFrame;
#endif
void() VR_Decap_ZombieDie;

// The monsters' death code (their th_die), to know what gibs they make.
void() army_die;
void() enf_die;
void() dog_die;
void() demon_die;
void() ogre_die;
void() knight_die;
void() hknight_die;
void() rknight_die; // (Dawn of the Machine's ranged knight: vr_mg3_rknight.qc)
void() shalrath_die;
void() sham_die;
void() wiz_die;
void() fish_die;
void() f_death1;
void() gremlin_die;
void() scourge_die;
void() eel_death;
void() eel_death16; // its last frame, looping (VR_Corpse_Arm)

// What gibbing `e` throws (VR_Corpse_Parts), as its death code's gib branch does.
string vr_corpse_head; // "": none, the body just goes (a fish)
string vr_corpse_gib1;
string vr_corpse_gib2;
string vr_corpse_gib3;
float vr_corpse_healthh; // its corpse health's cvar (vr_corpse_health_<monster>; times vr_corpse_health_mult: VR_Corpse_Health)

float(entity e) VR_Corpse_Parts =
{
    vr_corpse_healthh = cvarh_vr_corpse_health_grunt;
    vr_corpse_head = "";
    vr_corpse_gib1 = "progs/gib1.mdl";
    vr_corpse_gib2 = "progs/gib2.mdl";
    vr_corpse_gib3 = "progs/gib3.mdl";

    if(e.vr_ad_mon)
    {
        return VR_AD_CorpseParts(e); // AD support: AD's monsters' heads and gibs (vr_ad_monsters.qc)
    }
    if(e.th_die == army_die)
    {
        vr_corpse_head = "progs/h_guard.mdl";
    }
    else if(e.th_die == enf_die)
    {
        vr_corpse_head = "progs/h_mega.mdl";
        vr_corpse_healthh = cvarh_vr_corpse_health_enforcer;
    }
    else if(e.th_die == dog_die)
    {
        vr_corpse_head = "progs/h_dog.mdl";
        vr_corpse_healthh = cvarh_vr_corpse_health_dog;
        vr_corpse_gib1 = "progs/gib3.mdl";
        vr_corpse_gib2 = "progs/gib3.mdl";
    }
    else if(e.th_die == demon_die)
    {
        vr_corpse_head = "progs/h_demon.mdl";
        vr_corpse_healthh = cvarh_vr_corpse_health_fiend;
        vr_corpse_gib2 = "progs/gib1.mdl";
        vr_corpse_gib3 = "progs/gib1.mdl";
    }
    else if(e.th_die == ogre_die)
    {
        vr_corpse_head = "progs/h_ogre.mdl";
        vr_corpse_healthh = cvarh_vr_corpse_health_ogre;
        vr_corpse_gib1 = "progs/gib3.mdl";
        vr_corpse_gib2 = "progs/gib3.mdl";
    }
    else if(e.th_die == rknight_die) // (Dawn of the Machine's ranged knight: the death knight's head and corpse health)
    {
        vr_corpse_head = "progs/h_hellkn.mdl";
        vr_corpse_healthh = cvarh_vr_corpse_health_hellknight;
    }
    else if(e.th_die == knight_die || e.th_die == hknight_die)
    {
        vr_corpse_head = e.th_die == knight_die ? "progs/h_knight.mdl" : "progs/h_hellkn.mdl";
        vr_corpse_healthh = e.th_die == knight_die ? cvarh_vr_corpse_health_knight : cvarh_vr_corpse_health_hellknight;
        if(e.spawnflags & 2) // a statue
        {
            vr_corpse_gib1 = VR_StatueFile("progs/statgib1.mdl", "progs/vr_rock1.mdl");
            vr_corpse_gib2 = VR_StatueFile("progs/statgib2.mdl", "progs/vr_rock2.mdl");
            vr_corpse_gib3 = VR_StatueFile("progs/statgib3.mdl", "progs/vr_rock3.mdl");
        }
    }
    else if(e.th_die == shalrath_die)
    {
        vr_corpse_head = "progs/h_shal.mdl";
        vr_corpse_healthh = cvarh_vr_corpse_health_vore;
    }
    else if(e.th_die == sham_die)
    {
        vr_corpse_head = "progs/h_shams.mdl";
        vr_corpse_healthh = cvarh_vr_corpse_health_shambler;
    }
    else if(e.th_die == wiz_die)
    {
        vr_corpse_head = "progs/h_wizard.mdl";
        vr_corpse_healthh = cvarh_vr_corpse_health_scrag;
        vr_corpse_gib1 = "progs/gib2.mdl";
        vr_corpse_gib3 = "progs/gib2.mdl";
    }
    else if(e.th_die == fish_die || e.th_die == f_death1)
    {
        vr_corpse_head = "";
        vr_corpse_healthh = cvarh_vr_corpse_health_fish;
    }
    else if(e.th_die == gremlin_die)
    {
        vr_corpse_head = "progs/h_grem.mdl";
        vr_corpse_healthh = cvarh_vr_corpse_health_gremlin;
        vr_corpse_gib2 = "progs/gib1.mdl";
        vr_corpse_gib3 = "progs/gib1.mdl";
    }
    else if(e.th_die == scourge_die)
    {
        vr_corpse_head = "progs/h_scourg.mdl";
        vr_corpse_healthh = cvarh_vr_corpse_health_scourge;
    }
    else if(e.th_die == supsham_die)
    {
        vr_corpse_head = "progs/h_shams.mdl"; // (Dawn of the Machine's super shambler: as the shambler)
        vr_corpse_healthh = cvarh_vr_corpse_health_shambler;
    }
    else if(e.th_die == VR_Decap_ZombieDie)
    {
        // A zombie or a mummy beheaded (vr_decap.qc): it died whole, its ragdoll gibbed as a corpse.
        vr_corpse_head = "progs/h_zombie.mdl";
        vr_corpse_healthh = e.classname == "monster_mummy" ? cvarh_vr_corpse_health_mummy : cvarh_vr_corpse_health_zombie;
    }
    else if(e.vr_deathdoll)
    {
        vr_corpse_head = "progs/h_player.mdl"; // (a player's ragdoll body, vr_deathdoll.qc: a grunt's corpse health)
    }
    else if(e.th_die == eel_death)
    {
        vr_corpse_head = "progs/eelgib.mdl";
        vr_corpse_healthh = cvarh_vr_corpse_health_eel;
        vr_corpse_gib2 = "progs/gib1.mdl";
        vr_corpse_gib3 = "progs/gib1.mdl";
    }
    else
    {
        return FALSE;
    }
    return TRUE;
};

// The damage that gibs the corpse VR_Corpse_Parts was last asked about: its monster's (vr_corpse_health_<monster>) times
// vr_corpse_health_mult.
float() VR_Corpse_Health =
{
    return max(1, cvar_hget(vr_corpse_healthh) * cvar_hget(cvarh_vr_corpse_health_mult));
};

// Never gibbed (vr_corpse_nogib, for testing ragdolls with explosions): 1 corpses, ragdolls and dying bodies; 2 also a
// monster's death (Killed: it dies whole, VR_Corpse_DieWhole).
float(float xLevel) VR_Corpse_NoGib =
{
    return cvar_hget(cvarh_vr_corpse_nogib) >= xLevel;
};

// Killed, before the death code (vr_corpse_nogib 2): a monster whose corpse can be gibbed (VR_Corpse_Parts) dies whole,
// however hard it was hit (its death code gibs it under some health: -40 for most).
void(entity e) VR_Corpse_DieWhole =
{
    if(VR_Corpse_NoGib(2) && (e.flags & FL_MONSTER) && e.health < -1 && VR_Corpse_Parts(e))
    {
        dprint(sprintf("corpse: %s dies whole (vr_corpse_nogib 2; health %.0f)\n", e.classname, e.health));
        e.health = -1;
    }
};

// From Killed, after the death code: a monster that died whole is watched until it lies still.
void(entity e) VR_Corpse_Watch =
{
    if(!cvar_hget(cvarh_vr_corpse_gib) || !(e.flags & FL_MONSTER) || e.vr_gib || e.movetype == MOVETYPE_BOUNCE ||
       e.model == string_null || !VR_Corpse_Parts(e) || e.model == vr_corpse_head)
    {
        return;
    }
    e.vr_corpse = 1;
    e.vr_corpse_since = time;
    e.vr_corpse_frame = -1;
    e.vr_corpse_model = e.modelindex;
    e.think2 = VR_Corpse_Think2;
    e.nextthink2 = time + 0.3;
};

void(entity e) VR_Corpse_Unwatch =
{
    if(e.vr_corpse_dying)
    {
        // Watched no more before it lay still (the option off, 15 s on, brought back): as Quake's dying (not a head:
        // VR_Corpse_Gib clears the flag first).
        e.vr_corpse_dying = 0;
        if(e.health <= 0 && !e.vr_gib)
        {
            e.takedamage = DAMAGE_NO;
            e.solid = SOLID_NOT;
            setorigin(e, e.origin);
        }
    }
    e.vr_corpse = 0;
    if(e.think2 == VR_Corpse_Think2)
    {
        e.think2 = SUB_Null;
        e.nextthink2 = 0;
    }
};

// Dying, not solid now (vr_corpse_dying): it takes damage as a corpse (VR_Corpse_Damage), as much as it will lying
// still (VR_Corpse_Health: its monster's, VR_Corpse_Parts set by VR_Corpse_Watch), touchable as a corpse.
void(entity e) VR_Corpse_ArmDying =
{
    if(!e.vr_corpse_dying)
    {
        VR_Corpse_Parts(e);
        e.vr_corpse_dying = 1;
        e.vr_corpse_hp = VR_Corpse_Health();
        if(e.health >= 0)
        {
            e.health = -1; // dead meat (as VR_Corpse_Arm)
        }
        e.takedamage = DAMAGE_YES; // not DAMAGE_AIM: no autoaim at it
        dprint("corpse: "); dprint(e.classname); dprint(" dying, "); dprint(ftos(e.vr_corpse_hp)); dprint(" to gib\n");
    }
    e.solid = SOLID_NOT_BUT_TOUCHABLE;
    setorigin(e, e.origin);
};

// Dying, a few times a second: once it is not solid (the death code has dropped what it drops),
// its animation over (the frame no longer changes), and at rest, it becomes a corpse.
void() VR_Corpse_Think2 =
{
    // Gibbed by the death code after all, removed, brought back, or the option turned off.
    if(self.vr_corpse != 1 || !cvar_hget(cvarh_vr_corpse_gib) || self.vr_gib || self.health > 0 ||
       self.movetype == MOVETYPE_BOUNCE || self.modelindex != self.vr_corpse_model || time > self.vr_corpse_since + 15)
    {
        VR_Corpse_Unwatch(self);
        return;
    }

    // Not solid (the death code dropped what it drops): it takes damage now, as a corpse (vr_corpse_dying). The death
    // code making it not solid again (an eel's last frame loops) leaves it touchable.
    if(self.solid == SOLID_NOT && cvar_hget(cvarh_vr_corpse_dying))
    {
        VR_Corpse_ArmDying(self);
    }

    float still = self.frame == self.vr_corpse_frame;
    self.vr_corpse_frame = self.frame;
    float resting = (self.flags & FL_ONGROUND) || self.velocity == '0 0 0' || time > self.vr_corpse_since + 3;
    if((self.solid == SOLID_NOT || self.vr_corpse_dying) && still && resting)
    {
        VR_Corpse_Arm(self);
        return;
    }
    self.nextthink2 = time + 0.1;
};

// How far from `xFrom` along `xDir` is clear of walls, up to `xMax`.
float(entity e, vector xFrom, vector xDir, float xMax) VR_Corpse_Clear =
{
    traceline(xFrom, xFrom + xDir * xMax, TRUE, e);
    return trace_fraction < 1 ? xMax * trace_fraction - 1 : xMax;
};

// It lies still: it takes damage now, in a box that lies on the floor.
void(entity e) VR_Corpse_Arm =
{
    float dyingHp = e.vr_corpse_dying ? e.vr_corpse_hp : -1; // the damage it took dying counts
    e.vr_corpse_dying = 0; // (before VR_Corpse_Unwatch: it is a corpse now, not undone)
    VR_Corpse_Unwatch(e);

    vector lo = e.mins;
    vector hi = e.maxs;
    float height = max(12, hi_z - lo_z);
    float r = max(12, min(max(hi_x, height * 0.4), hi_x + 16));
    lo_x = -r;
    lo_y = -r;
    hi_x = r;
    hi_y = r;
    if(e.flags & FL_SWIM)
    {
        // Floating in the water: round its middle.
        float half = min(16, max(8, height * 0.25));
        lo_z = -half;
        hi_z = half;
    }
    else
    {
        hi_z = lo_z + min(24, max(12, height * 0.3));
    }

    // Not into a wall: each side only as far as it is clear, and at least the standing monster's
    // (it stood there).
    vector mid = e.origin;
    mid_z = mid_z + (lo_z + hi_z) * 0.5;
    hi_x = max(e.maxs_x, VR_Corpse_Clear(e, mid, '1 0 0', r));
    lo_x = min(e.mins_x, -VR_Corpse_Clear(e, mid, '-1 0 0', r));
    hi_y = max(e.maxs_y, VR_Corpse_Clear(e, mid, '0 1 0', r));
    lo_y = min(e.mins_y, -VR_Corpse_Clear(e, mid, '0 -1 0', r));

    // Its monster's corpse health (VR_Corpse_Parts: vr_corpse_health_<monster>).
    VR_Corpse_Parts(e);

    e.vr_corpse = 2;
    e.vr_corpse_hp = VR_Corpse_Health();
    if(dyingHp >= 0)
    {
        e.vr_corpse_hp = min(e.vr_corpse_hp, dyingHp);
    }
    if(e.health >= 0)
    {
        e.health = -1; // dead meat: a rocket's direct hit looks for some health (T_MissileTouch)
    }
    e.solid = SOLID_NOT_BUT_TOUCHABLE;
    e.takedamage = DAMAGE_YES; // not DAMAGE_AIM: no autoaim at it
    setsize(e, lo, hi);
    if(e.think == eel_death16)
    {
        // A rogue eel's last death frame loops, making it SOLID_NOT every 0.1 s: shots and hands
        // went through its corpse. It lies still now: the loop is over.
        e.think = SUB_Null;
        e.nextthink = 0;
    }

    dprint("corpse: "); dprint(e.classname); dprint(" lies still, "); dprint(ftos(e.vr_corpse_hp));
    dprint(" to gib, box "); dprint(vtos(lo)); dprint(" "); dprint(vtos(hi)); dprint("\n");
};

// Positional damage (weapons.qc) takes a share off a shot on the legs or the limbs, and a corpse's
// low, wide box is all legs and limbs to it: the share is given back (a corpse has none).
float(entity targ) VR_Corpse_PositionalFactor =
{
    if(cvar_hget(cvarh_vr_positional_damage) == 0)
    {
        return 1;
    }

    float head = cvar_hget(cvarh_vr_headshot_mult);
    float limb = cvar_hget(cvarh_vr_limbshot_mult);
    float leg = cvar_hget(cvarh_vr_legshot_mult);
    float f = 1;

    // A shotgun blast's pellets (ApplyMultiDamage).
    if(VR_Hit_Pellets() > 0)
    {
        float body = VR_Hit_Pellets() - hit_pelparts_x - hit_pelparts_y - hit_pelparts_z;
        f = (body + hit_pelparts_x * head + hit_pelparts_y * limb + hit_pelparts_z * leg) / VR_Hit_Pellets();
    }
    // One shot.
    else if(VR_Hit_On(targ))
    {
        if(hit_zone == VR_REGION_HEAD)
        {
            f = head;
        }
        else if(hit_zone == VR_REGION_ARM)
        {
            f = limb;
        }
        else if(hit_zone == VR_REGION_LEG)
        {
            f = leg;
        }
    }
    return max(0.1, f);
};

// Small gibs (vr_smallgibs.qc): torn out by a hit; with a gibbing.
void(entity targ, entity inflictor, entity attacker, float xDamage) VR_SmallGib_Hit;
void(float dm) VR_SmallGib_Gibbed;
float vr_sgib_corpsegib; // inside VR_Corpse_Gib: a gibbing's small gibs are a corpse's (vr_smallgibs.qc)

// The kinds of damage corpses and ragdolls take (VR_Corpse_DamageKind, vr_smallgibs.qc), each times its vr_corpse_dmg_*.
float QVR_CDMG_OTHER = 0;
float QVR_CDMG_SHOTS = 1;      // shotguns, the grunts' guns
float QVR_CDMG_NAILS = 2;      // nails, lasers, spikes
float QVR_CDMG_EXPLOSIONS = 3; // rockets, grenades, plasma, blasts
float QVR_CDMG_LIGHTNING = 4;  // the lightning gun, Mjolnir, a discharge
float QVR_CDMG_BLUNT = 5;      // a crowbar, a gun or Mjolnir swung, a pommel
float QVR_CDMG_FISTS = 6;      // an empty fist
float QVR_CDMG_BLADES = 7;     // the axe, a sword (swung, thrown, stuck in it)
float QVR_CDMG_CHAINSAW = 8;
float QVR_CDMG_PROPS = 9;      // thrown or flung things, deflected shots, a prop in the fist
float QVR_CDMG_FIRE = 10;      // burning (vr_burning.qc)
float QVR_CDMG_BASH = 11;      // bashes, shoves, headbutts
float(entity inflictor, entity attacker) VR_Corpse_DamageKind;
string(float xKind) VR_Corpse_DamageKindName;

// The hit record's class (design review 6; archive/ROUND23.md, "One hit record, part 4"): what the hit being dealt is, in one
// vocabulary, for the consumers that ask what struck (the gib speed, the knockdown's blow, the wounds, the bleeding);
// each keeps its own exceptions on top (ROUND23's disagreement list). How it came (a hand's blow, a shot, a blast's
// splash, a thrown thing) is the record's kind (hit_kind) and VR_Hit_Hitscan, apart.
float QVR_HITCLASS_NONE = 0;   // a monster's own blow, anything else
float QVR_HITCLASS_BLUNT = 1;  // a fist, a crowbar, a gun or a pommel swung, a bash, a shove, a headbutt, a thrown thing
float QVR_HITCLASS_BLADE = 2;  // an edge: the axes, the swords, the chainsaw (swung, thrown, stuck in it), a buzzsaw
float QVR_HITCLASS_PIERCE = 3; // shotgun pellets, bullets, nails, lasers, spikes
float QVR_HITCLASS_BLAST = 4;  // rockets, grenades, plasma, a blast's splash
float QVR_HITCLASS_BURN = 5;   // burning (vr_burning.qc)
float QVR_HITCLASS_SLAM = 6;   // the level's: a fall, a ragdoll struck against it (its liquids too: the wounds tell them)
float QVR_HITCLASS_SHOCK = 7;  // lightning: the gun, Mjolnir, a discharge

// The class of the hit being dealt, from the corpses' damage kind (VR_Corpse_DamageKind: the finest ladder, on the small
// gibs' VR_SmallGib_Kind).
float(entity inflictor, entity attacker) VR_Hit_Class =
{
    if(inflictor == world)
    {
        return QVR_HITCLASS_SLAM;
    }
    float c = VR_Corpse_DamageKind(inflictor, attacker);
    if(c == QVR_CDMG_SHOTS || c == QVR_CDMG_NAILS) { return QVR_HITCLASS_PIERCE; }
    if(c == QVR_CDMG_EXPLOSIONS) { return QVR_HITCLASS_BLAST; }
    if(c == QVR_CDMG_LIGHTNING) { return QVR_HITCLASS_SHOCK; }
    if(c == QVR_CDMG_BLADES || c == QVR_CDMG_CHAINSAW) { return QVR_HITCLASS_BLADE; }
    if(c == QVR_CDMG_FIRE) { return QVR_HITCLASS_BURN; }
    if(c == QVR_CDMG_BLUNT || c == QVR_CDMG_FISTS || c == QVR_CDMG_PROPS || c == QVR_CDMG_BASH)
    {
        return QVR_HITCLASS_BLUNT;
    }
    return QVR_HITCLASS_NONE;
};

// Whether the hit being dealt draws blood: not the level's, not bloodless (VR_Hit_Bloodless: a shove, a bash, a slap, a
// flame's or a poison's), not a burn: the gore's, the small gibs' and the wounds' (his call 2026-11-01). Whether the
// target bleeds: VR_Hit_TargetBleeds.
float(entity inflictor, entity attacker) VR_Hit_Bleeds =
{
    return inflictor != world && !VR_Hit_Bloodless() && VR_Hit_Class(inflictor, attacker) != QVR_HITCLASS_BURN;
};

// Whether `e` bleeds at all: one target rule for the gore, the small gibs and the wounds (his call 2026-11-01), the
// union of the three old ones' exclusions, so nothing that never bled starts: a monster or a player (the gore's and the
// wounds'; a monster's corpse keeps FL_MONSTER), with a model, not a gib, not a statue (statgib), not the clean training
// dummy (vr_dummy_gore off) (the small gibs'). Each keeps its own setting (vr_gore, vr_smallgibs_player) and the wounds
// the clean dummy's dents and streams (not blood).
float(entity e) VR_Hit_TargetBleeds =
{
    if(!(e.flags & (FL_MONSTER | FL_CLIENT)) || e.vr_gib || e.model == string_null || VR_Dummy_Clean(e))
    {
        return FALSE;
    }
    return !((e.th_die == knight_die || e.th_die == hknight_die) && (e.spawnflags & 2));
};

// The impact table's kind (VR_HIT_*, vr_impact_shared.h) of a shot, from the record (design review 6): a pierce
// (VR_Hit_Class) a bullet when hitscan, a nail when a projectile's (VR_Hit_Hitscan / hit_proj: both dent and bleed as a
// bullet's, each its own row). Else `xElse`, the caller's: how it came where the class says nothing of it (a thrown
// thing's splinters, a monster's own shot with no record).
float(entity inflictor, entity attacker, float xElse) VR_Hit_ShotKind =
{
    if(hit_kind == QVR_HITKIND_SHOT && VR_Hit_Class(inflictor, attacker) == QVR_HITCLASS_PIERCE)
    {
        return hit_proj ? VR_HIT_NAIL : VR_HIT_BULLET;
    }
    return xElse;
};

// The impact table's kind of a blow's own sound (VR_IMPACT_SOUND: the clang or the knock on metal), from the record's
// class: a blade's the blade's, a blunt thing's the bash. Else `xElse`, the caller's.
float(entity inflictor, entity attacker, float xElse) VR_Hit_BlowKind =
{
    float c = VR_Hit_Class(inflictor, attacker);
    if(c == QVR_HITCLASS_BLADE)
    {
        return VR_HIT_BLADE;
    }
    if(c == QVR_HITCLASS_BLUNT)
    {
        return VR_HIT_BASH;
    }
    return xElse;
};

float(float xKind) VR_Corpse_DamageKindMult;

float(entity targ, entity inflictor, entity attacker, float damage, float kind) VR_Limb_CorpseWear;
// Where a hit that no other global places struck (the lightning gun's bolt, VR_LightningHit): its corpse's piece worn.
vector vr_limb_wear_at;
entity vr_limb_wear_ent;
float vr_limb_wear_time;

float vr_corpse_bodyscale; // a hand's blow on a corpse being dealt (VR_Corpse_Struck): its whole-body share times this (0: none)

// Its damage, from T_Damage (instead of Quake's): gibbed at no health.
float vr_corpse_last_hit;    // the last hit's damage on a corpse's pool (the tests)
float vr_corpse_last_gibbed; // and whether it gibbed it
float(entity targ, entity inflictor, entity attacker, float damage) VR_Corpse_Damage =
{
    if(!cvar_hget(cvarh_vr_corpse_gib))
    {
        targ.vr_corpse = 0;
        targ.vr_corpse_dying = 0;
        targ.takedamage = DAMAGE_NO;
        targ.solid = SOLID_NOT;
        setorigin(targ, targ.origin);
        return FALSE;
    }
    if(damage <= 0)
    {
        return FALSE;
    }

    if(attacker.super_damage_finished > time)
    {
        damage = damage * 4;
    }
    // Painted and dented where it struck as the same blow on the living (vr_wounds.qc; archive/ROUND22.md, "Every hit dents"):
    // T_DamageImpl hands a corpse's hits here before its own VR_Wound_Hit, so a blade's, a blunt blow's, a nail's or a
    // thrown brick's hit on a ragdoll left no wound and no dent (a shotgun's pellets paint their own: VR_Wound_Pellet).
    VR_Wound_Hit(targ, inflictor, attacker, ceil(damage));
    damage = damage / VR_Corpse_PositionalFactor(targ);
    VR_AgArmor_Guard(targ); // (no cut or pop under a corpse's unbroken plate: vr_agarmor.qc)
    // A ragdoll's plates take their share first, as the living's (vr_agarmor.qc): a plate breaks before its limb pops.
    if(targ.vr_ar_type > 0)
    {
        damage = VR_AgArmor_Damage(targ, inflictor, attacker, damage, FALSE);
        if(damage <= 0)
        {
            return TRUE;
        }
    }

    // A headshot on a corpse pops its head, leaving the physical body in place.
    // Use the same weapon toggles and head-share test as a living killing blow.
    // A shot at a corpse's limb pops it the same way (Limb gore, vr_limbs.qc: vr_decap_limb its joint).
    if(vr_decap_ent == targ && vr_decap_time == time && (vr_decap_limb >= 0 || !targ.vr_headless))
    {
        vr_decap_ent = world;
        if(vr_decap_limb >= 0)
        {
            if(VR_Decap_Roll(targ) && VR_Limb_Cut(targ, vr_decap_by, vr_decap_vel, vr_decap_how, vr_decap_limb, FALSE))
            {
                return TRUE;
            }
        }
        else if(VR_Decap_Roll(targ) && VR_Decap_Cut(targ, vr_decap_by, vr_decap_vel, vr_decap_how))
        {
            return TRUE;
        }
    }
    // An explosion pops a corpse's limbs near it by chance (vr_limbs_blast_chance; vr_limbs.qc).
    if(hit_kind == QVR_HITKIND_SPLASH)
    {
        VR_Limb_BlastPops(targ, FALSE);
    }

    VR_SmallGib_Hit(targ, inflictor, attacker, damage); // (the chainsaw always; Quad always)

    // Its kind's share (vr_corpse_dmg_<kind>): how much it takes to gib a corpse with each weapon. The small gibs above
    // keep the whole hit (their own kinds' multipliers).
    float kind = VR_Corpse_DamageKind(inflictor, attacker);
    float kindMult = VR_Corpse_DamageKindMult(kind);
    damage = damage * kindMult;
    string kindName = VR_Corpse_DamageKindName(kind);

    // Any weapon's hit on its head or a limb wears down that piece only (vr_limbs.qc, "Corpse pieces' own health");
    // the torso's share (a blast's, or a torso hit) goes on to the whole-body pool below. Explosions keep it whole.
    damage = VR_Limb_CorpseWear(targ, inflictor, attacker, damage, kind);
    if(damage <= 0)
    {
        return TRUE;
    }
    // A hand's blow (VR_Corpse_Struck): on the whole body what it does the living, not its strike's (his notes 2026-11-10:
    // punches at its head, a gun swung, an axe swung into it gibbed it whole).
    if(vr_corpse_bodyscale > 0)
    {
        damage = damage * vr_corpse_bodyscale;
    }

    // Never gibbed (vr_corpse_nogib): it takes the hit (blood, small gibs, the engine's push) but loses no health.
    if(VR_Corpse_NoGib(1))
    {
        dprint(sprintf("corpse: %s hit by %s (%s x%.2f) for %.1f, never gibbed (vr_corpse_nogib)\n", targ.classname,
            inflictor.classname, kindName, kindMult, damage));
        return TRUE;
    }

    targ.vr_corpse_hp = targ.vr_corpse_hp - damage;
    // Who fully gibs it (his note vrragtriggers_2026-11-08_17-04-50: "repeated melee attacks or repeated pistol shots
    // should probably never do that"): explosions, as their damage wears its corpse health out; any other hit only as one
    // big one (vr_corpse_gib_overkill: a point-blank super shotgun on the torso), or, its corpse health worn out already, a
    // solid one (vr_corpse_gib_hit_min). Lesser hits wear it on, its limbs and head popped as ever, but never gib it whole.
    float overkill = cvar_hget(cvarh_vr_corpse_gib_overkill);
    float blast = ((kind == QVR_CDMG_EXPLOSIONS) || (hit_kind == QVR_HITKIND_SPLASH));
    float gibs = (targ.vr_corpse_hp <= 0);
    if((overkill > 0) && !blast)
    {
        float hitMin = max(0, cvar_hget(cvarh_vr_corpse_gib_hit_min));
        gibs = ((damage >= overkill) || (gibs && (damage >= hitMin)));
    }
    vr_corpse_last_hit = damage;
    vr_corpse_last_gibbed = gibs;
    dprint(sprintf("corpse: %s hit by %s (%s x%.2f) for %.1f, %.1f left%s\n", targ.classname,
        inflictor.classname != "" ? inflictor.classname : inflictor.model, kindName, kindMult, damage,
        max(0, targ.vr_corpse_hp), ((targ.vr_corpse_hp <= 0) && !gibs) ? " (worn out, but too small a hit to gib it)" : ""));
    if(gibs)
    {
        VR_Corpse_Gib(targ, inflictor, attacker, damage);
    }
    return TRUE;
};

// Gibbed: its gibs and head thrown (the head is the monster itself, from now a gib: vr_carry.qc),
// or, with no head (a fish), the body gone.
void(entity c, entity inflictor, entity attacker, float damage) VR_Corpse_Gib =
{
    VR_Highlight_CorpseGib(c, inflictor, attacker);
    VR_Corpse_Parts(c);

    vector dir = '0 0 0';
    if(inflictor != world && inflictor != c)
    {
        dir = normalize((c.absmin + c.absmax) * 0.5 - (inflictor.absmin + inflictor.absmax) * 0.5);
    }
    dprint("corpse: "); dprint(c.classname); dprint(" gibbed (kills: "); dprint(ftos(killed_monsters));
    dprint(sprintf(", gib speed x%.2f)\n", vr_gib_speed > 0 ? vr_gib_speed : 1));

    entity oldSelf = self;
    self = c;
    vr_sgib_corpsegib = TRUE;

    self.vr_corpse = 0;
    self.vr_corpse_placed = 0; // (a mapper's corpse no more: vr_mg_corpses.qc)
    self.vr_corpse_dying = 0; // (gibbed dying: its death code stops, ThrowHead's think instead)
    self.vr_corpse_hp = 0;
    self.takedamage = DAMAGE_NO;
    damage_inflictor = inflictor; // the gibs fly away from it (VelocityForDamage)
    damage_attacker = attacker;
    float dm = damage >= 60 ? -100 : -40; // a hard blow throws them further

    VR_BloodMist((self.absmin + self.absmax) * 0.5, dir, 1.5);
    sound(self, CHAN_VOICE, "player/udeath.wav", 1, ATTN_NORM);
    ThrowGib(vr_corpse_gib1, dm);
    ThrowGib(vr_corpse_gib2, dm);
    ThrowGib(vr_corpse_gib3, dm);

    if(vr_corpse_head != "" && !self.vr_headless) // (beheaded: its head is gone already, vr_decap.qc)
    {
        ThrowHead(vr_corpse_head, dm);
        if(self.vr_gib)
        {
            self.solid = SOLID_NOT_BUT_TOUCHABLE; // grabbable (VR_MakeGibGrabbable)
        }
    }
    else
    {
        VR_SmallGib_Gibbed(dm); // (ThrowHead's, with a head)
        if(self.vr_ar_type > 0)
        {
            VR_AgArmor_Shed(self, dm); // (and its armour's plates left: vr_agarmor.qc)
        }
        VR_Limb_GibAll(dm); // (and its own limbs: vr_gib_limbs, vr_limbs.qc)
        self.solid = SOLID_NOT;
        self.model = string_null;
        self.modelindex = 0;
        setorigin(self, self.origin);
        self.think = SUB_Remove;
        self.nextthink = time + 0.1;
    }

    vr_sgib_corpsegib = FALSE;
    self = oldSelf;
};

float(entity e, entity p, float xHand) VR_Ragdoll_HandSpares; // (vr_carry.qc)
float(entity e, entity p) VR_Throw_SparedBlows;
float(entity p, float xHand) VR_Throw_HandMayStrike;

void(entity xFrom, float xChan, entity xTarg) VR_Blunt_HitLayer; // (vr_crates.qc)

// The corpse (or a body still dying) what a hand holds strikes along its line (vr_melee.qc VR_Corpse_StrikeAlong: the
// line VR_Melee_Line left; VR_Corpse_StrikeLine: the hand's now), world for none: where (vr_cstrike_at), and whether
// with a blunt part (vr_cstrike_blunt: a sword's or an axe's pommel, hilt or handle).
vector vr_cstrike_at;
float vr_cstrike_blunt;
float vr_cstrike_fh; // (a sword's or an axe's: the part struck, VR_Melee_PartAt's share from its handle to its tip)
entity(entity p, float xThing, vector xDir) VR_Corpse_StrikeAlong;
entity(entity p, float xHand, vector xDir) VR_Corpse_StrikeLine;
float vr_melee_blunt; // (vr_melee.qc)

// A hand's blow at `xSpeed` going `xDir` struck corpse `c` at `xAt` (self the player; VR_Corpse_StrikeFrame, the dents'
// test): its corpse damage, wound and dent (VR_Corpse_Damage), the beheading cut instead, the torch's or the hot blade's
// fire. `xBlunt`: struck with a pommel, a hilt, a handle's end (a blunt blow).
float(float xHand, float xSpeed, float xThing) VR_Corpse_BlowDamage; // (weapons.qc)
void(float xHand, entity c, vector at, vector dir, float speed, float xBlunt) VR_Corpse_Struck =
{
    if(c == world || !c.takedamage || time < c.vr_corpse_struck + 0.35)
    {
        return;
    }
    // Not a ragdoll this hand holds or just let go of, nor one just thrown with both hands (a throw is not a blow:
    // archive/ROUND21.md, "Two-handed ragdoll throws").
    if(VR_Ragdoll_HandSpares(c, self, xHand) || VR_Throw_SparedBlows(c, self) || !VR_Throw_HandMayStrike(self, xHand))
    {
        return;
    }
    c.vr_corpse_struck = time;

    // A blade's slash at its head beheads it instead (vr_decap.qc): no corpse damage.
    if(!xBlunt && VR_Decap_CorpseBlow(c, xHand, at))
    {
        haptic(xHand, 0.0, 0.15, 60, 0.9);
        return;
    }

    // Its strike on the piece it lands on (the head, a limb: VR_Limb_CorpseWear, which comes off at its own health) as ever;
    // on the whole body, what the same blow does the living (vr_corpse_bodyscale, VR_Corpse_BlowDamage): a punch, a gun
    // or a blade swung never gibs it whole as its strike damage did (his notes 2026-11-10).
    float dmg = VR_Gib_StrikeDamage(speed);
    if(!VRIsHandWeaponless(self, xHand))
    {
        dmg = dmg * 1.5;
    }
    vr_corpse_bodyscale = VR_Corpse_BlowDamage(xHand, speed, VR_Melee_Thing(self, xHand)) / max(0.01, dmg);
    VR_Teeth_CorpseBlow(c, xHand, at, dir, speed, dmg); // VR: a punch to its ragdoll's face knocks teeth out (vr_teeth.qc)
    VR_SoundVaried(self, VRGetHandChannel(xHand), VRIsHandWeaponless(self, xHand) ? "fisthit.wav" : "player/axhit2.wav", 0.8, ATTN_NORM);
    VR_Blunt_HitLayer(self, VRGetHandChannel(xHand), c);
    haptic(xHand, 0.0, 0.1, 60, 0.7);
    SpawnBlood(at, dir * 40, dmg);

    VR_Hit_Begin(QVR_HITKIND_MELEE, xHand, at, dir);
    // Where it struck, this body's (VR_Hit_Where): without it the wound and dent went from the middle of the corpse's box, on a
    // ragdoll lying anywhere but where the blade struck (his note 2026-11-08 17:07).
    VR_Hit_SetZone(c, -1, at);
    vr_melee_blunt = xBlunt; // a blunt blow: its corpse damage kind (VR_Corpse_DamageKind), its round dent (VR_Wound_Hit)
    T_Damage(c, self, self, dmg);
    vr_melee_blunt = FALSE;
    vr_corpse_bodyscale = 0;
    VR_Hit_End();

    // A lit torch sets it on fire (vr_burning.qc).
    VR_Burn_FromThing(c, VR_Carry_Held(self, xHand), self, at, dir);
    // So does an incandescent blade (vr_hotblade.qc).
    VR_HotBlade_Struck(self, xHand, c, FALSE, at, dir);
};

void(float xHand, entity b, entity m, vector xAt, vector xDir, float xSpeed, float xKind) VR_Embed_Blow; // (vr_embedhold.qc)
void(float xHand) VR_Embed_BlowsDone;

// Every player frame, for each hand (self is the player; VR_Carry_HandFrame): a hand swung at a
// blow's speed (vr_melee_speed) through a corpse, or what it holds, strikes it.
void(float xHand) VR_Corpse_StrikeFrame =
{
    if(!cvar_hget(cvarh_vr_corpse_gib) || !self.ishuman || self.health <= 0)
    {
        return;
    }

    // A blow's speed first: most frames the hand is slower.
    vector vel = VRGetHandVel(xHand);
    float speed = vlen(vel);
    // (A melee weapon or a punch: your body carries it in too, below. As VR_Melee_DecideOn.)
    float thing = VR_Melee_Thing(self, xHand);
    float bodyHit = VR_Melee_BodyCarries(xHand, thing) ? max(0, cvar_hget(cvarh_vr_melee_body_speed)) : 0;
    vector bodyV = self.velocity * (1 / VRMetersToUnits());
    float least = max(0.1, cvar_hget(cvarh_vr_melee_speed));
    if(speed + vlen(bodyV) * bodyHit < least)
    {
        return;
    }

    // As the hands' blows (vr_melee.qc): an empty hand steadying the other's weapon doesn't strike (the weapon's hand
    // does: the first hand to strike takes the swing). A gun carried by its pump strikes (round 21).
    if(thing == VR_MTHING_NONE)
    {
        return;
    }

    vector dir = normalize(vel + bodyV * bodyHit);
    vector hand = VRGetHandPos(xHand);
    entity c = world;
    vector at = hand;
    float blunt = FALSE;

    // The hand, along its swing.
    traceline(hand - dir * 6, hand + dir * 8, MOVE_HITGIBS | MOVE_HITMODEL_MELEE, self); // VR: the corpse's model (precise hits)
    if(trace_ent.vr_corpse == 2 || trace_ent.vr_corpse_dying)
    {
        c = trace_ent;
        at = trace_endpos;
    }
    // What it holds, all of it, as the living's blows have it (VR_Melee_Line): from the hand to its tip and back to its
    // pommel, butt or handle's end; a weapon carried off its handle (a sword by its blade) end to end; a club's head.
    // It was the hand to the muzzle only: a pommel or a hilt held out (a sword held by its blade, used as a club)
    // never struck a ragdoll (NOTES.md 2026-10-17).
    else
    {
        c = VR_Corpse_StrikeLine(self, xHand, dir);
        at = vr_cstrike_at;
        blunt = vr_cstrike_blunt;
    }

    // Your body's speed towards it, what it adds: to landing and sticking, and by less to the blow.
    float dealt = speed;
    if(bodyHit > 0)
    {
        vector to = normalize(at - self.origin);
        float toward = max(0, bodyV * to);
        dealt = vlen(vel + to * toward * max(0, cvar_hget(cvarh_vr_melee_body_damage)));
        speed = vlen(vel + to * toward * bodyHit);
        if(speed < least)
        {
            return;
        }
    }
    VR_Embed_Blow(xHand, VR_Blow(xHand), c, at, dir, speed, -1); // (it may stay in: vr_embedhold.qc)
    VR_Corpse_Struck(xHand, c, at, dir, dealt, blunt);
    VR_Embed_BlowsDone(xHand);
};

float() getVRMeleeBloodlust =
{
    return cvar_hget(cvarh_vr_melee_bloodlust);
}

/*
============
T_Damage

The damage is coming from inflictor, but get mad at attacker
This should be the only function that ever reduces health.
============
*/
// VR: shoved off ledges. A walking monster (MOVETYPE_STEP) only moves by its velocity while it is
// off the ground: Quake's step physics stops it dead as it lands (FL_ONGROUND), and its AI's walks
// (walkmove, movetogoal) never step off an edge. So a push was the little hop it gives, a few units
// at vr_push's strength, and a monster pushed to an edge landed on its lip and stood there, half
// over the drop. Now a hard push (VR_SHOVE_MINSPEED and more) also slides it along the floor after
// the hop, slowing down (VR_SHOVE_FRICTION), its feet just clear of the floor, so its AI does not
// walk it back meanwhile (a monster off the ground does not walk). Over an edge -- nothing under the
// middle of its feet -- it keeps going and falls, and on landing takes damage for the drop
// (VR_SHOVE_SAFEFALL units and more; lava and slime burn). Then its AI goes on as before.

float VR_SHOVE_MINSPEED = 100; // units/s: a softer push is only the hop
float VR_SHOVE_FRICTION = 500; // units/s/s
float VR_SHOVE_SAFEFALL = 150; // units of drop without damage; 0.4 a unit beyond (any monster's fall: VR_Monster_Fall)

// VR: a live monster's fall damage, whatever threw it (a shove over a ledge, the grappling hook, a blast, a knockdown's
// throw): from the speed it came down at, the drop that speed takes (v^2 / 2g) beyond VR_SHOVE_SAFEFALL, 0.4 a unit (as
// a shove's fall was measured), so the harder it lands the more it takes. Called by the engine: standing, as it lands
// (SV_Physics_Step: its speed down); knocked down (vr_knockdown.qc), its ragdoll's hardest hit on the level in a frame
// (vr_box3d.cpp: that hit's speed along the vertical, no faster than its whole body came down: a sword or a tail whipping
// into the floor is no fall). A burst of hits (the ragdoll's limbs, a bounce) counts once.
.float vr_fall_time; // until when a landing does not hurt it again
void(entity m, float xSpeed) VR_Monster_Fall =
{
    if(m.health <= 0 || !(m.flags & FL_MONSTER) || !m.takedamage || time < m.vr_fall_time)
    {
        return;
    }
    float drop = xSpeed * xSpeed / (2 * max(1, cvar_hget(cvarh_sv_gravity)));
    if(drop <= VR_SHOVE_SAFEFALL)
    {
        return;
    }
    m.vr_fall_time = time + 0.5;
    float dmg = (drop - VR_SHOVE_SAFEFALL) * 0.4;
    dprint(sprintf("fall: %s landed at %g u/s (a %g unit drop): %g damage%s\n", m.classname, xSpeed, drop, dmg,
        m.vr_knockdown ? " (knocked down)" : ""));
    T_Damage(m, world, world, dmg);
    VR_AG_FallLanded(m, xSpeed);
};

.entity vr_shove; // on a monster: its slide (a "vr_shove" entity; world when none)

void() VR_Shove_Think;

// A push of `e` along `xDir` at `xSpeed` (units/s, horizontal) starts a slide (VR_Push).
void(entity e, vector xDir, float xSpeed) VR_Shove_Start =
{
    if(VR_IsDummy(e) && cvar_hget(cvarh_vr_dummy_anchored))
    {
        return; // (vr_dummy_anchored: it stays where it stands)
    }
    entity s = e.vr_shove;
    if(s == world || s.classname != "vr_shove" || s.owner != e)
    {
        s = spawn();
        s.classname = "vr_shove";
        s.owner = e;
        s.pos1 = e.origin; // the highest it has been since it was last on the ground
        s.oldorigin = e.origin; // where it was shoved from (vr_knockdown_debug: how far it went, VR_Shove_End)
        e.vr_shove = s;
    }
    s.movedir = xDir;
    s.speed = xSpeed;
    s.ltime = time + 3;
    s.think = VR_Shove_Think;
    s.nextthink = time;
};

// Landed after a drop of `xDrop` units (self is the slide).
void(entity m, float xDrop) VR_Shove_Landed =
{
    // At its feet (its origin, the middle of its box, is above shallow slime: e1m1's burned nothing).
    float dmg = VR_Liquid_LandDamage(VR_Liquid_AtFeet(m)); // (vr_liquids.qc)
    // (The drop's own damage is any landing's now: the engine's VR_Monster_Fall, from its speed.)
    if(xDrop > 24 || dmg > 0)
    {
        dprint("shove: "); dprint(m.classname); dprint(" landed from "); dprint(ftos(xDrop)); dprint(" units, ");
        dprint(ftos(dmg)); dprint(" damage\n");
    }
    if(dmg > 0)
    {
        T_Damage(m, world, world, dmg);
    }
};

void() VR_Shove_End =
{
    if(cvar_hget(cvarh_vr_knockdown_debug) && self.owner.vr_shove == self && !self.owner.vr_knockdown)
    {
        vector went = self.owner.origin - self.oldorigin;
        went_z = 0;
        dprint(sprintf("shove slide: %s went %.1f units standing\n", self.owner.classname, vlen(went)));
    }
    if(self.owner.vr_shove == self)
    {
        self.owner.vr_shove = world;
    }
    remove(self);
};

// Once a frame while the monster slides or falls.
void() VR_Shove_Think =
{
    entity m = self.owner;
    if(m.vr_shove != self || m.health <= 0 || m.movetype != MOVETYPE_STEP || (m.flags & (FL_FLY | FL_SWIM)) ||
       !(m.flags & FL_MONSTER) || time > self.ltime + 3)
    {
        VR_Shove_End();
        return;
    }
    self.nextthink = time;

    // What is right under the middle of its feet.
    vector foot = m.origin;
    foot_z = foot_z + m.mins_z;
    traceline(foot + '0 0 1', foot - '0 0 4', TRUE, m);
    float supported = trace_fraction < 1 && trace_plane_normal_z > 0.7;
    float gap = foot_z - trace_endpos_z;

    // Off the ground (the hop, or falling): Quake's physics carries it. Its highest, for the drop.
    if(!(m.flags & FL_ONGROUND) && (!supported || gap > 0.5 || m.velocity_z > 1))
    {
        self.pos1_z = max(self.pos1_z, m.origin_z);
        self.cnt = 1;
        return;
    }

    // Down again.
    if(self.cnt && (m.flags & FL_ONGROUND))
    {
        self.cnt = 0;
        VR_Shove_Landed(m, self.pos1_z - m.origin_z);
        if(m.health <= 0)
        {
            VR_Shove_End();
            return;
        }
    }

    // On the ground: a drop is measured from here (not from where it was shoved: a ramp down is none).
    self.pos1 = m.origin;

    // As fast as it goes (a wall stops it).
    self.speed = min(self.speed, max(0, m.velocity_x * self.movedir_x + m.velocity_y * self.movedir_y));

    // Standing on an edge's lip, the middle of its feet over the drop: it goes on over.
    if(!supported)
    {
        m.flags = m.flags - (m.flags & FL_ONGROUND);
        self.speed = max(self.speed, 80);
        m.velocity = self.movedir * self.speed;
        return;
    }

    if(self.speed < 20 || time > self.ltime)
    {
        m.velocity_x = 0;
        m.velocity_y = 0; // it settles on the floor (its velocity is no longer the slide)
        VR_Shove_End();
        return;
    }

    // Sliding, slowing down: its feet just clear of the floor (gravity undone for this frame).
    self.speed = max(0, self.speed - VR_SHOVE_FRICTION * frametime);
    m.flags = m.flags - (m.flags & FL_ONGROUND);
    m.velocity = self.movedir * self.speed + '0 0 1' * (cvar_hget(cvarh_sv_gravity) * (m.gravity ? m.gravity : 1) *
                                                        frametime);
};

// VR: a monster's weight against a push (VR_Push: its push divided by this): its size over a grunt's, at least 0.6.
float(entity e) VR_Push_Mass =
{
    return max(0.6, vlen(e.size) / vlen('32 32 56'));
};

// VR: pushes `e` along `dir` (made horizontal) at `speed` units/s, lifted by `up`: players and
// walking monsters are thrown (their velocity), flying and swimming monsters stepped aside. Monsters
// bigger than a grunt move less (by their size), smaller ones more.
void(entity e, vector dir, float speed, float up) VR_Push =
{
    speed = speed * cvar_hget(cvarh_vr_push);
    up = up * cvar_hget(cvarh_vr_push);
    dir_z = 0;
    dir = normalize(dir);
    if(speed <= 0 || dir == '0 0 0' || e.solid == SOLID_BSP)
    {
        return;
    }
    if(MG3_Shub_Is(e))
    {
        return; // (Dawn of the Machine's Shub: rooted, as upstream)
    }

    if(e.flags & FL_MONSTER)
    {
        float mass = VR_Push_Mass(e);
        speed = speed / mass;
        up = up / mass;
        if(e.flags & (FL_FLY | FL_SWIM))
        {
            entity oldSelf = self;
            self = e;
            walkmove(vectoyaw(dir), speed * 0.08);
            self = oldSelf;
            return;
        }
        e.velocity = dir * speed + '0 0 1' * up;
        e.flags = e.flags - (e.flags & FL_ONGROUND);
        if(e.health > 0 && speed >= VR_SHOVE_MINSPEED && e.movetype == MOVETYPE_STEP && !e.vr_knockdown)
        {
            VR_Shove_Start(e, dir, speed);
        }
        return;
    }

    if(e.movetype == MOVETYPE_WALK)
    {
        e.velocity = e.velocity + dir * speed + '0 0 1' * up;
        e.flags = e.flags - (e.flags & FL_ONGROUND);
    }
};

//MED 01/10/97 added empathyused variable
float empathyused;

// VR: gib speed by what gibbed it (vrfiringrange_2026-10-01_11-35-41; archive/ROUND21.md, "Gib speed by what gibbed it"): a melee
// blow (vr_gib_speed_melee), a thrown thing or a light weapon (vr_gib_speed_light: the shotguns, nails, an enforcer's
// laser, a stuck axe bleeding it), or the rest (vr_gib_speed_heavy: explosions, rockets, grenades, lightning, plasma,
// monsters' blows: Quake's). Set for the length of each T_DamageImpl, so every gibbing it causes (a monster's death, a
// corpse's: VR_Corpse_Gib) throws at that speed (VelocityForDamage); 0 between blows (Quake's).
float vr_gib_speed;

float QVR_GIBKIND_HEAVY = 0;
float QVR_GIBKIND_MELEE = 1;
float QVR_GIBKIND_LIGHT = 2;


// How it came first (a blast's splash heavy, a hand's blow melee, a stuck blade's bleeding light), then what it is
// (VR_Hit_Class): lightning and blasts heavy; pierce, blades and blunt things thrown or shot light; the rest heavy.
float(entity inflictor, entity attacker, float isVRMelee) VR_GibKind =
{
    float k = hit_kind;
    float r = QVR_GIBKIND_HEAVY;
    if(k == QVR_HITKIND_SPLASH)
    {
        r = QVR_GIBKIND_HEAVY;
    }
    else if(isVRMelee || k == QVR_HITKIND_MELEE || k == QVR_HITKIND_HEADBUTT || k == QVR_HITKIND_BASH ||
            k == QVR_HITKIND_SHOVE)
    {
        r = QVR_GIBKIND_MELEE;
    }
    else if(k == QVR_HITKIND_BLEED)
    {
        r = QVR_GIBKIND_LIGHT;
    }
    else if(!VR_Hit_Hitscan() && (inflictor == world || inflictor == attacker))
    {
        // A player's blow with nothing between (a kick, a landing): light. A monster's own: Quake's.
        r = (attacker.flags & FL_CLIENT) ? QVR_GIBKIND_LIGHT : QVR_GIBKIND_HEAVY;
    }
    else
    {
        float c = VR_Hit_Class(inflictor, attacker);
        if(c == QVR_HITCLASS_SHOCK || c == QVR_HITCLASS_BLAST)
        {
            r = QVR_GIBKIND_HEAVY;
        }
        else if(c == QVR_HITCLASS_PIERCE || c == QVR_HITCLASS_BLADE || c == QVR_HITCLASS_BLUNT)
        {
            r = QVR_GIBKIND_LIGHT; // shots, nails, an enforcer's bolt; thrown, flung or deflected things
        }
    }
    return r;
};

// A monster's death code gibs it under some health (a grunt -35, most -40: its overkill), and the damage a hand's blow or a
// heavy prop deals is far past what its health asks for (archive/ROUND23.md, "Gibbing: overkill by blows and props": a 40 kg crate
// thrown at 5 m/s deals 100, a barrel 67; his notes 2026-11-02): only a share of that overkill counts: a blow's (or a prop
// swung, still in the hand) vr_gib_overkill_melee, a thrown, flung or fallen prop's vr_gib_overkill_prop; a slap's none
// (vr_melee_slap: it kills, never gibs); all of it under Quad and for everything else. Its limb or head still pops
// (vr_decap.qc, vr_limbs.qc), and it still dies: never over -1. Called with the damage just taken.
// A blade thrown blade first (vr_throw_bladein: its point or edge in, his note 2026-11-12), and a thrown sword or dagger
// whichever way it struck (his note 2026-11-15: never a gib, even thrown hard), counts vr_gib_overkill_blade of it (0: it
// dies whole, a point first blade left deep in the body, VR_AxeStick_Stuck); its full damage still dealt.
float vr_throw_bladein; // set by the thrown weapon's touch for the length of its blow (vr_wpnholster.qc forcegrabbable_touch)
float vr_throw_bladestuck; // the engine found its blade going in (VR_AxeStick_Stuck's blow, for its length)
float vr_throw_bladein_count; // (how many blows so far counted blade first: the test's, vr_throwgib_test.qc)
.float vr_throw_kill;   // on a thrown weapon: when its blow killed what it struck (VR_AxeStick_Stuck: deep in it)

// A killing blow's push (vr_kill_push) for what dealt it: a thrown blade's (an axe, sword or dagger, weapons.txt embed;
// a headset's throw or a flat one, whichever way it struck) times vr_throw_kill_push (his note 2026-11-23: its kills flew
// too far); any other 1.
float(entity inflictor) VR_KillPush_Mult =
{
    if(inflictor.classname == "thrown_weapon" && VR_Attach_Embed(inflictor.model, inflictor.weaponinst) > 0)
    {
        return cvar_hget(cvarh_vr_throw_kill_push);
    }
    return 1;
};
void(entity targ, entity inflictor, entity attacker, float isVRMelee) VR_Gib_Overkill =
{
    if(!(targ.flags & FL_MONSTER) || targ.health >= -1)
    {
        return;
    }
    float share = 1;
    if(isVRMelee && vr_melee_slap)
    {
        share = 0;
    }
    else if(attacker.super_damage_finished > time)
    {
        return;
    }
    else if(inflictor.classname == "thrown_weapon" && (vr_throw_bladein || VR_Attach_Embed(inflictor.model, inflictor.weaponinst) == 1))
    {
        // (A sword or the dagger, weapons.txt embed 1, whichever way it struck: his notes 2026-11-12, 11-15: a thrown blade
        // never gibs; blade first, an axe's edge too.)
        share = cvar_hget(cvarh_vr_gib_overkill_blade);
        vr_throw_bladein_count = vr_throw_bladein_count + (vr_throw_bladein != 0);
        dprint(sprintf("throw gib: %s struck by a thrown blade (%s): %.0f health, %.2f of its overkill counts (vr_gib_overkill_blade)\n",
            targ.classname, vr_throw_bladein ? "blade first" : "not blade first", targ.health, share));
    }
    else if(VR_GibKind(inflictor, attacker, isVRMelee) == QVR_GIBKIND_MELEE || (inflictor.carry_player != world && inflictor.carry_player == attacker))
    {
        share = cvar_hget(cvarh_vr_gib_overkill_melee);
    }
    else if(VR_Corpse_DamageKind(inflictor, attacker) == QVR_CDMG_PROPS)
    {
        share = cvar_hget(cvarh_vr_gib_overkill_prop);
    }
    targ.health = min(-1, targ.health * max(0, share));
};

float(entity inflictor, entity attacker, float isVRMelee) VR_GibSpeedScale =
{
    float k = VR_GibKind(inflictor, attacker, isVRMelee);
    float h = cvarh_vr_gib_speed_heavy;
    if(k == QVR_GIBKIND_MELEE)
    {
        h = cvarh_vr_gib_speed_melee;
    }
    else if(k == QVR_GIBKIND_LIGHT)
    {
        h = cvarh_vr_gib_speed_light;
    }
    return min(3, max(0.05, cvar_hget(h)));
};

// Knocked off a hold (archive/ROUND21.md, "Enemy shoves: parry, enforcers, knocked off a hold"): set on a player to make the
// hands let go of a ledge or a rung (or stop pulling up onto one) at the start of the player's next frame, the
// velocity a blast or a shove gave it kept (the engine's vr_climb.cpp reads it and clears it every frame; hanging, the
// climb owns the body's move and a blast's push was lost).
.float vr_climb_knockoff;

// `p` knocked off its holds by `xWhy`: a shove that lands (vr_enemyshove.qc), a blast of at least vr_climb_blast_letgo
// (T_DamageDeal). Nothing if it holds none.
void(entity p, string xWhy) VR_Climb_KnockOff =
{
    if(p.classname != "player")
    {
        return;
    }
    p.vr_climb_knockoff = 1; // (the engine lets go only of holds it has: none, nothing happens)
    if(VRHasBit(p.vrbits0, QVR_VRBITS0_MAINHAND_CLIMBING) || VRHasBit(p.vrbits0, QVR_VRBITS0_OFFHAND_CLIMBING))
    {
        dprint(sprintf("climb: knocked off the hold by %s\n", xWhy));
    }
};

// The damage itself (T_DamageImpl's).
// VR: active ragdolls (vr_ragdoll_active; the engine's vr_ragactive.cpp, archive/ROUND22.md "Active ragdolls: core and deaths"):
// the blow that killed a monster, kept for its ragdoll (made a few frames later, at its first frame not solid): where on
// it the blow struck (PositionalRegion's: 1 the head, 2 a limb, 3 a leg, 0 the body; a shotgun's pellets: the head if
// half of them, else the legs if most, else the body; -1 unknown) and the point, from its origin as it died ('0 0 0':
// unknown; its body is thrown after: vr_kill_push). A headshot's ragdoll
// collapses; a wound in the body or a limb may be held by a hand.
.float vr_death_hit;
.vector vr_death_hitpos;

void(entity targ) VR_Ragdoll_NoteDeathHit =
{
    float part = -1;
    vector at = '0 0 0';
    if(VR_Hit_On(targ))
    {
        part = hit_zone;
        at = hit_at;
    }
    if(VR_Hit_Pellets() > 0)
    {
        part = VR_Hit_PelletPart(FALSE);
    }
    if(at == '0 0 0' && hit_pos != '0 0 0' && vlen(hit_pos - targ.origin) < 96)
    {
        at = hit_pos;
        if(part < 0)
        {
            part = 0;
        }
    }
    targ.vr_death_hit = part;
    targ.vr_death_hitpos = '0 0 0';
    if(at != '0 0 0')
    {
        targ.vr_death_hitpos = at - targ.origin;
    }
};

// VR: living hit reactions (vr_hitreact.qc; archive/ROUND22.md, "Active ragdolls: living hit reactions"): a living monster's
// blow sent to the clients (they draw its flinch) and its steps slowed a moment; a shotgun blast's pellets' points
// gathered for it (TraceAttack).
void(entity targ, entity inflictor, entity attacker, float take) VR_HitReact_Hit;
void(entity e, vector at, vector dir) VR_HitReact_Pellet;

// VR: earned bullet time (vr_bullettime_meter_mode 1; vr_bullettime.cpp, archive/ROUND22.md "Earned bullet time"): the damage
// the player deals a living monster, at most the health it had (no overkill), goes to his .vr_bullettime_earned for the
// engine to turn into meter (vr_bullettime_earn_damage fills it). His own missiles' and thrown things' count (their
// owner); never a corpse's, a dying one's, a prop's, a monster's to another; single player only. Called by
// T_DamageDeal and AD's T_Damage (VR_AD_Hit) right after the health is taken.
void(entity targ, entity attacker, float take, float healthBefore) VR_BulletTime_Earn =
{
    if(deathmatch || coop || take <= 0 || healthBefore <= 0 || !(targ.flags & FL_MONSTER) || targ.vr_corpse ||
       targ.vr_corpse_dying)
    {
        return;
    }
    if(!(attacker.flags & FL_CLIENT))
    {
        attacker = attacker.owner;
        if(!(attacker.flags & FL_CLIENT))
        {
            return;
        }
    }
    attacker.vr_bullettime_earned = attacker.vr_bullettime_earned + min(take, healthBefore);
};

// Monster `m` provoked by `by` (a hit, or something done to it with no damage: a hit on its worn tank, a try at its
// weapon): it notices (vr_oblivious off) and turns on `by` (FoundTarget: its sight sound, its group woken) unless it is
// already after it, `by` is its charmer or removed (VR_AG_Freed), or it is its own kind (but grunts). A player with notarget too: it saw what was
// done to it. T_DamageDeal's reaction to the damage (the original's "get mad").
void(entity m, entity by) VR_Provoke =
{
    if(!(m.flags & FL_MONSTER) || !by)
    {
        return;
    }
    m.vr_oblivious = 0; // QVR: oblivious until hurt (vr_oblivious): it notices you now
    // (or `by` removed outright, a shot of its still in flight: nobody to turn on, its freed edict at the map's origin)
    if(m == by || by == m.enemy || m.charmer == by || VR_AG_Freed(by))
    {
        return;
    }
    if(m.classname == by.classname && m.classname != "monster_army" && m.classname != "monster_armagon")
    {
        return;
    }
    if(m.classname == "monster_dragon")
    {
        return;
    }
    entity was = self;
    self = m;
    if(self.enemy.classname == "player")
    {
        self.oldenemy = self.enemy;
    }
    self.enemy = by;
    FoundTarget();
    self = was;
    VR_Stealth_Cry(m, by); // QVR: hurt by a player unawares: its cry heard round walls (vr_stealth.qc)
};

float(entity targ, entity inflictor, entity attacker, float damage, float isVRMelee) T_DamageDeal =
{
    vector    dir;
    entity    oldself;
    float    save;
    float    take;

    if(!targ.takedamage)
    {
        return FALSE;
    }

    // Dawn of the Machine's damage rules: Bloody Nightmare, lava man, Shub, Chthon (vr_mg3_defs.qc).
    if(!MG3_DamageFilter(targ, inflictor, attacker, damage))
    {
        return FALSE;
    }
    damage = mg3_damage;
    damage = VR_AG_DamageScale(targ, inflictor, attacker, damage); // VR: an armed grunt's weapon on a player (vr_armedgrunt.qc)

    if(targ.classname == "trigger_explosion")
    {
        if(IsExplosionDamage != 1)
        {
            return FALSE;
        }
    }

    IsExplosionDamage = 0;

    // VR: Debug: Show Damage Numbers (vr_debug_damage_numbers, vr_dummy.qc VR_DamageNumber): a gib's, a crate piece's or
    // a corpse's hit as dealt (their own damage below); everything else's as taken (after armour).
    if(targ.th_die == VR_Gib_Die || targ.vr_cratekind == 3 || targ.vr_corpse == 2 || targ.vr_corpse_dying)
    {
        VR_DamageNumber(targ, inflictor, attacker, damage, 0, isVRMelee);
    }

    // VR: a gib or head only ever bursts (vr_gib_destroy, vr_carry.qc), never dies again.
    if(targ.th_die == VR_Gib_Die)
    {
        return VR_Gib_Damage(targ, inflictor, attacker, damage);
    }

    // VR: a crate's piece only ever bursts into dust (vr_crates.qc).
    if(targ.vr_cratekind == 3)
    {
        return VR_CratePiece_Damage(targ, inflictor, attacker, damage);
    }

    // VR: a corpse is only ever gibbed (vr_corpse_gib), never killed again; a body still dying too (vr_corpse_dying).
    if(targ.vr_corpse == 2 || targ.vr_corpse_dying)
    {
        return VR_Corpse_Damage(targ, inflictor, attacker, damage);
    }

    if(VR_ItemUtil_EntHasItem(targ, IID_SHIELD))
    {
        // Allow some damage to pass through.
        damage = shield_hit(targ, inflictor, attacker, damage);

        if(damage == 0)
        {
            return FALSE;
        }
    }

    if(discharged && targ.wetsuit_finished)
    {
        return FALSE;
    }

    //MED
    // moved damage_attacker down a bit

    // HONEY: a target only some weapons hurt, by the credit of what struck it (vr_dmgcredit.qc).
    if(!VR_DamageCredit_Accepts(targ, inflictor))
    {
        return FALSE;
    }

    // check for quad damage powerup on the attacker
    if(attacker.super_damage_finished > time)
    {
        damage = damage * 4;
    }

    // VR: the Gameplay menu's damage multipliers.
    if(targ == attacker)
    {
        if(targ.flags & FL_CLIENT)
        {
            // (your own shot into your body, arms or hands: its own scale, vr_selfshot.qc)
            damage = damage * cvar_hget(VR_SelfShot_Live(targ) ? cvarh_vr_selfshot_damage : cvarh_vr_damage_self);
        }
    }
    else if((targ.flags & FL_CLIENT) && !(attacker.flags & FL_CLIENT))
    {
        damage = damage * cvar_hget(cvarh_vr_damage_to_player);
    }
    else if((attacker.flags & FL_CLIENT) && (targ.flags & FL_MONSTER))
    {
        damage = damage * cvar_hget(cvarh_vr_damage_to_enemies);
        damage = damage * VR_Stealth_SneakMult(targ, attacker); // QVR: a sneak attack (vr_stealth.qc)
    }

    // rune power up (Black Magic)
    if(deathmatch)
    {
        damage = RuneApplyBlack(damage, attacker);
    }

    // AD support: AD's Blast Belt takes a blast's damage (its push given), halves the rest with Quad (vr_ad_items.qc)
    damage = AD_ArtifactDamage(targ, inflictor, damage);
    if(damage < 0)
    {
        return FALSE;
    }

    //MED
    //check for empathy shields
    if(VR_ItemUtil_EntHasItem(targ, IID_EMPATHY_SHIELDS) &&
       !VR_ItemUtil_EntHasItem(inflictor, IID_EMPATHY_SHIELDS) &&
       (targ != attacker))
    {
        empathyused = 1;
        damage = damage/2;
        T_DamageImpl (attacker,targ,targ,damage,isVRMelee);
        empathyused = 0;
    }

    //MED
    // used by buttons and triggers to set activator for target firing
    damage_attacker = attacker;

    //MED
    // used to keep track of what hit us
    damage_inflictor = inflictor;

    // VR: the motion recorder's events (vr_motion.qc): a hand's or the head's hit.
    VR_Motion_Hit(targ, attacker, damage, isVRMelee);

    // VR: an armed humanoid's plates take their share first (vr_agarmor.qc; Quad's damage included)
    float plated = 0; // (what the plates took: the blow still pushes by vr_agarmor_impulse of it, below)
    if(targ.vr_ar_type > 0)
    {
        damage = VR_AgArmor_Damage(targ, inflictor, attacker, damage, isVRMelee);
        plated = vr_ar_last_save;
    }

// save damage based on the target's armor level

    //ZOID--
    if(TeamArmorDam(targ, inflictor, attacker, damage))
    {
        save = ceil(targ.armortype * damage);
    }
    else
    {
        save = 0;
    }
    //--ZOID

    if(save >= targ.armorvalue)
    {
        save = targ.armorvalue;
        targ.armortype = 0;    // lost all armor

        VR_ItemUtil_EntDelItem(targ, IID_ARMOR1);
        VR_ItemUtil_EntDelItem(targ, IID_ARMOR2);
        VR_ItemUtil_EntDelItem(targ, IID_ARMOR3);
    }

    targ.armorvalue = targ.armorvalue - save;
    take = ceil(damage-save);

    // add to the damage total for clients, which will be sent as a single
    // message at the end of the frame
    // FIXME: remove after combining shotgun blasts?
    if(targ.flags & FL_CLIENT)
    {
        targ.dmg_take = targ.dmg_take + take;
        targ.dmg_save = targ.dmg_save + save;
        targ.dmg_inflictor = inflictor;
        if(inflictor != world) // (for the armour's plates to shed the piece nearest the hit: vr_playerplates.qc)
        {
            targ.vr_pp_hit = (inflictor.absmin + inflictor.absmax) * 0.5;
            targ.vr_pp_hit_time = time;
        }
        if(VR_SelfShot_Live(targ)) // your own shot: where it struck (vr_selfshot.qc), and the hand struck buzzes
        {
            targ.vr_pp_hit = vr_ss_at;
            targ.vr_pp_hit_time = time;
            VR_SelfShot_Felt(targ, take, save);
        }
    }

    // figure momentum add
    if((inflictor != world) && (targ.movetype == MOVETYPE_WALK))
    {
        dir = targ.origin - (inflictor.absmin + inflictor.absmax) * 0.5;
        dir = normalize(dir);
        targ.velocity = targ.velocity + dir*damage*8;
        if(targ.flags & FL_CLIENT)
        {
            targ.vr_deathdoll_push = dir*damage*8; // VR: a killing blow's push goes to his ragdoll body (vr_deathdoll.qc)
            targ.vr_deathdoll_pushtime = time;
        }
        // VR: a blast strong enough knocks a player off a ledge or a rung, which it throws (vr_climb_blast_letgo).
        float blastLetGo = cvar_hget(cvarh_vr_climb_blast_letgo);
        if(hit_kind == QVR_HITKIND_SPLASH && blastLetGo > 0 && damage >= blastLetGo)
        {
            VR_Climb_KnockOff(targ, sprintf("a blast of %g (%s)", damage, inflictor.classname));
        }
    }

    // check for godmode or invincibility
    if(targ.flags & FL_GODMODE)
    {
        return FALSE;
    }

    if(targ.invincible_finished >= time)
    {
        if(targ.invincible_sound < time)
        {
            sound(targ, CHAN_ITEM, "items/protect3.wav", 1, ATTN_NORM);
            targ.invincible_sound = time + 2;
        }

        return TRUE;
    }

    //MED
    if(VR_ItemUtil_EntHasItem(targ, IID_EMPATHY_SHIELDS))
    {
        if(targ.empathy_sound < time)
        {
            sound(targ, CHAN_ITEM, "hipitems/empathy2.wav", 1, ATTN_NORM);
            targ.empathy_sound = time + 0.5;
        }
    }

    // team play damage avoidance
    //ZOID--
    if(!TeamHealthDam(targ, inflictor, attacker, damage))
    {
        return TRUE; // same team
    }
    //--ZOID

    if(targ.classname == "player")
    {
        SpawnBloodSplash(targ.origin, take / 2.0);
        SpawnBloodSplash(targ.handpos, take / 2.0);
        SpawnBloodSplash(targ.offhandpos, take / 2.0);

        // VR: the buzz a hit gives the controllers is the client's now, with the knock on the drawn hands
        // (vr_painknock.cpp: svc_damage, vr_pain_haptics).
    }

    // rune power up (Earth Magic)
    if(deathmatch)
    {
        take = RuneApplyEarth(take, targ);
    }

    // VR: gore: blood sprayed onto the walls, floor and ceiling behind the hit (vr_gore, vr_carry.qc). The training
    // dummy's too, as a grunt's (vr_dummy_gore: VR_Dummy_Clean).
    VR_DamageNumber(targ, inflictor, attacker, take, save, isVRMelee); // VR: Debug: Show Damage Numbers
    VR_Gore_Hit(targ, inflictor, attacker, take);
    VR_SmallGib_Hit(targ, inflictor, attacker, damage); // VR: small gibs torn out (vr_smallgibs.qc)
    VR_Wound_Hit(targ, inflictor, attacker, take); // VR: painted on its model (vr_wounds.qc)

    // VR: the firing range's training dummy reports the hit and takes no harm (vr_dummy.qc); with vr_dummy_gib, a blow
    // that would kill a grunt makes it the grunt it stands for, and the blow is dealt to it as to one: it dies, is
    // beheaded, has its head popped or is gibbed as a grunt is.
    if(VR_IsDummy(targ) && !VR_Dummy_Hit(targ, inflictor, attacker, damage, isVRMelee))
    {
        return TRUE;
    }

    // QVR: Dawn of the Machine's health thresholds, read before the blow as upstream (vr_mg3_triggers.qc)
    if(targ.health_target != string_null)
        MG3_HealthTarget(targ, attacker);

    take = VR_Trailer_Take(targ, attacker, take); // QVR: an oblivious one's beheading cut kills it (vr_trailer.qc)

    // do the damage
    float healthBefore = targ.health;
    targ.health = targ.health - take;
    VR_BulletTime_Earn(targ, attacker, take, healthBefore); // VR: earned bullet time's meter
    VR_Gib_Overkill(targ, inflictor, attacker, isVRMelee); // VR: how much of a blow's or a prop's overkill counts to gib it

    if(targ.health <= 0)
    {
        if(isVRMelee && (targ.flags & FL_MONSTER)) // (enemies only: never crates, props or breakables)
        {
            // VR melee takedown
            if(getVRMeleeBloodlust() == QVR_MELEEBLOODLUST_ENABLED)
            {
                float bloodlustAmount = ceil(1 + take / 12) *
                    cvar_hget(cvarh_vr_melee_bloodlust_mult) * 0.75;

                T_Heal(attacker, bloodlustAmount, 1);
            }
        }

        float hlScore = VR_Highlight_Kill(targ, inflictor, attacker, isVRMelee); // VR: the highlight log (vr_highlights.qc)
        string hlWhat = vr_hl_what;
        VR_Ragdoll_NoteDeathHit(targ); // VR: active ragdolls: where it was struck
        Killed (targ, attacker);
        VR_Highlight_Killed(targ, hlScore, hlWhat);
        return TRUE;
    }
    else
    {
        if(isVRMelee && (targ.flags & FL_MONSTER)) // (enemies only)
        {
            // VR melee damage
            if(getVRMeleeBloodlust() == QVR_MELEEBLOODLUST_ENABLED)
            {
                T_Heal(attacker, ceil(take / 12), 1);
            }
        }
    }

    // VR: a living monster flinches (vr_hitreact.qc); a blow a plate took pushes it by vr_agarmor_impulse of a bare one's
    VR_HitReact_Hit(targ, inflictor, attacker, take + plated * max(0, cvar_hget(cvarh_vr_agarmor_impulse)));
    // VR: an armed grunt struck on its gun hand drops it (vr_armedgrunt.qc); a player's shot: the shooting rule's
    // (vr_armedgrunt_shot.qc), an explosion counting there too
    if(!VR_AGS_Hit(targ, inflictor, attacker, take))
    {
        VR_AG_Hit(targ, inflictor, attacker, take);
    }
    VR_WP_Hit(targ, inflictor, attacker, take); // VR: a hit on a worn backpack may tear it off (vr_wornpack.qc)
    // VR: situational knockdowns (vr_kdtrig.qc): by stairs, a ledge, on a slope, a close shotgun blast, wounded: it may go
    // down as a ragdoll (a knockdown: its pain's sound below, not its frames).
    VR_KdTrig_Hit(targ, inflictor, attacker, take);

    // react to the damage
    oldself = self;
    self = targ;
    // VR: knocked down or getting up (vr_knockdown.qc): its pain's sound, not its pain's frames (a ragdoll; or its
    // get-up playing on); down, each hit keeps it down a little longer.
    float kdState = self.vr_knockdown;
    float kdFrame = self.frame;
    void() kdThink = self.think;
    float kdNext = self.nextthink;

    //MED 10/17/96 added charmed stuff
    // get mad unless of the same class (except for soldiers): VR_Provoke
    VR_Provoke(self, attacker);

    // QVR: an elite shrugs most of its pains off (vr_attrs.qc, vr_elite_pain: the share it takes; none drawn without one)
    if(self.th_pain && !VR_Attr_ShrugsPain(self))
    {
        self.th_pain (attacker, take);
    // nightmare mode monsters don't go into pain frames often
        if(skill == 3 && MG3_NightmarePainRest(self)) // (Dawn of the Machine spares zombies and Chthon: vr_mg3_bn.qc)
            self.pain_finished = time + 5;
    }

    if(kdState && self.health > 0)
    {
        self.frame = kdFrame;
        self.think = kdThink;
        self.nextthink = kdNext;
        if(kdState == 1)
        {
            VR_Knockdown_Keep(self, cvar_hget(cvarh_vr_knockdown_hit_time), "hit");
        }
    }

    self = oldself;
    return TRUE;
};

// A grenade shots set off (vr_grenade.qc, "Shooting grenades"): any damage sets it off.
float(entity targ, entity inflictor, entity attacker, float damage, float xMelee) VR_GrenShot_Damage;
float(entity targ, entity inflictor, entity attacker, float damage, float xMelee) VR_WallTorch_Shot; // (vr_walltorch.qc: a wall torch a shot meets comes off its wall)
float(entity t) VR_WallTorch_OnWall; // (vr_walltorch.qc: it is on its wall, not taken yet)

// Deals the damage, with the gibs it may throw at the speed for what dealt it (vr_gib_speed).
float(entity targ, entity inflictor, entity attacker, float damage, float isVRMelee) T_DamageImpl =
{
    // The run's mutators: Glass Cannon (vr_run.qc). Here, where every blow is dealt: T_Damage's (guns, blasts, falls)
    // and T_Damage_VRMelee's (a hand's blow, which never went through T_Damage: the training dummy showed it undoubled).
    damage = VR_Run_Damage(targ, attacker, damage);
    if(targ.classname == "func_axe_button" && !MG3_AxeButton_Struck(targ, inflictor, attacker, isVRMelee))
    {
        return FALSE; // only a melee blow opens it (vr_mg3_weapons.qc)
    }
    damage = AD_Resist(targ, inflictor, attacker, damage, isVRMelee); // AD support: AD's ammo resistance (vr_ad_player.qc)
    damage = DW_DamageScale(targ, attacker, damage, isVRMelee); // Dwell's Berserk (dw_common.qc)
    if(AD_Run(targ))
    {
        return AD_Damage(targ, inflictor, attacker, damage, isVRMelee); // AD support: AD's entities by AD's T_Damage (vr_ad_bridge.qc)
    }
    if(CU_Run(targ))
    {
        return CU_Damage(targ, inflictor, attacker, damage); // Copper's entities by Copper's T_Damage (vr_copper_bridge.qc)
    }
    if(targ.vr_shootnade)
    {
        return VR_GrenShot_Damage(targ, inflictor, attacker, damage, isVRMelee);
    }
    if(VR_WallTorch_OnWall(targ))
    {
        return VR_WallTorch_Shot(targ, inflictor, attacker, damage, isVRMelee); // (its coming off is what the damage does)
    }
    if(VR_Rope_Is(targ))
    {
        return FALSE; // (ropes8a: a climbing pole takes no damage, ropes8c: nor a chain; its hit's sparks or splinters are the hit's own)
    }
    float oldGibSpeed = vr_gib_speed;
    vr_gib_speed = VR_GibSpeedScale(inflictor, attacker, isVRMelee);
    float r = T_DamageDeal(targ, inflictor, attacker, damage, isVRMelee);
    vr_gib_speed = oldGibSpeed;
    return r;
};

// ----------------------------------------------------------------------------
// Parrying (vr_parry): a monster's melee blow on a VR player who holds a weapon (a sword, the axe, any gun; one hand or
// two) across its way, where it meets (the directional parry: vr_dirparry.qc: all of it stopped, vr_dirparry_through_*) or,
// with no way to be across, by the guard (about level across in front of them, between them and the monster,
// VR_Parry_Blocks: partly blocked, vr_parry_reduction): a clang, sparks, the hand knocked back. Held in one hand, the weapon may be knocked out of it
// (vr_parry_drop_chance); held in two, never. With parry stamina on (vr_parry_stamina) the chance is
// not used: each parry tires you, and the one that leaves you none knocks the weapon away, one hand or
// two. Any parry opens a counter's window (vr_counter): the next melee attack hits harder.

// Parry stamina and counter-attacks (vr_melee.qc).
float(entity p, float hand, float twoHanded) VR_Stamina_Parry;
void(entity p, float hand) VR_Counter_Open;

// The firing range's training dummy while its own blow is dealt (vr_dummy.qc, vr_dummy_attacks): only then.
.float vr_dummy_striking;

// A grunt's or an enforcer's shove while its blow is dealt (vr_enemyshove.qc): parried as a melee blow; its push is its
// own (VR_EnemyShove_Push), not the parry's nor a melee blow's.
.float vr_eshove_striking;

// Monsters that strike in melee (a blow comes from the monster itself, up close: T_Damage(enemy, self, self)).
// Combat 6 (NOTES.md vrfiringrange_2026-10-02_01-01-02, "not able to parry the Overlord's melee") added the ones
// the list had missed: the Overlord's smash (Dissolution of Eternity's monster_super_wrath), the phantom swordsman's
// sword (monster_sword), the Guardian's stab and smash (monster_morph), the dragon's bite and tail (monster_dragon,
// up close: its tail reaches 250 units, the parry 150), Scourge of Armagon's scorpion's sting (monster_scourge), the
// marksman ogre's chainsaw (monster_ogre_marksman: id1's maps, Honey) and the spawn's leap (monster_tarbaby, as the
// fiend's and the rottweiler's). Not blows: the eel's zap, the zombie's and the mummy's thrown flesh, the lava man's
// and the wraths' missiles, Armagon (no melee). The mummy (no melee of its own) stays listed, harmless.
float(entity e) VR_Parry_MeleeMonster =
{
    string c = e.classname;
    return c == "monster_knight" || c == "monster_hell_knight" || c == "monster_ogre" || c == "monster_demon1" ||
           c == "monster_dog" || c == "monster_shambler" || c == "monster_super_shambler" || c == "monster_fish" || c == "monster_gremlin" ||
           c == "monster_mummy" || c == "monster_super_wrath" || c == "monster_sword" || c == "monster_morph" ||
           c == "monster_dragon" || c == "monster_scourge" || c == "monster_ogre_marksman" || c == "monster_tarbaby" ||
           e.vr_dummy_striking || e.vr_eshove_striking ||
           (e.vr_ag && VR_AG_Striking(e)) || // an armed grunt's punch, swing or thrust (vr_armedgrunt_play.qc)
           (e.vr_ad_mon & VR_ADM_MELEE) || e.vr_ad_parried; // AD support: AD's monsters that strike in melee (vr_ad_monsters.qc)
};

float vr_parry_count;     // the player's parries so far (T_Damage: VR_Parry's), and the last one's attacker (the tests)
entity vr_parry_count_by;
float vr_melee_blows;      // a player's melee blows landed so far (T_Damage_VRMelee), the last one's damage, by whom, on what
float vr_melee_blow_dmg;   // (the tests: vr_dmrules_test.qc's swing of a bot)
float vr_melee_blow_hand;  // ... 1 + the hand whose blow it was (vr_melee_blowhand; 0 a button's traced blow)
entity vr_melee_blow_by;
entity vr_melee_blow_on;

// The parry's range from attacker `e` (and its blow's push): a blow struck through the shared rules this frame
// (fight.qc VR_MeleeBlow and kin: a dragon's tail 250, an armed humanoid's long blade) as far as it reaches, never
// less than `usual`; any other `usual` (150 units; 110 a shambler's: its lightning comes from itself too).
float(entity e, float usual) VR_Parry_Range =
{
    if(e.vr_melee_blow_time == time && e.vr_melee_blow_reach > usual)
    {
        return e.vr_melee_blow_reach;
    }
    return usual;
};

// The weapon's line (VR_Parry_Blocks): from its butt (a sword's pommel, a gun's grip) to its far end
// (its muzzle point: a sword's tip, the axe's head, a gun's muzzle); where it was blocked.
vector vr_parry_butt;
vector vr_parry_end;
vector vr_parry_at;
// Where the blow comes from (world; '0 0 0': unknown, the blow's way is used): set around VR_Parry_Blocks by callers
// that know the attacker, for the muzzle's test.
vector vr_parry_from;

// The weapon in `p`'s `hand`, into vr_parry_butt .. vr_parry_end (FALSE: an empty hand): its line from the near end
// to the far end, as the melee lays it out (VR_Melee_Line, vr_melee.qc; a gun carried by its pump too).
float(entity p, float hand) VR_Parry_WeaponLine =
{
    if(VRIsHandWeaponless(p, hand))
    {
        return FALSE;
    }
    float thing = VR_Melee_Thing(p, hand);
    if(thing == VR_MTHING_NONE || thing == VR_MTHING_FIST || !VR_Melee_Line(p, hand, thing))
    {
        return FALSE;
    }
    vr_parry_butt = vr_mline_near;
    vr_parry_end = vr_mline_far;
    return TRUE;
};

// Whether the line `butt` .. `end` held by `p` guards against a blow coming from `toAttacker`
// (horizontal, unit), between the player and the attacker:
// - about level: within vr_parry_angle of horizontal;
// - across: not pointing at the attacker (at least 30 degrees off its line, seen from above);
// - in front: some point of it ahead of the body (of the head or of the player's middle, whichever
//   is further back), up to vr_parry_reach ahead, no further to the side than 90 cm, and from a
//   metre below the eyes (the hips) to 45 cm above them (raised over the head). Into vr_parry_at.
float(entity p, vector butt, vector end, vector toAttacker) VR_Parry_LineBlocks =
{
    vector a = end - butt;
    float len = vlen(a);
    if(len < 1 || fabs(a_z) / len > sin(min(89, max(5, cvar_hget(cvarh_vr_parry_angle))) * 0.0174533))
    {
        return FALSE;
    }
    // Across: at least 30 degrees off the attacker's line. (Round 21: 55 degrees took 4 of the author's 49 poses that are
    // no parry out of the stance, but as many of his parry poses and bashes: his held-out takes did no better.)
    vector flat = a;
    flat_z = 0;
    if(fabs(normalize(flat) * toAttacker) > 0.866) // cos(30 degrees)
    {
        return FALSE;
    }

    float mu = VRMetersToUnits();
    float reach = max(0.3, cvar_hget(cvarh_vr_parry_reach)) * mu;
    vector head = VRGetHeadPos(p);
    vector side;
    side_x = toAttacker_y;
    side_y = -toAttacker_x;
    side_z = 0;
    // In front of the body: the weapon's middle within half a metre of the body's midline (not held out to the side).
    if(fabs((butt + a * 0.5 - (p.origin + head) * 0.5) * side) > 0.5 * mu)
    {
        return FALSE;
    }
    for(float i = 0; i <= 4; i++)
    {
        vector pt = butt + a * (i * 0.25);
        float aheadBody = (pt - p.origin) * toAttacker;
        float aheadHead = (pt - head) * toAttacker;
        float lateral = fabs((pt - (p.origin + head) * 0.5) * side);
        float dz = (pt_z - head_z) / mu;
        if(max(aheadBody, aheadHead) > 0 && min(aheadBody, aheadHead) < reach && lateral < 0.9 * mu && dz > -1 &&
           dz < 0.45)
        {
            vr_parry_at = pt;
            return TRUE;
        }
    }
    return FALSE;
};

// Whether `p`'s `hand` holds a weapon (a sword, the axe, any gun; in one hand or two) across a blow
// coming from `toAttacker` (horizontal, unit): the weapon's own line (VR_Parry_WeaponLine), or, held
// with both hands, the line through the hands (as it was held, whatever way the weapon is drawn).
float(entity p, float hand, vector toAttacker) VR_Parry_Blocks =
{
    if(!VR_Parry_WeaponLine(p, hand))
    {
        return FALSE;
    }
    // The far end (a gun's muzzle, a sword's tip) pointing at the attacker is no parry, whatever line blocks: it must
    // point off to the side, within vr_parry_muzzle_angle of the attacker at most, seen from the weapon (the author's
    // guns held at the dummy 30 degrees off it, his parry poses at least 60; round 21).
    vector toward = toAttacker;
    if(vr_parry_from != '0 0 0')
    {
        toward = vr_parry_from - (vr_parry_butt + vr_parry_end) * 0.5;
        toward_z = 0;
        toward = vlen(toward) > 1 ? normalize(toward) : toAttacker;
    }
    if(normalize(vr_parry_end - vr_parry_butt) * toward >
       cos(min(90, max(0, cvar_hget(cvarh_vr_parry_muzzle_angle))) * 0.0174533))
    {
        return FALSE;
    }
    if(VR_Parry_LineBlocks(p, vr_parry_butt, vr_parry_end, toAttacker))
    {
        return TRUE;
    }
    // (Either hand's weapon: the off hand's may be steadied by the empty main hand. The line is the
    // same either way round.)
    if(VRGet2HAiming(p) && VRIsHandEmpty(p, VRGetOtherHand(hand)))
    {
        vector h = VRGetEntHandPos(p, hand);
        vector o = VR_Melee_HelpGrip(p, VRGetOtherHand(hand)); // where the helping hand holds it
        return VR_Parry_LineBlocks(p, o - (h - o) * 0.5, h + (h - o) * 0.5, toAttacker);
    }
    return FALSE;
};

// QVR: impulse 249 (weapons.qc): prints whether each hand's pose is the guard for a blow from straight ahead, for tuning
// in the mock.
void() VR_Parry_Probe =
{
    vector to = '0 0 0';
    to_x = cos(self.v_viewangle_y * 0.0174533); // the head's yaw (v_angle is the main hand's aim)
    to_y = sin(self.v_viewangle_y * 0.0174533);
    for(float hand = 0; hand < 2; hand++)
    {
        if(!VR_Parry_WeaponLine(self, hand))
        {
            continue;
        }
        vector a = vr_parry_end - vr_parry_butt;
        vector flat = a;
        flat_z = 0;
        vector side = '0 0 0';
        side_x = to_y;
        side_y = -to_x;
        float lvl = atan2(fabs(a_z), vlen(flat)) * 57.29578;
        float off = atan2(fabs(flat * side), fabs(flat * to)) * 57.29578;
        float blocks = VR_Parry_Blocks(self, hand, to);
        dprint("parry probe: hand "); dprint(ftos(hand)); dprint(" weapon "); dprint(ftos(VRGetEntWeapon(self, hand)));
        dprint(": off level "); dprint(ftos(lvl)); dprint(", off the attacker's line "); dprint(ftos(off));
        dprint(", ahead "); dprint(ftos((vr_parry_end - self.origin) * to));
        dprint(blocks ? ": PARRIES" : ": no parry");
        dprint(VRGet2HAiming(self) ? ", two hands" : ""); dprint(", health "); dprint(ftos(self.health));
        vector u = normalize(a);
        dprint(", along (ahead left up) "); dprint(ftos(u * to)); dprint(" "); dprint(ftos(u * side * -1)); dprint(" ");
        dprint(ftos(u_z));
        dprint("\n");
    }
};

// Whether `p` holds both empty hands crossed in front (an X, wrists together), facing a blow from
// `toAttacker`: each hand on the other's side of the body, close to the other, ahead of the body,
// between the hips and above the head (vr_parry_unarmed).
float(entity p, vector toAttacker) VR_Parry_ArmsCrossed =
{
    if(!cvar_hget(cvarh_vr_parry_unarmed) || !VRIsHandWeaponless(p, cVR_MainHand) || !VRIsHandWeaponless(p, cVR_OffHand))
    {
        return FALSE;
    }
    vector m = VRGetEntHandPos(p, cVR_MainHand) - p.origin;
    vector o = VRGetEntHandPos(p, cVR_OffHand) - p.origin;
    if(vlen(m - o) > 16)
    {
        return FALSE;
    }
    for(float i = 0; i < 2; i++)
    {
        vector rel = i == 0 ? m : o;
        float ahead = rel * toAttacker;
        if(ahead < 2 || ahead > 40 || rel_z < -4 || rel_z > 50)
        {
            return FALSE;
        }
    }
    // Crossed: the main hand (the right controller, left-handed too) on the off hand's side (the left).
    vector right;
    right_x = toAttacker_y;
    right_y = -toAttacker_x;
    right_z = 0;
    return m * right - o * right < -1;
};

// The bash's guard (a bash is a guard pushed forward: VR_Bash in vr_juice.qc): the parry's pose.

// Whether `p`'s `hand` holds a weapon in a guard, facing `xForward` (horizontal, unit): the parry's
// pose (VR_Parry_Blocks, as for a blow from straight ahead): the weapon's line (or, held with both
// hands, the line through them) about level, across and in front. One hand or two, a sword (by its
// grip or its blade), the axe or a gun held across. A gun carried by its foregrip (the hand-off) is a
// guard too (round 21).
float(entity p, float hand, vector xForward) VR_Parry_Guard =
{
    return VR_Parry_Blocks(p, hand, xForward);
};

// How the last blow through VR_Parry was met: 0 not parried, 1 with a weapon, 2 with crossed arms (read by the
// training dummy after its own blow: vr_dummy.qc).
float vr_parried;

// A successful parry cuts off the attack, holding its first pain pose briefly before normal AI resumes.
// Replacing think (rather than only attack_finished, which some melee checks ignore) cancels all its later hits.
void() VR_Parry_Recover;

// The stagger's hold: think again in a tenth of a second (until it ends), never once at its end. The engine draws a
// new frame's lerp over the time to the next think (the lerpfinish it sends): a think a whole stagger away (0.75 s)
// drew the monster morphing from the attack's pose into the pain pose over all of it, the way between two unrelated
// poses: its body squashed to half its size for half a second (Vittorio: "all distorted and flattened"; an ogre
// parried mid-smash). A tenth of a second is Quake's own lerp, the pain pose's, as any pain cutting into an attack.
// Alive, not frozen (Vittorio: the held pain pose "looks like a freeze frame"): the stagger steps through the first
// vr_parry_stagger_frames frames of the pain animation its th_pain started (consecutive frames, a tenth of a second each:
// never a long lerp between unrelated poses), then rocks back and forth over its last two (VR_PARRY_ROCK s a frame), and
// its body sways by up to vr_parry_stagger_sway degrees (roll and pitch: angles, lerped by the engine as its moves).
// Every melee monster's pain animation is 3 frames or more (the knight's shortest), so 3 stays within it.
float VR_PARRY_ROCK = 0.15;

void(entity m) VR_Parry_Hold =
{
    m.think = VR_Parry_Recover;
    float rocking = m.vr_parry_frames >= 2 && m.vr_parry_step >= m.vr_parry_frames - 1;
    m.nextthink = min(m.vr_parry_stagger_until, time + (rocking ? VR_PARRY_ROCK : 0.1));
};

// Its sway set back (the stagger over: VR_Parry_Recover; killed: Killed; running again: ai_run).
void(entity m) VR_Parry_Unsway =
{
    if(m.vr_parry_sway)
    {
        m.angles_x = 0;
        m.angles_z = 0;
        m.vr_parry_sway = 0;
    }
};

// The stagger's next step (VR_Parry_Recover): its next pain frame (stepping, then rocking: n frames give 0, 1, .., n-1,
// n-2, n-1, n-2, ..), its sway (two slow sines, not in step: a daze, not a metronome).
void(entity m) VR_Parry_Pose =
{
    float n = m.vr_parry_frames;
    if(n >= 2)
    {
        float s = m.vr_parry_step + 1;
        m.vr_parry_step = s;
        m.frame = m.vr_parry_frame0 + (s < n ? s : n - 2 + ((s - n) & 1));
    }
    if(m.vr_parry_sway)
    {
        float t = time - m.vr_parry_stagger_start;
        m.angles_z = m.vr_parry_sway * sin(t * 6.9);
        m.angles_x = m.vr_parry_sway * 0.6 * sin(t * 4.4 + 1.3);
    }
};

// A leap's touch (self the leaper) after dealing its blow: did that blow end the leap? A parry staggered it (VR_Parry_Recover
// owns its think and has cancelled the touch), or it died of it: a barrel it struck blew up, its blast killed the leaper
// inside its own touch (its death's think set; a landing written over that left a dead body leaping and running on:
// vrfiringrange_2026-11-03_02-01-47, vr_deadanim_test 20-22). AD's own leaps ask the same with their health.
float() VR_Leap_BlowEnded =
{
    return self.health <= 0 || self.vr_parry_stagger_until > time;
};

void() VR_Parry_Recover =
{
    if(self.health <= 0 || self.vr_knockdown)
    {
        return;
    }
    if(time < self.vr_parry_stagger_until)
    {
        VR_Parry_Pose(self);
        VR_Parry_Hold(self);
        return;
    }
    VR_Parry_Unsway(self);
    self.vr_parry_stagger_until = 0;
    self.vr_melee_begun = 0;
    self.attack_state = AS_STRAIGHT;
    dprint(sprintf("parry interrupt: %s recovered (its pose's stagger, %.2f s)\n", self.classname,
        time - self.vr_parry_stagger_start));
    self.th_run();
};

// The dragon must close its attack scheduler without losing its flight route (rogue_dragon.qc).
void() VR_Dragon_ParryInterrupt;

// ----------------------------------------------------------------------------
// Parry balance (vr_parry_balance; archive/ROUND22.md, "Parry balance"): a parry's strength is its tool (bare hands
// vr_parry_tool_hand, any weapon vr_parry_tool_weapon, a heavy one up to vr_parry_tool_heavy by its Heft) times its grip
// (two hands, the arms crossed too, vr_parry_grip_2h; one hand 1) times its timing (well timed: vr_parry_timed). Well
// timed: the parry's window runs from raising the guard to the blow, and its best part is its start: the guard came up
// (into the parry pose, facing ahead: VR_Parry_GuardFrame) at most vr_parry_timed_window s before the blow; a guard held
// up all along is a plain parry. Over the parried monster's group's Parry Poise (Combat > Monster Groups; Off: never
// staggered) it decides the outcome (VR_Parry_Interrupt): blocked only, a flinch, an active-ragdoll stagger or a longer
// one that may go down. Repeated staggers of the same monster are shorter each (vr_parry_repeat), a heavy group's more.
// The same poise above 1 divides the melee's chances to knock it down or unbalance it (VR_Poise_Factor).
.float vr_guard_up_m;  // (a player) when its main hand's guard came up (0: down; VR_Parry_GuardFrame)
.float vr_guard_up_o;  // ... the off hand's
.float vr_guard_up_x;  // ... the arms crossed
.float vr_parry_rep_n;    // (a monster) its staggers in a row, each within vr_parry_repeat_window of the last (0: the first)
.float vr_parry_rep_time; // ... when its last began
float vr_parry_strength;  // the parry VR_Parry just met a blow with: its strength
float vr_parry_welltimed; // ... well timed
float vr_parry_dir_timed; // VR_Parry: this directional parry was well timed (-1: not one; VR_Parry_Strength)
// VR_Parry, while it runs: 1 - its timing's share of what it does to the attacker (a directional parry's VR_DRP_Timing; 0
// else, and outside VR_Parry): its stagger and flinch (VR_Parry_Interrupt), its push, the counter window, the disarm chance.
float vr_parry_timing_cut;
float vr_parry_last_stagger; // VR_Parry_InterruptFor's last stagger (s; the tests: vr_agrunt_test 78)
float() VR_Parry_TimingShare = { return 1 - min(1, max(0, vr_parry_timing_cut)); };
float vr_parry_test_force; // (vr_kdtrig_test_parry while a test's blow is dealt: vr_kdtrig.qc) forced, not the pose's
// VR_Parry_Ragdoll may not send it down stairs, a ledge, a slope (parry balance: a stagger of 2 or under). (Not an
// initialised global: QC makes that a constant, its value shared with the literal's; assigned, every 1 changed.)
float vr_parry_rag_nofall;
float vr_parry_noragdoll; // VR_Parry_InterruptFor: its pain pose's stagger, no ragdoll (a flinch)
float VR_POISE_OFF = 3; // a group whose poise is Off (never staggered) is as poised as this for VR_Poise_Factor

// `m`'s Parry Poise (its monster group's; below 0: Off, a parry never staggers it).
float(entity m) VR_Poise =
{
    return monstergroupget(m, MGP_POISE);
};

// The melee's chances on `e` times this (a shove's knockdown, hits unbalancing it, the ragdoll triggers' melee hits): its
// poise over 1 to the power -vr_poise_chances (Off as VR_POISE_OFF); at or under 1 (grunts .. death knights) 1.
float(entity e) VR_Poise_Factor =
{
    float k = max(0, cvar_hget(cvarh_vr_poise_chances));
    float poise = VR_Poise(e);
    if(poise < 0)
    {
        poise = VR_POISE_OFF;
    }
    return (k > 0 && poise > 1) ? pow(poise, -k) : 1;
};

// StartFrame's player think (VR_Melee_Frame, `self` a player): when each guard came up (its timing: VR_Parry_Strength).
// The pose as for a blow from straight ahead (the view's yaw); a blow parried from the side is never well timed.
void() VR_Parry_GuardFrame =
{
    if(cvar_hget(cvarh_vr_parry) && VR_HandLinesKept(self))
    {
        VR_DRP_HandLines(self); // (a directional parry's timing: vr_dirparry.qc VR_DRP_BecameValid; a bot's swing's line)
    }
    if(!cvar_hget(cvarh_vr_parry) || !cvar_hget(cvarh_vr_parry_balance) || !VRHandsTracked(self))
    {
        self.vr_guard_up_m = 0;
        self.vr_guard_up_o = 0;
        self.vr_guard_up_x = 0;
        return;
    }
    float yaw = self.v_viewangle_y * 0.0174533;
    vector fwd = '1 0 0' * cos(yaw) + '0 1 0' * sin(yaw);
    vector oldForward = v_forward;
    vector oldRight = v_right;
    vector oldUp = v_up;
    float up = VR_Parry_Guard(self, cVR_MainHand, fwd);
    self.vr_guard_up_m = !up ? 0 : self.vr_guard_up_m ? self.vr_guard_up_m : time;
    up = VR_Parry_Guard(self, cVR_OffHand, fwd);
    self.vr_guard_up_o = !up ? 0 : self.vr_guard_up_o ? self.vr_guard_up_o : time;
    up = VR_Parry_ArmsCrossed(self, fwd);
    self.vr_guard_up_x = !up ? 0 : self.vr_guard_up_x ? self.vr_guard_up_x : time;
    v_forward = oldForward;
    v_right = oldRight;
    v_up = oldUp;
};

// The strength of `p`'s parry with `hand` (or the arms crossed): tool x grip x timing (vr_parry_welltimed set).
float(entity p, float hand, float xCrossed) VR_Parry_Strength =
{
    float f = vr_parry_test_force - 10 * floor(vr_parry_test_force / 10); // (a test's: 1 bare, 2 one hand, 3 two)
    float tool;
    float twoHands;
    if(xCrossed)
    {
        tool = max(0, cvar_hget(cvarh_vr_parry_tool_hand));
        twoHands = TRUE;
    }
    else
    {
        float heft = VRIsHandWeaponless(p, hand) ? 0 :
                     min(1, max(0, weaponheft(WeaponIdToModel(VRGetEntWeapon(p, hand), VRGetEntWeaponFlags(p, hand)))));
        float light = max(0, cvar_hget(cvarh_vr_parry_tool_weapon));
        tool = light + (max(0, cvar_hget(cvarh_vr_parry_tool_heavy)) - light) * heft;
        twoHands = vr_parry_test_force ? f == 3 : VRGet2HAiming(p);
    }
    float since = xCrossed ? p.vr_guard_up_x : VR_HAND_FIELD(p, hand, vr_guard_up_m, vr_guard_up_o);
    // (A directional parry's timing: your weapon became valid just before the contact: VR_DRP_BecameValid. The guard's: its raise.)
    vr_parry_welltimed = vr_parry_test_force ? vr_parry_test_force >= 10 :
                         vr_parry_dir_timed >= 0 ? vr_parry_dir_timed :
                         since > 0 && time - since <= max(0, cvar_hget(cvarh_vr_parry_timed_window));
    return tool * (twoHands ? max(0, cvar_hget(cvarh_vr_parry_grip_2h)) : 1) *
           (vr_parry_welltimed ? max(0, cvar_hget(cvarh_vr_parry_timed)) : 1);
};

float(entity m, entity p, float xHold) VR_Parry_Ragdoll; // (vr_kdtrig.qc)
// m parried by p, staggered xStagger s (VR_Parry_Interrupt: vr_parry_stagger's; the ragdoll triggers' short stagger of a
// heavier one, vr_kdtrig.qc VR_KdTrig_Stagger: theirs).
void(entity m, entity p, float xStagger) VR_Parry_InterruptFor =
{
    // The dummy manages its own practice timing. Knockdown/death already own the monster's think.
    if(m.health <= 0 || m.vr_knockdown || m.vr_dummy_striking || !m.th_run)
    {
        return;
    }
    float stagger = xStagger / VR_Attr_Mult(m, VR_ATTR_ST_RECOVER); // (an elite back sooner: vr_elite_recover)
    float ragdollOk = !vr_parry_noragdoll; // (parry balance's flinch: VR_Parry_Interrupt)
    m.vr_parry_stagger_until = time + stagger;
    vr_parry_last_stagger = stagger;
    m.attack_finished = max(m.attack_finished, m.vr_parry_stagger_until);
    m.attack_state = AS_STRAIGHT;
    m.vr_melee_begun = 0;
    entity oldSelf = self;
    self = m;
    // Leap touches can keep biting after their animation is stopped. The landing callback must also
    // return after T_Damage when interrupted, so it cannot overwrite this recovery think.
    if(m.classname == "monster_demon1" || m.classname == "monster_dog" || m.classname == "monster_tarbaby")
    {
        m.touch = SUB_Null;
        m.movetype = MOVETYPE_STEP;
    }
    // A humanoid staggers back as an active ragdoll instead (vr_parry_ragdoll; vr_kdtrig.qc VR_Parry_Ragdoll): the same
    // time, never down on level ground; the knockdown's think owns it till it is up.
    float ragged = FALSE;
    if(ragdollOk && m.classname != "monster_dragon")
    {
        ragged = VR_Parry_Ragdoll(m, p, stagger);
    }
    vr_parry_rag_nofall = FALSE;
    if(ragged)
    {
        self = oldSelf;
        dprint(sprintf("parry interrupt: %s staggered %.2f s (an active ragdoll)\n", m.classname, stagger));
        return;
    }
    // A high pain amount bypasses random flinch thresholds without dealing damage. The spawn's pain can
    // split it (mitosis), and the Guardian's can teleport it: leave their poses alone. An attack still stops
    // when a monster refuses a pain pose.
    // The pain animation its th_pain starts (its frame changed): stepped through (VR_Parry_Pose); else held as it is.
    m.vr_parry_frames = 0;
    m.vr_parry_step = 0;
    m.vr_parry_stagger_start = time;
    float frameBefore = m.frame;
    if(m.classname == "monster_dragon")
    {
        VR_Dragon_ParryInterrupt();
    }
    else if((m.th_pain || m.vr_ad_mon) && m.classname != "monster_tarbaby" && m.classname != "monster_morph")
    {
        m.pain_finished = 0;
        if(VR_AD_Code(m))
        {
            VR_AD_Pain(m, p, 1000, 0); // AD support: AD's pain function (vr_ad_monsters.qc)
        }
        else
        {
            m.th_pain(p, 1000);
        }
        if(m.frame != frameBefore)
        {
            m.vr_parry_frame0 = m.frame;
            m.vr_parry_frames = floor(min(4, max(1, cvar_hget(cvarh_vr_parry_stagger_frames))));
        }
    }
    // (Not the dragon's: it banks as it flies, its own angles.)
    VR_Parry_Unsway(m);
    if(m.classname != "monster_dragon")
    {
        m.vr_parry_sway = min(15, max(0, cvar_hget(cvarh_vr_parry_stagger_sway)));
    }
    VR_Parry_Hold(m);
    self = oldSelf;
    dprint(sprintf("parry interrupt: %s staggered %.2f s (pain frames %g from %g, was %g; sway %g deg)\n", m.classname,
        stagger, m.vr_parry_frames, m.vr_parry_frames ? m.vr_parry_frame0 : m.frame, frameBefore, m.vr_parry_sway));
};

void(entity m, entity p) VR_Parry_Interrupt =
{
    if(m.health <= 0 || m.vr_knockdown || m.vr_dummy_striking || !m.th_run)
    {
        return;
    }
    float stagger = min(3, max(0.1, cvar_hget(cvarh_vr_parry_stagger)));
    float ragdollOk = TRUE;
    vr_parry_rag_nofall = FALSE;
    if(cvar_hget(cvarh_vr_parry_balance))
    {
        // Parry balance: the strength over its poise.
        float poise = VR_Poise(m);
        float ratio = poise < 0 ? 0 : vr_parry_strength / max(0.05, poise);
        string how = "";
        if(poise < 0 || ratio < max(0, cvar_hget(cvarh_vr_parry_block_below)))
        {
            // Blocked: the damage cut (VR_Parry), its attack goes on.
            dprint(sprintf("parry outcome: %s strength %.2f%s poise %s ratio %.2f: blocked\n", m.classname,
                vr_parry_strength, vr_parry_welltimed ? " (well timed)" : "", poise < 0 ? "off" : ftos(poise), ratio));
            return;
        }
        float lo = max(0.1, cvar_hget(cvarh_vr_parry_stagger_min));
        float hi = max(lo, cvar_hget(cvarh_vr_parry_stagger_max));
        float flinch = min(3, max(0.1, cvar_hget(cvarh_vr_parry_flinch)));
        if(ratio < 1)
        {
            stagger = flinch;
            ragdollOk = FALSE;
            how = "flinch";
        }
        else if(ratio <= 2)
        {
            stagger = lo + (hi - lo) * (ratio - 1);
            vr_parry_rag_nofall = TRUE;
            how = "stagger";
        }
        else
        {
            stagger = hi + (max(hi, cvar_hget(cvarh_vr_parry_stagger_heavy)) - hi) * min(1, ratio - 2);
            how = "heavy stagger";
        }
        // Diminishing returns: each stagger within the window of its last shorter (a heavy group's more).
        float window = max(0, cvar_hget(cvarh_vr_parry_repeat_window));
        m.vr_parry_rep_n = (m.vr_parry_rep_time > 0 && time - m.vr_parry_rep_time < window) ? m.vr_parry_rep_n + 1 : 0;
        m.vr_parry_rep_time = time;
        float shorter = pow(min(1, max(0.05, cvar_hget(cvarh_vr_parry_repeat))), m.vr_parry_rep_n * max(1, poise));
        stagger = min(3, max(0.1, stagger * shorter * VR_Parry_TimingShare()));
        if(ragdollOk && stagger < flinch)
        {
            ragdollOk = FALSE; // (cut that short, a flinch)
        }
        dprint(sprintf("parry outcome: %s strength %.2f%s poise %g ratio %.2f: ", m.classname, vr_parry_strength,
            vr_parry_welltimed ? " (well timed)" : "", poise, ratio)); // (sprintf: 8 arguments at most)
        dprint(sprintf("%s %.2f s%s (repeat %g, x%.2f, timing x%.2f)\n", how, stagger, ragdollOk ? "" : " (no ragdoll)",
            m.vr_parry_rep_n, shorter, VR_Parry_TimingShare()));
    }
    else
    {
        stagger = max(0.1, stagger * VR_Parry_TimingShare());
    }
    vr_parry_noragdoll = !ragdollOk;
    VR_Parry_InterruptFor(m, p, stagger);
    vr_parry_noragdoll = FALSE;
    vr_parry_rag_nofall = FALSE;
};

// The hand whose weapon parries a blow from `to` (-1: none), the player's hands looked at with self the player: an armed
// monster's blow is dealt by your weapons' own code with self the monster (its hand and weapon fields its own), and the
// line's helpers that read self saw those: it never parried.
float(entity targ, vector to) VR_Parry_HandFor =
{
    entity was = self;
    self = targ;
    float h = -1;
    if(VR_Parry_Blocks(targ, cVR_MainHand, to))
    {
        h = cVR_MainHand;
    }
    else if(VR_Parry_Blocks(targ, cVR_OffHand, to))
    {
        h = cVR_OffHand;
    }
    self = was;
    return h;
};

// Flat-screen play's guard (his notes 2026-11-10: "In flat screen only, parrying should always parry any melee attack
// coming from the front of the player (not sides or back), regardless of the direction. Directional parry and weapon
// collision requirements should only be for VR."): the hand `p` holds its melee weapon up in the guard with (the right
// mouse button: VR_FlatGuardHand), when the blow comes from within vr_flat_parry_cone degrees (all of it, centred on his
// view's yaw) of where he looks (`to`: towards the attacker, level, unit); vr_parry_at its weapon's middle. -1: no
// guard, or the blow from the side or behind (the headset's rules then, as ever: the guard's pose may still meet it).
float vr_flatguard_parries; // the blows the flat guard parried so far (a "flatguard: parry N" line each: the tests)
float(entity p, vector to) VR_Parry_FlatGuard =
{
    float h = VR_FlatGuardHand(p);
    float cone = cvar_hget(cvarh_vr_flat_parry_cone);
    if(h < 0 || cone <= 0 || VRIsHandWeaponless(p, h))
    {
        return -1;
    }
    float off = fabs(anglemod(vectoyaw(to) - p.v_viewangle_y + 180) - 180);
    if(off > min(180, cone * 0.5))
    {
        dprint(sprintf("parry: flat guard: the blow from %g degrees off the view (the cone %g): not in front\n", rint(off), cone));
        return -1;
    }
    entity was = self;
    self = p;
    vr_parry_at = VR_Parry_WeaponLine(p, h) ? (vr_parry_butt + vr_parry_end) * 0.5 : VRGetEntHandPos(p, h);
    self = was;
    dprint(sprintf("parry: flat guard: hand %g, the blow from %g degrees off the view\n", h, rint(off)));
    return h;
};

// Flat-screen play's crossed-arms guard (flatfists, his words 2026-11-27: "When both hands are empty ... RMB should parry
// (use the crossed arms pose ...)"): both empty fists up (the right mouse button: VR_FlatFistGuard), the blow from within
// vr_flat_fist_guard_cone degrees (all of it, centred on his view's yaw) of where he looks (`to`: towards the attacker,
// level, unit): parried by the crossed arms whatever its way, as the headset's crossed arms (VR_Parry_ArmsCrossed) parry,
// its blow cut by vr_flat_fist_guard_reduction and its push on him times vr_flat_fist_guard_push. From the sides and behind:
// the headset's rules (the pose may still be the crossed arms).
float vr_flatfists_parries; // the blows the crossed-arms guard parried so far (a "flatfists: parry N" line each: the tests)
float(entity p, vector to) VR_Parry_FlatFists =
{
    float cone = cvar_hget(cvarh_vr_flat_fist_guard_cone);
    if(cone <= 0 || !VR_FlatFistGuard(p))
    {
        return FALSE;
    }
    float off = fabs(anglemod(vectoyaw(to) - p.v_viewangle_y + 180) - 180);
    if(off > min(180, cone * 0.5))
    {
        dprint(sprintf("parry: flat fists: the blow from %g degrees off the view (the cone %g): not in front\n", rint(off), cone));
        return FALSE;
    }
    dprint(sprintf("parry: flat fists: crossed arms, the blow from %g degrees off the view\n", rint(off)));
    return TRUE;
};

float vr_parry_pvp; // T_Damage_VRMelee: the blow VR_Parry judges is a player's on another player (multiplayer)
float vr_melee_blowhand; // 1 + the hand whose blow PlayerVRMeleeImpl (client.qc) is dealing; 0: none (a chainsaw's chain...)
float(entity targ, entity inflictor, entity attacker, float damage) VR_Parry =
{
    vr_parried = 0;
    // Some attacks deliver several hits in the same QC callback. None after the successful parry may land,
    // even if that first blow knocked the weapon away or the player lowered their guard.
    if(inflictor == attacker && (attacker.flags & FL_MONSTER) && attacker.vr_parry_stagger_until > time)
    {
        dprint(sprintf("parry interrupt: %s remaining melee hit cancelled\n", attacker.classname));
        return 0;
    }
    // Multiplayer: another player's blow of his hands (T_Damage_VRMelee's vr_parry_pvp) is parried by the guard and the
    // crossed arms as a monster's punch is (single player has no other players); his melee weapon's swing (a blade, an
    // axe, a crowbar: VR_DRP_PvpApplies) by the directional parry, from his swing's line (vr_dirparry.qc, vr_drp_pvp).
    float pvp = vr_parry_pvp && (attacker.flags & FL_CLIENT) && attacker != targ;
    vr_drp_pvp = 0;
    float pvpLine = FALSE;
    if(pvp && inflictor == attacker)
    {
        pvpLine = VR_DRP_PvpApplies(attacker, vr_melee_blowhand);
    }
    if(inflictor != attacker || (!pvp && (!(attacker.flags & FL_MONSTER) || !VR_Parry_MeleeMonster(attacker))) ||
       damage <= 0 || !cvar_hget(cvarh_vr_parry) || targ.classname != "player" || !VR_HandLinesKept(targ)) // (a bot's guard too)
    {
        return damage;
    }

    vector to = attacker.origin - targ.origin;
    to_z = 0;
    // Up close only, as far as the blow reaches (a shambler's lightning also comes from the shambler itself).
    if(vlen(to) > VR_Parry_Range(attacker, VR_IsShambler(attacker) ? 110 : 150))
    {
        return damage;
    }
    to = normalize(to);

    // The globals the monster's attack code may still use after the damage.
    vector oldForward = v_forward;
    vector oldRight = v_right;
    vector oldUp = v_up;

    float hand = -1;
    float pdHand = -1; // a blow that landed on your weapon (VR_PD_Blow): its hand, its gap
    float pdGap = 999;
    // The directional parry (vr_dirparry.qc): a blow with a line (an armed humanoid's melee weapon swung at you, a monster's
    // own blow its frames give one for) is parried only by a weapon held across its way, where they meet. Other blows
    // (a bite, a leap, a punch: no way to be across) by the guard. An armed humanoid's swing stopped already: nothing lands;
    // a monster's attack parried already: its other blows as the parry's cooldown has them.
    float drp = pvpLine || (!pvp && (vr_drp_release || vr_drp_forced || VR_DRP_Applies(attacker))); // (a player's fist: the guard's)
    float baked = drp && !attacker.vr_ag && !pvpLine;
    vr_drp_cut = 0;
    // Flat-screen play's guard: what comes from the front is parried, whatever its way (VR_Parry_FlatGuard); a blow with a
    // line is then met as a directional parry met it (its damage through, its swing stopped), without its sparks' meeting.
    float flatGuard = FALSE;
    float flatFists = FALSE; // (the crossed-arms guard of flat play's empty hands: VR_Parry_FlatFists)
    if(drp && VR_DRP_Done(attacker) && !vr_drp_forced)
    {
        if(!baked)
        {
            dprint(sprintf("dirparry: %s's swing already stopped: nothing lands\n", attacker.classname));
            return 0;
        }
        hand = attacker.vr_drp_by;
        vr_parry_at = VRGetEntHandPos(targ, hand);
    }
    else if(!vr_parry_test_force && VR_Parry_FlatGuard(targ, to) >= 0)
    {
        flatGuard = TRUE;
        hand = VR_FlatGuardHand(targ);
    }
    else if(!vr_parry_test_force && VR_Parry_FlatFists(targ, to))
    {
        flatFists = TRUE; // (no hand: the crossed arms, below)
    }
    else if(drp)
    {
        hand = VR_DRP_Blow(targ, attacker, damage);
        pdHand = hand < 0 ? vr_drp_hand : -1; // (landed: its reading's weapon met, not across: vr_playerdisarm.qc)
        pdGap = vr_drp_gap;
        if(vr_drp_deferred)
        {
            v_forward = oldForward;
            v_right = oldRight;
            v_up = oldUp;
            return 0; // (held back: its blade followed on, VR_DRP_Frame, VR_DRP_HeldThink)
        }
    }
    else
    {
        vr_parry_from = attacker.origin;
        // (another player's blow from a remote client: the guard where his screen showed it, MP_PLAN.md B8c)
        float lc = lagcompbegin(attacker);
        hand = VR_Parry_HandFor(targ, to);
        if(lc)
        {
            lagcompend();
        }
    }
    if(hand < 0 && !flatFists)
    {
        // Why not (developer 1): where the blow came from (0 ahead, 90 on the left) and how far.
        float fromYaw = anglemod(vectoyaw(to) - targ.v_viewangle_y + 180) - 180;
        dprint("parry: none: "); dprint(attacker.classname); dprint(" at "); dprint(ftos(rint(fromYaw)));
        dprint(" degrees, "); dprint(ftos(rint(vlen(attacker.origin - targ.origin)))); dprint(" units\n");
    }
    vr_parry_from = '0 0 0';

    // Unarmed: arms crossed in front take the blow on the forearms (both hands knocked, less taken
    // off than with a weapon).
    float armsCrossed = FALSE;
    if(hand < 0)
    {
        armsCrossed = (flatFists || VR_Parry_ArmsCrossed(targ, to));
    }
    // (The crossed arms' share of the blow taken off and their push on him: flat play's guard its own, vr_flat_fist_guard_*.)
    float armsCut = flatFists ? cvar_hget(cvarh_vr_flat_fist_guard_reduction) : cvar_hget(cvarh_vr_parry_unarmed_reduction);
    float armsPush = flatFists ? max(0, cvar_hget(cvarh_vr_flat_fist_guard_push)) : 1;
    // A test's forced parry (vr_kdtrig_test_parry: 1 the arms crossed, 2 and 3 the main hand's weapon), the pose not
    // looked at.
    if(vr_parry_test_force)
    {
        float forced = vr_parry_test_force - 10 * floor(vr_parry_test_force / 10);
        armsCrossed = forced == 1;
        hand = forced == 1 ? -1 : cVR_MainHand;
        vr_parry_at = VRGetEntHandPos(targ, cVR_MainHand);
    }
    // Its strength (parry balance: VR_Parry_Interrupt's outcome).
    vr_parry_strength = 0;
    vr_parry_welltimed = FALSE;
    if(hand >= 0 || armsCrossed)
    {
        vr_parry_dir_timed = (drp && !flatGuard && hand >= 0 && !armsCrossed) ? (baked ? attacker.vr_drp_timed : vr_drp_ag_timed) : -1;
        vr_parry_strength = VR_Parry_Strength(targ, hand, armsCrossed);
        // (his rule, 2026-11-15: the right direction parries at any timing; early or late, its effect on it much less)
        // (not a test's forced parry: the pose not looked at, no directional parry read for this blow, its timing a
        // stale one, 0 before any: every forced parry's stagger, push and disarm went to nothing; agrunt 24, 2026-11-15)
        vr_parry_timing_cut = (vr_parry_dir_timed >= 0 && !vr_parry_test_force) ?
            1 - (baked ? attacker.vr_drp_timing : vr_drp_ag_timing) : 0;
    }
    // The parry's cooldown, per monster (vr_parry_cooldown; NOTES.md vrfiringrange_2026-10-01_16-44-46, _22-58-06,
    // _22-59-02: the ogre's chainsaw, a knight's swing, one attack several quick blows): a blow parried within that long
    // of its last parried blow is still parried (its damage cut, the knock felt and both pushed apart as ever) but is no
    // new parry: no sound, no sparks, no stamina spent (no weapon knocked away), and above all no new counter window
    // (VR_Counter_Open's shing and glow, which combat 4's quiet parry still replayed for every blow, and its window
    // restarted). Its next attack is a full parry again.
    float quiet = FALSE;
    if((hand >= 0) || armsCrossed)
    {
        // Combat 6 (vr_parry_cooldown_attack): a blow of the same melee attack as its last parried blow is a cooldown
        // blow too, however long between them (the fiend's two claws 0.6 s apart, the Overlord's double smash 0.5 s,
        // the shambler's chained swings): one attack, one parry, one stamina cost. The attack: from its th_melee call
        // (.vr_melee_begun: ai.qc, fight.qc, hip_mon_grem.qc) until it runs again (ai_run clears it), 2 s at most (a
        // monster with its own AI that never calls ai_run).
        float cooldown = max(0, cvar_hget(cvarh_vr_parry_cooldown));
        float sameAttack = (cooldown > 0 && cvar_hget(cvarh_vr_parry_cooldown_attack) && attacker.vr_melee_begun > 0 &&
                            time - attacker.vr_melee_begun < 2 && attacker.vr_parry_last >= attacker.vr_melee_begun);
        quiet = ((cooldown > 0 && attacker.vr_parry_last > 0 && time - attacker.vr_parry_last < cooldown) || sameAttack);
        if(quiet)
        {
            dprint(sprintf("parry: %s again %.2f s after its last parried blow%s: cooldown (damage cut, no sound, no "
                "counter)\n", attacker.classname, time - attacker.vr_parry_last, sameAttack ? ", same attack" : ""));
        }
        attacker.vr_parry_last = time;
    }
    if(quiet)
    {
        // (The same attack: the first parry's sound, sparks, stamina and counter window stand.)
        vr_parried = armsCrossed ? 2 : 1;
        entity oldSelfQ = self;
        self = targ;
        if(armsCrossed)
        {
            haptic(cVR_MainHand, 0.0, 0.3, 60, 1.0);
            haptic(cVR_OffHand, 0.0, 0.3, 60, 1.0);
            handimpact(cVR_MainHand, 4, to * -1);
            handimpact(cVR_OffHand, 4, to * -1);
        }
        else
        {
            haptic(hand, 0.0, 0.3, 90, 1.0);
            handimpact(hand, 5, to * -1);
            if(VRGet2HAiming(self))
            {
                haptic(VRGetOtherHand(hand), 0.0, 0.25, 90, 0.8);
                handimpact(VRGetOtherHand(hand), 3, to * -1);
            }
        }
        self = oldSelfQ;
        float pushE = armsCrossed ? 260 : 320;
        float liftE = armsCrossed ? 90 : 120;
        float pushK = cvar_hget(cvarh_vr_parry_push_enemy) * VR_Parry_TimingShare();
        VR_Push(attacker, to, pushE * pushK, liftE * pushK);
        if(!attacker.vr_eshove_striking) // (a shove pushes you its own way: VR_EnemyShove_Hit)
        {
            float pushP = armsCrossed ? 200 * armsPush : 180;
            VR_Push(targ, to * -1, pushP * cvar_hget(cvarh_vr_parry_push_player), 40 * cvar_hget(cvarh_vr_parry_push_player));
        }
        VR_Motion_Event("parry", armsCrossed ? "arms" : VR_Motion_HandSub(hand), armsCrossed ? -1 : hand, damage,
            armsCrossed ? VRGetEntHandPos(targ, cVR_MainHand) : vr_parry_at, attacker, "cooldown");
        VR_Parry_Interrupt(attacker, targ);
        v_forward = oldForward;
        v_right = oldRight;
        v_up = oldUp;
        float cut = armsCrossed ? armsCut : cvar_hget(cvarh_vr_parry_reduction);
        if(drp && hand >= 0)
        {
            if(!baked && !flatGuard)
            {
                VR_DRP_Effects(targ, attacker, hand); // (its own meeting: sparks there, the clang)
            }
            cut = 1 - cvar_hget(baked ? cvarh_vr_dirparry_through_monster : cvarh_vr_dirparry_through_armed);
        }
        vr_parry_timing_cut = 0;
        return damage * (1 - min(1, max(0, cut)));
    }
    if(armsCrossed)
    {
        entity oldSelfX = self;
        self = targ;
        VR_SoundVaried(self, CHAN_AUTO, "fisthit.wav", 1, ATTN_NORM);
        sound(self, CHAN_AUTO, "demon/dland2.wav", 0.5, ATTN_NORM);
        haptic(cVR_MainHand, 0.0, 0.3, 60, 1.0);
        haptic(cVR_OffHand, 0.0, 0.3, 60, 1.0);
        handimpact(cVR_MainHand, 4, to * -1);
        handimpact(cVR_OffHand, 4, to * -1);
        particle2(VRGetHandPos(cVR_MainHand) + to * 4, (to * -1 + '0 0 0.5') * 60, QVR_PARTICLE_PRESET_BULLETPUFF, 12);
        self = oldSelfX;

        VR_Push(attacker, to, 260 * cvar_hget(cvarh_vr_parry_push_enemy), 90 * cvar_hget(cvarh_vr_parry_push_enemy));
        if(!attacker.vr_eshove_striking) // (a shove pushes you its own way: VR_EnemyShove_Hit)
        {
            VR_Push(targ, to * -1, 200 * armsPush * cvar_hget(cvarh_vr_parry_push_player),
                40 * armsPush * cvar_hget(cvarh_vr_parry_push_player));
        }
        dprint("parry: "); dprint(attacker.classname); dprint(" with crossed arms\n");
        VR_Motion_Event("parry", "arms", -1, damage, VRGetHandPos(cVR_MainHand), attacker, "");
        vr_parried = 2;
        VR_Highlight_Parry(targ, attacker, -1);
        VR_Counter_Open(targ, -1);
        float armsIn = damage;
        damage = damage * (1 - min(1, max(0, armsCut)));
        if(flatFists)
        {
            vr_flatfists_parries = vr_flatfists_parries + 1;
            dprint(sprintf("flatfists: parry %g (%s), damage %g -> %g\n", vr_flatfists_parries, attacker.classname, armsIn,
                damage)); // (flatfists_test.sh)
        }
    }

    if(hand >= 0)
    {
        entity oldSelf = self;
        self = targ;

        vector at = vr_parry_at + to * 4;
        // Its own ring (vr_bash_sound, its volume; round 18), apart from a blow landing; 0: silent.
        float parrySound = cvar_hget(cvarh_vr_bash_sound);
        if(parrySound > 0)
        {
            sound(self, VRGetHandChannel(hand), "vr/parry.wav", min(1, parrySound), ATTN_NORM);
            VR_SoundVaried(self, VRGetHandChannel(hand), "player/axhit2.wav", 0.35 * min(1, parrySound), ATTN_NORM);
        }
        if(drp && !flatGuard)
        {
            VR_DRP_Effects(targ, attacker, hand); // (the sparks where the two weapons met, the clang)
        }
        else
        {
            particle2(at, (to * -1 + '0 0 0.5') * 80, QVR_PARTICLE_PRESET_SPARKS, 24);
        }
        haptic(hand, 0.0, 0.3, 90, 1.0);
        handimpact(hand, 5, to * -1);

        float twoHanded = VRGet2HAiming(self);
        if(twoHanded)
        {
            float other = VRGetOtherHand(hand);
            haptic(other, 0.0, 0.25, 90, 0.8);
            handimpact(other, 3, to * -1);
        }

        self = oldSelf;

        // Both are pushed apart (vr_parry_push_enemy, vr_parry_push_player; it by the timing's share).
        float pushT = cvar_hget(cvarh_vr_parry_push_enemy) * VR_Parry_TimingShare();
        VR_Push(attacker, to, 320 * pushT, 120 * pushT);
        if(!attacker.vr_eshove_striking) // (a shove pushes you its own way: VR_EnemyShove_Hit)
        {
            VR_Push(targ, to * -1, 180 * cvar_hget(cvarh_vr_parry_push_player), 40 * cvar_hget(cvarh_vr_parry_push_player));
        }

        dprint("parry: "); dprint(attacker.classname); dprint(" with hand "); dprint(ftos(hand));
        dprint(twoHanded ? " (two hands)\n" : "\n");
        VR_Motion_Event("parry", VR_Motion_HandSub(hand), hand, damage, vr_parry_at, attacker, twoHanded ? "two hands" : "");
        vr_parried = 1;
        if(flatGuard)
        {
            vr_flatguard_parries = vr_flatguard_parries + 1;
            dprint(sprintf("flatguard: parry %g (%s)\n", vr_flatguard_parries, attacker.classname)); // (flatparry_test.sh)
        }
        VR_AG_Parried(attacker, targ); // VR: an armed grunt's weapon may be knocked out of its hand (vr_armedgrunt_play.qc)

        // What the parry costs: with parry stamina on, the parry that empties it knocks the weapon away (one hand or
        // two); else, held in one hand, the drop chance may.
        float knocked = FALSE;
        if(cvar_hget(cvarh_vr_parry_stamina))
        {
            knocked = VR_Stamina_Parry(targ, hand, twoHanded);
        }
        else if(!twoHanded)
        {
            knocked = random() < cvar_hget(cvarh_vr_parry_drop_chance);
        }
        if(knocked)
        {
            self = targ;
            DropWeaponInHand(self, hand, VRGetEntWeapon(self, hand), VRGetEntWeaponFlags(self, hand));
            sprint(self, cvar_hget(cvarh_vr_parry_stamina) ? "Exhausted: the blow knocks the weapon out of your hand!\n" :
                "The blow knocks the weapon out of your hand!\n");
            self = oldSelf;
        }
        VR_Highlight_Parry(targ, attacker, hand);
        VR_Counter_Open(targ, hand);
        // (a blow with a line: vr_dirparry_through_*; the guard's: vr_parry_reduction)
        damage = damage * (1 - min(1, max(0, !drp ? cvar_hget(cvarh_vr_parry_reduction) :
            1 - cvar_hget(baked ? cvarh_vr_dirparry_through_monster : cvarh_vr_dirparry_through_armed))));
    }
    else if(drp && !armsCrossed && vr_drp_cut > 0)
    {
        damage = damage * (1 - min(1, vr_drp_cut)); // (a partial directional parry: vr_dirparry_partial)
    }
    if(hand < 0 && !armsCrossed)
    {
        // VR: landed (on your weapon, not across it; or on your body): knocked out? (vr_playerdisarm.qc)
        VR_PD_Blow(targ, attacker, pdHand, damage, pdGap, drp);
    }

    if(vr_parried)
    {
        VR_Parry_Interrupt(attacker, targ);
        if(drp && !baked && hand >= 0 && attacker.vr_parry_stagger_until <= time && attacker.health > 0)
        {
            // (its swing stopped whatever the parry balance says: a flinch on its feet, the opening)
            vr_parry_noragdoll = TRUE;
            VR_Parry_InterruptFor(attacker, targ, min(3, max(0.05, cvar_hget(cvarh_vr_dirparry_opening) * VR_Parry_TimingShare())));
            vr_parry_noragdoll = FALSE;
        }
    }
    vr_parry_timing_cut = 0;
    v_forward = oldForward;
    v_right = oldRight;
    v_up = oldUp;
    return damage;
};

// The next T_Damage only deals its damage, as a blow (T_DamageImpl's melee rules): its source did its own parry,
// beheading and push (a chainsaw's tick: VR_Chainsaw_Cut). T_Damage clears it at once, so a hit inside that one (a barrel's
// blast it sets off) is an ordinary hit.
float vr_dmg_dealonly;

float(entity targ, entity inflictor, entity attacker, float damage) T_Damage =
{
    if(vr_dmg_dealonly)
    {
        vr_dmg_dealonly = FALSE;
        return T_DamageImpl(targ, inflictor, attacker, damage, 1);
    }
    float parried = VR_Parry(targ, inflictor, attacker, damage);
    if(vr_parried)
    {
        vr_parry_count = vr_parry_count + 1; // (the tests: vr_meleerules_test.qc)
        vr_parry_count_by = attacker;
    }
    // VR: an armed one parries a monster's melee blow on its weapon (vr_armedgrunt_parry.qc): cut, and no pain from it.
    float agp = FALSE;
    float agpPain = 0;
    if(targ.vr_ag && !(attacker.flags & FL_CLIENT))
    {
        parried = VR_AGPar_Blow(targ, inflictor, attacker, parried);
        agp = vr_agpar_now;
    }
    float corpse = targ.vr_corpse == 2 || targ.vr_corpse_dying;
    float qpop = VR_Decap_QuadArm(targ, inflictor, attacker, parried); // VR: with Quad, any headshot kill pops (vr_decap.qc)
    if(agp)
    {
        agpPain = targ.pain_finished;
        targ.pain_finished = time + 0.1;
    }
    float r = T_DamageImpl(targ, inflictor, attacker, parried, 0);
    if(agp)
    {
        targ.pain_finished = agpPain;
        vr_agpar_now = FALSE;
    }
    if(qpop)
    {
        VR_Decap_After(targ);
    }
    if(cvar_hget(cvarh_vr_debug_shots) && (attacker.flags & FL_CLIENT) && targ != attacker)
    {
        dprint(sprintf("damage: %s %g by %s (part %g at %v), health %g\n", targ.classname, parried, inflictor.classname,
            hit_time == time ? hit_zone : -1, hit_at, targ.health));
    }

    // VR: hit reactions: a heavy hit shoves a monster (vr_hit_push), a killing blow throws the body
    // (vr_kill_push; an explosion's away from it). Not a corpse's (vr_corpse_gib): it lies still.
    if(r && !corpse && (targ.flags & FL_MONSTER) && (attacker.flags & FL_CLIENT))
    {
        vector from = inflictor == attacker ? attacker.origin : (inflictor.absmin + inflictor.absmax) * 0.5;
        // (A gun stuck in it, fired (vr_propfire.qc: vr_fire_prop): its shove and throw times vr_embed_fire_push, so the body
        // stays on the hand holding the gun (bayonet2: a super shotgun's point-blank 56 shoved it 336 u/s away, off the hand).)
        float stuckShot = (vr_fire_prop != world && vr_fire_prop.vr_stick_ent == targ) ? max(0, cvar_hget(cvarh_vr_embed_fire_push)) : 1;
        float hitPush = cvar_hget(cvarh_vr_hit_push) * stuckShot;
        if(targ.health <= 0)
        {
            float killPush = cvar_hget(cvarh_vr_kill_push) * VR_KillPush_Mult(inflictor) * stuckShot;
            if(cvar_hget(cvarh_vr_debug_shots))
            {
                dprint(sprintf("kill push: %s by %s (%g damage): x%.2f\n", targ.classname, inflictor.classname, damage, killPush));
            }
            VR_Push(targ, targ.origin - from, min(700, damage * 14) * killPush, min(260, damage * 5) * killPush);
        }
        else if(damage >= 15)
        {
            VR_Push(targ, targ.origin - from, min(350, damage * 6) * hitPush, min(80, damage * 1.5) * hitPush);
        }
    }

    // VR: a monster's melee blow that was not parried throws the player back (vr_melee_push_player;
    // Quake's own push is weak).
    if(r && parried == damage && inflictor == attacker && (attacker.flags & FL_MONSTER) &&
       targ.classname == "player" && VR_Parry_MeleeMonster(attacker) && !attacker.vr_eshove_striking &&
       vlen(attacker.origin - targ.origin) < VR_Parry_Range(attacker, 150))
    {
        VR_Push(targ, targ.origin - attacker.origin, damage * 12 * cvar_hget(cvarh_vr_melee_push_player),
            damage * 3 * cvar_hget(cvarh_vr_melee_push_player));
    }
    return r;
};

// Quad Damage's sound (items/damage3.wav, at most once a second) plays when you deal damage, not when you press a
// trigger (archive/ROUND21.md, "Debug menu; quad sound; grenade catch default; no empty-hand deflection"): a gun's shot
// (SuperDamageSound in the guns' firing, as in id's game), a blow landing on something that takes it
// (T_Damage_VRMelee: a weapon's, a fist's, a club's, the headbutt), a bash or shove that hurts, the grappling hook
// biting. The trigger alone (a melee weapon, the fist, something held, the hook fired) is silent. vr_debug_shots
// prints each, with what played it.
void(entity xPlayer, string xWhy) VR_QuadSound =
{
    if(xPlayer.super_damage_finished <= time || xPlayer.super_sound >= time)
    {
        return;
    }

    xPlayer.super_sound = time + 1;
    sound(xPlayer, CHAN_BODY, "items/damage3.wav", 1, ATTN_NORM);
    if(cvar_hget(cvarh_vr_debug_shots))
    {
        dprint(sprintf("quad sound: %s\n", xWhy));
    }
};

float(entity targ, entity attacker) VR_Melee_RagdollPush; // (vr_melee.qc)
float(entity targ, float xDamage, float xHand) VR_Prop_BlowDamage; // (vr_carry.qc)
float(entity targ, entity inflictor, entity attacker, float damage) T_Damage_VRMelee =
{
    // A prop that breaks (a crate, an explosive box, AD's breakables...) struck by a hand's blow: the impact rule's damage
    // instead (VR_Prop_BlowDamage: from the blow's speed; a light one none, it only pushes). Else positional damage
    // (VR_Melee_Positional): the zone of the point on the model it met, the same the guns use; with Positional Damage
    // off: 1, and nothing is recorded.
    // An armed monster's blow (your weapons' own code, dealt by it: vr_armedgrunt_pose.qc VR_AGP_Strike) parried as any
    // monster's melee (VR_Parry: its windows, stamina, stagger, sounds, haptics). This path never went through T_Damage:
    // its blows could not be parried.
    if(attacker.vr_ag && (attacker.flags & FL_MONSTER) && (targ.flags & FL_CLIENT))
    {
        damage = VR_Parry(targ, inflictor, attacker, damage);
        if(damage <= 0)
        {
            return FALSE;
        }
    }
    // Multiplayer: a player's blow on another player, parried by the other's guard as a monster's punch (VR_Parry: the
    // other's own hands judged; the blow cut, both pushed apart). Single player has no other players.
    else if((attacker.flags & FL_CLIENT) && (targ.flags & FL_CLIENT) && targ != attacker && (coop || deathmatch))
    {
        vr_parry_pvp = TRUE;
        damage = VR_Parry(targ, inflictor, attacker, damage);
        vr_parry_pvp = FALSE;
        if(vr_parried)
        {
            vr_parry_count = vr_parry_count + 1; // (the tests: vr_dmrules_test.qc's parry of a bot's swing)
            vr_parry_count_by = attacker;
        }
        if(damage <= 0)
        {
            return FALSE;
        }
    }
    // VR: an armed one parries a blow that meets its weapon first (yours, or an armed monster's: vr_armedgrunt_parry.qc):
    // cut, no zone multiplier, no beheading, no pain from it.
    float agp = FALSE;
    float agpPain = 0;
    if(targ.vr_ag && targ != attacker)
    {
        damage = VR_AGPar_Blow(targ, inflictor, attacker, damage);
        agp = vr_agpar_now;
        if(vr_agbc_stopped)
        {
            // (stopped on its blade: VR_AG_BladeContact's sparks and clang already; nothing reaches its body)
            vr_agbc_stopped = FALSE;
            vr_agpar_now = FALSE;
            return FALSE;
        }
    }
    float prop = -1;
    if(hit_kind == QVR_HITKIND_MELEE && vr_melee_blowhand == hit_hand + 1 && attacker == self &&
       (attacker.flags & FL_CLIENT))
    {
        prop = VR_Prop_BlowDamage(targ, damage, hit_hand);
    }
    float mult = 1;
    // (Flat V's two-fisted overhead blow: its push times vr_flat_overhand_2h_push on top of what its damage gives;
    // VR_HandTwoFisted.)
    float pushTwoFist = 1;
    if(hit_kind == QVR_HITKIND_MELEE && attacker == self && (attacker.flags & FL_CLIENT) && VR_HandTwoFisted(attacker, hit_hand))
    {
        pushTwoFist = max(0, cvar_hget(cvarh_vr_flat_overhand_2h_push));
    }
    float pushDamage = damage * pushTwoFist;
    if(prop >= 0)
    {
        damage = prop;
        if(damage <= 0)
        {
            if(targ.takedamage)
            {
                VR_Push(targ, targ.origin - attacker.origin, min(600, pushDamage * 10) * cvar_hget(cvarh_vr_melee_push),
                    min(200, pushDamage * 3) * cvar_hget(cvarh_vr_melee_push));
            }
            return FALSE;
        }
    }
    else if(!agp)
    {
        mult = VR_Melee_Positional(targ, hit_pos, hit_dir);
        damage = VR_Melee_CapDamage(damage * mult, mult);
        pushDamage = damage * pushTwoFist;
    }
    float decap = FALSE;
    if(!agp)
    {
        VR_Teeth_Blow(targ, attacker, damage); // VR: a punch to the face knocks teeth out (vr_teeth.qc)
        VR_GoreSnd_FaceBlow(targ, attacker, damage); // VR: a heavy blow to the face: a choke, not a cry (vr_teeth.qc)
        decap = VR_Decap_Blow(targ, attacker, damage); // VR: a beheading cut (vr_decap.qc): Killed cuts the head off
    }
    float alive = targ.health > 0 && !targ.vr_corpse && !targ.vr_corpse_dying; // (a corpse keeps its own health to gib)
    float hotHand = hit_kind == QVR_HITKIND_MELEE ? hit_hand : -1;
    vector hotAt = hit_pos;
    vector hotDir = hit_dir;
    float head = agp ? FALSE : VR_HitStagger_Head(targ, hit_pos);
    if(agp)
    {
        agpPain = targ.pain_finished;
        targ.pain_finished = time + 0.1;
    }
    float r = T_DamageImpl(targ, inflictor, attacker, damage, 1);
    if(agp)
    {
        targ.pain_finished = agpPain;
        vr_agpar_now = FALSE;
    }
    if(decap)
    {
        VR_Decap_After(targ);
    }
    if(hotHand >= 0 && cvar_hget(cvarh_vr_debug_melee_blades))
    {
        meleeshow(hotHand, 6, hotAt, '0 0 0', damage); // VR: Show Melee Blades: the blow's damage (vr_meleeshow.hpp)
    }
    // VR: an incandescent blade sets what it struck on fire (vr_hotblade.qc).
    if(hotHand >= 0 && damage > 0)
    {
        VR_HotBlade_Struck(attacker, hotHand, targ, alive, hotAt, hotDir);
    }
    if(r && damage > 0 && targ != attacker && (attacker.flags & FL_CLIENT))
    {
        VR_QuadSound(attacker, "a blow landed");
    }
    if((attacker.flags & FL_CLIENT) && targ != attacker)
    {
        vr_melee_blows = vr_melee_blows + 1;
        vr_melee_blow_dmg = damage;
        vr_melee_blow_by = attacker;
        vr_melee_blow_on = targ;
        vr_melee_blow_hand = vr_melee_blowhand;
    }
    if(cvar_hget(cvarh_vr_debug_shots) && (attacker.flags & FL_CLIENT) && targ != attacker)
    {
        dprint(sprintf("damage: %s %g by a melee blow (part %g x%.2f at %v), health %g\n", targ.classname, damage,
            hit_time == time ? hit_zone : -1, mult, hit_pos, targ.health));
    }

    // VR: melee blows push what they hit (vr_melee_push); a ragdoll or a corpse as two bodies meeting
    // (VR_Melee_RagdollPush, vr_melee.qc).
    // (A prop's by the blow's own damage, not the impact rule's.)
    if(targ != attacker && targ.takedamage && !VR_Melee_RagdollPush(targ, attacker))
    {
        VR_Push(targ, targ.origin - attacker.origin, min(600, pushDamage * 10) * cvar_hget(cvarh_vr_melee_push),
            min(200, pushDamage * 3) * cvar_hget(cvarh_vr_melee_push));
    }
    // VR: a strong blow may unbalance it as a shove does (vr_hitstagger.qc; a head blow counts more).
    if(r && alive && damage > 0 && !agp) // (a parried blow: its weapon took it)
    {
        VR_HitStagger_Melee(targ, attacker, targ.origin - attacker.origin, damage, head);
    }
    return r;
};

/*
============
T_RadiusDamage
============
*/
// VR: an explosion rumbles in the hands of the players near it (vr_explosion_rumble), fading with
// distance.
void(vector xOrigin, float xPower) VR_ExplosionRumble =
{
    if(!cvar_hget(cvarh_vr_explosion_rumble))
    {
        return;
    }
    float reach = 300 + xPower * 3;
    entity oldSelf = self;
    entity p = VR_Player();
    while(p)
    {
        float d = vlen(p.origin - xOrigin);
        if(p.ishuman && d < reach)
        {
            float a = 1 - d / reach;
            self = p;
            haptic(cVR_MainHand, 0.0, 0.2 + 0.3 * a, 45, a);
            haptic(cVR_OffHand, 0.0, 0.2 + 0.3 * a, 45, a);
        }
        p = VR_NextPlayer(p);
    }
    self = oldSelf;
};

void(entity e, entity xInflictor, entity xAttacker, float xDamage) VR_Burn_Blast; // (vr_burning.qc)
.entity vr_impulse_by; // who last flung it (a blast's attacker): credited for what it then hits (VR_Prop_Flung)
.float vr_impulse_t;   // ... when

void(entity inflictor, entity attacker, float damage, entity ignore) T_RadiusDamage =
{
    VR_ExplosionRumble(inflictor.origin, damage);
    physicsblast(inflictor.origin, damage);
    VR_Stealth_Blast(inflictor.origin, damage); // QVR: heard far, by its size (vr_stealth.qc)

    float     points;
    entity    head;
    vector    org;

    IsExplosionDamage = 1;
    vr_limb_blast_at = inflictor.origin; // VR: the limbs near it may pop (vr_limbs.qc, vr_limbs_blast_chance)
    vr_limb_blast_by = attacker;
    vr_limb_blast_time = time;
    float hlKills = vr_hl_kills; // VR: the highlight log: the kills it makes (vr_highlights.qc)
    vr_hl_blast_depth = vr_hl_blast_depth + 1;

    head = findradius(inflictor.origin, damage+40);

    while(head)
    {
        if(head != ignore)
        {
            VR_Burn_Blast(head, inflictor, attacker, damage); // VR: flammable things near it catch fire
            head.vr_impulse_by = attacker; // VR: what it flings hits on its attacker's account
            head.vr_impulse_t = time;
            if(head.takedamage)
            {
                org = head.origin + (head.mins + head.maxs)*0.5;
                points = 0.5*vlen(inflictor.origin - org);
                if(points < 0)
                    points = 0;
                points = damage - points;
                if(head == attacker)
                    points = points * 0.5;
                if(points > 0)
                {
                    if(CanDamage(head, inflictor))
                    {    // shambler takes half damage from all explosions
                        VR_Hit_BeginAs(QVR_HITKIND_SPLASH, FALSE);
                        if(VR_IsShambler(head))
                            T_Damage(head, inflictor, attacker, points*0.5);
                        else
                            T_Damage(head, inflictor, attacker, points);
                        VR_Hit_End();
                    }
                }
            }
        }
        head = head.chain;
    }
    vr_hl_blast_depth = vr_hl_blast_depth - 1;
    VR_Highlight_Blast(inflictor, attacker, vr_hl_kills - hlKills);
};

/*
============
T_BeamDamage
============
*/
void(entity attacker, float damage) T_BeamDamage =
{
    float     points;
    entity    head;

    head = findradius(attacker.origin, damage+40);

    while(head)
    {
        if(head.takedamage)
        {
            points = 0.5*vlen(attacker.origin - head.origin);
            if(points < 0)
                points = 0;
            points = damage - points;
            if(head == attacker)
                points = points * 0.5;
            if(points > 0)
            {
                if(CanDamage(head, attacker))
                {
                    VR_Hit_BeginAs(QVR_HITKIND_SPLASH, FALSE);
                    if(VR_IsShambler(head))
                        T_Damage(head, attacker, attacker, points*0.5);
                    else
                        T_Damage(head, attacker, attacker, points);
                    VR_Hit_End();
                }
            }
        }
        head = head.chain;
    }
};

// The tests' target (the engine's vr_ragdoll_act, vr_ragtest.cpp: the nearest monster of a kind it supports, set by
// VR_TestOnly for the length of one test call): world, the nearest as each test finds it. VR_TestKill_Frame,
// VR_TestHit_Frame, VR_Limb_TestTarget (vr_test_cut) and VR_Knockdown_Test take it instead of their nearest.
#ifdef QVR_TESTS
entity vr_test_only;
#endif
