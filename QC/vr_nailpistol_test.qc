#ifdef QVR_TESTS
//
//
//
// ----------------------------------------------------------------------------
// The nail pistol's test (vr_np_test 1; Debug > Tests > Nail Pistol; vr_nailpistol.qc)
// ----------------------------------------------------------------------------
//
// Headless, fast mode, a definite end: every check prints "nptest: PASS|FAIL <what>", the run ends on
// "nptest: N passed, M failed". The steps (a state machine on the game's frames, each waiting on its own condition):
//   1 a nail pistol in the main hand, a full magazine (immersive reloading on it: vr_reload_mode_npistol 3), a target ahead
//     on its aim; the trigger held 0.55 s: one shot (semi-automatic); its slide back after it, home after.
//   2 pulls every other frame: the rest of the magazine, 12 in all, each at least vr_nailpistol_cooldown after the last;
//     12 hits on the target; a 13th pull clicks dry; its slide locked back, empty; walking
//     with it empty, the slide stays locked back every frame.
//   3 the magazine cycle (as the hands do it: B/Y's eject, the other hand at the pouch, the magazine's top at the well the
//     engine reports): out empty, a new one of 12 from your nails, seated; the slide home; a shot from it.
//   4 its damage: a grunt killed by nails at its head (each x1.5), another by nails in its body (x1): how many each.
//   5 armed grunts: one with a nail pistol fires it; one with a pair fires both.
//   6 what the engine draws (vr_np_probe: vr_np_seen_*): the ammo screen back with the locked slide and home after (2,
//     3); an empty and a loaded gun in the holsters and lying ahead: the empty ones locked back, the others closed.
//   7 the re-rack in every reload mode (vr_reload_mode_npistol 0..3): emptied, locked back; loaded again, racked once.

float vr_npt_step;      // 0 idle
float vr_npt_frames;    // frames into the step
float vr_npt_last;      // the time of the last shot seen
float vr_npt_seen;      // shots seen so far
float vr_npt_mingap;    // the shortest gap between two shots
float vr_npt_slide1;    // the slide's frame just after the first shot (1 back)
float vr_npt_n;
float vr_npt_walkjit;   // walking empty: frames its slide was off its locked-back frame
float vr_npt_walkrun;   // walking empty: frames of the run animation
float vr_npt_racks0;    // re-racks by the time it was empty (want none: the first is the new magazine's)
.float vr_npt_frozen;   // a map's monster held still for the test (its think put off)
float vr_npt_notarget;  // the player's FL_NOTARGET before
float vr_npt_delay;     // vr_nailpistol_slide_delay before (0 meanwhile for steps 1-12; step 13 sets 0.25)
float vr_npt_shots0, vr_npt_rackf, vr_npt_dry0;
float vr_npt_mode;   // vr_reload_mode_npistol before
float vr_npt_grip;      // vr_weapon_grip_mode before (1 meanwhile: the mock's hands keep what they hold)
entity vr_npt_player;
entity vr_npt_g;
float vr_npt_h3, vr_npt_h3f, vr_npt_h5, vr_npt_h5f; // the holsters step 11 fills, put back after
entity vr_npt_h3i, vr_npt_h5i;
string vr_npt_h3m, vr_npt_h5m;

// Whether the ammo screen rides the slide as drawn now (vr_nailpistol_screen_ride).
float() VR_NPT_ScreenRides =
{
    return cvar_hget(cvarh_vr_nailpistol_screen_ride) != 0;
};


// The map's own monsters stand still meanwhile (one walking into the grunts' line of fire holds their shots).
void(float xOn) VR_NPT_Freeze =
{
    entity e = nextent(world);
    while(e)
    {
        if(xOn)
        {
            if((e.flags & FL_MONSTER) && e.health > 0 && e.nextthink > 0)
            {
                e.vr_npt_frozen = TRUE;
                e.nextthink = 0;
            }
        }
        else if(e.vr_npt_frozen)
        {
            e.vr_npt_frozen = FALSE;
            e.nextthink = time + 0.1;
        }
        e = nextent(e);
    }
};

void() VR_NPT_End =
{
    VR_NPT_Freeze(FALSE);
    if(vr_np_target) { remove(vr_np_target); vr_np_target = world; }
    cvar_set("vr_reload_mode_npistol", ftos(vr_npt_mode));
    cvar_set("vr_weapon_grip_mode", ftos(vr_npt_grip));
    localcmd(sprintf("tune vr_nailpistol_slide_delay %g\n", vr_npt_delay));
    cvar_set("vr_np_probe", "0");
    VR_NPT_Trigger(0);
    if(!vr_npt_notarget) vr_npt_player.flags = vr_npt_player.flags - (vr_npt_player.flags & FL_NOTARGET);
    VR_Test_Verdict();
    vr_npt_step = 0;
};

void() VR_NPT_Next = { vr_npt_step++; vr_npt_frames = 0; };

// Empty and loaded nail pistols to look at (vr_np_test 6; the self-test's step 11): an empty one in the right hip holster,
// a loaded one in the right upper; an empty one and a loaded one lying ahead of `p` (the empty one on its left). Their
// slides: the empty ones locked back as in a hand (vr_nailslide.cpp holsterLocked, propLocked).
entity vr_npt_prop_empty, vr_npt_prop_loaded;
void(entity p) VR_NPT_EmptyShow =
{
    VR_WeaponUtil_EntAddWeapon(p, WID_NAILPISTOL);
    p.holsterweapon3 = WID_NAILPISTOL;
    p.holsterweaponflags3 = 0;
    p.holsterweaponinst3 = WeaponInst_Carried(WID_NAILPISTOL, 0, 0);
    p.holsterweaponmodel3 = WeaponIdToModel(WID_NAILPISTOL, 0);
    p.holsterweapon5 = WID_NAILPISTOL;
    p.holsterweaponflags5 = 0;
    p.holsterweaponinst5 = WeaponInst_Carried(WID_NAILPISTOL, VR_NailPistol_MagSize(), 0);
    p.holsterweaponmodel5 = WeaponIdToModel(WID_NAILPISTOL, 0);
    makevectors([0, p.v_angle_y, 0]);
    for(float k = 0; k < 2; k++)
    {
        entity inst = WeaponInst_New(k ? VR_NailPistol_MagSize() : 0);
        inst.wi_clip = k ? VR_NailPistol_MagSize() : 0;
        entity g = CreateThrownWeapon(p, WID_NAILPISTOL, 0, inst, p.origin + v_forward * 40 + v_right * (k ? 8 : -8),
            [0, p.v_angle_y + 90, 0], '0 0 0', '0 0 0', FALSE, FALSE, 0);
        if(k) { vr_npt_prop_loaded = g; } else { vr_npt_prop_empty = g; }
    }
    dprint(sprintf("nptest: empty nail pistols: the right hip holster's and one lying ahead (clips %g, %g); loaded ones in the right "
        "upper holster and beside it\n", vr_npt_prop_empty ? vr_npt_prop_empty.weaponinst.wi_clip : -1,
        vr_npt_prop_loaded ? vr_npt_prop_loaded.weaponinst.wi_clip : -1));
};

