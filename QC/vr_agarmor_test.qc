#ifdef QVR_TESTS
// vr_agarmor_test.qc -- armour for armed humanoids' test (vr_agarmor.qc; Debug > Tests; archive/ROUND23.md, "Armour for armed
// humanoids, P1"). `vr_agarmor_test 1`: two armed grunts ahead of the player (one armoured, one not) hit through T_Damage
// at their plates' places: the absorb math by both rules, a headshot with and without the helmet (and its pop), a
// break (the bit off, the debris a prop you can't force-grab, gone after its fade), a shotgun's pellets over two
// pieces, a cut stopped by a plate then let through once it broke, the unarmoured grunt's damage untouched, a gibbing
// shedding every plate, and the skill rolls over 200 spawns each. Ends on "agarmor test: N passed, M failed".
// `vr_agarmor_test 2`: three armed grunts ahead in full green, yellow and red sets (the eyeshots).
// P2: an armed enforcer too (its pieces at their places, its power pack no plate, its debris, the skill's roll dressing
// it, its wear's word reaching the client), the damage marks' thresholds; `vr_agarmor_test 3` three enforcers in full
// sets, `4` three grunts in yellow, whole, at two thirds and at a third (the eyeshots).
// `vr_agarmor_test 6`: a grunt and an enforcer close ahead in full yellow (the helmets' eyeshots: vr_agarmor_headcam).
// `vr_agarmor_test 7` (agent/dknight): the armed knight (kind 2) and death knight (kind 3), vr_agarmor_rule 1: each one's
// pieces at their places on its own rig, the cuirass absorbing, a pauldron broken into its own model's debris, a blade's
// blow on a plate sparking with no blood, the skill's roll dressing it, its wear reaching the client; the debris fading.
// `vr_agarmor_test 8`: a knight and a death knight close ahead in full yellow (the eyeshots).
// `vr_agarmor_test 14`: the same in their helmets alone (the fit's eyeshots from every side).
// `vr_agarmor_test 9` (agent/hkrig): their deaths: a knight and a death knight in full yellow killed (health 1, small
// blows), their ragdolls awaited (each a corpse, then 3 s more): each still wearing both pauldrons, its body where it
// fell (its middle within 48 units of its death's place: no blow-up). Ends on "agarmor test: N passed, M failed" (the
// script may then ask vr_ragdoll_speeds / vr_ragdoll_list).
// `vr_agarmor_test 13`: the first breaks' cost: a grunt in full green, each of its ten pieces broken in a frame of its
// own; every plate model precached at the level's load (none late: `developer 1` prints `late precache:` lines, and
// with `vr_profile_csv 1` a slow frame prints `vr_profile: hitch`). Ends on "agarmor test: N passed, M failed".

entity vr_art_a, vr_art_b; // the armoured grunt, the bare one
float vr_art_state;       // 0 idle, 1 the checks, 2 waiting for the debris to fade
float vr_art_until;       // state 2's give-up time
float vr_art_rule, vr_art_helm, vr_art_cuts, vr_art_dtime; // the settings put back after

void(float ok, string what) VR_ART_Check =
{
    if(ok)
    {
        VR_Test_Count(TRUE);
        VR_Test_Print(sprintf("agarmor test: PASS %s\n", what));
    }
    else
    {
        VR_Test_Count(FALSE);
        VR_Test_Print(sprintf("agarmor test: FAIL %s\n", what));
    }
};

entity vr_art_c;          // P2: the armoured enforcer
float vr_art_cwear;       // its wear the server set (the client's word awaited in state 2)

// Broken armour splits in two (vr_agarmor_split): the debris of `base`'s piece `i` made this frame (the whole plate's
// model or its halves', "<whole>h<half>s<axis>"): how many; vr_art_deb the first, vr_art_deb2 the second, their masses
// summed in vr_art_deb_mass, vr_art_deb_bad the ones not rigid or force-grabbable or with no box. Shared with
// vr_playerplates_test.qc.
entity vr_art_deb, vr_art_deb2;
float vr_art_deb_mass, vr_art_deb_bad;
float(string base, float i) VR_ART_PieceDebris =
{
    string whole = VR_AgArmor_ModelOf(base, i);
    float n = 0;
    vr_art_deb = world;
    vr_art_deb2 = world;
    vr_art_deb_mass = 0;
    vr_art_deb_bad = 0;
    for(entity h = find(world, classname, "vr_ar_debris"); h != world; h = find(h, classname, "vr_ar_debris"))
    {
        float mine = h.model == whole || substring(h.model, 0, strlen(whole) + 1) == strcat(whole, "h");
        if(!mine || h.nextthink < time + VR_AgArmor_DebrisTime() - 0.01 || h.cnt == -77)
        {
            continue; // (another's, or older: made before this frame, or checked already: VR_ART_SplitCheckBy)
        }
        n = n + 1;
        vr_art_deb2 = vr_art_deb != world ? h : world;
        vr_art_deb = vr_art_deb == world ? h : vr_art_deb;
        vr_art_deb_mass = vr_art_deb_mass + h.vr_prop_mass;
        vr_art_deb_bad = vr_art_deb_bad + (h.vr_rigid != 1 || (h.flags & FL_FORCEGRABBABLE) || vlen(h.maxs - h.mins) < 1);
    }
    return n;
};

// A humanoid's wear as one number (its ten pieces: two thirds or under + a third or under x 4096; QC keeps the two levels
// in .vr_ar_wear and .vr_ar_wear2 since "scragtail"); the client's word the same way.
float(entity e) VR_ART_Wear = { return e.vr_ar_wear + e.vr_ar_wear2 * 4096; };
float(entity c) VR_ART_ClientWear =
{
    float w66 = ragdollbone(c, '2 0 0', QVR_ARMOR_CLIENT);
    return w66 < 0 ? -1 : w66 + ragdollbone(c, '3 0 0', QVR_ARMOR_CLIENT) * 4096;
};

