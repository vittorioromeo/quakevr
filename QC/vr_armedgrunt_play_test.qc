#ifdef QVR_TESTS
//
//
//
// ----------------------------------------------------------------------------
// vr_armedgrunt_play_test.qc -- the armed grunts' gameplay tests (vr_armedgrunt_play.qc; archive/ROUND22.md, "Armed grunts:
// gameplay"). `vr_agrunt_test N` (20..39), in an open map (vrtesthall), the player kept alive (VR_AGTest_Frame):
// - 20: ragdolls: a grunt and an armed grunt side by side, killed (corpses), then knocked down alive (active ragdolls):
//   each shot at its torso with pellets: `agplay: rag <who> <state>: traced <classname>, health <h0> -> <h1>, gib <g>`
//   and PASS when the armed grunt takes the shots as the grunt does.
// ----------------------------------------------------------------------------

entity vr_agpt_a;  // the plain grunt
entity vr_agpt_b;  // the armed grunt
float vr_agpt_h0a;
float vr_agpt_h0b;

void(string s) VR_AGPT_Print = { bprint(sprintf("agplay: %s\n", s)); };

// Every grunt (armed or not) and every weapon lying about goes (each test's start).
void() VR_AGPT_Clear =
{
    VR_AGT_ClearWeapons();
    entity e = find(world, classname, VR_AGT_Classname());
    while(e)
    {
        entity n = find(e, classname, VR_AGT_Classname());
        VR_AGT_Remove(e);
        e = n;
    }
};

// A plain grunt `dist` ahead, `side` units to the right, facing the player.
entity(float dist, float side) VR_AGPT_Grunt =
{
    entity p = vr_agt_player;
    makevectors(p.angles);
    vector fw = v_forward;
    fw_z = 0;
    fw = normalize(fw);
    vector rt = v_right;
    rt_z = 0;
    vector at = p.origin + fw * dist + normalize(rt) * side;
    entity oldself = self;
    self = spawn();
    setorigin(self, at);
    self.angles_y = vectoyaw(p.origin - at);
    VR_AM_Row(VR_AGT_Kind()); // (the test's armed monster's own monster)
    self.classname = vr_am_classname;
    vr_am_spawn();
    entity g = self;
    self = oldself;
    return g;
};

// Pellets at e's torso (`n` of them), from 40 units off it along the first way whose line meets e itself (above, then
// eight ways round and up): what the line meets first.
string(entity e, float n) VR_AGPT_Shoot =
{
    entity p = vr_agt_player;
    vector at = isragdoll(e) ? limbplace(e, 1, 3) : e.origin + '0 0 10';
    if(at == '0 0 0') { at = e.origin + '0 0 4'; }
    vector from = at + '0 0 40';
    vector dir = '0 0 -1';
    float k;
    for(k = 0; k < 9; k++)
    {
        if(k > 0)
        {
            makevectors('0 1 0' * k * 45);
            from = at + normalize(v_forward + '0 0 0.7') * 40;
        }
        dir = normalize(at - from);
        traceline(from, at + dir * 32, MOVE_HITGIBS | MOVE_HITMODEL, p);
        if(trace_ent == e)
        {
            break;
        }
    }
    string what = trace_ent.classname;
    entity oldself = self;
    self = p;
    VR_Hit_Begin(QVR_HITKIND_SHOT, cVR_MainHand, '0 0 0', dir);
    vr_tracer_hand = cVR_MainHand;
    vr_tracer_from = from;
    FireBulletsImpl(n, dir, '0 0 0', from, 2048, FALSE);
    VR_Hit_End();
    self = oldself;
    return what;
};

void() VR_AGPT_Ragdoll =
{
    entity p = vr_agt_player;
    if(vr_agt_step == 0)
    {
        VR_AGPT_Clear();
        p.flags = p.flags | FL_NOTARGET;
        cvar_set("vr_agrunt_repl", "0"); // (its grunt a plain one, not its armed replacement)
        vr_agpt_a = VR_AGPT_Grunt(160, -50);
        makevectors(p.angles);
        p.angles_y = p.angles_y - 17;
        vr_agpt_b = VR_AGT_Spawn(WID_SHOTGUN, 168);
        p.angles_y = p.angles_y + 17;
        vr_agt_step = 1;
        vr_agt_until = time + 0.5;
        return;
    }
    if(time < vr_agt_until) { return; }
    entity a = vr_agpt_a;
    entity b = vr_agpt_b;
    if(vr_agt_step == 1 || vr_agt_step == 4) // the alive ones knocked down (4: their corpses next)
    {
        if(vr_agt_step == 1)
        {
            VR_Knockdown_Start(a);
            VR_Knockdown_Start(b);
            VR_AGPT_Print(sprintf("rag knockdown: grunt %g (rag %g), armed %g (rag %g)", a.vr_knockdown, isragdoll(a),
                b.vr_knockdown, isragdoll(b)));
        }
        else
        {
            T_Damage(a, p, p, a.health + 1);
            T_Damage(b, p, p, b.health + 1);
        }
        vr_agt_step = vr_agt_step + 1;
        vr_agt_until = time + (vr_agt_step == 2 ? 0.4 : 2.5);
        return;
    }
    if(vr_agt_step == 2 || vr_agt_step == 5)
    {
        VR_AGT_ClearWeapons(); // (the armed one's gun, lying on it, would take the pellets)
        vr_agpt_h0a = vr_agt_step == 2 ? a.health : a.vr_corpse_hp;
        vr_agpt_h0b = vr_agt_step == 2 ? b.health : b.vr_corpse_hp;
        string ta = VR_AGPT_Shoot(a, 2);
        string tb = VR_AGPT_Shoot(b, 2);
        VR_AGPT_Print(sprintf("rag shots (%s): grunt traced %s, armed traced %s", vr_agt_step == 2 ? "alive" : "corpse", ta, tb));
        VR_AGPT_Print(sprintf("rag state: armed corpse %g dying %g hp %g take %g solid %g, grunt corpse %g hp %g", b.vr_corpse, b.vr_corpse_dying, b.vr_corpse_hp, b.takedamage, b.solid, a.vr_corpse, a.vr_corpse_hp));
        vr_agt_step = vr_agt_step + 1;
        vr_agt_until = time + 0.3;
        return;
    }
    if(vr_agt_step == 3 || vr_agt_step == 6)
    {
        string st = vr_agt_step == 3 ? "alive" : "corpse";
        float da = vr_agpt_h0a - a.health;
        float db = vr_agpt_h0b - b.health;
        if(vr_agt_step == 6)
        {
            da = vr_agpt_h0a - a.vr_corpse_hp;
            db = vr_agpt_h0b - b.vr_corpse_hp;
        }
        VR_AGPT_Print(sprintf("rag %s: grunt health %g -> %g rag %g, armed %g -> %g rag %g", st, vr_agpt_h0a, a.health,
            isragdoll(a), vr_agpt_h0b, b.health, isragdoll(b)));
        VR_AGT_Check(sprintf("rag %s: the armed grunt takes the shots as the grunt (%g, %g):", st, da, db), db > 0 && da > 0);
        if(vr_agt_step == 3)
        {
            vr_agt_step = 4;
            vr_agt_until = time + 0.1;
            return;
        }
        // Gibbed: a big blast on each corpse.
        T_Damage(a, p, p, 200);
        T_Damage(b, p, p, 200);
        float ga = a.model != "progs/soldier.mdl";
        float gb = b.model != "progs/vrgrunt.mdl";
        VR_AGT_Check(sprintf("rag gib: grunt %s (%s), armed %s (%s):", ga ? "gibbed" : "whole", a.model,
            gb ? "gibbed" : "whole", b.model), ga && gb);
        p.flags = p.flags - (p.flags & FL_NOTARGET);
        cvar_set("vr_agrunt_test", "0");
    }
};

// The player's main hand emptied (the tug's and the yank's hand).
void(entity p) VR_AGPT_EmptyHand =
{
    p.weapon = WID_FIST;
    p.weaponinst = world;
    p.weaponflags = 0;
};

// The grunt moved so its weapon is at the player's main hand.
void(entity g, entity p) VR_AGPT_ToHand =
{
    vector off = p.handpos - g.vr_ag_prop.origin;
    off_z = 0;
    setorigin(g, g.origin + off);
    VR_AG_PlaceProp(g, g.vr_ag_prop);
};

// A weapon `wid` lying at `at` (stay: held there, not falling).
entity(float wid, vector at, float stay) VR_AGPT_Weapon =
{
    entity oldself = self;
    self = spawn();
    setorigin(self, vr_agt_player.origin + '0 0 8');
    self.weapon = wid;
    VR_AM_Spawn(VR_AGT_Kind());
    entity src = self;
    self = oldself;
    entity w = VR_AG_DropHeld(src, '0 0 0');
    VR_AGT_Remove(src);
    setorigin(w, at);
    w.velocity = '0 0 0';
    w.vr_ag_knock_at = 0; // (a weapon of the test's, not one knocked out of a hand just now: VR_AG_DropHeld's stamp keeps those off VR_AG_WeaponStruck)
    if(stay)
    {
        w.movetype = MOVETYPE_NONE;
    }
    return w;
};

// Test 21: its body in the tug (his note 2026-11-01 23:07: "They feel too static ... move their torso a bit ... flail the
// other arm a little bit"). A shotgun grunt 60 ahead grabbed at its gun by your still main hand, a steady pull of 0.6 of
// its break force read (vr_ag_tug_test_force; its impulse out of reach: it holds on); 0.5 s to ease in, then 1.5 s
// measured on its ragdoll: its chest's middle and its free arm's end from its pelvis (their spread over the time), and
// its chest's lean away from you. Phase 0 Torso Sway and Free Arm Flail 1 (the defaults), phase 1 both 0: with them on
// the torso and the free arm move clearly more, and it leans back; with both 0 they hardly move. Ends on
// `agtest: test 21 over: P passed, F failed`.
float vr_agpt_sw_ph;       // the phase (0 sliders on, 1 off)
float vr_agpt_sw_keep_s;   // vr_agrunt_tug_sway, vr_agrunt_tug_flail as they were
float vr_agpt_sw_keep_f;
float vr_agpt_sw_chest;    // its chest's part (the free arm's upper arm hangs from it), its free arm's end part
float vr_agpt_sw_free;
float vr_agpt_sw_n;        // samples, its lean away from you summed (units)
float vr_agpt_sw_lean;
vector vr_agpt_sw_clo;     // its chest's place from its pelvis: least and most of each axis,
vector vr_agpt_sw_chi;
vector vr_agpt_sw_flo;     // ... its free arm's end's
vector vr_agpt_sw_fhi;
float vr_agpt_sw_torso0, vr_agpt_sw_torso1; // the chest's spread (units), the free hand's, the mean lean: phase 0, 1
float vr_agpt_sw_hand0, vr_agpt_sw_hand1;
float vr_agpt_sw_lean0, vr_agpt_sw_lean1;

