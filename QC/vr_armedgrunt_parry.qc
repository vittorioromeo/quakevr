//
//
//
// ----------------------------------------------------------------------------
// vr_armedgrunt_parry.qc -- armed humanoids parry melee blows (vr_agrunt_parry; Combat > Armed Grunts > Parrying;
// archive/ROUND22.md, "Armed grunts parry"). An armed grunt or enforcer holding a weapon defends against a melee blow as you do:
// - It sees the blow coming (VR_AGPar_Frame, each frame its weapon thinks): your hand's weapon (or fist) closing on it
//   fast, or a monster's melee attack on it (an ogre's chainsaw, another armed grunt's swing). After a reaction time
//   (vr_agrunt_parry_react) and by a chance (vr_agrunt_parry_chance; both by skill) it raises and angles its weapon into
//   the blow's way (VR_AGPar_Pose: its pose's targets, the arms' IK reaching them as drawn). Never from behind, unaware
//   of the attacker, staggered, down, in pain, swinging itself or in a tug over its weapon.
// - The hit test is honest: only a blow that meets its weapon (the held weapon's line, as VR_AG_WeaponLine lays it, the
//   same the weapon blows and throws use) before its body is parried: your blow's swept weapon (its last pose to this
//   one: VR_Blow's points) passing within VR_AGPAR_R of it, before the point where it met the body; a monster's blow,
//   its way from its weapon (or its front, its arm's height) to the struck one's chest crossing it. A blow to the head,
//   the legs, a side the weapon doesn't cover: its full damage.
// - A parried blow: vr_agrunt_parry_damage of its damage (no zone multiplier, no beheading, no pain), the parry's ring
//   and sparks, your hand knocked back (haptics) and both pushed apart; a blow from the same attacker within
//   vr_parry_cooldown of its last parry is a quiet one (its damage cut, nothing else).
// - Stamina: each parry spends vr_agrunt_parry_cost of its vr_agrunt_parry_count; the parry that empties it knocks the
//   weapon out of its hand (VR_AG_Disarm: its clatter and grunt). It recovers vr_agrunt_parry_recover a second.
// ----------------------------------------------------------------------------

float VR_AGPAR_R = 5;            // units: your weapon's sweep this near its weapon's line meets it
float VR_AGPAR_RMON = 5;         // ... a monster's blow's way (its line to the chest's middle: its weapon held ready
                                 // beside that misses it, raised into it meets it)
float VR_AGPAR_FOV = 70;         // degrees either side of its facing: an attacker further round is behind it
float VR_AGPAR_MARK = 0.3;       // s: a parried motion's later blows on it are that parry's
float VR_AGPAR_SWING = 1.2;      // m/s: a held weapon swung at it this fast (closing on its chest) is a blow coming
vector VR_AGPAR_CHEST = '2 0 14'; // its chest (the poses' body space: the grunt's)
float VR_AGPAR_OWN_DROP = 8;     // /s: its own blow begun, a raised parry's share falls this fast (out in 0.125 s; else 3)
// ... on its own body (body space: an enforcer's fitted, VR_AM_Fit).
vector(entity g) VR_AGPar_Chest = { return VR_AM_Fit(g, VR_AGPAR_CHEST); };

float vr_agpar_n;      // full parries (the tests)
float vr_agpar_quiet;  // quiet ones
float vr_agpar_dis;    // weapons knocked away by a parry
vector vr_agpar_x;     // where the blow met its weapon
string vr_agpar_why;   // why the last blow was not parried (the tests, developer)

// Its chance and reaction by skill (easy: slow, often caught out; nightmare: quick, sure), by Difficulty Impact
// (vr_agrunt_ai_skill: these at 1, none at 0; vr_armedgrunt_ai.qc).
float() VR_AGPar_SkillChance = { return VR_AGAI_Skill(0.6, 1.15, 1.3); };
float() VR_AGPar_SkillReact = { return VR_AGAI_Skill(1.4, 0.85, 0.7); };

// An armed one holding a weapon, parrying on (VR_Guard_Hand: it parries instead of throwing its arms up, whose drawn
// guard would move its weapon where the game's line is not).
float(entity g) VR_AGPar_Guards =
{
    return g.vr_ag && g.vr_ag_prop && cvar_hget(cvarh_vr_agrunt_parry);
};

// Whether `g` can parry a blow by `by` now (else vr_agpar_why).
float(entity g, entity by) VR_AGPar_Able =
{
    vr_agpar_why = "";
    if(!VR_AGPar_Guards(g) || g.health <= 0 || g.vr_ag_tug_pl || g.vr_ag_took_at > 0)
    {
        vr_agpar_why = "no weapon in hand";
        return FALSE;
    }
    if(g.vr_knockdown || g.vr_kd_stagger || isragdoll(g) || g.vr_parry_stagger_until > time)
    {
        vr_agpar_why = "staggered or down";
        return FALSE;
    }
    if(g.pain_finished > time)
    {
        vr_agpar_why = "in pain";
        return FALSE;
    }
    if(VR_AG_Striking(g))
    {
        vr_agpar_why = "swinging itself";
        return FALSE;
    }
    if(g.vr_agg_state == 3) // (VR_AGG_RECOVERING: vr_armedgrunt_guard.qc)
    {
        vr_agpar_why = "its guard dropped (recovering)";
        return FALSE;
    }
    if(g.enemy != by && by.enemy != g)
    {
        vr_agpar_why = "unaware of it";
        return FALSE;
    }
    vector d = by.origin - g.origin;
    d_z = 0;
    if(vlen(d) > 1)
    {
        makevectors([0, g.angles_y, 0]);
        if(normalize(d) * v_forward < cos(VR_AGPAR_FOV * 0.017453292))
        {
            vr_agpar_why = "from behind";
            return FALSE;
        }
    }
    return TRUE;
};

// The sweep from the line a0..a1 (its last pose) to b0..b1 (now) meets its weapon line wa..wb within `r`: the sweep's
// share then (0 .. 1, vr_agpar_x where), -1 never.
float(vector a0, vector a1, vector b0, vector b1, vector wa, vector wb, float r) VR_AGPar_SweepMeets =
{
    float k;
    for(k = 0; k <= 4; k++)
    {
        float t = k * 0.25;
        vector p0 = a0 + (b0 - a0) * t;
        vector p1 = a1 + (b1 - a1) * t;
        if(VR_AG_SegDist(p0, p1, wa, wb) <= r)
        {
            // (Where: its weapon's point nearest the sweep's line's middle.)
            vector w = wb - wa;
            vector m = (p0 + p1) * 0.5;
            float f = (w * w) > 0.01 ? min(1, max(0, ((m - wa) * w) / (w * w))) : 0;
            vr_agpar_x = wa + w * f;
            return t;
        }
    }
    return -1;
};

// ... against each weapon `g` holds (two held: either).
float(entity g, vector a0, vector a1, vector b0, vector b1, float r) VR_AGPar_SweepHeld =
{
    float t = -1;
    if(g.vr_ag_prop)
    {
        VR_AG_WeaponLine(g.vr_ag_prop);
        t = VR_AGPar_SweepMeets(a0, a1, b0, b1, vr_ag_wa, vr_ag_wb, r);
    }
    if(g.vr_ag_prop2)
    {
        VR_AG_WeaponLine(g.vr_ag_prop2);
        float t2 = VR_AGPar_SweepMeets(a0, a1, b0, b1, vr_ag_wa, vr_ag_wb, r);
        if(t2 >= 0 && (t < 0 || t2 < t))
        {
            t = t2;
        }
    }
    return t;
};

// The sweep's share when it passed nearest `c` (where the blow met the body).
float(vector a0, vector a1, vector b0, vector b1, vector c) VR_AGPar_SweepAt =
{
    float best = 0;
    float bestD = 100000;
    float k;
    for(k = 0; k <= 4; k++)
    {
        float t = k * 0.25;
        float d = VR_AG_SegDist(a0 + (b0 - a0) * t, a1 + (b1 - a1) * t, c, c);
        if(d < bestD)
        {
            bestD = d;
            best = t;
        }
    }
    return best;
};

