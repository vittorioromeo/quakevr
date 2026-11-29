#ifdef QVR_TESTS
//
//
//
// ----------------------------------------------------------------------------
// The heavy revolver's test (vr_rv_test 1; Debug > Tests > Heavy Revolver; vr_revolver.qc)
// ----------------------------------------------------------------------------
//
// Headless, fast mode, a definite end: every check prints "rvtest: PASS|FAIL <what>", the run ends on
// "rvtest: N passed, M failed". The steps (a state machine on the game's frames, each waiting on its own condition, with
// a frame count only as a safety net):
//   1 a revolver in the main hand, six live (immersive reloading on it: vr_reload_mode_revolver 3), a target ahead.
//   2 the trigger held 0.7 s: one shot (double action); the hammer cocked (frame 1), then down with the trigger held (2),
//     at rest let go (0); the cylinder turned a chamber: the one fired under the hammer, spent.
//   3 pulls every other frame: the other five, each at least vr_revolver_cooldown after the last (and at most 3 frames
//     more), all on the target; six spent.
//   4 a seventh pull: a click, the cylinder turned all the same.
//   5 B/Y (the mock's): it swings out. 6 B/Y again: its six spent shells drop (casings), none live; empty.
//   7 three shells from the pouch, one at a time (singles, though the pouch tapes pairs), each held at a chamber's place on
//     its back face (the engine's load point): into chambers 3, 5 and 0.
//   8 a fourth by the hands (the off hand's shell at the load point: vr_mock_hand_to off lport): into the next empty one
//     to come under the hammer.
//   9 the off hand's swipes: none spins it right after a shell went in or while it holds one, nor a slow one; a
//     deliberate one does. Then a spin (900 degrees a second): it slows, stops on a chamber; the chamber under the hammer moved with its turn.
//  10 a flick of the wrist the other way (the mock's roll with vr_mock_turn_velocity 1): it swings home.
//  11 pulls until two shots: each pull a shot or a click as its chambers say, from the one after the hammer's on.
//  12 a melee swing rolling the wrist (the hand 7 m/s for 12 frames; and back: his note 2026-11-21) leaves it shut (the arm's
//     share over vr_revolver_open_flick_arm_share); past the guard's hold, a wrist flick towards its cylinder's side (the
//     hand still: his note 2026-11-22): it swings out. 13 its shells leave only by a linear push of the hand: the muzzle
//     tilted up, a flick of the wrist (720 deg/s about a wrist right under the hand), a push across it, a slower one
//     along it and one right after loading drop nothing; a push along it (1.6 m/s) throws its two spent and two live shells
//     out (two live rounds lying about), the live ones at the hand's velocity x vr_revolver_eject_impulse. Then the same
//     push in reload modes 1 and 2: nothing leaves it.
//  14 the flicks' thresholds: the force (vr_revolver_*_flick_speed) and the wrist flick (_angle), both ways.
//  15 its damage: a grunt to one slug at its head (x1.5, its head popped), another to two in its body, an ogre to 4-5 in its
//     body (vr_revolver_heavy_mult); the head pop's chance by range against the shotguns'.
//  16 an armed grunt with a revolver fires it.
//  (Every step with vr_revolver_spent_first and vr_revolver_shell_pairs off: the revolver as it was; vr_rv_test 7,
//  rvreload, tests them, below.)
//  (18 in the code.) 19 the pouch's shells by the gun in use: blue slugs (kind 9) with the revolver, red (1) with a
//     shotgun and its shell taken red. Steps 7 and 13 also check the revolver's shells blue (skin 1): those taken from the
//     pouch for it, its live ones dropped. (Its spent casings: the client's, "shells eject ... kind 1 skin 1" with
//     vr_debug_weaponfx 1.)

float vr_rvt_step;     // 0 idle
float vr_rvt_frames;   // frames into the step
float vr_rvt_seen;     // shots seen so far
float vr_rvt_last;     // the time of the last one
float vr_rvt_mingap, vr_rvt_maxgap;
float vr_rvt_hits;     // shots that hit the target
float vr_rvt_saw1, vr_rvt_saw2; // the hammer's frames seen while the trigger was held
float vr_rvt_n, vr_rvt_k;
float vr_rvt_at0;      // the chamber under the hammer before a spin
float vr_rvt_turned;   // and the turn since, degrees
float vr_rvt_prevcyl;
float vr_rvt_shots0, vr_rvt_dry0, vr_rvt_live0, vr_rvt_blue0;
string vr_rvt_want, vr_rvt_got; // the pulls' outcomes ("F" a shot, "c" a click): expected, seen
float vr_rvt_mode, vr_rvt_grip, vr_rvt_tv, vr_rvt_notarget;
float vr_rvr_step, vr_rvr_frames, vr_rvr_mode, vr_rvr_spent0, vr_rvr_pairs0; // (rvreload, vr_rv_test 7; the options' values)
vector vr_rvt_flick0, vr_rvt_flick1; // the flicks' settings before (open, close: x speed, y angle)
entity vr_rvt_player;
entity vr_rvt_target;
entity vr_rvt_g;


entity() VR_RVT_Rec = { return VRGetEntWeaponInst(vr_rvt_player, cVR_MainHand); };

// A swipe across the swung-out cylinder by the off hand at `xSpeed` m/s: the hand on its rim over the middle, moving
// round it, and the other hand's own check run as each player frame runs it (VR_Revolver_OtherHand). `xHolding`: the off
// hand holds something meanwhile. TRUE if it spun (the spin then undone: the test's own spin comes after).
float(entity rec, float xSpeed, float xHolding) VR_RVT_Swipe =
{
    entity p = vr_rvt_player;
    entity os = self;
    self = p;
    entity h = VR_Revolver_Hand(p, cVR_MainHand);
    float ok = h && VR_Revolver_Frame(cVR_MainHand); // (vr_rv_port, vr_rv_axis, vr_rv_up)
    vector radial = normalize(vr_rv_up - vr_rv_axis * (vr_rv_up * vr_rv_axis));
    vector pos0 = p.offhandpos;
    vector vel0 = p.offhandvel;
    entity held0 = p.offhand_held;
    p.offhandpos = vr_rv_port + vr_rv_axis * (RV_CYL_LEN * 0.5 * RV_SCALE) + radial * (RV_CYL_RADIUS * RV_SCALE);
    p.offhandvel = p.handvel + VR_Cross(vr_rv_axis, radial) * xSpeed;
    if(xHolding) { VR_Hand_Take(p, cVR_OffHand, rec); } // (any thing: a hand that holds one is not empty)
    float spin0 = rec.wi_rv_spin;
    rec.wi_rv_spin = 0;
    if(h) { h.rvh_spun = -10; }
    if(ok) { VR_Revolver_OtherHand(cVR_MainHand, h, rec); }
    float spun = rec.wi_rv_spin != 0;
    rec.wi_rv_spin = spin0;
    p.offhandpos = pos0;
    p.offhandvel = vel0;
    VR_Hand_Take(p, cVR_OffHand, held0);
    self = os;
    return ok && spun;
};

void() VR_RVT_End =
{
    VR_NPT_Freeze(FALSE);
    if(vr_rvt_target) { remove(vr_rvt_target); vr_rvt_target = world; }
    cvar_set("vr_reload_mode_revolver", ftos(vr_rvt_mode));
    cvar_set("vr_weapon_grip_mode", ftos(vr_rvt_grip));
    cvar_set("vr_mock_turn_velocity", ftos(vr_rvt_tv));
    if(vr_rvt_flick0 != '0 0 0')
    {
        cvar_set("vr_revolver_open_flick_speed", ftos(vr_rvt_flick0_x));
        cvar_set("vr_revolver_open_flick_angle", ftos(vr_rvt_flick0_y));
        cvar_set("vr_revolver_close_flick_speed", ftos(vr_rvt_flick1_x));
        cvar_set("vr_revolver_close_flick_angle", ftos(vr_rvt_flick1_y));
        vr_rvt_flick0 = '0 0 0';
    }
    cvar_set("vr_decap_pop_roll", "-1");
    cvar_set("vr_revolver_spent_first", ftos(vr_rvr_spent0));
    cvar_set("vr_revolver_shell_pairs", ftos(vr_rvr_pairs0));
    VR_NPT_Trigger(0);
    localcmd("vr_mock_button main secondary 0\n");
    if(!vr_rvt_notarget) vr_rvt_player.flags = vr_rvt_player.flags - (vr_rvt_player.flags & FL_NOTARGET);
    VR_Test_Verdict();
    vr_rvt_step = 0;
};

void() VR_RVT_Next = { vr_rvt_step++; vr_rvt_frames = 0; };

// The mock main hand moved this frame at `xMs` (world axes, metres a second; it reports that move's velocity).
void(vector xMs) VR_RVT_HandMove =
{
    vector d = xMs * (VRMetersToUnits() * frametime);
    localcmd(sprintf("vr_mock_hand_to main by %.4f %.4f %.4f\n", d_x, d_y, d_z));
};

// A target (a box that takes damage) `xDist` ahead along the main hand's aim, from its muzzle.
void(float xDist) VR_RVT_Target =
{
    entity os = self;
    self = vr_rvt_player;
    makevectors(VRGetWeaponFireRot(cVR_MainHand));
    vector at = VRGetMuzzlePos(cVR_MainHand) + v_forward * xDist;
    self = os;
    entity t = spawn();
    t.classname = "rv_target";
    t.solid = SOLID_BBOX;
    t.movetype = MOVETYPE_NONE;
    t.takedamage = DAMAGE_YES;
    t.health = 100000;
    setsize(t, '-24 -24 -24', '24 24 24');
    setorigin(t, at);
    vr_rvt_target = t;
};

// A slug of the player's into `g` at its height `xUp` above its origin (-1: its head zone's middle, vr_decap.qc), from 48
// units in front of it.
void(entity g, float xUp) VR_RVT_SlugAt =
{
    entity os = self;
    self = vr_rvt_player;
    vector to = g.origin + '0 0 1' * xUp;
    if(xUp < 0 && VR_Decap_HeadZone(g))
    {
        makevectors('0 1 0' * g.angles_y);
        to = g.origin + v_forward * xHeadForward + VR_HeadSide(v_forward) + '0 0 1' * xHeadUp;
    }
    vector from = to + normalize(vr_rvt_player.origin - g.origin) * 48;
    from_z = to_z;
    VR_Revolver_SlugFrom(from, normalize(to - from), 128);
    self = os;
};

// The point at chamber `c`'s place on the swung-out cylinder's back face in the main hand (as VR_Revolver_ChamberFor
// reads it), 0.4 units back from it.
vector(float c) VR_RVT_ChamberPoint =
{
    entity os = self;
    self = vr_rvt_player;
    VR_Revolver_Frame(cVR_MainHand);
    entity r = VR_RVT_Rec();
    float a = (90 + 60 * c + VR_Revolver_CylAngle(r) + RV_SWING) * 0.0174533;
    vector at = vr_rv_port + (vr_rv_left * cos(a) + vr_rv_up * sin(a)) * (1.45 * RV_SCALE) - vr_rv_axis * 0.4;
    self = os;
    return at;
};