void() VR_AGPT_TugSway =
{
    entity p = vr_agt_player;
    entity g = vr_agt_grunt;
    p.flags = p.flags | FL_GODMODE | FL_NOTARGET;
    if(vr_agt_step == 0)
    {
        if(vr_agpt_sw_ph == 0)
        {
            VR_AGT_NeedsDrawn();
            vr_agpt_sw_keep_s = cvar_hget(cvarh_vr_agrunt_tug_sway);
            vr_agpt_sw_keep_f = cvar_hget(cvarh_vr_agrunt_tug_flail);
            vr_agpt_h0b = cvar_hget(cvarh_vr_agrunt_tug_break_impulse);
            cvar_set("vr_agrunt_tug_break_impulse", "100000"); // (never pulled out: it holds on while measured)
        }
        cvar_set("vr_agrunt_tug_sway", vr_agpt_sw_ph == 0 ? "1" : "0");
        cvar_set("vr_agrunt_tug_flail", vr_agpt_sw_ph == 0 ? "1" : "0");
        VR_AGPT_Clear();
        VR_AGPT_EmptyHand(p);
        cvar_set("vr_mock_hand_lift", "0");
        cvar_set("vr_mock_hand_pull", "0");
        cvar_set("vr_agrunt_disarm_yank", "0"); // (the test's own grab)
        vr_agt_grunt = VR_AGT_Spawn(WID_SHOTGUN, 60);
        vr_agt_step = 1;
        vr_agt_until = time + 1;
        return;
    }
    if(time < vr_agt_until && vr_agt_step != 4) { return; }
    if(vr_agt_step == 1)
    {
        VR_AGT_Hunt(g);
        VR_AGT_HandToHeight(p, g.vr_ag_prop.origin_z);
        vr_agt_step = 2;
        vr_agt_until = time + 0.3;
        return;
    }
    if(vr_agt_step == 2)
    {
        cvar_set("vr_agrunt_disarm_yank", "1");
        VR_AGPT_GrabRag(g, p);
        vr_ag_tug_test_force = 0.6 * cvar_hget(cvarh_vr_agrunt_tug_break_force);
        vr_agpt_sw_free = ragdolltug(g, p, cVR_MainHand, 11);
        vr_agpt_sw_chest = vr_agpt_sw_free >= 0 ? ragdolllimbs(g, 5, ragdolllimbs(g, 5, vr_agpt_sw_free)) : -1;
        VR_AGT_Check(sprintf("tugsway %g: begun: tug %g, standing %g, its free arm's end part %g, its chest part %g",
            vr_agpt_sw_ph, g.vr_ag_tug_pl == p, g.vr_kd_stagger, vr_agpt_sw_free, vr_agpt_sw_chest),
            g.vr_ag_tug_pl == p && vr_agpt_sw_free > 0 && vr_agpt_sw_chest > 0);
        vr_agpt_sw_n = 0;
        vr_agpt_sw_lean = 0;
        vr_agt_step = 3;
        vr_agt_until = time + 0.5; // (eased in)
        return;
    }
    vector pel = ragdollpoint(g, 0, '0 0 0', 2);
    vector c = ragdollpoint(g, vr_agpt_sw_chest, '0 0 0', 2) - pel;
    vector f = ragdollpoint(g, vr_agpt_sw_free, '0 0 0', 2) - pel;
    if(vr_agt_step == 3)
    {
        vr_agpt_sw_clo = c;
        vr_agpt_sw_chi = c;
        vr_agpt_sw_flo = f;
        vr_agpt_sw_fhi = f;
        vr_agt_clip = time;
        vr_agt_step = 4;
        vr_agt_until = time + 1.5;
    }
    vector away = g.origin - p.origin;
    away_z = 0;
    vr_agpt_sw_lean = vr_agpt_sw_lean + c * normalize(away);
    vr_agpt_sw_n = vr_agpt_sw_n + 1;
    vr_agpt_sw_clo = [min(vr_agpt_sw_clo_x, c_x), min(vr_agpt_sw_clo_y, c_y), min(vr_agpt_sw_clo_z, c_z)];
    vr_agpt_sw_chi = [max(vr_agpt_sw_chi_x, c_x), max(vr_agpt_sw_chi_y, c_y), max(vr_agpt_sw_chi_z, c_z)];
    vr_agpt_sw_flo = [min(vr_agpt_sw_flo_x, f_x), min(vr_agpt_sw_flo_y, f_y), min(vr_agpt_sw_flo_z, f_z)];
    vr_agpt_sw_fhi = [max(vr_agpt_sw_fhi_x, f_x), max(vr_agpt_sw_fhi_y, f_y), max(vr_agpt_sw_fhi_z, f_z)];
    if(g.vr_ag_tug_pl == p && time < vr_agt_until) { return; }
    float torso = vlen(vr_agpt_sw_chi - vr_agpt_sw_clo);
    float hand = vlen(vr_agpt_sw_fhi - vr_agpt_sw_flo);
    float lean = vr_agpt_sw_lean / max(1, vr_agpt_sw_n);
    VR_AGT_Check(sprintf("tugsway %g (sway and flail %g): the tug held %.2f s: its chest moved %.2f units, its free hand %.2f, "
        "its chest %.2f units away from you over its pelvis (the tug: %s)", vr_agpt_sw_ph, cvar_hget(cvarh_vr_agrunt_tug_sway),
        time - vr_agt_clip, torso, hand, lean, g.vr_ag_tug_pl ? "on" : vr_ag_tug_why),
        g.vr_ag_tug_pl == p && time - vr_agt_clip >= 1.49);
    vr_ag_tug_test_force = 0;
    if(g.vr_ag_tug_pl)
    {
        VR_AG_TugEnd(g, FALSE, "the test's end");
    }
    VR_AGT_Remove(g);
    vr_agt_grunt = world;
    if(vr_agpt_sw_ph == 0)
    {
        vr_agpt_sw_torso0 = torso;
        vr_agpt_sw_hand0 = hand;
        vr_agpt_sw_lean0 = lean;
        vr_agpt_sw_ph = 1;
        vr_agt_step = 0;
        return;
    }
    vr_agpt_sw_torso1 = torso;
    vr_agpt_sw_hand1 = hand;
    vr_agpt_sw_lean1 = lean;
    // (Both 0, a plain tug: its body still stirs a little with the hold's pull, about 1.6 units at its chest and 2 at its
    // free hand over the 1.5 s; the sliders' motion is measured against that.)
    VR_AGT_Check(sprintf("tugsway: Torso Sway 1 leans its chest %.2f units further back than 0 (%.2f, %.2f), moving %.2f "
        "(0: %.2f)", vr_agpt_sw_lean0 - vr_agpt_sw_lean1, vr_agpt_sw_lean0, vr_agpt_sw_lean1, vr_agpt_sw_torso0,
        vr_agpt_sw_torso1), vr_agpt_sw_lean0 > vr_agpt_sw_lean1 + 0.5 && vr_agpt_sw_torso0 > vr_agpt_sw_torso1);
    VR_AGT_Check(sprintf("tugsway: Free Arm Flail 1 moves its free hand %.2f units (0: %.2f)", vr_agpt_sw_hand0,
        vr_agpt_sw_hand1), vr_agpt_sw_hand0 >= max(vr_agpt_sw_hand1 + 2, 1.5 * vr_agpt_sw_hand1));
    VR_AGT_Check(sprintf("tugsway: both 0: no lean, its chest and free hand only the plain tug's stir (%.2f, %.2f units)",
        vr_agpt_sw_torso1, vr_agpt_sw_hand1), vr_agpt_sw_torso1 < 2.5 && vr_agpt_sw_hand1 < 3);
    cvar_set("vr_agrunt_tug_sway", ftos(vr_agpt_sw_keep_s));
    cvar_set("vr_agrunt_tug_flail", ftos(vr_agpt_sw_keep_f));
    cvar_set("vr_agrunt_tug_break_impulse", ftos(vr_agpt_h0b));
    cvar_set("vr_mock_hand_lift", "0");
    VR_AGPT_Clear();
    p.flags = p.flags - (p.flags & (FL_GODMODE | FL_NOTARGET));
    vr_agpt_sw_ph = 0;
    vr_agt_step = 0;
    cvar_set("vr_agrunt_test", "0");
};

// ----------------------------------------------------------------------------
// Tests 31..35 (archive/ROUND22.md, "Armed monsters: the physical tug, disarms, pickups, parries")
// ----------------------------------------------------------------------------

float vr_agpt_d0;   // VR_AGPT_Watch's: its distance to you,
float vr_agpt_s0;   // ... its blows, its pickups, your damage from it then
float vr_agpt_k0;
float vr_agpt_dmg0;
float vr_agpt_path; // test 33's disarm path
float vr_agpt_t0;
float vr_agpt_seen;   // test 35: your damage counted so far
float vr_agpt_m0;   // test 34's: the most the weapon moved before its hand closed
float vr_agpt_n0;   // test 35's: weapon index,
float VR_AGPT_PARRY_BLOWS = 6; // ... each case's landed blows that give the next one its time,
float vr_agpt_actat;   // ... its swing last seen begin (its vr_ag_act_at),
vector vr_agpt_porg;   // ... where you stood at its start,
float vr_agpt_kmask;   // ... the swing kinds seen land (bit 1 << kind) and where their blades were (the grunt's frame)
vector vr_agpt_kl0, vr_agpt_kl1, vr_agpt_kl2, vr_agpt_kl3, vr_agpt_kl4;
float vr_agpt_grip0;   // ... your vr_weapon_grip_mode before it (as it was again at the end),
float vr_agpt_gripset; // ... 1 while it holds vr_weapon_grip_mode at 1
float vr_agpt_keep_scale; // test 38's: vr_agrunt_tug_downed_scale before (0 during: the down grab at once)
float vr_agpt_th;      // tests 31 with scratch4 (the drawn hand on the weapon): before the grab, its stage

void(entity g) VR_AGPT_Watch =
{
    vr_agpt_d0 = vlen(g.origin - vr_agt_player.origin);
    vr_agpt_s0 = g.vr_ag_strikes;
    vr_agpt_k0 = g.vr_ag_pickups;
    vr_agpt_dmg0 = vr_ag_player_dmg;
};

// What it did since VR_AGPT_Watch ("": nothing: frozen).
string(entity g) VR_AGPT_Active =
{
    if(g.vr_ag_pickups > vr_agpt_k0) { return "took a weapon up"; }
    if(g.vr_ag_strikes > vr_agpt_s0) { return "struck"; }
    if(vr_ag_player_dmg > vr_agpt_dmg0) { return "hurt you"; }
    if(g.vr_ag_seek) { return sprintf("going for %s", g.vr_ag_seek.netname); }
    if(vlen(g.origin - vr_agt_player.origin) < vr_agpt_d0 - 24) { return "closing in"; }
    return "";
};

// The grunt grabbed by your main hand at its weapon (the physical tug).
void(entity g, entity p) VR_AGPT_GrabRag =
{
    if(g.vr_ag_tug_pl || !g.vr_ag_prop)
    {
        return; // (the held grab's touch began it already)
    }
    VR_AGPT_ToHand(g, p);
    VR_AG_GrabBy(g, p, cVR_MainHand);
};