// Player `pl`'s hand `h`'s weapon this frame (its blow's points: the last pose and now) meets `g`'s weapon (-1 not; its
// share of the sweep). `bodyAt` the point where it met the body ('0 0 0': none): the weapon met after it is no parry.
float(entity g, entity pl, float h, vector bodyAt) VR_AGPar_PlayerMeets =
{
    entity was = self;
    self = pl;
    entity b = VR_Blow(h);
    self = was;
    float n = b.mh_n;
    if(n < 1)
    {
        return -1;
    }
    vector a0 = b.mh_pp[0];
    vector a1 = b.mh_pp[n - 1];
    vector b0 = b.mh_cp[0];
    vector b1 = b.mh_cp[n - 1];
    float t = VR_AGPar_SweepHeld(g, a0, a1, b0, b1, VR_AGPAR_R);
    if(t < 0 || bodyAt == '0 0 0')
    {
        return t;
    }
    float tb = VR_AGPar_SweepAt(a0, a1, b0, b1, bodyAt);
    if(t > tb + 0.25)
    {
        vr_agpar_why = "its body met first";
        return -1;
    }
    return t;
};

// A monster `m`'s blow on `g`: its way from its weapon (an armed one's held weapon's far end; else its front at its
// arm's height) to `g`'s chest meets `g`'s weapon.
float(entity g, entity m) VR_AGPar_MonsterMeets =
{
    VR_AGP_Body(g);
    vector chest = g.origin + VR_AGP_ToWorld(VR_AGPar_Chest(g));
    vector from;
    vector to = chest - m.origin;
    to_z = 0;
    to = vlen(to) > 1 ? normalize(to) : '1 0 0';
    if(m.vr_ag && m.vr_ag_prop)
    {
        VR_AG_WeaponLine(m.vr_ag_prop);
        from = vr_ag_wb;
        // (Its own weapon's line too: blade on blade.)
        vector wa = vr_ag_wa;
        vector wb = vr_ag_wb;
        if(VR_AGPar_SweepHeld(g, wa, wb, wa, wb, VR_AGPAR_R) >= 0)
        {
            return 1;
        }
    }
    else
    {
        from = m.origin + to * max(8, m.maxs_x) + '0 0 1' * (m.mins_z + (m.maxs_z - m.mins_z) * 0.6);
    }
    return VR_AGPar_SweepHeld(g, from, chest, from, chest, VR_AGPAR_RMON) >= 0;
};

// `g` parries `by`'s blow (`h` its hand, -1 a monster's), met at vr_agpar_x: the ring, sparks, both pushed apart, its
// stamina spent (the last knocks its weapon away). The blow's damage `damage` cut (vr_agpar_now set).
float(entity g, entity by, float h, float damage) VR_AGPar_Parried =
{
    vr_agpar_now = TRUE;
    vector away = by.origin - g.origin; // (from it to the attacker)
    away_z = 0;
    away = vlen(away) > 1 ? normalize(away) : '1 0 0';
    float kept = min(1, max(0, cvar_hget(cvarh_vr_agrunt_parry_damage)));
    float quiet = g.vr_agpar_by == by && time - g.vr_agpar_last < max(0, cvar_hget(cvarh_vr_parry_cooldown));
    g.vr_agpar_by = by;
    g.vr_agpar_last = time;
    g.vr_agpar_hand = h + 1;
    if(by.flags & FL_CLIENT)
    {
        VR_AG_DisarmTry(g, by, VR_AG_TRY_PARRIED); // (your try at its weapon: it turns on you)
        // (Its weapon's later blows this motion are this parry's; its hand's knock on the weapon too: VR_AG_StrikeFrame.)
        if(h == cVR_OffHand) { by.vr_ag_knock_off = time; } else { by.vr_ag_knock_at = time; }
    }
    if(quiet)
    {
        vr_agpar_quiet = vr_agpar_quiet + 1;
        VR_AG_Log(sprintf("parry: %s's blow again (cooldown): %g of %g", by.classname, damage * kept, damage));
        return damage * kept;
    }
    vr_agpar_n = vr_agpar_n + 1;
    sound(g, CHAN_AUTO, "vr/parry.wav", 1, ATTN_NORM);
    VR_SoundVaried(g, CHAN_AUTO, "player/axhit2.wav", 0.35, ATTN_NORM);
    particle2(vr_agpar_x + away * 2, (away + '0 0 0.5') * 80, QVR_PARTICLE_PRESET_SPARKS, 24);
    if((by.flags & FL_CLIENT) && h >= 0)
    {
        entity was = self;
        self = by;
        haptic(h, 0.0, 0.3, 90, 1.0);
        handimpact(h, 5, away);
        if(VRGet2HAiming(self))
        {
            haptic(VRGetOtherHand(h), 0.0, 0.25, 90, 0.8);
            handimpact(VRGetOtherHand(h), 3, away);
        }
        self = was;
        VR_Push(by, away, 160 * cvar_hget(cvarh_vr_parry_push_player), 30 * cvar_hget(cvarh_vr_parry_push_player));
    }
    else
    {
        VR_Push(by, away, 260 * cvar_hget(cvarh_vr_parry_push_enemy), 80 * cvar_hget(cvarh_vr_parry_push_enemy));
    }
    VR_Push(g, away * -1, 140, 30);
    // Its stamina: what it spent recovers over time; the parry that empties it costs it its weapon.
    float count = max(0.1, cvar_hget(cvarh_vr_agrunt_parry_count));
    float load = max(0, g.vr_agpar_load - (time - g.vr_agpar_load_at) * max(0, cvar_hget(cvarh_vr_agrunt_parry_recover)));
    load = load + max(0, cvar_hget(cvarh_vr_agrunt_parry_cost));
    g.vr_agpar_load_at = time;
    g.vr_agpar_load = load;
    VR_AG_Log(sprintf("parry: %s's blow on its weapon at %v: %g of %g damage, stamina spent %.2f of %g", by.classname,
        vr_agpar_x, damage * kept, damage, load, count));
    // (Within half a parry of empty: two parries in a row, at the defaults, are those within about 1.4 s.)
    if(load >= count - 0.5 * max(0, cvar_hget(cvarh_vr_agrunt_parry_cost)) - 0.001)
    {
        g.vr_agpar_load = 0;
        vr_agpar_dis = vr_agpar_dis + 1;
        if(g.vr_ag_prop2 && !g.vr_ag_tug_pl && vlen(vr_agpar_x - g.vr_ag_prop2.origin) < vlen(vr_agpar_x - g.vr_ag_prop.origin))
        {
            VR_AG_Swap(g); // (the weapon that took the blow)
        }
        VR_AG_DisarmBy(g, by, away * -1, 140, "parried until its strength gave out");
        if(vr_dv_on)
        {
            VR_DV_Mark(g, vr_agpar_x, VR_DV_DISARM, "parried: its strength gave out");
        }
    }
    else if(vr_dv_on)
    {
        VR_DV_Mark(g.vr_ag_prop, vr_agpar_x, VR_DV_PARRY, sprintf("parry: stamina %.2f of %g", load, count));
    }
    return damage * kept;
};

// ----------------------------------------------------------------------------
// A deliberate strike on its weapon or its hand (archive/ROUND23.md, "Armed humanoid disarming, part 2")
// ----------------------------------------------------------------------------
// His words (2026-10-30): a well-aimed blow or throw on its weapon or hand should disarm it, not be parried or hurt it,
// in slow motion too. One decision, VR_AG_BlowOnWeapon, for a blow that met its weapon before its body (VR_AGPar_Blow,
// the melee's damage) and one that met only its weapon (VR_AG_StrikeFrame, its weapon's think):
// - not a deliberate strike (VR_AG_StrikeSpeed 0: an open hand, a one-frame jolt, under vr_agrunt_disarm_swing): the
//   parry's own rule, as before;
// - deliberate, its parry not raised for it (it can't parry, it was caught out, its parry not up yet or its pose under
//   vr_agrunt_strike_raised): knocked out of its hand along the blow;
// - deliberate into a raised parry: a roll, vr_agrunt_strike_beat x vr_agrunt_strike_precise_mult (met within
//   vr_agrunt_strike_precise of its grip or on its hand) x min(2, speed / vr_agrunt_disarm_swing): won, disarmed; lost,
//   the parry (its stamina as before).
// The test is swept: the blow's points (its last pose to now; a held gun's whole line) sampled every 2.5 units of their
// way, a carried prop's middle swept with them and widened by its size, against its weapon's line and its hand and
// forearm (VR_AGS_HandLine). Speeds are real time (VR_AG_StrikeSpeed), so slow motion strikes as fast as you swing.

