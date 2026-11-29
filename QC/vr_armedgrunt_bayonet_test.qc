#ifdef QVR_TESTS
// vr_armedgrunt_bayonet_test.qc -- armed humanoids with bayonets (agbayonet; his words 2026-11-29; ROUND26.md "agbayonet";
// docs/vr-port/ATTACHMENTS.md "Armed humanoids' bayonets"). vrtesthall, god, VR (the mock headset):
// `vr_agrunt_test 240`:
//   0 spawn: every bayonet chance 1: a shotgun grunt spawns with a bayonet on its gun (its record's wi_attach), an axe
//     grunt none; every chance 0: a shotgun grunt none (the settings put back after);
//   1 the thrust: the bayonet grunt hunting you up close (your guard down) thrusts (VR_AGP_THRUST) where it would shove:
//     its stab lands on you, vr_agrunt_melee_dmg_bayonet (more than the punch's), and hurts you; never stuck in you;
//   2 parryable: its next thrust (forced at once) is a monster's melee blow under way (VR_Parry_MeleeMonster: your guard
//     reads it, combat.qc VR_Parry); the mock's guard pose is set and the parries printed, not asserted (the hand's turn
//     did not take in the mock here: the probe, impulse 249, shows the weapon at its rest pose's way);
//   3 its death: the gun it drops carries the bayonet (the same record);
//   4 that gun taken up by your empty main hand (the mock's palm on it, its grip: attach test 79's way);
//   5 the Attach key (impulse 52) takes the bayonet off into your empty off hand;
//   6 a nailgun in the main hand: the Attach key puts the bayonet on it.
// Each `agtest: PASS|FAIL agbayonet ...`; ends on `agtest: test 240 over: P passed, F failed`.
// `vr_agrunt_test 241` (Debug > Tests): a bayonet grunt (vr_agrunt_test_kind's kind) 160 units ahead, hunting you.
// `vr_agrunt_test 242` (agbayonet_strip.sh): the thrust's frame strip: a bayonet grunt 110 units ahead, its AI held; at
//   `scratch1` 0 its target a stand-in on its right as you see it (side on), 1 you (your view); once its gun is up it
//   thrusts, a screenshot at each of VR_AGBY_SHOTS phases (`agbystrip: shot N at S s`); ends `agbystrip: done`.

float vr_agby_case;
float vr_agby_n;          // frames in the step
float vr_agby_s0;         // vr_agp_stabs at the case's start
float vr_agby_d0;         // vr_ag_player_dmg then
float vr_agby_p0;         // vr_parry_count then
float vr_agby_thrust;     // a thrust seen (its act)
float vr_agby_keep1, vr_agby_keep2, vr_agby_keep3, vr_agby_keep4; // the chances put back
entity vr_agby_rec;       // the bayonet gun's record
entity vr_agby_tgt;       // 242: the stand-in
float vr_agby_shot;       // 242: the shots taken
float VR_AGBY_SHOTS = 8;

// 242's shot times (s into the thrust): its aim, the draw back, drawn back, the drive, the blow, held out, coming back.
float(float i) VR_AGBY_ShotAt =
{
    return i == 0 ? 0 : i == 1 ? 0.16 : i == 2 ? 0.31 : i == 3 ? 0.37 : i == 4 ? 0.42 : i == 5 ? 0.49 : i == 6 ? 0.62 : 0.85;
};

void(string xVal) VR_AGBY_Chances =
{
    cvar_set("vr_agrunt_bayonet_chance_easy", xVal);
    cvar_set("vr_agrunt_bayonet_chance_normal", xVal);
    cvar_set("vr_agrunt_bayonet_chance_hard", xVal);
    cvar_set("vr_agrunt_bayonet_chance_nm", xVal);
};

void() VR_AGBY_ChancesBack =
{
    cvar_set("vr_agrunt_bayonet_chance_easy", ftos(vr_agby_keep1));
    cvar_set("vr_agrunt_bayonet_chance_normal", ftos(vr_agby_keep2));
    cvar_set("vr_agrunt_bayonet_chance_hard", ftos(vr_agby_keep3));
    cvar_set("vr_agrunt_bayonet_chance_nm", ftos(vr_agby_keep4));
};