// Tests 31, 32: the tug. 31: grabbed, it stands (an active ragdoll), holding on with
// your hand still; your hand drawn back (vr_mock_hand_pull) tears the shotgun out of its hand: yours, it staggers a
// moment and is up, then fights unarmed within 2 s. 32: you let go early: it keeps it, up again, and fights.
// (scratch1 1: unbreakable, for the eyeshot of the standing tug.)
void() VR_AGPT_RagTug =
{
    entity p = vr_agt_player;
    entity g = vr_agt_grunt;
    float t = cvar_hget(cvarh_vr_agrunt_test);
    if(vr_agt_step == 0)
    {
        VR_AGPT_Clear();
        VR_AGPT_EmptyHand(p);
        cvar_set("vr_mock_hand_lift", "0");
        cvar_set("vr_mock_hand_pull", "0");
        vr_agpt_th = 0;
        vr_agpt_h0a = cvar_hget(cvarh_vr_agrunt_tug_break_force);
        vr_agpt_h0b = cvar_hget(cvarh_vr_agrunt_tug_break_impulse);
        cvar_set("vr_agrunt_disarm_yank", "0"); // (the held grab's touch not before its hand is placed: step 2)
        if(cvar_hget(cvarh_scratch1) > 0)
        {
            cvar_set("vr_agrunt_tug_break_force", "100000");
            cvar_set("vr_agrunt_tug_break_impulse", "100000");
        }
        vr_agt_grunt = VR_AGT_Spawn(WID_SHOTGUN, 60);
        vr_agt_step = 1;
        vr_agt_until = time + 1;
        return;
    }
    if(g.vr_ag_tug_pl && cvar_hget(cvarh_developer) && floor(time * 4) != floor((time - frametime) * 4))
    {
        VR_AGT_Print(sprintf("ragtug %.2f s: %.0f N (joint %.0f, stretch %.0f), impulse %.0f, its hand %.1f from yours, standing %g",
            time - g.vr_ag_tug_since, vr_ag_tug_force, vr_ag_tug_fjoint, vr_ag_tug_fstretch, g.vr_ag_tug_imp,
            ragdollreach(p, cVR_MainHand), g.vr_kd_stagger));
        if(g.vr_ag_prop) { VR_AGT_Print(sprintf("  weapon minus hand %v, grunt minus you %v", g.vr_ag_prop.origin - p.handpos, g.origin - p.origin)); }
    }
    // (scratch4 1 or more: the drawn hand on the weapon every 0.1 s: vr_ragdoll_hand_probe's tug line.)
    if(g.vr_ag_tug_pl && cvar_hget(cvarh_scratch4) >= 1 && floor(time * 10) != floor((time - frametime) * 10))
    {
        VR_AGT_Print(sprintf("tughand %.2f s: hand pull %.2f m, you %.1f from it", time - g.vr_ag_tug_since,
            cvar_hget(cvarh_vr_mock_hand_pull), vlen(g.origin - p.origin)));
        localcmd("vr_ragdoll_hand_probe\n");
        if(floor((time - g.vr_ag_tug_since) * 10) == 10 || floor((time - g.vr_ag_tug_since) * 10) == 25)
        {
            cvar_set("vr_eyeshot", "1"); // (the eyes at 1 s and 2.5 s into the tug)
        }
    }
    if(time < vr_agt_until && vr_agt_step != 4 && vr_agt_step != 6) { return; }
    if(vr_agt_step == 1)
    {
        VR_AGT_Hunt(g);
        VR_AGT_HandToHeight(p, g.vr_ag_prop.origin_z);
        vr_agt_step = 2;
        vr_agt_until = time + 0.3;
        return;
    }
    if(vr_agt_step == 2)
    {
        cvar_set("vr_agrunt_disarm_yank", "1");
        if(cvar_hget(cvarh_scratch4) >= 1 && vr_agpt_th < 2)
        {
            // (scratch4: the weapon put at the hand, then 0.3 s on its drawn place against the server's, and the eyes)
            if(vr_agpt_th == 0)
            {
                VR_AGPT_ToHand(g, p);
            }
            else
            {
                localcmd("vr_agrunt_weapon_probe\n");
                cvar_set("vr_eyeshot", "1");
            }
            vr_agpt_th = vr_agpt_th + 1;
            vr_agt_until = time + 0.3;
            return;
        }
        if(cvar_hget(cvarh_scratch4) >= 1)
        {
            VR_AGT_Print(sprintf("tughand grab: weapon minus hand %v, hand minus grunt %v", g.vr_ag_prop.origin - p.handpos,
                p.handpos - g.origin));
        }
        VR_AGPT_GrabRag(g, p);
        VR_AGT_Check(sprintf("ragtug begun: tug %g, ragdoll %g, standing %g:", g.vr_ag_tug_pl != world,
            isragdoll(g), g.vr_kd_stagger), g.vr_ag_tug_pl == p && isragdoll(g));
        vr_agt_step = 3;
        vr_agt_until = time + (cvar_hget(cvarh_scratch1) == 2 ? 3 : 1); // (scratch1 2: unbreakable, held still 3 s: the still hold's peak)
        return;
    }
    if(vr_agt_step == 3) // held still 1 s: it holds on, standing
    {
        VR_AGT_Check(sprintf("ragtug still 1 s: it holds %s, tug %g, pull %.0f N (peak %.0f), impulse %.0f, standing %g:",
            g.vr_ag_prop ? g.vr_ag_prop.netname : "nothing", g.vr_ag_tug_pl != world, vr_ag_tug_force, g.vr_ag_tug_peak,
            g.vr_ag_tug_imp, g.vr_kd_stagger), g.vr_ag_prop != world && g.vr_ag_tug_pl == p && g.vr_kd_stagger == 1);
        // The arm the hold drives is the weapon's hand's (his note 2026-10-31: it was the other one): the part held is
        // its ragdoll's hand holding the weapon as drawn (weapondrawnpose 36) or that hand's forearm.
        if(g.vr_ag_prop)
        {
            vector hv = weapondrawnpose(g, g.vr_ag_prop.vr_ag_left ? 1 : 0, 36);
            float held = ragdolltug(g, p, cVR_MainHand, 5);
            VR_AGT_Check(sprintf("ragtug arm: the hold takes part %g, the weapon's hand %g (its parent %g):", held, hv_x,
                ragdolllimbs(g, 5, hv_x)), hv_x >= 0 && held >= 0 && (held == hv_x || held == ragdolllimbs(g, 5, hv_x)));
        }
        vr_agt_clip = time;
        vr_agt_step = 4;
        vr_agt_until = time + 5;
        if(t == 32)
        {
            cvar_set("vr_mock_hand_pull", "0.05"); // (a little pull, then let go)
            vr_agt_until = time + 0.5;
        }
        return;
    }
    if(vr_agt_step == 4)
    {
        if(t == 31)
        {
            // Drawn back 0.6 m/s to 0.7 m (each 0.1 s: the print).
            // (scratch2: m drawn back, scratch3: m/s; a slow one: the long pull's impulse)
            float pull = min(cvar_hget(cvarh_scratch2) > 0 ? cvar_hget(cvarh_scratch2) : 0.7,
                (time - vr_agt_clip) * (cvar_hget(cvarh_scratch3) > 0 ? cvar_hget(cvarh_scratch3) : 0.6));
            if(cvar_hget(cvarh_scratch4) > 1)
            {
                // (scratch4 above 1: you step back at scratch4 - 1 m/s instead, your hand still: up to scratch2 m)
                vector back = p.origin - g.origin;
                back_z = 0;
                if((time - vr_agt_clip) * (cvar_hget(cvarh_scratch4) - 1) < (cvar_hget(cvarh_scratch2) > 0 ? cvar_hget(cvarh_scratch2) : 0.7))
                {
                    setorigin(p, p.origin + normalize(back) * (cvar_hget(cvarh_scratch4) - 1) * frametime / 0.0381);
                }
                pull = 0;
            }
            cvar_set("vr_mock_hand_pull", ftos(pull));
            if(g.vr_ag_tug_pl && time < vr_agt_until) { return; }
            VR_AGT_Check(sprintf("ragtug pulled: %s after %.2f s (peak %.0f N), your hand %s, the grunt holds %s:", vr_ag_tug_why,
                time - vr_agt_clip, g.vr_ag_tug_peak, VR_AGT_Name(p.weapon), g.vr_ag_prop ? g.vr_ag_prop.netname : "nothing"),
                g.vr_ag_tug_wins == 1 && p.weapon == WID_SHOTGUN && !g.vr_ag_prop);
        }
        else
        {
            if(time < vr_agt_until) { return; }
            p.mainhand_lastreleasetime = time; // (your grip let go)
            vr_agt_step = 7;
            vr_agt_until = time + 0.2;
            return;
        }
        cvar_set("vr_mock_hand_pull", "0");
        vr_agt_clip = time;
        vr_agt_step = 6;
        vr_agt_until = time + 2;
        return;
    }
    if(vr_agt_step == 7) // let go: it keeps it
    {
        cvar_set("vr_mock_hand_pull", "0");
        VR_AGT_Check(sprintf("ragtug let go: %s, the grunt holds %s, your hand %s, tug %g:", vr_ag_tug_why,
            g.vr_ag_prop ? g.vr_ag_prop.netname : "nothing", VR_AGT_Name(p.weapon), g.vr_ag_tug_pl != world),
            g.vr_ag_prop != world && !g.vr_ag_tug_pl && p.weapon == WID_FIST && g.vr_ag_tug_losses == 1);
        vr_agt_clip = time;
        vr_agt_step = 6;
        vr_agt_until = time + 2;
        return;
    }
    if(vr_agt_step == 6) // up again (a short stagger)
    {
        if(g.vr_knockdown && time < vr_agt_until) { return; }
        VR_AGT_Check(sprintf("ragtug: up again after %.2f s (knockdown %g, ragdoll %g):", time - vr_agt_clip, g.vr_knockdown,
            isragdoll(g)), !g.vr_knockdown && time - vr_agt_clip < 1.2);
        VR_AGPT_Watch(g);
        vr_agt_step = 8;
        vr_agt_until = time + 2;
        return;
    }
    string act = VR_AGPT_Active(g);
    if(act == "" && time < vr_agt_until) { return; }
    VR_AGT_Check(sprintf("ragtug: then %s within 2 s (%s, think %s):", act == "" ? "nothing" : act,
        g.vr_ag_prop ? g.vr_ag_prop.netname : "unarmed", ftos(g.think == g.th_run)), act != "");
    cvar_set("vr_agrunt_tug_break_force", ftos(vr_agpt_h0a));
    cvar_set("vr_agrunt_tug_break_impulse", ftos(vr_agpt_h0b));
    cvar_set("vr_mock_hand_lift", "0");
    cvar_set("vr_agrunt_test", "0");
};

// Test 33: disarmed by every path, it fights or goes for a weapon within 2 s of being free to (up, the tug over): the
// physical tug won (grab), a blow on its gun hand, a blow on its weapon, a throw at it, its axe's swing parried, a fall
// (knocked down: it drops it).
string(float i) VR_AGPT_PathName =
{
    return i == 0 ? "grab (physical tug)" : i == 1 ? "hand hit" : i == 2 ? "weapon hit" : i == 3 ? "throw" : i == 4 ? "parry" :
           "fall";
};

void() VR_AGPT_Paths =
{
    entity p = vr_agt_player;
    entity g = vr_agt_grunt;
    if(vr_agt_step == 0)
    {
        VR_AGPT_Clear();
        VR_AGPT_EmptyHand(p);
        cvar_set("vr_mock_hand_lift", "0");
        cvar_set("vr_mock_hand_pull", "0");
        cvar_set("vr_agrunt_disarm_yank", "0"); // (only the test's own grab)
        vr_agt_grunt = VR_AGT_Spawn(vr_agpt_path == 4 ? WID_AXE : WID_SHOTGUN, 80);
        vr_agt_step = 1;
        vr_agt_until = time + 0.5;
        return;
    }
    if(time < vr_agt_until && vr_agt_step != 2 && vr_agt_step != 3) { return; }
    if(vr_agt_step == 1)
    {
        VR_AGT_Hunt(g);
        float i = vr_agpt_path;
        if(i == 0)
        {
            vr_agpt_h0a = cvar_hget(cvarh_vr_agrunt_tug_break_force);
            cvar_set("vr_agrunt_tug_break_force", "1"); // (torn out at once: the path's end, not the pull, is tested)
            VR_AGPT_GrabRag(g, p);
        }
        else if(i == 1)
        {
            VR_AG_Disarm(g, g.origin - p.origin, 150, "a blow on its gun hand (test)"); // (VR_AG_Hit's own: test 24 hits)
        }
        else if(i == 2 || i == 3)
        {
            VR_AG_Disarm(g, g.origin - p.origin, 120, i == 2 ? "a blow on its weapon (test)" : "a throw at it (test)");
        }
        else if(i == 4)
        {
            cvar_set("vr_agrunt_parry_disarm", "1");
            g.vr_ag_act = VR_AGP_SWING;
            g.vr_ag_act_tick = time;
            VR_AG_Parried(g, p);
            g.vr_ag_act = 0;
            cvar_set("vr_agrunt_parry_disarm", "0.35");
        }
        else
        {
            cvar_set("vr_agrunt_fall_keep", "0"); // (the old drop: test 38 is the kept one)
            VR_Knockdown_Start(g);
            makevectors('0 1 0' * g.angles_y);
            ragdollshovetopple(g, v_forward * -1, 1, FALSE, 40);
        }
        vr_agt_clip = time;
        vr_agt_step = 2;
        vr_agt_until = time + 8;
        return;
    }
    if(vr_agt_step == 2) // free to act: up, no tug, disarmed
    {
        if((g.vr_knockdown || g.vr_ag_tug_pl || g.vr_ag_prop) && time < vr_agt_until) { return; }
        if(vr_agpt_path == 0)
        {
            cvar_set("vr_agrunt_tug_break_force", ftos(vr_agpt_h0a));
        }
        VR_AGT_Print(sprintf("paths: %s: disarmed %g, free after %.2f s (knockdown %g, tug %g)", VR_AGPT_PathName(vr_agpt_path),
            g.vr_ag_disarms, time - vr_agt_clip, g.vr_knockdown, g.vr_ag_tug_pl != world));
        VR_AGPT_Watch(g);
        vr_agt_clip = time;
        vr_agt_step = 3;
        vr_agt_until = time + 2;
        return;
    }
    string act = VR_AGPT_Active(g);
    if(act == "" && time < vr_agt_until) { return; }
    VR_AGT_Check(sprintf("paths: %s: then %s within 2 s (%.2f s; unarmed %g, tug %g):", VR_AGPT_PathName(vr_agpt_path),
        act == "" ? "nothing" : act, time - vr_agt_clip, !g.vr_ag_prop || g.vr_ag_pickups > vr_agpt_k0,
        g.vr_ag_tug_pl != world), act != "" && !g.vr_ag_tug_pl && g.vr_ag_disarms >= 1);
    vr_agpt_path = vr_agpt_path + 1;
    vr_agt_step = 0;
    if(vr_agpt_path > 5)
    {
        vr_agpt_path = 0;
        cvar_set("vr_agrunt_disarm_yank", "1");
        cvar_set("vr_agrunt_fall_keep", "1");
        cvar_set("vr_agrunt_test", "0");
    }
};

// Test 34: a weapon taken up from the floor (an unarmed grunt, a shotgun lying beside it): it lies where it was until its
// hand closes on it (the take frames' crouch), then carried up into its hold (no jump); a second grunt hit (its pain)
// while it reaches: the weapon stays on the floor, untaken.
void() VR_AGPT_Pickup =
{
    entity p = vr_agt_player;
    entity g = vr_agt_grunt;
    if(vr_agt_step == 0 || vr_agt_step == 10)
    {
        VR_AGPT_Clear();
        vr_agt_grunt = VR_AGT_Spawn(-1, 140);
        g = vr_agt_grunt;
        makevectors('0 1 0' * g.angles_y);
        VR_AGPT_Weapon(WID_SHOTGUN, g.origin + v_forward * 20 + v_right * 24 - '0 0 18', FALSE);
        vr_agpt_m0 = 0;
        vr_agpt_t0 = 0;
        vr_agt_step = vr_agt_step + 1;
        vr_agt_until = time + 6;
        return;
    }
    if(vr_agt_step == 1 || vr_agt_step == 11)
    {
        if(g.vr_ag_took_at > 0)
        {
            if(vr_agpt_t0 == 0)
            {
                vr_agpt_t0 = time;
                VR_AGT_Print(sprintf("pickup: reaching (frame %g), the weapon %.0f units under its middle", g.frame,
                    g.origin_z - g.vr_ag_took_org_z));
                if(vr_agt_step == 11)
                {
                    entity os = self;
                    self = g;
                    self.pain_finished = 0;
                    self.th_pain(p, 4); // (hit as it reaches)
                    self = os;
                }
            }
            if(time < g.vr_ag_took_grab && g.vr_ag_prop)
            {
                vr_agpt_m0 = max(vr_agpt_m0, vlen(g.vr_ag_prop.origin - g.vr_ag_took_org));
            }
            return;
        }
        if(vr_agpt_t0 == 0 && time < vr_agt_until) { return; }
        if(vr_agt_step == 11)
        {
            entity w = VR_AGT_LyingNear(g.origin);
            VR_AGT_Check(sprintf("pickup cut short by a pain: it holds %s, %g pickups, the shotgun lying %s:",
                g.vr_ag_prop ? g.vr_ag_prop.netname : "nothing", g.vr_ag_pickups, w ? "yes" : "no"),
                vr_agpt_t0 > 0 && !g.vr_ag_prop && g.vr_ag_pickups == 0 && w != world);
            cvar_set("vr_agrunt_test", "0");
            return;
        }
        VR_AGT_Check(sprintf("pickup: it lay still until its hand closed (moved %.1f units), carried up over %.2f s, it holds %s, "
            "%g pickups:", vr_agpt_m0, time - vr_agpt_t0, g.vr_ag_prop ? g.vr_ag_prop.netname : "nothing", g.vr_ag_pickups),
            vr_agpt_t0 > 0 && vr_agpt_m0 < 1 && g.vr_ag_prop != world && g.vr_ag_pickups == 1);
        vr_agt_step = 10;
        return;
    }
};