// The split's checks for `base`'s piece `i` just broken off (its debris made this frame): two halves, each its own model
// and box, both rigid props you can't force-grab, apart where they lay, their masses the whole plate's (4 the cuirass,
// 1.5 another); with vr_agarmor_split 0, or the helmet, one whole piece. `who` names it in the line; `check` the test's own
// (VR_ART_Check, VR_Test_Check).
void(void(float ok, string what) check, string who, string base, float i) VR_ART_SplitCheckBy =
{
    float n = VR_ART_PieceDebris(base, i);
    float whole = i == 0 ? 4 : 1.5;
    if(vr_art_deb != world)
    {
        vr_art_deb.cnt = -77; // (checked: a later break of the same piece this frame counts its own)
    }
    if(vr_art_deb2 != world)
    {
        vr_art_deb2.cnt = -77;
    }
    if(!cvar_hget(cvarh_vr_agarmor_split) || i == VR_AR_HELMET)
    {
        check(n == 1 && vr_art_deb.model == VR_AgArmor_ModelOf(base, i) && vr_art_deb_bad == 0 && vr_art_deb_mass == whole,
            sprintf("%s: piece %g broke off whole (%g piece: %s, mass %g of %g)", who, i, n, vr_art_deb.model, vr_art_deb_mass, whole));
        return;
    }
    float apart = vr_art_deb2 != world ? vlen(vr_art_deb2.origin - vr_art_deb.origin) : 0;
    check(n == 2 && vr_art_deb.model != vr_art_deb2.model && vr_art_deb_bad == 0 && apart > 1 &&
        fabs(vr_art_deb_mass - whole) < 0.001 && vr_art_deb.vr_prop_mass == vr_art_deb2.vr_prop_mass,
        sprintf("%s: piece %g broke into %g halves (%s, %s), %g apart, masses summed %g (the whole's)",
            who, i, n, vr_art_deb.model, vr_art_deb2.model, apart, vr_art_deb_mass));
};

// An armed humanoid of `kind` (0 the grunt, 1 the enforcer) ahead of the player, `side` to the right, `ahead` out.
entity(entity p, float side, float kind, float ahead) VR_ART_SpawnKind =
{
    makevectors(p.angles);
    vector fw = v_forward;
    fw_z = 0;
    fw = normalize(fw);
    entity oldself = self;
    self = spawn();
    setorigin(self, p.origin + fw * ahead + v_right * side);
    self.angles_y = vectoyaw(p.origin - self.origin);
    self.weapon = -1; // (its fists)
    VR_AM_Spawn(kind);
    entity g = self;
    self = oldself;
    g.vr_ar_type = 0;
    g.vr_ar_mask = 0;
    g.health = 1000;
    return g;
};

entity(entity p, float side) VR_ART_Spawn = { return VR_ART_SpawnKind(p, side, 0, 128); };

// A hit of `d` at `p` (PositionalDamage's `part`): the health it took.
float(entity g, vector p, float part, float d) VR_ART_Hit =
{
    float h0 = g.health;
    VR_Hit_SetZone(g, part, p);
    T_Damage(g, world, world, d);
    return h0 - g.health;
};

float(float m) VR_ART_Count =
{
    float n = 0;
    float i;
    for(i = 0; i < VR_AR_PIECES; i++)
    {
        n = n + ((m & VR_AgArmor_Bit(i)) != 0);
    }
    return n;
};