// A grunt (an ogre: `xOgre`) `xDist` ahead of the player turned `xYaw` degrees off its facing (each its own way: the
// last one's body never in the next one's way), facing it, on its feet (Killed skips a MOVETYPE_NONE thing's Quake VR
// dying, its head pop with it); shot once it has started (walkmonster_start_go: it takes damage).
entity(float xDist, float xYaw, float xOgre) VR_RVT_Monster =
{
    entity p = vr_rvt_player;
    makevectors('0 1 0' * (p.angles_y + xYaw));
    traceline(p.origin, p.origin + v_forward * xDist, FALSE, p);
    vector at = trace_endpos - v_forward * (trace_fraction < 1 ? 40 : 0);
    entity os = self;
    self = spawn();
    self.classname = xOgre ? "monster_ogre" : "monster_army";
    setorigin(self, at);
    self.angles_y = vectoyaw(p.origin - at);
    // A plain grunt, not its armed replacement (vr_agrunt_repl, on by default): the gun an armed one holds before its
    // chest stops a body slug (VR_AGS_Shot), as in the game, and its weapon is a random roll (smallfix, 2026-11-21).
    float repl = cvar_hget(cvarh_vr_agrunt_repl);
    cvar_set("vr_agrunt_repl", "0");
    if(xOgre) { monster_ogre(); } else { monster_army(); }
    cvar_set("vr_agrunt_repl", ftos(repl));
    droptofloor();
    entity m = self;
    self = os;
    return m;
};

// What `xPulls` pulls do from now (the chambers as they are): "F" a shot, "c" a click, until `xShots` shots.
string(entity r, float xShots) VR_RVT_Expect =
{
    string s = "";
    float n = 0;
    for(float k = 1; k <= 12 && n < xShots; k++)
    {
        if(VR_Revolver_Chamber(r, r.wi_rv_at + k) == 1)
        {
            s = strcat(s, "F");
            n++;
        }
        else
        {
            s = strcat(s, "c");
        }
    }
    return s;
};

float() VR_RVT_LiveRounds =
{
    float n = 0;
    entity e = find(world, classname, VR_RELOAD_CLASS);
    while(e)
    {
        if(e.vr_ammo_aid == AID_SHELLS && !e.carry_player) { n++; }
        e = find(e, classname, VR_RELOAD_CLASS);
    }
    return n;
};

// The live shells lying about drawn as the blue slug (skin 1, the revolver's).
float() VR_RVT_BlueRounds =
{
    float n = 0;
    entity e = find(world, classname, VR_RELOAD_CLASS);
    while(e)
    {
        if(e.vr_ammo_aid == AID_SHELLS && !e.carry_player && e.skin == 1) { n++; }
        e = find(e, classname, VR_RELOAD_CLASS);
    }
    return n;
};

void() VR_RVT_Flicks =
{
    entity h = spawn();
    float dt = 1 / 72;
    float r1 = 0;
    float k;
    // The force and the wrist flick towards the cylinder's side: 400 deg/s for 0.1 s (40 deg) swings it out.
    for(k = 0; k < 8 && !r1; k++) { r1 = VR_Revolver_FlickRate(h, 400, dt); }
    VR_Test_Check(r1 == 1, sprintf("a flick of 400 deg/s: out after %g frames (%.0f deg)", k, k * 400 * dt));
    // Too weak (300 < 350 deg/s), however far.
    h.rvh_fo = h.rvh_fop = h.rvh_fc = h.rvh_fcp = 0;
    float r2 = 0;
    for(k = 0; k < 20 && !r2; k++) { r2 = VR_Revolver_FlickRate(h, 300, dt); }
    VR_Test_Check(r2 == 0, sprintf("a roll of 300 deg/s for 20 frames (83 deg): nothing (%g)", r2));
    // Strong but short (900 deg/s for 2 frames: 25 < 30 deg), then still.
    h.rvh_fo = h.rvh_fop = h.rvh_fc = h.rvh_fcp = 0;
    float r3 = VR_Revolver_FlickRate(h, 900, dt) + VR_Revolver_FlickRate(h, 900, dt) + VR_Revolver_FlickRate(h, 0, dt);
    VR_Test_Check(r3 == 0, sprintf("a jerk of 900 deg/s for 25 deg: nothing (%g)", r3));
    // Home: -350 deg/s for 0.1 s (35 deg) swings it home; -250 (< 300) never.
    h.rvh_fo = h.rvh_fop = h.rvh_fc = h.rvh_fcp = 0;
    float r4 = 0;
    for(k = 0; k < 8 && !r4; k++) { r4 = VR_Revolver_FlickRate(h, -350, dt); }
    h.rvh_fo = h.rvh_fop = h.rvh_fc = h.rvh_fcp = 0;
    float r5 = 0;
    for(k = 0; k < 20 && !r5; k++) { r5 = VR_Revolver_FlickRate(h, -250, dt); }
    VR_Test_Check(r4 == -1 && r5 == 0, sprintf("the other way: -350 deg/s home (%g), -250 deg/s nothing (%g)", r4, r5));
    // Customized: a lighter force (200) takes 300 deg/s; a longer wrist flick (60 deg) needs more of it.
    float s0 = cvar_hget(cvarh_vr_revolver_open_flick_speed);
    float a0 = cvar_hget(cvarh_vr_revolver_open_flick_angle);
    cvar_set("vr_revolver_open_flick_speed", "200");
    cvar_set("vr_revolver_open_flick_angle", "60");
    h.rvh_fo = h.rvh_fop = h.rvh_fc = h.rvh_fcp = 0;
    float r6 = 0;
    for(k = 0; k < 30 && !r6; k++) { r6 = VR_Revolver_FlickRate(h, 300, dt); }
    VR_Test_Check(r6 == 1 && k >= 14, sprintf("customized (200 deg/s, 60 deg): 300 deg/s out after %g frames (%.0f deg)", k,
        k * 300 * dt));
    cvar_set("vr_revolver_open_flick_speed", ftos(s0));
    cvar_set("vr_revolver_open_flick_angle", ftos(a0));
    // The time window: a slow roll (50 deg/s, 30 deg takes 0.6 s) never opens within 0.25 s, does within 1 s. Also how long
    // today's default flick (30 deg at 350 deg/s) takes.
    float w0 = cvar_hget(cvarh_vr_revolver_open_flick_time);
    cvar_set("vr_revolver_open_flick_speed", "50");
    cvar_set("vr_revolver_open_flick_angle", "30");
    cvar_set("vr_revolver_open_flick_time", "0.25");
    h.rvh_fo = h.rvh_fop = h.rvh_fot = h.rvh_fc = h.rvh_fcp = h.rvh_fct = 0;
    float r7 = 0;
    for(k = 0; k < 60 && !r7; k++) { r7 = VR_Revolver_FlickRate(h, 50, dt); }
    cvar_set("vr_revolver_open_flick_time", "1");
    h.rvh_fo = h.rvh_fop = h.rvh_fot = h.rvh_fc = h.rvh_fcp = h.rvh_fct = 0;
    float r8 = 0;
    for(k = 0; k < 60 && !r8; k++) { r8 = VR_Revolver_FlickRate(h, 50, dt); }
    VR_Test_Check(r7 == 0 && r8 == 1, sprintf("a slow 30 deg roll over 0.6 s: window 0.25 s nothing (%g), window 1 s out after %g frames", r7, k));
    cvar_set("vr_revolver_open_flick_speed", ftos(s0));
    cvar_set("vr_revolver_open_flick_angle", ftos(a0));
    cvar_set("vr_revolver_open_flick_time", ftos(w0));
    h.rvh_fo = h.rvh_fop = h.rvh_fot = h.rvh_fc = h.rvh_fcp = h.rvh_fct = 0;
    float r9 = 0;
    for(k = 0; k < 60 && !r9; k++) { r9 = VR_Revolver_FlickRate(h, 350, dt); }
    VR_Test_Check(r9 == 1, sprintf("default flick (30 deg at 350 deg/s): out after %g frames = %.3f s (window %g s)", k, k * dt, w0));
    // The force: the roll plus the hand's motion the same way (150 deg/s per m/s, at most the roll again); the hand alone none.
    float hw0 = cvar_hget(cvarh_vr_revolver_flick_hand_weight);
    float hc0 = cvar_hget(cvarh_vr_revolver_flick_hand_cap);
    cvar_set("vr_revolver_flick_hand_weight", "150");
    cvar_set("vr_revolver_flick_hand_cap", "1");
    VR_Test_Check(VR_Revolver_FlickForce(0, 3) == 0 && VR_Revolver_FlickForce(5, 3) == 10 && VR_Revolver_FlickForce(250, 1) == 400 &&
        VR_Revolver_FlickForce(400, -1) == 400 && VR_Revolver_FlickForce(-250, -1) == -400 && VR_Revolver_FlickForce(-250, 1) == -250,
        sprintf("the flick's force: hand alone %g, 250 deg/s with 1 m/s %g, against it %g", VR_Revolver_FlickForce(0, 3),
            VR_Revolver_FlickForce(250, 1), VR_Revolver_FlickForce(400, -1)));
    cvar_set("vr_revolver_flick_hand_weight", ftos(hw0));
    cvar_set("vr_revolver_flick_hand_cap", ftos(hc0));
    // The swing guard (his notes 2026-11-21, a melee swing opened it; 2026-11-22, a wrist flick no longer did): the arm's
    // share of the hand's motion over 0.45 refused, held 0.35 s after, and after a blow; 1 no guard.
    float gs0 = cvar_hget(cvarh_vr_revolver_open_flick_arm_share);
    float gh0 = cvar_hget(cvarh_vr_revolver_open_swing_hold);
    cvar_set("vr_revolver_open_flick_arm_share", "0.45");
    cvar_set("vr_revolver_open_swing_hold", "0.35");
    h.rvh_swing = 0;
    float g1 = VR_Revolver_SwingGuard(h, 0.3, -1);
    float g2 = VR_Revolver_SwingGuard(h, 0.6, -1);
    float g3 = VR_Revolver_SwingGuard(h, 0.1, -1);
    h.rvh_swing = time - 0.4;
    float g4 = VR_Revolver_SwingGuard(h, 0.1, -1);
    float g5 = VR_Revolver_SwingGuard(h, 0.1, 0.1);
    float g6 = VR_Revolver_SwingGuard(h, 0.1, 0.5);
    cvar_set("vr_revolver_open_flick_arm_share", "1");
    float g7 = VR_Revolver_SwingGuard(h, 1, 0);
    cvar_set("vr_revolver_open_flick_arm_share", ftos(gs0));
    cvar_set("vr_revolver_open_swing_hold", ftos(gh0));
    // The share itself: 0.3 m of the arm's to 0.1 of the wrist's 0.75; still 0.
    h.rvh_arm = 0.3;
    h.rvh_wrist = 0.1;
    float s1 = VR_Revolver_ArmShare(h);
    h.rvh_arm = h.rvh_wrist = 0;
    float s2 = VR_Revolver_ArmShare(h);
    VR_Test_Check(!g1 && g2 && g3 && !g4 && g5 && !g6 && !g7,
        sprintf("the swing guard: a flick with the arm's share 0.3 goes (%g), 0.6 refused (%g), right after (%g), 0.4 s after goes (%g); "
            "0.1 s after a blow refused (%g), 0.5 s after goes (%g); off goes (%g)", g1, g2, g3, g4, g5, g6, g7));
    VR_Test_Check(fabs(s1 - 0.75) < 0.001 && s2 == 0, sprintf("the arm's share: 0.3 m to the wrist's 0.1 m %g (want 0.75), still %g", s1, s2));
    // The eject push, accumulated (its defaults: 5 cm, reaching 1 m/s): a curved push with a wiggling wrist goes; a wiggle in
    // place, a sweep far off the way, a fast turn and a slow push don't.
    float pe0 = cvar_hget(cvarh_vr_revolver_eject_speed);
    cvar_set("vr_revolver_eject_speed", "1");
    float p1 = 0;
    for(k = 0; k < 40 && !p1; k++) { p1 = VR_Revolver_PushStep(h, 1.5, (k & 1) ? 75 : 20, (k & 4) ? 900 : 200, dt); }
    float p1k = k;
    h.rvh_ejrun = h.rvh_ejpeak = h.rvh_ejframes = 0;
    float p2 = 0;
    for(k = 0; k < 40 && !p2; k++) { p2 = VR_Revolver_PushStep(h, (k & 2) ? -1.2 : 1.2, 10, 100, dt); }
    h.rvh_ejrun = h.rvh_ejpeak = h.rvh_ejframes = 0;
    float p3 = 0;
    for(k = 0; k < 40 && !p3; k++) { p3 = VR_Revolver_PushStep(h, 1.5, 75, 100, dt); }
    h.rvh_ejrun = h.rvh_ejpeak = h.rvh_ejframes = 0;
    float p4 = 0;
    for(k = 0; k < 40 && !p4; k++) { p4 = VR_Revolver_PushStep(h, 1.9, 10, 900, dt); }
    h.rvh_ejrun = h.rvh_ejpeak = h.rvh_ejframes = 0;
    float p5 = 0;
    for(k = 0; k < 40 && !p5; k++) { p5 = VR_Revolver_PushStep(h, 0.8, 10, 100, dt); }
    h.rvh_ejrun = h.rvh_ejpeak = h.rvh_ejframes = 0;
    cvar_set("vr_revolver_eject_speed", ftos(pe0));
    VR_Test_Check(p1 == 1 && p2 == 0 && p3 == 0 && p4 == 0 && p5 == 0,
        sprintf("the eject push: curved and wiggling goes after %g frames (%g); wiggle %g, far off %g, fast turn %g, slow %g (want 0)", p1k, p1, p2, p3, p4, p5));
    remove(h);
};

