// vr_enemyshove.qc -- grunts, enforcers and vores shove you away when you stand too close (archive/ROUND21.md, "Grunts and
// enforcers shove you"; archive/ROUND22.md, "The vore shoves you"; Combat > Enemy Shoves):
// - within reach (VR_EnemyShove_Reach: vr_enemy_shove_range between the middles, flat, plus how much wider than a grunt
//   it is) for vr_enemy_shove_delay seconds, a grunt, an enforcer or a vore (vr_enemy_shove_vore) able to
//   (VR_EnemyShove_Ready: alive, on its feet, not staggered, not sliding from a push) starts its shove (a grunt's and an
//   enforcer's model's shove1..shove6 frames: Misc/quakevr/make_enemyshove.py; a vore's two-handed push, its model's
//   shove1..shove7: Misc/quakevr/make_voreshove.py, orig_mon_shalrath.qc shal_shove1) instead of what it was about to do;
//   An armed grunt or enforcer (vr_armedgrunt.qc) plays the Shove pose instead (archive/ROUND22.md,
//   "Armed humanoids' shove"; vr_armedgrunt_pose.qc VR_AGP_Shove: the pose keys' wind-up, push and recover over its
//   stand frames, 0.56 s), its blow as the push phase ends (0.3 s in, as the frames' was); with vr_agrunt_shove 2 also
//   with a melee weapon or its fists (with 1, those only strike);
// - its blow (a grunt's and an enforcer's 4th frame, a vore's 5th) deals vr_enemy_shove_damage and pushes you
//   vr_enemy_shove_distance units away, if you are still in reach and ahead of it (an enforcer's:
//   vr_enemy_shove_enforcer_damage and _distance times as much; a vore's: vr_enemy_shove_vore_damage and _distance);
//   hanging from a ledge or a rung, you let go (VR_Climb_KnockOff) and are pushed;
// - the blow goes through the parry (combat.qc VR_Parry, as a melee monster's blow: .vr_eshove_striking): parried, its
//   damage is cut as any parry's, and vr_enemy_shove_parry_reduction of the push is taken off (as vr_parry_reduction
//   takes off the damage; the parry's own push of you is left out for it);
// - then vr_enemy_shove_cooldown seconds before its next shove (from its start: parried or not, landed or not).
// The check runs in the AI's stand, walk and run thinks (ai.qc ai_stand, ai_walk, ai_run), so never while it fires
// (its attack frames call none of them), is in pain (its pain frames neither), or is dying.
//
// The push: a slide of the player's, a set distance (not an impulse that the ground's friction eats unevenly: a
// parried shove's 0.35x would go a fifth as far), decelerating at VR_ESHOVE_DECEL (VR_EnemyShove_PlayerFrame, every
// player frame before the player moves: client.qc PlayerPreThink).

.void() th_vrshove;          // its shove animation (monster_army, monster_enforcer, monster_shalrath); none for the others
.float vr_eshove_near;       // since when the player has been in reach (0: not)
.float vr_eshove_next;       // its next shove not before (the cooldown)
.entity vr_eshove_target;    // the player its shove is for
.vector vr_eshove_dir;       // on a player: the way a shove slides them
.float vr_eshove_speed;      // and how fast now (0: not sliding)
.vector vr_eshove_from;      // and where it started (developer 1 prints the distance)
.float vr_eshove_logged;     // its next "can't shove" line not before (developer 1)

float VR_ESHOVE_DECEL = 1200; // units/s/s: 64 units take 0.33 s
float VR_ESHOVE_HEIGHT = 48;  // the player's middle at most this far above or below the monster's

// Whether `m` can shove: alive, standing on the floor, not staggered (its pain), not sliding from a push (VR_Push).
// A vore's pain_finished is its 3 s pain-sound cooldown, not its stagger (its pain frames last 0.5 s, and the check
// never runs in them): its own ball's blast up close, or any hit of yours, kept it from shoving for 3 s while it went
// on throwing balls (archive/ROUND22.md, "The vore never shoves").
float(entity m) VR_EnemyShove_Ready =
{
    return m.health > 0 && m.movetype == MOVETYPE_STEP && (m.flags & FL_ONGROUND) && m.vr_shove == world &&
           (time >= m.pain_finished || m.classname == "monster_shalrath") && !m.charmed;
};