// The main hand's trigger, as the controller's (+attack: the client's move sets button0 next frame).
float vr_npt_trigger;
void(float xOn) VR_NPT_Trigger =
{
    xOn = xOn ? 1 : 0;
    if(xOn != vr_npt_trigger)
    {
        localcmd(xOn ? "+attack\n" : "-attack\n");
        vr_npt_trigger = xOn;
    }
};

// A target (a box that takes damage) `xDist` ahead along the main hand's aim, from its muzzle.
void(float xDist) VR_NPT_Target =
{
    entity os = self;
    self = vr_npt_player;
    makevectors(VRGetWeaponFireRot(cVR_MainHand));
    vector at = VRGetMuzzlePos(cVR_MainHand) + v_forward * xDist;
    self = os;
    entity t = spawn();
    t.classname = "np_target";
    t.solid = SOLID_BBOX;
    t.movetype = MOVETYPE_NONE;
    t.takedamage = DAMAGE_YES;
    t.health = 100000;
    setsize(t, '-24 -24 -24', '24 24 24');
    setorigin(t, at);
    vr_np_target = t;
    vr_np_hits = 0;
};

// A grunt (unarmed: its fists) `xDist` ahead of the player, facing it.
entity(float xDist, float xWeapon, float xWeapon2) VR_NPT_Grunt =
{
    entity p = vr_npt_player;
    makevectors('0 1 0' * p.angles_y);
    // (stopping short of a wall or another monster, which would hold its fire: a real map's room may be smaller than the vrtesthall's)
    traceline(p.origin, p.origin + v_forward * xDist, FALSE, p);
    vector at = trace_endpos - v_forward * (trace_fraction < 1 ? 24 : 0);
    entity os = self;
    self = spawn();
    setorigin(self, at);
    self.angles_y = vectoyaw(p.origin - at);
    self.weapon = xWeapon;
    self.weapon2 = xWeapon2;
    droptofloor(); // (a ledge in a real map: it lands first, not after the nails)
    VR_AM_Spawn(0);
    self.movetype = MOVETYPE_NONE; // (it stands where the nails are aimed)
    entity g = self;
    self = os;
    return g;
};

// A nail of the player's into `g` at its height `xUp` above its origin, from 24 units in front of it (a step or ledge in a real map would stop a longer flight).
void(entity g, float xUp) VR_NPT_NailAt =
{
    entity os = self;
    self = vr_npt_player;
    vector to = g.origin + '0 0 1' * xUp;
    vector from = to + normalize(vr_npt_player.origin - g.origin) * 24;
    from_z = to_z;
    vector dir = normalize(to - from);
    entity n = launch_spike(from, dir);
    n.touch = VR_NailPistol_SpikeTouch;
    n.velocity = dir * cvar_hget(cvarh_vr_nailpistol_speed);
    self = os;
};

float(entity g) VR_NPT_Spikes =
{
    float c = 0;
    entity e = find(world, classname, "spike");
    while(e)
    {
        if(e.owner == g && e.touch == VR_NailPistol_SpikeTouch) { c++; }
        e = find(e, classname, "spike");
    }
    return c;
};

// ----------------------------------------------------------------------------
// vr_np_test 5: its aim. Each case: a pose of the mock hand, the pose settled (its shot line unchanged three frames), a
// shot; "npaim: PASS|FAIL" for the nail's launch off the shot line (the red laser) and its impact off it (from where it
// left), at most 0.2 degrees (spread 0 meanwhile); the run ends on "npaim: N passed, M failed".
//   0-2 a sight picture (the eye behind the sights, level), a target 128, 384 and 768 units ahead; 3-5 pitched, turned,
//   rolled 45 and 90 (at the wall); 6 the off hand's. Its flight is the nail's velocity as it struck (after the
//   physics' bound: sv_maxvelocity once bent a 2600 u/s nail along an axis by up to 3.9 degrees).
float vr_npa_on; // running
float vr_npa_case, vr_npa_sub, vr_npa_frames, vr_npa_still, vr_npa_seen;
float vr_npa_spread, vr_npa_grip; // the settings before
vector vr_npa_rot;    // the shot line's angles last frame
float vr_npa_offhand; // this case fires the off hand's
const float VR_NPA_CASES = 7;

string(float c) VR_NPA_Pose =
{
    if(c <= 2) return "vr_mock_hand main 0.03 1.69 -0.20 70 0 0";
    if(c == 3) return "vr_mock_hand main 0.15 1.5 -0.35 80 10 0";
    if(c == 4) return "vr_mock_hand main 0.15 1.5 -0.35 70 0 45";
    if(c == 5) return "vr_mock_hand main 0.15 1.5 -0.35 60 -15 90";
    return "vr_mock_hand off -0.15 1.5 -0.35 75 5 -30";
};

void() VR_NPA_End =
{
    VR_NPT_Trigger(0);
    localcmd("-offhandattack\n");
    if(vr_np_target) { remove(vr_np_target); vr_np_target = world; }
    cvar_set("vr_nailpistol_spread", ftos(vr_npa_spread));
    cvar_set("vr_weapon_grip_mode", ftos(vr_npa_grip));
    VR_NPT_Freeze(FALSE);
    VR_Test_Verdict();
    vr_npa_on = FALSE;
};