float VR_AG_STRIKE_R = 5;          // units: the sweep this near the weapon's line or the hand's meets it (VR_AGPAR_R)
float VR_AG_STRIKE_PARRY = 1;      // VR_AG_BlowOnWeapon: its parry took it
float VR_AG_STRIKE_DISARM = 2;     // ... knocked out of its hand (-1: no deliberate strike on it, the parry's own rule)
float VR_AG_STRIKE_BLADE = 3;      // ... met its blade away from its hand: stopped there (VR_AG_BladeContact)
vector vr_ag_sw_a0;                // VR_AG_StrikeMeets' sweep: the blow's line at its last pose (first point, last),
vector vr_ag_sw_a1;
vector vr_ag_sw_b0;                // ... and now
vector vr_ag_sw_b1;
float vr_ag_strike_part;           // where it met: 1 the weapon, 2 the hand or forearm
float vr_ag_strike_near;           // ... the sweep's distance there from the grip or the hand line (units)
vector vr_ag_strike_x;             // ... the weapon's point nearest it
float vr_ag_strike_dis;            // strikes and throws that disarmed (the tests)
float vr_ag_strike_where;          // ... the last one's part (1 its weapon, 2 its hand or forearm)
string vr_ag_strike_why;           // the last strike's decision (the tests, vr_agrunt_debug)
float vr_agbc_n;                   // blade contacts (VR_AG_BladeContact; the tests)
float vr_agbc_sparks;              // ... that sent sparks
float vr_agbc_kicks;               // ... that staggered it and knocked its weapon arm (hitreact)
string vr_agbc_why;                // the last one's account (the tests, vr_agrunt_debug)

entity vr_ag_strike_g; // VR_AG_StrikeMeets's: the one struck
entity vr_ag_strike_p; // ... its weapon

// The gap between the segment a..b, widened by `r` (`extra` of it a carried prop's size), and the weapon or the hand
// holding it as drawn (vr_ag_strike_g's vr_ag_strike_p: their hulls grown by vr_agrunt_vol_strike, VR_AGS_HullGap); sets
// vr_ag_strike_part and _near (vr_ag_strike_x: along the weapon's line, vr_ag_wa..wb).
float(vector a, vector b, float r, float extra) VR_AG_StrikeGap =
{
    float grow = cvar_hget(cvarh_vr_agrunt_vol_strike);
    float dw = max(0, VR_AGS_HullGap(vr_ag_strike_g, vr_ag_strike_p, 1, a, b, grow));
    float dh = max(0, VR_AGS_HullGap(vr_ag_strike_g, vr_ag_strike_p, 2, a, b, grow));
    vr_ag_strike_part = dh < dw ? 2 : 1;
    vr_ag_strike_near = max(0, dh - extra);
    vector w = vr_ag_wb - vr_ag_wa;
    vector m = (a + b) * 0.5;
    float f = (w * w) > 0.01 ? min(1, max(0, ((m - vr_ag_wa) * w) / (w * w))) : 0;
    vr_ag_strike_x = vr_ag_wa + w * f;
    return min(dw, dh) - r;
};

vector vr_ag_bx_lo; // VR_AG_StrikeBroad's box of the sweep's points
vector vr_ag_bx_hi;
float vr_ag_bx_n;   // vr_agrunt_strike_broad 2's counts: sweeps, skipped by the box, disagreements
float vr_ag_bx_skip;
float vr_ag_bx_bad;

void(vector v) VR_AG_BoxAdd =
{
    vr_ag_bx_lo = [min(vr_ag_bx_lo_x, v_x), min(vr_ag_bx_lo_y, v_y), min(vr_ag_bx_lo_z, v_z)];
    vr_ag_bx_hi = [max(vr_ag_bx_hi_x, v_x), max(vr_ag_bx_hi_y, v_y), max(vr_ag_bx_hi_z, v_z)];
};

// VR_AG_StrikeMeets' broad test (ragperf2, archive/ROUND25.md): TRUE when the box of every point its sweep and its muzzle line
// test (the swept lines' ends `a0`..`b1`, the hand `hp`, the muzzle `mz`, a carried prop's middle `c0`..`c1`) is
// farther than the strike's reach (`r`, a carried prop's size `cr` with it) from both its weapon's and its hand's hulls
// (disarmhull 30 / 32 / 31: no path in the box nearer): none of those tests can meet, the same verdict as sweeping.
// A volume without a hull (the old lines) is swept as before.
float(entity g, entity p, vector a0, vector a1, vector b0, vector b1, vector hp, vector mz, vector c0, vector c1, float r, float cr) VR_AG_StrikeBroad =
{
    vr_ag_bx_lo = a0;
    vr_ag_bx_hi = a0;
    VR_AG_BoxAdd(a1);
    VR_AG_BoxAdd(b0);
    VR_AG_BoxAdd(b1);
    VR_AG_BoxAdd(hp);
    VR_AG_BoxAdd(mz);
    if(cr > 0)
    {
        VR_AG_BoxAdd(c0);
        VR_AG_BoxAdd(c1);
    }
    float grow = cvar_hget(cvarh_vr_agrunt_vol_strike);
    float clear = r + cr + 0.01; // (a hundredth of a unit over: the two distance queries' rounding)
    vector v = disarmhull(p, 30, vr_ag_bx_lo, vr_ag_bx_hi, grow);
    if(!v_z || v_x <= clear)
    {
        return FALSE;
    }
    v = disarmhull(g, p.vr_ag_left ? 32 : 31, vr_ag_bx_lo, vr_ag_bx_hi, grow);
    return v_z && v_x > clear;
};

// `pl`'s hand `h`'s blow this frame (or the hand and its gun's muzzle now) meets `g`'s held weapon `p` or the hand
// holding it: the sweep's share then (0 .. 1), -1 never.
float(entity g, entity p, entity pl, float h) VR_AG_StrikeMeets =
{
    VR_AG_WeaponLine(p);
    VR_AGS_HandLine(g, p);
    vr_ag_strike_g = g;
    vr_ag_strike_p = p;
    entity was = self;
    self = pl;
    entity b = VR_Blow(h);
    self = was;
    vector hp = VRGetEntHandPos(pl, h);
    float n = b.mh_n;
    if(n >= 1 && b.mh_thing != VR_MTHING_NONE && fabs(time - b.mh_time) <= 0.2)
    {
        vr_ag_sw_a0 = b.mh_pp[0];
        vr_ag_sw_a1 = b.mh_pp[n - 1];
        vr_ag_sw_b0 = b.mh_cp[0];
        vr_ag_sw_b1 = b.mh_cp[n - 1];
    }
    else
    {
        vr_ag_sw_a0 = hp;
        vr_ag_sw_a1 = hp;
        vr_ag_sw_b0 = hp;
        vr_ag_sw_b1 = hp;
    }
    // A carried prop (a crate, a gib): its middle swept with the hand, as wide as it is.
    entity c = VR_Hand_Thing(pl, h);
    float cr = 0;
    vector c0 = '0 0 0';
    vector c1 = '0 0 0';
    if(c && !isragdoll(c) && c.size != '0 0 0')
    {
        cr = min(16, max(2, (c.size_x + c.size_y + c.size_z) / 6));
        c1 = (c.absmin + c.absmax) * 0.5;
        c0 = c1 - (vr_ag_sw_b0 - vr_ag_sw_a0);
    }
    // (The hand to its gun's muzzle now: tested last.)
    vector mz = VR_HAND_FIELD(pl, h, muzzlepos, offmuzzlepos);
    if(VRIsHandEmpty(pl, h) || vlen(mz - hp) > 48)
    {
        mz = hp;
    }
    float broad = cvar_hget(cvarh_vr_agrunt_strike_broad);
    float clear = FALSE;
    if(broad)
    {
        clear = VR_AG_StrikeBroad(g, p, vr_ag_sw_a0, vr_ag_sw_a1, vr_ag_sw_b0, vr_ag_sw_b1, hp, mz, c0, c1, VR_AG_STRIKE_R, cr);
        if(clear && broad != 2)
        {
            return -1;
        }
    }
    float way = max(vlen(vr_ag_sw_b0 - vr_ag_sw_a0), vlen(vr_ag_sw_b1 - vr_ag_sw_a1));
    float steps = min(16, max(4, ceil(way / 2.5)));
    float met = -1;
    float i;
    for(i = 0; i <= steps; i++)
    {
        float t = i / steps;
        vector p0 = vr_ag_sw_a0 + (vr_ag_sw_b0 - vr_ag_sw_a0) * t;
        vector p1 = vr_ag_sw_a1 + (vr_ag_sw_b1 - vr_ag_sw_a1) * t;
        float gap = VR_AG_StrikeGap(p0, p1, VR_AG_STRIKE_R, 0);
        if(gap > 0 && cr > 0)
        {
            vector cc = c0 + (c1 - c0) * t;
            gap = VR_AG_StrikeGap(cc, cc, VR_AG_STRIKE_R + cr, cr);
        }
        if(gap <= 0)
        {
            met = t;
            break;
        }
    }
    if(met < 0 && VR_AG_StrikeGap(hp, mz, VR_AG_STRIKE_R, 0) <= 0)
    {
        met = 1;
    }
    if(broad == 2) // (the check: both, every disagreement printed)
    {
        vr_ag_bx_n++;
        vr_ag_bx_skip += clear ? 1 : 0;
        if(clear && met >= 0)
        {
            vr_ag_bx_bad++;
            dprint(sprintf("vr_agrunt_strike_broad: DISAGREES: the box clear, the sweep met at %g (%s)\n", met, g.classname));
        }
        if((vr_ag_bx_n & 255) == 0)
        {
            dprint(sprintf("vr_agrunt_strike_broad: %g sweeps, %g skipped by the box, %g disagreements\n", vr_ag_bx_n, vr_ag_bx_skip, vr_ag_bx_bad));
        }
    }
    return met;
};