// ----------------------------------------------------------------------------
// vr_rv_test 6 (his note 2026-11-21: in AD and Quoth, whose shells fly as projectiles, a heavy revolver's headshot never
// popped the head; hitscan's always did): the same shot by both paths, fired as W_FireRevolver fires it (its slug's
// state, FireBullets from the main hand's muzzle), at a plain grunt 160 units ahead: hitscan (vr_ad_projectiles 1) at its
// head pops it, at its body does not; AD's projectile slug (vr_ad_projectiles 2; Quoth's maps play under AD's rules) the
// same; AD's shotgun blast at a head still pops it (vr_decap_pop_roll 0); a slug into an ogre's body (200 units) deals as
// much by AD's path as by hitscan (its big-body rule, vr_revolver_heavy_mult; vr_revolver_dmg_random 0 meanwhile). Each
// case waits for its shot to land (the victim hurt), then 30 frames for the ragdoll's pop; 150 frames without a hit: FAIL
// timed out. Ends with "rvpop: N passed, M failed".
float vr_rvp_on;
float vr_rvp_case;     // 0..6: 0-1 hitscan head/body, 2-3 AD's, 4 AD's shotgun, 5-6 an ogre's body hitscan/AD's
float vr_rvp_frames;   // into the case
float vr_rvp_hitat;    // the frame the victim was hurt (0: not yet)
float vr_rvp_pops0, vr_rvp_health0, vr_rvp_ogre;
float vr_rvp_proj0, vr_rvp_roll0, vr_rvp_spread0, vr_rvp_random0, vr_rvp_posdmg0;
entity vr_rvp_g;
float VR_RVP_CASES = 7;

void(float xCase) VR_RVP_Start =
{
    vr_rvp_case = xCase;
    vr_rvp_frames = 0;
    vr_rvp_hitat = 0;
    cvar_set("vr_ad_projectiles", (xCase < 2 || xCase == 5) ? "1" : "2");
    cvar_set("vr_decap_pop_roll", xCase == 4 ? "0" : ftos(vr_rvp_roll0));
    cvar_set("vr_positional_damage", xCase >= 5 ? "0" : ftos(vr_rvp_posdmg0)); // (the ogre's: whichever part each path's hit point is on)
    // (Each case's victim removed after it: one place for the grunts, another for the ogres, clear of the heads popped.)
    vr_rvp_g = VR_RVT_Monster(160, xCase >= 5 ? 30 : 0, xCase >= 5);
    vr_rvp_g.enemy = vr_rvt_player;
    vr_rvp_g.th_pain = SUB_NullPain;
    vr_rvp_pops0 = vr_decap_pops;
    vr_rvp_health0 = vr_rvp_g.health;
};

void() VR_RVP_Fire =
{
    entity g = vr_rvp_g;
    entity os = self;
    self = vr_rvt_player;
    float head = vr_rvp_case == 0 || vr_rvp_case == 2 || vr_rvp_case == 4;
    vector to = g.origin + '0 0 1' * (vr_rvp_case >= 5 ? 0 : 6);
    if(head && VR_Decap_HeadZone(g))
    {
        makevectors('0 1 0' * g.angles_y);
        to = g.origin + v_forward * xHeadForward + VR_HeadSide(v_forward) + '0 0 1' * xHeadUp;
    }
    vector dir = normalize(to - VRGetMuzzlePos(cVR_MainHand));
    float ad = AD_Pellets(self);
    if(vr_rvp_case == 4)
    {
        VRGiveEntWeapon(self, cVR_MainHand, WID_SHOTGUN, 0, 6);
        vr_pellet_damage = cvar_hget(cvarh_vr_dmg_shotgun); // (W_FireShotgun's)
        vr_decap_weapon = QVR_DECAP_SHOTGUN;
        FireBullets(cVR_MainHand, 6, dir, '0 0 0');
        vr_decap_weapon = 0;
        vr_pellet_damage = 0;
    }
    else
    {
        VRGiveEntWeapon(self, cVR_MainHand, WID_REVOLVER, 0, RV_CHAMBERS);
        VR_Revolver_SlugBegin(); // (W_FireRevolver's)
        FireBullets(cVR_MainHand, 1, dir, '0 0 0');
        VR_Revolver_SlugEnd();
    }
    dprint(sprintf("rvpop: case %g fired at %s's %s, AD's pellets %g\n", vr_rvp_case, g.classname, head ? "head" : "body", ad));
    self = os;
};

void() VR_RVP_Frame =
{
    entity g = vr_rvp_g;
    vr_rvp_frames++;
    if(g.health > 0)
    {
        g.nextthink = 0; // (it stands as it is: no attack, no grenade into the next one)
    }
    if(vr_rvp_frames == 2)
    {
        vr_rvp_health0 = g.health; // (its health as it has started: walkmonster_start_go's)
        VR_RVP_Fire();
    }
    if(vr_rvp_frames > 2 && !vr_rvp_hitat && (g.health < vr_rvp_health0 || g.vr_decap_died || g.deadflag != DEAD_NO))
    {
        vr_rvp_hitat = vr_rvp_frames;
    }
    float timedout = vr_rvp_frames >= 150;
    if(!(vr_rvp_hitat && vr_rvp_frames >= vr_rvp_hitat + 30) && !timedout)
    {
        return;
    }
    float c = vr_rvp_case;
    string path = (c < 2 || c == 5) ? "hitscan" : "AD's projectile";
    float popped = vr_decap_pops > vr_rvp_pops0 || g.vr_headless;
    if(timedout)
    {
        VR_Test_Check(FALSE, sprintf("case %g (%s): timed out, the shot never hurt it", c, path));
    }
    else if(c == 0 || c == 2)
    {
        VR_Test_Check(popped, sprintf("%s slug at a grunt's head: popped %g (pops %g, headless %g, health %g)", path, popped,
            vr_decap_pops - vr_rvp_pops0, g.vr_headless, g.health));
    }
    else if(c == 1 || c == 3)
    {
        VR_Test_Check(!popped, sprintf("%s slug at a grunt's body: popped %g (want 0; health %g)", path, popped, g.health));
    }
    else if(c == 4)
    {
        VR_Test_Check(popped, sprintf("%s shotgun blast at a grunt's head: popped %g", path, popped));
    }
    else
    {
        // (AD's pellet: vr_dmg_revolver x vr_ad_pellet_damage, at 1 hitscan's slug.)
        float dealt = vr_rvp_health0 - g.health;
        float scale = max(0.001, c == 6 ? cvar_hget(cvarh_vr_ad_pellet_damage) : 1);
        if(c == 5)
        {
            vr_rvp_ogre = dealt;
            VR_Test_Check(dealt > 0, sprintf("%s slug into an ogre's body: %.1f dealt", path, dealt));
        }
        else
        {
            // (Within 8 percent: without the big-body rule it was 1.75 times off.)
            float near = fabs(dealt / scale - vr_rvp_ogre) <= 0.08 * vr_rvp_ogre;
            VR_Test_Check(near, sprintf("%s slug into an ogre's body: %.1f dealt (%.1f at vr_ad_pellet_damage 1; hitscan's %.1f; vr_revolver_heavy_mult %g)",
                path, dealt, dealt / scale, vr_rvp_ogre, cvar_hget(cvarh_vr_revolver_heavy_mult)));
        }
    }
    remove(g);
    vr_rvp_g = world;
    if(c + 1 < VR_RVP_CASES)
    {
        VR_RVP_Start(c + 1);
        return;
    }
    cvar_set("vr_ad_projectiles", ftos(vr_rvp_proj0));
    cvar_set("vr_decap_pop_roll", ftos(vr_rvp_roll0));
    cvar_set("vr_ad_pellet_spread", ftos(vr_rvp_spread0));
    cvar_set("vr_revolver_dmg_random", ftos(vr_rvp_random0));
    cvar_set("vr_positional_damage", ftos(vr_rvp_posdmg0));
    if(!vr_rvt_notarget) vr_rvt_player.flags = vr_rvt_player.flags - (vr_rvt_player.flags & FL_NOTARGET);
    vr_rvp_on = FALSE;
    VR_Test_Verdict();
};

// ----------------------------------------------------------------------------
// vr_rv_test 7 (rvreload): the revolver's reload options (his note 2026-11-27). Ends on "rvreload: N passed, M failed".
//   1 a revolver in the main hand (immersive reloading on it), both options on.
//   2 swung out holding L S L S - L, B/Y: only the two spent shells drop; the motions' guard holds while the rod is out.
//   3 B/Y again: the three live ones drop as rounds (none spent left).
//   4 none spent (L L - L - -): one eject drops all three; vr_revolver_spent_first 0: L S L S - L all at once; the guard
//     only with the option on.
//   5 the pouch's taped pair of slugs (blue, the pair's model) between chambers 3 and 4: both in at once (the second
//     shell's sound); one place left: a single slug; a pair with one empty chamber (a spent one not yet out): one in, the
//     other kept in the hand; vr_revolver_shell_pairs 0: a single slug from the pouch, a loose pair loads one at a time.
// ----------------------------------------------------------------------------