void() VR_NPA_Frame =
{
    entity p = vr_npt_player;
    vr_npa_frames++;
    if(vr_npa_frames > 400)
    {
        VR_Test_Check(FALSE, sprintf("case %g timed out (step %g)", vr_npa_case, vr_npa_sub));
        VR_NPA_End();
        return;
    }
    if(vr_npa_sub == 0)
    {
        vr_npa_offhand = vr_npa_case == 6;
        localcmd(strcat(VR_NPA_Pose(vr_npa_case), "\n"));
        if(vr_np_target) { remove(vr_np_target); vr_np_target = world; }
        vr_npa_still = 0;
        vr_npa_rot = '0 0 0';
        vr_npa_sub = 1;
        vr_npa_frames = 0;
        return;
    }
    if(vr_npa_sub == 1)
    {
        // Settled: its shot line the same three frames running (and on the ground).
        vector r = vr_npa_offhand ? p.offshotrot : p.shotrot;
        vr_npa_still = (r == vr_npa_rot && (p.flags & FL_ONGROUND)) ? vr_npa_still + 1 : 0;
        vr_npa_rot = r;
        if(vr_npa_still < 3) return;
        if(vr_npa_case <= 2)
        {
            entity os = self;
            self = p;
            VR_NPT_Target(vr_npa_case == 0 ? 128 : (vr_npa_case == 1 ? 384 : 768));
            self = os;
        }
        vr_npa_sub = 2;
        vr_npa_frames = 0;
        return;
    }
    if(vr_npa_sub == 2)
    {
        if(vr_npa_offhand) localcmd("+offhandattack\n"); else VR_NPT_Trigger(1);
        vr_npa_seen = vr_np_shots;
        vr_npa_sub = 3;
        return;
    }
    if(vr_npa_sub == 3)
    {
        if(vr_np_shots <= vr_npa_seen) return;
        if(vr_npa_offhand) localcmd("-offhandattack\n"); else VR_NPT_Trigger(0);
        vr_npa_sub = 4;
        return;
    }
    if(vr_npa_sub == 4)
    {
        if(!vr_np_lasthitat) return;
        float flight = VR_DegreesBetween(vr_np_lasthitvel, vr_np_lastfwd);
        float d = vlen(vr_np_lasthit - vr_np_lastfrom);
        float hit = VR_DegreesBetween(vr_np_lasthit - vr_np_lastfrom, vr_np_lastfwd);
        string what = sprintf("case %g: flight %g deg off the shot line, impact %g deg (%g units off) at %g units (%g u/s)",
            vr_npa_case, flight, hit, d * sin(hit * 0.0174533), d, vlen(vr_np_lasthitvel));
        VR_Test_Check(flight <= 0.2 && hit <= 0.2, what);
        vr_npa_case++;
        vr_npa_sub = 0;
        vr_npa_frames = 0;
        if(vr_npa_case >= VR_NPA_CASES) VR_NPA_End();
    }
};

// ----------------------------------------------------------------------------
// vr_np_test 7 (his notes vrtesthall_2026-11-22_15-59-17 and 15-59-37: Haste sped the shotgun, not the nailgun; the
// semi-automatics should go full auto under it): each gun in the main hand, loaded, the trigger held 108 frames (1.5 s)
// without Haste, then with it (Dwell's, dw_haste_finished); its shots counted by the rounds it used (vr_rv_shots for the
// revolver: a pull turns its cylinder). The frame-driven and auto guns (the nailgun, the lightning gun, the shotgun) fire
// at least 1.4 times as often hasted (0.6 of their time: 1.67); the semi-automatics (the nail pistol, the heavy revolver,
// the flare gun) one shot a pull plain, hasted again and again (vr_haste_full_auto). Ends with "nphaste: N passed, M
// failed"; a case is a fixed count of frames (the trigger's hold, then 30 for the last shot to land).
float vr_nph_on, vr_nph_case, vr_nph_frames, vr_nph_n0, vr_nph_plain, vr_nph_grip;
const float VR_NPH_GUNS = 6;
const float VR_NPH_HOLD = 108;

float(float g) VR_NPH_Wid =
{
    if(g == 0) return WID_NAILGUN;
    if(g == 1) return WID_LIGHTNING;
    if(g == 2) return WID_SHOTGUN;
    if(g == 3) return WID_NAILPISTOL;
    if(g == 4) return WID_REVOLVER;
    return WID_FLAREGUN;
};

// The shots so far by the gun of case `g` (each a round: the main hand's rounds and clip, used up).
float(entity p, float g) VR_NPH_Count =
{
    if(g == 4) return vr_rv_shots;
    if(g == 3) return vr_np_shots;
    return -(p.ammo_nails + p.ammo_cells + p.ammo_shells + VRGetEntWeaponClip(p, cVR_MainHand));
};

void() VR_NPH_End =
{
    VR_NPT_Trigger(0);
    vr_npt_player.dw_haste_finished = 0;
    cvar_set("vr_weapon_grip_mode", ftos(vr_nph_grip));
    VR_NPT_Freeze(FALSE);
    VR_Test_Verdict();
    vr_nph_on = FALSE;
};

void() VR_NPH_Frame =
{
    entity p = vr_npt_player;
    float g = floor(vr_nph_case / 2);
    float hasted = vr_nph_case & 1;
    vr_nph_frames++;
    if(vr_nph_frames == 1)
    {
        // (Loaded afresh, the haste set, the trigger let go a frame: a new pull.)
        float w = VR_NPH_Wid(g);
        VR_WeaponUtil_EntAddWeapon(p, w);
        VRGiveEntWeapon(p, cVR_MainHand, w, 0, WeaponIdToBaseClipSize(w));
        W_SetCurrentAmmoFor(cVR_MainHand);
        p.ammo_nails = 150;
        p.ammo_cells = 100;
        p.ammo_shells = 50;
        p.dw_haste_finished = hasted ? time + 30 : 0;
        return;
    }
    if(vr_nph_frames == 3)
    {
        vr_nph_n0 = VR_NPH_Count(p, g);
        VR_NPT_Trigger(1);
        return;
    }
    if(vr_nph_frames == 3 + VR_NPH_HOLD)
    {
        VR_NPT_Trigger(0);
        return;
    }
    if(vr_nph_frames < 3 + VR_NPH_HOLD + 30)
    {
        return;
    }
    float n = VR_NPH_Count(p, g) - vr_nph_n0;
    string what = sprintf("%s %s: %g shots in 1.5 s", WeaponIdToModel(VR_NPH_Wid(g), 0), hasted ? "hasted" : "plain", n);
    if(!hasted)
    {
        vr_nph_plain = n;
        if(g >= 3) VR_Test_Check(n == 1, strcat(what, " (semi-automatic: want 1)"));
        else       VR_Test_Check(n >= 2, strcat(what, " (want 2 or more)"));
    }
    else if(g >= 3)
    {
        float want = g == 5 ? 2 : 4; // (the flare gun holds two)
        VR_Test_Check(n >= want, sprintf("%s (full auto: want %g or more)", what, want));
    }
    else
    {
        VR_Test_Check(n >= vr_nph_plain * 1.4, sprintf("%s, plain %g (want 1.4 times or more: %.2f)", what, vr_nph_plain, n / max(1, vr_nph_plain)));
    }
    vr_nph_case++;
    vr_nph_frames = 0;
    if(vr_nph_case >= VR_NPH_GUNS * 2) VR_NPH_End();
};