// `g`'s held weapon `p`'s hand line's distance from `at` (a body blow's point: test 79).
float(entity g, entity p, vector at) VR_AG_HandLineDist =
{
    VR_AGS_HandLine(g, p);
    return VR_AG_SegDist(at, at, vr_ags_ha, vr_ags_hb);
};

// A body blow's point `at` (VR_AG_Hit) against `g`'s held weapon `p` and the hand holding it as drawn: the gap to the
// nearer of their hulls (VR_AGS_HullGap; 0 or less: on them).
float(entity g, entity p, vector at) VR_AG_BlowGap =
{
    return min(VR_AGS_HullGap(g, p, 1, at, at, 0), VR_AGS_HullGap(g, p, 2, at, at, 0));
};

// ----------------------------------------------------------------------------
// Blade on blade (archive/ROUND23.md, "Blade on blade"). His words (2026-10-31): a sword grunt's blade "doesn't react to any
// player attack ... There should at least be a parry or sparks + sound effects (and the enemy should not take damage).
// Perhaps if the blow is strong enough, the enemy should get briefly staggered and the arm holding the sword should
// react to the impact." A blow (a fist or anything held, vr_agrunt_blade_least or faster) met a melee weapon's line
// further than vr_agrunt_blade_hand_zone from its hand and forearm: into its raised parry, a deliberate strike is that
// parry (no roll: the hand's disarm rules are for the hand); aware and facing you, a lesser blow the parry's own rule;
// else a blade contact: sparks (metal on metal) and the clang (the impact table's metal rows), your hand knocked back and
// its haptics, the blow stopped there (no damage, that motion's later blows on it too); vr_agrunt_blade_stagger_speed
// or faster, it staggers (vr_parry_stagger's pain pose, no ragdoll) and its weapon arm is knocked along the blow
// (hitreact on its hand, part 2: the arm).
// ----------------------------------------------------------------------------

// Whether `pl`'s hand `h`'s motion met `g`'s blade lately (VR_AGPAR_MARK): its later blows on it stop there.
float(entity g, entity pl, float h) VR_AG_BladeMarked =
{
    return g.vr_agbc_by == pl && g.vr_agbc_mark_x == h + 1 && time - g.vr_agbc_mark_y < VR_AGPAR_MARK;
};

// `pl`'s hand `h`'s blow (its swing `swing` m/s) stopped on `g`'s weapon `p` at `x`, `off` units from its hand.
void(entity g, entity p, entity pl, float h, vector x, float swing, float off) VR_AG_BladeContact =
{
    VR_AG_DisarmTry(g, pl, VR_AG_TRY_HELD); // (a blow on its weapon: it turns on you; before its stagger below)
    g.vr_agbc_by = pl;
    g.vr_agbc_mark = [h + 1, time, 0];
    if(h == cVR_MainHand) { pl.vr_ag_knock_at = time; } else { pl.vr_ag_knock_off = time; }
    vr_agbc_n = vr_agbc_n + 1;
    vector hv = VRGetEntHandVelU(pl, h);
    vector way = vlen(hv) > 1 ? normalize(hv) : normalize(x - pl.origin);
    entity was = self;
    self = pl;
    entity b = VR_Blow(h);
    float thing = b.mh_thing;
    float k = min(2, max(0.25, swing / 6)); // (the blow's strength: 1 at 6 m/s)
    float fx = max(0, cvar_hget(cvarh_vr_agrunt_blade_fx));
    if(fx > 0)
    {
        // What met what: the weapon clash's table (vr_ownclash.qc VR_Clash_Row: blade on blade sparks, the clang and a
        // tink; a gun on its blade fewer sparks and the clank; a hand the clank at half), sparks off both.
        if(VR_Clash_Fx(p, VR_Clash_MatOf(thing), VR_Clash_MatOfWid(p.weapon), x, way * -1 + '0 0 0.5', 60 * k * fx,
                       (0.45 + 0.35 * k) * fx, 1) > 0)
        {
            vr_agbc_sparks = vr_agbc_sparks + 1;
        }
    }
    // Your weapon stopped there: your hand knocked back along the blow (the parry's knock), its haptics.
    haptic(h, 0.0, 0.25, 90, min(1, 0.4 + 0.4 * k));
    handimpact(h, 5 * min(1.5, k), way * -1);
    if(VRGet2HAiming(self))
    {
        haptic(VRGetOtherHand(h), 0.0, 0.2, 90, min(1, 0.3 + 0.3 * k));
        handimpact(VRGetOtherHand(h), 3 * min(1.5, k), way * -1);
    }
    self = was;
    // A strong blow: it staggers, its weapon arm knocked along the blow.
    float need = cvar_hget(cvarh_vr_agrunt_blade_stagger_speed);
    string st = "";
    if(need > 0 && swing >= need)
    {
        float share = min(1, max(0, cvar_hget(cvarh_vr_agrunt_blade_arm)) * swing / 10);
        if(share > 0 && cvar_hget(cvarh_vr_hit_react))
        {
            VR_AGS_HandLine(g, p);
            hitreact(g, vr_ags_ha, way, 2, min(255, floor(swing * 10)), share);
            vr_agbc_kicks = vr_agbc_kicks + 1;
        }
        vr_parry_noragdoll = TRUE; // (a flinch on its feet, its weapon in hand)
        VR_Parry_InterruptFor(g, pl, min(3, max(0.05, cvar_hget(cvarh_vr_agrunt_blade_stagger_time))));
        vr_parry_noragdoll = FALSE;
        st = sprintf(", staggered (its arm knocked, %.2f)", share);
    }
    vr_agbc_why =sprintf("; blade contact: a %.1f m/s blow %.1f units off its hand%s", swing, off, st);
    VR_AG_Log(sprintf("blade: %s", vr_agbc_why));
    if(vr_dv_on)
    {
        VR_DV_Mark(p, x, VR_DV_PARRY, sprintf("blade %.1f m/s", swing));
    }
};