// The rounds lying about cleared (between the checks: none rolls back in by contact).
void() VR_RVR_ClearRounds =
{
    entity e = find(world, classname, VR_RELOAD_CLASS);
    while(e)
    {
        entity nx = find(e, classname, VR_RELOAD_CLASS);
        if(!e.carry_player) { remove(e); }
        e = nx;
    }
};

float(string xClass) VR_RVR_CountClass =
{
    float n = 0;
    entity e = find(world, classname, xClass);
    while(e)
    {
        n++;
        e = find(e, classname, xClass);
    }
    return n;
};

// The revolver of record `r` set to `xBits` (VR_Revolver_Chamber's base-4 digits) swung out, its clip its live ones.
void(entity r, float xBits) VR_RVR_Set =
{
    r.wi_rv = xBits;
    r.wi_rv_open = 1;
    VRSetEntWeaponClip(vr_rvt_player, cVR_MainHand, VR_Revolver_Count(r, 1));
    vr_rv_ej_spent = vr_rv_ej_live = vr_rv_loaded = 0;
};

void() VR_RVR_End =
{
    VR_RVR_ClearRounds();
    VR_NPT_Freeze(FALSE);
    cvar_set("vr_reload_mode_revolver", ftos(vr_rvr_mode));
    cvar_set("vr_revolver_spent_first", ftos(vr_rvr_spent0));
    cvar_set("vr_revolver_shell_pairs", ftos(vr_rvr_pairs0));
    cvar_set("vr_weapon_grip_mode", ftos(vr_rvt_grip));
    localcmd("vr_mock_button main secondary 0\n");
    if(!vr_rvt_notarget) vr_rvt_player.flags = vr_rvt_player.flags - (vr_rvt_player.flags & FL_NOTARGET);
    vr_rvr_step = 0;
    VR_Test_Verdict();
};

void() VR_RVR_Next = { vr_rvr_step++; vr_rvr_frames = 0; };

// L S L S - L: chambers 0..5 (VR_Revolver_Chamber's digits: 1 live, 2 spent).
float VR_RVR_LSLS_L = 1 + 4 * 2 + 16 * 1 + 64 * 2 + 256 * 0 + 1024 * 1;

void() VR_RVR_Frame =
{
    entity p = vr_rvt_player;
    entity os = self;
    self = p;
    vr_rvr_frames++;
    entity rec = VR_RVT_Rec();
    entity h = VR_Revolver_Hand(p, cVR_MainHand);
    float s = vr_rvr_step;
    if(vr_rvr_frames > 72 * 10 || (s > 1 && !rec)) // (a safety net only: a stuck step, the revolver gone)
    {
        VR_Test_Check(FALSE, sprintf("step %g timed out or its revolver is gone (%s in the main hand)", s,
            WeaponIdToWeaponName(VRGetEntWeapon(p, cVR_MainHand))));
        VR_RVR_End();
        self = os;
        return;
    }
    if(s == 1)
    {
        if(time < p.vr_readytime) { vr_rvr_frames = 0; }
        else if(vr_rvr_frames == 1) { localcmd("vr_mock_hand main 0.15 1.2 -0.45 70 0 0\n"); }
        else if(vr_rvr_frames == 12)
        {
            cvar_set("vr_reload_mode_revolver", "3");
            cvar_set("vr_revolver_spent_first", "1");
            cvar_set("vr_revolver_shell_pairs", "1");
            p.flags = p.flags | FL_GODMODE;
            p.ammo_shells = 100;
            VR_WeaponUtil_EntAddWeapon(p, WID_REVOLVER);
            VRGiveEntWeapon(p, cVR_MainHand, WID_REVOLVER, 0, RV_CHAMBERS);
            W_SetCurrentAmmoFor(cVR_MainHand);
            if(VRGetEntWeapon(p, cVR_OffHand) != WID_FIST) { VRGiveEntWeapon(p, cVR_OffHand, WID_FIST, 0, 0); }
        }
        else if(vr_rvr_frames == 16)
        {
            VR_Test_Check(rec && VR_Reload_ManualInHand(p, cVR_MainHand), "a revolver in the main hand, loaded by hand");
            if(rec) { VR_RVR_Set(rec, VR_RVR_LSLS_L); }
            VR_RVR_Next();
        }
    }
    else if(s == 2)
    {
        if(vr_rvr_frames == 30) { localcmd("vr_mock_button main secondary 1\n"); }
        if(vr_rvr_frames == 33) { localcmd("vr_mock_button main secondary 0\n"); }
        if(vr_rv_ej_spent + vr_rv_ej_live > 0 || vr_rvr_frames == 60)
        {
            VR_Test_Check(vr_rv_ej_spent == 2 && vr_rv_ej_live == 0 && VR_Revolver_Count(rec, 1) == 3 && VR_Revolver_Count(rec, 2) == 0 && VRGetWeaponClip(cVR_MainHand) == 3,
                sprintf("B/Y, spent first: %g spent and %g live dropped (want 2, 0), chambers %s, clip %g (want 3)",
                    vr_rv_ej_spent, vr_rv_ej_live, VR_Revolver_Desc(rec), VRGetWeaponClip(cVR_MainHand)));
            VR_Test_Check(!VR_Revolver_EjectReady(h), "right after it the motions don't eject again (the rod still out)");
            VR_RVR_Next();
        }
    }
    else if(s == 3)
    {
        if(vr_rvr_frames == 30) { localcmd("vr_mock_button main secondary 1\n"); }
        if(vr_rvr_frames == 33) { localcmd("vr_mock_button main secondary 0\n"); }
        if(vr_rv_ej_live > 0 || vr_rvr_frames == 60)
        {
            VR_Test_Check(vr_rv_ej_spent == 2 && vr_rv_ej_live == 3 && VR_Revolver_Desc(rec) == "------" &&
                VRGetWeaponClip(cVR_MainHand) == 0 && VR_RVT_BlueRounds() >= 3,
                sprintf("B/Y again: the live ones too: %g spent, %g live in all (want 2, 3), chambers %s, clip %g, %g blue rounds lying",
                    vr_rv_ej_spent, vr_rv_ej_live, VR_Revolver_Desc(rec), VRGetWeaponClip(cVR_MainHand), VR_RVT_BlueRounds()));
            VR_RVR_ClearRounds();
            VR_RVR_Next();
        }
    }
    else if(s == 4 && vr_rvr_frames == 2)
    {
        VR_RVR_Set(rec, 1 + 4 * 1 + 64 * 1); // L L - L - -
        VR_Revolver_Eject(cVR_MainHand, rec, "test: none spent", '0 0 0');
        VR_Test_Check(vr_rv_ej_spent == 0 && vr_rv_ej_live == 3 && VR_Revolver_Desc(rec) == "------" && VRGetWeaponClip(cVR_MainHand) == 0,
            sprintf("none spent: all at once: %g spent, %g live (want 0, 3), chambers %s", vr_rv_ej_spent, vr_rv_ej_live,
                VR_Revolver_Desc(rec)));
        cvar_set("vr_revolver_spent_first", "0");
        VR_RVR_Set(rec, VR_RVR_LSLS_L);
        VR_Revolver_Eject(cVR_MainHand, rec, "test: the option off", '0 0 0');
        VR_Test_Check(vr_rv_ej_spent == 2 && vr_rv_ej_live == 3 && VR_Revolver_Desc(rec) == "------" && VRGetWeaponClip(cVR_MainHand) == 0,
            sprintf("spent first off: all at once, as before: %g spent, %g live (want 2, 3), chambers %s", vr_rv_ej_spent,
                vr_rv_ej_live, VR_Revolver_Desc(rec)));
        float offReady = VR_Revolver_EjectReady(h);
        cvar_set("vr_revolver_spent_first", "1");
        float onReady = VR_Revolver_EjectReady(h);
        h.rvh_rod = time - 0.01;
        VR_Test_Check(offReady && !onReady && VR_Revolver_EjectReady(h),
            sprintf("the motions' guard: off %g (want 1), on with the rod out %g (want 0), on after %g (want 1)", offReady,
                onReady, VR_Revolver_EjectReady(h)));
        VR_RVR_ClearRounds();
        VR_RVR_Next();
    }
    else if(s == 5 && vr_rvr_frames == 2)
    {
        // The pair between chambers 3 and 4.
        VR_RVR_Set(rec, 0);
        float before = p.ammo_shells;
        VR_Reload_Take(cVR_OffHand);
        entity sh = VR_Carry_Held(p, cVR_OffHand);
        VR_Test_Check(sh && sh.vr_ammo_count == 2 && sh.skin == 1 && sh.model == VR_RELOAD_PAIR && p.ammo_shells == before - 2,
            sprintf("the pouch with the revolver: %g slugs (want a pair), skin %g (want 1), %s, shells %g -> %g",
                sh ? sh.vr_ammo_count : -1, sh ? sh.skin : -1, sh ? sh.model : "nothing", before, p.ammo_shells));
        float used = FALSE;
        float snd0 = VR_RVR_CountClass("vr_reload_shell2");
        if(sh)
        {
            setorigin(sh, (VR_RVT_ChamberPoint(3) + VR_RVT_ChamberPoint(4)) * 0.5);
            used = VR_Revolver_LoadInto(cVR_MainHand, sh, TRUE);
        }
        float lo = min(vr_rv_lastch, vr_rv_lastch2);
        float hi = max(vr_rv_lastch, vr_rv_lastch2);
        VR_Test_Check(used && vr_rv_loaded == 2 && lo == 3 && hi == 4 && VRGetWeaponClip(cVR_MainHand) == 2 &&
            VR_Carry_Held(p, cVR_OffHand) == world && VR_RVR_CountClass("vr_reload_shell2") == snd0 + 1,
            sprintf("the pair at chambers 3-4: used %g, %g in (want 2) into %g and %g, clip %g, chambers %s, the second shell's sound %g",
                used, vr_rv_loaded, vr_rv_lastch, vr_rv_lastch2, VRGetWeaponClip(cVR_MainHand), VR_Revolver_Desc(rec),
                VR_RVR_CountClass("vr_reload_shell2") - snd0));
        // One place left (five live): a single slug.
        VR_RVR_Set(rec, 1 + 4 + 16 + 64 + 256);
        VR_Reload_Take(cVR_OffHand);
        sh = VR_Carry_Held(p, cVR_OffHand);
        float single = sh ? sh.vr_ammo_count : -1;
        if(sh)
        {
            setorigin(sh, VR_RVT_ChamberPoint(5));
            VR_Revolver_LoadInto(cVR_MainHand, sh, TRUE);
        }
        VR_Test_Check(single == 1 && vr_rv_loaded == 1 && VRGetWeaponClip(cVR_MainHand) == 6,
            sprintf("one place left: the pouch gives %g (want 1), loaded %g, clip %g (want 6)", single, vr_rv_loaded,
                VRGetWeaponClip(cVR_MainHand)));
        // L L L L S -: two places (a spent one not yet out), one empty chamber: one in, the other kept in the hand.
        VR_RVR_Set(rec, 1 + 4 + 16 + 64 + 256 * 2);
        VR_Reload_Take(cVR_OffHand);
        sh = VR_Carry_Held(p, cVR_OffHand);
        float took = sh ? sh.vr_ammo_count : -1;
        used = FALSE;
        if(sh)
        {
            setorigin(sh, VR_RVT_ChamberPoint(5));
            used = VR_Revolver_LoadInto(cVR_MainHand, sh, TRUE);
        }
        entity kept = VR_Carry_Held(p, cVR_OffHand);
        VR_Test_Check(took == 2 && !used && vr_rv_loaded == 1 && vr_rv_lastch == 5 && vr_rv_lastch2 < 0 && kept &&
            kept.vr_ammo_count == 1 && kept.model == VR_RELOAD_SHELL && VRGetWeaponClip(cVR_MainHand) == 5,
            sprintf("a pair with one empty chamber: took %g, %g in (chamber %g), %g kept in the hand, clip %g (want 2, 1, 5, 1, 5)",
                took, vr_rv_loaded, vr_rv_lastch, kept ? kept.vr_ammo_count : 0, VRGetWeaponClip(cVR_MainHand)));
        if(kept)
        {
            VR_Hand_Release(p, cVR_OffHand, "test");
            kept.carry_player = world;
            remove(kept);
        }
        // The option off: a single slug from the pouch; a loose pair loads one shell at a time.
        cvar_set("vr_revolver_shell_pairs", "0");
        VR_RVR_Set(rec, 0);
        VR_Reload_Take(cVR_OffHand);
        sh = VR_Carry_Held(p, cVR_OffHand);
        single = sh ? sh.vr_ammo_count : -1;
        if(sh)
        {
            setorigin(sh, VR_RVT_ChamberPoint(2));
            VR_Revolver_LoadInto(cVR_MainHand, sh, TRUE);
        }
        entity loose = VR_Reload_MakeRound(0, AID_SHELLS, 2, VR_RVT_ChamberPoint(0), '0 0 0');
        used = VR_Revolver_LoadInto(cVR_MainHand, loose, FALSE);
        VR_Test_Check(single == 1 && !used && loose.vr_ammo_count == 1 && vr_rv_loaded == 2 && VRGetWeaponClip(cVR_MainHand) == 2,
            sprintf("pairs off: the pouch gives %g (want 1); a loose pair: %g left of it (want 1), %g in all, clip %g (want 2)",
                single, loose.vr_ammo_count, vr_rv_loaded, VRGetWeaponClip(cVR_MainHand)));
        remove(loose);
        cvar_set("vr_revolver_shell_pairs", "1");
        VR_RVR_End();
    }
    self = os;
};