void() VR_ART_Run =
{
    entity a = vr_art_a;
    float i, d, hp, n;
    float f0 = a.frame; // (its pain frames move its arms: the places found in this one, so put back before each hit)
    vector pc = limbpiece(a, 0, 10);
    vector ph = limbpiece(a, 1, 10);
    // (the pauldron at its outer face's middle: its model's origin (10) is off the plate, and with the plates posed as
    // drawn (archive/ROUND23.md, "Armour: the plate a shot meets") the bracer's plate was nearer there)
    vector pp = limbpiece(a, 2, 14);
    float c0 = ragdollbone(a, pc, QVR_ARMOR_PIECE_AT);
    float c1 = ragdollbone(a, ph, QVR_ARMOR_PIECE_AT);
    float c2 = ragdollbone(a, pp, QVR_ARMOR_PIECE_AT);
    VR_ART_Check(c0 == 0 && c1 == 1 && c2 == 2, sprintf("the pieces found at their places (cuirass %g, helmet %g, pauldron %g)", c0, c1, c2));

    // The player's rule: green saves ceil(0.3 x 10) = 3 from the cuirass's pool.
    cvar_set("vr_agarmor_rule", "0");
    VR_AgArmor_Give(a, 1, 1023);
    hp = a.vr_ar_hp[0];
    d = VR_ART_Hit(a, pc, 0, 10);
    VR_ART_Check(d == 7 && a.vr_ar_hp[0] == hp - 3, sprintf("rule 0: 10 on green cuirass takes %g (7), pool %g -> %g", d, hp, a.vr_ar_hp[0]));
    VR_AgArmor_Give(a, 3, 1023);
    d = VR_ART_Hit(a, pc, 0, 10);
    VR_ART_Check(d == 2, sprintf("rule 0: 10 on red takes %g (2)", d));

    // A plate blocks all: nothing through, then a hit past its pool breaks it.
    cvar_set("vr_agarmor_rule", "1");
    VR_AgArmor_Give(a, 1, 1023);
    hp = a.vr_ar_hp[0];
    d = VR_ART_Hit(a, pc, 0, 10);
    VR_ART_Check(d == 0 && a.vr_ar_hp[0] == hp - 10, sprintf("rule 1: 10 on the cuirass takes %g (0), pool %g", d, a.vr_ar_hp[0]));
    float made = vr_ar_debris_made;
    hp = a.vr_ar_hp[0];
    d = VR_ART_Hit(a, pc, 0, 60);
    // (Plate Blocks All: the whole hit stopped even as the plate breaks; its overflow no longer goes through)
    VR_ART_Check(d == 0 && !VR_AgArmor_On(a, 0) && a.vr_ar_mask == 1022,
        sprintf("rule 1: 60 past a pool of %g takes %g (0), the cuirass broken (mask %g)", hp, d, a.vr_ar_mask));
    float pieces = VR_ART_PieceDebris("progs/vrgrunt.mdl", 0);
    entity deb = vr_art_deb;
    VR_ART_Check(vr_ar_debris_made == made + pieces && deb != world && deb.vr_rigid == 1 &&
        deb.movetype == MOVETYPE_BOUNCE && !(deb.flags & FL_FORCEGRABBABLE),
        sprintf("the broken cuirass falls as a physics prop (%s, rigid %g), not force-grabbable", deb.model, deb.vr_rigid));
    VR_ART_SplitCheckBy(VR_ART_Check, "grunt", "progs/vrgrunt.mdl", 0);
    cvar_set("vr_agarmor_rule", "0");

    // Broken armour splits in two: every piece of a full set broken off in turn: two halves each, the helmet whole;
    // vr_agarmor_split 0: whole.
    float split0 = cvar_hget(cvarh_vr_agarmor_split);
    cvar_set("vr_agarmor_split", "1");
    VR_AgArmor_Give(a, 2, 1023);
    for(float sp = 1; sp < VR_AR_PIECES; sp++)
    {
        VR_AgArmor_Break(a, sp);
        VR_ART_SplitCheckBy(VR_ART_Check, "grunt", "progs/vrgrunt.mdl", sp);
    }
    cvar_set("vr_agarmor_split", "0");
    VR_AgArmor_Give(a, 2, 1023);
    VR_AgArmor_Break(a, 4);
    VR_ART_SplitCheckBy(VR_ART_Check, "grunt, vr_agarmor_split 0", "progs/vrgrunt.mdl", 4);
    cvar_set("vr_agarmor_split", ftos(split0));

    // Headshots: the helmet halves the multiplier's extra and stops the pop; without it, all of it and the pop stands.
    float m = cvar_hget(cvarh_vr_headshot_mult);
    float halve = cvar_hget(cvarh_vr_positional_damage) && m > 1;
    float dm = halve ? 10 * (1 + (m - 1) * 0.5) : 10 * m;
    VR_AgArmor_Give(a, 1, 1023);
    vr_decap_ent = a;
    vr_decap_time = time;
    vr_decap_limb = -1;
    d = VR_ART_Hit(a, ph, 1, 10 * m);
    VR_ART_Check(d == ceil(dm - ceil(0.3 * dm)) && vr_decap_ent == world,
        sprintf("headshot of %g on a helmet takes %g (%g), the pop stopped", 10 * m, d, ceil(dm - ceil(0.3 * dm))));
    VR_AgArmor_Give(a, 1, 1023 - 2);
    vr_decap_ent = a;
    vr_decap_time = time;
    vr_decap_limb = -1;
    d = VR_ART_Hit(a, ph, 1, 10 * m);
    VR_ART_Check(d == ceil(10 * m) && vr_decap_ent == a, sprintf("headshot of %g with no helmet takes %g, the pop stands", 10 * m, d));
    vr_decap_ent = world;

    // A shotgun's pellets: three on the cuirass, three on the left pauldron (4 each): both pools take ceil(0.3 x 12).
    VR_AgArmor_Give(a, 1, 1023);
    float h0 = a.vr_ar_hp[0];
    float h2 = a.vr_ar_hp[2];
    a.frame = f0;
    ClearMultiDamage();
    for(i = 0; i < 6; i++)
    {
        VR_Hit_SetZone(a, 0, (i < 3) ? pc : pp);
        AddMultiDamage(a, 4);
    }
    float hb = a.health;
    ApplyMultiDamage();
    VR_ART_Check(a.vr_ar_hp[0] == h0 - 4 && a.vr_ar_hp[2] == h2 - 4 && hb - a.health == 16,
        sprintf("pellets: cuirass %g -> %g, pauldron %g -> %g, health took %g (16)", h0, a.vr_ar_hp[0], h2, a.vr_ar_hp[2], hb - a.health));

    // A blade's cut under the pauldron: stopped; once it broke, let through.
    VR_AgArmor_Give(a, 1, 1023);
    vr_decap_ent = a;
    vr_decap_time = time;
    vr_decap_limb = 0;
    vr_decap_at = pp;
    a.frame = f0;
    VR_ART_Hit(a, pp, 2, 1);
    VR_ART_Check(vr_decap_ent == world, "a cut under the unbroken pauldron stopped");
    a.vr_ar_hp[2] = 1;
    a.frame = f0;
    VR_ART_Hit(a, pp, 2, 10);
    vr_decap_ent = a;
    vr_decap_time = time;
    vr_decap_limb = 0;
    vr_decap_at = pp;
    a.frame = f0;
    VR_ART_Hit(a, pp, 2, 1);
    VR_ART_Check(!VR_AgArmor_On(a, 2) && vr_decap_ent == a, "a cut once the pauldron broke let through");
    vr_decap_ent = world;

    // The bare grunt: the whole of it.
    d = VR_ART_Hit(vr_art_b, limbpiece(a, 0, 10) - a.origin + vr_art_b.origin, 0, 10);
    float d2 = VR_ART_Hit(vr_art_b, vr_art_b.origin, 1, 13);
    VR_ART_Check(d == 10 && d2 == 13 && vr_art_b.vr_ar_type == 0, sprintf("an unarmoured grunt takes all of it (%g of 10, %g of 13)", d, d2));

    // A gibbing sheds every plate left.
    VR_AgArmor_Give(a, 2, 1023 - 1 - 16);
    made = vr_ar_debris_made;
    VR_AgArmor_Shed(a, -40);
    VR_ART_Check(vr_ar_debris_made == made + 8 && a.vr_ar_mask == 0, sprintf("gibbed: %g plates shed (8)", vr_ar_debris_made - made));

    // The skill rolls: 200 spawns each.
    float sk;
    for(sk = 0; sk < 4; sk++)
    {
        float chance = VR_AgArmor_SkillValue(sk, 0);
        float best = VR_AgArmor_SkillValue(sk, 1);
        float want = VR_AgArmor_SkillValue(sk, 2);
        float got = 0;
        float bad = 0;
        for(i = 0; i < 200; i++)
        {
            VR_AgArmor_Roll(sk, a.origin + [i * 37, i * 11, 0]);
            if(vr_ar_roll_type > 0)
            {
                got = got + 1;
                n = VR_ART_Count(vr_ar_roll_mask);
                bad = bad + (vr_ar_roll_type > best || n != want || !(vr_ar_roll_mask & 1));
            }
        }
        VR_ART_Check(fabs(got / 200 - chance) <= 0.05 && bad == 0,
            sprintf("skill %g: %g of 200 armoured (chance %g), %g of them off the cap or the count", sk, got, chance, bad));
    }

    // P2: damage marks. Green's cuirass pool 31: 11 leaves 20 (0.65: dented), 10 more leaves 10 (0.32: battered).
    cvar_set("vr_agarmor_rule", "1");
    VR_AgArmor_Give(a, 1, 1023);
    a.frame = f0;
    VR_ART_Hit(a, pc, 0, 11);
    float w1 = VR_ART_Wear(a);
    a.frame = f0;
    VR_ART_Hit(a, pc, 0, 10);
    VR_ART_Check(w1 == 1 && VR_ART_Wear(a) == 1 + 4096 && a.vr_ar_hp[0] == 10,
        sprintf("wear: the cuirass at 20 of 31 dented (wear %g), at 10 battered (%g)", w1, VR_ART_Wear(a)));
    cvar_set("vr_agarmor_rule", "0");
};