// `pl`'s hand `h`'s blow met `g`'s melee weapon `p` at `x`, `off` units from its hand (VR_AG_BlowOnWeapon): its
// decision (see above): VR_AG_STRIKE_PARRY, VR_AG_STRIKE_BLADE, or -1 (no contact; the parry's own rule).
float(entity g, entity p, entity pl, float h, vector x, float off) VR_AG_BladeMet =
{
    if(!VR_AG_HandStrikes(pl, h))
    {
        return -1; // (an open hand on its blade: a reach)
    }
    float swing = VR_AG_SwingSpeed(pl, h);
    if(swing < cvar_hget(cvarh_vr_agrunt_blade_least))
    {
        return -1;
    }
    VR_AG_WeaponLine(p);
    float sp = VR_AG_StrikeSpeed(g, p, pl, h, 1);
    if(cvar_hget(cvarh_vr_agrunt_parry) && VR_AGPar_Able(g, pl))
    {
        float raised = (g.vr_agpar_ready > 0 && time >= g.vr_agpar_ready &&
                        g.vr_agpar_w >= cvar_hget(cvarh_vr_agrunt_strike_raised));
        if(sp > 0 && raised)
        {
            vr_ag_strike_why = sprintf("a %.1f m/s strike on its blade, %.1f units off its hand, into its raised parry", sp,
                off);
            VR_AG_Log(sprintf("strike: parried (%s)", vr_ag_strike_why));
            vr_agpar_x = x;
            return VR_AG_STRIKE_PARRY;
        }
        if(sp <= 0 && swing >= VR_Melee_MinSpeed())
        {
            return -1; // (a blow, no deliberate strike: the parry's own rule, VR_AGPar_HandParries)
        }
    }
    VR_AG_BladeContact(g, p, pl, h, x, swing, off);
    return VR_AG_STRIKE_BLADE;
};

// The decision (see above) for `pl`'s hand `h`'s blow on armed `g` this frame; `bodyAt` where it met its body ('0 0 0':
// not yet). VR_AG_STRIKE_DISARM (done: VR_AG_Disarm), VR_AG_STRIKE_PARRY (the caller parries it, vr_agpar_x set), -1 no
// deliberate strike met its weapon or hand before its body (the parry's own rule).
float(entity g, entity pl, float h, vector bodyAt) VR_AG_BlowOnWeapon =
{
    vr_ag_strike_why = "";
    vr_agbc_why = "";
    if(!cvar_hget(cvarh_vr_agrunt_disarm) || !g.vr_ag_prop || g.vr_ag_tug_pl ||
       g.health <= 0 || !(pl.flags & FL_CLIENT) || VR_AG_Still(g))
    {
        if(cvar_hget(cvarh_vr_agrunt_debug) >= 3) // (every frame: the gates' trace, vr_agrunt_debug 3)
        {
            VR_AG_Log(sprintf("strike: none (hand %g): disarm %g, armed %g, tug %g, health %g, still %g",
                h, cvar_hget(cvarh_vr_agrunt_disarm), g.vr_ag_prop != world,
                g.vr_ag_tug_pl != world, g.health, VR_AG_Still(g)));
        }
        return -1;
    }
    if(VR_AG_SwingSpeed(pl, h) < min(cvar_hget(cvarh_vr_agrunt_disarm_swing), VR_AG_DOWN_SWING))
    {
        if(cvar_hget(cvarh_vr_agrunt_debug) >= 3)
        {
            VR_AG_Log(sprintf("strike: none (hand %g): its swing %.1f m/s, under %g", h, VR_AG_SwingSpeed(pl, h),
                min(cvar_hget(cvarh_vr_agrunt_disarm_swing), VR_AG_DOWN_SWING)));
        }
        return -1; // (too slow for any strike: VR_AG_StrikeSpeed's least need; the swept test spared)
    }
    // Which of its weapons (two held: either) it met first.
    entity p = world;
    float t = -1;
    float near = 0;
    float part = 0;
    vector x = '0 0 0';
    entity q = g.vr_ag_prop;
    float k;
    for(k = 0; k < 2; k++)
    {
        if(q)
        {
            float tq = VR_AG_StrikeMeets(g, q, pl, h);
            if(tq >= 0 && (t < 0 || tq < t))
            {
                t = tq;
                p = q;
                near = vr_ag_strike_near;
                part = vr_ag_strike_part;
                x = vr_ag_strike_x;
            }
        }
        q = g.vr_ag_prop2;
    }
    if(t < 0)
    {
        if(cvar_hget(cvarh_vr_agrunt_debug) >= 3)
        {
            VR_AG_Log(sprintf("strike: none (hand %g): its sweep missed its weapon and hand (gap %.1f)", h,
                VR_AG_StrikeGap(vr_ag_sw_b0, vr_ag_sw_b1, VR_AG_STRIKE_R, 0)));
        }
        return -1;
    }
    if(bodyAt != '0 0 0' && t > VR_AGPar_SweepAt(vr_ag_sw_a0, vr_ag_sw_a1, vr_ag_sw_b0, vr_ag_sw_b1, bodyAt) + 0.25)
    {
        vr_ag_strike_why = "its body met first";
        VR_AG_Log(sprintf("strike: none (hand %g): its body met first (weapon at %.2f of the sweep, body at %.2f)", h, t,
            VR_AGPar_SweepAt(vr_ag_sw_a0, vr_ag_sw_a1, vr_ag_sw_b0, vr_ag_sw_b1, bodyAt)));
        return -1;
    }
    // A melee weapon's blade met away from its hand: blade on blade (VR_AG_BladeMet), never a disarm.
    if(part == 1 && VR_AG_Class(p.weapon) == VR_AG_CLASS_MELEE)
    {
        VR_AGS_HandLine(g, p);
        float off = VR_AG_SegDist(x, x, vr_ags_ha, vr_ags_hb);
        if(off > cvar_hget(cvarh_vr_agrunt_blade_hand_zone))
        {
            return VR_AG_BladeMet(g, p, pl, h, x, off);
        }
    }
    VR_AG_WeaponLine(p);
    float sp = VR_AG_StrikeSpeed(g, p, pl, h, 1);
    if(sp <= 0)
    {
        VR_AG_Log(sprintf("strike: none (hand %g): not a deliberate strike (swing %.1f m/s)", h, VR_AG_SwingSpeed(pl, h)));
        return -1; // (no deliberate strike: an open hand, a jolt, too slow)
    }
    string where =sprintf("%s, %.1f units from its grip or hand", part == 2 ? "its gun hand" : "its weapon", near);
    float able = VR_AGPar_Able(g, pl);
    float raised = able && cvar_hget(cvarh_vr_agrunt_parry) && g.vr_agpar_ready > 0 && time >= g.vr_agpar_ready &&
                   g.vr_agpar_w >= cvar_hget(cvarh_vr_agrunt_strike_raised);
    string why;
    if(!raised)
    {
        if(!able)
        {
            why = vr_agpar_why;
        }
        else if(g.vr_agpar_ready <= 0)
        {
            why = "its parry caught out";
        }
        else if(time < g.vr_agpar_ready)
        {
            why = "its parry not up yet";
        }
        else
        {
            why = sprintf("its parry only %.2f up", g.vr_agpar_w);
        }
    }
    else
    {
        float need = max(0.01, cvar_hget(cvarh_vr_agrunt_disarm_swing));
        float precise = near <= cvar_hget(cvarh_vr_agrunt_strike_precise);
        float chance = max(0, cvar_hget(cvarh_vr_agrunt_strike_beat)) *
                       (precise ? max(0, cvar_hget(cvarh_vr_agrunt_strike_precise_mult)) : 1) * min(2, sp / need);
        float roll = random();
        if(roll >= chance)
        {
            vr_ag_strike_why = sprintf("a %.1f m/s strike on %s into its raised parry: chance %.2f, rolled %.2f", sp,
                where, chance, roll);
            VR_AG_Log(sprintf("strike: parried (%s)", vr_ag_strike_why));
            vr_agpar_x = x;
            return VR_AG_STRIKE_PARRY;
        }
        why = sprintf("beat its raised parry: chance %.2f, rolled %.2f", chance, roll);
    }
    VR_AG_StrikeKnock(pl, h);
    if(p == g.vr_ag_prop2)
    {
        VR_AG_Swap(g); // (the weapon it struck)
    }
    vr_ag_strike_dis = vr_ag_strike_dis + 1;
    vr_ag_strike_where = part;
    vr_ag_strike_why = sprintf("a %.1f m/s strike on %s: %s", sp, where, why);
    VR_AG_Log(sprintf("strike: disarmed (%s)", vr_ag_strike_why));
    if(vr_dv_on)
    {
        VR_DV_Mark(g.vr_ag_prop, x, VR_DV_DISARM, sprintf("strike %.1f m/s on %s", sp, where));
    }
    VR_AG_DisarmBy(g, pl, VRGetEntHandVelU(pl, h), 100 + sp * 15, vr_ag_strike_why);
    return VR_AG_STRIKE_DISARM;
};