void() VR_Revolver_TestFrame =
{
    float req = cvar_hget(cvarh_vr_rv_test);
    if(req)
    {
        cvar_set("vr_rv_test", "0");
        vr_rvt_player = VR_Player();
        if(!vr_rvt_player) { dprint("rvtest: no player\n"); return; }
        vr_npt_player = vr_rvt_player; // (the nail pistol's test's helpers: its grunts, its trigger)
        entity os0 = self;
        self = vr_rvt_player;
        if(req >= 2 && req <= 4)
        {
            // Debug > Tests > Heavy Revolver (the eyeshots): 2 a loaded one in the main hand, 3 in both, 4 one in the main
            // hand swung out with live and spent shells (immersive reloading on it).
            VR_WeaponUtil_EntAddWeapon(self, WID_REVOLVER);
            VRGiveEntWeapon(self, cVR_MainHand, WID_REVOLVER, 0, RV_CHAMBERS);
            W_SetCurrentAmmoFor(cVR_MainHand);
            if(req == 3)
            {
                VRGiveEntWeapon(self, cVR_OffHand, WID_REVOLVER, 0, RV_CHAMBERS);
                W_SetCurrentAmmoFor(cVR_OffHand);
            }
            self.ammo_shells = max(self.ammo_shells, 36);
            if(req == 4)
            {
                cvar_set("vr_reload_mode_revolver", "3");
                entity r4 = VRGetEntWeaponInst(self, cVR_MainHand);
                r4.wi_rv = 1 + 4 * 2 + 16 * 1 + 64 * 2 + 256 * 0 + 1024 * 1; // (live, spent, live, spent, empty, live)
                VRSetEntWeaponClip(self, cVR_MainHand, 3);
                r4.wi_rv_open = 1;
            }
            dprint(sprintf("rvtest: a revolver in %s\n", req == 3 ? "both hands" : (req == 4 ? "the main hand, swung out" :
                "the main hand")));
            self = os0;
            return;
        }
        if(req == 5)
        {
            // An armed grunt with a revolver, 200 units ahead (Debug > Tests > Heavy Revolver).
            self = os0;
            vr_rvt_g = VR_NPT_Grunt(200, WID_REVOLVER, 0);
            dprint(sprintf("rvtest: an armed grunt with %s\n", vr_rvt_g.vr_ag_prop ? vr_rvt_g.vr_ag_prop.netname : "nothing"));
            return;
        }
        self = os0;
        if(req == 6)
        {
            VR_Test_Begin("rvpop");
            vr_rvp_proj0 = cvar_hget(cvarh_vr_ad_projectiles);
            vr_rvp_roll0 = cvar_hget(cvarh_vr_decap_pop_roll);
            vr_rvp_spread0 = cvar_hget(cvarh_vr_ad_pellet_spread);
            cvar_set("vr_ad_pellet_spread", "0");
            vr_rvp_random0 = cvar_hget(cvarh_vr_revolver_dmg_random);
            vr_rvp_posdmg0 = cvar_hget(cvarh_vr_positional_damage);
            cvar_set("vr_revolver_dmg_random", "0");
            vr_rvt_notarget = (vr_rvt_player.flags & FL_NOTARGET) != 0;
            vr_rvt_player.flags = vr_rvt_player.flags | FL_NOTARGET;
            vr_rvp_on = TRUE;
            VR_RVP_Start(0);
            return;
        }
        vr_rvr_mode = cvar_hget(cvarh_vr_reload_mode_revolver);
        vr_rvr_spent0 = cvar_hget(cvarh_vr_revolver_spent_first);
        vr_rvr_pairs0 = cvar_hget(cvarh_vr_revolver_shell_pairs);
        vr_rvt_notarget = (vr_rvt_player.flags & FL_NOTARGET) != 0;
        if(req == 7)
        {
            VR_Test_Begin("rvreload");
            vr_rvt_grip = cvar_hget(cvarh_vr_weapon_grip_mode);
            cvar_set("vr_weapon_grip_mode", "1"); // (as rvtest: the gun stays in the hand without the grip held)
            vr_rvt_player.flags = vr_rvt_player.flags | FL_NOTARGET;
            VR_NPT_Freeze(TRUE);
            vr_rvr_step = 1;
            vr_rvr_frames = 0;
            return;
        }
        // (The steps below are the revolver as it was before his reload options of 2026-11-27: both off meanwhile,
        // rvreload tests them.)
        cvar_set("vr_revolver_spent_first", "0");
        cvar_set("vr_revolver_shell_pairs", "0");
        VR_Test_Begin("rvtest");
        vr_rvt_mode = cvar_hget(cvarh_vr_reload_mode_revolver);
        vr_rvt_grip = cvar_hget(cvarh_vr_weapon_grip_mode);
        vr_rvt_tv = cvar_hget(cvarh_vr_mock_turn_velocity);
        cvar_set("vr_weapon_grip_mode", "1");
        cvar_set("vr_mock_turn_velocity", "1");
        // The flicks the mock's turns and VR_RVT_Flicks were measured with (the defaults before his of 2026-10-27, 120 and
        // 75 degrees: the mock's turn of 150 in a frame rolls the wrist about 50), meanwhile.
        vr_rvt_flick0 = '1 0 0' * cvar_hget(cvarh_vr_revolver_open_flick_speed) + '0 1 0' * cvar_hget(cvarh_vr_revolver_open_flick_angle);
        vr_rvt_flick1 = '1 0 0' * cvar_hget(cvarh_vr_revolver_close_flick_speed) + '0 1 0' * cvar_hget(cvarh_vr_revolver_close_flick_angle);
        cvar_set("vr_revolver_open_flick_speed", "350");
        cvar_set("vr_revolver_open_flick_angle", "30");
        cvar_set("vr_revolver_close_flick_speed", "300");
        cvar_set("vr_revolver_close_flick_angle", "25");
        vr_rvt_notarget = (vr_rvt_player.flags & FL_NOTARGET) != 0;
        vr_rvt_player.flags = vr_rvt_player.flags | FL_NOTARGET;
        VR_NPT_Freeze(TRUE);
        vr_rvt_step = 1;
        vr_rvt_frames = 0;
    }
    if(vr_rvp_on)
    {
        VR_RVP_Frame();
        return;
    }
    if(vr_rvr_step)
    {
        VR_RVR_Frame();
        return;
    }
    if(!vr_rvt_step) return;
    entity p = vr_rvt_player;
    entity os = self;
    self = p;
    vr_rvt_frames++;
    entity rec = VR_RVT_Rec();
    if(vr_rv_shots > vr_rvt_seen)
    {
        if(vr_rvt_last > 0)
        {
            vr_rvt_mingap = min(vr_rvt_mingap, time - vr_rvt_last);
            vr_rvt_maxgap = max(vr_rvt_maxgap, time - vr_rvt_last);
        }
        vr_rvt_seen = vr_rv_shots;
        vr_rvt_last = time;
        if(vr_rvt_target && vr_rv_lasthit == vr_rvt_target) { vr_rvt_hits++; }
    }
    if(vr_rvt_frames > 72 * 20) // (a safety net only: a stuck step)
    {
        VR_Test_Check(FALSE, sprintf("step %g timed out", vr_rvt_step));
        self = os;
        VR_RVT_End();
        return;
    }
    float s = vr_rvt_step;
    if(s == 1 && time < vr_rvt_player.vr_readytime)
    {
        vr_rvt_frames = 0; // (the player not ready yet after spawning: its guns don't fire)
    }
    else if(s == 1 && vr_rvt_frames == 1)
    {
        localcmd("vr_mock_hand main 0.15 1.2 -0.45 70 0 0\n"); // (the main hand out ahead, aiming level)
    }
    else if(s == 1 && vr_rvt_frames < 12)
    {
        // (the hand's pose taken)
    }
    else if(s == 1 && vr_rvt_frames == 12)
    {
        cvar_set("vr_reload_mode_revolver", "3");
        p.flags = p.flags | FL_GODMODE;
        p.ammo_shells = 100;
        VR_WeaponUtil_EntAddWeapon(p, WID_REVOLVER);
        VRGiveEntWeapon(p, cVR_MainHand, WID_REVOLVER, 0, RV_CHAMBERS);
        W_SetCurrentAmmoFor(cVR_MainHand);
        if(VRGetEntWeapon(p, cVR_OffHand) != WID_FIST) { VRGiveEntWeapon(p, cVR_OffHand, WID_FIST, 0, 0); }
        VRSetAttackFinished(cVR_MainHand, 0);
        VR_NPT_Trigger(0);
        vr_rv_shots = vr_rv_dry = vr_rv_ej_spent = vr_rv_ej_live = vr_rv_loaded = vr_rv_opened = vr_rv_closed = 0;
        vr_rvt_seen = 0;
        vr_rvt_hits = 0;
        vr_rvt_mingap = 1000;
        vr_rvt_maxgap = 0;
        VR_RVT_Target(80);
    }
    else if(s == 1 && vr_rvt_frames == 14)
    {
        VR_Test_Check(VRGetWeapon(cVR_MainHand) == WID_REVOLVER && rec && VR_Revolver_Desc(rec) == "LLLLLL" &&
            VRGetWeaponClip(cVR_MainHand) == 6 && VR_Reload_ManualInHand(p, cVR_MainHand) && (p.vr_rv_hud & 131072),
            sprintf("in hand: %s, chambers %s, clip %g, loaded by hand %g, drawn %g", WeaponIdToWeaponName(VRGetWeapon(cVR_MainHand)),
                rec ? VR_Revolver_Desc(rec) : "?", VRGetWeaponClip(cVR_MainHand), VR_Reload_ManualInHand(p, cVR_MainHand),
                p.vr_rv_hud));
        vr_rvt_saw1 = vr_rvt_saw2 = 0;
        VR_RVT_Next();
    }
    else if(s == 2)
    {
        // The trigger held 50 frames (0.69 s, over two cooldowns).
        VR_NPT_Trigger(vr_rvt_frames <= 50);
        if(vr_rvt_frames <= 50 && VRGetWeaponFrame(cVR_MainHand) == 1) { vr_rvt_saw1 = TRUE; }
        if(vr_rvt_frames <= 50 && VRGetWeaponFrame(cVR_MainHand) == 2) { vr_rvt_saw2 = TRUE; }
        if(vr_rvt_frames == 60)
        {
            VR_Test_Check(vr_rv_shots == 1, sprintf("double action: the trigger held 0.69 s fired %g (want 1)", vr_rv_shots));
            VR_Test_Check(vr_rvt_saw1 && vr_rvt_saw2 && VRGetWeaponFrame(cVR_MainHand) == 0,
                sprintf("the hammer: cocked (frame 1 seen %g), down with the trigger held (2 seen %g), at rest let go (%g)",
                    vr_rvt_saw1, vr_rvt_saw2, VRGetWeaponFrame(cVR_MainHand)));
            vr_rvt_last = 0; // (the gaps: step 3's alone)
            vr_rvt_mingap = 1000;
            vr_rvt_maxgap = 0;
            VR_Test_Check(rec.wi_rv_at == 1 && VR_Revolver_Desc(rec) == "SLLLLL" && VRGetWeaponClip(cVR_MainHand) == 5,
                sprintf("the cylinder turned a chamber: chamber %g under the hammer, chambers %s, clip %g", rec.wi_rv_at,
                    VR_Revolver_Desc(rec), VRGetWeaponClip(cVR_MainHand)));
            VR_RVT_Next();
        }
    }
    else if(s == 3)
    {
        // Pulls every other frame until its six are out.
        VR_NPT_Trigger(((vr_rvt_frames & 1) != 0) && vr_rv_shots < 6);
        if(vr_rv_shots >= 6 && !p.button0 && !vr_npt_trigger)
        {
            float cool = cvar_hget(cvarh_vr_revolver_cooldown);
            VR_Test_Check(vr_rv_shots == 6 && vr_rv_dry == 0, sprintf("six shots (%g), %g clicks", vr_rv_shots, vr_rv_dry));
            VR_Test_Check(vr_rvt_mingap >= cool - 0.001 && vr_rvt_maxgap <= cool + 3 * frametime + 0.001,
                sprintf("its rate: gaps %.3f .. %.3f s (vr_revolver_cooldown %g), pulls every %.3f s", vr_rvt_mingap,
                    vr_rvt_maxgap, cool, 2 * frametime));
            VR_Test_Check(vr_rvt_hits == 6, sprintf("on the target: %g of 6 (from the muzzle, along the aim)", vr_rvt_hits));
            VR_Test_Check(VR_Revolver_Desc(rec) == "SSSSSS" && VRGetWeaponClip(cVR_MainHand) == 0,
                sprintf("spent: %s, clip %g", VR_Revolver_Desc(rec), VRGetWeaponClip(cVR_MainHand)));
            vr_rvt_at0 = rec.wi_rv_at;
            VR_RVT_Next();
        }
    }
    else if(s == 4)
    {
        VR_NPT_Trigger(vr_rvt_frames >= 26 && vr_rvt_frames <= 28);
        if(vr_rvt_frames == 40)
        {
            VR_Test_Check(vr_rv_shots == 6 && vr_rv_dry == 1 && rec.wi_rv_at == VR_RV_Wrap(vr_rvt_at0 + 1),
                sprintf("a seventh pull: a click (%g), no shot (%g), the cylinder turned (chamber %g, was %g)", vr_rv_dry,
                    vr_rv_shots, rec.wi_rv_at, vr_rvt_at0));
            remove(vr_rvt_target);
            vr_rvt_target = world;
            VR_RVT_Next();
        }
    }
    else if(s == 5)
    {
        if(vr_rvt_frames == 1) { localcmd("vr_mock_button main secondary 1\n"); }
        if(vr_rvt_frames == 4) { localcmd("vr_mock_button main secondary 0\n"); }
        if(rec.wi_rv_open || vr_rvt_frames == 30)
        {
            VR_Test_Check(rec.wi_rv_open && vr_rv_opened == 1 && vr_rv_lasthow == "the eject button",
                sprintf("B/Y: swung out (%g) by %s", rec.wi_rv_open, vr_rv_lasthow));
            VR_RVT_Next();
        }
    }
    else if(s == 6)
    {
        if(vr_rvt_frames == 30) { localcmd("vr_mock_button main secondary 1\n"); }
        if(vr_rvt_frames == 33) { localcmd("vr_mock_button main secondary 0\n"); }
        if(vr_rv_ej_spent + vr_rv_ej_live > 0 || vr_rvt_frames == 60)
        {
            VR_Test_Check(vr_rv_ej_spent == 6 && vr_rv_ej_live == 0 && VR_Revolver_Desc(rec) == "------" &&
                VRGetWeaponClip(cVR_MainHand) == 0 && (p.vr_rv_hud & 8192),
                sprintf("B/Y again: %g spent and %g live shells dropped (want 6, 0), chambers %s, the rod pushed %g",
                    vr_rv_ej_spent, vr_rv_ej_live, VR_Revolver_Desc(rec), (p.vr_rv_hud & 8192) != 0));
            VR_RVT_Next();
        }
    }
    else if(s == 7 && vr_rvt_frames == 2)
    {
        // Three shells from the pouch, each held at a chamber's place: 3, 5, 0.
        float before = p.ammo_shells;
        float okAll = TRUE;
        string got = "";
        float blue = 0;
        VR_Test_Check(p.vr_pouch_kind == 1 + 8, sprintf("the pouch with the revolver in hand: kind %g (want 9: shells, the blue slugs)",
            p.vr_pouch_kind));
        for(float c = 0; c < 3; c++)
        {
            float want = c == 0 ? 3 : (c == 1 ? 5 : 0);
            VR_Reload_Take(cVR_OffHand);
            entity sh = VR_Carry_Held(p, cVR_OffHand);
            if(sh && sh.skin == 1) { blue++; }
            if(!sh || sh.vr_ammo_count != 1)
            {
                okAll = FALSE;
                got = strcat(got, sprintf(" [took %g]", sh ? sh.vr_ammo_count : -1));
            }
            if(sh)
            {
                setorigin(sh, VR_RVT_ChamberPoint(want));
                VR_Revolver_LoadInto(cVR_MainHand, sh, TRUE);
            }
            got = strcat(got, sprintf(" %g", vr_rv_lastch));
            if(vr_rv_lastch != want) { okAll = FALSE; }
        }
        VR_Test_Check(okAll && vr_rv_loaded == 3 && VRGetWeaponClip(cVR_MainHand) == 3 && p.ammo_shells == before - 3 &&
            VR_Carry_Held(p, cVR_OffHand) == world,
            sprintf("three single shells by chamber (want 3 5 0): into%s; clip %g, shells %g -> %g, chambers %s", got,
                VRGetWeaponClip(cVR_MainHand), before, p.ammo_shells, VR_Revolver_Desc(rec)));
        VR_Test_Check(blue == 3, sprintf("the shells taken from the pouch for it: %g of 3 blue slugs (skin 1)", blue));
        VR_RVT_Next();
    }
    else if(s == 8)
    {
        if(vr_rvt_frames == 1) { localcmd("vr_mock_button off grip 1\n"); } // (holding it)
        if(vr_rvt_frames == 6)
        {
            VR_Reload_Take(cVR_OffHand);
            cvar_set("vr_test_collect_chamber_off", "-1"); // (the engine's, as the shell's slide into its chamber ends)
            vr_rvt_n = -1;
            for(vr_rvt_k = 1; vr_rvt_k <= 6 && vr_rvt_n < 0; vr_rvt_k++)
            {
                if(VR_Revolver_Chamber(rec, rec.wi_rv_at + vr_rvt_k) == 0) { vr_rvt_n = VR_RV_Wrap(rec.wi_rv_at + vr_rvt_k); }
            }
        }
        if(vr_rvt_frames == 8) { localcmd("vr_mock_hand_to off lport\n"); }
        if(vr_rvt_frames == 14 || vr_rvt_frames == 7)
        {
            entity hr = VR_Carry_Held(p, cVR_OffHand);
            dprint(sprintf("rvtest: frame %g: the off hand holds %s (%g), %.1f units from the load point, grabbing %g\n",
                vr_rvt_frames, hr ? hr.classname : "nothing", hr ? hr.vr_ammo_count : 0,
                hr ? vlen(VR_Reload_RoundRef(hr) - p.loadportpos) : -1, VR_HandGrabUtil_IsHandGrabbing(p, cVR_OffHand)));
        }
        float chOff = cvar_hget(cvarh_vr_test_collect_chamber_off);
        if((vr_rv_loaded >= 4 && vr_rvt_frames > 8 && chOff >= 0) || vr_rvt_frames == 70)
        {
            VR_Test_Check(vr_rv_loaded == 4 && vr_rv_lastch == vr_rvt_n && VRGetWeaponClip(cVR_MainHand) == 4,
                sprintf("by the hands (the off hand's shell at the load point): into chamber %g (want %g, the next to come), clip %g",
                    vr_rv_lastch, vr_rvt_n, VRGetWeaponClip(cVR_MainHand)));
            // (The shell drawn sliding in goes into that chamber's hole, not the cylinder's middle: vr_collectfx.cpp.)
            VR_Test_Check(chOff >= 0 && chOff <= 0.5,
                sprintf("the shell's slide ends in its chamber's hole: %.2f units off the drawn shell's axis (want <= 0.5)", chOff));
            localcmd("vr_mock_button off grip 0; vr_mock_hand off -0.2 1.0 -0.3 70 0 0\n");
            VR_RVT_Next();
        }
    }
    else if(s == 9)
    {
        if(vr_rvt_frames == 2)
        {
            // The swipes (archive/ROUND22.md, "Revolver spins by accident while loading"): none right after a shell went in, nor
            // while the hand holds one; after vr_revolver_spin_hold, a slow one (under vr_revolver_spin_speed) none, a
            // deliberate one spins it.
            entity rh = VR_Revolver_Hand(p, cVR_MainHand);
            float since = time - rh.rvh_held_at;
            float spd = cvar_hget(cvarh_vr_revolver_spin_speed);
            float r0 = vr_rv_refusals;
            float afterLoad = VR_RVT_Swipe(rec, spd + 0.7, FALSE);
            float holding = VR_RVT_Swipe(rec, spd + 0.7, TRUE);
            rh.rvh_held_at = time - cvar_hget(cvarh_vr_revolver_spin_hold) - 0.05;
            float slow = VR_RVT_Swipe(rec, spd * 0.75, FALSE);
            float fast = VR_RVT_Swipe(rec, spd + 0.7, FALSE);
            string swiped = sprintf("%g %g %g %g", afterLoad, holding, slow, fast); // (sprintf: 8 arguments at most)
            VR_Test_Check(!afterLoad && !holding && !slow && fast && vr_rv_refusals == r0 + 1 && since < 0.5,
                sprintf("swipes spun: %.2f s after a shell went in, holding a shell, a slow one (%.2f m/s), a deliberate one "
                        "(%.2f m/s): %s (want 0 0 0 1; %g refused for loading)", since, spd * 0.75, spd + 0.7, swiped,
                    vr_rv_refusals - r0));
            vr_rvt_at0 = rec.wi_rv_at;
            vr_rvt_turned = 0;
            vr_rvt_k = VR_Revolver_CylAngle(rec); // (a swipe may have turned it already: from where it is)
            vr_rvt_prevcyl = VR_Revolver_CylAngle(rec);
            rec.wi_rv_spin = 900;
        }
        else if(vr_rvt_frames > 2)
        {
            float cyl = VR_Revolver_CylAngle(rec);
            vr_rvt_turned = vr_rvt_turned + VR_RV_AngleNorm(cyl - vr_rvt_prevcyl);
            vr_rvt_prevcyl = cyl;
            if((rec.wi_rv_spin == 0 && rec.wi_rv_ofs == 0) || vr_rvt_frames == 400)
            {
                float steps = rint((vr_rvt_turned - (vr_rvt_k + 60 * vr_rvt_at0)) / 60);
                VR_Test_Check(rec.wi_rv_spin == 0 && rec.wi_rv_ofs == 0 && vr_rvt_turned > 300 &&
                    fabs(VR_RV_AngleNorm(VR_Revolver_CylAngle(rec) - (vr_rvt_k + vr_rvt_turned))) < 0.01 &&
                    rec.wi_rv_at == VR_RV_Wrap(vr_rvt_at0 - steps),
                    sprintf("spun: turned %.1f deg over %.2f s, stopped on a chamber; under the hammer %g (was %g), chambers %s",
                        vr_rvt_turned, (vr_rvt_frames - 2) * frametime, rec.wi_rv_at, vr_rvt_at0, VR_Revolver_Desc(rec)));
                VR_RVT_Next();
            }
        }
    }
    else if(s == 10)
    {
        if(vr_rvt_frames == 2) { vr_rv_rollmax = 0; }
        if(vr_rvt_frames == 26) { localcmd("vr_mock_hand_turn main 0 0 -150\n"); }
        if(!rec.wi_rv_open || vr_rvt_frames == 60)
        {
            VR_Test_Check(!rec.wi_rv_open && vr_rv_closed == 1 && substring(vr_rv_lasthow, 0, 7) == "a flick",
                sprintf("a flick away from its cylinder's side (the mock's roll -150 in a frame: the controller pitched 70 off the aim, about a third of it the aim's roll): home (%g) by %s; the wrist's roll %.0f deg/s",
                    !rec.wi_rv_open, vr_rv_lasthow, vr_rv_rollmax));
            vr_rvt_want = VR_RVT_Expect(rec, 2);
            vr_rvt_got = "";
            vr_rvt_shots0 = vr_rv_shots;
            vr_rvt_dry0 = vr_rv_dry;
            vr_rvt_n = 0;
            VR_RVT_Next();
        }
    }
    else if(s == 11)
    {
        // A pull every 26 frames until two shots.
        float ph = vr_rvt_frames % 26;
        VR_NPT_Trigger(ph >= 1 && ph <= 2 && vr_rv_shots - vr_rvt_shots0 < 2);
        if(ph == 12 && vr_rvt_n < 12)
        {
            if(vr_rv_shots - vr_rvt_shots0 + vr_rv_dry - vr_rvt_dry0 > strlen(vr_rvt_got))
            {
                vr_rvt_got = strcat(vr_rvt_got, vr_rv_shots - vr_rvt_shots0 > vr_rvt_n ? "F" : "c");
                vr_rvt_n = vr_rv_shots - vr_rvt_shots0;
            }
        }
        if(vr_rv_shots - vr_rvt_shots0 >= 2 && ph == 20)
        {
            VR_Test_Check(vr_rvt_got == vr_rvt_want, sprintf("chamber tracking: the pulls %s (want %s, from its chambers after the spin)",
                vr_rvt_got, vr_rvt_want));
            vr_rvt_live0 = VR_RVT_LiveRounds();
            vr_rvt_blue0 = VR_RVT_BlueRounds();
            VR_RVT_Next();
        }
    }
    else if(s == 12)
    {
        if(vr_rvt_frames == 2) { vr_rvt_n = vr_rv_swingrefused; vr_rvt_k = 0; }
        // A melee swing (his replays' swings: the hand 8-10 m/s, the wrist rolling with it): 12 frames of the hand at 7 m/s
        // up, the controller rolling 25 degrees a frame (the aim about 8: 600 deg/s, a flick's roll), the arm's share of
        // the motion about 0.8; then back down, rolled back.
        if(vr_rvt_frames >= 8 && vr_rvt_frames < 20)
        {
            VR_RVT_HandMove('0 0 7');
            localcmd("vr_mock_hand_turn main 0 0 25\n");
            vr_rvt_k = max(vr_rvt_k, vr_rv_armshare);
        }
        if(vr_rvt_frames >= 30 && vr_rvt_frames < 42)
        {
            VR_RVT_HandMove('0 0 -7');
            localcmd("vr_mock_hand_turn main 0 0 -25\n");
        }
        if(vr_rvt_frames == 100)
        {
            VR_Test_Check(!rec.wi_rv_open && vr_rv_swingrefused > vr_rvt_n && vr_rvt_k > 0.45,
                sprintf("a melee swing rolling the wrist (the hand 7 m/s, 300 degrees of the controller's roll): still shut (%g), refused as a swing %g time(s); the arm's share at most %.2f",
                    rec.wi_rv_open, vr_rv_swingrefused - vr_rvt_n, vr_rvt_k));
            vr_rv_rollmax = 0;
            localcmd("vr_mock_hand_turn main 0 0 150\n");
        }
        if((rec.wi_rv_open && vr_rvt_frames > 100) || vr_rvt_frames == 140)
        {
            VR_Test_Check(rec.wi_rv_open && substring(vr_rv_lasthow, 0, 7) == "a flick",
                sprintf("a wrist flick towards its cylinder's side (the mock's roll +150 in a frame, the hand still): out (%g) by %s; the wrist's roll %.0f deg/s",
                    rec.wi_rv_open, vr_rv_lasthow, vr_rv_rollmax));
            vr_rvt_shots0 = vr_rv_ej_spent;
            vr_rvt_dry0 = vr_rv_ej_live;
            VR_RVT_Next();
        }
    }
    else if(s == 13 && vr_rvt_frames < 300)
    {
        float f13 = vr_rvt_frames;
        float dropped13 = vr_rv_ej_spent + vr_rv_ej_live - vr_rvt_shots0 - vr_rvt_dry0;
        VR_Revolver_Frame(cVR_MainHand);
        vector way13 = -vr_rv_axis;
        if(f13 == 1)
        {
            localcmd("vr_mock_hand main 0.15 1.2 -0.45 70 0 0\n"); // (its roll from the flick undone: just swung out, no flick counts)
        }
        else if(f13 >= 30 && f13 < 90)
        {
            localcmd("vr_mock_hand_turn main 1 0 0\n"); // (the muzzle up, slowly: 72 deg/s, the hand's place kept)
        }
        else if(f13 == 95)
        {
            makevectors(VRGetEntHandRot(p, cVR_MainHand));
            VR_Test_Check(dropped13 == 0 && v_forward_z > 0.75, sprintf("tilting alone: the muzzle up (aim z %.2f), %g shells out (want 0)", v_forward_z, dropped13));
            localcmd("vr_mock_hand main 0.15 1.2 -0.45 70 0 0\n");
        }
        else if(f13 >= 100 && f13 < 112)
        {
            // A flick of the wrist at its worst: 720 deg/s about a wrist 15 cm right under the hand, so that the hand itself moves
            // back along the bore at 1.9 m/s (over the push's speed, in its cone): only the turn gives it away.
            if(f13 == 106)
            {
                vr_rv_pushmax = 0; // (from here on: the drawn hand settled from the pose put back before it)
            }
            makevectors(VRGetEntHandRot(p, cVR_MainHand));
            vector d13 = v_forward * (-10 * 0.0174533 * 0.15 * VRMetersToUnits());
            localcmd(sprintf("vr_mock_hand_turn main 10 0 0;vr_mock_hand_to main by %.4f %.4f %.4f\n", d13_x, d13_y, d13_z));
        }
        else if(f13 == 113)
        {
            VR_Test_Check(dropped13 == 0 && vr_rv_pushmax >= cvar_hget(cvarh_vr_revolver_eject_speed) && vr_rv_pushturn > cvar_hget(cvarh_vr_revolver_eject_turn),
                sprintf("a flick of the wrist: the hand %.2f m/s back along the bore turning %.0f deg/s, %g shells out (want 0)", vr_rv_pushmax, vr_rv_pushturn, dropped13));
            localcmd("vr_mock_hand main 0.15 1.2 -0.45 70 0 0\n");
        }
        else if(f13 == 121)
        {
            vr_rv_pushmax = 0;
        }
        else if(f13 >= 122 && f13 < 142)
        {
            VR_RVT_HandMove(vr_rv_left * 2); // (2 m/s across it)
        }
        else if(f13 == 145)
        {
            VR_Test_Check(dropped13 == 0, sprintf("a push of 2 m/s across it: at most %.2f m/s along it, %g shells out (want 0)", vr_rv_pushmax, dropped13));
            vr_rv_pushmax = 0;
        }
        else if(f13 >= 150 && f13 < 170)
        {
            VR_RVT_HandMove(way13 * 0.8); // (under vr_revolver_eject_speed)
        }
        else if(f13 == 173)
        {
            VR_Test_Check(dropped13 == 0 && vr_rv_pushmax > 0.5, sprintf("a slow push along it: %.2f m/s over 22 cm, %g shells out (want 0)", vr_rv_pushmax, dropped13));
            vr_rv_pushmax = 0;
        }
        else if(f13 >= 180 && f13 < 190)
        {
            VR_Revolver_Hand(p, cVR_MainHand).rvh_loaded_at = time; // (a shell just gone in)
            VR_RVT_HandMove(way13 * 1.6);
        }
        else if(f13 == 192)
        {
            VR_Test_Check(dropped13 == 0 && vr_rv_pushmax > 1.4, sprintf("a push along it just after a shell went in: %.2f m/s, %g shells out (want 0)", vr_rv_pushmax, dropped13));
        }
        else if(f13 >= 225)
        {
            if(dropped13 > 0 || f13 >= 260)
            {
                float sp = vr_rv_ej_spent - vr_rvt_shots0;
                float lv = vr_rv_ej_live - vr_rvt_dry0;
                VR_Test_Check(sp == 2 && lv == 2 && VR_Revolver_Desc(rec) == "------" && VR_RVT_LiveRounds() == vr_rvt_live0 + 2 && substring(vr_rv_lasthow, 0, 6) == "a push",
                    sprintf("%s: %g spent and %g live shells out (want 2, 2), %g live rounds lying (+%g), chambers %s",
                        vr_rv_lasthow, sp, lv, VR_RVT_LiveRounds(), VR_RVT_LiveRounds() - vr_rvt_live0, VR_Revolver_Desc(rec)));
                VR_Test_Check(VR_RVT_BlueRounds() - vr_rvt_blue0 == 2,
                    sprintf("its live shells out are blue slugs: +%g blue (skin 1) of +%g lying (want 2)",
                        VR_RVT_BlueRounds() - vr_rvt_blue0, VR_RVT_LiveRounds() - vr_rvt_live0));
                float want13 = 1.6 * VRMetersToUnits() * cvar_hget(cvarh_vr_revolver_eject_impulse);
                float along13 = vr_rv_ej_vel * way13;
                VR_Test_Check(fabs(along13 - want13) < want13 * 0.25 && along13 > vlen(vr_rv_ej_vel) * 0.9,
                    sprintf("the live shells go the hand's way: %.0f units/s that way of %.0f (want %.0f: the hand's 1.6 m/s x %g)", along13, vlen(vr_rv_ej_vel), want13,
                        cvar_hget(cvarh_vr_revolver_eject_impulse)));
                localcmd("vr_mock_hand main 0.15 1.2 -0.45 70 0 0\n");
                vr_rvt_frames = 300; // (on: the other reload modes)
                vr_rvt_shots0 = vr_rv_ej_spent;
                vr_rvt_dry0 = vr_rv_ej_live;
            }
            else
            {
                // (The other hand holding a shell meanwhile, as VR_Revolver_OtherHand marks it each frame: his note
                // dm3_2026-11-22_16-14-25, the push must drop them whatever it holds.)
                VR_Revolver_Hand(p, cVR_MainHand).rvh_held_at = time;
                VR_RVT_HandMove(way13 * 1.6);
            }
        }
    }
    else if(s == 13 && vr_rvt_frames >= 300)
    {
        // The other reload modes (1, then 2): 3 in its clip, the same push: nothing leaves it, it isn't swung out.
        float f13b = vr_rvt_frames - 300;
        float m13 = f13b < 40 ? 1 : 2;
        float g13 = f13b % 40;
        if(f13b >= 80)
        {
            cvar_set("vr_reload_mode_revolver", "3");
            VRSetEntWeaponClip(p, cVR_MainHand, 0);
            rec.wi_rv = 0;
            rec.wi_rv_open = 1;
            localcmd("vr_mock_hand main 0.15 1.2 -0.45 70 0 0\n");
            VR_RVT_Next();
        }
        else if(g13 == 1)
        {
            cvar_set("vr_reload_mode_revolver", ftos(m13));
            VRSetEntWeaponClip(p, cVR_MainHand, 3);
        }
        else if(g13 >= 10 && g13 < 22)
        {
            VR_Revolver_Frame(cVR_MainHand);
            VR_RVT_HandMove(-vr_rv_axis * 1.6);
        }
        else if(g13 == 25)
        {
            VR_Test_Check(vr_rv_ej_spent + vr_rv_ej_live == vr_rvt_shots0 + vr_rvt_dry0 && VRGetEntWeaponClip(p, cVR_MainHand) == 3 && !rec.wi_rv_open,
                sprintf("reload mode %g: a push along it: clip %g (want 3), out %g, chambers %s, %g shells out (want 0)", m13, VRGetEntWeaponClip(p, cVR_MainHand), rec.wi_rv_open,
                    VR_Revolver_Desc(rec), vr_rv_ej_spent + vr_rv_ej_live - vr_rvt_shots0 - vr_rvt_dry0));
            localcmd("vr_mock_hand main 0.15 1.2 -0.45 70 0 0\n");
        }
    }
    else if(s == 14 && vr_rvt_frames == 2)
    {
        vr_rvt_saw1 = 0;
        VR_RVT_Flicks();
        vr_rvt_g = VR_RVT_Monster(256, 0, FALSE);
        vr_rvt_n = 0;
        VR_RVT_Next();
    }
    else if(s == 15 || s == 16 || s == 17)
    {
        // Slugs every 6 frames: a grunt's head (15), another grunt's body (16), an ogre's body (17).
        entity g = vr_rvt_g;
        float alive = (g.health > 0 && g.deadflag == DEAD_NO && !g.vr_decap_died); // (a body's health is its corpse's)
        if(vr_rvt_frames == 1)
        {
            dprint(sprintf("rvtest: %s, health %g, holding %s\n", g.classname, g.health, g.vr_ag_prop ? g.vr_ag_prop.netname : "nothing"));
            vr_rvt_k = vr_decap_pops;
        }
        if(alive && g.takedamage && vr_rvt_n < 8 && (vr_rvt_frames % 6) == 2)
        {
            g.enemy = p; // (aware of you: no sneak attack's x vr_stealth_sneak, vr_stealth.qc)
            g.th_pain = SUB_NullPain; // (it stands as it is: no flinch bowing its head into a body shot's way)
            g.nextthink = 0;
            VR_RVT_SlugAt(g, s == 15 ? -1 : (s == 16 ? 6 : 16)); // (the ogre's chest)
            vr_rvt_n++;
            dprint(sprintf("rvtest: slug %g into %s: %.1f dealt (part %g) to %s, its health %g, dead %g\n", vr_rvt_n, g.classname,
                vr_rv_lastdmg, vr_rv_lastpart, vr_rv_lasthit == g ? "it" : (vr_rv_lasthit ? vr_rv_lasthit.classname : "nothing"),
                g.health, g.deadflag));
        }
        if(!alive && !vr_rvt_saw1)
        {
            vr_rvt_saw1 = vr_rvt_frames; // (dead: its head's pop shown as its ragdoll is made, a few frames on)
        }
        if((!alive && vr_rvt_frames >= vr_rvt_saw1 + 30) || (vr_rvt_n >= 8 && (vr_rvt_frames % 6) == 5))
        {
            vr_rvt_saw1 = 0;
            if(s == 15)
            {
                VR_Test_Check(!alive && vr_rvt_n == 1 && vr_rv_lastpart == 1 && (vr_decap_pops > vr_rvt_k || g.vr_headless),
                    sprintf("a grunt's head: dead to %g slug (want 1), %.1f dealt (part %g), its head popped %g (headless %g)",
                        vr_rvt_n, vr_rv_lastdmg, vr_rv_lastpart, vr_decap_pops - vr_rvt_k, g.vr_headless));
                vr_rvt_g = VR_RVT_Monster(256, 35, FALSE);
            }
            else if(s == 16)
            {
                // (His damage 28 of 2026-10-27, up to vr_revolver_dmg_random 0.15 more: a slug's roll may reach 30, one.)
                VR_Test_Check(!alive && (vr_rvt_n == 2 || (vr_rvt_n == 1 && vr_rv_lastdmg >= 30)) && vr_rv_lastpart == 0,
                    sprintf("a grunt's body: dead to %g slugs (want 2, or 1 that rolled 30 or more), the last %.1f", vr_rvt_n,
                        vr_rv_lastdmg));
                vr_rvt_g = VR_RVT_Monster(300, -35, TRUE); // (a big body: vr_revolver_heavy_mult)
            }
            else
            {
                VR_Test_Check(!alive && (vr_rvt_n == 4 || vr_rvt_n == 5) && vr_rv_lastpart != 1,
                    sprintf("an ogre's body (%g full health): dead to %g slugs (want 4-5), the last %.1f (vr_revolver_heavy_mult %g)",
                        g.max_health, vr_rvt_n, vr_rv_lastdmg, cvar_hget(cvarh_vr_revolver_heavy_mult)));
                // The head pop's chance by range (player lengths 2 .. 12): the revolver's against the shotguns'.
                float L = VR_DECAP_PLAYER_LENGTH;
                float c4 = VR_Decap_PopChance(QVR_DECAP_REVOLVER, 4 * L, 1);
                float c8 = VR_Decap_PopChance(QVR_DECAP_REVOLVER, 8 * L, 1);
                float c11 = VR_Decap_PopChance(QVR_DECAP_REVOLVER, 11 * L, 1);
                float sg8 = VR_Decap_PopChance(QVR_DECAP_SHOTGUN, 8 * L, 1);
                float ssg8 = VR_Decap_PopChance(QVR_DECAP_SSG, 8 * L, 1);
                VR_Test_Check(c4 >= 1 && c8 >= 0.85 && c11 >= 0.4 && c8 > ssg8 && c8 > sg8,
                    sprintf("its head pop chance: %.2f at 4 player lengths, %.2f at 8, %.2f at 11 (the shotgun's at 8 %.2f, the super shotgun's %.2f)",
                        c4, c8, c11, sg8, ssg8));
                vr_rvt_g = VR_NPT_Grunt(300, WID_REVOLVER, 0);
            }
            vr_rvt_n = 0;
            VR_RVT_Next();
        }
    }
    else if(s == 18)
    {
        // An armed grunt with a revolver: its gun fired as its attack fires it.
        entity a = vr_rvt_g;
        if(vr_rvt_frames == 2)
        {
            self = a;
            a.enemy = p;
            float t0 = a.vr_ag_prop ? a.vr_ag_prop.vr_ag_total_shots : 0;
            if(a.vr_ag_prop) { a.vr_ag_prop.weaponinst.wi_clip = 6; VR_AG_ShootProp(a.vr_ag_prop); }
            self = p;
            VR_Test_Check(a.vr_ag_prop && a.vr_ag_prop.weapon == WID_REVOLVER && a.vr_ag_prop.vr_ag_total_shots == t0 + 1 &&
                a.vr_ag_prop.weaponinst.wi_clip == 5, sprintf("an armed grunt's revolver (%s): %g shots, %g left",
                    a.vr_ag_prop ? a.vr_ag_prop.netname : "none", a.vr_ag_prop ? a.vr_ag_prop.vr_ag_total_shots - t0 : 0,
                    a.vr_ag_prop ? a.vr_ag_prop.weaponinst.wi_clip : -1));
            VR_AGT_Remove(a);
            VR_RVT_Next();
        }
    }
    else if(s == 19)
    {
        // The pouch's shells by the gun in use: the revolver's blue slugs (kind 1 + 8), a shotgun's red (1), its shell red.
        if(vr_rvt_frames == 2)
        {
            vr_rvt_n = p.vr_pouch_kind;
            VR_WeaponUtil_EntAddWeapon(p, WID_SHOTGUN);
            VRGiveEntWeapon(p, cVR_MainHand, WID_SHOTGUN, 0, 0);
            W_SetCurrentAmmoFor(cVR_MainHand);
        }
        if(vr_rvt_frames == 4)
        {
            VR_Reload_Take(cVR_OffHand);
            entity rs = VR_Carry_Held(p, cVR_OffHand);
            VR_Test_Check(vr_rvt_n == 1 + 8 && p.vr_pouch_kind == 1 && rs && rs.skin == 0,
                sprintf("the pouch's shells: kind %g with the revolver (want 9, blue), %g with the shotgun (want 1, red), its shell's skin %g (want 0)",
                    vr_rvt_n, p.vr_pouch_kind, rs ? rs.skin : -1));
            if(rs)
            {
                VR_Hand_Release(p, cVR_OffHand, "test");
                rs.carry_player = world;
                remove(rs);
            }
            self = os;
            VR_RVT_End();
            return;
        }
    }
    self = os;
};
#endif