// Where a hit on plate `piece` of `c` lands, as the game resolves it (ragdollbone's QVR_ARMOR_PIECE_AT). The cuirass and
// the helmet go by their bones (vr_agarmor.cpp pieceAt): their middle. A limb plate by a player's shot at its middle
// (limbpiece 10), from ahead of `c`, then its side, the other side, behind, traced against the drawn model
// (MOVE_HITMODEL, as bullets are), the piece struck where it lands. The plate's own piece if a shot finds it; else what
// the shot from ahead struck (-1 no plate, -3 it missed `c`). (A limb plate's middle itself is no probe: a big plate's
// sits inside the limb it wraps, nearer another bone's skin: the death knight's pauldrons, his shins under the skirt's
// hem, found no plate there, while shots at them strike them.)
float(entity c, float piece) VR_ART_PlateShot =
{
    vector mid = limbpiece(c, piece, 10);
    if(piece <= 1)
    {
        return ragdollbone(c, mid, QVR_ARMOR_PIECE_AT);
    }
    makevectors([0, c.angles_y, 0]);
    vector fwd = v_forward;
    vector side = v_right * (((mid - c.origin) * v_right) < 0 ? -1 : 1);
    entity pl = VR_Player();
    float k, got, first = -3;
    for(k = 0; k < 4; k++)
    {
        vector out = k == 0 ? fwd : k == 1 ? side : k == 2 ? -side : -fwd;
        traceline(mid + out * 64, mid - out * 24, MOVE_HITMODEL, pl);
        got = trace_ent == c ? ragdollbone(c, trace_endpos, QVR_ARMOR_PIECE_AT) : -3;
        if(got == piece)
        {
            return got;
        }
        first = k == 0 ? got : first;
    }
    return first;
};

// P2: the enforcer: its pieces at their places, the power pack no plate, a break's debris its own, the skill's roll
// its too; its wear set for the client's word (state 2).
void() VR_ART_RunEnforcer =
{
    entity c = vr_art_c;
    float d, hp;
    float f0 = c.frame;
    vector pc = limbpiece(c, 0, 10);
    vector ph = limbpiece(c, 1, 10);
    vector pp = limbpiece(c, 3, 10);
    float i, found, bad = 0;
    string miss = "";
    for(i = 0; i < VR_AR_PIECES; i++)
    {
        found = VR_ART_PlateShot(c, i);
        bad = bad + (found != i);
        miss = found != i ? strcat(miss, sprintf(" %g:%g", i, found)) : miss;
    }
    VR_ART_Check(c.model == "progs/vrenforcer.mdl" && bad == 0,
        sprintf("enforcer (%s): a shot at each plate strikes that plate (wrong: %g%s)", c.model, bad, miss));
    // Its power pack (behind the cuirass's cut: rest x -20): no plate there, the whole of a hit.
    makevectors(c.angles);
    vector pack = c.origin - v_forward * 20 + v_up * 15;
    float cp = ragdollbone(c, pack, QVR_ARMOR_PIECE_AT);
    cvar_set("vr_agarmor_rule", "1");
    VR_AgArmor_Give(c, 2, 1023);
    hp = c.vr_ar_hp[0];
    c.frame = f0;
    d = VR_ART_Hit(c, pack, 0, 10);
    VR_ART_Check(cp == -1 && d == 10 && c.vr_ar_hp[0] == hp, sprintf("enforcer: the power pack no plate (piece %g), 10 there takes %g", cp, d));
    c.frame = f0;
    d = VR_ART_Hit(c, pc, 0, 10);
    VR_ART_Check(d == 0 && c.vr_ar_hp[0] == hp - 10, sprintf("enforcer: rule 1: 10 on the cuirass takes %g (0), pool %g", d, c.vr_ar_hp[0]));
    float made = vr_ar_debris_made;
    c.frame = f0;
    d = VR_ART_Hit(c, pp, 2, 60);
    float pieces = VR_ART_PieceDebris("progs/vrenforcer.mdl", 3);
    entity deb = vr_art_deb;
    VR_ART_Check(!VR_AgArmor_On(c, 3) && vr_ar_debris_made == made + pieces && deb != world && deb.skin == 1 + 6 &&
        (vr_art_deb2 == world || vr_art_deb2.skin == deb.skin),
        sprintf("enforcer: the right pauldron broken, its debris %s (skin %g: the battered yellow)", deb.model, deb.skin));
    VR_ART_SplitCheckBy(VR_ART_Check, "enforcer", "progs/vrenforcer.mdl", 3);
    cvar_set("vr_agarmor_rule", "0");
    // The skill's roll dresses enforcers too (this skill's chance at 1 for one spawn).
    string base = strcat("vr_agarmor_skill", ftos(max(0, min(3, floor(skill)))));
    float chance = cvar(base);
    cvar_set(base, "1");
    c.vr_ar_type = 0;
    c.vr_ar_mask = 0;
    VR_AgArmor_Spawn(c);
    float rolled = c.vr_ar_type;
    cvar_set(base, ftos(chance));
    VR_ART_Check(rolled > 0 && (c.vr_ar_mask & 1), sprintf("enforcer: the skill's roll dresses it (type %g, pieces %g)", rolled, c.vr_ar_mask));
    // Its wear for the client: yellow (cuirass pool 47, helmet 19): the cuirass to 15 (battered), the helmet to 12 (dented).
    VR_AgArmor_Give(c, 2, 1023);
    cvar_set("vr_agarmor_rule", "1");
    c.frame = f0;
    VR_ART_Hit(c, pc, 0, 32);
    c.frame = f0;
    VR_ART_Hit(c, ph, 0, 7); // (no headshot's multiplier: the piece is the point's)
    cvar_set("vr_agarmor_rule", "0");
    vr_art_cwear = VR_ART_Wear(c);
    VR_ART_Check(vr_art_cwear == 1 + 2 + 4096, sprintf("enforcer: wear on the server %g (4099: the cuirass battered, the helmet dented)", vr_art_cwear));
};