// VR_AG_Hit: a thrown thing (a weapon, a prop, a gib) that touched `g`'s body: its way in (its flight, or towards its body
// if it has bounced off already), one frame back plus its size, met its weapon or hand first; then the momentum rule
// (vr_agrunt_disarm_throw). TRUE: knocked out of its hand. (One that never touches its body: VR_AG_WeaponStruck's.)
float(entity g, entity e, entity by) VR_AG_ThrowOnWeapon =
{
    if(!g.vr_ag_prop || VR_AG_Still(g) || time - e.vr_ag_knock_at <= 0.5 ||
       (e.flags & (FL_CLIENT | FL_MONSTER)) || !(e.classname == "thrown_weapon" || e.vr_gib || (e.flags & FL_FORCEGRABBABLE)))
    {
        return FALSE;
    }
    float spd = vlen(e.velocity);
    if(spd < 100)
    {
        VR_AG_Log(sprintf("strike: a thrown %s too slow (%.0f)", e.classname, spd));
        return FALSE;
    }
    vector c = (e.absmin + e.absmax) * 0.5;
    vector mid = (g.absmin + g.absmax) * 0.5;
    vector dir = normalize(e.velocity);
    if(dir * (mid - c) <= 0)
    {
        dir = normalize(mid - c); // (bounced off it already: its way in was towards it)
    }
    float reach = VR_AG_STRIKE_R + min(12, max(4, max(e.maxs_x, e.maxs_z)));
    vector a = c - dir * (spd * frametime + reach);
    vector b = c + dir * 2;
    entity hit = world;
    float part = 0;
    entity q = g.vr_ag_prop;
    float k;
    for(k = 0; k < 2 && !hit; k++)
    {
        if(q)
        {
            VR_AG_WeaponLine(q);
            VR_AGS_HandLine(g, q);
            vr_ag_strike_g = g; // (StrikeGap's hulls: this one's, not the last strike's)
            vr_ag_strike_p = q;
            if(VR_AG_StrikeGap(a, b, reach, 0) <= 0)
            {
                hit = q;
                part = vr_ag_strike_part;
            }
        }
        q = g.vr_ag_prop2;
    }
    if(!hit)
    {
        VR_AG_Log(sprintf("strike: a thrown %s's way in missed its weapon and hand", e.classname));
        return FALSE;
    }
    e.vr_ag_knock_at = time;
    float mom = VR_Thrown_Mass(e) * spd / VRMetersToUnits();
    string what = sprintf("a %s thrown at its %s, %.1f kg m/s", e.classname, part == 2 ? "gun hand" : "weapon", mom);
    if(mom < cvar_hget(cvarh_vr_agrunt_disarm_throw))
    {
        VR_AG_Log(sprintf("strike: kept (%s: under %g)", what, cvar_hget(cvarh_vr_agrunt_disarm_throw)));
        VR_AG_DisarmTry(g, by, VR_AG_TRY_HELD);
        return FALSE;
    }
    if(hit == g.vr_ag_prop2)
    {
        VR_AG_Swap(g);
    }
    vr_ag_strike_dis = vr_ag_strike_dis + 1;
    vr_ag_strike_why = what;
    VR_AG_Log(sprintf("strike: disarmed (%s)", what));
    if(vr_dv_on)
    {
        VR_DV_Mark(g.vr_ag_prop, c, VR_DV_DISARM, what);
    }
    VR_AG_DisarmBy(g, by, dir, 120, what);
    return TRUE;
};

// T_Damage_VRMelee and T_Damage: a blow of `attacker`'s on armed `targ` (its damage `damage`): parried (cut, vr_agpar_now
// set) if it met the weapon first and it could parry.
float(entity targ, entity inflictor, entity attacker, float damage) VR_AGPar_Blow =
{
    vr_agpar_now = FALSE;
    vr_agpar_why = "";
    if(!targ.vr_ag || !targ.vr_ag_prop || targ == attacker || damage <= 0 || !cvar_hget(cvarh_vr_agrunt_parry) ||
       targ.health <= 0)
    {
        return damage;
    }
    float h = -1;
    if(attacker.flags & FL_CLIENT)
    {
        if(hit_kind != QVR_HITKIND_MELEE || hit_hand < 0 || inflictor != attacker)
        {
            return damage;
        }
        h = hit_hand;
        if(cvar_hget(cvarh_vr_agrunt_parry_strikes_only) && !VR_AG_HandStrikes(attacker, h))
        {
            return damage; // (an open hand: no strike to parry)
        }
        // (This motion already stopped on its blade: nothing reaches its body. VR_AG_BladeContact)
        if(VR_AG_BladeMarked(targ, attacker, h))
        {
            vr_agbc_stopped = TRUE;
            return 0;
        }
        // (This motion already parried on it: its blows that get through are that parry's.)
        if(targ.vr_agpar_by == attacker && targ.vr_agpar_hand == h + 1 && time - targ.vr_agpar_last < VR_AGPAR_MARK)
        {
            vr_agpar_x = hit_pos;
            return VR_AGPar_Parried(targ, attacker, h, damage);
        }
        // A deliberate strike that met its weapon or hand first: disarmed, the blow going on into
        // its body as it would unparried; or into its raised parry, lost the roll: parried.
        float strike = VR_AG_BlowOnWeapon(targ, attacker, h, hit_pos);
        if(strike == VR_AG_STRIKE_DISARM)
        {
            return damage;
        }
        if(strike == VR_AG_STRIKE_PARRY)
        {
            return VR_AGPar_Parried(targ, attacker, h, damage);
        }
        if(strike == VR_AG_STRIKE_BLADE)
        {
            vr_agbc_stopped = TRUE;
            return 0;
        }
        if(VR_AGPar_PlayerMeets(targ, attacker, h, hit_pos) < 0)
        {
            if(vr_agpar_why == "")
            {
                vr_agpar_why = "missed its weapon";
            }
            VR_AG_Log(sprintf("parry: none: your blow %s", vr_agpar_why));
            return damage;
        }
    }
    else if((attacker.flags & FL_MONSTER) && inflictor == attacker && VR_Parry_MeleeMonster(attacker))
    {
        vector d = attacker.origin - targ.origin;
        d_z = 0;
        if(vlen(d) > 160)
        {
            return damage;
        }
        if(!VR_AGPar_MonsterMeets(targ, attacker))
        {
            vr_agpar_why = "missed its weapon";
            VR_AG_Log(sprintf("parry: none: %s's blow missed its weapon", attacker.classname));
            return damage;
        }
    }
    else
    {
        return damage;
    }
    if(!VR_AGPar_Able(targ, attacker))
    {
        VR_AG_Log(sprintf("parry: none: %s's blow on its weapon, but %s", attacker.classname, vr_agpar_why));
        return damage;
    }
    // (Its weapon raised for this one, or met where it was held: either way it meets the blow.)
    return VR_AGPar_Parried(targ, attacker, h, damage);
};

// `pl`'s hand `h`'s blow this frame on `g`'s weapon that hasn't met its body (the weapon held out): parried now, if it
// can. TRUE: parried.
float(entity g, entity pl, float h) VR_AGPar_HandParries =
{
    entity was = self;
    self = pl;
    entity b = VR_Blow(h);
    self = was;
    float lenient = b.mh_lenient > 0 ? b.mh_lenient : 1;
    if(!b.mh_fresh || b.mh_dt <= 0 || b.mh_thing == VR_MTHING_NONE || b.mh_fast < VR_Melee_MinSpeed() * lenient)
    {
        return FALSE;
    }
    if(cvar_hget(cvarh_vr_agrunt_parry_strikes_only) && !VR_AG_HandStrikes(pl, h))
    {
        return FALSE; // (an open hand reaching for its weapon: no blow to parry, VR_AGPar_Frame)
    }
    if(VR_AGPar_PlayerMeets(g, pl, h, '0 0 0') >= 0 && VR_AGPar_Able(g, pl))
    {
        VR_AGPar_Parried(g, pl, h, 0);
        vr_agpar_now = FALSE;
        return TRUE;
    }
    return FALSE;
};