float() VR_NPL_Tick;  // (vr_nplava_test.qc: vr_np_test 8, its lava nails)
void() VR_NPL_Begin;
void() VR_NailPistol_TestFrame =
{
    if(VR_NPL_Tick())
    {
        return;
    }
    if(vr_nph_on)
    {
        entity osh = self;
        self = vr_npt_player;
        VR_NPH_Frame();
        self = osh;
        return;
    }
    if(vr_npa_on && cvar_hget(cvarh_vr_np_test) != 5)
    {
        entity osa = self;
        self = vr_npt_player;
        VR_NPA_Frame();
        self = osa;
        return;
    }
    float req = cvar_hget(cvarh_vr_np_test);
    if(req == 8)
    {
        cvar_set("vr_np_test", "0");
        VR_NPL_Begin();
        return;
    }
    if(req == 7)
    {
        cvar_set("vr_np_test", "0");
        vr_npt_player = VR_Player();
        if(!vr_npt_player) { dprint("nphaste: no player\n"); return; }
        VR_Test_Begin("nphaste");
        vr_nph_grip = cvar_hget(cvarh_vr_weapon_grip_mode);
        cvar_set("vr_weapon_grip_mode", "1");
        vr_npt_player.flags = vr_npt_player.flags | FL_NOTARGET;
        VR_NPT_Freeze(TRUE);
        vr_nph_case = 0;
        vr_nph_frames = 0;
        vr_nph_on = TRUE;
        return;
    }
    if(req == 5)
    {
        cvar_set("vr_np_test", "0");
        vr_npt_player = VR_Player();
        if(!vr_npt_player) { dprint("npaim: no player\n"); return; }
        entity os5 = self;
        self = vr_npt_player;
        VR_WeaponUtil_EntAddWeapon(self, WID_NAILPISTOL);
        VRGiveEntWeapon(self, cVR_MainHand, WID_NAILPISTOL, 0, VR_NailPistol_MagSize());
        W_SetCurrentAmmoFor(cVR_MainHand);
        VRGiveEntWeapon(self, cVR_OffHand, WID_NAILPISTOL, 0, VR_NailPistol_MagSize());
        W_SetCurrentAmmoFor(cVR_OffHand);
        self.ammo_nails = max(self.ammo_nails, 48);
        self.flags = self.flags | FL_NOTARGET;
        self = os5;
        VR_Test_Begin("npaim");
        vr_npa_spread = cvar_hget(cvarh_vr_nailpistol_spread);
        vr_npa_grip = cvar_hget(cvarh_vr_weapon_grip_mode);
        cvar_set("vr_nailpistol_spread", "0");
        cvar_set("vr_weapon_grip_mode", "1");
        VR_NPT_Freeze(TRUE);
        vr_npa_case = 0;
        vr_npa_on = TRUE;
        vr_npa_sub = 0;
        vr_npa_frames = 0;
        return;
    }
    if(req)
    {
        cvar_set("vr_np_test", "0");
        vr_npt_player = VR_Player();
        if(!vr_npt_player) { dprint("nptest: no player\n"); return; }
        if(req == 2 || req == 3)
        {
            // A nail pistol, loaded, in the main hand (3: in both): Debug > Tests > Nail Pistol, the eyeshots.
            entity os2 = self;
            self = vr_npt_player;
            VR_WeaponUtil_EntAddWeapon(self, WID_NAILPISTOL);
            VRGiveEntWeapon(self, cVR_MainHand, WID_NAILPISTOL, 0, VR_NailPistol_MagSize());
            W_SetCurrentAmmoFor(cVR_MainHand);
            if(req == 3)
            {
                VRGiveEntWeapon(self, cVR_OffHand, WID_NAILPISTOL, 0, VR_NailPistol_MagSize());
                W_SetCurrentAmmoFor(cVR_OffHand);
            }
            self.ammo_nails = max(self.ammo_nails, 48);
            dprint(sprintf("nptest: a nail pistol in %s\n", req == 3 ? "both hands" : "the main hand"));
            self = os2;
            return;
        }
        if(req == 4)
        {
            // A loaded nail pistol in the right hip and the right upper holster (whatever was there goes): Debug > Tests >
            // Nail Pistol, the holstered eyeshots.
            entity p4 = vr_npt_player;
            VR_WeaponUtil_EntAddWeapon(p4, WID_NAILPISTOL);
            p4.holsterweapon3 = WID_NAILPISTOL;
            p4.holsterweaponflags3 = 0;
            p4.holsterweaponinst3 = WeaponInst_Carried(WID_NAILPISTOL, VR_NailPistol_MagSize(), 0);
            p4.holsterweaponmodel3 = WeaponIdToModel(WID_NAILPISTOL, 0);
            p4.holsterweapon5 = WID_NAILPISTOL;
            p4.holsterweaponflags5 = 0;
            p4.holsterweaponinst5 = WeaponInst_Carried(WID_NAILPISTOL, VR_NailPistol_MagSize(), 0);
            p4.holsterweaponmodel5 = WeaponIdToModel(WID_NAILPISTOL, 0);
            dprint("nptest: a nail pistol in the right hip and the right upper holster\n");
            return;
        }
        if(req == 6)
        {
            VR_NPT_EmptyShow(vr_npt_player);
            return;
        }
        VR_Test_Begin("nptest");
        vr_npt_mode = cvar_hget(cvarh_vr_reload_mode_npistol);
        vr_npt_delay = cvar_hget(cvarh_vr_nailpistol_slide_delay);
        localcmd("tune vr_nailpistol_slide_delay 0\n"); // (steps 1-12: the rack at once, as before the delay; step 13: 0.25)
        vr_npt_grip = cvar_hget(cvarh_vr_weapon_grip_mode);
        cvar_set("vr_weapon_grip_mode", "1");
        // (a real map's monsters must not wake, hunt or shoot meanwhile: the checks need the spawned grunts still)
        vr_npt_notarget = (vr_npt_player.flags & FL_NOTARGET) != 0;
        vr_npt_player.flags = vr_npt_player.flags | FL_NOTARGET;
        VR_NPT_Freeze(TRUE);
        vr_npt_step = 1;
        vr_npt_frames = 0;
    }
    if(!vr_npt_step) return;
    entity p = vr_npt_player;
    entity os = self;
    self = p;
    vr_npt_frames++;
    if(vr_np_shots > vr_npt_seen)
    {
        if(vr_npt_seen > 0) { vr_npt_mingap = min(vr_npt_mingap, time - vr_npt_last); }
        vr_npt_seen = vr_np_shots;
        vr_npt_last = time;
    }
    if(vr_npt_frames > 72 * 20) // (a safety net only: a stuck step)
    {
        VR_Test_Check(FALSE, sprintf("step %g timed out", vr_npt_step));
        self = os;
        VR_NPT_End();
        return;
    }
    float s = vr_npt_step;
    if(s == 1 && time < vr_npt_player.vr_readytime)
    {
        vr_npt_frames = 0; // (the player not ready yet after spawning: its guns don't fire)
    }
    else if(s == 1 && vr_npt_frames == 1)
    {
        localcmd("vr_mock_hand main 0.15 1.2 -0.45 70 0 0\n"); // (the main hand out ahead, aiming level: autopump_test.sh's)
    }
    else if(s == 1 && vr_npt_frames < 12)
    {
        // (the hand's pose taken)
    }
    else if(s == 1)
    {
        cvar_set("vr_reload_mode_npistol", "3");
        cvar_set("vr_np_probe", "1"); // (the engine writes what it draws: vr_np_seen_*)
        p.flags = p.flags | FL_GODMODE;
        p.ammo_nails = 100;
        VR_WeaponUtil_EntAddWeapon(p, WID_NAILPISTOL);
        VRGiveEntWeapon(p, cVR_MainHand, WID_NAILPISTOL, 0, VR_NailPistol_MagSize());
        W_SetCurrentAmmoFor(cVR_MainHand);
        VRSetAttackFinished(cVR_MainHand, 0);
        VR_NPT_Trigger(0);
        vr_np_shots = vr_np_dry = vr_np_racks = 0;
        vr_npt_seen = 0;
        vr_npt_mingap = 1000;
        vr_npt_slide1 = -1;
        VR_NPT_Target(80);
        dprint(sprintf("nptest: in hand: %s, clip %g, magazine in %g, immersive %g, nails %g\n",
            WeaponIdToWeaponName(VRGetWeapon(cVR_MainHand)), VRGetWeaponClip(cVR_MainHand), VR_Reload_MagIn(p, cVR_MainHand),
            VR_Reload_ImmersiveFor(WID_NAILPISTOL), p.ammo_nails));
        VR_NPT_Next();
    }
    else if(s == 2)
    {
        // The trigger held 40 frames (0.55 s, over four cooldowns).
        VR_NPT_Trigger(vr_npt_frames <= 40);
        if(vr_np_shots == 1 && vr_npt_slide1 < 0 && time > vr_npt_last)
        {
            vr_npt_slide1 = VRGetWeaponFrame(cVR_MainHand);
        }
        if(vr_npt_frames == 50)
        {
            VR_Test_Check(vr_np_shots == 1, sprintf("semi-automatic: the trigger held 0.55 s fired %g (want 1)", vr_np_shots));
            VR_Test_Check(vr_npt_slide1 == 1 && VRGetWeaponFrame(cVR_MainHand) == 0,
                sprintf("the slide back after the shot (frame %g) and home after (frame %g)", vr_npt_slide1,
                    VRGetWeaponFrame(cVR_MainHand)));
            VR_NPT_Next();
        }
    }
    else if(s == 3)
    {
        // Pulls every other frame until the magazine's 12 are out.
        VR_NPT_Trigger((((vr_npt_frames & 1) != 0) && (vr_np_shots < VR_NailPistol_MagSize())));
        if(vr_np_shots >= VR_NailPistol_MagSize() && !p.button0 && !vr_npt_trigger)
        {
            VR_Test_Check(vr_np_shots == 12 && vr_np_dry == 0, sprintf("the magazine: %g shots (want 12), %g dry", vr_np_shots,
                vr_np_dry));
            VR_Test_Check(vr_npt_mingap >= cvar_hget(cvarh_vr_nailpistol_cooldown) - 0.001,
                sprintf("the cooldown: the shortest gap %.3f s (vr_nailpistol_cooldown %g), pulls every %.3f s",
                    vr_npt_mingap, cvar_hget(cvarh_vr_nailpistol_cooldown), 2 * frametime));
            VR_NPT_Next();
        }
    }
    else if(s == 4)
    {
        // The 13th pull, a little after the cooldown.
        VR_NPT_Trigger(((vr_npt_frames >= 12) && (vr_npt_frames <= 14)));
        if(vr_npt_frames == 30)
        {
            VR_Test_Check(vr_np_shots == 12 && vr_np_dry == 1, sprintf("the 13th pull: %g shots, %g dry clicks (want 12, 1)",
                vr_np_shots, vr_np_dry));
            VR_Test_Check(vr_np_hits == 12, sprintf("hits on the target: %g (want 12)", vr_np_hits));
            VR_Test_Check(VRGetWeaponClip(cVR_MainHand) == 0 && VRGetWeaponFrame(cVR_MainHand) == 1,
                sprintf("empty: clip %g, its slide locked back (frame %g)", VRGetWeaponClip(cVR_MainHand),
                    VRGetWeaponFrame(cVR_MainHand)));
            vr_npt_racks0 = vr_np_racks;
            vr_npt_walkjit = vr_npt_walkrun = 0;
        }
        // Walking with it empty (the run animation's think every 0.1 s, player_run): the slide stays locked back, each
        // frame (it reset the frame to 0 each think: the slide jittered, archive/ROUND22.md "Nail pistol slide jitters").
        if(vr_npt_frames > 30 && vr_npt_frames <= 130)
        {
            p.velocity_x = (vr_npt_frames & 1) ? 60 : -60;
            p.velocity_y = 0;
            if(p.frame >= 6 && p.frame <= 11) vr_npt_walkrun++; // ($rockrun1..6: the run animation)
            if(vr_npt_frames > 31 && VRGetWeaponFrame(cVR_MainHand) != 1) vr_npt_walkjit++;
        }
        if(vr_npt_frames == 131)
        {
            p.velocity = '0 0 0';
            VR_Test_Check(vr_npt_walkrun > 50 && vr_npt_walkjit == 0, sprintf(
                "walking empty: the slide off its locked-back frame in %g of 99 frames (want 0; %g frames of the run animation)",
                vr_npt_walkjit, vr_npt_walkrun));
            // Its ammo screen, on the full slide's left wall, back with the locked slide (vr_nailpistol_screen_ride;
            // the classic look's stays: its screen is on the receiver).
            float want4 = VR_NPT_ScreenRides() ? cvar_hget(cvarh_vr_nailpistol_slide_travel) : 0;
            VR_Test_Check(fabs(cvar_hget(cvarh_vr_np_seen_screen) - want4) < 0.02, sprintf(
                "locked back: the ammo screen moved %.3f units with the slide (want %.3f)", cvar_hget(cvarh_vr_np_seen_screen), want4));
            VR_NPT_Next();
        }
    }
    else if(s == 5)
    {
        // The magazine cycle: out (B/Y), a new one from the pouch into the off hand, its top to the engine's well.
        entity m = VR_Reload_Eject(p, cVR_MainHand, '0 0 0', -1, "nptest");
        VR_Test_Check(m != world && m.vr_ammo_count == 0 && m.model == "progs/vr_mag_npistol.mdl" && !VR_Reload_MagIn(p,
            cVR_MainHand), sprintf("ejected: an empty magazine (%s, %g) out, none in", m.model, m.vr_ammo_count));
        if(m) { remove(m); }
        if(VRGetEntWeapon(p, cVR_OffHand) != WID_FIST) { VRGiveEntWeapon(p, cVR_OffHand, WID_FIST, 0, 0); }
        float before = p.ammo_nails;
        // (ammomags: the pouch is split by the hand's half, the basic nails on its right: the hand there, as a player's.)
        p.offhandpos = p.ammopouchpos - p.ammopouchy * 0.5;
        VR_Reload_Take(cVR_OffHand);
        entity r = VR_Carry_Held(p, cVR_OffHand);
        VR_Test_Check(r != world && r.vr_ammo_wid == WID_NAILPISTOL && r.vr_ammo_count == 12 && p.ammo_nails == before - 12,
            sprintf("from the pouch: a magazine of %g (want 12), nails %g -> %g", r.vr_ammo_count, before, p.ammo_nails));
        float d = vlen(p.loadportpos - VRGetEntHandPos(p, cVR_MainHand));
        VR_Test_Check(p.loadportpos != '0 0 0' && d < 16, sprintf("the engine's well on the grip: %.1f units from the hand", d));
        if(r) { VR_Reload_MagAtWell(cVR_OffHand, r); }
        VR_Test_Check(VR_Reload_MagIn(p, cVR_MainHand) && VRGetWeaponClip(cVR_MainHand) == 12 &&
            VR_Carry_Held(p, cVR_OffHand) == world, sprintf("slapped in: clip %g, the hand empty", VRGetWeaponClip(cVR_MainHand)));
        // Pulled off by the off hand (gripping it, holding it, the hands far further apart since): it stays in, only the
        // button lets it out (vr_nailpistol_mag_pull 0, his note 2026-10-29); with vr_nailpistol_mag_pull 1 it comes out
        // into that hand (the check's own control), and is seated again.
        float vb5 = p.vrbits0;
        float pullWas = cvar_hget(cvarh_vr_nailpistol_mag_pull);
        entity os5 = self;
        self = p;
        float pulled = 0;
        float k5;
        for(k5 = 0; k5 < 2; k5++)
        {
            cvar_set("vr_nailpistol_mag_pull", k5 ? "1" : "0");
            p.vrbits0 = (vb5 | QVR_VRBITS0_OFFHAND_GRABBING);
            p.vr_mag_pull = (p.vr_mag_pull | 1);
            p.vr_mag_pull_apart0 = -1000;
            VR_Reload_MagFrame(cVR_OffHand);
            if(!k5)
            {
                VR_Test_Check(VR_Reload_MagIn(p, cVR_MainHand) && (VRGetWeaponClip(cVR_MainHand) == 12),
                    sprintf("pulled off by hand: the magazine stays in (in %g, clip %g; only its button lets it out)",
                        VR_Reload_MagIn(p, cVR_MainHand), VRGetWeaponClip(cVR_MainHand)));
            }
            else
            {
                pulled = ((!VR_Reload_MagIn(p, cVR_MainHand)) && (VR_Carry_Held(p, cVR_OffHand) != world));
                VR_Test_Check(pulled, "vr_nailpistol_mag_pull 1: pulled off by hand, it comes out into the hand");
            }
        }
        p.vrbits0 = vb5;
        p.vr_mag_pull = 0;
        self = os5;
        cvar_set("vr_nailpistol_mag_pull", ftos(pullWas));
        if(pulled) { VR_Reload_MagAtWell(cVR_OffHand, VR_Carry_Held(p, cVR_OffHand)); }
        VR_Test_Check(VR_Reload_MagIn(p, cVR_MainHand) && (VRGetWeaponClip(cVR_MainHand) == 12),
            sprintf("seated again: clip %g", VRGetWeaponClip(cVR_MainHand)));
        VR_NPT_Next();
    }
    else if(s == 6)
    {
        VR_NPT_Trigger(vr_npt_frames == 3);
        if(vr_npt_frames == 2)
        {
            VR_Test_Check(VRGetWeaponFrame(cVR_MainHand) == 0, sprintf("the slide home, loaded (frame %g)",
                VRGetWeaponFrame(cVR_MainHand)));
            // Its lock let go by the loaded magazine: re-racked once (the rack's sound), never before (vr_nailslide.cpp
            // draws it home).
            VR_Test_Check(vr_np_racks == 1 && vr_npt_racks0 == 0, sprintf("re-racked by the new magazine: %g racks (want 1; "
                "%g before it, want 0)", vr_np_racks, vr_npt_racks0));
        }
        if(vr_npt_frames == 20)
        {
            VR_Test_Check(vr_np_shots == 13 && VRGetWeaponClip(cVR_MainHand) == 11,
                sprintf("a shot from the new magazine: %g shots, clip %g", vr_np_shots, VRGetWeaponClip(cVR_MainHand)));
            VR_Test_Check(fabs(cvar_hget(cvarh_vr_np_seen_screen)) < 0.02, sprintf(
                "the slide home after it: the ammo screen moved %.3f units (want 0)", cvar_hget(cvarh_vr_np_seen_screen)));
            remove(vr_np_target);
            vr_np_target = world;
            // (that last nail is still flying down the aim: in a long corridor it would reach the grunts and add to their damage)
            entity sp = find(world, classname, "spike");
            while(sp)
            {
                entity nx = find(sp, classname, "spike");
                if(sp.owner == p) remove(sp);
                sp = nx;
            }
            vr_npt_g = VR_NPT_Grunt(256, -1, 0);
            vr_npt_n = 0;
            VR_NPT_Next();
        }
    }
    else if(s == 7 || s == 8)
    {
        // Nails every 6 frames: at its head (step 7), then another grunt's body (8).
        entity g = vr_npt_g;
        float alive = (g.health > 0 && g.deadflag == DEAD_NO);
        if(vr_npt_frames == 1)
        {
            dprint(sprintf("nptest: %s, health %g\n", g.classname, g.health));
        }
        if(alive && vr_npt_n < 8 && (vr_npt_frames % 6) == 2)
        {
            vr_np_hits = 0;
            VR_NPT_NailAt(g, s == 7 ? 24 : 6);
            vr_npt_n++;
        }
        if(!alive || (vr_npt_n >= 8 && (vr_npt_frames % 6) == 5))
        {
            if(s == 7)
            {
                VR_Test_Check(!alive && vr_npt_n == 2 && vr_np_lastfactor > 1.4,
                    sprintf("headshots: the grunt died to %g (want 2), the last x%.2f", vr_npt_n, vr_np_lastfactor));
                vr_npt_g = VR_NPT_Grunt(360, -1, 0);
            }
            else
            {
                VR_Test_Check(!alive && (vr_npt_n == 3 || vr_npt_n == 4) && fabs(vr_np_lastfactor - 1) < 0.01,
                    sprintf("body shots: the grunt died to %g (want 3-4), the last x%.2f", vr_npt_n, vr_np_lastfactor));
                vr_npt_g = VR_NPT_Grunt(400, WID_NAILPISTOL, 0);
            }
            vr_npt_n = 0;
            VR_NPT_Next();
        }
    }
    else if(s == 9 || s == 10)
    {
        // An armed grunt with a nail pistol (9), with a pair (10): each gun fired as its attack fires it.
        entity a = vr_npt_g;
        if(vr_npt_frames == 2)
        {
            self = a;
            a.enemy = p;
            float n0 = VR_NPT_Spikes(a);
            if(a.vr_ag_prop) { a.vr_ag_prop.weaponinst.wi_clip = 12; VR_AG_ShootProp(a.vr_ag_prop); }
            float n1 = VR_NPT_Spikes(a);
            if(a.vr_ag_prop2) { a.vr_ag_prop2.weaponinst.wi_clip = 12; VR_AG_ShootProp(a.vr_ag_prop2); }
            float n2 = VR_NPT_Spikes(a);
            self = p;
            if(s == 9)
            {
                VR_Test_Check(a.vr_ag_prop && a.vr_ag_prop.weapon == WID_NAILPISTOL && n1 - n0 == 1,
                    sprintf("an armed grunt's nail pistol (%s): %g nails fired", a.vr_ag_prop ? a.vr_ag_prop.netname : "none",
                        n1 - n0));
                // Its slide sent back by the shot (the prop's frame 1, drawn at the same travel: vr_nailslide.cpp).
                VR_Test_Check(a.vr_ag_prop && a.vr_ag_prop.frame == 1 && a.vr_ag_prop.vr_np_slide > time,
                    sprintf("the armed grunt's slide back after its shot (its frame %g)", a.vr_ag_prop ? a.vr_ag_prop.frame : -1));
                VR_AGT_Remove(a);
                vr_npt_g = VR_NPT_Grunt(400, WID_NAILPISTOL, WID_NAILPISTOL);
                VR_NPT_Next();
            }
            else
            {
                VR_Test_Check(a.vr_ag_prop && a.vr_ag_prop2 && a.vr_ag_prop2.weapon == WID_NAILPISTOL && n1 - n0 == 1 &&
                    n2 - n1 == 1, sprintf("a pair of nail pistols: held %g, %g nails right, %g left", a.vr_ag_prop2 != world,
                        n1 - n0, n2 - n1));
                VR_AGT_RemovePair(a);
                VR_NPT_Next();
            }
        }
    }
    else if(s == 11)
    {
        // Empty and loaded guns holstered and lying ahead: the empty ones drawn locked back, as in a hand (the engine's
        // vr_np_seen_holster, vr_np_seen_prop: locked + 100 x closed); the frames the client needs to see them.
        if(vr_npt_frames == 1)
        {
            vr_npt_h3 = p.holsterweapon3; vr_npt_h3f = p.holsterweaponflags3; vr_npt_h3i = p.holsterweaponinst3;
            vr_npt_h3m = p.holsterweaponmodel3;
            vr_npt_h5 = p.holsterweapon5; vr_npt_h5f = p.holsterweaponflags5; vr_npt_h5i = p.holsterweaponinst5;
            vr_npt_h5m = p.holsterweaponmodel5;
            VR_NPT_EmptyShow(p);
        }
        if(vr_npt_frames == 8)
        {
            VR_Test_Check(cvar_hget(cvarh_vr_np_seen_holster) == 101, sprintf("holstered: the empty one drawn locked back, the "
                "loaded one closed (seen %g: locked + 100 x closed, want 101)", cvar_hget(cvarh_vr_np_seen_holster)));
            VR_Test_Check(vr_npt_prop_empty && vr_npt_prop_loaded && cvar_hget(cvarh_vr_np_seen_prop) == 101, sprintf("lying "
                "about: the empty one drawn locked back, the loaded one closed (seen %g, want 101)", cvar_hget(cvarh_vr_np_seen_prop)));
            if(vr_npt_prop_empty) { remove(vr_npt_prop_empty); vr_npt_prop_empty = world; }
            if(vr_npt_prop_loaded) { remove(vr_npt_prop_loaded); vr_npt_prop_loaded = world; }
            p.holsterweapon3 = vr_npt_h3; p.holsterweaponflags3 = vr_npt_h3f; p.holsterweaponinst3 = vr_npt_h3i;
            p.holsterweaponmodel3 = vr_npt_h3m;
            p.holsterweapon5 = vr_npt_h5; p.holsterweaponflags5 = vr_npt_h5f; p.holsterweaponinst5 = vr_npt_h5i;
            p.holsterweaponmodel5 = vr_npt_h5m;
            VRGiveEntWeapon(p, cVR_MainHand, WID_NAILPISTOL, 0, VR_NailPistol_MagSize());
            W_SetCurrentAmmoFor(cVR_MainHand);
            VR_NPT_Next();
        }
    }
    else if(s == 12)
    {
        // The re-rack in every reload mode (vr_reload_mode_npistol 0 off, 1, 2, 3): emptied (off: your nails spent, else its
        // clip), locked back; loaded again (off: nails, else its clip, as each mode's reload ends): re-racked once.
        float m = floor((vr_npt_frames - 1) / 8);
        float ph = (vr_npt_frames - 1) - m * 8;
        if(m >= 4)
        {
            cvar_set("vr_reload_mode_npistol", "3");
            p.ammo_nails = 100;
            VR_NPT_Next();
            self = os;
            return;
        }
        if(ph == 0)
        {
            cvar_set("vr_reload_mode_npistol", ftos(m));
            if(m == 0) { p.ammo_nails = 0; } else { p.ammo_nails = 100; VRSetEntWeaponClip(p, cVR_MainHand, 0); }
            W_SetCurrentAmmoFor(cVR_MainHand);
        }
        else if(ph == 3)
        {
            VR_Test_Check(VRGetWeaponFrame(cVR_MainHand) == 1, sprintf("reload mode %g: emptied, locked back (frame %g)", m,
                VRGetWeaponFrame(cVR_MainHand)));
            vr_npt_racks0 = vr_np_racks;
            if(m == 0) { p.ammo_nails = 50; } else { VRSetEntWeaponClip(p, cVR_MainHand, VR_NailPistol_MagSize()); }
            W_SetCurrentAmmoFor(cVR_MainHand);
        }
        else if(ph == 6)
        {
            VR_Test_Check(vr_np_racks == vr_npt_racks0 + 1 && VRGetWeaponFrame(cVR_MainHand) == 0, sprintf(
                "reload mode %g: loaded again, re-racked (%g racks, want 1; frame %g)", m, vr_np_racks - vr_npt_racks0,
                VRGetWeaponFrame(cVR_MainHand)));
            dprint(sprintf("nptest: the rack in reload mode %g\n", m));
        }
    }
    else if(s == 13)
    {
        // vr_nailpistol_slide_delay 0.25: emptied, locked back; a magazine seated; the slide waits (locked back, a pull
        // does nothing), then racks 0.25 s (18 frames) after the seat; then it fires.
        float f = vr_npt_frames;
        if(f == 1)
        {
            localcmd("tune vr_nailpistol_slide_delay 0.25\n");
            VRSetEntWeaponClip(p, cVR_MainHand, 0);
            W_SetCurrentAmmoFor(cVR_MainHand);
            vr_npt_rackf = 0;
        }
        else if(f == 4)
        {
            VR_Test_Check(VRGetWeaponFrame(cVR_MainHand) == 1, sprintf("delay: emptied, locked back (frame %g)",
                VRGetWeaponFrame(cVR_MainHand)));
            vr_npt_racks0 = vr_np_racks;
            vr_npt_shots0 = vr_np_shots;
            vr_npt_dry0 = vr_np_dry;
            VRSetEntWeaponClip(p, cVR_MainHand, VR_NailPistol_MagSize());
            W_SetCurrentAmmoFor(cVR_MainHand);
        }
        else if(f > 4 && vr_npt_rackf == 0 && vr_np_racks > vr_npt_racks0)
        {
            vr_npt_rackf = f;
        }
        if(f == 7) { VR_NPT_Trigger(1); }
        if(f == 9) { VR_NPT_Trigger(0); }
        if(f == 14)
        {
            VR_Test_Check(vr_np_racks == vr_npt_racks0 && vr_np_shots == vr_npt_shots0 && vr_np_dry == vr_npt_dry0 &&
                VRGetWeaponFrame(cVR_MainHand) == 1, sprintf("delay: 0.19 s after the seat, still locked back (frame %g), "
                "%g racks, a pull fired %g shots, %g dry clicks (want 0, 0, 0)", VRGetWeaponFrame(cVR_MainHand),
                vr_np_racks - vr_npt_racks0, vr_np_shots - vr_npt_shots0, vr_np_dry - vr_npt_dry0));
        }
        if(f == 30)
        {
            VR_Test_Check(vr_np_racks == vr_npt_racks0 + 1 && VRGetWeaponFrame(cVR_MainHand) == 0 && vr_npt_rackf >= 21 &&
                vr_npt_rackf <= 24, sprintf("delay: racked once at frame %g (seated at 4; want 0.25 s = 18 frames later, "
                "21-24), slide frame %g", vr_npt_rackf, VRGetWeaponFrame(cVR_MainHand)));
        }
        if(f == 32) { VR_NPT_Trigger(1); }
        if(f == 40)
        {
            VR_Test_Check(vr_np_shots == vr_npt_shots0 + 1, sprintf("delay: fires once closed (%g shots, want 1)",
                vr_np_shots - vr_npt_shots0));
            self = os;
            VR_NPT_End();
            return;
        }
    }
    self = os;
};
#endif