// A grunt with `wid` `dist` ahead, every bayonet chance at `xChance` while it spawns.
entity(float wid, float dist, string xChance) VR_AGBY_Spawn =
{
    vr_agby_keep1 = cvar_hget(cvarh_vr_agrunt_bayonet_chance_easy);
    vr_agby_keep2 = cvar_hget(cvarh_vr_agrunt_bayonet_chance_normal);
    vr_agby_keep3 = cvar_hget(cvarh_vr_agrunt_bayonet_chance_hard);
    vr_agby_keep4 = cvar_hget(cvarh_vr_agrunt_bayonet_chance_nm);
    VR_AGBY_Chances(xChance);
    entity g = VR_AGT_Spawn(wid, dist);
    VR_AGBY_ChancesBack();
    return g;
};

float(entity g) VR_AGBY_Has = { return g && g.vr_ag_prop && VR_Attach_Of(g.vr_ag_prop.weaponinst) == VR_ATT_BAYONET; };

void() VR_AGBY_End =
{
    localcmd("-grabmain\n-graboff\nvr_test_handcontact 1 0\n");
    cvar_set("vr_agrunt_test", "0");
};

void(float xCase) VR_AGBY_To =
{
    vr_agby_case = xCase;
    vr_agby_n = 0;
    vr_agt_until = time + 12;
};