// `vr_agarmor_test 7`: the knights' armour, `c` one of them (its model `mdl`, its name `who`), by vr_agarmor_rule 1 as
// the grunt's and the enforcer's: its pieces at their places (its rig's), the cuirass taking a hit, the right pauldron
// broken into its own debris, a blade's blow on the cuirass sparking (no blood), the skill's roll dressing it; then its
// wear set for the client's word (state 2). The wear: yellow, the cuirass to 15 (battered), the helmet to 12 (dented).
float vr_art_mode;      // 7: the knights' run (state 1 and 2 theirs); 13: the first breaks' cost
float vr_art_frames, vr_art_pre0, vr_art_made0; // 13: its frames, the plate precaches and debris before it
entity vr_art_k, vr_art_dk; // the armed knight, the armed death knight
float vr_art_kwear, vr_art_dkwear;

float(entity c, string mdl, string who) VR_ART_RunKnight =
{
    float d, hp, s0, b0;
    float f0 = c.frame;
    vector pc = limbpiece(c, 0, 10);
    vector ph = limbpiece(c, 1, 10);
    vector pp = limbpiece(c, 3, 10);
    float i, found, bad = 0;
    string miss = "";
    for(i = 0; i < VR_AR_PIECES; i++)
    {
        found = VR_ART_PlateShot(c, i);
        bad = bad + (found != i);
        miss = found != i ? strcat(miss, sprintf(" %g:%g", i, found)) : miss;
    }
    VR_ART_Check(c.model == mdl && bad == 0,
        sprintf("%s (%s): a shot at each plate strikes that plate (wrong: %g%s)", who, c.model, bad, miss));
    cvar_set("vr_agarmor_rule", "1");
    VR_AgArmor_Give(c, 2, 1023);
    hp = c.vr_ar_hp[0];
    c.frame = f0;
    d = VR_ART_Hit(c, pc, 0, 10);
    VR_ART_Check(d == 0 && c.vr_ar_hp[0] == hp - 10, sprintf("%s: rule 1: 10 on the cuirass takes %g (0), pool %g", who, d, c.vr_ar_hp[0]));
    float made = vr_ar_debris_made;
    c.frame = f0;
    d = VR_ART_Hit(c, pp, 2, 60);
    float pieces = VR_ART_PieceDebris(mdl, 3);
    entity deb = vr_art_deb;
    VR_ART_Check(!VR_AgArmor_On(c, 3) && vr_ar_debris_made == made + pieces && deb != world && deb.skin == 1 + 6,
        sprintf("%s: the right pauldron broken, its debris %s (skin %g: the battered yellow)", who, deb.model, deb.skin));
    VR_ART_SplitCheckBy(VR_ART_Check, who, mdl, 3);
    // A blade's blow on the cuirass (VR_HitBlood: the melee's blood asks the plate): sparks, no blood.
    VR_AgArmor_Give(c, 3, 1023);
    makevectors(c.angles);
    s0 = vr_ar_fx_sparks;
    b0 = vr_blood_sent;
    VR_HitBlood(c, pc, v_forward * 200, 4);
    VR_ART_Check(vr_ar_fx_sparks == s0 + 1 && vr_blood_sent == b0,
        sprintf("%s: a blow of 4 on a red cuirass: sparks (%g), no blood (%g)", who, vr_ar_fx_sparks - s0, vr_blood_sent - b0));
    cvar_set("vr_agarmor_rule", "0");
    // The skill's roll dresses it too (this skill's chance at 1 for one spawn).
    string base = strcat("vr_agarmor_skill", ftos(max(0, min(3, floor(skill)))));
    float chance = cvar(base);
    cvar_set(base, "1");
    c.vr_ar_type = 0;
    c.vr_ar_mask = 0;
    VR_AgArmor_Spawn(c);
    float rolled = c.vr_ar_type;
    float rmask = c.vr_ar_mask;
    cvar_set(base, ftos(chance));
    VR_ART_Check(rolled > 0 && (rmask & 1), sprintf("%s: the skill's roll dresses it (type %g, pieces %g)", who, rolled, rmask));
    VR_AgArmor_Give(c, 2, 1023);
    cvar_set("vr_agarmor_rule", "1");
    c.frame = f0;
    VR_ART_Hit(c, pc, 0, 32);
    c.frame = f0;
    VR_ART_Hit(c, ph, 0, 7);
    cvar_set("vr_agarmor_rule", "0");
    VR_ART_Check(VR_ART_Wear(c) == 1 + 2 + 4096, sprintf("%s: wear on the server %g (4099: the cuirass battered, the helmet dented)", who, VR_ART_Wear(c)));
    return VR_ART_Wear(c);
};