// How far (flat, between the middles) `m` reaches to shove: vr_enemy_shove_range, measured for a grunt's or an
// enforcer's width (16 units from its middle to its side), plus its hull width; a vore uses its visible size too.
float(entity m) VR_EnemyShove_Reach =
{
    float radius = max(fabs(m.mins_x), fabs(m.maxs_x));
    radius = max(radius, max(fabs(m.mins_y), fabs(m.maxs_y)));
    if(m.classname == "monster_shalrath")
    {
        // The walking hull is narrower than its arms and carapace. Follow the drawn size, including Size tweaks.
        vector lo = drawnbounds(m, 0);
        vector hi = drawnbounds(m, 1);
        radius = max(radius, max(max(fabs(lo_x), fabs(hi_x)), max(fabs(lo_y), fabs(hi_y))));
    }
    return cvar_hget(cvarh_vr_enemy_shove_range) + max(0, radius - 16);
};

// The player in `m`'s reach (the nearest), or world.
entity(entity m) VR_EnemyShove_Target =
{
    float reach = VR_EnemyShove_Reach(m);
    entity best = world;
    entity p = VR_Player();
    while(p)
    {
        vector to = p.origin - m.origin;
        float up = to_z;
        to_z = 0;
        float d = vlen(to);
        if(d <= reach && fabs(up) <= VR_ESHOVE_HEIGHT && p.health > 0 && p.takedamage && !(p.flags & FL_NOTARGET) &&
           visible(p))
        {
            best = p;
            reach = d;
        }
        p = VR_NextPlayer(p);
    }
    return best;
};

// In the AI's stand, walk and run thinks (self: the monster): TRUE when it starts its shove (the think is its own).
// An armed humanoid's shove (vr_armedgrunt_pose.qc VR_AGP_Shove: the Shove pose, its push at the push phase's end).
void() VR_AGP_Shove;

// Self (the monster) starts its shove: an armed grunt's or enforcer's posed, else its animation (its model's shove
// frames).
void() VR_EnemyShove_Play =
{
    if(self.vr_ag)
    {
        VR_AGP_Shove();
        return;
    }
    self.th_vrshove();
};