void() VR_AGBY_Frame =
{
    entity p = vr_agt_player;
    entity g = vr_agt_grunt;
    vr_agby_n = vr_agby_n + 1;
    if(vr_agt_step == 0)
    {
        VR_AGPT_Clear();
        vr_agt_step = 1;
        entity a = VR_AGBY_Spawn(WID_SHOTGUN, 140, "1");
        entity b = VR_AGBY_Spawn(WID_AXE, 140, "1");
        entity c = VR_AGBY_Spawn(WID_SHOTGUN, 140, "0");
        VR_AGT_Check(sprintf("agbayonet: chance 1: a shotgun grunt spawns with a bayonet on its gun (kind %g)",
            a.vr_ag_prop ? VR_Attach_Of(a.vr_ag_prop.weaponinst) : -1), VR_AGBY_Has(a));
        VR_AGT_Check("agbayonet: chance 1: an axe grunt has none", b.vr_ag_prop && !VR_AGBY_Has(b));
        VR_AGT_Check("agbayonet: chance 0: a shotgun grunt has none", c.vr_ag_prop && !VR_AGBY_Has(c));
        VR_AGT_Remove(b);
        VR_AGT_Remove(c);
        vr_agt_grunt = g = a;
        vr_agby_rec = a.vr_ag_prop.weaponinst;
        localcmd("vr_mock_hand main 0.25 0.8 -0.05 70 0 0\n"); // (your guard down: the gun at your hip)
        makevectors([0, p.angles_y, 0]);
        setorigin(g, [p.origin_x, p.origin_y, g.origin_z] + v_forward * 60); // (up close: in its shove's reach)
        VR_AGT_Hunt(g);
        vr_agby_s0 = vr_agp_stabs;
        vr_agby_d0 = vr_ag_player_dmg;
        vr_agby_thrust = 0;
        VR_AGBY_To(1);
        return;
    }
    if(time >= vr_agt_until)
    {
        VR_AGT_Print(sprintf("agbayonet: close shoves %g steps %g holds %g, its strikes %g", vr_ag_close_shoves, vr_ag_close_steps,
            vr_ag_close_holds, g.vr_ag_strikes));
        VR_AGT_Check(sprintf("agbayonet: timed out in case %g (act %g, stabs %g, %.0f units off)", vr_agby_case, g.vr_ag_act,
            vr_agp_stabs - vr_agby_s0, vlen(g.origin - p.origin)), FALSE);
        VR_AGBY_End();
        return;
    }
    if(vr_agby_case <= 2 && (!g || g.health <= 0))
    {
        VR_AGT_Check("agbayonet: the grunt is gone", FALSE);
        VR_AGBY_End();
        return;
    }
    if(g.vr_ag_act == VR_AGP_THRUST && !vr_agby_thrust)
    {
        vr_agby_thrust = 1;
    }
    if(vr_agby_case == 1)
    {
        if(vr_agp_stabs <= vr_agby_s0)
        {
            return;
        }
        float dmg = vr_ag_player_dmg - vr_agby_d0;
        VR_AGT_Check(sprintf("agbayonet: up close it thrusts with the bayonet (act seen %g)", vr_agby_thrust), vr_agby_thrust);
        VR_AGT_Check(sprintf("agbayonet: its stab lands on you, %g damage (the punch's %g)", vr_agp_stab_dmg,
            cvar_hget(cvarh_vr_agrunt_melee_dmg_fist)), vr_agp_stab_on == p &&
            vr_agp_stab_dmg == cvar_hget(cvarh_vr_agrunt_melee_dmg_bayonet) && vr_agp_stab_dmg > cvar_hget(cvarh_vr_agrunt_melee_dmg_fist));
        VR_AGT_Check(sprintf("agbayonet: ... and hurts you (%.0f damage counted)", dmg), dmg > 0);
        VR_AGT_Check("agbayonet: ... never stuck in you (nothing of its stuck to you)", !VR_AxeStick_IsStuck(g.vr_ag_prop));
        entity os1 = self;
        self = p;
        VRGiveEntWeapon(p, cVR_MainHand, WID_CROWBAR, 0, 0); // (the meleerules test's guard: the crowbar across)
        W_SetCurrentAmmo();
        self = os1;
        // (your gun across: the guard, the off hand down by your side, off its foregrip; its probe)
        localcmd("vr_mock_hand off -0.35 0.85 0 0 0 0\nvr_mock_hand main 0.15 1.35 -0.35 0 90 0\nwait5\nimpulse 249\n");
        vr_agby_p0 = vr_parry_count;
        VR_AGBY_To(2);
        return;
    }
    if(vr_agby_case == 2)
    {
        if(vr_agby_n < 3 || (vr_agby_s0 >= 0 && g.vr_ag_act))
        {
            return; // (the guard's hand in place; the last thrust over)
        }
        if(vr_agby_s0 >= 0)
        {
            entity os = self;
            self = g;
            VR_AGP_Thrust(); // (its next thrust at once, not after its shove's cool-down)
            self = os;
            vr_agby_s0 = -1; // (forced)
            vr_agby_p0 = vr_parry_count;
            return;
        }
        if(g.vr_ag_act == VR_AGP_THRUST && vr_agby_thrust < 2)
        {
            // (its blow goes the parry's way: a monster's melee blow under way, read by your guard, combat.qc VR_Parry)
            VR_AGT_Check("agbayonet: its thrust is a parryable melee blow (VR_Parry_MeleeMonster)", VR_Parry_MeleeMonster(g));
            vr_agby_thrust = 2;
        }
        if(g.vr_ag_act)
        {
            return;
        }
        // (the mock's guard pose: the hand's turn did not take in this test (the gun and the crowbar kept their rest
        // pose's way: the probe's `along`), so a real parry is not asserted here; his checklist line tries it in VR)
        VR_AGT_Print(sprintf("agbayonet: parries of its thrust in the mock: %g (stab on %s)", vr_parry_count - vr_agby_p0,
            vr_agp_stab_on.classname));
        T_Damage(g, p, p, g.health + 5); // (its death: its gun falls)
        VR_AGBY_To(3);
        return;
    }
    if(vr_agby_case == 3)
    {
        entity w = find(world, classname, "thrown_weapon");
        while(w && w.weaponinst != vr_agby_rec)
        {
            w = find(w, classname, "thrown_weapon");
        }
        if(!w)
        {
            return;
        }
        if(vr_agt_grunt)
        {
            VR_AGT_Check(sprintf("agbayonet: the gun it drops as it dies carries the bayonet (kind %g)", VR_Attach_Of(w.weaponinst)),
                VR_Attach_Of(w.weaponinst) == VR_ATT_BAYONET);
            vr_agt_grunt = world;
            vr_agby_n = 0;
        }
        if(vr_agby_n < 60)
        {
            return; // (lying still first)
        }
        setorigin(p, [w.origin_x, w.origin_y - 30, p.origin_z]);
        p.velocity = '0 0 0';
        VRSetHandEmpty(p, cVR_MainHand);
        VRSetHandEmpty(p, cVR_OffHand);
        VR_AGBY_To(4);
        return;
    }
    if(vr_agby_case == 4)
    {
        if(vr_agby_n <= 12)
        {
            if(vr_agby_n % 3 == 1)
            {
                localcmd("vr_mock_hand_to main weaponpalm 0.5\n");
            }
            if(vr_agby_n == 12)
            {
                localcmd("vr_test_handcontact 1 1\n+grabmain\n"); // (attach test 79's pick-up: its grip pressed there)
            }
            return;
        }
        if(VRGetEntWeaponInst(p, cVR_MainHand) != vr_agby_rec && vr_agby_n < 120)
        {
            return;
        }
        VR_AGT_Check(sprintf("agbayonet: your hand takes it up: the same record, the bayonet on it (weapon %g)",
            VRGetEntWeapon(p, cVR_MainHand)), VRGetEntWeaponInst(p, cVR_MainHand) == vr_agby_rec && vr_agby_rec.wi_attach == VR_ATT_BAYONET);
        // (the Attach key, the off hand empty: off into it, its grip held so it keeps it, as you would)
        localcmd("vr_test_handcontact 1 0\n+graboff\nwait2\nimpulse 52\n");
        VR_AGBY_To(5);
        return;
    }
    if(vr_agby_case == 5)
    {
        if(vr_agby_n < 8)
        {
            return;
        }
        entity c5 = VR_Carry_Held(p, cVR_OffHand);
        VR_AGT_Check(sprintf("agbayonet: the Attach key takes the bayonet off into your off hand (on %g; off hand %s, weapon %g; main %g)",
            vr_agby_rec.wi_attach, c5.classname, VRGetEntWeapon(p, cVR_OffHand), VRGetEntWeapon(p, cVR_MainHand)),
            vr_agby_rec.wi_attach == 0 && c5 != world && c5.classname == "vr_bayonet");
        entity os5 = self;
        self = p;
        VRGiveEntWeapon(p, cVR_MainHand, WID_NAILGUN, 0, 0);
        W_SetCurrentAmmo();
        self = os5;
        localcmd("impulse 52\n");
        VR_AGBY_To(6);
        return;
    }
    if(vr_agby_case == 6)
    {
        if(vr_agby_n < 8)
        {
            return;
        }
        entity r6 = VRGetEntWeaponInst(p, cVR_MainHand);
        VR_AGT_Check(sprintf("agbayonet: ... and on a nailgun (weapon %g, kind %g, the off hand empty %g)", VRGetEntWeapon(p, cVR_MainHand),
            VR_Attach_Of(r6), VR_Carry_Held(p, cVR_OffHand) == world), VRGetEntWeapon(p, cVR_MainHand) == WID_NAILGUN &&
            VR_Attach_Of(r6) == VR_ATT_BAYONET && VR_Carry_Held(p, cVR_OffHand) == world);
        VR_AGBY_End();
    }
};