// Whether `pl`'s hand `h` struck `g` within the last parry's mark (its later blows are that parry's).
float(entity g, entity pl, float h) VR_AGPar_Marked =
{
    return g.vr_agpar_by == pl && g.vr_agpar_hand == h + 1 && time - g.vr_agpar_last < VR_AGPAR_MARK;
};

// VR_AG_WeaponStruck (its first weapon's think, each frame): your hands' deliberate strikes on
// its weapons or hands (VR_AG_BlowOnWeapon), and the other blows on them parried as before. TRUE: its weapon knocked
// away.
float(entity g, entity p) VR_AG_StrikeFrame =
{
    if(!g.vr_ag_prop || p != g.vr_ag_prop)
    {
        return FALSE; // (once a frame: both its weapons are tested)
    }
    float parry = cvar_hget(cvarh_vr_agrunt_parry);
    entity pl = VR_Player();
    while(pl)
    {
        if(pl.health > 0 && vlen(pl.origin - g.origin) < 160)
        {
            vr_ags_quiet = world; // (a player's blow may move things: the throw scan looks for itself)
            float h;
            for(h = 0; h < 2; h++)
            {
                if(VR_AGPar_Marked(g, pl, h) || VR_AG_BladeMarked(g, pl, h))
                {
                    continue;
                }
                float r = VR_AG_BlowOnWeapon(g, pl, h, '0 0 0');
                if(r == VR_AG_STRIKE_DISARM)
                {
                    return TRUE;
                }
                if(r == VR_AG_STRIKE_BLADE)
                {
                    continue; // (stopped on its blade)
                }
                if(r == VR_AG_STRIKE_PARRY)
                {
                    VR_AGPar_Parried(g, pl, h, 0);
                    vr_agpar_now = FALSE;
                }
                else if(!parry || !VR_AGPar_HandParries(g, pl, h))
                {
                    continue;
                }
                if(!g.vr_ag_prop)
                {
                    return TRUE; // (its last strength spent on the parry)
                }
            }
        }
        pl = VR_NextPlayer(pl);
    }
    return FALSE;
};

// ----------------------------------------------------------------------------
// Seeing the blow coming; the parry's pose
// ----------------------------------------------------------------------------

// Its weapon's think, each frame: a blow coming at it (your hand's weapon or fist closing on it fast, a monster's melee
// attack on it) decided once (the chance), the parry raised after the reaction time and held while it comes; its point
// (body space, eased) the pose's target. Nothing coming: the engine's answer (agparry, vr_qc_native_think: QuakeC's steps
// below, the same writes).
void(entity g) VR_AGPar_FrameQC;
void(entity g) VR_AGPar_Frame =
{
    if(!agparry(g))
    {
        VR_AGPar_FrameQC(g);
    }
};

// ... by QuakeC (vr_qc_native_think 0; whatever the engine leaves to it; its comparison, vr_qc_native_think 2).
void(entity g) VR_AGPar_FrameQC =
{
    if(!VR_AGPar_Guards(g))
    {
        g.vr_agpar_w = 0;
        g.vr_agpar_since = 0;
        return;
    }
    float mu = VRMetersToUnits();
    float guard = VR_AGG_Frame(g); // (its guard: the preventive and wind-up parries, vr_armedgrunt_guard.qc)
    // Nothing can be coming (no player alive within the 160 units the hands are looked for at, no monster's melee begun
    // in 1.5 s), its guard down, no parry up nor a blow seen in 0.35 s: what all below would leave, at once.
    if(guard != VR_AGG_RAISED && g.vr_agpar_w == 0 && time - g.vr_agpar_seen >= 0.35 && time - vr_melee_begun_last >= 1.5)
    {
        entity near = VR_Player();
        while(near && !(near.health > 0 && vlen(near.origin - g.origin) < 160))
        {
            near = VR_NextPlayer(near);
        }
        if(!near)
        {
            g.vr_agpar_since = 0;
            return;
        }
    }
    float react = cvar_hget(cvarh_vr_agrunt_react_parry);
    VR_AGP_Body(g);
    vector chest = g.origin + VR_AGP_ToWorld(VR_AGPar_Chest(g));
    entity by = world;
    vector at = '0 0 0';
    float byHand = -1;
    float bestD = 100000;
    entity pl = VR_Player();
    while(pl)
    {
        if(pl.health > 0 && vlen(pl.origin - g.origin) < 160)
        {
            float h;
            for(h = 0; h < 2; h++)
            {
                if(VR_Melee_Thing(pl, h) == VR_MTHING_NONE)
                {
                    continue;
                }
                vector hp = VRGetEntHandPos(pl, h);
                vector tip = VR_HAND_FIELD(pl, h, muzzlepos, offmuzzlepos);
                if(VRIsHandEmpty(pl, h) || vlen(tip - hp) > 48)
                {
                    tip = hp;
                }
                // Only a real strike (vr_agrunt_parry_strikes_only): a held weapon swung, a closed fist punching past
                // the punch's speed; never a hand at rest near it, nor an open or grabbing hand reaching for its weapon
                // (vrragtriggers_2026-10-24_23-01-03: it parried his reach for its barrel).
                if(cvar_hget(cvarh_vr_agrunt_parry_strikes_only) && !VR_AG_HandStrikes(pl, h))
                {
                    continue;
                }
                vector hv = VRGetEntHandVelU(pl, h); // (its way)
                float sp = cvar_hget(cvarh_vr_agrunt_parry_strikes_only) ? VR_AG_SwingSpeed(pl, h) : vlen(hv) / mu;
                float need = VR_AGPAR_SWING;
                if(VRIsHandEmpty(pl, h) && cvar_hget(cvarh_vr_agrunt_parry_strikes_only))
                {
                    need = VR_Melee_MinSpeed(); // (a punch: the melee's least blow)
                }
                vector ahead = tip + hv * 0.25;
                float dNow = vlen(tip - chest);
                float dWay = VR_AG_SegDist(tip, ahead, chest, chest);
                float near = cvar_hget(cvarh_vr_agrunt_parry_strikes_only) ? (sp >= need && dNow < 30) : dNow < 30;
                if(near || (sp >= need && dWay < 40 && (chest - tip) * hv > 0))
                {
                    if(dNow < bestD)
                    {
                        bestD = dNow;
                        by = pl;
                        byHand = h;
                        at = (hp + tip) * 0.5;
                    }
                }
            }
        }
        pl = VR_NextPlayer(pl);
    }
    // (No monster began a melee attack in the last 1.5 s: none can pass, so no search. vr_melee_begun_last.)
    entity m = time - vr_melee_begun_last < 1.5 ? findradius(g.origin, 170) : world;
    while(m)
    {
        if((m.flags & FL_MONSTER) && m != g && m.health > 0 && m.enemy == g && m.vr_melee_begun > 0 &&
           time - m.vr_melee_begun < 1.5 && VR_Parry_MeleeMonster(m))
        {
            float dm = vlen(m.origin - g.origin);
            if(dm < bestD)
            {
                bestD = dm;
                by = m;
                byHand = -1;
                if(m.vr_ag && m.vr_ag_prop)
                {
                    VR_AG_WeaponLine(m.vr_ag_prop);
                    at = (vr_ag_wa + vr_ag_wb) * 0.5;
                }
                else
                {
                    vector tm = chest - m.origin;
                    tm_z = 0;
                    at = m.origin + normalize(tm) * max(8, m.maxs_x) + '0 0 1' * (m.mins_z + (m.maxs_z - m.mins_z) * 0.6);
                }
            }
        }
        m = m.chain;
    }
    // Its guard up (vr_armedgrunt_guard.qc): raised towards your striking hand (or a blow coming, below), no roll.
    if(guard == 2 && g.vr_agg_pl && !(by && VR_AGPar_Able(g, by)))
    {
        entity gp = g.vr_agg_pl;
        float gh = g.vr_agg_hand ? g.vr_agg_hand - 1 : cVR_MainHand;
        vector ghp = VRGetEntHandPos(gp, gh);
        vector gtip = VR_HAND_FIELD(gp, gh, muzzlepos, offmuzzlepos);
        if(VRIsHandEmpty(gp, gh) || vlen(gtip - ghp) > 48)
        {
            gtip = ghp;
        }
        by = gp;
        at = (ghp + gtip) * 0.5;
    }
    if(by && (react || guard == 2) && VR_AGPar_Able(g, by))
    {
        if(guard == 2)
        {
            g.vr_agpar_since = g.vr_agg_from;
            g.vr_agpar_ready = g.vr_agg_from;
        }
        else if(!g.vr_agpar_since || time - g.vr_agpar_seen > 0.35)
        {
            // A new blow coming: will it see it in time? (By what strikes: VR_AGG_Mult, a monster's as a melee weapon.)
            g.vr_agpar_since = time;
            float cat = 0;
            if(byHand >= 0)
            {
                cat = VR_AGG_Cat(by, byHand);
            }
            float chance = VR_AGG_Odds(min(1, max(0, cvar_hget(cvarh_vr_agrunt_parry_chance)) * VR_AGPar_SkillChance()),
                                       byHand >= 0 ? VR_AGG_Mult(cat, 0) : 1);
            float rt = max(0, cvar_hget(cvarh_vr_agrunt_parry_react)) + random() * max(0, cvar_hget(cvarh_vr_agrunt_parry_react_rand));
            rt = rt * VR_AGPar_SkillReact() * (byHand >= 0 ? VR_AGG_Mult(cat, 1) : 1);
            g.vr_agpar_ready = random() < chance ? time + rt : -1;
            VR_AG_Log(sprintf("parry: %s's blow coming: %s", by.classname,
                g.vr_agpar_ready > 0 ? sprintf("raised in %.2f s", rt) : "caught out"));
        }
        g.vr_agpar_seen = time;
        g.vr_agpar_tby = by;
        vector tl = VR_AGP_ToLocal(at - g.origin);
        g.vr_agpar_t = g.vr_agpar_w > 0.01 ? g.vr_agpar_t + (tl - g.vr_agpar_t) * min(1, frametime * 14) : tl;
    }
    float up = g.vr_agpar_ready > 0 && time >= g.vr_agpar_ready && time - g.vr_agpar_seen < 0.35 &&
               VR_AGPar_Able(g, g.vr_agpar_tby);
    if(!up && time - g.vr_agpar_seen >= 0.35)
    {
        g.vr_agpar_since = 0;
    }
    // Its own blow under way (a swing, a punch, a thrust, a cast: VR_AG_Striking): a parry raised before it goes out
    // quickly and none rises, its weapon on the blow's keys alone (his voice note 2026-11-01 18:17: "keep the rotation
    // of the weapon fairly stable and not try to adapt to my melee weapon orientation to parry").
    g.vr_agpar_w = VR_AGP_Ease(g.vr_agpar_w, up ? 1 : 0, up ? 9 : VR_AG_Striking(g) ? VR_AGPAR_OWN_DROP : 3);
};