float() VR_EnemyShove_Check =
{
    vr_eshove_holdfire = FALSE;
    if(self.vr_ag && (self.vr_ag_wid < 0 || VR_AG_Class(self.vr_ag_wid) <= VR_AG_CLASS_MELEE) &&
       cvar_hget(cvarh_vr_agrunt_shove) < 2)
    {
        return FALSE; // (an armed grunt's fists or melee weapon: its own blows, vr_armedgrunt_pose.qc; vr_agrunt_shove 2 also the shove)
    }
    if(!self.th_vrshove || self.vr_oblivious)
    {
        return FALSE; // (oblivious until hurt: it never shoves, however near you stand)
    }
    if(self.enemy == world && VR_Stealth_MeterOn())
    {
        return FALSE; // (the stealth AI: an idle monster hasn't noticed you, however near; touching it gives you away)
    }
    if(!cvar_hget(cvarh_vr_enemy_shove) ||
       (self.classname == "monster_shalrath" && !cvar_hget(cvarh_vr_enemy_shove_vore)))
    {
        self.vr_eshove_near = 0;
        return FALSE;
    }

    entity p = VR_EnemyShove_Target(self);
    if(p == world || (self.enemy != world && self.enemy != p))
    {
        self.vr_eshove_near = 0; // (busy with another enemy: no shoving its own way through)
        return FALSE;
    }
    if(!self.vr_eshove_near)
    {
        self.vr_eshove_near = time;
    }
    if(time - self.vr_eshove_near < cvar_hget(cvarh_vr_enemy_shove_delay) || time < self.vr_eshove_next)
    {
        // A vore in reach, its shove only waiting for the delay: it holds its fire (ai_run faces you instead), else
        // its ball (90 percent a frame up close) always came first.
        vr_eshove_holdfire = ((self.classname == "monster_shalrath") && (time >= self.vr_eshove_next) &&
                              (self.enemy == p));
        return FALSE;
    }
    if(!VR_EnemyShove_Ready(self))
    {
        if(time >= self.vr_eshove_logged) // (developer 1, at most twice a second)
        {
            self.vr_eshove_logged = time + 0.5;
            dprint(sprintf("enemy shove: %s can't shove: %s (at %v, velocity %v)\n", self.classname,
                self.vr_shove != world ? "knocked away" : (time < self.pain_finished ? "staggered" :
                (!(self.flags & FL_ONGROUND) ? "off the floor" : "charmed")), self.origin, self.velocity));        }
        return FALSE;
    }
    // Facing you (within 60 degrees: the wind-up turns it the rest of the way); else it turns to you first (its AI).
    makevectors('0 1 0' * self.angles_y);
    vector toP = p.origin - self.origin;
    toP_z = 0;
    if(v_forward * normalize(toP) < 0.5)
    {
        if(self.enemy == world)
        {
            self.enemy = p;
            FoundTarget(); // (idle, you behind it: it notices you, as Quake's FindTarget would up close)
            return TRUE;
        }
        vr_eshove_holdfire = ((self.classname == "monster_shalrath") && (self.enemy == p)); // (turns, then shoves)
        return FALSE;
    }

    self.vr_eshove_next = time + cvar_hget(cvarh_vr_enemy_shove_cooldown);
    self.vr_eshove_near = 0; // (the delay counts again after it)
    self.vr_eshove_target = p;
    if(self.enemy != p)
    {
        // Idle: it has noticed you (as Quake's FindTarget would), and goes for you after the shove.
        self.enemy = p;
        FoundTarget();
        if(self.enemy != p)
        {
            return FALSE; // (charmed)
        }
    }
    dprint(sprintf("enemy shove: %s starts its shove at %.2f (from frame %g), the player %.0f units away (reach %.0f)\n",
        self.classname, time, self.frame, vlen(toP), VR_EnemyShove_Reach(self)));
    VR_EnemyShove_Play();
    return TRUE;
};

// Pushes the player `p` along `xDir` (flat) by `xDist` units: a slide, decelerating (VR_EnemyShove_PlayerFrame).
void(entity p, vector xDir, float xDist) VR_EnemyShove_Push =
{
    xDir_z = 0;
    xDir = normalize(xDir);
    if(xDist <= 0 || xDir == '0 0 0')
    {
        return;
    }
    p.vr_eshove_dir = xDir;
    // The speed whose slide, a frame's move at a time (each frametime long, the speed falling by VR_ESHOVE_DECEL), adds
    // up to the distance: v * v / (2 * a) + v * dt / 2 = d.
    float half = VR_ESHOVE_DECEL * frametime * 0.5;
    p.vr_eshove_speed = sqrt(half * half + 2 * VR_ESHOVE_DECEL * xDist) - half;
    p.vr_eshove_from = p.origin;
};

// Every player frame, before the player moves (self: the player).
void() VR_EnemyShove_PlayerFrame =
{
    if(self.vr_eshove_speed <= 0)
    {
        return;
    }
    if(self.health <= 0 || self.movetype != MOVETYPE_WALK)
    {
        self.vr_eshove_speed = 0;
        return;
    }
    float s = self.vr_eshove_speed;
    self.velocity_x = self.vr_eshove_dir_x * s;
    self.velocity_y = self.vr_eshove_dir_y * s;
    self.vr_eshove_speed = max(0, s - VR_ESHOVE_DECEL * frametime);
    if(self.vr_eshove_speed <= 0)
    {
        vector moved = self.origin - self.vr_eshove_from;
        moved_z = 0;
        dprint(sprintf("enemy shove: the player slid %.1f units\n", vlen(moved)));
    }
};