// 241: a bayonet grunt to fight (Debug > Tests).
void() VR_AGBY_SpawnOne =
{
    VR_AGPT_Clear();
    vr_agt_grunt = VR_AGBY_Spawn(WID_SHOTGUN, 160, "1");
    VR_AGT_Hunt(vr_agt_grunt);
    VR_AGT_Print(sprintf("agbayonet: a %s with a bayonet (%g) 160 units ahead, hunting you", vr_agt_grunt.classname,
        VR_AGBY_Has(vr_agt_grunt)));
    cvar_set("vr_agrunt_test", "0");
};

// 242: the thrust's frame strip.
void() VR_AGBY_StripFrame =
{
    entity p = vr_agt_player;
    entity g = vr_agt_grunt;
    float side = cvar_hget(cvarh_scratch1) == 0;
    if(vr_agt_step == 0)
    {
        VR_AGPT_Clear();
        vr_agt_grunt = g = VR_AGBY_Spawn(WID_SHOTGUN, 110, "1");
        if(!vr_agby_tgt)
        {
            vr_agby_tgt = spawn();
        }
        makevectors('0 1 0' * p.angles_y);
        setorigin(vr_agby_tgt, g.origin + v_right * 60 + '0 0 6');
        setsize(vr_agby_tgt, '-8 -8 -24', '8 8 32');
        vr_agby_shot = 0;
        vr_agt_until = time + 1.2; // (its gun up, aimed at its target)
        vr_agt_step = 1;
        return;
    }
    if(!g || g.health <= 0)
    {
        VR_AGT_Print("agbystrip: the grunt is gone");
        VR_AGT_Print("agbystrip: done");
        cvar_set("vr_agrunt_test", "0");
        return;
    }
    entity t = side ? vr_agby_tgt : p;
    if(vr_agt_step == 1)
    {
        g.enemy = t;
        g.nextthink = time + 1;
        g.angles_y = vectoyaw(t.origin - g.origin);
        makevectors([0, g.angles_y, 0]);
        g.vr_ag_aim = v_forward; // (aimed at it: the thrust's start)
        if(time < vr_agt_until)
        {
            return;
        }
        entity os = self;
        self = g;
        VR_AGP_Thrust();
        self = os;
        vr_agt_step = 2;
    }
    float s = time - g.vr_ag_act_at;
    if(vr_agby_shot < VR_AGBY_SHOTS && s >= VR_AGBY_ShotAt(vr_agby_shot))
    {
        VR_AGT_Print(sprintf("agbystrip: shot %g at %.2f s (act %g, out %.1f)", vr_agby_shot, s, g.vr_ag_act, vr_agp_thrust_out));
        localcmd("screenshot\n");
        vr_agby_shot = vr_agby_shot + 1;
    }
    if(vr_agby_shot >= VR_AGBY_SHOTS)
    {
        g.think = SUB_Null; // (held after: nothing more of its AI)
        g.nextthink = -1;
        VR_AGT_Print("agbystrip: done");
        cvar_set("vr_agrunt_test", "0");
    }
};