// The client's word on `c` (type, pieces, wear) as the server's.
float(entity c, float wear) VR_ART_Heard =
{
    return VR_ART_ClientWear(c) == wear && ragdollbone(c, '0 0 0', QVR_ARMOR_CLIENT) == c.vr_ar_type &&
        ragdollbone(c, '1 0 0', QVR_ARMOR_CLIENT) == c.vr_ar_mask;
};

// `vr_agarmor_test 9`'s run: state 1 the kills, 2 awaiting the ragdolls (to vr_art_until), 3 their 3 s (to vr_art_until)
vector vr_art_kdied, vr_art_dkdied; // where each died

void(entity e, entity p) VR_ART_Kill =
{
    float n;
    e.health = 1;
    for(n = 0; n < 40 && e.health > 0; n++)
    {
        T_Damage(e, p, p, 4); // (small blows: no gibbing; the cuirass may take some)
    }
};

void(entity e, vector died, string what) VR_ART_CheckDead =
{
    VR_ART_Check(VR_AgArmor_On(e, 2) && VR_AgArmor_On(e, 3),
        sprintf("%s's corpse wears both pauldrons (pieces %g)", what, e.vr_ar_mask));
    float moved = vlen(e.origin - died);
    VR_ART_Check(moved < 48, sprintf("%s's ragdoll where it fell: %.1f units from its death's place (under 48)", what, moved));
};

void() VR_ART_Deaths =
{
    entity p = VR_Player();
    if(vr_art_state == 1)
    {
        VR_ART_Kill(vr_art_k, p);
        VR_ART_Kill(vr_art_dk, p);
        VR_ART_Check(vr_art_k.health <= 0 && vr_art_dk.health <= 0, sprintf("both killed (health %g, %g)", vr_art_k.health,
            vr_art_dk.health));
        vr_art_kdied = vr_art_k.origin;
        vr_art_dkdied = vr_art_dk.origin;
        vr_art_state = 2;
        vr_art_until = time + 15;
        return;
    }
    if(vr_art_state == 2)
    {
        float ready = isragdoll(vr_art_k) && (vr_art_k.vr_corpse == 2 || vr_art_k.vr_corpse_dying) && isragdoll(vr_art_dk) &&
            (vr_art_dk.vr_corpse == 2 || vr_art_dk.vr_corpse_dying);
        if(!ready && time < vr_art_until)
        {
            return;
        }
        VR_ART_Check(ready, sprintf("both ragdolls (knight %g, death knight %g; else timed out)", isragdoll(vr_art_k), isragdoll(vr_art_dk)));
        vr_art_state = 3;
        vr_art_until = time + 3;
        return;
    }
    if(time < vr_art_until)
    {
        return;
    }
    VR_ART_CheckDead(vr_art_k, vr_art_kdied, "knight");
    VR_ART_CheckDead(vr_art_dk, vr_art_dkdied, "death knight");
    vr_art_mode = 0;
    vr_art_state = 0;
    VR_Test_Verdict();
    // (the corpses left where they lie, to be seen; their ragdolls' fastest parts and extents, then the run's end)
    localcmd("vr_ragdoll_speeds\nvr_ragdoll_list\necho agarmor deaths over\n");
};

float vr_aft_busy; // `vr_agarmor_test 5` (vr_agarmor_fx_test.qc) running
void(float start) VR_AgArmor_FxTestFrame;
float vr_ars_busy; // `vr_agarmor_test 10`-`12` (vr_agarmor_shot_test.qc) running
void(float request) VR_ARS_Frame;