// Test 35: its melee blows parried by your weapon held across (the script's mock hand: vr_mock_hand main 0.15 1.35
// -0.35 0 90 0, a crowbar given), each melee weapon (and its fists, your arms crossed... not here: a weapon's parry): it
// strikes within 5 s and at least one blow is parried (VR_Parry, its pose not forced), the parry's consequences on it
// (its stagger).
float(float i) VR_AGPT_MeleeWid =
{
    return i == 0 ? WID_AXE : i == 1 ? WID_SWORD : i == 2 ? WID_CROWBAR : i == 3 ? WID_CHAINSAW : i == 4 ? WID_MJOLNIR :
           i == 5 ? WID_FIST : -2;
};

// Test 35's kept ways, by swing kind (0..4: a swing's 4, a punch's 5).
float(float k) VR_AGPT_KindBit =
{
    return k == 0 ? 1 : k == 1 ? 2 : k == 2 ? 4 : k == 3 ? 8 : 16;
};

vector(float k) VR_AGPT_KindLine =
{
    return k == 0 ? vr_agpt_kl0 : k == 1 ? vr_agpt_kl1 : k == 2 ? vr_agpt_kl2 : k == 3 ? vr_agpt_kl3 : vr_agpt_kl4;
};

void(float k, vector v) VR_AGPT_KindKeep =
{
    vr_agpt_kmask = vr_agpt_kmask | VR_AGPT_KindBit(k);
    if(k == 0) { vr_agpt_kl0 = v; }
    else if(k == 1) { vr_agpt_kl1 = v; }
    else if(k == 2) { vr_agpt_kl2 = v; }
    else if(k == 3) { vr_agpt_kl3 = v; }
    else { vr_agpt_kl4 = v; }
};

void() VR_AGPT_Parry =
{
    entity p = vr_agt_player;
    entity g = vr_agt_grunt;
    if(vr_agt_step == 0)
    {
        VR_AGPT_Clear();
        if(!vr_agpt_gripset)
        {
            // (A weapon stays in a hand not gripping: the mock's, or yours from Debug > Tests. With grip mode 0 the
            // crowbar given falls out of the open mock hand at once and nothing is there to parry with.)
            vr_agpt_grip0 = cvar_hget(cvarh_vr_weapon_grip_mode);
            vr_agpt_gripset = 1;
            cvar_set("vr_weapon_grip_mode", "1");
        }
        if(p.weapon == WID_FIST)
        {
            VRGiveEntWeapon(p, cVR_MainHand, WID_CROWBAR, 0, 0); // (or the script's own: impulse 167)
        }
        VR_AGT_Print(sprintf("parry: your main hand holds %s", VR_AGT_Name(p.weapon)));
        vr_agpt_h0a = cvar_hget(cvarh_vr_agrunt_parry_disarm);
        cvar_set("vr_agrunt_parry_disarm", "0"); // (it keeps its weapon: every blow counted)
        float wid = VR_AGPT_MeleeWid(vr_agpt_n0);
        if(wid == WID_FIST)
        {
            // (A punch has no line to move the hand onto, as a landed blade's has below: the crowbar put back across
            // first, not left wherever the last weapon's blows moved it.)
            localcmd("vr_mock_hand main 0.15 1.35 -0.35 0 90 0\n");
        }
        // (Ahead of your head, not along your body's angles: they follow the main hand's aim, the crowbar's, held across.)
        vector keepAngles = p.angles;
        p.angles_y = p.v_viewangle_y;
        vr_agt_grunt = VR_AGT_Spawn(wid == WID_FIST ? -1 : wid, 70);
        p.angles = keepAngles;
        VR_AGT_Hunt(vr_agt_grunt);
        VR_AGPT_Watch(vr_agt_grunt);
        vr_agpt_m0 = vr_ag_parried_n;
        vr_agpt_t0 = 0;
        vr_agpt_porg = p.origin;
        vr_agpt_actat = 0;
        vr_agpt_kmask = 0;
        vr_agpt_seen = vr_ag_player_dmg;
        vr_agt_step = 1;
        vr_agt_until = time + 6;
        return;
    }
    // Your weapon held still is on most swings' way, not on all (Mjolnir's passes 20 units off: the directional parry is
    // right that it lands, vr_dirparry.qc; it met the crowbar only with its old blow line and a test's monster hunting with
    // no turning speed, archive/ROUND23.md "Regressions of 2026-11-03"). A blow that landed moves it onto that blow's way, as a player would.
    // Its next swing is another kind (VR_AGP_Begin never picks the last one twice), not along that way: so, as a player
    // reads a swing coming, each landed blow's way is kept by its kind (where its blade was, in the grunt's frame), and a
    // swing of a kind seen land moves your weapon there as it begins; each landed blow gives the next one its time (up to
    // VR_AGPT_PARRY_BLOWS). Which swings come first is the server's random numbers' (agfix2: seed 1's axe grunt swung kinds
    // 3 then 0, neither on the weapon held across, after findings-qc's ammo-box roll moved the numbers), not the parry's.
    // (Test 78 reads the angles and the margins; this one the parry's outcome per weapon.)
    if(g.vr_ag_act != 0 && g.vr_ag_act_at > vr_agpt_actat)
    {
        vr_agpt_actat = g.vr_ag_act_at;
        float kb = VR_AGPT_KindBit(g.vr_ag_act_kind);
        if((vr_agpt_kmask & kb) && vr_ag_parried_n == vr_agpt_m0 && VR_DRP_PlayerSeg(p, cVR_MainHand))
        {
            vector kl = VR_AGPT_KindLine(g.vr_ag_act_kind);
            makevectors([0, g.angles_y, 0]);
            vector to = p.handpos + g.origin + v_forward * kl_x + v_right * kl_y + v_up * kl_z - (vr_drp_pa + vr_drp_pb) * 0.5;
            localcmd(sprintf("vr_mock_hand_to main %g %g %g\n", to_x, to_y, to_z));
        }
    }
    if(vr_ag_player_dmg > vr_agpt_seen)
    {
        vr_agpt_seen = vr_ag_player_dmg;
        VR_AGT_Print(sprintf("parry: a blow landed (swing %g, %.0f away)", g.vr_ag_act_kind, vlen(g.origin - p.origin)));
        // (You stand your ground: its blow's knockback would put you further off each time, its blade's way then
        // short of your weapon.)
        setorigin(p, vr_agpt_porg);
        p.velocity = '0 0 0';
        if(g.vr_ag_strikes - vr_agpt_s0 < VR_AGPT_PARRY_BLOWS)
        {
            vr_agt_until = max(vr_agt_until, time + 3.5);
        }
        if(g.vr_ag_prop && vr_ag_parried_n == vr_agpt_m0 && VR_DRP_PlayerSeg(p, cVR_MainHand))
        {
            // (Its blow's reading, VR_DRP_Eval: the nearest points of its blade on its way and of your weapon.)
            vector to2 = p.handpos + vr_drp_ne - vr_drp_np;
            localcmd(sprintf("vr_mock_hand_to main %g %g %g\n", to2_x, to2_y, to2_z));
            makevectors([0, g.angles_y, 0]);
            vector d = vr_drp_ne - g.origin;
            VR_AGPT_KindKeep(g.vr_ag_act_kind, [d * v_forward, d * v_right, d * v_up]);
        }
    }
    if(vr_ag_parried_n > vr_agpt_m0 && vr_agpt_t0 == 0)
    {
        vr_agpt_t0 = time;
        vr_agt_until = min(vr_agt_until, time + 0.3); // (its stagger seen)
    }
    if(time < vr_agt_until) { return; }
    VR_AGT_Check(sprintf("parry %s: %g blows, %g parried, %.0f damage to you, its parry stagger %g:",
        VR_AGT_Name(VR_AGPT_MeleeWid(vr_agpt_n0)), g.vr_ag_strikes - vr_agpt_s0, vr_ag_parried_n - vr_agpt_m0,
        vr_ag_player_dmg - vr_agpt_dmg0, g.vr_parry_stagger_until > time - 0.3 || g.vr_kd_parry),
        vr_ag_parried_n > vr_agpt_m0);
    cvar_set("vr_agrunt_parry_disarm", ftos(vr_agpt_h0a));
    vr_agpt_n0 = vr_agpt_n0 + 1;
    vr_agt_step = 0;
    if(VR_AGPT_MeleeWid(vr_agpt_n0) == -2)
    {
        vr_agpt_n0 = 0;
        cvar_set("vr_weapon_grip_mode", ftos(vr_agpt_grip0));
        vr_agpt_gripset = 0;
        cvar_set("vr_agrunt_test", "0");
    }
};

// Test 23: when a grab takes it at once: calm (no), badly hurt, staggering, knocked down, stunned by a parry; then a
// grab of the hurt one's shotgun: yours.
void() VR_AGPT_Easy =
{
    entity p = vr_agt_player;
    entity g = vr_agt_grunt;
    if(vr_agt_step == 0)
    {
        VR_AGPT_Clear();
        VR_AGPT_EmptyHand(p);
        vr_agt_grunt = VR_AGT_Spawn(WID_SHOTGUN, 90);
        vr_agt_step = 1;
        vr_agt_until = time + 0.5;
        return;
    }
    if(time < vr_agt_until) { return; }
    if(vr_agt_step == 1)
    {
        VR_AGT_Hunt(g);
        string calm = VR_AG_TugEasy(g, p);
        g.vr_parry_stagger_until = time + 1;
        string stun = VR_AG_TugEasy(g, p);
        g.vr_parry_stagger_until = 0;
        float hp = g.health;
        g.health = 8;
        string hurt = VR_AG_TugEasy(g, p);
        g.health = hp;
        VR_AGT_Check(sprintf("easy: calm '%s', stunned '%s', hurt '%s':", calm, stun, hurt),
            calm == "" && stun != "" && hurt != "");
        makevectors('0 1 0' * g.angles_y);
        VR_Knockdown_Stagger(g, v_forward * -1, 0.5, 0.95);
        vr_agt_step = 2;
        vr_agt_until = time + 0.2;
        return;
    }
    if(vr_agt_step == 2)
    {
        string st = VR_AG_TugEasy(g, p);
        VR_AGT_Print(sprintf("easy: shoved (knockdown %g, stagger %g): '%s'", g.vr_knockdown, g.vr_kd_stagger, st));
        VR_Knockdown_Start(g);
        string kd = VR_AG_TugEasy(g, p);
        VR_AGT_Check(sprintf("easy: staggering '%s', knocked down '%s':", st, kd), st != "" && kd != "");
        vr_agt_step = 3;
        vr_agt_until = time + 0.05;
        return;
    }
    // A fresh calm grunt, badly hurt: the grab takes its gun at once (in your hand this frame).
    if(vr_agt_step == 3)
    {
        VR_AGPT_Clear();
        vr_agt_grunt = VR_AGT_Spawn(WID_SHOTGUN, 60);
        VR_AGT_Hunt(vr_agt_grunt);
        vr_agt_grunt.health = 8;
        VR_AG_GrabBy(vr_agt_grunt, p, cVR_MainHand);
        g = vr_agt_grunt; // (yours at once: checked in this frame)
    }
    VR_AGT_Check(sprintf("easy: hurt grabbed (%s): your hand %s, the grunt holds %s:", vr_ag_tug_why, VR_AGT_Name(p.weapon),
        g.vr_ag_prop ? g.vr_ag_prop.netname : "nothing"), p.weapon == WID_SHOTGUN && !g.vr_ag_prop);
    cvar_set("vr_agrunt_test", "0");
};