// The shove's blow (its 4th frame; self: the monster).
void() VR_EnemyShove_Hit =
{
    entity p = self.vr_eshove_target;
    self.vr_eshove_target = world;
    if(p == world || p.health <= 0 || !p.takedamage)
    {
        return;
    }

    vector to = p.origin - self.origin;
    float up = to_z;
    to_z = 0;
    // Its cone: the shared melee arc's for its size, the shove's kind (fight.qc VR_MeleeArc_ShoveAngle: 60 by default).
    float off = anglemod(vectoyaw(to) - self.angles_y);
    off = off > 180 ? 360 - off : off;
    float cone = VR_MeleeArc_ShoveAngle();
    float reach = VR_EnemyShove_Reach(self) + 16;
    self.vr_melee_blow_reach = reach;
    self.vr_melee_blow_time = time;
    float lands = vlen(to) <= reach && fabs(up) <= VR_ESHOVE_HEIGHT && off <= cone;
    if(cvar_hget(cvarh_vr_enemy_melee_arc_debug))
    {
        bprint(sprintf("meleearc: %s shove %.0f deg off (cone %.0f, %.0f units, reach %.0f): %s\n", self.classname, off,
            cone, vlen(to), reach, lands ? "lands" : "misses"));
    }
    if(!lands)
    {
        dprint(sprintf("enemy shove: %s missed (the player %.0f units away, %.0f deg off)\n", self.classname, vlen(to),
            off));
        return;
    }

    // Through the parry, as a melee monster's blow (combat.qc VR_Parry_MeleeMonster).
    float enforcer = self.classname == "monster_enforcer";
    float vore = self.classname == "monster_shalrath";
    float dmg = cvar_hget(cvarh_vr_enemy_shove_damage) *
                (enforcer ? max(0, cvar_hget(cvarh_vr_enemy_shove_enforcer_damage)) :
                (vore ? max(0, cvar_hget(cvarh_vr_enemy_shove_vore_damage)) : 1));
    float healthBefore = p.health;
    vr_parried = 0;
    self.vr_eshove_striking = TRUE;
    if(dmg > 0)
    {
        T_Damage(p, self, self, dmg);
    }
    self.vr_eshove_striking = FALSE;
    float parried = vr_parried;

    float dist = cvar_hget(cvarh_vr_enemy_shove_distance) *
                 (enforcer ? max(0, cvar_hget(cvarh_vr_enemy_shove_enforcer_distance)) :
                 (vore ? max(0, cvar_hget(cvarh_vr_enemy_shove_vore_distance)) : 1));
    if(parried)
    {
        dist = dist * (1 - min(1, max(0, cvar_hget(cvarh_vr_enemy_shove_parry_reduction))));
    }
    // Held by your hands (vr_foegrab.qc): the shove resisted by the hold (it drags the held one along with you), or, with
    // vr_foegrab_shove 1, a full push that breaks the hold.
    if(self.vr_foegrab_hold > 0)
    {
        if(cvar_hget(cvarh_vr_foegrab_shove) == 1)
        {
            self.vr_foegrab_letgo = 1;
            dprint(sprintf("enemy shove: %s breaks free of the hold (%.2f)\n", self.classname, self.vr_foegrab_hold));
        }
        else
        {
            float resisted = min(1, max(0, cvar_hget(cvarh_vr_foegrab_shove_resist))) * min(1, self.vr_foegrab_hold);
            dprint(sprintf("enemy shove: %s is held (%.2f): its push cut by %.0f percent\n", self.classname,
                self.vr_foegrab_hold, resisted * 100));
            dist = dist * (1 - resisted);
        }
    }
    sound(self, CHAN_WEAPON, "vr/shove.wav", parried ? 0.5 : 1, ATTN_NORM);
    VR_EnemyShove_Push(p, to, dist);
    if(dist > 0)
    {
        VR_Climb_KnockOff(p, sprintf("%s's shove", self.classname)); // (hanging from a hold: you let go, and slide)
    }
    if(!parried)
    {
        entity oldSelf = self;
        self = p;
        haptic(cVR_MainHand, 0.0, 0.2, 50, 0.8);
        haptic(cVR_OffHand, 0.0, 0.2, 50, 0.8);
        self = oldSelf;
    }
    dprint(sprintf("enemy shove: %s shoves the player%s: %g damage (health %g -> %g), pushed %.1f units (frame %g)\n",
        self.classname, parried == 1 ? " (parried)" : (parried == 2 ? " (parried, crossed arms)" : ""), dmg,
        healthBefore, p.health, dist, self.frame));
};