// 243 / 244 (Debug > Tests > Bayonet Thrust Loop; the Rig Studio's Bayonet Thrust timeline; thrusttune): a bayonet grunt
// (vr_agrunt_test_kind's kind) 110 units ahead thrusting on a loop, harmless (no blow dealt), its AI held, put back on
// its spot before each: 243 at a dummy on its right as you see it (side on), 244 at you. Its keys and the tunables
// (vr_agrunt_thrust_*) are read each frame: edit them and watch (vr_slowmo for slow motion). 245 stops it (the grunt and
// the dummy removed). `scratch2` N > 0 (the check, thrusttune_loop.sh): it stops itself after N thrusts and ends on
// `agtest: agbyloop: P passed, F failed` (each thrust seen to draw back, extend past 10 units, and come back to its spot).
float vr_agby_loops;       // thrusts begun
float vr_agby_next;        // the next one's time
float vr_agby_min;         // this thrust's least and most `out` (vr_agp_thrust_out)
float vr_agby_max;
vector vr_agby_home;       // its spot
entity vr_agby_lg;         // the looping grunt
void() VR_AGBY_LoopStop =
{
    if(vr_agt_grunt && vr_agt_grunt == vr_agby_lg)
    {
        VR_AGT_Remove(vr_agby_lg); // (the loop's grunt only: the map's own kept)
        vr_agby_lg = world;
    }
    if(vr_agby_tgt)
    {
        remove(vr_agby_tgt);
        vr_agby_tgt = world;
    }
    VR_AGT_Print("agbyloop: stopped");
    cvar_set("vr_agrunt_test", "0");
};