// Test 24: blows and parries. A calm grunt's gun hand struck for 6 (under vr_agrunt_disarm_damage 10): it keeps it; the
// same, badly hurt: dropped (half). Then an axe grunt's swing parried (forced: your axe), the chance 1: disarmed.
void() VR_AGPT_Blows =
{
    entity p = vr_agt_player;
    entity g = vr_agt_grunt;
    if(vr_agt_step == 0)
    {
        VR_AGPT_Clear();
        vr_agt_grunt = VR_AGT_Spawn(WID_SHOTGUN, 200);
        vr_agt_step = 1;
        vr_agt_until = time + 0.5;
        return;
    }
    if(time < vr_agt_until && vr_agt_step != 3) { return; }
    if(vr_agt_step == 1)
    {
        VR_AGT_Hunt(g);
        // (aimed at its gun's drawn hull's middle (disarmhull 20), in the hit record as a blow's own finding writes it:
        // VR_Hit_SetZone, as tests 2 and 16; since the hit record, hit_pos alone is read only with a zone found on it)
        VR_Hit_Begin(QVR_HITKIND_MELEE, cVR_MainHand, '0 0 0', '0 0 0');
        VR_Hit_SetZone(g, 0, disarmhull(g.vr_ag_prop, 20, '0 0 0', '0 0 0', 0));
        T_Damage(g, p, p, 6);
        float kept = g.vr_ag_prop != world;
        g.health = 8;
        if(g.vr_ag_prop)
        {
            VR_Hit_SetZone(g, 0, disarmhull(g.vr_ag_prop, 20, '0 0 0', '0 0 0', 0));
        }
        T_Damage(g, p, p, 6);
        VR_Hit_End();
        hit_targ = world;
        VR_AGT_Check(sprintf("blow 6 on the hand: calm %s, hurt %s:", kept ? "keeps it" : "dropped it",
            g.vr_ag_prop ? "keeps it" : "dropped it"), kept && !g.vr_ag_prop);
        VR_AGT_Remove(g);
        VR_AGPT_Clear();
        VRGiveEntWeapon(p, cVR_MainHand, WID_AXE, 0, 0);
        cvar_set("vr_agrunt_parry_disarm", "1");
        vr_agpt_h0a = cvar_hget(cvarh_vr_enemy_shove);
        cvar_set("vr_enemy_shove", "0"); // (its axe's blows parried, not its shoves)
        vr_parry_test_force = 2;
        vr_agt_grunt = VR_AGT_Spawn(WID_AXE, 70);
        vr_agt_step = 2;
        vr_agt_until = time + 0.3;
        return;
    }
    // Its swing (VR_AGP_SWING under way) lands a blow of 10 on you, parried (forced: your main hand's weapon).
    VR_AGT_Hunt(g);
    g.vr_ag_act = VR_AGP_SWING;
    T_Damage(p, g, g, 10);
    VR_AGT_Check(sprintf("parry: parried %g, the grunt holds %s, %g disarms:", vr_parried,
        g.vr_ag_prop ? g.vr_ag_prop.netname : "nothing", g.vr_ag_disarms), !g.vr_ag_prop && g.vr_ag_disarms == 1);
    vr_parry_test_force = 0;
    cvar_set("vr_enemy_shove", ftos(vr_agpt_h0a));
    cvar_set("vr_agrunt_parry_disarm", "0.35");
    cvar_set("vr_agrunt_test", "0");
};

// Test 25: shoves and falls. You unseen; a shotgun grunt ahead staggered by a shove that doesn't floor it: it keeps
// it; knocked down: it drops it beside it; getting up, it takes it back.
void() VR_AGPT_Fall =
{
    entity p = vr_agt_player;
    entity g = vr_agt_grunt;
    if(vr_agt_step == 0)
    {
        VR_AGPT_Clear();
        p.flags = p.flags | FL_NOTARGET;
        vr_agt_grunt = VR_AGT_Spawn(WID_SHOTGUN, 140);
        cvar_set("vr_agrunt_fall_keep", "0"); // (the old drop: test 38 is the kept one)
        vr_agt_step = 1;
        vr_agt_until = time + 0.5;
        return;
    }
    if(time < vr_agt_until && vr_agt_step != 4) { return; }
    if(vr_agt_step == 1)
    {
        makevectors('0 1 0' * g.angles_y);
        VR_Knockdown_Stagger(g, v_forward * -1, 0.4, 1);
        VR_AGT_Print(sprintf("fall: shoved: knockdown %g, stagger %g", g.vr_knockdown, g.vr_kd_stagger));
        vr_agt_step = 2;
        vr_agt_until = time + 2.5;
        return;
    }
    if(vr_agt_step == 2)
    {
        VR_AGT_Check(sprintf("fall: staggered, not floored (knockdown %g): it holds %s:", g.vr_knockdown,
            g.vr_ag_prop ? g.vr_ag_prop.netname : "nothing"), g.vr_ag_prop != world && g.vr_knockdown != 1);
        VR_Knockdown_Start(g);
        vr_agt_step = 3;
        vr_agt_until = time + 1.2;
        return;
    }
    if(vr_agt_step == 3)
    {
        entity w = VR_AGT_LyingNear(g.origin);
        VR_AGT_Check(sprintf("fall: floored (knockdown %g): it holds %s, its shotgun lying %.0f units from it:",
            g.vr_knockdown, g.vr_ag_prop ? g.vr_ag_prop.netname : "nothing", w ? vlen(w.origin - g.origin) : -1),
            !g.vr_ag_prop && w && w.weapon == WID_SHOTGUN && vlen(w.origin - g.origin) < 72);
        vr_agt_step = 4;
        vr_agt_until = time + 15;
        return;
    }
    if((!g.vr_ag_prop || ((g.vr_ag_took_at > 0) && !g.vr_ag_took_done)) && time < vr_agt_until) { return; } // (its hand closed on it)
    VR_AGT_Check(sprintf("fall: got up (knockdown %g) and took it back: %s, %g pickups:", g.vr_knockdown,
        g.vr_ag_prop ? g.vr_ag_prop.netname : "nothing", g.vr_ag_pickups), g.vr_ag_prop != world && g.vr_ag_pickups == 1);
    p.flags = p.flags - (p.flags & FL_NOTARGET);
    cvar_set("vr_agrunt_fall_keep", "1");
    cvar_set("vr_agrunt_test", "0");
};

// Test 26: reach. You unseen at vrtesthall's start; an unarmed grunt on the floor by the pool, a shotgun floating in the
// pool and one in the air above the floor: it goes for neither (4 s); then one on the floor 120 units off: taken.
void() VR_AGPT_Reach =
{
    entity p = vr_agt_player;
    entity g = vr_agt_grunt;
    if(vr_agt_step == 0)
    {
        VR_AGPT_Clear();
        p.flags = p.flags | FL_NOTARGET;
        entity oldself = self;
        self = spawn();
        setorigin(self, '180 -256 24');
        self.angles_y = 0;
        self.weapon = -1;
        VR_AM_Spawn(VR_AGT_Kind());
        vr_agt_grunt = self;
        self = oldself;
        g = vr_agt_grunt;
        entity wet = VR_AGPT_Weapon(WID_SHOTGUN, '330 -256 -14', TRUE);
        entity high = VR_AGPT_Weapon(WID_SUPER_SHOTGUN, g.origin + '0 -110 60', TRUE);
        traceline(g.origin, g.origin - '0 0 64', TRUE, g);
        VR_AGT_Print(sprintf("reach: grunt at %v (floor %.0f), wet at %v (contents %g), high at %v", g.origin,
            trace_endpos_z, wet.origin, pointcontents(wet.origin), high.origin));
        VR_AGT_Print(sprintf("reach: wet reachable %g, high reachable %g", VR_AG_Reachable(g, wet), VR_AG_Reachable(g, high)));
        vr_agt_clip = g.origin_z;
        vr_agt_step = 1;
        vr_agt_until = time + 4;
        return;
    }
    if(time < vr_agt_until && vr_agt_step != 2) { return; }
    if(vr_agt_step == 1)
    {
        VR_AGT_Check(sprintf("reach: out of reach ignored: seeking %s, %g pickups, its height %.0f (was %.0f):",
            g.vr_ag_seek ? g.vr_ag_seek.netname : "nothing", g.vr_ag_pickups, g.origin_z, vr_agt_clip),
            !g.vr_ag_seek && g.vr_ag_pickups == 0 && fabs(g.origin_z - vr_agt_clip) < 2);
        entity dry = VR_AGPT_Weapon(WID_NAILGUN, g.origin + '0 120 -16', FALSE);
        VR_AGT_Print(sprintf("reach: dry at %v reachable %g (%s)", dry.origin, VR_AG_Reachable(g, dry), vr_ag_reach_why));
        vr_agt_step = 2;
        vr_agt_until = time + 10;
        return;
    }
    if(!g.vr_ag_prop && time < vr_agt_until) { return; }
    VR_AGT_Check(sprintf("reach: the floor's taken: holds %s, %g pickups:", g.vr_ag_prop ? g.vr_ag_prop.netname : "nothing",
        g.vr_ag_pickups), g.vr_ag_prop != world && g.vr_ag_prop.weapon == WID_NAILGUN);
    p.flags = p.flags - (p.flags & FL_NOTARGET);
    cvar_set("vr_agrunt_test", "0");
};

// Test 27: giving up. You unseen; an unarmed grunt goes for a shotgun lying 150 units ahead of it, made no nearer for
// 2.5 s (its progress set back): it gives it up, and doesn't look at it again within vr_agrunt_seek_shun.
void() VR_AGPT_GiveUp =
{
    entity p = vr_agt_player;
    entity g = vr_agt_grunt;
    if(vr_agt_step == 0)
    {
        VR_AGPT_Clear();
        p.flags = p.flags | FL_NOTARGET;
        vr_agt_grunt = VR_AGT_Spawn(-1, 260);
        makevectors(p.angles);
        vector fw = v_forward;
        fw_z = 0;
        VR_AGPT_Weapon(WID_SHOTGUN, p.origin + normalize(fw) * 110 - '0 0 16', FALSE);
        vr_agt_step = 1;
        vr_agt_until = time + 0.6;
        return;
    }
    if(time < vr_agt_until) { return; }
    if(vr_agt_step == 1)
    {
        entity oldself = self;
        self = g;
        float seeking = VR_AG_Seeking();
        self = oldself;
        entity w = g.vr_ag_seek;
        g.vr_ag_seek_prog = time - 3; // (no nearer for 3 s)
        float kept = VR_AG_SeekCheck(g);
        self = g;
        g.vr_ag_seek = world;
        entity again = VR_AG_FindWeapon();
        self = oldself;
        VR_AGT_Check(sprintf("give up: seeking %g (%s), kept on %g, shunned %g, found again %s:", seeking, w.netname, kept,
            VR_AG_Shunned(g, w), again ? again.netname : "nothing"), seeking && w && !kept && VR_AG_Shunned(g, w) && !again);
        p.flags = p.flags - (p.flags & FL_NOTARGET);
        cvar_set("vr_agrunt_test", "0");
    }
};

// Test 28: a held weapon is no loot. You unseen, a shotgun grunt 120 ahead: its held weapon not force-grab eligible;
// dropped (struck on the hand), the lying shotgun is. The script runs vr_lootbeams_report while it holds it (step 1:
// `agtest: loot: holding`) and after (`agtest: loot: dropped`).
void() VR_AGPT_Loot =
{
    entity p = vr_agt_player;
    entity g = vr_agt_grunt;
    if(vr_agt_step == 0)
    {
        VR_AGPT_Clear();
        p.flags = p.flags | FL_NOTARGET;
        vr_agt_grunt = VR_AGT_Spawn(WID_SHOTGUN, 120);
        vr_agt_step = 1;
        vr_agt_until = time + 1;
        return;
    }
    if(time < vr_agt_until) { return; }
    if(vr_agt_step == 1)
    {
        VR_AGT_Check(sprintf("loot: holding: its weapon eligible %g (flags %g):", VR_Forcegrab_IsEligible(g.vr_ag_prop),
            g.vr_ag_prop.flags), g.vr_ag_prop && !VR_Forcegrab_IsEligible(g.vr_ag_prop));
        vr_agt_step = 2;
        vr_agt_until = time + 2;
        return;
    }
    if(vr_agt_step == 2)
    {
        cvar_set("vr_agrunt_rearm", "0"); // (it lies there)
        VR_AG_Disarm(g, '1 0 0', 30, "the test");
        vr_agt_step = 3;
        vr_agt_until = time + 1.5;
        return;
    }
    entity w = VR_AGT_LyingNear(g.origin);
    VR_AGT_Check(sprintf("loot: dropped: the lying %s eligible %g:", w.netname, VR_Forcegrab_IsEligible(w)),
        w && VR_Forcegrab_IsEligible(w));
    cvar_set("vr_agrunt_rearm", "1");
    p.flags = p.flags - (p.flags & FL_NOTARGET);
    cvar_set("vr_agrunt_test", "0");
};

// Test 29: a blow on the held weapon itself. You unseen, your main hand empty, a shotgun grunt moved so its gun is at
// your hand; your hand going 2 m/s through it: it keeps it; 6 m/s: knocked out (a feedback sound).
void() VR_AGPT_WeaponBlow =
{
    entity p = vr_agt_player;
    entity g = vr_agt_grunt;
    if(vr_agt_step == 0)
    {
        VR_AGPT_Clear();
        p.flags = p.flags | FL_NOTARGET;
        VR_AGPT_EmptyHand(p);
        vr_agt_grunt = VR_AGT_Spawn(WID_SHOTGUN, 60);
        vr_agt_step = 1;
        vr_agt_until = time + 0.5;
        return;
    }
    if(time < vr_agt_until) { return; }
    VR_AGPT_ToHand(g, p);
    VR_AG_WeaponLine(g.vr_ag_prop);
    p.handpos = (vr_ag_wa + vr_ag_wb) * 0.5; // (your hand on its weapon this frame)
    p.velocity = '0 0 0';
    float near = VR_AG_SegDist(p.handpos, p.handpos, vr_ag_wa, vr_ag_wb);
    makevectors(p.angles);
    float fb = vr_ag_feedbacks;
    // (The swing's speed is the melee tracker's, the hand's own in the play space: VR_AG_SwingSpeed.)
    entity was = self;
    self = p;
    entity b = VR_Blow(cVR_MainHand);
    self = was;
    // A closed fist (its grip held: an open hand is a reach, not a strike, VR_AG_HandStrikes), swung over frames (the
    // frame before as fast: not a one-frame jolt, VR_AG_SwingBefore).
    VRSetMainHandGrabbingBit(p, TRUE);
    b.mh_thing = VR_MTHING_FIST;
    b.mh_time = time;
    b.mh_fast = 2;
    b.mh_vgrip_last = b.mh_vfar_last = v_forward * 2;
    p.handvel = v_forward * 2; // (metres a second)
    p.vr_ag_knock_at = 0;
    float slow = VR_AG_WeaponStruck(g, g.vr_ag_prop);
    b.mh_fast = 6;
    b.mh_vgrip_last = b.mh_vfar_last = v_forward * 6;
    p.handvel = v_forward * 6;
    p.vr_ag_knock_at = 0;
    float hard = VR_AG_WeaponStruck(g, g.vr_ag_prop);
    VRSetMainHandGrabbingBit(p, FALSE);
    VR_AGT_Check(sprintf("weapon blow: the hand %.1f units from its line; 2 m/s %s, 6 m/s %s, %g sounds (%s):", near,
        slow ? "disarmed" : "kept", hard ? "disarmed" : "kept", vr_ag_feedbacks - fb, vr_ag_feedback),
        !slow && hard && !g.vr_ag_prop && vr_ag_feedbacks == fb + 1);
    p.flags = p.flags - (p.flags & FL_NOTARGET);
    cvar_set("vr_agrunt_test", "0");
};