void() VR_AgArmor_TestFrame =
{
    if(vr_aft_busy)
    {
        VR_AgArmor_FxTestFrame(0);
        return;
    }
    if(vr_ars_busy)
    {
        VR_ARS_Frame(0); // (10-12: vr_agarmor_shot_test.qc)
        return;
    }
    if(vr_bat_busy)
    {
        VR_BAT_Frame(0); // (15: the beasts' armour, vr_beastarmour_test.qc)
        return;
    }
    if(vr_dlt_busy)
    {
        VR_DLT_Frame(0); // (21: the drawn body smooth, the armour in step; vr_beastarmour_test.qc)
        return;
    }
    if(vr_ttk_busy)
    {
        VR_TTK_Frame(0); // (22: time to kill, armoured and bare; vr_beastarmour_test.qc)
        return;
    }
    if(vr_arc_busy)
    {
        VR_ARC_Frame(0); // (23: the cost of the armour on the drawn body, ten ogres; vr_beastarmour_test.qc)
        return;
    }
    if(vr_art_state == 0)
    {
        if(cvar_hget(cvarh_vr_agarmor_test) == 0)
        {
            return;
        }
        entity p = VR_Player();
        if(!p)
        {
            return; // (the request kept for when the player is in: `map x; vr_agarmor_test n` asks in the level's first frames)
        }
        float request = cvar_hget(cvarh_vr_agarmor_test);
        cvar_set("vr_agarmor_test", "0");
        if(request == 5)
        {
            VR_AgArmor_FxTestFrame(1); // (ragdolls, cuts, debris, sparks: vr_agarmor_fx_test.qc)
            return;
        }
        if(request >= 10 && request <= 12)
        {
            VR_ARS_Frame(request); // (real shots at every plate, an absorbed shot's push, a thrown plate)
            return;
        }
        if(request >= 15 && request <= 20)
        {
            VR_BAT_Frame(request); // (the beasts' armour: the test, the scene, the renders; vr_beastarmour_test.qc)
            return;
        }
        if(request == 21)
        {
            VR_DLT_Frame(request); // (doglerp: the drawn body smooth, the armour in step; vr_beastarmour_test.qc)
            return;
        }
        if(request == 22)
        {
            VR_TTK_Frame(request); // (armourhits: time to kill, armoured and bare; vr_beastarmour_test.qc)
            return;
        }
        if(request == 23)
        {
            VR_ARC_Frame(request); // (armourrebuild: the armour on the drawn body's cost, ten ogres; vr_beastarmour_test.qc)
            return;
        }
        if(request >= 25 && request <= 27)
        {
            VR_BMP_Frame(request); // (beastmp: an armoured ogre and scrag for the MP test, a part broken, killed; vr_beastarmour_test.qc)
            return;
        }
        if(request == 2)
        {
            // (the eyeshots: green, yellow and red full sets side by side, facing the player)
            VR_AgArmor_Give(VR_ART_Spawn(p, -44), 1, 1023);
            VR_AgArmor_Give(VR_ART_Spawn(p, 0), 2, 1023);
            VR_AgArmor_Give(VR_ART_Spawn(p, 44), 3, 1023);
            return;
        }
        if(request == 24)
        {
            // (armourstyle's lineup renders: a bare one, then green, yellow and red full sets, three quarters on; temp1 the
            // kind: 0 grunts, 1 enforcers, 2 knights, 3 death knights)
            float k24 = cvar_hget(cvarh_temp1);
            float i24;
            for(i24 = 0; i24 < 4; i24++)
            {
                entity e24 = VR_ART_SpawnKind(p, -57 + 38 * i24, k24, 370);
                e24.angles_y = e24.angles_y - 35;
                if(i24 > 0)
                {
                    VR_AgArmor_Give(e24, i24, 1023);
                }
            }
            return;
        }
        if(request == 3)
        {
            // (P2's eyeshots: enforcers in full green (facing), yellow (side on) and red (its back: the power pack) sets)
            entity e3 = VR_ART_SpawnKind(p, -44, 1, 128);
            VR_AgArmor_Give(e3, 1, 1023);
            e3 = VR_ART_SpawnKind(p, 0, 1, 128);
            e3.angles_y = e3.angles_y + 90;
            VR_AgArmor_Give(e3, 2, 1023);
            e3 = VR_ART_SpawnKind(p, 44, 1, 128);
            e3.angles_y = e3.angles_y + 180;
            VR_AgArmor_Give(e3, 3, 1023);
            return;
        }
        if(request == 6)
        {
            // (the helmets' eyeshots: a grunt and an enforcer close ahead in full yellow, facing the player;
            // vr_agarmor_headcam puts the mock eyes on their heads)
            VR_AgArmor_Give(VR_ART_SpawnKind(p, -40, 0, 80), 2, 1023);
            VR_AgArmor_Give(VR_ART_SpawnKind(p, 40, 1, 80), 2, 1023);
            return;
        }
        if(request == 8)
        {
            // (the knights' eyeshots: a knight and a death knight close ahead in full yellow, facing the player)
            VR_AgArmor_Give(VR_ART_SpawnKind(p, -44, 2, 110), 2, 1023);
            VR_AgArmor_Give(VR_ART_SpawnKind(p, 44, 3, 130), 2, 1023);
            return;
        }
        if(request == 14)
        {
            // (the same, the helmets alone: nothing else in the way of the eyeshots)
            VR_AgArmor_Give(VR_ART_SpawnKind(p, -44, 2, 110), 2, 2);
            VR_AgArmor_Give(VR_ART_SpawnKind(p, 44, 3, 130), 2, 2);
            return;
        }
        if(request == 9)
        {
            VR_Test_BeginFlags("agarmor test", VR_TEST_LOUD); // (its lines printed without developer 1)
            vr_art_k = VR_ART_SpawnKind(p, -48, 2, 128);
            vr_art_dk = VR_ART_SpawnKind(p, 48, 3, 160);
            VR_AgArmor_Give(vr_art_k, 2, 1023);
            VR_AgArmor_Give(vr_art_dk, 2, 1023);
            vr_art_mode = 9;
            vr_art_state = 1;
            return; // (their poses first drawn)
        }
        if(request == 13)
        {
            // The first breaks' cost: a grunt in a full green set, each piece broken in its own frame (none of its
            // plate models loaded late: VR_AGR_PrecacheArmour at the level's load).
            VR_Test_BeginFlags("agarmor test", VR_TEST_LOUD);
            vr_art_pre0 = vr_ar_precached;
            vr_art_made0 = vr_ar_debris_made;
            vr_art_a = VR_ART_Spawn(p, 0);
            VR_AgArmor_Give(vr_art_a, 1, 1023);
            vr_art_frames = 0;
            vr_art_mode = 13;
            vr_art_state = 1;
            return;
        }
        if(request == 7)
        {
            VR_Test_BeginFlags("agarmor test", VR_TEST_LOUD); // (its lines printed without developer 1)
            vr_art_rule = cvar_hget(cvarh_vr_agarmor_rule);
            vr_art_helm = cvar_hget(cvarh_vr_agarmor_helmet_head);
            vr_art_cuts = cvar_hget(cvarh_vr_agarmor_block_cuts);
            vr_art_dtime = cvar_hget(cvarh_vr_agarmor_debris_time);
            cvar_set("vr_agarmor_helmet_head", "1");
            cvar_set("vr_agarmor_block_cuts", "1");
            cvar_set("vr_agarmor_debris_time", "0.5");
            vr_art_k = VR_ART_SpawnKind(p, -48, 2, 128);
            vr_art_dk = VR_ART_SpawnKind(p, 48, 3, 160);
            vr_art_mode = 7;
            vr_art_state = 1;
            return; // (their poses first drawn)
        }
        if(request == 4)
        {
            // (P2's eyeshots: three grunts in full yellow, every piece whole, at two thirds, at a third of its pool)
            float k, i;
            for(k = 0; k < 3; k++)
            {
                entity g = VR_ART_SpawnKind(p, -36 + 36 * k, 0, 96);
                VR_AgArmor_Give(g, 2, 1023);
                for(i = 0; i < VR_AR_PIECES; i++)
                {
                    g.vr_ar_hp[i] = floor(VR_AgArmor_Full(2, i) * (1 - k / 3));
                    VR_AgArmor_Wear(g, i);
                }
            }
            return;
        }
        VR_Test_BeginFlags("agarmor test", VR_TEST_LOUD); // (its lines printed without developer 1)
        vr_art_rule = cvar_hget(cvarh_vr_agarmor_rule);
        vr_art_helm = cvar_hget(cvarh_vr_agarmor_helmet_head);
        vr_art_cuts = cvar_hget(cvarh_vr_agarmor_block_cuts);
        vr_art_dtime = cvar_hget(cvarh_vr_agarmor_debris_time);
        cvar_set("vr_agarmor_helmet_head", "1");
        cvar_set("vr_agarmor_block_cuts", "1");
        cvar_set("vr_agarmor_debris_time", "0.5");
        vr_art_a = VR_ART_Spawn(p, -40);
        vr_art_b = VR_ART_Spawn(p, 40);
        vr_art_c = VR_ART_SpawnKind(p, 0, 1, 200);
        vr_art_state = 1;
        return; // (their poses first drawn)
    }
    if(vr_art_mode == 9)
    {
        VR_ART_Deaths();
        return;
    }
    if(vr_art_mode == 13)
    {
        // (20 frames for its spawn to settle, then one piece broken a frame: the run's hitch log, vr_profile_csv 1,
        // shows any break frame that loaded something late)
        vr_art_frames = vr_art_frames + 1;
        float bi = vr_art_frames - 20;
        if(bi >= 0 && bi < VR_AR_PIECES)
        {
            dprint(sprintf("agarmor test: 13 break %g\n", bi));
            VR_AgArmor_Break(vr_art_a, bi);
            return;
        }
        if(bi < VR_AR_PIECES + 5)
        {
            return;
        }
        // (each but the helmet in two halves: vr_agarmor_split; their models precached at the load too, vr_ar_half_precached)
        float want = cvar_hget(cvarh_vr_agarmor_split) ? VR_AR_PIECES * 2 - 1 : VR_AR_PIECES;
        VR_ART_Check(vr_ar_debris_made == vr_art_made0 + want, sprintf("every piece broke into debris (%g of %g; %g half models precached)",
            vr_ar_debris_made - vr_art_made0, want, vr_ar_half_precached));
        VR_ART_Check(vr_art_pre0 >= VR_AR_PIECES * 4, sprintf("the level's load precached the armed kinds' plates (%g)",
            vr_art_pre0));
        remove(vr_art_a);
        vr_art_mode = 0;
        vr_art_state = 0;
        VR_Test_Verdict();
        return;
    }
    if(vr_art_state == 1 && vr_art_mode == 7)
    {
        vr_art_kwear = VR_ART_RunKnight(vr_art_k, "progs/vrknight.mdl", "knight");
        vr_art_dkwear = VR_ART_RunKnight(vr_art_dk, "progs/vrhknight.mdl", "death knight");
        vr_art_state = 2;
        vr_art_until = time + 5;
        return;
    }
    if(vr_art_mode == 7)
    {
        // (the debris fades out; the knights' wear reaches the client)
        float kh = VR_ART_Heard(vr_art_k, vr_art_kwear) && VR_ART_Heard(vr_art_dk, vr_art_dkwear);
        if((find(world, classname, "vr_ar_debris") != world || !kh) && time < vr_art_until)
        {
            return;
        }
        VR_ART_Check(kh, sprintf("knights: the client's word (wear %g, %g; the server's %g, %g)", VR_ART_ClientWear(vr_art_k),
            VR_ART_ClientWear(vr_art_dk), vr_art_kwear, vr_art_dkwear));
        VR_ART_Check(find(world, classname, "vr_ar_debris") == world, "the debris gone after its fade (else timed out)");
        remove(vr_art_k);
        remove(vr_art_dk);
        cvar_set("vr_agarmor_rule", ftos(vr_art_rule));
        cvar_set("vr_agarmor_helmet_head", ftos(vr_art_helm));
        cvar_set("vr_agarmor_block_cuts", ftos(vr_art_cuts));
        cvar_set("vr_agarmor_debris_time", ftos(vr_art_dtime));
        vr_art_mode = 0;
        vr_art_state = 0;
        VR_Test_Verdict();
        return;
    }
    if(vr_art_state == 1)
    {
        VR_ART_Run();
        VR_ART_RunEnforcer();
        vr_art_state = 2;
        vr_art_until = time + 5;
        return;
    }
    // The debris fades out (vr_agarmor_debris_time 0.5, then a second's fade); the enforcer's wear reaches the client
    // (QVR_SVC_ARMOR: the server's frame end, then the client's read).
    entity c = vr_art_c;
    float heard = VR_ART_ClientWear(c) == vr_art_cwear && ragdollbone(c, '0 0 0', QVR_ARMOR_CLIENT) == c.vr_ar_type &&
        ragdollbone(c, '1 0 0', QVR_ARMOR_CLIENT) == c.vr_ar_mask;
    if((find(world, classname, "vr_ar_debris") != world || !heard) && time < vr_art_until)
    {
        return;
    }
    VR_ART_Check(heard, sprintf("enforcer: the client's word: type %g, pieces %g, wear %g (the server's %g, %g, %g)",
        ragdollbone(c, '0 0 0', QVR_ARMOR_CLIENT), ragdollbone(c, '1 0 0', QVR_ARMOR_CLIENT), VR_ART_ClientWear(c),
        c.vr_ar_type, c.vr_ar_mask, vr_art_cwear));
    VR_ART_Check(find(world, classname, "vr_ar_debris") == world, "the debris gone after its fade (else timed out)");
    remove(vr_art_a);
    remove(vr_art_b);
    remove(vr_art_c);
    cvar_set("vr_agarmor_rule", ftos(vr_art_rule));
    cvar_set("vr_agarmor_helmet_head", ftos(vr_art_helm));
    cvar_set("vr_agarmor_block_cuts", ftos(vr_art_cuts));
    cvar_set("vr_agarmor_debris_time", ftos(vr_art_dtime));
    vr_art_state = 0;
    VR_Test_Verdict();
};
#endif