void(float atYou) VR_AGBY_LoopFrame =
{
    entity p = vr_agt_player;
    entity g = vr_agt_grunt;
    if(vr_agt_step == 0 || !g || g.health <= 0 || g != vr_agby_lg)
    {
        if(vr_agby_lg && vr_agby_lg.health > 0)
        {
            VR_AGT_Remove(vr_agby_lg); // (a loop before: its grunt only, the map's own kept)
        }
        vr_agt_grunt = g = VR_AGBY_Spawn(WID_SHOTGUN, 110, "1");
        vr_agby_lg = g;
        vr_agby_min = 999;
        vr_agby_home = g.origin;
        if(!vr_agby_tgt)
        {
            vr_agby_tgt = spawn();
            vr_agby_tgt.classname = "vr_agby_dummy";
        }
        makevectors('0 1 0' * p.angles_y);
        setmodel(vr_agby_tgt, atYou ? "" : "progs/player.mdl");
        setorigin(vr_agby_tgt, g.origin + v_right * 60);
        setsize(vr_agby_tgt, '-8 -8 -24', '8 8 32');
        vr_agby_tgt.angles_y = vectoyaw(g.origin - vr_agby_tgt.origin);
        vr_agby_loops = 0;
        vr_agby_next = time + 1.2; // (its gun up, aimed at its target)
        vr_agt_step = 1;
        VR_AGT_Print(sprintf("agbyloop: a %s with a bayonet (%g) thrusting on a loop at %s (vr_agrunt_test 245 stops it)",
            g.classname, VR_AGBY_Has(g), atYou ? "you" : "a dummy, side on"));
        if(cvar_hget(cvarh_vr_agrunt_freeze))
        {
            VR_AGT_Print("agbyloop: Hold Still (vr_agrunt_freeze) is on: it stands frozen until it is off");
        }
        return;
    }
    entity t = atYou ? p : vr_agby_tgt;
    g.enemy = t;
    if(g.vr_ag_act == VR_AGP_THRUST)
    {
        vr_agby_min = min(vr_agby_min, vr_agp_thrust_out);
        vr_agby_max = max(vr_agby_max, vr_agp_thrust_out);
        return;
    }
    // (between thrusts: its AI held, back on its spot, facing its target, its gun at it)
    g.nextthink = time + 1;
    if(vlen(g.origin - vr_agby_home) > 0.5)
    {
        setorigin(g, vr_agby_home);
    }
    g.angles_y = vectoyaw(t.origin - g.origin);
    makevectors([0, g.angles_y, 0]);
    g.vr_ag_aim = v_forward;
    if(vr_agby_loops > 0 && vr_agby_min < 999)
    {
        // (the thrust just over: drawn back, out past 10 units, back at its aim)
        float ok = vr_agby_min < -1 && vr_agby_max > 10 && fabs(vr_agp_thrust_out) < 1;
        VR_Test_Count(ok);
        VR_AGT_Print(sprintf("agbyloop: thrust %g %s: out %.1f .. %.1f", vr_agby_loops, ok ? "PASS" : "FAIL", vr_agby_min,
            vr_agby_max));
        vr_agby_min = 999;
        float most = cvar_hget(cvarh_scratch2);
        if(most > 0 && vr_agby_loops >= most)
        {
            VR_Test_VerdictPart("agbyloop:");
            VR_AGBY_LoopStop();
            return;
        }
    }
    if(time < vr_agby_next)
    {
        return;
    }
    entity os = self;
    self = g;
    VR_AGP_Thrust();
    self.vr_ag_act_hit = 2; // (no blow dealt: harmless, at you too)
    self = os;
    vr_agby_loops = vr_agby_loops + 1;
    vr_agby_min = 0;
    vr_agby_max = 0;
    vr_agby_next = time + VR_AGP_Length(g) + 0.8;
};
#endif