// Test 30: a throw at the held weapon. You unseen, a shotgun grunt 150 ahead: a nailgun tossed at its gun at 3 m/s (it
// hits, too light a throw: kept), then one thrown at 14 m/s: knocked out.
void() VR_AGPT_WeaponThrow =
{
    entity p = vr_agt_player;
    entity g = vr_agt_grunt;
    if(vr_agt_step == 0)
    {
        VR_AGPT_Clear();
        p.flags = p.flags | FL_NOTARGET;
        vr_agt_grunt = VR_AGT_Spawn(WID_SHOTGUN, 150);
        vr_agt_step = 1;
        vr_agt_until = time + 0.5;
        return;
    }
    if(time < vr_agt_until) { return; }
    if(vr_agt_step == 1 || vr_agt_step == 3)
    {
        float speed = (vr_agt_step == 1 ? 3 : 14) * VRMetersToUnits();
        VR_AG_WeaponLine(g.vr_ag_prop);
        vector mid = (vr_ag_wa + vr_ag_wb) * 0.5;
        makevectors('0 1 0' * g.angles_y);
        vector from = mid + v_forward * 30;
        entity w = VR_AGPT_Weapon(WID_NAILGUN, from, FALSE);
        w.velocity = normalize(mid - from) * speed;
        w.movetype = MOVETYPE_FLY;
        vr_agpt_h0a = VR_Thrown_Mass(w);
        vr_agpt_h0b = vr_ag_feedbacks;
        vr_agt_step = vr_agt_step + 1;
        vr_agt_until = time + (vr_agt_step == 2 ? 0.6 : 0.3);
        return;
    }
    if(vr_agt_step == 2)
    {
        VR_AGT_Check(sprintf("weapon throw: a %.1f kg nailgun at 3 m/s: it holds %s:", vr_agpt_h0a,
            g.vr_ag_prop ? g.vr_ag_prop.netname : "nothing"), g.vr_ag_prop != world);
        VR_AGT_ClearWeapons();
        vr_agt_step = 3;
        return;
    }
    VR_AGT_Check(sprintf("weapon throw: at 14 m/s: it holds %s, %g sounds (%s):", g.vr_ag_prop ? g.vr_ag_prop.netname : "nothing",
        vr_ag_feedbacks - vr_agpt_h0b, vr_ag_feedback), !g.vr_ag_prop && vr_ag_feedbacks == vr_agpt_h0b + 1);
    p.flags = p.flags - (p.flags & FL_NOTARGET);
    cvar_set("vr_agrunt_test", "0");
};

// ----------------------------------------------------------------------------
// A deliberate tug (archive/ROUND22.md "Armed monsters: a deliberate tug-of-war"): tests 36..38
// ----------------------------------------------------------------------------

float vr_agpt_case;  // the case being tried
vector vr_agpt_at;   // ... where its weapon's grip was put
float vr_agpt_tries; // ... how many times it was put at the hand again (the hand not on it yet)

// A fresh calm grunt with a shotgun (any tug over the old one ended first).
void() VR_AGPT_Fresh =
{
    if(vr_agt_grunt && vr_agt_grunt.vr_ag_tug_pl)
    {
        VR_AG_TugEnd(vr_agt_grunt, FALSE, "test");
    }
    VR_AGPT_Clear();
    vr_agt_grunt = VR_AGT_Spawn(WID_SHOTGUN, 60);
};

// Its weapon taken (a tug begun, or yanked at once).
float(entity g, entity p) VR_AGPT_Taken = { return g.vr_ag_tug_pl == p || (!g.vr_ag_prop && p.weapon == WID_SHOTGUN); };

// Test 39: the hand on the weapon in a tug, and grabs anywhere on it (archive/ROUND22.md, "The tug's hand stays on the
// weapon"). A calm shotgun grunt (still), its grip put at your main hand, then the hand put `scratch2` of the way along
// the weapon (0 behind the grip, a gun's stock; 1 its muzzle; negative: at its grip as put) and the grip pressed: the
// tug must begin (a grab anywhere on it). Then, by `scratch3`: 0 the hand still 2 s; 1, 2, 3, 4, 6 drawn back at 0.2,
// 0.6, 1.5, 3, 6 m/s (up to 1 m; 7: 10 m/s); 5 you step back 0.5 m/s. Each frame the drawn hand's distance to its grab on the weapon
// as drawn (vr_ragdoll_hand_probe quiet: vr_agrunt_tug_hand_gap), at most 2 cm while it holds on; how it ended, and the
// hold's lag (its controller from the hold's point on the limb: ragdollreach) at its most and last. `scratch1` 1: its
// grip unbreakable: it must end lost, the lag last within 3 cm under to 5 over vr_agrunt_tug_let_go (the let-go there;
// the last reading is this frame's, after the hand's move: 3 m/s is 4 cm a frame).
float vr_agpt_thgap;   // test 39's: the most the drawn hand was off its grab while held (cm),
float vr_agpt_threach; // ... the controller's most, and its last (cm)
float vr_agpt_thlast;
float vr_agpt_thn;     // ... samples
float vr_agpt_thlog;   // ... the grab's printed
float vr_agpt_thf;     // ... the hand's place along the weapon as it glides there
float vr_agpt_thh;     // ... then its tries at the fist on it
float vr_agpt_thlag;   // ... the hold's lag, most and last (cm)
float vr_agpt_thlagl;
float vr_agpt_thpalm;  // ... the drawn palm's most off the drawn weapon's surface (cm, either way: vr_agrunt_tug_hand_palm)
float vr_agpt_thidx;   // ... the drawn index finger's least curl (the grip pressed, the trigger not: vr_agrunt_tug_hand_index)
float vr_agpt_thchan;  // ... the drawn grip channel's most off the drawn weapon's surface (cm, either way: vr_agrunt_tug_hand_channel)
float vr_agpt_thsway;  // ... vr_agrunt_tug_sway and _flail as they were
float vr_agpt_thflail;