// The parry's pose (VR_AGP_Pose, after its weapon's own: before a blade's tilt), its share vr_agpar_w: the held weapon's
// middle put between its chest and the blow (17 units out from its chest towards it), its line across the blow's way:
// upright against a blow at its middle, level over its head against one from above, its edge to the attacker.
void(entity g, entity p) VR_AGPar_Pose =
{
    float w = g.vr_agpar_w;
    if(w <= 0 || !p || p != g.vr_ag_prop)
    {
        return;
    }
    // (Its own body's space throughout: the targets are not the grunt's poses fitted, VR_AM_Fit, but its body's own.)
    vector chest = VR_AGPar_Chest(g);
    vector d = g.vr_agpar_t - chest;
    if(vlen(d) < 1)
    {
        d = '1 0 0';
    }
    d = normalize(d);
    d_x = max(d_x, 0.35); // (in front of it)
    d = normalize(d);
    vector mid = chest + d * 17;
    mid_x = max(mid_x, chest_x + 6);
    mid_z = min(chest_z + 16, max(chest_z - 16, mid_z));
    vector up = '0 0 1' - d * d_z;
    up = vlen(up) > 0.01 ? normalize(up) : '0 0 1';
    vector across = VR_Cross('0 0 1', d); // (to its left)
    across = vlen(across) > 0.01 ? normalize(across) : '0 1 0';
    float high = VR_Smooth((d_z - 0.15) / 0.45);
    vector a = normalize(up * (1 - high) + across * (high + 0.3 * (1 - high)));
    float cls = VR_AG_Class(p.weapon);
    if(cls != VR_AG_CLASS_MELEE && cls != VR_AG_CLASS_FISTS)
    {
        // A gun held across its body (port arms: its muzzle up to its left 15 degrees, level over its head against a
        // blow from above), nearer its chest: never upright with its muzzle past its head (his screenshots
        // vrragtriggers_2026-10-24_22-59-28 and 22-59-37).
        a = normalize(across + '0 0 0.27' * (1 - high));
        mid = chest + d * 12;
        mid_x = max(mid_x, chest_x + 8);
        mid_z = min(chest_z + (high > 0.5 ? 14 : -5), max(chest_z - 12, mid_z));
    }
    float len = min(40, max(8, vlen(weaponmuzzle(p) - p.origin)));
    vector grip = mid - a * (len * 0.5 - 4);
    vector edge = d - a * (d * a);
    edge = vlen(edge) > 0.01 ? normalize(edge) : '1 0 0';
    VR_AGP_Body(g);
    vr_agp_v = vr_agp_v * (1 - w) + grip * w;
    vr_agp_wr = vr_agp_wr * (1 - w);
    vr_agp_fw = VR_AGP_Nlerp(vr_agp_fw, VR_AGP_ToWorld(a), w);
    vr_agp_up = VR_AGP_Nlerp(vr_agp_up, VR_AGP_ToWorld(edge), w);
    vr_agp_up = vr_agp_up - vr_agp_fw * (vr_agp_up * vr_agp_fw);
    vr_agp_up = vlen(vr_agp_up) > 0.01 ? normalize(vr_agp_up) : '0 0 1';
    vr_agp_wo = vr_agp_wo * (1 - w);
    vr_agpar_mid = mid; // (VR_AGPar_Meet: the weapon put there after the pose's last word)
    vr_agpar_mw = w;
};

// The parry pose's aim kept (agent/guardpose): its weapon, placed and turned by the whole pose (the targets above, then
// the Pose Studio's keys, its body's turn, its arm's reach: VR_AGP_Pose), its middle shifted onto the middle the parry
// aimed at (on the blow's way, VR_AGPar_Pose), across its own line only (where along its line its keys hold it stays):
// the shift (body space, its share vr_agpar_mw; '0 0 0' none). The keys stay the pose's base, this the correction on
// top, for every kind and weapon (a grunt's sword held 10 units to its right of the ogre's chainsaw's way: test 60).
float VR_AGPAR_AIM_MAX = 16; // units: the most it moves its weapon
vector(entity g, entity p) VR_AGPar_Meet =
{
    float w = vr_agpar_mw;
    vr_agpar_mw = 0;
    if(w <= 0 || !p)
    {
        return '0 0 0';
    }
    VR_AG_WeaponLine(p); // (its line as the game has it: as placed and turned this frame)
    VR_AGP_Body(g);
    vector wa = VR_AGP_ToLocal(vr_ag_wa - g.origin);
    vector wb = VR_AGP_ToLocal(vr_ag_wb - g.origin);
    vector err = vr_agpar_mid - (wa + wb) * 0.5;
    vector ax = wb - wa;
    if(vlen(ax) > 0.01)
    {
        ax = normalize(ax);
        err = err - ax * (err * ax);
    }
    if(vlen(err) > VR_AGPAR_AIM_MAX)
    {
        err = normalize(err) * VR_AGPAR_AIM_MAX;
    }
    return err * w;
};