void() VR_AGPT_TugHand =
{
    entity p = vr_agt_player;
    entity g = vr_agt_grunt;
    float mode = cvar_hget(cvarh_scratch3);
    if(vr_agt_step == 0)
    {
        p.flags = p.flags | FL_NOTARGET;
        VR_AGPT_EmptyHand(p);
        cvar_set("vr_mock_hand_pull", "0");
        cvar_set("vr_mock_hand_lift", "0");
        cvar_set("vr_agrunt_disarm_yank", "0"); // (no grab before its press: step 5)
        p.mainhand_lastgrabtime = time - 2;
        p.mainhand_lastreleasetime = time - 1;
        if(!cvar_hget(cvarh_vr_agrunt_debug))
        {
            cvar_set("vr_agrunt_debug", "0.5"); // (the engine's reading of the fist's gap: vr_agrunt_grab_gap)
        }
        vr_agpt_h0a = cvar_hget(cvarh_vr_agrunt_tug_break_force);
        vr_agpt_h0b = cvar_hget(cvarh_vr_agrunt_tug_break_impulse);
        // (Its body still for "snug": how the hand is placed on a still weapon. His sway and flail of 2026-11-01 move the
        // weapon under a rest eased over 0.06 s: at most 1.32 cm at the sway's peak, 0.24 with them off.)
        vr_agpt_thsway = cvar_hget(cvarh_vr_agrunt_tug_sway);
        vr_agpt_thflail = cvar_hget(cvarh_vr_agrunt_tug_flail);
        cvar_set("vr_agrunt_tug_sway", "0");
        cvar_set("vr_agrunt_tug_flail", "0");
        if(cvar_hget(cvarh_scratch1) > 0)
        {
            cvar_set("vr_agrunt_tug_break_force", "100000");
            cvar_set("vr_agrunt_tug_break_impulse", "100000");
        }
        VR_AGPT_Fresh();
        vr_agpt_thgap = 0;
        vr_agpt_threach = 0;
        vr_agpt_thlast = 0;
        vr_agpt_thn = 0;
        vr_agpt_thlag = 0;
        vr_agpt_thlog = 0;
        vr_agpt_thf = -1;
        vr_agpt_thlagl = 0;
        vr_agpt_thpalm = 0;
        vr_agpt_thidx = 99;
        vr_agpt_thchan = 0;
        vr_agt_step = 1;
        vr_agt_until = time + 0.4;
        return;
    }
    if(vr_agt_step >= 4 && vr_agt_step <= 6 && !g.vr_ag_prop && vr_agpt_thlog == 0)
    {
        vr_agpt_thlog = 1; // (its weapon gone before the grip's press: how)
        VR_AGT_Print(sprintf("tughand lost its weapon before the grab: step %g, grunt %s (ours %g) health %g, wid %g, why %s, disarms %g",
            vr_agt_step, g.classname, g == vr_agt_grunt, g.health, g.vr_ag_wid, vr_ag_tug_why, g.vr_ag_disarms));
    }
    if(time < vr_agt_until && vr_agt_step != 7) { return; }
    if(vr_agt_step == 1)
    {
        g.think = SUB_Null; // (still: its frame, its weapon's pose kept)
        g.nextthink = -1;
        g.velocity = '0 0 0';
        vr_agt_step = 2;
        vr_agt_until = time + 0.1;
        return;
    }
    if(vr_agt_step == 2 || vr_agt_step == 3)
    {
        VR_AGT_HandToHeight(p, g.vr_ag_prop.origin_z);
        VR_AGPT_ToHand(g, p);
        vr_agt_step = vr_agt_step + 1;
        vr_agt_until = time + 0.2;
        return;
    }
    if(vr_agt_step == 4)
    {
        if(cvar_hget(cvarh_scratch2) >= 0)
        {
            // Glided there from its grip (a quarter of the way) at 0.01 of the weapon's length a frame (~0.45 m/s for a
            // shotgun): put there at once, the hand was a punch (30 m/s) that hit its arm and knocked the weapon out.
            float want = cvar_hget(cvarh_scratch2);
            if(vr_agpt_thf < 0)
            {
                vr_agpt_thf = 0.25;
            }
            vr_agpt_thf = want > vr_agpt_thf ? min(want, vr_agpt_thf + 0.01) : max(want, vr_agpt_thf - 0.01);
            if(vr_agpt_thf != want)
            {
                vr_agpt_thf = want > vr_agpt_thf ? min(want, vr_agpt_thf + 0.01) : max(want, vr_agpt_thf - 0.01);
                localcmd(sprintf("vr_mock_hand_to main agweaponpalm %g\n", vr_agpt_thf)); // (its palm on it: a fist round it)
                vr_agt_until = 0;
                vr_agpt_thh = 0;
                return;
            }
            // There: its fist on the weapon's surface (the engine's reading, vr_agrunt_grab_gap: the mock hand's fixed turn
            // can leave the fist a little over or beside a thin barrel), else the palm 2, -2, 4, -4 cm higher in turn.
            if(vr_agpt_thh > 0 && cvar_hget(cvarh_vr_agrunt_grab_gap) > 0 && vr_agpt_thh < 6)
            {
                float hh = vr_agpt_thh == 1 ? 2 : vr_agpt_thh == 2 ? -2 : vr_agpt_thh == 3 ? 4 : vr_agpt_thh == 4 ? -4 : 0;
                localcmd(sprintf("vr_mock_hand_to main agweaponpalm %g %g\n", want, hh));
                vr_agpt_thh = vr_agpt_thh + 1;
                vr_agt_until = time + 0.05;
                return;
            }
            if(vr_agpt_thh == 0)
            {
                vr_agpt_thh = 1; // (the reading of where the glide ended first)
                vr_agt_until = time + 0.05;
                return;
            }
        }
        vr_agt_step = 5;
        vr_agt_until = time + 0.3;
        return;
    }
    if(vr_agt_step == 5)
    {
        makevectors(g.vr_ag_prop.angles);
        vector rel = p.handpos - g.vr_ag_prop.origin;
        VR_AGT_Print(sprintf("tughand grab %g of the way: the hand %.1f units ahead of its grip, %.1f off its line, the fist %.1f cm off it (hand %v, "
            "weapon %v, %s)", cvar_hget(cvarh_scratch2), rel * v_forward, vlen(rel - v_forward * (rel * v_forward)), cvar_hget(cvarh_vr_agrunt_grab_gap), p.handpos,
            g.vr_ag_prop.origin, g.vr_ag_prop.netname));
        if(cvar_hget(cvarh_scratch4) >= 1)
        {
            cvar_set("vr_eyeshot", "1"); // (scratch4: the eyes before, as it begins and 0.5 s on)
        }
        if(mode >= 8)
        {
            // (8: shot dead as it holds its weapon out; 9: knocked down: its ragdoll's first frames, no grab)
            vr_agt_step = 20;
            vr_agt_until = time + 0.05;
            return;
        }
        cvar_set("vr_agrunt_disarm_yank", "1");
        localcmd("vr_mock_fingers main 0 1\n"); // (the fingers: the grip's, the trigger released: the index curls all the same)
        p.mainhand_lastgrabtime = time; // (the grip pressed now: VR_HandGrabUtil_StartedHandGrabbing)
        p.mainhand_lastreleasetime = time - 1;
        vr_agt_step = 6;
        vr_agt_until = time + 0.4;
        return;
    }
    if(vr_agt_step == 20)
    {
        makevectors('0 1 0' * g.angles_y);
        if(mode == 8)
        {
            T_Damage(g, p, p, g.health + 50);
        }
        else if(VR_Knockdown_Start(g))
        {
            ragdollshovetopple(g, v_forward * -1, 0.3, FALSE, 0);
        }
        VR_AGT_Print(sprintf("tughand %s: ragdoll %g", mode == 8 ? "shot dead" : "knocked down", isragdoll(g)));
        vr_agt_clip = time;
        vr_agt_step = 21;
        return;
    }
    if(vr_agt_step == 21)
    {
        // (its first frame as a ragdoll, and 0.4 s on; given up 2 s on)
        if(!isragdoll(g) && time < vr_agt_clip + 2)
        {
            return;
        }
        if(cvar_hget(cvarh_scratch4) >= 1 && (vr_agpt_thn == 0 || vr_agpt_thn == 29))
        {
            cvar_set("vr_eyeshot", "1");
        }
        vr_agpt_thn = vr_agpt_thn + 1;
        if(vr_agpt_thn < 32)
        {
            return;
        }
        VR_AGT_Print(sprintf("tughand ragdoll after %.2f s", time - vr_agt_clip - 31 * frametime));
        VR_AGT_Check(sprintf("tughand ragdoll: %s, a ragdoll %g:", mode == 8 ? "dead" : "down", isragdoll(g)), isragdoll(g) > 0);
        vr_agt_step = 8;
        return;
    }
    if(vr_agt_step == 6)
    {
        VR_AGT_Check(sprintf("tughand grab %g of the way: tug %g, your hand %s:", cvar_hget(cvarh_scratch2),
            g.vr_ag_tug_pl == p, VR_AGT_Name(p.weapon)), g.vr_ag_tug_pl == p);
        if(g.vr_ag_tug_pl != p)
        {
            vr_agt_step = 8;
            return;
        }
        vr_agt_clip = time;
        vr_agpt_thlog = 0;
        vr_agt_step = 7;
        vr_agt_until = time + (mode == 0 ? 2 : 4);
        return;
    }
    if(vr_agt_step == 7)
    {
        float t = time - vr_agt_clip;
        float on = g.vr_ag_tug_pl == p;
        // (the last frame's reading: the probe below runs after this frame's drawing)
        float gap = cvar_hget(cvarh_vr_agrunt_tug_hand_gap);
        float reach = cvar_hget(cvarh_vr_agrunt_tug_hand_reach);
        float palm = cvar_hget(cvarh_vr_agrunt_tug_hand_palm);
        float idx = cvar_hget(cvarh_vr_agrunt_tug_hand_index);
        float chan = cvar_hget(cvarh_vr_agrunt_tug_hand_channel);
        float lag = ragdollreach(p, cVR_MainHand);
        if(on && lag >= 0)
        {
            vr_agpt_thlagl = lag / VRMetersToUnits() * 100;
            vr_agpt_thlag = max(vr_agpt_thlag, vr_agpt_thlagl);
        }
        if(on && t > 0.15 && gap < 900) // (eased onto it over 0.1 s first: limbEaseTime)
        {
            vr_agpt_thgap = max(vr_agpt_thgap, gap);
            vr_agpt_threach = max(vr_agpt_threach, reach);
            vr_agpt_thlast = reach;
            vr_agpt_thn = vr_agpt_thn + 1;
        }
        if(on && t > 0.3 && palm < 900) // (the palm and the fingers eased on: 0.06 s, vr_finger_blending_speed)
        {
            vr_agpt_thpalm = max(vr_agpt_thpalm, fabs(palm));
            vr_agpt_thidx = min(vr_agpt_thidx, idx);
            vr_agpt_thchan = max(vr_agpt_thchan, chan < 900 ? fabs(chan) : 999);
        }
        if(floor(t * 10) != floor((t - frametime) * 10))
        {
            VR_AGT_Print(sprintf("tughand %.2f s: the drawn hand %.1f cm off its grab, the controller %.1f cm, the hold's lag "
                "%.1f cm, tug %g; the palm %.1f cm off the weapon, the index curled %.2f", t, gap, reach, vr_agpt_thlagl, on, palm, idx));
        }
        if(floor(t * 2) == 1 && floor((t - frametime) * 2) == 0)
        {
            localcmd("vr_agrunt_weapon_probe\nvr_ragdoll_hand_probe\n"); // (0.5 s in: its weapon drawn against the server's; the hand)
            if(cvar_hget(cvarh_scratch4) >= 1)
            {
                cvar_set("vr_eyeshot", "1");
            }
        }
        vr_agpt_thlog = vr_agpt_thlog + 1;
        if(cvar_hget(cvarh_scratch4) >= 1 && vr_agpt_thlog == 2)
        {
            cvar_set("vr_eyeshot", "1"); // (the tug's second frame: its ragdoll's first drawn)
        }
        float speed = mode == 1 ? 0.2 : mode == 2 ? 0.6 : mode == 3 ? 1.5 : mode == 4 ? 3 : mode == 6 ? 6 : mode == 7 ? 10 : 0;
        cvar_set("vr_mock_hand_pull", ftos(min(1, t * speed)));
        if(mode == 5 && t * 0.5 < 1)
        {
            vector back = p.origin - g.origin;
            back_z = 0;
            setorigin(p, p.origin + normalize(back) * 0.5 * frametime * VRMetersToUnits());
        }
        if(on && time < vr_agt_until)
        {
            localcmd("vr_ragdoll_hand_probe quiet\n");
            return;
        }
        if(vr_agpt_thn > 0) // (none: let go before the hand was eased onto it)
        {
            VR_AGT_Check(sprintf("tughand held: the drawn hand at most %.2f cm off its grab (%g frames), the controller at "
                "most %.1f cm:", vr_agpt_thgap, vr_agpt_thn, vr_agpt_threach), vr_agpt_thgap <= 2);
        }
        if(vr_agpt_thidx < 90)
        {
            // Snug on the weapon (its grip channel on its drawn surface, the fingers round it; grabbed with the palm on it:
            // scratch2 0 or more; the palm printed: a fist round a thick stock keeps it off) and a full grip with the
            // trigger released.
            VR_AGT_Print(sprintf("tughand snug: the grip channel at most %.2f cm off the weapon's surface, the palm %.2f cm",
                vr_agpt_thchan, vr_agpt_thpalm));
            if(cvar_hget(cvarh_scratch2) >= 0)
            {
                VR_AGT_Check(sprintf("tughand snug: the grip channel at most %.2f cm off the weapon's surface, the palm %.2f cm:",
                    vr_agpt_thchan, vr_agpt_thpalm), vr_agpt_thchan <= 1.5);
            }
            // (closed onto the weapon: 1.4 .. 3 as the weapon stops it; open, as the trigger released left it before: 0.
            // His shotgun's pump hotspot turned 6, 4 and -9 degrees on 2026-11-10 (weapons.txt hs1_pitch/roll/yaw): the hand
            // a grab takes there lies that way, the channel 1.15 cm off and the index curled 1.44; 0.42 and 1.67 before.)
            VR_AGT_Check(sprintf("tughand index: curled at least %.2f (trigger released):", vr_agpt_thidx), vr_agpt_thidx >= 1.35);
        }
        VR_AGT_Print(sprintf("tughand ended: %s after %.2f s (%s), your hand %s; the hold's lag at most %.1f cm, last %.1f",
            on ? "still on" : (g.vr_ag_tug_wins ? "won" : "lost"), t, on ? "-" : vr_ag_tug_why, VR_AGT_Name(p.weapon),
            vr_agpt_thlag, vr_agpt_thlagl));
        if(cvar_hget(cvarh_scratch1) > 0 && mode > 0)
        {
            // (unbreakable: drawn back past the let-go, it ends lost there)
            float d = cvar_hget(cvarh_vr_agrunt_tug_let_go);
            VR_AGT_Check(sprintf("tughand let go: %s, the lag last %.1f cm (vr_agrunt_tug_let_go %g):", on ? "held" : vr_ag_tug_why,
                vr_agpt_thlagl, d), !on && !g.vr_ag_tug_wins && vr_agpt_thlagl <= d + 5 && vr_agpt_thlagl >= d - 3);
        }
        else if(mode == 0)
        {
            VR_AGT_Check("tughand still: held on 2 s:", on);
        }
        vr_agt_step = 8;
        return;
    }
    if(g.vr_ag_tug_pl)
    {
        VR_AG_TugEnd(g, FALSE, "test");
    }
    cvar_set("vr_mock_hand_pull", "0");
    localcmd("vr_mock_fingers main 0 0\n");
    cvar_set("vr_agrunt_tug_break_force", ftos(vr_agpt_h0a));
    cvar_set("vr_agrunt_tug_break_impulse", ftos(vr_agpt_h0b));
    cvar_set("vr_agrunt_tug_sway", ftos(vr_agpt_thsway));
    cvar_set("vr_agrunt_tug_flail", ftos(vr_agpt_thflail));
    cvar_set("vr_agrunt_test", "0");
};

// Test 36: grabs must be deliberate. A calm shotgun grunt (still), its weapon's grip put at your main hand, the grip
// pressed with the hand still: case 0 on it: taken; cases 1, 2 the hand raised until the fist is 2 cm off the weapon's
// surface (the engine's reading, vr_agrunt_grab_gap): taken (within vr_agrunt_grab_leniency, 5 cm); 3 cm past the
// leniency (8 cm; the old box took it up to 40 cm off its grip): not taken; case 3 on it moving at 3 m/s (a punch
// through it): not taken.
float(float i) VR_AGPT_GrabOff = { return i == 1 ? 2 : i == 2 ? cvar_hget(cvarh_vr_agrunt_grab_leniency) + cvar_hget(cvarh_vr_agrunt_grab_slack) + 3 : -999; };
string(float i) VR_AGPT_GrabCase =
{
    return i == 0 ? "on it" : i == 1 ? "2 cm off it" : i == 2 ? sprintf("%g cm off it", VR_AGPT_GrabOff(2)) : "a punch through it";
};

void() VR_AGPT_Grab =
{
    entity p = vr_agt_player;
    entity g = vr_agt_grunt;
    if(vr_agt_step == 0)
    {
        p.flags = p.flags | FL_NOTARGET;
        VR_AGPT_EmptyHand(p);
        cvar_set("vr_mock_hand_pull", "0");
        cvar_set("vr_agrunt_disarm_yank", "0"); // (no grab before its press: step 5)
        if(!cvar_hget(cvarh_vr_agrunt_debug))
        {
            cvar_set("vr_agrunt_debug", "0.5"); // (the engine's reading of the fist's gap: vr_agrunt_grab_gap)
        }
        p.mainhand_lastgrabtime = time - 2; // (the last try's grip over: no grab before this one's press)
        p.mainhand_lastreleasetime = time - 1;
        VR_AGPT_Fresh();
        vr_ag_grab_fast = 0;
        vr_agpt_tries = 0;
        vr_agt_step = 1;
        vr_agt_until = time + 0.4;
        return;
    }
    if(time < vr_agt_until && vr_agt_step != 6) { return; }
    if(vr_agt_step == 1)
    {
        g.think = SUB_Null; // (still: its frame, its weapon's pose kept)
        g.nextthink = -1;
        g.velocity = '0 0 0';
        cvar_set("vr_mock_hand_lift", "0");
        vr_agt_step = 2;
        vr_agt_until = time + 0.1;
        return;
    }
    if(vr_agt_step == 2)
    {
        VR_AGT_HandToHeight(p, g.vr_ag_prop.origin_z);
        VR_AGPT_ToHand(g, p);
        vr_agt_step = 3;
        vr_agt_until = time + 0.2;
        return;
    }
    if(vr_agt_step == 3)
    {
        VR_AGT_HandToHeight(p, g.vr_ag_prop.origin_z);
        VR_AGPT_ToHand(g, p);
        vr_agpt_at = g.vr_ag_prop.origin;
        vr_agt_step = 4;
        vr_agt_until = time + 0.2;
        return;
    }
    if(vr_agt_step == 4)
    {
        // (The first case's hand still settling as it was put there (the player just placed: the hand ended 10-14 units
        // off its grip, the fist 9-15 cm off it): put there again until the hand is on its grip.)
        if(vr_agt_index == 0 && vlen(p.handpos - g.vr_ag_prop.origin) > 3 && vr_agpt_tries < 8)
        {
            vr_agpt_tries = vr_agpt_tries + 1;
            vr_agt_step = 3;
            vr_agt_until = time + 0.2;
            return;
        }
        // Off it: the hand raised half a centimetre a frame until the fist is that far off its surface.
        float want = VR_AGPT_GrabOff(vr_agpt_case);
        vr_agt_index = vr_agt_index + 1;
        if(vr_agt_index < 4)
        {
            return; // (the engine's reading of this hand on this weapon first)
        }
        if(cvar_hget(cvarh_vr_agrunt_grab_gap) < want && vr_agt_index < 100)
        {
            cvar_set("vr_mock_hand_lift", sprintf("%.4f", cvar_hget(cvarh_vr_mock_hand_lift) + 0.005));
            return;
        }
        vr_agt_index = 0;
        vr_agt_step = 5;
        return;
    }
    if(vr_agt_step == 5)
    {
        cvar_set("vr_mock_hand_pull", "0");
        vr_agt_clip = cvar_hget(cvarh_vr_agrunt_grab_gap);
        VR_AGT_Print(sprintf("grab %s: pressed with the fist %.1f cm off its surface, the hand %.1f units from its grip",
            VR_AGPT_GrabCase(vr_agpt_case), vr_agt_clip, vlen(p.handpos - g.vr_ag_prop.origin)));
        cvar_set("vr_agrunt_disarm_yank", "1");
        p.mainhand_lastgrabtime = time; // (the grip pressed now: VR_HandGrabUtil_StartedHandGrabbing)
        p.mainhand_lastreleasetime = time - 1;
        if(vr_agpt_case == 3)
        {
            // A punch: the fist on it as the grip closes, moving at 3 m/s (its touch run here, with that speed: the
            // engine's tracked speed is the mock's), then gone on through it (its grip's start over).
            makevectors(p.angles);
            p.handvel = v_forward * 3; // (metres a second)
            entity oldself = self;
            self = g.vr_ag_prop;
            self.handtouch_ent = p;
            self.handtouch_hand = cVR_MainHand;
            VR_AG_PropHandTouch();
            self = oldself;
            p.mainhand_lastgrabtime = time - 2;
        }
        vr_agt_step = 6;
        vr_agt_until = time + 0.1;
        return;
    }
    if(time < vr_agt_until && vr_agt_step == 6)
    {
        return;
    }
    float on = (vr_agpt_case == 0) || (vr_agpt_case == 3);
    float placed = on ? (vr_agt_clip <= 0) : (vr_agt_clip >= VR_AGPT_GrabOff(vr_agpt_case));
    float ok = (VR_AGPT_Taken(g, p) == (vr_agpt_case <= 1)) && placed;
    VR_AGT_Check(sprintf("grab %s: the fist %.1f cm off it, taken %g (too fast %g):", VR_AGPT_GrabCase(vr_agpt_case),
        vr_agt_clip, VR_AGPT_Taken(g, p), vr_ag_grab_fast), ok);
    vr_agpt_case = vr_agpt_case + 1;
    VR_AGPT_EmptyHand(p);
    vr_agt_step = 0;
    if(vr_agpt_case > 3)
    {
        vr_agpt_case = 0;
        VR_AGPT_Fresh();
        if(cvar_hget(cvarh_vr_agrunt_debug) == 0.5)
        {
            cvar_set("vr_agrunt_debug", "0");
        }
        cvar_set("vr_agrunt_disarm_yank", "1");
        p.flags = p.flags - (p.flags & FL_NOTARGET);
        cvar_set("vr_agrunt_test", "0");
    }
};

// Test 37: a tug-of-war, not a yank. The physical tug with the hold's pull replaced by a steady one (vr_ag_tug_test_force):
// the break force for 0.3 s (case 0): it holds on; for 0.6 s (case 1): torn out at vr_agrunt_tug_pull_time; 2.6 x the
// break force (case 2): torn out at once (a yank, vr_agrunt_tug_snap); 300 N (case 3): under the break force, so pulled
// out by the impulse, at vr_agrunt_tug_break_impulse / 300 s (his 200 N s of 2026-11-03: 0.67 s; 350 before: 1.17 s). Each
// win: up again (its stumble, vr_agrunt_tug_won_stumble) without going down.
string(float i) VR_AGPT_PullCase =
{
    return i == 0 ? "the break force 0.3 s" : i == 1 ? "the break force 0.6 s" : i == 2 ? "a yank of 2.6 x" : "300 N 2 s";
};

void() VR_AGPT_Pull =
{
    entity p = vr_agt_player;
    entity g = vr_agt_grunt;
    float brk = cvar_hget(cvarh_vr_agrunt_tug_break_force);
    if(vr_agt_step == 0)
    {
        VR_AGPT_EmptyHand(p);
        cvar_set("vr_mock_hand_pull", "0");
        cvar_set("vr_agrunt_disarm_yank", "0"); // (the test's own grab)
        vr_ag_tug_test_force = 0;
        VR_AGPT_Fresh();
        vr_agt_step = 1;
        vr_agt_until = time + 0.5;
        return;
    }
    if(vr_agt_step == 1)
    {
        if(time < vr_agt_until) { return; }
        VR_AGT_Hunt(g);
        VR_AGT_HandToHeight(p, g.vr_ag_prop.origin_z);
        vr_agt_step = 2;
        vr_agt_until = time + 0.3;
        return;
    }
    if(vr_agt_step == 2)
    {
        if(time < vr_agt_until) { return; }
        VR_AGPT_GrabRag(g, p);
        if(!g.vr_ag_tug_pl)
        {
            VR_AGT_Check("pull: the tug begun:", FALSE);
        }
        vr_agt_step = 3;
        vr_agt_until = time + 0.3; // (held still a moment)
        return;
    }
    if(vr_agt_step == 3)
    {
        if(time < vr_agt_until) { return; }
        float f = vr_agpt_case == 3 ? 300 : vr_agpt_case == 2 ? brk * 2.6 : brk;
        vr_ag_tug_test_force = f;
        vr_agt_clip = time;
        vr_agt_step = 4;
        vr_agt_until = time + (vr_agpt_case == 0 ? 0.3 : vr_agpt_case == 3 ? 2 : 0.6);
        return;
    }
    if(vr_agt_step == 4)
    {
        if(g.vr_ag_tug_pl && time < vr_agt_until) { return; }
        float took = time - vr_agt_clip;
        vr_ag_tug_test_force = 0;
        float won = !g.vr_ag_prop && p.weapon == WID_SHOTGUN;
        float ok = vr_agpt_case == 0 ? !won && g.vr_ag_tug_pl == p :
                   vr_agpt_case == 1 ? won && took >= cvar_hget(cvarh_vr_agrunt_tug_pull_time) - 0.03 :
                   vr_agpt_case == 2 ? won && took < 0.05 :
                   won && fabs(took - cvar_hget(cvarh_vr_agrunt_tug_break_impulse) / 300) < 0.05;
        VR_AGT_Check(sprintf("pull %s: %s after %.2f s (%s), pulled %.2f s:", VR_AGPT_PullCase(vr_agpt_case),
            won ? "torn out" : "it holds on", took, vr_ag_tug_why, g.vr_ag_tug_held), ok);
        if(!won)
        {
            p.mainhand_lastreleasetime = time; // (let go)
        }
        vr_agt_clip = time;
        vr_agt_index = 0;
        vr_agt_step = 5;
        vr_agt_until = time + 3;
        return;
    }
    if(g.vr_knockdown == 1 && !g.vr_kd_stagger)
    {
        vr_agt_index = 1; // (went down)
    }
    if(g.vr_knockdown && time < vr_agt_until) { return; }
    VR_AGT_Check(sprintf("pull %s: up again after %.2f s, went down %g:", VR_AGPT_PullCase(vr_agpt_case),
        time - vr_agt_clip, vr_agt_index), !g.vr_knockdown && !vr_agt_index && time - vr_agt_clip < 0.6);
    VR_AGPT_EmptyHand(p);
    vr_agpt_case = vr_agpt_case + 1;
    vr_agt_step = 0;
    if(vr_agpt_case > 3)
    {
        vr_agpt_case = 0;
        cvar_set("vr_agrunt_disarm_yank", "1");
        cvar_set("vr_agrunt_test", "0");
    }
};

// Test 38: knocked down keeps its weapon (vr_agrunt_fall_keep). Case 0: a shove's fall to the floor: it keeps it (its
// fall's measures printed); grabbed while down: yours at once. Case 1: knocked down, then flung (8 m/s) low along the floor, skidding into nothing: it holds on (the impact rule since 2026-11-02: no surface ahead; test 202 has the throws that hit one).
void() VR_AGPT_FallKeep =
{
    entity p = vr_agt_player;
    entity g = vr_agt_grunt;
    if(vr_agt_step == 0)
    {
        p.flags = p.flags | FL_NOTARGET;
        VR_AGPT_EmptyHand(p);
        cvar_set("vr_agrunt_disarm_yank", "0");
        vr_agpt_keep_scale = cvar_hget(cvarh_vr_agrunt_tug_downed_scale);
        cvar_set("vr_agrunt_tug_downed_scale", "0"); // (the down grab at once; the eased tug: test 92)
        VR_AGPT_Clear();
        vr_agt_grunt = VR_AGT_Spawn(WID_SHOTGUN, 120);
        vr_agt_step = 1;
        vr_agt_until = time + 0.5;
        return;
    }
    if(time < vr_agt_until) { return; }
    float u = VRMetersToUnits();
    if(vr_agt_step == 1)
    {
        VR_Knockdown_Start(g);
        makevectors('0 1 0' * g.angles_y);
        ragdollshovetopple(g, v_forward * -1, 1, FALSE, 40);
        vr_agt_step = 2;
        vr_agt_until = time + (vr_agpt_case == 0 ? 1.5 : 0.4);
        return;
    }
    if(vr_agt_step == 2 && vr_agpt_case == 1)
    {
        makevectors('0 1 0' * g.angles_y);
        ragdollfling(g, (v_forward * -1 + '0 0 0.3') * 8 * u);
        vr_agt_step = 3;
        vr_agt_until = time + 1;
        return;
    }
    if(vr_agt_step == 2)
    {
        VR_AGT_Check(sprintf("fall keep: floored (knockdown %g, stagger %g): it holds %s (hardest impact %.1f, falling %.1f, moving %.1f m/s):",
            g.vr_knockdown, g.vr_kd_stagger, g.vr_ag_prop ? g.vr_ag_prop.netname : "nothing", g.vr_ag_fall_hit / u,
            g.vr_ag_fall_down / u, g.vr_ag_fall_fling / u), g.vr_knockdown == 1 && g.vr_ag_prop != world);
        VR_AG_GrabBy(g, p, cVR_MainHand);
        VR_AGT_Check(sprintf("fall keep: grabbed while down: yours %g (%s):", p.weapon == WID_SHOTGUN, vr_ag_tug_why),
            p.weapon == WID_SHOTGUN && !g.vr_ag_prop && !g.vr_ag_tug_pl);
    }
    else
    {
        VR_AGT_Check(sprintf("fall keep: flung while down: it holds %s (hardest impact %.1f, falling %.1f, moving %.1f m/s):",
            g.vr_ag_prop ? g.vr_ag_prop.netname : "nothing", g.vr_ag_fall_hit / u, g.vr_ag_fall_down / u,
            g.vr_ag_fall_fling / u), g.vr_ag_prop != world);
    }
    VR_AGPT_EmptyHand(p);
    vr_agpt_case = vr_agpt_case + 1;
    vr_agt_step = 0;
    if(vr_agpt_case > 1)
    {
        vr_agpt_case = 0;
        cvar_set("vr_agrunt_disarm_yank", "1");
        cvar_set("vr_agrunt_tug_downed_scale", ftos(vr_agpt_keep_scale));
        p.flags = p.flags - (p.flags & FL_NOTARGET);
        cvar_set("vr_agrunt_test", "0");
    }
};

void(float t) VR_AGPT_Frame =
{
    if(t == 36) { VR_AGPT_Grab(); return; }
    if(t == 37) { VR_AGPT_Pull(); return; }
    if(t == 38) { VR_AGPT_FallKeep(); return; }
    if(t == 39) { VR_AGPT_TugHand(); return; }
    if(t == 20) { VR_AGPT_Ragdoll(); }
    else if(t == 21) { VR_AGPT_TugSway(); }
    else if(t == 23) { VR_AGPT_Easy(); }
    else if(t == 24) { VR_AGPT_Blows(); }
    else if(t == 25) { VR_AGPT_Fall(); }
    else if(t == 26) { VR_AGPT_Reach(); }
    else if(t == 27) { VR_AGPT_GiveUp(); }
    else if(t == 28) { VR_AGPT_Loot(); }
    else if(t == 29) { VR_AGPT_WeaponBlow(); }
    else if(t == 30) { VR_AGPT_WeaponThrow(); }
    else if(t == 31 || t == 32) { VR_AGPT_RagTug(); }
    else if(t == 33) { VR_AGPT_Paths(); }
    else if(t == 34) { VR_AGPT_Pickup(); }
    else if(t == 35) { VR_AGPT_Parry(); }
};
#endif
